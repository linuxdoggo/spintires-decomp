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
extern "C" u32 g_exe_r_alloc[];

// Vector growth helpers that live elsewhere in the image (VAs in exe_r.cpp).
extern "C" void __cdecl FUN_00597460(void* alloc, void* vec, u32 elemSize);
extern "C" int __cdecl FUN_005973d0(void* alloc, void* vec, u32 cap, u32 elemSize);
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
// Bitfield copy: two plain words then three packed fields of one flag word
// (1 + 1 + 30 bits; the 30-bit tail is one assignment in the retail code).
// ---------------------------------------------------------------------------
struct PackedBits {
    u8 m_pad00[0x08];
    u32 m_d8;            // +0x08
    u32 m_dC;            // +0x0C
    u32 m_f0 : 1;        // +0x10
    u32 m_f1 : 1;
    u32 m_rest : 30;
    PackedBits& operator=(const PackedBits& o);
};
DECOMP_OFFSET_ASSERT(PackedBits, m_d8, 0x08);
DECOMP_OFFSET_ASSERT(PackedBits, m_dC, 0x0C);
DECOMP_SIZE_ASSERT(PackedBits, 0x14);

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
    virtual void Slot2(void* p, u32 size);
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

// Thin vector wrappers: forward two arguments plus the global allocator to the
// out-of-line growth routine, which receives the vector in ecx.
struct WrapA {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Grow(void* alloc, u32 a, u32 b);
    void Call(u32 a, u32 b);
};
DECOMP_OFFSET_ASSERT(WrapA, m_count, 0x04);
DECOMP_OFFSET_ASSERT(WrapA, m_cap, 0x08);

struct WrapB {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Grow(void* alloc, u32 a, u32 b);
    void Call(u32 a, u32 b);
};
DECOMP_OFFSET_ASSERT(WrapB, m_count, 0x04);
DECOMP_OFFSET_ASSERT(WrapB, m_cap, 0x08);

struct WrapC {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Grow(void* alloc, u32 a, u32 b);
    void Call(u32 a, u32 b);
};
DECOMP_OFFSET_ASSERT(WrapC, m_count, 0x04);
DECOMP_OFFSET_ASSERT(WrapC, m_cap, 0x08);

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

// Pair of small vectors created around a caller-supplied value.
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


// Same release through the process-global allocator object at 0x00c9d034,
// parameterised by element size (ELEM) and container tag (TAG).
template<int ELEM, int TAG>
struct RelVec {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Release();
};
typedef RelVec<4, 0> RelVec4;
DECOMP_OFFSET_ASSERT(RelVec4, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RelVec4, m_count, 0x04);
DECOMP_OFFSET_ASSERT(RelVec4, m_cap, 0x08);

// Capacity-reservation family over the global allocator: exact and doubling
// growth, optional explicit allocator argument, and optional element fill or
// count update. Each TAG distinguishes a distinct container instantiation.
template<int ELEM, int TAG>
struct ReserveExact {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    int Reserve(int n);
};

template<int ELEM, int TAG>
struct ReserveDouble {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    int Reserve(int n);
};

template<int ELEM, int TAG>
struct ResizeDouble {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Resize(int n);
};

template<int ELEM, int TAG>
struct ResizeDoubleAlloc {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Resize(void* alloc, int n);
};

template<int ELEM, int TAG>
struct AppendUninit {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    u32* Append(void* alloc, int n);
};

template<int ELEM, int TAG>
struct AppendUninitGlobal {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    u32* Append(int n);
};

template<int ELEM, int TAG>
struct ResizeFill {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Resize(int n, const u32* value);
};

template<int ELEM, int TAG>
struct ResizeFillAlloc {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Resize(void* alloc, int n, const u32* value);
};

typedef ReserveExact<4, 0> ReserveExact4;
DECOMP_OFFSET_ASSERT(ReserveExact4, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ReserveExact4, m_cap, 0x08);

