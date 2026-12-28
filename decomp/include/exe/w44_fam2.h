#ifndef W44_FAM2_H
#define W44_FAM2_H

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
extern "C" w44_u32 g_W44_alloc_5faab0;
extern "C" w44_u32 g_W44_alloc_5faab0_b;
extern "C" w44_u32 g_W44_alloc_71ef00;
extern "C" w44_u32 g_W44_alloc_71ef00_b;
extern "C" w44_u32 g_W44_alloc_71ef00_c;
extern "C" w44_u32 g_W44_alloc_8085d0;
extern "C" w44_u32 g_W44_alloc_8085d0_b;
extern "C" w44_u32 g_W44_alloc_8085d0_c;
extern "C" w44_u32 g_W44_alloc_6e4f80;
extern "C" w44_u32 g_W44_alloc_6e4f80_b;

extern "C" void __cdecl FUN_00593f9a(void* p);
extern "C" void __cdecl FUN_00593f9a_b(void* p);
extern "C" void __cdecl FUN_00593f9a_c(void* p);
extern "C" void __fastcall FUN_005953e0(void* p);
extern "C" void __fastcall FUN_005953e0_b(void* p);

struct W44_Clear820 {
    w44_u32 m_v;
    void clear();
};
struct W44_Clear820_b {
    w44_u32 m_v;
    void clear();
};

// 0x00402930 family: two-pointer owning record destructor.
struct W44_402930 {
    void* m_data;      // +0x00
    w44_u32 m_pad4;    // +0x04
    w44_u32 m_pad8;    // +0x08
    void* m_buf;       // +0x0c
    w44_u32 m_pad10;   // +0x10
    w44_u32 m_pad14;   // +0x14
    void destroy();
};
DECOMP_OFFSET_ASSERT(W44_402930, m_buf, 0x0c);
DECOMP_OFFSET_ASSERT(W44_402930, m_pad14, 0x14);
struct W44_402930_b {
    void* m_data; w44_u32 m_pad4; w44_u32 m_pad8;
    void* m_buf; w44_u32 m_pad10; w44_u32 m_pad14;
    void destroy();
};
struct W44_402930_c {
    void* m_data; w44_u32 m_pad4; w44_u32 m_pad8;
    void* m_buf; w44_u32 m_pad10; w44_u32 m_pad14;
    void destroy();
};

// 0x005ace00 family: self-returning holder with embedded clearable member.
struct W44_5ace00 {
    w44_u32 m_pad0;
    w44_u32 m_pad4;
    W44_Clear820 m_in;
    W44_5ace00* clear();
};
struct W44_5ace00_b {
    w44_u32 m_pad0;
    w44_u32 m_pad4;
    W44_Clear820_b m_in;
    W44_5ace00_b* clear();
};
DECOMP_OFFSET_ASSERT(W44_5ace00, m_in, 0x08);

// 0x005faab0 family: 48-byte-stride tagged-capacity array destroy.
struct W44_5faab0 {
    void* m_data;      // +0x00
    w44_s32 m_size;    // +0x04
    w44_u32 m_cap;     // +0x08
    w44_u32 m_extra;   // +0x0c
    void destroy();
};
DECOMP_OFFSET_ASSERT(W44_5faab0, m_extra, 0x0c);
struct W44_5faab0_b {
    void* m_data; w44_s32 m_size; w44_u32 m_cap; w44_u32 m_extra;
    void destroy();
};

// 0x0071ef00 family: tagged-capacity pointer array with vtable reset.
extern "C" w44_u32 g_exe_00bece58;
extern "C" w44_u32 g_exe_00bece58_b;
extern "C" w44_u32 g_exe_00bece58_c;
struct W44_71ef00 {
    void* m_vtbl;      // +0x00
    w44_u32 m_pad4;
    w44_u32 m_pad8;
    w44_u32 m_padc;
    void* m_data;      // +0x10
    w44_s32 m_size;    // +0x14
    w44_u32 m_cap;     // +0x18
    void destroy();
};
DECOMP_OFFSET_ASSERT(W44_71ef00, m_data, 0x10);
DECOMP_OFFSET_ASSERT(W44_71ef00, m_cap, 0x18);
struct W44_71ef00_b {
    void* m_vtbl; w44_u32 m_pad4; w44_u32 m_pad8; w44_u32 m_padc;
    void* m_data; w44_s32 m_size; w44_u32 m_cap;
    void destroy();
};
struct W44_71ef00_c {
    void* m_vtbl; w44_u32 m_pad4; w44_u32 m_pad8; w44_u32 m_padc;
    void* m_data; w44_s32 m_size; w44_u32 m_cap;
    void destroy();
};

