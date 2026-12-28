#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00660000..0x0067ffff leaf helpers (unit exe/exe_t).
//
// This range is a sparse tail of small accessors, tiny constructors and
// fixed-layout records (mostly 8..90 B each). Several VAs are /OPT:ICF
// folds of the same body, so a shape that appears once may be annotated
// several times under distinct class names; each VA in the binary had its
// own symbol before the linker folded them.
// ---------------------------------------------------------------------------

namespace exe_t {

// ---------------------------------------------------------------------------
// "Store zero into the word at +0x04" (five distinct folded symbols).
// ---------------------------------------------------------------------------
struct Zero4A {
    u32 m_x0;   // +0x00
    u32 m_x4;   // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Zero4A, m_x4, 0x04);

struct Zero4B {
    u32 m_x0;   // +0x00
    u32 m_x4;   // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Zero4B, m_x4, 0x04);

struct Zero4C {
    u32 m_x0;   // +0x00
    u32 m_x4;   // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Zero4C, m_x4, 0x04);

struct Zero4D {
    u32 m_x0;   // +0x00
    u32 m_x4;   // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Zero4D, m_x4, 0x04);

struct Zero4E {
    u32 m_x0;   // +0x00
    u32 m_x4;   // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Zero4E, m_x4, 0x04);

// ---------------------------------------------------------------------------
// "Load the word at +0x40 of the pointed-to record" (two folded symbols).
// ---------------------------------------------------------------------------
u32 Peek40A(const u32* record);
u32 Peek40B(const u32* record);

// ---------------------------------------------------------------------------
// Masked flag word.
// ---------------------------------------------------------------------------
struct FlagWord8 {
    u32 m_pad00[2];  // +0x00..+0x07
    u32 m_flags;     // +0x08
    u32 Masked() const;
};
DECOMP_OFFSET_ASSERT(FlagWord8, m_flags, 0x08);

struct FlagWordEC {
    u8 m_pad00[0xEC];  // +0x00..+0xEB
    u32 m_flags;       // +0xEC
    u32 Masked() const;
    void Or(u32 bits);
};
DECOMP_OFFSET_ASSERT(FlagWordEC, m_flags, 0xEC);

// ---------------------------------------------------------------------------
// Plain integer counter at +0x00 with a one-argument adjuster.
// ---------------------------------------------------------------------------
struct CounterA {
    s32 m_value;  // +0x00
    void Add(s32 n);
    void Sub(s32 n);
};
DECOMP_OFFSET_ASSERT(CounterA, m_value, 0x00);

// ---------------------------------------------------------------------------
// Post-increment returning the old value.
// ---------------------------------------------------------------------------
struct CounterB {
    s32 m_value;  // +0x00
    s32 PostInc(int);
};
DECOMP_OFFSET_ASSERT(CounterB, m_value, 0x00);

// ---------------------------------------------------------------------------
// Word at +0x04 adjusted by a stack argument (two folded symbols).
// ---------------------------------------------------------------------------
struct Sub4A {
    u32 m_x0;  // +0x00
    u32 m_x4;  // +0x04
    void Sub(u32 n);
};
DECOMP_OFFSET_ASSERT(Sub4A, m_x4, 0x04);

struct Sub4B {
    u32 m_x0;  // +0x00
    u32 m_x4;  // +0x04
    void Sub(u32 n);
};
DECOMP_OFFSET_ASSERT(Sub4B, m_x4, 0x04);

// ---------------------------------------------------------------------------
// Constructor that zeroes the first word and returns this.
// ---------------------------------------------------------------------------
struct SlotInit0 {
    u32 m_x0;  // +0x00
    SlotInit0();
};
DECOMP_OFFSET_ASSERT(SlotInit0, m_x0, 0x00);

// ---------------------------------------------------------------------------
// 16-bit field at +0x18.
// ---------------------------------------------------------------------------
struct U16Field {
    u8 m_pad00[0x18];  // +0x00..+0x17
    u16 m_x18;         // +0x18
    int IsZero() const;
};
DECOMP_OFFSET_ASSERT(U16Field, m_x18, 0x18);

// ---------------------------------------------------------------------------
// Free helper: plain integer addition (__cdecl).
// ---------------------------------------------------------------------------
int AddInts(int a, int b);

// ---------------------------------------------------------------------------
// One-argument constructor storing its argument at +0x00 (folded symbols).
// ---------------------------------------------------------------------------
struct Ctor1A {
    u32 m_x0;  // +0x00
    Ctor1A(u32 v);
};
DECOMP_OFFSET_ASSERT(Ctor1A, m_x0, 0x00);

struct Ctor1B {
    u32 m_x0;  // +0x00
    Ctor1B(u32 v);
};
DECOMP_OFFSET_ASSERT(Ctor1B, m_x0, 0x00);

struct Ctor1C {
    u32 m_x0;  // +0x00
    Ctor1C(u32 v);
};
DECOMP_OFFSET_ASSERT(Ctor1C, m_x0, 0x00);

struct Ctor1D {
    u32 m_x0;  // +0x00
    Ctor1D(u32 v);
};
DECOMP_OFFSET_ASSERT(Ctor1D, m_x0, 0x00);

struct Ctor1E {
    u32 m_x0;  // +0x00
    Ctor1E(u32 v);
};
DECOMP_OFFSET_ASSERT(Ctor1E, m_x0, 0x00);

struct Ctor1F {
    u32 m_x0;  // +0x00
    Ctor1F(u32 v);
};
DECOMP_OFFSET_ASSERT(Ctor1F, m_x0, 0x00);

// ---------------------------------------------------------------------------
// Float at +0x0C, read/written through a pointer argument.
// ---------------------------------------------------------------------------
struct FloatField {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    union {
        float m_value;  // +0x0C
        u32 m_bits;     // +0x0C
    };
    void Get(float* out) const;
    void Set(const float* in);
    void OrBits(u16 bits);
};
DECOMP_OFFSET_ASSERT(FloatField, m_value, 0x0C);

// ---------------------------------------------------------------------------
// 16-bit array at +0x1C plus a 16-bit scalar at +0x1E.
// ---------------------------------------------------------------------------
struct U16Arr {
    u8 m_pad00[0x1C];  // +0x00..+0x1B
    u16 m_arr[1];      // +0x1C
    u16 m_x1e;         // +0x1E
    u16 At(int i) const;
    void SetAt(int i, u16 v);
    void SetScalar(u16 v);
};
DECOMP_OFFSET_ASSERT(U16Arr, m_arr, 0x1C);
DECOMP_OFFSET_ASSERT(U16Arr, m_x1e, 0x1E);

// ---------------------------------------------------------------------------
// Pointer-adjust helpers: p + signed byte at a fixed offset (vtable-style
// this-adjustment thunks).
// ---------------------------------------------------------------------------
int Adjust10(const s8* p);
int Adjust05(const s8* p);

// ---------------------------------------------------------------------------
// Float setters for a fixed record layout.
// ---------------------------------------------------------------------------
struct Floats {
    u8 m_pad00[0xE0];  // +0x00..+0xDF
    float m_fE0;       // +0xE0
    float m_fE4;       // +0xE4
    float m_fE8;       // +0xE8
    void SetE0(float v);
    void SetE8(float v);
    void SetE4(float v);
};
DECOMP_OFFSET_ASSERT(Floats, m_fE0, 0xE0);
DECOMP_OFFSET_ASSERT(Floats, m_fE4, 0xE4);
DECOMP_OFFSET_ASSERT(Floats, m_fE8, 0xE8);

// ---------------------------------------------------------------------------
// Pool of 32-byte elements.
// ---------------------------------------------------------------------------
struct Pool32 {
    u8* m_base;  // +0x00
    u8* At(u16 index) const;
    u8* At2(u16 index, int unused) const;
};
DECOMP_OFFSET_ASSERT(Pool32, m_base, 0x00);

// ---------------------------------------------------------------------------
// Two-word copy (__cdecl).
// ---------------------------------------------------------------------------
void CopyU16(u16* dst, const u16* src);

// ---------------------------------------------------------------------------
// 12-byte "head" record { data, size, capacityAndFlags } with the capacity
// word carrying the 0x80000000 sentinel of an empty, never-allocated buffer.
// Eight /OPT:ICF-folded copies of the same default constructor.
// ---------------------------------------------------------------------------
struct Head3A {
    u32 m_data;      // +0x00
    u32 m_size;      // +0x04
    u32 m_capFlags;  // +0x08
    Head3A();
};
DECOMP_SIZE_ASSERT(Head3A, 12);

struct Head3B {
    u32 m_data;      // +0x00
    u32 m_size;      // +0x04
    u32 m_capFlags;  // +0x08
    Head3B();
};
DECOMP_SIZE_ASSERT(Head3B, 12);

struct Head3C {
    u32 m_data;      // +0x00
    u32 m_size;      // +0x04
    u32 m_capFlags;  // +0x08
    Head3C();
};
DECOMP_SIZE_ASSERT(Head3C, 12);

struct Head3D {
    u32 m_data;      // +0x00
    u32 m_size;      // +0x04
    u32 m_capFlags;  // +0x08
    Head3D();
};
DECOMP_SIZE_ASSERT(Head3D, 12);

struct Head3E {
    u32 m_data;      // +0x00
    u32 m_size;      // +0x04
    u32 m_capFlags;  // +0x08
    Head3E();
};
DECOMP_SIZE_ASSERT(Head3E, 12);

struct Head3F {
    u32 m_data;      // +0x00
    u32 m_size;      // +0x04
    u32 m_capFlags;  // +0x08
    Head3F();
};
DECOMP_SIZE_ASSERT(Head3F, 12);

struct Head3G {
    u32 m_data;      // +0x00
    u32 m_size;      // +0x04
    u32 m_capFlags;  // +0x08
    Head3G();
};
DECOMP_SIZE_ASSERT(Head3G, 12);

struct Head3H {
    u32 m_data;      // +0x00
    u32 m_size;      // +0x04
    u32 m_capFlags;  // +0x08
    Head3H();
};
DECOMP_SIZE_ASSERT(Head3H, 12);

// ---------------------------------------------------------------------------
// { begin, count } pair initialized from a stack argument (count starts at 1).
// ---------------------------------------------------------------------------
struct RangeA {
    u32 m_begin;  // +0x00
    s32 m_count;  // +0x04
    RangeA(u32 begin);
};
DECOMP_OFFSET_ASSERT(RangeA, m_count, 0x04);

struct RangeB {
    u32 m_begin;  // +0x00
    s32 m_count;  // +0x04
    RangeB(u32 begin);
};
DECOMP_OFFSET_ASSERT(RangeB, m_count, 0x04);

struct RangeC {
    u32 m_begin;  // +0x00
    s32 m_count;  // +0x04
    RangeC(u32 begin);
};
DECOMP_OFFSET_ASSERT(RangeC, m_count, 0x04);

// ---------------------------------------------------------------------------
// Owner-pointer records: store the owner at +0x00 and clear one late word.
// ---------------------------------------------------------------------------
struct Node40 {
    u32 m_owner;       // +0x00
    u8 m_pad04[0x3C];  // +0x04..+0x3F
    s32 m_x40;         // +0x40
    Node40(u32 owner);
};
DECOMP_OFFSET_ASSERT(Node40, m_x40, 0x40);

struct Node200 {
    u8 m_pad00[0x200];  // +0x00..+0x1FF
    s32 m_x200;         // +0x200
    Node200(int unused);
};
DECOMP_OFFSET_ASSERT(Node200, m_x200, 0x200);

struct Node200B {
    u8 m_pad00[0x200];  // +0x00..+0x1FF
    s32 m_x200;         // +0x200
    Node200B(int unused);
};

struct Node80 {
    u8 m_pad00[0x80];  // +0x00..+0x7F
    s32 m_x80;         // +0x80
    Node80(int unused);
};
DECOMP_OFFSET_ASSERT(Node80, m_x80, 0x80);

struct Node150 {
    u32 m_owner;        // +0x00
    u8 m_pad04[0x14C];  // +0x04..+0x14F
    s32 m_x150;        // +0x150
    Node150(u32 owner);
};
DECOMP_OFFSET_ASSERT(Node150, m_x150, 0x150);

// ---------------------------------------------------------------------------
// { head, u16 tag at +0x0C, u32 value at +0x10 } record.
// ---------------------------------------------------------------------------
struct Record16 {
    u32 m_data;      // +0x00
    u32 m_size;      // +0x04
    u32 m_capFlags;  // +0x08
    u16 m_tag;       // +0x0C
    u8 m_pad0E[2];   // +0x0E
    u32 m_value;     // +0x10
    Record16(u16 tag, u32 value);
};
DECOMP_OFFSET_ASSERT(Record16, m_tag, 0x0C);
DECOMP_OFFSET_ASSERT(Record16, m_value, 0x10);

// ---------------------------------------------------------------------------
// Element index from an element address (element size 32).
// ---------------------------------------------------------------------------
struct Index32 {
    u32* m_base;  // +0x00
    int IndexOf(const u32* elem) const;
};
DECOMP_OFFSET_ASSERT(Index32, m_base, 0x00);

// ---------------------------------------------------------------------------
// Element count from an end address (element size 48).
// ---------------------------------------------------------------------------
struct Count48 {
    int Count(const void* end) const;
};

// ---------------------------------------------------------------------------
// 48-byte element tables.
// ---------------------------------------------------------------------------
struct Elem48 {
    u32 m_x0;   // +0x00
    u32 m_x4;   // +0x04
    u32 m_x8;   // +0x08
    u32 m_xC;   // +0x0C
    union {
        float m_f10;  // +0x10
        u32 m_w10;
    };
    union {
        float m_f14;  // +0x14
        u32 m_w14;
    };
    union {
        float m_f18;  // +0x18
        u32 m_w18;
    };
    union {
        u32 m_x1C;  // +0x1C
        u32 m_w1C;
    };
    u8 m_pad20[0x08];  // +0x20..+0x27
    u32 m_x28;        // +0x28
    u8 m_pad2C[0x04];  // +0x2C..+0x2F
};
DECOMP_SIZE_ASSERT(Elem48, 0x30);
DECOMP_OFFSET_ASSERT(Elem48, m_x28, 0x28);

struct Table48A {
    Elem48 m_elems[1];  // +0x00
    Elem48* At(int i, int unused);
};

struct Table48B {
    Elem48 m_elems[1];  // +0x00
    Elem48* At(int i);
};

struct Table48C {
    Elem48 m_elems[1];  // +0x00
    int EqualAt(int i, u32 v) const;
};
DECOMP_OFFSET_ASSERT(Table48C, m_elems, 0x00);

// ---------------------------------------------------------------------------
// 16-bit element storage behind a pointer at +0x00.
// ---------------------------------------------------------------------------
struct Elem32 {
    u8 m_pad00[0x1E];  // +0x00..+0x1D
    u16 m_x1e;         // +0x1E
};
DECOMP_SIZE_ASSERT(Elem32, 0x20);
DECOMP_OFFSET_ASSERT(Elem32, m_x1e, 0x1E);

struct U16Store {
    Elem32* m_data;  // +0x00
    s32 m_count;     // +0x04
    int EqualAt(u16 index, u16 v) const;
    void Erase(int index);
};
DECOMP_OFFSET_ASSERT(U16Store, m_data, 0x00);
DECOMP_OFFSET_ASSERT(U16Store, m_count, 0x04);

// ---------------------------------------------------------------------------
// Word at +0x318 tested for zero.
// ---------------------------------------------------------------------------
struct Field318 {
    u8 m_pad00[0x318];  // +0x00..+0x317
    s32 m_x318;         // +0x318
    int IsZero() const;
};
DECOMP_OFFSET_ASSERT(Field318, m_x318, 0x318);

// ---------------------------------------------------------------------------
// Two-pointer constructors: first argument copied at +0x00, second at +0x04.
// ---------------------------------------------------------------------------
struct PairInit32 {
    u32 m_x0;  // +0x00
    u32 m_x4;  // +0x04
    PairInit32(const u32* a, const u32* b);
};
DECOMP_OFFSET_ASSERT(PairInit32, m_x4, 0x04);

struct PairInit16 {
    u32 m_x0;  // +0x00
    u16 m_x4;  // +0x04
    PairInit16(const u32* a, const u16* b);
};
DECOMP_OFFSET_ASSERT(PairInit16, m_x4, 0x04);

// ---------------------------------------------------------------------------
// 0x80-byte byte buffer with its fill count at +0x80.
// ---------------------------------------------------------------------------
struct ByteQueue {
    u8 m_buf[0x80];  // +0x00..+0x7F
    s32 m_count;     // +0x80
    void Push(char c);
    char Pop(char def);
};
DECOMP_OFFSET_ASSERT(ByteQueue, m_count, 0x80);

// ---------------------------------------------------------------------------
// Same +0x80 counter, different limit (bit capacity check).
// ---------------------------------------------------------------------------
struct Counter80 {
    u8 m_pad00[0x80];  // +0x00..+0x7F
    s32 m_count;       // +0x80
    int Room(int n) const;
};
DECOMP_OFFSET_ASSERT(Counter80, m_count, 0x80);

// ---------------------------------------------------------------------------
// 16-bit / 32-bit tag at +0x34 of a record.
// ---------------------------------------------------------------------------
struct Tag16At34 {
    u8 m_pad00[0x34];  // +0x00..+0x33
    u16 m_tag;         // +0x34
};
DECOMP_OFFSET_ASSERT(Tag16At34, m_tag, 0x34);

struct Tag32At34 {
    u8 m_pad00[0x34];  // +0x00..+0x33
    u32 m_tag;         // +0x34
};
DECOMP_OFFSET_ASSERT(Tag32At34, m_tag, 0x34);

// __stdcall tag readers (two stack arguments).
void __stdcall GetTag16(const Tag16At34* src, u16* out);
void __stdcall GetTag32(const Tag32At34* src, u32* out);

// ---------------------------------------------------------------------------
// Two-bit field extraction from a packed 4-entry table.
// ---------------------------------------------------------------------------
int Extract2(u8 shift);

// ---------------------------------------------------------------------------
// Handle table: 12-byte pool descriptors, the high handle bit selects the
// pool half.
// ---------------------------------------------------------------------------
struct PoolSlot {
    u8* m_base;        // +0x00
    u8 m_pad04[0x08];  // +0x04..+0x0B
};
DECOMP_SIZE_ASSERT(PoolSlot, 12);

struct HandleTable {
    PoolSlot m_slots[1];  // +0x00
    u8* Resolve(u32* handle) const;
};
DECOMP_OFFSET_ASSERT(HandleTable, m_slots, 0x00);

// ---------------------------------------------------------------------------
// Record initialised from two words plus a constant float.
// ---------------------------------------------------------------------------
struct RecordInit {
    u32 m_x0;   // +0x00
    float m_f4;  // +0x04
    u32 m_x8;   // +0x08
    u32 m_xC;   // +0x0C
    void Init(u32 a, u32 b);
};
DECOMP_OFFSET_ASSERT(RecordInit, m_f4, 0x04);
DECOMP_OFFSET_ASSERT(RecordInit, m_xC, 0x0C);

// ---------------------------------------------------------------------------
// Float array at +0x00 read through an index.
// ---------------------------------------------------------------------------
struct FloatArr {
    float m_arr[1];  // +0x00
    void Get(float& out, int i) const;
};
DECOMP_OFFSET_ASSERT(FloatArr, m_arr, 0x00);

// ---------------------------------------------------------------------------
// 4-float records.
// ---------------------------------------------------------------------------
struct Vec4 {
    float m_x0;   // +0x00
    float m_x4;   // +0x04
    float m_x8;   // +0x08
    float m_xC;   // +0x0C
    void Set(const float* a, const float* b);
    void SetNeg(const float* a);
    void SetInverse(const float* a);
};
DECOMP_SIZE_ASSERT(Vec4, 0x10);

// ---------------------------------------------------------------------------
// 8-word "transform" record: 4 words at +0x00, floats at +0x10..+0x1C.
// ---------------------------------------------------------------------------
struct Transform {
    u32 m_x0;   // +0x00
    u32 m_x4;   // +0x04
    u32 m_x8;   // +0x08
    u32 m_xC;   // +0x0C
    float m_f10;  // +0x10
    float m_f14;  // +0x14
    float m_f18;  // +0x18
    float m_f1C;  // +0x1C
    void CopyTo(Transform* dst) const;
};
DECOMP_SIZE_ASSERT(Transform, 0x20);

// ---------------------------------------------------------------------------
// Six floats at +0x00/+0x04/+0x08 and +0x10/+0x14/+0x18.
// ---------------------------------------------------------------------------
struct FloatRec {
    float m_f0;   // +0x00
    float m_f4;   // +0x04
    float m_f8;   // +0x08
    u8 m_pad0C[0x04];
    float m_f10;  // +0x10
    float m_f14;  // +0x14
    float m_f18;  // +0x18
    void CopyFrom(const FloatRec* src);
};
DECOMP_OFFSET_ASSERT(FloatRec, m_f10, 0x10);

// ---------------------------------------------------------------------------
// 32-byte element shared by several containers: 4 words at +0x00, floats at
// +0x10, a 16-bit link at +0x0C and a 16-bit tag at +0x1E.
// ---------------------------------------------------------------------------
struct Elem32Def {
    u32 m_x0;    // +0x00
    u32 m_x4;    // +0x04
    u32 m_x8;    // +0x08
    union {
        u32 m_xC;   // +0x0C
        u16 m_next;  // +0x0C
    };
    float m_f10;  // +0x10
    float m_f14;  // +0x14
    float m_f18;  // +0x18
    u8 m_pad1C[2];  // +0x1C
    u16 m_x1e;    // +0x1E
};
DECOMP_SIZE_ASSERT(Elem32Def, 0x20);
DECOMP_OFFSET_ASSERT(Elem32Def, m_next, 0x0C);
DECOMP_OFFSET_ASSERT(Elem32Def, m_x1e, 0x1E);

// Free-list walk over 32-byte elements (link at +0x0C).
struct Chain32 {
    Elem32Def* m_elems;  // +0x00
    u16 Next(u16 v, int n) const;
};
DECOMP_OFFSET_ASSERT(Chain32, m_elems, 0x00);

// ---------------------------------------------------------------------------
// 8-byte element stacks with the count at +0x200.
// ---------------------------------------------------------------------------
struct Elem8 {
    u32 m_a;  // +0x00
    u32 m_b;  // +0x04
};
DECOMP_SIZE_ASSERT(Elem8, 8);

struct Stack8A {
    Elem8 m_arr[0x40];  // +0x00..+0x1FF
    s32 m_count;       // +0x200
    Elem8* Push();
    Elem8* Pop();
};
DECOMP_OFFSET_ASSERT(Stack8A, m_count, 0x200);

struct Stack8B {
    Elem8 m_arr[0x40];  // +0x00..+0x1FF
    s32 m_count;       // +0x200
    Elem8* Push();
    Elem8* Pop();
};
DECOMP_OFFSET_ASSERT(Stack8B, m_count, 0x200);

// 16-bit element stack with the count at +0x80.
struct Stack2 {
    u16 m_arr[0x40];  // +0x00..+0x7F
    s32 m_count;      // +0x80
    u16* Pop();
};
DECOMP_OFFSET_ASSERT(Stack2, m_count, 0x80);

// ---------------------------------------------------------------------------
// 0x40-byte records whose head triple is { 0, 0, 0x80000000 }.
// ---------------------------------------------------------------------------
struct Big64 {
    u32 m_x0;          // +0x00
    u32 m_x4;          // +0x04
    u32 m_x8;          // +0x08
    u8 m_pad0C[0x34];  // +0x0C..+0x3F
};
DECOMP_SIZE_ASSERT(Big64, 0x40);

void InitBigArray(Big64* p, int count);

// ---------------------------------------------------------------------------
// Element-wise 4-byte / 2-byte copies and int fills (__cdecl).
// ---------------------------------------------------------------------------
void Fill4(int* dst, int count, const int* value);
void Copy4(int* dst, int count, const int* src);
void Copy2(u16* dst, int count, const u16* src);
void CopyPairs(u32* dst, int count, const u32* src);

// ---------------------------------------------------------------------------
// Records copied field by field: a word at +0x00, then +0x10..+0x34.
// ---------------------------------------------------------------------------
struct Copy38A {
    u32 m_x0;          // +0x00
    u8 m_pad04[0x0C];  // +0x04..+0x0F
    u32 m_x10;         // +0x10
    u32 m_x14;         // +0x14
    u32 m_x18;         // +0x18
    u32 m_x1C;         // +0x1C
    u32 m_x20;         // +0x20
    u32 m_x24;         // +0x24
    u32 m_x28;         // +0x28
    u32 m_x2C;         // +0x2C
    u32 m_x30;         // +0x30
    u32 m_x34;         // +0x34
    Copy38A& operator=(const Copy38A& o);
};
DECOMP_OFFSET_ASSERT(Copy38A, m_x10, 0x10);
DECOMP_OFFSET_ASSERT(Copy38A, m_x34, 0x34);

struct Copy36B {
    u32 m_x0;          // +0x00
    u8 m_pad04[0x0C];  // +0x04..+0x0F
    u32 m_x10;         // +0x10
    u32 m_x14;         // +0x14
    u32 m_x18;         // +0x18
    u32 m_x1C;         // +0x1C
    u32 m_x20;         // +0x20
    u32 m_x24;         // +0x24
    u32 m_x28;         // +0x28
    u32 m_x2C;         // +0x2C
    u32 m_x30;         // +0x30
    u16 m_x34;         // +0x34
    Copy36B& operator=(const Copy36B& o);
};
DECOMP_OFFSET_ASSERT(Copy36B, m_x34, 0x34);

// ---------------------------------------------------------------------------
// "Cache one element into an output record" shape: the owner holds the
// element base pointer, the output record holds a back pointer, the cached
// element pointer, a u16 index and copies of the element's words and floats.
// ---------------------------------------------------------------------------
struct CacheOwner;

struct CacheOut {
    void* m_owner;        // +0x00
    u8 m_pad04[0x0C];     // +0x04..+0x0F
    u32 m_x10;            // +0x10
    u32 m_x14;            // +0x14
    u32 m_x18;            // +0x18
    u32 m_x1C;            // +0x1C
    union {
        float m_f20;  // +0x20
        u32 m_w20;
    };
    union {
        float m_f24;  // +0x24
        u32 m_w24;
    };
    union {
        float m_f28;  // +0x28
        u32 m_w28;
    };
    union {
        float m_f2C;  // +0x2C
        u32 m_w2C;
    };
    void* m_cur;          // +0x30
    union {
        u16 m_index;    // +0x34
        u32 m_index32;  // +0x34
    };
    void Update();
};
DECOMP_OFFSET_ASSERT(CacheOut, m_x10, 0x10);
DECOMP_OFFSET_ASSERT(CacheOut, m_f20, 0x20);
DECOMP_OFFSET_ASSERT(CacheOut, m_cur, 0x30);
DECOMP_OFFSET_ASSERT(CacheOut, m_index, 0x34);

// Same shape on a 48-byte element table with the index at +0x318.
struct Cache48 {
    Elem48 m_elems[1];  // +0x00
    u8 m_pad30[0x2E8];  // +0x30..+0x317
    u32 m_index;        // +0x318
    void Update(CacheOut* out, int unused);
};
DECOMP_OFFSET_ASSERT(Cache48, m_index, 0x318);

struct CacheOwner {
    Elem32Def* m_elems;  // +0x00
    CacheOut* Fill(u16 index, CacheOut* out, int unused) const;
};
DECOMP_OFFSET_ASSERT(CacheOwner, m_elems, 0x00);

// Same shape with the index at +0x18 (16-bit).
struct Cache18 {
    Elem32Def* m_elems;  // +0x00
    u8 m_pad04[0x14];    // +0x04..+0x17
    u16 m_index;         // +0x18
    CacheOut* Fill(CacheOut* out, int unused) const;
};
DECOMP_OFFSET_ASSERT(Cache18, m_index, 0x18);

// ---------------------------------------------------------------------------
// One more one-argument constructor (folded shape).
// ---------------------------------------------------------------------------
struct Ctor1G {
    u32 m_x0;  // +0x00
    Ctor1G(u32 v);
};
DECOMP_OFFSET_ASSERT(Ctor1G, m_x0, 0x00);

// ---------------------------------------------------------------------------
// 16-slot free list of 0x30-byte nodes plus its bookkeeping words.
// ---------------------------------------------------------------------------
struct Slot30 {
    s32 m_next;        // +0x00
    u8 m_pad04[0x2C];  // +0x04..+0x2F
};
DECOMP_SIZE_ASSERT(Slot30, 0x30);

struct SlotPool {
    Slot30 m_slots[16];   // +0x00..+0x2FF
    s32 m_x300;           // +0x300
    u8 m_pad304[0x0C];    // +0x304..+0x30F
    s32 m_x310;           // +0x310
    s32 m_x314;           // +0x314
    s32 m_x318;           // +0x318
    void Init();
};
DECOMP_OFFSET_ASSERT(SlotPool, m_x300, 0x300);
DECOMP_OFFSET_ASSERT(SlotPool, m_x318, 0x318);

// Partial free-list initialisation: links slots 1..14 and resets the head
// without clearing the three trailing counter words.
struct SlotPoolB {
    Slot30 m_slots[16];  // +0x00..+0x2FF
    s32 m_x300;          // +0x300
    void Init();
};
DECOMP_OFFSET_ASSERT(SlotPoolB, m_x300, 0x300);

// Two-word swap-erase over 8-byte elements.
struct TwoWordPool {
    u32* m_base;  // +0x00
    s32 m_count;  // +0x04
    void Erase(u32 index);
};
DECOMP_OFFSET_ASSERT(TwoWordPool, m_count, 0x04);

// Free-list head push over 32-byte elements.
struct Head16Pool {
    u32* m_base;  // +0x00
    u8 m_pad04[8];
    u16 m_head;   // +0x0C
    void Push(u16 index);
};
DECOMP_OFFSET_ASSERT(Head16Pool, m_head, 0x0C);

// -----------------------------------------------------------------------------
// Growable vector header: { data, size, capacityAndFlags }. Before a push,
// the capacity mask 0x3fffffff is compared against size; on equality the
// process-global allocator's growth routine is called.
// -----------------------------------------------------------------------------
struct GrowHead {
    u32 m_data;      // +0x00
    u32 m_size;      // +0x04
    u32 m_capFlags;  // +0x08
    void Push8(const u32* src);
};
DECOMP_SIZE_ASSERT(GrowHead, 0x0C);
DECOMP_OFFSET_ASSERT(GrowHead, m_capFlags, 0x08);

// -----------------------------------------------------------------------------
// 12-word record copy.
// -----------------------------------------------------------------------------
struct Words12 {
    u32 m_w[12];  // +0x00..+0x2F
    Words12& operator=(const Words12& o);
};
DECOMP_SIZE_ASSERT(Words12, 0x30);

// -----------------------------------------------------------------------------
// Float predicates (__cdecl).
// -----------------------------------------------------------------------------
int IsPositive(const float* p);
int LessEps(const float* a, const float* b);
int LessEqual(const float* a, const float* b);
int __stdcall LessEpsStdcall(const float* a, const float* b);

// -----------------------------------------------------------------------------
// Element cache keyed by the 16-bit index at +0x18, with a fallback that
// mirrors the global base vector and negates it.
// -----------------------------------------------------------------------------
union WordFloat {
    u32 w;
    float f;
};

struct CacheOut2 {
    WordFloat m_u0;   // +0x00
    WordFloat m_u4;   // +0x04
    WordFloat m_u8;   // +0x08
    WordFloat m_uC;   // +0x0C
    WordFloat m_u10;  // +0x10
    WordFloat m_u14;  // +0x14
    WordFloat m_u18;  // +0x18
    WordFloat m_u1C;  // +0x1C
};
DECOMP_SIZE_ASSERT(CacheOut2, 0x20);

struct Node18 {
    Elem32Def* m_elems;  // +0x00
    u8 m_pad04[0x14];    // +0x04..+0x17
    u16 m_index;         // +0x18
    void Get(CacheOut2* out) const;
};
DECOMP_OFFSET_ASSERT(Node18, m_index, 0x18);

// -----------------------------------------------------------------------------
// 2x4 integer matrix applied to a 4-vector, added to a translation, with
// int-to-float conversion of the matrix.
// -----------------------------------------------------------------------------
void MulAdd2(const float* t, const float* v, const int* m, float* out);

// -----------------------------------------------------------------------------
// Indirect-call evaluation over a 32-bit element index (m_x1e of Elem32Def).
// A CallTable exposes an Elem32Def pointer at +0x30; CallCtx holds the base
// word array, a dispatch descriptor and a second call argument.
// -----------------------------------------------------------------------------
struct CallTable {
    u8 m_pad00[0x30];
    Elem32Def* m_elem;  // +0x30
};
DECOMP_OFFSET_ASSERT(CallTable, m_elem, 0x30);

struct CallFnTable {
    u32 m_pad00;
    float (__stdcall* m_eval)(u32 a, u32 b);  // +0x04
};
DECOMP_OFFSET_ASSERT(CallFnTable, m_eval, 0x04);

struct CallDesc {
    CallFnTable* m_table;  // +0x00
};
DECOMP_OFFSET_ASSERT(CallDesc, m_table, 0x00);

struct OutAtC {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    float m_fc;        // +0x0C
};
DECOMP_OFFSET_ASSERT(OutAtC, m_fc, 0x0C);

struct CallCtx {
    u8* m_base;        // +0x00
    float m_f4;        // +0x04
    CallDesc* m_desc;  // +0x08
    u32 m_arg;         // +0x0C
    void Eval(const CallTable* t);
    void EvalOut(const CallTable* t, OutAtC* out);
};
DECOMP_OFFSET_ASSERT(CallCtx, m_f4, 0x04);
DECOMP_OFFSET_ASSERT(CallCtx, m_desc, 0x08);
DECOMP_OFFSET_ASSERT(CallCtx, m_arg, 0x0C);

struct CallOut {
    CallCtx* m_ctx;    // +0x00
    u8 m_pad04[0x18];  // +0x04..+0x1B
    float m_f1c;       // +0x1C
    void Eval(const CallTable* t);
};
DECOMP_OFFSET_ASSERT(CallOut, m_f1c, 0x1C);

struct CallCtx2 : CallCtx {
    void EvalOut2(const CallTable* t, OutAtC* out);
};
struct CallOut2 : CallOut {
    void Eval2(const CallTable* t);
};

void __stdcall EvalCallOut(CallOut* out, const CallTable* t);
void __stdcall EvalCallOut2(CallOut2* out, const CallTable* t);
void __cdecl EvalCallOut4(unsigned a, unsigned b, CallOut* out, const CallTable* t);
void __cdecl EvalCallOut4_2(unsigned a, unsigned b, CallOut2* out, const CallTable* t);

struct IndexedSrc {
    u8* m_base;       // +0x00
    void* m_head;     // +0x04
};
DECOMP_SIZE_ASSERT(IndexedSrc, 0x08);
DECOMP_OFFSET_ASSERT(IndexedSrc, m_head, 0x04);

struct IdxSrcA : IndexedSrc {
    void Push(const CallTable* t);
};
struct IdxSrcB : IndexedSrc {
    void Push(const CallTable* t);
};

struct Word28 {
    u8 m_pad00[0x28];
    u32 m_w;  // +0x28
};
DECOMP_OFFSET_ASSERT(Word28, m_w, 0x28);
struct Word28Holder {
    Word28* m_ptr;  // +0x00
};

struct Word28Table {
    u8 m_pad00[0x30];
    Word28* m_ptr;  // +0x30
};
DECOMP_OFFSET_ASSERT(Word28Table, m_ptr, 0x30);

template <u32 Tag>
struct PairPushA {
    u32 m_holder;  // +0x00
    u32 m_flag;    // +0x04
    void Push(const Word28Holder* a, const Word28Holder* b);
};

struct PairHolder2;
struct PairFlagW {
    PairHolder2* m_holder;  // +0x00
    u32 m_flag;             // +0x04
};
void __cdecl PushPairB4(unsigned, unsigned, PairFlagW* w, const Word28Table* a, const CallTable* b);

struct Out48 {
    u32 m_owner;      // +0x00
    u8 m_pad04[0x0C]; // +0x04..+0x0F
    u32 m_w10[4];     // +0x10..+0x1F
    WordFloat m_w20[4];  // +0x20..+0x2F
    u32 m_cur;        // +0x30
    u32 m_index;      // +0x34
};
DECOMP_OFFSET_ASSERT(Out48, m_w10, 0x10);
DECOMP_OFFSET_ASSERT(Out48, m_w20, 0x20);
DECOMP_OFFSET_ASSERT(Out48, m_cur, 0x30);
DECOMP_OFFSET_ASSERT(Out48, m_index, 0x34);

struct IndexHolder {
    u32 m_index;  // +0x00
};

struct Elem48Words {
    u32 m_w0[4];   // +0x00..+0x0F
    u32 m_w10[4];  // +0x10..+0x1F
    u8 m_pad20[0x10];
};
DECOMP_SIZE_ASSERT(Elem48Words, 0x30);

struct Elem48Table {
    Elem48Words m_elems[1];  // +0x00
    void CopyWords(IndexHolder* idx, Out48* out, int unused);
};

struct BasePtr {
    u8* m_base;   // +0x00
    void CacheFromIndex(u16* index, Out48* out, int unused);
};
DECOMP_OFFSET_ASSERT(BasePtr, m_base, 0x00);

struct PairHolder2 {
    u32 m_head;  // +0x00
    u8* m_base;  // +0x04
};
DECOMP_OFFSET_ASSERT(PairHolder2, m_base, 0x04);

template <u32 Tag>
struct PairPushB {
    u32 m_holder;  // +0x00
    u32 m_flag;    // +0x04
    void Push(const Word28Table* a, const CallTable* b);
};

struct PairHolder3 {
    u8* m_base;       // +0x00
    u32 m_head;       // +0x04
    u32 m_word;       // +0x08
};
DECOMP_OFFSET_ASSERT(PairHolder3, m_word, 0x08);
struct PairFlag {
    u32 m_holder;  // +0x00
    u32 m_flag;    // +0x04
};
template <u32 Tag>
void __stdcall PushPair3T(PairFlag* w, const CallTable* t);

// -----------------------------------------------------------------------------
// Byte queue with its read/write cursor at +0x150 and a fallback byte at
// +0x159; popping copies the last buffered byte into +0x158 when the cursor
// is in range, or repeats the fallback byte.
// -----------------------------------------------------------------------------
struct ByteSlotQueue {
    u8 m_pad00[0xD0];  // +0x00..+0xCF
    u8 m_buf[0x80];    // +0xD0..+0x14F
    s32 m_count;       // +0x150
    u8 m_pad154[4];    // +0x154..+0x157
    u8 m_x158;         // +0x158
    u8 m_x159;         // +0x159
    void PopSlot(int);
};
DECOMP_OFFSET_ASSERT(ByteSlotQueue, m_buf, 0xD0);
DECOMP_OFFSET_ASSERT(ByteSlotQueue, m_count, 0x150);
DECOMP_OFFSET_ASSERT(ByteSlotQueue, m_x158, 0x158);
DECOMP_OFFSET_ASSERT(ByteSlotQueue, m_x159, 0x159);
void __cdecl PopSlot(ByteSlotQueue* q);
void __cdecl PopSlot2(ByteSlotQueue* q);

// -----------------------------------------------------------------------------
// Equality-selected slot writes: an index selects a 32-byte or 48-byte
// element, the tag word is compared against a stack argument and the boolean
// result chooses between two adjacent destination words.
// -----------------------------------------------------------------------------
struct Indexed32Base {
    u32* m_base;  // +0x00
    void Set(u16 index, u16 tag, u16 value);
};
DECOMP_OFFSET_ASSERT(Indexed32Base, m_base, 0x00);

struct Indexed48 {
    u8 m_pad00[0x24];  // +0x00..+0x23
    u32 m_w[3];        // +0x24..+0x2F
    void Set(u32 index, u32 tag, u32 value);
};
DECOMP_SIZE_ASSERT(Indexed48, 0x30);
DECOMP_OFFSET_ASSERT(Indexed48, m_w, 0x24);

// -----------------------------------------------------------------------------
// Reference-counted/capacity buffer header { data, size, capacityAndFlags }:
// when the high capacity bit is clear, Release hands (data, capacity*ElemSize)
// to the allocator's __stdcall free slot at +0x10, then resets the header.
// -----------------------------------------------------------------------------
struct FreeVtable {
    u8 m_pad00[0x10];
    void (__thiscall* m_free)(void* alloc, void* p, u32 bytes);  // +0x10
};
DECOMP_OFFSET_ASSERT(FreeVtable, m_free, 0x10);

struct FreeAllocator {
    FreeVtable* m_vt;  // +0x00
};
DECOMP_OFFSET_ASSERT(FreeAllocator, m_vt, 0x00);

template <u32 ElemSize, u32 Tag>
struct BufHead {
    u32 m_data;      // +0x00
    u32 m_size;      // +0x04
    u32 m_capFlags;  // +0x08
    void Release(FreeAllocator* alloc);
};
typedef BufHead<1, 0> BufHeadCheck;
DECOMP_SIZE_ASSERT(BufHeadCheck, 0x0C);
DECOMP_OFFSET_ASSERT(BufHeadCheck, m_capFlags, 0x08);

} // namespace exe_t
