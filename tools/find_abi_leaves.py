#!/usr/bin/env python3
"""Find clean, unmatched, non-vtable standard-ABI leaf functions in Game.dll.

Usage:
    python3 tools/find_abi_leaves.py --range 0x100d0000 0x100e7000
    python3 tools/find_abi_leaves.py --range 0x100b0000 0x100c9000 --min-size 12 --max-size 220 --limit 60
"""
from __future__ import annotations

import argparse
import csv
import json
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJDUMP = ROOT / ".tools/llvm-mingw/bin/llvm-objdump"
FUNC_RE = re.compile(
    r"^\s*//\s*FUNCTION:\s*(Game\.dll|SpinTires\.exe)\s+(0x[0-9a-fA-F]+)\s+"
)
INSN_RE = re.compile(r"^\s*([0-9a-fA-F]+):\s+((?:[0-9a-fA-F]{2}\s+)+)\s*(.*)$")

REG_GROUPS = {
    "eax": {"eax", "ax", "al", "ah"},
    "ebx": {"ebx", "bx", "bl", "bh"},
    "ecx": {"ecx", "cx", "cl", "ch"},
    "edx": {"edx", "dx", "dl", "dh"},
    "esi": {"esi", "si"},
    "edi": {"edi", "di"},
}
REG_TO_CANON = {r: canon for canon, aliases in REG_GROUPS.items() for r in aliases}
REG_TOKEN_RE = re.compile(r"%([a-z0-9]+)")


def load_annotated_vas(module: str) -> set[int]:
    vas: set[int] = set()
    src_dir = ROOT / "decomp/src"
    if not src_dir.is_dir():
        return vas
    for p in src_dir.rglob("*.cpp"):
        for line in p.read_text(encoding="utf-8", errors="ignore").splitlines():
            m = FUNC_RE.match(line)
            if m and m.group(1) == module:
                vas.add(int(m.group(2), 16))
    return vas


def load_vtable_vas(module: str) -> set[int]:
    p = ROOT / "analysis" / module / "rtti.json"
    vas: set[int] = set()
    if not p.exists():
        return vas
    rtti = json.loads(p.read_text(encoding="utf-8"))
    image_base = 0x10000000 if module == "Game.dll" else 0x00400000
    for vt in rtti.get("vtables", []):
        for mrva in vt.get("method_rvas", vt.get("methods", [])):
            vas.add(image_base + int(mrva, 16))
    return vas


def load_tsv_funcs(module: str) -> list[tuple[int, str, int]]:
    p = ROOT / "analysis" / module / "functions.tsv"
    res: list[tuple[int, str, int]] = []
    with p.open(newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f, delimiter="\t"):
            res.append((int(row["address"], 16), row["name"], int(row["bytes"])))
    return res


def disasm_range(pe_path: Path, start: int, end: int) -> list[tuple[int, bytes, str]]:
    out = subprocess.check_output(
        [
            str(OBJDUMP),
            "-d",
            f"--start-address=0x{start:x}",
            f"--stop-address=0x{end:x}",
            str(pe_path),
        ],
        text=True,
        stderr=subprocess.DEVNULL,
    )
    insns: list[tuple[int, bytes, str]] = []
    for line in out.splitlines():
        m = INSN_RE.match(line)
        if not m:
            continue
        va = int(m.group(1), 16)
        raw = bytes.fromhex(m.group(2))
        text = m.group(3).strip()
        insns.append((va, raw, text))
    return insns


def _regs_in(text: str) -> set[str]:
    out: set[str] = set()
    for tok in REG_TOKEN_RE.findall(text):
        canon = REG_TO_CANON.get(tok)
        if canon:
            out.add(canon)
    return out


def _split_operands(ops: str) -> list[str]:
    # Split AT&T operands respecting parentheses like 0x4(%ecx,%eax,4)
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
    if ops[start:].strip():
        parts.append(ops[start:].strip())
    return parts


