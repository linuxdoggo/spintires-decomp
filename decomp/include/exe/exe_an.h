#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x008e0000..0x008fffff leaf helpers (unit exe/exe_an).
//
// Dense range of tiny container/accessor members. Byte-identical code
// repeats across unrelated classes (the linker did not fold them), so each
// struct below models one layout shape and the methods are the individual
// sites, suffixed with their VA. Offsets verified against the retail
// instructions are pinned with DECOMP_OFFSET_ASSERT.
// ---------------------------------------------------------------------------

namespace exe_an {

extern "C" s32 FUN_005973d0(s32 x, void* self, s32 n, s32 sz);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(u32 index);

struct Elem8;
struct Elem12;
struct Elem16;
struct Elem24;
struct Elem48;
struct Elem52;
struct Range3;
struct Range8;
struct Range12;
struct Range16;
struct Range24;
struct Range48;
struct Range52;
struct Count8;
struct Set2;
struct Set1;
struct Zero1;
struct Pair3C;
struct Wide7;
struct Flags4;
struct Push4;
struct Field4;
struct Field14;
struct Field30;
struct Wide3Clear;
struct Fib;
struct Tail3;
struct Wide5;
struct Wide4;
struct Wide6;
struct Wide8;
struct Triple3;
struct Pair;
struct MaskObj;
struct TypeObj;
struct SmallVec;
struct OutPair;
struct OutSrc;
struct TypeObjSub;
struct RefObj;
struct Search16;
struct Elem16Array;
struct Elem16Vec;
struct Elem16B;
struct Elem16VecB;
struct Elem8Array;
struct FindRange8;
struct FindRange12;
struct FindRange24;
struct Link3;
struct Fib10;
struct FibC;
struct SmartPtr;
struct Big16;
struct VtblInit;
struct VtblWide;

struct Elem8 {
    s32 m_key;      // +0x00
    s32 m_extra;    // +0x04
};
DECOMP_OFFSET_ASSERT(Elem8, m_key, 0x00);
DECOMP_OFFSET_ASSERT(Elem8, m_extra, 0x04);
DECOMP_SIZE_ASSERT(Elem8, 8);

struct Elem12 {
    s32 m_v[3];     // +0x00..+0x0b
};
DECOMP_SIZE_ASSERT(Elem12, 12);

struct Elem16 {
    s32 m_v[4];     // +0x00..+0x0f
};
DECOMP_SIZE_ASSERT(Elem16, 16);

struct Elem24 {
    s32 m_v[6];     // +0x00..+0x17
};
DECOMP_SIZE_ASSERT(Elem24, 24);

struct Elem48 {
    s32 m_v[12];    // +0x00..+0x2f
};
DECOMP_SIZE_ASSERT(Elem48, 48);

struct Elem52 {
    s32 m_v[13];    // +0x00..+0x33
};
DECOMP_SIZE_ASSERT(Elem52, 52);

struct Range3 {
    s32* m_begin;   // +0x00
    s32 m_size;     // +0x04
    u32 m_limit;    // +0x08
    Range3& Init800_8e6500();
    Range3& Init800_8e6530();
    Range3& Init800_8e6580();
    Range3& Init800_8e6610();
    Range3& Init800_8e6650();
    Range3& Init800_8e66b0();
    Range3& Init800_8e66f0();
    Range3& Init800_8e6750();
    Range3& Init800_8e6ca0();
    Range3& Init800_8e6cc0();
    Range3& Init800_8e6e00();
    Range3& Init800_8e6e20();
    Range3& Init800_8e6e40();
    Range3& Init800_8e6e60();
    Range3& Init800_8e6e80();
    Range3& Init800_8e6ea0();
    Range3& Init800_8e7ae0();
    Range3& Init800_8ea2c0();
    Range3& Init800_8ea310();
    Range3& Init800_8ea360();
    Range3& Init800_8ea390();
    Range3& Init800_8ea650();
    Range3& Init800_8ea670();
    Range3& Init800_8ea690();
    Range3& Init800_8ea6b0();
    Range3& Init800_8ea6d0();
    Range3& Init800_8ec7d0();
    Range3& Init800_8ec830();
    Range3& Init800_8ec870();
    Range3& Init800_8ecc30();
    Range3& Init800_8ecc50();
    Range3& Init800_8ecc70();
    Range3& Init800_8ee510();
    Range3& Init800_8ee540();
    Range3& Init800_8ee570();
    Range3& Init800_8ee6f0();
    Range3& Init800_8ee730();
    Range3& Init800_8ee750();
    Range3& Init800_8efa30();
    Range3& Init800_8efa80();
    Range3& Init800_8efff0();
    Range3& Init800_8f0010();
    Range3& Init800_8f0030();
    Range3& Init800_8f3f80();
    Range3& Init800_8f3fd0();
    Range3& Init800_8f45d0();
    Range3& Init800_8f4dc0();
    Range3& Init800_8f4de0();
    Range3& Init800_8f4f90();
    Range3& Init800_8f6cd0();
    Range3& Init800_8f7030();
    Range3& Init800_8f7080();
    Range3& Init800_8f70a0();
    Range3& Init800_8f70c0();
    Range3& Init800_8fc8d0();
    Range3& Init800_8fc920();
    Range3& Init800_8fc960();
    Range3& Init800_8fca30();
    Range3& Init800_8fca80();
    Range3& Init800_8fcb40();
    Range3& Init800_8fcb90();
    Range3& Init800_8fcbc0();
    Range3& Init800_8fcc10();
    Range3& Init800_8fcc60();
    Range3& Init800_8fe4d0();
    Range3& Init800_8fe4f0();
    Range3& Init800_8fe510();
    Range3& Init800_8fe530();
    Range3& Init800_8fe550();
    u32 Mask30_8e67b0() const;
    u32 Mask30_8e6880() const;
    u32 Mask30_8e68a0() const;
    u32 Mask30_8e68b0() const;
    u32 Mask30_8e68e0() const;
    u32 Mask30_8e6940() const;
    u32 Mask30_8e6980() const;
    u32 Mask30_8e69c0() const;
    u32 Mask30_8ea3e0() const;
    u32 Mask30_8ea3f0() const;
    u32 Mask30_8ea400() const;
    u32 Mask30_8ea440() const;
    u32 Mask30_8ea450() const;
    u32 Mask30_8ec9b0() const;
    u32 Mask30_8ec9f0() const;
    u32 Mask30_8eca30() const;
    u32 Mask30_8ee5a0() const;
    u32 Mask30_8ee5b0() const;
    u32 Mask30_8ee660() const;
    u32 Mask30_8efae0() const;
    u32 Mask30_8efb20() const;
    u32 Mask30_8f3130() const;
    u32 Mask30_8f4970() const;
    u32 Mask30_8f4990() const;
    u32 Mask30_8f49b0() const;
    u32 Mask30_8f4cc0() const;
    u32 Mask30_8f6e60() const;
    u32 Mask30_8fcd20() const;
    u32 Mask30_8fcd90() const;
    u32 Mask30_8fcde0() const;
    u32 Mask30_8fce20() const;
    u32 Mask30_8fce60() const;
    u32 Mask30_8fcea0() const;
    u32 Mask30_8fcec0() const;
    u32 Mask30_8fcf10() const;
    u32 Mask30_8fcf80() const;
    u32 Mask30_8fcfc0() const;
    u32 Mask30_8fd620() const;
    void ClearSize_8e69f0();
    void ClearSize_8e6ec0();
    void ClearSize_8e7100();
    void ClearSize_8e7110();
    void ClearSize_8e7120();
    void ClearSize_8e7160();
    void ClearSize_8e71a0();
    void ClearSize_8e7290();
    void ClearSize_8ea820();
    void ClearSize_8ea830();
    void ClearSize_8ea840();
    void ClearSize_8ea850();
    void ClearSize_8ec9c0();
    void ClearSize_8eca00();
    void ClearSize_8ee800();
    void ClearSize_8ee810();
    void ClearSize_8ee820();
    void ClearSize_8f0270();
    void ClearSize_8f0c60();
    void ClearSize_8f3200();
    void ClearSize_8f4fb0();
    void ClearSize_8f5000();
    void ClearSize_8f5140();
    void ClearSize_8f5310();
    void ClearSize_8f7250();
    void ClearSize_8fe670();
    void ClearSize_8feb00();
    void ClearSize_8feb50();
    void ClearSize_8fed40();
    void ClearSize_8fed90();
    void ClearSize_8feda0();
    void ClearSize_8fedb0();
    void ClearSize_8fee10();
    void ClearSize_8fee50();
    void ClearSize_8fef40();
    s32* At4_8e6560(int index);
    s32* At4_8e65b0(int index);
    s32* At4_8e65c0(int index);
    s32* At4_8ec6d0(int index);
    s32* At4_8efab0(int index);
    s32* At4_8f6d00(int index);
    s32* At4_8fc900(int index);
    s32* At4_8fca60(int index);
    s32* At4_8fcc40(int index);
    s32* At4_8fcc90(int index);
    Range3& InitFF_8ee860();
    Range3& InitFF_8ef4a0();
    Range3& InitFF_8f3eb0();
    Range3& InitFF_8f3f40();
    Range3& InitFF_8f3f60();
    Range3& InitFF_8f75d0();
    Range3& InitFF_8ff990();
    Range3& InitFF_8fff40();
    u32 Mask31Size_8e6d00() const;
    u32 Mask31Size_8ef4d0() const;
    u32 Mask31Size_8f3ee0() const;
    u32 Mask31Size_8fe490() const;
    Range3& InitOr_8f3060(s32* begin, s32 size, u32 limit);
    Range3& InitOr_8f30b0(s32* begin, s32 size, u32 limit);
    Range3& InitOr_8f3190(s32* begin, s32 size, u32 limit);
    Range3& InitOr_8f31b0(s32* begin, s32 size, u32 limit);
    void SubSize_8ea6f0(s32 v);
    void SubSize_8f5150(s32 v);
    u32 NextCap_8ef4e0() const;
    u32 NextCap_8f3ef0() const;
    void InitDec_8ef970(s32* begin, s32 size, s32 limit);
    void InitDec_8f4490(s32* begin, s32 size, s32 limit);
    s32* End4_8e1e00();
    s32* Last4_8ea2b0();
    Range3& InitFFTail_8f5540();
};
DECOMP_OFFSET_ASSERT(Range3, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(Range3, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Range3, m_limit, 0x08);

struct Range8 {
    Elem8* m_begin;   // +0x00
    s32 m_size;     // +0x04
    u32 m_limit;    // +0x08
    Elem8* At8_8e3380(int index);
    Elem8* At8_8e6640(int index);
    Elem8* At8_8e6680(int index);
    Elem8* At8_8e66e0(int index);
    Elem8* At8_8e6780(int index);
    Elem8* At8_8e6850(int index);
    Elem8* At8_8e6860(int index);
    Elem8* At8_8e6870(int index);
    Elem8* At8_8e6d10(int index);
    Elem8* At8_8e6d60(int index);
    Elem8* At8_8e6d80(int index);
    Elem8* At8_8ea2f0(int index);
    Elem8* At8_8ea340(int index);
    Elem8* At8_8ec730(int index);
    Elem8* At8_8ec780(int index);
    Elem8* At8_8ec860(int index);
    Elem8* At8_8ee5f0(int index);
    Elem8* At8_8efa60(int index);
    Elem8* At8_8f3110(int index);
    Elem8* At8_8f4000(int index);
    Elem8* At8_8f4010(int index);
    Elem8* At8_8fc950(int index);
    Elem8* At8_8fc990(int index);
    Elem8* At8_8fcbf0(int index);
    Elem8* At8_8fcd70(int index);
    Elem8* At8_8fcd80(int index);
    Elem8* At8_8fd5e0(int index);
    Elem8* At8_8fd5f0(int index);
    Elem8* At8_8fe130(int index);
    Elem8* At8_8fe150(int index);
    s32 GetExtra_8e6d20(int index) const;
    s32 GetExtra_8e6d70(int index) const;
    s32 GetExtra_8e6d90(int index) const;
    s32 GetExtra_8f7050(int index) const;
    s32 GetExtra_8fcd00(int index) const;
    s32 GetExtra_8fe140(int index) const;
    s32 GetExtra_8fe160(int index) const;
    s32 GetExtra_8fe190(int index) const;
    Elem8* End8_8f30a0();
    Elem8* End8_8f4570();
    s32 GetKey_8e6d30(int index) const;
    s32 GetKey_8fe4a0(int index) const;
    void SetExtra_8f73b0(int index, s32 v);
    void SetExtra_8fece0(int index, s32 v);
    Elem8* Last8_8f4580();
    void PushChecked_8e74d0(Elem8* v);
    int FindPair_8f4590(Pair* key, int start, int count) const;
};
DECOMP_OFFSET_ASSERT(Range8, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(Range8, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Range8, m_limit, 0x08);

struct Range12 {
    Elem12* m_begin;   // +0x00
    s32 m_size;     // +0x04
    u32 m_limit;    // +0x08
    Elem12* At12_8f4600(int index);
    Elem12* At12_8f49d0(int index);
    Elem12* At12_8f4f20(int index);
    Elem12* At12_8f6bd0(int index);
    Elem12* At12_8fc840(int index);
    s32 Get8_8ef580(int index) const;
    s32 Get8_8f49e0(int index) const;
    s32 Get8_8f4f30(int index) const;
};
DECOMP_OFFSET_ASSERT(Range12, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(Range12, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Range12, m_limit, 0x08);

struct Range16 {
    Elem16* m_begin;   // +0x00
    s32 m_size;     // +0x04
    u32 m_limit;    // +0x08
    Elem16* At16_8e6720(int index);
    Elem16* At16_8e6730(int index);
    Elem16* At16_8f3fb0(int index);
    Elem16* At16_8fcb70(int index);
    Elem16* At16_8fd400(int index);
    Elem16* End16_8e18d0();
    void Set8C_8f40a0(int index, s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(Range16, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(Range16, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Range16, m_limit, 0x08);

struct Range24 {
    Elem24* m_begin;   // +0x00
    s32 m_size;     // +0x04
    u32 m_limit;    // +0x08
    Elem24* At24_8ec6b0(int index);
    Elem24* At24_8fcab0(int index);
    Elem24* At24_8fcac0(int index);
    void SetTail4_8f4680(int index, s32 a, s32 b, s32 c, s32 d);
    void Get16_8f4650(OutPair* out, int index);
};
DECOMP_OFFSET_ASSERT(Range24, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(Range24, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Range24, m_limit, 0x08);

struct Range48 {
    Elem48* m_begin;   // +0x00
    s32 m_size;     // +0x04
    u32 m_limit;    // +0x08
    Elem48* At48_8ec800(int index);
    Elem48* At48_8f30d0(int index);
};
DECOMP_OFFSET_ASSERT(Range48, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(Range48, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Range48, m_limit, 0x08);

struct Range52 {
    Elem52* m_items;   // +0x00
    Elem52* At52_8ec8a0(int index);
};
DECOMP_OFFSET_ASSERT(Range52, m_items, 0x00);

struct Count8 {
    s32 m_0;        // +0x00
    s32 m_4;        // +0x04
    s32 m_count;    // +0x08
    bool* CheckLE_8e6d40(bool* result, s32 v) const;
    bool* CheckLE_8ef5e0(bool* result, s32 v) const;
    bool* CheckLE_8f40f0(bool* result, s32 v) const;
    bool* CheckLE_8f46e0(bool* result, s32 v) const;
    bool* CheckLE_8f7060(bool* result, s32 v) const;
    bool* CheckLE_8fe1a0(bool* result, s32 v) const;
    bool* CheckLE_8fe4b0(bool* result, s32 v) const;
    s32 Size16_8f43b0() const;
    s32 Size12_8ef880() const;
    bool Less4_8e6340(s32, s32, s32 c, s32) const;
};
DECOMP_OFFSET_ASSERT(Count8, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Count8, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Count8, m_count, 0x08);

struct Set2 {
    s32 m_a;   // +0x00
    s32 m_b;   // +0x04
    Set2& Set_8e19a0(s32 a, s32 b);
    Set2& Set_8e3360(s32 a, s32 b);
    Set2& Set_8eb530(s32 a, s32 b);
    Set2& Set_8f38c0(s32 a, s32 b);
    Set2& Set_8fd380(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(Set2, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Set2, m_b, 0x04);

struct Set1 {
    s32 m_v;   // +0x00
    Set1& Set_8e1530(s32 v);
    Set1& Set_8fa610(s32 v);
    void SetVoid_8ee500(s32 v);
};
DECOMP_OFFSET_ASSERT(Set1, m_v, 0x00);

struct Zero1 {
    s32 m_v;   // +0x00
    Zero1& Init_8e1540();
    Zero1& Init_8e1590();
    Zero1& Init_8e1600();
    Zero1& Init_8e81b0();
    Zero1& Init_8f48b0();
    Zero1& Init_8fa5d0();
    Zero1& Init_8fc870();
    Zero1& Init_8fcf60();
    Zero1& Init_8fd420();
    bool IsZero_8e3b50() const;
};
DECOMP_OFFSET_ASSERT(Zero1, m_v, 0x00);

struct Pair3C {
    s32 m_0;   // +0x00
    s32 m_4;   // +0x04
    s32 m_8;   // +0x08
    s32 m_c;   // +0x0c
    bool* NeC_8f6b70(bool* result) const;
    bool* NeC_8f6b90(bool* result) const;
    bool* NeC_8f6bb0(bool* result) const;
    bool* NeC_8fc800(bool* result) const;
    bool* NeC_8fc820(bool* result) const;
    bool* Eq_8e63a0(bool* result, s32 v) const;
};
DECOMP_OFFSET_ASSERT(Pair3C, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Pair3C, m_c, 0x0c);

struct Wide7 {
    s32 m_0;    // +0x00
    s32 m_4;    // +0x04
    u32 m_8;    // +0x08
    s32 m_c;    // +0x0c
    s32 m_10;   // +0x10
    s32 m_14;   // +0x14
    s32 m_18;   // +0x18
    Wide7& Init_8e8020();
    Wide7& Init_8e8040();
    Wide7& Init_8eed70();
    Wide7& Init_8f61b0();
};
DECOMP_OFFSET_ASSERT(Wide7, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Wide7, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Wide7, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Wide7, m_18, 0x18);

struct Flags4 {
    s32 m_0;       // +0x00
    u32 m_flags;   // +0x04
    bool* CheckClear_8ef500(bool* result) const;
    bool* CheckClear_8f3f10(bool* result) const;
};
DECOMP_OFFSET_ASSERT(Flags4, m_flags, 0x04);

struct Push4 {
    s32* m_items;   // +0x00
    s32 m_count;    // +0x04
    s32* Push_8fe570(s32* v);
    s32* Push_8feba0(s32* v);
};
DECOMP_OFFSET_ASSERT(Push4, m_items, 0x00);
DECOMP_OFFSET_ASSERT(Push4, m_count, 0x04);

struct Field4 {
    s32 m_0;   // +0x00
    s32 m_4;   // +0x04
    void Set4_8f7260(s32 v);
};
DECOMP_OFFSET_ASSERT(Field4, m_4, 0x04);

struct Field14 {
    u8 m_pad00[0x14];   // +0x00
    s32 m_14;   // +0x14
    void Set14_8fa800(s32 v);
};
DECOMP_OFFSET_ASSERT(Field14, m_14, 0x14);

struct Field30 {
    u8 m_pad00[0x30];   // +0x00
    s32 m_30;   // +0x30
    void Clear30_8f38e0();
};
DECOMP_OFFSET_ASSERT(Field30, m_30, 0x30);

struct Wide3Clear {
    u8 m_pad00[0x30];   // +0x00
    s32 m_30;   // +0x30
    s32 m_34;   // +0x34
    s32 m_38;   // +0x38
    s32 m_3c;   // +0x3c
    s32 m_40;   // +0x40
    s32 m_44;   // +0x44
    void Clear3_8f5550();
};
DECOMP_OFFSET_ASSERT(Wide3Clear, m_30, 0x30);
DECOMP_OFFSET_ASSERT(Wide3Clear, m_38, 0x38);
DECOMP_OFFSET_ASSERT(Wide3Clear, m_44, 0x44);

struct Fib {
    u8 m_pad00[0x0c];   // +0x00
    s32 m_v[1];   // +0x0c
    s32 Get_8e17b0(int index) const;
};
DECOMP_OFFSET_ASSERT(Fib, m_v, 0x0c);

struct Tail3 {
    u8 m_pad00[0x0c];   // +0x00
    s32 m_c;    // +0x0c
    s32 m_10;   // +0x10
    s32 m_14;   // +0x14
    Tail3& Init800_8e7fb0();
};
DECOMP_OFFSET_ASSERT(Tail3, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(Tail3, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Tail3, m_14, 0x14);

struct Wide5 {
    s32 m_v0;   // +0x00
    s32 m_v4;   // +0x04
    s32 m_v8;   // +0x08
    s32 m_vC;   // +0x0c
    s32 m_v10;  // +0x10
    Wide5& Init_8fa7b0();
};
DECOMP_OFFSET_ASSERT(Wide5, m_v0, 0x00);
DECOMP_OFFSET_ASSERT(Wide5, m_v10, 0x10);

struct Wide4 {
    s32 m_v[4];   // +0x00..+0x0c
    Wide4& Init_8f3910();
};

struct Wide6 {
    s32 m_v[6];   // +0x00..+0x14
    Wide6& Init800_8f80a0();
    Wide6& AssignFrom_8fa7c0(Wide6* src);
};

struct Wide8 {
    s32 m_v[8];   // +0x00..+0x1c
    Wide8& Init800x2_8eb030();
};

struct Triple3 {
    s32 m_a;   // +0x00
    s32 m_b;   // +0x04
    s32 m_c;   // +0x08
    void Set3_8f6e20(s32 a, s32 b, s32 c);
    Triple3& Init3_8f38f0(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(Triple3, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple3, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple3, m_c, 0x08);

struct Pair {
    s32 m_a;   // +0x00
    s32 m_b;   // +0x04
    bool NeMember_8eee00(Pair* other) const;
    s32 EqMember2_8f3830(Pair* other) const;
    s32 EqInt_8fa5e0(Pair* other) const;
    s32 EqBig_8e6350(Big16 other) const;
};
DECOMP_OFFSET_ASSERT(Pair, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Pair, m_b, 0x04);

struct MaskObj {
    u32 m_value;   // +0x00
};
DECOMP_OFFSET_ASSERT(MaskObj, m_value, 0x00);

struct TypeObj {
    s32 m_type;   // +0x00
    bool* Is2_8e8190(bool* result) const;
    bool* Is7_8eedd0(bool* result) const;
    bool* Is4_8eede0(bool* result) const;
    bool* Is5_8eedf0(bool* result) const;
};
DECOMP_OFFSET_ASSERT(TypeObj, m_type, 0x00);

struct SmallVec {
    s32* m_begin;   // +0x00
    s32 m_size;     // +0x04
    u32 m_limit;    // +0x08
    s32 m_buf[1];   // +0x0c
    SmallVec& Init80_8ed320(s32 size);
};
DECOMP_OFFSET_ASSERT(SmallVec, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(SmallVec, m_size, 0x04);
DECOMP_OFFSET_ASSERT(SmallVec, m_limit, 0x08);

struct OutPair {
    s32 m_0;   // +0x00
    s32 m_4;   // +0x04
    s32 m_8;   // +0x08
    s32 m_c;   // +0x0c
    s32 m_10;  // +0x10
    s32 m_14;  // +0x14
};
DECOMP_OFFSET_ASSERT(OutPair, m_10, 0x10);
DECOMP_OFFSET_ASSERT(OutPair, m_14, 0x14);

struct OutSrc {
    s32 m_0;    // +0x00
    u8 m_pad04[0x0c];   // +0x04
    s32 m_10;   // +0x10
    s32 m_14;   // +0x14
    void Get_8fd360(s32 v, OutPair* out) const;
};
DECOMP_OFFSET_ASSERT(OutSrc, m_0, 0x00);
DECOMP_OFFSET_ASSERT(OutSrc, m_10, 0x10);
DECOMP_OFFSET_ASSERT(OutSrc, m_14, 0x14);

struct TypeObjSub {
    s32 m_type;   // +0x00
    TypeObjSub* m_sub;   // +0x04
    bool* Check76_8efba0(bool* result) const;
};
DECOMP_OFFSET_ASSERT(TypeObjSub, m_type, 0x00);
DECOMP_OFFSET_ASSERT(TypeObjSub, m_sub, 0x04);

struct RefObj {
    u8 m_pad00[0x06];   // +0x00
    u16 m_refs16;   // +0x06
    s32 m_refs32;   // +0x08
};
DECOMP_OFFSET_ASSERT(RefObj, m_refs16, 0x06);
DECOMP_OFFSET_ASSERT(RefObj, m_refs32, 0x08);

struct Search16 {
    u8 m_pad00[0x10];   // +0x00
    Elem16* m_items;   // +0x10
    s32 m_count;   // +0x14
    void Store_8fd440(s32 key, s32 value);
};
DECOMP_OFFSET_ASSERT(Search16, m_items, 0x10);
DECOMP_OFFSET_ASSERT(Search16, m_count, 0x14);

struct Elem16Array {
    Elem16* m_items;   // +0x00
    u32 m_limit;   // +0x04
    s32 m_count;   // +0x08
    void InitRange_8f44d0(Elem16* begin, u32 bytes);
};
DECOMP_OFFSET_ASSERT(Elem16Array, m_items, 0x00);
DECOMP_OFFSET_ASSERT(Elem16Array, m_limit, 0x04);
DECOMP_OFFSET_ASSERT(Elem16Array, m_count, 0x08);

struct Elem16Vec {
    Elem16* m_items;   // +0x00
    s32 m_count;   // +0x04
    void Erase_8eccd0(int index);
};
DECOMP_OFFSET_ASSERT(Elem16Vec, m_items, 0x00);
DECOMP_OFFSET_ASSERT(Elem16Vec, m_count, 0x04);

struct Elem16B {
    Elem8 m_a;   // +0x00
    s32 m_b;   // +0x08
    s32 m_c;   // +0x0c
};
DECOMP_OFFSET_ASSERT(Elem16B, m_a, 0x00);
DECOMP_SIZE_ASSERT(Elem16B, 16);

struct Elem16VecB {
    Elem16B* m_items;   // +0x00
    s32 m_count;   // +0x04
    void Erase2_8fe940(int index);
};
DECOMP_OFFSET_ASSERT(Elem16VecB, m_items, 0x00);
DECOMP_OFFSET_ASSERT(Elem16VecB, m_count, 0x04);

struct Elem8Array {
    Elem8* m_items;   // +0x00
    s32 m_count;   // +0x04
    void Erase_8feac0(int index);
};
DECOMP_OFFSET_ASSERT(Elem8Array, m_items, 0x00);
DECOMP_OFFSET_ASSERT(Elem8Array, m_count, 0x04);

struct FindRange8 {
    Elem8* m_begin;   // +0x00
    s32 m_cap;   // +0x04
    s32 m_count;   // +0x08
    int FindNext_8e73e0(int index) const;
    int FindNext_8ff9d0(int index) const;
    int FindNext_8fff80(int index) const;
};
DECOMP_OFFSET_ASSERT(FindRange8, m_count, 0x08);

struct FindRange12 {
    Elem12* m_begin;   // +0x00
    s32 m_cap;   // +0x04
    s32 m_count;   // +0x08
    int FindNext12_8ef5b0(int index) const;
};
DECOMP_OFFSET_ASSERT(FindRange12, m_count, 0x08);

struct FindRange24 {
    Elem24* m_begin;   // +0x00
    s32 m_cap;   // +0x04
    s32 m_count;   // +0x08
    int FindNext24_8f46b0(int index) const;
};
DECOMP_OFFSET_ASSERT(FindRange24, m_count, 0x08);

struct Link3 {
    u8 m_pad00[0x0c];   // +0x00
    Link3* m_next;   // +0x0c
    s32 Get3_8fd310() const;
};
DECOMP_OFFSET_ASSERT(Link3, m_next, 0x0c);

struct Fib10 {
    u8 m_pad00[0x10];   // +0x00
    s32* m_arr;   // +0x10
    s32 Get_8e3ce0(int index, s32) const;
};
DECOMP_OFFSET_ASSERT(Fib10, m_arr, 0x10);

struct FibC {
    u8 m_pad00[0x0c];   // +0x00
    s32* m_arr;   // +0x0c
    s32 Get_8e6bd0(int index) const;
};
DECOMP_OFFSET_ASSERT(FibC, m_arr, 0x0c);

struct SmartPtr {
    RefObj* m_ptr;   // +0x00
    SmartPtr& Assign_8fc9c0(RefObj* p);
    SmartPtr& Assign2_8fcaf0(RefObj* p);
};
DECOMP_OFFSET_ASSERT(SmartPtr, m_ptr, 0x00);

struct Big16 {
    s32 m_0;   // +0x00
    s32 m_4;   // +0x04
    s32 m_8;   // +0x08
    s32 m_c;   // +0x0c
};
DECOMP_OFFSET_ASSERT(Big16, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Big16, m_4, 0x04);

struct VtblInit {
    u32* m_vtable;   // +0x00
    u16 m_4;   // +0x04
    u16 m_type;   // +0x06
    s32 m_8;   // +0x08
    VtblInit& Init59_8e0c60();
    VtblInit& Init60_8e0ca0();
    VtblInit& Init61_8e0cd0();
    VtblInit& Init62_8e0d00();
    VtblInit& Init63_8e1a00();
    VtblInit& Init64_8e3ab0();
    VtblInit& Init65_8e3b70();
    VtblInit& Init68_8f2330();
    VtblInit& Init69_8f6f60();
    VtblInit& Init83_8fa650(s32* v);
    VtblInit& Init106_8fa620();
};
DECOMP_OFFSET_ASSERT(VtblInit, m_vtable, 0x00);
DECOMP_OFFSET_ASSERT(VtblInit, m_type, 0x06);
DECOMP_OFFSET_ASSERT(VtblInit, m_8, 0x08);

struct VtblWide {
    u32* m_vtable;   // +0x00
    u16 m_pad04;   // +0x04
    u16 m_type;   // +0x06
    s32 m_8;   // +0x08
    s32 m_c;   // +0x0c
    s32 m_10;   // +0x10
    s32 m_14;   // +0x14
    s32 m_18;   // +0x18
    s32 m_1c;   // +0x1c
    VtblWide& Init103_8e1780(s32 a, s32 b);
    VtblWide& Init107_8fa850(s32 a, s32 b);
    VtblWide& Init125_8fdbb0(s32 a, s32 b, s32 c);
    VtblWide& Init130_8fdb80(s32 a, s32 b);
    VtblWide& Init131_8fe1c0(s32 a, s32 b);
    VtblWide& Init132_8fe230(s32 a, s32 b);
    VtblWide& Init133_8fe2a0(s32 a, s32 b);
    VtblWide& Init134_8fe310(s32 a, s32 b);
    VtblWide& Init135_8fe380(s32 a, s32 b);
    VtblWide& Init136_8e3740(s32 a, s32 b, s32 c);
    VtblWide& Init137_8e37d0(s32 a, s32 b, s32 c);
};
DECOMP_OFFSET_ASSERT(VtblWide, m_vtable, 0x00);
DECOMP_OFFSET_ASSERT(VtblWide, m_type, 0x06);
DECOMP_OFFSET_ASSERT(VtblWide, m_8, 0x08);
DECOMP_OFFSET_ASSERT(VtblWide, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(VtblWide, m_10, 0x10);
DECOMP_OFFSET_ASSERT(VtblWide, m_14, 0x14);
DECOMP_OFFSET_ASSERT(VtblWide, m_18, 0x18);
DECOMP_OFFSET_ASSERT(VtblWide, m_1c, 0x1c);

struct EmptyBody {
    void Nop_8e1dc0();
    void Nop_8e6520();
    void Nop_8e6550();
    void Nop_8e65a0();
    void Nop_8e6630();
    void Nop_8e6670();
    void Nop_8e66d0();
    void Nop_8e6710();
    void Nop_8e6770();
    void Nop_8e6800();
    void Nop_8e6840();
    void Nop_8e6890();
    void Nop_8e6a60();
    void Nop_8e6a70();
    void Nop_8e6a80();
    void Nop_8e6a90();
    void Nop_8e6aa0();
    void Nop_8e6ab0();
    void Nop_8e6ac0();
    void Nop_8e6ad0();
    void Nop_8e6b60();
    void Nop_8ea2e0();
    void Nop_8ea330();
    void Nop_8ea380();
    void Nop_8ea3b0();
    void Nop_8ea3c0();
    void Nop_8ea3d0();
    void Nop_8ea530();
    void Nop_8ea540();
    void Nop_8ea550();
    void Nop_8ea560();
    void Nop_8ec7f0();
    void Nop_8ec850();
    void Nop_8ec890();
    void Nop_8ec930();
    void Nop_8ec940();
    void Nop_8ec950();
    void Nop_8ec990();
    void Nop_8ec9a0();
    void Nop_8ee530();
    void Nop_8ee560();
    void Nop_8ee590();
    void Nop_8ee690();
    void Nop_8ee6a0();
    void Nop_8ee6b0();
    void Nop_8ee6c0();
    void Nop_8ef440();
    void Nop_8ef450();
    void Nop_8ef480();
    void Nop_8ef490();
    void Nop_8ef530();
    void Nop_8efa50();
    void Nop_8efaa0();
    void Nop_8efb90();
    void Nop_8f05a0();
    void Nop_8f2350();
    void Nop_8f3080();
    void Nop_8f3170();
    void Nop_8f3e50();
    void Nop_8f3e60();
    void Nop_8f3e90();
    void Nop_8f3ea0();
    void Nop_8f3fa0();
    void Nop_8f3ff0();
    void Nop_8f4030();
    void Nop_8f45f0();
    void Nop_8f4610();
    void Nop_8f4620();
    void Nop_8f4980();
    void Nop_8f49a0();
    void Nop_8f49c0();
    void Nop_8f4cd0();
    void Nop_8f6cf0();
    void Nop_8f6e40();
    void Nop_8f6e50();
    void Nop_8fc8f0();
    void Nop_8fc940();
    void Nop_8fc980();
    void Nop_8fc9b0();
    void Nop_8fca50();
    void Nop_8fcaa0();
    void Nop_8fcb60();
    void Nop_8fcbb0();
    void Nop_8fcbe0();
    void Nop_8fcc30();
    void Nop_8fcc80();
    void Nop_8fcd30();
    void Nop_8fcd60();
    void Nop_8fcdc0();
    void Nop_8fce10();
    void Nop_8fce50();
    void Nop_8fce90();
    void Nop_8fceb0();
    void Nop_8fced0();
    void Nop_8fcf20();
    void Nop_8fcf90();
    void Nop_8fd040();
    void Nop_8fd050();
    void Nop_8fd060();
    void Nop_8fd300();
    void Nop_8fd650();
    void Nop_8fd690();
    void Nop_8fdc70();
};

struct FieldView {
    s32 Get2_8fc7b0() const;
    s32 Get2_8fc7c0() const;
    s32 Get2_8fc7d0() const;
    s32 Get2_8fc7e0() const;
    s32 Get2_8fc7f0() const;
    s32 Get2_8fdce0() const;
    s32 Get2_8fa7f0() const;
    s32 Get2_8fd430() const;
    s32 Get2_8fd5d0() const;
    void Clear10_8ff570();
    void Clear10_8ffa50();
    void Clear10_8ffb50();
    void Clear10_8ffc40();
    void Clear10_8ffd30();
    void Clear10_8ffe20();
    s32 Get0_8e0c90() const;
    s32 Get4_8e0c80() const;
    s32 Get10_8e17c0() const;
    s32 Zero_8e1a20();
    void Nop2_8e1a50(s32 a, s32 b);
    s32 ZeroArg_8e0d70(s32 v);
    FieldView& Self_8e3aa0();
    FieldView& SelfArg_8ef4c0(s32 v);
    s32 m_0;    // +0x00
    s32 m_4;    // +0x04
    s32 m_8;    // +0x08
    s32 m_c;    // +0x0c
    s32 m_10;   // +0x10
    s32 m_14;   // +0x14
    s32 m_18;   // +0x18
    s32 m_1c;   // +0x1c
    s32 Get4_8e6570() const;
    s32 Get4_8e65d0() const;
    s32 Get4_8e6740() const;
    s32 Get4_8e6790() const;
    s32 Get4_8e6930() const;
    s32 Get4_8e6970() const;
    s32 Get4_8e69b0() const;
    s32 Get4_8e6db0() const;
    s32 Get4_8ea300() const;
    s32 Get4_8ea350() const;
    s32 Get4_8ec6c0() const;
    s32 Get4_8ec6e0() const;
    s32 Get4_8ec740() const;
    s32 Get4_8ec790() const;
    s32 Get4_8ec810() const;
    s32 Get4_8ee650() const;
    s32 Get4_8efa70() const;
    s32 Get4_8efac0() const;
    s32 Get4_8efad0() const;
    s32 Get4_8f3120() const;
    s32 Get4_8f3fc0() const;
    s32 Get4_8f4020() const;
    s32 Get4_8f4cb0() const;
    s32 Get4_8f6be0() const;
    s32 Get4_8fc910() const;
    s32 Get4_8fc9a0() const;
    s32 Get4_8fca70() const;
    s32 Get4_8fcad0() const;
    s32 Get4_8fcb80() const;
    s32 Get4_8fcc00() const;
    s32 Get4_8fcc50() const;
    s32 Get4_8fcca0() const;
    s32 Get4_8fcf70() const;
    s32 Get4_8fd600() const;
    s32 Get4_8fe120() const;
    void Nop2_8e1a70(s32 a, s32 b);
    void Nop2_8e1a90(s32 a, s32 b);
    void Nop2_8e1ac0(s32 a, s32 b);
    void Nop2_8e1ae0(s32 a, s32 b);
    void Nop2_8e1b20(s32 a, s32 b);
    void Nop2_8e1b40(s32 a, s32 b);
    void Nop2_8e1b50(s32 a, s32 b);
    void Nop2_8e1b60(s32 a, s32 b);
    void Nop2_8e1b70(s32 a, s32 b);
    void Nop2_8e1b80(s32 a, s32 b);
    void Nop2_8e1b90(s32 a, s32 b);
    void Nop2_8e1ba0(s32 a, s32 b);
    void Nop2_8e1bb0(s32 a, s32 b);
    void Nop2_8e1bc0(s32 a, s32 b);
    void Nop2_8e1bd0(s32 a, s32 b);
    void Nop2_8e1be0(s32 a, s32 b);
    void Nop2_8e1bf0(s32 a, s32 b);
    void Nop2_8e1c00(s32 a, s32 b);
    void Nop2_8e1df0(s32 a, s32 b);
    void Nop2_8e23e0(s32 a, s32 b);
    void Nop2_8fdd20(s32 a, s32 b);
    void Nop2_8fdd30(s32 a, s32 b);
    void Nop2_8fdd40(s32 a, s32 b);
    void Nop2_8fdd50(s32 a, s32 b);
    void Nop2_8fdd60(s32 a, s32 b);
    void Nop2_8fdd70(s32 a, s32 b);
    void Nop2_8fdd80(s32 a, s32 b);
    void Nop2_8fdd90(s32 a, s32 b);
    void Nop2_8fdda0(s32 a, s32 b);
    void Nop2_8fddb0(s32 a, s32 b);
    void Nop2_8fddc0(s32 a, s32 b);
    s32 Get0_8e1580() const;
    s32 Get0_8e15f0() const;
    s32 Get0_8e1690() const;
    s32 Get0_8e16a0() const;
    s32 Get0_8e2400() const;
    s32 Get0_8e2880() const;
    s32 Get0_8e2890() const;
    s32 Get0_8e28a0() const;
    s32 Get0_8e3b40() const;
    s32 Get0_8e6da0() const;
    s32 Get0_8e81a0() const;
    s32 Get0_8ec6f0() const;
    s32 Get0_8ec820() const;
    s32 Get0_8ef4f0() const;
    s32 Get0_8efc00() const;
    s32 Get0_8f3090() const;
    s32 Get0_8f3f00() const;
    s32 Get0_8f4560() const;
    s32 Get0_8f4910() const;
    s32 Get0_8f4920() const;
    s32 Get0_8f4960() const;
    s32 Get0_8fa5a0() const;
    s32 Get0_8fa600() const;
    s32 Get0_8fcae0() const;
    s32 Get0_8fcb30() const;
    s32 Get0_8fcdd0() const;
    s32 Get0_8fd410() const;
    s32 Get0_8fd610() const;
    s32 Get0_8fe8d0() const;
    s32 Get0_8fe930() const;
    s32 Zero_8e1d60();
    s32 Zero_8fd3b0();
    s32 Zero_8fd5b0();
    s32 Zero_8fdc40();
    s32 Zero_8fdd10();
    s32 Zero_8fe210();
    s32 Zero_8fe280();
    s32 Zero_8fe2f0();
    s32 Zero_8fe360();
    s32 Zero_8fe3d0();
    s32 ZeroArg_8e1a30(s32 v);
    s32 ZeroArg_8e1a40(s32 v);
    s32 ZeroArg_8e1a60(s32 v);
    s32 ZeroArg_8e1ad0(s32 v);
    s32 ZeroArg_8e1b10(s32 v);
    s32 ZeroArg_8e1b30(s32 v);
    s32 ZeroArg_8e39e0(s32 v);
    s32 Get10_8fd5c0() const;
    s32 Get10_8fe220() const;
    s32 Get10_8fe290() const;
    s32 Get10_8fe300() const;
    s32 Get10_8fe370() const;
    s32 Get10_8fe410() const;
    s32 Get18_8f3430() const;
    s32 Get18_8fdd00() const;
    s32 Get18_8fe200() const;
    s32 Get18_8fe270() const;
    s32 Get18_8fe2e0() const;
    s32 Get18_8fe350() const;
    s32 Get18_8fe3c0() const;
    s32 Get1C_8fdcf0() const;
    s32 Get1C_8fe1f0() const;
    s32 Get1C_8fe260() const;
    s32 Get1C_8fe2d0() const;
    s32 Get1C_8fe340() const;
    s32 Get1C_8fe3b0() const;
    s32 GetC_8e1f10() const;
    s32 GetC_8facd0() const;
    s32 GetC_8fd560() const;
    s32 GetC_8fdc20() const;
    s32 GetC_8ff0e0() const;
    s32 Get8_8e3700() const;
    s32 Get8_8f3820() const;
    s32 Get8_8fa670() const;
    void Nop1_8fa8f0(s32 v);
    void Nop1_8fa900(s32 v);
    void Nop1_8fdc50(s32 v);
    void Nop1_8fdc60(s32 v);
    FieldView& SelfArg_8eff30(s32 v);
    FieldView& SelfArg_8f3ed0(s32 v);
    FieldView& SelfArg_8f4e50(s32 v);
    FieldView& Self_8e6380();
    FieldView& Self_8f4d00();
    s32* AddrC_8e3bb0();
    s32* AddrC_8ef410();
    s32 IncArg_8e1d90(s32 v);
    s32 IncArg_8fd3c0(s32 v);
    s32 OneArg_8fa9f0(s32 v);
    s32 OneArg_8fad80(s32 v);
};
DECOMP_OFFSET_ASSERT(FieldView, m_0, 0x00);
DECOMP_OFFSET_ASSERT(FieldView, m_4, 0x04);
DECOMP_OFFSET_ASSERT(FieldView, m_8, 0x08);
DECOMP_OFFSET_ASSERT(FieldView, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(FieldView, m_10, 0x10);
DECOMP_OFFSET_ASSERT(FieldView, m_14, 0x14);
DECOMP_OFFSET_ASSERT(FieldView, m_18, 0x18);
DECOMP_OFFSET_ASSERT(FieldView, m_1c, 0x1c);
DECOMP_SIZE_ASSERT(FieldView, 0x20);

struct VtblStore {
    u32 m_vtable;   // +0x00
    void Set_8e0c50();
    void SetV_8e0cc0();
    void SetV_8e0cf0();
    void SetV_8e18c0();
    void SetV_8e1c10();
    void SetV_8e23f0();
    void SetV_8fad90();
    void SetV_8fdcd0();
    void SetV2_8e0d20();
    void SetV2_8e39d0();
    void SetV2_8ecb50();
    void SetV2_8f3180();
    void SetV2_8fa680();
};
DECOMP_OFFSET_ASSERT(VtblStore, m_vtable, 0x00);
DECOMP_SIZE_ASSERT(VtblStore, 0x04);
struct VtblDispatch;
struct DispatchVtbl {
    void* m_0;      // +0x00
    void* m_4;      // +0x04
    void* m_8;      // +0x08
    void* m_c;      // +0x0c
    void (__thiscall *m_fn)(VtblDispatch* self, int a, int b);  // +0x10
};
DECOMP_OFFSET_ASSERT(DispatchVtbl, m_fn, 0x10);

struct VtblDispatch {
    DispatchVtbl* m_vtable;  // +0x00
    void F_8e68f0(int a, int b);
    void F_8e6950(int a, int b);
    void F_8e6990(int a, int b);
    void F_8e69d0(int a, int b);
    void F_8e6a30(int a, int b);
    void F_8ea460(int a, int b);
    void F_8ea480(int a, int b);
    void F_8ea4b0(int a, int b);
    void F_8eca10(int a, int b);
    void F_8ee630(int a, int b);
    void F_8ee670(int a, int b);
    void F_8efb30(int a, int b);
    void F_8f3140(int a, int b);
    void F_8f4c80(int a, int b);
    void F_8fcda0(int a, int b);
    void F_8fcfa0(int a, int b);
    void F_8fcfd0(int a, int b);
    void F_8fd630(int a, int b);
    void F_8e6910(int a, int b);
    void F_8ea4e0(int a, int b);
    void F_8ea500(int a, int b);
    void F_8efb60(int a, int b);
    void F_8f6e70(int a, int b);
    void F_8fcd40(int a, int b);
    void F_8fcdf0(int a, int b);
    void F_8fd000(int a, int b);
    void F_8fd020(int a, int b);
    void F_8e6a00(int a, int b);
    void F_8f4c60(int a, int b);
    void F_8fce70(int a, int b);
    void F_8e68c0(int a, int b);
    void F_8f4ce0(int a, int b);
    void F_8ee600(int a, int b);
    void F_8fce30(int a, int b);
};
DECOMP_OFFSET_ASSERT(VtblDispatch, m_vtable, 0x00);

struct AllocVtbl {
    void* m_0;      // +0x00
    void* m_4;      // +0x04
    void* m_8;      // +0x08
    void* m_c;      // +0x0c
    void (__thiscall *m_free)(void* self, void* p, u32 size);  // +0x10
};
DECOMP_OFFSET_ASSERT(AllocVtbl, m_free, 0x10);

struct Allocator {
    AllocVtbl* m_vtable;  // +0x00
};
DECOMP_OFFSET_ASSERT(Allocator, m_vtable, 0x00);

struct ReleaseObj {
    void* m_ptr;    // +0x00
    s32 m_4;        // +0x04
    u32 m_8;        // +0x08
    void Release_8e78e0();
    void Release_8e7600(u32 a);
    void Release_8e7010(u32 arg);
    void Release_8e7050(u32 arg);
    void Release_8e7500();
    void Release_8e7540();
    void Release_8e7580(u32 arg);
    void Release_8e75c0(u32 arg);
    void Release_8e7640(u32 arg);
    void Release_8e7680(u32 arg);
    void Release_8e76e0(u32 arg);
    void Release_8e7800();
    void Release_8e7860();
    void Release_8e78a0();
    void Release_8e79e0();
    void Release_8e7b00();
    void Release_8e7b60();
    void Release_8e7da0();
    void Release_8eaa20(u32 arg);
    void Release_8eaa60(u32 arg);
    void Release_8eaaa0(u32 arg);
    void Release_8eaae0(u32 arg);
    void Release_8eac60();
    void Release_8ead60();
    void Release_8eae80();
    void Release_8eaf80();
    void Release_8ecd80(u32 arg);
    void Release_8ece00(u32 arg);
    void Release_8ed0d0();
    void Release_8ed2a0();
    void Release_8ed3a0();
    void Release_8ee960(u32 arg);
    void Release_8ee9a0(u32 arg);
    void Release_8ee9e0(u32 arg);
    void Release_8eeab0();
    void Release_8eebc0();
    void Release_8f0560(u32 arg);
    void Release_8f1260();
    void Release_8f1310(u32 arg);
    void Release_8f1520();
    void Release_8f1710();
    void Release_8f3300(u32 arg);
    void Release_8f5260(u32 arg);
    void Release_8f52a0(u32 arg);
    void Release_8f5320(u32 arg);
    void Release_8f58b0();
    void Release_8f58f0();
    void Release_8f5930();
    void Release_8f5c50();
    void Release_8f5c90();
    void Release_8f5cd0();
    void Release_8f7410(u32 arg);
    void Release_8f7630();
    void Release_8f7670();
    void Release_8f76b0();
    void Release_8f79c0();
    void Release_8f7a00();
    void Release_8f7a40();
    void Release_8f7a80();
    void Release_8f8060();
    void Release_8fe680(u32 arg);
    void Release_8fed00();
    void Release_8fed50(u32 arg);
    void Release_8fee90(u32 arg);
    void Release_8feed0(u32 arg);
    void Release_8e7920();
    void Release_8e7960();
    void Release_8e79a0();
    void Release_8e7ba0();
    void Release_8e7c30();
    void Release_8e7cd0();
    void Release_8e7d60();
    void Release_8eaca0();
    void Release_8eace0();
    void Release_8ead20();
    void Release_8eaec0();
    void Release_8eaf00();
    void Release_8eaf40();
    void Release_8ed110();
    void Release_8ed2e0();
    void Release_8eeb00();
    void Release_8eeb40();
    void Release_8eec10();
    void Release_8eec50();
    void Release_8f0c20();
    void Release_8f12d0();
    void Release_8f3390();
    void Release_8f34d0();
};
DECOMP_OFFSET_ASSERT(ReleaseObj, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(ReleaseObj, m_4, 0x04);
DECOMP_OFFSET_ASSERT(ReleaseObj, m_8, 0x08);

struct TlsArg {
    s32 m_0;    // +0x00
    u16 m_4;    // +0x04
};
DECOMP_OFFSET_ASSERT(TlsArg, m_0, 0x00);
DECOMP_OFFSET_ASSERT(TlsArg, m_4, 0x04);

struct TlsVtbl {
    void* m_0;      // +0x00
    TlsArg* (__thiscall *m_fn4)(void* self, u32 v);  // +0x04
    void (__thiscall *m_fn)(void* self, void* p, u32 n);  // +0x08
};
DECOMP_OFFSET_ASSERT(TlsVtbl, m_fn, 0x08);

struct TlsObj {
    TlsVtbl* m_vtable;  // +0x00
};
DECOMP_OFFSET_ASSERT(TlsObj, m_vtable, 0x00);

struct TlsHolder {
    u8 m_pad[0x2c];     // +0x00..+0x2b
    TlsObj* m_obj;      // +0x2c
};
DECOMP_OFFSET_ASSERT(TlsHolder, m_obj, 0x2c);

struct DtorObj {
    u32 m_vtable;   // +0x00
    u16 m_4;        // +0x04
    DtorObj* Destroy_8e1710(u32 flags);
    DtorObj* Destroy_8e18e0(u32 flags);
    DtorObj* Destroy_8e1920(u32 flags);
    DtorObj* Destroy_8e25c0(u32 flags);
    DtorObj* Destroy_8e2600(u32 flags);
    DtorObj* Destroy_8e27c0(u32 flags);
    DtorObj* Destroy_8fdad0(u32 flags);
    DtorObj* Destroy_8fdde0(u32 flags);
    DtorObj* Destroy_8e2800(u32 flags);
    DtorObj* Destroy_8e38f0(u32 flags);
    DtorObj* Destroy_8e3b00(u32 flags);
    DtorObj* Destroy_8e6c10(u32 flags);
    DtorObj* Destroy_8ecf30(u32 flags);
    DtorObj* Destroy_8f3270(u32 flags);
    DtorObj* Destroy_8f6ff0(u32 flags);
    DtorObj* Destroy_8fd0d0(u32 flags);
};
DECOMP_OFFSET_ASSERT(DtorObj, m_vtable, 0x00);
DECOMP_OFFSET_ASSERT(DtorObj, m_4, 0x04);

struct Tri {
    s32 m_0;    // +0x00
    s32 m_4;    // +0x04
    s32 m_8;    // +0x08
    void Swap_8e65e0(Tri* other);
    void Swap_8ec700(Tri* other);
    void Swap_8ec750(Tri* other);
    void Swap_8ec7a0(Tri* other);
    void Swap_8f30e0(Tri* other);
};
DECOMP_OFFSET_ASSERT(Tri, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Tri, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Tri, m_8, 0x08);
DECOMP_SIZE_ASSERT(Tri, 12);


// Free helpers.
void TlsCallC_8eff00(void* p);
void TlsCallRet_8e16b0(u32 v);
void TlsCallC_8e3610(void* p);
void TlsCallC_8e6c70(void* p);
void TlsCallC_8ea590(void* p);
void TlsCallC_8ecb90(void* p);
void TlsCallC_8efbd0(void* p);
void TlsCallC_8eff90(void* p);
void TlsCallC_8f4e20(void* p);
void TlsCallC_8f4ec0(void* p);
void TlsCallC_8f6eb0(void* p);
void TlsCallC_8fd180(void* p);
void TlsCallC_8fd1d0(void* p);
void TlsCallC_8fe440(void* p);
void TlsCallRet_8e6b70(u32 v);
void TlsCallRet_8f3210(u32 v);
void TlsCallRet_8f4d10(u32 v);
void TlsCallRet_8f4d40(u32 v);
void TlsCallRet_8fd070(u32 v);
void TlsCall_8e16e0(TlsArg* p);
void TlsCall_8e1750(TlsArg* p);
void TlsCall_8e32f0(TlsArg* p);
void TlsCall_8e38c0(TlsArg* p);
void TlsCall_8e3ad0(TlsArg* p);
void TlsCall_8e6ba0(TlsArg* p);
void TlsCall_8e6be0(TlsArg* p);
void TlsCall_8e7e60(TlsArg* p);
void TlsCall_8ecb60(TlsArg* p);
void TlsCall_8ecf00(TlsArg* p);
void TlsCall_8eed40(TlsArg* p);
void TlsCall_8f3240(TlsArg* p);
void TlsCall_8f6fc0(TlsArg* p);
void TlsCall_8fd0a0(TlsArg* p);
s32 GetArg2_8ef420(s32 a, s32 b);
s32 GetArg2_8ef430(s32 a, s32 b);
s32 GetArg2_8ef460(s32 a, s32 b);
s32 GetArg2_8ef470(s32 a, s32 b);
s32 GetArg2_8f3040(s32 a, s32 b);
s32 GetArg2_8f3050(s32 a, s32 b);
s32 GetArg2_8f3e30(s32 a, s32 b);
s32 GetArg2_8f3e40(s32 a, s32 b);
s32 GetArg2_8f3e70(s32 a, s32 b);
s32 GetArg2_8f3e80(s32 a, s32 b);
s32 Add2_8e6a20(s32 a, s32 b);
s32 Add2_8e6a50(s32 a, s32 b);
s32 Add2_8ea4a0(s32 a, s32 b);
s32 Add2_8ea4d0(s32 a, s32 b);
s32 Add2_8ea520(s32 a, s32 b);
s32 Add2_8ee620(s32 a, s32 b);
s32 Add2_8efb50(s32 a, s32 b);
s32 Add2_8efb80(s32 a, s32 b);
s32 Add2_8f3160(s32 a, s32 b);
s32 Add2_8f4ca0(s32 a, s32 b);
s32 Add2_8fcff0(s32 a, s32 b);
void OutFF_8ef3c0(s32* out);
void OutFF_8f3870(s32* out);
bool Valid_8ef3d0(s32* p);
bool Valid_8f3880(s32* p);
bool IsPow2_8ef520(u32 v);
bool IsPow2_8f3f30(u32 v);
u32 Hash_8ef3a0(s32* p, u32 mask);
u32 Hash_8f3850(s32* p, u32 mask);
s32 RoundCap16_8f44b0(s32 n);
s32 RoundCap12_8ef990(s32 n);
bool EqPtr_8ef3e0(Pair* a, Pair* b);
s32 EqPtr2_8f3890(Pair* a, Pair* b);
void Fill12F_8f5970(s32* dst, s32 n);
void Fill4_8e1660(s32* dst, s32 n, s32* src);
void Fill4_8e6810(s32* dst, s32 n, s32* src);
void Fill4_8ea410(s32* dst, s32 n, s32* src);
void Fill4_8f6d80(s32* dst, s32 n, s32* src);
void Fill4_8fcee0(s32* dst, s32 n, s32* src);
void Fill4_8fcf30(s32* dst, s32 n, s32* src);
void Fill4_8fe3e0(s32* dst, s32 n, s32* src);
void Copy4_8f6df0(s32* dst, s32 n, s32* src);
void FillZero4_8efaf0(s32* dst, s32 n);
void Fill4Checked_8f0200(s32* dst, s32 n, s32* src);
void FillZero16_8fee20(s32* dst, s32 n);
void FillZero8_8fee60(s32* dst, s32 n);
void Copy8x2_8e3390(s32* dst, s32 n, s32* src);
void Copy8x2_8ec8c0(s32* dst, s32 n, s32* src);
void Copy8x2_8ee5c0(s32* dst, s32 n, s32* src);
s32 Find24_8fd200(s32 key, Range24* r);
void Copy8Checked_8e70d0(s32* dst, s32 n, s32* src);
void Copy8Checked_8ea780(s32* dst, s32 n, s32* src);
void Copy8Checked_8ea7b0(s32* dst, s32 n, s32* src);
void Copy8Checked_8f01d0(s32* dst, s32 n, s32* src);
void Copy8Checked_8f31d0(s32* dst, s32 n, s32* src);
void Copy12Checked_8f52e0(s32* dst, s32 n, s32* src);
void Copy16Checked_8e7090(s32* dst, s32 n, s32* src);
void Copy16Skip_8e6b20(s32* dst, s32 n, s32* src);
void CopyRef_8ea7e0(RefObj** dst, int n, RefObj** src);
void Copy24Checked_8ee7b0(s32* dst, s32 n, s32* src);
void Copy24Skip_8fedc0(s32* dst, s32 n, s32* src);
void Fill34Zero_8ed450(s32* dst, s32 n);
s32* Validate_8f25f0(s32* p, s32 size);

struct AnVObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4();
};

struct AnVHolder {
    AnVObj* m_p;    // +0x00
    int Call4_8e8310();
};


// Buffer-destructor family with two vtable stores and allocator free.
struct Dtor72Holder {
    u8 m_pad[0xc];      // +0x00..+0x0b
    Allocator* m_alloc; // +0x0c
};
DECOMP_OFFSET_ASSERT(Dtor72Holder, m_alloc, 0x0c);

struct Dtor72 {
    u32 m_vtable;           // +0x00
    u8 m_pad[8];            // +0x04..+0x0b
    void* m_c;              // +0x0c
    s32 m_10;               // +0x10
    s32 m_14;               // +0x14
    Dtor72Holder* m_18;     // +0x18
    void Destroy_8ff520();
    void Destroy_8ffb00();
    void Destroy_8ffbf0();
    void Destroy_8ffce0();
    void Destroy_8ffdd0();
};
DECOMP_OFFSET_ASSERT(Dtor72, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(Dtor72, m_14, 0x14);
DECOMP_OFFSET_ASSERT(Dtor72, m_18, 0x18);

// Ref-counted pointer holder families.
struct Ref5953 {
    void AddRef();  // 0x00595340
    void Release(); // 0x005953e0
};
struct RefHolder22 {
    Ref5953* m_ptr;  // +0x00
    void Clear_8e15a0();
    void Clear_8e1610();
    void Clear_8f48c0();
    void Clear_8fc880();
    void Clear_8fd2e0();
    void Assign_8e1550(Ref5953* p);
    void Assign_8e15c0(Ref5953* p);
    void Assign_8e1630(Ref5953* p);
    void Assign_8f48e0(Ref5953* p);
    void Assign_8fc8a0(Ref5953* p);
};
DECOMP_OFFSET_ASSERT(RefHolder22, m_ptr, 0x00);

// Comparator / hash-table wrapper families.
struct CmpC {
    s32 m_0;    // +0x00
    s32 m_4;    // +0x04
    s32 m_8;    // +0x08
    void LessEq(bool* out, s32 v);
};
DECOMP_OFFSET_ASSERT(CmpC, m_8, 0x08);

struct W22 {
    CmpC m_cmp;  // +0x00
    bool* Set_8e1510(bool* out, s32 v);
    bool* Set_8e6440(bool* out, s32 v);
    bool* Set_8e64e0(bool* out, s32 v);
    bool* Set_8ea290(bool* out, s32 v);
    bool* Set_8fc6e0(bool* out, s32 v);
    bool* Set_8fc780(bool* out, s32 v);
};

struct Table {
    s32 Find(s32 key, s32 limit);
};
struct W18 {
    u8 m_pad[0xc];  // +0x00..+0x0b
    Table m_tab;    // +0x0c
    s32 Lookup_8e6f50(s32 key);
    s32 Lookup_8e6f70(s32 key);
    s32 Lookup_8fe7b0(s32 key);
    s32 Lookup_8fe840(s32 key);
};
DECOMP_OFFSET_ASSERT(W18, m_tab, 0x0c);

// FUN_005973d0 grow-template families (capacity mask 0x3fffffff, double-and-clamp).
template<s32 ELEM> struct Grow53 {
    s32 m_0;    // +0x00
    s32 m_4;    // +0x04  size
    s32 m_8;    // +0x08  capacity | flags
    void Set(s32 x, s32 n) {
        s32 cap = m_8 & 0x3fffffff;
        if (cap < n) {
            cap *= 2;
            if (n >= cap) cap = n;
            FUN_005973d0(x, this, cap, ELEM);
        }
        m_4 = n;
    }
    void Set_8e6f10(s32 x, s32 n);
    void Set_8ecd10(s32 x, s32 n);
    void Set_8ed090(s32 x, s32 n);
    void Set_8f75f0(s32 x, s32 n);
    void Set_8fea20(s32 x, s32 n);
};
DECOMP_OFFSET_ASSERT(Grow53<4>, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Grow53<4>, m_8, 0x08);

template<s32 X> struct Append66 {
    s32 m_0;    // +0x00  data pointer
    s32 m_4;    // +0x04  size
    s32 m_8;    // +0x08  capacity | flags
    s32* AppendA(s32 x, s32 n) {
        s32 old = m_4;
        s32 need = old + n;
        s32 cap = m_8 & 0x3fffffff;
        if (cap < need) {
            cap *= 2;
            if (need >= cap) cap = need;
            FUN_005973d0(x, this, cap, 4);
        }
        s32* data = (s32*)m_0;
        m_4 += n;
        return data + old;
    }
    s32* AppendB(s32 n) {
        s32 old = m_4;
        s32 need = old + n;
        s32 cap = m_8 & 0x3fffffff;
        if (cap < need) {
            cap *= 2;
            if (need >= cap) cap = need;
            FUN_005973d0(X, this, cap, 4);
        }
        s32* data = (s32*)m_0;
        m_4 += n;
        return data + old;
    }
    s32* Append_8e3930(s32 x, s32 n);
    s32* Append_8e3980(s32 n);
    s32* Append_8fe760(s32 x, s32 n);
    s32* Append_8fffb0(s32 n);
};
DECOMP_OFFSET_ASSERT(Append66<0xc9d034>, m_4, 0x04);

template<s32 X, s32 ELEM> struct Grow49 {
    s32 m_0;    // +0x00
    s32 m_4;    // +0x04
    s32 m_8;    // +0x08  capacity | flags
    s32* Grow(s32 n) {
        s32 cap = m_8 & 0x3fffffff;
        if (cap < n) {
            cap *= 2;
            if (n >= cap) cap = n;
            return (s32*)FUN_005973d0(X, this, cap, ELEM);
        }
        return 0;
    }
    s32* Grow_8f5670(s32 n);
    s32* Grow_8ff950(s32 n);
};
typedef Grow49<0xc9d02c, 16> Grow49_16_16;
DECOMP_OFFSET_ASSERT(Grow49_16_16, m_8, 0x08);

// Vtable-slot dispatch families (0x008e..0x008f): outer object holds a pointer
// to an inner object whose vtable slot SLOT selects the target method.
template<int SLOT> struct TSlotVtbl {
    void* m_pad[SLOT / 4];
    void (__thiscall *m_fn)(void* self, s32 a);
};
template<int SLOT> struct TSlotInner {
    TSlotVtbl<SLOT>* m_vtable;  // +0x00
    void Dispatch(s32 a) { m_vtable->m_fn(this, a); }
};
template<int SLOT> struct TDispatcher {
    u8 m_pad[0xc];      // +0x00..+0x0b
    u32 m_holder;       // +0x0c
    s32 m_bias;         // +0x10
    void Call(s32 a) {
        TSlotInner<SLOT>* inner = *(TSlotInner<SLOT>**)(m_holder + 0x10);
        inner->Dispatch(a + m_bias);
    }
    void Call_8faa00(s32 a);
    void Call_8faa50(s32 a);
    void Call_8faaa0(s32 a);
    void Call_8faaf0(s32 a);
    void Call_8fab40(s32 a);
    void Call_8fab90(s32 a);
    void Call_8fabe0(s32 a);
};
DECOMP_OFFSET_ASSERT(TDispatcher<0x2c>, m_holder, 0x0c);
DECOMP_OFFSET_ASSERT(TDispatcher<0x2c>, m_bias, 0x10);

template<int SLOT> struct T2SlotVtbl {
    void* m_pad[SLOT / 4];
    void (__thiscall *m_fn)(void* self, s32 a, s32 b);
};
template<int SLOT> struct T2SlotInner {
    T2SlotVtbl<SLOT>* m_vtable;  // +0x00
    void Dispatch(s32 a, s32 b) { m_vtable->m_fn(this, a, b); }
};
template<int SLOT> struct TDispatcher2 {
    u8 m_pad[0xc];      // +0x00..+0x0b
    u32 m_holder;       // +0x0c
    s32 m_bias;         // +0x10
    void Call(s32 a, s32 b) {
        T2SlotInner<SLOT>* inner = *(T2SlotInner<SLOT>**)(m_holder + 0x10);
        inner->Dispatch(a + m_bias, b);
    }
    void Call_8faa20(s32 a, s32 b);
    void Call_8faa70(s32 a, s32 b);
    void Call_8fab10(s32 a, s32 b);
    void Call_8fabb0(s32 a, s32 b);
    void Call_8fac00(s32 a, s32 b);
};

template<int SLOT> struct T25Vtbl {
    void* m_pad[SLOT / 4];
    void (__thiscall *m_fn)(void* self, s32 a, s32 b);
};
template<int SLOT> struct T25Inner {
    T25Vtbl<SLOT>* m_vtable;  // +0x00
    void Dispatch(s32 a, s32 b) { m_vtable->m_fn(this, a, b); }
};
template<int SLOT> struct T25Outer {
    T25Inner<SLOT>* m_0;    // +0x00
    s32 m_4;                // +0x04
    void Call1(s32 a) { m_0->Dispatch(m_4, a); }
    void Call2(s32 a, s32 b) { m_0->Dispatch(m_4, a); }
    void Call_8e8230(s32 a);
    void Call_8e8250(s32 a);
    void Call_8e82f0(s32 a);
    void Call_8e8380(s32 a, s32 b);
    void Call_8e83a0(s32 a);
    void Call_8e83c0(s32 a);
};
DECOMP_OFFSET_ASSERT(T25Outer<0x44>, m_4, 0x04);

template<int SLOT> struct DVtbl {
    void* m_pad[SLOT / 4];
    void (__thiscall *m_fn)(void* self);
};
template<int SLOT> struct DInner {
    DVtbl<SLOT>* m_vtable;  // +0x00
    void Dispatch() { m_vtable->m_fn(this); }
};
template<int INNER_OFF, int SLOT> struct DOuterAt {
    u8 m_pad[INNER_OFF];
    DInner<SLOT>* m_inner;
    void Call();
};
typedef DOuterAt<8, 0x10> DOuterAt_8_10;
DECOMP_OFFSET_ASSERT(DOuterAt_8_10, m_inner, 0x08);

template<int SLOT> struct DOuter0 {
    DInner<SLOT>* m_inner;  // +0x00
    void Call();
};

struct AnKindVtbl;
struct AnKindObj {
    AnKindVtbl* m_vtable;   // +0x00
    u8 m_pad[0x0c];         // +0x04..+0x0f
    void* m_10;             // +0x10
    u8 m_pad2[0x08];        // +0x14..+0x1b
    s32 m_1c;               // +0x1c
    template<s32 K> void CopyKind(void* src, s32 count);
    void Copy1_8e20c0(void* src, s32 count);
    void Copy2_8e2100(void* src, s32 count);
    void Copy3_8e2140(void* src, s32 count);
    void Copy5_8e21e0(void* src, s32 count);
    void Copy6_8e2220(void* src, s32 count);
    void Copy7_8e2260(void* src, s32 count);
    void Copy8_8e22a0(void* src, s32 count);
    void Copy9_8e22e0(void* src, s32 count);
    void Copy10_8e2320(void* src, s32 count);
    void Copy11_8e2360(void* src, s32 count);
    void Copy20_8e23a0(void* src, s32 count);
};
DECOMP_OFFSET_ASSERT(AnKindObj, m_10, 0x10);
DECOMP_OFFSET_ASSERT(AnKindObj, m_1c, 0x1c);

struct AnAllocTarget {
    void Helper(Allocator* a, void* p, u32 n);
    void Helper_8e7840(Allocator* a, void* p, u32 n);
    void Helper_5bf070(Allocator* a, void* p, u32 n);
    void Helper_5bfb80(Allocator* a, void* p, u32 n);
    void Helper_8f7120(Allocator* a, void* p, u32 n);
};

struct AnPool {
    void Release_8ee710(void* p, u32 n);
    void Release_008e7b40(void* p, u32 n);
    void Release_008f5ba0(void* p, u32 n);
    void Release_008f7390(void* p, u32 n);
    void Release_008f75b0(void* p, u32 n);
    void Release_008fccb0(void* p, u32 n);
    void Release_008fe170(void* p, u32 n);
    void Release_008fe470(void* p, u32 n);
};


} // namespace exe_an
