#include "exe/exe_l.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00560000..0x0057ffff clean ABI leaves (unit exe/exe_l).
// Data references pinned with explicit // RELOC: lines (exe has no .reloc).
// ---------------------------------------------------------------------------

// Global pointer at 0x00ccc700 whose first byte is read (0x00567de0).
extern "C" u8* g_exe_00ccc700;   // SpinTires.exe 0x00ccc700

// Global 3 x s32 record zeroed and returned by 0x00563200 (0x00ccefa4..ac).
extern "C" u32 g_exe_00ccefa4[3];   // SpinTires.exe 0x00ccefa4

// Vtable-like pointer stored into the object initialized at 0x0056b0e0.
extern "C" u32 g_exe_00c4fb48;   // SpinTires.exe 0x00c4fb48

// Global 8-byte-stride row table written by 0x0057b810 (0x00cb9b14).
extern "C" exe_l::RowL g_exe_00cb9b14[];   // SpinTires.exe 0x00cb9b14

// Vtable-like pointer stored by VtL::init (0x00568f10).
extern "C" u32 g_exe_00c56d28;   // SpinTires.exe 0x00c56d28

namespace exe_l {

// ---------------------------------------------------------------------------
// Zero-flag tests.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005610d0 ?isZero@Flag18A@exe_l@@QBE_NXZ size=9
bool Flag18A::isZero() const {
    return m_flag == 0;
}

// FUNCTION: SpinTires.exe 0x00561430 ?isZero@Flag18B@exe_l@@QBE_NXZ size=9
bool Flag18B::isZero() const {
    return m_flag == 0;
}

// FUNCTION: SpinTires.exe 0x00571a70 ?isZero@Flag1cA@exe_l@@QBE_NXZ size=9
bool Flag1cA::isZero() const {
    return m_flag == 0;
}

// FUNCTION: SpinTires.exe 0x00571e30 ?isZero@Flag1cB@exe_l@@QBE_NXZ size=9
bool Flag1cB::isZero() const {
    return m_flag == 0;
}

// ---------------------------------------------------------------------------
// Take-and-clear pointer accessor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00568f60 ?take@SlotTake@exe_l@@QAEPAXXZ size=9
void* SlotTake::take() {
    void* p = m_ptr;
    m_ptr = 0;
    return p;
}

// ---------------------------------------------------------------------------
// Array size / emptiness accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0056b6f0 ?size@Arr8L@exe_l@@QBEHXZ size=10
int Arr8L::size() const {
    return (m_last - m_first) >> 3;
}

// FUNCTION: SpinTires.exe 0x00571bb0 ?isEmpty@Arr4L@exe_l@@QBEHXZ size=15
int Arr4L::isEmpty() const {
    return ((m_last - m_first) & 0xfffffffc) == 0;
}

// ---------------------------------------------------------------------------
// Refcount releases (see the LTCG residue note on each function).
// ---------------------------------------------------------------------------

// Residue: target `add eax, 0xffffffff` vs base `sub eax, 0x1` (register/schedule).
// FUNCTION: SpinTires.exe 0x00571aa0 ?release@RefL1@exe_l@@QAEXXZ size=23
// LTCG isel residue (92.5%, same as exe/exe_c RefA/RefB::release): the target
// decrements with `add eax, 0xffffffff` where every single-TU spelling emits
// `sub eax, 1` / `dec eax`. Whole-program-backend trait (136 sites exe-wide).
void RefL1::release() {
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

// Residue: target `add eax, 0xffffffff` vs base `sub eax, 0x1` (register/schedule).
// FUNCTION: SpinTires.exe 0x00571f00 ?release@RefL2@exe_l@@QAEXXZ size=23
// (Same LTCG `add eax,-1` vs `sub eax,1` residue as RefL1::release above.)
void RefL2::release() {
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

// ---------------------------------------------------------------------------
// Linear search over the s32 element array at +0x00 bounded by the count at
// +0x04. Three identical copies (0x005634d0 / 0x00568450 / 0x00568490 -
// /OPT:ICF folded in the original link).
//
// LTCG guard residue: the target keeps THREE failing guards on the same
// count value (`test eax,eax; jle`, `mov edx,eax; test edx,edx; jle`,
// `cmp eax,edx; jg`) - i.e. the original whole-program build inlined a
// checked helper whose redundant bounds checks survived. Single-TU MSVC
// folds the provably-dead pair; see the per-function diff notes below.
// ---------------------------------------------------------------------------

// Residue: target `mov eax, [ecx+0x4]` vs base `mov edx, [ecx+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x005634d0 ?find@TableA@exe_l@@QBEHPBH@Z size=57
int TableA::find(const s32* key) const {
    int n = m_count;
    if (n < 1) {
        return -1;
    }
    const s32* p = &m_arr;
    s32 k = *key;
    for (int i = 0; i < n; ++i) {
        if (p[i] == k) {
            return i;
        }
    }
    return -1;
}

// Residue: target `mov eax, [ecx+0x4]` vs base `mov edx, [ecx+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00568450 ?find@TableB@exe_l@@QBEHPBH@Z size=57
int TableB::find(const s32* key) const {
    int n = m_count;
    if (n < 1) {
        return -1;
    }
    const s32* p = &m_arr;
    s32 k = *key;
    for (int i = 0; i < n; ++i) {
        if (p[i] == k) {
            return i;
        }
    }
    return -1;
}

// Residue: target `mov eax, [ecx+0x4]` vs base `mov edx, [ecx+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00568490 ?find@TableC@exe_l@@QBEHPBH@Z size=57
int TableC::find(const s32* key) const {
    int n = m_count;
    if (n < 1) {
        return -1;
    }
    const s32* p = &m_arr;
    s32 k = *key;
    for (int i = 0; i < n; ++i) {
        if (p[i] == k) {
            return i;
        }
    }
    return -1;
}

} // namespace exe_l

// ---------------------------------------------------------------------------
// COM-style unimplemented methods: `mov eax, 0x80004001; ret N`.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00562e70 _FUN_00562e70@12 size=8
extern "C" int __stdcall FUN_00562e70(int, int, int) {
    return 0x80004001;
}

// FUNCTION: SpinTires.exe 0x00562e80 _FUN_00562e80@52 size=8
extern "C" int __stdcall FUN_00562e80(int, int, int, int, int, int, int,
                                      int, int, int, int, int, int) {
    return 0x80004001;
}

// FUNCTION: SpinTires.exe 0x00562e90 _FUN_00562e90@16 size=8
extern "C" int __stdcall FUN_00562e90(int, int, int, int) {
    return 0x80004001;
}

// FUNCTION: SpinTires.exe 0x00562ea0 _FUN_00562ea0@16 size=8
extern "C" int __stdcall FUN_00562ea0(int, int, int, int) {
    return 0x80004001;
}

// FUNCTION: SpinTires.exe 0x00562eb0 _FUN_00562eb0@4 size=8
extern "C" int __stdcall FUN_00562eb0(int) {
    return 0x80004001;
}

// ---------------------------------------------------------------------------
// Global helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00567de0 _FUN_00567de0 size=8
// RELOC: 0x1 DIR32 _g_exe_00ccc700
extern "C" u8 __cdecl FUN_00567de0(void) {
    return *g_exe_00ccc700;
}

// FUNCTION: SpinTires.exe 0x00563200 _FUN_00563200 size=23
// RELOC: 0x3 DIR32 _g_exe_00ccefa4 addend=0
// RELOC: 0x8 DIR32 _g_exe_00ccefa4 addend=4
// RELOC: 0xd DIR32 _g_exe_00ccefa4 addend=8
// RELOC: 0x12 DIR32 _g_exe_00ccefa4
extern "C" u32* __cdecl FUN_00563200(void) {
    g_exe_00ccefa4[0] = 0;
    g_exe_00ccefa4[1] = 0;
    g_exe_00ccefa4[2] = 0;
    return g_exe_00ccefa4;
}

// ---------------------------------------------------------------------------
// Byte-swap helpers (no `bswap` instruction in the target: manual shifts).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00569680 @FUN_00569680@4 size=19
extern "C" u16 __fastcall FUN_00569680(u16 v) {
    return (u16)(((v & 0xff) << 8) | (v >> 8));
}

// FUNCTION: SpinTires.exe 0x005696a0 @FUN_005696a0@4 size=36
extern "C" u32 __fastcall FUN_005696a0(u32 v) {
    return (((v & 0xff00) | (v << 16)) << 8)
         | (((v & 0xff0000) | (v >> 16)) >> 8);
}

// ---------------------------------------------------------------------------
// Pair arithmetic: hi(b) - hi(a) - lo(a) + lo(b) over the (lo +0x00,
// hi +0x08) record layout.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00577df0 @FUN_00577df0@8 size=11
extern "C" s32 __fastcall FUN_00577df0(const exe_l::PairL* a,
                                       const exe_l::PairL* b) {
    return b->m_hi - a->m_hi - a->m_lo + b->m_lo;
}

// ---------------------------------------------------------------------------
// 12-byte record fill: {edx, 1, ecx - edx} written through the hidden
// struct-return slot.
// ---------------------------------------------------------------------------

// Residue: target `ret` vs base `ret 0x4` (LTCG-ABI).
// FUNCTION: SpinTires.exe 0x0056b070 @FUN_0056b070@8 size=16
extern "C" exe_l::RetB70 __fastcall FUN_0056b070(s32 a, s32 b) {
    exe_l::RetB70 r;
    r.m_b = b;
    r.m_flag = 1;
    r.m_diff = a - b;
    return r;
}

// ---------------------------------------------------------------------------
// 12-byte object init: stores the 0x00c4fb48 descriptor pointer, then
// zeroes the byte at +0x04 and the dword at +0x08.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0056b0e0 @FUN_0056b0e0@4 size=17
// RELOC: 0x6 DIR32 _g_exe_00c4fb48
extern "C" exe_l::ObjE0* __fastcall FUN_0056b0e0(exe_l::ObjE0* p) {
    p->m_vt = &g_exe_00c4fb48;
    p->m_flag = 0;
    p->m_x = 0;
    return p;
}

// ---------------------------------------------------------------------------
// /Od-style EBP-frame accessor (0x0057b810): copies of the argument live in
// stack locals, the offset at +0x3c is re-read for each sub-record and the
// two row fields are pushed into the global 8-byte-stride table. All the
// redundant reloads only reproduce with optimizations fully disabled for
// this function, so it is isolated in a #pragma optimize("", off) region.
// Residual (99.7%): only the [ebp-X] slot numbers of the three locals differ
// (target -4/-8/-0xc vs -0xc/-4/-8); same instructions, same frame size.
// ---------------------------------------------------------------------------

#pragma optimize("", off)

// Residue: target `mov [ebp-0x4], eax` vs base `mov [ebp-0xc], eax` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x0057b810 _FUN_0057b810 size=80
// RELOC: 0x38 DIR32 _g_exe_00cb9b14 addend=0
// RELOC: 0x48 DIR32 _g_exe_00cb9b14 addend=4
extern "C" void __cdecl FUN_0057b810(const exe_l::Owner810* v, s32 idx) {
    const exe_l::Owner810* t1 = v;
    const u8* t2 = (const u8*)v + t1->m_off + 4;
    const u8* t3 = (const u8*)v + t1->m_off + 0x18;
    g_exe_00cb9b14[idx].m_a = *(const s32*)(t3 + 0x40);
    g_exe_00cb9b14[idx].m_b = *(const s32*)(t2 + 4);
}

// Refresh one row of the global table: if the second sub-record's +0x40
// field is set, compare/update against it; otherwise compare the first
// sub-record's +0x04 field against the row's second word. Returns true when
// the row changed. /Od body like its 80 B sibling above.
// FUNCTION: SpinTires.exe 0x0057b860 _FUN_0057b860 size=169
// RELOC: 0x41 DIR32 _g_exe_00cb9b14 addend=0
// RELOC: 0x53 DIR32 _g_exe_00cb9b14 addend=0
// RELOC: 0x63 DIR32 _g_exe_00cb9b14 addend=4
// RELOC: 0x79 DIR32 _g_exe_00cb9b14 addend=4
// RELOC: 0x8b DIR32 _g_exe_00cb9b14 addend=0
// RELOC: 0x9b DIR32 _g_exe_00cb9b14 addend=4
extern "C" bool __cdecl FUN_0057b860(exe_l::Owner810* v, int idx) {
    const exe_l::Owner810* t1 = v;
    const u8* t2 = (const u8*)v + t1->m_off + 4;
    const u8* t3 = (const u8*)v + t1->m_off + 0x18;
    if (*(const s32*)(t3 + 0x40) != 0) {
        if (*(const s32*)(t3 + 0x40) == g_exe_00cb9b14[idx].m_a) {
            return false;
        }
        g_exe_00cb9b14[idx].m_a = *(const s32*)(t3 + 0x40);
        g_exe_00cb9b14[idx].m_b = *(const s32*)(t2 + 4);
        return true;
    }
    if (*(const s32*)(t2 + 4) == g_exe_00cb9b14[idx].m_b) {
        return false;
    }
    g_exe_00cb9b14[idx].m_a = *(const s32*)(t3 + 0x40);
    g_exe_00cb9b14[idx].m_b = *(const s32*)(t2 + 4);
    return true;
}

#pragma optimize("", on)

// ---------------------------------------------------------------------------
// LTCG custom-register blockers (NOT annotated; documented evidence only).
// Each function takes inputs in registers that no standard C++ calling
// convention provides (read before the first write):
//   0x005695a0  eax=node, edx=list: intrusive-list push-back
//               (mov [edx+0x1c]/[ecx+0xc] rings via eax+edx live-in), 27 B
//   0x005695c0  eax=node, edx=list: same shape with prev-link fixup, 35 B
//   0x005695f0  eax=node, edx=list: cross-ring relink with tail case, 30 B
//   0x00569610  eax=node, edx=list: push-front with head fixup, 45 B
//   0x00569880  dl=flags, edi=minlen: string-length classifier
//               (`testb $0x20,%dl` and `cmpl %edi,%eax` read dl/edi
//               before any write), 66 B
//   0x0056bd60  ecx=handle, [esp+4]=mode with caller-clean `ret` (a real
//               __fastcall would clean its stack arg with `ret 4`, a
//               __thiscall likewise; plain `ret` + stack arg + ecx input
//               is a custom LTCG convention), 22 B
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Byte-field accessors (thiscall).
// ---------------------------------------------------------------------------

namespace exe_l {

// FUNCTION: SpinTires.exe 0x00562b90 ?get@Byte3cPair@exe_l@@QBEEXZ size=4
u8 Byte3cPair::get() const {
    return m_val;
}

// FUNCTION: SpinTires.exe 0x00562b80 ?set@Byte3cPair@exe_l@@QAEXE@Z size=10
void Byte3cPair::set(u8 v) {
    m_val = v;
}

// FUNCTION: SpinTires.exe 0x00562bb0 ?get@Byte04Pair@exe_l@@QBEEXZ size=4
u8 Byte04Pair::get() const {
    return m_val;
}

// FUNCTION: SpinTires.exe 0x00562ba0 ?set@Byte04Pair@exe_l@@QAEXE@Z size=10
void Byte04Pair::set(u8 v) {
    m_val = v;
}

// FUNCTION: SpinTires.exe 0x00562d80 ?get@Byte50@exe_l@@QBEEXZ size=4
u8 Byte50::get() const {
    return m_val;
}

// ---------------------------------------------------------------------------
// Flag setters (thiscall).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00562b10 ?set1@Flag06@exe_l@@QAEXXZ size=5
void Flag06::set1() {
    m_flag = 1;
}

// FUNCTION: SpinTires.exe 0x00562b20 ?set0@Flag06@exe_l@@QAEXXZ size=5
void Flag06::set0() {
    m_flag = 0;
}

// FUNCTION: SpinTires.exe 0x00562b30 ?set1@Flag05@exe_l@@QAEXXZ size=5
void Flag05::set1() {
    m_flag = 1;
}

// FUNCTION: SpinTires.exe 0x00562b40 ?set0@Flag05@exe_l@@QAEXXZ size=5
void Flag05::set0() {
    m_flag = 0;
}

// ---------------------------------------------------------------------------
// Two-byte-flag predicates (identical bodies, /OPT:ICF folded).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00562c70 ?valid@BoolPairA@exe_l@@QBE_NXZ size=21
bool BoolPairA::valid() const {
    return m_flag4 != 0 && m_flag3c != 0;
}

// FUNCTION: SpinTires.exe 0x00562db0 ?valid@BoolPairB@exe_l@@QBE_NXZ size=21
bool BoolPairB::valid() const {
    return m_flag4 != 0 && m_flag3c != 0;
}

// FUNCTION: SpinTires.exe 0x00562df0 ?valid@BoolPairC@exe_l@@QBE_NXZ size=21
bool BoolPairC::valid() const {
    return m_flag4 != 0 && m_flag3c != 0;
}

// FUNCTION: SpinTires.exe 0x00562e20 ?valid@BoolPairD@exe_l@@QBE_NXZ size=21
bool BoolPairD::valid() const {
    return m_flag4 != 0 && m_flag3c != 0;
}

// FUNCTION: SpinTires.exe 0x00562ee0 ?valid@BoolPairE@exe_l@@QBE_NXZ size=21
bool BoolPairE::valid() const {
    return m_flag4 != 0 && m_flag3c != 0;
}

// ---------------------------------------------------------------------------
// Span accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00562f10 ?delta@Span08@exe_l@@QBEHXZ size=6
int Span08::delta() const {
    return m_b - m_a;
}

// FUNCTION: SpinTires.exe 0x00576180 ?sum@Span08@exe_l@@QBEHXZ size=6
int Span08::sum() const {
    return m_b + m_a;
}

// FUNCTION: SpinTires.exe 0x00562f20 ?delta@Span4c@exe_l@@QBEHXZ size=7
int Span4c::delta() const {
    return m_b - m_a;
}

// ---------------------------------------------------------------------------
// Wide field setter.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00562f00 ?set@Wide134@exe_l@@QAEXI@Z size=13
void Wide134::set(u32 v) {
    m_val = v;
}

// ---------------------------------------------------------------------------
// Vtable store.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00568f10 ?init@VtL@exe_l@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_exe_00c56d28
void VtL::init() {
    m_vt = &g_exe_00c56d28;
}

} // namespace exe_l

// ---------------------------------------------------------------------------
// Constant-return limit getters (6 B: `mov eax, imm32; ret`).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00560230 _FUN_00560230 size=6
extern "C" int __cdecl FUN_00560230(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00560540 _FUN_00560540 size=6
extern "C" int __cdecl FUN_00560540(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00560790 _FUN_00560790 size=6
extern "C" int __cdecl FUN_00560790(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005607a0 _FUN_005607a0 size=6
extern "C" int __cdecl FUN_005607a0(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00562480 _FUN_00562480 size=6
extern "C" int __cdecl FUN_00562480(void) {
    return 0x1fffffff;
}

// FUNCTION: SpinTires.exe 0x00562510 _FUN_00562510 size=6
extern "C" int __cdecl FUN_00562510(void) {
    return 0x0ccccccc;
}

// FUNCTION: SpinTires.exe 0x00562590 _FUN_00562590 size=6
extern "C" int __cdecl FUN_00562590(void) {
    return 0x1fffffff;
}

// FUNCTION: SpinTires.exe 0x005626c0 _FUN_005626c0 size=6
extern "C" int __cdecl FUN_005626c0(void) {
    return 0x0ccccccc;
}

// FUNCTION: SpinTires.exe 0x00562700 _FUN_00562700 size=6
extern "C" int __cdecl FUN_00562700(void) {
    return 0x0ccccccc;
}

// FUNCTION: SpinTires.exe 0x00572720 _FUN_00572720 size=6
extern "C" int __cdecl FUN_00572720(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00572a50 _FUN_00572a50 size=6
extern "C" int __cdecl FUN_00572a50(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00572da0 _FUN_00572da0 size=6
extern "C" int __cdecl FUN_00572da0(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00572e30 _FUN_00572e30 size=6
extern "C" int __cdecl FUN_00572e30(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00572e60 _FUN_00572e60 size=6
extern "C" int __cdecl FUN_00572e60(void) {
    return 0x3fffffff;
}

// ---------------------------------------------------------------------------
// Zero-return __stdcall stubs (5 B: `xor eax, eax; ret 4`).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00562ec0 _FUN_00562ec0@4 size=5
extern "C" int __stdcall FUN_00562ec0(int) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00562ed0 _FUN_00562ed0@4 size=5
extern "C" int __stdcall FUN_00562ed0(int) {
    return 0;
}

// ---------------------------------------------------------------------------
// High-byte extractors (7 B: `push ecx; mov al, [esp+3]; pop ecx; ret` -
// the by-value argument is spilled with push/pop and its most significant
// byte is read through the spill).
//
// Residual (45%): single-TU MSVC emits a redundant `mov [esp], ecx` right
// after `push ecx` (10 B: push/mov/mov/pop/ret) instead of reusing the value
// the push already stored; the retail whole-program build's peephole removed
// it. Same source shape, one extra store - not reproducible in .obj mode.
// ---------------------------------------------------------------------------

// Residue: target `push ecx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00560be0 @FUN_00560be0@4 size=7
extern "C" u8 __fastcall FUN_00560be0(u32 v) {
    return ((const u8*)&v)[3];
}

// Residue: target `push ecx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00560c30 @FUN_00560c30@4 size=7
extern "C" u8 __fastcall FUN_00560c30(u32 v) {
    return ((const u8*)&v)[3];
}

// Residue: target `push ecx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00560cb0 @FUN_00560cb0@4 size=7
extern "C" u8 __fastcall FUN_00560cb0(u32 v) {
    return ((const u8*)&v)[3];
}

// Residue: target `push ecx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00560d50 @FUN_00560d50@4 size=7
extern "C" u8 __fastcall FUN_00560d50(u32 v) {
    return ((const u8*)&v)[3];
}

// Residue: target `push ecx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00577ba0 @FUN_00577ba0@4 size=7
extern "C" u8 __fastcall FUN_00577ba0(u32 v) {
    return ((const u8*)&v)[3];
}

// Residue: target `push ecx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00577bd0 @FUN_00577bd0@4 size=7
extern "C" u8 __fastcall FUN_00577bd0(u32 v) {
    return ((const u8*)&v)[3];
}

// Residue: target `push ecx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00577c10 @FUN_00577c10@4 size=7
extern "C" u8 __fastcall FUN_00577c10(u32 v) {
    return ((const u8*)&v)[3];
}

// Residue: target `push ecx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00577cf0 @FUN_00577cf0@4 size=7
extern "C" u8 __fastcall FUN_00577cf0(u32 v) {
    return ((const u8*)&v)[3];
}

// Residue: target `push ecx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00577db0 @FUN_00577db0@4 size=7
extern "C" u8 __fastcall FUN_00577db0(u32 v) {
    return ((const u8*)&v)[3];
}

// ---------------------------------------------------------------------------
// Lock-guarded singleton accessors (global lock-enabled flag at 0x00caab17,
// critical section at 0x00ccc2d0).
// ---------------------------------------------------------------------------

extern "C" u8 g_exe_00caab17;      // SpinTires.exe 0x00caab17 (lock enabled)
extern "C" u8 g_exe_00ccc2d0[];    // SpinTires.exe 0x00ccc2d0 (critical section)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

struct LockedObj {
    u8 m_pad00[0x15C];  // +0x00..+0x15B
    s32 m_val;          // +0x15C
};
DECOMP_OFFSET_ASSERT(LockedObj, m_val, 0x15C);

// Residue: target `cmp byte ptr [_g_exe_00caab17], 0x0` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00564660 _FUN_00564660@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564660(LockedObj* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// ---------------------------------------------------------------------------
// Zero / empty stubs.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00562ab0 _FUN_00562ab0 size=3
extern "C" int __cdecl FUN_00562ab0(void) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00562ac0 _FUN_00562ac0@4 size=3
extern "C" void __stdcall FUN_00562ac0(int) {}

// FUNCTION: SpinTires.exe 0x00562b00 _FUN_00562b00 size=3
extern "C" bool __cdecl FUN_00562b00(void) {
    return false;
}

// FUNCTION: SpinTires.exe 0x00578e70 _FUN_00578e70@4 size=3
extern "C" void __stdcall FUN_00578e70(int) {}

// FUNCTION: SpinTires.exe 0x005791a0 _FUN_005791a0@4 size=3
extern "C" void __stdcall FUN_005791a0(int) {}

// FUNCTION: SpinTires.exe 0x005794d0 _FUN_005794d0@4 size=3
extern "C" void __stdcall FUN_005794d0(int) {}

// FUNCTION: SpinTires.exe 0x00579ec0 _FUN_00579ec0@4 size=3
extern "C" void __stdcall FUN_00579ec0(int) {}

// FUNCTION: SpinTires.exe 0x0057a860 _FUN_0057a860@4 size=3
extern "C" void __stdcall FUN_0057a860(int) {}

// FUNCTION: SpinTires.exe 0x0057add0 _FUN_0057add0 size=3
extern "C" int __cdecl FUN_0057add0(void) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x0057ade0 _FUN_0057ade0 size=3
extern "C" int __cdecl FUN_0057ade0(void) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x0057afd0 _FUN_0057afd0 size=3
extern "C" int __cdecl FUN_0057afd0(void) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x0057afe0 _FUN_0057afe0 size=3
extern "C" int __cdecl FUN_0057afe0(void) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00564330 _FUN_00564330 size=21
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __cdecl FUN_00564330(void) {
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// ---------------------------------------------------------------------------
// Pool allocation dispatcher: tail-calls the pool allocator for a positive
// size, otherwise calls operator new through its thunk.
// ---------------------------------------------------------------------------

extern "C" void* __cdecl FUN_00593fa0(u32 size);
extern "C" void* __fastcall FUN_00575d60(u32 size);
extern "C" void* __fastcall FUN_00575e80(u32 size);
extern "C" void* __fastcall FUN_00575f70(u32 size);

// FUNCTION: SpinTires.exe 0x005726c0 @FUN_005726c0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00575d60@4
extern "C" void* __fastcall FUN_005726c0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00575d60(n);
}

// ---------------------------------------------------------------------------
// Callback invoke: `if (m_obj) m_fn(m_obj);`.
// ---------------------------------------------------------------------------

extern "C" void (__cdecl* g_exe_00cb9a60)(void*);   // SpinTires.exe 0x00cb9a60
extern "C" __declspec(dllimport) int __stdcall PtInRect(const exe_l::RectL*, exe_l::PointL);

namespace exe_l {

// FUNCTION: SpinTires.exe 0x00568f50 ?invoke@CallbackPair@exe_l@@QAEXXZ size=14
void CallbackPair::invoke() {
    if (m_obj) {
        m_fn(m_obj);
    }
}

// FUNCTION: SpinTires.exe 0x00576020 ?clear@InlineList@exe_l@@QAEXXZ size=19
// RELOC: 0xd DIR32 _g_exe_00cb9a60
void InlineList::clear() {
    if (m_last != &m_inline) {
        g_exe_00cb9a60(m_last);
    }
}

// FUNCTION: SpinTires.exe 0x00562b60 ?contains@RectOwnerA@exe_l@@QBEHUPointL@2@@Z size=23
// RELOC: 0x10 DIR32 __imp__PtInRect@12
int RectOwnerA::contains(PointL pt) const {
    return PtInRect(&m_rect, pt);
}

// FUNCTION: SpinTires.exe 0x00562c50 ?contains@RectOwnerB@exe_l@@QBEHUPointL@2@@Z size=23
// RELOC: 0x10 DIR32 __imp__PtInRect@12
int RectOwnerB::contains(PointL pt) const {
    return PtInRect(&m_rect, pt);
}

} // namespace exe_l

// ---------------------------------------------------------------------------
// Intrusive-list teardown: walk the next links, releasing each node.
// Two identical copies (0x00577e30 / 0x00577e90).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00577e30 _FUN_00577e30 size=36
// RELOC: 0x15 DIR32 _g_exe_00cb9a60
extern "C" void __cdecl FUN_00577e30(void* p) {
    while (p) {
        void* next = *(void**)p;
        g_exe_00cb9a60(p);
        p = next;
    }
}

// FUNCTION: SpinTires.exe 0x00577e90 _FUN_00577e90 size=36
// RELOC: 0x15 DIR32 _g_exe_00cb9a60
extern "C" void __cdecl FUN_00577e90(void* p) {
    while (p) {
        void* next = *(void**)p;
        g_exe_00cb9a60(p);
        p = next;
    }
}

// ---------------------------------------------------------------------------
// Global singleton teardown at 0x00ccc700: run its cleanup, release it and
// null the slot.
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_00a41b00(void);
extern "C" void __cdecl FUN_00593f9a(void* p);

// Residue: target `<nop>` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x00567e50 _FUN_00567e50 size=38
// RELOC: 0x1 DIR32 _g_exe_00ccc700
// RELOC: 0xd REL32 _FUN_00a41b00
// RELOC: 0x13 REL32 _FUN_00593f9a
// RELOC: 0x1c DIR32 _g_exe_00ccc700
extern "C" void __cdecl FUN_00567e50(void) {
    if (g_exe_00ccc700) {
        u8* p = g_exe_00ccc700;
        FUN_00a41b00();
        FUN_00593f9a(p);
        g_exe_00ccc700 = 0;
    }
}

// ---------------------------------------------------------------------------
// Vector range-erase worker: debug iterator check, then forward to the
// 4-byte-element erase helper with the element count.
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_00576aa0(void* first, void* last, int count, void* info);
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);
extern "C" u8 g_exe_00a39050[];   // SpinTires.exe 0x00a39050

// FUNCTION: SpinTires.exe 0x00573470 _FUN_00573470 size=52
// RELOC: 0x10 DIR32 __imp___invalid_parameter_noinfo
// RELOC: 0x21 DIR32 _g_exe_00a39050
// RELOC: 0x2c REL32 _FUN_00576aa0
extern "C" void __cdecl FUN_00573470(void* a, void* b, void* c, void* d) {
    if (c == 0 || c != a) {
        _invalid_parameter_noinfo();
    }
    FUN_00576aa0(b, d, (int)((u8*)d - (u8*)b) >> 2, g_exe_00a39050);
}

// ---------------------------------------------------------------------------
// Pool allocation dispatcher, two more copies
// (0x005729a0 -> 0x00575e80, 0x00572e40 -> 0x00575f70).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005729a0 @FUN_005729a0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00575e80@4
extern "C" void* __fastcall FUN_005729a0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00575e80(n);
}

// FUNCTION: SpinTires.exe 0x00572e40 @FUN_00572e40@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00575f70@4
extern "C" void* __fastcall FUN_00572e40(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00575f70(n);
}

// ---------------------------------------------------------------------------
// Pure tail-jump thunks (5 B `jmp target`) and constant-argument tail calls
// (10 B `mov ecx, 1; jmp target`).
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_0040c4f0(void);
extern "C" void __cdecl FUN_00a4d6e0(void);
extern "C" void __cdecl FUN_00572320(void);
extern "C" void __cdecl FUN_00571e40(void);
extern "C" void __cdecl FUN_00572ee0(void);
extern "C" int __fastcall FUN_00562750(int v);
extern "C" int __fastcall FUN_005627d0(int v);
extern "C" int __fastcall FUN_00562860(int v);

// FUNCTION: SpinTires.exe 0x00563150 _FUN_00563150 size=5
// RELOC: 0x1 REL32 _FUN_0040c4f0
extern "C" void __cdecl FUN_00563150(void) {
    FUN_0040c4f0();
}

// FUNCTION: SpinTires.exe 0x00563180 _FUN_00563180 size=5
// RELOC: 0x1 REL32 _FUN_00a4d6e0
extern "C" void __cdecl FUN_00563180(void) {
    FUN_00a4d6e0();
}

// FUNCTION: SpinTires.exe 0x00570200 _FUN_00570200 size=5
// RELOC: 0x1 REL32 _FUN_00572320
extern "C" void __cdecl FUN_00570200(void) {
    FUN_00572320();
}

// FUNCTION: SpinTires.exe 0x00571a80 _FUN_00571a80 size=5
// RELOC: 0x1 REL32 _FUN_00571e40
extern "C" void __cdecl FUN_00571a80(void) {
    FUN_00571e40();
}

// FUNCTION: SpinTires.exe 0x00571dd0 _FUN_00571dd0 size=5
// RELOC: 0x1 REL32 _FUN_00572320
extern "C" void __cdecl FUN_00571dd0(void) {
    FUN_00572320();
}

// FUNCTION: SpinTires.exe 0x00572d20 _FUN_00572d20 size=5
// RELOC: 0x1 REL32 _FUN_00572ee0
extern "C" void __cdecl FUN_00572d20(void) {
    FUN_00572ee0();
}

// FUNCTION: SpinTires.exe 0x00562080 _FUN_00562080 size=10
// RELOC: 0x6 REL32 @FUN_00562750@4
extern "C" int __cdecl FUN_00562080(void) {
    return FUN_00562750(1);
}

// FUNCTION: SpinTires.exe 0x00562270 _FUN_00562270 size=10
// RELOC: 0x6 REL32 @FUN_005627d0@4
extern "C" int __cdecl FUN_00562270(void) {
    return FUN_005627d0(1);
}

// FUNCTION: SpinTires.exe 0x005623a0 _FUN_005623a0 size=10
// RELOC: 0x6 REL32 @FUN_00562860@4
extern "C" int __cdecl FUN_005623a0(void) {
    return FUN_00562860(1);
}

// ---------------------------------------------------------------------------
// Import thunk: tail-jumps to the imported std::exception destructor.
// ---------------------------------------------------------------------------

extern "C" __declspec(dllimport) void __stdcall FUN_00beb5b8(void*);

// FUNCTION: SpinTires.exe 0x005700d0 _FUN_005700d0@4 size=6
// RELOC: 0x2 DIR32 __imp__FUN_00beb5b8@4
extern "C" void __stdcall FUN_005700d0(void* p) {
    FUN_00beb5b8(p);
}

// ---------------------------------------------------------------------------
// False bool false (5 B: `xor al, al; ret N`).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00562ad0 _FUN_00562ad0@12 size=5
extern "C" bool __stdcall FUN_00562ad0(int, int, int) {
    return false;
}

// FUNCTION: SpinTires.exe 0x00562ae0 _FUN_00562ae0@12 size=5
extern "C" bool __stdcall FUN_00562ae0(int, int, int) {
    return false;
}

// FUNCTION: SpinTires.exe 0x00562af0 _FUN_00562af0@20 size=5
extern "C" bool __stdcall FUN_00562af0(int, int, int, int, int) {
    return false;
}

// ---------------------------------------------------------------------------
// Second vector range-erase worker (same shape as 0x00573470, other info
// block / erase helper).
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_00576bb0(void* first, void* last, int count, void* info);
extern "C" u8 g_exe_00a37ef0[];   // SpinTires.exe 0x00a37ef0

// FUNCTION: SpinTires.exe 0x005734b0 _FUN_005734b0 size=52
// RELOC: 0x10 DIR32 __imp___invalid_parameter_noinfo
// RELOC: 0x21 DIR32 _g_exe_00a37ef0
// RELOC: 0x2c REL32 _FUN_00576bb0
extern "C" void __cdecl FUN_005734b0(void* a, void* b, void* c, void* d) {
    if (c == 0 || c != a) {
        _invalid_parameter_noinfo();
    }
    FUN_00576bb0(b, d, (int)((u8*)d - (u8*)b) >> 2, g_exe_00a37ef0);
}

// ---------------------------------------------------------------------------
// Lock-guarded field getter at +0x170.
// ---------------------------------------------------------------------------

struct Locked170 {
    u8 m_pad00[0x170];  // +0x00..+0x16F
    s32 m_val;          // +0x170
};
DECOMP_OFFSET_ASSERT(Locked170, m_val, 0x170);

// FUNCTION: SpinTires.exe 0x00564920 _FUN_00564920@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00564920(Locked170* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// ---------------------------------------------------------------------------
// Lazy critical-section initializer for the singleton lock.
// ---------------------------------------------------------------------------

extern "C" u8 g_exe_00cb9b54;     // SpinTires.exe 0x00cb9b54 (init flag)
extern "C" u8 g_exe_00cb9ae0[];   // SpinTires.exe 0x00cb9ae0 (critical section)
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

#pragma optimize("", off)

// FUNCTION: SpinTires.exe 0x0057b7e0 _FUN_0057b7e0 size=34
// RELOC: 0x6 DIR32 _g_exe_00cb9b54
// RELOC: 0xf DIR32 _g_exe_00cb9ae0
// RELOC: 0x15 DIR32 __imp__InitializeCriticalSection@4
// RELOC: 0x1b DIR32 _g_exe_00cb9b54
extern "C" void __cdecl FUN_0057b7e0(void) {
    if (!g_exe_00cb9b54) {
        InitializeCriticalSection(g_exe_00cb9ae0);
        g_exe_00cb9b54 = 1;
    }
}

#pragma optimize("", on)

// ---------------------------------------------------------------------------
// One-byte empty bodies (`ret` only) - 67 stubs across the range.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00560130 _FUN_00560130 size=1
extern "C" void __cdecl FUN_00560130(void) {}

// FUNCTION: SpinTires.exe 0x00560240 _FUN_00560240 size=1
extern "C" void __cdecl FUN_00560240(void) {}

// FUNCTION: SpinTires.exe 0x00560550 _FUN_00560550 size=1
extern "C" void __cdecl FUN_00560550(void) {}

// FUNCTION: SpinTires.exe 0x00560a20 _FUN_00560a20 size=1
extern "C" void __cdecl FUN_00560a20(void) {}

// FUNCTION: SpinTires.exe 0x00560ab0 _FUN_00560ab0 size=1
extern "C" void __cdecl FUN_00560ab0(void) {}

// FUNCTION: SpinTires.exe 0x00560b40 _FUN_00560b40 size=1
extern "C" void __cdecl FUN_00560b40(void) {}

// FUNCTION: SpinTires.exe 0x00560bd0 _FUN_00560bd0 size=1
extern "C" void __cdecl FUN_00560bd0(void) {}

// FUNCTION: SpinTires.exe 0x00560c20 _FUN_00560c20 size=1
extern "C" void __cdecl FUN_00560c20(void) {}

// FUNCTION: SpinTires.exe 0x00560cf0 _FUN_00560cf0 size=1
extern "C" void __cdecl FUN_00560cf0(void) {}

// FUNCTION: SpinTires.exe 0x00560d90 _FUN_00560d90 size=1
extern "C" void __cdecl FUN_00560d90(void) {}

// FUNCTION: SpinTires.exe 0x00560f40 _FUN_00560f40 size=1
extern "C" void __cdecl FUN_00560f40(void) {}

// FUNCTION: SpinTires.exe 0x00560f70 _FUN_00560f70 size=1
extern "C" void __cdecl FUN_00560f70(void) {}

// FUNCTION: SpinTires.exe 0x00561880 _FUN_00561880 size=1
extern "C" void __cdecl FUN_00561880(void) {}

// FUNCTION: SpinTires.exe 0x00561980 _FUN_00561980 size=1
extern "C" void __cdecl FUN_00561980(void) {}

// FUNCTION: SpinTires.exe 0x005619a0 _FUN_005619a0 size=1
extern "C" void __cdecl FUN_005619a0(void) {}

// FUNCTION: SpinTires.exe 0x00561b20 _FUN_00561b20 size=1
extern "C" void __cdecl FUN_00561b20(void) {}

// FUNCTION: SpinTires.exe 0x00561c60 _FUN_00561c60 size=1
extern "C" void __cdecl FUN_00561c60(void) {}

// FUNCTION: SpinTires.exe 0x00561c80 _FUN_00561c80 size=1
extern "C" void __cdecl FUN_00561c80(void) {}

// FUNCTION: SpinTires.exe 0x00561c90 _FUN_00561c90 size=1
extern "C" void __cdecl FUN_00561c90(void) {}

// FUNCTION: SpinTires.exe 0x00561d60 _FUN_00561d60 size=1
extern "C" void __cdecl FUN_00561d60(void) {}

// FUNCTION: SpinTires.exe 0x00561d80 _FUN_00561d80 size=1
extern "C" void __cdecl FUN_00561d80(void) {}

// FUNCTION: SpinTires.exe 0x005620a0 _FUN_005620a0 size=1
extern "C" void __cdecl FUN_005620a0(void) {}

// FUNCTION: SpinTires.exe 0x00562290 _FUN_00562290 size=1
extern "C" void __cdecl FUN_00562290(void) {}

// FUNCTION: SpinTires.exe 0x005623c0 _FUN_005623c0 size=1
extern "C" void __cdecl FUN_005623c0(void) {}

// FUNCTION: SpinTires.exe 0x00562710 _FUN_00562710 size=1
extern "C" void __cdecl FUN_00562710(void) {}

// FUNCTION: SpinTires.exe 0x00562720 _FUN_00562720 size=1
extern "C" void __cdecl FUN_00562720(void) {}

// FUNCTION: SpinTires.exe 0x00562730 _FUN_00562730 size=1
extern "C" void __cdecl FUN_00562730(void) {}

// FUNCTION: SpinTires.exe 0x00562740 _FUN_00562740 size=1
extern "C" void __cdecl FUN_00562740(void) {}

// FUNCTION: SpinTires.exe 0x005627b0 _FUN_005627b0 size=1
extern "C" void __cdecl FUN_005627b0(void) {}

// FUNCTION: SpinTires.exe 0x005627c0 _FUN_005627c0 size=1
extern "C" void __cdecl FUN_005627c0(void) {}

// FUNCTION: SpinTires.exe 0x00562840 _FUN_00562840 size=1
extern "C" void __cdecl FUN_00562840(void) {}

// FUNCTION: SpinTires.exe 0x00562850 _FUN_00562850 size=1
extern "C" void __cdecl FUN_00562850(void) {}

// FUNCTION: SpinTires.exe 0x005628d0 _FUN_005628d0 size=1
extern "C" void __cdecl FUN_005628d0(void) {}

// FUNCTION: SpinTires.exe 0x005628e0 _FUN_005628e0 size=1
extern "C" void __cdecl FUN_005628e0(void) {}

// FUNCTION: SpinTires.exe 0x00562900 _FUN_00562900 size=1
extern "C" void __cdecl FUN_00562900(void) {}

// FUNCTION: SpinTires.exe 0x00562910 _FUN_00562910 size=1
extern "C" void __cdecl FUN_00562910(void) {}

// FUNCTION: SpinTires.exe 0x00562950 _FUN_00562950 size=1
extern "C" void __cdecl FUN_00562950(void) {}

// FUNCTION: SpinTires.exe 0x00562960 _FUN_00562960 size=1
extern "C" void __cdecl FUN_00562960(void) {}

// FUNCTION: SpinTires.exe 0x00562970 _FUN_00562970 size=1
extern "C" void __cdecl FUN_00562970(void) {}

// FUNCTION: SpinTires.exe 0x005629b0 _FUN_005629b0 size=1
extern "C" void __cdecl FUN_005629b0(void) {}

// FUNCTION: SpinTires.exe 0x00562b50 _FUN_00562b50 size=1
extern "C" void __cdecl FUN_00562b50(void) {}

// FUNCTION: SpinTires.exe 0x00562f30 _FUN_00562f30 size=1
extern "C" void __cdecl FUN_00562f30(void) {}

// FUNCTION: SpinTires.exe 0x00562f40 _FUN_00562f40 size=1
extern "C" void __cdecl FUN_00562f40(void) {}

// FUNCTION: SpinTires.exe 0x00562f50 _FUN_00562f50 size=1
extern "C" void __cdecl FUN_00562f50(void) {}

// FUNCTION: SpinTires.exe 0x00562f60 _FUN_00562f60 size=1
extern "C" void __cdecl FUN_00562f60(void) {}

// FUNCTION: SpinTires.exe 0x00567dc0 _FUN_00567dc0 size=1
extern "C" void __cdecl FUN_00567dc0(void) {}

// FUNCTION: SpinTires.exe 0x00567dd0 _FUN_00567dd0 size=1
extern "C" void __cdecl FUN_00567dd0(void) {}

// FUNCTION: SpinTires.exe 0x00571f90 _FUN_00571f90 size=1
extern "C" void __cdecl FUN_00571f90(void) {}

// FUNCTION: SpinTires.exe 0x00572130 _FUN_00572130 size=1
extern "C" void __cdecl FUN_00572130(void) {}

// FUNCTION: SpinTires.exe 0x005726f0 _FUN_005726f0 size=1
extern "C" void __cdecl FUN_005726f0(void) {}

// FUNCTION: SpinTires.exe 0x00572710 _FUN_00572710 size=1
extern "C" void __cdecl FUN_00572710(void) {}

// FUNCTION: SpinTires.exe 0x00572730 _FUN_00572730 size=1
extern "C" void __cdecl FUN_00572730(void) {}

// FUNCTION: SpinTires.exe 0x00572a60 _FUN_00572a60 size=1
extern "C" void __cdecl FUN_00572a60(void) {}

// FUNCTION: SpinTires.exe 0x00575d40 _FUN_00575d40 size=1
extern "C" void __cdecl FUN_00575d40(void) {}

// FUNCTION: SpinTires.exe 0x00575d50 _FUN_00575d50 size=1
extern "C" void __cdecl FUN_00575d50(void) {}

// FUNCTION: SpinTires.exe 0x00575dc0 _FUN_00575dc0 size=1
extern "C" void __cdecl FUN_00575dc0(void) {}

// FUNCTION: SpinTires.exe 0x00575dd0 _FUN_00575dd0 size=1
extern "C" void __cdecl FUN_00575dd0(void) {}

// FUNCTION: SpinTires.exe 0x00575de0 _FUN_00575de0 size=1
extern "C" void __cdecl FUN_00575de0(void) {}

// FUNCTION: SpinTires.exe 0x00575e70 _FUN_00575e70 size=1
extern "C" void __cdecl FUN_00575e70(void) {}

// FUNCTION: SpinTires.exe 0x00575f60 _FUN_00575f60 size=1
extern "C" void __cdecl FUN_00575f60(void) {}

// FUNCTION: SpinTires.exe 0x00577c60 _FUN_00577c60 size=1
extern "C" void __cdecl FUN_00577c60(void) {}

// FUNCTION: SpinTires.exe 0x00577c70 _FUN_00577c70 size=1
extern "C" void __cdecl FUN_00577c70(void) {}

// FUNCTION: SpinTires.exe 0x00577ce0 _FUN_00577ce0 size=1
extern "C" void __cdecl FUN_00577ce0(void) {}

// FUNCTION: SpinTires.exe 0x00577d30 _FUN_00577d30 size=1
extern "C" void __cdecl FUN_00577d30(void) {}

// FUNCTION: SpinTires.exe 0x00577da0 _FUN_00577da0 size=1
extern "C" void __cdecl FUN_00577da0(void) {}

// FUNCTION: SpinTires.exe 0x0057b150 _FUN_0057b150 size=1
extern "C" void __cdecl FUN_0057b150(void) {}

// FUNCTION: SpinTires.exe 0x0057b180 _FUN_0057b180 size=1
extern "C" void __cdecl FUN_0057b180(void) {}

// ---------------------------------------------------------------------------
// Lock-guarded singleton accessors (see the family note above).
// ---------------------------------------------------------------------------

extern "C" u32 g_exe_00afddb0;   // SpinTires.exe 0x00afddb0 (vtable-like)

// FUNCTION: SpinTires.exe 0x005644a0 _FUN_005644a0@4 size=54
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x26 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2c DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005644a0(exe_l::Locked08* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00564ae0 _FUN_00564ae0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00564ae0(exe_l::Locked1a8* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// Residue: target `cmp byte ptr [_g_exe_00caab17], 0x0` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00564aa0 _FUN_00564aa0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564aa0(exe_l::Locked1a8* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// Residue: target `cmp byte ptr [_g_exe_00caab17], 0x0` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x005651d0 _FUN_005651d0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005651d0(exe_l::Locked1e0* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 1;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// Residue: target `cmp byte ptr [_g_exe_00caab17], 0x0` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00566be0 _FUN_00566be0@4 size=60
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x25 DIR32 _g_exe_00afddb0
// RELOC: 0x2f DIR32 _g_exe_00ccc2d0
// RELOC: 0x35 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566be0(exe_l::Locked478* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_vt = &g_exe_00afddb0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00564d60 _FUN_00564d60@4 size=67
// RELOC: 0x5 DIR32 _g_exe_00caab17
// RELOC: 0xd DIR32 _g_exe_00ccc2d0
// RELOC: 0x13 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x19 DIR32 _g_exe_00caab17
// RELOC: 0x2e DIR32 _g_exe_00ccc2d0
// RELOC: 0x36 DIR32 __imp__LeaveCriticalSection@4
extern "C" double __stdcall FUN_00564d60(exe_l::Locked1b0d* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    double v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00564e80 _FUN_00564e80@4 size=61
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" float __stdcall FUN_00564e80(exe_l::Locked1c0f* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    float v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// Residue: target `cmp byte ptr [_g_exe_00caab17], 0x0` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00564d20 _FUN_00564d20@12 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564d20(exe_l::Locked1b0d* p, double v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// Residue: target `cmp byte ptr [_g_exe_00caab17], 0x0` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00564e40 _FUN_00564e40@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564e40(exe_l::Locked1c0f* p, float v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// The five setters above (and _FUN_00564660@8) are near-matches (81-83%):
// the retail build reloads the lock flag *before* the guarded store
// (`cmpb [flag],0; mov ...; mov [obj+off],reg; je`), hoisted by whole-program
// alias analysis that knows the store cannot alias the flag global. Single-TU
// MSVC keeps the store first and the reload after it (five source variants
// tried: direct, scoped guard object, conditional/else duplicate, cached bool,
// nested). Same instruction multiset, one scheduling swap.

// ---------------------------------------------------------------------------
// Lock-guarded singleton getters: field reads / address-of under the
// global lock (0x00caab17 flag, 0x00ccc2d0 critical section).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005645a0 _FUN_005645a0@4 size=54
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x26 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2c DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005645a0(exe_l::Lk004D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005646a0 _FUN_005646a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005646a0(exe_l::Lk15CD* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00564720 _FUN_00564720@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00564720(exe_l::Lk160D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005647a0 _FUN_005647a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005647a0(exe_l::Lk164D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00564820 _FUN_00564820@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00564820(exe_l::Lk168D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005648a0 _FUN_005648a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005648a0(exe_l::Lk16CD* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005649a0 _FUN_005649a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005649a0(exe_l::Lk174D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00564a60 _FUN_00564a60@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00564a60(exe_l::Lk178D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00564f00 _FUN_00564f00@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00564f00(exe_l::Lk1C4D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565010 _FUN_00565010@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00565010(exe_l::Lk1D0D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565110 _FUN_00565110@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00565110(exe_l::Lk1D8D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565190 _FUN_00565190@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00565190(exe_l::Lk1DCD* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565a20 _FUN_00565a20@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00565a20(exe_l::Lk21CD* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005660a0 _FUN_005660a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005660a0(exe_l::Lk22CD* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566320 _FUN_00566320@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00566320(exe_l::Lk234D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566520 _FUN_00566520@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00566520(exe_l::Lk440D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005666e0 _FUN_005666e0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005666e0(exe_l::Lk450D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566760 _FUN_00566760@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00566760(exe_l::Lk454D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005667e0 _FUN_005667e0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005667e0(exe_l::Lk458D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566860 _FUN_00566860@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00566860(exe_l::Lk45CD* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005669e0 _FUN_005669e0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005669e0(exe_l::Lk464D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566a60 _FUN_00566a60@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00566a60(exe_l::Lk468D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566b20 _FUN_00566b20@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00566b20(exe_l::Lk470D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566ba0 _FUN_00566ba0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00566ba0(exe_l::Lk474D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566c20 _FUN_00566c20@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00566c20(exe_l::Lk478D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566ca0 _FUN_00566ca0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00566ca0(exe_l::Lk47CD* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566d20 _FUN_00566d20@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00566d20(exe_l::Lk480D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566da0 _FUN_00566da0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00566da0(exe_l::Lk484D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566e20 _FUN_00566e20@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00566e20(exe_l::Lk488D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566ea0 _FUN_00566ea0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00566ea0(exe_l::Lk48CD* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566f20 _FUN_00566f20@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00566f20(exe_l::Lk490D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566fa0 _FUN_00566fa0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00566fa0(exe_l::Lk494D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00567020 _FUN_00567020@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00567020(exe_l::Lk498D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005670a0 _FUN_005670a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005670a0(exe_l::Lk49CD* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00567120 _FUN_00567120@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00567120(exe_l::Lk4A0D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005671a0 _FUN_005671a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005671a0(exe_l::Lk4A4D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00567220 _FUN_00567220@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00567220(exe_l::Lk4A8D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005672a0 _FUN_005672a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005672a0(exe_l::Lk4ACD* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00567320 _FUN_00567320@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00567320(exe_l::Lk4B0D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005673a0 _FUN_005673a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005673a0(exe_l::Lk4B4D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00567420 _FUN_00567420@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00567420(exe_l::Lk4B8D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005674a0 _FUN_005674a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005674a0(exe_l::Lk4BCD* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00567520 _FUN_00567520@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00567520(exe_l::Lk4C0D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005675a0 _FUN_005675a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005675a0(exe_l::Lk4C4D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00567620 _FUN_00567620@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00567620(exe_l::Lk4C8D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005676a0 _FUN_005676a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005676a0(exe_l::Lk4CCD* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00567720 _FUN_00567720@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00567720(exe_l::Lk4D0D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005677a0 _FUN_005677a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_005677a0(exe_l::Lk4D4D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00567820 _FUN_00567820@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00567820(exe_l::Lk6E0D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00564b60 _FUN_00564b60@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00564b60(exe_l::Lk1A9B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00564be0 _FUN_00564be0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00564be0(exe_l::Lk1AAB* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00564c60 _FUN_00564c60@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00564c60(exe_l::Lk1ABB* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00564ce0 _FUN_00564ce0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00564ce0(exe_l::Lk1ACB* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565210 _FUN_00565210@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565210(exe_l::Lk1E0B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565290 _FUN_00565290@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565290(exe_l::Lk1E1B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565310 _FUN_00565310@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565310(exe_l::Lk1E2B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565390 _FUN_00565390@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565390(exe_l::Lk1E3B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005655a0 _FUN_005655a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_005655a0(exe_l::Lk20CB* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005655e0 _FUN_005655e0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_005655e0(exe_l::Lk20DB* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565660 _FUN_00565660@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565660(exe_l::Lk20EB* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005656e0 _FUN_005656e0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_005656e0(exe_l::Lk20FB* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565760 _FUN_00565760@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565760(exe_l::Lk210B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005657e0 _FUN_005657e0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_005657e0(exe_l::Lk211B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565860 _FUN_00565860@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565860(exe_l::Lk212B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565960 _FUN_00565960@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565960(exe_l::Lk219B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565aa0 _FUN_00565aa0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565aa0(exe_l::Lk220B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565b20 _FUN_00565b20@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565b20(exe_l::Lk221B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565ba0 _FUN_00565ba0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565ba0(exe_l::Lk222B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565c20 _FUN_00565c20@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565c20(exe_l::Lk223B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565ca0 _FUN_00565ca0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565ca0(exe_l::Lk224B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565d20 _FUN_00565d20@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565d20(exe_l::Lk225B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565da0 _FUN_00565da0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565da0(exe_l::Lk228B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565e20 _FUN_00565e20@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565e20(exe_l::Lk229B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565ea0 _FUN_00565ea0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565ea0(exe_l::Lk226B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565f20 _FUN_00565f20@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565f20(exe_l::Lk227B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00565fa0 _FUN_00565fa0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00565fa0(exe_l::Lk22AB* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566020 _FUN_00566020@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00566020(exe_l::Lk22BB* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566120 _FUN_00566120@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00566120(exe_l::Lk230B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005661a0 _FUN_005661a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_005661a0(exe_l::Lk231B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566220 _FUN_00566220@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00566220(exe_l::Lk232B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005662a0 _FUN_005662a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_005662a0(exe_l::Lk233B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005663a0 _FUN_005663a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_005663a0(exe_l::Lk46DB* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005665a0 _FUN_005665a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_005665a0(exe_l::Lk444B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566660 _FUN_00566660@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00566660(exe_l::Lk44CB* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005668e0 _FUN_005668e0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_005668e0(exe_l::Lk460B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00566960 _FUN_00566960@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __stdcall FUN_00566960(exe_l::Lk461B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005645e0 _FUN_005645e0@4 size=54
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x26 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2c DIR32 __imp__LeaveCriticalSection@4
extern "C" u8* __stdcall FUN_005645e0(exe_l::Lk00CA* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* r = &p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x00564620 _FUN_00564620@4 size=54
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x26 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2c DIR32 __imp__LeaveCriticalSection@4
extern "C" u8* __stdcall FUN_00564620(exe_l::Lk02CA* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* r = &p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x005649e0 _FUN_005649e0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x21 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8* __stdcall FUN_005649e0(exe_l::Lk17CA* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* r = &p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x005663e0 _FUN_005663e0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x21 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8* __stdcall FUN_005663e0(exe_l::Lk238A* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* r = &p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x00567860 _FUN_00567860@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x21 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8* __stdcall FUN_00567860(exe_l::Lk4D8A* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* r = &p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x005678a0 _FUN_005678a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x21 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8* __stdcall FUN_005678a0(exe_l::Lk5D8A* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* r = &p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x005678e0 _FUN_005678e0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x21 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8* __stdcall FUN_005678e0(exe_l::Lk6D8A* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* r = &p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x00567920 _FUN_00567920@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x21 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8* __stdcall FUN_00567920(exe_l::Lk6E4A* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* r = &p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x00567960 _FUN_00567960@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x21 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8* __stdcall FUN_00567960(exe_l::Lk8E4A* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* r = &p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x005679a0 _FUN_005679a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x21 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8* __stdcall FUN_005679a0(exe_l::Lk964A* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* r = &p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x005679e0 _FUN_005679e0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x21 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8* __stdcall FUN_005679e0(exe_l::LkB64A* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* r = &p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x00567a20 _FUN_00567a20@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x21 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8* __stdcall FUN_00567a20(exe_l::LkD64A* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* r = &p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x00565090 _FUN_00565090@4 size=61
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" float __stdcall FUN_00565090(exe_l::Lk1D4F* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    float v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005658e0 _FUN_005658e0@4 size=61
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" float __stdcall FUN_005658e0(exe_l::Lk214F* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    float v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00564df0 _FUN_00564df0@4 size=67
// RELOC: 0x5 DIR32 _g_exe_00caab17
// RELOC: 0xd DIR32 _g_exe_00ccc2d0
// RELOC: 0x13 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x19 DIR32 _g_exe_00caab17
// RELOC: 0x2e DIR32 _g_exe_00ccc2d0
// RELOC: 0x36 DIR32 __imp__LeaveCriticalSection@4
extern "C" double __stdcall FUN_00564df0(exe_l::Lk1B8L* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    double v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00564f80 _FUN_00564f80@4 size=67
// RELOC: 0x5 DIR32 _g_exe_00caab17
// RELOC: 0xd DIR32 _g_exe_00ccc2d0
// RELOC: 0x13 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x19 DIR32 _g_exe_00caab17
// RELOC: 0x2e DIR32 _g_exe_00ccc2d0
// RELOC: 0x36 DIR32 __imp__LeaveCriticalSection@4
extern "C" double __stdcall FUN_00564f80(exe_l::Lk1C8L* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    double v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// ---------------------------------------------------------------------------
// NVAPI dynamic entry-point wrappers: resolve the requested NVAPI function
// through nvapi.dll's query interface, cache it per entry, dispatch the
// arguments, then run the optional pre/post callbacks and drop a reference.
// ---------------------------------------------------------------------------

typedef int (__cdecl* NvFn)(void*);

extern "C" NvFn g_exe_00cb9b60;                 // +0x00cb9b60 cached entry point
extern "C" int g_exe_00cb9b64;                  // +0x00cb9b64 cached entry id
extern "C" NvFn (*g_exe_00cb9b00)(int);         // +0x00cb9b00 query interface
extern "C" void (*g_exe_00cb9b08)(int, void**); // +0x00cb9b08 pre-call hook
extern "C" void (*g_exe_00cb9b0c)(int, void*, void*, int); // +0x00cb9b0c post hook
extern "C" int g_exe_00cb9b34[];                // +0x00cb9b34 reference counts
extern "C" int g_exe_00cb9b44[];                // +0x00cb9b44 entry ids
extern "C" int __cdecl FUN_0057ba50(void** hmod);

// MATCH (334B): /Od local names (`handler`, `base`, `hinst`, `local`, `err`,
// `j`) reproduce the six [ebp-X] stack slots, matching the 41 NVAPI twins in
// exe_wave40_nvapi.cpp.  The earlier 99.7% residue was a local-name-hash
// artifact, not an /Od frame wall.
// FUNCTION: SpinTires.exe 0x0057c050 _FUN_0057c050 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_exe_00cb9b60
// RELOC: 0x49 DIR32 _g_exe_00cb9b60
// RELOC: 0x55 DIR32 _g_exe_00cb9b64
// RELOC: 0x5c DIR32 _g_exe_00cb9b44
// RELOC: 0x64 DIR32 _g_exe_00cb9b60
// RELOC: 0x6e DIR32 _g_exe_00cb9b60
// RELOC: 0x7d DIR32 _g_exe_00cb9b00
// RELOC: 0x8b DIR32 _g_exe_00cb9b00
// RELOC: 0x93 DIR32 _g_exe_00cb9b60
// RELOC: 0x9d DIR32 _g_exe_00cb9b44
// RELOC: 0xa3 DIR32 _g_exe_00cb9b64
// RELOC: 0xa9 DIR32 _g_exe_00cb9b60
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34
// RELOC: 0xd0 DIR32 _g_exe_00cb9b60
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c
// RELOC: 0x136 DIR32 _g_exe_00cb9b34
// RELOC: 0x143 DIR32 _g_exe_00cb9b34
#pragma optimize("", off)

extern "C" int __cdecl FUN_0057c050(void* arg0) {
    NvFn handler;
    void* base = 0;
    void* hinst;
    void* local;
    int err;
    int j = 0;
    err = FUN_0057ba50(&base);
    if (err != 0 && err != -0xe) {
        return err;
    }
    if (err == -0xe) {
        g_exe_00cb9b60 = 0;
    }
    if (g_exe_00cb9b60 != 0 && g_exe_00cb9b64 != g_exe_00cb9b44[j]) {
        g_exe_00cb9b60 = 0;
    }
    if (g_exe_00cb9b60 == 0 && base != 0 && g_exe_00cb9b00 != 0) {
        g_exe_00cb9b60 = g_exe_00cb9b00(0x1053fa5);
        g_exe_00cb9b64 = g_exe_00cb9b44[j];
    }
    if (g_exe_00cb9b60 == 0) {
        g_exe_00cb9b34[j]--;
        return -3;
    }
    handler = g_exe_00cb9b60;
    local = 0;
    hinst = 0;
    if (g_exe_00cb9b08 != 0) {
        g_exe_00cb9b08(0x1053fa5, &local);
    }
    err = handler(arg0);
    if (g_exe_00cb9b0c != 0) {
        g_exe_00cb9b0c(0x1053fa5, local, hinst, err);
    }
    g_exe_00cb9b34[j]--;
    return err;
}

#pragma optimize("", on)

// ---------------------------------------------------------------------------
// NVAPI module unload: drop the loaded nvapi.dll and clear the cached entry
// points under the singleton lock.
// ---------------------------------------------------------------------------

extern "C" u8 g_exe_00cb9b11;      // +0x00cb9b11 busy flag
extern "C" void* g_exe_00cb9afc;   // +0x00cb9afc nvapi.dll handle
extern "C" void* g_exe_00cb9b04;   // +0x00cb9b04 load state
extern "C" void* g_exe_00cb9b38;   // +0x00cb9b38 pending state
extern "C" void* g_exe_00cb9b1c;   // +0x00cb9b1c cached entry
extern "C" void* g_exe_00cb9b20;   // +0x00cb9b20 cached entry
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void* hmod);

#pragma optimize("", off)

// FUNCTION: SpinTires.exe 0x0057be40 _FUN_0057be40 size=163
// RELOC: 0x5 REL32 _FUN_0057b7e0
// RELOC: 0x12 DIR32 _g_exe_00cb9b11
// RELOC: 0x19 DIR32 _g_exe_00cb9afc
// RELOC: 0x22 DIR32 _g_exe_00cb9b04
// RELOC: 0x2b DIR32 _g_exe_00cb9b11
// RELOC: 0x39 DIR32 _g_exe_00cb9b38
// RELOC: 0x42 DIR32 _g_exe_00cb9b11
// RELOC: 0x4d DIR32 _g_exe_00cb9ae0
// RELOC: 0x53 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x59 DIR32 _g_exe_00cb9b04
// RELOC: 0x62 DIR32 _g_exe_00cb9afc
// RELOC: 0x69 DIR32 __imp__FreeLibrary@4
// RELOC: 0x6f DIR32 _g_exe_00cb9afc
// RELOC: 0x79 DIR32 _g_exe_00cb9b1c
// RELOC: 0x83 DIR32 _g_exe_00cb9b20
// RELOC: 0x8c DIR32 _g_exe_00cb9ae0
// RELOC: 0x92 DIR32 __imp__LeaveCriticalSection@4
// RELOC: 0x98 DIR32 _g_exe_00cb9b11
extern "C" int __cdecl FUN_0057be40(void) {
    FUN_0057b7e0();
    int r = 0;
    g_exe_00cb9b11 = 1;
    if (g_exe_00cb9afc == 0 || g_exe_00cb9b04 == 0) {
        g_exe_00cb9b11 = 0;
        return -4;
    }
    if (g_exe_00cb9b38 != 0) {
        g_exe_00cb9b11 = 0;
        return -1;
    }
    EnterCriticalSection(g_exe_00cb9ae0);
    g_exe_00cb9b04 = 0;
    FreeLibrary(g_exe_00cb9afc);
    g_exe_00cb9afc = 0;
    g_exe_00cb9b1c = 0;
    g_exe_00cb9b20 = 0;
    LeaveCriticalSection(g_exe_00cb9ae0);
    g_exe_00cb9b11 = 0;
    return 0;
}

#pragma optimize("", on)

// ---------------------------------------------------------------------------
// Scalar deleting destructors of four /OPT:ICF-folded classes that share the
// same vtable: the compiler-generated `??_G...` sets the vtable, releases
// the object when the flags argument has bit 0 set, and returns `this`.
// ---------------------------------------------------------------------------

namespace exe_l {

struct DtorA {
    virtual ~DtorA();
};
DtorA::~DtorA() {}

} // namespace exe_l

// FUNCTION: SpinTires.exe 0x00568f20 ??_GDtorA@exe_l@@UAEPAXI@Z size=31
// RELOC: 0xa DIR32 ??_7DtorA@exe_l@@6B@
// RELOC: 0x12 REL32 ??3@YAXPAX@Z

namespace exe_l {

struct DtorB {
    virtual ~DtorB();
};
DtorB::~DtorB() {}

struct DtorC {
    virtual ~DtorC();
};
DtorC::~DtorC() {}

struct DtorD {
    virtual ~DtorD();
};
DtorD::~DtorD() {}

} // namespace exe_l

// FUNCTION: SpinTires.exe 0x0056aca0 ??_GDtorB@exe_l@@UAEPAXI@Z size=31
// RELOC: 0xa DIR32 ??_7DtorB@exe_l@@6B@
// RELOC: 0x12 REL32 ??3@YAXPAX@Z

// FUNCTION: SpinTires.exe 0x0056acd0 ??_GDtorC@exe_l@@UAEPAXI@Z size=31
// RELOC: 0xa DIR32 ??_7DtorC@exe_l@@6B@
// RELOC: 0x12 REL32 ??3@YAXPAX@Z

// FUNCTION: SpinTires.exe 0x0056ad00 ??_GDtorD@exe_l@@UAEPAXI@Z size=31
// RELOC: 0xa DIR32 ??_7DtorD@exe_l@@6B@
// RELOC: 0x12 REL32 ??3@YAXPAX@Z

// ---------------------------------------------------------------------------
// Intrusive-list erase helper: unlink the node stored at +0x14 of the owner,
// notify the owner, then relink the neighbouring node.
// ---------------------------------------------------------------------------

struct ListNodeL {
    ListNodeL* m_prev;  // +0x00
    ListNodeL* m_next;  // +0x04
};
DECOMP_OFFSET_ASSERT(ListNodeL, m_prev, 0x00);
DECOMP_OFFSET_ASSERT(ListNodeL, m_next, 0x04);

struct ListOwnerL {
    u8 m_pad00[0x14];   // +0x00..+0x13
    ListNodeL* m_node;  // +0x14
};
DECOMP_OFFSET_ASSERT(ListOwnerL, m_node, 0x14);

extern "C" ListNodeL* __stdcall FUN_005622a0(ListNodeL* owner, ListNodeL* node);
extern "C" void __fastcall FUN_005622f0(ListOwnerL* owner);

// Residue: target `push ecx` vs base `push ebx` (register/schedule).
// FUNCTION: SpinTires.exe 0x005615f0 @FUN_005615f0@4 size=47
// RELOC: 0x13 REL32 _FUN_005622a0@8
// RELOC: 0x1c REL32 @FUN_005622f0@4
extern "C" void __fastcall FUN_005615f0(ListOwnerL* owner) {
    ListNodeL* n = owner->m_node;
    ListNodeL* r = FUN_005622a0(n, n->m_next);
    FUN_005622f0(owner);
    n->m_next = r;
    r->m_next->m_prev = r;
}

// ---------------------------------------------------------------------------
// Lock-guarded singleton fields, second excavation pass: the remaining
// getters/setters of the family above (0x00caab17 flag, 0x00ccc2d0 section).
// ---------------------------------------------------------------------------

namespace exe_l {

struct Lk000D {
    s32 m_val;  // +0x0
};
DECOMP_OFFSET_ASSERT(Lk000D, m_val, 0x0);

} // namespace exe_l

// FUNCTION: SpinTires.exe 0x00564520 _FUN_00564520@4 size=53
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x25 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2b DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __stdcall FUN_00564520(exe_l::Lk000D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 v = p->m_val;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x005646e0 _FUN_005646e0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005646e0(exe_l::Lk160D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565250 _FUN_00565250@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565250(exe_l::Lk1E1B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 1;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}
namespace exe_l {

struct Lk170D {
    u8 m_pad00[0x170];  // +0x00..+0x16F
    s32 m_val;  // +0x170
};
DECOMP_OFFSET_ASSERT(Lk170D, m_val, 0x170);

struct Lk21AB {
    u8 m_pad00[0x21A];  // +0x00..+0x219
    u8 m_val;  // +0x21A
};
DECOMP_OFFSET_ASSERT(Lk21AB, m_val, 0x21A);

struct Lk438B {
    u8 m_pad00[0x438];  // +0x00..+0x437
    u8 m_val;  // +0x438
};
DECOMP_OFFSET_ASSERT(Lk438B, m_val, 0x438);

struct Lk439B {
    u8 m_pad00[0x439];  // +0x00..+0x438
    u8 m_val;  // +0x439
};
DECOMP_OFFSET_ASSERT(Lk439B, m_val, 0x439);

struct Lk43CD {
    u8 m_pad00[0x43C];  // +0x00..+0x43B
    s32 m_val;  // +0x43C
};
DECOMP_OFFSET_ASSERT(Lk43CD, m_val, 0x43C);

struct Lk448D {
    u8 m_pad00[0x448];  // +0x00..+0x447
    s32 m_val;  // +0x448
};
DECOMP_OFFSET_ASSERT(Lk448D, m_val, 0x448);

struct Lk46CB {
    u8 m_pad00[0x46C];  // +0x00..+0x46B
    u8 m_val;  // +0x46C
};
DECOMP_OFFSET_ASSERT(Lk46CB, m_val, 0x46C);

} // namespace exe_l

extern "C" u32 g_exe_00a92060;   // SpinTires.exe 0x00a92060
extern "C" u32 g_exe_00afd9d0;   // SpinTires.exe 0x00afd9d0

// FUNCTION: SpinTires.exe 0x00564460 _FUN_00564460@8 size=54
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564460(exe_l::Locked08* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00564560 _FUN_00564560@8 size=54
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564560(exe_l::Lk004D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00564760 _FUN_00564760@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564760(exe_l::Lk164D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005647E0 _FUN_005647e0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005647e0(exe_l::Lk168D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00564860 _FUN_00564860@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564860(exe_l::Lk16CD* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005648E0 _FUN_005648e0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005648e0(exe_l::Lk170D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00564960 _FUN_00564960@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564960(exe_l::Lk174D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00564A20 _FUN_00564a20@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564a20(exe_l::Lk178D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00564B20 _FUN_00564b20@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564b20(exe_l::Lk1A9B* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00564BA0 _FUN_00564ba0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564ba0(exe_l::Lk1AAB* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00564C20 _FUN_00564c20@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564c20(exe_l::Lk1ABB* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00564CA0 _FUN_00564ca0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564ca0(exe_l::Lk1ACB* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00564DB0 _FUN_00564db0@12 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564db0(exe_l::Lk1B8L* p, double v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00564EC0 _FUN_00564ec0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564ec0(exe_l::Lk1C4D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00564F40 _FUN_00564f40@12 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564f40(exe_l::Lk1C8L* p, double v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00564FD0 _FUN_00564fd0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00564fd0(exe_l::Lk1D0D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565050 _FUN_00565050@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565050(exe_l::Lk1D4F* p, float v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005650D0 _FUN_005650d0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005650d0(exe_l::Lk1D8D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565150 _FUN_00565150@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565150(exe_l::Lk1DCD* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005652D0 _FUN_005652d0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005652d0(exe_l::Lk1E2B* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565350 _FUN_00565350@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565350(exe_l::Lk1E3B* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565620 _FUN_00565620@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565620(exe_l::Lk20EB* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005656A0 _FUN_005656a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005656a0(exe_l::Lk20FB* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565720 _FUN_00565720@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565720(exe_l::Lk210B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005657A0 _FUN_005657a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005657a0(exe_l::Lk211B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565820 _FUN_00565820@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565820(exe_l::Lk212B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005658A0 _FUN_005658a0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005658a0(exe_l::Lk214F* p, float v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565920 _FUN_00565920@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565920(exe_l::Lk219B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005659A0 _FUN_005659a0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005659a0(exe_l::Lk21AB* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005659E0 _FUN_005659e0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005659e0(exe_l::Lk21CD* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565A60 _FUN_00565a60@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565a60(exe_l::Lk220B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565AE0 _FUN_00565ae0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565ae0(exe_l::Lk221B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565B60 _FUN_00565b60@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565b60(exe_l::Lk222B* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565BE0 _FUN_00565be0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565be0(exe_l::Lk223B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565C60 _FUN_00565c60@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565c60(exe_l::Lk224B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565CE0 _FUN_00565ce0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565ce0(exe_l::Lk225B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565D60 _FUN_00565d60@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565d60(exe_l::Lk228B* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565DE0 _FUN_00565de0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565de0(exe_l::Lk229B* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565E60 _FUN_00565e60@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565e60(exe_l::Lk226B* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565EE0 _FUN_00565ee0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565ee0(exe_l::Lk227B* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565F60 _FUN_00565f60@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565f60(exe_l::Lk22AB* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00565FE0 _FUN_00565fe0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00565fe0(exe_l::Lk22BB* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566060 _FUN_00566060@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566060(exe_l::Lk22CD* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005660E0 _FUN_005660e0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005660e0(exe_l::Lk230B* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566160 _FUN_00566160@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566160(exe_l::Lk231B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005661E0 _FUN_005661e0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005661e0(exe_l::Lk232B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566260 _FUN_00566260@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566260(exe_l::Lk233B* p, u8 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005662E0 _FUN_005662e0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005662e0(exe_l::Lk234D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566360 _FUN_00566360@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566360(exe_l::Lk46DB* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566420 _FUN_00566420@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566420(exe_l::Lk438B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566460 _FUN_00566460@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566460(exe_l::Lk439B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005664A0 _FUN_005664a0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005664a0(exe_l::Lk43CD* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005664E0 _FUN_005664e0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005664e0(exe_l::Lk440D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566560 _FUN_00566560@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566560(exe_l::Lk444B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005665E0 _FUN_005665e0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005665e0(exe_l::Lk448D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566620 _FUN_00566620@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566620(exe_l::Lk44CB* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005666A0 _FUN_005666a0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005666a0(exe_l::Lk450D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566720 _FUN_00566720@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566720(exe_l::Lk454D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005667A0 _FUN_005667a0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005667a0(exe_l::Lk458D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566820 _FUN_00566820@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566820(exe_l::Lk45CD* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005668A0 _FUN_005668a0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005668a0(exe_l::Lk460B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566920 _FUN_00566920@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566920(exe_l::Lk461B* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005669A0 _FUN_005669a0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005669a0(exe_l::Lk464D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566A20 _FUN_00566a20@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566a20(exe_l::Lk468D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566AA0 _FUN_00566aa0@4 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566aa0(exe_l::Lk46CB* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566AE0 _FUN_00566ae0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566ae0(exe_l::Lk470D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566B60 _FUN_00566b60@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566b60(exe_l::Lk474D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566C60 _FUN_00566c60@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566c60(exe_l::Lk47CD* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566CE0 _FUN_00566ce0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566ce0(exe_l::Lk480D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566D60 _FUN_00566d60@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566d60(exe_l::Lk484D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566DE0 _FUN_00566de0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566de0(exe_l::Lk488D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566E60 _FUN_00566e60@4 size=60
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x25 DIR32 _g_exe_00a92060
// RELOC: 0x2f DIR32 _g_exe_00ccc2d0
// RELOC: 0x35 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566e60(exe_l::Lk48CD* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = (s32)&g_exe_00a92060;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566EE0 _FUN_00566ee0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566ee0(exe_l::Lk490D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566F60 _FUN_00566f60@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566f60(exe_l::Lk494D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00566FE0 _FUN_00566fe0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00566fe0(exe_l::Lk498D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00567060 _FUN_00567060@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00567060(exe_l::Lk49CD* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005670E0 _FUN_005670e0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005670e0(exe_l::Lk4A0D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00567160 _FUN_00567160@4 size=60
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x25 DIR32 _g_exe_00afd9d0
// RELOC: 0x2f DIR32 _g_exe_00ccc2d0
// RELOC: 0x35 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00567160(exe_l::Lk4A4D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = (s32)&g_exe_00afd9d0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005671E0 _FUN_005671e0@4 size=60
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2f DIR32 _g_exe_00ccc2d0
// RELOC: 0x35 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005671e0(exe_l::Lk4A8D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00567260 _FUN_00567260@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00567260(exe_l::Lk4ACD* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005672E0 _FUN_005672e0@4 size=60
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2f DIR32 _g_exe_00ccc2d0
// RELOC: 0x35 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005672e0(exe_l::Lk4B0D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00567360 _FUN_00567360@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00567360(exe_l::Lk4B4D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005673E0 _FUN_005673e0@4 size=60
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2f DIR32 _g_exe_00ccc2d0
// RELOC: 0x35 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005673e0(exe_l::Lk4B8D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00567460 _FUN_00567460@4 size=60
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2f DIR32 _g_exe_00ccc2d0
// RELOC: 0x35 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00567460(exe_l::Lk4BCD* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005674E0 _FUN_005674e0@4 size=60
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2f DIR32 _g_exe_00ccc2d0
// RELOC: 0x35 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005674e0(exe_l::Lk4C0D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00567560 _FUN_00567560@4 size=60
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2f DIR32 _g_exe_00ccc2d0
// RELOC: 0x35 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00567560(exe_l::Lk4C4D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005675E0 _FUN_005675e0@4 size=60
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2f DIR32 _g_exe_00ccc2d0
// RELOC: 0x35 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005675e0(exe_l::Lk4C8D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00567660 _FUN_00567660@4 size=60
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2f DIR32 _g_exe_00ccc2d0
// RELOC: 0x35 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00567660(exe_l::Lk4CCD* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005676E0 _FUN_005676e0@4 size=60
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2f DIR32 _g_exe_00ccc2d0
// RELOC: 0x35 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005676e0(exe_l::Lk4D0D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00567760 _FUN_00567760@4 size=60
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2f DIR32 _g_exe_00ccc2d0
// RELOC: 0x35 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00567760(exe_l::Lk4D4D* p) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = 0;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x005677E0 _FUN_005677e0@8 size=57
// RELOC: 0x2 DIR32 _g_exe_00caab17
// RELOC: 0xa DIR32 _g_exe_00ccc2d0
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x16 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_005677e0(exe_l::Lk6E0D* p, s32 v) {
    if (g_exe_00caab17) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m_val = v;
    if (g_exe_00caab17) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}


// ---------------------------------------------------------------------------
// NVAPI module acquire: initialize the loader, drop the cached reference on
// success, and normalize "not found" (-0xe) to 0.  /Od body (frame pointer,
// stack slots), like the other NVAPI helpers in this range.
// ---------------------------------------------------------------------------

#pragma optimize("", off)

// FUNCTION: SpinTires.exe 0x0057b7a0 _FUN_0057b7a0 size=62
// RELOC: 0xb REL32 _FUN_0057ba50
// RELOC: 0x2a DIR32 _g_exe_00cb9b34
// RELOC: 0x33 DIR32 _g_exe_00cb9b34
extern "C" int __cdecl FUN_0057b7a0(void) {
    void* hmod;
    int r = FUN_0057ba50(&hmod);
    if (r == -0xe) {
        r = 0;
    }
    if (r == 0) {
        g_exe_00cb9b34[0] = g_exe_00cb9b34[0] - 1;
    }
    return r;
}

#pragma optimize("", on)

// Wave 28 exact-twin leads 0x00563380 / 0x00563410 (both 6B:
// `mov ecx,[eax]; lea eax,[ecx+edx*4]; ret`) are LTCG-ABI wall: EAX (base)
// and EDX (index) are live-in registers that no standard C++ ABI places there.


// === WAVE 31 EXACT-TWIN HARVEST (exe_l) ===
#define W31_CTOR_FAST_A(Cls, InitFn)                            \
    namespace exe_l_w31 {                                       \
    struct Cls { void* Init(u32 flags); };                      \
    void* Cls::Init(u32 flags) {                                \
        InitFn();                                               \
        if (flags & 1) {                                        \
            ::operator delete(this);                            \
        }                                                       \
        return this;                                            \
    }                                                           \
    }

extern "C" void __cdecl FUN_00a551f0(void);
extern "C" void __cdecl FUN_00a52b60(void);
extern "C" void __cdecl FUN_00a4f690(void);

// FUNCTION: SpinTires.exe 0x00562f70 ?Init@CtorFastA_00562f70@exe_l_w31@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_00a4d6e0@4
// RELOC: 0x11 REL32 _FUN_00593f9a
W31_CTOR_FAST_A(CtorFastA_00562f70, FUN_00a4d6e0)

// FUNCTION: SpinTires.exe 0x005630d0 ?Init@CtorFastA_005630d0@exe_l_w31@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_00a551f0@4
// RELOC: 0x11 REL32 _FUN_00593f9a
W31_CTOR_FAST_A(CtorFastA_005630d0, FUN_00a551f0)

// FUNCTION: SpinTires.exe 0x00563160 ?Init@CtorFastA_00563160@exe_l_w31@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_00a4d6e0@4
// RELOC: 0x11 REL32 _FUN_00593f9a
W31_CTOR_FAST_A(CtorFastA_00563160, FUN_00a4d6e0)

// FUNCTION: SpinTires.exe 0x005631c0 ?Init@CtorFastA_005631c0@exe_l_w31@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_00a52b60@4
// RELOC: 0x11 REL32 _FUN_00593f9a
W31_CTOR_FAST_A(CtorFastA_005631c0, FUN_00a52b60)

// FUNCTION: SpinTires.exe 0x005631e0 ?Init@CtorFastA_005631e0@exe_l_w31@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_00a4f690@4
// RELOC: 0x11 REL32 _FUN_00593f9a
W31_CTOR_FAST_A(CtorFastA_005631e0, FUN_00a4f690)

// ===========================================================================
// Wave 39 exact-twin harvest: overflow-checked vector allocators
// (exe_w38::AllocChecked<Stride, Tag>::Alloc from exe/exe_w38_misc.h).
// ===========================================================================
#include "exe/exe_w38_misc.h"

// FUNCTION: SpinTires.exe 0x00562750 ?Alloc@?$AllocChecked@$0BA@$0EJM@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 1180>;
// FUNCTION: SpinTires.exe 0x005627d0 ?Alloc@?$AllocChecked@$0BM@$0EJN@@exe_w38@@SIPAXI@Z size=86
template struct exe_w38::AllocChecked<28, 1181>;
// FUNCTION: SpinTires.exe 0x00562860 ?Alloc@?$AllocChecked@$0BM@$0EJO@@exe_w38@@SIPAXI@Z size=86
template struct exe_w38::AllocChecked<28, 1182>;
// FUNCTION: SpinTires.exe 0x00575d60 ?Alloc@?$AllocChecked@$03$0EJP@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1183>;
// FUNCTION: SpinTires.exe 0x00575e80 ?Alloc@?$AllocChecked@$03$0EKA@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1184>;
// FUNCTION: SpinTires.exe 0x00575f70 ?Alloc@?$AllocChecked@$03$0EKB@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1185>;

// Wave 40: unindexed AllocChecked<4, Tag>::Alloc twins (same 80 B shape as
// 0x00575d60 [100%]; missed by raw-byte twin scanning because functions.tsv
// has no entries at these two VAs).
// FUNCTION: SpinTires.exe 0x00560ac0 ?Alloc@?$AllocChecked@$03$0EKC@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1186>;
// FUNCTION: SpinTires.exe 0x00560b50 ?Alloc@?$AllocChecked@$03$0EKD@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1187>;

// Wave 40 blocked near-match: 0x00567b20 (28 B, 55.0% MATCH, same residue as
// 0x00a450e0 in exe_ay). Target loads `mov edi,[0x00ccc654]; test edi,edi`
// and keeps `p` in EDI across `call FUN_00567aa0` (LTCG custom-register
// input), while single-TU MSVC 9 emits `cmpl $0,[g]` first; first differing
// instruction at 0x00 `cmpl $0x0,0x0` vs target `pushl %edi`.
extern "C" void* g_EL_00CCC654; // SpinTires.exe 0x00ccc654
extern "C" void __cdecl FUN_00567aa0();

// FUNCTION: SpinTires.exe 0x00567b20 _FUN_00567b20 size=28
// RELOC: 0x3 DIR32 _g_EL_00CCC654
// RELOC: 0xc REL32 _FUN_00567aa0
// RELOC: 0x12 DIR32 _g_EL_00CCC654
extern "C" void __cdecl FUN_00567b20() {
    void* p = g_EL_00CCC654;
    if (p != 0) {
        FUN_00567aa0();
        g_EL_00CCC654 = 0;
    }
}
