"""Small SQLite-backed board and knowledge store for the coordinator.

The caller supplies an open connection (sqlite3.Row factory, autocommit).
Every function validates its input, writes or reads a single table and
returns plain JSON-serializable data. No server and no background state.
"""
from datetime import datetime, timezone
import sqlite3

MAX_AUTHOR = 80
MAX_TAG = 64
MAX_TEXT = 4000
MAX_EVIDENCE = 2000
MAX_QUERY = 200
DEFAULT_LIMIT = 20
MAX_LIMIT = 100

SCHEMA = """
CREATE TABLE IF NOT EXISTS discoveries (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    author TEXT NOT NULL,
    text TEXT NOT NULL,
    evidence TEXT NOT NULL,
    tag TEXT NOT NULL,
    status TEXT NOT NULL DEFAULT 'unverified',
    created_at TEXT NOT NULL
);
CREATE INDEX IF NOT EXISTS discoveries_tag_id ON discoveries(tag, id DESC);

CREATE TABLE IF NOT EXISTS messages (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    author TEXT NOT NULL,
    text TEXT NOT NULL,
    tag TEXT NOT NULL,
    created_at TEXT NOT NULL
);
CREATE INDEX IF NOT EXISTS messages_tag_id ON messages(tag, id DESC);
"""


def _now():
    return datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%S.%fZ")


def _field(name, value, limit):
    if not isinstance(value, str):
        raise ValueError(f"{name} must be a string")
    value = value.strip()
    if not value:
        raise ValueError(f"{name} must not be empty")
    if len(value) > limit:
        raise ValueError(f"{name} must be at most {limit} characters")
    return value


def _limit(limit):
    if isinstance(limit, bool) or not isinstance(limit, int):
        raise ValueError("limit must be an integer")
    if limit < 1:
        raise ValueError("limit must be positive")
    return min(limit, MAX_LIMIT)


def _row(cursor):
    return dict(cursor.fetchone())


def publish_discovery(db, author, text, evidence, tag):
    author = _field("author", author, MAX_AUTHOR)
    text = _field("text", text, MAX_TEXT)
    evidence = _field("evidence", evidence, MAX_EVIDENCE)
    tag = _field("tag", tag, MAX_TAG)
    cur = db.execute(
        "INSERT INTO discoveries (author, text, evidence, tag, status, created_at) "
        "VALUES (?, ?, ?, ?, 'unverified', ?)",
        (author, text, evidence, tag, _now()),
    )
    return _row(db.execute("SELECT * FROM discoveries WHERE id = ?", (cur.lastrowid,)))


def post_message(db, author, text, tag):
    author = _field("author", author, MAX_AUTHOR)
    text = _field("text", text, MAX_TEXT)
    tag = _field("tag", tag, MAX_TAG)
    cur = db.execute(
        "INSERT INTO messages (author, text, tag, created_at) VALUES (?, ?, ?, ?)",
        (author, text, tag, _now()),
    )
    return _row(db.execute("SELECT * FROM messages WHERE id = ?", (cur.lastrowid,)))


def read_board(db, tag=None, limit=DEFAULT_LIMIT):
    limit = _limit(limit)
    sql = "SELECT * FROM messages"
    args = []
    if tag is not None:
        sql += " WHERE tag = ?"
        args.append(_field("tag", tag, MAX_TAG))
    sql += " ORDER BY id DESC LIMIT ?"
    args.append(limit)
    return [dict(row) for row in db.execute(sql, args).fetchall()]


def search_knowledge(db, query, tag=None, limit=DEFAULT_LIMIT):
    query = _field("query", query, MAX_QUERY)
    limit = _limit(limit)
    sql = (
        "SELECT * FROM discoveries WHERE ("
        "instr(lower(text), lower(?)) > 0 OR instr(lower(evidence), lower(?)) > 0)"
    )
    args = [query, query]
    if tag is not None:
        sql += " AND tag = ?"
        args.append(_field("tag", tag, MAX_TAG))
    sql += " ORDER BY id DESC LIMIT ?"
    args.append(limit)
    return [dict(row) for row in db.execute(sql, args).fetchall()]
