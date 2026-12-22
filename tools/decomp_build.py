#!/usr/bin/env python3
"""Build, diff, and report matching decompilation units for Spintires.

Supports:
  1. Exact MSVC 9.0 SP1 (`cl.exe` 15.00.30729.01) via `.tools/decomp/wibo` when placed in
     `.tools/msvc9/` (or `$MSVC9_DIR`).
  2. Automatic fallback to `.tools/llvm-mingw/bin/clang++ --target=i386-pc-windows-msvc`
     so the objdiff workflow works out of the box on Linux before MSVC 9.0 is added.
"""
from __future__ import annotations

import argparse
import csv
import json
import os
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DECOMP_DIR = ROOT / "decomp"
BUILD_DIR = DECOMP_DIR / "build"
OBJDIFF_CLI = ROOT / ".tools/decomp/objdiff-cli"
WIBO = ROOT / ".tools/decomp/wibo"
CLANG_CXX = ROOT / ".tools/llvm-mingw/bin/clang++"

# Matches comments like:
#   // FUNCTION: Game.dll 0x1000fe90 ?OnFocusIn@CDXUTControl@@UAEXXZ
#   // FUNCTION: Game.dll 0x1000fe90 ?OnFocusIn@CDXUTControl@@UAEXXZ size=5
FUNC_RE = re.compile(
    r"^\s*//\s*FUNCTION:\s*(Game\.dll|SpinTires\.exe)\s+(0x[0-9a-fA-F]+)\s+(\S+)(?:\s+size=(\d+))?\s*$"
)
# Optional relocation override attached to the preceding FUNCTION:
#   // RELOC: 0x1b DIR32 __imp__SetRect@20
#   // RELOC: +0x05 REL32 ?Foo@@YAXXZ addend=0
RELOC_RE = re.compile(
    r"^\s*//\s*RELOC:\s*\+?(0x[0-9a-fA-F]+|\d+)\s+"
    r"(DIR32|REL32|DIR32NB|SECREL|0x[0-9a-fA-F]+|\d+)\s+"
    r"(\S+)(?:\s+addend=(-?(?:0x[0-9a-fA-F]+|\d+)))?\s*$"
)


def detect_compiler() -> tuple[str, Path]:
    msvc_root = Path(os.environ.get("MSVC9_DIR", str(ROOT / ".tools/msvc9")))
    cl_candidates = [
        msvc_root / "bin/cl.exe",
        msvc_root / "VC/bin/cl.exe",
    ]
    for cl in cl_candidates:
        if cl.exists():
            return ("msvc9", cl)
    if CLANG_CXX.exists():
        return ("clang-msvc", CLANG_CXX)
    raise FileNotFoundError(
        "No compiler found. Place MSVC 9.0 in .tools/msvc9/ or run python3 tools/bootstrap.py."
    )


def parse_annotations(src_path: Path, expected_module: str) -> list[dict]:
    entries: list[dict] = []
    for lineno, line in enumerate(src_path.read_text(encoding="utf-8").splitlines(), start=1):
        m = FUNC_RE.match(line)
        if m:
            mod, addr, sym, size_str = m.groups()
            if mod != expected_module:
                raise ValueError(f"{src_path}:{lineno}: annotation module {mod} != unit module {expected_module}")
            entry: dict = {"address": addr, "symbol": sym}
            if size_str is not None:
                entry["size"] = int(size_str)
            entries.append(entry)
            continue
        rm = RELOC_RE.match(line)
        if rm:
            if not entries:
                raise ValueError(f"{src_path}:{lineno}: // RELOC: appears before any // FUNCTION:")
            off_s, rtype_s, rsym, addend_s = rm.groups()
            rel: dict = {"offset": off_s, "type": rtype_s, "symbol": rsym}
            if addend_s is not None:
                rel["addend"] = int(addend_s, 0)
            entries[-1].setdefault("relocs", []).append(rel)
    return entries


def _to_win_path(p: Path) -> str:
    return "Z:" + str(p.resolve()).replace("/", "\\")


