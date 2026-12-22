#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00700000..0x0071ffff leaf helpers (unit exe/exe_y).
//
// The range is dominated by tiny container helpers. The original element
// types are unrecoverable from the stripped binary: only their sizes survive
// in the addressing code, so Blob<Size, Id> stands in for them (Id only keeps
// otherwise identical instantiations distinct).
//
// The same three-word array { data, count, capacity } shows up with three
// different method sets at different addresses, so it is split into three
// templates - one method each - to keep every instantiation's annotation
// unambiguous.
// ---------------------------------------------------------------------------

namespace exe_y {

template <int Size, int Id>
struct Blob {
    u8 m_bytes[Size];
};

// Growable array { data, count, capacity }. The top bit of the capacity word
// is a marker (0x80000000 = no storage yet), which Capacity() masks off.
template <class T>
struct TArray {
    T* m_data;            // +0x00
    int m_count;          // +0x04
    unsigned m_capacity;  // +0x08
    TArray<T>* Init();
};
DECOMP_OFFSET_ASSERT(TArray<int>, m_data, 0x00);
DECOMP_OFFSET_ASSERT(TArray<int>, m_count, 0x04);
DECOMP_OFFSET_ASSERT(TArray<int>, m_capacity, 0x08);

// Two-word array { data, count }.
template <class T>
struct TSize {
    T* m_data;            // +0x00
    int m_count;          // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(TSize<int>, m_count, 0x04);

// Three-word array exposing the masked capacity.
template <class T>
struct TCaps {
    T* m_data;            // +0x00
    int m_count;          // +0x04
    unsigned m_capacity;  // +0x08
    unsigned int Capacity() const;
};
DECOMP_OFFSET_ASSERT(TCaps<int>, m_capacity, 0x08);

// Element accessor over a data pointer.
template <class T>
struct PtrArray {
    T* m_data;            // +0x00
    T* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(PtrArray<int>, m_data, 0x00);

// Same three-word array, but the empty marker is -1.
struct SentinelArray {
    int* m_data;      // +0x00
    int m_count;      // +0x04
    int m_capacity;   // +0x08
    SentinelArray* Init();
};
DECOMP_OFFSET_ASSERT(SentinelArray, m_count, 0x04);
DECOMP_OFFSET_ASSERT(SentinelArray, m_capacity, 0x08);

// ---------------------------------------------------------------------------
// Array of 8-byte { key, value } records.
// ---------------------------------------------------------------------------
struct Record8 {
    int m_key;        // +0x00
    int m_value;      // +0x04
};
DECOMP_OFFSET_ASSERT(Record8, m_value, 0x04);

struct RecordArray {
    Record8* m_data;  // +0x00
    int GetValue(int index) const;
    void SetValue(int index, int value);
};
DECOMP_OFFSET_ASSERT(RecordArray, m_data, 0x00);

// ---------------------------------------------------------------------------
// "Pointer to last element" / "one past the end" accessors.
// ---------------------------------------------------------------------------
struct ByteList {
    u8* m_data;       // +0x00
    int m_count;      // +0x04
    u8* Last();
};

struct ShortList {
    s16* m_data;      // +0x00
    int m_count;      // +0x04
    s16* Last();
};

struct IntListA {
    int* m_data;      // +0x00
    int m_count;      // +0x04
    int* Last();
};

struct IntListB {
    int* m_data;      // +0x00
    int m_count;      // +0x04
    int* Last();
};

struct IntListC {
    int* m_data;      // +0x00
    int m_count;      // +0x04
    int* Last();
};

struct Elem12List {
    Blob<12, 0>* m_data;  // +0x00
    int m_count;         // +0x04
    Blob<12, 0>* End();
};

struct IntListD {
    int* m_data;      // +0x00
    int m_count;      // +0x04
    int* End();
};

// ---------------------------------------------------------------------------
// Byte flags living at +0x0B of their owner.
// ---------------------------------------------------------------------------
struct FlagByte {
    u8 m_pad00[0x0B];
    u8 m_flags;       // +0x0B
};
DECOMP_OFFSET_ASSERT(FlagByte, m_flags, 0x0B);

unsigned int FlagsAnd(const FlagByte* flags, unsigned int mask);
void FlagsOr(FlagByte* flags, u8 bits);
void FlagsClear(FlagByte* flags, u8 bits);
unsigned int FlagsTest20(const FlagByte* flags);

// ---------------------------------------------------------------------------
// Single-character predicate functors writing their result through a pointer.
// ---------------------------------------------------------------------------
template <class T>
struct CharEq {
    char m_value;     // +0x00
    bool* EqualTo(bool* out, char c) const;
};
DECOMP_OFFSET_ASSERT(CharEq<int>, m_value, 0x00);

template <class T>
struct CharNe {
    char m_value;     // +0x00
    bool* NotEqualTo(bool* out, char c) const;
};
DECOMP_OFFSET_ASSERT(CharNe<int>, m_value, 0x00);

// Program-wide byte flag (SpinTires.exe 0x00ca14cc).
extern u8 g_exe_y_byte;

void GetGlobalByte(u8* out);
void SetGlobalByte(u8 value);

// ---------------------------------------------------------------------------
// Miscellaneous tiny accessors.
// ---------------------------------------------------------------------------

// 0x00702290: compares the words at +0x00 and +0x10.
struct TwoWord {
    unsigned m_first;   // +0x00
    u8 m_pad04[0x0C];
    unsigned m_second;  // +0x10
    int SecondLessFirst() const;
};
DECOMP_OFFSET_ASSERT(TwoWord, m_second, 0x10);

// 0x007022a0: non-null test of a pointer at +0x24.
struct PtrAt24 {
    u8 m_pad00[0x24];
    int* m_ptr;         // +0x24
    bool HasPtr() const;
};
DECOMP_OFFSET_ASSERT(PtrAt24, m_ptr, 0x24);

// 0x007092e0 / 0x0070bd10 / 0x0071bd90: pointer plus index, one per element
// size.
char* AdvanceBytes(char* p, int n);
s8* AdvanceS8(s8* p, int n);
u8* AdvanceU8(u8* p, int n);

// 0x0071b5e0 / 0x0071b5f0 / 0x0071bd30: field address getters (the second
// argument is the object; the first is unused).
u8* Field16A(int unused, u8* p);
u8* Field16B(int unused, u8* p);
u8* Field12(int unused, u8* p);

// 0x0071d6f0: flag word at +0x30.
struct FlagAt30 {
    u8 m_pad00[0x30];
    int m_flag;         // +0x30
    bool* Has(bool* out) const;
};
DECOMP_OFFSET_ASSERT(FlagAt30, m_flag, 0x30);

// 0x00719000: two pointers at +0x00 and +0x0C.
struct TwoPtrs {
    int* m_first;       // +0x00
    u8 m_pad04[0x08];
    int* m_second;      // +0x0C
    bool* Differ(bool* out) const;
};
DECOMP_OFFSET_ASSERT(TwoPtrs, m_second, 0x0C);

// 0x0071d720: byte at +0x08.
struct ByteAt8 {
    u8 m_pad00[0x08];
    u8 m_value;         // +0x08
    u8* Get(u8* out) const;
};
DECOMP_OFFSET_ASSERT(ByteAt8, m_value, 0x08);

// 0x0071d940: byte at +0x04.
struct ByteAt4 {
    u8 m_pad00[0x04];
    u8 m_value;         // +0x04
    u8* Get(u8* out) const;
};
DECOMP_OFFSET_ASSERT(ByteAt4, m_value, 0x04);

// 0x0071e260: pointer stored at +0x08.
struct PtrStoreAt8 {
    u8 m_pad00[0x08];
    void* m_ptr;        // +0x08
    void Set(void* p);
};
DECOMP_OFFSET_ASSERT(PtrStoreAt8, m_ptr, 0x08);

// 0x00714680 / 0x00714690 / 0x0071bd60 / 0x0071bd80: single pointer store.
struct PtrStoreA {
    void* m_ptr;        // +0x00
    void Set(void* p);
};

struct PtrStoreB {
    void* m_ptr;        // +0x00
    void Set(void* p);
};

struct PtrStoreC {
    void* m_ptr;        // +0x00
    void Set(void* p);
};

struct PtrStoreD {
    void* m_ptr;        // +0x00
    void Set(void* p);
};

// 0x00716bb0: copy of the word behind a pointer.
struct PtrCopy {
    int m_value;        // +0x00
    void CopyFrom(const int* src);
};

// 0x0070fbc0: copy four words into +0x20..+0x2C.
struct QuadAt20 {
    u8 m_pad00[0x20];
    int m_words[4];     // +0x20
    void Assign(const int* src);
};
DECOMP_OFFSET_ASSERT(QuadAt20, m_words, 0x20);

// 0x0071dc60: copy eight words, then repeat the last four.
struct EightWords {
    int m_words[8];     // +0x00..+0x1F
    int m_repeat[4];    // +0x20..+0x2F
    void Assign(const int* src);
};
DECOMP_OFFSET_ASSERT(EightWords, m_repeat, 0x20);

// 0x0071be20 / 0x00706fe0: copy two 16-byte quads.
struct Quad4 {
    int m_v[4];
};

struct Block8 {
    Quad4 m_lo;         // +0x00
    Quad4 m_hi;         // +0x10
    Block8* Assign(const Quad4* src);
};
DECOMP_OFFSET_ASSERT(Block8, m_hi, 0x10);

struct Block8B {
    Quad4 m_lo;         // +0x00
    Quad4 m_hi;         // +0x10
    Block8B* Assign(const Quad4* src);
};
DECOMP_OFFSET_ASSERT(Block8B, m_hi, 0x10);

// 0x0071d740: store two words at +0x30/+0x34.
struct PairAt30 {
    u8 m_pad00[0x30];
    int m_a;            // +0x30
    int m_b;            // +0x34
    PairAt30* Set(int a, int b);
};
DECOMP_OFFSET_ASSERT(PairAt30, m_a, 0x30);
DECOMP_OFFSET_ASSERT(PairAt30, m_b, 0x34);

// 0x0071e290: store two words at +0x08/+0x0C (second first).
struct PairAt8 {
    u8 m_pad00[0x08];
    int m_a;            // +0x08
    int m_b;            // +0x0C
    PairAt8* Set(int b, int a);
};
DECOMP_OFFSET_ASSERT(PairAt8, m_a, 0x08);
DECOMP_OFFSET_ASSERT(PairAt8, m_b, 0x0C);

// 0x0071e270: store two words at +0x00/+0x08, clear +0x0C, set +0x04 to -1.
struct MixedAt0 {
    int m_a;            // +0x00
    int m_b;            // +0x04
    int m_c;            // +0x08
    int m_d;            // +0x0C
    MixedAt0* Set(int a, int c);
};
DECOMP_OFFSET_ASSERT(MixedAt0, m_b, 0x04);
DECOMP_OFFSET_ASSERT(MixedAt0, m_d, 0x0C);

// 0x00719110: store a pointer at +0x10 and its +0x08 field at +0x0C.
struct LinkAt10 {
    u8 m_pad00[0x0C];
    int m_linked;       // +0x0C
    int* m_ptr;         // +0x10
    LinkAt10* Link(int* p);
};
DECOMP_OFFSET_ASSERT(LinkAt10, m_linked, 0x0C);
DECOMP_OFFSET_ASSERT(LinkAt10, m_ptr, 0x10);

// ---------------------------------------------------------------------------
// Three-float vector setters: broadcast an array element into x/y/z.
// ---------------------------------------------------------------------------
struct Vec3A {
    float m_x;          // +0x00
    float m_y;          // +0x04
    float m_z;          // +0x08
    void SetAll(int index, float* values);
};
DECOMP_OFFSET_ASSERT(Vec3A, m_z, 0x08);

struct Vec3B {
    float m_x;          // +0x00
    float m_y;          // +0x04
    float m_z;          // +0x08
    void SetAll(float* values, int index);
};
DECOMP_OFFSET_ASSERT(Vec3B, m_z, 0x08);

// ---------------------------------------------------------------------------
// Four-word vector helpers.
// ---------------------------------------------------------------------------
struct IntVec {
    int* m_data;        // +0x00
    int m_count;        // +0x04
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(IntVec, m_count, 0x04);

struct IntVecPush {
    int* m_data;        // +0x00
    int m_count;        // +0x04
    int* Push(const int* value);
};
DECOMP_OFFSET_ASSERT(IntVecPush, m_count, 0x04);

// Index search over an int array.
template <class T>
struct IndexList {
    int* m_data;        // +0x00
    int m_count;        // +0x04
    int Find(const int* value, int start, int limit) const;
};
DECOMP_OFFSET_ASSERT(IndexList<int>, m_count, 0x04);

// Bit set addressed as 32-bit words.
struct BitSet {
    unsigned* m_words;  // +0x00
    bool Test(int index) const;
};
DECOMP_OFFSET_ASSERT(BitSet, m_words, 0x00);

// Range check against a limit at +0x08.
struct LimitCheck {
    u8 m_pad00[0x08];
    int m_limit;        // +0x08
    bool* Check(bool* out, int value) const;
};
DECOMP_OFFSET_ASSERT(LimitCheck, m_limit, 0x08);

// Next occupied slot in an 8-byte-record table.
struct KeyList {
    Record8* m_data;    // +0x00
    int m_pad04;        // +0x04
    int m_limit;        // +0x08
    int Next(int index) const;
};
DECOMP_OFFSET_ASSERT(KeyList, m_limit, 0x08);

// ---------------------------------------------------------------------------
// Free helpers.
// ---------------------------------------------------------------------------

// 0x00704c60 etc.: broadcast *src over count elements.
template <class T>
void FillArray(T* dst, int count, const T* src);

// 0x00705910 etc.: |v| through the x87 stack.
template <class T>
float AbsF(float v);

// 0x00704c90: copy count words forward.
void CopyWords(int* dst, int* src, int count);

// 0x00719070: copy count 12-byte records.
void Copy12(Blob<12, 1>* dst, Blob<12, 1>* src, int count);

// 0x007190a0: copy count 12-byte records, skipping a null destination.
void Copy12If(Blob<12, 2>* dst, int count, Blob<12, 2>* src);


// ---------------------------------------------------------------------------
// Second batch.
// ---------------------------------------------------------------------------

// 0x00707070 / 0x007070c0 / 0x0071f520: three-word array assignment where the
// capacity word gets its marker bit forced on.
template <class T>
struct TAssign {
    T* m_data;            // +0x00
    int m_count;          // +0x04
    unsigned m_capacity;  // +0x08
    TAssign<T>* Set(T* data, int count, unsigned capacity);
};
DECOMP_OFFSET_ASSERT(TAssign<int>, m_capacity, 0x08);

// 0x00707240 / 0x007154b0: small-buffer init { buf, size, marker }.
struct SsoInit16 {
    u8* m_data;           // +0x00
    int m_count;          // +0x04
    unsigned m_capacity;  // +0x08
    u8 m_pad0c[0x04];      // +0x0C
    u8 m_buf[0x10];       // +0x10
    SsoInit16* Init(int count);
};
DECOMP_OFFSET_ASSERT(SsoInit16, m_buf, 0x10);

struct SsoInit80 {
    u8* m_data;           // +0x00
    int m_count;          // +0x04
    unsigned m_capacity;  // +0x08
    u8 m_buf[0x80];       // +0x0C
    SsoInit80* Init(int count);
};
DECOMP_OFFSET_ASSERT(SsoInit80, m_buf, 0x0C);

// 0x0071bdb0 / 0x0071bdc0 / 0x0071c0d0 / 0x0071c400: two-float resets.
struct Vec2A {
    float m_x;            // +0x00
    float m_y;            // +0x04
    void Reset();
};

struct Vec2B {
    float m_x;            // +0x00
    float m_y;            // +0x04
    Vec2B* Reset();
};

struct Vec2C {
    float m_x;            // +0x00
    float m_y;            // +0x04
    Vec2C* Reset();
};

struct Vec2D {
    float m_x;            // +0x00
    float m_y;            // +0x04
    Vec2D* Reset();
};

// 0x00707310: index + derived masks.
struct IndexState {
    u8 m_pad00[0x18];
    int m_index;          // +0x18
    int m_next;           // +0x1C
    int m_maskHi;         // +0x20
    int m_maskLo;         // +0x24
    void SetIndex(int index);
};
DECOMP_OFFSET_ASSERT(IndexState, m_index, 0x18);
DECOMP_OFFSET_ASSERT(IndexState, m_next, 0x1C);
DECOMP_OFFSET_ASSERT(IndexState, m_maskHi, 0x20);
DECOMP_OFFSET_ASSERT(IndexState, m_maskLo, 0x24);

// 0x0071c490: three-word init at +0x04.
struct TripleAt4 {
    int m_pad0;           // +0x00
    int m_a;              // +0x04
    int m_b;              // +0x08
    unsigned m_c;         // +0x0C
    TripleAt4* Init();
};
DECOMP_OFFSET_ASSERT(TripleAt4, m_c, 0x0C);

// 0x0071c410: float constant at +0x20, zero pair at +0x40/+0x44.
struct FloatInit {
    u8 m_pad00[0x20];
    float m_20;           // +0x20
    u8 m_pad24[0x1C];
    float m_40;           // +0x40
    float m_44;           // +0x44
    FloatInit* Init();
};
DECOMP_OFFSET_ASSERT(FloatInit, m_20, 0x20);
DECOMP_OFFSET_ASSERT(FloatInit, m_40, 0x40);
DECOMP_OFFSET_ASSERT(FloatInit, m_44, 0x44);

// 0x00711bf0: tag-dispatched pointer accessor.
struct Tagged {
    u8 m_pad00[0x0C];
    int m_tag;            // +0x0C
    u8 m_flag;            // +0x10
    u8 m_pad11[0x07];
    int* m_p18;           // +0x18
    u8 m_pad1c[0x18];
    int* m_p34;           // +0x34
};
DECOMP_OFFSET_ASSERT(Tagged, m_tag, 0x0C);
DECOMP_OFFSET_ASSERT(Tagged, m_flag, 0x10);
DECOMP_OFFSET_ASSERT(Tagged, m_p18, 0x18);
DECOMP_OFFSET_ASSERT(Tagged, m_p34, 0x34);

int* TaggedGet(Tagged** pp);

// 0x007103b0: byte setter.
struct ByteSet {
    u8 m_value;           // +0x00
    void Set(u8 value);
};

// Embedded 16-byte element array at +0x20.
struct Slot16At20 {
    u8 m_pad00[0x20];
    Blob<16, 0> m_items[4];  // +0x20
    Blob<16, 0>* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Slot16At20, m_items, 0x20);

// 64-byte element array pointer at +0xC4.
struct Elem64Holder {
    u8 m_pad00[0xC4];
    Blob<64, 0>* m_data;   // +0xC4
    Blob<64, 0>* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Elem64Holder, m_data, 0xC4);

// 0x007021e0 / 0x00712e10: less-than over two pointees (stdcall).
template <class T>
int __stdcall LessU(const T* a, const T* b);

// Float constant referenced by several initializers (0x00c56dc8).
extern float g_exe_y_f_c56dc8;


// ---------------------------------------------------------------------------
// Third batch.
// ---------------------------------------------------------------------------

// 0x007104e0: field reset.
struct ResetAt18 {
    u8 m_pad00[0x11];
    u8 m_b11;             // +0x11
    u8 m_pad12[0x06];
    int m_18;             // +0x18
    int m_pad1c;          // +0x1C
    int m_20;             // +0x20
    int m_24;             // +0x24
    int m_28;             // +0x28
    int m_2c;             // +0x2C
    int m_30;             // +0x30
    int m_34;             // +0x34
    ResetAt18* Reset();
};
DECOMP_OFFSET_ASSERT(ResetAt18, m_b11, 0x11);
DECOMP_OFFSET_ASSERT(ResetAt18, m_34, 0x34);

// 0x0070d890: (v - min) / scale, truncated to int.
struct ScaleRange {
    u8 m_pad00[0x90];
    float m_min;          // +0x90
    float m_scale;        // +0x94
    int ToIndex(float v) const;
};
DECOMP_OFFSET_ASSERT(ScaleRange, m_min, 0x90);
DECOMP_OFFSET_ASSERT(ScaleRange, m_scale, 0x94);

// 0x0070d840: component-wise |v|.
struct Vec4Abs {
    float m_x;            // +0x00
    float m_y;            // +0x04
    float m_z;            // +0x08
    float m_w;            // +0x0C
    void Set(const float* src);
};

// 0x00704fa0: scatter bytes indexed by the high byte of each word.
struct ByteTable {
    u8 m_pad00[0x20];
    u8* m_bytes;          // +0x20
};
DECOMP_OFFSET_ASSERT(ByteTable, m_bytes, 0x20);

struct WordList {
    u8 m_pad00[0x0C];
    unsigned* m_data;     // +0x0C
    int m_count;          // +0x10
    void Scatter(ByteTable* table) const;
};
DECOMP_OFFSET_ASSERT(WordList, m_data, 0x0C);
DECOMP_OFFSET_ASSERT(WordList, m_count, 0x10);

// 0x00718fc0: row/column lookup into one of two 0x400-byte grids, then a
// 5-word-stride table at +0x9A0.
struct Grid {
    u8 m_pad00[0x1A0];
    u8 m_rows0[0x400];    // +0x1A0
    u8 m_rows1[0x400];    // +0x5A0
    int m_table[64];      // +0x9A0
    int Lookup(int row, int col, int which) const;
};
DECOMP_OFFSET_ASSERT(Grid, m_rows1, 0x5A0);
DECOMP_OFFSET_ASSERT(Grid, m_table, 0x9A0);

// 0x007191e0: erase one 12-byte element, sliding the tail down.
struct Elem12 {
    int m_a;             // +0x00
    int m_b;             // +0x04
    int m_c;             // +0x08
};

struct Elem12Vec {
    Elem12* m_data;      // +0x00
    int m_count;         // +0x04
    void EraseAt(int index);
};
DECOMP_OFFSET_ASSERT(Elem12Vec, m_count, 0x04);

// 0x0071d8f0: vtable + byte flag.
struct VtblObjA {
    void* m_vtbl;        // +0x00
    bool m_flag;         // +0x04
    VtblObjA* Init();
};
DECOMP_OFFSET_ASSERT(VtblObjA, m_flag, 0x04);

// 0x0071d780: vtable + float pair from one constant.
struct VtblObjB {
    void* m_vtbl;        // +0x00
    float m_04;          // +0x04
    u8 m_pad08[0x24];
    float m_2c;          // +0x2C
    int m_30;            // +0x30
    VtblObjB* Init();
};
DECOMP_OFFSET_ASSERT(VtblObjB, m_2c, 0x2C);
DECOMP_OFFSET_ASSERT(VtblObjB, m_30, 0x30);

// 0x0071d970: vtable + byte at +0x08 + float pair.
struct VtblObjC {
    void* m_vtbl;        // +0x00
    float m_04;          // +0x04
    u8 m_08;             // +0x08
    u8 m_pad09[0x23];
    float m_2c;          // +0x2C
    VtblObjC* Init();
};
DECOMP_OFFSET_ASSERT(VtblObjC, m_08, 0x08);
DECOMP_OFFSET_ASSERT(VtblObjC, m_2c, 0x2C);

// Vtable addresses referenced by the initializers above.
extern u8 g_exe_y_vtbl_bfaf6c[];
extern u8 g_exe_y_vtbl_bfaf24[];
extern u8 g_exe_y_vtbl_bfaf7c[];


// ---------------------------------------------------------------------------
// Fourth batch: vtable stores.
// ---------------------------------------------------------------------------

// 0x007031e0: five vtable-ish pointers.
struct VtblSet5 {
    void* m_00;       // +0x00
    u8 m_pad04[0x04];
    void* m_08;       // +0x08
    void* m_0C;       // +0x0C
    void* m_10;       // +0x10
    void* m_14;       // +0x14
    void Set();
};
DECOMP_OFFSET_ASSERT(VtblSet5, m_08, 0x08);
DECOMP_OFFSET_ASSERT(VtblSet5, m_14, 0x14);

// 0x0070a590 / 0x0070a720 / 0x00710740: one vtable pointer, fluent.
struct VtblSet1A {
    void* m_vtbl;     // +0x00
    VtblSet1A* Set(int value);
};

struct VtblSet1B {
    void* m_vtbl;     // +0x00
    VtblSet1B* Set(int value);
};

struct VtblSet1C {
    void* m_vtbl;     // +0x00
    VtblSet1C* Set(int value);
};


// 0x0071bdd0 / 0x0071f5b0 / 0x0071bee0 / 0x0070e870: vtable-bearing objects with
// a short at +0x06.
struct VtblObjD {
    void* m_vtbl;     // +0x00
    s16 m_w4;         // +0x04
    s16 m_w6;         // +0x06
    int m_08;         // +0x08
    VtblObjD* Init(int v);
};
DECOMP_OFFSET_ASSERT(VtblObjD, m_w6, 0x06);
DECOMP_OFFSET_ASSERT(VtblObjD, m_08, 0x08);

struct VtblObjE {
    void* m_vtbl;     // +0x00
    s16 m_w4;         // +0x04
    s16 m_w6;         // +0x06
    int m_08;         // +0x08
    VtblObjE* Init(int v);
};
DECOMP_OFFSET_ASSERT(VtblObjE, m_w6, 0x06);

struct VtblObjF {
    void* m_vtbl;     // +0x00
    s16 m_w4;         // +0x04
    s16 m_w6;         // +0x06
    int m_08;         // +0x08
    int m_0C;         // +0x0C
    u8 m_10;          // +0x10
    VtblObjF* Init(int v);
};
DECOMP_OFFSET_ASSERT(VtblObjF, m_0C, 0x0C);
DECOMP_OFFSET_ASSERT(VtblObjF, m_10, 0x10);

struct VtblObjG {
    void* m_vtbl;     // +0x00
    s16 m_w4;         // +0x04
    s16 m_w6;         // +0x06
    int m_08;         // +0x08
    int m_0C;         // +0x0C
    int m_10;         // +0x10
    int m_14;         // +0x14
    unsigned m_18;    // +0x18
    VtblObjG* Init();
};
DECOMP_OFFSET_ASSERT(VtblObjG, m_14, 0x14);
DECOMP_OFFSET_ASSERT(VtblObjG, m_18, 0x18);


// ---------------------------------------------------------------------------
// Fifth batch: table-of-pointers initializers (free functions taking the
// object).
// ---------------------------------------------------------------------------

// 0x007020a0 / 0x00712c50: fourteen slots.
struct ObjTableA {
    void* m_00;       // +0x00
    void* m_04;       // +0x04
    void* m_08;       // +0x08
    void* m_0C;       // +0x0C
    void* m_10;       // +0x10
    void* m_14;       // +0x14
    void* m_18;       // +0x18
    void* m_1C;       // +0x1C
    void* m_20;       // +0x20
    void* m_24;       // +0x24
    void* m_28;       // +0x28
    void* m_2C;       // +0x2C
    void* m_30;       // +0x30
    u8 m_34;          // +0x34
};
DECOMP_OFFSET_ASSERT(ObjTableA, m_30, 0x30);
DECOMP_OFFSET_ASSERT(ObjTableA, m_34, 0x34);

void InitTableA(ObjTableA* p);
void InitTableB(ObjTableA* p);
void InitTableE(ObjTableA* p);

// 0x0071edc0 / 0x0071ee40: five slots.
struct ObjTableB {
    void* m_00;       // +0x00
    void* m_04;       // +0x04
    void* m_08;       // +0x08
    void* m_0C;       // +0x0C
    u8 m_10;          // +0x10
    u8 m_11;          // +0x11
};
DECOMP_OFFSET_ASSERT(ObjTableB, m_10, 0x10);
DECOMP_OFFSET_ASSERT(ObjTableB, m_11, 0x11);

void InitTableC(ObjTableB* p);
void InitTableD(ObjTableB* p);


// ---------------------------------------------------------------------------
// Sixth batch: objects embedding three-word arrays.
// ---------------------------------------------------------------------------

// 0x0070c700: vtable, short at +0x06, three arrays.
struct VtblObjH {
    void* m_vtbl;        // +0x00
    s16 m_w4;            // +0x04
    s16 m_w6;            // +0x06
    TArray<int> m_arr0;  // +0x08
    TArray<int> m_arr1;  // +0x14
    TArray<int> m_arr2;  // +0x20
    VtblObjH* Init();
};
DECOMP_OFFSET_ASSERT(VtblObjH, m_arr0, 0x08);
DECOMP_OFFSET_ASSERT(VtblObjH, m_arr1, 0x14);
DECOMP_OFFSET_ASSERT(VtblObjH, m_arr2, 0x20);

// 0x0070c8e0: vtable, short at +0x06, eight arrays.
struct VtblObjI {
    void* m_vtbl;        // +0x00
    s16 m_w4;            // +0x04
    s16 m_w6;            // +0x06
    TArray<int> m_arr0;  // +0x08
    TArray<int> m_arr1;  // +0x14
    TArray<int> m_arr2;  // +0x20
    TArray<int> m_arr3;  // +0x2C
    TArray<int> m_arr4;  // +0x38
    TArray<int> m_arr5;  // +0x44
    TArray<int> m_arr6;  // +0x50
    TArray<int> m_arr7;  // +0x5C
    VtblObjI* Init();
};
DECOMP_OFFSET_ASSERT(VtblObjI, m_arr0, 0x08);
DECOMP_OFFSET_ASSERT(VtblObjI, m_arr7, 0x5C);

// 0x00711210: vtable, short at +0x06, five arrays.
struct VtblObjJ {
    void* m_vtbl;        // +0x00
    s16 m_w4;            // +0x04
    s16 m_w6;            // +0x06
    TArray<int> m_arr0;  // +0x08
    TArray<int> m_arr1;  // +0x14
    TArray<int> m_arr2;  // +0x20
    TArray<int> m_arr3;  // +0x2C
    TArray<int> m_arr4;  // +0x38
    TArray<int> m_arr5;  // +0x44
    VtblObjJ* Init();
};
DECOMP_OFFSET_ASSERT(VtblObjJ, m_arr0, 0x08);
DECOMP_OFFSET_ASSERT(VtblObjJ, m_arr5, 0x44);


// 0x007095e0: three-word setter.
struct TripleSet {
    int m_a;          // +0x00
    int m_b;          // +0x04
    int m_c;          // +0x08
    void Set(int a, int b, int c);
};
DECOMP_OFFSET_ASSERT(TripleSet, m_c, 0x08);

// 0x007054f0: vtable-ish stores at +0x00/+0x08 (the latter twice).
struct VtblSet2 {
    void* m_00;       // +0x00
    s16 m_w4;         // +0x04
    s16 m_w6;         // +0x06
    void* m_08;       // +0x08
    int m_0C;         // +0x0C
    int m_10;         // +0x10
    unsigned m_14;    // +0x14
    int m_18;         // +0x18
    VtblSet2* Init();
};
DECOMP_OFFSET_ASSERT(VtblSet2, m_08, 0x08);
DECOMP_OFFSET_ASSERT(VtblSet2, m_18, 0x18);

}  // namespace exe_y
