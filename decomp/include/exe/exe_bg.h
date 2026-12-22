#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe VA 0x00b40000..0x00b5ffff (RVA 0x740000..) helper block
// (unit exe/exe_bg). Standard-ABI functions only: __cdecl free helpers and
// __thiscall members whose `this` arrives in ecx.
// ---------------------------------------------------------------------------

namespace exe_bg {

// 0x00b41e80 / 0x00b41ea0 / 0x00b41f20: small config-object methods. The
// state byte lives at +0x1D0; each method logs a fixed format string.
struct Config {
    u8 m_pad00[0x1D0];   // +0x00..+0x1CF
    u8 m_state;         // +0x1D0
    void ResetA(int unused);
    void ResetB(int unused);
    void Enable(int unused);
};
DECOMP_OFFSET_ASSERT(Config, m_state, 0x1D0);

// 0x00b423a0: two-key record merge. Compares the (a, b) key pair, and on a
// hit logs the key, sets the dirty byte at +0x0A and copies the value at
// +0x830 from the other record.
struct KeySource {
    u32 m_keyA;         // +0x00
    u32 m_keyB;         // +0x04
    u32 m_x;            // +0x08
};
DECOMP_OFFSET_ASSERT(KeySource, m_keyA, 0x00);
DECOMP_OFFSET_ASSERT(KeySource, m_keyB, 0x04);
DECOMP_OFFSET_ASSERT(KeySource, m_x, 0x08);

struct Record {
    u32 m_keyA;         // +0x00
    u32 m_keyB;         // +0x04
    u8 m_pad08[0x02];    // +0x08..+0x09
    u8 m_dirty;         // +0x0A
    u8 m_pad0B[0x825];   // +0x0B..+0x82F
    u32 m_value;        // +0x830
    void Merge(KeySource* other);
};
DECOMP_OFFSET_ASSERT(Record, m_keyA, 0x00);
DECOMP_OFFSET_ASSERT(Record, m_keyB, 0x04);
DECOMP_OFFSET_ASSERT(Record, m_dirty, 0x0A);
DECOMP_OFFSET_ASSERT(Record, m_value, 0x830);

// 0x00b529a0: record with an embedded char name at +0x08.
struct Named {
    u8 m_pad00[0x08];   // +0x00..+0x07
    char m_name[1];     // +0x08
};
DECOMP_OFFSET_ASSERT(Named, m_name, 0x08);

} // namespace exe_bg
