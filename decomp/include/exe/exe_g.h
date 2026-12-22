#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x004c0000..0x004dffff leaf helpers (unit exe/exe_g).
//
// The range is dominated by whole-program-optimized (/GL + /LTCG) block
// copy/fill helpers that take their arguments in custom registers
// (ecx/edx/eax read before write) and return caller-clean; those are NOT
// annotated here (see the blocker note in exe_g.cpp). Everything in this
// header uses a standard ABI.
// ---------------------------------------------------------------------------

extern "C" {
// Globals referenced by the 0x004c/0x004d leaves (VA in comment).
extern void* g_exe_g_00C04F70;   // 0x00c04f70 (vtable)
extern float g_exe_g_00C532C0;   // 0x00c532c0 (.rdata float 0.5)
extern s32 g_exe_g_00CCE84C;     // 0x00cce84c (pool begin)
extern s32 g_exe_g_00CCE850;     // 0x00cce850 (pool end)
extern s32 g_exe_g_00CCEAC;      // 0x00cceeac (string buffer/pointer union)
extern u32 g_exe_g_00CCEEC0;     // 0x00cceec0 (string capacity)
extern float g_exe_g_00CCF130;   // 0x00ccf130 (corner table entry 0)
extern float g_exe_g_00CCF134;   // 0x00ccf134
extern float g_exe_g_00CCF138;   // 0x00ccf138
extern float g_exe_g_00CCF13C;   // 0x00ccf13c
extern float g_exe_g_00CCF140;   // 0x00ccf140
extern float g_exe_g_00CCF144;   // 0x00ccf144
extern float g_exe_g_00CCF148;   // 0x00ccf148
extern float g_exe_g_00CCF14C;   // 0x00ccf14c
extern u32 g_exe_g_00CCF150;     // 0x00ccf150 (one-time init guard)
}

