#!/usr/bin/env python3
"""Whole-program /GL + link.exe /LTCG probe for the Spintires matching decomp.

Question: can a linked /GL+/LTCG chunk reproduce the LTCG-rewritten calling
conventions seen in Game.dll (custom register args, caller-clean epilogues)?

The probe copies the *current* C++ bodies of LTCG-blocked/near-blocked target
functions into its own translation units under decomp/build/ltcg_probe/,
compiles them with cl.exe /GL, links them with link.exe /LTCG under wibo, then
extracts each function from the linked DLL (via the linker .map) and diffs it
against the real Game.dll bytes with objdiff-cli -- the same metric the project
uses for single-TU matching.

Usage:
    python3 tools/ltcg_probe.py                    # build, link, compare, write REPORT.md
    python3 tools/ltcg_probe.py --target fill_48   # verify a single function
    python3 tools/ltcg_probe.py --variant order    # run one source variant
    python3 tools/ltcg_probe.py --keep             # keep intermediate objects
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DECOMP_DIR = ROOT / "decomp"
PROBE_DIR = DECOMP_DIR / "build" / "ltcg_probe"
WIBO = ROOT / ".tools" / "decomp" / "wibo"
OBJDIFF = ROOT / ".tools" / "decomp" / "objdiff-cli"
OBJDUMP = ROOT / ".tools" / "llvm-mingw" / "bin" / "llvm-objdump"

import sys

sys.path.insert(0, str(ROOT / "tools"))
import decomp_extract  # noqa: E402
from decomp_build import _build_msvc9_env, detect_compiler  # noqa: E402

# ---------------------------------------------------------------------------
# Probe targets: LTCG-blocked or near-blocked functions owned by existing
# units. Sizes are the explicit sizes used by the units (functions.tsv values
# agree). documented_before is the unit's single-TU fuzzy match.
# ---------------------------------------------------------------------------
TARGETS = [
    {
        "key": "fill_48",
        "va": 0x100B24F0,
        "size": 83,
        "symbol": "?fill_48@havok_helpers@@YIXPBUElem48@1@PAU21@1@Z",
        "unit": "game/havok_math_helpers",
        "documented_before": 97.4,
        "unit_decl": "__fastcall fill_48(const Elem48* val, Elem48* last, Elem48* first)",
        "order_decl": "__cdecl fill_48(Elem48* first, Elem48* last, const Elem48* val)",
    },
    {
        "key": "fill_24",
        "va": 0x100B4630,
        "size": 53,
        "symbol": "?fill_24@havok_helpers@@YIXPBUElem24@1@PAU21@1@Z",
        "unit": "game/havok_math_helpers",
        "documented_before": 96.5,
        "unit_decl": "__fastcall fill_24(const Elem24* val, Elem24* last, Elem24* first)",
        "order_decl": "__cdecl fill_24(Elem24* first, Elem24* last, const Elem24* val)",
    },
    {
        "key": "fill_28",
        "va": 0x100BB6F0,
        "size": 60,
        "tsv_size": 57,
        "symbol": "?fill_28@havok_helpers@@YIXPBUElem28@1@PAU21@1@Z",
        "unit": "game/havok_math_helpers",
        "documented_before": 84.2,
        "unit_decl": "__fastcall fill_28(const Elem28* val, Elem28* last, Elem28* first)",
        "order_decl": "__cdecl fill_28(Elem28* first, Elem28* last, const Elem28* val)",
    },
    {
        "key": "fill_rope52",
        "va": 0x100B6370,
        "size": 90,
        "tsv_size": 87,
        "symbol": "?fill_rope52@havok_helpers@@YIXPBURopeElem52@1@PAU21@1@Z",
        "unit": "game/havok_math_helpers",
        "documented_before": 88.9,
        "unit_decl": "__fastcall fill_rope52(const RopeElem52* val, RopeElem52* last, RopeElem52* first)",
        "order_decl": "__cdecl fill_rope52(RopeElem52* first, RopeElem52* last, const RopeElem52* val)",
    },
    {
        "key": "uninit_fill_n_28",
        "va": 0x100BB6A0,
        "size": 65,
        "tsv_size": 62,
        "symbol": "?uninit_fill_n_28@havok_helpers@@YIXIPBUElem28@1@PAU21@@Z",
        "unit": "game/havok_math_helpers",
        "documented_before": 77.0,
        "unit_decl": "__fastcall uninit_fill_n_28(u32 count, const Elem28* val, Elem28* dest)",
        "order_decl": "__cdecl uninit_fill_n_28(Elem28* dest, u32 count, const Elem28* val)",
    },
    {
        "key": "uninit_fill_n_48",
        "va": 0x100B9AC0,
        "size": 88,
        "symbol": "?uninit_fill_n_48@havok_helpers@@YIXIPBUElem48@1@PAU21@@Z",
        "unit": "game/havok_math_helpers",
        "documented_before": 90.0,
        "unit_decl": "__fastcall uninit_fill_n_48(u32 count, const Elem48* val, Elem48* dest)",
        "order_decl": "__cdecl uninit_fill_n_48(Elem48* dest, u32 count, const Elem48* val)",
    },
    {
        "key": "copy_backward_u32",
        "va": 0x100B82A0,
        "size": 49,
        "symbol": "?copy_backward_u32@havok_helpers@@YIPAIPAIPBI0@Z",
        "unit": "game/havok_math_helpers",
        "documented_before": 37.3,
        "unit_decl": "__fastcall copy_backward_u32(u32* last, const u32* first, u32* dest)",
        "order_decl": "__cdecl copy_backward_u32(u32* first, u32* last, u32* dest)",
    },
    {
        "key": "iscleared",
        "va": 0x100D4770,
        "size": 54,
        "symbol": "?iscleared@Wave8CLuaValue@@QBEHH@Z",
        "unit": "game/wave8_c",
        "documented_before": 94.8,
        "unit_decl": "__thiscall Wave8CLuaValue::iscleared(int iskey) const",
        "order_decl": "__cdecl iscleared(const Wave8CLuaValue* self, int iskey)",
    },
    # --- Wave 19 candidate set (inventory order: 0x00505980, 0x00bda3c0,
    # 0x004fb8a0, 0x10032710/0x10014f80, 0x10011930, 0x004c31e0) -------------
    {
        "key": "copy64_init",
        "base": "Init",
        "module": "SpinTires.exe",
        "va": 0x00505980,
        "size": 116,
        "symbol": "?Init@Copy64@exe_i@@QAEXXZ",
        "unit": "exe/exe_i",
        "documented_before": 93.3,
        "unit_decl": "void Copy64::Init()  (__thiscall)",
        "order_decl": "void __cdecl Init(Copy64* self)",
    },
    {
        "key": "FUN_00bda3c0",
        "module": "SpinTires.exe",
        "va": 0x00BDA3C0,
        "size": 39,
        "symbol": "_FUN_00bda3c0",
        "unit": "exe/exe_bk",
        "documented_before": 92.5,
        "unit_decl": "extern \"C\" void __cdecl FUN_00bda3c0()",
        "order_decl": "(no parameters -- nothing to correct)",
    },
    {
        "key": "FUN_004fb8a0",
        "module": "SpinTires.exe",
        "va": 0x004FB8A0,
        "size": 85,
        "symbol": "@FUN_004fb8a0@16",
        "unit": "exe/exe_h",
        "documented_before": 92.3,
        "unit_decl": "extern \"C\" void __fastcall FUN_004fb8a0(IntPair* src, Vec2* v, Out28* out, s32 arg2)",
        "order_decl": "extern \"C\" void __cdecl FUN_004fb8a0(Out28* out, IntPair* src, Vec2* v, s32 arg2)",
    },
    {
        "key": "del_dtor_controls",
        "base": "?_GDIALOG_CONTROLS",
        "module": "Game.dll",
        "va": 0x10014F80,
        "size": 31,
        "symbol": "??_GDIALOG_CONTROLS@combine@@UAEPAXI@Z",
        "unit": "game/wave9_a",
        "documented_before": 91.7,
        "unit_decl": "combine::DIALOG_CONTROLS::~DIALOG_CONTROLS() (virtual; deleting dtor generated)",
        "order_decl": "(compiler-generated -- no declaration to correct)",
    },
    {
        "key": "del_dtor_settings",
        "base": "?_GDIALOG_SETTINGS",
        "module": "Game.dll",
        "va": 0x10032710,
        "size": 31,
        "symbol": "??_GDIALOG_SETTINGS@combine@@UAEPAXI@Z",
        "unit": "game/wave9_a",
        "documented_before": 91.7,
        "unit_decl": "combine::DIALOG_SETTINGS::~DIALOG_SETTINGS() (virtual; deleting dtor generated)",
        "order_decl": "(compiler-generated -- no declaration to correct)",
    },
    {
        "key": "msgproc_ach",
        "base": "MsgProc",
        "module": "Game.dll",
        "va": 0x10011930,
        "size": 92,
        "symbol": "?MsgProc@DialogAchievementsMsg@combine@@UAE_NPAXIIJ@Z",
        "unit": "game/ui_medium",
        "documented_before": 91.4,
        "unit_decl": "virtual bool combine::DialogAchievementsMsg::MsgProc(void* hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)",
        "order_decl": "bool __cdecl MsgProc(DialogAchievementsMsg* self, void* hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)",
    },
    {
        "key": "FUN_004c31e0",
        "module": "SpinTires.exe",
        "va": 0x004C31E0,
        "size": 20,
        "symbol": "@FUN_004c31e0@12",
        "unit": "exe/exe_g",
        "documented_before": 90.0,
        "unit_decl": "extern \"C\" void __fastcall FUN_004c31e0(Vec2* a, Vec2* b, Vec2* out)",
        "order_decl": "extern \"C\" void __cdecl FUN_004c31e0(Vec2* out, Vec2* a, Vec2* b)",
    },
]
TARGET_BY_KEY = {t["key"]: t for t in TARGETS}

# Mangled-symbol base name -> probe target key. `base` defaults to the key
# (fill_48, iscleared, ...); the decorated C / deleting-dtor symbols need an
# explicit entry. Later targets with the same base are rejected at import.
BASE_TO_KEY: dict[str, str] = {}
for _t in TARGETS:
    _base = _t.get("base", _t["key"])
    if _base in BASE_TO_KEY:
        raise SystemExit(f"duplicate probe base name {_base!r}: {BASE_TO_KEY[_base]} / {_t['key']}")
    BASE_TO_KEY[_base] = _t["key"]

# Source variants (all live in decomp/build/ltcg_probe/). Each variant is one
# translation unit; a variant may cover only a subset of the targets.
VARIANTS = [
    {
        "key": "exact",
        "src": "probe.cpp",
        "desc": "unit declarations verbatim (__fastcall helpers, iscleared member), /Oy-",
    },
    {
        "key": "cdecl",
        "src": "probe_cdecl.cpp",
        "desc": "same parameter order, declared __cdecl (Wave 9 correction)",
    },
    {
        "key": "order",
        "src": "probe_order.cpp",
        "desc": "declared __cdecl with the natural std::fill / uninitialized_fill_n order",
    },
    {
        "key": "ordermulti",
        "src": "probe_ordermulti.cpp",
        "desc": "natural order + several callers of different register shapes",
    },
    {
        "key": "orderexport",
        "src": "probe_orderexport.cpp",
        "desc": "natural order but the callee is exported (ABI must be preserved)",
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
    # --- Wave 19: isolated TU per target / declaration experiment -----------
    {
        "key": "c64_exact",
        "src": "w19_c64_exact.cpp",
        "only": "copy64_init",
        "fp": "/fp:precise",
        "desc": "Copy64::Init as the __thiscall member (unit declaration)",
    },
    {
        "key": "c64_cdecl",
        "src": "w19_c64_cdecl.cpp",
        "only": "copy64_init",
        "fp": "/fp:precise",
        "desc": "Copy64::Init rewritten as a __cdecl free function (self first)",
    },
    {
        "key": "c64_x87",
        "src": "w19_c64_exact.cpp",
        "only": "copy64_init",
        "no_sse2": True,
        "fp": "/fp:precise",
        "desc": "Copy64::Init member compiled for x87 (target zero-stores are fldz/fsts)",
    },
    {
        "key": "bk_exact",
        "src": "w19_bk_exact.cpp",
        "only": "FUN_00bda3c0",
        "no_sse2": True,
        "fp": "/fp:precise",
        "desc": "FUN_00bda3c0 verbatim (no parameters -- nothing to correct)",
    },
    {
        "key": "fh_exact",
        "src": "w19_fh_exact.cpp",
        "only": "FUN_004fb8a0",
        "no_sse2": True,
        "fp": "/fp:precise",
        "desc": "FUN_004fb8a0 as the unit's __fastcall(src, v, out, arg2)",
    },
    {
        "key": "fh_cdecl",
        "src": "w19_fh_cdecl.cpp",
        "only": "FUN_004fb8a0",
        "no_sse2": True,
        "fp": "/fp:precise",
        "desc": "FUN_004fb8a0 with the same order declared __cdecl",
    },
    {
        "key": "fh_order",
        "src": "w19_fh_order.cpp",
        "only": "FUN_004fb8a0",
        "no_sse2": True,
        "fp": "/fp:precise",
        "desc": "FUN_004fb8a0 __cdecl with out first (target keeps out at [esp+4])",
    },
    {
        "key": "dd_exact",
        "src": "w19_dd_exact.cpp",
        "only": ["del_dtor_controls", "del_dtor_settings"],
        "no_rtti": True,
        "desc": "virtual dtors of the two DIALOG classes; deleting dtors generated",
    },
    {
        "key": "msg_exact",
        "src": "w19_msg_exact.cpp",
        "only": "msgproc_ach",
        "no_rtti": True,
        "desc": "MsgProc as the virtual member; callees modelled as the unit declares them",
    },
    {
        "key": "msg_cdecl",
        "src": "w19_msg_cdecl.cpp",
        "only": "msgproc_ach",
        "no_rtti": True,
        "desc": "MsgProc as a __cdecl free function (self first); same callee models",
    },
    {
        "key": "msg_natural",
        "src": "w19_msg_natural.cpp",
        "only": "msgproc_ach",
        "no_rtti": True,
        "desc": "MsgProc member with the two callees defined as natural __cdecl functions",
    },
    {
        "key": "msg_natural2",
        "src": "w19_msg_natural2.cpp",
        "only": "msgproc_ach",
        "no_rtti": True,
        "desc": "natural callees, MsgProc_UIM declared (hWnd, dialog, ...) instead of (dialog, hWnd, ...)",
    },
    {
        "key": "g_exact",
        "src": "w19_g_exact.cpp",
        "only": "FUN_004c31e0",
        "no_sse2": True,
        "fp": "/fp:precise",
        "desc": "FUN_004c31e0 as the unit's __fastcall(a, b, out)",
    },
    {
        "key": "g_cdecl",
        "src": "w19_g_cdecl.cpp",
        "only": "FUN_004c31e0",
        "no_sse2": True,
        "fp": "/fp:precise",
        "desc": "FUN_004c31e0 same order declared __cdecl",
    },
    {
        "key": "g_order",
        "src": "w19_g_order.cpp",
        "only": "FUN_004c31e0",
        "no_sse2": True,
        "fp": "/fp:precise",
        "desc": "FUN_004c31e0 __cdecl(out, a, b) -- out stays on the stack like the target",
    },
    {
        "key": "g_swap",
        "src": "w19_g_swap.cpp",
        "only": "FUN_004c31e0",
        "no_sse2": True,
        "fp": "/fp:precise",
        "desc": "FUN_004c31e0 __fastcall(b, a, out) -- target register assignment, callee-clean ret",
    },
    {
        "key": "g_expr",
        "src": "w19_g_expr.cpp",
        "only": "FUN_004c31e0",
        "no_sse2": True,
        "fp": "/fp:precise",
        "desc": "FUN_004c31e0 __fastcall(a, b, out) with the multiply written a*b (right operand scheduled first)",
    },
]

# /OPT experiments are run on this variant (the declaration-corrected one).
OPT_VARIANT = "order"
OPT_EXPERIMENTS = [
    ("ref_noicf", ["/OPT:REF", "/OPT:NOICF"]),
    ("ref_icf", ["/OPT:REF", "/OPT:ICF"]),
    ("noref_noicf", ["/OPT:NOREF", "/OPT:NOICF"]),
]

# Mirrors decomp_build.py defaults (/GS- matches the targets; /Oy is per source,
# see the individual probe TUs).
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


def variant_flags(v: dict) -> list[str]:
    """CL flags for a variant, honouring the owning unit's no_sse2 / /fp choice."""
    flags = list(CL_FLAGS)
    if v.get("no_sse2"):
        flags = [f for f in flags if f != "/arch:SSE2"]
    if v.get("fp"):
        flags = [f for f in flags if not f.startswith("/fp:")]
        flags.append(v["fp"])
    if v.get("no_rtti"):
        # The probe links /NODEFAULTLIB; a polymorphic class would otherwise
        # pull in the CRT's type_info vftable. RTTI does not affect codegen of
        # the destructor bodies being probed.
        flags = [f for f in flags if f != "/GR"]
        flags.append("/GR-")
    flags += v.get("extra_flags", [])
    return flags

