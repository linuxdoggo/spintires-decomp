"""Run a bounded number of queued fresh batches, or recover one without inference."""
import argparse
from concurrent.futures import FIRST_COMPLETED, ThreadPoolExecutor, wait
from contextlib import closing, nullcontext, contextmanager
import fcntl
from io import StringIO
import json
from pathlib import Path
import signal
import sqlite3
import sys
import subprocess
import tempfile
import time

import albedo_usage
import coordinator as queue
import fresh
import isolated_score
import worker
from remote import Remote


def usage(session):
    if session:
        try:
            with closing(sqlite3.connect(worker.DB.as_uri() + "?mode=ro", uri=True)) as db:
                return albedo_usage.report(db, session, None)
        except (sqlite3.Error, ValueError) as exc:
            print(f"Usage unavailable for {session}: {exc}", file=sys.stderr)


def prepare(manifest):
    unit = manifest["unit"]
    if unit["module"] not in ("SpinTires.exe", "Game.dll") or type(unit["no_sse2"]) is not bool:
        raise ValueError("Invalid module or flags")
    folder, _, _, prompt = fresh.prepare(unit["module"], [int(a, 16) for a in manifest["targets"]],
                                         unit["no_sse2"])
    expected = json.loads((folder / "task.json").read_text())
    if expected != manifest:
        same_rev = (expected["revision"] == manifest.get("revision")
                    or fresh.same_decomp_revision(manifest.get("revision")))
        candidate = dict(expected, revision=manifest["revision"]) if same_rev else expected
        prefix = "exe" if unit["module"] == "SpinTires.exe" else "game"
        legacy = dict(candidate, unit=dict(candidate["unit"], name=f"{prefix}/trial",
                                           source=f"src/{prefix}/trial.cpp"))
        if manifest not in (candidate, legacy):
            raise ValueError("Stale task or mismatched build identity")
        (folder / "task.json").write_text(json.dumps(manifest, indent=2))
    return folder, prompt


def finish(db, attempt, owner, reason, session, folder=None):
    if isinstance(db, Remote):
        return db.finish(attempt, reason, usage(session), folder)
    return queue.finish(db, attempt, owner, stopped=True, reason=reason, folder=folder,
                        usage=usage(session))


def _score_dir(output):
    best = output / "best"
    return best if (best / "scores.json").exists() else output


def _score_rank(output):
    sc = json.loads((_score_dir(output) / "scores.json").read_text())
    return (sc.get("raw_exact_bytes", 0), sum(f.get("percent", 0.0) for f in sc.get("functions", [])))


def _refine_prompt(folder, output=None):
    """Build a compact 1-turn refinement prompt for >=95% relocation-free near-misses or MSVC compile errors."""
    if output is not None:
        sd = _score_dir(output)
        scores_path = sd / "scores.json"
        if not scores_path.exists():
            return None
        sc = json.loads(scores_path.read_text())
        near = [f for f in sc.get("functions", [])
                if 95.0 <= f.get("percent", 0.0) < 100.0
                and not f.get("raw_exact") and f.get("relocations", 0) == 0]
        if not near:
            return None
        triage = json.loads((sd / "triage.json").read_text()) if (sd / "triage.json").exists() else {}
        src_path = (output / "candidate.cpp") if (output / "candidate.cpp").exists() else (output / "proposal.cpp")
        if not src_path.exists():
            return None
        source = src_path.read_text()[:16000]
        notes = []
        for f in near:
            tr = triage.get(f.get("symbol", ""), {})
            line = f"- {f['address']} ({f['size']}B, {f['percent']:.2f}%): hint={tr.get('hint', 'review')}"
            if tr.get("target") or tr.get("base"):
                line += f" target={tr.get('target')} base={tr.get('base')}"
            notes.append(line)
        return (
            "Fix only the listed near-miss function(s) to match MSVC9 x86 bytes exactly. "
            "Keep all other functions and // FUNCTION: annotations intact. "
            "Return one complete MSVC9 x86 C++03 source file only. No tools or Markdown.\n"
            "Near-miss diff hints:\n" + "\n".join(notes) + "\n\nCurrent source:\n" + source
        )
    log_path = folder / "compile.log"
    reply_path = folder / "reply.txt"
    if not log_path.exists() or not reply_path.exists():
        return None
    err_lines = [l.strip() for l in log_path.read_text().splitlines() if "error C" in l]
    if not err_lines:
        return None
    snippet = "\n".join(err_lines[:8])[:1000]
    source = reply_path.read_text()[:16000]
    return (
        "Fix the MSVC9 compile error(s) below with minimal changes. "
        "Keep all // FUNCTION: annotations and DECOMP_OFFSET_ASSERTs valid. "
        "Return one complete MSVC9 x86 C++03 source file only. No tools or Markdown.\n"
        "Compiler errors:\n" + snippet + "\n\nCurrent source:\n" + source
    )


