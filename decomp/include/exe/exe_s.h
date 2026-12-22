#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00640000..0x0065ffff leaf helpers (unit exe/exe_s).
//
// This range is dense with small container/template helpers: (first, last,
// capacity) triples, (first, count) pairs, element accessors and inline
// storage vectors. Identical shapes recur at many addresses because each
// translation unit instantiated its own copy; each address gets its own
// class here so every VA has exactly one owner.
// ---------------------------------------------------------------------------

namespace exe_s {

struct E16 {
    int m_w[4]; // +0x00
};
DECOMP_OFFSET_ASSERT(E16, m_w, 0x00);

struct E24 {
    int m_w[6]; // +0x00
};
DECOMP_OFFSET_ASSERT(E24, m_w, 0x00);

struct E32 {
    int m_w[8]; // +0x00
};
DECOMP_OFFSET_ASSERT(E32, m_w, 0x00);

struct E48 {
    int m_w[12]; // +0x00
};
DECOMP_OFFSET_ASSERT(E48, m_w, 0x00);

struct E64 {
    int m_w[16]; // +0x00
};
DECOMP_OFFSET_ASSERT(E64, m_w, 0x00);


struct E8 {
    int m_a;    // +0x00
    int m_b;    // +0x04
};
DECOMP_OFFSET_ASSERT(E8, m_a, 0x00);
DECOMP_OFFSET_ASSERT(E8, m_b, 0x04);

struct E12 {
    int m_w[3]; // +0x00
};
DECOMP_OFFSET_ASSERT(E12, m_w, 0x00);


// ---------------------------------------------------------------------------
// (first pointer at +0x00, element count at +0x04) pairs.
// ---------------------------------------------------------------------------
struct S44640 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    int* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S44640, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S44640, m_count, 0x04);

struct S44690 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    int* Back() const;
};
DECOMP_OFFSET_ASSERT(S44690, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S44690, m_count, 0x04);

struct S49d60 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    int* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S49d60, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S49d60, m_count, 0x04);

// Element removal helpers on the same (first, count) layout.
struct S44d70 {
    u8   m_pad00[0x04];
    int  m_count;   // +0x04
    void Remove(int n);
};
DECOMP_OFFSET_ASSERT(S44d70, m_count, 0x04);

struct S49e60 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(S49e60, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S49e60, m_count, 0x04);

// (first, count) with a linear search.
struct S49d80 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    int Find(const int* value, int start, int end) const;
};
DECOMP_OFFSET_ASSERT(S49d80, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S49d80, m_count, 0x04);

// Count-only accessors: the count lives at +0x04.
struct S44780 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(S44780, m_count, 0x04);

struct S447b0 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(S447b0, m_count, 0x04);

struct S47110 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(S47110, m_count, 0x04);

struct S49e50 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(S49e50, m_count, 0x04);

struct S4bbe0 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(S4bbe0, m_count, 0x04);

struct S4fb80 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(S4fb80, m_count, 0x04);

struct S51a70 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(S51a70, m_count, 0x04);

struct S528c0 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(S528c0, m_count, 0x04);

struct S52f70 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(S52f70, m_count, 0x04);

struct S593a0 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(S593a0, m_count, 0x04);

struct S5a3e0 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(S5a3e0, m_count, 0x04);

struct S5a3f0 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(S5a3f0, m_count, 0x04);

struct S5a400 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(S5a400, m_count, 0x04);

struct S5a410 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(S5a410, m_count, 0x04);

// Count at +0x0C.
struct S4d810 {
    u8  m_pad00[0x0C];
    int m_count;    // +0x0C
    void Clear();
};
DECOMP_OFFSET_ASSERT(S4d810, m_count, 0x0C);

// ---------------------------------------------------------------------------
// (first, last, capacity) triples; capacity carries a 0x80000000 flag bit.
// ---------------------------------------------------------------------------
struct S446b0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S446b0(int* first, int* last, int cap);
};
DECOMP_OFFSET_ASSERT(S446b0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S446b0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S446b0, m_cap, 0x08);

struct S44dc0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S44dc0(int* first, int* last, int cap);
};
DECOMP_OFFSET_ASSERT(S44dc0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S44dc0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S44dc0, m_cap, 0x08);

struct S49d30 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S49d30();
};
DECOMP_OFFSET_ASSERT(S49d30, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S49d30, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S49d30, m_cap, 0x08);

struct S49e30 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S49e30();
};
DECOMP_OFFSET_ASSERT(S49e30, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S49e30, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S49e30, m_cap, 0x08);

// Capacity accessors: capacity & 0x3fffffff (strip the flag bit).
struct S44720 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S44720, m_cap, 0x08);

struct S44770 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S44770, m_cap, 0x08);

struct S49dc0 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S49dc0, m_cap, 0x08);

// ---------------------------------------------------------------------------
// Four-word object with a flag word at +0x08 set to 0x80000000.
// ---------------------------------------------------------------------------
struct S40570 {
    int m_a;    // +0x00
    int m_b;    // +0x04
    int m_c;    // +0x08
    int m_d;    // +0x0C
    S40570();
};
DECOMP_OFFSET_ASSERT(S40570, m_a, 0x00);
DECOMP_OFFSET_ASSERT(S40570, m_b, 0x04);
DECOMP_OFFSET_ASSERT(S40570, m_c, 0x08);
DECOMP_OFFSET_ASSERT(S40570, m_d, 0x0C);

