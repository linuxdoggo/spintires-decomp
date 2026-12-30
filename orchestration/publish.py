"""Rebuild reviewed additions on the shared GitHub branch without pushing worker history."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

import critic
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


def check_tree(main, tip):
    diff = git("diff", "--name-status", main, tip)
    for line in diff.splitlines():
        if not re.fullmatch(r"A\tdecomp/(?:src/(?:exe|game)/match_[0-9a-f]{8}\.cpp|units.d/match_[0-9a-f]{8}\.json)", line):
            raise ValueError("Unexpected change on shared branch: " + line)
    return [line.split("\t")[1] for line in diff.splitlines()]


def gate(tip, paths):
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
    if len(units)*2 != len(files):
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


def publish(folders, *, push):
    check_origin()
    units = [(folder, *unit) for folder in folders for unit in verified_units(folder)]
    before = heads()
    main, shared = before["refs/heads/main"], before.get(REF)
    git("fetch", "--no-tags", "origin", *before.keys())
    tip = base_commit(main, shared)
    mappings = {}
    for folder, local, files, task in units:
        tip, commit = append(tip, local, files, task)
        mappings.setdefault(folder, {})[local] = commit
    paths = check_tree(main, tip)
    if not paths:
        raise ValueError("No outstanding matches relative to main")
    if tip != shared:
        gate(tip, paths)
    print(f"{len(paths)//2} units on {BRANCH} at {tip}", flush=True)
    if not push:
        return
    if heads() != before:
        raise ValueError("Remote changed during verification. Retry publication.")
    if tip != shared:
        git("push", "--no-follow-tags", "origin", tip + ":" + REF)
    after = heads()
    if after.get(REF) != tip:
        raise ValueError("Remote tip changed. Retry publication.")
    for folder, commits in mappings.items():
        (folder / "github.json").write_text(json.dumps(dict(branch=BRANCH, tip=tip, commits=commits), indent=2))
    print("Verified remote branch at " + tip)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folders", type=Path, nargs="+")
    parser.add_argument("--push", action="store_true")
    args = parser.parse_args()
    publish(args.folders, push=args.push)
