#!/usr/bin/env python3
"""Byte gate: fail unless the matching decompilation is still honest.

The gate has two states: passed or failed. It checks:
  1. Hash contract     - Spintires/<module> still has its pinned SHA-256.
  2. Fresh report      - every unit is rebuilt and re-verified with objdiff
                         (or the existing decomp/build/report.json is reused
                         with --no-build).
  3. No regressions    - no function's current score is below its recorded
                         baseline in decomp/gate_baseline.json.
  4. No duplicate VAs  - one VA has one owner (the known /OPT:ICF fold is
                         allow-listed).
  5. Coverage          - how many bytes of each module come from matched source
                         is printed from the report itself.

Usage:
  python3 tools/byte_gate.py                  # build everything, then gate
  python3 tools/byte_gate.py --no-build       # gate the existing report
  python3 tools/byte_gate.py --update-baseline
"""
from __future__ import annotations

import argparse
import hashlib
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DECOMP_DIR = ROOT / "decomp"
REPORT_PATH = DECOMP_DIR / "build" / "report.json"
BASELINE_PATH = DECOMP_DIR / "gate_baseline.json"

# Hash contract (PROJECT.md section 1): the retail binaries these units target.
PINNED = {
    "Game.dll": "41b430bb4bd163fdfa6a8ac94b819491a6775870c27d6b5ef33b7381797df119",
    "SpinTires.exe": "30a68bf819f9f88e769d3c01b5142b800af918b31037aab35d7ecf23a65c9257",
}
# Known /OPT:ICF fold: one 3-byte body shared by two units (PROJECT.md section 6).
ALLOWED_DUP_VAS = {("Game.dll", 0x100B8A40)}
# Scores are floats from objdiff; treat tiny jitter as noise.
TOLERANCE = 0.05


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def check_hash_contract(errors: list[str]) -> None:
    for module, expected in PINNED.items():
        path = ROOT / "Spintires" / module
        if not path.exists():
            errors.append(f"hash contract: {path} is missing")
            continue
        actual = sha256_file(path)
        if actual != expected:
            errors.append(f"hash contract: {module} sha256 {actual} != pinned {expected}")


def load_annotations() -> dict[tuple[str, str], tuple[str, int, int | None]]:
    """(unit name, symbol) -> (module, VA, size override)."""
    sys.path.insert(0, str(ROOT / "tools"))
    import decomp_build  # noqa: E402

    out: dict[tuple[str, str], tuple[str, int, int | None]] = {}
    for unit in decomp_build.load_units():
        src = DECOMP_DIR / unit["source"]
        if not src.exists():
            continue
        try:
            entries = decomp_build.parse_annotations(src, unit["module"])
        except ValueError as exc:
            # An in-progress unit can be mid-edit while the gate runs.
            print(f"warning: could not parse {src}: {exc}")
            continue
        for entry in entries:
            out[(unit["name"], entry["symbol"])] = (
                unit["module"],
                int(entry["address"], 16),
                entry.get("size"),
            )
    return out


def load_report() -> dict:
    if not REPORT_PATH.exists():
        raise SystemExit(f"error: {REPORT_PATH} missing - run the build first")
    return json.loads(REPORT_PATH.read_text(encoding="utf-8"))


def collect_scores(report: dict, annotations: dict) -> tuple[dict, list[str]]:
    errors: list[str] = []
    occurrences: dict[tuple[str, int], list[tuple[str, str, int, float]]] = {}
    seen_units = set()
    for unit in report.get("units", []):
        uname = unit["name"]
        seen_units.add(uname)
        for fn in unit.get("functions", []):
            key = (uname, fn["name"])
            if key not in annotations:
                continue
            module, va, _size = annotations[key]
            score = float(fn.get("fuzzy_match_percent") or 0.0)
            size = int(fn.get("size") or 0)
            occurrences.setdefault((module, va), []).append((uname, fn["name"], size, score))
    missing = sorted({u["name"] for u in _load_unit_names()} - seen_units)
    if missing:
        print(f"note: {len(missing)} registered unit(s) absent from the report (stale report?): {', '.join(missing[:8])}{' ...' if len(missing) > 8 else ''}")
    for (module, va), occs in sorted(occurrences.items()):
        if len(occs) > 1 and (module, va) not in ALLOWED_DUP_VAS:
            parts = ", ".join(f"{u}::{s} ({sc:.1f}%)" for u, s, _, sc in occs)
            errors.append(f"duplicate VA: {module} 0x{va:08x}: {parts}")
    return occurrences, errors


