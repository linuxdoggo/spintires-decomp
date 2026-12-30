"""Prepare a small reconstruction task or score reviewed source without inference."""
import argparse
from contextlib import closing, contextmanager
from io import StringIO
import json
from pathlib import Path
import re
import shutil
import signal
import subprocess
import sys
import tempfile
import threading

from agents import ROOT, byte_gate, decomp_build
import decomp_inspect
import batch
import coordinator
import diagnose
import permute
import repair
from handoff import build_unit
from worker import interrupted

_CAPTURE_LOCK = threading.Lock()
_CAPTURE_LOCAL = threading.local()
_CAPTURE_DEPTH = 0
_ORIG_STDOUT = None


class _ThreadLocalStdout:
    def __init__(self, fallback):
        self._fallback = fallback

    def _target(self):
        return getattr(_CAPTURE_LOCAL, "stream", None) or self._fallback

    def write(self, data):
        return self._target().write(data)

    def flush(self):
        return self._target().flush()

    def __getattr__(self, name):
        return getattr(self._target(), name)


@contextmanager
def _capture_stdout(stream):
    global _CAPTURE_DEPTH, _ORIG_STDOUT
    with _CAPTURE_LOCK:
        if _CAPTURE_DEPTH == 0:
            _ORIG_STDOUT = sys.stdout
            sys.stdout = _ThreadLocalStdout(_ORIG_STDOUT)
        _CAPTURE_DEPTH += 1
    prev = getattr(_CAPTURE_LOCAL, "stream", None)
    _CAPTURE_LOCAL.stream = stream
    try:
        yield stream
    finally:
        _CAPTURE_LOCAL.stream = prev
        with _CAPTURE_LOCK:
            _CAPTURE_DEPTH -= 1
            if _CAPTURE_DEPTH == 0:
                sys.stdout = _ORIG_STDOUT
                _ORIG_STDOUT = None


def decomp_revision(ref="HEAD", *, root=None):
    cwd = ROOT if root is None else root
    rev = subprocess.check_output(
        ["git", "log", "-1", "--format=%H", ref, "--", "decomp", "tools"],
        cwd=cwd, text=True,
    ).strip()
    if rev:
        return rev
    return subprocess.check_output(["git", "rev-parse", ref], cwd=cwd, text=True).strip()


def same_decomp_revision(rev, ref="HEAD", *, root=None):
    if not isinstance(rev, str) or not re.fullmatch(r"[0-9a-f]{40}", rev):
        return False
    cwd = ROOT if root is None else root
    result = subprocess.run(
        ["git", "diff", "--quiet", rev, ref, "--", "decomp", "tools"],
        cwd=cwd, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
    )
    return result.returncode == 0


def targets(index, addresses):
    if not 1 <= len(addresses) <= 5 or len(set(addresses)) != len(addresses):
        raise ValueError("Supply one to five distinct addresses")
    result = {}
    end = 0
    for va in sorted(addresses):
        row = index.get(va)
        if not row or row["heuristic"] != "0" or row["status"] != "ok":
            raise ValueError(f"{va:#x} needs a non-heuristic, ok function export")
        size = int(row["bytes"])
        if size <= 0 or va < end:
            raise ValueError(f"Invalid size or overlapping target at {va:#x}")
        result[va] = size
        end = va + size
    if sum(result.values()) > 512:
        raise ValueError("Choose a smaller task (512 retail bytes maximum)")
    return result


def check_owners(module, sizes, index):
    # Include unregistered work in progress as well as manifest sources.
    paths = {ROOT / "decomp" / u["source"] for u in decomp_build.load_units()
             if u["module"] == module}
    paths.update(p for p in (ROOT / "decomp/src").rglob("*") if p.is_file()
                 and p.suffix.lower() in {".cpp", ".cxx", ".cc", ".c", ".h", ".hpp", ".inl"})
    for path in sorted(paths):
        for line in path.read_text().splitlines():
            match = decomp_build.FUNC_RE.match(line)
            if not match or match[1] != module:
                continue
            start = int(match[2], 16)
            size = int(match[4] or index.get(start, {}).get("bytes", 1))
            if any(start < va + n and va < start + max(size, 1) for va, n in sizes.items()):
                raise ValueError(f"Already owned or overlapping {start:#x} in {path}")


