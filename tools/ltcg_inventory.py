#!/usr/bin/env python3
"""Inventory of documented blocked / near-match sites in the decompilation.

Reads (never writes) the project's current state:

  * ``decomp/build/report.json``  -- per-unit, per-function fuzzy match percent
  * ``decomp/src/{game,exe}/*.cpp`` -- ``// FUNCTION:`` annotations and the
    free-form blocked/near-match notes around them
  * ``decomp/units.d/*.json`` + ``decomp/units.json`` -- unit configuration
  * ``analysis/<module>/functions.tsv`` -- function starts / sizes, used to
    validate every address the inventory claims

and writes only the two owned artifacts:

  * ``decomp/build/ltcg_inventory.json``
  * ``decomp/build/ltcg_inventory.md``

Every non-MATCH annotated function and every documented note that names a
function address + size/percent is classified against the wall taxonomy in
``docs/walls.md``:

    referent / inline-call-set / control-flow / register-schedule /
    LTCG-ABI / FP-frame-EH / unclassified

Classification is evidence driven: an explicit ``(LTCG ...)`` / ``(register/
schedule, 80.2%)`` label wins, then exact differing-instruction signatures
(``fcmov``/``fucomi``/``fxam`` -> FP, custom live-in registers or ``ret`` vs
``ret N`` -> LTCG-ABI, load/store order -> register/schedule, ...), then plain
class keywords from the note paragraph.  ``unclassified`` is honest: the note
carried no class evidence (it is not a guess of "probably register").

Counts and bytes are always computed from the parsed data; nothing is
hand-typed into the report.
"""

from __future__ import annotations

import argparse
import collections
import json
import os
import re
import sys

# ---------------------------------------------------------------------------
# Paths / constants
# ---------------------------------------------------------------------------

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

REPORT_PATH = os.path.join(ROOT, "decomp", "build", "report.json")
SRC_DIR = os.path.join(ROOT, "decomp", "src")
UNITS_JSON = os.path.join(ROOT, "decomp", "units.json")
UNITS_D_DIR = os.path.join(ROOT, "decomp", "units.d")
ANALYSIS_DIR = os.path.join(ROOT, "analysis")
OUT_JSON = os.path.join(ROOT, "decomp", "build", "ltcg_inventory.json")
OUT_MD = os.path.join(ROOT, "decomp", "build", "ltcg_inventory.md")

# Wall classes, in the taxonomy order of docs/walls.md.  ``unclassified`` is
# not a wall: it means no note evidence was available.
CLASSES = [
    "referent",
    "inline-call-set",
    "control-flow",
    "register-schedule",
    "ltcg-abi",
    "fp-frame-eh",
    "unclassified",
]

CLASS_LABEL = {
    "referent": "referent",
    "inline-call-set": "inline/call-set",
    "control-flow": "control flow",
    "register-schedule": "register/schedule",
    "ltcg-abi": "LTCG-ABI",
    "fp-frame-eh": "FP/frame/EH",
    "unclassified": "unclassified",
}

MODULES = ["Game.dll", "SpinTires.exe"]

# /OPT:ICF fold documented in PROJECT.md section 6: one 3-byte `ret 4` shared by
# CDXUTControl::Render (game/dxut_control) and
# hkpContactListener::collisionAddedCallback (game/wheel_listener).
KNOWN_ICF_DUPLICATES = {
    "0x100b8a40": "known /OPT:ICF fold (PROJECT.md section 6)",
}

# ---------------------------------------------------------------------------
# Annotation / note tokenising
# ---------------------------------------------------------------------------

FUNCTION_LINE = re.compile(
    r"^\s*//\s*FUNCTION:\s*"
    r"(?P<module>\S+)\s+"
    r"(?P<va>0x[0-9a-fA-F]+)\s+"
    r"(?P<symbol>\S+)"
    r"(?:\s+(?:size=(?P<size_eq>\d*)|\[size=(?P<size_br>\d*)\]))?"
)

VA_TOKEN = re.compile(r"0x([0-9a-fA-F]{6,8})")

# A VA optionally followed by a size or a percentage.  A size in parentheses
# applies to every VA before it on the line when it is the only size on the
# line (`0x... / 0x... (40B)`) or when marked `each`.
ENTRY_TOKEN = re.compile(
    r"0x([0-9a-fA-F]{6,8})"
    r"(?:(?:\s*(?:\((\d+)\s*B(?:ytes)?(?:\s*(each))?\)"
    r"|(\d+)\s*B\b"
    r"|(\d{1,3}\.\d)%"
    r"|\((\d+)\s*B(?:ytes)?\s*,\s*(\d{1,3}\.\d)%\))))?"
)

# Prefix allowed before an entry VA: whitespace, list separators and already
# consumed VA/size tokens.  Anything else (`at`, `call`, `mov`, ...) marks the
# VA as a prose reference, not an entry.
SEPARATOR_ONLY = re.compile(
    r"^[\s/,;:&()\[\]|+\-\u2261]*(?:(?:and|or)\s+)?$", re.IGNORECASE
)

RELOC_LINE = re.compile(r"^\s*//\s*RELOC:")
FUNCTION_MARK = re.compile(r"^\s*//\s*FUNCTION:")

# A VA mentioned in prose is only interesting when it is not an operand of a
# call/jump/load (`call 0x...`, `mov ..., 0x...`, `at 0x...`).
MENTION_REJECT = re.compile(
    r"(?:\bcall|\bjmp|\bpush|\bmov|\blea|\bat|\bfrom|\binto|\bto|\bcmp"
    r"|\btest|\badd|\bsub)\s*$",
    re.IGNORECASE,
)

# Blocks that document something other than a plain MATCH list.
EVIDENCE_BLOCK = re.compile(
    r"blocked|not annotated|not reconstructed|not-yet-matched|unwallable|"
    r"residue|\bwall\b|\bpartial\b|unclaimed",
    re.IGNORECASE,
)

# ---------------------------------------------------------------------------
# Wall classifier
# ---------------------------------------------------------------------------

# Explicit class labels written in the notes, e.g. `(register/schedule, 80.2%)`,
# `(LTCG caller-clean ABI)`, `(FP register, 48.6%)`, `(dead-store, 65.3%)`.
EXPLICIT_LABEL = re.compile(
    r"\(\s*("
    r"ltcg[^)]*|"
    r"register(?:/schedule)?[^)]*|"
    r"fp[^)]*|"
    r"inline[^)]*|"
    r"control[^)]*|"
    r"referent[^)]*|"
    r"dead-store[^)]*|"
    r"frame[^)]*|"
    r"eh[^)]*"
    r")\s*(?:,\s*[\d.]+%?)?\)",
    re.IGNORECASE,
)

