"""Deterministic fresh-function selector backed by local exports and PE evidence."""
from __future__ import annotations

import bisect
import csv
from dataclasses import dataclass
import json
from pathlib import Path
import re
import subprocess

from agents import ROOT, byte_gate, decomp_build
import decomp_inspect

MODULES = tuple(byte_gate.PINNED)
MAX_BATCH_BYTES = 512
MAX_BATCH_FUNCS = 5
NEARBY_WINDOW = 0x4000
OBJDUMP_COALESCE_GAP = 0x4000

SOURCE_SUFFIXES = {".cpp", ".cxx", ".cc", ".c", ".h", ".hpp", ".inl"}
HEX_VA_RE = re.compile(r"\b0x([0-9a-fA-F]{6,8})\b")
INSN_RE = re.compile(r"^\s*([0-9a-fA-F]+):\s+((?:[0-9a-fA-F]{2}\s+)+)\s*(.*)$")
REG_TOKEN_RE = re.compile(r"%([a-z0-9]+)")
XMM_RE = re.compile(r"%xmm[0-7]\b")
ESP_OFF_RE = re.compile(r"(?<![-0-9a-fA-Fx])(0x[0-9a-fA-F]+|\d+)\(%esp\)")
EBP_OFF_RE = re.compile(r"(?<![-0-9a-fA-Fx])(0x[0-9a-fA-F]+|\d+)\(%ebp\)")

CPP_BLOCKER_RE = re.compile(
    r"\b(block(?:ed|er|ers)?|skip(?:ped|s)?|ltcg|wall|unmatchable|"
    r"residue|invariant|refuted|cannot|impossible|excluded|not emitted)\b",
    re.I,
)
DOC_BLOCKER_RE = re.compile(
    r"\b(block(?:ed|er|ers)?|ltcg|wall|unmatchable|proven wall|"
    r"refuted|impossible|fucomi|fcmov)\b",
    re.I,
)

# Sub-register lane map so partial-register writes (e.g. movb ..., %al)
# satisfy subsequent reads of the same lane without hiding full-register reads.
REG_LANES: dict[str, tuple[str, ...]] = {
    "eax": ("eax:hi", "ah", "al"),
    "ax": ("ah", "al"),
    "ah": ("ah",),
    "al": ("al",),
    "ebx": ("ebx:hi", "bh", "bl"),
    "bx": ("bh", "bl"),
    "bh": ("bh",),
    "bl": ("bl",),
    "ecx": ("ecx:hi", "ch", "cl"),
    "cx": ("ch", "cl"),
    "ch": ("ch",),
    "cl": ("cl",),
    "edx": ("edx:hi", "dh", "dl"),
    "dx": ("dh", "dl"),
    "dh": ("dh",),
    "dl": ("dl",),
    "esi": ("esi:hi", "si"),
    "si": ("si",),
    "edi": ("edi:hi", "di"),
    "di": ("di",),
    "ebp": ("ebp:hi", "bp"),
    "bp": ("bp",),
}
LANE_TO_REG: dict[str, str] = {
    lane: reg
    for reg in ("eax", "ebx", "ecx", "edx", "esi", "edi", "ebp")
    for lane in REG_LANES[reg]
}
CALLEE_SAVED_REGS = {"ebx", "esi", "edi", "ebp"}
NONSTANDARD_INPUT_REGS = {"eax", "ebx", "esi", "edi"} | {f"%xmm{i}" for i in range(8)}
FORBIDDEN_MNEMS = {"call", "calll", "callw", "lcall", "ud2", "hlt", "enter", "iret", "iretl"}
WALL_FP_PREFIXES = ("fcmov", "fucomi", "fxam")
FULL_DEST_MOVES = {
    "movl", "mov", "leal", "lea", "movzbl", "movzwl", "movsbl", "movswl",
    "movss", "movsd", "movaps", "movups", "movd", "movq", "movdqa", "movdqu",
    "movlps", "movhps", "cvtsi2ss", "cvtsi2sd", "cvtss2sd", "cvtsd2ss",
    "cvtss2si", "cvttss2si", "cvtsd2si", "cvttsd2si",
}
COMPUTE_PREFIXES = (
    "add", "sub", "imul", "mul", "idiv", "div", "and", "or", "xor", "not",
    "neg", "inc", "dec", "shl", "shr", "sal", "sar", "rol", "ror", "cmp",
    "test", "set", "cmov", "bswap", "bt", "fadd", "fsub", "fmul", "fdiv",
    "fcom", "fucom", "addss", "subss", "mulss", "divss", "addsd", "subsd",
    "mulsd", "divsd", "ucomis", "comis", "maxs", "mins", "sqrts",
)


