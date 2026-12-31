"""Local read-only web dashboard for the SQLite coordinator.

Serves sanitized task status, verified raw-byte progress, deduplicated token
totals, tagged board messages, and unverified discoveries over loopback HTTP
using only the Python standard library.
"""
import argparse
import base64
import hashlib
import outcomes
import knowledge
from contextlib import closing
from datetime import datetime, timezone
import html
from http import HTTPStatus
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
import math
from pathlib import Path
import re
import sqlite3
from string import Template
from urllib.parse import parse_qs, quote, urlsplit

DEFAULT_DB = Path(__file__).resolve().parent / "data" / "state.sqlite"
DEFAULT_PORT = 8080
LOOPBACK_HOST = "127.0.0.1"
ALLOWED_HOSTS = frozenset({"127.0.0.1", "localhost", "[::1]"})
TEMPLATE_PATH = Path(__file__).resolve().parent / "dashboard.html"
MAX_RESULTS = 25
MAX_NOTES = 50
MAX_TAG_LEN = 64
REQUIRED_TABLES = ("tasks", "targets", "attempts", "messages", "discoveries")
STATES = ("claimed", "review", "blocked", "queued")
STATE_LABELS = {
    "claimed": "Active",
    "review": "Scored",
    "blocked": "Blocked",
    "queued": "Queued",
}
_INLINE_SCRIPT_RE = re.compile(r'<script id="paleo-mode">([\s\S]*?)</script>')


def _build_csp(template_text):
    script_policy = ""
    match = _INLINE_SCRIPT_RE.search(template_text)
    if match:
        digest = base64.b64encode(
            hashlib.sha256(match.group(1).encode("utf-8")).digest()
        ).decode("ascii")
        script_policy = f"script-src 'sha256-{digest}'; "
    return (
        "default-src 'none'; "
        "style-src 'unsafe-inline'; "
        f"{script_policy}"
        "form-action 'self'; "
        "base-uri 'none'; "
        "frame-ancestors 'none'"
    )


CSP = _build_csp(TEMPLATE_PATH.read_text(encoding="utf-8"))


def _is_int(value):
    return isinstance(value, int) and not isinstance(value, bool)


def _is_number(value):
    return isinstance(value, (int, float)) and not isinstance(value, bool) and math.isfinite(value)


def _parse_va(value):
    if isinstance(value, str):
        try:
            va = int(value.strip(), 16)
        except ValueError:
            return None
        return va if va >= 0 else None
    if _is_int(value) and value >= 0:
        return value
    return None


def _clean_tag(raw):
    if not isinstance(raw, str):
        return None
    tag = raw.strip()
    if not tag:
        return None
    return tag[:MAX_TAG_LEN]


def _esc(value):
    return html.escape("" if value is None else str(value), quote=True)


def _fmt_int(value):
    if value is None:
        return "unknown"
    return f"{value:,}"


def _fmt_usd(value):
    if value is None:
        return "unknown"
    if value == 0:
        return "$0.00"
    if value < 0.01:
        return f"${value:.6f}"
    return f"${value:.4f}"


def _fmt_va(va):
    return f"0x{va:08x}"


def _safe_json(text):
    if not isinstance(text, str) or not text:
        return None
    try:
        data = json.loads(text)
    except (ValueError, TypeError):
        return None
    return data if isinstance(data, dict) else None


def _normalize_usage(usage):
    """Extract safe numeric totals from an albedo_usage.py report without double counting.

    - total_tokens = input_tokens + output_tokens (cached_input and reasoning are subsets).
    - When unmetered_requests / metered_only is present, aggregate from metered_only ONLY
      instead of summing both groups and metered_only.
    - Session identifiers are never returned.
    """
    if not isinstance(usage, dict):
        return dict(
            present=False,
            complete=False,
            requests=0,
            unmetered_requests=0,
            input_tokens=0,
            cached_input_tokens=0,
            cached_complete=True,
            output_tokens=0,
            reasoning_tokens=0,
            reasoning_complete=True,
            total_tokens=0,
            counted_usd=0.0,
            cost_complete=True,
            has_cost=False,
        )

    unmetered = usage.get("unmetered_requests", 0)
    unmetered_requests = unmetered if _is_int(unmetered) and unmetered >= 0 else 0
    has_metered_only = isinstance(usage.get("metered_only"), list)
    source_groups = usage["metered_only"] if has_metered_only else usage.get("groups")
    if not isinstance(source_groups, list):
        return dict(
            present=True,
            complete=False,
            requests=0,
            unmetered_requests=unmetered_requests,
            input_tokens=0,
            cached_input_tokens=0,
            cached_complete=False,
            output_tokens=0,
            reasoning_tokens=0,
            reasoning_complete=False,
            total_tokens=0,
            counted_usd=0.0,
            cost_complete=False,
            has_cost=False,
        )

    complete = (unmetered_requests == 0) and not has_metered_only
    requests = 0
    input_tokens = 0
    cached_input_tokens = 0
    cached_complete = True
    output_tokens = 0
    reasoning_tokens = 0
    reasoning_complete = True
    total_tokens = 0
    counted_usd = 0.0
    cost_complete = True
    has_cost = False
    has_any_group = bool(source_groups)

    for group in source_groups:
        if not isinstance(group, dict):
            complete = False
            continue
        req = group.get("requests")
        if _is_int(req) and req >= 0:
            requests += req

        inp = group.get("input_tokens")
        out = group.get("output_tokens")
        tot = group.get("total_tokens")
        pair_ok = _is_int(inp) and inp >= 0 and _is_int(out) and out >= 0
        if pair_ok:
            input_tokens += inp
            output_tokens += out
            # Prefer explicit total_tokens if consistent, otherwise input + output.
            # Never add input + output + total.
            if _is_int(tot) and tot >= 0:
                total_tokens += tot
            else:
                total_tokens += inp + out
        elif _is_int(tot) and tot >= 0:
            total_tokens += tot
            complete = False
        else:
            complete = False

        cached = group.get("cached_input_tokens")
        if _is_int(cached) and cached >= 0:
            cached_input_tokens += cached
        elif "cached_input_tokens" in group:
            cached_complete = False

        reasoning = group.get("reasoning_tokens")
        if _is_int(reasoning) and reasoning >= 0:
            reasoning_tokens += reasoning
        elif "reasoning_tokens" in group:
            reasoning_complete = False

        usd = group.get("counted_usd")
        if _is_number(usd) and usd >= 0:
            counted_usd += float(usd)
            has_cost = True
        elif "counted_usd" in group:
            cost_complete = False

    if not has_any_group and unmetered_requests == 0:
        complete = False

    return dict(
        present=True,
        complete=complete,
        requests=requests,
        unmetered_requests=unmetered_requests,
        input_tokens=input_tokens,
        cached_input_tokens=cached_input_tokens if cached_complete else None,
        cached_complete=cached_complete,
        output_tokens=output_tokens,
        reasoning_tokens=reasoning_tokens if reasoning_complete else None,
        reasoning_complete=reasoning_complete,
        total_tokens=total_tokens,
        counted_usd=round(counted_usd, 10) if has_cost else None,
        cost_complete=cost_complete,
        has_cost=has_cost,
    )