# Tier A: an exact differing-instruction / structural signature.
SIG_FP = re.compile(
    r"\bfcmov|\bfucomi|\bfxam\b|x87 select"
    r"|and\s+esp,\s*-\s*0?x?1[06]|aligned frame"
    r"|fs:\s*\[0\]|__seh_epilog|seh prolog",
    re.IGNORECASE,
)
SIG_LTCG = re.compile(
    r"live-in|read before any write|caller-clean|callee-clean"
    r"|custom[- ]?(?:abi|cc|convention|calling|register)"
    r"|push\s+esi;\s*call|mov\s+ecx,\s*esi;\s*call"
    r"|hidden.{0,40}\b(?:return|output|out)\b|\bsret\b"
    r"|\b(?:eax|edx|esi|edi|ebx)\s*=\s*"
    r"(?:this|dst|dest|src|end|count|object|container|row|array|output|out"
    r"|ptr|pointer|matrix|input|value|first|last|val|hidden)\b"
    r"|no stack arg/ret cleanup"
    r"|ret\s*(?:vs\.?|/|instead of)\s*ret\s*4"
    r"|ret\s*4\s*(?:vs\.?|/|instead of)\s*ret\b",
    re.IGNORECASE,
)
SIG_REG = re.compile(
    r"register[/ ]?schedule|register alloc|register color|register assignment"
    r"|load order|store order|induction|schedul(?:ed|ing)"
    r"|add\s+eax,\s*-1|sub\s+eax,\s*1",
    re.IGNORECASE,
)

# Tier B: class vocabulary.
KW_LTCG = re.compile(
    r"ltcg|custom[- ]?(?:reg|abi|cc|convention|calling)"
    r"|stack-passed|stack passed"
    r"|this (?:in|on the) (?:eax|esi|edi|ebx|stack)"
    r"|(?:eax|esi|edi|ebx)\s*(?:=|holds?|is)\s*(?:this|the\b)"
    r"|custom register",
    re.IGNORECASE,
)
KW_REG = re.compile(
    r"register|schedul|coloring|allocation|hoist|reload|roundtrip"
    r"|isogen|dead.store|different register|value in (?:e[abcd]x|e[sd]i)",
    re.IGNORECASE,
)
KW_FP = re.compile(
    r"x87 vs\.? sse|no_sse2|/oy\b|/gs\b|/eh[a-z]*\b|/fp:|"
    r"frame pointer|frame slot|aligned frame|security cookie"
    r"|fp convention|fp register|\bEH state\b|\bSEH\b",
    re.IGNORECASE,
)
KW_CTRL = re.compile(
    r"control.flow|branch|loop shape|loop form|jump table|reordered"
    r"|tail.merge|early.return|graph shape|block order",
    re.IGNORECASE,
)
KW_INLINE = re.compile(
    r"\binline[sd]?\b|call-set|call set|kept a call|out of line|noinline",
    re.IGNORECASE,
)
KW_REF = re.compile(
    r"wrong (?:global|symbol|callee|field|constant)|referent|retype"
    r"|mangled name|relocation target",
    re.IGNORECASE,
)


def _explicit_class(text):
    m = EXPLICIT_LABEL.search(text)
    if not m:
        return None
    label = m.group(1).lower()
    if label.startswith("ltcg"):
        return "ltcg-abi"
    if label.startswith("register") or label.startswith("dead-store"):
        return "register-schedule"
    if label.startswith("fp") or label.startswith("frame") or label.startswith("eh"):
        return "fp-frame-eh"
    if label.startswith("inline"):
        return "inline-call-set"
    if label.startswith("control"):
        return "control-flow"
    if label.startswith("referent"):
        return "referent"
    return None


# Taxonomy order (docs/walls.md).  Used only to break ties between two
# equally strong pieces of evidence.
TAXONOMY_RANK = {
    "referent": 0,
    "inline-call-set": 1,
    "control-flow": 2,
    "register-schedule": 3,
    "ltcg-abi": 4,
    "fp-frame-eh": 5,
}


def _resolve(evidences):
    if not evidences:
        return "unclassified", 0, "no class evidence in note"
    return max(
        evidences,
        key=lambda e: (e[1], -TAXONOMY_RANK.get(e[0], len(TAXONOMY_RANK))),
    )


def classify(text):
    """Return ``(class, strength, reason)`` for a note snippet.

    strength 3 = explicit class label in the note
    strength 2 = exact instruction/structure signature
    strength 1 = class vocabulary only
    strength 0 = no evidence
    """
    if not text:
        return "unclassified", 0, "no note"
    text = re.sub(r"\s+", " ", text)
    evidences = []
    explicit = _explicit_class(text)
    if explicit:
        evidences.append((explicit, 3, "explicit note label"))
    if SIG_FP.search(text):
        evidences.append(("fp-frame-eh", 2, "FP instruction/frame signature"))
    if SIG_LTCG.search(text):
        evidences.append(("ltcg-abi", 2, "custom-register/ret signature"))
    if SIG_REG.search(text):
        evidences.append(("register-schedule", 2, "register/schedule signature"))
    for cls, rx, reason in (
        ("referent", KW_REF, "referent vocabulary"),
        ("inline-call-set", KW_INLINE, "inline/call-set vocabulary"),
        ("control-flow", KW_CTRL, "control-flow vocabulary"),
        ("register-schedule", KW_REG, "register/schedule vocabulary"),
        ("ltcg-abi", KW_LTCG, "LTCG/custom-ABI vocabulary"),
        ("fp-frame-eh", KW_FP, "FP/frame/EH vocabulary"),
    ):
        if rx.search(text):
            evidences.append((cls, 1, reason))
    return _resolve(evidences)


def combine_class(section_ctx, entry_ctx):
    """Combine a section header context with the entry's own context.

    Exact entry evidence outranks the section header; when both are equally
    strong the taxonomy order decides (earlier wall wins).
    """
    hc, hs, hr = classify(section_ctx)
    ec, es, er = classify(entry_ctx)
    if es >= 2 or hs >= 2:
        return _resolve([e for e in (
            (ec, es, er) if es else None,
            (hc, hs, hr) if hs else None,
        ) if e])
    if hc != "unclassified":
        return hc, hs, hr
    if ec != "unclassified":
        return ec, es, er
    return "unclassified", 0, "no class evidence in note"


# ---------------------------------------------------------------------------
# Source scanning
# ---------------------------------------------------------------------------


