#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x006a0000..0x006bffff leaf helpers (unit exe/exe_v).
//
// A sparse run of tiny container accessors, flag-word bit getters, vtable
// initialisers and four-float vector helpers.  Unless an annotation says
// otherwise the ABI is the standard __thiscall (this in ECX); the few free
// functions are declared `extern "C"` with their real calling convention.
//
// SpinTires.exe has no PE .reloc section, so every data reference is a raw
// immediate: referenced globals are declared in exe_v.cpp and pinned with
// explicit `// RELOC:` lines.
//
// Where the retail code contains byte-identical copies of one helper (ICF
// folding at link time), one struct carries several methods and each method
// owns exactly one VA.
// ---------------------------------------------------------------------------

namespace exe_v {

// ---------------------------------------------------------------------------
// u16 flag word at +0x36: bit 0 accessor.
// ---------------------------------------------------------------------------
struct Flags16 {
    u8 m_pad00[0x36];  // +0x00..+0x35
    u16 m_flags;       // +0x36
    int GetBit0() const;
};
DECOMP_OFFSET_ASSERT(Flags16, m_flags, 0x36);

// ---------------------------------------------------------------------------
// Plain word slot at +0x00.  The identical setter appears at three VAs.
// ---------------------------------------------------------------------------
struct Word0 {
    s32 m_v;  // +0x00
    void Set(s32 v);
    void SetB(s32 v);
    void SetC(s32 v);
};
DECOMP_OFFSET_ASSERT(Word0, m_v, 0x00);

// ---------------------------------------------------------------------------
// Vtable-pointer initialisers (one-word objects).  The stored constants are
// .rdata addresses pinned by RELOC.
// ---------------------------------------------------------------------------
struct VtblCtorA {
    void* m_vt;  // +0x00
    VtblCtorA();
};
DECOMP_OFFSET_ASSERT(VtblCtorA, m_vt, 0x00);

struct VtblCtorB {
    void* m_vt;  // +0x00
    VtblCtorB();
};
DECOMP_OFFSET_ASSERT(VtblCtorB, m_vt, 0x00);

struct VtblCtorC {
    void* m_vt;  // +0x00
    VtblCtorC();
};
DECOMP_OFFSET_ASSERT(VtblCtorC, m_vt, 0x00);

// ---------------------------------------------------------------------------
// Four-word zero initialiser.
// ---------------------------------------------------------------------------
struct Zero4 {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    s32 m_d;  // +0x0C
    void Clear();
};
DECOMP_OFFSET_ASSERT(Zero4, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Zero4, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Zero4, m_c, 0x08);
DECOMP_OFFSET_ASSERT(Zero4, m_d, 0x0C);

// ---------------------------------------------------------------------------
// Four-word constructor from four arguments.
// ---------------------------------------------------------------------------
struct Four4 {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    s32 m_d;  // +0x0C
    void Set(s32 a, s32 b, s32 c, s32 d);
};
DECOMP_OFFSET_ASSERT(Four4, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Four4, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Four4, m_c, 0x08);
DECOMP_OFFSET_ASSERT(Four4, m_d, 0x0C);

// ---------------------------------------------------------------------------
// 12-word blocks copied to a caller buffer.  Mat12 keeps the block at +0x20,
// Mat12b at +0x00.
// ---------------------------------------------------------------------------
struct Twelve {
    s32 m_w[12];
};

struct Mat12 {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    Twelve m_v;        // +0x20
    void CopyTo(Twelve* out) const;
};
DECOMP_OFFSET_ASSERT(Mat12, m_v, 0x20);

struct Mat12b {
    Twelve m_v;  // +0x00
    void CopyTo(Twelve* out) const;
};
DECOMP_OFFSET_ASSERT(Mat12b, m_v, 0x00);

// ---------------------------------------------------------------------------
// float slot at +0x10.
// ---------------------------------------------------------------------------
struct FloatAt10 {
    u8 m_pad00[0x10];  // +0x00..+0x0F
    float m_v;         // +0x10
    void Set(float v);
};
DECOMP_OFFSET_ASSERT(FloatAt10, m_v, 0x10);

// ---------------------------------------------------------------------------
// 32-bit tagged word at +0x3C: the low 24 bits plus bits 30-31 are the value,
// bits 24-29 are a separate tag.
// ---------------------------------------------------------------------------
struct Bits3c {
    u8 m_pad00[0x3C];  // +0x00..+0x3B
    s32 m_bits;        // +0x3C
    void SetBits(s32 v);
    s32 GetBits() const;
    int IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(Bits3c, m_bits, 0x3C);

// ---------------------------------------------------------------------------
// u16 flag word at +0x0C.
// ---------------------------------------------------------------------------
struct Flags16c {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    u16 m_flags;       // +0x0C
    int GetLow() const;
    int GetBit11() const;
};
DECOMP_OFFSET_ASSERT(Flags16c, m_flags, 0x0C);

// ---------------------------------------------------------------------------
// Inline item pool: 8 words at +0x20 and a count at +0x40.
// ---------------------------------------------------------------------------
struct Pool {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    s32 m_items[8];    // +0x20..+0x3F
    u32 m_count;       // +0x40
    void Add(s32 v);
    void Store(s32 v);
};
DECOMP_OFFSET_ASSERT(Pool, m_items, 0x20);
DECOMP_OFFSET_ASSERT(Pool, m_count, 0x40);

// ---------------------------------------------------------------------------
// Tagged word at +0x5C (same layout as Bits3c).
// ---------------------------------------------------------------------------
struct Mask5c {
    u8 m_pad00[0x5C];  // +0x00..+0x5B
    s32 m_bits;        // +0x5C
    s32 Get() const;
};
DECOMP_OFFSET_ASSERT(Mask5c, m_bits, 0x5C);

// ---------------------------------------------------------------------------
// u16 slot at +0x14.
// ---------------------------------------------------------------------------
struct U16Slot {
    u8 m_pad00[0x14];  // +0x00..+0x13
    u16 m_v;           // +0x14
    void Set(u16 v);
};
DECOMP_OFFSET_ASSERT(U16Slot, m_v, 0x14);

// ---------------------------------------------------------------------------
// Byte slot at +0x00.  Set keeps the plain void form; SetB is the identical
// copy that returns this.
// ---------------------------------------------------------------------------
struct ByteSlot {
    u8 m_v;  // +0x00
    void Set(u8 v);
    void SetB(u8 v);
};
DECOMP_OFFSET_ASSERT(ByteSlot, m_v, 0x00);

// ---------------------------------------------------------------------------
// u16 slot at +0x00 with a this-returning setter (two identical VAs).
// ---------------------------------------------------------------------------
struct Self16A {
    u16 m_v;  // +0x00
    Self16A* Set(u16 v);
};
DECOMP_OFFSET_ASSERT(Self16A, m_v, 0x00);

struct Self16B {
    u16 m_v;  // +0x00
    Self16B* Set(u16 v);
};
DECOMP_OFFSET_ASSERT(Self16B, m_v, 0x00);

// ---------------------------------------------------------------------------
// u16 sentinel comparison: 0xFFFF means "unset".
// ---------------------------------------------------------------------------
struct U16Cmp {
    u16 m_v;  // +0x00
    bool IsSet() const;
};
DECOMP_OFFSET_ASSERT(U16Cmp, m_v, 0x00);

// ---------------------------------------------------------------------------
// byte slot at +0x00 with a this-returning setter.
// ---------------------------------------------------------------------------
struct Self8 {
    u8 m_v;  // +0x00
    Self8* Set(u8 v);
};
DECOMP_OFFSET_ASSERT(Self8, m_v, 0x00);

// ---------------------------------------------------------------------------
// 64-byte-stride element table (element pointer at +0x00).  Three identical
// index accessors.
// ---------------------------------------------------------------------------
struct Elem64 {
    s32 m_w[16];
};
struct Tab64 {
    Elem64* m_base;  // +0x00
    Elem64* At(int i);
    Elem64* AtB(int i);
    Elem64* AtC(int i);
};
DECOMP_OFFSET_ASSERT(Tab64, m_base, 0x00);

// ---------------------------------------------------------------------------
// Six-byte element table.
// ---------------------------------------------------------------------------
struct Elem6 {
    s16 m_w[3];
};
struct Elem6Tab {
    Elem6* m_base;  // +0x00
    Elem6* At(int i);
};
DECOMP_OFFSET_ASSERT(Elem6Tab, m_base, 0x00);

// ---------------------------------------------------------------------------
// 48-byte element table.
// ---------------------------------------------------------------------------
struct Elem48 {
    s32 m_w[12];
};
struct Elem48Tab {
    Elem48* m_base;  // +0x00
    Elem48* At(int i);
    Elem48* AtB(int i);
};
DECOMP_OFFSET_ASSERT(Elem48Tab, m_base, 0x00);

// ---------------------------------------------------------------------------
// Three-word constructor.
// ---------------------------------------------------------------------------
struct Triple3 {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    void Set(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(Triple3, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple3, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple3, m_c, 0x08);

// ---------------------------------------------------------------------------
// Two vtable-like pointers (at +0x00 and +0x10), stored from the constructor
// body in reverse address order.
// ---------------------------------------------------------------------------
struct TwoVtbl {
    void* m_vt;        // +0x00
    u8 m_pad04[0x0C];  // +0x04..+0x0F
    void* m_vt2;       // +0x10
    void Init();
};
DECOMP_OFFSET_ASSERT(TwoVtbl, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(TwoVtbl, m_vt2, 0x10);

// ---------------------------------------------------------------------------
// Pointer table at +0x48.  The second stack argument is unused by the body
// (the retail ABI still pops it: ret 8).
// ---------------------------------------------------------------------------
struct Elem16 {
    s32 m_w[4];
};
struct At8 {
    u8 m_pad00[0x48];  // +0x00..+0x47
    Elem16* m_base;   // +0x48
    Elem16* At(int i, int unused);
};
DECOMP_OFFSET_ASSERT(At8, m_base, 0x48);

// ---------------------------------------------------------------------------
// Two float getters (+0x1C and +0x2C).
// ---------------------------------------------------------------------------
struct FloatAt1c {
    u8 m_pad00[0x1C];  // +0x00..+0x1B
    float m_a;        // +0x1C
    u8 m_pad20[0x0C];  // +0x20..+0x2B
    float m_b;        // +0x2C
    void GetA(float* out) const;
    void GetB(float* out) const;
};
DECOMP_OFFSET_ASSERT(FloatAt1c, m_a, 0x1C);
DECOMP_OFFSET_ASSERT(FloatAt1c, m_b, 0x2C);

// ---------------------------------------------------------------------------
// byte slot at +0x16.
// ---------------------------------------------------------------------------
struct ByteAt16 {
    u8 m_pad00[0x16];  // +0x00..+0x15
    u8 m_v;            // +0x16
    void Set(u8 v);
};
DECOMP_OFFSET_ASSERT(ByteAt16, m_v, 0x16);

// ---------------------------------------------------------------------------
// u16 compare: m_v < v (unsigned).
// ---------------------------------------------------------------------------
struct Less16 {
    u16 m_v;  // +0x00
    bool Less(u16 v) const;
};
DECOMP_OFFSET_ASSERT(Less16, m_v, 0x00);

// ---------------------------------------------------------------------------
// 64-byte-stride table indexed by a u16 (four identical accessors).
// ---------------------------------------------------------------------------
struct Tab64b {
    Elem64* m_base;  // +0x00
    Elem64* At(u16 i);
    Elem64* AtB(u16 i);
    Elem64* AtC(u16 i);
    Elem64* AtD(u16 i);
};
DECOMP_OFFSET_ASSERT(Tab64b, m_base, 0x00);

// ---------------------------------------------------------------------------
// Three-word constructor that also takes a fourth (unused) stack argument
// (ret 16).
// ---------------------------------------------------------------------------
struct Four3 {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    void Set(s32 a, s32 b, s32 c, s32 unused);
};
DECOMP_OFFSET_ASSERT(Four3, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Four3, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Four3, m_c, 0x08);

// ---------------------------------------------------------------------------
// 64-byte-stride table with two element pointers (+0x08 and +0x18).
// ---------------------------------------------------------------------------
struct Tab64c {
    u8 m_pad00[0x08];  // +0x00..+0x07
    Elem64* m_at08;   // +0x08
    u8 m_pad0c[0x0C];  // +0x0C..+0x17
    Elem64* m_at18;   // +0x18
    Elem64* AtA(u16 i);  // uses +0x18
    Elem64* AtB(u16 i);  // uses +0x08
};
DECOMP_OFFSET_ASSERT(Tab64c, m_at08, 0x08);
DECOMP_OFFSET_ASSERT(Tab64c, m_at18, 0x18);

// ---------------------------------------------------------------------------
// Initialiser with a vtable-like pointer and three fields.
// ---------------------------------------------------------------------------
struct CtorA {
    void* m_vt;       // +0x00
    u8 m_pad04[0x02]; // +0x04..+0x05
    u16 m_6;          // +0x06
    s32 m_8;          // +0x08
    s32 m_c;          // +0x0C
    CtorA* Init(s32 arg);
};
DECOMP_OFFSET_ASSERT(CtorA, m_6, 0x06);
DECOMP_OFFSET_ASSERT(CtorA, m_8, 0x08);
DECOMP_OFFSET_ASSERT(CtorA, m_c, 0x0C);

// ---------------------------------------------------------------------------
// Initialiser with a float at +0x10.
// ---------------------------------------------------------------------------
struct CtorB {
    void* m_vt;       // +0x00
    u8 m_pad04[0x02]; // +0x04..+0x05
    u16 m_6;          // +0x06
    s32 m_8;          // +0x08
    s32 m_c;          // +0x0C
    float m_10;       // +0x10
    CtorB* Init(s32 arg, float f);
};
DECOMP_OFFSET_ASSERT(CtorB, m_6, 0x06);
DECOMP_OFFSET_ASSERT(CtorB, m_8, 0x08);
DECOMP_OFFSET_ASSERT(CtorB, m_c, 0x0C);
DECOMP_OFFSET_ASSERT(CtorB, m_10, 0x10);

// ---------------------------------------------------------------------------
// u16 at +0x04 copied out.
// ---------------------------------------------------------------------------
struct U16At4 {
    u8 m_pad00[0x04];  // +0x00..+0x03
    u16 m_v;           // +0x04
    u16* Get(u16* out) const;
};
DECOMP_OFFSET_ASSERT(U16At4, m_v, 0x04);

// ---------------------------------------------------------------------------
// Three-word store; the third word gets the high bit forced on.
// ---------------------------------------------------------------------------
struct TripleOr {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    void Set(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(TripleOr, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TripleOr, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TripleOr, m_c, 0x08);

// ---------------------------------------------------------------------------
// Two-word link: field at +0x08 mirrors the source object's field at +0x08,
// field at +0x0C takes the source pointer.
// ---------------------------------------------------------------------------
struct LinkPair {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_8;           // +0x08
    s32 m_c;           // +0x0C
    LinkPair* Assign(LinkPair* p);
    LinkPair* Assign2(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(LinkPair, m_8, 0x08);
DECOMP_OFFSET_ASSERT(LinkPair, m_c, 0x0C);

// ---------------------------------------------------------------------------
// Two-word constructor.
// ---------------------------------------------------------------------------
struct Pair2 {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    void Set(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(Pair2, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Pair2, m_b, 0x04);

// ---------------------------------------------------------------------------
// float at +0x0C copied from another object.
// ---------------------------------------------------------------------------
struct FloatAtC {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    float m_c;         // +0x0C
    void CopyFrom(FloatAtC* p);
};
DECOMP_OFFSET_ASSERT(FloatAtC, m_c, 0x0C);

// ---------------------------------------------------------------------------
// Word at +0x00 and word at +0x10.
// ---------------------------------------------------------------------------
struct Init2 {
    s32 m_0;           // +0x00
    u8 m_pad04[0x0C];  // +0x04..+0x0F
    s32 m_10;          // +0x10
    void Init();
};
DECOMP_OFFSET_ASSERT(Init2, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Init2, m_10, 0x10);

// ---------------------------------------------------------------------------
// Wider initialiser: words at +0x00, +0x10, u16 at +0x20/+0x22, words at
// +0x24/+0x28.
// ---------------------------------------------------------------------------
struct InitBig {
    s32 m_0;           // +0x00
    u8 m_pad04[0x0C];  // +0x04..+0x0F
    s32 m_10;          // +0x10
    u8 m_pad14[0x0C];  // +0x14..+0x1F
    u16 m_20;          // +0x20
    u16 m_22;          // +0x22
    s32 m_24;          // +0x24
    s32 m_28;          // +0x28
    InitBig* Init();
};
DECOMP_OFFSET_ASSERT(InitBig, m_0, 0x00);
DECOMP_OFFSET_ASSERT(InitBig, m_10, 0x10);
DECOMP_OFFSET_ASSERT(InitBig, m_20, 0x20);
DECOMP_OFFSET_ASSERT(InitBig, m_22, 0x22);
DECOMP_OFFSET_ASSERT(InitBig, m_24, 0x24);
DECOMP_OFFSET_ASSERT(InitBig, m_28, 0x28);

// ---------------------------------------------------------------------------
// Three words at +0x20 cleared to zero (32-bit stores).
// ---------------------------------------------------------------------------
struct Clear3 {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    s32 m_20;          // +0x20
    s32 m_24;          // +0x24
    s32 m_28;          // +0x28
    Clear3* Clear();
};
DECOMP_OFFSET_ASSERT(Clear3, m_20, 0x20);
DECOMP_OFFSET_ASSERT(Clear3, m_24, 0x24);
DECOMP_OFFSET_ASSERT(Clear3, m_28, 0x28);

// ---------------------------------------------------------------------------
// Word at +0x1C.
// ---------------------------------------------------------------------------
struct Set1c {
    u8 m_pad00[0x1C];  // +0x00..+0x1B
    s32 m_v;           // +0x1C
    void Set(s32 v);
};
DECOMP_OFFSET_ASSERT(Set1c, m_v, 0x1C);

// ---------------------------------------------------------------------------
// Sign test on the word at +0x00.
// ---------------------------------------------------------------------------
struct SignCheck {
    u32 m_v;  // +0x00
    bool IsPositive() const;
};
DECOMP_OFFSET_ASSERT(SignCheck, m_v, 0x00);

// ---------------------------------------------------------------------------
// byte slot at +0x00, this-returning setter.
// ---------------------------------------------------------------------------
struct Self8B {
    u8 m_v;  // +0x00
    Self8B* Set(u8 v);
};
DECOMP_OFFSET_ASSERT(Self8B, m_v, 0x00);

// ---------------------------------------------------------------------------
// Three-word initialiser with the high bit set in the last word.  The same
// body appears at three VAs.
// ---------------------------------------------------------------------------
struct Init8000 {
    s32 m_0;  // +0x00
    s32 m_4;  // +0x04
    s32 m_8;  // +0x08
    Init8000* Init();
    Init8000* InitB();
    Init8000* InitC();
};
DECOMP_OFFSET_ASSERT(Init8000, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Init8000, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Init8000, m_8, 0x08);

// ---------------------------------------------------------------------------
// 20-byte element table.
// ---------------------------------------------------------------------------
struct Elem20 {
    s32 m_w[5];
};
struct Tab20 {
    Elem20* m_base;  // +0x00
    Elem20* At(int i);
    Elem20* AtB(int i);
};
DECOMP_OFFSET_ASSERT(Tab20, m_base, 0x00);

// ---------------------------------------------------------------------------
// Word at +0x08 with the top two bits masked off.
// ---------------------------------------------------------------------------
struct Mask8 {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_v;           // +0x08
    s32 Get() const;
};
DECOMP_OFFSET_ASSERT(Mask8, m_v, 0x08);

// ---------------------------------------------------------------------------
// Four floats broadcast from one argument; +0x0C is cleared first.
// ---------------------------------------------------------------------------
struct Float4 {
    float m_0;  // +0x00
    float m_4;  // +0x04
    float m_8;  // +0x08
    float m_c;  // +0x0C
    void Set(float v);
};
DECOMP_OFFSET_ASSERT(Float4, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Float4, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Float4, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Float4, m_c, 0x0C);

// ---------------------------------------------------------------------------
// 0x14-byte element used by the clearing loop (only the first three words are
// written here).
// ---------------------------------------------------------------------------
struct Elem14 {
    s32 m_0;           // +0x00
    s32 m_4;           // +0x04
    s32 m_8;           // +0x08
    u8 m_pad0c[0x08];  // +0x0C..+0x13
};
DECOMP_SIZE_ASSERT(Elem14, 0x14);
DECOMP_OFFSET_ASSERT(Elem14, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Elem14, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Elem14, m_8, 0x08);

// ---------------------------------------------------------------------------
// Four-float vector and helpers over it.
// ---------------------------------------------------------------------------
struct Vec4 {
    float m_0;  // +0x00
    float m_4;  // +0x04
    float m_8;  // +0x08
    float m_c;  // +0x0C
    Vec4(float x, float y, float z, float w);
};
DECOMP_OFFSET_ASSERT(Vec4, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Vec4, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Vec4, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Vec4, m_c, 0x0C);

// 16-byte copy from a source vector.
struct Copy4 {
    Vec4 m_v;  // +0x00
    void Set(const Vec4* p);
};
DECOMP_OFFSET_ASSERT(Copy4, m_v, 0x00);

// Sum of the vectors at +0x00 and +0x20 written to a caller vector.
struct SumVec {
    Vec4 m_lo;         // +0x00
    u8 m_pad10[0x10];  // +0x10..+0x1F
    Vec4 m_hi;         // +0x20
    void Sum(Vec4* out) const;
};
DECOMP_OFFSET_ASSERT(SumVec, m_lo, 0x00);
DECOMP_OFFSET_ASSERT(SumVec, m_hi, 0x20);

// Four-float rotations of the source vector.
struct Rot4 {
    Vec4 m_v;  // +0x00
    void RotL1(const Vec4* p);
    void RotR1(const Vec4* p);
    void RotL2(const Vec4* p);
};
DECOMP_OFFSET_ASSERT(Rot4, m_v, 0x00);

// 16-byte element table: element i+2 is overwritten with *v.
struct SetElem {
    Elem16 m_elems[8];  // +0x00
    void SetAt(int i, const Elem16* v);
};
DECOMP_OFFSET_ASSERT(SetElem, m_elems, 0x00);

// ---------------------------------------------------------------------------
// Initialiser with a vtable-like pointer and a conditional word clear.
// ---------------------------------------------------------------------------
struct CondInit {
    void* m_vt;        // +0x00
    u8 m_pad04[0x02];  // +0x04..+0x05
    u16 m_6;           // +0x06
    s32 m_8;           // +0x08
    s32 m_c;           // +0x0C
    CondInit* Init(s32 p);
    CondInit* Init2(s32 p);
};
DECOMP_OFFSET_ASSERT(CondInit, m_6, 0x06);
DECOMP_OFFSET_ASSERT(CondInit, m_8, 0x08);
DECOMP_OFFSET_ASSERT(CondInit, m_c, 0x0C);

// ---------------------------------------------------------------------------
// Two-argument initialiser with a conditional biased pointer store.
// ---------------------------------------------------------------------------
struct TwoArgInit {
    void* m_vt;        // +0x00
    u8 m_pad04[0x04];  // +0x04..+0x07
    s32 m_8;           // +0x08
    s32 m_c;           // +0x0C
    s32 m_10;          // +0x10
    TwoArgInit* Init(s32 a, void* b);
};
DECOMP_OFFSET_ASSERT(TwoArgInit, m_8, 0x08);
DECOMP_OFFSET_ASSERT(TwoArgInit, m_c, 0x0C);
DECOMP_OFFSET_ASSERT(TwoArgInit, m_10, 0x10);

// ---------------------------------------------------------------------------
// Vtable initialiser shared shape with a float member assigned twice.
// ---------------------------------------------------------------------------
struct FloatObjA {
    void* m_vt;       // +0x00
    float m_4;        // +0x04
    u8 m_8;           // +0x08
    u8 m_pad09[0x03];  // +0x09..+0x0B
    s32 m_c;          // +0x0C
    FloatObjA* Init(void* p);
};
DECOMP_OFFSET_ASSERT(FloatObjA, m_4, 0x04);
DECOMP_OFFSET_ASSERT(FloatObjA, m_8, 0x08);
DECOMP_OFFSET_ASSERT(FloatObjA, m_c, 0x0C);

struct FloatObjB {
    void* m_vt;  // +0x00
    float m_4;   // +0x04
    s32 m_8;     // +0x08
    FloatObjB* Init(void* p);
};
DECOMP_OFFSET_ASSERT(FloatObjB, m_4, 0x04);
DECOMP_OFFSET_ASSERT(FloatObjB, m_8, 0x08);

// ---------------------------------------------------------------------------
// Vtable initialiser returning this (same field layout as CtorA).
// ---------------------------------------------------------------------------
struct CtorC {
    void* m_vt;        // +0x00
    u8 m_pad04[0x02];  // +0x04..+0x05
    u16 m_6;           // +0x06
    s32 m_8;           // +0x08
    s32 m_c;           // +0x0C
    CtorC* Init(s32 arg);
};
DECOMP_OFFSET_ASSERT(CtorC, m_6, 0x06);
DECOMP_OFFSET_ASSERT(CtorC, m_8, 0x08);
DECOMP_OFFSET_ASSERT(CtorC, m_c, 0x0C);

// ---------------------------------------------------------------------------
// Column/row extraction: three strided floats plus a constant 1.0.
// ---------------------------------------------------------------------------
struct RowExtract {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    float m_0c;        // +0x0C
    u8 m_pad10[0x0C];  // +0x10..+0x1B
    float m_1c;        // +0x1C
    u8 m_pad20[0x0C];  // +0x20..+0x2B
    float m_2c;        // +0x2C
    Vec4 Get() const;
};
DECOMP_OFFSET_ASSERT(RowExtract, m_0c, 0x0C);
DECOMP_OFFSET_ASSERT(RowExtract, m_1c, 0x1C);
DECOMP_OFFSET_ASSERT(RowExtract, m_2c, 0x2C);

// ---------------------------------------------------------------------------
// Component-wise multiply of two vectors into this (ret 8).
// ---------------------------------------------------------------------------
struct MulVec {
    Vec4 m_r0;  // +0x00
    Vec4 m_r1;  // +0x10
    Vec4 m_r2;  // +0x20
    void Mul(const MulVec* a, const MulVec* b);
};
DECOMP_OFFSET_ASSERT(MulVec, m_r0, 0x00);
DECOMP_OFFSET_ASSERT(MulVec, m_r1, 0x10);
DECOMP_OFFSET_ASSERT(MulVec, m_r2, 0x20);

// ---------------------------------------------------------------------------
// Sign application: each mask bit 0 negates the matching source component.
// ---------------------------------------------------------------------------
struct SignApply {
    Vec4 m_v;  // +0x00
    void Apply(const Vec4* v, const s32* mask);
};
DECOMP_OFFSET_ASSERT(SignApply, m_v, 0x00);

// ---------------------------------------------------------------------------
// Re-initialising object: two vtable-like pointers stored at +0x00 and +0x10
// with conditional fields.
// ---------------------------------------------------------------------------
struct MultiVtbl {
    void* m_vt;        // +0x00
    u8 m_pad04[0x08];  // +0x04..+0x0B
    s32 m_c;           // +0x0C
    s32 m_10;          // +0x10
    u8 m_14;           // +0x14
    u8 m_15;           // +0x15
    MultiVtbl* Init(s32 p);
};
DECOMP_OFFSET_ASSERT(MultiVtbl, m_c, 0x0C);
DECOMP_OFFSET_ASSERT(MultiVtbl, m_10, 0x10);
DECOMP_OFFSET_ASSERT(MultiVtbl, m_15, 0x15);

}  // namespace exe_v