def _build_msvc9_env(compiler_path: Path, inc_dir: Path) -> tuple[dict[str, str], list[str]]:
    vc_dir = compiler_path.parent.parent
    msvc_root = vc_dir.parent if vc_dir.name.lower() == "vc" else vc_dir

    path_candidates = [
        compiler_path.parent,
        msvc_root / "Common7/IDE",
        vc_dir / "Common7/IDE",
        vc_dir / "bin",
    ]
    inc_candidates = [
        inc_dir,
        vc_dir / "include",
        msvc_root / "include",
        msvc_root / "WinSDK/Include",
        vc_dir / "PlatformSDK/Include",
    ]
    lib_candidates = [
        vc_dir / "lib",
        msvc_root / "lib",
        msvc_root / "WinSDK/Lib",
        vc_dir / "PlatformSDK/Lib",
    ]

    def dedup_existing(paths: list[Path]) -> list[str]:
        seen: set[str] = set()
        out: list[str] = []
        for p in paths:
            if p.is_dir():
                wp = _to_win_path(p)
                if wp.lower() not in seen:
                    seen.add(wp.lower())
                    out.append(wp)
        return out

    env = dict(os.environ)
    win_paths = dedup_existing(path_candidates)
    if win_paths:
        env["PATH"] = ";".join(win_paths)
    env["INCLUDE"] = ";".join(dedup_existing(inc_candidates))
    libs = dedup_existing(lib_candidates)
    if libs:
        env["LIB"] = ";".join(libs)
    return env, []


def compile_unit(
    compiler_kind: str,
    compiler_path: Path,
    src_path: Path,
    out_obj: Path,
    extra_flags: list[str],
    *,
    no_sse2: bool = False,
    base_flags: list[str] | None = None,
) -> None:
    out_obj.parent.mkdir(parents=True, exist_ok=True)
    inc_dir = DECOMP_DIR / "include"
    if compiler_kind == "msvc9":
        env, _ = _build_msvc9_env(compiler_path, inc_dir)
        # Use relative paths from DECOMP_DIR so spaces in the workspace root path cannot break cl.exe under wibo.
        rel_inc = os.path.relpath(inc_dir, DECOMP_DIR).replace("/", "\\")
        rel_out = os.path.relpath(out_obj, DECOMP_DIR).replace("/", "\\")
        rel_src = os.path.relpath(src_path, DECOMP_DIR).replace("/", "\\")
        if base_flags is not None:
            core_flags = list(base_flags)
        else:
            core_flags = [
                "/nologo",
                "/c",
                "/O2",
                "/Oi",
                "/Gy",
                "/GR",
                "/EHsc",
                "/MD",
                *([] if no_sse2 else ["/arch:SSE2"]),
                "/fp:fast",
            ]
        cmd = [
            str(WIBO),
            str(compiler_path),
            *core_flags,
            f"/I{rel_inc}",
            *extra_flags,
            f"/Fo{rel_out}",
            rel_src,
        ]
        subprocess.run(cmd, env=env, cwd=DECOMP_DIR, check=True)
    else:
        if base_flags is not None:
            core_flags = list(base_flags)
        else:
            core_flags = [
                "--target=i386-pc-windows-msvc",
                "-c",
                "-O2",
                "-ffunction-sections",
                *([] if no_sse2 else ["-msse2"]),
                "-fno-exceptions",
                "-fno-rtti",
                "-Wno-invalid-offsetof",
            ]
        cmd = [
            str(compiler_path),
            *core_flags,
            f"-I{inc_dir}",
            *extra_flags,
            "-o",
            str(out_obj),
            str(src_path),
        ]
        subprocess.run(cmd, check=True)


def write_objdiff_config(units_meta: list[dict], out_path: Path | None = None) -> None:
    if out_path is None:
        out_path = DECOMP_DIR / "objdiff.json"
    cfg = {
        "$schema": "https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json",
        "min_version": "2.0.0",
        "custom_make": "python3",
        "custom_args": [str(ROOT / "tools/decomp_build.py"), "--no-report"],
        "build_target": False,
        "build_base": True,
        "watch_patterns": ["src/**/*.cpp", "include/**/*.h", "units.json", "units.d/*.json"],
        "units": units_meta,
    }
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(json.dumps(cfg, indent=2) + "\n", encoding="utf-8")


def run_report(proj_dir: Path | None = None, out_json: Path | None = None) -> dict:
    if proj_dir is None:
        proj_dir = DECOMP_DIR
    if out_json is None:
        out_json = BUILD_DIR / "report.json"
    out_json.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(
        [str(OBJDIFF_CLI), "report", "generate", "-p", str(proj_dir), "-o", str(out_json)],
        check=True,
    )
    return json.loads(out_json.read_text(encoding="utf-8"))


