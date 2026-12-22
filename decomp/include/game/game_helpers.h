#pragma once

#include "decomp_macros.h"
#include <intrin.h>

namespace game_helpers {

// ---------------------------------------------------------------------------
// Generic MSVC 9.0 std::_Tree node / container layout helpers.
// Verified directly from Game.dll 0x1007c330, 0x10080ed0, 0x10080f20,
// 0x1008d660, 0x1008d6e0, 0x1008d740, 0x1008d7a0.
// ---------------------------------------------------------------------------
template <typename Node>
struct RbTree {
    u8 m_pad00[0x18]; // +0x00..+0x17
    Node* m_myhead;   // +0x18 (_Myhead)
};

template <typename Node>
inline void RbLeftRotate(Node* node, RbTree<Node>* tree) {
    Node* right = node->m_right;
    node->m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = node;
    }
    right->m_parent = node->m_parent;
    if (node == tree->m_myhead->m_parent) {
        tree->m_myhead->m_parent = right;
    } else if (node == node->m_parent->m_left) {
        node->m_parent->m_left = right;
    } else {
        node->m_parent->m_right = right;
    }
    right->m_left = node;
    node->m_parent = right;
}

template <typename Node>
inline void RbRightRotate(Node* node, RbTree<Node>* tree) {
    Node* left = node->m_left;
    node->m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = node;
    }
    left->m_parent = node->m_parent;
    if (node == tree->m_myhead->m_parent) {
        tree->m_myhead->m_parent = left;
    } else if (node == node->m_parent->m_right) {
        node->m_parent->m_right = left;
    } else {
        node->m_parent->m_left = left;
    }
    left->m_right = node;
    node->m_parent = left;
}

// Generic MSVC 9.0 std::_Tree iterator layout matching Game.dll 0x1007c430, 0x10081580, 0x1008dce0.
template <typename Node>
struct RbIter {
    void* m_cont; // +0x00 (_Mycont)
    Node* m_ptr;  // +0x04 (_Ptr)
};

template <typename Node>
__forceinline void RbDec(RbIter<Node>* it) {
    if (it->m_cont == 0) {
        __debugbreak();
    }
    Node* p = it->m_ptr;
    if (p->m_isNil) {
        it->m_ptr = p->m_right;
        if (it->m_ptr->m_isNil) {
            __debugbreak();
        }
    } else if (!p->m_left->m_isNil) {
        Node* n = p->m_left;
        while (!n->m_right->m_isNil) {
            n = n->m_right;
        }
        it->m_ptr = n;
    } else {
        Node* parent = p->m_parent;
        while (!parent->m_isNil && it->m_ptr == parent->m_left) {
            it->m_ptr = parent;
            parent = parent->m_parent;
        }
        if (it->m_ptr->m_isNil) {
            __debugbreak();
            // Keep this trap block from being tail-merged into the earlier
            // debugbreak block (emits no code; matches the opaque trap).
            _ReadWriteBarrier();
            return;
        }
        it->m_ptr = parent;
    }
}

