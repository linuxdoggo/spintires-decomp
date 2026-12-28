#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x004a0000..0x004bffff (unit exe/exe_f).
// The exe has no .reloc section: data references are pinned with explicit
// `// RELOC:` DIR32 annotations on the C++ extern globals below.
// ---------------------------------------------------------------------------

extern "C" {
// Global pool/vector headers referenced by the 0x004a/0x004b leaves (VA in comment).
extern void* g_exe_f_00CCC4D8;   // 0x00ccc4d8
extern double g_exe_f_00C56D58; // 0x00c56d58 (.rdata double, value 0.0)
extern s32 g_exe_f_00CCE5E0;    // 0x00cce5e0
extern s32 g_exe_f_00CCE5E4;    // 0x00cce5e4
extern s32 g_exe_f_00CCE5E8;    // 0x00cce5e8
extern s32 g_exe_f_00CCE620;    // 0x00cce620
extern s32 g_exe_f_00CCE624;    // 0x00cce624
extern s32 g_exe_f_00CCE628;    // 0x00cce628
extern s32 g_exe_f_00CCE638;    // 0x00cce638
extern s32 g_exe_f_00CCE63C;    // 0x00cce63c
extern s32 g_exe_f_00CCE650;    // 0x00cce650
extern s32 g_exe_f_00CCE654;    // 0x00cce654
extern s32 g_exe_f_00CCE658;    // 0x00cce658
extern s32 g_exe_f_00CCE69C;    // 0x00cce69c
extern s32 g_exe_f_00CCE6A0;    // 0x00cce6a0
extern s32 g_exe_f_00CCE6A4;    // 0x00cce6a4
extern s32 g_exe_f_00CCEFA8;    // 0x00ccefa8
// Pool globals released by the cleanup wrappers (0x004a7bb0 family).
extern void* g_exe_f_00CCE5D4;  // 0x00cce5d4
extern void* g_exe_f_00CCE614;  // 0x00cce614
extern void* g_exe_f_00CCE644;  // 0x00cce644
extern void* g_exe_f_00CCE690;  // 0x00cce690
// Vtable addresses stored by the initialisers (0x004a6450 family).
extern u32 g_exe_f_00BECE58;    // 0x00bece58
extern u32 g_exe_f_00BF5F2C;    // 0x00bf5f2c
}

