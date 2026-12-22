#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00840000..0x0085ffff leaf helpers (unit exe/exe_ai).
//
// Two dense blocks live here: 0x00853xxx (small accessors and virtual-call
// forwarders of a tag/interface class) and 0x0085cxxx (a bit-packed flag
// word plus the shared float math helpers). Everything in this header uses a
// standard ABI; LTCG custom-register blockers are documented in exe_ai.cpp.
// ---------------------------------------------------------------------------

namespace exe_ai {

// ---------------------------------------------------------------------------
// Count accessors: (element_count + 8) * 6, i.e. the byte size of a run of
// 6-byte records with an 8-element header. Same shape at two offsets.
// ---------------------------------------------------------------------------
struct Count6A {
    u8 m_pad00[0x14];    // +0x00..+0x13
    s32 m_count;         // +0x14
    int GetBytes() const;
};
DECOMP_OFFSET_ASSERT(Count6A, m_count, 0x14);

struct Count6B {
    u8 m_pad00[0x04];    // +0x00..+0x03
    s32 m_count;         // +0x04
    int GetBytes() const;
};
DECOMP_OFFSET_ASSERT(Count6B, m_count, 0x04);

// ---------------------------------------------------------------------------
// Index accessor: base index plus 6 bytes per stored record.
// ---------------------------------------------------------------------------
struct Index6 {
    u8 m_pad00[0x04];    // +0x00..+0x03
    s32 m_count;         // +0x04
    int GetOffset(int index) const;
};
DECOMP_OFFSET_ASSERT(Index6, m_count, 0x04);

// ---------------------------------------------------------------------------
// Scalar getters / setters.
// ---------------------------------------------------------------------------
struct Field40A {
    u8 m_pad00[0x40];    // +0x00..+0x3f
    s32 m_value;         // +0x40
    int Get(int unused) const;
};
DECOMP_OFFSET_ASSERT(Field40A, m_value, 0x40);

struct PairA {
    s32 m_value;         // +0x00
    s32 m_flag;          // +0x04
    PairA& Set(s32 value);
};
DECOMP_OFFSET_ASSERT(PairA, m_value, 0x00);
DECOMP_OFFSET_ASSERT(PairA, m_flag, 0x04);

struct PairB {
    s32 m_value;         // +0x00
    s32 m_flag;          // +0x04
    PairB& Set(s32 value);
};
DECOMP_OFFSET_ASSERT(PairB, m_value, 0x00);
DECOMP_OFFSET_ASSERT(PairB, m_flag, 0x04);

struct InitA {
    s32 m_value;         // +0x00
    s32 m_flag;          // +0x04
    InitA& Init(s32 value);
};
DECOMP_OFFSET_ASSERT(InitA, m_value, 0x00);
DECOMP_OFFSET_ASSERT(InitA, m_flag, 0x04);

struct InitB {
    s32 m_value;         // +0x00
    u8 m_pad04[0x3c];     // +0x04..+0x3f
    s32 m_flag;          // +0x40
    InitB& Init(s32 value);
};
DECOMP_OFFSET_ASSERT(InitB, m_value, 0x00);
DECOMP_OFFSET_ASSERT(InitB, m_flag, 0x40);

// ---------------------------------------------------------------------------
// 16-byte value: per-field copy in from a source block.
// ---------------------------------------------------------------------------
struct Vec4I {
    s32 m_x;             // +0x00
    s32 m_y;             // +0x04
    s32 m_z;             // +0x08
    s32 m_w;             // +0x0c
    void CopyFrom(const Vec4I* src);
};
DECOMP_OFFSET_ASSERT(Vec4I, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Vec4I, m_y, 0x04);
DECOMP_OFFSET_ASSERT(Vec4I, m_z, 0x08);
DECOMP_OFFSET_ASSERT(Vec4I, m_w, 0x0c);

// ---------------------------------------------------------------------------
// Bit-packed flag word at +0x04 (low nibble / high nibble) and a short
// pointer-tag accessor that adds the high nibble to the object address.
// ---------------------------------------------------------------------------
struct Flags8 {
    u8 m_pad00[0x04];    // +0x00..+0x03
    u8 m_lo : 4;         // +0x04 low nibble
    u8 m_hi : 4;         // +0x04 high nibble
    int GetLo() const;
    int GetHi() const;
    u8* GetTagged() const;
    Flags8* Self();
};

// ---------------------------------------------------------------------------
// 12-byte record with a bit-31 flag word; Init() clears it and runs a
// secondary initializer before returning the object.
// ---------------------------------------------------------------------------
struct Obj10 {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
    u32 m_c;             // +0x08
    Obj10* Init();
};
DECOMP_OFFSET_ASSERT(Obj10, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Obj10, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Obj10, m_c, 0x08);

// ---------------------------------------------------------------------------
// Four-float vector.
// ---------------------------------------------------------------------------
struct Vec4F {
    float m_x;           // +0x00
    float m_y;           // +0x04
    float m_z;           // +0x08
    float m_w;           // +0x0c
};

// ---------------------------------------------------------------------------
// Viewport-like record: three flag words, a vector copied from the global
// view vector, and its negation.
// ---------------------------------------------------------------------------
struct ViewInit {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
    u32 m_c;             // +0x08
    u32 m_d;             // +0x0c (not touched by Init)
    Vec4F m_v;           // +0x10
    Vec4F m_neg;         // +0x20
    ViewInit* Init();
};
DECOMP_OFFSET_ASSERT(ViewInit, m_a, 0x00);
DECOMP_OFFSET_ASSERT(ViewInit, m_b, 0x04);
DECOMP_OFFSET_ASSERT(ViewInit, m_c, 0x08);
DECOMP_OFFSET_ASSERT(ViewInit, m_d, 0x0c);
DECOMP_OFFSET_ASSERT(ViewInit, m_v, 0x10);
DECOMP_OFFSET_ASSERT(ViewInit, m_neg, 0x20);

// ---------------------------------------------------------------------------
// Two 16-byte vectors gathered into a 32-byte destination.
// ---------------------------------------------------------------------------
struct Copy32A {
    u8 m_pad00[0x10];    // +0x00..+0x0f
    Vec4I m_lo;          // +0x10
    Vec4I m_hi;          // +0x20
    void CopyTo(Vec4I* out) const;
};
DECOMP_OFFSET_ASSERT(Copy32A, m_lo, 0x10);
DECOMP_OFFSET_ASSERT(Copy32A, m_hi, 0x20);

struct Copy32B {
    u8 m_pad00[0x20];    // +0x00..+0x1f
    Vec4I m_lo;          // +0x20
    Vec4I m_hi;          // +0x30
    void CopyTo(Vec4I* out) const;
};
DECOMP_OFFSET_ASSERT(Copy32B, m_lo, 0x20);
DECOMP_OFFSET_ASSERT(Copy32B, m_hi, 0x30);

// ---------------------------------------------------------------------------
// Same 12-byte bit-flagged record initializer on further classes (the
// secondary initializer differs per class; see the RELOC pins).
// ---------------------------------------------------------------------------
struct Obj10B {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
    u32 m_c;             // +0x08
    Obj10B* Init();
};
DECOMP_OFFSET_ASSERT(Obj10B, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Obj10B, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Obj10B, m_c, 0x08);

struct Obj10C {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
    u32 m_c;             // +0x08
    Obj10C* Init();
};
DECOMP_OFFSET_ASSERT(Obj10C, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Obj10C, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Obj10C, m_c, 0x08);

struct Obj10D {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
    u32 m_c;             // +0x08
    Obj10D* Init();
};
DECOMP_OFFSET_ASSERT(Obj10D, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Obj10D, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Obj10D, m_c, 0x08);

// ---------------------------------------------------------------------------
// Tagged 24-bit id at source+0x30: (byte[3] << 16) | word[4].
// ---------------------------------------------------------------------------
struct Tag {
    u8 m_pad00[0x03];    // +0x00..+0x02
    u8 m_hi;             // +0x03
    u16 m_lo;            // +0x04
};
DECOMP_OFFSET_ASSERT(Tag, m_hi, 0x03);
DECOMP_OFFSET_ASSERT(Tag, m_lo, 0x04);

struct Arg30 {
    u8 m_pad00[0x30];    // +0x00..+0x2f
    Tag* m_tag;          // +0x30
};
DECOMP_OFFSET_ASSERT(Arg30, m_tag, 0x30);

// Interfaces reached through the holder's first field; the id is passed to
// virtual slot 1 in different signatures per call site.
struct Iface2A {
    virtual void v0();
    virtual void v1(int id, int extra);
};
struct Iface2B {
    virtual void v0();
    virtual int v1(int id);
};
struct Iface2C {
    virtual void v0();
    virtual void v1(int id, void* ctx);
};
struct Iface2E {
    virtual void v0();
    virtual int v1(int id);
};

struct HolderA {
    Iface2A* m_iface;    // +0x00
    void Fwd(Arg30* arg, int extra);
};
DECOMP_OFFSET_ASSERT(HolderA, m_iface, 0x00);

struct HolderB {
    Iface2B* m_iface;    // +0x00
    int Fwd(Arg30* arg);
};
DECOMP_OFFSET_ASSERT(HolderB, m_iface, 0x00);

struct HolderC {
    Iface2E** m_iface;   // +0x00
    int m_result;        // +0x04
    void Fwd(Arg30* arg);
};
DECOMP_OFFSET_ASSERT(HolderC, m_iface, 0x00);
DECOMP_OFFSET_ASSERT(HolderC, m_result, 0x04);

struct HolderD {
    Iface2C** m_iface;   // +0x00
    void Fwd(Arg30* arg);
};
DECOMP_OFFSET_ASSERT(HolderD, m_iface, 0x00);

// ---------------------------------------------------------------------------
// Thin wrappers around a large method of an object reached through the
// wrapper's first field.
// ---------------------------------------------------------------------------
struct BigType {
    void Method(int a, void* b);   // 0x00840870
};

struct Fwd1 {
    BigType* m_obj;      // +0x00
    void Call(int* arg);
};
DECOMP_OFFSET_ASSERT(Fwd1, m_obj, 0x00);

struct Fwd2 {
    BigType* m_obj;      // +0x00
    void Call(int a, int b);
};
DECOMP_OFFSET_ASSERT(Fwd2, m_obj, 0x00);

// ---------------------------------------------------------------------------
// 6-byte records with a tag byte at +3 and a 16-bit id at +4; the record
// array starts at +0x10 and its element count at +0x14.
// ---------------------------------------------------------------------------
struct Rec6 {
    u8 m_pad00[0x03];    // +0x00..+0x02
    u8 m_tag;            // +0x03
    u16 m_id;            // +0x04
};
DECOMP_OFFSET_ASSERT(Rec6, m_tag, 0x03);
DECOMP_OFFSET_ASSERT(Rec6, m_id, 0x04);
DECOMP_SIZE_ASSERT(Rec6, 6);

struct Find6 {
    u8 m_pad00[0x10];    // +0x00..+0x0f
    Rec6* m_data;        // +0x10
    s32 m_count;         // +0x14
    int FindFirst() const;
    int Lookup(int key) const;
};
DECOMP_OFFSET_ASSERT(Find6, m_data, 0x10);
DECOMP_OFFSET_ASSERT(Find6, m_count, 0x14);

// ---------------------------------------------------------------------------
// Min/max extent pair compared against Bounds.
// ---------------------------------------------------------------------------
struct Extent {
    Vec4F m_min;         // +0x00
    Vec4F m_max;         // +0x10
};
DECOMP_OFFSET_ASSERT(Extent, m_min, 0x00);
DECOMP_OFFSET_ASSERT(Extent, m_max, 0x10);

// ---------------------------------------------------------------------------
// Two 4-float extents (at +0x10 and +0x20) tested component-wise against
// another record's extents (at +0x00 and +0x10); enabled by the flag at +0x04.
// ---------------------------------------------------------------------------
struct Bounds {
    u32 m_unk00;         // +0x00
    u32 m_flag;          // +0x04
    u8 m_pad08[0x08];     // +0x08..+0x0f
    Vec4F m_lo;          // +0x10
    Vec4F m_hi;          // +0x20
    int Test(const Extent* other) const;
};
DECOMP_OFFSET_ASSERT(Bounds, m_flag, 0x04);
DECOMP_OFFSET_ASSERT(Bounds, m_lo, 0x10);
DECOMP_OFFSET_ASSERT(Bounds, m_hi, 0x20);

// ---------------------------------------------------------------------------
// Global memory manager (vtable object at 0x00c9d034) and the 32-byte
// reference-counted elements it frees.
// ---------------------------------------------------------------------------
struct AllocVtbl {
    void* m_slot0;   // +0x00
    void* m_slot1;   // +0x04
    void* m_slot2;   // +0x08
    void* m_slot3;   // +0x0C
    void (__thiscall* m_deallocate)(void* self, void* p, u32 size);   // +0x10
};

struct Elem32 {
    void* m_ptr;         // +0x00
    u32 m_field04;       // +0x04
    u32 m_flags;         // +0x08
    u8 m_pad0c[0x14];     // +0x0c..+0x1f
};
DECOMP_OFFSET_ASSERT(Elem32, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(Elem32, m_field04, 0x04);
DECOMP_OFFSET_ASSERT(Elem32, m_flags, 0x08);
DECOMP_SIZE_ASSERT(Elem32, 0x20);

struct Alloc2 {
    virtual void s0();
    virtual void s1();
    virtual void Release(void* p, u32 n);   // vtable slot 2 (+0x08)
};

struct Heap2 {
    u8 m_pad00[0x2c];    // +0x00..+0x2b
    Alloc2* m_alloc;     // +0x2c
};
DECOMP_OFFSET_ASSERT(Heap2, m_alloc, 0x2c);

struct Block2 {
    u32 m_0;             // +0x00
    u16 m_size;          // +0x04
};
DECOMP_OFFSET_ASSERT(Block2, m_size, 0x04);

struct ObjA {
    void* m_vptr;        // +0x00
    u16 m_size;          // +0x04
    void Dtor();         // 0x008203c0
    ObjA* Destroy(u32 flags);
};
DECOMP_OFFSET_ASSERT(ObjA, m_vptr, 0x00);
DECOMP_OFFSET_ASSERT(ObjA, m_size, 0x04);

struct Container32 {
    Elem32* m_data;      // +0x00
    s32 m_count;         // +0x04
    u32 m_field08;       // +0x08
    s32 m_last;          // +0x0c
    void Clear();
};
DECOMP_OFFSET_ASSERT(Container32, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Container32, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Container32, m_field08, 0x08);
DECOMP_OFFSET_ASSERT(Container32, m_last, 0x0c);

} // namespace exe_ai
