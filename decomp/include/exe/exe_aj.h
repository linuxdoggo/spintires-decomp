#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00860000..0x0087ffff leaf helpers (unit exe/exe_aj).
//
// Sparse range: the object code here is a mix of tiny accessors on one large
// object (vtable at +0x00, scalar members through +0x64), x87 vector/matrix
// helpers and 64-byte block copies. Functions whose inputs arrive in custom
// registers (/GL + /LTCG) are not annotated; see the blocker note in
// exe_aj.cpp.
// ---------------------------------------------------------------------------

namespace exe_aj {

struct Vec3 {
    float x;
    float y;
    float z;
};
DECOMP_SIZE_ASSERT(Vec3, 0x0C);

// Four consecutive 32-bit words (a 16-byte sub-object).
struct Quad {
    u32 w0;
    u32 w1;
    u32 w2;
    u32 w3;
};
DECOMP_SIZE_ASSERT(Quad, 0x10);

// A 16-byte aligned 4-float vector; the alignment is what puts the inlined
// by-value temporaries below into a 16-byte aligned stack slot.
struct __declspec(align(16)) Vec4 {
    float x;
    float y;
    float z;
    float w;
};
DECOMP_SIZE_ASSERT(Vec4, 0x10);

// Broadcast one scalar across a full vector. Returns by value: when inlined,
// the returned temporary occupies a 16-byte aligned slot and only the
// component that is read survives dead-store elimination.
Vec4 Splat(float v);

// Four 16-byte sub-objects (a 64-byte block); the copy helpers move it one
// Quad at a time, which is what makes the target code adjust its base
// pointers half-way through.
struct Quad4 {
    Quad q0;
    Quad q1;
    Quad q2;
    Quad q3;

    void CopyFrom(const Quad4* src);
};
DECOMP_SIZE_ASSERT(Quad4, 0x40);
DECOMP_OFFSET_ASSERT(Quad4, q0, 0x00);
DECOMP_OFFSET_ASSERT(Quad4, q1, 0x10);
DECOMP_OFFSET_ASSERT(Quad4, q2, 0x20);
DECOMP_OFFSET_ASSERT(Quad4, q3, 0x30);

// ---------------------------------------------------------------------------
// One large object: the vtable pointer sits at +0x00 and the scalar members
// used by this unit run through +0x64.
// ---------------------------------------------------------------------------
struct Obj86 {
    void* m_vfptr;      // +0x00
    u32 m_04;           // +0x04
    u32 m_08;           // +0x08
    u32 m_0C;           // +0x0C
    Quad m_q10;         // +0x10
    Quad m_q20;         // +0x20
    Quad m_q30;         // +0x30
    u8 m_pad40[0x20];   // +0x40..+0x5F
    float m_60;         // +0x60
    float m_64;         // +0x64

    void Sub3(Vec3* v);
    bool* IsNotEqual(bool* out) const;
    Quad Get10() const;
    Quad Get00() const;
    Quad Get30() const;
    Quad Get20() const;
    Obj86* InitA();
    Obj86* InstallVtblA();
    u32 GetMasked08() const;
    void Get60(float* out) const;
    void Get64(float* out) const;
    Obj86* InstallVtblB();
    Obj86* InitB();
    Quad* Assign(const Quad* src);
    void Clear04();
    void SplatX(Vec4* out) const;
    void SplatY(Vec4* out) const;
    void SplatZ(Vec4* out) const;
    void SplatW(Vec4* out) const;
    void InstallVtblC();
    void InstallVtblD();
    Obj86* SelfA();
    Obj86* SelfB();
    Obj86* SelfC();
    Obj86* SelfD();
    void NoopA();
    void NoopB();
    void* GetVfptr() const;
};
DECOMP_OFFSET_ASSERT(Obj86, m_vfptr, 0x00);
DECOMP_OFFSET_ASSERT(Obj86, m_04, 0x04);
DECOMP_OFFSET_ASSERT(Obj86, m_08, 0x08);
DECOMP_OFFSET_ASSERT(Obj86, m_0C, 0x0C);
DECOMP_OFFSET_ASSERT(Obj86, m_q10, 0x10);
DECOMP_OFFSET_ASSERT(Obj86, m_q20, 0x20);
DECOMP_OFFSET_ASSERT(Obj86, m_q30, 0x30);
DECOMP_OFFSET_ASSERT(Obj86, m_60, 0x60);
DECOMP_OFFSET_ASSERT(Obj86, m_64, 0x64);

// Indexed table lookup: a base pointer at +0x00, a byte index array and a
// 16-byte element destination.
struct Table {
    Quad* m_base;       // +0x00

