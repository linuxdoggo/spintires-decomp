"""Bounded single-turn improvement pipeline for existing non-100% decomp functions.

Reuses worker.py (single-turn tool-less DeepSeek Flash ACP), batch.py body
extraction/validation, permute.py offline permutations, quality.py screening,
and Bubblewrap offline compilation isolation (isolated_score.py pattern).
"""
from __future__ import annotations

import argparse
from concurrent.futures import ThreadPoolExecutor, as_completed
import difflib
import hashlib
from io import StringIO
import json
import os
from pathlib import Path
import re
import shutil
import signal
import sqlite3
import subprocess
import sys
import tempfile

import albedo_usage
from agents import ROOT, decomp_build
import batch
from handoff import FUNC_RE, build_unit
import isolated_score
import permute
import quality
import selector
import triage
import worker

PROMPT_LIMIT = 16000
CONTEXT_BUDGET = 2800
DIFF_BUDGET = 2800
MAX_BATCH_SIZE = 4
MAX_WORKERS = 4
SANDBOX_TIMEOUT = 180

_CPP_KEYWORDS = frozenset({
    "auto", "bool", "break", "case", "catch", "char", "class", "const",
    "const_cast", "continue", "default", "delete", "do", "double",
    "dynamic_cast", "else", "enum", "explicit", "extern", "false", "float",
    "for", "friend", "goto", "if", "inline", "int", "long", "mutable",
    "namespace", "new", "operator", "private", "protected", "public",
    "register", "reinterpret_cast", "return", "short", "signed", "sizeof",
    "static", "static_cast", "struct", "switch", "template", "this", "throw",
    "true", "try", "typedef", "typename", "union", "unsigned", "using",
    "virtual", "void", "volatile", "while",
    "__cdecl", "__stdcall", "__thiscall", "__fastcall",
    "u8", "u16", "u32", "u64", "s8", "s16", "s32", "s64", "f32", "f64",
    "i8", "i16", "i32", "i64", "size_t", "ptrdiff_t", "intptr_t", "uintptr_t",
    "DWORD", "WORD", "BYTE", "BOOL", "UINT", "ULONG", "LONG", "HANDLE", "LPVOID",
})

_INCLUDE_RE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
_IDENT_RE = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\b")
_FORBIDDEN_BODY_RE = re.compile(r"#|\\|//|/\*|__|\b(asm|volatile)\b")


def _sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def _sha256_file(path: Path) -> str:
    return _sha256_bytes(path.read_bytes())


def dirty_sources(root: Path = ROOT) -> set[Path]:
    """Return resolved paths of dirty files under decomp/src (empty if not a git repo)."""
    res = subprocess.run(
        ["git", "status", "--porcelain", "--", "decomp/src"],
        cwd=root,
        stdout=subprocess.PIPE,
        stderr=subprocess.DEVNULL,
        text=True,
    )
    if res.returncode != 0:
        return set()
    dirty: set[Path] = set()
    for line in res.stdout.splitlines():
        if len(line) < 4:
            continue
        rel = line[3:].strip()
        if " -> " in rel:
            rel = rel.split(" -> ", 1)[1].strip()
        rel = rel.strip('"')
        dirty.add((root / rel).resolve())
    return dirty


def load_report(root: Path = ROOT) -> dict:
    path = root / "decomp/build/report.json"
    if not path.is_file():
        raise FileNotFoundError(
            f"Missing {path}. Run `python3 tools/decomp_build.py` or pass `--unit <unit>`."
        )
    return json.loads(path.read_text(encoding="utf-8"))


def _blocked_vas_by_module(root: Path, modules: set[str], vas_by_module: dict[str, set[int]]) -> dict[str, set[int]]:
    blocked: dict[str, set[int]] = {}
    orig_root = selector.ROOT
    try:
        selector.ROOT = root
        for mod in modules:
            index = {va: {"bytes": 1} for va in vas_by_module.get(mod, ())}
            blocked[mod] = selector.load_documented_blockers(mod, index)
    finally:
        selector.ROOT = orig_root
    return blocked


def select_candidates(
    root: Path = ROOT,
    *,
    report: dict | None = None,
    unit: str | None = None,
    symbol: str | None = None,
    module: str | None = None,
    min_score: float = 0.0,
    max_score: float = 100.0,
    min_size: int = 1,
    max_size: int = 1024,
    order: str = "low-score",
    allow_dirty: bool = False,
    include_blocked: bool = False,
) -> list[dict]:
    """Select and rank editable existing non-100% functions from report.json."""
    if order not in ("low-score", "near-miss", "smallest"):
        raise ValueError(f"Unknown order: {order}")

    if report is None:
        if unit is not None and not (root / "decomp/build/report.json").is_file():
            build_unit(root, unit)
            single = root / "decomp/build/single_unit" / unit.replace("/", "__") / "report.json"
            report = json.loads(single.read_text(encoding="utf-8"))
        else:
            report = load_report(root)

    dirty = set() if allow_dirty else dirty_sources(root)

    raw_items: list[dict] = []
    vas_by_module: dict[str, set[int]] = {}
    text_cache: dict[Path, str] = {}
    ann_cache: dict[tuple[Path, str], dict[str, dict]] = {}

    for urow in report.get("units", []):
        uname = urow.get("name", "")
        if unit is not None and uname != unit:
            continue
        meta = urow.get("metadata") or {}
        src_rel = meta.get("source_path")
        if not src_rel:
            continue
        src_path = (root / "decomp" / src_rel).resolve()
        if not src_path.is_file():
            continue
        if src_path in dirty:
            continue

        if src_path not in text_cache:
            text_cache[src_path] = src_path.read_text(encoding="utf-8", errors="ignore")
        text = text_cache[src_path]

        umod = None
        for line in text.splitlines():
            m = FUNC_RE.match(line)
            if m:
                umod = m[1]
                break
        if not umod:
            continue
        if module is not None and umod != module:
            continue

        cache_key = (src_path, umod)
        if cache_key not in ann_cache:
            entries = decomp_build.parse_annotations(src_path, umod)
            ann_cache[cache_key] = {e["symbol"]: e for e in entries}
        annotations = ann_cache[cache_key]

        for fn in urow.get("functions", []):
            sym = fn.get("name", "")
            if symbol is not None and sym != symbol:
                continue
            score = float(fn.get("fuzzy_match_percent", 0.0))
            if score >= 100.0:
                continue
            if score < min_score or (max_score < 100.0 and score > max_score):
                continue
            size = int(fn.get("size", 0))
            if size < min_size or size > max_size:
                continue
            ann = annotations.get(sym)
            if not ann:
                continue
            try:
                batch.bodies(text, [sym])
            except ValueError:
                continue
            va_str = ann["address"]
            va_int = int(va_str, 16)
            vas_by_module.setdefault(umod, set()).add(va_int)
            raw_items.append({
                "unit": uname,
                "module": umod,
                "source": src_rel,
                "symbol": sym,
                "address": va_str,
                "va": va_int,
                "size": size,
                "score": round(score, 2),
                "demangled": (fn.get("metadata") or {}).get("demangled_name") or sym,
            })

    if not include_blocked and symbol is None and raw_items:
        blocked = _blocked_vas_by_module(root, set(vas_by_module), vas_by_module)
        raw_items = [c for c in raw_items if c["va"] not in blocked.get(c["module"], set())]

    if order == "low-score":
        raw_items.sort(key=lambda c: (c["score"], c["size"], c["unit"], c["va"]))
    elif order == "near-miss":
        raw_items.sort(key=lambda c: (-c["score"], c["size"], c["unit"], c["va"]))
    else:
        raw_items.sort(key=lambda c: (c["size"], c["score"], c["unit"], c["va"]))

    return raw_items


