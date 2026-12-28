#pragma once

#include <limits.h>

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x005a0000..0x005bffff clean ABI leaves (unit exe/exe_n).
//
// This range is a fresh frontier past the Wave 10-11 exe units (0x0040..
// 0x0057). It is dominated by tiny accessors and ICF-identical copies of the
// same few shapes; each copy is modelled as its own class/method so every VA
// keeps one owner and one symbol. Whole-program (/GL + /LTCG) helpers with
// custom register inputs are not annotated here; see the blockers note in
// exe_n.cpp.
// ---------------------------------------------------------------------------

namespace exe_n {

// ---------------------------------------------------------------------------
// 3 x s32 records whose default constructor stores (0, 0, INT_MIN).
// 30 ICF-identical copies in this range.
// ---------------------------------------------------------------------------
struct TriA {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriA();
};
DECOMP_OFFSET_ASSERT(TriA, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriA, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriA, m_c, 0x08);

struct TriB {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriB();
};
DECOMP_OFFSET_ASSERT(TriB, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriB, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriB, m_c, 0x08);

struct TriC {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriC();
};
DECOMP_OFFSET_ASSERT(TriC, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriC, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriC, m_c, 0x08);

struct TriD {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriD();
};
DECOMP_OFFSET_ASSERT(TriD, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriD, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriD, m_c, 0x08);

struct TriE {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriE();
};
DECOMP_OFFSET_ASSERT(TriE, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriE, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriE, m_c, 0x08);

struct TriF {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriF();
};
DECOMP_OFFSET_ASSERT(TriF, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriF, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriF, m_c, 0x08);

struct TriG {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriG();
};
DECOMP_OFFSET_ASSERT(TriG, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriG, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriG, m_c, 0x08);

struct TriH {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriH();
};
DECOMP_OFFSET_ASSERT(TriH, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriH, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriH, m_c, 0x08);

struct TriI {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriI();
};
DECOMP_OFFSET_ASSERT(TriI, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriI, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriI, m_c, 0x08);

struct TriJ {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriJ();
};
DECOMP_OFFSET_ASSERT(TriJ, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriJ, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriJ, m_c, 0x08);

struct TriK {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriK();
};
DECOMP_OFFSET_ASSERT(TriK, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriK, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriK, m_c, 0x08);

struct TriL {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriL();
};
DECOMP_OFFSET_ASSERT(TriL, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriL, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriL, m_c, 0x08);

struct TriM {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriM();
};
DECOMP_OFFSET_ASSERT(TriM, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriM, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriM, m_c, 0x08);

struct TriN {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriN();
};
DECOMP_OFFSET_ASSERT(TriN, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriN, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriN, m_c, 0x08);

struct TriO {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriO();
};
DECOMP_OFFSET_ASSERT(TriO, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriO, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriO, m_c, 0x08);

struct TriP {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriP();
};
DECOMP_OFFSET_ASSERT(TriP, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriP, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriP, m_c, 0x08);

struct TriQ {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriQ();
};
DECOMP_OFFSET_ASSERT(TriQ, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriQ, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriQ, m_c, 0x08);

struct TriR {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriR();
};
DECOMP_OFFSET_ASSERT(TriR, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriR, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriR, m_c, 0x08);

struct TriS {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriS();
};
DECOMP_OFFSET_ASSERT(TriS, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriS, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriS, m_c, 0x08);

struct TriT {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriT();
};
DECOMP_OFFSET_ASSERT(TriT, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriT, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriT, m_c, 0x08);

struct TriU {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriU();
};
DECOMP_OFFSET_ASSERT(TriU, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriU, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriU, m_c, 0x08);

struct TriV {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriV();
};
DECOMP_OFFSET_ASSERT(TriV, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriV, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriV, m_c, 0x08);

struct TriW {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriW();
};
DECOMP_OFFSET_ASSERT(TriW, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriW, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriW, m_c, 0x08);

struct TriX {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriX();
};
DECOMP_OFFSET_ASSERT(TriX, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriX, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriX, m_c, 0x08);

struct TriY {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriY();
};
DECOMP_OFFSET_ASSERT(TriY, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriY, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriY, m_c, 0x08);

struct TriZ {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriZ();
};
DECOMP_OFFSET_ASSERT(TriZ, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriZ, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriZ, m_c, 0x08);

struct TriAA {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriAA();
};
DECOMP_OFFSET_ASSERT(TriAA, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriAA, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriAA, m_c, 0x08);

struct TriAB {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriAB();
};
DECOMP_OFFSET_ASSERT(TriAB, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriAB, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriAB, m_c, 0x08);

struct TriAC {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriAC();
};
DECOMP_OFFSET_ASSERT(TriAC, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriAC, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriAC, m_c, 0x08);

struct TriAD {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    TriAD();
};
DECOMP_OFFSET_ASSERT(TriAD, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriAD, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriAD, m_c, 0x08);


// ---------------------------------------------------------------------------
// Flag word at +0x08; Value() returns it with the top two bits cleared
// (0x3fffffff). 19 ICF-identical copies in this range.
// ---------------------------------------------------------------------------
struct MaskA {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskA, m_flags, 0x08);

struct MaskB {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskB, m_flags, 0x08);

struct MaskC {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskC, m_flags, 0x08);

struct MaskD {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskD, m_flags, 0x08);

struct MaskE {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskE, m_flags, 0x08);

struct MaskF {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskF, m_flags, 0x08);

struct MaskG {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskG, m_flags, 0x08);

struct MaskH {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskH, m_flags, 0x08);

struct MaskI {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskI, m_flags, 0x08);

struct MaskJ {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskJ, m_flags, 0x08);

struct MaskK {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskK, m_flags, 0x08);

struct MaskL {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskL, m_flags, 0x08);

struct MaskM {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskM, m_flags, 0x08);

struct MaskN {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskN, m_flags, 0x08);

struct MaskO {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskO, m_flags, 0x08);

struct MaskP {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskP, m_flags, 0x08);

struct MaskQ {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskQ, m_flags, 0x08);

struct MaskR {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskR, m_flags, 0x08);

struct MaskS {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_flags;       // +0x08
    int Value() const;
};
DECOMP_OFFSET_ASSERT(MaskS, m_flags, 0x08);


// ---------------------------------------------------------------------------
// 4-byte-element array base pointer at +0x00; At(i) = m_data + i.
// 14 ICF-identical copies in this range.
// ---------------------------------------------------------------------------
struct Vec4A {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec4A, m_data, 0x00);

struct Vec4B {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec4B, m_data, 0x00);

struct Vec4C {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec4C, m_data, 0x00);

struct Vec4D {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec4D, m_data, 0x00);

struct Vec4E {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec4E, m_data, 0x00);

struct Vec4F {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec4F, m_data, 0x00);

struct Vec4G {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec4G, m_data, 0x00);

struct Vec4H {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec4H, m_data, 0x00);

struct Vec4I {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec4I, m_data, 0x00);

struct Vec4J {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec4J, m_data, 0x00);

struct Vec4K {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec4K, m_data, 0x00);

struct Vec4L {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec4L, m_data, 0x00);

struct Vec4M {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec4M, m_data, 0x00);

struct Vec4N {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec4N, m_data, 0x00);


// ---------------------------------------------------------------------------
// Slot at +0x04 cleared to zero. 11 ICF-identical copies in this range.
// ---------------------------------------------------------------------------
struct Slot4A {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_value;       // +0x04
    void Reset();
    bool* IsZero(bool* out) const;
    bool NotZero() const;
};
DECOMP_OFFSET_ASSERT(Slot4A, m_value, 0x04);

struct Slot4B {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_value;       // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(Slot4B, m_value, 0x04);

struct Slot4C {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_value;       // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(Slot4C, m_value, 0x04);

struct Slot4D {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_value;       // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(Slot4D, m_value, 0x04);

struct Slot4E {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_value;       // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(Slot4E, m_value, 0x04);

struct Slot4F {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_value;       // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(Slot4F, m_value, 0x04);

struct Slot4G {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_value;       // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(Slot4G, m_value, 0x04);

struct Slot4H {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_value;       // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(Slot4H, m_value, 0x04);

struct Slot4I {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_value;       // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(Slot4I, m_value, 0x04);

struct Slot4J {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_value;       // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(Slot4J, m_value, 0x04);

struct Slot4K {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_value;       // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(Slot4K, m_value, 0x04);


// ---------------------------------------------------------------------------
// 3 x s32 records; constructor takes three values and stores the third
// with bit 31 forced on (0x80000000). 8 ICF-identical copies.
// ---------------------------------------------------------------------------
struct CTriA {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    CTriA(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(CTriA, m_a, 0x00);
DECOMP_OFFSET_ASSERT(CTriA, m_b, 0x04);
DECOMP_OFFSET_ASSERT(CTriA, m_c, 0x08);

struct CTriB {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    CTriB(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(CTriB, m_a, 0x00);
DECOMP_OFFSET_ASSERT(CTriB, m_b, 0x04);
DECOMP_OFFSET_ASSERT(CTriB, m_c, 0x08);

struct CTriC {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    CTriC(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(CTriC, m_a, 0x00);
DECOMP_OFFSET_ASSERT(CTriC, m_b, 0x04);
DECOMP_OFFSET_ASSERT(CTriC, m_c, 0x08);

struct CTriD {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    CTriD(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(CTriD, m_a, 0x00);
DECOMP_OFFSET_ASSERT(CTriD, m_b, 0x04);
DECOMP_OFFSET_ASSERT(CTriD, m_c, 0x08);

struct CTriE {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    CTriE(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(CTriE, m_a, 0x00);
DECOMP_OFFSET_ASSERT(CTriE, m_b, 0x04);
DECOMP_OFFSET_ASSERT(CTriE, m_c, 0x08);

struct CTriF {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    CTriF(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(CTriF, m_a, 0x00);
DECOMP_OFFSET_ASSERT(CTriF, m_b, 0x04);
DECOMP_OFFSET_ASSERT(CTriF, m_c, 0x08);

struct CTriG {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    CTriG(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(CTriG, m_a, 0x00);
DECOMP_OFFSET_ASSERT(CTriG, m_b, 0x04);
DECOMP_OFFSET_ASSERT(CTriG, m_c, 0x08);

struct CTriH {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    CTriH(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(CTriH, m_a, 0x00);
DECOMP_OFFSET_ASSERT(CTriH, m_b, 0x04);
DECOMP_OFFSET_ASSERT(CTriH, m_c, 0x08);


// ---------------------------------------------------------------------------
// Counter at +0x04 decremented by the argument. 7 ICF-identical copies.
// ---------------------------------------------------------------------------
struct CntA {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_count;       // +0x04
    void Sub(s32 n);
};
DECOMP_OFFSET_ASSERT(CntA, m_count, 0x04);

struct CntB {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_count;       // +0x04
    void Sub(s32 n);
};
DECOMP_OFFSET_ASSERT(CntB, m_count, 0x04);

struct CntC {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_count;       // +0x04
    void Sub(s32 n);
};
DECOMP_OFFSET_ASSERT(CntC, m_count, 0x04);

struct CntD {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_count;       // +0x04
    void Sub(s32 n);
};
DECOMP_OFFSET_ASSERT(CntD, m_count, 0x04);

struct CntE {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_count;       // +0x04
    void Sub(s32 n);
};
DECOMP_OFFSET_ASSERT(CntE, m_count, 0x04);

struct CntF {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_count;       // +0x04
    void Sub(s32 n);
};
DECOMP_OFFSET_ASSERT(CntF, m_count, 0x04);

struct CntG {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_count;       // +0x04
    void Sub(s32 n);
};
DECOMP_OFFSET_ASSERT(CntG, m_count, 0x04);


// ---------------------------------------------------------------------------
// m_x = v; return this; (fluent setter). 6 ICF-identical copies.
// ---------------------------------------------------------------------------
struct AsnA {
    s32 m_x;  // +0x00
    AsnA* Assign(s32 v);
};
DECOMP_OFFSET_ASSERT(AsnA, m_x, 0x00);

struct AsnB {
    s32 m_x;  // +0x00
    AsnB* Assign(s32 v);
};
DECOMP_OFFSET_ASSERT(AsnB, m_x, 0x00);

struct AsnC {
    s32 m_x;  // +0x00
    AsnC* Assign(s32 v);
};
DECOMP_OFFSET_ASSERT(AsnC, m_x, 0x00);

struct AsnD {
    s32 m_x;  // +0x00
    AsnD* Assign(s32 v);
};
DECOMP_OFFSET_ASSERT(AsnD, m_x, 0x00);

struct AsnE {
    s32 m_x;  // +0x00
    AsnE* Assign(s32 v);
};
DECOMP_OFFSET_ASSERT(AsnE, m_x, 0x00);

struct AsnF {
    s32 m_x;  // +0x00
    AsnF* Assign(s32 v);
};
DECOMP_OFFSET_ASSERT(AsnF, m_x, 0x00);


// ---------------------------------------------------------------------------
// Array base pointer at +0x00 and element count at +0x04; Back() returns
// &m_data[m_count - 1]. 4 ICF-identical copies.
// ---------------------------------------------------------------------------
struct BckA {
    s32* m_data;   // +0x00
    s32 m_count;   // +0x04
    s32* Back();
};
DECOMP_OFFSET_ASSERT(BckA, m_data, 0x00);
DECOMP_OFFSET_ASSERT(BckA, m_count, 0x04);

struct BckB {
    s32* m_data;   // +0x00
    s32 m_count;   // +0x04
    s32* Back();
};
DECOMP_OFFSET_ASSERT(BckB, m_data, 0x00);
DECOMP_OFFSET_ASSERT(BckB, m_count, 0x04);

struct BckC {
    s32* m_data;   // +0x00
    s32 m_count;   // +0x04
    s32* Back();
};
DECOMP_OFFSET_ASSERT(BckC, m_data, 0x00);
DECOMP_OFFSET_ASSERT(BckC, m_count, 0x04);

struct BckD {
    s32* m_data;   // +0x00
    s32 m_count;   // +0x04
    s32* Back();
};
DECOMP_OFFSET_ASSERT(BckD, m_data, 0x00);
DECOMP_OFFSET_ASSERT(BckD, m_count, 0x04);


// ---------------------------------------------------------------------------
// Base pointer at +0x00; At(i) = m_data + i * 3 (12-byte elements).
// 4 ICF-identical copies.
// ---------------------------------------------------------------------------
struct At12A {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(At12A, m_data, 0x00);

struct At12B {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(At12B, m_data, 0x00);

struct At12C {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(At12C, m_data, 0x00);

struct At12D {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(At12D, m_data, 0x00);


// ---------------------------------------------------------------------------
// Three s32 fields stored from three arguments. 4 ICF-identical copies.
// ---------------------------------------------------------------------------
struct Set3A {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    void Set(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(Set3A, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Set3A, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Set3A, m_c, 0x08);

struct Set3B {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    void Set(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(Set3B, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Set3B, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Set3B, m_c, 0x08);

struct Set3C {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    void Set(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(Set3C, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Set3C, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Set3C, m_c, 0x08);

struct Set3D {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    void Set(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(Set3D, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Set3D, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Set3D, m_c, 0x08);


// ---------------------------------------------------------------------------
// Value at +0x08 compared against the second argument; the first argument
// is an out pointer for the bool result (m_x <= v). 4 copies.
// ---------------------------------------------------------------------------
struct CmpA {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_value;      // +0x08
    bool* LessEq(bool* out, s32 v) const;
};
DECOMP_OFFSET_ASSERT(CmpA, m_value, 0x08);

struct CmpB {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_value;      // +0x08
    bool* LessEq(bool* out, s32 v) const;
};
DECOMP_OFFSET_ASSERT(CmpB, m_value, 0x08);

struct CmpC {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_value;      // +0x08
    bool* LessEq(bool* out, s32 v) const;
};
DECOMP_OFFSET_ASSERT(CmpC, m_value, 0x08);

struct CmpD {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_value;      // +0x08
    bool* LessEq(bool* out, s32 v) const;
};
DECOMP_OFFSET_ASSERT(CmpD, m_value, 0x08);


// ---------------------------------------------------------------------------
// 3 x s32 records whose default constructor stores (0, 0, -1).
// 4 ICF-identical copies.
// ---------------------------------------------------------------------------
struct NegA {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    NegA();
};
DECOMP_OFFSET_ASSERT(NegA, m_a, 0x00);
DECOMP_OFFSET_ASSERT(NegA, m_b, 0x04);
DECOMP_OFFSET_ASSERT(NegA, m_c, 0x08);

struct NegB {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    NegB();
};
DECOMP_OFFSET_ASSERT(NegB, m_a, 0x00);
DECOMP_OFFSET_ASSERT(NegB, m_b, 0x04);
DECOMP_OFFSET_ASSERT(NegB, m_c, 0x08);

struct NegC {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    NegC();
};
DECOMP_OFFSET_ASSERT(NegC, m_a, 0x00);
DECOMP_OFFSET_ASSERT(NegC, m_b, 0x04);
DECOMP_OFFSET_ASSERT(NegC, m_c, 0x08);

struct NegD {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    NegD();
};
DECOMP_OFFSET_ASSERT(NegD, m_a, 0x00);
DECOMP_OFFSET_ASSERT(NegD, m_b, 0x04);
DECOMP_OFFSET_ASSERT(NegD, m_c, 0x08);


// ---------------------------------------------------------------------------
// Base pointer at +0x00; At(i) = m_data + i * 2 (8-byte elements).
// 3 ICF-identical copies.
// ---------------------------------------------------------------------------
struct Vec8A {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec8A, m_data, 0x00);

struct Vec8B {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec8B, m_data, 0x00);

struct Vec8C {
    s32* m_data;  // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(Vec8C, m_data, 0x00);


// ---------------------------------------------------------------------------
// Value at +0x00 stored from the argument. 3 ICF-identical copies.
// ---------------------------------------------------------------------------
struct StoreA {
    s32 m_value;  // +0x00
    void Set(s32 v);
};
DECOMP_OFFSET_ASSERT(StoreA, m_value, 0x00);

struct StoreB {
    s32 m_value;  // +0x00
    void Set(s32 v);
};
DECOMP_OFFSET_ASSERT(StoreB, m_value, 0x00);

struct StoreC {
    s32 m_value;  // +0x00
    void Set(s32 v);
};
DECOMP_OFFSET_ASSERT(StoreC, m_value, 0x00);


// ---------------------------------------------------------------------------
// Free 2-argument integer add helpers. 3 ICF-identical copies.
// ---------------------------------------------------------------------------
int AddA(s32 a, s32 b);
int AddB(s32 a, s32 b);
int AddC(s32 a, s32 b);
// ---------------------------------------------------------------------------
// Vtable pointer at +0x00.
// ---------------------------------------------------------------------------
struct VtblA {
    u32* m_vtbl;  // +0x00
    VtblA();
};
DECOMP_OFFSET_ASSERT(VtblA, m_vtbl, 0x00);

// ---------------------------------------------------------------------------
// Bit-flag word at +0x0C. Each mutator returns this (fluent style).
// ---------------------------------------------------------------------------
struct BitFlags {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    u32 m_flags;       // +0x0C
    BitFlags* SetBit(int bit);
    BitFlags* ClearBit(int bit);
    bool TestBit(int bit) const;
};
DECOMP_OFFSET_ASSERT(BitFlags, m_flags, 0x0C);

// ---------------------------------------------------------------------------
// Tagged pointer: a 2-bit tag in the low bits of the word at +0x04 plus a
// pointer payload. Offsets are relative to the object itself.
// ---------------------------------------------------------------------------
struct TaggedPtr {
    u8 m_pad00[0x04];  // +0x00..+0x03
    u32 m_value;       // +0x04
    int Flag1() const;
    u8* Data();
    u8* End() const;
    u8* Offset(int i);
    u8* Base(int i);
};
DECOMP_OFFSET_ASSERT(TaggedPtr, m_value, 0x04);

// ---------------------------------------------------------------------------
// One s32 at +0x0C.
// ---------------------------------------------------------------------------
struct SlotC {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    s32 m_value;       // +0x0C
    void Set(s32 v);
};
DECOMP_OFFSET_ASSERT(SlotC, m_value, 0x0C);

// ---------------------------------------------------------------------------
// Wide record with five consecutive s32 fields at +0x28..+0x38.
// ---------------------------------------------------------------------------
struct WideSlots {
    u8 m_pad00[0x28];  // +0x00..+0x27
    s32 m_28;          // +0x28
    s32 m_2c;          // +0x2C
    s32 m_30;          // +0x30
    s32 m_34;          // +0x34
    s32 m_38;          // +0x38
    void Set28(s32 v);
    void Set2c(s32 v);
    void Set30(s32 v);
    void Set34(s32 v);
    void Set38(s32 v);
};
DECOMP_OFFSET_ASSERT(WideSlots, m_28, 0x28);
DECOMP_OFFSET_ASSERT(WideSlots, m_38, 0x38);

// ---------------------------------------------------------------------------
// Two zero-initialized words at +0x00/+0x04.
// ---------------------------------------------------------------------------
struct PairA {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    PairA();
};
DECOMP_OFFSET_ASSERT(PairA, m_a, 0x00);
DECOMP_OFFSET_ASSERT(PairA, m_b, 0x04);

struct PairB {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    PairB();
};
DECOMP_OFFSET_ASSERT(PairB, m_a, 0x00);
DECOMP_OFFSET_ASSERT(PairB, m_b, 0x04);

// ---------------------------------------------------------------------------
// Single word at +0x00, constructor-cleared (two ICF copies).
// ---------------------------------------------------------------------------
struct WordA {
    s32 m_value;  // +0x00
    WordA();
    bool* HasValue(bool* out) const;
};

struct WordAnd {
    s32 m_value;  // +0x00
    s32 And(s32 v) const;
};
DECOMP_OFFSET_ASSERT(WordAnd, m_value, 0x00);
DECOMP_OFFSET_ASSERT(WordA, m_value, 0x00);

struct WordB {
    s32 m_value;  // +0x00
    WordB();
};
DECOMP_OFFSET_ASSERT(WordB, m_value, 0x00);

// ---------------------------------------------------------------------------
// Six s32 fields initialized to -1.
// ---------------------------------------------------------------------------
struct SixNeg {
    s32 m_00;  // +0x00
    s32 m_04;  // +0x04
    s32 m_08;  // +0x08
    s32 m_0c;  // +0x0C
    s32 m_10;  // +0x10
    s32 m_14;  // +0x14
    SixNeg();
};
DECOMP_OFFSET_ASSERT(SixNeg, m_00, 0x00);
DECOMP_OFFSET_ASSERT(SixNeg, m_14, 0x14);

// ---------------------------------------------------------------------------
// Seven s32 fields: two (0, 0, INT_MIN) records followed by a zero.
// ---------------------------------------------------------------------------
struct TwoRanges {
    s32 m_a0;  // +0x00
    s32 m_a1;  // +0x04
    s32 m_a2;  // +0x08
    s32 m_b0;  // +0x0C
    s32 m_b1;  // +0x10
    s32 m_b2;  // +0x14
    s32 m_tail;  // +0x18
    TwoRanges();
};
DECOMP_OFFSET_ASSERT(TwoRanges, m_b0, 0x0C);
DECOMP_OFFSET_ASSERT(TwoRanges, m_tail, 0x18);

// ---------------------------------------------------------------------------
// Float fields at 0x00/0x10/0x14/0x20/0x24/0x28 with load/store accessors.
// ---------------------------------------------------------------------------
struct FloatLayout {
    float m_00;        // +0x00
    u8 m_pad04[0x0C];  // +0x04..+0x0F
    float m_10;        // +0x10
    float m_14;        // +0x14
    u8 m_pad18[0x08];  // +0x18..+0x1F
    float m_20;        // +0x20
    float m_24;        // +0x24
    float m_28;        // +0x28
    void Set00(const float* v);
    void Get00(float* out) const;
    void Get10(float* out) const;
    void Get14(float* out) const;
    void Get20(float* out) const;
    void Get24(float* out) const;
    void Get28(float* out) const;
};
DECOMP_OFFSET_ASSERT(FloatLayout, m_00, 0x00);
DECOMP_OFFSET_ASSERT(FloatLayout, m_10, 0x10);
DECOMP_OFFSET_ASSERT(FloatLayout, m_14, 0x14);
DECOMP_OFFSET_ASSERT(FloatLayout, m_20, 0x20);
DECOMP_OFFSET_ASSERT(FloatLayout, m_24, 0x24);
DECOMP_OFFSET_ASSERT(FloatLayout, m_28, 0x28);

struct FloatSlot {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    float m_value;     // +0x0C
    void Set(const float* v);
};
DECOMP_OFFSET_ASSERT(FloatSlot, m_value, 0x0C);

// ---------------------------------------------------------------------------
// 16-bit flag word at +0x08.
// ---------------------------------------------------------------------------
struct Flags16 {
    u8 m_pad00[0x08];  // +0x00..+0x07
    u16 m_flags;       // +0x08
    void SetFlag();
    void ClearFlag();
};
DECOMP_OFFSET_ASSERT(Flags16, m_flags, 0x08);

// ---------------------------------------------------------------------------
// Intrusive singly-linked list head at +0x00 with a count at +0x34.
// ---------------------------------------------------------------------------
struct ListNode {
    ListNode* m_next;  // +0x00
};
DECOMP_OFFSET_ASSERT(ListNode, m_next, 0x00);

struct ListHead {
    ListNode* m_head;  // +0x00
    u8 m_pad04[0x30];  // +0x04..+0x33
    s32 m_count;       // +0x34
    void Push(ListNode* node);
};
DECOMP_OFFSET_ASSERT(ListHead, m_head, 0x00);
DECOMP_OFFSET_ASSERT(ListHead, m_count, 0x34);

// ---------------------------------------------------------------------------
// 12-byte element and the array-with-count Back() accessor.
// ---------------------------------------------------------------------------
struct Elem12 {
    s32 m_values[3];  // +0x00..+0x0B
};

struct At12E {
    Elem12* m_data;  // +0x00
    s32 m_count;     // +0x04
    s32* Back();
};
DECOMP_OFFSET_ASSERT(At12E, m_count, 0x04);

// ---------------------------------------------------------------------------
// 0x2C bytes of float state; SwapPairs() exchanges three field pairs.
// ---------------------------------------------------------------------------
struct FloatState {
    float m_value[11];  // +0x00..+0x2B
    void SwapPairs();
};


// Element of the 16-byte vector blocks below.
struct Elem16 {
    s32 m_values[4];  // +0x00..+0x0F
};

// ---------------------------------------------------------------------------
// 16-byte-stride vector blocks.
// ---------------------------------------------------------------------------
struct At16A {
    u8* At(int index);
};

struct At16B {
    u8* At(int index);
};

struct Mat3 {
    Elem16 m[3];  // +0x00..+0x2F
    void Set(const Elem16* a, const Elem16* b, const Elem16* c);
};

struct Mat4 {
    Elem16 m[4];  // +0x00..+0x3F
    int* At(int i, int j);
    void Set(const Elem16* a, const Elem16* b, const Elem16* c, const Elem16* d);
};

// ---------------------------------------------------------------------------
// Constructor-shaped records whose stores cover consecutive s32 fields.
// ---------------------------------------------------------------------------
struct Ctor4A {
    s32 m_00;  // +0x00
    s32 m_04;  // +0x04
    s32 m_08;  // +0x08
    s32 m_0c;  // +0x0C
    Ctor4A(s32 a, s32 b, s32 c, s32 d);
};
DECOMP_OFFSET_ASSERT(Ctor4A, m_0c, 0x0C);

struct Ctor3A {
    s32 m_00;  // +0x00
    s32 m_04;  // +0x04
    s32 m_08;  // +0x08
    Ctor3A(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(Ctor3A, m_08, 0x08);

struct Ctor12A {
    s32 m_value[12];  // +0x00..+0x2F
    Ctor12A(s32 a0, s32 a1, s32 a2, s32, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8,
            s32 a9, s32 a10, s32 a11);
};

// 0x18-byte record initialized by a one-argument initializer that stores the
// argument at +0x0C first, then (0, 0, INT_MIN) and two -1 sentinels.
struct MixedInitA {
    s32 m_00;  // +0x00
    s32 m_04;  // +0x04
    s32 m_08;  // +0x08
    s32 m_0c;  // +0x0C
    s32 m_10;  // +0x10
    s32 m_14;  // +0x14
    MixedInitA* Init(s32 v);
};
DECOMP_OFFSET_ASSERT(MixedInitA, m_0c, 0x0C);
DECOMP_OFFSET_ASSERT(MixedInitA, m_14, 0x14);

// 0x1C-byte record whose constructor fills a dispatch table shape.
struct TableInitA {
    s32 m_00;   // +0x00
    s32 m_04;   // +0x04
    s32 m_08;   // +0x08
    s32 m_0c;   // +0x0C
    u8 m_10;    // +0x10
    s32 m_14;   // +0x14
    u8 m_18;    // +0x18
    u8 m_19;    // +0x19
    u8 m_1a;    // +0x1A
    u8 m_1b;    // +0x1B
    TableInitA();
};
DECOMP_OFFSET_ASSERT(TableInitA, m_10, 0x10);
DECOMP_OFFSET_ASSERT(TableInitA, m_14, 0x14);
DECOMP_OFFSET_ASSERT(TableInitA, m_18, 0x18);

// Embedded-buffer constructors: pointer to the inline buffer at +0x0C, the
// caller's size at +0x04 and a capacity/tag word at +0x08.
struct BufferCtorA {
    u8* m_ptr;       // +0x00
    s32 m_size;      // +0x04
    u32 m_cap;       // +0x08
    u8 m_inline[4];  // +0x0C..+0x0F (inline storage)
    BufferCtorA(s32 size);
};
DECOMP_OFFSET_ASSERT(BufferCtorA, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(BufferCtorA, m_size, 0x04);
DECOMP_OFFSET_ASSERT(BufferCtorA, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(BufferCtorA, m_inline, 0x0C);

struct BufferCtorB {
    u8* m_ptr;       // +0x00
    s32 m_size;      // +0x04
    u32 m_cap;       // +0x08
    u8 m_inline[4];  // +0x0C..+0x0F (inline storage)
    BufferCtorB(s32 size);
};
DECOMP_OFFSET_ASSERT(BufferCtorB, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(BufferCtorB, m_size, 0x04);
DECOMP_OFFSET_ASSERT(BufferCtorB, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(BufferCtorB, m_inline, 0x0C);

// ---------------------------------------------------------------------------
// More element tables.
// ---------------------------------------------------------------------------
struct Elem24 {
    s32 m_values[6];  // +0x00..+0x17
};

struct Elem36 {
    s32 m_values[9];  // +0x00..+0x23
};

struct Elem112 {
    s32 m_values[28];  // +0x00..+0x6F
};

struct At24A {
    u8 m_pad00[0x18];  // +0x00..+0x17
    Elem24* m_data;    // +0x18
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(At24A, m_data, 0x18);

struct At20A {
    u8 m_pad00[0x10];  // +0x00..+0x0F
    s32* m_data;       // +0x10
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(At20A, m_data, 0x10);

struct At36A {
    Elem36* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(At36A, m_data, 0x00);

struct At36B {
    Elem36* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(At36B, m_data, 0x00);

struct At112A {
    Elem112* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(At112A, m_data, 0x00);

struct At112B {
    Elem112* m_data;  // +0x00
    s32* At(int i);
};
DECOMP_OFFSET_ASSERT(At112B, m_data, 0x00);

// ---------------------------------------------------------------------------
// Byte buffer with a count at +0x04.
// ---------------------------------------------------------------------------
struct ByteBuf {
    u8* m_data;  // +0x00
    s32 m_count;  // +0x04
    u8* Alloc(s32 n);
    u8* Back();
    void Truncate();
};
DECOMP_OFFSET_ASSERT(ByteBuf, m_count, 0x04);

struct IntVecA {
    s32* m_data;  // +0x00
    s32 m_count;  // +0x04
    void Push(const s32* v);
};
DECOMP_OFFSET_ASSERT(IntVecA, m_count, 0x04);

// One s32 at +0x08.
struct Slot8A {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_value;       // +0x08
    void Set(s32 v);
};
DECOMP_OFFSET_ASSERT(Slot8A, m_value, 0x08);

// One s32 at +0x00, returned added to the argument.
struct SumA {
    s32 m_value;  // +0x00
    s32 Add(s32 v) const;
};
DECOMP_OFFSET_ASSERT(SumA, m_value, 0x00);


// ---------------------------------------------------------------------------
// Misc single-field records.
// ---------------------------------------------------------------------------
struct Node8 {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
};

struct Node12 {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_value;       // +0x08
};
DECOMP_OFFSET_ASSERT(Node12, m_value, 0x08);

struct Node16 {
    u8 m_pad00[0x10];  // +0x00..+0x0F
    u8 m_flag;         // +0x10
};
DECOMP_OFFSET_ASSERT(Node16, m_flag, 0x10);

struct Flag10A {
    u8 m_pad00[0x10];  // +0x00..+0x0F
    s32 m_value;       // +0x10
    bool* NotZero(bool* out) const;
};
DECOMP_OFFSET_ASSERT(Flag10A, m_value, 0x10);

struct SpanA {
    u8 m_pad00[0x10];  // +0x00..+0x0F
    s32 m_begin;       // +0x10
    s32 m_end;         // +0x14
    int Len() const;
};
DECOMP_OFFSET_ASSERT(SpanA, m_begin, 0x10);
DECOMP_OFFSET_ASSERT(SpanA, m_end, 0x14);

struct SpanU {
    u8 m_pad00[0x10];  // +0x00..+0x0F
    u32 m_value;       // +0x10
    bool Ge(u32 x) const;
};
DECOMP_OFFSET_ASSERT(SpanU, m_value, 0x10);

struct PtrNode {
    u8 m_pad00[0x04];  // +0x00..+0x03
    u32 m_x;          // +0x04
};
DECOMP_OFFSET_ASSERT(PtrNode, m_x, 0x04);

struct PtrHolder {
    PtrNode* m_ptr;  // +0x00
    s32 Value() const;
    bool* Flag(bool* out) const;
};
DECOMP_OFFSET_ASSERT(PtrHolder, m_ptr, 0x00);


// ---------------------------------------------------------------------------
// 16-byte block zeroed by the two fill helpers at 0x005a3b20 / 0x005a3ca0.
// ---------------------------------------------------------------------------
struct Block16 {
    s32 m_00;  // +0x00
    s32 m_04;  // +0x04
    s32 m_08;  // +0x08
    s32 m_0c;  // +0x0C
};

// ---------------------------------------------------------------------------
// Coverage wave: word getter at +0x04 (26 ICF-identical copies).
// ---------------------------------------------------------------------------
struct Get04A { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04A, m_value, 0x04);
struct Get04B { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04B, m_value, 0x04);
struct Get04C { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04C, m_value, 0x04);
struct Get04D { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04D, m_value, 0x04);
struct Get04E { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04E, m_value, 0x04);
struct Get04F { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04F, m_value, 0x04);
struct Get04G { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04G, m_value, 0x04);
struct Get04H { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04H, m_value, 0x04);
struct Get04I { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04I, m_value, 0x04);
struct Get04J { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04J, m_value, 0x04);
struct Get04K { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04K, m_value, 0x04);
struct Get04L { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04L, m_value, 0x04);
struct Get04M { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04M, m_value, 0x04);
struct Get04N { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04N, m_value, 0x04);
struct Get04O { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04O, m_value, 0x04);
struct Get04P { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04P, m_value, 0x04);
struct Get04Q { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04Q, m_value, 0x04);
struct Get04R { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04R, m_value, 0x04);
struct Get04S { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04S, m_value, 0x04);
struct Get04T { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04T, m_value, 0x04);
struct Get04U { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04U, m_value, 0x04);
struct Get04V { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04V, m_value, 0x04);
struct Get04W { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04W, m_value, 0x04);
struct Get04X { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04X, m_value, 0x04);
struct Get04Y { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04Y, m_value, 0x04);
struct Get04Z { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get04Z, m_value, 0x04);

// ---------------------------------------------------------------------------
// Coverage wave: word getter at +0x08 (5 ICF-identical copies).
// ---------------------------------------------------------------------------
struct Get08A { u8 m_pad00[0x08]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get08A, m_value, 0x08);
struct Get08B { u8 m_pad00[0x08]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get08B, m_value, 0x08);
struct Get08C { u8 m_pad00[0x08]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get08C, m_value, 0x08);
struct Get08D { u8 m_pad00[0x08]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get08D, m_value, 0x08);
struct Get08E { u8 m_pad00[0x08]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get08E, m_value, 0x08);

// ---------------------------------------------------------------------------
// Coverage wave: word getter at +0x0C (3 ICF-identical copies).
// ---------------------------------------------------------------------------
struct Get0CA { u8 m_pad00[0x0C]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get0CA, m_value, 0x0C);
struct Get0CB { u8 m_pad00[0x0C]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get0CB, m_value, 0x0C);
struct Get0CC { u8 m_pad00[0x0C]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get0CC, m_value, 0x0C);

// ---------------------------------------------------------------------------
// Coverage wave: word getter at +0x10 / +0x14 (2 ICF-identical copies each).
// ---------------------------------------------------------------------------
struct Get10A { u8 m_pad00[0x10]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get10A, m_value, 0x10);
struct Get10B { u8 m_pad00[0x10]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get10B, m_value, 0x10);
struct Get14A { u8 m_pad00[0x14]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get14A, m_value, 0x14);
struct Get14B { u8 m_pad00[0x14]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get14B, m_value, 0x14);

// ---------------------------------------------------------------------------
// Coverage wave: address getter `this + N` (3 copies at +0x10, 2 at +0x28).
// ---------------------------------------------------------------------------
struct Addr10A { u8* Addr(); };
struct Addr10B { u8* Addr(); };
struct Addr10C { u8* Addr(); };
struct Addr28A { u8* Addr(); };
struct Addr28B { u8* Addr(); };

// ---------------------------------------------------------------------------
// Coverage wave: free functions returning their second argument
// (17 ICF-identical copies).
// ---------------------------------------------------------------------------
int SecondA(int a, int b);
int SecondB(int a, int b);
int SecondC(int a, int b);
int SecondD(int a, int b);
int SecondE(int a, int b);
int SecondF(int a, int b);
int SecondG(int a, int b);
int SecondH(int a, int b);
int SecondI(int a, int b);
int SecondJ(int a, int b);
int SecondK(int a, int b);
int SecondL(int a, int b);
int SecondM(int a, int b);
int SecondN(int a, int b);
int SecondO(int a, int b);
int SecondP(int a, int b);
int SecondQ(int a, int b);

// ---------------------------------------------------------------------------
// Coverage wave: constructors storing the same vtable pointer
// (11 ICF-identical copies; global 0x00bece58 pinned by RELOC).
// ---------------------------------------------------------------------------
struct VtsA { u32* m_vtbl; void Install(); };
DECOMP_OFFSET_ASSERT(VtsA, m_vtbl, 0x00);
struct VtsB { u32* m_vtbl; void Install(); };
DECOMP_OFFSET_ASSERT(VtsB, m_vtbl, 0x00);
struct VtsC { u32* m_vtbl; void Install(); };
DECOMP_OFFSET_ASSERT(VtsC, m_vtbl, 0x00);
struct VtsD { u32* m_vtbl; void Install(); };
DECOMP_OFFSET_ASSERT(VtsD, m_vtbl, 0x00);
struct VtsE { u32* m_vtbl; void Install(); };
DECOMP_OFFSET_ASSERT(VtsE, m_vtbl, 0x00);
struct VtsF { u32* m_vtbl; void Install(); };
DECOMP_OFFSET_ASSERT(VtsF, m_vtbl, 0x00);
struct VtsG { u32* m_vtbl; void Install(); };
DECOMP_OFFSET_ASSERT(VtsG, m_vtbl, 0x00);
struct VtsH { u32* m_vtbl; void Install(); };
DECOMP_OFFSET_ASSERT(VtsH, m_vtbl, 0x00);
struct VtsI { u32* m_vtbl; void Install(); };
DECOMP_OFFSET_ASSERT(VtsI, m_vtbl, 0x00);
struct VtsJ { u32* m_vtbl; void Install(); };
DECOMP_OFFSET_ASSERT(VtsJ, m_vtbl, 0x00);
struct VtsK { u32* m_vtbl; void Install(); };
DECOMP_OFFSET_ASSERT(VtsK, m_vtbl, 0x00);

// ---------------------------------------------------------------------------
// Coverage wave: `mov eax,ecx; ret 4` methods returning this
// (8 ICF-identical copies; one ignored stack argument).
// ---------------------------------------------------------------------------
struct RetThisA { RetThisA* Ret(int); };
struct RetThisB { RetThisB* Ret(int); };
struct RetThisC { RetThisC* Ret(int); };
struct RetThisD { RetThisD* Ret(int); };
struct RetThisE { RetThisE* Ret(int); };
struct RetThisF { RetThisF* Ret(int); };
struct RetThisG { RetThisG* Ret(int); };
struct RetThisH { RetThisH* Ret(int); };

// ---------------------------------------------------------------------------
// Coverage wave 2: small repeated leaf shapes.
// ---------------------------------------------------------------------------
// swap two words (4 copies)
void SwapA(s32* a, s32* b);
void SwapB(s32* a, s32* b);
void SwapC(s32* a, s32* b);
void SwapD(s32* a, s32* b);

// `mov eax,1; ret 4` (4 copies)
int __stdcall Ret1A(int);
int __stdcall Ret1B(int);
int __stdcall Ret1C(int);
int __stdcall Ret1D(int);

// `mov byte [arg],1; ret 4` (4 copies)
void __stdcall SetTrueA(bool* p);
void __stdcall SetTrueB(bool* p);
void __stdcall SetTrueC(bool* p);
void __stdcall SetTrueD(bool* p);

// `mov eax,1; ret 8` (3 copies)
int __stdcall Ret1x8A(int, int);
int __stdcall Ret1x8B(int, int);
int __stdcall Ret1x8C(int, int);

// `xor eax,eax; ret 4` (3 copies)
int __stdcall Ret0A(int);
int __stdcall Ret0B(int);
int __stdcall Ret0C(int);

// `mov byte [arg],0; ret 4` (2 copies)
void __stdcall SetFalseA(bool* p);
void __stdcall SetFalseB(bool* p);

// power-of-two test (2 copies)
bool IsPow2A(int n);
bool IsPow2B(int n);

// `mov eax,[ecx+4]; and eax,0x7fffffff; ret` (2 copies)
struct Mask31A { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Mask31A, m_value, 0x04);
struct Mask31B { u8 m_pad00[0x04]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Mask31B, m_value, 0x04);

// `mov eax,[ecx+8]; inc eax; and eax,0x7fffffff; ret` (2 copies)
struct IncMaskA { u8 m_pad00[0x08]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(IncMaskA, m_value, 0x08);
struct IncMaskB { u8 m_pad00[0x08]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(IncMaskB, m_value, 0x08);

// `movzx eax,[ecx+0xd]; ret` (2 copies)
struct Byte0DA { u8 m_pad00[0x0D]; u8 m_value; u32 Get() const; };
DECOMP_OFFSET_ASSERT(Byte0DA, m_value, 0x0D);
struct Byte0DB { u8 m_pad00[0x0D]; u8 m_value; u32 Get() const; };
DECOMP_OFFSET_ASSERT(Byte0DB, m_value, 0x0D);

// global word getter (2 copies; global 0x00cc0bcc pinned by RELOC)
s32 GlobalGetA();
s32 GlobalGetB();

// `or eax,-1; ret` (2 copies)
int Neg1A();
int Neg1B();

// `mov al,1; ret 4` (2 copies)
bool __stdcall BoolTrueA(int);
bool __stdcall BoolTrueB(int);

// stride-5 element accessor, base at +0x00 (2 copies)
struct At5A { s32* m_data; s32* At(int i); };
DECOMP_OFFSET_ASSERT(At5A, m_data, 0x00);
struct At5B { s32* m_data; s32* At(int i); };
DECOMP_OFFSET_ASSERT(At5B, m_data, 0x00);

// x87 fabs wrappers (2 copies)
float Fabs2A(float x);
float Fabs2B(float x);

// ---------------------------------------------------------------------------
// Coverage wave 3: multi-copy record shapes.
// ---------------------------------------------------------------------------
// 3-word swap between two records (3 copies).
struct Swap3A { s32 m_00; s32 m_04; s32 m_08; void Swap(Swap3A* o); };
struct Swap3B { s32 m_00; s32 m_04; s32 m_08; void Swap(Swap3B* o); };
struct Swap3C { s32 m_00; s32 m_04; s32 m_08; void Swap(Swap3C* o); };

// ctor: m_b = b | INT_MIN, m_c = c - 1 (2 copies).
struct CTriDecA { s32 m_a; s32 m_b; s32 m_c; void Init(s32 a, s32 b, s32 c); };
struct CTriDecB { s32 m_a; s32 m_b; s32 m_c; void Init(s32 a, s32 b, s32 c); };

// ctor: m_c = c | INT_MIN (2 copies).
struct CTriOrA { s32 m_a; s32 m_b; s32 m_c; void Init(s32 a, s32 b, s32 c); };
struct CTriOrB { s32 m_a; s32 m_b; s32 m_c; void Init(s32 a, s32 b, s32 c); };

// 4-argument initializer storing 3 words (2 copies).
struct Ctor4ArgA { s32 m_a; s32 m_b; s32 m_c; void Init(s32 a, s32 b, s32 c, s32 d); };
struct Ctor4ArgB { s32 m_a; s32 m_b; s32 m_c; void Init(s32 a, s32 b, s32 c, s32 d); };

// Singly-linked-list push: head at +0x04, count at +0x38 (2 copies).
struct ListPushA {
    s32 m_pad00;        // +0x00
    ListNode* m_head;   // +0x04
    u8 m_pad08[0x30];   // +0x08..+0x37
    s32 m_count;        // +0x38
    void Push(ListNode* node, int unused);
};
DECOMP_OFFSET_ASSERT(ListPushA, m_head, 0x04);
DECOMP_OFFSET_ASSERT(ListPushA, m_count, 0x38);
struct ListPushB {
    s32 m_pad00;        // +0x00
    ListNode* m_head;   // +0x04
    u8 m_pad08[0x30];   // +0x08..+0x37
    s32 m_count;        // +0x38
    void Push(ListNode* node, int unused);
};
DECOMP_OFFSET_ASSERT(ListPushB, m_head, 0x04);
DECOMP_OFFSET_ASSERT(ListPushB, m_count, 0x38);

// Equality result written through an out pointer (2 copies).
struct EqualsA { s32 m_value; bool* Equals(bool* out, s32 v) const; };
struct EqualsB { s32 m_value; bool* Equals(bool* out, s32 v) const; };

// ---------------------------------------------------------------------------
// Coverage wave 4: single-field getters at assorted offsets.
// ---------------------------------------------------------------------------
struct Get1CA { u8 m_pad00[0x1C]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get1CA, m_value, 0x1C);
struct Get2CA { u8 m_pad00[0x2C]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get2CA, m_value, 0x2C);
struct Get30A { u8 m_pad00[0x30]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get30A, m_value, 0x30);
struct Get34A { u8 m_pad00[0x34]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get34A, m_value, 0x34);
struct Get38A { u8 m_pad00[0x38]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get38A, m_value, 0x38);
struct Get54A { u8 m_pad00[0x54]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get54A, m_value, 0x54);
struct GetD4A { u8 m_pad00[0xD4]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(GetD4A, m_value, 0xD4);
struct Get250A { u8 m_pad00[0x250]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(Get250A, m_value, 0x250);
struct GetAB4A { u8 m_pad00[0xAB4]; s32 m_value; s32 Get() const; };
DECOMP_OFFSET_ASSERT(GetAB4A, m_value, 0xAB4);
struct Addr20A { u8* Addr(); };
struct Addr30A { u8* Addr(); };
struct Next08A { u8 m_pad00[0x08]; s32 m_value; s32 Next() const; };
DECOMP_OFFSET_ASSERT(Next08A, m_value, 0x08);

// x87 square-root wrappers (3 copies) and reciprocal square-root (2 copies).
float SqrtA(float x);
float SqrtB(float x);
float SqrtC(float x);
float InvSqrtA(float x);
float InvSqrtB(float x);

// ---------------------------------------------------------------------------
// Free helpers.
// ---------------------------------------------------------------------------
int Half(int x);
int TwicePlus1(int x);
int TwicePlus2(int x);
int Sub16(int x);
bool IsAligned16(u32 x);
u32 AlignUp16(u32 x);
bool IntLess(const int* a, const int* b);
char ToUpper(char c);
char ToLower(char c);
int StrLen(const char* s);
float FabsF(float x);
int Ret1NoArg();
void Forward5a6980(void* a, void* b);

void FillA(s32* dst, int count, const s32* value);
void FillB(s32* dst, int count, const s32* value);
void FillC(s32* dst, int count, const s32* value);
void FillD(s32* dst, int count, const s32* value);

void ZeroBlocksA(Block16* dst, int bytes);
void ZeroBlocksB(Block16* dst, int bytes);

} // namespace exe_n
