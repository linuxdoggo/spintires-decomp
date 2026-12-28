#pragma once

#include "decomp_macros.h"

typedef unsigned long long u64;

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00a00000..0x00a1ffff leaf helpers (unit exe/exe_aw).
//
// This range mixes PhysFS internals (byte-order swaps, version query) with a
// large family of small inlined container accessors. Every annotated
// function below uses a standard ABI; whole-program-optimised
// (/GL + /LTCG) custom-register helpers are documented, not annotated.
// ---------------------------------------------------------------------------

namespace exe_aw {

// --- flag reset: m_flag = 0 at +4 -----------------------------------------
struct ResetA { u8 m_pad00[4]; int m_flag; void Reset(); };
DECOMP_OFFSET_ASSERT(ResetA, m_flag, 0x04);
struct ResetB { u8 m_pad00[4]; int m_flag; void Reset(); };
DECOMP_OFFSET_ASSERT(ResetB, m_flag, 0x04);
struct ResetC { u8 m_pad00[4]; int m_flag; void Reset(); };
DECOMP_OFFSET_ASSERT(ResetC, m_flag, 0x04);
struct ResetD { u8 m_pad00[4]; int m_flag; void Reset(); };
DECOMP_OFFSET_ASSERT(ResetD, m_flag, 0x04);
struct ResetE { u8 m_pad00[4]; int m_flag; void Reset(); };
DECOMP_OFFSET_ASSERT(ResetE, m_flag, 0x04);
struct ResetF { u8 m_pad00[4]; int m_flag; void Reset(); };
DECOMP_OFFSET_ASSERT(ResetF, m_flag, 0x04);

// --- masked bit accessor: m_bits & 0x3fffffff at +8 -----------------------
struct MaskA { u8 m_pad00[8]; u32 m_bits; u32 Get() const; };
DECOMP_OFFSET_ASSERT(MaskA, m_bits, 0x08);
struct MaskB { u8 m_pad00[8]; u32 m_bits; u32 Get() const; };
DECOMP_OFFSET_ASSERT(MaskB, m_bits, 0x08);
struct MaskC { u8 m_pad00[8]; u32 m_bits; u32 Get() const; };
DECOMP_OFFSET_ASSERT(MaskC, m_bits, 0x08);
struct MaskD { u8 m_pad00[8]; u32 m_bits; u32 Get() const; };
DECOMP_OFFSET_ASSERT(MaskD, m_bits, 0x08);
struct MaskE { u8 m_pad00[8]; u32 m_bits; u32 Get() const; };
DECOMP_OFFSET_ASSERT(MaskE, m_bits, 0x08);
struct MaskF { u8 m_pad00[8]; u32 m_bits; u32 Get() const; };
DECOMP_OFFSET_ASSERT(MaskF, m_bits, 0x08);

// --- u16 flag clear, returns this (flag at +6) ----------------------------
struct Flag6 {
    u8 m_pad00[6];
    u16 m_flag;          // +0x06
    Flag6* Clear();
};
DECOMP_OFFSET_ASSERT(Flag6, m_flag, 0x06);

// --- indexed accessors over a 4-byte element array ------------------------
struct Elem4A {
    int* m_data;         // +0x00
    int m_index;         // +0x04
    int* At() const;
};
DECOMP_OFFSET_ASSERT(Elem4A, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Elem4A, m_index, 0x04);

struct Elem4B {
    int* m_data;         // +0x00
    int m_index;         // +0x04
    int* Last() const;
};
DECOMP_OFFSET_ASSERT(Elem4B, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Elem4B, m_index, 0x04);

struct Elem4C {
    int* m_data;         // +0x00
    int m_index;         // +0x04
    int& Push(const int* value);
};
DECOMP_OFFSET_ASSERT(Elem4C, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Elem4C, m_index, 0x04);

// --- single-field setters / mutators at +4 --------------------------------
struct SetA { u8 m_pad00[4]; int m_value; void Set(int v); };
DECOMP_OFFSET_ASSERT(SetA, m_value, 0x04);
struct SubA { u8 m_pad00[4]; int m_value; void Sub(int v); };
DECOMP_OFFSET_ASSERT(SubA, m_value, 0x04);

// --- container accessors with a pointer base at +0 ------------------------
struct Base32 { u8* m_base; u8* At(int i); };
DECOMP_OFFSET_ASSERT(Base32, m_base, 0x00);
struct Base16 { u8* m_base; u8* At(int i); u8* At2(int i); };
DECOMP_OFFSET_ASSERT(Base16, m_base, 0x00);
struct Base8 { int* m_base; int* At(int i); int* At2(int i); };
DECOMP_OFFSET_ASSERT(Base8, m_base, 0x00);
struct Base4 { int* m_base; int* At(int i); };
DECOMP_OFFSET_ASSERT(Base4, m_base, 0x00);
struct Base20 { u8* m_base; u8* At(int i); };
DECOMP_OFFSET_ASSERT(Base20, m_base, 0x00);

// --- u16 index scaled by a caller-supplied base pointer -------------------
struct Idx16A {
    u16 m_index;         // +0x00
    u8* At(int base);
};
DECOMP_OFFSET_ASSERT(Idx16A, m_index, 0x00);
struct Idx16B {
    u8 m_pad00[2];
    u16 m_index;         // +0x02
    u8* At(int base);
};
DECOMP_OFFSET_ASSERT(Idx16B, m_index, 0x02);
struct Idx16C {
    u8 m_pad00[4];
    u16 m_index;         // +0x04
    u8* At(int base);
};
DECOMP_OFFSET_ASSERT(Idx16C, m_index, 0x04);

// --- compare-and-write-bool helpers ---------------------------------------
struct CmpA {
    int m_first;         // +0x00
    u8 m_pad04[8];
    int m_last;          // +0x0C
    bool* Check(bool* out);
};
DECOMP_OFFSET_ASSERT(CmpA, m_first, 0x00);
DECOMP_OFFSET_ASSERT(CmpA, m_last, 0x0C);

struct CmpB {
    int m_first;         // +0x00
    u8 m_pad04[8];
    int m_last;          // +0x0C
    bool* Check(bool* out);
};
DECOMP_OFFSET_ASSERT(CmpB, m_first, 0x00);
DECOMP_OFFSET_ASSERT(CmpB, m_last, 0x0C);

// --- int + two-float setter -----------------------------------------------
struct Mix3f {
    int m_i;             // +0x00
    float m_f4;          // +0x04
    float m_f8;          // +0x08
    void Set(int i, float a, float b);
};
DECOMP_OFFSET_ASSERT(Mix3f, m_i, 0x00);
DECOMP_OFFSET_ASSERT(Mix3f, m_f4, 0x04);
DECOMP_OFFSET_ASSERT(Mix3f, m_f8, 0x08);

// --- three-int setter ------------------------------------------------------
struct Vec3i {
    int m_x, m_y, m_z;
    void Set(int x, int y, int z);
};
DECOMP_OFFSET_ASSERT(Vec3i, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Vec3i, m_y, 0x04);
DECOMP_OFFSET_ASSERT(Vec3i, m_z, 0x08);

struct Vec3j {
    int m_x, m_y, m_z;
    void Set(int x, int y, int z);
};
DECOMP_OFFSET_ASSERT(Vec3j, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Vec3j, m_y, 0x04);
DECOMP_OFFSET_ASSERT(Vec3j, m_z, 0x08);

// --- object with a pointee at +0 and a u32 at +0xC -------------------------
struct Holder {
    u8* m_obj;           // +0x00
    u8 m_pad04[8];
    u32 m_value;         // +0x0C
    u64 Get() const;
};
DECOMP_OFFSET_ASSERT(Holder, m_obj, 0x00);
DECOMP_OFFSET_ASSERT(Holder, m_value, 0x0C);

// --- doubly-indirected u32 at +0x20 ---------------------------------------
struct Inner {
    u8 m_pad00[0x20];
    u32 m_field20;       // +0x20
};
DECOMP_OFFSET_ASSERT(Inner, m_field20, 0x20);

struct Outer {
    Inner* m_inner;      // +0x00
    u64 Get() const;
};
DECOMP_OFFSET_ASSERT(Outer, m_inner, 0x00);

// --- ordered compare of two fields (unsigned >=) --------------------------
struct RangeCheck {
    Inner* m_inner;      // +0x00
    u8 m_pad04[8];
    u32 m_value;         // +0x0C
    int Test() const;
};
DECOMP_OFFSET_ASSERT(RangeCheck, m_inner, 0x00);
DECOMP_OFFSET_ASSERT(RangeCheck, m_value, 0x0C);

// --- 16-bit byte-swap on ecx-only input (fastcall) -------------------------
// Declared in the .cpp as a __fastcall free function.

// --- PHYFS version struct --------------------------------------------------
struct PHYSFS_version {
    u8 major, minor, patch;
};

// --- 20-byte element ------------------------------------------------------
struct Elem20 {
    int m_v[5];
};
DECOMP_SIZE_ASSERT(Elem20, 0x14);

struct Elem20Arr {
    Elem20* m_data;      // +0x00
    int m_index;         // +0x04
    Elem20* Advance(int n);
};
DECOMP_OFFSET_ASSERT(Elem20Arr, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Elem20Arr, m_index, 0x04);

// --- 12-float vector ------------------------------------------------------
struct Float12 {
    float m_v[12];
    void Add(const float* src);
};

// ---------------------------------------------------------------------------
// Inline-buffer containers: Init stores the buffer address, the element count
// and a high-bit-tagged capacity constant. Two layouts exist (buffer at
// +0x0C or +0x10); the capacity constant differs per instantiation.
// ---------------------------------------------------------------------------
struct C24A {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    u8 m_buf[0x40];      // +0x0C
    C24A* Init(int n);
};
DECOMP_OFFSET_ASSERT(C24A, m_buf, 0x0C);

struct C24B {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    u8 m_buf[0x40];      // +0x0C
    C24B* Init(int n);
};
DECOMP_OFFSET_ASSERT(C24B, m_buf, 0x0C);

struct C24C {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    u8 m_buf[0x40];      // +0x0C
    C24C* Init(int n);
};
DECOMP_OFFSET_ASSERT(C24C, m_buf, 0x0C);

struct C24D {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    u8 m_buf[0x40];      // +0x0C
    C24D* Init(int n);
};
DECOMP_OFFSET_ASSERT(C24D, m_buf, 0x0C);

struct C24E {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    u8 m_buf[0x40];      // +0x0C
    C24E* Init(int n);
};
DECOMP_OFFSET_ASSERT(C24E, m_buf, 0x0C);

struct C24F {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    u8 m_buf[0x40];      // +0x0C
    C24F* Init(int n);
};
DECOMP_OFFSET_ASSERT(C24F, m_buf, 0x0C);

struct C24G {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    u8 m_buf[0x40];      // +0x0C
    C24G* Init(int n);
};
DECOMP_OFFSET_ASSERT(C24G, m_buf, 0x0C);

struct C24H {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    u8 m_buf[0x40];      // +0x0C
    C24H* Init(int n);
};
DECOMP_OFFSET_ASSERT(C24H, m_buf, 0x0C);

struct C24I {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    u8 m_buf[0x40];      // +0x0C
    C24I* Init(int n);
};
DECOMP_OFFSET_ASSERT(C24I, m_buf, 0x0C);

struct C24J {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    u8 m_buf[0x40];      // +0x0C
    C24J* Init(int n);
};
DECOMP_OFFSET_ASSERT(C24J, m_buf, 0x0C);

// --- buffer at +0x10 ------------------------------------------------------
struct C24K {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    u8 m_pad0C[4];       // +0x0C
    u8 m_buf[0x40];      // +0x10
    C24K* Init(int n);
};
DECOMP_OFFSET_ASSERT(C24K, m_buf, 0x10);

struct C24L {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    u8 m_pad0C[4];       // +0x0C
    u8 m_buf[0x40];      // +0x10
    C24L* Init(int n);
};
DECOMP_OFFSET_ASSERT(C24L, m_buf, 0x10);

// --- default-initialised inline-buffer containers (no argument) -----------
struct C23A {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    C23A* Init();
};
struct C23B {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    C23B* Init();
};

// --- 3-arg init: data, size, capacity | 0x80000000 (eight copies) ----------
struct C31A { void* m_data; int m_size; int m_capacity; C31A* Init(int* data, int size, int cap); };
struct C31B { void* m_data; int m_size; int m_capacity; C31B* Init(int* data, int size, int cap); };
struct C31C { void* m_data; int m_size; int m_capacity; C31C* Init(int* data, int size, int cap); };
struct C31D { void* m_data; int m_size; int m_capacity; C31D* Init(int* data, int size, int cap); };
struct C31E { void* m_data; int m_size; int m_capacity; C31E* Init(int* data, int size, int cap); };
struct C31F { void* m_data; int m_size; int m_capacity; C31F* Init(int* data, int size, int cap); };
struct C31G { void* m_data; int m_size; int m_capacity; C31G* Init(int* data, int size, int cap); };
struct C31H { void* m_data; int m_size; int m_capacity; C31H* Init(int* data, int size, int cap); };
struct C31I { void* m_data; int m_size; int m_capacity; C31I* Init(int* data, int size, int cap); };
struct C31J { void* m_data; int m_size; int m_capacity; C31J* Init(int* data, int size, int cap); };
struct C31K { void* m_data; int m_size; int m_capacity; C31K* Init(int* data, int size, int cap); };
struct C31L { void* m_data; int m_size; int m_capacity; C31L* Init(int* data, int size, int cap); };
struct C31M { void* m_data; int m_size; int m_capacity; C31M* Init(int* data, int size, int cap); };
struct C31N { void* m_data; int m_size; int m_capacity; C31N* Init(int* data, int size, int cap); };

// --- byte/word accessors over small state objects -------------------------
struct ByteSet {
    u8 m_b0;             // +0x00
    void Set(u8 v);
};
DECOMP_OFFSET_ASSERT(ByteSet, m_b0, 0x00);

struct WordOr {
    u16 m_w0;            // +0x00
    void Or(u16 v);
};
DECOMP_OFFSET_ASSERT(WordOr, m_w0, 0x00);

struct WordAnd {
    u16 m_w0;            // +0x00
    void And(u16 v);
};
DECOMP_OFFSET_ASSERT(WordAnd, m_w0, 0x00);

struct SubSetC {
    u8 m_pad00[0x0C];
    u8 m_state;          // +0x0C
    u8 m_sub;            // +0x0D
    void SetState(u8 v);
    void SetSub(u8 v);
};
DECOMP_OFFSET_ASSERT(SubSetC, m_state, 0x0C);
DECOMP_OFFSET_ASSERT(SubSetC, m_sub, 0x0D);

// --- 8-byte element with a trailing u16 flag ------------------------------
struct E8 {
    u8 m_pad00[6];
    u16 m_flag;          // +0x06
};
DECOMP_SIZE_ASSERT(E8, 0x08);
DECOMP_OFFSET_ASSERT(E8, m_flag, 0x06);

// --- three-field equality ------------------------------------------------
struct C48 {
    int m_a;             // +0x00
    int m_b;             // +0x04
    u8 m_pad08[4];
    int m_c;             // +0x0C
    void Equals(bool* out, const C48* other) const;
};
DECOMP_OFFSET_ASSERT(C48, m_a, 0x00);
DECOMP_OFFSET_ASSERT(C48, m_b, 0x04);
DECOMP_OFFSET_ASSERT(C48, m_c, 0x0C);

// --- float equality probes -----------------------------------------------
struct FA4 {
    u8 m_pad00[4];
    float m_f;           // +0x04
};
DECOMP_OFFSET_ASSERT(FA4, m_f, 0x04);

struct FA16 {
    u8 m_pad00[0x10];
    float m_f;           // +0x10
};
DECOMP_OFFSET_ASSERT(FA16, m_f, 0x10);

// --- sort three u16 keys by pointer ---------------------------------------
struct Sort3 {
    u8 m_pad00[0x10];
    u16* m_p0;           // +0x10
    u16* m_p1;           // +0x14
    u16* m_p2;           // +0x18
    void Sort();
};
DECOMP_OFFSET_ASSERT(Sort3, m_p0, 0x10);
DECOMP_OFFSET_ASSERT(Sort3, m_p1, 0x14);
DECOMP_OFFSET_ASSERT(Sort3, m_p2, 0x18);

// --- 48-byte element ------------------------------------------------------
struct Big48 {
    int m_v[12];
};
DECOMP_SIZE_ASSERT(Big48, 0x30);

// --- float-heavy default-initialised object (+0x00..+0x30) ----------------
struct Mix86 {
    u8 m_flag;           // +0x00
    u8 m_pad01[3];
    float m_f4;          // +0x04
    float m_f8;          // +0x08
    float m_fc;          // +0x0C
    float m_f10;         // +0x10
    float m_f14;         // +0x14
    float m_f18;         // +0x18
    float m_f1c;         // +0x1C
    float m_f20;         // +0x20
    float m_f24;         // +0x24
    float m_f28;         // +0x28
    float m_f2c;         // +0x2C
    float m_f30;         // +0x30
    Mix86();
};
DECOMP_OFFSET_ASSERT(Mix86, m_flag, 0x00);
DECOMP_OFFSET_ASSERT(Mix86, m_f4, 0x04);
DECOMP_OFFSET_ASSERT(Mix86, m_f8, 0x08);
DECOMP_OFFSET_ASSERT(Mix86, m_f30, 0x30);

} // namespace exe_aw

