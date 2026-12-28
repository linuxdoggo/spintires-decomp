#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x007e0000..0x007fffff leaf helpers (unit exe/exe_af).
// Small field accessors, setters and initializers recovered from the
// disassembly; each struct is an independent owning class whose only
// verified fact is the field offset shown by its DECOMP_OFFSET_ASSERT.
// ---------------------------------------------------------------------------

namespace exe_af {

// Zero-initializing accessors: one field cleared to 0.

struct Field8A {
    u8 m_pad00[0x08];
    s32 m_value;          // +0x08
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field8A, m_value, 0x08);

struct Field4A {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4A, m_value, 0x04);

struct Field4B {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4B, m_value, 0x04);

struct Field4C {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4C, m_value, 0x04);

struct Field4D {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4D, m_value, 0x04);

struct Field4E {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4E, m_value, 0x04);

struct Field4F {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4F, m_value, 0x04);

struct Field4G {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4G, m_value, 0x04);

struct Field12A {
    u8 m_pad00[0x0C];
    s32 m_value;          // +0x0C
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field12A, m_value, 0x0C);

struct Field4H {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4H, m_value, 0x04);

struct Field4I {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4I, m_value, 0x04);

struct Field4J {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4J, m_value, 0x04);

struct Field4K {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4K, m_value, 0x04);

struct Field4L {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4L, m_value, 0x04);

struct Field4M {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4M, m_value, 0x04);

struct Field4N {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4N, m_value, 0x04);

struct Field4O {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4O, m_value, 0x04);

struct Field4P {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4P, m_value, 0x04);

struct Field4Q {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4Q, m_value, 0x04);

struct Field4R {
    u8 m_pad00[0x04];
    s32 m_value;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Field4R, m_value, 0x04);

// Flag getters: value with the low 30 bits kept.

struct Flags8A {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8A, m_flags, 0x08);

struct Flags8B {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8B, m_flags, 0x08);

struct Flags8C {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8C, m_flags, 0x08);

struct Flags8D {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8D, m_flags, 0x08);

struct Flags8E {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8E, m_flags, 0x08);

struct Flags8F {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8F, m_flags, 0x08);

struct Flags8G {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8G, m_flags, 0x08);

struct Flags8H {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8H, m_flags, 0x08);

struct Flags8I {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8I, m_flags, 0x08);

struct Flags8J {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8J, m_flags, 0x08);

struct Flags8K {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8K, m_flags, 0x08);

struct Flags8L {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8L, m_flags, 0x08);

struct Flags8M {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8M, m_flags, 0x08);

struct Flags8N {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8N, m_flags, 0x08);

struct Flags8O {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8O, m_flags, 0x08);

struct Flags8P {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8P, m_flags, 0x08);

struct Flags8Q {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8Q, m_flags, 0x08);

struct Flags8R {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8R, m_flags, 0x08);

struct Flags8S {
    u8 m_pad00[0x08];
    u32 m_flags;          // +0x08
    u32 GetMasked() const;
};
DECOMP_OFFSET_ASSERT(Flags8S, m_flags, 0x08);

// Element accessors over a 4-byte-stride array.

struct Elem4PtrA {
    s32* m_data;          // +0x00
    s32* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Elem4PtrA, m_data, 0x00);

struct Elem4PtrB {
    s32* m_data;          // +0x00
    s32* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Elem4PtrB, m_data, 0x00);

struct Elem4PtrC {
    s32* m_data;          // +0x00
    s32* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Elem4PtrC, m_data, 0x00);

struct Elem4PtrD {
    s32* m_data;          // +0x00
    s32* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Elem4PtrD, m_data, 0x00);

struct Elem4PtrE {
    s32* m_data;          // +0x00
    s32* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Elem4PtrE, m_data, 0x00);

struct Elem4PtrF {
    s32* m_data;          // +0x00
    s32* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Elem4PtrF, m_data, 0x00);

struct Elem4PtrG {
    s32* m_data;          // +0x00
    s32* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Elem4PtrG, m_data, 0x00);

struct Elem4PtrH {
    s32* m_data;          // +0x00
    s32* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Elem4PtrH, m_data, 0x00);

// Byte flag setters on one object (fields at +0x61..+0x65).

struct ByteFields {
    u8 m_pad00[0x61];
    u8 m_field61;         // +0x61
    u8 m_field62;         // +0x62
    u8 m_field63;         // +0x63
    u8 m_field64;         // +0x64
    u8 m_field65;         // +0x65
    void Set61(u8 value);
    void Set62(u8 value);
    void Set63(u8 value);
    void Set64(u8 value);
    void Set65(u8 value);
};
DECOMP_OFFSET_ASSERT(ByteFields, m_field61, 0x61);
DECOMP_OFFSET_ASSERT(ByteFields, m_field62, 0x62);
DECOMP_OFFSET_ASSERT(ByteFields, m_field63, 0x63);
DECOMP_OFFSET_ASSERT(ByteFields, m_field64, 0x64);
DECOMP_OFFSET_ASSERT(ByteFields, m_field65, 0x65);

// Integer add helpers.

int AddA(int a, int b);
int AddB(int a, int b);
int AddC(int a, int b);
int AddD(int a, int b);
int AddE(int a, int b);

// Float field setters.

struct FloatVec {
    u8 m_pad00[0x04];
    float m_field04;      // +0x04
    float m_field08;      // +0x08
    float m_field0C;      // +0x0C
    u8 m_pad10[0x0C];
    float m_field1C;      // +0x1C
    void Set04(float value);
    void Set08(float value);
    void Set0C(float value);
    void Set1C(float value);
};
DECOMP_OFFSET_ASSERT(FloatVec, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(FloatVec, m_field08, 0x08);
DECOMP_OFFSET_ASSERT(FloatVec, m_field0C, 0x0C);
DECOMP_OFFSET_ASSERT(FloatVec, m_field1C, 0x1C);

struct Float8A {
    u8 m_pad00[0x08];
    float m_value;        // +0x08
    void Set(float value);
};
DECOMP_OFFSET_ASSERT(Float8A, m_value, 0x08);

// Scale multiplies: one shared factor at +0x1C times a component.

struct Scaled0CA {
    u8 m_pad00[0x0C];
    float m_component;     // +0x0C
    u8 m_pad10[0x0C];
    float m_scale;         // +0x1C
    float Mul() const;
};
DECOMP_OFFSET_ASSERT(Scaled0CA, m_component, 0x0C);
DECOMP_OFFSET_ASSERT(Scaled0CA, m_scale, 0x1C);

struct Scaled08A {
    u8 m_pad00[0x08];
    float m_component;     // +0x08
    u8 m_pad0C[0x10];
    float m_scale;         // +0x1C
    float Mul() const;
};
DECOMP_OFFSET_ASSERT(Scaled08A, m_component, 0x08);
DECOMP_OFFSET_ASSERT(Scaled08A, m_scale, 0x1C);

struct Scaled10A {
    u8 m_pad00[0x10];
    float m_component;     // +0x10
    u8 m_pad14[0x08];
    float m_scale;         // +0x1C
    float Mul() const;
};
DECOMP_OFFSET_ASSERT(Scaled10A, m_component, 0x10);
DECOMP_OFFSET_ASSERT(Scaled10A, m_scale, 0x1C);

struct Scaled14A {
    u8 m_pad00[0x14];
    float m_component;     // +0x14
    u8 m_pad18[0x04];
    float m_scale;         // +0x1C
    float Mul() const;
};
DECOMP_OFFSET_ASSERT(Scaled14A, m_component, 0x14);
DECOMP_OFFSET_ASSERT(Scaled14A, m_scale, 0x1C);

struct Scaled04A {
    u8 m_pad00[0x04];
    float m_component;     // +0x04
    u8 m_pad08[0x14];
    float m_scale;         // +0x1C
    float Mul() const;
};
DECOMP_OFFSET_ASSERT(Scaled04A, m_component, 0x04);
DECOMP_OFFSET_ASSERT(Scaled04A, m_scale, 0x1C);

// Absolute-value wrappers (the local roundtrip is what the target keeps).

float AbsA(float x);
float AbsB(float x);
float AbsC(float x);
float AbsD(float x);
float AbsE(float x);
float AbsF(float x);
float AbsG(float x);
float AbsH(float x);
float AbsI(float x);
float AbsJ(float x);

// Polymorphic objects: constructor sets the vptr, an int at +0x04 to 0 and
// a second int at +0x08 (0x80000000 or -1).

struct PolyObjA {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjA();
};
DECOMP_OFFSET_ASSERT(PolyObjA, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjA, m_field08, 0x08);

struct PolyObjB {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjB();
};
DECOMP_OFFSET_ASSERT(PolyObjB, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjB, m_field08, 0x08);

struct PolyObjC {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjC();
};
DECOMP_OFFSET_ASSERT(PolyObjC, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjC, m_field08, 0x08);

struct PolyObjD {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjD();
};
DECOMP_OFFSET_ASSERT(PolyObjD, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjD, m_field08, 0x08);

struct PolyObjE {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjE();
};
DECOMP_OFFSET_ASSERT(PolyObjE, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjE, m_field08, 0x08);

struct PolyObjF {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjF();
};
DECOMP_OFFSET_ASSERT(PolyObjF, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjF, m_field08, 0x08);

struct PolyObjG {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjG();
};
DECOMP_OFFSET_ASSERT(PolyObjG, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjG, m_field08, 0x08);

struct PolyObjH {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjH();
};
DECOMP_OFFSET_ASSERT(PolyObjH, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjH, m_field08, 0x08);

struct PolyObjI {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjI();
};
DECOMP_OFFSET_ASSERT(PolyObjI, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjI, m_field08, 0x08);

struct PolyObjJ {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjJ();
};
DECOMP_OFFSET_ASSERT(PolyObjJ, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjJ, m_field08, 0x08);

struct PolyObjK {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjK();
};
DECOMP_OFFSET_ASSERT(PolyObjK, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjK, m_field08, 0x08);

struct PolyObjL {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjL();
};
DECOMP_OFFSET_ASSERT(PolyObjL, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjL, m_field08, 0x08);

struct PolyObjM {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjM();
};
DECOMP_OFFSET_ASSERT(PolyObjM, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjM, m_field08, 0x08);

struct PolyObjN {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjN();
};
DECOMP_OFFSET_ASSERT(PolyObjN, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjN, m_field08, 0x08);

struct PolyObjO {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjO();
};
DECOMP_OFFSET_ASSERT(PolyObjO, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjO, m_field08, 0x08);

struct PolyObjP {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjP();
};
DECOMP_OFFSET_ASSERT(PolyObjP, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjP, m_field08, 0x08);

struct PolyObjQ {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjQ();
};
DECOMP_OFFSET_ASSERT(PolyObjQ, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjQ, m_field08, 0x08);

struct PolyObjR {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjR();
};
DECOMP_OFFSET_ASSERT(PolyObjR, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjR, m_field08, 0x08);

struct PolyObjS {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjS();
};
DECOMP_OFFSET_ASSERT(PolyObjS, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjS, m_field08, 0x08);

struct PolyObjT {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjT();
};
DECOMP_OFFSET_ASSERT(PolyObjT, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjT, m_field08, 0x08);

struct PolyObjU {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjU();
};
DECOMP_OFFSET_ASSERT(PolyObjU, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjU, m_field08, 0x08);

struct PolyObjV {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjV();
};
DECOMP_OFFSET_ASSERT(PolyObjV, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjV, m_field08, 0x08);

struct PolyObjW {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjW();
};
DECOMP_OFFSET_ASSERT(PolyObjW, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjW, m_field08, 0x08);

struct PolyObjX {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjX();
};
DECOMP_OFFSET_ASSERT(PolyObjX, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjX, m_field08, 0x08);

struct PolyObjY {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjY();
};
DECOMP_OFFSET_ASSERT(PolyObjY, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjY, m_field08, 0x08);

struct PolyObjZ {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjZ();
};
DECOMP_OFFSET_ASSERT(PolyObjZ, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjZ, m_field08, 0x08);

struct PolyObjAA {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjAA();
};
DECOMP_OFFSET_ASSERT(PolyObjAA, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjAA, m_field08, 0x08);

struct PolyObjAB {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjAB();
};
DECOMP_OFFSET_ASSERT(PolyObjAB, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjAB, m_field08, 0x08);

struct PolyObjAC {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjAC();
};
DECOMP_OFFSET_ASSERT(PolyObjAC, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjAC, m_field08, 0x08);

struct PolyObjAD {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjAD();
};
DECOMP_OFFSET_ASSERT(PolyObjAD, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjAD, m_field08, 0x08);

struct PolyObjAE {
    virtual void Method();
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    PolyObjAE();
};
DECOMP_OFFSET_ASSERT(PolyObjAE, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(PolyObjAE, m_field08, 0x08);

// Polymorphic objects whose constructor only installs the vptr (the int
// argument is consumed by an inlined empty base).

struct PolyArgA {
    virtual void Method();
    PolyArgA(int tag);
};

struct PolyArgB {
    virtual void Method();
    PolyArgB(int tag);
};

struct PolyArgC {
    virtual void Method();
    PolyArgC(int tag);
};

struct PolyArgD {
    virtual void Method();
    PolyArgD(int tag);
};

struct PolyArgE {
    virtual void Method();
    PolyArgE(int tag);
};

struct PolyArgF {
    virtual void Method();
    PolyArgF(int tag);
};

struct PolyArgG {
    virtual void Method();
    PolyArgG(int tag);
};

struct PolyArgH {
    virtual void Method();
    PolyArgH(int tag);
};

struct PolyArgI {
    virtual void Method();
    PolyArgI(int tag);
};

struct PolyArgJ {
    virtual void Method();
    PolyArgJ(int tag);
};

struct PolyArgK {
    virtual void Method();
    PolyArgK(int tag);
};

struct PolyArgL {
    virtual void Method();
    PolyArgL(int tag);
};

struct PolyArgM {
    virtual void Method();
    PolyArgM(int tag);
};

struct PolyArgN {
    virtual void Method();
    PolyArgN(int tag);
};

struct PolyArgO {
    virtual void Method();
    PolyArgO(int tag);
};

struct PolyArgP {
    virtual void Method();
    PolyArgP(int tag);
};

struct PolyArgQ {
    virtual void Method();
    PolyArgQ(int tag);
};

struct PolyArgR {
    virtual void Method();
    PolyArgR(int tag);
};

struct PolyArgS {
    virtual void Method();
    PolyArgS(int tag);
};

struct PolyArgT {
    virtual void Method();
    PolyArgT(int tag);
};

struct PolyArgU {
    virtual void Method();
    PolyArgU(int tag);
};

struct PolyArgV {
    virtual void Method();
    PolyArgV(int tag);
};

struct PolyArgW {
    virtual void Method();
    PolyArgW(int tag);
};

struct PolyArgX {
    virtual void Method();
    PolyArgX(int tag);
};

struct PolyArgY {
    virtual void Method();
    PolyArgY(int tag);
};

struct PolyArgZ {
    virtual void Method();
    PolyArgZ(int tag);
};

// Polymorphic objects with an empty default constructor.

struct PolyDefA {
    virtual void Method();
    PolyDefA();
};

struct PolyDefB {
    virtual void Method();
    PolyDefB();
};

struct PolyDefC {
    virtual void Method();
    PolyDefC();
};

// Table-pointer installers: if the out pointer is non-null, store the
// object table address (a .rdata address) through it.

void SetTableA(void** out);
void SetTableB(void** out);
void SetTableC(void** out);
void SetTableD(void** out);
void SetTableE(void** out);
void SetTableF(void** out);
void SetTableG(void** out);
void SetTableH(void** out);
void SetTableI(void** out);
void SetTableJ(void** out);
void SetTableK(void** out);
void SetTableL(void** out);
void SetTableM(void** out);
void SetTableN(void** out);
void SetTableO(void** out);
void SetTableP(void** out);

// Objects with a constant table pointer at +0x00, a short at +0x04 and a
// short flag at +0x06 initialized to 1.

struct TableObjA {
    void* m_table;        // +0x00
    s16 m_field04;        // +0x04
    s16 m_flag06;         // +0x06
    TableObjA();
};
DECOMP_OFFSET_ASSERT(TableObjA, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TableObjA, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(TableObjA, m_flag06, 0x06);

struct TableObjB {
    void* m_table;        // +0x00
    s16 m_field04;        // +0x04
    s16 m_flag06;         // +0x06
    TableObjB();
};
DECOMP_OFFSET_ASSERT(TableObjB, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TableObjB, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(TableObjB, m_flag06, 0x06);

struct TableObjC {
    void* m_table;        // +0x00
    s16 m_field04;        // +0x04
    s16 m_flag06;         // +0x06
    TableObjC();
};
DECOMP_OFFSET_ASSERT(TableObjC, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TableObjC, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(TableObjC, m_flag06, 0x06);

struct TableObjD {
    void* m_table;        // +0x00
    s16 m_field04;        // +0x04
    s16 m_flag06;         // +0x06
    TableObjD();
};
DECOMP_OFFSET_ASSERT(TableObjD, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TableObjD, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(TableObjD, m_flag06, 0x06);

struct TableObjE {
    void* m_table;        // +0x00
    s16 m_field04;        // +0x04
    s16 m_flag06;         // +0x06
    TableObjE();
};
DECOMP_OFFSET_ASSERT(TableObjE, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TableObjE, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(TableObjE, m_flag06, 0x06);

struct TableObjF {
    void* m_table;        // +0x00
    s16 m_field04;        // +0x04
    s16 m_flag06;         // +0x06
    TableObjF();
};
DECOMP_OFFSET_ASSERT(TableObjF, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TableObjF, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(TableObjF, m_flag06, 0x06);

struct TableObjG {
    void* m_table;        // +0x00
    s16 m_field04;        // +0x04
    s16 m_flag06;         // +0x06
    TableObjG();
};
DECOMP_OFFSET_ASSERT(TableObjG, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TableObjG, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(TableObjG, m_flag06, 0x06);

struct TableObjH {
    void* m_table;        // +0x00
    s16 m_field04;        // +0x04
    s16 m_flag06;         // +0x06
    TableObjH();
};
DECOMP_OFFSET_ASSERT(TableObjH, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TableObjH, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(TableObjH, m_flag06, 0x06);

struct TableObjI {
    void* m_table;        // +0x00
    s16 m_field04;        // +0x04
    s16 m_flag06;         // +0x06
    TableObjI();
};
DECOMP_OFFSET_ASSERT(TableObjI, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TableObjI, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(TableObjI, m_flag06, 0x06);

struct TableObjJ {
    void* m_table;        // +0x00
    s16 m_field04;        // +0x04
    s16 m_flag06;         // +0x06
    TableObjJ();
};
DECOMP_OFFSET_ASSERT(TableObjJ, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TableObjJ, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(TableObjJ, m_flag06, 0x06);

// Same table install plus two zeroed ints and one 0x80000000 int.

struct WideObjA {
    void* m_table;        // +0x00
    s16 m_field04;        // +0x04
    s16 m_flag06;         // +0x06
    int m_field08;        // +0x08
    int m_field0C;        // +0x0C
    int m_field10;        // +0x10
    WideObjA();
};
DECOMP_OFFSET_ASSERT(WideObjA, m_table, 0x00);
DECOMP_OFFSET_ASSERT(WideObjA, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(WideObjA, m_flag06, 0x06);
DECOMP_OFFSET_ASSERT(WideObjA, m_field08, 0x08);
DECOMP_OFFSET_ASSERT(WideObjA, m_field0C, 0x0C);
DECOMP_OFFSET_ASSERT(WideObjA, m_field10, 0x10);

struct WideObjB {
    void* m_table;        // +0x00
    s16 m_field04;        // +0x04
    s16 m_flag06;         // +0x06
    int m_field08;        // +0x08
    int m_field0C;        // +0x0C
    int m_field10;        // +0x10
    WideObjB();
};
DECOMP_OFFSET_ASSERT(WideObjB, m_table, 0x00);
DECOMP_OFFSET_ASSERT(WideObjB, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(WideObjB, m_flag06, 0x06);
DECOMP_OFFSET_ASSERT(WideObjB, m_field08, 0x08);
DECOMP_OFFSET_ASSERT(WideObjB, m_field0C, 0x0C);
DECOMP_OFFSET_ASSERT(WideObjB, m_field10, 0x10);

struct WideObjC {
    void* m_table;        // +0x00
    s16 m_field04;        // +0x04
    s16 m_flag06;         // +0x06
    int m_field08;        // +0x08
    int m_field0C;        // +0x0C
    int m_field10;        // +0x10
    WideObjC();
};
DECOMP_OFFSET_ASSERT(WideObjC, m_table, 0x00);
DECOMP_OFFSET_ASSERT(WideObjC, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(WideObjC, m_flag06, 0x06);
DECOMP_OFFSET_ASSERT(WideObjC, m_field08, 0x08);
DECOMP_OFFSET_ASSERT(WideObjC, m_field0C, 0x0C);
DECOMP_OFFSET_ASSERT(WideObjC, m_field10, 0x10);

struct WideObjD {
    void* m_table;        // +0x00
    s16 m_field04;        // +0x04
    s16 m_flag06;         // +0x06
    int m_field08;        // +0x08
    int m_field0C;        // +0x0C
    int m_field10;        // +0x10
    WideObjD();
};
DECOMP_OFFSET_ASSERT(WideObjD, m_table, 0x00);
DECOMP_OFFSET_ASSERT(WideObjD, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(WideObjD, m_flag06, 0x06);
DECOMP_OFFSET_ASSERT(WideObjD, m_field08, 0x08);
DECOMP_OFFSET_ASSERT(WideObjD, m_field0C, 0x0C);
DECOMP_OFFSET_ASSERT(WideObjD, m_field10, 0x10);

// Object initializer that clears its first pointer and returns itself.

struct InitPtr {
    void* m_ptr;           // +0x00
    InitPtr* Init();
};
DECOMP_OFFSET_ASSERT(InitPtr, m_ptr, 0x00);

// Flag word helpers.

struct Flag32A {
    u32 m_flags;          // +0x00
    void Or(u32 value);
};
DECOMP_OFFSET_ASSERT(Flag32A, m_flags, 0x00);

struct Flag32B {
    u32 m_flags;          // +0x00
    void And(u32 value);
};
DECOMP_OFFSET_ASSERT(Flag32B, m_flags, 0x00);

struct Flag32C {
    u32 m_flags;          // +0x00
    bool TestMask(u32 mask) const;
};
DECOMP_OFFSET_ASSERT(Flag32C, m_flags, 0x00);

struct Flag32D {
    u32 m_flags;          // +0x00
    Flag32D* SetBit0(int value);
};
DECOMP_OFFSET_ASSERT(Flag32D, m_flags, 0x00);

struct Flag32E {
    u32 m_flags;          // +0x00
    Flag32E* SetBit0(int value);
};
DECOMP_OFFSET_ASSERT(Flag32E, m_flags, 0x00);

// Accessors over arrays of 8-byte elements { int x; int y; }.

struct Elem8 {
    int m_x;              // +0x00
    int m_y;              // +0x04
};

struct Arr8A {
    Elem8* m_data;        // +0x00
    int GetX(int index) const;
};
DECOMP_OFFSET_ASSERT(Arr8A, m_data, 0x00);

struct Arr8B {
    Elem8* m_data;        // +0x00
    Elem8* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Arr8B, m_data, 0x00);

struct Arr8C {
    Elem8* m_data;        // +0x00
    Elem8* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Arr8C, m_data, 0x00);

struct Arr8D {
    Elem8* m_data;        // +0x00
    int GetY(int index) const;
};
DECOMP_OFFSET_ASSERT(Arr8D, m_data, 0x00);

struct Arr8E {
    Elem8* m_data;        // +0x00
    int GetY(int index) const;
};
DECOMP_OFFSET_ASSERT(Arr8E, m_data, 0x00);

struct Arr8F {
    Elem8* m_data;        // +0x00
    int GetY(int index) const;
};
DECOMP_OFFSET_ASSERT(Arr8F, m_data, 0x00);

// Element accessors with assorted element strides.

struct Elem16 {
    u8 m_bytes[0x10];
};
struct Elem64 {
    u8 m_bytes[0x40];
};
struct Elem112 {
    u8 m_bytes[0x70];
};
struct Elem12 {
    u8 m_bytes[0x0C];
};
struct Elem80 {
    u8 m_bytes[0x50];
};

struct StrideA {
    Elem112* m_data;      // +0x00
    Elem112* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(StrideA, m_data, 0x00);

struct StrideB {
    Elem16* m_data;       // +0x00
    Elem16* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(StrideB, m_data, 0x00);

struct StrideC {
    u8 m_pad00[0x30];
    Elem64 m_data[1];     // +0x30
    Elem64* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(StrideC, m_data, 0x30);

struct StrideD {
    Elem12* m_data;       // +0x00
    Elem12* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(StrideD, m_data, 0x00);

struct StrideE {
    u8 m_pad00[0x08];
    int* m_data;          // +0x08
    int Get(int index) const;
};
DECOMP_OFFSET_ASSERT(StrideE, m_data, 0x08);

// Last-element helpers over (data, count) pairs.

struct Last1 {
    int* m_data;          // +0x00
    int m_count;          // +0x04
    int* GetLast();
};
DECOMP_OFFSET_ASSERT(Last1, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Last1, m_count, 0x04);

struct Last80 {
    Elem80* m_data;       // +0x00
    int m_count;          // +0x04
    Elem80* GetLast();
};
DECOMP_OFFSET_ASSERT(Last80, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Last80, m_count, 0x04);

// Scale multiply against a component at +0x00.

struct Scaled00A {
    float m_component;    // +0x00
    u8 m_pad04[0x18];
    float m_scale;        // +0x1C
    float Mul() const;
};
DECOMP_OFFSET_ASSERT(Scaled00A, m_component, 0x00);
DECOMP_OFFSET_ASSERT(Scaled00A, m_scale, 0x1C);

// Plain field setters.

struct SetInt0 {
    int m_value;          // +0x00
    void Set(int value);
};
DECOMP_OFFSET_ASSERT(SetInt0, m_value, 0x00);

struct SetInt18 {
    u8 m_pad00[0x18];
    int m_value;          // +0x18
    void Set(int value);
};
DECOMP_OFFSET_ASSERT(SetInt18, m_value, 0x18);

struct SetFloat0 {
    float m_value;        // +0x00
    void Set(float value);
};
DECOMP_OFFSET_ASSERT(SetFloat0, m_value, 0x00);

struct SetFloatPtr {
    u8 m_pad00[0x44];
    float* m_ptr;         // +0x44
    void Set(float value);
};
DECOMP_OFFSET_ASSERT(SetFloatPtr, m_ptr, 0x44);

// Small object with an inline buffer: begin points at the buffer.

struct SmallVec {
    int* m_begin;         // +0x00
    int m_size;           // +0x04
    int m_capacity;       // +0x08
    int m_buf[8];         // +0x0C
    void Reset();
};
DECOMP_OFFSET_ASSERT(SmallVec, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(SmallVec, m_size, 0x04);
DECOMP_OFFSET_ASSERT(SmallVec, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(SmallVec, m_buf, 0x0C);

// Counted array of 8-byte elements at +0x04 (count byte at +0x02).

struct Count8 {
    u8 m_pad00[0x02];
    u8 m_count;           // +0x02
    u8 m_pad03;
    Elem8 m_items[1];     // +0x04
    Elem8* GetEnd();
};
DECOMP_OFFSET_ASSERT(Count8, m_count, 0x02);
DECOMP_OFFSET_ASSERT(Count8, m_items, 0x04);

// Byte-order reversal helpers (operate in place through a pointer).

void Swap16(u8* p);
void Swap32A(u8* p);
void Swap32B(u8* p);

// Comparisons stored through an out pointer.

struct CmpA {
    u8 m_pad00[0x10];
    int m_value;          // +0x10
    bool* IsNonPositive(bool* out) const;
};
DECOMP_OFFSET_ASSERT(CmpA, m_value, 0x10);

struct CmpB {
    u8 m_pad00[0x08];
    int m_value;          // +0x08
    bool* LessEqual(bool* out, int v) const;
};
DECOMP_OFFSET_ASSERT(CmpB, m_value, 0x08);

struct CmpC {
    u8 m_pad00[0x08];
    int m_value;          // +0x08
    bool* LessEqual(bool* out, int v) const;
};
DECOMP_OFFSET_ASSERT(CmpC, m_value, 0x08);

struct ZeroA {
    u8 m_pad00[0x04];
    int m_value;          // +0x04
    bool* IsZero(bool* out) const;
};
DECOMP_OFFSET_ASSERT(ZeroA, m_value, 0x04);

struct ZeroB {
    u8 m_pad00[0x04];
    int m_value;          // +0x04
    bool* IsZero(bool* out) const;
};
DECOMP_OFFSET_ASSERT(ZeroB, m_value, 0x04);

struct ByteEq {
    u8 m_value;           // +0x00
    bool* Equals(bool* out, u8 v) const;
};
DECOMP_OFFSET_ASSERT(ByteEq, m_value, 0x00);

// Three-int setters.

struct TripleA {
    int m_field00;        // +0x00
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    void Set(int a, int b, int c);
};
DECOMP_OFFSET_ASSERT(TripleA, m_field00, 0x00);
DECOMP_OFFSET_ASSERT(TripleA, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(TripleA, m_field08, 0x08);

struct TripleB {
    int m_field00;        // +0x00
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    void Set(int a, int b, int c);
};
DECOMP_OFFSET_ASSERT(TripleB, m_field00, 0x00);
DECOMP_OFFSET_ASSERT(TripleB, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(TripleB, m_field08, 0x08);

struct TripleC {
    int m_field00;        // +0x00
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    void Set(int a, int b, int c);
};
DECOMP_OFFSET_ASSERT(TripleC, m_field00, 0x00);
DECOMP_OFFSET_ASSERT(TripleC, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(TripleC, m_field08, 0x08);

// Three-argument setters that mark the last value with the high bit.

struct CappedA {
    int m_field00;        // +0x00
    int m_field04;        // +0x04
    u32 m_field08;        // +0x08
    CappedA* Set(int a, int b, u32 c);
};
DECOMP_OFFSET_ASSERT(CappedA, m_field00, 0x00);
DECOMP_OFFSET_ASSERT(CappedA, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(CappedA, m_field08, 0x08);

struct CappedB {
    int m_field00;        // +0x00
    int m_field04;        // +0x04
    u32 m_field08;        // +0x08
    CappedB* Set(int a, int b, u32 c);
};
DECOMP_OFFSET_ASSERT(CappedB, m_field00, 0x00);
DECOMP_OFFSET_ASSERT(CappedB, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(CappedB, m_field08, 0x08);

// Inline-buffer object constructed with an initial size.

struct SmallVecArgA {
    int* m_begin;         // +0x00
    int m_size;           // +0x04
    int m_capacity;       // +0x08
    int m_buf[8];         // +0x0C
    SmallVecArgA(int n);
};
DECOMP_OFFSET_ASSERT(SmallVecArgA, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(SmallVecArgA, m_size, 0x04);
DECOMP_OFFSET_ASSERT(SmallVecArgA, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(SmallVecArgA, m_buf, 0x0C);

struct SmallVecArgB {
    int* m_begin;         // +0x00
    int m_size;           // +0x04
    int m_capacity;       // +0x08
    int m_buf[8];         // +0x0C
    SmallVecArgB(int n);
};
DECOMP_OFFSET_ASSERT(SmallVecArgB, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(SmallVecArgB, m_size, 0x04);
DECOMP_OFFSET_ASSERT(SmallVecArgB, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(SmallVecArgB, m_buf, 0x0C);

struct SmallVecArgC {
    int* m_begin;         // +0x00
    int m_size;           // +0x04
    int m_capacity;       // +0x08
    int m_buf[8];         // +0x0C
    SmallVecArgC(int n);
};
DECOMP_OFFSET_ASSERT(SmallVecArgC, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(SmallVecArgC, m_size, 0x04);
DECOMP_OFFSET_ASSERT(SmallVecArgC, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(SmallVecArgC, m_buf, 0x0C);

// Float field loaded from a global constant.

extern float g_AF_F0440;  // SpinTires.exe 0x00c57168

struct FloatFromGlobal {
    float m_value;        // +0x00
    FloatFromGlobal* Init();
};
DECOMP_OFFSET_ASSERT(FloatFromGlobal, m_value, 0x00);

// Polymorphic object with a byte flag at +0x09 cleared when an argument is set.

struct PolyFlag09 {
    virtual void Method();
    u8 m_pad04[0x05];
    u8 m_flag09;          // +0x09
    PolyFlag09(int set);
};
DECOMP_OFFSET_ASSERT(PolyFlag09, m_flag09, 0x09);

// Non-empty tests over (first, ..., last) pointer triples.

struct NotEmptyA {
    int* m_first;         // +0x00
    u8 m_pad04[0x08];
    int* m_last;          // +0x0C
    bool* IsNotEmpty(bool* out) const;
};
DECOMP_OFFSET_ASSERT(NotEmptyA, m_first, 0x00);
DECOMP_OFFSET_ASSERT(NotEmptyA, m_last, 0x0C);

struct NotEmptyB {
    int* m_first;         // +0x00
    u8 m_pad04[0x08];
    int* m_last;          // +0x0C
    bool* IsNotEmpty(bool* out) const;
};
DECOMP_OFFSET_ASSERT(NotEmptyB, m_first, 0x00);
DECOMP_OFFSET_ASSERT(NotEmptyB, m_last, 0x0C);

struct NotEmptyC {
    int* m_first;         // +0x00
    u8 m_pad04[0x08];
    int* m_last;          // +0x0C
    bool* IsNotEmpty(bool* out) const;
};
DECOMP_OFFSET_ASSERT(NotEmptyC, m_first, 0x00);
DECOMP_OFFSET_ASSERT(NotEmptyC, m_last, 0x0C);

struct NotEmptyD {
    int* m_first;         // +0x00
    u8 m_pad04[0x08];
    int* m_last;          // +0x0C
    bool* IsNotEmpty(bool* out) const;
};
DECOMP_OFFSET_ASSERT(NotEmptyD, m_first, 0x00);
DECOMP_OFFSET_ASSERT(NotEmptyD, m_last, 0x0C);

struct NotEmptyE {
    int* m_first;         // +0x00
    u8 m_pad04[0x08];
    int* m_last;          // +0x0C
    bool* IsNotEmpty(bool* out) const;
};
DECOMP_OFFSET_ASSERT(NotEmptyE, m_first, 0x00);
DECOMP_OFFSET_ASSERT(NotEmptyE, m_last, 0x0C);

struct NotEmptyF {
    int* m_first;         // +0x00
    u8 m_pad04[0x08];
    int* m_last;          // +0x0C
    bool* IsNotEmpty(bool* out) const;
};
DECOMP_OFFSET_ASSERT(NotEmptyF, m_first, 0x00);
DECOMP_OFFSET_ASSERT(NotEmptyF, m_last, 0x0C);

// Fill helpers: write the value read once from *src into count elements.

void FillA(int* dst, int count, const int* src);
void FillB(int* dst, int count, const int* src);
void FillC(int* dst, int count, const int* src);
void FillD(int* dst, int count, const int* src);
void FillE(int* dst, int count, const int* src);

// Setter for the second int of an 8-byte element.

struct PairSetA {
    Elem8* m_data;        // +0x00
    void SetY(int index, int value);
};
DECOMP_OFFSET_ASSERT(PairSetA, m_data, 0x00);

struct PairSetB {
    Elem8* m_data;        // +0x00
    void SetY(int index, int value);
};
DECOMP_OFFSET_ASSERT(PairSetB, m_data, 0x00);

// Initializers that clear two ints and set a third to 0x80000000.

struct InitA {
    u8 m_pad00[0x04];
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    int m_field0C;        // +0x0C
    InitA* Init();
};
DECOMP_OFFSET_ASSERT(InitA, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(InitA, m_field08, 0x08);
DECOMP_OFFSET_ASSERT(InitA, m_field0C, 0x0C);

struct InitB {
    u8 m_pad00[0x04];
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    int m_field0C;        // +0x0C
    InitB* Init();
};
DECOMP_OFFSET_ASSERT(InitB, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(InitB, m_field08, 0x08);
DECOMP_OFFSET_ASSERT(InitB, m_field0C, 0x0C);

// Byte setters for the first field.

struct Byte0A {
    u8 m_value;           // +0x00
    void Set(u8 v);
};
DECOMP_OFFSET_ASSERT(Byte0A, m_value, 0x00);

struct Byte0B {
    u8 m_value;           // +0x00
    void Set(u8 v);
};
DECOMP_OFFSET_ASSERT(Byte0B, m_value, 0x00);

// Element accessor with a 96-byte stride.

struct Elem96 {
    u8 m_bytes[0x60];
};

struct Stride96A {
    Elem96* m_data;       // +0x00
    Elem96* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Stride96A, m_data, 0x00);

struct Stride96B {
    Elem96* m_data;       // +0x00
    Elem96* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Stride96B, m_data, 0x00);

// Object holding two constant table pointers.

struct TwoTables {
    void* m_table00;      // +0x00
    u8 m_pad04[0x04];
    void* m_table08;      // +0x08
    void Init();
};
DECOMP_OFFSET_ASSERT(TwoTables, m_table00, 0x00);
DECOMP_OFFSET_ASSERT(TwoTables, m_table08, 0x08);

// Copy of two shorts from another object.

struct ShortPairA {
    u8 m_pad00[0x04];
    s16 m_field04;        // +0x04
    s16 m_field06;        // +0x06
    ShortPairA* CopyFrom(const ShortPairA* src);
};
DECOMP_OFFSET_ASSERT(ShortPairA, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(ShortPairA, m_field06, 0x06);

struct ShortPairB {
    u8 m_pad00[0x04];
    s16 m_field04;        // +0x04
    s16 m_field06;        // +0x06
    ShortPairB* CopyFrom(const ShortPairB* src);
};
DECOMP_OFFSET_ASSERT(ShortPairB, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(ShortPairB, m_field06, 0x06);

// Remove an element by moving the last one into its slot.

struct RemoveA {
    int* m_data;          // +0x00
    int m_count;          // +0x04
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(RemoveA, m_data, 0x00);
DECOMP_OFFSET_ASSERT(RemoveA, m_count, 0x04);

struct RemoveB {
    int* m_data;          // +0x00
    int m_count;          // +0x04
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(RemoveB, m_data, 0x00);
DECOMP_OFFSET_ASSERT(RemoveB, m_count, 0x04);

struct RemoveC {
    int* m_data;          // +0x00
    int m_count;          // +0x04
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(RemoveC, m_data, 0x00);
DECOMP_OFFSET_ASSERT(RemoveC, m_count, 0x04);

// Pointer equality test written through an out pointer.

struct PtrEq {
    int* m_ptr;           // +0x00
    bool* Equals(bool* out, int* v) const;
};
DECOMP_OFFSET_ASSERT(PtrEq, m_ptr, 0x00);

// Wide initializer: two zeroed ints, a sentinel int, repeated.

struct WideInitA {
    int m_field00;        // +0x00
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    int m_field0C;        // +0x0C
    int m_field10;        // +0x10
    int m_field14;        // +0x14
    WideInitA* Init();
};

struct WideInitB {
    int m_field00;        // +0x00
    int m_field04;        // +0x04
    int m_field08;        // +0x08
    int m_field0C;        // +0x0C
    int m_field10;        // +0x10
    int m_field14;        // +0x14
    int m_field18;        // +0x18
    WideInitB* Init();
};



// ---------------------------------------------------------------------------
// One-byte empty stubs (`ret` only).
// ---------------------------------------------------------------------------

void EmptyA();
void EmptyB();
void EmptyC();
void EmptyD();
void EmptyE();
void EmptyF();
void EmptyG();
void EmptyH();
void EmptyI();
void EmptyJ();
void EmptyK();
void EmptyL();
void EmptyM();
void EmptyN();
void EmptyO();
void EmptyP();
void EmptyQ();
void EmptyR();
void EmptyS();
void EmptyT();
void EmptyU();
void EmptyV();
void EmptyW();
void EmptyX();
void EmptyY();
void EmptyZ();
void EmptyAA();
void EmptyAB();
void EmptyAC();
void EmptyAD();
void EmptyAE();
void EmptyAF();
void EmptyAG();
void EmptyAH();
void EmptyAI();
void EmptyAJ();
void EmptyAK();
void EmptyAL();
void EmptyAM();
void EmptyAN();
void EmptyAO();
void EmptyAP();
void EmptyAQ();
void EmptyAR();
void EmptyAS();
void EmptyAT();
void EmptyAU();
void EmptyAV();
void EmptyAW();
void EmptyAX();
void EmptyAY();
void EmptyAZ();
void EmptyBA();
void EmptyBB();
// ---------------------------------------------------------------------------
// Int getter at +0.
// ---------------------------------------------------------------------------

struct IntAt00 {
    s32 m_value;
    s32 GetA() const;
    s32 GetB() const;
    s32 GetC() const;
    s32 GetD() const;
    s32 GetE() const;
    s32 GetF() const;
    s32 GetG() const;
};
DECOMP_OFFSET_ASSERT(IntAt00, m_value, 0x00);
// ---------------------------------------------------------------------------
// Int getter at +4.
// ---------------------------------------------------------------------------

struct IntAt04 {
    u8 m_pad00[0x04];
    s32 m_value;
    s32 GetA() const;
    s32 GetB() const;
    s32 GetC() const;
    s32 GetD() const;
    s32 GetE() const;
    s32 GetF() const;
    s32 GetG() const;
    s32 GetH() const;
    s32 GetI() const;
    s32 GetJ() const;
};
DECOMP_OFFSET_ASSERT(IntAt04, m_value, 0x04);
// ---------------------------------------------------------------------------
// Int getter at +0x18.
// ---------------------------------------------------------------------------

struct IntAt18 {
    u8 m_pad00[0x18];
    s32 m_value;
    s32 GetA() const;
    s32 GetB() const;
};
DECOMP_OFFSET_ASSERT(IntAt18, m_value, 0x18);
// ---------------------------------------------------------------------------
// Int getter at +0x0C.
// ---------------------------------------------------------------------------

struct IntAt0C {
    u8 m_pad00[0x0C];
    s32 m_value;
    s32 GetA() const;
};
DECOMP_OFFSET_ASSERT(IntAt0C, m_value, 0x0C);
// ---------------------------------------------------------------------------
// Signed byte getter at +0 (sign-extended).
// ---------------------------------------------------------------------------

struct SByteAt00 {
    s8 m_value;
    int GetA() const;
};
DECOMP_OFFSET_ASSERT(SByteAt00, m_value, 0x00);
// ---------------------------------------------------------------------------
// Unsigned byte getter at +0 (zero-extended).
// ---------------------------------------------------------------------------

struct UByteAt00 {
    u8 m_value;
    int GetA() const;
};
DECOMP_OFFSET_ASSERT(UByteAt00, m_value, 0x00);
// ---------------------------------------------------------------------------
// Unsigned byte getter at +9 (zero-extended).
// ---------------------------------------------------------------------------

struct UByteAt09 {
    u8 m_pad00[0x09];
    u8 m_value;
    int GetA() const;
};
DECOMP_OFFSET_ASSERT(UByteAt09, m_value, 0x09);
// ---------------------------------------------------------------------------
// Float getter at +0x44.
// ---------------------------------------------------------------------------

struct FloatAt44 {
    u8 m_pad00[0x44];
    float m_value;
    float GetA() const;
};
DECOMP_OFFSET_ASSERT(FloatAt44, m_value, 0x44);
// ---------------------------------------------------------------------------
// Float getter at +0x12C.
// ---------------------------------------------------------------------------

struct FloatAt12C {
    u8 m_pad00[0x12C];
    float m_value;
    float GetA() const;
};
DECOMP_OFFSET_ASSERT(FloatAt12C, m_value, 0x12C);
// ---------------------------------------------------------------------------
// Float getter at +0x84.
// ---------------------------------------------------------------------------

struct FloatAt84 {
    u8 m_pad00[0x84];
    float m_value;
    float GetA() const;
};
DECOMP_OFFSET_ASSERT(FloatAt84, m_value, 0x84);
// ---------------------------------------------------------------------------
// Float getter at +0x88.
// ---------------------------------------------------------------------------

struct FloatAt88 {
    u8 m_pad00[0x88];
    float m_value;
    float GetA() const;
};
DECOMP_OFFSET_ASSERT(FloatAt88, m_value, 0x88);
// ---------------------------------------------------------------------------
// Float getter at +0xA0.
// ---------------------------------------------------------------------------

struct FloatAtA0 {
    u8 m_pad00[0xA0];
    float m_value;
    float GetA() const;
};
DECOMP_OFFSET_ASSERT(FloatAtA0, m_value, 0xA0);
// ---------------------------------------------------------------------------
// Float getter at +0xC8.
// ---------------------------------------------------------------------------

struct FloatAtC8 {
    u8 m_pad00[0xC8];
    float m_value;
    float GetA() const;
};
DECOMP_OFFSET_ASSERT(FloatAtC8, m_value, 0xC8);
// ---------------------------------------------------------------------------
// Float getter at +0xCC.
// ---------------------------------------------------------------------------

struct FloatAtCC {
    u8 m_pad00[0xCC];
    float m_value;
    float GetA() const;
};
DECOMP_OFFSET_ASSERT(FloatAtCC, m_value, 0xCC);
// ---------------------------------------------------------------------------
// Float getter at +0xD4.
// ---------------------------------------------------------------------------

struct FloatAtD4 {
    u8 m_pad00[0xD4];
    float m_value;
    float GetA() const;
};
DECOMP_OFFSET_ASSERT(FloatAtD4, m_value, 0xD4);
// ---------------------------------------------------------------------------
// Float getter at +0xD8.
// ---------------------------------------------------------------------------

struct FloatAtD8 {
    u8 m_pad00[0xD8];
    float m_value;
    float GetA() const;
};
DECOMP_OFFSET_ASSERT(FloatAtD8, m_value, 0xD8);
// ---------------------------------------------------------------------------
// Pointer getter at +0x44.
// ---------------------------------------------------------------------------

struct PtrAt44 {
    u8 m_pad00[0x44];
    s32 m_value;
    s32* GetA();
};
DECOMP_OFFSET_ASSERT(PtrAt44, m_value, 0x44);
// ---------------------------------------------------------------------------
// Pointer getter at +0x12C.
// ---------------------------------------------------------------------------

struct PtrAt12C {
    u8 m_pad00[0x12C];
    s32 m_value;
    s32* GetA();
};
DECOMP_OFFSET_ASSERT(PtrAt12C, m_value, 0x12C);
// ---------------------------------------------------------------------------
// Identity accessors: return `this`.
// ---------------------------------------------------------------------------

struct SelfAt00 {
    SelfAt00* SelfA();
    SelfAt00* SelfB();
    SelfAt00* SelfC();
    SelfAt00* SelfD();
    SelfAt00* SelfE();
};
// ---------------------------------------------------------------------------
// Free functions returning their second argument.
// ---------------------------------------------------------------------------

int Arg2A(int a, int b);
int Arg2B(int a, int b);
int Arg2C(int a, int b);
int Arg2D(int a, int b);
int Arg2E(int a, int b);
int Arg2F(int a, int b);
int Arg2G(int a, int b);
int Arg2H(int a, int b);
int Arg2I(int a, int b);
int Arg2J(int a, int b);
int Arg2K(int a, int b);
int Arg2L(int a, int b);
int Arg2M(int a, int b);
int Arg2N(int a, int b);
int Arg2O(int a, int b);
int Arg2P(int a, int b);
int Arg2Q(int a, int b);
int Arg2R(int a, int b);
int Arg2S(int a, int b);
int Arg2T(int a, int b);
int Arg2U(int a, int b);
int Arg2V(int a, int b);
// ---------------------------------------------------------------------------
// Int-arg methods that return `this`.
// ---------------------------------------------------------------------------

struct ThisArg00 {
    ThisArg00* TakeA(int value);
    ThisArg00* TakeB(int value);
    ThisArg00* TakeC(int value);
    ThisArg00* TakeD(int value);
    ThisArg00* TakeE(int value);
    ThisArg00* TakeF(int value);
    ThisArg00* TakeG(int value);
    ThisArg00* TakeH(int value);
    ThisArg00* TakeI(int value);
    ThisArg00* TakeJ(int value);
    ThisArg00* TakeK(int value);
    ThisArg00* TakeL(int value);
    ThisArg00* TakeM(int value);
    ThisArg00* TakeN(int value);
    ThisArg00* TakeO(int value);
    ThisArg00* TakeP(int value);
    ThisArg00* TakeQ(int value);
    ThisArg00* TakeR(int value);
    ThisArg00* TakeS(int value);
    ThisArg00* TakeT(int value);
    ThisArg00* TakeU(int value);
    ThisArg00* TakeV(int value);
    ThisArg00* TakeW(int value);
};
// ---------------------------------------------------------------------------
// Empty callee-clean stubs (`ret 12`).
// ---------------------------------------------------------------------------

void __stdcall Ret12A(int a, int b, int c);
// ---------------------------------------------------------------------------
// Empty callee-clean stubs (`ret 4`).
// ---------------------------------------------------------------------------

void __stdcall Ret4A(int a);
// ---------------------------------------------------------------------------
// Virtual-call wrappers (slot 0, one int argument).
// ---------------------------------------------------------------------------

struct VCall {
    virtual void Method(int value);
};

void CallA(VCall* object);
void CallB(VCall* object);
void CallC(VCall* object);
void CallD(VCall* object);
void CallE(VCall* object);
void CallF(VCall* object);
void CallG(VCall* object);
void CallH(VCall* object);
void CallI(VCall* object);
void CallJ(VCall* object);
void CallK(VCall* object);
void CallL(VCall* object);
void CallM(VCall* object);
void CallN(VCall* object);
void CallO(VCall* object);
void CallP(VCall* object);
void CallQ(VCall* object);
void CallR(VCall* object);
void CallS(VCall* object);
void CallT(VCall* object);
// ---------------------------------------------------------------------------
// Pointer/int offset helpers (arg + 0x34).
// ---------------------------------------------------------------------------

int __stdcall Add34A(int value);
// ---------------------------------------------------------------------------
// Pointer/int offset helpers (arg + 0x28).
// ---------------------------------------------------------------------------

int __stdcall Add28A(int value);
// ---------------------------------------------------------------------------
// Int stores at +0.
// ---------------------------------------------------------------------------

struct StoreAt00 {
    s32 m_value;
    void InitA();
    void InitB();
    void InitC();
    void InitD();
    void InitE();
    void InitF();
    void InitG();
    void InitH();
    void InitI();
    void InitJ();
    void InitK();
    void InitL();
    void InitM();
    void InitN();
    void InitO();
    void InitP();
    void InitQ();
    void InitR();
    void InitS();
};
DECOMP_OFFSET_ASSERT(StoreAt00, m_value, 0x00);
// ---------------------------------------------------------------------------
// Constant getters.
// ---------------------------------------------------------------------------

int ConstA();
int ConstB();
int ConstC();
int ConstD();
int ConstE();
int ConstF();
int ConstG();
int ConstH();
int ConstI();
int ConstJ();
int ConstK();
int ConstL();
int ConstM();
int ConstN();
int ConstO();
int ConstP();
int ConstQ();
int ConstR();
int ConstS();
int ConstT();
int ConstU();
int ConstV();
int ConstW();
int ConstX();
int ConstY();
int ConstZ();
int ConstAA();
int ConstAB();
int ConstAC();
int ConstAD();
int ConstAE();
int ConstAF();
int ConstAG();
int ConstAH();
int ConstAI();
int ConstAJ();
int ConstAK();
int ConstAL();
int ConstAM();
int ConstAN();
int ConstAO();
int ConstAP();
int ConstAQ();
int ConstAR();
int ConstAS();
int ConstAT();
int ConstAU();
int ConstAV();
int ConstAW();
int ConstAX();
int ConstAY();
int ConstAZ();
int ConstBA();
int ConstBB();
int ConstBC();
int ConstBD();
int ConstBE();
int ConstBF();
int ConstBG();
int ConstBH();
int ConstBI();
int ConstBJ();
int ConstBK();
int ConstBL();
int ConstBM();
int ConstBN();
int ConstBO();
int ConstBP();
int ConstBQ();
int ConstBR();
int ConstBS();
int ConstBT();
int ConstBU();
int ConstBV();
// ---------------------------------------------------------------------------
// Global int getters.
// ---------------------------------------------------------------------------

int GlobalA();
int GlobalB();
int GlobalC();
int GlobalD();
int GlobalE();
int GlobalF();
int GlobalG();
int GlobalH();
int GlobalI();
int GlobalJ();
int GlobalK();
int GlobalL();
int GlobalM();
int GlobalN();
int GlobalO();
// ---------------------------------------------------------------------------
// Virtual tail call through slot 4 (register/schedule residue).
// ---------------------------------------------------------------------------

struct VTable5 {
    virtual int M0() { return 0; }
    virtual int M1() { return 0; }
    virtual int M2() { return 0; }
    virtual int M3() { return 0; }
    virtual int M4() { return 0; }
    int CallA();
};


// ---------------------------------------------------------------------------
// Virtual-call wrappers with stack arguments.
// ---------------------------------------------------------------------------

struct VCallArg {
    virtual void M0() = 0;
    virtual void M1() = 0;
    virtual void M2() = 0;
    virtual void M3(int* pointer, int value) = 0;
    void CallA(int x);
    void CallB(int x);
};

struct VCallMul {
    virtual void M0() = 0;
    virtual void M1() = 0;
    virtual void M2() = 0;
    virtual void M3() = 0;
    virtual void M4(int a, int b) = 0;
    void F4A(int a, int b);
    void F4B(int a, int b);
    void F4C(int a, int b);
    void F4D(int a, int b);
    void F4E(int a, int b);
    void F4F(int a, int b);
    void F8A(int a, int b);
    void F8B(int a, int b);
    void F12A(int a, int b);
    void F12B(int a, int b);
    void F96A(int a, int b);
    void F96B(int a, int b);
};

// ===== TLS-backed dispatch families (0x007e..0x007f) =====

extern "C" unsigned long g_ExeAf_TlsIndex; // 0x00cba834

struct Tls35Arg {
    u8 m_pad00[4];
    u16 m_word;                                // +0x04
};
DECOMP_OFFSET_ASSERT(Tls35Arg, m_word, 4);

struct Tls35Holder {
    virtual void M0() = 0;
    virtual void M1() = 0;
    virtual void M2(Tls35Arg*, u16) = 0;       // +0x08
};

struct Tls35Block {
    u8 m_pad00[0x2c];
    Tls35Holder* m_holder;                     // +0x2c
};
DECOMP_OFFSET_ASSERT(Tls35Block, m_holder, 0x2c);

struct Tls34Vtbl {
    void* m_pad00;                             // +0x00
    u8* (__stdcall *m_slot1)(u32 p);           // +0x04
};
DECOMP_OFFSET_ASSERT(Tls34Vtbl, m_slot1, 4);

struct Tls34Holder {
    Tls34Vtbl* m_vt;                           // +0x00
};
DECOMP_OFFSET_ASSERT(Tls34Holder, m_vt, 0);

struct Tls34Block {
    u8 m_pad00[0x2c];
    Tls34Holder* m_holder;                     // +0x2c
};
DECOMP_OFFSET_ASSERT(Tls34Block, m_holder, 0x2c);

// ===== Global allocator at 0x00c9d034 (array release families) =====

extern "C" u32 g_ExeAf_00C9D034;

struct AfAllocObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Dealloc(void*, u32);          // +0x10
};

struct AfAllocVtbl {
    u8 m_pad[0x10];
    void (AfAllocObj::*m_dealloc)(void*, u32); // +0x10
};
DECOMP_OFFSET_ASSERT(AfAllocVtbl, m_dealloc, 0x10);

struct Elem4Array {
    void* m_data;                              // +0x00
    u32 m_count;                               // +0x04
    u32 m_capacity;                            // +0x08
    void ReleaseAll();
    void Elem4RelB();
    void Elem4RelC();
    void Elem4RelD();
    void Elem4RelE();
    void Elem4RelF();
    void Elem4RelG();
    void Elem4RelH();
    void Elem4RelI();
    void Elem4RelJ();
    void Elem4RelK();
    void Elem4RelL();
    void Elem4RelM();
    void Elem4RelN();
};
DECOMP_OFFSET_ASSERT(Elem4Array, m_count, 4);
DECOMP_OFFSET_ASSERT(Elem4Array, m_capacity, 8);

struct Init50 {
    void* m_vt;                                // +0x00
    u16 m_word;                                // +0x04
    void* InitA(u8 flag);
    void* InitB(u8 flag);
    void* InitC(u8 flag);
    void* InitD(u8 flag);
    void* InitE(u8 flag);
    void* InitF(u8 flag);
    void* InitG(u8 flag);
    void* InitH(u8 flag);
    void* InitI(u8 flag);
    void* InitJ(u8 flag);
    void* InitK(u8 flag);
    void* InitL(u8 flag);
    void* InitM(u8 flag);
    void* InitN(u8 flag);
    void* InitO(u8 flag);
    void* InitP(u8 flag);
    void* Init49A(u8 flag);
    void* Init49B(u8 flag);
    void* Init49C(u8 flag);
    void* Init49D(u8 flag);
    void* Init49E(u8 flag);
    void* Init49F(u8 flag);
    void* Init49G(u8 flag);
    void* Init49H(u8 flag);
    void* Init49I(u8 flag);
    void* Init49J(u8 flag);
    void* Init49K(u8 flag);
    void* Init49L(u8 flag);
    void* Init49M(u8 flag);
    void* Init49N(u8 flag);
    void* Init49O(u8 flag);
    void* Init49P(u8 flag);
    void* Init49Q(u8 flag);
    void* Init49R(u8 flag);
    void* Init49S(u8 flag);
    void* Init49T(u8 flag);
    void* Init49U(u8 flag);
    void* Init49V(u8 flag);
    void* Init49W(u8 flag);
    void* Init49X(u8 flag);
    void* Init49Y(u8 flag);
    void* Init49Z(u8 flag);
    void* Init49AA(u8 flag);
    void* Init49AB(u8 flag);
    void* Init49AC(u8 flag);
};
DECOMP_OFFSET_ASSERT(Init50, m_word, 4);

extern "C" void __fastcall FUN_7DEEA0(void* self);
extern "C" void __fastcall FUN_7E0F60(void* self);
extern "C" void __fastcall FUN_7E1A80(void* self);
extern "C" void __fastcall FUN_7E2BE0(void* self);
extern "C" void __fastcall FUN_7E31F0(void* self);
extern "C" void __fastcall FUN_7E4670(void* self);
extern "C" void __fastcall FUN_7E4C50(void* self);
extern "C" void __fastcall FUN_7E5D60(void* self);
extern "C" void __fastcall FUN_7E6A40(void* self);
extern "C" void __fastcall FUN_7E74E0(void* self);
extern "C" void __fastcall FUN_7E7C20(void* self);
extern "C" void __fastcall FUN_7E8500(void* self);
extern "C" void __fastcall FUN_7EDD00(void* self);
extern "C" void __fastcall FUN_7EE510(void* self);
extern "C" void __fastcall FUN_7EFA90(void* self);
extern "C" void __fastcall FUN_7FA820(void* self);
extern "C" void __fastcall FUN_7FABB0(void* self);
extern "C" void __fastcall FUN_7FAE10(void* self);
extern "C" void __fastcall FUN_7FB250(void* self);
extern "C" void __fastcall FUN_7FCCF0(void* self);
extern "C" void __fastcall FUN_7FCE80(void* self);
extern "C" void __fastcall FUN_800760(void* self);
extern "C" void __fastcall FUN_801420(void* self);
extern "C" void __fastcall FUN_805C60(void* self);

struct AfCtor56 {
    void* M0(void* arg);
    void* M1(void* arg);
    void* M2(void* arg);
    void* M3(void* arg);
    void* M4(void* arg);
    void* M5(void* arg);
    void* M6(void* arg);
    void* M7(void* arg);
    void* M8(void* arg);
};

// Code encodes the element size as Code / 100, with the remainder distinguishing
// otherwise identical instantiations (one CODAT symbol per call site).
template<int Code>
struct ElemArrayT {
    void* m_data;                              // +0x00
    u32 m_count;                               // +0x04
    u32 m_capacity;                            // +0x08
    void ReleaseAll();
};
DECOMP_OFFSET_ASSERT(ElemArrayT<960>, m_capacity, 8);

template<int Code>
struct ElemArrayT4 {
    void* m_pad00;                             // +0x00
    void* m_data;                              // +0x04
    u32 m_count;                               // +0x08
    u32 m_capacity;                            // +0x0c
    void ReleaseAll();
};
DECOMP_OFFSET_ASSERT(ElemArrayT4<40>, m_capacity, 0x0c);

struct ObjAllocVtbl {
    u8 m_pad[0x10];
    void (__stdcall *m_dealloc)(void*, u32);   // +0x10
};
DECOMP_OFFSET_ASSERT(ObjAllocVtbl, m_dealloc, 0x10);

struct ObjAllocObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Dealloc(void*, u32);          // +0x10
};

template<int Code>
struct ObjElemArray {
    void* m_data;                              // +0x00
    u32 m_count;                               // +0x04
    u32 m_capacity;                            // +0x08
    void ReleaseAll(ObjAllocObj* alloc);
};
DECOMP_OFFSET_ASSERT(ObjElemArray<40>, m_capacity, 8);

struct AfTlsArena {
    u8 m_pad00[8];                             // +0x00..+0x07
    u32 m_limit;                               // +0x08
    u32 m_cur;                                 // +0x0c
    u32 m_end;                                 // +0x10
    u32 m_guard;                               // +0x14
};
DECOMP_OFFSET_ASSERT(AfTlsArena, m_limit, 8);
DECOMP_OFFSET_ASSERT(AfTlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(AfTlsArena, m_guard, 0x14);

struct AfTlsAlloc {
    void Alloc(void* p, u32 aligned);
};

struct AfDestruct143 {
    void* m_data;                              // +0x00
    u32 m_count;                               // +0x04
    u32 m_capacity;                            // +0x08
    void* m_tail;                              // +0x0c
    u32 m_n;                                   // +0x10
    void Destroy();
    void DestroyB();
    void DestroyC();
};
DECOMP_OFFSET_ASSERT(AfDestruct143, m_capacity, 8);
DECOMP_OFFSET_ASSERT(AfDestruct143, m_tail, 0x0c);
DECOMP_OFFSET_ASSERT(AfDestruct143, m_n, 0x10);

struct Tls28Holder {
    virtual void v0();
    virtual void M(void* p);                   // +0x04
};
struct Tls28Block { u8 m_pad00[0x2c]; Tls28Holder* m_holder; };

struct AfRegistrar {
    void* Register(void* name, void* fn);
};

template<int ElemSize>
struct Ensure49 {
    void* m_data;                              // +0x00
    u32 m_count;                               // +0x04
    u32 m_capacity;                            // +0x08
    void* Ensure(void* p2, u32 want);
};
DECOMP_OFFSET_ASSERT(Ensure49<11200>, m_capacity, 8);

struct Loop49Group {
    u8 m_pad00[0x6c];
    void** m_items;                            // +0x6c
    u32 m_count;                               // +0x70
};
DECOMP_OFFSET_ASSERT(Loop49Group, m_items, 0x6c);
DECOMP_OFFSET_ASSERT(Loop49Group, m_count, 0x70);

struct Loop49Base {
    void CallA(void* item);
    void CallB(void* item);
    void CallC(void* item);
    void CallD(void* item);
};

struct Loop49Host {
    u8 m_pad00[0x1c];
    Loop49Group* m_group;                      // +0x1c
    void RunA();
    void RunB();
    void RunC();
    void RunD();
};
DECOMP_OFFSET_ASSERT(Loop49Host, m_group, 0x1c);

template<int Code>
struct Reserve53 {
    void* m_data;                              // +0x00
    u32 m_count;                               // +0x04
    u32 m_capacity;                            // +0x08
    void ReserveA(void* p2, u32 want);
    void ReserveB(u32 want);
};
DECOMP_OFFSET_ASSERT(Reserve53<3200>, m_capacity, 8);

struct Loop50Group {
    u8 m_pad00[0x6c];
    void** m_items;                            // +0x6c
    u32 m_count;                               // +0x70
};
DECOMP_OFFSET_ASSERT(Loop50Group, m_items, 0x6c);
DECOMP_OFFSET_ASSERT(Loop50Group, m_count, 0x70);

struct Loop50Cb {
    virtual void v0();
    virtual void M(void* item);                // +0x04
};

struct Loop50Host {
    u8 m_pad00[0x18];
    Loop50Cb m_cb;                             // +0x18
    Loop50Group* m_group;                      // +0x1c
    void Run();
    void RunB();
    void RunC();
};
DECOMP_OFFSET_ASSERT(Loop50Host, m_cb, 0x18);
DECOMP_OFFSET_ASSERT(Loop50Host, m_group, 0x1c);

} // namespace exe_af
