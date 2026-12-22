#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00b80000..0x00b9ffff helpers (unit exe/exe_bi).
//
// This slice of .text is dominated by whole-program-optimized (/GL + /LTCG)
// library code that takes arguments in custom registers (esi/edi/eax/ebx read
// before write). Only functions with a standard ABI are annotated here.
// ---------------------------------------------------------------------------

namespace exe_bi {

// ---------------------------------------------------------------------------
// Minimal views of the Lua 5.1 runtime objects touched by the interpreter
// helpers in this unit. Only the fields the annotated code reads are modelled;
// everything else is padding with an asserted offset.
// ---------------------------------------------------------------------------

// A stack slot: { value, type tag } in 16 bytes (Lua 5.1 TValue on 32-bit).
union TValueValue {
    void* m_ptr;        // +0x00
    double m_num;       // +0x00
};

struct TValue {
    TValueValue m_value;  // +0x00 (8 bytes)
    s32 m_tt;             // +0x08
    u32 m_pad0c;          // +0x0C
};
DECOMP_OFFSET_ASSERT(TValue, m_value, 0x00);
DECOMP_OFFSET_ASSERT(TValue, m_tt, 0x08);
DECOMP_SIZE_ASSERT(TValue, 0x10);

// global_State GC counters.
struct GState {
    u8 m_pad00[0x40];   // +0x00..+0x3F
    u32 m_totalBytes;   // +0x40
    u32 m_gcThreshold;  // +0x44
};
DECOMP_OFFSET_ASSERT(GState, m_totalBytes, 0x40);
DECOMP_OFFSET_ASSERT(GState, m_gcThreshold, 0x44);

// lua_State: stack top at +0x08, global_State at +0x10.
struct LState {
    u8 m_pad00[0x08];   // +0x00..+0x07
    TValue* m_top;      // +0x08
    u8 m_pad0c[0x04];    // +0x0C..+0x0F
    GState* m_g;        // +0x10
};
DECOMP_OFFSET_ASSERT(LState, m_top, 0x08);
DECOMP_OFFSET_ASSERT(LState, m_g, 0x10);

}  // namespace exe_bi
