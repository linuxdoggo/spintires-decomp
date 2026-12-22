#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x008c0000..0x008dffff leaf helpers (unit exe/exe_am).
//
// Dense range of tiny container/accessor members. Byte-identical code
// repeats across unrelated classes (the linker did not fold them), so each
// struct below models one layout shape and the methods are the individual
// sites, suffixed with their VA. Offsets verified against the retail
// instructions are pinned with DECOMP_OFFSET_ASSERT.
// ---------------------------------------------------------------------------

namespace exe_am {

// ---------------------------------------------------------------------------
// 12-byte (begin pointer, size, capacity-with-flag-bits) triple.
// ---------------------------------------------------------------------------
struct Range3 {
    s32* m_begin;   // +0x00
    s32 m_size;   // +0x04
    u32 m_limit;   // +0x08
    Range3& Init800_8c4260();
    Range3& Init800_8c4300();
    Range3& Init800_8c5560();
    Range3& Init800_8c55f0();
    Range3& Init800_8ccab0();
    Range3& Init800_8ccb10();
    Range3& Init800_8ccb60();
    Range3& Init800_8ccf20();
    Range3& Init800_8ccf40();
    Range3& Init800_8ccf60();
    Range3& Init800_8ced70();
    Range3& Init800_8cf490();
    Range3& Init800_8d0e00();
    Range3& Init800_8d0e90();
    Range3& Init800_8d1470();
    Range3& Init800_8d1490();
    Range3& Init800_8d2b30();
    Range3& Init800_8d2bd0();
    Range3& Init800_8d2e90();
    Range3& Init800_8d2ed0();
    Range3& Init800_8d45f0();
    Range3& Init800_8d4720();
    Range3& Init800_8d7b80();
    Range3& Init800_8d7ea0();
    Range3& Init800_8d8e60();
    Range3& Init800_8d8fa0();
    Range3& Init800_8db0f0();
    Range3& Init800_8db680();
    Range3& Init800_8db6a0();
    Range3& Init800_8dbed0();
    Range3& Init800_8dbfa0();
    Range3& Init800_8dcfc0();
    Range3& Init800_8dd510();
    Range3& Init800_8dd560();
    Range3& Init800_8dd760();
    Range3& Init800_8dddc0();
    Range3& Init800_8dddf0();
    Range3& Init800_8dde10();
    Range3& InitFF_8cf530();
    Range3& InitFF_8d3040();
    Range3& InitFF_8d6040();
    Range3& InitFF_8d6060();
    Range3& InitFF_8d8170();
    Range3& InitFF_8d82b0();
    Range3& InitFF_8dc840();
    Range3& InitFF_8dc860();
    Range3& InitFF_8dcf20();
    u32 Cap30_8c0190() const;
    u32 Cap30_8c43a0() const;
    u32 Cap30_8c43d0() const;
    u32 Cap30_8c55b0() const;
    u32 Cap30_8ccbc0() const;
    u32 Cap30_8ccc00() const;
    u32 Cap30_8ccc60() const;
    u32 Cap30_8cce20() const;
    u32 Cap30_8cedf0() const;
    u32 Cap30_8d0f60() const;
    u32 Cap30_8d0ff0() const;
    u32 Cap30_8d1420() const;
    u32 Cap30_8d2e30() const;
    u32 Cap30_8d4640() const;
    u32 Cap30_8d7cc0() const;
    u32 Cap30_8db1c0() const;
    u32 Cap30_8dbf20() const;
    u32 Cap30_8dd6f0() const;
    u32 Cap30_8dd720() const;
    u32 Cap30_8dd740() const;
    u32 Cap30_8dd890() const;
    void ClearSize_8c4ed0();
    void ClearSize_8c4ee0();
    void ClearSize_8c5610();
    void ClearSize_8ccf80();
    void ClearSize_8cd030();
    void ClearSize_8cd140();
    void ClearSize_8cee00();
    void ClearSize_8d14b0();
    void ClearSize_8d1580();
    void ClearSize_8d2e40();
    void ClearSize_8d2ef0();
    void ClearSize_8d4770();
    void ClearSize_8d7f40();
    void ClearSize_8d8140();
    void ClearSize_8d8ff0();
    void ClearSize_8db700();
    void ClearSize_8dc000();
    void ClearSize_8dd820();
    void ClearSize_8de2a0();
    void ClearSize_8de2b0();
    void ClearSize_8de2c0();
    s32* At_8c8470(int index);
    s32* At_8ceda0(int index);
    s32* At_8d0f40(int index);
    s32* At_8d2b60(int index);
    s32* At_8d7ae0(int index);
    s32* At_8d7af0(int index);
    s32* At_8d7bb0(int index);
    s32* At_8d7bd0(int index);
    s32* At_8d8e90(int index);
    s32* At_8db120(int index);
    s32* At_8dbf00(int index);
    s32* At_8dd540(int index);
    bool* CheckLE_8c00b0(bool* result, int index) const;
    bool* CheckLE_8cf380(bool* result, int index) const;
    bool* CheckLE_8d1450(bool* result, int index) const;
    bool* CheckLE_8d5850(bool* result, int index) const;
    bool* CheckLE_8d7df0(bool* result, int index) const;
    bool* CheckLE_8d7e50(bool* result, int index) const;
    bool* CheckLE_8d7e80(bool* result, int index) const;
    bool* CheckLE_8dd0c0(bool* result, int index) const;
    u32 Mask31Size_8d1430() const;
    u32 Mask31Size_8dcf50() const;
    u32 NextCap31_8dcf60() const;
    void SetSize_8d7f30(s32 v);
    void SubSize_8d7ee0(s32 v);
    void SubSize_8dde30(s32 v);
    void Init_8c4290(s32* begin, s32 size, u32 limit);
    void Init_8c4330(s32* begin, s32 size, u32 limit);
    void Init_8dd790(s32* begin, s32 size, u32 limit);
    Range3& InitOr_8d7c10(s32* begin, s32 size, u32 limit);
    Range3& InitOr_8d7c90(s32* begin, s32 size, u32 limit);
    Range3& InitOr_8d7fd0(s32* begin, s32 size, u32 limit);
    Range3& InitOr_8d7ff0(s32* begin, s32 size, u32 limit);
    Range3& InitOr_8ddc90(s32* begin, s32 size, u32 limit);
    void InitOrVoid_8d8330(s32* begin, s32 size, u32 limit);
    void InitOrDec_8dd450(s32* begin, s32 size, u32 limit);
    s32* Last_8d7b00() const;
    s32 Total12_8dd360() const;
    int Count8_8ddb30() const;
    Range3& SetBegin_8db3e0(s32* v);
};
DECOMP_OFFSET_ASSERT(Range3, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(Range3, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Range3, m_limit, 0x08);

// ---------------------------------------------------------------------------
// Array of 8-byte elements {value, extra}; begin pointer at +0x00.
// ---------------------------------------------------------------------------
struct Pair8 {
    s32 m_value;    // +0x00
    s32 m_extra;    // +0x04
};
DECOMP_OFFSET_ASSERT(Pair8, m_value, 0x00);
DECOMP_OFFSET_ASSERT(Pair8, m_extra, 0x04);

struct Pair8Array {
    Pair8* m_items;   // +0x00
    s32 GetValue_8c0090(int index);
    s32 GetValue_8d7e30(int index);
    s32 GetExtra_8c00a0(int index);
    s32 GetExtra_8cf350(int index);
    s32 GetExtra_8d1440(int index);
    s32 GetExtra_8d7de0(int index);
    s32 GetExtra_8d7e40(int index);
    s32 GetExtra_8d7e70(int index);
    void SetExtra_8cf360(int index, s32 v);
    Pair8* AtPtr_8c4220(int index);
};
DECOMP_OFFSET_ASSERT(Pair8Array, m_items, 0x00);

// ---------------------------------------------------------------------------
// Byte buffer pointer at +0x00, element access at power-of-two strides.
// ---------------------------------------------------------------------------
struct ByteVec {
    u8* m_base;   // +0x00
    s32 m_count;   // +0x04
    u8* End16_8d0e50();
    u8* At16_8cca60(int index);
    u8* At16_8ccae0(int index);
    u8* At16_8ccaf0(int index);
    u8* At16_8ccb40(int index);
    u8* At16_8dd590(int index);
    u8* At16_8dd5b0(int index);
    u8* At32_8c4240(int index);
    u8* At32_8c5590(int index);
};
DECOMP_OFFSET_ASSERT(ByteVec, m_base, 0x00);
DECOMP_OFFSET_ASSERT(ByteVec, m_count, 0x04);

// ---------------------------------------------------------------------------
// Single int tag at +0x00 with type-test predicates.
// ---------------------------------------------------------------------------
struct TypeObj {
    s32 m_type;   // +0x00
    bool* Is6_8dc8f0(bool* result) const;
    bool* Is9_8dc900(bool* result) const;
    bool* Is8_8dc910(bool* result) const;
    bool* Is1_8dc920(bool* result) const;
    bool* Is3_8dc930(bool* result) const;
};
DECOMP_OFFSET_ASSERT(TypeObj, m_type, 0x00);

// ---------------------------------------------------------------------------
// Two ints at +0x00/+0x04.
// ---------------------------------------------------------------------------
struct Pair2 {
    s32 m_a;   // +0x00
    s32 m_b;   // +0x04
    Pair2& Init_8cff50(s32 a, s32 b);
    Pair2& Init_8d3250(s32 a, s32 b);
    Pair2& Init_8dc980(s32 a, s32 b);
    void InitFrom_8d3270(Pair2* src);
    void Set_8d3f30(s32 a, s32 b);
    void ClearZero_8cb8a0();
    Pair2& InitZero_8cb8b0();
    Pair2& AssignFirst_8db910(Pair2* src);
    bool* Eq_8db060(bool* result, s32 v) const;
};
DECOMP_OFFSET_ASSERT(Pair2, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Pair2, m_b, 0x04);

// ---------------------------------------------------------------------------
// One int at +0x00.
// ---------------------------------------------------------------------------
struct Single {
    s32 m_value;   // +0x00
    Single& Init_8d2ba0();
    Single& Init_8db140();
    void Set_8daff0(s32 v);
    void Set_8db050(s32 v);
    bool IsEmpty_8db490() const;
    s32 AddGet_8ddb50(s32 v) const;
};
DECOMP_OFFSET_ASSERT(Single, m_value, 0x00);

// ---------------------------------------------------------------------------
// Array of variable-size records; begin pointer at +0x00, count at +0x04.
// ---------------------------------------------------------------------------
struct Elem12 {
    s32 m_v[3];     // +0x00..+0x0b
};
DECOMP_SIZE_ASSERT(Elem12, 12);

struct Elem20 {
    s32 m_v[5];     // +0x00..+0x13
};
DECOMP_SIZE_ASSERT(Elem20, 20);

struct Elem8 {
    s32 m_key;      // +0x00
    s32 m_extra;    // +0x04
};
DECOMP_OFFSET_ASSERT(Elem8, m_key, 0x00);
DECOMP_OFFSET_ASSERT(Elem8, m_extra, 0x04);

struct ElemArray {
    void* m_items;   // +0x00
    s32 m_count;   // +0x04
    Elem12* At12_8cca80(int index);
    Elem12* At12_8d0ec0(int index);
    Elem20* End20_8ccbb0();
    Elem12* End12_8d0ee0();
    Elem8* End8_8d4630();
    Elem12* Last12_8dcff0();
};
DECOMP_OFFSET_ASSERT(ElemArray, m_items, 0x00);
DECOMP_OFFSET_ASSERT(ElemArray, m_count, 0x04);

// ---------------------------------------------------------------------------
// Array of 8-byte records at +0x00 with element count at +0x08; a
// record whose first word is -1 is an empty slot.
// ---------------------------------------------------------------------------
struct Search8 {
    Elem8* m_items;   // +0x00
    s32 m_pad04;   // +0x04
    s32 m_count;   // +0x08
    int FindNext_8c0120(int index) const;
    int FindNext_8cf570(int index) const;
    int FindNext_8d1930(int index) const;
    int FindNext_8d81d0(int index) const;
};
DECOMP_OFFSET_ASSERT(Search8, m_items, 0x00);
DECOMP_OFFSET_ASSERT(Search8, m_count, 0x08);

// ---------------------------------------------------------------------------
// Wide object with a signed count at +0x9c.
// ---------------------------------------------------------------------------
struct Count9C {
    u8 m_pad00[0x9c];   // +0x00
    s32 m_count;   // +0x9c
    bool* CheckGt_8d7d80(bool* result) const;
};
DECOMP_OFFSET_ASSERT(Count9C, m_count, 0x9c);

// ---------------------------------------------------------------------------
// Five words zeroed by Init (returns this).
// ---------------------------------------------------------------------------
struct Wide5 {
    s32 m_v0;   // +0x00
    s32 m_v4;   // +0x04
    s32 m_v8;   // +0x08
    s32 m_vC;   // +0x0c
    s32 m_v10;   // +0x10
    Wide5& Init_8d7b20();
};
DECOMP_OFFSET_ASSERT(Wide5, m_v0, 0x00);
DECOMP_OFFSET_ASSERT(Wide5, m_v4, 0x04);
DECOMP_OFFSET_ASSERT(Wide5, m_v8, 0x08);
DECOMP_OFFSET_ASSERT(Wide5, m_vC, 0x0c);
DECOMP_OFFSET_ASSERT(Wide5, m_v10, 0x10);

// ---------------------------------------------------------------------------
// Four words zeroed by Init (returns this).
// ---------------------------------------------------------------------------
struct Wide4 {
    s32 m_v0;   // +0x00
    s32 m_v4;   // +0x04
    s32 m_v8;   // +0x08
    s32 m_vC;   // +0x0c
    Wide4& Init_8dc960();
};
DECOMP_OFFSET_ASSERT(Wide4, m_v0, 0x00);
DECOMP_OFFSET_ASSERT(Wide4, m_v4, 0x04);
DECOMP_OFFSET_ASSERT(Wide4, m_v8, 0x08);
DECOMP_OFFSET_ASSERT(Wide4, m_vC, 0x0c);

// ---------------------------------------------------------------------------
// Words at +0x08/+0x0c cleared by Init (returns this).
// ---------------------------------------------------------------------------
struct Tail2 {
    s32 m_v0;   // +0x00
    s32 m_v4;   // +0x04
    s32 m_v8;   // +0x08
    s32 m_vC;   // +0x0c
    Tail2& Init_8d3320();
};
DECOMP_OFFSET_ASSERT(Tail2, m_v0, 0x00);
DECOMP_OFFSET_ASSERT(Tail2, m_v4, 0x04);
DECOMP_OFFSET_ASSERT(Tail2, m_v8, 0x08);
DECOMP_OFFSET_ASSERT(Tail2, m_vC, 0x0c);

// ---------------------------------------------------------------------------
// Single 32-bit value at +0x00 with bit-test helpers.
// ---------------------------------------------------------------------------
struct MaskObj {
    u32 m_value;   // +0x00
    u32 And_8db000(u32 mask) const;
    bool TestAnd_8db010(u32 mask) const;
    bool TestAnd_8db020(u32 mask) const;
};
DECOMP_OFFSET_ASSERT(MaskObj, m_value, 0x00);

// ---------------------------------------------------------------------------
// 16-bit value at +0x00.
// ---------------------------------------------------------------------------
struct WordObj {
    u16 m_value;   // +0x00
};
DECOMP_OFFSET_ASSERT(WordObj, m_value, 0x00);

// ---------------------------------------------------------------------------
// Object with a signed count at +0x10.
// ---------------------------------------------------------------------------
struct Count10 {
    u8 m_pad00[0x10];   // +0x00
    s32 m_count;   // +0x10
    bool* CheckEmpty_8d7b70(bool* result) const;
};
DECOMP_OFFSET_ASSERT(Count10, m_count, 0x10);

// ---------------------------------------------------------------------------
// Three words at +0x00/+0x04/+0x08.
// ---------------------------------------------------------------------------
struct Triple3 {
    s32 m_a;   // +0x00
    s32 m_b;   // +0x04
    s32 m_c;   // +0x08
    void Assign_8dce30(Triple3* src, s32 c);
    void Init_8d8010(s32 a, s32 b, s32 c, s32 unused);
};
DECOMP_OFFSET_ASSERT(Triple3, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Triple3, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Triple3, m_c, 0x08);

// ---------------------------------------------------------------------------
// Character range (begin at +0x00, end at +0x04) hashed as h*31 + c.
// ---------------------------------------------------------------------------
struct HashRange {
    const char* m_begin;   // +0x00
    const char* m_end;   // +0x04
    int Hash31_8d1e60() const;
};
DECOMP_OFFSET_ASSERT(HashRange, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(HashRange, m_end, 0x04);

// ---------------------------------------------------------------------------
// Object with a vtable pointer at +0x00 and a 16-bit type tag at +0x06.
// ---------------------------------------------------------------------------
struct VtblObj {
    u32* m_vtable;   // +0x00
    u16 m_pad04;   // +0x04
    u16 m_type;   // +0x06
    VtblObj& Init_8cd5d0();
    VtblObj& Init_8cefd0();
    VtblObj& Init_8cf030();
    VtblObj& Init_8cf090();
    VtblObj& Init_8cf0f0();
    VtblObj& Init_8cf150();
    VtblObj& Init_8d88f0();
    VtblObj& Init_8d8ab0();
    VtblObj& Init_8d97a0();
    VtblObj& Init_8d97c0();
    VtblObj& Init_8db2e0();
    VtblObj& Init_8db5e0();
    VtblObj& Init_8dc260();
    u16 GetType_8c7f90() const;
};
DECOMP_OFFSET_ASSERT(VtblObj, m_vtable, 0x00);
DECOMP_OFFSET_ASSERT(VtblObj, m_type, 0x06);

// ---------------------------------------------------------------------------
// Object with only a vtable pointer at +0x00.
// ---------------------------------------------------------------------------
struct VtblSmall {
    u32* m_vtable;   // +0x00
    VtblSmall& Init_8d4320();
    VtblSmall& Init_8d4690();
};
DECOMP_OFFSET_ASSERT(VtblSmall, m_vtable, 0x00);

// ---------------------------------------------------------------------------
// Object with a vtable pointer, a 16-bit tag at +0x06 and inline
// fields up to +0x2a.
// ---------------------------------------------------------------------------
struct VtblBig {
    u32* m_vtable;   // +0x00
    u16 m_pad04;   // +0x04
    u16 m_type;   // +0x06
    s32 m_08;   // +0x08
    s32 m_0c;   // +0x0c
    s32 m_10;   // +0x10
    s32 m_14;   // +0x14
    s32 m_18;   // +0x18
    s32 m_1c;   // +0x1c
    s32 m_20;   // +0x20
    u8 m_24;   // +0x24
    u8 m_pad25;   // +0x25
    u16 m_26;   // +0x26
    u8 m_28;   // +0x28
    u8 m_29;   // +0x29
    u8 m_2a;   // +0x2a
    VtblBig& Init_8c0150();
    VtblBig& Init_8c5710();
    VtblBig& Init_8cd490(s32 a);
    VtblBig& Init_8db3b0(s32 a, s32 b);
    VtblBig& Init_8dc4e0();
};
DECOMP_OFFSET_ASSERT(VtblBig, m_vtable, 0x00);
DECOMP_OFFSET_ASSERT(VtblBig, m_type, 0x06);
DECOMP_OFFSET_ASSERT(VtblBig, m_08, 0x08);
DECOMP_OFFSET_ASSERT(VtblBig, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(VtblBig, m_10, 0x10);
DECOMP_OFFSET_ASSERT(VtblBig, m_14, 0x14);
DECOMP_OFFSET_ASSERT(VtblBig, m_18, 0x18);
DECOMP_OFFSET_ASSERT(VtblBig, m_1c, 0x1c);
DECOMP_OFFSET_ASSERT(VtblBig, m_20, 0x20);
DECOMP_OFFSET_ASSERT(VtblBig, m_24, 0x24);
DECOMP_OFFSET_ASSERT(VtblBig, m_26, 0x26);
DECOMP_OFFSET_ASSERT(VtblBig, m_28, 0x28);
DECOMP_OFFSET_ASSERT(VtblBig, m_29, 0x29);
DECOMP_OFFSET_ASSERT(VtblBig, m_2a, 0x2a);

// ---------------------------------------------------------------------------
// Reads or writes one process-wide word.
// ---------------------------------------------------------------------------
struct GlobalRef {
    u32 m_value;   // +0x00
    GlobalRef& Init_8db900();
};
DECOMP_OFFSET_ASSERT(GlobalRef, m_value, 0x00);

// ---------------------------------------------------------------------------
// Array of 12-byte records at +0x00, size at +0x04, count at +0x08;
// a record whose first word is -1 is an empty slot.
// ---------------------------------------------------------------------------
struct Search12 {
    Elem12* m_items;   // +0x00
    s32 m_size;   // +0x04
    s32 m_count;   // +0x08
    s32 GetField4_8d57e0(int index) const;
    s32 GetField8_8d57f0(int index) const;
    s32 GetField8_8dd060(int index) const;
    void SetField8_8d5800(int index, s32 v);
    void SetField8_8dd070(int index, s32 v);
    void Reset_8d5ba0();
    void EraseAt_8d1610(int index);
    int FindNext_8d5820(int index) const;
    int FindNext_8dd090(int index) const;
};
DECOMP_OFFSET_ASSERT(Search12, m_items, 0x00);
DECOMP_OFFSET_ASSERT(Search12, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Search12, m_count, 0x08);

// ---------------------------------------------------------------------------
// Ring buffer: items at +0x00, limit at +0x04, index at +0x08, count at +0x10.
// ---------------------------------------------------------------------------
struct Ring {
    s32* m_items;   // +0x00
    s32 m_limit;   // +0x04
    s32 m_index;   // +0x08
    s32 m_pad0c;   // +0x0c
    s32 m_count;   // +0x10
    void Pop_8d7b40(s32* out);
};
DECOMP_OFFSET_ASSERT(Ring, m_items, 0x00);
DECOMP_OFFSET_ASSERT(Ring, m_limit, 0x04);
DECOMP_OFFSET_ASSERT(Ring, m_index, 0x08);
DECOMP_OFFSET_ASSERT(Ring, m_count, 0x10);

// ---------------------------------------------------------------------------
// Type tag at +0x00 with a byte range at +0x04/+0x08.
// ---------------------------------------------------------------------------
struct TypeRange {
    s32 m_type;   // +0x00
    s8* m_begin;   // +0x04
    s8* m_end;   // +0x08
    bool* IsMap_8cbc50(bool* result) const;
    bool* IsSpecial_8cbb60(bool* result) const;
};
DECOMP_OFFSET_ASSERT(TypeRange, m_type, 0x00);
DECOMP_OFFSET_ASSERT(TypeRange, m_begin, 0x04);
DECOMP_OFFSET_ASSERT(TypeRange, m_end, 0x08);

// ---------------------------------------------------------------------------
// Two bytes at +0x00/+0x01.
// ---------------------------------------------------------------------------
struct BytePair {
    u8 m_b0;   // +0x00
    u8 m_b1;   // +0x01
    BytePair& Set0_8d9610(u8 v);
    BytePair& Set1_8d9620(u8 v);
};
DECOMP_OFFSET_ASSERT(BytePair, m_b0, 0x00);
DECOMP_OFFSET_ASSERT(BytePair, m_b1, 0x01);

// ---------------------------------------------------------------------------
// Reference-counted object: 16-bit count at +0x06, 32-bit count at +0x08.
// ---------------------------------------------------------------------------
struct RefObj {
    u8 m_pad00[0x06];   // +0x00
    u16 m_refs16;   // +0x06
    s32 m_refs32;   // +0x08
    void AddRef_8d9650();
};
DECOMP_OFFSET_ASSERT(RefObj, m_refs16, 0x06);
DECOMP_OFFSET_ASSERT(RefObj, m_refs32, 0x08);

// ---------------------------------------------------------------------------
// Intrusive pointer: target at +0x00; assignment bumps the target counts.
// ---------------------------------------------------------------------------
struct SmartPtr {
    RefObj* m_ptr;   // +0x00
    SmartPtr& Assign_8d9660(RefObj* p);
    SmartPtr& Assign_8dcb40(RefObj* p);
    SmartPtr& AssignPtr_8db410(RefObj** pp);
};
DECOMP_OFFSET_ASSERT(SmartPtr, m_ptr, 0x00);

// ---------------------------------------------------------------------------
// Struct with a 16-bit field at +0x12.
// ---------------------------------------------------------------------------
struct Word12 {
    u8 m_pad00[0x12];   // +0x00
    u16 m_w12;   // +0x12
    void Set_8dbf90(u16 v);
};
DECOMP_OFFSET_ASSERT(Word12, m_w12, 0x12);

// ---------------------------------------------------------------------------
// Six words initialised from one argument plus zeros.
// ---------------------------------------------------------------------------
struct Wide6 {
    s32 m_v0;   // +0x00
    s32 m_v4;   // +0x04
    s32 m_v8;   // +0x08
    s32 m_vC;   // +0x0c
    s32 m_v10;   // +0x10
    s32 m_v14;   // +0x14
    Wide6& Init_8cb8c0(s32 v);
};
DECOMP_OFFSET_ASSERT(Wide6, m_v0, 0x00);
DECOMP_OFFSET_ASSERT(Wide6, m_v4, 0x04);
DECOMP_OFFSET_ASSERT(Wide6, m_v8, 0x08);
DECOMP_OFFSET_ASSERT(Wide6, m_vC, 0x0c);
DECOMP_OFFSET_ASSERT(Wide6, m_v10, 0x10);
DECOMP_OFFSET_ASSERT(Wide6, m_v14, 0x14);

// ---------------------------------------------------------------------------
// Three floats at +0x00/+0x04/+0x08.
// ---------------------------------------------------------------------------
struct Vec3 {
    float m_x;   // +0x00
    float m_y;   // +0x04
    float m_z;   // +0x08
    void Add_8c7770(Vec3* v);
};
DECOMP_OFFSET_ASSERT(Vec3, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Vec3, m_y, 0x04);
DECOMP_OFFSET_ASSERT(Vec3, m_z, 0x08);

// ---------------------------------------------------------------------------
// Object with float members at +0x0c, +0x1c, +0x4c and +0x5c.
// ---------------------------------------------------------------------------
struct FloatObj {
    u8 m_pad00[0x0c];   // +0x00
    float m_0c;   // +0x0c
    u8 m_pad10[0x0c];   // +0x10
    float m_1c;   // +0x1c
    u8 m_pad20[0x2c];   // +0x20
    float m_4c;   // +0x4c
    u8 m_pad50[0x0c];   // +0x50
    float m_5c;   // +0x5c
    float Calc_8c7790(float a, float b) const;
};
DECOMP_OFFSET_ASSERT(FloatObj, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(FloatObj, m_1c, 0x1c);
DECOMP_OFFSET_ASSERT(FloatObj, m_4c, 0x4c);
DECOMP_OFFSET_ASSERT(FloatObj, m_5c, 0x5c);

// ---------------------------------------------------------------------------
// Two words compared for equality.
// ---------------------------------------------------------------------------
struct PairC {
    s32 m_a;   // +0x00
    s32 m_b;   // +0x04
    bool* Eq_8cfee0(bool* result, PairC* other) const;
    bool* Ne_8cff10(bool* result, PairC* other) const;
};
DECOMP_OFFSET_ASSERT(PairC, m_a, 0x00);
DECOMP_OFFSET_ASSERT(PairC, m_b, 0x04);

// ---------------------------------------------------------------------------
// Array of words whose first element sits at +0x08.
// ---------------------------------------------------------------------------
struct Array8 {
    u8 m_pad00[0x08];   // +0x00
    s32 m_values[1];   // +0x08
    s32 Get_8d3290(int index) const;
};

// ---------------------------------------------------------------------------
// Inline-buffer vector: begin at +0x00, size at +0x04, capacity flags
// at +0x08, inline storage at +0x0c.
// ---------------------------------------------------------------------------
struct SmallVec {
    s32* m_begin;   // +0x00
    s32 m_size;   // +0x04
    u32 m_limit;   // +0x08
    s32 m_buf[1];   // +0x0c
    SmallVec& Init80_8cf6e0(s32 size);
    SmallVec& Init10_8d85a0(s32 size);
    SmallVec& Init10_8d86f0(s32 size);
};
DECOMP_OFFSET_ASSERT(SmallVec, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(SmallVec, m_size, 0x04);
DECOMP_OFFSET_ASSERT(SmallVec, m_limit, 0x08);

// ---------------------------------------------------------------------------
// 16-byte block.
// ---------------------------------------------------------------------------
struct Blk16 {
    s32 m_v[4];   // +0x00
};

// ---------------------------------------------------------------------------
// Four bytes compared field by field.
// ---------------------------------------------------------------------------
struct Quad {
    s8 m_b0;   // +0x00
    s8 m_b1;   // +0x01
    s8 m_b2;   // +0x02
    s8 m_b3;   // +0x03
    bool* Eq_8db200(bool* result, Quad* other) const;
};
DECOMP_OFFSET_ASSERT(Quad, m_b0, 0x00);
DECOMP_OFFSET_ASSERT(Quad, m_b1, 0x01);
DECOMP_OFFSET_ASSERT(Quad, m_b2, 0x02);
DECOMP_OFFSET_ASSERT(Quad, m_b3, 0x03);

// ---------------------------------------------------------------------------
// Two words copied out to a caller-provided pair.
// ---------------------------------------------------------------------------
struct OutPair {
    s32 m_a;   // +0x00
    void Get_8dcb80(s32* out, s32 extra) const;
    void Get_8dcba0(s32* out, s32 extra) const;
};
DECOMP_OFFSET_ASSERT(OutPair, m_a, 0x00);

// ---------------------------------------------------------------------------
// Object with one word at +0x0c.
// ---------------------------------------------------------------------------
struct MergeObj {
    u8 m_pad00[0x0c];   // +0x00
    s32 m_c;   // +0x0c
    void MergeAB_8c4e70(MergeObj* a, MergeObj* b, s32* out, s32* end, int* overflow);
    void MergeBA_8c4ea0(MergeObj* a, MergeObj* b, s32* out, s32* end, int* overflow);
};
DECOMP_OFFSET_ASSERT(MergeObj, m_c, 0x0c);

// ---------------------------------------------------------------------------
// Thirteen words plus a trailing byte, initialised with sentinels.
// ---------------------------------------------------------------------------
struct Wide13 {
    s32 m_0;   // +0x00
    s32 m_4;   // +0x04
    u32 m_8;   // +0x08
    s32 m_c;   // +0x0c
    s32 m_10;   // +0x10
    u32 m_14;   // +0x14
    s32 m_18;   // +0x18
    s32 m_1c;   // +0x1c
    u32 m_20;   // +0x20
    s32 m_24;   // +0x24
    s32 m_28;   // +0x28
    s32 m_2c;   // +0x2c
    u8 m_30;   // +0x30
    Wide13& Init_8d03d0();
};
DECOMP_OFFSET_ASSERT(Wide13, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Wide13, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Wide13, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Wide13, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(Wide13, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Wide13, m_14, 0x14);
DECOMP_OFFSET_ASSERT(Wide13, m_18, 0x18);
DECOMP_OFFSET_ASSERT(Wide13, m_1c, 0x1c);
DECOMP_OFFSET_ASSERT(Wide13, m_20, 0x20);
DECOMP_OFFSET_ASSERT(Wide13, m_24, 0x24);
DECOMP_OFFSET_ASSERT(Wide13, m_28, 0x28);
DECOMP_OFFSET_ASSERT(Wide13, m_2c, 0x2c);
DECOMP_OFFSET_ASSERT(Wide13, m_30, 0x30);

// ---------------------------------------------------------------------------
// Seven words; Init stores four arguments and sentinels.
// ---------------------------------------------------------------------------
struct Wide7 {
    s32 m_0;   // +0x00
    s32 m_4;   // +0x04
    s32 m_8;   // +0x08
    s32 m_c;   // +0x0c
    s32 m_10;   // +0x10
    s32 m_14;   // +0x14
    s32 m_18;   // +0x18
    Wide7& Init_8d2010(s32 a, s32 b, s32 c, s32 d);
};
DECOMP_OFFSET_ASSERT(Wide7, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Wide7, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Wide7, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Wide7, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(Wide7, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Wide7, m_14, 0x14);
DECOMP_OFFSET_ASSERT(Wide7, m_18, 0x18);

// ---------------------------------------------------------------------------
// Array of 16-byte records at +0x04 with a write index at +0x00.
// ---------------------------------------------------------------------------
struct Elem16 {
    s32 m_0;        // +0x00
    s32 m_4;        // +0x04
    s32 m_8;        // +0x08
    s32 m_c;        // +0x0c
};
DECOMP_SIZE_ASSERT(Elem16, 16);

struct Elem16Array {
    s32 m_index;   // +0x00
    Elem16* m_items;   // +0x04
    void Push_8d32a0(s32 a, Pair8* b, s32 c);
};
DECOMP_OFFSET_ASSERT(Elem16Array, m_index, 0x00);
DECOMP_OFFSET_ASSERT(Elem16Array, m_items, 0x04);

} // namespace exe_am