struct S40630 {
    int m_a;    // +0x00
    int m_b;    // +0x04
    int m_c;    // +0x08
    int m_d;    // +0x0C
    S40630();
};
DECOMP_OFFSET_ASSERT(S40630, m_a, 0x00);
DECOMP_OFFSET_ASSERT(S40630, m_b, 0x04);
DECOMP_OFFSET_ASSERT(S40630, m_c, 0x08);
DECOMP_OFFSET_ASSERT(S40630, m_d, 0x0C);

// ---------------------------------------------------------------------------
// Small vector with inline storage starting at +0x0C (capacity flag 8).
// ---------------------------------------------------------------------------
struct S450f0 {
    int* m_first;   // +0x00
    int  m_last;    // +0x04
    int  m_cap;     // +0x08
    int  m_buf[1];  // +0x0C (inline storage)
    S450f0(int n);
};
DECOMP_OFFSET_ASSERT(S450f0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S450f0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S450f0, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(S450f0, m_buf, 0x0C);

// ---------------------------------------------------------------------------
// Misc single-field accessors.
// ---------------------------------------------------------------------------
struct S45190 {
    u8   m_pad00[0x20];
    bool m_flag;    // +0x20
    bool* Get(bool* out) const;
};
DECOMP_OFFSET_ASSERT(S45190, m_flag, 0x20);

struct S451a0 {
    u8  m_pad00[0x08];
    int m_field;    // +0x08
    int* Get();
};
DECOMP_OFFSET_ASSERT(S451a0, m_field, 0x08);

struct S451b0 {
    u8  m_pad00[0x14];
    int m_field;    // +0x14
    int* Get();
};
DECOMP_OFFSET_ASSERT(S451b0, m_field, 0x14);

struct S451d0 {
    u8   m_pad00[0x0C];
    bool m_flag;    // +0x0C
    void Set(bool v);
};
DECOMP_OFFSET_ASSERT(S451d0, m_flag, 0x0C);

struct S644660 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S644660();
};
DECOMP_OFFSET_ASSERT(S644660, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S644660, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S644660, m_cap, 0x08);

struct S644d50 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S644d50();
};
DECOMP_OFFSET_ASSERT(S644d50, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S644d50, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S644d50, m_cap, 0x08);

struct S646670 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S646670();
};
DECOMP_OFFSET_ASSERT(S646670, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S646670, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S646670, m_cap, 0x08);

struct S646700 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S646700();
};
DECOMP_OFFSET_ASSERT(S646700, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S646700, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S646700, m_cap, 0x08);

struct S646750 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S646750();
};
DECOMP_OFFSET_ASSERT(S646750, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S646750, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S646750, m_cap, 0x08);

struct S6467e0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S6467e0();
};
DECOMP_OFFSET_ASSERT(S6467e0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S6467e0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S6467e0, m_cap, 0x08);

struct S646810 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S646810();
};
DECOMP_OFFSET_ASSERT(S646810, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S646810, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S646810, m_cap, 0x08);

struct S646c90 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S646c90();
};
DECOMP_OFFSET_ASSERT(S646c90, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S646c90, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S646c90, m_cap, 0x08);

struct S646cb0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S646cb0();
};
DECOMP_OFFSET_ASSERT(S646cb0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S646cb0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S646cb0, m_cap, 0x08);

struct S646cd0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S646cd0();
};
DECOMP_OFFSET_ASSERT(S646cd0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S646cd0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S646cd0, m_cap, 0x08);

struct S646cf0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S646cf0();
};
DECOMP_OFFSET_ASSERT(S646cf0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S646cf0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S646cf0, m_cap, 0x08);

struct S646d10 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S646d10();
};
DECOMP_OFFSET_ASSERT(S646d10, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S646d10, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S646d10, m_cap, 0x08);

struct S646d30 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S646d30();
};
DECOMP_OFFSET_ASSERT(S646d30, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S646d30, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S646d30, m_cap, 0x08);

struct S64a1b0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S64a1b0();
};
DECOMP_OFFSET_ASSERT(S64a1b0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64a1b0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S64a1b0, m_cap, 0x08);

struct S64a680 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S64a680();
};
DECOMP_OFFSET_ASSERT(S64a680, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64a680, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S64a680, m_cap, 0x08);

struct S64fa50 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S64fa50();
};
DECOMP_OFFSET_ASSERT(S64fa50, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64fa50, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S64fa50, m_cap, 0x08);

struct S64fab0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S64fab0();
};
DECOMP_OFFSET_ASSERT(S64fab0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64fab0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S64fab0, m_cap, 0x08);

struct S64fbe0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S64fbe0();
};
DECOMP_OFFSET_ASSERT(S64fbe0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64fbe0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S64fbe0, m_cap, 0x08);

struct S64fc50 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S64fc50();
};
DECOMP_OFFSET_ASSERT(S64fc50, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64fc50, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S64fc50, m_cap, 0x08);

struct S652780 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S652780();
};
DECOMP_OFFSET_ASSERT(S652780, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S652780, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S652780, m_cap, 0x08);

struct S652800 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S652800();
};
DECOMP_OFFSET_ASSERT(S652800, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S652800, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S652800, m_cap, 0x08);

struct S652970 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S652970();
};
DECOMP_OFFSET_ASSERT(S652970, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S652970, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S652970, m_cap, 0x08);

