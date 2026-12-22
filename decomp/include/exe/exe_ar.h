#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00960000..0x0097ffff leaf helpers (unit exe/exe_ar).
//
// The range mixes tiny accessors of anonymous intrusive containers with a few
// larger copy/transform helpers. Every function here uses a standard ABI.
// ---------------------------------------------------------------------------

namespace exe_ar {

// ---------------------------------------------------------------------------
// Intrusive owner that keeps a single word at +0x04 (reset to zero).
// ---------------------------------------------------------------------------
struct WordRefA {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;         // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(WordRefA, m_value, 0x04);

struct WordRefB {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;         // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(WordRefB, m_value, 0x04);

struct WordRefC {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;         // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(WordRefC, m_value, 0x04);

struct WordRefD {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;         // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(WordRefD, m_value, 0x04);

struct WordRefE {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;         // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(WordRefE, m_value, 0x04);

struct WordRefF {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;         // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(WordRefF, m_value, 0x04);

struct WordRefG {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;         // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(WordRefG, m_value, 0x04);

struct WordRefH {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;         // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(WordRefH, m_value, 0x04);

struct WordRefI {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;         // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(WordRefI, m_value, 0x04);

// ---------------------------------------------------------------------------
// Holder with a 4-byte value at +0x00.
// ---------------------------------------------------------------------------
struct IntSlotA {
    s32 m_value;         // +0x00
    void Set(int value);
};
DECOMP_OFFSET_ASSERT(IntSlotA, m_value, 0x00);

struct IntSlotB {
    s32 m_value;         // +0x00
    void Set(int value);
};
DECOMP_OFFSET_ASSERT(IntSlotB, m_value, 0x00);

struct IntSlotC {
    s32 m_value;         // +0x00
    void Set(int value);
};
DECOMP_OFFSET_ASSERT(IntSlotC, m_value, 0x00);

// ---------------------------------------------------------------------------
// Holder with a byte at +0x00 and an equality test that writes its result
// through an out pointer (the out pointer is returned unchanged).
// ---------------------------------------------------------------------------
struct ByteSlotA {
    u8 m_value;          // +0x00
    void Set(u8 value);
    bool* IsEqual(bool* out, u8 value) const;
};
DECOMP_OFFSET_ASSERT(ByteSlotA, m_value, 0x00);

struct ByteSlotB {
    u8 m_value;          // +0x00
    void Set(u8 value);
    bool* IsEqual(bool* out, u8 value) const;
};
DECOMP_OFFSET_ASSERT(ByteSlotB, m_value, 0x00);

struct ByteSlotC {
    u8 m_value;          // +0x00
    void Set(u8 value);
};
DECOMP_OFFSET_ASSERT(ByteSlotC, m_value, 0x00);

struct ByteSlotD {
    u8 m_value;          // +0x00
    bool* IsEqual(bool* out, u8 value) const;
};
DECOMP_OFFSET_ASSERT(ByteSlotD, m_value, 0x00);

// ---------------------------------------------------------------------------
// Three-word state: element count in the low 30 bits of +0x08, top two bits
// are ownership flags. Empty state is (0, 0, 0x80000000).
// ---------------------------------------------------------------------------
struct Flags30A {
    s32 m_first;         // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    Flags30A();
    u32 GetCount() const;
};
DECOMP_OFFSET_ASSERT(Flags30A, m_first, 0x00);
DECOMP_OFFSET_ASSERT(Flags30A, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Flags30A, m_flags, 0x08);

struct Flags30B {
    s32 m_first;         // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    Flags30B();
};
DECOMP_OFFSET_ASSERT(Flags30B, m_flags, 0x08);

struct Flags30C {
    s32 m_first;         // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    Flags30C();
};
DECOMP_OFFSET_ASSERT(Flags30C, m_flags, 0x08);

struct Flags30D {
    s32 m_first;         // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    Flags30D();
};
DECOMP_OFFSET_ASSERT(Flags30D, m_flags, 0x08);

struct Flags30E {
    s32 m_first;         // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    Flags30E();
};
DECOMP_OFFSET_ASSERT(Flags30E, m_flags, 0x08);

struct Flags30F {
    s32 m_first;         // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    Flags30F();
};
DECOMP_OFFSET_ASSERT(Flags30F, m_flags, 0x08);

struct Flags30G {
    s32 m_first;         // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    Flags30G();
};
DECOMP_OFFSET_ASSERT(Flags30G, m_flags, 0x08);

struct Flags30H {
    s32 m_first;         // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    Flags30H();
};
DECOMP_OFFSET_ASSERT(Flags30H, m_flags, 0x08);

struct Flags30I {
    s32 m_first;         // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    Flags30I();
};
DECOMP_OFFSET_ASSERT(Flags30I, m_flags, 0x08);

struct Flags30J {
    s32 m_first;         // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    Flags30J();
};
DECOMP_OFFSET_ASSERT(Flags30J, m_flags, 0x08);

struct Flags30K {
    s32 m_first;         // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    Flags30K();
};
DECOMP_OFFSET_ASSERT(Flags30K, m_flags, 0x08);

// Element-count accessors (low 30 bits of +0x08) on the same layout.
struct Flags30Bits {
    s32 m_first;         // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    u32 GetA() const;
    u32 GetB() const;
    u32 GetC() const;
    u32 GetD() const;
    u32 GetE() const;
    u32 GetF() const;
    u32 GetG() const;
    u32 GetH() const;
};
DECOMP_OFFSET_ASSERT(Flags30Bits, m_flags, 0x08);

// ---------------------------------------------------------------------------
// Element tables: begin pointer at +0x00.
// ---------------------------------------------------------------------------
struct Table32A {
    u8* m_begin;         // +0x00
    u8* At(int index) const;
};
DECOMP_OFFSET_ASSERT(Table32A, m_begin, 0x00);

struct Table32B {
    u8* m_begin;         // +0x00
    u8* At(int index) const;
};
DECOMP_OFFSET_ASSERT(Table32B, m_begin, 0x00);

struct Table3000A {
    s32 m_base;          // +0x00
    s32 At(int index) const;
};
DECOMP_OFFSET_ASSERT(Table3000A, m_base, 0x00);

// ---------------------------------------------------------------------------
// Reference-counted body: a use count at +0x0C.
// ---------------------------------------------------------------------------
struct RefBodyA {
    u8 m_pad00[0x0C];    // +0x00..+0x0B
    s32 m_count;         // +0x0C
    void Release(int n);
};
DECOMP_OFFSET_ASSERT(RefBodyA, m_count, 0x0C);

// ---------------------------------------------------------------------------
// Fixed array of three limits at +0x44 / +0x50 (index 0..2).
// ---------------------------------------------------------------------------
struct LimitsA {
    u8 m_pad00[0x44];    // +0x00..+0x43
    s32 m_low[3];        // +0x44
    s32 m_high[3];       // +0x50
};
DECOMP_OFFSET_ASSERT(LimitsA, m_low, 0x44);
DECOMP_OFFSET_ASSERT(LimitsA, m_high, 0x50);

// ---------------------------------------------------------------------------
// Simple 3-word record.
// ---------------------------------------------------------------------------
struct TripleA {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
    s32 m_c;             // +0x08
    void Set(int a, int b, int c);
};
DECOMP_OFFSET_ASSERT(TripleA, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TripleA, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TripleA, m_c, 0x08);

struct TripleB {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
    s32 m_c;             // +0x08
    void Set(int a, int b, int c, int flags);
};
DECOMP_OFFSET_ASSERT(TripleB, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TripleB, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TripleB, m_c, 0x08);

// ---------------------------------------------------------------------------
// Float slot at +0x0C.
// ---------------------------------------------------------------------------
struct FloatSlotA {
    u8 m_pad00[0x0C];    // +0x00..+0x0B
    float m_value;       // +0x0C
    void Set(float value);
};
DECOMP_OFFSET_ASSERT(FloatSlotA, m_value, 0x0C);

// ---------------------------------------------------------------------------
// Three (begin, end) pairs at +0x0C..+0x20; the largest extent wins.
// ---------------------------------------------------------------------------
struct BoundsMaxA {
    u8 m_pad00[0x0C];    // +0x00..+0x0B
    s32 m_begin0;        // +0x0C
    s32 m_end0;          // +0x10
    s32 m_begin1;        // +0x14
    s32 m_end1;          // +0x18
    s32 m_begin2;        // +0x1C
    s32 m_end2;          // +0x20
    int GetMax() const;
};
DECOMP_OFFSET_ASSERT(BoundsMaxA, m_begin0, 0x0C);
DECOMP_OFFSET_ASSERT(BoundsMaxA, m_end0, 0x10);
DECOMP_OFFSET_ASSERT(BoundsMaxA, m_begin1, 0x14);
DECOMP_OFFSET_ASSERT(BoundsMaxA, m_end1, 0x18);
DECOMP_OFFSET_ASSERT(BoundsMaxA, m_begin2, 0x1C);
DECOMP_OFFSET_ASSERT(BoundsMaxA, m_end2, 0x20);

// ---------------------------------------------------------------------------
// Float comparison helpers reading a float at +0x08.
// ---------------------------------------------------------------------------
struct FloatCmpA {
    u8 m_pad00[0x08];    // +0x00..+0x07
    float m_value;       // +0x08
    char* IsGreater(char* out, FloatCmpA* other) const;
};
DECOMP_OFFSET_ASSERT(FloatCmpA, m_value, 0x08);

// ---------------------------------------------------------------------------
// Growable table: element count at +0x00, element pointer at +0x08, a second
// cursor at +0x0C.
// ---------------------------------------------------------------------------
struct ClearListA {
    s32 m_count;         // +0x00
    u8 m_pad04[0x04];    // +0x04..+0x07
    s32* m_data;         // +0x08
    s32 m_cursor;        // +0x0C
    void Clear();
};
DECOMP_OFFSET_ASSERT(ClearListA, m_count, 0x00);
DECOMP_OFFSET_ASSERT(ClearListA, m_data, 0x08);
DECOMP_OFFSET_ASSERT(ClearListA, m_cursor, 0x0C);

// ---------------------------------------------------------------------------
// Two-word pair (constructors zero both words; Reset zeroes them in place).
// ---------------------------------------------------------------------------
struct PairA {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
    PairA();
    void Reset();
};
DECOMP_OFFSET_ASSERT(PairA, m_a, 0x00);
DECOMP_OFFSET_ASSERT(PairA, m_b, 0x04);

struct PairB {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
    PairB();
    void Reset();
};
DECOMP_OFFSET_ASSERT(PairB, m_a, 0x00);
DECOMP_OFFSET_ASSERT(PairB, m_b, 0x04);

// ---------------------------------------------------------------------------
// Singly linked list: head at +0x00, count at +0x04.
// ---------------------------------------------------------------------------
struct ListA {
    s32* m_head;         // +0x00
    s32 m_count;         // +0x04
    void Push(s32* node);
};
DECOMP_OFFSET_ASSERT(ListA, m_head, 0x00);
DECOMP_OFFSET_ASSERT(ListA, m_count, 0x04);

struct ListB {
    s32* m_head;         // +0x00
    s32 m_count;         // +0x04
    void Push(s32* node);
};
DECOMP_OFFSET_ASSERT(ListB, m_head, 0x00);
DECOMP_OFFSET_ASSERT(ListB, m_count, 0x04);

// ---------------------------------------------------------------------------
// Array of 8-byte (x, y) float pairs.
// ---------------------------------------------------------------------------
struct FloatPairA {
    struct Elem {
        float x;         // +0x0
        float y;         // +0x4
    };
    // The object itself is the element array (the base is all that is
    // observable); the bound is a placeholder for the real allocation.
    Elem m_data[1];      // +0x00
    float GetX(int index) const;
    float GetY(int index) const;
    void SetX(int index, float value);
    void SetY(int index, float value);
};
DECOMP_OFFSET_ASSERT(FloatPairA, m_data, 0x00);

// ---------------------------------------------------------------------------
// Mixed small composites (constructors and setters).
// ---------------------------------------------------------------------------
struct ComboA {
    u8 m_b00;            // +0x00
    u8 m_pad01[0x03];    // +0x01
    s32 m_x04;           // +0x04
    u8 m_b08;            // +0x08
    u8 m_pad09[0x03];    // +0x09
    s32 m_x0C;           // +0x0C
    ComboA();
};
DECOMP_OFFSET_ASSERT(ComboA, m_b00, 0x00);
DECOMP_OFFSET_ASSERT(ComboA, m_x04, 0x04);
DECOMP_OFFSET_ASSERT(ComboA, m_b08, 0x08);
DECOMP_OFFSET_ASSERT(ComboA, m_x0C, 0x0C);

struct ComboB {
    u8 m_pad00[0x34];    // +0x00
    s32 m_x34;           // +0x34
    s32 m_x38;           // +0x38
    u32 m_x3C;           // +0x3C
    u8 m_pad40[0x70];    // +0x40..+0xAF
    u8 m_bB0;            // +0xB0
    u8 m_padB1[0x03];    // +0xB1
    s32 m_xB4;           // +0xB4
    u8 m_bB8;            // +0xB8
    u8 m_padB9[0x03];    // +0xB9
    s32 m_xBC;           // +0xBC
    ComboB();
};
DECOMP_OFFSET_ASSERT(ComboB, m_x34, 0x34);
DECOMP_OFFSET_ASSERT(ComboB, m_x3C, 0x3C);
DECOMP_OFFSET_ASSERT(ComboB, m_bB0, 0xB0);
DECOMP_OFFSET_ASSERT(ComboB, m_xB4, 0xB4);
DECOMP_OFFSET_ASSERT(ComboB, m_bB8, 0xB8);
DECOMP_OFFSET_ASSERT(ComboB, m_xBC, 0xBC);

struct ComboC {
    u8 m_pad00[0x10];    // +0x00
    s32 m_x10;           // +0x10
    u8 m_pad14[0x04];    // +0x14
    s32 m_x18;           // +0x18
    s32 m_x1C;           // +0x1C
    ComboC();
};
DECOMP_OFFSET_ASSERT(ComboC, m_x10, 0x10);
DECOMP_OFFSET_ASSERT(ComboC, m_x18, 0x18);
DECOMP_OFFSET_ASSERT(ComboC, m_x1C, 0x1C);

struct ComboD {
    u8 m_pad00[0x30];    // +0x00
    s32 m_x30;           // +0x30
    ComboD();
};
DECOMP_OFFSET_ASSERT(ComboD, m_x30, 0x30);

struct ComboE {
    u8 m_pad00[0x08];    // +0x00
    s32 m_x08;           // +0x08
    u16 m_w0C;           // +0x0C
    u16 m_w0E;           // +0x0E
    ComboE();
};
DECOMP_OFFSET_ASSERT(ComboE, m_x08, 0x08);
DECOMP_OFFSET_ASSERT(ComboE, m_w0C, 0x0C);
DECOMP_OFFSET_ASSERT(ComboE, m_w0E, 0x0E);

struct ComboF {
    s32 m_x00;           // +0x00
    s32 m_x04;           // +0x04
    u32 m_x08;           // +0x08
    s32 m_x0C;           // +0x0C
    s32 m_x10;           // +0x10
    ComboF();
};
DECOMP_OFFSET_ASSERT(ComboF, m_x08, 0x08);
DECOMP_OFFSET_ASSERT(ComboF, m_x10, 0x10);

struct ComboG {
    s32 m_x00;           // +0x00
    s32 m_x04;           // +0x04
    s32 m_x08;           // +0x08
    ComboG(int a, int b);
};
DECOMP_OFFSET_ASSERT(ComboG, m_x08, 0x08);

struct ComboH {
    s32 m_x00;           // +0x00
    s32 m_x04;           // +0x04
    u32 m_x08;           // +0x08
    ComboH(int a, int b, u32 bits);
};
DECOMP_OFFSET_ASSERT(ComboH, m_x08, 0x08);

struct ComboI {
    s32 m_x00;           // +0x00
    s32 m_x04;           // +0x04
    u32 m_x08;           // +0x08
    ComboI(int a, int b, u32 bits);
};
DECOMP_OFFSET_ASSERT(ComboI, m_x08, 0x08);

struct ComboJ {
    s32 m_x00;           // +0x00
    s32 m_x04;           // +0x04
    u32 m_x08;           // +0x08
    ComboJ(int a, int b, u32 bits);
};
DECOMP_OFFSET_ASSERT(ComboJ, m_x08, 0x08);

struct ComboK {
    s32 m_x00;           // +0x00
    s32 m_x04;           // +0x04
    u32 m_x08;           // +0x08
    ComboK(int a, int b, u32 bits);
};
DECOMP_OFFSET_ASSERT(ComboK, m_x08, 0x08);

// Five words set to -1.
struct Negative5 {
    s32 m_v[5];
    Negative5();
};

// ---------------------------------------------------------------------------
// Small-buffer vector: begin points at the inline buffer at +0x0C, the
// capacity word keeps the inline byte count in the low bits plus bit 31.
// ---------------------------------------------------------------------------
struct SboVecA {
    s32* m_begin;        // +0x00
    s32* m_end;          // +0x04
    u32 m_capacity;      // +0x08
    s32 m_buf[16];       // +0x0C (64 bytes inline)
    SboVecA(s32* end);
};
DECOMP_OFFSET_ASSERT(SboVecA, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(SboVecA, m_end, 0x04);
DECOMP_OFFSET_ASSERT(SboVecA, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(SboVecA, m_buf, 0x0C);

struct SboVecB {
    s32* m_begin;        // +0x00
    s32* m_end;          // +0x04
    u32 m_capacity;      // +0x08
    s32 m_buf[16];       // +0x0C (64 bytes inline)
    SboVecB(s32* end);
};
DECOMP_OFFSET_ASSERT(SboVecB, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(SboVecB, m_end, 0x04);
DECOMP_OFFSET_ASSERT(SboVecB, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(SboVecB, m_buf, 0x0C);

struct SboVecC {
    s32* m_begin;        // +0x00
    s32* m_end;          // +0x04
    u32 m_capacity;      // +0x08
    s32 m_buf[16];       // +0x0C (64 bytes inline)
    SboVecC(s32* end);
};
DECOMP_OFFSET_ASSERT(SboVecC, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(SboVecC, m_end, 0x04);
DECOMP_OFFSET_ASSERT(SboVecC, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(SboVecC, m_buf, 0x0C);

// ---------------------------------------------------------------------------
// Element records for the bulk copy/fill helpers.
// ---------------------------------------------------------------------------
struct Elem8 {
    s32 m_v[2];
};

struct Elem16 {
    u8 m_pad00[0x08];    // +0x00
    s32 m_x08;           // +0x08
    u16 m_w0C;           // +0x0C
    u16 m_w0E;           // +0x0E
};
DECOMP_OFFSET_ASSERT(Elem16, m_x08, 0x08);
DECOMP_OFFSET_ASSERT(Elem16, m_w0C, 0x0C);
DECOMP_OFFSET_ASSERT(Elem16, m_w0E, 0x0E);

struct Elem20 {
    s32 m_v0;            // +0x00
    s32 m_v1;            // +0x04
    s32 m_v2;            // +0x08
    s32 m_v3;            // +0x0C
    s32 m_v4;            // +0x10
};
DECOMP_OFFSET_ASSERT(Elem20, m_v4, 0x10);

struct Elem36 {
    s32 m_v[9];
};

struct Elem48 {
    s32 m_v[12];
};

} // namespace exe_ar

