#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00760000..0x0077ffff leaf helpers (unit exe/exe_ab).
//
// Dense run of tiny whole-program-optimised (/GL + /LTCG) helpers: vtable
// installers, two- and three-word container headers, indexed element
// accessors and float <-> 16-bit packers.  Every function modelled here uses
// the standard __thiscall convention (this in ECX) or plain __cdecl, so each
// one is a member of a small layout struct; the method name carries the
// retail VA so a method can be traced back to its annotation in exe_ab.cpp.
//
// Functions that take arguments in custom registers (LTCG ABI), that use x87
// FCMOV selects, or that write through an unmodelled path are documented in
// exe_ab.cpp instead of being annotated.
// ---------------------------------------------------------------------------

namespace exe_ab {

// ---------------------------------------------------------------------------
// Three-word header: two words plus a flag/capacity word at +0x08.
// 0x80000000 is the usual "empty" sentinel; 0x3FFFFFFF masks the flag off.
// ---------------------------------------------------------------------------
struct Tagged3 {
    u32 m_0;      // +0x00
    u32 m_4;      // +0x04
    u32 m_flags;  // +0x08

    Tagged3* init_767bb0();
    Tagged3* init_767c00();
    Tagged3* init_774710();
    Tagged3* init_7747b0();
    Tagged3* init_7747e0();
    Tagged3* init_774860();
    Tagged3* init_775170();
    Tagged3* init_775250();
    Tagged3* init_775270();
    Tagged3* init_775290();
    Tagged3* init_779190();
    Tagged3* init_779220();
    Tagged3* init_7792b0();
    Tagged3* init_779c70();
    Tagged3* init_779c90();
    Tagged3* init_779cb0();
    Tagged3* init_77b450();
    Tagged3* init_77b850();
    Tagged3* init_77c8f0();
    Tagged3* init_77c920();
    Tagged3* init_77ccd0();
    Tagged3* init_77ccf0();
    Tagged3* init_764e40();
    Tagged3* init_764e70();
    Tagged3* init_764ea0();
    Tagged3* init_764ed0();
    Tagged3* init_765820();
    Tagged3* init_765840();
    Tagged3* init_765860();
    Tagged3* init_765880();
    Tagged3* init_764de0();  // flags = 0xFFFFFFFF
    Tagged3* init_775230();  // flags = 0xFFFFFFFF
    Tagged3* init_775a70();  // flags = 0xFFFFFFFF
    Tagged3* init_775da0(int);  // flags = 0x80000002, buffer at +0x0C
    Tagged3* init_775dc0(int);  // flags = 0x80000040, buffer at +0x0C
    Tagged3* init_775de0(int);  // flags = 0x80000040, buffer at +0x0C
    Tagged3* init_776390(int);  // flags = 0x80000040, buffer at +0x0C
    Tagged3* init_7763b0(int);  // flags = 0x80000020, buffer at +0x0C
    Tagged3* init_7749d0(int, int, int);  // (first, second, cap | 0x80000000)
    Tagged3* init_774a00(int, int, int);
    Tagged3* init_774be0(int, int, int);
    Tagged3* init_775660(int, int, int);
    Tagged3* init_775690(int, int, int);
    Tagged3* init_7756b0(int, int, int);
    int capacity_764f10() const;
    int capacity_764f40() const;
    int capacity_764f70() const;
    int capacity_764fa0() const;
    int capacity_764fd0() const;
    int capacity_765000() const;
    int capacity_765030() const;
    int capacity_774760() const;
    int capacity_7749b0() const;
    int capacity_774c10() const;
    int capacity_774c70() const;
    int capacity_7793c0() const;
    int capacity_7795c0() const;
    int capacity_779610() const;
    int capacity_77b4a0() const;
};
DECOMP_OFFSET_ASSERT(Tagged3, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Tagged3, m_flags, 0x08);
DECOMP_SIZE_ASSERT(Tagged3, 12);

// ---------------------------------------------------------------------------
// Polymorphic objects: a vtable pointer at +0x00.  The many 11-byte
// installers are constructors that take one stack argument (consumed by an
// empty base) and return `this`; the 15-byte ones are __cdecl reset helpers.
// ---------------------------------------------------------------------------
struct VtObj {
    void* m_vfptr;  // +0x00

    VtObj* init_763350(int);
    VtObj* init_763430(int);
    VtObj* init_763720(int);
    VtObj* init_7650d0(int);
    VtObj* init_765380(int);
    VtObj* init_765400(int);
    VtObj* init_765480(int);
    VtObj* init_765510(int);
    VtObj* init_765570(int);
    VtObj* init_7655d0(int);
    VtObj* init_7656d0(int);
    VtObj* init_765c10(int);
    VtObj* init_765c80(int);
    VtObj* init_765d20(int);
    VtObj* init_765d90(int);
    VtObj* init_765e90(int);
    VtObj* init_765f30(int);
    VtObj* init_765f90(int);
    VtObj* init_7660b0(int);
    VtObj* init_766150(int);
    VtObj* init_7661c0(int);
    VtObj* init_766260(int);
    VtObj* init_7663c0(int);
    VtObj* init_766aa0(int);
    VtObj* init_77a7e0();
    VtObj* init_77a810();
    VtObj* clear_779180();
    VtObj* clear_77f420();
    VtObj* clear_77f440();
};
DECOMP_OFFSET_ASSERT(VtObj, m_vfptr, 0x00);
DECOMP_SIZE_ASSERT(VtObj, 4);

void reset_vt_764250(VtObj* p);
void reset_vt_764420(VtObj* p);
void reset_vt_764440(VtObj* p);
void reset_vt_764460(VtObj* p);
void reset_vt_764480(VtObj* p);
void reset_vt_7644f0(VtObj* p);
void reset_vt_7645b0(VtObj* p);
void reset_vt_7645e0(VtObj* p);
void reset_vt_764610(VtObj* p);
void reset_vt_764640(VtObj* p);
void reset_vt_7646b0(VtObj* p);
void reset_vt_7646e0(VtObj* p);
void reset_vt_764710(VtObj* p);
void reset_vt_764790(VtObj* p);
void reset_vt_7647c0(VtObj* p);
void reset_vt_7647f0(VtObj* p);
void reset_vt_764820(VtObj* p);
void reset_vt_7648a0(VtObj* p);
void reset_vt_764a80(VtObj* p);

// ---------------------------------------------------------------------------
// Scalar fields.  DwordField/ByteField/WordField store a value and return
// nothing; the *Ret variants return `this` (the target keeps `mov ecx, eax`).
// ---------------------------------------------------------------------------
struct DwordField {
    u32 m_value;  // +0x00

