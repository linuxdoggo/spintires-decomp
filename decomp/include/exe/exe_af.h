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


} // namespace exe_af
