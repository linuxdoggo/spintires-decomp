#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// exe/exe_b: SpinTires.exe clean standard-ABI leaves in VA 0x00420000..0x0043ffff.
//
// The exe has no PE .reloc section, so every global data reference is pinned
// with an explicit `// RELOC: <off> DIR32 <symbol>` annotation in the .cpp.
//
// The bulk of this VA range is /GL+/LTCG custom-register helpers (inputs in
// EAX/ECX/EDX/ESI with cdecl `ret` cleanup, sret through EAX); those are not
// expressible as a standard C++ ABI and are documented as blocked in the .cpp.
// The functions below all use verified real ABIs (__thiscall, __fastcall,
// __cdecl).
// ---------------------------------------------------------------------------

namespace exe_b {

// ---------------------------------------------------------------------------
// std::_Tree-style rotate pairs. Node layout: left +0x00, parent +0x04,
// right +0x08, isNil byte at a type-specific offset. Head node of the tree
// lives at tree->+0x18 (arg-passed trees) or in a global head pointer.
// ---------------------------------------------------------------------------

struct TreeA15;

struct NodeA15 {
    NodeA15* m_left;     // +0x00
    NodeA15* m_parent;   // +0x04
    NodeA15* m_right;    // +0x08
    u8 m_pad0C[0x09];    // +0x0C..+0x14
    u8 m_isNil;          // +0x15
    u8 m_pad16[0x02];    // +0x16..+0x17

