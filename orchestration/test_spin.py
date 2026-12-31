import io
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

import spin


class SpinConfigTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.repo = Path(tmp.name)
        subprocess.run(["git", "init", "-q"], cwd=self.repo, check=True)

    def test_config_write_read_and_tilde_expansion(self):
        with patch.object(spin, "ORCH", self.repo), \
             patch("sys.stdout", new_callable=io.StringIO) as out:
            rc = spin.main([
                "config",
                "--worker-profile", "~/.config/spin/sloptires/alice.json",
                "--research-profile", "~/.config/spin/sloptires/alice-research.json",
                "--reader-profile", "~/.config/spin/sloptires/alice-reader.json",
                "--publish", "true",
            ])
        self.assertEqual(rc, 0)
        cfg = spin.load_config(cwd=self.repo)
        home = Path.home()
        self.assertEqual(cfg["worker"], home / ".config/spin/sloptires/alice.json")
        self.assertEqual(cfg["research"], home / ".config/spin/sloptires/alice-research.json")
        self.assertEqual(cfg["reader"], home / ".config/spin/sloptires/alice-reader.json")
        self.assertEqual(cfg["publish"], "true")
        output = out.getvalue()
        self.assertIn("spintires.workerProfile =", output)
        self.assertIn("spintires.publishVerified = true", output)

    def test_resolve_profile_prefers_cli_override(self):
        cfg = {"worker": Path("/cfg/worker.json")}
        args = spin.build_parser().parse_args(["--worker-profile", "~/override.json", "status"])
        self.assertEqual(spin.resolve_profile(args, "worker", cfg), Path.home() / "override.json")

        args_after = spin.build_parser().parse_args(["status", "--worker-profile", "~/after.json"])
        self.assertEqual(spin.resolve_profile(args_after, "worker", cfg), Path.home() / "after.json")


