#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x008a0000..0x008bffff leaf helpers (unit exe/exe_al).
//
// The high mid-range of this exe is dominated by small standard-ABI member
// accessors of template containers: element accessors, field mask getters,
// bitfield setters and reset helpers. Multi-instance families are templates
// instantiated once per VA (tag type); single-site helpers are plain types.
// ---------------------------------------------------------------------------

namespace exe_al {

struct TriWord {
    s32 m_a;              // +0x00
    s32 m_b;              // +0x04
    u32 m_c;              // +0x08
};
DECOMP_OFFSET_ASSERT(TriWord, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriWord, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriWord, m_c, 0x08);
DECOMP_SIZE_ASSERT(TriWord, 0xC);

struct PtrWord {
    u8* m_p;              // +0x00
};
DECOMP_OFFSET_ASSERT(PtrWord, m_p, 0x00);

struct IntWord {
    s32 m_a;              // +0x00
};
DECOMP_OFFSET_ASSERT(IntWord, m_a, 0x00);

struct IntPtr {
    int* m_p;             // +0x00
};
DECOMP_OFFSET_ASSERT(IntPtr, m_p, 0x00);

struct FiveWord {
    s32 m_a;              // +0x00
    s32 m_b;              // +0x04
    u32 m_c;              // +0x08
    s32 m_d;              // +0x0C
    s32 m_e;              // +0x10
};
DECOMP_OFFSET_ASSERT(FiveWord, m_a, 0x00);
DECOMP_OFFSET_ASSERT(FiveWord, m_b, 0x04);
DECOMP_OFFSET_ASSERT(FiveWord, m_c, 0x08);
DECOMP_OFFSET_ASSERT(FiveWord, m_d, 0x0C);
DECOMP_OFFSET_ASSERT(FiveWord, m_e, 0x10);
DECOMP_SIZE_ASSERT(FiveWord, 0x14);

// Opaque element types: one tag per instantiation.
struct Tag00 {};
struct Tag01 {};
struct Tag02 {};
struct Tag03 {};
struct Tag04 {};
struct Tag05 {};
struct Tag06 {};
struct Tag07 {};
struct Tag08 {};
struct Tag09 {};
struct Tag10 {};
struct Tag11 {};
struct Tag12 {};
struct Tag13 {};
struct Tag14 {};
struct Tag15 {};
struct Tag16 {};
struct Tag17 {};
struct Tag18 {};
struct Tag19 {};
struct Tag20 {};
struct Tag21 {};
struct Tag22 {};
struct Tag23 {};
struct Tag24 {};
struct Tag25 {};
struct Tag26 {};
struct Tag27 {};
struct Tag28 {};
struct Tag29 {};
struct Tag30 {};
struct Tag31 {};
struct Tag32 {};

struct FlagBits16 {
    u8 m_pad[0x0C];      // +0x00..+0x0B
    u16 m_flags;         // +0x0C
    void Or100();
};

struct FlagBits16B {
    u8 m_pad[0x0C];      // +0x00..+0x0B
    u16 m_flags;         // +0x0C
    unsigned Get6() const;
};

struct FlagBits16C {
    u8 m_pad[0x0C];      // +0x00..+0x0B
    u16 m_flags;         // +0x0C
    int IsTarget() const;
};

struct IntSlot {
    s32 m_v;            // +0x00
    int At32(int i);
};

struct IntSlotB {
    s32 m_v;            // +0x00
    int Take();
};

struct Triple {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    s32 m_c;            // +0x08
    Triple* Set(int v, int d);
};

struct BufHead {
    char* m_first;      // +0x00
    char* m_last;       // +0x04
    char* m_end;        // +0x08
    BufHead* Init();
};

struct Mixed4 {
    s32 m_a;            // +0x00
    u8 m_b;             // +0x04
    s32 m_c;            // +0x08
    u8 m_d;             // +0x0C
    void Assign(const Mixed4* o);
};

struct BigInit {
    s32 m_a;            // +0x00
    u8 m_b;             // +0x04
    s32 m_c;            // +0x08
    u8 m_d;             // +0x0C
    s32 m_e;            // +0x10
    s32 m_f;            // +0x14
    s32 m_g;            // +0x18
    s32 m_h;            // +0x1C
    s32 m_i;            // +0x20
    u8 m_pad24[0x04];   // +0x24..+0x27
    u8 m_j;             // +0x28
    u8 m_pad[0x27];     // +0x29..+0x4F
    s32 m_k;            // +0x50
    BigInit* Init();
};

struct FloatBits {
    u8 m_pad[0x5C];      // +0x00..+0x5B
    u32 m_bits;          // +0x5C
    void Set(u32 v);
};

struct WordOnly {
    u16 m_w;            // +0x00
    WordOnly* Init();
};

struct WordPair {
    s32 m_a;            // +0x00
    u16 m_b;            // +0x04
    WordPair* Init();
};

struct BufHeadB {
    char* m_first;      // +0x00
    s32 m_last;         // +0x04
    s32 m_end;          // +0x08
    BufHeadB* Init(int v);
};

struct ByteSlot {
    u8 m_b;             // +0x00
    ByteSlot* Set(u8 v);
};

struct FlagBits16D {
    u8 m_pad[0x0C];      // +0x00..+0x0B
    u16 m_flags;         // +0x0C
    void Or400();
};

struct Elem6 {
    u16 m_a;            // +0x00
    u16 m_b;            // +0x02
    u16 m_c;            // +0x04
};
DECOMP_SIZE_ASSERT(Elem6, 6);

struct Elem6Arr {
    Elem6* m_p;         // +0x00
    Elem6* At(int i);
};

extern "C" int g_AL_vtbl_8ad070;

struct VtblSlot {
    void* m_vtbl;       // +0x00
    s32 m_x;            // +0x04
    VtblSlot* Init(int v);
};

struct SixWords {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    u32 m_c;            // +0x08
    s32 m_d;            // +0x0C
    s32 m_e;            // +0x10
    u32 m_f;            // +0x14
    SixWords* Init();
};

struct IntSlotC {
    s32 m_v;            // +0x00
    int At16(int i);
};

struct IntSlotD {
    s32 m_v;            // +0x00
    void Set(int v);
};

struct Size8 {
    u8 m_pad[0x08];     // +0x00..+0x07
    s32 m_n;            // +0x08
    int Size();
};

struct FiveSkip {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    u32 m_c;            // +0x08
    s32 m_d;            // +0x0C
    s32 m_e;            // +0x10
    s32 m_f;            // +0x14
    FiveSkip* Init();
};

struct Mixed9 {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    u16 m_c;            // +0x08
    s32 m_d;            // +0x0C
    u16 m_e;            // +0x10
    u8 m_f;             // +0x12
    u8 m_g;             // +0x13
    s32 m_h;            // +0x14
    Mixed9* Init();
};

struct TripleSrc {
    u16 m_a;            // +0x00
    u16 m_pad0;         // +0x02
    u16 m_b;            // +0x04
    u16 m_pad1;         // +0x06
    u16 m_c;            // +0x08
};

struct WordTriple {
    u16 m_a;            // +0x00
    u16 m_b;            // +0x02
    u16 m_c;            // +0x04
    void Assign(const TripleSrc* o);
};

extern "C" int g_AL_vtbl_8ad100;

struct VtblQuad {
    void* m_vtbl;       // +0x00
    s32 m_b;            // +0x04
    s32 m_c;            // +0x08
    s32 m_d;            // +0x0C
    VtblQuad* Init(int a, int b, int c);
};

struct Offsets44 {
    u8 m_pad[0x44];     // +0x00..+0x43
    s32 m_a;            // +0x44
    u8 m_pad2[0x0C];    // +0x48..+0x53
    s32 m_b;            // +0x54
    int Calc();
};

struct Pair24 {
    u8 m_pad[0x24];     // +0x00..+0x23
    s32 m_a;            // +0x24
    s32 m_b;            // +0x28
    int IsNeg() const;
};

struct Int20 {
    u8 m_pad[0x20];     // +0x00..+0x1F
    s32 m_a;            // +0x20
    int IsPos() const;
};

struct Range20 {
    u8 m_pad[0x20];     // +0x00..+0x1F
    s32 m_a;            // +0x20
    s32 m_b;            // +0x24
    s32 m_c;            // +0x28
    s32 m_d;            // +0x2C
    s32 m_e;            // +0x30
    s32 m_f;            // +0x34
    Range20* Init();
};

struct E64 {
    u8 m_pad[0x40];
};
DECOMP_SIZE_ASSERT(E64, 0x40);

struct Array64 {
    E64* m_data;        // +0x00
    int m_count;        // +0x04
    E64* Get(int i);
};

struct Idx20 {
    u8 m_pad[0x14];     // +0x00..+0x13
    int* m_data;        // +0x14
    u8 m_pad2[0x08];    // +0x18..+0x1F
    int* m_idx;         // +0x20
    int Get(int i);
};

struct Quad {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    s32 m_c;            // +0x08
    s32 m_d;            // +0x0C
    void Assign(const Quad* o);
};

struct E12 {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    s32 m_c;            // +0x08
};
DECOMP_SIZE_ASSERT(E12, 12);

struct Elem12Arr {
    E12* m_p;           // +0x00
    E12* At(int i);
};

struct PairB {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    PairB* Set(int a, int b);
};

struct PairC {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    PairC* Set(const PairC* o);
};

int NotMinus1(int x);

int Eq(int a, int b);

int RoundUp4(int n);

struct Count8B {
    u8 m_pad[0x08];     // +0x00..+0x07
    s32 m_count;        // +0x08
    int Size();
};

int RoundUp5(int n);

unsigned Hash2(unsigned a, unsigned b);

unsigned Hash3(unsigned a, unsigned b, unsigned c);

void Clear2(int* p);

int Eq2(int a, int b, int c, int d);

struct Obj10 {
    u8 m_pad[0x10];     // +0x00..+0x0F
    s32 m_idx;          // +0x10
};

struct Base2C {
    u8 m_pad[0x2C];     // +0x00..+0x2B
    int* m_base;        // +0x2C
    int* Get(Obj10* o);
};

struct Quad4 {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    s32 m_c;            // +0x08
    s32 m_d;            // +0x0C
    Quad4* Init();
};

struct BitStore2 {
    u8 m_pad[0x08];     // +0x00..+0x07
    s32 m_size;         // +0x08
    s32 m_words[1];     // +0x0C
};

struct BitSet2 {
    BitStore2* m_p;     // +0x00
    void Set(int i);
};

struct Int4C {
    s32 m_pad;          // +0x00
    s32 m_a;            // +0x04
    int IsZero() const;
};

struct E64C {
    u8 m_pad[0x40];
};
DECOMP_SIZE_ASSERT(E64C, 0x40);

struct Array64C {
    E64C* m_data;       // +0x00
    int m_count;        // +0x04
    E64C* Next(int* idx);
};

struct TripleC {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    s32 m_c;            // +0x08
    void Set(int a, int b, int c);
};

struct Idx8B {
    u8 m_pad[0x08];     // +0x00..+0x07
    int* m_data;        // +0x08
    u8 m_pad2[0x14];    // +0x0C..+0x1F
    int* m_idx;         // +0x20
    int Get(int i);
};

struct WordAt12B {
    u8 m_pad[0x12];     // +0x00..+0x11
    u16 m_w;            // +0x12
};

struct PairArgB {
    s32 m_sum;          // +0x00
    WordAt12B* m_p;     // +0x04
    void Set(int v, WordAt12B* w);
};

struct E8 {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
};
DECOMP_SIZE_ASSERT(E8, 8);

struct IntArr8B {
    E8* m_p;            // +0x00
    int Get(int i);
};

struct Node8C {
    u8 m_pad[0x08];     // +0x00..+0x07
    Node8C* m_next;     // +0x08
};

struct Holder8C {
    u8 m_pad[0x08];     // +0x00..+0x07
    Node8C** m_pp;      // +0x08
    Node8C* Next();
};

extern "C" int g_AL_vtbl_8a0f30;

struct VtblA {
    void* m_vtbl;       // +0x00
    VtblA* Init();
};

extern "C" int g_AL_vtbl_8abb20;

struct VtblB {
    void* m_vtbl;       // +0x00
    VtblB* Init();
};

extern "C" int g_AL_vtbl_8b8af0;

struct VtblC {
    void* m_vtbl;       // +0x00
    VtblC* Init(int unused);
};

struct E8C {
    s32 m_a;            // +0x00
    u16 m_b;            // +0x04
};

void FillA(E8C* dst, int n);

struct E8W {
    u16 m_a;            // +0x00
    u16 m_b;            // +0x02
    s32 m_c;            // +0x04
};

void FillB(E8W* dst, int n);

struct ShortOwnerF {
    u8 m_pad[0x0C];      // +0x00..+0x0B
    short* m_arr;       // +0x0C
};

struct ShortArrF {
    u8 m_pad[0x2C];     // +0x00..+0x2B
    ShortOwnerF* m_p;   // +0x2C
    int Get(int i);
};

extern "C" int g_AL_tab_00ca6e80[];

unsigned Mix(int a, int b);

struct PtrCount {
    int* m_data;        // +0x00
    int m_count;        // +0x04
    void EraseAt(int i);
};

struct FloatBitsB {
    u8 m_pad[0x6C];      // +0x00..+0x6B
    u32 m_bits;          // +0x6C
    void Set(u32 v);
};

struct FloatBitsD {
    u8 m_pad[0x0C];      // +0x00..+0x0B
    u32 m_bits;          // +0x0C
    void Set(u32 v);
};

unsigned Hash(unsigned a, unsigned b);

unsigned Pack2(u8 a, u8 b, u8 c, u8 d);

struct TripleD {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    s32 m_c;            // +0x08
    void Set(int a, int b, int c);
};

struct TripleE {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    s32 m_c;            // +0x08
    void Set(int a, int b, int c);
};

struct Size8B {
    u8 m_pad[0x08];     // +0x00..+0x07
    s32 m_n;            // +0x08
    int Size();
};

int RoundUp4B(int n);

float Div(__int64 a, __int64 b);

// ---------------------------------------------------------------------------
// TriReset: 33 instantiations (23 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct TriReset : TriWord {
    TriReset<T>* Reset();
};