// 0x008085d0 family: 8-byte-stride word-zeroing tagged-capacity array.
struct W44_8085d0 {
    void* m_data;      // +0x00
    w44_s32 m_size;    // +0x04
    w44_u32 m_cap;     // +0x08
    void destroy();
};
struct W44_8085d0_b {
    void* m_data; w44_s32 m_size; w44_u32 m_cap;
    void destroy();
};
struct W44_8085d0_c {
    void* m_data; w44_s32 m_size; w44_u32 m_cap;
    void destroy();
};
DECOMP_OFFSET_ASSERT(W44_8085d0, m_cap, 0x08);

// 0x005a30f0 family: guarded 16-bit refcount release.
extern "C" void* g_exe_00cc0bf4;
extern "C" void* g_exe_00cc0bf4_b;
struct W44_5a30f0 {
    w44_u32 m_state;   // +0x00
    w44_u32 m_pad4;
    w44_u16 m_flags;   // +0x08
    w44_u16 m_count;   // +0x0a
    void release();
};
struct W44_5a30f0_b {
    w44_u32 m_state; w44_u32 m_pad4; w44_u16 m_flags; w44_u16 m_count;
    void release();
};
DECOMP_OFFSET_ASSERT(W44_5a30f0, m_count, 0x0a);

// 0x004041b0 / 0x00431170 families: aligned-frame scalar FP helpers.
extern "C" float W44_fabs(float x);
extern "C" float W44_fabs_b(float x);
extern "C" float W44_floor(float x);
extern "C" float W44_floor_b(float x);

// 0x005ca5b0 family: 12-byte-stride pointer array clear.
struct W44_5ca5b0 {
    void* m_data;      // +0x00
    w44_s32 m_size;    // +0x04
    void clear();
};
struct W44_5ca5b0_b {
    void* m_data; w44_s32 m_size;
    void clear();
};
DECOMP_OFFSET_ASSERT(W44_5ca5b0, m_size, 0x04);

// 0x006e4f80 family: double tagged-capacity buffer destroy.
struct W44_6e4f80 {
    w44_u32 m_size0;   // +0x00
    void* m_data0;     // +0x04
    w44_u32 m_cap0;    // +0x08
    w44_u32 m_cap1b;   // +0x0c  (capacity of second buffer)
    void* m_data1;     // +0x10
    w44_s32 m_size1;   // +0x14
    w44_u32 m_cap1;    // +0x18
    void destroy();
};
DECOMP_OFFSET_ASSERT(W44_6e4f80, m_data1, 0x10);
DECOMP_OFFSET_ASSERT(W44_6e4f80, m_cap1, 0x18);
struct W44_6e4f80_b {
    w44_u32 m_size0; void* m_data0; w44_u32 m_cap0; w44_u32 m_cap1b;
    void* m_data1; w44_s32 m_size1; w44_u32 m_cap1;
    void destroy();
};

// 0x006fc940 family: 7-arg forwarder with vtable slot 3 dispatch.
extern "C" void __cdecl FUN_0073d2e0(void* a, void* b);
extern "C" void __cdecl FUN_0073d2e0_b(void* a, void* b);
struct W44_6fc940_Local {
    w44_u32 m00, m04, m08, m0c, m10, m14, m18, m1c;
};
DECOMP_SIZE_ASSERT(W44_6fc940_Local, 0x20);
struct W44_6fc940_Slot {
    void** m_vt;
    int call3();
};
extern "C" void __cdecl W44_6fc940(void*, void*, w44_u32, void*, w44_u32, w44_u32, w44_u32);
extern "C" void __cdecl W44_6fc940_b(void*, void*, w44_u32, void*, w44_u32, w44_u32, w44_u32);