struct S652cb0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S652cb0();
};
DECOMP_OFFSET_ASSERT(S652cb0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S652cb0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S652cb0, m_cap, 0x08);

struct S652e10 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S652e10();
};
DECOMP_OFFSET_ASSERT(S652e10, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S652e10, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S652e10, m_cap, 0x08);

struct S652e70 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S652e70();
};
DECOMP_OFFSET_ASSERT(S652e70, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S652e70, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S652e70, m_cap, 0x08);

struct S6590c0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S6590c0();
};
DECOMP_OFFSET_ASSERT(S6590c0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S6590c0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S6590c0, m_cap, 0x08);

struct S659110 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S659110();
};
DECOMP_OFFSET_ASSERT(S659110, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S659110, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S659110, m_cap, 0x08);

struct S659170 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S659170();
};
DECOMP_OFFSET_ASSERT(S659170, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S659170, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S659170, m_cap, 0x08);

struct S6591a0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S6591a0();
};
DECOMP_OFFSET_ASSERT(S6591a0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S6591a0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S6591a0, m_cap, 0x08);

struct S6591d0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S6591d0();
};
DECOMP_OFFSET_ASSERT(S6591d0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S6591d0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S6591d0, m_cap, 0x08);

struct S65a340 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S65a340();
};
DECOMP_OFFSET_ASSERT(S65a340, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65a340, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S65a340, m_cap, 0x08);

struct S65a360 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S65a360();
};
DECOMP_OFFSET_ASSERT(S65a360, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65a360, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S65a360, m_cap, 0x08);

struct S65a380 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S65a380();
};
DECOMP_OFFSET_ASSERT(S65a380, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65a380, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S65a380, m_cap, 0x08);

struct S65a3a0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S65a3a0();
};
DECOMP_OFFSET_ASSERT(S65a3a0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65a3a0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S65a3a0, m_cap, 0x08);

struct S65a3c0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S65a3c0();
};
DECOMP_OFFSET_ASSERT(S65a3c0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65a3c0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S65a3c0, m_cap, 0x08);

struct S65f8f0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S65f8f0();
};
DECOMP_OFFSET_ASSERT(S65f8f0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65f8f0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S65f8f0, m_cap, 0x08);

struct S65f940 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S65f940();
};
DECOMP_OFFSET_ASSERT(S65f940, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65f940, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S65f940, m_cap, 0x08);

struct S65f9f0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S65f9f0();
};
DECOMP_OFFSET_ASSERT(S65f9f0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65f9f0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S65f9f0, m_cap, 0x08);

struct S65fa50 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S65fa50();
};
DECOMP_OFFSET_ASSERT(S65fa50, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65fa50, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S65fa50, m_cap, 0x08);

struct S65fd10 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S65fd10();
};
DECOMP_OFFSET_ASSERT(S65fd10, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65fd10, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S65fd10, m_cap, 0x08);

struct S65fd70 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S65fd70();
};
DECOMP_OFFSET_ASSERT(S65fd70, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65fd70, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S65fd70, m_cap, 0x08);

struct S64fdb0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S64fdb0();
};
DECOMP_OFFSET_ASSERT(S64fdb0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64fdb0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S64fdb0, m_cap, 0x08);

struct S652b30 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S652b30();
};
DECOMP_OFFSET_ASSERT(S652b30, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S652b30, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S652b30, m_cap, 0x08);

struct S652fc0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S652fc0();
};
DECOMP_OFFSET_ASSERT(S652fc0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S652fc0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S652fc0, m_cap, 0x08);

struct S646890 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S646890, m_cap, 0x08);

struct S6468e0 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S6468e0, m_cap, 0x08);

struct S646960 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S646960, m_cap, 0x08);

struct S646a70 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S646a70, m_cap, 0x08);

struct S64a210 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S64a210, m_cap, 0x08);

struct S64bbd0 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S64bbd0, m_cap, 0x08);

struct S64fae0 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S64fae0, m_cap, 0x08);

struct S651a20 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S651a20, m_cap, 0x08);

struct S6527d0 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S6527d0, m_cap, 0x08);

struct S652d80 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S652d80, m_cap, 0x08);

struct S659260 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S659260, m_cap, 0x08);

struct S659280 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S659280, m_cap, 0x08);

struct S6592a0 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S6592a0, m_cap, 0x08);

struct S659360 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S659360, m_cap, 0x08);

struct S659390 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S659390, m_cap, 0x08);

struct S65faa0 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S65faa0, m_cap, 0x08);

struct S65fc30 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S65fc30, m_cap, 0x08);

struct S65fdb0 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S65fdb0, m_cap, 0x08);

struct S65fe60 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S65fe60, m_cap, 0x08);

struct S65fff0 {
    u8  m_pad00[0x08];
    int m_cap;      // +0x08
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(S65fff0, m_cap, 0x08);

struct S646a10 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(S646a10, m_count, 0x04);

struct S646a40 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(S646a40, m_count, 0x04);

struct S646780 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    int* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S646780, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S646780, m_count, 0x04);

struct S646840 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    int* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S646840, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S646840, m_count, 0x04);

struct S64baa0 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    int* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S64baa0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64baa0, m_count, 0x04);

struct S64fad0 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    int* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S64fad0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64fad0, m_count, 0x04);

struct S6519c0 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    int* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S6519c0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S6519c0, m_count, 0x04);

struct S652760 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    int* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S652760, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S652760, m_count, 0x04);