def _strip_comment(line):
    return re.sub(r"^\s*//\s?", "", line)


def parse_entry_tokens(line):
    """Extract (va, size, pct) entries from one comment line."""
    body = _strip_comment(line)
    toks = []
    for m in ENTRY_TOKEN.finditer(body):
        prefix = body[: m.start()]
        prefix = re.sub(r"0x[0-9a-fA-F]{6,8}", "", prefix)
        prefix = re.sub(
            r"\(\d+\s*B(?:ytes)?(?:\s*each)?\)"
            r"|\(\d+\s*B(?:ytes)?\s*,\s*\d{1,3}\.\d%\)"
            r"|\d+\s*B\b|\d{1,3}\.\d%", "", prefix
        )
        if not SEPARATOR_ONLY.match(prefix):
            continue
        size = None
        each = False
        pct = None
        if m.group(2):
            size = int(m.group(2))
            each = bool(m.group(3))
        elif m.group(4):
            size = int(m.group(4))
        elif m.group(5):
            pct = float(m.group(5))
        elif m.group(6):
            size = int(m.group(6))
            pct = float(m.group(7))
        toks.append(
            {"va": int(m.group(1), 16), "size": size, "pct": pct,
             "each": each, "pos": m.start()}
        )
    sized = [t for t in toks if t["size"]]
    if sized:
        if any(t["each"] for t in sized):
            for t in sized:
                if t["each"]:
                    for u in toks:
                        if u["size"] is None and u["pos"] < t["pos"]:
                            u["size"] = t["size"]
        elif len(sized) == 1:
            for u in toks:
                if u["size"] is None and u["pos"] < sized[0]["pos"]:
                    u["size"] = sized[0]["size"]
    return toks


def split_paragraphs(block):
    paras = []
    cur = []
    for line in block:
        if re.fullmatch(r"\s*//\s*", line):
            if cur:
                paras.append(cur)
                cur = []
        else:
            cur.append(line)
    if cur:
        paras.append(cur)
    return paras


def paragraph_entries(para):
    """Group a paragraph into entries.

    Returns ``(prefix, groups)`` where ``prefix`` is the header text before the
    first entry and each group carries its entry line plus continuation lines.
    """
    groups = []
    prefix = []
    cur = None
    for line in para:
        toks = parse_entry_tokens(line)
        if toks:
            if cur:
                groups.append(cur)
            cur = {"toks": toks, "lines": [line]}
        elif cur is not None:
            cur["lines"].append(line)
        else:
            prefix.append(line)
    if cur:
        groups.append(cur)
    return " ".join(_strip_comment(l) for l in prefix).strip(), groups


def block_contexts(block):
    """Walk one comment block and return per-entry contexts.

    A rolling header carries section titles across blank comment separators
    (`// x87 FCMOV selects ...:` applies to every entry below it until the
    next section header).
    """
    header = ""
    out = []
    for para in split_paragraphs(block):
        text = " ".join(_strip_comment(l) for l in para).strip()
        prefix, groups = paragraph_entries(para)
        if not groups:
            cleaned = re.sub(r"[\s/=\-]+", "", text)
            if cleaned and (text.rstrip().endswith(":") or
                            classify(text)[0] != "unclassified"):
                header = text
            continue
        for g in groups:
            entry_text = " ".join(_strip_comment(l) for l in g["lines"]).strip()
            section = (header + " " + prefix).strip()
            ctx = (section + " " + entry_text).strip()
            for t in g["toks"]:
                out.append({
                    "va": t["va"],
                    "size": t["size"],
                    "pct": t["pct"],
                    "context": ctx,
                    "section": section,
                    "entry": entry_text,
                })
    return out


def last_paragraph_context(block):
    if not block:
        return ""
    paras = split_paragraphs(block)
    for para in reversed(paras):
        text = " ".join(_strip_comment(l) for l in para).strip()
        if re.sub(r"[\s/=\-]+", "", text):
            return text
    return ""


class SourceFile:
    def __init__(self, path, unit, module):
        self.path = path
        self.unit = unit
        self.module = module
        with open(path, encoding="utf-8", errors="replace") as fh:
            self.lines = fh.read().splitlines()
        self.blocks = []          # [(start_idx, end_idx_exclusive, [lines])]
        self.annotations = []     # [{va, symbol, size, line_idx, size_empty}]
        self.va_contexts = collections.defaultdict(list)
        self.va_mentions = collections.defaultdict(list)
        self.annotation_candidates = 0
        self.parse_errors = []    # [(line_idx, text)]
        self._scan()

    def _scan(self):
        lines = self.lines
        i = 0
        while i < len(lines):
            if lines[i].strip().startswith("//"):
                j = i
                while j < len(lines) and lines[j].strip().startswith("//"):
                    j += 1
                block = lines[i:j]
                self.blocks.append((i, j, block))
                for ent in block_contexts(block):
                    self.va_contexts[ent["va"]].append(
                        (ent["section"], ent["entry"]))
                self._index_mentions(block)
                i = j
            else:
                i += 1
        for idx, line in enumerate(lines):
            if FUNCTION_MARK.match(line):
                self.annotation_candidates += 1
            m = FUNCTION_LINE.match(line)
            if not m:
                if FUNCTION_MARK.match(line):
                    self.parse_errors.append((idx + 1, line.strip()))
                continue
            size = None
            size_empty = False
            if m.group("size_eq") is not None:
                size_empty = m.group("size_eq") == ""
                if m.group("size_eq"):
                    size = int(m.group("size_eq"))
            elif m.group("size_br"):
                size = int(m.group("size_br"))
            self.annotations.append({
                "va": int(m.group("va"), 16),
                "module": m.group("module"),
                "symbol": m.group("symbol"),
                "size": size,
                "size_empty": size_empty,
                "line_idx": idx,
            })

    def _index_mentions(self, block):
        """Map VAs mentioned in prose (not just entry position) to context.

        Used only to attach a note to an annotation; documented-entry
        extraction still requires the VA to be in entry position with a
        size/percent.
        """
        header = ""
        for para in split_paragraphs(block):
            clean = [l for l in para
                     if not FUNCTION_MARK.match(l) and not RELOC_LINE.match(l)]
            if not clean:
                continue
            text = " ".join(_strip_comment(l) for l in clean).strip()
            if not VA_TOKEN.search(text):
                cleaned = re.sub(r"[\s/=\-]+", "", text)
                if cleaned and (text.rstrip().endswith(":") or
                                classify(text)[0] != "unclassified"):
                    header = text
                continue
            has_number = bool(re.search(r"\d+\s*B\b|\d{1,3}\.\d%", text))
            informative = has_number or EVIDENCE_BLOCK.search(text)
            if not informative:
                continue
            for m in VA_TOKEN.finditer(text):
                if MENTION_REJECT.search(text[: m.start()][-40:]):
                    continue
                va = int(m.group(1), 16)
                lo = max(0, m.start() - 120)
                hi = min(len(text), m.end() + 220)
                window = (("... " if lo else "") + text[lo:hi] +
                          (" ..." if hi < len(text) else ""))
                self.va_mentions[va].append((header, window.strip()))

    def adjacent_context(self, ann):
        idx = ann["line_idx"]
        above = []
        j = idx - 1
        while j >= 0 and self.lines[j].strip().startswith("//"):
            above.append(self.lines[j])
            j -= 1
        above.reverse()
        above = [l for l in above
                 if not FUNCTION_MARK.match(l) and not RELOC_LINE.match(l)]
        below = []
        k = idx + 1
        while k < len(self.lines) and (
            self.lines[k].strip().startswith("//") or not self.lines[k].strip()
        ):
            if self.lines[k].strip().startswith("//") and \
                    not RELOC_LINE.match(self.lines[k]) and \
                    not FUNCTION_MARK.match(self.lines[k]):
                below.append(self.lines[k])
            k += 1
            if k - idx > 12:
                break
        out = []
        if above:
            ctx = last_paragraph_context(above)
            if ctx:
                out.append(("", ctx))
        if below:
            ctx = last_paragraph_context(below) if len(below) < 3 else \
                " ".join(_strip_comment(l) for l in below).strip()
            if ctx:
                out.append(("", ctx))
        return out


