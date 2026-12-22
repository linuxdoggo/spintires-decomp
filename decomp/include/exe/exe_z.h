#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00720000..0x0073ffff leaf/helper blocks (unit exe/exe_z).
//
// Standard-ABI leaves recovered from the retail exe. The exe has no PE
// .reloc section, so data references are pinned with explicit // RELOC:
// lines (see exe_z.cpp).
// ---------------------------------------------------------------------------

namespace exe_z {

// ---------------------------------------------------------------------------
// Small objects whose +0x04 word is reset to zero.
// ---------------------------------------------------------------------------
struct Obj04A {
    u8 m_pad00[0x04];    // +0x00..+0x03
    s32 m_value;         // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Obj04A, m_value, 0x04);

struct Obj04B {
    u8 m_pad00[0x04];    // +0x00..+0x03
    s32 m_value;         // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Obj04B, m_value, 0x04);

// ---------------------------------------------------------------------------
// Byte count at +0x02 scaled by 64.
// ---------------------------------------------------------------------------
struct Obj02 {
    u8 m_pad00[0x02];    // +0x00..+0x01
    u8 m_count;          // +0x02
    int GetScaled() const;
};
DECOMP_OFFSET_ASSERT(Obj02, m_count, 0x02);

// ---------------------------------------------------------------------------
// 8-byte elements at +0x04, indexed by the byte at +0x02.
// ---------------------------------------------------------------------------
struct Item8 {
    u8 m_data[8];
};

struct ObjCount8 {
    u8 m_pad00[0x02];    // +0x00..+0x01
    u8 m_count;          // +0x02
    u8 m_pad03;          // +0x03
    Item8 m_items[1];    // +0x04
    Item8* GetAt();
};
DECOMP_OFFSET_ASSERT(ObjCount8, m_count, 0x02);
DECOMP_OFFSET_ASSERT(ObjCount8, m_items, 0x04);

// ---------------------------------------------------------------------------
// Flag word at +0x08, masked to the low 30 bits.
// ---------------------------------------------------------------------------
struct ObjMask8A {
    u8 m_pad00[0x08];    // +0x00..+0x07
    u32 m_flags;         // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(ObjMask8A, m_flags, 0x08);

struct ObjMask8B {
    u8 m_pad00[0x08];    // +0x00..+0x07
    u32 m_flags;         // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(ObjMask8B, m_flags, 0x08);

// ---------------------------------------------------------------------------
// One-word setters (int and byte variants).
// ---------------------------------------------------------------------------
struct ObjSetA {
    s32 m_value;         // +0x00
    void Set(s32 v);
};
DECOMP_OFFSET_ASSERT(ObjSetA, m_value, 0x00);

struct ObjSetB {
    u8 m_value;          // +0x00
    void Set(u8 v);
};
DECOMP_OFFSET_ASSERT(ObjSetB, m_value, 0x00);

struct ObjSetC {
    s32 m_value;         // +0x00
    void Set(s32 v);
};
DECOMP_OFFSET_ASSERT(ObjSetC, m_value, 0x00);

// ---------------------------------------------------------------------------
// Reset helpers that return the object pointer.
// ---------------------------------------------------------------------------
struct ObjRetA {
    s32 m_value;         // +0x00
    ObjRetA* Clear();
};
DECOMP_OFFSET_ASSERT(ObjRetA, m_value, 0x00);

struct ObjRetB {
    u8 m_pad00[0x10];     // +0x00..+0x0f
    s32 m_value;         // +0x10
    ObjRetB* Clear();
};
DECOMP_OFFSET_ASSERT(ObjRetB, m_value, 0x10);

// ---------------------------------------------------------------------------
// 4-byte element array at +0x00.
// ---------------------------------------------------------------------------
struct ObjAt4 {
    s32 m_items[1];      // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(ObjAt4, m_items, 0x00);

// ---------------------------------------------------------------------------
// Word setter at +0x14.
// ---------------------------------------------------------------------------
struct Obj14 {
    u8 m_pad00[0x14];    // +0x00..+0x13
    s32 m_value;         // +0x14
    void Set(s32 v);
};
DECOMP_OFFSET_ASSERT(Obj14, m_value, 0x14);

// ---------------------------------------------------------------------------
// (begin, count) vector of 4-byte elements; Last() = &begin[count - 1].
// ---------------------------------------------------------------------------
struct ObjVec {
    s32* m_begin;        // +0x00
    s32 m_count;         // +0x04
    s32* Last();
};
DECOMP_OFFSET_ASSERT(ObjVec, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(ObjVec, m_count, 0x04);

// ---------------------------------------------------------------------------
// Count at +0x04 decremented by an argument.
// ---------------------------------------------------------------------------
struct Obj04C {
    u8 m_pad00[0x04];    // +0x00..+0x03
    s32 m_count;         // +0x04
    void Sub(s32 n);
};
DECOMP_OFFSET_ASSERT(Obj04C, m_count, 0x04);

// ---------------------------------------------------------------------------
// Accumulator: value += n * -48.
// ---------------------------------------------------------------------------
struct ObjAdd {
    s32 m_value;         // +0x00
    void AddScaled(s32 n);
};
DECOMP_OFFSET_ASSERT(ObjAdd, m_value, 0x00);

// ---------------------------------------------------------------------------
// 8-byte-element array at +0x00 (four separate ICF-like accessor owners).
// ---------------------------------------------------------------------------
struct Item8B {
    u8 m_data[8];
};

struct ObjElem8A {
    Item8B* m_items;     // +0x00
    Item8B* At(int index);
};
DECOMP_OFFSET_ASSERT(ObjElem8A, m_items, 0x00);

struct ObjElem8B {
    Item8B* m_items;     // +0x00
    Item8B* At(int index);
};
DECOMP_OFFSET_ASSERT(ObjElem8B, m_items, 0x00);

struct ObjElem8C {
    Item8B* m_items;     // +0x00
    Item8B* At(int index);
};
DECOMP_OFFSET_ASSERT(ObjElem8C, m_items, 0x00);

struct ObjElem8D {
    Item8B* m_items;     // +0x00
    Item8B* At(int index);
};
DECOMP_OFFSET_ASSERT(ObjElem8D, m_items, 0x00);

// ---------------------------------------------------------------------------
// 4-byte-element array at +0x00.
// ---------------------------------------------------------------------------
struct ObjElem4 {
    s32* m_items;        // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(ObjElem4, m_items, 0x00);

// ---------------------------------------------------------------------------
// 64-byte table; At(i) = &table[i + 0x73].
// ---------------------------------------------------------------------------
struct Item64 {
    u8 m_data[0x40];
};

struct ObjTable64 {
    Item64 m_table[1];   // +0x00
    Item64* At(char index);
};
DECOMP_OFFSET_ASSERT(ObjTable64, m_table, 0x00);

// ---------------------------------------------------------------------------
// Small-string object: pointer at +0x00, inline buffer at +0x10.
// IsInline() writes its answer through an out pointer.
// ---------------------------------------------------------------------------
struct ObjSSO {
    void* m_ptr;         // +0x00
    u8 m_pad04[0x0C];    // +0x04..+0x0f
    u8 m_buffer[1];      // +0x10
    void IsInline(bool* result) const;
};
DECOMP_OFFSET_ASSERT(ObjSSO, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(ObjSSO, m_buffer, 0x10);

// ---------------------------------------------------------------------------
// (begin, count) vector of 8-byte elements; Grow(n) returns the old end and
// advances the count by n.
// ---------------------------------------------------------------------------
struct ObjGrow8A {
    Item8B* m_begin;     // +0x00
    s32 m_count;         // +0x04
    Item8B* Grow(s32 n);
};
DECOMP_OFFSET_ASSERT(ObjGrow8A, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(ObjGrow8A, m_count, 0x04);

struct ObjGrow8B {
    Item8B* m_begin;     // +0x00
    s32 m_count;         // +0x04
    Item8B* Grow(s32 n);
};
DECOMP_OFFSET_ASSERT(ObjGrow8B, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(ObjGrow8B, m_count, 0x04);

// ---------------------------------------------------------------------------
// Three-byte object; Compute() = 4 + (b0 + b1 + 4*b2) * 5.
// ---------------------------------------------------------------------------
struct ObjHash {
    u8 m_b0;             // +0x00
    u8 m_b1;             // +0x01
    u8 m_b2;             // +0x02
    int Compute() const;
};
DECOMP_OFFSET_ASSERT(ObjHash, m_b0, 0x00);
DECOMP_OFFSET_ASSERT(ObjHash, m_b1, 0x01);
DECOMP_OFFSET_ASSERT(ObjHash, m_b2, 0x02);

// ---------------------------------------------------------------------------
// 16-byte value copied in from a source at +0x00 / out to a destination at
// +0x10.
// ---------------------------------------------------------------------------
struct ObjCopy16 {
    s32 m_v[4];          // +0x00
    void CopyFrom(const ObjCopy16* src);
};
DECOMP_OFFSET_ASSERT(ObjCopy16, m_v, 0x00);

struct ObjCopy16B {
    u8 m_pad00[0x10];     // +0x00..+0x0f
    s32 m_v[4];          // +0x10
    void Set(const s32* src);
};
DECOMP_OFFSET_ASSERT(ObjCopy16B, m_v, 0x10);

// ---------------------------------------------------------------------------
// (pointer, count) pair with element-wise equality.
// ---------------------------------------------------------------------------
struct ObjPair {
    s32* m_ptr;          // +0x00
    s32 m_count;         // +0x04
    int Equals(const ObjPair* other) const;
};
DECOMP_OFFSET_ASSERT(ObjPair, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(ObjPair, m_count, 0x04);

// ---------------------------------------------------------------------------
// Three-word initializers returning the object pointer (thiscall, ret N).
// ---------------------------------------------------------------------------
struct ObjTripleA {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
    u32 m_c;             // +0x08
    ObjTripleA* Init(s32 a, s32 b, u32 c);
};
DECOMP_OFFSET_ASSERT(ObjTripleA, m_a, 0x00);
DECOMP_OFFSET_ASSERT(ObjTripleA, m_b, 0x04);
DECOMP_OFFSET_ASSERT(ObjTripleA, m_c, 0x08);

struct ObjTripleB {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
    u32 m_c;             // +0x08
    ObjTripleB* Init(s32 a, s32 b, u32 c);
};
DECOMP_OFFSET_ASSERT(ObjTripleB, m_a, 0x00);
DECOMP_OFFSET_ASSERT(ObjTripleB, m_b, 0x04);
DECOMP_OFFSET_ASSERT(ObjTripleB, m_c, 0x08);

struct ObjTripleC {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
    u32 m_c;             // +0x08
    ObjTripleC* Init(s32 a, s32 b, u32 c);
};
DECOMP_OFFSET_ASSERT(ObjTripleC, m_a, 0x00);
DECOMP_OFFSET_ASSERT(ObjTripleC, m_b, 0x04);
DECOMP_OFFSET_ASSERT(ObjTripleC, m_c, 0x08);

struct ObjTripleD {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
    u32 m_c;             // +0x08
    ObjTripleD* Init(s32 a, s32 b, u32 c);
};
DECOMP_OFFSET_ASSERT(ObjTripleD, m_a, 0x00);
DECOMP_OFFSET_ASSERT(ObjTripleD, m_b, 0x04);
DECOMP_OFFSET_ASSERT(ObjTripleD, m_c, 0x08);

struct ObjTripleE {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
    u32 m_c;             // +0x08
    ObjTripleE* Init(s32 a, s32 b, u32 c);
};
DECOMP_OFFSET_ASSERT(ObjTripleE, m_a, 0x00);
DECOMP_OFFSET_ASSERT(ObjTripleE, m_b, 0x04);
DECOMP_OFFSET_ASSERT(ObjTripleE, m_c, 0x08);

// ---------------------------------------------------------------------------
// Float-vector setters.
// ---------------------------------------------------------------------------
struct ObjF3 {
    u8 m_pad00[0x10];    // +0x00..+0x0f
    float m_x;           // +0x10
    float m_y;           // +0x14
    float m_z;           // +0x18
    void SetVec3(const float* v);
};
DECOMP_OFFSET_ASSERT(ObjF3, m_x, 0x10);
DECOMP_OFFSET_ASSERT(ObjF3, m_y, 0x14);
DECOMP_OFFSET_ASSERT(ObjF3, m_z, 0x18);

struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
};

struct ObjF4 {
    u8 m_pad00[0x10];    // +0x00..+0x0f
    Vec3i m_v;           // +0x10
    float m_w;           // +0x1c
    void Set(const Vec3i* v, float w);
};
DECOMP_OFFSET_ASSERT(ObjF4, m_v, 0x10);
DECOMP_OFFSET_ASSERT(ObjF4, m_w, 0x1c);

// ---------------------------------------------------------------------------
// 80-byte record table at +0x16b0, with 32-bit fields at several offsets.
// ---------------------------------------------------------------------------
struct Elem80 {
    u8 m_pad00[0x0C];    // +0x00..+0x0b
    s32 m_f0C;           // +0x0c
    s32 m_f10;           // +0x10
    s32 m_f14;           // +0x14
    u8 m_pad18[0x04];    // +0x18..+0x1b
    s32 m_f1C;           // +0x1c
    s32 m_f20;           // +0x20
    u8 m_pad24[0x08];    // +0x24..+0x2b
    s32 m_f2C;           // +0x2c
    s32 m_f30;           // +0x30
    u8 m_pad34[0x1C];    // +0x34..+0x4f
};
DECOMP_SIZE_ASSERT(Elem80, 0x50);

struct Obj16B0 {
    u8 m_pad00[0x16B0];  // +0x0000..+0x16af
    Elem80 m_table[1];   // +0x16b0
    s32 Get0C(int index) const;
    s32 Get10(int index) const;
    s32 Get14(int index) const;
    s32 Get1C(int index) const;
    s32 Get20(int index) const;
    s32 Get2C(int index) const;
    s32 Get30(int index) const;
};
DECOMP_OFFSET_ASSERT(Obj16B0, m_table, 0x16B0);

// ---------------------------------------------------------------------------
// Two-address initializer: +0x14 then +0x00.
// ---------------------------------------------------------------------------
struct ObjTwoPtr {
    void* m_p0;          // +0x00
    u8 m_pad04[0x10];    // +0x04..+0x13
    void* m_p14;         // +0x14
    void Init();
};
DECOMP_OFFSET_ASSERT(ObjTwoPtr, m_p0, 0x00);
DECOMP_OFFSET_ASSERT(ObjTwoPtr, m_p14, 0x14);

// ---------------------------------------------------------------------------
// Generic object layout used by the small constructors below: a vtable-like
// word at +0x00 and 16/32-bit fields at +0x06..+0x10.
// ---------------------------------------------------------------------------
struct CtorSmall {
    void* m_p0;          // +0x00
    u8 m_pad04[0x02];    // +0x04..+0x05
    u16 m_f6;            // +0x06
    s32 m_f8;            // +0x08
    u16 m_fC;            // +0x0c
    u16 m_fE;            // +0x0e
    u16 m_f10;           // +0x10
    CtorSmall* InitA(s32 a);
    CtorSmall* InitB(s32 a);
    CtorSmall* InitC(s32 a, s32 b, s32 c, s32 d);
    CtorSmall* InitD(s32 a, s32 b, s32 c, s32 d);
    CtorSmall* InitE(s32 a);
    CtorSmall* InitF(s32 a, s32 b, s32 c, s32 d);
    CtorSmall* InitG();
};
DECOMP_OFFSET_ASSERT(CtorSmall, m_f6, 0x06);
DECOMP_OFFSET_ASSERT(CtorSmall, m_f8, 0x08);
DECOMP_OFFSET_ASSERT(CtorSmall, m_fC, 0x0c);
DECOMP_OFFSET_ASSERT(CtorSmall, m_fE, 0x0e);
DECOMP_OFFSET_ASSERT(CtorSmall, m_f10, 0x10);
DECOMP_SIZE_ASSERT(CtorSmall, 0x14);

// ---------------------------------------------------------------------------
// Constructor with a float at +0x10 and an address at +0x14.
// ---------------------------------------------------------------------------
struct CtorF10 {
    void* m_p0;          // +0x00
    u8 m_pad04[0x02];    // +0x04..+0x05
    u16 m_f6;            // +0x06
    s32 m_f8;            // +0x08
    s32 m_fC;            // +0x0c
    float m_f10;         // +0x10
    void* m_f14;         // +0x14
    CtorF10* Init(float v);
};
DECOMP_OFFSET_ASSERT(CtorF10, m_f10, 0x10);
DECOMP_OFFSET_ASSERT(CtorF10, m_f14, 0x14);
DECOMP_SIZE_ASSERT(CtorF10, 0x18);

// ---------------------------------------------------------------------------
// Wide object with floats around +0x3030..+0x3054 and a word at +0x3080.
// ---------------------------------------------------------------------------
struct CtorWide {
    void* m_p0;          // +0x0000
    void* m_p4;          // +0x0004
    u8 m_pad08[0x08];    // +0x0008..+0x000f
    u8 m_buf[1];         // +0x0010
    u8 m_pad11[0x301F];  // +0x0011..+0x302f
    float m_f3030;       // +0x3030
    u8 m_pad3034[0x1C];  // +0x3034..+0x304f
    float m_f3050;       // +0x3050
    float m_f3054;       // +0x3054
    u8 m_pad3058[0x28];  // +0x3058..+0x307f
    s32 m_f3080;         // +0x3080
    CtorWide* InitB(void* v);
    CtorWide* InitC(void* v);
    void InitA();
};
DECOMP_OFFSET_ASSERT(CtorWide, m_f3030, 0x3030);
DECOMP_OFFSET_ASSERT(CtorWide, m_f3050, 0x3050);
DECOMP_OFFSET_ASSERT(CtorWide, m_f3054, 0x3054);
DECOMP_OFFSET_ASSERT(CtorWide, m_f3080, 0x3080);

// ---------------------------------------------------------------------------
// Inline-buffer vector: pointer to the inline buffer at +0x0c, a count and a
// capability word with the high bit set.
// ---------------------------------------------------------------------------
struct InlineVecA {
    s32* m_ptr;          // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    s32 m_inline[1];     // +0x0c
    InlineVecA* Init(s32 n);
};
DECOMP_OFFSET_ASSERT(InlineVecA, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(InlineVecA, m_count, 0x04);
DECOMP_OFFSET_ASSERT(InlineVecA, m_flags, 0x08);
DECOMP_OFFSET_ASSERT(InlineVecA, m_inline, 0x0c);

struct InlineVecB {
    s32* m_ptr;          // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    s32 m_inline[1];     // +0x0c
    InlineVecB* Init(s32 n);
};
DECOMP_OFFSET_ASSERT(InlineVecB, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(InlineVecB, m_count, 0x04);
DECOMP_OFFSET_ASSERT(InlineVecB, m_flags, 0x08);
DECOMP_OFFSET_ASSERT(InlineVecB, m_inline, 0x0c);

struct InlineVecC {
    s32* m_ptr;          // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    s32 m_inline[1];     // +0x0c
    InlineVecC* Init(s32 n);
};
DECOMP_OFFSET_ASSERT(InlineVecC, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(InlineVecC, m_count, 0x04);
DECOMP_OFFSET_ASSERT(InlineVecC, m_flags, 0x08);
DECOMP_OFFSET_ASSERT(InlineVecC, m_inline, 0x0c);

// ---------------------------------------------------------------------------
// 10-byte record table at +0x1c50, two-level byte accessor.
// ---------------------------------------------------------------------------
struct Elem10 {
    u8 m_data[10];
};

struct Obj1C50 {
    u8 m_pad00[0x1C50];  // +0x00..+0x1c4f
    Elem10 m_table[1];   // +0x1c50
    u8 Get(int a, int b) const;
};
DECOMP_OFFSET_ASSERT(Obj1C50, m_table, 0x1C50);

// ---------------------------------------------------------------------------
// Word at +0x00, count at +0x08.
// ---------------------------------------------------------------------------
struct ObjWord8 {
    u16 m_f0;            // +0x00
    u8 m_pad02[0x06];    // +0x02..+0x07
    s32 m_f8;            // +0x08
    int Get(int i) const;
};
DECOMP_OFFSET_ASSERT(ObjWord8, m_f0, 0x00);
DECOMP_OFFSET_ASSERT(ObjWord8, m_f8, 0x08);

// ---------------------------------------------------------------------------
// Nine-word value with a whole-value copy-in.
// ---------------------------------------------------------------------------
struct Obj9 {
    s32 m_v[9];          // +0x00
    Obj9* CopyFrom(const Obj9* src);
};
DECOMP_OFFSET_ASSERT(Obj9, m_v, 0x00);

// ---------------------------------------------------------------------------
// 16-byte integer vector, three-float vector, float mix object.
// ---------------------------------------------------------------------------
struct Vec4i {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
};

struct ObjMix {
    Vec4i m_a;           // +0x00
    Vec3i m_b;           // +0x10
    float m_w;           // +0x1c
    void Set(const Vec4i* a, const Vec3i* b, float w);
};
DECOMP_OFFSET_ASSERT(ObjMix, m_a, 0x00);
DECOMP_OFFSET_ASSERT(ObjMix, m_b, 0x10);
DECOMP_OFFSET_ASSERT(ObjMix, m_w, 0x1c);

// ---------------------------------------------------------------------------
// Four-float vector with a scaled subtract.
// ---------------------------------------------------------------------------
struct Vec4 {
    float x;
    float y;
    float z;
    float w;
    void SubMul(const float* s, const Vec4* a);
};

// ---------------------------------------------------------------------------
// Vtable-like objects initialized by out-of-line cdecl helpers.
// ---------------------------------------------------------------------------
typedef void (*FuncPtr)();

struct VtObj20 {
    FuncPtr m_p0;        // +0x00
    FuncPtr m_p4;        // +0x04
    FuncPtr m_p8;        // +0x08
    FuncPtr m_pC;        // +0x0c
    u8 m_b10;            // +0x10
    u8 m_b11;            // +0x11
};
DECOMP_SIZE_ASSERT(VtObj20, 0x14);

struct VtObj34 {
    FuncPtr m_p0;        // +0x00
    FuncPtr m_p4;        // +0x04
    FuncPtr m_p8;        // +0x08
    FuncPtr m_pC;        // +0x0c
    FuncPtr m_p10;       // +0x10
    FuncPtr m_p14;       // +0x14
    FuncPtr m_p18;       // +0x18
    u8 m_pad1C[0x08];    // +0x1c..+0x23
    FuncPtr m_p24;       // +0x24
    FuncPtr m_p28;       // +0x28
    u8 m_pad2C[0x08];    // +0x2c..+0x33
    u8 m_b34;            // +0x34
};
DECOMP_OFFSET_ASSERT(VtObj34, m_p24, 0x24);
DECOMP_OFFSET_ASSERT(VtObj34, m_p28, 0x28);
DECOMP_OFFSET_ASSERT(VtObj34, m_b34, 0x34);
DECOMP_SIZE_ASSERT(VtObj34, 0x38);

struct VtObj10 {
    FuncPtr m_p0;        // +0x00
    FuncPtr m_p4;        // +0x04
    FuncPtr m_p8;        // +0x08
    FuncPtr m_pC;        // +0x0c
};
DECOMP_SIZE_ASSERT(VtObj10, 0x10);

// ---------------------------------------------------------------------------
// Matrix-like object: 4x4 float rows at +0x20..+0x5c, a scratch vector at
// +0xc0..+0xcc and four dot products at +0xd0..+0xdc.
// ---------------------------------------------------------------------------
struct MatObj {
    u8 m_pad00[0x20];    // +0x00..+0x1f
    Vec4 m_row2;         // +0x20
    Vec4 m_row3;         // +0x30
    Vec4 m_row4;         // +0x40
    Vec4 m_row5;         // +0x50
    u8 m_pad60[0x60];    // +0x60..+0xbf
    Vec4 m_c;            // +0xc0
    Vec4 m_d;            // +0xd0
    void Update();
};
DECOMP_OFFSET_ASSERT(MatObj, m_row2, 0x20);
DECOMP_OFFSET_ASSERT(MatObj, m_row5, 0x50);
DECOMP_OFFSET_ASSERT(MatObj, m_c, 0xc0);
DECOMP_OFFSET_ASSERT(MatObj, m_d, 0xd0);

// ---------------------------------------------------------------------------
// Chain node: payload at +0x04, next link at +0x0c.
// ---------------------------------------------------------------------------
struct Node34 {
    u8 m_pad00[0x04];    // +0x00..+0x03
    s32 m_value;         // +0x04
    u8 m_pad08[0x04];    // +0x08..+0x0b
    Node34* m_next;      // +0x0c
};
DECOMP_OFFSET_ASSERT(Node34, m_value, 0x04);
DECOMP_OFFSET_ASSERT(Node34, m_next, 0x0c);

// ---------------------------------------------------------------------------
// Dual view over the same table base: 32-byte records indexed by (a + 0xd)
// and 20-byte records indexed by a byte value + 0x7c.
// ---------------------------------------------------------------------------
struct Elem32 {
    u8 m_data[0x20];
};

struct Elem20 {
    u8 m_data[0x14];
};

union TableView {
    Elem32 m_rec32[1];
    Elem20 m_rec20[1];
};

struct ObjDual {
    TableView m_table;   // +0x00
    void Get(u8* out, int a, int b) const;
};
DECOMP_OFFSET_ASSERT(ObjDual, m_table, 0x00);

} // namespace exe_z
