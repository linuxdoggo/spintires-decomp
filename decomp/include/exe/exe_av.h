#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x009e0000..0x009fffff leaf helpers (unit exe/exe_av).
//
// The exe is stripped: class identities are not recoverable. Each struct below
// is a minimal layout verified from the disassembly (every member offset is
// asserted). Distinct structs are distinct real objects even when their shape
// is identical; the letter suffix only disambiguates them.
// ---------------------------------------------------------------------------

namespace exe_av {

// ---------------------------------------------------------------------------
// Small element types.
// ---------------------------------------------------------------------------
struct Elem4 {
    u32 m_a;            // +0x00
};
DECOMP_SIZE_ASSERT(Elem4, 0x04);

struct Elem8 {
    u32 m_a;            // +0x00
    u32 m_b;            // +0x04
};
DECOMP_SIZE_ASSERT(Elem8, 0x08);

struct Elem12 {
    u32 m_a;            // +0x00
    u32 m_b;            // +0x04
    u32 m_c;            // +0x08
};
DECOMP_SIZE_ASSERT(Elem12, 0x0C);

// ---------------------------------------------------------------------------
// 16-byte word block and 32-byte block.
// ---------------------------------------------------------------------------
struct Word4 {
    u32 m_v[4];         // +0x00..+0x0F
};
DECOMP_SIZE_ASSERT(Word4, 0x10);

struct Block32 {
    Word4 m_a;          // +0x00
    Word4 m_b;          // +0x10
    Block32(const Block32& src);
};
DECOMP_SIZE_ASSERT(Block32, 0x20);
DECOMP_OFFSET_ASSERT(Block32, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Block32, m_b, 0x10);

// ---------------------------------------------------------------------------
// 0x30-byte element: 32-byte block, then a word at +0x28.
// ---------------------------------------------------------------------------
struct Elem48 {
    Block32 m_block;    // +0x00..+0x1F
    u8 m_pad20[0x08];    // +0x20..+0x27
    s32 m_value;        // +0x28
    u8 m_pad2c[0x04];    // +0x2C..+0x2F
};
DECOMP_SIZE_ASSERT(Elem48, 0x30);
DECOMP_OFFSET_ASSERT(Elem48, m_value, 0x28);

struct Inner48 {
    Elem48* m_array;    // +0x00
};
DECOMP_OFFSET_ASSERT(Inner48, m_array, 0x00);

// Array of 0x30-byte elements reached through a pointer at +0x08.
struct Outer48A {
    u8 m_pad00[0x08];    // +0x00..+0x07
    Inner48* m_inner;   // +0x08
    s32 GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Outer48A, m_inner, 0x08);

struct Outer48B {
    u8 m_pad00[0x08];    // +0x00..+0x07
    Inner48* m_inner;   // +0x08
    void SetAt(int index, s32 v);
};
DECOMP_OFFSET_ASSERT(Outer48B, m_inner, 0x08);

struct Outer48C {
    u8 m_pad00[0x08];    // +0x00..+0x07
    Inner48* m_inner;   // +0x08
    void GetAt(int index, Block32* out);
};
DECOMP_OFFSET_ASSERT(Outer48C, m_inner, 0x08);

// ---------------------------------------------------------------------------
// Flag word at +0x08 read through a 0x3FFFFFFF mask.
// ---------------------------------------------------------------------------
struct Mask8A {
    u8 m_pad00[0x08];    // +0x00..+0x07
    u32 m_flags;        // +0x08
    u32 GetFlags() const;
};
DECOMP_OFFSET_ASSERT(Mask8A, m_flags, 0x08);

struct Mask8B {
    u8 m_pad00[0x08];    // +0x00..+0x07
    u32 m_flags;        // +0x08
    u32 GetFlags() const;
};
DECOMP_OFFSET_ASSERT(Mask8B, m_flags, 0x08);

struct Mask8C {
    u8 m_pad00[0x08];    // +0x00..+0x07
    u32 m_flags;        // +0x08
    u32 GetFlags() const;
};
DECOMP_OFFSET_ASSERT(Mask8C, m_flags, 0x08);

// ---------------------------------------------------------------------------
// Single word at +0x04 cleared to zero.
// ---------------------------------------------------------------------------
struct Clr4A {
    u8 m_pad00[0x04];    // +0x00..+0x03
    s32 m_value;        // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Clr4A, m_value, 0x04);

struct Clr4B {
    u8 m_pad00[0x04];    // +0x00..+0x03
    s32 m_value;        // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Clr4B, m_value, 0x04);

struct Clr4C {
    u8 m_pad00[0x04];    // +0x00..+0x03
    s32 m_value;        // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Clr4C, m_value, 0x04);

// ---------------------------------------------------------------------------
// Array views over a first pointer plus an element count.
// ---------------------------------------------------------------------------
struct Arr8A {
    Elem8* m_first;     // +0x00
    s32 m_count;        // +0x04
    Elem8* Last() const;
};
DECOMP_OFFSET_ASSERT(Arr8A, m_first, 0x00);
DECOMP_OFFSET_ASSERT(Arr8A, m_count, 0x04);

struct Arr8B {
    Elem8* m_first;     // +0x00
    Elem8* At(int index);
};
DECOMP_OFFSET_ASSERT(Arr8B, m_first, 0x00);

struct Arr4H {
    Elem4* m_first;     // +0x00
    Elem4* At(int index);
};
DECOMP_OFFSET_ASSERT(Arr4H, m_first, 0x00);

struct Arr12A {
    Elem12* m_first;    // +0x00
    Elem12* At(int index);
};
DECOMP_OFFSET_ASSERT(Arr12A, m_first, 0x00);

struct Arr12B {
    Elem12* m_first;    // +0x00
    Elem12* At(int index);
};
DECOMP_OFFSET_ASSERT(Arr12B, m_first, 0x00);

// ---------------------------------------------------------------------------
// Scalar member at +0x00; adds a stack argument.
// ---------------------------------------------------------------------------
struct ValA {
    s32 m_value;        // +0x00
    s32 Add(s32 x);
};
DECOMP_OFFSET_ASSERT(ValA, m_value, 0x00);

// ---------------------------------------------------------------------------
// Counter at +0x04; subtracts a stack argument.
// ---------------------------------------------------------------------------
struct CntA {
    u8 m_pad00[0x04];    // +0x00..+0x03
    s32 m_count;        // +0x04
    void Sub(s32 n);
};
DECOMP_OFFSET_ASSERT(CntA, m_count, 0x04);

// ---------------------------------------------------------------------------
// Three-word record initialised to (0, 0, 0x80000000).
// ---------------------------------------------------------------------------
struct TriA {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    s32 m_c;            // +0x08
    TriA();
};
DECOMP_OFFSET_ASSERT(TriA, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriA, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriA, m_c, 0x08);

struct TriB {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    s32 m_c;            // +0x08
    TriB();
};
DECOMP_OFFSET_ASSERT(TriB, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriB, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriB, m_c, 0x08);

struct TriC {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    s32 m_c;            // +0x08
    TriC();
};
DECOMP_OFFSET_ASSERT(TriC, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriC, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriC, m_c, 0x08);

struct TriD {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    s32 m_c;            // +0x08
    TriD();
};
DECOMP_OFFSET_ASSERT(TriD, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriD, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriD, m_c, 0x08);

struct TriE {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    s32 m_c;            // +0x08
    TriE();
};
DECOMP_OFFSET_ASSERT(TriE, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriE, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriE, m_c, 0x08);

// ---------------------------------------------------------------------------
// Out-parameter getters: read one member, store through the pointer argument.
// ---------------------------------------------------------------------------
struct Getter68A {
    u8 m_pad00[0x68];    // +0x00..+0x67
    s32 m_value;        // +0x68
    void Get(s32* out);
};
DECOMP_OFFSET_ASSERT(Getter68A, m_value, 0x68);

struct Getter44A {
    u8 m_pad00[0x44];    // +0x00..+0x43
    s32 m_value;        // +0x44
    void Get(s32* out);
};
DECOMP_OFFSET_ASSERT(Getter44A, m_value, 0x44);

struct FloatAtC {
    u8 m_pad00[0x0C];    // +0x00..+0x0B
    float m_value;      // +0x0C
    void Get(float* out);
};
DECOMP_OFFSET_ASSERT(FloatAtC, m_value, 0x0C);

// ---------------------------------------------------------------------------
// Setter: word at +0x28.
// ---------------------------------------------------------------------------
struct Set28A {
    u8 m_pad00[0x28];    // +0x00..+0x27
    s32 m_value;        // +0x28
    void Set(s32 v);
};
DECOMP_OFFSET_ASSERT(Set28A, m_value, 0x28);

// ---------------------------------------------------------------------------
// Byte field at +0x00 compared against an argument; result stored through a
// pointer argument.
// ---------------------------------------------------------------------------
struct ByteCmpA {
    u8 m_value;         // +0x00
    u8* IsEqual(u8* out, u8 v) const;
};
DECOMP_OFFSET_ASSERT(ByteCmpA, m_value, 0x00);

// ---------------------------------------------------------------------------
// Scaled-offset accessors: (u16 index at +0x04) selects an element of a
// fixed-stride array that starts at a positive offset in the object.
// ---------------------------------------------------------------------------
struct ScaleArrA {
    u16 m_pad00;        // +0x00..+0x01
    u16 m_pad02;        // +0x02..+0x03
    u16 m_index;        // +0x04
    u8 m_pad06[0x22];    // +0x06..+0x27
    u8 m_items[1];      // +0x28 (68-byte stride)
    u8* Get();
};
DECOMP_OFFSET_ASSERT(ScaleArrA, m_index, 0x04);
DECOMP_OFFSET_ASSERT(ScaleArrA, m_items, 0x28);

struct ScaleArrB {
    u16 m_pad00;        // +0x00..+0x01
    u16 m_pad02;        // +0x02..+0x03
    u16 m_index;        // +0x04
    u8 m_pad06[0x2e];    // +0x06..+0x33
    u8 m_items[1];      // +0x34 (0x134-byte stride)
    u8* Get();
};
DECOMP_OFFSET_ASSERT(ScaleArrB, m_index, 0x04);
DECOMP_OFFSET_ASSERT(ScaleArrB, m_items, 0x34);

struct ScaleArrC {
    u16 m_pad00;        // +0x00..+0x01
    u16 m_pad02;        // +0x02..+0x03
    u16 m_index;        // +0x04
    u8 m_pad06[0x3e];    // +0x06..+0x43
    u8 m_items[1];      // +0x44 (0x534-byte stride)
    u8* Get();
};
DECOMP_OFFSET_ASSERT(ScaleArrC, m_index, 0x04);
DECOMP_OFFSET_ASSERT(ScaleArrC, m_items, 0x44);

// ---------------------------------------------------------------------------
// Shifted base accessor: returns (u16 field << 7) + argument.
// ---------------------------------------------------------------------------
struct Shift7A {
    u8 m_pad00[0x04];    // +0x00..+0x03
    u16 m_scale;        // +0x04
    u8* Offset(int index);
};
DECOMP_OFFSET_ASSERT(Shift7A, m_scale, 0x04);

struct Shift7B {
    u8 m_pad00[0x06];    // +0x00..+0x05
    u16 m_scale;        // +0x06
    u8* Offset(int index);
};
DECOMP_OFFSET_ASSERT(Shift7B, m_scale, 0x06);

// ---------------------------------------------------------------------------
// Four-word clear.
// ---------------------------------------------------------------------------
struct QuadA {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    s32 m_c;            // +0x08
    s32 m_d;            // +0x0C
    __declspec(noinline) void Clear();
};
DECOMP_OFFSET_ASSERT(QuadA, m_a, 0x00);
DECOMP_OFFSET_ASSERT(QuadA, m_b, 0x04);
DECOMP_OFFSET_ASSERT(QuadA, m_c, 0x08);
DECOMP_OFFSET_ASSERT(QuadA, m_d, 0x0C);

// ---------------------------------------------------------------------------
// Timer-ish update: accumulates a double constant into the float at +0x00,
// overwrites the tag byte aliasing the float's low byte, and returns a pointer
// to the stage field at +0x30.
// ---------------------------------------------------------------------------
struct TimeUpdA {
    float m_time;       // +0x00
    u8 m_pad04[0x2c];    // +0x04..+0x2f
    u8 m_stage;         // +0x30
    u8* Update(u32 param);  // param is not read in the release body
};
DECOMP_OFFSET_ASSERT(TimeUpdA, m_time, 0x00);
DECOMP_OFFSET_ASSERT(TimeUpdA, m_stage, 0x30);

// ---------------------------------------------------------------------------
// 8-byte copy through a source pointer (float at +0x00, word at +0x04).
// ---------------------------------------------------------------------------
struct Copy8A {
    float m_f;          // +0x00
    s32 m_i;            // +0x04
    Copy8A(const Copy8A& src);
};
DECOMP_OFFSET_ASSERT(Copy8A, m_f, 0x00);
DECOMP_OFFSET_ASSERT(Copy8A, m_i, 0x04);

// ---------------------------------------------------------------------------
// Two words + byte initialised to (0, 0, 1).
// ---------------------------------------------------------------------------
struct InitA {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    u8 m_c;             // +0x08
    InitA();
};
DECOMP_OFFSET_ASSERT(InitA, m_a, 0x00);
DECOMP_OFFSET_ASSERT(InitA, m_b, 0x04);
DECOMP_OFFSET_ASSERT(InitA, m_c, 0x08);

// ---------------------------------------------------------------------------
// Tagged object initialiser: type pointer at +0x00, flag word at +0x06,
// payload at +0x08.
// ---------------------------------------------------------------------------
struct VtInitA {
    void* m_type;       // +0x00
    u16 m_pad04;        // +0x04
    u16 m_flags;        // +0x06
    s32 m_value;        // +0x08
    VtInitA(s32 v);
};
DECOMP_OFFSET_ASSERT(VtInitA, m_type, 0x00);
DECOMP_OFFSET_ASSERT(VtInitA, m_flags, 0x06);
DECOMP_OFFSET_ASSERT(VtInitA, m_value, 0x08);

// ---------------------------------------------------------------------------
// Timer-ish setters (see TimeUpdA): accumulate a double constant into the
// float at +0x00, overwrite the tag byte aliasing it, and store one or two
// float stages at +0x20 / +0x30 / +0x34. The leading id parameter is not read
// in the release body (assert-only), but it is part of the ABI (ret N).
// ---------------------------------------------------------------------------
struct TimeSetA {
    float m_time;       // +0x00
    u8 m_pad04[0x2c];    // +0x04..+0x2f
    float m_stage;      // +0x30
    void Set(u32 id, float v);
};
DECOMP_OFFSET_ASSERT(TimeSetA, m_time, 0x00);
DECOMP_OFFSET_ASSERT(TimeSetA, m_stage, 0x30);

struct TimeSetB {
    float m_time;       // +0x00
    u8 m_pad04[0x1c];    // +0x04..+0x1f
    float m_stage;      // +0x20
    void Set(u32 id, float v);
};
DECOMP_OFFSET_ASSERT(TimeSetB, m_time, 0x00);
DECOMP_OFFSET_ASSERT(TimeSetB, m_stage, 0x20);

struct TimeSetC {
    float m_time;       // +0x00
    u8 m_pad04[0x2c];    // +0x04..+0x2f
    float m_stage30;    // +0x30
    float m_stage34;    // +0x34
    void Set(u32 id, float a, float b);
};
DECOMP_OFFSET_ASSERT(TimeSetC, m_time, 0x00);
DECOMP_OFFSET_ASSERT(TimeSetC, m_stage30, 0x30);
DECOMP_OFFSET_ASSERT(TimeSetC, m_stage34, 0x34);

// ---------------------------------------------------------------------------
// Container walked by the clearing loop: item pointer at +0x18, count at
// +0x1C; each 8-byte item has a byte flag at +0x04.
// ---------------------------------------------------------------------------
struct Item8 {
    u8 m_pad00[0x04];    // +0x00..+0x03
    u8 m_flag;          // +0x04
    u8 m_pad05[0x03];    // +0x05..+0x07
};
DECOMP_SIZE_ASSERT(Item8, 0x08);
DECOMP_OFFSET_ASSERT(Item8, m_flag, 0x04);

struct LoopObjA {
    u8 m_pad00[0x18];    // +0x00..+0x17
    Item8* m_items;     // +0x18
    s32 m_count;        // +0x1C
};
DECOMP_OFFSET_ASSERT(LoopObjA, m_items, 0x18);
DECOMP_OFFSET_ASSERT(LoopObjA, m_count, 0x1C);

struct LoopObjB {
    u8 m_pad00[0x0C];    // +0x00..+0x0B
    s16* m_words;       // +0x0C
    u8 m_pad10[0x08];    // +0x10..+0x17
    Item8* m_items;     // +0x18
    s32 m_count;        // +0x1C
};
DECOMP_OFFSET_ASSERT(LoopObjB, m_words, 0x0C);
DECOMP_OFFSET_ASSERT(LoopObjB, m_items, 0x18);
DECOMP_OFFSET_ASSERT(LoopObjB, m_count, 0x1C);

// ---------------------------------------------------------------------------
// Float comparison helper.
// ---------------------------------------------------------------------------
struct FloatCmpA {
    float m_value;      // +0x00
    int IsLess(const float* p) const;
};
DECOMP_OFFSET_ASSERT(FloatCmpA, m_value, 0x00);

// ---------------------------------------------------------------------------
// 8-float vector with an in-place add.
// ---------------------------------------------------------------------------
struct Vec8F {
    float m_f[8];       // +0x00..+0x1F
    void Add(const Vec8F* p);
};
DECOMP_SIZE_ASSERT(Vec8F, 0x20);

// ---------------------------------------------------------------------------
// Four-word record copied as a whole.
// ---------------------------------------------------------------------------
struct Quad {
    u32 m_v[4];         // +0x00..+0x0F
};
DECOMP_SIZE_ASSERT(Quad, 0x10);

// ---------------------------------------------------------------------------
// Two-quad tagged records: head at +0x00 (its first word doubles as a float
// time and a tag byte), tail/id at +0x10.
// ---------------------------------------------------------------------------
struct TimeQuadA {
    Quad m_head;        // +0x00
    Quad m_tail;        // +0x10
    void Set(const Quad* head, const Quad* tail);
};
DECOMP_OFFSET_ASSERT(TimeQuadA, m_head, 0x00);
DECOMP_OFFSET_ASSERT(TimeQuadA, m_tail, 0x10);

struct TimeQuadB {
    Quad m_head;        // +0x00
    u32 m_id;           // +0x10
    void Set(const Quad* head, u32 id);
};
DECOMP_OFFSET_ASSERT(TimeQuadB, m_head, 0x00);
DECOMP_OFFSET_ASSERT(TimeQuadB, m_id, 0x10);

// ---------------------------------------------------------------------------
// Out-parameter getter: word at +0x8C.
// ---------------------------------------------------------------------------
struct Getter8CA {
    u8 m_pad00[0x8C];    // +0x00..+0x8B
    s32 m_value;        // +0x8C
    void Get(s32* out);
};
DECOMP_OFFSET_ASSERT(Getter8CA, m_value, 0x8C);

// ---------------------------------------------------------------------------
// Timer tag bump (see TimeUpdA): no stage store, one unused id argument.
// ---------------------------------------------------------------------------
struct TimeSetD {
    float m_time;       // +0x00
    void Set(u32 id);
};
DECOMP_OFFSET_ASSERT(TimeSetD, m_time, 0x00);

} // namespace exe_av

namespace exe_av {

// ---------------------------------------------------------------------------
// 12-float vector with an in-place subtract.
// ---------------------------------------------------------------------------
struct Vec12F {
    float m_f[12];      // +0x00..+0x2F
    void Sub(const Vec12F* p);
};
DECOMP_SIZE_ASSERT(Vec12F, 0x30);

// ---------------------------------------------------------------------------
// Three-float vector.
// ---------------------------------------------------------------------------
struct Vec3F {
    float m_x;          // +0x00
    float m_y;          // +0x04
    float m_z;          // +0x08
};
DECOMP_SIZE_ASSERT(Vec3F, 0x0C);
DECOMP_OFFSET_ASSERT(Vec3F, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Vec3F, m_y, 0x04);
DECOMP_OFFSET_ASSERT(Vec3F, m_z, 0x08);

// ---------------------------------------------------------------------------
// Object carrying a vector at +0x10; computes a scaled dot product against
// two argument vectors.
// ---------------------------------------------------------------------------
struct DotObj {
    Vec3F m_a;         // +0x00
    u8 m_pad0c[0x04];    // +0x0C..+0x0F
    Vec3F m_v;         // +0x10
    u8 m_pad1c[0x14];    // +0x1C..+0x2F
    Vec3F m_b;         // +0x30
    float Dot(const DotObj* p, const DotObj* q) const;
};
DECOMP_OFFSET_ASSERT(DotObj, m_a, 0x00);
DECOMP_OFFSET_ASSERT(DotObj, m_v, 0x10);
DECOMP_OFFSET_ASSERT(DotObj, m_b, 0x30);

// ---------------------------------------------------------------------------
// Object with three float blocks at +0x30..+0x5F mirrored at +0x90..+0xBF;
// a mask byte selects which blocks are zeroed.
// ---------------------------------------------------------------------------
struct MaskObj {
    u8 m_pad00[0x30];    // +0x00..+0x2F
    float m_a0[4];      // +0x30
    float m_a1[4];      // +0x40
    float m_a2[4];      // +0x50
    u8 m_pad60[0x30];    // +0x60..+0x8F
    float m_b0[4];      // +0x90
    float m_b1[4];      // +0xA0
    float m_b2[4];      // +0xB0
};
DECOMP_OFFSET_ASSERT(MaskObj, m_a0, 0x30);
DECOMP_OFFSET_ASSERT(MaskObj, m_a1, 0x40);
DECOMP_OFFSET_ASSERT(MaskObj, m_a2, 0x50);
DECOMP_OFFSET_ASSERT(MaskObj, m_b0, 0x90);
DECOMP_OFFSET_ASSERT(MaskObj, m_b1, 0xA0);
DECOMP_OFFSET_ASSERT(MaskObj, m_b2, 0xB0);

} // namespace exe_av

namespace exe_av {

// ---------------------------------------------------------------------------
// 0x30-byte block (12 words).
// ---------------------------------------------------------------------------
struct Block48 {
    Word4 m_q[3];       // +0x00 / +0x10 / +0x20
};
DECOMP_SIZE_ASSERT(Block48, 0x30);

// Two 0x30-byte blocks; the first word of the head doubles as a float time
// and a tag byte.
struct TimeBigA {
    Block48 m_head;     // +0x00
    Block48 m_tail;     // +0x30
    void Set(const Block48* a, const Block48* b);
};
DECOMP_OFFSET_ASSERT(TimeBigA, m_head, 0x00);
DECOMP_OFFSET_ASSERT(TimeBigA, m_tail, 0x30);

// Three floats at +0x50.
struct VecAt50A {
    u8 m_pad00[0x50];    // +0x00..+0x4F
    Vec3F m_v;          // +0x50
};
DECOMP_OFFSET_ASSERT(VecAt50A, m_v, 0x50);

struct VecAt50B {
    u8 m_pad00[0x50];    // +0x00..+0x4F
    Vec3F m_v;          // +0x50
};
DECOMP_OFFSET_ASSERT(VecAt50B, m_v, 0x50);

// Two 4-float vectors at +0x00 / +0x10 plus a scalar at +0x1C.
struct CtxC {
    Vec3F m_p0;         // +0x00
    u8 m_pad0c[0x04];    // +0x0C..+0x0F
    Vec3F m_p1;         // +0x10
    float m_w;          // +0x1C
};
DECOMP_OFFSET_ASSERT(CtxC, m_p0, 0x00);
DECOMP_OFFSET_ASSERT(CtxC, m_p1, 0x10);
DECOMP_OFFSET_ASSERT(CtxC, m_w, 0x1C);

} // namespace exe_av

namespace exe_av {

// ---------------------------------------------------------------------------
// 48-float block, value-initialised to zero.
// ---------------------------------------------------------------------------
struct Big48F {
    float m_f[48];      // +0x00..+0xBF
    void Clear();
};
DECOMP_SIZE_ASSERT(Big48F, 0xC0);

// ---------------------------------------------------------------------------
// Two vectors at +0x00 / +0x10 used in a triple-product dot.
// ---------------------------------------------------------------------------
struct DotObj2 {
    Vec3F m_a;         // +0x00
    u8 m_pad0c[0x04];    // +0x0C..+0x0F
    Vec3F m_b;         // +0x10
    float Dot(const struct DotA* a, const struct DotB* b, const struct DotC* c) const;
};
DECOMP_OFFSET_ASSERT(DotObj2, m_a, 0x00);
DECOMP_OFFSET_ASSERT(DotObj2, m_b, 0x10);

struct DotA {
    u8 m_pad00[0x30];    // +0x00..+0x2F
    Vec3F m_w;         // +0x30
};
DECOMP_OFFSET_ASSERT(DotA, m_w, 0x30);

struct DotB {
    u8 m_pad00[0x30];    // +0x00..+0x2F
    Vec3F m_w;         // +0x30
};
DECOMP_OFFSET_ASSERT(DotB, m_w, 0x30);

struct DotC {
    Vec3F m_0;         // +0x00
    u8 m_pad0c[0x04];    // +0x0C..+0x0F
    Vec3F m_1;         // +0x10
};
DECOMP_OFFSET_ASSERT(DotC, m_0, 0x00);
DECOMP_OFFSET_ASSERT(DotC, m_1, 0x10);

} // namespace exe_av

namespace exe_av {

// ---------------------------------------------------------------------------
// Source operands of the mixed dot products: three floats at +0x00 and +0x10
// in one type, three floats at +0x30 plus a scalar at +0x3C in the other.
// ---------------------------------------------------------------------------
struct MixSrc1 {
    Vec3F m_p0;        // +0x00
    u8 m_pad0c[0x04];    // +0x0C..+0x0F
    Vec3F m_p1;        // +0x10
};
DECOMP_OFFSET_ASSERT(MixSrc1, m_p0, 0x00);
DECOMP_OFFSET_ASSERT(MixSrc1, m_p1, 0x10);

struct MixSrc2 {
    u8 m_pad00[0x30];    // +0x00..+0x2F
    Vec3F m_w;         // +0x30
    float m_k;         // +0x3C
};
DECOMP_OFFSET_ASSERT(MixSrc2, m_w, 0x30);
DECOMP_OFFSET_ASSERT(MixSrc2, m_k, 0x3C);

// this carries three vectors at +0x00 / +0x10 / +0x20.
struct MixThisA {
    Vec3F m_a;         // +0x00
    u8 m_pad0c[0x04];    // +0x0C..+0x0F
    Vec3F m_b;         // +0x10
    u8 m_pad1c[0x04];    // +0x1C..+0x1F
    Vec3F m_c;         // +0x20
    float DotC(const MixSrc2* s2, const MixSrc1* s1) const;
    float DotB(const MixSrc2* s2, const MixSrc1* s1) const;
};
DECOMP_OFFSET_ASSERT(MixThisA, m_a, 0x00);
DECOMP_OFFSET_ASSERT(MixThisA, m_b, 0x10);
DECOMP_OFFSET_ASSERT(MixThisA, m_c, 0x20);

} // namespace exe_av

namespace exe_av {

// ---------------------------------------------------------------------------
// Three-operand vector helper layouts: two objects with vector pairs at
// +0x10 / +0x20, one with three vectors at +0x00 / +0x10 / +0x20.
// ---------------------------------------------------------------------------
struct FrmA {
    u8 m_pad00[0x10];    // +0x00..+0x0F
    Vec3F m_d;         // +0x10
    u8 m_pad1c[0x04];    // +0x1C..+0x1F
    Vec3F m_e;         // +0x20
};
DECOMP_OFFSET_ASSERT(FrmA, m_d, 0x10);
DECOMP_OFFSET_ASSERT(FrmA, m_e, 0x20);

struct FrmB {
    u8 m_pad00[0x10];    // +0x00..+0x0F
    Vec3F m_d;         // +0x10
    u8 m_pad1c[0x04];    // +0x1C..+0x1F
    Vec3F m_e;         // +0x20
};
DECOMP_OFFSET_ASSERT(FrmB, m_d, 0x10);
DECOMP_OFFSET_ASSERT(FrmB, m_e, 0x20);

struct FrmC {
    Vec3F m_0;         // +0x00
    u8 m_pad0c[0x04];    // +0x0C..+0x0F
    Vec3F m_1;         // +0x10
    u8 m_pad1c[0x04];    // +0x1C..+0x1F
    Vec3F m_2;         // +0x20
};
DECOMP_OFFSET_ASSERT(FrmC, m_0, 0x00);
DECOMP_OFFSET_ASSERT(FrmC, m_1, 0x10);
DECOMP_OFFSET_ASSERT(FrmC, m_2, 0x20);

} // namespace exe_av

namespace exe_av {

// ---------------------------------------------------------------------------
// Another three-word record initialised to (0, 0, 0x80000000).
// ---------------------------------------------------------------------------
struct TriF {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    s32 m_c;            // +0x08
    TriF();
};
DECOMP_OFFSET_ASSERT(TriF, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriF, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriF, m_c, 0x08);

// ---------------------------------------------------------------------------
// 0xC0-byte block of twelve quads with a whole-block copy.
// ---------------------------------------------------------------------------
struct BlockC0 {
    Quad m_q[12];       // +0x00..+0xBF
    void CopyFrom(const BlockC0* src);
};
DECOMP_SIZE_ASSERT(BlockC0, 0xC0);

// ---------------------------------------------------------------------------
// Sources and destination of the 0x50-byte record push.
// ---------------------------------------------------------------------------
struct Src6F {
    float m_0;          // +0x00
    float m_4;          // +0x04
    float m_8;          // +0x08
    float m_c;          // +0x0C
    float m_10;         // +0x10
    float m_14;         // +0x14
};
DECOMP_OFFSET_ASSERT(Src6F, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Src6F, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Src6F, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Src6F, m_c, 0x0C);
DECOMP_OFFSET_ASSERT(Src6F, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Src6F, m_14, 0x14);

struct Src2F {
    u8 m_pad00[0x04];    // +0x00..+0x03
    float m_4;          // +0x04
    float m_8;          // +0x08
};
DECOMP_OFFSET_ASSERT(Src2F, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Src2F, m_8, 0x08);

struct OutC {
    u8 m_pad00[0x0C];    // +0x00..+0x0B
    float m_c;          // +0x0C
};
DECOMP_OFFSET_ASSERT(OutC, m_c, 0x0C);

// 0x50-byte record written by the push; its first word is a float time whose
// low byte is overwritten with a tag.
struct Rec50 {
    float m_time;       // +0x00
    u8 m_pad04[0x2C];    // +0x04..+0x2F
    float m_30;         // +0x30
    float m_34;         // +0x34
    float m_38;         // +0x38
    float m_3c;         // +0x3C
    float m_40;         // +0x40
    u8 m_pad44[0x0C];    // +0x44..+0x4F
};
DECOMP_SIZE_ASSERT(Rec50, 0x50);
DECOMP_OFFSET_ASSERT(Rec50, m_time, 0x00);
DECOMP_OFFSET_ASSERT(Rec50, m_30, 0x30);
DECOMP_OFFSET_ASSERT(Rec50, m_34, 0x34);
DECOMP_OFFSET_ASSERT(Rec50, m_38, 0x38);
DECOMP_OFFSET_ASSERT(Rec50, m_3c, 0x3C);
DECOMP_OFFSET_ASSERT(Rec50, m_40, 0x40);

// ---------------------------------------------------------------------------
// Constructor holder whose quad is zeroed twice: once inline, once through
// QuadA::Clear.
// ---------------------------------------------------------------------------
struct QuadHolder {
    QuadA m_q;          // +0x00
    QuadHolder();
};
DECOMP_OFFSET_ASSERT(QuadHolder, m_q, 0x00);

// ---------------------------------------------------------------------------
// Allocator interface reached through a vtable; slot 4 (offset 0x10) frees a
// run of bytes.
// ---------------------------------------------------------------------------
struct AllocBase {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void Free(void* p, u32 size);
};

// Release helpers that scale a count and tail-call Free.
struct AllocObj : AllocBase {
    void Release12(void* p, int count);
    void Release8(void* p, int count);
};

// Pointer + bit-tagged size + one reserved word, released through AllocBase.
struct BufObj {
    void* m_ptr;        // +0x00
    u32 m_used;         // +0x04
    u32 m_flags;        // +0x08
    void Release(AllocBase* alloc);
    void ReleaseGlobalA();
    void ReleaseGlobalB();
};
DECOMP_OFFSET_ASSERT(BufObj, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(BufObj, m_used, 0x04);
DECOMP_OFFSET_ASSERT(BufObj, m_flags, 0x08);

// ---------------------------------------------------------------------------
// Timer-ish record header with a 0x30-byte prefix followed by a variable
// payload array (0x130-byte stride per index).
// ---------------------------------------------------------------------------
struct Rec130 {
    float m_time;       // +0x00
    u16 m_index;        // +0x04
    u16 m_pad06;        // +0x06
    u32 m_size;         // +0x08
    float m_a;          // +0x0C
    float m_b;          // +0x10
    u8 m_pad14[0x1C];    // +0x14..+0x2F
    void Begin(int index, const u32* src, float a, float b);
};
DECOMP_OFFSET_ASSERT(Rec130, m_time, 0x00);
DECOMP_OFFSET_ASSERT(Rec130, m_index, 0x04);
DECOMP_OFFSET_ASSERT(Rec130, m_size, 0x08);
DECOMP_OFFSET_ASSERT(Rec130, m_a, 0x0C);
DECOMP_OFFSET_ASSERT(Rec130, m_b, 0x10);

// ---------------------------------------------------------------------------
// 0xC0-byte reset object: header block, 24 floats, tail block.
// ---------------------------------------------------------------------------
struct C0Obj {
    Block48 m_hdr;      // +0x00..+0x2F
    float m_f[24];      // +0x30..+0x8F
    Block48 m_tail;     // +0x90..+0xBF
    void Reset();
};
DECOMP_SIZE_ASSERT(C0Obj, 0xC0);
DECOMP_OFFSET_ASSERT(C0Obj, m_hdr, 0x00);
DECOMP_OFFSET_ASSERT(C0Obj, m_f, 0x30);
DECOMP_OFFSET_ASSERT(C0Obj, m_tail, 0x90);

// ---------------------------------------------------------------------------
// 0x30-byte element whose first 0x10 bytes are a word block.
// ---------------------------------------------------------------------------
struct Elem30 {
    Word4 m_w;         // +0x00..+0x0F
    u8 m_pad10[0x20];    // +0x10..+0x2F
};
DECOMP_SIZE_ASSERT(Elem30, 0x30);

// ---------------------------------------------------------------------------
// Flagged element list with a parallel 0x30-byte data array.
// ---------------------------------------------------------------------------
struct SelObj {
    u8 m_pad00[0x18];    // +0x00..+0x17
    Item8* m_items;     // +0x18
    s32 m_count;        // +0x1C
    u8 m_pad20[0x04];    // +0x20..+0x23
    Elem30* m_data;     // +0x24
};
DECOMP_OFFSET_ASSERT(SelObj, m_items, 0x18);
DECOMP_OFFSET_ASSERT(SelObj, m_count, 0x1C);
DECOMP_OFFSET_ASSERT(SelObj, m_data, 0x24);

// ---------------------------------------------------------------------------
// Signed word array plus count.
// ---------------------------------------------------------------------------
struct WordArrA {
    u8 m_pad00[0x10];    // +0x00..+0x0F
    s16* m_array;       // +0x10
    s32 m_count;        // +0x14
};
DECOMP_OFFSET_ASSERT(WordArrA, m_array, 0x10);
DECOMP_OFFSET_ASSERT(WordArrA, m_count, 0x14);

// Upper bound word checked against each array element.
struct LimitA {
    u8 m_pad00[0x1c];    // +0x00..+0x1B
    s32 m_limit;        // +0x1C
};
DECOMP_OFFSET_ASSERT(LimitA, m_limit, 0x1C);

// ---------------------------------------------------------------------------
// Plain 8-byte pair (float bits + word) with no user copy constructor.
// ---------------------------------------------------------------------------
struct Pair8 {
    float m_f;          // +0x00
    s32 m_i;            // +0x04
};
DECOMP_SIZE_ASSERT(Pair8, 0x08);
DECOMP_OFFSET_ASSERT(Pair8, m_f, 0x00);
DECOMP_OFFSET_ASSERT(Pair8, m_i, 0x04);

// ---------------------------------------------------------------------------
// Packed 2-bit field setter over one byte.
// ---------------------------------------------------------------------------
struct BitFieldA {
    u8 m_byte;          // +0x00
    void SetField(int index, u8 value);
};
DECOMP_OFFSET_ASSERT(BitFieldA, m_byte, 0x00);

// ---------------------------------------------------------------------------
// Element array plus count, searched for a key word.
// ---------------------------------------------------------------------------
struct ElemArr {
    Elem12* m_array;    // +0x00
    s32 m_count;        // +0x04
    s32 IndexOf(u32 key);
    s32 FindValue(u32 key);
    s32 FindValue2(u32 key);
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(ElemArr, m_array, 0x00);
DECOMP_OFFSET_ASSERT(ElemArr, m_count, 0x04);

// ---------------------------------------------------------------------------
// Three words copied out to a caller buffer.
// ---------------------------------------------------------------------------
struct Words3 {
    u32 m_v[3];         // +0x00..+0x08
    void CopyTo(u32* dst);
};
DECOMP_SIZE_ASSERT(Words3, 0x0C);

// ---------------------------------------------------------------------------
// 0x20-byte record pushed through a pointer to the write cursor: two quads
// whose first word doubles as a float time and a tag byte.
// ---------------------------------------------------------------------------
struct Rec32 {
    Quad m_a;           // +0x00
    Quad m_b;           // +0x10
};
DECOMP_SIZE_ASSERT(Rec32, 0x20);
DECOMP_OFFSET_ASSERT(Rec32, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Rec32, m_b, 0x10);

} // namespace exe_av
