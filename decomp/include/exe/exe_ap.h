#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00920000..0x0093ffff leaf helpers (unit exe/exe_ap).
//
// This range is dense with very small container/accessor members that repeat
// byte-for-byte across unrelated classes (the linker did not fold them). Each
// struct below is one layout shape; the lettered/numbered methods are the
// individual sites, each annotated with its VA in exe_ap.cpp. The suffix of a
// method name is the VA.
//
// SpinTires.exe has no PE .reloc section: every data reference (vtable, float
// constant, global) is pinned with an explicit
// `// RELOC: <off> DIR32 <symbol>` annotation in exe_ap.cpp.
// ---------------------------------------------------------------------------

namespace exe_ap {

// ---------------------------------------------------------------------------
// Three-word extent value { first, last, bits }. The default initializer
// stores 0, 0, 0x80000000 (29 identical sites); two other members clear the
// last word and mask the bits word.
// ---------------------------------------------------------------------------
struct Extent3 {
    s32 m_first;   // +0x00
    s32 m_last;    // +0x04
    u32 m_bits;    // +0x08
    __forceinline Extent3& Reset() {
        m_first = 0;
        m_last = 0;
        m_bits = 0x80000000u;
        return *this;
    }
    Extent3& Init_9218a0();
    Extent3& Init_924750();
    Extent3& Init_925840();
    Extent3& Init_92c0e0();
    Extent3& Init_92c130();
    Extent3& Init_92c1c0();
    Extent3& Init_92c220();
    Extent3& Init_92c7a0();
    Extent3& Init_92c7c0();
    Extent3& Init_92c7e0();
    Extent3& Init_934000();
    Extent3& Init_934040();
    Extent3& Init_934160();
    Extent3& Init_934180();
    Extent3& Init_934570();
    Extent3& Init_934c70();
    Extent3& Init_934ea0();
    Extent3& Init_935ee0();
    Extent3& Init_936020();
    Extent3& Init_9369d0();
    Extent3& Init_936af0();
    Extent3& Init_938500();
    Extent3& Init_938600();
    Extent3& Init_938640();
    Extent3& Init_938a30();
    Extent3& Init_938a60();
    Extent3& Init_938a90();
    Extent3& Init_93f010();
    Extent3& Init_93f0c0();

    u32 Mask_924830() const;
    u32 Mask_924880() const;
    u32 Mask_924890() const;
    u32 Mask_92c200() const;
    u32 Mask_92c210() const;
    u32 Mask_92c530() const;
    u32 Mask_92c6d0() const;
    u32 Mask_9340d0() const;
    u32 Mask_934d20() const;
    u32 Mask_935f70() const;
    u32 Mask_936a50() const;
    u32 Mask_9386c0() const;
    u32 Mask_9386e0() const;
    u32 Mask_938840() const;
    u32 Mask_93f070() const;
    u32 Mask_93f5a0() const;

    void ZeroLast_925860();
    void ZeroLast_925960();
    void ZeroLast_92c6e0();
    void ZeroLast_92cbc0();
    void ZeroLast_934ed0();
    void ZeroLast_936a60();
    void ZeroLast_938850();
    void ZeroLast_938c90();
    void ZeroLast_93f110();