namespace exe_g {

// ---------------------------------------------------------------------------
// begin/end pair at +0x0c/+0x10: element counts via arithmetic shifts and
// "has at least one N-byte element" predicates ((end - begin) & ~(N-1)).
// ---------------------------------------------------------------------------
struct Span {
    u8 m_pad00[0x0C];
    s32 m_first;   // +0x0C
    s32 m_last;    // +0x10
    int Size2() const;
    int Size2b() const;
    int Size2c() const;
    int Size2d() const;
    int Size3() const;
    int Size4() const;
    int Size4b() const;
    int Empty16() const;
    int Empty16b() const;
    int Empty4() const;
};
DECOMP_OFFSET_ASSERT(Span, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Span, m_last, 0x10);

// ---------------------------------------------------------------------------
// begin/end pair at +0x0c/+0x14: element count = (end - begin) / N with the
// null-begin guard (returns 0 when begin is null). One method per element
// size N observed in the range.
// ---------------------------------------------------------------------------
struct CountArr {
    u8 m_pad00[0x0C];
    s32 m_first;       // +0x0C
    u8 m_pad10[0x04];
    s32 m_last;        // +0x14
    int Count12() const;
    int Count24a() const;
    int Count24b() const;
    int Count48() const;
    int Count56a() const;
    int Count56b() const;
    int Count60a() const;
    int Count60b() const;
    int Count60c() const;
    int Count76a() const;
    int Count76b() const;
    int Count76c() const;
    int Count84() const;
    int Count88a() const;
    int Count88b() const;
    int Count104() const;
};
DECOMP_OFFSET_ASSERT(CountArr, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(CountArr, m_last, 0x14);

// ---------------------------------------------------------------------------
// Inclusive integer range: [lo, hi] element count, 0 when hi < lo.
// Verified at +0x00/+0x04 (0x004c3230) and +0x08/+0x0c (0x004c3210).
// ---------------------------------------------------------------------------
struct Range04 {
    s32 m_lo;   // +0x00
    s32 m_hi;   // +0x04
    int CountIncl() const;
};
DECOMP_OFFSET_ASSERT(Range04, m_lo, 0x00);
DECOMP_OFFSET_ASSERT(Range04, m_hi, 0x04);

struct Range8C {
    u8 m_pad00[0x08];
    s32 m_lo;   // +0x08
    s32 m_hi;   // +0x0C
    int CountIncl() const;
};
DECOMP_OFFSET_ASSERT(Range8C, m_lo, 0x08);
DECOMP_OFFSET_ASSERT(Range8C, m_hi, 0x0C);

// ---------------------------------------------------------------------------
// 2D grid accessors: base + stride * col + row, scaled by an element size
// (x3 for 3-dword elements). Verified stride at +0x04, base at +0x00.
// ---------------------------------------------------------------------------
struct Grid3 {
    s32 m_base;     // +0x00
    s32 m_stride;   // +0x04
    int GetAt(int row, int col);
    int GetAtB(int row, int col);
};
DECOMP_OFFSET_ASSERT(Grid3, m_base, 0x00);
DECOMP_OFFSET_ASSERT(Grid3, m_stride, 0x04);

struct Grid1 {
    s32 m_base;     // +0x00
    s32 m_stride;   // +0x04
    int GetAt(int row, int col);
    int GetAtB(int row, int col);
};
DECOMP_OFFSET_ASSERT(Grid1, m_base, 0x00);
DECOMP_OFFSET_ASSERT(Grid1, m_stride, 0x04);

// ---------------------------------------------------------------------------
// 4-float vector math leaves (x87). this is the output vector.
// ---------------------------------------------------------------------------
struct Vec4 {
    float m_x;   // +0x00
    float m_y;   // +0x04
    float m_z;   // +0x08
    float m_w;   // +0x0C
    void Sub(const Vec4& a, const Vec4& b);
    void MulEqA(const Vec4& a);
    void MulEqB(const Vec4& a);
    void MulAB(const Vec4& a, const Vec4& b);
    void MulBA(const Vec4& a, const Vec4& b);
};
DECOMP_OFFSET_ASSERT(Vec4, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Vec4, m_y, 0x04);
DECOMP_OFFSET_ASSERT(Vec4, m_z, 0x08);
DECOMP_OFFSET_ASSERT(Vec4, m_w, 0x0C);

struct Vec2 {
    float m_x;   // +0x00
    float m_y;   // +0x04
};
DECOMP_OFFSET_ASSERT(Vec2, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Vec2, m_y, 0x04);

// ---------------------------------------------------------------------------
// Intrusive doubly-linked tree node: child at +0x00, parent/prev at +0x04,
// sibling at +0x08, sentinel flag at +0x15. The owner exposes the root at
// +0x18. Same splice shapes as exe_e's 0x11/0x29 node families.
// ---------------------------------------------------------------------------
struct Owner15;

struct Node15 {
    Node15* m_alt;      // +0x00
    Node15* m_prev;     // +0x04
    Node15* m_next;     // +0x08
    u8 m_pad0C[0x09];    // +0x0C..+0x14
    u8 m_isnil;         // +0x15 (sentinel node flag)
    void SpliceAlt(Owner15* owner);
    void SpliceNext(Owner15* owner);
    void SpliceAltB(Owner15* owner);
    void SpliceNextB(Owner15* owner);
};
DECOMP_OFFSET_ASSERT(Node15, m_alt, 0x00);
DECOMP_OFFSET_ASSERT(Node15, m_prev, 0x04);
DECOMP_OFFSET_ASSERT(Node15, m_next, 0x08);
DECOMP_OFFSET_ASSERT(Node15, m_isnil, 0x15);

struct Owner15 {
    u8 m_pad00[0x18];
    Node15* m_root;     // +0x18
};
DECOMP_OFFSET_ASSERT(Owner15, m_root, 0x18);

// ---------------------------------------------------------------------------
// Reference-counted holder: object pointer at +0x18, count at +0x1c.
// ---------------------------------------------------------------------------
struct RefObj {
    u8 m_pad00[0x18];
    void* m_obj;    // +0x18
    s32 m_count;    // +0x1C
    int IsEmpty() const;
    int IsEmptyB() const;
    int IsEmptyC() const;
    int IsEmptyD() const;
    void Release();
    void ReleaseB();
    void ReleaseC();
    void ReleaseD();
};
DECOMP_OFFSET_ASSERT(RefObj, m_obj, 0x18);
DECOMP_OFFSET_ASSERT(RefObj, m_count, 0x1C);

// ---------------------------------------------------------------------------
// Single dword setter at +0x2c.
// ---------------------------------------------------------------------------
struct Set2C {
    u8 m_pad00[0x2C];
    s32 m_value;    // +0x2C
    void Set(int v);
};
DECOMP_OFFSET_ASSERT(Set2C, m_value, 0x2C);

// ---------------------------------------------------------------------------
// Corner-table lookup key: byte index at +0x08.
// ---------------------------------------------------------------------------
struct Obj3290 {
    u8 m_pad00[0x08];
    u8 m_index;     // +0x08
};
DECOMP_OFFSET_ASSERT(Obj3290, m_index, 0x08);

} // namespace exe_g

// Plain free functions (extern "C" for stable mangled names).
extern "C" int __cdecl FUN_004d6f80(unsigned x);
extern "C" void __fastcall FUN_004c31e0(exe_g::Vec2* a, exe_g::Vec2* b, exe_g::Vec2* out);
extern "C" void* __fastcall FUN_004c3ca0(void** self);
extern "C" char* __cdecl FUN_004c6cd0();
extern "C" float* __stdcall FUN_004c3290(exe_g::Obj3290* o);
extern "C" int __cdecl FUN_004d26f0();
extern "C" void __cdecl FUN_004d1430();
