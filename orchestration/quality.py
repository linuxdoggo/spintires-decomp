"""Conservative static source-quality checks for automatic patch candidates.

Exposes ``check(text: str) -> list[str]``, returning human-readable blocking
issues against AGENTS.md and PROJECT.md rules before automatic patch
generation. An empty list means no static blockers were detected; human review
and compiler/objdiff verification remain required.

Limitations:
- Uses lexical and regex C++03 heuristics rather than a full C++ parser or
  semantic analyzer. Complex templates, nested or anonymous struct/union
  layouts, multi-level typedefs, and subtle semantic workarounds are outside
  scope.
- Strips C/C++ comments before inspecting code so legitimate explanatory notes
  are never flagged. Comment-only markers (such as ``// TODO``) are therefore
  not flagged here.
- Intentionally conservative: blocks constructs that may be valid after human
  review (for example ``#pragma optimize``, intentionally empty 1-byte ``ret``
  bodies, the sanctioned ``_ReadWriteBarrier()`` in RB-tree ``dec`` bodies,
  extra ``#include`` directives, or initialized byte lookup tables).
- Does not verify byte-match scores, annotations, calling conventions,
  ownership, referent accuracy, or readable naming.
"""
import re

_ALLOWED_INCLUDE = '"decomp_macros.h"'
_ADDR_THRESHOLD = 0x10000

_COMMENT_OR_LITERAL_RE = re.compile(
    r'"(?:\\.|[^"\\\n])*"'
    r"|'(?:\\.|[^'\\\n])*'"
    r"|//[^\n]*"
    r"|/\*[\s\S]*?(?:\*/|$)"
)
_LITERAL_RE = re.compile(
    r'"(?:\\.|[^"\\\n])*"'
    r"|'(?:\\.|[^'\\\n])*'"
)
_DIRECTIVE_RE = re.compile(r"(?m)^[ \t]*#[ \t]*([A-Za-z_]\w*)?(.*)$")
_FENCE_RE = re.compile(r"(?m)^[ \t]*```")

_ASM_RE = re.compile(r"\b(?:__asm(?:__)?|_asm|asm)\b")
_EMIT_RE = re.compile(r"\b__emit\b")
_DECLSPEC_RE = re.compile(r"\b__declspec\s*\(([^)]*)\)")
_ATTRIBUTE_RE = re.compile(r"\b__attribute__\b")
_PRAGMA_OP_RE = re.compile(r"\b__pragma\b")
_VOLATILE_RE = re.compile(r"\bvolatile\b")
_STATIC_ASSERT_RE = re.compile(r"\bstatic_assert\b")
_BARRIER_RE = re.compile(
    r"\b(?:_ReadWriteBarrier|_ReadBarrier|_WriteBarrier|"
    r"MemoryBarrier|__memory_barrier|_mm_mfence|_mm_lfence|_mm_sfence)\b"
)
_INTRINSIC_HACK_RE = re.compile(
    r"\b(?:__assume|__noop|__int2c|__ud2|"
    r"__readfsbyte|__readfsword|__readfsdword|"
    r"__writefsbyte|__writefsword|__writefsdword|"
    r"_ReturnAddress|_AddressOfReturnAddress|__returnaddress)\b"
)
_NONSTANDARD_ABI_RE = re.compile(
    r"\b(?:__clrcall|__vectorcall|__regcall|__syscall)\b"
)
_BYTE_ARRAY_INIT_RE = re.compile(
    r"\b(?:(?:unsigned|signed)\s+)?(?:char|u8|s8|BYTE|uint8_t|int8_t)\s+"
    r"\w+\s*\[[^\]]*\]\s*=\s*\{([^}]*)\}"
)
_HEX_STRING_ARRAY_RE = re.compile(
    r'\b(?:(?:unsigned|signed)\s+)?(?:char|u8|s8|BYTE|uint8_t|int8_t)\s+'
    r'\w+\s*\[[^\]]*\]\s*=\s*"[^"]*\\x[0-9a-fA-F]{2}'
)
_STRING_FN_CAST_RE = re.compile(
    r'(?:reinterpret_cast\s*<[^<>]*\(\s*(?:__\w+\s*)?\*\s*\)\s*\([^()]*\)[^<>]*>\s*\(\s*"'
    r'|\(\s*[^()]*\(\s*(?:__\w+\s*)?\*\s*\)\s*\([^()]*\)\s*\)\s*")'
)
_REINTERPRET_ADDR_RE = re.compile(
    r"\breinterpret_cast\s*<[^<>]*\*[^<>]*>\s*\(\s*(0[xX][0-9a-fA-F]+)[uUlL]*\s*\)"
)
_C_CAST_ADDR_RE = re.compile(
    r"\(\s*(?:(?:const|struct|class|unsigned|signed)\s+)*[A-Za-z_]\w*(?:\s*::\s*\w+)*"
    r"(?:\s*\*+\s*(?:const\s*)?)+\)\s*\(?\s*(0[xX][0-9a-fA-F]+)[uUlL]*\s*\)?"
)
_FN_CAST_ADDR_RE = re.compile(
    r"\(\s*[^()]*\(\s*(?:__\w+\s*)?\*\s*\)\s*\([^()]*\)\s*\)\s*\(?\s*(0[xX][0-9a-fA-F]+)[uUlL]*\s*\)?"
)
_RAW_THIS_OFFSET_RE = re.compile(
    r"(?:\breinterpret_cast\s*<\s*(?:const\s+)?(?:(?:unsigned|signed)\s+)?"
    r"(?:char|u8|s8|BYTE|void)\s*\*\s*>\s*\(\s*this\b\s*\)"
    r"|\(\s*(?:const\s+)?(?:(?:unsigned|signed)\s+)?(?:char|u8|s8|BYTE)\s*\*\s*\)\s*"
    r"\(?\s*this\b\s*\)?)\s*(?:[+-]|\[)"
)
_STUB_IDENT_RE = re.compile(
    r"\b(?:TODO|FIXME|XXX|UNIMPLEMENTED|NOT_IMPLEMENTED|STUB)\b"
)
_ABORT_CALL_RE = re.compile(r"\b(?:abort|_exit|terminate)\s*\(")
_ASSERT_FALSE_RE = re.compile(r"\bassert\s*\(\s*(?:0|false)\s*\)")