// ---------------------------------------------------------------------------
// MaskOf: 16 instantiations (9 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct MaskOf : TriWord {
    u32 Mask() const;
};

// ---------------------------------------------------------------------------
// ClearOf: 13 instantiations (8 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct ClearOf : TriWord {
    void ClearB();
};

// ---------------------------------------------------------------------------
// SetOf: 14 instantiations (11 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct SetOf : TriWord {
    SetOf<T>* SetA(s32 v);
};

// ---------------------------------------------------------------------------
// At8Of: 15 instantiations (12 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct At8Of : PtrWord {
    u8* At8(int i);
};

// ---------------------------------------------------------------------------
// AddT: 8 instantiations (11 B each).
// ---------------------------------------------------------------------------
template <typename T>
int AddT(int a, int b);

// ---------------------------------------------------------------------------
// At4Of: 8 instantiations (12 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct At4Of : PtrWord {
    u8* At4(int i);
};

// ---------------------------------------------------------------------------
// Init5Of: 7 instantiations (29 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct Init5Of : FiveWord {
    Init5Of<T>* Init5(s32 v);
};

// ---------------------------------------------------------------------------
// At2Of: 5 instantiations (12 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct At2Of : IntWord {
    int At2(int i);
};

// ---------------------------------------------------------------------------
// MaskBOf: 5 instantiations (9 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct MaskBOf : TriWord {
    u32 MaskB() const;
};

