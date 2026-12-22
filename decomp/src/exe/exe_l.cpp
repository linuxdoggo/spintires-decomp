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
// ---------------------------------------------------------------------------

#pragma optimize("", off)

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
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00560be0 @FUN_00560be0@4 size=7
extern "C" u8 __fastcall FUN_00560be0(u32 v) {
    return ((const u8*)&v)[3];
}

// FUNCTION: SpinTires.exe 0x00560c30 @FUN_00560c30@4 size=7
extern "C" u8 __fastcall FUN_00560c30(u32 v) {
    return ((const u8*)&v)[3];
}

// FUNCTION: SpinTires.exe 0x00560cb0 @FUN_00560cb0@4 size=7
extern "C" u8 __fastcall FUN_00560cb0(u32 v) {
    return ((const u8*)&v)[3];
}

// FUNCTION: SpinTires.exe 0x00560d50 @FUN_00560d50@4 size=7
extern "C" u8 __fastcall FUN_00560d50(u32 v) {
    return ((const u8*)&v)[3];
}

// FUNCTION: SpinTires.exe 0x00577ba0 @FUN_00577ba0@4 size=7
extern "C" u8 __fastcall FUN_00577ba0(u32 v) {
    return ((const u8*)&v)[3];
}

// FUNCTION: SpinTires.exe 0x00577bd0 @FUN_00577bd0@4 size=7
extern "C" u8 __fastcall FUN_00577bd0(u32 v) {
    return ((const u8*)&v)[3];
}

// FUNCTION: SpinTires.exe 0x00577c10 @FUN_00577c10@4 size=7
extern "C" u8 __fastcall FUN_00577c10(u32 v) {
    return ((const u8*)&v)[3];
}

// FUNCTION: SpinTires.exe 0x00577cf0 @FUN_00577cf0@4 size=7
extern "C" u8 __fastcall FUN_00577cf0(u32 v) {
    return ((const u8*)&v)[3];
}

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

#pragma optimize("y", off)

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

#pragma optimize("y", on)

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
