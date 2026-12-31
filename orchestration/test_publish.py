import hashlib
import json
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch

import publish
import report_outcomes
import review


class PublishingTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        for target in ("integration.ROOT", "publish.ROOT"):
            context = patch(target, self.root)
            context.start()
            self.addCleanup(context.stop)
        self.git = publish.git
        self.git("init", "-q", "-b", "main")
        self.git("config", "user.email", "test@example.invalid")
        self.git("config", "user.name", "Test")
        self.git("commit", "--allow-empty", "-qm", "base")
        self.base = self.git("rev-parse", "HEAD")
        self.git("init", "-q", "--bare", "remote.git")
        self.git("remote", "add", "origin", str(self.root / "remote.git"))
        self.git("push", "origin", "main")
        (self.root / "private").write_text("worker-only")
        self.git("add", "private")
        self.git("commit", "-qm", "local tooling")
        self.local = self.git("rev-parse", "HEAD")
        self.files = {"decomp/src/exe/match_00000010.cpp":"source\n",
                      "decomp/units.d/match_00000010.json":"manifest\n"}
        self.task = dict(unit=dict(name="exe/match_00000010"), targets={"0x00000010": 8})

    def run_publish(self, failure=None):
        with patch("publish.check_origin"), patch("publish.verified_units",
                return_value=[(self.local, self.files, self.task)]), patch("publish.gate", side_effect=failure) as gate:
            publish.publish([self.root], push=True)
        return gate

    def test_scoped_push_and_retry(self):
        self.run_publish().assert_called_once()
        tip = publish.heads()[publish.REF]
        self.assertEqual(publish.heads()["refs/heads/main"], self.base)
        self.assertEqual(self.git("rev-parse", "HEAD"), self.local)
        self.assertEqual(self.git("rev-parse", tip+"^"), self.base)
        self.assertEqual(set(self.git("ls-tree", "-r", "--name-only", tip).splitlines()), set(self.files))
        self.run_publish().assert_not_called()
        self.assertEqual(publish.heads()[publish.REF], tip)
        self.assertEqual(publish.read(self.root/"github.json")["commits"][self.local], tip)

    def test_merge_main_while_preserving_shared_additions(self):
        self.run_publish()
        tip = publish.heads()[publish.REF]
        main = self.git("commit-tree", self.base+"^{tree}", "-p", self.base, data="upstream")
        self.git("push", "origin", main+":refs/heads/main")
        self.run_publish().assert_called_once()
        new = publish.heads()[publish.REF]
        self.assertTrue(publish.ancestor(tip, new))
        self.assertTrue(publish.ancestor(main, new))
        self.assertEqual(publish.heads()["refs/heads/main"], main)

    def test_failed_gate_and_race_do_not_push(self):
        with self.assertRaises(ValueError):
            self.run_publish(ValueError("failed gate"))
        self.assertNotIn(publish.REF, publish.heads())
        def race(*args):
            self.git("push", "origin", self.base+":"+publish.REF)
        with self.assertRaisesRegex(ValueError, "Remote changed"):
            self.run_publish(race)
        self.assertEqual(publish.heads()[publish.REF], self.base)

    def test_wrong_remote_and_extraneous_paths(self):
        self.assertFalse(publish.enabled())
        self.git("config", "--local", "spintires.publishVerified", "true")
        self.assertTrue(publish.enabled())
        with self.assertRaisesRegex(ValueError, "Unexpected origin"):
            publish.check_origin()
        with self.assertRaisesRegex(ValueError, "Unexpected change"):
            publish.check_tree(self.base, self.local)

    def test_verified_units_accepts_decomp_revision(self):
        (self.root / "decomp/src").mkdir(parents=True)
        (self.root / "decomp/src/existing.cpp").write_text("int existing() { return 0; }\n")
        self.git("add", "decomp/src/existing.cpp")
        self.git("commit", "-qm", "decomp commit")
        decomp_rev = self.git("rev-parse", "HEAD")

        (self.root / "orchestration").mkdir()
        (self.root / "orchestration/note.md").write_text("docs only\n")
        self.git("add", "orchestration/note.md")
        self.git("commit", "-qm", "orchestration commit")
        orch_head = self.git("rev-parse", "HEAD")

        unit = dict(name="exe/match_00000010", source="src/exe/match_00000010.cpp",
                    module="SpinTires.exe", no_sse2=True, complete=False)
        source_path = "decomp/src/exe/match_00000010.cpp"
        manifest_path = "decomp/units.d/match_00000010.json"
        source_text = "int f() { return 1; }\n"
        manifest_text = json.dumps({"units": [unit]}, indent=2) + "\n"
        files = {source_path: source_text, manifest_path: manifest_text}

        commit, _ = publish.append(orch_head, orch_head, files, dict(unit=unit, targets={"0x00000010": 8}))
        rev_dir = self.root / "review-out"
        (rev_dir / "1").mkdir(parents=True)
        (rev_dir / "integration" / source_path).parent.mkdir(parents=True)
        (rev_dir / "integration" / manifest_path).parent.mkdir(parents=True)
        (rev_dir / "integration" / source_path).write_text(source_text)
        (rev_dir / "integration" / manifest_path).write_text(manifest_text)
        (rev_dir / "1/candidate.cpp").write_text(source_text)

        with patch("review.ROOT", self.root):
            patch_text = review.patch(files)
            digest = hashlib.sha256(patch_text.encode()).hexdigest()
            (rev_dir / "candidate.patch").write_text(patch_text)
            (rev_dir / "integration.json").write_text(json.dumps(dict(
                branch="automated/matching/test", base=orch_head, commits=[commit])))
            (rev_dir / "summary.json").write_text(json.dumps(dict(
                full_gate_passed=True, patch_sha256=digest, ai_review=True)))
            (rev_dir / "review.json").write_text(json.dumps([dict(
                targets={"0x00000010": 8}, revision=decomp_rev, input=str(rev_dir / "1"),
                assessment=dict(decision="accept", reviews=[dict(verdict=dict(
                    verdict="accept", confidence=0.95, addresses=["0x00000010"],
                    issues=[], requires_human_review=False))]))]))

            for rev in (decomp_rev, orch_head):
                (rev_dir / "1/task.json").write_text(json.dumps(dict(
                    revision=rev, unit=unit, targets={"0x00000010": 8})))
                units = publish.verified_units(rev_dir)
                self.assertEqual(len(units), 1)

            evidence = dict(manifest=dict(unit=unit, targets={"0x00000010": 8}),
                            scores=dict(functions=[dict(address="0x00000010", size=8)]))
            with patch("fresh.ROOT", self.root), \
                 patch("report_outcomes.__file__", str(self.root / "orchestration/report_outcomes.py")), \
                 patch("report_outcomes.coordinator.read_report", return_value=evidence):
                packet, = report_outcomes.packets(rev_dir, attempts=[1])
            outcome = packet["report"]["functions"]["0x00000010"]
            self.assertEqual((outcome["decision"], outcome["commit_sha"]), ("committed", commit))

            (rev_dir / "1/task.json").write_text(json.dumps(dict(
                revision=self.base, unit=unit, targets={"0x00000010": 8})))
            with self.assertRaisesRegex(ValueError, "Unverified unit"):
                publish.verified_units(rev_dir)

    def improvement_fixture(self):
        from improve import make_patch

        path = "decomp/src/exe/existing.cpp"
        old = "// FUNCTION: SpinTires.exe 0x00401000 _f size=8\nint f(int x) {\n    return x + 1;\n}\n"
        new = old.replace("return x + 1;", "return 1 + x;")
        dest = self.root / path
        dest.parent.mkdir(parents=True)
        dest.write_text(old)
        self.git("add", path)
        self.git("commit", "-qm", "tracked source")
        main = self.git("rev-parse", "HEAD")
        self.git("push", "origin", main + ":refs/heads/main")
        dest.write_text(new)
        folder = self.root / "improvement"
        folder.mkdir()
        (folder / "results.json").write_text(json.dumps({"source": path[7:], "revision": main}))
        (folder / "candidate.cpp").write_text(new)
        (folder / "candidate.patch").write_text(make_patch(path[7:], old, new))
        return folder, path, old, new, main

    def test_partial_gain_published_without_exporting_legacy_or_worker_changes(self):
        folder, path, old, new, main = self.improvement_fixture()
        # Pre-existing shared content outside today's publisher contract is untouched.
        baseline = self.root / "decomp/gate_baseline.json"
        baseline.write_text("{}\n")
        self.git("add", "decomp/gate_baseline.json")
        self.git("commit", "-qm", "legacy shared edit")
        legacy = self.git("rev-parse", "HEAD")
        self.git("push", "origin", legacy + ":" + publish.REF)
        scores = {path: ({"name": "exe/existing"}, [{"address": "0x00401000", "size": 8, "before": 20, "percent": 85}])}
        with patch.object(publish, "check_origin"), patch.object(publish, "gate", return_value=self.root), \
             patch.object(publish, "verify_improvements", return_value=scores) as verify, \
             patch.object(publish.critic, "evaluate", return_value={"decision": "accept"}) as reviewer:
            publish.publish([], improvements=[folder], push=True)
            publish.publish([], improvements=[folder], push=True)
        verify.assert_called_once()
        reviewer.assert_called_once()
        tip = publish.heads()[publish.REF]
        self.assertEqual(self.git("diff", "--name-status", legacy, tip), "M\t" + path)
        self.assertEqual(publish.blob(tip, path), new)
        self.assertEqual(publish.heads()["refs/heads/main"], main)
        self.assertEqual((self.root / path).read_text(), new)

    def test_existing_change_requires_gate_and_review(self):
        folder, path, _, _, _ = self.improvement_fixture()
        verified = {path: ({"name": "exe/existing"}, [{"address": "0x00401000", "size": 8, "before": 20, "percent": 85}])}
        for failed, verdict in ((True, "accept"), (False, "human")):
            with patch.object(publish, "check_origin"), patch.object(publish, "gate", return_value=self.root), \
                 patch.object(publish, "verify_improvements", return_value=verified,
                              side_effect=ValueError("regression") if failed else None), \
                 patch.object(publish.critic, "evaluate", return_value={"decision": verdict}) as reviewer:
                with self.assertRaisesRegex(ValueError, "regression|Independent review"):
                    publish.publish([], improvements=[folder], push=True)
                self.assertEqual(reviewer.call_count, int(not failed))
            self.assertNotIn(publish.REF, publish.heads())

    def test_body_scope_and_shared_base_scores(self):
        _, _, old, new, _ = self.improvement_fixture()
        self.assertEqual(list(publish.body_changes(old, new)), ["_f"])
        compact = new.replace("{\n    return 1 + x;\n}", "{ return 1 + x; }")
        self.assertEqual(list(publish.body_changes(old, compact)), ["_f"])
        for tampered in (new.replace("int f", "long f"), new + "int injected;\n",
                         new.replace("return 1 + x;", "} int injected() { return 1;"),
                         new.replace("size=8", "size=9")):
            with self.assertRaises(ValueError):
                publish.body_changes(old, tampered)
        self.assertEqual(publish.scores({"units": [{"name": "exe/existing", "functions": [{"name": "_f"}]}]},
                                        "exe/existing"), {"_f": 0})
        before = {"_f": 20, "_other": 99}
        publish.require_gains(before, {"_f": 85, "_other": 99}, {"_f"})
        with self.assertRaisesRegex(ValueError, "regression"):
            publish.require_gains(before, {"_f": 85, "_other": 98}, {"_f"})
        with self.assertRaisesRegex(ValueError, "strictly improve"):
            publish.require_gains(before, before, {"_f"})
