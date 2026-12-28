#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00480000..0x0049ffff leaf helpers (unit exe/exe_e).
//
// The mid-range of this exe is dominated by whole-program-optimized
// (/GL + /LTCG) block copy helpers that take their arguments in custom
// registers (ecx/edx/eax/esi read before write). Those are NOT annotated
// here; see the "LTCG custom-register blockers" note in exe_e.cpp for the
// per-function evidence. Everything in this header uses a standard ABI.
// ---------------------------------------------------------------------------

namespace exe_e {

// ---------------------------------------------------------------------------
// 4-byte-element array (begin at +0x0C, end at +0x10): Size() = (end-begin)>>2
// (identical inlined accessor on five distinct classes).
// ---------------------------------------------------------------------------
struct Arr4A {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    s32 m_last;          // +0x10
    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4A, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4A, m_last, 0x10);

struct Arr4B {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    s32 m_last;          // +0x10
    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4B, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4B, m_last, 0x10);

struct Arr4C {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    s32 m_last;          // +0x10
    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4C, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4C, m_last, 0x10);

struct Arr4D {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    s32 m_last;          // +0x10
    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4D, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4D, m_last, 0x10);

struct Arr4E {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    s32 m_last;          // +0x10
    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4E, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4E, m_last, 0x10);

// ---------------------------------------------------------------------------
// Same 4-byte-element layout, but reports whether any 4-byte-aligned element
// is present: ((end - begin) & ~3) == 0 (i.e. no complete element).
// ---------------------------------------------------------------------------
struct Arr4F {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    s32 m_last;          // +0x10
    int IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(Arr4F, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4F, m_last, 0x10);

struct Arr4G {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    s32 m_last;          // +0x10
    int IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(Arr4G, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4G, m_last, 0x10);

// ---------------------------------------------------------------------------
// Same (end - begin) >> 2 accessor on a class whose array sits at +0x88.
// ---------------------------------------------------------------------------
struct WideArr4 {
    u8 m_pad00[0x88];   // +0x00..+0x87
    s32 m_first;         // +0x88
    s32 m_last;          // +0x8C
    int Size() const;
};
DECOMP_OFFSET_ASSERT(WideArr4, m_first, 0x88);
DECOMP_OFFSET_ASSERT(WideArr4, m_last, 0x8C);

// ---------------------------------------------------------------------------
// 16-byte-stride table element accessor: this + (index << 4).
// ---------------------------------------------------------------------------
struct Slot16 {
    u8* GetAt(int index);
};

// ---------------------------------------------------------------------------
// Element-count helpers over an array of N-byte elements
// (begin pointer at +0x0C, last pointer at +0x14). All report 0 when the
// begin pointer is null, otherwise (last - first) / N. One class per
// element size N; the divisor is the size class of the stored element.
// ---------------------------------------------------------------------------
struct Elems12 {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    u8 m_pad10[0x04];    // +0x10..+0x13
    s32 m_last;          // +0x14
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(Elems12, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Elems12, m_last, 0x14);

struct Elems20 {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    u8 m_pad10[0x04];    // +0x10..+0x13
    s32 m_last;          // +0x14
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(Elems20, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Elems20, m_last, 0x14);

struct Elems24 {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    u8 m_pad10[0x04];    // +0x10..+0x13
    s32 m_last;          // +0x14
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(Elems24, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Elems24, m_last, 0x14);

struct Elems28 {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    u8 m_pad10[0x04];    // +0x10..+0x13
    s32 m_last;          // +0x14
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(Elems28, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Elems28, m_last, 0x14);

struct Elems48 {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    u8 m_pad10[0x04];    // +0x10..+0x13
    s32 m_last;          // +0x14
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(Elems48, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Elems48, m_last, 0x14);

struct Elems56A {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    u8 m_pad10[0x04];    // +0x10..+0x13
    s32 m_last;          // +0x14
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(Elems56A, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Elems56A, m_last, 0x14);

struct Elems56B {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    u8 m_pad10[0x04];    // +0x10..+0x13
    s32 m_last;          // +0x14
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(Elems56B, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Elems56B, m_last, 0x14);

struct Elems92 {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    u8 m_pad10[0x04];    // +0x10..+0x13
    s32 m_last;          // +0x14
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(Elems92, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Elems92, m_last, 0x14);

struct Elems120 {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    u8 m_pad10[0x04];    // +0x10..+0x13
    s32 m_last;          // +0x14
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(Elems120, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Elems120, m_last, 0x14);

struct Elems196 {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    u8 m_pad10[0x04];    // +0x10..+0x13
    s32 m_last;          // +0x14
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(Elems196, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Elems196, m_last, 0x14);

// ---------------------------------------------------------------------------
// Intrusive doubly-linked list nodes used by the splice helpers at
// 0x0049da70 / 0x0049dad0 (sentinel flag at +0x11). m_alt is a secondary
// link; m_prev/m_next form the primary ring. The owner object exposes the
// list root at +0x18.
// ---------------------------------------------------------------------------
struct Owner11;

struct Node11 {
    Node11* m_alt;       // +0x00
    Node11* m_prev;      // +0x04
    Node11* m_next;      // +0x08
    u8 m_pad0C[0x05];    // +0x0C..+0x10
    u8 m_isnil;          // +0x11 (sentinel node flag)
    void SpliceAlt(Owner11* owner);
    void SpliceNext(Owner11* owner);
};
DECOMP_OFFSET_ASSERT(Node11, m_alt, 0x00);
DECOMP_OFFSET_ASSERT(Node11, m_prev, 0x04);
DECOMP_OFFSET_ASSERT(Node11, m_next, 0x08);
DECOMP_OFFSET_ASSERT(Node11, m_isnil, 0x11);

struct Owner11 {
    u8 m_pad00[0x18];    // +0x00..+0x17
    Node11* m_root;      // +0x18
};
DECOMP_OFFSET_ASSERT(Owner11, m_root, 0x18);

// ---------------------------------------------------------------------------
// Same splice shapes on a node type with the sentinel flag at +0x29
// (0x0048f620 / 0x0048f680).
// ---------------------------------------------------------------------------
struct Owner29;

struct Node29 {
    Node29* m_alt;       // +0x00
    Node29* m_prev;      // +0x04
    Node29* m_next;      // +0x08
    u8 m_pad0C[0x1D];    // +0x0C..+0x28
    u8 m_isnil;          // +0x29 (sentinel node flag)
    void SpliceAlt(Owner29* owner);
    void SpliceNext(Owner29* owner);
};
DECOMP_OFFSET_ASSERT(Node29, m_alt, 0x00);
DECOMP_OFFSET_ASSERT(Node29, m_prev, 0x04);
DECOMP_OFFSET_ASSERT(Node29, m_next, 0x08);
DECOMP_OFFSET_ASSERT(Node29, m_isnil, 0x29);

struct Owner29 {
    u8 m_pad00[0x18];    // +0x00..+0x17
    Node29* m_root;      // +0x18
};
DECOMP_OFFSET_ASSERT(Owner29, m_root, 0x18);

// ---------------------------------------------------------------------------
// Small thiscall accessors in the same range:
//   0x00481e90  flag word at +0x28, cleared of bit 0
//   0x00482350  address of the member at +0x80
//   0x00482490  address of the member at +0x160
//   0x00487470  store of an address constant into the object's first word
// ---------------------------------------------------------------------------
struct Flagged28 {
    u8 m_pad00[0x28];    // +0x00..+0x27
    u32 m_flags;         // +0x28
    u32 MaskedFlags() const;
};
DECOMP_OFFSET_ASSERT(Flagged28, m_flags, 0x28);

struct Member80 {
    u8 m_pad00[0x80];    // +0x00..+0x7F
    u8 m_data;           // +0x80
    u8* Data();
};
DECOMP_OFFSET_ASSERT(Member80, m_data, 0x80);

struct Member160 {
    u8 m_pad00[0x160];   // +0x00..+0x15F
    u8 m_data;           // +0x160
    u8* Data();
};
DECOMP_OFFSET_ASSERT(Member160, m_data, 0x160);

struct VtblHolder {
    void* m_vtbl;        // +0x00
    void SetVtbl();
};
DECOMP_OFFSET_ASSERT(VtblHolder, m_vtbl, 0x00);

} // namespace exe_e