def _summarize_result(raw_result, target_sizes):
    """Build a sanitized summary of an attempt's JSON result without local paths or session IDs."""
    data = _safe_json(raw_result)
    if data is None:
        return None

    reason = data.get("reason")
    reason_text = str(reason) if reason is not None else ""
    usage_raw = data.get("usage")
    usage_session = usage_raw.get("session") if isinstance(usage_raw, dict) else None
    usage = _normalize_usage(usage_raw)

    scores_raw = data.get("scores")
    scores = None
    has_scores = isinstance(scores_raw, dict)
    if has_scores:
        func_rows = scores_raw.get("functions")
        raw_exact_map = {}
        objdiff_exact_map = {}
        relocation_flagged = set()
        raw_flag_complete = isinstance(func_rows, list) and bool(func_rows)
        if isinstance(func_rows, list):
            for row in func_rows:
                if not isinstance(row, dict):
                    raw_flag_complete = False
                    continue
                va = _parse_va(row.get("address"))
                if va is None or va not in target_sizes:
                    continue
                size = target_sizes[va]
                percent = row.get("percent")
                is_objdiff_100 = _is_number(percent) and percent == 100
                raw_exact = row.get("raw_exact")
                relocs = row.get("relocations")
                if not isinstance(raw_exact, bool) or not (_is_int(relocs) and relocs >= 0):
                    raw_flag_complete = False
                    raw_ok = False
                else:
                    raw_ok = raw_exact and relocs == 0
                    if (raw_exact and relocs > 0) or (is_objdiff_100 and not raw_ok):
                        relocation_flagged.add(va)
                if raw_ok:
                    raw_exact_map[va] = size
                if is_objdiff_100:
                    objdiff_exact_map[va] = size
                    if va not in relocation_flagged and not raw_ok:
                        relocation_flagged.add(va)

        scores = dict(
            raw_exact_bytes=sum(raw_exact_map.values()),
            objdiff_exact_bytes=sum(objdiff_exact_map.values()),
            total_bytes=sum(target_sizes.values()),
            raw_exact_vas=raw_exact_map,
            objdiff_exact_vas=objdiff_exact_map,
            relocation_flagged_vas=relocation_flagged,
            raw_flag_complete=raw_flag_complete,
        )

    triage_hints = []
    triage_raw = data.get("triage")
    if isinstance(triage_raw, dict):
        for symbol, entry in triage_raw.items():
            if not isinstance(entry, dict):
                continue
            hint = entry.get("hint")
            addr = entry.get("address")
            if hint is None:
                continue
            triage_hints.append(dict(
                symbol=str(symbol)[:120],
                address=str(addr)[:20] if addr is not None else "",
                hint=str(hint)[:160],
            ))

    return dict(
        reason=reason_text,
        usage=usage,
        _usage_session=usage_session if isinstance(usage_session, str) and usage_session else None,
        has_scores=has_scores,
        scores=scores,
        triage_hints=triage_hints[:12],
    )


def connect_readonly(db_path):
    path = Path(db_path)
    if not path.exists():
        raise FileNotFoundError(f"Database not found: {path}")
    if not path.is_file():
        raise ValueError(f"Database path is not a regular file: {path}")
    uri = path.resolve().as_uri() + "?mode=ro"
    db = sqlite3.connect(uri, uri=True, timeout=5.0)
    db.row_factory = sqlite3.Row
    db.execute("PRAGMA query_only = ON")
    tables = {
        row["name"]
        for row in db.execute("SELECT name FROM sqlite_master WHERE type='table'").fetchall()
    }
    missing = [name for name in REQUIRED_TABLES if name not in tables]
    if missing:
        db.close()
        raise ValueError(f"Database is missing required tables: {', '.join(missing)}")
    return db


