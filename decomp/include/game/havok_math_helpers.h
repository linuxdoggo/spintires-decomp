#pragma once

#include "decomp_macros.h"

namespace havok_helpers {

typedef unsigned __int64 u64;

struct Elem24 {
    u64 q0;
    u64 q1;
    u64 q2;
};
DECOMP_SIZE_ASSERT(Elem24, 0x18);

#pragma pack(push, 4)
struct Elem28 {
    u64 q0;
    u64 q1;
    u64 q2;
    u32 d6;
};
#pragma pack(pop)
DECOMP_SIZE_ASSERT(Elem28, 0x1C);

struct Elem48 {
    u64 q0;
    u64 q1;
    u64 q2;
    u64 q3;
    u64 q4;
    u64 q5;
};
DECOMP_SIZE_ASSERT(Elem48, 0x30);

// Rope attachment element (0x34 bytes) matching 0x100b6300 / 0x100b6370
struct RopeTail {
    u64 q14;        // +0x00 (elem +0x14)
    u64 q1C;        // +0x08 (elem +0x1C)
    u64 q24;        // +0x10 (elem +0x24)
    u64 q2C;        // +0x18 (elem +0x2C)
};
DECOMP_SIZE_ASSERT(RopeTail, 0x20);

#pragma pack(push, 4)
struct RopeElem52 {
    void* vtbl;     // +0x00 (combine::ROPE_ATTACMENT::vftable = 0x10104b08)
    u32 f04;        // +0x04
    u32 f08;        // +0x08
    u32 f0C;        // +0x0C
    float f10;      // +0x10
    RopeTail tail;  // +0x14..0x33
};
#pragma pack(pop)
DECOMP_OFFSET_ASSERT(RopeElem52, f10, 0x10);
DECOMP_OFFSET_ASSERT(RopeElem52, tail, 0x14);
DECOMP_SIZE_ASSERT(RopeElem52, 0x34);

// Minimal zlib deflate_state fields verified from 0x100c66f0
struct ZlibDeflateState {
    u8 m_pad00[0x94];
    u16 m_dynLtree[286 * 2]; // +0x94 (freq at stride 4)
    u8 m_pad50C[0x988 - 0x50C];
    u16 m_dynDtree[30 * 2];  // +0x988
    u8 m_padA00[0xA7C - 0xA00];
    u16 m_blTree[19 * 2];    // +0xA7C
    u8 m_padAC8[0x16A0 - 0xAC8];
    u32 m_optLen;            // +0x16A0
    u32 m_pad16A4;           // +0x16A4
    u32 m_staticLen;         // +0x16A8
    u32 m_lastLit;           // +0x16AC
    u32 m_matches;           // +0x16B0
};
DECOMP_OFFSET_ASSERT(ZlibDeflateState, m_dynLtree, 0x94);
DECOMP_OFFSET_ASSERT(ZlibDeflateState, m_dynDtree, 0x988);
DECOMP_OFFSET_ASSERT(ZlibDeflateState, m_blTree, 0xA7C);
DECOMP_OFFSET_ASSERT(ZlibDeflateState, m_optLen, 0x16A0);
DECOMP_OFFSET_ASSERT(ZlibDeflateState, m_staticLen, 0x16A8);
DECOMP_OFFSET_ASSERT(ZlibDeflateState, m_lastLit, 0x16AC);
DECOMP_OFFSET_ASSERT(ZlibDeflateState, m_matches, 0x16B0);

// Constraint/friction solver structs verified from 0x100b3340 and 0x100bc400
struct SolverRow {
    u8 m_pad00[0x0C];
    float m_invMass;     // +0x0C
    float m_rhs;         // +0x10
    u8 m_pad14[0x1C - 0x14];
    float m_field1C;     // +0x1C
    float m_field20;     // +0x20
    float m_field24;     // +0x24
};
DECOMP_OFFSET_ASSERT(SolverRow, m_invMass, 0x0C);
DECOMP_OFFSET_ASSERT(SolverRow, m_rhs, 0x10);
DECOMP_OFFSET_ASSERT(SolverRow, m_field1C, 0x1C);
DECOMP_OFFSET_ASSERT(SolverRow, m_field20, 0x20);
DECOMP_OFFSET_ASSERT(SolverRow, m_field24, 0x24);

struct SolverMaterial {
    u8 m_pad00[0x0C];
    float m_friction;    // +0x0C
    float m_invFriction; // +0x10
};
DECOMP_OFFSET_ASSERT(SolverMaterial, m_friction, 0x0C);
DECOMP_OFFSET_ASSERT(SolverMaterial, m_invFriction, 0x10);

struct SolverContext {
    u8 m_pad00[0x04];
    SolverMaterial* m_mat; // +0x04
    u8 m_pad08[0x14 - 0x08];
    float m_impulse;       // +0x14
};
DECOMP_OFFSET_ASSERT(SolverContext, m_mat, 0x04);
DECOMP_OFFSET_ASSERT(SolverContext, m_impulse, 0x14);

struct SolverOutput {
    float m_out00;       // +0x00
    float m_out04;       // +0x04
    float m_out08;       // +0x08
    float m_out0C;       // +0x0C
    float m_out10;       // +0x10
    float m_out14;       // +0x14
};
DECOMP_SIZE_ASSERT(SolverOutput, 0x18);

// Minimal vptr base stubs for non-vtable init functions (0x100b5180, 0x100b8980, 0x100b89c0, 0x100b8a00, 0x100bd8f0)
struct BaseVtblStub {
    void* vtbl;
};
DECOMP_SIZE_ASSERT(BaseVtblStub, 0x04);

struct PatchEmitter {
    u8 bytes[1];
    void emit_rel_jmp(const u8* dst);
};

} // namespace havok_helpers
