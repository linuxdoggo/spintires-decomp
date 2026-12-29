"""Read per-request accounting for a single Albedo session (local SQLite)."""
import argparse
import json
from pathlib import Path
import sqlite3


def summarize(rows):
    results = {}
    for row in rows:
        key = (row["kind"], row["model"])
        item = results.setdefault(key, dict(kind=key[0], model=key[1], requests=0,
                                             outcomes={}, input_tokens=0, cached_input_tokens=0,
                                             output_tokens=0, reasoning_tokens=0,
                                             counted_usd=0, listed_usd=0))
        item["requests"] += 1
        status = row["outcome"] or "pending"
        item["outcomes"][status] = item["outcomes"].get(status, 0) + 1
        costs = json.loads(row["cost"] or "{}") or {}
        for field in ("input_tokens", "cached_input_tokens", "output_tokens",
                      "reasoning_tokens", "counted_usd", "listed_usd"):
            value = costs.get(field) if field.endswith("_usd") else row[field]
            if value is None:
                item[field] = None
            elif item[field] is not None:
                item[field] += value
    for item in results.values():
        for field in ("counted_usd", "listed_usd"):
            if item[field] is not None:
                item[field] = round(item[field], 10)
        if None not in (item["input_tokens"], item["output_tokens"]):
            item["total_tokens"] = item["input_tokens"] + item["output_tokens"]
        if None not in (item["input_tokens"], item["cached_input_tokens"]):
            item["uncached_input_tokens"] = item["input_tokens"] - item["cached_input_tokens"]
    return list(results.values())


def report(db, session, worktree):
    db.row_factory = sqlite3.Row
    if worktree:
        ids = [r[0] for r in db.execute("SELECT id FROM sessions WHERE cwd = ?",
                                        (str(worktree.resolve()),))]
        if len(ids) != 1:
            raise ValueError(f"Found {len(ids)} sessions for this directory. Specify --session.")
        session = ids[0]
    rows = db.execute("""
        SELECT kind, model, outcome, input_tokens, cached_input_tokens,
               output_tokens, reasoning_tokens, cost
        FROM provider_requests WHERE session = ? ORDER BY started_ms
    """, (session,))
    rows = list(rows)
    groups = summarize(rows)
    if not groups:
        raise ValueError("No requests recorded for this session.")
    result = {"session": session, "groups": groups}
    # A cancelled request can lack usage. Keep the true total unknown while
    # exposing a lower bound from requests with complete token counts.
    metered = [r for r in rows if r["input_tokens"] is not None and r["output_tokens"] is not None]
    if len(metered) != len(rows):
        result["unmetered_requests"] = len(rows) - len(metered)
        result["metered_only"] = summarize(metered)
    return result


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    source = parser.add_mutually_exclusive_group(required=True)
    source.add_argument("--session", help="full session ID")
    source.add_argument("--worktree", type=Path, help="directory with exactly one session")
    parser.add_argument("--db", type=Path, default=Path.home() / ".albedo/albedo.sqlite")
    args = parser.parse_args()
    try:
        db = sqlite3.connect(args.db.resolve().as_uri() + "?mode=ro", uri=True)
        print(json.dumps(report(db, args.session, args.worktree), indent=2))
    except (ValueError, sqlite3.Error) as exc:
        parser.error(str(exc))