@dataclass(frozen=True)
class Candidate:
    va: int
    size: int
    cc: str
    ret_imm: int
    has_ebp: bool
    has_x87: bool
    has_sse: bool
    has_branch: bool
    has_loop: bool
    has_int3: bool
    img_refs: int
    n_insns: int
    n_compute: int
    has_mem: bool
    aligned16: bool
    clean_pad: bool
    vtable_classes: tuple[str, ...]
    body: bytes
    dup_index: int = 0
    score: int = 0


def _require_int(name: str, value: object) -> int:
    if isinstance(value, bool) or not isinstance(value, int):
        raise ValueError(f"{name} must be an integer")
    return value


def merge_ranges(ranges: list[tuple[int, int]]) -> list[tuple[int, int]]:
    """Sort and coalesce half-open [start, end) integer intervals."""
    clean = [(s, e) for s, e in ranges if s < e]
    if not clean:
        return []
    clean.sort()
    merged = [clean[0]]
    for start, end in clean[1:]:
        prev_start, prev_end = merged[-1]
        if start <= prev_end:
            merged[-1] = (prev_start, max(prev_end, end))
        else:
            merged.append((start, end))
    return merged


def normalize_excluded(excluded) -> list[tuple[int, int]]:
    """Validate and merge caller-supplied (start, end_exclusive) ranges."""
    ranges: list[tuple[int, int]] = []
    for item in excluded:
        try:
            start, end = item
        except (TypeError, ValueError) as exc:
            raise ValueError("excluded entries must be (start, end_exclusive) pairs") from exc
        start = _require_int("excluded start", start)
        end = _require_int("excluded end", end)
        if start < 0 or end < start:
            raise ValueError(f"Invalid excluded range ({start}, {end})")
        if start < end:
            ranges.append((start, end))
    return merge_ranges(ranges)


def overlaps_any(merged: list[tuple[int, int]], starts: list[int], start: int, end: int) -> bool:
    """Return True if [start, end) intersects any interval in merged."""
    if not merged or start >= end:
        return False
    idx = bisect.bisect_right(starts, end - 1) - 1
    return idx >= 0 and merged[idx][1] > start


def _source_paths(module: str) -> list[Path]:
    paths: set[Path] = set()
    units_root = ROOT / "decomp"
    if (units_root / "units.json").exists() or (units_root / "units.d").is_dir():
        for unit in decomp_build.load_units():
            if unit["module"] == module:
                path = units_root / unit["source"]
                if path.is_file():
                    paths.add(path)
    src_dir = units_root / "src"
    if src_dir.is_dir():
        for path in src_dir.rglob("*"):
            if path.is_file() and path.suffix.lower() in SOURCE_SUFFIXES:
                paths.add(path)
    return sorted(paths)


def load_owned_ranges(module: str, index: dict[int, dict]) -> list[tuple[int, int]]:
    """Collect all owned [start, end) intervals matching fresh.check_owners."""
    ranges: list[tuple[int, int]] = []
    for path in _source_paths(module):
        for line in path.read_text(encoding="utf-8", errors="ignore").splitlines():
            match = decomp_build.FUNC_RE.match(line)
            if not match or match[1] != module:
                continue
            start = int(match[2], 16)
            size = int(match[4] or index.get(start, {}).get("bytes", 1))
            ranges.append((start, start + max(size, 1)))
    return merge_ranges(ranges)


def load_documented_blockers(module: str, index: dict[int, dict]) -> set[int]:
    """Extract VAs documented as blocked/skipped/walled in source comments and docs."""
    blockers: set[int] = set()
    for path in _source_paths(module):
        in_block = False
        for line in path.read_text(encoding="utf-8", errors="ignore").splitlines():
            stripped = line.strip()
            if decomp_build.FUNC_RE.match(line) or not stripped or not stripped.startswith("//"):
                in_block = False
                continue
            if CPP_BLOCKER_RE.search(stripped):
                in_block = True
            if in_block:
                for hex_va in HEX_VA_RE.findall(stripped):
                    va = int(hex_va, 16)
                    if va in index:
                        blockers.add(va)

    for rel in ("PROJECT.md", "docs/walls.md"):
        doc = ROOT / rel
        if not doc.is_file():
            continue
        for line in doc.read_text(encoding="utf-8", errors="ignore").splitlines():
            if not DOC_BLOCKER_RE.search(line):
                continue
            for hex_va in HEX_VA_RE.findall(line):
                va = int(hex_va, 16)
                if va in index:
                    blockers.add(va)
    return blockers


def load_export_ranges(module: str) -> dict[int, list[tuple[int, int]]]:
    """Map function entry RVA -> list of (begin_rva, end_exclusive_rva) from ranges.tsv."""
    path = ROOT / "analysis" / module / "ranges.tsv"
    if not path.is_file():
        return {}
    ranges: dict[int, list[tuple[int, int]]] = {}
    with path.open(newline="", encoding="utf-8") as handle:
        for row in csv.DictReader(handle, delimiter="\t"):
            rva = int(row["rva"], 16)
            ranges.setdefault(rva, []).append(
                (int(row["begin"], 16), int(row["end_exclusive"], 16))
            )
    return ranges


