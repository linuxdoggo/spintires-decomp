#pragma once

#include "decomp_macros.h"

typedef void (__fastcall *W38FastFn)(void*);

// Descending clear over ElemSize-sized records via a fastcall destructor.
template <int ElemSize, W38FastFn Fn>
struct W38_RefVecArrClear {
    void* m_first;   // +0x00
    s32 m_count;     // +0x04
    void Clear() {
        u8* p = (u8*)m_first;
        int i = m_count - 1;
        if (i >= 0) {
            do {
                Fn(p + i * ElemSize);
            } while (--i >= 0);
        }
        m_count = 0;
    }
};
struct W38_RefVecArrProbe { void* m_first; s32 m_count; };
DECOMP_OFFSET_ASSERT(W38_RefVecArrProbe, m_count, 0x04);

// VecT-style element destruction + global allocator release.
template <int ElemSize, int ReleaseScale, W38FastFn Fn, int Site>
struct W38_VecRel {
    void* m_first;   // +0x00
    s32 m_count;     // +0x04
    u32 m_cap;       // +0x08
    void ClearElementsAndReleaseGlobal();
};
struct W38_VecRelProbe { void* m_first; s32 m_count; u32 m_cap; };
DECOMP_OFFSET_ASSERT(W38_VecRelProbe, m_cap, 0x08);

// Reverse destroy of Stride-sized records followed by global buffer release.
template <int Stride, int Site>
struct W38_DestroyRelease {
    u8* m_first;    // +0x00
    int m_count;    // +0x04
    u32 m_cap;      // +0x08
    void F();
};
