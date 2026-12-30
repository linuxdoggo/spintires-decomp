from concurrent.futures import ThreadPoolExecutor
from contextlib import closing
import json
from pathlib import Path
import tempfile
import threading
import unittest

import coordinator as c


def manifest(va=16, name="exe/a"):
    return dict(unit=dict(module="SpinTires.exe", name=name, source=f"src/{name}.cpp"),
                targets={hex(va): 8}, revision="base", retail_sha256="hash")


class CoordinatorTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.path = self.root / "state.sqlite"
        self.db = c.connect(self.path)
        self.addCleanup(self.db.close)

    def test_overlap_rolls_back_whole_batch(self):
        task = c.enqueue(self.db, manifest())
        self.assertEqual(task, c.enqueue(self.db, manifest()))
        bad = manifest(32)
        bad["targets"]["0x12"] = 2
        with self.assertRaises(ValueError):
            c.enqueue(self.db, bad)
        self.assertIsNone(c.lookup_function(self.db, "SpinTires.exe", 32))
        self.assertEqual(len(c.status(self.db)), 1)

    def test_concurrent_header_claims_and_independent_task(self):
        for addr, name in [(16, "exe/a"), (32, "exe/b")]:
            c.enqueue(self.db, manifest(addr, name), ["include/common.h"])
        barrier = threading.Barrier(2)
        def run(worker):
            with closing(c.connect(self.path)) as db:
                barrier.wait(timeout=5)
                return c.claim(db, worker)
        with ThreadPoolExecutor(2) as pool:
            results = list(pool.map(run, ["one", "two"]))
        self.assertEqual(results.count(None), 1)
        task = c.enqueue(self.db, manifest(48, "exe/c"))
        self.assertEqual(c.claim(self.db, "three")["task"], task)

    def test_restart_and_stale_submission(self):
        task = c.enqueue(self.db, manifest())
        c.enqueue(self.db, manifest(32))
        with closing(c.connect(self.path)) as db:
            attempt = c.claim(db, "worker")["attempt"]
        self.assertIsNone(c.claim(self.db, "other"))
        with self.assertRaises(ValueError):
            c.requeue(self.db, task)
        for owner, stopped in [("other", True), ("worker", False)]:
            with self.assertRaises(ValueError):
                c.finish(self.db, attempt, owner, stopped=stopped, reason="timeout")
        self.assertIsNone(c.claim(self.db, "other"))
        c.finish(self.db, attempt, "worker", stopped=True, reason="timeout")
        c.requeue(self.db, task)
        c.claim(self.db, "other")
        c.finish(self.db, attempt, "worker", stopped=True, reason="timeout")
        with self.assertRaises(ValueError):
            c.finish(self.db, attempt, "worker", stopped=True, reason="wrong")
        item = c.lookup_function(self.db, "SpinTires.exe", 16)
        self.assertEqual(item["state"], "claimed")
        self.assertEqual(item["attempts"][1]["result"]["reason"], "timeout")

    def test_import_and_notes(self):
        c.enqueue(self.db, manifest())
        attempt = c.claim(self.db, "one")["attempt"]
        args = dict(stopped=True, reason="partial", folder=self.root,
                    usage={"session": "local", "groups": [{"total_tokens": None}]})
        target = self.root / "task.json"
        target.write_text(json.dumps(dict(manifest(), revision="stale")))
        with self.assertRaises(ValueError):
            c.finish(self.db, attempt, "one", **args)
        target.write_text(json.dumps(manifest()))
        best = self.root / "best"
        best.mkdir()
        (best / "triage.json").write_text("{}")
        (best / "scores.json").write_text(json.dumps({"functions": [{"address":"0x10","size":8}]}))
        self.assertEqual(c.finish(self.db, attempt, "one", **args), "review")
        item = c.lookup_function(self.db, "SpinTires.exe", 16)
        self.assertEqual(item["attempts"][0]["result"]["usage"], args["usage"])
        c.notes.post_message(self.db, "one", "physics", "tag")
        with closing(c.connect(self.path)) as db:
            self.assertEqual(len(c.notes.read_board(db, "tag")), 1)

    def test_concurrent_same_module_claims_unique_units(self):
        t1 = c.enqueue(self.db, manifest(0x401000, "exe/match_00401000"))
        t2 = c.enqueue(self.db, manifest(0x402000, "exe/match_00402000"))
        barrier = threading.Barrier(2)

        def run(worker):
            with closing(c.connect(self.path)) as db:
                barrier.wait(timeout=5)
                return c.claim(db, worker)

        with ThreadPoolExecutor(2) as pool:
            results = list(pool.map(run, ["alice", "riley"]))
        self.assertTrue(all(results))
        self.assertEqual({r["task"] for r in results}, {t1, t2})

    def test_max_active_bounds_and_enforcement(self):
        for bad in (0, 5, -1, True, "2"):
            with self.assertRaises(ValueError):
                c.claim(self.db, "alice", max_active=bad)
        for va, name in [(0x10, "exe/match_00000010"), (0x20, "exe/match_00000020"),
                         (0x30, "exe/match_00000030")]:
            c.enqueue(self.db, manifest(va, name))
        first = c.claim(self.db, "alice", receipt="r1", max_active=2)
        second = c.claim(self.db, "alice", receipt="r2", max_active=2)
        self.assertNotEqual(first["task"], second["task"])
        with self.assertRaises(ValueError):
            c.claim(self.db, "alice", receipt="r3", max_active=2)
        self.assertIsNone(c.claim(self.db, "alice", max_active=2))
        c.finish(self.db, first["attempt"], "alice", stopped=True, reason="done")
        third = c.claim(self.db, "alice", receipt="r3", max_active=2)
        self.assertIsNotNone(third)
        self.assertNotIn(third["task"], {first["task"], second["task"]})
