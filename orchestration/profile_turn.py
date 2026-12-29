"""Profile one local Albedo turn sequence without emitting prompt or tool text."""
import argparse
import json
from pathlib import Path
import sqlite3
import subprocess


def timeline(rows, events):
    tools = [e for e in events if e["Type"] == "tool"]
    result = []
    previous = None
    for row in rows:
        at = row["started_ms"]
        calls = [e for e in tools if previous is not None and previous <= e["Timestamp"] < at]
        result.append(dict(
            request=len(result)+1, input=row["input_tokens"], cached=row["cached_input_tokens"],
            output=row["output_tokens"], reasoning=row["reasoning_tokens"],
            preceding_tools=len(calls),
            failed_tools=sum(e["ToolStatus"] == "failed" for e in calls),
            result_bytes=sum(len((e["ToolResult"] or "").encode()) for e in calls),
        ))
        previous = at
    return result


def profile(db, session):
    db.row_factory = sqlite3.Row
    rows = db.execute("""
        SELECT started_ms, input_tokens, cached_input_tokens, output_tokens, reasoning_tokens
        FROM provider_requests WHERE session = ? AND kind = 'turn' ORDER BY started_ms
    """, (session,)).fetchall()
    if not rows:
        raise ValueError("No matching provider requests. Supply a full session ID.")
    log = json.loads(subprocess.check_output(
        ["albedo", "sessions", "read", session, "1000", "--json"], timeout=20))
    return timeline(rows, log["events"])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("session")
    args = parser.parse_args()
    db_path = Path.home()/".albedo/albedo.sqlite"
    with sqlite3.connect(db_path.as_uri()+"?mode=ro", uri=True) as db:
        print(json.dumps(profile(db, args.session), indent=2))