def _finalize(db, attempt, owner, session, output):
    (output / "attempt.json").write_text(json.dumps(attempt))
    state = finish(db, attempt, owner, "scored", session, output)
    print(f"attempt={attempt} state={state} output={output}", flush=True)
    return output


def score(db, attempt, owner, session, folder):
    output = isolated_score.score(folder)
    return _finalize(db, attempt, owner, session, output)


def run_one(db, owner, effort, timeout, *, skip_rejected=False, max_active=1, refine=False):
    job = db.claim(max_active=max_active) if isinstance(db, Remote) else queue.claim(db, owner, max_active=max_active)
    if not job:
        return False
    attempt = job["attempt"]
    print(f"task={job['task']} attempt={attempt}", flush=True)
    session = None
    stopped = False
    reply = StringIO()

    def ready(sid):
        nonlocal session
        if isinstance(db, Remote):
            db.bind(folder, sid)
        else:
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
        if isinstance(db, Remote):
            import research
            try:
                extra = research.context(db, job["manifest"])
            except (OSError, ValueError, KeyError, subprocess.SubprocessError) as exc:
                print(f"Skipping optional research context ({type(exc).__name__})", flush=True)
            else:
                if extra:
                    prompt += extra
                    (folder / "prompt.txt").write_text(prompt)
                    print("Added locally checked research observations", flush=True)
        tag = f"task={job['task']} att={attempt}"
        with (folder / "runner.lock").open("a") as lock, tempfile.TemporaryDirectory() as cwd:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
            worker.run(Path(cwd), effort, prompt, timeout, reply=reply,
                       on_ready=ready, on_complete=complete, on_idle=idle, label=tag)
            if not stopped:
                raise RuntimeError("Session stop unconfirmed")
            output = None
            first_exc = None
            try:
                output = isolated_score.score(folder)
            except isolated_score.Rejected as exc:
                first_exc = exc
            if refine:
                rprompt = _refine_prompt(folder, output=output)
                if rprompt:
                    print(f"[{tag}] Running bounded low-effort refinement turn", flush=True)
                    rreply = StringIO()
                    rstopped = False
                    rsession = None
                    def _rready(sid):
                        nonlocal rsession
                        rsession = sid
                    def _ridle(sid):
                        nonlocal rstopped
                        rstopped = sid == rsession
                    try:
                        worker.run(Path(cwd), "low", rprompt, timeout, reply=rreply,
                                   on_ready=_rready, on_idle=_ridle, label=tag + " refine")
                        if rstopped and rreply.getvalue().strip():
                            (folder / "reply.first.txt").write_bytes((folder / "reply.txt").read_bytes())
                            tmp_r = folder / "reply.tmp"
                            tmp_r.write_text(rreply.getvalue())
                            tmp_r.replace(folder / "reply.txt")
                            refined = isolated_score.score(folder)
                            if output is None or _score_rank(refined) > _score_rank(output):
                                output = refined
                                first_exc = None
                    except (isolated_score.Rejected, RuntimeError, OSError) as rexc:
                        print(f"[{tag}] Refinement skipped/kept baseline ({rexc})", file=sys.stderr, flush=True)
            if output is not None:
                return _finalize(db, attempt, owner, session, output)
            if not skip_rejected:
                raise first_exc
            finish(db, attempt, owner, "Proposal failed local validation or compilation", session)
            print(first_exc, file=sys.stderr, flush=True)
            return None
    except BaseException as exc:
        if session is None or (stopped and not (folder / "reply.txt").exists()):
            phase = "proposal" if session else "preparation"
            finish(db, attempt, owner, f"{type(exc).__name__} during {phase}", session)
        else:
            print(f"Claim retained. Check session {session} and {folder} before "
                  f"--recover {attempt} or manual finish.", file=sys.stderr)
        raise


