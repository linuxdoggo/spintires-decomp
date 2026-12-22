#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00500000..0x0051ffff leaf helpers (unit exe/exe_i).
//
// The range is dominated by /GL + /LTCG whole-program copy helpers whose
// arguments live in custom registers (ecx/edx/eax/esi read before write).
// Those are NOT annotated here; see the "LTCG custom-register blockers"
// note in exe_i.cpp for the per-function evidence. Everything declared in
// this header uses a standard C++ ABI (cdecl/stdcall/thiscall/fastcall).
// ---------------------------------------------------------------------------

namespace exe_i {

// ---------------------------------------------------------------------------
// (last - first) >> 2 element-count accessor (first at +0x0C, last at +0x10),
// the same layout exe_e matched as Arr4*: twelve distinct classes.
// ---------------------------------------------------------------------------
#define EXE_I_ARR2(CLASS)                  \
    struct CLASS {                        \
        u8 m_pad00[0x0C]; /* +0x00..+0x0B */ \
        s32 m_first;      /* +0x0C */         \
        s32 m_last;       /* +0x10 */         \
        int Size() const;                     \
    };                                        \
    DECOMP_OFFSET_ASSERT(CLASS, m_first, 0x0C); \
    DECOMP_OFFSET_ASSERT(CLASS, m_last, 0x10);

EXE_I_ARR2(Arr2A)
EXE_I_ARR2(Arr2B)
EXE_I_ARR2(Arr2C)
EXE_I_ARR2(Arr2D)
EXE_I_ARR2(Arr2E)
EXE_I_ARR2(Arr2F)
EXE_I_ARR2(Arr2G)
EXE_I_ARR2(Arr2H)
EXE_I_ARR2(Arr2I)
EXE_I_ARR2(Arr2J)
EXE_I_ARR2(Arr2K)
EXE_I_ARR2(Arr2L)

// ---------------------------------------------------------------------------
// Same layout with 8-byte elements: (last - first) >> 3.
// ---------------------------------------------------------------------------
struct Arr3A {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    s32 m_first;        // +0x0C
    s32 m_last;         // +0x10
    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr3A, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr3A, m_last, 0x10);

struct Arr3B {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    s32 m_first;        // +0x0C
    s32 m_last;         // +0x10
    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr3B, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr3B, m_last, 0x10);

// ---------------------------------------------------------------------------
// Same layout with 16-byte elements: (last - first) >> 4.
// ---------------------------------------------------------------------------
struct Arr4M {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    s32 m_first;        // +0x0C
    s32 m_last;         // +0x10
    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4M, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4M, m_last, 0x10);

struct Arr4N {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    s32 m_first;        // +0x0C
    s32 m_last;         // +0x10
    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4N, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4N, m_last, 0x10);

struct Arr4P {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    s32 m_first;        // +0x0C
    s32 m_last;         // +0x10
    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4P, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4P, m_last, 0x10);

struct Arr4Q {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    s32 m_first;        // +0x0C
    s32 m_last;         // +0x10
    int Size() const;
};
DECOMP_OFFSET_ASSERT(Arr4Q, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Arr4Q, m_last, 0x10);

// ---------------------------------------------------------------------------
// "Has no complete element" probes over the same (first,last) pair:
// ((last - first) & ~(element_size-1)) == 0, plus one unmasked variant that
// just tests (last - first) == 0.
// ---------------------------------------------------------------------------
struct Emp3A {
    u8 m_pad00[0x0C];
    s32 m_first;  // +0x0C
    s32 m_last;   // +0x10
    int IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(Emp3A, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Emp3A, m_last, 0x10);

struct Emp3B {
    u8 m_pad00[0x0C];
    s32 m_first;  // +0x0C
    s32 m_last;   // +0x10
    int IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(Emp3B, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Emp3B, m_last, 0x10);

struct Emp3C {
    u8 m_pad00[0x0C];
    s32 m_first;  // +0x0C
    s32 m_last;   // +0x10
    int IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(Emp3C, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Emp3C, m_last, 0x10);

struct Emp7A {  // 8-byte elements
    u8 m_pad00[0x0C];
    s32 m_first;  // +0x0C
    s32 m_last;   // +0x10
    int IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(Emp7A, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(Emp7A, m_last, 0x10);

struct EmpFA {  // 16-byte elements
    u8 m_pad00[0x0C];
    s32 m_first;  // +0x0C
    s32 m_last;   // +0x10
    int IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(EmpFA, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(EmpFA, m_last, 0x10);

struct EqDiffA {  // no mask: (last - first) == 0
    u8 m_pad00[0x0C];
    s32 m_first;  // +0x0C
    s32 m_last;   // +0x10
    int IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(EqDiffA, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(EqDiffA, m_last, 0x10);

// ---------------------------------------------------------------------------
// Whole-object zero probe: *(s32*)this == 0 (field at +0x00).
// ---------------------------------------------------------------------------
struct Zero0A {
    s32 m_val;  // +0x00
    int IsZero() const;
};
DECOMP_OFFSET_ASSERT(Zero0A, m_val, 0x00);

// ---------------------------------------------------------------------------
// Sentinel probe: 32-bit field at +0x1C compares equal to zero
// (std::_Tree-style nil/head marker), eight distinct classes.
// ---------------------------------------------------------------------------
#define EXE_I_NIL1C(CLASS)                 \
    struct CLASS {                        \
        u8 m_pad00[0x1C]; /* +0x00..+0x1B */ \
        s32 m_val;        /* +0x1C */         \
        int IsNil() const;                    \
    };                                        \
    DECOMP_OFFSET_ASSERT(CLASS, m_val, 0x1C);

EXE_I_NIL1C(Nil1CA)
EXE_I_NIL1C(Nil1CB)
EXE_I_NIL1C(Nil1CC)
EXE_I_NIL1C(Nil1CD)
EXE_I_NIL1C(Nil1CE)
EXE_I_NIL1C(Nil1CF)
EXE_I_NIL1C(Nil1CG)
EXE_I_NIL1C(Nil1CH)

// ---------------------------------------------------------------------------
// Guarded decrement: if a counter at +0x1C is nonzero it is decremented and
// a pointer at +0x18 is nulled when it reaches zero. NOTE: the target uses
// `add eax,-1` for the decrement (LTCG whole-program isel trait, 136 sites
// exe-wide, see PROJECT.md 5.8); every single-TU spelling emits sub/dec, so
// these six functions stay one instruction short of an exact match.
// ---------------------------------------------------------------------------
#define EXE_I_REFDEC(CLASS)               \
    struct CLASS {                        \
        u8 m_pad00[0x18]; /* +0x00..+0x17 */ \
        s32 m_ptr;       /* +0x18 */         \
        s32 m_refs;      /* +0x1C */         \
        void Release();                      \
    };                                        \
    DECOMP_OFFSET_ASSERT(CLASS, m_ptr, 0x18);  \
    DECOMP_OFFSET_ASSERT(CLASS, m_refs, 0x1C);

EXE_I_REFDEC(RefDecA)
EXE_I_REFDEC(RefDecB)
EXE_I_REFDEC(RefDecC)
EXE_I_REFDEC(RefDecD)
EXE_I_REFDEC(RefDecE)
EXE_I_REFDEC(RefDecF)

// ---------------------------------------------------------------------------
// Row-major table element accessors.
//   At16A/At16B: base pointer at +0x00, row pitch at +0x04,
//                result = base + ((col + row * pitch) * 16).
//   At16C:       flat 16-byte-stride: this + (index << 4).
//   At12A/At12B: same two-argument shape with 12-byte elements.
// ---------------------------------------------------------------------------
struct At16A {
    u8* m_base;   // +0x00
    s32 m_pitch;   // +0x04
    u8* GetAt(int col, int row);
};
DECOMP_OFFSET_ASSERT(At16A, m_base, 0x00);
DECOMP_OFFSET_ASSERT(At16A, m_pitch, 0x04);

struct At16B {
    u8* m_base;   // +0x00
    s32 m_pitch;   // +0x04
    u8* GetAt(int col, int row);
};
DECOMP_OFFSET_ASSERT(At16B, m_base, 0x00);
DECOMP_OFFSET_ASSERT(At16B, m_pitch, 0x04);

struct At16C {
    u8* GetAt(int index);
};

struct At12A {
    u8* m_base;   // +0x00
    s32 m_pitch;   // +0x04
    u8* GetAt(int col, int row);
};
DECOMP_OFFSET_ASSERT(At12A, m_base, 0x00);
DECOMP_OFFSET_ASSERT(At12A, m_pitch, 0x04);

struct At12B {
    u8* m_base;   // +0x00
    s32 m_pitch;   // +0x04
    u8* GetAt(int col, int row);
};
DECOMP_OFFSET_ASSERT(At12B, m_base, 0x00);
DECOMP_OFFSET_ASSERT(At12B, m_pitch, 0x04);

// ---------------------------------------------------------------------------
// Single byte flag store at +0x00 (bool argument kept as 4-byte stack slot).
// ---------------------------------------------------------------------------
struct Byte0A {
    u8 m_b;  // +0x00
    void Set(bool v);
};
DECOMP_OFFSET_ASSERT(Byte0A, m_b, 0x00);

// ---------------------------------------------------------------------------
// Null-checked magic-division element counters (begin at +0x0C, end at
// +0x14): 0 when the begin pointer is null, otherwise (end - begin) / N.
// One class per element size (20 / 24 / 56 / 48).
// ---------------------------------------------------------------------------
#define EXE_I_CNT(CLASS)                  \
    struct CLASS {                        \
        u8 m_pad00[0x0C]; /* +0x00..+0x0B */ \
        s32 m_first;      /* +0x0C */         \
        u8 m_pad10[0x04]; /* +0x10..+0x13 */ \
        s32 m_last;       /* +0x14 */         \
        int GetCount() const;                 \
    };                                        \
    DECOMP_OFFSET_ASSERT(CLASS, m_first, 0x0C); \
    DECOMP_OFFSET_ASSERT(CLASS, m_last, 0x14);

EXE_I_CNT(Cnt20A)
EXE_I_CNT(Cnt24A)
EXE_I_CNT(Cnt24B)
EXE_I_CNT(Cnt56A)
EXE_I_CNT(Cnt48A)

// ---------------------------------------------------------------------------
// Mixed-size total: field at +0x24 plus the size of a 4-byte-element array
// (+0x90..+0x94) minus half the size of an 8-byte-element array
// (+0x78..+0x7C).
// ---------------------------------------------------------------------------
struct Sum29 {
    u8 m_pad00[0x24];  // +0x00..+0x23
    s32 m_base;         // +0x24
    u8 m_pad28[0x50];   // +0x28..+0x77
    s32 m_bFirst;       // +0x78
    s32 m_bLast;        // +0x7C
    u8 m_pad80[0x10];   // +0x80..+0x8F
    s32 m_aFirst;       // +0x90
    s32 m_aLast;        // +0x94
    int GetTotal() const;
};
DECOMP_OFFSET_ASSERT(Sum29, m_base, 0x24);
DECOMP_OFFSET_ASSERT(Sum29, m_bFirst, 0x78);
DECOMP_OFFSET_ASSERT(Sum29, m_bLast, 0x7C);
DECOMP_OFFSET_ASSERT(Sum29, m_aFirst, 0x90);
DECOMP_OFFSET_ASSERT(Sum29, m_aLast, 0x94);

// ---------------------------------------------------------------------------
// Three-way state getter: mode field at +0x08 (0 for 1, 1 for 2), otherwise
// a follow-through pointer at +0x24 whose target holds the value at +0x14.
// ---------------------------------------------------------------------------
struct StateInner {
    u8 m_pad00[0x14];  // +0x00..+0x13
    s32 m_val;          // +0x14
};
DECOMP_OFFSET_ASSERT(StateInner, m_val, 0x14);

struct StateGet {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_mode;         // +0x08
    u8 m_pad0c[0x18];   // +0x0C..+0x23
    StateInner* m_sub;   // +0x24
    int GetState() const;
};
DECOMP_OFFSET_ASSERT(StateGet, m_mode, 0x08);
DECOMP_OFFSET_ASSERT(StateGet, m_sub, 0x24);

// ---------------------------------------------------------------------------
// 4-float vector helpers (x87): negate-in-place from a source array, and
// add-in-place from a source array. Two byte-identical negate sites.
// ---------------------------------------------------------------------------
struct Vec4A {
    float m[4];  // +0x00..+0x0F
    void NegateFrom(const float* src);
};
DECOMP_SIZE_ASSERT(Vec4A, 0x10);

struct Vec4B {
    float m[4];
    void NegateFrom(const float* src);
};
DECOMP_SIZE_ASSERT(Vec4B, 0x10);

struct Vec4C {
    float m[4];
    void AddFrom(const float* src);
};
DECOMP_SIZE_ASSERT(Vec4C, 0x10);

// ---------------------------------------------------------------------------
// Intrusive doubly-linked list nodes (identical layout to exe_e's Node11):
// secondary link at +0x00, prev at +0x04, next at +0x08, sentinel flag at
// +0x11; the owner exposes the list root at +0x18. SpliceAlt re-links via
// the secondary ring, SpliceNext via the primary ring.
// ---------------------------------------------------------------------------
struct OwnerI;

struct NodeI {
    NodeI* m_alt;     // +0x00
    NodeI* m_prev;    // +0x04
    NodeI* m_next;    // +0x08
    u8 m_pad0C[0x05]; // +0x0C..+0x10
    u8 m_isnil;       // +0x11 (sentinel node flag)
    void SpliceAlt(OwnerI* owner);
    void SpliceNext(OwnerI* owner);
};
DECOMP_OFFSET_ASSERT(NodeI, m_alt, 0x00);
DECOMP_OFFSET_ASSERT(NodeI, m_prev, 0x04);
DECOMP_OFFSET_ASSERT(NodeI, m_next, 0x08);
DECOMP_OFFSET_ASSERT(NodeI, m_isnil, 0x11);

struct OwnerI {
    u8 m_pad00[0x18]; // +0x00..+0x17
    NodeI* m_root;     // +0x18
};
DECOMP_OFFSET_ASSERT(OwnerI, m_root, 0x18);

// ---------------------------------------------------------------------------
// Packed 4-bit/4-bit nibble pair in a 16-bit container: increment or
// decrement one of the two counters without disturbing the other.
// ---------------------------------------------------------------------------
struct NibA {
    u16 m_lo : 4;    // +0x00 bits 0..3
    u16 m_hi : 4;    // bits 4..7
    u16 m_rest : 8;  // bits 8..15
    void Add(bool hi);
    void Sub(bool hi);
};
DECOMP_SIZE_ASSERT(NibA, 2);

// ---------------------------------------------------------------------------
// Clamp-to-[0,1] setter that returns *this (explicit __cdecl member: the
// float argument is caller-cleaned, plain `ret`).
// ---------------------------------------------------------------------------
struct ClampA {
    float m_v;  // +0x00
    ClampA* Set(float v);
};
DECOMP_OFFSET_ASSERT(ClampA, m_v, 0x00);

// ---------------------------------------------------------------------------
// Three-field zeroing helper returning this (fields cleared +8, +4, +0).
// ---------------------------------------------------------------------------
struct Zero3 {
    s32 m0;  // +0x00
    s32 m4;  // +0x04
    s32 m8;  // +0x08
    Zero3* Clear();
};
DECOMP_OFFSET_ASSERT(Zero3, m0, 0x00);
DECOMP_OFFSET_ASSERT(Zero3, m4, 0x04);
DECOMP_OFFSET_ASSERT(Zero3, m8, 0x08);

// ---------------------------------------------------------------------------
// 48-byte global template at 0x00BED100 copied member-wise into objects.
// ---------------------------------------------------------------------------
struct Tpl48 {
    s32 m_d[12];  // 0x30 bytes
};
DECOMP_SIZE_ASSERT(Tpl48, 0x30);

struct Copy48 {
    Tpl48 m_t;  // +0x00..+0x2F
    void Set();
};
DECOMP_SIZE_ASSERT(Copy48, 0x30);

struct Copy64 {
    Tpl48 m_t;     // +0x00..+0x2F
    float m_z30;   // +0x30
    float m_z34;   // +0x34
    float m_z38;   // +0x38
    float m_z3c;   // +0x3C
    void Init();
};
DECOMP_OFFSET_ASSERT(Copy64, m_z30, 0x30);
DECOMP_OFFSET_ASSERT(Copy64, m_z34, 0x34);
DECOMP_OFFSET_ASSERT(Copy64, m_z38, 0x38);
DECOMP_OFFSET_ASSERT(Copy64, m_z3c, 0x3C);
DECOMP_SIZE_ASSERT(Copy64, 0x40);

// ---------------------------------------------------------------------------
// Scalar deleting destructor shape: call the complete-object destructor
// (stdcall, callee-clean), then free the storage when bit 0 of the flags
// argument is set; returns this.
// ---------------------------------------------------------------------------
struct DelDtorA {
    void* Delete(unsigned flags);
};

// Same deleting-destructor shape at ten more sites (all 31-byte bodies whose
// complete-object destructor is called with the object pushed on the stack).
#define EXE_I_DELDTOR(CLASS) \
    struct CLASS {           \
        void* Delete(unsigned flags); \
    };

EXE_I_DELDTOR(DelDtorB)
EXE_I_DELDTOR(DelDtorC)
EXE_I_DELDTOR(DelDtorD)
EXE_I_DELDTOR(DelDtorE)
EXE_I_DELDTOR(DelDtorF)
EXE_I_DELDTOR(DelDtorG)
EXE_I_DELDTOR(DelDtorH)
EXE_I_DELDTOR(DelDtorI)
EXE_I_DELDTOR(DelDtorJ)
EXE_I_DELDTOR(DelDtorK)

// Deleting-destructor shape whose complete-object destructor is a thiscall
// (no argument pushed) and whose flags argument lives at [esp+8] after the
// ESI save.
struct DelDtorL {
    void BaseDtor();
    void* Delete(unsigned flags);
};

// Deleting-destructor shape that first re-stores the object's vtable pointer
// (constant .rdata address) and has no base destructor call; the flags test is
// hoisted above the ESI save.
struct DelVtA {
    void* m_vt;  // +0x00
    void* Delete(unsigned flags);
};
DECOMP_OFFSET_ASSERT(DelVtA, m_vt, 0x00);

struct DelVtB {
    void* m_vt;  // +0x00
    void* Delete(unsigned flags);
};
DECOMP_OFFSET_ASSERT(DelVtB, m_vt, 0x00);

// Same shape plus a call to a tiny getter returning the address of a global
// that is cleared to zero right after the vtable restore.
struct DelVtC {
    void* m_vt;  // +0x00
    void* Delete(unsigned flags);
};
DECOMP_OFFSET_ASSERT(DelVtC, m_vt, 0x00);

struct DelVtD {
    void* m_vt;  // +0x00
    void* Delete(unsigned flags);
};
DECOMP_OFFSET_ASSERT(DelVtD, m_vt, 0x00);

// Two-stage destructor-like member: a thiscall base destructor followed by a
// thiscall method taking the one stack argument (ret 4, ESI preserved across
// both calls).
struct Base1 {
    void Dtor1();
};

struct Base2 {
    void Method(int arg);
};

struct TwoCallA {
    void Foo(int arg);
};

} // namespace exe_i
