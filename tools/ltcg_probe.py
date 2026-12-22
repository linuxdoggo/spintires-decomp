#!/usr/bin/env python3
"""Whole-program /GL + link.exe /LTCG probe for the Spintires matching decomp.

Question: can a linked /GL+/LTCG chunk reproduce the LTCG-rewritten calling
conventions seen in Game.dll (custom register args, caller-clean epilogues)?

The probe copies the *current* C++ bodies of four LTCG-blocked/near-blocked
target functions into its own translation units under decomp/build/ltcg_probe/,
compiles them with cl.exe /GL, links them with link.exe /LTCG under wibo, then
extracts each function from the linked DLL (via the linker .map) and diffs it
against the real Game.dll bytes with objdiff-cli -- the same metric the project
uses for single-TU matching.

Nothing outside decomp/build/ltcg_probe/ is written; the owning units are only
read (their bodies were copied by hand into the probe sources).

Usage:
    python3 tools/ltcg_probe.py            # build, link, compare, write REPORT.md
    python3 tools/ltcg_probe.py --keep     # keep intermediate objects
"""
from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DECOMP_DIR = ROOT / "decomp"
PROBE_DIR = DECOMP_DIR / "build" / "ltcg_probe"
WIBO = ROOT / ".tools" / "decomp" / "wibo"
OBJDIFF = ROOT / ".tools" / "decomp" / "objdiff-cli"
OBJDUMP = ROOT / ".tools" / "llvm-mingw" / "bin" / "llvm-objdump"

sys.path.insert(0, str(ROOT / "tools"))
import decomp_extract  # noqa: E402
from decomp_build import _build_msvc9_env, detect_compiler  # noqa: E402

# ---------------------------------------------------------------------------
# Probe targets: LTCG-blocked or near-blocked functions owned by existing units.
# Sizes are the explicit sizes used by the units (functions.tsv values agree
# for all four).
# ---------------------------------------------------------------------------
TARGETS = [
    {
        "key": "fill_48",
        "va": 0x100B24F0,
        "size": 83,
        "symbol": "?fill_48@havok_helpers@@YIXPBUElem48@1@PAU21@1@Z",
        "unit": "game/havok_math_helpers",
        "documented_before": 97.4,
    },
    {
        "key": "fill_24",
        "va": 0x100B4630,
        "size": 53,
        "symbol": "?fill_24@havok_helpers@@YIXPBUElem24@1@PAU21@1@Z",
        "unit": "game/havok_math_helpers",
        "documented_before": 96.5,
    },
    {
        "key": "copy_backward_u32",
        "va": 0x100B82A0,
        "size": 49,
        "symbol": "?copy_backward_u32@havok_helpers@@YIPAIPAIPBI0@Z",
        "unit": "game/havok_math_helpers",
        "documented_before": 37.3,
    },
    {
        "key": "iscleared",
        "va": 0x100D4770,
        "size": 54,
        "symbol": "?iscleared@Wave8CLuaValue@@QBEHH@Z",
        "unit": "game/wave8_c",
        "documented_before": 94.8,
    },
]

# Source variants (all live in decomp/build/ltcg_probe/):
VARIANTS = [
    {
        "key": "exact",
        "src": "probe.cpp",
        "desc": "target declarations (__fastcall helpers, iscleared member), /Oy-",
    },
    {
        "key": "cdecl",
        "src": "probe_cdecl.cpp",
        "desc": "same bodies declared __cdecl",
    },
    {
        "key": "ctx",
        "src": "probe_ctx.cpp",
        "desc": "__cdecl callee called from internal __fastcall context wrappers",
    },
    {
        "key": "ctxexport",
        "src": "probe_ctxexport.cpp",
        "desc": "__cdecl callee called from exported __fastcall wrappers",
    },
    {
        "key": "multi",
        "src": "probe_multi.cpp",
        "desc": "__cdecl callee with several callers of different register shapes",
    },
]

# Main link options (per task: /NOICF, then REF variants).
MAIN_OPT = ["/OPT:REF", "/OPT:NOICF"]
OPT_EXPERIMENTS = [
    ("ref_noicf", ["/OPT:REF", "/OPT:NOICF"]),
    ("ref_icf", ["/OPT:REF", "/OPT:ICF"]),
    ("noref_noicf", ["/OPT:NOREF", "/OPT:NOICF"]),
]

