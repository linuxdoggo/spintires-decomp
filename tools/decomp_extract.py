#!/usr/bin/env python3
"""Extract functions from Spintires PE binaries into 32-bit x86 COFF .obj files for objdiff.

Each function is emitted into its own `.text` section (matching MSVC `/Gy` function-level
linking) so `objdiff` sees exact function boundaries without trailing `int3` padding bleed.
"""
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

IMAGE_FILE_MACHINE_I386 = 0x014C
IMAGE_SCN_CNT_CODE = 0x00000020
IMAGE_SCN_ALIGN_16BYTES = 0x00500000
IMAGE_SCN_MEM_EXECUTE = 0x20000000
IMAGE_SCN_MEM_READ = 0x40000000
TEXT_FLAGS = IMAGE_SCN_CNT_CODE | IMAGE_SCN_ALIGN_16BYTES | IMAGE_SCN_MEM_EXECUTE | IMAGE_SCN_MEM_READ
IMAGE_SYM_UNDEFINED = 0
IMAGE_SYM_CLASS_EXTERNAL = 2
IMAGE_SYM_DTYPE_NULL = 0x00
IMAGE_SYM_DTYPE_FUNCTION = 0x20

IMAGE_REL_I386_DIR32 = 0x0006
IMAGE_REL_I386_DIR32NB = 0x0007
IMAGE_REL_I386_SECREL = 0x000B
IMAGE_REL_I386_REL32 = 0x0014

IMAGE_REL_BASED_HIGHLOW = 3

RELOC_TYPE_MAP = {
    "DIR32": IMAGE_REL_I386_DIR32,
    "DIR32NB": IMAGE_REL_I386_DIR32NB,
    "SECREL": IMAGE_REL_I386_SECREL,
    "REL32": IMAGE_REL_I386_REL32,
    "IMAGE_REL_I386_DIR32": IMAGE_REL_I386_DIR32,
    "IMAGE_REL_I386_DIR32NB": IMAGE_REL_I386_DIR32NB,
    "IMAGE_REL_I386_SECREL": IMAGE_REL_I386_SECREL,
    "IMAGE_REL_I386_REL32": IMAGE_REL_I386_REL32,
}

OBJDUMP_INSN_RE = re.compile(r"^\s*([0-9a-fA-F]+):\s+((?:[0-9a-fA-F]{2}\s+)+)")


def parse_reloc_type(value: int | str) -> int:
    if isinstance(value, int):
        return value
    s = value.strip()
    upper = s.upper()
    if upper in RELOC_TYPE_MAP:
        return RELOC_TYPE_MAP[upper]
    return int(s, 0)


def parse_int_value(value: int | str) -> int:
    if isinstance(value, int):
        return value
    return int(value.strip().lstrip("+"), 0)


