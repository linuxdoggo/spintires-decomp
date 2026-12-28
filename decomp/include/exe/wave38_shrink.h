#pragma once

#include "decomp_macros.h"
#include <windows.h>

extern "C" unsigned long g_W31_TlsIdx_cba834;

struct W38_TlsHeap {
    u8 m_pad00[8];  // +0x00..+0x07
    s32 m_limit;    // +0x08
    u32 m_bump;     // +0x0C
    u32 m_end;      // +0x10
    u32 m_last;     // +0x14
    void Shrink(void* p, u32 size);
};
DECOMP_OFFSET_ASSERT(W38_TlsHeap, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W38_TlsHeap, m_bump, 0x0C);
DECOMP_OFFSET_ASSERT(W38_TlsHeap, m_last, 0x14);

// LTCG-outlined TLS heap shrink (69 B).
template <int Shift>
__forceinline void __cdecl W38_TlsShrink(void* p, int count) {
    W38_TlsHeap* h = (W38_TlsHeap*)TlsGetValue(g_W31_TlsIdx_cba834);
    u32 n = (count * (1 << Shift) + 0x7f) & ~0x7fu;
    u32 a = (n + 0xf) & ~0xfu;
    if ((s32)n > h->m_limit || (u32)p + a != h->m_bump || h->m_last == (u32)p) {
        h->Shrink(p, a);
        return;
    }
    h->m_bump = (u32)p;
}