def plan_batches(candidates: list[dict], *, limit: int = 3, batch_size: int = 3) -> list[dict]:
    """Group ranked candidates by unit (up to batch_size per unit, limit units total)."""
    if not 1 <= batch_size <= MAX_BATCH_SIZE:
        raise ValueError(f"batch_size must be 1..{MAX_BATCH_SIZE}")
    if limit < 1:
        raise ValueError("limit must be positive")

    by_unit: dict[str, dict] = {}
    unit_order: list[str] = []
    for cand in candidates:
        uname = cand["unit"]
        if uname not in by_unit:
            if len(unit_order) >= limit:
                continue
            unit_order.append(uname)
            by_unit[uname] = {
                "unit": uname,
                "module": cand["module"],
                "source": cand["source"],
                "candidates": [],
            }
        bucket = by_unit[uname]["candidates"]
        if len(bucket) < batch_size:
            bucket.append(cand)
    return [by_unit[u] for u in unit_order]


def format_plan(batches: list[dict]) -> str:
    if not batches:
        return "No eligible non-100% functions found."
    lines = []
    total_fns = 0
    for idx, b in enumerate(batches, 1):
        cands = b["candidates"]
        total_fns += len(cands)
        lines.append(f"Batch {idx}: {b['unit']} ({b['module']}, decomp/{b['source']}, {len(cands)} fn)")
        for c in cands:
            lines.append(
                f"  {c['score']:6.2f}%  {c['size']:4d}B  {c['address']}  {c['demangled']}"
            )
    lines.append(f"{len(batches)} batches, {total_fns} functions")
    return "\n".join(lines)


def _find_brace_block(text: str, start: int) -> tuple[int, int] | None:
    open_brace = text.find("{", start)
    if open_brace < 0:
        return None
    depth = 0
    for i in range(open_brace, len(text)):
        ch = text[i]
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
            if depth == 0:
                end = i + 1
                if end < len(text) and text[end] == ";":
                    end += 1
                return start, end
    return None


def _extract_named_decls(text: str, names: list[str], seen: set[str]) -> list[str]:
    snippets: list[str] = []
    for name in names:
        if name in seen:
            continue
        pat = re.compile(rf"(?:^|\n)[ \t]*(?:struct|class|union|enum)\s+{re.escape(name)}\b[^{{;]*\{{")
        m = pat.search(text)
        if not m:
            continue
        block = _find_brace_block(text, m.start() + (1 if text[m.start()] == "\n" else 0))
        if block:
            chunk = text[block[0]:block[1]].strip()
            if len(chunk) <= 1400:
                seen.add(name)
                snippets.append(chunk)
    return snippets


def extract_type_context(
    source_text: str,
    spans: dict[str, tuple[int, int, str]],
    root: Path,
    budget: int = CONTEXT_BUDGET,
) -> str:
    """Collect compact struct/class definitions referenced by target function signatures."""
    names: list[str] = []
    seen_names: set[str] = set()
    for _, _, definition in spans.values():
        sig = definition.split("{", 1)[0]
        for ident in _IDENT_RE.findall(sig):
            if ident not in _CPP_KEYWORDS and ident not in seen_names:
                seen_names.add(ident)
                names.append(ident)
    if not names:
        return ""

    search_texts = [source_text]
    inc_root = root / "decomp/include"
    for rel in _INCLUDE_RE.findall(source_text[:4000]):
        hdr = inc_root / rel
        if hdr.is_file():
            search_texts.append(hdr.read_text(encoding="utf-8", errors="ignore"))

    collected: list[str] = []
    found: set[str] = set()
    used = 0
    for txt in search_texts:
        for snip in _extract_named_decls(txt, names, found):
            if used + len(snip) + 2 > budget:
                break
            collected.append(snip)
            used += len(snip) + 2
    return "\n\n".join(collected)


def format_diff_excerpt(diff_text: str, max_chars: int = DIFF_BUDGET) -> str:
    """Trim objdiff text via triage.excerpt with safe fallback and length bound."""
    try:
        out = triage.excerpt(diff_text)
    except ValueError:
        out = diff_text.strip()
    if len(out) <= max_chars:
        return out
    marker = "\nBASE ("
    idx = out.find(marker)
    if idx > 0:
        half = max_chars // 2 - 20
        target_part = out[:idx]
        base_part = out[idx + 1:]
        if len(target_part) > half:
            target_part = target_part[:half].rsplit("\n", 1)[0] + "\n  ... (truncated)"
        if len(base_part) > half:
            base_part = base_part[:half].rsplit("\n", 1)[0] + "\n  ... (truncated)"
        return target_part + "\n" + base_part
    return out[: max_chars - 20].rsplit("\n", 1)[0] + "\n  ... (truncated)"