// Intrusive-list drain: unlink each node from the head-terminated chain and
// hand it to the global allocator's slot-2 release. OFF is the offset of the
// node's prev link (next is at OFF+4); the block size is OFF+0xC.
template<int OFF, int TAG>
struct SpliceNode {
    u8 m_pad[OFF];
    u32 m_prev;          // +OFF
    u32 m_next;          // +OFF+4
};
typedef SpliceNode<0x604, 0> SpliceNode604;
DECOMP_OFFSET_ASSERT(SpliceNode604, m_prev, 0x604);
DECOMP_OFFSET_ASSERT(SpliceNode604, m_next, 0x608);

template<int OFF, int TAG>
struct SpliceLoop {
    u32* m_head;         // +0x00
    u32 m_d4;            // +0x04
    u32 m_d8;            // +0x08
    void Drain();
};

template<int OFF, int TAG>
struct SpliceLoopClear {
    u32* m_head;         // +0x00
    u32 m_d4;            // +0x04
    u32 m_d8;            // +0x08
    void Drain();
};
typedef SpliceLoop<0x604, 0> SpliceLoop604;
typedef SpliceLoopClear<0x604, 0> SpliceLoopClear604;
DECOMP_OFFSET_ASSERT(SpliceLoop604, m_head, 0x00);
DECOMP_OFFSET_ASSERT(SpliceLoopClear604, m_d8, 0x08);

// Destructor of a vector of 12-byte sub-vectors (first, count, capacity in
// the top two flag bits). Each live sub-vector's buffer is released with an
// 8-byte element size, then the outer buffer (12-byte elements) is released.
struct Elem12Vec {
    u32 m_first;         // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
};
DECOMP_OFFSET_ASSERT(Elem12Vec, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Elem12Vec, m_cap, 0x08);
DECOMP_SIZE_ASSERT(Elem12Vec, 0x0C);

template<int TAG>
struct VecOfVec {
    Elem12Vec* m_elems;  // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Destroy();
};
DECOMP_OFFSET_ASSERT(VecOfVec<0>, m_count, 0x04);
DECOMP_OFFSET_ASSERT(VecOfVec<0>, m_cap, 0x08);

// Pool-node acquisition: fetch the free list from an offset in a holder, or
// refill it from the pool indicated by WHICH, then pop one node and bump the
// holder's use counter at OFF+0xC.
extern "C" void* __cdecl FUN_00617300();   // 0x00617300
extern "C" void* __cdecl FUN_00617370();   // 0x00617370
extern "C" void* __cdecl FUN_006183a0();   // 0x006183a0
extern "C" void* __cdecl FUN_006188a0();   // 0x006188a0
extern "C" void* __cdecl FUN_00618910();   // 0x00618910

template<int WHICH> struct PoolSource;
template<> struct PoolSource<0> { static void* Get() { return FUN_00617300(); } };
template<> struct PoolSource<1> { static void* Get() { return FUN_00617370(); } };
template<> struct PoolSource<2> { static void* Get() { return FUN_006183a0(); } };
template<> struct PoolSource<3> { static void* Get() { return FUN_006188a0(); } };
template<> struct PoolSource<4> { static void* Get() { return FUN_00618910(); } };

template<int OFF, int WHICH, int TAG>
struct PoolGet {
    u32* m_ptr;          // +0x00
    u32* Get();
};
typedef PoolGet<0x600, 2, 0> PoolGet600;
DECOMP_OFFSET_ASSERT(PoolGet600, m_ptr, 0x00);

// Make-room / push families over the global allocator or an explicit one.
template<int ELEM, int TAG>
struct MakeRoomGlobal {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    u32* MakeRoom();
};

template<int ELEM, int TAG>
struct MakeRoomAlloc {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    u32* MakeRoom(void* alloc);
};

template<int ELEM, int TAG>
struct Push2Alloc {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Push(void* alloc, const u32* src);
};

template<int ELEM, int TAG>
struct Push2Global {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Push(const u32* src);
};

template<int ELEM, int TAG>
struct PushCopyAlloc {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Push(void* alloc, const u32* src);
};

template<int ELEM, int TAG>
struct PushCopyGlobal {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Push(const u32* src);
};
typedef MakeRoomGlobal<8, 0> MakeRoomGlobal8;
DECOMP_OFFSET_ASSERT(MakeRoomGlobal8, m_cap, 0x08);