struct S65fa80 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    int* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S65fa80, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65fa80, m_count, 0x04);

struct S65fd40 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    int* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S65fd40, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65fd40, m_count, 0x04);

struct S6466a0 {
    double* m_first;    // +0x00
    int     m_count;    // +0x04
    double* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S6466a0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S6466a0, m_count, 0x04);

struct S6466b0 {
    double* m_first;    // +0x00
    int     m_count;    // +0x04
    double* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S6466b0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S6466b0, m_count, 0x04);

struct S65fd50 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    int* Back() const;
};
DECOMP_OFFSET_ASSERT(S65fd50, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65fd50, m_count, 0x04);

struct S6466c0 {
    double* m_first;    // +0x00
    int     m_count;    // +0x04
    double* Back() const;
};
DECOMP_OFFSET_ASSERT(S6466c0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S6466c0, m_count, 0x04);

struct S646e10 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(S646e10, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S646e10, m_count, 0x04);

struct S646e70 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(S646e70, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S646e70, m_count, 0x04);

struct S64b360 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(S64b360, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64b360, m_count, 0x04);

struct S64d050 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(S64d050, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64d050, m_count, 0x04);

struct S651ae0 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(S651ae0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S651ae0, m_count, 0x04);

struct S64bae0 {
    int m_value;    // +0x00
    void Set(int v);
};
DECOMP_OFFSET_ASSERT(S64bae0, m_value, 0x00);

struct S64bb10 {
    int m_value;    // +0x00
    void Set(int v);
};
DECOMP_OFFSET_ASSERT(S64bb10, m_value, 0x00);

struct S652ca0 {
    int m_value;    // +0x00
    void Set(int v);
};
DECOMP_OFFSET_ASSERT(S652ca0, m_value, 0x00);

struct S651160 {
    int m_value;    // +0x00
    S651160* Set(int v);
};
DECOMP_OFFSET_ASSERT(S651160, m_value, 0x00);

struct S651970 {
    int m_value;    // +0x00
    S651970* Set(int v);
};
DECOMP_OFFSET_ASSERT(S651970, m_value, 0x00);

struct S651980 {
    int m_value;    // +0x00
    S651980* Set(int v);
};
DECOMP_OFFSET_ASSERT(S651980, m_value, 0x00);

struct S6590a0 {
    int m_value;    // +0x00
    S6590a0* Set(int v);
};
DECOMP_OFFSET_ASSERT(S6590a0, m_value, 0x00);

struct S6593d0 {
    int m_value;    // +0x00
    S6593d0* Set(int v);
};
DECOMP_OFFSET_ASSERT(S6593d0, m_value, 0x00);

struct S65fb70 {
    int m_value;    // +0x00
    S65fb70* Set(int v);
};
DECOMP_OFFSET_ASSERT(S65fb70, m_value, 0x00);

struct S65fbb0 {
    int m_value;    // +0x00
    S65fbb0* Set(int v);
};
DECOMP_OFFSET_ASSERT(S65fbb0, m_value, 0x00);

struct S65fbc0 {
    int m_value;    // +0x00
    S65fbc0* Set(int v);
};
DECOMP_OFFSET_ASSERT(S65fbc0, m_value, 0x00);

struct S65fbd0 {
    int m_value;    // +0x00
    S65fbd0* Set(int v);
};
DECOMP_OFFSET_ASSERT(S65fbd0, m_value, 0x00);

struct S65fbe0 {
    int m_value;    // +0x00
    S65fbe0* Set(int v);
};
DECOMP_OFFSET_ASSERT(S65fbe0, m_value, 0x00);

struct S65fbf0 {
    int m_value;    // +0x00
    S65fbf0* Set(int v);
};
DECOMP_OFFSET_ASSERT(S65fbf0, m_value, 0x00);

struct S65fc00 {
    int m_value;    // +0x00
    S65fc00* Set(int v);
};
DECOMP_OFFSET_ASSERT(S65fc00, m_value, 0x00);

struct S65fc10 {
    int m_value;    // +0x00
    S65fc10* Set(int v);
};
DECOMP_OFFSET_ASSERT(S65fc10, m_value, 0x00);

struct S65f790 {
    int m_value;    // +0x00
    S65f790* Set(int v);
};
DECOMP_OFFSET_ASSERT(S65f790, m_value, 0x00);

struct S65ffb0 {
    int m_value;    // +0x00
    S65ffb0* Set(int v);
};
DECOMP_OFFSET_ASSERT(S65ffb0, m_value, 0x00);

struct S65f7c0 {
    int m_value;    // +0x00
    S65f7c0* Reset();
};
DECOMP_OFFSET_ASSERT(S65f7c0, m_value, 0x00);

struct S65f7d0 {
    int m_value;    // +0x00
    S65f7d0* Reset();
};
DECOMP_OFFSET_ASSERT(S65f7d0, m_value, 0x00);

struct S65f7e0 {
    int m_value;    // +0x00
    S65f7e0* Reset();
};
DECOMP_OFFSET_ASSERT(S65f7e0, m_value, 0x00);

struct S65f7f0 {
    int m_value;    // +0x00
    S65f7f0* Reset();
};
DECOMP_OFFSET_ASSERT(S65f7f0, m_value, 0x00);

struct S65f800 {
    int m_value;    // +0x00
    S65f800* Reset();
};
DECOMP_OFFSET_ASSERT(S65f800, m_value, 0x00);

