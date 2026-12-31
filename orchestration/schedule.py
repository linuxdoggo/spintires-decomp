"""Plan fresh batches offline, optionally reserve them in a local or shared queue."""
import argparse
from contextlib import closing, nullcontext
import json
import re
import shutil
import signal
from pathlib import Path

import coordinator
import fresh
from remote import Remote
from agents import ROOT


def exclusions(db, module):
    if isinstance(db, Remote):
        return db.call("ranges", module=module)
    return coordinator.ranges(db, module)


def previous_trials(module, build):
    """Exclude completed proposal attempts, including pre-coordinator sweeps."""
    for reply in build.glob("fresh-*/reply.txt"):
        path = reply.with_name("task.json")
        if not path.is_file():
            continue
        task = json.loads(path.read_text())
        if task["unit"]["module"] == module:
            for address, size in task["targets"].items():
                va = int(address, 16)
                yield va, va + size


def benchmark_addresses(module, directory):
    # Older benchmark runs predate SQLite. Skip literal VAs in committed notes.
    for path in sorted(directory.glob("*.md")):
        for value in re.findall(r"(?i)\b0x([a-f0-9]{8})\b", path.read_text()):
            va = int(value, 16)
            if (va >= 0x10000000) == (module == "Game.dll"):
                yield va, va + 1


def shortlist(module, path, excluded, count, batch_size, minimum, maximum):
    """Filter a curated address list or find_abi_leaves.py output in input order."""
    index = fresh.decomp_inspect.load_tsv(module)
    batches, current, total, selected = [], [], 0, 0
    for line in path.read_text().splitlines():
        if not line.strip().startswith("0x"):
            continue
        va = int(line.split()[0], 16)
        row = index.get(va)
        if not row or row["heuristic"] != "0" or row["status"] != "ok":
            continue
        size = int(row["bytes"])
        if not minimum <= size <= maximum or any(a < va + size and va < b for a,b in excluded):
            continue
        if current and (len(current) >= batch_size or total + size > 512):
            batches.append(current)
            current, total = [], 0
        current.append(va)
        excluded.append((va, va+size))
        total += size
        selected += 1
        if selected == count:
            break
    if current:
        batches.append(current)
    return batches