    void set_762370(u32);
    void set_76ef20(u32);
    void set_774940(u32);
    void set_779100(u32);
    void set_779140(u32);
    void set_779150(u32);
    void set_779300(u32);
    void set_779330(u32);
    void set_779360(u32);
    void set_77c870(u32);
    void set_77c890(u32);
    void set_77c8e0(u32);
};
DECOMP_OFFSET_ASSERT(DwordField, m_value, 0x00);
DECOMP_SIZE_ASSERT(DwordField, 4);

struct ByteField {
    u8 m_value;  // +0x00

    void set_760bb0(u8);
    void set_7623e0(u8);
    void set_762910(u8);
    void set_7698b0(u8);
    void set_76ef30(u8);
    void set_7790d0(u8);
    void set_7790f0(u8);
    void set_779130(u8);
    void set_77f3f0(u8);
    void set_768e10(u8);
    u8* eq_762400(u8*, u8) const;
    u8* eq_762440(u8*, u8) const;
    u8* eq_7698c0(u8*, u8) const;
    u8* eq_77b400(u8*, u8) const;
};
DECOMP_OFFSET_ASSERT(ByteField, m_value, 0x00);
DECOMP_SIZE_ASSERT(ByteField, 1);

struct ByteRet {
    u8 m_value;  // +0x00

    ByteRet* set_764d10(u8);
    ByteRet* set_764d20(u8);
    ByteRet* set_764d30(u8);
    ByteRet* set_768e00(u8);
    ByteRet* set_768e20(u8);
    ByteRet* set_769930(u8);
    ByteRet* set_77b3f0(u8);
};
DECOMP_OFFSET_ASSERT(ByteRet, m_value, 0x00);
DECOMP_SIZE_ASSERT(ByteRet, 1);

struct WordRet {
    u16 m_value;  // +0x00

    WordRet* set_768e70(u16);
    WordRet* set_768ed0(u16);
    u8* eq_7693b0(u8*, u16) const;
};
DECOMP_OFFSET_ASSERT(WordRet, m_value, 0x00);
DECOMP_SIZE_ASSERT(WordRet, 2);

struct WordPair {
    u16 m_type;   // +0x00
    u8 m_pad02[0x0e];
    u16 m_count;  // +0x10

    WordPair* set_768ee0(u16, u16);
    WordPair* init_768f20();
};
DECOMP_OFFSET_ASSERT(WordPair, m_count, 0x10);
DECOMP_SIZE_ASSERT(WordPair, 0x12);

// ---------------------------------------------------------------------------
// Packed 16-bit floats.  The target keeps only the high half of a float's bit
// pattern: a store does the x87 roundtrip and shifts right by 16, a load
// sign-extends, shifts left by 16 and reloads the bits as a float.
// ---------------------------------------------------------------------------
struct HalfFloat3 {
    u8 m_pad00[0x02];
    s16 m_half02;  // +0x02
    float m_f04;   // +0x04
    float m_f08;   // +0x08

    float get_7623a0() const;
    void set_7623b0(float);
    void set_7623c0(float);
    void set_7623d0(float);
};
DECOMP_OFFSET_ASSERT(HalfFloat3, m_half02, 0x02);
DECOMP_OFFSET_ASSERT(HalfFloat3, m_f04, 0x04);
DECOMP_OFFSET_ASSERT(HalfFloat3, m_f08, 0x08);

struct PackedHalf8A {
    u8 m_pad00[0x8a];
    s16 m_half8a;  // +0x8a
    float m_f8c;   // +0x8c
    float m_f90;   // +0x90

    void set_7614f0(float);
    void set_7614e0(float);
    void set_761510(float);
};
DECOMP_OFFSET_ASSERT(PackedHalf8A, m_half8a, 0x8a);
DECOMP_OFFSET_ASSERT(PackedHalf8A, m_f8c, 0x8c);
DECOMP_OFFSET_ASSERT(PackedHalf8A, m_f90, 0x90);

struct PackedWords {
    u8 m_pad00[0xb4];
    s16 m_halfb4;   // +0xb4
    s16 m_halfb6;   // +0xb6
    s16 m_halfb8;   // +0xb8
    u8 m_padba[0x02];
    u8 m_flagbc;    // +0xbc

    float get_762510() const;
    float get_762530() const;
    void set_762550(float);
    void set_762570(float);
    void set_762590(float);
    int get_7625b0() const;
    void set_762ce0(u8);
};
DECOMP_OFFSET_ASSERT(PackedWords, m_halfb4, 0xb4);
DECOMP_OFFSET_ASSERT(PackedWords, m_halfb6, 0xb6);
DECOMP_OFFSET_ASSERT(PackedWords, m_halfb8, 0xb8);
DECOMP_OFFSET_ASSERT(PackedWords, m_flagbc, 0xbc);

struct PackedHalf194 {
    u8 m_pad00[0x194];
    s16 m_half194;  // +0x194
    s16 m_half196;  // +0x196
    s16 m_half198;  // +0x198
    u8 m_idx19a;    // +0x19a
    u8 m_idx19b;    // +0x19b