_INT_LITERAL_RE = re.compile(r"\b(?:0[xX][0-9a-fA-F]+|[0-9]+)[uUlL]*\b")
_OFFSET_ASSERT_RE = re.compile(r"\bDECOMP_OFFSET_ASSERT\s*\(")
_SIZE_ASSERT_RE = re.compile(r"\bDECOMP_SIZE_ASSERT\s*\(")

_STRUCT_HEADER_RE = re.compile(
    r"^(?:typedef\s+)?(struct|class)(?:\s+(\w+))?(?:\s*:\s*[^{()]+)?$"
)
_SCOPE_HEADER_RE = re.compile(r'^(?:namespace(?:\s+[A-Za-z_]\w*)?|extern\s+"")$')
_AGGREGATE_SKIP_RE = re.compile(r"^(?:typedef\s+)?(?:union|enum)\b[^{()]*$")
_MEM_INIT_RE = re.compile(r"\)\s*:\s*[A-Za-z_]\w*\s*\(")
_VOID_CAST_STMT_RE = re.compile(r"\(\s*void\s*\)\s*[A-Za-z_]\w*\s*;")

_ACCESS_LABEL_RE = re.compile(r"^(?:\s*(?:public|protected|private)\s*:)+")
_NON_FIELD_PREFIX_RE = re.compile(
    r"^(?:typedef|using|friend|static|virtual|explicit|inline|__forceinline|template)\b|~"
)
_FORWARD_TAG_RE = re.compile(r"^(?:struct|class|union|enum)(?:\s+\w+)?$")
_FN_PTR_FIELD_RE = re.compile(
    r"\(\s*(?:(?:__cdecl|__stdcall|__thiscall|__fastcall)\s*)?\*\s*"
    r"(?:const\s+)?(\w+)\s*(?:\[[^\]]*\])?\s*\)\s*\("
)
_PADDING_FIELD_RE = re.compile(
    r"^(?:_*(?:pad|padding|unk|unknown|reserved|unused|gap)(?:_\w*|(?:0x)?[0-9a-fA-F]+)?"
    r"|.*_(?:pad|padding|reserved|unused|unknown|gap)(?:_\w*|(?:0x)?[0-9a-fA-F]+)?)$",
    re.IGNORECASE,
)
_CPP_TYPE_KEYWORDS = frozenset({
    "bool", "char", "class", "const", "double", "enum", "float", "int",
    "long", "mutable", "short", "signed", "struct", "union", "unsigned",
    "void", "volatile", "wchar_t",
})


