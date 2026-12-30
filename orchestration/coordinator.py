"""Local queue for reviewed fresh.py batches. All operations are offline."""
import argparse
from contextlib import closing, contextmanager
import json
from pathlib import Path
import sqlite3

import notes
import knowledge
import outcomes

DEFAULT_DB = Path(__file__).resolve().parent / "data/state.sqlite"
SCHEMA = """
CREATE TABLE IF NOT EXISTS tasks (
    id INTEGER PRIMARY KEY,
    manifest TEXT UNIQUE NOT NULL,
    state TEXT NOT NULL DEFAULT 'queued' CHECK(state IN ('queued','claimed','blocked','review'))
);
CREATE TABLE IF NOT EXISTS targets (
    module TEXT NOT NULL, va INTEGER NOT NULL, size INTEGER NOT NULL,
    task INTEGER NOT NULL REFERENCES tasks,
    PRIMARY KEY(module,va)
);
CREATE TABLE IF NOT EXISTS resources (
    task INTEGER NOT NULL REFERENCES tasks, name TEXT NOT NULL,
    PRIMARY KEY(task,name)
);
CREATE INDEX IF NOT EXISTS resource_name ON resources(name);
CREATE TABLE IF NOT EXISTS attempts (
    id INTEGER PRIMARY KEY, task INTEGER NOT NULL REFERENCES tasks,
    worker TEXT NOT NULL, started TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
    finished TEXT, session TEXT UNIQUE, result TEXT
);
CREATE UNIQUE INDEX IF NOT EXISTS one_active_attempt ON attempts(task) WHERE finished IS NULL;
"""


def readonly(path):
    db = sqlite3.connect(Path(path).resolve().as_uri() + "?mode=ro", uri=True)
    db.row_factory = sqlite3.Row
    return db


def ranges(db, module):
    if db is None:
        return []
    return [(r[0], r[1]) for r in db.execute(
        "SELECT va, va+size FROM targets WHERE module=? ORDER BY va", (module,))]


def connect(path=DEFAULT_DB):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    db = sqlite3.connect(path, isolation_level=None)
    db.row_factory = sqlite3.Row
    db.execute("PRAGMA foreign_keys=ON")
    db.execute("PRAGMA busy_timeout=5000")
    db.execute("PRAGMA journal_mode=WAL")
    try:
        version = db.execute("PRAGMA user_version").fetchone()[0]
        if version == 0:
            db.executescript("BEGIN IMMEDIATE;\n" + SCHEMA + notes.SCHEMA + "\nCOMMIT;")
        if version < 2:
            with write(db):
                # Another process may have upgraded the database while we waited.
                if db.execute("PRAGMA user_version").fetchone()[0] < 2:
                    db.execute("ALTER TABLE attempts ADD COLUMN folder TEXT")
                    db.execute("PRAGMA user_version=2")
        if version < 3:
            db.executescript("BEGIN IMMEDIATE;\n" + outcomes.SCHEMA + "\nPRAGMA user_version=3; COMMIT;")
        if version < 4:
            with write(db):
                if not any(r["name"] == "github_sha" for r in db.execute("PRAGMA table_info(outcomes)")):
                    db.execute("ALTER TABLE outcomes ADD COLUMN github_sha TEXT")
                db.execute("PRAGMA user_version=4")
        if version < 5:
            db.executescript("BEGIN IMMEDIATE;\n" + knowledge.SCHEMA + "\nPRAGMA user_version=5; COMMIT;")
        elif version != 5:
            raise ValueError(f"Unsupported database version {version}")
    except BaseException:
        db.close()
        raise
    return db


@contextmanager
def write(db):
    # Choose and reserve work under one SQLite writer lock.
    db.execute("BEGIN IMMEDIATE")
    try:
        yield
        db.commit()
    except BaseException:
        db.rollback()
        raise


def enqueue(db, manifest, files=()):
    module = manifest["unit"]["module"]
    unit = manifest["unit"]["name"]
    if module not in ("SpinTires.exe", "Game.dll") or not unit or not manifest["revision"] or not manifest["retail_sha256"]:
        raise ValueError("Missing or invalid build identity")
    targets = manifest["targets"]
    if not 1 <= len(targets) <= 5:
        raise ValueError("Expected one fresh batch of one to five targets")
    resources = {"unit:" + unit}
    for name in [manifest["unit"]["source"], *files]:
        path = Path(name)
        if path.is_absolute() or ".." in path.parts or not path.parts:
            raise ValueError("Use paths relative to decomp/")
        resources.add("file:" + path.as_posix())
    key = json.dumps(manifest, sort_keys=True)
    with write(db):
        existing = db.execute("SELECT id FROM tasks WHERE manifest=?", (key,)).fetchone()
        if existing:
            saved = {r[0] for r in db.execute("SELECT name FROM resources WHERE task=?", (existing[0],))}
            if resources != saved:
                raise ValueError("Existing task has different file reservations")
            return existing[0]
        task = db.execute("INSERT INTO tasks(manifest) VALUES (?)", (key,)).lastrowid
        for address, size in targets.items():
            va = int(address, 16)
            if type(size) is not int or size <= 0 or va < 0 or va + size > 2**32:
                raise ValueError("Invalid address range")
            overlap = db.execute("""SELECT task FROM targets
                WHERE module=? AND va < ? AND va+size > ?""", (module, va+size, va)).fetchone()
            if overlap:
                raise ValueError(f"{address} overlaps task {overlap[0]}")
            db.execute("INSERT INTO targets VALUES (?,?,?,?)", (module, va, size, task))
        db.executemany("INSERT INTO resources VALUES (?,?)", [(task, r) for r in resources])
        return task