// ---------------------------------------------------------------------------
// AddAOf: 4 instantiations (9 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct AddAOf : TriWord {
    int AddA(int v);
};

// ---------------------------------------------------------------------------
// TriResetFF: 4 instantiations (23 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct TriResetFF : TriWord {
    TriResetFF<T>* ResetFF();
};

// ---------------------------------------------------------------------------
// NextCOf: 3 instantiations (10 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct NextCOf : TriWord {
    u32 NextC() const;
};

// ---------------------------------------------------------------------------
// Get8Of: 3 instantiations (12 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct Get8Of : IntPtr {
    int Get8(int i);
};

// ---------------------------------------------------------------------------
// At80Of: 2 instantiations (15 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct At80Of : IntWord {
    int At80(int i);
};

// ---------------------------------------------------------------------------
// At64Of: 2 instantiations (12 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct At64Of : IntWord {
    int At64(int i);
};

// ---------------------------------------------------------------------------
// At48Of: 2 instantiations (15 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct At48Of : IntWord {
    int At48(int i);
};

// ---------------------------------------------------------------------------
// SetNegT: 2 instantiations (11 B each).
// ---------------------------------------------------------------------------
template <typename T>
void SetNegT(int* p);

// ---------------------------------------------------------------------------
// ClearThis: 2 instantiations (9 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct ClearThis : IntWord {
    ClearThis<T>* Clear();
};

