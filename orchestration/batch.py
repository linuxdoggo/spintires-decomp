"""One proposal-only turn for a small unit, followed by local scoring."""
from io import StringIO
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

from handoff import FUNC_RE
from triage import excerpt
from worker import run


def bodies(text, wanted):
    """Locate simple, annotated definitions with a column-zero closing brace."""
    lines = text.splitlines(keepends=True)
    offsets = [0]
    for line in lines:
        offsets.append(offsets[-1] + len(line))
    result = {}
    for i, line in enumerate(lines):
        match = FUNC_RE.match(line)
        if not match or match[3] not in wanted:
            continue
        for j in range(i + 1, len(lines)):
            if FUNC_RE.match(lines[j]):
                break
            if lines[j].rstrip() == "}":
                definition = text[offsets[i+1]:offsets[j]+1]
                start = definition.find("{")
                if start < 0 or definition.count("{") != definition.count("}"):
                    break
                result[match[3]] = (offsets[i+1]+start, offsets[j]+1, definition)
                break
    if set(result) != set(wanted):
        raise ValueError("Expected standalone definitions with unindented final braces")
    return result


def packet(root, unit, baseline):
    path, module, annotations, scores = baseline
    pending = [s for s, score in scores.items() if score < 100]
    if not pending:
        return "", {}
    if len(pending) > 4:
        raise ValueError("Use a smaller batch (up to four misses)")
    spans = bodies(path.read_text(), pending)
    parts = ["""Answer directly. No tools, file access, shell or external actions.
Suggest clean equivalent C++03 function bodies for MSVC 9 x86 matching.
A local harness will compile and compare them. Return ONLY a JSON object mapping
each listed address string to an array of up to three distinct alternative bodies
as escaped strings including outer braces. No signatures, comments, macros, asm,
volatile, artificial barriers, raw code bytes, casts to fake types or new helpers.
Preserve types, semantics, ABI and all field names. Use [] if blocked.
TARGET is retail, BASE is current output. !! marks objdiff differences.
Try natural changes to evaluation order, local lifetimes or expression shape.
Keep the answer concise. Do not explain or repeat the current bodies."""]
    for sym, (_, _, definition) in spans.items():
        diff = subprocess.check_output([sys.executable, "tools/decomp_build.py", "--unit",
                                        unit, "--diff-text", unit, sym], cwd=root, text=True)
        parts.append(f"{module} {annotations[sym]['address']}\n{definition}\n{excerpt(diff)}")
    prompt = "\n\n".join(parts)
    if len(prompt) > 16000:
        raise ValueError("Batch exceeds 16000 characters")
    return prompt, spans


def propose(folder, prompt, timeout, effort="high"):
    (folder / "prompt.txt").write_text(prompt)
    reply = StringIO()
    with tempfile.TemporaryDirectory() as work:
        session = run(Path(work), effort, prompt, timeout, reply=reply)
    (folder / "session.txt").write_text(session)
    (folder / "reply.txt").write_text(reply.getvalue())
    return reply.getvalue()


def alternatives(reply, allowed):
    data = json.loads(reply.strip().removeprefix("```json").removesuffix("```"))
    if not isinstance(data, dict) or set(data) != set(allowed):
        raise ValueError("Proposal addresses do not match the requested misses")
    for address, options in data.items():
        if not isinstance(options, list) or len(options) > 3:
            raise ValueError("Expected up to three bodies per address")
        for body in options:
            if not isinstance(body, str) or len(body) > 4096:
                raise ValueError("Invalid proposal")
            body = body.strip()
            if (not body.startswith("{") or not body.endswith("}") or
                    re.search(r'#|\\|//|/\*|__|\b(asm|volatile)\b', body)):
                raise ValueError("Expected a plain C++ function body")
            depth = 0
            for i, char in enumerate(body):
                depth += (char == "{") - (char == "}")
                if depth < 1 and i != len(body)-1:
                    raise ValueError("Proposal escapes the target function")
            if depth:
                raise ValueError("Unbalanced braces")
            yield allowed[address], body


def evaluate(root, unit, baseline, spans, reply, folder):
    """Compile suggestions in a private copy. Never replace the worker source."""
    from handoff import build_unit

    path, module, annotations, scores = baseline
    if path.resolve() != path or not path.is_relative_to(root / "decomp/src"):
        raise ValueError("Expected a regular source under decomp/src")
    allowed = {annotations[s]["address"]: s for s in spans}
    options = list(alternatives(reply, allowed))
    # Work backwards so a longer replacement never shifts a pending span.
    options.sort(key=lambda pair: spans[pair[0]][0], reverse=True)
    ends = {symbol: span[1] for symbol, span in spans.items()}
    best = path.read_text()
    results = []
    with tempfile.TemporaryDirectory(dir=folder) as tmp:
        stage = Path(tmp)
        for name in (".tools", "Spintires", "analysis", "decomp/include", "decomp/units.d",
                     "decomp/units.json"):
            (stage / name).parent.mkdir(exist_ok=True)
            (stage / name).symlink_to(root / name)
        for name in ("tools", "decomp/src"):
            shutil.copytree(root / name, stage / name, ignore=shutil.ignore_patterns("__pycache__"))
        target = stage / path.relative_to(root)
        for symbol, body in options:
            if scores[symbol] == 100:
                continue
            start, end = spans[symbol][0], ends[symbol]
            candidate = best[:start] + body + best[end:]
            if candidate == best:
                continue
            target.write_text(candidate)
            result = {"symbol": symbol, "accepted": False}
            results.append(result)
            try:
                _, mod, ann, new = build_unit(stage, unit)
            except (subprocess.CalledProcessError, ValueError):
                result["error"] = "Build or annotation check failed"
                continue
            if (module, annotations) != (mod, ann) or new.keys() != scores.keys():
                raise ValueError("Unit contract changed")
            result["score"] = new[symbol]
            if new[symbol] > scores[symbol] and all(new[k] >= scores[k] for k in scores):
                best, scores = candidate, new
                ends[symbol] = start + len(body)
                result["accepted"] = True
    (folder / "results.json").write_text(json.dumps(results, indent=2))
    if scores != baseline[3]:
        (folder / "candidate.cpp").write_text(best)
    return scores
