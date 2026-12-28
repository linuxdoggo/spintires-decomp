#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// exe/exe_bh: SpinTires.exe reconstructed functions in VA 0x00b60000..0x00b7ffff.
//
// The exe has no PE .reloc section, so every global data reference is pinned
// with an explicit `// RELOC: <off> DIR32 <symbol>` annotation in the .cpp.
// Most of this range is large UI/gameplay methods; the small standard-ABI
// helpers reconstructed here are the ones that can be expressed faithfully in
// single-TU mode. LTCG custom-register blockers are documented in the .cpp.
// ---------------------------------------------------------------------------

namespace exe_bh {

// ---------------------------------------------------------------------------
// Objects whose owning singleton clears one field at a time
// (0x00b6ad70 clears +0x54, 0x00b796f0 clears +0x154, 0x00b7ee50 +0x158,
// 0x00b7ede0 +0x168).
// ---------------------------------------------------------------------------
struct Node54 {
    u8 m_pad00[0x54];  // +0x00..+0x53
    u32 m_field54;     // +0x54
};
DECOMP_OFFSET_ASSERT(Node54, m_field54, 0x54);
DECOMP_SIZE_ASSERT(Node54, 0x58);

struct Node154 {
    u8 m_pad000[0x04];  // +0x000..+0x003
    void* m_selected;   // +0x004: selected vehicle record (pfStack_2b0)
    u8 m_pad008[0x74];  // +0x008..+0x07b
    u32 m_tag7c;        // +0x07c: record-type tag checked at 0x00b74f8e
    u8 m_pad080[0x14];  // +0x080..+0x093
    u32 m_tag94;        // +0x094: second record-type tag at 0x00b74f88
    u8 m_pad098[0x04];  // +0x098..+0x09b
    float m_9c;         // +0x09c: compared in 0x00b760dd
    u8 m_pad0a0[0x14];  // +0x0a0..+0x0b3
    u32 m_b4;           // +0x0b4: compared in 0x00b760b8
    u8 m_pad0b8[0x9c];  // +0x0b8..+0x153
    u32 m_field154;     // +0x154
    u32 m_field158;     // +0x158
    u8 m_pad15c[0xc];   // +0x15c..+0x167
    u32 m_field168;     // +0x168
    u8 m_pad16c[0x2ec]; // +0x16c..+0x457
    u32 m_458;          // +0x458: compared against the selected vehicle
};
DECOMP_OFFSET_ASSERT(Node154, m_selected, 0x04);
DECOMP_OFFSET_ASSERT(Node154, m_tag7c, 0x7c);
DECOMP_OFFSET_ASSERT(Node154, m_tag94, 0x94);
DECOMP_OFFSET_ASSERT(Node154, m_9c, 0x9c);
DECOMP_OFFSET_ASSERT(Node154, m_b4, 0xb4);
DECOMP_OFFSET_ASSERT(Node154, m_field154, 0x154);
DECOMP_OFFSET_ASSERT(Node154, m_field158, 0x158);
DECOMP_OFFSET_ASSERT(Node154, m_field168, 0x168);
DECOMP_OFFSET_ASSERT(Node154, m_458, 0x458);
DECOMP_SIZE_ASSERT(Node154, 0x45c);

struct Block64 {
    u32 w[16];
};
DECOMP_SIZE_ASSERT(Block64, 0x40);

// ---------------------------------------------------------------------------
// 0x00b7b9f0: global singletons. `m_38` is a count compared unsigned.
// ---------------------------------------------------------------------------
struct State {
    u8 m_pad00[0x28];  // +0x00..+0x27
    u32 m_28;          // +0x28: pointer read by 0x00b74e00 for FUN_00432b90
    u8 m_pad2c[0x0c];  // +0x2c..+0x37
    u32 m_38;          // +0x38: count compared unsigned
    u8 m_pad3c[0x4e];  // +0x3c..+0x89
    u8 m_8a;           // +0x8a: map-list active flag
};
DECOMP_OFFSET_ASSERT(State, m_28, 0x28);
DECOMP_OFFSET_ASSERT(State, m_38, 0x38);
DECOMP_OFFSET_ASSERT(State, m_8a, 0x8a);

struct Obj16 {
    void Update(int v);
};

// ---------------------------------------------------------------------------
// 0x00b7ece0: scales the four floats at +0x48 of the object reached through
// the first argument and hands them to 0x0040be70, which takes its object in
// ECX and the vector pointer in EDX (real fastcall-shaped two-register ABI).
// ---------------------------------------------------------------------------
struct BHVec4 {
    float x;  // +0x0
    float y;  // +0x4
    float z;  // +0x8
    float w;  // +0xc
};
DECOMP_SIZE_ASSERT(BHVec4, 0x10);

struct BHV {
    u8 m_pad00[0x48];  // +0x00..+0x47
    BHVec4 m_vec;      // +0x48
};
DECOMP_OFFSET_ASSERT(BHV, m_vec, 0x48);
DECOMP_SIZE_ASSERT(BHV, 0x58);

// ---------------------------------------------------------------------------
// 0x00b65af0: STG level loader.
//
// `StgPoolString` is the 0x18-byte local constructed by FUN_0043cc90
// (0x0043ccb4..0x0043ccc8: allocates a 4-byte header storing `this`, zeroes
// +0x0c/+0x10/+0x14) and destroyed by FUN_0043f180 (0x0043f186..0x0043f1c8:
// walks 0xa0-byte blocks from +0x0c to +0x10, frees the block chain with
// FUN_00449d00, then operator_delete's +0x0c and clears +0x0c/+0x10/+0x14).
// ---------------------------------------------------------------------------
struct StgPoolString {
    void* m_pHeader;   // +0x00: 4-byte header holding `this`
    u8 m_pad04[8];     // +0x04..+0x0b
    u8* m_pBlocks;     // +0x0c: start of 0xa0-byte block chain
    u8* m_pEnd;        // +0x10: end of block chain
    u32 m_flags;       // +0x14
};
DECOMP_OFFSET_ASSERT(StgPoolString, m_pHeader, 0x00);
DECOMP_OFFSET_ASSERT(StgPoolString, m_pBlocks, 0x0c);
DECOMP_OFFSET_ASSERT(StgPoolString, m_pEnd, 0x10);
DECOMP_OFFSET_ASSERT(StgPoolString, m_flags, 0x14);
DECOMP_SIZE_ASSERT(StgPoolString, 0x18);

// MSVC 9.0 std::basic_string<wchar_t> (0x18 bytes, SSO).
struct WString {
    u16* m_pData;      // +0x00
    u8 m_pad04[8];     // +0x04..+0x0b
    u32 m_size;        // +0x0c
    u32 m_capacity;    // +0x10
    u8 m_sso[4];       // +0x14..+0x17
};
DECOMP_OFFSET_ASSERT(WString, m_size, 0x0c);
DECOMP_OFFSET_ASSERT(WString, m_capacity, 0x10);
DECOMP_SIZE_ASSERT(WString, 0x18);

// Global at 0x00ccc4ac, accessed at 0x00b65b68..0x00b65bab.
struct LoaderGlobal {
    u8 m_pad00[0x08];  // +0x00..+0x07
    u32 m_state;       // +0x08: compared to 4 and 2
    u8 m_pad0c[0x34];  // +0x0c..+0x3f
    u8 m_b40;          // +0x40: set to 1
    u8 m_pad41[0x07];  // +0x41..+0x47
    u32 m_48;          // +0x48: copied to +0x60
    u32 m_4c;          // +0x4c: copied to +0x64
    u8 m_pad50[0x10];  // +0x50..+0x5f
    u32 m_60;          // +0x60
    u32 m_64;          // +0x64
    u8 m_pad68[0x08];  // +0x68..+0x6f
    WString m_70;      // +0x70: passed to FUN_00462080 (this in EAX)
    u8 m_88[0x1c];     // +0x88: MSVCP90 basic_string<wchar_t>::clear
};
DECOMP_OFFSET_ASSERT(LoaderGlobal, m_state, 0x08);
DECOMP_OFFSET_ASSERT(LoaderGlobal, m_b40, 0x40);
DECOMP_OFFSET_ASSERT(LoaderGlobal, m_48, 0x48);
DECOMP_OFFSET_ASSERT(LoaderGlobal, m_4c, 0x4c);
DECOMP_OFFSET_ASSERT(LoaderGlobal, m_60, 0x60);
DECOMP_OFFSET_ASSERT(LoaderGlobal, m_64, 0x64);
DECOMP_OFFSET_ASSERT(LoaderGlobal, m_70, 0x70);
DECOMP_OFFSET_ASSERT(LoaderGlobal, m_88, 0x88);
DECOMP_SIZE_ASSERT(LoaderGlobal, 0xa4);

// First argument of 0x00b65af0 (and 0x00b64f70 / 0x00b65830).
struct LoaderState {
    u8 m_pad00[0x0c];  // +0x00..+0x0b
    u32 m_level;       // +0x0c: copied to local_2c4
    char* m_path;      // +0x10: passed to FUN_00bc0610
    u32 m_14;          // +0x14: set from g_BH_C2CA54
};
DECOMP_OFFSET_ASSERT(LoaderState, m_level, 0x0c);
DECOMP_OFFSET_ASSERT(LoaderState, m_path, 0x10);
DECOMP_OFFSET_ASSERT(LoaderState, m_14, 0x14);

// ---------------------------------------------------------------------------
// 0x00b74e00: map-screen vehicle records / list / tooltips / click-to-switch.
//
// MapRecord is the variable-length record in the global vector at
// MapRecordSet::m_begin..m_end; its first dword is a type tag (4 = icon box,
// 0 = projected 6-point box, 3 = FUN_0040bb50 marker, 5 = "level_proving").
// ---------------------------------------------------------------------------
struct ScreenPoint {
    int x;  // +0x00
    int y;  // +0x04
};
DECOMP_OFFSET_ASSERT(ScreenPoint, y, 0x04);
DECOMP_SIZE_ASSERT(ScreenPoint, 0x08);

struct MapRecord {
    int m_tag;        // +0x00: 0 / 3 / 4 / 5
    float m_data[1];  // +0x04: tag-dependent float payload
};
DECOMP_OFFSET_ASSERT(MapRecord, m_tag, 0x00);
DECOMP_OFFSET_ASSERT(MapRecord, m_data, 0x04);

struct MapRecordSet {
    u8 m_pad00[0x1c];      // +0x00..+0x1b
    float m_scale;         // +0x1c: reciprocal used by 1.0f / m_scale
    u8 m_pad20[0xf0];      // +0x20..+0x10f
    MapRecord** m_begin;   // +0x110
    MapRecord** m_end;     // +0x114
};
DECOMP_OFFSET_ASSERT(MapRecordSet, m_scale, 0x1c);
DECOMP_OFFSET_ASSERT(MapRecordSet, m_begin, 0x110);
DECOMP_OFFSET_ASSERT(MapRecordSet, m_end, 0x114);
DECOMP_SIZE_ASSERT(MapRecordSet, 0x118);

struct GameRoot {
    u8 m_pad00[0x0c];      // +0x00..+0x0b
    MapRecordSet* m_map;   // +0x0c: pointer stored in local_2b4
};
DECOMP_OFFSET_ASSERT(GameRoot, m_map, 0x0c);
DECOMP_SIZE_ASSERT(GameRoot, 0x10);

struct Vec3 {
    float x;  // +0x00
    float y;  // +0x04
    float z;  // +0x08
};
DECOMP_SIZE_ASSERT(Vec3, 0x0c);

struct ScreenBox {
    int left;    // +0x00
    int top;     // +0x04
    int right;   // +0x08
    int bottom;  // +0x0c
};
DECOMP_SIZE_ASSERT(ScreenBox, 0x10);

} // namespace exe_bh