class PEImage:
    def __init__(self, path: Path) -> None:
        self.path = path
        self.data = path.read_bytes()
        e_lfanew = struct.unpack_from("<I", self.data, 0x3C)[0]
        if self.data[e_lfanew : e_lfanew + 4] != b"PE\x00\x00":
            raise ValueError(f"Not a PE file: {path}")
        machine, nsec = struct.unpack_from("<HH", self.data, e_lfanew + 4)
        if machine != IMAGE_FILE_MACHINE_I386:
            raise ValueError(f"Expected x86 PE32, got machine 0x{machine:x}")
        opt_size = struct.unpack_from("<H", self.data, e_lfanew + 20)[0]
        self.image_base = struct.unpack_from("<I", self.data, e_lfanew + 24 + 28)[0]
        self.sections = []
        sec_off = e_lfanew + 24 + opt_size
        for i in range(nsec):
            raw = self.data[sec_off + i * 40 : sec_off + (i + 1) * 40]
            name = raw[:8].rstrip(b"\x00").decode("latin1")
            vsize, vaddr, rsize, rptr = struct.unpack_from("<IIII", raw, 8)
            self.sections.append((name, vaddr, vsize, rptr, rsize))
        self.iat = self._parse_iat(e_lfanew)
        self.base_relocs = self._parse_base_relocs(e_lfanew)

    def va_to_offset(self, va: int) -> int:
        rva = va - self.image_base if va >= self.image_base else va
        for _, vaddr, vsize, rptr, rsize in self.sections:
            span = max(vsize, rsize)
            if vaddr <= rva < vaddr + span:
                return rptr + (rva - vaddr)
        raise ValueError(f"Address 0x{va:08x} (RVA 0x{rva:08x}) not in any PE section")

    def rva_to_offset_opt(self, rva: int) -> int | None:
        for _, vaddr, vsize, rptr, rsize in self.sections:
            span = max(vsize, rsize)
            if vaddr <= rva < vaddr + span:
                return rptr + (rva - vaddr)
        return None

    def read_va(self, va: int, size: int) -> bytes:
        off = self.va_to_offset(va)
        return self.data[off : off + size]

    def _parse_iat(self, e_lfanew: int) -> dict[int, tuple[str, str]]:
        iat: dict[int, tuple[str, str]] = {}
        imp_rva, imp_sz = struct.unpack_from("<II", self.data, e_lfanew + 24 + 96 + 8)
        if not imp_rva or not imp_sz:
            return iat
        off = self.rva_to_offset_opt(imp_rva)
        if off is None:
            return iat
        while True:
            oft, _, _, name_rva, ft = struct.unpack_from("<IIIII", self.data, off)
            if oft == 0 and name_rva == 0:
                break
            name_off = self.rva_to_offset_opt(name_rva)
            if name_off is None:
                break
            dll = self.data[name_off:].split(b"\x00", 1)[0].decode("latin1")
            thunk_rva = oft or ft
            idx = 0
            while True:
                toff = self.rva_to_offset_opt(thunk_rva + idx * 4)
                if toff is None:
                    break
                val = struct.unpack_from("<I", self.data, toff)[0]
                if val == 0:
                    break
                if val & 0x80000000:
                    sym = f"ord_{val & 0xFFFF}"
                else:
                    soff = self.rva_to_offset_opt(val)
                    if soff is None:
                        idx += 1
                        continue
                    sym = self.data[soff + 2 :].split(b"\x00", 1)[0].decode("latin1")
                iat[self.image_base + ft + idx * 4] = (dll, sym)
                idx += 1
            off += 20
        return iat

    def _parse_base_relocs(self, e_lfanew: int) -> set[int]:
        relocs: set[int] = set()
        rel_rva, rel_sz = struct.unpack_from("<II", self.data, e_lfanew + 24 + 96 + 5 * 8)
        if not rel_rva or not rel_sz:
            return relocs
        off = self.rva_to_offset_opt(rel_rva)
        if off is None:
            return relocs
        end = off + rel_sz
        while off + 8 <= end:
            page_rva, blk_sz = struct.unpack_from("<II", self.data, off)
            if blk_sz < 8:
                break
            count = (blk_sz - 8) // 2
            for j in range(count):
                entry = struct.unpack_from("<H", self.data, off + 8 + j * 2)[0]
                rtype = entry >> 12
                disp = entry & 0x0FFF
                if rtype == IMAGE_REL_BASED_HIGHLOW:
                    relocs.add(self.image_base + page_rva + disp)
            off += blk_sz
        return relocs


def load_functions_tsv(module: str) -> dict[int, tuple[str, int]]:
    tsv = ROOT / "analysis" / module / "functions.tsv"
    result: dict[int, tuple[str, int]] = {}
    if not tsv.exists():
        return result
    with tsv.open(newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f, delimiter="\t")
        for row in reader:
            addr = int(row["address"], 16)
            result[addr] = (row["name"], int(row["bytes"]))
    return result


def _disasm_insns(pe_path: Path, addr: int, size: int) -> list[tuple[int, bytes]]:
    """Return [(offset_in_func, raw_bytes), ...] using llvm-objdump for exact boundaries."""
    if not OBJDUMP.exists():
        return []
    out = subprocess.check_output(
        [
            str(OBJDUMP),
            "-d",
            f"--start-address=0x{addr:x}",
            f"--stop-address=0x{addr + size:x}",
            str(pe_path),
        ],
        text=True,
        stderr=subprocess.DEVNULL,
    )
    insns: list[tuple[int, bytes]] = []
    for line in out.splitlines():
        m = OBJDUMP_INSN_RE.match(line)
        if not m:
            continue
        insn_va = int(m.group(1), 16)
        raw = bytes.fromhex(m.group(2))
        if addr <= insn_va < addr + size:
            insns.append((insn_va - addr, raw))
    return insns


