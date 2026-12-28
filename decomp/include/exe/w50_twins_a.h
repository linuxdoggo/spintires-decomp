// SpinTires.exe shape-twin block w50_twins_a (0x00400000..0x006fffff band).
//
// This unit only claims functions whose complete body is byte-identical to an
// already-100%-MATCH template except at REL32/immediate fields (the permanent
// scanner's REL32-masked match), so the template's C++ source is reused
// verbatim and only the per-site referents are re-pinned.
//
// Every twin here is a *separate* VA with its own bytes (the masked residue is
// the address-relative call encoding or a different referent), so none is an
// /OPT:ICF byte-identical alias. Fresh, unit-local class/tag names keep the
// symbol names unique; where the original tag/name is not recoverable from the
// code the fresh tag is documented as a disambiguator only.
#pragma once

#include "decomp_macros.h"
#include "exe/exe_w38_misc.h"

namespace w50 {

// ---------------------------------------------------------------------------
// Ao-style record push-back family (template shapes from exe/exe_ao.cpp).
// ---------------------------------------------------------------------------
struct AoRec4 {
    u32 m_0;
    u32 m_4;
    u32 m_8;
    u32 m_c;
};
struct AoTriple3 {
    u32 m_0;
    u32 m_4;
    u32 m_8;
};

struct Push4B_53f2e0 {
    void* m_data;
    s32 m_count;
    u32 m_cap;
    void Push(const AoRec4* src);
};
struct Push4B_5d3490 {
    void* m_data;
    s32 m_count;
    u32 m_cap;
    void Push(const AoRec4* src);
};
struct Push4A_5d2f20 {
    void* m_data;
    s32 m_count;
    u32 m_cap;
    void Push(void* buf, const AoRec4* src);
};
struct Push3A_5b3900 {
    void* m_data;
    s32 m_count;
    u32 m_cap;
    void Push(void* buf, const AoTriple3* src);
};
struct Push3B_5b3cd0 {
    void* m_data;
    s32 m_count;
    u32 m_cap;
    void Push(const AoTriple3* src);
};

// ---------------------------------------------------------------------------
// Second-slot pair apply (template shape from exe/exe_o.cpp).
// ---------------------------------------------------------------------------
struct SecondSlot {
    void* Method(int);
};

template <int Tag>
struct ZeroPairInto {
    void* m_first;  // +0x00
    void* m_second; // +0x04
    ZeroPairInto* Apply(int a) {
        int* pa = &a;
        int** ppa = &pa;
        ((SecondSlot*)this)->Method(**ppa);
        ((SecondSlot*)((u8*)this + 4))->Method(**ppa);
        return this;
    }
};
DECOMP_OFFSET_ASSERT(ZeroPairInto<0>, m_second, 0x04);

// ---------------------------------------------------------------------------
// Growable buffer (template shape from exe/exe_s.cpp).
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_005973d0(void* alloc, void* self, int cap, int elemSize);

template <int ElemSize, int Tag>
struct GrowT {
    u8* m_data;
    int m_size;
    int m_capacity;
    u8* GrowCtx(int* ctx, int n);
    u8* GrowGlobal(int n);

private:
    __forceinline u8* Impl(int* ctx, int n) {
        int old = m_size;
        int want = old + n;
        if ((m_capacity & 0x3fffffff) < want) {
            int cap = (m_capacity & 0x3fffffff) * 2;
            if (want >= cap) cap = want;
            FUN_005973d0(ctx, this, cap, ElemSize);
        }
        u8* base = m_data;
        m_size += n;
        return base + old * ElemSize;
    }
};

template <int ElemSize, int Tag>
u8* GrowT<ElemSize, Tag>::GrowCtx(int* ctx, int n) {
    return Impl(ctx, n);
}
template <int ElemSize, int Tag>
u8* GrowT<ElemSize, Tag>::GrowGlobal(int n) {
    return Impl((int*)0x00c9d034, n);
}

} // namespace w50
