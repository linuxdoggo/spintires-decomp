"""Rebuild exact subsets and prepare new-file patches for human review."""
import argparse
from contextlib import closing
import difflib
import hashlib
from itertools import combinations
import json
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

import batch
import coordinator
import diagnose
import fresh
from handoff import unit_row
import isolated_score
from agents import ROOT


def exact(row):
    return row["percent"] == 100 and row["raw_exact"] is True and row["relocations"] == 0


def prune(text):
    """Drop unreferenced simple structs with their own layout checks, leaf first."""
    layout = re.compile(
        r"(?m)^(?://(?!\s*FUNCTION:)[^\n]*\n)*struct (\w+)\s*\{[^{}#]*\};[ \t]*\n")
    while True:
        for match in layout.finditer(text):
            rest = text[:match.start()] + text[match.end():]
            # Some proposals collect all layout assertions after the last struct.
            assertions = (r"(?m)^DECOMP_(?:OFFSET|SIZE)_ASSERT\(\s*" + match[1]
                          + r"\s*,[^()\n]+\);[ \t]*\n")
            rest = re.sub(assertions, "", rest)
            if not re.search(r"\b" + match[1] + r"\b", rest):
                text = rest
                break
        else:
            return re.sub(r"\n{3,}", "\n\n", text)


def subset(text, rows):
    """Remove nonmatching definitions. Leave declarations for the human reviewer."""
    missing = {r["symbol"] for r in rows if not exact(r)}
    spans = batch.bodies(text, missing)
    cuts = []
    offset = 0
    for line in text.splitlines(keepends=True):
        match = batch.FUNC_RE.match(line)
        if match and match[3] in missing:
            _, end, definition = spans[match[3]]
            if not text.startswith(definition, offset + len(line)):
                raise ValueError("Ambiguous definition boundary")
            cuts.append((offset, end))
        offset += len(line)
    if len(cuts) != len(missing):
        raise ValueError("Ambiguous annotations")
    for start, end in reversed(cuts):
        text = text[:start] + text[end:]
    return prune(text).rstrip() + "\n"


def sandbox(folder, mode, timeout):
    log = folder / "verification.log"
    with log.open("w") as stream:
        result = subprocess.run(isolated_score.command(folder) + [mode], timeout=timeout,
                                stdout=stream, stderr=subprocess.STDOUT)
    if result.returncode:
        raise ValueError(f"{mode} failed, see {log}")


def screen(source, rows):
    """Prefer the most exact bytes that pass quality checks as a unit."""
    import quality
    matched = [r for r in rows if exact(r)]
    if not 1 <= len(matched) <= 5:
        raise ValueError("Expected 1–5 exact candidates")
    choices = [group for n in range(1, len(matched)+1) for group in combinations(matched, n)]
    choices.sort(key=lambda group: sum(r["size"] for r in group), reverse=True)
    first = None
    for group in choices:
        selected = {r["symbol"] for r in group}
        marked = [r if r["symbol"] in selected else dict(r, raw_exact=False) for r in rows]
        try:
            text = subset(source, marked)
            issues = quality.check(text)
        except ValueError as exc:
            issues = [str(exc)]
        if not issues:
            return text, {int(r["address"], 16): r["size"] for r in group}, first
        if first is None:
            first = issues
    raise ValueError(" | ".join(first))


