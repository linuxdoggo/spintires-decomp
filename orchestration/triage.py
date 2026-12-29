"""Generate a small, offline prompt from decomp_build.py --diff-text."""
import sys


def excerpt(diff):
    lines = diff.splitlines()
    headers = [i for i, line in enumerate(lines) if line.startswith(("TARGET (", "BASE ("))]
    if len(headers) != 2 or not lines[headers[0]].startswith("TARGET (") or not lines[headers[1]].startswith("BASE ("):
        raise ValueError("expected one TARGET and one BASE section")
    result = []
    differences = 0
    for start, stop in zip(headers, [headers[1], len(lines)]):
        result.append(lines[start])
        indices = set()
        for i in range(start + 1, stop):
            if lines[i].startswith("  !! "):
                differences += 1
                indices.update(range(max(start + 1, i - 1), min(stop, i + 2)))
        previous = None
        for i in sorted(indices):
            if previous is not None and i > previous + 1:
                result.append("     ...")
            result.append(lines[i])
            previous = i
    if not differences:
        raise ValueError("no marked differences to triage")
    return "\n".join(result)


def prompt(diff):
    result = [
        "Read-only triage. No tools, no files, no code changes. In under 100 words "
        "classify the first remaining mismatch in this MSVC9 x86 function as referent, "
        "call-set, control flow, register/schedule, custom ABI or EH frame. State the "
        "evidence (TARGET retail, BASE compiled), whether it is exact, and what cannot "
        "be concluded. Only marked !! instructions differ. Context excerpts:"
    ]
    result.append(excerpt(diff))
    text = "\n".join(result)
    if len(text) > 4000:
        raise ValueError("excerpt exceeds 4000 characters, choose a smaller diff")
    return text


if __name__ == "__main__":
    try:
        print(prompt(sys.stdin.read()))
    except ValueError as exc:
        sys.exit(str(exc))
