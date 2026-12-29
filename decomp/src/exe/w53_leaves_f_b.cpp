#include "decomp_macros.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;

// Wave 53 leaves f: additional clean standard-ABI SpinTires.exe leaves.

namespace w53f {
struct Vec4 { u32 v[4]; };
struct Blk32 { u32 v[8]; };
}

extern "C" {
// FUNCTION: SpinTires.exe 0x005b1f20 _FUN_005b1f20 size=44
void __cdecl FUN_005b1f20(u32* p) {
    u32 v = *p;
    u8 b[4];
    b[0] = (u8)(v >> 24);
    b[1] = (u8)(v >> 16);
    b[2] = (u8)(v >> 8);
    b[3] = (u8)v;
    *p = *(u32*)b;
}

// FUNCTION: SpinTires.exe 0x00784080 _FUN_00784080@20 size=153
void __stdcall FUN_00784080(u32 a, u32 b, void* p1, u32 c, void* p2) {
    (void)a; (void)b; (void)c;
    u32* s1 = (u32*)p1;
    u32* s2 = (u32*)p2;
    u32* d1 = (u32*)0x00cc60b0u;
    u32* d2 = (u32*)0x00cc60d0u;
    for (int i = 0; i < 8; ++i) d1[i] = s1[i];
    for (int i = 0; i < 8; ++i) d2[i] = s2[i];
}

// FUNCTION: SpinTires.exe 0x0078aea0 _FUN_0078aea0 size=45
void __cdecl FUN_0078aea0(void* a, void* b) {
    u16 id = *(u16*)((char*)b + 0x22);
    if (id != 0xffff) {
        u32* p = *(u32**)((char*)a + 0x40);
        p[id] = 0;
        *(u16*)((char*)b + 0x22) = 0xffff;
    }
}

// FUNCTION: SpinTires.exe 0x007fe5b0 _FUN_007fe5b0 size=32
void __cdecl FUN_007fe5b0(void* a, u32 base, u32* out) {
    u32 n = *(u32*)((char*)a + 4);
    u32 sz = (n * 16 + 15) & 0xfffffff0u;
    out[0] = base;
    out[1] = base + sz;
}

// FUNCTION: SpinTires.exe 0x009120f0 _FUN_009120f0 size=23
u32 __cdecl FUN_009120f0(void* a, u32 b, u32 c) {
    u32 v = (*(u32*)a & 0x7fffffffu) + c;
    return (v << 4) + b;
}

// FUNCTION: SpinTires.exe 0x0097f1e0 _FUN_0097f1e0 size=23
u32 __cdecl FUN_0097f1e0(u16 a, u8 b) {
    u8 shift = (u8)(b * 5);
    return ((u32)a >> shift) & 0x1f;
}

} // extern "C"

namespace w53f {
// FUNCTION: SpinTires.exe 0x00654930 ?f@S_00654930@w53f@@QAEXPAUVec4@2@000@Z size=135
struct S_00654930 { void f(Vec4* p0, Vec4* p2, Vec4* p1, Vec4* p3); };
void S_00654930::f(Vec4* p0, Vec4* p2, Vec4* p1, Vec4* p3) {
    *(Vec4*)((char*)this + 0x60) = *p0;
    *(Vec4*)((char*)this + 0x70) = *p1;
    *(Vec4*)((char*)this + 0x80) = *p2;
    *(Vec4*)((char*)this + 0x90) = *p3;
}

// FUNCTION: SpinTires.exe 0x00787c50 ?f@S_00787c50@w53f@@QAEPAXIIIIIIIIIEEEIII@Z size=109
struct S_00787c50 { void* f(u32 a1,u32 a2,u32 a3,u32 a4,u32 a5,u32 a6,u32 a7,u32 a8,u32 a9,u8 a10,u8 a11,u8 a12,u32 a13,u32 a14,u32 a15); };
void* S_00787c50::f(u32 a1,u32 a2,u32 a3,u32 a4,u32 a5,u32 a6,u32 a7,u32 a8,u32 a9,u8 a10,u8 a11,u8 a12,u32 a13,u32 a14,u32 a15) {
    *(u32*)((char*)this + 0x00) = a1;
    *(u32*)((char*)this + 0x0c) = a4;
    *(u32*)((char*)this + 0x04) = a2;
    *(u32*)((char*)this + 0x08) = a3;
    *(u32*)((char*)this + 0x10) = a5;
    *(u32*)((char*)this + 0x14) = a6;
    *(u32*)((char*)this + 0x18) = a7;
    *(u8*)((char*)this + 0x1c) = a10;
    *(u8*)((char*)this + 0x1d) = a11;
    *(u8*)((char*)this + 0x1e) = a12;
    *(u32*)((char*)this + 0x20) = a8;
    *(u32*)((char*)this + 0x24) = a9;
    *(u32*)((char*)this + 0x28) = a13;
    *(u32*)((char*)this + 0x2c) = a14;
    *(u32*)((char*)this + 0x30) = a15;
    return this;
}

// FUNCTION: SpinTires.exe 0x00798ea0 ?f@S_00798ea0@w53f@@QAEPAXI@Z size=6
struct S_00798ea0 { void* f(u32 unused); };
void* S_00798ea0::f(u32) {
    return (char*)this + 0x14;
}

// FUNCTION: SpinTires.exe 0x008b21f0 ?f@S_008b21f0@w53f@@QAEPAII@Z size=21
struct S_008b21f0 { u32* f(u32 i); };
u32* S_008b21f0::f(u32 i) {
    u32** p = *(u32***)((char*)this + 8);
    u32 v = (*p)[i];
    return (u32*)(*(u32*)((char*)this + 0x18) + v * 4);
}

// FUNCTION: SpinTires.exe 0x008bdac0 ?f@S_008bdac0@w53f@@QAE_KI@Z size=20
struct S_008bdac0 { unsigned long long f(u32 i); };
unsigned long long S_008bdac0::f(u32 i) {
    u32* p = (u32*)(*(u32*)this + (i << 4));
    return *(unsigned long long*)((char*)p + 8);
}

// FUNCTION: SpinTires.exe 0x008bdae0 ?f@S_008bdae0@w53f@@QAEXIII@Z size=28
struct S_008bdae0 { void f(u32 i, u32 a, u32 b); };
void S_008bdae0::f(u32 i, u32 a, u32 b) {
    u32 base = *(u32*)this;
    u32 off = i << 4;
    *(u32*)(base + off + 8) = a;
    *(u32*)(base + off + 0xc) = b;
}

// FUNCTION: SpinTires.exe 0x00904c20 ?f@S_00904c20@w53f@@QAEPAXPAI0I@Z size=57
struct S_00904c20 { void* f(u32* a, u32* b, u32 c); };
void* S_00904c20::f(u32* a, u32* b, u32 c) {
    *(u16*)((char*)this + 6) = 1;
    *(u32*)this = 0x00c1843cu;
    *(u32*)((char*)this + 8) = *a;
    *(u32*)((char*)this + 0xc) = *b;
    *(u32*)((char*)this + 0x10) = c;
    *(u8*)((char*)this + 0x14) = (*(u8*)((char*)this + 9) != *(u8*)((char*)this + 0xd));
    return this;
}

} // namespace w53f
