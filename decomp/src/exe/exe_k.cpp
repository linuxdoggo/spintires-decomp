#include "exe/exe_k.h"

// ---------------------------------------------------------------------------
// exe/exe_k unit — SpinTires.exe 0x00540000..0x0055ffff standard-ABI leaves.
// Skipped (LTCG custom-register ABIs — read-before-write ECX/EDX/EAX inputs,
// caller-clean `ret` despite stack args, `leal (%esp), %esp` artifacts —
// not expressible as a standard C++ ABI in single-TU .obj mode; see the
// block comment at the bottom of this file for the full evidence list):
//   0x00545910, 0x00545960, 0x005459b0, 0x00545ea0, 0x00545fb0, 0x00547170,
//   0x00547240, 0x005476f0, 0x00547750, 0x00547c10, 0x00547c70, 0x00548050,
//   0x00548090, 0x0054a480, 0x0054a580, 0x0054b010, 0x0054b100, 0x0054b1a0,
//   0x0054b2b0, 0x0054b410, 0x0054b450, 0x0054b710, 0x0054b760, 0x0054b850,
//   0x0054b880, 0x00548480, 0x0054c2d0, 0x00551fd0, 0x00551ff0, 0x00552040,
//   0x005520f0, 0x00552400, 0x00552410, 0x00552470, 0x00557440, 0x005578d0,
//   0x00557970, 0x00557ae0, 0x00557b20, 0x00557e90, 0x00557ee0, 0x00558370,
//   0x005583b0, 0x00558590, 0x005585e0, 0x0055de40, 0x0055e340, 0x0055e8d0,
//   0x0055ebf0, 0x0055ee80, 0x0055f030, 0x0055f760.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Referenced globals (exe address pinned by the // RELOC: annotations below;
// SpinTires.exe has no .reloc section so data references need explicit
// DIR32 relocation lines). 0x00CCEE84/88/8C is a (begin, end, capacity-end)
// triple of 12-byte elements and 0x00CCEE9C/A0/A4 a (begin, end,
// capacity-end) triple of 4-byte elements, both in .data.
// ---------------------------------------------------------------------------

extern "C" s32 g_ExeCcee84;   // SpinTires.exe 0x00CCEE84 (vector A begin)
extern "C" s32 g_ExeCcee88;   // SpinTires.exe 0x00CCEE88 (vector A end)
extern "C" s32 g_ExeCcee8c;   // SpinTires.exe 0x00CCEE8C (vector A capacity end)
extern "C" s32 g_ExeCcee9c;   // SpinTires.exe 0x00CCEE9C (vector B begin)
extern "C" s32 g_ExeCceea0;   // SpinTires.exe 0x00CCEEA0 (vector B end)
extern "C" s32 g_ExeCceea4;   // SpinTires.exe 0x00CCEEA4 (vector B capacity end)
extern "C" double g_ExeC56db0; // SpinTires.exe 0x00C56DB0 (0.125)
extern "C" double g_ExeC56d80; // SpinTires.exe 0x00C56D80 (255.0)

// ===========================================================================
// Byte-range size getters: (m_last - m_first) >> k.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x005486f0 ?Size@Arr8@exe_k@@QBEHXZ size=10
int exe_k::Arr8::Size() const {
    return (m_last - m_first) >> 3;
}

// FUNCTION: SpinTires.exe 0x0054d6f0 ?Size@Arr4a@exe_k@@QBEHXZ size=10
int exe_k::Arr4a::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x0054d820 ?Size@Arr4b@exe_k@@QBEHXZ size=10
int exe_k::Arr4b::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x00550650 ?Size@Arr4c@exe_k@@QBEHXZ size=10
int exe_k::Arr4c::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x00553050 ?Size@Arr4d@exe_k@@QBEHXZ size=10
int exe_k::Arr4d::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x005593a0 ?Size@Arr4e@exe_k@@QBEHXZ size=10
int exe_k::Arr4e::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x0055a050 ?Size@Arr4f@exe_k@@QBEHXZ size=10
int exe_k::Arr4f::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x0055f860 ?Size@Arr4g@exe_k@@QBEHXZ size=10
int exe_k::Arr4g::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x0055fa20 ?Size@Arr4h@exe_k@@QBEHXZ size=10
int exe_k::Arr4h::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x0055aba0 ?Size@Arr16a@exe_k@@QBEHXZ size=10
int exe_k::Arr16a::Size() const {
    return (m_last - m_first) >> 4;
}

// FUNCTION: SpinTires.exe 0x0055f520 ?Size@Arr16b@exe_k@@QBEHXZ size=10
int exe_k::Arr16b::Size() const {
    return (m_last - m_first) >> 4;
}

// FUNCTION: SpinTires.exe 0x0055add0 ?Size@Arr64@exe_k@@QBEHXZ size=10
int exe_k::Arr64::Size() const {
    return (m_last - m_first) >> 6;
}

// ===========================================================================
// Byte-range emptiness probe: ((m_last - m_first) & ~3) == 0.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x0054d830 ?IsEmpty@Empty4@exe_k@@QBEHXZ size=15
int exe_k::Empty4::IsEmpty() const {
    return ((m_last - m_first) & 0xfffffffc) == 0;
}

// ===========================================================================
// Zero probe: m_val == 0.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00543240 ?isZero@RefZ@exe_k@@QAE_NXZ size=9
bool exe_k::RefZ::isZero() {
    return m_val == 0;
}

// ===========================================================================
// Guarded refcount release.
// ===========================================================================

// Residue: target `add eax, 0xffffffff` vs base `sub eax, 0x1` (register/schedule).
// FUNCTION: SpinTires.exe 0x00540f50 ?release@RefDec@exe_k@@QAEXXZ size=23
// LTCG isel residue (same as exe_c RefA::release / RefB::release): target
// uses `add eax, 0xffffffff` for the decrement where every single-TU cl
// spelling emits `sub eax, 1` or `dec eax`. The exe .text contains 136
// `add reg,-1` sites vs zero in Game.dll, so this is a whole-program-backend
// isel trait, not a source spelling. Same length, same flags, same
// semantics; everything else matches byte-for-byte.
void exe_k::RefDec::release() {
    u32 n = m_refs;
    if (n == 0) {
        return;
    }
    n = n - 1;
    m_refs = n;
    if (n == 0) {
        m_ptr = 0;
    }
}

// ===========================================================================
// Guarded container-element counters: 0 when begin is null, otherwise
// (end - begin) / N.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00555c90 ?count@Elems12@exe_k@@QAEHXZ size=30
int exe_k::Elems12::count() {
    s32 b = m_begin;
    if (b == 0) {
        return 0;
    }
    return (m_end - b) / 12;
}

// FUNCTION: SpinTires.exe 0x00543f30 ?count@Elems24a@exe_k@@QAEHXZ size=31
int exe_k::Elems24a::count() {
    s32 b = m_begin;
    if (b == 0) {
        return 0;
    }
    return (m_end - b) / 24;
}

// FUNCTION: SpinTires.exe 0x0054c490 ?count@Elems24b@exe_k@@QAEHXZ size=31
int exe_k::Elems24b::count() {
    s32 b = m_begin;
    if (b == 0) {
        return 0;
    }
    return (m_end - b) / 24;
}

// FUNCTION: SpinTires.exe 0x005559e0 ?count@Elems24c@exe_k@@QAEHXZ size=31
int exe_k::Elems24c::count() {
    s32 b = m_begin;
    if (b == 0) {
        return 0;
    }
    return (m_end - b) / 24;
}

// FUNCTION: SpinTires.exe 0x0055cf50 ?count@Elems28@exe_k@@QAEHXZ size=33
int exe_k::Elems28::count() {
    s32 b = m_begin;
    if (b == 0) {
        return 0;
    }
    return (m_end - b) / 28;
}

// FUNCTION: SpinTires.exe 0x0055d220 ?count@Elems48@exe_k@@QAEHXZ size=31
int exe_k::Elems48::count() {
    s32 b = m_begin;
    if (b == 0) {
        return 0;
    }
    return (m_end - b) / 48;
}

// FUNCTION: SpinTires.exe 0x00556e50 ?count@Elems60@exe_k@@QAEHXZ size=33
int exe_k::Elems60::count() {
    s32 b = m_begin;
    if (b == 0) {
        return 0;
    }
    return (m_end - b) / 60;
}

// FUNCTION: SpinTires.exe 0x00540830 ?count@Elems108@exe_k@@QAEHXZ size=31
int exe_k::Elems108::count() {
    s32 b = m_begin;
    if (b == 0) {
        return 0;
    }
    return (m_end - b) / 108;
}

// ===========================================================================
// Chained float getter.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x0055f300 ?get@FGet@exe_k@@QBEMXZ size=17
float exe_k::FGet::get() const {
    if (m_a != 0) {
        return m_a->m_val;
    }
    return m_b->m_val;
}

// ===========================================================================
// Intrusive-list splice helpers. The node `t` is detached from a secondary
// ring and re-linked immediately before `this` in the primary ring that
// hangs off owner->m_root; the sentinel flag (m_isnil) suppresses the
// back-link update on the head node.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x0054edc0 ?SpliceAlt@Node2d@exe_k@@QAEXPAUOwner2d@2@@Z size=76
void exe_k::Node2d::SpliceAlt(Owner2d* owner) {
    Node2d* t = m_next;
    m_next = t->m_alt;
    if (t->m_alt->m_isnil == 0) {
        t->m_alt->m_prev = this;
    }
    t->m_prev = m_prev;
    Node2d* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_alt = this;
        m_prev = t;
        return;
    }
    Node2d* p = m_prev;
    if (this == p->m_alt) {
        p->m_alt = t;
        t->m_alt = this;
        m_prev = t;
        return;
    }
    p->m_next = t;
    t->m_alt = this;
    m_prev = t;
}

// FUNCTION: SpinTires.exe 0x0054ee30 ?SpliceNext@Node2d@exe_k@@QAEXPAUOwner2d@2@@Z size=80
void exe_k::Node2d::SpliceNext(Owner2d* owner) {
    Node2d* t = m_alt;
    m_alt = t->m_next;
    if (t->m_next->m_isnil == 0) {
        t->m_next->m_prev = this;
    }
    t->m_prev = m_prev;
    Node2d* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_next = this;
        m_prev = t;
        return;
    }
    Node2d* p = m_prev;
    if (this == p->m_next) {
        p->m_next = t;
        t->m_next = this;
        m_prev = t;
        return;
    }
    p->m_alt = t;
    t->m_next = this;
    m_prev = t;
}

// ===========================================================================
// Global vector helpers over the .data pointer triples (cdecl; globals
// pinned by DIR32 relocs).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00548800 _FUN_00548800 size=29
// RELOC: 0x02 DIR32 _g_ExeCcee88
// RELOC: 0x08 DIR32 _g_ExeCcee84
extern "C" int __cdecl FUN_00548800(void) {
    return (g_ExeCcee88 - g_ExeCcee84) / 12;
}

// FUNCTION: SpinTires.exe 0x00548970 _FUN_00548970 size=38
// RELOC: 0x02 DIR32 _g_ExeCcee88
// RELOC: 0x08 DIR32 _g_ExeCcee84
// RELOC: 0x20 DIR32 _g_ExeCcee88
extern "C" void __cdecl FUN_00548970(void) {
    if ((g_ExeCcee88 - g_ExeCcee84) / 12 != 0) {
        g_ExeCcee88 -= 12;
    }
}

// FUNCTION: SpinTires.exe 0x00548aa0 _FUN_00548aa0 size=15
// RELOC: 0x01 DIR32 _g_ExeCceea0
// RELOC: 0x07 DIR32 _g_ExeCcee9c
extern "C" int __cdecl FUN_00548aa0(void) {
    return (g_ExeCceea0 - g_ExeCcee9c) >> 2;
}

// FUNCTION: SpinTires.exe 0x00548df0 _FUN_00548df0 size=35
// RELOC: 0x01 DIR32 _g_ExeCcee84
// RELOC: 0x0c DIR32 _g_ExeCcee8c
extern "C" int __cdecl FUN_00548df0(void) {
    s32 b = g_ExeCcee84;
    if (b == 0) {
        return 0;
    }
    return (g_ExeCcee8c - b) / 12;
}

// FUNCTION: SpinTires.exe 0x00548e80 _FUN_00548e80 size=34
// RELOC: 0x02 DIR32 _g_ExeCcee88
// RELOC: 0x08 DIR32 _g_ExeCcee84
extern "C" int __cdecl FUN_00548e80(void) {
    return ((g_ExeCcee88 - g_ExeCcee84) / 12) == 0;
}

// FUNCTION: SpinTires.exe 0x0054a7f0 _FUN_0054a7f0 size=24
// RELOC: 0x02 DIR32 _g_ExeCcee9c
// RELOC: 0x0e DIR32 _g_ExeCceea4
extern "C" int __cdecl FUN_0054a7f0(void) {
    s32 b = g_ExeCcee9c;
    if (b == 0) {
        return 0;
    }
    return (g_ExeCceea4 - b) >> 2;
}

