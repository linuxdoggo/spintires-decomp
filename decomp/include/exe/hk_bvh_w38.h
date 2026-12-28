#ifndef DECOMP_EXE_HK_BVH_W38_H
#define DECOMP_EXE_HK_BVH_W38_H

#include "decomp_macros.h"

namespace hk_bvh_w38 {

struct __declspec(align(16)) HkVec4 {
    float x;
    float y;
    float z;
    float w;

    float& operator()(int i) { return (&x)[i]; }
    const float& operator()(int i) const { return (&x)[i]; }

    __forceinline void setAdd4(const HkVec4& a, const HkVec4& b) {
        x = a.x + b.x;
        y = a.y + b.y;
        z = a.z + b.z;
        w = a.w + b.w;
    }

    __forceinline void setSub4(const HkVec4& a, const HkVec4& b) {
        x = a.x - b.x;
        y = a.y - b.y;
        z = a.z - b.z;
        w = a.w - b.w;
    }

    __forceinline void setMul4(const HkVec4& a, const HkVec4& b) {
        x = a.x * b.x;
        y = a.y * b.y;
        z = a.z * b.z;
        w = a.w * b.w;
    }
};
DECOMP_SIZE_ASSERT(HkVec4, 0x10);
DECOMP_OFFSET_ASSERT(HkVec4, x, 0x00);
DECOMP_OFFSET_ASSERT(HkVec4, y, 0x04);
DECOMP_OFFSET_ASSERT(HkVec4, z, 0x08);
DECOMP_OFFSET_ASSERT(HkVec4, w, 0x0c);

} // namespace hk_bvh_w38

extern "C" hk_bvh_w38::HkVec4 g_hkHalf_00bed080;

namespace hk_bvh_w38 {

struct __declspec(align(16)) HkAabb {
    HkVec4 m_min;
    HkVec4 m_max;

    __forceinline HkAabb() {}
    __forceinline HkAabb(const HkAabb& o) : m_min(o.m_min), m_max(o.m_max) {}
    __forceinline HkAabb& operator=(const HkAabb& o) {
        m_min = o.m_min;
        m_max = o.m_max;
        return *this;
    }

    __forceinline void getCenter(HkVec4& c) const {
        HkVec4 sum;
        sum.setAdd4(m_min, m_max);
        c.setMul4(sum, g_hkHalf_00bed080);
    }
};
DECOMP_SIZE_ASSERT(HkAabb, 0x20);
DECOMP_OFFSET_ASSERT(HkAabb, m_min, 0x00);
DECOMP_OFFSET_ASSERT(HkAabb, m_max, 0x10);

struct __declspec(align(16)) HkAabbTreeNode {
    HkAabb m_volume;
    s32 m_parent;
    s32 m_children[2];
    s32 m_userData;
};
DECOMP_SIZE_ASSERT(HkAabbTreeNode, 0x30);
DECOMP_OFFSET_ASSERT(HkAabbTreeNode, m_volume, 0x00);
DECOMP_OFFSET_ASSERT(HkAabbTreeNode, m_parent, 0x20);
DECOMP_OFFSET_ASSERT(HkAabbTreeNode, m_children, 0x24);
DECOMP_OFFSET_ASSERT(HkAabbTreeNode, m_userData, 0x2c);

struct HkNodeArrayView {
    HkAabbTreeNode* m_nodes;

    int getNextNode(int node, int root) const;
};
DECOMP_SIZE_ASSERT(HkNodeArrayView, 0x04);
DECOMP_OFFSET_ASSERT(HkNodeArrayView, m_nodes, 0x00);

struct HkBool {
    char m_bool;
    __forceinline HkBool() {}
    __forceinline HkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};
DECOMP_SIZE_ASSERT(HkBool, 0x01);

static __forceinline float hkDot3(const HkVec4& a, const HkVec4& b) {
    float sum = 0.0f;
    for (int i = 0; i < 3; ++i) {
        sum += a(i) * b(i);
    }
    return sum;
}

static __forceinline float hkSum3(const HkVec4& v) {
    float sum = 0.0f;
    for (int i = 0; i < 3; ++i) {
        sum += v(i);
    }
    return sum;
}

struct HkRealBox {
    float m_v;
    __forceinline HkRealBox() {}
    __forceinline HkRealBox(float v) : m_v(v) {}
};

static __forceinline HkRealBox hkAabbMetric(const HkAabb& aabb) {
    float d0 = hkDot3(aabb.m_min, aabb.m_min);
    HkVec4 diff;
    diff.x = aabb.m_min.x - aabb.m_max.x;
    diff.y = aabb.m_min.y - aabb.m_max.y;
    diff.z = aabb.m_min.z - aabb.m_max.z;
    diff.w = aabb.m_min.w - aabb.m_max.w;
    float d1 = hkDot3(diff, diff);
    return HkRealBox(d0 + d1);
}

struct CompareAabbMetric {
    const HkNodeArrayView* m_tree;

    __forceinline bool operator()(int a, int b) const {
        HkAabb volA = m_tree->m_nodes[a].m_volume;
        HkAabb volB = m_tree->m_nodes[b].m_volume;
        return hkAabbMetric(volA).m_v < hkAabbMetric(volB).m_v;
    }

    HkBool evalOutOfLine(int a, int b) const;
};
DECOMP_SIZE_ASSERT(CompareAabbMetric, 0x04);
DECOMP_OFFSET_ASSERT(CompareAabbMetric, m_tree, 0x00);

struct CompareAabbCenterAxis {
    int m_axis;
    const HkNodeArrayView* m_tree;