def _line_number(text: str, pos: int) -> int:
    return text.count("\n", 0, pos) + 1


def _unfold_continuations(text: str) -> str:
    """Join backslash-newline continuations while preserving line numbers."""
    text = text.replace("\r\n", "\n").replace("\r", "\n")
    out: list[str] = []
    pending = 0
    for line in text.splitlines(keepends=True):
        if line.endswith("\\\n"):
            out.append(line[:-2])
            pending += 1
        else:
            out.append(line)
            if pending:
                if not line.endswith("\n"):
                    out.append("\n")
                    pending -= 1
                out.append("\n" * pending)
                pending = 0
    if pending:
        out.append("\n" * pending)
    return "".join(out)


def _strip_comments(text: str) -> str:
    def repl(match: re.Match[str]) -> str:
        token = match.group(0)
        if token[0] in ('"', "'"):
            return token
        if token.startswith("/*"):
            return "\n" * token.count("\n") + " "
        return " "

    return _COMMENT_OR_LITERAL_RE.sub(repl, text)


def _strip_literals(text: str) -> str:
    return _LITERAL_RE.sub(lambda m: '""' if m.group(0)[0] == '"' else "''", text)


def _find_matching(text: str, open_pos: int, open_ch: str, close_ch: str) -> int:
    depth = 0
    for idx in range(open_pos, len(text)):
        ch = text[idx]
        if ch == open_ch:
            depth += 1
        elif ch == close_ch:
            depth -= 1
            if depth == 0:
                return idx
    return -1


def _split_top_level(text: str, sep: str) -> list[str]:
    parts: list[str] = []
    depth = 0
    start = 0
    for idx, ch in enumerate(text):
        if ch in "([<":
            depth += 1
        elif ch in ")]>" and depth > 0:
            depth -= 1
        elif ch == sep and depth == 0:
            parts.append(text[start:idx])
            start = idx + 1
    parts.append(text[start:])
    return parts


def _is_literal_int_expr(expr: str) -> bool:
    expr = expr.strip()
    if not expr or not _INT_LITERAL_RE.search(expr):
        return False
    rem = _INT_LITERAL_RE.sub("", expr)
    return re.fullmatch(r"[\s+\-*/()<>|&~^]*", rem) is not None


def _check_directives(no_comments: str, code: str, issues: list[str]) -> None:
    for match in _FENCE_RE.finditer(no_comments):
        line = _line_number(no_comments, match.start())
        issues.append(f"Line {line}: markdown code fence found in candidate source.")

    for match in _DIRECTIVE_RE.finditer(no_comments):
        line = _line_number(no_comments, match.start())
        directive = match.group(1) or ""
        rest = match.group(2).strip()
        if directive == "include":
            if rest != _ALLOWED_INCLUDE:
                issues.append(
                    f"Line {line}: disallowed #include {rest}; automatic candidates "
                    f"may only include {_ALLOWED_INCLUDE}."
                )
        elif directive in ("define", "undef"):
            issues.append(
                f"Line {line}: preprocessor macro directive #{directive} is not "
                "allowed in automatic candidates."
            )
        elif directive == "pragma":
            issues.append(
                f"Line {line}: #pragma directive is not allowed in automatic candidates."
            )
        else:
            label = f"#{directive}" if directive else "bare #"
            issues.append(
                f"Line {line}: preprocessor directive {label} is not allowed in "
                "automatic candidates."
            )

    for match in _PRAGMA_OP_RE.finditer(code):
        line = _line_number(code, match.start())
        issues.append(f"Line {line}: __pragma is not allowed in automatic candidates.")