def recover(db, owner, attempt):
    if isinstance(db, Remote):
        row = db.resume(attempt)
    else:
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
        return score(db, attempt, owner, sid, clean)


@contextmanager
def companion(profile, limit):
    if not profile:
        yield
        return
    child = subprocess.Popen([sys.executable, "-u", str(Path(__file__).with_name("research.py")),
                              "--remote", str(profile), "--limit", str(limit)])
    try:
        yield
        code = child.wait()
        if code:
            print(f"Research stopped ({code}). Check the research claim before retrying.", file=sys.stderr)
    finally:
        if child.poll() is None:
            child.terminate()
            child.wait()
            print("Companion research worker interrupted. Check/recover its active claim before retrying.",
                  file=sys.stderr)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    backend = parser.add_mutually_exclusive_group()
    backend.add_argument("--remote", type=Path, help="private HTTPS worker profile")
    backend.add_argument("--db", type=Path, default=queue.DEFAULT_DB)
    parser.add_argument("--worker")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--limit", type=int, default=1)
    mode.add_argument("--recover", type=int)
    parser.add_argument("--workers", type=int, default=1, help="1–4 concurrent matching workers")
    parser.add_argument("--skip-rejected", action="store_true",
                        help="block unscorable replies, stop after two consecutive rejections")
    parser.add_argument("--review", action="store_true", help="prepare a patch from this run")
    parser.add_argument("--gate", action="store_true", help="also run a disposable full byte gate")
    parser.add_argument("--timeout", type=int, default=150)
    research_mode = parser.add_mutually_exclusive_group()
    research_mode.add_argument("--research-profile", type=Path, help="run a parallel research worker")
    research_mode.add_argument("--no-research", action="store_true", help="skip configured research worker")
    parser.add_argument("--research-limit", type=int, default=1, help="1–10 research jobs per run")
    parser.add_argument("--effort", choices=["low", "high"], default="low")
    parser.add_argument("--refine", action="store_true", help="allow at most 1 low-effort refinement turn on >=95%% near-misses or MSVC compile errors")
    import review
    publish_mode = parser.add_mutually_exclusive_group()
    publish_mode.add_argument("--publish", action="store_true",
                              help="gate and push accepted matches to automated/verified-matches")
    publish_mode.add_argument("--local-only", action="store_true",
                              help="suppress configured GitHub publication")
    review.review_options(parser)
    args = parser.parse_args()
    if args.publish:
        args.auto_commit = True
    review.validate_options(parser, args)
    if args.remote and args.auto_commit and not args.local_only:
        import publish
        args.publish = args.publish or publish.enabled()
    if args.publish:
        import publish
        publish.check_origin()
        print("GitHub publication enabled for " + publish.BRANCH, flush=True)
    if args.remote:
        if args.worker:
            parser.error("Remote ownership comes from the profile")
        client = Remote(args.remote)
        if client.role != "worker":
            parser.error("Expected a worker profile")
        args.worker = client.name
    if not 1 <= args.research_limit <= 10:
        parser.error("--research-limit must be 1–10")
    if args.remote and args.auto_commit and not args.no_research and not args.research_profile and args.recover is None:
        configured = subprocess.run(["git", "config", "--local", "--get", "spintires.researchProfile"],
                                    cwd=Path(__file__).parent, text=True, stdout=subprocess.PIPE)
        if configured.returncode == 0:
            args.research_profile = Path(configured.stdout.strip()).expanduser()
    if args.research_profile:
        if not args.remote or args.recover is not None:
            parser.error("Parallel research requires a normal shared run")
        researcher = Remote(args.research_profile)
        if researcher.role != "research" or researcher.base != client.base:
            parser.error("Expected a research profile for the same server")
    if args.timeout <= 0 or args.limit <= 0 or not (args.worker or "").strip():
        parser.error("Provide a worker name and positive timeout and limit")
    if not 1 <= args.workers <= 4:
        parser.error("--workers must be 1–4")
    if args.workers > 1 and args.recover is not None:
        parser.error("--workers > 1 cannot be used with --recover")
    signal.signal(signal.SIGTERM, worker.interrupted)
    isolated_score.preflight()
    outputs = []
    run_error = None
    with companion(args.research_profile, args.research_limit), (
            nullcontext(client) if args.remote else closing(queue.connect(args.db))) as db:
        try:
            if args.recover is not None:
                outputs.append(recover(db, args.worker, args.recover))
            else:
                run_many(db, args.worker, args.effort, args.timeout, args.limit,
                         skip_rejected=args.skip_rejected, workers=args.workers,
                         outputs=outputs, refine=args.refine)
        except (Exception, SystemExit) as exc:
            run_error = exc
            print(f"Worker run stopped early: {exc}", file=sys.stderr, flush=True)
        if outputs and (args.review or args.gate or args.ai_review or args.auto_commit):
            out = review.review(outputs, full_gate=args.gate, ai_review=args.ai_review,
                          second=args.second_model, auto_commit=args.auto_commit,
                          repair_rejected=args.repair_rejected, queue_target=(db, args.worker))
            if args.publish and (out / "integration.json").exists():
                publish.publish([out], push=True)
                if args.remote:
                    import report_outcomes
                    report_outcomes.sync_github(out, client)
    if run_error is not None:
        raise run_error


