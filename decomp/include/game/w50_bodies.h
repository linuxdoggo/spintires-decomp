#pragma once

#include "decomp_macros.h"

#include "game/ctrl_d.h"

// Wave 50 unit: unclaimed Game.dll bodies outside the controller-vtable scope.
//
// The classes below are reconstructed from the field usage of the functions
// in w50_bodies.cpp only; their original identity is unknown, so they are
// named for their shape and the members are named after their verified
// offsets.  CTruckNode looks like a truck/trailer-side object: 0x1008fe00
// walks a CheckedArray<...*> at +0x12c (the same checked-array layout as
// combine::TruckEx in ctrl_d.h) and follows the trailer link at +0x458.

namespace combine {

struct NodeManager;

// Slice of the object reached through CTruckNode::m_manager (+0x08).
struct NodeState {
    u8 m_pad00[0x150];   // +0x000..+0x14f
    NodeManager* m_150;  // +0x150
    u8 m_pad154[0x3a8 - 0x154]; // +0x154..+0x3a7
    int m_3a8;           // +0x3a8
};
DECOMP_OFFSET_ASSERT(NodeState, m_150, 0x150);
DECOMP_OFFSET_ASSERT(NodeState, m_3a8, 0x3a8);

// Slice of the object reached through CTruckNode::m_sub (+0x0c); 0x10091450
// compares its +0x4c and +0x48 fields as a byte span.
struct NodeSub {
    u8 m_pad00[0x48]; // +0x00..+0x47
    int m_48;        // +0x48
    int m_4c;        // +0x4c
};
DECOMP_OFFSET_ASSERT(NodeSub, m_48, 0x48);
DECOMP_OFFSET_ASSERT(NodeSub, m_4c, 0x4c);

struct NodeManager {
    u8 m_pad00[0x08]; // +0x00..+0x07
    u32 m_08;        // +0x08
};
DECOMP_OFFSET_ASSERT(NodeManager, m_08, 0x08);

// Verified from 0x1008e830 (recursive flag walk), 0x1008e5e0 (link probe) and
// 0x1008fe00 (train sum):
//   +0x008  manager pointer            (0x1008e5e0: [m_08]->[+0x150]->[+0x08])
//   +0x12c  checked pointer array first (0x1008fe00)
//   +0x130  checked pointer array last  (0x1008fe00)
//   +0x3a8  per-node integer summed by the train walk
//   +0x3fc  bit 9 tested before any child walk
//   +0x454  child link (recursed with true)
//   +0x458  child link (recursed with false)
//   +0x4d8  link tested for null
//   +0x4dc  link whose [+0x08] is tested
//   +0x4e8  child link (recursed with false)
class CTruckNode {
public:
    bool walk(bool deep);
    bool canAttach(bool deep);
    int trainMass(bool deep);
    CTruckNode* find(bool a, bool b);