MAP_RE = re.compile(r"^\s+([0-9a-f]{4}):([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{8})\s")
SEC_SYM_RE = re.compile(r"^\s*[0-9a-f]{8} <(.+)>:")
INSN_RE = re.compile(r"^\s*([0-9a-f]+):\s+((?:[0-9a-f]{2}\s+)+)")


def func_key(symbol: str) -> str | None:
    """Map a decorated symbol to a probe target key by its undecorated base name.

    Handles MSVC C++ (`?name@...`), __cdecl C (`_name`), __stdcall
    (`_name@N`) and __fastcall (`@name@N`) decoration. Deleting destructors
    normalize to `?_G<Class>` and are matched via an explicit `base` entry.
    """
    base = symbol
    if base.startswith(("?", "_", "@")):
        base = base[1:]
    base = base.split("@", 1)[0]
    return BASE_TO_KEY.get(base)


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


def compile_obj(cl: Path, src: str, out: str, gl: bool, env: dict, flags: list[str] | None = None) -> float:
    cmd = [str(WIBO), str(cl), *(flags or CL_FLAGS)]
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


def target_module(t: dict) -> str:
    return t.get("module", "Game.dll")


def target_obj(key: str) -> Path:
    return PROBE_DIR / f"target_{key}.obj"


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


