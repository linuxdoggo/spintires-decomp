#pragma once

#include "decomp_macros.h"

namespace w51_leaves8c {

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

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
DECOMP_OFFSET_ASSERT(Vec4Unaligned, w, 0x0c);

__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
    float w;

    __forceinline void setMul4(const Vec4Unaligned& a, float r) {
        x = a.x * r;
        y = a.y * r;
        z = a.z * r;
        w = a.w * r;
    }
    __forceinline void setMul4r(float r, const Vec4Unaligned& a) {
        x = r * a.x;
        y = r * a.y;
        z = r * a.z;
        w = r * a.w;
    }
};
DECOMP_SIZE_ASSERT(Vec4, 0x10);
DECOMP_OFFSET_ASSERT(Vec4, x, 0x00);
DECOMP_OFFSET_ASSERT(Vec4, y, 0x04);
DECOMP_OFFSET_ASSERT(Vec4, z, 0x08);
DECOMP_OFFSET_ASSERT(Vec4, w, 0x0c);

struct Mat3 {
    Vec4Unaligned c0;
    Vec4Unaligned c1;
    Vec4Unaligned c2;

    void MulVec(const Vec4Unaligned* v, Vec4Unaligned* out) const;
    void SetMulA(const Mat3* b, const Mat3* a);
    void SetMulB(const Mat3* b, const Mat3* a);
};
DECOMP_SIZE_ASSERT(Mat3, 0x30);
DECOMP_OFFSET_ASSERT(Mat3, c0, 0x00);
DECOMP_OFFSET_ASSERT(Mat3, c1, 0x10);
DECOMP_OFFSET_ASSERT(Mat3, c2, 0x20);

struct QTransform {
    Vec4Unaligned m_rot;
    Vec4Unaligned m_pos;

    void SetMulA(const QTransform* a, const QTransform* b);
    void SetMulB(const QTransform* a, const QTransform* b);
};
DECOMP_SIZE_ASSERT(QTransform, 0x20);
DECOMP_OFFSET_ASSERT(QTransform, m_rot, 0x00);
DECOMP_OFFSET_ASSERT(QTransform, m_pos, 0x10);

struct Quat {
    float x;
    float y;
    float z;
    float w;

    void SetMulInvA(const Quat* a, const Quat* b);
    void SetMulInvB(const Quat* a, const Quat* b);
};
DECOMP_SIZE_ASSERT(Quat, 0x10);
DECOMP_OFFSET_ASSERT(Quat, x, 0x00);
DECOMP_OFFSET_ASSERT(Quat, y, 0x04);
DECOMP_OFFSET_ASSERT(Quat, z, 0x08);
DECOMP_OFFSET_ASSERT(Quat, w, 0x0c);

struct Vec6 {
    Vec4Unaligned v0;
    Vec4Unaligned v1;
};
DECOMP_SIZE_ASSERT(Vec6, 0x20);
DECOMP_OFFSET_ASSERT(Vec6, v0, 0x00);
DECOMP_OFFSET_ASSERT(Vec6, v1, 0x10);

struct EventItem {
    u32 m_00;
    u32 m_04;
    u32 m_08;
    float m_time;
};
DECOMP_SIZE_ASSERT(EventItem, 0x10);
DECOMP_OFFSET_ASSERT(EventItem, m_time, 0x0c);

struct EventQueue {
    s32 m_count;
    u32 m_04;
    EventItem** m_items;
    EventItem* m_last;

    void Trim(float t);
};
DECOMP_SIZE_ASSERT(EventQueue, 0x10);
DECOMP_OFFSET_ASSERT(EventQueue, m_count, 0x00);
DECOMP_OFFSET_ASSERT(EventQueue, m_items, 0x08);
DECOMP_OFFSET_ASSERT(EventQueue, m_last, 0x0c);

struct Aabb;

struct OrthProj {
    u8 m_pad00[0x20];
    Vec4Unaligned m_v20;

