#pragma once

#include "decomp_macros.h"

namespace wave8_a {

// ---------------------------------------------------------------------------
// Generic MSVC 9.0 std::_Tree node / iterator layout helpers.
// Verified from Game.dll 0x10081700, 0x1008daf0, 0x1008db50 (RB-tree inc
// iterators, all 88 B with the trailing retl included).
// ---------------------------------------------------------------------------
template <typename Node>
struct RbTree {
    u8 m_pad00[0x18]; // +0x00..+0x17
    Node* m_myhead;   // +0x18 (_Myhead)
};

template <typename Node>
struct RbIter {
    void* m_cont; // +0x00 (_Mycont)
    Node* m_ptr;  // +0x04 (_Ptr)
};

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

// std::_Tree node with _Isnil at +0x29 (Game.dll 0x10081700)
struct RbNode29 {
    RbNode29* m_left;   // +0x00
    RbNode29* m_parent; // +0x04
    RbNode29* m_right;  // +0x08
    u8 m_pad0C[0x1D];   // +0x0C..+0x28
    u8 m_isNil;         // +0x29
    u8 m_pad2A[0x02];   // +0x2A..+0x2B
};
DECOMP_OFFSET_ASSERT(RbNode29, m_left, 0x00);
DECOMP_OFFSET_ASSERT(RbNode29, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(RbNode29, m_right, 0x08);
DECOMP_OFFSET_ASSERT(RbNode29, m_isNil, 0x29);

struct RbIter29 : RbIter<RbNode29> {};

// std::_Tree node with _Isnil at +0x35 (Game.dll 0x1008daf0)
struct RbNode35 {
    RbNode35* m_left;   // +0x00
    RbNode35* m_parent; // +0x04
    RbNode35* m_right;  // +0x08
    u8 m_pad0C[0x29];   // +0x0C..+0x34
    u8 m_isNil;         // +0x35
    u8 m_pad36[0x02];   // +0x36..+0x37
};
DECOMP_OFFSET_ASSERT(RbNode35, m_left, 0x00);
DECOMP_OFFSET_ASSERT(RbNode35, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(RbNode35, m_right, 0x08);
DECOMP_OFFSET_ASSERT(RbNode35, m_isNil, 0x35);

struct RbIter35 : RbIter<RbNode35> {};

// std::_Tree node with _Isnil at +0x2D (Game.dll 0x1008db50)
struct RbNode2D {
    RbNode2D* m_left;   // +0x00
    RbNode2D* m_parent; // +0x04
    RbNode2D* m_right;  // +0x08
    u8 m_pad0C[0x21];   // +0x0C..+0x2C
    u8 m_isNil;         // +0x2D
    u8 m_pad2E[0x02];   // +0x2E..+0x2F
};
DECOMP_OFFSET_ASSERT(RbNode2D, m_left, 0x00);
DECOMP_OFFSET_ASSERT(RbNode2D, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(RbNode2D, m_right, 0x08);
DECOMP_OFFSET_ASSERT(RbNode2D, m_isNil, 0x2D);

struct RbIter2D : RbIter<RbNode2D> {};

DECOMP_OFFSET_ASSERT(RbIter<RbNode29>, m_cont, 0x00);
DECOMP_OFFSET_ASSERT(RbIter<RbNode29>, m_ptr, 0x04);
DECOMP_SIZE_ASSERT(RbIter<RbNode29>, 0x08);
DECOMP_OFFSET_ASSERT(RbIter<RbNode35>, m_cont, 0x00);
DECOMP_OFFSET_ASSERT(RbIter<RbNode35>, m_ptr, 0x04);
DECOMP_SIZE_ASSERT(RbIter<RbNode35>, 0x08);
DECOMP_OFFSET_ASSERT(RbIter<RbNode2D>, m_cont, 0x00);
DECOMP_OFFSET_ASSERT(RbIter<RbNode2D>, m_ptr, 0x04);
DECOMP_SIZE_ASSERT(RbIter<RbNode2D>, 0x08);
DECOMP_OFFSET_ASSERT(RbTree<RbNode29>, m_myhead, 0x18);
DECOMP_OFFSET_ASSERT(RbTree<RbNode35>, m_myhead, 0x18);
DECOMP_OFFSET_ASSERT(RbTree<RbNode2D>, m_myhead, 0x18);

// ---------------------------------------------------------------------------
// std::_Tree increment helpers. Target reads the iterator pointer from edx
// (first ecx register argument unused), matching wave7_a's convention.
// ---------------------------------------------------------------------------
void __fastcall inc_iter_29(int, RbIter29* it);
void __fastcall inc_iter_35(int, RbIter35* it);
void __fastcall inc_iter_2D(int, RbIter2D* it);

// ---------------------------------------------------------------------------
// Non-leaf standard-ABI call-forwarding helpers in 0x10070000..0x1009ffff.
// Callees are declared only for their real calling conventions; relocation
// symbols are overridden to the compiler-emitted mangled names.
// ---------------------------------------------------------------------------
struct W8Call_10085660 {
    void invoke(int arg);
};
struct W8Call_10090260 {
    void invoke(int a, int b);
};

extern "C" {
void __stdcall W8_10084ca0(void* self, int arg);
void __cdecl W8_10090be0(void* self, int a, int b);
int __stdcall W8_1009e770(void* obj);
}

} // namespace wave8_a

extern "C" void __stdcall FUN_1009e600(void* obj);
