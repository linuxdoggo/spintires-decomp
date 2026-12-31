from contextlib import ExitStack
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import coordinator as queue
import runner
from test_coordinator import manifest


class RunnerTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.db = queue.connect(self.root / "state.sqlite")
        self.addCleanup(self.db.close)
        self.task = manifest()
        self.task["unit"]["no_sse2"] = True
        queue.enqueue(self.db, self.task)
        stack = ExitStack()
        self.addCleanup(stack.close)
        stack.enter_context(patch("fresh.prepare", side_effect=self.prepare))
        self.run_worker = stack.enter_context(patch("worker.run", side_effect=self.turn))
        self.score = stack.enter_context(patch("isolated_score.score", side_effect=self.compile))
        stack.enter_context(patch("runner.usage", return_value={"session": "sid"}))

    def prepare(self, *args):
        folder = Path(tempfile.mkdtemp(dir=self.root))
        (folder / "task.json").write_text(json.dumps(self.task))
        return folder, None, None, "prompt"

    def turn(self, *args, **hooks):
        hooks["on_ready"]("sid")
        self.assertEqual(self.status()["session"], "sid")
        hooks["reply"].write("complete source")
        hooks["on_complete"]()
        hooks["on_idle"]("sid")

    def compile(self, folder):
        self.assertEqual((folder / "reply.txt").read_text(), "complete source")
        (folder / "scores.json").write_text(json.dumps({"functions": [
            {"address": "0x10", "size": 8, "symbol": "example", "percent": 50, "raw_exact": False, "relocations": 0}]}))
        (folder / "triage.json").write_text("{}")
        return folder

    def status(self):
        return queue.status(self.db)[0]

    def dispatch(self):
        return runner.run_one(self.db, "alice", "low", 1)

    def test_rejection_policy(self):
        self.score.side_effect = runner.isolated_score.Rejected("bad proposal")
        self.assertIsNone(runner.run_one(self.db, "alice", "low", 1, skip_rejected=True))
        self.assertEqual(self.status()["state"], "blocked")
        self.assertFalse(self.dispatch())
        self.run_worker.assert_called_once()

    def test_repeated_rejections_stop_worker(self):
        with patch("runner.run_one", return_value=None) as one:
            with self.assertRaises(SystemExit):
                runner.run_many(self.db, "alice", "low", 1, 10, skip_rejected=True)
            self.assertEqual(one.call_count, 2)

    def test_once(self):
        self.assertTrue(self.dispatch())
        self.assertEqual(self.status()["state"], "review")
        self.assertFalse(self.dispatch())
        self.run_worker.assert_called_once()

    def test_stale(self):
        self.task["revision"] = "new"
        with self.assertRaisesRegex(ValueError, "Stale"):
            self.dispatch()
        self.run_worker.assert_not_called()
        self.assertEqual(self.status()["state"], "blocked")

    def test_timeout(self):
        def timeout(*args, **hooks):
            hooks["on_ready"]("sid")
            hooks["reply"].write("partial")
            hooks["on_idle"]("sid")
            raise TimeoutError
        self.run_worker.side_effect = timeout
        with self.assertRaises(TimeoutError):
            self.dispatch()
        self.assertEqual(self.status()["state"], "blocked")
        self.score.assert_not_called()

    def test_unconfirmed_stop(self):
        def interrupted(*args, **hooks):
            hooks["on_ready"]("sid")
            raise KeyboardInterrupt
        self.run_worker.side_effect = interrupted
        with self.assertRaises(KeyboardInterrupt):
            self.dispatch()
        self.assertEqual(self.status()["state"], "claimed")
        with self.assertRaises(FileNotFoundError):
            runner.recover(self.db, "alice", 1)
        self.assertFalse(self.dispatch())

    def test_recover_saved_reply(self):
        self.score.side_effect = KeyboardInterrupt
        with self.assertRaises(KeyboardInterrupt):
            self.dispatch()
        self.assertEqual(self.status()["state"], "claimed")
        self.score.side_effect = self.compile
        with patch("worker.idle", return_value=False) as idle, patch("worker.account"), patch("time.sleep"):
            with self.assertRaises(ValueError):
                runner.recover(self.db, "other", 1)
            with self.assertRaises(RuntimeError):
                runner.recover(self.db, "alice", 1)
            idle.return_value = True
            runner.recover(self.db, "alice", 1)
            with self.assertRaises(ValueError):
                runner.recover(self.db, "alice", 1)
        self.assertEqual(self.status()["state"], "review")
        self.run_worker.assert_called_once()

    def test_upgrade_v1_with_pending_work(self):
        self.db.executescript("ALTER TABLE attempts DROP COLUMN folder; PRAGMA user_version=1;")
        with queue.connect(self.root / "state.sqlite") as db:
            self.addCleanup(db.close)
            self.assertEqual(queue.status(db)[0]["state"], "queued")
            self.assertEqual(db.execute("PRAGMA user_version").fetchone()[0], 5)

    def test_scored_attempt_links_to_automatic_review_and_retry(self):
        import report_outcomes
        import review
        import outcomes
        (self.root / "decomp/build").mkdir(parents=True)
        output = runner.run_one(self.db, "alice", "low", 60)
        self.assertEqual(json.loads((output / "attempt.json").read_text()), 1)
        with patch("review.ROOT", self.root):
            folder = review.review([output], ai_review=True, queue_target=(self.db, "alice"))
        report_outcomes.publish(folder, self.db, "alice")
        self.assertEqual(outcomes.snapshot(self.db)["counts"], {"miss":1})
        self.assertEqual(self.db.execute("SELECT COUNT(*) FROM reviews").fetchone()[0], 1)
        self.run_worker.assert_called_once()

    def test_prepare_legacy_trial_compat(self):
        legacy = manifest(0x401000, "exe/trial")
        legacy["unit"]["no_sse2"] = True
        legacy["unit"]["complete"] = False
        new = manifest(0x401000, "exe/match_00401000")
        new["unit"]["no_sse2"] = True
        new["unit"]["complete"] = False

        def fake_prepare(module, addresses, no_sse2):
            folder = Path(tempfile.mkdtemp(dir=self.root))
            (folder / "task.json").write_text(json.dumps(new))
            return folder, new["unit"], {0x401000: 8}, "prompt"

        with patch("fresh.prepare", side_effect=fake_prepare):
            folder, prompt = runner.prepare(legacy)
            self.assertEqual(prompt, "prompt")
            self.assertEqual(json.loads((folder / "task.json").read_text()), legacy)
            stale = dict(legacy, revision="other")
            with self.assertRaisesRegex(ValueError, "Stale"):
                runner.prepare(stale)

    def test_run_many_concurrent_workers(self):
        import threading
        task2 = manifest(0x20, "exe/b")
        task2["unit"]["no_sse2"] = True
        queue.enqueue(self.db, task2)
        manifests = {0x10: self.task, 0x20: task2}

        def prepare_by_va(module, addresses, no_sse2):
            folder = Path(tempfile.mkdtemp(dir=self.root))
            (folder / "task.json").write_text(json.dumps(manifests[addresses[0]]))
            return folder, None, None, f"prompt-{addresses[0]:x}"

        barrier = threading.Barrier(2)
        counter = [0]
        lock = threading.Lock()

        def concurrent_turn(*args, **hooks):
            with lock:
                counter[0] += 1
                sid = f"sid-{counter[0]}"
            hooks["on_ready"](sid)
            barrier.wait(timeout=5)
            hooks["reply"].write("complete source")
            hooks["on_complete"]()
            hooks["on_idle"](sid)

        def compile_any(folder):
            task = json.loads((folder / "task.json").read_text())
            va, size = next(iter(task["targets"].items()))
            (folder / "scores.json").write_text(json.dumps({"functions": [
                {"address": va, "size": size, "symbol": "example", "percent": 50,
                 "raw_exact": False, "relocations": 0}]}))
            (folder / "triage.json").write_text("{}")
            return folder

        with patch("fresh.prepare", side_effect=prepare_by_va), \
                patch("worker.run", side_effect=concurrent_turn), \
                patch("isolated_score.score", side_effect=compile_any), \
                patch("runner.usage", side_effect=lambda sid: {"session": sid}):
            outputs = runner.run_many(self.db, "alice", "low", 1, 2, workers=2)
        self.assertEqual(len(outputs), 2)
        states = {row["state"] for row in queue.status(self.db)}
        self.assertEqual(states, {"review"})
        for bad in (0, 5, True):
            with self.assertRaises(ValueError):
                runner.run_many(self.db, "alice", "low", 1, 2, workers=bad)

    def test_run_many_concurrent_stops_after_two_rejections(self):
        with patch("runner.run_one", return_value=None) as one:
            with self.assertRaises(SystemExit):
                runner.run_many(self.db, "alice", "low", 1, 6, skip_rejected=True, workers=2)
            self.assertGreaterEqual(one.call_count, 2)
            self.assertLessEqual(one.call_count, 3)

    def test_prepare_accepts_orchestration_only_revision_diff(self):
        old_rev = "a" * 40
        new_rev = "b" * 40
        queued = manifest(0x401000, "exe/match_00401000")
        queued["unit"]["no_sse2"] = True
        queued["unit"]["complete"] = False
        queued["revision"] = old_rev
        fresh_task = dict(queued, revision=new_rev)

        def fake_prepare(module, addresses, no_sse2):
            folder = Path(tempfile.mkdtemp(dir=self.root))
            (folder / "task.json").write_text(json.dumps(fresh_task))
            return folder, fresh_task["unit"], {0x401000: 8}, "prompt"

        with patch("fresh.prepare", side_effect=fake_prepare):
            with patch("fresh.same_decomp_revision", return_value=True):
                folder, prompt = runner.prepare(queued)
                self.assertEqual(prompt, "prompt")
                self.assertEqual(json.loads((folder / "task.json").read_text()), queued)
            with patch("fresh.same_decomp_revision", return_value=False):
                with self.assertRaisesRegex(ValueError, "Stale"):
                    runner.prepare(queued)

    def test_run_many_concurrent_isolates_preparation_error(self):
        task2 = manifest(0x20, "exe/b")
        task2["unit"]["no_sse2"] = True
        queue.enqueue(self.db, task2)
        stale_expected = dict(self.task, revision="different")
        manifests = {0x10: stale_expected, 0x20: task2}

        def prepare_by_va(module, addresses, no_sse2):
            folder = Path(tempfile.mkdtemp(dir=self.root))
            (folder / "task.json").write_text(json.dumps(manifests[addresses[0]]))
            return folder, None, None, f"prompt-{addresses[0]:x}"

        def single_turn(*args, **hooks):
            hooks["on_ready"]("sid-ok")
            hooks["reply"].write("complete source")
            hooks["on_complete"]()
            hooks["on_idle"]("sid-ok")

        def compile_any(folder):
            task = json.loads((folder / "task.json").read_text())
            va, size = next(iter(task["targets"].items()))
            (folder / "scores.json").write_text(json.dumps({"functions": [
                {"address": va, "size": size, "symbol": "example", "percent": 50,
                 "raw_exact": False, "relocations": 0}]}))
            (folder / "triage.json").write_text("{}")
            return folder

        with patch("fresh.prepare", side_effect=prepare_by_va), \
                patch("worker.run", side_effect=single_turn), \
                patch("isolated_score.score", side_effect=compile_any), \
                patch("runner.usage", side_effect=lambda sid: {"session": sid} if sid else None):
            outputs = runner.run_many(self.db, "alice", "low", 1, 2, workers=2)
        self.assertEqual(len(outputs), 1)
        states = {row["state"] for row in queue.status(self.db)}
        self.assertEqual(states, {"blocked", "review"})

    def test_run_many_concurrent_preserves_outputs_on_sibling_error(self):
        import threading
        started = threading.Event()
        good_out = self.root / "good-out"

        def fake_run_one(*args, **kwargs):
            if not started.is_set():
                started.set()
                raise TimeoutError("worker timed out")
            return good_out

        collected = []
        with patch("runner.run_one", side_effect=fake_run_one):
            with self.assertRaises(TimeoutError):
                runner.run_many(self.db, "alice", "low", 1, 2, workers=2, outputs=collected)
        self.assertEqual(collected, [good_out])

    def test_refine_prompt_targets_near_miss_and_compile_errors(self):
        folder = self.root / "att"
        out = folder / "score-1"
        out.mkdir(parents=True)
        (out / "proposal.cpp").write_text("int f() { return 0; }\n")
        (out / "triage.json").write_text(json.dumps({
            "?f@@YAHXZ": {"hint": "register or schedule", "target": ["mov eax, 1"], "base": ["xor eax, eax"]}
        }))
        # Below 95% -> no refinement
        (out / "scores.json").write_text(json.dumps({
            "functions": [{"symbol": "?f@@YAHXZ", "address": "0x00401000", "size": 20,
                           "percent": 89.0, "raw_exact": False, "relocations": 0}]
        }))
        self.assertIsNone(runner._refine_prompt(folder, output=out))
        # Relocated near-miss -> no refinement
        (out / "scores.json").write_text(json.dumps({
            "functions": [{"symbol": "?f@@YAHXZ", "address": "0x00401000", "size": 20,
                           "percent": 98.0, "raw_exact": False, "relocations": 1}]
        }))
        self.assertIsNone(runner._refine_prompt(folder, output=out))
        # >=95% relocation-free near-miss -> compact prompt
        (out / "scores.json").write_text(json.dumps({
            "functions": [{"symbol": "?f@@YAHXZ", "address": "0x00401000", "size": 20,
                           "percent": 98.5, "raw_exact": False, "relocations": 0}]
        }))
        prompt = runner._refine_prompt(folder, output=out)
        self.assertIn("0x00401000", prompt)
        self.assertIn("mov eax, 1", prompt)
        # MSVC compile error -> compact fix prompt
        (folder / "reply.txt").write_text("struct A { int x; };\n")
        (folder / "compile.log").write_text("match.cpp(5) : error C2118: negative subscript\n")
        cprompt = runner._refine_prompt(folder, output=None)
        self.assertIn("error C2118", cprompt)