    void SetLast_921eb0(int v);
    void SetLast_92c840(int v);
    void SetLast_9341e0(int v);
    void SetLast_934260(int v);
    void SetLast_938ac0(int v);
    void SetLast_93f3c0(int v);
};
DECOMP_OFFSET_ASSERT(Extent3, m_first, 0x00);
DECOMP_OFFSET_ASSERT(Extent3, m_last, 0x04);
DECOMP_OFFSET_ASSERT(Extent3, m_bits, 0x08);

// ---------------------------------------------------------------------------
// Table with an element pointer at +0x00; GetAt returns the element address
// for a 16- or 32-byte stride.
// ---------------------------------------------------------------------------
struct PtrTable16 {
    u8* m_data;    // +0x00
    void* GetAt_92c190(int index);
    void* GetAt_92c1f0(int index);
    void* GetAt_93f040(int index);
};
DECOMP_OFFSET_ASSERT(PtrTable16, m_data, 0x00);

struct PtrTable32 {
    u8* m_data;    // +0x00
    void* GetAt_924780(int index);
    void* GetAt_936a00(int index);
    void* GetAt_936a10(int index);
};
DECOMP_OFFSET_ASSERT(PtrTable32, m_data, 0x00);

// ---------------------------------------------------------------------------
// Single-byte holder: plain setter and a chainable setter returning *this.
// ---------------------------------------------------------------------------
struct Byte1 {
    u8 m_value;    // +0x00
    void Set_939930(u8 v);
    void Set_939960(u8 v);
    void Set_939990(u8 v);
    void Set_939d00(u8 v);
    void Set_939d10(u8 v);
    Byte1& SetRet_939910(u8 v);
    Byte1& SetRet_939940(u8 v);
    Byte1& SetRet_939970(u8 v);
    Byte1& SetRet_939d20(u8 v);
    bool Equal_939d50(const u8* p) const;
    bool* Eq_937590(bool* out, u8 v) const;
    bool* Eq_9375d0(bool* out, u8 v) const;
    bool HasBit_939d30(u8 mask) const;
    bool* NotEq_9369a0(bool* out, u8 v) const;
    bool* NotEq_9375b0(bool* out, u8 v) const;
    bool* NotEq_93efd0(bool* out, u8 v) const;
};
DECOMP_OFFSET_ASSERT(Byte1, m_value, 0x00);


// ---------------------------------------------------------------------------
// One-word holder: plain setter, absolute-bits setter and chainable clear.
// ---------------------------------------------------------------------------
struct Word1 {
    s32 m_value;   // +0x00
    Word1& Clear_934b90();
    Word1& Clear_934c10();
    Word1& Clear_937790();
    Word1& Clear_9384b0();
    Word1& Clear_938590();
    void Set_93f570(int v);
    void Set_93f580(int v);
    void SetAbsBits_921ec0(u32 v);
};
DECOMP_OFFSET_ASSERT(Word1, m_value, 0x00);

// ---------------------------------------------------------------------------
// Holder with a word at +0x100.
// ---------------------------------------------------------------------------
struct Word100 {
    u8 m_pad00[0x100];   // +0x00..+0xFF
    s32 m100;            // +0x100
    Word100* Clear_921f40();
    Word100* Clear_939a00();
    void Clear_93a9a0();
};
DECOMP_OFFSET_ASSERT(Word100, m100, 0x100);

// ---------------------------------------------------------------------------
// Holder with a signed word at +0x18.
// ---------------------------------------------------------------------------
struct Word18 {
    u8 m_pad00[0x18];   // +0x00..+0x17
    s32 m18;            // +0x18
    bool IsPositive_934150() const;
};
DECOMP_OFFSET_ASSERT(Word18, m18, 0x18);

// ---------------------------------------------------------------------------
// Two-field holder { word, byte at +8 }.
// ---------------------------------------------------------------------------
struct Word8Byte {
    s32 m_value;   // +0x00
    u8 m_pad04[0x04]; // +0x04..+0x07
    u8 m8;         // +0x08
    Word8Byte* Clear_938a10();
};
DECOMP_OFFSET_ASSERT(Word8Byte, m_value, 0x00);
DECOMP_OFFSET_ASSERT(Word8Byte, m8, 0x08);

// ---------------------------------------------------------------------------
// Objects whose first word is a vtable-like table pointer (7 sites: each
// stores its own table address and returns this).
// ---------------------------------------------------------------------------
struct VtblObj {
    void* m_vptr;   // +0x00
    VtblObj* Init_925cf0(int arg);
    VtblObj* Init_933bc0(int arg);
    VtblObj* Init_934e70(int arg);
    VtblObj* Init_936000(int arg);
    VtblObj* Init_936ad0(int arg);
    VtblObj* Init_937610(int arg);
    VtblObj* Init_938110(int arg);
};
DECOMP_OFFSET_ASSERT(VtblObj, m_vptr, 0x00);


// ---------------------------------------------------------------------------
// Table views: element pointer at +0x00, element address by index. One
// struct per element size (the stride is the element size).
// ---------------------------------------------------------------------------
struct Vec4View {
    s32* m_data;   // +0x00
    s32* At_934ca0(int index);
    s32* At_935f10(int index);
};
DECOMP_OFFSET_ASSERT(Vec4View, m_data, 0x00);

struct Vec2View {
    s16* m_data;   // +0x00
    s16* At_938630(int index);
};
DECOMP_OFFSET_ASSERT(Vec2View, m_data, 0x00);

struct Vec24View {
    u8* m_data;    // +0x00
    void* At_92c110(int index);
};
DECOMP_OFFSET_ASSERT(Vec24View, m_data, 0x00);

struct Vec40View {
    u8* m_data;    // +0x00
    void* At_92c160(int index);
    void* At_92c170(int index);
};
DECOMP_OFFSET_ASSERT(Vec40View, m_data, 0x00);

struct Vec12View {
    u8* m_data;    // +0x00
    void* At_934070(int index);
    void* At_938670(int index);
};
DECOMP_OFFSET_ASSERT(Vec12View, m_data, 0x00);

struct Vec144View {
    u8* m_data;    // +0x00
    void* At_932870(int index);
};
DECOMP_OFFSET_ASSERT(Vec144View, m_data, 0x00);

// ---------------------------------------------------------------------------
// Pair { word at +0x00, word at +0x0C }: inequality reported through an
// out-parameter (3 identical sites).
// ---------------------------------------------------------------------------
struct Pair0C {
    s32 m_first;      // +0x00
    u8 m_pad04[0x08];  // +0x04..+0x0B
    s32 m_second;     // +0x0C
    bool* NotEq_934b60(bool* out) const;
    bool* NotEq_93a860(bool* out) const;
    bool* NotEq_93eff0(bool* out) const;
};
DECOMP_OFFSET_ASSERT(Pair0C, m_first, 0x00);
DECOMP_OFFSET_ASSERT(Pair0C, m_second, 0x0C);

// ---------------------------------------------------------------------------
// Pair { word at +0x10, word at +0x14 }: put the two words in order.
// ---------------------------------------------------------------------------
struct Pair1014 {
    u8 m_pad00[0x10];   // +0x00..+0x0F
    s32 m10;           // +0x10
    s32 m14;           // +0x14
    void Sort_9257e0();
};
DECOMP_OFFSET_ASSERT(Pair1014, m10, 0x10);
DECOMP_OFFSET_ASSERT(Pair1014, m14, 0x14);

// ---------------------------------------------------------------------------
// Vtable-like first word plus a u16 flag at +0x06 (5 identical sites).
// ---------------------------------------------------------------------------
struct VtblWordObj {
    void* m_vptr;      // +0x00
    u8 m_pad04[0x02];   // +0x04..+0x05
    u16 m6;            // +0x06
    VtblWordObj* Init_934de0();
    VtblWordObj* Init_935fe0();
    VtblWordObj* Init_936a90();
    VtblWordObj* Init_9375f0();
    VtblWordObj* Init_9399a0();
};
DECOMP_OFFSET_ASSERT(VtblWordObj, m_vptr, 0x00);
DECOMP_OFFSET_ASSERT(VtblWordObj, m6, 0x06);

// ---------------------------------------------------------------------------
// Four-word extent { 0, 0, 0x80000000, 0 }.
// ---------------------------------------------------------------------------
struct Extent4 {
    s32 m_first;   // +0x00
    s32 m_last;    // +0x04
    u32 m_bits;    // +0x08
    s32 m_extra;   // +0x0C
    Extent4& Init_921dd0();
    Extent4& InitArg_92b880(int v);
};
DECOMP_OFFSET_ASSERT(Extent4, m_first, 0x00);
DECOMP_OFFSET_ASSERT(Extent4, m_last, 0x04);
DECOMP_OFFSET_ASSERT(Extent4, m_bits, 0x08);
DECOMP_OFFSET_ASSERT(Extent4, m_extra, 0x0C);

// ---------------------------------------------------------------------------
// Indexed word array: count at +0x04, words start at +0x14. Reports whether
// the element at [count] (biased by five words) has any bits above bit 1.
// ---------------------------------------------------------------------------
struct Indexed4 {
    s32* m_data;   // +0x00
    s32 m_count;   // +0x04
    bool Test_9213f0() const;
    int Find_934cc0(const int* key, int start, int end) const;
};
DECOMP_OFFSET_ASSERT(Indexed4, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Indexed4, m_count, 0x04);

// ---------------------------------------------------------------------------
// Base word at +0x00: element accessors with 7-word stride.
// ---------------------------------------------------------------------------
struct Vec7At {
    s32 m_base;    // +0x00
    s32 At_938530(int index) const;
};
DECOMP_OFFSET_ASSERT(Vec7At, m_base, 0x00);

// ---------------------------------------------------------------------------
// Pair { base at +0x00, count at +0x04 }: base + 7 * count.
// ---------------------------------------------------------------------------
struct Pair7 {
    s32 m_base;    // +0x00
    s32 m_count;   // +0x04
    s32 Get_938570() const;
};
DECOMP_OFFSET_ASSERT(Pair7, m_base, 0x00);
DECOMP_OFFSET_ASSERT(Pair7, m_count, 0x04);

// ---------------------------------------------------------------------------
// Four-word record.
// ---------------------------------------------------------------------------
struct Quad {
    s32 m0;   // +0x00
    s32 m4;   // +0x04
    s32 m8;   // +0x08
    s32 mC;   // +0x0C
};
DECOMP_OFFSET_ASSERT(Quad, m0, 0x00);
DECOMP_OFFSET_ASSERT(Quad, m4, 0x04);
DECOMP_OFFSET_ASSERT(Quad, m8, 0x08);
DECOMP_OFFSET_ASSERT(Quad, mC, 0x0C);

// ---------------------------------------------------------------------------
// Pair with a word at +0x08.
// ---------------------------------------------------------------------------
struct Pair8 {
    u8 m_pad00[0x08];   // +0x00..+0x07
    s32 m8;            // +0x08
};
DECOMP_OFFSET_ASSERT(Pair8, m8, 0x08);

// ---------------------------------------------------------------------------
// Three-word holder: store all three words (three stack arguments).
// ---------------------------------------------------------------------------
struct Tri3 {
    s32 m0;   // +0x00
    s32 m4;   // +0x04
    s32 m8;   // +0x08
    void Set_92c250(int a, int b, int c);
    Tri3& SetOr_924850(int a, int b, int c);
    Tri3& SetOr_925870(int a, int b, int c);
    void SetOrVoid_9376d0(int a, int b, int c);
};
DECOMP_OFFSET_ASSERT(Tri3, m0, 0x00);
DECOMP_OFFSET_ASSERT(Tri3, m4, 0x04);
DECOMP_OFFSET_ASSERT(Tri3, m8, 0x08);


// ---------------------------------------------------------------------------
// Self-referential three-word header: the first word points at m_data
// (+0x0C), followed by a value and a bits word.
// ---------------------------------------------------------------------------
struct SelfPtr {
    void* m_ptr;    // +0x00
    s32 m_value;    // +0x04
    u32 m_bits;     // +0x08
    u8 m_data[4];   // +0x0C
    SelfPtr* Init_925c50(int v);
};
DECOMP_OFFSET_ASSERT(SelfPtr, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(SelfPtr, m_value, 0x04);
DECOMP_OFFSET_ASSERT(SelfPtr, m_bits, 0x08);
DECOMP_OFFSET_ASSERT(SelfPtr, m_data, 0x0C);

// ---------------------------------------------------------------------------
// Byte pair: (table[m0] * m1 + 3) & ~3, table pinned by RELOC.
// ---------------------------------------------------------------------------
struct BytePair {
    u8 m0;   // +0x00
    u8 m1;   // +0x01
    int Get_93f0a0() const;
};
DECOMP_OFFSET_ASSERT(BytePair, m0, 0x00);
DECOMP_OFFSET_ASSERT(BytePair, m1, 0x01);

// ---------------------------------------------------------------------------
// Holder { word, word, byte, byte, word at +0x0C }.
// ---------------------------------------------------------------------------
struct Word2Byte2 {
    s32 m0;    // +0x00
    s32 m4;    // +0x04
    u8 m8;     // +0x08
    u8 m9;     // +0x09
    u8 m_padA[2];  // +0x0A..+0x0B
    s32 mC;    // +0x0C
    Word2Byte2* Init_93a9b0();
};
DECOMP_OFFSET_ASSERT(Word2Byte2, m0, 0x00);
DECOMP_OFFSET_ASSERT(Word2Byte2, m4, 0x04);
DECOMP_OFFSET_ASSERT(Word2Byte2, m8, 0x08);
DECOMP_OFFSET_ASSERT(Word2Byte2, m9, 0x09);
DECOMP_OFFSET_ASSERT(Word2Byte2, mC, 0x0C);

// ---------------------------------------------------------------------------
// Eight-word holder with a byte flag at +0x14.
// ---------------------------------------------------------------------------
struct Words8 {
    s32 m0;    // +0x00
    s32 m4;    // +0x04
    s32 m8;    // +0x08
    s32 mC;    // +0x0C
    s32 m10;   // +0x10
    u8 m14;    // +0x14
    u8 m_pad15[3];  // +0x15..+0x17
    s32 m18;   // +0x18
    s32 m1C;   // +0x1C
    Words8* Init_932db0();
};
DECOMP_OFFSET_ASSERT(Words8, m14, 0x14);
DECOMP_OFFSET_ASSERT(Words8, m18, 0x18);
DECOMP_OFFSET_ASSERT(Words8, m1C, 0x1C);

// ---------------------------------------------------------------------------
// Wide holder: three words at +0x18C..+0x194.
// ---------------------------------------------------------------------------
struct Wide3 {
    u8 m_pad00[0x18C];  // +0x00..+0x18B
    s32 m18C;          // +0x18C
    s32 m190;          // +0x190
    s32 m194;          // +0x194
    void Set_9372c0(int a, int b, int c);
};
DECOMP_OFFSET_ASSERT(Wide3, m18C, 0x18C);
DECOMP_OFFSET_ASSERT(Wide3, m190, 0x190);
DECOMP_OFFSET_ASSERT(Wide3, m194, 0x194);

// ---------------------------------------------------------------------------
// 12-byte element with a word at +0x00 and a byte at +0x08.
// ---------------------------------------------------------------------------
struct Elem12 {
    s32 m0;    // +0x00
    u8 m_pad04[4];  // +0x04..+0x07
    u8 m8;     // +0x08
    u8 m_pad9[3];   // +0x09..+0x0B
};
DECOMP_OFFSET_ASSERT(Elem12, m0, 0x00);
DECOMP_OFFSET_ASSERT(Elem12, m8, 0x08);


// ---------------------------------------------------------------------------
// Counted array of 40-byte elements with a flag byte at +0x24; reports
// whether every flag is zero.
// ---------------------------------------------------------------------------
struct Elem28 {
    u8 m_pad00[0x24];   // +0x00..+0x23
    u8 m24;            // +0x24
    u8 m_pad25[3];      // +0x25..+0x27
};
DECOMP_OFFSET_ASSERT(Elem28, m24, 0x24);

struct CountedArray28 {
    s32 m0;            // +0x00
    Elem28* m_data;    // +0x04
    s32 m_count;       // +0x08
    bool AllZero_926980() const;
};
DECOMP_OFFSET_ASSERT(CountedArray28, m_data, 0x04);
DECOMP_OFFSET_ASSERT(CountedArray28, m_count, 0x08);

// ---------------------------------------------------------------------------
// Two-word pair: equality of both words reported through an out-parameter.
// ---------------------------------------------------------------------------
struct Pair2 {
    s32 m0;   // +0x00
    s32 m4;   // +0x04
    bool* Equals_924720(bool* out, const Pair2* other) const;
};
DECOMP_OFFSET_ASSERT(Pair2, m0, 0x00);
DECOMP_OFFSET_ASSERT(Pair2, m4, 0x04);

// ---------------------------------------------------------------------------
// Three words with a packed bit-word at +0x00 and u16 fields at +0x04/+0x06.
// ---------------------------------------------------------------------------
struct Bits8 {
    u32 m_bits;   // +0x00 (low 2 bits + bit 31 managed explicitly)
    u16 m4;       // +0x04
    u16 m6;       // +0x06
    void Set_921e80(int a, u16 b, u16 c);
};
DECOMP_OFFSET_ASSERT(Bits8, m_bits, 0x00);
DECOMP_OFFSET_ASSERT(Bits8, m4, 0x04);
DECOMP_OFFSET_ASSERT(Bits8, m6, 0x06);

// ---------------------------------------------------------------------------
// Vtable-like first word with a u16 flag at +0x06 and words at +0x08..+0x20.
// ---------------------------------------------------------------------------
struct VtblWideObj {
    void* m_vptr;      // +0x00
    u8 m_pad04[0x02];   // +0x04..+0x05
    u16 m6;            // +0x06
    s32 m8;            // +0x08
    s32 mC;            // +0x0C
    s32 m10;           // +0x10
    s32 m14;           // +0x14
    s32 m18;           // +0x18
    s32 m1C;           // +0x1C
    s32 m20;           // +0x20
    VtblWideObj* Init_920330();
};
DECOMP_OFFSET_ASSERT(VtblWideObj, m_vptr, 0x00);
DECOMP_OFFSET_ASSERT(VtblWideObj, m6, 0x06);
DECOMP_OFFSET_ASSERT(VtblWideObj, m20, 0x20);

// ---------------------------------------------------------------------------
// Three-word element used by the duplicate-check helper.
// ---------------------------------------------------------------------------
struct TripleInt {
    s32 m0;   // +0x00
    s32 m4;   // +0x04
    s32 m8;   // +0x08
};
DECOMP_OFFSET_ASSERT(TripleInt, m0, 0x00);
DECOMP_OFFSET_ASSERT(TripleInt, m4, 0x04);
DECOMP_OFFSET_ASSERT(TripleInt, m8, 0x08);

// ---------------------------------------------------------------------------
// Two bytes at +0x02/+0x03 compared lexicographically.
// ---------------------------------------------------------------------------
struct PairByte2 {
    u8 m_pad00[0x02];   // +0x00..+0x01
    u8 m2;             // +0x02
    u8 m3;             // +0x03
};
DECOMP_OFFSET_ASSERT(PairByte2, m2, 0x02);
DECOMP_OFFSET_ASSERT(PairByte2, m3, 0x03);


// ---------------------------------------------------------------------------
// 8-byte record: tag at +0x02, value at +0x03.
// ---------------------------------------------------------------------------
struct Rec8 {
    u8 m_pad0[0x02];   // +0x00..+0x01
    u8 m_tag;         // +0x02
    u8 m_value;       // +0x03
    u8 m_pad4[0x04];   // +0x04..+0x07
};
DECOMP_OFFSET_ASSERT(Rec8, m_tag, 0x02);
DECOMP_OFFSET_ASSERT(Rec8, m_value, 0x03);

// Fixed table of 32 8-byte records followed by the live count.
struct TaggedList {
    Rec8 m_recs[32];   // +0x000..+0x0FF
    s32 m_count;       // +0x100
    int FindMax_939ac0(u8 tag) const;
};
DECOMP_OFFSET_ASSERT(TaggedList, m_count, 0x100);

// Same table layout with a copy-assign helper.
struct TaggedListCopy {
    Rec8 m_recs[32];   // +0x000..+0x0FF
    s32 m_count;       // +0x100
    TaggedListCopy* Assign_9399c0(const TaggedListCopy* other);
};
DECOMP_OFFSET_ASSERT(TaggedListCopy, m_count, 0x100);

// ---------------------------------------------------------------------------
// Seven words.
// ---------------------------------------------------------------------------
struct Words7 {
    s32 m0;   // +0x00
    s32 m4;   // +0x04
    s32 m8;   // +0x08
    s32 mC;   // +0x0C
    s32 m10;  // +0x10
    s32 m14;  // +0x14
    s32 m18;  // +0x18
    Words7* CopyFrom_925800(const Words7* other);
};
DECOMP_OFFSET_ASSERT(Words7, m18, 0x18);

// ---------------------------------------------------------------------------
// Five bytes compared field by field.
// ---------------------------------------------------------------------------
struct Byte5 {
    u8 m0;   // +0x00
    u8 m1;   // +0x01
    u8 m2;   // +0x02
    u8 m3;   // +0x03
    u8 m4;   // +0x04
    int Equals_939d60(const Byte5* other) const;
    bool NotEquals_939da0(const Byte5* other) const;
};
DECOMP_OFFSET_ASSERT(Byte5, m4, 0x04);

// ---------------------------------------------------------------------------
// 32-byte block.
// ---------------------------------------------------------------------------
struct Block32 {
    s32 m_words[8];   // +0x00..+0x1F
};


// ---------------------------------------------------------------------------
// 16-byte element and a vector of them (data at +0x00, count at +0x04):
// removing an element moves the last one into the hole.
// ---------------------------------------------------------------------------
struct Elem16 {
    s32 m0;   // +0x00
    s32 m4;   // +0x04
    s32 m8;   // +0x08
    s32 mC;   // +0x0C
};
DECOMP_OFFSET_ASSERT(Elem16, mC, 0x0C);

struct Vec16 {
    Elem16* m_data;   // +0x00
    s32 m_count;      // +0x04
    void RemoveAt_92c950(int index);
};
DECOMP_OFFSET_ASSERT(Vec16, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Vec16, m_count, 0x04);

// ---------------------------------------------------------------------------
// 8-byte element with a two-word key, searched in a counted vector.
// ---------------------------------------------------------------------------
struct Elem8 {
    s32 m0;   // +0x00
    s32 m4;   // +0x04
};
DECOMP_OFFSET_ASSERT(Elem8, m0, 0x00);
DECOMP_OFFSET_ASSERT(Elem8, m4, 0x04);

struct Vec8 {
    Elem8* m_data;   // +0x00
    s32 m_count;     // +0x04
    int Find_9247a0(const Elem8* key, int start, int end) const;
};
DECOMP_OFFSET_ASSERT(Vec8, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Vec8, m_count, 0x04);

// ---------------------------------------------------------------------------
// 24-byte block.
// ---------------------------------------------------------------------------
struct Block24 {
    s32 m_words[6];   // +0x00..+0x17
};

// ---------------------------------------------------------------------------
// Two triples of words: { a, b, c } stored twice, then sorted.
// ---------------------------------------------------------------------------
struct Triple3x2 {
    s32 m0;    // +0x00
    s32 m4;    // +0x04
    s32 m8;    // +0x08
    s32 mC;    // +0x0C
    s32 m10;   // +0x10
    s32 m14;   // +0x14
    Triple3x2* Init_926b80(int a, int b, int c);
};
DECOMP_OFFSET_ASSERT(Triple3x2, mC, 0x0C);
DECOMP_OFFSET_ASSERT(Triple3x2, m10, 0x10);
DECOMP_OFFSET_ASSERT(Triple3x2, m14, 0x14);


// ---------------------------------------------------------------------------
// Four unsigned words converted to floats.
// ---------------------------------------------------------------------------
struct QuadWords {
    u32 m0;   // +0x00
    u32 m4;   // +0x04
    u32 m8;   // +0x08
    u32 mC;   // +0x0C
    void Convert4_9223f0(float* out);
};
DECOMP_OFFSET_ASSERT(QuadWords, m0, 0x00);
DECOMP_OFFSET_ASSERT(QuadWords, mC, 0x0C);

} // namespace exe_ap
