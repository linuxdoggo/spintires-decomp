#ifndef DECOMP_EXE_HK_AABB_EXT_H
#define DECOMP_EXE_HK_AABB_EXT_H

#include "decomp_macros.h"
#include "exe/hk_aabb_query.h"

extern "C" char g_exe_r_alloc[];
extern "C" void __cdecl FUN_00597460(void* alloc, void* vec, unsigned elemSize);

namespace hk_aabb {

struct HkAabbQuery50 {
    u8 m_pad00[0x50];
    HkAabb m_aabb;

    int __thiscall overlaps(const HkAabbQuery* other) const;
};
DECOMP_SIZE_ASSERT(HkAabbQuery50, 0x70);
DECOMP_OFFSET_ASSERT(HkAabbQuery50, m_aabb, 0x50);

static __forceinline int hkOverlapsMask(const HkAabb& a, const HkAabb& b) {
    int m1 = hkCmpLE(a.m_min, b.m_max);
    int m2 = hkCmpLE(b.m_min, a.m_max);
    return m1 & m2;
}

template <int Tag>
int __cdecl queryAabbPair50(const HkAabbQuery50* q, const HkAabbPair10* n) {
    int leftMask = hkOverlapsMask(q->m_aabb, n->m_left);
    int rightMask = hkOverlapsMask(q->m_aabb, n->m_right);
    return (((leftMask & 7) == 7) ? 1 : 0) | (((rightMask & 7) == 7) ? 2 : 0);
}

struct HkBroadPhasePair {
    u32 m_a;
    u32 m_b;
};
DECOMP_SIZE_ASSERT(HkBroadPhasePair, 0x08);
DECOMP_OFFSET_ASSERT(HkBroadPhasePair, m_a, 0x00);
DECOMP_OFFSET_ASSERT(HkBroadPhasePair, m_b, 0x04);

struct HkPairArray {
    HkBroadPhasePair* m_data;
    u32 m_size;
    u32 m_capacityAndFlags;

    __forceinline HkBroadPhasePair& expandOne() {
        if (m_size == (m_capacityAndFlags & 0x3fffffffu)) {
            FUN_00597460(g_exe_r_alloc, this, 8);
        }
        return m_data[m_size++];
    }
};
DECOMP_SIZE_ASSERT(HkPairArray, 0x0c);
DECOMP_OFFSET_ASSERT(HkPairArray, m_data, 0x00);
DECOMP_OFFSET_ASSERT(HkPairArray, m_size, 0x04);
DECOMP_OFFSET_ASSERT(HkPairArray, m_capacityAndFlags, 0x08);

struct HkHandleSlot {
    u32 m_handle;
    u32 m_pad04;
};
DECOMP_SIZE_ASSERT(HkHandleSlot, 0x08);
DECOMP_OFFSET_ASSERT(HkHandleSlot, m_handle, 0x00);

struct HkAabbDiffCtx {
    HkHandleSlot* m_handles;
    HkPairArray* m_newPairs;
    HkPairArray* m_delPairs;
    u32 m_selfHandle;
};
DECOMP_SIZE_ASSERT(HkAabbDiffCtx, 0x10);
DECOMP_OFFSET_ASSERT(HkAabbDiffCtx, m_handles, 0x00);
DECOMP_OFFSET_ASSERT(HkAabbDiffCtx, m_newPairs, 0x04);
DECOMP_OFFSET_ASSERT(HkAabbDiffCtx, m_delPairs, 0x08);
DECOMP_OFFSET_ASSERT(HkAabbDiffCtx, m_selfHandle, 0x0c);

struct HkAabbEntry {
    u8 m_pad00[0x1e];
    u16 m_index;
    u8 m_pad20[0x08];
    u32 m_handle28;
};
DECOMP_SIZE_ASSERT(HkAabbEntry, 0x2c);
DECOMP_OFFSET_ASSERT(HkAabbEntry, m_index, 0x1e);
DECOMP_OFFSET_ASSERT(HkAabbEntry, m_handle28, 0x28);

struct HkAabbTreeNode {
    u8 m_pad00[0x10];
    HkAabb m_aabb;
    HkAabbEntry* m_entry;
};
DECOMP_SIZE_ASSERT(HkAabbTreeNode, 0x34);
DECOMP_OFFSET_ASSERT(HkAabbTreeNode, m_aabb, 0x10);
DECOMP_OFFSET_ASSERT(HkAabbTreeNode, m_entry, 0x30);

struct HkAabbDiffQuery {
    HkAabbDiffCtx* m_ctx;
    u8 m_pad04[0x0c];
    HkAabb m_oldAabb;
    HkAabb m_newAabb;