// ---------------------------------------------------------------------------
// SetAtOf: 2 instantiations (17 B each).
// ---------------------------------------------------------------------------
template <typename T>
struct SetAtOf : IntPtr {
    void SetAt(int i, int v);
};

// ---------------------------------------------------------------------------
// AbsFT: 3 instantiations (15 B each).
// ---------------------------------------------------------------------------
template <typename T>
float AbsFT(float x);

// ---------------------------------------------------------------------------
// IsPow2T: 3 instantiations (15 B each).
// ---------------------------------------------------------------------------
template <typename T>
int IsPow2T(unsigned v);

// ---------------------------------------------------------------------------
// Vec8Reset: 23 instantiations (63 B each): reset an 8-byte-element vector,
// freeing the buffer through the global allocator's vtable when flagged.
// ---------------------------------------------------------------------------
typedef void (__thiscall* AllocFreeFn)(void* self, void* p, unsigned size);

struct AllocVtbl {
    u8 m_pad[0x10];      // +0x00..+0x0F
    AllocFreeFn m_free; // +0x10
};
DECOMP_OFFSET_ASSERT(AllocVtbl, m_free, 0x10);

struct Allocator {
    AllocVtbl* m_vtbl;   // +0x00
};

extern "C" Allocator g_AL_alloc;