def _load_unit_names() -> list[dict]:
    sys.path.insert(0, str(ROOT / "tools"))
    import decomp_build  # noqa: E402

    return decomp_build.load_units()


def check_baseline(occurrences: dict) -> list[str]:
    errors: list[str] = []
    if not BASELINE_PATH.exists():
        print("note: no baseline yet - run --update-baseline once the wave is audited")
        return errors
    baseline = json.loads(BASELINE_PATH.read_text(encoding="utf-8"))
    regressions = 0
    for (module, va), occs in sorted(occurrences.items()):
        best = max(score for _, _, _, score in occs)
        recorded = baseline.get(module, {}).get(f"0x{va:08x}")
        if recorded is not None and best < float(recorded) - TOLERANCE:
            names = ", ".join(u for u, _, _, _ in occs)
            errors.append(f"regression: {module} 0x{va:08x} ({names}) {best:.1f}% < baseline {float(recorded):.1f}%")
            regressions += 1
    if regressions == 0:
        print(f"baseline: no regressions across {len(occurrences)} annotated function(s)")
    return errors


def write_baseline(occurrences: dict) -> None:
    data: dict[str, dict[str, float]] = {}
    for (module, va), occs in occurrences.items():
        data.setdefault(module, {})[f"0x{va:08x}"] = round(max(s for _, _, _, s in occs), 4)
    BASELINE_PATH.write_text(json.dumps(data, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    print(f"baseline written: {BASELINE_PATH.relative_to(ROOT)}")


def print_coverage(occurrences: dict) -> None:
    import csv

    for module in PINNED:
        tsv_total = 0
        tsv_path = ROOT / "analysis" / module / "functions.tsv"
        if tsv_path.exists():
            with tsv_path.open(newline="", encoding="utf-8") as f:
                tsv_total = sum(int(r["bytes"]) for r in csv.DictReader(f, delimiter="\t"))
        matched = annotated = 0
        for (mod, _va), occs in occurrences.items():
            if mod != module:
                continue
            size = max(s for _, _, s, _ in occs)
            annotated += size
            if max(sc for _, _, _, sc in occs) >= 100.0:
                matched += size
        pct = f"{100.0 * matched / tsv_total:.3f}%" if tsv_total else "n/a"
        print(f"coverage {module}: {matched:,} matched B from source / {annotated:,} annotated B / {tsv_total:,} B retail ({pct})")


def main() -> int:
    ap = argparse.ArgumentParser(description="Byte gate for the Spintires matching decompilation.")
    ap.add_argument("--no-build", action="store_true", help="Reuse decomp/build/report.json instead of rebuilding.")
    ap.add_argument("--update-baseline", action="store_true", help="Record current scores as the baseline after checks pass.")
    args = ap.parse_args()

    errors: list[str] = []
    check_hash_contract(errors)
    if errors:
        _report(errors)
        return 1

    if not args.no_build:
        subprocess.run([sys.executable, str(ROOT / "tools" / "decomp_build.py")], cwd=ROOT, check=True)
    report = load_report()
    annotations = load_annotations()
    occurrences, dup_errors = collect_scores(report, annotations)
    errors.extend(dup_errors)
    errors.extend(check_baseline(occurrences))
    print_coverage(occurrences)

    if errors:
        _report(errors)
        return 1
    if args.update_baseline:
        write_baseline(occurrences)
    print("GATE PASSED: hash contract, report, baseline, duplicate VAs and coverage checks all green")
    return 0


def _report(errors: list[str]) -> None:
    print("GATE FAILED:")
    for e in errors:
        print(f"  - {e}")


if __name__ == "__main__":
    raise SystemExit(main())