struct RbNode15 {
    RbNode15* m_left;   // +0x00
    RbNode15* m_parent; // +0x04
    RbNode15* m_right;  // +0x08
    u8 m_pad0C[0x09];   // +0x0C..+0x14
    u8 m_isNil;         // +0x15
    u8 m_pad16[0x02];   // +0x16..+0x17
    void rrotate(RbTree<RbNode15>* tree);
};
struct RbIter15 : RbIter<RbNode15> {
    void dec();
};
DECOMP_OFFSET_ASSERT(RbIter15, m_cont, 0x00);
DECOMP_OFFSET_ASSERT(RbIter15, m_ptr, 0x04);
DECOMP_SIZE_ASSERT(RbIter15, 0x08);
DECOMP_OFFSET_ASSERT(RbNode15, m_left, 0x00);
DECOMP_OFFSET_ASSERT(RbNode15, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(RbNode15, m_right, 0x08);
DECOMP_OFFSET_ASSERT(RbNode15, m_isNil, 0x15);
DECOMP_OFFSET_ASSERT(RbTree<RbNode15>, m_myhead, 0x18);

struct RbNode29 {
    RbNode29* m_left;   // +0x00
    RbNode29* m_parent; // +0x04
    RbNode29* m_right;  // +0x08
    u8 m_pad0C[0x1D];   // +0x0C..+0x28
    u8 m_isNil;         // +0x29
    u8 m_pad2A[0x02];   // +0x2A..+0x2B
    void lrotate(RbTree<RbNode29>* tree);
    void rrotate(RbTree<RbNode29>* tree);
};
struct RbIter29 : RbIter<RbNode29> {
    void dec();
};
DECOMP_OFFSET_ASSERT(RbNode29, m_isNil, 0x29);

struct RbNode2D {
    RbNode2D* m_left;   // +0x00
    RbNode2D* m_parent; // +0x04
    RbNode2D* m_right;  // +0x08
    u8 m_pad0C[0x21];   // +0x0C..+0x2C
    u8 m_isNil;         // +0x2D
    u8 m_pad2E[0x02];   // +0x2E..+0x2F
    void lrotate(RbTree<RbNode2D>* tree);
    void rrotate(RbTree<RbNode2D>* tree);
};
struct RbIter2D : RbIter<RbNode2D> {
    void dec();
};
DECOMP_OFFSET_ASSERT(RbNode2D, m_isNil, 0x2D);

struct RbNode35 {
    RbNode35* m_left;   // +0x00
    RbNode35* m_parent; // +0x04
    RbNode35* m_right;  // +0x08
    u8 m_pad0C[0x29];   // +0x0C..+0x34
    u8 m_isNil;         // +0x35
    u8 m_pad36[0x02];   // +0x36..+0x37
    void lrotate(RbTree<RbNode35>* tree);
    void rrotate(RbTree<RbNode35>* tree);
};
DECOMP_OFFSET_ASSERT(RbNode35, m_isNil, 0x35);

// ---------------------------------------------------------------------------
// Frustum / plane / vector test (Game.dll 0x1009ce00, 97B)
// ---------------------------------------------------------------------------
struct HelperPlane {
    float a; // +0x00
    float b; // +0x04
    float c; // +0x08
    float d; // +0x0C
};
DECOMP_SIZE_ASSERT(HelperPlane, 0x10);

struct HelperVec3 {
    float x; // +0x00
    float y; // +0x04
    float z; // +0x08

    bool isInsideFrustum(const HelperPlane* planes) const;
};
DECOMP_SIZE_ASSERT(HelperVec3, 0x0C);

// ---------------------------------------------------------------------------
// Preview orbit camera drag update (Game.dll 0x10085fd0, 131B)
// ---------------------------------------------------------------------------
struct OrbitCameraState {
    u8 m_pad00[0xC4]; // +0x00..+0xC3
    float m_yaw;      // +0xC4
    float m_pitch;    // +0xC8
    int m_lastX;      // +0xCC
    int m_lastY;      // +0xD0
    bool m_bDragging; // +0xD4
    u8 m_padD5[0x03]; // +0xD5..+0xD7
};
DECOMP_OFFSET_ASSERT(OrbitCameraState, m_yaw, 0xC4);
DECOMP_OFFSET_ASSERT(OrbitCameraState, m_pitch, 0xC8);
DECOMP_OFFSET_ASSERT(OrbitCameraState, m_lastX, 0xCC);
DECOMP_OFFSET_ASSERT(OrbitCameraState, m_lastY, 0xD0);
DECOMP_OFFSET_ASSERT(OrbitCameraState, m_bDragging, 0xD4);
DECOMP_SIZE_ASSERT(OrbitCameraState, 0xD8);

// ---------------------------------------------------------------------------
// Flag-controlled float setter pair (Game.dll 0x100742c0, 0x10074300, 39B each)
// ---------------------------------------------------------------------------
struct FlaggedFloatInner {
    u8 m_pad00[0x4C]; // +0x00..+0x4B
    int m_flag;       // +0x4C
};
DECOMP_OFFSET_ASSERT(FlaggedFloatInner, m_flag, 0x4C);

struct FlaggedFloatOwner {
    u8 m_pad00[0x184];         // +0x000..+0x183
    FlaggedFloatInner* m_sub;  // +0x184
    u8 m_pad188[0xF8];         // +0x188..+0x27F
    float m_value;             // +0x280
};
DECOMP_OFFSET_ASSERT(FlaggedFloatOwner, m_sub, 0x184);
DECOMP_OFFSET_ASSERT(FlaggedFloatOwner, m_value, 0x280);

// ---------------------------------------------------------------------------
// Sort comparator reading s32/u32 key at +0xC4 (Game.dll 0x1008b380, 27B)
// ---------------------------------------------------------------------------
struct PriorityKeyItem {
    u8 m_pad00[0xC4]; // +0x00..+0xC3
    u32 m_key;        // +0xC4
};
DECOMP_OFFSET_ASSERT(PriorityKeyItem, m_key, 0xC4);

// ---------------------------------------------------------------------------
// Base vtable reset helpers (Game.dll 0x1009bfe0, 0x1009dc70, 7B each)
// ---------------------------------------------------------------------------
struct HkBaseVtableReset {
    virtual ~HkBaseVtableReset();
};
DECOMP_SIZE_ASSERT(HkBaseVtableReset, 0x04);

struct RefObjVtableReset {
    virtual ~RefObjVtableReset();
};
DECOMP_SIZE_ASSERT(RefObjVtableReset, 0x04);

} // namespace game_helpers