template <typename T>
struct Vec8Reset {
    void* m_data;       // +0x00
    s32 m_count;        // +0x04
    s32 m_cap;          // +0x08
    void Reset();
};
DECOMP_OFFSET_ASSERT(Vec8Reset<Tag00>, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Vec8Reset<Tag00>, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec8Reset<Tag00>, m_cap, 0x08);

// ---------------------------------------------------------------------------
// Vec8Push: 21 instantiations (71 B each): append one 8-byte element
// {value, tag} to a vector, growing through the allocator when full.
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_00597460(void* alloc, void* vec, unsigned elemSize);

struct Elem8 {
    void* m_a;          // +0x00
    s32 m_b;            // +0x04
};
DECOMP_OFFSET_ASSERT(Elem8, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Elem8, m_b, 0x04);
DECOMP_SIZE_ASSERT(Elem8, 8);

template <typename T, unsigned N>
struct Vec8Push {
    Elem8* m_data;      // +0x00
    s32 m_count;        // +0x04
    s32 m_cap;          // +0x08
    int Push(void* v);
};
typedef Vec8Push<Tag00, 0> Vec8PushT0;
DECOMP_OFFSET_ASSERT(Vec8PushT0, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Vec8PushT0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec8PushT0, m_cap, 0x08);

// ---------------------------------------------------------------------------
// Swap3: 3 instantiations (41 B each): field-wise exchange of a 3-dword record.
// ---------------------------------------------------------------------------
template <typename T>
struct Swap3 {
    s32 m_a;            // +0x00
    s32 m_b;            // +0x04
    s32 m_c;            // +0x08
    void Swap(Swap3<T>* o);
};

// ---------------------------------------------------------------------------
// Check8: 3 instantiations (19 B each): predicate written through an out
// pointer.
// ---------------------------------------------------------------------------
template <typename T>
struct Check8 {
    u8 m_pad[0x08];     // +0x00..+0x07
    s32 m_n;            // +0x08
    void Check(bool* r, int i);
};

// ---------------------------------------------------------------------------
// Get0Of / Get4Of: 30 + 14 instantiations (3 / 4 B): first-dword getters at
// offset 0 and 4.
// ---------------------------------------------------------------------------
template <typename T>
struct Get0Of {
    s32 m_v;            // +0x00
    int Get() const;
};

template <typename T>
struct Get4Of {
    u8 m_pad[0x04];     // +0x00..+0x03
    s32 m_v;            // +0x04
    int Get() const;
};

// ---------------------------------------------------------------------------
// Lea8Of: 2 instantiations (4 B each): address of the dword at +0x08.
// ---------------------------------------------------------------------------
template <typename T>
struct Lea8Of {
    u8 m_pad[0x08];     // +0x00..+0x07
    s32 m_v;            // +0x08
    s32* Get();
};

// ---------------------------------------------------------------------------
// FwdV: 12 instantiations (17-21 B each): tail-forward a scaled index to
// vtable slot +0x10.
// ---------------------------------------------------------------------------
struct IfaceV {
    virtual void m00();     // +0x00
    virtual void m04();     // +0x04
    virtual void m08();     // +0x08
    virtual void m0C();     // +0x0C
    virtual void m10(int a, int b); // +0x10
};

template <typename T, int N>
struct FwdV : IfaceV {
    void F(int a, int b) { m10(a, b * N); }
};

// ---------------------------------------------------------------------------
// IdentityT: 6 instantiations (5 B each): argument pass-through.
// ---------------------------------------------------------------------------
template <typename T>
int IdentityT(int unused, int x);