# ---------------------------------------------------------------------------
# Validation helpers
# ---------------------------------------------------------------------------


def parse_functions_tsv(module):
    path = os.path.join(ANALYSIS_DIR, module, "functions.tsv")
    table = {}
    if not os.path.exists(path):
        return table
    with open(path, encoding="utf-8", errors="replace") as fh:
        header = fh.readline().rstrip("\n").split("\t")
        try:
            addr_col = header.index("address")
            size_col = header.index("bytes")
            name_col = header.index("name")
        except ValueError:
            return table
        for line in fh:
            parts = line.rstrip("\n").split("\t")
            if len(parts) <= max(addr_col, size_col, name_col):
                continue
            try:
                va = int(parts[addr_col], 16)
                size = int(parts[size_col])
            except ValueError:
                continue
            table[va] = {"size": size, "name": parts[name_col]}
    return table


def fmt_va(va):
    return "0x%08x" % va


# ---------------------------------------------------------------------------
# Inventory assembly
# ---------------------------------------------------------------------------


def load_unit_config():
    units = {}
    paths = []
    if os.path.exists(UNITS_JSON):
        paths.append(UNITS_JSON)
    if os.path.isdir(UNITS_D_DIR):
        paths.extend(
            os.path.join(UNITS_D_DIR, n)
            for n in sorted(os.listdir(UNITS_D_DIR))
            if n.endswith(".json")
        )
    for path in paths:
        try:
            with open(path, encoding="utf-8") as fh:
                data = json.load(fh)
        except (OSError, ValueError):
            continue
        for u in data.get("units", []):
            name = u.get("name")
            if not name:
                continue
            cfg = dict(u)
            cfg["_manifest"] = os.path.relpath(path, ROOT)
            units[name] = cfg
    return units


def load_report():
    with open(REPORT_PATH, encoding="utf-8") as fh:
        report = json.load(fh)
    units = {u["name"]: u for u in report.get("units", [])}
    return report, units


