"""Rebuild reviewed matches on the shared GitHub branch without pushing worker history."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

import batch
import critic
import isolated_score
import shutil
import quality
from decomp_extract import load_functions_tsv
from handoff import FUNC_RE, unit_row
import fresh
import integration
import review
from agents import ROOT

BRANCH = "automated/verified-matches"
REF = "refs/heads/" + BRANCH
REPO = "linuxdoggo/spintires-decomp"
git = integration.git


def read(path):
    return json.loads(path.read_text())


def verified_units(folder):
    """Check each local commit against the exact gated files and independent verdict."""
    publication = read(folder / "integration.json")
    summary = read(folder / "summary.json")
    digest = hashlib.sha256((folder / "candidate.patch").read_bytes()).hexdigest()
    if summary["full_gate_passed"] is not True or summary["patch_sha256"] != digest:
        raise ValueError("Missing or changed gate evidence")
    approved = [(i, row) for i, row in enumerate(read(folder / "review.json"), 1)
                if row.get("assessment", {}).get("decision") == "accept"]
    parent = publication["base"]
    valid_revisions = {publication["base"], fresh.decomp_revision(publication["base"], root=ROOT)}
    units = []
    combined = {}
    for (index, row), commit in zip(approved, publication["commits"], strict=True):
        if not re.fullmatch("[a-f0-9]{40}", commit) or git("show", "-s", "--format=%P", commit) != parent:
            raise ValueError("Invalid local commit history")
        task = read(folder / str(index) / "task.json")
        unit = task["unit"]
        stem = f"match_{min(int(k,16) for k in task['targets']):08x}"
        prefix = {"SpinTires.exe":"exe", "Game.dll":"game"}[unit["module"]]
        source = f"decomp/src/{prefix}/{stem}.cpp"
        manifest = f"decomp/units.d/{stem}.json"
        record, = row["assessment"]["reviews"]
        if (unit["source"] != source[7:] or unit["name"] != f"{prefix}/{stem}"
                or task["revision"] not in valid_revisions or row["targets"] != task["targets"]
                or critic.decision(record["verdict"]) != "accept"
                or sorted(record["verdict"]["addresses"]) != sorted(task["targets"])
                or row["assessment"].get("conflicts")):
            raise ValueError("Unverified unit")
        changes = set(git("diff", "--name-status", parent, commit).splitlines())
        if changes != {"A\t"+source, "A\t"+manifest}:
            raise ValueError("Expected only two new matching files")
        files = {path:(folder / "integration" / path).read_text() for path in (source, manifest)}
        if (json.loads(files[manifest]) != {"units":[unit]}
                or files[source] != (folder / str(index) / "candidate.cpp").read_text()):
            raise ValueError("Unexpected unit or source")
        for path, text in files.items():
            blob = git("hash-object", "--stdin", data=text)
            if git("ls-tree", commit, "--", path) != f"100644 blob {blob}\t{path}":
                raise ValueError("Local commit differs from gated files")
        combined.update(files)
        units.append((commit, files, task))
        parent = commit
    if not units or hashlib.sha256(review.patch(combined).encode()).hexdigest() != digest:
        raise ValueError("Patch does not match approved additions")
    return units


def heads():
    return {ref:sha for sha, ref in (line.split() for line in
            git("ls-remote", "--heads", "origin", "refs/heads/main", REF).splitlines())}


def ancestor(a, b):
    return git("merge-base", a, b) == a


def base_commit(main, shared):
    if not shared or ancestor(shared, main):
        return main
    if ancestor(main, shared):
        return shared
    # Merge new upstream changes without modifying the checkout. Conflicts stop here.
    tree = git("merge-tree", "--write-tree", shared, main)
    return git("commit-tree", tree, "-p", shared, "-p", main, data="Sync main before verifying matches\n")


def append(parent, local, files, task):
    present = git("ls-tree", parent, "--", *files)
    if present:
        for path, text in files.items():
            if git("rev-parse", parent + ":" + path) != git("hash-object", "--stdin", data=text):
                raise ValueError("Different file already published at " + path)
        prior = git("log", "-1", "--format=%H", parent, "--", *files)
        return parent, prior
    with tempfile.TemporaryDirectory() as work:
        env = dict(os.environ, GIT_INDEX_FILE=str(Path(work) / "index"))
        git("read-tree", parent, env=env)
        for path, text in files.items():
            blob = git("hash-object", "-w", "--stdin", data=text)
            git("update-index", "--add", "--cacheinfo", "100644", blob, path, env=env)
        tree = git("write-tree", env=env)
    message = (f"Match {task['unit']['name']} with MSVC9\n\n"
               f"Targets: {', '.join(task['targets'])}\n"
               f"Worker-commit: {local}\n")
    commit = git("commit-tree", tree, "-p", parent, data=message)
    return commit, commit


EXISTING_SOURCE = re.compile(r"decomp/src/(?:exe|game)/[A-Za-z0-9_/-]+\.cpp")
ADDITION = re.compile(r"decomp/(?:src/(?:exe|game)/match_[0-9a-f]{8}\.cpp|units.d/match_[0-9a-f]{8}\.json)")


def blob(ref, path):
    # integration.git strips whitespace and is not suitable for source blobs.
    return subprocess.check_output(["git", "show", f"{ref}:{path}"], cwd=ROOT).decode("utf-8")


def annotation_blocks(text):
    blocks = {}
    symbol = None
    lines = []
    for line in text.splitlines(keepends=True):
        match = FUNC_RE.match(line)
        if match:
            blocks[symbol] = lines
            symbol = match[3]
            if symbol in blocks:
                raise ValueError(f"Duplicate annotation: {symbol}")
            lines = []
        lines.append(line)
    blocks[symbol] = lines
    return blocks


# Consume comments and quoted literals before counting braces. Only the body,
# never the declaration or surrounding text, can vary between revisions.
CPP_TOKENS = re.compile(r"""//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|[{}]""")


