#ifndef W44_FAM1_H
#define W44_FAM1_H

#include "decomp_macros.h"

typedef unsigned char w44_u8;
typedef unsigned short w44_u16;
typedef unsigned int w44_u32;
typedef int w44_s32;

// Explicit vtable view of the process-global allocator object at 0x00c9d034.
struct W44_AllocVtblO {
    w44_u8 m_pad00[0x10];
    void (__thiscall *m_free)(void*, void*, int);   // +0x10
};
DECOMP_OFFSET_ASSERT(W44_AllocVtblO, m_free, 0x10);
extern "C" w44_u32 g_O_alloc0;

// 0x00808560 family: 64-byte-stride records with a 3-word clear at +0x24.
struct W44_Elem8085 {
    w44_u8 m_pad00[0x24];
    w44_u32 m_24;      // +0x24
    w44_u32 m_28;      // +0x28
    w44_u8 m_pad2c[0xa];
    w44_u16 m_36;      // +0x36
    w44_u8 m_pad38[0x8];
};
DECOMP_SIZE_ASSERT(W44_Elem8085, 0x40);
DECOMP_OFFSET_ASSERT(W44_Elem8085, m_24, 0x24);
DECOMP_OFFSET_ASSERT(W44_Elem8085, m_36, 0x36);

struct W44_Buf8085 {
    W44_Elem8085* m_data;   // +0x00
    w44_s32 m_size;         // +0x04
    w44_u32 m_cap;          // +0x08
    void m808560();
    void m808830();
    void m8089b0();
};
DECOMP_OFFSET_ASSERT(W44_Buf8085, m_cap, 0x08);
DECOMP_SIZE_ASSERT(W44_Buf8085, 0x0c);

// TLS heap context returned by TlsGetValue(0x00cba834).
struct W44_TlsHeap {
    w44_u8 m_pad00[0x08];
    w44_s32 m_limit;    // +0x08
    w44_s32 m_cursor;   // +0x0c
    w44_u8 m_pad10[0x04];
    w44_s32 m_14;       // +0x14
    void __thiscall grow(int end, int align);
};
DECOMP_OFFSET_ASSERT(W44_TlsHeap, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W44_TlsHeap, m_cursor, 0x0c);
DECOMP_OFFSET_ASSERT(W44_TlsHeap, m_14, 0x14);
extern "C" w44_u32 g_TlsIdx_00CBA834;

// 0x00631910 / 0x00775f80 / 0x007f0370 family: TLS heap scratch reset +
// tagged-capacity global-allocator free.
struct W44_TlsBuf {
    void* m_data;       // +0x00
    w44_s32 m_4;        // +0x04
    w44_u32 m_cap;      // +0x08
    w44_s32 m_end;      // +0x0c
    w44_s32 m_chunk;    // +0x10
    void m631910();
    void m639800();
    void m75dae0();
    void m7b86e0();
    void m775f80();
    void m8f7dd0();
    void m906f50();
    void m7f0370();
    void ma00ff0();
};
DECOMP_OFFSET_ASSERT(W44_TlsBuf, m_end, 0x0c);
DECOMP_OFFSET_ASSERT(W44_TlsBuf, m_chunk, 0x10);
DECOMP_SIZE_ASSERT(W44_TlsBuf, 0x14);

// 0x0077a530 family: 28-byte-stride tagged-capacity buffer release.
struct W44_Buf77a5 {
    void* m_data;       // +0x00
    w44_s32 m_size;     // +0x04
    w44_u32 m_cap;      // +0x08
    void m77a530();
    void m77a5f0();
};
DECOMP_OFFSET_ASSERT(W44_Buf77a5, m_cap, 0x08);

// 0x005c9fa0 / 0x005c6b00 families: 8-byte element release loops.
struct W44_Elem9fa {
    w44_u32 m0;
    w44_u32 m4;
};
DECOMP_SIZE_ASSERT(W44_Elem9fa, 8);
struct W44_Buf9fa {
    W44_Elem9fa* m_data;    // +0x00
    w44_s32 m_size;         // +0x04
    void m9fa0();
    void m9fd0();
    void m96b0();
    void m6b00();
    void m6e8a0();
};
DECOMP_OFFSET_ASSERT(W44_Buf9fa, m_size, 0x04);

// 0x00720f30 family: tagged-capacity buffer release with vtable reset.
extern "C" char g_vtbl_00bece58;
struct W44_Buf720f {
    w44_u32 m_vtbl;     // +0x00
    w44_u32 m_pad4;
    w44_u32 m_pad8;
    void* m_data;       // +0x0c
    w44_s32 m_size;     // +0x10
    w44_u32 m_cap;      // +0x14
    void m720f30();
    void m7211b0();
};
DECOMP_OFFSET_ASSERT(W44_Buf720f, m_data, 0x0c);
DECOMP_OFFSET_ASSERT(W44_Buf720f, m_cap, 0x14);

// 0x008fc9e0 family: intrusive-refcount holder with virtual destroy.
struct W44_RefObj8fc {
    void** m_vtbl;          // +0x00
    w44_u32 m_pad4;
    w44_s32 m_refs;         // +0x08
};
DECOMP_OFFSET_ASSERT(W44_RefObj8fc, m_refs, 0x08);
struct W44_RefVtbl8fc {
    void (__thiscall *m_destroy)(W44_RefObj8fc*, int);   // +0x00
};
struct W44_RefHolder8fc {
    W44_RefObj8fc* m_ptr;   // +0x00
    void m8fc9e0();
    void m8fcb10();
};

#endif