def compare_single(cl: Path, src: str, prefix: str, keys: set[str], env: dict,
                   flags: list[str] | None = None) -> tuple[dict, float]:
    """Compile one TU without /GL and diff each probe function against the target."""
    dt = compile_obj(cl, src, f"{prefix}_st.obj", False, env, flags)
    funcs = extract_obj_functions(PROBE_DIR / f"{prefix}_st.obj")
    per: dict = {}
    for sym, data in funcs.items():
        k = func_key(sym)
        if k is None or k not in keys:
            continue
        tgt = TARGET_BY_KEY[k]
        craft_obj(PROBE_DIR / f"{prefix}_st_{k}.obj", tgt["symbol"], data)
        per[k] = objdiff(target_obj(k), PROBE_DIR / f"{prefix}_st_{k}.obj", tgt["symbol"])
    return per, dt


def compare_ltcg(link: Path, obj: str, dll: str, mapfile: str, opts: list[str],
                 prefix: str, keys: set[str], env: dict) -> tuple[dict, float, str]:
    """Link one /GL object with /LTCG and diff each probe function against the target."""
    dt, cmdline = link_dll(link, obj, dll, mapfile, opts, env)
    symbols = parse_map(PROBE_DIR / mapfile)
    pe = decomp_extract.PEImage(PROBE_DIR / dll)
    addrs = sorted(set(symbols.values()))
    per: dict = {}
    for sym, addr in symbols.items():
        k = func_key(sym)
        if k is None or k not in keys:
            continue
        # The map can list several symbols at one address (ICF aliases such as
        # ??_G / ??_E); the function ends at the next *distinct* address.
        nxt = next((a for a in addrs if a > addr), None)
        data = read_linked_function(pe, addr, nxt)
        tgt = TARGET_BY_KEY[k]
        craft_obj(PROBE_DIR / f"{prefix}_ltcg_{k}.obj", tgt["symbol"], data)
        r = objdiff(target_obj(k), PROBE_DIR / f"{prefix}_ltcg_{k}.obj", tgt["symbol"])
        r["linked_va"] = f"0x{addr:08x}"
        r["linked_size"] = len(data)
        per[k] = r
    return per, dt, cmdline


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--keep", action="store_true", help="keep intermediate .obj files")
    ap.add_argument("--target", action="append", metavar="KEY",
                    help=f"only verify this target (repeatable); one of: {', '.join(TARGET_BY_KEY)}")
    ap.add_argument("--variant", action="append", metavar="KEY",
                    help=f"only run this source variant (repeatable); one of: {', '.join(v['key'] for v in VARIANTS)}")
    args = ap.parse_args()

    if args.target:
        unknown = set(args.target) - set(TARGET_BY_KEY)
        if unknown:
            ap.error(f"unknown --target: {', '.join(sorted(unknown))}")
        keys = set(args.target)
    else:
        keys = set(TARGET_BY_KEY)
    variants = [v for v in VARIANTS if not args.variant or v["key"] in args.variant]
    if args.variant and not variants:
        ap.error("no variant matched --variant")

    PROBE_DIR.mkdir(parents=True, exist_ok=True)
    env, cl, link = msvc_env()
    results: dict = {
        "toolchain": {"cl": str(cl), "link": str(link), "wibo": str(WIBO)},
        "cl_flags": CL_FLAGS,
        "selected_targets": sorted(keys),
        "targets": {},
        "variants": {},
        "opt_experiments": {},
        "runtimes": {},
    }

    # --- target object per target (module-aware) ----------------------------
    target_pes: dict[str, decomp_extract.PEImage] = {}
    for t in TARGETS:
        if t["key"] not in keys:
            continue
        module = target_module(t)
        entry = {"address": f"0x{t['va']:x}", "symbol": t["symbol"], "size": t["size"]}
        decomp_extract.extract_unit(module, [entry], target_obj(t["key"]))
        if module not in target_pes:
            target_pes[module] = decomp_extract.PEImage(ROOT / "Spintires" / module)
        results["targets"][t["key"]] = {
            "va": f"0x{t['va']:08x}",
            "module": module,
            "size": t["size"],
            "tsv_size": t.get("tsv_size", t["size"]),
            "symbol": t["symbol"],
            "unit": t["unit"],
            "documented_before_percent": t["documented_before"],
            "unit_decl": t["unit_decl"],
            "order_decl": t["order_decl"],
            "bytes": target_pes[module].read_va(t["va"], t["size"]).hex(),
        }

    # --- per variant: single-TU baseline + /GL+/LTCG link --------------------
    for v in variants:
        vkey, src = v["key"], v["src"]
        # A variant may target specific functions (its TU defines only those
        # bodies); the rest of the selected targets are simply not compared.
        only = v.get("only")
        if isinstance(only, str):
            only = [only]
        vkeys = keys & set(only) if only else keys
        if not vkeys:
            continue
        entry: dict = {"desc": v["desc"], "src": src, "single": {}, "ltcg": {}}
        entry["only"] = only
        flags = variant_flags(v)
        entry["cl_flags"] = flags

        entry["single"], dt = compare_single(cl, src, vkey, vkeys, env, flags)
        results["runtimes"][f"{vkey}:compile_single"] = round(dt, 2)

        dt = compile_obj(cl, src, f"{vkey}_gl.obj", True, env, flags)
        results["runtimes"][f"{vkey}:compile_gl"] = round(dt, 2)
        entry["ltcg"], dt, cmdline = compare_ltcg(
            link, f"{vkey}_gl.obj", f"{vkey}.dll", f"{vkey}.map", ["/OPT:REF", "/OPT:NOICF"],
            vkey, vkeys, env)
        results["runtimes"][f"{vkey}:link_ltcg"] = round(dt, 2)
        entry["link_command"] = cmdline

        results["variants"][vkey] = entry

    # --- /OPT experiments on the declaration-corrected variant --------------
    opt_v = next((v for v in variants if v["key"] == OPT_VARIANT), None)
    if opt_v is not None:
        for name, opts in OPT_EXPERIMENTS:
            per, dt, cmdline = compare_ltcg(
                link, f"{OPT_VARIANT}_gl.obj", f"opt_{name}.dll", f"opt_{name}.map", opts,
                f"opt_{name}", keys, env)
            results["opt_experiments"][name] = {
                "opts": opts,
                "variant": OPT_VARIANT,
                "command": cmdline,
                "runtime_s": round(dt, 2),
                "functions": per,
            }

    filtered = bool(args.target or args.variant)
    results_file = PROBE_DIR / ("results.filtered.json" if filtered else "results.json")
    results_file.write_text(json.dumps(results, indent=2) + "\n")

    # --- report -------------------------------------------------------------
    # A filtered run is a per-function check, not a new full report.
    if not filtered:
        (PROBE_DIR / "REPORT.md").write_text(build_report(results), encoding="utf-8")
    print_summary(results)
    print(f"\nWrote {results_file}" + ("" if filtered else f" and {PROBE_DIR / 'REPORT.md'}"))

    if not args.keep:
        for pattern in ("*_st_*.obj", "*_ltcg_*.obj", "opt_*_*.obj"):
            for p in PROBE_DIR.glob(pattern):
                p.unlink()