def _resolve_va_symbol(
    target_va: int,
    pe: PEImage,
    unit_addr_to_sym: dict[int, str],
    tsv_funcs: dict[int, tuple[str, int]],
) -> tuple[str, bool]:
    """Return (symbol_name, is_function) for a target VA."""
    if target_va in pe.iat:
        _, sym = pe.iat[target_va]
        return (f"__imp__{sym}", False)
    if target_va in unit_addr_to_sym:
        return (unit_addr_to_sym[target_va], True)
    if target_va in tsv_funcs:
        return (tsv_funcs[target_va][0], True)
    return (f"dat_{target_va:08x}", False)


def _collect_func_relocs(
    pe: PEImage,
    addr: int,
    code: bytearray,
    unit_addr_to_sym: dict[int, str],
    tsv_funcs: dict[int, tuple[str, int]],
    explicit_relocs: list[dict] | None,
    auto_relocs: bool,
) -> list[tuple[int, int, str]]:
    """Detect and apply COFF relocations for one function. Returns [(off, rtype, sym), ...]."""
    size = len(code)
    func_end = addr + size
    # Map offset -> (rtype, sym, addend)
    reloc_map: dict[int, tuple[int, str, int]] = {}

    if auto_relocs:
        insns = _disasm_insns(pe.path, addr, size)
        for off, raw in insns:
            # ff 15 <imm32> (call [IAT]) / ff 25 <imm32> (jmp [IAT])
            if len(raw) == 6 and raw[0] == 0xFF and raw[1] in (0x15, 0x25):
                op_off = off + 2
                if op_off + 4 <= size:
                    target_va = struct.unpack_from("<I", code, op_off)[0]
                    if target_va in pe.iat:
                        _, sym = pe.iat[target_va]
                        reloc_map[op_off] = (IMAGE_REL_I386_DIR32, f"__imp__{sym}", 0)
            # e8 <rel32> (call) / e9 <rel32> (jmp)
            elif len(raw) == 5 and raw[0] in (0xE8, 0xE9):
                op_off = off + 1
                if op_off + 4 <= size:
                    disp = struct.unpack_from("<i", code, op_off)[0]
                    target_va = (addr + off + 5 + disp) & 0xFFFFFFFF
                    if not (addr <= target_va < func_end):
                        sym = unit_addr_to_sym.get(target_va)
                        if sym is None and target_va in tsv_funcs:
                            sym = tsv_funcs[target_va][0]
                        if sym is None:
                            sym = f"sub_{target_va:08x}"
                        reloc_map[op_off] = (IMAGE_REL_I386_REL32, sym, 0)
            # 0f 80..8f <rel32> (near conditional jump leaving function)
            elif len(raw) == 6 and raw[0] == 0x0F and 0x80 <= raw[1] <= 0x8F:
                op_off = off + 2
                if op_off + 4 <= size:
                    disp = struct.unpack_from("<i", code, op_off)[0]
                    target_va = (addr + off + 6 + disp) & 0xFFFFFFFF
                    if not (addr <= target_va < func_end):
                        sym = unit_addr_to_sym.get(target_va)
                        if sym is None and target_va in tsv_funcs:
                            sym = tsv_funcs[target_va][0]
                        if sym is None:
                            sym = f"sub_{target_va:08x}"
                        reloc_map[op_off] = (IMAGE_REL_I386_REL32, sym, 0)

        # Any remaining PE base relocation (IMAGE_REL_BASED_HIGHLOW) inside the function
        # covers vtable stores, float/double constants, string literals, globals, jump tables.
        for r_va in pe.base_relocs:
            if addr <= r_va <= func_end - 4:
                op_off = r_va - addr
                if op_off in reloc_map:
                    continue
                target_va = struct.unpack_from("<I", code, op_off)[0]
                sym, _ = _resolve_va_symbol(target_va, pe, unit_addr_to_sym, tsv_funcs)
                reloc_map[op_off] = (IMAGE_REL_I386_DIR32, sym, 0)

    # Apply explicit overrides last (can replace auto-detected symbol or add new reloc).
    if explicit_relocs:
        for r in explicit_relocs:
            op_off = parse_int_value(r["offset"])
            if not (0 <= op_off <= size - 4):
                raise ValueError(
                    f"Relocation offset 0x{op_off:x} out of range for function 0x{addr:08x} (size {size})"
                )
            rtype = parse_reloc_type(r["type"])
            sym = r["symbol"]
            addend = parse_int_value(r.get("addend", 0)) if r.get("addend") is not None else 0
            reloc_map[op_off] = (rtype, sym, addend)

    result: list[tuple[int, int, str]] = []
    for op_off in sorted(reloc_map):
        rtype, sym, addend = reloc_map[op_off]
        # Zero operand bytes (or write explicit addend) so objdiff doesn't treat the original VA as an addend.
        struct.pack_into("<i", code, op_off, addend)
        result.append((op_off, rtype, sym))
    return result


