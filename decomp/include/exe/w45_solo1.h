#ifndef W45_SOLO1_H
#define W45_SOLO1_H

#include "decomp_macros.h"

typedef unsigned int w45_u32;
typedef int w45_s32;

// Global allocator object at 0x00c9d034 (explicit vtable view).
struct W45_AllocVtblO {
    unsigned char m_pad00[0x10];
    void (__thiscall *m_free)(void*, void*, int);   // +0x10
};
DECOMP_OFFSET_ASSERT(W45_AllocVtblO, m_free, 0x10);
extern "C" w45_u32 g_c9d034;

extern "C" unsigned char g_bf7fb8[];
extern "C" unsigned char g_bece58[];
extern "C" unsigned char g_bf5f4c[];
extern "C" unsigned char g_bf5f2c[];

struct W45_VtblObj {
    void* m_vptr;          // +0x00
    unsigned char m_pad04[0x0c];
    void* m_10;            // +0x10
    void* m_14;            // +0x14
    void m6dc940();
    void m6dcae0();
};
DECOMP_OFFSET_ASSERT(W45_VtblObj, m_14, 0x14);
DECOMP_SIZE_ASSERT(W45_VtblObj, 0x18);

struct W45_Buf6dd4c0 {
    unsigned char m_pad00[0x50];
    void* m_50;            // +0x50
    w45_u32 m_54;          // +0x54
    w45_u32 m_58;          // +0x58
    void release();
};
DECOMP_OFFSET_ASSERT(W45_Buf6dd4c0, m_50, 0x50);
DECOMP_OFFSET_ASSERT(W45_Buf6dd4c0, m_58, 0x58);
DECOMP_SIZE_ASSERT(W45_Buf6dd4c0, 0x5c);

struct W45_Obj6dd700 {
    void* m_vptr;          // +0x00
    unsigned char m_pad04[0x04];
    void* m_08;            // +0x08
    w45_u32 m_c;           // +0x0c
    w45_u32 m_10;          // +0x10
    void* m_14;            // +0x14
    w45_u32 m_18;          // +0x18
    w45_u32 m_1c;          // +0x1c
    void release();
};
DECOMP_OFFSET_ASSERT(W45_Obj6dd700, m_08, 0x08);
DECOMP_OFFSET_ASSERT(W45_Obj6dd700, m_1c, 0x1c);

struct W45_Obj6deef0 {
    void* m_vptr;          // +0x00
    unsigned char m_pad04[0x0c];
    void* m_10;            // +0x10
    unsigned char m_pad14[0x20];
    void* m_34;            // +0x34
    w45_u32 m_38;          // +0x38
    w45_u32 m_3c;          // +0x3c
    void* m_40;            // +0x40
    w45_u32 m_44;          // +0x44
    w45_u32 m_48;          // +0x48
    void release();
};
DECOMP_OFFSET_ASSERT(W45_Obj6deef0, m_10, 0x10);
DECOMP_OFFSET_ASSERT(W45_Obj6deef0, m_34, 0x34);
DECOMP_OFFSET_ASSERT(W45_Obj6deef0, m_48, 0x48);

// 80/87 B aligned scratch init + __thiscall 3-arg dispatch.
struct __declspec(align(16)) W45_Buf40Init {
    unsigned char b[0x40];
};
DECOMP_SIZE_ASSERT(W45_Buf40Init, 0x40);
struct W45_FamHost { void call(void*, int, int); };
extern "C" unsigned char g_cc1c58;
extern "C" unsigned char g_cc1c59;

// /GS- cookie-free 16-byte-aligned frame with __thiscall ctor at buf+0x14.
struct __declspec(align(16)) W45_Buf20 {
    unsigned char b[0x20];
};
DECOMP_SIZE_ASSERT(W45_Buf20, 0x20);
struct __declspec(align(16)) W45_Buf60 { unsigned char b[0x60]; };
struct __declspec(align(16)) W45_BufE0 { unsigned char b[0xe0]; };
struct __declspec(align(16)) W45_Buf100 { unsigned char b[0x100]; };
struct __declspec(align(16)) W45_Buf110 { unsigned char b[0x110]; };
struct W45_Zero4 { int v; };
struct W45_Ctor6dc740 { int init(W45_Zero4); };
struct W45_Ctor709020 { int init(W45_Zero4); };
struct W45_Ctor70a730 { int init(W45_Zero4); };
struct W45_Ctor7102e0 { int init(W45_Zero4); };

struct __declspec(align(16)) W45_Buf40 {
    unsigned char b[0x40];
};
DECOMP_SIZE_ASSERT(W45_Buf40, 0x40);
struct __declspec(align(16)) W45_Buf50 {
    unsigned char b[0x50];
};
DECOMP_SIZE_ASSERT(W45_Buf50, 0x50);
struct W45_Ctor7643 { int init(W45_Zero4); };

extern "C" unsigned char g_c02c70[];
extern "C" unsigned char g_c02c90[];
extern "C" unsigned char g_c03330[];
extern "C" unsigned char g_c032c0[];
extern "C" unsigned char g_c03314[];
extern "C" unsigned char g_bfa1bc[];

extern "C" unsigned char g_c02f54[];
extern "C" unsigned char g_c03094[];
extern "C" unsigned char g_c03224[];

// 47 B /Oy stack struct (0x14 bytes, 2 trailing byte flags).
struct __declspec(align(4)) W45_St14 {
    unsigned char m_pad00[0x10];
    unsigned char m_10, m_11;
};
DECOMP_OFFSET_ASSERT(W45_St14, m_10, 0x10);
DECOMP_SIZE_ASSERT(W45_St14, 0x14);

struct W45_Sub7646 {
    unsigned char m_pad00[8];
    void* m_14;
};
DECOMP_OFFSET_ASSERT(W45_Sub7646, m_14, 0x08);

struct W45_Obj7646 {
    void* m_vptr;
    unsigned char m_pad04[0x10];
    void* m_14;
};
DECOMP_OFFSET_ASSERT(W45_Obj7646, m_14, 0x14);

struct W45_Obj7647 {
    void* m_vptr;
    unsigned char m_pad04[0x122];
    unsigned char m_126;
};
DECOMP_OFFSET_ASSERT(W45_Obj7647, m_126, 0x126);

struct W45_Byte1 { unsigned char v; };
struct W45_HostF8230 { void call(void*, int, int); };

struct W45_Obj7861 {
    unsigned char m_pad00[0x08];
    void* m_08;
    unsigned char m_pad0c[0xbc];
    int m_c8;
    unsigned char m_padcc[0x1c];
    unsigned char m_e8;
};
DECOMP_OFFSET_ASSERT(W45_Obj7861, m_c8, 0xc8);
DECOMP_OFFSET_ASSERT(W45_Obj7861, m_e8, 0xe8);

#endif