def _get_module_totals(module: str) -> tuple[int | None, int | None, int | None]:
    """Return (tsv_func_count, tsv_total_bytes, pe_text_vsize) for a module."""
    tsv_funcs: int | None = None
    tsv_bytes: int | None = None
    tsv_path = ROOT / "analysis" / module / "functions.tsv"
    if tsv_path.exists():
        count = 0
        total = 0
        with tsv_path.open(newline="", encoding="utf-8") as f:
            for row in csv.DictReader(f, delimiter="\t"):
                count += 1
                total += int(row["bytes"])
        tsv_funcs, tsv_bytes = count, total

    text_vsize: int | None = None
    pe_path = ROOT / "Spintires" / module
    if pe_path.exists():
        data = pe_path.read_bytes()
        e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
        if data[e_lfanew : e_lfanew + 4] == b"PE\x00\x00":
            nsec = struct.unpack_from("<H", data, e_lfanew + 6)[0]
            opt_size = struct.unpack_from("<H", data, e_lfanew + 20)[0]
            sec_off = e_lfanew + 24 + opt_size
            for i in range(nsec):
                raw = data[sec_off + i * 40 : sec_off + (i + 1) * 40]
                sec_name = raw[:8].rstrip(b"\x00").decode("latin1")
                if sec_name == ".text":
                    text_vsize = struct.unpack_from("<I", raw, 8)[0]
                    break
    return tsv_funcs, tsv_bytes, text_vsize


def print_summary(
    report: dict,
    compiler_kind: str,
    unit_entries: dict[str, tuple[str, list[dict]]] | None = None,
    *,
    is_full_report: bool = True,
) -> None:
    print(f"\n=== Spintires Matching Decomp Report ({compiler_kind}) ===")
    # Map (unit_name, symbol) -> (module, addr_int) for deduplicated VA tracking
    sym_to_va: dict[tuple[str, str], tuple[str, int]] = {}
    if unit_entries:
        for unit_name, (mod, entries) in unit_entries.items():
            for entry in entries:
                addr_val = entry["address"]
                addr_int = int(addr_val, 16) if isinstance(addr_val, str) else int(addr_val)
                sym_to_va[(unit_name, entry["symbol"])] = (mod, addr_int)

    va_occurrences: dict[tuple[str, int], list[tuple[str, str, int, float]]] = {}
    raw_funcs_total = 0
    raw_funcs_matched = 0
    raw_bytes_total = 0
    raw_bytes_matched = 0

    for unit in report.get("units", []):
        uname = unit["name"]
        m = unit.get("measures", {})
        matched_code = int(m.get("matched_code", 0))
        total_code = int(m.get("total_code", 0))
        pct = float(m.get("matched_code_percent", 0.0))
        raw_bytes_matched += matched_code
        raw_bytes_total += total_code
        print(f"\nUnit: {uname}  ({matched_code}/{total_code} bytes matched, {pct:.1f}%)")
        for fn in unit.get("functions", []):
            fpct = float(fn.get("fuzzy_match_percent", 0.0))
            size = int(fn.get("size", 0))
            raw_funcs_total += 1
            if fpct >= 100.0:
                raw_funcs_matched += 1
            status = "MATCH" if fpct >= 100.0 else f"{fpct:5.1f}%"
            print(f"  [{status:>6}]  {size:4d}B  {fn['name']}")
            key = sym_to_va.get((uname, fn["name"]))
            if key is not None:
                va_occurrences.setdefault(key, []).append((uname, fn["name"], size, fpct))

    if not unit_entries or not va_occurrences:
        return

    dups = {k: v for k, v in sorted(va_occurrences.items()) if len(v) > 1}
    if dups:
        print(f"\n=== Duplicate VA Warnings ({len(dups)}) ===")
        for (mod, va), occs in dups.items():
            # Distinct sizes at same VA are flagged loudly
            sizes = sorted({s for _, _, s, _ in occs})
            sz_note = f"{sizes[0]}B" if len(sizes) == 1 else f"sizes={sizes}"
            parts = ", ".join(
                f"{u}::{sym} ({'MATCH' if fp >= 100.0 else f'{fp:.1f}%'})"
                for u, sym, _, fp in occs
            )
            print(f"  [DUP] {mod} 0x{va:08x} ({sz_note}): {parts}")

    if not is_full_report:
        return

    print("\n=== Deduplicated Progress Summary ===")
    by_module: dict[str, dict[str, int]] = {}
    for (mod, _va), occs in va_occurrences.items():
        st = by_module.setdefault(
            mod,
            {
                "unique_funcs": 0,
                "matched_funcs": 0,
                "unique_bytes": 0,
                "matched_bytes": 0,
                "dup_vas": 0,
            },
        )
        best_fpct = max(fp for _, _, _, fp in occs)
        va_size = max(sz for _, _, sz, _ in occs)
        st["unique_funcs"] += 1
        st["unique_bytes"] += va_size
        if best_fpct >= 100.0:
            st["matched_funcs"] += 1
            st["matched_bytes"] += va_size
        if len(occs) > 1:
            st["dup_vas"] += 1

    print(
        f"  Raw (all units):    {raw_funcs_matched}/{raw_funcs_total} functions MATCH, "
        f"{raw_bytes_matched:,}/{raw_bytes_total:,} B "
        f"({(100.0 * raw_bytes_matched / raw_bytes_total) if raw_bytes_total else 0.0:.1f}%)"
    )
    for mod, st in sorted(by_module.items()):
        uf, mf = st["unique_funcs"], st["matched_funcs"]
        ub, mb = st["unique_bytes"], st["matched_bytes"]
        dup_n = st["dup_vas"]
        pct_u = (100.0 * mb / ub) if ub else 0.0
        print(
            f"  Unique ({mod}): {mf}/{uf} functions MATCH, "
            f"{mb:,}/{ub:,} B ({pct_u:.1f}%), duplicate VAs: {dup_n}"
        )
        tsv_funcs, tsv_bytes, text_vsize = _get_module_totals(mod)
        if tsv_funcs is not None and tsv_bytes:
            print(
                f"    vs functions.tsv: {mb:,}/{tsv_bytes:,} B ({100.0 * mb / tsv_bytes:.3f}%), "
                f"{mf}/{tsv_funcs} functions ({100.0 * mf / tsv_funcs:.2f}%)"
            )
        if text_vsize:
            print(
                f"    vs PE .text:      {mb:,}/{text_vsize:,} B ({100.0 * mb / text_vsize:.3f}%)"
            )