    float get_762700() const;
    float get_762720() const;
    void set_762740(float);
    void set_762760(float);
    void set_762780(float);
    float table_7627a0() const;
    float table_7627b0() const;
};
DECOMP_OFFSET_ASSERT(PackedHalf194, m_half194, 0x194);
DECOMP_OFFSET_ASSERT(PackedHalf194, m_half196, 0x196);
DECOMP_OFFSET_ASSERT(PackedHalf194, m_half198, 0x198);
DECOMP_OFFSET_ASSERT(PackedHalf194, m_idx19a, 0x19a);
DECOMP_OFFSET_ASSERT(PackedHalf194, m_idx19b, 0x19b);

// Float at +0x1C (0x7691d0).
struct Float1C {
    u8 m_pad00[0x1c];
    float m_value;  // +0x1c
    void set_7691d0(float);
};

// Index-driven table lookups: a byte index selects a float from a .rdata table.
struct TableIndex {
    u8 m_index;  // +0x00
    float lookup_760dd0() const;
};

struct TableIndex4 {
    u8 m_pad00[0x04];
    u8 m_index;  // +0x04
    float lookup_76eff0() const;
};

// ---------------------------------------------------------------------------
// Indexed element accessors.  Each span struct holds a base pointer (and, for
// the end-relative ones, a count) and reproduces one stride family.
// ---------------------------------------------------------------------------
struct Elem8 {
    int a, b;
};
struct Elem12 {
    int w[3];
};
struct Elem16 {
    int w[4];
};
struct Elem28 {
    int w[7];
};
struct Elem48 {
    int w[12];
};
struct Elem112 {
    int w[28];
};

struct Span4 {
    int* m_data;  // +0x00

    int* at_768e30(int);
    int* at_76a570(int);
    int* at_76a590(int);
    int* at_76ef90(int);
    int* at_77c940(int);
    int* at_779dd0(int);
};
DECOMP_OFFSET_ASSERT(Span4, m_data, 0x00);

struct Span8 {
    Elem8* m_data;  // +0x00
    int m_count;    // +0x04

    Elem8* at_774810(int);
    Elem8* at_7791c0(int);
    Elem8* end_7791f0();
};
DECOMP_OFFSET_ASSERT(Span8, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Span8, m_count, 0x04);

struct Span12 {
    Elem12* m_data;  // +0x00

    Elem12* at_7792e0(int);
    Elem12* at_7748a0(int);
    Elem12* at_7748b0(int);
};
DECOMP_OFFSET_ASSERT(Span12, m_data, 0x00);

struct Span16 {
    Elem16* m_data;  // +0x00

    Elem16* at_767bd0(int);
};
DECOMP_OFFSET_ASSERT(Span16, m_data, 0x00);

struct Span16x28 {
    u8 m_pad00[0x28];
    Elem16* m_data;  // +0x28

    Elem16* at_77bd20(int);
};
DECOMP_OFFSET_ASSERT(Span16x28, m_data, 0x28);

struct Span28 {
    Elem28* m_data;  // +0x00
    int m_count;     // +0x04

    Elem28* back_779270();
    Elem28* at_779250(int);
};
DECOMP_OFFSET_ASSERT(Span28, m_count, 0x04);

struct Span48 {
    Elem48* m_data;  // +0x00

    Elem48* at_779e20(int);
};
DECOMP_OFFSET_ASSERT(Span48, m_data, 0x00);

struct Span112 {
    Elem112* m_data;  // +0x00

    Elem112* at_774740(int);
};
DECOMP_OFFSET_ASSERT(Span112, m_data, 0x00);

struct Span4Count {
    int* m_data;  // +0x00
    int m_count;  // +0x04

    int* end_77ed40();
};
DECOMP_OFFSET_ASSERT(Span4Count, m_count, 0x04);

struct ByteSpan {
    u8* m_data;  // +0x00

    u8* add_7753f0(int);
    u8* add_775400(int);
};
DECOMP_OFFSET_ASSERT(ByteSpan, m_data, 0x00);

// Free helpers that were emitted out of line.
int sum_774890(int a, int b);
int sum_774cf0(int a, int b);
int sum_774d00(int a, int b);
int sum_779650(int a, int b);
int xor3_774830(int a, int b, int c);

// ---------------------------------------------------------------------------
// Misc small members that live at a fixed offset of an otherwise opaque
// object; each struct models exactly the fields its functions touch.
// ---------------------------------------------------------------------------
struct ByteAt2A {
    u8 m_pad00[0x2a];
    u8 m_value;  // +0x2a

    void set_7627c0(u8);
};

struct XorHash {
    u8 m_pad00[0x04];
    u32 m_4;  // +0x04
    u32 m_8;  // +0x08

    int hash_774920(int) const;
};
DECOMP_OFFSET_ASSERT(XorHash, m_4, 0x04);
DECOMP_OFFSET_ASSERT(XorHash, m_8, 0x08);

struct PairCompare {
    u32 m_0;  // +0x00
    u8 m_pad04[0x08];
    u32 m_c;  // +0x0c

    u8* test_7746b0(u8*) const;
    u8* test_7746d0(u8*) const;
    u8* test_7746f0(u8*) const;
};
DECOMP_OFFSET_ASSERT(PairCompare, m_c, 0x0c);

struct OffsetC {
    u8 m_pad00[0x0c];
    u8 m_value;  // +0x0c
};

u8* test_774610(u8* out, const OffsetC* p, int v);

// ---------------------------------------------------------------------------
// Byte-flag objects and small fixed-offset views used by the remaining
// one- and two-instruction helpers.
// ---------------------------------------------------------------------------
struct FlagAt126 {
    u8 m_pad00[0x126];
    u8 m_flag;  // +0x126
    u8* ne_7634f0(u8*) const;
};

struct FlagAt9A {
    u8 m_pad00[0x9a];
    u8 m_flag;  // +0x9a
    u8* ne_7635d0(u8*) const;
};

struct FlagAtE9 {
    u8 m_pad00[0xe9];
    u8 m_flag;  // +0xe9
    int ne_ff_761490() const;
};

struct FlagAt09 {
    u8 m_pad00[0x09];
    u8 m_flag;  // +0x09
    int ne_ff_762600() const;
};

struct FloatAtCC {
    u8 m_pad00[0xcc];
    float m_value;  // +0xcc
    void get_763280(float*) const;
};

struct WordAt6 {
    u8 m_pad00[0x06];
    u16 m_value;  // +0x06
    int mask_765180() const;
};

struct InitWords {
    u32 m_0;  // +0x00
    u16 m_4;  // +0x04
    u16 m_6;  // +0x06