def candidate(folder, out, *, revalidate=False):
    report = coordinator.read_report(folder)
    task = report["manifest"]
    module = task["unit"]["module"]
    if module not in ("SpinTires.exe", "Game.dll"):
        raise ValueError("Unknown module")
    rows = report["scores"]["functions"]
    full = {int(k, 16): n for k, n in task["targets"].items()}
    keep = {int(r["address"], 16): r["size"] for r in rows if exact(r)}
    if not keep:
        raise ValueError("No exact relocation-free functions")
    if len(rows) != len(full) or {int(r["address"],16):r["size"] for r in rows} != full:
        raise ValueError("Scores disagree with manifest")
    prepared, unit, sizes, _ = fresh.prepare(module, list(keep), task["unit"]["no_sse2"])
    current = json.loads((prepared / "task.json").read_text())
    if (not revalidate and current["revision"] != task["revision"]
            and not fresh.same_decomp_revision(task["revision"])):
        raise ValueError("Revision changed. Use --revalidate to rebuild against current HEAD")
    prefix = "exe" if module == "SpinTires.exe" else "game"
    allowed_units = {
        (f"{prefix}/match_{min(full):08x}", f"src/{prefix}/match_{min(full):08x}.cpp"),
        (f"{prefix}/trial", f"src/{prefix}/trial.cpp"),
    }
    expected_unit = dict(unit, name=task["unit"].get("name"), source=task["unit"].get("source"))
    if (sizes != keep or task["unit"] != expected_unit
            or (task["unit"]["name"], task["unit"]["source"]) not in allowed_units
            or task["retail_sha256"] != current["retail_sha256"]):
        raise ValueError("Stale flags, source, boundaries or binary")
    scored = folder / "best" if (folder / "best").exists() else folder
    source = scored / "decomp" / task["unit"]["source"]
    fresh.validate(source, module, full)
    text, keep, issues = screen(source.read_text(), rows)
    current["targets"] = {k: v for k, v in current["targets"].items() if int(k, 16) in keep}
    prefix = unit["name"].split("/")[0]
    stem = f"match_{min(keep):08x}"
    unit.update(name=f"{prefix}/{stem}", source=f"src/{prefix}/{stem}.cpp")
    if any(u["name"] == unit["name"] for u in fresh.decomp_build.load_units()):
        raise ValueError("Unit name already exists")
    current["unit"] = unit
    out.mkdir()
    (out / "task.json").write_text(json.dumps(current, indent=2))
    (out / "candidate.cpp").write_text(text)
    sandbox(out, "--verify", 120)
    verified = json.loads((out / "scores.json").read_text())["functions"]
    if (len(verified) != len(keep) or not all(map(exact, verified))
            or {int(r["address"],16): r["size"] for r in verified} != keep):
        raise ValueError("Subset lost exactness on rebuild")
    return current, issues, {"decomp/" + unit["source"]: text,
                     f"decomp/units.d/{stem}.json": json.dumps({"units":[unit]}, indent=2) + "\n"}


def patch(files):
    parts = []
    for path, text in sorted(files.items()):
        if (ROOT / path).exists():
            raise ValueError(f"Destination exists: {path}")
        parts.append(f"diff --git a/{path} b/{path}\nnew file mode 100644\n")
        parts.extend(difflib.unified_diff([], text.splitlines(keepends=True), "/dev/null", "b/"+path))
    data = "".join(parts)
    subprocess.run(["git", "apply", "--check", "-"], cwd=ROOT, input=data, text=True, check=True)
    return data


def gate(stage, files):
    stage.mkdir()
    for path in ["tools", "decomp/src", "decomp/units.d"]:
        shutil.copytree(ROOT / path, stage / path, ignore=shutil.ignore_patterns("__pycache__"))
    for path in ["decomp/units.json", "decomp/gate_baseline.json"]:
        shutil.copyfile(ROOT / path, stage / path)
    for path in [".tools", "analysis", "Spintires", "decomp/include"]:
        (stage / path).symlink_to(ROOT / path)
    for path, text in files.items():
        dest = stage / path
        dest.parent.mkdir(parents=True, exist_ok=True)
        with dest.open("x") as stream:
            stream.write(text)
    sandbox(stage, "--gate", 1200)
    # The regression baseline has no entry for new functions. Independently
    # require the combined build to emit and verify every reviewed symbol.
    verify_combined(stage, files)


