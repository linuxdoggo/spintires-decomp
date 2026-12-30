"""Publish local review records or retry a saved shipment without running inference."""
import argparse
from contextlib import closing
import hashlib
import json
from pathlib import Path
import re
import subprocess

import coordinator
import fresh
import outcomes
from remote import Remote


def read(path):
    return json.loads(path.read_text())


def disposition(assessment, va):
    if assessment["decision"] == "accept":
        return "accepted", "approved"
    if assessment.get("conflicts"):
        return "held", "collision"
    if assessment["decision"] != "reject":
        return "held", "human"
    found = set()
    for issue in assessment["reviews"][0]["verdict"]["issues"]:
        match = re.match(r"(unit|0x[0-9a-f]{8}) (\w+):", issue)
        if match and match[1] in (va, "unit"):
            found.add(match[2])
    for category in ("layout", "abi", "safety", "cleanup", "naming"):
        if category in found:
            return "rejected", category
    return ("rejected", "other") if found else ("held", "human")


def packets(folder, attempts=None):
    items = read(folder / "review.json")
    summary = read(folder / "summary.json")
    if "ai_review" not in summary:
        raise ValueError("An independent review is required")
    if summary["patch_sha256"]:
        if hashlib.sha256((folder / "candidate.patch").read_bytes()).hexdigest() != summary["patch_sha256"]:
            raise ValueError("Patch digest mismatch")
    publication = folder / "integration.json"
    published = read(publication) if publication.exists() else None
    commits = iter(published["commits"] if published else [])
    originals = [i for i in items if "rework_of" not in i]
    if attempts is None:
        attempts = [read(Path(i["input"]) / "attempt.json") for i in originals]
    if len(set(attempts)) != len(originals) or len(attempts) != len(originals):
        raise ValueError("Provide one distinct attempt per original batch in order")
    reports = {}
    for index, (item, attempt) in enumerate(zip(originals, attempts), 1):
        evidence = coordinator.read_report(item["input"])
        functions = {}
        for row in evidence["scores"]["functions"]:
            decision, reason = ("held", "screen") if outcomes.exact(row) else ("miss", "miss")
            functions[f"0x{int(row['address'],16):08x}"] = dict(
                decision=decision, reason=reason, gate="not_run", branch=None, commit_sha=None, patch_sha256=None)
        reports[index] = dict(attempt=attempt, report=dict(
            fingerprint=outcomes.fingerprint(evidence["manifest"], evidence["scores"]),
            tokens=0, incomplete=False, functions=functions))

    for index, item in enumerate(items, 1):
        report = reports[item.get("rework_of", index)]["report"]
        assessment = item.get("assessment")
        if not assessment:
            continue
        repairs = [a for a in item.get("rework", []) if a["action"] == "repair"]
        for turn in assessment["reviews"] + repairs:
            usage = turn.get("usage") or {}
            if not usage.get("groups") or usage.get("unmetered_requests"):
                report["incomplete"] = True
            groups = usage.get("metered_only", usage.get("groups", []))
            report["tokens"] += sum(g.get("total_tokens") or 0 for g in groups)
        commit = None
        if published and assessment["decision"] == "accept":
            commit = next(commits, None)
            valid_revisions = {published["base"]}
            if item["revision"] != published["base"]:
                try:
                    valid_revisions.add(fresh.decomp_revision(published["base"], root=Path(__file__).parent))
                except subprocess.CalledProcessError:
                    pass
            if not commit or item["revision"] not in valid_revisions:
                raise ValueError("Publication does not match review")
            task = read(folder / str(index) / "task.json")
            source = "decomp/" + task["unit"]["source"]
            if not re.fullmatch(r"[a-f0-9]{40}", commit) or not re.fullmatch(
                    r"decomp/src/(exe|game)/match_[a-f0-9]{8}\.cpp", source):
                raise ValueError("Invalid commit or source")
            blob = subprocess.check_output(["git", "show", commit + ":" + source], cwd=Path(__file__).parent)
            if blob != (folder / str(index) / "candidate.cpp").read_bytes():
                raise ValueError("Commit differs from reviewed source")
        for va in item["targets"]:
            decision, reason = disposition(assessment, va)
            entry = report["functions"][va]
            entry.update(decision=decision, reason=reason)
            if decision == "accepted":
                entry["gate"] = {True:"passed", False:"failed", None:"not_run"}[summary["full_gate_passed"]]
                entry["patch_sha256"] = summary["patch_sha256"]
                if commit:
                    entry.update(decision="committed", branch=published["branch"], commit_sha=commit)
    if next(commits, None) is not None:
        raise ValueError("Extra published commits")
    return list(reports.values())


def publish(folder, db, worker=None, attempts=None):
    path = folder / "outcomes.json"
    if not path.exists():
        data = packets(folder, attempts)
        temporary = folder / "outcomes.tmp"
        temporary.write_text(json.dumps(data, indent=2))
        temporary.replace(path)
    print(f"Syncing outcomes from {path}", flush=True)
    for packet in read(path):
        if isinstance(db, Remote):
            db.call("outcomes", **packet)
        else:
            outcomes.record(db, worker, **packet)
    print("Review outcomes recorded.", flush=True)
    if isinstance(db, Remote) and (folder / "github.json").exists():
        sync_github(folder, db)


def sync_github(folder, client):
    for local, github in read(folder / "github.json")["commits"].items():
        client.call("publication", local=local, github=github)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path)
    target = parser.add_mutually_exclusive_group(required=True)
    target.add_argument("--remote", type=Path)
    target.add_argument("--db", type=Path)
    parser.add_argument("--worker")
    parser.add_argument("--attempts", type=int, nargs="+", help="legacy attempt IDs in original input order")
    args = parser.parse_args()
    if args.remote:
        publish(args.folder, Remote(args.remote), attempts=args.attempts)
    elif args.worker:
        with closing(coordinator.connect(args.db)) as db:
            publish(args.folder, db, args.worker, args.attempts)
    else:
        parser.error("--db requires --worker")