def infer_no_sse2(listing, module):
    """Infer whether a batch needs /arch:SSE2 omitted based on retail disassembly."""
    has_x87 = has_sse = False
    for line in listing.splitlines():
        match = re.match(r"^\s*[0-9a-fA-F]+:\s+(?:[0-9a-fA-F]{2}\s+)+(\S+)(?:\s+(.*))?$", line)
        if not match:
            continue
        mnem = match.group(1).lower()
        ops = (match.group(2) or "").lower()
        if mnem.startswith("f") and not mnem.startswith("fx"):
            has_x87 = True
        if "%xmm" in ops:
            has_sse = True
    if has_x87 and not has_sse:
        return True
    if has_sse and not has_x87:
        return False
    return module == "SpinTires.exe" and not has_sse


def prepare(module, addresses, no_sse2=None):
    errors = []
    byte_gate.check_hash_contract(errors)
    if errors:
        raise ValueError("\n".join(errors))
    index = decomp_inspect.load_tsv(module)
    sizes = targets(index, addresses)
    check_owners(module, sizes, index)
    pe = decomp_inspect.PEInfo(ROOT / "Spintires" / module)
    listing = StringIO()
    with _capture_stdout(listing):
        for va, size in sizes.items():
            decomp_inspect.disasm_func(pe, index, va, size)
    if no_sse2 is None:
        no_sse2 = infer_no_sse2(listing.getvalue(), module)
    prompt = f"""Return one complete MSVC9 x86 C++03 source file only. No tools or Markdown.
Reconstruct each listed {module} function once with natural names, standard ABI,
clean control flow and partial structs. Include only #include "decomp_macros.h".
Use DECOMP_OFFSET_ASSERT for observed fields. Document uncertain types in comments.
Before each definition add // FUNCTION: {module} 0xXXXXXXXX <mangled-symbol> size=N
using the supplied address and decimal byte count. Declare each method in its
struct and define it outside. Use simple unique method names, no overloads.
Put each definition immediately after its annotation. If the symbol is unknown,
use FUN_XXXXXXXX with the function address. No inline asm, byte arrays,
volatile tricks, barriers, stubs, pragmas or flag changes. Default flags with
no_sse2={no_sse2}. A local compiler will score this. Retail AT&T disassembly follows.
{listing.getvalue()}"""
    if len(prompt) > 24000:
        raise ValueError("Choose a smaller task (24000 prompt characters maximum)")
    prefix = "exe" if module == "SpinTires.exe" else "game"
    stem = f"match_{min(sizes):08x}"
    unit = dict(name=f"{prefix}/{stem}", source=f"src/{prefix}/{stem}.cpp",
                module=module, no_sse2=no_sse2, complete=False)
    build = ROOT / "decomp/build"
    build.mkdir(exist_ok=True)
    folder = Path(tempfile.mkdtemp(dir=build, prefix="fresh-"))
    revision = decomp_revision()
    task = dict(revision=revision, unit=unit, retail_sha256=byte_gate.PINNED[module],
                targets={f"0x{k:08x}": v for k, v in sizes.items()})
    (folder / "task.json").write_text(json.dumps(task, indent=2))
    (folder / "prompt.txt").write_text(prompt)
    return folder, unit, sizes, prompt


def validate(path, module, sizes):
    entries = decomp_build.parse_annotations(path, module)
    actual = {int(e["address"], 16): e.get("size") for e in entries}
    if (actual != sizes or len(entries) != len(sizes)
            or len({e["symbol"] for e in entries}) != len(entries)
            or any(e.get("relocs") for e in entries)):
        raise ValueError("Expected one unique symbol per requested VA and size, no relocation overrides")