def _diff_unit_objs(unit_name: str) -> tuple[Path, Path]:
    target_obj = BUILD_DIR / "target" / f"{unit_name}.obj"
    base_obj = BUILD_DIR / "base" / f"{unit_name}.obj"
    return target_obj, base_obj


def print_diff_text(unit_name: str, sym: str) -> None:
    target_obj, base_obj = _diff_unit_objs(unit_name)
    raw = subprocess.check_output(
        [str(OBJDIFF_CLI), "diff", "-1", str(target_obj), "-2", str(base_obj), sym, "-o", "-", "--format", "json"],
        text=True,
    )
    data = json.loads(raw)
    left_syms = {s["name"]: s for s in data.get("left", {}).get("symbols", [])}
    right_syms = {s["name"]: s for s in data.get("right", {}).get("symbols", [])}
    ls = left_syms.get(sym)
    rs = right_syms.get(sym)
    print(f"=== Diff {unit_name} :: {sym} ===")
    if ls:
        print(f"TARGET ({ls.get('size')}B, match={ls.get('match_percent', 0):.1f}%):")
        for ins in ls.get("instructions", []):
            i = ins.get("instruction", {})
            dk = ins.get("diff_kind", "DIFF_NONE")
            mark = "  " if dk == "DIFF_NONE" else "!!"
            print(f"  {mark} {i.get('formatted', '<nop>')}")
    if rs:
        print(f"BASE ({rs.get('size')}B, match={rs.get('match_percent', 0):.1f}%):")
        for ins in rs.get("instructions", []):
            i = ins.get("instruction", {})
            dk = ins.get("diff_kind", "DIFF_NONE")
            mark = "  " if dk == "DIFF_NONE" else "!!"
            print(f"  {mark} {i.get('formatted', '<nop>')}")


def load_units() -> list[dict]:
    units: list[dict] = []
    main_manifest = DECOMP_DIR / "units.json"
    if main_manifest.exists():
        units.extend(json.loads(main_manifest.read_text(encoding="utf-8")).get("units", []))
    units_d = DECOMP_DIR / "units.d"
    if units_d.is_dir():
        for p in sorted(units_d.glob("*.json")):
            data = json.loads(p.read_text(encoding="utf-8"))
            if isinstance(data, list):
                units.extend(data)
            elif "units" in data:
                units.extend(data["units"])
            else:
                units.append(data)
    return units


