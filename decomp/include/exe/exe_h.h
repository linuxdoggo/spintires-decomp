#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x004e0000..0x004fffff leaf helpers (unit exe/exe_h).
//
// The range is dominated by whole-program-optimized (/GL + /LTCG) container
// helpers: element-count getters, array-size accessors and block copy/fill
// loops. The ones annotated here use a standard ABI shape; the LTCG
// custom-register variants are documented (not annotated) in exe_h.cpp.
// ---------------------------------------------------------------------------

namespace exe_h {

// ---------------------------------------------------------------------------
// Pointer pair at +0x0C / +0x10 ("begin/end" spans); Size() = (end-begin)>>k.
// ---------------------------------------------------------------------------
struct SpanC10 {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_begin;         // +0x0C
    s32 m_end;           // +0x10
};
DECOMP_OFFSET_ASSERT(SpanC10, m_begin, 0x0C);
DECOMP_OFFSET_ASSERT(SpanC10, m_end, 0x10);

// ---------------------------------------------------------------------------
// Container with begin at +0x0C and last at +0x14 (count = (last-first)/N).
// ---------------------------------------------------------------------------
struct SpanC14 {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_first;         // +0x0C
    u8 m_pad10[0x04];    // +0x10..+0x13
    s32 m_last;          // +0x14
};
DECOMP_OFFSET_ASSERT(SpanC14, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(SpanC14, m_last, 0x14);

// ---------------------------------------------------------------------------
// Small field views.
// ---------------------------------------------------------------------------
struct Int0 {
    s32 m_value;         // +0x00
};
DECOMP_OFFSET_ASSERT(Int0, m_value, 0x00);

struct Int20 {
    u8 m_pad00[0x20];    // +0x00..+0x1F
    s32 m_value;         // +0x20
};
DECOMP_OFFSET_ASSERT(Int20, m_value, 0x20);

struct WordA6 {
    u8 m_pad00[0xA6];    // +0x00..+0xA5
    u16 m_word;          // +0xA6
};
DECOMP_OFFSET_ASSERT(WordA6, m_word, 0xA6);

// Object whose dword field lives at +0x24 (count-style accessor).
struct Int24 {
    u8 m_pad00[0x24];    // +0x00..+0x23
    s32 m_value;         // +0x24
};
DECOMP_OFFSET_ASSERT(Int24, m_value, 0x24);

// Object whose dword field lives at +0xC0 (address-taking accessor).
struct IntC0 {
    u8 m_pad00[0xC0];    // +0x00..+0xBF
    s32 m_value;         // +0xC0
};
DECOMP_OFFSET_ASSERT(IntC0, m_value, 0xC0);

// Object with a function-pointer table installed at +0x00.
typedef void (*VtableEntry)();
struct VtableHead {
    VtableEntry* m_vtable;   // +0x00
};
DECOMP_OFFSET_ASSERT(VtableHead, m_vtable, 0x00);

// Counted allocation: reference count at +0x18C.
struct Counted {
    u8 m_pad00[0x18C];   // +0x000..+0x18B
    s32 m_count;         // +0x18C
};
DECOMP_OFFSET_ASSERT(Counted, m_count, 0x18C);

// Object owning a counted allocation at +0x08.
struct Holder {
    u8 m_pad00[0x08];    // +0x00..+0x07
    Counted* m_p;        // +0x08
    void Incr(int unused);
    void Decr(int unused);
};
DECOMP_OFFSET_ASSERT(Holder, m_p, 0x08);

// Object with a flag byte at +0x34.
struct Flag34 {
    u8 m_pad00[0x34];    // +0x00..+0x33
    char m_flag;         // +0x34
    char Get();
};
DECOMP_OFFSET_ASSERT(Flag34, m_flag, 0x34);

// Object with a dword field at +0x28.
struct Int28 {
    u8 m_pad00[0x28];    // +0x00..+0x27
    s32 m_value;         // +0x28
    s32 Get();
};
DECOMP_OFFSET_ASSERT(Int28, m_value, 0x28);

// ---------------------------------------------------------------------------
// Wide spans used by byte-difference getters (pointer subtraction: the
// target emits a bare `sub eax, ecx` with no element-size shift).
// ---------------------------------------------------------------------------
struct Span400 {
    u8 m_pad00[0x400];   // +0x000..+0x3FF
    u8* m_begin;         // +0x400
    u8* m_end;           // +0x404
};
DECOMP_OFFSET_ASSERT(Span400, m_begin, 0x400);
DECOMP_OFFSET_ASSERT(Span400, m_end, 0x404);

struct Span100 {
    u8 m_pad00[0x100];   // +0x000..+0x0FF
    u8* m_begin;         // +0x100
    u8* m_end;           // +0x104
};
DECOMP_OFFSET_ASSERT(Span100, m_begin, 0x100);
DECOMP_OFFSET_ASSERT(Span100, m_end, 0x104);

// ---------------------------------------------------------------------------
// Floating-point helpers.
// ---------------------------------------------------------------------------

// 4-float vector.
struct Vec4 {
    float x;             // +0x00
    float y;             // +0x04
    float z;             // +0x08
    float w;             // +0x0C
    void Scale(float* s);
    void NormInto(float* out);
};
DECOMP_OFFSET_ASSERT(Vec4, x, 0x00);
DECOMP_OFFSET_ASSERT(Vec4, y, 0x04);
DECOMP_OFFSET_ASSERT(Vec4, z, 0x08);
DECOMP_OFFSET_ASSERT(Vec4, w, 0x0C);

// 3x4 matrix (12 floats).
struct Mat4 {
    float m[12];         // +0x00..+0x2C
};
DECOMP_SIZE_ASSERT(Mat4, 48);

// Vector transformed by a matrix (result written through `this`).
struct Vec4Out {
    float x;             // +0x00
    float y;             // +0x04
    float z;             // +0x08
    float w;             // +0x0C
    void Transform(const Mat4* mat, const Vec4* v);
    void Transform2(const Mat4* mat, const Vec4* v);
};

// Object exposing a float at +0x04 (ordered-compare helpers).
struct F4 {
    u8 m_pad00[0x04];    // +0x00..+0x03
    float m_value;       // +0x04
};
DECOMP_OFFSET_ASSERT(F4, m_value, 0x04);

// Two-int source pair.
struct IntPair {
    s32 m0;              // +0x00
    s32 m4;              // +0x04
};

// 2-float source vector.
struct Vec2 {
    float x;             // +0x00
    float y;             // +0x04
};

// 0x1C-byte output record built at 0x004fb8a0.
struct Out28 {
    s32 f00;             // +0x00
    s32 f04;             // +0x04
    s32 f08;             // +0x08
    s32 f0C;             // +0x0C
    s32 f10;             // +0x10
    s32 f14;             // +0x14
    s32 f18;             // +0x18
};
DECOMP_OFFSET_ASSERT(Out28, f00, 0x00);
DECOMP_OFFSET_ASSERT(Out28, f04, 0x04);
DECOMP_OFFSET_ASSERT(Out28, f08, 0x08);
DECOMP_OFFSET_ASSERT(Out28, f0C, 0x0C);
DECOMP_OFFSET_ASSERT(Out28, f10, 0x10);
DECOMP_OFFSET_ASSERT(Out28, f14, 0x14);
DECOMP_OFFSET_ASSERT(Out28, f18, 0x18);
DECOMP_SIZE_ASSERT(Out28, 0x1C);

// ---------------------------------------------------------------------------
// 2-D grid accessor: base pointer at +0x00, row stride at +0x04.
//   return base + (stride * y + x) * 0x401;
// ---------------------------------------------------------------------------
struct Grid {
    s32 m_base;          // +0x00
    s32 m_stride;        // +0x04
    s32 GetA(int x, int y);
    s32 GetB(int x, int y);
};
DECOMP_OFFSET_ASSERT(Grid, m_base, 0x00);
DECOMP_OFFSET_ASSERT(Grid, m_stride, 0x04);

} // namespace exe_h
