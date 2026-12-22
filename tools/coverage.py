"""Reconcile Ghidra body ranges with the supplied PE .text bytes."""
import csv
import hashlib
import json
from pathlib import Path

root = Path(__file__).resolve().parents[1]
for module in ("SpinTires.exe", "Game.dll"):
    folder = root / "analysis" / module
    pe = json.loads((folder / "rtti.json").read_text())["binary"]
    section = next(x for x in pe["sections"] if x["name"] == ".text")
    image = (root / "Spintires" / module).read_bytes()
    if hashlib.sha256(image).hexdigest() != pe["sha256"]:
        raise ValueError(f"{module}: RTTI image mismatch")
    start = int(section["rva"], 16)
    offset = int(section["raw_offset"], 16)
    size = min(int(section[k], 16) for k in ("raw_size", "virtual_size"))
    code = image[offset:offset+size]
    with (folder / "functions.tsv").open() as source:
        functions = {r["rva"]: r for r in csv.DictReader(source, delimiter="\t")}
    with (folder / "ranges.tsv").open() as source:
        ranges = sorted((int(r["begin"], 16), int(r["end_exclusive"], 16), r["rva"])
                        for r in csv.DictReader(source, delimiter="\t"))
    cursor = start
    gaps = []
    counts = dict(text_bytes=len(code), indexed=0, heuristic=0, manual=0,
                  missing=0, edge_int3=0, unassigned=0)
    for lo, hi, key in ranges + [(start+size, start+size, None)]:
        if hi <= start:
            continue
        lo, hi = max(start, min(lo, start+size)), min(hi, start+size)
        if lo < cursor:
            raise ValueError(f"{module}: overlapping ranges at {lo:x}")
        if lo > cursor:
            gap = code[cursor-start:lo-start]
            body = gap.strip(b"\xcc")
            counts["edge_int3"] += len(gap)-len(body)
            if body:
                first = lo-len(gap.lstrip(b"\xcc"))
                gaps.append((len(body), first, body[:24].hex()))
                counts["unassigned"] += len(body)
        if hi > lo:
            row = functions[key]
            category = {"ok": "heuristic" if row["heuristic"] == "1" else "indexed",
                        "manual": "manual"}.get(row["status"], "missing")
            counts[category] += hi-lo
        cursor = hi
        if cursor == start+size:
            break
    assert counts["text_bytes"] == sum(counts.values())-counts["text_bytes"]
    with (folder / "gaps.tsv").open("w") as out:
        print("rva\tbytes\tprefix_hex", file=out)
        for length, first, prefix in sorted(gaps, reverse=True):
            print(f"{first:08x}\t{length}\t{prefix}", file=out)
    (folder / "coverage.json").write_text(json.dumps(counts, indent=2)+"\n")
    print(module, counts)