    void AddOrth(const Aabb* a, u32 p1, u32 p2, u32 p3, Vec4Unaligned* out) const;
    void SubOrth(const Aabb* a, u32 p1, u32 p2, u32 p3, u32 p4, Vec4Unaligned* out) const;
};
DECOMP_SIZE_ASSERT(OrthProj, 0x30);
DECOMP_OFFSET_ASSERT(OrthProj, m_v20, 0x20);

struct Mat6 {
    float m[48];

    void Add(const Mat6* rhs);
    void Sub(const Mat6* rhs);
};
DECOMP_SIZE_ASSERT(Mat6, 0xc0);
DECOMP_OFFSET_ASSERT(Mat6, m, 0x00);

struct Aabb {
    Vec4Unaligned minV;
    Vec4Unaligned maxV;
};
DECOMP_SIZE_ASSERT(Aabb, 0x20);
DECOMP_OFFSET_ASSERT(Aabb, minV, 0x00);
DECOMP_OFFSET_ASSERT(Aabb, maxV, 0x10);

struct BoxShapeInit {
    void* m_vfptr;          // +0x00
    u16 m_memSize;          // +0x04
    u16 m_refCount;         // +0x06
    u32 m_userData;         // +0x08
    u32 m_shapeType;        // +0x0c
    Vec4Unaligned m_ext;    // +0x10
    Vec4Unaligned m_center; // +0x20
    Vec4Unaligned m_half;   // +0x30

    BoxShapeInit* Init(const Vec4Unaligned* ext, const Aabb* aabb);
};
DECOMP_SIZE_ASSERT(BoxShapeInit, 0x40);
DECOMP_OFFSET_ASSERT(BoxShapeInit, m_vfptr, 0x00);
DECOMP_OFFSET_ASSERT(BoxShapeInit, m_refCount, 0x06);
DECOMP_OFFSET_ASSERT(BoxShapeInit, m_userData, 0x08);
DECOMP_OFFSET_ASSERT(BoxShapeInit, m_shapeType, 0x0c);
DECOMP_OFFSET_ASSERT(BoxShapeInit, m_ext, 0x10);
DECOMP_OFFSET_ASSERT(BoxShapeInit, m_center, 0x20);
DECOMP_OFFSET_ASSERT(BoxShapeInit, m_half, 0x30);

struct IdentityMat3 {
    Vec4Unaligned c0;
    Vec4Unaligned c1;
    Vec4Unaligned c2;

    __forceinline IdentityMat3();
};
DECOMP_SIZE_ASSERT(IdentityMat3, 0x30);
DECOMP_OFFSET_ASSERT(IdentityMat3, c0, 0x00);
DECOMP_OFFSET_ASSERT(IdentityMat3, c1, 0x10);
DECOMP_OFFSET_ASSERT(IdentityMat3, c2, 0x20);

struct TransformHolderVtbl {
    u32 m_pad[3];           // +0x04 (after vptr at +0x00)
    IdentityMat3 m_rot;     // +0x10
    Vec4Unaligned m_pos;    // +0x40

    TransformHolderVtbl();
    virtual ~TransformHolderVtbl();
};
DECOMP_SIZE_ASSERT(TransformHolderVtbl, 0x50);
DECOMP_OFFSET_ASSERT(TransformHolderVtbl, m_rot, 0x10);
DECOMP_OFFSET_ASSERT(TransformHolderVtbl, m_pos, 0x40);

struct TransformHolderZero {
    void* m_head;           // +0x00
    u32 m_pad[3];           // +0x04
    IdentityMat3 m_rot;     // +0x10
    Vec4Unaligned m_pos;    // +0x40

    TransformHolderZero();
};
DECOMP_SIZE_ASSERT(TransformHolderZero, 0x50);
DECOMP_OFFSET_ASSERT(TransformHolderZero, m_head, 0x00);
DECOMP_OFFSET_ASSERT(TransformHolderZero, m_rot, 0x10);
DECOMP_OFFSET_ASSERT(TransformHolderZero, m_pos, 0x40);