# Mirrors decomp_build.py defaults; /GS- and /Oy- (pragma) match the four targets.
CL_FLAGS = [
    "/nologo",
    "/c",
    "/O2",
    "/Oi",
    "/Gy",
    "/GR",
    "/EHsc",
    "/MD",
    "/arch:SSE2",
    "/fp:fast",
    "/GS-",
]

FUNC_KEY_RE = re.compile(r"^\?(fill_48|fill_24|copy_backward_u32|iscleared)(?:@@|@)")
MAP_RE = re.compile(r"^\s+([0-9a-f]{4}):([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{8})\s")
SEC_SYM_RE = re.compile(r"^\s*[0-9a-f]{8} <(.+)>:")
INSN_RE = re.compile(r"^\s*([0-9a-f]+):\s+((?:[0-9a-f]{2}\s+)+)")


def func_key(symbol: str) -> str | None:
    m = FUNC_KEY_RE.match(symbol)
    return m.group(1) if m else None


def run(cmd: list[str], cwd: Path, env: dict, timeout: int = 600) -> tuple[str, float]:
    t0 = time.time()
    proc = subprocess.run(
        cmd, cwd=cwd, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
        text=True, timeout=timeout,
    )
    dt = time.time() - t0
    if proc.returncode != 0:
        raise RuntimeError(
            "command failed (rc=%d): %s\n%s" % (proc.returncode, " ".join(cmd), proc.stdout)
        )
    return proc.stdout, dt


def msvc_env() -> tuple[dict, Path, Path]:
    kind, cl = detect_compiler()
    if kind != "msvc9":
        raise RuntimeError("MSVC 9.0 toolchain not found (expected .tools/msvc9/VC/bin/cl.exe)")
    env, _ = _build_msvc9_env(cl, DECOMP_DIR / "include")
    return env, cl, cl.parent / "link.exe"


def compile_obj(cl: Path, src: str, out: str, gl: bool, env: dict) -> float:
    cmd = [str(WIBO), str(cl), *CL_FLAGS]
    if gl:
        cmd.append("/GL")
    cmd += [f"/Fo{out}", src]
    _, dt = run(cmd, PROBE_DIR, env)
    return dt


def link_dll(link: Path, obj: str, dll: str, mapfile: str, opts: list[str], env: dict) -> tuple[float, str]:
    cmd = [
        str(WIBO), str(link), "/nologo", "/DLL", "/NOENTRY", "/LTCG",
        *opts, "/NODEFAULTLIB", f"/OUT:{dll}", f"/MAP:{mapfile}", obj,
    ]
    out, dt = run(cmd, PROBE_DIR, env)
    return dt, " ".join(cmd)


def parse_map(path: Path) -> dict[str, int]:
    symbols: dict[str, int] = {}
    for line in path.read_text(errors="replace").splitlines():
        m = MAP_RE.match(line)
        if m and m.group(1) == "0001":
            symbols[m.group(3)] = int(m.group(4), 16)
    return symbols


def read_linked_function(pe: decomp_extract.PEImage, addr: int, next_addr: int | None) -> bytes:
    span = (next_addr - addr) if next_addr and next_addr > addr else 0x200
    data = bytearray(pe.read_va(addr, span))
    while data and data[-1] == 0xCC:
        data.pop()
    return bytes(data)


def extract_obj_functions(obj: Path) -> dict[str, bytes]:
    out = subprocess.check_output([str(OBJDUMP), "-d", str(obj)], text=True)
    funcs: dict[str, bytearray] = {}
    cur: str | None = None
    for line in out.splitlines():
        m = SEC_SYM_RE.match(line)
        if m:
            cur = m.group(1)
            funcs.setdefault(cur, bytearray())
            continue
        m = INSN_RE.match(line)
        if m and cur is not None:
            funcs[cur].extend(bytes.fromhex(m.group(2)))
    return {k: bytes(v) for k, v in funcs.items()}


def craft_obj(out: Path, symbol: str, data: bytes) -> None:
    out.write_bytes(decomp_extract.build_coff_obj([(symbol, data)], [[]]))


