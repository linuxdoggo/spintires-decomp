#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00940000..0x0095ffff leaf helpers (unit exe/exe_aq).
//
// Small standard-ABI members and helpers recovered from the high .text range.
// Each struct is one layout shape verified from the disassembly; the method
// names describe what the body does, and every site is annotated with its VA
// in exe_aq.cpp.
//
// SpinTires.exe has no PE .reloc section: every data reference is pinned with
// an explicit `// RELOC: <off> DIR32 <symbol>` annotation in exe_aq.cpp.
// ---------------------------------------------------------------------------

namespace exe_aq {

// ---------------------------------------------------------------------------
// +0x04 dword cleared by a thiscall member.
// ---------------------------------------------------------------------------
struct Slot04A {
    u8 m_pad00[0x04];    // +0x00..+0x03
    s32 m_value;         // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Slot04A, m_value, 0x04);

struct Slot04B {
    u8 m_pad00[0x04];    // +0x00..+0x03
    s32 m_value;         // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(Slot04B, m_value, 0x04);

// ---------------------------------------------------------------------------
// Base address plus a caller-supplied offset (thiscall, one stack argument).
// ---------------------------------------------------------------------------
struct Offset9A {
    int AddOffset(int value);
};

struct Offset9B {
    int AddOffset(int value);
};

// ---------------------------------------------------------------------------
// Flag byte at +0x17, tested for non-zero.
// ---------------------------------------------------------------------------
struct Flag17 {
    u8 m_pad00[0x17];    // +0x00..+0x16
    u8 m_flag;           // +0x17
    bool HasFlag() const;
};
DECOMP_OFFSET_ASSERT(Flag17, m_flag, 0x17);

// ---------------------------------------------------------------------------
// Pointer at +0x00 indexing an 8-byte-stride table.
// ---------------------------------------------------------------------------
struct Elem8A {
    u8* m_base;          // +0x00
    u8* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Elem8A, m_base, 0x00);

struct Elem8B {
    u8* m_base;          // +0x00
    u8* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Elem8B, m_base, 0x00);

// ---------------------------------------------------------------------------
// Pointer at +0x00 indexing a 0x6c-byte-stride table.
// ---------------------------------------------------------------------------
struct Elem108 {
    u8* m_base;          // +0x00
    u8* GetAt(int index);
};
DECOMP_OFFSET_ASSERT(Elem108, m_base, 0x00);

// ---------------------------------------------------------------------------
// Two byte flags (+0x1c, +0x64) written from one value.
// ---------------------------------------------------------------------------
struct PairSet {
    u8 m_pad00[0x1c];    // +0x00..+0x1b
    u8 m_first;          // +0x1c
    u8 m_pad1d[0x47];    // +0x1d..+0x63
    u8 m_second;         // +0x64
    void Set(u8 value);
};
DECOMP_OFFSET_ASSERT(PairSet, m_first, 0x1c);
DECOMP_OFFSET_ASSERT(PairSet, m_second, 0x64);

// ---------------------------------------------------------------------------
// Vtable pointer at +0x00 plus a dword at +0x08, re-set by a thiscall member.
// The stored vtable is hkBaseObject's (analysis/SpinTires.exe/rtti.json).
// ---------------------------------------------------------------------------
struct SlotPtr {
    void** m_vtbl;       // +0x00
    u16 m_word4;         // +0x04
    u16 m_pad06;         // +0x06
    s32 m_field8;        // +0x08
    __declspec(noinline) void Reset();
};
DECOMP_OFFSET_ASSERT(SlotPtr, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(SlotPtr, m_word4, 0x04);
DECOMP_OFFSET_ASSERT(SlotPtr, m_field8, 0x08);

// ---------------------------------------------------------------------------
// Scalar deleting destructors: destroy the object, then (when bit 0 of the
// flag is set) hand the storage back to the TLS-held memory manager.
// ---------------------------------------------------------------------------
struct Dtor49A : SlotPtr {
    SlotPtr* Destroy(u32 flags);
};

struct Dtor49B : SlotPtr {
    SlotPtr* Destroy(u32 flags);
};

struct Dtor50A : SlotPtr {
    SlotPtr* Destroy(u32 flags);
};

struct Dtor50B : SlotPtr {
    SlotPtr* Destroy(u32 flags);
};

// ---------------------------------------------------------------------------
// Mediator constructors: store the class vtable, a flag word, keep the
// source object and cache the result of its virtual slot 1.
// ---------------------------------------------------------------------------
struct VirtBase {
    virtual void v0();
    virtual int v1();
};

struct ShapeMediator {
    void* m_vtbl;        // +0x00
    u16 m_pad4;          // +0x04
    u16 m_flags6;        // +0x06
    VirtBase* m_p8;      // +0x08
    int m_p0c;           // +0x0c
    ShapeMediator(VirtBase* src);
};
DECOMP_OFFSET_ASSERT(ShapeMediator, m_pad4, 0x04);
DECOMP_OFFSET_ASSERT(ShapeMediator, m_flags6, 0x06);
DECOMP_OFFSET_ASSERT(ShapeMediator, m_p8, 0x08);
DECOMP_OFFSET_ASSERT(ShapeMediator, m_p0c, 0x0c);

struct CachedMediator {
    void* m_vtbl;        // +0x00
    u16 m_pad4;          // +0x04
    u16 m_flags6;        // +0x06
    u32 m_p8;            // +0x08
    u32 m_p0c;           // +0x0c
    u32 m_p10;           // +0x10
    VirtBase* m_p14;     // +0x14
    int m_p18;           // +0x18
    CachedMediator(VirtBase* src);
};
DECOMP_OFFSET_ASSERT(CachedMediator, m_flags6, 0x06);
DECOMP_OFFSET_ASSERT(CachedMediator, m_p14, 0x14);
DECOMP_OFFSET_ASSERT(CachedMediator, m_p18, 0x18);

// ---------------------------------------------------------------------------
// Constructor shape: vtable pointer at +0x00 and a 16-bit flag at +0x06.
// The stored vtable is hkpMoppMediator's (rtti.json).
// ---------------------------------------------------------------------------
struct Init18 {
    void* m_vtbl;        // +0x00
    u8 m_pad04[0x02];    // +0x04..+0x05
    u16 m_flags06;       // +0x06
    Init18();
};
DECOMP_OFFSET_ASSERT(Init18, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(Init18, m_flags06, 0x06);

// ---------------------------------------------------------------------------
// Three dword fields zero-initialised except the last (0x80000000).
// ---------------------------------------------------------------------------
struct TripletA {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
    s32 m_c;             // +0x08
    TripletA();
};
DECOMP_OFFSET_ASSERT(TripletA, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TripletA, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TripletA, m_c, 0x08);

struct TripletB {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
    s32 m_c;             // +0x08
    TripletB();
};
DECOMP_OFFSET_ASSERT(TripletB, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TripletB, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TripletB, m_c, 0x08);

// ---------------------------------------------------------------------------
// Stores the low nibble of the complement of a source word.
// ---------------------------------------------------------------------------
struct MaskSet {
    s32 m_value;         // +0x00
    void Set(const u32* bits);
};
DECOMP_OFFSET_ASSERT(MaskSet, m_value, 0x00);

// ---------------------------------------------------------------------------
// float abs(float): the target computes fabs in double then rounds back to
// float, i.e. (float)fabs(x) from <math.h>.
// ---------------------------------------------------------------------------
float AbsA(float x);
float AbsB(float x);
float AbsC(float x);

// ---------------------------------------------------------------------------
// 16-byte (4 dword) vector copied from a source pointer.
// ---------------------------------------------------------------------------
struct V4 {
    u32 m_a;             // +0x00
    u32 m_b;             // +0x04
    u32 m_c;             // +0x08
    u32 m_d;             // +0x0c
};
DECOMP_OFFSET_ASSERT(V4, m_a, 0x00);
DECOMP_OFFSET_ASSERT(V4, m_b, 0x04);
DECOMP_OFFSET_ASSERT(V4, m_c, 0x08);
DECOMP_OFFSET_ASSERT(V4, m_d, 0x0c);
DECOMP_SIZE_ASSERT(V4, 16);

struct V4CopyA {
    V4 m_value;          // +0x00
    void Copy(const V4* src);
};
DECOMP_OFFSET_ASSERT(V4CopyA, m_value, 0x00);

struct V4CopyB {
    V4 m_value;          // +0x00
    void Copy(const V4* src);
};
DECOMP_OFFSET_ASSERT(V4CopyB, m_value, 0x00);

// ---------------------------------------------------------------------------
// Big-endian byte accumulator over bytes +1..+4.
// ---------------------------------------------------------------------------
struct Bytes15 {
    u8 m_pad0;           // +0x00
    u8 m_b1;             // +0x01
    u8 m_b2;             // +0x02
    u8 m_b3;             // +0x03
    u8 m_b4;             // +0x04
    int Get() const;
};
DECOMP_OFFSET_ASSERT(Bytes15, m_b1, 0x01);
DECOMP_OFFSET_ASSERT(Bytes15, m_b2, 0x02);
DECOMP_OFFSET_ASSERT(Bytes15, m_b3, 0x03);
DECOMP_OFFSET_ASSERT(Bytes15, m_b4, 0x04);

// ---------------------------------------------------------------------------
// Word table lookup: base + index*8 + (byte >> 3), word at +4.
// ---------------------------------------------------------------------------
struct Lookup {
    u8 m_pad00[0x02];    // +0x00..+0x01
    u8 m_index;          // +0x02
    u16 Get(const u8* p, int n);
};
DECOMP_OFFSET_ASSERT(Lookup, m_index, 0x02);

// ---------------------------------------------------------------------------
// Six floats initialised to 1.0 x5 and 0.5 x1; the int argument is unused.
// ---------------------------------------------------------------------------
struct Floats6 {
    float m_f0;          // +0x00
    float m_f1;          // +0x04
    float m_f2;          // +0x08
    float m_f3;          // +0x0c
    float m_f4;          // +0x10
    float m_f5;          // +0x14
    __declspec(noinline) Floats6(int unused);
};
DECOMP_OFFSET_ASSERT(Floats6, m_f0, 0x00);
DECOMP_OFFSET_ASSERT(Floats6, m_f5, 0x14);

// ---------------------------------------------------------------------------
// Four floats broadcast from one table element.
// ---------------------------------------------------------------------------
struct Vec4f {
    float m_x;           // +0x00
    float m_y;           // +0x04
    float m_z;           // +0x08
    float m_w;           // +0x0c
    void SetA(const float* p, int i);
    void SetB(int i, const float* p);
};
DECOMP_OFFSET_ASSERT(Vec4f, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Vec4f, m_w, 0x0c);
DECOMP_SIZE_ASSERT(Vec4f, 16);

// ---------------------------------------------------------------------------
// Six-dword (24-byte) block copied into a member array.
// ---------------------------------------------------------------------------
struct S6 {
    u32 m_a;             // +0x00
    u32 m_b;             // +0x04
    u32 m_c;             // +0x08
    u32 m_d;             // +0x0c
    u32 m_e;             // +0x10
    u32 m_f;             // +0x14
};
DECOMP_OFFSET_ASSERT(S6, m_f, 0x14);
DECOMP_SIZE_ASSERT(S6, 24);

struct C24A {
    u32 m_pad00[2];      // +0x00..+0x07
    S6 m_value;          // +0x08
    void Copy(const S6* src);
};
DECOMP_OFFSET_ASSERT(C24A, m_value, 0x08);

struct C24B {
    u32 m_pad00[2];      // +0x00..+0x07
    S6 m_value;          // +0x08
    __declspec(noinline) void Copy(const S6* src);
};
DECOMP_OFFSET_ASSERT(C24B, m_value, 0x08);

struct C24C {
    u32 m_pad00[8];      // +0x00..+0x1f
    S6 m_value;          // +0x20
    void Copy(const S6* src);
};
DECOMP_OFFSET_ASSERT(C24C, m_value, 0x20);

// ---------------------------------------------------------------------------
// 32-byte block with a float at +0x14, copied by an assignment operator.
// ---------------------------------------------------------------------------
struct S8 {
    u32 m_a;             // +0x00
    u32 m_b;             // +0x04
    u32 m_c;             // +0x08
    u32 m_d;             // +0x0c
    u32 m_e;             // +0x10
    float m_f;           // +0x14
    u32 m_g;             // +0x18
    u32 m_h;             // +0x1c
};
DECOMP_OFFSET_ASSERT(S8, m_f, 0x14);
DECOMP_OFFSET_ASSERT(S8, m_h, 0x1c);
DECOMP_SIZE_ASSERT(S8, 32);

struct C32 {
    S8 m_value;          // +0x00
    C32& operator=(const S8& src);
};
DECOMP_OFFSET_ASSERT(C32, m_value, 0x00);

// ---------------------------------------------------------------------------
// Vector of three floats; Sum() mixes a double global into the first term.
// ---------------------------------------------------------------------------
struct Vec3 {
    float m_x;           // +0x00
    float m_y;           // +0x04
    float m_z;           // +0x08
    void Sum(float* out);
};
DECOMP_OFFSET_ASSERT(Vec3, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Vec3, m_z, 0x08);

// ---------------------------------------------------------------------------
// Source record (0x28 bytes) copied field-wise into a destination member
// block at +0x40; the dword at +0x0c is not copied.
// ---------------------------------------------------------------------------
struct Src28 {
    float m_f0;          // +0x00
    float m_f1;          // +0x04
    float m_f2;          // +0x08
    u32 m_skip0c;        // +0x0c
    u32 m_a;             // +0x10
    u32 m_b;             // +0x14
    u32 m_c;             // +0x18
    u32 m_d;             // +0x1c
    u32 m_e;             // +0x20
    u8 m_flag;           // +0x24
};
DECOMP_OFFSET_ASSERT(Src28, m_skip0c, 0x0c);
DECOMP_OFFSET_ASSERT(Src28, m_a, 0x10);
DECOMP_OFFSET_ASSERT(Src28, m_flag, 0x24);

struct Dst28 {
    u8 m_pad00[0x40];    // +0x00..+0x3f
    float m_f0;          // +0x40
    float m_f1;          // +0x44
    float m_f2;          // +0x48
    u32 m_skip4c;        // +0x4c
    u32 m_a;             // +0x50
    u32 m_b;             // +0x54
    u32 m_c;             // +0x58
    u32 m_d;             // +0x5c
    u32 m_e;             // +0x60
    u8 m_flag;           // +0x64
    void Copy(const Src28* src);
};
DECOMP_OFFSET_ASSERT(Dst28, m_f0, 0x40);
DECOMP_OFFSET_ASSERT(Dst28, m_skip4c, 0x4c);
DECOMP_OFFSET_ASSERT(Dst28, m_a, 0x50);
DECOMP_OFFSET_ASSERT(Dst28, m_flag, 0x64);

// ---------------------------------------------------------------------------
// Assignment operator that copies three floats, five dwords and a byte but
// leaves the dword at +0x0c alone.
// ---------------------------------------------------------------------------
struct Data25 {
    float m_f0;          // +0x00
    float m_f1;          // +0x04
    float m_f2;          // +0x08
    u32 m_skip0c;        // +0x0c
    u32 m_a;             // +0x10
    u32 m_b;             // +0x14
    u32 m_c;             // +0x18
    u32 m_d;             // +0x1c
    u32 m_e;             // +0x20
    u8 m_flag;           // +0x24
    Data25& operator=(const Data25& src);
};
DECOMP_OFFSET_ASSERT(Data25, m_skip0c, 0x0c);
DECOMP_OFFSET_ASSERT(Data25, m_a, 0x10);
DECOMP_OFFSET_ASSERT(Data25, m_flag, 0x24);

// ---------------------------------------------------------------------------
// 11-dword (0x2c-byte) block copied by an assignment operator.
// ---------------------------------------------------------------------------
struct Eleven {
    u32 m_a;             // +0x00
    u32 m_b;             // +0x04
    u32 m_c;             // +0x08
    u32 m_d;             // +0x0c
    u32 m_e;             // +0x10
    u32 m_f;             // +0x14
    u32 m_g;             // +0x18
    u32 m_h;             // +0x1c
    u32 m_i;             // +0x20
    u32 m_j;             // +0x24
    u32 m_k;             // +0x28
};
DECOMP_OFFSET_ASSERT(Eleven, m_k, 0x28);
DECOMP_SIZE_ASSERT(Eleven, 0x2c);

struct Wide44 {
    Eleven m_value;      // +0x00
    Wide44& operator=(const Eleven& src);
};
DECOMP_OFFSET_ASSERT(Wide44, m_value, 0x00);

// ---------------------------------------------------------------------------
// Source/destination records where only the dwords at +0x00..+0x10 and
// +0x20..+0x34 are copied.
// ---------------------------------------------------------------------------
struct Src34 {
    u32 m_a;             // +0x00
    u32 m_b;             // +0x04
    u32 m_c;             // +0x08
    u32 m_d;             // +0x0c
    u32 m_e;             // +0x10
    u32 m_skip14[3];     // +0x14..+0x1f
    u32 m_f;             // +0x20
    u32 m_g;             // +0x24
    u32 m_h;             // +0x28
    u32 m_i;             // +0x2c
    u32 m_j;             // +0x30
    u32 m_k;             // +0x34
};
DECOMP_OFFSET_ASSERT(Src34, m_e, 0x10);
DECOMP_OFFSET_ASSERT(Src34, m_f, 0x20);
DECOMP_OFFSET_ASSERT(Src34, m_k, 0x34);

struct Wide34 {
    u32 m_a;             // +0x00
    u32 m_b;             // +0x04
    u32 m_c;             // +0x08
    u32 m_d;             // +0x0c
    u32 m_e;             // +0x10
    u32 m_skip14[3];     // +0x14..+0x1f
    u32 m_f;             // +0x20
    u32 m_g;             // +0x24
    u32 m_h;             // +0x28
    u32 m_i;             // +0x2c
    u32 m_j;             // +0x30
    u32 m_k;             // +0x34
    Wide34& operator=(const Src34& src);
};

// ---------------------------------------------------------------------------
// 12-dword (0x30-byte) block copied by an assignment operator.
// ---------------------------------------------------------------------------
struct Twelve {
    u32 m_0;             // +0x00
    u32 m_1;             // +0x04
    u32 m_2;             // +0x08
    u32 m_3;             // +0x0c
    u32 m_4;             // +0x10
    u32 m_5;             // +0x14
    u32 m_6;             // +0x18
    u32 m_7;             // +0x1c
    u32 m_8;             // +0x20
    u32 m_9;             // +0x24
    u32 m_a;             // +0x28
    u32 m_b;             // +0x2c
};
DECOMP_OFFSET_ASSERT(Twelve, m_b, 0x2c);
DECOMP_SIZE_ASSERT(Twelve, 0x30);

struct Wide48 {
    Twelve m_value;      // +0x00
    Wide48& operator=(const Twelve& src);
};

// ---------------------------------------------------------------------------
// 13-dword block with two float members (+0x20, +0x28).
// ---------------------------------------------------------------------------
struct Mixed13 {
    u32 m_0;             // +0x00
    u32 m_1;             // +0x04
    u32 m_2;             // +0x08
    u32 m_3;             // +0x0c
    u32 m_4;             // +0x10
    u32 m_5;             // +0x14
    u32 m_6;             // +0x18
    u32 m_7;             // +0x1c
    float m_f20;         // +0x20
    u32 m_24;            // +0x24
    float m_f28;         // +0x28
    u32 m_2c;            // +0x2c
    u32 m_30;            // +0x30
};
DECOMP_OFFSET_ASSERT(Mixed13, m_f20, 0x20);
DECOMP_OFFSET_ASSERT(Mixed13, m_f28, 0x28);
DECOMP_OFFSET_ASSERT(Mixed13, m_30, 0x30);
DECOMP_SIZE_ASSERT(Mixed13, 0x34);

struct Wide52 {
    Mixed13 m_value;     // +0x00
    Wide52& operator=(const Mixed13& src);
};

// ---------------------------------------------------------------------------
// Constructor taking a type selector: sets 0.1f defaults, then overrides for
// type 0 (0.2f) and type 1 (0.05f, count 30).
// ---------------------------------------------------------------------------
struct Config82 {
    float m_f0;          // +0x00
    u32 m_p4;            // +0x04
    u32 m_p8;            // +0x08
    u32 m_p0c;           // +0x0c
    u32 m_p10;           // +0x10
    u8 m_b14;            // +0x14
    Config82(int type);
};
DECOMP_OFFSET_ASSERT(Config82, m_f0, 0x00);
DECOMP_OFFSET_ASSERT(Config82, m_p4, 0x04);
DECOMP_OFFSET_ASSERT(Config82, m_p8, 0x08);
DECOMP_OFFSET_ASSERT(Config82, m_p0c, 0x0c);
DECOMP_OFFSET_ASSERT(Config82, m_p10, 0x10);
DECOMP_OFFSET_ASSERT(Config82, m_b14, 0x14);

// ---------------------------------------------------------------------------
// Bitfield accessor: low 30 bits of the dword at +0x08.
// ---------------------------------------------------------------------------
struct Mask30 {
    u32 m_pad00[2];      // +0x00..+0x07
    u32 m_value;         // +0x08
    int Get() const;
};
DECOMP_OFFSET_ASSERT(Mask30, m_value, 0x08);

// ---------------------------------------------------------------------------
// Three floats copied element-wise from a source array.
// ---------------------------------------------------------------------------
struct Vec3Copy {
    float m_x;           // +0x00
    float m_y;           // +0x04
    float m_z;           // +0x08
    void Copy(const float* src);
};
DECOMP_OFFSET_ASSERT(Vec3Copy, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Vec3Copy, m_z, 0x08);

// ---------------------------------------------------------------------------
// Trivial leaf shapes repeated across the range: empty bodies, identity
// accessors, single-field getters and vtable stores. Method names end with the
// low 16 bits of the site's VA so every function stays unique.
// ---------------------------------------------------------------------------
struct Empty {
    void Nop_8190();
    void Nop_9570();
    void Nop_95a0();
    void Nop_95d0();
    void Nop_9820();
    void Nop_9840();
    void Nop_9860();
    void Nop_9870();
    void Nop_a870();
    void Nop_a950();
    void Nop_a960();
    void Nop_a980();
    void Nop_a9a0();
    void Nop_b6b0();
    void Nop_b6c0();
    void Nop_b6e0();
    void Nop_b700();
    void Nop_3300();
    void Nop_3310();
    void Nop_3320();
    void Nop2_8a00(int a, int b);
};

struct Self {
    Self* Self_9810();
    Self* Self_9830();
    Self* Self_9850();
    Self* Self_a860();
    Self* Self_a8d0();
    Self* Self_a970();
    Self* Self_a990();
    Self* Self_b6d0();
    Self* Self_b6f0();
    Self* Self_b710();
    Self* Self_b720();
    Self* Self_bde0();
    Self* Self_bdf0();
};

struct Fields {
    u32 m_0;             // +0x00
    u32 m_4;             // +0x04
    u32 m_8;             // +0x08
    u32 m_c;             // +0x0c
    u32 m_10;            // +0x10
    u32 m_14;            // +0x14
    u32 m_18;            // +0x18
    u32 GetC_8170() const;
    u32 Get8_8180() const;
    u32 Get4_87c0() const;
    u32 Get4_87e0() const;
    u32 GetC_8ab0() const;
    u32 Get18_9030() const;
    u32 Get0_81d0() const;
    u32 Get0_81e0() const;
    u32 Get0_ebd0() const;
};
DECOMP_OFFSET_ASSERT(Fields, m_18, 0x18);

struct VtblSet {
    void* m_vtbl;        // +0x00
    void Init_8160();
    void Init_89c0();
};
DECOMP_OFFSET_ASSERT(VtblSet, m_vtbl, 0x00);

// Writes zero through the second argument and reports success.
struct ZeroOut {
    int Set(int unused, u32* out);
};

// ---------------------------------------------------------------------------
// Stack-object constructor wrappers: a 16-byte-aligned local is built by a
// thiscall constructor taking three ints.
// ---------------------------------------------------------------------------
struct Align16A {
    __declspec(align(16)) u32 m_0;
    u32 m_1;
    u32 m_2;
    u32 m_3;
    u32 m_4;
    u32 m_5;
    u32 m_6;
    u32 m_7;
    void Ctor(int a, int b, int c);
};

struct Align16B {
    __declspec(align(16)) u32 m_0;
    u32 m_1;
    u32 m_2;
    u32 m_3;
    u32 m_4;
    u32 m_5;
    u32 m_6;
    u32 m_7;
    u32 m_8;
    u32 m_9;
    u32 m_a;
    u32 m_b;
    u32 m_c;
    u32 m_d;
    u32 m_e;
    u32 m_f;
    void Ctor(int a, int b, int c);
};

struct Align16C {
    __declspec(align(16)) u32 m_0;
    u32 m_1;
    u32 m_2;
    u32 m_3;
    u32 m_4;
    u32 m_5;
    u32 m_6;
    u32 m_7;
    u32 m_8;
    u32 m_9;
    u32 m_a;
    u32 m_b;
    u32 m_c;
    u32 m_d;
    u32 m_e;
    u32 m_f;
    u32 m_10;
    u32 m_11;
    u32 m_12;
    u32 m_13;
    void Ctor(int a, int b, int c);
};

// ---------------------------------------------------------------------------
// Composite object: a Config82 at +0x08, a Floats6 at +0x20, then a block of
// float tuning constants and flags.
// ---------------------------------------------------------------------------
struct Big82 {
    u32 m_pad0;          // +0x00
    u32 m_p4;            // +0x04
    Config82 m_cfg;      // +0x08
    Floats6 m_fl;        // +0x20
    u8 m_pad38[0x08];    // +0x38..+0x3f
    float m_f40;         // +0x40
    float m_f44;         // +0x44
    float m_f48;         // +0x48
    u8 m_pad4c[0x04];    // +0x4c..+0x4f
    float m_f50;         // +0x50
    float m_f54;         // +0x54
    float m_f58;         // +0x58
    float m_f5c;         // +0x5c
    u32 m_p60;           // +0x60
    u8 m_b64;            // +0x64
    Big82(int arg);
};
DECOMP_OFFSET_ASSERT(Big82, m_p4, 0x04);
DECOMP_OFFSET_ASSERT(Big82, m_cfg, 0x08);
DECOMP_OFFSET_ASSERT(Big82, m_fl, 0x20);
DECOMP_OFFSET_ASSERT(Big82, m_f40, 0x40);
DECOMP_OFFSET_ASSERT(Big82, m_f50, 0x50);
DECOMP_OFFSET_ASSERT(Big82, m_p60, 0x60);
DECOMP_OFFSET_ASSERT(Big82, m_b64, 0x64);

// ---------------------------------------------------------------------------
// Iterates m_p0c elements of 0x14 bytes, threading a value returned by a
// virtual source through a virtual step.
// ---------------------------------------------------------------------------
struct VirtObj {
    virtual void v0();
    virtual void v1();
    virtual void* Fetch();
    virtual void* Step(void* value);
};

struct Out14 {
    void* m_a;           // +0x00
    u32 m_b;             // +0x04
    u8 m_pad08[0x0c];    // +0x08..+0x13
};
DECOMP_OFFSET_ASSERT(Out14, m_b, 0x04);
DECOMP_SIZE_ASSERT(Out14, 0x14);

struct Loop66 {
    u8 m_pad0[0x08];     // +0x00..+0x07
    VirtObj* m_p8;       // +0x08
    s32 m_p0c;           // +0x0c
    void Run(Out14* out);
};
DECOMP_OFFSET_ASSERT(Loop66, m_p8, 0x08);
DECOMP_OFFSET_ASSERT(Loop66, m_p0c, 0x0c);

// ---------------------------------------------------------------------------
// Square-root wrappers (the CRT helper is called out of line because the
// x87 result has to be rounded back to float).
// ---------------------------------------------------------------------------
float SqrtA(float x);
float SqrtB(float x);
float SqrtC(float x);
float InvSqrtA(float x);
float InvSqrtB(float x);

// ---------------------------------------------------------------------------
// Two-dword record swapped between two pointers.
// ---------------------------------------------------------------------------
struct Pair2 {
    u32 m_x;             // +0x00
    u32 m_y;             // +0x04
};
DECOMP_OFFSET_ASSERT(Pair2, m_y, 0x04);
DECOMP_SIZE_ASSERT(Pair2, 8);

// ---------------------------------------------------------------------------
// Source record for the read-through helpers.
// ---------------------------------------------------------------------------
struct Src2 {
    u32 m_0;             // +0x00
    u32 m_4;             // +0x04
};
DECOMP_OFFSET_ASSERT(Src2, m_4, 0x04);

struct VtblReader {
    int Read4_8a10(Src2* src, u32* out);
    void Copy5_8a80(const u32* src, int, int, int, u32* dst);
    void Copy5_9000(const u32* src, int, int, int, u32* dst);
};

// ---------------------------------------------------------------------------
// TLS-backed singleton accessor: fetch the thread block, then dispatch a
// virtual release method with (record, record->m_w4).
// ---------------------------------------------------------------------------
extern "C" u32 g_tls_index;    // SpinTires.exe 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct TlsObj;

struct TlsBlock {
    u8 m_pad00[0x2c];     // +0x00..+0x2b
    TlsObj* m_p2c;       // +0x2c
};
DECOMP_OFFSET_ASSERT(TlsBlock, m_p2c, 0x2c);

struct TlsObj {
    virtual void v0();
    virtual void v1();
    virtual void Release(void* record, u16 flags);
};

struct TlsArg {
    u32 m_0;             // +0x00
    u16 m_w4;            // +0x04
};
DECOMP_OFFSET_ASSERT(TlsArg, m_w4, 0x04);

// ---------------------------------------------------------------------------
// Forwards reordered arguments to virtual slot 9 and returns the first.
// ---------------------------------------------------------------------------
struct VirtCaller {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void Method(int a1, int a2, int a3, int a4);
    int Call(int a1, int a2, int a3, int a4);
};

// ---------------------------------------------------------------------------
// std::vector-like growable array: data, count, capacity|flags.
// ---------------------------------------------------------------------------
struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, int size);
};

// Explicit vtable view of the process-global allocator object at 0x00c9d034.
struct AllocVtbl {
    void* m_slot0;   // +0x00
    void* m_slot1;   // +0x04
    void* m_slot2;   // +0x08
    void* m_slot3;   // +0x0C
    void (__thiscall* m_deallocate)(void* self, void* p, int size);   // +0x10
};
DECOMP_OFFSET_ASSERT(AllocVtbl, m_deallocate, 0x10);

extern "C" Allocator g_alloc_00c9d034;   // SpinTires.exe 0x00c9d034
extern "C" void* __cdecl GrowArray(void* alloc, void* vec, int elemSize);

struct Vec4 {
    u32* m_data;             // +0x00
    u32 m_count;             // +0x04
    u32 m_capacityFlags;     // +0x08
    u32* PushBack();
    u32* PushBackArg(void* alloc);
};
DECOMP_OFFSET_ASSERT(Vec4, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Vec4, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec4, m_capacityFlags, 0x08);

struct Vec108 {
    u8* m_data;              // +0x00
    u32 m_count;             // +0x04
    u32 m_capacityFlags;     // +0x08
    u8* PushBack();
    u8* PushBackArg(void* alloc);
    void Release(Allocator* alloc);
    void ReleaseGlobal();
    void ReleaseGlobal2();
};
DECOMP_OFFSET_ASSERT(Vec108, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Vec108, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec108, m_capacityFlags, 0x08);

// Holder whose first member points at a Vec4.
struct VecHolder {
    Vec4* m_vec;             // +0x00
    void Push(u32 value, u32 unused);
};
DECOMP_OFFSET_ASSERT(VecHolder, m_vec, 0x00);

// ---------------------------------------------------------------------------
// fabs(a - b) < c
// ---------------------------------------------------------------------------
bool NearA(float a, float b, float c);

// ---------------------------------------------------------------------------
// Forwarder: scales the index argument by 0x6c and tail-calls virtual slot 4.
// ---------------------------------------------------------------------------
struct Fwd95 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(int a, int b);
    void Fwd_95b0(int a, int b);
};

// ---------------------------------------------------------------------------
// Element-address calculator: virtual fetch on the argument plus a cached
// count, then a two-part scaled offset.
// ---------------------------------------------------------------------------
struct CalcArg {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int v3();
};

struct CalcA {
    u8 m_pad0[0x0c];     // +0x00..+0x0b
    int m_c;             // +0x0c
    u8 m_pad10[0x0c];    // +0x10..+0x1b
    u8 m_flag;           // +0x1c
    int Compute(CalcArg* arg);
};
DECOMP_OFFSET_ASSERT(CalcA, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(CalcA, m_flag, 0x1c);

// ---------------------------------------------------------------------------
// TLS arena bump allocator: aligned size, then current/limit/end checks.
// ---------------------------------------------------------------------------
struct ArenaBlock {
    u8 m_pad0[0x08];     // +0x00..+0x07
    int m_limit;         // +0x08
    u8* m_cur;           // +0x0c
    u8* m_end;           // +0x10
};
DECOMP_OFFSET_ASSERT(ArenaBlock, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(ArenaBlock, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(ArenaBlock, m_end, 0x10);

// ---------------------------------------------------------------------------
// Index record and a holder whose +0x08 pointer is the element base: the
// getter reads two floats from one 8-byte-stride slot selected by m_4.
// ---------------------------------------------------------------------------
struct SrcIdx {
    u32 m_0;             // +0x00
    int m_4;             // +0x04
};
DECOMP_OFFSET_ASSERT(SrcIdx, m_4, 0x04);

struct Holder95E0 {
    u8 m_pad0[0x08];     // +0x00..+0x07
    u8* m_base;          // +0x08
    void Get(const SrcIdx* src, int index, float* a, float* b);
};
DECOMP_OFFSET_ASSERT(Holder95E0, m_base, 0x08);

// ---------------------------------------------------------------------------
// Object constructor: vtable and flag word, a six-float block at +0x08
// initialised to 1.0/0.5 and then overwritten by the 24-byte payload copy.
// ---------------------------------------------------------------------------
struct Aq920Hdr {
    void* m_vtbl;        // +0x00
    u16 m_pad4;          // +0x04
    u16 m_flags6;        // +0x06
    Aq920Hdr();
};
DECOMP_OFFSET_ASSERT(Aq920Hdr, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(Aq920Hdr, m_flags6, 0x06);
DECOMP_SIZE_ASSERT(Aq920Hdr, 0x08);

struct Aq920 : Aq920Hdr, Floats6 {
    Aq920(const S6* src);
};

// ---------------------------------------------------------------------------
// Header with two byte counts; the helper shifts 4-byte words between two
// 8-byte-stride slots.
// ---------------------------------------------------------------------------
struct Hdr95 {
    u8 m_0;              // +0x00
    u8 m_1;              // +0x01
};
DECOMP_OFFSET_ASSERT(Hdr95, m_1, 0x01);

void Shift95(Hdr95* h, int from, int to);

// ---------------------------------------------------------------------------
// Float bit-twiddling family: recover the mantissa scaled by the exponent and
// re-apply the sign of the input, then bias the result by +/- 1.
// ---------------------------------------------------------------------------
union FloatBits {
    float m_f;
    u32 m_u;
};

int ConvertA(float x);
int ConvertB(float x);

// ---------------------------------------------------------------------------
// Vector-array object: vtable at +0x00, data at +0x08, count at +0x0c,
// capacity|flags at +0x10, extra dword at +0x14. Release frees the storage
// through the global allocator and re-initialises the header.
// ---------------------------------------------------------------------------
struct VecVtbl {
    void* m_vtbl;            // +0x00
    u32 m_4;                 // +0x04
    u8* m_data;              // +0x08
    u32 m_count;             // +0x0c
    u32 m_capacityFlags;     // +0x10
    u32 m_14;                // +0x14
    void Release();
};
DECOMP_OFFSET_ASSERT(VecVtbl, m_data, 0x08);
DECOMP_OFFSET_ASSERT(VecVtbl, m_count, 0x0c);
DECOMP_OFFSET_ASSERT(VecVtbl, m_capacityFlags, 0x10);
DECOMP_OFFSET_ASSERT(VecVtbl, m_14, 0x14);

// ---------------------------------------------------------------------------
// Three-float vector whose inverse length is written through an out pointer.
// ---------------------------------------------------------------------------
struct Vec3Len {
    float m_0;              // +0x00
    float m_4;              // +0x04
    float m_8;              // +0x08
    void InvLen(float* out);
};
DECOMP_OFFSET_ASSERT(Vec3Len, m_8, 0x08);

// ---------------------------------------------------------------------------
// 0x64-byte record copied whole by an assignment-like method.
// ---------------------------------------------------------------------------
struct Elem48 {
    V4 m_0;              // +0x00
    V4 m_1;              // +0x10
    V4 m_2;              // +0x20
};
DECOMP_OFFSET_ASSERT(Elem48, m_1, 0x10);
DECOMP_OFFSET_ASSERT(Elem48, m_2, 0x20);
DECOMP_SIZE_ASSERT(Elem48, 0x30);

struct S100 {
    Elem48 m_elems[2];   // +0x00..+0x5f
    u32 m_tail;          // +0x60
};
DECOMP_OFFSET_ASSERT(S100, m_tail, 0x60);
DECOMP_SIZE_ASSERT(S100, 0x64);

struct Blob100 {
    S100 m_value;        // +0x00
    void Copy(const S100* src);
};
DECOMP_OFFSET_ASSERT(Blob100, m_value, 0x00);

// ---------------------------------------------------------------------------
// Difference of two vectors, doubled, stored at +0x10.
// ---------------------------------------------------------------------------
struct Delta95 {
    u8 m_pad0[0x10];         // +0x00..+0x0f
    float m_x;              // +0x10
    float m_y;              // +0x14
    float m_z;              // +0x18
    float m_w;              // +0x1c
    void SetDelta(const float* a, const float* b);
};
DECOMP_OFFSET_ASSERT(Delta95, m_x, 0x10);
DECOMP_OFFSET_ASSERT(Delta95, m_w, 0x1c);

// ---------------------------------------------------------------------------
// Element table at +0x06 (8-byte stride) with a byte count at +0x02; every
// non-0xffff word is dispatched to a virtual method.
// ---------------------------------------------------------------------------
struct Entry8 {
    u16 m_word;          // +0x00
    u16 m_rest[3];       // +0x02..+0x07 (only the word is read here)
};
DECOMP_SIZE_ASSERT(Entry8, 8);

struct Table8 {
    u8 m_0;              // +0x00
    u8 m_1;              // +0x01
    u8 m_count;          // +0x02
    u8 m_pad3[3];        // +0x03..+0x05
    Entry8 m_entries[1]; // +0x06
};
DECOMP_OFFSET_ASSERT(Table8, m_count, 0x02);
DECOMP_OFFSET_ASSERT(Table8, m_entries, 0x06);

struct DispatchArg {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(u16 word, u32 arg);
};

void RunTable(Table8* table, DispatchArg* target, u32 arg);

// ---------------------------------------------------------------------------
// Loop over m_count18 elements of 0x14 bytes, threading a virtual fetch/step
// through a second object at +0x14.
// ---------------------------------------------------------------------------
struct Loop95 {
    u8 m_pad0[0x14];     // +0x00..+0x13
    VirtObj* m_p14;      // +0x14
    int m_count18;       // +0x18
    void Run(Out14* out);
};
DECOMP_OFFSET_ASSERT(Loop95, m_p14, 0x14);
DECOMP_OFFSET_ASSERT(Loop95, m_count18, 0x18);

// ---------------------------------------------------------------------------
// 0x00948830: 0x2d-byte record initializer (four zero floats, one sentinel).
// ---------------------------------------------------------------------------
struct Init51 {
    u32 m_00;          // +0x00 = 0xbf5e0c
    u8 m_pad04[2];     // +0x04..+0x05
    u16 m_06;          // +0x06 = 1
    u8 m_pad08[8];     // +0x08..+0x0f
    float m_10[4];     // +0x10..+0x1c = 0.0f
    u32 m_20;          // +0x20 = 0
    u32 m_24;          // +0x24 = 0
    u32 m_28;          // +0x28 = 0x80000000
    u8 m_2c;           // +0x2c = 2
    Init51* Init();
};
DECOMP_OFFSET_ASSERT(Init51, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Init51, m_28, 0x28);
DECOMP_OFFSET_ASSERT(Init51, m_2c, 0x2c);

} // namespace exe_aq
