"""Centralized CLI front door for the Spintires orchestration pipeline."""
import argparse
import base64
import json
from pathlib import Path
import subprocess
import sys
import urllib.error
import urllib.request

ORCH = Path(__file__).resolve().parent
ROOT = ORCH.parent
CONFIG_KEYS = (
    ("worker", "spintires.workerProfile"),
    ("research", "spintires.researchProfile"),
    ("reader", "spintires.readerProfile"),
    ("publish", "spintires.publishVerified"),
)


def _git_config_get(key, cwd=None):
    res = subprocess.run(["git", "config", "--local", "--get", key],
                         cwd=ORCH if cwd is None else cwd, text=True,
                         stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
    return res.stdout.strip() if res.returncode == 0 and res.stdout.strip() else None


def _git_config_set(key, value, cwd=None):
    subprocess.run(["git", "config", "--local", key, str(value)],
                   cwd=ORCH if cwd is None else cwd, check=True)


def load_config(cwd=None):
    return {
        name: (Path(val).expanduser() if (val and name != "publish") else val)
        for name, key in CONFIG_KEYS
        for val in (_git_config_get(key, cwd=cwd),)
    }


def resolve_profile(args, kind, cfg):
    override = getattr(args, f"{kind}_profile", None)
    return Path(override).expanduser() if override else cfg.get(kind)


def require_profile(args, kind, cfg):
    path = resolve_profile(args, kind, cfg)
    if not path:
        raise SystemExit(f"Missing {kind} profile. Pass --{kind}-profile or run:\n"
                         f"  python3 orchestration/spin.py config --{kind}-profile /path/to/{kind}.json")
    return path


def _remote(profile):
    if str(ORCH) not in sys.path:
        sys.path.insert(0, str(ORCH))
    from remote import Remote
    return Remote(profile)


def fetch_status(reader_profile):
    client = _remote(reader_profile)
    token = base64.b64encode(f"{client.name}:{client.token}".encode("ascii")).decode("ascii")
    req = urllib.request.Request(client.base + "/api/status")
    req.add_unredirected_header("Authorization", "Basic " + token)
    with client.http.open(req, timeout=15) as resp:
        return json.load(resp)


def fetch_active_matching(worker_profile):
    client = _remote(worker_profile)
    try:
        res = client.call("active", all=True)
    except urllib.error.HTTPError as exc:
        if exc.code != 409:
            raise
        res = client.call("active")
    return ([] if not res else res if isinstance(res, list) else [res])


def fetch_active_research(research_profile):
    return _remote(research_profile).call("semantic_active")


def _fmt_va(va):
    return f"0x{va:08x}" if isinstance(va, int) else str(va)


def format_status(snapshot, matching_claims=None, research_claim=None, *, verbose=False):
    counts = snapshot.get("counts") or {}
    states = ("queued", "claimed", "review", "blocked", "done")
    total = counts.get("total", sum(counts.get(s, 0) for s in states))
    outcomes = snapshot.get("outcomes") or {}
    oc = outcomes.get("counts") or {}
    lines = [
        f"Tasks: {' '.join(f'{s}={counts.get(s, 0)}' for s in states)} (total={total})",
        f"Outcomes: committed={oc.get('committed', 0)} ({outcomes.get('committed_bytes', 0)} bytes) "
        f"held={oc.get('held', 0)} rejected={oc.get('rejected', 0)} miss={oc.get('miss', 0)}",
        "Recent research:",
    ]
    research = snapshot.get("research") or []
    if research:
        for item in research[:5]:
            lines.append(f"  #{item.get('job')} [{item.get('state')}] {item.get('module')} {item.get('seed')} ({item.get('owner')})")
    else:
        lines.append("  (none)")
    lines.append("Active claims:")
    claims_out = []
    for c in matching_claims or []:
        m = c.get("manifest") or {}
        unit = (m.get("unit") or {}).get("name", "?")
        claims_out.append(f"  matching: attempt={c.get('attempt')} task={c.get('task')} unit={unit} ({len(m.get('targets') or {})} targets)")
    if research_claim:
        claims_out.append(f"  research: job={research_claim.get('job')} {research_claim.get('module')} {_fmt_va(research_claim.get('va'))}")
    lines.extend(claims_out or ["  (none)"])
    if verbose:
        lines.append("Tasks detail:")
        tasks_map = snapshot.get("tasks") or {}
        detail_lines = []
        for state in ("queued", "claimed", "blocked"):
            for item in tasks_map.get(state) or []:
                vas = ", ".join(t.get("address", "?") for t in (item.get("targets") or []))
                detail_lines.append(
                    f"  #{item.get('id')} [{item.get('state', state)}] {item.get('module', '?')} {vas}"
                )
        lines.extend(detail_lines or ["  (none)"])
    return "\n".join(lines)


def build_enqueue_cmd(worker_profile, args):
    cmd = [sys.executable, str(ORCH / "schedule.py"), "--remote", str(worker_profile),
           "--module", args.module, "--count", str(args.count), "--batch-size", str(args.batch_size),
           "--min-size", str(args.min_size), "--max-size", str(args.max_size)]
    if args.no_sse2 is True:
        cmd.append("--no-sse2")
    elif args.no_sse2 is False:
        cmd.append("--sse2")
    for flag in ("pack", "enqueue"):
        if getattr(args, flag):
            cmd.append("--" + flag.replace("_", "-"))
    return cmd


def build_run_cmd(worker_profile, args, research_override=None):
    cmd = [sys.executable, str(ORCH / "runner.py"), "--remote", str(worker_profile),
           "--workers", str(args.workers), "--limit", str(args.limit)]
    if args.skip_rejected:
        cmd.append("--skip-rejected")
    if getattr(args, "refine", False):
        cmd.append("--refine")
    if args.auto_commit:
        cmd.append("--auto-commit")
        if args.repair_rejected:
            cmd.append("--repair-rejected")
    if args.local_only:
        cmd.append("--local-only")
    if args.no_research:
        cmd.append("--no-research")
    elif research_override:
        cmd.extend(["--research-profile", str(research_override)])
    if args.research_limit is not None:
        cmd.extend(["--research-limit", str(args.research_limit)])
    if args.effort:
        cmd.extend(["--effort", args.effort])
    if args.timeout is not None:
        cmd.extend(["--timeout", str(args.timeout)])
    return cmd


def build_research_cmd(research_profile, args):
    return [sys.executable, str(ORCH / "research.py"), "--remote", str(research_profile), "--limit", str(args.limit)]


def build_improve_cmd(args):
    cmd = [
        sys.executable, str(ORCH / "improve.py"),
        "--order", args.order,
        "--min-score", str(args.min_score),
        "--max-score", str(args.max_score),
        "--min-size", str(args.min_size),
        "--max-size", str(args.max_size),
        "--limit", str(args.limit),
        "--batch-size", str(args.batch_size),
        "--workers", str(args.workers),
        "--effort", args.effort,
        "--timeout", str(args.timeout),
    ]
    for opt, val in (("--unit", args.unit), ("--symbol", args.symbol), ("--module", args.module)):
        if val is not None:
            cmd.extend([opt, val])
    if args.preview:
        cmd.append("--preview")
    cmd.append("--refine" if args.refine else "--no-refine")
    cmd.append("--permute-first" if args.permute_first else "--no-permute-first")
    cmd.append("--no-apply" if (args.patch_only or not args.apply) else "--apply")
    for flag in ("allow_dirty", "include_blocked", "ai_review", "gate", "local_only"):
        if getattr(args, flag):
            cmd.append("--" + flag.replace("_", "-"))
    if args.model is not None:
        cmd.extend(["--model", args.model])
    return cmd


def build_recover_cmd(args, worker_profile=None, research_profile=None):
    if args.attempt is not None:
        return [sys.executable, str(ORCH / "runner.py"), "--remote", str(worker_profile), "--recover", str(args.attempt)]
    if args.block is not None:
        return [sys.executable, str(ORCH / "remote.py"), str(worker_profile), "block", str(args.block),
                "--stopped", "--reason", args.reason]
    if args.sync is not None:
        return [sys.executable, str(ORCH / "research.py"), "--remote", str(research_profile), "--sync", str(args.sync)]
    if args.abandon is not None:
        return [sys.executable, str(ORCH / "research.py"), "--remote", str(research_profile), "--abandon", str(args.abandon)]
    return None


def _exec(cmd):
    return subprocess.run(cmd, cwd=ROOT).returncode


def cmd_config(args):
    for key, val in (("spintires.workerProfile", args.set_worker), ("spintires.researchProfile", args.set_research),
                     ("spintires.readerProfile", args.set_reader), ("spintires.publishVerified", args.publish)):
        if val is not None:
            _git_config_set(key, val)
    cfg = load_config()
    for name, key in CONFIG_KEYS:
        print(f"{key} = {cfg[name] if cfg[name] is not None else '(unset)'}")
    return 0


def cmd_doctor(args, cfg):
    ok = _exec([sys.executable, str(ORCH / "agents.py"), "doctor"]) == 0
    if not args.no_probe:
        ok = (_exec([sys.executable, str(ORCH / "agents.py"), "probe", "albedo"]) == 0) and ok
    checks = (
        ("reader", "GET /api/status", lambda p: f"ok ({(fetch_status(p).get('counts') or {}).get('total', 0)} tasks)"),
        ("worker", "active", lambda p: f"ok ({len(fetch_active_matching(p))} active)"),
        ("research", "semantic_active", lambda p: f"ok ({'active' if fetch_active_research(p) else 'idle'})"),
    )
    for kind, label, fn in checks:
        profile = resolve_profile(args, kind, cfg)
        if not profile:
            continue
        try:
            print(f"coordinator {kind} ({label}): {fn(profile)}")
        except urllib.error.HTTPError as exc:
            print(f"coordinator {kind} ({label}): FAIL (HTTP {exc.code})")
            ok = False
        except (urllib.error.URLError, OSError, ValueError, KeyError) as exc:
            print(f"coordinator {kind} ({label}): FAIL ({type(exc).__name__})")
            ok = False
    return 0 if ok else 1


def cmd_status(args, cfg):
    snapshot = fetch_status(require_profile(args, "reader", cfg))
    worker, research = resolve_profile(args, "worker", cfg), resolve_profile(args, "research", cfg)
    print(format_status(snapshot, fetch_active_matching(worker) if worker else None,
                        fetch_active_research(research) if research else None,
                        verbose=getattr(args, "verbose", False)))
    return 0


def cmd_recover(args, cfg):
    if args.attempt is not None or args.block is not None:
        return _exec(build_recover_cmd(args, worker_profile=require_profile(args, "worker", cfg)))
    if args.sync is not None or args.abandon is not None:
        rc = _exec(build_recover_cmd(args, research_profile=require_profile(args, "research", cfg)))
        if rc == 0:
            if args.abandon is not None:
                print(f"Abandoned research job {args.abandon}.")
            else:
                print(f"Synced research job {args.sync}.")
        return rc
    worker, research = resolve_profile(args, "worker", cfg), resolve_profile(args, "research", cfg)
    if not worker and not research:
        raise SystemExit("Configure a worker or research profile first.")
    found = False
    for c in (fetch_active_matching(worker) if worker else []):
        found = True
        aid = c.get("attempt")
        unit = ((c.get("manifest") or {}).get("unit") or {}).get("name", "?")
        print(f"Active matching claim: attempt={aid} task={c.get('task')} unit={unit}")
        print(f"  Score saved reply: python3 orchestration/spin.py recover --attempt {aid}")
        print(f'  Block stuck claim: python3 orchestration/spin.py recover --block {aid} --reason "interrupted"')
    claim = fetch_active_research(research) if research else None
    if claim:
        found = True
        job = claim.get("job")
        print(f"Active research claim: job={job} {claim.get('module')} {_fmt_va(claim.get('va'))}")
        print(f"  Upload saved report: python3 orchestration/spin.py recover --sync {job}")
        print(f"  Abandon claim:       python3 orchestration/spin.py recover --abandon {job}")
    if not found:
        print("No active claims.")
    return 0


def build_parser():
    parser = argparse.ArgumentParser(description=__doc__)
    common = argparse.ArgumentParser(add_help=False)
    for kind in ("worker", "research", "reader"):
        parser.add_argument(f"--{kind}-profile", type=Path, default=None)
        common.add_argument(f"--{kind}-profile", type=Path, default=argparse.SUPPRESS)
    sub = parser.add_subparsers(dest="command", required=True)

    p_cfg = sub.add_parser("config", help="show or update local spintires.* git config")
    p_cfg.add_argument("--worker-profile", dest="set_worker")
    p_cfg.add_argument("--research-profile", dest="set_research")
    p_cfg.add_argument("--reader-profile", dest="set_reader")
    p_cfg.add_argument("--publish", choices=["true", "false"])

    p_doc = sub.add_parser("doctor", parents=[common], help="run local checks and coordinator reachability")
    p_doc.add_argument("--no-probe", action="store_true", help="skip agents.py probe albedo")
    p_st = sub.add_parser("status", parents=[common], help="print coordinator queue, outcome, and claim summary")
    p_st.add_argument("-v", "--verbose", action="store_true",
                      help="list individual queued, claimed, and blocked tasks")

    p_enq = sub.add_parser("enqueue", parents=[common], help="preview or enqueue fresh batches via schedule.py")
    p_enq.add_argument("--module", choices=["SpinTires.exe", "Game.dll"], default="SpinTires.exe")
    p_enq.add_argument("--count", type=int, default=12)
    p_enq.add_argument("--batch-size", type=int, default=4)
    p_enq.add_argument("--min-size", type=int, default=16)
    p_enq.add_argument("--max-size", type=int, default=100)
    fp_mode = p_enq.add_mutually_exclusive_group()
    fp_mode.add_argument("--no-sse2", dest="no_sse2", action="store_true", default=None,
                         help="force x87 (default auto-detects per batch)")
    fp_mode.add_argument("--sse2", dest="no_sse2", action="store_false",
                         help="force /arch:SSE2 (default auto-detects per batch)")
    p_enq.add_argument("--pack", action="store_true")
    p_enq.add_argument("--enqueue", action="store_true", help="reserve batches (default is preview-only)")

    p_run = sub.add_parser("run", parents=[common], help="run bounded matching + review via runner.py")
    p_run.add_argument("--workers", type=int, default=1)
    p_run.add_argument("--limit", type=int, default=3)
    p_run.add_argument("--skip-rejected", action=argparse.BooleanOptionalAction, default=True)
    p_run.add_argument("--refine", action=argparse.BooleanOptionalAction, default=True)
    p_run.add_argument("--repair-rejected", action=argparse.BooleanOptionalAction, default=True)
    p_run.add_argument("--auto-commit", action=argparse.BooleanOptionalAction, default=True)
    p_run.add_argument("--local-only", action="store_true")
    p_run.add_argument("--no-research", action="store_true")
    p_run.add_argument("--research-limit", type=int, default=None)
    p_run.add_argument("--effort", choices=["low", "high"], default=None)
    p_run.add_argument("--timeout", type=int, default=None)

    p_res = sub.add_parser("research", parents=[common], help="run standalone semantic research via research.py")
    p_res.add_argument("--limit", type=int, default=1)

    p_imp = sub.add_parser("improve", help="improve existing non-100%% functions via improve.py (local, single-turn)")
    p_imp.add_argument("--preview", action="store_true", help="rank & print candidate batches without spending tokens")
    p_imp.add_argument("--unit", default=None)
    p_imp.add_argument("--symbol", default=None)
    p_imp.add_argument("--module", choices=["SpinTires.exe", "Game.dll"], default=None)
    p_imp.add_argument("--order", choices=["low-score", "near-miss", "smallest"], default="low-score")
    p_imp.add_argument("--min-score", type=float, default=0.0)
    p_imp.add_argument("--max-score", type=float, default=100.0)
    p_imp.add_argument("--min-size", type=int, default=1)
    p_imp.add_argument("--max-size", type=int, default=1024)
    p_imp.add_argument("--limit", type=int, default=3)
    p_imp.add_argument("--batch-size", type=int, default=3)
    p_imp.add_argument("--workers", type=int, default=1)
    p_imp.add_argument("--effort", choices=["low", "high"], default="low")
    p_imp.add_argument("--timeout", type=int, default=180)
    p_imp.add_argument("--refine", action=argparse.BooleanOptionalAction, default=True)
    p_imp.add_argument("--permute-first", action=argparse.BooleanOptionalAction, default=True)
    p_imp.add_argument("--apply", action=argparse.BooleanOptionalAction, default=True)
    p_imp.add_argument("--patch-only", action="store_true")
    p_imp.add_argument("--allow-dirty", action="store_true")
    p_imp.add_argument("--include-blocked", action="store_true")
    p_imp.add_argument("--ai-review", action="store_true")
    p_imp.add_argument("--local-only", action="store_true", help="skip configured publication")
    p_imp.add_argument("--gate", action="store_true")
    p_imp.add_argument("--model", default=None)

    p_rec = sub.add_parser("recover", parents=[common], help="inspect or recover stuck matching/research claims")
    act = p_rec.add_mutually_exclusive_group()
    for name in ("attempt", "block", "sync", "abandon"):
        act.add_argument(f"--{name}", type=int)
    p_rec.add_argument("--reason", help="blocker reason (required with --block)")
    return parser


def main(argv=None):
    parser = build_parser()
    args = parser.parse_args(argv)
    if args.command == "config":
        return cmd_config(args)
    if args.command == "improve":
        if not 1 <= args.workers <= 4:
            parser.error("--workers must be 1–4")
        if not 1 <= args.batch_size <= 4:
            parser.error("--batch-size must be 1–4")
        if args.limit < 1:
            parser.error("--limit must be positive")
        if args.timeout < 1:
            parser.error("--timeout must be positive")
        return _exec(build_improve_cmd(args))
    cfg = load_config()
    if args.command == "doctor":
        return cmd_doctor(args, cfg)
    if args.command == "status":
        return cmd_status(args, cfg)
    if args.command == "enqueue":
        return _exec(build_enqueue_cmd(require_profile(args, "worker", cfg), args))
    if args.command == "run":
        if not 1 <= args.workers <= 4:
            parser.error("--workers must be 1–4")
        if args.limit < 1:
            parser.error("--limit must be positive")
        if args.research_limit is not None and not 1 <= args.research_limit <= 10:
            parser.error("--research-limit must be 1–10")
        if args.timeout is not None and args.timeout < 1:
            parser.error("--timeout must be positive")
        override = Path(args.research_profile).expanduser() if args.research_profile else None
        return _exec(build_run_cmd(require_profile(args, "worker", cfg), args, research_override=override))
    if args.command == "research":
        if not 1 <= args.limit <= 10:
            parser.error("--limit must be 1–10")
        return _exec(build_research_cmd(require_profile(args, "research", cfg), args))
    if args.command == "recover":
        if args.block is not None and not args.reason:
            parser.error("--block requires --reason")
        if args.reason and args.block is None:
            parser.error("--reason is only valid with --block")
        return cmd_recover(args, cfg)
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