def body_span(block):
    start = block.find("{", block.index("\n") + 1)
    annotation_end = block.index("\n") + 1
    if start < 0:
        raise ValueError("Missing standalone body")
    signature = block[annotation_end:start]
    signature = re.sub(r"(?m)^\s*// RELOC:.*$", "", signature).replace('extern "C"', "extern C")
    if not re.fullmatch(r"[^;{}#/'\"]+\([^;{}#/'\"]*\)[^;{}#/'\"]*", signature):
        raise ValueError("Ambiguous function declaration")
    depth = 0
    for token in CPP_TOKENS.finditer(block, start):
        if token[0] == "{":
            depth += 1
        elif token[0] == "}":
            depth -= 1
            if not depth:
                return annotation_end, start, token.end()
    raise ValueError("Unbalanced function body")


def body_changes(original, candidate):
    """Prove that every changed block differs only in its annotated body."""
    before, after = annotation_blocks(original), annotation_blocks(candidate)
    if list(before) != list(after) or before[None] != after[None]:
        raise ValueError("Changed annotations or source outside a body")
    changes = {}
    for symbol in before:
        if before[symbol] == after[symbol]:
            continue
        old, new = "".join(before[symbol]), "".join(after[symbol])
        head, start, end = body_span(old)
        top, left, right = body_span(new)
        if old[:start] != new[:left] or old[end:] != new[right:]:
            raise ValueError(f"Changed signature or non-body source: {symbol}")
        old_def, new_def = old[head:end], new[top:right]
        if re.search(r"<%|%>|%:|\?\?", new[left:right]):
            raise ValueError(f"Ambiguous body: {symbol}")
        module, address, _, _ = FUNC_RE.match(before[symbol][0]).groups()
        list(batch.alternatives(json.dumps({address: [new[left:right]]}), {address: symbol}))
        issues = quality.check(new_def)
        if issues:
            raise ValueError(f"{symbol}: {issues[0]}")
        changes[symbol] = (module, address, old_def, new_def)
    return changes


