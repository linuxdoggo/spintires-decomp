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
