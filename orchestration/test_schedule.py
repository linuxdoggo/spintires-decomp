from contextlib import closing
import json
from pathlib import Path
import sqlite3
import tempfile
import unittest
from unittest.mock import patch

import coordinator
import schedule
from test_coordinator import manifest


class ScheduleTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.db = coordinator.connect(self.root / "state.sqlite")
        self.addCleanup(self.db.close)
        self.module = "SpinTires.exe"

    def test_preview_ignores_only_unattempted_folders(self):
        folder = self.root / "fresh-test"
        folder.mkdir()
        (folder / "task.json").write_text(json.dumps(manifest()))
        self.assertEqual(list(schedule.previous_trials(self.module, self.root)), [])
        (folder / "reply.txt").write_text("completed")
        self.assertEqual(list(schedule.previous_trials(self.module, self.root)), [(16,24)])
        self.assertEqual(list(schedule.previous_trials("Game.dll", self.root)), [])

    def test_legacy_benchmark_exclusions(self):
        (self.root / "old.md").write_text("0x0076f560, 0x1000ab23 and 0x04")
        self.assertEqual(list(schedule.benchmark_addresses("SpinTires.exe", self.root)),
                         [(0x76f560, 0x76f561)])
        self.assertEqual(list(schedule.benchmark_addresses("Game.dll", self.root)),
                         [(0x1000ab23, 0x1000ab24)])

    def test_shortlist(self):
        path = self.root / "leaves"
        path.write_text("VA Size\n0x10 8B\n0x20\n0x30\n0x30\n0x40\n0x50\n")
        index = {i: dict(heuristic="0", status="ok", bytes=8) for i in range(16, 96, 16)}
        index[32]["heuristic"] = "1"
        with patch("fresh.decomp_inspect.load_tsv", return_value=index):
            result = schedule.shortlist(self.module, path, [(17,18)], 2, 1, 1, 10)
            self.assertEqual(result, [[48], [64]])

    def test_multiple_databases(self):
        coordinator.enqueue(self.db, manifest())
        with closing(coordinator.readonly(self.root / "state.sqlite")) as db:
            self.assertEqual(schedule.exclusions(db, self.module), [(16,24)])
            self.assertEqual(schedule.exclusions(db, "Game.dll"), [])
        self.assertEqual(schedule.exclusions(None, self.module), [])
        with self.assertRaises(sqlite3.OperationalError):
            coordinator.readonly(self.root / "missing.sqlite")
        self.assertFalse((self.root / "missing.sqlite").exists())

    def test_existing_db_refused_before_dispatch(self):
        with patch("sys.argv", ["schedule", "--run", "--db", str(self.root / "state.sqlite")]), \
                patch("isolated_score.preflight"), patch("runner.run_many") as run:
            with self.assertRaises(FileExistsError):
                schedule.main()
            run.assert_not_called()

    def test_selection_rechecks_each_task_before_enqueue(self):
        coordinator.enqueue(self.db, manifest())
        opts = dict(count=2, batch_size=1, min_size=1, max_size=100, no_sse2=True, enqueue=True)
        other = self.root / "other.sqlite"
        with closing(coordinator.connect(other)) as db:
            coordinator.enqueue(db, manifest(32))
        def prepare(module, addresses, flags):
            task = manifest(addresses[0])
            (self.root / "task.json").write_text(json.dumps(task))
            return self.root, task["unit"], {addresses[0]: 8}, "prompt"
        with patch("selector.select", return_value=[[64], [96]]) as choose, \
                patch("schedule.ROOT", self.root), patch("fresh.prepare", side_effect=prepare):
            schedule.schedule(self.db, self.module, avoid=[other], **opts)
            self.assertEqual(choose.call_args.args[1], [(16,24),(32,40)])
            self.assertEqual(len(coordinator.status(self.db)), 3)

    def test_infer_no_sse2_from_disassembly(self):
        import fresh
        x87 = "  00973a33: d9 40 10   flds 0x10(%eax)\n  00973a36: c3   retl\n"
        sse = "  10012340: f3 0f 10 40 10   movss 0x10(%eax), %xmm0\n  10012345: c3   retl\n"
        integer = "  00401000: 8b 41 04   movl 0x4(%ecx), %eax\n  00401003: c3   retl\n"
        self.assertTrue(fresh.infer_no_sse2(x87, "SpinTires.exe"))
        self.assertTrue(fresh.infer_no_sse2(x87, "Game.dll"))
        self.assertFalse(fresh.infer_no_sse2(sse, "SpinTires.exe"))
        self.assertFalse(fresh.infer_no_sse2(sse, "Game.dll"))
        self.assertTrue(fresh.infer_no_sse2(integer, "SpinTires.exe"))
        self.assertFalse(fresh.infer_no_sse2(integer, "Game.dll"))