def main() -> None:
    sys.path.insert(0, str(ROOT / "tools"))
    import decomp_extract

    ap = argparse.ArgumentParser(description="Build and verify Spintires matching decomp units.")
    ap.add_argument("--unit", help="Build only a single unit name")
    ap.add_argument("--no-report", action="store_true", help="Skip objdiff-cli report generation")
    ap.add_argument("--diff", nargs=2, metavar=("UNIT", "SYMBOL"), help="Print JSON diff for one symbol")
    ap.add_argument("--diff-text", nargs=2, metavar=("UNIT", "SYMBOL"), help="Print readable assembly diff for one symbol")
    args = ap.parse_args()

    units_list = load_units()
    compiler_kind, compiler_path = detect_compiler()

    units_meta = []
    unit_entries: dict[str, tuple[str, list[dict]]] = {}
    selected_unit_meta = None
    for unit in units_list:
        name = unit["name"]
        module = unit["module"]
        src_path = DECOMP_DIR / unit["source"]
        target_obj = BUILD_DIR / "target" / f"{name}.obj"
        base_obj = BUILD_DIR / "base" / f"{name}.obj"
        extra_flags = unit.get("flags", {}).get(compiler_kind, [])
        no_sse2 = bool(unit.get("no_sse2", False))
        raw_base_flags = unit.get("base_flags")
        base_flags = raw_base_flags.get(compiler_kind) if isinstance(raw_base_flags, dict) else raw_base_flags

        if args.unit is not None and args.unit != name:
            # Do not touch, parse, or fail on unrelated in-progress units.
            if target_obj.exists() and base_obj.exists():
                units_meta.append(
                    {
                        "name": name,
                        "target_path": str(target_obj.relative_to(DECOMP_DIR)),
                        "base_path": str(base_obj.relative_to(DECOMP_DIR)),
                        "metadata": {
                            "source_path": unit["source"],
                            "complete": unit.get("complete", False),
                        },
                    }
                )
            continue

        entries = parse_annotations(src_path, module)
        if not entries:
            raise ValueError(f"No `// FUNCTION:` annotations found in {src_path}")
        unit_entries[name] = (module, entries)

        decomp_extract.extract_unit(module, entries, target_obj)
        compile_unit(
            compiler_kind,
            compiler_path,
            src_path,
            base_obj,
            extra_flags,
            no_sse2=no_sse2,
            base_flags=base_flags,
        )

        meta = {
            "name": name,
            "target_path": str(target_obj.relative_to(DECOMP_DIR)),
            "base_path": str(base_obj.relative_to(DECOMP_DIR)),
            "metadata": {
                "source_path": unit["source"],
                "complete": unit.get("complete", False),
            },
        }
        units_meta.append(meta)
        if args.unit == name:
            selected_unit_meta = meta

    if args.unit is not None and selected_unit_meta is None:
        available = ", ".join(u["name"] for u in units_list)
        raise ValueError(f"Unit '{args.unit}' not found. Available units: {available}")

    if args.unit is None:
        write_objdiff_config(units_meta)

    if args.diff:
        unit_name, sym = args.diff
        target_obj, base_obj = _diff_unit_objs(unit_name)
        subprocess.run(
            [str(OBJDIFF_CLI), "diff", "-1", str(target_obj), "-2", str(base_obj), sym, "-o", "-", "--format", "json-pretty"],
            check=True,
        )
        return

    if args.diff_text:
        print_diff_text(args.diff_text[0], args.diff_text[1])
        return

    if not args.no_report:
        if args.unit is not None:
            single_dir = BUILD_DIR / "single_unit" / selected_unit_meta["name"].replace("/", "__")
            single_meta = {
                "name": selected_unit_meta["name"],
                "target_path": os.path.relpath(DECOMP_DIR / selected_unit_meta["target_path"], single_dir),
                "base_path": os.path.relpath(DECOMP_DIR / selected_unit_meta["base_path"], single_dir),
                "metadata": selected_unit_meta["metadata"],
            }
            write_objdiff_config([single_meta], out_path=single_dir / "objdiff.json")
            report = run_report(proj_dir=single_dir, out_json=single_dir / "report.json")
        else:
            report = run_report()
        print_summary(report, compiler_kind, unit_entries=unit_entries, is_full_report=(args.unit is None))


if __name__ == "__main__":
    main()