def build_coff_obj(
    functions: list[tuple[str, bytes]],
    relocs_by_func: list[list[tuple[int, int, str]]] | None = None,
) -> bytes:
    """Emit a valid 32-bit x86 COFF object file with one .text section per function and optional relocs."""
    n_sec = len(functions)
    if relocs_by_func is None:
        relocs_by_func = [[] for _ in range(n_sec)]
    elif len(relocs_by_func) != n_sec:
        raise ValueError("relocs_by_func length must match functions length")

    header_size = 20
    sec_headers_size = 40 * n_sec
    raw_offset = header_size + sec_headers_size

    sec_headers = bytearray()
    sec_payloads = bytearray()
    symbols = bytearray()
    strtab = bytearray(4)  # first 4 bytes = total string table size

    def add_string(s: str) -> int:
        encoded = s.encode("utf-8") + b"\x00"
        off = len(strtab)
        strtab.extend(encoded)
        return off

    def encode_sym_name(s: str) -> bytes:
        raw_name = s.encode("utf-8")
        if len(raw_name) <= 8:
            return raw_name.ljust(8, b"\x00")
        return struct.pack("<II", 0, add_string(s))

    # First pass: defined function symbols (indices 0..n_sec-1)
    sym_index_by_name: dict[str, int] = {}
    for idx, (sym_name, _) in enumerate(functions):
        sym_index_by_name.setdefault(sym_name, idx)
        symbols.extend(
            struct.pack(
                "<8sIhHBB",
                encode_sym_name(sym_name),
                0,                         # Value (offset within section)
                idx + 1,                   # SectionNumber (1-based)
                IMAGE_SYM_DTYPE_FUNCTION,  # Type
                IMAGE_SYM_CLASS_EXTERNAL,  # StorageClass
                0,                         # NumberOfAuxSymbols
            )
        )

    # Second pass: collect undefined external symbols referenced by relocations
    ext_symbols: list[tuple[str, int]] = []  # (name, coff_type)
    ext_seen: dict[str, int] = {}
    for func_relocs in relocs_by_func:
        for _, rtype, rsym in func_relocs:
            if rsym in sym_index_by_name:
                continue
            if rsym not in ext_seen:
                sym_idx = len(functions) + len(ext_symbols)
                sym_index_by_name[rsym] = sym_idx
                ext_seen[rsym] = len(ext_symbols)
                sym_type = IMAGE_SYM_DTYPE_FUNCTION if rtype == IMAGE_REL_I386_REL32 else IMAGE_SYM_DTYPE_NULL
                ext_symbols.append((rsym, sym_type))
            elif rtype == IMAGE_REL_I386_REL32:
                pos = ext_seen[rsym]
                ext_symbols[pos] = (rsym, IMAGE_SYM_DTYPE_FUNCTION)

    for rsym, sym_type in ext_symbols:
        symbols.extend(
            struct.pack(
                "<8sIhHBB",
                encode_sym_name(rsym),
                0,                         # Value
                IMAGE_SYM_UNDEFINED,       # SectionNumber (0 = external/undefined)
                sym_type,                  # Type
                IMAGE_SYM_CLASS_EXTERNAL,  # StorageClass
                0,                         # NumberOfAuxSymbols
            )
        )

    # Emit section data and relocation tables
    for (sym_name, code), func_relocs in zip(functions, relocs_by_func):
        while (raw_offset + len(sec_payloads)) % 4 != 0:
            sec_payloads.append(0)
        ptr_raw = raw_offset + len(sec_payloads)
        sec_payloads.extend(code)

        if func_relocs:
            ptr_rel = raw_offset + len(sec_payloads)
            for op_off, rtype, rsym in func_relocs:
                sec_payloads.extend(struct.pack("<IIH", op_off, sym_index_by_name[rsym], rtype))
            n_rel = len(func_relocs)
        else:
            ptr_rel = 0
            n_rel = 0

        sec_headers.extend(
            struct.pack(
                "<8sIIIIIIHHI",
                b".text\x00\x00\x00",
                0,              # VirtualSize (0 in COFF .obj)
                0,              # VirtualAddress
                len(code),      # SizeOfRawData
                ptr_raw,        # PointerToRawData
                ptr_rel,        # PointerToRelocations
                0,              # PointerToLinenumbers
                n_rel,          # NumberOfRelocations
                0,              # NumberOfLinenumbers
                TEXT_FLAGS,     # Characteristics
            )
        )

    total_symbols = len(functions) + len(ext_symbols)
    symtab_offset = raw_offset + len(sec_payloads)
    struct.pack_into("<I", strtab, 0, len(strtab))

    coff_header = struct.pack(
        "<HHIIIHH",
        IMAGE_FILE_MACHINE_I386,
        n_sec,
        0,              # TimeDateStamp
        symtab_offset,
        total_symbols,
        0,              # SizeOfOptionalHeader
        0,              # Characteristics
    )
    return bytes(coff_header + sec_headers + sec_payloads + symbols + strtab)