def build_prompt(
    batch_info: dict,
    source_text: str,
    spans: dict[str, tuple[int, int, str]],
    annotations: dict[str, dict],
    diffs: dict[str, str],
    scores: dict[str, float],
    root: Path,
    *,
    max_chars: int = PROMPT_LIMIT,
    prior_feedback: dict[str, list[str]] | None = None,
) -> tuple[str, list[str]]:
    """Build a bounded proposal-only prompt; returns (prompt, included_symbols)."""
    header = (
        "Answer directly. No tools, file access, shell or external actions.\n"
        "Improve existing MSVC 9.0 SP1 x86 C++03 function bodies to match retail bytes.\n"
        "A local offline Bubblewrap harness will compile and score every proposal.\n"
        'Return ONLY a JSON object mapping each listed address string (e.g. "0x008284c0")\n'
        "to an array of up to three distinct alternative bodies as escaped strings including\n"
        "outer braces. No signatures, comments, preprocessor directives, asm, volatile,\n"
        "artificial barriers, raw code bytes, stubs, or fake types. Preserve semantics, ABI,\n"
        "and existing field names. Use [] if blocked.\n"
        "TARGET is retail, BASE is current compiled output. !! marks objdiff differences.\n"
        "Fix the earliest structural wall first (referent -> call-set -> control flow ->\n"
        "evaluation order / local lifetimes / register schedule). Keep answer concise."
    )

    module = batch_info["module"]
    target_syms = [c["symbol"] for c in batch_info["candidates"] if c["symbol"] in spans]
    ctx = extract_type_context(source_text, {s: spans[s] for s in target_syms}, root)

    def _render_entry(sym: str, diff_limit: int) -> str:
        _, _, definition = spans[sym]
        va = annotations[sym]["address"]
        sz = annotations[sym]["size"]
        sc = scores.get(sym, 0.0)
        ex = format_diff_excerpt(diffs[sym], max_chars=diff_limit)
        lines = [f"{module} {va} (current={sc:.2f}%, size={sz}B)", definition, ex]
        if prior_feedback and prior_feedback.get(sym):
            notes = "; ".join(prior_feedback[sym][:3])
            lines.append(f"Previous round notes: {notes}")
        return "\n".join(lines)

    for cur_ctx, diff_lim in (
        (ctx, DIFF_BUDGET),
        (ctx[:1400], 2000),
        ("", 1600),
        ("", 900),
    ):
        parts = [header]
        if cur_ctx:
            parts.append("Relevant type declarations:\n" + cur_ctx)
        included: list[str] = []
        total = sum(len(p) + 2 for p in parts)
        for sym in target_syms:
            block = _render_entry(sym, diff_lim)
            if total + len(block) + 2 <= max_chars:
                parts.append(block)
                included.append(sym)
                total += len(block) + 2
        if included:
            return "\n\n".join(parts), included

    raise ValueError("Target batch exceeds prompt character budget even when trimmed")


def parse_proposals(
    reply: str,
    spans: dict[str, tuple[int, int, str]],
    annotations: dict[str, dict],
) -> tuple[dict[str, list[str]], list[str]]:
    """Parse JSON reply into {symbol: [valid_body, ...]} plus warning list."""
    raw = reply.strip()
    if raw.startswith("```"):
        lines = raw.splitlines()
        if lines and lines[0].startswith("```"):
            lines = lines[1:]
        if lines and lines[-1].strip() == "```":
            lines = lines[:-1]
        raw = "\n".join(lines).strip()
    data = json.loads(raw)
    if not isinstance(data, dict):
        raise ValueError("Expected JSON object mapping address strings to body arrays")

    addr_to_sym = {annotations[s]["address"].lower(): s for s in spans}
    accepted: dict[str, list[str]] = {}
    warnings: list[str] = []

    for addr, options in data.items():
        key = str(addr).strip().lower()
        sym = addr_to_sym.get(key)
        if not sym:
            warnings.append(f"Ignored unknown address {addr!r}")
            continue
        if not isinstance(options, list):
            warnings.append(f"{addr}: expected list of bodies")
            continue
        sig_prefix = spans[sym][2].split("{", 1)[0]
        seen_bodies: set[str] = set()
        valid: list[str] = []
        for body in options[:3]:
            if not isinstance(body, str) or len(body) > 4096:
                warnings.append(f"{addr}: skipped oversized/non-string body")
                continue
            body = body.strip()
            if (
                not body.startswith("{")
                or not body.endswith("}")
                or _FORBIDDEN_BODY_RE.search(body)
            ):
                warnings.append(f"{addr}: skipped forbidden/malformed body")
                continue
            depth = 0
            escaped = False
            for i, ch in enumerate(body):
                depth += (ch == "{") - (ch == "}")
                if depth < 1 and i != len(body) - 1:
                    escaped = True
                    break
            if escaped or depth != 0:
                warnings.append(f"{addr}: skipped unbalanced body")
                continue
            issues = quality.check(sig_prefix + body + "\n")
            if issues:
                warnings.append(f"{addr}: quality rejected ({issues[0]})")
                continue
            if body not in seen_bodies:
                seen_bodies.add(body)
                valid.append(body)
        if valid:
            accepted[sym] = valid
    return accepted, warnings