    InitWords* init_765160();
};
DECOMP_OFFSET_ASSERT(InitWords, m_4, 0x04);
DECOMP_OFFSET_ASSERT(InitWords, m_6, 0x06);

struct CountAt8 {
    u8 m_pad00[0x08];
    int m_count;  // +0x08
    u8* le_775210(u8*, int) const;
};

struct ByteAt0E {
    u8 m_pad00[0x0e];
    u8 m_value;  // +0x0e
};
DECOMP_OFFSET_ASSERT(ByteAt0E, m_value, 0x0e);

int first_779c60(const ByteAt0E* p);

struct CountAt1C {
    u8 m_pad00[0x1c];
    u8 m_value;  // +0x1c
};
DECOMP_OFFSET_ASSERT(CountAt1C, m_value, 0x1c);

u8* le_775a50(u8* out, const CountAt1C* p, int v);

struct FloatAdd {
    u8 m_pad00[0x14];
    float m_a;  // +0x14
    u8 m_pad18[0x08];
    float m_b;  // +0x20

    void add_76c210(float);
};
DECOMP_OFFSET_ASSERT(FloatAdd, m_a, 0x14);
DECOMP_OFFSET_ASSERT(FloatAdd, m_b, 0x20);

// Absolute value helpers (all identical x87 sequences, distinct symbols).
float fabs_76ade0(float);
float fabs_76c190(float);
float fabs_76f510(float);
float fabs_77bb80(float);
float fabs_77f5d0(float);

// ---------------------------------------------------------------------------
// Remaining container/node shapes.
// ---------------------------------------------------------------------------
struct Word4Rec {  // 0x76eee0: {u16, u16, u32, u32, u32}
    u16 m_0;  // +0x00
    u16 m_2;  // +0x02
    u32 m_4;  // +0x04
    u32 m_8;  // +0x08
    u32 m_c;  // +0x0c
    void init_76eee0(u32, u32, u32, u16);
};
DECOMP_OFFSET_ASSERT(Word4Rec, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Word4Rec, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Word4Rec, m_c, 0x0c);

struct Int12 {  // 0x7743b0: ten-word configuration record
    int m_0;   // +0x00
    int m_4;   // +0x04
    int m_8;   // +0x08
    int m_c;   // +0x0c
    int m_10;  // +0x10
    int m_14;  // +0x14
    int m_18;  // +0x18
    int m_1c;  // +0x1c
    int m_20;  // +0x20
    int m_24;  // +0x24
    Int12* init_7743b0();
};
DECOMP_OFFSET_ASSERT(Int12, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Int12, m_24, 0x24);
DECOMP_SIZE_ASSERT(Int12, 0x28);

struct RefObj {
    u8 m_pad00[0x94];
    u32 m_refs;  // +0x94
};
DECOMP_OFFSET_ASSERT(RefObj, m_refs, 0x94);

struct Attacher {
    RefObj* m_p;  // +0x00
    Attacher* attach_774400(RefObj*);
};
DECOMP_OFFSET_ASSERT(Attacher, m_p, 0x00);

struct SlotTable {  // 0x774900: { ..., u8 index @0x1a, void* slots[] @0x04 }
    u8 m_pad00[0x04];
    u32 m_slots[5];  // +0x04
    u16 m_pad18;      // +0x18
    u8 m_index;       // +0x1a
    u8 m_pad1b;
    int slot_774900() const;
};
DECOMP_OFFSET_ASSERT(SlotTable, m_index, 0x1a);

struct SlotOwner {  // 0x774910
    u8 m_pad00[0x30];
    SlotTable* m_owner;  // +0x30
    int slot_774910() const;
};
DECOMP_OFFSET_ASSERT(SlotOwner, m_owner, 0x30);

struct MaskWord4 {
    u8 m_pad00[0x04];
    u32 m_value;  // +0x04
    int mask_7751f0() const;
};
DECOMP_OFFSET_ASSERT(MaskWord4, m_value, 0x04);

struct Pair8 {
    int a;  // +0x00
    int b;  // +0x04
};
struct Span8Field {
    Pair8* m_data;  // +0x00
    int at_775200(int) const;
};
DECOMP_OFFSET_ASSERT(Span8Field, m_data, 0x00);

// 0x77eed0: {int, int} stored from two arguments.
struct PairSet {
    int m_a;  // +0x00
    int m_b;  // +0x04
    void set_77eed0(int, int);
};
DECOMP_OFFSET_ASSERT(PairSet, m_b, 0x04);

// 0x77edb0: three counters bumped by three arguments.
struct Counters3 {
    u8 m_pad00[0x04];
    u32 m_4;   // +0x04
    u32 m_8;   // +0x08
    u32 m_c;   // +0x0c
    void add_77edb0(int, int, int);
};
DECOMP_OFFSET_ASSERT(Counters3, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Counters3, m_c, 0x0c);

// 0x77eee0: { void* data; } with void* data[] indexed by a byte index.
struct IndexedStore {
    u32* m_data;  // +0x00
    void store_77eee0(u8, u32);
};
DECOMP_OFFSET_ASSERT(IndexedStore, m_data, 0x00);

// 0x77d000 / 0x77c990: float/word initialisers.
struct Floats2At8 {
    u8 m_pad00[0x08];
    float m_a;  // +0x08
    float m_b;  // +0x0c
    Floats2At8* init_77d000();
};
DECOMP_OFFSET_ASSERT(Floats2At8, m_a, 0x08);

struct QuadZero {
    u32 m_0;  // +0x00
    u32 m_4;  // +0x04
    u32 m_8;  // +0x08
    u32 m_c;  // +0x0c
    void init_77c990();
};
DECOMP_OFFSET_ASSERT(QuadZero, m_c, 0x0c);

// 0x77d6e0: four {0,0,0x80000000} triples at +0x10.
struct QuadTriple {
    u8 m_pad00[0x10];
    u32 m_w[12];  // +0x10..+0x3f
    QuadTriple* init_77d6e0();
};
DECOMP_OFFSET_ASSERT(QuadTriple, m_w, 0x10);

// 0x7790a0: seven zeroed words at +0x00..+0x18.
struct SevenWords {
    u32 m_w[7];  // +0x00..+0x18
    SevenWords* init_7790a0();
};
DECOMP_OFFSET_ASSERT(SevenWords, m_w, 0x00);

// 0x776580/0x776590: vtable + zeroed word.
struct VtZero {
    void* m_vfptr;  // +0x00
    u32 m_value;    // +0x04
    VtZero* init_776580();
    VtZero* init_776590();
};
DECOMP_OFFSET_ASSERT(VtZero, m_value, 0x04);

// 0x77b880: push_back over a 4-byte element vector.
struct Vector4 {
    u32* m_data;  // +0x00
    int m_size;   // +0x04
    u32& at(int i) { return m_data[i]; }
    void push_77b880(const u32*);
};
DECOMP_OFFSET_ASSERT(Vector4, m_size, 0x04);

// 0x76f390: push_back over a 4-byte element vector.
struct Vector4b {
    u32* m_data;  // +0x00
    int m_size;   // +0x04
    void push_76f390(const u32*);
};
DECOMP_OFFSET_ASSERT(Vector4b, m_size, 0x04);

// ---------------------------------------------------------------------------
// Word/byte record initialisers and small state queries.
// ---------------------------------------------------------------------------
struct InitWords2 {  // 0x760940
    u32 m_0;  // +0x00
    u16 m_4;  // +0x04
    u16 m_6;  // +0x06
    u32 m_8;  // +0x08
    u16 m_c;  // +0x0c
    u16 m_e;  // +0x0e
    InitWords2* init_760940();
};
DECOMP_OFFSET_ASSERT(InitWords2, m_8, 0x08);
DECOMP_OFFSET_ASSERT(InitWords2, m_e, 0x0e);

struct KindState {  // 0x761ad0 / 0x761af0
    u8 m_pad00[0xe8];
    u8 m_kind;         // +0xe8
    u8 m_padE9[0x1f8 - 0xe9];
    int m_value;       // +0x1f8
    int get_761ad0() const;
    int get_761af0() const;
};
DECOMP_OFFSET_ASSERT(KindState, m_kind, 0xe8);
DECOMP_OFFSET_ASSERT(KindState, m_value, 0x1f8);

// 0x767e20: byte at +0x1C, optional child at +0x30 (its flag lives at +0x13).
struct Child13 {
    u8 m_pad00[0x13];
    u8 m_flag;  // +0x13
};

struct Node1C {
    u8 m_pad00[0x1c];
    u8 m_value;  // +0x1c
    u8 m_pad1d[0x30 - 0x1d];
    Child13* m_child;  // +0x30
    void set_767e20(u8);
};
DECOMP_OFFSET_ASSERT(Node1C, m_value, 0x1c);
DECOMP_OFFSET_ASSERT(Node1C, m_child, 0x30);

struct InnerC8;

// 0x767fa0: owner at +0x14 / +0x18; the result is each owner's +0xC8 slot.
struct Owner18 {
    u8 m_pad00[0x14];
    InnerC8* m_a;  // +0x14
    InnerC8* m_b;  // +0x18
    InnerC8* get_767fa0() const;
};
DECOMP_OFFSET_ASSERT(Owner18, m_a, 0x14);
DECOMP_OFFSET_ASSERT(Owner18, m_b, 0x18);

// 0x767350: pointer slots at +0x04 / +0x08, each object has a member at +0xC8.
struct InnerC8 {
    u8 m_pad00[0x20];
    u16 m_flags;  // +0x20
    u8 m_pad22[0xc8 - 0x22];
    InnerC8* m_owner;  // +0xc8
    u8 m_padCC[0xe8 - 0xcc];
    u8 m_kind;  // +0xe8
};
DECOMP_OFFSET_ASSERT(InnerC8, m_flags, 0x20);
DECOMP_OFFSET_ASSERT(InnerC8, m_owner, 0xc8);
DECOMP_OFFSET_ASSERT(InnerC8, m_kind, 0xe8);

struct Holder48 {
    u8 m_pad00[0x04];
    InnerC8* m_a;  // +0x04
    InnerC8* m_b;  // +0x08
    InnerC8* get_767350() const;
};
DECOMP_OFFSET_ASSERT(Holder48, m_a, 0x04);
DECOMP_OFFSET_ASSERT(Holder48, m_b, 0x08);

// 0x767be0: byte subtraction into +0x10.
struct Sub10 {
    u8 m_base;  // +0x00
    u8 m_pad01[0x0f];
    u8 m_value;  // +0x10
    void set_767be0(u8);
};

// 0x767d30: two 4-word blocks at +0x20 / +0x30 and a float at +0x44.
struct Blk4 {
    int w[4];
};
struct Mix44 {
    u8 m_pad00[0x20];
    Blk4 m_a;   // +0x20
    Blk4 m_b;   // +0x30
    u8 m_pad40[0x04];
    float m_f;  // +0x44
    void set_767d30(const Blk4*, const Blk4*, float);
};
DECOMP_OFFSET_ASSERT(Mix44, m_b, 0x30);
DECOMP_OFFSET_ASSERT(Mix44, m_f, 0x44);

// 0x769770: 8-word block at +0x20, 4-word block at +0x30.
struct Blk8 {
    int w[8];
};
struct Mix3C {
    u8 m_pad00[0x20];
    Blk8 m_a;  // +0x20 (the 4-word tail at +0x30 is re-copied below)
    void set_769770(const Blk8*, const Blk4*);
};
DECOMP_OFFSET_ASSERT(Mix3C, m_a, 0x20);

// 0x767880: keyed 16-byte records.
struct FindRec16 {
    int m_key;  // +0x00
    int m_pad04;
    int m_a;  // +0x08
    int m_b;  // +0x0c
};
struct FindTable {
    u8 m_pad00[0x7c];
    FindRec16* m_data;  // +0x7c
    int m_count;        // +0x80
    void set_767880(int, int, int);
};
DECOMP_OFFSET_ASSERT(FindTable, m_data, 0x7c);
DECOMP_OFFSET_ASSERT(FindTable, m_count, 0x80);

// 16-byte element copies.
void copy16_762680(Elem16* dst, const Elem16* src, int n);
void copy16_guarded_7626c0(Elem16* dst, int n, const Elem16* src);
void copy4_76a630(int* dst, const int* src, int n);
void copy4_76a6b0(int* dst, const int* src, int n);
void fill4_76a600(int* dst, int n, const int* value);

// 0x76a8d0: pop-and-swap erase.
struct EraseVec {
    int* m_data;  // +0x00
    int m_size;   // +0x04
    void erase_76a8d0(int);
};
DECOMP_OFFSET_ASSERT(EraseVec, m_size, 0x04);

// 0x76f590: compare member 0xD0 of two objects.
struct ObjD0 {
    u8 m_pad00[0xd0];
    u32 m_value;  // +0xd0
};
u8* test_76f590(u8* out, const ObjD0* a, const ObjD0* b);

// ---------------------------------------------------------------------------
// Polymorphic records with extra fields.
// ---------------------------------------------------------------------------
struct VtHalfBase {  // 0x760010 family: vtable at 0, packed half-float at +0x11E
    void* m_vfptr;  // +0x00
    u8 m_pad04[0x11e - 0x04];
    s16 m_half;  // +0x11e
    VtHalfBase(int);
};
struct VtHalf_760010 : VtHalfBase {
    VtHalf_760010(int);
};
struct VtHalf_7600b0 : VtHalfBase {
    VtHalf_7600b0(int);
};
struct VtHalf_760160 : VtHalfBase {
    VtHalf_760160(int);
};
DECOMP_OFFSET_ASSERT(VtHalfBase, m_half, 0x11e);

void reset_vt_7648c0(VtHalfBase* p, int arg);
void reset_vt_764900(VtHalfBase* p, int arg);
void reset_vt_764940(VtHalfBase* p, int arg);
void reset_vt_764980(VtHalfBase* p, int arg);
void reset_vt_7649c0(VtHalfBase* p, int arg);
void reset_vt_764a00(VtHalfBase* p, int arg);
void reset_vt_764a40(VtHalfBase* p, int arg);

struct VtWord {  // 0x77a6f0
    void* m_vfptr;  // +0x00
    u16 m_pad04;
    u16 m_word06;  // +0x06
    u32 m_pad08;
    u32 m_value0c;  // +0x0c
    VtWord* init_77a6f0();
};
DECOMP_OFFSET_ASSERT(VtWord, m_word06, 0x06);
DECOMP_OFFSET_ASSERT(VtWord, m_value0c, 0x0c);

struct Vt5 {  // 0x77b600
    void* m_vfptr;  // +0x00
    u32 m_w[5];     // +0x04..+0x14
    Vt5* init_77b600();
};
DECOMP_OFFSET_ASSERT(Vt5, m_w, 0x04);

struct VtFloat80 {  // 0x77b680
    void* m_vfptr;  // +0x00
    u8 m_pad04[0x28 - 0x04];
    u32 m_zero28;  // +0x28
    u8 m_pad2c[0x80 - 0x2c];
    float m_f80;  // +0x80
    VtFloat80* init_77b680();
};
DECOMP_OFFSET_ASSERT(VtFloat80, m_zero28, 0x28);
DECOMP_OFFSET_ASSERT(VtFloat80, m_f80, 0x80);

struct VtType {  // 0x769950
    u16 m_type;  // +0x00
    u8 m_flag;   // +0x02
    u8 m_pad03;
    u8 m_pad04[0x08];
    float m_f;  // +0x0c
    VtType* init_769950();
};
DECOMP_OFFSET_ASSERT(VtType, m_f, 0x0c);

// 0x77c960: 3-component dot product.
struct Vec3f {
    float m_x;  // +0x00
    float m_y;  // +0x04
    float m_z;  // +0x08
    float dot_77c960(const float*) const;
};
DECOMP_OFFSET_ASSERT(Vec3f, m_z, 0x08);

// 0x775300: append n elements of 0x70 bytes and return the old tail slot.
struct Vec112 {
    Elem112* m_data;  // +0x00
    int m_count;      // +0x04
    Elem112* push_775300(int);
};
DECOMP_OFFSET_ASSERT(Vec112, m_count, 0x04);

// Fill loops over 4-byte elements (value loaded once from memory).
void fill4_77b4c0(int* dst, int n, const int* value);
void fill4_77ed50(int* dst, int n, const int* value);
void fill4_77ed80(int* dst, int n, const int* value);

// 0x50-byte record copies built from 16-byte blocks (a 4-word struct copy is
// four scalar moves; an 8-word struct copy would become rep movsd).
struct Rec50 {
    Blk4 m_blk[5];  // +0x00..+0x4c
    Rec50* copy_7631f0(const Rec50*);
};
DECOMP_OFFSET_ASSERT(Rec50, m_blk, 0x00);

// 0x76aae0: same 0x50-byte copy but the word at +0x1C is not copied.
struct Blk12 {
    int w[3];
};
struct Rec50b {
    Blk4 m_a;      // +0x00
    Blk12 m_b;     // +0x10
    u32 m_skip1c;  // +0x1c
    Blk4 m_c;      // +0x20
    Blk4 m_d;      // +0x30
    Blk4 m_e;      // +0x40
    Rec50b* copy_76aae0(const Rec50b*);
};
DECOMP_OFFSET_ASSERT(Rec50b, m_skip1c, 0x1c);
DECOMP_OFFSET_ASSERT(Rec50b, m_c, 0x20);
DECOMP_OFFSET_ASSERT(Rec50b, m_e, 0x40);

struct Rec30 {
    Blk4 m_blk[3];  // +0x00..+0x2c
    Rec30* copy_76a7e0(const Rec30*);
};
DECOMP_OFFSET_ASSERT(Rec30, m_blk, 0x00);

// 8-byte element guarded copy (0x779ea0).
void copy8_guarded_779ea0(Elem8* dst, int n, const Elem8* src);

// 16-byte element copy over an indexed array (0x77bd30).
struct Vec16At28 {
    u8 m_pad00[0x28];
    Elem16* m_data;  // +0x28
    void copy_77bd30(int from, int n, const Elem16* src);
};
DECOMP_OFFSET_ASSERT(Vec16At28, m_data, 0x28);

// 0x76a5a0: linear search for a 4-byte value.
struct SearchVec {
    int* m_data;  // +0x00
    int m_count;  // +0x04
    int find_76a5a0(const int* value, int start, int n) const;
};
DECOMP_OFFSET_ASSERT(SearchVec, m_count, 0x04);

// 0x76a8b0 / 0x776a00: chained comparisons.
struct Obj14 {
    u8 m_pad00[0x14];
    u32 m_value;  // +0x14
};
u8* __stdcall test_76a8b0(u8* out, const Obj14* a, const Obj14* b);

struct ObjD0b {
    u8 m_pad00[0xd0];
    u32 m_value;  // +0xd0
};
struct Ptr0 {
    ObjD0b* m_p;  // +0x00
};
struct Ptr4C {
    u8 m_pad00[0x4c];
    Ptr0* m_p;  // +0x4c
};
u8* test_776a00(u8* out, const Ptr4C* a, const Ptr4C* b);

// 0x767ea0: optional node comparison.
struct Node24 {
    u8 m_pad00[0x24];
    u32 m_key;  // +0x24
};
struct Chain18 {
    u8 m_pad00[0x08];
    Node24* m_node;  // +0x08
};
struct Holder18x {
    u8 m_pad00[0x14];
    Chain18* m_chain;  // +0x14
    u32 m_value;       // +0x18
    u8* test_767ea0(u8*) const;
};
DECOMP_OFFSET_ASSERT(Holder18x, m_chain, 0x14);
DECOMP_OFFSET_ASSERT(Holder18x, m_value, 0x18);

// 0x7693f0: vtable + word + zero.
struct VtWord8 {
    void* m_vfptr;  // +0x00
    u16 m_pad04;
    u16 m_word06;  // +0x06
    u32 m_value08;  // +0x08
    VtWord8* init_7693f0();
};
DECOMP_OFFSET_ASSERT(VtWord8, m_word06, 0x06);
DECOMP_OFFSET_ASSERT(VtWord8, m_value08, 0x08);

// 0x76f000: byte field scaled by a double constant.
struct ScaleByte {
    u8 m_pad00[0x05];
    u8 m_count;  // +0x05
    float get_76f000() const;
};

// 0x775150: byte count * signed index + word stride * 0x20 + 0x30.
struct Grid48 {
    u8 m_pad00[0x06];
    u16 m_stride;  // +0x06
    u8 m_pad08[0x02];
    u8 m_elem;  // +0x0a
    u8* at_775150(s16) const;
};
DECOMP_OFFSET_ASSERT(Grid48, m_stride, 0x06);
DECOMP_OFFSET_ASSERT(Grid48, m_elem, 0x0a);

// 0x779730: fixed record initialiser (four stack arguments).
struct Rec10 {
    u8 m_0;    // +0x00
    u8 m_1;    // +0x01
    u8 m_2;    // +0x02
    u8 m_pad03;
    u16 m_4;   // +0x04
    u16 m_6;   // +0x06
    u8 m_pad08[0x08];
    u16 m_10;  // +0x10
    u16 m_pad12;
    u32 m_14;  // +0x14
    u32 m_18;  // +0x18
    u32 m_1c;  // +0x1c
    u32 m_20;  // +0x20
    Rec10* init_779730(u8, u8, u32, u8);
    Rec10* init_779770(u32);
};
DECOMP_OFFSET_ASSERT(Rec10, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Rec10, m_6, 0x06);
DECOMP_OFFSET_ASSERT(Rec10, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Rec10, m_14, 0x14);
DECOMP_OFFSET_ASSERT(Rec10, m_18, 0x18);

// 0x760d50: copy a 3-block span, a 4-word block and a float out of a source.
struct SrcD50 {
    u8 m_pad00[0x04];
    float m_f;  // +0x04
    u8 m_pad08[0x08];
    Blk4 m_b;     // +0x10
    Blk4 m_a[3];  // +0x20..+0x4c
};
struct Dst50 {
    u8 m_pad00[0x50];
    Blk4 m_a[3];  // +0x50..+0x7c
    Blk4 m_b;     // +0x80
    float m_f;    // +0x90
    void set_760d50(const SrcD50*);
};
DECOMP_OFFSET_ASSERT(Dst50, m_b, 0x80);
DECOMP_OFFSET_ASSERT(Dst50, m_f, 0x90);

// 0x760b70: zero a 12-float block then store three parameters.
struct Floats12 {
    float m_f[12];  // +0x00..+0x2c
};
DECOMP_OFFSET_ASSERT(Floats12, m_f, 0x00);

// 0x77f340: two Vec4 blocks filled from one float scaled by two doubles.
struct Vec4f {
    float x, y, z, w;
    void set(float v) {
        x = v;
        y = v;
        z = v;
        w = v;
    }
};
struct VecStore {
    u8 m_pad00[0x30];
    Vec4f m_a;  // +0x30
    Vec4f m_b;  // +0x40
    void set_77f340(float);
};
DECOMP_OFFSET_ASSERT(VecStore, m_a, 0x30);
DECOMP_OFFSET_ASSERT(VecStore, m_b, 0x40);

// 0x77b710 / 0x77b750 / 0x77b790: fixed record initialisers.
struct Rec8 {
    u8 m_0;    // +0x00
    u8 m_1;    // +0x01
    u8 m_2;    // +0x02
    u8 m_pad03;
    u16 m_4;   // +0x04
    u16 m_6;   // +0x06
    u8 m_pad08[0x08];
    u32 m_10;  // +0x10
    u32 m_14;  // +0x14
    u32 m_18;  // +0x18
    u32 m_1c;  // +0x1c
    u8 m_pad20[0x10];
    u32 m_30;  // +0x30
    Rec8* init_77b710(u8, u16);
    Rec8* init_77b750(u32);
    Rec8* init_77b790(u32, const Rec8*);
};
DECOMP_OFFSET_ASSERT(Rec8, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Rec8, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Rec8, m_14, 0x14);
DECOMP_OFFSET_ASSERT(Rec8, m_18, 0x18);
DECOMP_OFFSET_ASSERT(Rec8, m_1c, 0x1c);
DECOMP_OFFSET_ASSERT(Rec8, m_30, 0x30);

// 0x7752C0: pop-and-swap erase over 0x70-byte elements.
struct Vec112b {
    Elem112* m_data;  // +0x00
    int m_count;      // +0x04
    void erase_7752c0(int);
};
DECOMP_OFFSET_ASSERT(Vec112b, m_count, 0x04);

// 0x76C360: vtable + x87 state record.
struct Rec65 {
    void* m_vfptr;  // +0x00
    u16 m_pad04;
    u16 m_6;   // +0x06
    u32 m_8;   // +0x08
    u32 m_c;   // +0x0c
    u8 m_10;   // +0x10
    u8 m_pad11[0x03];
    float m_14;  // +0x14
    float m_18;  // +0x18
    u32 m_pad1c;
    float m_20;  // +0x20
    float m_24;  // +0x24
    u32 m_28;    // +0x28
    Rec65* init_76c360(u32);
};
DECOMP_OFFSET_ASSERT(Rec65, m_6, 0x06);
DECOMP_OFFSET_ASSERT(Rec65, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Rec65, m_14, 0x14);
DECOMP_OFFSET_ASSERT(Rec65, m_20, 0x20);
DECOMP_OFFSET_ASSERT(Rec65, m_24, 0x24);
DECOMP_OFFSET_ASSERT(Rec65, m_28, 0x28);

// 0x775ab0: next index whose key is not -1.
struct FreeList {
    Elem8* m_data;  // +0x00
    u32 m_pad04;
    int m_count;    // +0x08
    int next_775ab0(int) const;
};
DECOMP_OFFSET_ASSERT(FreeList, m_count, 0x08);

struct SmallInit {
    u16 m_type;  // +0x00
    u8 m_flag02;  // +0x02
    u8 m_pad03;
    u8 m_flag04;  // +0x04