def classify_function(insns: list[tuple[int, bytes, str]], va: int, size: int) -> dict | None:
    if not insns:
        return None
    end_va = va + size

    # Must be a leaf (no call / external jmp / indirect jmp)
    ret_imm: int | None = None
    has_ret = False
    has_ebp = False
    has_x87 = False
    has_sse = False
    has_branch = False

    if (
        len(insns) >= 2
        and insns[0][2].startswith("pushl\t%ebp")
        and insns[1][2].startswith("movl\t%esp, %ebp")
    ):
        has_ebp = True

    read_before_write: set[str] = set()
    written: set[str] = set()
    max_stack_arg = 0

    for iv, raw, text in insns:
        if "\t" in text:
            mnem, ops_str = text.split("\t", 1)
        else:
            mnem, ops_str = text, ""
        mnem = mnem.strip()
        ops = _split_operands(ops_str)

        if mnem in ("int3", "nop"):
            continue
        if mnem in ("call", "calll", "callw", "lcall"):
            return None
        if mnem in ("jmp", "jmpl"):
            if ops and ops[0].startswith("*"):
                return None  # switch table / indirect tail jump
            if ops:
                try:
                    target = int(ops[0], 16)
                    if not (va <= target < end_va):
                        return None  # external tail jump
                except ValueError:
                    return None
        if mnem.startswith("j"):
            has_branch = True
            if ops and not ops[0].startswith("*"):
                try:
                    target = int(ops[0], 16)
                    if not (va <= target < end_va):
                        return None  # conditional jump leaving function
                except ValueError:
                    pass
        if mnem in ("ret", "retl"):
            has_ret = True
            if ops:
                try:
                    ret_imm = int(ops[0].lstrip("$"), 0)
                except ValueError:
                    ret_imm = 0
            elif ret_imm is None:
                ret_imm = 0
        if mnem.startswith(("f",)) and not mnem.startswith("fx"):
            has_x87 = True
        if "xmm" in ops_str:
            has_sse = True

        # Track stack-arg reads for cdecl hint
        for op in ops:
            sm = re.search(r"(0x[0-9a-fA-F]+|\d+)\(%esp\)", op)
            if sm and not has_ebp:
                off = int(sm.group(1), 0)
                if off > max_stack_arg:
                    max_stack_arg = off
            em = re.search(r"(0x[0-9a-fA-F]+|\d+)\(%ebp\)", op)
            if em and has_ebp:
                off = int(em.group(1), 0)
                if off >= 8 and off > max_stack_arg:
                    max_stack_arg = off

        # Conservative read-before-write analysis (stops at first branch to avoid CFG false positives)
        if not has_branch:
            if mnem.startswith("xor") and len(ops) == 2 and ops[0] == ops[1]:
                # xor reg, reg defines reg without reading it
                dst = _regs_in(ops[1])
                written.update(dst)
            elif mnem.startswith("sub") and len(ops) == 2 and ops[0] == ops[1]:
                dst = _regs_in(ops[1])
                written.update(dst)
            elif mnem.startswith(("mov", "lea", "movz", "movs", "set")) and len(ops) == 2:
                src_regs = _regs_in(ops[0])
                dst_is_mem = "(" in ops[1] or not ops[1].startswith("%")
                if dst_is_mem:
                    src_regs |= _regs_in(ops[1])
                for r in src_regs:
                    if r not in written:
                        read_before_write.add(r)
                if not dst_is_mem:
                    written.update(_regs_in(ops[1]))
            elif mnem == "pushl" and len(ops) == 1:
                for r in _regs_in(ops[0]):
                    if r not in written:
                        read_before_write.add(r)
            elif mnem == "popl" and len(ops) == 1:
                written.update(_regs_in(ops[0]))
            elif mnem in ("testl", "testb", "testw", "cmpl", "cmpb", "cmpw"):
                for op in ops:
                    for r in _regs_in(op):
                        if r not in written:
                            read_before_write.add(r)
            elif len(ops) == 2:
                for r in _regs_in(ops[0]) | _regs_in(ops[1]):
                    if r not in written:
                        read_before_write.add(r)
                dst_is_mem = "(" in ops[1] or not ops[1].startswith("%")
                if not dst_is_mem:
                    written.update(_regs_in(ops[1]))

    if not has_ret:
        return None

    # Filter out obvious LTCG custom-reg inputs (eax / esi / edi / ebx read before write)
    bad_inputs = read_before_write & {"eax", "esi", "edi", "ebx"}
    if bad_inputs:
        return None

    uses_ecx = "ecx" in read_before_write
    uses_edx = "edx" in read_before_write
    if uses_ecx and uses_edx:
        cc = "__fastcall?"
    elif uses_ecx:
        cc = f"__thiscall({ret_imm or 0})"
    elif ret_imm and ret_imm > 0:
        cc = f"__stdcall({ret_imm})"
    elif max_stack_arg > 0:
        cc = "__cdecl"
    else:
        cc = "__cdecl/__thiscall"

    return {
        "va": va,
        "size": size,
        "cc": cc,
        "ret": ret_imm or 0,
        "ebp": has_ebp,
        "x87": has_x87,
        "sse": has_sse,
    }