// Out-of-line intrusive drain helpers (declared here so their call sites can be
// pinned with RELOC lines in exe_r.cpp).
extern "C" void __fastcall FUN_006209a0(void* self);
extern "C" void __fastcall FUN_00620a10(void* self);
extern "C" void __fastcall FUN_006212b0(void* self);
extern "C" void __fastcall FUN_00621320(void* self);
extern "C" void __fastcall FUN_00621660(void* self);
extern "C" void __fastcall FUN_006216d0(void* self);
extern "C" void __fastcall FUN_00623c50(void* self);
extern "C" void __fastcall FUN_00623cc0(void* self);

struct VtDrainA {
    void* m_vptr;        // +0x00
    u16 m_size04;        // +0x04
    u8 m_pad06[0x1E];
    void Destroy();
    VtDrainA* DestroyRelease(u8 flags);
};
DECOMP_OFFSET_ASSERT(VtDrainA, m_vptr, 0x00);
DECOMP_OFFSET_ASSERT(VtDrainA, m_size04, 0x04);

struct VtDrainB {
    void* m_vptr;        // +0x00
    u16 m_size04;        // +0x04
    u8 m_pad06[0x1E];
    void Destroy();
    VtDrainB* DestroyRelease(u8 flags);
};
DECOMP_OFFSET_ASSERT(VtDrainB, m_vptr, 0x00);


extern "C" int __stdcall FUN_005bf0f0(void* key);   // 0x005bf0f0



// Resize a vector of 12-byte sub-vectors: grow (doubling), destroy the sub-
// vectors above the new count, and zero-initialise new sub-vectors below it.
template<int ELEM, int TAG>
struct ResizeDestroyAlloc {
    Elem12Vec* m_elems;  // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Resize(void* alloc, int n);
};

template<int ELEM, int TAG>
struct ResizeDestroyGlobal {
    Elem12Vec* m_elems;  // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Resize(int n);
};
typedef ResizeDestroyAlloc<8, 0> ResizeDestroyAlloc8;
DECOMP_OFFSET_ASSERT(ResizeDestroyAlloc8, m_cap, 0x08);


// Per-thread allocator release wrappers.
extern "C" void __stdcall FUN_005bf2e0(void* p);    // 0x005bf2e0
extern "C" void __fastcall FUN_005bed80(void* p);   // 0x005bed80 (ret)
extern "C" void __fastcall FUN_00604f80(void* p);   // 0x00604f80
extern "C" void __fastcall FUN_0062a640(void* p);   // 0x0062a640

struct DelB {
    u32 m_pad0;          // +0x00
    u16 m_size;          // +0x04
    DelB* Destroy(u8 flags);
};
DECOMP_OFFSET_ASSERT(DelB, m_size, 0x04);

struct DelC {
    void* m_d0;
    DelC* Destroy(u8 flags);
};

struct DelD {
    void* m_d0;
    DelD* Destroy(u8 flags);
};


// Push a tagged field value (src->m_p30->m_val28) into a 4-byte-element vector.
struct Src30 {
    u8 m_pad00[0x30];
    u32* m_field28;      // +0x30
};
DECOMP_OFFSET_ASSERT(Src30, m_field28, 0x30);

struct PushFieldThis {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Push(Src30* src);
};
DECOMP_OFFSET_ASSERT(PushFieldThis, m_cap, 0x08);

struct PushFieldHolder {
    PushFieldThis* m_vec; // +0x00
    u32 m_flag;           // +0x04
    void Push(Src30* src);
};
DECOMP_OFFSET_ASSERT(PushFieldHolder, m_flag, 0x04);


// Pool acquisition followed by caller-specific node initialisation.
// POST selects the initialisation applied to the popped node.
template<int OFF, int WHICH, int POST, int TAG>
struct PoolGetInit {
    u32* m_ptr;          // +0x00
    u32* Fast();
    u32* WithSrc(const u32* src);
};