def improvement(folder):
    from improve import make_patch

    result = read(folder / "results.json")
    source = "decomp/" + result["source"]
    if not EXISTING_SOURCE.fullmatch(source):
        raise ValueError("Expected an existing C++ translation unit")
    baseline = result.get("revision") or "HEAD"
    if baseline != "HEAD" and not re.fullmatch(r"[a-f0-9]{40}", baseline):
        raise ValueError("Invalid improvement revision")
    original = blob(baseline, source)
    candidate = (folder / "candidate.cpp").read_bytes().decode("utf-8")
    if (folder / "candidate.patch").read_bytes().decode("utf-8") != make_patch(result["source"], original, candidate):
        raise ValueError("Candidate patch does not match the tracked base and candidate")
    if not body_changes(original, candidate):
        raise ValueError("No changed function bodies to publish")
    return source, original, candidate


def append_improvement(parent, source, original, candidate):
    if git("ls-tree", parent, "--", source).split()[:2] != ["100644", "blob"]:
        raise ValueError(f"Expected a regular existing source on the shared base: {source}")
    current = blob(parent, source)
    if current == candidate:
        return parent, git("log", "-1", "--format=%H", parent, "--", source)
    if current != original:
        raise ValueError(f"Shared base differs for {source}; rerun on the shared version")
    with tempfile.TemporaryDirectory() as work:
        env = dict(os.environ, GIT_INDEX_FILE=str(Path(work) / "index"))
        git("read-tree", parent, env=env)
        oid = git("hash-object", "-w", "--stdin", data=candidate)
        git("update-index", "--cacheinfo", "100644", oid, source, env=env)
        tree = git("write-tree", env=env)
    commit = git("commit-tree", tree, "-p", parent, data=f"Improve exact matches in {source}\n")
    return commit, commit


def check_tree(main, tip):
    diff = git("diff", "--no-renames", "--name-status", main, tip)
    paths = []
    for line in diff.splitlines():
        status, _, path = line.partition("\t")
        if status == "M" and EXISTING_SOURCE.fullmatch(path):
            if any(git("ls-tree", ref, "--", path).split()[:2] != ["100644", "blob"] for ref in (main, tip)):
                raise ValueError("Unexpected source mode: " + path)
            if not body_changes(blob(main, path), blob(tip, path)):
                raise ValueError("No changed function body: " + path)
        elif status != "A" or not ADDITION.fullmatch(path):
            raise ValueError("Unexpected change on shared branch: " + line)
        paths.append(path)
    return paths


def read_units(stage):
    manifests = sorted((stage / "decomp/units.d").glob("*.json"))
    if (stage / "decomp/units.json").exists():
        manifests.insert(0, stage / "decomp/units.json")
    units = []
    for manifest in manifests:
        data = read(manifest)
        units.extend(data if isinstance(data, list) else data.get("units", [data]))
    return units


def scores(report, unit):
    functions = unit_row(report, unit)["functions"]
    result = {f["name"]: f.get("fuzzy_match_percent", 0) for f in functions}
    if (not result or len(result) != len(functions)
            or any(type(v) not in (int, float) or not 0 <= v <= 100 for v in result.values())):
        raise ValueError(f"Incomplete scores for {unit}")
    return result


def require_gains(before, after, targets):
    if before.keys() != after.keys() or not targets <= before.keys():
        raise ValueError("Unit symbol set changed")
    if any(after[s] < before[s] for s in before):
        raise ValueError("Unit regression against fresh shared-base scores")
    if any(after[s] <= before[s] for s in targets):
        raise ValueError("Every edited function must strictly improve on the shared base")