def _check_asm_and_hacks(no_comments: str, code: str, issues: list[str]) -> None:
    for match in _ASM_RE.finditer(code):
        line = _line_number(code, match.start())
        issues.append(f"Line {line}: inline assembly ({match.group(0)}) is forbidden.")

    for match in _EMIT_RE.finditer(code):
        line = _line_number(code, match.start())
        issues.append(f"Line {line}: __emit is forbidden.")

    for match in _DECLSPEC_RE.finditer(code):
        line = _line_number(code, match.start())
        spec = match.group(1)
        for banned in ("naked", "allocate", "code_seg"):
            if re.search(rf"\b{banned}\b", spec):
                issues.append(f"Line {line}: __declspec({banned}) is forbidden.")

    for match in _ATTRIBUTE_RE.finditer(code):
        line = _line_number(code, match.start())
        issues.append(f"Line {line}: __attribute__ is not allowed in MSVC9 candidates.")

    for match in _BYTE_ARRAY_INIT_RE.finditer(code):
        nums = _INT_LITERAL_RE.findall(match.group(1))
        if len(nums) >= 2 or (len(nums) == 1 and int(nums[0].rstrip("uUlL"), 0) != 0):
            line = _line_number(code, match.start())
            issues.append(
                f"Line {line}: initialized byte array is blocked "
                "(possible hardcoded code bytes)."
            )

    for match in _HEX_STRING_ARRAY_RE.finditer(no_comments):
        line = _line_number(no_comments, match.start())
        issues.append(
            f"Line {line}: hex-escaped byte string array is blocked "
            "(possible hardcoded code bytes)."
        )

    for match in _STRING_FN_CAST_RE.finditer(no_comments):
        line = _line_number(no_comments, match.start())
        issues.append(
            f"Line {line}: casting a string literal to a function pointer is forbidden."
        )

    for match in _VOLATILE_RE.finditer(code):
        line = _line_number(code, match.start())
        issues.append(
            f"Line {line}: volatile qualifier is blocked (scheduling/carrier hack)."
        )

    for match in _BARRIER_RE.finditer(code):
        line = _line_number(code, match.start())
        issues.append(
            f"Line {line}: compiler/memory barrier ({match.group(0)}) is not "
            "allowed in automatic candidates."
        )

    for match in _INTRINSIC_HACK_RE.finditer(code):
        line = _line_number(code, match.start())
        issues.append(
            f"Line {line}: low-level intrinsic ({match.group(0)}) is not allowed "
            "in automatic candidates."
        )

    for match in _NONSTANDARD_ABI_RE.finditer(code):
        line = _line_number(code, match.start())
        issues.append(
            f"Line {line}: non-standard calling convention ({match.group(0)}) "
            "is forbidden."
        )

    for match in _STATIC_ASSERT_RE.finditer(code):
        line = _line_number(code, match.start())
        issues.append(
            f"Line {line}: C++11 static_assert is unsupported in MSVC9; "
            "use DECOMP_OFFSET_ASSERT/DECOMP_SIZE_ASSERT."
        )

    for pattern in (_REINTERPRET_ADDR_RE, _C_CAST_ADDR_RE, _FN_CAST_ADDR_RE):
        for match in pattern.finditer(code):
            addr_text = match.group(1)
            if int(addr_text, 16) >= _ADDR_THRESHOLD:
                line = _line_number(code, match.start())
                issues.append(
                    f"Line {line}: hardcoded address cast ({addr_text}) requires "
                    "manual referent review."
                )

    for match in _RAW_THIS_OFFSET_RE.finditer(code):
        line = _line_number(code, match.start())
        issues.append(
            f"Line {line}: raw byte-offset access on 'this' bypasses struct "
            "layout and DECOMP_OFFSET_ASSERT."
        )

    for match in _STUB_IDENT_RE.finditer(code):
        line = _line_number(code, match.start())
        issues.append(
            f"Line {line}: placeholder/stub identifier ({match.group(0)}) in code."
        )

    for match in _ABORT_CALL_RE.finditer(code):
        line = _line_number(code, match.start())
        issues.append(
            f"Line {line}: abort/termination call ({match.group(0).rstrip('(').strip()}) "
            "is not allowed in automatic candidates."
        )

    for match in _ASSERT_FALSE_RE.finditer(code):
        line = _line_number(code, match.start())
        issues.append(f"Line {line}: unconditional assert failure (possible stub).")


def _check_function_body(code: str, header: str, body: str, brace_pos: int,
                         issues: list[str]) -> None:
    if _MEM_INIT_RE.search(header):
        return
    effective = _VOID_CAST_STMT_RE.sub("", body)
    effective = effective.replace(";", "").strip()
    if not effective:
        line = _line_number(code, brace_pos)
        issues.append(
            f"Line {line}: empty function body (possible stub) requires manual review."
        )
    elif re.fullmatch(r"__debugbreak\s*\(\s*\)", effective):
        line = _line_number(code, brace_pos)
        issues.append(
            f"Line {line}: trap-only function body (__debugbreak) requires manual review."
        )