struct S65f810 {
    int m_value;    // +0x00
    S65f810* Reset();
};
DECOMP_OFFSET_ASSERT(S65f810, m_value, 0x00);

struct S65f820 {
    int m_value;    // +0x00
    S65f820* Reset();
};
DECOMP_OFFSET_ASSERT(S65f820, m_value, 0x00);

struct S65f6d0 {
    int m_a;    // +0x00
    int m_b;    // +0x04
    S65f6d0();
};
DECOMP_OFFSET_ASSERT(S65f6d0, m_a, 0x00);
DECOMP_OFFSET_ASSERT(S65f6d0, m_b, 0x04);

struct S652e30 {
    E8* m_first;    // +0x00
    int m_count;    // +0x04
    int GetA(int index) const;
};
DECOMP_OFFSET_ASSERT(S652e30, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S652e30, m_count, 0x04);

struct S652e40 {
    E8* m_first;    // +0x00
    int m_count;    // +0x04
    int GetB(int index) const;
};
DECOMP_OFFSET_ASSERT(S652e40, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S652e40, m_count, 0x04);

struct S64dbf0 {
    E8* m_first;    // +0x00
    int m_count;    // +0x04
    int GetB(int index) const;
};
DECOMP_OFFSET_ASSERT(S64dbf0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64dbf0, m_count, 0x04);

struct S64d860 {
    u8  m_pad00[0x08];
    int m_limit;    // +0x08
    bool* Check(bool* out, int v) const;
};
DECOMP_OFFSET_ASSERT(S64d860, m_limit, 0x08);

struct S64dc00 {
    u8  m_pad00[0x08];
    int m_limit;    // +0x08
    bool* Check(bool* out, int v) const;
};
DECOMP_OFFSET_ASSERT(S64dc00, m_limit, 0x08);

struct S652e50 {
    u8  m_pad00[0x08];
    int m_limit;    // +0x08
    bool* Check(bool* out, int v) const;
};
DECOMP_OFFSET_ASSERT(S652e50, m_limit, 0x08);

struct S650680 {
    int m_array[1]; // +0x00
    int* At(int index);
};
DECOMP_OFFSET_ASSERT(S650680, m_array, 0x00);

struct S650690 {
    int m_v0;   // +0x00
    int m_v1;   // +0x04
    int m_v2;   // +0x08
    int m_v3;   // +0x0C
    S650690* CopyFrom(const int* src);
};
DECOMP_OFFSET_ASSERT(S650690, m_v0, 0x00);
DECOMP_OFFSET_ASSERT(S650690, m_v1, 0x04);
DECOMP_OFFSET_ASSERT(S650690, m_v2, 0x08);
DECOMP_OFFSET_ASSERT(S650690, m_v3, 0x0C);

struct S6506e0 {
    u8  m_pad00[0x60];
    int m_v0;   // +0x60
    int m_v1;   // +0x64
    int m_v2;   // +0x68
    int m_v3;   // +0x6c
    void Get(int* out) const;
};
DECOMP_OFFSET_ASSERT(S6506e0, m_v0, 0x60);
DECOMP_OFFSET_ASSERT(S6506e0, m_v1, 0x64);
DECOMP_OFFSET_ASSERT(S6506e0, m_v2, 0x68);
DECOMP_OFFSET_ASSERT(S6506e0, m_v3, 0x6c);

struct S651150 {
    float m_x;  // +0x00
    float m_y;  // +0x04
    float m_z;  // +0x08
    void Set(float v);
};
DECOMP_OFFSET_ASSERT(S651150, m_x, 0x00);
DECOMP_OFFSET_ASSERT(S651150, m_y, 0x04);
DECOMP_OFFSET_ASSERT(S651150, m_z, 0x08);

struct S651320 {
    int   m_a;  // +0x00
    int   m_b;  // +0x04
    int   m_c;  // +0x08
    float m_w;  // +0x0C
    S651320* Set(const int* src, float w);
};
DECOMP_OFFSET_ASSERT(S651320, m_a, 0x00);
DECOMP_OFFSET_ASSERT(S651320, m_b, 0x04);
DECOMP_OFFSET_ASSERT(S651320, m_c, 0x08);
DECOMP_OFFSET_ASSERT(S651320, m_w, 0x0C);

struct S652820 {
    int m_a;    // +0x00
    int m_b;    // +0x04
    int m_c;    // +0x08
    void Set(int a, int b, int c);
};
DECOMP_OFFSET_ASSERT(S652820, m_a, 0x00);
DECOMP_OFFSET_ASSERT(S652820, m_b, 0x04);
DECOMP_OFFSET_ASSERT(S652820, m_c, 0x08);

struct S652870 {
    int m_a;    // +0x00
    int m_b;    // +0x04
    int m_c;    // +0x08
    void Set(int a, int b, int c);
};
DECOMP_OFFSET_ASSERT(S652870, m_a, 0x00);
DECOMP_OFFSET_ASSERT(S652870, m_b, 0x04);
DECOMP_OFFSET_ASSERT(S652870, m_c, 0x08);

struct S65fdc0 {
    int m_a;    // +0x00
    int m_b;    // +0x04
    int m_c;    // +0x08
    void Set(int a, int b, int c);
};
DECOMP_OFFSET_ASSERT(S65fdc0, m_a, 0x00);
DECOMP_OFFSET_ASSERT(S65fdc0, m_b, 0x04);
DECOMP_OFFSET_ASSERT(S65fdc0, m_c, 0x08);

