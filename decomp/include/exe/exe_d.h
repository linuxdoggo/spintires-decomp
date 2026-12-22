#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00460000..0x0047ffff (unit exe/exe_d).
// x87 FP code: compiled without /arch:SSE2 and with default /fp:precise
// (the /fp:fast default removes the target's float-rounding roundtrips).
// The exe has no .reloc section: data references are pinned with explicit
// `// RELOC:` DIR32 annotations on the C++ extern globals below.
// ---------------------------------------------------------------------------

extern "C" {
// Globals referenced by the 0x0046xxxx..0x0047ffff leaves (VA in comment).
extern s32 g_exe_d_00CCE2B0;   // 0x00cce2b0 (vector begin)
extern s32 g_exe_d_00CCE2B4;   // 0x00cce2b4 (vector end)
extern s32 g_exe_d_00CCE2B8;   // 0x00cce2b8 (vector cap; 0x004696c0)
extern void* g_exe_d_00CCE2D4; // 0x00cce2d4 (RB head; 0x0046b290/0x0046b2e0)
extern void* g_exe_d_00CCF2E4; // 0x00ccf2e4 (RB head; 0x0046dd80/0x0046dde0)
extern s32 g_exe_d_00CCF308;   // 0x00ccf308 (0x00469010)
extern s32 g_exe_d_00CCE354;   // 0x00cce354 (vector begin)
extern s32 g_exe_d_00CCE358;   // 0x00cce358 (vector end)
extern s32 g_exe_d_00CCE35C;   // 0x00cce35c (vector cap)
extern void* g_exe_d_00CCC4AC; // 0x00ccc4ac (0x0047e720)
extern double g_exe_d_00C56D58; // 0x00c56d58 (double constant; 0x00461200/0x00461460)
}