def build_snapshot(db, tag=None):
    """Read coordinator and notes tables into a sanitized JSON-serializable snapshot."""
    filter_tag = _clean_tag(tag)

    # Targets keyed by task and canonical (module, va) -> size.
    targets_by_task = {}
    canonical_targets = {}
    for row in db.execute("SELECT module, va, size, task FROM targets ORDER BY task, va"):
        size = row["size"] if _is_int(row["size"]) and row["size"] > 0 else 0
        item = dict(module=str(row["module"]), va=int(row["va"]), size=size)
        targets_by_task.setdefault(int(row["task"]), []).append(item)
        canonical_targets[(item["module"], item["va"])] = size

    # Tasks.
    tasks_by_id = {}
    for row in db.execute("SELECT id, manifest, state FROM tasks ORDER BY id"):
        task_id = int(row["id"])
        state = str(row["state"])
        manifest = _safe_json(row["manifest"]) or {}
        unit = manifest.get("unit") if isinstance(manifest.get("unit"), dict) else {}
        t_list = targets_by_task.get(task_id, [])
        module = str(unit.get("module") or (t_list[0]["module"] if t_list else "unknown"))
        unit_name = str(unit.get("name") or "")
        tasks_by_id[task_id] = dict(
            id=task_id,
            state=state,
            module=module,
            unit=unit_name,
            targets=[dict(address=_fmt_va(t["va"]), va=t["va"], size=t["size"]) for t in t_list],
            total_bytes=sum(t["size"] for t in t_list),
            attempt_count=0,
            active_attempt=None,
            latest_result=None,
            latest_scored_result=None,
        )

    # Attempts: explicitly select only existing columns and NEVER expose session or folder.
    finished_attempts = []
    seen_sessions = set()
    duplicate_sessions_skipped = 0
    token_totals = dict(
        total_tokens=0,
        input_tokens=0,
        cached_input_tokens=0,
        cached_complete=True,
        output_tokens=0,
        reasoning_tokens=0,
        reasoning_complete=True,
        requests=0,
        unmetered_requests=0,
        incomplete_attempts=0,
        counted_usd=0.0,
        has_cost=False,
        cost_complete=True,
        counted_sessions=0,
        duplicate_sessions_skipped=0,
    )

    attempt_rows = db.execute(
        "SELECT id, task, worker, started, finished, session, result "
        "FROM attempts ORDER BY id ASC"
    ).fetchall()

    for row in attempt_rows:
        attempt_id = int(row["id"])
        task_id = int(row["task"])
        worker = str(row["worker"])
        started = str(row["started"] or "")
        finished = str(row["finished"]) if row["finished"] is not None else None
        attempt_session = row["session"] if isinstance(row["session"], str) and row["session"] else None
        task = tasks_by_id.get(task_id)
        if task is None:
            continue
        task["attempt_count"] += 1

        if finished is None:
            task["active_attempt"] = dict(
                id=attempt_id,
                worker=worker,
                started=started,
            )
            continue

        target_sizes = {t["va"]: t["size"] for t in task["targets"]}
        summary = _summarize_result(row["result"], target_sizes)
        outcome = "review" if (summary and summary["has_scores"]) else "blocked"

        if summary is not None:
            usage = summary["usage"]
            # Deduplicate token accounting internally by session ID (never exposed).
            dedup_key = summary["_usage_session"] or attempt_session or f"attempt:{attempt_id}"
            if usage["present"]:
                if dedup_key in seen_sessions:
                    duplicate_sessions_skipped += 1
                else:
                    seen_sessions.add(dedup_key)
                    token_totals["counted_sessions"] += 1
                    token_totals["total_tokens"] += usage["total_tokens"]
                    token_totals["input_tokens"] += usage["input_tokens"]
                    token_totals["output_tokens"] += usage["output_tokens"]
                    token_totals["requests"] += usage["requests"]
                    token_totals["unmetered_requests"] += usage["unmetered_requests"]
                    if not usage["complete"]:
                        token_totals["incomplete_attempts"] += 1
                    if usage["cached_input_tokens"] is None:
                        token_totals["cached_complete"] = False
                    else:
                        token_totals["cached_input_tokens"] += usage["cached_input_tokens"]
                    if usage["reasoning_tokens"] is None:
                        token_totals["reasoning_complete"] = False
                    else:
                        token_totals["reasoning_tokens"] += usage["reasoning_tokens"]
                    if usage["has_cost"] and usage["counted_usd"] is not None:
                        token_totals["has_cost"] = True
                        token_totals["counted_usd"] += usage["counted_usd"]
                    if not usage["cost_complete"]:
                        token_totals["cost_complete"] = False
            else:
                token_totals["incomplete_attempts"] += 1
        else:
            token_totals["incomplete_attempts"] += 1

        public_result = None
        if summary is not None:
            public_scores = None
            if summary["scores"] is not None:
                public_scores = dict(
                    raw_exact_bytes=summary["scores"]["raw_exact_bytes"],
                    objdiff_exact_bytes=summary["scores"]["objdiff_exact_bytes"],
                    total_bytes=summary["scores"]["total_bytes"],
                    relocation_flagged=len(summary["scores"]["relocation_flagged_vas"]),
                    raw_flag_complete=summary["scores"]["raw_flag_complete"],
                )
            public_usage = {
                k: v for k, v in summary["usage"].items()
                if k in (
                    "present", "complete", "requests", "unmetered_requests",
                    "input_tokens", "cached_input_tokens", "output_tokens",
                    "reasoning_tokens", "total_tokens", "counted_usd", "cost_complete",
                )
            }
            public_result = dict(
                reason=summary["reason"],
                outcome=outcome,
                scores=public_scores,
                triage_hints=summary["triage_hints"],
                usage=public_usage,
            )

        record = dict(
            id=attempt_id,
            task=task_id,
            module=task["module"],
            unit=task["unit"],
            worker=worker,
            started=started,
            finished=finished,
            outcome=outcome,
            result=public_result,
        )
        finished_attempts.append(record)
        task["latest_result"] = record
        if summary is not None and summary["has_scores"]:
            task["latest_scored_result"] = dict(record=record, scores=summary["scores"])

    # Aggregate verified raw bytes without double counting:
    # use latest scored attempt per task, deduplicated by canonical (module, va).
    verified_raw_vas = {}
    objdiff_exact_vas = {}
    relocation_flagged_vas = set()
    unverified_score_tasks = 0
    state_bytes = {s: 0 for s in STATES}

    for task in tasks_by_id.values():
        if task["state"] in state_bytes:
            state_bytes[task["state"]] += task["total_bytes"]
        scored = task.pop("latest_scored_result")
        if scored is None:
            continue
        scores = scored["scores"]
        if not scores["raw_flag_complete"]:
            unverified_score_tasks += 1
        module = task["module"]
        for va, size in scores["raw_exact_vas"].items():
            verified_raw_vas[(module, va)] = canonical_targets.get((module, va), size)
        for va, size in scores["objdiff_exact_vas"].items():
            objdiff_exact_vas[(module, va)] = canonical_targets.get((module, va), size)
        for va in scores["relocation_flagged_vas"]:
            relocation_flagged_vas.add((module, va))

    # Strip internal va integers from public targets list for cleaner JSON.
    grouped_tasks = {s: [] for s in STATES}
    for task in tasks_by_id.values():
        public_task = dict(
            id=task["id"],
            state=task["state"],
            module=task["module"],
            unit=task["unit"],
            targets=[dict(address=t["address"], size=t["size"]) for t in task["targets"]],
            total_bytes=task["total_bytes"],
            attempt_count=task["attempt_count"],
            active_attempt=task["active_attempt"],
            latest_result=task["latest_result"],
        )
        grouped_tasks.setdefault(task["state"], []).append(public_task)

    token_totals["duplicate_sessions_skipped"] = duplicate_sessions_skipped
    cached_total = token_totals["cached_input_tokens"] if token_totals["cached_complete"] else None
    uncached_total = (
        token_totals["input_tokens"] - cached_total
        if cached_total is not None
        else None
    )
    reasoning_total = (
        token_totals["reasoning_tokens"] if token_totals["reasoning_complete"] else None
    )
    is_complete = (
        token_totals["incomplete_attempts"] == 0
        and token_totals["unmetered_requests"] == 0
    )
    tokens_public = dict(
        total_tokens=token_totals["total_tokens"],
        input_tokens=token_totals["input_tokens"],
        cached_input_tokens=cached_total,
        uncached_input_tokens=uncached_total,
        output_tokens=token_totals["output_tokens"],
        reasoning_tokens=reasoning_total,
        requests=token_totals["requests"],
        unmetered_requests=token_totals["unmetered_requests"],
        incomplete_attempts=token_totals["incomplete_attempts"],
        is_complete=is_complete,
        counted_usd=round(token_totals["counted_usd"], 10) if token_totals["has_cost"] else None,
        cost_complete=token_totals["cost_complete"],
        counted_sessions=token_totals["counted_sessions"],
        duplicate_sessions_skipped=duplicate_sessions_skipped,
    )

    # Board messages (newest first).
    board_tags = [
        dict(tag=str(r["tag"]), count=int(r["c"]))
        for r in db.execute(
            "SELECT tag, COUNT(*) AS c FROM messages GROUP BY tag ORDER BY c DESC, tag ASC LIMIT 30"
        ).fetchall()
    ]
    if filter_tag is not None:
        board_total = int(
            db.execute("SELECT COUNT(*) FROM messages WHERE tag = ?", (filter_tag,)).fetchone()[0]
        )
        board_rows = db.execute(
            "SELECT id, author, text, tag, created_at FROM messages "
            "WHERE tag = ? ORDER BY id DESC LIMIT ?",
            (filter_tag, MAX_NOTES),
        ).fetchall()
    else:
        board_total = int(db.execute("SELECT COUNT(*) FROM messages").fetchone()[0])
        board_rows = db.execute(
            "SELECT id, author, text, tag, created_at FROM messages ORDER BY id DESC LIMIT ?",
            (MAX_NOTES,),
        ).fetchall()
    board_messages = [
        dict(
            id=int(r["id"]),
            author=str(r["author"]),
            text=str(r["text"]),
            tag=str(r["tag"]),
            created_at=str(r["created_at"]),
        )
        for r in board_rows
    ]

    # Unverified discoveries (newest first).
    discovery_tags = [
        dict(tag=str(r["tag"]), count=int(r["c"]))
        for r in db.execute(
            "SELECT tag, COUNT(*) AS c FROM discoveries "
            "WHERE status = 'unverified' GROUP BY tag ORDER BY c DESC, tag ASC LIMIT 30"
        ).fetchall()
    ]
    total_all_discoveries = int(db.execute("SELECT COUNT(*) FROM discoveries").fetchone()[0])
    if filter_tag is not None:
        total_unverified = int(
            db.execute(
                "SELECT COUNT(*) FROM discoveries WHERE status = 'unverified' AND tag = ?",
                (filter_tag,),
            ).fetchone()[0]
        )
        disc_rows = db.execute(
            "SELECT id, author, text, evidence, tag, status, created_at FROM discoveries "
            "WHERE status = 'unverified' AND tag = ? ORDER BY id DESC LIMIT ?",
            (filter_tag, MAX_NOTES),
        ).fetchall()
    else:
        total_unverified = int(
            db.execute(
                "SELECT COUNT(*) FROM discoveries WHERE status = 'unverified'"
            ).fetchone()[0]
        )
        disc_rows = db.execute(
            "SELECT id, author, text, evidence, tag, status, created_at FROM discoveries "
            "WHERE status = 'unverified' ORDER BY id DESC LIMIT ?",
            (MAX_NOTES,),
        ).fetchall()
    discoveries = [
        dict(
            id=int(r["id"]),
            author=str(r["author"]),
            text=str(r["text"]),
            evidence=str(r["evidence"]),
            tag=str(r["tag"]),
            status=str(r["status"]),
            created_at=str(r["created_at"]),
        )
        for r in disc_rows
    ]

    recent_results = list(reversed(finished_attempts[-MAX_RESULTS:]))
    counts = {s: len(grouped_tasks.get(s, [])) for s in STATES}
    counts["total"] = sum(counts.values())

    return dict(
        generated_at=datetime.now(timezone.utc).strftime("%Y-%m-%d %H:%M:%S UTC"),
        filter_tag=filter_tag,
        counts=counts,
        bytes=dict(
            verified_raw_bytes=sum(verified_raw_vas.values()),
            objdiff_exact_bytes=sum(objdiff_exact_vas.values()),
            total_target_bytes=sum(canonical_targets.values()),
            verified_functions=len(verified_raw_vas),
            total_functions=len(canonical_targets),
            relocation_flagged=len(relocation_flagged_vas),
            unverified_score_tasks=unverified_score_tasks,
            state_bytes=state_bytes,
        ),
        tokens=tokens_public,
        outcomes=outcomes.snapshot(db),
        research=knowledge.snapshot(db),
        tasks=grouped_tasks,
        recent_results=recent_results,
        total_results=len(finished_attempts),
        board=dict(
            messages=board_messages,
            total=board_total,
            tags=board_tags,
        ),
        discoveries=dict(
            items=discoveries,
            total_unverified=total_unverified,
            total_all=total_all_discoveries,
            tags=discovery_tags,
        ),
    )


