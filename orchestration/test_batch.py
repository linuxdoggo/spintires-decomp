import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import batch
import profile_turn


SOURCE = """// FUNCTION: Game.dll 0x10000010 A size=3
int f() {
    return 0;
}
// FUNCTION: Game.dll 0x10000020 B size=6
int g()
{
    if (f()) {
        return 2;
    }
    return 3;
}
"""


class BatchTests(unittest.TestCase):
    def test_selects_only_miss(self):
        spans = batch.bodies(SOURCE, ["B"])
        start, end, definition = spans["B"]
        self.assertTrue(definition.startswith("int g()"))
        self.assertEqual(SOURCE[start:end], definition[definition.index("{"):])
        self.assertNotIn("A", spans)
        with self.assertRaises(ValueError):
            batch.bodies(SOURCE, ["missing"])

    def test_rejects_bad_replies(self):
        for bodies in [["{} void extra() {}"], ["{ #include <a> }"], ["{ volatile int x; }"],
                       ["{ __asm {} }"], ["{ {}"], ["{}"] * 4, "bad"]:
            with self.assertRaises(ValueError):
                list(batch.alternatives(json.dumps({"a": bodies}), {"a": "A"}))
        with self.assertRaises(ValueError):
            list(batch.alternatives('{"wrong":[]}', {"a": "A"}))

    def test_private_scoring_preserves_source_and_ignores_regressions(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            path = root / "decomp/src/file.cpp"
            path.parent.mkdir(parents=True)
            (root / "tools").mkdir()
            path.write_text(SOURCE)
            ann = {"B": {"address": "0x10000020"}}
            base = (path, "Game.dll", ann, {"A": 100, "B": 85})
            reply = json.dumps({"0x10000020": ["{ return 1; }", "{ return 4; }", "{ return 5; }"]})
            rows = [(path, "Game.dll", ann, scores) for scores in
                    ({"A": 90, "B": 100}, {"A": 100, "B": 99}, {"A": 100, "B": 100})]
            with patch("handoff.build_unit", side_effect=rows):
                scores = batch.evaluate(root, "unit", base, batch.bodies(SOURCE, ["B"]), reply, root)
            self.assertEqual(scores["B"], 100)
            self.assertIn("return 5;", (root/"candidate.cpp").read_text())
            self.assertEqual(path.read_text(), SOURCE)

    def test_timeline_does_not_dump_tool_text(self):
        rows = [dict(started_ms=t, input_tokens=1, cached_input_tokens=0,
                     output_tokens=1, reasoning_tokens=0) for t in (1, 3)]
        events = [dict(Type="tool", Timestamp=2, ToolStatus="failed", ToolResult="secret")]
        result = profile_turn.timeline(rows, events)
        self.assertEqual(result[0]["preceding_tools"], 0)
        self.assertEqual(result[1]["result_bytes"], 6)
        self.assertEqual(result[1]["failed_tools"], 1)
        self.assertNotIn("secret", str(result))

    def test_batch_resume_uses_requested_effort_and_detects_concurrent_edit(self):
        import escalate
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "decomp/build").mkdir(parents=True)
            path = root / "file.cpp"
            path.write_text(SOURCE)
            before = (path, "Game.dll", {}, {"B": 85})

            def propose(folder, prompt, timeout, effort):
                self.assertEqual(effort, "low")
                path.write_text("external edit")
                return "{}"

            with patch("escalate.build_unit", return_value=before), \
                    patch("batch.packet", return_value=("prompt", {})), \
                    patch("batch.propose", side_effect=propose), \
                    patch("escalate.run") as interactive:
                with self.assertRaisesRegex(ValueError, "Source changed"):
                    escalate.pipeline(root, "unit", None, 150, batch_effort="low")
                interactive.assert_not_called()
            self.assertEqual(path.read_text(), "external edit")


class GuardTests(unittest.TestCase):
    def test_signed_local_early_return(self):
        import permute
        source = "int f() { int value = candidate; if (value < 0) return 1; field = value; return 0; }"
        variants = list(permute.alternatives(source))
        self.assertEqual(len(variants), 1)
        self.assertIn("if (value >= 0) {\n        field = value;\n        return 0;", variants[0])
        self.assertTrue(variants[0].endswith("return 1;\n}"))
        for unsafe in ("float value", "unsigned int value", "volatile int value"):
            self.assertEqual(list(permute.alternatives(source.replace("int value", unsafe))), [])
