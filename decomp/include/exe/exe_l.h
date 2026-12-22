#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00560000..0x0057ffff clean ABI leaves (unit exe/exe_l).
//
// This range is a fresh frontier (no Wave 10 ownership): mostly small
// accessors, COM E_NOTIMPL stubs, byte-swap helpers and refcount releases.
// The 0x00570000 half has lower function density. As in the other exe
// units, whole-program (/GL + /LTCG) block helpers with custom register
// inputs are NOT annotated here; see the "LTCG custom-register blockers"
// note in exe_l.cpp for the per-function evidence.
// ---------------------------------------------------------------------------

namespace exe_l {

// ---------------------------------------------------------------------------
// Sentinel / zero tests: `return m_f == 0;` (9 B each).
// Two classes with the flag at +0x18 (0x005610d0 / 0x00561430) and two with
// the flag at +0x1c (0x00571a70 / 0x00571e30).
// ---------------------------------------------------------------------------

struct Flag18A {
    u8 m_pad00[0x18];  // +0x00..+0x17
    s32 m_flag;        // +0x18
    bool isZero() const;
};
DECOMP_OFFSET_ASSERT(Flag18A, m_flag, 0x18);

struct Flag18B {
    u8 m_pad00[0x18];  // +0x00..+0x17
    s32 m_flag;        // +0x18
    bool isZero() const;
};
DECOMP_OFFSET_ASSERT(Flag18B, m_flag, 0x18);

struct Flag1cA {
    u8 m_pad00[0x1C];  // +0x00..+0x1B
    s32 m_flag;        // +0x1C
    bool isZero() const;
};
DECOMP_OFFSET_ASSERT(Flag1cA, m_flag, 0x1C);

struct Flag1cB {
    u8 m_pad00[0x1C];  // +0x00..+0x1B
    s32 m_flag;        // +0x1C
    bool isZero() const;
};
DECOMP_OFFSET_ASSERT(Flag1cB, m_flag, 0x1C);

// ---------------------------------------------------------------------------
// Take-and-clear accessor at 0x00568f60: returns the pointer at +0x00 and
// zeroes the slot.
// ---------------------------------------------------------------------------

struct SlotTake {
    void* m_ptr;    // +0x00
    void* take();
};
DECOMP_OFFSET_ASSERT(SlotTake, m_ptr, 0x00);

// ---------------------------------------------------------------------------
// 8-byte-element array size: (last - first) >> 3 (0x0056b6f0) and the
// 4-byte-element IsEmpty: ((last - first) & ~3) == 0 (0x00571bb0).
// ---------------------------------------------------------------------------

struct Arr8L {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_first;        // +0x04
    s32 m_last;         // +0x08
    int size() const;
};
DECOMP_OFFSET_ASSERT(Arr8L, m_first, 0x04);
DECOMP_OFFSET_ASSERT(Arr8L, m_last, 0x08);

struct Arr4L {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    s32 m_first;        // +0x0C
    s32 m_last;         // +0x10
    int isEmpty() const;
};
DECOMP_OFFSET_ASSERT(Arr4L, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4L, m_last, 0x10);

// ---------------------------------------------------------------------------
// Linear-search table (0x005634d0 / 0x00568450 / 0x00568490, identical
// bodies - /OPT:ICF folds): the first matching s32 element of m_arr is
// located, comparing against *key; -1 when absent or the guard checks
// fail. See exe_l.cpp for the LTCG guard-residue note.
// ---------------------------------------------------------------------------

struct TableA {
    s32 m_arr;     // +0x00 (base of the s32 element array)
    s32 m_count;   // +0x04
    int find(const s32* key) const;
};
DECOMP_OFFSET_ASSERT(TableA, m_arr, 0x00);
DECOMP_OFFSET_ASSERT(TableA, m_count, 0x04);

struct TableB {
    s32 m_arr;     // +0x00
    s32 m_count;   // +0x04
    int find(const s32* key) const;
};
DECOMP_OFFSET_ASSERT(TableB, m_arr, 0x00);
DECOMP_OFFSET_ASSERT(TableB, m_count, 0x04);

struct TableC {
    s32 m_arr;     // +0x00
    s32 m_count;   // +0x04
    int find(const s32* key) const;
};
DECOMP_OFFSET_ASSERT(TableC, m_arr, 0x00);
DECOMP_OFFSET_ASSERT(TableC, m_count, 0x04);

// ---------------------------------------------------------------------------
// Refcount release pair (0x00571aa0 / 0x00571f00): if m_refs != 0 it is
// decremented and field +0x18 is cleared when it reaches zero. Same LTCG
// `add eax,-1` isel residue as exe/exe_c RefA/RefB (92.5%).
// ---------------------------------------------------------------------------

struct RefL1 {
    u8 m_pad00[0x18];  // +0x00..+0x17
    void* m_ptr;       // +0x18
    u32 m_refs;        // +0x1C
    void release();
};
DECOMP_OFFSET_ASSERT(RefL1, m_ptr, 0x18);
DECOMP_OFFSET_ASSERT(RefL1, m_refs, 0x1C);

struct RefL2 {
    u8 m_pad00[0x18];  // +0x00..+0x17
    void* m_ptr;       // +0x18
    u32 m_refs;        // +0x1C
    void release();
};
DECOMP_OFFSET_ASSERT(RefL2, m_ptr, 0x18);
DECOMP_OFFSET_ASSERT(RefL2, m_refs, 0x1C);

// ---------------------------------------------------------------------------
// Object with (lo at +0x00, hi at +0x08) used by the fastcall difference
// helper at 0x00577df0: hi(b) - hi(a) - lo(a) + lo(b).
// ---------------------------------------------------------------------------

struct PairL {
    s32 m_lo;      // +0x00
    s32 m_pad04;   // +0x04
    s32 m_hi;      // +0x08
};
DECOMP_OFFSET_ASSERT(PairL, m_lo, 0x00);
DECOMP_OFFSET_ASSERT(PairL, m_hi, 0x08);

// ---------------------------------------------------------------------------
// 12-byte record filled by the fastcall helper at 0x0056b070.
// ---------------------------------------------------------------------------

struct RetB70 {
    s32 m_b;      // +0x00 (copies the edx argument)
    u8 m_flag;    // +0x04 (set to 1)
    u8 m_pad05[3];
    s32 m_diff;   // +0x08 (ecx argument minus edx argument)
};
DECOMP_OFFSET_ASSERT(RetB70, m_b, 0x00);
DECOMP_OFFSET_ASSERT(RetB70, m_flag, 0x04);
DECOMP_OFFSET_ASSERT(RetB70, m_diff, 0x08);

// ---------------------------------------------------------------------------
// 12-byte object initialized by the fastcall helper at 0x0056b0e0
// (vtable-ish pointer store + two zero fields).
// ---------------------------------------------------------------------------

struct ObjE0 {
    void* m_vt;    // +0x00 (receives 0x00c4fb48)
    u8 m_flag;     // +0x04 (zeroed)
    u8 m_pad05[3];
    s32 m_x;       // +0x08 (zeroed)
};
DECOMP_OFFSET_ASSERT(ObjE0, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(ObjE0, m_flag, 0x04);
DECOMP_OFFSET_ASSERT(ObjE0, m_x, 0x08);

// ---------------------------------------------------------------------------
// Owner object for the /Od-style accessor at 0x0057b810: an offset at
// +0x3c selects two sub-records whose fields feed a global 8-byte-stride
// table row.
// ---------------------------------------------------------------------------

struct Owner810 {
    u8 m_pad00[0x3C];  // +0x00..+0x3B
    s32 m_off;         // +0x3C
};
DECOMP_OFFSET_ASSERT(Owner810, m_off, 0x3C);

// Global row table written by 0x0057b810 (8-byte stride: s32 pair).
struct RowL {
    s32 m_a;   // +0x00
    s32 m_b;   // +0x04
};
DECOMP_OFFSET_ASSERT(RowL, m_a, 0x00);
DECOMP_OFFSET_ASSERT(RowL, m_b, 0x04);

// ---------------------------------------------------------------------------
// thiscall byte-field accessors: 4 B getters (`mov al, [ecx+N]; ret`) and
// 10 B setters (`mov al, [esp+4]; mov [ecx+N], al; ret 4`).
// ---------------------------------------------------------------------------

struct Byte3cPair {
    u8 m_pad00[0x3C];  // +0x00..+0x3B
    u8 m_val;          // +0x3C
    u8 get() const;
    void set(u8 v);
};
DECOMP_OFFSET_ASSERT(Byte3cPair, m_val, 0x3C);

struct Byte04Pair {
    u8 m_pad00[0x04];  // +0x00..+0x03
    u8 m_val;          // +0x04
    u8 get() const;
    void set(u8 v);
};
DECOMP_OFFSET_ASSERT(Byte04Pair, m_val, 0x04);

struct Byte50 {
    u8 m_pad00[0x50];  // +0x00..+0x4F
    u8 m_val;          // +0x50
    u8 get() const;
};
DECOMP_OFFSET_ASSERT(Byte50, m_val, 0x50);

// ---------------------------------------------------------------------------
// thiscall flag setters (5 B: `mov byte [ecx+N], imm; ret`).
// ---------------------------------------------------------------------------

struct Flag06 {
    u8 m_pad00[0x06];  // +0x00..+0x05
    u8 m_flag;         // +0x06
    void set1();
    void set0();
};
DECOMP_OFFSET_ASSERT(Flag06, m_flag, 0x06);

struct Flag05 {
    u8 m_pad00[0x05];  // +0x00..+0x04
    u8 m_flag;         // +0x05
    void set1();
    void set0();
};
DECOMP_OFFSET_ASSERT(Flag05, m_flag, 0x05);

// ---------------------------------------------------------------------------
// Two-byte-flag predicates (21 B each, identical bodies - /OPT:ICF folds):
// `return m_flag4 && m_flag3c;`.
// ---------------------------------------------------------------------------

struct BoolPairA {
    u8 m_pad00[0x04];  // +0x00..+0x03
    u8 m_flag4;        // +0x04
    u8 m_pad05[0x37];  // +0x05..+0x3B
    u8 m_flag3c;       // +0x3C
    bool valid() const;
};
DECOMP_OFFSET_ASSERT(BoolPairA, m_flag4, 0x04);
DECOMP_OFFSET_ASSERT(BoolPairA, m_flag3c, 0x3C);

struct BoolPairB {
    u8 m_pad00[0x04];  // +0x00..+0x03
    u8 m_flag4;        // +0x04
    u8 m_pad05[0x37];  // +0x05..+0x3B
    u8 m_flag3c;       // +0x3C
    bool valid() const;
};
DECOMP_OFFSET_ASSERT(BoolPairB, m_flag4, 0x04);
DECOMP_OFFSET_ASSERT(BoolPairB, m_flag3c, 0x3C);

struct BoolPairC {
    u8 m_pad00[0x04];  // +0x00..+0x03
    u8 m_flag4;        // +0x04
    u8 m_pad05[0x37];  // +0x05..+0x3B
    u8 m_flag3c;       // +0x3C
    bool valid() const;
};
DECOMP_OFFSET_ASSERT(BoolPairC, m_flag4, 0x04);
DECOMP_OFFSET_ASSERT(BoolPairC, m_flag3c, 0x3C);

struct BoolPairD {
    u8 m_pad00[0x04];  // +0x00..+0x03
    u8 m_flag4;        // +0x04
    u8 m_pad05[0x37];  // +0x05..+0x3B
    u8 m_flag3c;       // +0x3C
    bool valid() const;
};
DECOMP_OFFSET_ASSERT(BoolPairD, m_flag4, 0x04);
DECOMP_OFFSET_ASSERT(BoolPairD, m_flag3c, 0x3C);

struct BoolPairE {
    u8 m_pad00[0x04];  // +0x00..+0x03
    u8 m_flag4;        // +0x04
    u8 m_pad05[0x37];  // +0x05..+0x3B
    u8 m_flag3c;       // +0x3C
    bool valid() const;
};
DECOMP_OFFSET_ASSERT(BoolPairE, m_flag4, 0x04);
DECOMP_OFFSET_ASSERT(BoolPairE, m_flag3c, 0x3C);

// ---------------------------------------------------------------------------
// Span accessors: difference / sum of two s32 fields.
// ---------------------------------------------------------------------------

struct Span08 {
    s32 m_a;       // +0x00
    s32 m_pad04;   // +0x04
    s32 m_b;       // +0x08
    int delta() const;
    int sum() const;
};
DECOMP_OFFSET_ASSERT(Span08, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Span08, m_b, 0x08);

struct Span4c {
    s32 m_pad00;   // +0x00
    s32 m_a;       // +0x04
    s32 m_pad08;   // +0x08
    s32 m_b;       // +0x0C
    int delta() const;
};
DECOMP_OFFSET_ASSERT(Span4c, m_a, 0x04);
DECOMP_OFFSET_ASSERT(Span4c, m_b, 0x0C);

// ---------------------------------------------------------------------------
// Wide field setter at +0x134 (13 B: `mov eax, [esp+4]; mov [ecx+0x134], eax;
// ret 4`).
// ---------------------------------------------------------------------------

struct Wide134 {
    u8 m_pad00[0x134];  // +0x00..+0x133
    u32 m_val;          // +0x134
    void set(u32 v);
};
DECOMP_OFFSET_ASSERT(Wide134, m_val, 0x134);

// ---------------------------------------------------------------------------
// Vtable-pointer store (7 B: `mov dword [ecx], offset <vtbl>; ret`).
// ---------------------------------------------------------------------------

struct VtL {
    void* m_vt;   // +0x00
    void init();
};
DECOMP_OFFSET_ASSERT(VtL, m_vt, 0x00);

// ---------------------------------------------------------------------------
// Callback pair invoked by 0x00568f50: `if (m_obj) m_fn(m_obj);`.
// ---------------------------------------------------------------------------

struct CallbackPair {
    void* m_obj;                    // +0x00
    void (__cdecl* m_fn)(void*);     // +0x04
    void invoke();
};
DECOMP_OFFSET_ASSERT(CallbackPair, m_obj, 0x00);
DECOMP_OFFSET_ASSERT(CallbackPair, m_fn, 0x04);

// ---------------------------------------------------------------------------
// Inline-array owner cleared by 0x00576020: when the last pointer does not
// point at the inline element at +0x0c, the last element is released.
// ---------------------------------------------------------------------------

struct InlineList {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    u8 m_inline;       // +0x0C
    u8 m_pad0d[0x07];  // +0x0D..+0x13
    void* m_last;      // +0x14
    void clear();
};
DECOMP_OFFSET_ASSERT(InlineList, m_inline, 0x0C);
DECOMP_OFFSET_ASSERT(InlineList, m_last, 0x14);

// ---------------------------------------------------------------------------
// RECT owner: contains() forwards to USER32 PtInRect on the rect at +0x40.
// ---------------------------------------------------------------------------

struct PointL {
    int x;   // +0x00
    int y;   // +0x04
};
DECOMP_SIZE_ASSERT(PointL, 0x08);

struct RectL {
    int left;    // +0x00
    int top;     // +0x04
    int right;   // +0x08
    int bottom;  // +0x0C
};
DECOMP_SIZE_ASSERT(RectL, 0x10);

struct RectOwnerA {
    u8 m_pad00[0x40];  // +0x00..+0x3F
    RectL m_rect;      // +0x40
    int contains(PointL pt) const;
};
DECOMP_OFFSET_ASSERT(RectOwnerA, m_rect, 0x40);

struct RectOwnerB {
    u8 m_pad00[0x40];  // +0x00..+0x3F
    RectL m_rect;      // +0x40
    int contains(PointL pt) const;
};
DECOMP_OFFSET_ASSERT(RectOwnerB, m_rect, 0x40);

// ---------------------------------------------------------------------------
// Lock-guarded singleton fields (see the lock-guarded accessors in exe_l.cpp):
// one struct per (offset, access width) observed in the family.
// ---------------------------------------------------------------------------

struct Locked08 {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_val;         // +0x08
};
DECOMP_OFFSET_ASSERT(Locked08, m_val, 0x08);

struct Locked1a8 {
    u8 m_pad00[0x1A8];  // +0x00..+0x1A7
    u8 m_val;           // +0x1A8
};
DECOMP_OFFSET_ASSERT(Locked1a8, m_val, 0x1A8);

struct Locked1e0 {
    u8 m_pad00[0x1E0];  // +0x00..+0x1DF
    u8 m_val;           // +0x1E0
};
DECOMP_OFFSET_ASSERT(Locked1e0, m_val, 0x1E0);

struct Locked1b0d {
    u8 m_pad00[0x1B0];  // +0x00..+0x1AF
    double m_val;       // +0x1B0
};
DECOMP_OFFSET_ASSERT(Locked1b0d, m_val, 0x1B0);

struct Locked1c0f {
    u8 m_pad00[0x1C0];  // +0x00..+0x1BF
    float m_val;        // +0x1C0
};
DECOMP_OFFSET_ASSERT(Locked1c0f, m_val, 0x1C0);

struct Locked478 {
    u8 m_pad00[0x478];  // +0x00..+0x477
    void* m_vt;         // +0x478
};
DECOMP_OFFSET_ASSERT(Locked478, m_vt, 0x478);


// ---------------------------------------------------------------------------
// Lock-guarded singleton fields (getter family): one struct per
// (offset, access type) observed. See the accessors in exe_l.cpp.
// ---------------------------------------------------------------------------

struct Lk004D {
    u8 m_pad00[0x4];  // +0x00..+0x3
    s32 m_val;  // +0x4
};
DECOMP_OFFSET_ASSERT(Lk004D, m_val, 0x4);

struct Lk15CD {
    u8 m_pad00[0x15C];  // +0x00..+0x15B
    s32 m_val;  // +0x15C
};
DECOMP_OFFSET_ASSERT(Lk15CD, m_val, 0x15C);

struct Lk160D {
    u8 m_pad00[0x160];  // +0x00..+0x15F
    s32 m_val;  // +0x160
};
DECOMP_OFFSET_ASSERT(Lk160D, m_val, 0x160);

struct Lk164D {
    u8 m_pad00[0x164];  // +0x00..+0x163
    s32 m_val;  // +0x164
};
DECOMP_OFFSET_ASSERT(Lk164D, m_val, 0x164);

struct Lk168D {
    u8 m_pad00[0x168];  // +0x00..+0x167
    s32 m_val;  // +0x168
};
DECOMP_OFFSET_ASSERT(Lk168D, m_val, 0x168);

struct Lk16CD {
    u8 m_pad00[0x16C];  // +0x00..+0x16B
    s32 m_val;  // +0x16C
};
DECOMP_OFFSET_ASSERT(Lk16CD, m_val, 0x16C);

struct Lk174D {
    u8 m_pad00[0x174];  // +0x00..+0x173
    s32 m_val;  // +0x174
};
DECOMP_OFFSET_ASSERT(Lk174D, m_val, 0x174);

struct Lk178D {
    u8 m_pad00[0x178];  // +0x00..+0x177
    s32 m_val;  // +0x178
};
DECOMP_OFFSET_ASSERT(Lk178D, m_val, 0x178);

struct Lk1C4D {
    u8 m_pad00[0x1C4];  // +0x00..+0x1C3
    s32 m_val;  // +0x1C4
};
DECOMP_OFFSET_ASSERT(Lk1C4D, m_val, 0x1C4);

struct Lk1D0D {
    u8 m_pad00[0x1D0];  // +0x00..+0x1CF
    s32 m_val;  // +0x1D0
};
DECOMP_OFFSET_ASSERT(Lk1D0D, m_val, 0x1D0);

struct Lk1D8D {
    u8 m_pad00[0x1D8];  // +0x00..+0x1D7
    s32 m_val;  // +0x1D8
};
DECOMP_OFFSET_ASSERT(Lk1D8D, m_val, 0x1D8);

struct Lk1DCD {
    u8 m_pad00[0x1DC];  // +0x00..+0x1DB
    s32 m_val;  // +0x1DC
};
DECOMP_OFFSET_ASSERT(Lk1DCD, m_val, 0x1DC);

struct Lk21CD {
    u8 m_pad00[0x21C];  // +0x00..+0x21B
    s32 m_val;  // +0x21C
};
DECOMP_OFFSET_ASSERT(Lk21CD, m_val, 0x21C);

struct Lk22CD {
    u8 m_pad00[0x22C];  // +0x00..+0x22B
    s32 m_val;  // +0x22C
};
DECOMP_OFFSET_ASSERT(Lk22CD, m_val, 0x22C);

struct Lk234D {
    u8 m_pad00[0x234];  // +0x00..+0x233
    s32 m_val;  // +0x234
};
DECOMP_OFFSET_ASSERT(Lk234D, m_val, 0x234);

struct Lk440D {
    u8 m_pad00[0x440];  // +0x00..+0x43F
    s32 m_val;  // +0x440
};
DECOMP_OFFSET_ASSERT(Lk440D, m_val, 0x440);

struct Lk450D {
    u8 m_pad00[0x450];  // +0x00..+0x44F
    s32 m_val;  // +0x450
};
DECOMP_OFFSET_ASSERT(Lk450D, m_val, 0x450);

struct Lk454D {
    u8 m_pad00[0x454];  // +0x00..+0x453
    s32 m_val;  // +0x454
};
DECOMP_OFFSET_ASSERT(Lk454D, m_val, 0x454);

struct Lk458D {
    u8 m_pad00[0x458];  // +0x00..+0x457
    s32 m_val;  // +0x458
};
DECOMP_OFFSET_ASSERT(Lk458D, m_val, 0x458);

struct Lk45CD {
    u8 m_pad00[0x45C];  // +0x00..+0x45B
    s32 m_val;  // +0x45C
};
DECOMP_OFFSET_ASSERT(Lk45CD, m_val, 0x45C);

struct Lk464D {
    u8 m_pad00[0x464];  // +0x00..+0x463
    s32 m_val;  // +0x464
};
DECOMP_OFFSET_ASSERT(Lk464D, m_val, 0x464);

struct Lk468D {
    u8 m_pad00[0x468];  // +0x00..+0x467
    s32 m_val;  // +0x468
};
DECOMP_OFFSET_ASSERT(Lk468D, m_val, 0x468);

struct Lk470D {
    u8 m_pad00[0x470];  // +0x00..+0x46F
    s32 m_val;  // +0x470
};
DECOMP_OFFSET_ASSERT(Lk470D, m_val, 0x470);

struct Lk474D {
    u8 m_pad00[0x474];  // +0x00..+0x473
    s32 m_val;  // +0x474
};
DECOMP_OFFSET_ASSERT(Lk474D, m_val, 0x474);

struct Lk478D {
    u8 m_pad00[0x478];  // +0x00..+0x477
    s32 m_val;  // +0x478
};
DECOMP_OFFSET_ASSERT(Lk478D, m_val, 0x478);

struct Lk47CD {
    u8 m_pad00[0x47C];  // +0x00..+0x47B
    s32 m_val;  // +0x47C
};
DECOMP_OFFSET_ASSERT(Lk47CD, m_val, 0x47C);

struct Lk480D {
    u8 m_pad00[0x480];  // +0x00..+0x47F
    s32 m_val;  // +0x480
};
DECOMP_OFFSET_ASSERT(Lk480D, m_val, 0x480);

struct Lk484D {
    u8 m_pad00[0x484];  // +0x00..+0x483
    s32 m_val;  // +0x484
};
DECOMP_OFFSET_ASSERT(Lk484D, m_val, 0x484);

struct Lk488D {
    u8 m_pad00[0x488];  // +0x00..+0x487
    s32 m_val;  // +0x488
};
DECOMP_OFFSET_ASSERT(Lk488D, m_val, 0x488);

struct Lk48CD {
    u8 m_pad00[0x48C];  // +0x00..+0x48B
    s32 m_val;  // +0x48C
};
DECOMP_OFFSET_ASSERT(Lk48CD, m_val, 0x48C);

struct Lk490D {
    u8 m_pad00[0x490];  // +0x00..+0x48F
    s32 m_val;  // +0x490
};
DECOMP_OFFSET_ASSERT(Lk490D, m_val, 0x490);

struct Lk494D {
    u8 m_pad00[0x494];  // +0x00..+0x493
    s32 m_val;  // +0x494
};
DECOMP_OFFSET_ASSERT(Lk494D, m_val, 0x494);

struct Lk498D {
    u8 m_pad00[0x498];  // +0x00..+0x497
    s32 m_val;  // +0x498
};
DECOMP_OFFSET_ASSERT(Lk498D, m_val, 0x498);

struct Lk49CD {
    u8 m_pad00[0x49C];  // +0x00..+0x49B
    s32 m_val;  // +0x49C
};
DECOMP_OFFSET_ASSERT(Lk49CD, m_val, 0x49C);

struct Lk4A0D {
    u8 m_pad00[0x4A0];  // +0x00..+0x49F
    s32 m_val;  // +0x4A0
};
DECOMP_OFFSET_ASSERT(Lk4A0D, m_val, 0x4A0);

struct Lk4A4D {
    u8 m_pad00[0x4A4];  // +0x00..+0x4A3
    s32 m_val;  // +0x4A4
};
DECOMP_OFFSET_ASSERT(Lk4A4D, m_val, 0x4A4);

struct Lk4A8D {
    u8 m_pad00[0x4A8];  // +0x00..+0x4A7
    s32 m_val;  // +0x4A8
};
DECOMP_OFFSET_ASSERT(Lk4A8D, m_val, 0x4A8);

struct Lk4ACD {
    u8 m_pad00[0x4AC];  // +0x00..+0x4AB
    s32 m_val;  // +0x4AC
};
DECOMP_OFFSET_ASSERT(Lk4ACD, m_val, 0x4AC);

struct Lk4B0D {
    u8 m_pad00[0x4B0];  // +0x00..+0x4AF
    s32 m_val;  // +0x4B0
};
DECOMP_OFFSET_ASSERT(Lk4B0D, m_val, 0x4B0);

struct Lk4B4D {
    u8 m_pad00[0x4B4];  // +0x00..+0x4B3
    s32 m_val;  // +0x4B4
};
DECOMP_OFFSET_ASSERT(Lk4B4D, m_val, 0x4B4);

struct Lk4B8D {
    u8 m_pad00[0x4B8];  // +0x00..+0x4B7
    s32 m_val;  // +0x4B8
};
DECOMP_OFFSET_ASSERT(Lk4B8D, m_val, 0x4B8);

struct Lk4BCD {
    u8 m_pad00[0x4BC];  // +0x00..+0x4BB
    s32 m_val;  // +0x4BC
};
DECOMP_OFFSET_ASSERT(Lk4BCD, m_val, 0x4BC);

struct Lk4C0D {
    u8 m_pad00[0x4C0];  // +0x00..+0x4BF
    s32 m_val;  // +0x4C0
};
DECOMP_OFFSET_ASSERT(Lk4C0D, m_val, 0x4C0);

struct Lk4C4D {
    u8 m_pad00[0x4C4];  // +0x00..+0x4C3
    s32 m_val;  // +0x4C4
};
DECOMP_OFFSET_ASSERT(Lk4C4D, m_val, 0x4C4);

struct Lk4C8D {
    u8 m_pad00[0x4C8];  // +0x00..+0x4C7
    s32 m_val;  // +0x4C8
};
DECOMP_OFFSET_ASSERT(Lk4C8D, m_val, 0x4C8);

struct Lk4CCD {
    u8 m_pad00[0x4CC];  // +0x00..+0x4CB
    s32 m_val;  // +0x4CC
};
DECOMP_OFFSET_ASSERT(Lk4CCD, m_val, 0x4CC);

struct Lk4D0D {
    u8 m_pad00[0x4D0];  // +0x00..+0x4CF
    s32 m_val;  // +0x4D0
};
DECOMP_OFFSET_ASSERT(Lk4D0D, m_val, 0x4D0);

struct Lk4D4D {
    u8 m_pad00[0x4D4];  // +0x00..+0x4D3
    s32 m_val;  // +0x4D4
};
DECOMP_OFFSET_ASSERT(Lk4D4D, m_val, 0x4D4);

struct Lk6E0D {
    u8 m_pad00[0x6E0];  // +0x00..+0x6DF
    s32 m_val;  // +0x6E0
};
DECOMP_OFFSET_ASSERT(Lk6E0D, m_val, 0x6E0);

struct Lk1A9B {
    u8 m_pad00[0x1A9];  // +0x00..+0x1A8
    u8 m_val;  // +0x1A9
};
DECOMP_OFFSET_ASSERT(Lk1A9B, m_val, 0x1A9);

struct Lk1AAB {
    u8 m_pad00[0x1AA];  // +0x00..+0x1A9
    u8 m_val;  // +0x1AA
};
DECOMP_OFFSET_ASSERT(Lk1AAB, m_val, 0x1AA);

struct Lk1ABB {
    u8 m_pad00[0x1AB];  // +0x00..+0x1AA
    u8 m_val;  // +0x1AB
};
DECOMP_OFFSET_ASSERT(Lk1ABB, m_val, 0x1AB);

struct Lk1ACB {
    u8 m_pad00[0x1AC];  // +0x00..+0x1AB
    u8 m_val;  // +0x1AC
};
DECOMP_OFFSET_ASSERT(Lk1ACB, m_val, 0x1AC);

struct Lk1E0B {
    u8 m_pad00[0x1E0];  // +0x00..+0x1DF
    u8 m_val;  // +0x1E0
};
DECOMP_OFFSET_ASSERT(Lk1E0B, m_val, 0x1E0);

struct Lk1E1B {
    u8 m_pad00[0x1E1];  // +0x00..+0x1E0
    u8 m_val;  // +0x1E1
};
DECOMP_OFFSET_ASSERT(Lk1E1B, m_val, 0x1E1);

struct Lk1E2B {
    u8 m_pad00[0x1E2];  // +0x00..+0x1E1
    u8 m_val;  // +0x1E2
};
DECOMP_OFFSET_ASSERT(Lk1E2B, m_val, 0x1E2);

struct Lk1E3B {
    u8 m_pad00[0x1E3];  // +0x00..+0x1E2
    u8 m_val;  // +0x1E3
};
DECOMP_OFFSET_ASSERT(Lk1E3B, m_val, 0x1E3);

struct Lk20CB {
    u8 m_pad00[0x20C];  // +0x00..+0x20B
    u8 m_val;  // +0x20C
};
DECOMP_OFFSET_ASSERT(Lk20CB, m_val, 0x20C);

struct Lk20DB {
    u8 m_pad00[0x20D];  // +0x00..+0x20C
    u8 m_val;  // +0x20D
};
DECOMP_OFFSET_ASSERT(Lk20DB, m_val, 0x20D);

struct Lk20EB {
    u8 m_pad00[0x20E];  // +0x00..+0x20D
    u8 m_val;  // +0x20E
};
DECOMP_OFFSET_ASSERT(Lk20EB, m_val, 0x20E);

struct Lk20FB {
    u8 m_pad00[0x20F];  // +0x00..+0x20E
    u8 m_val;  // +0x20F
};
DECOMP_OFFSET_ASSERT(Lk20FB, m_val, 0x20F);

struct Lk210B {
    u8 m_pad00[0x210];  // +0x00..+0x20F
    u8 m_val;  // +0x210
};
DECOMP_OFFSET_ASSERT(Lk210B, m_val, 0x210);

struct Lk211B {
    u8 m_pad00[0x211];  // +0x00..+0x210
    u8 m_val;  // +0x211
};
DECOMP_OFFSET_ASSERT(Lk211B, m_val, 0x211);

struct Lk212B {
    u8 m_pad00[0x212];  // +0x00..+0x211
    u8 m_val;  // +0x212
};
DECOMP_OFFSET_ASSERT(Lk212B, m_val, 0x212);

struct Lk219B {
    u8 m_pad00[0x219];  // +0x00..+0x218
    u8 m_val;  // +0x219
};
DECOMP_OFFSET_ASSERT(Lk219B, m_val, 0x219);

struct Lk220B {
    u8 m_pad00[0x220];  // +0x00..+0x21F
    u8 m_val;  // +0x220
};
DECOMP_OFFSET_ASSERT(Lk220B, m_val, 0x220);

struct Lk221B {
    u8 m_pad00[0x221];  // +0x00..+0x220
    u8 m_val;  // +0x221
};
DECOMP_OFFSET_ASSERT(Lk221B, m_val, 0x221);

struct Lk222B {
    u8 m_pad00[0x222];  // +0x00..+0x221
    u8 m_val;  // +0x222
};
DECOMP_OFFSET_ASSERT(Lk222B, m_val, 0x222);

struct Lk223B {
    u8 m_pad00[0x223];  // +0x00..+0x222
    u8 m_val;  // +0x223
};
DECOMP_OFFSET_ASSERT(Lk223B, m_val, 0x223);

struct Lk224B {
    u8 m_pad00[0x224];  // +0x00..+0x223
    u8 m_val;  // +0x224
};
DECOMP_OFFSET_ASSERT(Lk224B, m_val, 0x224);

struct Lk225B {
    u8 m_pad00[0x225];  // +0x00..+0x224
    u8 m_val;  // +0x225
};
DECOMP_OFFSET_ASSERT(Lk225B, m_val, 0x225);

struct Lk228B {
    u8 m_pad00[0x228];  // +0x00..+0x227
    u8 m_val;  // +0x228
};
DECOMP_OFFSET_ASSERT(Lk228B, m_val, 0x228);

struct Lk229B {
    u8 m_pad00[0x229];  // +0x00..+0x228
    u8 m_val;  // +0x229
};
DECOMP_OFFSET_ASSERT(Lk229B, m_val, 0x229);

struct Lk226B {
    u8 m_pad00[0x226];  // +0x00..+0x225
    u8 m_val;  // +0x226
};
DECOMP_OFFSET_ASSERT(Lk226B, m_val, 0x226);

struct Lk227B {
    u8 m_pad00[0x227];  // +0x00..+0x226
    u8 m_val;  // +0x227
};
DECOMP_OFFSET_ASSERT(Lk227B, m_val, 0x227);

struct Lk22AB {
    u8 m_pad00[0x22A];  // +0x00..+0x229
    u8 m_val;  // +0x22A
};
DECOMP_OFFSET_ASSERT(Lk22AB, m_val, 0x22A);

struct Lk22BB {
    u8 m_pad00[0x22B];  // +0x00..+0x22A
    u8 m_val;  // +0x22B
};
DECOMP_OFFSET_ASSERT(Lk22BB, m_val, 0x22B);

struct Lk230B {
    u8 m_pad00[0x230];  // +0x00..+0x22F
    u8 m_val;  // +0x230
};
DECOMP_OFFSET_ASSERT(Lk230B, m_val, 0x230);

struct Lk231B {
    u8 m_pad00[0x231];  // +0x00..+0x230
    u8 m_val;  // +0x231
};
DECOMP_OFFSET_ASSERT(Lk231B, m_val, 0x231);

struct Lk232B {
    u8 m_pad00[0x232];  // +0x00..+0x231
    u8 m_val;  // +0x232
};
DECOMP_OFFSET_ASSERT(Lk232B, m_val, 0x232);

struct Lk233B {
    u8 m_pad00[0x233];  // +0x00..+0x232
    u8 m_val;  // +0x233
};
DECOMP_OFFSET_ASSERT(Lk233B, m_val, 0x233);

struct Lk46DB {
    u8 m_pad00[0x46D];  // +0x00..+0x46C
    u8 m_val;  // +0x46D
};
DECOMP_OFFSET_ASSERT(Lk46DB, m_val, 0x46D);

struct Lk444B {
    u8 m_pad00[0x444];  // +0x00..+0x443
    u8 m_val;  // +0x444
};
DECOMP_OFFSET_ASSERT(Lk444B, m_val, 0x444);

struct Lk44CB {
    u8 m_pad00[0x44C];  // +0x00..+0x44B
    u8 m_val;  // +0x44C
};
DECOMP_OFFSET_ASSERT(Lk44CB, m_val, 0x44C);

struct Lk460B {
    u8 m_pad00[0x460];  // +0x00..+0x45F
    u8 m_val;  // +0x460
};
DECOMP_OFFSET_ASSERT(Lk460B, m_val, 0x460);

struct Lk461B {
    u8 m_pad00[0x461];  // +0x00..+0x460
    u8 m_val;  // +0x461
};
DECOMP_OFFSET_ASSERT(Lk461B, m_val, 0x461);

struct Lk00CA {
    u8 m_pad00[0xC];  // +0x00..+0xB
    u8 m_val;  // +0xC
};
DECOMP_OFFSET_ASSERT(Lk00CA, m_val, 0xC);

struct Lk02CA {
    u8 m_pad00[0x2C];  // +0x00..+0x2B
    u8 m_val;  // +0x2C
};
DECOMP_OFFSET_ASSERT(Lk02CA, m_val, 0x2C);

struct Lk17CA {
    u8 m_pad00[0x17C];  // +0x00..+0x17B
    u8 m_val;  // +0x17C
};
DECOMP_OFFSET_ASSERT(Lk17CA, m_val, 0x17C);

struct Lk238A {
    u8 m_pad00[0x238];  // +0x00..+0x237
    u8 m_val;  // +0x238
};
DECOMP_OFFSET_ASSERT(Lk238A, m_val, 0x238);

struct Lk4D8A {
    u8 m_pad00[0x4D8];  // +0x00..+0x4D7
    u8 m_val;  // +0x4D8
};
DECOMP_OFFSET_ASSERT(Lk4D8A, m_val, 0x4D8);

struct Lk5D8A {
    u8 m_pad00[0x5D8];  // +0x00..+0x5D7
    u8 m_val;  // +0x5D8
};
DECOMP_OFFSET_ASSERT(Lk5D8A, m_val, 0x5D8);

struct Lk6D8A {
    u8 m_pad00[0x6D8];  // +0x00..+0x6D7
    u8 m_val;  // +0x6D8
};
DECOMP_OFFSET_ASSERT(Lk6D8A, m_val, 0x6D8);

struct Lk6E4A {
    u8 m_pad00[0x6E4];  // +0x00..+0x6E3
    u8 m_val;  // +0x6E4
};
DECOMP_OFFSET_ASSERT(Lk6E4A, m_val, 0x6E4);

struct Lk8E4A {
    u8 m_pad00[0x8E4];  // +0x00..+0x8E3
    u8 m_val;  // +0x8E4
};
DECOMP_OFFSET_ASSERT(Lk8E4A, m_val, 0x8E4);

struct Lk964A {
    u8 m_pad00[0x964];  // +0x00..+0x963
    u8 m_val;  // +0x964
};
DECOMP_OFFSET_ASSERT(Lk964A, m_val, 0x964);

struct LkB64A {
    u8 m_pad00[0xB64];  // +0x00..+0xB63
    u8 m_val;  // +0xB64
};
DECOMP_OFFSET_ASSERT(LkB64A, m_val, 0xB64);

struct LkD64A {
    u8 m_pad00[0xD64];  // +0x00..+0xD63
    u8 m_val;  // +0xD64
};
DECOMP_OFFSET_ASSERT(LkD64A, m_val, 0xD64);

struct Lk1D4F {
    u8 m_pad00[0x1D4];  // +0x00..+0x1D3
    float m_val;  // +0x1D4
};
DECOMP_OFFSET_ASSERT(Lk1D4F, m_val, 0x1D4);

struct Lk214F {
    u8 m_pad00[0x214];  // +0x00..+0x213
    float m_val;  // +0x214
};
DECOMP_OFFSET_ASSERT(Lk214F, m_val, 0x214);

struct Lk1B8L {
    u8 m_pad00[0x1B8];  // +0x00..+0x1B7
    double m_val;  // +0x1B8
};
DECOMP_OFFSET_ASSERT(Lk1B8L, m_val, 0x1B8);

struct Lk1C8L {
    u8 m_pad00[0x1C8];  // +0x00..+0x1C7
    double m_val;  // +0x1C8
};
DECOMP_OFFSET_ASSERT(Lk1C8L, m_val, 0x1C8);

} // namespace exe_l
