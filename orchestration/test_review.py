import unittest
from unittest.mock import patch
import review


class ReviewTests(unittest.TestCase):
    def setUp(self):
        self.row = dict(symbol="good", raw_exact=True, percent=100, relocations=0)
        self.good = "// FUNCTION: Game.dll 0x10001000 good size=8\nint good() {\n    return 7;\n}\n"
        self.bad = "// FUNCTION: Game.dll 0x10001008 bad size=9\nint bad() {\n    return 2;\n}\n"

    def test_exact_requires_three_checks(self):
        for change in (dict(percent=99.99), dict(raw_exact=False), dict(relocations=1)):
            self.assertFalse(review.exact(dict(self.row, **change)))

    def test_prune_preserves_transitive_dependencies(self):
        text = ("struct Value { int x; };\nstruct Owner { Value v; };\n"
                "// omitted type\nstruct Dead { int x; };\nDECOMP_OFFSET_ASSERT(Dead, x, 0);\n"
                "Owner copy(Owner value) { return value; }\n")
        result = review.prune(text)
        self.assertNotIn("Dead", result)
        self.assertNotIn("omitted", result)
        self.assertIn("struct Value", result)
        self.assertIn("struct Owner", result)

    def test_prune_separate_layout_checks(self):
        src = ("struct Unused { int ignored; };\nstruct Used { int value; };\n"
               "DECOMP_OFFSET_ASSERT(Unused, ignored, 0);\n"
               "DECOMP_OFFSET_ASSERT(Used, value, 0);\nint read(Used* v) { return v->value; }\n")
        result = review.prune(src)
        self.assertNotIn("Unused", result)
        self.assertIn("DECOMP_OFFSET_ASSERT(Used", result)

    def test_quality_keeps_independent_match(self):
        rows = [dict(self.row, address="0x10001000", size=8),
                dict(self.row, symbol="bad", address="0x10001008", size=9)]
        source = '#include "decomp_macros.h"\n' + self.good + self.bad.replace(
            "return 2;", "volatile int temp = 2; return temp;")
        text, keep, issues = review.screen(source, rows)
        self.assertIn(self.good, text)
        self.assertNotIn("volatile", text)
        self.assertEqual(keep, {0x10001000:8})
        self.assertTrue(issues)

    def test_partial(self):
        rows = [self.row, dict(self.row, symbol="bad", relocations=1)]
        for text in [self.good + self.bad, self.bad + self.good]:
            result = review.subset(text, rows)
            self.assertIn(self.good, result)
            self.assertNotIn("bad", result)

    def test_ambiguous_definition(self):
        with self.assertRaises(ValueError):
            review.subset(self.bad.replace("}", "  }"), [dict(self.row, symbol="bad", percent=80)])

    def test_patch_checks_without_applying(self):
        with patch("review.subprocess.run") as git:
            text = review.patch({"decomp/src/game/match_deadbeef.cpp": self.good})
            self.assertIn("new file mode", text)
            self.assertEqual(git.call_args.args[0], ["git", "apply", "--check", "-"])

    def test_existing_destination(self):
        with self.assertRaises(ValueError):
            review.patch({"decomp/units.json": "{}"})


class ApprovalTests(unittest.TestCase):
    def setUp(self):
        import tempfile
        from pathlib import Path
        import hashlib
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.data = review.patch({"decomp/src/game/match_deadbeef.cpp": "example\n"})
        (self.root / "candidate.patch").write_text(self.data)
        (self.root / "review.json").write_text('[{"input":"example","targets":{"0x10":8}}]')
        self.digest = hashlib.sha256(self.data.encode()).hexdigest()

    def test_digest_required(self):
        with patch("review.review") as rebuild, self.assertRaises(ValueError):
            review.integrate(self.root, "no")
        rebuild.assert_not_called()

    def test_changed_candidate_refused(self):
        new = self.root / "new"
        new.mkdir()
        (new / "candidate.patch").write_text("different")
        with patch("review.review", return_value=new), patch("review.subprocess.run") as git:
            with self.assertRaises(ValueError):
                review.integrate(self.root, self.digest)
            git.assert_not_called()

    def test_applies_only_to_disposable_tree(self):
        import subprocess
        tmp = self.root / "repo"
        tmp.mkdir()
        subprocess.run(["git","init","-q"], cwd=tmp, check=True)
        with patch("review.ROOT", tmp), patch("review.review", return_value=self.root) as rebuild:
            review.integrate(self.root, self.digest)
            self.assertTrue(rebuild.call_args.kwargs["full_gate"])
            self.assertEqual((tmp / "decomp/src/game/match_deadbeef.cpp").read_text(), "example\n")


class CombinedGateTests(unittest.TestCase):
    def setUp(self):
        import tempfile
        from pathlib import Path
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        (self.root / "decomp/build").mkdir(parents=True)

    def test_failed_gate_withholds_patch(self):
        import json
        task = {"unit":{"module":"SpinTires.exe"}, "targets":{"0x00401000":8}, "revision":"abc"}
        files = {"decomp/src/exe/match_00401000.cpp":"example\n"}
        with patch("review.ROOT", self.root), patch("review.candidate", return_value=(task, None, files)), \
                patch("review.gate", side_effect=ValueError("gate failed")), \
                patch("review.patch", return_value="draft"):
            with self.assertRaisesRegex(ValueError, "gate failed"):
                review.review([self.root], full_gate=True)
        out = next((self.root / "decomp/build").glob("review-*"))
        self.assertFalse((out / "candidate.patch").exists())
        self.assertFalse(json.loads((out / "summary.json").read_text())["full_gate_passed"])

    def test_combined_raw_mismatch_blocks_even_with_perfect_objdiff(self):
        import json
        unit = {"name":"exe/test", "module":"SpinTires.exe", "source":"src/exe/test.cpp"}
        files = {"decomp/units.d/test.json":json.dumps({"units":[unit]})}
        row = dict(name="exe/test", functions=[dict(name="func", fuzzy_match_percent=100)])
        (self.root / "decomp/build/report.json").write_text(json.dumps({"units":[row]}))
        with patch("fresh.decomp_build.parse_annotations", return_value=[{"symbol":"func"}]), \
                patch("diagnose.raw_checks", return_value={"func":dict(raw_exact=False, relocations=0)}):
            with self.assertRaisesRegex(ValueError, "lost exactness"):
                review.verify_combined(self.root, files)