def load_suspect_export_vas(module: str, image_base: int) -> set[int]:
    """Collect VAs belonging to EH unwind thunks, jump-table switches, or after_ret seeds."""
    suspect: set[int] = set()
    analysis_dir = ROOT / "analysis" / module

    unwind_path = analysis_dir / "unwind.tsv"
    if unwind_path.is_file():
        with unwind_path.open(newline="", encoding="utf-8") as handle:
            for row in csv.DictReader(handle, delimiter="\t"):
                if row.get("dispatcher"):
                    suspect.add(image_base + int(row["dispatcher"], 16))
                if row.get("cleanup"):
                    suspect.add(image_base + int(row["cleanup"], 16))

    switches_path = analysis_dir / "switches.tsv"
    if switches_path.is_file():
        with switches_path.open(newline="", encoding="utf-8") as handle:
            for row in csv.DictReader(handle, delimiter="\t"):
                if row.get("function"):
                    suspect.add(image_base + int(row["function"], 16))

    entries_path = analysis_dir / "entry-points.tsv"
    if entries_path.is_file():
        for line in entries_path.read_text(encoding="utf-8", errors="ignore").splitlines():
            parts = line.split("\t")
            if len(parts) >= 2 and parts[0].strip() and parts[1].strip() == "after_ret":
                suspect.add(int(parts[0].strip(), 16))
    return suspect


def load_vtable_classes(module: str, image_base: int) -> dict[int, tuple[str, ...]]:
    """Map virtual method VA -> sorted tuple of RTTI class names."""
    path = ROOT / "analysis" / module / "rtti.json"
    if not path.is_file():
        return {}
    rtti = json.loads(path.read_text(encoding="utf-8"))
    classes: dict[int, set[str]] = {}
    for vt in rtti.get("vtables", []):
        name = vt.get("type") or vt.get("mangled") or vt.get("type_name") or ""
        if not name:
            continue
        for method_rva in vt.get("method_rvas", vt.get("methods", [])):
            va = image_base + int(method_rva, 16)
            classes.setdefault(va, set()).add(name)
    return {va: tuple(sorted(names)) for va, names in classes.items()}


def find_overlapping_index_vas(index: dict[int, dict]) -> set[int]:
    """Return VAs whose functions.tsv byte range overlaps any other indexed function."""
    intervals = sorted((va, va + max(int(row["bytes"]), 1)) for va, row in index.items())
    overlapping: set[int] = set()
    prev_va, prev_end = -1, -1
    for va, end in intervals:
        if va < prev_end:
            overlapping.add(va)
            overlapping.add(prev_va)
        if end > prev_end:
            prev_va, prev_end = va, end
    return overlapping


def _split_operands(ops: str) -> list[str]:
    parts: list[str] = []
    depth = 0
    start = 0
    for i, ch in enumerate(ops):
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth = max(0, depth - 1)
        elif ch == "," and depth == 0:
            parts.append(ops[start:i].strip())
            start = i + 1
    tail = ops[start:].strip()
    if tail:
        parts.append(tail)
    return parts


def _lanes_in(text: str) -> set[str]:
    lanes: set[str] = set()
    for tok in REG_TOKEN_RE.findall(text):
        reg_lanes = REG_LANES.get(tok)
        if reg_lanes:
            lanes.update(reg_lanes)
    return lanes


def _xmms_in(text: str) -> set[str]:
    return set(XMM_RE.findall(text))


def _is_alignment_nop(mnem: str, ops: list[str]) -> bool:
    if mnem in ("nop", "nopl", "nopw"):
        return True
    if len(ops) != 2:
        return False
    src, dst = ops
    if mnem in ("movl", "mov", "xchgl", "xchg") and src == dst and dst.startswith("%"):
        return True
    if mnem in ("leal", "lea") and dst.startswith("%"):
        if src in (f"({dst})", f"0x0({dst})", f"0({dst})", f"0x0({dst},%eiz,1)"):
            return True
    return False


