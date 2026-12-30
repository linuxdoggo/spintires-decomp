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


def preamble(text):
    """Recognize a simple trailing block of structs and offset assertions."""
    first = re.search(r"(?m)^[ \t]*//[ \t]*FUNCTION:", text)
    structs = re.search(r"(?m)^struct \w+\s*\{", text)
    if first and structs and first.start() < structs.start():
        split = text.rfind("}", 0, structs.start()) + 1
        tail = text[split:]
        clean = re.sub(r"//[^\n]*", "", tail)
        if (not split or text[:first.start()].strip() not in ("", '#include "decomp_macros.h"')
                or not re.fullmatch(r"(?:\s|struct \w+\s*\{[^{}#]*\};|"
                                    r"DECOMP_OFFSET_ASSERT\([^()]*\);)+", clean)):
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
        structs = list(re.finditer(r"\bstruct\s+" + owner + r"\s*\{([^{}]*)\}\s*;", text))
        if len(structs) != 1:
            raise ValueError(f"Expected one simple struct {owner}")
        struct = structs[0]
        if re.search(r"\b" + name + r"\s*\(", struct[1]):
            continue
        if re.search(r"\b(private|protected)\s*:", struct[1]):
            raise ValueError("Review access specifiers manually")
        result = match["result"] + " " if match["result"] else ""
        decl = f'    {result}{name}{match["args"].strip()};\n'
        inserts.setdefault(struct.end(1), []).append(decl)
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
