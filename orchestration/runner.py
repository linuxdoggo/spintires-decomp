"""Run a bounded number of queued fresh batches, or recover one without inference."""
import argparse
from contextlib import closing
import fcntl
from io import StringIO
import json
from pathlib import Path
import signal
import sqlite3
import sys
import tempfile
import time

import albedo_usage
import coordinator as queue
import fresh
import isolated_score
import worker


def usage(session):
    if session:
        try:
            with closing(sqlite3.connect(worker.DB.as_uri() + "?mode=ro", uri=True)) as db:
                return albedo_usage.report(db, session, None)
        except (sqlite3.Error, ValueError) as exc:
            print(f"Usage unavailable for {session}: {exc}", file=sys.stderr)


def prepare(manifest):
    unit = manifest["unit"]
    folder, _, _, prompt = fresh.prepare(unit["module"], [int(a, 16) for a in manifest["targets"]],
                                         unit["no_sse2"])
    if json.loads((folder / "task.json").read_text()) != manifest:
        raise ValueError("Stale task or mismatched build identity")
    return folder, prompt


def score(db, attempt, owner, session, folder):
    output = isolated_score.score(folder)
    state = queue.finish(db, attempt, owner, stopped=True, reason="scored", folder=output,
                         usage=usage(session))
    print(f"attempt={attempt} state={state} output={output}", flush=True)


def run_one(db, owner, effort, timeout):
    job = queue.claim(db, owner)
    if not job:
        return False
    attempt = job["attempt"]
    print(f"task={job['task']} attempt={attempt}", flush=True)
    session = None
    stopped = False
    reply = StringIO()

    def ready(sid):
        nonlocal session
        queue.bind(db, attempt, owner, folder, sid)
        session = sid

    def complete():
        tmp = folder / "reply.tmp"
        tmp.write_text(reply.getvalue())
        tmp.replace(folder / "reply.txt")

    def idle(sid):
        nonlocal stopped
        stopped = sid == session

    try:
        folder, prompt = prepare(job["manifest"])
        with (folder / "runner.lock").open("a") as lock, tempfile.TemporaryDirectory() as cwd:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
            worker.run(Path(cwd), effort, prompt, timeout, reply=reply,
                       on_ready=ready, on_complete=complete, on_idle=idle)
            if not stopped:
                raise RuntimeError("Session stop unconfirmed")
            score(db, attempt, owner, session, folder)
    except BaseException as exc:
        if session is None or (stopped and not (folder / "reply.txt").exists()):
            queue.finish(db, attempt, owner, stopped=True, reason=f"{type(exc).__name__} during " +
                         ("proposal" if session else "preparation"),
                         usage=usage(session))
        else:
            print(f"Claim retained. Check session {session} and {folder} before "
                  f"--recover {attempt} or manual finish.", file=sys.stderr)
        raise
    return True


def recover(db, owner, attempt):
    row = db.execute("""SELECT folder, session, manifest FROM attempts JOIN tasks ON tasks.id=task
                        WHERE attempts.id=? AND worker=? AND finished IS NULL""",
                     (attempt, owner)).fetchone()
    if not row or not row["folder"]:
        raise ValueError("No bound active attempt for this worker")
    folder, sid = Path(row["folder"]), row["session"]
    with (folder / "runner.lock").open("a") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        reply = (folder / "reply.txt").read_bytes()
        before = worker.account(sid)
        if not worker.idle(sid):
            raise RuntimeError("Session not idle")
        time.sleep(4)
        if not worker.idle(sid) or before != worker.account(sid):
            raise RuntimeError("Session not stable")
        clean, _ = prepare(json.loads(row["manifest"]))
        (clean / "reply.txt").write_bytes(reply)
        score(db, attempt, owner, sid, clean)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--db", type=Path, default=queue.DEFAULT_DB)
    parser.add_argument("--worker", required=True)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--limit", type=int, default=1)
    mode.add_argument("--recover", type=int)
    parser.add_argument("--timeout", type=int, default=150)
    parser.add_argument("--effort", choices=["low", "high"], default="low")
    args = parser.parse_args()
    if args.timeout <= 0 or args.limit <= 0 or not args.worker.strip():
        parser.error("Provide a worker name and positive timeout and limit")
    signal.signal(signal.SIGTERM, worker.interrupted)
    isolated_score.preflight()
    with closing(queue.connect(args.db)) as db:
        if args.recover is not None:
            return recover(db, args.worker, args.recover)
        for _ in range(args.limit):
            if not run_one(db, args.worker, args.effort, args.timeout):
                print("No claimable tasks")
                break


if __name__ == "__main__":
    main()