def build_inventory():
    unit_cfg = load_unit_config()
    report, report_units = load_report()

    functions = {m: parse_functions_tsv(m) for m in MODULES}

    entries = []
    validation = {
        "annotation_candidates": 0,
        "annotations_parsed": 0,
        "annotation_parse_errors": [],
        "annotations_without_report_entry": [],
        "report_functions_without_percent": [],
        "annotations_with_empty_size": [],
        "va_not_in_functions_tsv": [],
        "duplicate_vas": [],
        "duplicate_vas_allowed": [],
        "duplicate_vas_within_unit": [],
        "documented_entries": 0,
        "documented_va_multiple_units": [],
        "documented_va_owned_elsewhere": [],
        "module_mismatches": [],
    }

    src_files = []
    for sub in ("game", "exe"):
        d = os.path.join(SRC_DIR, sub)
        if not os.path.isdir(d):
            continue
        for name in sorted(os.listdir(d)):
            if name.endswith(".cpp"):
                path = os.path.join(d, name)
                unit = "%s/%s" % (sub, name[:-4])
                cfg = unit_cfg.get(unit, {})
                module = cfg.get("module")
                if not module:
                    module = "Game.dll" if sub == "game" else "SpinTires.exe"
                src_files.append(SourceFile(path, unit, module))

    # --- annotated functions -------------------------------------------------
    ann_entries = []
    all_ann_va_units = collections.defaultdict(set)
    all_ann_within = collections.Counter()
    for sf in src_files:
        validation["annotation_candidates"] += sf.annotation_candidates
        for line_no, text in sf.parse_errors:
            validation["annotation_parse_errors"].append({
                "unit": sf.unit,
                "source": "%s:%d" % (os.path.relpath(sf.path, ROOT), line_no),
                "line": text,
            })
        for ann in sf.annotations:
            all_ann_va_units[fmt_va(ann["va"])].add(sf.unit)
            all_ann_within[(sf.unit, fmt_va(ann["va"]))] += 1
        report_unit = report_units.get(sf.unit, {})
        by_name = collections.defaultdict(list)
        for fn in report_unit.get("functions", []):
            by_name[fn["name"]].append(fn)
        for ann in sf.annotations:
            validation["annotations_parsed"] += 1
            if ann["module"] != sf.module:
                validation["module_mismatches"].append({
                    "unit": sf.unit, "va": fmt_va(ann["va"]),
                    "annotation_module": ann["module"],
                    "unit_module": sf.module,
                })
            if ann["size_empty"]:
                validation["annotations_with_empty_size"].append({
                    "unit": sf.unit, "va": fmt_va(ann["va"]),
                    "symbol": ann["symbol"],
                })
            fn = None
            if by_name.get(ann["symbol"]):
                fn = by_name[ann["symbol"]].pop(0)
            pct = fn.get("fuzzy_match_percent") if fn else None
            size = ann["size"]
            if fn and fn.get("size"):
                try:
                    size = int(fn["size"])
                except (TypeError, ValueError):
                    pass
            if size is None:
                info = functions.get(sf.module, {}).get(ann["va"])
                if info:
                    size = info["size"]
            if fn is None:
                validation["annotations_without_report_entry"].append({
                    "unit": sf.unit, "va": fmt_va(ann["va"]),
                    "symbol": ann["symbol"],
                })
            elif pct is None:
                validation["report_functions_without_percent"].append({
                    "unit": sf.unit, "va": fmt_va(ann["va"]),
                    "symbol": ann["symbol"],
                })
            if pct is not None and pct >= 100.0:
                continue
            contexts = sf.adjacent_context(ann)
            contexts.extend(sf.va_contexts.get(ann["va"], [])[:3])
            contexts.extend(sf.va_mentions.get(ann["va"], [])[:3])
            cls, strength, reason, evidence = pick_class(contexts)
            if fn is None and not evidence:
                reason = "annotation is not in report.json (no comparison)"
            elif pct is None and not evidence:
                reason = "report entry has no fuzzy_match_percent (unpaired)"
            ann_entries.append({
                "kind": "annotation",
                "unit": sf.unit,
                "module": sf.module,
                "va": fmt_va(ann["va"]),
                "va_int": ann["va"],
                "size": size,
                "pct": pct,
                "symbol": ann["symbol"],
                "class": cls,
                "class_strength": strength,
                "reason": reason,
                "evidence": trim(evidence, 220),
                "source": "%s:%d" % (
                    os.path.relpath(sf.path, ROOT), ann["line_idx"] + 1
                ),
            })

    # --- documented notes (not annotated) -----------------------------------
    # Every annotation owns its VA, including MATCH ones: a note must not
    # re-list a function that is already represented.
    annotated_by_unit = collections.defaultdict(set)
    annotated_anywhere = collections.defaultdict(set)
    for sf in src_files:
        for ann in sf.annotations:
            annotated_by_unit[sf.unit].add(ann["va"])
            annotated_anywhere[ann["va"]].add(sf.unit)

    doc_entries = {}
    for sf in src_files:
        unit_ann = annotated_by_unit[sf.unit]
        for start, _end, block in sf.blocks:
            text = " ".join(block)
            if not EVIDENCE_BLOCK.search(text):
                continue
            for ent in block_contexts(block):
                if ent["size"] is None and ent["pct"] is None:
                    continue
                va = ent["va"]
                if va in unit_ann:
                    # The annotation is authoritative for this unit.
                    continue
                info = functions.get(sf.module, {}).get(va)
                size = ent["size"]
                if size is None and info:
                    size = info["size"]
                cls, strength, reason = combine_class(
                    ent["section"], ent["entry"])
                key = (sf.path, va)
                rec = {
                    "kind": "documented",
                    "unit": sf.unit,
                    "module": sf.module,
                    "va": fmt_va(va),
                    "va_int": va,
                    "size": size,
                    "pct": ent["pct"],
                    "symbol": info["name"] if info else None,
                    "class": cls,
                    "class_strength": strength,
                    "reason": reason,
                    "evidence": trim(ent["context"], 220),
                    "source": "%s:%d" % (
                        os.path.relpath(sf.path, ROOT), start + 1
                    ),
                }
                owners = sorted(annotated_anywhere.get(va, set()) - {sf.unit})
                if owners:
                    rec["owner_unit"] = owners
                old = doc_entries.get(key)
                if old is None:
                    doc_entries[key] = rec
                elif old["class"] == "unclassified" and cls != "unclassified":
                    doc_entries[key] = rec
                elif old["size"] is None and size is not None:
                    old["size"] = size
    validation["documented_entries"] = len(doc_entries)

    # ICF aliases can document the same VA from two units; keep both but flag.
    doc_by_va = collections.defaultdict(list)
    for rec in doc_entries.values():
        doc_by_va[rec["va"]].append(rec["unit"])
    validation["documented_va_multiple_units"] = []
    for rec in doc_entries.values():
        units = sorted(set(doc_by_va[rec["va"]]))
        if len(units) > 1:
            rec["icf_units"] = units
            validation["documented_va_multiple_units"].append({
                "va": rec["va"], "units": units,
            })
    validation["documented_va_multiple_units"] = sorted(
        {(d["va"], tuple(d["units"])): d
         for d in validation["documented_va_multiple_units"]}.values(),
        key=lambda d: d["va"])
    validation["documented_va_owned_elsewhere"] = sorted(
        [{"va": rec["va"], "documented_in": rec["unit"],
          "owner_units": rec["owner_unit"]}
         for rec in doc_entries.values() if "owner_unit" in rec],
        key=lambda d: d["va"],
    )

    entries = ann_entries + list(doc_entries.values())

    # --- validation ----------------------------------------------------------
    # Duplicate ownership is checked over *all* annotations, including MATCH,
    # because a duplicate VA matters even when both copies currently match.
    for va, units in sorted(all_ann_va_units.items()):
        if len(units) < 2:
            continue
        rec = {"va": va, "units": sorted(units)}
        if va in KNOWN_ICF_DUPLICATES:
            rec["reason"] = KNOWN_ICF_DUPLICATES[va]
            validation["duplicate_vas_allowed"].append(rec)
        else:
            validation["duplicate_vas"].append(rec)
    for (unit, va), n in sorted(all_ann_within.items()):
        if n > 1:
            validation["duplicate_vas_within_unit"].append({
                "unit": unit, "va": va, "count": n,
            })

    for e in entries:
        info = functions[e["module"]].get(e["va_int"])
        if info is None:
            validation["va_not_in_functions_tsv"].append({
                "unit": e["unit"], "va": e["va"], "kind": e["kind"],
                "source": e["source"],
            })

    # --- summaries -----------------------------------------------------------
    modules = {}
    for module in MODULES:
        mod_entries = [e for e in entries if e["module"] == module]
        # One record per VA for byte totals (annotation beats documented note).
        best = {}
        for e in mod_entries:
            old = best.get(e["va"])
            if old is None or (old["kind"] != "annotation" and
                               e["kind"] == "annotation"):
                best[e["va"]] = e
        classes = {c: [] for c in CLASSES}
        for e in mod_entries:
            classes[e["class"]].append(public_entry(e))
        for c in CLASSES:
            classes[c].sort(key=lambda x: (
                -(x["pct"] if x["pct"] is not None else -1.0),
                -(x["size"] or 0),
                x["va"],
            ))
        summary = {}
        for c in CLASSES:
            unique = [e for e in best.values() if e["class"] == c]
            summary[c] = {
                "entries": len(classes[c]),
                "unique_entries": len(unique),
                "bytes": sum((e["size"] or 0) for e in unique),
                "probe": probe_verdict(c, unique),
            }
        modules[module] = {
            "summary": {
                "entries": len(mod_entries),
                "unique_entries": len(best),
                "bytes": sum((e["size"] or 0) for e in best.values()),
                "classes": summary,
            },
            "classes": classes,
        }

    units_summary = {}
    for e in entries:
        rec = units_summary.setdefault(e["unit"], {
            "module": e["module"], "annotated_nonmatch": 0,
            "documented": 0, "bytes": 0,
            "classes": collections.Counter(),
        })
        if e["kind"] == "annotation":
            rec["annotated_nonmatch"] += 1
        else:
            rec["documented"] += 1
        rec["bytes"] += e["size"] or 0
        rec["classes"][e["class"]] += 1
    for rec in units_summary.values():
        rec["classes"] = dict(sorted(rec["classes"].items()))

    cfg_out = {}
    for unit, cfg in sorted(unit_cfg.items()):
        cfg_out[unit] = {
            k: cfg.get(k)
            for k in ("module", "no_sse2", "flags", "base_flags", "complete",
                      "_manifest")
            if k in cfg
        }

    inventory = {
        "schema": 1,
        "generator": "tools/ltcg_inventory.py",
        "inputs": {
            "report": "decomp/build/report.json",
            "report_version": report.get("version"),
            "units_configured": len(unit_cfg),
            "sources_scanned": len(src_files),
        },
        "classes": CLASSES,
        "class_labels": CLASS_LABEL,
        "modules": modules,
        "units": dict(sorted(units_summary.items())),
        "unit_config": cfg_out,
        "validation": validation,
    }
    return inventory