def score(folder, unit, sizes, source, *, fix=False):
    if decomp_build.detect_compiler()[0] != "msvc9":
        raise ValueError("Scoring requires MSVC9")
    path = folder / "decomp" / unit["source"]
    path.parent.mkdir(parents=True)
    shutil.copyfile(source, path)
    validate(path, unit["module"], sizes)
    if fix:
        changes = repair.repair(path, unit["no_sse2"])
        validate(path, unit["module"], sizes)
        (folder / "symbols.json").write_text(json.dumps(changes, indent=2))
    for name in (".tools", "analysis", "Spintires", "decomp/include"):
        (folder / name).symlink_to(ROOT / name)
    shutil.copytree(ROOT / "tools", folder / "tools", ignore=shutil.ignore_patterns("__pycache__"))
    (folder / "decomp/units.json").write_text(json.dumps({"units": [unit]}))
    baseline = build_unit(folder, unit["name"])
    _, _, annotations, scores = baseline
    checks = diagnose.raw_checks(folder, unit, annotations)
    rows = [dict(symbol=s, address=a["address"], size=a["size"], percent=scores[s], **checks[s])
            for s, a in annotations.items()]
    report = dict(functions=rows, objdiff_exact_bytes=sum(r["size"] for r in rows if r["percent"] == 100),
                  raw_exact_bytes=sum(r["size"] for r in rows if r["raw_exact"] and not r["relocations"]),
                  total_bytes=sum(sizes.values()))
    (folder / "scores.json").write_text(json.dumps(report, indent=2))
    print(json.dumps(report, indent=2))
    hints = diagnose.report(folder, unit["name"], baseline)
    for symbol, check in checks.items():
        if check["relocations"] or (scores[symbol] == 100) != check["raw_exact"]:
            hints[symbol] = dict(address=annotations[symbol]["address"], hint="review referents and bytes")
            print(f"{symbol}: review referents and bytes")
    (folder / "triage.json").write_text(json.dumps(hints, indent=2))
    return baseline


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("module", choices=("SpinTires.exe", "Game.dll"))
    parser.add_argument("addresses", nargs="+", type=lambda s: int(s, 16))
    parser.add_argument("--no-sse2", action="store_true")
    action = parser.add_mutually_exclusive_group()
    action.add_argument("--remote", type=Path, metavar="PROFILE", help="enqueue for shared workers")
    action.add_argument("--enqueue", type=Path, metavar="DB", help="queue this manifest without inference")
    action.add_argument("--source", type=Path, help="compile a reviewed local file")
    action.add_argument("--effort", choices=("low", "high"), help="ask Albedo once and save reply for review")
    parser.add_argument("--timeout", type=int, help="seconds per model prompt")
    parser.add_argument("--permute", action="store_true", help="try bounded local permutations on misses")
    parser.add_argument("--repair", action="store_true", help="derive declarations and compiler symbols")
    args = parser.parse_args()
    if args.repair and not args.source:
        parser.error("--repair requires --source")
    if args.permute and not args.source:
        parser.error("--permute requires --source")
    if args.effort and (args.timeout or 0) <= 0:
        parser.error("--effort requires a positive --timeout")
    if args.timeout is not None and not args.effort:
        parser.error("--timeout requires --effort")
    signal.signal(signal.SIGTERM, interrupted)
    folder, unit, sizes, prompt = prepare(args.module, args.addresses, args.no_sse2)
    print(f"Task saved in {folder}", flush=True)
    if args.remote:
        from remote import Remote
        task = Remote(args.remote).call("enqueue", manifest=json.loads((folder / "task.json").read_text()))
        print(f"Queued shared task {task}")
    elif args.enqueue:
        with closing(coordinator.connect(args.enqueue)) as db:
            task = coordinator.enqueue(db, json.loads((folder / "task.json").read_text()))
            print(f"Queued task {task}")
    elif args.source:
        baseline = score(folder, unit, sizes, args.source, fix=args.repair)
        if args.permute:
            permute.attempt(folder, unit["name"], baseline)
            candidate = folder / "candidate.cpp"
            if candidate.exists():
                print("Independent rebuild of local candidate")
                score(folder / "best", unit, sizes, candidate)
    elif args.effort:
        batch.propose(folder, prompt, args.timeout, args.effort)
        print("Review reply.txt before scoring with --source")


if __name__ == "__main__":
    try:
        main()
    except (ValueError, OSError, subprocess.CalledProcessError, TimeoutError) as error:
        raise SystemExit(str(error))