def _insn_rw(mnem: str, ops: list[str]) -> tuple[set[str], set[str]]:
    """Return (read_lanes, written_lanes) for one AT&T x86 instruction."""
    if mnem in ("int3", "ret", "retl", "jmp", "jmpl") or mnem.startswith("j"):
        return set(), set()
    if _is_alignment_nop(mnem, ops):
        return set(), set()

    # Prefix forms emitted by llvm-objdump (e.g. "rep movsl ...", "lock xaddl ...").
    if mnem in ("rep", "repe", "repne", "repz", "repnz"):
        joined = " ".join(ops)
        if "stos" in joined:
            return set(REG_LANES["edi"]) | set(REG_LANES["eax"]) | set(REG_LANES["ecx"]), (
                set(REG_LANES["edi"]) | set(REG_LANES["ecx"])
            )
        if "movs" in joined:
            return set(REG_LANES["edi"]) | set(REG_LANES["esi"]) | set(REG_LANES["ecx"]), (
                set(REG_LANES["edi"]) | set(REG_LANES["esi"]) | set(REG_LANES["ecx"])
            )
        if "scas" in joined:
            return set(REG_LANES["edi"]) | set(REG_LANES["eax"]) | set(REG_LANES["ecx"]), (
                set(REG_LANES["edi"]) | set(REG_LANES["ecx"])
            )
        return (
            set(REG_LANES["edi"]) | set(REG_LANES["esi"]) | set(REG_LANES["eax"]) | set(REG_LANES["ecx"]),
            set(REG_LANES["edi"]) | set(REG_LANES["esi"]) | set(REG_LANES["ecx"]),
        )
    if mnem == "lock" and ops:
        sub_parts = ops[0].split(None, 1)
        sub_mnem = sub_parts[0]
        sub_ops = ([sub_parts[1]] if len(sub_parts) > 1 else []) + ops[1:]
        mnem, ops = sub_mnem, sub_ops

    # Zeroing idioms: xor/pxor/sub reg, reg.
    if mnem.startswith(("xor", "pxor", "sub")) and len(ops) == 2 and ops[0] == ops[1]:
        if ops[1].startswith("%"):
            return set(), _lanes_in(ops[1]) | _xmms_in(ops[1])

    # Callee-saved register save pushes are prologue bookkeeping, not parameter reads.
    if mnem in ("pushl", "pushw", "push") and len(ops) == 1:
        op = ops[0]
        if op.startswith("%") and op[1:] in CALLEE_SAVED_REGS:
            return set(), set()
        return _lanes_in(op) | _xmms_in(op), set()
    if mnem in ("popl", "popw", "pop") and len(ops) == 1:
        op = ops[0]
        if op.startswith("%"):
            return set(), _lanes_in(op)
        return _lanes_in(op), set()
    if mnem == "leave":
        return set(), set(REG_LANES["ebp"])

    # Implicit-register arithmetic and status instructions.
    if mnem in ("cltd", "cdq"):
        return set(REG_LANES["eax"]), set(REG_LANES["edx"])
    if mnem in ("cwtl", "cwde"):
        return {"ah", "al"}, {"eax:hi"}
    if mnem in ("cbtw", "cbw"):
        return {"al"}, {"ah"}
    if mnem == "sahf":
        return {"ah"}, set()
    if mnem == "lahf":
        return set(), {"ah"}
    if mnem in ("fnstsw", "fstsw"):
        if ops and ops[0].startswith("%"):
            return set(), _lanes_in(ops[0])
        return (_lanes_in(ops[0]) if ops else set()), set()
    if mnem in ("mull", "imull", "divl", "idivl") and len(ops) == 1:
        reads = _lanes_in(ops[0]) | set(REG_LANES["eax"])
        if mnem in ("divl", "idivl"):
            reads |= set(REG_LANES["edx"])
        return reads, set(REG_LANES["eax"]) | set(REG_LANES["edx"])
    if mnem in ("imull", "imul") and len(ops) == 3:
        return _lanes_in(ops[1]), _lanes_in(ops[2])
    if mnem.startswith("cmpxchg"):
        reads = set(REG_LANES["eax"])
        for op in ops:
            reads |= _lanes_in(op)
        return reads, set(REG_LANES["eax"])

    # Pure reads (comparisons, tests, bit-tests).
    if mnem.startswith(("test", "cmp", "ucomis", "comis", "bt")):
        reads: set[str] = set()
        for op in ops:
            reads |= _lanes_in(op) | _xmms_in(op)
        return reads, set()

    # Single-byte flag store.
    if mnem.startswith("set") and len(ops) == 1:
        op = ops[0]
        if op.startswith("%"):
            return set(), _lanes_in(op)
        return _lanes_in(op), set()

    # Pure overwrites (mov / lea / convert).
    if mnem in FULL_DEST_MOVES or mnem.startswith(("movb", "movw")):
        if len(ops) == 2:
            src, dst = ops
            reads = _lanes_in(src) | _xmms_in(src)
            if "(" in dst or not dst.startswith("%"):
                reads |= _lanes_in(dst) | _xmms_in(dst)
                return reads, set()
            return reads, _lanes_in(dst) | _xmms_in(dst)

    # Default: read all register operands conservatively (read-modify-write, cmov, xchg, etc.).
    reads = set()
    for op in ops:
        reads |= _lanes_in(op) | _xmms_in(op)
    return reads, set()