def _tag_url(tag):
    if not tag:
        return "/"
    return f"/?tag={quote(tag, safe='')}#notes"


def _render_hints(hints):
    if not hints:
        return ""
    items = []
    for h in hints:
        addr = f" ({_esc(h['address'])})" if h["address"] else ""
        items.append(
            f"<li><span class='mono'>{_esc(h['symbol'])}{addr}</span>: {_esc(h['hint'])}</li>"
        )
    return "<ul class='hint-list'>" + "".join(items) + "</ul>"


def _render_usage_cell(usage):
    if not usage or not usage.get("present"):
        return "<span class='muted'>none recorded</span>"
    suffix = "" if usage["complete"] else "+"
    lines = [f"<strong class='num'>{_fmt_int(usage['total_tokens'])}{suffix}</strong>"]
    parts = [f"in {_fmt_int(usage['input_tokens'])}"]
    if usage["cached_input_tokens"] is not None:
        parts.append(f"cached {_fmt_int(usage['cached_input_tokens'])}")
    parts.append(f"out {_fmt_int(usage['output_tokens'])}")
    if usage["reasoning_tokens"] is not None:
        parts.append(f"reason {_fmt_int(usage['reasoning_tokens'])}")
    lines.append(f"<div class='muted mono'>{' · '.join(parts)}</div>")
    if usage["unmetered_requests"] > 0:
        lines.append(
            f"<div class='warn'>{usage['unmetered_requests']} unmetered req</div>"
        )
    if usage["counted_usd"] is not None:
        cost_suffix = "" if usage["cost_complete"] else "+"
        lines.append(f"<div class='muted mono'>{_fmt_usd(usage['counted_usd'])}{cost_suffix}</div>")
    return "".join(lines)