// ===========================================================================
// x87 float-to-byte conversion: (unsigned char)(x * 0.125 * 255.0), with
// the fnstcw/fldcw chop sequence and both .rdata double constants pinned
// by DIR32 relocs.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00551f90 _FUN_00551f90 size=49
// RELOC: 0x07 DIR32 _g_ExeC56db0
// RELOC: 0x16 DIR32 _g_ExeC56d80
extern "C" unsigned char __cdecl FUN_00551f90(float x) {
    return (unsigned char)(x * g_ExeC56db0 * g_ExeC56d80);
}

// ===========================================================================
// Empty bodies: target is a bare `ret`.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00540020 _FUN_00540020 size=1
extern "C" void __cdecl FUN_00540020() {}

// FUNCTION: SpinTires.exe 0x00540480 _FUN_00540480 size=1
extern "C" void __cdecl FUN_00540480() {}

// FUNCTION: SpinTires.exe 0x00540650 _FUN_00540650 size=1
extern "C" void __cdecl FUN_00540650() {}

// FUNCTION: SpinTires.exe 0x00540820 _FUN_00540820 size=1
extern "C" void __cdecl FUN_00540820() {}

// FUNCTION: SpinTires.exe 0x00540a20 _FUN_00540a20 size=1
extern "C" void __cdecl FUN_00540a20() {}

// FUNCTION: SpinTires.exe 0x00541210 _FUN_00541210 size=1
extern "C" void __cdecl FUN_00541210() {}

// FUNCTION: SpinTires.exe 0x00541690 _FUN_00541690 size=1
extern "C" void __cdecl FUN_00541690() {}

// FUNCTION: SpinTires.exe 0x005421f0 _FUN_005421f0 size=1
extern "C" void __cdecl FUN_005421f0() {}

// FUNCTION: SpinTires.exe 0x005422f0 _FUN_005422f0 size=1
extern "C" void __cdecl FUN_005422f0() {}

// FUNCTION: SpinTires.exe 0x005425b0 _FUN_005425b0 size=1
extern "C" void __cdecl FUN_005425b0() {}

// FUNCTION: SpinTires.exe 0x00543400 _FUN_00543400 size=1
extern "C" void __cdecl FUN_00543400() {}

// FUNCTION: SpinTires.exe 0x00543410 _FUN_00543410 size=1
extern "C" void __cdecl FUN_00543410() {}

// FUNCTION: SpinTires.exe 0x00543480 _FUN_00543480 size=1
extern "C" void __cdecl FUN_00543480() {}

// FUNCTION: SpinTires.exe 0x00544ee0 _FUN_00544ee0 size=1
extern "C" void __cdecl FUN_00544ee0() {}

// FUNCTION: SpinTires.exe 0x00544f60 _FUN_00544f60 size=1
extern "C" void __cdecl FUN_00544f60() {}

// FUNCTION: SpinTires.exe 0x00545000 _FUN_00545000 size=1
extern "C" void __cdecl FUN_00545000() {}

// FUNCTION: SpinTires.exe 0x00545090 _FUN_00545090 size=1
extern "C" void __cdecl FUN_00545090() {}

// FUNCTION: SpinTires.exe 0x00545180 _FUN_00545180 size=1
extern "C" void __cdecl FUN_00545180() {}

// FUNCTION: SpinTires.exe 0x00545280 _FUN_00545280 size=1
extern "C" void __cdecl FUN_00545280() {}

// FUNCTION: SpinTires.exe 0x005452e0 _FUN_005452e0 size=1
extern "C" void __cdecl FUN_005452e0() {}

// FUNCTION: SpinTires.exe 0x005452f0 _FUN_005452f0 size=1
extern "C" void __cdecl FUN_005452f0() {}

// FUNCTION: SpinTires.exe 0x005453e0 _FUN_005453e0 size=1
extern "C" void __cdecl FUN_005453e0() {}

// FUNCTION: SpinTires.exe 0x005454d0 _FUN_005454d0 size=1
extern "C" void __cdecl FUN_005454d0() {}

// FUNCTION: SpinTires.exe 0x005455e0 _FUN_005455e0 size=1
extern "C" void __cdecl FUN_005455e0() {}

// FUNCTION: SpinTires.exe 0x005457b0 _FUN_005457b0 size=1
extern "C" void __cdecl FUN_005457b0() {}

// FUNCTION: SpinTires.exe 0x005457c0 _FUN_005457c0 size=1
extern "C" void __cdecl FUN_005457c0() {}

// FUNCTION: SpinTires.exe 0x005457d0 _FUN_005457d0 size=1
extern "C" void __cdecl FUN_005457d0() {}

// FUNCTION: SpinTires.exe 0x005458f0 _FUN_005458f0 size=1
extern "C" void __cdecl FUN_005458f0() {}

// FUNCTION: SpinTires.exe 0x00545900 _FUN_00545900 size=1
extern "C" void __cdecl FUN_00545900() {}

// FUNCTION: SpinTires.exe 0x00545b50 _FUN_00545b50 size=1
extern "C" void __cdecl FUN_00545b50() {}

// FUNCTION: SpinTires.exe 0x00545e10 _FUN_00545e10 size=1
extern "C" void __cdecl FUN_00545e10() {}

// FUNCTION: SpinTires.exe 0x00545e70 _FUN_00545e70 size=1
extern "C" void __cdecl FUN_00545e70() {}

// FUNCTION: SpinTires.exe 0x00545f30 _FUN_00545f30 size=1
extern "C" void __cdecl FUN_00545f30() {}

// FUNCTION: SpinTires.exe 0x00545f80 _FUN_00545f80 size=1
extern "C" void __cdecl FUN_00545f80() {}

// FUNCTION: SpinTires.exe 0x005460e0 _FUN_005460e0 size=1
extern "C" void __cdecl FUN_005460e0() {}

// FUNCTION: SpinTires.exe 0x00546240 _FUN_00546240 size=1
extern "C" void __cdecl FUN_00546240() {}

// FUNCTION: SpinTires.exe 0x005462a0 _FUN_005462a0 size=1
extern "C" void __cdecl FUN_005462a0() {}

// FUNCTION: SpinTires.exe 0x005462b0 _FUN_005462b0 size=1
extern "C" void __cdecl FUN_005462b0() {}

// FUNCTION: SpinTires.exe 0x00546320 _FUN_00546320 size=1
extern "C" void __cdecl FUN_00546320() {}

// FUNCTION: SpinTires.exe 0x00546370 _FUN_00546370 size=1
extern "C" void __cdecl FUN_00546370() {}

// FUNCTION: SpinTires.exe 0x005463e0 _FUN_005463e0 size=1
extern "C" void __cdecl FUN_005463e0() {}

// FUNCTION: SpinTires.exe 0x005464c0 _FUN_005464c0 size=1
extern "C" void __cdecl FUN_005464c0() {}

// FUNCTION: SpinTires.exe 0x00546560 _FUN_00546560 size=1
extern "C" void __cdecl FUN_00546560() {}

// FUNCTION: SpinTires.exe 0x005466c0 _FUN_005466c0 size=1
extern "C" void __cdecl FUN_005466c0() {}

// FUNCTION: SpinTires.exe 0x00546aa0 _FUN_00546aa0 size=1
extern "C" void __cdecl FUN_00546aa0() {}

// FUNCTION: SpinTires.exe 0x00546bd0 _FUN_00546bd0 size=1
extern "C" void __cdecl FUN_00546bd0() {}

// FUNCTION: SpinTires.exe 0x005478e0 _FUN_005478e0 size=1
extern "C" void __cdecl FUN_005478e0() {}

// FUNCTION: SpinTires.exe 0x00547940 _FUN_00547940 size=1
extern "C" void __cdecl FUN_00547940() {}

// FUNCTION: SpinTires.exe 0x00547b60 _FUN_00547b60 size=1
extern "C" void __cdecl FUN_00547b60() {}

// FUNCTION: SpinTires.exe 0x00547b90 _FUN_00547b90 size=1
extern "C" void __cdecl FUN_00547b90() {}

// FUNCTION: SpinTires.exe 0x00547bc0 _FUN_00547bc0 size=1
extern "C" void __cdecl FUN_00547bc0() {}

// FUNCTION: SpinTires.exe 0x00547ea0 _FUN_00547ea0 size=1
extern "C" void __cdecl FUN_00547ea0() {}

// FUNCTION: SpinTires.exe 0x00547ed0 _FUN_00547ed0 size=1
extern "C" void __cdecl FUN_00547ed0() {}

// FUNCTION: SpinTires.exe 0x00548510 _FUN_00548510 size=1
extern "C" void __cdecl FUN_00548510() {}

// FUNCTION: SpinTires.exe 0x00548de0 _FUN_00548de0 size=1
extern "C" void __cdecl FUN_00548de0() {}

// FUNCTION: SpinTires.exe 0x00549050 _FUN_00549050 size=1
extern "C" void __cdecl FUN_00549050() {}

// FUNCTION: SpinTires.exe 0x00549100 _FUN_00549100 size=1
extern "C" void __cdecl FUN_00549100() {}

// FUNCTION: SpinTires.exe 0x005491d0 _FUN_005491d0 size=1
extern "C" void __cdecl FUN_005491d0() {}

// FUNCTION: SpinTires.exe 0x00549380 _FUN_00549380 size=1
extern "C" void __cdecl FUN_00549380() {}

// FUNCTION: SpinTires.exe 0x00549a70 _FUN_00549a70 size=1
extern "C" void __cdecl FUN_00549a70() {}

// FUNCTION: SpinTires.exe 0x0054a3f0 _FUN_0054a3f0 size=1
extern "C" void __cdecl FUN_0054a3f0() {}

// FUNCTION: SpinTires.exe 0x0054a4f0 _FUN_0054a4f0 size=1
extern "C" void __cdecl FUN_0054a4f0() {}

// FUNCTION: SpinTires.exe 0x0054a5e0 _FUN_0054a5e0 size=1
extern "C" void __cdecl FUN_0054a5e0() {}

// FUNCTION: SpinTires.exe 0x0054a650 _FUN_0054a650 size=1
extern "C" void __cdecl FUN_0054a650() {}

// FUNCTION: SpinTires.exe 0x0054af30 _FUN_0054af30 size=1
extern "C" void __cdecl FUN_0054af30() {}

// FUNCTION: SpinTires.exe 0x0054af90 _FUN_0054af90 size=1
extern "C" void __cdecl FUN_0054af90() {}

// FUNCTION: SpinTires.exe 0x0054b000 _FUN_0054b000 size=1
extern "C" void __cdecl FUN_0054b000() {}

// FUNCTION: SpinTires.exe 0x0054b0d0 _FUN_0054b0d0 size=1
extern "C" void __cdecl FUN_0054b0d0() {}

// FUNCTION: SpinTires.exe 0x0054b220 _FUN_0054b220 size=1
extern "C" void __cdecl FUN_0054b220() {}

// FUNCTION: SpinTires.exe 0x0054b270 _FUN_0054b270 size=1
extern "C" void __cdecl FUN_0054b270() {}

// FUNCTION: SpinTires.exe 0x0054b3c0 _FUN_0054b3c0 size=1
extern "C" void __cdecl FUN_0054b3c0() {}

// FUNCTION: SpinTires.exe 0x0054b3f0 _FUN_0054b3f0 size=1
extern "C" void __cdecl FUN_0054b3f0() {}

// FUNCTION: SpinTires.exe 0x0054b5e0 _FUN_0054b5e0 size=1
extern "C" void __cdecl FUN_0054b5e0() {}

// FUNCTION: SpinTires.exe 0x0054b6b0 _FUN_0054b6b0 size=1
extern "C" void __cdecl FUN_0054b6b0() {}

// FUNCTION: SpinTires.exe 0x0054b6e0 _FUN_0054b6e0 size=1
extern "C" void __cdecl FUN_0054b6e0() {}

// FUNCTION: SpinTires.exe 0x0054c0e0 _FUN_0054c0e0 size=1
extern "C" void __cdecl FUN_0054c0e0() {}

// FUNCTION: SpinTires.exe 0x0054c250 _FUN_0054c250 size=1
extern "C" void __cdecl FUN_0054c250() {}

// FUNCTION: SpinTires.exe 0x0054c290 _FUN_0054c290 size=1
extern "C" void __cdecl FUN_0054c290() {}

// FUNCTION: SpinTires.exe 0x0054c2c0 _FUN_0054c2c0 size=1
extern "C" void __cdecl FUN_0054c2c0() {}

// FUNCTION: SpinTires.exe 0x0054cd60 _FUN_0054cd60 size=1
extern "C" void __cdecl FUN_0054cd60() {}

// FUNCTION: SpinTires.exe 0x0054d200 _FUN_0054d200 size=1
extern "C" void __cdecl FUN_0054d200() {}

// FUNCTION: SpinTires.exe 0x0054dd30 _FUN_0054dd30 size=1
extern "C" void __cdecl FUN_0054dd30() {}

// FUNCTION: SpinTires.exe 0x0054de30 _FUN_0054de30 size=1
extern "C" void __cdecl FUN_0054de30() {}

// FUNCTION: SpinTires.exe 0x0054e090 _FUN_0054e090 size=1
extern "C" void __cdecl FUN_0054e090() {}

// FUNCTION: SpinTires.exe 0x0054e0b0 _FUN_0054e0b0 size=1
extern "C" void __cdecl FUN_0054e0b0() {}