def analyze_leaf(
    insns: list[tuple[int, bytes, str]],
    va: int,
    size: int,
    img_lo: int,
    img_hi: int,
) -> dict | None:
    """Verify leaf/boundary/standard-ABI invariants and extract PE disassembly features."""
    if not insns:
        return None
    end_va = va + size
    if insns[0][0] != va or insns[-1][0] + len(insns[-1][1]) != end_va:
        return None
    # Leading `movl %edi, %edi` is a /hotpatch CRT prologue, unreachable under default flags.
    if insns[0][1] == b"\x8b\xff":
        return None

    has_ebp = (
        len(insns) >= 2
        and insns[0][2].split("#", 1)[0].strip() in ("pushl\t%ebp", "push\t%ebp")
        and insns[1][2].split("#", 1)[0].strip() in ("movl\t%esp, %ebp", "mov\t%esp, %ebp")
    )

    ret_imms: set[int] = set()
    leaders: set[int] = {va}
    parsed: list[tuple[int, str, list[str], int | None]] = []
    has_x87 = has_sse = has_branch = has_loop = has_int3 = has_mem = False
    img_refs = 0
    n_compute = 0
    max_ebp_arg = 0

    for i, (iv, _raw, raw_text) in enumerate(insns):
        text = raw_text.split("#", 1)[0].strip()
        if not text:
            return None
        parts = text.split(None, 1)
        mnem = parts[0]
        ops_str = parts[1].strip() if len(parts) > 1 else ""
        ops = _split_operands(ops_str) if ops_str else []

        if mnem in FORBIDDEN_MNEMS or mnem.startswith(WALL_FP_PREFIXES):
            return None
        if "fs:" in ops_str or "gs:" in ops_str:
            return None
        if mnem in ("andl", "and") and len(ops) == 2 and ops[1] == "%esp":
            return None
        if mnem == "int3":
            has_int3 = True

        target: int | None = None
        if mnem in ("jmp", "jmpl") or mnem.startswith("j"):
            if not ops or ops[0].startswith("*"):
                return None
            try:
                target = int(ops[0].split()[0], 16)
            except ValueError:
                return None
            if not (va <= target < end_va):
                return None
            if target <= iv:
                has_loop = True
            has_branch = True
            leaders.add(target)
            if i + 1 < len(insns):
                leaders.add(insns[i + 1][0])
        elif mnem in ("ret", "retl"):
            imm = 0
            if ops:
                try:
                    imm = int(ops[0].lstrip("$"), 0)
                except ValueError:
                    return None
            if imm < 0 or imm % 4 != 0:
                return None
            ret_imms.add(imm)
            if i + 1 < len(insns):
                leaders.add(insns[i + 1][0])
        else:
            for hex_va in HEX_VA_RE.findall(ops_str):
                addr = int(hex_va, 16)
                if img_lo <= addr < img_hi:
                    img_refs += 1

        if mnem.startswith("f") and not mnem.startswith("fx"):
            has_x87 = True
        if "xmm" in ops_str:
            has_sse = True
        if "(" in ops_str and not _is_alignment_nop(mnem, ops):
            has_mem = True
        if mnem.startswith(COMPUTE_PREFIXES) and not _is_alignment_nop(mnem, ops):
            n_compute += 1

        if has_ebp:
            for op in ops:
                m = EBP_OFF_RE.search(op)
                if m:
                    off = int(m.group(1), 0)
                    if off >= 8:
                        max_ebp_arg = max(max_ebp_arg, off - 4)

        parsed.append((iv, mnem, ops, target))

    # Clean leaf functions end with ret/retl and use one consistent stack cleanup.
    if len(ret_imms) != 1 or parsed[-1][1] not in ("ret", "retl"):
        return None
    valid_vas = {iv for iv, _, _, _ in parsed}
    if not leaders.issubset(valid_vas):
        return None

    # Build basic blocks for backward liveness over register lanes.
    sorted_leaders = sorted(leaders)
    va_to_block = {bva: idx for idx, bva in enumerate(sorted_leaders)}
    blocks: list[list[tuple[int, str, list[str], int | None]]] = [[] for _ in sorted_leaders]
    cur = 0
    for item in parsed:
        if item[0] in va_to_block:
            cur = va_to_block[item[0]]
        blocks[cur].append(item)

    succs: list[list[int]] = [[] for _ in blocks]
    for bi, blk in enumerate(blocks):
        _, mnem, _, target = blk[-1]
        if mnem in ("ret", "retl"):
            continue
        if mnem in ("jmp", "jmpl"):
            assert target is not None
            succs[bi].append(va_to_block[target])
        elif mnem.startswith("j"):
            assert target is not None
            succs[bi].append(va_to_block[target])
            if bi + 1 < len(blocks):
                succs[bi].append(bi + 1)
        elif bi + 1 < len(blocks):
            succs[bi].append(bi + 1)

    use: list[set[str]] = [set() for _ in blocks]
    defn: list[set[str]] = [set() for _ in blocks]
    for bi, blk in enumerate(blocks):
        for _, mnem, ops, _ in blk:
            reads, writes = _insn_rw(mnem, ops)
            use[bi] |= reads - defn[bi]
            defn[bi] |= writes

    live_in: list[set[str]] = [set() for _ in blocks]
    changed = True
    while changed:
        changed = False
        for bi in range(len(blocks) - 1, -1, -1):
            live_out: set[str] = set()
            for succ in succs[bi]:
                live_out |= live_in[succ]
            new_in = use[bi] | (live_out - defn[bi])
            if new_in != live_in[bi]:
                live_in[bi] = new_in
                changed = True

    entry_regs = {LANE_TO_REG.get(tok, tok) for tok in live_in[0]}
    bad_inputs = entry_regs & NONSTANDARD_INPUT_REGS
    if not has_ebp and "ebp" in entry_regs:
        bad_inputs.add("ebp")
    if bad_inputs:
        return None

    uses_ecx = "ecx" in entry_regs
    uses_edx = "edx" in entry_regs
    if uses_edx and not uses_ecx:
        return None

    ret_imm = next(iter(ret_imms))
    if has_ebp and ret_imm > 0 and max_ebp_arg > ret_imm:
        return None

    # Detect caller-clean LTCG custom-reg functions that read stack args with ecx/edx live-in.
    reads_stack_arg = has_ebp and max_ebp_arg > 0
    if not has_ebp:
        max_sub = 0
        for _, mnem, ops, _ in parsed:
            if mnem in ("subl", "sub") and len(ops) == 2 and ops[1] == "%esp" and ops[0].startswith("$"):
                try:
                    max_sub = max(max_sub, int(ops[0][1:], 0))
                except ValueError:
                    pass
        pushes = 0
        branched = False
        for _, mnem, ops, _ in parsed:
            if mnem.startswith("j"):
                branched = True
            if not branched:
                if mnem in ("pushl", "push"):
                    pushes += 4
                elif mnem in ("popl", "pop"):
                    pushes = max(0, pushes - 4)
            bound = (max_sub + pushes) if not branched else max_sub
            for op in ops:
                m = ESP_OFF_RE.search(op)
                if m and int(m.group(1), 0) >= bound + 4:
                    reads_stack_arg = True

    if (uses_ecx or uses_edx) and reads_stack_arg and ret_imm == 0:
        return None

    if uses_ecx and uses_edx:
        cc = f"__fastcall({ret_imm})"
    elif uses_ecx:
        cc = f"__thiscall({ret_imm})"
    elif ret_imm > 0:
        cc = f"__stdcall({ret_imm})"
    else:
        cc = "__cdecl"

    n_real = sum(1 for _, mnem, ops, _ in parsed if not _is_alignment_nop(mnem, ops))
    return dict(
        cc=cc,
        ret_imm=ret_imm,
        has_ebp=has_ebp,
        has_x87=has_x87,
        has_sse=has_sse,
        has_branch=has_branch,
        has_loop=has_loop,
        has_int3=has_int3,
        img_refs=img_refs,
        n_insns=n_real,
        n_compute=n_compute,
        has_mem=has_mem,
    )