def sandbox_command(folder: Path, root: Path = ROOT) -> list[str]:
    """Build an offline Bubblewrap command matching isolated_score.py boundaries."""
    args = [
        "bwrap", "--unshare-all", "--die-with-parent", "--new-session",
        "--clearenv", "--setenv", "PATH", "/usr/bin", "--setenv", "HOME", "/tmp",
        "--ro-bind", "/usr", "/usr", "--symlink", "usr/lib64", "/lib64",
        "--symlink", "usr/lib", "/lib", "--symlink", "usr/bin", "/bin",
        "--proc", "/proc", "--dev", "/dev", "--tmpfs", "/tmp",
    ]
    for name in (
        "tools", "decomp/include", "decomp/units.d", "decomp/units.json",
        ".tools/msvc9", ".tools/decomp", ".tools/llvm-mingw",
        "Spintires/Game.dll", "Spintires/SpinTires.exe",
    ):
        src = root / name
        if src.exists():
            args.extend(["--ro-bind", str(src), str(src)])
    for mod in ("SpinTires.exe", "Game.dll"):
        index = root / "analysis" / mod / "functions.tsv"
        if index.exists():
            args.extend(["--ro-bind", str(index), str(index)])
    for src in (root / "orchestration").glob("*.py"):
        args.extend(["--ro-bind", str(src), str(src)])
    return args + [
        "--bind", str(folder), str(folder), "--chdir", str(folder),
        "/usr/bin/python3", "-B", str(Path(__file__).resolve()),
        "--eval-sandbox", str(folder), "--root", str(root),
    ]


def _stage_unit(stage: Path, root: Path, source_rel: str, text: str) -> Path:
    shutil.copytree(
        root / "tools",
        stage / "tools",
        ignore=shutil.ignore_patterns("__pycache__"),
    )
    for name in (
        ".tools", "Spintires", "analysis",
        "decomp/include", "decomp/units.d", "decomp/units.json",
    ):
        src = root / name
        if src.exists():
            dst = stage / name
            dst.parent.mkdir(parents=True, exist_ok=True)
            dst.symlink_to(src)
    target = stage / "decomp" / source_rel
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(text, encoding="utf-8")
    return target


def _diff_symbol_from_stage(stage: Path, unit: str, sym: str) -> str:
    objdiff = stage / ".tools/decomp/objdiff-cli"
    target_obj = stage / "decomp/build/target" / f"{unit}.obj"
    base_obj = stage / "decomp/build/base" / f"{unit}.obj"
    raw = subprocess.check_output(
        [str(objdiff), "diff", "-1", str(target_obj), "-2", str(base_obj),
         sym, "-o", "-", "--format", "json"],
        text=True,
    )
    data = json.loads(raw)
    left = {s["name"]: s for s in data.get("left", {}).get("symbols", [])}
    right = {s["name"]: s for s in data.get("right", {}).get("symbols", [])}
    ls, rs = left.get(sym), right.get(sym)
    out = [f"=== Diff {unit} :: {sym} ==="]
    if ls:
        out.append(f"TARGET ({ls.get('size')}B, match={ls.get('match_percent', 0):.1f}%):")
        for ins in ls.get("instructions", []):
            i = ins.get("instruction", {})
            mark = "  " if ins.get("diff_kind", "DIFF_NONE") == "DIFF_NONE" else "!!"
            out.append(f"  {mark} {i.get('formatted', '<nop>')}")
    if rs:
        out.append(f"BASE ({rs.get('size')}B, match={rs.get('match_percent', 0):.1f}%):")
        for ins in rs.get("instructions", []):
            i = ins.get("instruction", {})
            mark = "  " if ins.get("diff_kind", "DIFF_NONE") == "DIFF_NONE" else "!!"
            out.append(f"  {mark} {i.get('formatted', '<nop>')}")
    return "\n".join(out) + "\n"


def _evaluate_trials_in_stage(
    stage: Path,
    target_path: Path,
    unit: str,
    module: str,
    annotations: dict[str, dict],
    best_text: str,
    best_scores: dict[str, float],
    proposals: dict[str, list[str]],
    *,
    tag: str = "model",
) -> tuple[str, dict[str, float], list[dict]]:
    """Evaluate {symbol: [body, ...]} in stage; return (best_text, best_scores, trial_log)."""
    trials: list[dict] = []
    if not proposals:
        return best_text, best_scores, trials

    spans = batch.bodies(best_text, list(proposals.keys()))
    ordered_syms = sorted(proposals.keys(), key=lambda s: spans[s][0], reverse=True)
    ends = {sym: spans[sym][1] for sym in ordered_syms}

    for sym in ordered_syms:
        if best_scores.get(sym, 0.0) >= 100.0:
            continue
        start = spans[sym][0]
        sig_prefix = spans[sym][2].split("{", 1)[0]
        for idx, body in enumerate(proposals[sym], 1):
            if best_scores.get(sym, 0.0) >= 100.0:
                break
            body = body.strip()
            end = ends[sym]
            candidate = best_text[:start] + body + best_text[end:]
            if candidate == best_text:
                continue
            q_issues = quality.check(sig_prefix + body + "\n")
            if q_issues:
                trials.append({
                    "phase": tag, "symbol": sym, "option": idx,
                    "accepted": False, "error": f"quality: {q_issues[0]}",
                })
                continue
            target_path.write_text(candidate, encoding="utf-8")
            rec: dict = {
                "phase": tag, "symbol": sym, "option": idx,
                "before": best_scores[sym], "accepted": False,
            }
            trials.append(rec)
            try:
                _, mod, ann, new_scores = build_unit(stage, unit)
            except (subprocess.CalledProcessError, ValueError) as exc:
                rec["error"] = f"build failed: {exc}"
                continue
            if (module, annotations) != (mod, ann) or new_scores.keys() != best_scores.keys():
                rec["error"] = "unit contract changed"
                continue
            rec["after"] = new_scores[sym]
            regressed = [k for k in best_scores if new_scores[k] < best_scores[k]]
            if regressed:
                rec["error"] = f"regressed {len(regressed)} symbol(s)"
                continue
            if new_scores[sym] > best_scores[sym]:
                best_text = candidate
                best_scores = new_scores
                ends[sym] = start + len(body)
                rec["accepted"] = True
    return best_text, best_scores, trials