// FUNCTION: SpinTires.exe 0x0054e550 _FUN_0054e550 size=1
extern "C" void __cdecl FUN_0054e550() {}

// FUNCTION: SpinTires.exe 0x0054e580 _FUN_0054e580 size=1
extern "C" void __cdecl FUN_0054e580() {}

// FUNCTION: SpinTires.exe 0x0054e5a0 _FUN_0054e5a0 size=1
extern "C" void __cdecl FUN_0054e5a0() {}

// FUNCTION: SpinTires.exe 0x0054e780 _FUN_0054e780 size=1
extern "C" void __cdecl FUN_0054e780() {}

// FUNCTION: SpinTires.exe 0x0054f490 _FUN_0054f490 size=1
extern "C" void __cdecl FUN_0054f490() {}

// FUNCTION: SpinTires.exe 0x0054f4a0 _FUN_0054f4a0 size=1
extern "C" void __cdecl FUN_0054f4a0() {}

// FUNCTION: SpinTires.exe 0x0054f4b0 _FUN_0054f4b0 size=1
extern "C" void __cdecl FUN_0054f4b0() {}

// FUNCTION: SpinTires.exe 0x0054f5a0 _FUN_0054f5a0 size=1
extern "C" void __cdecl FUN_0054f5a0() {}

// FUNCTION: SpinTires.exe 0x0054f610 _FUN_0054f610 size=1
extern "C" void __cdecl FUN_0054f610() {}

// FUNCTION: SpinTires.exe 0x0054f680 _FUN_0054f680 size=1
extern "C" void __cdecl FUN_0054f680() {}

// FUNCTION: SpinTires.exe 0x0054ff50 _FUN_0054ff50 size=1
extern "C" void __cdecl FUN_0054ff50() {}

// FUNCTION: SpinTires.exe 0x0054ff60 _FUN_0054ff60 size=1
extern "C" void __cdecl FUN_0054ff60() {}

// FUNCTION: SpinTires.exe 0x0054ffd0 _FUN_0054ffd0 size=1
extern "C" void __cdecl FUN_0054ffd0() {}

// FUNCTION: SpinTires.exe 0x005501e0 _FUN_005501e0 size=1
extern "C" void __cdecl FUN_005501e0() {}

// FUNCTION: SpinTires.exe 0x005502b0 _FUN_005502b0 size=1
extern "C" void __cdecl FUN_005502b0() {}

// FUNCTION: SpinTires.exe 0x005503e0 _FUN_005503e0 size=1
extern "C" void __cdecl FUN_005503e0() {}

// FUNCTION: SpinTires.exe 0x005507d0 _FUN_005507d0 size=1
extern "C" void __cdecl FUN_005507d0() {}

// FUNCTION: SpinTires.exe 0x00550830 _FUN_00550830 size=1
extern "C" void __cdecl FUN_00550830() {}

// FUNCTION: SpinTires.exe 0x00550af0 _FUN_00550af0 size=1
extern "C" void __cdecl FUN_00550af0() {}

// FUNCTION: SpinTires.exe 0x005512c0 _FUN_005512c0 size=1
extern "C" void __cdecl FUN_005512c0() {}

// FUNCTION: SpinTires.exe 0x00551600 _FUN_00551600 size=1
extern "C" void __cdecl FUN_00551600() {}

// FUNCTION: SpinTires.exe 0x00551ab0 _FUN_00551ab0 size=1
extern "C" void __cdecl FUN_00551ab0() {}

// FUNCTION: SpinTires.exe 0x00551ea0 _FUN_00551ea0 size=1
extern "C" void __cdecl FUN_00551ea0() {}

// FUNCTION: SpinTires.exe 0x00553450 _FUN_00553450 size=1
extern "C" void __cdecl FUN_00553450() {}

// FUNCTION: SpinTires.exe 0x005536d0 _FUN_005536d0 size=1
extern "C" void __cdecl FUN_005536d0() {}

// FUNCTION: SpinTires.exe 0x005538b0 _FUN_005538b0 size=1
extern "C" void __cdecl FUN_005538b0() {}

// FUNCTION: SpinTires.exe 0x00553950 _FUN_00553950 size=1
extern "C" void __cdecl FUN_00553950() {}

// FUNCTION: SpinTires.exe 0x00553a30 _FUN_00553a30 size=1
extern "C" void __cdecl FUN_00553a30() {}

// FUNCTION: SpinTires.exe 0x00554430 _FUN_00554430 size=1
extern "C" void __cdecl FUN_00554430() {}

// FUNCTION: SpinTires.exe 0x00554460 _FUN_00554460 size=1
extern "C" void __cdecl FUN_00554460() {}

// FUNCTION: SpinTires.exe 0x00554470 _FUN_00554470 size=1
extern "C" void __cdecl FUN_00554470() {}

// FUNCTION: SpinTires.exe 0x00554500 _FUN_00554500 size=1
extern "C" void __cdecl FUN_00554500() {}

// FUNCTION: SpinTires.exe 0x005545e0 _FUN_005545e0 size=1
extern "C" void __cdecl FUN_005545e0() {}

// FUNCTION: SpinTires.exe 0x005548e0 _FUN_005548e0 size=1
extern "C" void __cdecl FUN_005548e0() {}

// FUNCTION: SpinTires.exe 0x00554930 _FUN_00554930 size=1
extern "C" void __cdecl FUN_00554930() {}

// FUNCTION: SpinTires.exe 0x00554990 _FUN_00554990 size=1
extern "C" void __cdecl FUN_00554990() {}

// FUNCTION: SpinTires.exe 0x005549c0 _FUN_005549c0 size=1
extern "C" void __cdecl FUN_005549c0() {}

// FUNCTION: SpinTires.exe 0x00555070 _FUN_00555070 size=1
extern "C" void __cdecl FUN_00555070() {}

// FUNCTION: SpinTires.exe 0x00557400 _FUN_00557400 size=1
extern "C" void __cdecl FUN_00557400() {}

// FUNCTION: SpinTires.exe 0x005574a0 _FUN_005574a0 size=1
extern "C" void __cdecl FUN_005574a0() {}

// FUNCTION: SpinTires.exe 0x00557570 _FUN_00557570 size=1
extern "C" void __cdecl FUN_00557570() {}

// FUNCTION: SpinTires.exe 0x005577e0 _FUN_005577e0 size=1
extern "C" void __cdecl FUN_005577e0() {}

// FUNCTION: SpinTires.exe 0x00557850 _FUN_00557850 size=1
extern "C" void __cdecl FUN_00557850() {}

// FUNCTION: SpinTires.exe 0x005579f0 _FUN_005579f0 size=1
extern "C" void __cdecl FUN_005579f0() {}

// FUNCTION: SpinTires.exe 0x005592b0 _FUN_005592b0 size=1
extern "C" void __cdecl FUN_005592b0() {}

// FUNCTION: SpinTires.exe 0x005592e0 _FUN_005592e0 size=1
extern "C" void __cdecl FUN_005592e0() {}

// FUNCTION: SpinTires.exe 0x00559530 _FUN_00559530 size=1
extern "C" void __cdecl FUN_00559530() {}

// FUNCTION: SpinTires.exe 0x00559620 _FUN_00559620 size=1
extern "C" void __cdecl FUN_00559620() {}

// FUNCTION: SpinTires.exe 0x00559af0 _FUN_00559af0 size=1
extern "C" void __cdecl FUN_00559af0() {}

// FUNCTION: SpinTires.exe 0x00559b80 _FUN_00559b80 size=1
extern "C" void __cdecl FUN_00559b80() {}

// FUNCTION: SpinTires.exe 0x00559c10 _FUN_00559c10 size=1
extern "C" void __cdecl FUN_00559c10() {}

// FUNCTION: SpinTires.exe 0x00559c50 _FUN_00559c50 size=1
extern "C" void __cdecl FUN_00559c50() {}

// FUNCTION: SpinTires.exe 0x00559dc0 _FUN_00559dc0 size=1
extern "C" void __cdecl FUN_00559dc0() {}

// FUNCTION: SpinTires.exe 0x0055a3f0 _FUN_0055a3f0 size=1
extern "C" void __cdecl FUN_0055a3f0() {}

// FUNCTION: SpinTires.exe 0x0055a4a0 _FUN_0055a4a0 size=1
extern "C" void __cdecl FUN_0055a4a0() {}

// FUNCTION: SpinTires.exe 0x0055a780 _FUN_0055a780 size=1
extern "C" void __cdecl FUN_0055a780() {}

// FUNCTION: SpinTires.exe 0x0055a7b0 _FUN_0055a7b0 size=1
extern "C" void __cdecl FUN_0055a7b0() {}

// FUNCTION: SpinTires.exe 0x0055a820 _FUN_0055a820 size=1
extern "C" void __cdecl FUN_0055a820() {}

// FUNCTION: SpinTires.exe 0x0055a8f0 _FUN_0055a8f0 size=1
extern "C" void __cdecl FUN_0055a8f0() {}

// FUNCTION: SpinTires.exe 0x0055a9d0 _FUN_0055a9d0 size=1
extern "C" void __cdecl FUN_0055a9d0() {}

// FUNCTION: SpinTires.exe 0x0055b470 _FUN_0055b470 size=1
extern "C" void __cdecl FUN_0055b470() {}

// FUNCTION: SpinTires.exe 0x0055b770 _FUN_0055b770 size=1
extern "C" void __cdecl FUN_0055b770() {}

// FUNCTION: SpinTires.exe 0x0055bc70 _FUN_0055bc70 size=1
extern "C" void __cdecl FUN_0055bc70() {}

// FUNCTION: SpinTires.exe 0x0055c590 _FUN_0055c590 size=1
extern "C" void __cdecl FUN_0055c590() {}

// FUNCTION: SpinTires.exe 0x0055ce60 _FUN_0055ce60 size=1
extern "C" void __cdecl FUN_0055ce60() {}

// FUNCTION: SpinTires.exe 0x0055d120 _FUN_0055d120 size=1
extern "C" void __cdecl FUN_0055d120() {}

// FUNCTION: SpinTires.exe 0x0055d980 _FUN_0055d980 size=1
extern "C" void __cdecl FUN_0055d980() {}

// FUNCTION: SpinTires.exe 0x0055db90 _FUN_0055db90 size=1
extern "C" void __cdecl FUN_0055db90() {}

// FUNCTION: SpinTires.exe 0x0055dc20 _FUN_0055dc20 size=1
extern "C" void __cdecl FUN_0055dc20() {}

// FUNCTION: SpinTires.exe 0x0055dc50 _FUN_0055dc50 size=1
extern "C" void __cdecl FUN_0055dc50() {}

// FUNCTION: SpinTires.exe 0x0055dd00 _FUN_0055dd00 size=1
extern "C" void __cdecl FUN_0055dd00() {}

// FUNCTION: SpinTires.exe 0x0055dd30 _FUN_0055dd30 size=1
extern "C" void __cdecl FUN_0055dd30() {}

// FUNCTION: SpinTires.exe 0x0055ddc0 _FUN_0055ddc0 size=1
extern "C" void __cdecl FUN_0055ddc0() {}

// FUNCTION: SpinTires.exe 0x0055ded0 _FUN_0055ded0 size=1
extern "C" void __cdecl FUN_0055ded0() {}

// FUNCTION: SpinTires.exe 0x0055e060 _FUN_0055e060 size=1
extern "C" void __cdecl FUN_0055e060() {}

// FUNCTION: SpinTires.exe 0x0055e170 _FUN_0055e170 size=1
extern "C" void __cdecl FUN_0055e170() {}

// FUNCTION: SpinTires.exe 0x0055e330 _FUN_0055e330 size=1
extern "C" void __cdecl FUN_0055e330() {}

// FUNCTION: SpinTires.exe 0x0055e440 _FUN_0055e440 size=1
extern "C" void __cdecl FUN_0055e440() {}

// FUNCTION: SpinTires.exe 0x0055e680 _FUN_0055e680 size=1
extern "C" void __cdecl FUN_0055e680() {}

// FUNCTION: SpinTires.exe 0x0055e7e0 _FUN_0055e7e0 size=1
extern "C" void __cdecl FUN_0055e7e0() {}

// FUNCTION: SpinTires.exe 0x0055ecd0 _FUN_0055ecd0 size=1
extern "C" void __cdecl FUN_0055ecd0() {}

// FUNCTION: SpinTires.exe 0x0055edb0 _FUN_0055edb0 size=1
extern "C" void __cdecl FUN_0055edb0() {}

// FUNCTION: SpinTires.exe 0x0055fdd0 _FUN_0055fdd0 size=1
extern "C" void __cdecl FUN_0055fdd0() {}

// ===========================================================================
// Constant getters: target is `mov eax, imm32; ret`.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00551790 _FUN_00551790 size=3
extern "C" int __cdecl FUN_00551790() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x005517a0 _FUN_005517a0 size=3
extern "C" int __cdecl FUN_005517a0() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00554ef0 _FUN_00554ef0 size=3
extern "C" int __cdecl FUN_00554ef0() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00554f00 _FUN_00554f00 size=3
extern "C" int __cdecl FUN_00554f00() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x005581c0 _FUN_005581c0 size=3
extern "C" int __cdecl FUN_005581c0() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x005581d0 _FUN_005581d0 size=3
extern "C" int __cdecl FUN_005581d0() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00541180 _FUN_00541180 size=6
extern "C" int __cdecl FUN_00541180() {
    return 0xCCCCCCC;
}

