#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00780000..0x0079ffff leaf helpers (unit exe/exe_ac).
//
// This range is dense exe code with a lot of repeated tiny accessor/container
// shapes. Class identities are not recoverable from the binary (no symbols, no
// RTTI in the exe), so each family below is a minimal view: only the fields the
// annotated functions actually touch, verified against the disassembly with
// DECOMP_OFFSET_ASSERT. Lettered suffixes (A, B, ...) distinguish otherwise
// identical classes in the same family.
// ---------------------------------------------------------------------------

namespace exe_ac {

// ---------------------------------------------------------------------------
// "Clear" family: store 0 into the 32-bit field at +0x04.
// ---------------------------------------------------------------------------
struct Clear4A {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_04;           // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Clear4A, m_04, 0x04);

struct Clear4B {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_04;           // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Clear4B, m_04, 0x04);

struct Clear4C {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_04;           // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Clear4C, m_04, 0x04);

struct Clear4D {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_04;           // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Clear4D, m_04, 0x04);

struct Clear4E {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_04;           // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Clear4E, m_04, 0x04);

// ---------------------------------------------------------------------------
// "Set word" family: store the argument into the 32-bit field at +0x00.
// ---------------------------------------------------------------------------
struct SetWordA {
    s32 m_00;           // +0x00
    void Set(s32 value);
};
DECOMP_OFFSET_ASSERT(SetWordA, m_00, 0x00);

struct SetWordB {
    s32 m_00;           // +0x00
    void Set(s32 value);
};
DECOMP_OFFSET_ASSERT(SetWordB, m_00, 0x00);

struct SetWordC {
    s32 m_00;           // +0x00
    void Set(s32 value);
};
DECOMP_OFFSET_ASSERT(SetWordC, m_00, 0x00);

struct SetWordD {
    s32 m_00;           // +0x00
    void Set(s32 value);
};
DECOMP_OFFSET_ASSERT(SetWordD, m_00, 0x00);

struct SetWordE {
    s32 m_00;           // +0x00
    void Set(s32 value);
};
DECOMP_OFFSET_ASSERT(SetWordE, m_00, 0x00);

struct SetWordF {
    s32 m_00;           // +0x00
    void Set(s32 value);
};
DECOMP_OFFSET_ASSERT(SetWordF, m_00, 0x00);

struct SetWordG {
    s32 m_00;           // +0x00
    void Set(s32 value);
};
DECOMP_OFFSET_ASSERT(SetWordG, m_00, 0x00);

struct SetWordH {
    s32 m_00;           // +0x00
    void Set(s32 value);
};
DECOMP_OFFSET_ASSERT(SetWordH, m_00, 0x00);

// ---------------------------------------------------------------------------
// "Flags" family: read the 32-bit field at +0x08, mask off the top two bits.
// ---------------------------------------------------------------------------
struct FlagsA {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u32 m_08;           // +0x08
    s32 Get() const;
};
DECOMP_OFFSET_ASSERT(FlagsA, m_08, 0x08);

struct FlagsB {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u32 m_08;           // +0x08
    s32 Get() const;
};
DECOMP_OFFSET_ASSERT(FlagsB, m_08, 0x08);

struct FlagsC {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u32 m_08;           // +0x08
    s32 Get() const;
};
DECOMP_OFFSET_ASSERT(FlagsC, m_08, 0x08);

struct FlagsD {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u32 m_08;           // +0x08
    s32 Get() const;
};
DECOMP_OFFSET_ASSERT(FlagsD, m_08, 0x08);

struct FlagsE {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u32 m_08;           // +0x08
    s32 Get() const;
};
DECOMP_OFFSET_ASSERT(FlagsE, m_08, 0x08);

// ---------------------------------------------------------------------------
// Byte setters at +0x00 (void and fluent forms).
// ---------------------------------------------------------------------------
struct SetByteA {
    s8 m_00;            // +0x00
    void Set(s8 value);
};
DECOMP_OFFSET_ASSERT(SetByteA, m_00, 0x00);

struct SetByteB {
    s8 m_00;            // +0x00
    void Set(s8 value);
};
DECOMP_OFFSET_ASSERT(SetByteB, m_00, 0x00);

struct FluentByteA {
    s8 m_00;            // +0x00
    FluentByteA& Set(s8 value);
};
DECOMP_OFFSET_ASSERT(FluentByteA, m_00, 0x00);

struct FluentByteB {
    s8 m_00;            // +0x00
    FluentByteB& Set(s8 value);
};
DECOMP_OFFSET_ASSERT(FluentByteB, m_00, 0x00);

struct FluentWordA {
    s32 m_00;           // +0x00
    FluentWordA& Set(s32 value);
};
DECOMP_OFFSET_ASSERT(FluentWordA, m_00, 0x00);

struct FluentWordB {
    s32 m_00;           // +0x00
    FluentWordB& Set(s32 value);
};
DECOMP_OFFSET_ASSERT(FluentWordB, m_00, 0x00);

// ---------------------------------------------------------------------------
// 4-byte element access: return &m_data[index].
// ---------------------------------------------------------------------------
struct At4A {
    s32* m_data;        // +0x00
    s32& At(s32 index);
};
DECOMP_OFFSET_ASSERT(At4A, m_data, 0x00);

struct At4B {
    s32* m_data;        // +0x00
    s32& At(s32 index);
};
DECOMP_OFFSET_ASSERT(At4B, m_data, 0x00);

struct At4C {
    s32* m_data;        // +0x00
    s32& At(s32 index);
};
DECOMP_OFFSET_ASSERT(At4C, m_data, 0x00);

struct At4D {
    s32* m_data;        // +0x00
    s32& At(s32 index);
};
DECOMP_OFFSET_ASSERT(At4D, m_data, 0x00);

// 16-byte and 32-byte stride element access.
struct At16A {
    u8* m_data;         // +0x00
    u8* At(s32 index);
};
DECOMP_OFFSET_ASSERT(At16A, m_data, 0x00);

struct At16B {
    u8* m_data;         // +0x00
    u8* At(s32 index);
};
DECOMP_OFFSET_ASSERT(At16B, m_data, 0x00);

struct At32A {
    u8* m_data;         // +0x00
    u8* At(s32 index);
};
DECOMP_OFFSET_ASSERT(At32A, m_data, 0x00);

struct At32B {
    u8* m_data;         // +0x00
    u8* At(s32 index);
};
DECOMP_OFFSET_ASSERT(At32B, m_data, 0x00);

// ---------------------------------------------------------------------------
// Pointer range {begin, end, capacity} with the capacity sentinel 0x80000000
// (INT_MIN, "no allocation"). Fourteen distinct classes share the constructor.
// ---------------------------------------------------------------------------
#define EXE_AC_RANGE(NAME)                       \
    struct NAME {                                \
        s32 m_begin;                             \
        s32 m_end;                               \
        s32 m_capacity;                          \
        NAME();                                  \
    };                                           \
    DECOMP_OFFSET_ASSERT(NAME, m_begin, 0x00);    \
    DECOMP_OFFSET_ASSERT(NAME, m_end, 0x04);      \
    DECOMP_OFFSET_ASSERT(NAME, m_capacity, 0x08)

EXE_AC_RANGE(RangeA);
EXE_AC_RANGE(RangeB);
EXE_AC_RANGE(RangeC);
EXE_AC_RANGE(RangeD);
EXE_AC_RANGE(RangeE);
EXE_AC_RANGE(RangeF);
EXE_AC_RANGE(RangeG);
EXE_AC_RANGE(RangeH);
EXE_AC_RANGE(RangeI);
EXE_AC_RANGE(RangeJ);
EXE_AC_RANGE(RangeK);
EXE_AC_RANGE(RangeL);
EXE_AC_RANGE(RangeM);
EXE_AC_RANGE(RangeN);

#undef EXE_AC_RANGE

// ---------------------------------------------------------------------------
// Subtract the argument from the 32-bit field at +0x04.
// ---------------------------------------------------------------------------
struct Delta4A {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_04;           // +0x04
    void Sub(s32 value);
};
DECOMP_OFFSET_ASSERT(Delta4A, m_04, 0x04);

struct Delta4B {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_04;           // +0x04
    void Sub(s32 value);
};
DECOMP_OFFSET_ASSERT(Delta4B, m_04, 0x04);

// ---------------------------------------------------------------------------
// Plain integer add helpers (__cdecl, two int arguments).
// ---------------------------------------------------------------------------
int AddA(int a, int b);
int AddB(int a, int b);
int AddC(int a, int b);
int AddD(int a, int b);
int AddE(int a, int b);
int AddF(int a, int b);
int AddG(int a, int b);

// ---------------------------------------------------------------------------
// Single-field accessors: 16-bit read at +0xA6 / +0x20C.
// ---------------------------------------------------------------------------
struct WordA6 {
    u8 m_pad00[0xA6];   // +0x00..+0xA5
    u16 m_a6;           // +0xA6
    u16 Get() const;
};
DECOMP_OFFSET_ASSERT(WordA6, m_a6, 0xA6);

struct Word20C {
    u8 m_pad00[0x20C];  // +0x00..+0x20B
    u16 m_20c;          // +0x20C
    u32 Get() const;
};
DECOMP_OFFSET_ASSERT(Word20C, m_20c, 0x20C);

struct Word204A {
    u8 m_pad00[0x204];  // +0x00..+0x203
    u16 m_204;          // +0x204
    s32 HasValue() const;
};
DECOMP_OFFSET_ASSERT(Word204A, m_204, 0x204);

// ---------------------------------------------------------------------------
// Pointer array with a count: end pointer = data + count * 16.
// ---------------------------------------------------------------------------
struct Stride16A {
    u8* m_data;         // +0x00
    s32 m_count;        // +0x04
    u8* End() const;
};
DECOMP_OFFSET_ASSERT(Stride16A, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Stride16A, m_count, 0x04);

// ---------------------------------------------------------------------------
// "First field + argument" helper.
// ---------------------------------------------------------------------------
struct PairA {
    s32 m_00;           // +0x00
    s32 Sum(s32 value) const;
};
DECOMP_OFFSET_ASSERT(PairA, m_00, 0x00);

// ---------------------------------------------------------------------------
// Vtable-store initializers: m_vtbl at +0x00 is set to the address of a
// global (the vtable) and the object pointer is returned.
// ---------------------------------------------------------------------------
struct VtA {
    u32* m_vtbl;        // +0x00
    VtA* Init();
};
DECOMP_OFFSET_ASSERT(VtA, m_vtbl, 0x00);

struct VtB {
    u32* m_vtbl;        // +0x00
    VtB* Init();
};
DECOMP_OFFSET_ASSERT(VtB, m_vtbl, 0x00);

struct VtC {
    u32* m_vtbl;        // +0x00
    VtC* Init();
};
DECOMP_OFFSET_ASSERT(VtC, m_vtbl, 0x00);

struct VtD {
    u32* m_vtbl;        // +0x00
    VtD* Init(s32 arg);
};
DECOMP_OFFSET_ASSERT(VtD, m_vtbl, 0x00);

// ---------------------------------------------------------------------------
// Float setters at fixed offsets.
// ---------------------------------------------------------------------------
struct FloatAt14 {
    u8 m_pad00[0x14];   // +0x00..+0x13
    float m_14;         // +0x14
    void Set(float value);
};
DECOMP_OFFSET_ASSERT(FloatAt14, m_14, 0x14);

struct FloatAt18 {
    u8 m_pad00[0x18];   // +0x00..+0x17
    float m_18;         // +0x18
    void Set(float value);
};
DECOMP_OFFSET_ASSERT(FloatAt18, m_18, 0x18);

struct FloatAt20 {
    u8 m_pad00[0x20];   // +0x00..+0x1F
    float m_20;         // +0x20
    void Set(float value);
};
DECOMP_OFFSET_ASSERT(FloatAt20, m_20, 0x20);

// ---------------------------------------------------------------------------
// More single-field setters: byte at +0x04, word at +0x08 / +0x0C.
// ---------------------------------------------------------------------------
struct ByteAt4A {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s8 m_04;            // +0x04
    void Set(s8 value);
};
DECOMP_OFFSET_ASSERT(ByteAt4A, m_04, 0x04);

struct WordAt8A {
    u8 m_pad00[0x08];   // +0x00..+0x07
    s32 m_08;           // +0x08
    void Set(s32 value);
};
DECOMP_OFFSET_ASSERT(WordAt8A, m_08, 0x08);

struct WordAtCA {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_0c;           // +0x0C
    void Set(s32 value);
};
DECOMP_OFFSET_ASSERT(WordAtCA, m_0c, 0x0C);

// ---------------------------------------------------------------------------
// Two adjacent byte flags, constructed as {0, 1}.
// ---------------------------------------------------------------------------
struct BytePairA {
    s8 m_00;            // +0x00
    s8 m_01;            // +0x01
    BytePairA();
};
DECOMP_OFFSET_ASSERT(BytePairA, m_00, 0x00);
DECOMP_OFFSET_ASSERT(BytePairA, m_01, 0x01);

// ---------------------------------------------------------------------------
// Float getter through an out pointer.
// ---------------------------------------------------------------------------
struct FloatA {
    float m_00;         // +0x00
    void Get(float* out) const;
};
DECOMP_OFFSET_ASSERT(FloatA, m_00, 0x00);

// ---------------------------------------------------------------------------
// Tag words: 16-bit tag at +0x00 (optionally followed by a byte at +0x02).
// ---------------------------------------------------------------------------
struct Tag16A {
    u16 m_tag;          // +0x00
    Tag16A();
};
DECOMP_OFFSET_ASSERT(Tag16A, m_tag, 0x00);

struct Tag16B {
    u16 m_tag;          // +0x00
    Tag16B();
};
DECOMP_OFFSET_ASSERT(Tag16B, m_tag, 0x00);

struct Tag16ByteA {
    u16 m_tag;          // +0x00
    u8 m_flag;          // +0x02
    Tag16ByteA();
};
DECOMP_OFFSET_ASSERT(Tag16ByteA, m_tag, 0x00);
DECOMP_OFFSET_ASSERT(Tag16ByteA, m_flag, 0x02);

struct Tag16ByteB {
    u16 m_tag;          // +0x00
    u8 m_flag;          // +0x02
    Tag16ByteB();
};
DECOMP_OFFSET_ASSERT(Tag16ByteB, m_tag, 0x00);
DECOMP_OFFSET_ASSERT(Tag16ByteB, m_flag, 0x02);

// ---------------------------------------------------------------------------
// Fluent span setter: stores (second - first) and returns the object.
// ---------------------------------------------------------------------------
struct FluentSpanA {
    s32 m_00;           // +0x00
    FluentSpanA& Set(s32 first, s32 last);
};
DECOMP_OFFSET_ASSERT(FluentSpanA, m_00, 0x00);

// ---------------------------------------------------------------------------
// 16-bit field compared against zero, result through an out pointer.
// ---------------------------------------------------------------------------
struct Word4A {
    u8 m_pad00[0x04];   // +0x00..+0x03
    u16 m_04;           // +0x04
    bool* IsEmpty(bool* out) const;
};
DECOMP_OFFSET_ASSERT(Word4A, m_04, 0x04);

// ---------------------------------------------------------------------------
// Absolute-value helpers (__cdecl float -> float).
// ---------------------------------------------------------------------------
float AbsFloatA(float x);
float AbsFloatB(float x);
float AbsFloatC(float x);
float AbsFloatD(float x);

// ---------------------------------------------------------------------------
// Pointer array indexed by a 32-bit argument: member[i].
// ---------------------------------------------------------------------------
struct IndexPtrA {
    u8 m_pad00[0x208];  // +0x00..+0x207
    s32* m_items;       // +0x208
    s32 Get(s32 index) const;
};
DECOMP_OFFSET_ASSERT(IndexPtrA, m_items, 0x208);

// ---------------------------------------------------------------------------
// Free __stdcall helpers that advance counters in a small header object and
// return 0.
// ---------------------------------------------------------------------------
struct HeaderA {
    s32 m_00;           // +0x00
    s32 m_04;           // +0x04
    s32 m_08;           // +0x08
    s32 m_0c;           // +0x0C
};
DECOMP_OFFSET_ASSERT(HeaderA, m_00, 0x00);
DECOMP_OFFSET_ASSERT(HeaderA, m_04, 0x04);
DECOMP_OFFSET_ASSERT(HeaderA, m_08, 0x08);
DECOMP_OFFSET_ASSERT(HeaderA, m_0c, 0x0C);

int __stdcall Advance50A(HeaderA* header);
int __stdcall AdvanceD0(HeaderA* header);
int __stdcall Advance50B(HeaderA* header);

// ---------------------------------------------------------------------------
// Four byte fields at +0x04..+0x07, reset to {0, 0, 0, 1}.
// ---------------------------------------------------------------------------
struct QuadByteA {
    u8 m_pad00[0x04];   // +0x00..+0x03
    u8 m_04;            // +0x04
    u8 m_05;            // +0x05
    u8 m_06;            // +0x06
    u8 m_07;            // +0x07
    void Reset();
};
DECOMP_OFFSET_ASSERT(QuadByteA, m_04, 0x04);
DECOMP_OFFSET_ASSERT(QuadByteA, m_05, 0x05);
DECOMP_OFFSET_ASSERT(QuadByteA, m_06, 0x06);
DECOMP_OFFSET_ASSERT(QuadByteA, m_07, 0x07);

// ---------------------------------------------------------------------------
// Negated pair: {+0x0C = -value, +0x10 = value}.
// ---------------------------------------------------------------------------
struct NegPairA {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    float m_0c;         // +0x0C
    float m_10;         // +0x10
    void Set(float value);
};
DECOMP_OFFSET_ASSERT(NegPairA, m_0c, 0x0C);
DECOMP_OFFSET_ASSERT(NegPairA, m_10, 0x10);

// ---------------------------------------------------------------------------
// Vtable + tag initializers (tag word at +0x06, vtable pointer at +0x00).
// ---------------------------------------------------------------------------
struct VtTagA {
    u32* m_vtbl;        // +0x00
    u16 m_pad04;        // +0x04
    u16 m_tag;          // +0x06
    VtTagA* Init();
};
DECOMP_OFFSET_ASSERT(VtTagA, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(VtTagA, m_tag, 0x06);

struct VtTagB {
    u32* m_vtbl;        // +0x00
    u16 m_pad04;        // +0x04
    u16 m_tag;          // +0x06
    VtTagB* Init();
};
DECOMP_OFFSET_ASSERT(VtTagB, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(VtTagB, m_tag, 0x06);

struct VtTagC {
    u32* m_vtbl;        // +0x00
    u16 m_pad04;        // +0x04
    u16 m_tag;          // +0x06
    VtTagC* Init();
};
DECOMP_OFFSET_ASSERT(VtTagC, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(VtTagC, m_tag, 0x06);

struct VtTagByteA {
    u32* m_vtbl;        // +0x00
    u16 m_pad04;        // +0x04
    u16 m_tag;          // +0x06
    u8 m_flag;          // +0x08
    VtTagByteA* Init();
};
DECOMP_OFFSET_ASSERT(VtTagByteA, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(VtTagByteA, m_tag, 0x06);
DECOMP_OFFSET_ASSERT(VtTagByteA, m_flag, 0x08);

struct VtTagWordA {
    u32* m_vtbl;        // +0x00
    u16 m_pad04;        // +0x04
    u16 m_tag;          // +0x06
    s32 m_08;           // +0x08
    VtTagWordA* Init();
};
DECOMP_OFFSET_ASSERT(VtTagWordA, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(VtTagWordA, m_tag, 0x06);
DECOMP_OFFSET_ASSERT(VtTagWordA, m_08, 0x08);

// ---------------------------------------------------------------------------
// Two-word {data, count} containers with 12-byte and 32-byte element strides.
// ---------------------------------------------------------------------------
struct Stride12A {
    s32* m_data;        // +0x00
    s32 m_count;        // +0x04
    s32* End() const;
};
DECOMP_OFFSET_ASSERT(Stride12A, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Stride12A, m_count, 0x04);

struct Stride12B {
    s32* m_data;        // +0x00
    s32 m_count;        // +0x04
    s32* At(s32 index) const;
};
DECOMP_OFFSET_ASSERT(Stride12B, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Stride12B, m_count, 0x04);

struct Stride32B {
    u8* m_data;         // +0x00
    s32 m_count;        // +0x04
    u8* Last() const;
};
DECOMP_OFFSET_ASSERT(Stride32B, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Stride32B, m_count, 0x04);

struct Stride48A {
    u8* m_data;         // +0x00
    u8* At(s32 index) const;
};
DECOMP_OFFSET_ASSERT(Stride48A, m_data, 0x00);

// Byte pointer array.
struct ByteArrayA {
    s8* m_data;         // +0x00
    s8 Get(s32 index) const;
};
DECOMP_OFFSET_ASSERT(ByteArrayA, m_data, 0x00);

// 32-byte-stride table: entry index at +0x06, table base at +0x30.
struct Stride32A {
    u8 m_pad00[0x06];   // +0x00..+0x05
    u16 m_index;        // +0x06
    u8 m_pad08[0x28];   // +0x08..+0x2F
    u8 m_entries;       // +0x30 (start of the 32-byte-stride table)
    u8* At() const;
};
DECOMP_OFFSET_ASSERT(Stride32A, m_index, 0x06);
DECOMP_OFFSET_ASSERT(Stride32A, m_entries, 0x30);

// Float field at +0x108.
struct FloatAt108 {
    u8 m_pad00[0x108];  // +0x00..+0x107
    float m_108;        // +0x108
    void Set(float value);
};
DECOMP_OFFSET_ASSERT(FloatAt108, m_108, 0x108);

// Index into a byte buffer passed by the caller.
struct ByteIndexA {
    s32 m_00;           // +0x00
    void Fill(s8* buffer) const;
};
DECOMP_OFFSET_ASSERT(ByteIndexA, m_00, 0x00);

// 16-bit field at +0x1C.
struct Word1C {
    u8 m_pad00[0x1C];   // +0x00..+0x1B
    u16 m_1c;           // +0x1C
};
DECOMP_OFFSET_ASSERT(Word1C, m_1c, 0x1C);

s32 AddOffset(const Word1C* p, s32 value);
s32 Xor3(s32 a, s32 b, s32 c);
s32 MaxInt(s32 a, s32 b);
void ZeroPair(s32* p);

// Bool field at +0xB2.
struct BoolAtB2 {
    u8 m_pad00[0xB2];   // +0x00..+0xB1
    bool m_b2;          // +0xB2
    bool* Get(bool* out) const;
};
DECOMP_OFFSET_ASSERT(BoolAtB2, m_b2, 0xB2);

// Two 32-bit keys compared for an unsigned less-than.
struct LessA {
    u32 m_00;           // +0x00
    bool Less(const LessA* other) const;
};
DECOMP_OFFSET_ASSERT(LessA, m_00, 0x00);

// Owner pointer at +0x3C whose 16-bit field at +0x14 is written.
struct WordAt14B {
    u8 m_pad00[0x14];   // +0x00..+0x13
    u16 m_14;           // +0x14
};
DECOMP_OFFSET_ASSERT(WordAt14B, m_14, 0x14);

struct Owner3C {
    u8 m_pad00[0x3C];   // +0x00..+0x3B
    WordAt14B* m_owner; // +0x3C
    void Set(s32 value);
};
DECOMP_OFFSET_ASSERT(Owner3C, m_owner, 0x3C);

// Byte key compared against an argument, result through an out pointer.
struct CmpA {
    s8 m_00;            // +0x00
    bool* Eq(bool* out, s8 value) const;
};
DECOMP_OFFSET_ASSERT(CmpA, m_00, 0x00);

struct CmpB {
    s8 m_00;            // +0x00
    bool* Ne(bool* out, s8 value) const;
};
DECOMP_OFFSET_ASSERT(CmpB, m_00, 0x00);

// 8-column grid of 32-bit cells starting at +0x0C.
struct GridA {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    s32 m_cells;        // +0x0C (grid of 8-column rows)
    s32 Get(s32 row, s32 column) const;
};
DECOMP_OFFSET_ASSERT(GridA, m_cells, 0x0C);

// ---------------------------------------------------------------------------
// {pointer, count} vectors: push-back and checked push-back.
// ---------------------------------------------------------------------------
struct VectorA {
    s32* m_data;        // +0x00
    s32 m_count;        // +0x04
    void PushBack(s32* value);
};
DECOMP_OFFSET_ASSERT(VectorA, m_data, 0x00);
DECOMP_OFFSET_ASSERT(VectorA, m_count, 0x04);

struct VectorB {
    s32* m_data;        // +0x00
    s32 m_count;        // +0x04
    void PushBackChecked(s32* value);
};
DECOMP_OFFSET_ASSERT(VectorB, m_data, 0x00);
DECOMP_OFFSET_ASSERT(VectorB, m_count, 0x04);

// ---------------------------------------------------------------------------
// Byte count at +0x03 applied to a header object.
// ---------------------------------------------------------------------------
struct StrideCountA {
    u8 m_pad00[0x03];   // +0x00..+0x02
    u8 m_n;             // +0x03
    void Apply(HeaderA* header) const;
};
DECOMP_OFFSET_ASSERT(StrideCountA, m_n, 0x03);

// ---------------------------------------------------------------------------
// Tag word + flag byte + two zero words (constructors).
// ---------------------------------------------------------------------------
struct Tag16Byte2A {
    u16 m_tag;          // +0x00
    u8 m_flag;          // +0x02
    u8 m_pad03[0x01];   // +0x03
    u16 m_w4;           // +0x04
    u16 m_w6;           // +0x06
    Tag16Byte2A();
};
DECOMP_OFFSET_ASSERT(Tag16Byte2A, m_tag, 0x00);
DECOMP_OFFSET_ASSERT(Tag16Byte2A, m_flag, 0x02);
DECOMP_OFFSET_ASSERT(Tag16Byte2A, m_w4, 0x04);
DECOMP_OFFSET_ASSERT(Tag16Byte2A, m_w6, 0x06);

struct Tag16Byte2B {
    u16 m_tag;          // +0x00
    u8 m_flag;          // +0x02
    u8 m_pad03[0x01];   // +0x03
    u16 m_w4;           // +0x04
    u16 m_w6;           // +0x06
    Tag16Byte2B();
};
DECOMP_OFFSET_ASSERT(Tag16Byte2B, m_tag, 0x00);
DECOMP_OFFSET_ASSERT(Tag16Byte2B, m_flag, 0x02);
DECOMP_OFFSET_ASSERT(Tag16Byte2B, m_w4, 0x04);
DECOMP_OFFSET_ASSERT(Tag16Byte2B, m_w6, 0x06);

// Tag word + flag + byte at +0x06.
struct Tag16ByteC {
    u16 m_tag;          // +0x00
    u8 m_flag;          // +0x02
    u8 m_pad03[0x03];   // +0x03..+0x05
    u8 m_06;            // +0x06
    Tag16ByteC();
};
DECOMP_OFFSET_ASSERT(Tag16ByteC, m_tag, 0x00);
DECOMP_OFFSET_ASSERT(Tag16ByteC, m_flag, 0x02);
DECOMP_OFFSET_ASSERT(Tag16ByteC, m_06, 0x06);

// --------------------------------------------------------------------------
// Two 32-bit keys compared (free __stdcall).
// --------------------------------------------------------------------------
bool __stdcall LessPtrA(const u32* a, const u32* b);

// Field at +0xB8 compared against an argument.
struct ThingB8 {
    u8 m_pad00[0xB8];   // +0x00..+0xB7
    s32 m_b8;           // +0xB8
};
DECOMP_OFFSET_ASSERT(ThingB8, m_b8, 0xB8);

bool IsLessA(const ThingB8* thing, s32 value);

// Field at +0x08 compared against an argument, result through out pointer.
struct Word8A {
    u8 m_pad00[0x08];   // +0x00..+0x07
    s32 m_08;           // +0x08
    bool* Le(bool* out, s32 value) const;
};
DECOMP_OFFSET_ASSERT(Word8A, m_08, 0x08);

// ---------------------------------------------------------------------------
// Fluent counter update: recompute a byte at +0x0A from +0x08/+0x09.
// ---------------------------------------------------------------------------
struct FluentQuadA {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u8 m_08;            // +0x08
    u8 m_09;            // +0x09
    u8 m_0a;            // +0x0A
    FluentQuadA* Update(s32 enabled);
};
DECOMP_OFFSET_ASSERT(FluentQuadA, m_08, 0x08);
DECOMP_OFFSET_ASSERT(FluentQuadA, m_09, 0x09);
DECOMP_OFFSET_ASSERT(FluentQuadA, m_0a, 0x0A);

// ---------------------------------------------------------------------------
// Four-way {x1, y1, x2, y2} equality.
// ---------------------------------------------------------------------------
bool EqualInts(s32 x1, s32 y1, s32 x2, s32 y2);

// ---------------------------------------------------------------------------
// Min/max of two 32-bit values written through an out pointer.
// ---------------------------------------------------------------------------
void __stdcall MinMaxU32(u32 a, u32 b, u32* out);

// ---------------------------------------------------------------------------
// Range assignment with a capacity flag: {begin, end, capacity|0x80000000}.
// ---------------------------------------------------------------------------
#define EXE_AC_RANGE_ASSIGN(NAME)                             \
    struct NAME {                                            \
        s32 m_begin;                                         \
        s32 m_end;                                           \
        u32 m_capacity;                                      \
        NAME* Assign(s32 first, s32 last, u32 capacity);      \
    };                                                       \
    DECOMP_OFFSET_ASSERT(NAME, m_begin, 0x00);                \
    DECOMP_OFFSET_ASSERT(NAME, m_end, 0x04);                  \
    DECOMP_OFFSET_ASSERT(NAME, m_capacity, 0x08)

EXE_AC_RANGE_ASSIGN(AssignA);
EXE_AC_RANGE_ASSIGN(AssignB);
EXE_AC_RANGE_ASSIGN(AssignC);
EXE_AC_RANGE_ASSIGN(AssignD);
EXE_AC_RANGE_ASSIGN(AssignE);
EXE_AC_RANGE_ASSIGN(AssignF);

#undef EXE_AC_RANGE_ASSIGN

// ---------------------------------------------------------------------------
// Four-argument constructors storing four 32-bit values at +0x00/+0x04/
// +0x08/+0x0C in target-specific orders.
// ---------------------------------------------------------------------------
struct QuadCtorA {
    s32 m_00;           // +0x00
    s32 m_04;           // +0x04
    s32 m_08;           // +0x08
    s32 m_0c;           // +0x0C
    QuadCtorA(s32 a, s32 b, s32 c, s32 d);
};
DECOMP_OFFSET_ASSERT(QuadCtorA, m_00, 0x00);
DECOMP_OFFSET_ASSERT(QuadCtorA, m_04, 0x04);
DECOMP_OFFSET_ASSERT(QuadCtorA, m_08, 0x08);
DECOMP_OFFSET_ASSERT(QuadCtorA, m_0c, 0x0C);

struct QuadCtorB {
    s32 m_00;           // +0x00
    s32 m_04;           // +0x04
    s32 m_08;           // +0x08
    s32 m_0c;           // +0x0C
    QuadCtorB(s32 a, s32 b, s32 c, s32 d);
};
DECOMP_OFFSET_ASSERT(QuadCtorB, m_00, 0x00);
DECOMP_OFFSET_ASSERT(QuadCtorB, m_04, 0x04);
DECOMP_OFFSET_ASSERT(QuadCtorB, m_08, 0x08);
DECOMP_OFFSET_ASSERT(QuadCtorB, m_0c, 0x0C);

// ---------------------------------------------------------------------------
// Element-wise fill from a single source value / element-wise forward copy.
// ---------------------------------------------------------------------------
void FillWords(s32* dst, s32 count, const s32* value);
void FillWordsB(s32* dst, s32 count, const s32* value);
void CopyWords(s32* dst, s32* src, s32 count);
void CopyWordsB(s32* dst, s32* src, s32 count);
void CopyWordsC(s32* dst, s32* src, s32 count);
void CopyWordsD(s32* dst, s32* src, s32 count);
void CopyWordsE(s32* dst, s32* src, s32 count);

// ---------------------------------------------------------------------------
// Copies three 16-bit fields (+0x14/+0x16/+0x18) into an out array of 32-bit
// values.
// ---------------------------------------------------------------------------
struct Words3A {
    u8 m_pad00[0x14];   // +0x00..+0x13
    u16 m_14;           // +0x14
    u16 m_16;           // +0x16
    u16 m_18;           // +0x18
    void Get(s32* out) const;
};
DECOMP_OFFSET_ASSERT(Words3A, m_14, 0x14);
DECOMP_OFFSET_ASSERT(Words3A, m_16, 0x16);
DECOMP_OFFSET_ASSERT(Words3A, m_18, 0x18);

// ---------------------------------------------------------------------------
// Tagged object at +0x54 with a 16-bit kind word at its start.
// ---------------------------------------------------------------------------
struct ThingA {
    u16 m_kind;         // +0x00
};
DECOMP_OFFSET_ASSERT(ThingA, m_kind, 0x00);

struct Owner54A {
    u8 m_pad00[0x54];   // +0x00..+0x53
    ThingA* m_thing;    // +0x54
    bool* IsKind(bool* out) const;
};
DECOMP_OFFSET_ASSERT(Owner54A, m_thing, 0x54);


// ---------------------------------------------------------------------------
// Small-buffer containers: {pointer, data, capacity, inline buffer at +0x0C}.
// The constructor points m_ptr at the inline buffer and stores the capacity
// flag word (0x80000000 | N).
// ---------------------------------------------------------------------------
#define EXE_AC_SSO(NAME)                                  \
    struct NAME {                                         \
        s32* m_ptr;                                       \
        s32* m_data;                                      \
        u32 m_capacity;                                   \
        s32 m_buffer[1];                                  \
        NAME(s32* data);                                  \
    };                                                    \
    DECOMP_OFFSET_ASSERT(NAME, m_ptr, 0x00);               \
    DECOMP_OFFSET_ASSERT(NAME, m_data, 0x04);              \
    DECOMP_OFFSET_ASSERT(NAME, m_capacity, 0x08);          \
    DECOMP_OFFSET_ASSERT(NAME, m_buffer, 0x0C)

EXE_AC_SSO(SsoA);
EXE_AC_SSO(SsoB);
EXE_AC_SSO(SsoC);
EXE_AC_SSO(SsoD);
EXE_AC_SSO(SsoE);
EXE_AC_SSO(SsoF);
EXE_AC_SSO(SsoG);

#undef EXE_AC_SSO

// ---------------------------------------------------------------------------
// Three-word setter.
// ---------------------------------------------------------------------------
struct TripleA {
    s32 m_00;           // +0x00
    s32 m_04;           // +0x04
    s32 m_08;           // +0x08
    void Set(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(TripleA, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TripleA, m_04, 0x04);
DECOMP_OFFSET_ASSERT(TripleA, m_08, 0x08);

struct TripleB {
    s32 m_00;           // +0x00
    s32 m_04;           // +0x04
    s32 m_08;           // +0x08
    void Set(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(TripleB, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TripleB, m_04, 0x04);
DECOMP_OFFSET_ASSERT(TripleB, m_08, 0x08);

// ---------------------------------------------------------------------------
// Byte-index lookup into a 32-byte-stride table based at +0x28.
// ---------------------------------------------------------------------------
struct IndexA {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    u8* m_indexes;      // +0x0C
    u8 m_pad10[0x18];   // +0x10..+0x27
    u8* m_table;        // +0x28
    u8* Get(s32 index) const;
};
DECOMP_OFFSET_ASSERT(IndexA, m_indexes, 0x0C);
DECOMP_OFFSET_ASSERT(IndexA, m_table, 0x28);

// ---------------------------------------------------------------------------
// Free __stdcall helpers advancing a HeaderA.
// ---------------------------------------------------------------------------
void __stdcall Advance30A(HeaderA* header);
void __stdcall Advance30B(HeaderA* header);
void __stdcall Advance30C(HeaderA* header);
void __stdcall Advance30D(HeaderA* header);
void __stdcall Advance30E(HeaderA* header);
void __stdcall Advance40A(HeaderA* header);
void __stdcall Advance40B(HeaderA* header);
void __stdcall Advance40C(HeaderA* header);
void __stdcall Advance40D(HeaderA* header);
void __stdcall Advance40E(HeaderA* header);
void __stdcall Advance40F(HeaderA* header);
void __stdcall Advance40G(HeaderA* header);
void __stdcall Advance40H(HeaderA* header);
void __stdcall Advance50C(HeaderA* header);
void __stdcall Advance90A(HeaderA* header);
void __stdcall AdvanceC0A(HeaderA* header);


// ---------------------------------------------------------------------------
// Two-vtable store (no return value).
// ---------------------------------------------------------------------------
struct TwoVtA {
    u32* m_00;          // +0x00
    s32 m_04;           // +0x04
    u32* m_08;          // +0x08
    void Init();
};
DECOMP_OFFSET_ASSERT(TwoVtA, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TwoVtA, m_04, 0x04);
DECOMP_OFFSET_ASSERT(TwoVtA, m_08, 0x08);

// ---------------------------------------------------------------------------
// Offset selector: returns this+0x70 when the index is 2, else this+0x5C.
// ---------------------------------------------------------------------------
struct SelectorA {
    u8 m_pad00[0x5C];   // +0x00..+0x5B
    u8 m_5c;            // +0x5C
    u8 m_pad5d[0x13];   // +0x5D..+0x6F
    u8 m_70;            // +0x70
    u8* Get(s32 index);
};
DECOMP_OFFSET_ASSERT(SelectorA, m_5c, 0x5C);
DECOMP_OFFSET_ASSERT(SelectorA, m_70, 0x70);

// ---------------------------------------------------------------------------
// Callback setter: stores a function pointer at +0x04 and a value at +0x08.
// ---------------------------------------------------------------------------
struct CallbackA {
    u8 m_pad00[0x04];   // +0x00..+0x03
    void (*m_04)();     // +0x04
    s32 m_08;           // +0x08
    void Set(s32 value);
};
DECOMP_OFFSET_ASSERT(CallbackA, m_04, 0x04);
DECOMP_OFFSET_ASSERT(CallbackA, m_08, 0x08);

// ---------------------------------------------------------------------------
// Bool helpers.
// ---------------------------------------------------------------------------
bool BothNonZero(s32 a, s32 b);

// Node pointer + negated counter compared with the node's first field.
struct NodeA {
    s32 m_00;           // +0x00
};
struct OwnerNodeA {
    NodeA* m_node;      // +0x00
    s32 m_04;           // +0x04
    bool* IsMatch(bool* out) const;
};
DECOMP_OFFSET_ASSERT(OwnerNodeA, m_node, 0x00);
DECOMP_OFFSET_ASSERT(OwnerNodeA, m_04, 0x04);

// Tag word at +0x00 and +0x90.
struct Tag16TwoA {
    u16 m_00;           // +0x00
    u8 m_pad02[0x8E];   // +0x02..+0x8F
    u16 m_90;           // +0x90
    Tag16TwoA();
};
DECOMP_OFFSET_ASSERT(Tag16TwoA, m_00, 0x00);
DECOMP_OFFSET_ASSERT(Tag16TwoA, m_90, 0x90);

// ---------------------------------------------------------------------------
// Vector remove-at: pop the last element into the hole.
// ---------------------------------------------------------------------------
struct VectorC {
    s32* m_data;        // +0x00
    s32 m_count;        // +0x04
    void RemoveAt(s32 index);
};
DECOMP_OFFSET_ASSERT(VectorC, m_data, 0x00);
DECOMP_OFFSET_ASSERT(VectorC, m_count, 0x04);

struct VectorD {
    s32* m_data;        // +0x00
    s32 m_count;        // +0x04
    void RemoveAt(s32 index);
};
DECOMP_OFFSET_ASSERT(VectorD, m_data, 0x00);
DECOMP_OFFSET_ASSERT(VectorD, m_count, 0x04);

struct VectorE {
    s32* m_data;        // +0x00
    s32 m_count;        // +0x04
    void RemoveAt(s32 index);
};
DECOMP_OFFSET_ASSERT(VectorE, m_data, 0x00);
DECOMP_OFFSET_ASSERT(VectorE, m_count, 0x04);

// ---------------------------------------------------------------------------
// 32-bit key at +0xD0 compared (free function).
// ---------------------------------------------------------------------------
struct ThingD0 {
    u8 m_pad00[0xD0];   // +0x00..+0xCF
    u32 m_d0;           // +0xD0
};
DECOMP_OFFSET_ASSERT(ThingD0, m_d0, 0xD0);

bool LessD0(const ThingD0* a, const ThingD0* b);

// ---------------------------------------------------------------------------
// Three-word vector subtract at +0x04..+0x0C.
// ---------------------------------------------------------------------------
struct Vec3At4A {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_04;           // +0x04
    s32 m_08;           // +0x08
    s32 m_0c;           // +0x0C
    void Sub(const Vec3At4A* other);
};
DECOMP_OFFSET_ASSERT(Vec3At4A, m_04, 0x04);
DECOMP_OFFSET_ASSERT(Vec3At4A, m_08, 0x08);
DECOMP_OFFSET_ASSERT(Vec3At4A, m_0c, 0x0C);

// ---------------------------------------------------------------------------
// Vtable + tag + word initializers (tag at +0x06).
// ---------------------------------------------------------------------------
struct VtTagWordB {
    u32* m_vtbl;        // +0x00
    u16 m_pad04;        // +0x04
    u16 m_tag;          // +0x06
    s32 m_08;           // +0x08
    VtTagWordB* Init(s32 value);
};
DECOMP_OFFSET_ASSERT(VtTagWordB, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(VtTagWordB, m_tag, 0x06);
DECOMP_OFFSET_ASSERT(VtTagWordB, m_08, 0x08);

struct VtTagWordC {
    u32* m_vtbl;        // +0x00
    u16 m_pad04;        // +0x04
    u16 m_tag;          // +0x06
    s32 m_08;           // +0x08
    VtTagWordC* Init(s32 value);
};
DECOMP_OFFSET_ASSERT(VtTagWordC, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(VtTagWordC, m_tag, 0x06);
DECOMP_OFFSET_ASSERT(VtTagWordC, m_08, 0x08);

struct VtTagWordD {
    u32* m_vtbl;        // +0x00
    u16 m_pad04;        // +0x04
    u16 m_tag;          // +0x06
    s32 m_08;           // +0x08
    VtTagWordD* Init(s32 value);
};
DECOMP_OFFSET_ASSERT(VtTagWordD, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(VtTagWordD, m_tag, 0x06);
DECOMP_OFFSET_ASSERT(VtTagWordD, m_08, 0x08);

struct VtTagWordE {
    u32* m_vtbl;        // +0x00
    u16 m_pad04;        // +0x04
    u16 m_tag;          // +0x06
    s32 m_08;           // +0x08
    VtTagWordE* Init(s32 value);
};
DECOMP_OFFSET_ASSERT(VtTagWordE, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(VtTagWordE, m_tag, 0x06);
DECOMP_OFFSET_ASSERT(VtTagWordE, m_08, 0x08);

// Copies the byte at src+0x08 into +0x08 after installing the vtable.
struct VtTagCopyA {
    u32* m_vtbl;        // +0x00
    u16 m_pad04;        // +0x04
    u16 m_tag;          // +0x06
    s8 m_08;            // +0x08
    VtTagCopyA* Init(const VtTagCopyA* src);
};
DECOMP_OFFSET_ASSERT(VtTagCopyA, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(VtTagCopyA, m_tag, 0x06);
DECOMP_OFFSET_ASSERT(VtTagCopyA, m_08, 0x08);


// ---------------------------------------------------------------------------
// 32-byte block with a leading byte flag.
// ---------------------------------------------------------------------------
struct Entry32A {
    u8 m_00;            // +0x00
    u8 m_pad01[0x1F];   // +0x01..+0x1F
};
DECOMP_OFFSET_ASSERT(Entry32A, m_00, 0x00);

void ClearEntries(Entry32A* p, s32 n);

// ---------------------------------------------------------------------------
// 32-byte word block.
// ---------------------------------------------------------------------------
struct Block32 {
    s32 m_words[8];     // +0x00..+0x1F
};
DECOMP_OFFSET_ASSERT(Block32, m_words, 0x00);

void FillEntries(Block32* dst, s32 n, const Block32* src);

// ---------------------------------------------------------------------------
// Eight-word object with a member-wise copy constructor.
// ---------------------------------------------------------------------------
struct Quad16 {
    s32 m_words[4];     // +0x00..+0x0F
};
DECOMP_SIZE_ASSERT(Quad16, 0x10);

struct Copy32A {
    Quad16 m_lo;        // +0x00
    Quad16 m_hi;        // +0x10
    Copy32A(const Copy32A& src);
};
DECOMP_OFFSET_ASSERT(Copy32A, m_lo, 0x00);
DECOMP_OFFSET_ASSERT(Copy32A, m_hi, 0x10);

// ---------------------------------------------------------------------------
// Twelve-word block getters: out[0..7] from +0x20/+0x60, out[8..11] from
// +0x40/+0x80.
// ---------------------------------------------------------------------------
struct Block12A {
    u8 m_pad00[0x20];   // +0x00..+0x1F
    s32 m_20;           // +0x20
    s32 m_24;           // +0x24
    s32 m_28;           // +0x28
    s32 m_2c;           // +0x2C
    s32 m_30;           // +0x30
    s32 m_34;           // +0x34
    s32 m_38;           // +0x38
    s32 m_3c;           // +0x3C
    s32 m_40;           // +0x40
    s32 m_44;           // +0x44
    s32 m_48;           // +0x48
    s32 m_4c;           // +0x4C
    void Get(s32* out) const;
};
DECOMP_OFFSET_ASSERT(Block12A, m_20, 0x20);
DECOMP_OFFSET_ASSERT(Block12A, m_4c, 0x4C);

struct Block12B {
    u8 m_pad00[0x60];   // +0x00..+0x5F
    s32 m_60;           // +0x60
    s32 m_64;           // +0x64
    s32 m_68;           // +0x68
    s32 m_6c;           // +0x6C
    s32 m_70;           // +0x70
    s32 m_74;           // +0x74
    s32 m_78;           // +0x78
    s32 m_7c;           // +0x7C
    s32 m_80;           // +0x80
    s32 m_84;           // +0x84
    s32 m_88;           // +0x88
    s32 m_8c;           // +0x8C
    void Get(s32* out) const;
};
DECOMP_OFFSET_ASSERT(Block12B, m_60, 0x60);
DECOMP_OFFSET_ASSERT(Block12B, m_8c, 0x8C);

// ---------------------------------------------------------------------------
// Three-word key object compared field by field.
// ---------------------------------------------------------------------------
struct Key3A {
    s32 m_00;           // +0x00
    s32 m_04;           // +0x04
    s32 m_08;           // +0x08
    bool* Equals(bool* out, const Key3A* other) const;
};
DECOMP_OFFSET_ASSERT(Key3A, m_00, 0x00);
DECOMP_OFFSET_ASSERT(Key3A, m_04, 0x04);
DECOMP_OFFSET_ASSERT(Key3A, m_08, 0x08);

// ---------------------------------------------------------------------------
// Checked forward copy of 32-bit words (destination may be null).
// ---------------------------------------------------------------------------
void CopyChecked(s32* dst, s32 n, const s32* src);

// ---------------------------------------------------------------------------
// Per-element initialization through an array of pointers: for each element,
// take the pointee, advance 0x30 bytes, and set +0x00 = 1, +0x10 = 0.
// ---------------------------------------------------------------------------
struct ItemA {
    s32 m_00;           // +0x00
    u8 m_pad04[0x0C];   // +0x04..+0x0F
    s32 m_10;           // +0x10
};
DECOMP_OFFSET_ASSERT(ItemA, m_00, 0x00);
DECOMP_OFFSET_ASSERT(ItemA, m_10, 0x10);

void InitItems(ItemA** items, s32 n);

// ---------------------------------------------------------------------------
// 16-byte pool entries and the pool header that owns them.
// ---------------------------------------------------------------------------
struct Entry16 {
    s32 m_00;           // +0x00
    s32 m_04;           // +0x04
    u8 m_pad08[0x08];   // +0x08..+0x0F
};
DECOMP_OFFSET_ASSERT(Entry16, m_00, 0x00);
DECOMP_OFFSET_ASSERT(Entry16, m_04, 0x04);

struct PoolA {
    Entry16* m_data;    // +0x00
    u32 m_flags;        // +0x04
    s32 m_count;        // +0x08
    void Reset();
    void Init(Entry16* data, u32 size);
};
DECOMP_OFFSET_ASSERT(PoolA, m_data, 0x00);
DECOMP_OFFSET_ASSERT(PoolA, m_flags, 0x04);
DECOMP_OFFSET_ASSERT(PoolA, m_count, 0x08);

// ---------------------------------------------------------------------------
// Vtable + tag + two float fields.
// ---------------------------------------------------------------------------
struct VtFloatA {
    u32* m_vtbl;        // +0x00
    u16 m_pad04;        // +0x04
    u16 m_tag;          // +0x06
    float m_08;         // +0x08
    float m_0c;         // +0x0C
    VtFloatA* Init();
};
DECOMP_OFFSET_ASSERT(VtFloatA, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(VtFloatA, m_tag, 0x06);
DECOMP_OFFSET_ASSERT(VtFloatA, m_08, 0x08);
DECOMP_OFFSET_ASSERT(VtFloatA, m_0c, 0x0C);


// ---------------------------------------------------------------------------
// Four-float vector: accumulator multiply-add.
// ---------------------------------------------------------------------------
struct Vec4A {
    float m_x;          // +0x00
    float m_y;          // +0x04
    float m_z;          // +0x08
    float m_w;          // +0x0C
    void Madd(const Vec4A* a, const Vec4A* b);
};
DECOMP_OFFSET_ASSERT(Vec4A, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Vec4A, m_y, 0x04);
DECOMP_OFFSET_ASSERT(Vec4A, m_z, 0x08);
DECOMP_OFFSET_ASSERT(Vec4A, m_w, 0x0C);

}  // namespace exe_ac
