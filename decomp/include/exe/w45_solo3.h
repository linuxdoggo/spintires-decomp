#ifndef W45_SOLO3_H
#define W45_SOLO3_H

#include "decomp_macros.h"

typedef unsigned int w45_u32;
typedef int w45_s32;
typedef unsigned short w45_u16;

extern "C" char g_c1fcdc[];
extern "C" char g_bece58[];
extern "C" char g_cac004[];
extern "C" char g_c3fcf4[];
extern "C" char g_c28cf1[];
extern "C" char g_c3fcfc[];
extern "C" char g_c56404[];
extern "C" char g_cac6e4[];
extern "C" char* (__cdecl* g_cb9a5c)(unsigned int);
extern "C" unsigned int g_ccc55c;
extern "C" unsigned int g_cadc48;
extern "C" unsigned int g_cba834;
extern "C" char g_c0acd4[];
struct W45_Host61 { void __cdecl m_a06130(void* obj); };

// 0x00a01190: vtable-swapping destructor-like object.
struct W45_A01190 {
    char* m_vtbl;       // +0x00
    w45_u32 m_4;        // +0x04
    void* m_8;          // +0x08
    void m_a01190();
    void m_a5a4b0();
};
DECOMP_OFFSET_ASSERT(W45_A01190, m_8, 0x08);
DECOMP_SIZE_ASSERT(W45_A01190, 0x0c);
struct W45_H5953E0 { void __thiscall close(); };
struct W45_Afb6e0 { char* __cdecl m_afb6e0(char* s, unsigned int a); };

// 0x00a409a0: four-field lexicographic record comparison.
struct W45_Cmp4 {
    w45_u32 m_00;       // +0x00
    w45_u32 m_04;       // +0x04
    w45_u32 m_08;       // +0x08
    w45_u32 m_0c;       // +0x0c
};
DECOMP_OFFSET_ASSERT(W45_Cmp4, m_0c, 0x0c);
DECOMP_SIZE_ASSERT(W45_Cmp4, 0x10);

#endif