namespace exe_f {

// dword zero-compare at +0x1c (verified 0x004a1680 / 0x004a26e0).
struct Flag1C {
    u32 m_pad[7];
    u32 m_1c;    // +0x1c
};

// dword nonzero-compare at +0x64 (verified 0x004bf010).
struct Flag64 {
    u32 m_pad[0x19];
    u32 m_64;    // +0x64
};

// dword nonzero-compare at +0x68 (verified 0x004a6410).
struct Flag68 {
    u32 m_pad[0x1a];
    u32 m_68;    // +0x68
};

// begin/end pair at +0x0c/+0x10 (verified 0x004a6cb0, 0x004a7ae0, 0x004b1a50,
// 0x004b1cc0, 0x004b1ed0, 0x004b3f20, 0x004b1ee0, 0x004bf970, 0x004bfae0,
// 0x004bfbb0).
struct Span {
    u32 m_pad[3];
    s32 m_beg;   // +0x0c
    s32 m_end;   // +0x10
};

// pool begin/end pair at +0x0c/+0x14 (verified 0x004a1e90, 0x004a8ba0,
// 0x004adad0, 0x004b2be0, 0x004b2db0, 0x004b3170, 0x004b3340, 0x004b3530,
// 0x004b3fe0, 0x004b8620, 0x004b8870, 0x004b8980, 0x004b8a80, 0x004bcbc0).
struct Pool {
    u32 m_pad0[3];
    s32 m_beg;    // +0x0c
    u32 m_pad10;  // +0x10
    s32 m_end;    // +0x14
};

// 3-float source vector (verified 0x004a6360 / 0x004a6380).
struct VecF3 {
    float m_x;   // +0x00
    float m_y;   // +0x04
    float m_z;   // +0x08
};

// 4-dword source block (verified 0x004bed30).
struct Quad32 {
    u32 m_a[4];  // +0x00
};

// RB-tree-like node: left +0, parent +4, right +8, isNil +0x45 (verified
// 0x004a4060 / 0x004a40b0 / 0x004abe50 / 0x004abeb0).
struct Node45 {
    Node45* m_left;    // +0x00
    Node45* m_parent;  // +0x04
    Node45* m_right;   // +0x08
    u8 m_pad[0x39];    // +0x0c..0x44
    u8 m_isNil;        // +0x45
};

// tree head holder at +0x18 (verified 0x004a4060 family).
struct Tree45 {
    u8 m_pad[0x18];
    Node45* m_head;    // +0x18
};

// rotation owner A (verified 0x004a4060).
struct S_004a4060 {
    S_004a4060* m_left;    // +0x00
    S_004a4060* m_parent;  // +0x04
    S_004a4060* m_right;   // +0x08
    u8 m_pad[0x39];        // +0x0c..0x44
    u8 m_isNil;            // +0x45
    void lrot(Tree45* tree);
};

// rotation owner B (verified 0x004a40b0).
struct S_004a40b0 {
    S_004a40b0* m_left;    // +0x00
    S_004a40b0* m_parent;  // +0x04
    S_004a40b0* m_right;   // +0x08
    u8 m_pad[0x39];        // +0x0c..0x44
    u8 m_isNil;            // +0x45
    void rrot(Tree45* tree);
};

// rotation owner C (verified 0x004abe50).
struct S_004abe50 {
    S_004abe50* m_left;    // +0x00
    S_004abe50* m_parent;  // +0x04
    S_004abe50* m_right;   // +0x08
    u8 m_pad[0x39];        // +0x0c..0x44
    u8 m_isNil;            // +0x45
    void lrot(Tree45* tree);
};

// rotation owner D (verified 0x004abeb0).
struct S_004abeb0 {
    S_004abeb0* m_left;    // +0x00
    S_004abeb0* m_parent;  // +0x04
    S_004abeb0* m_right;   // +0x08
    u8 m_pad[0x39];        // +0x0c..0x44
    u8 m_isNil;            // +0x45
    void rrot(Tree45* tree);
};

// float triple copy into +0x00 (verified 0x004a6360).
struct S_004a6360 {
    float m_x;   // +0x00
    float m_y;   // +0x04
    float m_z;   // +0x08
    void set3(const VecF3* src);
};

// float triple copy + w=0 into +0x00 (verified 0x004a6380).
struct S_004a6380 {
    float m_x;   // +0x00
    float m_y;   // +0x04
    float m_z;   // +0x08
    float m_w;   // +0x0c
    void set3(const VecF3* src);
};

// u32 store at +0x08 (verified 0x004a6460 / 0x004a64e0).
struct S_004a6460 {
    u32 m_pad[2];
    u32 m_8;     // +0x08
    void set(u32 v);
};
struct S_004a64e0 {
    u32 m_pad[2];
    u32 m_8;     // +0x08
    void set(u32 v);
};

// u32 store at +0x1c (verified 0x004a65b0).
struct S_004a65b0 {
    u32 m_pad[7];
    u32 m_1c;    // +0x1c
    void set(u32 v);
};

// 4-word init at +0x00/+0x04/+0x08/+0x0c (verified 0x004a6470).
struct S_004a6470 {
    u32 m_f0;    // +0x00
    u32 m_f4;    // +0x04
    u32 m_f8;    // +0x08
    u32 m_fc;    // +0x0c
    S_004a6470* init(u32 a, u32 b);
};

// byte-pattern init (verified 0x004a64b0).
struct S_004a64b0 {
    u32 m_f0;    // +0x00
    u8 m_f4;     // +0x04
    u8 m_f5;     // +0x05
    u8 m_f6;     // +0x06
    u8 m_f7;     // +0x07
    u32 m_f8;    // +0x08
    S_004a64b0* init(u8 v);
};

// 16-byte copy to +0x30 (verified 0x004bed30).
struct S_004bed30 {
    u32 m_pad[0xc];
    u32 m_v[4];  // +0x30
    void copy4(const Quad32* src);
};

// 2D stride-0x68 accessor (verified 0x004bf5a0 / 0x004bf5c0).
struct S_004bf5a0 {
    u8* m_base;  // +0x00
    s32 m_w;     // +0x04
    void* at(int x, int y);
};
struct S_004bf5c0 {
    u8* m_base;  // +0x00
    s32 m_w;     // +0x04
    void* at(int x, int y);
};

// scalar * vec4 into +0x00 (verified 0x004beca0).
struct S_004beca0 {
    float m_x;   // +0x00
    float m_y;   // +0x04
    float m_z;   // +0x08
    float m_w;   // +0x0c
    void scale(const float* s, const float* v);
};

// dword-pair clear loop over +0x00..+0x3c and +0x40..+0x7c (verified 0x004bee20).
struct S_004bee20 {
    u32 m_a[0x20];
    S_004bee20* clear();
};

// dword reset at +0x00 plus return this (verified 0x004a6490).
struct S_004a6490 {
    u32 m_0;     // +0x00
};

// project helper: axis cross (p - pos) + origin (verified 0x004b0560).
struct S_004b0560 {
    u8 m_pad0[0x60];
    float m_pos[3];     // +0x60
    u8 m_pad6c[0x64];   // +0x6c..0xcf
    float m_origin[4];  // +0xd0
    float m_axis[3];    // +0xe0
    void project(const float* p, float* out);
};

// project helper: axis cross (p - pos) + origin (verified 0x004b0700).
struct S_004b0700 {
    u8 m_pad0[0x140];
    float m_pos[3];     // +0x140
    u8 m_pad14c[0x64];  // +0x14c..0x1af
    float m_origin[4];  // +0x1b0
    float m_axis[3];    // +0x1c0
    void project(const float* p, float* out);
};

// float getter at +0x10 (verified 0x004a67b0).
struct S_004a67b0 {
    u8 m_pad[0x10];
    float m_10;    // +0x10
    float get();
};

// dword getter at +0x0c (verified 0x004b0530).
struct S_004b0530 {
    u8 m_pad[0x0c];
    s32 m_c;       // +0x0c
    s32 get();
};

// pointer getter at +0x60 (verified 0x004b0550).
struct S_004b0550 {
    u8 m_pad[0x60];
    u8 m_60;       // +0x60
    u8* at60();
};

// vtable store at +0x00 (verified 0x004a6450 / 0x004a65c0 / 0x004a6750 / 0x004a6600).
struct S_set0 {
    u32 m_0;       // +0x00
};

// pointer getter at +0x140 (verified 0x004b06f0).
struct S_004b06f0 {
    u8 m_pad[0x140];
    u8 m_140;      // +0x140
};

} // namespace exe_f