def _permute_proposals(text: str, targets: list[str], scores: dict[str, float]) -> dict[str, list[str]]:
    props: dict[str, list[str]] = {}
    for sym in targets:
        if scores.get(sym, 0.0) >= 100.0:
            continue
        try:
            span = batch.bodies(text, [sym])[sym]
        except ValueError:
            continue
        cands = [
            b for b in permute.alternatives(span[2])
            if len(b) <= 4096 and not _FORBIDDEN_BODY_RE.search(b)
        ][:5]
        if cands:
            props[sym] = cands
    return props


def _run_sandbox_request(folder: Path, root: Path) -> None:
    req = json.loads((folder / "request.json").read_text(encoding="utf-8"))
    unit = req["unit"]
    source_rel = req["source"]
    targets: list[str] = req["targets"]
    source_text = (folder / "source.cpp").read_text(encoding="utf-8")

    with tempfile.TemporaryDirectory(dir=folder, prefix="stage-") as tmp:
        stage = Path(tmp)
        target_path = _stage_unit(stage, root, source_rel, source_text)
        _, module, annotations, scores = build_unit(stage, unit)
        best_text = source_text
        best_scores = dict(scores)
        trials: list[dict] = []

        if req["mode"] == "baseline":
            if req.get("permute_first"):
                perm_props = _permute_proposals(best_text, targets, best_scores)
                best_text, best_scores, perm_trials = _evaluate_trials_in_stage(
                    stage, target_path, unit, module, annotations,
                    best_text, best_scores, perm_props, tag="pre-permute",
                )
                trials.extend(perm_trials)
                if best_text != source_text:
                    target_path.write_text(best_text, encoding="utf-8")
                    build_unit(stage, unit)
        elif req["mode"] == "proposals":
            proposals = req.get("proposals") or {}
            best_text, best_scores, model_trials = _evaluate_trials_in_stage(
                stage, target_path, unit, module, annotations,
                best_text, best_scores, proposals, tag=req.get("tag", "model"),
            )
            trials.extend(model_trials)
            if req.get("post_permute"):
                improved_near = [
                    s for s in targets
                    if best_scores.get(s, 0.0) < 100.0
                    and (best_scores.get(s, 0.0) > scores.get(s, 0.0) or best_scores.get(s, 0.0) >= 90.0)
                ]
                if improved_near:
                    perm_props = _permute_proposals(best_text, improved_near, best_scores)
                    best_text, best_scores, perm_trials = _evaluate_trials_in_stage(
                        stage, target_path, unit, module, annotations,
                        best_text, best_scores, perm_props, tag="post-permute",
                    )
                    trials.extend(perm_trials)
            if best_text != source_text:
                target_path.write_text(best_text, encoding="utf-8")
                build_unit(stage, unit)
        else:
            raise ValueError(f"Unknown sandbox mode: {req['mode']}")

        diffs = {
            sym: _diff_symbol_from_stage(stage, unit, sym)
            for sym in targets
            if best_scores.get(sym, 0.0) < 100.0
        }

    (folder / "candidate.cpp").write_text(best_text, encoding="utf-8")
    (folder / "response.json").write_text(
        json.dumps({
            "module": module,
            "annotations": annotations,
            "baseline_scores": scores,
            "scores": best_scores,
            "trials": trials,
            "diffs": diffs,
            "changed": best_text != source_text,
        }, indent=2),
        encoding="utf-8",
    )


def invoke_sandbox(
    parent_dir: Path,
    root: Path,
    unit: str,
    source_rel: str,
    source_text: str,
    targets: list[str],
    *,
    mode: str,
    proposals: dict[str, list[str]] | None = None,
    permute_first: bool = False,
    post_permute: bool = False,
    tag: str = "model",
    timeout: int = SANDBOX_TIMEOUT,
) -> dict:
    """Run one compilation/scoring step inside an offline Bubblewrap sandbox."""
    eval_dir = Path(tempfile.mkdtemp(prefix=f"eval-{mode}-", dir=parent_dir))
    (eval_dir / "source.cpp").write_text(source_text, encoding="utf-8")
    (eval_dir / "request.json").write_text(
        json.dumps({
            "mode": mode,
            "unit": unit,
            "source": source_rel,
            "targets": targets,
            "proposals": proposals or {},
            "permute_first": permute_first,
            "post_permute": post_permute,
            "tag": tag,
        }, indent=2),
        encoding="utf-8",
    )
    log_path = eval_dir / "sandbox.log"
    with log_path.open("w", encoding="utf-8") as log:
        res = subprocess.run(
            sandbox_command(eval_dir, root=root),
            timeout=timeout,
            stdout=log,
            stderr=subprocess.STDOUT,
        )
    if res.returncode != 0:
        tail = log_path.read_text(encoding="utf-8", errors="ignore")[-1500:]
        raise RuntimeError(f"Sandbox {mode} failed for {unit} (rc={res.returncode}):\n{tail}")
    data = json.loads((eval_dir / "response.json").read_text(encoding="utf-8"))
    data["candidate_text"] = (eval_dir / "candidate.cpp").read_text(encoding="utf-8")
    data["eval_dir"] = str(eval_dir)
    return data


def _single_turn_propose(
    folder: Path,
    prompt: str,
    timeout: int,
    effort: str,
    *,
    model: str = worker.MODEL,
    name: str = "round1",
) -> tuple[str, str]:
    (folder / f"{name}_prompt.txt").write_text(prompt, encoding="utf-8")
    reply = StringIO()
    with tempfile.TemporaryDirectory() as work:
        session = worker.run(
            Path(work), effort, prompt, timeout, model=model, reply=reply, label=name
        )
    text = reply.getvalue()
    (folder / f"{name}_session.txt").write_text(session, encoding="utf-8")
    (folder / f"{name}_reply.txt").write_text(text, encoding="utf-8")
    return session, text


