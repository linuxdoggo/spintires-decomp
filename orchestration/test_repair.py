import unittest
from unittest.mock import patch

import diagnose
import escalate
import permute
import repair


TRIAL = """struct Buffer {
    int length;
};
// FUNCTION: SpinTires.exe 0x005aa890 FUN_005aa890 size=47
int Buffer::take(int* size) const
{
    return length;
}
"""


class RepairTests(unittest.TestCase):
    def test_missing_declaration_and_symbol(self):
        declared = repair.declarations(TRIAL)
        self.assertIn("int take(int* size) const;", declared)
        self.assertEqual(repair.declarations(declared), declared)
        symbol = "?take@Buffer@@QBEHPAH@Z"
        fixed, changes = repair.resolve(declared, ["?take@Other@@QAEHXZ", symbol])
        self.assertEqual(changes, {"FUN_005aa890": symbol})
        self.assertIn(symbol + " size=47", fixed)
        self.assertEqual(fixed.split("const\n{")[-1], TRIAL.split("const\n{")[-1])

    def test_ambiguous_or_missing(self):
        for choices in ([], ["?take@Buffer@@QAEHXZ", "?take@Buffer@@QBEHPAH@Z"]):
            with self.assertRaises(ValueError):
                repair.resolve(TRIAL, choices)
        with self.assertRaises(ValueError):
            repair.declarations(TRIAL.replace("struct Buffer", "struct Something"))
        with self.assertRaises(ValueError):
            repair.declarations(TRIAL + TRIAL[TRIAL.index("// FUNCTION"):])

    def test_free_function(self):
        src = TRIAL.replace("Buffer::", "").replace(" const", "")
        self.assertEqual(repair.declarations(src), src)
        self.assertIn("_take size=47", repair.resolve(src, ["_take"])[0])

    def test_permutation_limits(self):
        expr = "u32 sum(u32 a, u32 b) { return a + b; }"
        self.assertEqual(list(permute.alternatives(expr)), ["{ return b + a; }"])
        self.assertEqual(list(permute.alternatives(expr.replace("+", "-"))), [])
        src = "float Sample::get() const\n{\n    return scale * raw;\n}"
        self.assertIn("float resultValue = scale * raw;", next(permute.alternatives(src)))
        self.assertEqual(list(permute.alternatives(src.replace("float", "float*"))), [])

    def test_member_reads(self):
        src = "int A::sum() {\n    int n = this->count;\n    Node* p = this->head;\n    return n;\n}"
        result, = permute.alternatives(src)
        self.assertLess(result.index("p ="), result.index("n ="))
        for bad in ("this->count++", "p->count", "getCount()"):
            self.assertFalse(list(permute.alternatives(src.replace("this->count", bad))))

    def test_hints(self):
        for target, base, expected in [
            (["mov eax, [eax-0xc]"], ["mov eax, [eax]"], "memory displacement"),
            (["call A"], ["call B"], "call target"),
            (["ret 4"], ["ret"], "return ABI"),
            (["jne 1"], ["je 1"], "control flow"),
            (["fstp [esp]"], ["mov eax, 1"], "floating point"),
            (["mov eax, 1"], ["mov ecx, 1"], "register or schedule"),
            (["mov eax, 1"], ["mov eax, 2"], "review"),
            ([], ["ret"], "missing symbol"),
        ]:
            self.assertEqual(diagnose.classify(target, base), expected)

    def test_triage_offline(self):
        with patch("escalate.build_unit"), patch("diagnose.report") as report, \
                patch("escalate.run") as run:
            escalate.pipeline(None, "exe/trial", None, None, triage_only=True)
            report.assert_called_once()
            run.assert_not_called()

    def test_coff_checks_keep_relocations_visible(self):
        from pathlib import Path
        import tempfile
        from decomp_extract import build_coff_obj

        with tempfile.TemporaryDirectory() as d, patch("decomp_extract.PEImage") as image:
            root = Path(d)
            obj = root / "decomp/build/base/exe/test.obj"
            obj.parent.mkdir(parents=True)
            data = bytes(4)
            obj.write_bytes(build_coff_obj([("short", data), ("veryLongSymbol", data)],
                                           [[], [(0, 6, "external")]]))
            image.return_value.read_va.side_effect = [data, bytes([1, 0, 0, 0])]
            annotations = {s: dict(address="0x10", size=4) for s in ("short", "veryLongSymbol")}
            result = diagnose.raw_checks(root, dict(module="test", name="exe/test"), annotations)
            self.assertEqual(result["short"], dict(raw_exact=True, relocations=0))
            self.assertEqual(result["veryLongSymbol"], dict(raw_exact=False, relocations=1))

    def test_constructor(self):
        src = TRIAL.replace("int Buffer::take(int* size) const", "// note\nBuffer::Buffer()")
        text = repair.declarations(src)
        self.assertIn("    Buffer();", text)
        self.assertIn("??0Buffer@@QAE@XZ size=", repair.resolve(text, ["??0Buffer@@QAE@XZ"])[0])

    def test_paired_updates_do_not_cross_branches(self):
        src = """void Node::apply()
{
    u32 a = static_cast<unsigned int>(p->x);
    u32 b = static_cast<unsigned int>(p->y);

    a -= delta->x;
    b -= delta->y;
}"""
        loads, steps = permute.alternatives(src)
        self.assertLess(loads.index("b ="), loads.index("a ="))
        self.assertLess(steps.index("b -="), steps.index("a -="))
        guarded = src.replace("    a -=", "    if (ok)\n    a -=")
        self.assertEqual(len(list(permute.alternatives(guarded))), 1)

    def test_trailing_declarations(self):
        struct, body = TRIAL.split("// FUNCTION:")
        reversed_source = "// FUNCTION:" + body + struct + "DECOMP_OFFSET_ASSERT(Buffer, length, 0);\n"
        fixed = repair.preamble(reversed_source)
        self.assertTrue(fixed.startswith('#include "decomp_macros.h"'))
        self.assertLess(fixed.index("struct Buffer"), fixed.index("// FUNCTION:"))
        self.assertEqual(fixed, repair.preamble(fixed))
        with self.assertRaises(ValueError):
            repair.preamble(reversed_source + "void extra() {}\n")

    def test_nested_struct_declarations_and_preamble(self):
        nested = """#include "decomp_macros.h"
struct IndexMap {
    struct Entry {
        int key;
        int value;
    };
    Entry* entries;
    unsigned int mask;
    unsigned int find_index(unsigned int key) const;
};
// FUNCTION: SpinTires.exe 0x008bde60 FUN_008bde60 size=55
unsigned int IndexMap::find_index(unsigned int key) const
{
    return mask;
}
"""
        self.assertEqual(repair.declarations(nested), nested)
        missing_decl = nested.replace("    unsigned int find_index(unsigned int key) const;\n", "")
        fixed = repair.declarations(missing_decl)
        self.assertIn("unsigned int find_index(unsigned int key) const;", fixed)
        self.assertLess(fixed.index("find_index(unsigned int key) const;"), fixed.index("// FUNCTION:"))

    def test_member_store_swap_and_cmp_operand_swap(self):
        src = (
            "void FreeList::reset()\n{\n"
            "    this->head = 0;\n"
            "    this->cursor = 0;\n"
            "    this->end = 0;\n"
            "}\n"
        )
        variants = list(permute.alternatives(src))
        self.assertTrue(any(v.index("this->end = 0;") < v.index("this->cursor = 0;") for v in variants))
        cmp_src = (
            "bool Finder::match(const char* p, char c)\n{\n"
            "    if (c == p[0]) {\n"
            "        return true;\n"
            "    }\n"
            "    return false;\n"
            "}\n"
        )
        self.assertIn("if (p[0] == c)", list(permute.alternatives(cmp_src))[0])