def probe_verdict(cls, entries):
    """Can the selective /GL+/LTCG probe plausibly address this class?"""
    if cls == "ltcg-abi":
        return "addressable"
    if cls == "fp-frame-eh":
        fp_idiom = sum(
            1 for e in entries
            if re.search(r"fcmov|fucomi|fxam", e["evidence"] or "", re.I)
        )
        if fp_idiom and fp_idiom == len(entries):
            return "unwallable (x87 select)"
        if fp_idiom:
            return "partial (x87 select unwallable; flags for the rest)"
        return "partial (flags: /fp, /Oy, /GS, /EHa)"
    if cls == "unclassified":
        return "unknown (no evidence)"
    return "not-ltcg (use matching levers)"


def trim(text, n):
    text = re.sub(r"\s+", " ", text or "").strip()
    return text if len(text) <= n else text[: n - 1] + "\u2026"


def public_entry(e):
    return {
        "unit": e["unit"],
        "va": e["va"],
        "size": e["size"],
        "pct": round(e["pct"], 4) if e["pct"] is not None else None,
        "symbol": e["symbol"],
        "class": e["class"],
        "evidence": e["evidence"],
        "reason": e["reason"],
        "source": e["source"],
        "kind": e["kind"],
        **({"icf_units": e["icf_units"]} if "icf_units" in e else {}),
        **({"owner_unit": e["owner_unit"]} if "owner_unit" in e else {}),
    }


def pick_class(contexts):
    """Pick the strongest class evidence; return (class, strength, reason, ctx).

    ``contexts`` is a list of ``(section, entry)`` pairs.
    """
    best = None
    for section, entry in contexts:
        if not section and not entry:
            continue
        cls, strength, reason = combine_class(section, entry)
        if strength == 0:
            continue
        ctx = (section + " " + entry).strip()
        if best is None or strength > best[1]:
            best = (cls, strength, reason, ctx)
        if strength >= 2:
            break
    return best if best else (
        "unclassified", 0, "no class evidence in note", "")


# ---------------------------------------------------------------------------
# Markdown rendering
# ---------------------------------------------------------------------------


def unique_rows(inv, cls):
    """Class rows with one record per VA (first module wins)."""
    seen = set()
    out = []
    for m in MODULES:
        for e in inv["modules"][m]["classes"][cls]:
            if e["va"] in seen:
                continue
            seen.add(e["va"])
            out.append(e)
    return out