DECOMP_OFFSET_ASSERT(exe_f::Flag1C, m_1c, 0x1c);
DECOMP_OFFSET_ASSERT(exe_f::Flag64, m_64, 0x64);
DECOMP_OFFSET_ASSERT(exe_f::Flag68, m_68, 0x68);
DECOMP_OFFSET_ASSERT(exe_f::Span, m_beg, 0x0c);
DECOMP_OFFSET_ASSERT(exe_f::Span, m_end, 0x10);
DECOMP_OFFSET_ASSERT(exe_f::Pool, m_beg, 0x0c);
DECOMP_OFFSET_ASSERT(exe_f::Pool, m_end, 0x14);
DECOMP_OFFSET_ASSERT(exe_f::VecF3, m_x, 0x00);
DECOMP_OFFSET_ASSERT(exe_f::VecF3, m_y, 0x04);
DECOMP_OFFSET_ASSERT(exe_f::VecF3, m_z, 0x08);
DECOMP_SIZE_ASSERT(exe_f::VecF3, 0x0c);
DECOMP_SIZE_ASSERT(exe_f::Quad32, 0x10);
DECOMP_OFFSET_ASSERT(exe_f::Node45, m_left, 0x00);
DECOMP_OFFSET_ASSERT(exe_f::Node45, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(exe_f::Node45, m_right, 0x08);
DECOMP_OFFSET_ASSERT(exe_f::Node45, m_isNil, 0x45);
DECOMP_OFFSET_ASSERT(exe_f::Tree45, m_head, 0x18);
DECOMP_OFFSET_ASSERT(exe_f::S_004a4060, m_right, 0x08);
DECOMP_OFFSET_ASSERT(exe_f::S_004a4060, m_isNil, 0x45);
DECOMP_OFFSET_ASSERT(exe_f::S_004a40b0, m_left, 0x00);
DECOMP_OFFSET_ASSERT(exe_f::S_004a40b0, m_isNil, 0x45);
DECOMP_OFFSET_ASSERT(exe_f::S_004abe50, m_right, 0x08);
DECOMP_OFFSET_ASSERT(exe_f::S_004abe50, m_isNil, 0x45);
DECOMP_OFFSET_ASSERT(exe_f::S_004abeb0, m_left, 0x00);
DECOMP_OFFSET_ASSERT(exe_f::S_004abeb0, m_isNil, 0x45);
DECOMP_OFFSET_ASSERT(exe_f::S_004a6360, m_x, 0x00);
DECOMP_OFFSET_ASSERT(exe_f::S_004a6360, m_z, 0x08);
DECOMP_SIZE_ASSERT(exe_f::S_004a6360, 0x0c);
DECOMP_OFFSET_ASSERT(exe_f::S_004a6380, m_w, 0x0c);
DECOMP_SIZE_ASSERT(exe_f::S_004a6380, 0x10);
DECOMP_OFFSET_ASSERT(exe_f::S_004a6460, m_8, 0x08);
DECOMP_OFFSET_ASSERT(exe_f::S_004a64e0, m_8, 0x08);
DECOMP_OFFSET_ASSERT(exe_f::S_004a65b0, m_1c, 0x1c);
DECOMP_OFFSET_ASSERT(exe_f::S_004a6470, m_f4, 0x04);
DECOMP_OFFSET_ASSERT(exe_f::S_004a6470, m_fc, 0x0c);
DECOMP_SIZE_ASSERT(exe_f::S_004a6470, 0x10);
DECOMP_OFFSET_ASSERT(exe_f::S_004a64b0, m_f5, 0x05);
DECOMP_OFFSET_ASSERT(exe_f::S_004a64b0, m_f6, 0x06);
DECOMP_OFFSET_ASSERT(exe_f::S_004a64b0, m_f8, 0x08);
DECOMP_SIZE_ASSERT(exe_f::S_004a64b0, 0x0c);
DECOMP_OFFSET_ASSERT(exe_f::S_004bed30, m_v, 0x30);
DECOMP_OFFSET_ASSERT(exe_f::S_004bf5a0, m_w, 0x04);
DECOMP_OFFSET_ASSERT(exe_f::S_004bf5c0, m_w, 0x04);
DECOMP_SIZE_ASSERT(exe_f::S_004bf5a0, 0x08);
DECOMP_SIZE_ASSERT(exe_f::S_004bf5c0, 0x08);
DECOMP_OFFSET_ASSERT(exe_f::S_004beca0, m_w, 0x0c);
DECOMP_SIZE_ASSERT(exe_f::S_004beca0, 0x10);
DECOMP_SIZE_ASSERT(exe_f::S_004bee20, 0x80);
DECOMP_SIZE_ASSERT(exe_f::S_004a6490, 0x04);
DECOMP_OFFSET_ASSERT(exe_f::S_004b0560, m_pos, 0x60);
DECOMP_OFFSET_ASSERT(exe_f::S_004b0560, m_origin, 0xd0);
DECOMP_OFFSET_ASSERT(exe_f::S_004b0560, m_axis, 0xe0);
DECOMP_OFFSET_ASSERT(exe_f::S_004b0700, m_pos, 0x140);
DECOMP_OFFSET_ASSERT(exe_f::S_004b0700, m_origin, 0x1b0);
DECOMP_OFFSET_ASSERT(exe_f::S_004b0700, m_axis, 0x1c0);
DECOMP_OFFSET_ASSERT(exe_f::S_004a67b0, m_10, 0x10);
DECOMP_OFFSET_ASSERT(exe_f::S_004b0530, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(exe_f::S_004b0550, m_60, 0x60);
DECOMP_SIZE_ASSERT(exe_f::S_set0, 0x04);
DECOMP_OFFSET_ASSERT(exe_f::S_004b06f0, m_140, 0x140);