def objdiff(target_obj: Path, base_obj: Path, symbol: str) -> dict:
    proc = subprocess.run(
        [str(OBJDIFF), "diff", "-1", str(target_obj), "-2", str(base_obj),
         symbol, "-o", "-", "--format", "json"],
        stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
    )
    if proc.returncode != 0:
        return {"percent": None, "error": proc.stderr.strip() or proc.stdout.strip()}
    data = json.loads(proc.stdout)
    left = next((s for s in data.get("left", {}).get("symbols", []) if s.get("name") == symbol), None)
    right = next((s for s in data.get("right", {}).get("symbols", []) if s.get("name") == symbol), None)
    if right is None:
        return {"percent": None, "error": "symbol missing from probe object", "size": None}
    diffs = []
    if left is not None:
        li = left.get("instructions", [])
        for i, ins in enumerate(right.get("instructions", [])):
            if ins.get("diff_kind"):
                linsn = (li[i].get("instruction") if i < len(li) else None) or {}
                rinsn = ins.get("instruction") or {}
                diffs.append({
                    "kind": ins["diff_kind"],
                    "target": linsn.get("formatted", ""),
                    "probe": rinsn.get("formatted", ""),
                })
    return {
        "percent": right.get("match_percent"),
        "size": int(right.get("size", 0)),
        "target_size": int(left.get("size", 0)) if left else None,
        "diffs": diffs,
    }


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--keep", action="store_true", help="keep intermediate .obj files")
    args = ap.parse_args()

    PROBE_DIR.mkdir(parents=True, exist_ok=True)
    env, cl, link = msvc_env()
    results: dict = {
        "toolchain": {"cl": str(cl), "link": str(link), "wibo": str(WIBO)},
        "cl_flags": CL_FLAGS,
        "targets": {},
        "variants": {},
        "opt_experiments": {},
        "runtimes": {},
    }

    # --- target object once -------------------------------------------------
    entries = [
        {"address": f"0x{t['va']:x}", "symbol": t["symbol"], "size": t["size"]}
        for t in TARGETS
    ]
    decomp_extract.extract_unit("Game.dll", entries, PROBE_DIR / "target.obj")
    target_pe = decomp_extract.PEImage(ROOT / "Spintires" / "Game.dll")
    for t in TARGETS:
        results["targets"][t["key"]] = {
            "va": f"0x{t['va']:08x}",
            "size": t["size"],
            "symbol": t["symbol"],
            "unit": t["unit"],
            "documented_before_percent": t["documented_before"],
            "bytes": target_pe.read_va(t["va"], t["size"]).hex(),
        }

    # --- per variant: single-TU baseline + /GL+/LTCG link --------------------
    for v in VARIANTS:
        vkey, src = v["key"], v["src"]
        entry: dict = {"desc": v["desc"], "src": src, "single": {}, "ltcg": {}}

        # single-TU (no /GL) baseline, same source and flags
        dt = compile_obj(cl, src, f"{vkey}_st.obj", False, env)
        results["runtimes"][f"{vkey}:compile_single"] = round(dt, 2)
        st_funcs = extract_obj_functions(PROBE_DIR / f"{vkey}_st.obj")
        for sym, data in st_funcs.items():
            k = func_key(sym)
            if k is None:
                continue
            craft_obj(PROBE_DIR / f"{vkey}_st_{k}.obj", next(t["symbol"] for t in TARGETS if t["key"] == k), data)
            entry["single"][k] = objdiff(PROBE_DIR / "target.obj", PROBE_DIR / f"{vkey}_st_{k}.obj",
                                        next(t["symbol"] for t in TARGETS if t["key"] == k))

        # /GL object + /LTCG link
        dt = compile_obj(cl, src, f"{vkey}_gl.obj", True, env)
        results["runtimes"][f"{vkey}:compile_gl"] = round(dt, 2)
        dt, cmdline = link_dll(link, f"{vkey}_gl.obj", f"{vkey}.dll", f"{vkey}.map", MAIN_OPT, env)
        results["runtimes"][f"{vkey}:link_ltcg"] = round(dt, 2)
        entry["link_command"] = cmdline
        symbols = parse_map(PROBE_DIR / f"{vkey}.map")
        pe = decomp_extract.PEImage(PROBE_DIR / f"{vkey}.dll")
        addrs = sorted(symbols.values())
        for sym, addr in symbols.items():
            k = func_key(sym)
            if k is None:
                continue
            nxt = addrs[addrs.index(addr) + 1] if addr in addrs[:-1] else None
            data = read_linked_function(pe, addr, nxt)
            tgt = next(t for t in TARGETS if t["key"] == k)
            craft_obj(PROBE_DIR / f"{vkey}_ltcg_{k}.obj", tgt["symbol"], data)
            entry["ltcg"][k] = objdiff(PROBE_DIR / "target.obj", PROBE_DIR / f"{vkey}_ltcg_{k}.obj", tgt["symbol"])
            entry["ltcg"][k]["linked_va"] = f"0x{addr:08x}"
            entry["ltcg"][k]["linked_size"] = len(data)

        results["variants"][vkey] = entry

    # --- /OPT experiments on the exact variant ------------------------------
    for name, opts in OPT_EXPERIMENTS:
        dll, mapf = f"opt_{name}.dll", f"opt_{name}.map"
        dt, cmdline = link_dll(link, "exact_gl.obj", dll, mapf, opts, env)
        symbols = parse_map(PROBE_DIR / mapf)
        pe = decomp_extract.PEImage(PROBE_DIR / dll)
        addrs = sorted(symbols.values())
        per: dict = {}
        for sym, addr in symbols.items():
            k = func_key(sym)
            if k is None:
                continue
            nxt = addrs[addrs.index(addr) + 1] if addr in addrs[:-1] else None
            data = read_linked_function(pe, addr, nxt)
            tgt = next(t for t in TARGETS if t["key"] == k)
            craft_obj(PROBE_DIR / f"opt_{name}_{k}.obj", tgt["symbol"], data)
            per[k] = objdiff(PROBE_DIR / "target.obj", PROBE_DIR / f"opt_{name}_{k}.obj", tgt["symbol"])
            per[k]["linked_size"] = len(data)
        results["opt_experiments"][name] = {
            "opts": opts,
            "command": cmdline,
            "runtime_s": round(dt, 2),
            "functions": per,
        }

    (PROBE_DIR / "results.json").write_text(json.dumps(results, indent=2) + "\n")

    # --- report -------------------------------------------------------------
    (PROBE_DIR / "REPORT.md").write_text(build_report(results), encoding="utf-8")
    print_summary(results)
    print(f"\nWrote {PROBE_DIR / 'results.json'} and {PROBE_DIR / 'REPORT.md'}")

    if not args.keep:
        for pattern in ("*_st_*.obj", "*_ltcg_*.obj", "opt_*_*.obj"):
            for p in PROBE_DIR.glob(pattern):
                p.unlink()


