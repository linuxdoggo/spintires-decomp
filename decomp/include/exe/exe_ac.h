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
struct OwnerNodeA {
    s32** m_node;       // +0x00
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

// ---------------------------------------------------------------------------
// Trivial leaf families claimed by VA (identity not recoverable from the exe:
// no symbols, no RTTI). Method names carry the low 16 bits of the address.
// Each shape was verified against the retail bytes before claiming:
//   `ret`                 -> empty body
//   `mov eax, ecx`        -> return this
//   `mov eax, [ecx+off]`  -> read the 32-bit field at off
//   `lea eax, [ecx+off]`  -> address of the byte at off
//   `xor eax, eax`        -> return 0
//   `ret N`               -> empty body with N/4 cleaned arguments
// ---------------------------------------------------------------------------

// Empty bodies (`ret` only), one per address.
void Empty_5970(); void Empty_5a00(); void Empty_5ab0(); void Empty_5ad0(); void Empty_5ae0(); void Empty_a7c0(); void Empty_a920(); void Empty_aa40(); void Empty_aae0(); void Empty_aaf0(); void Empty_fae0(); void Empty_fb30(); void Empty_1170(); void Empty_11c0(); void Empty_8d70(); void Empty_8dc0(); void Empty_cc10(); void Empty_cc70(); void Empty_cca0(); void Empty_cd10(); void Empty_cd20(); void Empty_d810(); void Empty_d850(); void Empty_d880(); void Empty_dfa0(); void Empty_dfb0();

// `return this;` accessors (`mov eax, ecx; ret`).
struct SelfA {
    SelfA* Self_00a0();
    SelfA* Self_0c50();
    SelfA* Self_3020();
    SelfA* Self_a9f0();
    SelfA* Self_aa00();
    SelfA* Self_aa10();
    SelfA* Self_ef30();
    SelfA* Self_ef80();
    SelfA* Self_ef90();
    SelfA* Self_7a60();
    SelfA* Self_7a70();
    SelfA* Self_7ac0();
    SelfA* Self_7ad0();
    SelfA* Self_c5e0();
    SelfA* Self_fda0();
};

// `return this;` accessors with one cleaned argument (`ret 4`).
struct SelfArgA {
    SelfArgA* Self_cbe0(int arg);
    SelfArgA* Self_cd90(int arg);
    SelfArgA* Self_d7e0(int arg);
    SelfArgA* Self_d8b0(int arg);
    SelfArgA* Self_daa0(int arg);
    SelfArgA* Self_dab0(int arg);
    SelfArgA* Self_dac0(int arg);
    SelfArgA* Self_dad0(int arg);
    SelfArgA* Self_dfc0(int arg);
    SelfArgA* Self_e3f0(int arg);
};

// Read the 32-bit field at +0x00.
struct Word0A {
    s32 m_00;  // +0x00
    s32 Get_2f60() const;
    s32 Get_2f70() const;
    s32 Get_2f80() const;
    s32 Get_2f90() const;
    s32 Get_2fa0() const;
    s32 Get_59a0() const;
    s32 Get_5a30() const;
    s32 Get_9530() const;
    s32 Get_a8b0() const;
    s32 Get_a910() const;
    s32 Get_a970() const;
    s32 Get_a980() const;
    s32 Get_a9a0() const;
    s32 Get_a9b0() const;
    s32 Get_a9d0() const;
    s32 Get_a9e0() const;
    s32 Get_edb0() const;
    s32 Get_ef10() const;
    s32 Get_7a10() const;
    s32 Get_7a20() const;
    s32 Get_7a40() const;
    s32 Get_7a50() const;
    s32 Get_7aa0() const;
    s32 Get_7ab0() const;
    s32 Get_8c10() const;
    s32 Get_8ca0() const;
    s32 Get_cc50() const;
};
DECOMP_OFFSET_ASSERT(Word0A, m_00, 0x00);

// Read the unsigned byte at +0x00, widened to a 32-bit result.
struct Byte0A {
    u8 m_00;  // +0x00
    s32 Get_5900() const;
    s32 Get_5910() const;
    s32 Get_5920() const;
    s32 Get_5930() const;
    s32 Get_5940() const;
};
DECOMP_OFFSET_ASSERT(Byte0A, m_00, 0x00);

// Read the signed byte at +0x00.
struct SByte0A {
    s8 m_00;  // +0x00
    s8 Get_9550() const;
};
DECOMP_OFFSET_ASSERT(SByte0A, m_00, 0x00);

// Read the 16-bit field at +0x04, widened to a 32-bit result.
struct WordAt4B {
    u8 m_pad00[0x04];  // +0x00..+0x03
    u16 m_04;          // +0x04
    s32 Get_2fb0() const;
    s32 Get_6450() const;
    s32 Get_9e30() const;
};
DECOMP_OFFSET_ASSERT(WordAt4B, m_04, 0x04);

// Constant zero results.
int Zero_8390(); int Zero_9d60(); int Zero_a830();

// Constant zero results with one cleaned argument.
extern "C" int __stdcall ZeroA_4620(int); extern "C" int __stdcall ZeroA_4650(int); extern "C" int __stdcall ZeroA_8340(int); extern "C" int __stdcall ZeroA_8350(int); extern "C" int __stdcall ZeroA_86e0(int);

// Constant one results.
int One_30e0(); int One_8700();

// Return the first argument.
int Pass0_0090(int a); int Pass0_0c40(int a); int Pass0_fdf0(int a);

// Return the second argument.
int Pass1_df80(int a, int b); int Pass1_df90(int a, int b);

// Return the first argument (callee-cleaned).
extern "C" int __stdcall PassA_1e30(int a); extern "C" int __stdcall PassA_fd90(int a);

extern "C" void __stdcall Std_3af0(int, int, int, int, int, int);
extern "C" void __stdcall Std_8360(int);
extern "C" void __stdcall Std_8370(int, int, int, int, int);
extern "C" void __stdcall Std_8380(int, int, int, int, int, int);
extern "C" void __stdcall Std_83b0(int, int, int);
extern "C" void __stdcall Std_1140(int);
extern "C" void __stdcall Std_1150(int);
extern "C" void __stdcall Std_1160(int, int);
extern "C" void __stdcall Std_9e10(int);
extern "C" void __stdcall Std_9e60(int);
extern "C" void __stdcall Std_a850(int);
extern "C" void __stdcall Std_a860(int);
extern "C" void __stdcall Std_a870(int);
extern "C" void __stdcall Std_a880(int);
extern "C" void __stdcall Std_a890(int);
extern "C" void __stdcall Std_a8a0(int, int);
extern "C" void __stdcall Std_a8b0(int);
extern "C" void __stdcall Std_a8c0(int, int);
extern "C" void __stdcall Std_a8d0(int, int, int);
extern "C" void __stdcall Std_a8e0(int, int);
extern "C" void __stdcall Std_a8f0(int, int);
extern "C" void __stdcall Std_ab70(int, int);
extern "C" void __stdcall Std_ab80(int);
extern "C" void __stdcall Std_ab90(int);
extern "C" void __stdcall Std_e770(int);
// Read the 32-bit field at +0x04.
struct Read4 {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_value;       // +0x04
    s32 Get_5a20() const;
    s32 Get_63e0() const;
    s32 Get_63f0() const;
    s32 Get_6400() const;
    s32 Get_6410() const;
    s32 Get_6420() const;
    s32 Get_6430() const;
    s32 Get_6440() const;
    s32 Get_8c00() const;
    s32 Get_8c90() const;
    s32 Get_cc30() const;
    s32 Get_d830() const;
};
DECOMP_OFFSET_ASSERT(Read4, m_value, 0x04);

// Read the 32-bit field at +0x08.
struct Read8 {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_value;       // +0x08
    s32 Get_c4a0() const;
};
DECOMP_OFFSET_ASSERT(Read8, m_value, 0x08);

// Read the 32-bit field at +0x10.
struct Read10 {
    u8 m_pad00[0x10];  // +0x00..+0x0F
    s32 m_value;       // +0x10
    s32 Get_96d0() const;
};
DECOMP_OFFSET_ASSERT(Read10, m_value, 0x10);

// Read the 32-bit field at +0x18.
struct Read18 {
    u8 m_pad00[0x18];  // +0x00..+0x17
    s32 m_value;       // +0x18
    s32 Get_e760() const;
};
DECOMP_OFFSET_ASSERT(Read18, m_value, 0x18);

// Read the 32-bit field at +0x1C.
struct Read1C {
    u8 m_pad00[0x1C];  // +0x00..+0x1B
    s32 m_value;       // +0x1C
    s32 Get_d140() const;
    s32 Get_da20() const;
};
DECOMP_OFFSET_ASSERT(Read1C, m_value, 0x1C);

// Read the 32-bit field at +0x3C.
struct Read3C {
    u8 m_pad00[0x3C];  // +0x00..+0x3B
    s32 m_value;       // +0x3C
    s32 Get_8270() const;
};
DECOMP_OFFSET_ASSERT(Read3C, m_value, 0x3C);

// Address of the byte at +0x04.
struct Addr4 {
    u8 m_pad00[0x04];  // +0x00..+0x03
    u8 m_value;        // +0x04
    u8* Get_2270();
    u8* Get_22a0();
};
DECOMP_OFFSET_ASSERT(Addr4, m_value, 0x04);

// Address of the byte at +0x08.
struct Addr8 {
    u8 m_pad00[0x08];  // +0x00..+0x07
    u8 m_value;        // +0x08
    u8* Get_2190();
    u8* Get_23f0();
};
DECOMP_OFFSET_ASSERT(Addr8, m_value, 0x08);

// Address of the byte at +0x0C.
struct AddrC {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    u8 m_value;        // +0x0C
    u8* Get_2210();
    u8* Get_2240();
    u8* Get_2360();
    u8* Get_2480();
};
DECOMP_OFFSET_ASSERT(AddrC, m_value, 0x0C);

// Address of the byte at +0x10.
struct Addr10 {
    u8 m_pad00[0x10];  // +0x00..+0x0F
    u8 m_value;        // +0x10
    u8* Get_20f0();
    u8* Get_2180();
    u8* Get_22d0();
    u8* Get_2420();
    u8* Get_24b0();
    u8* Get_8840();
    u8* Get_eff0();
};
DECOMP_OFFSET_ASSERT(Addr10, m_value, 0x10);

// Address of the byte at +0x14.
struct Addr14 {
    u8 m_pad00[0x14];  // +0x00..+0x13
    u8 m_value;        // +0x14
    u8* Get_2300();
    u8* Get_2330();
    u8* Get_2390();
};
DECOMP_OFFSET_ASSERT(Addr14, m_value, 0x14);

// Address of the byte at +0x20.
struct Addr20 {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    u8 m_value;        // +0x20
    u8* Get_4670();
};
DECOMP_OFFSET_ASSERT(Addr20, m_value, 0x20);

// Address of the byte at +0x30.
struct Addr30 {
    u8 m_pad00[0x30];  // +0x00..+0x2F
    u8 m_value;        // +0x30
    u8* Get_21d0();
};
DECOMP_OFFSET_ASSERT(Addr30, m_value, 0x30);

// Address of the byte at +0x40.
struct Addr40 {
    u8 m_pad00[0x40];  // +0x00..+0x3F
    u8 m_value;        // +0x40
    u8* Get_2450();
};
DECOMP_OFFSET_ASSERT(Addr40, m_value, 0x40);

// Address of the byte at +0x44.
struct Addr44 {
    u8 m_pad00[0x44];  // +0x00..+0x43
    u8 m_value;        // +0x44
    u8* Get_8910();
    u8* Get_8920();
};
DECOMP_OFFSET_ASSERT(Addr44, m_value, 0x44);

// Address of the byte at +0x50.
struct Addr50 {
    u8 m_pad00[0x50];  // +0x00..+0x4F
    u8 m_value;        // +0x50
    u8* Get_23c0();
};
DECOMP_OFFSET_ASSERT(Addr50, m_value, 0x50);

// Address of the byte at +0x70.
struct Addr70 {
    u8 m_pad00[0x70];  // +0x00..+0x6F
    u8 m_value;        // +0x70
    u8* Get_21e0();
};
DECOMP_OFFSET_ASSERT(Addr70, m_value, 0x70);


// ---------------------------------------------------------------------------
// Field views and constant results, second stratum (same rules as above).
// ---------------------------------------------------------------------------

// Constant results (`mov eax, N; ret`).
int Const_00b0(); int Const_0130(); int Const_0c60(); int Const_0de0(); int Const_2910(); int Const_3030(); int Const_c600(); int Const_d240(); int Const_f090(); int Const_fdb0(); int Const_fe50();

// Vtable installers: store the address of a vtable global at +0x00.
struct VtSetA {
    u32* m_vtbl;  // +0x00
    void Init_7d90();
    void Init_83f0();
    void Init_8740();
    void Init_9920();
    void Init_1180();
    void Init_9a00();
    void Init_9bf0();
    void Init_9df0();
    void Init_9e00();
    void Init_cd60();
};
DECOMP_OFFSET_ASSERT(VtSetA, m_vtbl, 0x00);

// Float field at +0x0C.
struct FloatRead12 {
    u8 m_pad00[0xC];  // +0x00..+0x0B
    float m_value;    // +0x0C
    float Get_a810() const;
};
DECOMP_OFFSET_ASSERT(FloatRead12, m_value, 0x0C);

// Float field at +0x20.
struct FloatRead20 {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    float m_value;    // +0x20
    float Get_99a0() const;
};
DECOMP_OFFSET_ASSERT(FloatRead20, m_value, 0x20);

// Float field at +0xBC.
struct FloatReadBC {
    u8 m_pad00[0xBC];  // +0x00..+0xBB
    float m_value;    // +0xBC
    float Get_3050() const;
};
DECOMP_OFFSET_ASSERT(FloatReadBC, m_value, 0xBC);

// Float field at +0x150.
struct FloatRead150 {
    u8 m_pad00[0x150];  // +0x00..+0x14F
    float m_value;    // +0x150
    float Get_0c80() const;
};
DECOMP_OFFSET_ASSERT(FloatRead150, m_value, 0x150);

// Float field at +0x1AC.
struct FloatRead1AC {
    u8 m_pad00[0x1AC];  // +0x00..+0x1AB
    float m_value;    // +0x1AC
    float Get_9a20() const;
};
DECOMP_OFFSET_ASSERT(FloatRead1AC, m_value, 0x1AC);

// 32-bit field at +0x94.
struct WordAt94 {
    u8 m_pad00[0x94];  // +0x00..+0x93
    s32 m_value;      // +0x94
    s32 Get_a7d0() const;
};
DECOMP_OFFSET_ASSERT(WordAt94, m_value, 0x94);

// 32-bit field at +0xF0.
struct WordAtF0 {
    u8 m_pad00[0xF0];  // +0x00..+0xEF
    s32 m_value;      // +0xF0
    s32 Get_0d30() const;
};
DECOMP_OFFSET_ASSERT(WordAtF0, m_value, 0xF0);

// 32-bit field at +0xF4.
struct WordAtF4 {
    u8 m_pad00[0xF4];  // +0x00..+0xF3
    s32 m_value;      // +0xF4
    s32 Get_0db0() const;
};
DECOMP_OFFSET_ASSERT(WordAtF4, m_value, 0xF4);

// 32-bit field at +0xF8.
struct WordAtF8 {
    u8 m_pad00[0xF8];  // +0x00..+0xF7
    s32 m_value;      // +0xF8
    s32 Get_0d90() const;
};
DECOMP_OFFSET_ASSERT(WordAtF8, m_value, 0xF8);

// Store 1 into the byte pointed to by the argument (callee-cleaned).
extern "C" void __stdcall StoreOne_2fd0(u8* p); extern "C" void __stdcall StoreOne_d130(u8* p); extern "C" void __stdcall StoreOne_da10(u8* p);


// ---------------------------------------------------------------------------
// Tail-dispatch forwarders: scale the stack argument, then jump through the
// function pointer at +0x10 of the object held at +0x00.
// ---------------------------------------------------------------------------
struct DispatchTarget {
    u8 m_pad00[0x10];   // +0x00..+0x0F
    void (__stdcall* m_fn)(s32, s32);  // +0x10
};
DECOMP_OFFSET_ASSERT(DispatchTarget, m_fn, 0x10);

#define EXE_AC_DISPATCH(NAME)                             \
    struct NAME {                                        \
        DispatchTarget* m_target;  /* +0x00 */            \
        void Dispatch(s32 a, s32 b);                      \
    };                                                   \
    DECOMP_OFFSET_ASSERT(NAME, m_target, 0x00)

EXE_AC_DISPATCH(DispatchA);
EXE_AC_DISPATCH(DispatchB);
EXE_AC_DISPATCH(DispatchC);

#undef EXE_AC_DISPATCH

// ---------------------------------------------------------------------------
// Null-checked virtual dispatch: if the object pointer is non-null, call the
// first virtual slot with the constant argument 1.
// ---------------------------------------------------------------------------
struct CallObj {
    void (__stdcall* m_fn)(s32);  // +0x00
};
DECOMP_OFFSET_ASSERT(CallObj, m_fn, 0x00);

struct CallHolder {
    CallObj* m_obj;     // +0x00
};
DECOMP_OFFSET_ASSERT(CallHolder, m_obj, 0x00);

void __fastcall NotifyA(CallHolder* holder);
void __fastcall NotifyB(CallHolder* holder);

// ---------------------------------------------------------------------------
// Tail-jump forwarders to functions owned by other units.
// ---------------------------------------------------------------------------
extern "C" void Fn595340();  // SpinTires.exe 0x00595340
extern "C" void Fn5953e0();  // SpinTires.exe 0x005953E0
extern "C" void Fn595590();  // SpinTires.exe 0x00595590

void Thunk_4870();
void Thunk_4880();
void Thunk_5a70();

// ---------------------------------------------------------------------------
// Fluent byte stores: write the byte at +0x00 and return the object.
// ---------------------------------------------------------------------------
struct FluentByteC {
    s8 m_00;  // +0x00
    FluentByteC* Set_5c90();
    FluentByteC* Set_ed00();
    FluentByteC* Set_ed10();
    FluentByteC* Set_2960();
    FluentByteC* Set_f000();
};
DECOMP_OFFSET_ASSERT(FluentByteC, m_00, 0x00);

// Address of the byte at +0x90.
struct Addr90 {
    u8 m_pad00[0x90];  // +0x00..+0x8F
    u8 m_value;        // +0x90
    u8* Get_21c0();
};
DECOMP_OFFSET_ASSERT(Addr90, m_value, 0x90);

// Byte field at +0x14B: the getter halves it, the setter stores 1 << bit.
struct ByteField14B {
    u8 m_pad00[0x14B];  // +0x00..+0x14A
    u8 m_value;         // +0x14B
    s32 Get_0cb0() const;
    ByteField14B* Set_0c90(s32 bit);
};
DECOMP_OFFSET_ASSERT(ByteField14B, m_value, 0x14B);

// Byte field at +0xB7: same getter/setter pair.
struct ByteFieldB7 {
    u8 m_pad00[0xB7];  // +0x00..+0xB6
    u8 m_value;        // +0xB7
    s32 Get_3080() const;
    ByteFieldB7* Set_3060(s32 bit);
};
DECOMP_OFFSET_ASSERT(ByteFieldB7, m_value, 0xB7);

// Store zero through the first argument (callee-cleaned, three arguments).
extern "C" void __stdcall StoreZero_883a0(u8* p, int, int);

// Constant zero with two cleaned arguments.
extern "C" int __stdcall ZeroB_9e780(int, int);

// Float setters at fixed offsets.
struct FloatSet150 {
    u8 m_pad00[0x150];  // +0x00..+0x14F
    float m_150;        // +0x150
    void Set(float value);
};
DECOMP_OFFSET_ASSERT(FloatSet150, m_150, 0x150);

struct FloatSetBC {
    u8 m_pad00[0xBC];  // +0x00..+0xBB
    float m_bc;        // +0xBC
    void Set(float value);
};
DECOMP_OFFSET_ASSERT(FloatSetBC, m_bc, 0xBC);

// Float out-parameter getters at fixed offsets (return 0).
struct FloatOut154 {
    u8 m_pad00[0x154];  // +0x00..+0x153
    float m_154;        // +0x154
    s32 Get(float* out) const;
};
DECOMP_OFFSET_ASSERT(FloatOut154, m_154, 0x154);

struct FloatOutC0 {
    u8 m_pad00[0xC0];  // +0x00..+0xBF
    float m_c0;        // +0xC0
    s32 Get(float* out) const;
};
DECOMP_OFFSET_ASSERT(FloatOutC0, m_c0, 0xC0);

// Two-word initializers: write a tag at +0x04 then a value at +0x00.
struct InitPairA {
    s32 m_00;  // +0x00
    s32 m_04;  // +0x04
};
DECOMP_OFFSET_ASSERT(InitPairA, m_00, 0x00);
DECOMP_OFFSET_ASSERT(InitPairA, m_04, 0x04);

extern "C" void __stdcall InitPair_0110(int, InitPairA* p);
extern "C" void __stdcall InitPair_0ce0(int, InitPairA* p);
extern "C" void __stdcall InitPair_f0c0(int, InitPairA* p);
extern "C" void __stdcall InitPair_fe30(int, InitPairA* p);

// 16-bit field at +0x20.
struct WordAt20A {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    u16 m_20;          // +0x20
    s32 Get_8a7e0() const;
};
DECOMP_OFFSET_ASSERT(WordAt20A, m_20, 0x20);


// Swap through two pointers.
void Swap_5a80(s32* a, s32* b);
void Swap_a930(s32* a, s32* b);
void Swap_2fd0(s32* a, s32* b);
void Swap_2ff0(s32* a, s32* b);

// Square root wrappers (x87, via the CRT helper).
float Sqrt_0140(float x);
float Sqrt_0e20(float x);
float Sqrt_2870(float x);
float Sqrt_3120(float x);
float Sqrt_88f0(float x);
float Sqrt_3050(float x);
float Sqrt_d200(float x);
float Sqrt_f010(float x);
float Sqrt_fe60(float x);

// Reciprocal square root wrappers.
float InvSqrt_0160(float x);
float InvSqrt_0e40(float x);
float InvSqrt_2890(float x);
float InvSqrt_3140(float x);
float InvSqrt_d220(float x);
float InvSqrt_f030(float x);
float InvSqrt_fe80(float x);


// Multiply, then take the square root.
float MulSqrt_9580(float a, float b);
float MulSqrt_95a0(float a, float b);

// ---------------------------------------------------------------------------
// Second-pass families: TLS dispatch, 12-float zeroing, 3-word swap.
// ---------------------------------------------------------------------------

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" unsigned long g_AcTlsIndex;   // SpinTires.exe 0x00cba834

struct AcTlsArg {
    u8 m_pad00[0x04];  // +0x00..+0x03
    u16 m_04;          // +0x04
    u8 m_pad06[0x02];  // +0x06..+0x07
};
DECOMP_OFFSET_ASSERT(AcTlsArg, m_04, 0x04);

struct AcTlsVfn {
    virtual void S0();
    virtual void S1();
    virtual void Release(AcTlsArg* arg, u16 tag);  // vtable slot +0x08
};

struct AcTlsThread {
    u8 m_pad00[0x2c];  // +0x00..+0x2B
    AcTlsVfn* m_2c;  // +0x2C
};
DECOMP_OFFSET_ASSERT(AcTlsThread, m_2c, 0x2c);

// Touch / TLS-release family shares the AcTlsThread TLS view.

struct AcVec12 {
    float m_00, m_04, m_08, m_0c;
    float m_10, m_14, m_18, m_1c;
    float m_20, m_24, m_28, m_2c;
};
DECOMP_SIZE_ASSERT(AcVec12, 0x30);

extern "C" int __cdecl FUN_005973d0(void* alloc, void* vec, int cap, int elemSize);

// ---------------------------------------------------------------------------
// 0x00b0-record initializer: copies the 12-word default table twice into the
// object, zeroes two 4-float runs and sets two floats to 1.0.
// ---------------------------------------------------------------------------

extern "C" u32 g_AcInit351Values[12];  // SpinTires.exe 0x00bed100

struct AcInit351 {
    u32 m_00;            // +0x00 = 0x00c02e64
    u8 m_pad04[2];       // +0x04..+0x05
    u16 m_06;            // +0x06 = 1
    u32 m_08;            // +0x08 = 0
    u8 m_pad0c[4];       // +0x0c..+0x0f
    u16 m_10;            // +0x10 = 2
    u8 m_pad12[0x0e];    // +0x12..+0x1f
    u32 m_20[12];        // +0x20..+0x4c
    float m_50[4];       // +0x50..+0x5c
    u32 m_60[12];        // +0x60..+0x8c
    float m_90[4];       // +0x90..+0x9c
    u16 m_a0;            // +0xa0 = 0x16
    float m_a4;          // +0xa4 = 1.0
    float m_a8;          // +0xa8 = 1.0
    u8 m_ac;             // +0xac = 0
    u8 m_ad;             // +0xad = 8
    u8 m_ae;             // +0xae = 0x10
    u8 m_af;             // +0xaf = 0x18
    AcInit351* Init();
};
DECOMP_OFFSET_ASSERT(AcInit351, m_06, 0x06);
DECOMP_OFFSET_ASSERT(AcInit351, m_10, 0x10);
DECOMP_OFFSET_ASSERT(AcInit351, m_20, 0x20);
DECOMP_OFFSET_ASSERT(AcInit351, m_50, 0x50);
DECOMP_OFFSET_ASSERT(AcInit351, m_60, 0x60);
DECOMP_OFFSET_ASSERT(AcInit351, m_90, 0x90);
DECOMP_OFFSET_ASSERT(AcInit351, m_a0, 0xa0);
DECOMP_OFFSET_ASSERT(AcInit351, m_a4, 0xa4);
DECOMP_OFFSET_ASSERT(AcInit351, m_ac, 0xac);
DECOMP_SIZE_ASSERT(AcInit351, 0xb0);

}  // namespace exe_ac