def score_candidate(cand: Candidate) -> int:
    """Deterministic, explainable score preferring clean, nontrivial, self-contained leaves."""
    score = 0
    # Strong preference for relocation-free functions (fresh.validate forbids // RELOC:).
    score += 40 if cand.img_refs == 0 else -15 * min(cand.img_refs, 3)
    # Prefer useful nontrivial size and computational/control-flow substance.
    score += min(cand.size, 96) // 2
    if cand.has_branch:
        score += 12
    if cand.has_loop:
        score += 10
    score += min(cand.n_compute, 8) * 2
    if cand.n_insns <= 4 or (not cand.has_branch and not cand.has_mem and cand.n_compute <= 1):
        score -= 25
    # Prefer standard default-flag friendly ABIs (pure integer, /Oy frameless, no int3 traps).
    if not cand.has_x87 and not cand.has_sse:
        score += 15
    if not cand.has_ebp:
        score += 10
    if not cand.has_int3:
        score += 12
    if cand.cc.startswith(("__thiscall", "__stdcall", "__cdecl")):
        score += 8
    else:
        score += 2
    # Export and PE boundary confidence + class context.
    if cand.aligned16:
        score += 6
    if cand.clean_pad:
        score += 4
    if cand.vtable_classes:
        score += 6
    # Deprioritize byte-identical /OPT:ICF copies so batches cover distinct logic first.
    if cand.dup_index > 0:
        score -= 25 * min(cand.dup_index, 2)
    return score