def _render_scores_cell(scores):
    if scores is None:
        return "<span class='muted'>no score</span>"
    raw = scores["raw_exact_bytes"]
    obj = scores["objdiff_exact_bytes"]
    tot = scores["total_bytes"]
    lines = [f"<strong class='num'>{_fmt_int(raw)} / {_fmt_int(tot)} B raw</strong>"]
    if obj != raw:
        lines.append(f"<div class='muted num'>objdiff 100%: {_fmt_int(obj)} B</div>")
    if scores["relocation_flagged"] > 0:
        lines.append(
            f"<div class='warn'>{scores['relocation_flagged']} fn needs referent review</div>"
        )
    if not scores["raw_flag_complete"]:
        lines.append("<div class='warn'>raw_exact flag missing</div>")
    return "".join(lines)


def _render_summary_cards(snap):
    counts = snap["counts"]
    b = snap["bytes"]
    t = snap["tokens"]

    pct = (b["verified_raw_bytes"] * 100.0 / b["total_target_bytes"]) if b["total_target_bytes"] else 0.0
    byte_notes = [
        f"{b['verified_functions']} / {b['total_functions']} functions (raw exact, 0 relocs)",
    ]
    if b["objdiff_exact_bytes"] != b["verified_raw_bytes"]:
        byte_notes.append(f"objdiff 100%: {_fmt_int(b['objdiff_exact_bytes'])} B")
    if b["relocation_flagged"]:
        byte_notes.append(
            f"<span class='warn'>{b['relocation_flagged']} flagged for referent review</span>"
        )
    if b["unverified_score_tasks"]:
        byte_notes.append(
            f"<span class='warn'>{b['unverified_score_tasks']} task(s) missing raw_exact flag</span>"
        )

    tok_suffix = "" if t["is_complete"] else "+"
    tok_parts = [f"in {_fmt_int(t['input_tokens'])}"]
    if t["cached_input_tokens"] is not None:
        tok_parts.append(f"cached {_fmt_int(t['cached_input_tokens'])}")
    tok_parts.append(f"out {_fmt_int(t['output_tokens'])}")
    if t["reasoning_tokens"] is not None:
        tok_parts.append(f"reason {_fmt_int(t['reasoning_tokens'])}")
    tok_notes = [
        "<span class='mono'>" + " · ".join(tok_parts) + "</span>",
        f"Total = input + output across {_fmt_int(t['counted_sessions'])} session(s); cached &amp; reasoning are subsets.",
    ]
    if t["incomplete_attempts"] or t["unmetered_requests"]:
        tok_notes.append(
            f"<span class='warn'>Lower bound: {t['incomplete_attempts']} attempt(s) incomplete/no usage, "
            f"{t['unmetered_requests']} unmetered req(s).</span>"
        )
    if t["counted_usd"] is not None:
        cost_suffix = "" if (t["is_complete"] and t["cost_complete"]) else "+"
        tok_notes.append(f"Recorded cost: <span class='mono'>{_fmt_usd(t['counted_usd'])}{cost_suffix}</span>")
    if t["duplicate_sessions_skipped"]:
        tok_notes.append(
            f"Deduplicated {t['duplicate_sessions_skipped']} repeated session record(s)."
        )

    return f"""
    <div class="card">
      <div class="card-label">Tasks by State</div>
      <div class="state-grid">
        <div class="state-stat"><span class="badge badge-claimed">Active</span><strong>{counts['claimed']}</strong></div>
        <div class="state-stat"><span class="badge badge-review">Scored</span><strong>{counts['review']}</strong></div>
        <div class="state-stat"><span class="badge badge-blocked">Blocked</span><strong>{counts['blocked']}</strong></div>
        <div class="state-stat"><span class="badge badge-queued">Queued</span><strong>{counts['queued']}</strong></div>
      </div>
      <div class="card-note">{counts['total']} total batch(es) tracked</div>
    </div>
    <div class="card">
      <div class="card-label">Verified Raw Bytes</div>
      <div class="card-value num">{_fmt_int(b['verified_raw_bytes'])} / {_fmt_int(b['total_target_bytes'])} B</div>
      <div class="progress-track"><div class="progress-fill" style="width: {pct:.1f}%"></div></div>
      <div class="card-note">{pct:.1f}% · {' · '.join(byte_notes)}</div>
    </div>
    <div class="card">
      <div class="card-label">Reconstruction Tokens</div>
      <div class="card-value num">{_fmt_int(t['total_tokens'])}{tok_suffix}</div>
      <div class="card-note">{'<br>'.join(tok_notes)}</div>
    </div>
    """