    u8 m_pad00[0x08];            // +0x000..+0x007
    NodeState* m_manager;       // +0x008
    NodeSub* m_sub;             // +0x00c
    u8 m_pad10[0x12c - 0x10];    // +0x010..+0x12b
    CheckedArray<CTruckNode*> m_train; // +0x12c
    u8 m_pad134[0x3a8 - 0x134];  // +0x134..+0x3a7
    int m_mass;                 // +0x3a8
    u8 m_pad3AC[0x3fc - 0x3ac];  // +0x3ac..+0x3fb
    u32 m_flags;                // +0x3fc
    u8 m_pad400[0x454 - 0x400];  // +0x400..+0x453
    CTruckNode* m_childA;       // +0x454
    CTruckNode* m_childB;       // +0x458
    u8 m_pad45C[0x4d8 - 0x45c];  // +0x45c..+0x4d7
    void* m_link4D8;            // +0x4d8
    NodeManager* m_link4DC;     // +0x4dc
    u8 m_pad4E0[0x4e8 - 0x4e0];  // +0x4e0..+0x4e7
    CTruckNode* m_childC;       // +0x4e8
};

DECOMP_OFFSET_ASSERT(CTruckNode, m_manager, 0x008);
DECOMP_OFFSET_ASSERT(CTruckNode, m_sub, 0x00c);
DECOMP_OFFSET_ASSERT(CTruckNode, m_train, 0x12c);
DECOMP_OFFSET_ASSERT(CTruckNode, m_mass, 0x3a8);
DECOMP_OFFSET_ASSERT(CTruckNode, m_flags, 0x3fc);
DECOMP_OFFSET_ASSERT(CTruckNode, m_childA, 0x454);
DECOMP_OFFSET_ASSERT(CTruckNode, m_childB, 0x458);
DECOMP_OFFSET_ASSERT(CTruckNode, m_link4D8, 0x4d8);
DECOMP_OFFSET_ASSERT(CTruckNode, m_link4DC, 0x4dc);
DECOMP_OFFSET_ASSERT(CTruckNode, m_childC, 0x4e8);

// ---------------------------------------------------------------------------
// Verified from 0x10084480 (0x100-byte element release):
//   +0x0c  element array begin
//   +0x10  element array end
// ---------------------------------------------------------------------------
struct Elem100 {
    u8 m_data[0x100];
};
DECOMP_SIZE_ASSERT(Elem100, 0x100);

struct ElemVec {
    u8 m_pad00[0x0c];     // +0x00..+0x0b
    Elem100* m_begin;    // +0x0c
    Elem100* m_end;      // +0x10
};
DECOMP_OFFSET_ASSERT(ElemVec, m_begin, 0x0c);
DECOMP_OFFSET_ASSERT(ElemVec, m_end, 0x10);

void __stdcall releaseLast(ElemVec* v);

// ---------------------------------------------------------------------------
// Verified from 0x1003a460 (throttle-style float update, `ret 4`):
//   +0x094  float updated and clamped to [0,1]
//   +0x09c  12-byte vector destination
//   +0x13c  pointer whose +0xd4 is the 12-byte vector source
//   +0x140  pointer whose +0x28 bit 0 selects the step constant
// ---------------------------------------------------------------------------
struct Vec3f {
    float x, y, z;
};
DECOMP_SIZE_ASSERT(Vec3f, 0x0c);

struct Obj13C {
    u8 m_pad00[0xd4]; // +0x00..+0xd3
    Vec3f m_v;       // +0xd4
};
DECOMP_OFFSET_ASSERT(Obj13C, m_v, 0xd4);

struct Obj140 {
    u8 m_pad00[0x28]; // +0x00..+0x27
    u32 m_flags;     // +0x28
};
DECOMP_OFFSET_ASSERT(Obj140, m_flags, 0x28);

struct Throttle {
    void update(int amount);

    u8 m_pad00[0x94];   // +0x000..+0x093
    float m_value;      // +0x094
    u8 m_pad98[0x04];   // +0x098..+0x09b
    Vec3f m_v;          // +0x09c
    u8 m_padA8[0x13c - 0xa8]; // +0x0a8..+0x13b
    Obj13C* m_13c;      // +0x13c
    Obj140* m_140;      // +0x140
};
DECOMP_OFFSET_ASSERT(Throttle, m_value, 0x094);
DECOMP_OFFSET_ASSERT(Throttle, m_v, 0x09c);
DECOMP_OFFSET_ASSERT(Throttle, m_13c, 0x13c);
DECOMP_OFFSET_ASSERT(Throttle, m_140, 0x140);

// ---------------------------------------------------------------------------
// Verified from 0x10075ab0 (linear search over two 3-entry tables):
//   +0x170  table B (3 x 0x18)
//   +0x1d8  table A (3 x 0x18)
// ---------------------------------------------------------------------------
struct Entry {
    int m_x;         // +0x00
    int m_y;         // +0x04
    u8 m_pad08[0x08]; // +0x08..+0x0f
    u8 m_flag;       // +0x10
    u8 m_pad11[0x07]; // +0x11..+0x17
};
DECOMP_OFFSET_ASSERT(Entry, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Entry, m_y, 0x04);
DECOMP_OFFSET_ASSERT(Entry, m_flag, 0x10);
DECOMP_SIZE_ASSERT(Entry, 0x18);

struct EntryOwner {
    int findEntry(int x, int y);
    u8 m_pad00[0x170];
    Entry m_b[3];    // +0x170
    u8 m_pad1B8[0x20]; // +0x1b8..+0x1d7
    Entry m_a[3];    // +0x1d8
};
DECOMP_OFFSET_ASSERT(EntryOwner, m_b, 0x170);
DECOMP_OFFSET_ASSERT(EntryOwner, m_a, 0x1d8);

} // namespace combine