namespace exe_aw {

// --- state predicate ------------------------------------------------------
struct State28 {
    int m_a;             // +0x00
    int m_b;             // +0x04
    int m_state;         // +0x08
    int Valid() const;
};
DECOMP_OFFSET_ASSERT(State28, m_b, 0x04);
DECOMP_OFFSET_ASSERT(State28, m_state, 0x08);

// --- vtable-bearing 0x10-byte object --------------------------------------
struct Vt26 {
    void* m_vtbl;        // +0x00
    u16 m_w04;           // +0x04
    u16 m_w06;           // +0x06
    int m_08;            // +0x08
    int m_0C;            // +0x0C
    Vt26();
};
DECOMP_OFFSET_ASSERT(Vt26, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(Vt26, m_w06, 0x06);
DECOMP_OFFSET_ASSERT(Vt26, m_08, 0x08);
DECOMP_OFFSET_ASSERT(Vt26, m_0C, 0x0C);

// --- state-machine update (byte state at +0x0C, sub-state +0x0D, flags
//     u16 at +0x10) --------------------------------------------------------
struct State100 {
    u8 m_pad00[0x0C];
    u8 m_state;          // +0x0C
    u8 m_sub;            // +0x0D
    u8 m_pad0E[2];
    union {
        u16 m_flags;     // +0x10
        u8 m_lo;         // +0x10 (low byte view)
    };
    void Update();
};
DECOMP_OFFSET_ASSERT(State100, m_state, 0x0C);
DECOMP_OFFSET_ASSERT(State100, m_sub, 0x0D);
DECOMP_OFFSET_ASSERT(State100, m_flags, 0x10);

} // namespace exe_aw

namespace exe_aw {

// ---------------------------------------------------------------------------
// Single-field word getters: `mov eax,[ecx+N]; ret`. One struct per VA so each
// instantiation has its own symbol; the shape is shared.
// ---------------------------------------------------------------------------
struct Get0A { int m_value; int Get() const; };              // +0x00
struct Get0B { int m_value; int Get() const; };              // +0x00
struct Get0C { int m_value; int Get() const; };              // +0x00
struct Get0D { int m_value; int Get() const; };              // +0x00
struct Get4A { u8 m_pad00[4]; int m_value; int Get() const; };  // +0x04
struct Get4B { u8 m_pad00[4]; int m_value; int Get() const; };  // +0x04
struct Get4C { u8 m_pad00[4]; int m_value; int Get() const; };  // +0x04
struct Get4D { u8 m_pad00[4]; int m_value; int Get() const; };  // +0x04
struct Get4E { u8 m_pad00[4]; int m_value; int Get() const; };  // +0x04
struct Get4F { u8 m_pad00[4]; int m_value; int Get() const; };  // +0x04
struct Get4G { u8 m_pad00[4]; int m_value; int Get() const; };  // +0x04
struct Get8A { u8 m_pad00[8]; int m_value; int Get() const; };  // +0x08
DECOMP_OFFSET_ASSERT(Get0A, m_value, 0x00);
DECOMP_OFFSET_ASSERT(Get0B, m_value, 0x00);
DECOMP_OFFSET_ASSERT(Get0C, m_value, 0x00);
DECOMP_OFFSET_ASSERT(Get0D, m_value, 0x00);
DECOMP_OFFSET_ASSERT(Get4A, m_value, 0x04);
DECOMP_OFFSET_ASSERT(Get4B, m_value, 0x04);
DECOMP_OFFSET_ASSERT(Get4C, m_value, 0x04);
DECOMP_OFFSET_ASSERT(Get4D, m_value, 0x04);
DECOMP_OFFSET_ASSERT(Get4E, m_value, 0x04);
DECOMP_OFFSET_ASSERT(Get4F, m_value, 0x04);
DECOMP_OFFSET_ASSERT(Get4G, m_value, 0x04);
DECOMP_OFFSET_ASSERT(Get8A, m_value, 0x08);

// --- inline buffer at +0x10 ----------------------------------------------
struct BufA {
    u8 m_pad00[0x10];
    u8 m_buf[0x10];
    u8* GetBuffer();
};
DECOMP_OFFSET_ASSERT(BufA, m_buf, 0x10);

// --- int pair swap --------------------------------------------------------
void swapInts(int* a, int* b);

} // namespace exe_aw

namespace exe_aw {

// ---------------------------------------------------------------------------
// Capacity-grow helpers: a tagged capacity at +0x08 plus a growth callback.
// ---------------------------------------------------------------------------
struct ResA {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    int Reserve(int* p, int n);
};
DECOMP_OFFSET_ASSERT(ResA, m_capacity, 0x08);

struct ResB {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    int Reserve(int* p, int n);
};
DECOMP_OFFSET_ASSERT(ResB, m_capacity, 0x08);

struct ResC {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    int Reserve(int* p, int n);
};
DECOMP_OFFSET_ASSERT(ResC, m_capacity, 0x08);

struct ResD {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    int Reserve(int* p, int n);
};
DECOMP_OFFSET_ASSERT(ResD, m_capacity, 0x08);

// --- short form: no doubling, grow straight to n --------------------------
struct ResE {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    int Reserve(int* p, int n);
};
DECOMP_OFFSET_ASSERT(ResE, m_capacity, 0x08);

// --- one-argument form growing a fixed global array ------------------------
struct ResF {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    int Reserve(int n);
};
DECOMP_OFFSET_ASSERT(ResF, m_capacity, 0x08);

// ---------------------------------------------------------------------------
// Tagged-capacity vectors with a push_back that grows through a callback.
// ---------------------------------------------------------------------------
struct PushA {
    int* m_data;         // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    int& Push(int* p, const int* value);
};
DECOMP_OFFSET_ASSERT(PushA, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushA, m_capacity, 0x08);

struct PushB {
    int* m_data;         // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    int& Push(const int* value);
};
DECOMP_OFFSET_ASSERT(PushB, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushB, m_capacity, 0x08);

struct PushC {
    int* m_data;         // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    int& Push(const int* value);
};
DECOMP_OFFSET_ASSERT(PushC, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushC, m_capacity, 0x08);

struct PushD {
    u8* m_data;          // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void Push(const u8* value);
};
DECOMP_OFFSET_ASSERT(PushD, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushD, m_capacity, 0x08);

} // namespace exe_aw

namespace exe_aw {

// --- allocator interface: vtable slot 4 releases a buffer ------------------
struct Alloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, int bytes);
};