// FUNCTION: SpinTires.exe 0x005415d0 _FUN_005415d0 size=6
extern "C" int __cdecl FUN_005415d0() {
    return 0xFFFFFFF;
}

// FUNCTION: SpinTires.exe 0x005419d0 _FUN_005419d0 size=6
extern "C" int __cdecl FUN_005419d0() {
    return 0x28F5C28;
}

// FUNCTION: SpinTires.exe 0x00541df0 _FUN_00541df0 size=6
extern "C" int __cdecl FUN_00541df0() {
    return 0x3FFFFFF;
}

// FUNCTION: SpinTires.exe 0x005421e0 _FUN_005421e0 size=6
extern "C" int __cdecl FUN_005421e0() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x005422e0 _FUN_005422e0 size=6
extern "C" int __cdecl FUN_005422e0() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x005425a0 _FUN_005425a0 size=6
extern "C" int __cdecl FUN_005425a0() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00542860 _FUN_00542860 size=6
extern "C" int __cdecl FUN_00542860() {
    return 0x25ED097;
}

// FUNCTION: SpinTires.exe 0x00543cd0 _FUN_00543cd0 size=6
extern "C" int __cdecl FUN_00543cd0() {
    return 0xCCCCCCC;
}

// FUNCTION: SpinTires.exe 0x00543de0 _FUN_00543de0 size=6
extern "C" int __cdecl FUN_00543de0() {
    return 0xFFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00543ed0 _FUN_00543ed0 size=6
extern "C" int __cdecl FUN_00543ed0() {
    return 0x28F5C28;
}

// FUNCTION: SpinTires.exe 0x00543ee0 _FUN_00543ee0 size=6
extern "C" int __cdecl FUN_00543ee0() {
    return 0x3FFFFFF;
}

// FUNCTION: SpinTires.exe 0x00543ef0 _FUN_00543ef0 size=6
extern "C" int __cdecl FUN_00543ef0() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00543f00 _FUN_00543f00 size=6
extern "C" int __cdecl FUN_00543f00() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00543f10 _FUN_00543f10 size=6
extern "C" int __cdecl FUN_00543f10() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00543f20 _FUN_00543f20 size=6
extern "C" int __cdecl FUN_00543f20() {
    return 0x25ED097;
}

// FUNCTION: SpinTires.exe 0x00544080 _FUN_00544080 size=6
extern "C" int __cdecl FUN_00544080() {
    return 0x7FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00544110 _FUN_00544110 size=6
extern "C" int __cdecl FUN_00544110() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00549370 _FUN_00549370 size=6
extern "C" int __cdecl FUN_00549370() {
    return 0x1FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x005496d0 _FUN_005496d0 size=6
extern "C" int __cdecl FUN_005496d0() {
    return 0x15555555;
}

// FUNCTION: SpinTires.exe 0x00549a60 _FUN_00549a60 size=6
extern "C" int __cdecl FUN_00549a60() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0054a0b0 _FUN_0054a0b0 size=6
extern "C" int __cdecl FUN_0054a0b0() {
    return 0x1FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0054a0c0 _FUN_0054a0c0 size=6
extern "C" int __cdecl FUN_0054a0c0() {
    return 0x15555555;
}

// FUNCTION: SpinTires.exe 0x0054a0d0 _FUN_0054a0d0 size=6
extern "C" int __cdecl FUN_0054a0d0() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0054c9a0 _FUN_0054c9a0 size=6
extern "C" int __cdecl FUN_0054c9a0() {
    return 0xAAAAAAA;
}

// FUNCTION: SpinTires.exe 0x0054cac0 _FUN_0054cac0 size=6
extern "C" int __cdecl FUN_0054cac0() {
    return 0xAAAAAAA;
}

// FUNCTION: SpinTires.exe 0x0054e590 _FUN_0054e590 size=6
extern "C" int __cdecl FUN_0054e590() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0054e770 _FUN_0054e770 size=6
extern "C" int __cdecl FUN_0054e770() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0054eaf0 _FUN_0054eaf0 size=6
extern "C" int __cdecl FUN_0054eaf0() {
    return 0x7FFFFFF;
}

// FUNCTION: SpinTires.exe 0x0054ef80 _FUN_0054ef80 size=6
extern "C" int __cdecl FUN_0054ef80() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0054f050 _FUN_0054f050 size=6
extern "C" int __cdecl FUN_0054f050() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0054f120 _FUN_0054f120 size=6
extern "C" int __cdecl FUN_0054f120() {
    return 0x7FFFFFF;
}

// FUNCTION: SpinTires.exe 0x00550820 _FUN_00550820 size=6
extern "C" int __cdecl FUN_00550820() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x005509a0 _FUN_005509a0 size=6
extern "C" int __cdecl FUN_005509a0() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00553a20 _FUN_00553a20 size=6
extern "C" int __cdecl FUN_00553a20() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00553cc0 _FUN_00553cc0 size=6
extern "C" int __cdecl FUN_00553cc0() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00554120 _FUN_00554120 size=6
extern "C" int __cdecl FUN_00554120() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00554130 _FUN_00554130 size=6
extern "C" int __cdecl FUN_00554130() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00555b00 _FUN_00555b00 size=6
extern "C" int __cdecl FUN_00555b00() {
    return 0xAAAAAAA;
}

// FUNCTION: SpinTires.exe 0x00555dc0 _FUN_00555dc0 size=6
extern "C" int __cdecl FUN_00555dc0() {
    return 0x15555555;
}

// FUNCTION: SpinTires.exe 0x005564c0 _FUN_005564c0 size=6
extern "C" int __cdecl FUN_005564c0() {
    return 0xAAAAAAA;
}

// FUNCTION: SpinTires.exe 0x005567e0 _FUN_005567e0 size=6
extern "C" int __cdecl FUN_005567e0() {
    return 0x15555555;
}

// FUNCTION: SpinTires.exe 0x00556ee0 _FUN_00556ee0 size=6
extern "C" int __cdecl FUN_00556ee0() {
    return 0x4444444;
}

// FUNCTION: SpinTires.exe 0x00559990 _FUN_00559990 size=6
extern "C" int __cdecl FUN_00559990() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0055a490 _FUN_0055a490 size=6
extern "C" int __cdecl FUN_0055a490() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0055a600 _FUN_0055a600 size=6
extern "C" int __cdecl FUN_0055a600() {
    return 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0055bca0 _FUN_0055bca0 size=6
extern "C" int __cdecl FUN_0055bca0() {
    return 0x9249249;
}

// FUNCTION: SpinTires.exe 0x0055c5c0 _FUN_0055c5c0 size=6
extern "C" int __cdecl FUN_0055c5c0() {
    return 0x5555555;
}

// FUNCTION: SpinTires.exe 0x0055ce50 _FUN_0055ce50 size=6
extern "C" int __cdecl FUN_0055ce50() {
    return 0xFFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0055cfe0 _FUN_0055cfe0 size=6
extern "C" int __cdecl FUN_0055cfe0() {
    return 0x9249249;
}

// FUNCTION: SpinTires.exe 0x0055d110 _FUN_0055d110 size=6
extern "C" int __cdecl FUN_0055d110() {
    return 0x3FFFFFF;
}

// FUNCTION: SpinTires.exe 0x0055d2a0 _FUN_0055d2a0 size=6
extern "C" int __cdecl FUN_0055d2a0() {
    return 0x5555555;
}

// ===========================================================================
// Address getters: target is `mov eax, offset g; ret`, one global per
// site pinned with a DIR32 relocation (SpinTires.exe has no .reloc).
// ===========================================================================

extern "C" s32 g_ExeC53608; // SpinTires.exe 0x00C53608
// FUNCTION: SpinTires.exe 0x00548630 _FUN_00548630 size=6
// RELOC: 0x01 DIR32 _g_ExeC53608
extern "C" int __cdecl FUN_00548630() {
    return (int)&g_ExeC53608;
}

extern "C" s32 g_ExeC5378C; // SpinTires.exe 0x00C5378C
// FUNCTION: SpinTires.exe 0x005504d0 _FUN_005504d0 size=6
// RELOC: 0x01 DIR32 _g_ExeC5378C
extern "C" int __cdecl FUN_005504d0() {
    return (int)&g_ExeC5378C;
}

extern "C" s32 g_ExeC537D8; // SpinTires.exe 0x00C537D8
// FUNCTION: SpinTires.exe 0x00551c70 _FUN_00551c70 size=6
// RELOC: 0x01 DIR32 _g_ExeC537D8
extern "C" int __cdecl FUN_00551c70() {
    return (int)&g_ExeC537D8;
}

extern "C" s32 g_ExeC53800; // SpinTires.exe 0x00C53800
// FUNCTION: SpinTires.exe 0x00551e10 _FUN_00551e10 size=6
// RELOC: 0x01 DIR32 _g_ExeC53800
extern "C" int __cdecl FUN_00551e10() {
    return (int)&g_ExeC53800;
}

extern "C" s32 g_ExeC539EC; // SpinTires.exe 0x00C539EC
// FUNCTION: SpinTires.exe 0x00552e30 _FUN_00552e30 size=6
// RELOC: 0x01 DIR32 _g_ExeC539EC
extern "C" int __cdecl FUN_00552e30() {
    return (int)&g_ExeC539EC;
}
// ===========================================================================
// Global buffer release helpers: operator delete on a pinned global pointer.
// ===========================================================================

extern "C" s32 g_ExeCcee78; // SpinTires.exe 0x00CCEE78
extern "C" s32 g_ExeCcee90; // SpinTires.exe 0x00CCEE90

// FUNCTION: SpinTires.exe 0x00548ba0 _FUN_00548ba0 size=13
// RELOC: 0x01 DIR32 _g_ExeCcee78
extern "C" void __cdecl FUN_00548ba0() {
    operator delete((void*)g_ExeCcee78);
}

// FUNCTION: SpinTires.exe 0x00548bb0 _FUN_00548bb0 size=13
// RELOC: 0x01 DIR32 _g_ExeCcee90
extern "C" void __cdecl FUN_00548bb0() {
    operator delete((void*)g_ExeCcee90);
}

// FUNCTION: SpinTires.exe 0x005490f0 _FUN_005490f0 size=13
// RELOC: 0x01 DIR32 _g_ExeCcee78
extern "C" void __cdecl FUN_005490f0() {
    operator delete((void*)g_ExeCcee78);
}

// FUNCTION: SpinTires.exe 0x005491c0 _FUN_005491c0 size=13
// RELOC: 0x01 DIR32 _g_ExeCcee90
extern "C" void __cdecl FUN_005491c0() {
    operator delete((void*)g_ExeCcee90);
}

// ===========================================================================
// Singleton probe: *FUN_00414bf0() != 0.
// ===========================================================================

extern "C" int* __cdecl FUN_00414bf0();

// FUNCTION: SpinTires.exe 0x0054d350 _FUN_0054d350 size=15
extern "C" bool __cdecl FUN_0054d350() {
    return *FUN_00414bf0() != 0;
}

// ===========================================================================
// First-word getter (thiscall modelled as one-register __fastcall).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00544c40 @FUN_00544c40@4 size=3
extern "C" int __fastcall FUN_00544c40(void* self) {
    return *reinterpret_cast<int*>(self);
}

// ===========================================================================
// Pool-allocation dispatchers (26 x 20B, __fastcall): tail-call the pool
// allocator for a positive element count, otherwise allocate through the
// operator new thunk. Same verified template as exe_j/exe_l.
// ===========================================================================

extern "C" void* __cdecl FUN_00593fa0(u32 size);
extern "C" void* __fastcall FUN_00544f70(u32 n);
extern "C" void* __fastcall FUN_005450a0(u32 n);
extern "C" void* __fastcall FUN_00545190(u32 n);
extern "C" void* __fastcall FUN_00545290(u32 n);
extern "C" void* __fastcall FUN_00545300(u32 n);
extern "C" void* __fastcall FUN_005453f0(u32 n);
extern "C" void* __fastcall FUN_005454e0(u32 n);
extern "C" void* __fastcall FUN_005455f0(u32 n);
extern "C" void* __fastcall FUN_0054a500(u32 n);
extern "C" void* __fastcall FUN_0054a5f0(u32 n);
extern "C" void* __fastcall FUN_0054a660(u32 n);
extern "C" void* __fastcall FUN_0054cbf0(u32 n);
extern "C" void* __fastcall FUN_0054f4c0(u32 n);
extern "C" void* __fastcall FUN_0054f5b0(u32 n);
extern "C" void* __fastcall FUN_00550b00(u32 n);
extern "C" void* __fastcall FUN_00554510(u32 n);
extern "C" void* __fastcall FUN_005545f0(u32 n);
extern "C" void* __fastcall FUN_005572b0(u32 n);
extern "C" void* __fastcall FUN_00557340(u32 n);
extern "C" void* __fastcall FUN_00557580(u32 n);
extern "C" void* __fastcall FUN_00559b90(u32 n);
extern "C" void* __fastcall FUN_0055a7c0(u32 n);
extern "C" void* __fastcall FUN_0055d990(u32 n);
extern "C" void* __fastcall FUN_0055dba0(u32 n);
extern "C" void* __fastcall FUN_0055dc60(u32 n);
extern "C" void* __fastcall FUN_0055dd40(u32 n);

#define EXE_K_POOL_DISPATCH(name, alloc)                                       \
    extern "C" void* __fastcall FUN_##name(u32 n) {                            \
        if (n <= 0) {                                                          \
            return FUN_00593fa0(0);                                            \
        }                                                                      \
        return FUN_##alloc(n);                                                 \
    }

// FUNCTION: SpinTires.exe 0x00541590 @FUN_00541590@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00544f70@4
EXE_K_POOL_DISPATCH(00541590, 00544f70)

// FUNCTION: SpinTires.exe 0x00541990 @FUN_00541990@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_005450a0@4
EXE_K_POOL_DISPATCH(00541990, 005450a0)

// FUNCTION: SpinTires.exe 0x00541db0 @FUN_00541db0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00545190@4
EXE_K_POOL_DISPATCH(00541db0, 00545190)

// FUNCTION: SpinTires.exe 0x00542190 @FUN_00542190@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00545290@4
EXE_K_POOL_DISPATCH(00542190, 00545290)

// FUNCTION: SpinTires.exe 0x005422a0 @FUN_005422a0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00545300@4
EXE_K_POOL_DISPATCH(005422a0, 00545300)

// FUNCTION: SpinTires.exe 0x00542560 @FUN_00542560@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_005453f0@4
EXE_K_POOL_DISPATCH(00542560, 005453f0)

// FUNCTION: SpinTires.exe 0x00542820 @FUN_00542820@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_005454e0@4
EXE_K_POOL_DISPATCH(00542820, 005454e0)

// FUNCTION: SpinTires.exe 0x00542c60 @FUN_00542c60@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_005455f0@4
EXE_K_POOL_DISPATCH(00542c60, 005455f0)

// FUNCTION: SpinTires.exe 0x00549670 @FUN_00549670@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0054a500@4
EXE_K_POOL_DISPATCH(00549670, 0054a500)

// FUNCTION: SpinTires.exe 0x00549a40 @FUN_00549a40@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0054a5f0@4
EXE_K_POOL_DISPATCH(00549a40, 0054a5f0)

// FUNCTION: SpinTires.exe 0x00549b30 @FUN_00549b30@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0054a660@4
EXE_K_POOL_DISPATCH(00549b30, 0054a660)

// FUNCTION: SpinTires.exe 0x0054ca40 @FUN_0054ca40@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0054cbf0@4
EXE_K_POOL_DISPATCH(0054ca40, 0054cbf0)

// FUNCTION: SpinTires.exe 0x0054e650 @FUN_0054e650@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0054f4c0@4
EXE_K_POOL_DISPATCH(0054e650, 0054f4c0)

// FUNCTION: SpinTires.exe 0x0054e9f0 @FUN_0054e9f0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0054f5b0@4
EXE_K_POOL_DISPATCH(0054e9f0, 0054f5b0)

// FUNCTION: SpinTires.exe 0x005508e0 @FUN_005508e0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00550b00@4
EXE_K_POOL_DISPATCH(005508e0, 00550b00)

// FUNCTION: SpinTires.exe 0x00553ca0 @FUN_00553ca0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00554510@4
EXE_K_POOL_DISPATCH(00553ca0, 00554510)

// FUNCTION: SpinTires.exe 0x00553f50 @FUN_00553f50@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_005545f0@4
EXE_K_POOL_DISPATCH(00553f50, 005545f0)

// FUNCTION: SpinTires.exe 0x00555c70 @FUN_00555c70@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_005572b0@4
EXE_K_POOL_DISPATCH(00555c70, 005572b0)

// FUNCTION: SpinTires.exe 0x00555f40 @FUN_00555f40@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00557340@4
EXE_K_POOL_DISPATCH(00555f40, 00557340)

// FUNCTION: SpinTires.exe 0x00556c10 @FUN_00556c10@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00557580@4
EXE_K_POOL_DISPATCH(00556c10, 00557580)

// FUNCTION: SpinTires.exe 0x005598b0 @FUN_005598b0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00559b90@4
EXE_K_POOL_DISPATCH(005598b0, 00559b90)

// FUNCTION: SpinTires.exe 0x0055a580 @FUN_0055a580@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0055a7c0@4
EXE_K_POOL_DISPATCH(0055a580, 0055a7c0)

// FUNCTION: SpinTires.exe 0x0055c1b0 @FUN_0055c1b0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0055d990@4
EXE_K_POOL_DISPATCH(0055c1b0, 0055d990)

// FUNCTION: SpinTires.exe 0x0055ca80 @FUN_0055ca80@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0055dba0@4
EXE_K_POOL_DISPATCH(0055ca80, 0055dba0)

// FUNCTION: SpinTires.exe 0x0055cf30 @FUN_0055cf30@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0055dc60@4
EXE_K_POOL_DISPATCH(0055cf30, 0055dc60)

// FUNCTION: SpinTires.exe 0x0055d200 @FUN_0055d200@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0055dd40@4
EXE_K_POOL_DISPATCH(0055d200, 0055dd40)

#undef EXE_K_POOL_DISPATCH

// ===========================================================================
// Singleton buffer allocation (__stdcall(4), 4 x 48B): allocate one dword,
// store the address of the pointer global back into the allocated cell,
// publish it, and return the address of the pointer global.
//
// Resetting the head by value (`ExeKSetHead(&global, ExeKPoolHead())`)
// materialises the zero dword in eax, so the failure arm emits the target's
// `xor eax, eax; mov [g], eax` (0x21..0x28).
// ===========================================================================

extern "C" int* __fastcall FUN_00404710(int n);

struct ExeKPoolHead { int m_next; };
static __forceinline void ExeKSetHead(void* dst, ExeKPoolHead v) { *(ExeKPoolHead*)dst = v; }

#define EXE_K_SINGLETON_INIT(name, global, data_sym)                           \
    extern "C" int __stdcall FUN_##name(int) {                                 \
        int* p = FUN_00404710(1);                                              \
        if (p != 0) {                                                          \
            *p = (int)&global;                                                 \
            global = (int)p;                                                   \
            return (int)&global;                                               \
        }                                                                      \
        ExeKSetHead(&global, ExeKPoolHead());                                  \
        return (int)&global;                                                   \
    }

// FUNCTION: SpinTires.exe 0x005490c0 _FUN_005490c0@4 size=48
// RELOC: 0x06 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_ExeCcee78
// RELOC: 0x15 DIR32 _g_ExeCcee78
// RELOC: 0x1a DIR32 _g_ExeCcee78
// RELOC: 0x24 DIR32 _g_ExeCcee78
// RELOC: 0x29 DIR32 _g_ExeCcee78
EXE_K_SINGLETON_INIT(005490c0, g_ExeCcee78, g_ExeCcee78)

// FUNCTION: SpinTires.exe 0x00549190 _FUN_00549190@4 size=48
// RELOC: 0x06 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_ExeCcee90
// RELOC: 0x15 DIR32 _g_ExeCcee90
// RELOC: 0x1a DIR32 _g_ExeCcee90
// RELOC: 0x24 DIR32 _g_ExeCcee90
// RELOC: 0x29 DIR32 _g_ExeCcee90
EXE_K_SINGLETON_INIT(00549190, g_ExeCcee90, g_ExeCcee90)

// FUNCTION: SpinTires.exe 0x005499f0 _FUN_005499f0@4 size=48
// RELOC: 0x06 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_ExeCcee78
// RELOC: 0x15 DIR32 _g_ExeCcee78
// RELOC: 0x1a DIR32 _g_ExeCcee78
// RELOC: 0x24 DIR32 _g_ExeCcee78
// RELOC: 0x29 DIR32 _g_ExeCcee78
EXE_K_SINGLETON_INIT(005499f0, g_ExeCcee78, g_ExeCcee78)

// FUNCTION: SpinTires.exe 0x00549ae0 _FUN_00549ae0@4 size=48
// RELOC: 0x06 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_ExeCcee90
// RELOC: 0x15 DIR32 _g_ExeCcee90
// RELOC: 0x1a DIR32 _g_ExeCcee90
// RELOC: 0x24 DIR32 _g_ExeCcee90
// RELOC: 0x29 DIR32 _g_ExeCcee90
EXE_K_SINGLETON_INIT(00549ae0, g_ExeCcee90, g_ExeCcee90)

#undef EXE_K_SINGLETON_INIT

// ===========================================================================
// Pool-array teardown (2 x 49B, __cdecl): guarded operator delete on the
// vector's begin pointer, then clear the (begin, end, capacity-end) triple.
// Same verified template as exe_f 0x004a8360.
// ===========================================================================

extern "C" void __cdecl FUN_00593f9a(void* p);

// FUNCTION: SpinTires.exe 0x00549060 _FUN_00549060 size=49
// RELOC: 0x01 DIR32 _g_ExeCcee84
// RELOC: 0x0b REL32 _FUN_00593f9a
// RELOC: 0x14 DIR32 _g_ExeCcee84
// RELOC: 0x1e DIR32 _g_ExeCcee88
// RELOC: 0x28 DIR32 _g_ExeCcee8c
extern "C" void __cdecl FUN_00549060(void) {
    if (g_ExeCcee84) FUN_00593f9a((void*)g_ExeCcee84);
    g_ExeCcee84 = 0;
    g_ExeCcee88 = 0;
    g_ExeCcee8c = 0;
}

// FUNCTION: SpinTires.exe 0x00549150 _FUN_00549150 size=49
// RELOC: 0x01 DIR32 _g_ExeCcee9c
// RELOC: 0x0b REL32 _FUN_00593f9a
// RELOC: 0x14 DIR32 _g_ExeCcee9c
// RELOC: 0x1e DIR32 _g_ExeCceea0
// RELOC: 0x28 DIR32 _g_ExeCceea4
extern "C" void __cdecl FUN_00549150(void) {
    if (g_ExeCcee9c) FUN_00593f9a((void*)g_ExeCcee9c);
    g_ExeCcee9c = 0;
    g_ExeCceea0 = 0;
    g_ExeCceea4 = 0;
}

// FUNCTION: SpinTires.exe 0x005487c0 _FUN_005487c0 size=61
// RELOC: 0x01 DIR32 _g_ExeCcee84
// RELOC: 0x0b REL32 _FUN_00593f9a
// RELOC: 0x13 DIR32 _g_ExeCcee78
// RELOC: 0x1a DIR32 _g_ExeCcee84
// RELOC: 0x24 DIR32 _g_ExeCcee88
// RELOC: 0x2e DIR32 _g_ExeCcee8c
// RELOC: 0x37 REL32 _FUN_00593f9a
extern "C" void __cdecl FUN_005487c0(void) {
    if (g_ExeCcee84) FUN_00593f9a((void*)g_ExeCcee84);
    g_ExeCcee84 = 0;
    g_ExeCcee88 = 0;
    g_ExeCcee8c = 0;
    FUN_00593f9a((void*)g_ExeCcee78);
}

// FUNCTION: SpinTires.exe 0x00548a60 _FUN_00548a60 size=61
// RELOC: 0x01 DIR32 _g_ExeCcee9c
// RELOC: 0x0b REL32 _FUN_00593f9a
// RELOC: 0x13 DIR32 _g_ExeCcee90
// RELOC: 0x1a DIR32 _g_ExeCcee9c
// RELOC: 0x24 DIR32 _g_ExeCceea0
// RELOC: 0x2e DIR32 _g_ExeCceea4
// RELOC: 0x37 REL32 _FUN_00593f9a
extern "C" void __cdecl FUN_00548a60(void) {
    if (g_ExeCcee9c) FUN_00593f9a((void*)g_ExeCcee9c);
    g_ExeCcee9c = 0;
    g_ExeCceea0 = 0;
    g_ExeCceea4 = 0;
    FUN_00593f9a((void*)g_ExeCcee90);
}

// FUNCTION: SpinTires.exe 0x0054bcb0 _FUN_0054bcb0 size=8
// RELOC: 0x03 REL32 _FUN_00425dd0@4
extern "C" void __stdcall FUN_00425dd0(int n);
extern "C" void __cdecl FUN_0054bcb0(void) {
    FUN_00425dd0(-1);
}

// ===========================================================================
// Constant-returning and empty stdcall/cdecl leaves (3-5 B).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00548460 _FUN_00548460 size=3
extern "C" bool __cdecl FUN_00548460() { return true; }

// FUNCTION: SpinTires.exe 0x0054b9b0 _FUN_0054b9b0 size=3
extern "C" bool __cdecl FUN_0054b9b0() { return true; }

// FUNCTION: SpinTires.exe 0x00548500 _FUN_00548500@12 size=5
extern "C" bool __stdcall FUN_00548500(int, int, int) { return false; }

// FUNCTION: SpinTires.exe 0x00558d20 _FUN_00558d20@8 size=5
extern "C" int __stdcall FUN_00558d20(int, int) { return 0; }

// FUNCTION: SpinTires.exe 0x00558d30 _FUN_00558d30@8 size=5
extern "C" int __stdcall FUN_00558d30(int, int) { return 0; }

// FUNCTION: SpinTires.exe 0x0054d180 _FUN_0054d180@4 size=3
extern "C" void __stdcall FUN_0054d180(int) {}

// FUNCTION: SpinTires.exe 0x0054d190 _FUN_0054d190@4 size=3
extern "C" void __stdcall FUN_0054d190(int) {}

// ---------------------------------------------------------------------------
// LTCG custom-register blockers (NOT annotated; documented evidence only).
// Every entry below reads at least one of ECX/EDX/EAX before the first
// write to it (or keeps a live-in register as its output pointer), the
// signature of /GL + /LTCG custom calling conventions; several also carry
// the `leal (%esp), %esp` stack-alignment artifact. Two shapes dominate:
//
//   Block copy loops (src in ECX or [esp+4], end in EDX, dst in EAX,
//   count in ECX/EDX; caller-clean `ret` despite reading [esp+4]):
//     0x00545910 (dst=[esp+4], src=ECX, cnt=[esp+8], 16B elems)
//     0x00545960 (cnt=ECX, src=EDX, dst=[esp+4], 20B)
//     0x005459b0 (cnt=ECX, src=EDX, dst=[esp+4], 16B)
//     0x00545ea0 (src=ECX, end=EDX, dst=[esp+4], 20B)
//     0x00545fb0 (src=ECX, end=EDX, dst=[esp+4], 16B)
//     0x00547170 (src=[esp+4], end=EDX, dst=EAX, 20B)
//     0x00547240 (src=[esp+4], end=EDX, dst=EAX, 16B)
//     0x005476f0 (src=[esp+4], end=EDX, dst=EAX null-skip, 20B)
//     0x00547750 (src=[esp+4], end=EDX, dst=EAX null-skip, 16B)
//     0x00547c10 (backward: end=[esp+4], src=ECX, dst=EAX, 20B)
//     0x00547c70 (backward: end=[esp+4], src=ECX, dst=EAX, 16B)
//     0x00548050 (= 0x005476f0, 20B)
//     0x00548090 (= 0x00547750, 16B)
//     0x0054a480 (src=ECX, end=EDX, dst=[esp+4], 8B)
//     0x0054a580 (src=ECX, end=EDX, dst=[esp+4], 12B)
//     0x0054b010 (cnt=ECX, src=EDX, dst=[esp+4], 12B)
//     0x0054b100 (= 0x0054a480, 8B)
//     0x0054b1a0 (= 0x0054a580, 12B)
//     0x0054b2b0 (cnt=ECX, src=EDX, dst=[esp+4], 8B)
//     0x0054b410 (src=[esp+4], end=EDX, dst=EAX, 8B)
//     0x0054b450 (src=[esp+4], end=EDX, dst=EAX, 12B)
//     0x0054b710 (backward: end=[esp+4], src=ECX, dst=EAX, 8B)
//     0x0054b760 (backward: end=[esp+4], src=ECX, dst=EAX, 12B)
//     0x0054b850 (src=[esp+4], end=EDX, dst=EAX null-skip, 8B)
//     0x0054b880 (src=[esp+4], end=EDX, dst=EAX null-skip, 12B)
//     0x00557440 (src=ECX, end=EDX, dst=[esp+4], 12B)
//     0x005578d0 (src=ECX, end=EDX, dst=[esp+4], 24B)
//     0x00557970 (src=ECX, end=EDX, dst=[esp+4], 12B)
//     0x00557ae0 (cnt=ECX, src=EDX, dst=[esp+4], 24B)
//     0x00557b20 (cnt=ECX, src=EDX, dst=[esp+4], 12B)
//     0x00557e90 (src=[esp+4], end=EDX, dst=EAX, 24B)
//     0x00557ee0 (src=[esp+4], end=EDX, dst=EAX, 12B)
//     0x00558370 (backward: end=[esp+4], src=ECX, dst=EAX, 24B)
//     0x005583b0 (backward: end=[esp+4], src=ECX, dst=EAX, 12B)
//     0x00558590 (src=[esp+4], end=EDX, dst=EAX null-skip, 24B)
//     0x005585e0 (src=[esp+4], end=EDX, dst=EAX null-skip, 12B)
//     0x0055de40 (src=ECX, end=EDX, dst=[esp+4], 16B)
//     0x0055e340 (cnt=ECX, src=EDX, dst=[esp+4], 16B)
//     0x0055e8d0 (src=[esp+4], end=EDX, dst=EAX, 16B)
//     0x0055ebf0 (src=[esp+4], end=EDX, dst=EAX null-skip, 16B)
//     0x0055ee80 (backward: end=[esp+4], src=ECX, dst=EAX, 16B)
//     0x0055f030 (= 0x0055ebf0 shape, 16B)
//     0x0055f760 (src=[esp+4], end=EDX, dst=EAX, 8B)
//
//   x87 helpers with EAX live-in (dst pointer or vector operand in EAX):
//     0x00548480 (stores 0.0f at [eax+4..0x38], 1.0f on the 4x4 matrix
//                 diagonal [eax], [eax+0x14], [eax+0x28], [eax+0x3c])
//     0x0054c2d0 (negates 4 floats from [ecx] into [eax])
//     0x00551fd0 (stdcall(4): one float arg to [eax..0xc], zero at +0xc)
//     0x00551ff0 (stdcall(16): 4 float args to [eax..0xc])
//     0x00552040 (([eax+4]+[eax]+[eax+8]) / [0xc56d90])
//     0x005520f0 (zero float at [eax], [eax+4], [eax+8], [eax+0xc])
//     0x00552400 (stdcall(8): 2 float args to [eax], [eax+4])
//     0x00552410 (= 0x00552400)
//     0x00552470 (thiscall(4)+x87: (arg - [eax]) / [eax+4] scaled by
//                 .rdata doubles [0xc56da8], [0xc56d68], [0xc56d80])
//
// Byte-identical pairs listed with "=" are /OPT:ICF fold candidates; none
// are annotated anywhere, so no duplicate-VA conflicts exist.
//
// Second-pass coverage inventory (remaining unclaimed VAs in 0x0054..0x0055):
//   * 23 x 85B EH4 throw helpers (0x005414f0, 0x005418f0, 0x00541d10, ...):
//     raw fs:[0] scope-table immediates + compiler-generated unwind state;
//     FP/frame/EH convention wall documented in exe_c.cpp (85 x 85B family).
//   * 60 x 7B `push ecx; mov al,[esp+3]; pop ecx; ret` (0x00544620..0x00547..):
//     store-less-spill backend artifact documented in exe_b.cpp / exe_c.cpp.
//   * ~150 x 31..38B thiscall-shaped shims into LTCG copy helpers (e.g.
//     0x00544c90, 0x00544f30, 0x0054b1e0, 0x005574b0): the pushed 4-byte
//     reload of a `movb $0, (esp)` local plus ECX/EDX live-in callees are
//     LTCG-ABI wall; first differing instruction is the first argument push.
//   * 56 x 7B `mov [eax],0; ret`, 51 x 7B `mov (eax),eax; ret`, 40 x 7B
//     `mov 4(eax),eax; ret` and ~100 4..7B field getters: EAX live-in LTCG
//     accessors, out of scope for standard single-TU C++ ABIs.
//   * 3 x 59B/61B/62B and 4 x 91B fs:[0] EH4 wrappers (0x00546d50,
//     0x005479d0, 0x0055ece0, 0x005495d0, ...): EH4 scope-table immediates.
//   * Large 154..1123B template bodies: LTCG register-input callees and
//     FS:[0] EH scopes throughout; not reconstructible with standard ABIs.
// ---------------------------------------------------------------------------

// === WAVE 30 BEGIN ===
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" void __cdecl FUN_00597460(void* alloc, void* cont, int size);
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dst, unsigned dstSize, const void* src, unsigned srcSize);
// Wave 30 shared type/referent support (copied from the verified exe_a / exe_b strata).
extern "C" {
extern unsigned long g_TlsIdx_00CBA834;
extern u32 g_exe_00c9d034;
}
namespace w30_support {

struct TlsVtable28;
struct TlsObj28 {
    TlsVtable28* m_vt;
    void* Set(short arg);
    void Notify(void* p, u16 w);
};
struct TlsVtable28 {
    u8 m_pad00[4];
    void* (__thiscall TlsObj28::*m_set)(short);        // +0x04
    void (__thiscall TlsObj28::*m_notify)(void*, u16); // +0x08
};
DECOMP_OFFSET_ASSERT(TlsVtable28, m_set, 0x04);
DECOMP_OFFSET_ASSERT(TlsVtable28, m_notify, 0x08);
struct TlsContext28 {
    u8 m_pad00[0x2c];
    TlsObj28* m_obj; // +0x2c
};
DECOMP_OFFSET_ASSERT(TlsContext28, m_obj, 0x2c);
struct TlsVtbl4 {
    void* m_pad0;
    u8* (__stdcall *slot1)(u32 p);
};
DECOMP_OFFSET_ASSERT(TlsVtbl4, slot1, 4);
struct TlsHolder4 { TlsVtbl4* m_vt; };
struct TlsBlock4 { u8 m_pad00[0x2c]; TlsHolder4* m_holder; };
DECOMP_OFFSET_ASSERT(TlsBlock4, m_holder, 0x2c);

inline void NotifyTls28(void* p) {
    TlsContext28* ctx = (TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
inline void SetTls28(u32 p) {
    TlsBlock4* b = (TlsBlock4*)TlsGetValue(g_TlsIdx_00CBA834);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}
inline void FreeTlsFlag28(void* self) {
    TlsContext28* tb = (TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    TlsObj28* obj = tb->m_obj;
    (obj->*obj->m_vt->m_notify)(self, *(u16*)((char*)self + 4));
}

struct GlobalAlloc28 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p, u32 size);
};
struct GlobVec28 {
    u8* m_first; // +0x00
    int m_count; // +0x04
    u32 m_cap;   // +0x08
};
DECOMP_OFFSET_ASSERT(GlobVec28, m_count, 0x04);
DECOMP_OFFSET_ASSERT(GlobVec28, m_cap, 0x08);

template <u32 Scale>
inline void ReleaseGlob(GlobVec28* v) {
    v->m_count = 0;
    u32 cap = v->m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((GlobalAlloc28*)&g_exe_00c9d034)->Free(v->m_first, (cap & 0x3fffffffu) * Scale);
    }
    v->m_first = 0;
    v->m_cap = 0x80000000u;
}

} // namespace w30_support
using namespace w30_support;


// Wave 30 second-stratum allocator / table types.
extern "C" char g_w30_alloc_c9d034[];
extern "C" unsigned long g_w30_tls_cba834[];

struct W30_WAlloc2 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4(void* p, int bytes);
};
struct W30_WCont {
    void* m_data;    // +0x00
    int m_count;     // +0x04
    int m_flags;     // +0x08
};
DECOMP_OFFSET_ASSERT(W30_WCont, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_WCont, m_flags, 0x08);
inline void W30_ReleaseWCont(W30_WCont* self, u32 scale) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((W30_WAlloc2*)g_w30_alloc_c9d034)->m4(self->m_data, (self->m_flags & 0x3fffffff) * (int)scale);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}

struct W30_SBufAlloc {
    virtual void Pad0(); virtual void Pad1(); virtual void Pad2();
    virtual void* Alloc(int* bytes);         // +0x0c
    virtual void Free(void* ptr, u32 bytes); // +0x10
};
inline void W30_ReleaseSBuf(void* ptr, int unused, u32* size, u32 scale) {
    unused = 0;
    if ((*size & 0x80000000u) == 0) {
        ((W30_SBufAlloc*)g_w30_alloc_c9d034)->Free(ptr, (*size & 0x3fffffffu) * scale);
    }
    ptr = 0;
    *size = 0x80000000u;
}

struct W30_Alloc2 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* p, u32 size);
    virtual void Slot3();
    virtual void Deallocate(void* p, u32 size);
};
inline void W30_ReleaseRelVec(u32*& first, u32& count, u32& cap, u32 elem) {
    count = 0;
    u32 c = cap;
    if ((c & 0x80000000u) == 0) {
        ((W30_Alloc2*)g_w30_alloc_c9d034)->Deallocate(first, (c & 0x3fffffffu) * elem);
    }
    first = 0;
    cap = 0x80000000u;
}

