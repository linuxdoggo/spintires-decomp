#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00540000..0x0055ffff standard-ABI leaves (unit exe/exe_k).
//
// As in the other exe units, this range is dominated by whole-program-
// optimized (/GL + /LTCG) helpers: block copy loops that take src in ECX,
// end in EDX, dst in EAX (caller-clean `ret` despite stack args, plus the
// `leal (%esp), %esp` LTCG artifact), and x87 helpers that consume EAX
// live-in. None of those carry a standard C++ calling convention; they are
// NOT annotated here — see the per-function evidence list at the bottom of
// exe_k.cpp. Everything below uses a standard ABI.
// ---------------------------------------------------------------------------

namespace exe_k {

// ---------------------------------------------------------------------------
// Byte-range size getters: (last@+0x10 - first@+0x0C) >> k, one class per
// element size k (identical code shape on distinct classes).
// ---------------------------------------------------------------------------

struct Arr8 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    s32 m_first;       // +0x0C
    s32 m_last;        // +0x10

    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr8, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr8, m_last, 0x10);

struct Arr4a {
    u8 m_pad00[0x0C];
    s32 m_first;
    s32 m_last;

    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4a, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4a, m_last, 0x10);

struct Arr4b {
    u8 m_pad00[0x0C];
    s32 m_first;
    s32 m_last;

    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4b, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4b, m_last, 0x10);

struct Arr4c {
    u8 m_pad00[0x0C];
    s32 m_first;
    s32 m_last;

    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4c, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4c, m_last, 0x10);

struct Arr4d {
    u8 m_pad00[0x0C];
    s32 m_first;
    s32 m_last;

    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4d, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4d, m_last, 0x10);

struct Arr4e {
    u8 m_pad00[0x0C];
    s32 m_first;
    s32 m_last;

    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4e, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4e, m_last, 0x10);

struct Arr4f {
    u8 m_pad00[0x0C];
    s32 m_first;
    s32 m_last;

    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4f, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4f, m_last, 0x10);

struct Arr4g {
    u8 m_pad00[0x0C];
    s32 m_first;
    s32 m_last;

    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4g, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4g, m_last, 0x10);

struct Arr4h {
    u8 m_pad00[0x0C];
    s32 m_first;
    s32 m_last;

    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4h, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4h, m_last, 0x10);

struct Arr16a {
    u8 m_pad00[0x0C];
    s32 m_first;
    s32 m_last;

    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr16a, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr16a, m_last, 0x10);

struct Arr16b {
    u8 m_pad00[0x0C];
    s32 m_first;
    s32 m_last;

    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr16b, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr16b, m_last, 0x10);

struct Arr64 {
    u8 m_pad00[0x0C];
    s32 m_first;
    s32 m_last;

    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr64, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr64, m_last, 0x10);

// ---------------------------------------------------------------------------
// Byte-range emptiness probe: ((last@+0x10 - first@+0x0C) & ~3) == 0
// (no complete 4-byte element present).
// ---------------------------------------------------------------------------

struct Empty4 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    s32 m_first;       // +0x0C
    s32 m_last;        // +0x10

    int IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(Empty4, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Empty4, m_last, 0x10);

// ---------------------------------------------------------------------------
// Zero probe: m_val@+0x1C == 0.
// ---------------------------------------------------------------------------

struct RefZ {
    u8 m_pad00[0x1C];  // +0x00..+0x1B
    u32 m_val;         // +0x1C

    bool isZero();
};
DECOMP_OFFSET_ASSERT(RefZ, m_val, 0x1C);

// ---------------------------------------------------------------------------
// Guarded refcount release: m_ptr@+0x18, m_refs@+0x1C.
// if (m_refs) { --m_refs; if (!m_refs) m_ptr = 0; }
// ---------------------------------------------------------------------------

struct RefDec {
    u8 m_pad00[0x18];  // +0x00..+0x17
    void* m_ptr;       // +0x18
    u32 m_refs;        // +0x1C

    void release();
};
DECOMP_OFFSET_ASSERT(RefDec, m_ptr, 0x18);
DECOMP_OFFSET_ASSERT(RefDec, m_refs, 0x1C);

// ---------------------------------------------------------------------------
// Guarded container-element counters: begin@+0x0C, end@+0x14; 0 when begin
// is null, otherwise (end - begin) / N. One class per element size N.
// ---------------------------------------------------------------------------

struct Elems12 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    s32 m_begin;       // +0x0C
    u8 m_pad10[0x04];  // +0x10..+0x13
    s32 m_end;         // +0x14

    int count();
};
DECOMP_OFFSET_ASSERT(Elems12, m_begin, 0x0C);
DECOMP_OFFSET_ASSERT(Elems12, m_end, 0x14);

