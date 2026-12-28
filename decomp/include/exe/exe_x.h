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
    u8* Ptr20();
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

struct Alloc;

// ---------------------------------------------------------------------------
// Uniform "destroy then optionally free via TLS" wrapper family.
// ---------------------------------------------------------------------------
template <int Tag, void (__fastcall *Init)(void*)>
struct TlsDestroyT {
    u8 m_flag;                       // +0x00 (flag byte is unused)
    TlsDestroyT* Destroy(u8 flag);
};

// ---------------------------------------------------------------------------
// Bit span with a word at +0x26 and a bit array starting at +0x50.
// ---------------------------------------------------------------------------
struct BitSet {
    u8 m_pad00[0x26];   // +0x00..+0x25
    u16 m_count26;      // +0x26
    u8 m_pad28[0x28];   // +0x28..+0x4F
    u32 m_bits50[1];    // +0x50
    void Clear(u32 index);
    void Set(u32 index);
    u32 Test(u32 index) const;
};
DECOMP_OFFSET_ASSERT(BitSet, m_count26, 0x26);
DECOMP_OFFSET_ASSERT(BitSet, m_bits50, 0x50);

// ---------------------------------------------------------------------------
// 48-byte record copied as twelve dwords.
// ---------------------------------------------------------------------------
struct Rec48 {
    u32 m_d0, m_d4, m_d8, m_dC;
    u32 m_d10, m_d14, m_d18, m_d1C;
    u32 m_d20, m_d24, m_d28, m_d2C;
};
DECOMP_SIZE_ASSERT(Rec48, 48);

void __cdecl CopyRec48(Rec48* dst, const Rec48* src);

// ---------------------------------------------------------------------------
// Three-dword record with an in-place swap.
// ---------------------------------------------------------------------------
template <int Tag>
struct Triple12T {
    u32 m_a;   // +0x00
    u32 m_b;   // +0x04
    u32 m_c;   // +0x08
    void Swap(Triple12T* o);
};
DECOMP_OFFSET_ASSERT(Triple12T<0>, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple12T<0>, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple12T<0>, m_c, 0x08);