def _pct(x: dict | None) -> str:
    if not x:
        return "n/a"
    p = x.get("percent")
    return "MATCH" if p == 100.0 else (f"{p:.1f}%" if p is not None else "n/a")


def _best(results: dict, key: str) -> tuple[str | None, dict | None]:
    best_key, best_val = None, None
    for vkey, v in results["variants"].items():
        r = v["ltcg"].get(key)
        if r and r.get("percent") is not None:
            if best_val is None or r["percent"] > best_val["percent"]:
                best_key, best_val = vkey, r
    return best_key, best_val


def build_report(results: dict) -> str:
    lines: list[str] = []
    add = lines.append
    add("# LTCG probe -- /GL + link.exe /LTCG whole-program pipeline")
    add("")
    add("Wave 18/19 research probe for `PROJECT.md` sections 5.5 / 8 item 3. "
        "`REPORT.md` and `results.json` are generated by `python3 tools/ltcg_probe.py`; "
        "the `probe_*.cpp` / `w19_*.cpp` sources are hand-written copies of the owning "
        "units' bodies (the units themselves are untouched).")
    add("")
    add("Per-function verification mode: `python3 tools/ltcg_probe.py --target <key>` "
        "(repeatable, add `--variant <key>` to narrow further). A filtered run writes "
        "`results.filtered.json` and leaves this report untouched.")
    add("")

    # ---- verdict -----------------------------------------------------------
    order_matches = [
        k for k in results["targets"]
        if (r := results["variants"].get("order", {}).get("ltcg", {}).get(k)) and r.get("percent") == 100.0
    ]
    all_matches = [k for k in results["targets"] if _best(results, k)[1] and _best(results, k)[1].get("percent") == 100.0]
    add("## Verdict")
    add("")
    add("**LTCG stays a narrow verification mode: it recovers argument order for caller-clean "
        "`ret` helpers, and Wave 19 finds no MATCH outside that family.**")
    add("")
    add("- The Wave 9 residual on `fill_*` was **parameter order**, not register "
        "allocation. The units had reverse-engineered the declaration from the target "
        "prologue (`__fastcall(val, last, first)`); the order that reproduces the target "
        "is the standard-library one `(first, last, val)`. Under `__cdecl` the first "
        "declared parameter is the one at `[ebp+8]`, so the target's "
        "`mov eax, [ebp+8]` says `first` was declared first, and LTCG then puts `last` "
        "in EDX and `val` in ECX -- exactly the target.")
    add(f"- Targets reaching MATCH in the `order` variant: "
        f"{', '.join(f'`{k}`' for k in order_matches) if order_matches else 'none'}.")
    add(f"- Targets reaching MATCH in any variant: "
        f"{', '.join(f'`{k}`' for k in all_matches) if all_matches else 'none'}.")
    add("- The MATCH is not caller luck: `ordermulti` (several callers of different "
        "register shapes) still matches, and `/OPT:REF`, `/OPT:ICF`, `/OPT:NOREF` do not "
        "change the result.")
    add("- `orderexport` (the callee itself exported) stays at the plain-`__cdecl` score: "
        "LTCG only rewrites *internal* functions, consistent with the targets being "
        "internal helpers.")
    add("- LTCG still does **not** convert a callee-clean declaration into a "
        "caller-clean one: the `exact` variant keeps `ret 4` and the single-TU numbers. "
        "The target's plain `ret` means the original source was declared caller-clean.")
    add("- Three probe targets also uncovered `functions.tsv` size truncations "
        "(`fill_28`, `uninit_fill_n_28`, `fill_rope52`: each documented size stops 3 bytes "
        "before the final `pop`/`ret`); the probe uses the verified real size.")
    add("- `copy_backward_u32` remains a source-body problem (count-based ESI/EDI loop), "
        "not an LTCG problem; it is kept only as a documented negative control.")
    add("")
    add("### Wave 19 candidate set -- none reaches MATCH")
    add("")
    add("- `iscleared` (0x100d4770, sanity check): MATCH in `cdecl` -- the Wave 9 positive "
        "still holds with the current script.")
    add("- `copy64_init` (0x00505980): best single-TU is 92.9% compiled for x87 "
        "(`c64_x87`, target zero-stores are `fldz`/`fsts`); LTCG is 43.8% at best and "
        "moves `this` from ECX to EAX, so it is not addressable.")
    add("- `FUN_00bda3c0` (0x00bda3c0): 91.8% single-TU and 91.8% LTCG -- no parameters, "
        "so LTCG has nothing to rewrite; the residual is x87 load/store scheduling.")
    add("- `FUN_004fb8a0` (0x004fb8a0): best is 92.3% single-TU (`fh_exact`); LTCG drops "
        "to 73.9% by removing the stack argument. The target is callee-clean `ret 8`, "
        "outside the caller-clean family; one x87 issue slot remains.")
    add("- `del_dtor_controls` / `del_dtor_settings` (0x10014f80 / 0x10032710): confirmed "
        "blocked. LTCG keeps `this` in ECX for the complete destructor, so the deleting "
        "destructor is `call ??1` without the target's `push esi` / `push esi`; the "
        "target's `push esi; mov esi,ecx; push esi` needs the callee rewritten to "
        "stack-`this`, which does not happen for the reconstructed (stub) dtors.")
    add("- `msgproc_ach` (0x10011930): best 94.5% (`msg_natural2`). LTCG reproduces the "
        "scroll call's ECX=scrollbar / EAX=delta, but not the MsgProc_UIM call (target "
        "EAX=dialog + four stack args; probe registers three args and cleans 0xc). The "
        "real callee is 1000 B and not reconstructed, so this is a lower bound.")
    add("- `FUN_004c31e0` (0x004c31e0): best 90.0% single-TU (`g_exact` / `g_swap` / "
        "`g_expr`); LTCG is 87.5% and moves all three pointers into registers "
        "(ECX/EDX/EAX) while the target keeps `out` on the stack. No reference to the "
        "target VA exists anywhere in the exe, so LTCG could not have derived its "
        "convention from call sites -- this is an orphaned custom-ABI leaf.")
    add("- A lower LTCG score is useful evidence too: it refutes a proposed declaration "
        "correction (`fh_cdecl`, `fh_order`, `msg_cdecl`, `g_order` are all worse than "
        "the unit declaration or its natural variant).")
    add("")
    add("## Recommended policy for Wave 20")
    add("")
    add("1. Keep single-TU matching as the default and the only byte gate.")
    add("2. Probe only when the target epilogue is a plain caller-clean `ret`, the body is "
        "close, and the hypothesis is **parameter order / convention**. A MATCH verifies "
        "the source; a worse score refutes the hypothesis.")
    add("3. Do not probe callee-clean `ret N` targets (`FUN_004fb8a0`), parameterless x87 "
        "helpers (`FUN_00bda3c0`), or compiler-generated deleting dtors: LTCG has no "
        "declaration to rewrite and the result only repeats (or worsens) the single-TU "
        "residual.")
    add("4. For call-site-driven conventions whose callees are large and not reconstructed "
        "(`msgproc_ach`), treat the probe as a lower bound -- do not declare the function "
        "blocked on a non-MATCH alone.")
    add("5. If the probe MATCHes with the natural order, record the evidence in the owning "
        "unit's blocked note -- do not change the unit's declared symbol (the annotated "
        "mangled name is what pairs the function).")
    add("6. Do not add /GL+/LTCG to the build or the gate: its bytes depend on the whole "
        "link set and it is not reproducible per unit.")
    add("7. When a target size is a `functions.tsv` truncation, use an explicit `size=` "
        "in the unit backed by `tools/decomp_inspect.py` output.")
    add("")

    # ---- targets -----------------------------------------------------------
    add("## Target functions")
    add("")
    add("| key | VA | module | size | owning unit | documented single-TU % |")
    add("| --- | --- | --- | ---: | --- | ---: |")
    for k, t in results["targets"].items():
        size = f"{t['size']}"
        if t["tsv_size"] != t["size"]:
            size += f" (tsv {t['tsv_size']})"
        add(f"| `{k}` | `{t['va']}` | `{t['module']}` | {size} | `{t['unit']}` | {t['documented_before_percent']}% |")
    add("")
    truncated = [f"`{k}` ({t['tsv_size']} -> {t['size']})" for k, t in results["targets"].items()
                 if t["tsv_size"] != t["size"]]
    if truncated:
        add("Sizes marked `(tsv N)` are `functions.tsv` **truncations**, verified with "
            "`tools/decomp_inspect.py` against the real function extent (the documented size "
            "stops before the final `pop`/`ret`): " + ", ".join(truncated) + ". The probe uses "
            "the real size; the owning units were not modified.")
        add("")

    # ---- per-function tables ----------------------------------------------
    variant_keys = list(results["variants"])
    shared_variants = [v for v in variant_keys if not results["variants"][v].get("only")]
    add("## Per-function results -- single-TU baseline (objdiff fuzzy match)")
    add("")
    add("Shared Wave 18 variants (the Wave 19 variants are scoped to one function each "
        "and appear in the Wave 19 table below):")
    add("")
    add("| function | documented 1-TU | " + " | ".join(f"{v}" for v in shared_variants) + " |")
    add("| --- | ---: | " + " | ".join("---:" for _ in shared_variants) + " |")
    for k in results["targets"]:
        if not any(results["variants"][v]["single"].get(k) for v in shared_variants):
            continue
        t = results["targets"][k]
        cells = [_pct(results["variants"][v]["single"].get(k)) for v in shared_variants]
        add(f"| `{k}` | {t['documented_before_percent']}% | " + " | ".join(cells) + " |")
    add("")
    add("## Per-function results -- linked /LTCG chunk (objdiff fuzzy match)")
    add("")
    add("| function | " + " | ".join(f"{v}" for v in shared_variants) + " | best LTCG |")
    add("| --- | " + " | ".join("---:" for _ in shared_variants) + " | ---: |")
    for k in results["targets"]:
        if not any(results["variants"][v]["single"].get(k) for v in shared_variants):
            continue
        cells = [_pct(results["variants"][v]["ltcg"].get(k)) for v in shared_variants]
        bk, bv = _best(results, k)
        best = _pct(bv) + (f" (`{bk}`)" if bk and bv and bv.get("percent") != 100.0 else "")
        add(f"| `{k}` | " + " | ".join(cells) + f" | {best} |")
    add("")
    add("`exact` = unit declarations verbatim; `cdecl` = the same (register-derived) "
        "parameter order declared `__cdecl`; `order` = `__cdecl` with the natural "
        "`(first, last, val)` / `(dest, count, val)` order; `ordermulti` = `order` with "
        "several caller shapes; `orderexport` = `order` with the callee exported; "
        "`ctx`/`ctxexport`/`multi` = caller-shape experiments from Wave 9.")
    add("")

    # ---- Wave 19 compact table --------------------------------------------
    add("## Wave 19 candidates -- before -> LTCG best")
    add("")
    add("| function | documented 1-TU | exact 1-TU | best 1-TU (variant) | exact LTCG | best LTCG (variant) |")
    add("| --- | ---: | ---: | ---: | ---: | ---: |")
    for k, t in results["targets"].items():
        applicable = [v for v in variant_keys
                      if (o := results["variants"][v].get("only")) is None or k in o]
        # Only the targets that have a scoped Wave 19 variant belong here.
        if not any(results["variants"][v].get("only") for v in applicable):
            continue
        if not any(results["variants"][v]["single"].get(k) for v in applicable):
            continue
        exact_key = next((v for v in applicable if v.endswith("_exact")), None)
        sb = max(((v, results["variants"][v]["single"].get(k)) for v in applicable
                  if results["variants"][v]["single"].get(k)),
                 key=lambda p: p[1]["percent"], default=(None, None))
        lb = max(((v, results["variants"][v]["ltcg"].get(k)) for v in applicable
                  if results["variants"][v]["ltcg"].get(k)),
                 key=lambda p: p[1]["percent"], default=(None, None))
        exact_single = _pct(results["variants"][exact_key]["single"].get(k)) if exact_key else "n/a"
        exact_ltcg = _pct(results["variants"][exact_key]["ltcg"].get(k)) if exact_key else "n/a"
        add(f"| `{k}` | {t['documented_before_percent']}% | {exact_single} "
            f"| {_pct(sb[1])} (`{sb[0]}`) | {exact_ltcg} | {_pct(lb[1])} (`{lb[0]}`) |")
    add("")

    # ---- declaration corrections ------------------------------------------
    add("## Declaration corrections")
    add("")
    add("| function | unit declaration (before) | corrected declaration | best LTCG |")
    add("| --- | --- | --- | ---: |")
    for k in results["targets"]:
        t = results["targets"][k]
        bk, bv = _best(results, k)
        add(f"| `{k}` | `{t['unit_decl']}` | `{t['order_decl']}` | {_pct(bv)} (`{bk}`) |")
    add("")
    add("`copy_backward_u32`'s natural declaration is listed for completeness but is not "
        "probed in `order`: the target body is a count-based loop the current source does "
        "not produce, so LTCG cannot help until the body is fixed. `iscleared`'s correction "
        "is verified in `cdecl` (the member rewritten as a free function). For the Wave 19 "
        "targets `order_decl` is the tested correction where one exists; `FUN_00bda3c0` "
        "and the deleting destructors have no source declaration to correct.")
    add("")

    # ---- per-function detail ----------------------------------------------
    add("## Per-function detail")
    add("")
    for k in results["targets"]:
        t = results["targets"][k]
        bk, bv = _best(results, k)
        add(f"### `{k}` -- best `{bk}`: {_pct(bv)} "
            f"(target {t['size']} B, probe {bv.get('size') if bv else '?'} B)")
        add("")
        if bv and bv.get("percent") == 100.0 and not bv.get("diffs"):
            add("Byte-identical after objdiff relocation handling.")
            add("")
        add("| variant | LTCG % | residual (target -> probe) |")
        add("| --- | ---: | --- |")
        for vkey, v in results["variants"].items():
            r = v["ltcg"].get(k)
            if not r:
                continue
            if r.get("percent") == 100.0:
                residual = "none (MATCH)"
            else:
                residual = "; ".join(
                    f"`{d['target'] or '(missing)'}` -> `{d['probe'] or '(missing)'}`"
                    for d in r.get("diffs", [])[:4]) or "n/a"
            add(f"| `{vkey}` | {_pct(r)} | {residual} |")
        add("")

    # ---- OPT experiments ---------------------------------------------------
    if results["opt_experiments"]:
        opt_keys = [k for k in results["targets"]
                    if any(k in exp["functions"] for exp in results["opt_experiments"].values())]
        add(f"## /OPT experiments (`{OPT_VARIANT}` variant)")
        add("")
        add("| link options | " + " | ".join(opt_keys) + " |")
        add("| --- | " + " | ".join("---:" for _ in opt_keys) + " |")
        for name, exp in results["opt_experiments"].items():
            cells = [_pct(exp["functions"].get(k)) for k in opt_keys]
            add(f"| `{' '.join(exp['opts'])}` | " + " | ".join(cells) + " |")
        add("")
        add("`/OPT:ICF` and `/OPT:REF` do not change these functions (they are distinct and "
            "reachable), so the MATCH does not depend on link-option luck.")
        add("")

    # ---- mechanism ---------------------------------------------------------
    add("## What the LTCG output actually looks like")
    add("")
    add("The target prologues all start the same way (`fill_48` shown):")
    add("")
    add("```asm")
    add("100b24f0: push ebp")
    add("100b24f1: mov  ebp, esp")
    add("100b24f3: mov  eax, [ebp+0x8]    ; first  -> EAX from the stack")
    add("100b24f6: cmp  edx, eax          ; last   -> EDX")
    add("100b24f8: je   ...")
    add("100b2500: movq xmm0, [ecx]        ; val    -> ECX")
    add("```")
    add("")
    add("The first declared parameter always occupies `[ebp+8]` under `__cdecl`, and "
        "LTCG promotes the others into registers: with `(val, last, first)` it keeps "
        "`val` on the stack (`mov ecx, [ebp+8]`) and promotes `first` to EAX; with "
        "`(first, last, val)` it keeps `first` on the stack (`mov eax, [ebp+8]`) and "
        "promotes `val` to ECX -- the target assignment. So the argument order is "
        "source-level information we can recover and verify.")
    add("")
    add("`iscleared` is the Wave 9 positive that still holds: a plain `__cdecl` "
        "member-style body with one ordinary caller reproduces the target's 54 bytes "
        "(`this` in ECX, `iskey` on the stack, caller-clean `ret`).")
    add("")
    add("Wave 19 shows the other side of the same mechanism: without a declaration-order "
        "ambiguity LTCG can move further away from the target. `Copy64::Init` gets `this` "
        "in EAX instead of ECX, `FUN_004fb8a0` loses its stack argument, `FUN_004c31e0` "
        "gets all three pointers in registers, and the deleting destructors keep the "
        "complete destructor in ECX. The target bytes only appear when the source "
        "declaration constrains LTCG to the same assignment (the `order` family).")
    add("")

    # ---- commands ----------------------------------------------------------
    add("## Commands (run by the script, cwd = `decomp/build/ltcg_probe`)")
    add("")
    add("```")
    add("wibo .tools/msvc9/VC/bin/cl.exe /nologo /c /O2 /Oi /Gy /GR /EHsc /MD /arch:SSE2 /fp:fast /GS- [/GL] /Fo<obj> <src>")
    for vkey, v in results["variants"].items():
        if v.get("link_command"):
            add(v["link_command"].replace(str(ROOT) + "/", ""))
    for name, exp in results["opt_experiments"].items():
        add(exp["command"].replace(str(ROOT) + "/", ""))
    add("```")
    add("")
    add("Environment is the one `tools/decomp_build.py::_build_msvc9_env` produces "
        "(`PATH` -> VC/bin, `INCLUDE` -> VC/include + WinSDK/Include, `LIB` -> VC/lib + "
        "WinSDK/Lib). `/NOENTRY` + `/NODEFAULTLIB` link cleanly because the probe bodies "
        "import nothing (the float copy defines the CRT's `_fltused` flag itself).")
    add("")
    add("`/arch:SSE2` + `/fp:fast` are the project defaults. A variant whose owning unit "
        "is `no_sse2` or `/fp:precise` (the exe FP helpers) is compiled with that unit's "
        "flags instead; the exact per-variant list is stored as `cl_flags` in "
        "`results.json`.")
    add("")
    add("Runtimes (wibo is fast here because the probe is tiny; a real multi-TU chunk will scale):")
    add("")
    add("| step | seconds |")
    add("| --- | ---: |")
    for k, v in results["runtimes"].items():
        add(f"| `{k}` | {v} |")
    add("")

    # ---- caveats -----------------------------------------------------------
    add("## Blockers / caveats")
    add("")
    add("1. LTCG's convention assignment is whole-program and non-hermetic: the linked "
        "bytes depend on the full link set. This probe is a verification aid, not a "
        "replacement for the single-TU byte gate.")
    add("2. The parameter order is only verifiable when the function's target prologue "
        "shows which argument stayed on the stack; functions with all arguments in "
        "registers give no such evidence.")
    add("3. `copy_backward_u32`'s low score is a source-body problem (the target is a "
        "count-based ESI/EDI loop); it should not be read as an LTCG result.")
    add("4. Each variant uses its owning unit's `/arch` and `/fp` flags; `/Oy-` is applied "
        "per source (the Wave 18 targets keep a frame pointer, the Wave 19 leaf helpers do "
        "not).")
    add("5. The deleting-destructor probe models the complete destructors as empty "
        "`noinline` bodies (the real ones are 309 B / 132 B) and is compiled `/GR-` to "
        "link against `/NODEFAULTLIB`. It can only show whether LTCG chooses stack-`this` "
        "for the callee; it does not reproduce the real destructor bodies.")
    add("6. Only one TU is linked per variant, so these numbers are a lower bound on "
        "what a full-program link could do, not a guarantee.")
    add("")
    return "\n".join(lines)


def print_summary(results: dict) -> None:
    print("\n=== LTCG probe ===")
    for vkey, v in results["variants"].items():
        parts = [f"{k}={_pct(r)}" for k, r in v["ltcg"].items()]
        print(f"  {vkey:10s} LTCG: " + ", ".join(parts))
        parts = [f"{k}={_pct(r)}" for k, r in v["single"].items()]
        print(f"  {vkey:10s} 1-TU: " + ", ".join(parts))


if __name__ == "__main__":
    main()
