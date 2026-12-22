#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00620000..0x0063ffff helpers (unit exe/exe_r).
//
// This range holds a dense cluster of small container/table/vector helpers:
// three-word (first, count, capacity) sequences whose capacity word carries
// flag bits in the top two bits (0x80000000 = inline storage, 0x40000000 =
// "allocated"), packed 30/2-bit values, and small-vector constructors with
// inline storage. Everything here uses a standard ABI.
// ---------------------------------------------------------------------------

// Callees that live elsewhere in the image. Their real VAs are given here;
// the closest standard ABI is used and the call-site symbol is pinned by the
// RELOC lines in exe_r.cpp.
extern "C" void __fastcall FUN_006313f0(void* self);   // 0x006313f0
extern "C" void __fastcall FUN_00631780(void* self);   // 0x00631780

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Vector growth helpers that live elsewhere in the image (VAs in exe_r.cpp).
extern "C" void __cdecl FUN_00597460(void* alloc, void* vec, u32 elemSize);
extern "C" int __cdecl FUN_005973d0(void* alloc, void* vec, u32 cap, u32 elemSize);
extern "C" void __stdcall FUN_006153c0(void* alloc, u32 a, u32 b);   // 0x006153c0
extern "C" void __stdcall FUN_00615250(void* alloc, u32 a, u32 b);   // 0x00615250
extern "C" void __stdcall FUN_00616370(void* alloc, u32 a, u32 b);   // 0x00616370
extern "C" void __cdecl FUN_00616b80(void* a, int b, int c, void* d); // 0x00616b80
extern "C" void __cdecl FUN_00616ca0(void* a, int b, int c, void* d); // 0x00616ca0

