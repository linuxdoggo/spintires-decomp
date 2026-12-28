#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00a80000..0x00a9ffff leaf helpers (unit exe/exe_ba).
//
// The 0x00a8..0x00a9 range is the code tail of the exe. It is dominated by
// large whole-program-optimized (/GL + /LTCG) functions whose arguments live
// in custom registers; only the small standard-ABI helpers below are
// annotated. Blocked functions are documented in exe_ba.cpp.
// ---------------------------------------------------------------------------

namespace exe_ba {

// ---------------------------------------------------------------------------
// Container of 0x1c-byte elements: begin at +0x34, end at +0x38.
// ---------------------------------------------------------------------------
struct Sub28 {
    u8 m_pad00[0x34];
    s32 m_first;        // +0x34
    s32 m_last;         // +0x38
};
DECOMP_OFFSET_ASSERT(Sub28, m_first, 0x34);
DECOMP_OFFSET_ASSERT(Sub28, m_last, 0x38);

// ---------------------------------------------------------------------------
// std::vector-like container of 0x30-byte elements: begin at +0x0c, end at
// +0x10 (same layout as the exe_e array accessors).
// ---------------------------------------------------------------------------
struct Vec48 {
    u8 m_pad00[0x0C];
    s32 m_first;        // +0x0c
    s32 m_last;         // +0x10
    int Count() const;
};
DECOMP_OFFSET_ASSERT(Vec48, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Vec48, m_last, 0x10);

// ---------------------------------------------------------------------------
// Object owning a Vec48 at +0x28.
// ---------------------------------------------------------------------------
struct Outer48 {
    u8 m_pad00[0x28];
    Vec48 m_vec;        // +0x28
};
DECOMP_OFFSET_ASSERT(Outer48, m_vec, 0x28);

// ---------------------------------------------------------------------------
// Two float ranges in one object: (low18, high1c) and (low20, high24).
// ---------------------------------------------------------------------------
struct Ranges4 {
    u8 m_pad00[0x18];
    float m_low18;      // +0x18
    float m_high1c;     // +0x1c
    float m_low20;      // +0x20
    float m_high24;     // +0x24
};
DECOMP_OFFSET_ASSERT(Ranges4, m_low18, 0x18);
DECOMP_OFFSET_ASSERT(Ranges4, m_high1c, 0x1c);
DECOMP_OFFSET_ASSERT(Ranges4, m_low20, 0x20);
DECOMP_OFFSET_ASSERT(Ranges4, m_high24, 0x24);

// ---------------------------------------------------------------------------
// Owner of two optional sub-objects, each with a fallback pointer:
//   +0x20 / +0x28 : Sub28 / Outer48 (integer element counts)
//   +0x24 / +0x2c : Ranges4         (float spans)
// ---------------------------------------------------------------------------
struct Holder {
    u8 m_pad00[0x20];
    Sub28* m_p20;       // +0x20
    Ranges4* m_p24;     // +0x24
    Outer48* m_p28;     // +0x28
    Ranges4* m_p2c;     // +0x2c

    int Count() const;
    float Span18() const;
    float Span20() const;
};
DECOMP_OFFSET_ASSERT(Holder, m_p20, 0x20);
DECOMP_OFFSET_ASSERT(Holder, m_p24, 0x24);
DECOMP_OFFSET_ASSERT(Holder, m_p28, 0x28);
DECOMP_OFFSET_ASSERT(Holder, m_p2c, 0x2c);

// ---------------------------------------------------------------------------
// Tagged node: 16-bit tag at +0x04, five 32-bit values at +0x08..+0x1b.
// ---------------------------------------------------------------------------
struct Node {
    u8 m_pad00[4];
    s16 m_tag;          // +0x04
    u8 m_pad06[2];
    s32 m_values[5];    // +0x08..+0x1b
};
DECOMP_OFFSET_ASSERT(Node, m_tag, 0x04);
DECOMP_OFFSET_ASSERT(Node, m_values, 0x08);

// Virtual interface whose third slot (vtable +0x08) is invoked by Reset.
// Slot 2 receives the object on the stack (callee-clean, `ret 4`).
struct VB {
    virtual void V0();
    virtual void V1();
    virtual void __stdcall V2();
};

// Object with an optional VB* at +0x08 and four int limits at +0x10..+0x1c.
struct Ctxb030 {
    u8 m_pad00[0x08];
    VB* m_08;          // +0x08
    u8 m_pad0c[0x04];
    s32 m_10;          // +0x10
    s32 m_14;          // +0x14
    s32 m_18;          // +0x18
    s32 m_1c;          // +0x1c
    void Reset();
};
DECOMP_OFFSET_ASSERT(Ctxb030, m_08, 0x08);
DECOMP_OFFSET_ASSERT(Ctxb030, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Ctxb030, m_14, 0x14);
DECOMP_OFFSET_ASSERT(Ctxb030, m_18, 0x18);
DECOMP_OFFSET_ASSERT(Ctxb030, m_1c, 0x1c);

// 2D float vector with wrap-around clamping.
struct Vec2 {
    float m_x;          // +0x00
    float m_y;          // +0x04
    void Update(float dx, float dy);
};
DECOMP_OFFSET_ASSERT(Vec2, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Vec2, m_y, 0x04);

// Object with a virtual interface whose third slot (vtable +0x08) is a
// __stdcall member (this on the stack, callee-clean).
struct GObj {
    virtual void V0();
    virtual void V1();
    virtual void __stdcall V2();
};

// Global interface object at g_BA_00ccc55c. Only the vtable entries this
// unit calls are named, at their real offsets.
struct Iface;
struct IfaceVtbl {
    u8 m_pad000[0x5c];
    s32 (__thiscall* m_5c)(Iface* self, u32 a, u32 b, s32 c, s32 d, s32 e, s32 f, void* g, s32 h, void* i);  // +0x5c
    u8 m_pad060[0xe4 - 0x60];
    s32 (__stdcall* m_57)(Iface* self, s32 a, s32 b);  // +0x0e4
    u8 m_pad0e8[0x114 - 0xe8];
    s32 (__stdcall* m_69)(Iface* self, s32 i, s32 a, s32 b);  // +0x114
    u8 m_pad118[0x158 - 0x118];
    s32 (__stdcall* m_reg)(Iface* self, const char* name, void** out);  // +0x158
};
struct Iface {
    IfaceVtbl* m_vtbl;  // +0x00
};
DECOMP_OFFSET_ASSERT(Iface, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(IfaceVtbl, m_5c, 0x5c);
DECOMP_OFFSET_ASSERT(IfaceVtbl, m_57, 0x0e4);
DECOMP_OFFSET_ASSERT(IfaceVtbl, m_69, 0x114);
DECOMP_OFFSET_ASSERT(IfaceVtbl, m_reg, 0x158);

} // namespace exe_ba

namespace exe_ba {

// ---------------------------------------------------------------------------
// Small contexts matched from the 0x00a8..0x00a9 tail.
// ---------------------------------------------------------------------------

// +0x04 flag; Ensure() lazily runs the initializer.
struct Obj4070 {
    u8 m_pad00[4];
    u32 m_04;           // +0x04
    void Ensure();
    void Init(int mode);
};
DECOMP_OFFSET_ASSERT(Obj4070, m_04, 0x04);

// Vtable-holding context: only the vptr at +0x00 is written.
struct Ctx0f30 {
    u32* m_vtbl;        // +0x00
    void SetVtable();
};
DECOMP_OFFSET_ASSERT(Ctx0f30, m_vtbl, 0x00);


} // namespace exe_ba
