"""Publish a gated set of AI-accepted units to a new local branch only."""
import hashlib
import json
import os
from pathlib import Path
import subprocess
import tempfile

import critic
import fresh
import review
from agents import ROOT


def git(*args, data=None, env=None):
    result = subprocess.run(["git", *args], input=data, text=True, cwd=ROOT, env=env,
                            check=True, stdout=subprocess.PIPE)
    return result.stdout.strip()


def preflight():
    if git("status", "--porcelain", "--untracked-files=all"):
        raise ValueError("Automatic integration requires a clean checkout")
    git("var", "GIT_AUTHOR_IDENT")
    git("var", "GIT_COMMITTER_IDENT")
    return git("rev-parse", "HEAD")


def publish(out, accepted):
    if not accepted:
        raise ValueError("No accepted units")
    base = preflight()
    valid_revisions = {base, fresh.decomp_revision(base, root=ROOT)}
    files = {}
    for task, additions, result in accepted:
        if task["revision"] not in valid_revisions or files.keys() & additions.keys():
            raise ValueError("Stale base or duplicate file")
        record = result["reviews"][0]
        if (result["decision"] != "accept" or len(result["reviews"]) != 1
                or critic.decision(record["verdict"]) != "accept"
                or sorted(record["verdict"]["addresses"]) != sorted(task["targets"])):
            raise ValueError("Missing unanimous coverage")
        files.update(additions)
    summary = json.loads((out / "summary.json").read_text())
    digest = hashlib.sha256(review.patch(files).encode()).hexdigest()
    if summary["full_gate_passed"] is not True or digest != summary["patch_sha256"]:
        raise ValueError("Accepted files differ from the gated patch")
    for path, text in files.items():
        if (out / "integration" / path).read_bytes() != text.encode():
            raise ValueError("Gated source changed")

    branch = "automated/matching/" + out.name
    parent = base
    commits = []
    with tempfile.TemporaryDirectory() as work:
        env = dict(os.environ, GIT_INDEX_FILE=str(Path(work) / "index"))
        git("read-tree", base, env=env)
        for task, additions, result in accepted:
            record = result["reviews"][0]
            git("apply", "--cached", "-", data=review.patch(additions), env=env)
            tree = git("write-tree", env=env)
            for path, text in additions.items():
                if git("rev-parse", f"{tree}:{path}") != git("hash-object", "--stdin", data=text):
                    raise ValueError("Git transformed verified source")
            usage = record.get("usage") or {}
            tokens = "unknown"
            if usage.get("groups") and not usage.get("unmetered_requests"):
                tokens = sum(group["total_tokens"] for group in usage["groups"])
            message = (f"Match {task['unit']['name']} with MSVC9\n\n"
                       f"Targets: {', '.join(task['targets'])}\n"
                       f"Retail-SHA256: {task['retail_sha256']}\n"
                       f"Reviewer: {record['model']} {record['effort']}\n"
                       f"Reviewer-Tokens: {tokens}\n"
                       f"Review-SHA256: {record['evidence_sha256']}\n"
                       "Verification: combined byte gate, objdiff and raw sections passed\n")
            parent = git("commit-tree", tree, "-p", parent, data=message, env=env)
            commits.append(parent)
    if preflight() != base:
        raise ValueError("Checkout changed before publication")
    # Empty expected value means create only. No checkout, reset or push.
    git("update-ref", "refs/heads/" + branch, parent, "")
    (out / "integration.json").write_text(json.dumps(
        dict(branch=branch, base=base, commits=commits), indent=2))
    print(f"Published {len(commits)} verified units to local branch {branch}")
    return branch