def build_baseline(stage, base, paths, units):
    with tempfile.TemporaryDirectory(prefix="baseline-", dir=stage) as work:
        root = Path(work)
        (root / "decomp").mkdir()
        for name in (".tools", "Spintires", "analysis", "decomp/include",
                     "decomp/units.json", "decomp/units.d"):
            if (stage / name).exists():
                (root / name).symlink_to(stage / name, target_is_directory=(stage / name).is_dir())
        # decomp_build.py resolves its own file path to find the project root.
        shutil.copytree(stage / "tools", root / "tools")
        before = {}
        for path in paths:
            dest = root / path
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_text(blob(base, path), encoding="utf-8")
        with (stage / "baseline.log").open("w") as log:
            for unit in units:
                subprocess.run(isolated_score.sandbox_prefix(stage) + ["--chdir", str(root),
                               "/usr/bin/python3", "-B", "tools/decomp_build.py", "--unit", unit],
                               stdout=log, stderr=subprocess.STDOUT, check=True, timeout=120)
                report = root / "decomp/build/single_unit" / unit.replace("/", "__") / "report.json"
                before[unit] = scores(read(report), unit)
        return before


def verify_improvements(stage, base, modified):
    report = read(stage / "decomp/build/report.json")
    units = read_units(stage)
    selected = {}
    for path in modified:
        unit, = [u for u in units if "decomp/" + u["source"] == path]
        if not re.fullmatch(r"(?:exe|game)/[A-Za-z0-9_/-]+", unit["name"]):
            raise ValueError("Unexpected unit name")
        selected[path] = unit
    before = build_baseline(stage, base, modified, [u["name"] for u in selected.values()])
    verified, sizes = {}, {}
    for path, changes in modified.items():
        unit = selected[path]
        old = before[unit["name"]]
        new = scores(report, unit["name"])
        require_gains(old, new, changes.keys())
        rows = []
        annotations = {a["symbol"]: a for a in fresh.decomp_build.parse_annotations(stage / path, unit["module"])}
        if annotations.keys() != old.keys():
            raise ValueError(f"Unit report does not cover all annotations: {path}")
        for symbol, (module, address, *_) in changes.items():
            entry = annotations[symbol]
            if module != unit["module"] or address != entry["address"]:
                raise ValueError(f"Unexpected annotation: {symbol}")
            size = entry.get("size")
            if size is None:
                if module not in sizes:
                    sizes[module] = load_functions_tsv(module)
                size = sizes[module][int(address, 16)][1]
            rows.append(dict(symbol=symbol, address=address, size=size, before=old[symbol], percent=new[symbol]))
        verified[path] = (unit, rows)
    return verified


def gate(tip, paths, modified=None):
    modified = modified or {}
    stage = Path(tempfile.mkdtemp(prefix="publish-", dir=ROOT / "decomp/build"))
    print(f"Building {tip} in {stage}", flush=True)
    # Materialize exact Git blobs, without checkout filters or untracked worker files.
    entries = git("ls-tree", "-r", tip, "--", "tools", "decomp").splitlines()
    for line in entries:
        meta, name = line.split("\t")
        mode, kind, oid = meta.split()
        if kind != "blob" or mode not in ("100644", "100755") or ".." in Path(name).parts:
            raise ValueError("Unexpected build input: " + name)
        dest = stage / name
        dest.parent.mkdir(exist_ok=True, parents=True)
        dest.write_bytes(subprocess.check_output(["git", "cat-file", "blob", oid], cwd=ROOT))
        if mode == "100755":
            dest.chmod(0o755)
    for name in (".tools", "analysis", "Spintires"):
        (stage / name).symlink_to(ROOT / name)
    files = {p:(stage / p).read_text() for p in paths}
    units = []
    for path in paths:
        if path.startswith("decomp/units.d/"):
            unit, = json.loads(files[path])["units"]
            if "decomp/" + unit["source"] not in files:
                raise ValueError("Unpaired matching unit")
            units.append((dict(unit=unit), files, dict(decision="accept")))
    if len(units)*2 != len(files) - len(modified):
        raise ValueError("Unpaired additions")
    critic.check_conflicts(units, root=stage)
    if any(item[2]["decision"] != "accept" for item in units):
        raise ValueError("Conflicting types or symbols in shared build")
    review.sandbox(stage, "--gate", 1200)
    review.verify_combined(stage, files)
    for path in paths:
        if (stage / path).read_text() != files[path]:
            raise ValueError("Build modified " + path)
    return stage


