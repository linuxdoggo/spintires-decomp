#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x006e0000..0x006fffff leaf helpers (unit exe/exe_x).
//
// The 0x006e..0x006f range is mostly template-instantiation soup from the
// exe's container and math headers: vector-like { first, count, capacity }
// triples, bit-span accessors, element-index helpers and a few x87 wrappers.
// The exe ships stripped, so the class and method names below are this
// project's own reconstruction; offsets and shapes come from the disassembly.
// ---------------------------------------------------------------------------

namespace exe_x {

// ---------------------------------------------------------------------------
// Bit span: a float payload block at +0x00..+0x20, a flag word at +0x3C and a
// bit count at +0xB4. The accessors at 0x006e26e0..0x006e2760 and the float
// setters at 0x006e4970..0x006e49e0 all operate on this layout.
// ---------------------------------------------------------------------------
struct BitSpan {
    float m_f00;        // +0x00
    float m_f04;        // +0x04
    float m_f08;        // +0x08
    float m_f0C;        // +0x0C
    float m_f10;        // +0x10
    float m_f14;        // +0x14
    float m_f18;        // +0x18
    u8 m_b1C;           // +0x1C
    u8 m_b1D;           // +0x1D
    u8 m_b1E;           // +0x1E
    u8 m_b1F;           // +0x1F
    u8 m_b20;           // +0x20
    u8 m_pad21[0x1B];   // +0x21..+0x3B
    u32 m_flags3C;      // +0x3C
    u8 m_pad40[0x74];   // +0x40..+0xB3
    u32 m_bitsB4;       // +0xB4

    void SetF10(float v);
    void SetF10b(float v);
    void SetF14(float v);
    void SetF18(float v);
    float GetF10() const;
    float GetF14() const;
    float GetF18() const;
    void SetBits(u32 v);
    u32 GetBits() const;
    u8* Ptr30();
    u32 ShiftIn(u32 v) const;
    u32 MaskIn(u32 v) const;
    u32 SignBit(u32 v) const;
};
DECOMP_OFFSET_ASSERT(BitSpan, m_f10, 0x10);
DECOMP_OFFSET_ASSERT(BitSpan, m_f14, 0x14);
DECOMP_OFFSET_ASSERT(BitSpan, m_f18, 0x18);
DECOMP_OFFSET_ASSERT(BitSpan, m_flags3C, 0x3C);
DECOMP_OFFSET_ASSERT(BitSpan, m_bitsB4, 0xB4);

// ---------------------------------------------------------------------------
// Byte-wide comparison helpers: compare the first byte of this with a value
// and write the boolean result through an out pointer.
// ---------------------------------------------------------------------------
struct ByteEq {
    u8 m_value;   // +0x00
    bool* Eq(bool* out, u8 value) const;
    bool* Eq2(bool* out, u8 value) const;
    bool* Ne(bool* out, u8 value) const;
};
DECOMP_OFFSET_ASSERT(ByteEq, m_value, 0x00);

// ---------------------------------------------------------------------------
// Vector-like container: { first, count, capacity }. The capacity's high two
// bits are flags; the low 30 bits are the element capacity. ElemSize is the
// element stride used by At(); Tag distinguishes otherwise identical
// instantiations that the binary keeps as separate functions.
// ---------------------------------------------------------------------------
template <int ElemSize, int Tag>
struct VecT {
    u8* m_first;   // +0x00
    int m_count;   // +0x04
    u32 m_cap;     // +0x08

    VecT<ElemSize, Tag>* Init();
    VecT<ElemSize, Tag>* Clear();
    int Count() const;
    u8* Begin();
    u32 CapMasked() const;
    void ClearCount();
    u8* At(int index);
    void Assign(u8* first, int count, u32 cap);
    void Assign2(u8* first, int count, u32 cap);
    void AssignEx(u8* first, int count, u32 cap, int unused);
    void AssignKeepCap(u8* first, int count, u32 cap);
    VecT<ElemSize, Tag>* AssignKeepCapRet(u8* first, int count, u32 cap);
    int Reserve(void* alloc, int count);
    u32 Get(int index) const;
};
typedef VecT<4, 0> VecT4;
DECOMP_OFFSET_ASSERT(VecT4, m_first, 0x00);
DECOMP_OFFSET_ASSERT(VecT4, m_count, 0x04);
DECOMP_OFFSET_ASSERT(VecT4, m_cap, 0x08);

// ---------------------------------------------------------------------------
// Identity helpers: return this (the ret 4 variant has one ignored argument).
// ---------------------------------------------------------------------------
template <int Tag>
struct SelfT {
    SelfT<Tag>* Self();
};

template <int Tag>
struct SelfRetT {
    SelfRetT<Tag>* SelfRet(int unused);
};

// ---------------------------------------------------------------------------
// Virtual dispatch forwarders: tail-call vtable slot 4 with a scaled index.
// ---------------------------------------------------------------------------
struct VDispatch {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Dispatch(int a, int index);

