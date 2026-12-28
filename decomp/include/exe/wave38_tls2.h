#pragma once

#include "decomp_macros.h"
#include <windows.h>

extern "C" unsigned long _g_O_TlsIndex;

// LTCG-outlined fixed-count word copy (31 B).
template <int N>
__forceinline void __cdecl W38_CopyN(char* dst, char* src) {
    char* p = dst;
    char* q = src;
    s32 delta = q - p;
    for (s32 k = N; k != 0; --k) {
        *(s32*)p = *(s32*)(p + delta);
        p += 4;
    }
}

struct W38_Q2 {
    int m[2];
};
#define W38_COPY_Q2(n)                          \
    for (int i = 0; i != (n); ++i) {            \
        dst[i] = src[i];                        \
    }

// LTCG-outlined TLS allocator release (33 B).
template <int Disp, int Slot>
__forceinline void __cdecl W38_TlsRelease(void* a, void* b) {
    struct Alloc { void** m_vt; };
    struct Heap {
        u8 m_pad[Disp];
        Alloc* m_alloc;
    };
    Heap* heap = (Heap*)TlsGetValue(_g_O_TlsIndex);
    Alloc* al = heap->m_alloc;
    void (__thiscall* fn)(void*, void*, u32) =
        (void (__thiscall*)(void*, void*, u32))al->m_vt[Slot / 4];
    fn(al, a, (u32)b);
}