def enabled():
    result = subprocess.run(["git", "config", "--local", "--bool", "--get",
                             "spintires.publishVerified"], cwd=ROOT, text=True, stdout=subprocess.PIPE)
    return result.returncode == 0 and result.stdout.strip() == "true"


def check_origin():
    for option in ([], ["--push"]):
        url = git("remote", "get-url", *option, "--all", "origin").removesuffix(".git")
        if url not in ("https://github.com/" + REPO, "git@github.com:" + REPO):
            raise ValueError("Unexpected origin")


def publish(folders, *, push, improvements=()):
    check_origin()
    units = [(folder, *unit) for folder in folders for unit in verified_units(folder)]
    edits = [(folder, *improvement(folder)) for folder in improvements]
    before = heads()
    main, shared = before["refs/heads/main"], before.get(REF)
    git("fetch", "--no-tags", "origin", *before.keys())
    base = tip = base_commit(main, shared)
    mappings = {}
    pending = []
    for folder, local, files, task in units:
        tip, commit = append(tip, local, files, task)
        mappings.setdefault(folder, {})[local] = commit
    baseline = tip
    for folder, source, original, candidate in edits:
        tip, commit = append_improvement(tip, source, original, candidate)
        pending.append((folder, source, body_changes(original, candidate), commit))
    # Existing shared history is not part of this publication. In particular,
    # legacy hand-published changes must neither block nor widen today's diff.
    check_tree(base, tip)
    additions = [line[2:] for line in git("diff", "--no-renames", "--name-status", main, tip).splitlines()
                 if line.startswith("A\t") and ADDITION.fullmatch(line[2:])]
    modified = {source: body_changes(blob(baseline, source), blob(tip, source))
                for _, source, _, _ in pending
                if blob(baseline, source) != blob(tip, source)}
    paths = additions + [path for path in modified if path not in additions]
    if not paths and not pending:
        raise ValueError("No outstanding matches relative to main")
    if tip != shared:
        replaced = {path: changes for path, changes in modified.items() if path not in additions}
        stage = gate(tip, paths, replaced) if replaced else gate(tip, paths)
        verified = verify_improvements(stage, baseline, modified) if modified else {}
        for source, (_, rows) in verified.items():
            for row in rows:
                print(f"{source} {row['address']}: {row['before']:.2f}% -> {row['percent']:.2f}%", flush=True)
        if push:
            for folder, source, changes, _ in pending:
                if source not in verified:
                    continue
                unit, rows = verified[source]
                task = dict(unit=unit, targets={r["address"]: r["size"] for r in rows})
                evidence = "\n\n".join(f"Before:\n{old}\nAfter:\n{new}"
                                         for _, _, old, new in changes.values())
                review_dir = Path(tempfile.mkdtemp(prefix="publish-review-", dir=folder))
                (review_dir / "scores.json").write_text(json.dumps({"functions": rows}))
                result = critic.evaluate(review_dir, task, evidence, improvement=True)
                if result["decision"] != "accept":
                    raise ValueError(f"Independent review did not accept {source}; see {review_dir}")
    print(f"{len(paths)} verified files on {BRANCH} at {tip}", flush=True)
    if not push:
        return
    if heads() != before:
        raise ValueError("Remote changed during verification. Retry publication.")
    if tip != shared:
        git("push", "--no-follow-tags", "origin", tip + ":" + REF)
    after = heads()
    if after.get(REF) != tip:
        raise ValueError("Remote tip changed. Retry publication.")
    for folder, _, _, commit in pending:
        mappings.setdefault(folder, {})["improvement"] = commit
    for folder, commits in mappings.items():
        (folder / "github.json").write_text(json.dumps(dict(branch=BRANCH, tip=tip, commits=commits), indent=2))
    print("Verified remote branch at " + tip)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folders", type=Path, nargs="*")
    parser.add_argument("--improvement", type=Path, action="append", default=[], metavar="FOLDER")
    parser.add_argument("--push", action="store_true")
    args = parser.parse_args()
    if not (args.folders or args.improvement):
        parser.error("Provide a reviewed fresh folder or --improvement FOLDER")
    publish(args.folders, push=args.push, improvements=args.improvement)