struct W30_DeallocVtblThis {
    void* m_slot0; void* m_slot1; void* m_slot2; void* m_slot3;
    void (__thiscall* m_dealloc)(void* self, void* p, u32 bytes); // +0x10
};
inline void W30_ReleaseTaggedBuf(void*& data, int& size, u32& cap, void* alloc, u32 scale) {
    u32 c = cap;
    size = 0;
    if ((c & 0x80000000u) == 0) {
        W30_DeallocVtblThis* vt = *(W30_DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, data, (c & 0x3fffffffu) * scale);
    }
    data = 0;
    cap = 0x80000000u;
}

struct W30_ZeroArg { u32 x; };
struct W30_ReleaseTail { void Method(); };
namespace exe_q { struct TlsAllocHelper { void Alloc(void* p, u32 n); }; }
struct W30_ResAlloc {
    virtual void P0() {} virtual void P1() {} virtual void P2() {}
    virtual u32 Reserve(int* bytes) = 0; // +0x0c
};
struct W30_SResReq { u32 m_count; };
template<int Tag> struct W30_SReserve : W30_ResAlloc {
    u32 F(W30_SResReq* req) {
        int bytes = req->m_count * 4;
        u32 ret = Reserve(&bytes);
        req->m_count = bytes / 4;
        return ret;
    }
};

