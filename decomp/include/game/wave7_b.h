#pragma once

#include "decomp_macros.h"

namespace wave7_b {

struct Tree11;

// ---------------------------------------------------------------------------
// 0x14-byte std::_Tree-like node (color/+0x10, isNil/+0x11) used by
// 0x1003ce70, 0x1003d230, 0x1004a480, 0x1004a4f0, 0x1004b9c0, 0x1004be10.
// ---------------------------------------------------------------------------
struct Node11 {
    Node11* m_left;     // +0x00
    Node11* m_parent;   // +0x04
    Node11* m_right;    // +0x08
    u8 m_pad0C[0x05];   // +0x0C..+0x10
    u8 m_isNil;         // +0x11
    u8 m_pad12[0x02];   // +0x12..+0x13

    void rrotate(Tree11* tree);
};
DECOMP_OFFSET_ASSERT(Node11, m_left, 0x00);
DECOMP_OFFSET_ASSERT(Node11, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(Node11, m_right, 0x08);
DECOMP_OFFSET_ASSERT(Node11, m_isNil, 0x11);

struct Tree11 {
    u8 m_pad00[0x18];   // +0x00..+0x17
    Node11* m_myhead;   // +0x18
};
DECOMP_OFFSET_ASSERT(Tree11, m_myhead, 0x18);

struct Tree15;

struct Node15 {
    Node15* m_left;     // +0x00
    Node15* m_parent;   // +0x04
    Node15* m_right;    // +0x08
    u8 m_pad0C[0x09];   // +0x0C..+0x14
    u8 m_isNil;         // +0x15
    u8 m_pad16[0x02];   // +0x16..+0x17

    void lrotate(Tree15* tree);
};
DECOMP_OFFSET_ASSERT(Node15, m_left, 0x00);
DECOMP_OFFSET_ASSERT(Node15, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(Node15, m_right, 0x08);
DECOMP_OFFSET_ASSERT(Node15, m_isNil, 0x15);

struct Tree15 {
    u8 m_pad00[0x18];   // +0x00..+0x17
    Node15* m_myhead;   // +0x18
};
DECOMP_OFFSET_ASSERT(Tree15, m_myhead, 0x18);

struct Iter11 {
    void* m_cont;       // +0x00
    Node11* m_ptr;      // +0x04
};
DECOMP_OFFSET_ASSERT(Iter11, m_cont, 0x00);
DECOMP_OFFSET_ASSERT(Iter11, m_ptr, 0x04);
DECOMP_SIZE_ASSERT(Iter11, 0x08);

// ---------------------------------------------------------------------------
// 0x10038ac0 owner/link layout
// ---------------------------------------------------------------------------
struct Vec12 {
    float x;            // +0x00
    float y;            // +0x04
    float z;            // +0x08
};
DECOMP_OFFSET_ASSERT(Vec12, x, 0x00);
DECOMP_OFFSET_ASSERT(Vec12, y, 0x04);
DECOMP_OFFSET_ASSERT(Vec12, z, 0x08);
DECOMP_SIZE_ASSERT(Vec12, 0x0C);

struct CopyPair24 {
    Vec12 m_first;      // +0x00
    Vec12 m_second;     // +0x0C
};
DECOMP_OFFSET_ASSERT(CopyPair24, m_first, 0x00);
DECOMP_OFFSET_ASSERT(CopyPair24, m_second, 0x0C);
DECOMP_SIZE_ASSERT(CopyPair24, 0x18);

struct Wave7Link {
    u8 m_pad00[0x458];  // +0x000..+0x457
    Wave7Link* m_alt;   // +0x458
};
DECOMP_OFFSET_ASSERT(Wave7Link, m_alt, 0x458);

struct Wave7Selector {
    u8 m_pad00[0x04];       // +0x00..+0x03
    Wave7Link* m_link;      // +0x04
    u8 m_pad08[0x4C];       // +0x08..+0x53
    int m_state;            // +0x54
    CopyPair24 m_dst;       // +0x58..+0x6F
    float m_extra;          // +0x70..+0x73
    CopyPair24 m_src;       // +0x74..+0x8B
};
DECOMP_OFFSET_ASSERT(Wave7Selector, m_link, 0x04);
DECOMP_OFFSET_ASSERT(Wave7Selector, m_state, 0x54);
DECOMP_OFFSET_ASSERT(Wave7Selector, m_dst, 0x58);
DECOMP_OFFSET_ASSERT(Wave7Selector, m_extra, 0x70);
DECOMP_OFFSET_ASSERT(Wave7Selector, m_src, 0x74);

// ---------------------------------------------------------------------------
// 0x1003d5c0 quad builder layout
// ---------------------------------------------------------------------------
struct Int2 {
    u32 a;              // +0x00
    u32 b;              // +0x04
};
DECOMP_OFFSET_ASSERT(Int2, a, 0x00);
DECOMP_OFFSET_ASSERT(Int2, b, 0x04);
DECOMP_SIZE_ASSERT(Int2, 0x08);

struct Float2 {
    float x;            // +0x00
    float y;            // +0x04
};
DECOMP_OFFSET_ASSERT(Float2, x, 0x00);
DECOMP_OFFSET_ASSERT(Float2, y, 0x04);
DECOMP_SIZE_ASSERT(Float2, 0x08);

struct Float4 {
    float x;            // +0x00
    float y;            // +0x04
    float z;            // +0x08
    float w;            // +0x0C
};
DECOMP_OFFSET_ASSERT(Float4, x, 0x00);
DECOMP_OFFSET_ASSERT(Float4, y, 0x04);
DECOMP_OFFSET_ASSERT(Float4, z, 0x08);
DECOMP_OFFSET_ASSERT(Float4, w, 0x0C);
DECOMP_SIZE_ASSERT(Float4, 0x10);

struct QuadOut {
    Float4 m_vec;       // +0x00..+0x0F
    u32 m_a;            // +0x10
    u32 m_b;            // +0x14
};
DECOMP_OFFSET_ASSERT(QuadOut, m_vec, 0x00);
DECOMP_OFFSET_ASSERT(QuadOut, m_a, 0x10);
DECOMP_OFFSET_ASSERT(QuadOut, m_b, 0x14);
DECOMP_SIZE_ASSERT(QuadOut, 0x18);

// ---------------------------------------------------------------------------
// 0x10053d80 range-check layout
// ---------------------------------------------------------------------------
struct RangeInner {
    u8 m_pad00[0x48];   // +0x00..+0x47
    int m_begin;        // +0x48
    int m_end;          // +0x4C
};
DECOMP_OFFSET_ASSERT(RangeInner, m_begin, 0x48);
DECOMP_OFFSET_ASSERT(RangeInner, m_end, 0x4C);

struct RangeOuter {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    RangeInner* m_obj;  // +0x0C
};
DECOMP_OFFSET_ASSERT(RangeOuter, m_obj, 0x0C);

// ---------------------------------------------------------------------------
// 0x1005e300 key compare layout
// ---------------------------------------------------------------------------
struct KeyPair {
    u8 m_pad00[0x08];   // +0x00..+0x07
    int m_key;          // +0x08
};
DECOMP_OFFSET_ASSERT(KeyPair, m_key, 0x08);

// ---------------------------------------------------------------------------
// 0x1004f970 scalar deleting-destructor helper (calls custom pool delete
// FUN_100a5610; vtable store at 0x10104390).
// ---------------------------------------------------------------------------
struct Wave7Obj {
    void* m_vtbl;               // +0x00
    void* DeletingDtor(unsigned int flags);
};
DECOMP_OFFSET_ASSERT(Wave7Obj, m_vtbl, 0x00);
DECOMP_SIZE_ASSERT(Wave7Obj, 0x04);

} // namespace wave7_b
