#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// exe/exe_ay: SpinTires.exe clean standard-ABI leaves in VA 0x00a40000..0x00a5ffff.
//
// The exe has no PE .reloc section, so every global data reference is pinned
// with an explicit `// RELOC: <off> DIR32 <symbol>` annotation in the .cpp.
//
// Part of this range is /GL+/LTCG code that takes arguments in custom
// registers (EAX as a live-in index or as the sret/output pointer); those are
// not expressible with a standard C++ ABI and are documented as blocked in
// the .cpp. Everything declared here uses a verified real ABI.
// ---------------------------------------------------------------------------

namespace exe_ay {

// ---------------------------------------------------------------------------
// 0x00a4bd60: one global flag plus a member at +0x20, both zeroed.
// ---------------------------------------------------------------------------
struct ClassA {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    s32 m_field20;    // +0x20
    void Reset(int a, int b);
};
DECOMP_OFFSET_ASSERT(ClassA, m_field20, 0x20);

// ---------------------------------------------------------------------------
// 0x00a4bae0 / 0x00a4bb00: indexed lookup with a negative-count guard.
// m_count at +0x64, the element-pointer array at +0x170.
// ---------------------------------------------------------------------------
struct Entry {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_value;      // +0x08
};
DECOMP_OFFSET_ASSERT(Entry, m_value, 0x08);

struct ClassB {
    u8 m_pad00[0x64];          // +0x00..+0x63
    s32 m_count;              // +0x64
    u8 m_pad68[0x170 - 0x68];  // +0x68..+0x16F
    Entry** m_array;          // +0x170
    Entry* GetEntry() const;
    int GetField() const;
};
DECOMP_OFFSET_ASSERT(ClassB, m_count, 0x64);
DECOMP_OFFSET_ASSERT(ClassB, m_array, 0x170);

// ---------------------------------------------------------------------------
// 0x00a4d020: array/count pair at +0x20/+0x24; set a field on every element.
// ---------------------------------------------------------------------------
struct Node4 {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_field4;     // +0x04
};
DECOMP_OFFSET_ASSERT(Node4, m_field4, 0x04);

struct ListHolder {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    Node4** m_items;  // +0x20
    s32 m_count;      // +0x24
};
DECOMP_OFFSET_ASSERT(ListHolder, m_items, 0x20);
DECOMP_OFFSET_ASSERT(ListHolder, m_count, 0x24);

// ---------------------------------------------------------------------------
// 0x00a4ee50: array/count pair at +0x08/+0x0C; set a byte flag on every
// element.
// ---------------------------------------------------------------------------
struct Node5 {
    u8 m_pad00[0x01];  // +0x00
    u8 m_flag1;       // +0x01
};
DECOMP_OFFSET_ASSERT(Node5, m_flag1, 0x01);

struct ListHolder2 {
    u8 m_pad00[0x08];  // +0x00..+0x07
    Node5** m_items;  // +0x08
    s32 m_count;      // +0x0C
};
DECOMP_OFFSET_ASSERT(ListHolder2, m_items, 0x08);
DECOMP_OFFSET_ASSERT(ListHolder2, m_count, 0x0C);

// ---------------------------------------------------------------------------
// 0x00a5a130: detach a node from a slot, accounting its value into a
// per-owner counter and flagging it.
// ---------------------------------------------------------------------------
struct Counter {
    u8 m_pad00[0x74];  // +0x00..+0x73
    s32 m_total;      // +0x74
};
DECOMP_OFFSET_ASSERT(Counter, m_total, 0x74);

struct Owner {
    u8 m_pad00[0x04];   // +0x00..+0x03
    Counter* m_counter;  // +0x04
};
DECOMP_OFFSET_ASSERT(Owner, m_counter, 0x04);

struct Node6 {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_value;      // +0x04
    u8 m_flag8;       // +0x08
};
DECOMP_OFFSET_ASSERT(Node6, m_value, 0x04);
DECOMP_OFFSET_ASSERT(Node6, m_flag8, 0x08);

// ---------------------------------------------------------------------------
// 0x00a5c8f0: state probe over a global singleton.
// ---------------------------------------------------------------------------
struct Sub18 {
    u8 m_pad00[0x30];  // +0x00..+0x2F
    u8 m_flag30;      // +0x30
};
DECOMP_OFFSET_ASSERT(Sub18, m_flag30, 0x30);

struct State {
    u8 m_pad00[0x18];          // +0x00..+0x17
    Sub18* m_p18;             // +0x18
    u8 m_pad1c[0x38 - 0x1C];   // +0x1C..+0x37
    u8 m_flag38;              // +0x38
    u8 m_flag39;              // +0x39
};
DECOMP_OFFSET_ASSERT(State, m_p18, 0x18);
DECOMP_OFFSET_ASSERT(State, m_flag38, 0x38);
DECOMP_OFFSET_ASSERT(State, m_flag39, 0x39);

// ---------------------------------------------------------------------------
// 0x00a5d140: ordering predicate on a key byte at +0x129.
// ---------------------------------------------------------------------------
struct Keyed {
    u8 m_pad00[0x129];  // +0x00..+0x128
    s8 m_key129;       // +0x129
};
DECOMP_OFFSET_ASSERT(Keyed, m_key129, 0x129);

// ---------------------------------------------------------------------------
// 0x00a4c3b0: colour unpacking into a 0x28-byte record.
// ---------------------------------------------------------------------------
struct Vec4 {
    float x;  // +0x0
    float y;  // +0x4
    float z;  // +0x8
    float w;  // +0xC
};
DECOMP_SIZE_ASSERT(Vec4, 0x10);

struct ColorOut {
    s32 m00;      // +0x00
    s32 m04;      // +0x04
    s32 m08;      // +0x08
    s32 m0c;      // +0x0C
    s32 m10;      // +0x10
    s32 m14;      // +0x14
    Vec4 m_color;  // +0x18
};
DECOMP_OFFSET_ASSERT(ColorOut, m08, 0x08);
DECOMP_OFFSET_ASSERT(ColorOut, m_color, 0x18);
DECOMP_SIZE_ASSERT(ColorOut, 0x28);

// ---------------------------------------------------------------------------
// Free helpers (real ABI: __fastcall / __cdecl).
// ---------------------------------------------------------------------------
s32 __fastcall CheckSize(unsigned int size);
s32 __fastcall ValidateWString(const wchar_t* str, unsigned int count);
void __fastcall SetAllNodes(ListHolder* list, s32 value);
void __fastcall ClearNodeFlags(ListHolder2* list);
void __fastcall ReleaseNode(Owner* owner, Node6** node);
bool __cdecl IsReady();
bool __cdecl KeyLess(Keyed** a, Keyed** b);
void __fastcall InitColorOut(u32 color, s32 a2, ColorOut* out, s32 a4);

} // namespace exe_ay
