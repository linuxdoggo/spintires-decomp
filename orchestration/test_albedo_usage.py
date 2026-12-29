import sqlite3
import unittest
from pathlib import Path

from albedo_usage import report


class UsageTests(unittest.TestCase):
    def setUp(self):
        self.db = sqlite3.connect(":memory:")
        self.addCleanup(self.db.close)
        self.db.executescript("""
            CREATE TABLE sessions (id, cwd);
            CREATE TABLE provider_requests (session, started_ms, kind, model, outcome,
                input_tokens, cached_input_tokens, output_tokens, reasoning_tokens, cost);
            INSERT INTO sessions VALUES ('one', '/trial');
            INSERT INTO provider_requests VALUES
                ('one', 1, 'title', 'm', 'ok', 10, 0, 5, 0, NULL),
                ('one', 2, 'turn', 'm', 'ok', 100, 80, 10, 4, '{"counted_usd":0.001}'),
                ('two', 3, 'turn', 'm', 'ok', 900, 0, 1, 0, NULL),
                ('one', 4, 'turn', 'm', 'ok', 150, 125, 20, 7, '{"counted_usd":0.002}');
        """)

    def test_components_are_not_counted_twice(self):
        title, turn = report(self.db, None, Path("/trial"))["groups"]
        self.assertEqual(title["total_tokens"], 15)
        self.assertEqual(turn["requests"], 2)
        self.assertEqual(turn["total_tokens"], 280)
        self.assertEqual(turn["uncached_input_tokens"], 45)
        self.assertEqual(turn["reasoning_tokens"], 11)
        self.assertAlmostEqual(turn["counted_usd"], 0.003)
        self.assertIsNone(turn["listed_usd"])

    def test_no_guessing(self):
        self.db.execute("INSERT INTO sessions VALUES ('two', '/trial')")
        with self.assertRaises(ValueError):
            report(self.db, None, Path("/trial"))
        with self.assertRaises(ValueError):
            report(self.db, "missing", None)
        self.db.execute("UPDATE provider_requests SET output_tokens = NULL WHERE started_ms = 4")
        result = report(self.db, "one", None)
        self.assertNotIn("total_tokens", result["groups"][1])
        self.assertEqual(result["unmetered_requests"], 1)
        self.assertEqual(result["metered_only"][1]["total_tokens"], 110)