// Field-by-field tail copies (compiler-generated struct assignment).
struct CopyDst18 {
    u8 m_pad00[0x10];
    u32 m_f0;
    u32 m_f1;
    u32 m_f2;
    u32 m_f3;
    u32 m_f4;
    u32 m_f5;
    u32 m_f6;
    u32 m_f7;
    u32 m_f8;
    u32 m_f9;
    u32 m_f10;
    u32 m_f11;
    u32 m_f12;
    u32 m_f13;
    u32 m_f14;
    u32 m_f15;
    u32 m_f16;
    u32 m_f17;
    CopyDst18* CopyFrom(const CopyDst18& src);
};
DECOMP_OFFSET_ASSERT(CopyDst18, m_f0, 0x10);
DECOMP_SIZE_ASSERT(CopyDst18, 0x58);

struct CopyDst15 {
    u8 m_pad00[0x08];
    u32 m_f0;
    u32 m_f1;
    u32 m_f2;
    u32 m_f3;
    u32 m_f4;
    u32 m_f5;
    u32 m_f6;
    u32 m_f7;
    u32 m_f8;
    u32 m_f9;
    u32 m_f10;
    u32 m_f11;
    u32 m_f12;
    u32 m_f13;
    u32 m_f14;
    CopyDst15* CopyFrom(const CopyDst15& src);
};
DECOMP_OFFSET_ASSERT(CopyDst15, m_f0, 0x08);
DECOMP_SIZE_ASSERT(CopyDst15, 0x44);

// ---------------------------------------------------------------------------
// Axis-aligned 4-component bounds overlap test: eight <= comparisons produce
// two 4-bit separation masks, and the low three axes must all be unseparated.
// The fourth component is used only to build the second mask's high bit.
// ---------------------------------------------------------------------------
template<int TAG>
struct Bounds4 {
    u32 m_pad00;         // +0x00
    u32 m_active;        // +0x04
    u32 m_pad08[2];      // +0x08..+0x0F
    float m_min[4];      // +0x10
    float m_max[4];      // +0x20
    bool __thiscall Overlaps(const Bounds4& o) const;
};
typedef Bounds4<0> Bounds40;
DECOMP_OFFSET_ASSERT(Bounds40, m_active, 0x04);
DECOMP_OFFSET_ASSERT(Bounds40, m_min, 0x10);
DECOMP_OFFSET_ASSERT(Bounds40, m_max, 0x20);
DECOMP_SIZE_ASSERT(Bounds40, 0x30);

// ---------------------------------------------------------------------------
// 32-node free-list pool chunk refill. The allocator at 0x00c9d034 returns a
// SIZE-byte chunk whose 32 free nodes are threaded backwards at STRIDE spacing
// ending at offset OFF; the head pointer lives at +OFF and the holder backlink
// at +OFF+8.
// ---------------------------------------------------------------------------
struct PoolAlloc {
    virtual void* Slot0(u32 n);
    virtual void* Slot1(u32 n);
};

template<int SIZE, int STRIDE, int OFF, int TAG>
struct PoolRefill {
    u8 m_pad00[0x08];
    static void __fastcall Refill(void** holder);
};

template<int SIZE, int STRIDE, int OFF, int TAG>
void __fastcall PoolRefill<SIZE, STRIDE, OFF, TAG>::Refill(void** holder) {
    u32* prev = 0;
    u8* chunk = (u8*)((PoolAlloc*)g_exe_r_alloc)->Slot1(SIZE);
    if (chunk != 0) {
        u32* tail = 0;
        int k = 31;
        u32* cur = (u32*)(chunk + OFF - STRIDE);
        do {
            *cur = (u32)prev;
            tail = cur;
            prev = cur;
            --k;
            cur -= STRIDE / 4;
        } while (k >= 0);
        *(u32**)(chunk + OFF) = tail;
        *(u32*)(chunk + OFF + 0xC) = 0;
        *(u32*)(chunk + OFF + 4) = 0;
        *(u32**)(chunk + OFF + 8) = (u32*)*holder;
        *holder = chunk;
        void* old = *(void**)(chunk + OFF + 8);
        if (old != 0) {
            *(u32**)((u8*)old + OFF + 4) = (u32*)chunk;
        }
    }
}

