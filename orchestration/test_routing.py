import contextlib
import io
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch, Mock

import escalate
import handoff
import worker
import decomp_build as build


class RoutingTests(unittest.TestCase):
    def test_diff_limits_build(self):
        for flag in ("--diff", "--diff-text"):
            with self.subTest(flag=flag), contextlib.ExitStack() as stack:
                def mock(name, **kwargs):
                    return stack.enter_context(patch(name, **kwargs))
                mock("sys.argv", new=["build", flag, "exe/x", "symbol"])
                mock("decomp_build.load_units", return_value=[
                    dict(name=f"exe/{n}", module="SpinTires.exe", source=f"{n}.cpp")
                    for n in ("a", "x", "z")])
                mock("decomp_build.detect_compiler", return_value=("msvc9", Path("cl.exe")))
                mock("decomp_build.parse_annotations", return_value=[dict(symbol="symbol")])
                mock("decomp_extract.extract_unit")
                compile_unit = mock("decomp_build.compile_unit")
                config = mock("decomp_build.write_objdiff_config")
                mock("decomp_build.print_diff_text")
                mock("decomp_build.subprocess.run")
                build.main()
                compile_unit.assert_called_once()
                self.assertEqual(compile_unit.call_args.args[2].name, "x.cpp")
                config.assert_not_called()

    def test_conflicting_targets(self):
        with patch("sys.argv", ["build", "--unit", "a", "--diff-text", "b", "s"]), \
                contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
            build.main()

    def test_no_escalation_when_exact(self):
        root = Path("/trial")
        baseline = (root / "decomp/a.cpp", "Game.dll", {}, {"one": 100})
        with patch.object(escalate, "build_unit", return_value=baseline), \
                patch.object(escalate, "run") as run:
            escalate.pipeline(root, "a", "task", 60)
            run.assert_called_once_with(root, "low", "task", 60)

    def test_stops_on_timeout(self):
        with patch.object(escalate, "run", side_effect=TimeoutError) as run, \
                self.assertRaises(TimeoutError):
            escalate.pipeline(Path("/trial"), "a", "task", 60)
        self.assertEqual(run.call_count, 1)

    def test_only_misses_sent(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            base = (root / "decomp/a.cpp", "Game.dll", {"miss": {"address": "0x1234"}},
                    {"perfect": 100, "miss": 70})
            with patch("handoff.subprocess.check_output",
                       return_value="TARGET (1B):\n  !! x\nBASE (1B):\n  !! y") as diff:
                text = handoff.prepare(root, "a", base)
            self.assertNotIn("perfect", text)
            self.assertIn("0x1234 miss", text)
            self.assertEqual(diff.call_count, 1)
            self.assertEqual(escalate.compare(base, (*base[:3], {"perfect": 100, "miss": 100})), ["miss"])
            with self.assertRaises(ValueError):
                escalate.compare(base, (*base[:3], {"perfect": 99, "miss": 100}))

    def test_stop_retries_and_waits_for_stable_accounting(self):
        with patch.object(worker, "stop") as stop, patch.object(worker.time, "sleep"), \
                patch.object(worker, "idle", side_effect=[False, True, True, True]), \
                patch.object(worker, "account", side_effect=[(1,), (2,), (2,)]):
            proc = Mock()
            self.assertEqual(worker.settle("session", proc, True, quiet=0), 2)
            self.assertEqual(stop.call_count, 2)
            stop.assert_called_with("session", proc)

    def test_unconfirmed_stop_is_a_failure(self):
        with patch.object(worker, "stop"), self.assertRaises(RuntimeError):
            worker.settle("session", Mock(), True, limit=0)
