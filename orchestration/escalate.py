"""One Low attempt followed by at most one follow-up in a disposable worktree."""
import argparse
from pathlib import Path
import signal
import sys
import tempfile

import batch
import diagnose
from handoff import build_unit, prepare
from worker import interrupted, run


def compare(before, after):
    if before[:3] != after[:3]:
        raise ValueError("Unit source, module or annotations changed")
    old, new = before[3], after[3]
    if old.keys() != new.keys() or any(new[k] < old[k] for k in old):
        raise ValueError("Escalation regressed the unit")
    return [k for k in new if new[k] == 100 and old[k] < 100]


def pipeline(root, unit, prompt, timeout, *, batch_effort=None, triage_only=False):
    if prompt is not None:
        run(root, "low", prompt, timeout)
    before = build_unit(root, unit)
    if triage_only:
        diagnose.report(root, unit, before)
        return
    if batch_effort:
        handoff, spans = batch.packet(root, unit, before)
    else:
        handoff = prepare(root, unit, before)
    if not handoff:
        print("All annotated functions exact. Skipping follow-up.")
        return
    folder = Path(tempfile.mkdtemp(prefix="handoff-", dir=root / "decomp/build"))
    (folder / "low.cpp").write_bytes(before[0].read_bytes())
    (folder / "prompt.txt").write_text(handoff)
    print(f"Saved Low source and prompt in {folder}", flush=True)
    if batch_effort:
        reply = batch.propose(folder, handoff, timeout, batch_effort)
        if before[0].read_bytes() != (folder / "low.cpp").read_bytes():
            raise ValueError("Source changed during proposal turn")
        scores = batch.evaluate(root, unit, before, spans, reply, folder)
        gained = compare(before, (*before[:3], scores))
        print("New exact symbols in review candidate:", gained)
        return
    run(root, "high", handoff, timeout)
    gained = compare(before, build_unit(root, unit))
    print("New exact symbols:", gained)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cwd", required=True, type=Path)
    start = parser.add_mutually_exclusive_group(required=True)
    start.add_argument("--prompt", type=Path, help="initial task for Low")
    start.add_argument("--resume", action="store_true", help="use existing Low output")
    parser.add_argument("--timeout", type=int, help="seconds per stage")
    parser.add_argument("--batch", choices=("low", "high"), help="request alternatives once and score locally")
    parser.add_argument("unit")
    parser.add_argument("--triage-only", action="store_true", help="offline mismatch hints, no inference")
    args = parser.parse_args()
    if args.triage_only and (not args.resume or args.batch):
        parser.error("--triage-only requires --resume and no --batch")
    if not args.triage_only and (args.timeout or 0) <= 0:
        parser.error("timeout must be positive")
    signal.signal(signal.SIGTERM, interrupted)
    try:
        pipeline(args.cwd.resolve(), args.unit, args.prompt.read_text() if args.prompt else None,
                 args.timeout, batch_effort=args.batch, triage_only=args.triage_only)
    except TimeoutError as exc:
        sys.exit(f"Timeout: {exc}. Inspect the worktree before resuming.")
