#pragma once

#include "decomp_macros.h"
#include <intrin.h>

// Minimal MSVCP90 std::exception declaration for the copy-constructor import
// used by 0x10009770 (??0exception@std@@QAE@ABV01@@Z).
namespace std {
class exception {
public:
    void* m_vtbl; // +0x00
    __declspec(dllimport) exception(const exception& other);
};
} // namespace std
DECOMP_OFFSET_ASSERT(std::exception, m_vtbl, 0x00);
DECOMP_SIZE_ASSERT(std::exception, 0x04);

namespace wave7_a {

// ---------------------------------------------------------------------------
// Generic MSVC 9.0 std::_Tree node / container layout helpers.
// Verified from Game.dll 0x10008210, 0x100082a0, 0x100087d0, 0x10008f70,
// 0x10008fc0, 0x100094c0, 0x10009530, 0x100095a0, 0x10009620.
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

// Generic MSVC 9.0 std::_Tree iterator layout matching Game.dll 0x100094c0..0x10009677.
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

template <typename Node>
__forceinline void RbInc(RbIter<Node>* it) {
    if (it->m_cont == 0) {
        __debugbreak();
    }
    Node* p = it->m_ptr;
    if (p->m_isNil) {
        __debugbreak();
    } else if (!p->m_right->m_isNil) {
        Node* n = p->m_right;
        while (!n->m_left->m_isNil) {
            n = n->m_left;
        }
        it->m_ptr = n;
    } else {
        Node* parent = p->m_parent;
        while (!parent->m_isNil && it->m_ptr == parent->m_right) {
            it->m_ptr = parent;
            parent = parent->m_parent;
        }
        it->m_ptr = parent;
    }
}

// std::_Tree node with _Isnil at +0x0F (Game.dll 0x10008210, 0x100082a0, 0x100094c0, 0x10009620)
struct RbNode0F {
    RbNode0F* m_left;   // +0x00
    RbNode0F* m_parent; // +0x04
    RbNode0F* m_right;  // +0x08
    u8 m_pad0C[0x03];   // +0x0C..+0x0E
    u8 m_isNil;         // +0x0F
    void lrotate(RbTree<RbNode0F>* tree);
    void rrotate(RbTree<RbNode0F>* tree);
};
DECOMP_OFFSET_ASSERT(RbNode0F, m_left, 0x00);
DECOMP_OFFSET_ASSERT(RbNode0F, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(RbNode0F, m_right, 0x08);
DECOMP_OFFSET_ASSERT(RbNode0F, m_isNil, 0x0F);

struct RbIter0F : RbIter<RbNode0F> {
    void dec();
};

// std::_Tree node with _Isnil at +0x11 (Game.dll 0x100087d0)
struct RbNode11 {
    RbNode11* m_left;   // +0x00
    RbNode11* m_parent; // +0x04
    RbNode11* m_right;  // +0x08
    u8 m_pad0C[0x05];   // +0x0C..+0x10
    u8 m_isNil;         // +0x11
    void lrotate(RbTree<RbNode11>* tree);
};
DECOMP_OFFSET_ASSERT(RbNode11, m_left, 0x00);
DECOMP_OFFSET_ASSERT(RbNode11, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(RbNode11, m_right, 0x08);
DECOMP_OFFSET_ASSERT(RbNode11, m_isNil, 0x11);

// std::_Tree node with _Isnil at +0x1D (Game.dll 0x10008f70, 0x10008fc0, 0x10009530, 0x100095a0)
struct RbNode1D {
    RbNode1D* m_left;   // +0x00
    RbNode1D* m_parent; // +0x04
    RbNode1D* m_right;  // +0x08
    u8 m_pad0C[0x11];   // +0x0C..+0x1C
    u8 m_isNil;         // +0x1D
    void lrotate(RbTree<RbNode1D>* tree);
    void rrotate(RbTree<RbNode1D>* tree);
};
DECOMP_OFFSET_ASSERT(RbNode1D, m_left, 0x00);
DECOMP_OFFSET_ASSERT(RbNode1D, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(RbNode1D, m_right, 0x08);
DECOMP_OFFSET_ASSERT(RbNode1D, m_isNil, 0x1D);

struct RbIter1D : RbIter<RbNode1D> {
    void dec();
};

DECOMP_OFFSET_ASSERT(RbIter<RbNode0F>, m_cont, 0x00);
DECOMP_OFFSET_ASSERT(RbIter<RbNode0F>, m_ptr, 0x04);
DECOMP_SIZE_ASSERT(RbIter<RbNode0F>, 0x08);
DECOMP_OFFSET_ASSERT(RbTree<RbNode0F>, m_myhead, 0x18);
DECOMP_OFFSET_ASSERT(RbTree<RbNode1D>, m_myhead, 0x18);

// ---------------------------------------------------------------------------
// std::_Tree increment helpers (Game.dll 0x100095a0, 0x10009620).
// Target reads the iterator pointer from edx (first ecx argument unused).
// ---------------------------------------------------------------------------
void __fastcall inc_iter_1D(int, RbIter1D* it);
void __fastcall inc_iter_0F(int, RbIter0F* it);

// ---------------------------------------------------------------------------
// 2-field setter (Game.dll 0x100150e0, 21B)
// ---------------------------------------------------------------------------
struct FieldSetterTarget {
    u8 m_pad00[0x5C]; // +0x00..+0x5B
    u32 m_field5C;    // +0x5C
    u32 m_field60;    // +0x60
};
DECOMP_OFFSET_ASSERT(FieldSetterTarget, m_field5C, 0x5C);
DECOMP_OFFSET_ASSERT(FieldSetterTarget, m_field60, 0x60);
DECOMP_SIZE_ASSERT(FieldSetterTarget, 0x64);

void __stdcall set_two_fields(FieldSetterTarget* obj, u32 a, u32 b);

// ---------------------------------------------------------------------------
// Non-leaf helpers (0x1000ada0, 0x10009770)
// ---------------------------------------------------------------------------
extern void* g_vtbl_100fab04;

struct WaveException : std::exception {
    WaveException(const WaveException& other);
};
DECOMP_SIZE_ASSERT(WaveException, 0x04);

void __cdecl debug_output(const char* format, ...);

} // namespace wave7_a