// 0x00767420 family: 4-arg dispatch around FUN_007a6e50.
extern "C" void __cdecl FUN_007a6e50(void*, void*, void*, void*);
extern "C" void __cdecl FUN_007a6e50_b(void*, void*, void*, void*);
extern "C" void __cdecl FUN_005a31b0(void* self);
extern "C" void __cdecl FUN_005a31b0_b(void* self);
struct W44_767420_Inner {
    w44_u32 m0;  // +0x00 (object +0x28)
    w44_u32 m1;  // +0x04 (+0x2c)
    w44_u32 m2;  // +0x08 (+0x30)
    void setFlag();
};
DECOMP_OFFSET_ASSERT(W44_767420_Inner, m2, 0x08);
struct W44_767420_Obj {
    w44_u8 m_pad[0x20];
    w44_u16 m_20;
    w44_u8 m_pad22[0xa6];
};
DECOMP_OFFSET_ASSERT(W44_767420_Obj, m_20, 0x20);
struct W44_767420_Holder {
    w44_u8 m_pad[0xc8];
    W44_767420_Obj* m_c8;
};
DECOMP_OFFSET_ASSERT(W44_767420_Holder, m_c8, 0xc8);
struct W44_767420_Arg {
    void* m0;
    W44_767420_Holder* m4;
    void* m8;
    w44_u32 m_c;
    w44_u32 m_10;
};
DECOMP_OFFSET_ASSERT(W44_767420_Arg, m_10, 0x10);
extern "C" void __cdecl W44_767420(W44_767420_Arg*, void*, void*, void*);
extern "C" void __cdecl W44_767420_b(W44_767420_Arg*, void*, void*, void*);

// 0x0084dc20 family: 2-arg allocator-backed buffer fill.
extern "C" void* g_W44_cba834;
extern "C" void* g_W44_cba834_b;
extern "C" void* g_W44_beb1e0;
extern "C" void* g_W44_beb1e0_b;
extern "C" w44_u32 g_W44_alloc_84dc20;
extern "C" w44_u32 g_W44_alloc_84dc20_b;
extern "C" void* __cdecl FUN_005a25a0(void*, w44_u32);
extern "C" void __stdcall FUN_008499d0(void*, void*, void*);
extern "C" void __stdcall FUN_00852210(void*, void*, void*);
extern "C" void __cdecl FUN_005a27d0(void*, w44_u32, w44_u32);
struct W44_84dc_Local {
    void* m00;    // +0x00
    void* m04;    // +0x04
    w44_u32 m08;  // +0x08  (0x80000040)
    void* m0c;    // +0x0c
    w44_u32 m10;  // +0x10  (0x40)
};
DECOMP_SIZE_ASSERT(W44_84dc_Local, 0x14);
struct W44_84dc_Buf {
    w44_u32 m_pad0[2];
    w44_u32 m08;  // +0x08
    char* m0c;    // +0x0c
    char* m10;    // +0x10
    w44_u32 m14;  // +0x14
};
DECOMP_OFFSET_ASSERT(W44_84dc_Buf, m14, 0x14);
struct W44_84dc_BufCall {
    char* take(w44_u32 n);
    void grow(w44_u32 a, w44_u32 b);
};
extern "C" void __cdecl W44_84dc20(void*, void*);
extern "C" void __cdecl W44_84dc20_b(void*, void*);

// 0x007aabd0 family: big local record filled by FUN_007a9c20 + DynArr destroy.
extern "C" w44_s32 __stdcall FUN_007a9c20(void*, w44_s32, w44_s32, void*);
extern "C" w44_u32 g_W44_alloc_7aabd0;
extern "C" w44_u32 g_W44_alloc_7aabd0_b;
struct W44_7aabd0_Local {
    w44_u8 pad00[0x0c];
    w44_u32 m0c;
    w44_u8 pad10[8];
    w44_u32 m18, m1c;
    w44_u8 pad20[0x0c];
    w44_u32 m2c, m30, m34;
    w44_u8 pad38[0x30];
    w44_u32 m68;
    w44_u8 pad6c[4];
    w44_u32 m70, m74, m78;
    w44_u8 pad7c[4];
    w44_u32 m80, m84;
    w44_u16 m88;
};
DECOMP_SIZE_ASSERT(W44_7aabd0_Local, 0x8c);
DECOMP_OFFSET_ASSERT(W44_7aabd0_Local, m18, 0x18);
DECOMP_OFFSET_ASSERT(W44_7aabd0_Local, m68, 0x68);
DECOMP_OFFSET_ASSERT(W44_7aabd0_Local, m88, 0x88);
extern "C" void* __cdecl W44_7aabd0(void*);
extern "C" void* __cdecl W44_7aabd0_b(void*);

#endif