namespace exe_d {

// Verified +0x1c dword compare-vs-zero at 0x00467870 / 0x00467990.
struct S_00467870 {
    u32 m_pad[7];
    u32 m_1c;
};
struct S_00467990 {
    u32 m_pad[7];
    u32 m_1c;
};

// Span pair at +0x0c/+0x10 (verified 0x0046fa50/0x0046fbc0/0x00461fd0/
// 0x00479990/0x0047a460/0x00461fe0).
struct SpanC10 {
    u32 m_pad[3];
    s32 m_0c;
    s32 m_10;
};

// float getter at +0x0c (verified 0x00461770).
struct S_00461770 {
    u32 m_pad[3];
    float m_f0c;
    void getf(float* out);
};

// 4-byte element accessor from `this` (verified 0x00461780).
struct S_00461780 {
    int* at(int i);
};

// 16-byte stride accessor from `this` (verified 0x00461630 / 0x00461730).
struct S_00461630 {
    void* slot(int i);
};
struct S_00461730 {
    void* slot(int i);
};

// 2D grid access: this + 4*x + 16*y (verified 0x004611e0 / 0x00461640).
struct S_004611e0 {
    u32 m_grid[1][4];
    u32* at2(int x, int y);
};
struct S_00461640 {
    u32 m_grid[1][4];
    u32* at2(int x, int y);
};

// word+byte+byte clear (verified 0x00461a00).
struct S_00461a00 {
    u16 m_key;
    u8 m_b2;
    u8 m_b3;
    void* clear();
};

// span-empty check ((m_10 - m_0c) & ~7) == 0 (verified 0x00461fe0).
struct S_00461fe0 {
    u32 m_pad[3];
    s32 m_0c;
    s32 m_10;
    bool check();
};

// byte clears at +0x00 and +0x100 (verified 0x0047e690).
struct S_0047e690 {
    u8 m_b0;
    u8 m_pad[0xff];
    u8 m_b100;
    void* clear();
};

// refcount release: flag dword at +0x18, count at +0x1c
// (verified 0x004678a0 / 0x00467a60).
struct S_004678a0 {
    u32 m_pad[6];
    u32 m_18;
    u32 m_1c;
};
struct S_00467a60 {
    u32 m_pad[6];
    u32 m_18;
    u32 m_1c;
};

// byte setter at +0x00 (verified 0x00461750).
struct S_00461750 {
    u8 m_b0;
    void* set(u8 v);
};

// capacity family: base at +0x0c, span end at +0x14
// (verified 0x00479d70/0x00479f80/0x0047a220/0x00479ab0/0x0047ff40).
struct Cap_0c14 {
    u32 m_pad[3];
    s32 m_0c;
    s32 m_10;
    s32 m_14;
};

// vec4 float ops family (this at ecx, 4 floats at +0x00..+0x0c).
struct Vec4ExeD {
    float m[4];
    void add(float* v);                    // 0x00461580
    void sub(float* a, float* b);          // 0x00461600
    void msub(float* a, float* b);         // 0x004614d0
    void fma(float* a, float* b, float* c); // 0x00461530
    void cross(float* a, float* b);        // 0x004615b0
    void qdot(float* out);                 // 0x00461200
    void dist2(float* out, float* rhs);    // 0x00461460
};

// 0x30-byte block copies (verified 0x00461660 / 0x004616c0).
struct S48_00461660 {
    u32 m_d[12];
    void copy48(S48_00461660* s);
};
struct S48_004616c0 {
    u32 m_d[12];
    S48_004616c0* copy48(S48_004616c0* s);
};

// RB-tree rotate helpers. Tree object: head pointer at +0x18.
struct RbTree46 {
    u8 m_pad[0x18];
    void* m_myhead;
};

// Node layouts: left@0, parent@4, right@8, isNil byte at the noted offset.
// Tree-argument pairs (verified per-VA isNil offsets).
struct RbNode15a { // 0x004668d0 / 0x00466940
    RbNode15a* m_left; RbNode15a* m_parent; RbNode15a* m_right;
    u8 m_pad[9]; u8 m_isNil;
    void lrotate(RbTree46* tree); void rrotate(RbTree46* tree);
};
struct RbNode15b { // 0x0046d230 / 0x0046d290
    RbNode15b* m_left; RbNode15b* m_parent; RbNode15b* m_right;
    u8 m_pad[9]; u8 m_isNil;
    void lrotate(RbTree46* tree); void rrotate(RbTree46* tree);
};
struct RbNode15c { // 0x0046d670 / 0x0046d6c0
    RbNode15c* m_left; RbNode15c* m_parent; RbNode15c* m_right;
    u8 m_pad[9]; u8 m_isNil;
    void lrotate(RbTree46* tree); void rrotate(RbTree46* tree);
};
struct RbNode15d { // 0x00472470 / 0x004724d0
    RbNode15d* m_left; RbNode15d* m_parent; RbNode15d* m_right;
    u8 m_pad[9]; u8 m_isNil;
    void lrotate(RbTree46* tree); void rrotate(RbTree46* tree);
};
struct RbNode15e { // 0x004728e0 / 0x00472940
    RbNode15e* m_left; RbNode15e* m_parent; RbNode15e* m_right;
    u8 m_pad[9]; u8 m_isNil;
    void lrotate(RbTree46* tree); void rrotate(RbTree46* tree);
};
struct RbNode0f { // 0x0046c260 / 0x0046c300
    RbNode0f* m_left; RbNode0f* m_parent; RbNode0f* m_right;
    u8 m_pad[3]; u8 m_isNil;
    void lrotate(RbTree46* tree); void rrotate(RbTree46* tree);
};
// Global-head pairs (fastcall, no tree argument).
struct RbNode11g { // 0x0046b290 / 0x0046b2e0, head = 0x00cce2d4
    RbNode11g* m_left; RbNode11g* m_parent; RbNode11g* m_right;
    u8 m_pad[5]; u8 m_isNil;
};
struct RbNode1dh { // 0x0046dd80 / 0x0046dde0, head = 0x00ccf2e4
    RbNode1dh* m_left; RbNode1dh* m_parent; RbNode1dh* m_right;
    u8 m_pad[17]; u8 m_isNil;
};

} // namespace exe_d

