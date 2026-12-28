#ifndef DECOMP_EXE_HK_AABB_QUERY_H
#define DECOMP_EXE_HK_AABB_QUERY_H

#include "decomp_macros.h"

namespace hk_aabb {

struct HkVec4 {
    float x;
    float y;
    float z;
    float w;
};
DECOMP_SIZE_ASSERT(HkVec4, 0x10);
DECOMP_OFFSET_ASSERT(HkVec4, x, 0x00);
DECOMP_OFFSET_ASSERT(HkVec4, y, 0x04);
DECOMP_OFFSET_ASSERT(HkVec4, z, 0x08);
DECOMP_OFFSET_ASSERT(HkVec4, w, 0x0c);

struct HkAabb {
    HkVec4 m_min;
    HkVec4 m_max;
};
DECOMP_SIZE_ASSERT(HkAabb, 0x20);
DECOMP_OFFSET_ASSERT(HkAabb, m_min, 0x00);
DECOMP_OFFSET_ASSERT(HkAabb, m_max, 0x10);

struct HkAabbQuery {
    int m_pad0;
    int m_valid;
    int m_pad8;
    int m_padc;
    HkAabb m_aabb;
};
DECOMP_SIZE_ASSERT(HkAabbQuery, 0x30);
DECOMP_OFFSET_ASSERT(HkAabbQuery, m_valid, 0x04);
DECOMP_OFFSET_ASSERT(HkAabbQuery, m_aabb, 0x10);

struct HkAabbPair10 {
    int m_pad0[4];
    HkAabb m_left;
    int m_pad30[8];
    HkAabb m_right;
};
DECOMP_OFFSET_ASSERT(HkAabbPair10, m_left, 0x10);
DECOMP_OFFSET_ASSERT(HkAabbPair10, m_right, 0x50);

struct HkAabbPair00 {
    HkAabb m_left;
    int m_pad20[8];
    HkAabb m_right;
};
DECOMP_OFFSET_ASSERT(HkAabbPair00, m_left, 0x00);
DECOMP_OFFSET_ASSERT(HkAabbPair00, m_right, 0x40);

static __forceinline int hkCmpLE(const HkVec4& a, const HkVec4& b) {
    return (a.x <= b.x ? 1 : 0)
         | (a.y <= b.y ? 2 : 0)
         | (a.z <= b.z ? 4 : 0)
         | (a.w <= b.w ? 8 : 0);
}

static __forceinline bool hkOverlaps(const HkAabb& a, const HkAabb& b) {
    int m1 = hkCmpLE(a.m_min, b.m_max);
    int m2 = hkCmpLE(b.m_min, a.m_max);
    return ((m1 & m2) & 7) == 7;
}

template <int Tag>
int __cdecl queryAabbPair10(const HkAabbQuery* q, const HkAabbPair10* n) {
    int leftHit = (q->m_valid != 0) && hkOverlaps(q->m_aabb, n->m_left);
    int rightHit = (q->m_valid != 0) && hkOverlaps(q->m_aabb, n->m_right);
    return (leftHit ? 1 : 0) | (rightHit ? 2 : 0);
}

template <int Tag>
int __cdecl queryAabbPair00(const HkAabbQuery* q, const HkAabbPair00* n) {
    int leftHit = (q->m_valid != 0) && hkOverlaps(q->m_aabb, n->m_left);
    int rightHit = (q->m_valid != 0) && hkOverlaps(q->m_aabb, n->m_right);
    return (leftHit ? 1 : 0) | (rightHit ? 2 : 0);
}

template <int Tag>
struct HkAabbTester : HkAabbQuery {
    int __thiscall overlapsTwo(const HkAabbQuery* a, const HkAabbQuery* b) const {
        if (m_valid != 0) {
            const HkVec4& bmax = b->m_aabb.m_max;
            const HkVec4& bmin = b->m_aabb.m_min;
            const HkVec4& amin = a->m_aabb.m_min;
            const HkVec4& amax = a->m_aabb.m_max;
            unsigned int lo = (amin.x <= bmax.x ? 1 : 0)
                            | (amin.y <= bmax.y ? 2 : 0)
                            | (amin.z <= bmax.z ? 4 : 0)
                            | (amin.w <= bmax.w ? 8 : 0);
            unsigned int hi = (bmin.x <= amax.x ? 1 : 0)
                            | (bmin.y <= amax.y ? 2 : 0)
                            | (bmin.z <= amax.z ? 4 : 0)
                            | (bmin.w <= amax.w ? 8 : 0);
            if (((lo & hi) & 7) == 7) {
                return 1;
            }
        }
        return 0;
    }

    int __thiscall overlapsOne(const HkAabbQuery* other) const {
        if (m_valid != 0) {
            const HkVec4& omax = other->m_aabb.m_max;
            const HkVec4& omin = other->m_aabb.m_min;
            unsigned int lo = (m_aabb.m_min.x <= omax.x ? 1 : 0)
                            | (m_aabb.m_min.y <= omax.y ? 2 : 0)
                            | (m_aabb.m_min.z <= omax.z ? 4 : 0)
                            | (m_aabb.m_min.w <= omax.w ? 8 : 0);
            unsigned int hi = (omin.x <= m_aabb.m_max.x ? 1 : 0)
                            | (omin.y <= m_aabb.m_max.y ? 2 : 0)
                            | (omin.z <= m_aabb.m_max.z ? 4 : 0)
                            | (omin.w <= m_aabb.m_max.w ? 8 : 0);
            if (((lo & hi) & 7) == 7) {
                return 1;
            }
        }
        return 0;
    }
};

} // namespace hk_aabb

#endif // DECOMP_EXE_HK_AABB_QUERY_H