    __forceinline bool operator()(int a, int b) const {
        HkAabb volA = m_tree->m_nodes[a].m_volume;
        HkAabb volB = m_tree->m_nodes[b].m_volume;
        HkVec4 cA, cB;
        volA.getCenter(cA);
        volB.getCenter(cB);
        HkRealBox aVal(cA(m_axis));
        HkRealBox bVal(cB(m_axis));
        return aVal.m_v < bVal.m_v;
    }

    HkBool evalOutOfLine(int a, int b) const;
};
DECOMP_SIZE_ASSERT(CompareAabbCenterAxis, 0x08);
DECOMP_OFFSET_ASSERT(CompareAabbCenterAxis, m_axis, 0x00);
DECOMP_OFFSET_ASSERT(CompareAabbCenterAxis, m_tree, 0x04);

static __forceinline HkRealBox hkDot3Box(const HkVec4& a, const HkVec4& b) {
    return HkRealBox(hkDot3(a, b));
}

static __forceinline HkRealBox hkSum3Box(const HkVec4& v) {
    return HkRealBox(hkSum3(v));
}

template <int Tag>
int __stdcall chooseBestChild(const HkAabb* query, const HkAabb* a, const HkAabb* b) {
    HkAabb vols[2] = { *a, *b };
    HkVec4 aCenter, bCenter, aExtent, bExtent;
    aCenter.setAdd4(vols[0].m_min, vols[0].m_max);
    bCenter.setAdd4(vols[1].m_min, vols[1].m_max);
    aExtent.setSub4(vols[0].m_max, vols[0].m_min);
    bExtent.setSub4(vols[1].m_max, vols[1].m_min);
    aCenter.setSub4(aCenter, query->m_min);
    bCenter.setSub4(bCenter, query->m_min);
    aExtent.setAdd4(aExtent, query->m_max);
    bExtent.setAdd4(bExtent, query->m_max);
    HkRealBox bVol = hkSum3Box(bExtent);
    HkRealBox bDist = hkDot3Box(bCenter, bCenter);
    HkRealBox bScore(bDist.m_v * bVol.m_v);
    HkRealBox aVol = hkSum3Box(aExtent);
    HkRealBox aDist = hkDot3Box(aCenter, aCenter);
    HkRealBox aScore(aDist.m_v * aVol.m_v);
    int gt = (aScore.m_v > bScore.m_v) ? 1 : 0;
    return ((u8)gt != 0) ? 1 : 0;
}

template <int Tag>
struct HkAabbTreeOps {
    HkAabbTreeNode* m_nodes;

    int getNextNode(int node, int root) const {
        if (node == 0) {
            return 0;
        }
        HkAabbTreeNode* nodes = m_nodes;
        int parent = nodes[node].m_parent;
        while (parent != root && nodes[parent].m_children[1] == node) {
            node = parent;
            parent = nodes[parent].m_parent;
        }
        int res = (parent != 0) ? nodes[parent].m_children[1] : node;
        if (parent == root && res == node) {
            return 0;
        }
        return res;
    }
};
DECOMP_SIZE_ASSERT(HkAabbTreeOps<0>, 0x04);
DECOMP_OFFSET_ASSERT(HkAabbTreeOps<0>, m_nodes, 0x00);

template <int Tag>
struct CompareAabbMetricOut {
    const HkNodeArrayView* m_tree;

    u32 eval(int a, int b) const {
        HkAabb volA = m_tree->m_nodes[a].m_volume;
        HkAabb volB = m_tree->m_nodes[b].m_volume;
        int lt = (hkAabbMetric(volA).m_v < hkAabbMetric(volB).m_v) ? 1 : 0;
        return (u8)lt;
    }
};
DECOMP_SIZE_ASSERT(CompareAabbMetricOut<0>, 0x04);
DECOMP_OFFSET_ASSERT(CompareAabbMetricOut<0>, m_tree, 0x00);

template <int Tag>
struct CompareAabbCenterAxisOut {
    int m_axis;
    const HkNodeArrayView* m_tree;

    u32 eval(int a, int b) const {
        HkAabb volA = m_tree->m_nodes[a].m_volume;
        HkAabb volB = m_tree->m_nodes[b].m_volume;
        HkVec4 cA, cB;
        volA.getCenter(cA);
        volB.getCenter(cB);
        HkRealBox aVal(cA(m_axis));
        HkRealBox bVal(cB(m_axis));
        int lt = (aVal.m_v < bVal.m_v) ? 1 : 0;
        return (u8)lt;
    }
};
DECOMP_SIZE_ASSERT(CompareAabbCenterAxisOut<0>, 0x08);
DECOMP_OFFSET_ASSERT(CompareAabbCenterAxisOut<0>, m_axis, 0x00);
DECOMP_OFFSET_ASSERT(CompareAabbCenterAxisOut<0>, m_tree, 0x04);

template <typename T, typename TLess>
void __cdecl quickSortRecursive(T* pArr, int d, int h, TLess pLess) {
    for (;;) {
        int i = d;
        int j = h;
        T str = pArr[(d + h) >> 1];

        do {
            while (pLess(pArr[i], str)) {
                i++;
            }
            while (pLess(str, pArr[j])) {
                j--;
            }
            if (j >= i) {
                if (j != i) {
                    T tmp = pArr[j];
                    pArr[j] = pArr[i];
                    pArr[i] = tmp;
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j) {
            quickSortRecursive(pArr, d, j, pLess);
        }
        if (i < h) {
            d = i;
        } else {
            break;
        }
    }
}

} // namespace hk_bvh_w38

#endif // DECOMP_EXE_HK_BVH_W38_H
