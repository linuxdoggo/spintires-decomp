// SpinTires.exe unannotated 2-4 member standard-prologue families (w44_fam0).
#ifndef W44_FAM0_H
#define W44_FAM0_H

#include "decomp_macros.h"

typedef unsigned char w44_u8;
typedef unsigned short w44_u16;
typedef unsigned int w44_u32;

// TLS-resident allocator table: index global 0x00cba834 -> TlsGetValue -> +0x2c.
struct W44TlsVirt {
    virtual void v0();
    virtual void* v1(w44_u32 a);
    virtual void v2(void* p, w44_u32 n);
};
struct W44TlsBlock {
    w44_u8 m_pad[0x2c];
    W44TlsVirt* m2c;
};
DECOMP_OFFSET_ASSERT(W44TlsBlock, m2c, 0x2c);

struct Obj8d8ad0 {
    void* m_vt;
    w44_u8 m_pad[0x8];
    w44_u8 m_inner[0x4];
};
DECOMP_OFFSET_ASSERT(Obj8d8ad0, m_inner, 0xc);

struct Obj6b0060 {
    void* m_vt;       // 0x00
    w44_u8 m_pad04[0x10]; // 0x04..0x13
    void* m14;        // 0x14
    void* m18;        // 0x18
};
DECOMP_OFFSET_ASSERT(Obj6b0060, m14, 0x14);
DECOMP_OFFSET_ASSERT(Obj6b0060, m18, 0x18);

struct Buf7b4350 {
    void* m_vt;
    void* m04;
};
DECOMP_OFFSET_ASSERT(Buf7b4350, m04, 0x4);

struct Bits760550 {
    void* m00;
    w44_u16 m04;
    w44_u16 m06;
};
DECOMP_OFFSET_ASSERT(Bits760550, m04, 0x4);
DECOMP_OFFSET_ASSERT(Bits760550, m06, 0x6);

// Global allocator object: vtable slot +0x10 = Deallocate(this, void*, u32).
struct W44GlobalAllocVt {
    w44_u8 m_pad[0x10];
    void (__thiscall *m_free)(void* self, void* p, w44_u32 n);
};
DECOMP_OFFSET_ASSERT(W44GlobalAllocVt, m_free, 0x10);

struct W44Vec70 {
    void* m00;
    w44_u32 m04;
    w44_u32 m08;
};
DECOMP_OFFSET_ASSERT(W44Vec70, m04, 0x4);
DECOMP_OFFSET_ASSERT(W44Vec70, m08, 0x8);

struct W44Vec5F {
    void* m00;
    w44_u32 m04;
    w44_u32 m08;
    void* m0c;
    void* m10;
    void* m14;
    w44_u32 m18;
};
DECOMP_OFFSET_ASSERT(W44Vec5F, m04, 0x4);
DECOMP_OFFSET_ASSERT(W44Vec5F, m08, 0x8);
DECOMP_OFFSET_ASSERT(W44Vec5F, m18, 0x18);

struct W44Vec6D {
    void* m_vt;
    w44_u8 m_pad[0xc];
    void* m10;
    w44_u32 m14;
    w44_u32 m18;
};
DECOMP_OFFSET_ASSERT(W44Vec6D, m10, 0x10);
DECOMP_OFFSET_ASSERT(W44Vec6D, m14, 0x14);
DECOMP_OFFSET_ASSERT(W44Vec6D, m18, 0x18);

struct W44Vec92 {
    void* m00;
    w44_u32 m04;
    w44_u32 m08;
};
DECOMP_OFFSET_ASSERT(W44Vec92, m04, 0x4);
DECOMP_OFFSET_ASSERT(W44Vec92, m08, 0x8);

#endif

struct W44_595930 {
    w44_u32 Call(w44_u32 arg);
};

struct __declspec(align(16)) W44_CA0150 {
    w44_u32 m00;
    w44_u8 m_pad[0x10];
    w44_u32 m14;
    w44_u8 m_rest[0x48];
};
DECOMP_OFFSET_ASSERT(W44_CA0150, m14, 0x14);
DECOMP_SIZE_ASSERT(W44_CA0150, 0x60);

struct __declspec(align(16)) W44_CA0D0 {
    w44_u32 m00;
    w44_u8 m_pad[0x10];
    w44_u32 m14;
    w44_u8 m_rest[0x28];
};
DECOMP_OFFSET_ASSERT(W44_CA0D0, m14, 0x14);
DECOMP_SIZE_ASSERT(W44_CA0D0, 0x40);

