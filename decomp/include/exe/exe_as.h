#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00980000..0x0099ffff leaf helpers (unit exe/exe_as).
// This range is Havok physics collector/array code (hkp*/hkcd* classes; the
// vtable addresses referenced below are identified in analysis RTTI).
// ---------------------------------------------------------------------------

namespace exe_as {

// ---------------------------------------------------------------------------
// Element types used by the hkArray-style containers below.
// ---------------------------------------------------------------------------
struct Elem12 {
    int m0;
    int m1;
    int m2;
};
DECOMP_SIZE_ASSERT(Elem12, 12);

struct Elem20 {
    int m0;
    int m1;
    int m2;
    int m3;
    int m4;
};
DECOMP_SIZE_ASSERT(Elem20, 20);

struct Elem80 {
    int m0[20];
};
DECOMP_SIZE_ASSERT(Elem80, 80);

// ---------------------------------------------------------------------------
// Havok hkArray-style header: data pointer, size, capacity with flags
// (the top two bits of the capacity word are flags; 0x80000000 = owned).
// ---------------------------------------------------------------------------
struct Array12 {
    Elem12* m_data;           // +0x00
    int m_size;               // +0x04
    int m_capacityAndFlags;   // +0x08
    Array12();
    Elem12* GetAt(int index);
    u32 GetCapacity() const;
    bool* IsEmpty(bool* out) const;
    void SetSizeZero();
};
DECOMP_OFFSET_ASSERT(Array12, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Array12, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Array12, m_capacityAndFlags, 0x08);

struct Array20A {
    Elem20* m_data;           // +0x00
    int m_size;               // +0x04
    int m_capacityAndFlags;   // +0x08
    Array20A();
    Elem20* GetAt(int index);
    u32 GetCapacity() const;
    void SetSizeZero();
};
DECOMP_OFFSET_ASSERT(Array20A, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Array20A, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Array20A, m_capacityAndFlags, 0x08);

struct Array80 {
    Elem80* m_data;           // +0x00
    int m_size;               // +0x04
    int m_capacityAndFlags;   // +0x08
    Array80();
    Elem80* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Array80, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Array80, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Array80, m_capacityAndFlags, 0x08);

struct Array8 {
    int* m_data;              // +0x00
    int m_size;               // +0x04
    int m_capacityAndFlags;   // +0x08
    Array8();
    void SetSizeZero();
};
DECOMP_OFFSET_ASSERT(Array8, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Array8, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Array8, m_capacityAndFlags, 0x08);

struct Array16 {
    int* m_data;              // +0x00
    int m_size;               // +0x04
    int m_capacityAndFlags;   // +0x08
    Array16();
    u32 GetCapacity() const;
    void SetSizeZero();
};
DECOMP_OFFSET_ASSERT(Array16, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Array16, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Array16, m_capacityAndFlags, 0x08);

struct Array4 {
    int* m_data;              // +0x00
    int m_size;               // +0x04
    int m_capacityAndFlags;   // +0x08
    Array4();
    u32 GetCapacity() const;
    void SetSizeZero();
};
DECOMP_OFFSET_ASSERT(Array4, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Array4, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Array4, m_capacityAndFlags, 0x08);

struct Array20B {
    Elem20* m_data;           // +0x00
    int m_size;               // +0x04
    int m_capacityAndFlags;   // +0x08
    Array20B();
    Elem20* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Array20B, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Array20B, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Array20B, m_capacityAndFlags, 0x08);

// ---------------------------------------------------------------------------
// Bit-field word at +0x0C.
// ---------------------------------------------------------------------------
struct Flags16 {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    u16 m_flags;        // +0x0C
    void SetFlag800();
};
DECOMP_OFFSET_ASSERT(Flags16, m_flags, 0x0C);

// ---------------------------------------------------------------------------
// Float member at +0x04 initialised from a global constant.
// ---------------------------------------------------------------------------
struct Float4 {
    u8 m_pad00[0x04];   // +0x00..+0x03
    float m_value;      // +0x04
    Float4();
};
DECOMP_OFFSET_ASSERT(Float4, m_value, 0x04);

// ---------------------------------------------------------------------------
// Object whose first word is a vtable pointer.
// ---------------------------------------------------------------------------
struct VtblAt0 {
    void* m_vtable;     // +0x00
    VtblAt0();
};
DECOMP_OFFSET_ASSERT(VtblAt0, m_vtable, 0x00);

// ---------------------------------------------------------------------------
// Byte value compared against an argument.
// ---------------------------------------------------------------------------
struct ByteValue {
    u8 m_value;         // +0x00
    bool* IsNot(bool* out, u8 value) const;
    bool* IsNot2(bool* out, u8 value) const;
};
DECOMP_OFFSET_ASSERT(ByteValue, m_value, 0x00);

// ---------------------------------------------------------------------------
// Pointer range (begin at +0x00, end at +0x0C).
// ---------------------------------------------------------------------------
struct Range0C {
    int m_begin;        // +0x00
    u8 m_pad04[0x08];   // +0x04..+0x0B
    int m_end;          // +0x0C
    bool* IsNotEmpty(bool* out) const;
};
DECOMP_OFFSET_ASSERT(Range0C, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(Range0C, m_end, 0x0C);


// ---------------------------------------------------------------------------
// Float at +0 followed by a 3-word hkArray-like header at +0x04.
// ---------------------------------------------------------------------------
struct FloatArrayCtor {
    float m_f;          // +0x00
    int m_a;            // +0x04
    int m_b;            // +0x08
    int m_c;            // +0x0C
    FloatArrayCtor(bool b);
};
DECOMP_OFFSET_ASSERT(FloatArrayCtor, m_f, 0x00);
DECOMP_OFFSET_ASSERT(FloatArrayCtor, m_a, 0x04);
DECOMP_OFFSET_ASSERT(FloatArrayCtor, m_b, 0x08);
DECOMP_OFFSET_ASSERT(FloatArrayCtor, m_c, 0x0C);

// ---------------------------------------------------------------------------
// Vtable pointer at +0 followed by an hkArray-like header at +0x08.
// ---------------------------------------------------------------------------
struct VtblCtor2 {
    void* m_vtable;     // +0x00
    u8 m_pad04[0x04];   // +0x04
    int m_a;            // +0x08
    int m_b;            // +0x0C
    int m_c;            // +0x10
    VtblCtor2();
};
DECOMP_OFFSET_ASSERT(VtblCtor2, m_vtable, 0x00);
DECOMP_OFFSET_ASSERT(VtblCtor2, m_a, 0x08);
DECOMP_OFFSET_ASSERT(VtblCtor2, m_b, 0x0C);
DECOMP_OFFSET_ASSERT(VtblCtor2, m_c, 0x10);

// ---------------------------------------------------------------------------
// Two adjacent vtable pointers.
// ---------------------------------------------------------------------------
struct VtblPair {
    void* m_vtable0;    // +0x00
    void* m_vtable4;    // +0x04
    void Init();
};
DECOMP_OFFSET_ASSERT(VtblPair, m_vtable0, 0x00);
DECOMP_OFFSET_ASSERT(VtblPair, m_vtable4, 0x04);

struct VtblPair2 {
    void* m_vtable0;    // +0x00
    void* m_vtable4;    // +0x04
    void Init();
};
DECOMP_OFFSET_ASSERT(VtblPair2, m_vtable0, 0x00);
DECOMP_OFFSET_ASSERT(VtblPair2, m_vtable4, 0x04);

// ---------------------------------------------------------------------------
// Single int at +0.
// ---------------------------------------------------------------------------
struct IntAt0 {
    int m_value;        // +0x00
    void Set(int value);
    void Set2(int value);
    void Set3(int value);
};
DECOMP_OFFSET_ASSERT(IntAt0, m_value, 0x00);

// ---------------------------------------------------------------------------
// Collector with a float at +4 and ints at +8/+0xC/+0x10.
// ---------------------------------------------------------------------------
struct CollectorA {
    void* m_vtable;     // +0x00
    float m_f4;         // +0x04
    int m_8;            // +0x08
    int m_c;            // +0x0C
    int m_10;           // +0x10
    CollectorA(int a, int b);
};
DECOMP_OFFSET_ASSERT(CollectorA, m_vtable, 0x00);
DECOMP_OFFSET_ASSERT(CollectorA, m_f4, 0x04);
DECOMP_OFFSET_ASSERT(CollectorA, m_8, 0x08);
DECOMP_OFFSET_ASSERT(CollectorA, m_c, 0x0C);
DECOMP_OFFSET_ASSERT(CollectorA, m_10, 0x10);

// ---------------------------------------------------------------------------
// Positive-count predicate.
// ---------------------------------------------------------------------------
struct PosCheck {
    u8 m_pad00[0x10];   // +0x00..+0x0F
    int m_value;        // +0x10
    bool* IsPositive(bool* out) const;
};
DECOMP_OFFSET_ASSERT(PosCheck, m_value, 0x10);

// ---------------------------------------------------------------------------
// Collector with two vtable slots, an int at +0x28 and a float at +0x80.
// ---------------------------------------------------------------------------
struct CollectorB {
    void* m_vtable0;    // +0x00
    void* m_vtable4;    // +0x04
    u8 m_pad08[0x20];   // +0x08..+0x27
    int m_28;           // +0x28
    u8 m_pad2c[0x54];   // +0x2C..+0x7F
    float m_80;         // +0x80
    CollectorB();
};
DECOMP_OFFSET_ASSERT(CollectorB, m_vtable0, 0x00);
DECOMP_OFFSET_ASSERT(CollectorB, m_vtable4, 0x04);
DECOMP_OFFSET_ASSERT(CollectorB, m_28, 0x28);
DECOMP_OFFSET_ASSERT(CollectorB, m_80, 0x80);

struct CollectorC {
    void* m_vtable0;    // +0x00
    void* m_vtable4;    // +0x04
    u8 m_pad08[0x20];   // +0x08..+0x27
    int m_28;           // +0x28
    u8 m_pad2c[0x54];   // +0x2C..+0x7F
    float m_80;         // +0x80
    CollectorC();
};
DECOMP_OFFSET_ASSERT(CollectorC, m_vtable0, 0x00);
DECOMP_OFFSET_ASSERT(CollectorC, m_vtable4, 0x04);
DECOMP_OFFSET_ASSERT(CollectorC, m_28, 0x28);
DECOMP_OFFSET_ASSERT(CollectorC, m_80, 0x80);

// ---------------------------------------------------------------------------
// Three-word array headers with a flagged capacity word.
// ---------------------------------------------------------------------------
struct Set3A {
    int m0;             // +0x00
    int m1;             // +0x04
    int m2;             // +0x08
    Set3A(int a, int b, u32 c);
};
DECOMP_OFFSET_ASSERT(Set3A, m0, 0x00);
DECOMP_OFFSET_ASSERT(Set3A, m1, 0x04);
DECOMP_OFFSET_ASSERT(Set3A, m2, 0x08);

struct Set3B {
    int m0;             // +0x00
    int m1;             // +0x04
    int m2;             // +0x08
    Set3B(int a, int b, u32 c);
};
DECOMP_OFFSET_ASSERT(Set3B, m0, 0x00);
DECOMP_OFFSET_ASSERT(Set3B, m1, 0x04);
DECOMP_OFFSET_ASSERT(Set3B, m2, 0x08);

// ---------------------------------------------------------------------------
// Pointer at +4.
// ---------------------------------------------------------------------------
struct PtrClear {
    u8 m_pad00[0x04];   // +0x00..+0x03
    void* m_ptr;        // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(PtrClear, m_ptr, 0x04);


// ---------------------------------------------------------------------------
// Another adjacent-vtable pair (distinct class from VtblPair).
// ---------------------------------------------------------------------------
struct VtblPair3 {
    void* m_vtable0;    // +0x00
    void* m_vtable4;    // +0x04
    void Init();
};
DECOMP_OFFSET_ASSERT(VtblPair3, m_vtable0, 0x00);
DECOMP_OFFSET_ASSERT(VtblPair3, m_vtable4, 0x04);

// ---------------------------------------------------------------------------
// 0x2C-byte record with a trailing byte field at +0x20.
// ---------------------------------------------------------------------------
struct Rec2C {
    int m0;             // +0x00
    int m1;             // +0x04
    int m2;             // +0x08
    int m3;             // +0x0C
    int m4;             // +0x10
    int m5;             // +0x14
    int m6;             // +0x18
    int m7;             // +0x1C
    u8 m20;             // +0x20
    u8 m_pad21[0x03];   // +0x21..+0x23
    int m24;            // +0x24
    int m28;            // +0x28
    Rec2C(const Rec2C& src);
};
DECOMP_OFFSET_ASSERT(Rec2C, m20, 0x20);
DECOMP_OFFSET_ASSERT(Rec2C, m24, 0x24);
DECOMP_OFFSET_ASSERT(Rec2C, m28, 0x28);
DECOMP_SIZE_ASSERT(Rec2C, 0x2C);

// ---------------------------------------------------------------------------
// Record with byte flags at +0 and two ints at +8/+0xC (hkArray-like tail).
// ---------------------------------------------------------------------------
struct ByteFlagsArray {
    u8 m_type;          // +0x00
    u8 m_sub;           // +0x01
    u8 m_flags;         // +0x02
    u8 m_pad03;         // +0x03
    u16 m_a;            // +0x04
    s16 m_b;            // +0x06
    u8 m_pad08[0x08];   // +0x08..+0x0F
    int m_10;           // +0x10
    int m_14;           // +0x14
    int m_18;           // +0x18
    u8 m_pad1c[0x34];   // +0x1C..+0x4F
    int m_50;           // +0x50
    ByteFlagsArray();
};
DECOMP_OFFSET_ASSERT(ByteFlagsArray, m_type, 0x00);
DECOMP_OFFSET_ASSERT(ByteFlagsArray, m_sub, 0x01);
DECOMP_OFFSET_ASSERT(ByteFlagsArray, m_flags, 0x02);
DECOMP_OFFSET_ASSERT(ByteFlagsArray, m_a, 0x04);
DECOMP_OFFSET_ASSERT(ByteFlagsArray, m_b, 0x06);
DECOMP_OFFSET_ASSERT(ByteFlagsArray, m_10, 0x10);
DECOMP_OFFSET_ASSERT(ByteFlagsArray, m_14, 0x14);
DECOMP_OFFSET_ASSERT(ByteFlagsArray, m_18, 0x18);
DECOMP_OFFSET_ASSERT(ByteFlagsArray, m_50, 0x50);

// ---------------------------------------------------------------------------
// Larger record with more int fields.
// ---------------------------------------------------------------------------
struct ByteFlagsArray2 {
    u8 m_type;          // +0x00
    u8 m_sub;           // +0x01
    u8 m_flags;         // +0x02
    u8 m_pad03;         // +0x03
    u16 m_a;            // +0x04
    u16 m_b;            // +0x06
    u8 m_pad08[0x08];   // +0x08..+0x0F
    int m_10;           // +0x10
    int m_14;           // +0x14
    int m_18;           // +0x18
    u8 m_pad1c[0x14];   // +0x1C..+0x2F
    int m_30;           // +0x30
    u8 m_pad34[0x1C];   // +0x34..+0x4F
    int m_50;           // +0x50
    u8 m_pad54[0x0C];   // +0x54..+0x5F
    int m_60;           // +0x60
    ByteFlagsArray2();
};
DECOMP_OFFSET_ASSERT(ByteFlagsArray2, m_type, 0x00);
DECOMP_OFFSET_ASSERT(ByteFlagsArray2, m_sub, 0x01);
DECOMP_OFFSET_ASSERT(ByteFlagsArray2, m_flags, 0x02);
DECOMP_OFFSET_ASSERT(ByteFlagsArray2, m_a, 0x04);
DECOMP_OFFSET_ASSERT(ByteFlagsArray2, m_b, 0x06);
DECOMP_OFFSET_ASSERT(ByteFlagsArray2, m_10, 0x10);
DECOMP_OFFSET_ASSERT(ByteFlagsArray2, m_14, 0x14);
DECOMP_OFFSET_ASSERT(ByteFlagsArray2, m_18, 0x18);
DECOMP_OFFSET_ASSERT(ByteFlagsArray2, m_30, 0x30);
DECOMP_OFFSET_ASSERT(ByteFlagsArray2, m_50, 0x50);
DECOMP_OFFSET_ASSERT(ByteFlagsArray2, m_60, 0x60);

// ---------------------------------------------------------------------------
// Record with byte flags at +0 and three ints at +0x10/+0x14/+0x18.
// ---------------------------------------------------------------------------
struct ByteFlagsArray3 {
    u8 m_type;          // +0x00
    u8 m_sub;           // +0x01
    u8 m_flags;         // +0x02
    u8 m_pad03;         // +0x03
    u16 m_a;            // +0x04
    u16 m_b;            // +0x06
    u8 m_pad08[0x08];   // +0x08..+0x0F
    int m_10;           // +0x10
    int m_14;           // +0x14
    int m_18;           // +0x18
    ByteFlagsArray3();
};
DECOMP_OFFSET_ASSERT(ByteFlagsArray3, m_type, 0x00);
DECOMP_OFFSET_ASSERT(ByteFlagsArray3, m_sub, 0x01);
DECOMP_OFFSET_ASSERT(ByteFlagsArray3, m_flags, 0x02);
DECOMP_OFFSET_ASSERT(ByteFlagsArray3, m_a, 0x04);
DECOMP_OFFSET_ASSERT(ByteFlagsArray3, m_b, 0x06);
DECOMP_OFFSET_ASSERT(ByteFlagsArray3, m_10, 0x10);
DECOMP_OFFSET_ASSERT(ByteFlagsArray3, m_14, 0x14);
DECOMP_OFFSET_ASSERT(ByteFlagsArray3, m_18, 0x18);

// ---------------------------------------------------------------------------
// Zeroing constructors over a block of flag/array fields.
// ---------------------------------------------------------------------------
struct ZeroBlockA {
    u8 m_pad00[0x20];   // +0x00..+0x1F
    u8 m_20;            // +0x20
    int m_24;           // +0x24
    int m_28;           // +0x28
    u8 m_pad2c[0x10];   // +0x2C..+0x3B
    u8 m_3c;            // +0x3C
    u8 m_3d;            // +0x3D
    ZeroBlockA();
};
DECOMP_OFFSET_ASSERT(ZeroBlockA, m_20, 0x20);
DECOMP_OFFSET_ASSERT(ZeroBlockA, m_24, 0x24);
DECOMP_OFFSET_ASSERT(ZeroBlockA, m_28, 0x28);
DECOMP_OFFSET_ASSERT(ZeroBlockA, m_3c, 0x3C);
DECOMP_OFFSET_ASSERT(ZeroBlockA, m_3d, 0x3D);

struct ZeroBlockB {
    u8 m_pad00[0x20];   // +0x00..+0x1F
    u8 m_20;            // +0x20
    int m_24;           // +0x24
    int m_28;           // +0x28
    u8 m_pad2c[0x24];   // +0x2C..+0x4F
    u8 m_50;            // +0x50
    int m_54;           // +0x54
    int m_58;           // +0x58
    u8 m_pad5c[0x24];   // +0x5C..+0x7F
    u8 m_80;            // +0x80
    int m_84;           // +0x84
    int m_88;           // +0x88
    u8 m_pad8c[0x24];   // +0x8C..+0xAF
    u8 m_b0;            // +0xB0
    int m_b4;           // +0xB4
    int m_b8;           // +0xB8
    ZeroBlockB();
};
DECOMP_OFFSET_ASSERT(ZeroBlockB, m_20, 0x20);
DECOMP_OFFSET_ASSERT(ZeroBlockB, m_50, 0x50);
DECOMP_OFFSET_ASSERT(ZeroBlockB, m_80, 0x80);
DECOMP_OFFSET_ASSERT(ZeroBlockB, m_b0, 0xB0);

// ---------------------------------------------------------------------------
// Fixed-capacity stack of 4 ints.
// ---------------------------------------------------------------------------
struct IntStack4 {
    int m_items[4];     // +0x00..+0x0F
    int m_count;        // +0x10
    int* GetAt(int index);
    void Push(int value);
    bool IsFull() const;
};
DECOMP_OFFSET_ASSERT(IntStack4, m_count, 0x10);

// ---------------------------------------------------------------------------
// Inline int array at +0.
// ---------------------------------------------------------------------------
struct InlineIntsA {
    int m_items[1];     // +0x00
    int* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(InlineIntsA, m_items, 0x00);

struct InlineIntsB {
    int m_items[1];     // +0x00
    int* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(InlineIntsB, m_items, 0x00);

// ---------------------------------------------------------------------------
// Record with a count at +4 and an element array at +0 (20-byte elements).
// ---------------------------------------------------------------------------
struct Elem20Array {
    Elem20* m_data;     // +0x00
    int m_size;         // +0x04
    void Append(const Elem20* value);
};
DECOMP_OFFSET_ASSERT(Elem20Array, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Elem20Array, m_size, 0x04);

// ---------------------------------------------------------------------------
// Three-word setter without the capacity flag.
// ---------------------------------------------------------------------------
struct Set3C {
    int m0;             // +0x00
    int m1;             // +0x04
    int m2;             // +0x08
    void Set(int a, int b, int c);
};
DECOMP_OFFSET_ASSERT(Set3C, m0, 0x00);
DECOMP_OFFSET_ASSERT(Set3C, m1, 0x04);
DECOMP_OFFSET_ASSERT(Set3C, m2, 0x08);

struct Set3D {
    int m0;             // +0x00
    int m1;             // +0x04
    int m2;             // +0x08
    void Set(int a, int b, int c);
};
DECOMP_OFFSET_ASSERT(Set3D, m0, 0x00);
DECOMP_OFFSET_ASSERT(Set3D, m1, 0x04);
DECOMP_OFFSET_ASSERT(Set3D, m2, 0x08);

// ---------------------------------------------------------------------------
// Second pointer range (same shape as Range0C, distinct class).
// ---------------------------------------------------------------------------
struct Range0C2 {
    int m_begin;        // +0x00
    u8 m_pad04[0x08];   // +0x04..+0x0B
    int m_end;          // +0x0C
    bool* HasElements(bool* out) const;
};
DECOMP_OFFSET_ASSERT(Range0C2, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(Range0C2, m_end, 0x0C);

// ---------------------------------------------------------------------------
// Float fields at +0xC/+0x1C/+0x2C.
// ---------------------------------------------------------------------------
struct FloatHolder {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    float m_c;          // +0x0C
    u8 m_pad10[0x0C];   // +0x10..+0x1B
    float m_1c;         // +0x1C
    u8 m_pad20[0x0C];   // +0x20..+0x2B
    float m_2c;         // +0x2C
    void SetC1(float v);
    void SetC2(float v);
    void SetC3(float v);
    void Set1C(float v);
    void Set2C1(float v);
    void Set2C2(float v);
};
DECOMP_OFFSET_ASSERT(FloatHolder, m_c, 0x0C);
DECOMP_OFFSET_ASSERT(FloatHolder, m_1c, 0x1C);
DECOMP_OFFSET_ASSERT(FloatHolder, m_2c, 0x2C);

// ---------------------------------------------------------------------------
// Float accessor through an out pointer (element accessors of a collector).
// ---------------------------------------------------------------------------
struct FloatOut {
    u8 m_pad00[0x1C];   // +0x00..+0x1B
    float m_1c;         // +0x1C
    u8 m_pad20[0x0C];   // +0x20..+0x2B
    float m_2c;         // +0x2C
    void Get1C(float* out) const;
    void Get2C(float* out) const;
};
DECOMP_OFFSET_ASSERT(FloatOut, m_1c, 0x1C);
DECOMP_OFFSET_ASSERT(FloatOut, m_2c, 0x2C);

// ---------------------------------------------------------------------------
// Byte accessor.
// ---------------------------------------------------------------------------
struct ByteOut {
    u8 m_pad00[0x04];   // +0x00..+0x03
    u8 m_value;         // +0x04
    u8* Get(u8* out) const;
};
DECOMP_OFFSET_ASSERT(ByteOut, m_value, 0x04);

// ---------------------------------------------------------------------------
// Producer/consumer buffer cursors: count, data pointer and remaining fields.
// ---------------------------------------------------------------------------
struct Consumer {
    u8 m_pad00[0x28];   // +0x00..+0x27
    int m_28;           // +0x28
    int m_2c;           // +0x2C
    u8 m_pad30[0x04];   // +0x30..+0x33
    int m_34;           // +0x34
    int m_38;           // +0x38
    int m_3c;           // +0x3C
};
DECOMP_OFFSET_ASSERT(Consumer, m_28, 0x28);
DECOMP_OFFSET_ASSERT(Consumer, m_2c, 0x2C);
DECOMP_OFFSET_ASSERT(Consumer, m_34, 0x34);
DECOMP_OFFSET_ASSERT(Consumer, m_38, 0x38);
DECOMP_OFFSET_ASSERT(Consumer, m_3c, 0x3C);

struct BufferCursor {
    u8 m_pad00[0x20];   // +0x00..+0x1F
    int m_20;           // +0x20
    int m_24;           // +0x24
    int m_28;           // +0x28
    int m_2c;           // +0x2C
    int m_30;           // +0x30
    int m_34;           // +0x34
    int m_38;           // +0x38
    int m_3c;           // +0x3C
    int Take40(Consumer* out);
    int Take30A(Consumer* out);
    int Take30B(Consumer* out);
    int Take20(Consumer* out);
    int Take10(Consumer* out);
    int Take50(Consumer* out);
    int Take40B(Consumer* out);
};
DECOMP_OFFSET_ASSERT(BufferCursor, m_20, 0x20);
DECOMP_OFFSET_ASSERT(BufferCursor, m_24, 0x24);
DECOMP_OFFSET_ASSERT(BufferCursor, m_28, 0x28);
DECOMP_OFFSET_ASSERT(BufferCursor, m_2c, 0x2C);
DECOMP_OFFSET_ASSERT(BufferCursor, m_30, 0x30);
DECOMP_OFFSET_ASSERT(BufferCursor, m_34, 0x34);
DECOMP_OFFSET_ASSERT(BufferCursor, m_38, 0x38);
DECOMP_OFFSET_ASSERT(BufferCursor, m_3c, 0x3C);

// ---------------------------------------------------------------------------
// 4-byte word with overlapping typed views (Havok point/plane records pack
// float, u16 and byte fields into the same storage).
// ---------------------------------------------------------------------------
union Word {
    float f;
    int i;
    u16 h[2];
    u8 b[4];
};
DECOMP_SIZE_ASSERT(Word, 4);

// 16-byte record (first four words of the point record).
struct Rec10 {
    Word m_w0;          // +0x00
    Word m_w1;          // +0x04
    Word m_w2;          // +0x08
    Word m_w3;          // +0x0C
};
DECOMP_SIZE_ASSERT(Rec10, 0x10);

// ---------------------------------------------------------------------------
// Point record: 16 words. Offsets used: 0x00 (distance/type/flags),
// 0x04/0x06 (u16 halves), 0x08, 0x0C, 0x20, 0x24, 0x28, 0x30..0x3C.
// ---------------------------------------------------------------------------
struct CdRecord {
    Word m_w0;          // +0x00
    Word m_w1;          // +0x04
    Word m_w2;          // +0x08
    Word m_w3;          // +0x0C
    Word m_w4;          // +0x10
    Word m_w5;          // +0x14
    Word m_w6;          // +0x18
    Word m_w7;          // +0x1C
    Word m_w8;          // +0x20
    Word m_w9;          // +0x24
    Word m_wA;          // +0x28
    Word m_wB;          // +0x2C
    Word m_wC;          // +0x30
    Word m_wD;          // +0x34
    Word m_wE;          // +0x38
    Word m_wF;          // +0x3C
    void InitA(int a, u16 b, u16 c, int d, u8 e);
    void SetType(u8 t);
    void Touch(int unused);
    void Set30(int unused, float a, float b);
    float* Next(int unused);
    void Set20(int unused, float a, float b, float c);
    void TouchB();
    void InitB(const float* a, const float* b, const float* c, const float* d, const float* e);
    float Dist(const CdRecord* a, const CdRecord* b) const;
};
DECOMP_OFFSET_ASSERT(CdRecord, m_w0, 0x00);
DECOMP_OFFSET_ASSERT(CdRecord, m_w1, 0x04);
DECOMP_OFFSET_ASSERT(CdRecord, m_w2, 0x08);
DECOMP_OFFSET_ASSERT(CdRecord, m_w3, 0x0C);
DECOMP_OFFSET_ASSERT(CdRecord, m_w8, 0x20);
DECOMP_OFFSET_ASSERT(CdRecord, m_w9, 0x24);
DECOMP_OFFSET_ASSERT(CdRecord, m_wA, 0x28);
DECOMP_OFFSET_ASSERT(CdRecord, m_wC, 0x30);
DECOMP_OFFSET_ASSERT(CdRecord, m_wF, 0x3C);
DECOMP_SIZE_ASSERT(CdRecord, 0x40);


// ---------------------------------------------------------------------------
// Fourth flagged three-word header.
// ---------------------------------------------------------------------------
struct Set3E {
    int m0;             // +0x00
    int m1;             // +0x04
    int m2;             // +0x08
    Set3E(int a, int b, u32 c);
};
DECOMP_OFFSET_ASSERT(Set3E, m0, 0x00);
DECOMP_OFFSET_ASSERT(Set3E, m1, 0x04);
DECOMP_OFFSET_ASSERT(Set3E, m2, 0x08);

// ---------------------------------------------------------------------------
// 0x44-byte record copied field by field (source at +0x10/+0x14/+0x1C..+0x40).
// ---------------------------------------------------------------------------
struct Rec44 {
    u8 m_pad00[0x10];   // +0x00..+0x0F
    int m10;            // +0x10
    int m14;            // +0x14
    u8 m_pad18[0x04];   // +0x18..+0x1B
    int m1c;            // +0x1C
    int m20;            // +0x20
    int m24;            // +0x24
    int m28;            // +0x28
    int m2c;            // +0x2C
    int m30;            // +0x30
    int m34;            // +0x34
    int m38;            // +0x38
    int m3c;            // +0x3C
    int m40;            // +0x40
};
DECOMP_OFFSET_ASSERT(Rec44, m10, 0x10);
DECOMP_OFFSET_ASSERT(Rec44, m14, 0x14);
DECOMP_OFFSET_ASSERT(Rec44, m1c, 0x1C);
DECOMP_OFFSET_ASSERT(Rec44, m20, 0x20);
DECOMP_OFFSET_ASSERT(Rec44, m24, 0x24);
DECOMP_OFFSET_ASSERT(Rec44, m28, 0x28);
DECOMP_OFFSET_ASSERT(Rec44, m2c, 0x2C);
DECOMP_OFFSET_ASSERT(Rec44, m30, 0x30);
DECOMP_OFFSET_ASSERT(Rec44, m34, 0x34);
DECOMP_OFFSET_ASSERT(Rec44, m38, 0x38);
DECOMP_OFFSET_ASSERT(Rec44, m3c, 0x3C);
DECOMP_OFFSET_ASSERT(Rec44, m40, 0x40);


// ---------------------------------------------------------------------------
// Havok cast-collector families. The vtable pointers are the real vtable
// slots of the base and derived classes; only the ctor fragments below are
// reconstructed.
// ---------------------------------------------------------------------------
class hkpBroadPhaseCastCollector {
public:
    hkpBroadPhaseCastCollector() {}
    virtual void collect() = 0;
};

class hkKdTreeCastCollector {
public:
    hkKdTreeCastCollector() {}
    virtual void collectKdTree() = 0;
};

class hkCpuWorldGetClosestPointsCollector : public hkpBroadPhaseCastCollector,
                                            public hkKdTreeCastCollector {
public:
    hkCpuWorldGetClosestPointsCollector();
    virtual void addCdPoint();
    u8 m_pad08[0x20];   // +0x08..+0x27
    int m_28;           // +0x28
    u8 m_pad2c[0x54];   // +0x2C..+0x7F
    float m_80;         // +0x80
};
DECOMP_OFFSET_ASSERT(hkCpuWorldGetClosestPointsCollector, m_28, 0x28);
DECOMP_OFFSET_ASSERT(hkCpuWorldGetClosestPointsCollector, m_80, 0x80);

class hkCpuWorldLinearCastCollector : public hkpBroadPhaseCastCollector,
                                     public hkKdTreeCastCollector {
public:
    hkCpuWorldLinearCastCollector();
    virtual void addCdPoint();
    u8 m_pad08[0x20];   // +0x08..+0x27
    int m_28;           // +0x28
    u8 m_pad2c[0x54];   // +0x2C..+0x7F
    float m_80;         // +0x80
};
DECOMP_OFFSET_ASSERT(hkCpuWorldLinearCastCollector, m_28, 0x28);
DECOMP_OFFSET_ASSERT(hkCpuWorldLinearCastCollector, m_80, 0x80);

class hkCpuWorldRayCastCollector : public hkpBroadPhaseCastCollector,
                                  public hkKdTreeCastCollector {
public:
    hkCpuWorldRayCastCollector();
    virtual void addCdPoint();
    u8 m_pad08[0x04];   // +0x08..+0x0B
    float m_c;          // +0x0C
    u8 m_10;            // +0x10
    u8 m_pad11[0x3F];   // +0x11..+0x4F
    int m_50;           // +0x50
    int m_54;           // +0x54
    int m_58;           // +0x58
    u8 m_pad5c[0x04];   // +0x5C..+0x5F
    int m_60;           // +0x60
};
DECOMP_OFFSET_ASSERT(hkCpuWorldRayCastCollector, m_c, 0x0C);
DECOMP_OFFSET_ASSERT(hkCpuWorldRayCastCollector, m_10, 0x10);
DECOMP_OFFSET_ASSERT(hkCpuWorldRayCastCollector, m_50, 0x50);
DECOMP_OFFSET_ASSERT(hkCpuWorldRayCastCollector, m_54, 0x54);
DECOMP_OFFSET_ASSERT(hkCpuWorldRayCastCollector, m_58, 0x58);
DECOMP_OFFSET_ASSERT(hkCpuWorldRayCastCollector, m_60, 0x60);

class hkpFixedBufferRayHitCollector {
public:
    hkpFixedBufferRayHitCollector(int a, int b);
    virtual void addCdPoint();
    float m_4;          // +0x04
    int m_8;            // +0x08
    int m_c;            // +0x0C
    int m_10;           // +0x10
    int m_14;           // +0x14
    int m_18;           // +0x18
};


// ---------------------------------------------------------------------------
// Float at +0xC with a byte flag at +0x10.
// ---------------------------------------------------------------------------
struct FloatByte {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    float m_c;          // +0x0C
    u8 m_10;            // +0x10
    void Init();
};
DECOMP_OFFSET_ASSERT(FloatByte, m_c, 0x0C);
DECOMP_OFFSET_ASSERT(FloatByte, m_10, 0x10);

// ---------------------------------------------------------------------------
// Fifth flagged three-word header.
// ---------------------------------------------------------------------------
struct Set3F {
    int m0;             // +0x00
    int m1;             // +0x04
    int m2;             // +0x08
    Set3F(int a, int b, u32 c);
};
DECOMP_OFFSET_ASSERT(Set3F, m0, 0x00);
DECOMP_OFFSET_ASSERT(Set3F, m1, 0x04);
DECOMP_OFFSET_ASSERT(Set3F, m2, 0x08);

// ---------------------------------------------------------------------------
// Object holding a pointer at +8 to a record whose int field lives at +0x10.
// ---------------------------------------------------------------------------
struct NodeAt10 {
    u8 m_pad00[0x10];   // +0x00..+0x0F
    int m_value;        // +0x10
};
DECOMP_OFFSET_ASSERT(NodeAt10, m_value, 0x10);

struct HolderAt8 {
    u8 m_pad00[0x08];   // +0x00..+0x07
    NodeAt10* m_node;   // +0x08
    bool* IsPositiveA(bool* out) const;
    bool* IsPositiveB(bool* out) const;
};
DECOMP_OFFSET_ASSERT(HolderAt8, m_node, 0x08);

// ---------------------------------------------------------------------------
// Single vtable pointer installers (plain vptr stores, vtable addressed by an
// extern global pinned with // RELOC:).
// ---------------------------------------------------------------------------
struct VtblStoreA {
    void* m_vtable;     // +0x00
    void Init();
};
DECOMP_OFFSET_ASSERT(VtblStoreA, m_vtable, 0x00);

struct VtblStoreB {
    void* m_vtable;     // +0x00
    void Init();
};
DECOMP_OFFSET_ASSERT(VtblStoreB, m_vtable, 0x00);

struct VtblStoreC {
    void* m_vtable;     // +0x00
    void Init();
};
DECOMP_OFFSET_ASSERT(VtblStoreC, m_vtable, 0x00);

// ---------------------------------------------------------------------------
// Float at +4 initialised from a global constant, int counter at +0x10.
// ---------------------------------------------------------------------------
struct FloatIntInit {
    u8 m_pad00[0x04];   // +0x00..+0x03
    float m_f;          // +0x04
    u8 m_pad08[0x08];   // +0x08..+0x0F
    int m_count;        // +0x10
    void Init();
};
DECOMP_OFFSET_ASSERT(FloatIntInit, m_f, 0x04);
DECOMP_OFFSET_ASSERT(FloatIntInit, m_count, 0x10);

// ---------------------------------------------------------------------------
// Byte at +0x0C read through an out pointer.
// ---------------------------------------------------------------------------
struct ByteAtC {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    u8 m_c;             // +0x0C
    u8* Get(u8* out) const;
};
DECOMP_OFFSET_ASSERT(ByteAtC, m_c, 0x0C);

} // namespace exe_as

// ---------------------------------------------------------------------------
// Referenced globals (SpinTires.exe base 0x00400000).
// ---------------------------------------------------------------------------
extern "C" float g_AS_Float_BFA4B4;      // 0x00bfa4b4
extern "C" float g_AS_Float_C57038;      // 0x00c57038
extern "C" float g_AS_Float_C56DC8;      // 0x00c56dc8
extern "C" float g_AS_Float_BEFF60;      // 0x00beff60
extern "C" int g_AS_vtbl_c1f72c[];       // 0x00c1f72c
extern "C" int g_AS_vtbl_c1f738[];       // 0x00c1f738
extern "C" int g_AS_vtbl_c04fa4[];       // 0x00c04fa4
extern "C" int g_AS_vtbl_bfdb90[];       // 0x00bfdb90
extern "C" int g_AS_vtbl_c1f88c[];       // 0x00c1f88c
extern "C" int g_AS_vtbl_c1f8b0[];       // 0x00c1f8b0
extern "C" int g_AS_vtbl_c1f89c[];       // 0x00c1f89c
extern "C" int g_AS_vtbl_c1f930[];       // 0x00c1f930
extern "C" int g_AS_vtbl_c1f91c[];       // 0x00c1f91c
extern "C" int g_AS_CCB15C;              // 0x00ccb15c
extern "C" int g_AS_CCB158;              // 0x00ccb158
extern "C" double g_AS_Double_BF4BF0;    // 0x00bf4bf0
extern "C" double g_AS_Double_C56D58;    // 0x00c56d58
extern "C" int g_AS_vtbl_bf65d4[];       // 0x00bf65d4
extern "C" int g_AS_vtbl_bf634c[];       // 0x00bf634c
extern "C" int g_AS_vtbl_c1f674[];       // 0x00c1f674

// ---------------------------------------------------------------------------
// Free helpers.
// ---------------------------------------------------------------------------
extern "C" int __cdecl FUN_00982a70(int a, int b);
extern "C" int __cdecl FUN_00982aa0(int a, int b);
extern "C" int __cdecl FUN_00985960(int a, int b);
extern "C" int __cdecl FUN_00986aa0(int a, int b);
extern "C" int __cdecl FUN_00986ab0(int a, int b);
extern "C" int __cdecl FUN_00986ac0(int a, int b);
extern "C" int __cdecl FUN_00986ad0(int a, int b);
extern "C" int __cdecl FUN_00986ae0(int a, int b);
extern "C" int __cdecl FUN_009882c0(int a, int b);
extern "C" int __cdecl FUN_009882d0(int a, int b);
extern "C" int __cdecl FUN_0098a390(int a, int b);
extern "C" int __cdecl FUN_0098c3a0(int a, int b);
extern "C" int __cdecl FUN_0098ca80(int a, int b);
extern "C" int __cdecl FUN_0099e210(int a, int b);
extern "C" void __cdecl FUN_00986d40(int v);
extern "C" void __cdecl FUN_0098a560(int v);
extern "C" void __cdecl FUN_0098a570(int v);
extern "C" void __cdecl FUN_0098a7c0();
extern "C" void __cdecl FUN_0098cb80();
extern "C" void FUN_0098a600();
extern "C" void FUN_0098ca90();
extern "C" float __cdecl absA(float x);
extern "C" float __cdecl absB(float x);
extern "C" float __cdecl absC(float x);
extern "C" float __cdecl absD(float x);
extern "C" void __cdecl FUN_0099e110(exe_as::CdRecord* p, float x, float y);
extern "C" void __cdecl FUN_0099e130(exe_as::CdRecord* p, float x, float y);
extern "C" void __fastcall Advance(exe_as::Rec10** pp, u8 flag);
extern "C" void __cdecl CopyRec44(const exe_as::Rec44* src, exe_as::Rec44* dst);
extern "C" void __cdecl FUN_0099fdb0(exe_as::CdRecord* p);
extern "C" void fill20(exe_as::Elem20* dst, int count, const exe_as::Elem20* value);
extern "C" void fill50(exe_as::Elem80* dst, int count, const exe_as::Elem80* value);
extern "C" bool __stdcall FUN_0098a820(const void* a, const void* b);