// ---------------------------------------------------------------------------
// TLS-backed dispatch table at TLS index 0x00cba834.
// ---------------------------------------------------------------------------
struct TlsVt {
    void* m_pad0;                         // +0x00
    void (__thiscall *slot4)(void* holder, u32);  // +0x04
    void (__thiscall *slot8)(void*, u32, u32); // +0x08
};
struct TlsHolder {
    TlsVt* m_vt;                          // +0x00
};
struct TlsCtx {
    u8 m_pad00[0x28];   // +0x00..+0x27
    TlsHolder* m_h28;   // +0x28
    TlsHolder* m_h2c;   // +0x2C
    TlsHolder* m_h30;   // +0x30
};
DECOMP_OFFSET_ASSERT(TlsVt, slot4, 0x04);
DECOMP_OFFSET_ASSERT(TlsVt, slot8, 0x08);
DECOMP_OFFSET_ASSERT(TlsHolder, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(TlsCtx, m_h28, 0x28);
DECOMP_OFFSET_ASSERT(TlsCtx, m_h2c, 0x2C);
DECOMP_OFFSET_ASSERT(TlsCtx, m_h30, 0x30);

// ---------------------------------------------------------------------------
// Reference-counted pointer holder: AddRef/Release take the pointer in ECX.
// ---------------------------------------------------------------------------
template <int Tag>
struct RefPtrT {
    void* m_ptr;   // +0x00
    void Clear();
    RefPtrT* Assign(RefPtrT* src);
    void Set(void* p);
    void SetBranch(RefPtrT* src);
};
typedef RefPtrT<0> RefPtr;
DECOMP_OFFSET_ASSERT(RefPtr, m_ptr, 0x00);

// ---------------------------------------------------------------------------
// Array of reference-counted pointers.
// ---------------------------------------------------------------------------
template <int Tag>
struct RefVecT {
    void** m_first;   // +0x00
    int m_count;      // +0x04
    u32 m_cap;        // +0x08
    void Clear();
    void ClearAndRelease(Alloc* alloc);
    void ClearAndReleaseGlobal();
};
typedef RefVecT<0> RefVec;
DECOMP_OFFSET_ASSERT(RefVec, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RefVec, m_count, 0x04);
DECOMP_OFFSET_ASSERT(RefVec, m_cap, 0x08);

void __stdcall EmptyStdcall4(int a);
void __cdecl Zero12Floats(float* p);
void __fastcall Zero12FloatsSelf(void* self);
struct Recip4Rec {
    float m_f[4];   // +0x00
    void Recip4(const float* src);
};
DECOMP_SIZE_ASSERT(Recip4Rec, 16);
void __cdecl CopyDwordsDelta(u32* dst, const u32* src, int n);

struct FloatCmp {
    float m_value;   // +0x00
    void CompareSet(u32* out, const float* other);
};
DECOMP_OFFSET_ASSERT(FloatCmp, m_value, 0x00);
void __stdcall ZeroFloat4Array(int unused, int n, float* p);
void __fastcall ClearFields34(void* self);

// Float quad with a scalar at +0x10 used by Clear3Copy1.
struct Float16 {
    float m_f0, m_f4, m_f8, m_fC;
    float m_f10;
    void Clear3Copy1(float* out) const;
};
DECOMP_OFFSET_ASSERT(Float16, m_f10, 0x10);
void __cdecl ReleaseRefArray(void** p, int n);
void __cdecl AssignRefArray(void** dst, void** src, int n);

// Reference-counted vector nested at +0x14 of an outer record (0x006e1bd0).
struct RefVec14 {
    u8 m_pad00[0x14];   // +0x00..+0x13
    void** m_first;     // +0x14
    int m_count;        // +0x18
    u32 m_cap;          // +0x1C
    u8 m_pad20[0x20];   // +0x20..+0x3F
    void ClearAndReleaseGlobal();
};
DECOMP_OFFSET_ASSERT(RefVec14, m_first, 0x14);
DECOMP_OFFSET_ASSERT(RefVec14, m_count, 0x18);
DECOMP_OFFSET_ASSERT(RefVec14, m_cap, 0x1C);
DECOMP_SIZE_ASSERT(RefVec14, 0x40);

// Array header over 0x40-byte RefVec14 elements.
template <int Tag>
struct RefVecArrayT {
    RefVec14* m_first;   // +0x00
    int m_count;         // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(RefVecArrayT<0>, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RefVecArrayT<0>, m_count, 0x04);

void __cdecl ClearRefVecArray(RefVec14* p, int n);

// ---------------------------------------------------------------------------
// Allocator interface: the fifth virtual slot (vtable +0x10) frees a block.
// ---------------------------------------------------------------------------
struct Alloc {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p, int size);
};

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
    void Release(Alloc* alloc);
    void ReleaseGlobal();
    void ReleaseGlobal2();
    void GrowCount(Alloc* alloc, int count);
    void GrowCountGlobal(int count);
    int ReserveRetGlobal(int count);
    u8* Append(Alloc* alloc, int n);
    u8* AppendGlobal(int n);
    u8* AppendZero(Alloc* alloc, int n);
    u8* AppendZeroGlobal(int n);
    void ClearElementsAndRelease(Alloc* alloc);
    void ClearElementsAndReleaseGlobal();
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
    void Call16(int a, int index);
    void Call8(int a, int index);
    void Call8b(int a, int index);
    void Call8c(int a, int index);
    void Call4b(int a, int index);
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

struct Pair8Ops {
    Pair8 m_value;   // +0x00
    void CopyFrom(Pair8* src);
    bool Equals(Pair8* o) const;
    bool Greater(Pair8* o) const;
};
DECOMP_OFFSET_ASSERT(Pair8Ops, m_value, 0x00);

struct Quad16Ops {
    Quad16 m_value;   // +0x00
    void CopyFrom(Quad16* src);
};
DECOMP_OFFSET_ASSERT(Quad16Ops, m_value, 0x00);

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
    void SetVal(float v);
    float Get() const;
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
    virtual int Slot0();
    virtual int Slot1();
    virtual int Slot2();
    int Call1();
    int Call2();
    int Jump2();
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

// ---------------------------------------------------------------------------
// 0x50-byte element array accessor: reads the dword at Field + index * 0x50.
// ---------------------------------------------------------------------------
template <int Field, int Tag>
struct Big50 {
    u8 m_pad[Field];   // +0x00..+(Field-1)
    u32 At(int index) const;
};

// Interior pointer from a stored byte offset.
struct OffsetAt {
    int m_off;   // +0x00
    u8* At();
};
DECOMP_OFFSET_ASSERT(OffsetAt, m_off, 0x00);

// Pointer to the block at +0x200.
struct Ptr200 {
    u8 m_pad[0x200];   // +0x00..+0x1FF
    u8* Ptr();
};

// Write the dword at a fixed offset through an out pointer (thiscall, ret 4).
template <int Field, int Tag>
struct OutField {
    u8 m_pad[Field];   // +0x00..+(Field-1)
    u32 m_value;      // +Field
    u32* Get(u32* out) const;
};

template <int Tag>
struct OutField<0, Tag> {
    u32 m_value;   // +0x00
    u32* Get(u32* out) const;
};

// Four-float vector helpers.
void __cdecl CopyQuad(Quad16* dst, const Quad16* src);
void __cdecl Zero4(float* p);
void __cdecl Vec4Sub(float* dst, const float* a, const float* b);
void __cdecl Vec4AddTo(float* dst, const float* src);
void __cdecl Vec4Mul(float* dst, const float* a, const float* b);

// Float setters through a pointer argument (thiscall, ret 4).
template <int Field, int Tag>
struct FloatIn {
    u8 m_pad[Field];   // +0x00..+(Field-1)
    float m_f;         // +Field
    void Set(const float* v);
};

template <int Tag>
struct FloatIn<0, Tag> {
    float m_f;   // +0x00
    void Set(const float* v);
};

// ---------------------------------------------------------------------------
// Constant-address getters (`mov eax, imm32; ret`).
// ---------------------------------------------------------------------------
u32* __cdecl GetBecf80();
u32* __cdecl GetC14f30();

// ---------------------------------------------------------------------------
// Trivial constant/identity returns and `ret N` empty bodies.
// ---------------------------------------------------------------------------
int __stdcall Const70(int a, int b);
int __stdcall LastArg7(int a, int b, int c, int d, int e, int f, int g);
int __stdcall Const2();
void __stdcall Empty8(int a, int b);
void __stdcall Empty4(int a);
void __stdcall Empty4b(int a);
void __stdcall Empty4c(int a);
void __stdcall Empty4d(int a);
int __stdcall Const1();
void __stdcall EmptyC(int a, int b, int c);
int __cdecl Third(int a, int b, int c);
float __cdecl AbsF(float x);
int __cdecl Identity(int x);
int __cdecl Plus10(int x);
int __cdecl Const1F0();

// Byte field at +0x1EC3 of a large record.
struct BigRecord {
    u8 m_pad00[0x1EC3];   // +0x00..+0x1EC2
    u8 m_b1EC3;          // +0x1EC3
    void SetByte(u8 v);
};
DECOMP_OFFSET_ASSERT(BigRecord, m_b1EC3, 0x1EC3);

// One field at +0x17, scaled by three after increment.
struct StrideRec {
    u8 m_pad00[0x17];   // +0x00..+0x16
    u8 m_n17;          // +0x17
    int ScaledCount() const;
};
DECOMP_OFFSET_ASSERT(StrideRec, m_n17, 0x17);

// Base pointer plus an 8-byte-scaled index.
struct At8Base {
    u8* m_base;   // +0x00
    u8* At8(int index);
};
DECOMP_OFFSET_ASSERT(At8Base, m_base, 0x00);

// Pair of pointers initialised to interior addresses.
struct PairPtr {
    u32* m_a;   // +0x00
    u32* m_b;   // +0x04
    u32* Init();
    PairPtr* SetFirst(u32 v);
    PairPtr* SetMinusOne();
};
DECOMP_OFFSET_ASSERT(PairPtr, m_a, 0x00);
DECOMP_OFFSET_ASSERT(PairPtr, m_b, 0x04);

// Two dwords around +0x200 with a cached copy at +0x208.
struct Ex204 {
    u8 m_pad00[0x204];   // +0x00..+0x203
    u32* m_d204;        // +0x204
    u32 m_d208;         // +0x208
    void Sync();
    void Advance();
};
DECOMP_OFFSET_ASSERT(Ex204, m_d204, 0x204);
DECOMP_OFFSET_ASSERT(Ex204, m_d208, 0x208);

// ---------------------------------------------------------------------------
// Counting record: a dword count at +0x0C minus a word at +0x16.
// ---------------------------------------------------------------------------
struct Count16 {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    u32 m_countC;      // +0x0C
    u8 m_pad10[0x06];   // +0x10..+0x15
    u16 m_w16;         // +0x16
    int Remaining() const;
};
DECOMP_OFFSET_ASSERT(Count16, m_countC, 0x0C);
DECOMP_OFFSET_ASSERT(Count16, m_w16, 0x16);

// Dword at +0x408.
struct Addr408 {
    u8 m_pad00[0x408];   // +0x00..+0x407
    u32 m_d408;        // +0x408
    void Add8();
};
DECOMP_OFFSET_ASSERT(Addr408, m_d408, 0x408);

// Float-by-value setter at a fixed offset.
template <int Field, int Tag>
struct FloatValIn {
    u8 m_pad[Field];   // +0x00..+(Field-1)
    float m_f;         // +Field
    void SetVal(float v);
};

// Zero a dword at a fixed offset, returning this.
template <int Field, int Tag>
struct ClearAt {
    u8 m_pad[Field];   // +0x00..+(Field-1)
    u32 m_d;           // +Field
    ClearAt* Clear();
};

// Dword setter at +0x0C.
struct SetIntC {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    int m_dC;          // +0x0C
    void Set(int v);
};
DECOMP_OFFSET_ASSERT(SetIntC, m_dC, 0x0C);

// Byte setter at +0x00 returning this.
struct SetByte0 {
    u8 m_b0;   // +0x00
    SetByte0* Set(u8 v);
};
DECOMP_OFFSET_ASSERT(SetByte0, m_b0, 0x00);

// Null-tolerant interior pointer at +0x10.
struct Ptr16 {
    u8* Ptr();
};

// Critical-section holder at +0x1C.
struct LockObj {
    u8 m_pad00[0x1C];   // +0x00..+0x1B
    void* m_cs;        // +0x1C
    void Lock();
    void Unlock();
};
DECOMP_OFFSET_ASSERT(LockObj, m_cs, 0x1C);

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

int __cdecl GetGlobalInt();
u8 __cdecl IsGlobalOne();
int __cdecl Add2(int a, int b);

// Float at +0x1C copied through an out pointer (thiscall, ret 4).
struct FloatOut1C {
    u8 m_pad00[0x1C];   // +0x00..+0x1B
    float m_f1C;       // +0x1C
    void Get(float* out) const;
};
DECOMP_OFFSET_ASSERT(FloatOut1C, m_f1C, 0x1C);

// Two-word vtable-like record: pointer at +0, word at +6 set to one.
struct VtableInit {
    u32 m_p0;    // +0x00
    u16 m_w4;    // +0x04
    u16 m_w6;    // +0x06
    VtableInit* Init1();
    VtableInit* Init2();
};
DECOMP_OFFSET_ASSERT(VtableInit, m_w6, 0x06);

int __cdecl SetZeroRet(int a, u8* p, int c);

// Pair assignment in both directions.
struct PairAssign {
    Pair8 m_value;   // +0x00
    void AssignFrom(const Pair8* src);
    void CopyTo(Pair8* out) const;
};
DECOMP_OFFSET_ASSERT(PairAssign, m_value, 0x00);

// 16-byte-stride element reads through a base pointer at +8.
struct Base16 {
    u8 m_pad00[8];   // +0x00..+0x07
    u8* m_base;     // +0x08
    u32 Get(int index, int unused) const;
    u32 Get4(int index) const;
};
DECOMP_OFFSET_ASSERT(Base16, m_base, 0x08);

// Zero test on the dword at +4.
struct ZeroAt4 {
    u8 m_pad00[4];   // +0x00..+0x03
    u32 m_d4;       // +0x04
    bool* IsZero(bool* out) const;
};
DECOMP_OFFSET_ASSERT(ZeroAt4, m_d4, 0x04);

// Ordered comparisons against a sibling record.
struct CmpAt0 {
    u32 m_d0;   // +0x00
    u32 m_d4;   // +0x04
    bool Equals(const CmpAt0* o) const;
    int Greater(const CmpAt0* o) const;
};
DECOMP_OFFSET_ASSERT(CmpAt0, m_d0, 0x00);
DECOMP_OFFSET_ASSERT(CmpAt0, m_d4, 0x04);

struct CmpAt4 {
    u32 m_d0;   // +0x00
    u32 m_d4;   // +0x04
    int Less(const CmpAt4* o) const;
};
DECOMP_OFFSET_ASSERT(CmpAt4, m_d4, 0x04);

// Fill a pair from the dword at +0.
struct FillD0 {
    u32 m_d0;   // +0x00
    void Fill(Pair8* out) const;
};
DECOMP_OFFSET_ASSERT(FillD0, m_d0, 0x00);

void __stdcall Zero4Out8(float* unused, float* p);
void __stdcall Zero4Out4(float* p);
void __stdcall Zero4Out4b(float* p);
void __cdecl Swap32(u32* a, u32* b);
int __cdecl Second2(int a, int b);
float __cdecl AbsF2(float x);
float __cdecl AbsF3(float x);
float __cdecl SinF(float x);
float __cdecl CosF(float x);
float __cdecl SqrtF(float x);
float __cdecl SqrtF2(float x);
float __cdecl SqrtF3(float x);
float __cdecl SqrtF4(float x);
float __cdecl SqrtF5(float x);

// Element pointer: this + (index + 2) * 16.
struct At16 {
    u8* At(int index);
};

// 16-byte copies between fixed offsets of two records.
template <int DstOff, int SrcOff, int Tag>
void __cdecl QuadMove(Quad16* dst, const Quad16* src);
void __cdecl QuadIndex(Quad16* dst, const Quad16* src, int index);
void __cdecl QuadDup2(Quad16* dst, const Quad16* src);
void __cdecl QuadPair(Quad16* dst, const Quad16* src);
void __cdecl QuadShiftDown(Quad16* dst, const Quad16* src);
void __cdecl QuadShiftUp(Quad16* dst, const Quad16* src);

// Eight-float vector helpers.
void __cdecl Zero8(float* p);
void __cdecl Vec8AddTo(float* dst, const float* src);
void __cdecl Vec8Sub(float* dst, const float* a, const float* b);
void __cdecl Vec8Mul(float* dst, const float* a, const float* b);

} // namespace exe_x