def ai_review_patch(
    folder: Path,
    unit: str,
    module: str,
    patch_text: str,
    timeout: int,
    *,
    model: str = worker.MODEL,
) -> tuple[str, dict]:
    """Optional single-turn independent AI review of the winning diff."""
    prompt = (
        "Independent reviewer for an MSVC 9.0 SP1 x86 C++03 decomp improvement.\n"
        "No tools, file access, or edits. Python verified strict score improvement\n"
        "with zero unit regressions. Audit the unified diff for readability, ABI,\n"
        "signedness, aliasing, undefined behavior, or hacky tricks.\n"
        'Return ONLY JSON: {"verdict": "accept"|"reject", "issues": ["..."]}.\n\n'
        f"Unit: {unit} ({module})\n\n"
        f"{patch_text[:10000]}"
    )
    session, raw = _single_turn_propose(folder, prompt, timeout, "high", model=model, name="review")
    cleaned = raw.strip()
    if cleaned.startswith("```"):
        lines = cleaned.splitlines()[1:]
        if lines and lines[-1].strip() == "```":
            lines = lines[:-1]
        cleaned = "\n".join(lines).strip()
    verdict = json.loads(cleaned)
    if verdict.get("verdict") not in ("accept", "reject"):
        raise ValueError(f"Unexpected review verdict: {verdict!r}")
    return session, verdict


def make_patch(source_rel: str, old_text: str, new_text: str) -> str:
    return "".join(
        difflib.unified_diff(
            old_text.splitlines(keepends=True),
            new_text.splitlines(keepends=True),
            fromfile=f"a/decomp/{source_rel}",
            tofile=f"b/decomp/{source_rel}",
        )
    )


def apply_verified(path: Path, expected_sha256: str, new_text: str) -> bool:
    """Atomically write new_text if path still matches expected_sha256."""
    if _sha256_file(path) != expected_sha256:
        return False
    fd, tmp_name = tempfile.mkstemp(prefix=f".{path.name}.", suffix=".tmp", dir=path.parent)
    try:
        with os.fdopen(fd, "w", encoding="utf-8") as handle:
            handle.write(new_text)
        os.replace(tmp_name, path)
    except Exception:
        try:
            os.unlink(tmp_name)
        except OSError:
            pass
        raise
    return True


def _collect_usage(sessions: list[str]) -> dict:
    db_path = worker.DB
    if not sessions or not db_path.is_file():
        return {}
    totals = {
        "sessions": len(sessions), "requests": 0,
        "input_tokens": 0, "cached_input_tokens": 0,
        "output_tokens": 0, "reasoning_tokens": 0,
    }
    try:
        db = sqlite3.connect(db_path.resolve().as_uri() + "?mode=ro", uri=True, timeout=1)
    except sqlite3.Error:
        return {}
    try:
        for sid in sessions:
            try:
                rep = albedo_usage.report(db, sid, None)
            except (ValueError, sqlite3.Error):
                continue
            for grp in rep.get("groups", []):
                totals["requests"] += grp.get("requests") or 0
                for k in ("input_tokens", "cached_input_tokens", "output_tokens", "reasoning_tokens"):
                    if grp.get(k) is not None:
                        totals[k] += grp[k]
    finally:
        db.close()
    return totals


def _needs_refine(
    included: list[str],
    before_scores: dict[str, float],
    after_scores: dict[str, float],
    trials: list[dict],
) -> tuple[list[str], dict[str, list[str]]]:
    """Identify targets eligible for at most one bounded refinement turn."""
    refine_syms: list[str] = []
    feedback: dict[str, list[str]] = {}
    for sym in included:
        cur = after_scores.get(sym, 0.0)
        if cur >= 100.0:
            continue
        sym_trials = [t for t in trials if t.get("symbol") == sym]
        errs = [t["error"] for t in sym_trials if t.get("error")]
        improved = cur > before_scores.get(sym, 0.0)
        all_failed = bool(sym_trials) and len(errs) == len(sym_trials)
        if improved or cur >= 95.0 or all_failed:
            refine_syms.append(sym)
            if errs:
                feedback[sym] = errs
    return refine_syms, feedback


