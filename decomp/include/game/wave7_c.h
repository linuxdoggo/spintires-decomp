#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// Wave 7 /Oy range (0x10060000): std::_Tree-style node/tree/iterator helpers
// Verified from Game.dll 0x10061670, 0x100622c0, 0x10062310, 0x100624d0.
// ---------------------------------------------------------------------------
struct W7Node45 {
    W7Node45* m_left;   // +0x00
    W7Node45* m_parent; // +0x04
    W7Node45* m_right;  // +0x08
    u8 m_pad0C[0x39];   // +0x0C..+0x44
    u8 m_isNil;         // +0x45
    u8 m_pad46[0x02];   // +0x46..+0x47
    void lrotate(struct W7Tree45* tree);
    void rrotate(struct W7Tree45* tree);
};
DECOMP_OFFSET_ASSERT(W7Node45, m_left, 0x00);
DECOMP_OFFSET_ASSERT(W7Node45, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(W7Node45, m_right, 0x08);
DECOMP_OFFSET_ASSERT(W7Node45, m_isNil, 0x45);
DECOMP_SIZE_ASSERT(W7Node45, 0x48);

struct W7Tree45 {
    u8 m_pad00[0x18];   // +0x00..+0x17
    W7Node45* m_myhead; // +0x18
};
DECOMP_OFFSET_ASSERT(W7Tree45, m_myhead, 0x18);
DECOMP_SIZE_ASSERT(W7Tree45, 0x1C);

struct W7Iter45 {
    void* m_cont;     // +0x00
    W7Node45* m_ptr;  // +0x04
    void dec();
};
DECOMP_OFFSET_ASSERT(W7Iter45, m_cont, 0x00);
DECOMP_OFFSET_ASSERT(W7Iter45, m_ptr, 0x04);
DECOMP_SIZE_ASSERT(W7Iter45, 0x08);

// Same iterator/tree layout with m_isNil at +0x15 (0x100650d0).
struct W7Node15 {
    W7Node15* m_left;   // +0x00
    W7Node15* m_parent; // +0x04
    W7Node15* m_right;  // +0x08
    u8 m_pad0C[0x09];   // +0x0C..+0x14
    u8 m_isNil;         // +0x15
    u8 m_pad16[0x02];   // +0x16..+0x17
};
DECOMP_OFFSET_ASSERT(W7Node15, m_left, 0x00);
DECOMP_OFFSET_ASSERT(W7Node15, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(W7Node15, m_right, 0x08);
DECOMP_OFFSET_ASSERT(W7Node15, m_isNil, 0x15);
DECOMP_SIZE_ASSERT(W7Node15, 0x18);

struct W7Tree15 {
    u8 m_pad00[0x18];   // +0x00..+0x17
    W7Node15* m_myhead; // +0x18
};
DECOMP_OFFSET_ASSERT(W7Tree15, m_myhead, 0x18);
DECOMP_SIZE_ASSERT(W7Tree15, 0x1C);

struct W7Iter15 {
    void* m_cont;     // +0x00
    W7Node15* m_ptr;  // +0x04
};
DECOMP_OFFSET_ASSERT(W7Iter15, m_cont, 0x00);
DECOMP_OFFSET_ASSERT(W7Iter15, m_ptr, 0x04);
DECOMP_SIZE_ASSERT(W7Iter15, 0x08);

// ---------------------------------------------------------------------------
// 0x10069ab0: flag-controlled float state timer update.
// ---------------------------------------------------------------------------
struct W7FlagState {
    u8 m_pad00[0x3DC]; // +0x000..+0x3DB
    float m_3DC;       // +0x3DC
    float m_3E0;       // +0x3E0
    u8 m_pad3E4[0x18]; // +0x3E4..+0x3FB
    u32 m_flags;       // +0x3FC
};
DECOMP_OFFSET_ASSERT(W7FlagState, m_3DC, 0x3DC);
DECOMP_OFFSET_ASSERT(W7FlagState, m_3E0, 0x3E0);
DECOMP_OFFSET_ASSERT(W7FlagState, m_flags, 0x3FC);
DECOMP_SIZE_ASSERT(W7FlagState, 0x400);

struct W7StateLink {
    u32 m_pad00;              // +0x00
    W7FlagState* m_state;     // +0x04
};
DECOMP_OFFSET_ASSERT(W7StateLink, m_state, 0x04);
DECOMP_SIZE_ASSERT(W7StateLink, 0x08);

struct W7TimerOwner {
    u8 m_pad00[0x120];       // +0x000..+0x11F
    W7StateLink* m_link;     // +0x120
    u8 m_pad124[0x19C];      // +0x124..+0x2BF
    float m_timer;           // +0x2C0
};
DECOMP_OFFSET_ASSERT(W7TimerOwner, m_link, 0x120);
DECOMP_OFFSET_ASSERT(W7TimerOwner, m_timer, 0x2C0);
DECOMP_SIZE_ASSERT(W7TimerOwner, 0x2C4);

// ---------------------------------------------------------------------------
// 0x1006b740: indexed container lookup.
// ---------------------------------------------------------------------------
struct W7IntArray {
    u8 m_pad00[0x24C]; // +0x000..+0x24B
    u32 m_pos;         // +0x24C
    u8 m_pad250[0x58]; // +0x250..+0x2A7
    int* m_begin;      // +0x2A8
    int* m_end;        // +0x2AC
};
DECOMP_OFFSET_ASSERT(W7IntArray, m_pos, 0x24C);
DECOMP_OFFSET_ASSERT(W7IntArray, m_begin, 0x2A8);
DECOMP_OFFSET_ASSERT(W7IntArray, m_end, 0x2AC);
DECOMP_SIZE_ASSERT(W7IntArray, 0x2B0);

// ---------------------------------------------------------------------------
// 0x1006dea0: zero 3 dwords and return pointer.
// ---------------------------------------------------------------------------
struct W7Zero3 {
    int m_a; // +0x00
    int m_b; // +0x04
    int m_c; // +0x08
};
DECOMP_OFFSET_ASSERT(W7Zero3, m_a, 0x00);
DECOMP_OFFSET_ASSERT(W7Zero3, m_b, 0x04);
DECOMP_OFFSET_ASSERT(W7Zero3, m_c, 0x08);
DECOMP_SIZE_ASSERT(W7Zero3, 0x0C);

// ---------------------------------------------------------------------------
// 0x1006e540: paired-key equality helper.
// ---------------------------------------------------------------------------
struct W7KeyPair {
    u32 m_id;  // +0x00
    u32 m_val; // +0x04
};
DECOMP_OFFSET_ASSERT(W7KeyPair, m_id, 0x00);
DECOMP_OFFSET_ASSERT(W7KeyPair, m_val, 0x04);
DECOMP_SIZE_ASSERT(W7KeyPair, 0x08);

// ---------------------------------------------------------------------------
// /Oy- region (0x100a0000): range/capsule helpers.
// ---------------------------------------------------------------------------
struct W7RangeA {
    int m_begin; // +0x00
    int m_end;   // +0x04
};
DECOMP_OFFSET_ASSERT(W7RangeA, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(W7RangeA, m_end, 0x04);
DECOMP_SIZE_ASSERT(W7RangeA, 0x08);

struct W7RangeB {
    u8 m_pad00[0x08]; // +0x00..+0x07
    int m_begin;      // +0x08
    int m_end;        // +0x0C
};
DECOMP_OFFSET_ASSERT(W7RangeB, m_begin, 0x08);
DECOMP_OFFSET_ASSERT(W7RangeB, m_end, 0x0C);
DECOMP_SIZE_ASSERT(W7RangeB, 0x10);

struct W7Vec3f {
    float x; // +0x00
    float y; // +0x04
    float z; // +0x08
};
DECOMP_OFFSET_ASSERT(W7Vec3f, x, 0x00);
DECOMP_OFFSET_ASSERT(W7Vec3f, y, 0x04);
DECOMP_OFFSET_ASSERT(W7Vec3f, z, 0x08);
DECOMP_SIZE_ASSERT(W7Vec3f, 0x0C);

// 0x100a9c90: tracked body move/update with direction bias.
struct W7QData {
    u8 m_pad00[0xD4]; // +0x000..+0x0D3
    float m_D4;       // +0x0D4
    float m_D8;       // +0x0D8
    float m_DC;       // +0x0DC
};
DECOMP_OFFSET_ASSERT(W7QData, m_D4, 0xD4);
DECOMP_OFFSET_ASSERT(W7QData, m_D8, 0xD8);
DECOMP_OFFSET_ASSERT(W7QData, m_DC, 0xDC);
DECOMP_SIZE_ASSERT(W7QData, 0xE0);

struct W7TrackBody {
    u8 m_pad00[0x38];  // +0x00..+0x37
    W7Vec3f m_38;      // +0x38..+0x43
    W7Vec3f m_44;      // +0x44..+0x4F
    u8 m_pad50[0x04];  // +0x50..+0x53
    int m_54;          // +0x54
    W7QData* m_58;     // +0x58
};
DECOMP_OFFSET_ASSERT(W7TrackBody, m_38, 0x38);
DECOMP_OFFSET_ASSERT(W7TrackBody, m_44, 0x44);
DECOMP_OFFSET_ASSERT(W7TrackBody, m_54, 0x54);
DECOMP_OFFSET_ASSERT(W7TrackBody, m_58, 0x58);
DECOMP_SIZE_ASSERT(W7TrackBody, 0x5C);

struct W7MoveObj {
    u8 m_pad00[0x98];  // +0x00..+0x97
    W7TrackBody* m_body; // +0x98
    float m_9C;        // +0x9C
};
DECOMP_OFFSET_ASSERT(W7MoveObj, m_body, 0x98);
DECOMP_OFFSET_ASSERT(W7MoveObj, m_9C, 0x9C);
DECOMP_SIZE_ASSERT(W7MoveObj, 0xA0);

// 0x100a9d60: clamped capsule/radius query.
struct W7InnerB {
    u8 m_pad00[0x10]; // +0x00..+0x0F
    float m_10;       // +0x10
    float m_14;       // +0x14
};
DECOMP_OFFSET_ASSERT(W7InnerB, m_10, 0x10);
DECOMP_OFFSET_ASSERT(W7InnerB, m_14, 0x14);
DECOMP_SIZE_ASSERT(W7InnerB, 0x18);

struct W7MidA {
    u8 m_pad00[0x10]; // +0x00..+0x0F
    W7InnerB* m_10;   // +0x10
};
DECOMP_OFFSET_ASSERT(W7MidA, m_10, 0x10);
DECOMP_SIZE_ASSERT(W7MidA, 0x14);

struct W7TopA {
    u8 m_pad00[0x0C]; // +0x00..+0x0B
    W7MidA* m_0C;     // +0x0C
};
DECOMP_OFFSET_ASSERT(W7TopA, m_0C, 0x0C);
DECOMP_SIZE_ASSERT(W7TopA, 0x10);

// ---------------------------------------------------------------------------
// 0x100a73b0: CreateEventW wrapper storing the handle at +0xF8.
// ---------------------------------------------------------------------------
struct W7EventOwner {
    u8 m_pad00[0xF8]; // +0x00..+0xF7
    void* m_handle;   // +0xF8
};
DECOMP_OFFSET_ASSERT(W7EventOwner, m_handle, 0xF8);
DECOMP_SIZE_ASSERT(W7EventOwner, 0xFC);

// ---------------------------------------------------------------------------
// 0x1006d360 / 0x1006d4c0 / 0x100ad250 / 0x100ad280: fill and
// uninitialized_fill_n helpers instantiated for 12-, 16- and 20-byte POD
// elements. The element layouts are the ones the target copy sequences prove
// (two 8-byte moves plus a 4-byte tail for 12/20, two 8-byte moves for 16).
// ---------------------------------------------------------------------------
#pragma pack(push, 4)
struct W7Elem12 {
    unsigned __int64 m_q0; // +0x00
    u32 m_d8;             // +0x08
};
DECOMP_OFFSET_ASSERT(W7Elem12, m_q0, 0x00);
DECOMP_OFFSET_ASSERT(W7Elem12, m_d8, 0x08);
DECOMP_SIZE_ASSERT(W7Elem12, 0x0C);

struct W7Elem20 {
    unsigned __int64 m_q0;  // +0x00
    unsigned __int64 m_q8;  // +0x08
    u32 m_d16;              // +0x10
};
DECOMP_OFFSET_ASSERT(W7Elem20, m_q0, 0x00);
DECOMP_OFFSET_ASSERT(W7Elem20, m_q8, 0x08);
DECOMP_OFFSET_ASSERT(W7Elem20, m_d16, 0x10);
DECOMP_SIZE_ASSERT(W7Elem20, 0x14);

struct W7Elem16 {
    unsigned __int64 m_q0; // +0x00
    unsigned __int64 m_q8; // +0x08
};
DECOMP_OFFSET_ASSERT(W7Elem16, m_q0, 0x00);
DECOMP_OFFSET_ASSERT(W7Elem16, m_q8, 0x08);
DECOMP_SIZE_ASSERT(W7Elem16, 0x10);
#pragma pack(pop)