def verify_combined(stage, files):
    report = json.loads((stage / "decomp/build/report.json").read_text())
    for name, content in files.items():
        if not name.startswith("decomp/units.d/"):
            continue
        unit = json.loads(content)["units"][0]
        row = unit_row(report, unit["name"])
        entries = fresh.decomp_build.parse_annotations(stage / "decomp" / unit["source"], unit["module"])
        annotations = {e["symbol"]: e for e in entries}
        scores = {f["name"]: f.get("fuzzy_match_percent", 0) for f in row["functions"]}
        checks = diagnose.raw_checks(stage, unit, annotations)
        if (not scores or len(scores) != len(row["functions"]) or scores.keys() != annotations.keys()
                or not all(exact(dict(percent=score, **checks[s])) for s, score in scores.items())):
            raise ValueError(f"Combined build lost exactness in {unit['name']}")


def write_index(out, summaries):
    lines = ["# Candidate review", "",
             "Check inferred types, ownership, calling conventions and side effects before approval.",
             "A byte match does not establish semantic accuracy. Read candidate.patch alongside the source.",
             "The full-build result and patch digest are recorded in summary.json when a patch is produced.", ""]
    if any("assessment" in row for row in summaries):
        lines += ["[Independent reviews and holds](AI-REVIEW.md)", ""]
    for i, item in enumerate(summaries, 1):
        lines += [f"## Batch {i}", "", f"Local evidence in `{item['input']}`", ""]
        if "blocked" in item:
            lines += [item["blocked"], ""]
        else:
            lines += [f"[Rebuilt source]({i}/candidate.cpp) · [Verification log]({i}/verification.log)", ""]
        for issue in item.get("excluded_by_quality", []):
            lines.append("- " + issue)
        try:
            report = coordinator.read_report(Path(item["input"]))
        except (OSError, ValueError):
            continue
        lines += ["", "| Address | Bytes | Objdiff | Disposition |", "| --- | ---: | ---: | --- |"]
        for row in report["scores"]["functions"]:
            va = f"0x{int(row['address'], 16):08x}"
            if va in item.get("targets", {}):
                decision = item.get("assessment", {}).get("decision", "For review")
            elif exact(row):
                decision = "Held for inspection"
            else:
                hint = report["triage"].get(row["symbol"], {})
                decision = hint.get("hint", "Inspect difference")
                for side in ("target", "base"):
                    if hint.get(side):
                        decision += f" {side} `{hint[side][0]}`"
            decision = decision.replace("|", "&#124;").replace("\n", " ")
            lines.append(f"| `{va}` | {row['size']} | {row['percent']:.2f}% | {decision} |")
        lines.append("")
    (out / "REPORT.md").write_text("\n".join(lines))


