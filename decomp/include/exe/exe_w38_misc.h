#pragma once

#include "decomp_macros.h"
#include <new>

namespace exe_w38 {

// LTCG-outlined non-zero arm of MSVC 9 std::_Allocate<T>(_Count, (T*)0).
// Checks `(size_t)-1 / count < Stride`, throws `std::bad_alloc((const char*)0)`,
// and allocates `count * Stride` bytes via `::operator new`.
template <u32 Stride, int Tag>
struct AllocChecked {
    static __declspec(noinline) void* __fastcall Alloc(u32 count) {
        if ((u32)(-1) / count < Stride) {
            throw std::bad_alloc((const char*)0);
        }
        return ::operator new(count * Stride);
    }
};

// MSVC 9 std::_Tree node header with templated color/isNil byte offsets.
template <u32 ColorOff>
struct RbNode {
    RbNode* m_left;                 // +0x00
    RbNode* m_parent;               // +0x04
    RbNode* m_right;                // +0x08
    u8 m_pad0C[ColorOff - 0x0c];    // +0x0c..+(ColorOff-1)
    u8 m_color;                     // +ColorOff
    u8 m_isNil;                     // +(ColorOff+1)
};
DECOMP_OFFSET_ASSERT(RbNode<0x10>, m_left, 0x00);
DECOMP_OFFSET_ASSERT(RbNode<0x10>, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(RbNode<0x10>, m_right, 0x08);
DECOMP_OFFSET_ASSERT(RbNode<0x10>, m_color, 0x10);
DECOMP_OFFSET_ASSERT(RbNode<0x10>, m_isNil, 0x11);

// MSVC 9 std::_Tree::_Erase(Node*) recursive subtree deallocator.
template <u32 ColorOff, int Tag>
struct TreeErase {
    void Erase(RbNode<ColorOff>* root) {
        for (RbNode<ColorOff>* p = root; !p->m_isNil; root = p) {
            Erase(p->m_right);
            p = p->m_left;
            ::operator delete(root);
        }
    }
};

// MSVC 9 std::_Tree::_Buynode() sentinel/node allocator.
template <u32 ColorOff, void* (__fastcall *AllocFn)(u32), int Tag>
struct TreeBuynode {
    static RbNode<ColorOff>* __cdecl Buynode() {
        RbNode<ColorOff>* p = (RbNode<ColorOff>*)AllocFn(1);
        ::new (&p->m_left) RbNode<ColorOff>*(0);
        ::new (&p->m_parent) RbNode<ColorOff>*(0);
        ::new (&p->m_right) RbNode<ColorOff>*(0);
        p->m_color = 1;
        p->m_isNil = 0;
        return p;
    }
};

// Scalar deleting destructor clearing a singleton slot pointer via GetSlot().
struct DelDtorSlotBase {
    void* m_vtbl; // +0x00
};
DECOMP_OFFSET_ASSERT(DelDtorSlotBase, m_vtbl, 0x00);
DECOMP_SIZE_ASSERT(DelDtorSlotBase, 0x04);

template <u32* Vtbl, void** (__cdecl *GetSlot)(), int Tag>
struct DelDtorSlot : DelDtorSlotBase {
    void* Delete(u32 flags) {
        m_vtbl = Vtbl;
        *GetSlot() = 0;
        if (flags & 1) {
            ::operator delete(this);
        }
        return this;
    }
};

// MSVC 9 _Container_base_aux_alloc_real global container aux-node initializer.
struct AuxContNode {
    void* m_owner; // +0x00
    AuxContNode(void* owner) : m_owner(owner) {}
};
DECOMP_OFFSET_ASSERT(AuxContNode, m_owner, 0x00);
DECOMP_SIZE_ASSERT(AuxContNode, 0x04);

template <void** GlobalAux, void* (__fastcall *AllocAux)(u32), int Tag>
struct AuxGlobalInit {
    static void* __stdcall Init(int) {
        *GlobalAux = ::new (AllocAux(1)) AuxContNode((void*)GlobalAux);
        return (void*)GlobalAux;
    }
};

} // namespace exe_w38