class SpinCommandBuilderTests(unittest.TestCase):
    def setUp(self):
        self.cfg = {
            "worker": Path("/profiles/worker.json"),
            "research": Path("/profiles/research.json"),
            "reader": Path("/profiles/reader.json"),
            "publish": "true",
        }

    def test_enqueue_preview_and_commit_modes(self):
        parser = spin.build_parser()
        args = parser.parse_args(["enqueue", "--count", "8", "--batch-size", "2", "--no-sse2", "--pack"])
        cmd = spin.build_enqueue_cmd(self.cfg["worker"], args)
        self.assertEqual(cmd[:4], [sys.executable, str(spin.ORCH / "schedule.py"), "--remote", "/profiles/worker.json"])
        self.assertIn("--count", cmd)
        self.assertIn("8", cmd)
        self.assertIn("--batch-size", cmd)
        self.assertIn("2", cmd)
        self.assertIn("--no-sse2", cmd)
        self.assertIn("--pack", cmd)
        self.assertNotIn("--enqueue", cmd)

        args_enq = parser.parse_args(["enqueue", "--module", "Game.dll", "--min-size", "24", "--max-size", "80", "--enqueue"])
        cmd_enq = spin.build_enqueue_cmd(self.cfg["worker"], args_enq)
        self.assertIn("--enqueue", cmd_enq)
        self.assertIn("Game.dll", cmd_enq)
        self.assertIn("24", cmd_enq)
        self.assertIn("80", cmd_enq)

    def test_run_defaults_and_overrides(self):
        with patch.object(spin, "load_config", return_value=self.cfg), \
             patch.object(spin, "_exec", return_value=0) as mock_exec:
            rc = spin.main(["run", "--workers", "2", "--limit", "4"])
        self.assertEqual(rc, 0)
        cmd = mock_exec.call_args[0][0]
        self.assertEqual(cmd[:4], [sys.executable, str(spin.ORCH / "runner.py"), "--remote", "/profiles/worker.json"])
        self.assertIn("--workers", cmd)
        self.assertEqual(cmd[cmd.index("--workers") + 1], "2")
        self.assertEqual(cmd[cmd.index("--limit") + 1], "4")
        self.assertIn("--skip-rejected", cmd)
        self.assertIn("--repair-rejected", cmd)
        self.assertIn("--auto-commit", cmd)
        self.assertNotIn("--local-only", cmd)
        self.assertNotIn("--no-research", cmd)

        with patch.object(spin, "load_config", return_value=self.cfg), \
             patch.object(spin, "_exec", return_value=0) as mock_exec:
            spin.main([
                "run", "--no-auto-commit", "--local-only", "--no-research",
                "--research-limit", "3", "--effort", "high", "--timeout", "240",
            ])
        cmd2 = mock_exec.call_args[0][0]
        self.assertNotIn("--auto-commit", cmd2)
        self.assertNotIn("--repair-rejected", cmd2)
        self.assertIn("--skip-rejected", cmd2)
        self.assertIn("--local-only", cmd2)
        self.assertIn("--no-research", cmd2)
        self.assertEqual(cmd2[cmd2.index("--research-limit") + 1], "3")
        self.assertEqual(cmd2[cmd2.index("--effort") + 1], "high")
        self.assertEqual(cmd2[cmd2.index("--timeout") + 1], "240")

    def test_run_validates_bounds(self):
        with patch.object(spin, "load_config", return_value=self.cfg), \
             patch("sys.stderr", new_callable=io.StringIO):
            with self.assertRaises(SystemExit):
                spin.main(["run", "--workers", "5"])
            with self.assertRaises(SystemExit):
                spin.main(["run", "--workers", "0"])
            with self.assertRaises(SystemExit):
                spin.main(["run", "--research-limit", "11"])

    def test_research_command_and_bounds(self):
        with patch.object(spin, "load_config", return_value=self.cfg), \
             patch.object(spin, "_exec", return_value=0) as mock_exec:
            rc = spin.main(["research", "--limit", "3"])
        self.assertEqual(rc, 0)
        self.assertEqual(
            mock_exec.call_args[0][0],
            [sys.executable, str(spin.ORCH / "research.py"), "--remote", "/profiles/research.json", "--limit", "3"],
        )
        with patch.object(spin, "load_config", return_value=self.cfg), \
             patch("sys.stderr", new_callable=io.StringIO):
            with self.assertRaises(SystemExit):
                spin.main(["research", "--limit", "12"])

    def test_recover_actions_and_inspect(self):
        with patch.object(spin, "load_config", return_value=self.cfg), \
             patch.object(spin, "_exec", return_value=0) as mock_exec:
            spin.main(["recover", "--attempt", "42"])
            self.assertEqual(
                mock_exec.call_args[0][0],
                [sys.executable, str(spin.ORCH / "runner.py"), "--remote", "/profiles/worker.json", "--recover", "42"],
            )
            spin.main(["recover", "--block", "42", "--reason", "interrupted"])
            self.assertEqual(
                mock_exec.call_args[0][0],
                [sys.executable, str(spin.ORCH / "remote.py"), "/profiles/worker.json", "block", "42",
                 "--stopped", "--reason", "interrupted"],
            )
            with patch("sys.stdout", new_callable=io.StringIO) as out:
                spin.main(["recover", "--sync", "7"])
                self.assertEqual(
                    mock_exec.call_args[0][0],
                    [sys.executable, str(spin.ORCH / "research.py"), "--remote", "/profiles/research.json", "--sync", "7"],
                )
                self.assertIn("Synced research job 7.", out.getvalue())
            with patch("sys.stdout", new_callable=io.StringIO) as out:
                spin.main(["recover", "--abandon", "7"])
                self.assertEqual(
                    mock_exec.call_args[0][0],
                    [sys.executable, str(spin.ORCH / "research.py"), "--remote", "/profiles/research.json", "--abandon", "7"],
                )
                self.assertIn("Abandoned research job 7.", out.getvalue())

        matching = [{"attempt": 11, "task": 5, "manifest": {"unit": {"name": "exe/match_005a"}, "targets": {"0x005a": 32}}}]
        research = {"job": 9, "module": "SpinTires.exe", "va": 0x005a1000}
        with patch.object(spin, "load_config", return_value=self.cfg), \
             patch.object(spin, "fetch_active_matching", return_value=matching), \
             patch.object(spin, "fetch_active_research", return_value=research), \
             patch("sys.stdout", new_callable=io.StringIO) as out:
            rc = spin.main(["recover"])
        self.assertEqual(rc, 0)
        text = out.getvalue()
        self.assertIn("spin.py recover --attempt 11", text)
        self.assertIn("spin.py recover --block 11", text)
        self.assertIn("spin.py recover --sync 9", text)
        self.assertIn("spin.py recover --abandon 9", text)

    def test_improve_defaults_and_overrides(self):
        with patch.object(spin, "_exec", return_value=0) as mock_exec:
            rc = spin.main(["improve", "--workers", "2", "--limit", "4"])
        self.assertEqual(rc, 0)
        cmd = mock_exec.call_args[0][0]
        self.assertEqual(cmd[:2], [sys.executable, str(spin.ORCH / "improve.py")])
        self.assertEqual(cmd[cmd.index("--order") + 1], "low-score")
        self.assertEqual(cmd[cmd.index("--workers") + 1], "2")
        self.assertEqual(cmd[cmd.index("--limit") + 1], "4")
        self.assertIn("--apply", cmd)
        self.assertIn("--refine", cmd)
        self.assertIn("--permute-first", cmd)

        with patch.object(spin, "_exec", return_value=0) as mock_exec:
            rc = spin.main(["improve", "--preview", "--order", "near-miss", "--patch-only", "--unit", "exe/exe_az", "--gate", "--local-only"])
        self.assertEqual(rc, 0)
        cmd2 = mock_exec.call_args[0][0]
        self.assertIn("--preview", cmd2)
        self.assertIn("--no-apply", cmd2)
        self.assertIn("--gate", cmd2)
        self.assertIn("--local-only", cmd2)
        self.assertEqual(cmd2[cmd2.index("--order") + 1], "near-miss")
        self.assertEqual(cmd2[cmd2.index("--unit") + 1], "exe/exe_az")

        with self.assertRaises(SystemExit):
            spin.main(["improve", "--workers", "5"])
        with self.assertRaises(SystemExit):
            spin.main(["improve", "--batch-size", "5"])