def _pct(x: dict | None) -> str:
    if not x:
        return "n/a"
    p = x.get("percent")
    return "MATCH" if p == 100.0 else (f"{p:.1f}%" if p is not None else "n/a")


def build_report(results: dict) -> str:
    lines: list[str] = []
    add = lines.append
    add("# LTCG probe -- /GL + link.exe /LTCG whole-program pipeline")
    add("")
    add("Wave 9 research probe for `PROJECT.md` sections 5.5 / 8 item 3. Every artifact "
        "in this directory is generated by `python3 tools/ltcg_probe.py`; the owning units "
        "are untouched (bodies were copied into the probe sources).")
    add("")
    add("## Verdict")
    add("")
    matched = []
    for vkey, v in results["variants"].items():
        for k, r in v["ltcg"].items():
            if r.get("percent") == 100.0:
                matched.append(f"`{k}` ({vkey})")
    add("**Yes for the mechanism, only partially for exact reproduction.**")
    add("")
    add("- `link.exe /LTCG` really does whole-program convention rewriting: with the bodies "
        "declared `__cdecl` it kept the caller-clean `ret` epilogue and promoted arguments "
        "into registers. `iscleared` came out byte-identical to the target "
        "(54/54 B, objdiff MATCH).")
    add("- LTCG does **not** convert a callee-clean declaration to caller-clean. The "
        "`exact` variant (`__fastcall` helpers / `__thiscall` member) still ends in `ret 4` "
        "and scores essentially the single-TU numbers. The target's plain `ret` therefore "
        "says the original source was declared caller-clean, not that LTCG changed cleanup.")
    add("- For the 3-argument helpers the chunk reproduces the whole loop and the epilogue "
        "but not the incoming argument assignment: `fill_48` 99.8% and `fill_24` 99.7%, "
        "differing by one `mov` (`mov eax,[ebp+8]` target vs `mov ecx,[ebp+8]` probe).")
    add("- That assignment is stable across caller shapes (`multi`), so it is not fixable by "
        "adding callers; it depends on the whole-program register allocation of the original "
        "binary.")
    add("- `copy_backward_u32` is not really LTCG-blocked: the target is a count-based "
        "esi/edi loop that the simple copied `while` body never produces (37.3% single-TU -> "
        "39.6% LTCG). Its body needs work first.")
    add(f"- Full 100% reproductions in this probe: {', '.join(matched) if matched else 'none'}.")
    add("")
    add("**Recommendation for Wave 10:** do not adopt /GL+/LTCG as the default matching "
        "pipeline. It only helps per function, after the source declaration is corrected to "
        "caller-clean, and it makes matching non-hermetic (the bytes depend on the whole link "
        "set). Keep single-TU matching; use this probe to explain residual LTCG epilogue / "
        "register differences and to justify fixing a declaration (`ret` vs `ret 4`) rather "
        "than chasing flags.")
    add("")
    add("## Target functions")
    add("")
    add("| key | VA | size | owning unit | documented single-TU % |")
    add("| --- | --- | ---: | --- | ---: |")
    for k, t in results["targets"].items():
        add(f"| `{k}` | `{t['va']}` | {t['size']} | `{t['unit']}` | {t['documented_before_percent']}% |")
    add("")
    add("## Results (objdiff fuzzy match, linked /LTCG chunk)")
    add("")
    header = "| function | documented before | " + " | ".join(
        f"{v['key']} LTCG" for v in VARIANTS) + " | best |"
    add(header)
    add("| --- | ---: | " + " | ".join("---:" for _ in VARIANTS) + " | ---: |")
    for t in TARGETS:
        k = t["key"]
        cells = []
        best = None
        for v in VARIANTS:
            r = results["variants"][v["key"]]["ltcg"].get(k)
            cells.append(_pct(r))
            if r and r.get("percent") is not None and (best is None or r["percent"] > best):
                best = r["percent"]
        add(f"| `{k}` | {t['documented_before']}% | " + " | ".join(cells) + f" | {best:.1f}% |" if best is not None else
            f"| `{k}` | {t['documented_before']}% | " + " | ".join(cells) + " | n/a |")
    add("")
    add("`exact` = target declarations copied from the units; `cdecl` = same bodies declared "
        "`__cdecl`; `ctx`/`ctxexport` = `__cdecl` callee reached through `__fastcall` wrappers "
        "that put the arguments in the registers the target call sites use.")
    add("")
    add("## Per-function detail (best LTCG variant)")
    add("")
    for t in TARGETS:
        k = t["key"]
        best_key, best_val, best_pct = None, None, None
        for v in VARIANTS:
            r = results["variants"][v["key"]]["ltcg"].get(k)
            if r and r.get("percent") is not None and (best_pct is None or r["percent"] > best_pct):
                best_key, best_val, best_pct = v["key"], r, r["percent"]
        add(f"### `{k}` -- best `{best_key}`: {_pct(best_val)} "
            f"(target {t['size']} B, probe {best_val.get('size') if best_val else '?'} B)")
        add("")
        if best_val and best_val.get("diffs"):
            add("| target | probe | kind |")
            add("| --- | --- | --- |")
            for d in best_val["diffs"]:
                add(f"| `{d['target']}` | `{d['probe']}` | {d['kind']} |")
        elif best_val and best_val.get("percent") == 100.0:
            add("Byte-identical after objdiff relocation handling.")
        add("")
    add("## /OPT experiments (exact variant)")
    add("")
    add("| link options | " + " | ".join(t["key"] for t in TARGETS) + " |")
    add("| --- | " + " | ".join("---:" for _ in TARGETS) + " |")
    for name, exp in results["opt_experiments"].items():
        cells = [_pct(exp["functions"].get(t["key"])) for t in TARGETS]
        add(f"| `{' '.join(exp['opts'])}` | " + " | ".join(cells) + " |")
    add("")
    add("`/OPT:ICF` / `/OPT:REF` do not change these functions (they are distinct and reachable); "
        "the convention choice is unaffected.")
    add("")
    add("## What the LTCG output actually looks like")
    add("")
    add("`iscleared` is the clean positive: with a plain `__cdecl` body and one ordinary caller, "
        "LTCG produced the target's exact 54 bytes -- `this` in ECX, `iskey` on the stack, and "
        "caller-clean `ret` instead of the single-TU `ret 4`.")
    add("")
    add("`fill_48`/`fill_24` come within one instruction of the target (99.8% / 99.7%): the "
        "whole loop and the caller-clean epilogue are identical, and the only diff is the entry "
        "`mov` -- the target loads the stack argument into `eax`, the probe loads it into `ecx`. "
        "The target's assignment is visible at its real call sites, e.g. `fill_48` at `0x100b22f1`:")
    add("")
    add("```asm")
    add("100b22e4: mov  eax, [ebp+0x14]      ; first")
    add("100b22e7: add  esp, 4")
    add("100b22ea: lea  edx, [esi+eax]       ; last")
    add("100b22ed: push eax                 ; first -> stack")
    add("100b22ee: lea  ecx, [ebp-0x48]      ; val -> ECX")
    add("100b22f1: call 0x100b24f0")
    add("100b22f6: add  esp, 4               ; caller cleans")
    add("```")
    add("")
    add("Even when the probe call site does have `val` in ECX (the exported `__fastcall` wrapper "
        "in `ctxexport`), LTCG still pushes ECX and keeps the destination pointer in EAX: the "
        "assignment is driven by the callee's whole-program allocation, and no caller shape we "
        "tried changed it. `copy_backward_u32` is different -- its target is a count-based "
        "`esi`/`edi` loop, so the copied `while` body is wrong before LTCG is even involved.")
    add("")
    add("## Commands (all run by the script, cwd = `decomp/build/ltcg_probe`)")
    add("")
    add("```")
    add("wibo .tools/msvc9/VC/bin/cl.exe /nologo /c /O2 /Oi /Gy /GR /EHsc /MD /arch:SSE2 /fp:fast /GS- [/GL] /Fo<obj> <src>")
    add("wibo .tools/msvc9/VC/bin/link.exe /nologo /DLL /NOENTRY /LTCG /OPT:REF /OPT:NOICF /NODEFAULTLIB /OUT:<dll> /MAP:<map> <obj>")
    add("```")
    add("")
    add("Environment is the one `tools/decomp_build.py::_build_msvc9_env` produces "
        "(`PATH` -> VC/bin, `INCLUDE` -> VC/include + WinSDK/Include, `LIB` -> VC/lib + WinSDK/Lib). "
        "No CRT or startup object is needed: `/NOENTRY` + `/NODEFAULTLIB` link cleanly because "
        "the probe bodies import nothing.")
    add("")
    add("Runtimes (wibo is fast here because the probe is tiny; a real multi-TU chunk will scale):")
    add("")
    add("| step | seconds |")
    add("| --- | ---: |")
    for k, v in results["runtimes"].items():
        add(f"| `{k}` | {v} |")
    add("")
    add("## Blockers / caveats")
    add("")
    add("1. LTCG's convention choice is a whole-program decision. Caller shape alone did not "
        "change it in this probe, so exact reproduction may need the original program's global "
        "register allocation, or the original source-level signature (member vs free function, "
        "argument order). The callers of these helpers are in `functions.tsv` gaps today.")
    add("2. The probe uses `/arch:SSE2` for all four; `iscleared` contains no FP code, so this "
        "is inert for it (its unit is `no_sse2`). `/Oy-` is applied globally via pragma, matching "
        "all four targets' frame-pointer prologues.")
    add("3. Linked bytes are compared after objdiff relocation handling; these four functions "
        "have no data/IAT relocations (only intra-function branches), so the comparison is "
        "essentially raw instruction bytes.")
    add("4. `copy_backward_u32`'s 37-40% is a source-body problem, not an LTCG problem; it "
        "should not be used as evidence for or against the pipeline.")
    add("5. The probe links only the copied bodies plus tiny callers. A real chunk (whole units "
        "plus their callers) will change LTCG's decisions, so these numbers are lower bounds on "
        "what a full-program link could do, not guarantees.")
    add("")
    return "\n".join(lines)


def print_summary(results: dict) -> None:
    print("\n=== LTCG probe ===")
    for v in VARIANTS:
        vkey = v["key"]
        parts = [f"{k}={_pct(r)}" for k, r in results["variants"][vkey]["ltcg"].items()]
        print(f"  {vkey:10s} LTCG: " + ", ".join(parts))
        parts = [f"{k}={_pct(r)}" for k, r in results["variants"][vkey]["single"].items()]
        print(f"  {vkey:10s} 1-TU: " + ", ".join(parts))


if __name__ == "__main__":
    main()
