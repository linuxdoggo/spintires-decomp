from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import fresh
import permute


class FreshTests(unittest.TestCase):
    def test_selection(self):
        row = dict(status="ok", heuristic="0", bytes="10")
        index = {16: row, 20: row, 32: row, 50: dict(row, heuristic="1"),
                 60: dict(row, status="bad"), 70: dict(row, bytes="513")}
        self.assertEqual(list(fresh.targets(index, [32, 16])), [16, 32])
        for bad in ([], [20, 20], [16, 20], [50], [60], [70], [100], list(range(6))):
            with self.assertRaises(ValueError):
                fresh.targets(index, bad)

    def test_unregistered_overlap(self):
        with tempfile.TemporaryDirectory() as d, patch.object(fresh, "ROOT", Path(d)), \
                patch.object(fresh.decomp_build, "load_units", return_value=[]):
            path = Path(d) / "decomp/src/temp.cpp"
            path.parent.mkdir(parents=True)
            path.write_text("// FUNCTION: Game.dll 0x10000010 A size=6\n")
            for va in (0x1000000f, 0x10000010, 0x10000015):
                with self.assertRaisesRegex(ValueError, "overlapping"):
                    fresh.check_owners("Game.dll", {va: 2}, {})
            fresh.check_owners("Game.dll", {0x10000016: 2}, {})

    def test_source_contract(self):
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "test.cpp"
            line = "// FUNCTION: Game.dll 0x10000010 A size=6\n"
            def validate(text):
                path.write_text(text)
                fresh.validate(path, "Game.dll", {0x10000010: 6})
            validate(line)
            for bad in ("", line * 2, line.replace("6", "5"), line.replace("10 A", "11 A"),
                        line.replace("Game.dll", "SpinTires.exe"), line + "// RELOC: 0 DIR32 foo"):
                with self.assertRaises(ValueError):
                    validate(bad)

    def test_one_independent_swap(self):
        source = "int F(u32 v) const {\n    u32 a = v >> 1;\n    u32 b = (v & 7) + 1;\n}"
        self.assertEqual(list(permute.swaps(source)),
                         ["{\n    u32 b = (v & 7) + 1;\n    u32 a = v >> 1;\n}"])
        for bad in ("a + v", "v++", "v = 0", "read(v)", "*v", "v /* comment */"):
            self.assertEqual(list(permute.swaps(source.replace("v >> 1", bad))), [])
        self.assertEqual(list(permute.swaps(source.replace("(v & 7)", "a"))), [])
        self.assertEqual(list(permute.swaps(source.replace("u32 a", "if (v)\n    u32 a"))), [])

    def test_float_permutation_preserves_nested_return(self):
        source = ("float F() const {\n"
                  "    if (value == 0.0f) {\n"
                  "        return 0.0f;\n"
                  "    }\n"
                  "    return 1.0f / value;\n"
                  "}\n")
        expected = ("{\n    if (value == 0.0f) {\n        return 0.0f;\n    }\n"
                    "    float resultValue = 1.0f / value;\n    return resultValue;\n}")
        self.assertEqual(list(permute.alternatives(source)), [expected])
        nested_only = source.replace("    return 1.0f / value;", "    throw 1;")
        self.assertEqual(list(permute.alternatives(nested_only)), [])
