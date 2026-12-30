import unittest

import quality



VALID_CANDIDATE = """#include "decomp_macros.h"

struct Counter {
    unsigned char unknown_00[0x04];
    int value;
    int increment(int delta);
};

DECOMP_OFFSET_ASSERT(Counter, value, 0x04);

// FUNCTION: SpinTires.exe 0x005c0800 ?increment@Counter@@QAEHH@Z size=12
int Counter::increment(int delta)
{
    value += delta;
    return value;
}
"""


class QualityTests(unittest.TestCase):
    def test_valid_candidate_passes(self):
        self.assertEqual(quality.check(VALID_CANDIDATE), [])

    def test_legitimate_comments_and_strings_are_not_flagged(self):
        src = (
            '#include "decomp_macros.h" // required header\n'
            "// No __asm, _asm, volatile, #pragma, #define, or fake stubs here.\n"
            "/* Checked against disassembly:\n"
            "   - does not need _ReadWriteBarrier() or __declspec(naked)\n"
            "   - does not include <windows.h> or use __assume(0)\n"
            "   - TODO: confirm original class name once RTTI is checked\n"
            "   - not a stub; DECOMP_OFFSET_ASSERT covers every observed field\n"
            "*/\n"
            "struct Note {\n"
            "    unsigned char reserved_00[4];\n"
            "    int code;\n"
            "    const char* label() const;\n"
            "};\n"
            "DECOMP_OFFSET_ASSERT(Note, code, 0x4);\n"
            "const char* Note::label() const\n"
            "{\n"
            '    return "http://example /* not a comment */ __asm volatile";\n'
            "}\n"
        )
        self.assertEqual(quality.check(src), [])

    def test_discouraged_asm_and_code_emission(self):
        cases = [
            ("inline assembly", "int f() { __asm { xor eax, eax } return 0; }"),
            ("inline assembly", "int f() { _asm xor eax, eax\n return 0; }"),
            ("inline assembly", 'int f() { asm("nop"); return 0; }'),
            ("inline assembly", "int f() { _\\\n_asm { nop } return 0; }"),
            ("__emit", "void f() { __emit(0x90); }"),
            ("__declspec(naked)", "__declspec(naked) void f() { return; }"),
            ("__declspec(allocate)", '__declspec(allocate(".text")) int x = 1;\nint f() { return x; }'),
            ("__declspec(code_seg)", '__declspec(code_seg(".text")) int f() { return 1; }'),
            ("__attribute__", "__attribute__((naked)) int f() { return 1; }"),
            ("initialized byte array", "static const unsigned char code[] = { 0x55, 0x8b, 0xec, 0xc3 };\nint f() { return code[0]; }"),
            ("initialized byte array", "static const u8 stub[1] = { 0xc3 };\nint f() { return stub[0]; }"),
            ("hex-escaped byte string", 'static const char code[] = "\\x55\\x8b\\xec\\xc3";\nint f() { return code[0]; }'),
            ("function pointer", 'void f() { ((void(*)())"\\xc3")(); }'),
        ]
        for expected, body in cases:
            with self.subTest(expected=expected, body=body):
                issues = quality.check('#include "decomp_macros.h"\n' + body + "\n")
                self.assertTrue(any(expected in item for item in issues), issues)

    def test_zero_initialized_local_byte_buffer_is_allowed(self):
        src = (
            '#include "decomp_macros.h"\n'
            "int sumZero() {\n"
            "    unsigned char buf[16] = { 0 };\n"
            "    return buf[0];\n"
            "}\n"
        )
        self.assertEqual(quality.check(src), [])

    def test_includes_macros_and_directives(self):
        cases = [
            ("#include", '#include <intrin.h>\nint f() { return 1; }'),
            ("#include", '#include "windows.h"\nint f() { return 1; }'),
            ("#define", '#include "decomp_macros.h"\n#define FOO 1\nint f() { return FOO; }'),
            ("#undef", '#include "decomp_macros.h"\n#undef DECOMP_OFFSET_ASSERT\nint f() { return 1; }'),
            ("#pragma", '#include "decomp_macros.h"\n#pragma optimize("", off)\nint f() { return 1; }'),
            ("__pragma", '#include "decomp_macros.h"\n__pragma(optimize("", off))\nint f() { return 1; }'),
            ("#if", '#include "decomp_macros.h"\n#if 0\nint x;\n#endif\nint f() { return 1; }'),
            ("#ifdef", '#include "decomp_macros.h"\n#ifdef _MSC_VER\nint f() { return 1; }\n#endif'),
            ("#pragma", '#include "decomp_macros.h"\n#\\\npragma pack(1)\nint f() { return 1; }'),
            ("markdown code fence", '```cpp\n#include "decomp_macros.h"\nint f() { return 1; }\n```'),
        ]
        for expected, src in cases:
            with self.subTest(expected=expected):
                issues = quality.check(src + "\n")
                self.assertTrue(any(expected in item for item in issues), issues)

    def test_hacks_barriers_and_nonstandard_abis(self):
        cases = [
            ("volatile", "int f(int* p) { return *(volatile int*)p; }"),
            ("barrier", "int f() { _ReadWriteBarrier(); return 1; }"),
            ("barrier", "int f() { _mm_mfence(); return 1; }"),
            ("low-level intrinsic", "int f(int x) { __assume(x != 0); return x; }"),
            ("low-level intrinsic", "unsigned int f() { return __readfsdword(0); }"),
            ("non-standard calling convention", "int __vectorcall f(int x) { return x; }"),
            ("hardcoded address cast", "int f() { return *reinterpret_cast<int*>(0x00c12345); }"),
            ("hardcoded address cast", "int f() { return *(int*)0x10050000; }"),
            ("hardcoded address cast", "void f() { ((void(__cdecl*)())0x00401000)(); }"),
            ("raw byte-offset access on 'this'",
             "struct A { int get(); };\nint A::get() { return *reinterpret_cast<int*>(reinterpret_cast<unsigned char*>(this) + 0x10); }"),
            ("raw byte-offset access on 'this'",
             "struct A { int get(); };\nint A::get() { return *(int*)((char*)this + 0x10); }"),
            ("static_assert", "int f() { static_assert(sizeof(int) == 4, \"4\"); return 1; }"),
        ]
        for expected, body in cases:
            with self.subTest(expected=expected):
                issues = quality.check('#include "decomp_macros.h"\n' + body + "\n")
                self.assertTrue(any(expected in item for item in issues), issues)

    def test_legitimate_pointer_casts_and_extern_c_pass(self):
        src = (
            '#include "decomp_macros.h"\n'
            "struct Header {\n"
            "    unsigned char reserved_0[4];\n"
            "    unsigned int sizeInfo;\n"
            "};\n"
            "DECOMP_OFFSET_ASSERT(Header, sizeInfo, 0x4);\n"
            'extern "C" unsigned int __cdecl readHeader(void* block)\n'
            "{\n"
            "    if (block == reinterpret_cast<void*>(0))\n"
            "        return 0;\n"
            "    Header* h = reinterpret_cast<Header*>(reinterpret_cast<unsigned char*>(block) - 0xc);\n"
            "    return h->sizeInfo;\n"
            "}\n"
        )
        self.assertEqual(quality.check(src), [])

    def test_stubs_and_empty_inputs(self):
        self.assertTrue(quality.check(""))
        self.assertTrue(quality.check("// comment only\n"))
        self.assertTrue(any("No function definitions" in i for i in quality.check("struct A { int x; };\nDECOMP_OFFSET_ASSERT(A, x, 0);\n")))

        cases = [
            ("empty function body", "void f() {}"),
            ("empty function body", "void f(int x) { (void)x; ; }"),
            ("trap-only function body", "void f() { __debugbreak(); }"),
            ("placeholder/stub identifier", "int f() { return TODO; }"),
            ("abort/termination call", "int f() { abort(); return 0; }"),
            ("unconditional assert failure", "int f() { assert(0); return 0; }"),
        ]
        for expected, body in cases:
            with self.subTest(expected=expected):
                issues = quality.check('#include "decomp_macros.h"\n' + body + "\n")
                self.assertTrue(any(expected in item for item in issues), issues)

    def test_constructor_initializer_list_and_constant_return_are_not_stubs(self):
        src = (
            '#include "decomp_macros.h"\n'
            "struct Box {\n"
            "    int value;\n"
            "    Box();\n"
            "    int zero() const;\n"
            "};\n"
            "DECOMP_OFFSET_ASSERT(Box, value, 0x0);\n"
            "Box::Box() : value(0) {}\n"
            "int Box::zero() const { return 0; }\n"
        )
        self.assertEqual(quality.check(src), [])

    def test_field_assertions(self):
        missing = VALID_CANDIDATE.replace("DECOMP_OFFSET_ASSERT(Counter, value, 0x04);", "")
        self.assertTrue(
            any("missing DECOMP_OFFSET_ASSERT for Counter::value" in i for i in quality.check(missing))
        )

        commented = VALID_CANDIDATE.replace("DECOMP_OFFSET_ASSERT", "// DECOMP_OFFSET_ASSERT")
        self.assertTrue(
            any("missing DECOMP_OFFSET_ASSERT for Counter::value" in i for i in quality.check(commented))
        )

        tautology = VALID_CANDIDATE.replace("0x04", "offsetof(Counter, value)")
        self.assertTrue(
            any("literal constant" in i for i in quality.check(tautology))
        )

        size_tautology = VALID_CANDIDATE + "DECOMP_SIZE_ASSERT(Counter, sizeof(Counter));\n"
        self.assertTrue(
            any("literal constant" in i for i in quality.check(size_tautology))
        )

        pad_only_no_size = (
            '#include "decomp_macros.h"\n'
            "struct Opaque { unsigned char reserved_0[0x10]; };\n"
            "int f(Opaque* o) { return o != 0; }\n"
        )
        self.assertTrue(
            any("no DECOMP_SIZE_ASSERT" in i for i in quality.check(pad_only_no_size))
        )
        pad_only_with_size = pad_only_no_size + "DECOMP_SIZE_ASSERT(Opaque, 0x10);\n"
        self.assertEqual(quality.check(pad_only_with_size), [])

    def test_struct_edge_cases(self):
        src = (
            '#include "decomp_macros.h"\n'
            "struct ForwardOnly;\n"
            "struct MethodOnly {\n"
            "    int compute(int x);\n"
            "};\n"
            "struct Rich {\n"
            "    typedef int Word;\n"
            "    static int shared;\n"
            "    unsigned int toggle_pad_00[2];\n"
            "    unsigned char m_padD0[4];\n"
            "    unsigned char unknown0c[4];\n"
            "    int a, *b;\n"
            "    unsigned int flag : 1;\n"
            "    void (__thiscall *callback)(void*);\n"
            "    struct ForwardOnly* next;\n"
            "};\n"
            "DECOMP_OFFSET_ASSERT(Rich, a, 0x08);\n"
            "DECOMP_OFFSET_ASSERT(Rich, b, 0x0c);\n"
            "DECOMP_OFFSET_ASSERT(Rich, callback, 0x14);\n"
            "DECOMP_OFFSET_ASSERT(Rich, next, 0x18);\n"
            "struct Rich* pick(struct Rich* p) { return p; }\n"
            "int MethodOnly::compute(int x) { return x + 1; }\n"
        )
        self.assertEqual(quality.check(src), [])

    def test_untyped_hex_padding(self):
        src = VALID_CANDIDATE.replace("unknown_00", "unknown0c")
        self.assertEqual(quality.check(src), [])


if __name__ == "__main__":
    unittest.main()
