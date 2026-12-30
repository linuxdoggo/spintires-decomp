"""Worker-reported dispositions. Source, free-form model text and credentials stay local."""
import hashlib
import json
import re

SCHEMA = """
CREATE TABLE IF NOT EXISTS reviews (
    attempt INTEGER PRIMARY KEY REFERENCES attempts, digest TEXT NOT NULL,
    tokens INTEGER NOT NULL, incomplete INTEGER NOT NULL, created TEXT DEFAULT CURRENT_TIMESTAMP
);
CREATE TABLE IF NOT EXISTS outcomes (
    attempt INTEGER NOT NULL REFERENCES reviews, va INTEGER NOT NULL,
    decision TEXT NOT NULL, reason TEXT NOT NULL, gate TEXT NOT NULL,
    branch TEXT, commit_sha TEXT, patch_sha256 TEXT, symbol TEXT,
    PRIMARY KEY(attempt, va)
);
"""
REASONS = {
    "miss": "No exact match", "screen": "Source or verification check",
    "collision": "Type or symbol conflict", "human": "Needs investigation",
    "cleanup": "Unused or unsupported declaration", "naming": "Naming",
    "layout": "Unverified layout", "abi": "Calling convention or types",
    "safety": "Unsafe semantics", "other": "Reviewer objection",
    "approved": "Independent review passed",
}


def fingerprint(manifest, scores):
    data = json.dumps([manifest, scores], sort_keys=True, allow_nan=False)
    return hashlib.sha256(data.encode()).hexdigest()


def exact(row):
    return row.get("percent") == 100 and row.get("raw_exact") is True and row.get("relocations") == 0


def validate(item, score):
    if set(item) != {"decision", "reason", "gate", "branch", "commit_sha", "patch_sha256"}:
        raise ValueError("Unexpected outcome fields")
    decision, reason, gate = item["decision"], item["reason"], item["gate"]
    allowed = {"miss": {"miss"}, "held": {"screen", "collision", "human"},
               "rejected": {"cleanup", "naming", "layout", "abi", "safety", "other"},
               "accepted": {"approved"}, "committed": {"approved"}}
    if reason not in allowed[decision] or (decision == "miss") == exact(score):
        raise ValueError("Outcome disagrees with score")
    if gate not in ("not_run", "passed", "failed"):
        raise ValueError("Invalid gate")
    if decision == "committed":
        if (gate != "passed" or not re.fullmatch(r"automated/matching/review-[a-zA-Z0-9_-]{1,64}", item["branch"])
                or not re.fullmatch("[0-9a-f]{40}", item["commit_sha"])):
            raise ValueError("Expected gated local commit")
    elif item["branch"] is not None or item["commit_sha"] is not None:
        raise ValueError("Unexpected commit")
    if decision in ("accepted", "committed") and gate != "failed":
        if not re.fullmatch("[0-9a-f]{64}", item["patch_sha256"]):
            raise ValueError("Missing patch digest")
    elif item["patch_sha256"] is not None or (decision != "accepted" and gate != "not_run"):
        raise ValueError("Unexpected gate or patch")


def record(db, worker, attempt, report):
    from coordinator import write
    if type(attempt) is not int or set(report) != {"fingerprint", "tokens", "incomplete", "functions"}:
        raise ValueError("Invalid review report")
    if (type(report["tokens"]) is not int or not 0 <= report["tokens"] < 10**10
            or type(report["incomplete"]) is not bool):
        raise ValueError("Invalid usage")
    digest = hashlib.sha256(json.dumps(report, sort_keys=True, allow_nan=False).encode()).hexdigest()
    with write(db):
        row = db.execute("""SELECT a.result,t.manifest,t.id AS task,t.state FROM attempts a
            JOIN tasks t ON t.id=a.task WHERE a.id=? AND a.worker=? AND a.finished IS NOT NULL""",
                         (attempt, worker)).fetchone()
        if not row:
            raise ValueError("Expected own completed attempt")
        old = db.execute("SELECT digest FROM reviews WHERE attempt=?", (attempt,)).fetchone()
        if old:
            if old[0] != digest:
                raise ValueError("Conflicting outcome")
            return attempt
        if row["state"] != "review" or db.execute(
                "SELECT 1 FROM attempts WHERE task=? AND id>?", (row["task"], attempt)).fetchone():
            raise ValueError("Superseded attempt")
        scores = json.loads(row["result"])["scores"]
        if fingerprint(json.loads(row["manifest"]), scores) != report["fingerprint"]:
            raise ValueError("Wrong scoring evidence")
        expected = {f"0x{int(r['address'],16):08x}": r for r in scores["functions"]}
        if report["functions"].keys() != expected.keys():
            raise ValueError("Incomplete coverage")
        db.execute("INSERT INTO reviews(attempt,digest,tokens,incomplete) VALUES (?,?,?,?)",
                   (attempt, digest, report["tokens"], report["incomplete"]))
        for address, item in report["functions"].items():
            validate(item, expected[address])
            symbol = expected[address].get("symbol", "")
            if not isinstance(symbol, str) or not re.fullmatch(r"[a-zA-Z0-9_?$@]{1,250}", symbol):
                symbol = None
            db.execute("""INSERT INTO outcomes(attempt,va,decision,reason,gate,branch,commit_sha,patch_sha256,symbol)
                       VALUES (:attempt,:va,:decision,:reason,:gate,
                        :branch,:commit_sha,:patch_sha256,:symbol)""",
                       dict(item, attempt=attempt, va=int(address,16), symbol=symbol))
    return attempt


def available(db):
    return db.execute("SELECT 1 FROM sqlite_master WHERE type='table' AND name='outcomes'").fetchone()


def snapshot(db):
    result = dict(tokens=0, incomplete=0, committed_bytes=0, counts={}, functions=[])
    if not available(db):
        return result
    result["tokens"], result["incomplete"] = db.execute(
        "SELECT coalesce(sum(tokens),0),coalesce(sum(incomplete),0) FROM reviews").fetchone()
    rows = db.execute("""SELECT o.*, a.worker, t.module, t.size, a.task FROM outcomes o
        JOIN attempts a ON a.id=o.attempt JOIN targets t ON t.task=a.task AND t.va=o.va
        WHERE NOT EXISTS (SELECT 1 FROM attempts newer WHERE newer.task=a.task AND newer.id>a.id)
        ORDER BY o.attempt DESC, o.va""")
    for row in rows:
        decision = row["decision"]
        counts = result["counts"]
        counts[decision] = counts.get(decision, 0) + 1
        if decision == "committed":
            result["committed_bytes"] += row["size"]
        if decision != "miss":
            result["functions"].append(dict(row, va=f"0x{row['va']:08x}"))
    return result


def publication(db, worker, local, github):
    """Attach the verified GitHub commit without rewriting the original review."""
    from coordinator import write
    if not all(re.fullmatch("[0-9a-f]{40}", sha) for sha in (local, github)):
        raise ValueError("Invalid commit ID")
    with write(db):
        rows = db.execute("""SELECT o.github_sha FROM outcomes o JOIN attempts a ON a.id=o.attempt
            WHERE o.commit_sha=? AND a.worker=? AND o.decision='committed' AND o.gate='passed'""",
                          (local, worker)).fetchall()
        if not rows or any(row[0] not in (None, github) for row in rows):
            raise ValueError("Unknown or conflicting publication")
        db.execute("""UPDATE outcomes SET github_sha=? WHERE commit_sha=? AND attempt IN
                   (SELECT id FROM attempts WHERE worker=?)""", (github, local, worker))
    return github
