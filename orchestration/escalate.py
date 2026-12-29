"""One Low attempt followed by at most one High handoff in a disposable worktree."""
import argparse
from pathlib import Path
import signal
import sys
import tempfile

from handoff import build_unit, prepare
from worker import interrupted, run


def compare(before, after):
    if before[:3] != after[:3]:
        raise ValueError("Unit source, module or annotations changed")
    old, new = before[3], after[3]
    if old.keys() != new.keys() or any(new[k] < old[k] for k in old):
        raise ValueError("Escalation regressed the unit")
    return [k for k in new if new[k] == 100 and old[k] < 100]


def pipeline(root, unit, prompt, timeout):
    if prompt is not None:
        run(root, "low", prompt, timeout)
    before = build_unit(root, unit)
    handoff = prepare(root, unit, before)
    if not handoff:
        print("All annotated functions exact. Skipping High.")
        return
    folder = Path(tempfile.mkdtemp(prefix="handoff-", dir=root / "decomp/build"))
    (folder / "low.cpp").write_bytes(before[0].read_bytes())
    (folder / "prompt.txt").write_text(handoff)
    print(f"Saved Low source and prompt in {folder}", flush=True)
    run(root, "high", handoff, timeout)
    gained = compare(before, build_unit(root, unit))
    print("New exact symbols:", gained)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cwd", required=True, type=Path)
    start = parser.add_mutually_exclusive_group(required=True)
    start.add_argument("--prompt", type=Path, help="initial task for Low")
    start.add_argument("--resume", action="store_true", help="use existing Low output")
    parser.add_argument("--timeout", type=int, required=True, help="seconds per stage")
    parser.add_argument("unit")
    args = parser.parse_args()
    if args.timeout <= 0:
        parser.error("timeout must be positive")
    signal.signal(signal.SIGTERM, interrupted)
    try:
        pipeline(args.cwd.resolve(), args.unit, args.prompt.read_text() if args.prompt else None, args.timeout)
    except TimeoutError as exc:
        sys.exit(f"Timeout: {exc}. Inspect the worktree before resuming.")