def claim(db, worker, *, receipt=None, max_active=1):
    if not worker.strip():
        raise ValueError("Worker name required")
    if type(max_active) is not int or not 1 <= max_active <= 4:
        raise ValueError("max_active must be an integer between 1 and 4")
    with write(db):
        active = db.execute("SELECT COUNT(*) FROM attempts WHERE worker=? AND finished IS NULL",
                            (worker,)).fetchone()[0]
        if active >= max_active:
            if receipt:
                raise ValueError("This worker already has the maximum number of active claims. Check active before continuing")
            return None
        task = db.execute("""
            SELECT id, manifest FROM tasks AS t
            WHERE state='queued' AND NOT EXISTS (
                SELECT 1 FROM resources AS wanted
                JOIN resources AS held ON held.name=wanted.name
                JOIN tasks AS owner ON owner.id=held.task
                WHERE wanted.task=t.id AND owner.state='claimed'
            ) ORDER BY id LIMIT 1""").fetchone()
        if not task:
            return None
        db.execute("UPDATE tasks SET state='claimed' WHERE id=?", (task["id"],))
        attempt = db.execute("INSERT INTO attempts(task,worker,session) VALUES (?,?,?)",
                             (task["id"], worker, receipt)).lastrowid
        return dict(task=task["id"], attempt=attempt, manifest=json.loads(task["manifest"]))


def bind(db, attempt, worker, folder, session):
    """Persist session identity before the first billable prompt."""
    cursor = db.execute("""UPDATE attempts SET folder=?,session=?
        WHERE id=? AND worker=? AND finished IS NULL AND session IS NULL""",
        (str(folder.resolve()), session, attempt, worker))
    if cursor.rowcount != 1:
        raise ValueError("Claim missing, already bound or no longer active")


def finish(db, attempt, worker, *, stopped, reason, folder=None, usage=None):
    """Only close a claim once its owner has confirmed the session stopped."""
    return submit(db, attempt, worker, stopped=stopped, reason=reason, usage=usage,
                  local_folder=folder)


def read_report(folder):
    folder = Path(folder)
    scored = folder / "best" if (folder / "best").exists() else folder
    return dict(manifest=json.loads((folder / "task.json").read_text()),
                scores=json.loads((scored / "scores.json").read_text()),
                triage=json.loads((scored / "triage.json").read_text()))


def submit(db, attempt, worker, *, stopped, reason, usage=None, report=None,
           local_folder=None, receipt=None):
    """Validate an in-memory report. Only local finish supplies a filesystem path."""
    if not stopped or not reason.strip():
        raise ValueError("Confirm the stop and give a reason before releasing work")
    row = db.execute("""SELECT manifest FROM tasks JOIN attempts ON tasks.id=attempts.task
                        WHERE attempts.id=? AND worker=?""", (attempt, worker)).fetchone()
    if not row:
        raise ValueError("Unknown attempt or wrong worker")
    manifest = json.loads(row["manifest"])
    result = dict(reason=reason, usage=usage)
    state = "blocked"
    if local_folder is not None:
        if json.loads((Path(local_folder) / "task.json").read_text()) != manifest:
            raise ValueError("Result manifest does not match claim")
        report = read_report(local_folder)
    if report is not None:
        if report["manifest"] != manifest:
            raise ValueError("Result manifest does not match claim")
        scores = report["scores"]
        rows = scores["functions"]
        if (len(rows) != len(manifest["targets"]) or
                {int(r["address"], 16): r["size"] for r in rows} !=
                {int(k, 16): v for k, v in manifest["targets"].items()}):
            raise ValueError("Result targets do not match claim")
        result.update(scores=scores, triage=report["triage"])
        if local_folder is not None:
            result["folder"] = str(Path(local_folder).resolve())
        state = "review"
    encoded = json.dumps(result, sort_keys=True, allow_nan=False)
    session = usage["session"] if usage is not None else None
    with write(db):
        previous = db.execute("SELECT task,result,session FROM attempts WHERE id=?", (attempt,)).fetchone()
        if receipt is not None and receipt != previous["session"]:
            raise ValueError("Stale claim")
        if previous["session"] and session and previous["session"] != session:
            raise ValueError("Wrong session for this attempt")
        if previous["result"] is not None:
            if previous["result"] == encoded:
                return state
            raise ValueError("Attempt already closed with a different result")
        db.execute("""UPDATE attempts SET finished=CURRENT_TIMESTAMP, session=coalesce(?,session), result=?
                      WHERE id=?""", (session, encoded, attempt))
        db.execute("UPDATE tasks SET state=? WHERE id=?", (state, previous["task"]))
    return state


