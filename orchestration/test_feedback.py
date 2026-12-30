import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import Mock, patch

import feedback

VA = "0x10001000"
TASK = dict(targets={VA: 8}, unit=dict(module="Game.dll", no_sse2=False))


def rejection(issue, human=False):
    return dict(decision="reject", reviews=[dict(decision="reject", verdict=dict(verdict="reject",
        issues=[issue], requires_human_review=human))])


class FeedbackTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        (self.root / "candidate.cpp").write_text("original")
        (self.root / "session.txt").write_text("fake")
        (self.root / "scores.json").write_text(json.dumps(dict(functions=[])))
        self.history = []
        self.reject = rejection(VA + " safety: invalid shift")
        self.assess = Mock(return_value=dict(decision="accept"))

    def run_loop(self, result, replies, failures=None):
        with patch("feedback.fresh.prepare", return_value=(self.root, {}, {}, "assembly")), \
                patch("feedback.batch.propose", side_effect=replies) as propose, \
                patch("feedback.verify", side_effect=failures), patch("runner.usage", return_value={}):
            feedback.recover(self.root, TASK, result, self.history, self.assess)
        return propose

    def test_scoped_repair_and_fresh_assessment(self):
        call = self.run_loop(self.reject, ["new"])
        self.assertIn("invalid shift", call.call_args.args[1])
        self.assess.assert_called_once_with(self.root, {VA})
        self.assertEqual(self.history[0]["decision"], "accept")
        self.assertEqual(self.reject["decision"], "reject")

    def test_no_retry_for_uncertainty_or_bad_scope(self):
        for result in [rejection("unstructured"), rejection("unit abi: ownership"),
                       rejection("unit layout: unknown"), rejection("0x10001001 safety: shift"),
                       rejection("unit cleanup: dead", human=True), dict(decision="human", reviews=[])]:
            self.run_loop(result, []).assert_not_called()

    def test_inconsistent_accept_only_allows_independent_split(self):
        result = rejection(VA + " cleanup: unused declaration")
        result["decision"] = result["reviews"][0]["decision"] = "human"
        verdict = result["reviews"][0]["verdict"]
        verdict.update(verdict="accept", confidence=.94)
        with patch("feedback.salvage", return_value=None) as salvage:
            self.run_loop(result, []).assert_not_called()
            self.assertEqual(salvage.call_args.args[-1], {VA})
            for changes in (dict(confidence=.8), dict(verdict="uncertain"),
                            dict(requires_human_review=True)):
                held = dict(result, reviews=[dict(verdict=dict(verdict, **changes))])
                self.assertFalse(feedback.findings(held, {VA}))

    def test_repeat_and_budget(self):
        self.assess.return_value = rejection(VA + " safety: still wrong")
        self.assertEqual(self.run_loop(self.reject, ["one"]).call_count, 1)
        self.history.clear()
        self.assess.reset_mock()
        calls = self.run_loop(self.reject, ["one", "two"], [ValueError("lost bytes")]*2)
        self.assertEqual(calls.call_count, 2)
        self.assertIn("lost bytes", calls.call_args.args[1])
        self.assess.assert_not_called()

    def test_no_resubmission(self):
        self.run_loop(self.reject, [" original "])
        self.assess.assert_not_called()

    def test_conflicting_type_removed_with_its_only_user(self):
        text = ('#include "decomp_macros.h"\nstruct Dead { int field; };\n'
                '// FUNCTION: Game.dll 0x10001000 good size=8\nint good() {\n    return 7;\n}\n'
                '// FUNCTION: Game.dll 0x10001008 bad size=9\nint bad(Dead* d) {\n    return d->field;\n}\n')
        rows = [dict(symbol=s, address=a, size=n, percent=100, raw_exact=True, relocations=0)
                for s, a, n in [("good", VA, 8), ("bad", "0x10001008", 9)]]
        clean, keep = feedback.salvage(text, rows, {"type Dead"}, set())
        self.assertEqual(keep, {VA})
        self.assertNotIn("Dead", clean)
        self.assertIsNone(feedback.salvage(text, rows, {"type Dead"}, {VA}))

    def test_patch_uses_only_rebuilt_source_and_counts_repair(self):
        import review
        (self.root / "decomp/build").mkdir(parents=True)
        task = dict(TASK, revision="base", unit=dict(TASK["unit"], source="src/example.cpp"))

        def candidate(folder, destination, **kwargs):
            destination.mkdir()
            src = "original" if folder.name == "initial" else "new"
            (destination / "candidate.cpp").write_text(src)
            (destination / "scores.json").write_text('{"functions":[]}')
            return task, [], {"decomp/src/example.cpp": src + "\n", "decomp/units.d/example.json": "{}\n"}

        self.reject["reviews"][0].update(model="fake", usage={"groups":[{"total_tokens":5}]})
        self.reject["reviews"][0]["verdict"].update(verdict="reject", confidence=.99,
                                                    suggestions=[], rationale="unsafe")
        with patch("review.ROOT", self.root), patch("critic.ROOT", self.root), \
                patch("review.candidate", side_effect=candidate), \
                patch("feedback.fresh.prepare", return_value=(self.root, {}, {}, "assembly")), \
                patch("feedback.batch.propose", return_value="new"), patch("feedback.verify"), \
                patch("runner.usage", return_value={"groups":[{"total_tokens":7}]}), \
                patch("critic.evaluate", side_effect=[self.reject, dict(decision="accept", reviews=[])]), \
                patch("review.gate") as gate:
            out = review.review([self.root / "initial"], ai_review=True, full_gate=True, repair_rejected=True)
        self.assertEqual(gate.call_args.args[1]["decomp/src/example.cpp"], "new\n")
        summary = json.loads((out / "summary.json").read_text())
        self.assertEqual(summary["functions"], 1)
        self.assertEqual(summary["ai_review"]["metered_tokens"], 12)
        items = json.loads((out / "review.json").read_text())
        self.assertEqual(items[1]["rework_of"], 1)
        self.assertEqual(items[1]["input"], str(self.root))
