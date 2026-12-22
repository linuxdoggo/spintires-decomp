#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00ac0000..0x00adffff helpers (unit exe/exe_bc).
//
// SpinTires.exe has no PE .reloc section: every data reference (global, float
// constant, vtable) is pinned with an explicit
// `// RELOC: <off> DIR32 <symbol>` annotation in exe_bc.cpp.
// ---------------------------------------------------------------------------

namespace exe_bc {

// A 3-float row whose first live element sits at +0x08.
struct Row3 {
    float m_pad00[2];  // +0x00..+0x07
    float m_x;         // +0x08
    float m_y;         // +0x0C
    float m_z;         // +0x10
};
DECOMP_OFFSET_ASSERT(Row3, m_x, 0x08);
DECOMP_OFFSET_ASSERT(Row3, m_y, 0x0C);
DECOMP_OFFSET_ASSERT(Row3, m_z, 0x10);

// A 16-byte-strided vector whose live element sits at +0x08.
struct Vec4 {
    float m_pad00[2];  // +0x00..+0x07
    float m_x;         // +0x08
    float m_pad0c;     // +0x0C
};
DECOMP_SIZE_ASSERT(Vec4, 0x10);
DECOMP_OFFSET_ASSERT(Vec4, m_x, 0x08);

// ---------------------------------------------------------------------------
// Node with a signed byte self-relative offset (+0x10) and a kind byte (+0x18).
// ---------------------------------------------------------------------------
struct SubNode {
    u8 m_pad00[0x10];  // +0x00..+0x0F
    s8 m_baseOffset;   // +0x10
    u8 m_pad11[0x07];  // +0x11..+0x17
    u8 m_kind;         // +0x18
};
DECOMP_OFFSET_ASSERT(SubNode, m_baseOffset, 0x10);
DECOMP_OFFSET_ASSERT(SubNode, m_kind, 0x18);

// 16-byte table entry whose tag lives at +0x00.
struct Entry {
    u32 m_type;       // +0x00
    u8 m_pad04[0x0C];  // +0x04..+0x0F
};
DECOMP_SIZE_ASSERT(Entry, 0x10);
DECOMP_OFFSET_ASSERT(Entry, m_type, 0x00);

// Pointer/count pair reached through the self-relative base (+0x7C/+0x80).
struct EntryTable {
    u8 m_pad00[0x7C];
    Entry* m_entries;  // +0x7C
    s32 m_count;       // +0x80
};
DECOMP_OFFSET_ASSERT(EntryTable, m_entries, 0x7C);
DECOMP_OFFSET_ASSERT(EntryTable, m_count, 0x80);

// Selector whose flag word lives at +0x1C.
struct Selector {
    u8 m_pad00[0x1C];
    u32 m_flags;  // +0x1C
};
DECOMP_OFFSET_ASSERT(Selector, m_flags, 0x1C);

// ---------------------------------------------------------------------------
// Functions (VAs annotated in exe_bc.cpp).
// ---------------------------------------------------------------------------

// 0x00acc8b0: dot of a row with the first component of three 16-byte vectors,
// optionally negated by a global toggle.
float __stdcall DotBasis(const Row3* row, const Vec4* vecs);

// 0x00ad2300: ordered compare of the +0x04 element of two nodes.
struct Node2 {
    u8 m_pad00[0x04];
    float m_value;  // +0x04
};
DECOMP_OFFSET_ASSERT(Node2, m_value, 0x04);
bool __cdecl Greater(const Node2* lhs, const Node2* rhs);

// 0x00ad28a0: scan a node's entry table for tag 0x72 and write a flag.
u8* __stdcall SelectFlag(u8* out, SubNode* node, Selector* sel);

// ---------------------------------------------------------------------------
// Additional standalone helpers in the range.
// ---------------------------------------------------------------------------

void __cdecl Noop_2600();  // 0x00ac2600
void __cdecl Noop_71e0();  // 0x00ad71e0

bool __stdcall AlwaysTrue_1420(int a, int b);  // 0x00ad1420

s32 __cdecl GetGlobal_c528();  // 0x00acb190
s32 __cdecl GetGlobal_c510();  // 0x00ad71f0

float __cdecl SqrtCall_590(float x);    // 0x00acc590
float __cdecl InvSqrtCall_5b0(float x);  // 0x00acc5b0
float __cdecl Sqrt_2320(float x);       // 0x00ad2320
float __cdecl Sqrt_7400(float x);       // 0x00ad7400
float __cdecl Sqrt_d520(float x);       // 0x00add520
float __cdecl InvSqrt_540(float x);     // 0x00add540
void __cdecl Destroy_76c0();            // 0x00ad76c0
s32 __cdecl FloatScale_d300(float x);   // 0x00add300

// Holder with two owned objects and a 2x2 int range at +0x0C..+0x1B.
struct Holder {
    u8 m_pad00[0x04];
    void* m_p4;   // +0x04
    void* m_p8;   // +0x08
    s32 m_c;      // +0x0C
    s32 m_10;     // +0x10
    s32 m_14;     // +0x14
    s32 m_18;     // +0x18
    void Reset();
};
DECOMP_OFFSET_ASSERT(Holder, m_p4, 0x04);
DECOMP_OFFSET_ASSERT(Holder, m_p8, 0x08);
DECOMP_OFFSET_ASSERT(Holder, m_c, 0x0C);
DECOMP_OFFSET_ASSERT(Holder, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Holder, m_14, 0x14);
DECOMP_OFFSET_ASSERT(Holder, m_18, 0x18);

// Grid with a 2D pointer array (+0x1C..+0x24) and three owned objects.
struct Grid {
    u8 m_pad00[0x1C];
    void*** m_cells;  // +0x1C
    u32 m_cols;       // +0x20
    u32 m_rows;       // +0x24
    u8 m_pad28[0x98];  // +0x28..+0xBF
    void* m_c0;       // +0xC0
    u8 m_padC4[0x04];  // +0xC4
    void* m_c8;       // +0xC8
    void* m_cc;       // +0xCC
    void Clear();
};
DECOMP_OFFSET_ASSERT(Grid, m_cells, 0x1C);
DECOMP_OFFSET_ASSERT(Grid, m_cols, 0x20);
DECOMP_OFFSET_ASSERT(Grid, m_rows, 0x24);
DECOMP_OFFSET_ASSERT(Grid, m_c0, 0xC0);
DECOMP_OFFSET_ASSERT(Grid, m_c8, 0xC8);
DECOMP_OFFSET_ASSERT(Grid, m_cc, 0xCC);

}  // namespace exe_bc
