import subprocess
import sys
import unittest

import agents


class WorkflowTests(unittest.TestCase):
    def test_fold_retains_both_owners(self):
        packet = agents.context("Game.dll", 0x100B8A40)
        self.assertTrue(packet["allowed_fold"])
        self.assertEqual(len(packet["owners"]), 2)
        self.assertEqual(packet["baseline_percent"], 100)

    def test_context_is_bounded(self):
        packet = agents.context("SpinTires.exe", 0x005D4630)
        self.assertEqual(packet["owners"][0]["unit"], "exe/exe_o")
        self.assertLessEqual(len(packet["references"]), 5)
        self.assertTrue(any("0x005d4630" in r["excerpt"] for r in packet["references"]))

    def test_diagnostics(self):
        self.assertIn("authentication", agents.diagnostic({"message": "Authentication required"}))
        self.assertIn("daemon", agents.diagnostic({"data": {"reason": "daemon_incompatible"}}))
        self.assertEqual(agents.diagnostic({"code": 42, "message": "secret"}), "RPC 42")

    def test_protocol(self):
        script = """
import json, sys
for line in sys.stdin:
    call = json.loads(line)
    print(json.dumps({"method": "notification"}))
    print(json.dumps({"id": call["id"], "result": {"protocolVersion": 1}}), flush=True)
"""
        with subprocess.Popen([sys.executable, "-c", script], stdin=subprocess.PIPE,
                              stdout=subprocess.PIPE) as proc:
            try:
                result = agents.rpc(proc, 1, "initialize", {})
                self.assertEqual(result["protocolVersion"], 1)
            finally:
                proc.stdin.close()

    def test_timeout(self):
        with subprocess.Popen([sys.executable, "-c", "import sys; sys.stdin.read()"],
                              stdin=subprocess.PIPE, stdout=subprocess.PIPE) as proc:
            try:
                with self.assertRaises(TimeoutError):
                    agents.rpc(proc, 1, "initialize", {}, timeout=0.1)
            finally:
                proc.stdin.close()
