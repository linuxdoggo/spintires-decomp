#include "decomp_macros.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;

// Wave 53 leaves f: clean standard-ABI leaf functions mined from the
// unclaimed SpinTires.exe pool, reconstructed from the retail instruction stream.

extern "C" {
// FUNCTION: SpinTires.exe 0x004129b0 _FUN_004129b0 size=6
u32 __cdecl FUN_004129b0(void) { return *(u32*)0x00ccf328u; }

// FUNCTION: SpinTires.exe 0x00415740 _FUN_00415740 size=6
u32 __cdecl FUN_00415740(void) { return *(u32*)0x00ccd408u; }

// FUNCTION: SpinTires.exe 0x00416220 _FUN_00416220 size=6
u32 __cdecl FUN_00416220(void) { return *(u32*)0x00ccd488u; }

// FUNCTION: SpinTires.exe 0x00416380 _FUN_00416380 size=6
u32 __cdecl FUN_00416380(void) { return *(u32*)0x00ccd4a8u; }

// FUNCTION: SpinTires.exe 0x0041b5a0 _FUN_0041b5a0 size=6
u32 __cdecl FUN_0041b5a0(void) { return *(u32*)0x00ccd40cu; }

// FUNCTION: SpinTires.exe 0x00525f40 _FUN_00525f40 size=6
u32 __cdecl FUN_00525f40(void) { return *(u32*)0x00cc0be4u; }

// FUNCTION: SpinTires.exe 0x00525fb0 _FUN_00525fb0 size=6
u32 __cdecl FUN_00525fb0(void) { return *(u32*)0x00cc1b00u; }

// FUNCTION: SpinTires.exe 0x00526110 _FUN_00526110 size=6
u32 __cdecl FUN_00526110(void) { return *(u32*)0x00cc615cu; }

// FUNCTION: SpinTires.exe 0x005a0c90 _FUN_005a0c90 size=6
u32 __cdecl FUN_005a0c90(void) { return *(u32*)0x00cc0bd0u; }

// FUNCTION: SpinTires.exe 0x005a1f00 _FUN_005a1f00 size=6
u32 __cdecl FUN_005a1f00(void) { return *(u32*)0x00cc0c18u; }

// FUNCTION: SpinTires.exe 0x005b7120 _FUN_005b7120 size=6
u32 __cdecl FUN_005b7120(void) { return *(u32*)0x00cc0c10u; }

// FUNCTION: SpinTires.exe 0x005bd6f0 _FUN_005bd6f0 size=6
u32 __cdecl FUN_005bd6f0(void) { return *(u32*)0x00cc0cc8u; }

// FUNCTION: SpinTires.exe 0x00732b20 _FUN_00732b20 size=6
u32 __cdecl FUN_00732b20(void) { return *(u32*)0x00ccabc4u; }

// FUNCTION: SpinTires.exe 0x005a19f0 _FUN_005a19f0 size=7
u32 __cdecl FUN_005a19f0(u32* p) { return *p; }

// FUNCTION: SpinTires.exe 0x005acdf0 _FUN_005acdf0@4 size=8
u32 __stdcall FUN_005acdf0(u32) { return 0x00c9d030u; }

// FUNCTION: SpinTires.exe 0x005bd320 _FUN_005bd320 size=18
u8* __cdecl FUN_005bd320(u8* out, u32 a, u32 b) { *out = a < b; return out; }

// FUNCTION: SpinTires.exe 0x007b8920 _FUN_007b8920 size=13
u32 __cdecl FUN_007b8920(s16 v) { return (u32)(v * 4 + 0x14); }

} // extern "C"