def run_batch(
    batch_info: dict,
    *,
    root: Path = ROOT,
    effort: str = "low",
    timeout: int = 180,
    refine: bool = True,
    permute_first: bool = True,
    apply_wins: bool = True,
    ai_review: bool = False,
    model: str = worker.MODEL,
    revision: str | None = None,
    propose_fn=None,
    sandbox_fn=None,
) -> dict:
    """Improve one existing unit batch inside Bubblewrap and optionally apply wins."""
    propose = propose_fn or _single_turn_propose
    sandbox = sandbox_fn or invoke_sandbox

    unit = batch_info["unit"]
    source_rel = batch_info["source"]
    src_path = (root / "decomp" / source_rel).resolve()
    orig_bytes = src_path.read_bytes()
    orig_sha = _sha256_bytes(orig_bytes)
    orig_text = orig_bytes.decode("utf-8")
    target_syms = [c["symbol"] for c in batch_info["candidates"]]

    build_dir = root / "decomp/build"
    build_dir.mkdir(parents=True, exist_ok=True)
    folder = Path(tempfile.mkdtemp(prefix="improve-", dir=build_dir))

    sessions: list[str] = []
    all_trials: list[dict] = []
    warnings: list[str] = []

    print(f"[{unit}] Baseline build in Bubblewrap ({len(target_syms)} targets)...", flush=True)
    base_res = sandbox(
        folder, root, unit, source_rel, orig_text, target_syms,
        mode="baseline", permute_first=permute_first, timeout=SANDBOX_TIMEOUT,
    )
    annotations = base_res["annotations"]
    orig_scores = dict(base_res["baseline_scores"])
    cur_text = base_res["candidate_text"]
    cur_scores = dict(base_res["scores"])
    cur_diffs = dict(base_res["diffs"])
    all_trials.extend(base_res.get("trials", []))

    remaining = [s for s in target_syms if cur_scores.get(s, 0.0) < 100.0]

    if remaining:
        spans = batch.bodies(cur_text, remaining)
        sub_batch = {
            **batch_info,
            "candidates": [c for c in batch_info["candidates"] if c["symbol"] in remaining],
        }
        prompt, included = build_prompt(
            sub_batch, cur_text, spans, annotations, cur_diffs, cur_scores, root
        )
        print(f"[{unit}] Proposal round 1 ({len(included)} targets, {len(prompt)} chars, {effort})...", flush=True)
        sid, reply = propose(folder, prompt, timeout, effort, model=model, name="round1")
        sessions.append(sid)
        try:
            proposals, pwarn = parse_proposals(reply, {s: spans[s] for s in included}, annotations)
            warnings.extend(pwarn)
        except ValueError as exc:
            warnings.append(f"round1 parse error: {exc}")
            proposals = {}

        before_r1 = dict(cur_scores)
        r1_trials: list[dict] = []
        if proposals:
            r1_res = sandbox(
                folder, root, unit, source_rel, cur_text, remaining,
                mode="proposals", proposals=proposals, post_permute=True,
                tag="round1", timeout=SANDBOX_TIMEOUT,
            )
            cur_text = r1_res["candidate_text"]
            cur_scores = dict(r1_res["scores"])
            cur_diffs = dict(r1_res["diffs"])
            r1_trials = r1_res.get("trials", [])
            all_trials.extend(r1_trials)

        if refine:
            ref_syms, fb = _needs_refine(included, before_r1, cur_scores, r1_trials)
            if ref_syms:
                ref_spans = batch.bodies(cur_text, ref_syms)
                ref_batch = {
                    **batch_info,
                    "candidates": [c for c in batch_info["candidates"] if c["symbol"] in ref_syms],
                }
                ref_prompt, ref_inc = build_prompt(
                    ref_batch, cur_text, ref_spans, annotations, cur_diffs, cur_scores,
                    root, prior_feedback=fb,
                )
                print(f"[{unit}] Refine round 2 ({len(ref_inc)} targets, {len(ref_prompt)} chars, low)...", flush=True)
                sid2, reply2 = propose(folder, ref_prompt, timeout, "low", model=model, name="round2")
                sessions.append(sid2)
                try:
                    ref_props, pwarn2 = parse_proposals(
                        reply2, {s: ref_spans[s] for s in ref_inc}, annotations
                    )
                    warnings.extend(pwarn2)
                except ValueError as exc:
                    warnings.append(f"round2 parse error: {exc}")
                    ref_props = {}
                if ref_props:
                    r2_res = sandbox(
                        folder, root, unit, source_rel, cur_text, ref_inc,
                        mode="proposals", proposals=ref_props, post_permute=True,
                        tag="round2", timeout=SANDBOX_TIMEOUT,
                    )
                    cur_text = r2_res["candidate_text"]
                    cur_scores = dict(r2_res["scores"])
                    cur_diffs = dict(r2_res["diffs"])
                    all_trials.extend(r2_res.get("trials", []))

    wins = []
    exact_bytes_gained = 0
    for sym in target_syms:
        b_sc = orig_scores.get(sym, 0.0)
        a_sc = cur_scores.get(sym, 0.0)
        if a_sc > b_sc:
            sz = annotations[sym]["size"]
            if b_sc < 100.0 and a_sc >= 100.0:
                exact_bytes_gained += sz
            wins.append({
                "symbol": sym,
                "address": annotations[sym]["address"],
                "size": sz,
                "before": round(b_sc, 2),
                "after": round(a_sc, 2),
            })

    patch_text = make_patch(source_rel, orig_text, cur_text) if wins else ""
    (folder / "candidate.cpp").write_text(cur_text, encoding="utf-8")
    if patch_text:
        (folder / "candidate.patch").write_text(patch_text, encoding="utf-8")

    review_result = None
    review_blocked = False
    if wins and ai_review:
        print(f"[{unit}] Running independent AI review...", flush=True)
        try:
            rsid, review_result = ai_review_patch(
                folder, unit, batch_info["module"], patch_text, timeout, model=model
            )
            sessions.append(rsid)
            if review_result.get("verdict") != "accept":
                review_blocked = True
        except (ValueError, RuntimeError) as exc:
            review_result = {"verdict": "error", "issues": [str(exc)]}
            review_blocked = True

    applied = False
    conflict = False
    if wins and apply_wins and not review_blocked:
        applied = apply_verified(src_path, orig_sha, cur_text)
        conflict = not applied
        if conflict:
            warnings.append(f"Skipped apply: {source_rel} changed on disk during run; see {folder / 'candidate.patch'}")

    usage = _collect_usage(sessions)
    outcome = {
        "unit": unit,
        "module": batch_info["module"],
        "source": source_rel,
        "folder": str(folder),
        "revision": revision,
        "targets": target_syms,
        "wins": wins,
        "exact_bytes_gained": exact_bytes_gained,
        "applied": applied,
        "conflict": conflict,
        "review": review_result,
        "sessions": sessions,
        "usage": usage,
        "warnings": warnings,
        "trials": all_trials,
    }
    (folder / "results.json").write_text(json.dumps(outcome, indent=2), encoding="utf-8")
    return outcome


def format_summary(outcomes: list[dict]) -> str:
    lines = ["=== Improvement Summary ==="]
    total_wins = 0
    total_exact_bytes = 0
    total_applied = 0
    tok_in = tok_out = tok_cached = reqs = 0

    for o in outcomes:
        wins = o["wins"]
        total_wins += len(wins)
        total_exact_bytes += o["exact_bytes_gained"]
        if o["applied"]:
            total_applied += 1
        u = o.get("usage") or {}
        reqs += u.get("requests", 0)
        tok_in += u.get("input_tokens", 0)
        tok_out += u.get("output_tokens", 0)
        tok_cached += u.get("cached_input_tokens", 0)

        status = "applied" if o["applied"] else ("conflict" if o["conflict"] else ("patch-only" if wins else "no-gain"))
        if o.get("review") and o["review"].get("verdict") != "accept":
            status = f"review-{o['review'].get('verdict')}"
        lines.append(f"{o['unit']} [{status}] ({o['folder']}):")
        if wins:
            for w in wins:
                mark = " EXACT" if w["after"] >= 100.0 else ""
                lines.append(
                    f"  {w['address']}  {w['before']:6.2f}% -> {w['after']:6.2f}%  ({w['size']}B{mark})  {w['symbol']}"
                )
        else:
            lines.append("  (no strict improvement)")
        for warn in o.get("warnings", [])[:3]:
            lines.append(f"  warn: {warn}")

    lines.append(
        f"Totals: {total_wins} improved function(s), +{total_exact_bytes} exact bytes, "
        f"{total_applied}/{len(outcomes)} unit(s) applied"
    )
    if reqs:
        lines.append(
            f"Usage: {reqs} request(s), in={tok_in:,} (cached={tok_cached:,}), out={tok_out:,}"
        )
    return "\n".join(lines)


