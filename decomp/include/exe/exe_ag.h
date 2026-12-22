#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00800000..0x0081ffff leaf helpers (unit exe/exe_ag).
//
// Every function in this unit is a small leaf with a standard ABI (__thiscall,
// __cdecl or __stdcall). The structs below model only the members a leaf
// actually touches, and DECOMP_OFFSET_ASSERT pins every verified offset.
//
// The exe is heavily /OPT:ICF folded: the same three-instruction accessor was
// emitted for a dozen unrelated classes and then folded to one address each.
// Every owning address gets its own type here so that one VA has exactly one
// owner.
// ---------------------------------------------------------------------------

namespace exe_ag {

// ---------------------------------------------------------------------------
// (begin, last, limit) pointer triples: the constructor clears begin/last and
// stores the 0x80000000 "no owned storage" sentinel in limit.
// ---------------------------------------------------------------------------
struct RangeA {
    u32 m_first;   // +0x00
    u32 m_last;    // +0x04
    u32 m_limit;   // +0x08
    RangeA();
};
DECOMP_OFFSET_ASSERT(RangeA, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RangeA, m_last, 0x04);
DECOMP_OFFSET_ASSERT(RangeA, m_limit, 0x08);

struct RangeB {
    u32 m_first;   // +0x00
    u32 m_last;    // +0x04
    u32 m_limit;   // +0x08
    RangeB();
};
DECOMP_OFFSET_ASSERT(RangeB, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RangeB, m_last, 0x04);
DECOMP_OFFSET_ASSERT(RangeB, m_limit, 0x08);

struct RangeC {
    u32 m_first;   // +0x00
    u32 m_last;    // +0x04
    u32 m_limit;   // +0x08
    RangeC();
};
DECOMP_OFFSET_ASSERT(RangeC, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RangeC, m_last, 0x04);
DECOMP_OFFSET_ASSERT(RangeC, m_limit, 0x08);

struct RangeD {
    u32 m_first;   // +0x00
    u32 m_last;    // +0x04
    u32 m_limit;   // +0x08
    RangeD();
};
DECOMP_OFFSET_ASSERT(RangeD, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RangeD, m_last, 0x04);
DECOMP_OFFSET_ASSERT(RangeD, m_limit, 0x08);

struct RangeE {
    u32 m_first;   // +0x00
    u32 m_last;    // +0x04
    u32 m_limit;   // +0x08
    RangeE();
};
DECOMP_OFFSET_ASSERT(RangeE, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RangeE, m_last, 0x04);
DECOMP_OFFSET_ASSERT(RangeE, m_limit, 0x08);

struct RangeF {
    u32 m_first;   // +0x00
    u32 m_last;    // +0x04
    u32 m_limit;   // +0x08
    RangeF();
};
DECOMP_OFFSET_ASSERT(RangeF, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RangeF, m_last, 0x04);
DECOMP_OFFSET_ASSERT(RangeF, m_limit, 0x08);

struct RangeG {
    u32 m_first;   // +0x00
    u32 m_last;    // +0x04
    u32 m_limit;   // +0x08
    RangeG();
};
DECOMP_OFFSET_ASSERT(RangeG, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RangeG, m_last, 0x04);
DECOMP_OFFSET_ASSERT(RangeG, m_limit, 0x08);

struct RangeH {
    u32 m_first;   // +0x00
    u32 m_last;    // +0x04
    u32 m_limit;   // +0x08
    RangeH();
};
DECOMP_OFFSET_ASSERT(RangeH, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RangeH, m_last, 0x04);
DECOMP_OFFSET_ASSERT(RangeH, m_limit, 0x08);

struct RangeI {
    u32 m_first;   // +0x00
    u32 m_last;    // +0x04
    u32 m_limit;   // +0x08
    RangeI();
};
DECOMP_OFFSET_ASSERT(RangeI, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RangeI, m_last, 0x04);
DECOMP_OFFSET_ASSERT(RangeI, m_limit, 0x08);

struct RangeJ {
    u32 m_first;   // +0x00
    u32 m_last;    // +0x04
    u32 m_limit;   // +0x08
    RangeJ();
};
DECOMP_OFFSET_ASSERT(RangeJ, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RangeJ, m_last, 0x04);
DECOMP_OFFSET_ASSERT(RangeJ, m_limit, 0x08);

struct RangeK {
    u32 m_first;   // +0x00
    u32 m_last;    // +0x04
    u32 m_limit;   // +0x08
    RangeK();
};
DECOMP_OFFSET_ASSERT(RangeK, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RangeK, m_last, 0x04);
DECOMP_OFFSET_ASSERT(RangeK, m_limit, 0x08);

struct RangeL {
    u32 m_first;   // +0x00
    u32 m_last;    // +0x04
    u32 m_limit;   // +0x08
    RangeL();
};
DECOMP_OFFSET_ASSERT(RangeL, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RangeL, m_last, 0x04);
DECOMP_OFFSET_ASSERT(RangeL, m_limit, 0x08);

// ---------------------------------------------------------------------------
// Count words at +0x04: Clear() zeroes the count. Seven copies.
// ---------------------------------------------------------------------------
struct CountA {
    u8 m_pad00[0x04];
    s32 m_count;   // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(CountA, m_count, 0x04);

struct CountB {
    u8 m_pad00[0x04];
    s32 m_count;   // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(CountB, m_count, 0x04);

struct CountC {
    u8 m_pad00[0x04];
    s32 m_count;   // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(CountC, m_count, 0x04);

struct CountD {
    u8 m_pad00[0x04];
    s32 m_count;   // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(CountD, m_count, 0x04);

struct CountE {
    u8 m_pad00[0x04];
    s32 m_count;   // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(CountE, m_count, 0x04);

struct CountF {
    u8 m_pad00[0x04];
    s32 m_count;   // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(CountF, m_count, 0x04);

struct CountG {
    u8 m_pad00[0x04];
    s32 m_count;   // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(CountG, m_count, 0x04);

// ---------------------------------------------------------------------------
// 32-bit flag words at +0x08 where the low 30 bits are the value and the top
// two bits are a tag. Eleven copies.
// ---------------------------------------------------------------------------
struct BitsA {
    u8 m_pad00[0x08];
    u32 m_flags;   // +0x08
    u32 GetFlags() const;
};
DECOMP_OFFSET_ASSERT(BitsA, m_flags, 0x08);

struct BitsB {
    u8 m_pad00[0x08];
    u32 m_flags;   // +0x08
    u32 GetFlags() const;
};
DECOMP_OFFSET_ASSERT(BitsB, m_flags, 0x08);

struct BitsC {
    u8 m_pad00[0x08];
    u32 m_flags;   // +0x08
    u32 GetFlags() const;
};
DECOMP_OFFSET_ASSERT(BitsC, m_flags, 0x08);

struct BitsD {
    u8 m_pad00[0x08];
    u32 m_flags;   // +0x08
    u32 GetFlags() const;
};
DECOMP_OFFSET_ASSERT(BitsD, m_flags, 0x08);

struct BitsE {
    u8 m_pad00[0x08];
    u32 m_flags;   // +0x08
    u32 GetFlags() const;
};
DECOMP_OFFSET_ASSERT(BitsE, m_flags, 0x08);

struct BitsF {
    u8 m_pad00[0x08];
    u32 m_flags;   // +0x08
    u32 GetFlags() const;
};
DECOMP_OFFSET_ASSERT(BitsF, m_flags, 0x08);

struct BitsG {
    u8 m_pad00[0x08];
    u32 m_flags;   // +0x08
    u32 GetFlags() const;
};
DECOMP_OFFSET_ASSERT(BitsG, m_flags, 0x08);

struct BitsH {
    u8 m_pad00[0x08];
    u32 m_flags;   // +0x08
    u32 GetFlags() const;
};
DECOMP_OFFSET_ASSERT(BitsH, m_flags, 0x08);

struct BitsI {
    u8 m_pad00[0x08];
    u32 m_flags;   // +0x08
    u32 GetFlags() const;
};
DECOMP_OFFSET_ASSERT(BitsI, m_flags, 0x08);

struct BitsJ {
    u8 m_pad00[0x08];
    u32 m_flags;   // +0x08
    u32 GetFlags() const;
};
DECOMP_OFFSET_ASSERT(BitsJ, m_flags, 0x08);

struct BitsK {
    u8 m_pad00[0x08];
    u32 m_flags;   // +0x08
    u32 GetFlags() const;
};
DECOMP_OFFSET_ASSERT(BitsK, m_flags, 0x08);

// ---------------------------------------------------------------------------
// Byte-addressed tables: At() returns base + index * <element size>. The
// element size is named per type; the pointer is kept as bytes because the
// elements themselves are never inspected by the leaf. Nine copies.
// ---------------------------------------------------------------------------
struct Table4A {
    u8* m_data;   // +0x00
    void* At(int index);
};
DECOMP_OFFSET_ASSERT(Table4A, m_data, 0x00);   // element size 0x04

struct Table4B {
    u8* m_data;   // +0x00
    void* At(int index);
};
DECOMP_OFFSET_ASSERT(Table4B, m_data, 0x00);   // element size 0x04

struct Table4C {
    u8* m_data;   // +0x00
    void* At(int index);
};
DECOMP_OFFSET_ASSERT(Table4C, m_data, 0x00);   // element size 0x04

struct Table12 {
    u8* m_data;   // +0x00
    void* At(int index);
};
DECOMP_OFFSET_ASSERT(Table12, m_data, 0x00);   // element size 0x0C

struct Table32A {
    u8* m_data;   // +0x00
    void* At(int index);
};
DECOMP_OFFSET_ASSERT(Table32A, m_data, 0x00);  // element size 0x20

struct Table32B {
    u8* m_data;   // +0x00
    void* At(int index);
};
DECOMP_OFFSET_ASSERT(Table32B, m_data, 0x00);  // element size 0x20

struct Table48 {
    u8* m_data;   // +0x00
    void* At(int index);
};
DECOMP_OFFSET_ASSERT(Table48, m_data, 0x00);   // element size 0x30

struct Table96 {
    u8* m_data;   // +0x00
    void* At(int index);
};
DECOMP_OFFSET_ASSERT(Table96, m_data, 0x00);   // element size 0x60

struct Table224 {
    u8* m_data;   // +0x00
    void* At(int index);
};
DECOMP_OFFSET_ASSERT(Table224, m_data, 0x00);  // element size 0xE0

// ---------------------------------------------------------------------------
// Single-word members: Set() stores its argument. Four copies.
// ---------------------------------------------------------------------------
struct SlotA {
    u32 m_value;   // +0x00
    void Set(u32 v);
};
DECOMP_OFFSET_ASSERT(SlotA, m_value, 0x00);

struct SlotB {
    u32 m_value;   // +0x00
    void Set(u32 v);
};
DECOMP_OFFSET_ASSERT(SlotB, m_value, 0x00);

struct SlotC {
    u32 m_value;   // +0x00
    void Set(u32 v);
};
DECOMP_OFFSET_ASSERT(SlotC, m_value, 0x00);

struct SlotD {
    u32 m_value;   // +0x00
    void Set(u32 v);
};
DECOMP_OFFSET_ASSERT(SlotD, m_value, 0x00);

// ---------------------------------------------------------------------------
// 0x40-byte records: a dword pair at +0x24/+0x28 and a word at +0x36.
// ---------------------------------------------------------------------------
struct Item64 {
    u8 m_pad00[0x24];   // +0x00..+0x23
    u32 m_a;            // +0x24
    u32 m_b;            // +0x28
    u8 m_pad2C[0x0A];    // +0x2C..+0x35
    u16 m_c;            // +0x36
    u8 m_pad38[0x08];    // +0x38..+0x3F
};
DECOMP_OFFSET_ASSERT(Item64, m_a, 0x24);
DECOMP_OFFSET_ASSERT(Item64, m_b, 0x28);
DECOMP_OFFSET_ASSERT(Item64, m_c, 0x36);
DECOMP_SIZE_ASSERT(Item64, 0x40);

struct Item80A {
    u8 m_pad00[0x24];   // +0x00..+0x23
    u32 m_a;            // +0x24
    u32 m_b;            // +0x28
    u8 m_pad2C[0x0A];    // +0x2C..+0x35
    u16 m_c;            // +0x36
    void Reset();
};
DECOMP_OFFSET_ASSERT(Item80A, m_a, 0x24);
DECOMP_OFFSET_ASSERT(Item80A, m_b, 0x28);
DECOMP_OFFSET_ASSERT(Item80A, m_c, 0x36);

struct Item80B {
    u8 m_pad00[0x24];   // +0x00..+0x23
    u32 m_a;            // +0x24
    u32 m_b;            // +0x28
    u8 m_pad2C[0x0A];    // +0x2C..+0x35
    u16 m_c;            // +0x36
    void Reset();
};
DECOMP_OFFSET_ASSERT(Item80B, m_a, 0x24);
DECOMP_OFFSET_ASSERT(Item80B, m_b, 0x28);
DECOMP_OFFSET_ASSERT(Item80B, m_c, 0x36);

// ---------------------------------------------------------------------------
// 0x08-byte records with a word at +0x04.
// ---------------------------------------------------------------------------
struct Item8 {
    u32 m_a;     // +0x00
    u16 m_b;     // +0x04
    u16 m_pad6;  // +0x06
};
DECOMP_OFFSET_ASSERT(Item8, m_b, 0x04);
DECOMP_SIZE_ASSERT(Item8, 0x08);

// ---------------------------------------------------------------------------
// Container over Item64 records: items at +0x00, count at +0x04.
// ---------------------------------------------------------------------------
struct Pool64 {
    Item64* m_items;   // +0x00
    s32 m_count;       // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Pool64, m_items, 0x00);
DECOMP_OFFSET_ASSERT(Pool64, m_count, 0x04);

// ---------------------------------------------------------------------------
// Container over Item8 records: items at +0x00, count at +0x04.
// ---------------------------------------------------------------------------
struct Pool8 {
    Item8* m_items;   // +0x00
    s32 m_count;      // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Pool8, m_items, 0x00);
DECOMP_OFFSET_ASSERT(Pool8, m_count, 0x04);

// ---------------------------------------------------------------------------
// Float compare predicates.
// ---------------------------------------------------------------------------
struct FCmp {
    u8 m_pad00[0x1C];      // +0x00..+0x1B
    float m_f;             // +0x1C
    void Compare(bool* result, FCmp* other);
};
DECOMP_OFFSET_ASSERT(FCmp, m_f, 0x1C);

struct FCmp1 {
    float m_f;   // +0x00
    bool Compare(const FCmp1* other) const;
};
DECOMP_OFFSET_ASSERT(FCmp1, m_f, 0x00);

// ---------------------------------------------------------------------------
// Member-wise copies: the retail bodies keep `this` in eax and the source in
// ecx, which is the copy-constructor shape emitted for an init list.
// ---------------------------------------------------------------------------
struct Copy48 {
    u32 m_w0,  m_w1,  m_w2,  m_w3;
    u32 m_w4,  m_w5,  m_w6,  m_w7;
    u32 m_w8,  m_w9,  m_w10, m_w11;
    Copy48(const Copy48& src);
};

struct Half16 {
    u32 m_a, m_b, m_c, m_d;
};
DECOMP_SIZE_ASSERT(Half16, 0x10);

struct Copy32 {
    Half16 m_lo;   // +0x00
    Half16 m_hi;   // +0x10
    Copy32(const Copy32& src);
};
DECOMP_OFFSET_ASSERT(Copy32, m_lo, 0x00);
DECOMP_OFFSET_ASSERT(Copy32, m_hi, 0x10);

struct Copy48F {
    u32 m_w0,  m_w1,  m_w2,  m_w3;
    u32 m_w4,  m_w5,  m_w6,  m_w7;
    u32 m_w8,  m_w9,  m_w10, m_w11;
    u32 m_w12, m_w13, m_w14, m_w15;
    float m_f;     // +0x40
    u32 m_g;       // +0x44
    Copy48F(const Copy48F& src);
};
DECOMP_OFFSET_ASSERT(Copy48F, m_f, 0x40);
DECOMP_OFFSET_ASSERT(Copy48F, m_g, 0x44);

// ---------------------------------------------------------------------------
// Eight floats at +0x00, cleared by the constructor.
// ---------------------------------------------------------------------------
struct F8 {
    float m_v[8];   // +0x00..+0x1F
    F8();
};

// ---------------------------------------------------------------------------
// Hash table: current slot at +0x08, slot count at +0x0C, table at +0x10.
// ---------------------------------------------------------------------------
struct HashTable {
    u8 m_pad00[0x08];   // +0x00..+0x07
    s32 m_cur;          // +0x08
    s32 m_count;        // +0x0C
    u8* m_table;        // +0x10
    void* At(int index);
};
DECOMP_OFFSET_ASSERT(HashTable, m_cur, 0x08);
DECOMP_OFFSET_ASSERT(HashTable, m_count, 0x0C);
DECOMP_OFFSET_ASSERT(HashTable, m_table, 0x10);

// -------------------------------------------------------------------------
// 0x40-byte record with a state dword at +0x10, and the pool that owns an
// array of them at +0x20 with its count at +0x08.
// -------------------------------------------------------------------------
struct Slot64 {
    u8 m_pad00[0x30];    // +0x00..+0x2F
    u32 m_state;         // +0x30
    u8 m_pad34[0x0C];     // +0x34..+0x3F
};
DECOMP_OFFSET_ASSERT(Slot64, m_state, 0x30);
DECOMP_SIZE_ASSERT(Slot64, 0x40);

struct SlotPool {
    u8 m_pad00[0x08];    // +0x00..+0x07
    s32 m_count;         // +0x08
    u8 m_pad0C[0x14];     // +0x0C..+0x1F
    Slot64 m_items[1];   // +0x20
    void Push();
};
DECOMP_OFFSET_ASSERT(SlotPool, m_count, 0x08);
DECOMP_OFFSET_ASSERT(SlotPool, m_items, 0x20);

// ---------------------------------------------------------------------------
// Inline-buffer vectors: data pointer, size, capacity word (high bit marks an
// inline buffer), then the buffer itself.
// ---------------------------------------------------------------------------
struct PtrRangeA {
    u32 m_begin;   // +0x00
    u32 m_end;     // +0x04
    u32 m_flags;   // +0x08
    PtrRangeA(u32 begin, u32 end, u32 flags);
};
DECOMP_OFFSET_ASSERT(PtrRangeA, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(PtrRangeA, m_end, 0x04);
DECOMP_OFFSET_ASSERT(PtrRangeA, m_flags, 0x08);

struct PtrRangeB {
    u32 m_begin;   // +0x00
    u32 m_end;     // +0x04
    u32 m_flags;   // +0x08
    PtrRangeB(u32 begin, u32 end, u32 flags);
};
DECOMP_OFFSET_ASSERT(PtrRangeB, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(PtrRangeB, m_end, 0x04);
DECOMP_OFFSET_ASSERT(PtrRangeB, m_flags, 0x08);

struct PtrRangeC {
    u32 m_begin;   // +0x00
    u32 m_end;     // +0x04
    u32 m_flags;   // +0x08
    PtrRangeC(u32 begin, u32 end, u32 flags);
};
DECOMP_OFFSET_ASSERT(PtrRangeC, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(PtrRangeC, m_end, 0x04);
DECOMP_OFFSET_ASSERT(PtrRangeC, m_flags, 0x08);

struct PtrRangeD {
    u32 m_begin;   // +0x00
    u32 m_end;     // +0x04
    u32 m_flags;   // +0x08
    PtrRangeD(u32 begin, u32 end, u32 flags);
};
DECOMP_OFFSET_ASSERT(PtrRangeD, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(PtrRangeD, m_end, 0x04);
DECOMP_OFFSET_ASSERT(PtrRangeD, m_flags, 0x08);

// ---------------------------------------------------------------------------
// Inline-buffer vectors: data pointer, size, capacity word (high bit marks an
// inline buffer), then the buffer itself.
// ---------------------------------------------------------------------------
struct InlineVecA {
    u32* m_data;       // +0x00
    u32 m_size;        // +0x04
    u32 m_capacity;    // +0x08
    u32 m_buf[8];      // +0x0C
    InlineVecA(u32 n);
};
DECOMP_OFFSET_ASSERT(InlineVecA, m_data, 0x00);
DECOMP_OFFSET_ASSERT(InlineVecA, m_size, 0x04);
DECOMP_OFFSET_ASSERT(InlineVecA, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(InlineVecA, m_buf, 0x0C);

struct InlineVecB {
    u32* m_data;       // +0x00
    u32 m_size;        // +0x04
    u32 m_capacity;    // +0x08
    u32 m_buf[8];      // +0x0C
    InlineVecB(u32 n);
};
DECOMP_OFFSET_ASSERT(InlineVecB, m_data, 0x00);
DECOMP_OFFSET_ASSERT(InlineVecB, m_size, 0x04);
DECOMP_OFFSET_ASSERT(InlineVecB, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(InlineVecB, m_buf, 0x0C);

struct InlineVecC {
    u32* m_data;       // +0x00
    u32 m_size;        // +0x04
    u32 m_capacity;    // +0x08
    u32 m_buf[8];      // +0x0C
    InlineVecC(u32 n);
};
DECOMP_OFFSET_ASSERT(InlineVecC, m_data, 0x00);
DECOMP_OFFSET_ASSERT(InlineVecC, m_size, 0x04);
DECOMP_OFFSET_ASSERT(InlineVecC, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(InlineVecC, m_buf, 0x0C);

struct InlineVecD {
    u8 m_pad00[0x04];   // +0x00
    u32* m_data;        // +0x04
    u32 m_size;         // +0x08
    u32 m_capacity;     // +0x0C
    u32 m_buf[8];       // +0x10
    InlineVecD();
};
DECOMP_OFFSET_ASSERT(InlineVecD, m_data, 0x04);
DECOMP_OFFSET_ASSERT(InlineVecD, m_size, 0x08);
DECOMP_OFFSET_ASSERT(InlineVecD, m_capacity, 0x0C);
DECOMP_OFFSET_ASSERT(InlineVecD, m_buf, 0x10);

// ---------------------------------------------------------------------------
// Nine floats at +0x00, cleared by Init().
// ---------------------------------------------------------------------------
struct F9 {
    float m_v[9];   // +0x00..+0x23
    void Init();
};

// ---------------------------------------------------------------------------
// Eighteen floats at +0x00, cleared by the constructor.
// ---------------------------------------------------------------------------
struct F18 {
    float m_v[18];   // +0x00..+0x47
    F18();
};

// ---------------------------------------------------------------------------
// Mixed float/integer block: twelve floats, two dwords, six floats, one byte.
// ---------------------------------------------------------------------------
struct Mixed {
    float m_f[12];   // +0x00..+0x2F
    u32 m_x;         // +0x30
    u32 m_y;         // +0x34
    float m_g[6];    // +0x38..+0x4F
    u8 m_b;          // +0x50
    void Init();
};
DECOMP_OFFSET_ASSERT(Mixed, m_x, 0x30);
DECOMP_OFFSET_ASSERT(Mixed, m_y, 0x34);
DECOMP_OFFSET_ASSERT(Mixed, m_g, 0x38);
DECOMP_OFFSET_ASSERT(Mixed, m_b, 0x50);

// ---------------------------------------------------------------------------
// A float pair.
// ---------------------------------------------------------------------------
struct PairF {
    float m_a;   // +0x00
    float m_b;   // +0x04
    void Init();
};
DECOMP_OFFSET_ASSERT(PairF, m_a, 0x00);
DECOMP_OFFSET_ASSERT(PairF, m_b, 0x04);

// ---------------------------------------------------------------------------
// Eight floats then four more: the second group is set to the negation of
// four globals, the first group is cleared.
// ---------------------------------------------------------------------------
struct MatX {
    float m_a[8];   // +0x00..+0x1F
    float m_b[4];   // +0x20..+0x2F
    void Init();
};
DECOMP_OFFSET_ASSERT(MatX, m_b, 0x20);

// ---------------------------------------------------------------------------
// Objects whose first dword is a vtable pointer.
// ---------------------------------------------------------------------------
struct VtA {
    void* m_vtbl;   // +0x00
    VtA(u32 unused);
};
DECOMP_OFFSET_ASSERT(VtA, m_vtbl, 0x00);

struct VtB {
    void* m_vtbl;   // +0x00
    VtB(u32 unused);
};
DECOMP_OFFSET_ASSERT(VtB, m_vtbl, 0x00);

// ---------------------------------------------------------------------------
// Constructed object with a vtable at +0x00, a word at +0x06 and five dwords.
// ---------------------------------------------------------------------------
struct Obj1330 {
    void* m_vtbl;      // +0x00
    u16 m_w04;         // +0x04
    u16 m_w06;         // +0x06
    u32 m_08;          // +0x08
    u32 m_0C;          // +0x0C
    u32 m_10;          // +0x10
    u32 m_14;          // +0x14
    u32 m_18;          // +0x18
    Obj1330();
};
DECOMP_OFFSET_ASSERT(Obj1330, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(Obj1330, m_w06, 0x06);
DECOMP_OFFSET_ASSERT(Obj1330, m_08, 0x08);
DECOMP_OFFSET_ASSERT(Obj1330, m_0C, 0x0C);
DECOMP_OFFSET_ASSERT(Obj1330, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Obj1330, m_14, 0x14);
DECOMP_OFFSET_ASSERT(Obj1330, m_18, 0x18);

// ---------------------------------------------------------------------------
// Constructed object with a vtable at +0x00, a word at +0x06, a byte pair at
// +0x08, and a block of members up to +0x30.
// ---------------------------------------------------------------------------
struct Obj700 {
    void* m_vtbl;      // +0x00
    u16 m_w04;         // +0x04
    u16 m_w06;         // +0x06
    u8 m_b08;          // +0x08
    u8 m_b09;          // +0x09
    u8 m_pad0A[0x06];   // +0x0A..+0x0F
    u32 m_10;          // +0x10
    u32 m_14;          // +0x14
    u32 m_18;          // +0x18
    u32 m_1C;          // +0x1C
    u16 m_w20;         // +0x20
    u16 m_w22;         // +0x22
    u32 m_24;          // +0x24
    u32 m_28;          // +0x28
    float m_2C;        // +0x2C
    float m_30;        // +0x30
    Obj700();
};
DECOMP_OFFSET_ASSERT(Obj700, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(Obj700, m_w06, 0x06);
DECOMP_OFFSET_ASSERT(Obj700, m_b08, 0x08);
DECOMP_OFFSET_ASSERT(Obj700, m_b09, 0x09);
DECOMP_OFFSET_ASSERT(Obj700, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Obj700, m_14, 0x14);
DECOMP_OFFSET_ASSERT(Obj700, m_18, 0x18);
DECOMP_OFFSET_ASSERT(Obj700, m_1C, 0x1C);
DECOMP_OFFSET_ASSERT(Obj700, m_w22, 0x22);
DECOMP_OFFSET_ASSERT(Obj700, m_24, 0x24);
DECOMP_OFFSET_ASSERT(Obj700, m_2C, 0x2C);
DECOMP_OFFSET_ASSERT(Obj700, m_30, 0x30);

// ---------------------------------------------------------------------------
// Object with a vtable at +0x00, a word at +0x06, a float at +0x08, a word at
// +0x0C.
// ---------------------------------------------------------------------------
struct Obj1bb90 {
    void* m_vtbl;    // +0x00
    u16 m_w04;       // +0x04
    u16 m_w06;       // +0x06
    float m_f08;     // +0x08
    u16 m_w0C;       // +0x0C
    Obj1bb90(u8 a, float f);
    void SetFlag();
};
DECOMP_OFFSET_ASSERT(Obj1bb90, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(Obj1bb90, m_w06, 0x06);
DECOMP_OFFSET_ASSERT(Obj1bb90, m_f08, 0x08);
DECOMP_OFFSET_ASSERT(Obj1bb90, m_w0C, 0x0C);

// ---------------------------------------------------------------------------
// 0x20-byte element used by the fill helper.
// ---------------------------------------------------------------------------
struct Elem32 {
    u32 m_w[8];   // +0x00..+0x1F
};
DECOMP_SIZE_ASSERT(Elem32, 0x20);

struct Elem224 {
    u8 m_data[0xE0];   // +0x00..+0xDF
};
DECOMP_SIZE_ASSERT(Elem224, 0xE0);

// ---------------------------------------------------------------------------
// Threshold predicate: reports whether the dword at +0x08 is below 0x37.
// ---------------------------------------------------------------------------
struct Cmp37 {
    u8 m_pad00[0x08];   // +0x00..+0x07
    s32 m_value;        // +0x08
    void Check(bool* out);
};
DECOMP_OFFSET_ASSERT(Cmp37, m_value, 0x08);

// ---------------------------------------------------------------------------
// Pool of two record arrays: 0x40-byte records at +0x50 (count at +0x08) and
// 0x50-byte records at +0xFB4 (count at +0x10). Reset() clears the state
// dword of each live record.
// ---------------------------------------------------------------------------
struct Rec40 {
    u32 m_state;        // +0x00
    u8 m_pad04[0x3C];    // +0x04..+0x3F
};
DECOMP_SIZE_ASSERT(Rec40, 0x40);

struct Rec50 {
    u32 m_state;        // +0x00
    u8 m_pad04[0x4C];    // +0x04..+0x4F
};
DECOMP_SIZE_ASSERT(Rec50, 0x50);

struct Pool2 {
    u8 m_pad00[0x08];    // +0x00..+0x07
    s32 m_count40;       // +0x08
    u8 m_pad0C[0x04];    // +0x0C..+0x0F
    s32 m_count50;       // +0x10
    u8 m_pad14[0x3C];    // +0x14..+0x4F
    Rec40 m_rec40[1];    // +0x50
    u8 m_pad90[0xF24];   // +0x90..+0xFB3
    Rec50 m_rec50[1];    // +0xFB4
    void Reset();
};
DECOMP_OFFSET_ASSERT(Pool2, m_count40, 0x08);
DECOMP_OFFSET_ASSERT(Pool2, m_count50, 0x10);
DECOMP_OFFSET_ASSERT(Pool2, m_rec40, 0x50);
DECOMP_OFFSET_ASSERT(Pool2, m_rec50, 0xFB4);

// ---------------------------------------------------------------------------
// Transform-like record: four dwords then four floats.
// ---------------------------------------------------------------------------
struct Mat4x2 {
    u32 m_w0;     // +0x00
    u32 m_w1;     // +0x04
    u32 m_w2;     // +0x08
    u32 m_w3;     // +0x0C
    float m_f0;   // +0x10
    float m_f1;   // +0x14
    float m_f2;   // +0x18
    float m_f3;   // +0x1C
};
DECOMP_OFFSET_ASSERT(Mat4x2, m_f0, 0x10);
DECOMP_OFFSET_ASSERT(Mat4x2, m_f3, 0x1C);
DECOMP_SIZE_ASSERT(Mat4x2, 0x20);

// ---------------------------------------------------------------------------
// Array of Mat4x2 at +0x38 indexed by the u16 at +0x50; Get() copies one
// record out with the w component forced to zero.
// ---------------------------------------------------------------------------
struct CopyElem {
    u8 m_pad00[0x38];   // +0x00..+0x37
    Mat4x2* m_items;    // +0x38
    u8 m_pad3C[0x14];   // +0x3C..+0x4F
    u16 m_index;        // +0x50
    void Get(Mat4x2* out);
};
DECOMP_OFFSET_ASSERT(CopyElem, m_items, 0x38);
DECOMP_OFFSET_ASSERT(CopyElem, m_index, 0x50);

// ---------------------------------------------------------------------------
// Handle table: 0x40-byte items at +0x08, secondary pointer map at +0x74.
// ---------------------------------------------------------------------------
struct Node {
    u8 m_pad00[0x04];   // +0x00
    u32 m_04;           // +0x04
    u8 m_pad08[0x10];   // +0x08..+0x17
    u32 m_18;           // +0x18
    u8 m_pad1C[0x1C];   // +0x1C..+0x37
    u32* m_p38;         // +0x38
};
DECOMP_OFFSET_ASSERT(Node, m_04, 0x04);
DECOMP_OFFSET_ASSERT(Node, m_18, 0x18);
DECOMP_OFFSET_ASSERT(Node, m_p38, 0x38);

struct HandleItem {
    u8 m_pad00[0x20];   // +0x00..+0x1F
    u8 m_b20;           // +0x20
    Node* m_node;       // +0x24
    u32 m_28;           // +0x28
    u8 m_pad2C[0x0A];    // +0x2C..+0x35
    u16 m_w36;          // +0x36
    u32 m_idx38;        // +0x38
    u8 m_pad3C[0x04];   // +0x3C..+0x3F
};
DECOMP_OFFSET_ASSERT(HandleItem, m_b20, 0x20);
DECOMP_OFFSET_ASSERT(HandleItem, m_node, 0x24);
DECOMP_OFFSET_ASSERT(HandleItem, m_28, 0x28);
DECOMP_OFFSET_ASSERT(HandleItem, m_w36, 0x36);
DECOMP_OFFSET_ASSERT(HandleItem, m_idx38, 0x38);
DECOMP_SIZE_ASSERT(HandleItem, 0x40);

struct HandleTable {
    u8 m_pad00[0x08];       // +0x00..+0x07
    HandleItem* m_items;    // +0x08
    u8 m_pad0C[0x68];       // +0x0C..+0x73
    Node** m_map;           // +0x74
    u32 Get(u32 handle, u32 extra);
    u32 Get2(u32 handle, u32 extra);
    bool Set(u32 handle, u32 value);
};
DECOMP_OFFSET_ASSERT(HandleTable, m_items, 0x08);
DECOMP_OFFSET_ASSERT(HandleTable, m_map, 0x74);

}  // namespace exe_ag