def review(folders, *, revalidate=False, full_gate=False, rescore=False,
           ai_review=False, second=None, auto_commit=False, repair_rejected=False, queue_target=None):
    if second and not (ai_review or auto_commit):
        raise ValueError("A second model requires AI review")
    if ai_review or auto_commit:
        import critic
    if auto_commit:
        import integration
        integration.preflight()
        full_gate = True
    out = Path(tempfile.mkdtemp(prefix="review-", dir=ROOT / "decomp/build"))
    print(f"Review directory {out}", flush=True)
    files, seen, summaries = {}, [], []
    assessed = []
    for i, folder in enumerate(folders, 1):
        folder = folder.resolve()
        item = {"input": str(folder)}
        try:
            if rescore:
                item["original"] = str(folder)
                trial = out / f"rescore-{i}"
                trial.mkdir()
                for name in ("task.json", "reply.txt"):
                    shutil.copyfile(folder / name, trial / name)
                folder = isolated_score.score(trial)
                item["input"] = str(folder)
            task, issues, additions = candidate(folder, out / str(i), revalidate=revalidate)
            module = task["unit"]["module"]
            ranges = [(module, int(k,16), int(k,16)+size) for k,size in task["targets"].items()]
            if files.keys() & additions.keys() or any(
                    m == n and a < d and c < b for m,a,b in ranges for n,c,d in seen):
                raise ValueError("Overlaps another candidate")
            seen.extend(ranges)
            files.update(additions)
            if issues:
                item["excluded_by_quality"] = issues
            item.update(targets=task["targets"], revision=task["revision"])
        except (OSError, ValueError, KeyError, subprocess.TimeoutExpired) as exc:
            item["blocked"] = str(exc)
        if "targets" in item and (ai_review or auto_commit):
            source = additions["decomp/" + task["unit"]["source"]]
            result = critic.evaluate(out / str(i), task, source, second=second)
            item["assessment"] = result
            assessed.append((task, additions, result))
        summaries.append(item)
        print(f"Batch {i}: {item.get('blocked') or item.get('assessment', {}).get('decision', 'verified')}",
              flush=True)
    if assessed:
        critic.check_conflicts(assessed)
    if repair_rejected and assessed:
        import feedback
        reviewed = [(i, s) for i, s in enumerate(summaries, 1) if "assessment" in s]
        for (index, item), (original, _, result) in zip(reviewed, list(assessed), strict=True):
            if result["decision"] == "accept":
                continue

            def assess(folder, expected):
                destination = out / str(len(summaries) + 1)
                try:
                    new, _, changes = candidate(folder, destination)
                    if set(new["targets"]) != expected or new["revision"] != original["revision"]:
                        raise ValueError("Changed targets or revision during rework")
                except (ValueError, subprocess.TimeoutExpired) as exc:
                    summaries.append(dict(input=str(folder), blocked=str(exc), rework_of=index))
                    raise
                verdict = critic.evaluate(destination, new, (destination / "candidate.cpp").read_text(),
                                          second=second)
                summaries.append(dict(input=str(folder), targets=new["targets"], revision=new["revision"],
                                      assessment=verdict, rework_of=index))
                assessed.append((new, changes, verdict))
                return verdict

            feedback.recover(out / str(index), original, result,
                             item.setdefault("rework", []), assess)
        critic.check_conflicts([u for u in assessed if u[2]["decision"] == "accept"])
    accepted = [unit for unit in assessed if unit[2]["decision"] == "accept"]
    if assessed:
        files = {path: text for _, additions, _ in accepted for path, text in additions.items()}
    sizes = [size for item in summaries
             if item.get("assessment", {}).get("decision", "accept") == "accept"
             for size in item.get("targets", {}).values()]
    (out / "review.json").write_text(json.dumps(summaries, indent=2))
    write_index(out, summaries)
    summary = dict(patch_sha256=None, full_gate_passed=None, functions=len(sizes),
                   exact_bytes=sum(sizes), units=len(files)//2,
                   blocked_batches=sum("blocked" in s for s in summaries))
    status = out / "summary.json"
    if ai_review or auto_commit:
        summary["ai_review"] = critic.summarize(out, summaries)

    def sync():
        if queue_target and (ai_review or auto_commit):
            import report_outcomes
            report_outcomes.publish(out, *queue_target)

    if files:
        data = patch(files)
        if full_gate:
            try:
                gate(out / "integration", files)
            except (OSError, ValueError, subprocess.SubprocessError):
                summary["full_gate_passed"] = False
                status.write_text(json.dumps(summary, indent=2))
                sync()
                raise
            summary["full_gate_passed"] = True
        digest = hashlib.sha256(data.encode()).hexdigest()
        summary["patch_sha256"] = digest
        (out / "candidate.patch").write_text(data)
        print(f"Candidate patch {out}/candidate.patch (sha256 {digest})")
    else:
        print("No candidates passed review checks.")
    status.write_text(json.dumps(summary, indent=2))
    if auto_commit and accepted:
        integration.publish(out, accepted)
    sync()
    return out