struct ArrayHdr {
    void* m_data;
    s32 m_size;
    u32 m_cap;

    __forceinline ArrayHdr() : m_data(0), m_size(0), m_cap(0x80000000u) {}
};
DECOMP_SIZE_ASSERT(ArrayHdr, 0x0c);
DECOMP_OFFSET_ASSERT(ArrayHdr, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayHdr, m_size, 0x04);
DECOMP_OFFSET_ASSERT(ArrayHdr, m_cap, 0x08);

struct ChassisParams {
    float m_f[23];
};
DECOMP_SIZE_ASSERT(ChassisParams, 0x5c);

struct VehicleChassis {
    u16 m_memSize;          // +0x04 (after vptr at +0x00)
    u16 m_refCount;         // +0x06
    u32 m_pad08[2];         // +0x08
    Vec4Unaligned m_v10;    // +0x10
    u8 m_flag20;            // +0x20
    u8 m_pad21[15];         // +0x21
    ChassisParams m_params; // +0x30..+0x88
    ArrayHdr m_arr8c;       // +0x8c
    ArrayHdr m_arr98;       // +0x98
    u8 m_padA4[0xdc];       // +0xa4..+0x17f
    Vec4Unaligned m_v180;   // +0x180
    u8 m_flag190;           // +0x190
    u8 m_pad191[3];         // +0x191

    VehicleChassis();
    virtual ~VehicleChassis();
};
DECOMP_SIZE_ASSERT(VehicleChassis, 0x194);
DECOMP_OFFSET_ASSERT(VehicleChassis, m_refCount, 0x06);
DECOMP_OFFSET_ASSERT(VehicleChassis, m_v10, 0x10);
DECOMP_OFFSET_ASSERT(VehicleChassis, m_flag20, 0x20);
DECOMP_OFFSET_ASSERT(VehicleChassis, m_params, 0x30);
DECOMP_OFFSET_ASSERT(VehicleChassis, m_arr8c, 0x8c);
DECOMP_OFFSET_ASSERT(VehicleChassis, m_arr98, 0x98);
DECOMP_OFFSET_ASSERT(VehicleChassis, m_v180, 0x180);
DECOMP_OFFSET_ASSERT(VehicleChassis, m_flag190, 0x190);

struct BodyInertia {
    u8 m_pad00[0x30];       // +0x00
    Vec4Unaligned m_invI;   // +0x30 (x,y,z = invInertia diag, w = invMass)
};
DECOMP_SIZE_ASSERT(BodyInertia, 0x40);
DECOMP_OFFSET_ASSERT(BodyInertia, m_invI, 0x30);

struct JacDiag {
    Vec4Unaligned m_v0;     // +0x00
    Vec4Unaligned m_v1;     // +0x10
    Vec4Unaligned m_v2;     // +0x20

    float EvalNoMass(const BodyInertia* a, const BodyInertia* b) const;
    float EvalWithMass(const BodyInertia* a, const BodyInertia* b) const;
};
DECOMP_SIZE_ASSERT(JacDiag, 0x30);
DECOMP_OFFSET_ASSERT(JacDiag, m_v0, 0x00);
DECOMP_OFFSET_ASSERT(JacDiag, m_v1, 0x10);
DECOMP_OFFSET_ASSERT(JacDiag, m_v2, 0x20);

struct ImpulseBody {
    u8 m_pad00[0x5c];       // +0x00
    float m_scale5c;        // +0x5c
    u8 m_pad60[0x30];       // +0x60
    Vec4Unaligned m_vec90;  // +0x90
};
DECOMP_SIZE_ASSERT(ImpulseBody, 0xa0);
DECOMP_OFFSET_ASSERT(ImpulseBody, m_scale5c, 0x5c);
DECOMP_OFFSET_ASSERT(ImpulseBody, m_vec90, 0x90);

} // namespace w51_leaves8c