def _backend_factory(db):
    if isinstance(db, Remote):
        path = db.path
        return lambda: nullcontext(Remote(path))
    if isinstance(db, sqlite3.Connection):
        row = db.execute("PRAGMA database_list").fetchone()
        path = row["file"] if row else ""
        if path:
            return lambda: closing(queue.connect(path))
    raise ValueError("Concurrent workers require a file-backed database or remote profile")


def run_many(db, owner, effort, timeout, limit, *, skip_rejected=False, workers=1, backend_factory=None, outputs=None, refine=False):
    if type(workers) is not int or not 1 <= workers <= 4:
        raise ValueError("--workers must be 1–4")
    if outputs is None:
        outputs = []
    if workers == 1:
        rejected = 0
        for _ in range(limit):
            try:
                result = run_one(db, owner, effort, timeout, skip_rejected=skip_rejected, refine=refine)
            except ValueError as exc:
                if isinstance(exc, isolated_score.Rejected):
                    raise
                print(f"Skipping task after preparation error: {exc}", file=sys.stderr, flush=True)
                continue
            if result is False:
                print("No claimable tasks")
                break
            if result is None:
                rejected += 1
                if rejected >= 2:
                    raise SystemExit("Stopped after two consecutive rejections. Check compile.log.")
            else:
                rejected = 0
                outputs.append(result)
        return outputs

    factory = backend_factory or _backend_factory(db)

    def task():
        with factory() as worker_db:
            return run_one(worker_db, owner, effort, timeout,
                           skip_rejected=skip_rejected, max_active=workers, refine=refine)

    rejected = 0
    dispatched = 0
    exhausted = False
    error = None
    in_flight = set()

    with ThreadPoolExecutor(max_workers=workers) as pool:
        while dispatched < min(workers, limit):
            in_flight.add(pool.submit(task))
            dispatched += 1
        while in_flight:
            done, in_flight = wait(in_flight, return_when=FIRST_COMPLETED)
            for future in done:
                try:
                    result = future.result()
                except ValueError as exc:
                    if isinstance(exc, isolated_score.Rejected):
                        if error is None:
                            error = exc
                    else:
                        print(f"Skipping task after preparation error: {exc}", file=sys.stderr, flush=True)
                    continue
                except BaseException as exc:
                    if error is None:
                        error = exc
                    continue
                if result is False:
                    if not exhausted:
                        print("No claimable tasks")
                        exhausted = True
                elif result is None:
                    rejected += 1
                    if rejected >= 2 and error is None:
                        error = SystemExit("Stopped after two consecutive rejections. Check compile.log.")
                else:
                    rejected = 0
                    outputs.append(result)
            while not exhausted and error is None and dispatched < limit and len(in_flight) < workers:
                in_flight.add(pool.submit(task))
                dispatched += 1
    if error is not None:
        raise error
    return outputs


if __name__ == "__main__":
    main()
