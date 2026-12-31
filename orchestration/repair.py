"""Repair simple trial declarations and map annotations to unique MSVC9 symbols."""
import re
import subprocess

from agents import ROOT, decomp_build

SIG = re.compile(r"(?:(?P<result>[\w *&]+?)\s+)?(?:(?P<owner>\w+)::)?"
                 r"(?P<name>\w+)\s*(?P<args>\([^(){};]*\)\s*(?:const\b)?)\s*\{")


def definitions(text):
    for line in re.finditer(r"(?m)^[ \t]*//[ \t]*FUNCTION:[^\n]*", text):
        annotation = decomp_build.FUNC_RE.fullmatch(line[0])
        if not annotation:
            raise ValueError("Malformed function annotation")
        start = re.compile(r"(?:[ \t]*(?://[^\n]*)?\n)*[ \t]*").match(text, line.end()).end()
        match = SIG.match(text, start)
        if not match:
            raise ValueError(f"Expected a simple definition immediately after {annotation[2]}")
        if not match["result"] and match["owner"] != match["name"]:
            raise ValueError("Missing return type")
        yield line.start() + annotation.start(3), annotation[3], match


def _scan_braced(text, open_brace):
    """Return index of matching '}' for text[open_brace] == '{', or None."""
    depth = 0
    i = open_brace
    n = len(text)
    while i < n:
        ch = text[i]
        if ch == "/" and i + 1 < n and text[i + 1] == "/":
            nl = text.find("\n", i + 2)
            i = n if nl == -1 else nl + 1
            continue
        if ch == "/" and i + 1 < n and text[i + 1] == "*":
            end = text.find("*/", i + 2)
            if end == -1:
                return None
            i = end + 2
            continue
        if ch in ('"', "'"):
            quote = ch
            i += 1
            while i < n:
                if text[i] == "\\":
                    i += 2
                    continue
                if text[i] == quote:
                    i += 1
                    break
                i += 1
            continue
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return None


def _strip_nested_braces(body):
    """Return only top-level text of a struct/class body, masking nested {...}."""
    out = []
    depth = 0
    i = 0
    n = len(body)
    while i < n:
        ch = body[i]
        if ch == "/" and i + 1 < n and body[i + 1] == "/":
            nl = body.find("\n", i + 2)
            i = n if nl == -1 else nl + 1
            continue
        if ch == "/" and i + 1 < n and body[i + 1] == "*":
            end = body.find("*/", i + 2)
            if end == -1:
                break
            i = end + 2
            continue
        if ch in ('"', "'"):
            quote = ch
            i += 1
            while i < n:
                if body[i] == "\\":
                    i += 2
                    continue
                if body[i] == quote:
                    i += 1
                    break
                i += 1
            continue
        if ch == "{":
            depth += 1
        elif ch == "}":
            if depth > 0:
                depth -= 1
        elif depth == 0:
            out.append(ch)
        i += 1
    return "".join(out)


def _find_records(text, owner):
    """Find (body_start, body_end, body_text, keyword) for struct/class owner definitions."""
    results = []
    pattern = re.compile(r"\b(struct|class)\s+" + re.escape(owner) + r"\b\s*\{")
    for match in pattern.finditer(text):
        open_brace = match.end() - 1
        close_brace = _scan_braced(text, open_brace)
        if close_brace is None:
            continue
        after = re.match(r"\s*;", text[close_brace + 1:])
        if not after:
            continue
        results.append((open_brace + 1, close_brace, text[open_brace + 1:close_brace], match.group(1)))
    return results