// ---------------------------------------------------------------------------
// SqrtT / InvSqrtT: 6 + 4 instantiations (18 / 30 B): x87 square root
// wrappers around the CRT entry.
// ---------------------------------------------------------------------------
template <typename T>
float SqrtT(float x);

template <typename T>
float InvSqrtT(float x);

// ---------------------------------------------------------------------------
// AllocThunkT: 4 instantiations (23 B each): __stdcall allocator forwarders.
// ---------------------------------------------------------------------------
extern "C" void* __stdcall FUN_005bf070(void* alloc, void* a, void* b);

template <typename T>
void* __stdcall AllocThunkT(void* a, void* b);

// ---------------------------------------------------------------------------
// Vec8ResetArg: 8 instantiations (60 B each): reset with a caller-supplied
// allocator.
// ---------------------------------------------------------------------------
template <typename T>
struct Vec8ResetArg {
    void* m_data;       // +0x00
    s32 m_count;        // +0x04
    s32 m_cap;          // +0x08
    void Reset(Allocator* a);
};

// ---------------------------------------------------------------------------
// Vec8PushArg / Vec8PushG: 8 instantiations each (65 B): append a copy of an
// 8-byte element, growing through a caller-supplied / global allocator.
// ---------------------------------------------------------------------------
template <typename T>
struct Vec8PushArg {
    Elem8* m_data;      // +0x00
    s32 m_count;        // +0x04
    s32 m_cap;          // +0x08
    void Push(Allocator* a, const Elem8* v);
};

template <typename T>
struct Vec8PushG {
    Elem8* m_data;      // +0x00
    s32 m_count;        // +0x04
    s32 m_cap;          // +0x08
    void Push(const Elem8* v);
};

// ---------------------------------------------------------------------------
// Copy8T: 8 instantiations (41 B each): checked fill of n 8-byte elements
// from one source element.
// ---------------------------------------------------------------------------
template <typename T>
void Copy8T(Elem8* dst, int n, const Elem8* v);

// ---------------------------------------------------------------------------
// RelHolder: 8 instantiations (22 B each): release the payload through
// FUN_005953e0 then null the field.
// ---------------------------------------------------------------------------
extern "C" void __fastcall FUN_005953e0(void* p);

template <typename T>
struct RelHolder {
    T* m_p;             // +0x00
    void Release();
};
DECOMP_OFFSET_ASSERT(RelHolder<Tag00>, m_p, 0x00);

// ---------------------------------------------------------------------------
// Second-pass coverage families (0x008a..0x008b).
// ---------------------------------------------------------------------------
struct Tag33 {};
struct Tag34 {};
struct Tag35 {};
struct Tag36 {};
struct Tag37 {};
struct Tag38 {};
struct Tag39 {};
struct Tag40 {};
struct Tag41 {};
struct Tag42 {};
struct Tag43 {};
struct Tag44 {};
struct Tag45 {};
struct Tag46 {};
struct Tag47 {};
struct Tag48 {};
struct Tag49 {};
struct Tag50 {};
struct Tag51 {};
struct Tag52 {};
struct Tag53 {};
struct Tag54 {};
struct Tag55 {};
struct Tag56 {};
struct Tag57 {};
struct Tag58 {};
struct Tag59 {};
struct Tag60 {};
struct Tag61 {};
struct Tag62 {};
struct Tag63 {};
struct Tag64 {};
struct Tag65 {};
struct Tag66 {};
struct Tag67 {};
struct Tag68 {};
struct Tag69 {};
struct Tag70 {};
struct Tag71 {};
struct Tag72 {};

// Empty no-op member functions (1 B: bare `ret`).
template <typename T>
struct EmptyObj {
    void Clear();
};

// Vtable installers (7 B: store one constant pointer into +0).
extern "C" int g_AL_vtbl_8a0f20;
extern "C" int g_AL_vtbl_8abae0;

template <typename T>
struct VtblStore {
    void* m_vtbl;       // +0x00
    void Set();
};
DECOMP_OFFSET_ASSERT(VtblStore<Tag33>, m_vtbl, 0x00);

struct VtblStoreRet4 {
    void* m_vtbl;       // +0x00
    void* Set(int);
};

// Compact field views (4-7 B each).
struct WordAtC {
    u8 m_pad[0x0C];     // +0x00..+0x0B
    u16 m_val;          // +0x0C
    unsigned Get() const;
};
DECOMP_OFFSET_ASSERT(WordAtC, m_val, 0x0C);