    SmallInit* set_769450();
    SmallInit* set_769460();
    SmallInit* set_7699b0();
    SmallInit* set_76c020();
    SmallInit* set_76c030();
    SmallInit* set_76c040();
    SmallInit* set_76c050();
    SmallInit* set_76c060();
    SmallInit* set_76c070();
    SmallInit* set_77ff70();
    SmallInit* set_77ff80();
};

struct SmallInitA {
    u16 m_type;  // +0x00
    u8 m_flag02;  // +0x02
    u8 m_pad03;
    u16 m_w04;  // +0x04
    u16 m_w06;  // +0x06

    SmallInitA* init_77ffa0();
};
DECOMP_OFFSET_ASSERT(SmallInit, m_type, 0x00);

struct KindInit {
    u8 m_kind;   // +0x00
    u8 m_pad01[0x03];
    u8 m_flag;   // +0x04
    u8 m_pad05[0x03];
    u32 m_value;  // +0x08

    KindInit* init_762850();
};
DECOMP_OFFSET_ASSERT(KindInit, m_flag, 0x04);
DECOMP_OFFSET_ASSERT(KindInit, m_value, 0x08);

// ---------------------------------------------------------------------------
// Two-word header whose second word is a size/count that many helpers reset.
// ---------------------------------------------------------------------------
struct Pair2 {
    u32 m_0;  // +0x00
    u32 m_4;  // +0x04
    void set_7753b0(u32);

    void reset_7658c0();
    void reset_7658d0();
    void reset_7658e0();
    void reset_7658f0();
    void reset_765900();
    void reset_765910();
    void reset_765920();
    void reset_7752b0();
    void reset_775840();
    void reset_775850();
    void reset_775860();
    void reset_779cd0();
    void reset_779ff0();
    void reset_77a000();
    void reset_77b870();
};
DECOMP_OFFSET_ASSERT(Pair2, m_4, 0x04);
DECOMP_SIZE_ASSERT(Pair2, 8);

}  // namespace exe_ab