def requeue(db, task):
    changed = db.execute("UPDATE tasks SET state='queued' WHERE id=? AND state IN ('review','blocked')",
                         (task,))
    if not changed.rowcount:
        raise ValueError("Only blocked or reviewed candidates can be retried")
    return task


def lookup_function(db, module, va):
    row = db.execute("""SELECT task,state,manifest FROM targets JOIN tasks ON targets.task=tasks.id
                        WHERE module=? AND va=?""", (module, va)).fetchone()
    if not row:
        return None
    decisions = {}
    if outcomes.available(db):
        decisions = {r["attempt"]: dict(r) for r in db.execute(
            "SELECT o.* FROM outcomes o JOIN attempts a ON o.attempt=a.id WHERE a.task=? AND o.va=?",
            (row["task"], va))}
    history = []
    for attempt in db.execute("SELECT * FROM attempts WHERE task=? ORDER BY id DESC", (row["task"],)):
        item = dict(attempt)
        if item["result"]:
            item["result"] = json.loads(item["result"])
        if attempt["id"] in decisions:
            item["outcome"] = decisions[attempt["id"]]
        history.append(item)
    return dict(task=row["task"], state=row["state"], manifest=json.loads(row["manifest"]),
                attempts=history)


def status(db):
    rows = db.execute("""
        SELECT tasks.id AS task, state, manifest, attempts.id AS attempt, worker, started, session, folder
        FROM tasks LEFT JOIN attempts ON attempts.task=tasks.id AND finished IS NULL
        ORDER BY tasks.id""")
    result = []
    for row in rows:
        item = dict(row)
        manifest = json.loads(item.pop("manifest"))
        item.update(module=manifest["unit"]["module"], targets=list(manifest["targets"]))
        result.append(item)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--db", type=Path, default=DEFAULT_DB)
    commands = parser.add_subparsers(dest="command", required=True)
    commands.add_parser("status")
    add = commands.add_parser("enqueue")
    add.add_argument("manifest", type=Path)
    add.add_argument("--file", action="append", default=[], help="additional shared file under decomp/")
    commands.add_parser("claim").add_argument("worker")
    done = commands.add_parser("finish")
    done.add_argument("attempt", type=int)
    done.add_argument("worker")
    done.add_argument("--stopped", action="store_true", required=True)
    done.add_argument("--reason", required=True)
    done.add_argument("--folder", type=Path, help="fresh scoring folder, omit to record a blocker")
    done.add_argument("--usage", type=Path, help="JSON from albedo_usage.py")
    commands.add_parser("requeue").add_argument("task", type=int)
    lookup = commands.add_parser("lookup")
    lookup.add_argument("module")
    lookup.add_argument("va", type=lambda s: int(s, 16))
    for action in ("post", "discover"):
        cmd = commands.add_parser(action)
        cmd.add_argument("author")
        cmd.add_argument("tag")
        cmd.add_argument("text")
        if action == "discover":
            cmd.add_argument("--evidence", required=True)
    commands.add_parser("board").add_argument("--tag")
    search = commands.add_parser("search")
    search.add_argument("query")
    search.add_argument("--tag")
    a = parser.parse_args()
    with closing(connect(a.db)) as db:
        match a.command:
            case "status":
                return status(db)
            case "enqueue":
                return enqueue(db, json.loads(a.manifest.read_text()), a.file)
            case "claim":
                return claim(db, a.worker)
            case "finish":
                usage = json.loads(a.usage.read_text()) if a.usage else None
                return finish(db, a.attempt, a.worker, stopped=a.stopped, reason=a.reason,
                              folder=a.folder, usage=usage)
            case "requeue":
                return requeue(db, a.task)
            case "lookup":
                return lookup_function(db, a.module, a.va)
            case "post":
                return notes.post_message(db, a.author, a.text, a.tag)
            case "board":
                return notes.read_board(db, a.tag)
            case "discover":
                return notes.publish_discovery(db, a.author, a.text, a.evidence, a.tag)
            case "search":
                return notes.search_knowledge(db, a.query, a.tag)


if __name__ == "__main__":
    try:
        print(json.dumps(main(), indent=2))
    except (ValueError, KeyError, TypeError, OSError, sqlite3.Error) as error:
        raise SystemExit(f"Coordinator: {error}")