// ---------------------------------------------------------------------------
// Tagged-capacity vector release: the capacity word at +0x0C carries a sign
// flag; when clear, the buffer is handed to vtable slot 4 of the global
// allocator with byte size cap*4.
// ---------------------------------------------------------------------------
struct RelCapVec {
    u8 m_pad00[4];       // +0x00
    u32* m_first;        // +0x04
    u32 m_count;         // +0x08
    u32 m_cap;           // +0x0C
    void Release();
    void ReleaseTwo();
};
DECOMP_OFFSET_ASSERT(RelCapVec, m_first, 0x04);
DECOMP_OFFSET_ASSERT(RelCapVec, m_count, 0x08);
DECOMP_OFFSET_ASSERT(RelCapVec, m_cap, 0x0C);

// ---------------------------------------------------------------------------
// Push into a global-allocator vector: 8-byte pair copy and zeroed 16-byte
// element (returning the address of the new slot).
// ---------------------------------------------------------------------------
struct PushPair8Vec {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    void Push(const u32* src);
};
struct PushZero16Vec {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    u32* Push(void* alloc);
};
DECOMP_OFFSET_ASSERT(PushPair8Vec, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(PushZero16Vec, m_cap, 0x08);

// ---------------------------------------------------------------------------
// Indexed pair table: entries are { holder*, index }, where holder+8 holds
// an array of 2-bit-tagged pointers to objects with x/y at +0x08/+0x0C and
// an extra word at +0x54.
// ---------------------------------------------------------------------------
struct PairObj {
    u8 m_pad00[8];       // +0x00..+0x07
    s32 m_x;             // +0x08
    s32 m_y;             // +0x0C
    u8 m_pad10[0x44];    // +0x10..+0x53
    u32 m_val54;         // +0x54
};
DECOMP_OFFSET_ASSERT(PairObj, m_x, 0x08);
DECOMP_OFFSET_ASSERT(PairObj, m_y, 0x0C);
DECOMP_OFFSET_ASSERT(PairObj, m_val54, 0x54);

struct PairHolder {
    u8 m_pad00[8];
    PairObj* m_slots[4]; // +0x08
};
DECOMP_OFFSET_ASSERT(PairHolder, m_slots, 0x08);

struct PairEntry {
    PairHolder* m_holder; // +0x00
    s32 m_index;          // +0x04
};
DECOMP_SIZE_ASSERT(PairEntry, 0x08);

inline PairObj* PairPick(PairHolder* h, s32 idx) {
    return h->m_slots[(9 >> (idx * 2)) & 3];
}

template<int TAG>
struct PairEntryVec {
    PairEntry* m_entries; // +0x00
    s32 m_count;          // +0x04
    void Set54(u32 v);
    void Add54(u32 v);
    s32 Count54(u32 v) const;
};
typedef PairEntryVec<0> PairEntryVec0;
DECOMP_OFFSET_ASSERT(PairEntryVec0, m_count, 0x04);

s32 __cdecl CrossXY(Orient* o, s32 py, s32 px);

// Tagged pair holder whose slot array at +0x08 is indexed both directly and
// through the 2-bit rotate; +0x14 holds a parallel flag array.
struct TaggedHolder {
    u32 m_pad00[2];      // +0x00
    PairObj* m_slots[3]; // +0x08..+0x10
    u32 m_flags[4];      // +0x14
};
DECOMP_OFFSET_ASSERT(TaggedHolder, m_slots, 0x08);
DECOMP_OFFSET_ASSERT(TaggedHolder, m_flags, 0x14);

struct TaggedEntry {
    TaggedHolder* m_holder; // +0x00
    s32 m_index;            // +0x04
};
DECOMP_SIZE_ASSERT(TaggedEntry, 0x08);

bool __fastcall PairOrdered(TaggedHolder* h);
bool __fastcall PairHasFree(TaggedHolder* h);

// ---------------------------------------------------------------------------
// Linear index lookup in a word vector or a 16-byte-element vector (first two
// dwords compared), returning -1 when absent.
// ---------------------------------------------------------------------------
template<int STRIDE>
struct FindVec {
    u32* m_first;        // +0x00
    s32 m_count;         // +0x04
    s32 Find(const u32* key, s32 start, s32 end) const;
};
typedef FindVec<1> FindVec4;
DECOMP_OFFSET_ASSERT(FindVec4, m_count, 0x04);

// Two-word bitfield exchange at +0x22/+0x24.
struct WordPair22 {
    u8 m_pad00[0x22];
    u16 m_flags;         // +0x22
    u16 m_word24;        // +0x24
};
DECOMP_OFFSET_ASSERT(WordPair22, m_flags, 0x22);
DECOMP_OFFSET_ASSERT(WordPair22, m_word24, 0x24);
void __cdecl SwapBits22(WordPair22* dst, WordPair22* src);

// Virtual comparison: call slot 1 with (a, 1) and test result <= b.
struct VirtCmp {
    void* m_vptr;        // +0x00
    bool __thiscall Leq(u32 a, u32 b, u32 c);
};
DECOMP_OFFSET_ASSERT(VirtCmp, m_vptr, 0x00);

// Thin forwarder returning its argument.
struct FwdTo1C {
    u8 m_pad00[0x1C];
    u32 m_ptr1C;         // +0x1C
    u32 __thiscall Forward(u32 arg);
};
DECOMP_OFFSET_ASSERT(FwdTo1C, m_ptr1C, 0x1C);

extern "C" void* __fastcall FUN_00632d40(void* self);
struct FwdTarget {
    void __thiscall Call(u32 a, u32 b);
};
struct NodeInit3 {
    u8 m_pad00[8];
    u32 a;               // +0x08
    u32 b;               // +0x0C
    u32 c;               // +0x10
    u8 m_pad14[0x0E];
    u16 d;               // +0x22
    u16 e;               // +0x24
};
DECOMP_OFFSET_ASSERT(NodeInit3, a, 0x08);
DECOMP_OFFSET_ASSERT(NodeInit3, d, 0x22);
DECOMP_OFFSET_ASSERT(NodeInit3, e, 0x24);
struct InitReturnedObj {
    void* m_pad[8];      // +0x00..+0x1F
    void __thiscall Init(u32 a, u32 b, u32 c);
};

// Pool node pop from the free list at holder+0x800, with a backlink at node+0x30.
struct PoolState800 {
    u32* m_holder[2];    // +0x00 (holder pointer), +0x04 (prev node)
    u32 m_count;         // +0x08
    void* __fastcall Pop();
};
DECOMP_OFFSET_ASSERT(PoolState800, m_count, 0x08);

template<int OFF, int WHICH, int TAG>
struct PoolPop {
    u32* m_holder[2];    // +0x00 (holder pointer), +0x04 (prev node)
    u32 m_count;         // +0x08
    void* __fastcall Pop();
};

// Comparison of two 4-float arrays at +0x20 using a tagged holder.
struct FlaggedCmp {
    u32* m_holder;       // +0x00
    s32 m_index;         // +0x04
    FlaggedCmp* __thiscall Compare(u32* objA, s32 idx);
};
DECOMP_OFFSET_ASSERT(FlaggedCmp, m_index, 0x04);

// Virtual slot 3 takes a pointer to a local word; the result is returned in
// eax and the rounded quotient of that word by 4 is written back.
struct Div4Virt {
    void* m_vptr;        // +0x00
    u32 __thiscall CallDiv4(u32* value);
};
DECOMP_OFFSET_ASSERT(Div4Virt, m_vptr, 0x00);

// ---------------------------------------------------------------------------
// Capacity-flagged vector destroy: deallocate the buffer via global allocator
// slot 4 (size cap << SHIFT), reset to inline, and optionally release the
// object itself through the thread-local heap when the low flag bit is set.
// ---------------------------------------------------------------------------
template<int SHIFT, int TLS_SIZE, int TAG>
struct DestroyVec {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    DestroyVec* Destroy(u8 flags);
};
typedef DestroyVec<2, 0xC, 0> DestroyVec4;
DECOMP_OFFSET_ASSERT(DestroyVec4, m_count, 0x04);
DECOMP_OFFSET_ASSERT(DestroyVec4, m_cap, 0x08);

// Pop a pool node from the 0x600 holder and initialise three tagged words.
extern "C" u32* __fastcall FUN_006326a0(void* self);
struct OwnerReleaser {
    void __thiscall Release(void* owner);
};

struct InitFromPop {
    u8 m_pad00[0x10];
    void __thiscall Init(u32 a, u32 b, u32 flags);
};

// Capacity-flagged vector that owns an intrusive-refcounted object at +0x20.
struct VecWithOwner {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    u8 m_pad0C[0x14];
    u32* m_owner;        // +0x20
    void __thiscall Release(VecWithOwner* v);
};
DECOMP_OFFSET_ASSERT(VecWithOwner, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(VecWithOwner, m_owner, 0x20);

template<int ELEM, int TAG>
struct PushZeroRet {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
    u32* Push();
};

struct Src28 {
    u8 m_pad00[0x30];
    u32* m_field30;      // +0x30
};
struct PairFromFieldsVec {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
};
struct PairFromFields {
    PairFromFieldsVec* m_vec; // +0x00
    u32 __thiscall Push(const Src28* a, const Src28* b);
};

// ---------------------------------------------------------------------------
// Array of 12-byte capacity-flagged vectors (first, count, cap), cleared in
// reverse order. SHIFT selects the element size of the released buffer.
// ---------------------------------------------------------------------------
struct RelCapVec12 {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    u32 m_cap;           // +0x08
};
DECOMP_SIZE_ASSERT(RelCapVec12, 0x0C);

template<int SHIFT, int TAG>
void __cdecl ClearVecRange(u32* base, int n) {
    --n;
    if (n >= 0) {
        RelCapVec12* e = (RelCapVec12*)(base + 8 + n * 12);
        do {
            e->m_count = 0;
            if ((s32)e->m_cap >= 0) {
                ((Alloc2*)g_exe_r_alloc)->Deallocate(e->m_first, (e->m_cap & 0x3fffffffu) << SHIFT);
            }
            e->m_first = 0;
            e->m_cap = 0x80000000u;
            --n;
            e -= 1;
        } while (n >= 0);
    }
}

// ---------------------------------------------------------------------------
// Hash-bucket lookup: bucket = table[hash % count], with a linked chain of
// entries of stride STRIDE u32s whose first two words form the search key.
// ---------------------------------------------------------------------------
struct HashBucket {
    u32* m_entries;      // +0x00
    u32 m_count;         // +0x04
};
DECOMP_SIZE_ASSERT(HashBucket, 0x08);

template<int STRIDE, int SWAPPED, int TAG>
struct HashTable {
    HashBucket* m_buckets; // +0x00
    u32 m_bucketCount;     // +0x04
    u32* Find(u32 hash, const u32* key);
};
typedef HashTable<4, 0, 0> HashTable4;
DECOMP_OFFSET_ASSERT(HashTable4, m_bucketCount, 0x04);

// ---------------------------------------------------------------------------
// Destroy an outer vector of 12-byte capacity-flagged inner vectors, then
// release the outer buffer (12-byte elements) through the global allocator.
// ---------------------------------------------------------------------------
template<int INNER_SIZE, int TAG>
struct DestroyNested {
    RelCapVec12* m_elems; // +0x00
    u32 m_count;          // +0x04
    u32 m_cap;            // +0x08
    void __fastcall Destroy();
};
typedef DestroyNested<20, 0> DestroyNested20;
DECOMP_OFFSET_ASSERT(DestroyNested20, m_cap, 0x08);

// Linear search for a 4-float key inside an 8-byte-stride pointer vector.
struct Vec12Vec {
    float** m_items;     // +0x00
    s32 m_count;         // +0x04
    s32 Find(const float* key, s32 start, s32 end) const;
};
DECOMP_OFFSET_ASSERT(Vec12Vec, m_count, 0x04);

// Linear search for a 2-word key in a 20-byte-stride vector, matching either
// key order.
struct FindPair20Vec {
    u32* m_first;        // +0x00
    u32 m_count;         // +0x04
    s32 Find(const u32* key, s32 start, s32 end) const;
};
DECOMP_OFFSET_ASSERT(FindPair20Vec, m_count, 0x04);

// Reverse-clear the inner 12-byte vectors of a vector-of-vectors holder.
template<int INNER_SIZE, int TAG>
struct ClearInner {
    RelCapVec12* m_elems; // +0x00
    u32 m_count;          // +0x04
    u32 m_pad08;          // +0x08
    void __fastcall Clear();
};
typedef ClearInner<20, 0> ClearInner20;
DECOMP_OFFSET_ASSERT(ClearInner20, m_count, 0x04);

} // namespace exe_r