    void Call112(int a, int index);
    void Call4(int a, int index);
    void Call64(int a, int index);
};

// ---------------------------------------------------------------------------
// Small structs keyed by the offset of their single payload field.
// ---------------------------------------------------------------------------
struct Field0C {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    u32 m_value;       // +0x0C
    void Set3();
};
DECOMP_OFFSET_ASSERT(Field0C, m_value, 0x0C);

struct Wide56 {
    u8 m_pad00[0x34];   // +0x00..+0x33
    u8* m_first;       // +0x34
    u8* m_last;        // +0x38
    u8* GetLast();
    u8* At(int index);
};
DECOMP_OFFSET_ASSERT(Wide56, m_first, 0x34);
DECOMP_OFFSET_ASSERT(Wide56, m_last, 0x38);

struct Tri3 {
    u8 m_pad00[0x40];   // +0x00..+0x3F
    u32 m_d40;         // +0x40
    u32 m_d44;         // +0x44
    u32 m_d48;         // +0x48
    Tri3* Clear();
};
DECOMP_OFFSET_ASSERT(Tri3, m_d40, 0x40);
DECOMP_OFFSET_ASSERT(Tri3, m_d44, 0x44);
DECOMP_OFFSET_ASSERT(Tri3, m_d48, 0x48);

// A 16-byte payload copied as four dwords.
struct Quad16 {
    u32 m_d0;   // +0x00
    u32 m_d4;   // +0x04
    u32 m_d8;   // +0x08
    u32 m_dC;   // +0x0C
};
DECOMP_SIZE_ASSERT(Quad16, 16);

// Property section: GetFormatID copies the 16-byte GUID out.
struct CPropertySection {
    Quad16 m_formatID;   // +0x00
    Quad16* GetFormatID(Quad16* out) const;
};
DECOMP_OFFSET_ASSERT(CPropertySection, m_formatID, 0x00);

// 16-byte source view used by the copy helpers.
struct Quad16Src {
    Quad16 m_value;   // +0x00
    Quad16Src* CopyFrom(Quad16Src* src);
    void CopyFrom2(Quad16Src* src);
};
DECOMP_OFFSET_ASSERT(Quad16Src, m_value, 0x00);

// Two-dword element used by the 8-byte copy loops.
struct Pair8 {
    u32 m_a;   // +0x00
    u32 m_b;   // +0x04
};
DECOMP_SIZE_ASSERT(Pair8, 8);

// ---------------------------------------------------------------------------
// Wide record initialised by 0x006e3af0 and consumed by 0x006e3b30.
// ---------------------------------------------------------------------------
struct WideRec {
    u8 m_b0;            // +0x00
    u8 m_b1;            // +0x01
    u16 m_w2;           // +0x02
    u32 m_d4;           // +0x04
    u16 m_w8;           // +0x08
    u16 m_wA;           // +0x0A
    u32 m_dC;           // +0x0C
    u32 m_d10;          // +0x10
    u32 m_d14;          // +0x14
    u32 m_d18;          // +0x18
    u32 m_d1C;          // +0x1C
    u32 m_d20;          // +0x20
    u32 m_d24;          // +0x24
    u32 m_d28;          // +0x28
    u8 m_pad2C[0x14];    // +0x2C..+0x3F
    WideRec* Init();
};
DECOMP_OFFSET_ASSERT(WideRec, m_b0, 0x00);
DECOMP_OFFSET_ASSERT(WideRec, m_w2, 0x02);
DECOMP_OFFSET_ASSERT(WideRec, m_d4, 0x04);
DECOMP_OFFSET_ASSERT(WideRec, m_w8, 0x08);
DECOMP_OFFSET_ASSERT(WideRec, m_wA, 0x0A);
DECOMP_OFFSET_ASSERT(WideRec, m_dC, 0x0C);
DECOMP_OFFSET_ASSERT(WideRec, m_d1C, 0x1C);
DECOMP_SIZE_ASSERT(WideRec, 0x40);

// ---------------------------------------------------------------------------
// Pair-like block initialised by 0x006e4f50 (first at +0x00, then two
// { count, cap } pairs at +0x04 and +0x10, element count at +0x20).
// ---------------------------------------------------------------------------
struct PairBlock {
    u32 m_first;        // +0x00
    u32 m_countA;       // +0x04
    u32 m_capA;         // +0x08
    u32 m_capA2;        // +0x0C
    u32 m_countB;       // +0x10
    u32 m_capB;         // +0x14
    u32 m_capB2;        // +0x18
    u32 m_countC;       // +0x1C
    u32 m_size20;       // +0x20
    PairBlock* Init(u32 first);
};
DECOMP_OFFSET_ASSERT(PairBlock, m_first, 0x00);
DECOMP_OFFSET_ASSERT(PairBlock, m_countA, 0x04);
DECOMP_OFFSET_ASSERT(PairBlock, m_capA, 0x08);
DECOMP_OFFSET_ASSERT(PairBlock, m_capA2, 0x0C);
DECOMP_OFFSET_ASSERT(PairBlock, m_countB, 0x10);
DECOMP_OFFSET_ASSERT(PairBlock, m_capB, 0x14);
DECOMP_OFFSET_ASSERT(PairBlock, m_capB2, 0x18);
DECOMP_OFFSET_ASSERT(PairBlock, m_countC, 0x1C);
DECOMP_OFFSET_ASSERT(PairBlock, m_size20, 0x20);

// ---------------------------------------------------------------------------
// Empty function bodies (the target is a single `ret`).
// ---------------------------------------------------------------------------
template <int Tag>
struct EmptyT {
    void Nothing();
};

// ---------------------------------------------------------------------------
// Free helpers.
// ---------------------------------------------------------------------------

// u16 element copy: dst[i] = src[i] for n > 0.
void __cdecl CopyWords(u16* dst, const u16* src, int n);

// u32 element clear: p[i] = 0 for n > 0 (null p skipped).
void __cdecl ClearWords(u32* p, int n);

// u32 element copy of 8-byte elements with null-destination skip.
void __cdecl CopyPairs32(Pair8* dst, int n, const Pair8* src);

// base + a * b (eight identical instantiations in the binary).
int __cdecl AddMul0(int base, int a, int b);
int __cdecl AddMul1(int base, int a, int b);
int __cdecl AddMul2(int base, int a, int b);
int __cdecl AddMul3(int base, int a, int b);
int __cdecl AddMul4(int base, int a, int b);
int __cdecl AddMul5(int base, int a, int b);
int __cdecl AddMul6(int base, int a, int b);
int __cdecl AddMul7(int base, int a, int b);

// Range initialiser for 0x40-byte records (0x006e3b30).
void __cdecl InitArray(WideRec* p, int n);

// ---------------------------------------------------------------------------
// Mask helper: m_value = *a & ~*b (0x006e8c80).
// ---------------------------------------------------------------------------
struct MaskOp {
    u32 m_value;   // +0x00
    void AndNot(const u32* a, const u32* b);
};
DECOMP_OFFSET_ASSERT(MaskOp, m_value, 0x00);

// ---------------------------------------------------------------------------
// Pair of dwords compared by the IsNotEqual predicate (0x006e8cd0).
// ---------------------------------------------------------------------------
struct Pair0C {
    u32 m_d0;    // +0x00
    u8 m_pad4[0x08];  // +0x04..+0x0B
    u32 m_dC;    // +0x0C
    bool* IsNotEqual(bool* out) const;
};
DECOMP_OFFSET_ASSERT(Pair0C, m_d0, 0x00);
DECOMP_OFFSET_ASSERT(Pair0C, m_dC, 0x0C);

// ---------------------------------------------------------------------------
// Inline 4-byte table at the object start (0x006e8cb0).
// ---------------------------------------------------------------------------
struct Table4 {
    u32 m_table[1];   // +0x00
    u32 Get(int index) const;
};
DECOMP_OFFSET_ASSERT(Table4, m_table, 0x00);

// ---------------------------------------------------------------------------
// Non-template helpers in the 0x006e8000..0x006ecfff range.
// ---------------------------------------------------------------------------
int __cdecl Add(int a, int b);

// 16-byte element copy: dst[i] = src[i] for n > 0.
void __cdecl CopyQuads(Quad16* dst, const Quad16* src, int n);

// ---------------------------------------------------------------------------
// First-field setter that returns this (0x006ea2b0).
// ---------------------------------------------------------------------------
struct FirstSetter {
    u32 m_first;   // +0x00
    FirstSetter* SetFirst(u32 v);
};
DECOMP_OFFSET_ASSERT(FirstSetter, m_first, 0x00);

// ---------------------------------------------------------------------------
// Widening element accessors over a 16-byte stride.
// ---------------------------------------------------------------------------
struct Stride16 {
    u8* At(int index);
};
struct Stride16Base {
    u8 m_pad00[0x18];   // +0x00..+0x17
    u8* m_base;        // +0x18
    void SetAt(int index, u32 value);
};
DECOMP_OFFSET_ASSERT(Stride16Base, m_base, 0x18);

// ---------------------------------------------------------------------------
// Float payload setters/getters (BitSpan layout, separate field sites).
// ---------------------------------------------------------------------------
struct FloatField {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    float m_f0C;       // +0x0C
    void Set(const float* v);
};
DECOMP_OFFSET_ASSERT(FloatField, m_f0C, 0x0C);

// ---------------------------------------------------------------------------
// One-field views at a fixed offset: the stripped binary is full of accessor
// instantiations that read or write a single dword or pointer at a constant
// offset. Tag distinguishes otherwise identical instantiations.
// ---------------------------------------------------------------------------
template <int Offset, int Tag>
struct U32Field {
    u8 m_pad[Offset];   // +0x00..+(Offset-1)
    u32 m_value;       // +Offset
    u32 Get() const;
};

template <int Tag>
struct U32Field0 {
    u32 m_value;   // +0x00
    u32 Get() const;
    void Set(u32 v);
};

template <int Offset, int Tag>
struct PtrField {
    u8 m_pad[Offset];   // +0x00..+(Offset-1)
    u8* m_value;       // +Offset
    u8* Get();
};

// Signed-byte view at offset 0.
template <int Tag>
struct S8At0 {
    s8 m_value;   // +0x00
    int Get() const;
};

// Unsigned-byte view at offset 0.
struct U8At0 {
    u8 m_value;   // +0x00
    u8 Get() const;
};
DECOMP_OFFSET_ASSERT(U8At0, m_value, 0x00);

// Two-level accessor: *(u32*)(*m_ptr + Field).
template <int Field, int Tag>
struct DerefField {
    u32* m_ptr;   // +0x00
    u32 Get() const;
};

// Virtual tail dispatchers: vtable slot N of the object itself.
struct VObj {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    void Call1();
    void Call2();
    void Jump2();
};

// 16-byte payload at a fixed offset, copied out through a pointer argument.
template <int Offset, int Tag>
struct Quad16Out {
    u8 m_pad[Offset];   // +0x00..+(Offset-1)
    Quad16 m_value;    // +Offset
    void CopyTo(Quad16* out) const;
};

struct Quad16At0 {
    Quad16 m_value;   // +0x00
    void CopyTo(Quad16* out) const;
};
DECOMP_OFFSET_ASSERT(Quad16At0, m_value, 0x00);

// Two 16-byte payloads (second at +0x10).
struct Pair16 {
    Quad16 m_d0;    // +0x00
    Quad16 m_d10;   // +0x10
};
DECOMP_OFFSET_ASSERT(Pair16, m_d10, 0x10);
DECOMP_SIZE_ASSERT(Pair16, 0x20);

void __cdecl CopyPair16From(Quad16* dst, const Pair16* src);
void __cdecl CopyPair16To(Pair16* dst, const Quad16* src);


} // namespace exe_x
