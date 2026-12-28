#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00600000..0x0061ffff leaf helpers (unit exe/exe_q).
//
// The 0x0060fb20..0x00612a40 block is a dense run of tiny container
// accessors and constructors: pointer/index/tag triples, indexed element
// accessors with many element sizes, and tagged-capacity initialisers.
// All of them use the standard __thiscall ABI (this in ECX), so they are
// modelled as member functions of small layout structs.
//
// As in the other exe units, whole-program (/GL + /LTCG) block helpers with
// custom register inputs are NOT annotated here; see the "LTCG custom-register
// blockers" note at the bottom of exe_q.cpp for the per-function evidence.
// ---------------------------------------------------------------------------

namespace exe_q {

// ---------------------------------------------------------------------------
// Plain element types used by the bulk copy/fill helpers at 0x00616xxx.
// ---------------------------------------------------------------------------
struct E16 {
    s32 w[4];
};
struct E20x {
    s32 w[8];
};
struct E70 {
    s32 w[28];
};
struct E12b {
    s32 w[3];
};
struct E20y {
    s32 w[5];
};

// ---------------------------------------------------------------------------
// One-word constructors: m_p = p (0x0060fb20 / 0x00610040 / 0x006104b0).
// ---------------------------------------------------------------------------
struct Ptr1a {
    void* m_p;  // +0x00
    Ptr1a(void* p);
};
DECOMP_OFFSET_ASSERT(Ptr1a, m_p, 0x00);

struct Ptr1b {
    void* m_p;  // +0x00
    Ptr1b(void* p);
};
DECOMP_OFFSET_ASSERT(Ptr1b, m_p, 0x00);

struct Ptr1c {
    void* m_p;  // +0x00
    Ptr1c(void* p);
};
DECOMP_OFFSET_ASSERT(Ptr1c, m_p, 0x00);

// ---------------------------------------------------------------------------
// Two-float initialiser from .rdata constants (0x0060fb40).
// ---------------------------------------------------------------------------
struct Floats2 {
    float m_a;  // +0x00
    float m_b;  // +0x04
    Floats2();
};
DECOMP_OFFSET_ASSERT(Floats2, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Floats2, m_b, 0x04);

// ---------------------------------------------------------------------------
// 0x12-byte node initialiser (0x0060fb80): float zero, three zero words,
// two flag bytes (the second set to 1).
// ---------------------------------------------------------------------------
struct Node18 {
    float m_val;  // +0x00
    s32 m_04;     // +0x04
    s32 m_08;     // +0x08
    s32 m_0c;     // +0x0C
    u8 m_10;      // +0x10
    u8 m_11;      // +0x11
    Node18();
};
DECOMP_OFFSET_ASSERT(Node18, m_val, 0x00);
DECOMP_OFFSET_ASSERT(Node18, m_04, 0x04);
DECOMP_OFFSET_ASSERT(Node18, m_08, 0x08);
DECOMP_OFFSET_ASSERT(Node18, m_0c, 0x0C);
DECOMP_OFFSET_ASSERT(Node18, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Node18, m_11, 0x11);

// ---------------------------------------------------------------------------
// Three-word constructor (0x0060fba0).
// ---------------------------------------------------------------------------
struct Triple3a {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    Triple3a(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(Triple3a, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple3a, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple3a, m_c, 0x08);

// ---------------------------------------------------------------------------
// Vtable-pointer initialisers (0x0060fc30 / 0x00610110 / 0x00610ba0 /
// 0x00610ac0). The stored constants are .rdata addresses pinned by RELOC.
// ---------------------------------------------------------------------------
struct Vtbl30 {
    void* m_vt;  // +0x00
    Vtbl30();
};
DECOMP_OFFSET_ASSERT(Vtbl30, m_vt, 0x00);

struct Vtbl44 {
    void* m_vt;  // +0x00
    Vtbl44();
};
DECOMP_OFFSET_ASSERT(Vtbl44, m_vt, 0x00);

struct Vtbl54 {
    void* m_vt;  // +0x00
    Vtbl54();
};
DECOMP_OFFSET_ASSERT(Vtbl54, m_vt, 0x00);

struct Vtbl60 {
    void* m_vt;       // +0x00
    u8 m_pad04[0x02];  // +0x04..+0x05
    u16 m_flags;      // +0x06
    Vtbl60();
};
DECOMP_OFFSET_ASSERT(Vtbl60, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(Vtbl60, m_flags, 0x06);

// ---------------------------------------------------------------------------
// Two-word constructors (0x0060fea0 / 0x00610250 / 0x00610470).
// ---------------------------------------------------------------------------
struct Pair2a {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    Pair2a(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(Pair2a, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Pair2a, m_b, 0x04);

struct Pair2b {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    Pair2b(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(Pair2b, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Pair2b, m_b, 0x04);

struct Pair2c {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    Pair2c(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(Pair2c, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Pair2c, m_b, 0x04);

// ---------------------------------------------------------------------------
// Single-word zero constructors (0x00610030 / 0x00610450 / 0x00610460 /
// 0x00610be0 / 0x00610bf0 / 0x00610c00).
// ---------------------------------------------------------------------------
struct Zero1a {
    s32 m_x;  // +0x00
    Zero1a();
};
DECOMP_OFFSET_ASSERT(Zero1a, m_x, 0x00);

struct Zero1b {
    s32 m_x;  // +0x00
    Zero1b();
};
DECOMP_OFFSET_ASSERT(Zero1b, m_x, 0x00);

struct Zero1c {
    s32 m_x;  // +0x00
    Zero1c();
};
DECOMP_OFFSET_ASSERT(Zero1c, m_x, 0x00);

struct Zero1d {
    s32 m_x;  // +0x00
    Zero1d();
};
DECOMP_OFFSET_ASSERT(Zero1d, m_x, 0x00);

struct Zero1e {
    s32 m_x;  // +0x00
    Zero1e();
};
DECOMP_OFFSET_ASSERT(Zero1e, m_x, 0x00);

struct Zero1f {
    s32 m_x;  // +0x00
    Zero1f();
};
DECOMP_OFFSET_ASSERT(Zero1f, m_x, 0x00);

// ---------------------------------------------------------------------------
// Three pointer-referenced words stored at +0x08/+0x0C/+0x10 (0x006101e0).
// ---------------------------------------------------------------------------
struct TriplePtr {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_a;           // +0x08
    s32 m_b;           // +0x0C
    s32 m_c;           // +0x10
    void Set(s32* a, s32* b, s32* c);
};
DECOMP_OFFSET_ASSERT(TriplePtr, m_a, 0x08);
DECOMP_OFFSET_ASSERT(TriplePtr, m_b, 0x0C);
DECOMP_OFFSET_ASSERT(TriplePtr, m_c, 0x10);

// ---------------------------------------------------------------------------
// Indexed accessors over an inline array: value (0x00610200) and address
// at +0x08 (0x00610210 / 0x006103f0) or +0x14 (0x006104d0 / 0x006104d0).
// ---------------------------------------------------------------------------
struct Tab4Get {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_items[4];    // +0x08
    s32 Get(int i) const;
};
DECOMP_OFFSET_ASSERT(Tab4Get, m_items, 0x08);

struct Tab4AtA {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_items[4];    // +0x08
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Tab4AtA, m_items, 0x08);

struct Tab4AtB {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_items[4];    // +0x08
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Tab4AtB, m_items, 0x08);

struct Tab4At14a {
    u8 m_pad00[0x14];  // +0x00..+0x13
    s32 m_items[4];    // +0x14
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Tab4At14a, m_items, 0x14);

struct Tab4At14b {
    u8 m_pad00[0x14];  // +0x00..+0x13
    s32 m_items[4];    // +0x14
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Tab4At14b, m_items, 0x14);

// ---------------------------------------------------------------------------
// Pointer pair with an end() accessor: (first at +0x00, count at +0x04);
// end() returns the address of element `count` of the array that starts two
// words past `first` (0x00610290).
// ---------------------------------------------------------------------------
struct End4 {
    s32* m_first;  // +0x00
    s32 m_count;   // +0x04
    s32* End();
};
DECOMP_OFFSET_ASSERT(End4, m_first, 0x00);
DECOMP_OFFSET_ASSERT(End4, m_count, 0x04);

// ---------------------------------------------------------------------------
// Null probes: return m_p != 0 (0x006102a0 / 0x00610b40).
// ---------------------------------------------------------------------------
struct NonNull8a {
    void* m_p;  // +0x00
    bool NotNull() const;
};
DECOMP_OFFSET_ASSERT(NonNull8a, m_p, 0x00);

struct NonNull8b {
    void* m_p;  // +0x00
    bool NotNull() const;
};
DECOMP_OFFSET_ASSERT(NonNull8b, m_p, 0x00);

// ---------------------------------------------------------------------------
// Sum comparison: (a + b) != (rhs.a + rhs.b) over two word pairs
// (0x006102b0).
// ---------------------------------------------------------------------------
struct SumCmp {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    bool Ne(SumCmp* rhs);
};
DECOMP_OFFSET_ASSERT(SumCmp, m_a, 0x00);
DECOMP_OFFSET_ASSERT(SumCmp, m_b, 0x04);

// ---------------------------------------------------------------------------
// Intrusive link advance: if (m_p) m_p = *m_p (0x00610350).
// ---------------------------------------------------------------------------
struct PtrAdvance {
    s32* m_p;  // +0x00
    PtrAdvance& Next();
};
DECOMP_OFFSET_ASSERT(PtrAdvance, m_p, 0x00);

// ---------------------------------------------------------------------------
// Null-conditional self: m_p ? this : 0 (0x00610370 / 0x006103a0).
// ---------------------------------------------------------------------------
struct NonNullGetA {
    void* m_p;  // +0x00
    void* Get();
};
DECOMP_OFFSET_ASSERT(NonNullGetA, m_p, 0x00);

struct NonNullGetB {
    void* m_p;  // +0x00
    void* Get();
};
DECOMP_OFFSET_ASSERT(NonNullGetB, m_p, 0x00);

// ---------------------------------------------------------------------------
// Copy the word pair at +0x00/+0x04 to caller storage (0x00610380).
// ---------------------------------------------------------------------------
struct Word2 {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
};

struct PairOut {
    Word2 m_val;  // +0x00
    s32* Get(s32* out) const;
};
DECOMP_OFFSET_ASSERT(PairOut, m_val, 0x00);

// ---------------------------------------------------------------------------
// Compare a word against a caller value and report through a bool out
// pointer (0x006103b0 equality / 0x006103d0 inequality / 0x00611910).
// ---------------------------------------------------------------------------
struct CmpEqOut {
    s32 m_val;  // +0x00
    bool* IsEqual(bool* out, s32 v) const;
};
DECOMP_OFFSET_ASSERT(CmpEqOut, m_val, 0x00);

struct CmpNeOut {
    s32 m_val;  // +0x00
    bool* IsEqual(bool* out, s32 v) const;
};
DECOMP_OFFSET_ASSERT(CmpNeOut, m_val, 0x00);

struct CmpNeOutB {
    s32 m_val;  // +0x00
    bool* IsEqual(bool* out, s32 v) const;
};
DECOMP_OFFSET_ASSERT(CmpNeOutB, m_val, 0x00);

// ---------------------------------------------------------------------------
// Range emptiness probe: *out = (end at +0x0C) != (begin at +0x00)
// (0x00610490 / 0x00611340).
// ---------------------------------------------------------------------------
struct EmptyOutA {
    s32 m_begin;      // +0x00
    u8 m_pad04[0x08];  // +0x04..+0x0B
    s32 m_end;        // +0x0C
    bool* Empty(bool* out) const;
};
DECOMP_OFFSET_ASSERT(EmptyOutA, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(EmptyOutA, m_end, 0x0C);

struct EmptyOutB {
    s32 m_begin;      // +0x00
    u8 m_pad04[0x08];  // +0x04..+0x0B
    s32 m_end;        // +0x0C
    bool* Empty(bool* out) const;
};
DECOMP_OFFSET_ASSERT(EmptyOutB, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(EmptyOutB, m_end, 0x0C);

// ---------------------------------------------------------------------------
// Capacity with a two-bit tag at +0x08: capacity() = m_cap & 0x3FFFFFFF
// (0x00610d10 and 18 more sites).
// ---------------------------------------------------------------------------
struct Cap30a {
    u8 m_pad00[0x08];  // +0x00..+0x07
    u32 m_cap;         // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30a, m_cap, 0x08);

// ---------------------------------------------------------------------------
// Tagged triple initialiser: { 0, 0, 0x80000000 } (20 sites starting at
// 0x00610560). The high bit of the third word marks an empty/sentinel
// capacity, which Capacity() masks off.
// ---------------------------------------------------------------------------
struct Triple8000a {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000a();
};
DECOMP_OFFSET_ASSERT(Triple8000a, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000a, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000a, m_c, 0x08);

struct Triple8000b {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000b();
};
DECOMP_OFFSET_ASSERT(Triple8000b, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000b, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000b, m_c, 0x08);

// ---------------------------------------------------------------------------
// 8-byte-element array accessors (0x00610590 / 0x006105a0), their last()
// (0x006105b0 / 0x00610df0).
// ---------------------------------------------------------------------------
struct Vec8AtA {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec8AtA, m_data, 0x00);

struct Vec8AtB {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec8AtB, m_data, 0x00);

struct Vec8LastA {
    s32* m_data;  // +0x00
    s32 m_count;  // +0x04
    s32* Last();
};
DECOMP_OFFSET_ASSERT(Vec8LastA, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Vec8LastA, m_count, 0x04);

struct Vec8LastB {
    s32* m_data;  // +0x00
    s32 m_count;  // +0x04
    s32* Last();
};
DECOMP_OFFSET_ASSERT(Vec8LastB, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Vec8LastB, m_count, 0x04);

// ---------------------------------------------------------------------------
// 4-byte-element array accessor (0x00610610).
// ---------------------------------------------------------------------------
struct Vec4AtA {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec4AtA, m_data, 0x00);

// ---------------------------------------------------------------------------
// 16-byte-element array accessor (0x006106d0 / 0x00611d40).
// ---------------------------------------------------------------------------
struct Vec16AtA {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec16AtA, m_data, 0x00);

struct Vec16AtB {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec16AtB, m_data, 0x00);

// ---------------------------------------------------------------------------
// Byte flag setter (0x00610b60).
// ---------------------------------------------------------------------------
struct SetByte {
    u8 m_b;  // +0x00
    void Set(bool b);
};
DECOMP_OFFSET_ASSERT(SetByte, m_b, 0x00);

// ---------------------------------------------------------------------------
// Word with the top bit masked off at +0x04 (0x00610b70).
// ---------------------------------------------------------------------------
struct Flags31 {
    u8 m_pad00[0x04];  // +0x00..+0x03
    u32 m_f;           // +0x04
    u32 Flags() const;
};
DECOMP_OFFSET_ASSERT(Flags31, m_f, 0x04);

// ---------------------------------------------------------------------------
// Further one-word constructors (0x00610c20 / 0x00610c30 / 0x00610c40 /
// 0x00610c50 / 0x00610c60 / 0x00611a10 / 0x00611a20).
// ---------------------------------------------------------------------------
struct Ptr1d {
    void* m_p;  // +0x00
    Ptr1d(void* p);
};
DECOMP_OFFSET_ASSERT(Ptr1d, m_p, 0x00);

struct Ptr1e {
    void* m_p;  // +0x00
    Ptr1e(void* p);
};
DECOMP_OFFSET_ASSERT(Ptr1e, m_p, 0x00);

struct Ptr1f {
    void* m_p;  // +0x00
    Ptr1f(void* p);
};
DECOMP_OFFSET_ASSERT(Ptr1f, m_p, 0x00);

struct Ptr1g {
    void* m_p;  // +0x00
    Ptr1g(void* p);
};
DECOMP_OFFSET_ASSERT(Ptr1g, m_p, 0x00);

struct Ptr1h {
    void* m_p;  // +0x00
    Ptr1h(void* p);
};
DECOMP_OFFSET_ASSERT(Ptr1h, m_p, 0x00);

struct Ptr1i {
    void* m_p;  // +0x00
    Ptr1i(void* p);
};
DECOMP_OFFSET_ASSERT(Ptr1i, m_p, 0x00);

struct Ptr1j {
    void* m_p;  // +0x00
    Ptr1j(void* p);
};
DECOMP_OFFSET_ASSERT(Ptr1j, m_p, 0x00);

// ---------------------------------------------------------------------------
// Tagged triple constructors: (pointer, word, capacity | 0x80000000)
// (0x00610cb0 / 0x00610cd0 / 0x00610cf0 / 0x00611540).
// ---------------------------------------------------------------------------
struct TaggedTripleA {
    void* m_p;  // +0x00
    s32 m_n;    // +0x04
    u32 m_cap;  // +0x08
    TaggedTripleA(void* p, s32 n, u32 cap);
};
DECOMP_OFFSET_ASSERT(TaggedTripleA, m_p, 0x00);
DECOMP_OFFSET_ASSERT(TaggedTripleA, m_n, 0x04);
DECOMP_OFFSET_ASSERT(TaggedTripleA, m_cap, 0x08);

struct TaggedTripleB {
    void* m_p;  // +0x00
    s32 m_n;    // +0x04
    u32 m_cap;  // +0x08
    TaggedTripleB(void* p, s32 n, u32 cap);
};
DECOMP_OFFSET_ASSERT(TaggedTripleB, m_p, 0x00);
DECOMP_OFFSET_ASSERT(TaggedTripleB, m_n, 0x04);
DECOMP_OFFSET_ASSERT(TaggedTripleB, m_cap, 0x08);

struct TaggedTripleC {
    void* m_p;  // +0x00
    s32 m_n;    // +0x04
    u32 m_cap;  // +0x08
    TaggedTripleC(void* p, s32 n, u32 cap);
};
DECOMP_OFFSET_ASSERT(TaggedTripleC, m_p, 0x00);
DECOMP_OFFSET_ASSERT(TaggedTripleC, m_n, 0x04);
DECOMP_OFFSET_ASSERT(TaggedTripleC, m_cap, 0x08);

struct TaggedTripleD {
    void* m_p;  // +0x00
    s32 m_n;    // +0x04
    u32 m_cap;  // +0x08
    TaggedTripleD(void* p, s32 n, u32 cap);
};
DECOMP_OFFSET_ASSERT(TaggedTripleD, m_p, 0x00);
DECOMP_OFFSET_ASSERT(TaggedTripleD, m_n, 0x04);
DECOMP_OFFSET_ASSERT(TaggedTripleD, m_cap, 0x08);

// ---------------------------------------------------------------------------
// Further tagged-capacity accessors (same shape as Cap30a) at
// 0x00610d60 / 0x00610db0 / 0x00610e80 / 0x00610ea0 / 0x00610f10 /
// 0x00611140 / 0x00611180 / 0x006111b0 / 0x00611570 / 0x00611610 /
// 0x00611620 / 0x006116b0 / 0x00611720 / 0x00611740 / 0x006117b0 /
// 0x00611840 / 0x00612350 / 0x00612380.
// ---------------------------------------------------------------------------
struct Cap30b {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30b, m_cap, 0x08);

struct Cap30c {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30c, m_cap, 0x08);

struct Cap30d {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30d, m_cap, 0x08);

struct Cap30e {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30e, m_cap, 0x08);

struct Cap30f {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30f, m_cap, 0x08);

struct Cap30g {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30g, m_cap, 0x08);

struct Cap30h {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30h, m_cap, 0x08);

struct Cap30i {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30i, m_cap, 0x08);

struct Cap30j {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30j, m_cap, 0x08);

struct Cap30k {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30k, m_cap, 0x08);

struct Cap30l {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30l, m_cap, 0x08);

struct Cap30m {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30m, m_cap, 0x08);

struct Cap30n {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30n, m_cap, 0x08);

struct Cap30o {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30o, m_cap, 0x08);

struct Cap30p {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30p, m_cap, 0x08);

struct Cap30q {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30q, m_cap, 0x08);

struct Cap30r {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30r, m_cap, 0x08);

struct Cap30s {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30s, m_cap, 0x08);

// ---------------------------------------------------------------------------
// Further indexed accessors:
//   12-byte elements  0x00610a00 / 0x00610fb0 / 0x00611040 / 0x00611590
//   20-byte elements  0x00610fd0
//   8-byte elements   0x00611060 / 0x00611d70
// ---------------------------------------------------------------------------
struct Vec12AtA {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec12AtA, m_data, 0x00);

struct Vec12AtB {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec12AtB, m_data, 0x00);

struct Vec12AtC {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec12AtC, m_data, 0x00);

struct Vec12AtD {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec12AtD, m_data, 0x00);

struct Vec20At {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec20At, m_data, 0x00);

struct Vec8AtC {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec8AtC, m_data, 0x00);

struct Vec8AtD {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec8AtD, m_data, 0x00);

// ---------------------------------------------------------------------------
// Count resets: m_count at +0x04 = 0 (0x006115d0 / 0x00611630 / 0x00611800 /
// 0x00611870).
// ---------------------------------------------------------------------------
struct CountResetA {
    s32 m_x;      // +0x00
    s32 m_count;  // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(CountResetA, m_count, 0x04);

struct CountResetB {
    s32 m_x;      // +0x00
    s32 m_count;  // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(CountResetB, m_count, 0x04);

struct CountResetC {
    s32 m_x;      // +0x00
    s32 m_count;  // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(CountResetC, m_count, 0x04);

struct CountResetD {
    s32 m_x;      // +0x00
    s32 m_count;  // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(CountResetD, m_count, 0x04);

// ---------------------------------------------------------------------------
// Two-word equality (0x006118a0 by value, 0x00612240 by pointer).
// ---------------------------------------------------------------------------
struct OpEqPairA {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_a;           // +0x08
    s32 m_b;           // +0x0C
    bool Eq(s32 a, s32 b) const;
};
DECOMP_OFFSET_ASSERT(OpEqPairA, m_a, 0x08);
DECOMP_OFFSET_ASSERT(OpEqPairA, m_b, 0x0C);

struct OpEqPairB {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    bool Eq(OpEqPairB* rhs) const;
};
DECOMP_OFFSET_ASSERT(OpEqPairB, m_a, 0x00);
DECOMP_OFFSET_ASSERT(OpEqPairB, m_b, 0x04);

// ---------------------------------------------------------------------------
// Shift-and-add pair combination: (hi << 15) + lo (0x006118c0).
// ---------------------------------------------------------------------------
struct Combine15 {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_hi;          // +0x08
    s32 m_lo;          // +0x0C
    s32 Value() const;
};
DECOMP_OFFSET_ASSERT(Combine15, m_hi, 0x08);
DECOMP_OFFSET_ASSERT(Combine15, m_lo, 0x0C);

// -------------------------------------------------------------------------
// Modulo index into a 12-byte element array: &m_data[i % m_count]
// (0x00611950).
// -------------------------------------------------------------------------
struct ModIndex12 {
    s32* m_data;  // +0x00
    u32 m_count;  // +0x04
    s32* At(u32 i);
};
DECOMP_OFFSET_ASSERT(ModIndex12, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ModIndex12, m_count, 0x04);

// ---------------------------------------------------------------------------
// Construct a word pair by dereferencing two pointers (0x00611970).
// ---------------------------------------------------------------------------
struct PtrPairCtor {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    PtrPairCtor(s32* a, s32* b);
};
DECOMP_OFFSET_ASSERT(PtrPairCtor, m_a, 0x00);
DECOMP_OFFSET_ASSERT(PtrPairCtor, m_b, 0x04);

// ---------------------------------------------------------------------------
// In-place two-bit state update: state = (table >> (2 * state)) & 3
// (0x006119d0 table 9 / 0x006119f0 table 0x12).
// ---------------------------------------------------------------------------
struct StateUpdA {
    s32 m_x;      // +0x00
    u32 m_state;  // +0x04
    void Update();
};
DECOMP_OFFSET_ASSERT(StateUpdA, m_state, 0x04);

struct StateUpdB {
    s32 m_x;      // +0x00
    u32 m_state;  // +0x04
    void Update();
};
DECOMP_OFFSET_ASSERT(StateUpdB, m_state, 0x04);

// ---------------------------------------------------------------------------
// Three pointer-referenced words stored at +0x08/+0x0C/+0x10, second site
// (0x00612220).
// ---------------------------------------------------------------------------
struct TriplePtrB {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_a;           // +0x08
    s32 m_b;           // +0x0C
    s32 m_c;           // +0x10
    void Set(s32* a, s32* b, s32* c);
};
DECOMP_OFFSET_ASSERT(TriplePtrB, m_a, 0x08);
DECOMP_OFFSET_ASSERT(TriplePtrB, m_b, 0x0C);
DECOMP_OFFSET_ASSERT(TriplePtrB, m_c, 0x10);

// ---------------------------------------------------------------------------
// Further { 0, 0, 0x80000000 } initialisers (0x00611660 / 0x00611ea0 /
// 0x00611ed0).
// ---------------------------------------------------------------------------
struct Triple8000c {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000c();
};
DECOMP_OFFSET_ASSERT(Triple8000c, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000c, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000c, m_c, 0x08);

struct Triple8000d {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000d();
};
DECOMP_OFFSET_ASSERT(Triple8000d, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000d, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000d, m_c, 0x08);

struct Triple8000e {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000e();
};
DECOMP_OFFSET_ASSERT(Triple8000e, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000e, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000e, m_c, 0x08);

struct Triple8000f {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000f();
};
DECOMP_OFFSET_ASSERT(Triple8000f, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000f, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000f, m_c, 0x08);

struct Triple8000g {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000g();
};
DECOMP_OFFSET_ASSERT(Triple8000g, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000g, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000g, m_c, 0x08);

struct Triple8000h {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000h();
};
DECOMP_OFFSET_ASSERT(Triple8000h, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000h, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000h, m_c, 0x08);

struct Triple8000i {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000i();
};
DECOMP_OFFSET_ASSERT(Triple8000i, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000i, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000i, m_c, 0x08);

struct Triple8000j {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000j();
};
DECOMP_OFFSET_ASSERT(Triple8000j, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000j, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000j, m_c, 0x08);

struct Triple8000k {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000k();
};
DECOMP_OFFSET_ASSERT(Triple8000k, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000k, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000k, m_c, 0x08);

struct Triple8000l {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000l();
};
DECOMP_OFFSET_ASSERT(Triple8000l, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000l, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000l, m_c, 0x08);

struct Triple8000m {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000m();
};
DECOMP_OFFSET_ASSERT(Triple8000m, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000m, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000m, m_c, 0x08);

struct Triple8000n {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000n();
};
DECOMP_OFFSET_ASSERT(Triple8000n, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000n, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000n, m_c, 0x08);

struct Triple8000o {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000o();
};
DECOMP_OFFSET_ASSERT(Triple8000o, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000o, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000o, m_c, 0x08);

struct Triple8000p {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000p();
};
DECOMP_OFFSET_ASSERT(Triple8000p, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000p, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000p, m_c, 0x08);

struct Vec8AtE {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec8AtE, m_data, 0x00);

struct Vec64AtA {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec64AtA, m_data, 0x00);

struct Vec64LastA {
    s32* m_data;  // +0x00
    s32 m_count;  // +0x04
    s32* Last();
};
DECOMP_OFFSET_ASSERT(Vec64LastA, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Vec64LastA, m_count, 0x04);

struct Vec112AtA {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec112AtA, m_data, 0x00);

struct Vec112LastA {
    s32* m_data;  // +0x00
    s32 m_count;  // +0x04
    s32* Last();
};
DECOMP_OFFSET_ASSERT(Vec112LastA, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Vec112LastA, m_count, 0x04);

struct Vec4AtB {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec4AtB, m_data, 0x00);

struct Vec4AtC {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec4AtC, m_data, 0x00);

struct Vec4AtD {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec4AtD, m_data, 0x00);

struct Vec4AtE {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec4AtE, m_data, 0x00);

struct Vec32AtA {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec32AtA, m_data, 0x00);

struct Vec32LastA {
    s32* m_data;  // +0x00
    s32 m_count;  // +0x04
    s32* Last();
};
DECOMP_OFFSET_ASSERT(Vec32LastA, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Vec32LastA, m_count, 0x04);

struct Vec4AtF {
    s32* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(Vec4AtF, m_data, 0x00);


// ---------------------------------------------------------------------------
// Intrusive list owner at 0x00600400..0x006005b0: a singly linked node list
// stored at +0x1C (or +0x0C), a flag word at +0x58, and nodes carrying a
// value (+0x30), a second word (+0x34) and a float array (+0x40).
// ---------------------------------------------------------------------------
struct NodeX {
    NodeX* m_next;      // +0x00
    u8 m_pad04[0x2C];   // +0x04..+0x2F
    s32 m_value;        // +0x30
    s32 m_other;        // +0x34
    u8 m_pad38[0x08];   // +0x38..+0x3F
    float m_values[4];  // +0x40
};
DECOMP_OFFSET_ASSERT(NodeX, m_next, 0x00);
DECOMP_OFFSET_ASSERT(NodeX, m_value, 0x30);
DECOMP_OFFSET_ASSERT(NodeX, m_other, 0x34);
DECOMP_OFFSET_ASSERT(NodeX, m_values, 0x40);

struct OwnerX {
    u8 m_pad00[0x1C];  // +0x00..+0x1B
    NodeX* m_list;     // +0x1C
    u8 m_pad20[0x38];  // +0x20..+0x57
    s32 m_flag;        // +0x58
    int Max() const;
    void Sync();
    void Replace(s32 oldv, s32 newv);
};
DECOMP_OFFSET_ASSERT(OwnerX, m_list, 0x1C);
DECOMP_OFFSET_ASSERT(OwnerX, m_flag, 0x58);

struct OwnerY {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    NodeX* m_list;     // +0x0C
    void SetAll(int index, float v);
};
DECOMP_OFFSET_ASSERT(OwnerY, m_list, 0x0C);


// ---------------------------------------------------------------------------
// 0x00612a20: sentinel-value probe over a word pair at +0x08/+0x0C.
// ---------------------------------------------------------------------------
struct SentinelPair {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_a;           // +0x08
    s32 m_b;           // +0x0C
    bool IsSentinel() const;
};
DECOMP_OFFSET_ASSERT(SentinelPair, m_a, 0x08);
DECOMP_OFFSET_ASSERT(SentinelPair, m_b, 0x0C);

// ---------------------------------------------------------------------------
// 0x00612ae0: linear search of an int array for *key in [start, end).
// ---------------------------------------------------------------------------
struct FindVec {
    s32* m_data;  // +0x00
    s32 m_count;  // +0x04
    int Find(s32* key, int start, int end);
};
DECOMP_OFFSET_ASSERT(FindVec, m_data, 0x00);
DECOMP_OFFSET_ASSERT(FindVec, m_count, 0x04);

// ---------------------------------------------------------------------------
// Further tagged triples/capacities in 0x00612b50.. (same shapes as above).
// ---------------------------------------------------------------------------
struct Triple8000q {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000q();
};
DECOMP_OFFSET_ASSERT(Triple8000q, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000q, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000q, m_c, 0x08);

struct Triple8000r {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000r();
};
DECOMP_OFFSET_ASSERT(Triple8000r, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000r, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000r, m_c, 0x08);

struct Cap30t {
    u8 m_pad00[0x08];
    u32 m_cap;  // +0x08
    u32 Capacity() const;
};
DECOMP_OFFSET_ASSERT(Cap30t, m_cap, 0x08);

// ---------------------------------------------------------------------------
// 0x00612c20: clear words at +0x00, +0x04 and +0x0C.
// ---------------------------------------------------------------------------
struct Clear3 {
    s32 m_a;          // +0x00
    s32 m_b;          // +0x04
    u8 m_pad08[0x04];  // +0x08..+0x0B
    s32 m_c;          // +0x0C
    Clear3();
};
DECOMP_OFFSET_ASSERT(Clear3, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Clear3, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Clear3, m_c, 0x0C);

// ---------------------------------------------------------------------------
// 0x00612cd0 / 0x00612ce0: element of a pointer table at +0x08 advanced by
// 0x20 bytes.
// ---------------------------------------------------------------------------
struct ElemPlusA {
    u8 m_pad00[0x08];  // +0x00..+0x07
    void* m_items[4];  // +0x08
    s32* Get(int i);
};
DECOMP_OFFSET_ASSERT(ElemPlusA, m_items, 0x08);

struct ElemPlusB {
    u8 m_pad00[0x08];  // +0x00..+0x07
    void* m_items[4];  // +0x08
    s32* Get(int i);
};
DECOMP_OFFSET_ASSERT(ElemPlusB, m_items, 0x08);

// ---------------------------------------------------------------------------
// 0x00612d00: two-word constructor.
// ---------------------------------------------------------------------------
struct Pair2d {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    Pair2d(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(Pair2d, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Pair2d, m_b, 0x04);

// ---------------------------------------------------------------------------
// 0x00612d60: five zero words. 0x00612d80: (a, b, 0, 0, 0).
// ---------------------------------------------------------------------------
struct FiveZero {
    s32 m0;  // +0x00
    s32 m1;  // +0x04
    s32 m2;  // +0x08
    s32 m3;  // +0x0C
    s32 m4;  // +0x10
    FiveZero();
};
DECOMP_OFFSET_ASSERT(FiveZero, m4, 0x10);

struct FiveMix {
    s32 m0;  // +0x00
    s32 m1;  // +0x04
    s32 m2;  // +0x08
    s32 m3;  // +0x0C
    s32 m4;  // +0x10
    FiveMix(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(FiveMix, m4, 0x10);

// ---------------------------------------------------------------------------
// 0x00612e00 / 0x00612e50: vtable-plus-words constructors (RELOC-pinned).
// ---------------------------------------------------------------------------
struct VtCtorA {
    void* m_vt;  // +0x00
    s32 m_x;     // +0x04
    VtCtorA(s32 x);
};
DECOMP_OFFSET_ASSERT(VtCtorA, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(VtCtorA, m_x, 0x04);

struct VtCtorB {
    void* m_vt;  // +0x00
    s32 m_a;     // +0x04
    s32 m_b;     // +0x08
    VtCtorB(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(VtCtorB, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(VtCtorB, m_a, 0x04);
DECOMP_OFFSET_ASSERT(VtCtorB, m_b, 0x08);

// ---------------------------------------------------------------------------
// 0x00613150: ordered hash pair, reduced modulo 0x54E9D7.
// ---------------------------------------------------------------------------
struct HashMod {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    int Hash() const;
};
DECOMP_OFFSET_ASSERT(HashMod, m_a, 0x00);
DECOMP_OFFSET_ASSERT(HashMod, m_b, 0x04);

struct CmpTarget {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    s32 m_v;           // +0x20
};
DECOMP_OFFSET_ASSERT(CmpTarget, m_v, 0x20);

// ---------------------------------------------------------------------------
// 0x00613890: vtable-only constructor (RELOC-pinned).
// ---------------------------------------------------------------------------
struct Vtbl4d0c {
    void* m_vt;  // +0x00
    Vtbl4d0c();
};
DECOMP_OFFSET_ASSERT(Vtbl4d0c, m_vt, 0x00);

// ---------------------------------------------------------------------------
// 0x00613910: 4-float constructor from two float sources.
// ---------------------------------------------------------------------------
struct Vec4 {
    float x;  // +0x00
    float y;  // +0x04
    float z;  // +0x08
    float w;  // +0x0C
    void Set(float* a, float* b);
};
DECOMP_OFFSET_ASSERT(Vec4, w, 0x0C);

// ---------------------------------------------------------------------------
// 0x00613940: m_f & arg.
// ---------------------------------------------------------------------------
struct AndOp {
    u32 m_f;  // +0x00
    u32 And(u32 x);
};
DECOMP_OFFSET_ASSERT(AndOp, m_f, 0x00);

// ---------------------------------------------------------------------------
// 0x00613950 / 0x00613980: float compare mask (0xF when the test holds).
// 0x006139b0: float maximum of two pointees. 0x006139f0 / 0x00613a10:
// float product into the member.
// ---------------------------------------------------------------------------
struct CmpMask {
    float m_val;  // +0x00
    void LessOut(int* out, float* v) const;
    void LessEqOut(int* out, float* v) const;
};
DECOMP_OFFSET_ASSERT(CmpMask, m_val, 0x00);

struct FloatOps {
    float m_val;  // +0x00
    void Max(float* a, float* b);
    void Mul(float* a, float* b);
    void MulEq(float* a);
};
DECOMP_OFFSET_ASSERT(FloatOps, m_val, 0x00);


// ---------------------------------------------------------------------------
// 0x00611300: element of the array at +0x00 selected by the two-bit state
// at +0x04.
// ---------------------------------------------------------------------------
struct TagIndex {
    s32* m_data;  // +0x00
    u32 m_state;  // +0x04
    s32* Get();
};
DECOMP_OFFSET_ASSERT(TagIndex, m_data, 0x00);
DECOMP_OFFSET_ASSERT(TagIndex, m_state, 0x04);


// ---------------------------------------------------------------------------
// 0x00613a80: pack two nibbles into the byte at +0x04.
// ---------------------------------------------------------------------------
struct NibblePack {
    s32 m_x;   // +0x00
    u8 m_b;    // +0x04
    void Set(u8 hi, u8 lo);
};
DECOMP_OFFSET_ASSERT(NibblePack, m_b, 0x04);

// ---------------------------------------------------------------------------
// 0x00613aa0: { 0, 0x11 } initialiser.
// ---------------------------------------------------------------------------
struct Init11 {
    s32 m_x;  // +0x00
    u8 m_b;   // +0x04
    void Init();
};
DECOMP_OFFSET_ASSERT(Init11, m_b, 0x04);

// ---------------------------------------------------------------------------
// 0x00613ab0: store the member through an out pointer.
// ---------------------------------------------------------------------------
struct StoreOut {
    s32 m_x;  // +0x00
    void Put(s32* out) const;
};
DECOMP_OFFSET_ASSERT(StoreOut, m_x, 0x00);

// ---------------------------------------------------------------------------
// 0x00613b20: four-word copy constructor from a source pointer.
// ---------------------------------------------------------------------------
struct FourCopy {
    s32 m0;  // +0x00
    s32 m1;  // +0x04
    s32 m2;  // +0x08
    s32 m3;  // +0x0C
    FourCopy(s32* src);
};
DECOMP_OFFSET_ASSERT(FourCopy, m3, 0x0C);

// ---------------------------------------------------------------------------
// 0x00613b80: vtable-only constructor (RELOC-pinned).
// ---------------------------------------------------------------------------
struct Vtbl4d1c {
    void* m_vt;  // +0x00
    Vtbl4d1c();
};
DECOMP_OFFSET_ASSERT(Vtbl4d1c, m_vt, 0x00);

// ---------------------------------------------------------------------------
// 0x00613b90: 4-float permutation copy from a source pointer.
// ---------------------------------------------------------------------------
struct Vec4Perm {
    float x;  // +0x00
    float y;  // +0x04
    float z;  // +0x08
    float w;  // +0x0C
    void Set(float* p);
};
DECOMP_OFFSET_ASSERT(Vec4Perm, w, 0x0C);

// ---------------------------------------------------------------------------
// 0x00613bd0 / 0x00613c20: one-word constructors; 0x00613be0: word setter;
// 0x00613bf0: float constructor.
// ---------------------------------------------------------------------------
struct Ptr1k {
    void* m_p;  // +0x00
    Ptr1k(void* p);
};
DECOMP_OFFSET_ASSERT(Ptr1k, m_p, 0x00);

struct Ptr1l {
    void* m_p;  // +0x00
    Ptr1l(void* p);
};
DECOMP_OFFSET_ASSERT(Ptr1l, m_p, 0x00);

struct WordSet {
    s32 m_x;  // +0x00
    void Set(s32 v);
};
DECOMP_OFFSET_ASSERT(WordSet, m_x, 0x00);

struct Float1 {
    float m_f;  // +0x00
    Float1(float f);
};
DECOMP_OFFSET_ASSERT(Float1, m_f, 0x00);

// ---------------------------------------------------------------------------
// 0x00613c90: constructor with .rdata float constants at +0x44/+0x48 and a
// flag at +0x40.
// ---------------------------------------------------------------------------
struct Ctor48 {
    u8 m_pad00[0x40];  // +0x00..+0x3F
    s32 m_a;           // +0x40
    float m_b;         // +0x44
    float m_c;         // +0x48
    Ctor48();
};
DECOMP_OFFSET_ASSERT(Ctor48, m_a, 0x40);
DECOMP_OFFSET_ASSERT(Ctor48, m_b, 0x44);
DECOMP_OFFSET_ASSERT(Ctor48, m_c, 0x48);


// ---------------------------------------------------------------------------
// 0x00614a30: vtable-only constructor (RELOC-pinned).
// ---------------------------------------------------------------------------
struct Vtbl4d2c {
    void* m_vt;  // +0x00
    Vtbl4d2c();
};
DECOMP_OFFSET_ASSERT(Vtbl4d2c, m_vt, 0x00);

// ---------------------------------------------------------------------------
// 0x00614d70 / 0x00614d90: copy a word and a two-bit state to caller storage.
// ---------------------------------------------------------------------------
struct GetPairA {
    s32 m_a;      // +0x00
    u32 m_state;  // +0x04
    void Get(s32* out) const;
};
DECOMP_OFFSET_ASSERT(GetPairA, m_a, 0x00);
DECOMP_OFFSET_ASSERT(GetPairA, m_state, 0x04);

struct GetPairB {
    s32 m_a;      // +0x00
    u32 m_state;  // +0x04
    void Get(s32* out) const;
};
DECOMP_OFFSET_ASSERT(GetPairB, m_a, 0x00);
DECOMP_OFFSET_ASSERT(GetPairB, m_state, 0x04);

// ---------------------------------------------------------------------------
// Further state-selected element accessors (same shape as TagIndex):
// 0x00614db0 (table 9) / 0x00614dd0 (table 0x12) / 0x00614ff0 (table 9).
// ---------------------------------------------------------------------------
struct TagIndexB {
    s32* m_data;  // +0x00
    u32 m_state;  // +0x04
    s32* Get();
};
DECOMP_OFFSET_ASSERT(TagIndexB, m_data, 0x00);
DECOMP_OFFSET_ASSERT(TagIndexB, m_state, 0x04);

struct TagIndexC {
    s32* m_data;  // +0x00
    u32 m_state;  // +0x04
    s32* Get();
};
DECOMP_OFFSET_ASSERT(TagIndexC, m_data, 0x00);
DECOMP_OFFSET_ASSERT(TagIndexC, m_state, 0x04);

struct TagIndexD {
    s32* m_data;  // +0x00
    u32 m_state;  // +0x04
    s32* Get();
};
DECOMP_OFFSET_ASSERT(TagIndexD, m_data, 0x00);
DECOMP_OFFSET_ASSERT(TagIndexD, m_state, 0x04);

// ---------------------------------------------------------------------------
// 0x00614ed0: store the word at +0x1C through an out pointer.
// ---------------------------------------------------------------------------
struct StoreOut1c {
    u8 m_pad00[0x1C];  // +0x00..+0x1B
    s32 m_x;           // +0x1C
    void Get(s32* out) const;
};
DECOMP_OFFSET_ASSERT(StoreOut1c, m_x, 0x1C);

// ---------------------------------------------------------------------------
// 0x00614fc0: two-word constructor.
// ---------------------------------------------------------------------------
struct Pair2e {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    Pair2e(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(Pair2e, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Pair2e, m_b, 0x04);

// ---------------------------------------------------------------------------
// 0x00614fe0: end() of a (first, count) pair (same shape as End4).
// ---------------------------------------------------------------------------
struct End4B {
    s32* m_first;  // +0x00
    s32 m_count;   // +0x04
    s32* End();
};
DECOMP_OFFSET_ASSERT(End4B, m_first, 0x00);
DECOMP_OFFSET_ASSERT(End4B, m_count, 0x04);

// ---------------------------------------------------------------------------
// 0x00614f90 / 0x00615100: word at +0x04 with the top bit masked off.
// ---------------------------------------------------------------------------
struct Flags31B {
    u8 m_pad00[0x04];
    u32 m_f;  // +0x04
    u32 Flags() const;
};
DECOMP_OFFSET_ASSERT(Flags31B, m_f, 0x04);

struct Flags31C {
    u8 m_pad00[0x04];
    u32 m_f;  // +0x04
    u32 Flags() const;
};
DECOMP_OFFSET_ASSERT(Flags31C, m_f, 0x04);

// ---------------------------------------------------------------------------
// 0x00615320 / 0x00615430: count resets; 0x00615370: word subtract;
// 0x00615480: push a pointed-to word.
// ---------------------------------------------------------------------------
struct CountResetE {
    s32 m_x;      // +0x00
    s32 m_count;  // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(CountResetE, m_count, 0x04);

struct CountResetF {
    s32 m_x;      // +0x00
    s32 m_count;  // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(CountResetF, m_count, 0x04);

struct Sub4 {
    s32 m_x;  // +0x00
    s32 m_n;  // +0x04
    void Sub(s32 n);
};
DECOMP_OFFSET_ASSERT(Sub4, m_n, 0x04);

struct PushVec {
    s32* m_data;  // +0x00
    s32 m_count;  // +0x04
    void Push(s32* v);
};
DECOMP_OFFSET_ASSERT(PushVec, m_data, 0x00);
DECOMP_OFFSET_ASSERT(PushVec, m_count, 0x04);

struct Triple8000s {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000s();
};
DECOMP_OFFSET_ASSERT(Triple8000s, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000s, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000s, m_c, 0x08);

struct Triple8000t {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000t();
};
DECOMP_OFFSET_ASSERT(Triple8000t, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000t, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000t, m_c, 0x08);

struct Triple8000u {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000u();
};
DECOMP_OFFSET_ASSERT(Triple8000u, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000u, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000u, m_c, 0x08);

struct Triple8000v {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000v();
};
DECOMP_OFFSET_ASSERT(Triple8000v, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000v, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000v, m_c, 0x08);

struct Triple8000w {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000w();
};
DECOMP_OFFSET_ASSERT(Triple8000w, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000w, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000w, m_c, 0x08);

struct Triple8000x {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000x();
};
DECOMP_OFFSET_ASSERT(Triple8000x, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000x, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000x, m_c, 0x08);

struct Triple8000y {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000y();
};
DECOMP_OFFSET_ASSERT(Triple8000y, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000y, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000y, m_c, 0x08);

struct Triple8000z {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000z();
};
DECOMP_OFFSET_ASSERT(Triple8000z, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000z, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000z, m_c, 0x08);

struct Triple8000aa {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000aa();
};
DECOMP_OFFSET_ASSERT(Triple8000aa, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000aa, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000aa, m_c, 0x08);

struct Triple8000ab {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000ab();
};
DECOMP_OFFSET_ASSERT(Triple8000ab, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000ab, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000ab, m_c, 0x08);

struct Triple8000ac {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000ac();
};
DECOMP_OFFSET_ASSERT(Triple8000ac, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000ac, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000ac, m_c, 0x08);

struct Triple8000ad {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000ad();
};
DECOMP_OFFSET_ASSERT(Triple8000ad, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000ad, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000ad, m_c, 0x08);

struct Triple8000ae {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000ae();
};
DECOMP_OFFSET_ASSERT(Triple8000ae, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple8000ae, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple8000ae, m_c, 0x08);


// ---------------------------------------------------------------------------
// More count resets (m_count at +0x04 = 0) and word subtracts.
// ---------------------------------------------------------------------------
struct CountResetG {
    s32 m_x;      // +0x00
    s32 m_count;  // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(CountResetG, m_count, 0x04);

struct CountResetH {
    s32 m_x;      // +0x00
    s32 m_count;  // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(CountResetH, m_count, 0x04);

struct CountResetI {
    s32 m_x;      // +0x00
    s32 m_count;  // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(CountResetI, m_count, 0x04);

struct CountResetJ {
    s32 m_x;      // +0x00
    s32 m_count;  // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(CountResetJ, m_count, 0x04);

struct CountResetK {
    s32 m_x;      // +0x00
    s32 m_count;  // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(CountResetK, m_count, 0x04);

struct CountResetL {
    s32 m_x;      // +0x00
    s32 m_count;  // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(CountResetL, m_count, 0x04);

struct CountResetM {
    s32 m_x;      // +0x00
    s32 m_count;  // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(CountResetM, m_count, 0x04);

struct CountResetN {
    s32 m_x;      // +0x00
    s32 m_count;  // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(CountResetN, m_count, 0x04);

struct CountResetO {
    s32 m_x;      // +0x00
    s32 m_count;  // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(CountResetO, m_count, 0x04);

struct Sub4B {
    s32 m_x;  // +0x00
    s32 m_n;  // +0x04
    void Sub(s32 n);
};
DECOMP_OFFSET_ASSERT(Sub4B, m_n, 0x04);

struct Sub4C {
    s32 m_x;  // +0x00
    s32 m_n;  // +0x04
    void Sub(s32 n);
};
DECOMP_OFFSET_ASSERT(Sub4C, m_n, 0x04);

struct Sub4D {
    s32 m_x;  // +0x00
    s32 m_n;  // +0x04
    void Sub(s32 n);
};
DECOMP_OFFSET_ASSERT(Sub4D, m_n, 0x04);


// ---------------------------------------------------------------------------
// Erase at index by moving the last element into the hole:
//   --m_count; if (i != m_count) m_data[i] = m_data[m_count];
// (0x00616130 / 0x00616310).
// ---------------------------------------------------------------------------
struct EraseVecA {
    s32* m_data;  // +0x00
    s32 m_count;  // +0x04
    void EraseAt(int i);
};
DECOMP_OFFSET_ASSERT(EraseVecA, m_data, 0x00);
DECOMP_OFFSET_ASSERT(EraseVecA, m_count, 0x04);

struct EraseVecB {
    s32* m_data;  // +0x00
    s32 m_count;  // +0x04
    void EraseAt(int i);
};
DECOMP_OFFSET_ASSERT(EraseVecB, m_data, 0x00);
DECOMP_OFFSET_ASSERT(EraseVecB, m_count, 0x04);

// ---------------------------------------------------------------------------
// Further tagged triples (0x00616500 / 0x00616520 / 0x00616580 / 0x00617280).
// ---------------------------------------------------------------------------
struct TaggedTripleE {
    void* m_p;  // +0x00
    s32 m_n;    // +0x04
    u32 m_cap;  // +0x08
    TaggedTripleE(void* p, s32 n, u32 cap);
};
DECOMP_OFFSET_ASSERT(TaggedTripleE, m_p, 0x00);
DECOMP_OFFSET_ASSERT(TaggedTripleE, m_n, 0x04);
DECOMP_OFFSET_ASSERT(TaggedTripleE, m_cap, 0x08);

struct TaggedTripleF {
    void* m_p;  // +0x00
    s32 m_n;    // +0x04
    u32 m_cap;  // +0x08
    TaggedTripleF(void* p, s32 n, u32 cap);
};
DECOMP_OFFSET_ASSERT(TaggedTripleF, m_p, 0x00);
DECOMP_OFFSET_ASSERT(TaggedTripleF, m_n, 0x04);
DECOMP_OFFSET_ASSERT(TaggedTripleF, m_cap, 0x08);

struct TaggedTripleG {
    void* m_p;  // +0x00
    s32 m_n;    // +0x04
    u32 m_cap;  // +0x08
    TaggedTripleG(void* p, s32 n, u32 cap);
};
DECOMP_OFFSET_ASSERT(TaggedTripleG, m_p, 0x00);
DECOMP_OFFSET_ASSERT(TaggedTripleG, m_n, 0x04);
DECOMP_OFFSET_ASSERT(TaggedTripleG, m_cap, 0x08);

struct TaggedTripleH {
    void* m_p;  // +0x00
    s32 m_n;    // +0x04
    u32 m_cap;  // +0x08
    TaggedTripleH(void* p, s32 n, u32 cap);
};
DECOMP_OFFSET_ASSERT(TaggedTripleH, m_p, 0x00);
DECOMP_OFFSET_ASSERT(TaggedTripleH, m_n, 0x04);
DECOMP_OFFSET_ASSERT(TaggedTripleH, m_cap, 0x08);


// ---------------------------------------------------------------------------
// Further pair getters (0x00616540 table 9 / 0x00616560 table 0x12).
// ---------------------------------------------------------------------------
struct GetPairC {
    s32 m_a;      // +0x00
    u32 m_state;  // +0x04
    void Get(s32* out) const;
};
DECOMP_OFFSET_ASSERT(GetPairC, m_a, 0x00);
DECOMP_OFFSET_ASSERT(GetPairC, m_state, 0x04);

struct GetPairD {
    s32 m_a;      // +0x00
    u32 m_state;  // +0x04
    void Get(s32* out) const;
};
DECOMP_OFFSET_ASSERT(GetPairD, m_a, 0x00);
DECOMP_OFFSET_ASSERT(GetPairD, m_state, 0x04);

// ---------------------------------------------------------------------------
// Further modulo indices into 12-byte arrays (0x006165a0 / 0x006165c0).
// ---------------------------------------------------------------------------
struct ModIndex12B {
    s32* m_data;  // +0x00
    u32 m_count;  // +0x04
    s32* At(u32 i);
};
DECOMP_OFFSET_ASSERT(ModIndex12B, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ModIndex12B, m_count, 0x04);

struct ModIndex12C {
    s32* m_data;  // +0x00
    u32 m_count;  // +0x04
    s32* At(u32 i);
};
DECOMP_OFFSET_ASSERT(ModIndex12C, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ModIndex12C, m_count, 0x04);

// ---------------------------------------------------------------------------
// 0x006165e0: { 0, 0, -1 } initialiser.
// ---------------------------------------------------------------------------
struct TripleNeg1 {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TripleNeg1();
};
DECOMP_OFFSET_ASSERT(TripleNeg1, m_c, 0x08);

// ---------------------------------------------------------------------------
// 0x00616600..0x006166d0: (pointer, 1) constructors.
// ---------------------------------------------------------------------------
struct Pair1A {
    void* m_p;  // +0x00
    s32 m_one;  // +0x04
    Pair1A(void* p);
};
DECOMP_OFFSET_ASSERT(Pair1A, m_one, 0x04);

struct Pair1B {
    void* m_p;  // +0x00
    s32 m_one;  // +0x04
    Pair1B(void* p);
};
DECOMP_OFFSET_ASSERT(Pair1B, m_one, 0x04);

struct Pair1C {
    void* m_p;  // +0x00
    s32 m_one;  // +0x04
    Pair1C(void* p);
};
DECOMP_OFFSET_ASSERT(Pair1C, m_one, 0x04);

struct Pair1D {
    void* m_p;  // +0x00
    s32 m_one;  // +0x04
    Pair1D(void* p);
};
DECOMP_OFFSET_ASSERT(Pair1D, m_one, 0x04);

struct Pair1E {
    void* m_p;  // +0x00
    s32 m_one;  // +0x04
    Pair1E(void* p);
};
DECOMP_OFFSET_ASSERT(Pair1E, m_one, 0x04);

// ---------------------------------------------------------------------------
// 0x00616680: vtable 0x00BF4D58 plus the word pointed to by the argument.
// ---------------------------------------------------------------------------
struct VtCtorD {
    void* m_vt;  // +0x00
    s32 m_x;     // +0x04
    VtCtorD(s32* p);
};
DECOMP_OFFSET_ASSERT(VtCtorD, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(VtCtorD, m_x, 0x04);

// ---------------------------------------------------------------------------
// 0x00616710: copy six words from source +0x08..+0x1C into the same offsets.
// ---------------------------------------------------------------------------
struct Copy8Fields {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_08;          // +0x08
    s32 m_0c;          // +0x0C
    s32 m_10;          // +0x10
    s32 m_14;          // +0x14
    s32 m_18;          // +0x18
    s32 m_1c;          // +0x1C
    Copy8Fields(Copy8Fields* src);
};
DECOMP_OFFSET_ASSERT(Copy8Fields, m_08, 0x08);
DECOMP_OFFSET_ASSERT(Copy8Fields, m_1c, 0x1C);

// ---------------------------------------------------------------------------
// 0x006172e0: another { 0, 0, 0x80000000 } initialiser.
// ---------------------------------------------------------------------------
struct Triple8000af {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000af();
};
DECOMP_OFFSET_ASSERT(Triple8000af, m_c, 0x08);

// ---------------------------------------------------------------------------
// 0x006174d0: two-level table lookup with a default.
// ---------------------------------------------------------------------------
struct Lookup {
    u8 m_pad00[0x24];   // +0x00..+0x23
    s32 m_default;      // +0x24
    u8 m_pad28[0x21C];   // +0x28..+0x243
    s32 m_table[1];     // +0x244
    s32 Get(int l, int h) const;
};
DECOMP_OFFSET_ASSERT(Lookup, m_default, 0x24);
DECOMP_OFFSET_ASSERT(Lookup, m_table, 0x244);

// ---------------------------------------------------------------------------
// 0x00617780 / 0x006177a0: (word, *p, p[1]) constructors.
// ---------------------------------------------------------------------------
struct PairCtor2A {
    s32 m0;  // +0x00
    s32 m1;  // +0x04
    s32 m2;  // +0x08
    PairCtor2A(s32 v, s32* p);
};
DECOMP_OFFSET_ASSERT(PairCtor2A, m2, 0x08);

struct PairCtor2B {
    s32 m0;  // +0x00
    s32 m1;  // +0x04
    s32 m2;  // +0x08
    PairCtor2B(s32 v, s32* p);
};
DECOMP_OFFSET_ASSERT(PairCtor2B, m2, 0x08);

// ---------------------------------------------------------------------------
// 0x00617870: re-tag the pointer pair from the table entry.
// ---------------------------------------------------------------------------
struct TaggedPtr {
    s32* m_ptr;  // +0x00
    u32 m_tag;   // +0x04
    void Update();
};
DECOMP_OFFSET_ASSERT(TaggedPtr, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(TaggedPtr, m_tag, 0x04);


// ---------------------------------------------------------------------------
// 0x006177c0 / 0x00617810 / 0x00618880 / 0x00618af0: further
// { 0, 0, 0x80000000 } initialisers.
// ---------------------------------------------------------------------------
struct Triple8000ag {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000ag();
};
DECOMP_OFFSET_ASSERT(Triple8000ag, m_c, 0x08);

struct Triple8000ah {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000ah();
};
DECOMP_OFFSET_ASSERT(Triple8000ah, m_c, 0x08);

struct Triple8000ai {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000ai();
};
DECOMP_OFFSET_ASSERT(Triple8000ai, m_c, 0x08);

struct Triple8000aj {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    u32 m_c;  // +0x08
    Triple8000aj();
};
DECOMP_OFFSET_ASSERT(Triple8000aj, m_c, 0x08);

// ---------------------------------------------------------------------------
// 0x00617ae0: word subtract (same shape as Sub4).
// ---------------------------------------------------------------------------
struct Sub4E {
    s32 m_x;  // +0x00
    s32 m_n;  // +0x04
    void Sub(s32 n);
};
DECOMP_OFFSET_ASSERT(Sub4E, m_n, 0x04);

// ---------------------------------------------------------------------------
// 0x00618cb0: two words at +0x50/+0x54 set to -1.
// ---------------------------------------------------------------------------
struct Ctor12 {
    u8 m_pad00[0x50];  // +0x00..+0x4F
    s32 m_a;           // +0x50
    s32 m_b;           // +0x54
    Ctor12();
};
DECOMP_OFFSET_ASSERT(Ctor12, m_a, 0x50);
DECOMP_OFFSET_ASSERT(Ctor12, m_b, 0x54);

// ---------------------------------------------------------------------------
// 0x00618a80: erase at index for 16-byte elements.
// ---------------------------------------------------------------------------
struct EraseVec16 {
    E16* m_data;  // +0x00
    s32 m_count;  // +0x04
    void EraseAt(int i);
};
DECOMP_OFFSET_ASSERT(EraseVec16, m_data, 0x00);
DECOMP_OFFSET_ASSERT(EraseVec16, m_count, 0x04);

// ---------------------------------------------------------------------------
// 0x00618ac0: zero three words (at +0x00, +0x04, +0x0C) of n 16-byte
// elements.
// ---------------------------------------------------------------------------
struct E16z {
    s32 m_a;          // +0x00
    s32 m_b;          // +0x04
    u8 m_pad08[0x04];  // +0x08..+0x0B
    s32 m_c;          // +0x0C
};


// ---------------------------------------------------------------------------
// 0x0060fc90: constructor of a 0x2C-byte record: pointer at +0x00, four
// copied words at +0x10..+0x1C, 1.0f at +0x20 and two zero floats after it.
// ---------------------------------------------------------------------------
struct Vec7 {
    void* m_p;         // +0x00
    u8 m_pad04[0x0C];  // +0x04..+0x0F
    s32 m_10;          // +0x10
    s32 m_14;          // +0x14
    s32 m_18;          // +0x18
    s32 m_1c;          // +0x1C
    float m_20;        // +0x20
    float m_24;        // +0x24
    float m_28;        // +0x28
    Vec7(void* p, s32* v);
};
DECOMP_OFFSET_ASSERT(Vec7, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Vec7, m_1c, 0x1C);
DECOMP_OFFSET_ASSERT(Vec7, m_20, 0x20);
DECOMP_OFFSET_ASSERT(Vec7, m_28, 0x28);


// ---------------------------------------------------------------------------
// 0x0060fec0: bit-hash of the three floats reached through the pointer at
// +0x00.
// ---------------------------------------------------------------------------
struct HashPtr {
    float* m_p;  // +0x00
    int Hash() const;
};
DECOMP_OFFSET_ASSERT(HashPtr, m_p, 0x00);


// ---------------------------------------------------------------------------
// Virtual tail-forwarders (0x00611420..0x00612c30): the second stack argument
// is scaled by the element size and forwarded, unchanged otherwise, to the
// virtual slot at vtable offset +0x10. One shape, one site per element size;
// where two sites share a size they are still separate functions.
// ---------------------------------------------------------------------------
struct VtFwd {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void slot(s32 a, s32 b);
};

#define EXEQ_SCALE_FWD(Name)          \
    struct Name {                      \
        void Forward(s32 a, s32 b);    \
    };
EXEQ_SCALE_FWD(Scale8a)
EXEQ_SCALE_FWD(Scale4a)
EXEQ_SCALE_FWD(Scale8b)
EXEQ_SCALE_FWD(Scale64a)
EXEQ_SCALE_FWD(Scale112a)
EXEQ_SCALE_FWD(Scale4b)
EXEQ_SCALE_FWD(Scale4c)
EXEQ_SCALE_FWD(Scale12a)
EXEQ_SCALE_FWD(Scale12b)
EXEQ_SCALE_FWD(Scale4d)
EXEQ_SCALE_FWD(Scale32a)
EXEQ_SCALE_FWD(Scale12c)
EXEQ_SCALE_FWD(Scale4e)
EXEQ_SCALE_FWD(Scale8c)
EXEQ_SCALE_FWD(Scale12d)
EXEQ_SCALE_FWD(Scale8e)
EXEQ_SCALE_FWD(Scale20a)
EXEQ_SCALE_FWD(Scale8f)
EXEQ_SCALE_FWD(Scale16a)
#undef EXEQ_SCALE_FWD

}  // namespace exe_q
