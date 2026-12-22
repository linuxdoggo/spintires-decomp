#pragma once

#include "decomp_macros.h"

extern "C" {
// Classification table backing the CRT helper at 0x100c8950.
// Indexed by (*(u32*)(p - 4) & 0x3F); bit 0x80 marks a leading/header entry.
extern const u8 W8_Table_100f292c[64];

// Static zlib tree/code tables referenced by the /Oy- init helper 0x100c6690.
extern const u8 W8_Table_100f2c0c[];
extern const u8 W8_Table_100f2ce4[];
extern const u8 W8_Table_100f3564[];

// Local CRT IAT thunks (6-byte jmp stubs at 0x100c852c / 0x100c8526) called
// by the zlib allocator/free wrappers 0x100c6270 / 0x100c6290.
extern void* __cdecl W8_malloc_thunk(unsigned int);
extern void __cdecl W8_free_thunk(void*);

// Shared zlib deflate init helper at 0x100c66f0 (owned by havok_math_helpers
// as zlib_init_block). Declared under its __fastcall ABI for the tail call.
struct Wave8ZlibState;
extern void __fastcall W8_zlib_init_block(int, Wave8ZlibState*);
}

namespace wave8_b {

// Layout verified from 0x100c8990: reads dword at +0x18 and stores it to +0x1C.
struct Wave8State {
    u8 m_pad00[0x18];
    u32 m_field18; // +0x18
    u32 m_field1C; // +0x1C
    void commit();
};
DECOMP_OFFSET_ASSERT(Wave8State, m_field18, 0x18);
DECOMP_OFFSET_ASSERT(Wave8State, m_field1C, 0x1C);
DECOMP_SIZE_ASSERT(Wave8State, 0x20);

// Layout verified from the (LTCG custom-register) bilinear grid sampler at
// 0x100b7cf0. Documented here for the asserted offsets; the function itself is
// not declared because its parameters arrive in ecx/edx/xmm2/xmm4 and it
// returns in xmm0 with no standard pointer ABI.
struct Wave8Grid {
    u8 m_pad00[0xD8];
    const u8* m_data; // +0xD8 (null-checked byte grid)
    s32 m_stride;     // +0xDC (row stride, multiplied by row index)
};
DECOMP_OFFSET_ASSERT(Wave8Grid, m_data, 0xD8);
DECOMP_OFFSET_ASSERT(Wave8Grid, m_stride, 0xDC);
DECOMP_SIZE_ASSERT(Wave8Grid, 0xE0);

} // namespace wave8_b

// Layout verified from zlib init helper 0x100c6690 (field writes at
// +0xB18..+0xB38, +0x16B8, +0x16BC; internal tables at +0x94, +0x988, +0xA7C).
struct Wave8ZlibState {
    u8 m_pad00[0x94];
    u8 m_ltree[0x988 - 0x94]; // +0x94 (address stored at +0xB18)
    u8 m_pad988[0xA7C - 0x988];
    u8 m_bltree[0xB18 - 0xA7C]; // +0xA7C (address stored at +0xB30)
    void* m_field0B18;       // +0xB18
    u8 m_pad0B1C[0xB20 - 0xB1C];
    const void* m_field0B20; // +0xB20
    void* m_field0B24;       // +0xB24
    u8 m_pad0B28[0xB2C - 0xB28];
    const void* m_field0B2C; // +0xB2C
    void* m_field0B30;       // +0xB30
    u8 m_pad0B34[0xB38 - 0xB34];
    const void* m_field0B38; // +0xB38
    u8 m_pad0B3C[0x16B8 - 0xB3C];
    u16 m_field16B8; // +0x16B8
    u8 m_pad16BA[0x16BC - 0x16BA];
    u32 m_field16BC; // +0x16BC
};
DECOMP_OFFSET_ASSERT(Wave8ZlibState, m_ltree, 0x94);
DECOMP_OFFSET_ASSERT(Wave8ZlibState, m_bltree, 0xA7C);
DECOMP_OFFSET_ASSERT(Wave8ZlibState, m_field0B18, 0xB18);
DECOMP_OFFSET_ASSERT(Wave8ZlibState, m_field0B20, 0xB20);
DECOMP_OFFSET_ASSERT(Wave8ZlibState, m_field0B24, 0xB24);
DECOMP_OFFSET_ASSERT(Wave8ZlibState, m_field0B2C, 0xB2C);
DECOMP_OFFSET_ASSERT(Wave8ZlibState, m_field0B30, 0xB30);
DECOMP_OFFSET_ASSERT(Wave8ZlibState, m_field0B38, 0xB38);
DECOMP_OFFSET_ASSERT(Wave8ZlibState, m_field16B8, 0x16B8);
DECOMP_OFFSET_ASSERT(Wave8ZlibState, m_field16BC, 0x16BC);
DECOMP_SIZE_ASSERT(Wave8ZlibState, 0x16C0);