def integrate(folder, approved):
    """Regenerate from local evidence and gate before applying the exact reviewed bytes."""
    original = (folder / "candidate.patch").read_bytes()
    if hashlib.sha256(original).hexdigest() != approved:
        raise ValueError("Approval digest does not match candidate.patch")
    records = json.loads((folder / "review.json").read_text())
    inputs = [Path(row["input"]) for row in records if row.get("targets")
              and row.get("assessment", {}).get("decision", "accept") == "accept"]
    if not inputs:
        raise ValueError("No candidates to integrate")
    rebuilt = review(inputs, revalidate=True, full_gate=True)
    data = (rebuilt / "candidate.patch").read_bytes()
    if data != original:
        raise ValueError("Candidate changed during verification. Review the new patch.")
    subprocess.run(["git", "apply", "--check", "-"], cwd=ROOT, input=data, check=True)
    subprocess.run(["git", "apply", "-"], cwd=ROOT, input=data, check=True)
    print("Applied approved new files to the working tree. Nothing staged or committed.")


def review_options(parser):
    parser.add_argument("--repair-rejected", action="store_true",
                        help="try up to two feedback repairs and independently review exact changes")
    parser.add_argument("--ai-review", action="store_true", help="spend quota on independent High reviews")
    parser.add_argument("--second-model", help="optional Albedo model for ambiguous verdicts")
    parser.add_argument("--auto-commit", action="store_true",
                        help="review, gate and commit accepted units to a new local branch")


def validate_options(parser, args):
    if args.repair_rejected and not (args.ai_review or args.auto_commit):
        parser.error("--repair-rejected requires AI review")
    if args.auto_commit:
        import integration
        integration.preflight()
    if args.second_model:
        import worker
        if not (args.ai_review or args.auto_commit):
            parser.error("--second-model requires --ai-review or --auto-commit")
        models = subprocess.check_output(["albedo", "models"], text=True).splitlines()
        if args.second_model == worker.MODEL or args.second_model not in models:
            parser.error("Choose a different configured Albedo model for second opinions")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folders", type=Path, nargs="*")
    parser.add_argument("--db", type=Path, action="append", help="review latest local scores, repeatable")
    parser.add_argument("--rescore", action="store_true", help="replay saved replies with current local rules")
    parser.add_argument("--revalidate", action="store_true")
    parser.add_argument("--gate", action="store_true", help="run one full byte gate in a disposable copy")
    parser.add_argument("--approve", metavar="SHA256",
                        help="recheck and apply one human-reviewed directory by patch digest")
    review_options(parser)
    args = parser.parse_args()
    validate_options(parser, args)
    if args.approve is not None:
        if (len(args.folders) != 1 or args.db or args.revalidate or args.gate or args.rescore
                or args.ai_review or args.auto_commit or args.second_model):
            parser.error("--approve takes exactly one review directory and always reruns the gate")
        isolated_score.preflight()
        return integrate(args.folders[0], args.approve)
    for database in args.db or []:
        with closing(coordinator.readonly(database)) as db:
            rows = db.execute("""SELECT result FROM attempts JOIN tasks ON tasks.id=task
                WHERE state='review' AND attempts.id=(SELECT max(id) FROM attempts WHERE task=tasks.id)
                ORDER BY attempts.id""")
            args.folders.extend(Path(r["folder"]) for row in rows
                                if (r := json.loads(row[0])).get("folder"))
    if not args.folders:
        parser.error("Provide score directories or a local queue with completed results")
    import signal
    import worker
    signal.signal(signal.SIGTERM, worker.interrupted)
    isolated_score.preflight()
    review(args.folders, revalidate=args.revalidate, full_gate=args.gate, rescore=args.rescore,
           ai_review=args.ai_review, second=args.second_model, auto_commit=args.auto_commit,
           repair_rejected=args.repair_rejected)


if __name__ == "__main__":
    main()
