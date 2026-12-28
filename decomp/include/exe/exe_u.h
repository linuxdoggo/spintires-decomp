#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00680000..0x0069ffff helpers (unit exe/exe_u).
//
// The range is dominated by whole-program-optimized (/GL + /LTCG) container
// code: three-word (first, count, capacity) sequences whose capacity word
// carries flag bits in the top two bits (0x80000000 = inline/empty storage),
// with a global polymorphic allocator at 0x00c9d034. Everything annotated here
// uses a standard ABI.
// ---------------------------------------------------------------------------

namespace exe_u {

// ---------------------------------------------------------------------------
// Empty bodies (ret).
// ---------------------------------------------------------------------------
struct EmptyA {
    void DoNothing();
};

struct EmptyB {
    void DoNothing();
};

struct EmptyC {
    void DoNothing();
};

// ---------------------------------------------------------------------------
// Constant return.
// ---------------------------------------------------------------------------
struct Ret2A {
    int Get();
};

// ---------------------------------------------------------------------------
// Argument selection: return the second stack argument.
// ---------------------------------------------------------------------------
int __cdecl PickSecondA(int a, int b);
int __cdecl PickSecondB(int a, int b);
int __cdecl PickSecondC(int a, int b);

// ---------------------------------------------------------------------------
// Address getters: return a fixed address (vtable / static object). The exe
// has no .reloc section, so the addresses are written as literals.
// ---------------------------------------------------------------------------
void* __cdecl GetVtblA();   // 0x00cc1b20
void* __cdecl GetVtblB();   // 0x00cc1b68
void* __cdecl GetVtblC();   // 0x00cc1b98
void* __cdecl GetVtblD();   // 0x00cc1bc8
void* __cdecl GetVtblE();   // 0x00cc1c10
void* __cdecl GetVtblF();   // 0x00bf5e00
void* __cdecl GetVtblG();   // 0x00bf5e0c

// ---------------------------------------------------------------------------
// Guarded vtable-pointer reset (null check first).
// ---------------------------------------------------------------------------
void __cdecl ResetVtblA(void* p);   // stores 0x00bf5e00
void __cdecl ResetVtblB(void* p);   // stores 0x00bf5e0c

// ---------------------------------------------------------------------------
// Objects whose first word is a vtable pointer. The tables live in .rdata and
// are written as literals (no .reloc in the exe).
// ---------------------------------------------------------------------------
struct VtA {
    void* m_vptr;   // +0x00
    ~VtA();
};
DECOMP_OFFSET_ASSERT(VtA, m_vptr, 0x00);

struct VtB {
    void* m_vptr;   // +0x00
    ~VtB();
};
DECOMP_OFFSET_ASSERT(VtB, m_vptr, 0x00);

struct VtC {
    void* m_vptr;   // +0x00
    void SetVptr();
};
DECOMP_OFFSET_ASSERT(VtC, m_vptr, 0x00);

struct VtD {
    void* m_vptr;   // +0x00
    void SetVptr();
};
DECOMP_OFFSET_ASSERT(VtD, m_vptr, 0x00);

struct VtE {
    void* m_vptr;   // +0x00
    void SetVptr();
};
DECOMP_OFFSET_ASSERT(VtE, m_vptr, 0x00);

// Vptr reset returning this.
struct VtF {
    void* m_vptr;   // +0x00
    VtF* Init();
};
DECOMP_OFFSET_ASSERT(VtF, m_vptr, 0x00);

struct VtG {
    void* m_vptr;   // +0x00
    VtG* Init();
};
DECOMP_OFFSET_ASSERT(VtG, m_vptr, 0x00);

// Vptr reset returning this, one stack argument.
struct VtH {
    void* m_vptr;   // +0x00
    VtH* Init(int flag);
};
DECOMP_OFFSET_ASSERT(VtH, m_vptr, 0x00);

struct VtI {
    void* m_vptr;   // +0x00
    VtI* Init(int flag);
};
DECOMP_OFFSET_ASSERT(VtI, m_vptr, 0x00);

// ---------------------------------------------------------------------------
// Flagged word probe: true when the dword at +0x54 is not the "empty" marker.
// ---------------------------------------------------------------------------
struct Flag54A {
    u8 m_pad00[0x54];   // +0x00..+0x53
    s32 m_value;        // +0x54
    bool IsSet() const;
};
DECOMP_OFFSET_ASSERT(Flag54A, m_value, 0x54);

// ---------------------------------------------------------------------------
// Packed 30/2-bit split stored into a pair (value, flags); returns this.
// ---------------------------------------------------------------------------
struct BitsA {
    u32 m_value;   // +0x00
    u32 m_flags;   // +0x04
    BitsA* Set(u32 packed);
};
DECOMP_OFFSET_ASSERT(BitsA, m_value, 0x00);
DECOMP_OFFSET_ASSERT(BitsA, m_flags, 0x04);

// ---------------------------------------------------------------------------
// Global polymorphic allocator at 0x00c9d034: the memory there is an object
// whose first word is its vtable pointer; the deallocate slot is the fifth
// entry (+0x10) and takes (pointer, byte count). Called through an explicit
// vtable view so the single-TU compiler cannot devirtualise the target's
// indirect call.
// ---------------------------------------------------------------------------
struct AllocVtbl {
    void* m_slot0;   // +0x00
    void* m_slot1;   // +0x04
    void* m_slot2;   // +0x08
    void* m_slot3;   // +0x0C
    void (__thiscall* m_deallocate)(void* self, void* p, u32 size);   // +0x10
};

extern "C" u32 g_exe_u_alloc;   // SpinTires.exe 0x00c9d034 (allocator object)

// ---------------------------------------------------------------------------
// Element vectors over the global allocator: first/count/capacity, with the
// capacity flags in the top two bits (0x80000000 = no storage). Destroy()
// releases the buffer and resets to the empty state.
// ---------------------------------------------------------------------------
struct Vec32A {
    void* m_first;   // +0x00
    u32 m_count;     // +0x04
    u32 m_cap;       // +0x08
    void Destroy();
};
DECOMP_OFFSET_ASSERT(Vec32A, m_first, 0x00);
DECOMP_OFFSET_ASSERT(Vec32A, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec32A, m_cap, 0x08);

struct Vec32B {
    void* m_first;   // +0x00
    u32 m_count;     // +0x04
    u32 m_cap;       // +0x08
    void Destroy();
};
DECOMP_OFFSET_ASSERT(Vec32B, m_first, 0x00);
DECOMP_OFFSET_ASSERT(Vec32B, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec32B, m_cap, 0x08);

struct Vec32C {
    void* m_first;   // +0x00
    u32 m_count;     // +0x04
    u32 m_cap;       // +0x08
    void Destroy();
};
DECOMP_OFFSET_ASSERT(Vec32C, m_first, 0x00);
DECOMP_OFFSET_ASSERT(Vec32C, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec32C, m_cap, 0x08);

struct Vec32D {
    void* m_first;   // +0x00
    u32 m_count;     // +0x04
    u32 m_cap;       // +0x08
    void Destroy();
};
DECOMP_OFFSET_ASSERT(Vec32D, m_first, 0x00);
DECOMP_OFFSET_ASSERT(Vec32D, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec32D, m_cap, 0x08);

struct Vec16A {
    u8 m_pad00[0x08];   // +0x00..+0x07
    void* m_first;   // +0x08
    u32 m_count;     // +0x0C
    u32 m_cap;       // +0x10
    void Destroy();
};
DECOMP_OFFSET_ASSERT(Vec16A, m_first, 0x08);
DECOMP_OFFSET_ASSERT(Vec16A, m_count, 0x0C);
DECOMP_OFFSET_ASSERT(Vec16A, m_cap, 0x10);

// ---------------------------------------------------------------------------
// Empty-state constructor: first = count = 0, capacity flagged empty, plus a
// 16-bit tail member.
// ---------------------------------------------------------------------------
struct EmptyVecA {
    void* m_first;   // +0x00
    u32 m_count;     // +0x04
    u32 m_cap;       // +0x08
    u16 m_wC;        // +0x0C
    EmptyVecA();
};
DECOMP_OFFSET_ASSERT(EmptyVecA, m_first, 0x00);
DECOMP_OFFSET_ASSERT(EmptyVecA, m_count, 0x04);
DECOMP_OFFSET_ASSERT(EmptyVecA, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(EmptyVecA, m_wC, 0x0C);

struct EmptyVecB {
    void* m_first;   // +0x00
    u32 m_count;     // +0x04
    u32 m_cap;       // +0x08
    u16 m_wC;        // +0x0C
    EmptyVecB();
};
DECOMP_OFFSET_ASSERT(EmptyVecB, m_first, 0x00);
DECOMP_OFFSET_ASSERT(EmptyVecB, m_count, 0x04);
DECOMP_OFFSET_ASSERT(EmptyVecB, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(EmptyVecB, m_wC, 0x0C);

struct EmptyVecC {
    void* m_first;   // +0x00
    u32 m_count;     // +0x04
    u32 m_cap;       // +0x08
    u16 m_wC;        // +0x0C
    EmptyVecC();
};
DECOMP_OFFSET_ASSERT(EmptyVecC, m_first, 0x00);
DECOMP_OFFSET_ASSERT(EmptyVecC, m_count, 0x04);
DECOMP_OFFSET_ASSERT(EmptyVecC, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(EmptyVecC, m_wC, 0x0C);

// ---------------------------------------------------------------------------
// Pair of inline vectors: first/count/capacity, then a 16-bit word, two
// dwords and another 16-bit word.
// ---------------------------------------------------------------------------
struct PairVecA {
    void* m_first;   // +0x00
    u32 m_count;     // +0x04
    u32 m_cap;       // +0x08
    u16 m_wC;        // +0x0C
    u32 m_d10;       // +0x10
    u32 m_d14;       // +0x14
    u16 m_w18;       // +0x18
    PairVecA();
    void Destroy();
};
DECOMP_OFFSET_ASSERT(PairVecA, m_first, 0x00);
DECOMP_OFFSET_ASSERT(PairVecA, m_count, 0x04);
DECOMP_OFFSET_ASSERT(PairVecA, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(PairVecA, m_wC, 0x0C);
DECOMP_OFFSET_ASSERT(PairVecA, m_d10, 0x10);
DECOMP_OFFSET_ASSERT(PairVecA, m_d14, 0x14);
DECOMP_OFFSET_ASSERT(PairVecA, m_w18, 0x18);

struct PairVecB {
    void* m_first;   // +0x00
    u32 m_count;     // +0x04
    u32 m_cap;       // +0x08
    u16 m_wC;        // +0x0C
    u32 m_d10;       // +0x10
    u32 m_d14;       // +0x14
    u16 m_w18;       // +0x18
    u32 m_d1C;       // +0x1C
    PairVecB();
};
DECOMP_OFFSET_ASSERT(PairVecB, m_first, 0x00);
DECOMP_OFFSET_ASSERT(PairVecB, m_count, 0x04);
DECOMP_OFFSET_ASSERT(PairVecB, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(PairVecB, m_wC, 0x0C);
DECOMP_OFFSET_ASSERT(PairVecB, m_d10, 0x10);
DECOMP_OFFSET_ASSERT(PairVecB, m_d14, 0x14);
DECOMP_OFFSET_ASSERT(PairVecB, m_w18, 0x18);
DECOMP_OFFSET_ASSERT(PairVecB, m_d1C, 0x1C);

// ---------------------------------------------------------------------------
// Two inline vectors: the first one's data at +0x00 and capacity at +0x08,
// the second one's data at +0x0C and capacity at +0x10.
// ---------------------------------------------------------------------------
struct TwoVecA {
    void* m_first;   // +0x00
    u32 m_pad04;     // +0x04 (not initialised)
    u32 m_cap;       // +0x08
    u32 m_first2;    // +0x0C
    u32 m_cap2;      // +0x10
    TwoVecA();
};
DECOMP_OFFSET_ASSERT(TwoVecA, m_first, 0x00);
DECOMP_OFFSET_ASSERT(TwoVecA, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(TwoVecA, m_first2, 0x0C);
DECOMP_OFFSET_ASSERT(TwoVecA, m_cap2, 0x10);

// ---------------------------------------------------------------------------
// Interface forwarders: fetch the object's vtable and call its first slot
// with a zero argument.
// ---------------------------------------------------------------------------
struct IfaceA {
    virtual void Method(int flag);
};

struct IfaceB {
    virtual void Method(int flag);
};

struct IfaceC {
    virtual void Method(int flag);
};

void __cdecl CallMethodA(IfaceA* p);
void __cdecl CallMethodB(IfaceB* p);
void __cdecl CallMethodC(IfaceC* p);

// ---------------------------------------------------------------------------
// Guarded dispatch: when the flag intersects the stored mask, the method
// returns itself; otherwise it tail-calls the third slot of the held object.
// ---------------------------------------------------------------------------
struct IDispatch {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Dispatch(u32 flag);
};

struct DispA {
    u8 m_pad00[0x0C];       // +0x00..+0x0B
    u32 m_dC;              // +0x0C
    u8 m_pad10[0x120];      // +0x10..+0x12F
    IDispatch* m_obj130;    // +0x130
    DispA* Method(u32 flag);
};
DECOMP_OFFSET_ASSERT(DispA, m_dC, 0x0C);
DECOMP_OFFSET_ASSERT(DispA, m_obj130, 0x130);

// ---------------------------------------------------------------------------
// Per-thread heap block release: the heap pointer comes from a TLS slot and
// its allocator is a polymorphic object; the block header carries a 16-bit
// size just past the first word.
// ---------------------------------------------------------------------------
extern "C" unsigned g_exe_u_tls_index;   // SpinTires.exe 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct IHeapAlloc {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* p, unsigned n);
};

struct HeapObj {
    u8 m_pad00[0x2C];     // +0x00..+0x2B
    IHeapAlloc* m_alloc;  // +0x2C
};
DECOMP_OFFSET_ASSERT(HeapObj, m_alloc, 0x2C);

struct BlockObj {
    u32 m_0;      // +0x00
    u16 m_size;   // +0x04
};
DECOMP_OFFSET_ASSERT(BlockObj, m_size, 0x04);

void __cdecl ReleaseBlockA(BlockObj* p);
void __cdecl ReleaseBlockB(BlockObj* p);

// ---------------------------------------------------------------------------
// fabs wrapper (x87).
// ---------------------------------------------------------------------------
float __cdecl AbsA(float x);

// ---------------------------------------------------------------------------
// Object with three inline vectors (element size 4) and a vptr: the destroy
// routine releases each buffer in turn and finally resets the vptr.
// ---------------------------------------------------------------------------
struct Destroy3 {
    void* m_vptr;     // +0x00
    u32 m_pad04;      // +0x04
    u32* m_a;         // +0x08
    u32 m_a_count;    // +0x0C
    u32 m_a_cap;      // +0x10
    u32* m_b;         // +0x14
    u32 m_b_count;    // +0x18
    u32 m_b_cap;      // +0x1C
    u32* m_c;         // +0x20
    u32 m_c_count;    // +0x24
    u32 m_c_cap;      // +0x28
    void Destroy();
};
DECOMP_OFFSET_ASSERT(Destroy3, m_vptr, 0x00);
DECOMP_OFFSET_ASSERT(Destroy3, m_a, 0x08);
DECOMP_OFFSET_ASSERT(Destroy3, m_a_count, 0x0C);
DECOMP_OFFSET_ASSERT(Destroy3, m_a_cap, 0x10);
DECOMP_OFFSET_ASSERT(Destroy3, m_b, 0x14);
DECOMP_OFFSET_ASSERT(Destroy3, m_b_count, 0x18);
DECOMP_OFFSET_ASSERT(Destroy3, m_b_cap, 0x1C);
DECOMP_OFFSET_ASSERT(Destroy3, m_c, 0x20);
DECOMP_OFFSET_ASSERT(Destroy3, m_c_count, 0x24);
DECOMP_OFFSET_ASSERT(Destroy3, m_c_cap, 0x28);

// Scalar deleting destructor shape: destroy the object, then (flag & 1)
// releases its storage through the per-thread heap.
struct DelObj {
    void* m_vptr;   // +0x00
    u16 m_w4;       // +0x04
    DelObj* ScalarDelete(u32 flags);
};
DECOMP_OFFSET_ASSERT(DelObj, m_w4, 0x04);

extern "C" void __fastcall FUN_0065d8c0(void* self);   // 0x0065d8c0

struct DelObj2 {
    void* m_vptr;   // +0x00
    u16 m_w4;       // +0x04
    DelObj2* ScalarDelete(u32 flags);
};
DECOMP_OFFSET_ASSERT(DelObj2, m_w4, 0x04);

struct DelObj3 {
    void* m_first;  // +0x00
    u32 m_count;    // +0x04
    u32 m_cap;      // +0x08
    DelObj3* ScalarDelete(u32 flags);
};
DECOMP_OFFSET_ASSERT(DelObj3, m_first, 0x00);
DECOMP_OFFSET_ASSERT(DelObj3, m_count, 0x04);
DECOMP_OFFSET_ASSERT(DelObj3, m_cap, 0x08);

// ---------------------------------------------------------------------------
// Callee forwarders: build a zero-initialised local scratch object, set its
// trailing word to zero and forward the caller's two arguments with the
// scratch object's address in between.
// ---------------------------------------------------------------------------
struct LocalA {
    u8 m_pad00[0x80];   // +0x00..+0x7F
    u32 m_d80;          // +0x80
};
DECOMP_OFFSET_ASSERT(LocalA, m_d80, 0x80);

extern "C" void __cdecl FUN_006843c0(int a, LocalA* scratch, int b);   // 0x006843c0
extern "C" void __cdecl FUN_00684980(int a, LocalA* scratch, int b);   // 0x00684980
extern "C" void __cdecl FUN_00685130(int a, LocalA* scratch, int b);   // 0x00685130
extern "C" void __cdecl FUN_00685ba0(int a, LocalA* scratch, int b);   // 0x00685ba0
extern "C" void __cdecl FUN_00687b60(int a, LocalA* scratch, int b);   // 0x00687b60
extern "C" void __cdecl FUN_006881a0(int a, LocalA* scratch, int b);   // 0x006881a0
extern "C" void __cdecl FUN_0068cbd0(int a, LocalA* scratch, int b);   // 0x0068cbd0
extern "C" void __cdecl FUN_00695840(int a, LocalA* scratch, int b);   // 0x00695840
extern "C" void __cdecl FUN_00696760(int a, LocalA* scratch, int b);   // 0x00696760
extern "C" void __cdecl FUN_00683150(int a, int b, ...);   // 0x00683150 (scratch pointer + extra args)
extern "C" void __cdecl FUN_00683b20(int a, int b, ...);   // 0x00683b20 (scratch pointer + extra args)

void __cdecl WrapperA(int a, int b);
void __cdecl WrapperC(int a, int b);
void __cdecl WrapperD(int a, int b);
void __cdecl WrapperE(int a, int b);
void __cdecl WrapperF(int a, int b);
void __cdecl WrapperG(int a, int b);
void __cdecl WrapperH(int a, int b);
void __cdecl WrapperL(int a, int b);
void __cdecl WrapperM(int a, int b);

// Same scratch-object forwarder with a larger local and one more argument.
struct LocalB {
    u8 m_pad00[0x200];   // +0x00..+0x1FF
    u32 m_d200;          // +0x200
};
DECOMP_OFFSET_ASSERT(LocalB, m_d200, 0x200);

void __cdecl WrapperB(int a, int b, int c);
void __cdecl WrapperI(int a, int b, int c);

// ---------------------------------------------------------------------------
// Local scratch object with a method: the wrapper seeds a few words of the
// object and forwards its arguments (plus a pointer into the object).
// ---------------------------------------------------------------------------
struct LocalC {
    u32 m_d0;            // +0x00
    u32 m_d4;            // +0x04
    u32 m_d8;            // +0x08
    u8 m_padC[0x1FC];     // +0x0C..+0x207
    u32 m_d208;          // +0x208
};
DECOMP_OFFSET_ASSERT(LocalC, m_d0, 0x00);
DECOMP_OFFSET_ASSERT(LocalC, m_d4, 0x04);
DECOMP_OFFSET_ASSERT(LocalC, m_d8, 0x08);
DECOMP_OFFSET_ASSERT(LocalC, m_d208, 0x208);

void __cdecl WrapperJ(int a, int b);
void __cdecl WrapperK(int a, int b, int c);

// ---------------------------------------------------------------------------
// Two-vptr constructor chain: each inlined base constructor installs its
// vtable pair and optionally initialises the payload word and flag byte.
// ---------------------------------------------------------------------------
struct A1 {
    u8 m_padA0[0x08];    // +0x04..+0x0B
    u32 m_dC;           // +0x0C
    A1(int flag);
    virtual ~A1() throw() {}
};
DECOMP_SIZE_ASSERT(A1, 0x10);

struct B1 {
    u8 m_padB0[0x01];    // +0x04
    u8 m_b15;           // +0x05 (0x15 in the complete object)
    B1();
    virtual ~B1() throw() {}
};
DECOMP_SIZE_ASSERT(B1, 0x08);

struct C1 : A1, B1 {
    C1(int flag);
    virtual ~C1() throw() {}
};

struct C2 : C1 {
    __declspec(noinline) C2(int flag);
    virtual ~C2() throw() {}
};

u32 __cdecl MakeCtorA();

// ---------------------------------------------------------------------------
// Placement construction: the object is built in caller-provided storage.
// ---------------------------------------------------------------------------
void __cdecl ConstructA(C2* p, int flag);

// ---------------------------------------------------------------------------
// Vector deleting destructor over a 2-byte-element buffer, then optional
// per-thread heap release of the 0x14-byte object itself.
// ---------------------------------------------------------------------------
struct DelVec {
    void* m_first;   // +0x00
    u32 m_count;     // +0x04
    u32 m_cap;       // +0x08
    DelVec* ScalarDelete(u32 flags);
};
DECOMP_OFFSET_ASSERT(DelVec, m_first, 0x00);
DECOMP_OFFSET_ASSERT(DelVec, m_count, 0x04);
DECOMP_OFFSET_ASSERT(DelVec, m_cap, 0x08);

// ---------------------------------------------------------------------------
// Square-root helpers over the CRT's _CIsqrt (x87).
// ---------------------------------------------------------------------------
float __cdecl SqrtA(float x);
float __cdecl RecipSqrtA(float x);

// ---------------------------------------------------------------------------
// Small dispatch objects: a method forwards to a fixed callee with the this
// pointer taken from a field.
// ---------------------------------------------------------------------------
struct I170 {
    void Some(void* p, int zero);
};

struct C170 {
    u8 m_pad00[0x08];   // +0x00..+0x07
    I170* m_obj8;       // +0x08
    void Method(void* p);
};
DECOMP_OFFSET_ASSERT(C170, m_obj8, 0x08);

struct I190 {
    void Some(int b, int c, int d);
};

struct C190 {
    u8 m_pad00[0x18];   // +0x00..+0x17
    I190* m_p18;        // +0x18
};
DECOMP_OFFSET_ASSERT(C190, m_p18, 0x18);

void __cdecl F190(C190* a, int b, int c, int d);

// ---------------------------------------------------------------------------
// Object initialised through a base constructor call and a held-object call.
// ---------------------------------------------------------------------------
struct Base1F0 {
    void BaseCtor(int a, int b);
};

struct C230Obj {
    void Some();
};

struct C1F0 {
    void* m_vptr0;      // +0x00
    u8 m_pad04[0x0C];   // +0x04..+0x0F
    void* m_vptr10;     // +0x10
    u8 m_pad14[0x04];   // +0x14..+0x17
    C230Obj* m_p18;     // +0x18
    u8 m_b1c;           // +0x1C
    C1F0* Init(C230Obj* p);
};
DECOMP_OFFSET_ASSERT(C1F0, m_vptr0, 0x00);
DECOMP_OFFSET_ASSERT(C1F0, m_vptr10, 0x10);
DECOMP_OFFSET_ASSERT(C1F0, m_p18, 0x18);
DECOMP_OFFSET_ASSERT(C1F0, m_b1c, 0x1C);

// Polymorphic bases: offsetof is not usable on these; the layout is verified
// from the generated code (A230 is 0x10 bytes, B230 sits at +0x10).
struct A230 {
    u8 m_padA[0x0C];    // +0x04..+0x0F (after the compiler vfptr)
    virtual ~A230() throw() {}
};
DECOMP_SIZE_ASSERT(A230, 0x10);

struct B230 {
    u8 m_padB[0x04];    // +0x04..+0x07
    virtual ~B230() throw() {}
};
DECOMP_SIZE_ASSERT(B230, 0x08);

struct C230 : A230, B230 {
    C230Obj* m_p18;     // +0x18
    u8 m_b1c;           // +0x1C
    virtual ~C230() throw();
};
DECOMP_SIZE_ASSERT(C230, 0x20);

// ---------------------------------------------------------------------------
// Allocator view with the deallocate slot at +0x10, used when the allocator
// arrives as a parameter.
// ---------------------------------------------------------------------------
struct Alloc2 {
    void Deallocate(void* p, u32 size);
};

// ---------------------------------------------------------------------------
// Vector of 0x40-byte records, each record itself a three-word vector.
// ---------------------------------------------------------------------------
struct Elem64 {
    void* m_first;      // +0x00
    u32 m_count;        // +0x04
    u32 m_cap;          // +0x08
    u8 m_pad0C[0x34];    // +0x0C..+0x3F
};
DECOMP_OFFSET_ASSERT(Elem64, m_first, 0x00);
DECOMP_OFFSET_ASSERT(Elem64, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Elem64, m_cap, 0x08);
DECOMP_SIZE_ASSERT(Elem64, 0x40);

struct Vec64A {
    Elem64* m_first;    // +0x00
    u32 m_count;        // +0x04
    u32 m_cap;          // +0x08
    void Destroy(Alloc2* a);
    void Destroy();
};
DECOMP_OFFSET_ASSERT(Vec64A, m_first, 0x00);
DECOMP_OFFSET_ASSERT(Vec64A, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec64A, m_cap, 0x08);

// ---------------------------------------------------------------------------
// Method that first forwards an argument to a held object, then type-puns a
// float into its third argument's slot and forwards that slot to a second
// object reached through the first argument.
// ---------------------------------------------------------------------------
struct I140 {
    void First(int b);
};

struct X140 {
    void Second(int a, int b, float* p, int c);
};

struct C140 {
    u8 m_pad00[0x18];   // +0x00..+0x17
    I140* m_p18;        // +0x18
    void Method(int a, float f, int b);
};
DECOMP_OFFSET_ASSERT(C140, m_p18, 0x18);

// ---------------------------------------------------------------------------
// Five-argument forwarder: gathers one word from each of two inner objects
// reached through the first argument, then forwards everything to a callee.
// ---------------------------------------------------------------------------
struct Inner1B0 {
    u8 m_pad00[0x18];   // +0x00..+0x17
    void* m_p18;        // +0x18
};
DECOMP_OFFSET_ASSERT(Inner1B0, m_p18, 0x18);

struct Obj1B0 {
    Inner1B0* m_p0;     // +0x00
    Inner1B0* m_p4;     // +0x04
};
DECOMP_OFFSET_ASSERT(Obj1B0, m_p0, 0x00);
DECOMP_OFFSET_ASSERT(Obj1B0, m_p4, 0x04);

struct Local1B0 {
    void* m_0;          // +0x00
    void* m_4;          // +0x04
    Local1B0() {}
    Local1B0(void* a, void* b) : m_0(a), m_4(b) {}
};
DECOMP_OFFSET_ASSERT(Local1B0, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Local1B0, m_4, 0x04);

extern "C" void __cdecl FUN_00820df0(Local1B0* local, int b, int c, int d, int e);   // 0x00820df0

void __cdecl F1B0(Obj1B0* a, int b, int c, int d, int e);

// Erase a run of records ending at `last` (exclusive), releasing each buffer.
void __cdecl EraseRangeA(Elem64* elems, int last);

struct Vec64C {
    Elem64* m_first;    // +0x00
    u32 m_count;        // +0x04
    u32 m_cap;          // +0x08
    void Destroy();
};
DECOMP_OFFSET_ASSERT(Vec64C, m_first, 0x00);
DECOMP_OFFSET_ASSERT(Vec64C, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec64C, m_cap, 0x08);

// ---------------------------------------------------------------------------
// 0x20-byte element vector with a push helper: grow, copy the six float
// fields (skipping +0x0C) into the new slot, then commit.
// ---------------------------------------------------------------------------
struct Elem32V {
    float m_x;    // +0x00
    float m_y;    // +0x04
    float m_z;    // +0x08
    u32 m_dC;     // +0x0C
    float m_w;    // +0x10
    float m_u;    // +0x14
    float m_v;    // +0x18
};
DECOMP_OFFSET_ASSERT(Elem32V, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Elem32V, m_y, 0x04);
DECOMP_OFFSET_ASSERT(Elem32V, m_z, 0x08);
DECOMP_OFFSET_ASSERT(Elem32V, m_dC, 0x0C);
DECOMP_OFFSET_ASSERT(Elem32V, m_w, 0x10);
DECOMP_OFFSET_ASSERT(Elem32V, m_u, 0x14);
DECOMP_OFFSET_ASSERT(Elem32V, m_v, 0x18);
DECOMP_SIZE_ASSERT(Elem32V, 0x1C);

struct Vec32P {
    Elem32V* m_first;   // +0x00
    u32 Grow(u32 index, Elem32V* src);
    void Commit(u32 index, u16 slot);
    void Push(u32 index, Elem32V* src);
};
DECOMP_OFFSET_ASSERT(Vec32P, m_first, 0x00);

struct Vec64D {
    Elem64* m_first;    // +0x00
    u32 m_count;        // +0x04
    u32 m_cap;          // +0x08
    void Clear();
};
DECOMP_OFFSET_ASSERT(Vec64D, m_first, 0x00);
DECOMP_OFFSET_ASSERT(Vec64D, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec64D, m_cap, 0x08);

} // namespace exe_u
