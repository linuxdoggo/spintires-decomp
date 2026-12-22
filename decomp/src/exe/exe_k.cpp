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
// ---------------------------------------------------------------------------