def _render_research(snap):
    parts = []
    for row in snap["research"]:
        label = f"{row['module']} {row['seed']} · {row['state']} · {row['owner']}"
        if "facts" not in row:
            parts.append(f"<p>{_esc(label)}</p>")
            continue
        tokens = _fmt_int(row["tokens"]) + ("+" if row["incomplete"] else "")
        parts.append(f"<details><summary>{_esc(label)} · {tokens} tokens</summary>")
        parts.append(f"<p><strong>Unverified hypothesis</strong> {_esc(row['hypothesis'])}</p>")
        parts.append(f"<p><strong>Open question</strong> {_esc(row['question'])}</p>")
        for va, observations in row["facts"].items():
            if observations:
                parts.append(f"<p><code>{_esc(va)}</code><br>" +
                             "<br>".join(_esc(obs) for obs in observations) + "</p>")
        parts.append("</details>")
    return "".join(parts) or "<p>No research jobs yet.</p>"


def _render_outcomes(snap):
    progress = snap["outcomes"]
    counts = progress["counts"]
    partial = "+" if progress["incomplete"] else ""
    tokens = progress["tokens"]
    total = tokens + snap["tokens"]["total_tokens"]
    lower = partial or ("+" if not snap["tokens"]["is_complete"] else "")
    summary = (
        f'<strong>{counts.get("committed", 0)} committed locally · {progress["committed_bytes"]} B</strong>'
        f' · {counts.get("accepted", 0)} accepted without a commit'
        f' · {counts.get("held", 0)} held · {counts.get("rejected", 0)} rejected'
        f' · {counts.get("miss", 0)} misses'
        f'<br>{_fmt_int(tokens)}{partial} review and repair tokens · {_fmt_int(total)}{lower} combined tokens'
    )
    lines = [f'<p class="section-note">{summary}</p>']
    published = sum(bool(row.get("github_sha")) for row in progress["functions"])
    if published:
        lines.append(f'<p class="section-note">{published} published · '
                     '<a href="https://github.com/linuxdoggo/spintires-decomp/tree/automated/verified-matches" '
                     'rel="noreferrer">Shared branch</a></p>')
    if not progress["functions"]:
        return lines[0] + "<p class='empty'>No reviewed exact matches yet.</p>"
    lines.append('<div class="table-wrap"><table><thead><tr><th>Function</th><th>Bytes</th>'
                 '<th>Worker</th><th>Decision</th><th>Full gate</th><th>Evidence</th></tr></thead><tbody>')
    colors = dict(committed="review", accepted="claimed", held="unverified", rejected="blocked")
    for row in progress["functions"]:
        state = row["decision"]
        evidence = _esc(outcomes.REASONS[row["reason"]])
        if row.get("github_sha"):
            sha = _esc(row["github_sha"])
            evidence = (f'<a href="https://github.com/linuxdoggo/spintires-decomp/commit/{sha}" '
                        f'rel="noreferrer">GitHub · {sha[:12]}</a>')
        elif row["commit_sha"]:
            evidence = f'<code>{_esc(row["branch"])}<br>{_esc(row["commit_sha"][:12])}</code>'
        name = (row["symbol"] or "").split("@", 1)[0].lstrip("?")
        lines.append(
            f'<tr><td>{_esc(name)}<br>{_esc(row["module"])} <code>{_esc(row["va"])}</code></td>'
            f'<td>{row["size"]}</td><td>{_esc(row["worker"])}</td>'
            f'<td><span class="badge badge-{colors[state]}">{state}</span></td>'
            f'<td>{_esc(row["gate"].replace("_", " "))}</td><td>{evidence}</td></tr>')
    return "".join(lines) + "</tbody></table></div>"


def _render_tasks_section(snap):
    chunks = []
    for state in STATES:
        items = snap["tasks"].get(state, [])
        label = STATE_LABELS[state]
        chunks.append(
            f"<h3>{label} <span class='badge badge-{state}'>{len(items)}</span></h3>"
        )
        if not items:
            chunks.append(f"<p class='empty'>No {label.lower()} tasks.</p>")
            continue
        rows = []
        for task in items:
            target_html = "".join(
                f"<span class='target-pill'>{_esc(t['address'])} ({t['size']}B)</span>"
                for t in task["targets"]
            )
            unit_line = f"<div class='muted mono'>{_esc(task['unit'])}</div>" if task["unit"] else ""
            if state == "claimed" and task["active_attempt"]:
                act = task["active_attempt"]
                detail = (
                    f"<div><strong>{_esc(act['worker'])}</strong> "
                    f"<span class='muted'>(attempt #{act['id']})</span></div>"
                    f"<div class='muted mono'>started {_esc(act['started'])}</div>"
                )
            elif task["latest_result"] is not None:
                res = task["latest_result"]["result"]
                if res:
                    reason_html = f"<div class='text-block'>{_esc(res['reason'])}</div>"
                    score_html = _render_scores_cell(res["scores"])
                    detail = f"{score_html}{reason_html}{_render_hints(res['triage_hints'])}"
                else:
                    detail = "<span class='muted'>unreadable result record</span>"
            else:
                detail = "<span class='muted'>waiting to be claimed</span>"

            rows.append(
                f"<tr>"
                f"<td class='mono num'>#{task['id']}</td>"
                f"<td><span class='badge badge-{state}'>{label}</span></td>"
                f"<td><div>{_esc(task['module'])}</div>{unit_line}</td>"
                f"<td>{target_html}<div class='muted num'>{_fmt_int(task['total_bytes'])} B · {task['attempt_count']} attempt(s)</div></td>"
                f"<td>{detail}</td>"
                f"</tr>"
            )
        col_head = "Active Worker" if state == "claimed" else "Latest Result"
        chunks.append(
            "<div class='table-wrap'><table><thead><tr>"
            f"<th>Task</th><th>State</th><th>Module / Unit</th><th>Targets</th><th>{col_head}</th>"
            "</tr></thead><tbody>"
            + "".join(rows)
            + "</tbody></table></div>"
        )
    return "".join(chunks)


