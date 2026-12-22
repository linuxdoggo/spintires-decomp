#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00740000..0x0075ffff leaf helpers (unit exe/exe_aa).
//
// This range is dense and dominated by very small container/accessor members
// that repeat byte-for-byte across unrelated classes (the linker did not fold
// them). Each struct below is one layout shape; the lettered/numbered methods
// are the individual sites, each annotated with its VA in exe_aa.cpp. The
// suffix of a method name is the low 16 bits of its VA.
//
// SpinTires.exe has no PE .reloc section: every data reference (vtable, float
// constant, global) is pinned with an explicit
// `// RELOC: <off> DIR32 <symbol>` annotation in exe_aa.cpp.
// ---------------------------------------------------------------------------

namespace exe_aa {

struct Allocator {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void Free(void* ptr, int size);
};

union FloatBits {
    float m_f;
    s32 m_i;
    u16 m_w[2];
};

struct Record48 {
    s32 m_id;           // +0x00
    u8 m_pad04[0x2c];   // +0x04
};
DECOMP_OFFSET_ASSERT(Record48, m_id, 0x00);

struct Mask94 {
    u8 m_pad00[0x94];   // +0x00
    u32 m94;            // +0x94
};
DECOMP_OFFSET_ASSERT(Mask94, m94, 0x94);

struct WordSource {
    u16 m0;             // +0x00
    u16 m2;             // +0x02
};
DECOMP_OFFSET_ASSERT(WordSource, m2, 0x02);

struct Node26 {
    u16 m_key;          // +0x00
    u8 m_pad02[0x0a];    // +0x02
    Node26* m_next;     // +0x0c
    u8 m_pad10[0x04];    // +0x10
    Node26* m_next2;    // +0x14
    u8 m_pad18[0x0e];   // +0x18
    u8 m26;             // +0x26
};
DECOMP_OFFSET_ASSERT(Node26, m_next, 0x0c);
DECOMP_OFFSET_ASSERT(Node26, m_next2, 0x14);
DECOMP_OFFSET_ASSERT(Node26, m26, 0x26);

struct Set2Obj {
    u8 m_pad00[0x38];   // +0x00
    s32 m38;            // +0x38
    s32 m3c;            // +0x3c
};
DECOMP_OFFSET_ASSERT(Set2Obj, m38, 0x38);
DECOMP_OFFSET_ASSERT(Set2Obj, m3c, 0x3c);

// ---------------------------------------------------------------------------
// Vec4View
// ---------------------------------------------------------------------------
struct Vec4View {
    s32* m_data;           // +0x00
    s32* At_9070(int index);
    s32* At_9080(int index);
    s32* At_9110(int index);
    s32* At_9120(int index);
    s32* At_91c0(int index);
    s32* At_9240(int index);
    s32* At_92c0(int index);
    s32* At_9340(int index);
    s32* At_93c0(int index);
    s32* At_9440(int index);
    s32* At_94c0(int index);
    s32* At_9540(int index);
    s32* At_95c0(int index);
    s32* At_9640(int index);
    s32* At_96c0(int index);
    s32* At_9740(int index);
    s32* At_97c0(int index);
    s32* At_9840(int index);
    s32* At_9850(int index);
    s32* At_98b0(int index);
    s32* At_9900(int index);
    s32* At_9910(int index);
    s32* At_9990(int index);
    s32* At_9ac0(int index);
    s32* At_9ad0(int index);
    s32* At_9af0(int index);
    s32* At_f5c0(int index);
    s32* At_f6c0(int index);
    s32* At_f710(int index);
    s32* At_f780(int index);
};
DECOMP_OFFSET_ASSERT(Vec4View, m_data, 0x00);

// ---------------------------------------------------------------------------
// Span3
// ---------------------------------------------------------------------------
struct Span3 {
    s32 m_begin;           // +0x00
    s32 m_end;             // +0x04
    u32 m_cap;             // +0x08
    Span3* Reset_9040();
    Span3* Reset_90e0();
    Span3* Reset_9190();
    Span3* Reset_9210();
    Span3* Reset_9290();
    Span3* Reset_9310();
    Span3* Reset_9390();
    Span3* Reset_9410();
    Span3* Reset_9490();
    Span3* Reset_9510();
    Span3* Reset_9590();
    Span3* Reset_9610();
    Span3* Reset_9690();
    Span3* Reset_9710();
    Span3* Reset_9790();
    Span3* Reset_9810();
    Span3* Reset_98d0();
    Span3* Reset_9a90();
    Span3* Reset_a140();
    Span3* Reset_b830();
    Span3* Reset_b850();
    Span3* Reset_b880();
    Span3* Reset_b8a0();
    Span3* Reset_b8c0();
    Span3* Reset_b8e0();
    Span3* Reset_b900();
    Span3* Reset_b920();
    Span3* Reset_b940();
    Span3* Reset_b960();
    Span3* Reset_b980();
    Span3* Reset_b9a0();
    Span3* Reset_b9c0();
    Span3* Reset_b9e0();
    Span3* Reset_ba00();
    Span3* Reset_ba20();
    Span3* Reset_ba40();
    Span3* Reset_ba60();
    Span3* Reset_ba80();
    Span3* Reset_baa0();
    Span3* Reset_bac0();
    Span3* Reset_bae0();
};
DECOMP_OFFSET_ASSERT(Span3, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(Span3, m_end, 0x04);
DECOMP_OFFSET_ASSERT(Span3, m_cap, 0x08);

// ---------------------------------------------------------------------------
// Mask3
// ---------------------------------------------------------------------------
struct Mask3 {
    u8 m_pad00[0x08];      // +0x00
    u32 m8;                // +0x08
    u32 Get_9b80() const;
    u32 Get_9bd0() const;
    u32 Get_9c20() const;
    u32 Get_9c60() const;
    u32 Get_9ca0() const;
    u32 Get_9ce0() const;
    u32 Get_9d20() const;
    u32 Get_9d60() const;
    u32 Get_9da0() const;
    u32 Get_9de0() const;
    u32 Get_9e20() const;
    u32 Get_9e60() const;
    u32 Get_9ea0() const;
    u32 Get_9ee0() const;
    u32 Get_9f20() const;
    u32 Get_9f60() const;
    u32 Get_a080() const;
    u32 Get_a0e0() const;
    u32 Get_a1e0() const;
    u32 Get_a480() const;
    u32 Get_a4b0() const;
    u32 Get_a520() const;
    u32 Get_f970() const;
};
DECOMP_OFFSET_ASSERT(Mask3, m8, 0x08);

// ---------------------------------------------------------------------------
// ClearAt4
// ---------------------------------------------------------------------------
struct ClearAt4 {
    u8 m_pad00[0x04];      // +0x00
    s32 m4;                // +0x04
    void Clear_a220();
    void Clear_a250();
    void Clear_a420();
    void Clear_a450();
    void Clear_c080();
    void Clear_c120();
    void Clear_c5e0();
    void Clear_c5f0();
    void Clear_c600();
    void Clear_c610();
    void Clear_c620();
    void Clear_c630();
    void Clear_c640();
    void Clear_c650();
    void Clear_c660();
    void Clear_c670();
    void Clear_c680();
    void Clear_c690();
    void Clear_c6a0();
    void Clear_c6b0();
    void Clear_c6c0();
    void Clear_c6d0();
    void Clear_fe40();
};
DECOMP_OFFSET_ASSERT(ClearAt4, m4, 0x04);

// ---------------------------------------------------------------------------
// DynArray4
// ---------------------------------------------------------------------------
struct DynArray4 {
    s32* m_data;           // +0x00
    s32 m_count;           // +0x04
    s32* Last_9090();
    s32* Last_90a0();
    s32* Last_9a00();
    void RemoveAt_bb80(int index);
    void RemoveAt_bf20(int index);
    void RemoveAt_bf80(int index);
    s32* End_90d0();
};
DECOMP_OFFSET_ASSERT(DynArray4, m_data, 0x00);
DECOMP_OFFSET_ASSERT(DynArray4, m_count, 0x04);

// ---------------------------------------------------------------------------
// IntArray
// ---------------------------------------------------------------------------
struct IntArray {
    s32* m_data;           // +0x00
    s32 m_count;           // +0x04
    int Find_9140(const s32* value, int start, int end);
    int Find_91d0(const s32* value, int start, int end);
    int Find_9250(const s32* value, int start, int end);
    int Find_92d0(const s32* value, int start, int end);
    int Find_9350(const s32* value, int start, int end);
    int Find_93d0(const s32* value, int start, int end);
    int Find_9450(const s32* value, int start, int end);
    int Find_94d0(const s32* value, int start, int end);
    int Find_9550(const s32* value, int start, int end);
    int Find_95d0(const s32* value, int start, int end);
    int Find_9650(const s32* value, int start, int end);
    int Find_96d0(const s32* value, int start, int end);
    int Find_9750(const s32* value, int start, int end);
    int Find_97d0(const s32* value, int start, int end);
    int Find_9870(const s32* value, int start, int end);
    int Find_9930(const s32* value, int start, int end);
    int Find_99a0(const s32* value, int start, int end);
};
DECOMP_OFFSET_ASSERT(IntArray, m_data, 0x00);
DECOMP_OFFSET_ASSERT(IntArray, m_count, 0x04);

// ---------------------------------------------------------------------------
// TripleSet
// ---------------------------------------------------------------------------
struct TripleSet {
    s32 m0;                // +0x00
    s32 m4;                // +0x04
    u32 m8;                // +0x08
    TripleSet* Set_9fb0(int a, int b, int c);
    TripleSet* Set_a010(int a, int b, int c);
    TripleSet* Set_a050(int a, int b, int c);
    TripleSet* Set_c400(int a, int b, int c);
    TripleSet* Set_c420(int a, int b, int c);
    TripleSet* Set_c440(int a, int b, int c);
};
DECOMP_OFFSET_ASSERT(TripleSet, m0, 0x00);
DECOMP_OFFSET_ASSERT(TripleSet, m4, 0x04);
DECOMP_OFFSET_ASSERT(TripleSet, m8, 0x08);

// ---------------------------------------------------------------------------
// Byte0
// ---------------------------------------------------------------------------
struct Byte0 {
    u8 m0;                 // +0x00
    void Set_8c50(char value);
    void Set_8e30(char value);
    void Set_8e50(char value);
    void Set_8e70(char value);
    void Set_8e90(char value);
    Byte0& SetRef_8c30(char value);
    Byte0& SetRef_8c40(char value);
    Byte0& SetRef_8e10(char value);
    Byte0& SetRef_b290(char value);
};
DECOMP_OFFSET_ASSERT(Byte0, m0, 0x00);

// ---------------------------------------------------------------------------
// Word6
// ---------------------------------------------------------------------------
struct Word6 {
    u32 m0;                // +0x00
    u16 m4;                // +0x04
    u16 m6;                // +0x06
    int Get_a0d0() const;
    int Get_f7a0() const;
    int Get_f800() const;
    int Get_f9b0() const;
    int Get_f9c0() const;
};
DECOMP_OFFSET_ASSERT(Word6, m0, 0x00);
DECOMP_OFFSET_ASSERT(Word6, m4, 0x04);
DECOMP_OFFSET_ASSERT(Word6, m6, 0x06);

// ---------------------------------------------------------------------------
// InitWord
// ---------------------------------------------------------------------------
struct InitWord {
    s32 m0;                // +0x00
    u16 m4;                // +0x04
    u16 m6;                // +0x06
    InitWord& Init_f5a0();
    InitWord& Init_f600();
    InitWord& Init_f630();
    InitWord& Init_f920();
    InitWord& Init_f940();
};
DECOMP_OFFSET_ASSERT(InitWord, m0, 0x00);
DECOMP_OFFSET_ASSERT(InitWord, m4, 0x04);
DECOMP_OFFSET_ASSERT(InitWord, m6, 0x06);

// ---------------------------------------------------------------------------
// CmpByte
// ---------------------------------------------------------------------------
struct CmpByte {
    char m0;               // +0x00
    char* Eq_8b80(char* out, char other);
    char* Eq_8c80(char* out, char other);
    char* Eq_8d10(char* out, char other);
    char* Ne_8ca0(char* out, char other);
    char* Ne_8cd0(char* out, char other);
    char* Ne_8d40(char* out, char other);
};
DECOMP_OFFSET_ASSERT(CmpByte, m0, 0x00);

// ---------------------------------------------------------------------------
// SpanWords
// ---------------------------------------------------------------------------
struct SpanWords {
    s32 m_begin;           // +0x00
    u8 m_pad04[0x08];      // +0x04
    s32 m_end;             // +0x0c
    char* IsEmpty_8eb0(char* out);
    char* IsEmpty_8ed0(char* out);
    char* IsEmpty_8ef0(char* out);
};
DECOMP_OFFSET_ASSERT(SpanWords, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(SpanWords, m_end, 0x0c);

// ---------------------------------------------------------------------------
// Clear0
// ---------------------------------------------------------------------------
struct Clear0 {
    s32 m0;                // +0x00
    Clear0& Clear_8fd0();
    Clear0& Clear_b0d0();
    Clear0& Clear_f680();
};
DECOMP_OFFSET_ASSERT(Clear0, m0, 0x00);

// ---------------------------------------------------------------------------
// Set8
// ---------------------------------------------------------------------------
struct Set8 {
    u8 m_pad00[0x08];      // +0x00
    s32 m8;                // +0x08
    void Set_8840(int value);
    void Set_88c0(int value);
};
DECOMP_OFFSET_ASSERT(Set8, m8, 0x08);

// ---------------------------------------------------------------------------
// Sub4
// ---------------------------------------------------------------------------
struct Sub4 {
    u8 m_pad00[0x04];      // +0x00
    s32 m4;                // +0x04
    void Sub_bb30(int value);
    void Sub_c090(int value);
};
DECOMP_OFFSET_ASSERT(Sub4, m4, 0x04);

// ---------------------------------------------------------------------------
// Set4
// ---------------------------------------------------------------------------
struct Set4 {
    u8 m_pad00[0x04];      // +0x00
    s32 m4;                // +0x04
    void Set_c180(int value);
};
DECOMP_OFFSET_ASSERT(Set4, m4, 0x04);

// ---------------------------------------------------------------------------
// Set0
// ---------------------------------------------------------------------------
struct Set0 {
    s32 m0;                // +0x00
    void Set_8d80(int value);
};
DECOMP_OFFSET_ASSERT(Set0, m0, 0x00);

// ---------------------------------------------------------------------------
// Set0Ref
// ---------------------------------------------------------------------------
struct Set0Ref {
    s32 m0;                // +0x00
    Set0Ref& Set_f590(int value);
};
DECOMP_OFFSET_ASSERT(Set0Ref, m0, 0x00);

// ---------------------------------------------------------------------------
// Hash14
// ---------------------------------------------------------------------------
struct Hash14 {
    u8 m_pad00[0x14];      // +0x00
    s32 m14;               // +0x14
    s32 m18;               // +0x18
    int Hash_fbd0(int value);
};
DECOMP_OFFSET_ASSERT(Hash14, m14, 0x14);
DECOMP_OFFSET_ASSERT(Hash14, m18, 0x18);

// ---------------------------------------------------------------------------
// TotalAC
// ---------------------------------------------------------------------------
struct TotalAC {
    u8 m_pad00[0xac];      // +0x00
    u16 m_ac;              // +0xac
    u16 m_padAE;           // +0xae
    s32 m_b0;              // +0xb0
    s32 m_b4;              // +0xb4
    int Total_e790() const;
};
DECOMP_OFFSET_ASSERT(TotalAC, m_ac, 0xac);
DECOMP_OFFSET_ASSERT(TotalAC, m_b0, 0xb0);
DECOMP_OFFSET_ASSERT(TotalAC, m_b4, 0xb4);

// ---------------------------------------------------------------------------
// Words10
// ---------------------------------------------------------------------------
struct Words10 {
    u8 m_pad00[0x0a];      // +0x00
    u16 m_words[0x20];     // +0x0a
    int Get_f820(int index);
};
DECOMP_OFFSET_ASSERT(Words10, m_words, 0x0a);

// ---------------------------------------------------------------------------
// CopyWord2
// ---------------------------------------------------------------------------
struct CopyWord2 {
    u16 m0;                // +0x00
    CopyWord2& Set_e4a0(const WordSource* src);
};
DECOMP_OFFSET_ASSERT(CopyWord2, m0, 0x00);

// ---------------------------------------------------------------------------
// Clear88
// ---------------------------------------------------------------------------
struct Clear88 {
    u8 m_pad00[0x88];      // +0x00
    s32 m88;               // +0x88
    u8 m_pad8c[0x58];      // +0x8c
    s32 m_e4;              // +0xe4
    Clear88& Clear_c760();
};
DECOMP_OFFSET_ASSERT(Clear88, m88, 0x88);
DECOMP_OFFSET_ASSERT(Clear88, m_e4, 0xe4);

// ---------------------------------------------------------------------------
// EqWord
// ---------------------------------------------------------------------------
struct EqWord {
    s32 m0;                // +0x00
    char* Eq_8d90(char* out, int value);
};
DECOMP_OFFSET_ASSERT(EqWord, m0, 0x00);

// ---------------------------------------------------------------------------
// PackPos
// ---------------------------------------------------------------------------
struct PackPos {
    s32 m_base;            // +0x00
    s32 m_pos;             // +0x04
    int Advance_c190(int delta);
};
DECOMP_OFFSET_ASSERT(PackPos, m_base, 0x00);
DECOMP_OFFSET_ASSERT(PackPos, m_pos, 0x04);

// ---------------------------------------------------------------------------
// Grid8
// ---------------------------------------------------------------------------
struct Grid8 {
    s32 m_grid[0x20];      // +0x00
    void Set_8670(int value, int row, int column);
};
DECOMP_OFFSET_ASSERT(Grid8, m_grid, 0x00);

// ---------------------------------------------------------------------------
// VecPush
// ---------------------------------------------------------------------------
struct VecPush {
    s32* m_data;           // +0x00
    s32 m_count;           // +0x04
    s32* PushBack_c130(const s32* value);
};
DECOMP_OFFSET_ASSERT(VecPush, m_data, 0x00);
DECOMP_OFFSET_ASSERT(VecPush, m_count, 0x04);

// ---------------------------------------------------------------------------
// Triple3
// ---------------------------------------------------------------------------
struct Triple3 {
    s32 m0;                // +0x00
    s32 m4;                // +0x04
    s32 m8;                // +0x08
    void Set_a170(int a, int b, int c);
};
DECOMP_OFFSET_ASSERT(Triple3, m0, 0x00);
DECOMP_OFFSET_ASSERT(Triple3, m4, 0x04);
DECOMP_OFFSET_ASSERT(Triple3, m8, 0x08);

// ---------------------------------------------------------------------------
// InitWord01
// ---------------------------------------------------------------------------
struct InitWord01 {
    s32 m0;                // +0x00
    u16 m4;                // +0x04
    u8 m6;                 // +0x06
    u8 m7;                 // +0x07
    InitWord01& Init_f890();
};
DECOMP_OFFSET_ASSERT(InitWord01, m0, 0x00);
DECOMP_OFFSET_ASSERT(InitWord01, m4, 0x04);
DECOMP_OFFSET_ASSERT(InitWord01, m6, 0x06);
DECOMP_OFFSET_ASSERT(InitWord01, m7, 0x07);

// ---------------------------------------------------------------------------
// PtrSpan48
// ---------------------------------------------------------------------------
struct PtrSpan48 {
    s32* m_end;            // +0x00
    u8 m_pad04[0x0c];      // +0x04
    s32* m_start;          // +0x10
    int Count_b970() const;
};
DECOMP_OFFSET_ASSERT(PtrSpan48, m_end, 0x00);
DECOMP_OFFSET_ASSERT(PtrSpan48, m_start, 0x10);

// ---------------------------------------------------------------------------
// SetFour2
// ---------------------------------------------------------------------------
struct SetFour2 {
    u8 m_pad00[0x10];      // +0x00
    s32 m10;               // +0x10
    s32 m14;               // +0x14
    s32 m18;               // +0x18
    s32 m1c;               // +0x1c
    void Set_11a0(const s32* values);
};
DECOMP_OFFSET_ASSERT(SetFour2, m10, 0x10);
DECOMP_OFFSET_ASSERT(SetFour2, m14, 0x14);
DECOMP_OFFSET_ASSERT(SetFour2, m18, 0x18);
DECOMP_OFFSET_ASSERT(SetFour2, m1c, 0x1c);

// ---------------------------------------------------------------------------
// WordArray4
// ---------------------------------------------------------------------------
struct WordArray4 {
    s32* m_data;           // +0x00
    u16 m_count;           // +0x04
    u16 m_pad06;           // +0x06
    void RemoveAt_9a20(int index);
};
DECOMP_OFFSET_ASSERT(WordArray4, m_data, 0x00);
DECOMP_OFFSET_ASSERT(WordArray4, m_count, 0x04);

// ---------------------------------------------------------------------------
// RectSet
// ---------------------------------------------------------------------------
struct RectSet {
    u8 m0;                 // +0x00
    u8 m1;                 // +0x01
    u8 m2;                 // +0x02
    u16 m4;                // +0x04
    s16 m6;                // +0x06
    RectSet& Set_a670(char x, char y, short w, char h);
};
DECOMP_OFFSET_ASSERT(RectSet, m0, 0x00);
DECOMP_OFFSET_ASSERT(RectSet, m1, 0x01);
DECOMP_OFFSET_ASSERT(RectSet, m2, 0x02);
DECOMP_OFFSET_ASSERT(RectSet, m4, 0x04);
DECOMP_OFFSET_ASSERT(RectSet, m6, 0x06);

// ---------------------------------------------------------------------------
// TagSetA
// ---------------------------------------------------------------------------
struct TagSetA {
    u8 m0;                 // +0x00
    u8 m1;                 // +0x01
    u8 m2;                 // +0x02
    u16 m4;                // +0x04
    s16 m6;                // +0x06
    u8 m_pad08[0x08];      // +0x08
    s32 m10;               // +0x10
    s32 m14;               // +0x14
    s32 m18;               // +0x18
    s32 m1c;               // +0x1c
    TagSetA& Set_ac00(char a, short b);
};
DECOMP_OFFSET_ASSERT(TagSetA, m0, 0x00);
DECOMP_OFFSET_ASSERT(TagSetA, m4, 0x04);
DECOMP_OFFSET_ASSERT(TagSetA, m6, 0x06);
DECOMP_OFFSET_ASSERT(TagSetA, m10, 0x10);
DECOMP_OFFSET_ASSERT(TagSetA, m14, 0x14);
DECOMP_OFFSET_ASSERT(TagSetA, m18, 0x18);
DECOMP_OFFSET_ASSERT(TagSetA, m1c, 0x1c);

// ---------------------------------------------------------------------------
// TagSetB
// ---------------------------------------------------------------------------
struct TagSetB {
    u8 m0;                 // +0x00
    u8 m1;                 // +0x01
    u8 m2;                 // +0x02
    u16 m4;                // +0x04
    s16 m6;                // +0x06
    u8 m_pad08[0x08];      // +0x08
    s32 m10;               // +0x10
    s32 m14;               // +0x14
    s32 m18;               // +0x18
    TagSetB& Set_add0(char a, short b);
};
DECOMP_OFFSET_ASSERT(TagSetB, m0, 0x00);
DECOMP_OFFSET_ASSERT(TagSetB, m4, 0x04);
DECOMP_OFFSET_ASSERT(TagSetB, m6, 0x06);
DECOMP_OFFSET_ASSERT(TagSetB, m10, 0x10);
DECOMP_OFFSET_ASSERT(TagSetB, m14, 0x14);
DECOMP_OFFSET_ASSERT(TagSetB, m18, 0x18);

// ---------------------------------------------------------------------------
// Vec3Out
// ---------------------------------------------------------------------------
struct Vec3Out {
    float m_x[4];          // +0x00
    float m_y[4];          // +0x10
    float m_z[4];          // +0x20
    void Get_4740(int index, float* out);
};
DECOMP_OFFSET_ASSERT(Vec3Out, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Vec3Out, m_y, 0x10);
DECOMP_OFFSET_ASSERT(Vec3Out, m_z, 0x20);

// ---------------------------------------------------------------------------
// VtInit80
// ---------------------------------------------------------------------------
struct VtInit80 {
    u32* m_vt;             // +0x00
    VtInit80& Init_8660();
};
DECOMP_OFFSET_ASSERT(VtInit80, m_vt, 0x00);

// ---------------------------------------------------------------------------
// VtInit90
// ---------------------------------------------------------------------------
struct VtInit90 {
    u32* m_vt;             // +0x00
    VtInit90& Init_86f0();
};
DECOMP_OFFSET_ASSERT(VtInit90, m_vt, 0x00);

// ---------------------------------------------------------------------------
// FloatInit
// ---------------------------------------------------------------------------
struct FloatInit {
    float m0;              // +0x00
    s32 m4;                // +0x04
    FloatInit& Init_8690();
};
DECOMP_OFFSET_ASSERT(FloatInit, m0, 0x00);
DECOMP_OFFSET_ASSERT(FloatInit, m4, 0x04);

// ---------------------------------------------------------------------------
// FloatInit2
// ---------------------------------------------------------------------------
struct FloatInit2 {
    u8 m_pad00[0x08];      // +0x00
    s32 m8;                // +0x08
    u8 m_pad0c[0x54];      // +0x0c
    float m60;             // +0x60
    FloatInit2& Init_aa20();
};
DECOMP_OFFSET_ASSERT(FloatInit2, m8, 0x08);
DECOMP_OFFSET_ASSERT(FloatInit2, m60, 0x60);

// ---------------------------------------------------------------------------
// VtZero40
// ---------------------------------------------------------------------------
struct VtZero40 {
    u32* m_vt;             // +0x00
    u8 m_pad04[0x3c];      // +0x04
    s32 m40;               // +0x40
    s32 m44;               // +0x44
    s32 m48;               // +0x48
    VtZero40& Init_8700();
};
DECOMP_OFFSET_ASSERT(VtZero40, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(VtZero40, m40, 0x40);
DECOMP_OFFSET_ASSERT(VtZero40, m44, 0x44);
DECOMP_OFFSET_ASSERT(VtZero40, m48, 0x48);

// ---------------------------------------------------------------------------
// VtZero30
// ---------------------------------------------------------------------------
struct VtZero30 {
    u32* m_vt;             // +0x00
    u8 m_pad04[0x2c];      // +0x04
    s32 m30;               // +0x30
    s32 m34;               // +0x34
    s32 m38;               // +0x38
    VtZero30& Init_aa90();
};
DECOMP_OFFSET_ASSERT(VtZero30, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(VtZero30, m30, 0x30);
DECOMP_OFFSET_ASSERT(VtZero30, m34, 0x34);
DECOMP_OFFSET_ASSERT(VtZero30, m38, 0x38);

// ---------------------------------------------------------------------------
// VtWord6
// ---------------------------------------------------------------------------
struct VtWord6 {
    u32* m_vt;             // +0x00
    u16 m_pad4;            // +0x04
    u16 m6;                // +0x06
    VtWord6& Init_8600();
};
DECOMP_OFFSET_ASSERT(VtWord6, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(VtWord6, m6, 0x06);

// ---------------------------------------------------------------------------
// VtWord6b
// ---------------------------------------------------------------------------
struct VtWord6b {
    u32* m_vt;             // +0x00
    u16 m_pad4;            // +0x04
    u16 m6;                // +0x06
    s32 m8;                // +0x08
    VtWord6b& Init_8560();
};
DECOMP_OFFSET_ASSERT(VtWord6b, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(VtWord6b, m6, 0x06);
DECOMP_OFFSET_ASSERT(VtWord6b, m8, 0x08);

// ---------------------------------------------------------------------------
// TwoVtA
// ---------------------------------------------------------------------------
struct TwoVtA {
    u32* m_vt0;            // +0x00
    u16 m_pad4;            // +0x04
    u16 m6;                // +0x06
    u32* m_vt8;            // +0x08
    TwoVtA& Init_8850();
};
DECOMP_OFFSET_ASSERT(TwoVtA, m_vt0, 0x00);
DECOMP_OFFSET_ASSERT(TwoVtA, m6, 0x06);
DECOMP_OFFSET_ASSERT(TwoVtA, m_vt8, 0x08);

// ---------------------------------------------------------------------------
// TwoVtB
// ---------------------------------------------------------------------------
struct TwoVtB {
    u32* m_vt0;            // +0x00
    u16 m_pad4;            // +0x04
    u16 m6;                // +0x06
    u32* m_vt8;            // +0x08
    TwoVtB& Init_8880();
};
DECOMP_OFFSET_ASSERT(TwoVtB, m_vt0, 0x00);
DECOMP_OFFSET_ASSERT(TwoVtB, m6, 0x06);
DECOMP_OFFSET_ASSERT(TwoVtB, m_vt8, 0x08);

// ---------------------------------------------------------------------------
// VtWordE
// ---------------------------------------------------------------------------
struct VtWordE {
    u32* m_vt0;            // +0x00
    u16 m_pad4;            // +0x04
    u16 m6;                // +0x06
    u32* m_vt8;            // +0x08
    u16 m_padC;            // +0x0c
    u16 m_e;               // +0x0e
    u16 m10;               // +0x10
    VtWordE& Init_a7e0();
};
DECOMP_OFFSET_ASSERT(VtWordE, m_vt0, 0x00);
DECOMP_OFFSET_ASSERT(VtWordE, m6, 0x06);
DECOMP_OFFSET_ASSERT(VtWordE, m_vt8, 0x08);
DECOMP_OFFSET_ASSERT(VtWordE, m_e, 0x0e);
DECOMP_OFFSET_ASSERT(VtWordE, m10, 0x10);

// ---------------------------------------------------------------------------
// DualVtSame
// ---------------------------------------------------------------------------
struct DualVtSame {
    u32* m_vt0;            // +0x00
    u8 m_pad04[0x04];      // +0x04
    u32* m_vt8;            // +0x08
    void Init_a820();
};
DECOMP_OFFSET_ASSERT(DualVtSame, m_vt0, 0x00);
DECOMP_OFFSET_ASSERT(DualVtSame, m_vt8, 0x08);

// ---------------------------------------------------------------------------
// DualVtAB
// ---------------------------------------------------------------------------
struct DualVtAB {
    u32* m_vt0;            // +0x00
    u8 m_pad04[0x04];      // +0x04
    u32* m_vt8;            // +0x08
    void Init_8870();
    void Init_88a0();
};
DECOMP_OFFSET_ASSERT(DualVtAB, m_vt0, 0x00);
DECOMP_OFFSET_ASSERT(DualVtAB, m_vt8, 0x08);

// ---------------------------------------------------------------------------
// Rec48Array
// ---------------------------------------------------------------------------
struct Rec48Array {
    Record48* m_data;      // +0x00
    Record48* At_9a80(int index);
    Record48* At_f620(int index);
};
DECOMP_OFFSET_ASSERT(Rec48Array, m_data, 0x00);

// ---------------------------------------------------------------------------
// ActiveFlag
// ---------------------------------------------------------------------------
struct ActiveFlag {
    u8 m_pad00[0xb0];      // +0x00
    u16 m_b0;              // +0xb0
    bool IsActive_14c0() const;
};
DECOMP_OFFSET_ASSERT(ActiveFlag, m_b0, 0xb0);

// ---------------------------------------------------------------------------
// SmallVecInit
// ---------------------------------------------------------------------------
struct SmallVecInit {
    void* m_first;         // +0x00
    void* m_last;          // +0x04
    u32 m_end;             // +0x08
    u8 m_buf[0x14];        // +0x0c
    SmallVecInit& Init20_d4d0(void* value);
    SmallVecInit& Init80_d4f0(void* value);
    SmallVecInit& Init40_d5d0(void* value);
};
DECOMP_OFFSET_ASSERT(SmallVecInit, m_first, 0x00);
DECOMP_OFFSET_ASSERT(SmallVecInit, m_last, 0x04);
DECOMP_OFFSET_ASSERT(SmallVecInit, m_end, 0x08);
DECOMP_OFFSET_ASSERT(SmallVecInit, m_buf, 0x0c);

// ---------------------------------------------------------------------------
// Default20
// ---------------------------------------------------------------------------
struct Default20 {
    u8 m_pad00[0x20];      // +0x00
    u16 m20;               // +0x20
    char* IsDefault_8950(char* out);
};
DECOMP_OFFSET_ASSERT(Default20, m20, 0x20);

// ---------------------------------------------------------------------------
// Full21
// ---------------------------------------------------------------------------
struct Full21 {
    u8 m_pad00[0x21];      // +0x00
    u8 m21;                // +0x21
    char* IsFull_b650(char* out);
};
DECOMP_OFFSET_ASSERT(Full21, m21, 0x21);

// ---------------------------------------------------------------------------
// ZeroWord4
// ---------------------------------------------------------------------------
struct ZeroWord4 {
    u16 m0;                // +0x00
    u16 m_pad2;            // +0x02
    u16 m4;                // +0x04
    char* IsZero_f650(char* out);
};
DECOMP_OFFSET_ASSERT(ZeroWord4, m4, 0x04);

// ---------------------------------------------------------------------------
// Eq5
// ---------------------------------------------------------------------------
struct Eq5 {
    u8 m_pad00[0xe8];      // +0x00
    u8 m_e8;               // +0xe8
    char* IsFive_b250(char* out);
};
DECOMP_OFFSET_ASSERT(Eq5, m_e8, 0xe8);

// ---------------------------------------------------------------------------
// ByteCount
// ---------------------------------------------------------------------------
struct ByteCount {
    s32 m_data[8];         // +0x00
    u8 m_flag;             // +0x20
    u8 m_count;            // +0x21
    u8 m_flag2;            // +0x22
    void RemoveAt_5290(int index);
};
DECOMP_OFFSET_ASSERT(ByteCount, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ByteCount, m_flag, 0x20);
DECOMP_OFFSET_ASSERT(ByteCount, m_count, 0x21);
DECOMP_OFFSET_ASSERT(ByteCount, m_flag2, 0x22);

// ---------------------------------------------------------------------------
// SpecialE8
// ---------------------------------------------------------------------------
struct SpecialE8 {
    u8 m_pad00[0xe8];      // +0x00
    u8 m_e8;               // +0xe8
    char* IsSpecial_fe10(char* out);
};
DECOMP_OFFSET_ASSERT(SpecialE8, m_e8, 0xe8);

// ---------------------------------------------------------------------------
// PtrC8
// ---------------------------------------------------------------------------
struct PtrC8 {
    u8 m_pad00[0xc8];      // +0x00
    Node26* m_c8;          // +0xc8
    char* Get_e660(char* out);
};
DECOMP_OFFSET_ASSERT(PtrC8, m_c8, 0xc8);

// ---------------------------------------------------------------------------
// FloatBits3
// ---------------------------------------------------------------------------
struct FloatBits3 {
    FloatBits m0;          // +0x00
    float m4;              // +0x04
    float m8;              // +0x08
    FloatBits3& Init_fb10();
};
DECOMP_OFFSET_ASSERT(FloatBits3, m0, 0x00);
DECOMP_OFFSET_ASSERT(FloatBits3, m4, 0x04);
DECOMP_OFFSET_ASSERT(FloatBits3, m8, 0x08);

// ---------------------------------------------------------------------------
// VtPtr11e
// ---------------------------------------------------------------------------
struct VtPtr11e {
    u32* m_vt;             // +0x00
    u8 m_pad04[0x11a];     // +0x04
    u16 m_w11e;            // +0x11e
    VtPtr11e& Init_fbe0(int count);
};
DECOMP_OFFSET_ASSERT(VtPtr11e, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(VtPtr11e, m_w11e, 0x11e);

// ---------------------------------------------------------------------------
// VtPtr11eB
// ---------------------------------------------------------------------------
struct VtPtr11eB {
    u32* m_vt;             // +0x00
    u8 m_pad04[0x11a];     // +0x04
    u16 m_w11e;            // +0x11e
    u32* m_vt2;            // +0x120
    VtPtr11eB& Init_fcb0(int count);
};
DECOMP_OFFSET_ASSERT(VtPtr11eB, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(VtPtr11eB, m_w11e, 0x11e);
DECOMP_OFFSET_ASSERT(VtPtr11eB, m_vt2, 0x120);

// ---------------------------------------------------------------------------
// VtPtr11eC
// ---------------------------------------------------------------------------
struct VtPtr11eC {
    u32* m_vt;             // +0x00
    u8 m_pad04[0x11a];     // +0x04
    u16 m_w11e;            // +0x11e
    u32* m_vt2;            // +0x120
    VtPtr11eC& Init_fd50(int count);
};
DECOMP_OFFSET_ASSERT(VtPtr11eC, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(VtPtr11eC, m_w11e, 0x11e);
DECOMP_OFFSET_ASSERT(VtPtr11eC, m_vt2, 0x120);

// ---------------------------------------------------------------------------
// VtPtr11eD
// ---------------------------------------------------------------------------
struct VtPtr11eD {
    u32* m_vt;             // +0x00
    u8 m_pad04[0x11a];     // +0x04
    u16 m_w11e;            // +0x11e
    u32* m_vt2;            // +0x120
    VtPtr11eD& Init_feb0(int count);
};
DECOMP_OFFSET_ASSERT(VtPtr11eD, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(VtPtr11eD, m_w11e, 0x11e);
DECOMP_OFFSET_ASSERT(VtPtr11eD, m_vt2, 0x120);

// ---------------------------------------------------------------------------
// VtPtr11eE
// ---------------------------------------------------------------------------
struct VtPtr11eE {
    u32* m_vt;             // +0x00
    u8 m_pad04[0x11a];     // +0x04
    u16 m_w11e;            // +0x11e
    u32* m_vt2;            // +0x120
    VtPtr11eE& Init_ff60(int count);
};
DECOMP_OFFSET_ASSERT(VtPtr11eE, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(VtPtr11eE, m_w11e, 0x11e);
DECOMP_OFFSET_ASSERT(VtPtr11eE, m_vt2, 0x120);

// ---------------------------------------------------------------------------
// ClearWord2
// ---------------------------------------------------------------------------
struct ClearWord2 {
    u16 m0;                // +0x00
    u16 m2;                // +0x02
    ClearWord2& Clear_51b0();
};
DECOMP_OFFSET_ASSERT(ClearWord2, m2, 0x02);

// ---------------------------------------------------------------------------
// Init70
// ---------------------------------------------------------------------------
struct Init70 {
    s32 m0;                // +0x00
    Init70& Init_10d0();
};
DECOMP_OFFSET_ASSERT(Init70, m0, 0x00);

// ---------------------------------------------------------------------------
// Byte22
// ---------------------------------------------------------------------------
struct Byte22 {
    u8 m_pad00[0x22];      // +0x00
    u8 m22;                // +0x22
    void Set_52c0(char value);
};
DECOMP_OFFSET_ASSERT(Byte22, m22, 0x22);

// ---------------------------------------------------------------------------
// Byte40
// ---------------------------------------------------------------------------
struct Byte40 {
    u8 m_pad00[0x40];      // +0x00
    u8 m40;                // +0x40
    void Set_8a50(char value);
};
DECOMP_OFFSET_ASSERT(Byte40, m40, 0x40);

// ---------------------------------------------------------------------------
// Byte22Get
// ---------------------------------------------------------------------------
struct Byte22Get {
    u8 m_pad00[0x22];      // +0x00
    u8 m22;                // +0x22
    char* Get_52b0(char* out);
};
DECOMP_OFFSET_ASSERT(Byte22Get, m22, 0x22);

// ---------------------------------------------------------------------------
// Byte40Get
// ---------------------------------------------------------------------------
struct Byte40Get {
    u8 m_pad00[0x40];      // +0x00
    u8 m40;                // +0x40
    char* Get_8a40(char* out);
};
DECOMP_OFFSET_ASSERT(Byte40Get, m40, 0x40);

// ---------------------------------------------------------------------------
// Clear8_64
// ---------------------------------------------------------------------------
struct Clear8_64 {
    u8 m_pad00[0x08];      // +0x00
    s32 m8;                // +0x08
    u8 m_pad0c[0x58];      // +0x0c
    s32 m64;               // +0x64
    Clear8_64& Clear_a9e0();
};
DECOMP_OFFSET_ASSERT(Clear8_64, m8, 0x08);
DECOMP_OFFSET_ASSERT(Clear8_64, m64, 0x64);

// ---------------------------------------------------------------------------
// Sum94
// ---------------------------------------------------------------------------
struct Sum94 {
    u8 m_pad00[0x94];      // +0x00
    s32 m94;               // +0x94
    s32 m98;               // +0x98
    int Sum_87d0() const;
};
DECOMP_OFFSET_ASSERT(Sum94, m94, 0x94);
DECOMP_OFFSET_ASSERT(Sum94, m98, 0x98);

// ---------------------------------------------------------------------------
// Byte9C
// ---------------------------------------------------------------------------
struct Byte9C {
    u8 m_pad00[0x9c];      // +0x00
    u8 m9c;                // +0x9c
    void Set_87e0(char value);
};
DECOMP_OFFSET_ASSERT(Byte9C, m9c, 0x9c);

// ---------------------------------------------------------------------------
// Byte9D
// ---------------------------------------------------------------------------
struct Byte9D {
    u8 m_pad00[0x9d];      // +0x00
    u8 m9d;                // +0x9d
    void Set_87f0(char value);
};
DECOMP_OFFSET_ASSERT(Byte9D, m9d, 0x9d);

// ---------------------------------------------------------------------------
// VtFloat80
// ---------------------------------------------------------------------------
struct VtFloat80 {
    u32* m_vt;             // +0x00
    u8 m_pad04[0x24];      // +0x04
    s32 m28;               // +0x28
    u8 m_pad2c[0x54];      // +0x2c
    float m80;             // +0x80
    VtFloat80& Init_ab70();
};
DECOMP_OFFSET_ASSERT(VtFloat80, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(VtFloat80, m28, 0x28);
DECOMP_OFFSET_ASSERT(VtFloat80, m80, 0x80);

// ---------------------------------------------------------------------------
// WideClear
// ---------------------------------------------------------------------------
struct WideClear {
    u16 m0;                // +0x00
    u16 m2;                // +0x02
    u16 m4;                // +0x04
    u16 m6;                // +0x06
    u16 m8;                // +0x08
    u16 ma;                // +0x0a
    u16 mc;                // +0x0c
    u16 me;                // +0x0e
    u16 m10;               // +0x10
    u16 m12;               // +0x12
    u16 m14;               // +0x14
    u16 m16;               // +0x16
    u16 m18;               // +0x18
    u16 m1a;               // +0x1a
    u16 m1c;               // +0x1c
    u16 m1e;               // +0x1e
    u8 m20;                // +0x20
    u8 m21;                // +0x21
    u8 m22;                // +0x22
    WideClear& Clear_5200();
};
DECOMP_OFFSET_ASSERT(WideClear, m2, 0x02);
DECOMP_OFFSET_ASSERT(WideClear, m6, 0x06);
DECOMP_OFFSET_ASSERT(WideClear, ma, 0x0a);
DECOMP_OFFSET_ASSERT(WideClear, me, 0x0e);
DECOMP_OFFSET_ASSERT(WideClear, m12, 0x12);
DECOMP_OFFSET_ASSERT(WideClear, m16, 0x16);
DECOMP_OFFSET_ASSERT(WideClear, m1a, 0x1a);
DECOMP_OFFSET_ASSERT(WideClear, m1e, 0x1e);
DECOMP_OFFSET_ASSERT(WideClear, m20, 0x20);
DECOMP_OFFSET_ASSERT(WideClear, m21, 0x21);
DECOMP_OFFSET_ASSERT(WideClear, m22, 0x22);

// ---------------------------------------------------------------------------
// SplitArray
// ---------------------------------------------------------------------------
struct SplitArray {
    u8 m_pad00[0xa8];      // +0x00
    Record48* m_inline;    // +0xa8
    u16 m_inlineCount;     // +0xac
    u16 m_padAE;           // +0xae
    s32* m_extra;          // +0xb0
    int At_e7a0(int index);
    int At_e7d0(int index);
};
DECOMP_OFFSET_ASSERT(SplitArray, m_inline, 0xa8);
DECOMP_OFFSET_ASSERT(SplitArray, m_inlineCount, 0xac);
DECOMP_OFFSET_ASSERT(SplitArray, m_extra, 0xb0);

// ---------------------------------------------------------------------------
// IgnoreArg
// ---------------------------------------------------------------------------
struct IgnoreArg {
    u8 m_pad00[0x04];      // +0x00
    IgnoreArg* Ignore_0520(int unused);
    IgnoreArg* Ignore_0e40(int unused);
    IgnoreArg* Ignore_0e50(int unused);
    IgnoreArg* Ignore_0ea0(int unused);
    IgnoreArg* Ignore_0eb0(int unused);
    IgnoreArg* Ignore_0ec0(int unused);
    IgnoreArg* Ignore_0ed0(int unused);
    IgnoreArg* Ignore_0ee0(int unused);
    IgnoreArg* Ignore_0ef0(int unused);
    IgnoreArg* Ignore_0f00(int unused);
    IgnoreArg* Ignore_0f10(int unused);
    IgnoreArg* Ignore_0f20(int unused);
    IgnoreArg* Ignore_0f30(int unused);
    IgnoreArg* Ignore_0f40(int unused);
    IgnoreArg* Ignore_0f50(int unused);
    IgnoreArg* Ignore_0f60(int unused);
    IgnoreArg* Ignore_0f70(int unused);
    IgnoreArg* Ignore_0f80(int unused);
    IgnoreArg* Ignore_0f90(int unused);
    IgnoreArg* Ignore_0fa0(int unused);
    IgnoreArg* Ignore_0fb0(int unused);
    IgnoreArg* Ignore_0fc0(int unused);
    IgnoreArg* Ignore_0fd0(int unused);
    IgnoreArg* Ignore_0fe0(int unused);
    IgnoreArg* Ignore_0ff0(int unused);
    IgnoreArg* Ignore_1000(int unused);
    IgnoreArg* Ignore_1010(int unused);
    IgnoreArg* Ignore_1020(int unused);
    IgnoreArg* Ignore_1030(int unused);
    IgnoreArg* Ignore_1040(int unused);
    IgnoreArg* Ignore_1050(int unused);
    IgnoreArg* Ignore_1060(int unused);
    IgnoreArg* Ignore_8ea0(int unused);
    IgnoreArg* Ignore_b870(int unused);
    IgnoreArg* Ignore_f670(int unused);
    IgnoreArg* Ignore_f8b0(int unused);
    IgnoreArg* Ignore_fb00(int unused);
};

// ---------------------------------------------------------------------------
// SelfPtr
// ---------------------------------------------------------------------------
struct SelfPtr {
    SelfPtr* Self_0e10();
    SelfPtr* Self_0e20();
    SelfPtr* Self_0e30();
    SelfPtr* Self_8c10();
    SelfPtr* Self_8c20();
    SelfPtr* Self_8c60();
    SelfPtr* Self_8c70();
    SelfPtr* Self_8cf0();
    SelfPtr* Self_8d60();
    SelfPtr* Self_8db0();
    SelfPtr* Self_8dc0();
    SelfPtr* Self_8dd0();
    SelfPtr* Self_8de0();
    SelfPtr* Self_8df0();
    SelfPtr* Self_8e00();
    SelfPtr* Self_8e20();
    SelfPtr* Self_8e40();
    SelfPtr* Self_8e60();
    SelfPtr* Self_8e80();
    SelfPtr* Self_b040();
    SelfPtr* Self_b480();
    SelfPtr* Self_c6e0();
    SelfPtr* Self_f8f0();
    SelfPtr* Self_f900();
};

// ---------------------------------------------------------------------------
// Get0
// ---------------------------------------------------------------------------
struct Get0 {
    s32 m0;                // +0x00
    int Get_b990();
    int Get_8d70();
    int Get_90c0();
    int Get_9180();
    int Get_9970();
    int Get_9980();
    int Get_99e0();
    int Get_99f0();
    int Get_9b10();
    int Get_9b50();
    int Get_9b60();
    int Get_9b70();
    int Get_bb00();
    int Get_bb10();
    int Get_bb20();
    int Get_f790();
};
DECOMP_OFFSET_ASSERT(Get0, m0, 0x00);

// ---------------------------------------------------------------------------
// Get4
// ---------------------------------------------------------------------------
struct Get4 {
    u8 m_pad00[0x04];      // +0x00
    s32 m4;                // +0x04
    int Get_90b0();
    int Get_9130();
    int Get_9860();
    int Get_98c0();
    int Get_9920();
    int Get_9a10();
    int Get_9ae0();
    int Get_9b00();
};
DECOMP_OFFSET_ASSERT(Get4, m4, 0x04);

// ---------------------------------------------------------------------------
// GetC
// ---------------------------------------------------------------------------
struct GetC {
    u8 m_pad00[0x0c];      // +0x00
    s32 mc;                // +0x0c
    int Get_8830();
    int Get_89f0();
    int Get_8a60();
    int Get_8ac0();
    int Get_8ba0();
};
DECOMP_OFFSET_ASSERT(GetC, mc, 0x0c);

// ---------------------------------------------------------------------------
// VtOnly
// ---------------------------------------------------------------------------
struct VtOnly {
    u32* m_vt;             // +0x00
    void Init_85f0();
    void Init_8620();
    void Init_8c00();
    void Init_f810();
    void Init_f9f0();
    void Init_ffc0();
};
DECOMP_OFFSET_ASSERT(VtOnly, m_vt, 0x00);

// ---------------------------------------------------------------------------
// VtIface
// ---------------------------------------------------------------------------
struct VtIface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Call(int a, int b);
    void Adjust_a230(int a, int b);
    void Adjust_a260(int a, int b);
    void Adjust_a280(int a, int b);
    void Adjust_a2a0(int a, int b);
    void Adjust_a2c0(int a, int b);
    void Adjust_a2e0(int a, int b);
    void Adjust_a300(int a, int b);
    void Adjust_a320(int a, int b);
    void Adjust_a340(int a, int b);
    void Adjust_a360(int a, int b);
    void Adjust_a380(int a, int b);
    void Adjust_a3a0(int a, int b);
    void Adjust_a3c0(int a, int b);
    void Adjust_a3e0(int a, int b);
    void Adjust_a400(int a, int b);
    void Adjust_a430(int a, int b);
    void Adjust_a460(int a, int b);
    void Adjust_a4e0(int a, int b);
    void Adjust_a500(int a, int b);
    void Adjust_a530(int a, int b);
};

// ---------------------------------------------------------------------------
// FreeVec
// ---------------------------------------------------------------------------
struct FreeVec {
    void* m_data;          // +0x00
    s32 m_count;           // +0x04
    s32 m_cap;             // +0x08
    void Release_c460(Allocator* alloc);
    void Release_c4a0(Allocator* alloc);
    void Release_c4e0(Allocator* alloc);
    void Release_c520(Allocator* alloc);
    void Release_c560(Allocator* alloc);
    void Release_c5a0(Allocator* alloc);
    void Release_cf00(Allocator* alloc);
    void Release_cf40(Allocator* alloc);
    void Release_cf80(Allocator* alloc);
    void Release_cfc0(Allocator* alloc);
    void Release_d000(Allocator* alloc);
    void Release_d040(Allocator* alloc);
    void Release_d080(Allocator* alloc);
    void Release_d0c0(Allocator* alloc);
    void Release_d100(Allocator* alloc);
    void Release_d140(Allocator* alloc);
    void Release_d180(Allocator* alloc);
    void Release_d1c0(Allocator* alloc);
    void Release_d200(Allocator* alloc);
    void Release_d2c0(Allocator* alloc);
};
DECOMP_OFFSET_ASSERT(FreeVec, m_data, 0x00);
DECOMP_OFFSET_ASSERT(FreeVec, m_count, 0x04);
DECOMP_OFFSET_ASSERT(FreeVec, m_cap, 0x08);

// ---------------------------------------------------------------------------
// FreeVecG
// ---------------------------------------------------------------------------
struct FreeVecG {
    void* m_data;          // +0x00
    s32 m_count;           // +0x04
    s32 m_cap;             // +0x08
    void Release_ccc0();
    void Release_cd00();
    void Release_cd40();
    void Release_cd80();
    void Release_ce00();
    void Release_ce40();
    void Release_d350();
    void Release_d390();
    void Release_d3d0();
    void Release_d410();
    void Release_d490();
    void Release_d510();
    void Release_d5f0();
    void Release_d630();
    void Release_d670();
    void Release_d6b0();
    void Release_d6f0();
    void Release_d730();
    void Release_d770();
    void Release_d7b0();
    void Release_d7f0();
    void Release_d830();
    void Release_d870();
    void Release_d8b0();
    void Release_d8f0();
    void Release_d9b0();
    void Release_da30();
    void Release_dbc0();
    void Release_de00();
    void Release_de40();
    void Release_de80();
    void Release_dec0();
    void Release_df00();
    void Release_df40();
    void Release_df80();
    void Release_dfc0();
    void Release_e000();
    void Release_e040();
    void Release_e080();
    void Release_e0c0();
    void Release_e100();
    void Release_e1c0();
};
DECOMP_OFFSET_ASSERT(FreeVecG, m_data, 0x00);
DECOMP_OFFSET_ASSERT(FreeVecG, m_count, 0x04);
DECOMP_OFFSET_ASSERT(FreeVecG, m_cap, 0x08);

// ---------------------------------------------------------------------------
// FreeVecG2
// ---------------------------------------------------------------------------
struct FreeVecG2 {
    void* m_data;          // +0x00
    s32 m_count;           // +0x04
    s32 m_cap;             // +0x08
    void Release_cdc0();
    void Release_ce80();
    void Release_d450();
    void Release_d550();
    void Release_d9f0();
    void Release_e200();
};
DECOMP_OFFSET_ASSERT(FreeVecG2, m_data, 0x00);
DECOMP_OFFSET_ASSERT(FreeVecG2, m_count, 0x04);
DECOMP_OFFSET_ASSERT(FreeVecG2, m_cap, 0x08);

// ---------------------------------------------------------------------------
// OffsetA8
// ---------------------------------------------------------------------------
struct OffsetA8 {
    u8 m_pad00[0xa8];      // +0x00
    u8 m_items[0x10];      // +0xa8
    u8* Items_8b60();
    u8* Items_e540();
    u8* Items_e550();
    u8* Items_f8d0();
};
DECOMP_OFFSET_ASSERT(OffsetA8, m_items, 0xa8);

// ---------------------------------------------------------------------------
// VtOnly90
// ---------------------------------------------------------------------------
struct VtOnly90 {
    u32* m_vt;             // +0x00
    void Init_86b0();
    void Init_86e0();
    void Init_8720();
    void Init_8730();
};
DECOMP_OFFSET_ASSERT(VtOnly90, m_vt, 0x00);

// ---------------------------------------------------------------------------
// FindWord
// ---------------------------------------------------------------------------
struct FindWord {
    s32* m_data;           // +0x00
    u16 m_count;           // +0x04
    u16 m_pad06;           // +0x06
    int Find_9a40(const s32* value);
    int Find_f5d0(const s32* value);
    int Find_f6d0(const s32* value);
    int Find_f720(const s32* value);
};
DECOMP_OFFSET_ASSERT(FindWord, m_data, 0x00);
DECOMP_OFFSET_ASSERT(FindWord, m_count, 0x04);

// Free helpers.
extern "C" void fill4_9ba0(int* dst, int count, const int* src);
extern "C" void fill4_9bf0(int* dst, int count, const int* src);
extern "C" void fill4_9c30(int* dst, int count, const int* src);
extern "C" void fill4_9c70(int* dst, int count, const int* src);
extern "C" void fill4_9cb0(int* dst, int count, const int* src);
extern "C" void fill4_9cf0(int* dst, int count, const int* src);
extern "C" void fill4_9d30(int* dst, int count, const int* src);
extern "C" void fill4_9d70(int* dst, int count, const int* src);
extern "C" void fill4_9db0(int* dst, int count, const int* src);
extern "C" void fill4_9df0(int* dst, int count, const int* src);
extern "C" void fill4_9e30(int* dst, int count, const int* src);
extern "C" void fill4_9e70(int* dst, int count, const int* src);
extern "C" void fill4_9eb0(int* dst, int count, const int* src);
extern "C" void fill4_9ef0(int* dst, int count, const int* src);
extern "C" void fill4_9f30(int* dst, int count, const int* src);
extern "C" void fill4_9f80(int* dst, int count, const int* src);
extern "C" void fill4_a0a0(int* dst, int count, const int* src);
extern "C" void fill4_a100(int* dst, int count, const int* src);
extern "C" void fill4_a1f0(int* dst, int count, const int* src);
extern "C" int hash3_f910(int a, int b, int c);
extern "C" u32 mask94_e500(const Mask94* obj);
extern "C" void __stdcall set2_b5a0(Set2Obj* obj, const u8* src);
extern "C" Node26* skipNodes_b270(Node26* node);
extern "C" bool leFloat_4780(float a, const float* b);
extern "C" void copy4_9b20(int* dst, const int* src, int count);
extern "C" void copy4b_9fe0(int* dst, int count, const int* src);
extern "C" int tableAt_16a0(int index);
extern "C" int tableAt2_16b0(int index);
extern "C" float absFloat_1720(float value);
extern "C" float absFloat_56d0(float value);
extern "C" char* nameOf_aea0(char* obj);
extern "C" float dot3_1660(const float* a, const float* b);
extern "C" void unpackColor_b5d0(u32 color, float* out);
extern "C" void empty_0750();
extern "C" void empty_0770();
extern "C" void empty_0790();
extern "C" void empty_07b0();
extern "C" void empty_07f0();
extern "C" void empty_0810();
extern "C" void empty_0830();
extern "C" void empty_0850();
extern "C" void empty_0870();
extern "C" void empty_0890();
extern "C" void empty_08b0();
extern "C" void empty_08d0();
extern "C" void empty_08f0();
extern "C" void empty_0910();
extern "C" void empty_0930();
extern "C" void empty_0950();
extern "C" void empty_0970();
extern "C" void empty_0990();
extern "C" void empty_09b0();
extern "C" void empty_09d0();
extern "C" void empty_09f0();
extern "C" void empty_0a10();
extern "C" void empty_0a30();
extern "C" void empty_0a50();
extern "C" void empty_0a70();
extern "C" void empty_0a90();
extern "C" void empty_0ab0();
extern "C" void empty_0ad0();
extern "C" void empty_0af0();
extern "C" void empty_0b10();
extern "C" void empty_0b30();
extern "C" void empty_0b50();
extern "C" void empty_0b70();
extern "C" void empty_0b90();
extern "C" void empty_0bb0();
extern "C" void empty_0bc0();
extern "C" void empty_0be0();
extern "C" void empty_0bf0();
extern "C" void empty_0c40();
extern "C" void empty_0c50();
extern "C" void empty_0c60();
extern "C" void empty_0c70();
extern "C" void empty_0c80();
extern "C" void empty_0c90();
extern "C" void empty_0ca0();
extern "C" void empty_0cb0();
extern "C" void empty_0cc0();
extern "C" void empty_0cd0();
extern "C" void empty_0ce0();
extern "C" void empty_0cf0();
extern "C" void empty_0d00();
extern "C" void empty_0d10();
extern "C" void empty_0d20();
extern "C" void empty_0d30();
extern "C" void empty_0d40();
extern "C" void empty_0d50();
extern "C" void empty_0d60();
extern "C" void empty_0d70();
extern "C" void empty_0d80();
extern "C" void empty_0d90();
extern "C" void empty_0da0();
extern "C" void empty_0db0();
extern "C" void empty_0dc0();
extern "C" void empty_0dd0();
extern "C" void empty_0de0();
extern "C" void empty_0df0();
extern "C" void empty_0e00();
extern "C" void empty_1250();
extern "C" void empty_1260();
extern "C" void empty_13a0();
extern "C" void empty_13b0();
extern "C" void empty_85e0();
extern "C" void empty_89a0();
extern "C" void empty_9060();
extern "C" void empty_9100();
extern "C" void empty_91b0();
extern "C" void empty_9230();
extern "C" void empty_92b0();
extern "C" void empty_9330();
extern "C" void empty_93b0();
extern "C" void empty_9430();
extern "C" void empty_94b0();
extern "C" void empty_9530();
extern "C" void empty_95b0();
extern "C" void empty_9630();
extern "C" void empty_96b0();
extern "C" void empty_9730();
extern "C" void empty_97b0();
extern "C" void empty_9830();
extern "C" void empty_98f0();
extern "C" void empty_9ab0();
extern "C" void empty_9b90();
extern "C" void empty_9be0();
extern "C" void empty_9f70();
extern "C" void empty_9fd0();
extern "C" void empty_a030();
extern "C" void empty_a040();
extern "C" void empty_a070();
extern "C" void empty_a090();
extern "C" void empty_a0f0();
extern "C" void empty_a130();
extern "C" void empty_a160();
extern "C" void empty_a1d0();
extern "C" void empty_a550();
extern "C" void empty_a560();
extern "C" void empty_a570();
extern "C" void empty_a580();
extern "C" void empty_a590();
extern "C" void empty_a5a0();
extern "C" void empty_a5b0();
extern "C" void empty_a5c0();
extern "C" void empty_a5d0();
extern "C" void empty_a5e0();
extern "C" void empty_a5f0();
extern "C" void empty_a600();
extern "C" void empty_a610();
extern "C" void empty_a620();
extern "C" void empty_a630();
extern "C" void empty_a640();
extern "C" void empty_f750();
extern "C" void empty_f760();
extern "C" void empty_f7f0();
extern "C" void empty_f960();
extern "C" void empty_f9a0();
extern "C" int retArg2_0510(int first, int second);
extern "C" int retArg2_0530(int first, int second);
extern "C" int retArg2_0540(int first, int second);
extern "C" int retArg2_0550(int first, int second);
extern "C" int retArg2_0560(int first, int second);
extern "C" int retArg2_0570(int first, int second);
extern "C" int retArg2_0580(int first, int second);
extern "C" int retArg2_0590(int first, int second);
extern "C" int retArg2_05a0(int first, int second);
extern "C" int retArg2_05b0(int first, int second);
extern "C" int retArg2_05c0(int first, int second);
extern "C" int retArg2_05d0(int first, int second);
extern "C" int retArg2_05e0(int first, int second);
extern "C" int retArg2_05f0(int first, int second);
extern "C" int retArg2_0600(int first, int second);
extern "C" int retArg2_0610(int first, int second);
extern "C" int retArg2_0620(int first, int second);
extern "C" int retArg2_0630(int first, int second);
extern "C" int retArg2_0640(int first, int second);
extern "C" int retArg2_0650(int first, int second);
extern "C" int retArg2_0660(int first, int second);
extern "C" int retArg2_0670(int first, int second);
extern "C" int retArg2_0680(int first, int second);
extern "C" int retArg2_0690(int first, int second);
extern "C" int retArg2_06a0(int first, int second);
extern "C" int retArg2_06b0(int first, int second);
extern "C" int retArg2_06c0(int first, int second);
extern "C" int retArg2_06d0(int first, int second);
extern "C" int retArg2_06e0(int first, int second);
extern "C" int retArg2_06f0(int first, int second);
extern "C" int retArg2_0700(int first, int second);
extern "C" int retArg2_0710(int first, int second);
extern "C" int retArg2_0720(int first, int second);
extern "C" int retArg2_0730(int first, int second);
extern "C" int retArg2_0740(int first, int second);
extern "C" int retArg2_e4b0(int first, int second);
extern "C" int retArg2_e4c0(int first, int second);
extern "C" int retArg2_e4d0(int first, int second);
extern "C" int retArg2_e4e0(int first, int second);
extern "C" int retArg2_e4f0(int first, int second);
extern "C" int retArg2_f830(int first, int second);

} // namespace exe_aa