struct W30_VtFwd {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void slot(s32 a, s32 b);
};
template<int Scale>
struct W30_ScaleFwd {
    void Forward(s32 a, s32 b) { ((W30_VtFwd*)this)->slot(a, b * Scale); }
};

struct W30_DispInner;
struct W30_Dispatch28 {
    W30_DispInner* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
};
struct W30_DispInner {
    void* m_pad[4];
    void (__thiscall* m_fn)(void*, int, int);
};
DECOMP_OFFSET_ASSERT(W30_DispInner, m_fn, 0x10);

struct W30_Disp4506a0 {
    u8 m_pad00[0x0C];
    void* m_obj; // +0x0C
    void* m_fn;  // +0x10
    void invoke(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(W30_Disp4506a0, m_obj, 0x0C);
DECOMP_OFFSET_ASSERT(W30_Disp4506a0, m_fn, 0x10);

struct W30_AoSwap3 {
    s32 m_0, m_4, m_8;
    void Swap(W30_AoSwap3* other);
};
struct W30_Rec8 { int m_key; int m_value; };
struct W30_KeyList {
    W30_Rec8* m_data; // +0x00
    int m_pad04;
    int m_limit;      // +0x08
    int Next(int index) const;
};
DECOMP_OFFSET_ASSERT(W30_KeyList, m_limit, 0x08);

struct W30_TlsAlloc2 {
    u8 m_pad[8];
    u32 m_limit;  // +0x08
    u32 m_cur;    // +0x0C
    u8 m_pad2[4];
    u32 m_14;     // +0x14
};
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_cur, 0x0C);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_14, 0x14);


extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
template <u32 Unit>
inline int EnsureImpl(u32* cap, void* self, void* alloc, int n) {
    int c = (int)(*cap & 0x3fffffffu);
    if (c < n) {
        return FUN_005973d0(alloc, self, n, Unit);
    }
    return 0;
}
template <u32 Unit>
inline int EnsureDoubledImpl(u32* cap, void* self, void* alloc, int n) {
    int c = (int)(*cap & 0x3fffffffu);
    if (c < n) {
        int next = c * 2;
        if (n >= next) next = n;
        return FUN_005973d0(alloc, self, next, Unit);
    }
    return 0;
}


struct W30_AfAllocObj;
struct W30_AfAllocVtbl {
    u8 m_pad[0x10];
    void (W30_AfAllocObj::*m_dealloc)(void*, u32); // +0x10
};
DECOMP_OFFSET_ASSERT(W30_AfAllocVtbl, m_dealloc, 0x10);
struct W30_AfAllocObj {
    W30_AfAllocVtbl* m_vt;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Dealloc(void*, u32);
};
inline void W30_AfDealloc(void* p, u32 sz) {
    void (W30_AfAllocObj::*fn)(void*, u32) = ((W30_AfAllocVtbl*)*(void**)&g_exe_00c9d034)->m_dealloc;
    (((W30_AfAllocObj*)&g_exe_00c9d034)->*fn)(p, sz);
}
struct W30_AfTlsArena {
    u8 m_pad00[8];
    u32 m_limit; // +0x08
    u32 m_cur;   // +0x0c
    u32 m_end;   // +0x10
    u32 m_guard; // +0x14
};
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_limit, 8);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_guard, 0x14);

extern "C" char g_w30_alloc_c9d02c[];


namespace std {
template<class E> struct char_traits { typedef char char_type; };
template<class T> class allocator { typedef T value_type; };
template<class E, class T, class A> class basic_string {
public:
    __declspec(dllimport) ~basic_string();
};
}

// ---------------------------------------------------------------------------
// Wave 30 systematic twin harvest (verified 100% MATCH shape templates).
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_00544590();
// FUNCTION: SpinTires.exe 0x00543a60 _FUN_00543a60 size=5
// RELOC: 0x1 REL32 _FUN_00544590
extern "C" void FUN_00543a60(void) { FUN_00544590(); }

extern "C" void* __fastcall FUN_00544840(void*);
// FUNCTION: SpinTires.exe 0x00544180 @FUN_00544180@4 size=12
// RELOC: 0x4 REL32 @FUN_00544840@4
extern "C" void* __fastcall FUN_00544180(void* self) {
    FUN_00544840(self);
    return self;
}

extern "C" void* __fastcall FUN_00544b00(void*);
// FUNCTION: SpinTires.exe 0x00544530 @FUN_00544530@4 size=12
// RELOC: 0x4 REL32 @FUN_00544b00@4
extern "C" void* __fastcall FUN_00544530(void* self) {
    FUN_00544b00(self);
    return self;
}

// FUNCTION: SpinTires.exe 0x005458b0 @FUN_005458b0@24 size=49
extern "C" void* __fastcall FUN_005458b0(void*, void* dst, int, void* src, int, int end) {
    int n = (end - (int)src) >> 2;
    unsigned size = n * 4;
    void* r = (char*)dst + size;
    if ((unsigned)n > 0) {
        memmove_s(dst, size, src, size);
    }
    return r;
}

extern "C" void __cdecl FUN_0053e650();
// FUNCTION: SpinTires.exe 0x00546d90 _FUN_00546d90 size=5
// RELOC: 0x1 REL32 _FUN_0053e650
extern "C" void FUN_00546d90(void) { FUN_0053e650(); }

// FUNCTION: SpinTires.exe 0x00546e30 @FUN_00546e30@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_00546e30(std::basic_string<char, std::char_traits<char>, std::allocator<char> >* s) {
    s->~basic_string();
}

extern "C" void __cdecl FUN_0053e650();
// FUNCTION: SpinTires.exe 0x00547a10 _FUN_00547a10 size=5
// RELOC: 0x1 REL32 _FUN_0053e650
extern "C" void FUN_00547a10(void) { FUN_0053e650(); }

// FUNCTION: SpinTires.exe 0x00547ab0 @FUN_00547ab0@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_00547ab0(std::basic_string<char, std::char_traits<char>, std::allocator<char> >* s) {
    s->~basic_string();
}