    void CopyIndexed(const u8* indices, int count, Quad* dst);
};
DECOMP_OFFSET_ASSERT(Table, m_base, 0x00);

// Sixteen consecutive floats, filled from a 4-float source by broadcasting
// each component over four floats.
struct Floats16 {
    float f[16];

    Floats16* BroadcastFrom(const float* src);
};
DECOMP_SIZE_ASSERT(Floats16, 0x40);

// A 4-float destination whose multiply keeps a single float accumulator.
struct Mat4 {
    float v[4];

    void Mul(const float* a, const float* m);
};
DECOMP_SIZE_ASSERT(Mat4, 0x10);

// TLS-backed allocator used by the scalar deleting destructors: the TLS
// index global feeds TlsGetValue, whose block holds the allocator at +0x2C.
extern "C" u32 g_AJ_TlsIndex;                 // 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(u32 index);

// Heap allocator interface; only the vtable slot positions matter here.
struct Allocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* p, int size);            // +0x08
    virtual void Slot3();
    virtual void Deallocate(void* p, int size);      // +0x10
};

// The process-wide allocator instance used by the non-parameterised release.
extern "C" Allocator g_AJ_Alloc;   // 0x00c9d034

// 16-byte-stride span: data pointer, spare word, tagged element count.
struct Span16 {
    void* m_data;       // +0x00
    u32 m_04;           // +0x04
    s32 m_size;         // +0x08

    void Release(Allocator* a);
    void ReleaseGlobal();
};
DECOMP_OFFSET_ASSERT(Span16, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Span16, m_04, 0x04);
DECOMP_OFFSET_ASSERT(Span16, m_size, 0x08);

struct TlsBlock {
    u8 m_pad00[0x2C];    // +0x00..+0x2B
    Allocator* m_alloc; // +0x2C
};
DECOMP_OFFSET_ASSERT(TlsBlock, m_alloc, 0x2C);

// Destructor-only object: vtable at +0x00.
struct DtorObj {
    void* m_vfptr;      // +0x00

    DtorObj* Destroy4(char flags);
    DtorObj* Destroy12(char flags);
};
DECOMP_OFFSET_ASSERT(DtorObj, m_vfptr, 0x00);

// TLS heap block with a bump pointer (+0x0C) between a limit (+0x08) and an
// end (+0x10); +0x14 holds the last released block.
struct TlsHeap {
    u8 m_pad00[0x08];    // +0x00..+0x07
    s32 m_limit;        // +0x08
    u32 m_bump;         // +0x0C
    u32 m_end;          // +0x10
    u32 m_last;         // +0x14

    void Shrink(void* p, u32 size);
    void* Allocate(u32 size);
};
DECOMP_OFFSET_ASSERT(TlsHeap, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(TlsHeap, m_bump, 0x0C);
DECOMP_OFFSET_ASSERT(TlsHeap, m_end, 0x10);
DECOMP_OFFSET_ASSERT(TlsHeap, m_last, 0x14);

extern "C" void* __cdecl FUN_005a25a0(int size);   // 0x005a25a0

// Releases a heap block through the TLS allocator (no-op on null).
extern "C" void __cdecl FUN_00865800(void* p);   // 0x00865800

// Free helpers.
extern "C" void __cdecl FUN_0086b770(Quad4* dst, const Quad4* src);          // 0x0086b770
extern "C" void __cdecl FUN_00865a70(float* dst, const float* src);          // 0x00865a70
extern "C" void __cdecl FUN_00865ea0(float* dst, const float* src);          // 0x00865ea0
extern "C" void __cdecl FUN_00871070(float* dst, const float* src);          // 0x00871070
extern "C" void __cdecl FUN_008718f0(float* dst, const float* src);          // 0x008718f0
extern "C" void __cdecl FUN_00865500(float* out, const float* a, const float* b);  // 0x00865500
extern "C" void __cdecl FUN_00865540(float* out, const u8* flags, const float* a, const float* b);  // 0x00865540
extern "C" double g_AJ_Zero;                                                 // 0x00c56d58
extern "C" void __cdecl FUN_008658e0(float* out, const float* a, const float* m);  // 0x008658e0
extern "C" void __cdecl FUN_00865c00(float* out, const float* a, const float* m);  // 0x00865c00
extern "C" void __cdecl FUN_0086b6a0(float* out, const float* a, const float* m);  // 0x0086b6a0

} // namespace exe_aj
