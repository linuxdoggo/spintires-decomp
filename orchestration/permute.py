"""Try swapping adjacent unsigned locals derived from one unsigned parameter."""
import json
import re

import batch

UINT = r"(?:unsigned\s+int|u32)"
PARAM = re.compile(r"\(\s*" + UINT + r"\s+(\w+)\s*\)\s*(?:const\s*)?$")
LOCAL = re.compile(r"( +)" + UINT + r" +(\w+) *= *(.+); *\n")


def swaps(definition):
    """Conservative textual proposal rule for simple single-argument methods."""
    signature, _, tail = definition.partition("{")
    param = PARAM.search(signature)
    if not param or any(s in definition for s in ("#", "/*", "//", "\\", '"', "'")):
        return
    name = param[1]
    # Only the parameter, integer constants and a small set of pure operators.
    token = re.compile(r"\s+|0[xX][\da-fA-F]+[uU]?\b|\d+[uU]?\b|[()]|>>|<<|[&|^+]|\b"
                       + re.escape(name) + r"\b")
    lines = ("{" + tail).splitlines(keepends=True)
    for i in range(len(lines)-1):
        if not "".join(lines[:i]).rstrip().endswith(("{", ";", "}")):
            continue
        a, b = (LOCAL.fullmatch(s) for s in lines[i:i+2])
        if not a or not b or a[1] != b[1] or len({a[2], b[2], name}) < 3:
            continue
        if any(token.sub("", expr) or "++" in expr or name not in token.findall(expr)
               for expr in (a[3], b[3])):
            continue
        yield "".join(lines[:i] + [lines[i+1], lines[i]] + lines[i+2:])


def attempt(folder, unit, baseline):
    path, _, annotations, scores = baseline
    text = path.read_text()
    spans = {}
    proposals = {}
    for symbol, score in scores.items():
        if score == 100:
            continue
        try:
            span = batch.bodies(text, [symbol])[symbol]
        except ValueError:
            continue
        bodies = [body for body in swaps(span[2]) if len(body) <= 4096][:3]
        if bodies:
            spans[symbol] = span
            proposals[annotations[symbol]["address"]] = bodies
    if not proposals:
        print("No eligible local swaps")
        return
    reply = json.dumps(proposals, indent=2)
    (folder / "swaps.json").write_text(reply)
    after = batch.evaluate(folder, unit, baseline, spans, reply, folder)
    gained = sum(annotations[s]["size"] for s in scores if scores[s] < 100 and after[s] == 100)
    print(f"Local swaps gained {gained} objdiff exact bytes. Review results.json and any candidate.cpp.")