struct IntAt8 {
    u8 m_pad[0x08];     // +0x00..+0x07
    int m_val;          // +0x08
    int Get() const;
};
DECOMP_OFFSET_ASSERT(IntAt8, m_val, 0x08);

struct IntAt10 {
    u8 m_pad[0x10];     // +0x00..+0x0F
    int m_val;          // +0x10
    int Get() const;
};
DECOMP_OFFSET_ASSERT(IntAt10, m_val, 0x10);

struct IntAt90 {
    u8 m_pad[0x90];     // +0x00..+0x8F
    int m_val;          // +0x90
    int Get() const;
};
DECOMP_OFFSET_ASSERT(IntAt90, m_val, 0x90);

struct PtrAt14 {
    u8 m_pad[0x14];     // +0x00..+0x13
    int* m_p;           // +0x14
    int** Addr();
};
DECOMP_OFFSET_ASSERT(PtrAt14, m_p, 0x14);

struct PtrAt38 {
    u8 m_pad[0x38];     // +0x00..+0x37
    int* m_p;           // +0x38
    int** Addr();
};
DECOMP_OFFSET_ASSERT(PtrAt38, m_p, 0x38);

struct IdentityRet {
    int m_val;          // +0x00
    int Self() const;
    int SelfArg(int) const;
};

// Capacity-doubling reservation family over FUN_005973d0 (49 B each).
extern "C" int __cdecl FUN_005973d0(void* alloc, void* vec, u32 cap, u32 elemSize);

struct AllocVtbl2 {
    void* m_pad[2];     // +0x00..+0x07
    void (__thiscall *m_free)(void* alloc, void* p, unsigned n); // +0x08
};
DECOMP_OFFSET_ASSERT(AllocVtbl2, m_free, 0x08);

struct Alloc2 {
    AllocVtbl2* m_vtbl; // +0x00
};
extern "C" Alloc2 g_AL_alloc_00c9d034;
extern "C" Allocator g_AL_alloc_00c9d02c;

template <typename T, unsigned Elem>
struct CapGrowArg {
    s32 m_a;            // +0x00
    s32 m_count;        // +0x04
    u32 m_cap;          // +0x08
    int Grow(Allocator* alloc, int need);
};
typedef CapGrowArg<Tag47, 32> CapGrowArgT0;
DECOMP_OFFSET_ASSERT(CapGrowArgT0, m_cap, 0x08);

template <typename T, unsigned Elem>
struct CapGrowG02C {
    s32 m_a;            // +0x00
    s32 m_count;        // +0x04
    u32 m_cap;          // +0x08
    int Grow(int need);
};
typedef CapGrowG02C<Tag47, 32> CapGrowG02CT0;
DECOMP_OFFSET_ASSERT(CapGrowG02CT0, m_cap, 0x08);

template <typename T, unsigned Elem>
struct CapGrowG034 {
    s32 m_a;            // +0x00
    s32 m_count;        // +0x04
    u32 m_cap;          // +0x08
    int Grow(int need);
};
typedef CapGrowG034<Tag47, 32> CapGrowG034T0;
DECOMP_OFFSET_ASSERT(CapGrowG034T0, m_cap, 0x08);

// Dispatch and wrapper helpers.
struct VTable10 {
    void* m_pad[4];     // +0x00..+0x0F
    void* m_fn;         // +0x10
};
struct Dispatch10 {
    VTable10* m_vtbl;   // +0x00
    int Call();
};

struct VTable0C {
    void* m_pad[3];     // +0x00..+0x0B
    void* m_fn;         // +0x0C
};
struct Dispatch0C {
    u8 m_pad[0x08];     // +0x00..+0x07
    void** m_obj;       // +0x08
    void Call();
};

template <typename T>
struct FreeBytes {
    void* m_data;       // +0x00
    u32 m_cap;          // +0x04
    s32 m_count;        // +0x08
    void Free();
};
DECOMP_OFFSET_ASSERT(FreeBytes<Tag56>, m_cap, 0x04);

struct ReleaseObj {
    virtual void m_release(int);
};
void ReleaseWithFlag(ReleaseObj* p);
void ReleaseWithFlag2(ReleaseObj* p);

extern "C" int __stdcall FUN_008a2a20(void* a, void* b, int c, int d, void* e);
extern "C" __declspec(noinline) int __stdcall WrapA2C00(void* a, void* b, int c, void* d);
extern "C" int __stdcall WrapA2D30(void* a, void* b, void* c);

extern "C" void __stdcall FUN_008b7b30(void* a, void* b, int c);
extern "C" int g_AL_arg_c9d040;
void __stdcall WrapB7EE0(void* a);

