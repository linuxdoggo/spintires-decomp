#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x005e0000..0x005fffff leaf helpers (unit exe/exe_p).
//
// As in the other exe ranges, a large part of this range consists of whole-
// program-optimized (/GL + /LTCG) block copy/compare helpers taking their
// inputs in custom registers (ecx/edx/eax read before any write). Those are
// NOT annotated here; see the "LTCG custom-register blockers" note at the end
// of exe_p.cpp for per-function evidence. Everything below uses a standard
// ABI.
//
// Many shapes repeat at several VAs (identical bytes, /OPT:ICF duplicates or
// simply identical inline accessors of different classes). Each VA needs its
// own mangled symbol, so each duplicate gets its own struct type.
// ---------------------------------------------------------------------------

namespace exe_p {

// ---------------------------------------------------------------------------
// Stores a zero dword at +0x04: `mov dword ptr [ecx+4], 0; ret`.
// 3 copies (0x005f52f0, 0x005f5cc0, 0x005f5d80).
// ---------------------------------------------------------------------------
struct Zero4A {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;         // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(Zero4A, m_value, 0x04);

struct Zero4B {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;         // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(Zero4B, m_value, 0x04);

struct Zero4C {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;         // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(Zero4C, m_value, 0x04);

// ---------------------------------------------------------------------------
// Field-24 getter of an object passed by pointer (__cdecl):
// `mov eax,[esp+4]; mov eax,[eax+0x24]; ret`.
// ---------------------------------------------------------------------------
struct Field24 {
    u8 m_pad00[0x24];   // +0x00..+0x23
    s32 m_value;        // +0x24
};
DECOMP_OFFSET_ASSERT(Field24, m_value, 0x24);

// ---------------------------------------------------------------------------
// Constructors that return `this` in eax:
//   `mov eax,ecx; mov dword ptr [eax], 0     ; ret`  (0x005f4490)
//   `mov eax,ecx; mov dword ptr [eax], <.rodata>; ret` (0x005f44d0)
// ---------------------------------------------------------------------------
struct CtorZero {
    s32 m_p0;   // +0x00
    CtorZero();
};
DECOMP_OFFSET_ASSERT(CtorZero, m_p0, 0x00);

struct CtorVtbl {
    s32 m_p0;   // +0x00 (vtable pointer)
    CtorVtbl();
};
DECOMP_OFFSET_ASSERT(CtorVtbl, m_p0, 0x00);

// ---------------------------------------------------------------------------
// Bit-mask getter of a flags dword at +0x08: `mov eax,[ecx+8]; and eax,0x3fffffff; ret`.
// 3 copies (0x005f4980, 0x005f5110, 0x005f5360).
// ---------------------------------------------------------------------------
struct Mask30A {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u32 m_flags;        // +0x08
    int GetFlags() const;
};
DECOMP_OFFSET_ASSERT(Mask30A, m_flags, 0x08);

struct Mask30B {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u32 m_flags;        // +0x08
    int GetFlags() const;
};
DECOMP_OFFSET_ASSERT(Mask30B, m_flags, 0x08);

struct Mask30C {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u32 m_flags;        // +0x08
    int GetFlags() const;
};
DECOMP_OFFSET_ASSERT(Mask30C, m_flags, 0x08);

// ---------------------------------------------------------------------------
// Null test on a pointer at +0x18:
// `xor eax,eax; cmp [ecx+0x18],eax; sete al; ret`.
// ---------------------------------------------------------------------------
struct Null18 {
    u8 m_pad00[0x18];   // +0x00..+0x17
    s32 m_ptr;          // +0x18
    int IsNull();
};
DECOMP_OFFSET_ASSERT(Null18, m_ptr, 0x18);

// ---------------------------------------------------------------------------
// Two-field clear: `xor eax,eax; mov [ecx+0x10],eax; mov [ecx+4],eax; ret`.
// ---------------------------------------------------------------------------
struct Clear2 {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_04;           // +0x04
    u8 m_pad08[0x08];   // +0x08..+0x0f
    s32 m_10;           // +0x10
    void Clear();
};
DECOMP_OFFSET_ASSERT(Clear2, m_04, 0x04);
DECOMP_OFFSET_ASSERT(Clear2, m_10, 0x10);

// ---------------------------------------------------------------------------
// Single-field setters taking one stack argument (__thiscall, callee-clean
// `ret 4`): `mov eax,[esp+4]; mov [ecx+<off>],eax; ret 4`.
// ---------------------------------------------------------------------------
struct Set20 {
    u8 m_pad00[0x20];   // +0x00..+0x1f
    s32 m_value;        // +0x20
    void Set(int v);
};
DECOMP_OFFSET_ASSERT(Set20, m_value, 0x20);

struct Set28 {
    u8 m_pad00[0x28];   // +0x00..+0x27
    s32 m_value;        // +0x28
    void Set(int v);
};
DECOMP_OFFSET_ASSERT(Set28, m_value, 0x28);

// ---------------------------------------------------------------------------
// Pointer to the last element of a (data, count) array:
// `mov eax,[ecx+4]; mov ecx,[ecx]; lea eax,-4(ecx,eax,4); ret`.
// ---------------------------------------------------------------------------
struct Last4 {
    s32* m_data;    // +0x00
    s32 m_count;    // +0x04
    s32* GetLast();
};
DECOMP_OFFSET_ASSERT(Last4, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Last4, m_count, 0x04);

// ---------------------------------------------------------------------------
// In-place subtraction of a stack argument from the dword at +0x04:
// `mov eax,[esp+4]; sub [ecx+4],eax; ret 4`. 2 copies.
// ---------------------------------------------------------------------------
struct Sub4A {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;        // +0x04
    void Sub(int v);
};
DECOMP_OFFSET_ASSERT(Sub4A, m_value, 0x04);

struct Sub4B {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;        // +0x04
    void Sub(int v);
};
DECOMP_OFFSET_ASSERT(Sub4B, m_value, 0x04);

// ---------------------------------------------------------------------------
// int -> float store: `mov eax,[esp+4]; fild dword ptr [eax];
// fstp dword ptr [ecx]; ret 4`.
// ---------------------------------------------------------------------------
struct IntToFloat {
    float m_value;      // +0x00
    void Set(const s32* src);
};
DECOMP_OFFSET_ASSERT(IntToFloat, m_value, 0x00);

// ---------------------------------------------------------------------------
// Indexed dword getter on an array at +0x24:
// `mov eax,[esp+4]; mov eax,[ecx+eax*4+0x24]; ret 4`.
// ---------------------------------------------------------------------------
struct Arr24 {
    u8 m_pad00[0x24];   // +0x00..+0x23
    s32 m_items[1];     // +0x24
    int Get(int index);
};
DECOMP_OFFSET_ASSERT(Arr24, m_items, 0x24);

// ---------------------------------------------------------------------------
// Constructors taking one int and returning `this` in eax:
// `mov eax,ecx; mov ecx,[esp+4]; mov [eax],ecx; ret 4`. 2 copies.
// ---------------------------------------------------------------------------
struct CtorIntA {
    s32 m_p0;   // +0x00
    CtorIntA(int v);
};
DECOMP_OFFSET_ASSERT(CtorIntA, m_p0, 0x00);

struct CtorIntB {
    s32 m_p0;   // +0x00
    CtorIntB(int v);
};
DECOMP_OFFSET_ASSERT(CtorIntB, m_p0, 0x00);

// ---------------------------------------------------------------------------
// Pointer + index accessors: `mov eax,(base); ...; add (base), eax; ret N`.
// ---------------------------------------------------------------------------
struct Ptr4A {
    s32* m_data;    // +0x00
    s32* Get(int index);
};
DECOMP_OFFSET_ASSERT(Ptr4A, m_data, 0x00);

struct Elem64 {
    u8 m_bytes[0x40];
};

struct Ptr64 {
    Elem64* m_data;   // +0x00
    Elem64* Get(int index);
};
DECOMP_OFFSET_ASSERT(Ptr64, m_data, 0x00);

struct Elem48 {
    u8 m_bytes[0x30];
};

struct Ptr48A {
    Elem48* m_data;   // +0x00
    Elem48* Get(int index);
};
DECOMP_OFFSET_ASSERT(Ptr48A, m_data, 0x00);

struct Ptr48B {
    Elem48* m_data;   // +0x00
    Elem48* Get(int index, int unused);
};
DECOMP_OFFSET_ASSERT(Ptr48B, m_data, 0x00);

struct Ptr48C {
    Elem48* m_data;   // +0x00
    Elem48* Get(int index);
};
DECOMP_OFFSET_ASSERT(Ptr48C, m_data, 0x00);

// ---------------------------------------------------------------------------
// Three-dword zeroing constructor:
// `mov eax,ecx; xor ecx,ecx; mov [eax],ecx; mov [eax+4],ecx; mov [eax+8],ecx; ret`.
// 2 copies.
// ---------------------------------------------------------------------------
struct TriZeroA {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    s32 m_c;    // +0x08
    TriZeroA();
};
DECOMP_OFFSET_ASSERT(TriZeroA, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriZeroA, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriZeroA, m_c, 0x08);

struct TriZeroB {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    s32 m_c;    // +0x08
    TriZeroB();
};
DECOMP_OFFSET_ASSERT(TriZeroB, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TriZeroB, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TriZeroB, m_c, 0x08);

// ---------------------------------------------------------------------------
// Constructor broadcasting one int into two fields:
// `mov eax,ecx; mov ecx,[esp+4]; mov [eax],ecx; mov [eax+4],ecx; ret 4`.
// ---------------------------------------------------------------------------
struct Broadcast2 {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    Broadcast2(int v);
};
DECOMP_OFFSET_ASSERT(Broadcast2, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Broadcast2, m_b, 0x04);

// ---------------------------------------------------------------------------
// Indexed store into an array at +0x24:
// `mov eax,[esp+8]; mov edx,[esp+4]; mov [ecx+edx*4+0x24],eax; ret 8`.
// ---------------------------------------------------------------------------
struct Arr24Set {
    u8 m_pad00[0x24];   // +0x00..+0x23
    s32 m_items[1];     // +0x24
    void Set(int index, int value);
};
DECOMP_OFFSET_ASSERT(Arr24Set, m_items, 0x24);

// ---------------------------------------------------------------------------
// Pop-back on a (data, count) array:
// `mov eax,[ecx+4]; lea edx,[eax-1]; mov [ecx+4],edx; mov ecx,[ecx];
//  lea eax,-4(ecx,eax,4); ret`.
// ---------------------------------------------------------------------------
struct Pop4 {
    s32* m_data;    // +0x00
    s32 m_count;    // +0x04
    s32* Pop();
};
DECOMP_OFFSET_ASSERT(Pop4, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Pop4, m_count, 0x04);

// ---------------------------------------------------------------------------
// Field-0x34 getter through a pointer argument (__stdcall, `ret 8`):
// `mov eax,[esp+4]; mov ecx,[eax+0x34]; mov edx,[esp+8]; mov [edx],ecx; ret 8`.
// ---------------------------------------------------------------------------
struct Field34 {
    u8 m_pad00[0x34];   // +0x00..+0x33
    s32 m_value;        // +0x34
};
DECOMP_OFFSET_ASSERT(Field34, m_value, 0x34);

// ---------------------------------------------------------------------------
// Float array element load: `mov eax,[esp+8]; flds (ecx,eax,4);
// mov eax,[esp+4]; fstps (eax); ret 8` (array base in ecx, two stack args).
// ---------------------------------------------------------------------------
struct FloatArr {
    float m_items[1];   // +0x00
    float* Get(float* out, int index);
};
DECOMP_OFFSET_ASSERT(FloatArr, m_items, 0x00);

// ---------------------------------------------------------------------------
// `*(s32*)this = *a & *b;` (__thiscall, `ret 8`):
// `mov eax,[esp+4]; mov edx,[eax]; mov eax,[esp+8]; and edx,[eax]; mov [ecx],edx; ret 8`.
// ---------------------------------------------------------------------------
struct AndStore {
    s32 m_value;   // +0x00
    void And(s32* a, s32* b);
};
DECOMP_OFFSET_ASSERT(AndStore, m_value, 0x00);

// ---------------------------------------------------------------------------
// Constructor storing 4 into four dwords:
// `mov eax,4; mov [ecx],eax; mov [ecx+4],eax; mov [ecx+8],eax; mov [ecx+0xc],eax; ret`.
// ---------------------------------------------------------------------------
struct Quad4 {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    s32 m_c;    // +0x08
    s32 m_d;    // +0x0c
    void Set4();
};
DECOMP_OFFSET_ASSERT(Quad4, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Quad4, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Quad4, m_c, 0x08);
DECOMP_OFFSET_ASSERT(Quad4, m_d, 0x0c);

// ---------------------------------------------------------------------------
// Inequality probe of a dword at +0x0c against +0x00, result written to a
// caller-provided byte:
// `mov eax,[ecx+0xc]; cmp eax,[ecx]; mov eax,[esp+4]; setne cl; mov [eax],cl; ret 4`.
// ---------------------------------------------------------------------------
struct NeqBool {
    s32 m_a;           // +0x00
    u8 m_pad04[0x08];  // +0x04..+0x0b
    s32 m_c;           // +0x0c
    bool* Probe(bool* out);
};
DECOMP_OFFSET_ASSERT(NeqBool, m_a, 0x00);
DECOMP_OFFSET_ASSERT(NeqBool, m_c, 0x0c);

// ---------------------------------------------------------------------------
// Counted block: block pointer at +0x00, element count at +0x04; elements
// live at +0x14 of the pointed-to block header. The probe reports whether
// the first 4-byte-aligned payload word of element [count] is zero.
// ---------------------------------------------------------------------------
struct Block14 {
    u8 m_pad00[0x14];   // +0x00..+0x13
    s32 m_items[1];     // +0x14
    u8 m_pad18[0x20];   // +0x18..+0x37
    s32 m_f38;          // +0x38
};
DECOMP_OFFSET_ASSERT(Block14, m_items, 0x14);
DECOMP_OFFSET_ASSERT(Block14, m_f38, 0x38);

struct Counted {
    Block14* m_block;   // +0x00
    s32 m_count;        // +0x04
    int IsWordEmpty();
};
DECOMP_OFFSET_ASSERT(Counted, m_block, 0x00);
DECOMP_OFFSET_ASSERT(Counted, m_count, 0x04);

// ---------------------------------------------------------------------------
// Linear congruential step on a seed at +0x04:
// `m_seed = m_seed * 0x19660d + 0x3c6ef35f;`.
// ---------------------------------------------------------------------------
struct Lcg {
    s32 m_pad00;    // +0x00
    u32 m_seed;     // +0x04
    void Next();
};
DECOMP_OFFSET_ASSERT(Lcg, m_seed, 0x04);

// ---------------------------------------------------------------------------
// Constructor (int, float) returning `this`:
// `flds [esp+8]; mov eax,ecx; mov ecx,[esp+4]; fstps [eax+4]; mov [eax],ecx; ret 8`.
// ---------------------------------------------------------------------------
struct CtorIF {
    s32 m_i;    // +0x00
    float m_f;  // +0x04
    CtorIF(int i, float f);
};
DECOMP_OFFSET_ASSERT(CtorIF, m_i, 0x00);
DECOMP_OFFSET_ASSERT(CtorIF, m_f, 0x04);

// ---------------------------------------------------------------------------
// Constructor (float*) with a vtable-pointer store and a float copy:
// `mov eax,ecx; mov ecx,[esp+4]; mov [eax],<.rdata>; flds [ecx]; fstps [eax+4]; ret 4`.
// ---------------------------------------------------------------------------
struct CtorVf {
    s32 m_vtbl;  // +0x00
    float m_f;   // +0x04
    CtorVf(const float* src);
};
DECOMP_OFFSET_ASSERT(CtorVf, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(CtorVf, m_f, 0x04);

// ---------------------------------------------------------------------------
// Constructor zeroing two dwords and setting the third to 0x80000000:
// `mov eax,ecx; mov [eax],0; mov [eax+4],0; mov [eax+8],0x80000000; ret`.
// 6 copies.
// ---------------------------------------------------------------------------
struct RangeInitA {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    s32 m_c;    // +0x08
    RangeInitA();
};
DECOMP_OFFSET_ASSERT(RangeInitA, m_a, 0x00);
DECOMP_OFFSET_ASSERT(RangeInitA, m_b, 0x04);
DECOMP_OFFSET_ASSERT(RangeInitA, m_c, 0x08);

struct RangeInitB {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    s32 m_c;    // +0x08
    RangeInitB();
};
DECOMP_OFFSET_ASSERT(RangeInitB, m_a, 0x00);
DECOMP_OFFSET_ASSERT(RangeInitB, m_b, 0x04);
DECOMP_OFFSET_ASSERT(RangeInitB, m_c, 0x08);

struct RangeInitC {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    s32 m_c;    // +0x08
    RangeInitC();
};
DECOMP_OFFSET_ASSERT(RangeInitC, m_a, 0x00);
DECOMP_OFFSET_ASSERT(RangeInitC, m_b, 0x04);
DECOMP_OFFSET_ASSERT(RangeInitC, m_c, 0x08);

struct RangeInitD {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    s32 m_c;    // +0x08
    RangeInitD();
};
DECOMP_OFFSET_ASSERT(RangeInitD, m_a, 0x00);
DECOMP_OFFSET_ASSERT(RangeInitD, m_b, 0x04);
DECOMP_OFFSET_ASSERT(RangeInitD, m_c, 0x08);

struct RangeInitE {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    s32 m_c;    // +0x08
    RangeInitE();
};
DECOMP_OFFSET_ASSERT(RangeInitE, m_a, 0x00);
DECOMP_OFFSET_ASSERT(RangeInitE, m_b, 0x04);
DECOMP_OFFSET_ASSERT(RangeInitE, m_c, 0x08);

struct RangeInitF {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    s32 m_c;    // +0x08
    RangeInitF();
};
DECOMP_OFFSET_ASSERT(RangeInitF, m_a, 0x00);
DECOMP_OFFSET_ASSERT(RangeInitF, m_b, 0x04);
DECOMP_OFFSET_ASSERT(RangeInitF, m_c, 0x08);

// ---------------------------------------------------------------------------
// Small-buffer container constructor (SSO-like): data pointer at +0x00 points
// at the inline buffer at +0x0c, length at +0x04, capacity word at +0x08:
// `mov edx,[esp+4]; mov eax,ecx; lea ecx,[eax+0xc]; mov [eax],ecx;
//  mov [eax+4],edx; mov [eax+8],0x80000020; ret 4`. 2 copies.
// ---------------------------------------------------------------------------
struct SsoA {
    u8* m_data;     // +0x00
    s32 m_len;      // +0x04
    u32 m_cap;      // +0x08
    u8 m_buf[1];    // +0x0c
    SsoA(int len);
};
DECOMP_OFFSET_ASSERT(SsoA, m_data, 0x00);
DECOMP_OFFSET_ASSERT(SsoA, m_len, 0x04);
DECOMP_OFFSET_ASSERT(SsoA, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(SsoA, m_buf, 0x0c);

struct SsoB {
    u8* m_data;     // +0x00
    s32 m_len;      // +0x04
    u32 m_cap;      // +0x08
    u8 m_buf[1];    // +0x0c
    SsoB(int len);
};
DECOMP_OFFSET_ASSERT(SsoB, m_data, 0x00);
DECOMP_OFFSET_ASSERT(SsoB, m_len, 0x04);
DECOMP_OFFSET_ASSERT(SsoB, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(SsoB, m_buf, 0x0c);

// ---------------------------------------------------------------------------
// Remove-at-index on a (data, count) array: decrement the count, then move the
// last element into the hole unless the removed element was the last:
// `decl [ecx+4]; mov eax,[ecx+4]; mov edx,[esp+4]; cmp eax,edx; je end;
//  mov ecx,[ecx]; mov eax,[ecx+eax*4]; mov [ecx+edx*4],eax; end: ret 4`.
// ---------------------------------------------------------------------------
struct VecRemove {
    s32* m_data;    // +0x00
    s32 m_count;    // +0x04
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(VecRemove, m_data, 0x00);
DECOMP_OFFSET_ASSERT(VecRemove, m_count, 0x04);

// ---------------------------------------------------------------------------
// Block header with a word array at +0x14 and a dword at +0x38 (see Block14).
// Comparison of the masked element word's +0x38 field against the block's:
// `eax=[ecx]; ecx=[ecx+4]; edx=[eax+ecx*4+0x14]; eax=[eax+0x38];
//  edx&=~3; ecx=0; cmp [edx+0x38],eax; sete cl; al=cl; ret`.
// ---------------------------------------------------------------------------
struct Counted2 {
    Block14* m_block;   // +0x00
    s32 m_count;        // +0x04
    bool Check();
};
DECOMP_OFFSET_ASSERT(Counted2, m_block, 0x00);
DECOMP_OFFSET_ASSERT(Counted2, m_count, 0x04);

// ---------------------------------------------------------------------------
// Split of the element word at [count] into (pointer & ~3, low 2 bits),
// written to a caller-provided pair (pointer first, flags second):
// `ecx=<word>; eax=out; edx=ecx&3; ecx&=~3; [eax+4]=edx; [eax]=ecx; ret 4`.
// ---------------------------------------------------------------------------
struct SplitRef {
    s32 m_ptr;      // +0x00
    s32 m_flags;    // +0x04
};
DECOMP_OFFSET_ASSERT(SplitRef, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(SplitRef, m_flags, 0x04);

struct Counted3 {
    Block14* m_block;   // +0x00
    s32 m_count;        // +0x04
    SplitRef* GetRef(SplitRef* out);
};
DECOMP_OFFSET_ASSERT(Counted3, m_block, 0x00);
DECOMP_OFFSET_ASSERT(Counted3, m_count, 0x04);

// ---------------------------------------------------------------------------
// Broadcast of the float at +0x0c of the argument to four floats:
// `flds [eax+0xc]; fstps [esp+4]; flds [esp+4]; fsts [ecx]; fsts [ecx+4];
//  fsts [ecx+8]; fstps [ecx+0xc]; ret 4`.
// ---------------------------------------------------------------------------
struct SrcF {
    u8 m_pad00[0x0c];   // +0x00..+0x0b
    float m_value;      // +0x0c
};
DECOMP_OFFSET_ASSERT(SrcF, m_value, 0x0c);

struct Broadcast4 {
    float m_f0;     // +0x00
    float m_f4;     // +0x04
    float m_f8;     // +0x08
    float m_fc;     // +0x0c
    void SetFrom(const SrcF* src);
};
DECOMP_OFFSET_ASSERT(Broadcast4, m_f0, 0x00);
DECOMP_OFFSET_ASSERT(Broadcast4, m_f4, 0x04);
DECOMP_OFFSET_ASSERT(Broadcast4, m_f8, 0x08);
DECOMP_OFFSET_ASSERT(Broadcast4, m_fc, 0x0c);

// ---------------------------------------------------------------------------
// Element of a 48-byte array with a dword at +0x28, and an equality probe
// against a caller value:
// `eax=[esp+4]; ecx=[ecx]; eax=eax*3; shl 4; eax=[eax+ecx+0x28]; edx=0;
//  cmp [esp+8],eax; sete dl; return edx; ret 8`.
// ---------------------------------------------------------------------------
struct Elem48F {
    u8 m_pad00[0x28];   // +0x00..+0x27
    s32 m_f28;          // +0x28
    u8 m_tail2c[0x04];  // +0x2c..+0x2f (stride is 0x30)
};
DECOMP_OFFSET_ASSERT(Elem48F, m_f28, 0x28);

struct Arr48Eq {
    Elem48F* m_data;    // +0x00
    int Equals(int index, int value);
};
DECOMP_OFFSET_ASSERT(Arr48Eq, m_data, 0x00);

// ---------------------------------------------------------------------------
// Accumulated x87 sum: ((f0 + double-const) + f4) + f8, stored to *out:
// `flds [ecx]; faddl <double>; fstps [esp]; flds [esp]; fadds [ecx+4];
//  fstps [esp]; flds [esp]; fadds [ecx+8]; fstps [eax]; ret 4`.
// ---------------------------------------------------------------------------
struct Accum3 {
    float m_f0;     // +0x00
    float m_f4;     // +0x04
    float m_f8;     // +0x08
    void Compute(float* out);
};
DECOMP_OFFSET_ASSERT(Accum3, m_f0, 0x00);
DECOMP_OFFSET_ASSERT(Accum3, m_f4, 0x04);
DECOMP_OFFSET_ASSERT(Accum3, m_f8, 0x08);

// ---------------------------------------------------------------------------
// Large-object constructor: vtable at +0x00, 16-bit 1 at +0x06, zeros at
// +0x08, +0x0c, +0x10, +0x18, +0x1c, +0x20 (+0x14 is left untouched).
// ---------------------------------------------------------------------------
struct BigCtor {
    s32 m_vtbl;     // +0x00
    u16 m_04;       // +0x04
    u16 m_06;       // +0x06
    s32 m_08;       // +0x08
    s32 m_0c;       // +0x0c
    s32 m_10;       // +0x10
    s32 m_14;       // +0x14
    s32 m_18;       // +0x18
    s32 m_1c;       // +0x1c
    s32 m_20;       // +0x20
    BigCtor();
};
DECOMP_OFFSET_ASSERT(BigCtor, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(BigCtor, m_06, 0x06);
DECOMP_OFFSET_ASSERT(BigCtor, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(BigCtor, m_20, 0x20);

// ---------------------------------------------------------------------------
// 16-byte, 16-byte-aligned value returned by copy from a source pointer. The
// alignment makes the callee align its frame (`and esp,-16`) for the return
// temporary; the hidden return-slot pointer arrives as arg0.
// ---------------------------------------------------------------------------
struct __declspec(align(16)) A4 {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    s32 m_c;    // +0x08
    s32 m_d;    // +0x0c
};
DECOMP_OFFSET_ASSERT(A4, m_d, 0x0c);

// ---------------------------------------------------------------------------
// Twelve-float zero fill keeping 0.0 on the x87 stack:
// `fldz; mov eax,ecx; fsts [eax]; ... fsts [eax+0x28]; fstps [eax+0x2c]; ret`.
// ---------------------------------------------------------------------------
struct Float12 {
    float m_f[12];  // +0x00..+0x2c
    Float12* Zero();
};
DECOMP_OFFSET_ASSERT(Float12, m_f, 0x00);

// ---------------------------------------------------------------------------
// Two-dword constructor returning `this`, args (a, b):
// `mov edx,[esp+8]; mov eax,ecx; mov ecx,[esp+4]; mov [eax],ecx; mov [eax+4],edx; ret 8`.
// ---------------------------------------------------------------------------
struct Ctor2A {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    Ctor2A(int a, int b);
};
DECOMP_OFFSET_ASSERT(Ctor2A, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Ctor2A, m_b, 0x04);

// ---------------------------------------------------------------------------
// Constructor storing the argument at +0x00 and 1 at +0x04:
// `mov eax,ecx; mov ecx,[esp+4]; mov [eax],ecx; mov [eax+4],1; ret 4`.
// ---------------------------------------------------------------------------
struct CtorOne {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    CtorOne(int a);
};
DECOMP_OFFSET_ASSERT(CtorOne, m_a, 0x00);
DECOMP_OFFSET_ASSERT(CtorOne, m_b, 0x04);

// ---------------------------------------------------------------------------
// Index of a byte offset in a 48-byte-stride table:
// `edx = arg - m_base; magic /48; ret 4`.
// ---------------------------------------------------------------------------
struct Index48 {
    s32 m_base;     // +0x00
    int IndexOf(int offset);
};
DECOMP_OFFSET_ASSERT(Index48, m_base, 0x00);

// ---------------------------------------------------------------------------
// Constructor splitting a tagged word into (pointer, flags) at (+0x00, +0x04):
// `mov eax,ecx; mov ecx,[esp+4]; mov edx,ecx; and edx,3; and ecx,-4;
//  mov [eax+4],edx; mov [eax],ecx; ret 4`.
// ---------------------------------------------------------------------------
struct CtorTag {
    s32 m_ptr;      // +0x00
    s32 m_flags;    // +0x04
    CtorTag(int word);
};
DECOMP_OFFSET_ASSERT(CtorTag, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(CtorTag, m_flags, 0x04);

// ---------------------------------------------------------------------------
// Clears the element slot at [count] and, when the element word carries a
// pointer part, the sub-slot it references:
// `eax=[ecx+4]; edx=[ecx]; eax=[edx+eax*4+0x14]; test eax,~3; je L;
//  edx=eax&3; eax&=~3; mov [eax+edx*4+0x14],0; L: eax=[ecx+4]; ecx=[ecx];
//  mov [ecx+eax*4+0x14],0; ret`.
// ---------------------------------------------------------------------------
struct ClearSlot {
    Block14* m_block;   // +0x00
    s32 m_count;        // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(ClearSlot, m_block, 0x00);
DECOMP_OFFSET_ASSERT(ClearSlot, m_count, 0x04);

// ---------------------------------------------------------------------------
// Writes (pointer & ~3, 2-bit kind decoded from the low bits) into a pair:
// `word = items[count]; out->ptr = word & ~3;
//  out->kind = (9 >> ((word & 3) * 2)) & 3; ret 4`.
// ---------------------------------------------------------------------------
struct Info2 {
    s32 m_ptr;      // +0x00
    s32 m_kind;     // +0x04
};
DECOMP_OFFSET_ASSERT(Info2, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(Info2, m_kind, 0x04);

struct GetInfoA {
    Block14* m_block;   // +0x00
    s32 m_count;        // +0x04
    Info2* Get(Info2* out);
};
DECOMP_OFFSET_ASSERT(GetInfoA, m_block, 0x00);
DECOMP_OFFSET_ASSERT(GetInfoA, m_count, 0x04);

// ---------------------------------------------------------------------------
// Same pair write but the element index is decoded from the count:
// `idx = (0x12 >> (count * 2)) & 3; word = items[idx]; ...
//  out->ptr = word & ~3; out->flags = word & 3; return out; ret 4`.
// ---------------------------------------------------------------------------
struct GetInfoB {
    Block14* m_block;   // +0x00
    s32 m_count;        // +0x04
    Info2* Get(Info2* out);
};
DECOMP_OFFSET_ASSERT(GetInfoB, m_block, 0x00);
DECOMP_OFFSET_ASSERT(GetInfoB, m_count, 0x04);

// ---------------------------------------------------------------------------
// LCG step returning a float in [0,1): seed = seed * 0x19660d + 0x3c6ef35f,
// then (float)(unsigned)seed * <double scale>:
// `push ecx; eax=[ecx+4]; imul eax,0x19660d; add eax,0x3c6ef35f;
//  [esp]=eax; [ecx+4]=eax; fild [esp]; test eax,eax; jge L; fadds <2^32>;
//  L: fmul <double>; fstps [esp]; flds [esp]; pop ecx; ret`.
// ---------------------------------------------------------------------------
struct LcgF {
    s32 m_pad00;    // +0x00
    u32 m_seed;     // +0x04
    float Next();
    void Rand4(float* out);
};
DECOMP_OFFSET_ASSERT(LcgF, m_seed, 0x04);

// Two more RangeInit copies.
struct RangeInitG {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    s32 m_c;    // +0x08
    RangeInitG();
};
DECOMP_OFFSET_ASSERT(RangeInitG, m_c, 0x08);

struct RangeInitH {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    s32 m_c;    // +0x08
    RangeInitH();
};
DECOMP_OFFSET_ASSERT(RangeInitH, m_c, 0x08);

// One more RangeInit copy.
struct RangeInitI {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    s32 m_c;    // +0x08
    RangeInitI();
};
DECOMP_OFFSET_ASSERT(RangeInitI, m_c, 0x08);

// ---------------------------------------------------------------------------
// Four-dword constructor with reordered zero stores:
// `mov eax,ecx; xor ecx,ecx; mov [eax+4],ecx; mov [eax],ecx;
//  mov [eax+8],0x80000000; mov [eax+0xc],ecx; ret`. 3 copies.
// ---------------------------------------------------------------------------
struct Ctor4A {
    s32 m_0;    // +0x00
    s32 m_4;    // +0x04
    s32 m_8;    // +0x08
    s32 m_c;    // +0x0c
    Ctor4A();
};
DECOMP_OFFSET_ASSERT(Ctor4A, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Ctor4A, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Ctor4A, m_c, 0x0c);

struct Ctor4B {
    s32 m_0;    // +0x00
    s32 m_4;    // +0x04
    s32 m_8;    // +0x08
    s32 m_c;    // +0x0c
    Ctor4B();
};
DECOMP_OFFSET_ASSERT(Ctor4B, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Ctor4B, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Ctor4B, m_c, 0x0c);

struct Ctor4C {
    s32 m_0;    // +0x00
    s32 m_4;    // +0x04
    s32 m_8;    // +0x08
    s32 m_c;    // +0x0c
    Ctor4C();
};
DECOMP_OFFSET_ASSERT(Ctor4C, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Ctor4C, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Ctor4C, m_c, 0x0c);

// ---------------------------------------------------------------------------
// Seven-dword constructor: the Ctor4 shape plus zeros at +0x18, +0x10, +0x14:
// `... mov [eax+0xc],ecx; mov [eax+0x18],ecx; mov [eax+0x10],ecx;
//  mov [eax+0x14],ecx; ret`.
// ---------------------------------------------------------------------------
struct Ctor7 {
    s32 m_0;    // +0x00
    s32 m_4;    // +0x04
    s32 m_8;    // +0x08
    s32 m_c;    // +0x0c
    s32 m_10;   // +0x10
    s32 m_14;   // +0x14
    s32 m_18;   // +0x18
    Ctor7();
};
DECOMP_OFFSET_ASSERT(Ctor7, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Ctor7, m_14, 0x14);
DECOMP_OFFSET_ASSERT(Ctor7, m_18, 0x18);

// ---------------------------------------------------------------------------
// Constructor (a, b) with a fixed 0x80000000 at +0x08:
// `edx=[esp+8]; eax=ecx; ecx=[esp+4]; mov [eax],0; mov [eax+4],0;
//  mov [eax+8],0x80000000; mov [eax+0xc],ecx; mov [eax+0x10],edx; ret 8`.
// ---------------------------------------------------------------------------
struct CtorPair {
    s32 m_0;    // +0x00
    s32 m_4;    // +0x04
    s32 m_8;    // +0x08
    s32 m_c;    // +0x0c
    s32 m_10;   // +0x10
    CtorPair(int a, int b);
};
DECOMP_OFFSET_ASSERT(CtorPair, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(CtorPair, m_10, 0x10);

// ---------------------------------------------------------------------------
// Second copy of the GetInfoA kind-decode body (9 >> ((word & 3) * 2)).
// ---------------------------------------------------------------------------
struct GetInfoC {
    Block14* m_block;   // +0x00
    s32 m_count;        // +0x04
    Info2* Get(Info2* out);
};
DECOMP_OFFSET_ASSERT(GetInfoC, m_block, 0x00);
DECOMP_OFFSET_ASSERT(GetInfoC, m_count, 0x04);

// ---------------------------------------------------------------------------
// 0x40-byte-stride item run: for each of `count` items, if the item address is
// non-null clear its first three dwords (third to 0x80000000):
// `if (count<=0) return; do { if (p) { p[0]=0; p[1]=0; p[2]=0x80000000; }
//  p += 0x10; } while (--count);`.
// ---------------------------------------------------------------------------
struct Item64 {
    s32 m_a;        // +0x00
    s32 m_b;        // +0x04
    s32 m_c;        // +0x08
    u8 m_pad0c[0x34]; // +0x0c..+0x3f
};
DECOMP_OFFSET_ASSERT(Item64, m_c, 0x08);

// ---------------------------------------------------------------------------
// 32-byte POD block (8 dwords) with whole-block assign/copy helpers.
// ---------------------------------------------------------------------------
struct Quad16 {
    s32 m_a;    // +0x00
    s32 m_b;    // +0x04
    s32 m_c;    // +0x08
    s32 m_d;    // +0x0c
};
DECOMP_OFFSET_ASSERT(Quad16, m_d, 0x0c);

struct Block32 {
    Quad16 m_lo;    // +0x00
    Quad16 m_hi;    // +0x10
    Block32(const Block32& src);
    void CopyTo(Block32* out) const;
    void CopyFrom(const Block32* src);
};
DECOMP_OFFSET_ASSERT(Block32, m_lo, 0x00);
DECOMP_OFFSET_ASSERT(Block32, m_hi, 0x10);

// ---------------------------------------------------------------------------
// Four-float source for the swizzle/splat constructors below.
// ---------------------------------------------------------------------------
struct Src4 {
    float x;    // +0x00
    float y;    // +0x04
    float z;    // +0x08
    float w;    // +0x0c
};
DECOMP_OFFSET_ASSERT(Src4, w, 0x0c);

// ---------------------------------------------------------------------------
// Splat constructors from one float reference (broadcast to four floats).
// 3 copies: source component x / y / z respectively.
// ---------------------------------------------------------------------------
struct SplatA {
    float m_a;  // +0x00
    float m_b;  // +0x04
    float m_c;  // +0x08
    float m_d;  // +0x0c
    void Set(const Src4& s);
};
DECOMP_OFFSET_ASSERT(SplatA, m_d, 0x0c);

struct SplatB {
    float m_a;  // +0x00
    float m_b;  // +0x04
    float m_c;  // +0x08
    float m_d;  // +0x0c
    void Set(const Src4& s);
};
DECOMP_OFFSET_ASSERT(SplatB, m_d, 0x0c);

struct SplatC {
    float m_a;  // +0x00
    float m_b;  // +0x04
    float m_c;  // +0x08
    float m_d;  // +0x0c
    void Set(const Src4& s);
};
DECOMP_OFFSET_ASSERT(SplatC, m_d, 0x0c);

// ---------------------------------------------------------------------------
// Swizzle copy constructors: destination field order differs from the source
// order, so the member-initialisation list permutes the four floats.
// ---------------------------------------------------------------------------
struct Swz1 {
    float m_a;  // +0x00
    float m_b;  // +0x04
    float m_c;  // +0x08
    float m_d;  // +0x0c
    void Set(const Swz1& o);
};
DECOMP_OFFSET_ASSERT(Swz1, m_d, 0x0c);

struct Swz2 {
    float m_a;  // +0x00
    float m_b;  // +0x04
    float m_c;  // +0x08
    float m_d;  // +0x0c
    void Set(const Swz2& o);
};
DECOMP_OFFSET_ASSERT(Swz2, m_d, 0x0c);

struct Swz3 {
    float m_a;  // +0x00
    float m_b;  // +0x04
    float m_c;  // +0x08
    float m_d;  // +0x0c
    void Set(const Swz3& o);
};
DECOMP_OFFSET_ASSERT(Swz3, m_d, 0x0c);

// ---------------------------------------------------------------------------
// Four-float vector and 8-float pair (two vectors).
// ---------------------------------------------------------------------------
struct F4 {
    float x;    // +0x00
    float y;    // +0x04
    float z;    // +0x08
    float w;    // +0x0c
};
DECOMP_OFFSET_ASSERT(F4, w, 0x0c);

struct F8 {
    F4 lo;  // +0x00
    F4 hi;  // +0x10
    void ScaleAdd(F4* out);
    void ScaleSub(F4* out);
};
DECOMP_OFFSET_ASSERT(F8, hi, 0x10);

// ---------------------------------------------------------------------------
// Copy-ish of a 0x38-byte object payload starting at +0x10 (8 dwords, a float
// at +0x2c, two dwords at +0x30/+0x34), then +0x30 is zeroed:
// `ecx=src; eax=dst; [eax+0x10]=[ecx+0x10]; ... [eax+0x28]=[ecx+0x28];
//  flds [ecx+0x2c]; fstps [eax+0x2c]; [eax+0x30]=[ecx+0x30];
//  [eax+0x34]=[ecx+0x34]; mov [eax+0x30],0; ret`.
// ---------------------------------------------------------------------------
struct Pay38 {
    u8 m_pad00[0x10];   // +0x00..+0x0f
    s32 m_10;           // +0x10
    s32 m_14;           // +0x14
    s32 m_18;           // +0x18
    s32 m_1c;           // +0x1c
    s32 m_20;           // +0x20
    s32 m_24;           // +0x24
    s32 m_28;           // +0x28
    float m_f2c;        // +0x2c
    s32 m_30;           // +0x30
    s32 m_34;           // +0x34
};
DECOMP_OFFSET_ASSERT(Pay38, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Pay38, m_f2c, 0x2c);
DECOMP_OFFSET_ASSERT(Pay38, m_34, 0x34);

// ---------------------------------------------------------------------------
// Wide object with a 11-dword partial copy (offset 0 plus 0x10..0x34):
// field at +0x00, hole at +0x04..+0x0f, then 10 dwords.
// ---------------------------------------------------------------------------
struct Wide14 {
    s32 m_0;    // +0x00
    s32 m_4;    // +0x04
    s32 m_8;    // +0x08
    s32 m_c;    // +0x0c
    s32 m_10;   // +0x10
    s32 m_14;   // +0x14
    s32 m_18;   // +0x18
    s32 m_1c;   // +0x1c
    s32 m_20;   // +0x20
    s32 m_24;   // +0x24
    s32 m_28;   // +0x28
    s32 m_2c;   // +0x2c
    s32 m_30;   // +0x30
    s32 m_34;   // +0x34
    Wide14* Copy(const Wide14* src);
};
DECOMP_OFFSET_ASSERT(Wide14, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Wide14, m_34, 0x34);

// ---------------------------------------------------------------------------
// 48-byte item made of three 16-byte quads.
// ---------------------------------------------------------------------------
struct Vec8 {
    Quad16 m_a; // +0x00
    Quad16 m_b; // +0x10
};
DECOMP_OFFSET_ASSERT(Vec8, m_b, 0x10);

struct Item48 {
    Vec8 m_vec; // +0x00
    Quad16 m_c; // +0x20
};
DECOMP_OFFSET_ASSERT(Item48, m_vec, 0x00);
DECOMP_OFFSET_ASSERT(Item48, m_c, 0x20);

// ---------------------------------------------------------------------------
// View filled by Holder::Get: owner at +0x00, an 8-float payload at +0x10,
// the selected item pointer at +0x30 and the index at +0x34.
// ---------------------------------------------------------------------------
struct Holder;

struct View {
    Holder* m_owner;    // +0x00
    u8 m_pad04[0x0c];   // +0x04..+0x0f
    Vec8 m_vec;         // +0x10..+0x2f
    Item48* m_item;     // +0x30
    s32 m_index;        // +0x34
};
DECOMP_OFFSET_ASSERT(View, m_vec, 0x10);
DECOMP_OFFSET_ASSERT(View, m_item, 0x30);
DECOMP_OFFSET_ASSERT(View, m_index, 0x34);

struct Holder {
    Item48* m_data;     // +0x00
    u8 m_pad04[0x14];   // +0x04..+0x17
    s32 m_index;        // +0x18
    void Get(View* out, int unused);
};
DECOMP_OFFSET_ASSERT(Holder, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Holder, m_index, 0x18);

// ---------------------------------------------------------------------------
// Second-pass compact families (0x005e0000..0x005fffff).
//
// One shape per template / struct, with a distinct type per VA where the
// target emitted identical bytes at several addresses (each VA has one owner).
// ---------------------------------------------------------------------------

// Destructor pair forwarding to two subobject cleanups (0x005e12f0).
struct DtorPairA {
    u8 m_pad00[0x08];
    u8 m_a[0x10];       // +0x08
    u8 m_b[0x10];       // +0x18
    void Destroy();
};
DECOMP_OFFSET_ASSERT(DtorPairA, m_a, 0x08);
DECOMP_OFFSET_ASSERT(DtorPairA, m_b, 0x18);

// Four-call cleanup with two vtable stores (0x005e1280).
struct DtorPairB {
    s32 m_vtbl;         // +0x00
    u8 m_pad04[0x04];
    u8 m_a[0x10];       // +0x08
    u8 m_b[0x10];       // +0x18
    void Destroy();
};
DECOMP_OFFSET_ASSERT(DtorPairB, m_a, 0x08);
DECOMP_OFFSET_ASSERT(DtorPairB, m_b, 0x18);

// 1-byte `ret` empty methods (13 distinct owners).
struct Empty01 { void Touch(); };
struct Empty02 { void Touch(); };
struct Empty03 { void Touch(); };
struct Empty04 { void Touch(); };
struct Empty05 { void Touch(); };
struct Empty06 { void Touch(); };
struct Empty07 { void Touch(); };
struct Empty08 { void Touch(); };
struct Empty09 { void Touch(); };
struct Empty10 { void Touch(); };
struct Empty11 { void Touch(); };
struct Empty12 { void Touch(); };
struct Empty13 { void Touch(); };

// 3-byte `mov eax, ecx; ret` placeholder constructors (4 owners).
struct CtorEmptyA { CtorEmptyA(); };
struct CtorEmptyB { CtorEmptyB(); };
struct CtorEmptyC { CtorEmptyC(); };
struct CtorEmptyD { CtorEmptyD(); };

// Dword getters: `mov eax, [ecx+Off]; ret`.
struct GetPtr00A {
    s32 m_value;   // +0x00
    int Get() const;
};
DECOMP_OFFSET_ASSERT(GetPtr00A, m_value, 0x00);

struct GetPtr00B {
    s32 m_value;   // +0x00
    int Get() const;
};
DECOMP_OFFSET_ASSERT(GetPtr00B, m_value, 0x00);

struct GetPtr00C {
    s32 m_value;   // +0x00
    int Get() const;
};
DECOMP_OFFSET_ASSERT(GetPtr00C, m_value, 0x00);

struct GetPtr00D {
    s32 m_value;   // +0x00
    int Get() const;
};
DECOMP_OFFSET_ASSERT(GetPtr00D, m_value, 0x00);

struct GetPtr00E {
    s32 m_value;   // +0x00
    int Get() const;
};
DECOMP_OFFSET_ASSERT(GetPtr00E, m_value, 0x00);

struct GetPtr00F {
    s32 m_value;   // +0x00
    int Get() const;
};
DECOMP_OFFSET_ASSERT(GetPtr00F, m_value, 0x00);

struct GetPtr00G {
    s32 m_value;   // +0x00
    int Get() const;
};
DECOMP_OFFSET_ASSERT(GetPtr00G, m_value, 0x00);

struct GetInt04A {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;   // +0x04
    int Get() const;
};
DECOMP_OFFSET_ASSERT(GetInt04A, m_value, 0x04);

struct GetInt04B {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;   // +0x04
    int Get() const;
};
DECOMP_OFFSET_ASSERT(GetInt04B, m_value, 0x04);

struct GetInt04C {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;   // +0x04
    int Get() const;
};
DECOMP_OFFSET_ASSERT(GetInt04C, m_value, 0x04);

struct GetInt04D {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_value;   // +0x04
    int Get() const;
};
DECOMP_OFFSET_ASSERT(GetInt04D, m_value, 0x04);

struct GetInt20 {
    u8 m_pad00[0x20];   // +0x00..+0x1f
    s32 m_value;   // +0x20
    int Get() const;
};
DECOMP_OFFSET_ASSERT(GetInt20, m_value, 0x20);

struct GetInt24 {
    u8 m_pad00[0x24];   // +0x00..+0x23
    s32 m_value;   // +0x24
    int Get() const;
};
DECOMP_OFFSET_ASSERT(GetInt24, m_value, 0x24);

struct GetInt28 {
    u8 m_pad00[0x28];   // +0x00..+0x27
    s32 m_value;   // +0x28
    int Get() const;
};
DECOMP_OFFSET_ASSERT(GetInt28, m_value, 0x28);

struct GetInt30 {
    u8 m_pad00[0x30];   // +0x00..+0x2f
    s32 m_value;   // +0x30
    int Get() const;
};
DECOMP_OFFSET_ASSERT(GetInt30, m_value, 0x30);

struct GetPtr6C {
    u8 m_pad00[0x6c];   // +0x00..+0x6b
    s32 m_value;   // +0x6c
    int Get() const;
};
DECOMP_OFFSET_ASSERT(GetPtr6C, m_value, 0x6c);

struct AddrGet28 {
    u8 m_pad00[0x28];   // +0x00..+0x27
    s32 m_value;   // +0x28
    s32* Get();
};
DECOMP_OFFSET_ASSERT(AddrGet28, m_value, 0x28);

struct DwordGet24Arg {
    u8 m_pad00[0x24];   // +0x00..+0x23
    s32 m_value;   // +0x24
    int Get(int) const;
};
DECOMP_OFFSET_ASSERT(DwordGet24Arg, m_value, 0x24);

struct FloatGet04Arg {
    u8 m_pad00[0x04];   // +0x00..+0x03
    float m_value;   // +0x04
    float Get(int) const;
};
DECOMP_OFFSET_ASSERT(FloatGet04Arg, m_value, 0x04);

// Static address getters: `mov eax, <global>; ret`.
struct StaticAddrA { static s32* Get(); };
struct StaticAddrB { static s32* Get(); };
struct StaticAddrC { static s32* Get(); };
struct StaticAddrD { static s32* Get(); };

// Vtable installers: `mov dword ptr [ecx], <global>; ret`.
struct VtblStoreA { s32 m_vtbl; void Store(); };
DECOMP_OFFSET_ASSERT(VtblStoreA, m_vtbl, 0x00);
struct VtblStoreB { s32 m_vtbl; void Store(); };
DECOMP_OFFSET_ASSERT(VtblStoreB, m_vtbl, 0x00);

// Flag setters: `movb $1, [ecx+0x70]; ret N`.
struct FlagSet8A {
    u8 m_pad00[0x70];   // +0x00..+0x6f
    u8 m_flag;          // +0x70
    void Mark(int, int);
};
DECOMP_OFFSET_ASSERT(FlagSet8A, m_flag, 0x70);
struct FlagSet8B {
    u8 m_pad00[0x70];   // +0x00..+0x6f
    u8 m_flag;          // +0x70
    void Mark(int, int);
};
DECOMP_OFFSET_ASSERT(FlagSet8B, m_flag, 0x70);
struct FlagSet8C {
    u8 m_pad00[0x70];   // +0x00..+0x6f
    u8 m_flag;          // +0x70
    void Mark(int, int);
};
DECOMP_OFFSET_ASSERT(FlagSet8C, m_flag, 0x70);
struct FlagSet12A {
    u8 m_pad00[0x70];   // +0x00..+0x6f
    u8 m_flag;          // +0x70
    void Mark(int, int, int);
};
DECOMP_OFFSET_ASSERT(FlagSet12A, m_flag, 0x70);

// TLS allocator shared with exe_j (key at 0x00cba834, TLS slot +0x2c).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" u32 g_EP_00CBA834;

struct ExePAllocVtbl {
    u8 m_pad00[0x04];
    void* (__stdcall* m_alloc)(u32 size);       // +0x04
    void (__stdcall* m_free)(void* p, u32 size); // +0x08
};
DECOMP_OFFSET_ASSERT(ExePAllocVtbl, m_alloc, 0x04);
DECOMP_OFFSET_ASSERT(ExePAllocVtbl, m_free, 0x08);

struct ExePAllocCtx { ExePAllocVtbl* m_vtbl; };
struct ExePTls {
    u8 m_pad00[0x2c];
    ExePAllocCtx* m_alloc;
};
DECOMP_OFFSET_ASSERT(ExePTls, m_alloc, 0x2c);

static inline ExePAllocVtbl* ExePAlloc() {
    return ((ExePTls*)TlsGetValue(g_EP_00CBA834))->m_alloc->m_vtbl;
}

// Tagged-capacity buffers whose Ensure() grows through FUN_005973d0.
// The two impls are the verified source shape shared by all instantiations.
extern "C" void* __cdecl FUN_005973d0(void*, void*, int, int);

template<int Elem>
__forceinline void* EnsureImpl(u32* capacity, void* self, void* alloc, int n) {
    if ((int)(*capacity & 0x3fffffffu) < n) {
        return FUN_005973d0(alloc, self, n, Elem);
    }
    return 0;
}

template<int Elem>
__forceinline void* EnsureDoubledImpl(u32* capacity, void* self, void* alloc, int n) {
    int cap = (int)(*capacity & 0x3fffffffu);
    if (cap < n) {
        int want = cap + cap;
        if (n >= want) want = n;
        return FUN_005973d0(alloc, self, want, Elem);
    }
    return 0;
}

struct Ensure30 {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u32 m_capacity;     // +0x08 (bit 31 = empty sentinel)
    void* Ensure(void* alloc, int n);
    void* EnsureDoubled(void* alloc, int n);
};
DECOMP_OFFSET_ASSERT(Ensure30, m_capacity, 0x08);

// Instantiations with `void Ensure(void* alloc, int n)` (ret 8).
struct EnsureDoubled30A {
    u8 m_pad00[0x08];
    u32 m_capacity;
    void* Ensure(void* alloc, int n);
};
DECOMP_OFFSET_ASSERT(EnsureDoubled30A, m_capacity, 0x08);

struct EnsureDoubled40A {
    u8 m_pad00[0x08];
    u32 m_capacity;
    void* Ensure(void* alloc, int n);
};
DECOMP_OFFSET_ASSERT(EnsureDoubled40A, m_capacity, 0x08);

struct EnsureDoubled04A {
    u8 m_pad00[0x08];
    u32 m_capacity;
    void* Ensure(void* alloc, int n);
};
DECOMP_OFFSET_ASSERT(EnsureDoubled04A, m_capacity, 0x08);

// LCG step returning a normalized float (0x005ef7f0).
struct LcgFloat {
    u8 m_pad00[0x04];
    s32 m_seed;                     // +0x04
    float Next();
};
DECOMP_OFFSET_ASSERT(LcgFloat, m_seed, 0x04);

// External __thiscall callees modelled as member declarations.
struct ReleaseIfPtr {
    s32 m_ptr;
    void Release();             // FUN_005e5210
    ReleaseIfPtr* Check();
};
DECOMP_OFFSET_ASSERT(ReleaseIfPtr, m_ptr, 0x00);

struct CallTarget6620 {
    void Call(void* ctx, int zero); // FUN_005e6620
};

struct ForwardCallA {
    u8 m_pad00[0x1c];
    void* m_ctx;                // +0x1c
    void* Forward(CallTarget6620* dst);
};
DECOMP_OFFSET_ASSERT(ForwardCallA, m_ctx, 0x1c);

struct ChainNode {
    u8* m_data;                 // +0x00
    u8 m_pad04[0x08];
    s32 m_next;                 // +0x0c
    void Grow(int n);           // FUN_005fabd0
    void Advance();
    void GrowTwice(int n);
};
DECOMP_OFFSET_ASSERT(ChainNode, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ChainNode, m_next, 0x0c);

// Buffers cleared through a free function in the argument's vtable +0x10.
struct ArgFreeVtbl {
    u8 m_pad00[0x10];
    void (__thiscall* m_free)(void* ctx, void*, u32);  // +0x10
};
DECOMP_OFFSET_ASSERT(ArgFreeVtbl, m_free, 0x10);

template<int Elem>
__forceinline void ClearViaArgImpl(void** data, u32* count, u32* cap, void* ctx) {
    u32 capacity = *cap;
    *count = 0;
    if ((capacity & 0x80000000u) == 0) {
        ArgFreeVtbl* vtbl = *(ArgFreeVtbl**)ctx;
        u32 bytes = (capacity & 0x3fffffffu) * Elem;
        void* block = *data;
        vtbl->m_free(ctx, block, bytes);
    }
    *cap = 0x80000000u;
    *data = 0;
}

template<int Tag, int Elem>
struct ClearViaArg {
    void* m_data;       // +0x00
    u32 m_count;        // +0x04
    u32 m_capacity;     // +0x08
    void Clear(void* ctx);
};
typedef ClearViaArg<0, 4> ClearViaArg04;
DECOMP_OFFSET_ASSERT(ClearViaArg04, m_capacity, 0x08);

// Vtable installers that conditionally delete `this` (0x005f44e0, 0x005f5b20).
template<int Tag>
struct CtorCondDel {
    s32 m_vtbl;
    CtorCondDel* Init(u32 flags);
};
DECOMP_OFFSET_ASSERT(CtorCondDel<0>, m_vtbl, 0x00);

// Four-word vector add (0x005f4310).
struct Vec4I { s32 m_a[4]; };
struct Add4I {
    Vec4I m_value;
    void Add(const Vec4I& a, const Vec4I& b);
};
DECOMP_OFFSET_ASSERT(Add4I, m_value, 0x00);

// Masked four-word select (0x005f4340): bit i chooses a[i] (1) or b[i] (0).
struct MaskSelect4 {
    Vec4I m_out;
    void Select(const u32* mask, const Vec4I* a, const Vec4I* b);
};
DECOMP_OFFSET_ASSERT(MaskSelect4, m_out, 0x00);

// 48-byte-stride slot store (0x005f4e00).
struct StoreAt48 {
    u8* m_data;         // +0x00
    u8 m_pad04[0x08];
    s32 m_index;        // +0x0c
    void Store(int index);
};
DECOMP_OFFSET_ASSERT(StoreAt48, m_data, 0x00);
DECOMP_OFFSET_ASSERT(StoreAt48, m_index, 0x0c);

// 48-byte-stride conditional grid write (0x005f7920).
struct GridWrite48 {
    u8* m_data;
    void Write(int index, int key, int value);
};
DECOMP_OFFSET_ASSERT(GridWrite48, m_data, 0x00);

// Tagged-capacity arrays whose Add(n) grows via FUN_005973d0.
struct Elem16 { u8 m_a[0x10]; };

template<class T>
__forceinline T* ReserveAddImpl(T** data, u32* count, u32* cap, void* alloc, int elem_size, int n) {
    u32 c = *count;
    int need = (int)c + n;
    int capacity = (int)(*cap & 0x3fffffffu);
    if (capacity < need) {
        int want = capacity + capacity;
        if (need >= want) want = need;
        FUN_005973d0(alloc, data, want, elem_size);
    }
    *count += n;
    return *data + c;
}

struct ReserveAdd16A {
    Elem16* m_data;
    u32 m_count;
    u32 m_capacity;
    Elem16* Add(int n);
};
DECOMP_OFFSET_ASSERT(ReserveAdd16A, m_capacity, 0x08);

struct ReserveAdd48A {
    Elem48* m_data;
    u32 m_count;
    u32 m_capacity;
    Elem48* Add(int n);
};
DECOMP_OFFSET_ASSERT(ReserveAdd48A, m_capacity, 0x08);

struct ReserveAdd48B {
    Elem48* m_data;
    u32 m_count;
    u32 m_capacity;
    Elem48* Add(int n);
};
DECOMP_OFFSET_ASSERT(ReserveAdd48B, m_capacity, 0x08);

// Tagged-capacity arrays whose Push() grows via FUN_00597460.
extern "C" void __cdecl FUN_00597460(void*, void*, int);

struct Elem8 { u32 m_a[2]; };
struct Elem12 { u32 m_a[3]; };

template<class T>
__forceinline T* PushBackPtr(T** data, u32* count, u32* cap, void* alloc, int elem_size) {
    if (*count == (*cap & 0x3fffffffu)) {
        FUN_00597460(alloc, data, elem_size);
    }
    return *data + (*count)++;
}

struct PushBack4 {
    s32* m_data;        // +0x00
    u32 m_count;        // +0x04
    u32 m_capacity;     // +0x08
    s32* Push(void* alloc);
};
DECOMP_OFFSET_ASSERT(PushBack4, m_data, 0x00);
DECOMP_OFFSET_ASSERT(PushBack4, m_count, 0x04);
DECOMP_OFFSET_ASSERT(PushBack4, m_capacity, 0x08);

struct PushBack12Arg {
    Elem12* m_data;
    u32 m_count;
    u32 m_capacity;
    Elem12* Push(void* alloc);
};
DECOMP_OFFSET_ASSERT(PushBack12Arg, m_capacity, 0x08);

struct PushBack12G {
    Elem12* m_data;
    u32 m_count;
    u32 m_capacity;
    Elem12* Push();
};
DECOMP_OFFSET_ASSERT(PushBack12G, m_capacity, 0x08);

struct PushBack4G {
    s32* m_data;
    u32 m_count;
    u32 m_capacity;
    s32* Push();
};
DECOMP_OFFSET_ASSERT(PushBack4G, m_capacity, 0x08);

struct PushBack4GB {
    s32* m_data;
    u32 m_count;
    u32 m_capacity;
    s32* Push();
};
DECOMP_OFFSET_ASSERT(PushBack4GB, m_capacity, 0x08);

template<class T>
__forceinline void PushBackCopy(T** data, u32* count, u32* cap, void* alloc, int elem_size, const T* src, bool check) {
    if (*count == (*cap & 0x3fffffffu)) {
        FUN_00597460(alloc, data, elem_size);
    }
    T* slot = *data + *count;
    if (check) {
        if (slot) *slot = *src;
    } else {
        T* const* slotView = &slot;
        **slotView = *src;
    }
    ++*count;
}

struct PushCopy4A {
    s32* m_data;
    u32 m_count;
    u32 m_capacity;
    void Push(const s32* src);
};
DECOMP_OFFSET_ASSERT(PushCopy4A, m_capacity, 0x08);

struct PushCopy4B {
    s32* m_data;
    u32 m_count;
    u32 m_capacity;
    void Push(const s32* src);
};
DECOMP_OFFSET_ASSERT(PushCopy4B, m_capacity, 0x08);

struct PushCopy8 {
    Elem8* m_data;
    u32 m_count;
    u32 m_capacity;
    void Push(const Elem8* src);
};
DECOMP_OFFSET_ASSERT(PushCopy8, m_capacity, 0x08);

// Instantiations pinned to the global allocator at 0x00c9d034 (ret 4).
struct EnsureDoubled30G {
    u8 m_pad00[0x08];
    u32 m_capacity;
    void* Ensure(int n);
};
DECOMP_OFFSET_ASSERT(EnsureDoubled30G, m_capacity, 0x08);

struct EnsureDoubled04G {
    u8 m_pad00[0x08];
    u32 m_capacity;
    void* Ensure(int n);
};
DECOMP_OFFSET_ASSERT(EnsureDoubled04G, m_capacity, 0x08);

struct Ensure30G {
    u8 m_pad00[0x08];
    u32 m_capacity;
    void* Ensure(int n);
};
DECOMP_OFFSET_ASSERT(Ensure30G, m_capacity, 0x08);

// Constructor splitting a tagged dword into aligned base + tag.
struct SplitWord {
    s32 m_base;     // +0x00
    u32 m_tag;      // +0x04
    SplitWord(u32 v);
};
DECOMP_OFFSET_ASSERT(SplitWord, m_base, 0x00);
DECOMP_OFFSET_ASSERT(SplitWord, m_tag, 0x04);

// Signed element-count division by 48: `(end - m_start) / 48`.
struct Span48 {
    s32 m_start;    // +0x00
    int Slots(int end) const;
};
DECOMP_OFFSET_ASSERT(Span48, m_start, 0x00);

// Two-word setter returning `this`: `mov eax,ecx; ...; ret 8`.
struct PairSet {
    s32 m_a;        // +0x00
    s32 m_b;        // +0x04
    PairSet* Set(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(PairSet, m_a, 0x00);
DECOMP_OFFSET_ASSERT(PairSet, m_b, 0x04);
// ---------------------------------------------------------------------------
// 3-float source and a 12-float destination: each source component is
// broadcast to a group of four destination floats.
// ---------------------------------------------------------------------------
struct F3 {
    float x;    // +0x00
    float y;    // +0x04
    float z;    // +0x08
};
DECOMP_OFFSET_ASSERT(F3, z, 0x08);

struct Mat12 {
    float m_f[12];  // +0x00..+0x2c
    void Set(const F3& v);
};
DECOMP_OFFSET_ASSERT(Mat12, m_f, 0x00);

} // namespace exe_p
