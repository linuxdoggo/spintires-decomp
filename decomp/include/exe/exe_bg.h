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
struct KeyId {
    u32 m_id;           // +0x00
};
DECOMP_OFFSET_ASSERT(KeyId, m_id, 0x00);
DECOMP_SIZE_ASSERT(KeyId, 4);

struct KeySource {
    u32 m_keyA;         // +0x00
    u32 m_keyB;         // +0x04
    u32 m_x;            // +0x08
};
DECOMP_OFFSET_ASSERT(KeySource, m_keyA, 0x00);
DECOMP_OFFSET_ASSERT(KeySource, m_keyB, 0x04);
DECOMP_OFFSET_ASSERT(KeySource, m_x, 0x08);

struct Record {
    KeyId m_keyA;       // +0x00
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

// 0x00b414b0: Steam networking interface plus its 4th vtable slot, which takes
// a 64-bit payload by value.
struct SteamNetVt {
    void* m_pad00[3];                             // +0x00..+0x0b
    void(__thiscall* m_method)(void*, __int64);    // +0x0c
};
DECOMP_OFFSET_ASSERT(SteamNetVt, m_method, 0x0c);

struct SteamNet {
    SteamNetVt* m_vt;   // +0x00
};
DECOMP_OFFSET_ASSERT(SteamNet, m_vt, 0x00);

struct Int64Holder {
    __int64 m_value;    // +0x00
};
DECOMP_OFFSET_ASSERT(Int64Holder, m_value, 0x00);

// 0x00b41ec0: Steam game-server interface. Slot +0x24 reports a bool state,
// slot +0x28 fills and returns a two-word id.
struct SteamID {
    __int64 m_value;   // +0x00
};
DECOMP_OFFSET_ASSERT(SteamID, m_value, 0x00);
DECOMP_SIZE_ASSERT(SteamID, 8);

struct SteamGameServerVt {
    void* m_pad00[9];                                // +0x00..+0x23
    bool(__thiscall* m_isSecure)(void*);              // +0x24
    SteamID* (__thiscall* m_getId)(void*, SteamID*);  // +0x28
};
DECOMP_OFFSET_ASSERT(SteamGameServerVt, m_isSecure, 0x24);
DECOMP_OFFSET_ASSERT(SteamGameServerVt, m_getId, 0x28);

struct SteamGameServerObj {
    SteamGameServerVt* m_vt;   // +0x00
};
DECOMP_OFFSET_ASSERT(SteamGameServerObj, m_vt, 0x00);

// 0x00b52c20: grid walker over a container reached through an object at +0x0C.
struct Rect4 {
    int m_minX;        // +0x00
    int m_maxX;        // +0x04
    int m_minY;        // +0x08
    int m_maxY;        // +0x0C
};
DECOMP_OFFSET_ASSERT(Rect4, m_minX, 0x00);
DECOMP_OFFSET_ASSERT(Rect4, m_maxX, 0x04);
DECOMP_OFFSET_ASSERT(Rect4, m_minY, 0x08);
DECOMP_OFFSET_ASSERT(Rect4, m_maxY, 0x0C);

struct GridContainer {
    u8 m_pad00[0x04];   // +0x00..+0x03
    u32 m_countX;      // +0x04
    u32 m_countY;      // +0x08
    u8 m_pad0C[0x1A0];   // +0x0C..+0x1AB
    Rect4 m_rect;      // +0x1AC
};
DECOMP_OFFSET_ASSERT(GridContainer, m_countX, 0x04);
DECOMP_OFFSET_ASSERT(GridContainer, m_countY, 0x08);
DECOMP_OFFSET_ASSERT(GridContainer, m_rect, 0x1AC);

struct GridOwner {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    GridContainer* m_container;  // +0x0C
};
DECOMP_OFFSET_ASSERT(GridOwner, m_container, 0x0C);

} // namespace exe_bg