// Chained field views (7 B each).
struct Inner10 {
    u8 m_pad[0x10];     // +0x00..+0x0F
    int m_val;          // +0x10
};
struct NestedAt4 {
    u8 m_pad[0x04];     // +0x00..+0x03
    Inner10* m_inner;   // +0x04
    int Get() const;
};
DECOMP_OFFSET_ASSERT(NestedAt4, m_inner, 0x04);
DECOMP_OFFSET_ASSERT(Inner10, m_val, 0x10);

struct Inner1C {
    u8 m_pad[0x1C];     // +0x00..+0x1B
    int m_val;          // +0x1C
};
struct NestedAt2C {
    u8 m_pad[0x2C];     // +0x00..+0x2B
    Inner1C* m_inner;   // +0x2C
    int Get() const;
};
DECOMP_OFFSET_ASSERT(NestedAt2C, m_inner, 0x2C);
DECOMP_OFFSET_ASSERT(Inner1C, m_val, 0x1C);

// Free a 16-byte-word vector through the global allocator (37 B).
template <typename T>
struct FreeWords {
    void* m_data;       // +0x00
    u32 m_cap;          // +0x04
    s32 m_count;        // +0x08
    void Free();
};
DECOMP_OFFSET_ASSERT(FreeWords<Tag58>, m_cap, 0x04);

// Capacity-doubling tail-forwarders (31 B each).
extern "C" void __cdecl FUN_008bd9b0(int cap);
extern "C" void __cdecl FUN_008be090(int cap);
void __cdecl CapPrepareD9B0(int n);
void __cdecl CapPrepareE090(int n);

// Guarded virtual call through a global allocator (24 B).
extern "C" void* g_AL_ptr_ccabbc;
struct CallGlobalVtbl {
    void* m_pad[3];     // +0x00..+0x0B
    void* (__stdcall *m_fn)(void*); // +0x0C
};
struct CallGlobalAlloc {
    CallGlobalVtbl* m_vtbl; // +0x00
};
struct GuardedCall {
    void* m_ptr;        // +0x00
    void* Invoke();
};

// Chained this-returning calls (39 B).
extern "C" void* __fastcall ChainStep(void* self, void* arg);
extern "C" int g_AL_arg_bf041c;
extern "C" int g_AL_arg_c14fc4;
void ChainCalls(void* a, void* b);

// Global guard with initializer (45 B).
extern "C" u32 g_AL_flag_ccabb8;
extern "C" u32 g_AL_word_ccabb0;
extern "C" u32 g_AL_word_ccabb4;
extern "C" void __cdecl FUN_008bcd00(u32* p);
void GuardedInit();

// x87 floor wrapper returning its argument (27 B).
extern "C" double __cdecl FUN_00a0107a(double);
float FloorCall(float x);

// Negative sign-bit clear probe (19 B).
struct NegFlag4 {
    s32 m_0;        // +0x00
    u32 m_flags;    // +0x04
    bool* CheckClear(bool* result) const;
};
DECOMP_OFFSET_ASSERT(NegFlag4, m_flags, 0x04);

struct FillBlocks {
    u8 m_pad[0x20];     // +0x00..+0x1F
    s32 m_a;            // +0x20
    s32 m_b;            // +0x24
    s32 m_c;            // +0x28
    s32 m_d;            // +0x2C
    s32 m_e;            // +0x30
    s32 m_f;            // +0x34
    void Init();
};
DECOMP_OFFSET_ASSERT(FillBlocks, m_a, 0x20);

// Tail-call forwarders (5 B each).
extern "C" void __cdecl FUN_00595ad0();
extern "C" void __cdecl FUN_005bf130();
extern "C" void __cdecl FUN_008cb430();
extern "C" void __cdecl FUN_008cb450();
extern "C" void __cdecl FUN_00d2d10b();
extern "C" void __cdecl FUN_00d2d127();

template <typename T>
void ThunkTo595ad0() { FUN_00595ad0(); }
template <typename T>
void ThunkTo5bf130() { FUN_005bf130(); }
template <typename T>
void ThunkTo8cb430() { FUN_008cb430(); }
template <typename T>
void ThunkTo8cb450() { FUN_008cb450(); }
template <typename T>
void ThunkToD2d10b() { FUN_00d2d10b(); }
template <typename T>
void ThunkToD2d127() { FUN_00d2d127(); }

} // namespace exe_al