extern "C" {

// FUNCTION: SpinTires.exe 0x00404e10 @FUN_00404e10@4 size=7
u32 __fastcall FUN_00404e10(void* self) { return *(u32*)((char*)self + 0x78) & 0xfffffffeu; }

// FUNCTION: SpinTires.exe 0x00404f90 @FUN_00404f90@4 size=7
u32 __fastcall FUN_00404f90(void* self) {
    ++*(u32*)((char*)self + 0x30);
    return *(u32*)((char*)self + 0x30);
}

// FUNCTION: SpinTires.exe 0x0040b6c0 @FUN_0040b6c0@4 size=6
u32 __fastcall FUN_0040b6c0(void* self) { return *(u32*)self & 0xfffffffeu; }

// FUNCTION: SpinTires.exe 0x0040b6d0 @FUN_0040b6d0@4 size=6
u32 __fastcall FUN_0040b6d0(void* self) { return *(u32*)self & 0xfffffffeu; }

// FUNCTION: SpinTires.exe 0x0044e800 @FUN_0044e800@4 size=7
u32 __fastcall FUN_0044e800(void* self) { return (u32)((char*)self + *(s8*)((char*)self + 0x10)); }

// FUNCTION: SpinTires.exe 0x0044ec20 @FUN_0044ec20@4 size=7
void __fastcall FUN_0044ec20(void* self) { *(u32*)self = 0x00c05d50u; }

// FUNCTION: SpinTires.exe 0x005a0500 @FUN_005a0500@4 size=7
void __fastcall FUN_005a0500(void* self) { *(u32*)self = 0x00befbe4u; }

// FUNCTION: SpinTires.exe 0x005a2170 @FUN_005a2170@4 size=7
void __fastcall FUN_005a2170(void* self) { *(u32*)self = 0x00beceb8u; }

// FUNCTION: SpinTires.exe 0x005a22b0 @FUN_005a22b0@4 size=7
u32 __fastcall FUN_005a22b0(void* self) {
    u32* p = *(u32**)((char*)self + 4);
    return *(u32*)((char*)p + 0x18);
}

// FUNCTION: SpinTires.exe 0x005a82b0 @FUN_005a82b0@4 size=7
u32 __fastcall FUN_005a82b0(void* self) { return *(u32*)((char*)self + 8) - *(u32*)((char*)self + 4); }

// FUNCTION: SpinTires.exe 0x005a8c10 @FUN_005a8c10@4 size=7
void __fastcall FUN_005a8c10(void* self) { *(u32*)self = 0x00bf023cu; }

// FUNCTION: SpinTires.exe 0x005aa4a0 @FUN_005aa4a0@4 size=7
u32 __fastcall FUN_005aa4a0(void* self) { return *(u32*)((char*)self + 4) & 1u; }

// FUNCTION: SpinTires.exe 0x005aa4c0 @FUN_005aa4c0@4 size=7
u32 __fastcall FUN_005aa4c0(void* self) { return *(u32*)((char*)self + 4) & 0xfffffffcu; }

// FUNCTION: SpinTires.exe 0x005aa5e0 @FUN_005aa5e0@4 size=11
u32 __fastcall FUN_005aa5e0(void* self) {
    u32 v = *(u32*)((char*)self + 0x10);
    if (v == 0) v = *(u32*)((char*)self + 0x14);
    return v;
}

// FUNCTION: SpinTires.exe 0x005aa600 @FUN_005aa600@4 size=7
u32 __fastcall FUN_005aa600(void* self) { return *(u32*)((char*)self + 0x14) - 0x10u; }

// FUNCTION: SpinTires.exe 0x005aa6a0 @FUN_005aa6a0@4 size=6
u32 __fastcall FUN_005aa6a0(void* self) { return *(u32*)self + 0x10u; }

// FUNCTION: SpinTires.exe 0x005ac9f0 @FUN_005ac9f0@4 size=6
u32 __fastcall FUN_005ac9f0(void* self) { return ~*(u32*)((char*)self + 8); }

// FUNCTION: SpinTires.exe 0x005b56b0 @FUN_005b56b0@4 size=14
void __fastcall FUN_005b56b0(void* self) {
    u32 v = 0x00bece58u;
    *(u32*)((char*)self + 0x14) = v;
    *(u32*)((char*)self + 8) = v;
    *(u32*)self = v;
}

// FUNCTION: SpinTires.exe 0x005bd720 @FUN_005bd720@4 size=7
void __fastcall FUN_005bd720(void* self) {
    ++*(u32*)((char*)self + 4);
    *(u8*)self = 0;
}

// FUNCTION: SpinTires.exe 0x005c74c0 @FUN_005c74c0@4 size=6
u32 __fastcall FUN_005c74c0(void* self) { return *(u32*)self & 0xfffffffeu; }

// FUNCTION: SpinTires.exe 0x00660170 @FUN_00660170@4 size=7
u32 __fastcall FUN_00660170(void* self) { return (u32)((char*)self + *(s8*)((char*)self + 5)); }

// FUNCTION: SpinTires.exe 0x00660260 @FUN_00660260@4 size=7
u32 __fastcall FUN_00660260(void* self) { return *(u32*)((char*)self + 0x200); }

// FUNCTION: SpinTires.exe 0x00660290 @FUN_00660290@4 size=7
u32 __fastcall FUN_00660290(void* self) { return *(u32*)((char*)self + 0x200); }

// FUNCTION: SpinTires.exe 0x007fb0d0 @FUN_007fb0d0@4 size=7
u8 __fastcall FUN_007fb0d0(void* self) {
    u8* p = *(u8**)((char*)self + 0x1c);
    return p[0x20];
}

// FUNCTION: SpinTires.exe 0x009f39f0 @FUN_009f39f0@4 size=7
u32 __fastcall FUN_009f39f0(void* self) { return (u32)((char*)self + 0x13c); }

// FUNCTION: SpinTires.exe 0x009f3a10 @FUN_009f3a10@4 size=7
u32 __fastcall FUN_009f3a10(void* self) { return (u32)((char*)self + 0x14c); }

// FUNCTION: SpinTires.exe 0x009fce10 @FUN_009fce10@4 size=7
u32 __fastcall FUN_009fce10(void* self) {
    u32* p = *(u32**)((char*)self + 8);
    return *(u32*)((char*)p + 0x10);
}

} // extern "C"