def _render_results_section(snap):
    results = snap["recent_results"]
    if not results:
        return "<p class='empty'>No finished attempts yet.</p>"
    rows = []
    for rec in results:
        outcome = rec["outcome"]
        res = rec["result"]
        if res:
            score_html = _render_scores_cell(res["scores"])
            usage_html = _render_usage_cell(res["usage"])
            reason_html = (
                f"<div class='text-block'>{_esc(res['reason'])}</div>"
                f"{_render_hints(res['triage_hints'])}"
            )
        else:
            score_html = "<span class='muted'>unavailable</span>"
            usage_html = "<span class='muted'>unavailable</span>"
            reason_html = "<span class='muted'>unreadable result record</span>"
        unit_line = f"<div class='muted mono'>{_esc(rec['unit'])}</div>" if rec["unit"] else ""
        rows.append(
            f"<tr>"
            f"<td class='mono num'>#{rec['id']}<div class='muted'>task #{rec['task']}</div></td>"
            f"<td><span class='badge badge-{outcome}'>{_esc(outcome)}</span></td>"
            f"<td><div>{_esc(rec['worker'])}</div><div class='muted mono'>{_esc(rec['finished'])}</div></td>"
            f"<td><div>{_esc(rec['module'])}</div>{unit_line}</td>"
            f"<td>{score_html}</td>"
            f"<td>{usage_html}</td>"
            f"<td>{reason_html}</td>"
            f"</tr>"
        )
    return (
        "<div class='table-wrap'><table><thead><tr>"
        "<th>Attempt</th><th>Outcome</th><th>Worker / Finished</th>"
        "<th>Module / Unit</th><th>Scores</th><th>Tokens</th><th>Reason / Hints</th>"
        "</tr></thead><tbody>"
        + "".join(rows)
        + "</tbody></table></div>"
    )


def _render_tag_filter(snap):
    active_tag = snap["filter_tag"]
    merged = {}
    for entry in snap["board"]["tags"]:
        merged[entry["tag"]] = merged.get(entry["tag"], 0) + entry["count"]
    for entry in snap["discoveries"]["tags"]:
        merged[entry["tag"]] = merged.get(entry["tag"], 0) + entry["count"]
    top_tags = sorted(merged.items(), key=lambda kv: (-kv[1], kv[0]))[:20]

    pills = []
    all_cls = "badge badge-tag active" if active_tag is None else "badge badge-tag"
    pills.append(f"<a class='{all_cls}' href='/#notes'>all</a>")
    for tag, count in top_tags:
        cls = "badge badge-tag active" if active_tag == tag else "badge badge-tag"
        pills.append(
            f"<a class='{cls}' href='{_esc(_tag_url(tag))}'>{_esc(tag)} ({count})</a>"
        )
    clear_link = "<a class='btn' href='/#notes'>Clear</a>" if active_tag is not None else ""
    return (
        "<form class='filter-bar' method='get' action='/'>"
        "<label for='tag-input' class='muted'>Tag filter:</label>"
        f"<input id='tag-input' type='text' name='tag' maxlength='{MAX_TAG_LEN}' "
        f"placeholder='e.g. unit/exe' value='{_esc(active_tag or '')}'>"
        "<button type='submit'>Filter</button>"
        f"{clear_link}"
        f"<div class='tag-pills'>{''.join(pills)}</div>"
        "</form>"
    )


def _render_board_section(snap):
    messages = snap["board"]["messages"]
    if not messages:
        if snap["filter_tag"] is not None:
            return f"<p class='empty'>No board messages tagged <span class='mono'>{_esc(snap['filter_tag'])}</span>.</p>"
        return "<p class='empty'>No board messages yet.</p>"
    items = []
    for msg in messages:
        items.append(
            "<div class='note-item'>"
            "<div class='note-meta'>"
            f"<span class='mono'>#{msg['id']}</span>"
            f"<a class='badge badge-tag' href='{_esc(_tag_url(msg['tag']))}'>{_esc(msg['tag'])}</a>"
            f"<span class='note-author'>{_esc(msg['author'])}</span>"
            f"<span class='mono'>{_esc(msg['created_at'])}</span>"
            "</div>"
            f"<div class='text-block'>{_esc(msg['text'])}</div>"
            "</div>"
        )
    return "<div class='note-list'>" + "".join(items) + "</div>"


def _render_discoveries_section(snap):
    disc = snap["discoveries"]["items"]
    if not disc:
        if snap["filter_tag"] is not None:
            return f"<p class='empty'>No unverified discoveries tagged <span class='mono'>{_esc(snap['filter_tag'])}</span>.</p>"
        return "<p class='empty'>No unverified discoveries yet.</p>"
    items = []
    for row in disc:
        items.append(
            "<div class='note-item'>"
            "<div class='note-meta'>"
            f"<span class='mono'>#{row['id']}</span>"
            f"<span class='badge badge-unverified'>{_esc(row['status'])}</span>"
            f"<a class='badge badge-tag' href='{_esc(_tag_url(row['tag']))}'>{_esc(row['tag'])}</a>"
            f"<span class='note-author'>{_esc(row['author'])}</span>"
            f"<span class='mono'>{_esc(row['created_at'])}</span>"
            "</div>"
            f"<div class='text-block'>{_esc(row['text'])}</div>"
            "<div class='evidence'>"
            "<span class='muted'>Evidence:</span>"
            f"<div class='text-block'>{_esc(row['evidence'])}</div>"
            "</div>"
            "</div>"
        )
    return "<div class='note-list'>" + "".join(items) + "</div>"


