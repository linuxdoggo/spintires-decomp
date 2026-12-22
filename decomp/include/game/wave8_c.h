#pragma once

#include "game/dxut_helpers.h"

// ---------------------------------------------------------------------------
// Wave 8 range 0x100d0000..0x100effff (no_sse2, /Oy- /GS-).
//
// Layout-compatible Lua TValue slice for the out-of-line iscleared helper at
// Game.dll 0x100d4770 (fields verified from 0x100d4770 and dxut_helpers.h's
// LuaTValue layout).
// ---------------------------------------------------------------------------
struct Wave8CLuaValue {
    union {
        LuaGCObjectHeader* gc;
        void* p;
        double n;
    } value; // +0x00..+0x07
    int tt;  // +0x08
    u32 pad; // +0x0C
    int iscleared(int iskey) const;
};
DECOMP_OFFSET_ASSERT(Wave8CLuaValue, tt, 0x08);
DECOMP_SIZE_ASSERT(Wave8CLuaValue, 0x10);

// ---------------------------------------------------------------------------
// Unwind@ bit-clear guards at end of .data (verified per-stub relocations):
//   0x100eb3e5, 0x100eec0e-style stubs each clear bit 0 of one guard dword.
// ---------------------------------------------------------------------------
extern "C" {
extern u32 g_wave8_c_10117a70; // 0x10117a70 (0x100d6910)
extern u32 g_wave8_c_10143ad4; // 0x10143ad4 (0x100eb3e5)
extern u32 g_wave8_c_10143748; // 0x10143748 (0x100eb570)
extern u32 g_wave8_c_101438f8; // 0x101438f8 (0x100ecbf0, 0x100eda7a, 0x100eec0e)
extern u32 g_wave8_c_101438fc; // 0x101438fc (0x100ed010, 0x100ef910, 0x100ef9b9)
extern u32 g_wave8_c_10143900; // 0x10143900 (0x100ed070, 0x100efa69)
extern u32 g_wave8_c_10143acc; // 0x10143acc (0x100ee6a0)
extern u32 g_wave8_c_10143ad0; // 0x10143ad0 (0x100eea50)
extern u32 g_wave8_c_10143ac8; // 0x10143ac8 (0x100eea90)
}