class SpinStatusFormattingTests(unittest.TestCase):
    def test_format_status_summary(self):
        snapshot = {
            "counts": {"queued": 4, "claimed": 1, "review": 10, "blocked": 2, "done": 0, "total": 17},
            "outcomes": {
                "counts": {"committed": 12, "held": 3, "rejected": 4, "miss": 5},
                "committed_bytes": 640,
            },
            "research": [
                {"job": 14, "state": "reviewed", "module": "SpinTires.exe", "seed": "0x005a1230", "owner": "alice-research"},
                {"job": 13, "state": "running", "module": "Game.dll", "seed": "0x100b8a40", "owner": "riley-research"},
            ],
        }
        matching = [{"attempt": 21, "task": 8, "manifest": {"unit": {"name": "exe/match_005a1230"}, "targets": {"0x005a1230": 48, "0x005a1260": 32}}}]
        research_claim = {"job": 15, "module": "SpinTires.exe", "va": 0x005b0000}

        text = spin.format_status(snapshot, matching, research_claim)
        self.assertIn("Tasks: queued=4 claimed=1 review=10 blocked=2 done=0 (total=17)", text)
        self.assertIn("Outcomes: committed=12 (640 bytes) held=3 rejected=4 miss=5", text)
        self.assertIn("#14 [reviewed] SpinTires.exe 0x005a1230 (alice-research)", text)
        self.assertIn("matching: attempt=21 task=8 unit=exe/match_005a1230 (2 targets)", text)
        self.assertIn("research: job=15 SpinTires.exe 0x005b0000", text)

    def test_format_status_empty(self):
        text = spin.format_status({"counts": {}, "outcomes": {}, "research": []})
        self.assertIn("Tasks: queued=0 claimed=0 review=0 blocked=0 done=0 (total=0)", text)
        self.assertIn("Outcomes: committed=0 (0 bytes) held=0 rejected=0 miss=0", text)
        self.assertIn("  (none)", text)

    def test_format_status_verbose_lists_tasks(self):
        snapshot = {
            "counts": {"queued": 1, "claimed": 1, "review": 1, "blocked": 1, "done": 0, "total": 4},
            "outcomes": {},
            "research": [],
            "tasks": {
                "queued": [{"id": 10, "state": "queued", "module": "SpinTires.exe",
                            "targets": [{"address": "0x00401000", "size": 32}, {"address": "0x00401020", "size": 16}]}],
                "claimed": [{"id": 11, "state": "claimed", "module": "Game.dll",
                             "targets": [{"address": "0x10002000", "size": 48}]}],
                "blocked": [{"id": 12, "state": "blocked", "module": "SpinTires.exe",
                             "targets": [{"address": "0x00403000", "size": 24}]}],
                "review": [{"id": 13, "state": "review", "module": "SpinTires.exe",
                            "targets": [{"address": "0x00404000", "size": 20}]}],
            },
        }
        text = spin.format_status(snapshot, verbose=True)
        self.assertIn("Tasks detail:", text)
        self.assertIn("#10 [queued] SpinTires.exe 0x00401000, 0x00401020", text)
        self.assertIn("#11 [claimed] Game.dll 0x10002000", text)
        self.assertIn("#12 [blocked] SpinTires.exe 0x00403000", text)
        self.assertNotIn("#13", text)

        cfg = {"worker": None, "research": None, "reader": Path("/profiles/reader.json"), "publish": None}
        with patch.object(spin, "load_config", return_value=cfg), \
             patch.object(spin, "fetch_status", return_value=snapshot), \
             patch("sys.stdout", new_callable=io.StringIO) as out:
            rc = spin.main(["status", "-v"])
        self.assertEqual(rc, 0)
        self.assertIn("#10 [queued] SpinTires.exe 0x00401000, 0x00401020", out.getvalue())


