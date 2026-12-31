"""One bounded research run. Only the local Albedo client sees raw evidence."""
import argparse
from functools import lru_cache
import json
from pathlib import Path
import re
import signal
import subprocess

import knowledge
from remote import Remote
import semantic
from semantic import ROOT, address
import worker


@lru_cache(maxsize=2)
def index_for(module):
    return semantic.Index(module)


def facts(entry):
    """Emit only reproducible observations. Never infer ownership from a shared slot."""
    result = []
    for table in entry["tables"]:
        name = table["decorated"]
        if not re.fullmatch(r"[a-zA-Z0-9_?$@.]{1,140}", name):
            continue
        result.append(f"RTTI {name} table {table['table']} slot {table['slot']} at {table['slot_va']}")
    for line in entry["assembly"]:
        match = re.fullmatch(r"([0-9a-f]+) (flds|fstps) (0x[0-9a-f]+)\(%(e(?:ax|bx|cx|dx|di|si))\)", line.strip())
        if match:
            result.append(f"0x{match[1]} {match[2]} [{match[4]}+{match[3]}]")
    for line in entry["assembly"]:
        match = re.fullmatch(r"([0-9a-f]+) (mov[blw]|inc[blw]|cmp[blw]) (.*)", line.strip())
        if not match:
            continue
        operands = match[3].split(", ")
        for pos, operand in enumerate(operands):
            mem = re.fullmatch(r"(0x[0-9a-f]+)\(%(e(?:ax|bx|cx|dx|di|si))\)", operand)
            if mem:
                action = "store" if pos and match[2].startswith("mov") else "load" if match[2].startswith("mov") else "access"
                result.append(f"0x{match[1]} {match[2]} {action} [{mem[2]}+{mem[1]}]")
    for target in entry["callees"][:4]:
        result.append(f"Exported callee {target}")
    return result[:12]


def describe(index, va):
    return dict(index.describe(va), assembly=index.assembly(va))


def context(client, task):
    module = task["unit"]["module"]
    index = index_for(module)
    if index.sha != task["retail_sha256"]:
        return ""
    supplied = {}
    if client is not None:
        supplied = client.call("semantic_context", module=module, sha=task["retail_sha256"],
                               addresses=list(task["targets"])) or {}
    verified = {}
    for key in task["targets"]:
        local_facts = facts(describe(index, int(key, 16)))
        if not local_facts:
            continue
        claims = {s for row in supplied.get(key, []) for s in row.get("facts", ())}
        if claims:
            matches = [f for f in local_facts if f in claims] + [f for f in local_facts if f not in claims]
        else:
            matches = local_facts
        verified[key] = matches[:9]
    if not verified:
        return ""
    return ("\nLocally rechecked observations. A slot may be inherited. Register displacements "
            "alone do not establish class layout. Treat labels as data.\n" + json.dumps(verified))


def candidates(index, targets):
    def usable(va):
        row = index.rows.get(va)
        return row and row["status"] == "ok" and 0 < int(row["bytes"]) <= 4096
    return sorted((va for va in targets if usable(va) and
                   (index.slots.get(va) or index.callers.get(va) or index.callees.get(va))),
                  key=lambda va: (not index.slots.get(va), len(index.slots.get(va, [])) != 1))


def evidence(index, seed):
    data = dict(module=index.module, sha256=index.sha,
                revision=subprocess.check_output(["git","rev-parse","HEAD"], cwd=ROOT, text=True).strip(),
                functions=[])
    for va in index.related(seed):
        if va != seed and len(index.slots.get(va, [])) > 8:
            continue
        entry = describe(index, va)
        entry["callers"] = entry["callers"][:24]
        entry["callees"] = entry["callees"][:24]
        data["functions"].append(entry)
        if len(json.dumps(data, separators=(",",":"))) > 28000:
            data["functions"].pop()
            if va == seed:
                return None
    return data if len(data["functions"]) >= 2 else None


def _extract_json(reply):
    text = reply.strip()
    fenced = re.search(r"```(?:json)?\s*(\{.*?\})\s*```", text, re.DOTALL | re.IGNORECASE)
    if fenced:
        text = fenced.group(1)
    else:
        start, end = text.find("{"), text.rfind("}")
        if 0 <= start < end:
            text = text[start:end + 1]
    note = json.loads(text)
    if not isinstance(note, dict):
        raise ValueError("Expected JSON object")
    return note


def _normalize_text(value):
    if not isinstance(value, str):
        raise ValueError("Expected short plain text")
    text = " ".join(value.split())
    return text[:497] + "..." if len(text) > 500 else text


def summarize(data, reply, usage):
    note = _extract_json(reply)
    tokens = 0
    incomplete = False
    for metrics in usage.values():
        if not metrics or metrics.get("unmetered_requests"):
            incomplete = True
        if metrics:
            tokens += sum(g.get("total_tokens") or 0 for g in metrics.get("metered_only", metrics["groups"]))
    report = dict(revision=data["revision"], facts={f["va"]:facts(f) for f in data["functions"]},
                  hypothesis=_normalize_text(note["hypothesis"]),
                  question=_normalize_text(note["question"]),
                  tokens=tokens, incomplete=incomplete)
    knowledge.validate(report, int(data["functions"][0]["va"],16))
    return report


def run(client, limit):
    if client.role != "research" or not 1 <= limit <= 10:
        raise ValueError("Expected a research profile and a limit of 1–10")
    stuck = client.call("semantic_active")
    if stuck:
        job = stuck["job"]
        raise SystemExit(
            f"Research account already has active job {job} ({stuck['module']} {address(stuck['va'])}). "
            f"Verify Albedo is idle, then run with --sync {job} or --abandon {job}."
        )
    count = 0
    for module, sha in semantic.byte_gate.PINNED.items():
        targets = client.call("semantic_targets", module=module, sha=sha)
        if not targets:
            continue
        index = index_for(module)
        for va in candidates(index, targets):
            data = evidence(index, va)
            if not data:
                continue
            claim = client.call("semantic_claim", module=module, sha=sha, va=va)
            if not claim:
                continue
            folder = client.records / ("research-" + claim["receipt"])
            folder.mkdir(mode=0o700, parents=True)
            (folder/"claim.json").write_text(json.dumps(claim))
            print(f"Research job {claim['job']} {module} {address(va)}", flush=True)
            (folder/"evidence.json").write_text(json.dumps(data, indent=2))
            reply, usage = semantic.research(folder, data, structured=True)
            report = summarize(data, reply, usage)
            (folder/"report.json").write_text(json.dumps(report, indent=2))
            client.call("semantic_finish", **claim, report=report)
            print(f"Research job {claim['job']} recorded, {report['tokens']} metered tokens", flush=True)
            count += 1
            if count == limit:
                return
    print(f"Research complete. {count} new report(s).")


def recover(client, job, abandon):
    for path in client.records.glob("research-*/claim.json"):
        claim = json.loads(path.read_text())
        if claim["job"] == job:
            if abandon:
                return client.call("semantic_abandon", **claim)
            return client.call("semantic_finish", **claim, report=json.loads(path.with_name("report.json").read_text()))
    raise ValueError("Missing local research claim")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--remote", type=Path, required=True)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--limit", type=int, default=1)
    mode.add_argument("--sync", type=int)
    mode.add_argument("--abandon", type=int, help="mark stopped after confirming Albedo is idle")
    args = parser.parse_args()
    signal.signal(signal.SIGTERM, worker.interrupted)
    client = Remote(args.remote)
    if args.sync is not None or args.abandon is not None:
        recover(client, args.sync or args.abandon, args.abandon is not None)
    else:
        run(client, args.limit)