def main() -> None:
    ap = argparse.ArgumentParser(description="List clean, unmatched, non-vtable standard-ABI leaf functions.")
    ap.add_argument("--module", default="Game.dll", choices=["Game.dll", "SpinTires.exe"])
    ap.add_argument("--range", nargs=2, metavar=("START_VA", "END_VA"), required=True)
    ap.add_argument("--min-size", type=int, default=8)
    ap.add_argument("--max-size", type=int, default=260)
    ap.add_argument("--limit", type=int, default=80)
    ap.add_argument("--include-vtable", action="store_true")
    args = ap.parse_args()

    start_va = int(args.range[0], 0)
    end_va = int(args.range[1], 0)
    pe_path = ROOT / "Spintires" / args.module

    annotated = load_annotated_vas(args.module)
    vtables = set() if args.include_vtable else load_vtable_vas(args.module)
    funcs = [
        (va, name, sz)
        for va, name, sz in load_tsv_funcs(args.module)
        if start_va <= va < end_va
        and args.min_size <= sz <= args.max_size
        and va not in annotated
        and va not in vtables
    ]
    if not funcs:
        print("No candidate functions in range.")
        return

    dis_start = min(va for va, _, _ in funcs)
    dis_end = max(va + sz for va, _, sz in funcs)
    all_insns = disasm_range(pe_path, dis_start, dis_end)

    # Index instructions by VA slice using a linear pointer
    idx = 0
    n_insns = len(all_insns)
    hits: list[dict] = []
    for va, name, sz in sorted(funcs):
        f_end = va + sz
        while idx < n_insns and all_insns[idx][0] < va:
            idx += 1
        j = idx
        finsns: list[tuple[int, bytes, str]] = []
        while j < n_insns and all_insns[j][0] < f_end:
            finsns.append(all_insns[j])
            j += 1
        info = classify_function(finsns, va, sz)
        if info is not None:
            info["name"] = name
            hits.append(info)

    tot_bytes = sum(h["size"] for h in hits)
    print(
        f"=== {args.module} clean ABI leaves in 0x{start_va:08x}..0x{end_va:08x}: "
        f"{len(hits)} functions, {tot_bytes:,} B ==="
    )
    print(f"{'VA':10s}  {'Size':>5s}  {'CC':18s}  {'EBP':3s}  {'FP':4s}  Name")
    for h in hits[: args.limit]:
        fp = "x87" if h["x87"] else ("sse" if h["sse"] else "-")
        ebp = "yes" if h["ebp"] else "no"
        print(f"0x{h['va']:08x}  {h['size']:4d}B  {h['cc']:18s}  {ebp:3s}  {fp:4s}  {h['name']}")
    if len(hits) > args.limit:
        print(f"... ({len(hits) - args.limit} more; use --limit to show all)")


if __name__ == "__main__":
    main()