def _disassemble_candidates(
    pe_path: Path,
    cand_spans: list[tuple[int, int]],
) -> dict[int, list[tuple[int, bytes, str]]]:
    """Disassemble surviving candidate ranges via coalesced llvm-objdump calls."""
    if not cand_spans:
        return {}
    spans = sorted(cand_spans)
    starts = [s for s, _ in spans]
    windows: list[tuple[int, int]] = []
    for start, end in spans:
        if windows and start - windows[-1][1] <= OBJDUMP_COALESCE_GAP:
            windows[-1] = (windows[-1][0], max(windows[-1][1], end))
        else:
            windows.append((start, end))

    insns_by_va: dict[int, list[tuple[int, bytes, str]]] = {s: [] for s, _ in spans}
    for win_start, win_end in windows:
        out = subprocess.check_output(
            [
                str(decomp_inspect.OBJDUMP),
                "-d",
                f"--start-address=0x{win_start:x}",
                f"--stop-address=0x{win_end:x}",
                str(pe_path),
            ],
            text=True,
            stderr=subprocess.DEVNULL,
        )
        for line in out.splitlines():
            colon = line.find(":")
            if colon <= 0 or colon > 12:
                continue
            head = line[:colon].strip()
            if not head:
                continue
            try:
                iva = int(head, 16)
            except ValueError:
                continue
            idx = bisect.bisect_right(starts, iva) - 1
            if idx < 0 or iva >= spans[idx][1]:
                continue
            match = INSN_RE.match(line)
            if match:
                insns_by_va[spans[idx][0]].append(
                    (iva, bytes.fromhex(match.group(2)), match.group(3).strip())
                )
    return insns_by_va


def _fp_compatible(a: Candidate, b: Candidate) -> bool:
    return not ((a.has_sse and b.has_x87) or (a.has_x87 and b.has_sse))