struct W44_72EB_Local {
    w44_u8 m_pad[0x10];
    w44_u8 m10;
    w44_u8 m11;
    w44_u8 m_rest[2];
};
DECOMP_OFFSET_ASSERT(W44_72EB_Local, m10, 0x10);
DECOMP_SIZE_ASSERT(W44_72EB_Local, 0x14);

struct W44_6F8230 {
    void Call(void* p, int a, int b);
};

struct W44_93CD50 {
    w44_u8 m_pad[0x204];
    w44_u32 m204;
};
DECOMP_OFFSET_ASSERT(W44_93CD50, m204, 0x204);

struct W44_7DC1F0_SlotVt {
    void* m0;
    void (__thiscall *m_call)(void* self, void* p);
};
struct W44_7DC1F0_Slot {
    W44_7DC1F0_SlotVt* m_vt;
};
struct W44_7DC1F0_List {
    w44_u8 m_pad[0x6c];
    void** m6c;
    int m70;
};
DECOMP_OFFSET_ASSERT(W44_7DC1F0_List, m6c, 0x6c);
DECOMP_OFFSET_ASSERT(W44_7DC1F0_List, m70, 0x70);
struct W44_7DC1F0 {
    W44_7DC1F0_Slot m18;
    w44_u8 m_pad[0x18];
    W44_7DC1F0_List* m1c;
};
DECOMP_OFFSET_ASSERT(W44_7DC1F0, m1c, 0x1c);

struct W44_7155D0 {
    void* m_vt;
    w44_u8 m_pad[0x2c];
    void* m30;
    w44_u32 m34;
    w44_u32 m38;
};
DECOMP_OFFSET_ASSERT(W44_7155D0, m30, 0x30);
DECOMP_OFFSET_ASSERT(W44_7155D0, m34, 0x34);
DECOMP_OFFSET_ASSERT(W44_7155D0, m38, 0x38);

struct W44_892D40 {
    void* m00;
    w44_u32 m04;
    w44_u32 m08;
};
DECOMP_OFFSET_ASSERT(W44_892D40, m04, 0x4);
DECOMP_OFFSET_ASSERT(W44_892D40, m08, 0x8);

struct W44PhysfsIo {
    w44_u8 m_pad[0x3c];
    __int64 (__cdecl *m_write)(void* data, const void* buf);
};
struct W44PhysfsFile {
    void* m00;          // data
    w44_u8 m04;         // error flag
    w44_u8 m_pad[0x7];
    W44PhysfsIo* m0c;
    int m10;            // uses buffer?
};
DECOMP_OFFSET_ASSERT(W44PhysfsFile, m04, 0x4);
DECOMP_OFFSET_ASSERT(W44PhysfsFile, m0c, 0xc);
DECOMP_OFFSET_ASSERT(W44PhysfsFile, m10, 0x10);
struct __declspec(align(8)) W44PhysfsBuf {
    w44_u32 m0;
    w44_u32 m4;
};
DECOMP_SIZE_ASSERT(W44PhysfsBuf, 8);

struct W44_Src12 {
    w44_u32 f[12];
};
DECOMP_SIZE_ASSERT(W44_Src12, 0x30);

struct __declspec(align(16)) W44_6957_Local {
    w44_u32 m00;
    w44_u8 m_pad[0xc];
    w44_u32 m10[12];
    w44_u32 m40;
    w44_u8 m_pad44[0x14];
    w44_u32 m58;
    w44_u8 m_pad5c[0x7c];
    w44_u32 m_d8;
};
DECOMP_OFFSET_ASSERT(W44_6957_Local, m10, 0x10);
DECOMP_OFFSET_ASSERT(W44_6957_Local, m40, 0x40);
DECOMP_OFFSET_ASSERT(W44_6957_Local, m58, 0x58);
DECOMP_OFFSET_ASSERT(W44_6957_Local, m_d8, 0xd8);
DECOMP_SIZE_ASSERT(W44_6957_Local, 0xe0);

struct W44_SortNode {
    w44_u8 m_pad[0x14];
    w44_u32 m_key;
};
DECOMP_OFFSET_ASSERT(W44_SortNode, m_key, 0x14);
DECOMP_SIZE_ASSERT(W44_SortNode, 0x18);