def schedule(db, module, *, count, batch_size, min_size, max_size, no_sse2, enqueue,
             avoid=(), candidates=None, pack=False):
    excluded = exclusions(db, module)
    excluded.extend(previous_trials(module, ROOT / "decomp/build"))
    excluded.extend(benchmark_addresses(module, ROOT / "orchestration/benchmarks"))
    for path in avoid:
        with closing(coordinator.readonly(path)) as other:
            excluded.extend(exclusions(other, module))
    if candidates:
        batches = shortlist(module, candidates, excluded, count, batch_size, min_size, max_size)
    else:
        from selector import select
        batches = select(module, excluded, count=count, batch_size=batch_size,
                         min_size=min_size, max_size=max_size, pack=pack)
    # Prepare the full plan before making reservations. Enqueue rechecks overlaps
    # inside each transaction in case another scheduler beat us to a range.
    plan = []
    for addresses in batches:
        folder, _, sizes, _ = fresh.prepare(module, addresses, no_sse2)
        try:
            manifest = json.loads((folder / "task.json").read_text())
        finally:
            if folder.name.startswith("fresh-"):
                shutil.rmtree(folder, ignore_errors=True)
        plan.append((manifest, sum(sizes.values())))
    for manifest, size in plan:
        task = "preview"
        if enqueue:
            task = (db.call("enqueue", manifest=manifest) if isinstance(db, Remote)
                    else coordinator.enqueue(db, manifest))
        fp = "x87" if manifest["unit"].get("no_sse2") else "sse2"
        print(f"{task}  {size:3d} bytes  [{fp}]  {' '.join(manifest['targets'])}", flush=True)
    print(f"{len(plan)} batches, {sum(len(m['targets']) for m, _ in plan)} functions")
    return plan


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    source = parser.add_mutually_exclusive_group()
    source.add_argument("--db", type=Path, default=coordinator.DEFAULT_DB)
    source.add_argument("--remote", type=Path)
    parser.add_argument("--avoid", type=Path, action="append", default=[],
                        help="also skip work in this existing local queue, repeatable")
    parser.add_argument("--module", choices=["SpinTires.exe", "Game.dll"], default="SpinTires.exe")
    parser.add_argument("--candidates", type=Path, help="restrict to a curated list of 0x addresses")
    parser.add_argument("--pack", action="store_true", help="combine compatible small ranked batches")
    parser.add_argument("--count", type=int, default=15)
    parser.add_argument("--batch-size", type=int, default=3)
    parser.add_argument("--min-size", type=int, default=16)
    parser.add_argument("--max-size", type=int, default=100)
    fp_mode = parser.add_mutually_exclusive_group()
    fp_mode.add_argument("--no-sse2", dest="no_sse2", action="store_true", default=None,
                         help="force x87 (omit /arch:SSE2) for all batches; default auto-detects per batch")
    fp_mode.add_argument("--sse2", dest="no_sse2", action="store_false",
                         help="force /arch:SSE2 for all batches; default auto-detects per batch")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--enqueue", action="store_true")
    mode.add_argument("--run", action="store_true", help="spend quota in a new local queue, then review")
    parser.add_argument("--gate", action="store_true", help="also run a disposable full build with --run")
    parser.add_argument("--timeout", type=int, default=180, help="seconds per prompt")
    import review
    parser.add_argument("--python-only", action="store_true", help="skip the independent High review during --run")
    review.review_options(parser)
    args = parser.parse_args()
    if args.run and not args.python_only:
        args.ai_review = True
    if args.python_only and (not args.run or args.auto_commit or args.ai_review or args.second_model):
        parser.error("--python-only requires --run without AI options")
    review.validate_options(parser, args)
    if not (1 <= args.batch_size <= 5 and 1 <= args.count <= 500
            and 1 <= args.min_size <= args.max_size <= 512):
        parser.error("Choose 1–500 functions, 1–5 per batch and sizes within 1–512")
    if args.pack and args.candidates:
        parser.error("--candidates already fills batches in input order")
    if (args.gate or args.ai_review or args.auto_commit) and not args.run:
        parser.error("Review options require --run")
    if args.run:
        if args.remote or args.db == coordinator.DEFAULT_DB or args.timeout < 1:
            parser.error("--run requires an explicit new local --db and positive timeout")
        import isolated_score
        import worker
        signal.signal(signal.SIGTERM, worker.interrupted)
        isolated_score.preflight()
        args.db.parent.mkdir(exist_ok=True, parents=True)
        args.db.touch(exist_ok=False, mode=0o600)
    if args.remote:
        context = nullcontext(Remote(args.remote))
    elif args.enqueue or args.run:
        context = closing(coordinator.connect(args.db))
    else:
        context = closing(coordinator.readonly(args.db)) if args.db.exists() else nullcontext(None)
    with context as db:
        plan = schedule(db, args.module, count=args.count, batch_size=args.batch_size,
                 min_size=args.min_size, max_size=args.max_size, no_sse2=args.no_sse2,
                 enqueue=args.enqueue or args.run, avoid=args.avoid, candidates=args.candidates, pack=args.pack)
        if args.run and plan:
            import runner
            outputs = runner.run_many(db, "local", "low", args.timeout, len(plan), skip_rejected=True)
            if outputs:
                review.review(outputs, full_gate=args.gate, ai_review=args.ai_review,
                              second=args.second_model, auto_commit=args.auto_commit, repair_rejected=args.repair_rejected,
                              queue_target=(db, "local"))


if __name__ == "__main__":
    main()