namespace w53f {
// FUNCTION: SpinTires.exe 0x005aa860 ?f@S_005aa860@w53f@@QAEPAEPAE@Z size=24
struct S_005aa860 { u8* f(u8* out); };
u8* S_005aa860::f(u8* out) {
    *out = (*(u32*)((char*)this + 0xc0) != (u32)((char*)this + 0xbc));
    return out;
}

// FUNCTION: SpinTires.exe 0x005aa580 ?f@S_005aa580@w53f@@QAEXPAX@Z size=10
struct S_005aa580 { void f(void* p); };
void S_005aa580::f(void* p) { *(void**)((char*)p + (u32)this) = p; }

// FUNCTION: SpinTires.exe 0x005aa8c0 ?f@S_005aa8c0@w53f@@QAEEIIIPAI@Z size=45
struct S_005aa8c0 { u8 f(u32 a, u32 u2, u32 c, u32* out); };
u8 S_005aa8c0::f(u32 a, u32, u32 c, u32* out) {
    u32 d = *(u32*)((char*)this + 4);
    if (d == a) {
        u32 e = c + d;
        if (e >= d && e <= *(u32*)((char*)this + 0xc)) {
            *(u32*)((char*)this + 0x10) = e;
            *out = e - d;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x005ac3d0 ?f@S_005ac3d0@w53f@@QAEHH@Z size=36
struct S_005ac3d0 { int f(int idx); };
int S_005ac3d0::f(int idx) {
    int* p = *(int**)((char*)this + 0x20);
    if (p) {
        int v = p[idx];
        if (v >= 0 || v == -2) return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x005acb10 ?f@S_005acb10@w53f@@QAEPAXI@Z size=29
struct S_005acb10 { void* f(u32 v); };
void* S_005acb10::f(u32 v) {
    *(u16*)((char*)this + 6) = 1;
    *(u32*)this = 0x00bf03d0u;
    *(u32*)((char*)this + 8) = ~v;
    return this;
}

// FUNCTION: SpinTires.exe 0x005b5a50 ?f@S_005b5a50@w53f@@QAEPAEPAE@Z size=16
struct S_005b5a50 { u8* f(u8* out); };
u8* S_005b5a50::f(u8* out) { *out = (*(u32*)((char*)this + 0x10) == 0xffffffffu); return out; }

// FUNCTION: SpinTires.exe 0x005bee60 ?f@S_005bee60@w53f@@QAE_KI@Z size=19
struct S_005bee60 { unsigned long long f(u32 i); };
unsigned long long S_005bee60::f(u32 i) {
    return *(unsigned long long*)(*(u32*)this + i * 16);
}

// FUNCTION: SpinTires.exe 0x0096d220 ?f@S_0096d220@w53f@@QAEXII@Z size=7
struct S_0096d220 { void f(u32 a, u32 b); };
void S_0096d220::f(u32, u32) { *(u8*)((char*)this + 0x40) = 1; }

} // namespace w53f