    void lrotate(TreeA15* tree);
    void rrotate(TreeA15* tree);
};
DECOMP_OFFSET_ASSERT(NodeA15, m_left, 0x00);
DECOMP_OFFSET_ASSERT(NodeA15, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(NodeA15, m_right, 0x08);
DECOMP_OFFSET_ASSERT(NodeA15, m_isNil, 0x15);

struct TreeA15 {
    u8 m_pad00[0x18];    // +0x00..+0x17
    NodeA15* m_myhead;   // +0x18
};
DECOMP_OFFSET_ASSERT(TreeA15, m_myhead, 0x18);

struct TreeB15;

struct NodeB15 {
    NodeB15* m_left;     // +0x00
    NodeB15* m_parent;   // +0x04
    NodeB15* m_right;    // +0x08
    u8 m_pad0C[0x09];    // +0x0C..+0x14
    u8 m_isNil;          // +0x15
    u8 m_pad16[0x02];    // +0x16..+0x17

    void lrotate(TreeB15* tree);
    void rrotate(TreeB15* tree);
};
DECOMP_OFFSET_ASSERT(NodeB15, m_left, 0x00);
DECOMP_OFFSET_ASSERT(NodeB15, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(NodeB15, m_right, 0x08);
DECOMP_OFFSET_ASSERT(NodeB15, m_isNil, 0x15);

struct TreeB15 {
    u8 m_pad00[0x18];    // +0x00..+0x17
    NodeB15* m_myhead;   // +0x18
};
DECOMP_OFFSET_ASSERT(TreeB15, m_myhead, 0x18);

struct TreeC2d;

struct NodeC2d {
    NodeC2d* m_left;     // +0x00
    NodeC2d* m_parent;   // +0x04
    NodeC2d* m_right;    // +0x08
    u8 m_pad0C[0x21];    // +0x0C..+0x2C
    u8 m_isNil;          // +0x2D
    u8 m_pad2E[0x02];    // +0x2E..+0x2F

    void lrotate(TreeC2d* tree);
    void rrotate(TreeC2d* tree);
};
DECOMP_OFFSET_ASSERT(NodeC2d, m_left, 0x00);
DECOMP_OFFSET_ASSERT(NodeC2d, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(NodeC2d, m_right, 0x08);
DECOMP_OFFSET_ASSERT(NodeC2d, m_isNil, 0x2D);

struct TreeC2d {
    u8 m_pad00[0x18];    // +0x00..+0x17
    NodeC2d* m_myhead;   // +0x18
};
DECOMP_OFFSET_ASSERT(TreeC2d, m_myhead, 0x18);

// Global-head variants (head pointer in exe .data; no tree argument).

struct NodeD29 {
    NodeD29* m_left;     // +0x00
    NodeD29* m_parent;   // +0x04
    NodeD29* m_right;    // +0x08
    u8 m_pad0C[0x1D];    // +0x0C..+0x28
    u8 m_isNil;          // +0x29
    u8 m_pad2A[0x02];    // +0x2A..+0x2B

    void lrotate();
    void rrotate();
};
DECOMP_OFFSET_ASSERT(NodeD29, m_left, 0x00);
DECOMP_OFFSET_ASSERT(NodeD29, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(NodeD29, m_right, 0x08);
DECOMP_OFFSET_ASSERT(NodeD29, m_isNil, 0x29);

struct NodeE29 {
    NodeE29* m_left;     // +0x00
    NodeE29* m_parent;   // +0x04
    NodeE29* m_right;    // +0x08
    u8 m_pad0C[0x1D];    // +0x0C..+0x28
    u8 m_isNil;          // +0x29
    u8 m_pad2A[0x02];    // +0x2A..+0x2B

    void lrotate();
    void rrotate();
};
DECOMP_OFFSET_ASSERT(NodeE29, m_left, 0x00);
DECOMP_OFFSET_ASSERT(NodeE29, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(NodeE29, m_right, 0x08);
DECOMP_OFFSET_ASSERT(NodeE29, m_isNil, 0x29);

struct NodeF31 {
    NodeF31* m_left;     // +0x00
    NodeF31* m_parent;   // +0x04
    NodeF31* m_right;    // +0x08
    u8 m_pad0C[0x25];    // +0x0C..+0x30
    u8 m_isNil;          // +0x31
    u8 m_pad32[0x02];    // +0x32..+0x33

    void lrotate();
    void rrotate();
};
DECOMP_OFFSET_ASSERT(NodeF31, m_left, 0x00);
DECOMP_OFFSET_ASSERT(NodeF31, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(NodeF31, m_right, 0x08);
DECOMP_OFFSET_ASSERT(NodeF31, m_isNil, 0x31);

struct NodeG11 {
    NodeG11* m_left;     // +0x00
    NodeG11* m_parent;   // +0x04
    NodeG11* m_right;    // +0x08
    u8 m_pad0C[0x05];    // +0x0C..+0x10
    u8 m_isNil;          // +0x11
    u8 m_pad12[0x02];    // +0x12..+0x13

    void lrotate();
    void rrotate();
};
DECOMP_OFFSET_ASSERT(NodeG11, m_left, 0x00);
DECOMP_OFFSET_ASSERT(NodeG11, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(NodeG11, m_right, 0x08);
DECOMP_OFFSET_ASSERT(NodeG11, m_isNil, 0x11);

// ---------------------------------------------------------------------------
// Container accessors. begin/end byte pointers at +0x0C/+0x10 (vector-like
// layout with 0x0C bytes of leading state). size() counts elements of
// 4/8/32/64/128 bytes; empty() masks the byte delta to the element
// granularity and compares against zero.
// ---------------------------------------------------------------------------

#define EXE_B_VEC_STRUCT(name)                            \
    struct name {                                          \
        u8 m_pad00[0x0C];    /* +0x00..+0x0B */            \
        u8* m_begin;         /* +0x0C */                   \
        u8* m_end;           /* +0x10 */                   \
                                                           \
        int size() const;                                   \
    };                                                     \
    DECOMP_OFFSET_ASSERT(name, m_begin, 0x0C);             \
    DECOMP_OFFSET_ASSERT(name, m_end, 0x10)

EXE_B_VEC_STRUCT(VecQ4a); // (end-begin)>>2
EXE_B_VEC_STRUCT(VecQ4b);
EXE_B_VEC_STRUCT(VecQ4c);
EXE_B_VEC_STRUCT(VecQ4d);
EXE_B_VEC_STRUCT(VecQ4e);
EXE_B_VEC_STRUCT(VecQ4f);
EXE_B_VEC_STRUCT(VecQ8a); // (end-begin)>>3
EXE_B_VEC_STRUCT(VecQ8b);
EXE_B_VEC_STRUCT(VecQ8c);
EXE_B_VEC_STRUCT(VecQ8d);
EXE_B_VEC_STRUCT(VecQ32); // (end-begin)>>5
EXE_B_VEC_STRUCT(VecQ64); // (end-begin)>>6
EXE_B_VEC_STRUCT(VecQ128); // (end-begin)>>7
#undef EXE_B_VEC_STRUCT

#define EXE_B_VEC_EMPTY_STRUCT(name)                      \
    struct name {                                          \
        u8 m_pad00[0x0C];    /* +0x00..+0x0B */            \
        u8* m_begin;         /* +0x0C */                   \
        u8* m_end;           /* +0x10 */                   \
                                                           \
        bool empty() const;                                \
    };                                                     \
    DECOMP_OFFSET_ASSERT(name, m_begin, 0x0C);             \
    DECOMP_OFFSET_ASSERT(name, m_end, 0x10)

EXE_B_VEC_EMPTY_STRUCT(VecE4a); // ((end-begin)&~3)==0
EXE_B_VEC_EMPTY_STRUCT(VecE4b);
EXE_B_VEC_EMPTY_STRUCT(VecE4c);
EXE_B_VEC_EMPTY_STRUCT(VecE8a); // ((end-begin)&~7)==0
EXE_B_VEC_EMPTY_STRUCT(VecE8b);
#undef EXE_B_VEC_EMPTY_STRUCT

// ((end-begin)&~3)!=0 with begin/end at +0x490/+0x494.
struct VecN4 {
    u8 m_pad00[0x490];    // +0x000..+0x48F
    u8* m_begin;         // +0x490
    u8* m_end;           // +0x494

    bool not_empty() const;
};
DECOMP_OFFSET_ASSERT(VecN4, m_begin, 0x490);
DECOMP_OFFSET_ASSERT(VecN4, m_end, 0x494);

// Single-pointer container: field +0x00 compared against null.
struct PtrCk {
    void* m_ptr;         // +0x00

    bool is_null() const;
};
DECOMP_OFFSET_ASSERT(PtrCk, m_ptr, 0x00);
DECOMP_SIZE_ASSERT(PtrCk, 0x04);

// Inline u32 array at offset 0; returns &m_arr[i].
struct Arr4 {
    u32 m_arr[1];        // +0x00

    u32* at(int i);
};
DECOMP_OFFSET_ASSERT(Arr4, m_arr, 0x00);

// Byte-range counters: begin count at +0x0C, end count at +0x14;
// returns (end-begin)/N guarded on begin != 0.
#define EXE_B_DIV_STRUCT(name)                            \
    struct name {                                          \
        u8 m_pad00[0x0C];    /* +0x00..+0x0B */            \
        int m_begin;         /* +0x0C */                   \
        u8 m_pad10[0x04];    /* +0x10..+0x13 */            \
        int m_end;           /* +0x14 */                   \
                                                           \
        int count() const;                                 \
    };                                                     \
    DECOMP_OFFSET_ASSERT(name, m_begin, 0x0C);             \
    DECOMP_OFFSET_ASSERT(name, m_end, 0x14)

EXE_B_DIV_STRUCT(DivA); // /28
EXE_B_DIV_STRUCT(DivB); // /72
EXE_B_DIV_STRUCT(DivC); // /196
EXE_B_DIV_STRUCT(DivD); // /152
#undef EXE_B_DIV_STRUCT

// ---------------------------------------------------------------------------
// 0x00431370: bitfield clear. Unit at +0x04 holds three bitfields
// (a:20 / b:4 / c:8 from bit 0); dword at +0x00 cleared afterwards.
// ---------------------------------------------------------------------------

// Bitfield clear; returns the record (target keeps `this` in EAX throughout
// and reuses ECX for the 0xFFFF constant).
struct FlagsA {
    u32 m_x;             // +0x00
    unsigned m_a : 20;   // +0x04 bits 0..19
    unsigned m_b : 4;    // +0x04 bits 20..23
    unsigned m_c : 8;    // +0x04 bits 24..31

    FlagsA* clear();
};
DECOMP_OFFSET_ASSERT(FlagsA, m_x, 0x00);
DECOMP_SIZE_ASSERT(FlagsA, 0x08);

// ---------------------------------------------------------------------------
// 0x00439e70: 8-byte record reset (u16 at +0, byte at +2, u16s at +4/+6).
// ---------------------------------------------------------------------------

struct SRec {
    u16 m_w0;            // +0x00
    u8 m_b2;             // +0x02
    u8 m_pad3;           // +0x03
    u16 m_w4;            // +0x04
    u16 m_w6;            // +0x06

    SRec* reset();
};
DECOMP_OFFSET_ASSERT(SRec, m_w0, 0x00);
DECOMP_OFFSET_ASSERT(SRec, m_b2, 0x02);
DECOMP_OFFSET_ASSERT(SRec, m_w4, 0x04);
DECOMP_OFFSET_ASSERT(SRec, m_w6, 0x06);
DECOMP_SIZE_ASSERT(SRec, 0x08);

// ---------------------------------------------------------------------------
// 0x0043cc40: 0x58-byte grid cell addressing (m_arr at +0, stride count +4).
// ---------------------------------------------------------------------------

struct GridCell {
    u8* m_arr;           // +0x00
    int m_f4;            // +0x04

    u8* cell(int a, int b) const;
};
DECOMP_OFFSET_ASSERT(GridCell, m_arr, 0x00);
DECOMP_OFFSET_ASSERT(GridCell, m_f4, 0x04);
DECOMP_SIZE_ASSERT(GridCell, 0x08);

// ---------------------------------------------------------------------------
// 0x0042fd10 / 0x0042fc20: scale fields at +0xFC/+0x100, active flag +0x1C0.
// ---------------------------------------------------------------------------

struct ScaleA {
    u8 m_pad00[0xFC];    // +0x000..+0x0FB
    float m_fc;         // +0x0FC
    float m_scale;       // +0x100
    u8 m_pad104[0xBC];   // +0x104..+0x1BF
    u32 m_flag;         // +0x1C0

    bool is_active() const;
    void set_scale(float x);
};
DECOMP_OFFSET_ASSERT(ScaleA, m_fc, 0x0FC);
DECOMP_OFFSET_ASSERT(ScaleA, m_scale, 0x100);
DECOMP_OFFSET_ASSERT(ScaleA, m_flag, 0x1C0);

// 0x0042f880: 64-bit value returned in EAX:EDX from a thiscall getter.
struct PairHolder {
    unsigned __int64 m_v; // +0x00

    unsigned __int64 get();
};
DECOMP_OFFSET_ASSERT(PairHolder, m_v, 0x00);
DECOMP_SIZE_ASSERT(PairHolder, 0x08);

// 0x00439dc0: fastcall rectangle hit test (x in ECX, y in EDX, box on stack).
struct Box4 {
    int m_x0;            // +0x00
    int m_x1;            // +0x04
    int m_y0;            // +0x08
    int m_y1;            // +0x0C
};
DECOMP_OFFSET_ASSERT(Box4, m_x0, 0x00);
DECOMP_OFFSET_ASSERT(Box4, m_x1, 0x04);
DECOMP_OFFSET_ASSERT(Box4, m_y0, 0x08);
DECOMP_OFFSET_ASSERT(Box4, m_y1, 0x0C);
DECOMP_SIZE_ASSERT(Box4, 0x10);

} // namespace exe_b