def _extract_field_names(decl: str) -> list[str]:
    decl = _ACCESS_LABEL_RE.sub("", decl).strip()
    if not decl or _NON_FIELD_PREFIX_RE.match(decl):
        return []
    if _FORWARD_TAG_RE.fullmatch(decl):
        return []

    fn_ptr = _FN_PTR_FIELD_RE.search(decl)
    if fn_ptr:
        return [fn_ptr.group(1)]

    if "(" in decl:
        return []

    # Skip bitfields (':' outside scope resolution '::').
    if ":" in decl.replace("::", ""):
        return []

    names: list[str] = []
    for chunk in _split_top_level(decl, ","):
        chunk = chunk.split("=", 1)[0].strip()
        chunk = re.sub(r"\[[^\]]*\]", "", chunk).strip()
        match = re.search(r"\b([A-Za-z_]\w*)\s*$", chunk)
        if match and match.group(1) not in _CPP_TYPE_KEYWORDS:
            names.append(match.group(1))
    return names


def _at_line_start(text: str, start: int, pos: int) -> bool:
    nl = text.rfind("\n", start, pos)
    prefix_start = start if nl == -1 else nl + 1
    return not text[prefix_start:pos].strip()


def _parse_struct_members(
    code: str, body_start: int, body_end: int, issues: list[str]
) -> tuple[list[tuple[str, int]], list[str], int]:
    """Return (real_fields, pad_fields, inline_fn_count) for a struct body."""
    real_fields: list[tuple[str, int]] = []
    pad_fields: list[str] = []
    inline_fns = 0

    buf: list[str] = []
    decl_start: int | None = None
    i = body_start
    while i < body_end:
        ch = code[i]
        if ch == "#" and _at_line_start(code, body_start, i):
            nl = code.find("\n", i, body_end)
            i = body_end if nl == -1 else nl + 1
            continue
        if ch == "{":
            close = _find_matching(code, i, "{", "}")
            if close == -1 or close >= body_end:
                issues.append(f"Line {_line_number(code, i)}: unmatched '{{' brace.")
                break
            prefix = "".join(buf).strip()
            if "(" in prefix and not _FN_PTR_FIELD_RE.search(prefix):
                inline_fns += 1
                _check_function_body(code, prefix, code[i + 1:close], i, issues)
                buf.clear()
                decl_start = None
            else:
                buf.append(" ")
            i = close + 1
            continue
        if ch == ";":
            decl = "".join(buf).strip()
            if decl:
                line = _line_number(code, decl_start if decl_start is not None else i)
                for name in _extract_field_names(decl):
                    if _PADDING_FIELD_RE.match(name):
                        pad_fields.append(name)
                    else:
                        real_fields.append((name, line))
            buf.clear()
            decl_start = None
            i += 1
            continue
        if decl_start is None and not ch.isspace():
            decl_start = i
        buf.append(ch)
        i += 1

    return real_fields, pad_fields, inline_fns


def _collect_scopes(
    code: str, start: int, end: int, structs: list[tuple[list[str], int, int, int]],
    issues: list[str]
) -> int:
    """Walk top-level declarations, collecting structs and checking function bodies."""
    fn_count = 0
    stmt_start = start
    i = start
    while i < end:
        ch = code[i]
        if ch == "#" and _at_line_start(code, start, i):
            nl = code.find("\n", i, end)
            i = end if nl == -1 else nl + 1
            stmt_start = i
            continue
        if ch == ";":
            i += 1
            stmt_start = i
            continue
        if ch == "{":
            close = _find_matching(code, i, "{", "}")
            if close == -1 or close >= end:
                issues.append(f"Line {_line_number(code, i)}: unmatched '{{' brace.")
                return fn_count
            header = code[stmt_start:i].strip()
            if _SCOPE_HEADER_RE.match(header):
                fn_count += _collect_scopes(code, i + 1, close, structs, issues)
                i = close + 1
                stmt_start = i
                continue
            struct_match = _STRUCT_HEADER_RE.match(header)
            if struct_match:
                names: list[str] = []
                if struct_match.group(2):
                    names.append(struct_match.group(2))
                semi = code.find(";", close + 1, end)
                tail_end = end if semi == -1 else semi
                if header.startswith("typedef"):
                    alias = re.match(r"\s*([A-Za-z_]\w*)\b", code[close + 1:tail_end])
                    if alias and alias.group(1) not in names:
                        names.append(alias.group(1))
                structs.append((names, _line_number(code, stmt_start), i + 1, close))
                i = close + 1 if semi == -1 else semi + 1
                stmt_start = i
                continue
            if _AGGREGATE_SKIP_RE.match(header) or header.endswith("="):
                i = close + 1
                stmt_start = i
                continue
            if ")" in header:
                fn_count += 1
                _check_function_body(code, header, code[i + 1:close], i, issues)
            i = close + 1
            stmt_start = i
            continue
        i += 1
    return fn_count


