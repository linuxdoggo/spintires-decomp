#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x006c0000..0x006dffff clean ABI leaves (unit exe/exe_w).
//
// Nearly every function in this range is a tiny accessor / setter / vtable
// installer. Where a function takes its object pointer in ecx (__thiscall)
// the unit models it as an extern "C" __fastcall free function whose first
// argument is the object pointer; a dummy second argument reserves edx when
// the real function's remaining arguments are stack-passed (preserving the
// target's `ret <n>` callee-clean shape).
// ---------------------------------------------------------------------------

// A three-word object: two integers followed by a flags/status word whose
// "empty" sentinel is 0x80000000 (low 30 bits are the payload).
struct WTriple {
    int m_a;      // +0x00
    int m_b;      // +0x04
    int m_c;      // +0x08
};
DECOMP_OFFSET_ASSERT(WTriple, m_a, 0x00);
DECOMP_OFFSET_ASSERT(WTriple, m_b, 0x04);
DECOMP_OFFSET_ASSERT(WTriple, m_c, 0x08);
DECOMP_SIZE_ASSERT(WTriple, 12);

// Pointer + element count (std::vector-style begin/size pair, 4-byte elements).
struct WVec {
    void* m_data;   // +0x00
    int m_count;    // +0x04
};
DECOMP_OFFSET_ASSERT(WVec, m_data, 0x00);
DECOMP_OFFSET_ASSERT(WVec, m_count, 0x04);
DECOMP_SIZE_ASSERT(WVec, 8);

// Object with a reference/flag word at +0x08 (low 30 bits are a count, the
// top two bits are tag bits).
struct WRefObj {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u32 m_refs;        // +0x08
};
DECOMP_OFFSET_ASSERT(WRefObj, m_refs, 0x08);

// Four consecutive 32-bit words (copied as a block by several ctors).
struct WV4 {
    int m_x;   // +0x00
    int m_y;   // +0x04
    int m_z;   // +0x08
    int m_w;   // +0x0C
};
DECOMP_OFFSET_ASSERT(WV4, m_x, 0x00);
DECOMP_OFFSET_ASSERT(WV4, m_w, 0x0C);
DECOMP_SIZE_ASSERT(WV4, 16);

// Object with a tagged pointer at +0x0C (bit 0 is a tag).
struct WTaggedPtr {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    u32 m_ptr;         // +0x0C
};
DECOMP_OFFSET_ASSERT(WTaggedPtr, m_ptr, 0x0C);