def group_batches(
    candidates: list[Candidate],
    *,
    count: int,
    batch_size: int,
    nearby_window: int = NEARBY_WINDOW,
) -> list[list[int]]:
    """Group top-ranked candidates into nearby related batches capped at 512B and 5 funcs."""
    if count <= 0 or not candidates:
        return []
    max_funcs = min(batch_size, MAX_BATCH_FUNCS)
    ordered = sorted(candidates, key=lambda c: (-c.score, c.va))
    used: set[int] = set()
    batches: list[list[int]] = []
    selected = 0

    for seed in ordered:
        if selected >= count:
            break
        if seed.va in used or seed.size > MAX_BATCH_BYTES:
            continue

        batch = [seed]
        batch_bytes = seed.size
        batch_classes = set(seed.vtable_classes)
        used.add(seed.va)
        selected += 1

        while len(batch) < max_funcs and selected < count:
            best_cand: Candidate | None = None
            best_key: tuple[int, int, int, int, int] | None = None
            for cand in ordered:
                if cand.va in used or batch_bytes + cand.size > MAX_BATCH_BYTES:
                    continue
                if any(cand.va < m.va + m.size and m.va < cand.va + cand.size for m in batch):
                    continue
                if any(not _fp_compatible(member, cand) for member in batch):
                    continue
                shares_class = bool(batch_classes and (batch_classes & set(cand.vtable_classes)))
                dist = min(abs(cand.va - m.va) for m in batch)
                if not shares_class and dist > nearby_window:
                    continue
                same_mode = int(
                    cand.has_x87 == seed.has_x87
                    and cand.has_sse == seed.has_sse
                    and cand.has_ebp == seed.has_ebp
                )
                key = (
                    int(shares_class),
                    same_mode,
                    cand.score - (dist // 0x400),
                    -dist,
                    -cand.va,
                )
                if best_key is None or key > best_key:
                    best_key = key
                    best_cand = cand
            if best_cand is None:
                break
            batch.append(best_cand)
            batch_bytes += best_cand.size
            batch_classes.update(best_cand.vtable_classes)
            used.add(best_cand.va)
            selected += 1

        batches.append(sorted(member.va for member in batch))

    return batches


def select_candidates(
    module: str,
    excluded,
    *,
    min_size: int = 16,
    max_size: int = 100,
    relocation_free: bool = True,
) -> list[Candidate]:
    """Return all ranked clean standard-ABI leaf candidates for module."""
    if module not in MODULES:
        raise ValueError(f"Unsupported module {module!r}")
    min_size = _require_int("min_size", min_size)
    max_size = _require_int("max_size", max_size)
    if min_size < 1 or max_size < min_size:
        raise ValueError("Require 1 <= min_size <= max_size")
    effective_max = min(max_size, MAX_BATCH_BYTES)

    index = decomp_inspect.load_tsv(module)
    if not index:
        return []
    pe = decomp_inspect.PEInfo(ROOT / "Spintires" / module)
    text_sections = [s for s in pe.sections if s[0] == ".text"]
    if not text_sections:
        return []
    _, text_rva, text_vsz, _, _ = text_sections[0]
    text_lo = pe.image_base + text_rva
    text_hi = text_lo + text_vsz
    img_lo = pe.image_base
    img_hi = max(pe.image_base + va + max(vsz, rsz) for _, va, vsz, _, rsz in pe.sections)

    blocked_ranges = merge_ranges(normalize_excluded(excluded) + load_owned_ranges(module, index))
    blocked_starts = [s for s, _ in blocked_ranges]
    documented_blockers = load_documented_blockers(module, index)
    suspect_vas = load_suspect_export_vas(module, pe.image_base) | find_overlapping_index_vas(index)
    export_ranges = load_export_ranges(module)
    vtable_classes = load_vtable_classes(module, pe.image_base)

    prefiltered: list[tuple[int, int, bytes, bool]] = []
    for va in sorted(index):
        row = index[va]
        if row["status"] != "ok" or row["heuristic"] != "0" or row["callees"]:
            continue
        size = int(row["bytes"])
        if not (min_size <= size <= effective_max):
            continue
        end_va = va + size
        if not (text_lo <= va and end_va <= text_hi):
            continue
        if va in documented_blockers or va in suspect_vas:
            continue
        if overlaps_any(blocked_ranges, blocked_starts, va, end_va):
            continue
        rva = int(row["rva"], 16)
        if export_ranges and export_ranges.get(rva) != [(rva, rva + size)]:
            continue
        off = pe.rva_to_off(rva)
        if off is None or off + size > len(pe.data):
            continue
        body = pe.data[off : off + size]
        if body.startswith(b"\x8b\xff"):
            continue
        ends_ret = (
            body[-1] == 0xC3
            or (size >= 3 and body[-3] == 0xC2 and body[-1] == 0x00 and body[-2] % 4 == 0 and body[-2] <= 64)
        )
        if not ends_ret:
            continue
        next_byte = pe.data[off + size] if off + size < len(pe.data) else 0xCC
        if end_va % 16 != 0 and end_va not in index and next_byte not in (0xCC, 0x90):
            continue
        clean_pad = end_va % 16 == 0 or next_byte == 0xCC
        prefiltered.append((va, size, body, clean_pad))

    insns_by_va = _disassemble_candidates(
        pe.path,
        [(va, va + size) for va, size, _, _ in prefiltered],
    )

    prelim: list[Candidate] = []
    for va, size, body, clean_pad in prefiltered:
        info = analyze_leaf(insns_by_va.get(va, []), va, size, img_lo, img_hi)
        if info is None or (relocation_free and info["img_refs"] > 0):
            continue
        base = Candidate(
            va=va,
            size=size,
            aligned16=(va % 16 == 0),
            clean_pad=clean_pad,
            vtable_classes=vtable_classes.get(va, ()),
            body=body,
            **info,
        )
        prelim.append(Candidate(**{**base.__dict__, "score": score_candidate(base)}))

    # Assign deterministic duplicate indices to byte-identical /OPT:ICF bodies.
    prelim.sort(key=lambda c: (-c.score, c.va))
    body_counts: dict[bytes, int] = {}
    ranked: list[Candidate] = []
    for cand in prelim:
        dup_index = body_counts.get(cand.body, 0)
        body_counts[cand.body] = dup_index + 1
        updated = Candidate(**{**cand.__dict__, "dup_index": dup_index})
        ranked.append(Candidate(**{**updated.__dict__, "score": score_candidate(updated)}))
    ranked.sort(key=lambda c: (-c.score, c.va))
    return ranked


def pack_batches(candidates, batches, batch_size):
    """Combine compatible partial batches without changing selected targets."""
    by_va = {c.va: c for c in candidates}
    result = []
    for group in batches:
        for existing in result:
            if len(existing) + len(group) > min(MAX_BATCH_FUNCS, batch_size):
                continue
            if sum(by_va[v].size for v in existing + group) > MAX_BATCH_BYTES:
                continue
            if all(_fp_compatible(by_va[a], by_va[b]) for a in existing for b in group):
                existing.extend(group)
                existing.sort()
                break
        else:
            result.append(list(group))
    return result


def select(
    module: str,
    excluded,
    *,
    count: int,
    batch_size: int,
    min_size: int = 16,
    max_size: int = 100,
    pack: bool = False,
    relocation_free: bool = True,
) -> list[list[int]]:
    """Deterministically select and group fresh leaf candidates into valid batches."""
    count = _require_int("count", count)
    batch_size = _require_int("batch_size", batch_size)
    if count < 0:
        raise ValueError("count must be non-negative")
    if batch_size < 1:
        raise ValueError("batch_size must be at least 1")
    if count == 0:
        # Still validate module, excluded, and size bounds eagerly.
        if module not in MODULES:
            raise ValueError(f"Unsupported module {module!r}")
        normalize_excluded(excluded)
        min_size = _require_int("min_size", min_size)
        max_size = _require_int("max_size", max_size)
        if min_size < 1 or max_size < min_size:
            raise ValueError("Require 1 <= min_size <= max_size")
        return []

    candidates = select_candidates(
        module, excluded, min_size=min_size, max_size=max_size, relocation_free=relocation_free
    )
    batches = group_batches(candidates, count=count, batch_size=batch_size)
    return pack_batches(candidates, batches, batch_size) if pack else batches
