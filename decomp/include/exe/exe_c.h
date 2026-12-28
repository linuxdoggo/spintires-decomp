#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// exe/exe_c unit — SpinTires.exe 0x00440000..0x0045ffff clean ABI leaves.
// All functions here are frame-pointer-less (/O2 default).
// ---------------------------------------------------------------------------

namespace exe_c {

// ===========================================================================
// RB-tree rotate helpers (16 functions).
// Node layout: left@+0x00, parent@+0x04, right@+0x08, isNil@+varies.
// Tree layout: head pointer@+0x18; head->parent@+0x04 is the root.
// Lrotate lifts this->right; Rrotate lifts this->left.
// ===========================================================================

struct Tree11;
struct Node11 {
    Node11* m_left;    // +0x00
    Node11* m_parent;  // +0x04
    Node11* m_right;   // +0x08
    u8 m_pad0C[0x05];  // +0x0C..+0x10
    u8 m_isNil;        // +0x11
    u8 m_pad12[0x02];  // +0x12..+0x13

    void Lrotate(Tree11* tree);
    void Rrotate(Tree11* tree);
};
DECOMP_OFFSET_ASSERT(Node11, m_left, 0x00);
DECOMP_OFFSET_ASSERT(Node11, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(Node11, m_right, 0x08);
DECOMP_OFFSET_ASSERT(Node11, m_isNil, 0x11);

struct Tree11 {
    u8 m_pad00[0x18];  // +0x00..+0x17
    Node11* m_head;    // +0x18
};
DECOMP_OFFSET_ASSERT(Tree11, m_head, 0x18);

struct Tree21;
struct Node21 {
    Node21* m_left;    // +0x00
    Node21* m_parent;  // +0x04
    Node21* m_right;    // +0x08
    u8 m_pad0C[0x15];  // +0x0C..+0x20
    u8 m_isNil;        // +0x21
    u8 m_pad22[0x02];  // +0x22..+0x24

    void Lrotate(Tree21* tree);
    void Rrotate(Tree21* tree);
};
DECOMP_OFFSET_ASSERT(Node21, m_left, 0x00);
DECOMP_OFFSET_ASSERT(Node21, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(Node21, m_right, 0x08);
DECOMP_OFFSET_ASSERT(Node21, m_isNil, 0x21);

struct Tree21 {
    u8 m_pad00[0x18];
    Node21* m_head;
};
DECOMP_OFFSET_ASSERT(Tree21, m_head, 0x18);

struct Tree29;
struct Node29 {
    Node29* m_left;    // +0x00
    Node29* m_parent;  // +0x04
    Node29* m_right;   // +0x08
    u8 m_pad0C[0x1D];  // +0x0C..+0x28
    u8 m_isNil;        // +0x29
    u8 m_pad2A[0x02];  // +0x2A..+0x2C

    void Lrotate(Tree29* tree);
    void Rrotate(Tree29* tree);
};
DECOMP_OFFSET_ASSERT(Node29, m_left, 0x00);
DECOMP_OFFSET_ASSERT(Node29, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(Node29, m_right, 0x08);
DECOMP_OFFSET_ASSERT(Node29, m_isNil, 0x29);

struct Tree29 {
    u8 m_pad00[0x18];
    Node29* m_head;
};
DECOMP_OFFSET_ASSERT(Tree29, m_head, 0x18);

struct Tree439;
struct Node439 {
    Node439* m_left;    // +0x00
    Node439* m_parent;  // +0x04
    Node439* m_right;   // +0x08
    u8 m_pad0C[0x42D];  // +0x0C..+0x438
    u8 m_isNil;         // +0x439
    u8 m_pad43A[0x02];  // +0x43A..+0x43B

    void Lrotate(Tree439* tree);
    void Rrotate(Tree439* tree);
};
DECOMP_OFFSET_ASSERT(Node439, m_left, 0x00);
DECOMP_OFFSET_ASSERT(Node439, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(Node439, m_right, 0x08);
DECOMP_OFFSET_ASSERT(Node439, m_isNil, 0x439);

struct Tree439 {
    u8 m_pad00[0x18];
    Node439* m_head;
};
DECOMP_OFFSET_ASSERT(Tree439, m_head, 0x18);

struct Tree459;
struct Node459 {
    Node459* m_left;    // +0x00
    Node459* m_parent;  // +0x04
    Node459* m_right;   // +0x08
    u8 m_pad0C[0x44D];  // +0x0C..+0x458
    u8 m_isNil;         // +0x459
    u8 m_pad45A[0x02];  // +0x45A..+0x45B

    void Lrotate(Tree459* tree);
    void Rrotate(Tree459* tree);
};
DECOMP_OFFSET_ASSERT(Node459, m_left, 0x00);
DECOMP_OFFSET_ASSERT(Node459, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(Node459, m_right, 0x08);
DECOMP_OFFSET_ASSERT(Node459, m_isNil, 0x459);

struct Tree459 {
    u8 m_pad00[0x18];
    Node459* m_head;
};
DECOMP_OFFSET_ASSERT(Tree459, m_head, 0x18);

struct Tree471;
struct Node471 {
    Node471* m_left;    // +0x00
    Node471* m_parent;  // +0x04
    Node471* m_right;   // +0x08
    u8 m_pad0C[0x465];  // +0x0C..+0x470
    u8 m_isNil;         // +0x471
    u8 m_pad472[0x02];  // +0x472..+0x473

    void Lrotate(Tree471* tree);
    void Rrotate(Tree471* tree);
};
DECOMP_OFFSET_ASSERT(Node471, m_left, 0x00);
DECOMP_OFFSET_ASSERT(Node471, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(Node471, m_right, 0x08);
DECOMP_OFFSET_ASSERT(Node471, m_isNil, 0x471);

struct Tree471 {
    u8 m_pad00[0x18];
    Node471* m_head;
};
DECOMP_OFFSET_ASSERT(Tree471, m_head, 0x18);

struct Tree479;
struct Node479 {
    Node479* m_left;    // +0x00
    Node479* m_parent;  // +0x04
    Node479* m_right;   // +0x08
    u8 m_pad0C[0x46D];  // +0x0C..+0x478
    u8 m_isNil;         // +0x479
    u8 m_pad47A[0x02];  // +0x47A..+0x47B

    void Lrotate(Tree479* tree);
    void Rrotate(Tree479* tree);
};
DECOMP_OFFSET_ASSERT(Node479, m_left, 0x00);
DECOMP_OFFSET_ASSERT(Node479, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(Node479, m_right, 0x08);
DECOMP_OFFSET_ASSERT(Node479, m_isNil, 0x479);

struct Tree479 {
    u8 m_pad00[0x18];
    Node479* m_head;
};
DECOMP_OFFSET_ASSERT(Tree479, m_head, 0x18);

struct Tree491;
struct Node491 {
    Node491* m_left;    // +0x00
    Node491* m_parent;  // +0x04
    Node491* m_right;   // +0x08
    u8 m_pad0C[0x485];  // +0x0C..+0x490
    u8 m_isNil;         // +0x491
    u8 m_pad492[0x02];  // +0x492..+0x493

    void Lrotate(Tree491* tree);
    void Rrotate(Tree491* tree);
};
DECOMP_OFFSET_ASSERT(Node491, m_left, 0x00);
DECOMP_OFFSET_ASSERT(Node491, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(Node491, m_right, 0x08);
DECOMP_OFFSET_ASSERT(Node491, m_isNil, 0x491);

struct Tree491 {
    u8 m_pad00[0x18];
    Node491* m_head;
};
DECOMP_OFFSET_ASSERT(Tree491, m_head, 0x18);

// ===========================================================================
// Guarded container-element counters (5 functions).
// begin@+0x0C, end@+0x14; if begin==0 return 0 else (end-begin)/N.
// ===========================================================================

struct Cnt28 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    s32 m_begin;       // +0x0C
    u8 m_pad10[0x04];  // +0x10..+0x13
    s32 m_end;         // +0x14

    int count();
};
DECOMP_OFFSET_ASSERT(Cnt28, m_begin, 0x0C);
DECOMP_OFFSET_ASSERT(Cnt28, m_end, 0x14);

struct Cnt52 {
    u8 m_pad00[0x0C];
    s32 m_begin;
    u8 m_pad10[0x04];
    s32 m_end;

    int count();
};
DECOMP_OFFSET_ASSERT(Cnt52, m_begin, 0x0C);
DECOMP_OFFSET_ASSERT(Cnt52, m_end, 0x14);

struct Cnt92 {
    u8 m_pad00[0x0C];
    s32 m_begin;
    u8 m_pad10[0x04];
    s32 m_end;

    int count();
};
DECOMP_OFFSET_ASSERT(Cnt92, m_begin, 0x0C);
DECOMP_OFFSET_ASSERT(Cnt92, m_end, 0x14);

struct Cnt20 {
    u8 m_pad00[0x0C];
    s32 m_begin;
    u8 m_pad10[0x04];
    s32 m_end;

    int count();
};
DECOMP_OFFSET_ASSERT(Cnt20, m_begin, 0x0C);
DECOMP_OFFSET_ASSERT(Cnt20, m_end, 0x14);

struct Cnt96 {
    u8 m_pad00[0x0C];
    s32 m_begin;
    u8 m_pad10[0x04];
    s32 m_end;

    int count();
};
DECOMP_OFFSET_ASSERT(Cnt96, m_begin, 0x0C);
DECOMP_OFFSET_ASSERT(Cnt96, m_end, 0x14);

// ===========================================================================
// Typed-pointer size getters (4 functions): (last@+0x10 - first@+0x0C) /
// sizeof(T), via pointer difference.
// ===========================================================================

struct Elem8 {
    u8 m_d[8];
};
DECOMP_SIZE_ASSERT(Elem8, 0x08);

struct Vec8 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    Elem8* m_first;     // +0x0C
    Elem8* m_last;      // +0x10

    int size();
};
DECOMP_OFFSET_ASSERT(Vec8, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Vec8, m_last, 0x10);

struct Vec4a {
    u8 m_pad00[0x0C];
    u32* m_first;
    u32* m_last;

    int size();
};
DECOMP_OFFSET_ASSERT(Vec4a, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Vec4a, m_last, 0x10);

struct Elem16 {
    u8 m_d[16];
};
DECOMP_SIZE_ASSERT(Elem16, 0x10);

struct Vec16 {
    u8 m_pad00[0x0C];
    Elem16* m_first;
    Elem16* m_last;

    int size();
};
DECOMP_OFFSET_ASSERT(Vec16, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Vec16, m_last, 0x10);

struct Vec4b {
    u8 m_pad00[0x0C];
    u32* m_first;
    u32* m_last;

    int size();
};
DECOMP_OFFSET_ASSERT(Vec4b, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Vec4b, m_last, 0x10);

// ===========================================================================
// Byte-range emptiness probes (3 functions): !((last@+0x10 - first@+0x0C) &
// mask). Raw byte pointers.
// ===========================================================================

struct RawA {
    u8 m_pad00[0x0C];
    u8* m_first;  // +0x0C
    u8* m_last;    // +0x10

    bool empty4();
};
DECOMP_OFFSET_ASSERT(RawA, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(RawA, m_last, 0x10);

struct RawB {
    u8 m_pad00[0x0C];
    u8* m_first;
    u8* m_last;

    bool empty4();
};
DECOMP_OFFSET_ASSERT(RawB, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(RawB, m_last, 0x10);

struct RawC {
    u8 m_pad00[0x0C];
    u8* m_first;
    u8* m_last;

    bool empty256();
};
DECOMP_OFFSET_ASSERT(RawC, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(RawC, m_last, 0x10);

// ===========================================================================
// Saturating decrement (1 function): m_v@+0x1C0 = max(m_v - 1, 0).
// ===========================================================================

struct Decay {
    u8 m_pad00[0x1C0];  // +0x00..+0x1BF
    s32 m_v;            // +0x1C0

    s32 step();
};
DECOMP_OFFSET_ASSERT(Decay, m_v, 0x1C0);

// ===========================================================================
// Masked flag getter (1 function): m_flags@+0x08 & 0x3FFFFFFF.
// ===========================================================================

struct Masked {
    u8 m_pad00[0x08];  // +0x00..+0x07
    u32 m_flags;       // +0x08

    u32 get();
};
DECOMP_OFFSET_ASSERT(Masked, m_flags, 0x08);

// ===========================================================================
// Refcount pair (4 functions): m_ptr@+0x18, m_refs@+0x1C.
// isZero: m_refs == 0; release: if (m_refs) { m_refs--; if (!m_refs) m_ptr=0; }
// ===========================================================================

struct RefA {
    u8 m_pad00[0x18];  // +0x00..+0x17
    void* m_ptr;       // +0x18
    u32 m_refs;        // +0x1C

    bool isZero();
    void release();
};
DECOMP_OFFSET_ASSERT(RefA, m_ptr, 0x18);
DECOMP_OFFSET_ASSERT(RefA, m_refs, 0x1C);

struct RefB {
    u8 m_pad00[0x18];
    void* m_ptr;
    u32 m_refs;

    bool isZero();
    void release();
};
DECOMP_OFFSET_ASSERT(RefB, m_ptr, 0x18);
DECOMP_OFFSET_ASSERT(RefB, m_refs, 0x1C);

// ===========================================================================
// 64-bit slot setters (4 functions): slot@+0x00..+0x03 (lo), +0x04 (hi).
// 0x0044e850: lo=v (sign-extended), 0x0044e860: lo=v, hi=0,
// 0x0044e870: lo=v (sign-extended) + return this,
// 0x0044e880: lo=v, hi=0 + return this.
// ===========================================================================

struct QW {
    s32 m_lo;   // +0x00
    s32 m_hi;   // +0x04

    void setA(s32 v);
    void setB(u32 v);
    QW* setC(s32 v);
    QW* setD(u32 v);
};
DECOMP_OFFSET_ASSERT(QW, m_lo, 0x00);
DECOMP_OFFSET_ASSERT(QW, m_hi, 0x04);
DECOMP_SIZE_ASSERT(QW, 0x08);

// ===========================================================================
// Field setter (1 function): m_v@+0x0C = v (thiscall, one u32 arg).
// ===========================================================================

struct FieldC {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    u32 m_v;           // +0x0C

    void set(u32 v);
};
DECOMP_OFFSET_ASSERT(FieldC, m_v, 0x0C);

// ===========================================================================
// Vtable store objects (2 functions): *this = vtable constant, [+0x04]=0.
// ===========================================================================

struct VtA {
    void* m_vtbl;  // +0x00
    u8 m_flag;    // +0x04

    VtA* init();
};
DECOMP_OFFSET_ASSERT(VtA, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(VtA, m_flag, 0x04);
DECOMP_SIZE_ASSERT(VtA, 0x08);

struct VtB {
    void* m_vtbl;  // +0x00

    VtB* init();
};
DECOMP_OFFSET_ASSERT(VtB, m_vtbl, 0x00);
DECOMP_SIZE_ASSERT(VtB, 0x04);

// ===========================================================================
// Bitfield clear (1 function): dword@+0x04 = {a:20, b:4, c:8};
// clears b, c, a in that order, then dword@+0x00 = 0.
// ===========================================================================

struct Packed {
    u32 m_word;  // +0x00
    u32 m_a : 20;  // +0x04 bits 0..19
    u32 m_b : 4;   // +0x04 bits 20..23
    u32 m_c : 8;   // +0x04 bits 24..31

    Packed* clear();
};
DECOMP_OFFSET_ASSERT(Packed, m_word, 0x00);
// ===========================================================================
// Guarded 14-byte-slot addressing (2 functions).
// 0x0044dec0: flag@+0x29 (u8), result = this + 14*(i+3).
// 0x0044df80: flag@+0x44 (u16), n@+0x42 (u16),
//             result = this + 0x48 + arg + 14*n.
// ===========================================================================

struct Slot14 {
    u8 m_pad00[0x29];  // +0x00..+0x28
    u8 m_flag;        // +0x29

    void* getAt(u32 i);
};
DECOMP_OFFSET_ASSERT(Slot14, m_flag, 0x29);

struct Slot14b {
    u8 m_pad00[0x42];  // +0x00..+0x41
    u16 m_n;          // +0x42
    u16 m_flag;       // +0x44

    void* getAt(u32 a);
};
DECOMP_OFFSET_ASSERT(Slot14b, m_n, 0x42);
DECOMP_OFFSET_ASSERT(Slot14b, m_flag, 0x44);

// ===========================================================================
// 16-byte element array (1 function): base@+0x00, &base[i].
// ===========================================================================

struct Arr16 {
    Elem16* m_base;  // +0x00

    void* at(u32 i);
};
DECOMP_OFFSET_ASSERT(Arr16, m_base, 0x00);

// ===========================================================================
// Register-pair difference (2 fastcall functions, 0x00455fd0/0x004573b0):
//   ecx = e, edx = d;
//   return (d->m_a - e->m_a) / 4 * 32 - e->m_b + d->m_b.
// ===========================================================================

struct DiffSrc {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_a;           // +0x04
    s32 m_b;           // +0x08
};
DECOMP_OFFSET_ASSERT(DiffSrc, m_a, 0x04);
DECOMP_OFFSET_ASSERT(DiffSrc, m_b, 0x08);

// ===========================================================================
// x87 u16 triple conversion (1 function, 92B):
//   out.x = (0.5 - 65535.0/w0) * 16.0 * 2.0
//   out.y = (w1/65535.0 - 0.5) * 16.0 * 2.0
//   out.z = (w2/65535.0 - 0.5) * 16.0 * 2.0
// Constants are extern doubles pinned by RELOC (SpinTires.exe has no
// .reloc section, so each fld qword needs an explicit DIR32).
// ===========================================================================

struct Out3 {
    float x;  // +0x00
    float y;  // +0x04
    float z;  // +0x08
};
DECOMP_OFFSET_ASSERT(Out3, x, 0x00);
DECOMP_OFFSET_ASSERT(Out3, y, 0x04);
DECOMP_OFFSET_ASSERT(Out3, z, 0x08);
DECOMP_SIZE_ASSERT(Out3, 0x0C);

struct Converter {
    u16 m_w0;  // +0x00
    u16 m_w1;  // +0x02
    u16 m_w2;  // +0x04

    Out3 __fastcall convert();
};
DECOMP_OFFSET_ASSERT(Converter, m_w0, 0x00);
DECOMP_OFFSET_ASSERT(Converter, m_w1, 0x02);
DECOMP_OFFSET_ASSERT(Converter, m_w2, 0x04);

struct Disp450690 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    void* m_ctx;      // +0x0C
    void* m_fn;       // +0x10

    void invoke();
};
DECOMP_OFFSET_ASSERT(Disp450690, m_ctx, 0x0C);
DECOMP_OFFSET_ASSERT(Disp450690, m_fn, 0x10);

struct Disp450730 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    void* m_ctx;      // +0x0C
    void* m_fn;       // +0x10

    void invoke();
};
DECOMP_OFFSET_ASSERT(Disp450730, m_ctx, 0x0C);
DECOMP_OFFSET_ASSERT(Disp450730, m_fn, 0x10);

struct Disp4507d0 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    void* m_ctx;      // +0x0C
    void* m_fn;       // +0x10

    void invoke();
};
DECOMP_OFFSET_ASSERT(Disp4507d0, m_ctx, 0x0C);
DECOMP_OFFSET_ASSERT(Disp4507d0, m_fn, 0x10);

struct Disp450870 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    void* m_ctx;      // +0x0C
    void* m_fn;       // +0x10

    void invoke();
};
DECOMP_OFFSET_ASSERT(Disp450870, m_ctx, 0x0C);
DECOMP_OFFSET_ASSERT(Disp450870, m_fn, 0x10);

struct Disp450910 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    void* m_ctx;      // +0x0C
    void* m_fn;       // +0x10

    void invoke();
};
DECOMP_OFFSET_ASSERT(Disp450910, m_ctx, 0x0C);
DECOMP_OFFSET_ASSERT(Disp450910, m_fn, 0x10);

struct Disp4509b0 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    void* m_ctx;      // +0x0C
    void* m_fn;       // +0x10

    void invoke();
};
DECOMP_OFFSET_ASSERT(Disp4509b0, m_ctx, 0x0C);
DECOMP_OFFSET_ASSERT(Disp4509b0, m_fn, 0x10);

struct Disp450a50 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    void* m_ctx;      // +0x0C
    void* m_fn;       // +0x10

    void invoke();
};
DECOMP_OFFSET_ASSERT(Disp450a50, m_ctx, 0x0C);
DECOMP_OFFSET_ASSERT(Disp450a50, m_fn, 0x10);

struct Disp450af0 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    void* m_ctx;      // +0x0C
    void* m_fn;       // +0x10

    void invoke();
};
DECOMP_OFFSET_ASSERT(Disp450af0, m_ctx, 0x0C);
DECOMP_OFFSET_ASSERT(Disp450af0, m_fn, 0x10);

// ===========================================================================
// Callback dispatchers (8 instantiations): object@+0x0C, callback@+0x10,
// forwards the first of four stack arguments (`ret 0x10`).
// ===========================================================================

struct Disp4506a0 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    void* m_obj;       // +0x0C
    void* m_fn;        // +0x10

    void invoke(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(Disp4506a0, m_obj, 0x0C);
DECOMP_OFFSET_ASSERT(Disp4506a0, m_fn, 0x10);

struct Disp450740 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    void* m_obj;       // +0x0C
    void* m_fn;        // +0x10

    void invoke(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(Disp450740, m_obj, 0x0C);
DECOMP_OFFSET_ASSERT(Disp450740, m_fn, 0x10);

struct Disp4507e0 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    void* m_obj;       // +0x0C
    void* m_fn;        // +0x10

    void invoke(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(Disp4507e0, m_obj, 0x0C);
DECOMP_OFFSET_ASSERT(Disp4507e0, m_fn, 0x10);

struct Disp450880 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    void* m_obj;       // +0x0C
    void* m_fn;        // +0x10

    void invoke(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(Disp450880, m_obj, 0x0C);
DECOMP_OFFSET_ASSERT(Disp450880, m_fn, 0x10);

struct Disp450920 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    void* m_obj;       // +0x0C
    void* m_fn;        // +0x10

    void invoke(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(Disp450920, m_obj, 0x0C);
DECOMP_OFFSET_ASSERT(Disp450920, m_fn, 0x10);

struct Disp4509c0 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    void* m_obj;       // +0x0C
    void* m_fn;        // +0x10

    void invoke(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(Disp4509c0, m_obj, 0x0C);
DECOMP_OFFSET_ASSERT(Disp4509c0, m_fn, 0x10);

struct Disp450a60 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    void* m_obj;       // +0x0C
    void* m_fn;        // +0x10

    void invoke(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(Disp450a60, m_obj, 0x0C);
DECOMP_OFFSET_ASSERT(Disp450a60, m_fn, 0x10);

struct Disp450b00 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    void* m_obj;       // +0x0C
    void* m_fn;        // +0x10

    void invoke(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(Disp450b00, m_obj, 0x0C);
DECOMP_OFFSET_ASSERT(Disp450b00, m_fn, 0x10);
// ===========================================================================
// Tiny accessor family: one struct per instantiation, field offset verified
// from the disassembly.
// ===========================================================================

struct Acc44e7e0 {
    u8 m_pad00[0x78];  // +0x00..+0x77
    u32 m_v;           // +0x78

    u32 get();;
};
DECOMP_OFFSET_ASSERT(Acc44e7e0, m_v, 0x78);

struct Acc44e830 {
    u8 m_pad00[0x1c];  // +0x00..+0x1b
    u32 m_v;           // +0x1c

    u32 get();;
};
DECOMP_OFFSET_ASSERT(Acc44e830, m_v, 0x1c);

struct Acc44e960 {
    u8 m_pad00[0x14];  // +0x00..+0x13
    u32 m_v;           // +0x14

    u32 get();;
};
DECOMP_OFFSET_ASSERT(Acc44e960, m_v, 0x14);

struct Acc44ea20 {
    u8 m_pad00[0x18];  // +0x00..+0x17
    u32 m_v;           // +0x18

    u32 get();;
};
DECOMP_OFFSET_ASSERT(Acc44ea20, m_v, 0x18);

struct Acc457fa0 {
    u8 m_pad00[0x04];  // +0x00..+0x03
    u32 m_v;           // +0x04

    u32 get();;
};
DECOMP_OFFSET_ASSERT(Acc457fa0, m_v, 0x04);

struct Acc44e970 {
    u8 m_pad00[0x40];  // +0x00..+0x3f
    u8 m_field;        // +0x40

    void* get();;
};
DECOMP_OFFSET_ASSERT(Acc44e970, m_field, 0x40);

struct Acc44e980 {
    u8 m_pad00[0x90];  // +0x00..+0x8f
    u8 m_field;        // +0x90

    void* get();;
};
DECOMP_OFFSET_ASSERT(Acc44e980, m_field, 0x90);

struct Acc44e9b0 {
    u8 m_pad00[0x170];  // +0x00..+0x16f
    u8 m_field;        // +0x170

    void* get();;
};
DECOMP_OFFSET_ASSERT(Acc44e9b0, m_field, 0x170);

struct Acc44b560 {

    Acc44b560* get();;
};

struct Acc44e840 {

    Acc44e840* get();;
};

struct Acc44e150 {
    u8 m_pad00[0x8];  // +0x00..+0x7
    __int64 m_q;       // +0x8

    __int64 get();;
};
DECOMP_OFFSET_ASSERT(Acc44e150, m_q, 0x8);

struct Acc44e1b0 {
    u8 m_pad00[0x48];  // +0x00..+0x47
    __int64 m_q;       // +0x48

    __int64 get();;
};
DECOMP_OFFSET_ASSERT(Acc44e1b0, m_q, 0x48);

struct Acc44e7f0 {
    u8 m_pad00[0x4];  // +0x00..+0x3
    s8 m_b;            // +0x4

    int get();;
};
DECOMP_OFFSET_ASSERT(Acc44e7f0, m_b, 0x4);

struct Acc44e820 {
    u8 m_pad00[0x18];  // +0x00..+0x17
    s8 m_b;            // +0x18

    int get();;
};
DECOMP_OFFSET_ASSERT(Acc44e820, m_b, 0x18);

struct Acc44e810 {
    void* m_p;         // +0x00

    void* get();;
};
DECOMP_OFFSET_ASSERT(Acc44e810, m_p, 0x00);

struct Acc44e8a0 {
    void* m_p;         // +0x00

    void* get();;
};
DECOMP_OFFSET_ASSERT(Acc44e8a0, m_p, 0x00);
} // namespace exe_c
