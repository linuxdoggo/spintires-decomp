"""Research reservations and compact findings. Never store model transcripts or binaries."""
import json
import re
import secrets

SCHEMA = """
CREATE TABLE IF NOT EXISTS research (
    id INTEGER PRIMARY KEY, module TEXT NOT NULL, sha TEXT NOT NULL, va INTEGER NOT NULL,
    owner TEXT NOT NULL, receipt TEXT UNIQUE NOT NULL, started TEXT DEFAULT CURRENT_TIMESTAMP,
    finished TEXT, report TEXT, UNIQUE(module,sha,va)
);
CREATE UNIQUE INDEX IF NOT EXISTS research_active ON research(owner) WHERE finished IS NULL;
CREATE TABLE IF NOT EXISTS research_links (
    job INTEGER REFERENCES research(id), va INTEGER NOT NULL, PRIMARY KEY(job,va)
);
CREATE INDEX IF NOT EXISTS research_va ON research_links(va);
"""


def available(db):
    return db.execute("SELECT 1 FROM sqlite_master WHERE type='table' AND name='research'").fetchone()


def active(db, owner):
    if not available(db):
        return None
    row = db.execute("""SELECT id AS job, module, sha, va, receipt, started
        FROM research WHERE owner=? AND finished IS NULL""", (owner,)).fetchone()
    return dict(row) if row else None


def targets(db, module, sha):
    return [r[0] for r in db.execute("""SELECT t.va FROM targets t JOIN tasks q ON t.task=q.id
        WHERE module=? AND json_extract(q.manifest,'$.retail_sha256')=?
        AND NOT EXISTS (SELECT 1 FROM research r WHERE r.module=t.module AND r.sha=? AND r.va=t.va)
        ORDER BY EXISTS (SELECT 1 FROM outcomes o JOIN attempts a ON a.id=o.attempt
            WHERE a.task=q.id AND o.va=t.va AND o.decision IN ('held','rejected')) DESC,
            q.id DESC,t.va LIMIT 1000""", (module, sha, sha))]


def claim(db, owner, module, sha, va):
    from coordinator import write
    if type(va) is not int or not re.fullmatch("[0-9a-f]{64}", sha):
        raise ValueError("Invalid identity")
    with write(db):
        if va not in targets(db, module, sha):
            return None
        receipt = secrets.token_hex(16)
        job = db.execute("INSERT INTO research(module,sha,va,owner,receipt) VALUES(?,?,?,?,?)",
                         (module, sha, va, owner, receipt)).lastrowid
        return dict(job=job, receipt=receipt)


def validate(report, seed):
    if set(report) != {"facts", "hypothesis", "question", "revision", "tokens", "incomplete"}:
        raise ValueError("Unexpected research fields")
    if (type(report["tokens"]) is not int or not 0 <= report["tokens"] < 10**9
            or type(report["incomplete"]) is not bool or not re.fullmatch("[a-f0-9]{40}", report["revision"])):
        raise ValueError("Invalid provenance")
    for key in ("hypothesis", "question"):
        value = report[key]
        if not isinstance(value, str) or not value.strip() or len(value) > 500 or not value.isprintable():
            raise ValueError("Expected short plain text")
    facts = report["facts"]
    if not isinstance(facts, dict) or f"0x{seed:08x}" not in facts or not 1 <= len(facts) <= 6:
        raise ValueError("Missing or excessive evidence")
    for address, items in facts.items():
        if not re.fullmatch("0x[0-9a-f]{8}", address) or not isinstance(items, list) or len(items) > 12:
            raise ValueError("Invalid evidence")
        for text in items:
            if not isinstance(text, str) or not 1 <= len(text) <= 256 or not text.isprintable():
                raise ValueError("Invalid observation")


def finish(db, owner, job, receipt, report):
    from coordinator import write
    with write(db):
        row = db.execute("SELECT * FROM research WHERE id=? AND owner=? AND receipt=?",
                         (job, owner, receipt)).fetchone()
        if not row:
            raise ValueError("Unknown research claim")
        validate(report, row["va"])
        raw = json.dumps(report, sort_keys=True, allow_nan=False)
        if row["finished"]:
            if row["report"] != raw:
                raise ValueError("Inconsistent retry")
            return job
        db.execute("UPDATE research SET finished=CURRENT_TIMESTAMP,report=? WHERE id=?", (raw,job))
        db.executemany("INSERT INTO research_links VALUES(?,?)",
                       [(job,int(a,16)) for a in report["facts"]])
    return job


def abandon(db, owner, job, receipt):
    from coordinator import write
    with write(db):
        changed = db.execute("""UPDATE research SET finished=CURRENT_TIMESTAMP
            WHERE id=? AND owner=? AND receipt=? AND finished IS NULL""", (job,owner,receipt))
        if not changed.rowcount:
            raise ValueError("No matching active claim")
        return job


def lookup(db, module, va, sha=None):
    if not available(db):
        return []
    rows = db.execute("""SELECT r.* FROM research r JOIN research_links l ON l.job=r.id
        WHERE r.module=? AND l.va=? AND (? IS NULL OR r.sha=?) ORDER BY r.id DESC LIMIT 3""",
                      (module,va,sha,sha))
    result = []
    for row in rows:
        data = json.loads(row["report"])
        result.append(dict(job=row["id"], seed=f"0x{row['va']:08x}", sha=row["sha"],
                           revision=data["revision"], facts=data["facts"][f"0x{va:08x}"],
                           unverified_hypothesis=data["hypothesis"], question=data["question"]))
    return result


def snapshot(db):
    if not available(db):
        return []
    items = []
    for row in db.execute("SELECT * FROM research ORDER BY id DESC LIMIT 20"):
        report = json.loads(row["report"]) if row["report"] else {}
        state = "reviewed" if report else "stopped" if row["finished"] else "running"
        items.append(dict(job=row["id"], module=row["module"], seed=f"0x{row['va']:08x}",
                          owner=row["owner"], state=state, **report))
    return items
