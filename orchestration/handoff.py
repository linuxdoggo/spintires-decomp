"""Rebuild one unit and print a compact, model-independent prompt for its misses."""
import argparse
import json
from pathlib import Path
import subprocess
import sys

from agents import ROOT
from decomp_build import FUNC_RE, parse_annotations
from triage import excerpt


def unit_row(report, unit):
    rows = [r for r in report["units"] if r["name"] == unit]
    if len(rows) != 1:
        raise ValueError(f"Expected one report for {unit}")
    return rows[0]


def build_unit(root, unit):
    build = [sys.executable, "tools/decomp_build.py", "--unit", unit]
    subprocess.run(build, cwd=root, check=True, stdout=sys.stderr)
    report = root / "decomp/build/single_unit" / unit.replace("/", "__") / "report.json"
    data = json.loads(report.read_text())
    row = unit_row(data, unit)
    source = row["metadata"]["source_path"]
    path = root / "decomp" / source
    module = next(m[1] for line in path.read_text().splitlines() if (m := FUNC_RE.match(line)))
    entries = parse_annotations(path, module)
    annotations = {e["symbol"]: e for e in entries}
    functions = row["functions"]
    scores = {f["name"]: f.get("fuzzy_match_percent", 0) for f in functions}
    if (not scores or annotations.keys() != scores.keys()
            or len(scores) != len(functions) or len(annotations) != len(entries)):
        raise ValueError("Check annotation names against the unit report before escalation")
    return path, module, annotations, scores


def prepare(root, unit, baseline=None):
    path, module, annotations, scores = baseline or build_unit(root, unit)
    source = path.relative_to(root / "decomp")
    pending = [name for name, score in scores.items() if score < 100]
    if not pending:
        return ""
    build = [sys.executable, "tools/decomp_build.py", "--unit", unit]
    parts = [f"""Follow AGENTS.md. Resume only the listed misses in decomp/{source}.
Edit only their function bodies. Keep signatures, semantics, annotations, flags and
all other code intact. No tricks, volatile, asm, fake barriers or unrelated edits.
Use python3 tools/decomp_build.py --unit {unit} for verification.
Up to three source iterations for the batch. Keep only strict improvements
without any regressions. Stop on exact, or if blocked record the evidence in
your reply. No full builds, network, other checkouts, agents, commits or pushes.
Read the named source directly. Below are objdiff excerpts, !! marks differences.
Report scores briefly."""]
    if len(pending) > 8:
        raise ValueError("Use a smaller unit for escalation (at most eight misses)")
    for symbol in pending:
        va = annotations[symbol]["address"]
        diff = subprocess.check_output(build + ["--diff-text", unit, symbol], cwd=root, text=True)
        parts.append(f"{module} {va} {symbol}\n{excerpt(diff)}")
    text = "\n\n".join(parts)
    if len(text) > 16000:
        raise ValueError("Handoff exceeds 16000 characters. Split the unit.")
    return text


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cwd", type=Path, default=ROOT)
    parser.add_argument("unit")
    args = parser.parse_args()
    prompt = prepare(args.cwd.resolve(), args.unit)
    if prompt:
        print(prompt)
    else:
        sys.exit("No misses. Skip escalation.")
