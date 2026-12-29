import unittest

from triage import prompt


class TriageTests(unittest.TestCase):
    def test_keep_adjacent_context_once(self):
        diff = """build output
TARGET (8B):
     skip
     before
  !! a
  !! b
     after
     omit
BASE (8B):
  !! b
  !! a"""
        result = prompt(diff)
        self.assertEqual(result.count("  !! "), 4)
        self.assertIn("before", result)
        self.assertIn("after", result)
        for word in ("build output", "skip", "omit"):
            self.assertNotIn(word, result)

    def test_refuse_missing_exact_or_large_diffs(self):
        for diff in ("", "TARGET (8B):\n  !! x", "TARGET (8B):\nBASE (8B):",
                     "TARGET (8B):\n  !! " + "x" * 4100 + "\nBASE (8B):"):
            with self.assertRaises(ValueError):
                prompt(diff)
