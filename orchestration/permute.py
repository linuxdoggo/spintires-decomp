"""Bounded source alternatives for review in isolated trial units."""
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


def alternatives(definition):
    """Keep proposals local to a single body. Float rounding needs review."""
    yield from swaps(definition)
    signature, _, tail = definition.partition("{")
    body = "{" + tail
    if any(t in body for t in ("#", "/*", "//", "\\", '"', "'", "__")):
        return
    # Invert one signed-local guard. Preserve evaluation count and each
    # path's store/return order. No floats, overloaded tests or expressions.
    guard = re.fullmatch(
        r"\{\s*int (\w+) = ((?:this->)?\w+);\s*"
        r"if *\(\1 (<|>=|>|<=|==|!=) 0\)\s*return ([01]);\s*"
        r"((?:this->)?\w+) = \1;\s*return ([01]);\s*\}", body)
    if guard:
        name, source, op, early, dest, normal = guard.groups()
        inverse = {"<": ">=", ">=": "<", ">": "<=", "<=": ">", "==": "!=", "!=": "=="}
        yield (f"{{\n    int {name} = {source};\n    if ({name} {inverse[op]} 0) {{\n"
               f"        {dest} = {name};\n        return {normal};\n    }}\n    return {early};\n}}")
    # Two local initializers read distinct members with no intervening writes.
    # Restrict to a leading integer/pointer pair to avoid crossing control flow.
    member = r"    (?:int|unsigned int|s32|u32|\w+\*) +(\w+) = this->(\w+);\n"
    reads = re.match(r"\{\n(" + member + r")(" + member + r")", body)
    if reads and reads[2] != reads[5] and reads[3] != reads[6]:
        yield "{\n" + reads[4] + reads[1] + body[reads.end():]
    # Adjacent zero-extended fields read through the same pointer.
    load = r"    (?:unsigned int|u32) (\w+) = static_cast<unsigned int>\((\w+)->(\w+)\);\n"
    for pair in re.finditer("^(" + load + ")(" + load + ")", body, re.MULTILINE):
        if (pair[3] == pair[7] and pair[4] != pair[8] and pair[2] != pair[6]
                and pair[3] not in (pair[2], pair[6])
                and body[:pair.start()].rstrip().endswith(("{", ";", "}"))):
            yield body[:pair.start()] + pair[5] + pair[1] + body[pair.end():]
            # Try changing only the order of the associated local arithmetic.
            update = (rf"^(    {pair[2]} -= (\w+)->\w+;\n)"
                      rf"(    {pair[6]} -= \2->\w+;\n)")
            steps = re.match(update, body[pair.end():].lstrip("\n"))
            if steps and steps[2] not in (pair[2], pair[6]):
                yield body[:pair.end()] + body[pair.end():].replace(steps[0], steps[3] + steps[1], 1)
    # MSVC9 may round the x87 result at a named float assignment.
    if signature.strip().startswith("float ") and "resultValue" not in definition:
        end = re.search(r"(?m)^( +)return ([^;{}]+);\s*}\s*\Z", body)
        if end and body[:end.start()].rstrip().endswith(("{", ";", "}")):
            indent, expression = end.groups()
            yield (body[:end.start()] + indent + "float resultValue = " + expression +
                   ";\n" + indent + "return resultValue;\n}")
    # Reorder pure unsigned operands in a single return expression.
    simple = re.fullmatch(r"\s*(?:u32|unsigned int) +[\w:]+\( *" + UINT +
                          r" +(\w+), *" + UINT + r" +(\w+) *\) *(?:const)?\s*", signature)
    if simple:
        a, b = simple.groups()
        expr = re.fullmatch(r"(\{\s*return +)" + a + r" *(\+|\*|&|\||\^) *" + b +
                            r"(;\s*})", body)
        if expr:
            yield expr[1] + b + " " + expr[2] + " " + a + expr[3]
    # Swap two adjacent independent member stores (e.g. this->a = 0; this->b = 0;).
    store = re.compile(
        r"^( +)(this->(\w+)) *= *([\w.+\-]+); *\n$"
    )
    lines = body.splitlines(keepends=True)
    for i in range(len(lines) - 1):
        if not "".join(lines[:i]).rstrip().endswith(("{", ";", "}")):
            continue
        a, b = store.fullmatch(lines[i]), store.fullmatch(lines[i + 1])
        if not a or not b or a[1] != b[1] or a[3] == b[3]:
            continue
        if a[3] in re.findall(r"\w+", b[4]) or b[3] in re.findall(r"\w+", a[4]):
            continue
        yield "".join(lines[:i] + [lines[i + 1], lines[i]] + lines[i + 2:])
    # Swap simple side-effect-free comparison operands (a op b -> b flip(op) a).
    flip = {"==": "==", "!=": "!=", "<": ">", ">": "<", "<=": ">=", ">=": "<="}
    operand = r"(?:(?:this->)?[\w]+(?:->[\w]+|\.[\w]+|\[[^\[\];=]+\])*|-?(?:0[xX][\da-fA-F]+|\d+)[uUfFlL]*)"
    cmp_re = re.compile(
        r"\bif\s*\(\s*(" + operand + r")\s*(==|!=|<=|>=|<|>)\s*(" + operand + r")\s*\)"
    )
    for m in cmp_re.finditer(body):
        lhs, op, rhs = m.group(1), m.group(2), m.group(3)
        if lhs == rhs or "++" in lhs or "++" in rhs or "--" in lhs or "--" in rhs:
            continue
        if any(s[0].isdigit() or (s[0] == "-" and len(s) > 1 and s[1].isdigit()) for s in (lhs, rhs)):
            continue
        replaced = f"if ({rhs} {flip[op]} {lhs})"
        yield body[:m.start()] + replaced + body[m.end():]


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
        bodies = [body for body in alternatives(span[2])
                  if len(body) <= 4096 and "__" not in body
                  and not re.search(r"\b(asm|volatile)\b", body)][:5]
        if bodies:
            spans[symbol] = span
            proposals[annotations[symbol]["address"]] = bodies
    if not proposals:
        print("No eligible local permutations")
        return
    reply = json.dumps(proposals, indent=2)
    (folder / "swaps.json").write_text(reply)
    after = batch.evaluate(folder, unit, baseline, spans, reply, folder)
    gained = sum(annotations[s]["size"] for s in scores if scores[s] < 100 and after[s] == 100)
    print(f"Local permutations gained {gained} objdiff exact bytes. Review results.json and any candidate.cpp.")
