#ifndef DECOMP_EXE_W52_LEAVES_H
#define DECOMP_EXE_W52_LEAVES_H

#include "decomp_macros.h"

extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(u32 dwTlsIndex);
}

namespace w52_leaves {

// Per-thread bump heap header (SpinTires.exe TLS slot 0x00cba834).
struct TlsHeap {
    u8 m_pad00[0x08];   // +0x00..+0x07
    s32 m_limit;        // +0x08
    u32 m_bump;         // +0x0C
    u32 m_end;          // +0x10
    u32 m_last;         // +0x14

    void* Allocate(u32 size);   // 0x005a25a0
    void Shrink(void* p, u32 size); // 0x005a27d0
};
DECOMP_SIZE_ASSERT(TlsHeap, 0x18);
DECOMP_OFFSET_ASSERT(TlsHeap, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(TlsHeap, m_bump, 0x0C);
DECOMP_OFFSET_ASSERT(TlsHeap, m_end, 0x10);
DECOMP_OFFSET_ASSERT(TlsHeap, m_last, 0x14);

struct TlsBlock {
    u8 m_pad00[0x2C];   // +0x00..+0x2B
    void* m_alloc;      // +0x2C
};
DECOMP_SIZE_ASSERT(TlsBlock, 0x30);
DECOMP_OFFSET_ASSERT(TlsBlock, m_alloc, 0x2C);

// Local bump-backed dynamic array header (hkLocalArray<T>).
struct LocalSpan20 {
    void* m_data;       // +0x00
    u32 m_size;         // +0x04
    s32 m_capacity;     // +0x08
    void* m_localBuf;   // +0x0C
    u32 m_localCap;     // +0x10
};
DECOMP_SIZE_ASSERT(LocalSpan20, 0x14);
DECOMP_OFFSET_ASSERT(LocalSpan20, m_data, 0x00);
DECOMP_OFFSET_ASSERT(LocalSpan20, m_size, 0x04);
DECOMP_OFFSET_ASSERT(LocalSpan20, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(LocalSpan20, m_localBuf, 0x0C);
DECOMP_OFFSET_ASSERT(LocalSpan20, m_localCap, 0x10);

struct AllocVtbl {
    u8 m_pad00[0x10];   // +0x00..+0x0F
    void (__thiscall* m_free)(void* self, void* p, u32 size); // +0x10
};
DECOMP_OFFSET_ASSERT(AllocVtbl, m_free, 0x10);

struct AllocObj {
    AllocVtbl* m_vtbl;  // +0x00

    __forceinline void Deallocate(void* p, u32 size) {
        m_vtbl->m_free(this, p, size);
    }
};
DECOMP_SIZE_ASSERT(AllocObj, 0x04);
DECOMP_OFFSET_ASSERT(AllocObj, m_vtbl, 0x00);

// 12-byte capacity-flagged array header (hkArray<T>).
struct CapVec12 {
    void* m_data;       // +0x00
    u32 m_size;         // +0x04
    u32 m_capacity;     // +0x08
};
DECOMP_SIZE_ASSERT(CapVec12, 0x0C);
DECOMP_OFFSET_ASSERT(CapVec12, m_data, 0x00);
DECOMP_OFFSET_ASSERT(CapVec12, m_size, 0x04);
DECOMP_OFFSET_ASSERT(CapVec12, m_capacity, 0x08);

// 24-byte outer entry with embedded CapVec12 at +0x0C.
struct OuterEntry24 {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    CapVec12 m_inner;   // +0x0C..+0x17
};
DECOMP_SIZE_ASSERT(OuterEntry24, 0x18);
DECOMP_OFFSET_ASSERT(OuterEntry24, m_inner, 0x0C);

template<int INNER_SIZE, int TAG>
struct DestroyNested12 {
    CapVec12* m_elems;  // +0x00
    u32 m_count;        // +0x04
    u32 m_cap;          // +0x08

    void __fastcall Destroy();
};
typedef DestroyNested12<20, 0> DestroyNested12_20;
DECOMP_SIZE_ASSERT(DestroyNested12_20, 0x0C);
DECOMP_OFFSET_ASSERT(DestroyNested12_20, m_elems, 0x00);
DECOMP_OFFSET_ASSERT(DestroyNested12_20, m_count, 0x04);
DECOMP_OFFSET_ASSERT(DestroyNested12_20, m_cap, 0x08);

struct DestroyNested24 {
    OuterEntry24* m_elems; // +0x00
    u32 m_count;           // +0x04
    u32 m_cap;             // +0x08

    void Destroy(AllocObj* alloc);
};
DECOMP_SIZE_ASSERT(DestroyNested24, 0x0C);
DECOMP_OFFSET_ASSERT(DestroyNested24, m_elems, 0x00);
DECOMP_OFFSET_ASSERT(DestroyNested24, m_count, 0x04);
DECOMP_OFFSET_ASSERT(DestroyNested24, m_cap, 0x08);

// 16-byte record pushed with default-zeroed fields.
struct Rec16Init {
    u32 m_00;           // +0x00
    u16 m_04;           // +0x04
    u16 m_06;           // +0x06
    u32 m_08;           // +0x08
    u32 m_0C;           // +0x0C
};
DECOMP_SIZE_ASSERT(Rec16Init, 0x10);
DECOMP_OFFSET_ASSERT(Rec16Init, m_00, 0x00);
DECOMP_OFFSET_ASSERT(Rec16Init, m_04, 0x04);
DECOMP_OFFSET_ASSERT(Rec16Init, m_06, 0x06);
DECOMP_OFFSET_ASSERT(Rec16Init, m_08, 0x08);
DECOMP_OFFSET_ASSERT(Rec16Init, m_0C, 0x0C);

struct Push16Vec {
    u8* m_data;         // +0x00
    s32 m_count;        // +0x04
    u32 m_cap;          // +0x08

    Rec16Init* Push();
};
DECOMP_SIZE_ASSERT(Push16Vec, 0x0C);
DECOMP_OFFSET_ASSERT(Push16Vec, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Push16Vec, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Push16Vec, m_cap, 0x08);

struct Elem16Zero {
    u32 m_00;           // +0x00
    u32 m_04;           // +0x04
    u32 m_08;           // +0x08
    u32 m_0C;           // +0x0C
};
DECOMP_SIZE_ASSERT(Elem16Zero, 0x10);
DECOMP_OFFSET_ASSERT(Elem16Zero, m_00, 0x00);
DECOMP_OFFSET_ASSERT(Elem16Zero, m_04, 0x04);
DECOMP_OFFSET_ASSERT(Elem16Zero, m_08, 0x08);
DECOMP_OFFSET_ASSERT(Elem16Zero, m_0C, 0x0C);

template<int Scale, int Tag>
struct TlsBumpGrow {
    static void* Grow(int n);
};

// ---------------------------------------------------------------------------
// Part B: Havok constraint data constructors (0x007a0cc0..0x007a27b0).
// ---------------------------------------------------------------------------
struct Vec4Unaligned {
    float x;
    float y;
    float z;
    float w;
};
DECOMP_SIZE_ASSERT(Vec4Unaligned, 0x10);
DECOMP_OFFSET_ASSERT(Vec4Unaligned, x, 0x00);
DECOMP_OFFSET_ASSERT(Vec4Unaligned, y, 0x04);
DECOMP_OFFSET_ASSERT(Vec4Unaligned, z, 0x08);
DECOMP_OFFSET_ASSERT(Vec4Unaligned, w, 0x0C);

struct __declspec(align(16)) HkVec4 {
    float x;
    float y;
    float z;
    float w;

    float& operator()(int i) { return (&x)[i]; }
    const float& operator()(int i) const { return (&x)[i]; }

    __forceinline void setMul4(float s, const HkVec4& v) {
        float* d = &x;
        const float* p = &v.x;
        for (int i = 0; i < 4; ++i)
            d[i] = p[i] * s;
    }

    __forceinline void setMul4r(float s, const HkVec4& v) {
        x = s * v.x;
        y = s * v.y;
        z = s * v.z;
        w = s * v.w;
    }

    __forceinline void addScalarR(float s) {
        x = s + x;
        y = y + s;
        z = z + s;
        w = w + s;
    }

    __forceinline void setAdd4(const HkVec4& a, const HkVec4& b) {
        x = a.x + b.x;
        y = a.y + b.y;
        z = a.z + b.z;
        w = a.w + b.w;
    }

    __forceinline void add4(const HkVec4& a) {
        x += a.x;
        y += a.y;
        z += a.z;
        w += a.w;
    }

    __forceinline void setNeg4(const HkVec4& a) {
        x = -a.x;
        y = -a.y;
        z = -a.z;
        w = -a.w;
    }
};
DECOMP_SIZE_ASSERT(HkVec4, 0x10);
DECOMP_OFFSET_ASSERT(HkVec4, x, 0x00);
DECOMP_OFFSET_ASSERT(HkVec4, y, 0x04);
DECOMP_OFFSET_ASSERT(HkVec4, z, 0x08);
DECOMP_OFFSET_ASSERT(HkVec4, w, 0x0C);

struct __declspec(align(16)) HkAabb {
    HkVec4 m_min;       // +0x00..+0x0F
    HkVec4 m_max;       // +0x10..+0x1F
};
DECOMP_SIZE_ASSERT(HkAabb, 0x20);
DECOMP_OFFSET_ASSERT(HkAabb, m_min, 0x00);
DECOMP_OFFSET_ASSERT(HkAabb, m_max, 0x10);

struct SolverBody {
    HkVec4 m_00;        // +0x00..+0x0F
    HkVec4 m_linVel;    // +0x10..+0x1F
    HkVec4 m_angVel;    // +0x20..+0x2F
    HkVec4 m_invInertia;// +0x30..+0x3F (w = invMass)
};
DECOMP_SIZE_ASSERT(SolverBody, 0x40);
DECOMP_OFFSET_ASSERT(SolverBody, m_linVel, 0x10);
DECOMP_OFFSET_ASSERT(SolverBody, m_angVel, 0x20);
DECOMP_OFFSET_ASSERT(SolverBody, m_invInertia, 0x30);

struct JacBilateral1 {
    HkVec4 m_lin;       // +0x00..+0x0F (w = rhs)
    HkVec4 m_angA;      // +0x10..+0x1F (w = invEffMass)
    HkVec4 m_angB;      // +0x20..+0x2F
};
DECOMP_SIZE_ASSERT(JacBilateral1, 0x30);
DECOMP_OFFSET_ASSERT(JacBilateral1, m_lin, 0x00);
DECOMP_OFFSET_ASSERT(JacBilateral1, m_angA, 0x10);
DECOMP_OFFSET_ASSERT(JacBilateral1, m_angB, 0x20);

struct JacBilateral2 {
    HkVec4 m_linA;      // +0x00..+0x0F (w = rhs)
    HkVec4 m_linB;      // +0x10..+0x1F
    HkVec4 m_angA;      // +0x20..+0x2F (w = invEffMass)
    HkVec4 m_angB;      // +0x30..+0x3F
};
DECOMP_SIZE_ASSERT(JacBilateral2, 0x40);
DECOMP_OFFSET_ASSERT(JacBilateral2, m_linA, 0x00);
DECOMP_OFFSET_ASSERT(JacBilateral2, m_linB, 0x10);
DECOMP_OFFSET_ASSERT(JacBilateral2, m_angA, 0x20);
DECOMP_OFFSET_ASSERT(JacBilateral2, m_angB, 0x30);

struct HkRot3 {
    HkVec4 m_col0;      // +0x00..+0x0F
    HkVec4 m_col1;      // +0x10..+0x1F
    HkVec4 m_col2;      // +0x20..+0x2F

    void setRotated(const HkVec4& q, const HkRot3& m);
};
DECOMP_SIZE_ASSERT(HkRot3, 0x30);
DECOMP_OFFSET_ASSERT(HkRot3, m_col0, 0x00);
DECOMP_OFFSET_ASSERT(HkRot3, m_col1, 0x10);
DECOMP_OFFSET_ASSERT(HkRot3, m_col2, 0x20);

struct HkMat3U {
    Vec4Unaligned m_col0; // +0x00..+0x0F
    Vec4Unaligned m_col1; // +0x10..+0x1F
    Vec4Unaligned m_col2; // +0x20..+0x2F

    void setMulInvA(const HkMat3U& a, const HkMat3U& b);
    void setMulInvB(const HkMat3U& a, const HkMat3U& b);
    void setMulInvDot(const HkMat3U& a, const HkMat3U& b);
};
DECOMP_SIZE_ASSERT(HkMat3U, 0x30);
DECOMP_OFFSET_ASSERT(HkMat3U, m_col0, 0x00);
DECOMP_OFFSET_ASSERT(HkMat3U, m_col1, 0x10);
DECOMP_OFFSET_ASSERT(HkMat3U, m_col2, 0x20);

struct HkMotionState {
    HkMat3U m_rot;        // +0x00..+0x2F
    Vec4Unaligned m_30;   // +0x30..+0x3F
    Vec4Unaligned m_40;   // +0x40..+0x4F
    Vec4Unaligned m_50;   // +0x50..+0x5F
    Vec4Unaligned m_60;   // +0x60..+0x6F
    Vec4Unaligned m_70;   // +0x70..+0x7F
    Vec4Unaligned m_80;   // +0x80..+0x8F
    Vec4Unaligned m_90;   // +0x90..+0x9F
};
DECOMP_SIZE_ASSERT(HkMotionState, 0xA0);
DECOMP_OFFSET_ASSERT(HkMotionState, m_30, 0x30);
DECOMP_OFFSET_ASSERT(HkMotionState, m_40, 0x40);
DECOMP_OFFSET_ASSERT(HkMotionState, m_50, 0x50);
DECOMP_OFFSET_ASSERT(HkMotionState, m_60, 0x60);
DECOMP_OFFSET_ASSERT(HkMotionState, m_70, 0x70);
DECOMP_OFFSET_ASSERT(HkMotionState, m_80, 0x80);
DECOMP_OFFSET_ASSERT(HkMotionState, m_90, 0x90);

struct HkQTransform {
    Vec4Unaligned m_rot; // +0x00..+0x0F
    Vec4Unaligned m_pos; // +0x10..+0x1F

    void setInverse(const HkQTransform& t);
};
DECOMP_SIZE_ASSERT(HkQTransform, 0x20);
DECOMP_OFFSET_ASSERT(HkQTransform, m_rot, 0x00);
DECOMP_OFFSET_ASSERT(HkQTransform, m_pos, 0x10);

struct HkBlockMat2x2 {
    HkRot3 m_00;        // +0x00..+0x2F
    HkRot3 m_01;        // +0x30..+0x5F
    HkRot3 m_10;        // +0x60..+0x8F
    HkRot3 m_11;        // +0x90..+0xBF
};
DECOMP_SIZE_ASSERT(HkBlockMat2x2, 0xC0);
DECOMP_OFFSET_ASSERT(HkBlockMat2x2, m_00, 0x00);
DECOMP_OFFSET_ASSERT(HkBlockMat2x2, m_01, 0x30);
DECOMP_OFFSET_ASSERT(HkBlockMat2x2, m_10, 0x60);
DECOMP_OFFSET_ASSERT(HkBlockMat2x2, m_11, 0x90);

struct HkVec4Pair {
    Vec4Unaligned m_v0; // +0x00..+0x0F
    Vec4Unaligned m_v1; // +0x10..+0x1F

    void setMul(const HkBlockMat2x2& a, const HkVec4Pair& b);
};
DECOMP_SIZE_ASSERT(HkVec4Pair, 0x20);
DECOMP_OFFSET_ASSERT(HkVec4Pair, m_v0, 0x00);
DECOMP_OFFSET_ASSERT(HkVec4Pair, m_v1, 0x10);

struct HkBodyRotPtr {
    u8 m_pad00[0x50];   // +0x00..+0x4F
    HkRot3* m_rot;      // +0x50
};
DECOMP_OFFSET_ASSERT(HkBodyRotPtr, m_rot, 0x50);

struct HkVelPair {
    Vec4Unaligned m_lin; // +0x00..+0x0F
    Vec4Unaligned m_ang; // +0x10..+0x1F
};
DECOMP_SIZE_ASSERT(HkVelPair, 0x20);
DECOMP_OFFSET_ASSERT(HkVelPair, m_lin, 0x00);
DECOMP_OFFSET_ASSERT(HkVelPair, m_ang, 0x10);

struct HkCrossVel {
    u8 m_pad00[0x20];   // +0x00..+0x1F
    Vec4Unaligned m_vA; // +0x20..+0x2F
    Vec4Unaligned m_vB; // +0x30..+0x3F

    void Apply(u32 p0, u32 p1, const HkBodyRotPtr* bodyA, HkVelPair* outA, const HkBodyRotPtr* bodyB, HkVelPair* outB) const;
};
DECOMP_OFFSET_ASSERT(HkCrossVel, m_vA, 0x20);
DECOMP_OFFSET_ASSERT(HkCrossVel, m_vB, 0x30);

struct HkLerp4 {
    u8 m_pad00[0x20];   // +0x00..+0x1F
    float m_t;          // +0x20

    void Apply(u32 p0, u32 p1, u32 p2, HkVelPair* a, u32 p4, HkVelPair* b) const;
};
DECOMP_OFFSET_ASSERT(HkLerp4, m_t, 0x20);

// Havok hkpMotion layout (rotation at +0x10, COM at +0x60, invInertia/invMass at +0xC0,
// linearVelocity at +0xD0, angularVelocity at +0xE0).
struct HkpMotion {
    u8 m_pad00[0x10];            // +0x00..+0x0F
    HkRot3 m_rot;                // +0x10..+0x3F
    u8 m_pad40[0x20];            // +0x40..+0x5F
    Vec4Unaligned m_centerOfMass;// +0x60..+0x6F
    u8 m_pad70[0x50];            // +0x70..+0xBF
    Vec4Unaligned m_invInertia;  // +0xC0..+0xCF (w = invMass at +0xCC)
    Vec4Unaligned m_linVel;      // +0xD0..+0xDF
    Vec4Unaligned m_angVel;      // +0xE0..+0xEF

    void applyPointImpulseSphereA(const Vec4Unaligned& imp, const Vec4Unaligned& p);
    void applyPointImpulseSphereB(const Vec4Unaligned& imp, const Vec4Unaligned& p);
    void getProjPointVelFixed(const Vec4Unaligned& p, const Vec4Unaligned& normal, float& velOut, float& invVirtMassOut) const;
    void getProjPointVelSphere(const Vec4Unaligned& p, const Vec4Unaligned& normal, float& velOut, float& invVirtMassOut) const;
    void getProjPointVelSphereInertia(const Vec4Unaligned& p, const Vec4Unaligned& normal, float& velOut, float& invVirtMassOut) const;
    void applyAngularImpulseBox(const Vec4Unaligned& imp);
    void applyPointImpulseBox(const Vec4Unaligned& imp, const Vec4Unaligned& p);
    void getProjPointVelBox(const Vec4Unaligned& p, const Vec4Unaligned& normal, float& velOut, float& invVirtMassOut) const;
};
DECOMP_SIZE_ASSERT(HkpMotion, 0xF0);
DECOMP_OFFSET_ASSERT(HkpMotion, m_rot, 0x10);
DECOMP_OFFSET_ASSERT(HkpMotion, m_centerOfMass, 0x60);
DECOMP_OFFSET_ASSERT(HkpMotion, m_invInertia, 0xC0);
DECOMP_OFFSET_ASSERT(HkpMotion, m_linVel, 0xD0);
DECOMP_OFFSET_ASSERT(HkpMotion, m_angVel, 0xE0);

struct HkTransform {
    HkRot3 m_rot;       // +0x00..+0x2F
    HkVec4 m_trans;     // +0x30..+0x3F
};
DECOMP_SIZE_ASSERT(HkTransform, 0x40);
DECOMP_OFFSET_ASSERT(HkTransform, m_rot, 0x00);
DECOMP_OFFSET_ASSERT(HkTransform, m_trans, 0x30);

struct HkpConstraintDataA {
    void* m_vtbl;         // +0x00
    u16 m_memSizeAndFlags;// +0x04
    u16 m_referenceCount; // +0x06
    u32 m_userData;       // +0x08
    u32 m_pad0C;          // +0x0C
    u16 m_atomsType;      // +0x10
    u8 m_pad12[0x0E];     // +0x12..+0x1F
    HkTransform m_tA;     // +0x20..+0x5F
    HkTransform m_tB;     // +0x60..+0x9F
    u16 m_a0;             // +0xA0
    u8 m_a2;              // +0xA2
    u8 m_padA3[0x0D];     // +0xA3..+0xAF

    HkpConstraintDataA();
};
DECOMP_SIZE_ASSERT(HkpConstraintDataA, 0xB0);
DECOMP_OFFSET_ASSERT(HkpConstraintDataA, m_referenceCount, 0x06);
DECOMP_OFFSET_ASSERT(HkpConstraintDataA, m_userData, 0x08);
DECOMP_OFFSET_ASSERT(HkpConstraintDataA, m_atomsType, 0x10);
DECOMP_OFFSET_ASSERT(HkpConstraintDataA, m_tA, 0x20);
DECOMP_OFFSET_ASSERT(HkpConstraintDataA, m_tB, 0x60);
DECOMP_OFFSET_ASSERT(HkpConstraintDataA, m_a0, 0xA0);
DECOMP_OFFSET_ASSERT(HkpConstraintDataA, m_a2, 0xA2);

struct HkpConstraintDataB {
    void* m_vtbl;         // +0x00
    u16 m_memSizeAndFlags;// +0x04
    u16 m_referenceCount; // +0x06
    u32 m_userData;       // +0x08
    u32 m_pad0C;          // +0x0C
    u16 m_atomsType;      // +0x10
    u8 m_pad12[0x0E];     // +0x12..+0x1F
    HkTransform m_tA;     // +0x20..+0x5F
    HkTransform m_tB;     // +0x60..+0x9F
    u16 m_a0;             // +0xA0
    u16 m_padA2;          // +0xA2
    float m_a4;           // +0xA4
    u8 m_a8;              // +0xA8
    u8 m_a9;              // +0xA9
    u8 m_aa;              // +0xAA
    u8 m_ab;              // +0xAB
    u32 m_padAC;          // +0xAC

    HkpConstraintDataB();
};
DECOMP_SIZE_ASSERT(HkpConstraintDataB, 0xB0);
DECOMP_OFFSET_ASSERT(HkpConstraintDataB, m_tA, 0x20);
DECOMP_OFFSET_ASSERT(HkpConstraintDataB, m_tB, 0x60);
DECOMP_OFFSET_ASSERT(HkpConstraintDataB, m_a0, 0xA0);
DECOMP_OFFSET_ASSERT(HkpConstraintDataB, m_a4, 0xA4);
DECOMP_OFFSET_ASSERT(HkpConstraintDataB, m_a8, 0xA8);
DECOMP_OFFSET_ASSERT(HkpConstraintDataB, m_ab, 0xAB);

struct HkpConstraintDataC {
    void* m_vtbl;         // +0x00
    u16 m_memSizeAndFlags;// +0x04
    u16 m_referenceCount; // +0x06
    u32 m_userData;       // +0x08
    u32 m_pad0C;          // +0x0C
    u16 m_atomsType;      // +0x10
    u8 m_pad12[0x0E];     // +0x12..+0x1F
    HkRot3 m_rotA;        // +0x20..+0x4F
    HkRot3 m_rotB;        // +0x50..+0x7F
    u16 m_80;             // +0x80
    u8 m_82;              // +0x82
    u8 m_83;              // +0x83
    u8 m_pad84[0x0C];     // +0x84..+0x8F

    HkpConstraintDataC();
};
DECOMP_SIZE_ASSERT(HkpConstraintDataC, 0x90);
DECOMP_OFFSET_ASSERT(HkpConstraintDataC, m_rotA, 0x20);
DECOMP_OFFSET_ASSERT(HkpConstraintDataC, m_rotB, 0x50);
DECOMP_OFFSET_ASSERT(HkpConstraintDataC, m_80, 0x80);
DECOMP_OFFSET_ASSERT(HkpConstraintDataC, m_82, 0x82);
DECOMP_OFFSET_ASSERT(HkpConstraintDataC, m_83, 0x83);

struct HkpConstraintDataD {
    void* m_vtbl;         // +0x00
    u16 m_memSizeAndFlags;// +0x04
    u16 m_referenceCount; // +0x06
    u32 m_userData;       // +0x08
    u32 m_pad0C;          // +0x0C
    u16 m_atomsType;      // +0x10
    u8 m_pad12[0x0E];     // +0x12..+0x1F
    HkRot3 m_rotA;        // +0x20..+0x4F
    HkRot3 m_rotB;        // +0x50..+0x7F
    u16 m_80;             // +0x80
    u8 m_82;              // +0x82
    u8 m_83;              // +0x83
    float m_84;           // +0x84
    float m_88;           // +0x88
    float m_8C;           // +0x8C
    u16 m_90;             // +0x90
    u8 m_92;              // +0x92
    u8 m_pad93[0x0D];     // +0x93..+0x9F

    HkpConstraintDataD();
};
DECOMP_SIZE_ASSERT(HkpConstraintDataD, 0xA0);
DECOMP_OFFSET_ASSERT(HkpConstraintDataD, m_rotA, 0x20);
DECOMP_OFFSET_ASSERT(HkpConstraintDataD, m_rotB, 0x50);
DECOMP_OFFSET_ASSERT(HkpConstraintDataD, m_80, 0x80);
DECOMP_OFFSET_ASSERT(HkpConstraintDataD, m_84, 0x84);
DECOMP_OFFSET_ASSERT(HkpConstraintDataD, m_8C, 0x8C);
DECOMP_OFFSET_ASSERT(HkpConstraintDataD, m_90, 0x90);
DECOMP_OFFSET_ASSERT(HkpConstraintDataD, m_92, 0x92);

} // namespace w52_leaves

#endif // DECOMP_EXE_W52_LEAVES_H
