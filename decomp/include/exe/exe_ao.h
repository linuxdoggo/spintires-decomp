#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00900000..0x0091ffff leaf helpers (unit exe/exe_ao).
//
// This range is dense with small STL-shaped helpers: three-word
// (begin/last/capacity-sentinel) containers, length accessors that mask the
// sign bit of a packed length, and strided element accessors. Several
// distinct classes share byte-identical inline bodies; each VA gets its own
// class so one VA has one owner.
// ---------------------------------------------------------------------------

namespace exe_ao {

// ---------------------------------------------------------------------------
// Three-word container initializers: m_begin = 0, m_end = 0 and a capacity
// word whose top bit marks "no allocation" (0x80000000) or "signed" (-1).
// ---------------------------------------------------------------------------
struct Vec3A {
    s32 m_begin;
    s32 m_end;
    s32 m_capacity;
    Vec3A();
};

struct Vec3B {
    s32 m_begin;
    s32 m_end;
    s32 m_capacity;
    Vec3B();
};

struct Vec3C {
    s32 m_a;
    s32 m_b;
    s32 m_c;
    Vec3C();
};

struct VecCap02 { s32 m_begin, m_end, m_capacity; VecCap02(); };
struct VecCap03 { s32 m_begin, m_end, m_capacity; VecCap03(); };
struct VecCap04 { s32 m_begin, m_end, m_capacity; VecCap04(); };
struct VecCap05 { s32 m_begin, m_end, m_capacity; VecCap05(); };
struct VecCap06 { s32 m_begin, m_end, m_capacity; VecCap06(); };
struct VecCap07 { s32 m_begin, m_end, m_capacity; VecCap07(); };
struct VecCap08 { s32 m_begin, m_end, m_capacity; VecCap08(); };
struct VecCap09 { s32 m_begin, m_end, m_capacity; VecCap09(); };
struct VecCap10 { s32 m_begin, m_end, m_capacity; VecCap10(); };
struct VecCap11 { s32 m_begin, m_end, m_capacity; VecCap11(); };
struct VecCap12 { s32 m_begin, m_end, m_capacity; VecCap12(); };
struct VecCap13 { s32 m_begin, m_end, m_capacity; VecCap13(); };
struct VecCap14 { s32 m_begin, m_end, m_capacity; VecCap14(); };
struct VecCap15 { s32 m_begin, m_end, m_capacity; VecCap15(); };
struct VecCap16 { s32 m_begin, m_end, m_capacity; VecCap16(); };
struct VecCap17 { s32 m_begin, m_end, m_capacity; VecCap17(); };
struct VecCap18 { s32 m_begin, m_end, m_capacity; VecCap18(); };
struct VecCap19 { s32 m_begin, m_end, m_capacity; VecCap19(); };
struct VecCap20 { s32 m_begin, m_end, m_capacity; VecCap20(); };
struct VecCap21 { s32 m_begin, m_end, m_capacity; VecCap21(); };
struct VecCap22 { s32 m_begin, m_end, m_capacity; VecCap22(); };
struct VecCap23 { s32 m_begin, m_end, m_capacity; VecCap23(); };
struct VecCap24 { s32 m_begin, m_end, m_capacity; VecCap24(); };
struct VecCap25 { s32 m_begin, m_end, m_capacity; VecCap25(); };
struct VecCap26 { s32 m_begin, m_end, m_capacity; VecCap26(); };
struct VecCap27 { s32 m_begin, m_end, m_capacity; VecCap27(); };
struct VecCap28 { s32 m_begin, m_end, m_capacity; VecCap28(); };
struct VecNeg02 { s32 m_begin, m_end, m_capacity; VecNeg02(); };
struct VecNeg03 { s32 m_begin, m_end, m_capacity; VecNeg03(); };
struct VecNeg04 { s32 m_begin, m_end, m_capacity; VecNeg04(); };
struct VecZero02 { s32 m_a, m_b, m_c; VecZero02(); };

// ---------------------------------------------------------------------------
// Seven-word container with a packed flag/capacity word at +0x08 and two
// "invalid index" words at +0x14 / +0x18.
// ---------------------------------------------------------------------------
struct Rope7A {
    s32 m_begin;
    s32 m_end;
    u32 m_capacity;
    s32 m_count;
    s32 m_extra;
    s32 m_invalidA;
    s32 m_invalidB;
    Rope7A();
};

// ---------------------------------------------------------------------------
// Length accessors over a packed word: length is the low 30 bits, the top
// two bits are flags.
// ---------------------------------------------------------------------------
struct PackedLenA {
    u8 m_pad00[0x08];
    u32 m_lenFlags;   // +0x08
    int Length() const;
};
DECOMP_OFFSET_ASSERT(PackedLenA, m_lenFlags, 0x08);

// ---------------------------------------------------------------------------
// Strided element accessors: m_data at +0x00, index scaled by element size.
// ---------------------------------------------------------------------------
struct Arr4A {
    s32* m_data;
    s32* At(int index) const;
};

// ---------------------------------------------------------------------------
// Range helper over a (base, count) pair: pointer to the last element.
// ---------------------------------------------------------------------------
struct Range4A {
    s32* m_base;
    s32 m_count;
    s32* Last() const;
};
DECOMP_OFFSET_ASSERT(Range4A, m_count, 0x04);

// ---------------------------------------------------------------------------
// Two-word list head with a count/curr slot at +0x04.
// ---------------------------------------------------------------------------
struct HeadCountA {
    s32 m_head;
    s32 m_count;
    void Clear();
};
DECOMP_OFFSET_ASSERT(HeadCountA, m_count, 0x04);

// ---------------------------------------------------------------------------
// Three-word range descriptor whose third word is a packed flag/capacity.
// ---------------------------------------------------------------------------
struct Range3A {
    s32 m_begin;
    s32 m_end;
    u32 m_flags;
    Range3A(s32 begin, s32 end, u32 flags);
};

struct Range3B {
    s32 m_begin;
    s32 m_end;
    u32 m_flags;
    Range3B(s32 begin, s32 end, u32 flags);
};

// ---------------------------------------------------------------------------
// Four-word descriptor.
// ---------------------------------------------------------------------------
struct QuadA {
    s32 m_a;
    s32 m_b;
    s32 m_c;
    s32 m_d;
    QuadA(s32 a, s32 b, s32 c, s32 d);
};

// ---------------------------------------------------------------------------
// Two-word pair setter.
// ---------------------------------------------------------------------------
struct PairA {
    s32 m_a;
    s32 m_b;
    void Set(s32 a, s32 b);
};

struct PairB {
    s32 m_a;
    s32 m_b;
    PairB* Set(s32 a, s32 b);
};

// ---------------------------------------------------------------------------
// Free helpers.
// ---------------------------------------------------------------------------
int AddInts(int a, int b);
int MinInt(int a, int b);

struct PackedLen02 { u8 m_pad00[0x08]; u32 m_lenFlags; int Length() const; };
struct PackedLen03 { u8 m_pad00[0x08]; u32 m_lenFlags; int Length() const; };
struct PackedLen04 { u8 m_pad00[0x08]; u32 m_lenFlags; int Length() const; };
struct PackedLen05 { u8 m_pad00[0x08]; u32 m_lenFlags; int Length() const; };
struct PackedLen06 { u8 m_pad00[0x08]; u32 m_lenFlags; int Length() const; };
struct PackedLen07 { u8 m_pad00[0x08]; u32 m_lenFlags; int Length() const; };
struct PackedLen08 { u8 m_pad00[0x08]; u32 m_lenFlags; int Length() const; };
struct PackedLen09 { u8 m_pad00[0x08]; u32 m_lenFlags; int Length() const; };
struct PackedLen10 { u8 m_pad00[0x08]; u32 m_lenFlags; int Length() const; };
struct Arr402 { s32* m_data; s32* At(int index) const; };
struct Arr403 { s32* m_data; s32* At(int index) const; };
struct Arr404 { s32* m_data; s32* At(int index) const; };
struct Arr405 { s32* m_data; s32* At(int index) const; };
struct Arr406 { s32* m_data; s32* At(int index) const; };
struct Arr801 { s32* m_data; s32* At(int index) const; };
struct Arr802 { s32* m_data; s32* At(int index) const; };
struct Arr803 { s32* m_data; s32* At(int index) const; };
struct Arr804 { s32* m_data; s32* At(int index) const; };
struct Arr805 { s32* m_data; s32* At(int index) const; };
struct Arr806 { s32* m_data; s32* At(int index) const; };
struct Arr807 { s32* m_data; s32* At(int index) const; };
struct Arr808 { s32* m_data; s32* At(int index) const; };
struct Arr809 { s32* m_data; s32* At(int index) const; };
struct Arr1601 { s32* m_data; s32* At(int index) const; };
struct Arr1602 { s32* m_data; s32* At(int index) const; };
struct Arr1201 { s32* m_data; s32* At(int index) const; };
struct Arr1202 { s32* m_data; s32* At(int index) const; };
struct Arr1203 { s32* m_data; s32* At(int index) const; };
struct Arr1204 { s32* m_data; s32* At(int index) const; };
struct Arr2401 { s32* m_data; s32* At(int index) const; };
struct End8A { s32* m_base; s32 m_count; s32* Last() const; };
struct End4A { s32* m_base; s32 m_count; s32* Last() const; };
struct HeadCount02 { s32 m_head; s32 m_count; void Clear(); };
struct HeadCount03 { s32 m_head; s32 m_count; void Clear(); };
struct HeadCount04 { s32 m_head; s32 m_count; void Clear(); };
struct HeadCount05 { s32 m_head; s32 m_count; void Clear(); };
struct HeadCount06 { s32 m_head; s32 m_count; void Clear(); };
struct HeadCount07 { s32 m_head; s32 m_count; void Clear(); };
struct HeadCount08 { s32 m_head; s32 m_count; void Clear(); };
struct HeadCount09 { s32 m_head; s32 m_count; void Clear(); };
struct PairC { s32 m_a; s32 m_b; void Set(s32 a, s32 b); };
struct PairD { s32 m_a; s32 m_b; PairD* Set(s32 a, s32 b); };


// ---------------------------------------------------------------------------
// Single-word wrapper constructors.
// ---------------------------------------------------------------------------
struct Ctor1A { s32 m_v; Ctor1A(s32 v); };
struct Ctor1B { s32 m_v; Ctor1B(s32 v); };
struct OneA { s32 m_v; OneA(); };
struct OneB { s32 m_v; OneB(); };

// ---------------------------------------------------------------------------
// Single-word setters.
// ---------------------------------------------------------------------------
struct SetA { s32 m_v; void Set(s32 v); };
struct SetB { s32 m_v; void Set(s32 v); };

// ---------------------------------------------------------------------------
// Two/four-word min/max descriptors.
// ---------------------------------------------------------------------------
struct PairMinA { s32 m_a; s32 m_b; PairMinA(); };
struct PairMinB { s32 m_a; s32 m_b; s32 m_c; s32 m_d; PairMinB(); };

// ---------------------------------------------------------------------------
// Wide object with two initialized words at +0x08 and +0x34.
// ---------------------------------------------------------------------------
struct WideA {
    u8 m_pad00[0x08];
    s32 m_x8;
    u8 m_pad0C[0x34 - 0x0C];
    s32 m_x34;
    WideA();
};
DECOMP_OFFSET_ASSERT(WideA, m_x8, 0x08);
DECOMP_OFFSET_ASSERT(WideA, m_x34, 0x34);

// ---------------------------------------------------------------------------
// Six 16-bit fields with a 16-bit hole at +0x06.
// ---------------------------------------------------------------------------
struct Short6A {
    u16 m_0, m_2, m_4, m_pad6, m_8, m_a, m_c;
    void Init();
};
struct Short6B {
    u16 m_0, m_2, m_4, m_pad6, m_8, m_a, m_c;
    void Init();
};

// ---------------------------------------------------------------------------
// Boolean predicates over one word.
// ---------------------------------------------------------------------------
struct FlagA { s32 m_v; bool NonEmpty() const; };
struct FlagB { u8 m_pad00[0x20]; s32 m_v; bool NonEmpty() const; };
DECOMP_OFFSET_ASSERT(FlagB, m_v, 0x20);
struct FlagC { s32 m_v; bool NonEmpty() const; };
struct SignA { s32 m_v; bool NonNegative() const; };
struct MaxA { s32 m_v; bool IsMax() const; };

// ---------------------------------------------------------------------------
// Masked word accessors.
// ---------------------------------------------------------------------------
struct MaskA { u32 m_v; u32 ClearSign() const; };
struct MaskB { u8 m_pad00[0x04]; u32 m_v; u32 ClearSign() const; };
struct MaskPlusA { u8 m_pad00[0x08]; u32 m_v; u32 BumpAndClearSign() const; };

// ---------------------------------------------------------------------------
// Predicates that write their result through an out pointer.
// ---------------------------------------------------------------------------
struct OutFlagA { u8 m_pad00[0x08]; s32 m_v; void Store(bool* out) const; };
struct OutFlagB { u8 m_pad00[0x08]; s32 m_v; void Store(u8* out, s32 limit) const; };
struct OutFlagC { u8 m_pad00[0x08]; s32 m_v; void Store(u8* out, s32 limit) const; };
struct OutFlagD { u8 m_pad00[0x08]; s32 m_v; void Store(u8* out, s32 limit) const; };
struct OutFlagE { s32 m_v; u8 m_pad04[0x08]; s32 m_other; void Store(u8* out) const; };
DECOMP_OFFSET_ASSERT(OutFlagE, m_other, 0x0C);
struct OutFlagF { u8 m_pad00[0x04]; u32 m_v; void Store(u8* out) const; };

// ---------------------------------------------------------------------------
// Misc integer helpers.
// ---------------------------------------------------------------------------
struct AndA { u32 m_v; u32 And(u32 mask) const; };

bool IsPow2(u32 v);
int RoundUpPow2Times12(int n);
int Linear(int n);
int SafeDiv(int a, int b);
int ShiftPairA(int i);
int ShiftPairB(int i);

// ---------------------------------------------------------------------------
// Three/five-word descriptor constructors.
// ---------------------------------------------------------------------------
struct Ctor3A {
    s32 m_a;
    u32 m_b;
    s32 m_c;
    void Set(s32 a, u32 b, s32 c);
};

struct Ctor2A {
    s32 m_a;
    s32 m_b;
    s32 m_c;
    s32 m_d;
    s32 m_e;
    Ctor2A(s32 a, s32 b);
};


// ---------------------------------------------------------------------------
// Sequential 4-byte reader over a byte buffer: offset = *cursor; *cursor += 4.
// ---------------------------------------------------------------------------
int ReadInt(const u8* base, int* cursor);

// ---------------------------------------------------------------------------
// Split a value into its 2-bit tag and the 4-byte-aligned payload.
// ---------------------------------------------------------------------------
void SplitBitsA(int v, int* aligned, int* tag);
void SplitBitsB(int v, int* aligned, int* tag);

// ---------------------------------------------------------------------------
// Packed (payload, tag) pair built from a packed word.
// ---------------------------------------------------------------------------
struct PackedA {
    s32 m_value;
    s32 m_tag;
    PackedA(const u32* p);
};
DECOMP_OFFSET_ASSERT(PackedA, m_tag, 0x04);

struct PackedB {
    s32 m_value;
    s32 m_tag;
    PackedB(int v);
};
DECOMP_OFFSET_ASSERT(PackedB, m_tag, 0x04);

// ---------------------------------------------------------------------------
// Indexed view over a packed-word vector (element stride 4, header 0x14).
// ---------------------------------------------------------------------------
struct PackedVecA {
    u32* m_data;
    s32 m_index;
    void Get(s32* out) const;
    bool IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(PackedVecA, m_index, 0x04);

// ---------------------------------------------------------------------------
// Three-word store method.
// ---------------------------------------------------------------------------
struct Set3A {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    void Set(s32 a, s32 b, s32 c);
};

// ---------------------------------------------------------------------------
// Two-word pair copy in/out.
// ---------------------------------------------------------------------------
struct Pair {
    s32 m_a;
    s32 m_b;
};

struct PairHolderA {
    Pair m_pair;
    void Get(Pair* out) const;
};

struct PairHolderB {
    s32 m_a;
    s32 m_b;
    PairHolderB(const Pair* p);
};

// ---------------------------------------------------------------------------
// Three pointer stores at +0x08, +0x0C, +0x10.
// ---------------------------------------------------------------------------
struct Ptr3A {
    u8 m_pad00[0x08];
    s32 m_8;
    s32 m_c;
    s32 m_10;
    void Set(const s32* a, const s32* b, const s32* c);
};
DECOMP_OFFSET_ASSERT(Ptr3A, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Ptr3A, m_c, 0x0C);
DECOMP_OFFSET_ASSERT(Ptr3A, m_10, 0x10);

// ---------------------------------------------------------------------------
// Inline arrays at +0x08 / +0x14.
// ---------------------------------------------------------------------------
struct InlineArrA {
    u8 m_pad00[0x08];
    s32 m_arr[1];
    s32 Get(int i) const;
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(InlineArrA, m_arr, 0x08);

struct InlineArrB {
    u8 m_pad00[0x14];
    s32 m_arr[1];
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(InlineArrB, m_arr, 0x14);

// ---------------------------------------------------------------------------
// Intrusive forward link.
// ---------------------------------------------------------------------------
struct LinkA {
    LinkA* m_next;
    void Advance();
    LinkA* SelfIfSet();
};

struct LinkB {
    LinkB* m_next;
    LinkB* SelfIfSet();
};

// ---------------------------------------------------------------------------
// Sum of a value reached through three pointers.
// ---------------------------------------------------------------------------
struct Leaf {
    u8 m_pad00[0x10];
    s32 m_value;
};
DECOMP_OFFSET_ASSERT(Leaf, m_value, 0x10);

struct TripleA {
    u8 m_pad00[0x08];
    Leaf* m_p8;
    Leaf* m_pC;
    Leaf* m_p10;
    int Total() const;
};
DECOMP_OFFSET_ASSERT(TripleA, m_p8, 0x08);
DECOMP_OFFSET_ASSERT(TripleA, m_pC, 0x0C);
DECOMP_OFFSET_ASSERT(TripleA, m_p10, 0x10);

// ---------------------------------------------------------------------------
// Packed word with a 2-bit tag: payload accessors and slot lookup.
// ---------------------------------------------------------------------------
struct BitPairA {
    s32* m_value;
    s32 m_tag;
    void Get(s32* out) const;
    s32* Slot() const;
};

struct BitPairB {
    s32* m_value;
    s32 m_tag;
    void Get(s32* out) const;
    s32* Slot() const;
};

// ---------------------------------------------------------------------------
// Single word at +0x1C.
// ---------------------------------------------------------------------------
struct Word1C {
    u8 m_pad00[0x1C];
    s32 m_word;
    void Get(s32& out) const;
};
DECOMP_OFFSET_ASSERT(Word1C, m_word, 0x1C);

// ---------------------------------------------------------------------------
// Order-sensitive hash mix.
// ---------------------------------------------------------------------------
int MixInts(u32 a, u32 b);

// ---------------------------------------------------------------------------
// Counted vector operations.
// ---------------------------------------------------------------------------
struct CountVecA {
    s32* m_data;
    s32 m_count;
    void Shrink(int n);
    void Push(const s32* v);
    s32* ModAt(int i);
};

// ---------------------------------------------------------------------------
// Block copies of 16-byte aggregates.
// ---------------------------------------------------------------------------
struct Vec4 {
    s32 m_v[4];
};

struct Block3A {
    Vec4 m_a;
    Vec4 m_b;
    Vec4 m_c;
    void Copy(Vec4* a, Vec4* b, Vec4* c) const;
};


// ---------------------------------------------------------------------------
// (base, count) end accessor for 8-byte elements.
// ---------------------------------------------------------------------------
struct End8B {
    s32* m_base;
    s32 m_count;
    s32* End() const;
};

// ---------------------------------------------------------------------------
// 8-byte element table accessors.
// ---------------------------------------------------------------------------
struct Elem8A {
    Pair* m_data;
    s32 GetKey(int i) const;
    s32 GetValue(int i) const;
};

// ---------------------------------------------------------------------------
// Hole-skipping scans: return the first index >= i+1 whose key is not -1.
// ---------------------------------------------------------------------------
struct Find8A {
    Pair* m_data;
    u8 m_pad04[0x04];
    s32 m_count;
    int NextUsed(int i) const;
};
struct Find8B {
    Pair* m_data;
    u8 m_pad04[0x04];
    s32 m_count;
    int NextUsed(int i) const;
};
struct Elem12 {
    s32 m_key;
    s32 m_b;
    s32 m_c;
};
struct Find12A {
    Elem12* m_data;
    u8 m_pad04[0x04];
    s32 m_count;
    int NextUsed(int i) const;
};

// ---------------------------------------------------------------------------
// Pair block copies.
// ---------------------------------------------------------------------------
void CopyPairsA(Pair* dst, const Pair* src, int n);
void CopyPairsCheckA(Pair* dst, const Pair* src, int n);
void CopyPairsB(Pair* dst, const Pair* src, int n);
void CopyPairsCheckB(Pair* dst, const Pair* src, int n);

// ---------------------------------------------------------------------------
// Pair fill.
// ---------------------------------------------------------------------------
void FillPairsA(Pair* p, int n);

// ---------------------------------------------------------------------------
// Scalar fill from a single source word.
// ---------------------------------------------------------------------------
void FillScalarA(s32* dst, int n, const s32* src);
void FillScalarB(s32* dst, int n, const s32* src);

// ---------------------------------------------------------------------------
// Character classification predicates writing through an out pointer.
// ---------------------------------------------------------------------------
void IsAlpha(u8* out, char c);
void IsSpace(u8* out, char c);

// ---------------------------------------------------------------------------
// __stdcall constant returner.
// ---------------------------------------------------------------------------
int __stdcall Std12(int unused);

// ---------------------------------------------------------------------------
// Count trimming: decrement the used count when it exceeds the live total.
// ---------------------------------------------------------------------------
struct TrimA {
    u8 m_pad00[0x0C];
    u32 m_0C;
    u32 m_10;
    u32 m_14;
    void Trim();
};
DECOMP_OFFSET_ASSERT(TrimA, m_0C, 0x0C);
DECOMP_OFFSET_ASSERT(TrimA, m_10, 0x10);
DECOMP_OFFSET_ASSERT(TrimA, m_14, 0x14);

// ---------------------------------------------------------------------------
// Byte-width constructor.
// ---------------------------------------------------------------------------
struct CtorByteA { u8 m_v; CtorByteA(u8 v); };

// ---------------------------------------------------------------------------
// x87 three-argument constructor.
// ---------------------------------------------------------------------------
struct Ftor3A {
    s32 m_a;
    float m_b;
    float m_c;
    void Set(s32 a, float b, float c);
};
DECOMP_OFFSET_ASSERT(Ftor3A, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Ftor3A, m_c, 0x08);

// ---------------------------------------------------------------------------
// 16-byte block copy and 16-bit field packing.
// ---------------------------------------------------------------------------
struct Block16A {
    s32 m_v[4];
    void Copy(const s32* src);
};

struct ShortPackA {
    u8 m_pad00[0x06];
    u16 m_6;
    u8 m_pad08[0x06];
    u16 m_e;
    void Store(u32 v);
    s32 Pack() const;
};
DECOMP_OFFSET_ASSERT(ShortPackA, m_6, 0x06);
DECOMP_OFFSET_ASSERT(ShortPackA, m_e, 0x0E);

// ---------------------------------------------------------------------------
// Flag-word update: keep the two low bits and the sign bit, or in a new value.
// ---------------------------------------------------------------------------
struct FlagBitsA {
    u32 m_v;
    void OrBits(u32 v);
};

// ---------------------------------------------------------------------------
// Float absolute value.
// ---------------------------------------------------------------------------
float AbsFloat(float f);


// ---------------------------------------------------------------------------
// Polymorphic node: vptr at +0, a 16-bit pair at +4/+6, words at +8/+0xC/+0x10,
// a packed capacity word at +0x14 and two constructor arguments at +0x18/+0x1C.
// ---------------------------------------------------------------------------
struct VtBaseA {
    virtual void Method();
    u16 m_4;
    u16 m_6;
    s32 m_8;
    s32 m_c;
    s32 m_10;
    u32 m_14;
    s32 m_18;
    s32 m_1c;
    VtBaseA(s32 a, s32 b) {
        m_6 = 0;
        m_8 = 0;
        m_c = 0;
        m_10 = 0;
        m_14 = 0x80000000;
        m_18 = a;
        m_1c = b;
    }
};

struct VtA : VtBaseA {
    virtual void Method2();
    VtA(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(VtBaseA, m_6, 0x06);
DECOMP_OFFSET_ASSERT(VtBaseA, m_8, 0x08);
DECOMP_OFFSET_ASSERT(VtBaseA, m_14, 0x14);
DECOMP_OFFSET_ASSERT(VtBaseA, m_18, 0x18);
DECOMP_OFFSET_ASSERT(VtBaseA, m_1c, 0x1C);

struct VtBaseB {
    virtual void Method();
    u16 m_4;
    u16 m_6;
    s32 m_8;
    s32 m_c;
    s32 m_10;
    u32 m_14;
    s32 m_18;
    s32 m_1c;
    VtBaseB(s32 a, s32 b) {
        m_6 = 0;
        m_8 = 0;
        m_c = 0;
        m_10 = 0;
        m_14 = 0x80000000;
        m_18 = a;
        m_1c = b;
    }
};

struct VtB : VtBaseB {
    virtual void Method2();
    VtB(s32 a, s32 b);
};
struct VtBaseC {
    virtual void Method();
    u16 m_4;
    u16 m_6;
    s32 m_8;
    s32 m_c;
    s32 m_10;
    u32 m_14;
    s32 m_18;
    s32 m_1c;
    VtBaseC(s32 a, s32 b) {
        m_6 = 0;
        m_8 = 0;
        m_c = 0;
        m_10 = 0;
        m_14 = 0x80000000;
        m_18 = a;
        m_1c = b;
    }
};

struct VtC : VtBaseC {
    virtual void Method2();
    VtC(s32 a, s32 b);
};
struct VtBaseD {
    virtual void Method();
    u16 m_4;
    u16 m_6;
    s32 m_8;
    s32 m_c;
    s32 m_10;
    u32 m_14;
    s32 m_18;
    s32 m_1c;
    VtBaseD(s32 a, s32 b) {
        m_6 = 0;
        m_8 = 0;
        m_c = 0;
        m_10 = 0;
        m_14 = 0x80000000;
        m_18 = a;
        m_1c = b;
    }
};

struct VtD : VtBaseD {
    virtual void Method2();
    VtD(s32 a, s32 b);
};
struct VtBaseE {
    virtual void Method();
    u16 m_4;
    u16 m_6;
    s32 m_8;
    s32 m_c;
    s32 m_10;
    VtBaseE() {
        m_6 = 0;
        m_8 = 0;
    }
};

struct VtE : VtBaseE {
    virtual void Method2();
    VtE(s32 a, s32 b);
};

// ---------------------------------------------------------------------------
// Two more three-word containers with capacity sentinel 0x80000000.
// ---------------------------------------------------------------------------
struct VecCap29 { s32 m_begin, m_end, m_capacity; VecCap29(); };
struct VecCap30 { s32 m_begin, m_end, m_capacity; VecCap30(); };

// ---------------------------------------------------------------------------
// Seven-word container, second instance.
// ---------------------------------------------------------------------------
struct Rope7B {
    s32 m_begin;
    s32 m_end;
    s32 m_capacity;
    s32 m_count;
    s32 m_extra;
    s32 m_invalidA;
    s32 m_invalidB;
    Rope7B();
};

// ---------------------------------------------------------------------------
// Three-word constructor with plain argument stores.
// ---------------------------------------------------------------------------
struct Ctor3B {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    Ctor3B(s32 a, s32 b, s32 c);
};

// ---------------------------------------------------------------------------
// Three-word aggregate used by the block copy/fill helpers.
// ---------------------------------------------------------------------------
struct Triple {
    s32 m_a;
    s32 m_b;
    s32 m_c;
};

void CopyTriples(Triple* dst, const Triple* src, int n);

// ---------------------------------------------------------------------------
// Half-open interval test.
// ---------------------------------------------------------------------------
bool InRange(int v, int lo, int hi);

// ---------------------------------------------------------------------------
// Block copies of 16- and 8-byte aggregates.
// ---------------------------------------------------------------------------
void CopyQuads(Vec4* dst, const Vec4* src, int n);
void CopyQuadsCheck(Vec4* dst, const Vec4* src, int n);
void CopyPairsC(Pair* dst, const Pair* src, int n);

// ---------------------------------------------------------------------------
// Tagged value getters: valid for one tag only.
// ---------------------------------------------------------------------------
struct TagGetA {
    s32 m_kind;
    u8 m_pad04[0x04];
    s32 m_value;
    int Get() const;
};
DECOMP_OFFSET_ASSERT(TagGetA, m_value, 0x08);

struct TagGetB {
    s32 m_kind;
    u8 m_pad04[0x04];
    s32 m_value;
    int Get() const;
};
DECOMP_OFFSET_ASSERT(TagGetB, m_value, 0x08);

// ---------------------------------------------------------------------------
// Tail of an intrusive singly linked list.
// ---------------------------------------------------------------------------
struct TailNode {
    u8 m_pad00[0x04];
    TailNode* m_next;
    TailNode* Tail();
};
DECOMP_OFFSET_ASSERT(TailNode, m_next, 0x04);

// ---------------------------------------------------------------------------
// 8-byte element table: value accessor.
// ---------------------------------------------------------------------------
struct Elem8B {
    Pair* m_data;
    s32 Get(int i) const;
};

// ---------------------------------------------------------------------------
// Small vector with inline storage at +0x0C.
// ---------------------------------------------------------------------------
struct InlineVecA {
    s32* m_data;
    s32 m_count;
    u32 m_capacity;
    s32 m_inline[1];
    InlineVecA(s32 n);
};
DECOMP_OFFSET_ASSERT(InlineVecA, m_inline, 0x0C);

// ---------------------------------------------------------------------------
// Offset-word arithmetic helpers.
// ---------------------------------------------------------------------------
struct Off3A {
    u8 m_pad00[0x10];
    s32 m_10;
    s32 m_14;
    s32 m_18;
    int Sum() const;
};
DECOMP_OFFSET_ASSERT(Off3A, m_18, 0x18);

struct OffAddA {
    u8 m_pad00[0x0C];
    s32 m_c;
    s32 m_10;
    s32 m_14;
    void Add(s32 v);
};
DECOMP_OFFSET_ASSERT(OffAddA, m_14, 0x14);

struct Off3B {
    u8 m_pad00[0x10];
    s32 m_10;
    u8 m_pad14[0x04];
    s32 m_18;
    s32 m_1c;
    int Sum() const;
};

struct Off3D {
    u8 m_pad00[0x08];
    s32 m_8;
    u8 m_pad0C[0x04];
    s32 m_10;
    s32 m_14;
    int Sum() const;
};
DECOMP_OFFSET_ASSERT(Off3D, m_14, 0x14);
DECOMP_OFFSET_ASSERT(Off3B, m_1c, 0x1C);

// ---------------------------------------------------------------------------
// Character predicate: decimal digit.
// ---------------------------------------------------------------------------
void IsDigit(u8* out, char c);

// ---------------------------------------------------------------------------
// Scan a [first,last) character range for '&'.
// ---------------------------------------------------------------------------
struct CharRange {
    char* m_first;
    char* m_last;
};
void ContainsAmp(u8* out, const CharRange* r);

// ---------------------------------------------------------------------------
// Span getters over pointer-plus-offset fields.
// ---------------------------------------------------------------------------
struct SpanA {
    u8 m_pad00[0x40];
    s32 m_40;
    s32 m_44;
    s32 m_48;
    s32 m_4c;
    u8 m_pad50[0x18];
    s32* m_68;
    s32 m_6c;
    void Get(s32* out) const;
};
DECOMP_OFFSET_ASSERT(SpanA, m_40, 0x40);
DECOMP_OFFSET_ASSERT(SpanA, m_4c, 0x4C);
DECOMP_OFFSET_ASSERT(SpanA, m_68, 0x68);
DECOMP_OFFSET_ASSERT(SpanA, m_6c, 0x6C);

struct SpanB {
    u8 m_pad00[0x44];
    s32 m_44;
    s32 m_48;
    s32 m_4c;
    void Get(s32* out) const;
};
DECOMP_OFFSET_ASSERT(SpanB, m_44, 0x44);
DECOMP_OFFSET_ASSERT(SpanB, m_4c, 0x4C);

// ---------------------------------------------------------------------------
// Two-word output helpers.
// ---------------------------------------------------------------------------
struct OutPairD {
    u8 m_pad00[0x08];
    s32 m_8;
    u8 m_pad0C[0x08];
    s32 m_14;
    void Get(s32* out, s32 a, s32 b) const;
};
DECOMP_OFFSET_ASSERT(OutPairD, m_14, 0x14);

struct OutPairE {
    u8 m_pad00[0x14];
    s32 m_14;
    s32 m_18;
    s32 m_1c;
    void Get(s32* out) const;
};
DECOMP_OFFSET_ASSERT(OutPairE, m_1c, 0x1C);

struct OutPairF {
    u8 m_pad00[0x10];
    s32 m_10;
    s32 m_14;
    u8 m_pad18[0x04];
    s32 m_1c;
    void Get(s32* out, s32 a, s32 b) const;
};
DECOMP_OFFSET_ASSERT(OutPairF, m_1c, 0x1C);

// ---------------------------------------------------------------------------
// 12-byte element table: field setter.
// ---------------------------------------------------------------------------
struct Elem12SetA {
    Elem12* m_data;
    void Set(int i, s32 v);
};

// ---------------------------------------------------------------------------
// Element-count to byte-size.
// ---------------------------------------------------------------------------
struct Mul12A {
    u8 m_pad00[0x08];
    s32 m_count;
    int Bytes() const;
};
DECOMP_OFFSET_ASSERT(Mul12A, m_count, 0x08);

// ---------------------------------------------------------------------------
// 0x18-byte element initializer.
// ---------------------------------------------------------------------------
struct WideElemA {
    u8 m_pad00[0x0C];
    s32 m_c;
    s32 m_10;
    u32 m_14;
};
void InitWideElems(WideElemA* p, int n);

// ---------------------------------------------------------------------------
// Rope-style data pointers: this + (m_len & ~3) [+ 8].
// ---------------------------------------------------------------------------
struct MaskPtrA {
    u32 m_len;
    u8* Data();
    u8* DataEnd();
};


// ---------------------------------------------------------------------------
// Float classification of an IEEE-754 bit pattern.
// ---------------------------------------------------------------------------
int ClassifyFloatBits(u32 bits);

// ---------------------------------------------------------------------------
// Float globals reached by absolute address (no PE .reloc; pinned by the
// // RELOC annotations).
// ---------------------------------------------------------------------------
extern "C" float g_FloatTable[];       // 0x00c18650
extern "C" float g_FloatAtBed090;      // 0x00bed090

float GetFloatAt(int i);
void GetFloatConst(float* out);

// ---------------------------------------------------------------------------
// (base, count) end accessor with two-element header.
// ---------------------------------------------------------------------------
struct End4C {
    s32* m_base;
    s32 m_count;
    s32* Last() const;
};

// ---------------------------------------------------------------------------
// 12-byte element fill: (0, 0, 0x80000000).
// ---------------------------------------------------------------------------
struct FillElem {
    s32 m_0;
    s32 m_4;
    u32 m_8;
};
void FillElems(FillElem* p, int n);

// ---------------------------------------------------------------------------
// Copy one source pair into n destinations.
// ---------------------------------------------------------------------------
void CopySamePair(Pair* dst, int n, const Pair* src);


// ---------------------------------------------------------------------------
// Three-word comparable: equality ignores the third word unless the kind is
// 6 or 9.
// ---------------------------------------------------------------------------
struct Cmp3A {
    s32 m_kind;
    s32 m_id;
    s32 m_value;
    void Equals(u8* out, const Cmp3A* o) const;
};

// ---------------------------------------------------------------------------
// Identifier test: first char letter or '_', the rest may also be digits or
// ':'.
// ---------------------------------------------------------------------------
void IsIdentifier(u8* out, const char* s);

// ---------------------------------------------------------------------------
// Erase-by-value on a vector of (key, value) pairs: removes the last entry
// whose value matches and moves the final entry into its slot.
// ---------------------------------------------------------------------------
struct PairVecA {
    u8 m_pad00[0x58];
    Pair* m_data;
    s32 m_count;
    void Erase(s32 value);
};
DECOMP_OFFSET_ASSERT(PairVecA, m_data, 0x58);
DECOMP_OFFSET_ASSERT(PairVecA, m_count, 0x5C);

// ---------------------------------------------------------------------------
// Erase at index on a vector of words: shifts the tail down by one.
// ---------------------------------------------------------------------------
struct IntVecA {
    s32* m_data;
    s32 m_count;
    void EraseAt(int i);
};

// ---------------------------------------------------------------------------
// Setter copying two 16-byte vectors plus one word.
// ---------------------------------------------------------------------------
struct MatSetA {
    void* m_ptr;
    u8 m_pad04[0x0C];
    Vec4 m_rowA;
    Vec4 m_rowB;
    s32 m_w;
    void Set(void* p, const Vec4* a, const Vec4* b, const s32* w);
};
DECOMP_OFFSET_ASSERT(MatSetA, m_rowA, 0x10);
DECOMP_OFFSET_ASSERT(MatSetA, m_rowB, 0x20);
DECOMP_OFFSET_ASSERT(MatSetA, m_w, 0x30);

// ---------------------------------------------------------------------------
// x87 scaling by a double divisor.
// ---------------------------------------------------------------------------
extern "C" double g_DivisorDouble;   // 0x00bf68b8
float ScaleU16(u16 x, float a, float b);

// ---------------------------------------------------------------------------
// Four-float row copy with negated mirror.
// ---------------------------------------------------------------------------
struct Vec4f {
    float m_x, m_y, m_z, m_w;
};
extern "C" Vec4f g_RowAtBed140;      // 0x00bed140

struct MatRowA {
    s32 m_0;
    u8 m_4;
    u8 m_5;
    u8 m_pad6[0x0a];
    Vec4f m_row;
    Vec4f m_neg;
    MatRowA();
};
DECOMP_OFFSET_ASSERT(MatRowA, m_row, 0x10);
DECOMP_OFFSET_ASSERT(MatRowA, m_neg, 0x20);


// ---------------------------------------------------------------------------
// Pack two 16-bit fields (8 bytes apart) into a returned 4-byte pair.
// ---------------------------------------------------------------------------
struct ShortPair {
    u16 m_a;
    u16 m_b;
};

struct ShortPackB {
    u8 m_pad00[0x06];
    u16 m_6;
    u8 m_pad08[0x06];
    u16 m_e;
    u32 Get() const;
};
DECOMP_OFFSET_ASSERT(ShortPackB, m_6, 0x06);
DECOMP_OFFSET_ASSERT(ShortPackB, m_e, 0x0E);

// ---------------------------------------------------------------------------
// Unsigned length comparison.
// ---------------------------------------------------------------------------
struct CmpLenA {
    u8 m_pad00[0x08];
    u32 m_len;
    int Compare(const CmpLenA* o) const;
};
DECOMP_OFFSET_ASSERT(CmpLenA, m_len, 0x08);


// ---------------------------------------------------------------------------
// Fifth polymorphic node of the 47-byte constructor family.
// ---------------------------------------------------------------------------
struct VtBaseF2 {
    virtual void Method();
    u16 m_4;
    u16 m_6;
    s32 m_8;
    s32 m_c;
    s32 m_10;
    u32 m_14;
    s32 m_18;
    s32 m_1c;
    VtBaseF2(s32 a, s32 b) {
        m_6 = 0;
        m_8 = 0;
        m_c = 0;
        m_10 = 0;
        m_14 = 0x80000000;
        m_18 = a;
        m_1c = b;
    }
};

struct VtF : VtBaseF2 {
    virtual void Method2();
    VtF(s32 a, s32 b);
};

} // namespace exe_ao