// Explicit vtable view of the process-global allocator object at 0x00c9d034.
struct AllocVtbl {
    void* m_slot0;   // +0x00
    void* m_slot1;   // +0x04
    void* m_slot2;   // +0x08
    void* m_slot3;   // +0x0C
    void (__thiscall* m_deallocate)(void* self, void* p, int bytes);   // +0x10
};
DECOMP_OFFSET_ASSERT(AllocVtbl, m_deallocate, 0x10);

extern "C" u32 g_aw_alloc;   // SpinTires.exe 0x00c9d034

// --- tagged-capacity vector release ---------------------------------------
struct RelA {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void Release(Alloc* alloc);
};
DECOMP_OFFSET_ASSERT(RelA, m_size, 0x04);
DECOMP_OFFSET_ASSERT(RelA, m_capacity, 0x08);

} // namespace exe_aw

namespace exe_aw {

struct RelB {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void Release(Alloc* alloc);
};
struct RelC {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void Release(Alloc* alloc);
};
struct RelD {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void Release(Alloc* alloc);
};
struct RelE {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void Release(Alloc* alloc);
};
struct RelF {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void Release(Alloc* alloc);
};
DECOMP_OFFSET_ASSERT(RelB, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(RelC, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(RelD, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(RelE, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(RelF, m_capacity, 0x08);

} // namespace exe_aw

namespace exe_aw {

// --- virtual dispatcher: scale the second argument and tail-call slot 4 ----
struct DispA {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void At(int a, int b);
    void Invoke(int a, int b);
};
struct DispB {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void At(int a, int b);
    void Invoke(int a, int b);
};
struct DispC {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void At(int a, int b);
    void Invoke(int a, int b);
};
struct DispD {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void At(int a, int b);
    void Invoke(int a, int b);
};
struct DispE {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void At(int a, int b);
    void Invoke(int a, int b);
};
struct DispF {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void At(int a, int b);
    void Invoke(int a, int b);
};

// --- return the second argument ------------------------------------------
int retSecond(int a, int b);

} // namespace exe_aw

namespace exe_aw {

struct Pair8 { int m0; int m1; };
DECOMP_SIZE_ASSERT(Pair8, 0x08);

struct PushE {
    Pair8* m_data;       // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    Pair8& Push(int* p, const Pair8* value);
};
DECOMP_OFFSET_ASSERT(PushE, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushE, m_capacity, 0x08);

} // namespace exe_aw

namespace exe_aw {

// --- release through the global allocator at 0x00c9d034 -------------------
struct RelG {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void Release();
};
DECOMP_OFFSET_ASSERT(RelG, m_capacity, 0x08);

} // namespace exe_aw

namespace exe_aw {

struct Pair20 { int m_v[5]; };
DECOMP_SIZE_ASSERT(Pair20, 0x14);

// --- 8-byte element push, buffer supplied by the caller --------------------
struct PushF {
    Pair8* m_data;       // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    Pair8& Push(int* p, const Pair8* value);
};
// --- 20-byte element push, buffer supplied by the caller ------------------
struct PushG {
    Pair20* m_data;      // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    Pair20& Push(int* p, const Pair20* value);
};
// --- 8-byte element push into the global array ----------------------------
struct PushH {
    Pair8* m_data;       // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    Pair8& Push(const Pair8* value);
};
// --- 20-byte element push into the global array ---------------------------
struct PushI {
    Pair20* m_data;      // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    Pair20& Push(const Pair20* value);
};
struct PushJ {
    Pair8* m_data;       // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    Pair8& Push(const Pair8* value);
};

} // namespace exe_aw

namespace exe_aw {

// --- resize to n elements, default-initialising the tail -------------------
struct ResizeA {
    E8* m_data;          // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void Resize(int* p, int n);
};
struct GrowA {
    E8* m_data;          // +0x00
    int m_size;          // +0x04
    E8* Grow(int n);
};

struct ResizeB {
    E8* m_data;          // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void Resize(int n);
};

} // namespace exe_aw

namespace exe_aw {

struct RelH {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void Release();
};
struct RelI {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void Release();
};

} // namespace exe_aw

namespace exe_aw {

// --- u16-element tagged-capacity vectors ----------------------------------
struct PushK {
    u16* m_data;         // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    u16& Push(u16* p, const u16* value);
};
DECOMP_OFFSET_ASSERT(PushK, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushK, m_capacity, 0x08);

struct PushL {
    u16* m_data;         // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    u16& Push(const u16* value);
};
DECOMP_OFFSET_ASSERT(PushL, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushL, m_capacity, 0x08);

// --- int-element push, buffer supplied by the caller ----------------------
struct PushM {
    int* m_data;         // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    int& Push(int* p, const int* value);
};
DECOMP_OFFSET_ASSERT(PushM, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushM, m_capacity, 0x08);

// --- resize to n elements, no tail initialisation --------------------------
struct ResizeC {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void Resize(int* p, int n);
};
DECOMP_OFFSET_ASSERT(ResizeC, m_size, 0x04);
DECOMP_OFFSET_ASSERT(ResizeC, m_capacity, 0x08);

struct ResizeD {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void Resize(int n);
};
DECOMP_OFFSET_ASSERT(ResizeD, m_size, 0x04);
DECOMP_OFFSET_ASSERT(ResizeD, m_capacity, 0x08);

// --- release through the global allocator, inline spelling ----------------
struct RelJ {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void Release();
};
DECOMP_OFFSET_ASSERT(RelJ, m_capacity, 0x08);

} // namespace exe_aw

namespace exe_aw {

// --- accumulator with a running maximum -----------------------------------
struct Acc8 {
    u8 m_pad00[8];
    int m_value;         // +0x08
    int m_max;           // +0x0C
    void Add(int unused, int n);
};
DECOMP_OFFSET_ASSERT(Acc8, m_value, 0x08);
DECOMP_OFFSET_ASSERT(Acc8, m_max, 0x0C);

// --- three u16/dword keys reached through pointers -------------------------
struct CKey3 {
    u16* m_p0;           // +0x00
    u16* m_p1;           // +0x04
    u8 m_pad08[4];
    int m_c;             // +0x0C
    void Equals(bool* out, const CKey3* other) const;
};
DECOMP_OFFSET_ASSERT(CKey3, m_p0, 0x00);
DECOMP_OFFSET_ASSERT(CKey3, m_p1, 0x04);
DECOMP_OFFSET_ASSERT(CKey3, m_c, 0x0C);

// --- thiscall callee reached from a cdecl wrapper --------------------------
struct WCall {
    void Method(int x);
};

// --- allocator interface with the release slot at vtable +0x08 ------------
struct Alloc2 {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, int bytes);
};

// --- TLS block whose allocator sits at +0x2C ------------------------------
struct TlsBlock {
    u8 m_pad00[0x2C];
    Alloc2* m_alloc;     // +0x2C
};
DECOMP_OFFSET_ASSERT(TlsBlock, m_alloc, 0x2C);


} // namespace exe_aw
