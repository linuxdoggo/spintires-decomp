#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00820000..0x0083ffff leaf helpers (unit exe/exe_ah).
//
// Every function here has a standard ABI (__thiscall / __cdecl / __stdcall).
// The range is dense with tiny container accessors that repeat byte-for-byte
// across unrelated classes; each struct models one layout shape and the
// lettered/numbered methods are the individual sites, each annotated with its
// VA in exe_ah.cpp. The suffix of a method name is the low 16 bits of its VA.
//
// SpinTires.exe has no PE .reloc section: every data reference (vtable
// pointer, float constant, global) is pinned with an explicit
// `// RELOC: <off> DIR32 <symbol>` annotation in exe_ah.cpp.
// ---------------------------------------------------------------------------

namespace exe_ah {

// ---------------------------------------------------------------------------
// ClearObj: one word at +0x04, cleared.
// ---------------------------------------------------------------------------
struct ClearObj {
    u8 m_pad00[4];   // +0x00
    u32 m4;          // +0x04
    void Clear_2640();
    void Clear_7540();
    void Clear_7690();
    void Clear_a170();
    void Clear_a2b0();
};
DECOMP_OFFSET_ASSERT(ClearObj, m4, 0x04);

// ---------------------------------------------------------------------------
// TakeObj: first word is released (returned and nulled).
// ---------------------------------------------------------------------------
struct TakeObj {
    u32* m0;   // +0x00
    u32* Take_1ff0();
    u32* Take_2000();
    u32* Take_2010();
    u32* Take_2020();
    u32* Take_2030();
    u32* Take_2040();
    u32* Take_2050();
    u32* Take_2410();
};
DECOMP_OFFSET_ASSERT(TakeObj, m0, 0x00);

// ---------------------------------------------------------------------------
// VtObj: installs a vtable pointer; the site at 0x8207a0 also takes an unused
// 4-byte argument.
// ---------------------------------------------------------------------------
struct VtObj {
    void* m_vptr;   // +0x00
    VtObj* Init_1770();
    VtObj* Init_07a0(u32 arg);
    VtObj* Init_1ba0();
    VtObj* Init_1c10();
    VtObj* Init_1c40();
    VtObj* Init_1c70();
    VtObj* Init_3d50();
    VtObj* Init_5cd0();
    VtObj* Init_5f80();
    VtObj* Init_64f0();
    VtObj* Init_6730();
    VtObj* Init_bc80();
};
DECOMP_OFFSET_ASSERT(VtObj, m_vptr, 0x00);

// ---------------------------------------------------------------------------
// PtrSet: plain pointer store at +0x00.
// ---------------------------------------------------------------------------
struct PtrSet {
    u32* m0;   // +0x00
    void Set_1410(u32* v);
};
DECOMP_OFFSET_ASSERT(PtrSet, m0, 0x00);

// ---------------------------------------------------------------------------
// PtrAssign: pointer store at +0x00 that returns this.
// ---------------------------------------------------------------------------
struct PtrAssign {
    u32* m0;   // +0x00
    PtrAssign* Assign_2420(u32* v);
    PtrAssign* Assign_2430(u32* v);
    PtrAssign* Assign_2a70(u32* v);
    PtrAssign* Assign_2d40(u32* v);
    PtrAssign* Assign_6fd0(u32* v);
    PtrAssign* Assign_1eb0(u32* v);
    PtrAssign* Assign_1db0(u32* v);
    PtrAssign* Assign_1ec0(u32* v);
};
DECOMP_OFFSET_ASSERT(PtrAssign, m0, 0x00);

// ---------------------------------------------------------------------------
// WordSet: 16-bit store at +0x00 that returns this.
// ---------------------------------------------------------------------------
struct WordSet {
    u16 m0;   // +0x00
    WordSet* Set_1dc0(u16 v);
    WordSet* Set_1dd0(u16 v);
    WordSet* Set_1e00(u16 v);
    WordSet* Set_1e10(u16 v);
    WordSet* Set_1e50(u16 v);
    WordSet* Set_1e60(u16 v);
    WordSet* Set_1e80(u16 v);
    WordSet* Set_1e90(u16 v);
};
DECOMP_OFFSET_ASSERT(WordSet, m0, 0x00);

// ---------------------------------------------------------------------------
// PairSet: two-word store at +0x04/+0x08.
// ---------------------------------------------------------------------------
struct PairSet {
    u32 m_pad00;   // +0x00
    u32 m4;        // +0x04
    u32 m8;        // +0x08
    void Set_1ef0(u32 a, u32 b);
    void Set_1f10(u32 a, u32 b);
    void Set_1f30(u32 a, u32 b);
    void Set_1f50(u32 a, u32 b);
    void Set_1f70(u32 a, u32 b);
};
DECOMP_OFFSET_ASSERT(PairSet, m4, 0x04);
DECOMP_OFFSET_ASSERT(PairSet, m8, 0x08);

// ---------------------------------------------------------------------------
// RangeA: (first, last, limit) triples; init clears first/last and stores the
// 0x80000000 "no owned storage" sentinel in limit. One method per site.
// ---------------------------------------------------------------------------
struct RangeA {
    u32 m_first;   // +0x00
    u32 m_last;    // +0x04
    u32 m_limit;   // +0x08
    RangeA* Init_2180();
    RangeA* Init_2310();
    RangeA* Init_21c0();
    RangeA* Init_21e0();
    RangeA* Init_2230();
    RangeA* Init_2280();
    RangeA* Init_22d0();
    RangeA* Init_23f0();
    RangeA* Init_2540();
    RangeA* Init_2ab0();
    RangeA* Init_2b60();
    RangeA* Init_6e20();
    RangeA* Init_6ee0();
    RangeA* Init_6f00();
    RangeA* Init_6f20();
    RangeA* Init_6f40();
    RangeA* Init_6f60();
    RangeA* Init_6f80();
    RangeA* Init_6fa0();
    RangeA* Init_7320();
    RangeA* Init_8fd0();
    RangeA* Init_a290();
    RangeA* Init_3a780();
    RangeA* Init_3caa0();
    RangeA* Init_3cd40();
    RangeA* Init_3d630();
};
DECOMP_OFFSET_ASSERT(RangeA, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RangeA, m_last, 0x04);
DECOMP_OFFSET_ASSERT(RangeA, m_limit, 0x08);

// ---------------------------------------------------------------------------
// Allocator: global allocator object (vptr at +0x00, free in vtable slot 4).
// ---------------------------------------------------------------------------
struct AllocVtbl {
    void* m0;   // +0x00
    void* m4;   // +0x04
    void* m8;   // +0x08
    void* mc;   // +0x0C
    void (__thiscall* Free)(void* self, void* p, u32 size);   // +0x10
};
DECOMP_OFFSET_ASSERT(AllocVtbl, Free, 0x10);

struct Allocator {
    AllocVtbl* m_vptr;   // +0x00
};
DECOMP_OFFSET_ASSERT(Allocator, m_vptr, 0x00);

// Thread-local pool header: the allocator pointer lives at +0x2C. This
// allocator's free entry sits in vtable slot 2.
struct PoolVtbl {
    void* m0;   // +0x00
    void* (__thiscall* Alloc)(void* self, u16 size);          // +0x04
    void (__thiscall* Free)(void* self, void* p, u32 size);   // +0x08
};
DECOMP_OFFSET_ASSERT(PoolVtbl, Alloc, 0x04);
DECOMP_OFFSET_ASSERT(PoolVtbl, Free, 0x08);

struct PoolAllocator {
    PoolVtbl* m_vptr;   // +0x00
};

struct TlsPool {
    u8 m_pad00[0x2c];         // +0x00..+0x2B
    PoolAllocator* m_alloc;   // +0x2C
};
DECOMP_OFFSET_ASSERT(TlsPool, m_alloc, 0x2C);

void Free4(void* p);
void Free12(void* p);
void Free12_5f90(void* p);
void Free12_6500(void* p);
void Free12_6740(void* p);
void Free12_bc90(void* p);

// Record whose size word at +0x04 is passed to the pool free.
struct FreeRec {
    u32 m0;   // +0x00
    u16 m4;   // +0x04
};
DECOMP_OFFSET_ASSERT(FreeRec, m4, 0x04);

void FreeRec_3300(FreeRec* p);
void FreeRec_35d0(FreeRec* p);
void FreeRec_37e0(FreeRec* p);
void FreeRec_4200(FreeRec* p);
void FreeRec_4a40(FreeRec* p);
void FreeRec_54a0(FreeRec* p);
void FreeRec_5ab0(FreeRec* p);
void FreeRec_a860(FreeRec* p);

// ---------------------------------------------------------------------------
// GrowObj: capacity-masked list header; grows storage through a shared helper
// when the requested element count exceeds the current capacity.
// ---------------------------------------------------------------------------
struct GrowObj {
    u8 m_pad00[8];   // +0x00..+0x07
    u32 m8;          // +0x08
    u32* Grow_ff0(u32* ctx, int n);
    u32* Grow_020(u32* ctx, int n);
    u32* Grow_050(u32* ctx, int n);
    u32* Grow_080(u32* ctx, int n);
    u32* Grow_100(u32* ctx, int n);
    u32* Grow_180(u32* ctx, int n);
    u32* Grow_2b0(u32* ctx, int n);
    u32* Grow_d2f0(int n);
    u32* Grow_d370(int n);
    u32* Grow_d3a0(int n);
    u32* Grow_d3d0(int n);
    u32* Grow_d410(int n);
    u32* Grow_d440(int n);
    u32* Grow_d470(int n);
};
DECOMP_OFFSET_ASSERT(GrowObj, m8, 0x08);

// ---------------------------------------------------------------------------
// PushObj: same capacity-masked header; appends one element and returns its
// address. The element size is a per-site constant.
// ---------------------------------------------------------------------------
struct PushObj {
    u8* m_data;   // +0x00
    int m_count;  // +0x04
    int m8;       // +0x08
    u8* Push_4d0(u32* ctx);
    u8* Push_ad30(u32* ctx);
    u8* Push_830(u32* ctx);
    u8* Push_8ee0(u32* ctx);
    u8* Push_d860();
    u8* Push_f5a0();
    u8* Push_7c50();
    u8* Push_7c80();
    u8* Push_8f20();
    u8* Push_9d10();
    u8* Push_9fb0();
    u8* Push_cec0();
    void Rel_ef30();
    void Rel_730();
    void Rel_560();
    void Rel_75d0();
    void Rel_7610();
    void Rel_8e60();
    void Rel_8ea0();
    void Rel_96a0();
    void Rel_c3d0();
    void Rel_7f0();
    void Rel_7b20();
    void Rel_cd60();
    void Rel_500(Allocator* a);
    void Rel_2c0(Allocator* a);
    void Rel_ce0(Allocator* a);
    void Rel_d770(Allocator* a);
};
DECOMP_OFFSET_ASSERT(PushObj, m_count, 0x04);
DECOMP_OFFSET_ASSERT(PushObj, m8, 0x08);

// Same header, shifted 0x10 bytes into the object.
struct RelObj10 {
    u8 m_pad00[0x10];   // +0x00..+0x0F
    u8* m_data;         // +0x10
    int m_count;        // +0x14
    int m8;             // +0x18
    void Rel_9610();
};
DECOMP_OFFSET_ASSERT(RelObj10, m_data, 0x10);
DECOMP_OFFSET_ASSERT(RelObj10, m_count, 0x14);
DECOMP_OFFSET_ASSERT(RelObj10, m8, 0x18);

// ---------------------------------------------------------------------------
// TripleSet: three-word store at +0x00/+0x04/+0x08.
// ---------------------------------------------------------------------------
struct TripleSet {
    u32 m0;   // +0x00
    u32 m4;   // +0x04
    u32 m8;   // +0x08
    TripleSet* Set_1d70(u32 a, u32 b, u32 c);
    void Set_2d50(u32 a, u32 b, u32 c);
    void Set_273c0(u32 a, u32 b, u32 c, u32 d);
    void Set_2acc0(u32 a, u32 b, u32 c, u32 d);
    void Set_2d520(u32 a, u32 b, u32 c);
    void Set_2ef70(u32 a, u32 b, u32 c);
};
DECOMP_OFFSET_ASSERT(TripleSet, m0, 0x00);
DECOMP_OFFSET_ASSERT(TripleSet, m4, 0x04);
DECOMP_OFFSET_ASSERT(TripleSet, m8, 0x08);

// ---------------------------------------------------------------------------
// FlagsObj: masked flag word at +0x08.
// ---------------------------------------------------------------------------
struct FlagsObj {
    u8 m_pad00[8];   // +0x00..+0x07
    u32 m8;          // +0x08
    u32 GetFlags_24f0() const;
    u32 GetFlags_2610() const;
    u32 GetFlags_26f0() const;
    u32 GetFlags_2d10() const;
    u32 GetFlags_2d70() const;
};
DECOMP_OFFSET_ASSERT(FlagsObj, m8, 0x08);

// ---------------------------------------------------------------------------
// SubObj: word at +0x04 decremented by the argument.
// ---------------------------------------------------------------------------
struct SubObj {
    u32 m_pad00;   // +0x00
    u32 m4;        // +0x04
    void Sub_26e0(u32 n);
    void Sub_76e0(u32 n);
    void Sub_a300(u32 n);
    void Sub_ad20(u32 n);
};
DECOMP_OFFSET_ASSERT(SubObj, m4, 0x04);

// ---------------------------------------------------------------------------
// ByteQuad: four bytes at +0x04, read/written big-endian.
// ---------------------------------------------------------------------------
struct ByteQuad {
    u8 m_pad00[4];   // +0x00
    u8 m4;           // +0x04
    u8 m5;           // +0x05
    u8 m6;           // +0x06
    u8 m7;           // +0x07
    u32 GetBE_12d0() const;
    void SetBE_12f0(u32 v);
};
DECOMP_OFFSET_ASSERT(ByteQuad, m4, 0x04);
DECOMP_OFFSET_ASSERT(ByteQuad, m5, 0x05);
DECOMP_OFFSET_ASSERT(ByteQuad, m6, 0x06);
DECOMP_OFFSET_ASSERT(ByteQuad, m7, 0x07);

// ---------------------------------------------------------------------------
// FlagWord: 16-bit flags at +0x0C and a word at +0x18.
// ---------------------------------------------------------------------------
struct FlagWord {
    u8 m_pad00[12];   // +0x00..+0x0B
    u16 mc;           // +0x0C
    u8 m_pad0e[0x0a]; // +0x0E..+0x17
    u32 m18;          // +0x18
    void Set_1370(bool f, u32 v);
};
DECOMP_OFFSET_ASSERT(FlagWord, mc, 0x0C);
DECOMP_OFFSET_ASSERT(FlagWord, m18, 0x18);

// ---------------------------------------------------------------------------
// HalfObj: 16-bit words at +0x00 and +0x04.
// ---------------------------------------------------------------------------
struct HalfObj {
    u16 m0;           // +0x00
    u8 m_pad02[2];    // +0x02
    u16 m4;           // +0x04
    u32 GetBit_13f0() const;
    int IsNonZero_1e40() const;
    bool IsNotFFFF_1ea0() const;
};
DECOMP_OFFSET_ASSERT(HalfObj, m0, 0x00);
DECOMP_OFFSET_ASSERT(HalfObj, m4, 0x04);

// ---------------------------------------------------------------------------
// Byte3: byte at +0x03 and a 16-bit word at +0x04.
// ---------------------------------------------------------------------------
struct Byte3 {
    u8 m_pad00[3];   // +0x00..+0x02
    u8 m3;           // +0x03
    u16 m4;          // +0x04
    u32 GetHigh_1d30() const;
    u32 Get14_1d40() const;
    u32 Get15_1d60() const;
};
DECOMP_OFFSET_ASSERT(Byte3, m3, 0x03);
DECOMP_OFFSET_ASSERT(Byte3, m4, 0x04);

// ---------------------------------------------------------------------------
// WordObj: one 32-bit word.
// ---------------------------------------------------------------------------
struct WordObj {
    u32 m0;   // +0x00
    bool IsNotMax_1ee0() const;
};
DECOMP_OFFSET_ASSERT(WordObj, m0, 0x00);

// ---------------------------------------------------------------------------
// Pair32: two 32-bit words.
// ---------------------------------------------------------------------------
struct Pair32 {
    u32 m0;   // +0x00
    u32 m4;   // +0x04
    void And_1420(u32* a, u32* b);
    void Or_1440(u32* a, u32* b);
    void Copy_1460(Pair32* p);
    void Fill_1480(u32 v);
    int Sum_1c30(Pair32* p);
    int Sum_1c60(Pair32* p);
    int Sum_1c90(Pair32* p);
    void And2_1490(u32* a, u32* b);
    void Or2_14b0(u32* a, u32* b);
};
DECOMP_OFFSET_ASSERT(Pair32, m0, 0x00);
DECOMP_OFFSET_ASSERT(Pair32, m4, 0x04);

// ---------------------------------------------------------------------------
// FloatObj: one float at +0x00.
// ---------------------------------------------------------------------------
struct FloatObj {
    float m_f;   // +0x00
    void Add_1600(float* a, float* b);
    void Add_1620(float* a);
    u32* Compare_1500(u32* out, float* b);
};
DECOMP_OFFSET_ASSERT(FloatObj, m_f, 0x00);

// ---------------------------------------------------------------------------
// Word2: low/high halves of a 33-bit-ish accumulator.
// ---------------------------------------------------------------------------
struct Word2 {
    u32 m_lo;   // +0x00
    u32 m_hi;   // +0x04
};
DECOMP_OFFSET_ASSERT(Word2, m_lo, 0x00);
DECOMP_OFFSET_ASSERT(Word2, m_hi, 0x04);

struct BitOps {
    u32 Index_1780(Word2* p);
};

// ---------------------------------------------------------------------------
// MapObj: signed word at +0x44 mapped onto a halved range.
// ---------------------------------------------------------------------------
struct MapObj {
    u8 m_pad00[0x44];   // +0x00..+0x43
    int m44;           // +0x44
    int Map_1bc0(int* v);
};
DECOMP_OFFSET_ASSERT(MapObj, m44, 0x44);

// ---------------------------------------------------------------------------
// InitObj: mixed init (1, 0, 0, 0).
// ---------------------------------------------------------------------------
struct InitObj {
    u32 m0;           // +0x00
    u8 m4;            // +0x04
    u8 m_pad05[3];    // +0x05..+0x07
    u32 m8;           // +0x08
    u8 mc;            // +0x0C
    InitObj* Init_1bf0();
};
DECOMP_OFFSET_ASSERT(InitObj, m4, 0x04);
DECOMP_OFFSET_ASSERT(InitObj, m8, 0x08);
DECOMP_OFFSET_ASSERT(InitObj, mc, 0x0C);

// ---------------------------------------------------------------------------
// Quad: four-word vector; component-wise shift conversions.
// ---------------------------------------------------------------------------
struct Quad {
    u32 m0;   // +0x00
    u32 m4;   // +0x04
    u32 m8;   // +0x08
    u32 mc;   // +0x0C
    void Shr4_2360(Quad* p);
    void Shl28_2390(Quad* p);
    void Shr28_23c0(Quad* p);
};
DECOMP_OFFSET_ASSERT(Quad, m0, 0x00);
DECOMP_OFFSET_ASSERT(Quad, m4, 0x04);
DECOMP_OFFSET_ASSERT(Quad, m8, 0x08);
DECOMP_OFFSET_ASSERT(Quad, mc, 0x0C);

// ---------------------------------------------------------------------------
// BoolOut: writes (mc != m0) through an out pointer.
// ---------------------------------------------------------------------------
struct BoolOut {
    u32 m0;          // +0x00
    u8 m_pad04[8];   // +0x04..+0x0B
    u32 mc;          // +0x0C
    bool* Set_2440(bool* out) const;
    u8* Set_2a80(u8* out) const;
    u8* Set_2b20(u8* out) const;
};
DECOMP_OFFSET_ASSERT(BoolOut, mc, 0x0C);

// ---------------------------------------------------------------------------
// Pair16: two 16-bit words copied from pointers.
// ---------------------------------------------------------------------------
struct Pair16 {
    u16 m0;   // +0x00
    u16 m2;   // +0x02
    Pair16* Set_25a0(u16* a, u16* b);
};
DECOMP_OFFSET_ASSERT(Pair16, m2, 0x02);

// ---------------------------------------------------------------------------
// CopyWords: forward 32-bit block copy.
// ---------------------------------------------------------------------------
void CopyWords(u32* dst, u32* src, int count);

// ---------------------------------------------------------------------------
// Byte-addressed list shapes: the element size differs per class but every
// At/Last body is `base + index * sizeof(element)`.
// ---------------------------------------------------------------------------
struct Elem80 {
    u8 m_raw[0x50];
};
DECOMP_SIZE_ASSERT(Elem80, 0x50);

struct List80 {
    Elem80* m_array;   // +0x00
    int m_count;       // +0x04
    Elem80* Last_2130();
    Elem80* At_2340(int index);
};
DECOMP_OFFSET_ASSERT(List80, m_count, 0x04);

struct List4 {
    u8* m_data;   // +0x00
    u8* At_2150(int index);
    u8* At_2670(int index);
};
DECOMP_OFFSET_ASSERT(List4, m_data, 0x00);

struct List8 {
    u8* m_data;   // +0x00
    u8* At_2200(int index);
    u8* At_2210(int index);
    u8* At_2250(int index);
    u8* At_2260(int index);
    u8* At_6d50(u16 index);
    u8* At_6d60(u16 index);
    u8* At_6d90(u16 index);
    u8* At_6da0(u16 index);
    u8* At_6dc0(u16 index);
};
DECOMP_OFFSET_ASSERT(List8, m_data, 0x00);

struct List32 {
    u8* m_data;   // +0x00
    u8* At_22a0(int index);
    u8* At_22b0(int index);
    u8* At_6dd0(u16 index);
    u8* At_6df0(u16 index);
};
DECOMP_OFFSET_ASSERT(List32, m_data, 0x00);

struct List64 {
    u8* m_data;   // +0x00
    u8 m_pad04[8]; // +0x04..+0x0B
    u32 m12;      // +0x0C
    u8* At_21a0(int index);
    u8* At_6d30(u16 index);
    void Set_6d10(u16 index);
};
DECOMP_OFFSET_ASSERT(List64, m_data, 0x00);
DECOMP_OFFSET_ASSERT(List64, m12, 0x0C);

struct List12 {
    u8* m_data;   // +0x00
    u8* At_22f0(int index);
    u8* At_6e00(int index);
};
DECOMP_OFFSET_ASSERT(List12, m_data, 0x00);

struct List96 {
    u8* m_data;   // +0x00
    u8* At_2b90(int index);
};
DECOMP_OFFSET_ASSERT(List96, m_data, 0x00);

struct List6 {
    u8* m_data;   // +0x00
    u8* At_2bd0(int index);
};
DECOMP_OFFSET_ASSERT(List6, m_data, 0x00);

struct List48 {
    u8* m_data;   // +0x00
    u8* At_2be0(int index);
};
DECOMP_OFFSET_ASSERT(List48, m_data, 0x00);

// ---------------------------------------------------------------------------
// BumpObj: byte cursor advanced by a 16-byte-aligned amount.
// ---------------------------------------------------------------------------
struct BumpObj {
    u32 m0;   // +0x00
    u32 Bump_3370(u32 n);
};
DECOMP_OFFSET_ASSERT(BumpObj, m0, 0x00);

// ---------------------------------------------------------------------------
// PtrSlot: pointer at +0x00; a word is stored through it at +0x04.
// ---------------------------------------------------------------------------
struct PtrSlot {
    u32* m0;   // +0x00
    void Set4_3400(u32 v);
};
DECOMP_OFFSET_ASSERT(PtrSlot, m0, 0x00);

// ---------------------------------------------------------------------------
// Grid2: byte-addressed element grid; element dimensions at +0x0C/+0x0D.
// ---------------------------------------------------------------------------
struct Grid2 {
    u8* m_data;       // +0x00
    u8 m_pad04[8];    // +0x04..+0x0B
    u8 m12;           // +0x0C
    u8 m13;           // +0x0D
    u8* At_3410(int i);
    u8* At_3430(int i);
    u32 Get32_3450(int i);
    void Set32_3490(int i, u32 v);
};
DECOMP_OFFSET_ASSERT(Grid2, m12, 0x0C);
DECOMP_OFFSET_ASSERT(Grid2, m13, 0x0D);

// ---------------------------------------------------------------------------
// Table14: pointer table at +0x14.
// ---------------------------------------------------------------------------
struct Table14 {
    u8 m_pad00[0x14];   // +0x00..+0x13
    u32* m_table;      // +0x14
    u32 Get_36f0(int i) const;
};
DECOMP_OFFSET_ASSERT(Table14, m_table, 0x14);

// ---------------------------------------------------------------------------
// List80B: 0x50-byte elements with a count; first word and +0x10 of the last.
// ---------------------------------------------------------------------------
struct Elem80B {
    u32 m0;             // +0x00
    u8 m_pad04[0x0c];   // +0x04..+0x0F
    u32 m10;            // +0x10
    u8 m_pad14[0x3c];   // +0x14..+0x4F
};
DECOMP_SIZE_ASSERT(Elem80B, 0x50);
DECOMP_OFFSET_ASSERT(Elem80B, m10, 0x10);

struct List80B {
    Elem80B* m_array;   // +0x00
    int m_count;        // +0x04
    u32 GetFirst_3720();
    u32* Get10_3730();
};
DECOMP_OFFSET_ASSERT(List80B, m_count, 0x04);

// ---------------------------------------------------------------------------
// Init53: mixed init block.
// ---------------------------------------------------------------------------
struct Init53 {
    u8 m_pad00[0x22];   // +0x00..+0x21
    u16 m22;           // +0x22
    u32 m24;           // +0x24
    u32 m28;           // +0x28
    u8 m_pad2c[4];     // +0x2C..+0x2F
    u16 m30;           // +0x30
    u16 m32;           // +0x32
    u16 m34;           // +0x34
    u16 m36;           // +0x36
    int m38;           // +0x38
    u16 m3c;           // +0x3C
    Init53* Init_3770();
    bool IsEmpty_37b0() const;
};
DECOMP_OFFSET_ASSERT(Init53, m22, 0x22);
DECOMP_OFFSET_ASSERT(Init53, m24, 0x24);
DECOMP_OFFSET_ASSERT(Init53, m30, 0x30);
DECOMP_OFFSET_ASSERT(Init53, m32, 0x32);
DECOMP_OFFSET_ASSERT(Init53, m38, 0x38);

// ---------------------------------------------------------------------------
// WordInit: two 16-bit words at +0x04/+0x06.
// ---------------------------------------------------------------------------
struct WordInit {
    u16 m_pad0;   // +0x00
    u16 m_pad2;   // +0x02
    u16 m4;       // +0x04
    u16 m6;       // +0x06
    WordInit* Init_37c0();
};
DECOMP_OFFSET_ASSERT(WordInit, m4, 0x04);
DECOMP_OFFSET_ASSERT(WordInit, m6, 0x06);

// ---------------------------------------------------------------------------
// WordRef: 16-bit word at +0x00 compared against an argument.
// ---------------------------------------------------------------------------
struct WordRef {
    u16 m0;   // +0x00
    u16 m2;   // +0x02
    u16 m4;   // +0x04
    int Less_6d00(u16 v) const;
    u16* Get4_6d80(u16* out) const;
};
DECOMP_OFFSET_ASSERT(WordRef, m4, 0x04);

// ---------------------------------------------------------------------------
// Trio: word + two 16-bit words.
// ---------------------------------------------------------------------------
struct Trio {
    u32 m0;   // +0x00
    u16 m4;   // +0x04
    u16 m6;   // +0x06
    Trio* Assign_6ca0(Trio* p);
};
DECOMP_OFFSET_ASSERT(Trio, m4, 0x04);
DECOMP_OFFSET_ASSERT(Trio, m6, 0x06);

// ---------------------------------------------------------------------------
// Item8: two-word record sorted descending on m_lo, ascending on m_hi.
// ---------------------------------------------------------------------------
struct Item8 {
    u32 m_lo;   // +0x00
    u32 m_hi;   // +0x04
};
DECOMP_OFFSET_ASSERT(Item8, m_hi, 0x04);

void SortDesc_7550(Item8* a, int n);
void SortDesc_d690(Item8* a, int n);

// ---------------------------------------------------------------------------
// List8B: 8-byte elements; the trailing clear releases every element.
// ---------------------------------------------------------------------------
struct Elem8B {
    u32 m0;   // +0x00
    u16 m4;   // +0x04
    u16 m6;   // +0x06
};
DECOMP_OFFSET_ASSERT(Elem8B, m4, 0x04);

struct List8B {
    Elem8B* m_data;   // +0x00
    int m_count;      // +0x04
    u32 m8;           // +0x08
    u32 mc;           // +0x0C
    void Clear_75a0();
    void Set_d2c0(u16 index);
};
DECOMP_OFFSET_ASSERT(List8B, m_count, 0x04);
DECOMP_OFFSET_ASSERT(List8B, mc, 0x0C);

// ---------------------------------------------------------------------------
// List64Clear: 0x40-byte elements; fields at +0x24/+0x28/+0x36 are released.
// ---------------------------------------------------------------------------
struct Elem64 {
    u32 m0;             // +0x00
    u8 m_pad04[0x20];   // +0x04..+0x23
    u32 m24;            // +0x24
    u32 m28;            // +0x28
    u8 m_pad2c[0x0a];    // +0x2C..+0x35
    u16 m36;            // +0x36
    u8 m_pad38[4];       // +0x38..+0x3B
    u16 m3c;            // +0x3C
    u16 m3e;            // +0x3E
};
DECOMP_SIZE_ASSERT(Elem64, 0x40);
DECOMP_OFFSET_ASSERT(Elem64, m24, 0x24);
DECOMP_OFFSET_ASSERT(Elem64, m36, 0x36);
DECOMP_OFFSET_ASSERT(Elem64, m3c, 0x3C);

struct List64Clear {
    Elem64* m_data;   // +0x00
    int m_count;      // +0x04
    u32 m8;           // +0x08
    u32 mc;           // +0x0C
    void Clear_7550();
    void Set_d280(u16 index);
};
DECOMP_OFFSET_ASSERT(List64Clear, m_count, 0x04);
DECOMP_OFFSET_ASSERT(List64Clear, mc, 0x0C);

// ---------------------------------------------------------------------------
// Part54: two copied field runs (0x00..0x20 and 0x30..0x50).
// ---------------------------------------------------------------------------
struct Part54Out;

struct Part54 {
    u32 m00;            // +0x00
    u32 m04;            // +0x04
    u32 m08;            // +0x08
    u32 m0c;            // +0x0C
    u32 m10;            // +0x10
    u32 m14;            // +0x14
    u32 m18;            // +0x18
    u32 m1c;            // +0x1C
    u32 m20;            // +0x20
    u32 m24;            // +0x24
    u32 m28;            // +0x28
    u32 m2c;            // +0x2C
    u32 m30;            // +0x30
    u32 m34;            // +0x34
    u32 m38;            // +0x38
    u32 m3c;            // +0x3C
    u32 m40;            // +0x40
    u32 m44;            // +0x44
    u32 m48;            // +0x48
    u32 m4c;            // +0x4C
    u32 m50;            // +0x50
    Part54* Copy_ee20(Part54* p);
    Part54* Copy_eea0(Part54* p);
    void Get_ef90(Part54Out* out, u32 unused) const;
};
DECOMP_OFFSET_ASSERT(Part54, m20, 0x20);
DECOMP_OFFSET_ASSERT(Part54, m30, 0x30);
DECOMP_OFFSET_ASSERT(Part54, m50, 0x50);

// ---------------------------------------------------------------------------
// Part54Out: packed output of Part54::Get_ef90.
// ---------------------------------------------------------------------------
struct Part54Out {
    u32 m00;   // +0x00
    u32 m04;   // +0x04
    u32 m08;   // +0x08
    u32 m0c;   // +0x0C
    u32 m10;   // +0x10
    u32 m14;   // +0x14
    u32 m18;   // +0x18
    u32 m1c;   // +0x1C
    u32 m20;   // +0x20
    u8 m_pad24[0x0c];   // +0x24..+0x2F
    u32 m30;   // +0x30
};
DECOMP_OFFSET_ASSERT(Part54Out, m30, 0x30);

// ---------------------------------------------------------------------------
// BitSet: word array at +0x0C, bit capacity at +0x08.
// ---------------------------------------------------------------------------
struct BitSet {
    u8 m_pad00[8];    // +0x00..+0x07
    int m_size;       // +0x08
    u32 m_words[1];   // +0x0C
};
DECOMP_OFFSET_ASSERT(BitSet, m_size, 0x08);
DECOMP_OFFSET_ASSERT(BitSet, m_words, 0x0C);

struct BitRef {
    BitSet* m0;   // +0x00
    void Clear_1e0(int i);
};
DECOMP_OFFSET_ASSERT(BitRef, m0, 0x00);

// ---------------------------------------------------------------------------
// RangeB: (first, last, limit) with an all-ones limit.
// ---------------------------------------------------------------------------
struct RangeB {
    u32 m_first;   // +0x00
    u32 m_last;    // +0x04
    u32 m_limit;   // +0x08
    RangeB* Init_d320();
    RangeB* Init_d340();
};
DECOMP_OFFSET_ASSERT(RangeB, m_limit, 0x08);

// ---------------------------------------------------------------------------
// Clear2Obj: word at +0x04 cleared, word at +0x0C set to -1.
// ---------------------------------------------------------------------------
struct Clear2Obj {
    u8 m_pad00[4];   // +0x00
    u32 m4;          // +0x04
    u8 m_pad08[4];   // +0x08
    u32 mc;          // +0x0C
    void Clear_d360();
    void Clear_d400();
};
DECOMP_OFFSET_ASSERT(Clear2Obj, m4, 0x04);
DECOMP_OFFSET_ASSERT(Clear2Obj, mc, 0x0C);

// ---------------------------------------------------------------------------
// QuadInit: (first, last, limit, index) cleared with a sentinel limit.
// ---------------------------------------------------------------------------
struct QuadInit {
    u32 m0;   // +0x00
    u32 m4;   // +0x04
    u32 m8;   // +0x08
    u32 mc;   // +0x0C
    QuadInit* Init_9660();
    QuadInit* Init_9680();
    QuadInit* Init_3a7a0();
    QuadInit* Init_3a7c0();
    QuadInit* Init_3ca80();
    QuadInit* Init_3d460();
};
DECOMP_OFFSET_ASSERT(QuadInit, mc, 0x0C);

// ---------------------------------------------------------------------------
// WordInit2: (ptr, 0, limit) with a trailing 16-bit zero.
// ---------------------------------------------------------------------------
struct WordInit2 {
    u32 m0;   // +0x00
    u32 m4;   // +0x04
    u32 m8;   // +0x08
    u16 mc;   // +0x0C
    WordInit2* Init_3a7e0();
};
DECOMP_OFFSET_ASSERT(WordInit2, mc, 0x0C);

// ---------------------------------------------------------------------------
// Off10Init: (first, last, limit) triple at +0x08.
// ---------------------------------------------------------------------------
struct Off10Init {
    u8 m_pad00[8];   // +0x00..+0x07
    u32 m8;          // +0x08
    u32 mc;          // +0x0C
    u32 m10;         // +0x10
    Off10Init* Init_3d020();
};
DECOMP_OFFSET_ASSERT(Off10Init, m10, 0x10);

// ---------------------------------------------------------------------------
// Off34Init: (first, last, limit) triple at +0x34.
// ---------------------------------------------------------------------------
struct Off34Init {
    u8 m_pad00[0x34];   // +0x00..+0x33
    u32 m34;            // +0x34
    u32 m38;            // +0x38
    u32 m3c;            // +0x3C
    Off34Init* Init_3d080();
};
DECOMP_OFFSET_ASSERT(Off34Init, m3c, 0x3C);

// ---------------------------------------------------------------------------
// Off3cInit: (first, last, limit) triple at +0x3C.
// ---------------------------------------------------------------------------
struct Off3cInit {
    u8 m_pad00[0x3c];   // +0x00..+0x3B
    u32 m3c;            // +0x3C
    u32 m40;            // +0x40
    u32 m44;            // +0x44
    Off3cInit* Init_3d790();
};
DECOMP_OFFSET_ASSERT(Off3cInit, m3c, 0x3C);

// ---------------------------------------------------------------------------
// BigInit: two ranges plus a word at +0x10 and a 16-bit word at +0x18.
// ---------------------------------------------------------------------------
struct BigInit {
    u32 m0;   // +0x00
    u32 m4;   // +0x04
    u32 m8;   // +0x08
    u16 mc;   // +0x0C
    u16 m_pad0e;
    u32 m10;   // +0x10
    u32 m14;   // +0x14
    u16 m18;   // +0x18
    BigInit* Init_3d480();
};
DECOMP_OFFSET_ASSERT(BigInit, mc, 0x0C);
DECOMP_OFFSET_ASSERT(BigInit, m10, 0x10);
DECOMP_OFFSET_ASSERT(BigInit, m18, 0x18);

// ---------------------------------------------------------------------------
// TwoRangeInit: (first, last, limit) triples at +0x94 and +0xA8.
// ---------------------------------------------------------------------------
struct TwoRangeInit {
    u8 m_pad00[0x94];   // +0x00..+0x93
    u32 m94;            // +0x94
    u32 m98;            // +0x98
    u32 m9c;            // +0x9C
    u8 m_padA0[8];      // +0xA0..+0xA7
    u32 ma8;            // +0xA8
    u32 mac;            // +0xAC
    u32 mb0;            // +0xB0
    TwoRangeInit* Init_3d7f0();
};
DECOMP_OFFSET_ASSERT(TwoRangeInit, m94, 0x94);
DECOMP_OFFSET_ASSERT(TwoRangeInit, ma8, 0xA8);

// ---------------------------------------------------------------------------
// FloatInit: float quad at +0x10 (and its negation at +0x20). The quad is
// copied bitwise from constant pools, hence the FloatBits union.
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// TlsInit<Stride, MinCap>: initializes a (ptr, zero, cap, ptr) record backed
// by a thread-local arena, clamping the requested element count to MinCap.
// ---------------------------------------------------------------------------
template<u32 Stride, u32 MinCap>
struct TlsInit {
    u32* m0;   // +0x00
    u32 m4;    // +0x04
    u32 m8;    // +0x08
    u32 m0c;   // +0x0C
    u32 m10;   // +0x10
    void* Init(u32 n);
};

// ---------------------------------------------------------------------------
// TlsRelease<TlsStride, FreeScale>: returns the record's buffer to the TLS
// arena when it is still the active block, otherwise calls the TLS allocator
// helper; then releases any global-allocator-owned span.
// ---------------------------------------------------------------------------
template<u32 TlsStride, u32 FreeScale>
struct TlsRelease {
    u32* m0;   // +0x00
    u32 m4;    // +0x04
    u32 m8;    // +0x08
    u32 mc;    // +0x0C
    u32 m10;   // +0x10
    void Release();
};

union FloatBits {
    float m_f;
    u32 m_u;
};

struct FloatInit {
    u32 m0;         // +0x00
    u32 m4;         // +0x04
    u32 m8;         // +0x08
    u32 mc;         // +0x0C
    FloatBits m10;  // +0x10
    FloatBits m14;  // +0x14
    FloatBits m18;  // +0x18
    FloatBits m1c;  // +0x1C
    FloatBits m20;  // +0x20
    FloatBits m24;  // +0x24
    FloatBits m28;  // +0x28
    FloatBits m2c;  // +0x2C
    FloatInit* Init_3d6e0();
};
DECOMP_SIZE_ASSERT(FloatBits, 4);
DECOMP_OFFSET_ASSERT(FloatInit, m20, 0x20);

// ---------------------------------------------------------------------------
// Small slots and pops.
// ---------------------------------------------------------------------------
struct Slot1 {
    u32 m0;   // +0x00
    u32 m4;   // +0x04
    Slot1* Init_7300(u32* p);
    Slot1* Init_8fb0(u32* p);
    Slot1* Init_afa0(u32* p);
};
DECOMP_OFFSET_ASSERT(Slot1, m4, 0x04);

struct Slot40 {
    u32 m0;             // +0x00
    u8 m_pad04[0x3c];   // +0x04..+0x3F
    u32 m40;            // +0x40
    Slot40* Init_72e0(u32* p);
};
DECOMP_OFFSET_ASSERT(Slot40, m40, 0x40);

u32 Get_8fa0(u8* p);
u32 Get_d890(u8* p);

struct Pop16 {
    u16* m_data;   // +0x00
    int m_count;   // +0x04
    u16* Pop_84c0();
};
DECOMP_OFFSET_ASSERT(Pop16, m_count, 0x04);

struct Pop32 {
    u32* m_data;   // +0x00
    int m_count;   // +0x04
    u32* Pop_d7e0();
};
DECOMP_OFFSET_ASSERT(Pop32, m_count, 0x04);

struct MaxObj {
    u8 m_pad00[4];   // +0x00
    int m4;          // +0x04
    int Avail_2a270();
    bool IsEmpty_2eef0() const;
};
DECOMP_OFFSET_ASSERT(MaxObj, m4, 0x04);

struct At2Arg {
    u8* m_data;   // +0x00
    u8* At_2aca0(int index, int unused);
};
DECOMP_OFFSET_ASSERT(At2Arg, m_data, 0x00);

struct Elem48 {
    u8 m_raw[0x30];
};
DECOMP_SIZE_ASSERT(Elem48, 0x30);

struct Last48 {
    Elem48* m_data;   // +0x00
    int m_count;      // +0x04
    Elem48* Last_f540();
};
DECOMP_OFFSET_ASSERT(Last48, m_count, 0x04);

struct Off16 {
    u8 m_pad00[0x10];   // +0x00..+0x0F
    u32 m10;           // +0x10
    u32 Get_1f90();
};
DECOMP_OFFSET_ASSERT(Off16, m10, 0x10);

// ---------------------------------------------------------------------------
// Pop96: 0x60-byte elements; pop returns the last one and decrements the count.
// ---------------------------------------------------------------------------
struct Elem96 {
    u8 m_raw[0x60];
};
DECOMP_SIZE_ASSERT(Elem96, 0x60);

struct Pop96 {
    Elem96* m_data;   // +0x00
    int m_count;      // +0x04
    Elem96* Pop_ef10();
};
DECOMP_OFFSET_ASSERT(Pop96, m_count, 0x04);

// ---------------------------------------------------------------------------
// Free helpers: lexicographic pair compare, byte/word-run copies.
// ---------------------------------------------------------------------------
bool LessPair_14d0(Pair32* a, Pair32* b);
void CopyBytes(u8* dst, u8* src, int count);
void Copy10(Pair32* dst, Pair32* src);
void __stdcall Fwd_6e40(u32 a, u32 b);
void __stdcall Fwd_6ec0(u32 a, u32 b);

// ---------------------------------------------------------------------------
// Vec8 / Block30: fixed-size word runs copied by `rep movsl`.
// ---------------------------------------------------------------------------
struct Vec8 {
    u32 m[8];
};
DECOMP_SIZE_ASSERT(Vec8, 0x20);

struct Block30 {
    u32 m[12];
};
DECOMP_SIZE_ASSERT(Block30, 0x30);

// ---------------------------------------------------------------------------
// B38: header word, 8-word run at +0x10, then three trailer words.
// ---------------------------------------------------------------------------
struct B38 {
    u32 m0;             // +0x00
    u8 m_pad04[0xC];    // +0x04..+0x0F
    Vec8 m10;           // +0x10
    u32 m30;            // +0x30
    u32 m34;            // +0x34
    u32 m38;            // +0x38
    B38* Init_1fa0(u32 a, u32* src, u32 b, u32 c);
};
DECOMP_OFFSET_ASSERT(B38, m10, 0x10);
DECOMP_OFFSET_ASSERT(B38, m30, 0x30);
DECOMP_OFFSET_ASSERT(B38, m38, 0x38);

// ---------------------------------------------------------------------------
// Ctor60: two 0x30-byte blocks copied from pointers.
// ---------------------------------------------------------------------------
struct Ctor60 {
    Block30 m0;    // +0x00
    Block30 m30;   // +0x30
    Ctor60* Init_2ae0(Block30* a, Block30* b);
};
DECOMP_OFFSET_ASSERT(Ctor60, m30, 0x30);

// ---------------------------------------------------------------------------
// B30: 0x30-byte record; the copy refreshes +0x10..+0x2C then the header,
// re-tagging the word at +0x08 with the 0x80000000 ownership bit.
// ---------------------------------------------------------------------------
struct B30 {
    u32 m0;    // +0x00
    u32 m4;    // +0x04
    u32 m8;    // +0x08
    u32 mc;    // +0x0C
    u32 m10;   // +0x10
    u32 m14;   // +0x14
    u32 m18;   // +0x18
    u32 m1c;   // +0x1C
    u32 m20;   // +0x20
    u32 m24;   // +0x24
    u32 m28;   // +0x28
    u32 m2c;   // +0x2C
    void Assign_9e40(B30* p);
    void Tag_0140(B30* p);
    void Tag_8e30(B30* p);
};
DECOMP_OFFSET_ASSERT(B30, m10, 0x10);
DECOMP_OFFSET_ASSERT(B30, m2c, 0x2C);

// ---------------------------------------------------------------------------
// Copy9: nine copied words.
// ---------------------------------------------------------------------------
struct Copy9 {
    u32 m00;   // +0x00
    u32 m04;   // +0x04
    u32 m08;   // +0x08
    u32 m0c;   // +0x0C
    u32 m10;   // +0x10
    u32 m14;   // +0x14
    u32 m18;   // +0x18
    u32 m1c;   // +0x1C
    u32 m20;   // +0x20
    Copy9* Copy_a220(Copy9* p);
};
DECOMP_OFFSET_ASSERT(Copy9, m20, 0x20);

void __stdcall Copy_a310(Copy9* src, Copy9* dst);

// ---------------------------------------------------------------------------
// Vec4 / Plane: four-float vector and the two halves of a plane.
// ---------------------------------------------------------------------------
struct __declspec(align(16)) Vec4 {
    float x;   // +0x00
    float y;   // +0x04
    float z;   // +0x08
    float w;   // +0x0C
    Vec4() {} 
    Vec4(float a, float b, float c, float d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
    Vec4 operator+(const Vec4& o) const {
        return Vec4(x + o.x, y + o.y, z + o.z, w + o.w);
    }
    Vec4 operator-(const Vec4& o) const {
        return Vec4(x - o.x, y - o.y, z - o.z, w - o.w);
    }
    Vec4* Sub3_1390(Vec4* a, Vec4* b, Vec4* c);
};
DECOMP_OFFSET_ASSERT(Vec4, w, 0x0C);

struct Plane {
    Vec4 m_lo;   // +0x00
    Vec4 m_hi;   // +0x10
};
DECOMP_SIZE_ASSERT(Plane, 0x20);
DECOMP_OFFSET_ASSERT(Plane, m_hi, 0x10);

struct PlaneSource {
    u8 m_pad00[8];   // +0x00..+0x07
    float m8;        // +0x08
    u8 m_pad0c[0x14]; // +0x0C..+0x1F
    Vec4 m20;        // +0x20
    Vec4 m30;        // +0x30
    void Build_4620(Plane* out) const;
    void Build_4000(Plane* out) const;
    void Build_4100(Plane* out) const;
};
DECOMP_OFFSET_ASSERT(PlaneSource, m8, 0x08);
DECOMP_OFFSET_ASSERT(PlaneSource, m20, 0x20);
DECOMP_OFFSET_ASSERT(PlaneSource, m30, 0x30);

// ---------------------------------------------------------------------------
// Basis12 / Camera: 3x4 float basis copied into an object, then four zeros.
// ---------------------------------------------------------------------------
struct Basis12 {
    Vec4 r0;   // +0x00
    Vec4 r1;   // +0x10
    Vec4 r2;   // +0x20
};
DECOMP_SIZE_ASSERT(Basis12, 0x30);
DECOMP_OFFSET_ASSERT(Basis12, r1, 0x10);
DECOMP_OFFSET_ASSERT(Basis12, r2, 0x20);

struct Camera {
    u8 m_pad00[0x10];   // +0x00..+0x0F
    Basis12 m_basis;    // +0x10
    float m40;          // +0x40
    float m44;          // +0x44
    float m48;          // +0x48
    float m4c;          // +0x4C
    Camera* Init_7b60();
};
DECOMP_OFFSET_ASSERT(Camera, m_basis, 0x10);
DECOMP_OFFSET_ASSERT(Camera, m40, 0x40);
DECOMP_OFFSET_ASSERT(Camera, m4c, 0x4C);

// ---------------------------------------------------------------------------
// SetFFFF: writes the 0xFFFF sentinel through an out pointer.
// ---------------------------------------------------------------------------
u16* SetFFFF(u16* out);

// ---------------------------------------------------------------------------
// FloatBlock: eight floats at +0x80, words at +0xA8/+0xAC/+0xB0.
// ---------------------------------------------------------------------------
struct FloatBlock {
    u8 m_pad00[0x80];                        // +0x00..+0x7F
    float m80, m84, m88, m8c;                 // +0x80..+0x8F
    float m90, m94, m98, m9c;                 // +0x90..+0x9F
    u8 m_padA0[8];                           // +0xA0..+0xA7
    u32 ma8;                                 // +0xA8
    u32 mac;                                 // +0xAC
    u32 mb0;                                 // +0xB0
    FloatBlock* Init_6e60(u32 a, u32 b);
};
DECOMP_OFFSET_ASSERT(FloatBlock, m80, 0x80);
DECOMP_OFFSET_ASSERT(FloatBlock, m9c, 0x9C);
DECOMP_OFFSET_ASSERT(FloatBlock, ma8, 0xA8);
DECOMP_OFFSET_ASSERT(FloatBlock, mb0, 0xB0);

// ---------------------------------------------------------------------------
// WordWalk: 16-bit elements whose high half is initialized.
// ---------------------------------------------------------------------------
struct Word4 {
    u16 m0;   // +0x00
    u16 m2;   // +0x02
    u16 m4;   // +0x04
    u16 m6;   // +0x06
};
DECOMP_SIZE_ASSERT(Word4, 8);

void InitWords_74d0(Word4* p, int count);

// ---------------------------------------------------------------------------
// TripleInit: initializes a run of (0, 0, 0x80000000) triples.
// ---------------------------------------------------------------------------
struct TripleInit {
    u32 m0;   // +0x00
    u32 m4;   // +0x04
    u32 m8;   // +0x08
};
DECOMP_OFFSET_ASSERT(TripleInit, m8, 0x08);

void InitTriples(TripleInit* p, int count);




// ---------------------------------------------------------------------------
// Tiny leaves (1-7 bytes): empty bodies, self returns, trivial getters.
// Each method's suffix is the low 16 bits of its VA.
// ---------------------------------------------------------------------------
struct Empty {
    void Done_2330();
    void Done_2480();
    void Done_2500();
    void Done_2560();
    void Done_2690();
    void Done_26b0();
    void Done_26c0();
    void Done_26d0();
    void Done_2840();
    void Done_2a60();
    void Done_2ad0();
    void Done_2b80();
    void Done_2bb0();
    void Done_2bc0();
    void Done_2c00();
    void Done_2da0();
    void Done_2fc0();
    void Done_2fd0();
    void Done_32f0();
    void Done_8d60();
    void Done_8d70();
    void Done_8f90();
    void Done_af80();
    void Done_b1d0();
    void Done_f5e0();
};
struct Self {
    Self* Self_1400();
    Self* Self_1e30();
    Self* Self_2060();
    Self* Self_2070();
    Self* Self_2830();
    Self* Self_a210();
    Self* Self_af90();
    Self* Self_ee10();
};
struct Word {
    u32 m0;   // +0x00
    u32 Get_1ed0();
    u32 Get_20f0();
    u32 Get_2120();
    u32 Get_2170();
    u32 Get_2460();
    u32 Get_2470();
    u32 Get_2b50();
    u32 Get_6fc0();
    u32 Get_6fe0();
};
struct Zero {
    int Zero_2a50();
    int Zero_2fb0();
    int Zero_32e0();
    int Zero_8f80();
    int Zero_af70();
    int Zero_b1c0();
};
struct Pair32b {
    u32 m0;   // +0x00
    u32 m4;   // +0x04
    u32 Get_2140();
    u32 Get_2160();
    u32 Get_21b0();
    u32 Get_2220();
    u32 Get_2270();
    u32 Get_22c0();
    u32 Get_2300();
    u32 Get_2350();
    u32 Get_2680();
    u32 Get_26a0();
    u32 Get_2b40();
    u32 Get_2ba0();
    u32 Get_2bf0();
    u32 Get_6d40();
    u32 Get_6d70();
    u32 Get_6db0();
    u32 Get_6de0();
    u32 Get_6e10();
    u32 Get_7680();
    u32 Get_a260();
    u32 Get_acb0();
    u32 Get_3710();
};
struct Half {
    u16 m0;   // +0x00
    u16 Get_1e20();
    u16 Get_1e70();
    u16 Get_2820();
};
struct Byte {
    u8 m0;    // +0x00
    u32 Get_1d90();
    u32 Get_1da0();
};
struct HalfInc {
    u16 m0;   // +0x00
    void Inc_1de0();
};
struct VtSet {
    void* m_vptr;   // +0x00
    void Set_12c0();
    void Set_15e0();
    void Set_1990();
    void Set_1a20();
    void Set_1ad0();
    void Set_1b80();
};
struct VtSet2 {
    void* m_vptr;   // +0x00
    void Set_1760();
    void Set_1bb0();
    void Set_1c20();
    void Set_1c50();
    void Set_1c80();
    void Set_3d40();
    void Set_5d10();
    void Set_5fc0();
    void Set_6530();
    void Set_6770();
};
struct Flag36 {
    u8 m_pad00[0x36];   // +0x00..+0x35
    u16 m36;           // +0x36
    void Set_13e0();
};
struct RetArgs {
    u32 Ret1_1530(u32 a, u32 b, u32 c);
};
struct RetArgs2 {
    RetArgs2* RetThis_15f0(u32 a, u32 b, u32 c);
    RetArgs2* RetThis_17b0(u32 a, u32 b, u32 c);
    RetArgs2* RetThis_19a0(u32 a, u32 b, u32 c);
    RetArgs2* RetThis_1a30(u32 a, u32 b, u32 c);
    RetArgs2* RetThis_1ae0(u32 a, u32 b, u32 c);
    RetArgs2* RetThis_1b90(u32 a, u32 b, u32 c);
};
struct Byte0C {
    u8 m_pad00[12];   // +0x00..+0x0B
    u8 m0c;           // +0x0C
    u32 Get_33f0();
};
struct Get40 {
    u8 m_pad00[0x40];   // +0x00..+0x3F
    u32 m40;           // +0x40
    u32 Get_2aa0(u32 x);
};
struct Get10 {
    u8 m_pad00[0x10];   // +0x00..+0x0F
    u32 m10;           // +0x10
    u32 Get_b210(u32 x);
};
struct Chain {
    Pair32b* m0;   // +0x00
    u32 Get_35b0();
};
struct Word18 {
    u8 m_pad00[0x18];   // +0x00..+0x17
    u32 m18;           // +0x18
    u32 Get_3700();
};
struct Word30 {
    u8 m_pad00[0x30];   // +0x00..+0x2F
    u32 m30;           // +0x30
    u32 Get_2b10();
};
u32 Ret2_1540(u32 a, u32 b);
u32 Ret2_17a0(u32 a, u32 b);
u32 Ret2_1880(u32 a, u32 b);
u32 Ret2_19b0(u32 a, u32 b);
u32 Ret2_1a40(u32 a, u32 b);
u32 Ret2_1af0(u32 a, u32 b);

// ---------------------------------------------------------------------------
// DtorObj: scalar deleting destructor shape; the vtable install is followed by
// an optional pool free of the object (size 4).
// ---------------------------------------------------------------------------
struct DtorObj {
    void* m_vptr;   // +0x00
    void* Destroy_33c0(u32 flags);
    void* Destroy_3fd0(u32 flags);
    void* Destroy_5d20(u32 flags);
    void* Destroy_5d50(u32 flags);
    void* Destroy_5fd0(u32 flags);
    void* Destroy_6000(u32 flags);
    void* Destroy_6540(u32 flags);
    void* Destroy_6570(u32 flags);
    void* Destroy_6780(u32 flags);
    void* Destroy_67b0(u32 flags);
    void* Destroy_bcc0(u32 flags);
};
DECOMP_OFFSET_ASSERT(DtorObj, m_vptr, 0x00);

// ---------------------------------------------------------------------------
// DtorObj2: same deleting-destructor shape; the freed size is the 16-bit word
// at +0x04.
// ---------------------------------------------------------------------------
struct DtorObj2 {
    void* m_vptr;   // +0x00
    u16 m4;         // +0x04
    void* Destroy2_3330(u32 flags);
    void* Destroy2_3600(u32 flags);
    void* Destroy2_3810(u32 flags);
    void* Destroy2_4230(u32 flags);
    void* Destroy2_4a70(u32 flags);
    void* Destroy2_54d0(u32 flags);
    void* Destroy2_5ae0(u32 flags);
};
DECOMP_OFFSET_ASSERT(DtorObj2, m4, 0x04);

// ---------------------------------------------------------------------------
// Span: (pointer, count, capacity) triple freed through the global allocator.
// Capacity bit 31 marks "no owned storage"; the low 30 bits are an element
// count scaled by Scale bytes per element. SpanAt places one at Base.
// ---------------------------------------------------------------------------
template<u32 Scale>
struct Span {
    u32* m_ptr;   // +0x00
    u32 m_count;  // +0x04
    u32 m_cap;    // +0x08
    void Release();
};

template<int Base, u32 Scale>
struct SpanAt {
    u8 m_pad[Base];        // +0x00..+(Base-1)
    Span<Scale> m_span;    // +Base
    void Release();
};

// Two 4-byte-element spans inside one larger record, released high then low.
struct SpanPair820 {
    u8 m_pad00[0x94];   // +0x00..+0x93
    Span<4> m_lo;       // +0x94
    u8 m_pada0[0x08];   // +0xA0..+0xA7
    Span<4> m_hi;       // +0xA8
    void Release();
};
DECOMP_OFFSET_ASSERT(SpanPair820, m_lo, 0x94);
DECOMP_SIZE_ASSERT(Span<4>, 0x0c);
DECOMP_STATIC_ASSERT(0x94 + sizeof(Span<4>) + 0x08 == 0xa8, "Unexpected offset for SpanPair820::m_hi");

// Two spans with distinct element sizes (16 and 48 bytes), released high then
// low, followed by reinstalling the vtable pointer.
struct SpanPairA890 {
    void* m_vptr;        // +0x00
    u8 m_pad04[0x3c];    // +0x04..+0x3F
    Span<48> m_lo;       // +0x40
    u8 m_pad4c[0x04];    // +0x4C..+0x4F
    Span<16> m_hi;       // +0x50
    void Release();
};
DECOMP_OFFSET_ASSERT(SpanPairA890, m_lo, 0x40);
DECOMP_STATIC_ASSERT(0x40 + sizeof(Span<48>) + 0x04 == 0x50, "Unexpected offset for SpanPairA890::m_hi");

// ---------------------------------------------------------------------------
// DestroyItems: walks `n` elements of stride 8 / 0x20 / 0x50, skipping nulls.
// RefHolder: holds one counted pointer, released/acquired through external
// thiscall helpers.
// ---------------------------------------------------------------------------
void Destroy_2490(Item8* p, int n);
void Destroy_24c0(Item8* p, int n);
void Destroy_9ce0(Item8* p, int n);

struct RefHolder {
    void* m0;   // +0x00
    RefHolder* Set_2080(void* p);
    void Clear_20a0();
    void Set_20c0(void* p);
    void Clear_2100();
};
DECOMP_OFFSET_ASSERT(RefHolder, m0, 0x00);

// TLS-pool 0x20-byte header allocation: the size word at +0x04 is stamped
// into the returned record.
void* Alloc_3680(u16 size);
void* Init_36b0(void** out);

// ---------------------------------------------------------------------------
// TlsArena: thread-local bump arena. TlsCheck<Stride> reserves or rewinds a
// 128-byte-rounded block for `n` elements and falls back to the TLS allocator
// helper when the arena bounds are exceeded.
// ---------------------------------------------------------------------------
struct TlsArena {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u32 m_limit;        // +0x08
    u32 m_cur;          // +0x0C
    u32 m_end;          // +0x10
    u32 m_guard;        // +0x14
    u32* Grow(u32 bytes);  // __thiscall slow-path allocator (FUN_005a25a0)
};
DECOMP_OFFSET_ASSERT(TlsArena, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(TlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(TlsArena, m_end, 0x10);
DECOMP_OFFSET_ASSERT(TlsArena, m_guard, 0x14);

// The arena's slow-path allocator takes (p, aligned) on the stack with `this`
// in ECX (FUN_005a27d0).
struct TlsAllocHelper {
    u8 m_pad;
    void Alloc(void* p, u32 aligned);
};

// ---------------------------------------------------------------------------
// TailForward: forwards a parameterless call by tail-jumping through +0x10.
// BitWord4: big-endian 4-byte word masked to a byte count stored at +0x00.
// ---------------------------------------------------------------------------
struct TailTarget {
    void Forward();
};
struct TailForward {
    u8 m_pad00[0x10];      // +0x00..+0x0F
    TailTarget* m10;       // +0x10
    void Forward_35c0();
};
DECOMP_OFFSET_ASSERT(TailForward, m10, 0x10);

struct BitWord4 {
    u8 m_bits;      // +0x00
    u8 m_pad01[3];  // +0x01..+0x03
    u8 m_b4;        // +0x04
    u8 m_b5;        // +0x05
    u8 m_b6;        // +0x06
    u8 m_b7;        // +0x07
    u32 Get_3640();
};
DECOMP_OFFSET_ASSERT(BitWord4, m_b4, 0x04);

struct BitSpan {
    u8* m0;         // +0x00
    u8 m_pad04[8];  // +0x04..+0x0B
    u8 m_bits;      // +0x0C
    u8 m_stride;    // +0x0D
    u32 Get_34d0(int n);
};
DECOMP_OFFSET_ASSERT(BitSpan, m_bits, 0x0c);
DECOMP_OFFSET_ASSERT(BitSpan, m_stride, 0x0d);

// Tail-forwarding wrappers: rewrite the second stack argument (element index)
// by a byte scale and tail-jump through vtable slot 4.
struct JumpVtbl {
    void* m0;   // +0x00
    void* m4;   // +0x04
    void* m8;   // +0x08
    void* mc;   // +0x0C
    void (__stdcall* Call)(u32 a, u32 scaled);   // +0x10
};
DECOMP_OFFSET_ASSERT(JumpVtbl, Call, 0x10);

struct JumpObj {
    JumpVtbl* m_vptr;   // +0x00
    void Forward_2620(u32 a, u32 n);
    void Forward_2650(u32 a, u32 n);
    void Forward_2700(u32 a, u32 n);
    void Forward_2d20(u32 a, u32 n);
    void Forward_2d80(u32 a, u32 n);
};
DECOMP_OFFSET_ASSERT(JumpObj, m_vptr, 0x00);

// ---------------------------------------------------------------------------
// Small wrappers around the span release / array clear / helper calls.
// ---------------------------------------------------------------------------
struct ObjCtor2 {
    u32* m0;   // +0x00
    u16 m4;    // +0x04
    ObjCtor2* Release_a890(u32 flags);
};
DECOMP_OFFSET_ASSERT(ObjCtor2, m4, 0x04);

struct List64Clear2 {
    u32 m0;    // +0x00
    u32 m4;    // +0x04
    u32 m8;    // +0x08
    List64Clear2* Clear_ca60();
};
DECOMP_OFFSET_ASSERT(List64Clear2, m8, 0x08);

struct FwdObj {
    u8 m_pad00[4];   // +0x00..+0x03
    FwdObj* Forward_b450(u32 a);
};

// Append n 8-byte records (two 16-bit fields: 0, 0xffff) and return the
// pointer where the appended run starts.
struct Elem8 {
    u16 m0;        // +0x00
    u16 m2;        // +0x02
    u8 m_pad04[4]; // +0x04..+0x07
};
DECOMP_SIZE_ASSERT(Elem8, 8);

struct Elem8Init {
    Elem8* m0;   // +0x00
    u32 m4;      // +0x04
    u8* Append_2d640(int n);
};
DECOMP_OFFSET_ASSERT(Elem8Init, m4, 0x04);

template<u32 Stride>
struct TlsCheck {
    static void __cdecl Reserve(u32 n);
    static void __cdecl Commit(u32 n, void* p);
};

// ---------------------------------------------------------------------------
// ObjCtor: shared prefix of the 0x8212xx..0x821bxx / 0x83a8xx constructors.
// Installs a float field, a 16-bit type tag, an initial vtable, then calls
// the subobject initializer at +0x10 before installing the final vtable.
// ---------------------------------------------------------------------------
struct Sub10 {
    u8 m_pad[8];   // +0x00..+0x07
    void InitSub();
};
DECOMP_SIZE_ASSERT(Sub10, 8);

struct ObjCtor {
    void* m_vptr;      // +0x00
    u8 m_pad04[2];     // +0x04..+0x05
    u16 m6;            // +0x06
    float m8;          // +0x08
    u16 m_tag;         // +0x0C
    u8 m_pad0e[2];     // +0x0E..+0x0F
    Sub10 m10;         // +0x10
    u32 m18;           // +0x18
    u32 m1c;           // +0x1C
    u32 m20;           // +0x20
    u32 m24;           // +0x24
    u32 m28;           // +0x28
    u32 m2c;           // +0x2C
    u32 m30;           // +0x30
    u32 m34;           // +0x34
    u32 m38;           // +0x38
    u32 m3c;           // +0x3C
    float m40;         // +0x40
    u32 m44;           // +0x44
    u32 m48;           // +0x48
    u32 m4c;           // +0x4C
    u32 m50;           // +0x50
    u32 m54;           // +0x54
    u32 m58;           // +0x58

    __forceinline void InitCommon(float f, u16 tag, void* vtbl) {
        m8 = f;
        m6 = 1;
        m_tag = tag;
        m_vptr = vtbl;
        m10.InitSub();
    }
    ObjCtor* Init_1950(float f);
    ObjCtor* Init_1280(u32 tag, float f);
    ObjCtor* Init_19c0(const u32* a, float f);
    ObjCtor* Init_1a50(const u32* a, const u32* b, float f);
    ObjCtor* Init_1b00(const u32* a, const u32* b, float g, float f);
    ObjCtor* Init_1550(const u32* a, const u32* b, const u32* c, float f);
    ObjCtor* Init_a800();
};
DECOMP_OFFSET_ASSERT(ObjCtor, m6, 0x06);
DECOMP_OFFSET_ASSERT(ObjCtor, m8, 0x08);
DECOMP_OFFSET_ASSERT(ObjCtor, m_tag, 0x0c);
DECOMP_OFFSET_ASSERT(ObjCtor, m10, 0x10);
DECOMP_OFFSET_ASSERT(ObjCtor, m18, 0x18);
DECOMP_STATIC_ASSERT(0x20 + 8 * sizeof(u32) == 0x40, "Unexpected offset for ObjCtor::m40");
DECOMP_STATIC_ASSERT(0x40 + 6 * sizeof(u32) == 0x58, "Unexpected offset for ObjCtor::m58");

} // namespace exe_ah