struct CtorFast_005485d0 { void* __thiscall Init(u32 flags); };
extern "C" void __fastcall FUN_00ba6210(void*);
// FUNCTION: SpinTires.exe 0x005485d0 ?Init@CtorFast_005485d0@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_00ba6210@4
void* __thiscall CtorFast_005485d0::Init(u32 flags) {
    FUN_00ba6210(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorFast_00548640 { void* __thiscall Init(u32 flags); };
extern "C" void __fastcall FUN_00ba65c0(void*);
// FUNCTION: SpinTires.exe 0x00548640 ?Init@CtorFast_00548640@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_00ba65c0@4
void* __thiscall CtorFast_00548640::Init(u32 flags) {
    FUN_00ba65c0(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

extern "C" void* __fastcall FUN_0054a2a0(void*);
// FUNCTION: SpinTires.exe 0x0054a150 @FUN_0054a150@4 size=12
// RELOC: 0x4 REL32 @FUN_0054a2a0@4
extern "C" void* __fastcall FUN_0054a150(void* self) {
    FUN_0054a2a0(self);
    return self;
}

extern "C" void __cdecl FUN_0054a780();
// FUNCTION: SpinTires.exe 0x0054a2f0 _FUN_0054a2f0 size=5
// RELOC: 0x1 REL32 _FUN_0054a780
extern "C" void FUN_0054a2f0(void) { FUN_0054a780(); }

struct CtorFast_0054ba00 { void* __thiscall Init(u32 flags); };
extern "C" void __fastcall FUN_00a6a850(void*);
// FUNCTION: SpinTires.exe 0x0054ba00 ?Init@CtorFast_0054ba00@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_00a6a850@4
void* __thiscall CtorFast_0054ba00::Init(u32 flags) {
    FUN_00a6a850(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

extern "C" void* __fastcall FUN_0054cad0(void*);
// FUNCTION: SpinTires.exe 0x0054ca60 @FUN_0054ca60@4 size=12
// RELOC: 0x4 REL32 @FUN_0054cad0@4
extern "C" void* __fastcall FUN_0054ca60(void* self) {
    FUN_0054cad0(self);
    return self;
}

struct CtorStd_0054d260 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00a64e00(void*);
// FUNCTION: SpinTires.exe 0x0054d260 ?Init@CtorStd_0054d260@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00a64e00@4
void* __thiscall CtorStd_0054d260::Init(u32 flags) {
    FUN_00a64e00(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_0054d300 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00a64a80(void*);
// FUNCTION: SpinTires.exe 0x0054d300 ?Init@CtorStd_0054d300@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00a64a80@4
void* __thiscall CtorStd_0054d300::Init(u32 flags) {
    FUN_00a64a80(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0054d910 @FUN_0054d910@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_0054d910(std::basic_string<char, std::char_traits<char>, std::allocator<char> >* s) {
    s->~basic_string();
}

struct ExeStrD_0054e570 {
    u8 m_pad[12];
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_base;
    ~ExeStrD_0054e570();
};
DECOMP_OFFSET_ASSERT(ExeStrD_0054e570, m_base, 12);
// FUNCTION: SpinTires.exe 0x0054e570 ??1ExeStrD_0054e570@@QAE@XZ size=9
ExeStrD_0054e570::~ExeStrD_0054e570() {}

extern "C" int __fastcall FUN_0054f620(int);
// FUNCTION: SpinTires.exe 0x0054f130 _FUN_0054f130 size=10
// RELOC: 0x6 REL32 @FUN_0054f620@4
extern "C" int __cdecl FUN_0054f130() { return FUN_0054f620(1); }

struct ExeStrD_0054f480 {
    u8 m_pad[12];
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_base;
    ~ExeStrD_0054f480();
};
DECOMP_OFFSET_ASSERT(ExeStrD_0054f480, m_base, 12);
// FUNCTION: SpinTires.exe 0x0054f480 ??1ExeStrD_0054f480@@QAE@XZ size=9
ExeStrD_0054f480::~ExeStrD_0054f480() {}

struct ExeStrD_0054f6a0 {
    u8 m_pad[12];
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_base;
    ~ExeStrD_0054f6a0();
};
DECOMP_OFFSET_ASSERT(ExeStrD_0054f6a0, m_base, 12);
// FUNCTION: SpinTires.exe 0x0054f6a0 ??1ExeStrD_0054f6a0@@QAE@XZ size=9
ExeStrD_0054f6a0::~ExeStrD_0054f6a0() {}

extern "C" void __cdecl FUN_0054f790();
// FUNCTION: SpinTires.exe 0x0054f6b0 _FUN_0054f6b0 size=5
// RELOC: 0x1 REL32 _FUN_0054f790
extern "C" void FUN_0054f6b0(void) { FUN_0054f790(); }

extern "C" void __cdecl FUN_0054f880();
// FUNCTION: SpinTires.exe 0x0054f6c0 _FUN_0054f6c0 size=5
// RELOC: 0x1 REL32 _FUN_0054f880
extern "C" void FUN_0054f6c0(void) { FUN_0054f880(); }

struct CtorStd_005504b0 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00a63d00(void*);
// FUNCTION: SpinTires.exe 0x005504b0 ?Init@CtorStd_005504b0@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00a63d00@4
void* __thiscall CtorStd_005504b0::Init(u32 flags) {
    FUN_00a63d00(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_00550560 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00a63b40(void*);
// FUNCTION: SpinTires.exe 0x00550560 ?Init@CtorStd_00550560@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00a63b40@4
void* __thiscall CtorStd_00550560::Init(u32 flags) {
    FUN_00a63b40(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_00551c10 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00ba5550(void*);
// FUNCTION: SpinTires.exe 0x00551c10 ?Init@CtorStd_00551c10@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00ba5550@4
void* __thiscall CtorStd_00551c10::Init(u32 flags) {
    FUN_00ba5550(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_00551df0 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00551d80(void*);
// FUNCTION: SpinTires.exe 0x00551df0 ?Init@CtorStd_00551df0@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00551d80@4
void* __thiscall CtorStd_00551df0::Init(u32 flags) {
    FUN_00551d80(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_00551f70 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00a61ed0(void*);
// FUNCTION: SpinTires.exe 0x00551f70 ?Init@CtorStd_00551f70@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00a61ed0@4
void* __thiscall CtorStd_00551f70::Init(u32 flags) {
    FUN_00a61ed0(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_00552690 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00a5d1a0(void*);
// FUNCTION: SpinTires.exe 0x00552690 ?Init@CtorStd_00552690@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00a5d1a0@4
void* __thiscall CtorStd_00552690::Init(u32 flags) {
    FUN_00a5d1a0(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_00552dd0 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00552810(void*);
// FUNCTION: SpinTires.exe 0x00552dd0 ?Init@CtorStd_00552dd0@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00552810@4
void* __thiscall CtorStd_00552dd0::Init(u32 flags) {
    FUN_00552810(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_00552e40 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00a5f0a0(void*);
// FUNCTION: SpinTires.exe 0x00552e40 ?Init@CtorStd_00552e40@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00a5f0a0@4
void* __thiscall CtorStd_00552e40::Init(u32 flags) {
    FUN_00a5f0a0(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

extern "C" void* __fastcall FUN_00557050(void*);
// FUNCTION: SpinTires.exe 0x00556ef0 @FUN_00556ef0@4 size=12
// RELOC: 0x4 REL32 @FUN_00557050@4
extern "C" void* __fastcall FUN_00556ef0(void* self) {
    FUN_00557050(self);
    return self;
}

extern "C" void* __fastcall FUN_005570a0(void*);
// FUNCTION: SpinTires.exe 0x00556f50 @FUN_00556f50@4 size=12
// RELOC: 0x4 REL32 @FUN_005570a0@4
extern "C" void* __fastcall FUN_00556f50(void* self) {
    FUN_005570a0(self);
    return self;
}

struct CtorStd_005592f0 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00a5cd00(void*);
// FUNCTION: SpinTires.exe 0x005592f0 ?Init@CtorStd_005592f0@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00a5cd00@4
void* __thiscall CtorStd_005592f0::Init(u32 flags) {
    FUN_00a5cd00(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

extern "C" void __cdecl FUN_005593e0(void*);
// FUNCTION: SpinTires.exe 0x00559390 @FUN_00559390@4 size=8
extern "C" void __fastcall FUN_00559390(void* self) {
    FUN_005593e0(self);
}

extern "C" void __cdecl FUN_00559e70();
// FUNCTION: SpinTires.exe 0x00559ee0 _FUN_00559ee0 size=5
// RELOC: 0x1 REL32 _FUN_00559e70
extern "C" void FUN_00559ee0(void) { FUN_00559e70(); }

struct CtorStd_00559f00 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00a5c290(void*);
// FUNCTION: SpinTires.exe 0x00559f00 ?Init@CtorStd_00559f00@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00a5c290@4
void* __thiscall CtorStd_00559f00::Init(u32 flags) {
    FUN_00a5c290(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorFast_0055aae0 { void* __thiscall Init(u32 flags); };
extern "C" void __fastcall FUN_00a5a4b0(void*);
// FUNCTION: SpinTires.exe 0x0055aae0 ?Init@CtorFast_0055aae0@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_00a5a4b0@4
void* __thiscall CtorFast_0055aae0::Init(u32 flags) {
    FUN_00a5a4b0(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_0055ab20 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00a5a5c0(void*);
// FUNCTION: SpinTires.exe 0x0055ab20 ?Init@CtorStd_0055ab20@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00a5a5c0@4
void* __thiscall CtorStd_0055ab20::Init(u32 flags) {
    FUN_00a5a5c0(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorFast_0055ab40 { void* __thiscall Init(u32 flags); };
extern "C" void __fastcall FUN_00a5aba0(void*);
// FUNCTION: SpinTires.exe 0x0055ab40 ?Init@CtorFast_0055ab40@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_00a5aba0@4
void* __thiscall CtorFast_0055ab40::Init(u32 flags) {
    FUN_00a5aba0(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

extern "C" void* __fastcall FUN_0055d610(void*);
// FUNCTION: SpinTires.exe 0x0055d310 @FUN_0055d310@4 size=12
// RELOC: 0x4 REL32 @FUN_0055d610@4
extern "C" void* __fastcall FUN_0055d310(void* self) {
    FUN_0055d610(self);
    return self;
}

extern "C" void __cdecl FUN_0055b110();
// FUNCTION: SpinTires.exe 0x0055e830 _FUN_0055e830 size=5
// RELOC: 0x1 REL32 _FUN_0055b110
extern "C" void FUN_0055e830(void) { FUN_0055b110(); }

extern "C" void __cdecl FUN_0055b110();
// FUNCTION: SpinTires.exe 0x0055ee00 _FUN_0055ee00 size=5
// RELOC: 0x1 REL32 _FUN_0055b110
extern "C" void FUN_0055ee00(void) { FUN_0055b110(); }

struct CtorStd_0055f790 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00a57e00(void*);
// FUNCTION: SpinTires.exe 0x0055f790 ?Init@CtorStd_0055f790@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00a57e00@4
void* __thiscall CtorStd_0055f790::Init(u32 flags) {
    FUN_00a57e00(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_0055f7b0 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00a57cc0(void*);
// FUNCTION: SpinTires.exe 0x0055f7b0 ?Init@CtorStd_0055f7b0@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00a57cc0@4
void* __thiscall CtorStd_0055f7b0::Init(u32 flags) {
    FUN_00a57cc0(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

extern "C" void __cdecl FUN_0055fbf0();
// FUNCTION: SpinTires.exe 0x0055f850 _FUN_0055f850 size=5
// RELOC: 0x1 REL32 _FUN_0055fbf0
extern "C" void FUN_0055f850(void) { FUN_0055fbf0(); }

// === WAVE 30 END ===

// === WAVE 31 EXACT-TWIN HARVEST (exe_k) ===
namespace w31_k {
struct AoRec4 { u32 m_0; u32 m_4; u32 m_8; u32 m_c; };
struct AoPushRec4A_00544bf0 {
    void* m_data; s32 m_count; u32 m_cap;
    void Push(void* buf, const AoRec4* src);
};
} // namespace w31_k

// FUNCTION: SpinTires.exe 0x00544bf0 ?Push@AoPushRec4A_00544bf0@w31_k@@QAEXPAXPBUAoRec4@2@@Z size=73
// RELOC: 0x19 REL32 _FUN_00597460
void w31_k::AoPushRec4A_00544bf0::Push(void* buf, const AoRec4* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460(buf, this, 16);
    }
    AoRec4* slot = (AoRec4*)((char*)m_data + m_count * sizeof(AoRec4));
    slot->m_0 = src->m_0; slot->m_4 = src->m_4;
    slot->m_8 = src->m_8; slot->m_c = src->m_c;
    ++m_count;
}

// ===========================================================================
// Wave 39 exact-twin harvest: overflow-checked vector allocators
// (exe_w38::AllocChecked<Stride, Tag>::Alloc from exe/exe_w38_misc.h).
// ===========================================================================
#include "exe/exe_w38_misc.h"

// FUNCTION: SpinTires.exe 0x00544f70 ?Alloc@?$AllocChecked@$0BE@$0EIB@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<20, 1153>;
// FUNCTION: SpinTires.exe 0x005450a0 ?Alloc@?$AllocChecked@$0BA@$0EIC@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 1154>;
// FUNCTION: SpinTires.exe 0x00545190 ?Alloc@?$AllocChecked@$0GE@$0EID@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<100, 1155>;
// FUNCTION: SpinTires.exe 0x00545290 ?Alloc@?$AllocChecked@$0EA@$0EIE@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<64, 1156>;
// FUNCTION: SpinTires.exe 0x00545300 ?Alloc@?$AllocChecked@$03$0EIF@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1157>;
// FUNCTION: SpinTires.exe 0x005453f0 ?Alloc@?$AllocChecked@$03$0EIG@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1158>;
// FUNCTION: SpinTires.exe 0x005454e0 ?Alloc@?$AllocChecked@$03$0EIH@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1159>;
// FUNCTION: SpinTires.exe 0x005455f0 ?Alloc@?$AllocChecked@$0GM@$0EII@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<108, 1160>;
// FUNCTION: SpinTires.exe 0x0054a500 ?Alloc@?$AllocChecked@$07$0EIJ@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 1161>;
// FUNCTION: SpinTires.exe 0x0054a5f0 ?Alloc@?$AllocChecked@$0M@$0EIK@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<12, 1162>;
// FUNCTION: SpinTires.exe 0x0054a660 ?Alloc@?$AllocChecked@$03$0EIL@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1163>;
// FUNCTION: SpinTires.exe 0x0054cbf0 ?Alloc@?$AllocChecked@$0BI@$0EIM@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 1164>;
// FUNCTION: SpinTires.exe 0x0054f4c0 ?Alloc@?$AllocChecked@$03$0EIN@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1165>;
// FUNCTION: SpinTires.exe 0x0054f5b0 ?Alloc@?$AllocChecked@$03$0EIO@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1166>;
// FUNCTION: SpinTires.exe 0x0054f620 ?Alloc@?$AllocChecked@$0DA@$0EIP@@exe_w38@@SIPAXI@Z size=79
template struct exe_w38::AllocChecked<48, 1167>;
// FUNCTION: SpinTires.exe 0x00550b00 ?Alloc@?$AllocChecked@$03$0EJA@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1168>;
// FUNCTION: SpinTires.exe 0x00554510 ?Alloc@?$AllocChecked@$03$0EJB@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1169>;
// FUNCTION: SpinTires.exe 0x005545f0 ?Alloc@?$AllocChecked@$03$0EJC@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1170>;
// FUNCTION: SpinTires.exe 0x005572b0 ?Alloc@?$AllocChecked@$0BI@$0EJD@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 1171>;
// FUNCTION: SpinTires.exe 0x00557340 ?Alloc@?$AllocChecked@$0M@$0EJE@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<12, 1172>;
// FUNCTION: SpinTires.exe 0x00557580 ?Alloc@?$AllocChecked@$0DM@$0EJF@@exe_w38@@SIPAXI@Z size=84
template struct exe_w38::AllocChecked<60, 1173>;
// FUNCTION: SpinTires.exe 0x00559b90 ?Alloc@?$AllocChecked@$03$0EJG@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1174>;
// FUNCTION: SpinTires.exe 0x0055a7c0 ?Alloc@?$AllocChecked@$03$0EJH@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1175>;
// FUNCTION: SpinTires.exe 0x0055d990 ?Alloc@?$AllocChecked@$0BM@$0EJI@@exe_w38@@SIPAXI@Z size=86
template struct exe_w38::AllocChecked<28, 1176>;
// FUNCTION: SpinTires.exe 0x0055dba0 ?Alloc@?$AllocChecked@$0DA@$0EJJ@@exe_w38@@SIPAXI@Z size=79
template struct exe_w38::AllocChecked<48, 1177>;
// FUNCTION: SpinTires.exe 0x0055dc60 ?Alloc@?$AllocChecked@$0BA@$0EJK@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 1178>;
// FUNCTION: SpinTires.exe 0x0055dd40 ?Alloc@?$AllocChecked@$0EA@$0EJL@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<64, 1179>;

// ===========================================================================
// Wave 40: purecall-guard twins (0x00be9ed0/0x00be9f10 [100%, 37 B]) and
// 16-byte record copy loop (dst read hoisted before src).
// ===========================================================================
extern "C" s32 g_EK_CB5A94;       // 0x00cb5a94
extern "C" s32 g_EK_CB5B04;       // 0x00cb5b04
extern "C" s32 g_EK_VtC532F4;     // 0x00c532f4
extern "C" void __cdecl FUN_00a92530(s32** slot);
extern "C" void __cdecl FUN_0051a590();

#define W40K_PURECALL_BODY(G, VT) \
    s32* slot = 0;               \
    (G) = (s32)&(VT);            \
    slot = (s32*)&(G);           \
    FUN_00a92530(&slot);         \
    FUN_0051a590();

// FUNCTION: SpinTires.exe 0x00550530 _FUN_00550530 size=37
// RELOC: 0x7 DIR32 _g_EK_CB5A94
// RELOC: 0xb DIR32 _g_EK_VtC532F4
// RELOC: 0x13 DIR32 _g_EK_CB5A94
// RELOC: 0x18 REL32 _FUN_00a92530
// RELOC: 0x1d REL32 _FUN_0051a590
extern "C" void __cdecl FUN_00550530() { W40K_PURECALL_BODY(g_EK_CB5A94, g_EK_VtC532F4) }

// FUNCTION: SpinTires.exe 0x00551e70 _FUN_00551e70 size=37
// RELOC: 0x7 DIR32 _g_EK_CB5B04
// RELOC: 0xb DIR32 _g_EK_VtC532F4
// RELOC: 0x13 DIR32 _g_EK_CB5B04
// RELOC: 0x18 REL32 _FUN_00a92530
// RELOC: 0x1d REL32 _FUN_0051a590
extern "C" void __cdecl FUN_00551e70() { W40K_PURECALL_BODY(g_EK_CB5B04, g_EK_VtC532F4) }
#undef W40K_PURECALL_BODY

// FUNCTION: SpinTires.exe 0x00545910 ??$Copy16N@$0A@@exe_k@@YAXPAXHPBX@Z size=49
namespace exe_k {
template <int Tag> void __cdecl Copy16N(void* dst, int count, const void* src) {
    for (int i = 0; i < count; ++i) {
        ((u32*)dst)[0] = ((const u32*)src)[0];
        ((u32*)dst)[1] = ((const u32*)src)[1];
        ((u32*)dst)[2] = ((const u32*)src)[2];
        ((u32*)dst)[3] = ((const u32*)src)[3];
        dst = (u8*)dst + 16;
    }
}
template void __cdecl Copy16N<0>(void*, int, const void*);
}

// Wave 40 blocked near-match: 0x00545910 (49 B) reaches 99.4% MATCH (same
// residue as 0x005d2e40 in exe_o [99.4%]); first diff at 0x08 target
// `mov eax,[esp+4]; mov ecx,[esp+0xc]` (dst before src) vs base
// `mov ecx,[esp+0xc]; mov eax,[esp+4]` (C2 load-order wall).