def extract_unit(module: str, entries: list[dict], out_path: Path, *, auto_relocs: bool = True) -> None:
    pe = PEImage(ROOT / "Spintires" / module)
    tsv_funcs = load_functions_tsv(module)
    unit_addr_to_sym: dict[int, str] = {}
    for entry in entries:
        addr = int(entry["address"], 16) if isinstance(entry["address"], str) else int(entry["address"])
        unit_addr_to_sym[addr] = entry["symbol"]

    extracted: list[tuple[str, bytes]] = []
    relocs_by_func: list[list[tuple[int, int, str]]] = []
    for entry in entries:
        addr = int(entry["address"], 16) if isinstance(entry["address"], str) else int(entry["address"])
        symbol = entry["symbol"]
        size = entry.get("size")
        if size is None:
            if addr not in tsv_funcs:
                raise KeyError(f"Function 0x{addr:08x} not found in analysis/{module}/functions.tsv; specify explicit size")
            size = tsv_funcs[addr][1]
        code = bytearray(pe.read_va(addr, int(size)))
        func_relocs = _collect_func_relocs(
            pe=pe,
            addr=addr,
            code=code,
            unit_addr_to_sym=unit_addr_to_sym,
            tsv_funcs=tsv_funcs,
            explicit_relocs=entry.get("relocs"),
            auto_relocs=auto_relocs,
        )
        extracted.append((symbol, bytes(code)))
        relocs_by_func.append(func_relocs)

    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_bytes(build_coff_obj(extracted, relocs_by_func))


def main() -> None:
    ap = argparse.ArgumentParser(description="Extract PE functions into a COFF .obj for objdiff.")
    ap.add_argument("--module", required=True, choices=["Game.dll", "SpinTires.exe"])
    ap.add_argument("--spec", required=True, help="JSON list of {address, symbol, [size], [relocs]} entries")
    ap.add_argument("-o", "--output", required=True, type=Path)
    ap.add_argument("--no-auto-relocs", action="store_true", help="Disable automatic IAT/call/PE reloc extraction")
    args = ap.parse_args()

    entries = json.loads(args.spec) if args.spec.lstrip().startswith("[") else json.loads(Path(args.spec).read_text())
    extract_unit(args.module, entries, args.output, auto_relocs=not args.no_auto_relocs)
    print(f"Wrote {len(entries)} function(s) to {args.output}")


if __name__ == "__main__":
    main()