    int __thiscall overlapsEither(const HkAabbTreeNode* node) const;
    void __thiscall processNode(const HkAabbTreeNode* node) const;
};
DECOMP_SIZE_ASSERT(HkAabbDiffQuery, 0x50);
DECOMP_OFFSET_ASSERT(HkAabbDiffQuery, m_ctx, 0x00);
DECOMP_OFFSET_ASSERT(HkAabbDiffQuery, m_oldAabb, 0x10);
DECOMP_OFFSET_ASSERT(HkAabbDiffQuery, m_newAabb, 0x30);

template <int Tag>
int __cdecl queryAabbDiffPair10(const HkAabbDiffQuery* q, const HkAabbPair10* n) {
    int oldLeft = hkOverlapsMask(q->m_oldAabb, n->m_left);
    int newLeft = hkOverlapsMask(q->m_newAabb, n->m_left);
    int oldRight = hkOverlapsMask(q->m_oldAabb, n->m_right);
    int newRight = hkOverlapsMask(q->m_newAabb, n->m_right);
    int leftHit = (((oldLeft & 7) == 7) | ((newLeft & 7) == 7)) ? 1 : 0;
    int rightHit = (((oldRight & 7) == 7) | ((newRight & 7) == 7)) ? 2 : 0;
    return leftHit | rightHit;
}

static __forceinline void processAabbDiffBody(const HkAabbDiffQuery* q, const HkAabbTreeNode* node) {
    int newMask = hkOverlapsMask(q->m_newAabb, node->m_aabb);
    int oldMask = hkOverlapsMask(q->m_oldAabb, node->m_aabb);
    HkAabbDiffCtx* ctx = q->m_ctx;
    u32 other = ctx->m_handles[node->m_entry->m_index].m_handle;
    if (other != ctx->m_selfHandle) {
        int state = ((((oldMask & 7) == 7) ? 1 : 0) | (((newMask & 7) == 7) ? 2 : 0)) & 3;
        switch (state) {
        case 1: {
            HkBroadPhasePair& dst = ctx->m_delPairs->expandOne();
            dst.m_a = ctx->m_selfHandle;
            dst.m_b = other;
            break;
        }
        case 2: {
            HkBroadPhasePair& dst = ctx->m_newPairs->expandOne();
            dst.m_a = ctx->m_selfHandle;
            dst.m_b = other;
            break;
        }
        }
    }
}

template <int Tag>
void __stdcall processAabbDiffStd(const HkAabbDiffQuery* q, const HkAabbTreeNode* node) {
    processAabbDiffBody(q, node);
}

template <int Tag>
void __cdecl processAabbDiffCb(int, int, const HkAabbDiffQuery* q, const HkAabbTreeNode* node) {
    processAabbDiffBody(q, node);
}

struct HkAabbPairCollectorCtx {
    HkHandleSlot* m_handles;
    HkPairArray* m_pairs;
    u32 m_selfHandle;
};
DECOMP_SIZE_ASSERT(HkAabbPairCollectorCtx, 0x0c);
DECOMP_OFFSET_ASSERT(HkAabbPairCollectorCtx, m_handles, 0x00);
DECOMP_OFFSET_ASSERT(HkAabbPairCollectorCtx, m_pairs, 0x04);
DECOMP_OFFSET_ASSERT(HkAabbPairCollectorCtx, m_selfHandle, 0x08);

struct HkAabbPairCollector {
    HkAabbPairCollectorCtx* m_ctx;
    int m_hitFlag;

    void __thiscall collectAlways(const HkAabbTreeNode* node);
    void __thiscall collectIfDifferent(const HkAabbTreeNode* node);
};
DECOMP_SIZE_ASSERT(HkAabbPairCollector, 0x08);
DECOMP_OFFSET_ASSERT(HkAabbPairCollector, m_ctx, 0x00);
DECOMP_OFFSET_ASSERT(HkAabbPairCollector, m_hitFlag, 0x04);

static __forceinline void collectAabbPairIfDiffBody(HkAabbPairCollector* q, const HkAabbTreeNode* node) {
    HkAabbPairCollectorCtx* ctx = q->m_ctx;
    HkHandleSlot* slot = &ctx->m_handles[node->m_entry->m_index];
    if (ctx->m_selfHandle != slot->m_handle) {
        HkBroadPhasePair& dst = ctx->m_pairs->expandOne();
        dst.m_a = ctx->m_selfHandle;
        dst.m_b = slot->m_handle;
    }
    q->m_hitFlag = 1;
}

template <int Tag>
void __stdcall collectAabbPairStd(HkAabbPairCollector* q, const HkAabbTreeNode* node) {
    collectAabbPairIfDiffBody(q, node);
}

template <int Tag>
void __cdecl collectAabbPairCb(int, int, HkAabbPairCollector* q, const HkAabbTreeNode* node) {
    collectAabbPairIfDiffBody(q, node);
}

struct HkAabbNodePairWriter {
    HkPairArray* m_pairs;
    HkHandleSlot* m_handles;

    int __thiscall writePair(const HkAabbTreeNode* a, const HkAabbTreeNode* b);
};
DECOMP_SIZE_ASSERT(HkAabbNodePairWriter, 0x08);
DECOMP_OFFSET_ASSERT(HkAabbNodePairWriter, m_pairs, 0x00);
DECOMP_OFFSET_ASSERT(HkAabbNodePairWriter, m_handles, 0x04);

} // namespace hk_aabb

#endif // DECOMP_EXE_HK_AABB_EXT_H
