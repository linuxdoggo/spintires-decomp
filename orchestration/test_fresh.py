from pathlib import Path
import subprocess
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

    def test_prepare_unique_unit_names(self):
        row = dict(status="ok", heuristic="0", bytes="16")
        index = {0x00401000: row, 0x00402000: row, 0x10003000: row}
        with tempfile.TemporaryDirectory() as d, patch.object(fresh, "ROOT", Path(d)), \
                patch.object(fresh.byte_gate, "check_hash_contract"), \
                patch.object(fresh.decomp_inspect, "load_tsv", return_value=index), \
                patch.object(fresh.decomp_inspect, "PEInfo"), \
                patch.object(fresh.decomp_inspect, "disasm_func", side_effect=lambda *a: print("ret")), \
                patch.object(fresh, "check_owners"), \
                patch.object(fresh.subprocess, "check_output", return_value="abc123\n"):
            (Path(d) / "decomp").mkdir()
            _, unit1, _, _ = fresh.prepare("SpinTires.exe", [0x00402000, 0x00401000], True)
            _, unit2, _, _ = fresh.prepare("SpinTires.exe", [0x00402000], True)
            _, unit3, _, _ = fresh.prepare("Game.dll", [0x10003000], False)
            self.assertEqual(unit1["name"], "exe/match_00401000")
            self.assertEqual(unit1["source"], "src/exe/match_00401000.cpp")
            self.assertEqual(unit2["name"], "exe/match_00402000")
            self.assertEqual(unit2["source"], "src/exe/match_00402000.cpp")
            self.assertEqual(unit3["name"], "game/match_10003000")
            self.assertEqual(unit3["source"], "src/game/match_10003000.cpp")

    def test_capture_stdout_thread_safe(self):
        from concurrent.futures import ThreadPoolExecutor
        from io import StringIO
        import threading
        barrier = threading.Barrier(2)

        def capture(label):
            buf = StringIO()
            with fresh._capture_stdout(buf):
                barrier.wait(timeout=5)
                print(label)
                barrier.wait(timeout=5)
            return buf.getvalue()

        with ThreadPoolExecutor(2) as pool:
            a, b = list(pool.map(capture, ["first", "second"]))
        self.assertEqual(a, "first\n")
        self.assertEqual(b, "second\n")

    def test_decomp_revision_ignores_orchestration_only_commits(self):
        with tempfile.TemporaryDirectory() as d:
            repo = Path(d)
            def git(*args):
                return subprocess.check_output(["git", *args], cwd=repo, text=True).strip()
            git("init", "-q", "-b", "main")
            git("config", "user.email", "test@example.invalid")
            git("config", "user.name", "Test")
            git("commit", "--allow-empty", "-qm", "empty")
            c0 = git("rev-parse", "HEAD")
            self.assertEqual(fresh.decomp_revision(root=repo), c0)

            (repo / "decomp/src").mkdir(parents=True)
            (repo / "decomp/src/a.cpp").write_text("int a() { return 1; }\n")
            git("add", "decomp/src/a.cpp")
            git("commit", "-qm", "decomp change")
            c1 = git("rev-parse", "HEAD")
            self.assertEqual(fresh.decomp_revision(root=repo), c1)

            (repo / "orchestration").mkdir()
            (repo / "orchestration/doc.md").write_text("note\n")
            git("add", "orchestration/doc.md")
            git("commit", "-qm", "orchestration only")
            c2 = git("rev-parse", "HEAD")
            self.assertEqual(fresh.decomp_revision(root=repo), c1)
            self.assertEqual(fresh.decomp_revision(c2, root=repo), c1)
            self.assertTrue(fresh.same_decomp_revision(c1, root=repo))
            self.assertTrue(fresh.same_decomp_revision(c2, root=repo))
            self.assertFalse(fresh.same_decomp_revision(c0, root=repo))

            (repo / "tools").mkdir()
            (repo / "tools/check.py").write_text("pass\n")
            git("add", "tools/check.py")
            git("commit", "-qm", "tools change")
            c3 = git("rev-parse", "HEAD")
            self.assertEqual(fresh.decomp_revision(root=repo), c3)
            self.assertFalse(fresh.same_decomp_revision(c2, root=repo))