struct S65f730 {
    int m_value;    // +0x00
    void Or(const int* a, const int* b);
};
DECOMP_OFFSET_ASSERT(S65f730, m_value, 0x00);

struct S65f830 {
    float m_v[4];   // +0x00
    void Add(const float* a, const float* b);
};
DECOMP_OFFSET_ASSERT(S65f830, m_v, 0x00);

struct S65f6f0 {
    E12 m_entries[18];
    E12* Get(int kind);
};

struct S65f710 {
    E12 m_entries[18];
    E12* Get(int kind);
};

struct S65fb80 {
    int m_a;    // +0x00
    int m_b;    // +0x04
    S65fb80(int a, int b);
};
DECOMP_OFFSET_ASSERT(S65fb80, m_a, 0x00);
DECOMP_OFFSET_ASSERT(S65fb80, m_b, 0x04);

struct S6466e0 {
    int* m_first;    // +0x00
    int m_count;    // +0x04
    int* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S6466e0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S6466e0, m_count, 0x04);

struct S6590f0 {
    E8* m_first;    // +0x00
    int m_count;    // +0x04
    E8* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S6590f0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S6590f0, m_count, 0x04);

struct S65f970 {
    E8* m_first;    // +0x00
    int m_count;    // +0x04
    E8* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S65f970, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65f970, m_count, 0x04);

struct S65f980 {
    E8* m_first;    // +0x00
    int m_count;    // +0x04
    E8* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S65f980, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65f980, m_count, 0x04);

struct S65fa20 {
    E8* m_first;    // +0x00
    int m_count;    // +0x04
    E8* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S65fa20, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65fa20, m_count, 0x04);

struct S6527b0 {
    E8* m_first;    // +0x00
    int m_count;    // +0x04
    E8* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S6527b0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S6527b0, m_count, 0x04);

struct S64a1e0 {
    E12* m_first;    // +0x00
    int m_count;    // +0x04
    E12* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S64a1e0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64a1e0, m_count, 0x04);

struct S64b280 {
    E12* m_first;    // +0x00
    int m_count;    // +0x04
    E12* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S64b280, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64b280, m_count, 0x04);

struct S652770 {
    E12* m_first;    // +0x00
    int m_count;    // +0x04
    E12* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S652770, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S652770, m_count, 0x04);

struct S659210 {
    E24* m_first;    // +0x00
    int m_count;    // +0x04
    E24* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S659210, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S659210, m_count, 0x04);

struct S64fa80 {
    E16* m_first;    // +0x00
    int m_count;    // +0x04
    E16* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S64fa80, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64fa80, m_count, 0x04);

struct S64fa90 {
    E16* m_first;    // +0x00
    int m_count;    // +0x04
    E16* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S64fa90, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64fa90, m_count, 0x04);

struct S659140 {
    E16* m_first;    // +0x00
    int m_count;    // +0x04
    E16* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S659140, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S659140, m_count, 0x04);

struct S659150 {
    E16* m_first;    // +0x00
    int m_count;    // +0x04
    E16* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S659150, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S659150, m_count, 0x04);

struct S65fc20 {
    E32* m_first;    // +0x00
    int m_count;    // +0x04
    E32* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S65fc20, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65fc20, m_count, 0x04);

struct S65fda0 {
    E64* m_first;    // +0x00
    int m_count;    // +0x04
    E64* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S65fda0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S65fda0, m_count, 0x04);

struct S64d090 {
    E64* m_first;    // +0x00
    int m_count;    // +0x04
    E64* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S64d090, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64d090, m_count, 0x04);

struct S64d0b0 {
    E48* m_first;    // +0x00
    int m_count;    // +0x04
    E48* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S64d0b0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64d0b0, m_count, 0x04);

struct S651990 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S651990();
};
DECOMP_OFFSET_ASSERT(S651990, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S651990, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S651990, m_cap, 0x08);

struct S651ac0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S651ac0();
};
DECOMP_OFFSET_ASSERT(S651ac0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S651ac0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S651ac0, m_cap, 0x08);

