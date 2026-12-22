#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x007a0000..0x007bffff leaf helpers (unit exe/ad).
//
// Anonymous whole-program-optimized helpers reconstructed by shape. Struct
// names are family names; each type covers exactly one function (or a small
// family of identical ones) and only the fields the code touches are
// modelled, with the verified offsets asserted below.
// ---------------------------------------------------------------------------

namespace exe_ad {

// ---------------------------------------------------------------------------
// Flag getters: (dword at +0x08) & 0x3fffffff.
// ---------------------------------------------------------------------------
struct FlagsA {
    u8 m_pad00[0x08];
    u32 m_08;
    s32 get() const;
};
DECOMP_OFFSET_ASSERT(FlagsA, m_08, 0x08);

struct FlagsB {
    u8 m_pad00[0x08];
    u32 m_08;
    s32 get() const;
};
DECOMP_OFFSET_ASSERT(FlagsB, m_08, 0x08);

struct FlagsC {
    u8 m_pad00[0x08];
    u32 m_08;
    s32 get() const;
};
DECOMP_OFFSET_ASSERT(FlagsC, m_08, 0x08);

struct FlagsD {
    u8 m_pad00[0x08];
    u32 m_08;
    s32 get() const;
};
DECOMP_OFFSET_ASSERT(FlagsD, m_08, 0x08);

struct FlagsE {
    u8 m_pad00[0x08];
    u32 m_08;
    s32 get() const;
};
DECOMP_OFFSET_ASSERT(FlagsE, m_08, 0x08);

struct FlagsF {
    u8 m_pad00[0x08];
    u32 m_08;
    s32 get() const;
};
DECOMP_OFFSET_ASSERT(FlagsF, m_08, 0x08);

// ---------------------------------------------------------------------------
// Clear family: store 0 into the dword at +0x04.
// ---------------------------------------------------------------------------
struct Clear4A {
    u8 m_pad00[0x04];
    s32 m_04;
    void clear();
};
DECOMP_OFFSET_ASSERT(Clear4A, m_04, 0x04);

struct Clear4B {
    u8 m_pad00[0x04];
    s32 m_04;
    void clear();
};
DECOMP_OFFSET_ASSERT(Clear4B, m_04, 0x04);

struct Clear4C {
    u8 m_pad00[0x04];
    s32 m_04;
    void clear();
};
DECOMP_OFFSET_ASSERT(Clear4C, m_04, 0x04);

struct Clear4D {
    u8 m_pad00[0x04];
    s32 m_04;
    void clear();
};
DECOMP_OFFSET_ASSERT(Clear4D, m_04, 0x04);

struct Clear4E {
    u8 m_pad00[0x04];
    s32 m_04;
    void clear();
};
DECOMP_OFFSET_ASSERT(Clear4E, m_04, 0x04);

struct Clear4F {
    u8 m_pad00[0x04];
    s32 m_04;
    void clear();
};
DECOMP_OFFSET_ASSERT(Clear4F, m_04, 0x04);

// ---------------------------------------------------------------------------
// Empty range: { 0, 0, 0x80000000 } (count-and-flags dword at +0x08), the
// initializer returns the object.
// ---------------------------------------------------------------------------
struct RangeA {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    RangeA* init();
};
DECOMP_OFFSET_ASSERT(RangeA, m_00, 0x00);
DECOMP_OFFSET_ASSERT(RangeA, m_04, 0x04);
DECOMP_OFFSET_ASSERT(RangeA, m_08, 0x08);

struct RangeB {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    RangeB* init();
};
DECOMP_OFFSET_ASSERT(RangeB, m_00, 0x00);
DECOMP_OFFSET_ASSERT(RangeB, m_04, 0x04);
DECOMP_OFFSET_ASSERT(RangeB, m_08, 0x08);

struct RangeC {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    RangeC* init();
};
DECOMP_OFFSET_ASSERT(RangeC, m_00, 0x00);
DECOMP_OFFSET_ASSERT(RangeC, m_04, 0x04);
DECOMP_OFFSET_ASSERT(RangeC, m_08, 0x08);

struct RangeD {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    RangeD* init();
};
DECOMP_OFFSET_ASSERT(RangeD, m_00, 0x00);
DECOMP_OFFSET_ASSERT(RangeD, m_04, 0x04);
DECOMP_OFFSET_ASSERT(RangeD, m_08, 0x08);

struct RangeE {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    RangeE* init();
};
DECOMP_OFFSET_ASSERT(RangeE, m_00, 0x00);
DECOMP_OFFSET_ASSERT(RangeE, m_04, 0x04);
DECOMP_OFFSET_ASSERT(RangeE, m_08, 0x08);

struct RangeF {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    RangeF* init();
};
DECOMP_OFFSET_ASSERT(RangeF, m_00, 0x00);
DECOMP_OFFSET_ASSERT(RangeF, m_04, 0x04);
DECOMP_OFFSET_ASSERT(RangeF, m_08, 0x08);

struct RangeG {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    RangeG* init();
};
DECOMP_OFFSET_ASSERT(RangeG, m_00, 0x00);
DECOMP_OFFSET_ASSERT(RangeG, m_04, 0x04);
DECOMP_OFFSET_ASSERT(RangeG, m_08, 0x08);

// ---------------------------------------------------------------------------
// Int setters: store the argument into the dword at +0x00.
// ---------------------------------------------------------------------------
struct SetIntA {
    s32 m_00;
    void set(s32 value);
};
DECOMP_OFFSET_ASSERT(SetIntA, m_00, 0x00);

struct SetIntB {
    s32 m_00;
    void set(s32 value);
};
DECOMP_OFFSET_ASSERT(SetIntB, m_00, 0x00);

struct SetIntC {
    s32 m_00;
    void set(s32 value);
};
DECOMP_OFFSET_ASSERT(SetIntC, m_00, 0x00);

// ---------------------------------------------------------------------------
// Byte setters: store the argument into the byte at +0x00.
// ---------------------------------------------------------------------------
struct SetByteA {
    s8 m_00;
    void set(s8 value);
};
DECOMP_OFFSET_ASSERT(SetByteA, m_00, 0x00);

struct SetByteB {
    s8 m_00;
    void set(s8 value);
};
DECOMP_OFFSET_ASSERT(SetByteB, m_00, 0x00);

struct SetByteC {
    s8 m_00;
    void set(s8 value);
};
DECOMP_OFFSET_ASSERT(SetByteC, m_00, 0x00);

// ---------------------------------------------------------------------------
// Byte setters that return the object.
// ---------------------------------------------------------------------------
struct ThisByteA {
    u8 m_00;
    ThisByteA* set(u8 value);
};
DECOMP_OFFSET_ASSERT(ThisByteA, m_00, 0x00);

struct ThisByteB {
    u8 m_00;
    ThisByteB* set(u8 value);
};
DECOMP_OFFSET_ASSERT(ThisByteB, m_00, 0x00);

struct ThisByteC {
    u8 m_00;
    ThisByteC* set(u8 value);
};
DECOMP_OFFSET_ASSERT(ThisByteC, m_00, 0x00);

struct ThisByteD {
    u8 m_00;
    ThisByteD* set(u8 value);
};
DECOMP_OFFSET_ASSERT(ThisByteD, m_00, 0x00);

// ---------------------------------------------------------------------------
// Byte comparison written through an out pointer; the pointer is returned.
// ---------------------------------------------------------------------------
struct EqByteA {
    u8 m_00;
    bool* eq(bool* out, u8 value) const;
};
DECOMP_OFFSET_ASSERT(EqByteA, m_00, 0x00);

struct NeByteA {
    u8 m_00;
    bool* ne(bool* out, u8 value) const;
};
DECOMP_OFFSET_ASSERT(NeByteA, m_00, 0x00);

struct NeByteB {
    u8 m_00;
    bool* ne(bool* out, u8 value) const;
};
DECOMP_OFFSET_ASSERT(NeByteB, m_00, 0x00);

// ---------------------------------------------------------------------------
// Three-dword tagged setters: { a, b, c | 0x80000000 }, returns the object.
// ---------------------------------------------------------------------------
struct TripleA {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    TripleA* set(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(TripleA, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TripleA, m_04, 0x04);
DECOMP_OFFSET_ASSERT(TripleA, m_08, 0x08);

struct TripleB {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    TripleB* set(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(TripleB, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TripleB, m_04, 0x04);
DECOMP_OFFSET_ASSERT(TripleB, m_08, 0x08);

struct TripleC {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    TripleC* set(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(TripleC, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TripleC, m_04, 0x04);
DECOMP_OFFSET_ASSERT(TripleC, m_08, 0x08);

struct TripleD {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    TripleD* set(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(TripleD, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TripleD, m_04, 0x04);
DECOMP_OFFSET_ASSERT(TripleD, m_08, 0x08);

struct TripleE {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    TripleE* set(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(TripleE, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TripleE, m_04, 0x04);
DECOMP_OFFSET_ASSERT(TripleE, m_08, 0x08);

struct TripleF {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    TripleF* set(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(TripleF, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TripleF, m_04, 0x04);
DECOMP_OFFSET_ASSERT(TripleF, m_08, 0x08);


// ---------------------------------------------------------------------------
// Word-tag initializers: short tags at fixed offsets, returns the object.
// ---------------------------------------------------------------------------
struct TagA {
    u16 m_00;
    u8 m_pad02[0x8e];
    u16 m_90;
    TagA* init();
};
DECOMP_OFFSET_ASSERT(TagA, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TagA, m_90, 0x90);

struct TagB {
    u16 m_00;
    TagB* init();
};
DECOMP_OFFSET_ASSERT(TagB, m_00, 0x00);

struct TagC {
    u16 m_00;
    u8 m_pad02[0x8e];
    u16 m_90;
    TagC* init();
};
DECOMP_OFFSET_ASSERT(TagC, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TagC, m_90, 0x90);

struct TagD {
    u16 m_00;
    TagD* init();
};
DECOMP_OFFSET_ASSERT(TagD, m_00, 0x00);

struct TagE {
    u16 m_00;
    u8 m_pad02[0x2e];
    u16 m_30;
    TagE* init();
};
DECOMP_OFFSET_ASSERT(TagE, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TagE, m_30, 0x30);

struct TagF {
    u16 m_00;
    u8 m_pad02[0x6e];
    u16 m_70;
    TagF* init();
};
DECOMP_OFFSET_ASSERT(TagF, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TagF, m_70, 0x70);

struct TagG {
    u16 m_00;
    u8 m_pad02[0x6e];
    u16 m_70;
    u8 m_72;
    u8 m_pad73[0x0d];
    u16 m_80;
    TagG* init();
};
DECOMP_OFFSET_ASSERT(TagG, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TagG, m_70, 0x70);
DECOMP_OFFSET_ASSERT(TagG, m_72, 0x72);
DECOMP_OFFSET_ASSERT(TagG, m_80, 0x80);

struct TagH {
    u16 m_00;
    TagH* init();
};
DECOMP_OFFSET_ASSERT(TagH, m_00, 0x00);

struct TagI {
    u16 m_00;
    u8 m_pad02[0x2e];
    u16 m_30;
    TagI* init();
};
DECOMP_OFFSET_ASSERT(TagI, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TagI, m_30, 0x30);

struct TagL {
    u16 m_00;
    u8 m_pad02[0x0e];
    u16 m_10;
    TagL* init();
};
DECOMP_OFFSET_ASSERT(TagL, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TagL, m_10, 0x10);

struct TagM {
    u16 m_00;
    u8 m_pad02[0x0e];
    u16 m_10;
    TagM* init();
};
DECOMP_OFFSET_ASSERT(TagM, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TagM, m_10, 0x10);

struct TagN {
    u16 m_00;
    u8 m_pad02[0x0e];
    u16 m_10;
    TagN* init();
};
DECOMP_OFFSET_ASSERT(TagN, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TagN, m_10, 0x10);

struct TagO {
    u16 m_00;
    u8 m_pad02[0x0e];
    u16 m_10;
    TagO* init();
};
DECOMP_OFFSET_ASSERT(TagO, m_00, 0x00);
DECOMP_OFFSET_ASSERT(TagO, m_10, 0x10);

// ---------------------------------------------------------------------------
// Byte / float field setters.
// ---------------------------------------------------------------------------
struct ByteSetC {
    u8 m_pad00[0x0c];
    s8 m_0c;
    void set(s8 value);
};
DECOMP_OFFSET_ASSERT(ByteSetC, m_0c, 0x0c);

struct FloatSetA {
    u8 m_pad00[0x08];
    float m_08;
    void set(float value);
};
DECOMP_OFFSET_ASSERT(FloatSetA, m_08, 0x08);

struct FloatSetB {
    float m_00;
    float m_04;
    float m_08;
    float m_0c;
    void set(const float* src);
};
DECOMP_OFFSET_ASSERT(FloatSetB, m_0c, 0x0c);

struct FloatCalc {
    u8 m_pad00[0x0c];
    float m_0c;
    u8 m_pad10[0x0c];
    float m_1c;
    float calc(float value) const;
};
DECOMP_OFFSET_ASSERT(FloatCalc, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(FloatCalc, m_1c, 0x1c);

struct V4Set {
    u8 m_pad00[0x70];
    s32 m_70[4];
    void set(const s32* src);
};
DECOMP_OFFSET_ASSERT(V4Set, m_70, 0x70);

// ---------------------------------------------------------------------------
// Element-size-templated 8/4/16/80/64-byte accessors over a base pointer at
// +0x00, plus end/last helpers over (base, count) pairs.
// ---------------------------------------------------------------------------
struct T4 { s32 v[1]; };
struct T8 { s32 v[2]; };
struct T16 { s32 v[4]; };
struct T48 { s32 v[12]; };
struct T64 { s32 v[16]; };
struct T80 { s32 v[20]; };

struct GetAt8A {
    T8* m_base;
    T8* getAt(s32 index);
};
DECOMP_OFFSET_ASSERT(GetAt8A, m_base, 0x00);

struct GetAt8B {
    T8* m_base;
    T8* getAt(s32 index);
};
DECOMP_OFFSET_ASSERT(GetAt8B, m_base, 0x00);

struct GetAt4A {
    T4* m_base;
    T4* getAt(s32 index);
};
DECOMP_OFFSET_ASSERT(GetAt4A, m_base, 0x00);

struct GetAt4B {
    T4* m_base;
    T4* getAt(s32 index);
};
DECOMP_OFFSET_ASSERT(GetAt4B, m_base, 0x00);

struct End8 {
    T8* m_base;
    s32 m_count;
    T8* end();
};
DECOMP_OFFSET_ASSERT(End8, m_base, 0x00);
DECOMP_OFFSET_ASSERT(End8, m_count, 0x04);

struct GetAt16 {
    T16* m_base;
    T16* getAt(s32 index);
};
DECOMP_OFFSET_ASSERT(GetAt16, m_base, 0x00);

struct GetAt80 {
    T80* m_base;
    T80* getAt(s32 index);
};
DECOMP_OFFSET_ASSERT(GetAt80, m_base, 0x00);

struct GetAt64 {
    T64* m_base;
    T64* getAt(s32 index);
};
DECOMP_OFFSET_ASSERT(GetAt64, m_base, 0x00);

struct End48 {
    T48* m_base;
    u16 m_count;
    T48* end();
};
DECOMP_OFFSET_ASSERT(End48, m_base, 0x00);
DECOMP_OFFSET_ASSERT(End48, m_count, 0x04);

struct Last48 {
    T48* m_base;
    u16 m_count;
    T48* last();
};
DECOMP_OFFSET_ASSERT(Last48, m_base, 0x00);
DECOMP_OFFSET_ASSERT(Last48, m_count, 0x04);

struct Last4 {
    s32* m_base;
    s32 m_count;
    s32* last();
};
DECOMP_OFFSET_ASSERT(Last4, m_base, 0x00);
DECOMP_OFFSET_ASSERT(Last4, m_count, 0x04);

// ---------------------------------------------------------------------------
// Indexed element read: m_data[2 - m_index1a].
// ---------------------------------------------------------------------------
struct Indexed4 {
    s32 m_data[6];
    u8 m_pad18[0x02];
    u8 m_index1a;
    s32 get();
};
DECOMP_OFFSET_ASSERT(Indexed4, m_pad18, 0x18);
DECOMP_OFFSET_ASSERT(Indexed4, m_index1a, 0x1a);

// ---------------------------------------------------------------------------
// Word clears / subtractions.
// ---------------------------------------------------------------------------
struct WordClear {
    u8 m_pad00[0x14];
    u16 m_14;
    u16 m_16;
    u16 m_18;
    void clear();
};
DECOMP_OFFSET_ASSERT(WordClear, m_14, 0x14);
DECOMP_OFFSET_ASSERT(WordClear, m_16, 0x16);
DECOMP_OFFSET_ASSERT(WordClear, m_18, 0x18);

struct Sub4A {
    u8 m_pad00[0x04];
    s32 m_04;
    void sub(s32 value);
};
DECOMP_OFFSET_ASSERT(Sub4A, m_04, 0x04);

struct Sub4B {
    u8 m_pad00[0x04];
    s32 m_04;
    void sub(s32 value);
};
DECOMP_OFFSET_ASSERT(Sub4B, m_04, 0x04);

struct SubWord4 {
    u8 m_pad00[0x04];
    u16 m_04;
    void sub(u16 value);
};
DECOMP_OFFSET_ASSERT(SubWord4, m_04, 0x04);

// ---------------------------------------------------------------------------
// Signed-short indexed read from a table at +0x14.
// ---------------------------------------------------------------------------
struct Table14 {
    u8 m_pad00[0x14];
    s32 m_table[4];
    s32 get(s16 index) const;
};
DECOMP_OFFSET_ASSERT(Table14, m_table, 0x14);

// ---------------------------------------------------------------------------
// Self-relative offset setters.
// ---------------------------------------------------------------------------
struct OffsetA {
    s32 m_00;
    void set(s32 value);
};
DECOMP_OFFSET_ASSERT(OffsetA, m_00, 0x00);

struct OffsetC {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    OffsetC* init(s32 base, s32 size);
};
DECOMP_OFFSET_ASSERT(OffsetC, m_00, 0x00);
DECOMP_OFFSET_ASSERT(OffsetC, m_04, 0x04);
DECOMP_OFFSET_ASSERT(OffsetC, m_08, 0x08);

struct OffsetD {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    void init(s32 base, s32 size);
};
DECOMP_OFFSET_ASSERT(OffsetD, m_00, 0x00);
DECOMP_OFFSET_ASSERT(OffsetD, m_04, 0x04);
DECOMP_OFFSET_ASSERT(OffsetD, m_08, 0x08);

struct SetInt4 {
    u8 m_pad00[0x04];
    s32 m_04;
    void set(s32 value);
};
DECOMP_OFFSET_ASSERT(SetInt4, m_04, 0x04);

// ---------------------------------------------------------------------------
// 16-byte element bump allocator.
// ---------------------------------------------------------------------------
struct Bump16 {
    T16* m_base;
    s32 m_count;
    T16* alloc(s32 n);
};
DECOMP_OFFSET_ASSERT(Bump16, m_base, 0x00);
DECOMP_OFFSET_ASSERT(Bump16, m_count, 0x04);

// ---------------------------------------------------------------------------
// Multi-field zeroing initializers (return the object).
// ---------------------------------------------------------------------------
struct Zero4A {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    s32 m_0c;
    Zero4A* init();
};
DECOMP_OFFSET_ASSERT(Zero4A, m_0c, 0x0c);

struct Zero4B {
    s32 m_00;
    u16 m_04;
    Zero4B* init();
};
DECOMP_OFFSET_ASSERT(Zero4B, m_04, 0x04);

struct Zero2A {
    s32 m_00;
    u8 m_pad04[0x08];
    s32 m_0c;
    Zero2A* init();
};
DECOMP_OFFSET_ASSERT(Zero2A, m_0c, 0x0c);

struct Zero2B {
    s32 m_00;
    u8 m_pad04[0x08];
    s32 m_0c;
    Zero2B* init();
};
DECOMP_OFFSET_ASSERT(Zero2B, m_0c, 0x0c);

struct Zero2C {
    s32 m_00;
    s32 m_04;
    Zero2C* init();
};
DECOMP_OFFSET_ASSERT(Zero2C, m_04, 0x04);

struct Zero2D {
    s32 m_00;
    s32 m_04;
    Zero2D* init();
};
DECOMP_OFFSET_ASSERT(Zero2D, m_04, 0x04);

struct ZeroBigA {
    s32 m_00;
    u8 m_pad04[0x18];
    u8 m_1c;
    u16 m_1e;
    s32 m_20;
    ZeroBigA* init();
};
DECOMP_OFFSET_ASSERT(ZeroBigA, m_1c, 0x1c);
DECOMP_OFFSET_ASSERT(ZeroBigA, m_1e, 0x1e);
DECOMP_OFFSET_ASSERT(ZeroBigA, m_20, 0x20);

struct ZeroBigB {
    s32 m_00;
    u8 m_pad04[0x0c];
    s32 m_10;
    s32 m_14;
    ZeroBigB* init();
};
DECOMP_OFFSET_ASSERT(ZeroBigB, m_10, 0x10);
DECOMP_OFFSET_ASSERT(ZeroBigB, m_14, 0x14);

struct SetFieldsA {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    SetFieldsA* init();
};
DECOMP_OFFSET_ASSERT(SetFieldsA, m_08, 0x08);

// ---------------------------------------------------------------------------
// Float-tagged object initializer: two float constants and two short tags.
// ---------------------------------------------------------------------------
struct FloatTag {
    u16 m_00;
    u8 m_pad02[0x0e];
    u16 m_10;
    u8 m_pad12[0x0e];
    float m_20;
    float m_24;
    FloatTag* init();
};
DECOMP_OFFSET_ASSERT(FloatTag, m_10, 0x10);
DECOMP_OFFSET_ASSERT(FloatTag, m_20, 0x20);
DECOMP_OFFSET_ASSERT(FloatTag, m_24, 0x24);

// ---------------------------------------------------------------------------
// Wide field-wise copy: words at 0/4/6, byte at 2, dwords 0x10..0x48.
// ---------------------------------------------------------------------------
struct Copy4C {
    u16 m_00;
    u8 m_02;
    u8 m_pad03;
    u16 m_04;
    u16 m_06;
    u32 m_pad08[2];
    s32 m_10;
    s32 m_14;
    s32 m_18;
    s32 m_1c;
    s32 m_20;
    s32 m_24;
    s32 m_28;
    s32 m_2c;
    s32 m_30;
    s32 m_34;
    s32 m_38;
    s32 m_3c;
    s32 m_40;
    s32 m_44;
    s32 m_48;
    Copy4C* assign(const Copy4C* src);
};
DECOMP_OFFSET_ASSERT(Copy4C, m_04, 0x04);
DECOMP_OFFSET_ASSERT(Copy4C, m_06, 0x06);
DECOMP_OFFSET_ASSERT(Copy4C, m_pad08, 0x08);
DECOMP_OFFSET_ASSERT(Copy4C, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Copy4C, m_48, 0x48);

// ---------------------------------------------------------------------------
// Key-node holders: compare the dword at node+0x14 of the pointed node.
// ---------------------------------------------------------------------------
struct KeyNode {
    u8 m_pad00[0x14];
    u32 m_key;
};
DECOMP_OFFSET_ASSERT(KeyNode, m_key, 0x14);

struct KeyHolderA {
    u8 m_pad00[0x04];
    KeyNode* m_node;
};
DECOMP_OFFSET_ASSERT(KeyHolderA, m_node, 0x04);

struct KeyHolderB {
    KeyNode* m_node;
};
DECOMP_OFFSET_ASSERT(KeyHolderB, m_node, 0x00);

// ---------------------------------------------------------------------------
// Intrusive tree node: 16-bit key, sibling link at +0x14.
// ---------------------------------------------------------------------------
struct TreeNode {
    u16 m_key;
    u8 m_pad02[0x12];
    TreeNode* m_next;
};
DECOMP_OFFSET_ASSERT(TreeNode, m_next, 0x14);

struct Tree {
    u8 m_pad00[0x10];
    TreeNode* m_root;
};
DECOMP_OFFSET_ASSERT(Tree, m_root, 0x10);

// ---------------------------------------------------------------------------
// Element fills.
// ---------------------------------------------------------------------------
void fillInt32A(s32* dst, s32 count, const s32* value);

void fillInt32B(s32* dst, s32 count, const s32* value);

void fillStos(s32* dst, s32 value, s32 count);

// ---------------------------------------------------------------------------
// Pair vector push.
// ---------------------------------------------------------------------------
struct Pair {
    s32 m_a;
    s32 m_b;
};

struct VecPair {
    Pair* m_base;
    s32 m_count;
    void push(const Pair* v);
};
DECOMP_OFFSET_ASSERT(VecPair, m_base, 0x00);
DECOMP_OFFSET_ASSERT(VecPair, m_count, 0x04);

// ---------------------------------------------------------------------------
// Round-up-to-size-class chain.
// ---------------------------------------------------------------------------
s32 roundUpSize(s32 n);

// ---------------------------------------------------------------------------
// Word setter.
// ---------------------------------------------------------------------------
struct WordA {
    u16 m_00;
    void set(u16 value);
};
DECOMP_OFFSET_ASSERT(WordA, m_00, 0x00);

// ---------------------------------------------------------------------------
// Remove element i by moving the last element into its slot.
// ---------------------------------------------------------------------------
struct PtrArr {
    s32* m_items;
    s32 m_count;
    void removeAt(s32 index);
};
DECOMP_OFFSET_ASSERT(PtrArr, m_items, 0x00);
DECOMP_OFFSET_ASSERT(PtrArr, m_count, 0x04);

// ---------------------------------------------------------------------------
// Two-dword compare against the dword at +0x0c.
// ---------------------------------------------------------------------------
struct Cmp0cA {
    s32 m_00;
    u8 m_pad04[0x08];
    s32 m_0c;
    bool* ne(bool* out) const;
};
DECOMP_OFFSET_ASSERT(Cmp0cA, m_0c, 0x0c);

struct Cmp0cB {
    s32 m_00;
    u8 m_pad04[0x08];
    s32 m_0c;
    bool* ne(bool* out) const;
};
DECOMP_OFFSET_ASSERT(Cmp0cB, m_0c, 0x0c);

// ---------------------------------------------------------------------------
// 48-byte element count helpers at +0x1c.
// ---------------------------------------------------------------------------
struct Count48A {
    u8 m_pad00[0x1c];
    s32 m_count;
    T48* getAt(s32 base);
};
DECOMP_OFFSET_ASSERT(Count48A, m_count, 0x1c);

struct Count48B {
    u8 m_pad00[0x1c];
    s32 m_count;
    T48* getAt(s32 base);
};
DECOMP_OFFSET_ASSERT(Count48B, m_count, 0x1c);

struct FloatField1c {
    u8 m_pad00[0x1c];
    float m_1c;
    void set(float value);
};
DECOMP_OFFSET_ASSERT(FloatField1c, m_1c, 0x1c);

// ---------------------------------------------------------------------------
// 16-byte slot accessor: &m_items[index + 1].
// ---------------------------------------------------------------------------
struct SlotArr16 {
    T16 m_items[8];
    T16* getAt(s32 index);
};
DECOMP_OFFSET_ASSERT(SlotArr16, m_items, 0x00);

// ---------------------------------------------------------------------------
// Small tagged setters.
// ---------------------------------------------------------------------------
struct Setter2A {
    u8 m_00;
    u8 m_pad01[3];
    s32 m_04;
    s32 m_08;
    Setter2A* set(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(Setter2A, m_04, 0x04);
DECOMP_OFFSET_ASSERT(Setter2A, m_08, 0x08);

struct Setter1A {
    u8 m_00;
    u8 m_pad01[3];
    s32 m_04;
    Setter1A* set(s32 value);
};
DECOMP_OFFSET_ASSERT(Setter1A, m_04, 0x04);

struct AttachA {
    s32* m_00;
    s32 m_04;
    s32 m_08;
    void attach(s32* p);
};
DECOMP_OFFSET_ASSERT(AttachA, m_00, 0x00);
DECOMP_OFFSET_ASSERT(AttachA, m_04, 0x04);
DECOMP_OFFSET_ASSERT(AttachA, m_08, 0x08);

// ---------------------------------------------------------------------------
// Bump allocator storing three dwords.
// ---------------------------------------------------------------------------
struct BumpStore {
    s32 m_base;
    s32 m_used;
    void store(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(BumpStore, m_base, 0x00);
DECOMP_OFFSET_ASSERT(BumpStore, m_used, 0x04);

// ---------------------------------------------------------------------------
// Float outputs.
// ---------------------------------------------------------------------------
struct FloatOut {
    float m_dummy;
};

struct FloatTable {
    u8 m_pad00[0x06];
    u8 m_index;
    float get() const;
};
DECOMP_OFFSET_ASSERT(FloatTable, m_index, 0x06);

// ---------------------------------------------------------------------------
// Tagged float with a self-relative offset at +0x08.
// ---------------------------------------------------------------------------
union FloatOrTag {
    float m_f;
    u8 m_tag;
};

struct TaggedFloatA {
    FloatOrTag m_value;
    u8 m_pad04[0x04];
    s32 m_08;
    void set(s32 p);
};
DECOMP_OFFSET_ASSERT(TaggedFloatA, m_value, 0x00);
DECOMP_OFFSET_ASSERT(TaggedFloatA, m_08, 0x08);

struct TaggedFloatB {
    FloatOrTag m_value;
    u8 m_pad04[0x04];
    s32 m_08;
    void set(s32 p);
};
DECOMP_OFFSET_ASSERT(TaggedFloatB, m_value, 0x00);
DECOMP_OFFSET_ASSERT(TaggedFloatB, m_08, 0x08);

// ---------------------------------------------------------------------------
// Small-string-optimized buffer initializers: data points at the inline
// buffer at +0x0c, capacity-and-flags carries 0x80000000 | sizeof(buffer).
// ---------------------------------------------------------------------------
struct SSO100 {
    char* m_data;
    u32 m_size;
    u32 m_capFlags;
    char m_buf[0x100];
    SSO100* init(u32 size);
};
DECOMP_OFFSET_ASSERT(SSO100, m_buf, 0x0c);

struct SSO32 {
    char* m_data;
    u32 m_size;
    u32 m_capFlags;
    char m_buf[0x20];
    SSO32* init(u32 size);
};
DECOMP_OFFSET_ASSERT(SSO32, m_buf, 0x0c);

struct SSO16 {
    char* m_data;
    u32 m_size;
    u32 m_capFlags;
    char m_buf[0x10];
    SSO16* init(u32 size);
};
DECOMP_OFFSET_ASSERT(SSO16, m_buf, 0x0c);

struct SSO8A {
    char* m_data;
    u32 m_size;
    u32 m_capFlags;
    char m_buf[0x08];
    SSO8A* init(u32 size);
};
DECOMP_OFFSET_ASSERT(SSO8A, m_buf, 0x0c);

struct SSO8B {
    char* m_data;
    u32 m_size;
    u32 m_capFlags;
    char m_buf[0x08];
    SSO8B* init();
};
DECOMP_OFFSET_ASSERT(SSO8B, m_buf, 0x0c);

// ---------------------------------------------------------------------------
// Wide multi-field initializer.
// ---------------------------------------------------------------------------
struct MultiInit {
    u8 m_pad00[0x0c];
    s32 m_0c;
    s32 m_10;
    s32 m_14;
    s32 m_18;
    s32 m_1c;
    u8 m_pad20[0x3c];
    s32 m_5c;
    s32 m_60;
    s32 m_64;
    s32 m_68;
    s32 m_6c;
    s32 m_70;
    s32 m_74;
    s32 m_78;
    u16 m_7c;
    MultiInit* init();
};
DECOMP_OFFSET_ASSERT(MultiInit, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(MultiInit, m_1c, 0x1c);
DECOMP_OFFSET_ASSERT(MultiInit, m_5c, 0x5c);
DECOMP_OFFSET_ASSERT(MultiInit, m_64, 0x64);
DECOMP_OFFSET_ASSERT(MultiInit, m_78, 0x78);
DECOMP_OFFSET_ASSERT(MultiInit, m_7c, 0x7c);

// ---------------------------------------------------------------------------
// Sixteen ones followed by three copies of a global float.
// ---------------------------------------------------------------------------
struct FloatPairInit {
    float m_f00;
    float m_f04;
    float m_f08;
    float m_f0c;
    float m_f10;
    float m_f14;
    float m_f18;
    float m_f1c;
    float m_f20;
    float m_f24;
    float m_f28;
    float m_f2c;
    float m_f30;
    float m_f34;
    float m_f38;
    float m_f3c;
    float m_f40;
    float m_f44;
    float m_f48;
    FloatPairInit* init();
};
DECOMP_OFFSET_ASSERT(FloatPairInit, m_f3c, 0x3c);
DECOMP_OFFSET_ASSERT(FloatPairInit, m_f48, 0x48);

// ---------------------------------------------------------------------------
// Bit-reader state object: byte at 0, words at 0x10/0x24/0x26/0x28/0x34/0x36/
// 0x44, dwords at 0x20/0x2c/0x40. The output object exposes the fields the
// readers write back (0x20, 0x26, 0x34, 0x44).
// ---------------------------------------------------------------------------
struct BitOut {
    u8 m_pad00[0x20];
    u32 m_20;
    u16 m_24;
    u16 m_26;
    u8 m_pad28[0x0c];
    u16 m_34;
    u8 m_pad36[0x0e];
    u16 m_44;
};
DECOMP_OFFSET_ASSERT(BitOut, m_20, 0x20);
DECOMP_OFFSET_ASSERT(BitOut, m_26, 0x26);
DECOMP_OFFSET_ASSERT(BitOut, m_34, 0x34);
DECOMP_OFFSET_ASSERT(BitOut, m_44, 0x44);

struct BitNode {
    u32 m_00;
    u8 m_pad04[0x18];
    u8 m_1c;
};
DECOMP_OFFSET_ASSERT(BitNode, m_1c, 0x1c);

struct BitAdvance {
    u8 m_pad00[0x20];
    u32 m_20;
    u32 m_24;
    s32 advanceA(BitAdvance* o);
    s32 advanceB(BitAdvance* o);
};
DECOMP_OFFSET_ASSERT(BitAdvance, m_20, 0x20);
DECOMP_OFFSET_ASSERT(BitAdvance, m_24, 0x24);

struct BitReader {
    u8 m_00;
    u8 m_pad01[0x0f];
    u16 m_10;
    u8 m_pad12[0x0e];
    u32 m_20;
    u16 m_24;
    u16 m_26;
    u16 m_28;
    u8 m_pad2a[0x02];
    u32 m_2c;
    u8 m_pad30[0x04];
    u16 m_34;
    u16 m_36;
    u8 m_pad38[0x08];
    u32 m_40;
    u16 m_44;
    s32 take1(BitOut* o);
    s32 take80A(BitOut* o);
    s32 take80B(BitOut* o);
    s32 take4A(BitOut* o);
    s32 take4B(BitOut* o);
    s32 take4C(BitOut* o);
    s32 take4D(BitOut* o);
    s32 take4E(BitOut* o);
    s32 take4F(BitOut* o);
    s32 nextA(BitOut* o);
    s32 nextB(BitOut* o);
    s32 treeNext(BitOut* o);
};
DECOMP_OFFSET_ASSERT(BitReader, m_10, 0x10);
DECOMP_OFFSET_ASSERT(BitReader, m_20, 0x20);
DECOMP_OFFSET_ASSERT(BitReader, m_24, 0x24);
DECOMP_OFFSET_ASSERT(BitReader, m_26, 0x26);
DECOMP_OFFSET_ASSERT(BitReader, m_28, 0x28);
DECOMP_OFFSET_ASSERT(BitReader, m_2c, 0x2c);
DECOMP_OFFSET_ASSERT(BitReader, m_34, 0x34);
DECOMP_OFFSET_ASSERT(BitReader, m_36, 0x36);
DECOMP_OFFSET_ASSERT(BitReader, m_40, 0x40);
DECOMP_OFFSET_ASSERT(BitReader, m_44, 0x44);

// ---------------------------------------------------------------------------
// Vtable-storing initializers: plain vtable-pointer field at +0x00 (the
// object is not polymorphic in this unit's model), tags at fixed offsets.
// ---------------------------------------------------------------------------
struct VtblInitA {
    u32 m_vtbl;
    u8 m_pad04[0x02];
    u16 m_06;
    s32 m_08;
    u8 m_pad0c[0x04];
    u16 m_10;
    u8 m_pad12[0x0e];
    float m_f20;
    float m_f24;
    float m_f28;
    float m_f2c;
    float m_f30;
    float m_f34;
    float m_f38;
    float m_f3c;
    u16 m_40;
    u8 m_pad42[0x02];
    float m_f44;
    VtblInitA* init();
};
DECOMP_OFFSET_ASSERT(VtblInitA, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(VtblInitA, m_06, 0x06);
DECOMP_OFFSET_ASSERT(VtblInitA, m_08, 0x08);
DECOMP_OFFSET_ASSERT(VtblInitA, m_10, 0x10);
DECOMP_OFFSET_ASSERT(VtblInitA, m_f20, 0x20);
DECOMP_OFFSET_ASSERT(VtblInitA, m_f44, 0x44);

struct VtblInitB {
    u32 m_vtbl;
    u8 m_pad04[0x02];
    u16 m_06;
    s32 m_08;
    u8 m_pad0c[0x04];
    u16 m_10;
    u8 m_pad12[0x0e];
    float m_f20;
    float m_f24;
    float m_f28;
    float m_f2c;
    float m_f30;
    float m_f34;
    float m_f38;
    float m_f3c;
    u16 m_40;
    u8 m_pad42[0x0e];
    float m_f50;
    float m_f54;
    float m_f58;
    float m_f5c;
    float m_f60;
    float m_f64;
    float m_f68;
    float m_f6c;
    float m_f70;
    float m_f74;
    VtblInitB* init();
};
DECOMP_OFFSET_ASSERT(VtblInitB, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(VtblInitB, m_06, 0x06);
DECOMP_OFFSET_ASSERT(VtblInitB, m_08, 0x08);
DECOMP_OFFSET_ASSERT(VtblInitB, m_10, 0x10);
DECOMP_OFFSET_ASSERT(VtblInitB, m_f20, 0x20);
DECOMP_OFFSET_ASSERT(VtblInitB, m_40, 0x40);
DECOMP_OFFSET_ASSERT(VtblInitB, m_f50, 0x50);
DECOMP_OFFSET_ASSERT(VtblInitB, m_f74, 0x74);

struct VtblInitC {
    u32 m_vtbl;
    u8 m_pad04[0x02];
    u16 m_06;
    float m_f08;
    u8 m_0c;
    u8 m_pad0d[0x03];
    float m_f10;
    float m_f14;
    float m_f18;
    float m_f1c;
    s32 m_20;
    s32 m_24;
    s32 m_28;
    s32 m_2c;
    s32 m_30;
    s32 m_34;
    VtblInitC* init();
};
DECOMP_OFFSET_ASSERT(VtblInitC, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(VtblInitC, m_06, 0x06);
DECOMP_OFFSET_ASSERT(VtblInitC, m_f08, 0x08);
DECOMP_OFFSET_ASSERT(VtblInitC, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(VtblInitC, m_f10, 0x10);
DECOMP_OFFSET_ASSERT(VtblInitC, m_20, 0x20);
DECOMP_OFFSET_ASSERT(VtblInitC, m_34, 0x34);

struct VtblInitD {
    u32 m_vtbl;
    u8 m_pad04[0x02];
    u16 m_06;
    VtblInitD* init();
};
DECOMP_OFFSET_ASSERT(VtblInitD, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(VtblInitD, m_06, 0x06);

// ---------------------------------------------------------------------------
// Descriptor initializers: 3 tag bytes, words at 4/6/0x10/0x20, dwords at
// 0x14/0x18/0x1c; copy the source's 0x10..0x1c block and the second argument.
// ---------------------------------------------------------------------------
struct DescSrc {
    u8 m_pad00[0x10];
    u16 m_10;
    u32 m_14;
    u32 m_18;
    u32 m_1c;
};
DECOMP_OFFSET_ASSERT(DescSrc, m_10, 0x10);
DECOMP_OFFSET_ASSERT(DescSrc, m_1c, 0x1c);

struct DescDst {
    u8 m_00;
    u8 m_01;
    u8 m_02;
    u8 m_pad03;
    u16 m_04;
    u16 m_06;
    u8 m_pad08[0x08];
    u16 m_10;
    u32 m_14;
    u32 m_18;
    u32 m_1c;
    u16 m_20;
};
DECOMP_OFFSET_ASSERT(DescDst, m_04, 0x04);
DECOMP_OFFSET_ASSERT(DescDst, m_06, 0x06);
DECOMP_OFFSET_ASSERT(DescDst, m_10, 0x10);
DECOMP_OFFSET_ASSERT(DescDst, m_20, 0x20);

struct DescA {
    DescDst m_dst;
    DescA* init(const DescSrc* src, s32 v);
};
struct DescB {
    DescDst m_dst;
    DescB* init(const DescSrc* src, s32 v);
};
struct DescC {
    DescDst m_dst;
    DescC* init(const DescSrc* src, s32 v);
};
struct DescD {
    DescDst m_dst;
    DescD* init(const DescSrc* src, s32 v);
};
struct DescE {
    DescDst m_dst;
    DescE* init(const DescSrc* src, s32 v);
};
struct DescF {
    DescDst m_dst;
    DescF* init(const DescSrc* src, s32 v);
};

// ---------------------------------------------------------------------------
// 16-byte element copy loop and 8-byte fill loop.
// ---------------------------------------------------------------------------
struct V4 {
    s32 m_a;
    s32 m_b;
    s32 m_c;
    s32 m_d;
};

void copy16Loop(V4* dst, const V4* src, s32 n);

void fill8Loop(s32* dst, s32 count, const s32* value);

// ---------------------------------------------------------------------------
// Global 12-int block copied into +0x40..+0x6c.
// ---------------------------------------------------------------------------
struct GlobalVec {
    u8 m_00;
    u8 m_01;
    u8 m_pad02[0x06];
    float m_f08;
    u8 m_pad0c[0x04];
    float m_f10;
    float m_f14;
    float m_f18;
    float m_f1c;
    float m_f20;
    float m_f24;
    float m_f28;
    float m_f2c;
    float m_f30;
    float m_f34;
    float m_f38;
    float m_f3c;
    s32 m_40;
    s32 m_44;
    s32 m_48;
    s32 m_4c;
    s32 m_50;
    s32 m_54;
    s32 m_58;
    s32 m_5c;
    s32 m_60;
    s32 m_64;
    s32 m_68;
    s32 m_6c;
    float m_f70;
    float m_f74;
    float m_f78;
    float m_f7c;
    void init();
    void reset();
};
DECOMP_OFFSET_ASSERT(GlobalVec, m_01, 0x01);
DECOMP_OFFSET_ASSERT(GlobalVec, m_f08, 0x08);
DECOMP_OFFSET_ASSERT(GlobalVec, m_f10, 0x10);
DECOMP_OFFSET_ASSERT(GlobalVec, m_f2c, 0x2c);
DECOMP_OFFSET_ASSERT(GlobalVec, m_f30, 0x30);
DECOMP_OFFSET_ASSERT(GlobalVec, m_f3c, 0x3c);
DECOMP_OFFSET_ASSERT(GlobalVec, m_f70, 0x70);
DECOMP_OFFSET_ASSERT(GlobalVec, m_f7c, 0x7c);
DECOMP_OFFSET_ASSERT(GlobalVec, m_40, 0x40);
DECOMP_OFFSET_ASSERT(GlobalVec, m_6c, 0x6c);

// ---------------------------------------------------------------------------
// Self-relative sub-object initializer: stores (this - &sub + 0x20) = 0x10,
// zero, and the argument into a three-dword sub-object at +0x10.
// ---------------------------------------------------------------------------
struct RelSub {
    s32 m_00;
    s32 m_04;
    s32 m_08;
};

struct RelObj {
    u8 m_pad00[0x10];
    RelSub m_sub;
    RelObj* init(s32 v);
};
DECOMP_OFFSET_ASSERT(RelObj, m_sub, 0x10);
DECOMP_OFFSET_ASSERT(RelSub, m_08, 0x08);

} // namespace exe_ad