def build_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--preview", action="store_true", help="rank & print candidate batches without spending tokens")
    p.add_argument("--unit", default=None, help="restrict to one unit (e.g. exe/exe_ah)")
    p.add_argument("--symbol", default=None, help="restrict to one mangled symbol")
    p.add_argument("--module", choices=["SpinTires.exe", "Game.dll"], default=None)
    p.add_argument("--order", choices=["low-score", "near-miss", "smallest"], default="low-score",
                   help="candidate ranking order (default: low-score)")
    p.add_argument("--min-score", type=float, default=0.0)
    p.add_argument("--max-score", type=float, default=100.0)
    p.add_argument("--min-size", type=int, default=1)
    p.add_argument("--max-size", type=int, default=1024)
    p.add_argument("--limit", type=int, default=3, help="maximum unit batches to process (default: 3)")
    p.add_argument("--batch-size", type=int, default=3, help="targets per unit prompt, 1..4 (default: 3)")
    p.add_argument("--workers", type=int, default=1, help="parallel disjoint-unit workers, 1..4 (default: 1)")
    p.add_argument("--effort", choices=["low", "high"], default="low")
    p.add_argument("--timeout", type=int, default=180, help="per-prompt timeout in seconds")
    p.add_argument("--refine", action=argparse.BooleanOptionalAction, default=True,
                   help="allow at most 1 follow-up refinement turn on improved/near-miss/compile-error targets")
    p.add_argument("--permute-first", action=argparse.BooleanOptionalAction, default=True,
                   help="run 0-token offline permutations before calling the model")
    p.add_argument("--apply", action=argparse.BooleanOptionalAction, default=True,
                   help="apply verified non-regressing wins to decomp/src/ (use --no-apply or --patch-only to skip)")
    p.add_argument("--patch-only", action="store_true",
                   help="alias for --no-apply (write candidate.patch without editing decomp/src/)")
    p.add_argument("--allow-dirty", action="store_true", help="include units with uncommitted git changes")
    p.add_argument("--include-blocked", action="store_true", help="include documented blocker VAs")
    p.add_argument("--ai-review", action="store_true", help="run independent high-effort AI review before applying")
    p.add_argument("--local-only", action="store_true", help="skip configured publication")
    p.add_argument("--gate", action="store_true", help="run tools/byte_gate.py after applying improvements")
    p.add_argument("--model", default=worker.MODEL, help=f"Albedo model for single-turn proposals (default: {worker.MODEL})")
    p.add_argument("--eval-sandbox", type=Path, default=None, help=argparse.SUPPRESS)
    p.add_argument("--root", type=Path, default=ROOT, help=argparse.SUPPRESS)
    return p


def main(argv: list[str] | None = None) -> int:
    parser = build_parser()
    args = parser.parse_args(argv)

    if args.eval_sandbox is not None:
        _run_sandbox_request(args.eval_sandbox.resolve(), args.root.resolve())
        return 0

    if not 1 <= args.workers <= MAX_WORKERS:
        parser.error(f"--workers must be 1..{MAX_WORKERS}")
    if not 1 <= args.batch_size <= MAX_BATCH_SIZE:
        parser.error(f"--batch-size must be 1..{MAX_BATCH_SIZE}")
    if args.limit < 1:
        parser.error("--limit must be positive")
    if args.timeout < 1:
        parser.error("--timeout must be positive")

    root = args.root.resolve()
    candidates = select_candidates(
        root,
        unit=args.unit,
        symbol=args.symbol,
        module=args.module,
        min_score=args.min_score,
        max_score=args.max_score,
        min_size=args.min_size,
        max_size=args.max_size,
        order=args.order,
        allow_dirty=args.allow_dirty,
        include_blocked=args.include_blocked,
    )
    batches = plan_batches(candidates, limit=args.limit, batch_size=args.batch_size)
    if args.preview:
        print(format_plan(batches))
        return 0
    if not batches:
        print("No eligible non-100% functions found.")
        return 0

    signal.signal(signal.SIGTERM, worker.interrupted)
    isolated_score.preflight()

    apply_wins = args.apply and not args.patch_only
    kwargs = dict(
        root=root,
        effort=args.effort,
        timeout=args.timeout,
        refine=args.refine,
        permute_first=args.permute_first,
        apply_wins=apply_wins,
        ai_review=args.ai_review,
        model=args.model,
        revision=subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=root, text=True).strip(),
    )

    outcomes: list[dict] = []
    if args.workers == 1 or len(batches) == 1:
        for b in batches:
            outcomes.append(run_batch(b, **kwargs))
    else:
        with ThreadPoolExecutor(max_workers=min(args.workers, len(batches))) as pool:
            futs = {pool.submit(run_batch, b, **kwargs): b["unit"] for b in batches}
            for fut in as_completed(futs):
                outcomes.append(fut.result())
        order_map = {b["unit"]: i for i, b in enumerate(batches)}
        outcomes.sort(key=lambda o: order_map.get(o["unit"], 0))

    print("\n" + format_summary(outcomes), flush=True)

    if args.gate and any(o["applied"] for o in outcomes):
        print("Running full byte gate (tools/byte_gate.py)...", flush=True)
        res = subprocess.run([sys.executable, "tools/byte_gate.py"], cwd=root)
        if res.returncode:
            return res.returncode
    folders = [Path(o["folder"]) for o in outcomes if o["applied"]]
    if folders and not args.local_only:
        import publish
        if publish.enabled():
            publish.publish([], improvements=folders, push=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