struct S64b670 {
    int* m_first;       // +0x00
    int  m_last;        // +0x04
    int  m_cap;         // +0x08
    int  m_buf[1];      // +0x0c (inline storage)
    S64b670(int n);
};
DECOMP_OFFSET_ASSERT(S64b670, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64b670, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S64b670, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(S64b670, m_buf, 0x0c);

struct S655e80 {
    int* m_first;       // +0x00
    int  m_last;        // +0x04
    int  m_cap;         // +0x08
    u8   m_pad0c[0x04]; // +0x0C
    int  m_buf[1];      // +0x10 (inline storage)
    S655e80(int n);
};
DECOMP_OFFSET_ASSERT(S655e80, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S655e80, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S655e80, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(S655e80, m_buf, 0x10);

struct S64d710 {
    int* m_first;       // +0x00
    int  m_last;        // +0x04
    int  m_cap;         // +0x08
    int  m_buf[1];      // +0x0c (inline storage)
    S64d710(int n);
};
DECOMP_OFFSET_ASSERT(S64d710, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64d710, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S64d710, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(S64d710, m_buf, 0x0c);

struct S64d730 {
    int* m_first;       // +0x00
    int  m_last;        // +0x04
    int  m_cap;         // +0x08
    int  m_buf[1];      // +0x0c (inline storage)
    S64d730(int n);
};
DECOMP_OFFSET_ASSERT(S64d730, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64d730, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S64d730, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(S64d730, m_buf, 0x0c);

struct S65ffc0 {
    u8  m_pad00[0x80];
    int m_value;    // +0x80
    S65ffc0* Reset();
};
DECOMP_OFFSET_ASSERT(S65ffc0, m_value, 0x80);

struct S65f760 {
    int m_value;    // +0x00
    S65f760* Init();
};
DECOMP_OFFSET_ASSERT(S65f760, m_value, 0x00);

struct S653f60 {
    bool m_a;   // +0x00
    bool m_b;   // +0x01
    bool m_c;   // +0x02
    S653f60();
};
DECOMP_OFFSET_ASSERT(S653f60, m_a, 0x00);
DECOMP_OFFSET_ASSERT(S653f60, m_b, 0x01);
DECOMP_OFFSET_ASSERT(S653f60, m_c, 0x02);

struct S6519e0 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    int Find(const int* value, int start, int end) const;
};
DECOMP_OFFSET_ASSERT(S6519e0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S6519e0, m_count, 0x04);

struct S64d070 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    void PushBack(const int* v);
};
DECOMP_OFFSET_ASSERT(S64d070, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64d070, m_count, 0x04);

struct S64fc20 {
    E16* m_first;   // +0x00
    int GetWord2(int index) const;
};
DECOMP_OFFSET_ASSERT(S64fc20, m_first, 0x00);

struct S64fc30 {
    E16* m_first;   // +0x00
    void SetWord2(int index, int v);
};
DECOMP_OFFSET_ASSERT(S64fc30, m_first, 0x00);

struct S651d30 {
    u8  m_pad00[0x04];
    int m_count;    // +0x04
    bool* IsNonEmpty(bool* out) const;
};
DECOMP_OFFSET_ASSERT(S651d30, m_count, 0x04);

struct S646730 {
    E12* m_first;    // +0x00
    int m_count;    // +0x04
    E12* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S646730, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S646730, m_count, 0x04);

struct S659200 {
    E8* m_first;    // +0x00
    int m_count;    // +0x04
    E8* At(int index) const;
};
DECOMP_OFFSET_ASSERT(S659200, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S659200, m_count, 0x04);

struct S6467a0 {
    int* m_first;   // +0x00
    int  m_count;   // +0x04
    int Find(const int* value, int start, int end) const;
};
DECOMP_OFFSET_ASSERT(S6467a0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S6467a0, m_count, 0x04);

struct S64bb60 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S64bb60(int* first, int* last, int cap);
};
DECOMP_OFFSET_ASSERT(S64bb60, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64bb60, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S64bb60, m_cap, 0x08);

struct S64d0d0 {
    int* m_first;   // +0x00
    int* m_last;    // +0x04
    int  m_cap;     // +0x08
    S64d0d0(int* first, int* last, int cap);
};
DECOMP_OFFSET_ASSERT(S64d0d0, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64d0d0, m_last, 0x04);
DECOMP_OFFSET_ASSERT(S64d0d0, m_cap, 0x08);

struct S654ea0 {
    int m_a;    // +0x00
    int m_b;    // +0x04
    int m_c;    // +0x08
    int m_d;    // +0x0C
    void Set(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(S654ea0, m_a, 0x00);
DECOMP_OFFSET_ASSERT(S654ea0, m_b, 0x04);
DECOMP_OFFSET_ASSERT(S654ea0, m_c, 0x08);
DECOMP_OFFSET_ASSERT(S654ea0, m_d, 0x0C);

struct S654f40 {
    u8  m_pad00[0x60];
    int m_v0;   // +0x60
    int m_v1;   // +0x64
    int m_v2;   // +0x68
    int m_v3;   // +0x6c
    int* Get(int* out) const;
};
DECOMP_OFFSET_ASSERT(S654f40, m_v0, 0x60);
DECOMP_OFFSET_ASSERT(S654f40, m_v1, 0x64);
DECOMP_OFFSET_ASSERT(S654f40, m_v2, 0x68);
DECOMP_OFFSET_ASSERT(S654f40, m_v3, 0x6c);

struct S654f60 {
    u8  m_pad00[0x70];
    int m_v0;   // +0x70
    int m_v1;   // +0x74
    int m_v2;   // +0x78
    int m_v3;   // +0x7c
    int* Get(int* out) const;
};
DECOMP_OFFSET_ASSERT(S654f60, m_v0, 0x70);
DECOMP_OFFSET_ASSERT(S654f60, m_v1, 0x74);
DECOMP_OFFSET_ASSERT(S654f60, m_v2, 0x78);
DECOMP_OFFSET_ASSERT(S654f60, m_v3, 0x7c);

struct S654fc0 {
    u8  m_pad00[0x80];
    int m_v0;   // +0x80
    int m_v1;   // +0x84
    int m_v2;   // +0x88
    int m_v3;   // +0x8c
    int* Get(int* out) const;
};
DECOMP_OFFSET_ASSERT(S654fc0, m_v0, 0x80);
DECOMP_OFFSET_ASSERT(S654fc0, m_v1, 0x84);
DECOMP_OFFSET_ASSERT(S654fc0, m_v2, 0x88);
DECOMP_OFFSET_ASSERT(S654fc0, m_v3, 0x8c);

struct S655640 {
    u8  m_pad00[0x60];
    int m_v0;   // +0x60
    int m_v1;   // +0x64
    int m_v2;   // +0x68
    int m_v3;   // +0x6c
    int* Get(int* out) const;
};
DECOMP_OFFSET_ASSERT(S655640, m_v0, 0x60);
DECOMP_OFFSET_ASSERT(S655640, m_v1, 0x64);
DECOMP_OFFSET_ASSERT(S655640, m_v2, 0x68);
DECOMP_OFFSET_ASSERT(S655640, m_v3, 0x6c);

struct S655660 {
    u8  m_pad00[0x70];
    int m_v0;   // +0x70
    int m_v1;   // +0x74
    int m_v2;   // +0x78
    int m_v3;   // +0x7c
    int* Get(int* out) const;
};
DECOMP_OFFSET_ASSERT(S655660, m_v0, 0x70);
DECOMP_OFFSET_ASSERT(S655660, m_v1, 0x74);
DECOMP_OFFSET_ASSERT(S655660, m_v2, 0x78);
DECOMP_OFFSET_ASSERT(S655660, m_v3, 0x7c);

struct S655ec0 {
    u8  m_pad00[0x60];
    int m_v0;   // +0x60
    int m_v1;   // +0x64
    int m_v2;   // +0x68
    int m_v3;   // +0x6C
    int m_v4;   // +0x70
    int m_v5;   // +0x74
    int m_v6;   // +0x78
    int m_v7;   // +0x7C
    void Set(const int* a, const int* b);
};

struct S65f7a0 {
    int m_i0;   // +0x00
    int m_i1;   // +0x04
    int m_i2;   // +0x08
    int m_i3;   // +0x0C
    float* Get(float* out) const;
};
DECOMP_OFFSET_ASSERT(S65f7a0, m_i0, 0x00);
DECOMP_OFFSET_ASSERT(S65f7a0, m_i1, 0x04);
DECOMP_OFFSET_ASSERT(S65f7a0, m_i2, 0x08);
DECOMP_OFFSET_ASSERT(S65f7a0, m_i3, 0x0C);

struct S65fb10 {
    int m_v[8]; // +0x00
    S65fb10* CopyFrom(const int* src);
};

struct S65ff40 {
    int m_v[8]; // +0x00
    S65ff40* CopyFrom(const int* src);
};

struct FreeNode48 {
    int m_next;     // +0x00
    int m_pad[11];  // +0x04
};
DECOMP_OFFSET_ASSERT(FreeNode48, m_next, 0x00);

struct S65fb50 {
    FreeNode48 m_entries[16];  // +0x000
    int m_index;        // +0x300
    int Pop();
};
DECOMP_OFFSET_ASSERT(S65fb50, m_entries, 0x000);
DECOMP_OFFSET_ASSERT(S65fb50, m_index, 0x300);

struct S65aa40 {
    S644660 m_a;    // +0x00
    S644660 m_b;    // +0x0C
    S644660 m_c;    // +0x18
    S644660 m_d;    // +0x24
    int    m_tail;  // +0x30
    S65aa40();
};
DECOMP_OFFSET_ASSERT(S65aa40, m_a, 0x00);
DECOMP_OFFSET_ASSERT(S65aa40, m_b, 0x0C);
DECOMP_OFFSET_ASSERT(S65aa40, m_c, 0x18);
DECOMP_OFFSET_ASSERT(S65aa40, m_d, 0x24);
DECOMP_OFFSET_ASSERT(S65aa40, m_tail, 0x30);

struct S64fc70 {
    E16* m_first;   // +0x00
    int  m_count;   // +0x04
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(S64fc70, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S64fc70, m_count, 0x04);

// ---------------------------------------------------------------------------
// Objects whose first word (or a subobject word) is a vtable pointer.
// The vtable addresses are pinned with explicit RELOC lines in the source.
// ---------------------------------------------------------------------------
struct S64aa70 {
    void* m_vtbl;   // +0x00
    bool  m_flag;   // +0x04
    S64aa70(bool flag);
};
DECOMP_OFFSET_ASSERT(S64aa70, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(S64aa70, m_flag, 0x04);

struct S64ab50 {
    void* m_vtbl;   // +0x00
    S64ab50();
};
DECOMP_OFFSET_ASSERT(S64ab50, m_vtbl, 0x00);

struct S64dfd0 {
    void* m_vtbl;   // +0x00
    S64dfd0();
};
DECOMP_OFFSET_ASSERT(S64dfd0, m_vtbl, 0x00);

struct S6515b0 {
    void* m_vtbl0;  // +0x00
    u8    m_pad04[0x04];
    void* m_vtbl8;  // +0x08
    void Init();
};
DECOMP_OFFSET_ASSERT(S6515b0, m_vtbl0, 0x00);
DECOMP_OFFSET_ASSERT(S6515b0, m_vtbl8, 0x08);

struct S654240 {
    void* m_vtbl;   // +0x00
    u8    m_pad04[0x02];
    u16   m_w6;     // +0x06
    S654240();
};
DECOMP_OFFSET_ASSERT(S654240, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(S654240, m_w6, 0x06);

struct S654320 {
    void* m_vtbl;   // +0x00
    u8    m_pad04[0x02];
    u16   m_w6;     // +0x06
    S654320();
};
DECOMP_OFFSET_ASSERT(S654320, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(S654320, m_w6, 0x06);

} // namespace exe_s
