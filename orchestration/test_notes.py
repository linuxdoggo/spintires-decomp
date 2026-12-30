import json
import sqlite3
import unittest

import notes


def connect():
    db = sqlite3.connect(":memory:", isolation_level=None)
    db.row_factory = sqlite3.Row
    db.executescript(notes.SCHEMA)
    return db


class NotesTests(unittest.TestCase):
    def setUp(self):
        self.db = connect()
        self.addCleanup(self.db.close)

    def test_discovery_is_unverified_with_evidence(self):
        row = notes.publish_discovery(
            self.db, "alice", "Upper bits can be extracted first",
            "Game.dll 0x10001000 diff, all 72 bytes match", "register")
        self.assertEqual(row["status"], "unverified")
        self.assertEqual(row["evidence"], "Game.dll 0x10001000 diff, all 72 bytes match")
        self.assertEqual(row["author"], "alice")
        self.assertEqual(row["tag"], "register")
        json.dumps(row)

        rows = notes.search_knowledge(self.db, "upper bits")
        self.assertEqual([r["id"] for r in rows], [row["id"]])
        json.dumps(rows)

    def test_board_newest_first_tag_filter_and_cap(self):
        first = notes.post_message(self.db, "alice", "claiming sorter", "unit/exe")
        second = notes.post_message(self.db, "bob", "sorter matched", "unit/exe")
        notes.post_message(self.db, "carol", "other unit", "unit/game")

        rows = notes.read_board(self.db, tag="unit/exe")
        self.assertEqual([r["id"] for r in rows], [second["id"], first["id"]])
        self.assertEqual(len(notes.read_board(self.db, limit=2)), 2)
        self.assertEqual(len(notes.read_board(self.db, limit=1000)), 3)
        json.dumps(rows)

    def test_search_is_literal_and_filtered(self):
        special = notes.publish_discovery(
            self.db, "alice", "alpha 100% _foo_ beta", "evidence text", "exe")
        notes.publish_discovery(
            self.db, "bob", "alpha 100X xfoox beta", "evidence text", "game")
        other = notes.publish_discovery(
            self.db, "carol", "gamma 100% _foo_ delta", "other evidence", "game")

        self.assertEqual(
            [r["id"] for r in notes.search_knowledge(self.db, "100%")],
            [other["id"], special["id"]])
        self.assertEqual(
            [r["id"] for r in notes.search_knowledge(self.db, "_foo_")],
            [other["id"], special["id"]])
        self.assertEqual(
            [r["id"] for r in notes.search_knowledge(self.db, "EVIDENCE", tag="exe")],
            [special["id"]])
        self.assertEqual(notes.search_knowledge(self.db, "missing"), [])
        self.assertEqual(
            [r["id"] for r in notes.search_knowledge(self.db, "100%", tag="game")],
            [other["id"]])

    def test_fields_bounded_and_nonempty(self):
        with self.assertRaises(ValueError):
            notes.publish_discovery(self.db, " ", "text", "evidence", "tag")
        with self.assertRaises(ValueError):
            notes.publish_discovery(self.db, "a", "", "evidence", "tag")
        with self.assertRaises(ValueError):
            notes.publish_discovery(self.db, "a", "text", "", "tag")
        with self.assertRaises(ValueError):
            notes.publish_discovery(self.db, "a", "text", "evidence", "")
        with self.assertRaises(ValueError):
            notes.publish_discovery(self.db, "a" * 81, "text", "evidence", "tag")
        with self.assertRaises(ValueError):
            notes.publish_discovery(self.db, "a", "x" * 4001, "evidence", "tag")
        with self.assertRaises(ValueError):
            notes.publish_discovery(self.db, "a", "text", "x" * 2001, "tag")
        with self.assertRaises(ValueError):
            notes.publish_discovery(self.db, "a", "text", "evidence", "t" * 65)
        with self.assertRaises(ValueError):
            notes.publish_discovery(self.db, None, "text", "evidence", "tag")
        with self.assertRaises(ValueError):
            notes.post_message(self.db, "a", "", "tag")
        with self.assertRaises(ValueError):
            notes.post_message(self.db, "a", "text", "")
        with self.assertRaises(ValueError):
            notes.read_board(self.db, limit=0)
        with self.assertRaises(ValueError):
            notes.search_knowledge(self.db, " ")
        with self.assertRaises(ValueError):
            notes.search_knowledge(self.db, "")
        self.assertEqual(notes.read_board(self.db), [])

    def test_discovery_search_respects_limit_newest_first(self):
        a = notes.publish_discovery(self.db, "a", "shared lead", "e", "t")
        b = notes.publish_discovery(self.db, "b", "shared lead", "e", "t")
        self.assertEqual([r["id"] for r in notes.search_knowledge(self.db, "shared")],
                         [b["id"], a["id"]])
        self.assertEqual(
            [r["id"] for r in notes.search_knowledge(self.db, "shared", limit=1)],
            [b["id"]])


if __name__ == "__main__":
    unittest.main()
