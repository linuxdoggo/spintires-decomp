import hashlib
import json
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch

import critic
import integration
import review


def verdict(**changes):
    return dict(dict(verdict="accept", confidence=.95, addresses=["0x00401000"],
                     issues=[], suggestions=[], requires_human_review=False,
                     rationale="Verified argument access"), **changes)


class CriticTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)

    def test_strict_verdict(self):
        valid = verdict()
        self.assertEqual(critic.parse(json.dumps(valid), valid["addresses"]), valid)
        for changes in (dict(confidence=True), dict(confidence=float("nan")), dict(confidence=2),
                        dict(issues=""), dict(addresses=[]), dict(addresses=valid["addresses"]*2),
                        dict(requires_human_review=0), dict(rationale=""), dict(extra="x")):
            with self.assertRaises(ValueError):
                critic.parse(json.dumps(verdict(**changes)), valid["addresses"])
        with self.assertRaises(ValueError):
            critic.parse('{"verdict":"reject",'+json.dumps(valid)[1:], valid["addresses"])

    def test_holds(self):
        self.assertEqual(critic.decision(verdict()), "accept")
        self.assertEqual(critic.decision(verdict(verdict="reject")), "reject")
        for change in (dict(confidence=.89), dict(issues=["ABI"]), dict(requires_human_review=True),
                       dict(verdict="uncertain")):
            self.assertEqual(critic.decision(verdict(**change)), "human")

    def test_blind_second_opinion(self):
        def fake(cwd, effort, prompt, timeout, *, model, reply, on_ready, on_complete):
            self.assertEqual(effort, "high")
            self.assertEqual(list(cwd.iterdir()), [])
            self.assertNotIn("previous findings", prompt)
            on_ready("id")
            reply.write(json.dumps(verdict(confidence=.85, rationale="previous findings")
                                   if model == critic.worker.MODEL else verdict()))
            on_complete()
        (self.root / "scores.json").write_text("{}")
        with patch("critic.worker.run", side_effect=fake) as run, patch("runner.usage", return_value=None), \
                patch("critic.packet", return_value="source and assembly"):
            result = critic.evaluate(self.root, {"targets":verdict()["addresses"]}, "src", second="other")
            self.assertEqual(run.call_count, 2)
            self.assertNotEqual(run.call_args_list[0].args[0], run.call_args_list[1].args[0])
            self.assertEqual(result["decision"], "human")
            self.assertEqual(result["reviews"][1]["decision"], "accept")

    def test_malformed_reply_does_not_pass(self):
        with patch("critic.worker.run"):
            result = critic.ask(self.root / "test", "packet", [], "model", 1)
        self.assertEqual(result["decision"], "human")
        self.assertIn("error", result)

    def test_duplicate_names(self):
        header = self.root / "decomp/include/layout.h"
        header.parent.mkdir(parents=True)
        header.write_text("struct Existing { int key; };")
        units = []
        for name, kind in [("a","New"), ("b","New"), ("c","Existing"), ("d","Fine")]:
            units.append(({"unit":{"source":name}}, {"decomp/"+name:"struct "+kind+" {};"}, {"decision":"accept"}))
        with patch("critic.ROOT", self.root):
            critic.check_conflicts(units)
        self.assertEqual([u[2]["decision"] for u in units], ["human","human","human","accept"])

    def test_branch_isolation(self):
        def git(*args):
            return subprocess.check_output(["git", *args], cwd=self.root, text=True).strip()
        git("init","-q")
        git("config","user.name","Test")
        git("config","user.email","test@example.invalid")
        git("commit","--allow-empty","-qm","Base")
        base = git("rev-parse","HEAD")
        folder = self.root / ".git/review-test"
        folder.mkdir()
        units = []
        for i in range(2):
            path = f"decomp/src/exe/match_{i}.cpp"
            dest = folder / "integration" / path
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_text("example\n")
            task = dict(revision=base, targets={"0x00401000":8}, retail_sha256="hash", unit={"name":str(i)})
            row = dict(verdict=verdict(), model="test", effort="high", evidence_sha256="test")
            units.append((task, {path:dest.read_text()}, dict(decision="accept", reviews=[row])))
        with patch("integration.ROOT",self.root), patch("review.ROOT",self.root):
            digest = hashlib.sha256(review.patch({k:v for _,files,_ in units for k,v in files.items()}).encode()).hexdigest()
            summary = folder / "summary.json"
            summary.write_text(json.dumps(dict(full_gate_passed=False, patch_sha256=digest)))
            with self.assertRaises(ValueError):
                integration.publish(folder, units)
            summary.write_text(json.dumps(dict(full_gate_passed=True, patch_sha256=digest)))
            branch = integration.publish(folder, units)
            self.assertEqual(git("rev-parse","HEAD"), base)
            self.assertEqual(git("status","--porcelain"), "")
            self.assertEqual(git("rev-list","--count",base+".."+branch), "2")
            self.assertEqual(git("show",branch+":decomp/src/exe/match_1.cpp"), "example")


class FilterTests(unittest.TestCase):
    def test_patch_and_gate_exclude_rejected_and_conflicting_units(self):
        def candidate(folder, out, **kwargs):
            i = int(folder.name)
            path = f"src/example{i}.cpp"
            name = "Clash" if i in (3, 4) else f"Type{i}"
            task = dict(revision="base", targets={hex(i*16):8},
                        unit=dict(module="Game.dll", source=path))
            return task, [], {"decomp/"+path:f"struct {name} {{}};\n", f"decomp/units.d/{i}.json":"{}\n"}

        with tempfile.TemporaryDirectory() as work:
            root = Path(work)
            (root/"decomp/build").mkdir(parents=True)
            decisions = [dict(decision=d, reviews=[]) for d in ("accept","reject","accept","accept")]
            with patch("review.ROOT", root), patch("critic.ROOT", root), \
                    patch("review.candidate", side_effect=candidate), \
                    patch("critic.evaluate", side_effect=decisions), patch("review.gate") as gate, \
                    patch("review.subprocess.run"):
                out = review.review([root/str(i) for i in range(1,5)], ai_review=True, full_gate=True)
            self.assertEqual(list(gate.call_args.args[1]), ["decomp/src/example1.cpp","decomp/units.d/1.json"])
            summary = json.loads((out/"summary.json").read_text())
            self.assertEqual(summary["functions"], 1)
            self.assertEqual(summary["ai_review"]["units"], {"accept":1,"human":2,"reject":1})