class SpinDoctorTests(unittest.TestCase):
    def test_doctor_no_probe_and_reachability(self):
        cfg = {
            "worker": Path("/profiles/worker.json"),
            "research": Path("/profiles/research.json"),
            "reader": Path("/profiles/reader.json"),
            "publish": None,
        }
        with patch.object(spin, "load_config", return_value=cfg), \
             patch.object(spin, "_exec", return_value=0) as mock_exec, \
             patch.object(spin, "fetch_status", return_value={"counts": {"total": 5}}), \
             patch.object(spin, "fetch_active_matching", return_value=[]), \
             patch.object(spin, "fetch_active_research", return_value=None), \
             patch("sys.stdout", new_callable=io.StringIO) as out:
            rc = spin.main(["doctor", "--no-probe"])
        self.assertEqual(rc, 0)
        self.assertEqual(mock_exec.call_count, 1)
        self.assertEqual(mock_exec.call_args[0][0], [sys.executable, str(spin.ORCH / "agents.py"), "doctor"])
        text = out.getvalue()
        self.assertIn("coordinator reader (GET /api/status): ok (5 tasks)", text)
        self.assertIn("coordinator worker (active): ok (0 active)", text)
        self.assertIn("coordinator research (semantic_active): ok (idle)", text)

    def test_run_cmd_refine_flag(self):
        parser = spin.build_parser()
        cfg_worker = Path("/profiles/worker.json")
        cmd_default = spin.build_run_cmd(cfg_worker, parser.parse_args(["run"]))
        self.assertIn("--refine", cmd_default)
        cmd_no_ref = spin.build_run_cmd(cfg_worker, parser.parse_args(["run", "--no-refine"]))
        self.assertNotIn("--refine", cmd_no_ref)


if __name__ == "__main__":
    unittest.main()