struct Elems24a {
    u8 m_pad00[0x0C];
    s32 m_begin;
    u8 m_pad10[0x04];
    s32 m_end;

    int count();
};
DECOMP_OFFSET_ASSERT(Elems24a, m_begin, 0x0C);
DECOMP_OFFSET_ASSERT(Elems24a, m_end, 0x14);

struct Elems24b {
    u8 m_pad00[0x0C];
    s32 m_begin;
    u8 m_pad10[0x04];
    s32 m_end;

    int count();
};
DECOMP_OFFSET_ASSERT(Elems24b, m_begin, 0x0C);
DECOMP_OFFSET_ASSERT(Elems24b, m_end, 0x14);

struct Elems24c {
    u8 m_pad00[0x0C];
    s32 m_begin;
    u8 m_pad10[0x04];
    s32 m_end;

    int count();
};
DECOMP_OFFSET_ASSERT(Elems24c, m_begin, 0x0C);
DECOMP_OFFSET_ASSERT(Elems24c, m_end, 0x14);

struct Elems28 {
    u8 m_pad00[0x0C];
    s32 m_begin;
    u8 m_pad10[0x04];
    s32 m_end;

    int count();
};
DECOMP_OFFSET_ASSERT(Elems28, m_begin, 0x0C);
DECOMP_OFFSET_ASSERT(Elems28, m_end, 0x14);

struct Elems48 {
    u8 m_pad00[0x0C];
    s32 m_begin;
    u8 m_pad10[0x04];
    s32 m_end;

    int count();
};
DECOMP_OFFSET_ASSERT(Elems48, m_begin, 0x0C);
DECOMP_OFFSET_ASSERT(Elems48, m_end, 0x14);

struct Elems60 {
    u8 m_pad00[0x0C];
    s32 m_begin;
    u8 m_pad10[0x04];
    s32 m_end;

    int count();
};
DECOMP_OFFSET_ASSERT(Elems60, m_begin, 0x0C);
DECOMP_OFFSET_ASSERT(Elems60, m_end, 0x14);

struct Elems108 {
    u8 m_pad00[0x0C];
    s32 m_begin;
    u8 m_pad10[0x04];
    s32 m_end;

    int count();
};
DECOMP_OFFSET_ASSERT(Elems108, m_begin, 0x0C);
DECOMP_OFFSET_ASSERT(Elems108, m_end, 0x14);

// ---------------------------------------------------------------------------
// Chained float getter: m_a@+0x00, m_b@+0x04. Returns *(float*)(m_a + 0x28)
// when m_a is non-null, otherwise *(float*)(m_b + 0x30).
// ---------------------------------------------------------------------------

struct FSrcA {
    u8 m_pad00[0x28];  // +0x00..+0x27
    float m_val;       // +0x28
};
DECOMP_OFFSET_ASSERT(FSrcA, m_val, 0x28);

struct FSrcB {
    u8 m_pad00[0x30];  // +0x00..+0x2F
    float m_val;       // +0x30
};
DECOMP_OFFSET_ASSERT(FSrcB, m_val, 0x30);

struct FGet {
    FSrcA* m_a;  // +0x00
    FSrcB* m_b;  // +0x04

    float get() const;
};
DECOMP_OFFSET_ASSERT(FGet, m_a, 0x00);
DECOMP_OFFSET_ASSERT(FGet, m_b, 0x04);
DECOMP_SIZE_ASSERT(FGet, 0x08);

// ---------------------------------------------------------------------------
// Intrusive doubly-linked list nodes used by the splice helpers at
// 0x0054edc0 / 0x0054ee30 (sentinel flag at +0x2D). m_prev/m_next form the
// primary ring; m_alt is a secondary link. The owner object exposes the
// list root at +0x18 (same shape as exe_e's Node11/Node29 helpers).
// ---------------------------------------------------------------------------

struct Owner2d;

struct Node2d {
    Node2d* m_alt;      // +0x00
    Node2d* m_prev;     // +0x04
    Node2d* m_next;     // +0x08
    u8 m_pad0C[0x21];   // +0x0C..+0x2C
    u8 m_isnil;         // +0x2D (sentinel node flag)

    void SpliceAlt(Owner2d* owner);
    void SpliceNext(Owner2d* owner);
};
DECOMP_OFFSET_ASSERT(Node2d, m_alt, 0x00);
DECOMP_OFFSET_ASSERT(Node2d, m_prev, 0x04);
DECOMP_OFFSET_ASSERT(Node2d, m_next, 0x08);
DECOMP_OFFSET_ASSERT(Node2d, m_isnil, 0x2D);

struct Owner2d {
    u8 m_pad00[0x18];  // +0x00..+0x17
    Node2d* m_root;    // +0x18
};
DECOMP_OFFSET_ASSERT(Owner2d, m_root, 0x18);

} // namespace exe_k