def render_html(snap, template_text=None):
    if template_text is None:
        template_text = TEMPLATE_PATH.read_text(encoding="utf-8")
    shown_res = len(snap["recent_results"])
    total_res = snap["total_results"]
    results_badge = f"{shown_res}" if shown_res == total_res else f"{shown_res} of {total_res}"
    shown_board = len(snap["board"]["messages"])
    total_board = snap["board"]["total"]
    board_badge = f"{shown_board}" if shown_board == total_board else f"{shown_board} of {total_board}"
    shown_disc = len(snap["discoveries"]["items"])
    total_disc = snap["discoveries"]["total_unverified"]
    disc_badge = f"{shown_disc}" if shown_disc == total_disc else f"{shown_disc} of {total_disc}"
    refresh_url = _tag_url(snap["filter_tag"])

    return Template(template_text).substitute(
        generated_at=_esc(snap["generated_at"]),
        refresh_url=_esc(refresh_url),
        total_tasks=snap["counts"]["total"],
        summary_cards=_render_summary_cards(snap),
        tasks_section=_render_tasks_section(snap),
        outcomes_section=_render_outcomes(snap),
        research_section=_render_research(snap),
        results_badge=results_badge,
        results_section=_render_results_section(snap),
        tag_filter_bar=_render_tag_filter(snap),
        board_badge=board_badge,
        board_section=_render_board_section(snap),
        discoveries_badge=disc_badge,
        discoveries_section=_render_discoveries_section(snap),
    )


def _host_is_allowed(host_header):
    if not host_header:
        return True
    raw = host_header.strip().lower()
    if raw.startswith("["):
        end = raw.find("]")
        if end == -1:
            return False
        host = raw[: end + 1]
    else:
        host = raw.split(":", 1)[0]
    return host in ALLOWED_HOSTS


def make_handler(db_path):
    template_text = TEMPLATE_PATH.read_text(encoding="utf-8")
    db_file = Path(db_path)

    class DashboardHandler(BaseHTTPRequestHandler):
        protocol_version = "HTTP/1.1"

        def _send_headers(self, status, content_type, length, extra=None):
            self.send_response(status)
            self.send_header("Content-Type", content_type)
            self.send_header("Content-Length", str(length))
            self.send_header("Content-Security-Policy", CSP)
            self.send_header("X-Content-Type-Options", "nosniff")
            self.send_header("X-Frame-Options", "DENY")
            self.send_header("Referrer-Policy", "no-referrer")
            self.send_header("Cache-Control", "no-store")
            if extra:
                for key, value in extra.items():
                    self.send_header(key, value)
            self.end_headers()

        def _send_bytes(self, status, content_type, body, head_only=False, extra=None):
            self._send_headers(status, content_type, len(body), extra=extra)
            if not head_only:
                self.wfile.write(body)

        def _handle(self, head_only=False):
            if not _host_is_allowed(self.headers.get("Host")):
                self._send_bytes(
                    HTTPStatus.FORBIDDEN,
                    "text/plain; charset=utf-8",
                    b"Forbidden: loopback Host header required.\n",
                    head_only=head_only,
                )
                return

            parsed = urlsplit(self.path)
            if parsed.path == "/favicon.ico":
                self._send_headers(HTTPStatus.NO_CONTENT, "image/x-icon", 0)
                return
            if parsed.path not in ("/", "/api/status"):
                self._send_bytes(
                    HTTPStatus.NOT_FOUND,
                    "text/plain; charset=utf-8",
                    b"Not found.\n",
                    head_only=head_only,
                )
                return

            params = parse_qs(parsed.query, keep_blank_values=False)
            raw_tag = params.get("tag", [None])[0]
            tag = _clean_tag(raw_tag)

            try:
                with closing(connect_readonly(db_file)) as db:
                    snap = build_snapshot(db, tag=tag)
            except (FileNotFoundError, ValueError, sqlite3.Error):
                body = b"Dashboard unavailable: cannot read coordinator database.\n"
                if parsed.path == "/api/status":
                    body = json.dumps({"error": "cannot read coordinator database"}).encode("utf-8")
                    ctype = "application/json; charset=utf-8"
                else:
                    ctype = "text/plain; charset=utf-8"
                self._send_bytes(HTTPStatus.SERVICE_UNAVAILABLE, ctype, body, head_only=head_only)
                return

            if parsed.path == "/api/status":
                body = json.dumps(snap, indent=2, ensure_ascii=True).encode("utf-8")
                self._send_bytes(
                    HTTPStatus.OK,
                    "application/json; charset=utf-8",
                    body,
                    head_only=head_only,
                )
                return

            page = render_html(snap, template_text=template_text).encode("utf-8")
            self._send_bytes(
                HTTPStatus.OK,
                "text/html; charset=utf-8",
                page,
                head_only=head_only,
            )

        def do_GET(self):
            self._handle(head_only=False)

        def do_HEAD(self):
            self._handle(head_only=True)

        def _method_not_allowed(self):
            self._send_bytes(
                HTTPStatus.METHOD_NOT_ALLOWED,
                "text/plain; charset=utf-8",
                b"Method not allowed: read-only dashboard.\n",
                extra={"Allow": "GET, HEAD"},
            )

        do_POST = _method_not_allowed
        do_PUT = _method_not_allowed
        do_PATCH = _method_not_allowed
        do_DELETE = _method_not_allowed
        do_OPTIONS = _method_not_allowed

        def log_message(self, format, *args):
            # Keep logs concise and avoid printing query strings or local paths.
            return

    return DashboardHandler


def create_server(db_path=DEFAULT_DB, port=DEFAULT_PORT):
    """Create a loopback-only read-only dashboard server."""
    if not _is_int(port) or not (0 <= port <= 65535):
        raise ValueError("Port must be an integer between 0 and 65535")
    # Validate database path and schema up front without writing anything.
    with closing(connect_readonly(db_path)):
        pass
    return ThreadingHTTPServer((LOOPBACK_HOST, port), make_handler(db_path))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--db", type=Path, default=DEFAULT_DB, help="path to coordinator SQLite file")
    parser.add_argument("--port", type=int, default=DEFAULT_PORT, help="loopback port (default: 8080)")
    args = parser.parse_args()
    with create_server(args.db, args.port) as server:
        host, port = server.server_address[:2]
        print(f"Coordinator dashboard listening on http://{host}:{port}/ (read-only)", flush=True)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            print("\nStopped.", flush=True)


if __name__ == "__main__":
    try:
        main()
    except (FileNotFoundError, ValueError, OSError, sqlite3.Error) as error:
        raise SystemExit(f"Dashboard: {error}")
