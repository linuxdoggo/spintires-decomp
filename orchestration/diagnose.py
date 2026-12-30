"""Offline routing hints from an already built unit. Never starts a model."""
import json
import re
import subprocess


def classify(target, base):
    """Classify visible differences, without claiming their root cause."""
    def subset(lines, pattern):
        return [s for s in lines if re.match(pattern, s)]

    def opcodes(lines):
        return [s.split()[0] for s in lines if s]

    if not target or not base:
        return "missing symbol"
    if subset(target, r"call\b") != subset(base, r"call\b"):
        return "call target"
    if subset(target, r"ret\b") != subset(base, r"ret\b"):
        return "return ABI"
    offsets = r"\[e(?:[abcd]x|[sd]i)([+-]0x[0-9a-f]+)?\]"
    def fields(lines):
        return sorted(re.findall(offsets, " ".join(lines)))
    if (opcodes(target) == opcodes(base) and fields(target) != fields(base)
            and len(fields(target)) == len(fields(base))):
        return "memory displacement"
    if opcodes(subset(target, r"j\w+\b")) != opcodes(subset(base, r"j\w+\b")):
        return "control flow"
    if opcodes(subset(target, r"f\w+\b")) != opcodes(subset(base, r"f\w+\b")):
        return "floating point"
    registers = r"\b(?:e[abcd]x|e?[sd]i|[abcd][hl]|[abcd]x)\b"
    def normalized(lines):
        return [re.sub(registers, "REG", line) for line in lines]
    if target != base and sorted(normalized(target)) == sorted(normalized(base)):
        return "register or schedule"
    return "review"


def report(root, unit, baseline):
    _, _, annotations, scores = baseline
    misses = [s for s in scores if scores[s] < 100]
    if not misses:
        return {}
    build = root / "decomp/build"
    data = json.loads(subprocess.check_output([
        root / ".tools/decomp/objdiff-cli", "diff",
        "-1", build / "target" / (unit + ".obj"),
        "-2", build / "base" / (unit + ".obj"),
        misses[0], "-o", "-", "--format", "json"]))
    def read(side):
        return {s["name"]: [row["instruction"]["formatted"] for row in s.get("instructions", [])
                            if row.get("instruction", {}).get("formatted")]
                for s in data[side]["symbols"]}
    left, right = read("left"), read("right")
    rows = {}
    for symbol in misses:
        target, base = left.get(symbol, []), right.get(symbol, [])
        hint = classify(target, base)
        first = next((i for i, pair in enumerate(zip(target, base)) if pair[0] != pair[1]),
                     min(len(target), len(base)))
        rows[symbol] = dict(address=annotations[symbol]["address"], hint=hint,
                            target=target[first:first+1], base=base[first:first+1])
        print(f"{symbol}: {hint}")
    return rows


def raw_checks(folder, unit, annotations):
    """Compare /Gy external functions in individual i386 sections with retail."""
    import struct
    from decomp_extract import PEImage

    pe = PEImage(folder / "Spintires" / unit["module"])
    data = (folder / "decomp/build/base" / (unit["name"] + ".obj")).read_bytes()
    machine, count, _, table, symbols, optional, _ = struct.unpack_from("<HHIIIHH", data)
    if machine != 0x14c or optional:
        raise ValueError("Expected standard i386 COFF from MSVC9")
    checks = {}
    i = 0
    while i < symbols:
        name, offset, section, _, storage, aux = struct.unpack_from("<8sIhHBB", data, table + i*18)
        i += 1 + aux
        if storage != 2 or not 1 <= section <= count:
            continue
        if name.startswith(bytes(4)):
            pos = table + symbols*18 + int.from_bytes(name[4:], "little")
            name = data[pos:data.index(b"\0", pos)]
        symbol = name.rstrip(b"\0").decode("ascii", "replace")
        if symbol not in annotations:
            continue
        header = 20 + 40*(section-1)
        size, start, _, _, relocs = struct.unpack_from("<IIIIH", data, header+16)
        entry = annotations[symbol]
        retail = pe.read_va(int(entry["address"], 16), entry["size"])
        exact = offset == 0 and size == len(retail) and data[start:start+size] == retail
        checks[symbol] = dict(raw_exact=exact, relocations=relocs)
    if checks.keys() != annotations.keys():
        raise ValueError("Cannot verify all annotations against compiler symbols")
    return checks