namespace exe_r {

// ---------------------------------------------------------------------------
// Identity accessors: mov eax,ecx; ret.
// ---------------------------------------------------------------------------
struct IdentA {
    void* Get();
};

struct IdentB {
    void* Get();
};

struct IdentC {
    void* Get();
};

struct IdentD {
    void* Get();
};

// ---------------------------------------------------------------------------
// Empty body (ret).
// ---------------------------------------------------------------------------
struct EmptyT {
    void DoNothing();
};

// ---------------------------------------------------------------------------
// Field reader: returns the dword at +0x24 of the object passed by pointer.
// ---------------------------------------------------------------------------
struct Obj24 {
    u8 m_pad00[0x24];
    u32 m_value;         // +0x24
};
DECOMP_OFFSET_ASSERT(Obj24, m_value, 0x24);

u32 __cdecl GetField24(Obj24* obj);

// ---------------------------------------------------------------------------
// Packed value split: a 30-bit value and its 2 flag bits stored separately.
// ---------------------------------------------------------------------------
struct BitsA {
    u32 m_value;         // +0x00
    u32 m_flags;         // +0x04
    BitsA(const u32* packed);
};
DECOMP_OFFSET_ASSERT(BitsA, m_value, 0x00);
DECOMP_OFFSET_ASSERT(BitsA, m_flags, 0x04);

struct BitsB {
    u32 m_value;         // +0x00
    u32 m_flags;         // +0x04
    BitsB(const u32* packed);
};
DECOMP_OFFSET_ASSERT(BitsB, m_value, 0x00);
DECOMP_OFFSET_ASSERT(BitsB, m_flags, 0x04);

struct BitsC {
    u32 m_value;         // +0x00
    u32 m_flags;         // +0x04
    BitsC(u32 packed);
};
DECOMP_OFFSET_ASSERT(BitsC, m_value, 0x00);
DECOMP_OFFSET_ASSERT(BitsC, m_flags, 0x04);

struct BitsD {
    u32 m_value;         // +0x00
    u32 m_flags;         // +0x04
    BitsD(u32 packed);
};
DECOMP_OFFSET_ASSERT(BitsD, m_value, 0x00);
DECOMP_OFFSET_ASSERT(BitsD, m_flags, 0x04);

// ---------------------------------------------------------------------------
// Indexed table probe: the element at m_table[m_index + 5] is a flagged word
// whose low two bits are flags; the value itself is the rest.
// ---------------------------------------------------------------------------
struct TabIdxA {
    u32* m_table;        // +0x00
    s32 m_index;         // +0x04
    bool IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(TabIdxA, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TabIdxA, m_index, 0x04);

struct TabIdxB {
    u32* m_table;        // +0x00
    s32 m_index;         // +0x04
    bool IsNotEmpty() const;
};
DECOMP_OFFSET_ASSERT(TabIdxB, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TabIdxB, m_index, 0x04);

struct TabIdxC {
    u32* m_table;        // +0x00
    s32 m_index;         // +0x04
    bool IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(TabIdxC, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TabIdxC, m_index, 0x04);

struct TabIdxD {
    u32* m_table;        // +0x00
    s32 m_index;         // +0x04
    bool IsNotEmpty() const;
};
DECOMP_OFFSET_ASSERT(TabIdxD, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TabIdxD, m_index, 0x04);

// ---------------------------------------------------------------------------
// Three-word sequences (first, count, capacity). The capacity word carries
// flag bits in the top two bits; the count is the live element count.
// ---------------------------------------------------------------------------
struct TriA {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    TriA();
};
DECOMP_OFFSET_ASSERT(TriA, m_first, 0x00);
DECOMP_OFFSET_ASSERT(TriA, m_count, 0x04);
DECOMP_OFFSET_ASSERT(TriA, m_cap, 0x08);

struct TriB {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    TriB();
};
DECOMP_OFFSET_ASSERT(TriB, m_first, 0x00);
DECOMP_OFFSET_ASSERT(TriB, m_count, 0x04);
DECOMP_OFFSET_ASSERT(TriB, m_cap, 0x08);

struct TriC {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    TriC();
};
DECOMP_OFFSET_ASSERT(TriC, m_first, 0x00);
DECOMP_OFFSET_ASSERT(TriC, m_count, 0x04);
DECOMP_OFFSET_ASSERT(TriC, m_cap, 0x08);

struct TriD {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    TriD();
};
DECOMP_OFFSET_ASSERT(TriD, m_first, 0x00);
DECOMP_OFFSET_ASSERT(TriD, m_count, 0x04);
DECOMP_OFFSET_ASSERT(TriD, m_cap, 0x08);

struct VecN1 {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    VecN1();
};
DECOMP_OFFSET_ASSERT(VecN1, m_first, 0x00);
DECOMP_OFFSET_ASSERT(VecN1, m_count, 0x04);
DECOMP_OFFSET_ASSERT(VecN1, m_cap, 0x08);

struct VecN2 {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    VecN2();
};
DECOMP_OFFSET_ASSERT(VecN2, m_first, 0x00);
DECOMP_OFFSET_ASSERT(VecN2, m_count, 0x04);
DECOMP_OFFSET_ASSERT(VecN2, m_cap, 0x08);

struct VecN3 {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    VecN3();
};
DECOMP_OFFSET_ASSERT(VecN3, m_first, 0x00);
DECOMP_OFFSET_ASSERT(VecN3, m_count, 0x04);
DECOMP_OFFSET_ASSERT(VecN3, m_cap, 0x08);

struct VecN4 {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    VecN4();
};
DECOMP_OFFSET_ASSERT(VecN4, m_first, 0x00);
DECOMP_OFFSET_ASSERT(VecN4, m_count, 0x04);
DECOMP_OFFSET_ASSERT(VecN4, m_cap, 0x08);

// ---------------------------------------------------------------------------
// Two-word sequence (first, last) zero-initialised.
// ---------------------------------------------------------------------------
struct PairA {
    u32* m_first;        // +0x00
    u32* m_last;         // +0x04
    PairA();
};
DECOMP_OFFSET_ASSERT(PairA, m_first, 0x00);
DECOMP_OFFSET_ASSERT(PairA, m_last, 0x04);

// ---------------------------------------------------------------------------
// 8-byte-element vector: pop the last element and return a pointer to it.
// ---------------------------------------------------------------------------
struct Vec8 {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32* PopBack();
};
DECOMP_OFFSET_ASSERT(Vec8, m_first, 0x00);
DECOMP_OFFSET_ASSERT(Vec8, m_count, 0x04);

// ---------------------------------------------------------------------------
// Small vectors: inline storage inside the object, capacity word flagged with
// 0x80000000. Inline buffer starts right after the three words unless the
// element alignment pushes it further (SmallVec32A pads to +0x10).
// ---------------------------------------------------------------------------
struct SmallVec16A {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    u32 m_inline[4];     // +0x0C (16 bytes)
    SmallVec16A(u32 count);
};
DECOMP_OFFSET_ASSERT(SmallVec16A, m_first, 0x00);
DECOMP_OFFSET_ASSERT(SmallVec16A, m_count, 0x04);
DECOMP_OFFSET_ASSERT(SmallVec16A, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(SmallVec16A, m_inline, 0x0C);

struct SmallVec16B {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    u32 m_inline[4];     // +0x0C (16 bytes)
    SmallVec16B(u32 count);
};
DECOMP_OFFSET_ASSERT(SmallVec16B, m_first, 0x00);
DECOMP_OFFSET_ASSERT(SmallVec16B, m_count, 0x04);
DECOMP_OFFSET_ASSERT(SmallVec16B, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(SmallVec16B, m_inline, 0x0C);

struct SmallVec32A {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    u32 m_pad0C;         // +0x0C
    u32 m_inline[8];     // +0x10 (32 bytes)
    SmallVec32A(u32 count);
};
DECOMP_OFFSET_ASSERT(SmallVec32A, m_first, 0x00);
DECOMP_OFFSET_ASSERT(SmallVec32A, m_count, 0x04);
DECOMP_OFFSET_ASSERT(SmallVec32A, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(SmallVec32A, m_inline, 0x10);

struct SmallVec64A {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    u32 m_inline[16];    // +0x0C (64 bytes)
    SmallVec64A(u32 count);
};
DECOMP_OFFSET_ASSERT(SmallVec64A, m_first, 0x00);
DECOMP_OFFSET_ASSERT(SmallVec64A, m_count, 0x04);
DECOMP_OFFSET_ASSERT(SmallVec64A, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(SmallVec64A, m_inline, 0x0C);

struct SmallVec16C {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    u32 m_inline[4];     // +0x0C (16 bytes)
    SmallVec16C();
};
DECOMP_OFFSET_ASSERT(SmallVec16C, m_first, 0x00);
DECOMP_OFFSET_ASSERT(SmallVec16C, m_count, 0x04);
DECOMP_OFFSET_ASSERT(SmallVec16C, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(SmallVec16C, m_inline, 0x0C);

struct SmallVec16D {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    u32 m_inline[4];     // +0x0C (16 bytes)
    SmallVec16D();
};
DECOMP_OFFSET_ASSERT(SmallVec16D, m_first, 0x00);
DECOMP_OFFSET_ASSERT(SmallVec16D, m_count, 0x04);
DECOMP_OFFSET_ASSERT(SmallVec16D, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(SmallVec16D, m_inline, 0x0C);

// Two-byte small vector built around one value: inline buffer at +0x0C.
struct SmallVec2A {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    u32 m_inline[1];     // +0x0C
    SmallVec2A(u32 value);
};
DECOMP_OFFSET_ASSERT(SmallVec2A, m_first, 0x00);
DECOMP_OFFSET_ASSERT(SmallVec2A, m_count, 0x04);
DECOMP_OFFSET_ASSERT(SmallVec2A, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(SmallVec2A, m_inline, 0x0C);

struct SmallVec2B {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    u32 m_inline[1];     // +0x0C
    SmallVec2B(u32 value);
};
DECOMP_OFFSET_ASSERT(SmallVec2B, m_first, 0x00);
DECOMP_OFFSET_ASSERT(SmallVec2B, m_count, 0x04);
DECOMP_OFFSET_ASSERT(SmallVec2B, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(SmallVec2B, m_inline, 0x0C);

// Flag byte at +0x00, then a two-byte small vector based at +0x10.
struct SmallVec2C {
    u8 m_flag;           // +0x00
    u8 m_pad01[0x03];     // +0x01..+0x03
    u32* m_first;        // +0x04
    u32 m_count;         // +0x08
    u32 m_cap;           // +0x0C
    u32 m_inline[1];     // +0x10
    SmallVec2C();
};
DECOMP_OFFSET_ASSERT(SmallVec2C, m_flag, 0x00);
DECOMP_OFFSET_ASSERT(SmallVec2C, m_first, 0x04);
DECOMP_OFFSET_ASSERT(SmallVec2C, m_count, 0x08);
DECOMP_OFFSET_ASSERT(SmallVec2C, m_cap, 0x0C);
DECOMP_OFFSET_ASSERT(SmallVec2C, m_inline, 0x10);

// ---------------------------------------------------------------------------
// Indexed table read that splits the flagged word into a value/flag pair.
// ---------------------------------------------------------------------------
struct BitPair {
    u32 m_value;         // +0x00
    u32 m_flags;         // +0x04
};
DECOMP_OFFSET_ASSERT(BitPair, m_value, 0x00);
DECOMP_OFFSET_ASSERT(BitPair, m_flags, 0x04);

struct TabGetA {
    u32* m_table;        // +0x00
    s32 m_index;         // +0x04
    BitPair Get() const;
};
DECOMP_OFFSET_ASSERT(TabGetA, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TabGetA, m_index, 0x04);

struct TabGetB {
    u32* m_table;        // +0x00
    s32 m_index;         // +0x04
    BitPair Get() const;
};
DECOMP_OFFSET_ASSERT(TabGetB, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TabGetB, m_index, 0x04);

// Same probe, but the flag pair is decomposed through a 2-bit field lookup:
// m_flags = (K >> (m_flags * 2)) & 3 with K = 9 or 0x12 depending on the type.
struct TabGetC {
    u32* m_table;        // +0x00
    s32 m_index;         // +0x04
    void Get(BitPair* out) const;
};
DECOMP_OFFSET_ASSERT(TabGetC, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TabGetC, m_index, 0x04);

struct TabGetD {
    u32* m_table;        // +0x00
    s32 m_index;         // +0x04
    void Get(BitPair* out) const;
};
DECOMP_OFFSET_ASSERT(TabGetD, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TabGetD, m_index, 0x04);

struct TabGetE {
    u32* m_table;        // +0x00
    s32 m_index;         // +0x04
    void Get(BitPair* out) const;
};
DECOMP_OFFSET_ASSERT(TabGetE, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TabGetE, m_index, 0x04);

struct TabGetF {
    u32* m_table;        // +0x00
    s32 m_index;         // +0x04
    void Get(BitPair* out) const;
};
DECOMP_OFFSET_ASSERT(TabGetF, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TabGetF, m_index, 0x04);

struct TabGetG {
    u32* m_table;        // +0x00
    s32 m_index;         // +0x04
    BitPair Get() const;
};
DECOMP_OFFSET_ASSERT(TabGetG, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TabGetG, m_index, 0x04);

struct TabGetH {
    u32* m_table;        // +0x00
    s32 m_index;         // +0x04
    BitPair Get() const;
};
DECOMP_OFFSET_ASSERT(TabGetH, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TabGetH, m_index, 0x04);

struct TabGetI {
    u32* m_table;        // +0x00
    s32 m_index;         // +0x04
    BitPair Get() const;
};
DECOMP_OFFSET_ASSERT(TabGetI, m_table, 0x00);
DECOMP_OFFSET_ASSERT(TabGetI, m_index, 0x04);

// ---------------------------------------------------------------------------
// Self-updating probes: the flagged word both replaces the table pointer and
// selects the next index through a 2-bit field lookup.
// ---------------------------------------------------------------------------
struct Packed30A {
    u32* m_table;        // +0x00
    s32 m_index;         // +0x04
    void Normalize();
};
DECOMP_OFFSET_ASSERT(Packed30A, m_table, 0x00);
DECOMP_OFFSET_ASSERT(Packed30A, m_index, 0x04);

struct Packed30B {
    u32* m_table;        // +0x00
    s32 m_index;         // +0x04
    void Next();
};
DECOMP_OFFSET_ASSERT(Packed30B, m_table, 0x00);
DECOMP_OFFSET_ASSERT(Packed30B, m_index, 0x04);

// ---------------------------------------------------------------------------
// Free-list release: unlink the block at the current index, clearing the
// block's next-link for its bucket, then clear the table slot.
// ---------------------------------------------------------------------------
struct FreeNode {
    u32 m_head[5];       // +0x00..+0x13
    u32 m_links[4];      // +0x14 (one link per flag bucket)
};
DECOMP_OFFSET_ASSERT(FreeNode, m_links, 0x14);

struct FreeListA {
    u32* m_table;        // +0x00
    s32 m_index;         // +0x04
    void Release();
};
DECOMP_OFFSET_ASSERT(FreeListA, m_table, 0x00);
DECOMP_OFFSET_ASSERT(FreeListA, m_index, 0x04);

// ---------------------------------------------------------------------------
// Shared-owner test: the flagged word points at an object whose owner word at
// +0x38 must equal the table's owner word.
// ---------------------------------------------------------------------------
struct OwnerObj {
    u8 m_pad00[0x38];
    u32 m_owner;         // +0x38
};
DECOMP_OFFSET_ASSERT(OwnerObj, m_owner, 0x38);

bool __stdcall SameOwner(void* unused, TabGetC* tab);

// ---------------------------------------------------------------------------
// Loop helpers.
// ---------------------------------------------------------------------------
struct Elem12 {
    u32 m_first;         // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
};
DECOMP_OFFSET_ASSERT(Elem12, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Elem12, m_cap, 0x08);

struct LoopClearA {
    Elem12* m_first;     // +0x00
    s32 m_count;         // +0x04
    s32 m_other;         // +0x08
    s32 m_tail;          // +0x0C
    void Clear();
};
DECOMP_OFFSET_ASSERT(LoopClearA, m_first, 0x00);
DECOMP_OFFSET_ASSERT(LoopClearA, m_count, 0x04);
DECOMP_OFFSET_ASSERT(LoopClearA, m_other, 0x08);
DECOMP_OFFSET_ASSERT(LoopClearA, m_tail, 0x0C);

void __cdecl ClearTriA(Elem12* p, int n);
void __cdecl ClearTriB(Elem12* p, int n);
void __cdecl ClearTriC(Elem12* p, int n);

// ---------------------------------------------------------------------------
// Bitfield copy: two plain words then three packed fields of one flag word.
// ---------------------------------------------------------------------------
struct PackedBits {
    u8 m_pad00[0x08];
    u32 m_d8;            // +0x08
    u32 m_dC;            // +0x0C
    u32 m_f0 : 1;        // +0x10
    u32 m_f1 : 1;
    u32 m_f2 : 2;
    u32 m_f3 : 28;
    PackedBits& operator=(const PackedBits& o);
};
DECOMP_OFFSET_ASSERT(PackedBits, m_d8, 0x08);
DECOMP_OFFSET_ASSERT(PackedBits, m_dC, 0x0C);

// ---------------------------------------------------------------------------
// Orientation test over a two-entry lookup table: cross(b - a, p - a) with
// a = table[index], b = table[(9 >> (index * 2)) & 3].
// ---------------------------------------------------------------------------
struct Vec2i {
    u32 m_k0;            // +0x00
    u32 m_k1;            // +0x04
    s32 m_x;             // +0x08
    s32 m_y;             // +0x0C
};
DECOMP_OFFSET_ASSERT(Vec2i, m_x, 0x08);
DECOMP_OFFSET_ASSERT(Vec2i, m_y, 0x0C);
DECOMP_SIZE_ASSERT(Vec2i, 0x10);

struct Orient {
    Vec2i** m_table;     // +0x00 (array of pointers to entries)
    u32 m_index;         // +0x04
};
DECOMP_OFFSET_ASSERT(Orient, m_table, 0x00);
DECOMP_OFFSET_ASSERT(Orient, m_index, 0x04);

s32 __cdecl Cross(Orient* o, Vec2i* p);

// ---------------------------------------------------------------------------
// Intrusive node unlink with a reference-counted owner: the node is detached
// from the ring, the owner's count drops, and when the owner's refcount hits
// zero the storage release routine is tail-called.
// ---------------------------------------------------------------------------
// Four containers of the same shape whose reference count sits at a
// different offset in each.
struct InnerA {
    u8 m_pad00[0xE0C];
    s32 m_refs;          // +0xE0C
};
DECOMP_OFFSET_ASSERT(InnerA, m_refs, 0xE0C);

struct InnerB {
    u8 m_pad00[0xC0C];
    s32 m_refs;          // +0xC0C
};
DECOMP_OFFSET_ASSERT(InnerB, m_refs, 0xC0C);

struct InnerC {
    u8 m_pad00[0x60C];
    s32 m_refs;          // +0x60C
};
DECOMP_OFFSET_ASSERT(InnerC, m_refs, 0x60C);

struct InnerD {
    u8 m_pad00[0x80C];
    s32 m_refs;          // +0x80C
};
DECOMP_OFFSET_ASSERT(InnerD, m_refs, 0x80C);

struct NodeA {
    NodeA* m_next;       // +0x00
    NodeA* m_prev;       // +0x04
    u8 m_pad08[0x58];    // +0x08..+0x5F
    InnerA* m_owner;     // +0x60
};
DECOMP_OFFSET_ASSERT(NodeA, m_next, 0x00);
DECOMP_OFFSET_ASSERT(NodeA, m_prev, 0x04);
DECOMP_OFFSET_ASSERT(NodeA, m_owner, 0x60);

struct NodeB {
    NodeB* m_next;       // +0x00
    NodeB* m_prev;       // +0x04
    u8 m_pad08[0x48];    // +0x08..+0x4F
    InnerB* m_owner;     // +0x50
};
DECOMP_OFFSET_ASSERT(NodeB, m_owner, 0x50);

struct NodeC {
    NodeC* m_next;       // +0x00
    NodeC* m_prev;       // +0x04
    u8 m_pad08[0x18];    // +0x08..+0x1F
    InnerC* m_owner;     // +0x20
};
DECOMP_OFFSET_ASSERT(NodeC, m_owner, 0x20);

struct NodeD {
    NodeD* m_next;       // +0x00
    NodeD* m_prev;       // +0x04
    u8 m_pad08[0x28];    // +0x08..+0x2F
    InnerD* m_owner;     // +0x30
};
DECOMP_OFFSET_ASSERT(NodeD, m_owner, 0x30);

struct OwnerA {
    u32 m_pad0;          // +0x00
    void* m_head;        // +0x04
    s32 m_count;         // +0x08
    void Pop(NodeA* n);
};
DECOMP_OFFSET_ASSERT(OwnerA, m_head, 0x04);
DECOMP_OFFSET_ASSERT(OwnerA, m_count, 0x08);

struct OwnerB {
    u32 m_pad0;          // +0x00
    void* m_head;        // +0x04
    s32 m_count;         // +0x08
    void Pop(NodeB* n);
};

struct OwnerC {
    u32 m_pad0;          // +0x00
    void* m_head;        // +0x04
    s32 m_count;         // +0x08
    void Pop(NodeC* n);
};

struct OwnerD {
    u32 m_pad0;          // +0x00
    void* m_head;        // +0x04
    s32 m_count;         // +0x08
    void Pop(NodeD* n);
};

// Tail-call targets for the release routines (VAs in exe_r.cpp).
extern "C" void __stdcall FUN_00611360(InnerA* p);   // 0x00611360
extern "C" void __stdcall FUN_006113c0(InnerB* p);   // 0x006113c0
extern "C" void __stdcall FUN_00611a40(InnerC* p);   // 0x00611a40
extern "C" void __stdcall FUN_00611aa0(InnerD* p);   // 0x00611aa0

// ---------------------------------------------------------------------------
// Scalar destroying-destructor shape: reset the vptr, then release the storage
// through the per-thread allocator when the low flag bit is set.
// ---------------------------------------------------------------------------
struct DelA {
    void* m_vptr;        // +0x00
    DelA* Destroy(u32 flags);
};
DECOMP_OFFSET_ASSERT(DelA, m_vptr, 0x00);

// Allocator with the deallocate slot at vtable +0x10.
struct Alloc2 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Deallocate(void* p, u32 size);
};

// Vector release: hand the buffer back to the allocator, then reset to the
// inline-storage state.
struct RelA {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Release(Alloc2* a);
};
DECOMP_OFFSET_ASSERT(RelA, m_count, 0x04);
DECOMP_OFFSET_ASSERT(RelA, m_cap, 0x08);

struct RelB {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Release(Alloc2* a);
};
DECOMP_OFFSET_ASSERT(RelB, m_count, 0x04);
DECOMP_OFFSET_ASSERT(RelB, m_cap, 0x08);

// ---------------------------------------------------------------------------
// Two flag bytes, each followed by a two-byte small vector.
// ---------------------------------------------------------------------------
struct Pair2 {
    u8 m_flagA;          // +0x00
    u8 m_pad01[0x03];     // +0x01..+0x03
    u32* m_firstA;       // +0x04
    u32 m_countA;        // +0x08
    u32 m_capA;          // +0x0C
    u32 m_inlineA[2];    // +0x10
    u8 m_flagB;          // +0x18
    u8 m_pad19[0x03];     // +0x19..+0x1B
    u32* m_firstB;       // +0x1C
    u32 m_countB;        // +0x20
    u32 m_capB;          // +0x24
    u32 m_inlineB[2];    // +0x28
    Pair2();
};
DECOMP_OFFSET_ASSERT(Pair2, m_flagA, 0x00);
DECOMP_OFFSET_ASSERT(Pair2, m_firstA, 0x04);
DECOMP_OFFSET_ASSERT(Pair2, m_capA, 0x0C);
DECOMP_OFFSET_ASSERT(Pair2, m_inlineA, 0x10);
DECOMP_OFFSET_ASSERT(Pair2, m_flagB, 0x18);
DECOMP_OFFSET_ASSERT(Pair2, m_firstB, 0x1C);
DECOMP_OFFSET_ASSERT(Pair2, m_capB, 0x24);
DECOMP_OFFSET_ASSERT(Pair2, m_inlineB, 0x28);

// ---------------------------------------------------------------------------
// Element vectors over the global allocator at 0x00c9d034: first/count/
// capacity, with the capacity flags in the top two bits. Push() appends one
// element; MakeRoom() grows when full and returns the new slot.
// ---------------------------------------------------------------------------
struct Vec4A {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Push(const u32* v);
};
DECOMP_OFFSET_ASSERT(Vec4A, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec4A, m_cap, 0x08);

struct Vec4B {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Push(const u32* v);
};
DECOMP_OFFSET_ASSERT(Vec4B, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec4B, m_cap, 0x08);

struct Vec4C {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Push(const float* v);
};
DECOMP_OFFSET_ASSERT(Vec4C, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec4C, m_cap, 0x08);

struct Vec4D {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Push(const u32* v);
};
DECOMP_OFFSET_ASSERT(Vec4D, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec4D, m_cap, 0x08);

struct Vec4E {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Push(const u32* v);
};
DECOMP_OFFSET_ASSERT(Vec4E, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec4E, m_cap, 0x08);

struct Elem8 {
    u32 m_d[2];
};

struct Vec8A {
    Elem8* m_first;      // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    Elem8* MakeRoom();
};
DECOMP_OFFSET_ASSERT(Vec8A, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec8A, m_cap, 0x08);

struct Elem70 {
    u32 m_d[0x1C];
};
DECOMP_SIZE_ASSERT(Elem70, 0x70);

struct Vec70A {
    Elem70* m_first;     // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    Elem70* MakeRoom();
};
DECOMP_OFFSET_ASSERT(Vec70A, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec70A, m_cap, 0x08);

struct Elem32 {
    u32 m_d[8];
};
DECOMP_SIZE_ASSERT(Elem32, 0x20);

struct Vec32A {
    Elem32* m_first;     // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    Elem32* MakeRoom();
};
DECOMP_OFFSET_ASSERT(Vec32A, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec32A, m_cap, 0x08);

// Thin allocator wrappers: forward both arguments plus the global allocator.
struct WrapA {
    void Call(u32 a, u32 b);
};

struct WrapB {
    void Call(u32 a, u32 b);
};

struct WrapC {
    void Call(u32 a, u32 b);
};

// Bounded-range forwarders: run the worker over [0, n-1) when n > 1.
void __cdecl ForwardA(void* a, int n, void* p);
void __cdecl ForwardB(void* a, int n, void* p);

// Capacity reservation: grows to max(n, 2 * capacity) through the allocator
// and returns the grower's result (0 when no growth was needed).
struct Vec8B {
    Elem8* m_first;      // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    int Reserve(int n);
};
DECOMP_OFFSET_ASSERT(Vec8B, m_cap, 0x08);

struct Vec4F {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    int Reserve(int n);
};
DECOMP_OFFSET_ASSERT(Vec4F, m_cap, 0x08);

// ---------------------------------------------------------------------------
// Pair of small vectors created around a caller-supplied value.
// ---------------------------------------------------------------------------
struct MultiVecA {
    u32* m_f0;           // +0x00
    u32 m_c4;            // +0x04
    u32 m_cap8;          // +0x08
    u32 m_capC;          // +0x0C
    u32 m_c10;           // +0x10
    u32 m_c14;           // +0x14
    u32 m_cap18;         // +0x18
    MultiVecA(u32* value);
};
DECOMP_OFFSET_ASSERT(MultiVecA, m_f0, 0x00);
DECOMP_OFFSET_ASSERT(MultiVecA, m_c4, 0x04);
DECOMP_OFFSET_ASSERT(MultiVecA, m_cap8, 0x08);
DECOMP_OFFSET_ASSERT(MultiVecA, m_capC, 0x0C);
DECOMP_OFFSET_ASSERT(MultiVecA, m_c10, 0x10);
DECOMP_OFFSET_ASSERT(MultiVecA, m_c14, 0x14);
DECOMP_OFFSET_ASSERT(MultiVecA, m_cap18, 0x18);

// ---------------------------------------------------------------------------
// Objects whose first word is a vtable pointer (the table lives in .rdata and
// is pinned by RELOC). VtObjA/VtObjB share a layout except for the two tail
// members; +0x14 is left untouched by the constructor.
// ---------------------------------------------------------------------------
struct VtObjA {
    void* m_vptr;        // +0x00
    u16 m_w4;            // +0x04
    u16 m_w6;            // +0x06
    u32 m_d8;            // +0x08
    u32 m_dC;            // +0x0C
    u32 m_d10;           // +0x10
    u32 m_d14;           // +0x14 (not initialised)
    u32 m_d18;           // +0x18
    u32 m_d1C;           // +0x1C
    u32 m_d20;           // +0x20
    VtObjA();
};
DECOMP_OFFSET_ASSERT(VtObjA, m_vptr, 0x00);
DECOMP_OFFSET_ASSERT(VtObjA, m_w4, 0x04);
DECOMP_OFFSET_ASSERT(VtObjA, m_w6, 0x06);
DECOMP_OFFSET_ASSERT(VtObjA, m_d8, 0x08);
DECOMP_OFFSET_ASSERT(VtObjA, m_d10, 0x10);
DECOMP_OFFSET_ASSERT(VtObjA, m_d14, 0x14);
DECOMP_OFFSET_ASSERT(VtObjA, m_d18, 0x18);
DECOMP_OFFSET_ASSERT(VtObjA, m_d20, 0x20);
DECOMP_SIZE_ASSERT(VtObjA, 0x24);

struct VtObjB {
    void* m_vptr;        // +0x00
    u16 m_w4;            // +0x04
    u16 m_w6;            // +0x06
    u32 m_d8;            // +0x08
    u32 m_dC;            // +0x0C
    u32 m_d10;           // +0x10
    u32 m_d14;           // +0x14 (not initialised)
    u32 m_d18;           // +0x18
    u32 m_d1C;           // +0x1C
    u32 m_d20;           // +0x20
    VtObjB();
};
DECOMP_OFFSET_ASSERT(VtObjB, m_vptr, 0x00);
DECOMP_OFFSET_ASSERT(VtObjB, m_w6, 0x06);
DECOMP_OFFSET_ASSERT(VtObjB, m_d8, 0x08);
DECOMP_OFFSET_ASSERT(VtObjB, m_d18, 0x18);
DECOMP_OFFSET_ASSERT(VtObjB, m_d20, 0x20);
DECOMP_SIZE_ASSERT(VtObjB, 0x24);

// ---------------------------------------------------------------------------
// Guarded destroy: calls the cleanup routine on the held pointer, then
// returns itself.
// ---------------------------------------------------------------------------
struct GuardA {
    void* m_ptr;         // +0x00
    GuardA* Destroy();
};
DECOMP_OFFSET_ASSERT(GuardA, m_ptr, 0x00);

// ---------------------------------------------------------------------------
// Sub-object forwarder: the real body lives at +0x23C.
// ---------------------------------------------------------------------------
struct SubObjA {
    u8 m_pad00[0x23C];
    void Method();
};

// ---------------------------------------------------------------------------
// Per-thread heap block release: the heap pointer comes from the thread-local
// slot, its allocator is a polymorphic object, and the block header carries a
// 16-bit size just past the first word.
// ---------------------------------------------------------------------------
struct Alloc {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* p, u32 n);
};

struct Heap {
    u8 m_pad00[0x2C];
    Alloc* m_alloc;      // +0x2C
};
DECOMP_OFFSET_ASSERT(Heap, m_alloc, 0x2C);

struct Block {
    u32 m_0;             // +0x00
    u16 m_size;          // +0x04
};
DECOMP_OFFSET_ASSERT(Block, m_size, 0x04);

void __cdecl ReleaseBlockA(Block* block);
void __cdecl ReleaseBlockB(Block* block);

} // namespace exe_r