def render_markdown(inv):
    out = []
    w = out.append
    w("# Blocked / near-match wall inventory")
    w("")
    w("Generated by `tools/ltcg_inventory.py` from `decomp/build/report.json`, "
      "the `// FUNCTION:` annotations and blocked notes in "
      "`decomp/src/{game,exe}/*.cpp`, and `decomp/units.d/*.json`.")
    w("")
    w("Classification follows the taxonomy in `docs/walls.md`. "
      "`unclassified` means the note carried no class evidence; it is not a "
      "guess of \"probably register\".")
    w("")

    val = inv["validation"]
    w("## Coverage")
    w("")
    w("| metric | value |")
    w("| --- | ---: |")
    w("| `// FUNCTION:` annotations parsed | %d |" % val["annotations_parsed"])
    w("| annotated functions not at 100%% | %d |" % sum(
        v["annotated_nonmatch"] for v in inv["units"].values()))
    w("| documented (unannotated) sites | %d |" % val["documented_entries"])
    w("| inventory entries | %d |" % sum(
        m["summary"]["entries"] for m in inv["modules"].values()))
    w("| unique VAs (ICF-deduped) | %d |" % sum(
        m["summary"]["unique_entries"] for m in inv["modules"].values()))
    w("| bytes covered (ICF-deduped) | %d |" % sum(
        m["summary"]["bytes"] for m in inv["modules"].values()))
    w("")

    # ---- per module class table
    w("## Entries and bytes per wall class")
    w("")
    header = "| class | " + " | ".join(
        "%s entries" % m for m in MODULES
    ) + " | " + " | ".join("%s bytes" % m for m in MODULES) + " | total entries | total bytes |"
    w(header)
    w("| --- |" + " ---: |" * (len(MODULES) * 2 + 2))
    for c in CLASSES:
        cells = []
        bytes_cells = []
        tot_entries = 0
        tot_bytes = 0
        for m in MODULES:
            s = inv["modules"][m]["summary"]["classes"][c]
            cells.append(s["unique_entries"])
            bytes_cells.append(s["bytes"])
            tot_entries += s["unique_entries"]
            tot_bytes += s["bytes"]
        w("| %s | %s | %s | %d | %d |" % (
            CLASS_LABEL[c], " | ".join(str(x) for x in cells),
            " | ".join(str(x) for x in bytes_cells), tot_entries, tot_bytes))
    # totals row
    cells = [inv["modules"][m]["summary"]["unique_entries"] for m in MODULES]
    bytes_cells = [inv["modules"][m]["summary"]["bytes"] for m in MODULES]
    w("| **total** | %s | %s | %d | %d |" % (
        " | ".join(str(x) for x in cells),
        " | ".join(str(x) for x in bytes_cells),
        sum(cells), sum(bytes_cells)))
    w("")
    w("`entries` in the JSON class lists include documented duplicates; the "
      "table above counts one record per VA (annotation beats documented note, "
      "so /OPT:ICF aliases are not double-counted).")
    w("")

    # ---- per module split
    for m in MODULES:
        s = inv["modules"][m]["summary"]
        w("### %s" % m)
        w("")
        w("| class | unique entries | bytes | probe |")
        w("| --- | ---: | ---: | --- |")
        for c in CLASSES:
            cs = s["classes"][c]
            if cs["unique_entries"] == 0 and cs["bytes"] == 0:
                continue
            w("| %s | %d | %d | %s |" % (
                CLASS_LABEL[c], cs["unique_entries"], cs["bytes"],
                cs["probe"]))
        w("| **total** | %d | %d | |" % (
            s["unique_entries"], s["bytes"]))
        w("")

    # ---- unclassified breakdown
    w("### Unclassified breakdown")
    w("")
    w("No class evidence in any attached note. These are not necessarily a "
      "single wall; they need a note with the first differing instruction "
      "before they can be triaged.")
    w("")
    w("| module | kind | pct range | entries |")
    w("| --- | --- | --- | ---: |")
    for m in MODULES:
        rows = inv["modules"][m]["classes"]["unclassified"]
        buckets = collections.Counter()
        for e in rows:
            pct = e["pct"]
            if pct is None:
                rng = "no percent"
            elif pct >= 99:
                rng = "99-100"
            elif pct >= 90:
                rng = "90-99"
            elif pct >= 50:
                rng = "50-90"
            else:
                rng = "<50"
            buckets[(e["kind"], rng)] += 1
        for (kind, rng), n in sorted(buckets.items()):
            w("| %s | %s | %s | %d |" % (m, kind, rng, n))
    w("")

    # ---- top-20 closest per class
    w("## Top-20 closest to MATCH per class")
    w("")
    w("Ranked by current fuzzy match percent (documented notes without a "
      "percent rank last, by size).")
    for c in CLASSES:
        rows = []
        for m in MODULES:
            rows.extend(inv["modules"][m]["classes"][c])
        if not rows:
            continue
        rows.sort(key=lambda x: (
            -(x["pct"] if x["pct"] is not None else -1.0),
            -(x["size"] or 0), x["va"]))
        w("### %s (%d entries)" % (CLASS_LABEL[c], len(rows)))
        w("")
        w("| # | unit | VA | size | pct | symbol |")
        w("| ---: | --- | --- | ---: | ---: | --- |")
        for i, e in enumerate(rows[:20], 1):
            pct = "-" if e["pct"] is None else "%.2f%%" % e["pct"]
            w("| %d | %s | `%s` | %s | %s | `%s` |" % (
                i, e["unit"], e["va"],
                e["size"] if e["size"] is not None else "-", pct,
                e["symbol"] or "-"))
        w("")

    # ---- probe addressability
    w("## LTCG probe addressability")
    w("")
    w("The selective `/GL` + `/LTCG` probe (`tools/ltcg_probe.py`, "
      "`decomp/build/ltcg_probe/REPORT.md`) is the only sanctioned tool for "
      "class 5. It can confirm or refute a convention hypothesis; it is not "
      "the default build, and it never converts callee-clean to caller-clean.")
    w("")
    w("| class | probe verdict | entries | bytes | rationale |")
    w("| --- | --- | ---: | ---: | --- |")
    rationale = {
        "ltcg-abi": "exactly what the probe exists for: custom register / "
                    "stack-passed `this` / `ret N` conventions",
        "fp-frame-eh": "flag levers first (`/fp:precise`, `no_sse2`, `/Oy` "
                       "pragma, `/GS-`, `/EHa`); `FUCOMI`+`FCMOV`/`FXAM` are "
                       "never emitted from C++ and are unwallable",
        "register-schedule": "not an ABI question: hand-iterate source shape "
                              "(permuter unavailable)",
        "control-flow": "not an ABI question: reshape the source graph",
        "inline-call-set": "not an ABI question: recover/mark the helper",
        "referent": "not an ABI question: fix the declaration or RELOC pin",
        "unclassified": "no note evidence: add the exact differing "
                        "instruction to the unit first",
    }
    for c in CLASSES:
        rows = unique_rows(inv, c)
        if not rows:
            continue
        entries = len(rows)
        byts = sum(e["size"] or 0 for e in rows)
        verdict = probe_verdict(c, rows)
        w("| %s | %s | %d | %d | %s |" % (
            CLASS_LABEL[c], verdict, entries, byts, rationale[c]))
    w("")
    fp_rows = unique_rows(inv, "fp-frame-eh")
    fp_idiom = [e for e in fp_rows if re.search(
        r"fcmov|fucomi|fxam", e["evidence"] or "", re.IGNORECASE)]
    ltcg_rows = unique_rows(inv, "ltcg-abi")
    ltcg_verified = [e for e in ltcg_rows if re.search(
        r"LTCG-verified MATCH|probe", e["evidence"] or "", re.IGNORECASE)]
    if fp_rows:
        w("- FP/frame/EH: **%d of %d** carry `FUCOMI`/`FCMOV`/`FXAM` evidence "
          "(unwallable - MSVC 9.0 SP1 never emits them from C++); the "
          "remaining **%d** are frame/`/fp`/`/Oy`/`/GS`/`/EHa` candidates."
          % (len(fp_idiom), len(fp_rows), len(fp_rows) - len(fp_idiom)))
    if ltcg_rows:
        w("- LTCG-ABI: **%d of %d** are already LTCG-probe-verified MATCH "
          "(single-TU build cannot reproduce the custom convention); the "
          "remaining **%d** are unverified convention hypotheses."
          % (len(ltcg_verified), len(ltcg_rows),
             len(ltcg_rows) - len(ltcg_verified)))
    w("")
    w("Probe-addressable means the probe can plausibly explain the residual "
      "difference; it does not mean the function will match.")
    w("")

    # ---- per-unit table
    w("## Per-unit inventory")
    w("")
    w("| unit | module | non-MATCH annotated | documented | bytes | classes |")
    w("| --- | --- | ---: | ---: | ---: | --- |")
    for unit, u in sorted(inv["units"].items()):
        cls = ", ".join("%s:%d" % (CLASS_LABEL[c], n)
                        for c, n in u["classes"].items())
        w("| %s | %s | %d | %d | %d | %s |" % (
            unit, u["module"], u["annotated_nonmatch"], u["documented"],
            u["bytes"], cls))
    w("")

    # ---- validation
    w("## Validation")
    w("")
    issues = []
    if val["duplicate_vas"]:
        issues.append("**Unexpected duplicate VAs across units:** " + ", ".join(
            "`%s` (%s)" % (d["va"], ", ".join(d["units"]))
            for d in val["duplicate_vas"]))
    if val["duplicate_vas_within_unit"]:
        issues.append("**Duplicate VAs within one unit:** " + ", ".join(
            "`%s` in %s x%d" % (d["va"], d["unit"], d["count"])
            for d in val["duplicate_vas_within_unit"]))
    if val["va_not_in_functions_tsv"]:
        counts = collections.Counter(
            d["va"] for d in val["va_not_in_functions_tsv"])
        issues.append("**VAs not in functions.tsv:** %d records, %d unique "
                      "(%s)" % (
                          len(val["va_not_in_functions_tsv"]), len(counts),
                          ", ".join(
                              "`%s` x%d" % (va, n)
                              for va, n in sorted(counts.items())[:20])))
    if val["annotations_without_report_entry"]:
        issues.append("**Annotations with no report entry:** %d (%s)" % (
            len(val["annotations_without_report_entry"]),
            ", ".join("`%s` in %s" % (d["va"], d["unit"])
                      for d in val["annotations_without_report_entry"])))
    if val["report_functions_without_percent"]:
        issues.append("**Report functions without a percent (unpaired):** %d"
                      % len(val["report_functions_without_percent"]))
    if val["annotations_with_empty_size"]:
        issues.append("**Annotations with an empty `size=`:** %d"
                      % len(val["annotations_with_empty_size"]))
    if val["module_mismatches"]:
        issues.append("**Module mismatches between annotation and unit "
                      "manifest:** %d" % len(val["module_mismatches"]))
    if val["annotation_parse_errors"]:
        issues.append("**Unparsed annotation lines:** %d"
                      % len(val["annotation_parse_errors"]))
    if not issues:
        w("No issues.")
    else:
        for issue in issues:
            w("- " + issue)
    w("")
    allowed = ", ".join(
        "`%s` (%s)" % (d["va"], d["reason"])
        for d in val["duplicate_vas_allowed"])
    w("Known allowed duplicate (documented /OPT:ICF fold): " +
      (allowed or "none"))
    if val["documented_va_multiple_units"]:
        w("")
        w("Documented VA referenced by more than one unit (ICF aliases, "
          "informational): " + ", ".join(
              "`%s` (%s)" % (d["va"], ", ".join(d["units"]))
              for d in val["documented_va_multiple_units"]))
    if val["documented_va_owned_elsewhere"]:
        w("")
        w("Documented VA already owned by an annotation in another unit "
          "(stale duplicate note, informational): " + ", ".join(
              "`%s` (%s -> %s)" % (
                  d["va"], d["documented_in"], ", ".join(d["owner_units"]))
              for d in val["documented_va_owned_elsewhere"]))
    w("")
    if val["annotations_without_report_entry"]:
        w("Annotations with no report entry (not compared in the current "
          "report):")
        w("")
        for d in val["annotations_without_report_entry"]:
            w("- `%s` `%s` (%s)" % (d["va"], d["symbol"], d["unit"]))
        w("")
    if val["va_not_in_functions_tsv"]:
        w("VAs not in functions.tsv (documented references that are not "
          "function starts, or stale notes):")
        w("")
        for d in val["va_not_in_functions_tsv"][:60]:
            w("- `%s` (%s, %s, %s)" % (d["va"], d["unit"], d["kind"],
                                      d["source"]))
        if len(val["va_not_in_functions_tsv"]) > 60:
            w("- ... %d more" % (len(val["va_not_in_functions_tsv"]) - 60))
        w("")

    w("## Method")
    w("")
    w("- MATCH is decided by `report.json` (`fuzzy_match_percent >= 100`); "
      "a note never overrides the score.")
    w("- Annotation records carry the report size/percent; documented-only "
      "sites carry the size/percent written in the note (size filled from "
      "functions.tsv when the note omits it).")
    w("- Evidence precedence: explicit note label > exact differing "
      "instruction signature > section-header class > entry keyword.")
    w("- Bytes are summed over unique VAs, so /OPT:ICF aliases count once.")
    return "\n".join(out) + "\n"