def _collect_layout_asserts(
    code: str, issues: list[str]
) -> tuple[set[tuple[str, str]], set[str]]:
    offset_asserts: set[tuple[str, str]] = set()
    size_asserts: set[str] = set()

    for match in _OFFSET_ASSERT_RE.finditer(code):
        open_pos = match.end() - 1
        close = _find_matching(code, open_pos, "(", ")")
        line = _line_number(code, match.start())
        if close == -1:
            issues.append(f"Line {line}: malformed DECOMP_OFFSET_ASSERT.")
            continue
        parts = [p.strip() for p in _split_top_level(code[open_pos + 1:close], ",")]
        if len(parts) != 3 or not parts[0] or not parts[1]:
            issues.append(
                f"Line {line}: malformed DECOMP_OFFSET_ASSERT (expected 3 arguments)."
            )
            continue
        if not _is_literal_int_expr(parts[2]):
            issues.append(
                f"Line {line}: DECOMP_OFFSET_ASSERT expected offset must be a "
                f"literal constant, got {parts[2]!r}."
            )
            continue
        struct_name = parts[0].split("::")[-1].strip()
        offset_asserts.add((struct_name, parts[1]))

    for match in _SIZE_ASSERT_RE.finditer(code):
        open_pos = match.end() - 1
        close = _find_matching(code, open_pos, "(", ")")
        line = _line_number(code, match.start())
        if close == -1:
            issues.append(f"Line {line}: malformed DECOMP_SIZE_ASSERT.")
            continue
        parts = [p.strip() for p in _split_top_level(code[open_pos + 1:close], ",")]
        if len(parts) != 2 or not parts[0]:
            issues.append(
                f"Line {line}: malformed DECOMP_SIZE_ASSERT (expected 2 arguments)."
            )
            continue
        if not _is_literal_int_expr(parts[1]):
            issues.append(
                f"Line {line}: DECOMP_SIZE_ASSERT expected size must be a "
                f"literal constant, got {parts[1]!r}."
            )
            continue
        struct_name = parts[0].split("::")[-1].strip()
        size_asserts.add(struct_name)

    return offset_asserts, size_asserts


def check(text: str) -> list[str]:
    """Return human-readable blocking source-quality issues for ``text``."""
    unfolded = _unfold_continuations(text)
    no_comments = _strip_comments(unfolded)
    code = _strip_literals(no_comments)

    if not code.strip():
        return ["Candidate source is empty."]

    issues: list[str] = []
    _check_directives(no_comments, code, issues)
    _check_asm_and_hacks(no_comments, code, issues)

    structs: list[tuple[list[str], int, int, int]] = []
    fn_count = _collect_scopes(code, 0, len(code), structs, issues)
    offset_asserts, size_asserts = _collect_layout_asserts(code, issues)

    for names, struct_line, body_start, body_end in structs:
        real_fields, pad_fields, inline_fns = _parse_struct_members(
            code, body_start, body_end, issues
        )
        fn_count += inline_fns
        label = names[0] if names else "<anonymous>"
        for field_name, field_line in real_fields:
            if not any((name, field_name) in offset_asserts for name in names):
                issues.append(
                    f"Line {field_line}: missing DECOMP_OFFSET_ASSERT for "
                    f"{label}::{field_name}."
                )
        if not real_fields and pad_fields and not any(n in size_asserts for n in names):
            issues.append(
                f"Line {struct_line}: struct {label} has only padding fields "
                "and no DECOMP_SIZE_ASSERT."
            )

    if fn_count == 0 and not any("unmatched '{'" in item for item in issues):
        issues.append("No function definitions found in candidate source.")

    return list(dict.fromkeys(issues))
