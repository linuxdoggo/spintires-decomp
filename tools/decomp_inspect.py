#!/usr/bin/env python3
"""Inspect Game.dll / SpinTires.exe functions and vtables with IAT and RTTI annotations."""
from __future__ import annotations

import argparse
import csv
import json
import re
import struct
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJDUMP = ROOT / ".tools/llvm-mingw/bin/llvm-objdump"


class PEInfo:
    def __init__(self, path: Path) -> None:
        self.path = path
        self.data = path.read_bytes()
        e_lfanew = struct.unpack_from("<I", self.data, 0x3C)[0]
        nsec = struct.unpack_from("<H", self.data, e_lfanew + 6)[0]
        opt_size = struct.unpack_from("<H", self.data, e_lfanew + 20)[0]
        self.image_base = struct.unpack_from("<I", self.data, e_lfanew + 24 + 28)[0]
        self.sections = []
        for i in range(nsec):
            raw = self.data[e_lfanew + 24 + opt_size + i * 40 : e_lfanew + 24 + opt_size + (i + 1) * 40]
            name = raw[:8].rstrip(b"\x00").decode("latin1")
            vsz, va, rsz, rptr = struct.unpack_from("<IIII", raw, 8)
            self.sections.append((name, va, vsz, rptr, rsz))
        self.iat = self._parse_iat(e_lfanew)

    def rva_to_off(self, rva: int) -> int | None:
        for _, va, vsz, rptr, rsz in self.sections:
            if va <= rva < va + max(vsz, rsz):
                return rptr + (rva - va)
        return None

    def _parse_iat(self, e_lfanew: int) -> dict[int, tuple[str, str]]:
        iat: dict[int, tuple[str, str]] = {}
        imp_rva, imp_sz = struct.unpack_from("<II", self.data, e_lfanew + 24 + 96 + 8)
        if not imp_rva or not imp_sz:
            return iat
        off = self.rva_to_off(imp_rva)
        if off is None:
            return iat
        while True:
            oft, _, _, name_rva, ft = struct.unpack_from("<IIIII", self.data, off)
            if oft == 0 and name_rva == 0:
                break
            name_off = self.rva_to_off(name_rva)
            dll = self.data[name_off:].split(b"\x00", 1)[0].decode("latin1")
            thunk_rva = oft or ft
            idx = 0
            while True:
                toff = self.rva_to_off(thunk_rva + idx * 4)
                val = struct.unpack_from("<I", self.data, toff)[0]
                if val == 0:
                    break
                if val & 0x80000000:
                    sym = f"ord_{val & 0xFFFF}"
                else:
                    soff = self.rva_to_off(val)
                    sym = self.data[soff + 2 :].split(b"\x00", 1)[0].decode("latin1")
                iat[self.image_base + ft + idx * 4] = (dll, sym)
                idx += 1
            off += 20
        return iat


def load_tsv(module: str) -> dict[int, dict]:
    p = ROOT / "analysis" / module / "functions.tsv"
    res = {}
    if not p.exists():
        return res
    with p.open(newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f, delimiter="\t"):
            res[int(row["address"], 16)] = row
    return res


def disasm_func(pe: PEInfo, tsv: dict[int, dict], addr: int, size: int | None = None) -> None:
    row = tsv.get(addr)
    if size is None:
        size = int(row["bytes"]) if row else 0x80
    name = row["name"] if row else f"sub_{addr:08x}"
    print(f"=== {pe.path.name} 0x{addr:08x} ({name}, {size} bytes) ===")
    out = subprocess.check_output(
        [str(OBJDUMP), "-d", f"--start-address=0x{addr:x}", f"--stop-address=0x{addr + size:x}", str(pe.path)],
        text=True,
    )
    iat_re = re.compile(r"\*(0x[0-9a-fA-F]+)")
    call_re = re.compile(r"\b(?:calll|jmpl)\s+(0x[0-9a-fA-F]+)")
    for line in out.splitlines():
        if not re.match(r"^\s*[0-9a-f]+:", line):
            continue
        notes = []
        m = iat_re.search(line)
        if m:
            target = int(m.group(1), 16)
            if target in pe.iat:
                dll, sym = pe.iat[target]
                notes.append(f"{dll}!{sym}")
        m2 = call_re.search(line)
        if m2:
            target = int(m2.group(1), 16)
            if target in tsv:
                notes.append(f"{tsv[target]['name']} ({tsv[target]['bytes']}B)")
        suffix = f"  ; {', '.join(notes)}" if notes else ""
        print(line + suffix)


def show_vtable(module: str, pe: PEInfo, tsv: dict[int, dict], class_filter: str) -> None:
    rtti = json.loads((ROOT / "analysis" / module / "rtti.json").read_text(encoding="utf-8"))
    for vt in rtti["vtables"]:
        tname = vt.get("type_name") or vt.get("type") or vt.get("name") or ""
        if class_filter.lower() not in tname.lower():
            continue
        print(f"Vtable {tname} @ RVA {vt['vtable_rva']} ({vt['slot_count']} slots):")
        for i, m in enumerate(vt.get("method_rvas", vt.get("methods", []))):
            va = pe.image_base + int(m, 16)
            row = tsv.get(va)
            info = f"{row['name']} ({row['bytes']}B)" if row else "?"
            print(f"  [{i:2d}] +0x{i*4:02x} -> 0x{va:08x}  {info}")


def main() -> None:
    ap = argparse.ArgumentParser(description="Inspect Spintires PE functions and RTTI vtables.")
    ap.add_argument("--module", default="Game.dll", choices=["Game.dll", "SpinTires.exe"])
    ap.add_argument("--vtable", help="Filter RTTI class name to display vtable")
    ap.add_argument("--func", help="Function VA (hex) to disassemble")
    ap.add_argument("--size", type=int, help="Optional explicit byte size")
    args = ap.parse_args()

    pe = PEInfo(ROOT / "Spintires" / args.module)
    tsv = load_tsv(args.module)

    if args.vtable:
        show_vtable(args.module, pe, tsv, args.vtable)
    if args.func:
        disasm_func(pe, tsv, int(args.func, 16), args.size)


if __name__ == "__main__":
    main()