def _is_simple_preamble_tail(tail):
    """Check whether tail contains only struct/class definitions and DECOMP_OFFSET_ASSERTs."""
    i = 0
    n = len(tail)
    seen_item = False
    while i < n:
        ws = re.match(r"(?:\s|//[^\n]*|/\*.*?\*/)+", tail[i:], re.DOTALL)
        if ws:
            i += ws.end()
            continue
        m_rec = re.match(r"(?:struct|class)\s+\w+\s*\{", tail[i:])
        if m_rec:
            open_brace = i + m_rec.end() - 1
            close_brace = _scan_braced(tail, open_brace)
            if close_brace is None or "#" in tail[open_brace:close_brace]:
                return False
            semi = re.match(r"\s*;", tail[close_brace + 1:])
            if not semi:
                return False
            i = close_brace + 1 + semi.end()
            seen_item = True
            continue
        m_assert = re.match(r"DECOMP_OFFSET_ASSERT\([^()]*\);", tail[i:])
        if m_assert:
            i += m_assert.end()
            seen_item = True
            continue
        return False
    return seen_item


def preamble(text):
    """Recognize a simple trailing block of structs and offset assertions."""
    first = re.search(r"(?m)^[ \t]*//[ \t]*FUNCTION:", text)
    structs = re.search(r"(?m)^(?:struct|class) \w+\s*\{", text)
    if first and structs and first.start() < structs.start():
        split = text.rfind("}", 0, structs.start()) + 1
        tail = text[split:]
        if (not split or text[:first.start()].strip() not in ("", '#include "decomp_macros.h"')
                or not _is_simple_preamble_tail(tail)):
            raise ValueError("Review declaration order manually")
        text = text[:first.start()] + tail + "\n" + text[first.start():split] + "\n"
    if not re.search(r'(?m)^\s*#include\s+"decomp_macros.h"', text):
        text = '#include "decomp_macros.h"\n' + text
    return text


def declarations(text):
    inserts = {}
    seen = set()
    for _, _, match in definitions(text):
        owner, name = match["owner"], match["name"]
        if (owner, name) in seen:
            raise ValueError(f"Ambiguous or overloaded method {name}")
        seen.add((owner, name))
        if not owner:
            continue
        records = _find_records(text, owner)
        if len(records) != 1:
            raise ValueError(f"Expected one simple struct {owner}")
        _, body_end, body_text, keyword = records[0]
        top_level = _strip_nested_braces(body_text)
        if re.search(r"\b" + re.escape(name) + r"\s*\(", top_level):
            continue
        if keyword == "class" or re.search(r"\b(private|protected)\s*:", top_level):
            raise ValueError("Review access specifiers manually")
        result = match["result"] + " " if match["result"] else ""
        decl = f'    {result}{name}{match["args"].strip()};\n'
        inserts.setdefault(body_end, []).append(decl)
    for pos in sorted(inserts, reverse=True):
        text = text[:pos] + "\n" + "".join(inserts[pos]) + text[pos:]
    return text


def resolve(text, symbols):
    changes = {}
    for pos, old, match in reversed(list(definitions(text))):
        owner, name = match["owner"], match["name"]
        prefix = f"?{name}@" + (owner + "@" if owner else "")
        if owner == name:
            prefix = f"??0{owner}@"
        options = [s for s in symbols if s.startswith(prefix) or
                   (not owner and re.fullmatch(r"[_@]" + name + r"(?:@\d+)?", s))]
        if len(options) != 1:
            raise ValueError(f"Expected one compiler symbol for {name}, found {len(options)}")
        new = options[0]
        if old != new:
            changes[old] = new
            text = text[:pos] + new + text[pos+len(old):]
    return text, changes


def repair(path, no_sse2):
    text = declarations(preamble(path.read_text()))
    path.write_text(text)
    obj = path.with_suffix(".obj")
    compiler, cl = decomp_build.detect_compiler()
    if compiler != "msvc9":
        raise ValueError("Symbol resolution requires MSVC9")
    decomp_build.compile_unit(compiler, cl, path, obj, [], no_sse2=no_sse2)
    raw = subprocess.check_output([ROOT / ".tools/llvm-mingw/bin/llvm-nm", obj], text=True)
    symbols = [line.split()[-1] for line in raw.splitlines() if " T " in line]
    fixed, changes = resolve(text, symbols)
    path.write_text(fixed)
    return changes
