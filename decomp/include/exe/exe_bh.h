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
    u8 m_pad000[0x154];  // +0x000..+0x153
    u32 m_field154;     // +0x154
    u32 m_field158;     // +0x158
    u8 m_pad15c[0xc];    // +0x15c..+0x167
    u32 m_field168;     // +0x168
};
DECOMP_OFFSET_ASSERT(Node154, m_field154, 0x154);
DECOMP_OFFSET_ASSERT(Node154, m_field158, 0x158);
DECOMP_OFFSET_ASSERT(Node154, m_field168, 0x168);
DECOMP_SIZE_ASSERT(Node154, 0x16c);

struct Block64 {
    u32 w[16];
};
DECOMP_SIZE_ASSERT(Block64, 0x40);

// ---------------------------------------------------------------------------
// 0x00b7b9f0: global singletons. `m_38` is a count compared unsigned.
// ---------------------------------------------------------------------------
struct State {
    u8 m_pad00[0x38];  // +0x00..+0x37
    u32 m_38;          // +0x38
};
DECOMP_OFFSET_ASSERT(State, m_38, 0x38);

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

} // namespace exe_bh
