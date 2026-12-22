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

} // namespace exe_l