# ---------------------------------------------------------------------------
# Entry point
# ---------------------------------------------------------------------------


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--json-out", default=OUT_JSON,
                    help="JSON output path (default: %(default)s)")
    ap.add_argument("--md-out", default=OUT_MD,
                    help="Markdown output path (default: %(default)s)")
    ap.add_argument("--quiet", action="store_true")
    args = ap.parse_args(argv)

    if not os.path.exists(REPORT_PATH):
        print("error: %s is missing; run the decomp build first" % REPORT_PATH,
              file=sys.stderr)
        return 1

    inv = build_inventory()
    md = render_markdown(inv)
    for path in (args.json_out, args.md_out):
        parent = os.path.dirname(path)
        if parent:
            os.makedirs(parent, exist_ok=True)
    with open(args.json_out, "w", encoding="utf-8") as fh:
        json.dump(inv, fh, indent=2, sort_keys=False)
        fh.write("\n")
    with open(args.md_out, "w", encoding="utf-8") as fh:
        fh.write(md)

    if not args.quiet:
        print("wrote %s" % os.path.relpath(args.json_out, ROOT))
        print("wrote %s" % os.path.relpath(args.md_out, ROOT))
        for module in MODULES:
            s = inv["modules"][module]["summary"]
            print("%s: %d unique entries, %d bytes" % (
                module, s["unique_entries"], s["bytes"]))
            for c in CLASSES:
                cs = s["classes"][c]
                if cs["unique_entries"]:
                    print("  %-18s %4d entries %7d bytes  probe=%s" % (
                        CLASS_LABEL[c], cs["unique_entries"], cs["bytes"],
                        cs["probe"]))
        v = inv["validation"]
        print("validation: %d unexpected duplicate VAs, %d VAs not in "
              "functions.tsv, %d annotations without report entry" % (
                  len(v["duplicate_vas"]), len(v["va_not_in_functions_tsv"]),
                  len(v["annotations_without_report_entry"])))
    return 0


if __name__ == "__main__":
    sys.exit(main())