DECOMP_OFFSET_ASSERT(exe_d::S_00467870, m_1c, 0x1c);
DECOMP_OFFSET_ASSERT(exe_d::S_00467990, m_1c, 0x1c);
DECOMP_OFFSET_ASSERT(exe_d::SpanC10, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(exe_d::SpanC10, m_10, 0x10);
DECOMP_OFFSET_ASSERT(exe_d::S_00461770, m_f0c, 0x0c);
DECOMP_OFFSET_ASSERT(exe_d::S_004611e0, m_grid, 0x00);
DECOMP_OFFSET_ASSERT(exe_d::S_00461640, m_grid, 0x00);
DECOMP_OFFSET_ASSERT(exe_d::S_00461a00, m_key, 0x00);
DECOMP_OFFSET_ASSERT(exe_d::S_00461a00, m_b2, 0x02);
DECOMP_OFFSET_ASSERT(exe_d::S_00461a00, m_b3, 0x03);
DECOMP_SIZE_ASSERT(exe_d::S_00461a00, 0x04);
DECOMP_OFFSET_ASSERT(exe_d::S_00461fe0, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(exe_d::S_00461fe0, m_10, 0x10);
DECOMP_OFFSET_ASSERT(exe_d::S_0047e690, m_b0, 0x00);
DECOMP_OFFSET_ASSERT(exe_d::S_0047e690, m_b100, 0x100);
DECOMP_SIZE_ASSERT(exe_d::S_0047e690, 0x101);
DECOMP_OFFSET_ASSERT(exe_d::S_004678a0, m_18, 0x18);
DECOMP_OFFSET_ASSERT(exe_d::S_004678a0, m_1c, 0x1c);
DECOMP_OFFSET_ASSERT(exe_d::S_00467a60, m_18, 0x18);
DECOMP_OFFSET_ASSERT(exe_d::S_00467a60, m_1c, 0x1c);
DECOMP_OFFSET_ASSERT(exe_d::S_00461750, m_b0, 0x00);
DECOMP_OFFSET_ASSERT(exe_d::Cap_0c14, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(exe_d::Cap_0c14, m_10, 0x10);
DECOMP_OFFSET_ASSERT(exe_d::Cap_0c14, m_14, 0x14);
DECOMP_SIZE_ASSERT(exe_d::Cap_0c14, 0x18);
DECOMP_SIZE_ASSERT(exe_d::Vec4ExeD, 0x10);
DECOMP_SIZE_ASSERT(exe_d::S48_00461660, 0x30);
DECOMP_SIZE_ASSERT(exe_d::S48_004616c0, 0x30);
DECOMP_OFFSET_ASSERT(exe_d::RbTree46, m_myhead, 0x18);
DECOMP_OFFSET_ASSERT(exe_d::RbNode15a, m_left, 0x00);
DECOMP_OFFSET_ASSERT(exe_d::RbNode15a, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(exe_d::RbNode15a, m_right, 0x08);
DECOMP_OFFSET_ASSERT(exe_d::RbNode15a, m_isNil, 0x15);
DECOMP_OFFSET_ASSERT(exe_d::RbNode15b, m_isNil, 0x15);
DECOMP_OFFSET_ASSERT(exe_d::RbNode15c, m_isNil, 0x15);
DECOMP_OFFSET_ASSERT(exe_d::RbNode15d, m_isNil, 0x15);
DECOMP_OFFSET_ASSERT(exe_d::RbNode15e, m_isNil, 0x15);
DECOMP_OFFSET_ASSERT(exe_d::RbNode0f, m_isNil, 0x0f);
DECOMP_OFFSET_ASSERT(exe_d::RbNode11g, m_isNil, 0x11);
DECOMP_OFFSET_ASSERT(exe_d::RbNode1dh, m_isNil, 0x1d);
