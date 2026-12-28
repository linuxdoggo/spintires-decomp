#include "exe/exe_w.h"
#include "exe/hk_symmetric_agent.h"
#include "exe/wave38_shrink.h"

#include <math.h>

// ---------------------------------------------------------------------------
// SpinTires.exe 0x006c0000..0x006dffff clean ABI leaves (unit exe/exe_w).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Global slots holding function pointers (installed by one-line init stubs).
// ---------------------------------------------------------------------------
extern "C" void (*g_W_cc2ee0)();   // SpinTires.exe 0x00cc2ee0
extern "C" void (*g_W_cc2ee4)();   // SpinTires.exe 0x00cc2ee4
extern "C" void (*g_W_cc2ee8)();   // SpinTires.exe 0x00cc2ee8
extern "C" void (*g_W_cc2eec)();   // SpinTires.exe 0x00cc2eec
extern "C" void (*g_W_cc2ed4)();   // SpinTires.exe 0x00cc2ed4
extern "C" void FUN_006c4f40();
extern "C" void FUN_006c71e0();
extern "C" void FUN_006c7cf0();
extern "C" void FUN_006c8e70();
extern "C" void FUN_006d2d10();

// ---------------------------------------------------------------------------
// Function-pointer installation stubs: [global] = &impl.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006c4fd0 _W_6c4fd0 size=11
// RELOC: 0x2 DIR32 _g_W_cc2ee0
// RELOC: 0x6 DIR32 _FUN_006c4f40
extern "C" void __cdecl W_6c4fd0() {
    g_W_cc2ee0 = FUN_006c4f40;
}

// FUNCTION: SpinTires.exe 0x006c7240 _W_6c7240 size=11
// RELOC: 0x2 DIR32 _g_W_cc2ee4
// RELOC: 0x6 DIR32 _FUN_006c71e0
extern "C" void __cdecl W_6c7240() {
    g_W_cc2ee4 = FUN_006c71e0;
}

// FUNCTION: SpinTires.exe 0x006c7d50 _W_6c7d50 size=11
// RELOC: 0x2 DIR32 _g_W_cc2ee8
// RELOC: 0x6 DIR32 _FUN_006c7cf0
extern "C" void __cdecl W_6c7d50() {
    g_W_cc2ee8 = FUN_006c7cf0;
}

// FUNCTION: SpinTires.exe 0x006c8f30 _W_6c8f30 size=11
// RELOC: 0x2 DIR32 _g_W_cc2eec
// RELOC: 0x6 DIR32 _FUN_006c8e70
extern "C" void __cdecl W_6c8f30() {
    g_W_cc2eec = FUN_006c8e70;
}

// FUNCTION: SpinTires.exe 0x006d2d50 _W_6d2d50 size=11
// RELOC: 0x2 DIR32 _g_W_cc2ed4
// RELOC: 0x6 DIR32 _FUN_006d2d10
extern "C" void __cdecl W_6d2d50() {
    g_W_cc2ed4 = FUN_006d2d10;
}

// ---------------------------------------------------------------------------
// Three-word "empty triple" initializers: { 0, 0, 0x80000000 } returning this.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006d52d0 @W_6d52d0@4 size=23
extern "C" WTriple* __fastcall W_6d52d0(WTriple* self) {
    self->m_a = 0;
    self->m_b = 0;
    self->m_c = 0x80000000;
    return self;
}

// FUNCTION: SpinTires.exe 0x006d5370 @W_6d5370@4 size=23
extern "C" WTriple* __fastcall W_6d5370(WTriple* self) {
    self->m_a = 0;
    self->m_b = 0;
    self->m_c = 0x80000000;
    return self;
}

// FUNCTION: SpinTires.exe 0x006d55d0 @W_6d55d0@4 size=23
extern "C" WTriple* __fastcall W_6d55d0(WTriple* self) {
    self->m_a = 0;
    self->m_b = 0;
    self->m_c = 0x80000000;
    return self;
}

// FUNCTION: SpinTires.exe 0x006d5880 @W_6d5880@4 size=23
extern "C" WTriple* __fastcall W_6d5880(WTriple* self) {
    self->m_a = 0;
    self->m_b = 0;
    self->m_c = 0x80000000;
    return self;
}

// FUNCTION: SpinTires.exe 0x006d59d0 @W_6d59d0@4 size=23
extern "C" WTriple* __fastcall W_6d59d0(WTriple* self) {
    self->m_a = 0;
    self->m_b = 0;
    self->m_c = 0x80000000;
    return self;
}

// FUNCTION: SpinTires.exe 0x006d5a70 @W_6d5a70@4 size=23
extern "C" WTriple* __fastcall W_6d5a70(WTriple* self) {
    self->m_a = 0;
    self->m_b = 0;
    self->m_c = 0x80000000;
    return self;
}

// FUNCTION: SpinTires.exe 0x006d66f0 @W_6d66f0@4 size=23
extern "C" WTriple* __fastcall W_6d66f0(WTriple* self) {
    self->m_a = 0;
    self->m_b = 0;
    self->m_c = 0x80000000;
    return self;
}

// FUNCTION: SpinTires.exe 0x006d6730 @W_6d6730@4 size=23
extern "C" WTriple* __fastcall W_6d6730(WTriple* self) {
    self->m_a = 0;
    self->m_b = 0;
    self->m_c = 0x80000000;
    return self;
}

// FUNCTION: SpinTires.exe 0x006d6750 @W_6d6750@4 size=23
extern "C" WTriple* __fastcall W_6d6750(WTriple* self) {
    self->m_a = 0;
    self->m_b = 0;
    self->m_c = 0x80000000;
    return self;
}

// FUNCTION: SpinTires.exe 0x006d6770 @W_6d6770@4 size=23
extern "C" WTriple* __fastcall W_6d6770(WTriple* self) {
    self->m_a = 0;
    self->m_b = 0;
    self->m_c = 0x80000000;
    return self;
}

// FUNCTION: SpinTires.exe 0x006d6790 @W_6d6790@4 size=23
extern "C" WTriple* __fastcall W_6d6790(WTriple* self) {
    self->m_a = 0;
    self->m_b = 0;
    self->m_c = 0x80000000;
    return self;
}

// FUNCTION: SpinTires.exe 0x006d96d0 @W_6d96d0@4 size=23
extern "C" WTriple* __fastcall W_6d96d0(WTriple* self) {
    self->m_a = 0;
    self->m_b = 0;
    self->m_c = 0x80000000;
    return self;
}

// FUNCTION: SpinTires.exe 0x006dc340 @W_6dc340@4 size=23
extern "C" WTriple* __fastcall W_6dc340(WTriple* self) {
    self->m_a = 0;
    self->m_b = 0;
    self->m_c = 0x80000000;
    return self;
}

// FUNCTION: SpinTires.exe 0x006dcbd0 @W_6dcbd0@4 size=23
extern "C" WTriple* __fastcall W_6dcbd0(WTriple* self) {
    self->m_a = 0;
    self->m_b = 0;
    self->m_c = 0x80000000;
    return self;
}

// ---------------------------------------------------------------------------
// Element-count clear: m_count = 0.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006d5b10 @W_6d5b10@4 size=8
extern "C" void __fastcall W_6d5b10(WVec* self) {
    self->m_count = 0;
}

// FUNCTION: SpinTires.exe 0x006d5b40 @W_6d5b40@4 size=8
extern "C" void __fastcall W_6d5b40(WVec* self) {
    self->m_count = 0;
}

// FUNCTION: SpinTires.exe 0x006d6d20 @W_6d6d20@4 size=8
extern "C" void __fastcall W_6d6d20(WVec* self) {
    self->m_count = 0;
}

// FUNCTION: SpinTires.exe 0x006d7500 @W_6d7500@4 size=8
extern "C" void __fastcall W_6d7500(WVec* self) {
    self->m_count = 0;
}

// FUNCTION: SpinTires.exe 0x006d7510 @W_6d7510@4 size=8
extern "C" void __fastcall W_6d7510(WVec* self) {
    self->m_count = 0;
}

// FUNCTION: SpinTires.exe 0x006dcc30 @W_6dcc30@4 size=8
extern "C" void __fastcall W_6dcc30(WVec* self) {
    self->m_count = 0;
}

// FUNCTION: SpinTires.exe 0x006dcc40 @W_6dcc40@4 size=8
extern "C" void __fastcall W_6dcc40(WVec* self) {
    self->m_count = 0;
}

// FUNCTION: SpinTires.exe 0x006dcc50 @W_6dcc50@4 size=8
extern "C" void __fastcall W_6dcc50(WVec* self) {
    self->m_count = 0;
}

// FUNCTION: SpinTires.exe 0x006dcc60 @W_6dcc60@4 size=8
extern "C" void __fastcall W_6dcc60(WVec* self) {
    self->m_count = 0;
}

// FUNCTION: SpinTires.exe 0x006dcc70 @W_6dcc70@4 size=8
extern "C" void __fastcall W_6dcc70(WVec* self) {
    self->m_count = 0;
}

// FUNCTION: SpinTires.exe 0x006dedf0 @W_6dedf0@4 size=8
extern "C" void __fastcall W_6dedf0(WVec* self) {
    self->m_count = 0;
}

// FUNCTION: SpinTires.exe 0x006df140 @W_6df140@4 size=8
extern "C" void __fastcall W_6df140(WVec* self) {
    self->m_count = 0;
}

// ---------------------------------------------------------------------------
// Reference/flag word getter: m_refs & 0x3fffffff.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006d5740 @W_6d5740@4 size=9
extern "C" u32 __fastcall W_6d5740(WRefObj* self) {
    return self->m_refs & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x006d57d0 @W_6d57d0@4 size=9
extern "C" u32 __fastcall W_6d57d0(WRefObj* self) {
    return self->m_refs & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x006d5940 @W_6d5940@4 size=9
extern "C" u32 __fastcall W_6d5940(WRefObj* self) {
    return self->m_refs & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x006d5ba0 @W_6d5ba0@4 size=9
extern "C" u32 __fastcall W_6d5ba0(WRefObj* self) {
    return self->m_refs & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x006d5bd0 @W_6d5bd0@4 size=9
extern "C" u32 __fastcall W_6d5bd0(WRefObj* self) {
    return self->m_refs & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x006dc3e0 @W_6dc3e0@4 size=9
extern "C" u32 __fastcall W_6dc3e0(WRefObj* self) {
    return self->m_refs & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x006dc410 @W_6dc410@4 size=9
extern "C" u32 __fastcall W_6dc410(WRefObj* self) {
    return self->m_refs & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x006dc440 @W_6dc440@4 size=9
extern "C" u32 __fastcall W_6dc440(WRefObj* self) {
    return self->m_refs & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x006dc470 @W_6dc470@4 size=9
extern "C" u32 __fastcall W_6dc470(WRefObj* self) {
    return self->m_refs & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x006dc4a0 @W_6dc4a0@4 size=9
extern "C" u32 __fastcall W_6dc4a0(WRefObj* self) {
    return self->m_refs & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x006deda0 @W_6deda0@4 size=9
extern "C" u32 __fastcall W_6deda0(WRefObj* self) {
    return self->m_refs & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x006df0f0 @W_6df0f0@4 size=9
extern "C" u32 __fastcall W_6df0f0(WRefObj* self) {
    return self->m_refs & 0x3fffffff;
}

// ---------------------------------------------------------------------------
// Element accessors over a pointer/count vector of 4-byte elements.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006d5300 @W_6d5300@12 size=12
extern "C" void* __fastcall W_6d5300(WVec* self, int pad, int index) {
    return static_cast<int*>(self->m_data) + index;
}

// FUNCTION: SpinTires.exe 0x006d5310 @W_6d5310@12 size=12
extern "C" void* __fastcall W_6d5310(WVec* self, int pad, int index) {
    return static_cast<int*>(self->m_data) + index;
}

// FUNCTION: SpinTires.exe 0x006d55c0 @W_6d55c0@12 size=12
extern "C" void* __fastcall W_6d55c0(WVec* self, int pad, int index) {
    return static_cast<int*>(self->m_data) + index;
}

// FUNCTION: SpinTires.exe 0x006d5600 @W_6d5600@12 size=12
extern "C" void* __fastcall W_6d5600(WVec* self, int pad, int index) {
    return static_cast<int*>(self->m_data) + index;
}

// FUNCTION: SpinTires.exe 0x006d5630 @W_6d5630@12 size=12
extern "C" void* __fastcall W_6d5630(WVec* self, int pad, int index) {
    return static_cast<int*>(self->m_data) + index;
}

// FUNCTION: SpinTires.exe 0x006d5670 @W_6d5670@12 size=12
extern "C" void* __fastcall W_6d5670(WVec* self, int pad, int index) {
    return static_cast<int*>(self->m_data) + index;
}

// FUNCTION: SpinTires.exe 0x006d7230 @W_6d7230@12 size=12
extern "C" void* __fastcall W_6d7230(WVec* self, int pad, int index) {
    return static_cast<int*>(self->m_data) + index;
}

// FUNCTION: SpinTires.exe 0x006dea90 @W_6dea90@12 size=12
extern "C" void* __fastcall W_6dea90(WVec* self, int pad, int index) {
    return static_cast<int*>(self->m_data) + index;
}

// One-past-the-end and last-element accessors on the same layout.

// FUNCTION: SpinTires.exe 0x006d5360 @W_6d5360@4 size=9
extern "C" void* __fastcall W_6d5360(WVec* self) {
    return static_cast<int*>(self->m_data) + self->m_count;
}

// FUNCTION: SpinTires.exe 0x006d5750 @W_6d5750@4 size=9
extern "C" void* __fastcall W_6d5750(WVec* self) {
    return static_cast<int*>(self->m_data) + self->m_count;
}

// FUNCTION: SpinTires.exe 0x006d5320 @W_6d5320@4 size=10
extern "C" void* __fastcall W_6d5320(WVec* self) {
    return static_cast<int*>(self->m_data) + self->m_count - 1;
}

// ---------------------------------------------------------------------------
// Three-argument setters: { a, b, c } stored in that order.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006d5760 @W_6d5760@20 size=23
extern "C" void __fastcall W_6d5760(WTriple* self, int pad, int a, int b, int c) {
    self->m_a = a;
    self->m_b = b;
    self->m_c = c;
}

// FUNCTION: SpinTires.exe 0x006d57e0 @W_6d57e0@20 size=23
extern "C" void __fastcall W_6d57e0(WTriple* self, int pad, int a, int b, int c) {
    self->m_a = a;
    self->m_b = b;
    self->m_c = c;
}

// FUNCTION: SpinTires.exe 0x006d58a0 @W_6d58a0@20 size=23
extern "C" void __fastcall W_6d58a0(WTriple* self, int pad, int a, int b, int c) {
    self->m_a = a;
    self->m_b = b;
    self->m_c = c;
}

// FUNCTION: SpinTires.exe 0x006d5a00 @W_6d5a00@20 size=23
extern "C" void __fastcall W_6d5a00(WTriple* self, int pad, int a, int b, int c) {
    self->m_a = a;
    self->m_b = b;
    self->m_c = c;
}

// FUNCTION: SpinTires.exe 0x006d5aa0 @W_6d5aa0@20 size=23
extern "C" void __fastcall W_6d5aa0(WTriple* self, int pad, int a, int b, int c) {
    self->m_a = a;
    self->m_b = b;
    self->m_c = c;
}

// ---------------------------------------------------------------------------
// Pointer + flag-word setters (the flag word keeps its 0x80000000 tag bit).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006d52b0 @W_6d52b0@20 size=31
extern "C" WTriple* __fastcall W_6d52b0(WTriple* self, int pad, int a, int b, u32 flags) {
    self->m_a = a;
    self->m_b = b;
    self->m_c = flags | 0x80000000;
    return self;
}

// FUNCTION: SpinTires.exe 0x006d6710 @W_6d6710@20 size=31
extern "C" WTriple* __fastcall W_6d6710(WTriple* self, int pad, int a, int b, u32 flags) {
    self->m_a = a;
    self->m_b = b;
    self->m_c = flags | 0x80000000;
    return self;
}

// FUNCTION: SpinTires.exe 0x006d96f0 @W_6d96f0@16 size=31
extern "C" WTriple* __fastcall W_6d96f0(WTriple* self, int pad, int a, u32 flags) {
    self->m_a = a;
    self->m_b = 0;
    self->m_c = flags | 0x80000000;
    return self;
}

// ---------------------------------------------------------------------------
// Single-field stores.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006d5700 @W_6d5700@12 size=9
extern "C" void __fastcall W_6d5700(void** self, int pad, void* value) {
    *self = value;
}

// FUNCTION: SpinTires.exe 0x006c0be0 @W_6c0be0@12 size=9
extern "C" void __fastcall W_6c0be0(void** self, int pad, void* value) {
    *self = value;
}

// FUNCTION: SpinTires.exe 0x006c5760 @W_6c5760@12 size=9
extern "C" void __fastcall W_6c5760(void** self, int pad, void* value) {
    *self = value;
}

// FUNCTION: SpinTires.exe 0x006c7300 @W_6c7300@12 size=9
extern "C" void __fastcall W_6c7300(void** self, int pad, void* value) {
    *self = value;
}

// FUNCTION: SpinTires.exe 0x006d6850 @W_6d6850@12 size=10
extern "C" void __fastcall W_6d6850(WVec* self, int pad, int value) {
    self->m_count = value;
}

// FUNCTION: SpinTires.exe 0x006d68e0 @W_6d68e0@12 size=10
extern "C" void __fastcall W_6d68e0(WVec* self, int pad, int value) {
    self->m_count = value;
}

// FUNCTION: SpinTires.exe 0x006d6c90 @W_6d6c90@12 size=10
extern "C" void __fastcall W_6d6c90(WVec* self, int pad, int value) {
    self->m_count = value;
}

// ---------------------------------------------------------------------------
// Tagged pointer accessor: (m_ptr & ~1) + byteOffset.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006d5d00 @W_6d5d00@12 size=13
extern "C" char* __fastcall W_6d5d00(WTaggedPtr* self, int pad, int offset) {
    return reinterpret_cast<char*>(self->m_ptr & ~1u) + offset;
}

// ---------------------------------------------------------------------------
// x87 float stores and scalar helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006c2e70 @W_6c2e70@12 size=12
extern "C" void __fastcall W_6c2e70(float* self, int pad, int index) {
    self[index] = 0.0f;
}

// FUNCTION: SpinTires.exe 0x006c2fe0 @W_6c2fe0@12 size=12
extern "C" void __fastcall W_6c2fe0(float* self, int pad, int index) {
    self[index] = 0.0f;
}

// FUNCTION: SpinTires.exe 0x006c4fe0 @W_6c4fe0@12 size=10
extern "C" void __fastcall W_6c4fe0(void* self, int pad, float value) {
    *reinterpret_cast<float*>(static_cast<char*>(self) + 0x1c) = value;
}

// FUNCTION: SpinTires.exe 0x006c0de0 _W_6c0de0 size=15
extern "C" float __cdecl W_6c0de0(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x006c96d0 _W_6c96d0 size=15
extern "C" float __cdecl W_6c96d0(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x006df590 _W_6df590 size=15
extern "C" float __cdecl W_6df590(float x) {
    x = fabsf(x);
    return x;
}

// ---------------------------------------------------------------------------
// Integer pair sum (arguments added in reverse load order).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006d5580 _W_6d5580 size=11
extern "C" int __cdecl W_6d5580(int a, int b) {
    return b + a;
}

// FUNCTION: SpinTires.exe 0x006d56a0 _W_6d56a0 size=11
extern "C" int __cdecl W_6d56a0(int a, int b) {
    return b + a;
}

// FUNCTION: SpinTires.exe 0x006d56b0 _W_6d56b0 size=11
extern "C" int __cdecl W_6d56b0(int a, int b) {
    return b + a;
}

// FUNCTION: SpinTires.exe 0x006d5b70 _W_6d5b70 size=11
extern "C" int __cdecl W_6d5b70(int a, int b) {
    return b + a;
}

// ---------------------------------------------------------------------------
// Bounds-checked append: if (*count < limit) { dst[*count] = value; ++*count; }
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006c01f0 _W_6c01f0 size=28
extern "C" void __cdecl W_6c01f0(int value, int* dst, int* count, int limit) {
    if (*count < limit) {
        dst[*count] = value;
        ++*count;
    }
}

// ---------------------------------------------------------------------------
// Broadcast fill: dst[0..n) = *src.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006c0220 _W_6c0220 size=33
extern "C" void __cdecl W_6c0220(int* dst, int n, int* src) {
    for (int i = 0; i < n; ++i) {
        dst[i] = *src;
    }
}

// ---------------------------------------------------------------------------
// Vtable / function-table installers (single store into the object head).
// The absolute addresses live in the exe image; each is declared as an
// extern global and pinned by a RELOC line (SpinTires.exe has no .reloc).
// ---------------------------------------------------------------------------

extern "C" int g_W_bf7ef8;
extern "C" int g_W_bf7f08;
extern "C" int g_W_bf64d4;
extern "C" int g_W_bf64ec;
extern "C" int g_W_bf6500;
extern "C" int g_W_bf64e0;
extern "C" int g_W_bf7f18;
extern "C" int g_W_bf5f4c;
extern "C" int g_W_bf81ac;
extern "C" int g_W_bf8250;

// FUNCTION: SpinTires.exe 0x006db450 @W_6db450@12 size=11
// RELOC: 0x4 DIR32 _g_W_bf7ef8
extern "C" void** __fastcall W_6db450(void** self, int pad, int unused) {
    *self = &g_W_bf7ef8;
    return self;
}

// FUNCTION: SpinTires.exe 0x006db480 @W_6db480@12 size=11
// RELOC: 0x4 DIR32 _g_W_bf7f08
extern "C" void** __fastcall W_6db480(void** self, int pad, int unused) {
    *self = &g_W_bf7f08;
    return self;
}

// FUNCTION: SpinTires.exe 0x006db4a0 @W_6db4a0@4 size=9
// RELOC: 0x4 DIR32 _g_W_bf64d4
extern "C" void** __fastcall W_6db4a0(void** self) {
    *self = &g_W_bf64d4;
    return self;
}

// FUNCTION: SpinTires.exe 0x006db4b0 @W_6db4b0@4 size=9
// RELOC: 0x4 DIR32 _g_W_bf64ec
extern "C" void** __fastcall W_6db4b0(void** self) {
    *self = &g_W_bf64ec;
    return self;
}

// FUNCTION: SpinTires.exe 0x006db4c0 @W_6db4c0@4 size=9
// RELOC: 0x4 DIR32 _g_W_bf6500
extern "C" void** __fastcall W_6db4c0(void** self) {
    *self = &g_W_bf6500;
    return self;
}

// FUNCTION: SpinTires.exe 0x006db4d0 @W_6db4d0@4 size=9
// RELOC: 0x4 DIR32 _g_W_bf64e0
extern "C" void** __fastcall W_6db4d0(void** self) {
    *self = &g_W_bf64e0;
    return self;
}

// FUNCTION: SpinTires.exe 0x006db5a0 @W_6db5a0@4 size=9
// RELOC: 0x4 DIR32 _g_W_bf7f18
extern "C" void** __fastcall W_6db5a0(void** self) {
    *self = &g_W_bf7f18;
    return self;
}

// FUNCTION: SpinTires.exe 0x006dc900 @W_6dc900@12 size=11
// RELOC: 0x4 DIR32 _g_W_bf5f4c
extern "C" void** __fastcall W_6dc900(void** self, int pad, int unused) {
    *self = &g_W_bf5f4c;
    return self;
}

// FUNCTION: SpinTires.exe 0x006dd6c0 @W_6dd6c0@12 size=11
// RELOC: 0x4 DIR32 _g_W_bf81ac
extern "C" void** __fastcall W_6dd6c0(void** self, int pad, int unused) {
    *self = &g_W_bf81ac;
    return self;
}

// FUNCTION: SpinTires.exe 0x006dda00 @W_6dda00@12 size=11
// RELOC: 0x4 DIR32 _g_W_bf8250
extern "C" void** __fastcall W_6dda00(void** self, int pad, int unused) {
    *self = &g_W_bf8250;
    return self;
}

extern "C" int g_W_bece58;
extern "C" float g_W_c56dc8;
extern "C" int g_W_bf65d4;
extern "C" int g_W_bf662c;
extern "C" int g_W_bf664c;
extern "C" int g_W_bf6810;
extern "C" int g_W_bf7f60;
extern "C" int g_W_bf7f54;
extern "C" int g_W_bf7f40;
extern "C" int g_W_bf7f34;
extern "C" int g_W_bf7f28;
extern "C" int g_W_bf81a0;
extern "C" int g_W_bf8190;

// FUNCTION: SpinTires.exe 0x006c09a0 @W_6c09a0@4 size=35
// RELOC: 0x3 DIR32 _g_W_bf64e0
// RELOC: 0xa DIR32 _g_W_bf6500
// RELOC: 0x11 DIR32 _g_W_bf64ec
// RELOC: 0x18 DIR32 _g_W_bf64d4
// RELOC: 0x1e DIR32 _g_W_bece58
extern "C" __declspec(noinline) void __fastcall W_6c09a0(void* self) {
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x14) = &g_W_bf64e0;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x10) = &g_W_bf6500;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x0c) = &g_W_bf64ec;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x08) = &g_W_bf64d4;
    *reinterpret_cast<void**>(self) = &g_W_bece58;
}

// FUNCTION: SpinTires.exe 0x006c0c20 @W_6c0c20@4 size=35
// RELOC: 0x3 DIR32 _g_W_bf64e0
// RELOC: 0xa DIR32 _g_W_bf6500
// RELOC: 0x11 DIR32 _g_W_bf64ec
// RELOC: 0x18 DIR32 _g_W_bf64d4
// RELOC: 0x1e DIR32 _g_W_bece58
extern "C" void __fastcall W_6c0c20(void* self) {
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x14) = &g_W_bf64e0;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x10) = &g_W_bf6500;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x0c) = &g_W_bf64ec;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x08) = &g_W_bf64d4;
    *reinterpret_cast<void**>(self) = &g_W_bece58;
}

// FUNCTION: SpinTires.exe 0x006c5060 @W_6c5060@4 size=18
// RELOC: 0x2 DIR32 _g_W_c56dc8
// RELOC: 0xd DIR32 _g_W_bf65d4
extern "C" void* __fastcall W_6c5060(void* self) {
    *reinterpret_cast<float*>(static_cast<char*>(self) + 4) = g_W_c56dc8;
    *reinterpret_cast<void**>(self) = &g_W_bf65d4;
    return self;
}

// FUNCTION: SpinTires.exe 0x006c50e0 @W_6c50e0@12 size=27
// RELOC: 0x2 DIR32 _g_W_c56dc8
// RELOC: 0x11 DIR32 _g_W_bf662c
extern "C" void* __fastcall W_6c50e0(void* self, int pad, void* p) {
    *reinterpret_cast<float*>(static_cast<char*>(self) + 4) = g_W_c56dc8;
    *reinterpret_cast<void**>(self) = &g_W_bf662c;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 8) = p;
    return self;
}

// FUNCTION: SpinTires.exe 0x006c5160 @W_6c5160@12 size=22
// RELOC: 0xc DIR32 _g_W_bf664c
extern "C" void* __fastcall W_6c5160(void* self, int pad, void* p) {
    *reinterpret_cast<u8*>(static_cast<char*>(self) + 4) = 0;
    *reinterpret_cast<void**>(self) = &g_W_bf664c;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 8) = p;
    return self;
}

// FUNCTION: SpinTires.exe 0x006c7e60 @W_6c7e60@12 size=27
// RELOC: 0x14 DIR32 _g_W_bf6810
extern "C" void* __fastcall W_6c7e60(void* self, int pad, void* p) {
    *reinterpret_cast<u16*>(static_cast<char*>(self) + 6) = 1;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 8) = p;
    *reinterpret_cast<void**>(self) = &g_W_bf6810;
    return self;
}

// Residue: target `mov dword ptr [eax+0x8], _g_W_bf64d4` vs base `mov dword ptr [eax], _g_W_bf7f60` (referent).
// FUNCTION: SpinTires.exe 0x006dc630 @W_6dc630@12 size=67
// RELOC: 0x5 DIR32 _g_W_bf64d4
// RELOC: 0xc DIR32 _g_W_bf64ec
// RELOC: 0x13 DIR32 _g_W_bf6500
// RELOC: 0x1a DIR32 _g_W_bf64e0
// RELOC: 0x20 DIR32 _g_W_bf7f60
// RELOC: 0x27 DIR32 _g_W_bf7f54
// RELOC: 0x2e DIR32 _g_W_bf7f40
// RELOC: 0x35 DIR32 _g_W_bf7f34
// RELOC: 0x3c DIR32 _g_W_bf7f28
extern "C" void* __fastcall W_6dc630(void* self, int pad, int unused) {
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x08) = &g_W_bf64d4;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x0c) = &g_W_bf64ec;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x10) = &g_W_bf6500;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x14) = &g_W_bf64e0;
    *reinterpret_cast<void**>(self) = &g_W_bf7f60;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x08) = &g_W_bf7f54;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x0c) = &g_W_bf7f40;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x10) = &g_W_bf7f34;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x14) = &g_W_bf7f28;
    return self;
}

// Residue: target `mov dword ptr [eax+0x8], _g_W_bf7f18` vs base `mov dword ptr [eax], _g_W_bf81a0` (referent).
// FUNCTION: SpinTires.exe 0x006dd620 @W_6dd620@12 size=25
// RELOC: 0x5 DIR32 _g_W_bf7f18
// RELOC: 0xb DIR32 _g_W_bf81a0
// RELOC: 0x12 DIR32 _g_W_bf8190
extern "C" void* __fastcall W_6dd620(void* self, int pad, int unused) {
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x08) = &g_W_bf7f18;
    *reinterpret_cast<void**>(self) = &g_W_bf81a0;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x08) = &g_W_bf8190;
    return self;
}

// ---------------------------------------------------------------------------
// Two-word bit-pattern comparison helpers.
// ---------------------------------------------------------------------------

// Residue: target `mov eax, [ecx+0x4]` vs base `mov eax, [edx+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006d5120 @W_6d5120@12 size=24
extern "C" int __fastcall W_6d5120(int* self, int pad, int* other) {
    return ((other[1] - self[0]) | (self[1] - other[0])) & 0x80008000;
}

// FUNCTION: SpinTires.exe 0x006d5250 @W_6d5250@12 size=17
extern "C" u8* __fastcall W_6d5250(void* self, int pad, u8* out) {
    *out = (*reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) != *reinterpret_cast<int*>(self));
    return out;
}

// FUNCTION: SpinTires.exe 0x006d5c40 @W_6d5c40@16 size=22
extern "C" void __fastcall W_6d5c40(u16* self, int pad, u8* out, u16* other) {
    *out = *self < *other;
}

// FUNCTION: SpinTires.exe 0x006d7520 _W_6d7520@8 size=21
extern "C" int __stdcall W_6d7520(u16* a, u16* b) {
    return *a < *b;
}

// ---------------------------------------------------------------------------
// Grid lookup: byte key at this + ((row + 13) << 5) + col selects a 20-byte
// record in the table at +0x9A4; returns the record's first word.
// ---------------------------------------------------------------------------

// Residue: target `<nop>` vs base `mov edx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006c8f40 @W_6c8f40@16 size=31
extern "C" int __fastcall W_6c8f40(char* self, int pad, int row, int col) {
    u8 index = self[((row + 13) << 5) + col];
    return *reinterpret_cast<int*>(self + 0x9a4 + index * 20);
}

// Residue: target `<nop>` vs base `mov edx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006c8f60 @W_6c8f60@16 size=31
extern "C" int __fastcall W_6c8f60(char* self, int pad, int row, int col) {
    u8 index = self[((row + 13) << 5) + col];
    return *reinterpret_cast<int*>(self + 0x9a8 + index * 20);
}

// Residue: target `<nop>` vs base `mov edx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006c8f80 @W_6c8f80@16 size=31
extern "C" int __fastcall W_6c8f80(char* self, int pad, int row, int col) {
    u8 index = self[((row + 13) << 5) + col];
    return *reinterpret_cast<int*>(self + 0x9ac + index * 20);
}

// ---------------------------------------------------------------------------
// Vector push_back / append helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006d67b0 @W_6d67b0@12 size=26
extern "C" void __fastcall W_6d67b0(WVec* self, int pad, int* value) {
    int* slot = static_cast<int*>(self->m_data) + self->m_count;
    if (slot) {
        *slot = *value;
    }
    ++self->m_count;
}

// Residue: target `lea eax, [edx+eax*0x4]` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x006d6d30 @W_6d6d30@12 size=22
extern "C" void __fastcall W_6d6d30(WVec* self, int pad, int* value) {
    int* slot = static_cast<int*>(self->m_data) + self->m_count;
    *slot = *value;
    ++self->m_count;
}

// ---------------------------------------------------------------------------
// Broadcast copies: the source is read once and written to every element.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006d5780 _W_6d5780 size=35
extern "C" void __cdecl W_6d5780(int* dst, int n, int* src) {
    if (n <= 0) {
        return;
    }
    int* d = dst;
    int* s = src;
    do {
        if (d) {
            *d = *s;
        }
        ++d;
    } while (--n);
}

// FUNCTION: SpinTires.exe 0x006d7360 _W_6d7360 size=41
extern "C" void __cdecl W_6d7360(int* dst, int n, int* src) {
    if (n <= 0) {
        return;
    }
    int* d = dst;
    int* s = src;
    do {
        if (d) {
            d[0] = s[0];
            d[1] = s[1];
        }
        d += 2;
    } while (--n);
}

// FUNCTION: SpinTires.exe 0x006d5960 _W_6d5960 size=33
extern "C" void __cdecl W_6d5960(int* dst, int n, int* src) {
    for (int i = 0; i < n; ++i) {
        dst[i] = *src;
    }
}

// ---------------------------------------------------------------------------
// Float bit-pattern to shifted integer (extract exponent + mantissa).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006d5390 _W_6d5390 size=66
extern "C" int __cdecl W_6d5390(float x) {
    float value = x;
    u32 bits = *reinterpret_cast<u32*>(&value);
    int exponent = ((bits >> 23) & 0xff) - 0x7f;
    if (exponent < 0 || (bits & 0x80000000)) {
        return 0;
    }
    u32 mantissa = (bits & 0x7fffff) | 0x800000;
    if (exponent > 0x17) {
        return mantissa << (exponent - 0x17);
    }
    return mantissa >> (0x17 - exponent);
}

// ---------------------------------------------------------------------------
// x87 interpolation helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006de8f0 @W_6de8f0@12 size=38
extern "C" float __fastcall W_6de8f0(void* self, int pad, u16 index) {
    float scale = *reinterpret_cast<float*>(static_cast<char*>(self) + 0x94);
    float bias = *reinterpret_cast<float*>(static_cast<char*>(self) + 0x90);
    return scale * static_cast<float>(index) + bias;
}

// FUNCTION: SpinTires.exe 0x006d51c0 _W_6d51c0 size=43
extern "C" void __cdecl W_6d51c0(int i, float* out, u16* scale, float* delta, float* base) {
    out[i] = delta[i] * static_cast<float>(*scale) - base[i];
}

// FUNCTION: SpinTires.exe 0x006c2ff0 @W_6c2ff0@20 size=70
extern "C" void __fastcall W_6c2ff0(float* self, int pad, float* a, float* b, float* sp) {
    float s = *sp;
    self[0] = a[0] + b[0] * s;
    self[1] = a[1] + b[1] * s;
    self[2] = a[2] + b[2] * s;
    self[3] = a[3] + b[3] * s;
}

// ---------------------------------------------------------------------------
// More small accessors / setters / initializers.
// ---------------------------------------------------------------------------

extern "C" int g_W_bf5fdc;
extern "C" int g_W_bf9cfc;
extern "C" int g_W_bf6370;
extern "C" int g_W_bf7f08;
extern "C" int g_W_bf65e4;
extern "C" int g_W_bf65c8;

// FUNCTION: SpinTires.exe 0x006d53f0 @W_6d53f0@12 size=12
extern "C" void* __fastcall W_6d53f0(void** self, int pad, int index) {
    return static_cast<char*>(*self) + (index << 4);
}

// FUNCTION: SpinTires.exe 0x006d5400 @W_6d5400@12 size=12
extern "C" void* __fastcall W_6d5400(void** self, int pad, int index) {
    return static_cast<char*>(*self) + (index << 4);
}

// FUNCTION: SpinTires.exe 0x006d55b0 @W_6d55b0@12 size=12
extern "C" void* __fastcall W_6d55b0(void** self, int pad, int index) {
    return static_cast<char*>(*self) + (index << 5);
}

// FUNCTION: SpinTires.exe 0x006c2f00 @W_6c2f00@12 size=15
extern "C" void* __fastcall W_6c2f00(void* self, int pad, int index) {
    return static_cast<char*>(self) + ((index + 2) << 4);
}

// FUNCTION: SpinTires.exe 0x006c5790 @W_6c5790@12 size=15
extern "C" void __fastcall W_6c5790(int* self, int pad, int count) {
    *self += count * 48;
}

// FUNCTION: SpinTires.exe 0x006c8fb0 @W_6c8fb0@12 size=12
extern "C" char* __fastcall W_6c8fb0(char* self, int pad, char* out) {
    *out = self[4];
    return out;
}

// FUNCTION: SpinTires.exe 0x006dc2f0 @W_6dc2f0@12 size=9
extern "C" void __fastcall W_6dc2f0(char* self, int pad, char value) {
    *self = value;
}

// FUNCTION: SpinTires.exe 0x006de6a0 @W_6de6a0@12 size=9
extern "C" void __fastcall W_6de6a0(char* self, int pad, char value) {
    *self = value;
}

// FUNCTION: SpinTires.exe 0x006c95b0 _W_6c95b0 size=8
extern "C" int __cdecl W_6c95b0(int value) {
    return value & 1;
}

// FUNCTION: SpinTires.exe 0x006df960 _W_6df960@4 size=10
extern "C" void* __stdcall W_6df960(void* obj) {
    return *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x18);
}

// FUNCTION: SpinTires.exe 0x006d9590 @W_6d9590@12 size=24
extern "C" void* __fastcall W_6d9590(void* self, int pad, void* p) {
    *reinterpret_cast<void**>(self) = static_cast<char*>(self) + 0xc;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 4) = p;
    *reinterpret_cast<u32*>(static_cast<char*>(self) + 8) = 0x80000100;
    return self;
}

// FUNCTION: SpinTires.exe 0x006c3da0 @W_6c3da0@4 size=14
extern "C" void* __fastcall W_6c3da0(void* self) {
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x20) = 0;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x24) = 0;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x28) = 0;
    return self;
}

// FUNCTION: SpinTires.exe 0x006c4ff0 @W_6c4ff0@4 size=11
extern "C" void* __fastcall W_6c4ff0(void* self) {
    *reinterpret_cast<u8*>(static_cast<char*>(self) + 0x10) = 0;
    *reinterpret_cast<u8*>(static_cast<char*>(self) + 0x11) = 0;
    return self;
}

// FUNCTION: SpinTires.exe 0x006c50b0 @W_6c50b0@12 size=27
// RELOC: 0x11 DIR32 _g_W_bf65e4
extern "C" void* __fastcall W_6c50b0(void* self, int pad, void* p) {
    *reinterpret_cast<u16*>(static_cast<char*>(self) + 6) = 1;
    *reinterpret_cast<void**>(self) = &g_W_bf65e4;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 8) = p;
    return self;
}

// ---------------------------------------------------------------------------
// Overlay/module initializers: install a table of function pointers.
// ---------------------------------------------------------------------------

extern "C" int g_W_6fce30;
extern "C" int g_W_6c6b60;
extern "C" int g_W_6c6e70;
extern "C" int g_W_6c6d80;
extern "C" int g_W_6fc940;
extern "C" int g_W_6fc8e0;
extern "C" int g_W_6fc900;
extern "C" int g_W_6fc8c0;
extern "C" int g_W_6c76f0;
extern "C" int g_W_6c7a10;
extern "C" int g_W_6c7900;
extern "C" int g_W_6fd290;
extern "C" int g_W_6fd220;
extern "C" int g_W_6fd240;

// FUNCTION: SpinTires.exe 0x006c7180 _W_6c7180 size=81
// RELOC: 0x8 DIR32 _g_W_6fce30
// RELOC: 0xf DIR32 _g_W_6c6b60
// RELOC: 0x1c DIR32 _g_W_6c6e70
// RELOC: 0x23 DIR32 _g_W_6c6d80
// RELOC: 0x33 DIR32 _g_W_6fc940
// RELOC: 0x3a DIR32 _g_W_6fc8e0
// RELOC: 0x41 DIR32 _g_W_6fc900
// RELOC: 0x48 DIR32 _g_W_6fc8c0
extern "C" void __cdecl W_6c7180(void* obj) {
    *reinterpret_cast<void**>(obj) = &g_W_6fce30;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x28) = &g_W_6c6b60;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x24) = 0;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x08) = 0;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x2c) = &g_W_6c6e70;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x30) = &g_W_6c6d80;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x10) = 0;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x14) = 0;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x18) = &g_W_6fc940;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x1c) = &g_W_6fc8e0;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x20) = &g_W_6fc900;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x04) = &g_W_6fc8c0;
    *reinterpret_cast<u8*>(static_cast<char*>(obj) + 0x34) = 1;
}

// FUNCTION: SpinTires.exe 0x006c7c90 _W_6c7c90 size=81
// RELOC: 0x8 DIR32 _g_W_6fce30
// RELOC: 0xf DIR32 _g_W_6c76f0
// RELOC: 0x1c DIR32 _g_W_6c7a10
// RELOC: 0x23 DIR32 _g_W_6c7900
// RELOC: 0x33 DIR32 _g_W_6fd290
// RELOC: 0x3a DIR32 _g_W_6fd220
// RELOC: 0x41 DIR32 _g_W_6fd240
// RELOC: 0x48 DIR32 _g_W_6fc8c0
extern "C" void __cdecl W_6c7c90(void* obj) {
    *reinterpret_cast<void**>(obj) = &g_W_6fce30;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x28) = &g_W_6c76f0;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x24) = 0;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x08) = 0;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x2c) = &g_W_6c7a10;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x30) = &g_W_6c7900;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x10) = 0;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x14) = 0;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x18) = &g_W_6fd290;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x1c) = &g_W_6fd220;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x20) = &g_W_6fd240;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x04) = &g_W_6fc8c0;
    *reinterpret_cast<u8*>(static_cast<char*>(obj) + 0x34) = 1;
}

// ---------------------------------------------------------------------------
// Conditional vtables: install a base vtable, then a derived one.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006de4c0 _W_6de4c0 size=42
// RELOC: 0xf DIR32 _g_W_bf5fdc
// RELOC: 0x1e DIR32 _g_W_bf9cfc
extern "C" void __cdecl W_6de4c0(void* obj, int flag) {
    if (!obj) {
        return;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf9cfc;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0x1d;
}

// FUNCTION: SpinTires.exe 0x006de6d0 @W_6de6d0@12 size=38
// RELOC: 0x9 DIR32 _g_W_bf5fdc
// RELOC: 0x18 DIR32 _g_W_bf6370
extern "C" void* __fastcall W_6de6d0(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf6370;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x1a;
    return self;
}

// FUNCTION: SpinTires.exe 0x006de700 @W_6de700@12 size=38
// RELOC: 0x9 DIR32 _g_W_bf5fdc
// RELOC: 0x18 DIR32 _g_W_bf9cfc
extern "C" void* __fastcall W_6de700(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf9cfc;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x1d;
    return self;
}

// FUNCTION: SpinTires.exe 0x006db7e0 _W_6db7e0 size=15
// RELOC: 0xa DIR32 _g_W_bf7f08
extern "C" void __cdecl W_6db7e0(void* obj) {
    if (obj) {
        *reinterpret_cast<void**>(obj) = &g_W_bf7f08;
    }
}

// FUNCTION: SpinTires.exe 0x006dbe60 _W_6dbe60 size=15
// RELOC: 0xa DIR32 _g_W_bf5f4c
extern "C" void __cdecl W_6dbe60(void* obj) {
    if (obj) {
        *reinterpret_cast<void**>(obj) = &g_W_bf5f4c;
    }
}

// FUNCTION: SpinTires.exe 0x006dc180 _W_6dc180 size=15
// RELOC: 0xa DIR32 _g_W_bf81ac
extern "C" void __cdecl W_6dc180(void* obj) {
    if (obj) {
        *reinterpret_cast<void**>(obj) = &g_W_bf81ac;
    }
}

// FUNCTION: SpinTires.exe 0x006dc280 _W_6dc280 size=15
// RELOC: 0xa DIR32 _g_W_bf8250
extern "C" void __cdecl W_6dc280(void* obj) {
    if (obj) {
        *reinterpret_cast<void**>(obj) = &g_W_bf8250;
    }
}

// ---------------------------------------------------------------------------
// Float compare / select helpers (x87).
// ---------------------------------------------------------------------------

// Residue: target `mov eax, [esp+0x4]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x006c2e80 @W_6c2e80@16 size=38
extern "C" void __fastcall W_6c2e80(float* self, int pad, int* out, float* other) {
    *out = (*self == *other) ? 15 : 0;
}

// Residue: target `mov edx, [eax]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x006c2eb0 @W_6c2eb0@16 size=54
extern "C" void __fastcall W_6c2eb0(float* self, int pad, float* value, u32* flags) {
    *self = ((*flags >> 31) & 1) ? -*value : *value;
}

// ---------------------------------------------------------------------------
// Pointer select helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006c9550 @W_6c9550@12 size=27
extern "C" void* __fastcall W_6c9550(char* self, int pad, int mode) {
    if (mode == 0) {
        return self + 8;
    }
    if (mode == 1) {
        return self;
    }
    return self + 2;
}

// FUNCTION: SpinTires.exe 0x006c9570 @W_6c9570@12 size=28
extern "C" char* __fastcall W_6c9570(char* self, int pad, int mode) {
    if (mode == 0) {
        return self + 0xa;
    }
    if (mode == 1) {
        return self + 4;
    }
    return self + 6;
}

// ---------------------------------------------------------------------------
// Packed-bitfield unpack.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006d50a0 _W_6d50a0@8 size=112
extern "C" void __stdcall W_6d50a0(u32* src, u32* dst) {
    dst[0] = src[0] >> 15;
    dst[1] = src[1] >> 15;
    dst[2] = src[2] >> 15;
    u32 v = src[4] >> 15;
    if (v != 0xffff) {
        ++v;
    }
    dst[4] = v | 1;
    v = src[5] >> 15;
    if (v != 0xffff) {
        ++v;
    }
    dst[5] = v | 1;
    v = src[6] >> 15;
    if (v != 0xffff) {
        ++v;
    }
    dst[6] = v | 1;
    dst[0] &= 0xfffe;
    dst[1] &= 0xfffe;
    dst[2] &= 0xfffe;
}

// ---------------------------------------------------------------------------
// Linear search in a u16 array.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006d5270 @W_6d5270@20 size=52
extern "C" int __fastcall W_6d5270(void* self, int pad, u16* value, int start, int count) {
    int limit = (count >= 0) ? count : *reinterpret_cast<int*>(static_cast<char*>(self) + 4);
    u16* data = *reinterpret_cast<u16**>(self);
    int i = start;
    if (i < limit) {
        u16 v = *value;
        u16* p = data + i;
        do {
            if (*p == v) {
                return i;
            }
            ++i;
            ++p;
        } while (i < limit);
    }
    return -1;
}

// ---------------------------------------------------------------------------
// Table-indexed word store.
// ---------------------------------------------------------------------------

extern "C" int g_W_c9fff0[];

// FUNCTION: SpinTires.exe 0x006d5ce0 @W_6d5ce0@20 size=30
// RELOC: 0xe DIR32 _g_W_c9fff0
extern "C" void __fastcall W_6d5ce0(char* self, int pad, int a, int b, u16 value) {
    *reinterpret_cast<u16*>(self + g_W_c9fff0[b + a * 2]) = value;
}

// ---------------------------------------------------------------------------
// Conditional-vtable installers: set a base vtable, conditionally reset a
// field, then install the derived vtable (and its field values).
// ---------------------------------------------------------------------------

extern "C" int g_W_bf6304;
extern "C" int g_W_bf62b4;
extern "C" int g_W_bf61cc;
extern "C" int g_W_bf8084;
extern "C" int g_W_bf5f94;
extern "C" int g_W_bf80cc;
extern "C" int g_W_bf6144;
extern "C" int g_W_bf8114;
extern "C" int g_W_bf8224;

// FUNCTION: SpinTires.exe 0x006dcdc0 @W_6dcdc0@12 size=45
// RELOC: 0x9 DIR32 _g_W_bf5fdc
// RELOC: 0x1f DIR32 _g_W_bf6304
// RELOC: 0x26 DIR32 _g_W_bf5f4c
extern "C" void* __fastcall W_6dcdc0(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x13;
    *reinterpret_cast<void**>(self) = &g_W_bf6304;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x14) = &g_W_bf5f4c;
    return self;
}

// FUNCTION: SpinTires.exe 0x006dcdf0 @W_6dcdf0@12 size=38
// RELOC: 0x9 DIR32 _g_W_bf5fdc
// RELOC: 0x18 DIR32 _g_W_bf62b4
extern "C" void* __fastcall W_6dcdf0(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf62b4;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 4;
    return self;
}

// FUNCTION: SpinTires.exe 0x006dce20 @W_6dce20@12 size=45
// RELOC: 0x9 DIR32 _g_W_bf5fdc
// RELOC: 0x19 DIR32 _g_W_bf5f4c
// RELOC: 0x1f DIR32 _g_W_bf61cc
extern "C" void* __fastcall W_6dce20(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x14) = &g_W_bf5f4c;
    *reinterpret_cast<void**>(self) = &g_W_bf61cc;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x0c;
    return self;
}

// FUNCTION: SpinTires.exe 0x006dce50 @W_6dce50@12 size=38
// RELOC: 0x9 DIR32 _g_W_bf5fdc
// RELOC: 0x18 DIR32 _g_W_bf8084
extern "C" void* __fastcall W_6dce50(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf8084;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 5;
    return self;
}

// FUNCTION: SpinTires.exe 0x006dcee0 @W_6dcee0@12 size=45
// RELOC: 0x9 DIR32 _g_W_bf5fdc
// RELOC: 0x19 DIR32 _g_W_bf5f4c
// RELOC: 0x1f DIR32 _g_W_bf5f94
extern "C" void* __fastcall W_6dcee0(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x14) = &g_W_bf5f4c;
    *reinterpret_cast<void**>(self) = &g_W_bf5f94;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x0b;
    return self;
}

// FUNCTION: SpinTires.exe 0x006dcf10 @W_6dcf10@12 size=38
// RELOC: 0x9 DIR32 _g_W_bf5fdc
// RELOC: 0x18 DIR32 _g_W_bf80cc
extern "C" void* __fastcall W_6dcf10(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf80cc;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 1;
    return self;
}

// FUNCTION: SpinTires.exe 0x006dcfd0 @W_6dcfd0@12 size=38
// RELOC: 0x9 DIR32 _g_W_bf5fdc
// RELOC: 0x18 DIR32 _g_W_bf6144
extern "C" void* __fastcall W_6dcfd0(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf6144;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 3;
    return self;
}

// FUNCTION: SpinTires.exe 0x006dd000 @W_6dd000@12 size=38
// RELOC: 0x9 DIR32 _g_W_bf5fdc
// RELOC: 0x18 DIR32 _g_W_bf8114
extern "C" void* __fastcall W_6dd000(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf8114;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x16;
    return self;
}

// FUNCTION: SpinTires.exe 0x006dd830 @W_6dd830@12 size=38
// RELOC: 0x9 DIR32 _g_W_bf5fdc
// RELOC: 0x18 DIR32 _g_W_bf8224
extern "C" void* __fastcall W_6dd830(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf8224;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x19;
    return self;
}

extern "C" int g_W_bf7ff0;
extern "C" int g_W_bf801c;
extern "C" int g_W_bf5f2c;
extern "C" int g_W_bf81dc;
extern "C" int g_W_bf81bc;

// FUNCTION: SpinTires.exe 0x006dbdc0 _W_6dbdc0 size=49
// RELOC: 0xf DIR32 _g_W_bf5fdc
// RELOC: 0x1e DIR32 _g_W_bf7ff0
// RELOC: 0x25 DIR32 _g_W_bf5f4c
extern "C" void __cdecl W_6dbdc0(void* obj, int flag) {
    if (!obj) {
        return;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf7ff0;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x14) = &g_W_bf5f4c;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0x1c;
}

// FUNCTION: SpinTires.exe 0x006dbe10 _W_6dbe10 size=49
// RELOC: 0xf DIR32 _g_W_bf5fdc
// RELOC: 0x1e DIR32 _g_W_bf801c
// RELOC: 0x25 DIR32 _g_W_bf5f4c
extern "C" void __cdecl W_6dbe10(void* obj, int flag) {
    if (!obj) {
        return;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf801c;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x10) = &g_W_bf5f4c;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0x0f;
}

// FUNCTION: SpinTires.exe 0x006dbee0 _W_6dbee0 size=42
// RELOC: 0xf DIR32 _g_W_bf5fdc
// RELOC: 0x1e DIR32 _g_W_bf62b4
extern "C" void __cdecl W_6dbee0(void* obj, int flag) {
    if (!obj) {
        return;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf62b4;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 4;
}

// FUNCTION: SpinTires.exe 0x006dbf20 _W_6dbf20 size=42
// RELOC: 0xf DIR32 _g_W_bf5fdc
// RELOC: 0x1e DIR32 _g_W_bf8084
extern "C" void __cdecl W_6dbf20(void* obj, int flag) {
    if (!obj) {
        return;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf8084;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 5;
}

// FUNCTION: SpinTires.exe 0x006dbf60 _W_6dbf60 size=49
// RELOC: 0xf DIR32 _g_W_bf5fdc
// RELOC: 0x1f DIR32 _g_W_bf5f4c
// RELOC: 0x25 DIR32 _g_W_bf61cc
extern "C" void __cdecl W_6dbf60(void* obj, int flag) {
    if (!obj) {
        return;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x14) = &g_W_bf5f4c;
    *reinterpret_cast<void**>(obj) = &g_W_bf61cc;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0x0c;
}

// FUNCTION: SpinTires.exe 0x006dbfb0 _W_6dbfb0 size=49
// RELOC: 0xf DIR32 _g_W_bf5fdc
// RELOC: 0x1f DIR32 _g_W_bf5f4c
// RELOC: 0x25 DIR32 _g_W_bf5f94
extern "C" void __cdecl W_6dbfb0(void* obj, int flag) {
    if (!obj) {
        return;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x14) = &g_W_bf5f4c;
    *reinterpret_cast<void**>(obj) = &g_W_bf5f94;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0x0b;
}

// FUNCTION: SpinTires.exe 0x006dc000 _W_6dc000 size=42
// RELOC: 0xf DIR32 _g_W_bf5fdc
// RELOC: 0x1e DIR32 _g_W_bf80cc
extern "C" void __cdecl W_6dc000(void* obj, int flag) {
    if (!obj) {
        return;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf80cc;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 1;
}

// FUNCTION: SpinTires.exe 0x006dc040 _W_6dc040 size=42
// RELOC: 0xf DIR32 _g_W_bf5fdc
// RELOC: 0x1e DIR32 _g_W_bf6144
extern "C" void __cdecl W_6dc040(void* obj, int flag) {
    if (!obj) {
        return;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf6144;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 3;
}

// FUNCTION: SpinTires.exe 0x006dc080 _W_6dc080 size=42
// RELOC: 0xf DIR32 _g_W_bf5fdc
// RELOC: 0x1e DIR32 _g_W_bf8114
extern "C" void __cdecl W_6dc080(void* obj, int flag) {
    if (!obj) {
        return;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf8114;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0x16;
}

// Residue: target `mov dword ptr [eax+0x8], _g_W_bf7f18` vs base `mov dword ptr [eax], _g_W_bf81a0` (referent).
// FUNCTION: SpinTires.exe 0x006dc150 _W_6dc150 size=29
// RELOC: 0xb DIR32 _g_W_bf7f18
// RELOC: 0x11 DIR32 _g_W_bf81a0
// RELOC: 0x18 DIR32 _g_W_bf8190
extern "C" void __cdecl W_6dc150(void* obj) {
    if (!obj) {
        return;
    }
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x08) = &g_W_bf7f18;
    *reinterpret_cast<void**>(obj) = &g_W_bf81a0;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x08) = &g_W_bf8190;
}

// Residue: target `mov dword ptr [eax+0x14], _g_W_bf5f2c` vs base `mov dword ptr [eax], _g_W_bf81dc` (referent).
// FUNCTION: SpinTires.exe 0x006dc1a0 _W_6dc1a0 size=56
// RELOC: 0xf DIR32 _g_W_bf5fdc
// RELOC: 0x1f DIR32 _g_W_bf5f2c
// RELOC: 0x25 DIR32 _g_W_bf81dc
// RELOC: 0x2c DIR32 _g_W_bf81bc
extern "C" void __cdecl W_6dc1a0(void* obj, int flag) {
    if (!obj) {
        return;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x14) = &g_W_bf5f2c;
    *reinterpret_cast<void**>(obj) = &g_W_bf81dc;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x14) = &g_W_bf81bc;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0x17;
}

extern "C" int g_W_bf6468;
extern "C" int g_W_bf63d4;
extern "C" int g_W_bf9d34;
extern "C" int g_W_bf7fb8;
extern "C" int g_W_bf6088;
extern "C" int g_W_bf6068;
extern "C" int g_W_bf90bc;
extern "C" int g_W_bf909c;
extern "C" int g_W_bf649c;
extern "C" int g_W_bf6434;
extern "C" int g_W_bf6414;
extern "C" int g_W_bfa39c;
extern "C" int g_W_bfa37c;
extern "C" int g_W_bf9d74;

// FUNCTION: SpinTires.exe 0x006dcc80 @W_6dcc80@12 size=47
// RELOC: 0x8 DIR32 _g_W_bf5fdc
// RELOC: 0x19 DIR32 _g_W_bf6468
extern "C" void* __fastcall W_6dcc80(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf6468;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 8;
        *reinterpret_cast<u8*>(static_cast<char*>(self) + 0x10) = 2;
    }
    return self;
}

// FUNCTION: SpinTires.exe 0x006dccb0 @W_6dccb0@12 size=58
// RELOC: 0xa DIR32 _g_W_bf5fdc
// RELOC: 0x17 DIR32 _g_W_bf6468
// RELOC: 0x2c DIR32 _g_W_bf7fb8
extern "C" void* __fastcall W_6dccb0(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf6468;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 8;
        *reinterpret_cast<u8*>(static_cast<char*>(self) + 0x10) = 2;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf7fb8;
    if (flag) {
        *reinterpret_cast<u8*>(static_cast<char*>(self) + 0x10) = 0;
    }
    return self;
}

// Residue: target `mov dword ptr [eax+0x14], _g_W_bf5f2c` vs base `mov dword ptr [eax], _g_W_bf81dc` (referent).
// FUNCTION: SpinTires.exe 0x006dd770 @W_6dd770@12 size=52
// RELOC: 0x9 DIR32 _g_W_bf5fdc
// RELOC: 0x19 DIR32 _g_W_bf5f2c
// RELOC: 0x1f DIR32 _g_W_bf81dc
// RELOC: 0x26 DIR32 _g_W_bf81bc
extern "C" void* __fastcall W_6dd770(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x14) = &g_W_bf5f2c;
    *reinterpret_cast<void**>(self) = &g_W_bf81dc;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x14) = &g_W_bf81bc;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x17;
    return self;
}

// Residue: target `mov dword ptr [eax+0x10], _g_W_bf5f2c` vs base `mov dword ptr [eax], _g_W_bf6088` (referent).
// FUNCTION: SpinTires.exe 0x006ddf70 @W_6ddf70@12 size=82
// RELOC: 0x8 DIR32 _g_W_bf5fdc
// RELOC: 0x1a DIR32 _g_W_bf5f2c
// RELOC: 0x20 DIR32 _g_W_bf6088
// RELOC: 0x27 DIR32 _g_W_bf6068
// RELOC: 0x3d DIR32 _g_W_bf90bc
// RELOC: 0x44 DIR32 _g_W_bf909c
extern "C" void* __fastcall W_6ddf70(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x10) = &g_W_bf5f2c;
    *reinterpret_cast<void**>(self) = &g_W_bf6088;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x10) = &g_W_bf6068;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 7;
        *reinterpret_cast<u8*>(static_cast<char*>(self) + 0x15) = 3;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf90bc;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x10) = &g_W_bf909c;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 7;
    }
    return self;
}

// FUNCTION: SpinTires.exe 0x006de5d0 _W_6de5d0 size=68
// RELOC: 0xe DIR32 _g_W_bf5fdc
// RELOC: 0x26 DIR32 _g_W_bf63d4
// RELOC: 0x37 DIR32 _g_W_bf9d34
extern "C" void __cdecl W_6de5d0(void* obj, int flag) {
    if (!obj) {
        return;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    }
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0x1a;
    *reinterpret_cast<void**>(obj) = &g_W_bf63d4;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0x0d;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf9d34;
    if (flag) {
        *reinterpret_cast<u8*>(static_cast<char*>(obj) + 0x35) = 1;
    }
}

// FUNCTION: SpinTires.exe 0x006de630 _W_6de630 size=65
// RELOC: 0x10 DIR32 _g_W_bf5fdc
// RELOC: 0x24 DIR32 _g_W_bf63d4
// RELOC: 0x35 DIR32 _g_W_bf9d74
extern "C" void __cdecl W_6de630(void* obj, int flag) {
    if (!obj) {
        return;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    }
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0x1a;
    *reinterpret_cast<void**>(obj) = &g_W_bf63d4;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0x0d;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf9d74;
    if (flag) {
        *reinterpret_cast<u8*>(static_cast<char*>(obj) + 0x35) = 0;
    }
}

// FUNCTION: SpinTires.exe 0x006dea40 @W_6dea40@12 size=61
// RELOC: 0xa DIR32 _g_W_bf5fdc
// RELOC: 0x1e DIR32 _g_W_bf63d4
// RELOC: 0x2f DIR32 _g_W_bf9d74
extern "C" void* __fastcall W_6dea40(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x1a;
    *reinterpret_cast<void**>(self) = &g_W_bf63d4;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x0d;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf9d74;
    if (flag) {
        *reinterpret_cast<u8*>(static_cast<char*>(self) + 0x35) = 0;
    }
    return self;
}

// FUNCTION: SpinTires.exe 0x006de7b0 @W_6de7b0@12 size=72
// RELOC: 0x8 DIR32 _g_W_bf5fdc
// RELOC: 0x19 DIR32 _g_W_bf6468
// RELOC: 0x2f DIR32 _g_W_bf649c
// RELOC: 0x36 DIR32 _g_W_bf5f4c
extern "C" void* __fastcall W_6de7b0(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf6468;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 8;
        *reinterpret_cast<u8*>(static_cast<char*>(self) + 0x10) = 2;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf649c;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x14) = &g_W_bf5f4c;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 8;
        *reinterpret_cast<u8*>(static_cast<char*>(self) + 0x10) = 1;
    }
    return self;
}

// Residue: target `mov dword ptr [eax+0x10], _g_W_bf5f2c` vs base `mov dword ptr [eax], _g_W_bf6088` (referent).
// FUNCTION: SpinTires.exe 0x006de810 @W_6de810@12 size=86
// RELOC: 0x8 DIR32 _g_W_bf5fdc
// RELOC: 0x1a DIR32 _g_W_bf5f2c
// RELOC: 0x20 DIR32 _g_W_bf6088
// RELOC: 0x27 DIR32 _g_W_bf6068
// RELOC: 0x3d DIR32 _g_W_bf6434
// RELOC: 0x44 DIR32 _g_W_bf6414
extern "C" void* __fastcall W_6de810(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x10) = &g_W_bf5f2c;
    *reinterpret_cast<void**>(self) = &g_W_bf6088;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x10) = &g_W_bf6068;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 7;
        *reinterpret_cast<u8*>(static_cast<char*>(self) + 0x15) = 3;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf6434;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x10) = &g_W_bf6414;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 7;
        *reinterpret_cast<u8*>(static_cast<char*>(self) + 0x15) = 2;
    }
    return self;
}

// Residue: target `mov dword ptr [eax+0x10], _g_W_bf5f2c` vs base `mov dword ptr [eax], _g_W_bf6088` (referent).
// FUNCTION: SpinTires.exe 0x006df210 @W_6df210@12 size=89
// RELOC: 0x8 DIR32 _g_W_bf5fdc
// RELOC: 0x1a DIR32 _g_W_bf5f2c
// RELOC: 0x20 DIR32 _g_W_bf6088
// RELOC: 0x27 DIR32 _g_W_bf6068
// RELOC: 0x3c DIR32 _g_W_bfa39c
// RELOC: 0x43 DIR32 _g_W_bfa37c
extern "C" void* __fastcall W_6df210(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x10) = &g_W_bf5f2c;
    *reinterpret_cast<void**>(self) = &g_W_bf6088;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x10) = &g_W_bf6068;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 7;
        *reinterpret_cast<u8*>(static_cast<char*>(self) + 0x15) = 3;
    }
    *reinterpret_cast<void**>(self) = &g_W_bfa39c;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x10) = &g_W_bfa37c;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x18;
        *reinterpret_cast<u8*>(static_cast<char*>(self) + 0x15) = 4;
    }
    return self;
}

// FUNCTION: SpinTires.exe 0x006de870 @W_6de870@12 size=50
// RELOC: 0x8 DIR32 _g_W_bf5fdc
// RELOC: 0x20 DIR32 _g_W_bf63d4
extern "C" void* __fastcall W_6de870(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x1a;
    *reinterpret_cast<void**>(self) = &g_W_bf63d4;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x0d;
    }
    return self;
}

// FUNCTION: SpinTires.exe 0x006de8b0 @W_6de8b0@12 size=64
// RELOC: 0x8 DIR32 _g_W_bf5fdc
// RELOC: 0x20 DIR32 _g_W_bf63d4
// RELOC: 0x31 DIR32 _g_W_bf9d34
extern "C" void* __fastcall W_6de8b0(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x1a;
    *reinterpret_cast<void**>(self) = &g_W_bf63d4;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x0d;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf9d34;
    if (flag) {
        *reinterpret_cast<u8*>(static_cast<char*>(self) + 0x35) = 1;
    }
    return self;
}

extern "C" int g_W_bf60c8;
extern "C" int g_W_bf60fc;

// FUNCTION: SpinTires.exe 0x006c31f0 @W_6c31f0@12 size=38
// RELOC: 0x9 DIR32 _g_W_bf5fdc
// RELOC: 0x18 DIR32 _g_W_bf60c8
extern "C" void* __fastcall W_6c31f0(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf60c8;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x1b;
    return self;
}

// FUNCTION: SpinTires.exe 0x006c3220 @W_6c3220@12 size=38
// RELOC: 0x9 DIR32 _g_W_bf5fdc
// RELOC: 0x18 DIR32 _g_W_bf60fc
extern "C" void* __fastcall W_6c3220(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf60fc;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x13;
    return self;
}

// FUNCTION: SpinTires.exe 0x006dca10 @W_6dca10@12 size=45
// RELOC: 0x9 DIR32 _g_W_bf5fdc
// RELOC: 0x18 DIR32 _g_W_bf7ff0
// RELOC: 0x1f DIR32 _g_W_bf5f4c
extern "C" void* __fastcall W_6dca10(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf7ff0;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x14) = &g_W_bf5f4c;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x1c;
    return self;
}

// FUNCTION: SpinTires.exe 0x006dcab0 @W_6dcab0@12 size=45
// RELOC: 0x9 DIR32 _g_W_bf5fdc
// RELOC: 0x18 DIR32 _g_W_bf801c
// RELOC: 0x1f DIR32 _g_W_bf5f4c
extern "C" void* __fastcall W_6dcab0(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(self) = &g_W_bf801c;
    *reinterpret_cast<void**>(static_cast<char*>(self) + 0x10) = &g_W_bf5f4c;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) = 0x0f;
    return self;
}

// FUNCTION: SpinTires.exe 0x006dc1f0 _W_6dc1f0 size=42
// RELOC: 0xf DIR32 _g_W_bf5fdc
// RELOC: 0x1e DIR32 _g_W_bf8224
extern "C" void __cdecl W_6dc1f0(void* obj, int flag) {
    if (!obj) {
        return;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf5fdc;
    if (flag) {
        *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    }
    *reinterpret_cast<void**>(obj) = &g_W_bf8224;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0x19;
}

// FUNCTION: SpinTires.exe 0x006c0210 @W_6c0210@12 size=11
extern "C" char* __fastcall W_6c0210(char* self, int pad, char value) {
    *self = value;
    return self;
}

// FUNCTION: SpinTires.exe 0x006c0c00 @W_6c0c00@16 size=29
extern "C" u32 __fastcall W_6c0c00(char* self, int pad, int index, int bit) {
    return *reinterpret_cast<u32*>(self + 0x110 + index * 4) & (1u << bit);
}

// FUNCTION: SpinTires.exe 0x006c7270 @W_6c7270@4 size=32
extern "C" void* __fastcall W_6c7270(char* self) {
    *reinterpret_cast<u8*>(self + 0x34) = 0;
    *reinterpret_cast<u8*>(self + 0x35) = 0;
    *reinterpret_cast<u8*>(self + 0x36) = 0;
    *reinterpret_cast<int*>(self + 0x18) = 0;
    *reinterpret_cast<int*>(self + 0x1c) = 0;
    *reinterpret_cast<int*>(self + 0x20) = 0;
    *reinterpret_cast<int*>(self + 0x24) = 0;
    *reinterpret_cast<int*>(self + 0x2c) = 0;
    *reinterpret_cast<int*>(self + 0x30) = 0;
    return self;
}

// FUNCTION: SpinTires.exe 0x006da100 @W_6da100@4 size=18
extern "C" void* __fastcall W_6da100(char* self) {
    *reinterpret_cast<int*>(self + 4) = 0;
    *reinterpret_cast<int*>(self + 8) = 0;
    *reinterpret_cast<u32*>(self + 0xc) = 0x80000000;
    return self;
}

// FUNCTION: SpinTires.exe 0x006d5690 @W_6d5690@12 size=12
extern "C" void* __fastcall W_6d5690(WVec* self, int pad, int index) {
    return static_cast<int*>(self->m_data) + index;
}

// FUNCTION: SpinTires.exe 0x006db640 @W_6db640@12 size=38
extern "C" void* __fastcall W_6db640(char* self, int pad, int flag) {
    if (flag) {
        *reinterpret_cast<u16*>(self + 0x20) = 0;
        *reinterpret_cast<u16*>(self + 0x22) = 0;
        *reinterpret_cast<int*>(self + 0x24) = 0;
        *reinterpret_cast<int*>(self + 0x28) = 0;
        *reinterpret_cast<int*>(self) = 1;
        *reinterpret_cast<int*>(self + 0x10) = 0;
    }
    return self;
}

// FUNCTION: SpinTires.exe 0x006db6f0 _W_6db6f0 size=42
extern "C" void __cdecl W_6db6f0(void* obj, int flag) {
    if (!obj || !flag) {
        return;
    }
    *reinterpret_cast<u16*>(static_cast<char*>(obj) + 0x20) = 0;
    *reinterpret_cast<u16*>(static_cast<char*>(obj) + 0x22) = 0;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x24) = 0;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x28) = 0;
    *reinterpret_cast<int*>(obj) = 1;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x10) = 0;
}

extern "C" int g_W_bf6468;
extern "C" int g_W_bf65c8;
extern "C" int g_W_bf663c;
extern "C" double g_W_c56de0;
extern "C" double g_W_c57260;
extern "C" float g_W_c9fd24;
extern "C" float g_W_c9fd28;

// FUNCTION: SpinTires.exe 0x006c0520 @W_6c0520@16 size=41
// RELOC: 0x1f DIR32 _g_W_bf6468
extern "C" void* __fastcall W_6c0520(char* self, int pad, void* p, char b) {
    *reinterpret_cast<u16*>(self + 6) = 1;
    *reinterpret_cast<int*>(self + 8) = 0;
    *reinterpret_cast<void**>(self + 0x0c) = p;
    *reinterpret_cast<void**>(self) = &g_W_bf6468;
    *reinterpret_cast<u8*>(self + 0x10) = b;
    return self;
}

// FUNCTION: SpinTires.exe 0x006c0e10 _W_6c0e10 size=58
// RELOC: 0x17 DIR32 _g_W_c56de0
// RELOC: 0x1d DIR32 _g_W_c57260
// RELOC: 0x2b DIR32 _g_W_c9fd24
// RELOC: 0x35 DIR32 _g_W_c9fd28
extern "C" void __cdecl W_6c0e10(int n) {
    float q = static_cast<float>((static_cast<double>(n / 8) - g_W_c56de0) / g_W_c57260);
    g_W_c9fd24 = q;
    g_W_c9fd28 = 1.0f / q;
}

// Residue: target `fld st, dword ptr [ecx+0x10]` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x006c0e60 @W_6c0e60@12 size=24
extern "C" void __fastcall W_6c0e60(char* self, int pad, float v) {
    float* p = reinterpret_cast<float*>(self);
    p[5] = v;
    p[0x0b] = p[4] + v;
    p[0x0f] = v + p[4];
}

// FUNCTION: SpinTires.exe 0x006c3d50 @W_6c3d50@20 size=57
// RELOC: 0xd DIR32 _g_W_bf65c8
extern "C" void* __fastcall W_6c3d50(void* self, int pad, int a, WV4* vec, int b) {
    *reinterpret_cast<float*>(static_cast<char*>(self) + 4) = 1.0f;
    *reinterpret_cast<void**>(self) = &g_W_bf65c8;
    *reinterpret_cast<WV4*>(static_cast<char*>(self) + 0x30) = *vec;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x40) = a;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x44) = b;
    return self;
}

// FUNCTION: SpinTires.exe 0x006c5110 @W_6c5110@16 size=54
// RELOC: 0x2 DIR32 _g_W_c56dc8
// RELOC: 0x11 DIR32 _g_W_bf663c
extern "C" void* __fastcall W_6c5110(void* self, int pad, WV4* vec, int b) {
    *reinterpret_cast<float*>(static_cast<char*>(self) + 4) = g_W_c56dc8;
    *reinterpret_cast<void**>(self) = &g_W_bf663c;
    *reinterpret_cast<WV4*>(static_cast<char*>(self) + 0x10) = *vec;
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x20) = b;
    return self;
}

// ---------------------------------------------------------------------------
// Scalar deleting destructor shape: reset vtable, conditionally delete, and
// return this (the caller's flag is bit 0 of the stack argument).
// ---------------------------------------------------------------------------

extern "C" int g_W_bf634c;
extern "C" void __cdecl FUN_00593f9a(void* p);

// FUNCTION: SpinTires.exe 0x006c5190 @W_6c5190@12 size=31
// RELOC: 0xa DIR32 _g_W_bf634c
// RELOC: 0x12 REL32 _FUN_00593f9a
extern "C" void* __fastcall W_6c5190(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf634c;
    if (flag & 1) {
        FUN_00593f9a(self);
    }
    return self;
}

// ---------------------------------------------------------------------------
// Tiny vtable reset / float getter.
// ---------------------------------------------------------------------------

extern "C" int g_W_bf661c;

// FUNCTION: SpinTires.exe 0x006c5100 @W_6c5100@4 size=7
// RELOC: 0x2 DIR32 _g_W_bf65d4
extern "C" void __fastcall W_6c5100(void** self) {
    *self = &g_W_bf65d4;
}

// FUNCTION: SpinTires.exe 0x006c5150 @W_6c5150@4 size=7
// RELOC: 0x2 DIR32 _g_W_bf65d4
extern "C" void __fastcall W_6c5150(void** self) {
    *self = &g_W_bf65d4;
}

// FUNCTION: SpinTires.exe 0x006c5180 @W_6c5180@4 size=7
// RELOC: 0x2 DIR32 _g_W_bf661c
extern "C" void __fastcall W_6c5180(void** self) {
    *self = &g_W_bf661c;
}

// FUNCTION: SpinTires.exe 0x006c5240 @W_6c5240@4 size=4
extern "C" float __fastcall W_6c5240(char* self) {
    return *reinterpret_cast<float*>(self + 0x0c);
}

// ---------------------------------------------------------------------------
// TLS-backed pool allocator: carve `n` 16-byte records from a thread-local
// arena, falling back to the global allocator when the arena is exhausted.
// ---------------------------------------------------------------------------

extern "C" u32 g_W_cba834;
extern "C" void* __cdecl FUN_005a25a0(int size);
extern "C" void* (__stdcall* __imp__TlsGetValue)(u32 index);

// Residue: target `call dword ptr [__imp__TlsGetValue]` vs base `call dword ptr [___imp__TlsGetValue]` (control-flow).
// FUNCTION: SpinTires.exe 0x006c51b0 _W_6c51b0 size=57
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 ___imp__TlsGetValue
// RELOC: 0x33 REL32 _FUN_005a25a0
extern "C" void* __cdecl W_6c51b0(int n) {
    char* tls = static_cast<char*>(__imp__TlsGetValue(g_W_cba834));
    u32 size = (static_cast<u32>(n) << 4) + 0x7f;
    size &= ~0x7fu;
    char* pool = tls;
    char* cur = *reinterpret_cast<char**>(pool + 0x0c);
    char* end = cur + size;
    if (static_cast<int>(size) > *reinterpret_cast<int*>(pool + 8) || end > *reinterpret_cast<char**>(pool + 0x10)) {
        void* r = FUN_005a25a0(size);
        return r;
    }
    *reinterpret_cast<char**>(pool + 0x0c) = end;
    return cur;
}

// ---------------------------------------------------------------------------
// Trivial shape probes (one function per repeated byte pattern).
// ---------------------------------------------------------------------------

extern "C" int g_W_bece58_alt;

// FUNCTION: SpinTires.exe 0x006c0e00 _W_6c0e00 size=1
extern "C" void __cdecl W_6c0e00() {
}

// FUNCTION: SpinTires.exe 0x006c9540 _W_6c9540 size=5
extern "C" int __cdecl W_6c9540(int unused, int x) {
    return x;
}

// FUNCTION: SpinTires.exe 0x006db5f0 @W_6db5f0@12 size=5
extern "C" void* __fastcall W_6db5f0(void* self, int pad, int unused) {
    return self;
}

// FUNCTION: SpinTires.exe 0x006c0bd0 @W_6c0bd0@4 size=3
extern "C" int __fastcall W_6c0bd0(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x006c04d0 @W_6c04d0@4 size=7
// RELOC: 0x2 DIR32 _g_W_bece58_alt
extern "C" void __fastcall W_6c04d0(void** self) {
    *self = &g_W_bece58_alt;
}

// FUNCTION: SpinTires.exe 0x006d55a0 @W_6d55a0@4 size=3
extern "C" void* __fastcall W_6d55a0(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x006c50d0 _W_6c50d0@16 size=3
extern "C" void __stdcall W_6c50d0(int a, int b, int c, int d) {
}

// FUNCTION: SpinTires.exe 0x006d5330 @W_6d5330@4 size=4
extern "C" int __fastcall W_6d5330(void* self) {
    return *reinterpret_cast<int*>(static_cast<char*>(self) + 4);
}

// FUNCTION: SpinTires.exe 0x006c72f0 _W_6c72f0 size=3
extern "C" int __cdecl W_6c72f0() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x006d5650 _W_6d5650 size=19
extern "C" void __cdecl W_6d5650(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

// virtual-call probe: call vtbl[0] with 0
struct WIface { virtual void m0(int); };

// FUNCTION: SpinTires.exe 0x006db7f0 _W_6db7f0 size=13
extern "C" void __cdecl W_6db7f0(WIface* p) {
    p->m0(0);
}

// virtual-call probe: tail-call vtbl[4] with x*4
struct WIface4 { virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); virtual void m4(int a, int b); };
struct WIface4b { virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); virtual void m4(); };

// FUNCTION: SpinTires.exe 0x006d5b50 @W_6d5b50@16 size=18
extern "C" void __fastcall W_6d5b50(WIface4* self, int pad, int a, int x) {
    self->m4(a, x * 16);
}

// virtual-call probe: tail-call vtbl[4]
// Residue: target `mov eax, [eax+0x10]` vs base `mov edx, [eax+0x10]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006c5000 @W_6c5000@4 size=7
extern "C" void __fastcall W_6c5000(WIface4b* self) {
    self->m4();
}

// virtual-call probe: tail-call vtbl[2]
struct WIface2 { virtual void m0(); virtual void m1(); virtual void m2(); };
struct WIface3 { virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); };

// Residue: target `mov eax, [eax+0x8]` vs base `mov edx, [eax+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006c5740 @W_6c5740@4 size=7
extern "C" void __fastcall W_6c5740(WIface2* self) {
    self->m2();
}

// virtual-call probe: this at +0x18, tail-call its vtbl[3]
// FUNCTION: SpinTires.exe 0x006c05c0 @W_6c05c0@4 size=10
extern "C" void __fastcall W_6c05c0(char* self) {
    WIface3* p = *reinterpret_cast<WIface3**>(self + 0x18);
    p->m3();
}

// FUNCTION: SpinTires.exe 0x006de920 @W_6de920@12 size=15
extern "C" char* __fastcall W_6de920(char* self, int pad, char* out) {
    *out = self[0x8c];
    return out;
}

// FUNCTION: SpinTires.exe 0x006c0e50 @W_6c0e50@4 size=4
extern "C" float __fastcall W_6c0e50(char* self) {
    return *reinterpret_cast<float*>(self + 0x14);
}

// FUNCTION: SpinTires.exe 0x006c0ea0 _W_6c0ea0 size=6
extern "C" int __cdecl W_6c0ea0() {
    return 0x12;
}

// FUNCTION: SpinTires.exe 0x006c3250 _W_6c3250@8 size=8
extern "C" int __stdcall W_6c3250(int a, int b) {
    return 0x60;
}

// FUNCTION: SpinTires.exe 0x006c5050 @W_6c5050@4 size=10
// RELOC: 0x2 DIR32 _g_W_c56dc8
extern "C" void __fastcall W_6c5050(char* self) {
    *reinterpret_cast<float*>(self + 4) = g_W_c56dc8;
}

// FUNCTION: SpinTires.exe 0x006c2ef0 @W_6c2ef0@4 size=4
extern "C" void* __fastcall W_6c2ef0(char* self) {
    return self + 0x20;
}
// FUNCTION: SpinTires.exe 0x6c9720 _W_6c9720 size=1
extern "C" void __cdecl W_6c9720() {
}

// FUNCTION: SpinTires.exe 0x6c97b0 _W_6c97b0 size=1
extern "C" void __cdecl W_6c97b0() {
}

// FUNCTION: SpinTires.exe 0x6d52f0 _W_6d52f0 size=1
extern "C" void __cdecl W_6d52f0() {
}

// FUNCTION: SpinTires.exe 0x6d53e0 _W_6d53e0 size=1
extern "C" void __cdecl W_6d53e0() {
}

// FUNCTION: SpinTires.exe 0x6d5590 _W_6d5590 size=1
extern "C" void __cdecl W_6d5590() {
}

// FUNCTION: SpinTires.exe 0x6d55f0 _W_6d55f0 size=1
extern "C" void __cdecl W_6d55f0() {
}

// FUNCTION: SpinTires.exe 0x6d57b0 _W_6d57b0 size=1
extern "C" void __cdecl W_6d57b0() {
}

// FUNCTION: SpinTires.exe 0x6d57c0 _W_6d57c0 size=1
extern "C" void __cdecl W_6d57c0() {
}

// FUNCTION: SpinTires.exe 0x6d5800 _W_6d5800 size=1
extern "C" void __cdecl W_6d5800() {
}

// FUNCTION: SpinTires.exe 0x6d5810 _W_6d5810 size=1
extern "C" void __cdecl W_6d5810() {
}

// FUNCTION: SpinTires.exe 0x6d5950 _W_6d5950 size=1
extern "C" void __cdecl W_6d5950() {
}

// FUNCTION: SpinTires.exe 0x6d59f0 _W_6d59f0 size=1
extern "C" void __cdecl W_6d59f0() {
}

// FUNCTION: SpinTires.exe 0x6d5a60 _W_6d5a60 size=1
extern "C" void __cdecl W_6d5a60() {
}

// FUNCTION: SpinTires.exe 0x6d5a90 _W_6d5a90 size=1
extern "C" void __cdecl W_6d5a90() {
}

// FUNCTION: SpinTires.exe 0x6d5b00 _W_6d5b00 size=1
extern "C" void __cdecl W_6d5b00() {
}

// FUNCTION: SpinTires.exe 0x6d5c60 _W_6d5c60 size=1
extern "C" void __cdecl W_6d5c60() {
}

// FUNCTION: SpinTires.exe 0x6d5c70 _W_6d5c70 size=1
extern "C" void __cdecl W_6d5c70() {
}

// FUNCTION: SpinTires.exe 0x6db6d0 _W_6db6d0 size=1
extern "C" void __cdecl W_6db6d0() {
}

// FUNCTION: SpinTires.exe 0x6db720 _W_6db720 size=1
extern "C" void __cdecl W_6db720() {
}

// FUNCTION: SpinTires.exe 0x6db750 _W_6db750 size=1
extern "C" void __cdecl W_6db750() {
}

// FUNCTION: SpinTires.exe 0x6db780 _W_6db780 size=1
extern "C" void __cdecl W_6db780() {
}

// FUNCTION: SpinTires.exe 0x6db790 _W_6db790 size=1
extern "C" void __cdecl W_6db790() {
}

// FUNCTION: SpinTires.exe 0x6db7b0 _W_6db7b0 size=1
extern "C" void __cdecl W_6db7b0() {
}

// FUNCTION: SpinTires.exe 0x6db7c0 _W_6db7c0 size=1
extern "C" void __cdecl W_6db7c0() {
}

// FUNCTION: SpinTires.exe 0x6db8d0 _W_6db8d0 size=1
extern "C" void __cdecl W_6db8d0() {
}

// FUNCTION: SpinTires.exe 0x6db950 _W_6db950 size=1
extern "C" void __cdecl W_6db950() {
}

// FUNCTION: SpinTires.exe 0x6dbbe0 _W_6dbbe0 size=1
extern "C" void __cdecl W_6dbbe0() {
}

// FUNCTION: SpinTires.exe 0x6dbcd0 _W_6dbcd0 size=1
extern "C" void __cdecl W_6dbcd0() {
}

// FUNCTION: SpinTires.exe 0x6dbd30 _W_6dbd30 size=1
extern "C" void __cdecl W_6dbd30() {
}

// FUNCTION: SpinTires.exe 0x6dbe80 _W_6dbe80 size=1
extern "C" void __cdecl W_6dbe80() {
}

// FUNCTION: SpinTires.exe 0x6dc360 _W_6dc360 size=1
extern "C" void __cdecl W_6dc360() {
}

// FUNCTION: SpinTires.exe 0x6dc370 _W_6dc370 size=1
extern "C" void __cdecl W_6dc370() {
}

// FUNCTION: SpinTires.exe 0x6dc380 _W_6dc380 size=1
extern "C" void __cdecl W_6dc380() {
}

// FUNCTION: SpinTires.exe 0x6dc390 _W_6dc390 size=1
extern "C" void __cdecl W_6dc390() {
}

// FUNCTION: SpinTires.exe 0x6dc3d0 _W_6dc3d0 size=1
extern "C" void __cdecl W_6dc3d0() {
}

// FUNCTION: SpinTires.exe 0x6dc4d0 _W_6dc4d0 size=1
extern "C" void __cdecl W_6dc4d0() {
}

// FUNCTION: SpinTires.exe 0x6dc4e0 _W_6dc4e0 size=1
extern "C" void __cdecl W_6dc4e0() {
}

// FUNCTION: SpinTires.exe 0x6dc4f0 _W_6dc4f0 size=1
extern "C" void __cdecl W_6dc4f0() {
}

// FUNCTION: SpinTires.exe 0x6dc500 _W_6dc500 size=1
extern "C" void __cdecl W_6dc500() {
}

// FUNCTION: SpinTires.exe 0x6dc510 _W_6dc510 size=1
extern "C" void __cdecl W_6dc510() {
}

// FUNCTION: SpinTires.exe 0x6ddb70 _W_6ddb70 size=1
extern "C" void __cdecl W_6ddb70() {
}

// FUNCTION: SpinTires.exe 0x6ddc60 _W_6ddc60 size=1
extern "C" void __cdecl W_6ddc60() {
}

// FUNCTION: SpinTires.exe 0x6ddc70 _W_6ddc70 size=1
extern "C" void __cdecl W_6ddc70() {
}

// FUNCTION: SpinTires.exe 0x6de0c0 _W_6de0c0 size=1
extern "C" void __cdecl W_6de0c0() {
}

// FUNCTION: SpinTires.exe 0x6de0e0 _W_6de0e0 size=1
extern "C" void __cdecl W_6de0e0() {
}

// FUNCTION: SpinTires.exe 0x6de190 _W_6de190 size=1
extern "C" void __cdecl W_6de190() {
}

// FUNCTION: SpinTires.exe 0x6de2d0 _W_6de2d0 size=1
extern "C" void __cdecl W_6de2d0() {
}

// FUNCTION: SpinTires.exe 0x6de2e0 _W_6de2e0 size=1
extern "C" void __cdecl W_6de2e0() {
}

// FUNCTION: SpinTires.exe 0x6de540 _W_6de540 size=1
extern "C" void __cdecl W_6de540() {
}

// FUNCTION: SpinTires.exe 0x6debf0 _W_6debf0 size=1
extern "C" void __cdecl W_6debf0() {
}

// FUNCTION: SpinTires.exe 0x6ded90 _W_6ded90 size=1
extern "C" void __cdecl W_6ded90() {
}

// FUNCTION: SpinTires.exe 0x6dede0 _W_6dede0 size=1
extern "C" void __cdecl W_6dede0() {
}

// FUNCTION: SpinTires.exe 0x6df050 _W_6df050 size=1
extern "C" void __cdecl W_6df050() {
}

// FUNCTION: SpinTires.exe 0x6df0e0 _W_6df0e0 size=1
extern "C" void __cdecl W_6df0e0() {
}

// FUNCTION: SpinTires.exe 0x6df120 _W_6df120 size=1
extern "C" void __cdecl W_6df120() {
}

// FUNCTION: SpinTires.exe 0x6df7a0 _W_6df7a0 size=1
extern "C" void __cdecl W_6df7a0() {
}

// FUNCTION: SpinTires.exe 0x6df7b0 _W_6df7b0 size=1
extern "C" void __cdecl W_6df7b0() {
}

// FUNCTION: SpinTires.exe 0x6c9600 _W_6c9600 size=5
extern "C" int __cdecl W_6c9600(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db440 _W_6db440 size=5
extern "C" int __cdecl W_6db440(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db470 _W_6db470 size=5
extern "C" int __cdecl W_6db470(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db4e0 _W_6db4e0 size=5
extern "C" int __cdecl W_6db4e0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db4f0 _W_6db4f0 size=5
extern "C" int __cdecl W_6db4f0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db500 _W_6db500 size=5
extern "C" int __cdecl W_6db500(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db510 _W_6db510 size=5
extern "C" int __cdecl W_6db510(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db520 _W_6db520 size=5
extern "C" int __cdecl W_6db520(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db530 _W_6db530 size=5
extern "C" int __cdecl W_6db530(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db590 _W_6db590 size=5
extern "C" int __cdecl W_6db590(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db5b0 _W_6db5b0 size=5
extern "C" int __cdecl W_6db5b0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db5c0 _W_6db5c0 size=5
extern "C" int __cdecl W_6db5c0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db5e0 _W_6db5e0 size=5
extern "C" int __cdecl W_6db5e0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db600 _W_6db600 size=5
extern "C" int __cdecl W_6db600(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db620 _W_6db620 size=5
extern "C" int __cdecl W_6db620(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db630 _W_6db630 size=5
extern "C" int __cdecl W_6db630(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db670 _W_6db670 size=5
extern "C" int __cdecl W_6db670(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db680 _W_6db680 size=5
extern "C" int __cdecl W_6db680(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db690 _W_6db690 size=5
extern "C" int __cdecl W_6db690(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db6a0 _W_6db6a0 size=5
extern "C" int __cdecl W_6db6a0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db6b0 _W_6db6b0 size=5
extern "C" int __cdecl W_6db6b0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db6c0 _W_6db6c0 size=5
extern "C" int __cdecl W_6db6c0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6dc2b0 _W_6dc2b0 size=5
extern "C" int __cdecl W_6dc2b0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6ddb30 _W_6ddb30 size=5
extern "C" int __cdecl W_6ddb30(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6ddb40 _W_6ddb40 size=5
extern "C" int __cdecl W_6ddb40(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6ddb50 _W_6ddb50 size=5
extern "C" int __cdecl W_6ddb50(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6ddf00 _W_6ddf00 size=5
extern "C" int __cdecl W_6ddf00(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6de050 _W_6de050 size=5
extern "C" int __cdecl W_6de050(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6de060 _W_6de060 size=5
extern "C" int __cdecl W_6de060(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6de070 _W_6de070 size=5
extern "C" int __cdecl W_6de070(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6de080 _W_6de080 size=5
extern "C" int __cdecl W_6de080(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6de090 _W_6de090 size=5
extern "C" int __cdecl W_6de090(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6de0a0 _W_6de0a0 size=5
extern "C" int __cdecl W_6de0a0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6de0b0 _W_6de0b0 size=5
extern "C" int __cdecl W_6de0b0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6de390 _W_6de390 size=5
extern "C" int __cdecl W_6de390(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6de3a0 _W_6de3a0 size=5
extern "C" int __cdecl W_6de3a0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6de3b0 _W_6de3b0 size=5
extern "C" int __cdecl W_6de3b0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6de3c0 _W_6de3c0 size=5
extern "C" int __cdecl W_6de3c0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6de3d0 _W_6de3d0 size=5
extern "C" int __cdecl W_6de3d0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6de3e0 _W_6de3e0 size=5
extern "C" int __cdecl W_6de3e0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6deb90 _W_6deb90 size=5
extern "C" int __cdecl W_6deb90(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6deba0 _W_6deba0 size=5
extern "C" int __cdecl W_6deba0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6debb0 _W_6debb0 size=5
extern "C" int __cdecl W_6debb0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6debc0 _W_6debc0 size=5
extern "C" int __cdecl W_6debc0(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6df040 _W_6df040 size=5
extern "C" int __cdecl W_6df040(int a0, int a1) {
    return a1;
}

// FUNCTION: SpinTires.exe 0x6db610 @W_6db610@12 size=5
extern "C" void* __fastcall W_6db610(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6dc2c0 @W_6dc2c0@12 size=5
extern "C" void* __fastcall W_6dc2c0(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6dc300 @W_6dc300@12 size=5
extern "C" void* __fastcall W_6dc300(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6dc310 @W_6dc310@12 size=5
extern "C" void* __fastcall W_6dc310(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6dc320 @W_6dc320@12 size=5
extern "C" void* __fastcall W_6dc320(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6dc330 @W_6dc330@12 size=5
extern "C" void* __fastcall W_6dc330(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6dc3a0 @W_6dc3a0@12 size=5
extern "C" void* __fastcall W_6dc3a0(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6dcbf0 @W_6dcbf0@12 size=5
extern "C" void* __fastcall W_6dcbf0(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6dcc00 @W_6dcc00@12 size=5
extern "C" void* __fastcall W_6dcc00(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6dcc10 @W_6dcc10@12 size=5
extern "C" void* __fastcall W_6dcc10(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6dcc20 @W_6dcc20@12 size=5
extern "C" void* __fastcall W_6dcc20(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6ddd30 @W_6ddd30@12 size=5
extern "C" void* __fastcall W_6ddd30(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6ddd40 @W_6ddd40@12 size=5
extern "C" void* __fastcall W_6ddd40(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6de300 @W_6de300@12 size=5
extern "C" void* __fastcall W_6de300(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6de310 @W_6de310@12 size=5
extern "C" void* __fastcall W_6de310(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6de6b0 @W_6de6b0@12 size=5
extern "C" void* __fastcall W_6de6b0(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6de6c0 @W_6de6c0@12 size=5
extern "C" void* __fastcall W_6de6c0(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6de800 @W_6de800@12 size=5
extern "C" void* __fastcall W_6de800(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6df0d0 @W_6df0d0@12 size=5
extern "C" void* __fastcall W_6df0d0(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6df130 @W_6df130@12 size=5
extern "C" void* __fastcall W_6df130(void* self, int a1, int a2) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6c5730 @W_6c5730@4 size=3
extern "C" int __fastcall W_6c5730(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6c5770 @W_6c5770@4 size=3
extern "C" int __fastcall W_6c5770(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6c72a0 @W_6c72a0@4 size=3
extern "C" int __fastcall W_6c72a0(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6c72b0 @W_6c72b0@4 size=3
extern "C" int __fastcall W_6c72b0(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6c72c0 @W_6c72c0@4 size=3
extern "C" int __fastcall W_6c72c0(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6c72d0 @W_6c72d0@4 size=3
extern "C" int __fastcall W_6c72d0(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6c72e0 @W_6c72e0@4 size=3
extern "C" int __fastcall W_6c72e0(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6c7310 @W_6c7310@4 size=3
extern "C" int __fastcall W_6c7310(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6c8fa0 @W_6c8fa0@4 size=3
extern "C" int __fastcall W_6c8fa0(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6d5340 @W_6d5340@4 size=3
extern "C" int __fastcall W_6d5340(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6d5350 @W_6d5350@4 size=3
extern "C" int __fastcall W_6d5350(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6d5560 @W_6d5560@4 size=3
extern "C" int __fastcall W_6d5560(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6d5570 @W_6d5570@4 size=3
extern "C" int __fastcall W_6d5570(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6d5620 @W_6d5620@4 size=3
extern "C" int __fastcall W_6d5620(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6d5640 @W_6d5640@4 size=3
extern "C" int __fastcall W_6d5640(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6d5710 @W_6d5710@4 size=3
extern "C" int __fastcall W_6d5710(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6d5720 @W_6d5720@4 size=3
extern "C" int __fastcall W_6d5720(void* self) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6c3260 @W_6c3260@4 size=7
// RELOC: 0x2 DIR32 _g_W_bece58
extern "C" void __fastcall W_6c3260(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bece58;
}

// FUNCTION: SpinTires.exe 0x6c50a0 @W_6c50a0@4 size=7
// RELOC: 0x2 DIR32 _g_W_bece58
extern "C" void __fastcall W_6c50a0(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bece58;
}

// FUNCTION: SpinTires.exe 0x6c8ff0 @W_6c8ff0@4 size=7
// RELOC: 0x2 DIR32 _g_W_bece58
extern "C" void __fastcall W_6c8ff0(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bece58;
}

// FUNCTION: SpinTires.exe 0x6c9070 @W_6c9070@4 size=7
// RELOC: 0x2 DIR32 _g_W_bece58
extern "C" void __fastcall W_6c9070(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bece58;
}

// FUNCTION: SpinTires.exe 0x6c9110 @W_6c9110@4 size=7
// RELOC: 0x2 DIR32 _g_W_bece58
extern "C" void __fastcall W_6c9110(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bece58;
}

// FUNCTION: SpinTires.exe 0x6db460 @W_6db460@4 size=7
// RELOC: 0x2 DIR32 _g_W_bece58
extern "C" void __fastcall W_6db460(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bece58;
}

// FUNCTION: SpinTires.exe 0x6db490 @W_6db490@4 size=7
// RELOC: 0x2 DIR32 _g_W_bece58
extern "C" void __fastcall W_6db490(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bece58;
}

// FUNCTION: SpinTires.exe 0x6dce90 @W_6dce90@4 size=7
// RELOC: 0x2 DIR32 _g_W_bece58
extern "C" void __fastcall W_6dce90(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bece58;
}

// FUNCTION: SpinTires.exe 0x6dcf80 @W_6dcf80@4 size=7
// RELOC: 0x2 DIR32 _g_W_bece58
extern "C" void __fastcall W_6dcf80(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bece58;
}

// FUNCTION: SpinTires.exe 0x6dd060 @W_6dd060@4 size=7
// RELOC: 0x2 DIR32 _g_W_bece58
extern "C" void __fastcall W_6dd060(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bece58;
}

// FUNCTION: SpinTires.exe 0x6de760 @W_6de760@4 size=7
// RELOC: 0x2 DIR32 _g_W_bece58
extern "C" void __fastcall W_6de760(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bece58;
}

// FUNCTION: SpinTires.exe 0x6d5730 @W_6d5730@4 size=3
extern "C" void* __fastcall W_6d5730(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6d5840 @W_6d5840@4 size=3
extern "C" void* __fastcall W_6d5840(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6d72d0 @W_6d72d0@4 size=3
extern "C" void* __fastcall W_6d72d0(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6db5d0 @W_6db5d0@4 size=3
extern "C" void* __fastcall W_6db5d0(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6dc2d0 @W_6dc2d0@4 size=3
extern "C" void* __fastcall W_6dc2d0(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6dc2e0 @W_6dc2e0@4 size=3
extern "C" void* __fastcall W_6dc2e0(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6de690 @W_6de690@4 size=3
extern "C" void* __fastcall W_6de690(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x6c6090 _W_6c6090@16 size=3
extern "C" void __stdcall W_6c6090(int a0, int a1, int a2, int a3) {
}

// FUNCTION: SpinTires.exe 0x6c7e50 _W_6c7e50@16 size=3
extern "C" void __stdcall W_6c7e50(int a0, int a1, int a2, int a3) {
}

// FUNCTION: SpinTires.exe 0x6c90e0 _W_6c90e0@16 size=3
extern "C" void __stdcall W_6c90e0(int a0, int a1, int a2, int a3) {
}

// FUNCTION: SpinTires.exe 0x6d5550 @W_6d5550@4 size=4
extern "C" int __fastcall W_6d5550(void* self) {
    return *reinterpret_cast<int*>(static_cast<char*>(self) + 4);
}

// FUNCTION: SpinTires.exe 0x6d5610 @W_6d5610@4 size=4
extern "C" int __fastcall W_6d5610(void* self) {
    return *reinterpret_cast<int*>(static_cast<char*>(self) + 4);
}

// FUNCTION: SpinTires.exe 0x6d5680 @W_6d5680@4 size=4
extern "C" int __fastcall W_6d5680(void* self) {
    return *reinterpret_cast<int*>(static_cast<char*>(self) + 4);
}

// FUNCTION: SpinTires.exe 0x6c7610 _W_6c7610 size=3
extern "C" int __cdecl W_6c7610() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x6c9620 _W_6c9620 size=3
extern "C" int __cdecl W_6c9620() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x6d56c0 _W_6d56c0 size=19
extern "C" void __cdecl W_6d56c0(int* a0, int* a1) {
    int t = *a0;
    *a0 = *a1;
    *a1 = t;
}

// FUNCTION: SpinTires.exe 0x6d56e0 _W_6d56e0 size=19
extern "C" void __cdecl W_6d56e0(int* a0, int* a1) {
    int t = *a0;
    *a0 = *a1;
    *a1 = t;
}

// FUNCTION: SpinTires.exe 0x6c0bf0 @W_6c0bf0@4 size=4
extern "C" int __fastcall W_6c0bf0(void* self) {
    return *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c);
}

// FUNCTION: SpinTires.exe 0x6c5090 @W_6c5090@4 size=4
extern "C" float __fastcall W_6c5090(void* self) {
    return *reinterpret_cast<float*>(static_cast<char*>(self) + 4);
}

// FUNCTION: SpinTires.exe 0x6c7250 @W_6c7250@4 size=4
extern "C" float __fastcall W_6c7250(void* self) {
    return *reinterpret_cast<float*>(static_cast<char*>(self) + 0x1c);
}

// FUNCTION: SpinTires.exe 0x6c7260 @W_6c7260@4 size=4
extern "C" int __fastcall W_6c7260(void* self) {
    return *reinterpret_cast<int*>(static_cast<char*>(self) + 8);
}

// FUNCTION: SpinTires.exe 0x6c7320 @W_6c7320@4 size=7
extern "C" void __fastcall W_6c7320(void* self) {
    *reinterpret_cast<int*>(self) = 0;
}

// FUNCTION: SpinTires.exe 0x6c95a0 @W_6c95a0@4 size=7
extern "C" int __fastcall W_6c95a0(void* self) {
    return *reinterpret_cast<u16*>(self) & 1;
}

// FUNCTION: SpinTires.exe 0x6c97a0 @W_6c97a0@4 size=4
extern "C" void* __fastcall W_6c97a0(void* self) {
    return static_cast<char*>(self) + 0x20;
}
extern "C" void __fastcall FUN_6c0ca0(void* self);
extern "C" void __fastcall FUN_6dc8c0(void* self);
extern "C" void __fastcall FUN_6de010(void* self);
extern "C" void __fastcall FUN_6dc6f0(void* self);
extern "C" void __fastcall FUN_6dd5e0(void* self);
extern "C" void __fastcall FUN_6df000(void* self);
extern "C" void __fastcall FUN_6dd7f0(void* self);
extern "C" float __cdecl FUN_8bab04(float x);
extern "C" void __fastcall FUN_6dd680(void* self);
extern "C" void __fastcall FUN_6df360(void* self);

// FUNCTION: SpinTires.exe 0x6db820 _W_6db820 size=13
extern "C" void __cdecl W_6db820(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6db840 _W_6db840 size=13
extern "C" void __cdecl W_6db840(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6db860 _W_6db860 size=13
extern "C" void __cdecl W_6db860(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6db910 _W_6db910 size=13
extern "C" void __cdecl W_6db910(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6db9b0 _W_6db9b0 size=13
extern "C" void __cdecl W_6db9b0(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6db9e0 _W_6db9e0 size=13
extern "C" void __cdecl W_6db9e0(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dba10 _W_6dba10 size=13
extern "C" void __cdecl W_6dba10(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dba30 _W_6dba30 size=13
extern "C" void __cdecl W_6dba30(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dba50 _W_6dba50 size=13
extern "C" void __cdecl W_6dba50(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dba70 _W_6dba70 size=13
extern "C" void __cdecl W_6dba70(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dba90 _W_6dba90 size=13
extern "C" void __cdecl W_6dba90(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dbad0 _W_6dbad0 size=13
extern "C" void __cdecl W_6dbad0(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dbb10 _W_6dbb10 size=13
extern "C" void __cdecl W_6dbb10(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dbb30 _W_6dbb30 size=13
extern "C" void __cdecl W_6dbb30(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dbb70 _W_6dbb70 size=13
extern "C" void __cdecl W_6dbb70(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dbb90 _W_6dbb90 size=13
extern "C" void __cdecl W_6dbb90(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dbbc0 _W_6dbbc0 size=13
extern "C" void __cdecl W_6dbbc0(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dbc00 _W_6dbc00 size=13
extern "C" void __cdecl W_6dbc00(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dbc30 _W_6dbc30 size=13
extern "C" void __cdecl W_6dbc30(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dbc90 _W_6dbc90 size=13
extern "C" void __cdecl W_6dbc90(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dbcb0 _W_6dbcb0 size=13
extern "C" void __cdecl W_6dbcb0(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6ddbc0 _W_6ddbc0 size=13
extern "C" void __cdecl W_6ddbc0(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6ddc20 _W_6ddc20 size=13
extern "C" void __cdecl W_6ddc20(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6ddf10 _W_6ddf10 size=13
extern "C" void __cdecl W_6ddf10(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6de150 _W_6de150 size=13
extern "C" void __cdecl W_6de150(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6de1d0 _W_6de1d0 size=13
extern "C" void __cdecl W_6de1d0(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6de230 _W_6de230 size=13
extern "C" void __cdecl W_6de230(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6de290 _W_6de290 size=13
extern "C" void __cdecl W_6de290(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6de3f0 _W_6de3f0 size=13
extern "C" void __cdecl W_6de3f0(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6de410 _W_6de410 size=13
extern "C" void __cdecl W_6de410(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6de450 _W_6de450 size=13
extern "C" void __cdecl W_6de450(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6de470 _W_6de470 size=13
extern "C" void __cdecl W_6de470(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6de490 _W_6de490 size=13
extern "C" void __cdecl W_6de490(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6debd0 _W_6debd0 size=13
extern "C" void __cdecl W_6debd0(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dec30 _W_6dec30 size=13
extern "C" void __cdecl W_6dec30(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6dec90 _W_6dec90 size=13
extern "C" void __cdecl W_6dec90(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6decf0 _W_6decf0 size=13
extern "C" void __cdecl W_6decf0(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6df070 _W_6df070 size=13
extern "C" void __cdecl W_6df070(WIface* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x6d5b20 @W_6d5b20@16 size=19
extern "C" void __fastcall W_6d5b20(WIface4* self, int pad, int a, int x) {
    self->m4(a, x * 4);
}

// FUNCTION: SpinTires.exe 0x6d5b80 @W_6d5b80@16 size=19
extern "C" void __fastcall W_6d5b80(WIface4* self, int pad, int a, int x) {
    self->m4(a, x * 4);
}

// FUNCTION: SpinTires.exe 0x6d5bb0 @W_6d5bb0@16 size=19
extern "C" void __fastcall W_6d5bb0(WIface4* self, int pad, int a, int x) {
    self->m4(a, x * 4);
}

// FUNCTION: SpinTires.exe 0x6d5be0 @W_6d5be0@16 size=19
extern "C" void __fastcall W_6d5be0(WIface4* self, int pad, int a, int x) {
    self->m4(a, x * 4);
}

// FUNCTION: SpinTires.exe 0x6dc420 @W_6dc420@16 size=19
extern "C" void __fastcall W_6dc420(WIface4* self, int pad, int a, int x) {
    self->m4(a, x * 4);
}

// FUNCTION: SpinTires.exe 0x6dc450 @W_6dc450@16 size=19
extern "C" void __fastcall W_6dc450(WIface4* self, int pad, int a, int x) {
    self->m4(a, x * 4);
}

// Residue: target `sub ecx, 0x10` vs base `add ecx, 0xfffffff0` (register/schedule).
// FUNCTION: SpinTires.exe 0x6c0c60 @W_6c0c60@4 size=8
// RELOC: 0x4 DIR32 @FUN_6c0ca0@4
extern "C" void __fastcall W_6c0c60(void* self) {
    FUN_6c0ca0(reinterpret_cast<int*>(self) - 4);
}

// Residue: target `sub ecx, 0x10` vs base `add ecx, 0xfffffff0` (register/schedule).
// FUNCTION: SpinTires.exe 0x6dc880 @W_6dc880@4 size=8
// RELOC: 0x4 DIR32 @FUN_6dc8c0@4
extern "C" void __fastcall W_6dc880(void* self) {
    FUN_6dc8c0(reinterpret_cast<int*>(self) - 4);
}

// Residue: target `sub ecx, 0x10` vs base `add ecx, 0xfffffff0` (register/schedule).
// FUNCTION: SpinTires.exe 0x6ddfd0 @W_6ddfd0@4 size=8
// RELOC: 0x4 DIR32 @FUN_6de010@4
extern "C" void __fastcall W_6ddfd0(void* self) {
    FUN_6de010(reinterpret_cast<int*>(self) - 4);
}

// FUNCTION: SpinTires.exe 0x6c5750 _W_6c5750@4 size=3
extern "C" void __stdcall W_6c5750(int a) {
}

// FUNCTION: SpinTires.exe 0x6df780 _W_6df780@4 size=3
extern "C" void __stdcall W_6df780(int a) {
}

// FUNCTION: SpinTires.exe 0x6df790 _W_6df790@4 size=3
extern "C" void __stdcall W_6df790(int a) {
}

// Residue: target `sub ecx, 0x10` vs base `add ecx, 0xfffffff0` (register/schedule).
// FUNCTION: SpinTires.exe 0x6dc6a0 @W_6dc6a0@4 size=8
// RELOC: 0x4 DIR32 @FUN_6dc6f0@4
extern "C" void __fastcall W_6dc6a0(void* self) {
    FUN_6dc6f0(reinterpret_cast<int*>(self) - 4);
}

// Residue: target `sub ecx, 0x10` vs base `add ecx, 0xfffffff0` (register/schedule).
// FUNCTION: SpinTires.exe 0x6dd590 @W_6dd590@4 size=8
// RELOC: 0x4 DIR32 @FUN_6dd5e0@4
extern "C" void __fastcall W_6dd590(void* self) {
    FUN_6dd5e0(reinterpret_cast<int*>(self) - 4);
}

// Residue: target `sub ecx, 0x10` vs base `add ecx, 0xfffffff0` (register/schedule).
// FUNCTION: SpinTires.exe 0x6defb0 @W_6defb0@4 size=8
// RELOC: 0x4 DIR32 @FUN_6df000@4
extern "C" void __fastcall W_6defb0(void* self) {
    FUN_6df000(reinterpret_cast<int*>(self) - 4);
}

// Residue: target `sub ecx, 0x8` vs base `add ecx, 0xfffffff8` (register/schedule).
// FUNCTION: SpinTires.exe 0x6dc680 @W_6dc680@4 size=8
// RELOC: 0x4 DIR32 @FUN_6dc6f0@4
extern "C" void __fastcall W_6dc680(void* self) {
    FUN_6dc6f0(reinterpret_cast<int*>(self) - 2);
}

// Residue: target `sub ecx, 0x8` vs base `add ecx, 0xfffffff8` (register/schedule).
// FUNCTION: SpinTires.exe 0x6dd570 @W_6dd570@4 size=8
// RELOC: 0x4 DIR32 @FUN_6dd5e0@4
extern "C" void __fastcall W_6dd570(void* self) {
    FUN_6dd5e0(reinterpret_cast<int*>(self) - 2);
}

// Residue: target `sub ecx, 0xc` vs base `add ecx, 0xfffffff4` (register/schedule).
// FUNCTION: SpinTires.exe 0x6dc690 @W_6dc690@4 size=8
// RELOC: 0x4 DIR32 @FUN_6dc6f0@4
extern "C" void __fastcall W_6dc690(void* self) {
    FUN_6dc6f0(reinterpret_cast<int*>(self) - 3);
}

// Residue: target `sub ecx, 0xc` vs base `add ecx, 0xfffffff4` (register/schedule).
// FUNCTION: SpinTires.exe 0x6dd580 @W_6dd580@4 size=8
// RELOC: 0x4 DIR32 @FUN_6dd5e0@4
extern "C" void __fastcall W_6dd580(void* self) {
    FUN_6dd5e0(reinterpret_cast<int*>(self) - 3);
}

// FUNCTION: SpinTires.exe 0x6dc800 _W_6dc800@12 size=10
extern "C" void __stdcall W_6dc800(char* p, int a, int b) {
    *p = 1;
}

// FUNCTION: SpinTires.exe 0x6dc840 _W_6dc840@12 size=10
extern "C" void __stdcall W_6dc840(char* p, int a, int b) {
    *p = 1;
}

// Residue: target `sub ecx, 0x14` vs base `add ecx, 0xffffffec` (register/schedule).
// FUNCTION: SpinTires.exe 0x6dd5a0 @W_6dd5a0@4 size=8
// RELOC: 0x4 DIR32 @FUN_6dd5e0@4
extern "C" void __fastcall W_6dd5a0(void* self) {
    FUN_6dd5e0(reinterpret_cast<int*>(self) - 5);
}

// Residue: target `sub ecx, 0x14` vs base `add ecx, 0xffffffec` (register/schedule).
// FUNCTION: SpinTires.exe 0x6dd7b0 @W_6dd7b0@4 size=8
// RELOC: 0x4 DIR32 @FUN_6dd7f0@4
extern "C" void __fastcall W_6dd7b0(void* self) {
    FUN_6dd7f0(reinterpret_cast<int*>(self) - 5);
}

// FUNCTION: SpinTires.exe 0x6c0690 @W_6c0690@4 size=7
// RELOC: 0x2 DIR32 _g_W_bf64d4
extern "C" void __fastcall W_6c0690(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bf64d4;
}

// FUNCTION: SpinTires.exe 0x6c06c0 @W_6c06c0@4 size=7
// RELOC: 0x2 DIR32 _g_W_bf64e0
extern "C" void __fastcall W_6c06c0(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bf64e0;
}

// FUNCTION: SpinTires.exe 0x6c06f0 @W_6c06f0@4 size=7
// RELOC: 0x2 DIR32 _g_W_bf64ec
extern "C" void __fastcall W_6c06f0(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bf64ec;
}

// FUNCTION: SpinTires.exe 0x6c0720 @W_6c0720@4 size=7
// RELOC: 0x2 DIR32 _g_W_bf6500
extern "C" void __fastcall W_6c0720(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bf6500;
}

// Residue: target `sub ecx, 0x14` vs base `add ecx, 0xffffffec` (register/schedule).
// FUNCTION: SpinTires.exe 0x6c0c70 @W_6c0c70@4 size=8
// RELOC: 0x4 DIR32 @FUN_6c0ca0@4
extern "C" void __fastcall W_6c0c70(void* self) {
    FUN_6c0ca0(reinterpret_cast<int*>(self) - 5);
}

// Residue: target `sub ecx, 0x8` vs base `add ecx, 0xfffffff8` (register/schedule).
// FUNCTION: SpinTires.exe 0x6c0c80 @W_6c0c80@4 size=8
// RELOC: 0x4 DIR32 @FUN_6c0ca0@4
extern "C" void __fastcall W_6c0c80(void* self) {
    FUN_6c0ca0(reinterpret_cast<int*>(self) - 2);
}

// Residue: target `sub ecx, 0xc` vs base `add ecx, 0xfffffff4` (register/schedule).
// FUNCTION: SpinTires.exe 0x6c0c90 @W_6c0c90@4 size=8
// RELOC: 0x4 DIR32 @FUN_6c0ca0@4
extern "C" void __fastcall W_6c0c90(void* self) {
    FUN_6c0ca0(reinterpret_cast<int*>(self) - 3);
}

// Residue: target `call _FUN_8bab04` vs base `push ecx` (inline/call-set).
// FUNCTION: SpinTires.exe 0x6c0da0 _W_6c0da0 size=18
// RELOC: 0x5 DIR32 _FUN_8bab04
extern "C" float __cdecl W_6c0da0(float x) {
    return FUN_8bab04(x);
}

// FUNCTION: SpinTires.exe 0x6c3d90 @W_6c3d90@4 size=7
// RELOC: 0x2 DIR32 _g_W_bf634c
extern "C" void __fastcall W_6c3d90(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bf634c;
}

// FUNCTION: SpinTires.exe 0x6c5780 @W_6c5780@12 size=5
extern "C" int __fastcall W_6c5780(void* self, int pad, int a) {
    return *reinterpret_cast<int*>(self);
}

// FUNCTION: SpinTires.exe 0x6c9590 @W_6c9590@4 size=7
extern "C" int __fastcall W_6c9590(void* self) {
    return *reinterpret_cast<int*>(static_cast<char*>(self) + 0x0c) & 1;
}

// FUNCTION: SpinTires.exe 0x6ca010 @W_6ca010@4 size=8
extern "C" int __fastcall W_6ca010(void* self) {
    return *reinterpret_cast<int*>(static_cast<char*>(self) + 0xa4) - 1;
}

// FUNCTION: SpinTires.exe 0x6ca020 @W_6ca020@4 size=23
extern "C" int __fastcall W_6ca020(void* self) {
    int span = *reinterpret_cast<int*>(static_cast<char*>(self) + 0xa4) - *reinterpret_cast<int*>(static_cast<char*>(self) + 0xd0);
    return span * 24 + 0x24;
}

// FUNCTION: SpinTires.exe 0x6d5110 @W_6d5110@4 size=7
extern "C" int __fastcall W_6d5110(void* self) {
    return *reinterpret_cast<int*>(static_cast<char*>(self) + 0xd0);
}

// FUNCTION: SpinTires.exe 0x6d5820 @W_6d5820@4 size=4
extern "C" void* __fastcall W_6d5820(void* self) {
    return static_cast<char*>(self) + 8;
}

// FUNCTION: SpinTires.exe 0x6d5830 @W_6d5830@4 size=4
extern "C" void* __fastcall W_6d5830(void* self) {
    return static_cast<char*>(self) + 10;
}

// FUNCTION: SpinTires.exe 0x6d5850 @W_6d5850@4 size=4
extern "C" void* __fastcall W_6d5850(void* self) {
    return static_cast<char*>(self) + 4;
}

// FUNCTION: SpinTires.exe 0x6d5860 @W_6d5860@4 size=4
extern "C" void* __fastcall W_6d5860(void* self) {
    return static_cast<char*>(self) + 2;
}

// Residue: target `sub ecx, 0x14` vs base `add ecx, 0xffffffec` (register/schedule).
// FUNCTION: SpinTires.exe 0x6dc850 @W_6dc850@4 size=8
// RELOC: 0x4 DIR32 @FUN_6dc8c0@4
extern "C" void __fastcall W_6dc850(void* self) {
    FUN_6dc8c0(reinterpret_cast<int*>(self) - 5);
}

// Residue: target `sub ecx, 0x8` vs base `add ecx, 0xfffffff8` (register/schedule).
// FUNCTION: SpinTires.exe 0x6dc860 @W_6dc860@4 size=8
// RELOC: 0x4 DIR32 @FUN_6dc8c0@4
extern "C" void __fastcall W_6dc860(void* self) {
    FUN_6dc8c0(reinterpret_cast<int*>(self) - 2);
}

// Residue: target `sub ecx, 0xc` vs base `add ecx, 0xfffffff4` (register/schedule).
// FUNCTION: SpinTires.exe 0x6dc870 @W_6dc870@4 size=8
// RELOC: 0x4 DIR32 @FUN_6dc8c0@4
extern "C" void __fastcall W_6dc870(void* self) {
    FUN_6dc8c0(reinterpret_cast<int*>(self) - 3);
}

// Residue: target `sub ecx, 0x8` vs base `add ecx, 0xfffffff8` (register/schedule).
// FUNCTION: SpinTires.exe 0x6dd640 @W_6dd640@4 size=8
// RELOC: 0x4 DIR32 @FUN_6dd680@4
extern "C" void __fastcall W_6dd640(void* self) {
    FUN_6dd680(reinterpret_cast<int*>(self) - 2);
}

// Residue: target `sub ecx, 0x10` vs base `add ecx, 0xfffffff0` (register/schedule).
// FUNCTION: SpinTires.exe 0x6df270 @W_6df270@4 size=8
// RELOC: 0x4 DIR32 @FUN_6df360@4
extern "C" void __fastcall W_6df270(void* self) {
    FUN_6df360(reinterpret_cast<int*>(self) - 4);
}
extern "C" int g_W_00bf5f4c;
extern "C" int g_W_00bf5f94;
extern "C" int g_W_00bf6144;
extern "C" int g_W_00bf61cc;
extern "C" int g_W_00bf62b4;
extern "C" int g_W_00bf7f08;
extern "C" int g_W_00bf7ff0;
extern "C" int g_W_00bf801c;
extern "C" int g_W_00bf8084;
extern "C" int g_W_00bf80cc;
extern "C" int g_W_00bf8114;
extern "C" int g_W_00bf81a0;
extern "C" int g_W_00bf81ac;
extern "C" int g_W_00bf81dc;
extern "C" int g_W_00bf8224;
extern "C" int g_W_00bf8250;
extern "C" int g_W_00bf9cfc;
extern "C" int g_W_00bf9d34;
extern "C" int g_W_00bf9d74;
extern "C" int g_W_00cc1c5c;
extern "C" int g_W_00cc1c8c;
extern "C" int g_W_00cc1cbc;
extern "C" int g_W_00cc1cec;
extern "C" int g_W_00cc1d1c;
extern "C" int g_W_00cc1d4c;
extern "C" int g_W_00cc1d7c;
extern "C" int g_W_00cc1dac;
extern "C" int g_W_00cc1df4;
extern "C" int g_W_00cc1e3c;
extern "C" int g_W_00cc1e84;
extern "C" int g_W_00cc1ecc;
extern "C" int g_W_00cc1efc;
extern "C" int g_W_00cc1f2c;
extern "C" int g_W_00cc1f5c;
extern "C" int g_W_00cc1f8c;
extern "C" int g_W_00cc1fbc;
extern "C" int g_W_00cc1fec;
extern "C" int g_W_00cc2034;
extern "C" int g_W_00cc2064;
extern "C" int g_W_00cc2094;
extern "C" int g_W_00cc20c4;
extern "C" int g_W_00cc210c;
extern "C" int g_W_00cc213c;
extern "C" int g_W_00cc2184;
extern "C" int g_W_00cc21b4;
extern "C" int g_W_00cc21fc;
extern "C" int g_W_00cc2244;
extern "C" int g_W_00cc228c;
extern "C" int g_W_00cc22d4;
extern "C" int g_W_00cc231c;
extern "C" int g_W_00cc2364;
extern "C" int g_W_00cc23ac;
extern "C" int g_W_00cc23f4;
extern "C" int g_W_00cc2424;
extern "C" int g_W_00cc2454;
extern "C" int g_W_00cc249c;
extern "C" int g_W_00cc24e4;
extern "C" int g_W_00cc2514;
extern "C" int g_W_00cc255c;
extern "C" int g_W_00cc258c;
extern "C" int g_W_00cc25d4;
extern "C" int g_W_00cc2604;
extern "C" int g_W_00cc264c;
extern "C" int g_W_00cc267c;
extern "C" int g_W_00cc26ac;
extern "C" int g_W_00cc26dc;
extern "C" int g_W_00cc270c;
extern "C" int g_W_00cc2754;
extern "C" int g_W_00cc279c;
extern "C" int g_W_00cc27cc;
extern "C" int g_W_00cc27fc;
extern "C" int g_W_00cc282c;
extern "C" int g_W_00cc285c;
extern "C" int g_W_00cc28a4;
extern "C" int g_W_00cc28ec;
extern "C" int g_W_00cc2934;
extern "C" int g_W_00cc2964;
extern "C" int g_W_00cc2994;
extern "C" int g_W_00cc29c4;
extern "C" int g_W_00cc2a0c;
extern "C" int g_W_00cc2a3c;
extern "C" int g_W_00cc2a84;
extern "C" int g_W_00cc2acc;
extern "C" int g_W_00cc2b14;
extern "C" int g_W_00cc2b5c;
extern "C" int g_W_00cc2ba4;
extern "C" int g_W_00cc2bd4;
extern "C" int g_W_00cc2c04;
extern "C" int g_W_00cc2c4c;
extern "C" int g_W_00cc2c94;
extern "C" int g_W_00cc2cdc;
extern "C" int g_W_00cc2d0c;
extern "C" int g_W_00cc2d54;
extern "C" int g_W_00cc2d84;
extern "C" int g_W_00cc2dcc;
extern "C" int g_W_00cc2e14;
extern "C" int g_W_00cc2e5c;
extern "C" int g_W_00cc2e8c;

// FUNCTION: SpinTires.exe 0x6d5870 @W_6d5870@4 size=4
extern "C" void* __fastcall W_6d5870(void* self) {
    return static_cast<char*>(self) + 6;
}

// FUNCTION: SpinTires.exe 0x6db6e0 _W_6db6e0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1c5c
extern "C" void* __cdecl W_6db6e0() {
    return &g_W_00cc1c5c;
}

// FUNCTION: SpinTires.exe 0x6db730 _W_6db730 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1c8c
extern "C" void* __cdecl W_6db730() {
    return &g_W_00cc1c8c;
}

// FUNCTION: SpinTires.exe 0x6db740 _W_6db740 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1cbc
extern "C" void* __cdecl W_6db740() {
    return &g_W_00cc1cbc;
}

// FUNCTION: SpinTires.exe 0x6db760 _W_6db760 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1cec
extern "C" void* __cdecl W_6db760() {
    return &g_W_00cc1cec;
}

// FUNCTION: SpinTires.exe 0x6db770 _W_6db770 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1d1c
extern "C" void* __cdecl W_6db770() {
    return &g_W_00cc1d1c;
}

// FUNCTION: SpinTires.exe 0x6db7a0 _W_6db7a0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1d4c
extern "C" void* __cdecl W_6db7a0() {
    return &g_W_00cc1d4c;
}

// FUNCTION: SpinTires.exe 0x6db7d0 _W_6db7d0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1d7c
extern "C" void* __cdecl W_6db7d0() {
    return &g_W_00cc1d7c;
}

// FUNCTION: SpinTires.exe 0x6db800 _W_6db800 size=6
// RELOC: 0x1 DIR32 _g_W_00bf7f08
extern "C" void* __cdecl W_6db800() {
    return &g_W_00bf7f08;
}

// FUNCTION: SpinTires.exe 0x6db810 _W_6db810 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1dac
extern "C" void* __cdecl W_6db810() {
    return &g_W_00cc1dac;
}

// FUNCTION: SpinTires.exe 0x6db830 _W_6db830 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1df4
extern "C" void* __cdecl W_6db830() {
    return &g_W_00cc1df4;
}

// FUNCTION: SpinTires.exe 0x6db850 _W_6db850 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1e3c
extern "C" void* __cdecl W_6db850() {
    return &g_W_00cc1e3c;
}

// FUNCTION: SpinTires.exe 0x6db870 _W_6db870 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1e84
extern "C" void* __cdecl W_6db870() {
    return &g_W_00cc1e84;
}

// FUNCTION: SpinTires.exe 0x6db880 _W_6db880 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1ecc
extern "C" void* __cdecl W_6db880() {
    return &g_W_00cc1ecc;
}

// FUNCTION: SpinTires.exe 0x6db890 _W_6db890 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1efc
extern "C" void* __cdecl W_6db890() {
    return &g_W_00cc1efc;
}

// FUNCTION: SpinTires.exe 0x6db8a0 _W_6db8a0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1f2c
extern "C" void* __cdecl W_6db8a0() {
    return &g_W_00cc1f2c;
}

// FUNCTION: SpinTires.exe 0x6db8b0 _W_6db8b0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1f5c
extern "C" void* __cdecl W_6db8b0() {
    return &g_W_00cc1f5c;
}

// FUNCTION: SpinTires.exe 0x6db8c0 _W_6db8c0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1f8c
extern "C" void* __cdecl W_6db8c0() {
    return &g_W_00cc1f8c;
}

// FUNCTION: SpinTires.exe 0x6db8e0 _W_6db8e0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1fbc
extern "C" void* __cdecl W_6db8e0() {
    return &g_W_00cc1fbc;
}

// FUNCTION: SpinTires.exe 0x6db940 _W_6db940 size=6
// RELOC: 0x1 DIR32 _g_W_00cc1fec
extern "C" void* __cdecl W_6db940() {
    return &g_W_00cc1fec;
}

// FUNCTION: SpinTires.exe 0x6db960 _W_6db960 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2034
extern "C" void* __cdecl W_6db960() {
    return &g_W_00cc2034;
}

// FUNCTION: SpinTires.exe 0x6db990 _W_6db990 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2064
extern "C" void* __cdecl W_6db990() {
    return &g_W_00cc2064;
}

// FUNCTION: SpinTires.exe 0x6db9a0 _W_6db9a0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2094
extern "C" void* __cdecl W_6db9a0() {
    return &g_W_00cc2094;
}

// FUNCTION: SpinTires.exe 0x6db9c0 _W_6db9c0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc20c4
extern "C" void* __cdecl W_6db9c0() {
    return &g_W_00cc20c4;
}

// FUNCTION: SpinTires.exe 0x6db9d0 _W_6db9d0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc210c
extern "C" void* __cdecl W_6db9d0() {
    return &g_W_00cc210c;
}

// FUNCTION: SpinTires.exe 0x6db9f0 _W_6db9f0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc213c
extern "C" void* __cdecl W_6db9f0() {
    return &g_W_00cc213c;
}

// FUNCTION: SpinTires.exe 0x6dba00 _W_6dba00 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2184
extern "C" void* __cdecl W_6dba00() {
    return &g_W_00cc2184;
}

// FUNCTION: SpinTires.exe 0x6dba20 _W_6dba20 size=6
// RELOC: 0x1 DIR32 _g_W_00cc21b4
extern "C" void* __cdecl W_6dba20() {
    return &g_W_00cc21b4;
}

// FUNCTION: SpinTires.exe 0x6dba40 _W_6dba40 size=6
// RELOC: 0x1 DIR32 _g_W_00cc21fc
extern "C" void* __cdecl W_6dba40() {
    return &g_W_00cc21fc;
}

// FUNCTION: SpinTires.exe 0x6dba60 _W_6dba60 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2244
extern "C" void* __cdecl W_6dba60() {
    return &g_W_00cc2244;
}

// FUNCTION: SpinTires.exe 0x6dba80 _W_6dba80 size=6
// RELOC: 0x1 DIR32 _g_W_00cc228c
extern "C" void* __cdecl W_6dba80() {
    return &g_W_00cc228c;
}

// FUNCTION: SpinTires.exe 0x6dbaa0 _W_6dbaa0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc22d4
extern "C" void* __cdecl W_6dbaa0() {
    return &g_W_00cc22d4;
}

// FUNCTION: SpinTires.exe 0x6dbb00 _W_6dbb00 size=6
// RELOC: 0x1 DIR32 _g_W_00cc231c
extern "C" void* __cdecl W_6dbb00() {
    return &g_W_00cc231c;
}

// FUNCTION: SpinTires.exe 0x6dbb20 _W_6dbb20 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2364
extern "C" void* __cdecl W_6dbb20() {
    return &g_W_00cc2364;
}

// FUNCTION: SpinTires.exe 0x6dbb40 _W_6dbb40 size=6
// RELOC: 0x1 DIR32 _g_W_00cc23ac
extern "C" void* __cdecl W_6dbb40() {
    return &g_W_00cc23ac;
}

// FUNCTION: SpinTires.exe 0x6dbb50 _W_6dbb50 size=6
// RELOC: 0x1 DIR32 _g_W_00cc23f4
extern "C" void* __cdecl W_6dbb50() {
    return &g_W_00cc23f4;
}

// FUNCTION: SpinTires.exe 0x6dbb60 _W_6dbb60 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2424
extern "C" void* __cdecl W_6dbb60() {
    return &g_W_00cc2424;
}

// FUNCTION: SpinTires.exe 0x6dbb80 _W_6dbb80 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2454
extern "C" void* __cdecl W_6dbb80() {
    return &g_W_00cc2454;
}

// FUNCTION: SpinTires.exe 0x6dbba0 _W_6dbba0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc249c
extern "C" void* __cdecl W_6dbba0() {
    return &g_W_00cc249c;
}

// FUNCTION: SpinTires.exe 0x6dbbb0 _W_6dbbb0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc24e4
extern "C" void* __cdecl W_6dbbb0() {
    return &g_W_00cc24e4;
}

// FUNCTION: SpinTires.exe 0x6dbbd0 _W_6dbbd0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2514
extern "C" void* __cdecl W_6dbbd0() {
    return &g_W_00cc2514;
}

// FUNCTION: SpinTires.exe 0x6dbbf0 _W_6dbbf0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc255c
extern "C" void* __cdecl W_6dbbf0() {
    return &g_W_00cc255c;
}

// FUNCTION: SpinTires.exe 0x6dbc10 _W_6dbc10 size=6
// RELOC: 0x1 DIR32 _g_W_00cc258c
extern "C" void* __cdecl W_6dbc10() {
    return &g_W_00cc258c;
}

// FUNCTION: SpinTires.exe 0x6dbc20 _W_6dbc20 size=6
// RELOC: 0x1 DIR32 _g_W_00cc25d4
extern "C" void* __cdecl W_6dbc20() {
    return &g_W_00cc25d4;
}

// FUNCTION: SpinTires.exe 0x6dbc40 _W_6dbc40 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2604
extern "C" void* __cdecl W_6dbc40() {
    return &g_W_00cc2604;
}

// FUNCTION: SpinTires.exe 0x6dbc50 _W_6dbc50 size=6
// RELOC: 0x1 DIR32 _g_W_00cc264c
extern "C" void* __cdecl W_6dbc50() {
    return &g_W_00cc264c;
}

// FUNCTION: SpinTires.exe 0x6dbc60 _W_6dbc60 size=6
// RELOC: 0x1 DIR32 _g_W_00cc267c
extern "C" void* __cdecl W_6dbc60() {
    return &g_W_00cc267c;
}

// FUNCTION: SpinTires.exe 0x6dbc70 _W_6dbc70 size=6
// RELOC: 0x1 DIR32 _g_W_00cc26ac
extern "C" void* __cdecl W_6dbc70() {
    return &g_W_00cc26ac;
}

// FUNCTION: SpinTires.exe 0x6dbc80 _W_6dbc80 size=6
// RELOC: 0x1 DIR32 _g_W_00cc26dc
extern "C" void* __cdecl W_6dbc80() {
    return &g_W_00cc26dc;
}

// FUNCTION: SpinTires.exe 0x6dbca0 _W_6dbca0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc270c
extern "C" void* __cdecl W_6dbca0() {
    return &g_W_00cc270c;
}

// FUNCTION: SpinTires.exe 0x6dbcc0 _W_6dbcc0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2754
extern "C" void* __cdecl W_6dbcc0() {
    return &g_W_00cc2754;
}

// FUNCTION: SpinTires.exe 0x6dbce0 _W_6dbce0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc279c
extern "C" void* __cdecl W_6dbce0() {
    return &g_W_00cc279c;
}

// FUNCTION: SpinTires.exe 0x6dbe00 _W_6dbe00 size=6
// RELOC: 0x1 DIR32 _g_W_00bf7ff0
extern "C" void* __cdecl W_6dbe00() {
    return &g_W_00bf7ff0;
}

// FUNCTION: SpinTires.exe 0x6dbe50 _W_6dbe50 size=6
// RELOC: 0x1 DIR32 _g_W_00bf801c
extern "C" void* __cdecl W_6dbe50() {
    return &g_W_00bf801c;
}

// FUNCTION: SpinTires.exe 0x6dbe70 _W_6dbe70 size=6
// RELOC: 0x1 DIR32 _g_W_00bf5f4c
extern "C" void* __cdecl W_6dbe70() {
    return &g_W_00bf5f4c;
}

// FUNCTION: SpinTires.exe 0x6dbf10 _W_6dbf10 size=6
// RELOC: 0x1 DIR32 _g_W_00bf62b4
extern "C" void* __cdecl W_6dbf10() {
    return &g_W_00bf62b4;
}

// FUNCTION: SpinTires.exe 0x6dbf50 _W_6dbf50 size=6
// RELOC: 0x1 DIR32 _g_W_00bf8084
extern "C" void* __cdecl W_6dbf50() {
    return &g_W_00bf8084;
}

// FUNCTION: SpinTires.exe 0x6dbfa0 _W_6dbfa0 size=6
// RELOC: 0x1 DIR32 _g_W_00bf61cc
extern "C" void* __cdecl W_6dbfa0() {
    return &g_W_00bf61cc;
}

// FUNCTION: SpinTires.exe 0x6dbff0 _W_6dbff0 size=6
// RELOC: 0x1 DIR32 _g_W_00bf5f94
extern "C" void* __cdecl W_6dbff0() {
    return &g_W_00bf5f94;
}

// FUNCTION: SpinTires.exe 0x6dc030 _W_6dc030 size=6
// RELOC: 0x1 DIR32 _g_W_00bf80cc
extern "C" void* __cdecl W_6dc030() {
    return &g_W_00bf80cc;
}

// FUNCTION: SpinTires.exe 0x6dc070 _W_6dc070 size=6
// RELOC: 0x1 DIR32 _g_W_00bf6144
extern "C" void* __cdecl W_6dc070() {
    return &g_W_00bf6144;
}

// FUNCTION: SpinTires.exe 0x6dc0b0 _W_6dc0b0 size=6
// RELOC: 0x1 DIR32 _g_W_00bf8114
extern "C" void* __cdecl W_6dc0b0() {
    return &g_W_00bf8114;
}

// FUNCTION: SpinTires.exe 0x6dc170 _W_6dc170 size=6
// RELOC: 0x1 DIR32 _g_W_00bf81a0
extern "C" void* __cdecl W_6dc170() {
    return &g_W_00bf81a0;
}

// FUNCTION: SpinTires.exe 0x6dc190 _W_6dc190 size=6
// RELOC: 0x1 DIR32 _g_W_00bf81ac
extern "C" void* __cdecl W_6dc190() {
    return &g_W_00bf81ac;
}

// FUNCTION: SpinTires.exe 0x6dc1e0 _W_6dc1e0 size=6
// RELOC: 0x1 DIR32 _g_W_00bf81dc
extern "C" void* __cdecl W_6dc1e0() {
    return &g_W_00bf81dc;
}

// FUNCTION: SpinTires.exe 0x6dc220 _W_6dc220 size=6
// RELOC: 0x1 DIR32 _g_W_00bf8224
extern "C" void* __cdecl W_6dc220() {
    return &g_W_00bf8224;
}

// FUNCTION: SpinTires.exe 0x6dc290 _W_6dc290 size=6
// RELOC: 0x1 DIR32 _g_W_00bf8250
extern "C" void* __cdecl W_6dc290() {
    return &g_W_00bf8250;
}

// FUNCTION: SpinTires.exe 0x6ddb60 _W_6ddb60 size=6
// RELOC: 0x1 DIR32 _g_W_00cc27cc
extern "C" void* __cdecl W_6ddb60() {
    return &g_W_00cc27cc;
}

// FUNCTION: SpinTires.exe 0x6ddb80 _W_6ddb80 size=6
// RELOC: 0x1 DIR32 _g_W_00cc27fc
extern "C" void* __cdecl W_6ddb80() {
    return &g_W_00cc27fc;
}

// FUNCTION: SpinTires.exe 0x6ddb90 _W_6ddb90 size=6
// RELOC: 0x1 DIR32 _g_W_00cc282c
extern "C" void* __cdecl W_6ddb90() {
    return &g_W_00cc282c;
}

// FUNCTION: SpinTires.exe 0x6ddbf0 _W_6ddbf0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc285c
extern "C" void* __cdecl W_6ddbf0() {
    return &g_W_00cc285c;
}

// FUNCTION: SpinTires.exe 0x6ddc50 _W_6ddc50 size=6
// RELOC: 0x1 DIR32 _g_W_00cc28a4
extern "C" void* __cdecl W_6ddc50() {
    return &g_W_00cc28a4;
}

// FUNCTION: SpinTires.exe 0x6ddf20 _W_6ddf20 size=6
// RELOC: 0x1 DIR32 _g_W_00cc28ec
extern "C" void* __cdecl W_6ddf20() {
    return &g_W_00cc28ec;
}

// FUNCTION: SpinTires.exe 0x6de0d0 _W_6de0d0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2934
extern "C" void* __cdecl W_6de0d0() {
    return &g_W_00cc2934;
}

// FUNCTION: SpinTires.exe 0x6de0f0 _W_6de0f0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2964
extern "C" void* __cdecl W_6de0f0() {
    return &g_W_00cc2964;
}

// FUNCTION: SpinTires.exe 0x6de120 _W_6de120 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2994
extern "C" void* __cdecl W_6de120() {
    return &g_W_00cc2994;
}

// FUNCTION: SpinTires.exe 0x6de180 _W_6de180 size=6
// RELOC: 0x1 DIR32 _g_W_00cc29c4
extern "C" void* __cdecl W_6de180() {
    return &g_W_00cc29c4;
}

// FUNCTION: SpinTires.exe 0x6de1a0 _W_6de1a0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2a0c
extern "C" void* __cdecl W_6de1a0() {
    return &g_W_00cc2a0c;
}

// FUNCTION: SpinTires.exe 0x6de200 _W_6de200 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2a3c
extern "C" void* __cdecl W_6de200() {
    return &g_W_00cc2a3c;
}

// FUNCTION: SpinTires.exe 0x6de260 _W_6de260 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2a84
extern "C" void* __cdecl W_6de260() {
    return &g_W_00cc2a84;
}

// FUNCTION: SpinTires.exe 0x6de2c0 _W_6de2c0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2acc
extern "C" void* __cdecl W_6de2c0() {
    return &g_W_00cc2acc;
}

// FUNCTION: SpinTires.exe 0x6de400 _W_6de400 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2b14
extern "C" void* __cdecl W_6de400() {
    return &g_W_00cc2b14;
}

// FUNCTION: SpinTires.exe 0x6de420 _W_6de420 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2b5c
extern "C" void* __cdecl W_6de420() {
    return &g_W_00cc2b5c;
}

// FUNCTION: SpinTires.exe 0x6de430 _W_6de430 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2ba4
extern "C" void* __cdecl W_6de430() {
    return &g_W_00cc2ba4;
}

// FUNCTION: SpinTires.exe 0x6de440 _W_6de440 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2bd4
extern "C" void* __cdecl W_6de440() {
    return &g_W_00cc2bd4;
}

// FUNCTION: SpinTires.exe 0x6de460 _W_6de460 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2c04
extern "C" void* __cdecl W_6de460() {
    return &g_W_00cc2c04;
}

// FUNCTION: SpinTires.exe 0x6de480 _W_6de480 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2c4c
extern "C" void* __cdecl W_6de480() {
    return &g_W_00cc2c4c;
}

// FUNCTION: SpinTires.exe 0x6de4a0 _W_6de4a0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2c94
extern "C" void* __cdecl W_6de4a0() {
    return &g_W_00cc2c94;
}

// FUNCTION: SpinTires.exe 0x6de4b0 _W_6de4b0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2cdc
extern "C" void* __cdecl W_6de4b0() {
    return &g_W_00cc2cdc;
}

// FUNCTION: SpinTires.exe 0x6de4f0 _W_6de4f0 size=6
// RELOC: 0x1 DIR32 _g_W_00bf9cfc
extern "C" void* __cdecl W_6de4f0() {
    return &g_W_00bf9cfc;
}

// FUNCTION: SpinTires.exe 0x6de620 _W_6de620 size=6
// RELOC: 0x1 DIR32 _g_W_00bf9d34
extern "C" void* __cdecl W_6de620() {
    return &g_W_00bf9d34;
}

// FUNCTION: SpinTires.exe 0x6de680 _W_6de680 size=6
// RELOC: 0x1 DIR32 _g_W_00bf9d74
extern "C" void* __cdecl W_6de680() {
    return &g_W_00bf9d74;
}

// FUNCTION: SpinTires.exe 0x6debe0 _W_6debe0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2d0c
extern "C" void* __cdecl W_6debe0() {
    return &g_W_00cc2d0c;
}

// FUNCTION: SpinTires.exe 0x6dec00 _W_6dec00 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2d54
extern "C" void* __cdecl W_6dec00() {
    return &g_W_00cc2d54;
}

// FUNCTION: SpinTires.exe 0x6dec60 _W_6dec60 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2d84
extern "C" void* __cdecl W_6dec60() {
    return &g_W_00cc2d84;
}

// FUNCTION: SpinTires.exe 0x6decc0 _W_6decc0 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2dcc
extern "C" void* __cdecl W_6decc0() {
    return &g_W_00cc2dcc;
}

// FUNCTION: SpinTires.exe 0x6ded20 _W_6ded20 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2e14
extern "C" void* __cdecl W_6ded20() {
    return &g_W_00cc2e14;
}

// FUNCTION: SpinTires.exe 0x6df060 _W_6df060 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2e5c
extern "C" void* __cdecl W_6df060() {
    return &g_W_00cc2e5c;
}

// FUNCTION: SpinTires.exe 0x6df080 _W_6df080 size=6
// RELOC: 0x1 DIR32 _g_W_00cc2e8c
extern "C" void* __cdecl W_6df080() {
    return &g_W_00cc2e8c;
}
extern "C" void __cdecl FUN_6fa740();
struct W_6ebf10_Callee { void Apply(int arg); };
struct W_6c18b0_Callee { void Apply(int arg); };
struct W_6dc740_Callee { void Apply(int arg); };
struct W_6dc7a0_Callee { void Apply(int arg); };
struct W_6dccf0_Callee { void Apply(int arg); };
struct W_6dd510_Callee { void Apply(int arg); };
struct W_709020_Callee { void Apply(int arg); };
struct W_6e80e0_Callee { void Apply(int arg); };
struct W_6ddf70_Callee { void Apply(int arg); };
struct W_6e15d0_Callee { void Apply(int arg); };
struct W_6e2560_Callee { void Apply(int arg); };
struct W_70a720_Callee { void Apply(int arg); };
struct W_70a590_Callee { void Apply(int arg); };
struct W_70a730_Callee { void Apply(int arg); };
struct W_6de7b0_Callee { void Apply(int arg); };
struct W_6de810_Callee { void Apply(int arg); };
struct W_7102e0_Callee { void Apply(int arg); };
struct W_710740_Callee { void Apply(int arg); };
struct W_710d60_Callee { void Apply(int arg); };
struct W_6df210_Callee { void Apply(int arg); };
extern "C" void __cdecl FUN_6deef0();


// FUNCTION: SpinTires.exe 0x6c5080 @W_6c5080@4 size=7
// RELOC: 0x2 DIR32 _g_W_bf65d4
extern "C" void __fastcall W_6c5080(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bf65d4;
}

// Residue: target `jmp _FUN_6fa740` vs base `jmp _FUN_6fa740` (referent).
// FUNCTION: SpinTires.exe 0x6c7600 _W_6c7600 size=5
// RELOC: 0x1 REL32 _FUN_6fa740
extern "C" void __cdecl W_6c7600() {
    FUN_6fa740();
}

// Residue (unfinished): 0x6db540 and 0x6db970 forward to FUN_00595930-like
// helpers with a caller-clean thiscall shape; see the Wave 13 report.

// FUNCTION: SpinTires.exe 0x6db560 @W_6db560@4 size=7
// RELOC: 0x2 DIR32 _g_W_bf7f18
extern "C" void __fastcall W_6db560(void* self) {
    *reinterpret_cast<void**>(self) = &g_W_bf7f18;
}

// FUNCTION: SpinTires.exe 0x6db8f0 _W_6db8f0 size=19
// RELOC: 0xe REL32 ?Apply@W_6ebf10_Callee@@QAEXH@Z
extern "C" void __cdecl W_6db8f0(void* p, int arg) {
    if (p) {
        ((W_6ebf10_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6dbab0 _W_6dbab0 size=19
// RELOC: 0xe REL32 ?Apply@W_6c18b0_Callee@@QAEXH@Z
extern "C" void __cdecl W_6dbab0(void* p, int arg) {
    if (p) {
        ((W_6c18b0_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6dbd40 _W_6dbd40 size=19
// RELOC: 0xe REL32 ?Apply@W_6dc740_Callee@@QAEXH@Z
extern "C" void __cdecl W_6dbd40(void* p, int arg) {
    if (p) {
        ((W_6dc740_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6dbd80 _W_6dbd80 size=19
// RELOC: 0xe REL32 ?Apply@W_6dc7a0_Callee@@QAEXH@Z
extern "C" void __cdecl W_6dbd80(void* p, int arg) {
    if (p) {
        ((W_6dc7a0_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6dbea0 _W_6dbea0 size=19
// RELOC: 0xe REL32 ?Apply@W_6dccf0_Callee@@QAEXH@Z
extern "C" void __cdecl W_6dbea0(void* p, int arg) {
    if (p) {
        ((W_6dccf0_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6dc110 _W_6dc110 size=19
// RELOC: 0xe REL32 ?Apply@W_6dd510_Callee@@QAEXH@Z
extern "C" void __cdecl W_6dc110(void* p, int arg) {
    if (p) {
        ((W_6dd510_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6ddba0 _W_6ddba0 size=19
// RELOC: 0xe REL32 ?Apply@W_709020_Callee@@QAEXH@Z
extern "C" void __cdecl W_6ddba0(void* p, int arg) {
    if (p) {
        ((W_709020_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6ddc00 _W_6ddc00 size=19
// RELOC: 0xe REL32 ?Apply@W_6e80e0_Callee@@QAEXH@Z
extern "C" void __cdecl W_6ddc00(void* p, int arg) {
    if (p) {
        ((W_6e80e0_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6ddf30 _W_6ddf30 size=19
// RELOC: 0xe REL32 ?Apply@W_6ddf70_Callee@@QAEXH@Z
extern "C" void __cdecl W_6ddf30(void* p, int arg) {
    if (p) {
        ((W_6ddf70_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6de100 _W_6de100 size=19
// RELOC: 0xe REL32 ?Apply@W_6e15d0_Callee@@QAEXH@Z
extern "C" void __cdecl W_6de100(void* p, int arg) {
    if (p) {
        ((W_6e15d0_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6de130 _W_6de130 size=19
// RELOC: 0xe REL32 ?Apply@W_6e2560_Callee@@QAEXH@Z
extern "C" void __cdecl W_6de130(void* p, int arg) {
    if (p) {
        ((W_6e2560_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6de1b0 _W_6de1b0 size=19
// RELOC: 0xe REL32 ?Apply@W_70a720_Callee@@QAEXH@Z
extern "C" void __cdecl W_6de1b0(void* p, int arg) {
    if (p) {
        ((W_70a720_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6de210 _W_6de210 size=19
// RELOC: 0xe REL32 ?Apply@W_70a590_Callee@@QAEXH@Z
extern "C" void __cdecl W_6de210(void* p, int arg) {
    if (p) {
        ((W_70a590_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6de270 _W_6de270 size=19
// RELOC: 0xe REL32 ?Apply@W_70a730_Callee@@QAEXH@Z
extern "C" void __cdecl W_6de270(void* p, int arg) {
    if (p) {
        ((W_70a730_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6de500 _W_6de500 size=19
// RELOC: 0xe REL32 ?Apply@W_6de7b0_Callee@@QAEXH@Z
extern "C" void __cdecl W_6de500(void* p, int arg) {
    if (p) {
        ((W_6de7b0_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6de550 _W_6de550 size=19
// RELOC: 0xe REL32 ?Apply@W_6de810_Callee@@QAEXH@Z
extern "C" void __cdecl W_6de550(void* p, int arg) {
    if (p) {
        ((W_6de810_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6dec10 _W_6dec10 size=19
// RELOC: 0xe REL32 ?Apply@W_7102e0_Callee@@QAEXH@Z
extern "C" void __cdecl W_6dec10(void* p, int arg) {
    if (p) {
        ((W_7102e0_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6dec70 _W_6dec70 size=19
// RELOC: 0xe REL32 ?Apply@W_710740_Callee@@QAEXH@Z
extern "C" void __cdecl W_6dec70(void* p, int arg) {
    if (p) {
        ((W_710740_Callee*)p)->Apply(arg);
    }
}

// FUNCTION: SpinTires.exe 0x6decd0 _W_6decd0 size=19
// RELOC: 0xe REL32 ?Apply@W_710d60_Callee@@QAEXH@Z
extern "C" void __cdecl W_6decd0(void* p, int arg) {
    if (p) {
        ((W_710d60_Callee*)p)->Apply(arg);
    }
}

// Residue: target `jmp _FUN_6deef0` vs base `jmp _FUN_6deef0` (referent).
// FUNCTION: SpinTires.exe 0x6deff0 _W_6deff0 size=5
// RELOC: 0x1 REL32 _FUN_6deef0
extern "C" void __cdecl W_6deff0() {
    FUN_6deef0();
}

// FUNCTION: SpinTires.exe 0x6df090 _W_6df090 size=19
// RELOC: 0xe REL32 ?Apply@W_6df210_Callee@@QAEXH@Z
extern "C" void __cdecl W_6df090(void* p, int arg) {
    if (p) {
        ((W_6df210_Callee*)p)->Apply(arg);
    }
}

// ---------------------------------------------------------------------------
// Coverage wave: scalar deleting-dtor shape (vtable reset, conditional
// release, return this). Same 31-byte shape as W_6c5190 above.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006c06a0 @W_6c06a0@12 size=31
// RELOC: 0xa DIR32 _g_W_bf64d4
// RELOC: 0x12 REL32 _FUN_00593f9a
extern "C" void* __fastcall W_6c06a0(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf64d4;
    if (flag & 1) {
        FUN_00593f9a(self);
    }
    return self;
}

// FUNCTION: SpinTires.exe 0x006c06d0 @W_6c06d0@12 size=31
// RELOC: 0xa DIR32 _g_W_bf64e0
// RELOC: 0x12 REL32 _FUN_00593f9a
extern "C" void* __fastcall W_6c06d0(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf64e0;
    if (flag & 1) {
        FUN_00593f9a(self);
    }
    return self;
}

// FUNCTION: SpinTires.exe 0x006c0700 @W_6c0700@12 size=31
// RELOC: 0xa DIR32 _g_W_bf64ec
// RELOC: 0x12 REL32 _FUN_00593f9a
extern "C" void* __fastcall W_6c0700(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf64ec;
    if (flag & 1) {
        FUN_00593f9a(self);
    }
    return self;
}

// FUNCTION: SpinTires.exe 0x006c0730 @W_6c0730@12 size=31
// RELOC: 0xa DIR32 _g_W_bf6500
// RELOC: 0x12 REL32 _FUN_00593f9a
extern "C" void* __fastcall W_6c0730(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf6500;
    if (flag & 1) {
        FUN_00593f9a(self);
    }
    return self;
}

// FUNCTION: SpinTires.exe 0x006db570 @W_6db570@12 size=31
// RELOC: 0xa DIR32 _g_W_bf7f18
// RELOC: 0x12 REL32 _FUN_00593f9a
extern "C" void* __fastcall W_6db570(void* self, int pad, int flag) {
    *reinterpret_cast<void**>(self) = &g_W_bf7f18;
    if (flag & 1) {
        FUN_00593f9a(self);
    }
    return self;
}

// ---------------------------------------------------------------------------
// Coverage wave: 16-byte block copy out of an object field.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006c0e80 @W_6c0e80@12 size=30
extern "C" void __fastcall W_6c0e80(char* self, int pad, WV4* out) {
    *out = *reinterpret_cast<WV4*>(self + 0x30);
}

// ---------------------------------------------------------------------------
// Coverage wave: integer min helpers.
// ---------------------------------------------------------------------------



// ---------------------------------------------------------------------------
// Coverage wave: recursive range fills forwarding to an element writer.
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_006d7460(int a, int b, int n, int c);
extern "C" void __cdecl FUN_006d8660(int a, int b, int n, int c);

// FUNCTION: SpinTires.exe 0x006d85c0 _W_6d85c0 size=32
// RELOC: 0x18 REL32 _FUN_006d7460
extern "C" void __cdecl W_6d85c0(int a, int n, int c) {
    if (n > 1) {
        FUN_006d7460(a, 0, n - 1, c);
    }
}

// FUNCTION: SpinTires.exe 0x006d96b0 _W_6d96b0 size=32
// RELOC: 0x18 REL32 _FUN_006d8660
extern "C" void __cdecl W_6d96b0(int a, int n, int c) {
    if (n > 1) {
        FUN_006d8660(a, 0, n - 1, c);
    }
}

// ---------------------------------------------------------------------------
// Coverage wave: masked self-or-null probe.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006da970 @W_6da970@12 size=16
extern "C" void* __fastcall W_6da970(void* self, int pad, u32 mask) {
    if (*reinterpret_cast<u32*>(static_cast<char*>(self) + 0x0c) & mask) {
        return self;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Coverage wave: release a TLS-heap object through its allocator.
// ---------------------------------------------------------------------------

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" void __cdecl FUN_00595090(void* alloc, void* arg);

// FUNCTION: SpinTires.exe 0x006d6bc0 _W_6d6bc0 size=30
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x16 REL32 _FUN_00595090
extern "C" void __cdecl W_6d6bc0(void* arg) {
    char* heap = static_cast<char*>(TlsGetValue(g_W_cba834));
    FUN_00595090(*reinterpret_cast<void**>(heap + 0x2c), arg);
}

// ---------------------------------------------------------------------------
// Coverage wave: byte store through a pointer with large callee-clean frames.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006dc810 _W_6dc810@24 size=10
extern "C" void __stdcall W_6dc810(char* p, int a, int b, int c, int d, int e) {
    *p = 1;
}

// FUNCTION: SpinTires.exe 0x006dc820 _W_6dc820@32 size=10
extern "C" void __stdcall W_6dc820(char* p, int a, int b, int c, int d, int e, int f, int g) {
    *p = 1;
}

// FUNCTION: SpinTires.exe 0x006dc830 _W_6dc830@20 size=10
extern "C" void __stdcall W_6dc830(char* p, int a, int b, int c, int d) {
    *p = 1;
}

// ---------------------------------------------------------------------------
// Coverage wave: constant-return probes.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006dce80 _W_6dce80@8 size=8
extern "C" int __stdcall W_6dce80(int a, int b) {
    return 0x40;
}

// FUNCTION: SpinTires.exe 0x006dcf40 _W_6dcf40@8 size=8
extern "C" int __stdcall W_6dcf40(int a, int b) {
    return 0x20;
}

// ---------------------------------------------------------------------------
// Coverage wave: argument forwarders with callee-clean entry.
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_006c3f10(int a, int b, int c, int d);
extern "C" void __cdecl FUN_006c4320(int a, int b, int c, int d);

// FUNCTION: SpinTires.exe 0x006c4eb0 _W_6c4eb0@16 size=31
// RELOC: 0x15 REL32 _FUN_006c3f10
extern "C" void __stdcall W_6c4eb0(int a, int b, int c, int d) {
    FUN_006c3f10(a, b, c, d);
}

// FUNCTION: SpinTires.exe 0x006c4ed0 _W_6c4ed0@16 size=31
// RELOC: 0x15 REL32 _FUN_006c4320
extern "C" void __stdcall W_6c4ed0(int a, int b, int c, int d) {
    FUN_006c4320(a, b, c, d);
}

// ---------------------------------------------------------------------------
// Coverage wave: virtual tail dispatch through the object head.
// ---------------------------------------------------------------------------

struct WIfaceCov { virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); };

// FUNCTION: SpinTires.exe 0x006c0c50 _W_6c0c50 size=13
extern "C" void __cdecl W_6c0c50(WIfaceCov** p) {
    (*p)->m3();
}

// ---------------------------------------------------------------------------
// Coverage wave: tail-call thunks into a callee with `this` at +4.
// ---------------------------------------------------------------------------

extern "C" void __fastcall FUN_00595ad0(void* self);

// FUNCTION: SpinTires.exe 0x006dbe90 _W_6dbe90 size=12
// RELOC: 0x8 REL32 _FUN_00595ad0
extern "C" void __cdecl W_6dbe90(void* p) {
    FUN_00595ad0(static_cast<char*>(p) + 4);
}

// FUNCTION: SpinTires.exe 0x006dc2a0 @W_6dc2a0@4 size=8
// RELOC: 0x4 REL32 _FUN_00595ad0
extern "C" void __fastcall W_6dc2a0(void* self) {
    FUN_00595ad0(static_cast<char*>(self) + 4);
}

// ---------------------------------------------------------------------------
// Coverage wave: intrusive pointer release.
// ---------------------------------------------------------------------------

extern "C" void __fastcall FUN_005953e0(void* p);

// FUNCTION: SpinTires.exe 0x006dc3b0 @W_6dc3b0@4 size=22
// RELOC: 0xa REL32 _FUN_005953e0
extern "C" void __fastcall W_6dc3b0(void** self) {
    void* p = *self;
    if (p) {
        FUN_005953e0(p);
    }
    *self = 0;
}

// ---------------------------------------------------------------------------
// Coverage wave: lazy negative-cache initialiser.
// ---------------------------------------------------------------------------

extern "C" int __cdecl FUN_006b2f30();

// FUNCTION: SpinTires.exe 0x006df5f0 @W_6df5f0@4 size=31
// RELOC: 0xd REL32 _FUN_006b2f30
extern "C" int __fastcall W_6df5f0(char* self) {
    if (*reinterpret_cast<int*>(self + 0xd4) < 0) {
        *reinterpret_cast<int*>(self + 0xd4) = FUN_006b2f30();
    }
    return *reinterpret_cast<int*>(self + 0xd4);
}

// ---------------------------------------------------------------------------
// Coverage wave: construct sub-object then reset vtable.
// ---------------------------------------------------------------------------

struct W_595930_Callee { void Apply(void* arg); };

// FUNCTION: SpinTires.exe 0x006db540 @W_6db540@12 size=22
// RELOC: 0xc REL32 ?Apply@W_595930_Callee@@QAEXPAX@Z
extern "C" void* __fastcall W_6db540(void* self, int pad, void* arg) {
    ((W_595930_Callee*)(static_cast<char*>(self) + 4))->Apply(arg);
    return self;
}

// FUNCTION: SpinTires.exe 0x006db970 _W_6db970 size=22
// RELOC: 0x11 REL32 ?Apply@W_595930_Callee@@QAEXPAX@Z
extern "C" void __cdecl W_6db970(void* p, void* arg) {
    if (p) {
        ((W_595930_Callee*)(static_cast<char*>(p) + 4))->Apply(arg);
    }
}

// ---------------------------------------------------------------------------
// Coverage wave: return a TLS-heap object to its allocator.
// ---------------------------------------------------------------------------

struct WAlloc {
    virtual void m0();
    virtual void m1();
    virtual void m2(void* obj, unsigned short size);
};

struct WHeapMgr {
    char m_pad00[0x2c];   // +0x00
    WAlloc* m_alloc;     // +0x2c
};
DECOMP_OFFSET_ASSERT(WHeapMgr, m_alloc, 0x2c);

struct WRelObj {
    char m_pad00[4];      // +0x00
    unsigned short m_size; // +0x04
};
DECOMP_OFFSET_ASSERT(WRelObj, m_size, 0x04);

// One shape, 26 instantiations: hand a TLS-heap object back to the
// allocator's virtual release with its stored size word.
#define W_TLS_RELEASE(name)                                            \
    extern "C" void __cdecl name(WRelObj* o) {                         \
        WHeapMgr* heap = static_cast<WHeapMgr*>(TlsGetValue(g_W_cba834)); \
        heap->m_alloc->m2(o, o->m_size);                               \
    }

// FUNCTION: SpinTires.exe 0x006c0550 _W_6c0550 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6c0550)

// FUNCTION: SpinTires.exe 0x006c52b0 _W_6c52b0 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6c52b0)

// FUNCTION: SpinTires.exe 0x006c57a0 _W_6c57a0 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6c57a0)

// FUNCTION: SpinTires.exe 0x006c9000 _W_6c9000 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6c9000)

// FUNCTION: SpinTires.exe 0x006da980 _W_6da980 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6da980)

// FUNCTION: SpinTires.exe 0x006dc550 _W_6dc550 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6dc550)

// FUNCTION: SpinTires.exe 0x006dc5c0 _W_6dc5c0 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6dc5c0)

// FUNCTION: SpinTires.exe 0x006dc6c0 _W_6dc6c0 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6dc6c0)

// FUNCTION: SpinTires.exe 0x006dc890 _W_6dc890 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6dc890)

// FUNCTION: SpinTires.exe 0x006dc960 _W_6dc960 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6dc960)

// FUNCTION: SpinTires.exe 0x006dca40 _W_6dca40 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6dca40)

// FUNCTION: SpinTires.exe 0x006dcb10 _W_6dcb10 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6dcb10)

// FUNCTION: SpinTires.exe 0x006dcf50 _W_6dcf50 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6dcf50)

// FUNCTION: SpinTires.exe 0x006dd030 _W_6dd030 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6dd030)

// FUNCTION: SpinTires.exe 0x006dd5b0 _W_6dd5b0 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6dd5b0)

// FUNCTION: SpinTires.exe 0x006dd650 _W_6dd650 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6dd650)

// FUNCTION: SpinTires.exe 0x006dd6d0 _W_6dd6d0 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6dd6d0)

// FUNCTION: SpinTires.exe 0x006dd7c0 _W_6dd7c0 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6dd7c0)

// FUNCTION: SpinTires.exe 0x006dd860 _W_6dd860 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6dd860)

// FUNCTION: SpinTires.exe 0x006dda10 _W_6dda10 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6dda10)

// FUNCTION: SpinTires.exe 0x006ddfe0 _W_6ddfe0 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6ddfe0)

// FUNCTION: SpinTires.exe 0x006de730 _W_6de730 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6de730)

// FUNCTION: SpinTires.exe 0x006de930 _W_6de930 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6de930)

// FUNCTION: SpinTires.exe 0x006deaa0 _W_6deaa0 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6deaa0)

// FUNCTION: SpinTires.exe 0x006defc0 _W_6defc0 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6defc0)

// FUNCTION: SpinTires.exe 0x006df280 _W_6df280 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE(W_6df280)

// ---------------------------------------------------------------------------
// Coverage wave: TLS-heap allocation forwarded by tail call.
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_00595040(void* alloc, int size);

// Residue (register/schedule, 57.2%): target rewrites its own incoming argument
// slots for a tail call (`mov [esp+0x8], ecx; mov [esp+0x4], eax; jmp`); the
// single-TU build keeps a real push/call pair (`push ecx; push edx; call`).
// FUNCTION: SpinTires.exe 0x006d6b90 _W_6d6b90 size=35
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x1f REL32 _FUN_00595040
extern "C" void __cdecl W_6d6b90(int n) {
    WHeapMgr* heap = static_cast<WHeapMgr*>(TlsGetValue(g_W_cba834));
    FUN_00595040(heap->m_alloc, n * 16);
}

// ---------------------------------------------------------------------------
// Coverage wave: release a counted buffer through the global allocator.
// The flag word keeps its 0x80000000 empty sentinel; a negative flag word
// means the payload was never allocated.
// ---------------------------------------------------------------------------

struct WAlloc2 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4(void* p, int bytes);
};

struct WCont {
    void* m_data;    // +0x00
    int m_count;    // +0x04
    int m_flags;    // +0x08
};
DECOMP_OFFSET_ASSERT(WCont, m_data, 0x00);
DECOMP_OFFSET_ASSERT(WCont, m_count, 0x04);
DECOMP_OFFSET_ASSERT(WCont, m_flags, 0x08);

extern "C" char g_W_c9d02c[];
extern "C" char g_W_c9d034[];

// FUNCTION: SpinTires.exe 0x006d8300 @W_6d8300@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
extern "C" void __fastcall W_6d8300(WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        reinterpret_cast<WAlloc2*>(g_W_c9d02c)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 4);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}


// One shape, 33 instantiations: release a counted buffer through a global
// allocator, keep the 0x80000000 empty sentinel and reset the payload.
#define W_CONT_RELEASE(name, alloc, bytes)                              \
    extern "C" void __fastcall name(WCont* self) {                     \
        self->m_count = 0;                                             \
        if (!(self->m_flags & 0x80000000)) {                            \
            reinterpret_cast<WAlloc2*>(alloc)->m4(self->m_data, bytes); \
        }                                                              \
        self->m_data = 0;                                              \
        self->m_flags = 0x80000000;                                     \
    }

// FUNCTION: SpinTires.exe 0x006d8280 @W_6d8280@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x28 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6d8280, g_W_c9d034, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006d82c0 @W_6d82c0@4 size=60
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x27 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6d82c0, g_W_c9d034, (self->m_flags & 0x3fffffff) * 16)

// FUNCTION: SpinTires.exe 0x006d8340 @W_6d8340@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x28 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6d8340, g_W_c9d034, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006d8380 @W_6d8380@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
W_CONT_RELEASE(W_6d8380, g_W_c9d02c, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006d83c0 @W_6d83c0@4 size=60
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x27 DIR32 _g_W_c9d02c
W_CONT_RELEASE(W_6d83c0, g_W_c9d02c, (self->m_flags & 0x3fffffff) * 16)

// FUNCTION: SpinTires.exe 0x006d8820 @W_6d8820@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x28 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6d8820, g_W_c9d034, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006d8860 @W_6d8860@4 size=60
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x27 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6d8860, g_W_c9d034, (self->m_flags & 0x3fffffff) * 16)

// FUNCTION: SpinTires.exe 0x006d9460 @W_6d9460@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
W_CONT_RELEASE(W_6d9460, g_W_c9d02c, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006d94a0 @W_6d94a0@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x28 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6d94a0, g_W_c9d034, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006d94e0 @W_6d94e0@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
W_CONT_RELEASE(W_6d94e0, g_W_c9d02c, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006d9550 @W_6d9550@4 size=60
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x27 DIR32 _g_W_c9d02c
W_CONT_RELEASE(W_6d9550, g_W_c9d02c, (self->m_flags & 0x3fffffff) * 16)

// FUNCTION: SpinTires.exe 0x006d95b0 @W_6d95b0@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
W_CONT_RELEASE(W_6d95b0, g_W_c9d02c, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006d95f0 @W_6d95f0@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
W_CONT_RELEASE(W_6d95f0, g_W_c9d02c, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006d9630 @W_6d9630@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
W_CONT_RELEASE(W_6d9630, g_W_c9d02c, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006d9670 @W_6d9670@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
W_CONT_RELEASE(W_6d9670, g_W_c9d02c, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006da0c0 @W_6da0c0@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x28 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6da0c0, g_W_c9d034, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006da700 @W_6da700@4 size=59
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x26 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6da700, g_W_c9d034, (self->m_flags & 0x3fffffff) * 2)

// FUNCTION: SpinTires.exe 0x006da840 @W_6da840@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
W_CONT_RELEASE(W_6da840, g_W_c9d02c, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006da880 @W_6da880@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
W_CONT_RELEASE(W_6da880, g_W_c9d02c, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006da8c0 @W_6da8c0@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
W_CONT_RELEASE(W_6da8c0, g_W_c9d02c, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006da900 @W_6da900@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
W_CONT_RELEASE(W_6da900, g_W_c9d02c, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006dd1f0 @W_6dd1f0@4 size=63
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x2a DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6dd1f0, g_W_c9d034, (self->m_flags & 0x3fffffff) * 8)

// FUNCTION: SpinTires.exe 0x006dd230 @W_6dd230@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x28 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6dd230, g_W_c9d034, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006dd270 @W_6dd270@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x28 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6dd270, g_W_c9d034, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006dd2b0 @W_6dd2b0@4 size=60
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x27 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6dd2b0, g_W_c9d034, (self->m_flags & 0x3fffffff) * 32)

// FUNCTION: SpinTires.exe 0x006dd2f0 @W_6dd2f0@4 size=60
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x27 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6dd2f0, g_W_c9d034, (self->m_flags & 0x3fffffff) * 64)

// FUNCTION: SpinTires.exe 0x006dd330 @W_6dd330@4 size=63
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x2a DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6dd330, g_W_c9d034, (self->m_flags & 0x3fffffff) * 8)

// FUNCTION: SpinTires.exe 0x006dd370 @W_6dd370@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x28 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6dd370, g_W_c9d034, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006dd3b0 @W_6dd3b0@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x28 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6dd3b0, g_W_c9d034, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006dd3f0 @W_6dd3f0@4 size=60
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x27 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6dd3f0, g_W_c9d034, (self->m_flags & 0x3fffffff) * 32)

// FUNCTION: SpinTires.exe 0x006dd430 @W_6dd430@4 size=60
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x27 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6dd430, g_W_c9d034, (self->m_flags & 0x3fffffff) * 64)

// FUNCTION: SpinTires.exe 0x006df190 @W_6df190@4 size=60
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x27 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6df190, g_W_c9d034, (self->m_flags & 0x3fffffff) * 16)

// FUNCTION: SpinTires.exe 0x006df1d0 @W_6df1d0@4 size=60
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x27 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6df1d0, g_W_c9d034, (self->m_flags & 0x3fffffff) * 16)

// Same release shape, but the allocator arrives as the first stack argument.
#define W_CONT_RELEASE_PARAM(name, bytes)                               \
    extern "C" void __fastcall name(WCont* self, int pad, WAlloc2* alloc) { \
        self->m_count = 0;                                             \
        if (!(self->m_flags & 0x80000000)) {                            \
            alloc->m4(self->m_data, bytes);                             \
        }                                                              \
        self->m_data = 0;                                              \
        self->m_flags = 0x80000000;                                     \
    }

// FUNCTION: SpinTires.exe 0x006d72e0 @W_6d72e0@12 size=58
W_CONT_RELEASE_PARAM(W_6d72e0, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006d7390 @W_6d7390@12 size=58
W_CONT_RELEASE_PARAM(W_6d7390, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006d85e0 @W_6d85e0@12 size=58
W_CONT_RELEASE_PARAM(W_6d85e0, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006d8620 @W_6d8620@12 size=58
W_CONT_RELEASE_PARAM(W_6d8620, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006dd0f0 @W_6dd0f0@12 size=58
W_CONT_RELEASE_PARAM(W_6dd0f0, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006dd130 @W_6dd130@12 size=58
W_CONT_RELEASE_PARAM(W_6dd130, (self->m_flags & 0x3fffffff) * 4)

// FUNCTION: SpinTires.exe 0x006d7320 @W_6d7320@12 size=57
W_CONT_RELEASE_PARAM(W_6d7320, (self->m_flags & 0x3fffffff) * 16)

// FUNCTION: SpinTires.exe 0x006df150 @W_6df150@12 size=57
W_CONT_RELEASE_PARAM(W_6df150, (self->m_flags & 0x3fffffff) * 16)

// FUNCTION: SpinTires.exe 0x006dd170 @W_6dd170@12 size=57
W_CONT_RELEASE_PARAM(W_6dd170, (self->m_flags & 0x3fffffff) * 32)

// FUNCTION: SpinTires.exe 0x006dd1b0 @W_6dd1b0@12 size=57
W_CONT_RELEASE_PARAM(W_6dd1b0, (self->m_flags & 0x3fffffff) * 64)

// ---------------------------------------------------------------------------
// Coverage wave: append a 16-byte record, growing the buffer first when full.
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_00597460(void* alloc, void* cont, int size);

// FUNCTION: SpinTires.exe 0x006d68f0 @W_6d68f0@12 size=50
extern "C" void* __fastcall W_6d68f0(WCont* self, int pad, void* alloc) {
    if (self->m_count == (self->m_flags & 0x3fffffff)) {
        FUN_00597460(alloc, self, 16);
    }
    return static_cast<char*>(self->m_data) + (self->m_count++ << 4);
}

// FUNCTION: SpinTires.exe 0x006d7670 @W_6d7670@4 size=48
// RELOC: 0x14 DIR32 _g_W_c9d034
extern "C" void* __fastcall W_6d7670(WCont* self) {
    if (self->m_count == (self->m_flags & 0x3fffffff)) {
        FUN_00597460(reinterpret_cast<WAlloc2*>(g_W_c9d034), self, 16);
    }
    return static_cast<char*>(self->m_data) + (self->m_count++ << 4);
}

// ---------------------------------------------------------------------------
// Coverage wave: construct an aligned local through its ctor and return the
// first word (aligned frames force the frame pointer).
// ---------------------------------------------------------------------------

template <int N>
struct WAligned {
    __declspec(align(16)) int m[N];
};

struct WZero4 { int m; };
struct WLocalCtor {
    void Init(WZero4 v);
};

// FUNCTION: SpinTires.exe 0x006db920 _W_6db920 size=28
// RELOC: 0x11 REL32 ?Init@WLocalCtor@@QAEXUWZero4@@@Z
extern "C" int __cdecl W_6db920() {
    WAligned<0x1c> buf;
    reinterpret_cast<WLocalCtor*>(&buf)->Init(WZero4());
    return *reinterpret_cast<int*>(&buf);
}

// ---------------------------------------------------------------------------
// Coverage wave: destructor shape - reset vtable, then when the flag is set
// hand the object and its stored size word back to the TLS allocator.
// ---------------------------------------------------------------------------

#define W_DTOR_RELEASE(name)                                           \
    extern "C" void* __fastcall name(void* self, int pad, int flag) {   \
        *reinterpret_cast<void**>(self) = &g_W_bece58;                  \
        if (flag & 1) {                                                \
            WHeapMgr* heap = static_cast<WHeapMgr*>(TlsGetValue(g_W_cba834)); \
            heap->m_alloc->m2(self,                                    \
                *reinterpret_cast<unsigned short*>(static_cast<char*>(self) + 4)); \
        }                                                              \
        return self;                                                   \
    }

// FUNCTION: SpinTires.exe 0x006c0580 @W_6c0580@12 size=50
// RELOC: 0xa DIR32 _g_W_bece58
// RELOC: 0x11 DIR32 _g_W_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
W_DTOR_RELEASE(W_6c0580)

// FUNCTION: SpinTires.exe 0x006c3270 @W_6c3270@12 size=50
// RELOC: 0xa DIR32 _g_W_bece58
// RELOC: 0x11 DIR32 _g_W_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
W_DTOR_RELEASE(W_6c3270)

// FUNCTION: SpinTires.exe 0x006c52e0 @W_6c52e0@12 size=50
// RELOC: 0xa DIR32 _g_W_bece58
// RELOC: 0x11 DIR32 _g_W_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
W_DTOR_RELEASE(W_6c52e0)

// FUNCTION: SpinTires.exe 0x006c9030 @W_6c9030@12 size=50
// RELOC: 0xa DIR32 _g_W_bece58
// RELOC: 0x11 DIR32 _g_W_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
W_DTOR_RELEASE(W_6c9030)

// FUNCTION: SpinTires.exe 0x006c90a0 @W_6c90a0@12 size=50
// RELOC: 0xa DIR32 _g_W_bece58
// RELOC: 0x11 DIR32 _g_W_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
W_DTOR_RELEASE(W_6c90a0)

// FUNCTION: SpinTires.exe 0x006c9120 @W_6c9120@12 size=50
// RELOC: 0xa DIR32 _g_W_bece58
// RELOC: 0x11 DIR32 _g_W_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
W_DTOR_RELEASE(W_6c9120)

// FUNCTION: SpinTires.exe 0x006dc580 @W_6dc580@12 size=50
// RELOC: 0xa DIR32 _g_W_bece58
// RELOC: 0x11 DIR32 _g_W_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
W_DTOR_RELEASE(W_6dc580)

// FUNCTION: SpinTires.exe 0x006dc5f0 @W_6dc5f0@12 size=50
// RELOC: 0xa DIR32 _g_W_bece58
// RELOC: 0x11 DIR32 _g_W_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
W_DTOR_RELEASE(W_6dc5f0)

// FUNCTION: SpinTires.exe 0x006dcea0 @W_6dcea0@12 size=50
// RELOC: 0xa DIR32 _g_W_bece58
// RELOC: 0x11 DIR32 _g_W_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
W_DTOR_RELEASE(W_6dcea0)

// FUNCTION: SpinTires.exe 0x006dcf90 @W_6dcf90@12 size=50
// RELOC: 0xa DIR32 _g_W_bece58
// RELOC: 0x11 DIR32 _g_W_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
W_DTOR_RELEASE(W_6dcf90)

// FUNCTION: SpinTires.exe 0x006dd070 @W_6dd070@12 size=50
// RELOC: 0xa DIR32 _g_W_bece58
// RELOC: 0x11 DIR32 _g_W_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
W_DTOR_RELEASE(W_6dd070)

// FUNCTION: SpinTires.exe 0x006de770 @W_6de770@12 size=50
// RELOC: 0xa DIR32 _g_W_bece58
// RELOC: 0x11 DIR32 _g_W_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
W_DTOR_RELEASE(W_6de770)

// Same release shape when the counted buffer sits at a nonzero offset inside a
// larger object (element data / count / flag word are consecutive).
template <int Off>
struct WContAt {
    char m_pad[Off];  // +0x00
    void* m_data;     // +Off
    int m_count;      // +Off+4
    int m_flags;      // +Off+8
};

#define W_CONT_RELEASE_AT(name, off, alloc, bytes)                      \
    extern "C" void __fastcall name(WContAt<off>* self) {               \
        self->m_count = 0;                                             \
        if (!(self->m_flags & 0x80000000)) {                            \
            reinterpret_cast<WAlloc2*>(alloc)->m4(self->m_data, bytes); \
        }                                                              \
        self->m_data = 0;                                              \
        self->m_flags = 0x80000000;                                     \
    }

// FUNCTION: SpinTires.exe 0x006da120 @W_6da120@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x27 DIR32 _g_W_c9d034
W_CONT_RELEASE_AT(W_6da120, 4, g_W_c9d034, (self->m_flags & 0x3fffffff) * 2)

// FUNCTION: SpinTires.exe 0x006dde10 @W_6dde10@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x27 DIR32 _g_W_c9d034
W_CONT_RELEASE_AT(W_6dde10, 0x10, g_W_c9d034, (self->m_flags & 0x3fffffff) * 2)

// ---------------------------------------------------------------------------
// Coverage wave: run the base destructor, then conditionally release storage.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006c0ca0 @W_6c0ca0@12 size=49
// RELOC: 0x4 REL32 @W_6c09a0@4
// RELOC: 0x10 DIR32 _g_W_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void* __fastcall W_6c0ca0(void* self, int pad, int flag) {
    W_6c09a0(self);
    if (flag & 1) {
        WHeapMgr* heap = static_cast<WHeapMgr*>(TlsGetValue(g_W_cba834));
        heap->m_alloc->m2(self, *reinterpret_cast<unsigned short*>(static_cast<char*>(self) + 4));
    }
    return self;
}

// One shape, 14 instantiations: chain into a base destructor (this in ecx)
// and then return the storage when the flag bit is set.
#define W_DTOR_CHAIN(name, callee)                                     \
    extern "C" void* __fastcall name(void* self, int pad, int flag) {   \
        callee(self);                                                  \
        if (flag & 1) {                                                \
            WHeapMgr* heap = static_cast<WHeapMgr*>(TlsGetValue(g_W_cba834)); \
            heap->m_alloc->m2(self,                                    \
                *reinterpret_cast<unsigned short*>(static_cast<char*>(self) + 4)); \
        }                                                              \
        return self;                                                   \
    }

extern "C" void __fastcall FUN_006d2d60(void* self);

// FUNCTION: SpinTires.exe 0x006db400 @W_6db400@12 size=49
// RELOC: 0x4 REL32 @FUN_006d2d60@4
// RELOC: 0x10 DIR32 _g_W_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
W_DTOR_CHAIN(W_6db400, FUN_006d2d60)

extern "C" void __fastcall FUN_007031e0(void* self);

// FUNCTION: SpinTires.exe 0x006dc8c0 @W_6dc8c0@12 size=49
// RELOC: 0x4 REL32 @FUN_007031e0@4
// RELOC: 0x10 DIR32 _g_W_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
W_DTOR_CHAIN(W_6dc8c0, FUN_007031e0)

extern "C" void __fastcall FUN_00703240(void* self);

// FUNCTION: SpinTires.exe 0x006dca70 @W_6dca70@12 size=49
// RELOC: 0x4 REL32 @FUN_00703240@4
// RELOC: 0x10 DIR32 _g_W_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
W_DTOR_CHAIN(W_6dca70, FUN_00703240)

extern "C" void __fastcall FUN_006e4140(void* self);

// FUNCTION: SpinTires.exe 0x006dcd80 @W_6dcd80@12 size=49
// RELOC: 0x4 REL32 @FUN_006e4140@4
// RELOC: 0x10 DIR32 _g_W_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
W_DTOR_CHAIN(W_6dcd80, FUN_006e4140)

extern "C" void __fastcall FUN_00704af0(void* self);

// FUNCTION: SpinTires.exe 0x006dd5e0 @W_6dd5e0@12 size=49
// RELOC: 0x4 REL32 @FUN_00704af0@4
// RELOC: 0x10 DIR32 _g_W_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
W_DTOR_CHAIN(W_6dd5e0, FUN_00704af0)

extern "C" void __fastcall FUN_00705320(void* self);

// FUNCTION: SpinTires.exe 0x006dd680 @W_6dd680@12 size=49
// RELOC: 0x4 REL32 @FUN_00705320@4
// RELOC: 0x10 DIR32 _g_W_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
W_DTOR_CHAIN(W_6dd680, FUN_00705320)

extern "C" void __fastcall FUN_00706510(void* self);

// FUNCTION: SpinTires.exe 0x006dd7f0 @W_6dd7f0@12 size=49
// RELOC: 0x4 REL32 @FUN_00706510@4
// RELOC: 0x10 DIR32 _g_W_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
W_DTOR_CHAIN(W_6dd7f0, FUN_00706510)

extern "C" void __fastcall FUN_006dd700(void* self);

// FUNCTION: SpinTires.exe 0x006dd950 @W_6dd950@12 size=49
// RELOC: 0x4 REL32 @FUN_006dd700@4
// RELOC: 0x10 DIR32 _g_W_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
W_DTOR_CHAIN(W_6dd950, FUN_006dd700)

extern "C" void __fastcall FUN_006dda40(void* self);

// FUNCTION: SpinTires.exe 0x006ddaf0 @W_6ddaf0@12 size=49
// RELOC: 0x4 REL32 @FUN_006dda40@4
// RELOC: 0x10 DIR32 _g_W_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
W_DTOR_CHAIN(W_6ddaf0, FUN_006dda40)

extern "C" void __fastcall FUN_0070a090(void* self);

// FUNCTION: SpinTires.exe 0x006de010 @W_6de010@12 size=49
// RELOC: 0x4 REL32 @FUN_0070a090@4
// RELOC: 0x10 DIR32 _g_W_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
W_DTOR_CHAIN(W_6de010, FUN_0070a090)

extern "C" void __fastcall FUN_006de9a0(void* self);

// FUNCTION: SpinTires.exe 0x006dea00 @W_6dea00@12 size=49
// RELOC: 0x4 REL32 @FUN_006de9a0@4
// RELOC: 0x10 DIR32 _g_W_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
W_DTOR_CHAIN(W_6dea00, FUN_006de9a0)

extern "C" void __fastcall FUN_006deaf0(void* self);

// FUNCTION: SpinTires.exe 0x006deb50 @W_6deb50@12 size=49
// RELOC: 0x4 REL32 @FUN_006deaf0@4
// RELOC: 0x10 DIR32 _g_W_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
W_DTOR_CHAIN(W_6deb50, FUN_006deaf0)

extern "C" void __fastcall FUN_006deef0(void* self);

// FUNCTION: SpinTires.exe 0x006df000 @W_6df000@12 size=49
// RELOC: 0x4 REL32 @FUN_006deef0@4
// RELOC: 0x10 DIR32 _g_W_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
W_DTOR_CHAIN(W_6df000, FUN_006deef0)

extern "C" void __fastcall FUN_006df2b0(void* self);

// FUNCTION: SpinTires.exe 0x006df360 @W_6df360@12 size=49
// RELOC: 0x4 REL32 @FUN_006df2b0@4
// RELOC: 0x10 DIR32 _g_W_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
W_DTOR_CHAIN(W_6df360, FUN_006df2b0)

// ---------------------------------------------------------------------------
// Coverage wave: TLS-allocator release with a constant size, and the
// allocator's second virtual returning a fresh record.
// ---------------------------------------------------------------------------

#define W_TLS_RELEASE_CONST(name, bytes)                                \
    extern "C" void __cdecl name(void* p) {                             \
        if (p) {                                                       \
            WHeapMgr* heap = static_cast<WHeapMgr*>(TlsGetValue(g_W_cba834)); \
            heap->m_alloc->m2(p, bytes);                                \
        }                                                              \
    }

// FUNCTION: SpinTires.exe 0x006c5250 _W_6c5250 size=36
// RELOC: 0xa DIR32 _g_W_cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE_CONST(W_6c5250, 8)

// FUNCTION: SpinTires.exe 0x006c5320 _W_6c5320 size=36
// RELOC: 0xa DIR32 _g_W_cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE_CONST(W_6c5320, 8)

// FUNCTION: SpinTires.exe 0x006c5380 _W_6c5380 size=36
// RELOC: 0xa DIR32 _g_W_cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE_CONST(W_6c5380, 0x30)

// FUNCTION: SpinTires.exe 0x006c53e0 _W_6c53e0 size=36
// RELOC: 0xa DIR32 _g_W_cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE_CONST(W_6c53e0, 0xc)

// FUNCTION: SpinTires.exe 0x006d5cb0 _W_6d5cb0 size=36
// RELOC: 0xa DIR32 _g_W_cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE_CONST(W_6d5cb0, 0x10)

// FUNCTION: SpinTires.exe 0x006dc520 _W_6dc520 size=36
// RELOC: 0xa DIR32 _g_W_cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE_CONST(W_6dc520, 0x5c)

// FUNCTION: SpinTires.exe 0x006dc910 _W_6dc910 size=36
// RELOC: 0xa DIR32 _g_W_cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE_CONST(W_6dc910, 8)

// FUNCTION: SpinTires.exe 0x006ddcd0 _W_6ddcd0 size=36
// RELOC: 0xa DIR32 _g_W_cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE_CONST(W_6ddcd0, 0x50)

// FUNCTION: SpinTires.exe 0x006ddd00 _W_6ddd00 size=36
// RELOC: 0xa DIR32 _g_W_cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE_CONST(W_6ddd00, 0x20)

// FUNCTION: SpinTires.exe 0x006de320 _W_6de320 size=36
// RELOC: 0xa DIR32 _g_W_cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
W_TLS_RELEASE_CONST(W_6de320, 0x40)

// Allocator interface with the record factory in the second slot.
struct WAllocX {
    virtual void m0();
    virtual void* m1(void* p);
};

struct WRes {
    char m_pad00[4];       // +0x00
    unsigned short m_w;    // +0x04
};
DECOMP_OFFSET_ASSERT(WRes, m_w, 0x04);

#define W_TLS_NEW_WORD(name)                                           \
    extern "C" void __cdecl name(void* p) {                             \
        WHeapMgr* heap = static_cast<WHeapMgr*>(TlsGetValue(g_W_cba834)); \
        WRes* r = static_cast<WRes*>(reinterpret_cast<WAllocX*>(heap->m_alloc)->m1(p)); \
        r->m_w = static_cast<unsigned short>(reinterpret_cast<unsigned int>(p)); \
    }

// FUNCTION: SpinTires.exe 0x006c5440 _W_6c5440 size=34
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_NEW_WORD(W_6c5440)

// FUNCTION: SpinTires.exe 0x006c8fc0 _W_6c8fc0 size=34
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_NEW_WORD(W_6c8fc0)

// FUNCTION: SpinTires.exe 0x006d5c80 _W_6d5c80 size=34
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
W_TLS_NEW_WORD(W_6d5c80)

// FUNCTION: SpinTires.exe 0x006c73c0 _W_6c73c0 size=31
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl W_6c73c0(int n) {
    WHeapMgr* heap = static_cast<WHeapMgr*>(TlsGetValue(g_W_cba834));
    reinterpret_cast<WAllocX*>(heap->m_alloc)->m1(reinterpret_cast<void*>(n * 512));
}

// FUNCTION: SpinTires.exe 0x006c7440 _W_6c7440@4 size=36
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __stdcall W_6c7440(void** out) {
    WHeapMgr* heap = static_cast<WHeapMgr*>(TlsGetValue(g_W_cba834));
    *out = reinterpret_cast<WAllocX*>(heap->m_alloc)->m1(reinterpret_cast<void*>(0x200));
}

// ---------------------------------------------------------------------------
// Coverage wave: 7-element stride release (56 bytes per element).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006dee00 @W_6dee00@12 size=71
W_CONT_RELEASE_PARAM(W_6dee00, (self->m_flags & 0x3fffffff) * 56)

// FUNCTION: SpinTires.exe 0x006dee50 @W_6dee50@4 size=71
// RELOC: 0x22 DIR32 _g_W_c9d034
// RELOC: 0x32 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6dee50, g_W_c9d034, (self->m_flags & 0x3fffffff) * 56)

// FUNCTION: SpinTires.exe 0x006deea0 @W_6deea0@4 size=71
// RELOC: 0x22 DIR32 _g_W_c9d034
// RELOC: 0x32 DIR32 _g_W_c9d034
W_CONT_RELEASE(W_6deea0, g_W_c9d034, (self->m_flags & 0x3fffffff) * 56)

// ---------------------------------------------------------------------------
// Coverage wave: release the counted buffer, then return the object itself to
// the TLS allocator when the deleting flag is set.
// ---------------------------------------------------------------------------

// Residue (register/schedule, 93.9%): target keeps the null test on the
// deleting path (`test esi, esi; je`); the build proves the this pointer
// non-null and elides it (two nops).
// FUNCTION: SpinTires.exe 0x006daa00 @W_6daa00@12 size=102
// RELOC: 0x13 DIR32 _g_W_c9d034
// RELOC: 0x27 DIR32 _g_W_c9d034
// RELOC: 0x48 DIR32 _g_W_cba834
// RELOC: 0x4f DIR32 __imp__TlsGetValue@4
extern "C" void* __fastcall W_6daa00(void* self, int pad, int flag) {
    WContAt<4>* c = static_cast<WContAt<4>*>(self);
    c->m_count = 0;
    if (!(c->m_flags & 0x80000000)) {
        reinterpret_cast<WAlloc2*>(g_W_c9d034)->m4(c->m_data, (c->m_flags & 0x3fffffff) * 2);
    }
    c->m_data = 0;
    c->m_flags = 0x80000000;
    if ((flag & 1) && self) {
        WHeapMgr* heap = static_cast<WHeapMgr*>(TlsGetValue(g_W_cba834));
        heap->m_alloc->m2(self, 0x10);
    }
    return self;
}

// === WAVE 30 BEGIN ===

extern "C" void __cdecl FUN_00597460(void* alloc, void* cont, int size);
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dst, unsigned dstSize, const void* src, unsigned srcSize);
// Wave 30 shared type/referent support (copied from the verified exe_a / exe_b strata).
extern "C" {
extern unsigned long g_TlsIdx_00CBA834;
extern u32 g_exe_00c9d034;
}
namespace w30_support {

struct TlsVtable28;
struct TlsObj28 {
    TlsVtable28* m_vt;
    void* Set(short arg);
    void Notify(void* p, u16 w);
};
struct TlsVtable28 {
    u8 m_pad00[4];
    void* (__thiscall TlsObj28::*m_set)(short);        // +0x04
    void (__thiscall TlsObj28::*m_notify)(void*, u16); // +0x08
};
DECOMP_OFFSET_ASSERT(TlsVtable28, m_set, 0x04);
DECOMP_OFFSET_ASSERT(TlsVtable28, m_notify, 0x08);
struct TlsContext28 {
    u8 m_pad00[0x2c];
    TlsObj28* m_obj; // +0x2c
};
DECOMP_OFFSET_ASSERT(TlsContext28, m_obj, 0x2c);
struct TlsVtbl4 {
    void* m_pad0;
    u8* (__stdcall *slot1)(u32 p);
};
DECOMP_OFFSET_ASSERT(TlsVtbl4, slot1, 4);
struct TlsHolder4 { TlsVtbl4* m_vt; };
struct TlsBlock4 { u8 m_pad00[0x2c]; TlsHolder4* m_holder; };
DECOMP_OFFSET_ASSERT(TlsBlock4, m_holder, 0x2c);

inline void NotifyTls28(void* p) {
    TlsContext28* ctx = (TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
inline void SetTls28(u32 p) {
    TlsBlock4* b = (TlsBlock4*)TlsGetValue(g_TlsIdx_00CBA834);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}
inline void FreeTlsFlag28(void* self) {
    TlsContext28* tb = (TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    TlsObj28* obj = tb->m_obj;
    (obj->*obj->m_vt->m_notify)(self, *(u16*)((char*)self + 4));
}

struct GlobalAlloc28 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p, u32 size);
};
struct GlobVec28 {
    u8* m_first; // +0x00
    int m_count; // +0x04
    u32 m_cap;   // +0x08
};
DECOMP_OFFSET_ASSERT(GlobVec28, m_count, 0x04);
DECOMP_OFFSET_ASSERT(GlobVec28, m_cap, 0x08);

template <u32 Scale>
inline void ReleaseGlob(GlobVec28* v) {
    v->m_count = 0;
    u32 cap = v->m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((GlobalAlloc28*)&g_exe_00c9d034)->Free(v->m_first, (cap & 0x3fffffffu) * Scale);
    }
    v->m_first = 0;
    v->m_cap = 0x80000000u;
}

} // namespace w30_support
using namespace w30_support;


// Wave 30 second-stratum allocator / table types.
extern "C" char g_w30_alloc_c9d034[];
extern "C" unsigned long g_w30_tls_cba834[];

struct W30_WAlloc2 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4(void* p, int bytes);
};
struct W30_WCont {
    void* m_data;    // +0x00
    int m_count;     // +0x04
    int m_flags;     // +0x08
};
DECOMP_OFFSET_ASSERT(W30_WCont, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_WCont, m_flags, 0x08);
inline void W30_ReleaseWCont(W30_WCont* self, u32 scale) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((W30_WAlloc2*)g_w30_alloc_c9d034)->m4(self->m_data, (self->m_flags & 0x3fffffff) * (int)scale);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}

struct W30_SBufAlloc {
    virtual void Pad0(); virtual void Pad1(); virtual void Pad2();
    virtual void* Alloc(int* bytes);         // +0x0c
    virtual void Free(void* ptr, u32 bytes); // +0x10
};
inline void W30_ReleaseSBuf(void* ptr, int unused, u32* size, u32 scale) {
    unused = 0;
    if ((*size & 0x80000000u) == 0) {
        ((W30_SBufAlloc*)g_w30_alloc_c9d034)->Free(ptr, (*size & 0x3fffffffu) * scale);
    }
    ptr = 0;
    *size = 0x80000000u;
}

struct W30_Alloc2 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* p, u32 size);
    virtual void Slot3();
    virtual void Deallocate(void* p, u32 size);
};
inline void W30_ReleaseRelVec(u32*& first, u32& count, u32& cap, u32 elem) {
    count = 0;
    u32 c = cap;
    if ((c & 0x80000000u) == 0) {
        ((W30_Alloc2*)g_w30_alloc_c9d034)->Deallocate(first, (c & 0x3fffffffu) * elem);
    }
    first = 0;
    cap = 0x80000000u;
}

struct W30_DeallocVtblThis {
    void* m_slot0; void* m_slot1; void* m_slot2; void* m_slot3;
    void (__thiscall* m_dealloc)(void* self, void* p, u32 bytes); // +0x10
};
inline void W30_ReleaseTaggedBuf(void*& data, int& size, u32& cap, void* alloc, u32 scale) {
    u32 c = cap;
    size = 0;
    if ((c & 0x80000000u) == 0) {
        W30_DeallocVtblThis* vt = *(W30_DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, data, (c & 0x3fffffffu) * scale);
    }
    data = 0;
    cap = 0x80000000u;
}

struct W30_ZeroArg { u32 x; };
struct W30_ReleaseTail { void Method(); };
namespace exe_q { struct TlsAllocHelper { void Alloc(void* p, u32 n); }; }
struct W30_ResAlloc {
    virtual void P0() {} virtual void P1() {} virtual void P2() {}
    virtual u32 Reserve(int* bytes) = 0; // +0x0c
};
struct W30_SResReq { u32 m_count; };
template<int Tag> struct W30_SReserve : W30_ResAlloc {
    u32 F(W30_SResReq* req) {
        int bytes = req->m_count * 4;
        u32 ret = Reserve(&bytes);
        req->m_count = bytes / 4;
        return ret;
    }
};

struct W30_VtFwd {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void slot(s32 a, s32 b);
};
template<int Scale>
struct W30_ScaleFwd {
    void Forward(s32 a, s32 b) { ((W30_VtFwd*)this)->slot(a, b * Scale); }
};

struct W30_DispInner;
struct W30_Dispatch28 {
    W30_DispInner* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
};
struct W30_DispInner {
    void* m_pad[4];
    void (__thiscall* m_fn)(void*, int, int);
};
DECOMP_OFFSET_ASSERT(W30_DispInner, m_fn, 0x10);

struct W30_Disp4506a0 {
    u8 m_pad00[0x0C];
    void* m_obj; // +0x0C
    void* m_fn;  // +0x10
    void invoke(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(W30_Disp4506a0, m_obj, 0x0C);
DECOMP_OFFSET_ASSERT(W30_Disp4506a0, m_fn, 0x10);

struct W30_AoSwap3 {
    s32 m_0, m_4, m_8;
    void Swap(W30_AoSwap3* other);
};
struct W30_Rec8 { int m_key; int m_value; };
struct W30_KeyList {
    W30_Rec8* m_data; // +0x00
    int m_pad04;
    int m_limit;      // +0x08
    int Next(int index) const;
};
DECOMP_OFFSET_ASSERT(W30_KeyList, m_limit, 0x08);

struct W30_TlsAlloc2 {
    u8 m_pad[8];
    u32 m_limit;  // +0x08
    u32 m_cur;    // +0x0C
    u8 m_pad2[4];
    u32 m_14;     // +0x14
};
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_cur, 0x0C);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_14, 0x14);


extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
template <u32 Unit>
inline int EnsureImpl(u32* cap, void* self, void* alloc, int n) {
    int c = (int)(*cap & 0x3fffffffu);
    if (c < n) {
        return FUN_005973d0(alloc, self, n, Unit);
    }
    return 0;
}
template <u32 Unit>
inline int EnsureDoubledImpl(u32* cap, void* self, void* alloc, int n) {
    int c = (int)(*cap & 0x3fffffffu);
    if (c < n) {
        int next = c * 2;
        if (n >= next) next = n;
        return FUN_005973d0(alloc, self, next, Unit);
    }
    return 0;
}


struct W30_AfAllocObj;
struct W30_AfAllocVtbl {
    u8 m_pad[0x10];
    void (W30_AfAllocObj::*m_dealloc)(void*, u32); // +0x10
};
DECOMP_OFFSET_ASSERT(W30_AfAllocVtbl, m_dealloc, 0x10);
struct W30_AfAllocObj {
    W30_AfAllocVtbl* m_vt;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Dealloc(void*, u32);
};
inline void W30_AfDealloc(void* p, u32 sz) {
    void (W30_AfAllocObj::*fn)(void*, u32) = ((W30_AfAllocVtbl*)*(void**)&g_exe_00c9d034)->m_dealloc;
    (((W30_AfAllocObj*)&g_exe_00c9d034)->*fn)(p, sz);
}
struct W30_AfTlsArena {
    u8 m_pad00[8];
    u32 m_limit; // +0x08
    u32 m_cur;   // +0x0c
    u32 m_end;   // +0x10
    u32 m_guard; // +0x14
};
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_limit, 8);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_guard, 0x14);

extern "C" char g_w30_alloc_c9d02c[];

// ---------------------------------------------------------------------------
// Wave 30 systematic twin harvest (verified 100% MATCH shape templates).
// ---------------------------------------------------------------------------
struct PushView_006c04e0 { s32* m_data; int m_size; u32 m_cap; s32* Push(void* alloc, s32* item); };
DECOMP_OFFSET_ASSERT(PushView_006c04e0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushView_006c04e0, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x006c04e0 ?Push@PushView_006c04e0@@QAEPAHPAXPAH@Z size=55
s32* PushView_006c04e0::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

struct PushView_006c0650 { s32* m_data; int m_size; u32 m_cap; s32* Push4(s32* item); };
DECOMP_OFFSET_ASSERT(PushView_006c0650, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushView_006c0650, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x006c0650 ?Push4@PushView_006c0650@@QAEPAHPAH@Z size=55
s32* PushView_006c0650::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x006c0dc0 ?rsqrtA_006c0dc0@@YAMM@Z size=30
// RELOC: 0x5 REL32 _CIsqrt
float __cdecl rsqrtA_006c0dc0(float x) { return 1.0f / sqrt(x); }

extern "C" void __cdecl W30Fwd_006c4990(int,int,int,int,int);
// FUNCTION: SpinTires.exe 0x006c4e80 _FUN_006c4e80@20 size=36
// RELOC: 0x1a REL32 FUN_006c4990
extern "C" void __stdcall FUN_006c4e80(int a, int b, int c, int d, int e) { W30Fwd_006c4990(a,b,c,d,e); }

// FUNCTION: SpinTires.exe 0x006c7330 _FUN_006c7330 size=70
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_006c7330(void* p, u32 n) {
    W30_TlsAlloc2* b = (W30_TlsAlloc2*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 sz = (n * 4 + 0x7f) & 0xffffff80u;
    u32 asz = (sz + 0xf) & 0xfffffff0u;
    if ((int)sz > (int)b->m_limit || (u32)((char*)p + asz) != b->m_cur || b->m_14 == (u32)p) {
        ((exe_q::TlsAllocHelper*)b)->Alloc(p, asz);
        return;
    }
    b->m_cur = (u32)p;
}

struct SReserve_006d58c0 : W30_ResAlloc { u32 F(W30_SResReq* req); };
// FUNCTION: SpinTires.exe 0x006d58c0 ?F@SReserve_006d58c0@@QAEIPAUW30_SResReq@@@Z size=50
u32 SReserve_006d58c0::F(W30_SResReq* req) {
    int bytes = req->m_count * 4;
    u32 ret = Reserve(&bytes);
    req->m_count = bytes / 4;
    return ret;
}

struct SReserve_006d5900 : W30_ResAlloc { u32 F(W30_SResReq* req); };
// FUNCTION: SpinTires.exe 0x006d5900 ?F@SReserve_006d5900@@QAEIPAUW30_SResReq@@@Z size=50
u32 SReserve_006d5900::F(W30_SResReq* req) {
    int bytes = req->m_count * 4;
    u32 ret = Reserve(&bytes);
    req->m_count = bytes / 4;
    return ret;
}

struct SReserve_006d5a20 : W30_ResAlloc { u32 F(W30_SResReq* req); };
// FUNCTION: SpinTires.exe 0x006d5a20 ?F@SReserve_006d5a20@@QAEIPAUW30_SResReq@@@Z size=50
u32 SReserve_006d5a20::F(W30_SResReq* req) {
    int bytes = req->m_count * 4;
    u32 ret = Reserve(&bytes);
    req->m_count = bytes / 4;
    return ret;
}

struct SReserve_006d5ac0 : W30_ResAlloc { u32 F(W30_SResReq* req); };
// FUNCTION: SpinTires.exe 0x006d5ac0 ?F@SReserve_006d5ac0@@QAEIPAUW30_SResReq@@@Z size=50
u32 SReserve_006d5ac0::F(W30_SResReq* req) {
    int bytes = req->m_count * 4;
    u32 ret = Reserve(&bytes);
    req->m_count = bytes / 4;
    return ret;
}

extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
struct GrowVec_006d67d0 { void* m_data; u32 m_size; u32 m_cap; int Grow(void* alloc, int desired); };
// FUNCTION: SpinTires.exe 0x006d67d0 ?Grow@GrowVec_006d67d0@@QAEHPAXH@Z size=49
int GrowVec_006d67d0::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0(alloc, this, next, 4);
    }
    return 0;
}

extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
struct ResizeVec_006d6810 { void* m_data; u32 m_size; u32 m_cap; void ResizeWith(void* alloc, int newSize); };
// FUNCTION: SpinTires.exe 0x006d6810 ?ResizeWith@ResizeVec_006d6810@@QAEXPAXH@Z size=53
void ResizeVec_006d6810::ResizeWith(void* alloc, int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0(alloc, this, next, 4);
    }
    m_size = newSize;
}

extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
struct GrowVec_006d6860 { void* m_data; u32 m_size; u32 m_cap; int Grow(void* alloc, int desired); };
// FUNCTION: SpinTires.exe 0x006d6860 ?Grow@GrowVec_006d6860@@QAEHPAXH@Z size=49
int GrowVec_006d6860::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0(alloc, this, next, 16);
    }
    return 0;
}

extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
struct ResizeVec_006d68a0 { void* m_data; u32 m_size; u32 m_cap; void ResizeWith(void* alloc, int newSize); };
// FUNCTION: SpinTires.exe 0x006d68a0 ?ResizeWith@ResizeVec_006d68a0@@QAEXPAXH@Z size=53
void ResizeVec_006d68a0::ResizeWith(void* alloc, int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0(alloc, this, next, 16);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x006d7280 _FUN_006d7280 size=70
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_006d7280(void* p, u32 n) {
    W30_TlsAlloc2* b = (W30_TlsAlloc2*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 sz = (n * 4 + 0x7f) & 0xffffff80u;
    u32 asz = (sz + 0xf) & 0xfffffff0u;
    if ((int)sz > (int)b->m_limit || (u32)((char*)p + asz) != b->m_cur || b->m_14 == (u32)p) {
        ((exe_q::TlsAllocHelper*)b)->Alloc(p, asz);
        return;
    }
    b->m_cur = (u32)p;
}

// FUNCTION: SpinTires.exe 0x006d7410 _FUN_006d7410 size=70
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_006d7410(void* p, u32 n) {
    W30_TlsAlloc2* b = (W30_TlsAlloc2*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 sz = (n * 4 + 0x7f) & 0xffffff80u;
    u32 asz = (sz + 0xf) & 0xfffffff0u;
    if ((int)sz > (int)b->m_limit || (u32)((char*)p + asz) != b->m_cur || b->m_14 == (u32)p) {
        ((exe_q::TlsAllocHelper*)b)->Alloc(p, asz);
        return;
    }
    b->m_cur = (u32)p;
}

extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
struct GrowVec_006d7570 { void* m_data; u32 m_size; u32 m_cap; int GrowGlobal(int desired); };
// FUNCTION: SpinTires.exe 0x006d7570 ?GrowGlobal@GrowVec_006d7570@@QAEHH@Z size=49
int GrowVec_006d7570::GrowGlobal(int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0((void*)0x00c9d034, this, next, 4);
    }
    return 0;
}

extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
struct ResizeVec_006d75b0 { void* m_data; u32 m_size; u32 m_cap; void Resize(int newSize); };
// FUNCTION: SpinTires.exe 0x006d75b0 ?Resize@ResizeVec_006d75b0@@QAEXH@Z size=53
void ResizeVec_006d75b0::Resize(int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0((void*)0x00c9d034, this, next, 4);
    }
    m_size = newSize;
}

extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
struct GrowVec_006d75f0 { void* m_data; u32 m_size; u32 m_cap; int GrowGlobal(int desired); };
// FUNCTION: SpinTires.exe 0x006d75f0 ?GrowGlobal@GrowVec_006d75f0@@QAEHH@Z size=49
int GrowVec_006d75f0::GrowGlobal(int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0((void*)0x00c9d034, this, next, 16);
    }
    return 0;
}

extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
struct ResizeVec_006d7630 { void* m_data; u32 m_size; u32 m_cap; void Resize(int newSize); };
// FUNCTION: SpinTires.exe 0x006d7630 ?Resize@ResizeVec_006d7630@@QAEXH@Z size=53
void ResizeVec_006d7630::Resize(int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0((void*)0x00c9d034, this, next, 16);
    }
    m_size = newSize;
}

struct W30_Arena105Method { void* Alloc(u32 sz); };
struct Reserve105_006da740 {
    void* m_data;  // +0x00
    u32 m_count;   // +0x04
    u32 m_cap;     // +0x08
    void* m_tail;  // +0x0c
    u32 m_n;       // +0x10
    void* Init(u32 n);
};
DECOMP_OFFSET_ASSERT(Reserve105_006da740, m_tail, 0x0c);
DECOMP_OFFSET_ASSERT(Reserve105_006da740, m_n, 0x10);
// FUNCTION: SpinTires.exe 0x006da740 ?Init@Reserve105_006da740@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 @FUN_005a25a0@4
void* Reserve105_006da740::Init(u32 n) {
    m_data = 0; m_count = 0; m_cap = 0x80000000u; m_n = n;
    void* p = 0;
    if (n != 0) {
        W30_AfTlsArena* a = (W30_AfTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
        u32 sz = (n * 4 + 0x7f) & ~0x7fu;
        u32 cur = a->m_cur;
        u32 next = cur + sz;
        if ((s32)sz <= (s32)a->m_limit && next <= a->m_end) {
            a->m_cur = next;
            p = (void*)cur;
        } else {
            p = ((W30_Arena105Method*)a)->Alloc(sz);
        }
    }
    m_cap = n | 0x80000000u;
    m_data = p;
    m_tail = p;
    return this;
}

struct AfDestruct143_006da7b0 {
    void* m_data;   // +0x00
    u32 m_count;    // +0x04
    u32 m_capacity; // +0x08
    void* m_tail;   // +0x0c
    u32 m_n;        // +0x10
    void Destroy();
};
DECOMP_OFFSET_ASSERT(AfDestruct143_006da7b0, m_n, 0x10);
// FUNCTION: SpinTires.exe 0x006da7b0 ?Destroy@AfDestruct143_006da7b0@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@TlsAllocHelper@exe_q@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_exe_00c9d034
// RELOC: 0x7d DIR32 _g_exe_00c9d034
void AfDestruct143_006da7b0::Destroy() {
    void* p = m_tail;
    if (p == m_data) { m_count = 0; }
    u32 n = m_n;
    W30_AfTlsArena* a = (W30_AfTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 bytes = (n * 4 + 0x7f) & ~0x7fu;
    u32 aligned = (bytes + 0xf) & ~0xfu;
    if ((s32)bytes <= (s32)a->m_limit && (u32)p + aligned == a->m_cur && a->m_guard != (u32)p) {
        a->m_cur = (u32)p;
    } else {
        ((exe_q::TlsAllocHelper*)a)->Alloc(p, aligned);
    }
    m_count = 0;
    u32 cap = m_capacity;
    u32 own = 0x80000000u;
    if (!(cap & own)) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_capacity = own;
    m_data = 0;
}

struct __declspec(align(16)) Aligned_006dbae0 { u32 m_first; u8 m_pad[92]; void ctor(W30_ZeroArg); };
DECOMP_SIZE_ASSERT(Aligned_006dbae0, 96);
// FUNCTION: SpinTires.exe 0x006dbae0 ?make_006dbae0@@YAHXZ size=28
// RELOC: 0x11 REL32 FUN_006c18b0
int make_006dbae0() {
    Aligned_006dbae0 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

struct __declspec(align(16)) Aligned_006dbda0 { u32 m_first; u8 m_pad[44]; void ctor(W30_ZeroArg); };
DECOMP_SIZE_ASSERT(Aligned_006dbda0, 48);
// FUNCTION: SpinTires.exe 0x006dbda0 ?make_006dbda0@@YAHXZ size=28
// RELOC: 0x11 REL32 FUN_006dc7a0
int make_006dbda0() {
    Aligned_006dbda0 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

struct __declspec(align(16)) Aligned_006dbec0 { u32 m_first; u8 m_pad[60]; void ctor(W30_ZeroArg); };
DECOMP_SIZE_ASSERT(Aligned_006dbec0, 64);
// FUNCTION: SpinTires.exe 0x006dbec0 ?make_006dbec0@@YAHXZ size=28
// RELOC: 0x11 REL32 FUN_006dccf0
int make_006dbec0() {
    Aligned_006dbec0 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

struct __declspec(align(16)) Aligned_006dc130 { u32 m_first; u8 m_pad[60]; void ctor(W30_ZeroArg); };
DECOMP_SIZE_ASSERT(Aligned_006dc130, 64);
// FUNCTION: SpinTires.exe 0x006dc130 ?make_006dc130@@YAHXZ size=28
// RELOC: 0x11 REL32 FUN_006dd510
int make_006dc130() {
    Aligned_006dc130 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

struct TailSlot_006dc3f0Vt { u8 m_pad[16]; void (__thiscall* m_slot)(void*, void*, u32); };
struct TailSlot_006dc3f0 { void** m_vt; void Go(void* p, u32 count); };
// FUNCTION: SpinTires.exe 0x006dc3f0 ?Go@TailSlot_006dc3f0@@QAEXPAXI@Z size=21
void TailSlot_006dc3f0::Go(void* p, u32 count) {
    void (__thiscall* fn)(void*, void*, u32) = ((TailSlot_006dc3f0Vt*)*(void**)this)->m_slot;
    fn(this, p, count * 8);
}

struct ScaleFwd_006dc480 { void Forward(s32 a, s32 b); };
// FUNCTION: SpinTires.exe 0x006dc480 ?Forward@ScaleFwd_006dc480@@QAEXHH@Z size=18
void ScaleFwd_006dc480::Forward(s32 a, s32 b) { ((W30_VtFwd*)this)->slot(a, b * 32); }

struct ScaleFwd_006dc4b0 { void Forward(s32 a, s32 b); };
// FUNCTION: SpinTires.exe 0x006dc4b0 ?Forward@ScaleFwd_006dc4b0@@QAEXHH@Z size=18
void ScaleFwd_006dc4b0::Forward(s32 a, s32 b) { ((W30_VtFwd*)this)->slot(a, b * 64); }

struct TaggedBufVec_006dd0b0 { void* m_data; int m_size; u32 m_cap; void ReleaseWithAlloc(void* alloc); };
// FUNCTION: SpinTires.exe 0x006dd0b0 ?ReleaseWithAlloc@TaggedBufVec_006dd0b0@@QAEXPAX@Z size=60
void TaggedBufVec_006dd0b0::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtblThis* vt = *(W30_DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 8);
    }
    m_data = 0; m_cap = 0x80000000u;
}

extern "C" void __fastcall W30Tail_006ddd50(void*);
// FUNCTION: SpinTires.exe 0x006ddc80 ?call_006ddc80@@YAXPAX@Z size=9
// RELOC: 0x5 REL32 FUN_006ddd50
void __cdecl call_006ddc80(void* p) { W30Tail_006ddd50(p); }

struct __declspec(align(16)) Aligned_006ddf50 { u32 m_first; u8 m_pad[44]; void ctor(W30_ZeroArg); };
DECOMP_SIZE_ASSERT(Aligned_006ddf50, 48);
// FUNCTION: SpinTires.exe 0x006ddf50 ?make_006ddf50@@YAHXZ size=28
// RELOC: 0x11 REL32 @W_6ddf70@12
int make_006ddf50() {
    Aligned_006ddf50 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

struct __declspec(align(16)) Aligned_006de160 { u32 m_first; u8 m_pad[236]; void ctor(W30_ZeroArg); };
DECOMP_SIZE_ASSERT(Aligned_006de160, 240);
// FUNCTION: SpinTires.exe 0x006de160 ?make_006de160@@YAHXZ size=31
// RELOC: 0x14 REL32 FUN_006e2560
int make_006de160() {
    Aligned_006de160 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

struct __declspec(align(16)) Aligned_006de240 { u32 m_first; u8 m_pad[44]; void ctor(W30_ZeroArg); };
DECOMP_SIZE_ASSERT(Aligned_006de240, 48);
// FUNCTION: SpinTires.exe 0x006de240 ?make_006de240@@YAHXZ size=28
// RELOC: 0x11 REL32 ?Set@VtblSet1A@exe_y@@QAEPAU12@H@Z
int make_006de240() {
    Aligned_006de240 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

extern "C" void __fastcall W30Tail_006e1bd0(void*);
// FUNCTION: SpinTires.exe 0x006de2f0 ?call_006de2f0@@YAXPAX@Z size=9
// RELOC: 0x5 REL32 ?ClearAndReleaseGlobal@RefVec14@exe_x@@QAEXXZ
void __cdecl call_006de2f0(void* p) { W30Tail_006e1bd0(p); }

struct __declspec(align(16)) Aligned_006de520 { u32 m_first; u8 m_pad[44]; void ctor(W30_ZeroArg); };
DECOMP_SIZE_ASSERT(Aligned_006de520, 48);
// FUNCTION: SpinTires.exe 0x006de520 ?make_006de520@@YAHXZ size=28
// RELOC: 0x11 REL32 @W_6de7b0@12
int make_006de520() {
    Aligned_006de520 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

struct __declspec(align(16)) Aligned_006de570 { u32 m_first; u8 m_pad[60]; void ctor(W30_ZeroArg); };
DECOMP_SIZE_ASSERT(Aligned_006de570, 64);
// FUNCTION: SpinTires.exe 0x006de570 ?make_006de570@@YAHXZ size=28
// RELOC: 0x11 REL32 @W_6de810@12
int make_006de570() {
    Aligned_006de570 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

// FUNCTION: SpinTires.exe 0x006dea80 @FUN_006dea80@12 size=15
extern "C" char* __fastcall FUN_006dea80(char* self, int pad, char* out) { *out = self[0x8c]; return out; }

struct __declspec(align(16)) Aligned_006dec40 { u32 m_first; u8 m_pad[92]; void ctor(W30_ZeroArg); };
DECOMP_SIZE_ASSERT(Aligned_006dec40, 96);
// FUNCTION: SpinTires.exe 0x006dec40 ?make_006dec40@@YAHXZ size=28
// RELOC: 0x11 REL32 FUN_007102e0
int make_006dec40() {
    Aligned_006dec40 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

struct __declspec(align(16)) Aligned_006deca0 { u32 m_first; u8 m_pad[76]; void ctor(W30_ZeroArg); };
DECOMP_SIZE_ASSERT(Aligned_006deca0, 80);
// FUNCTION: SpinTires.exe 0x006deca0 ?make_006deca0@@YAHXZ size=28
// RELOC: 0x11 REL32 ?Set@VtblSet1C@exe_y@@QAEPAU12@H@Z
int make_006deca0() {
    Aligned_006deca0 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

struct __declspec(align(16)) Aligned_006df0b0 { u32 m_first; u8 m_pad[76]; void ctor(W30_ZeroArg); };
DECOMP_SIZE_ASSERT(Aligned_006df0b0, 80);
// FUNCTION: SpinTires.exe 0x006df0b0 ?make_006df0b0@@YAHXZ size=28
// RELOC: 0x11 REL32 @W_6df210@12
int make_006df0b0() {
    Aligned_006df0b0 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

struct TailSlot_006df100Vt { u8 m_pad[16]; void (__thiscall* m_slot)(void*, void*, u32); };
struct TailSlot_006df100 { void** m_vt; void Go(void* p, u32 count); };
// FUNCTION: SpinTires.exe 0x006df100 ?Go@TailSlot_006df100@@QAEXPAXI@Z size=18
void TailSlot_006df100::Go(void* p, u32 count) {
    void (__thiscall* fn)(void*, void*, u32) = ((TailSlot_006df100Vt*)*(void**)this)->m_slot;
    fn(this, p, count * 16);
}

// === WAVE 30 END ===

// === WAVE 31 HARVEST BEGIN ===
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" unsigned long g_W31_TlsIdx_cba834; // 0x00cba834
extern "C" char g_W31_Alloc_c9d034[];          // 0x00c9d034
extern "C" float g_W31_Float_c56dc8;           // 0x00c56dc8
extern "C" void* g_W31_Vtbl_bf664c;
extern "C" void* g_W31_Vtbl_bf662c;
extern "C" void* g_W31_Vtbl_bf65d4;

// 0x006c51f0: TLS heap shrink twin of exe_ad::FUN_007b4900.
struct W31_TlsHeapW {
    u8 m_pad00[8]; s32 m_limit; u32 m_bump; u32 m_end; u32 m_last;
    void Shrink(void* p, u32 size);
};
DECOMP_OFFSET_ASSERT(W31_TlsHeapW, m_limit, 8);
DECOMP_OFFSET_ASSERT(W31_TlsHeapW, m_bump, 0x0c);
DECOMP_OFFSET_ASSERT(W31_TlsHeapW, m_end, 0x10);
DECOMP_OFFSET_ASSERT(W31_TlsHeapW, m_last, 0x14);

// 0x006c53b0: const deleting dtor twin of exe_y::ConstDelDtor<2>.
struct W31_TlsObjConst {
    virtual void m_00(); virtual void m_04();
    virtual void m_08(void* ptr, u32 tag);
};
struct W31_TlsBlockY { u8 m_pad00[0x2c]; W31_TlsObjConst* m_obj; };
DECOMP_OFFSET_ASSERT(W31_TlsBlockY, m_obj, 0x2c);
struct W31_ConstDelDtor { void* m_vtbl; W31_ConstDelDtor* Delete(unsigned flags); };

// 0x006c5e30 / 0x006c9160 and 0x006c5e70 / 0x006c91a0: payload forwarders.
struct W31_PayloadByte { void* m_vtbl; u8 m_flag; int m_value; };
DECOMP_OFFSET_ASSERT(W31_PayloadByte, m_flag, 0x04);
DECOMP_OFFSET_ASSERT(W31_PayloadByte, m_value, 0x08);
struct W31_PayloadFloat { void* m_vtbl; float m_value; int m_extra; };
DECOMP_OFFSET_ASSERT(W31_PayloadFloat, m_value, 0x04);
extern "C" void __cdecl W31_Callee52_006c3f10(int, int, int, W31_PayloadByte*);
extern "C" void __cdecl W31_Callee52_006c8940(int, int, int, W31_PayloadByte*);
extern "C" void __cdecl W31_Callee57_006c4320(int, int, int, W31_PayloadFloat*);
extern "C" void __cdecl W31_Callee57_006c8540(int, int, int, W31_PayloadFloat*);

// 0x006c7da0: TLS region growth twin of exe_ac::FUN_00797b20.
struct W31_AcTlsRegion27 {
    u8 m_pad00[8]; s32 m_08; u32 m_0c; u8 m_pad10[4]; u32 m_14;
    void Grow2(u32 first, u32 aligned);
};
DECOMP_OFFSET_ASSERT(W31_AcTlsRegion27, m_08, 0x08);
DECOMP_OFFSET_ASSERT(W31_AcTlsRegion27, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(W31_AcTlsRegion27, m_14, 0x14);

// 0x006d5990: vtable slot +0x0c dispatcher twin of w30g::WrapEC06W.
struct W31_CallBaseW {
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual s32 V3(s32* p);
};
template <int Tag> struct W31_WrapEC06W {
    void* m_vt;
    s32 Run(s32* io) {
        s32 v = *io * 16;
        s32 r = ((W31_CallBaseW*)this)->V3(&v);
        *io = v / 16;
        return r;
    }
};

// 0x006d6930: GrowT<16,4>::GrowCtx twin of exe_aw.
template <int ElemSize, int Tag> struct W31_GrowT {
    u8* m_data; int m_size; int m_capacity;
    u8* GrowCtx(int* ctx, int n) {
        int old = m_size;
        int want = old + n;
        if ((m_capacity & 0x3fffffff) < want) {
            int cap = (m_capacity & 0x3fffffff) * 2;
            if (want >= cap) cap = want;
            FUN_005973d0(ctx, this, cap, ElemSize);
        }
        u8* base = m_data;
        m_size += n;
        return base + old * ElemSize;
    }
};

// 0x006d6c60 / 0x006d6d50 / 0x006d7090: exact reserve twins.
template <int Elem, int Tag> struct W31_ReserveExact {
    u8* m_first; int m_count; u32 m_cap;
    int F(void* alloc, int count) {
        int cap = (int)(m_cap & 0x3fffffffu);
        if (cap < count) return FUN_005973d0(alloc, this, count, Elem);
        return 0;
    }
};

// 0x006d76a0: ReserveAddImpl twin of exe_p.
template <typename T>
__forceinline T* W31_ReserveAddImpl(T** data, u32* count, u32* cap, void* alloc, int elem_size, int n) {
    u32 c = *count;
    int need = (int)c + n;
    int capacity = (int)(*cap & 0x3fffffffu);
    if (capacity < need) {
        int want = capacity + capacity;
        if (need >= want) want = need;
        FUN_005973d0(alloc, data, want, elem_size);
    }
    *count += n;
    return *data + c;
}
struct W31_Elem16W { u8 m_a[0x10]; };
struct W31_ReserveAdd16A { W31_Elem16W* m_data; u32 m_count; u32 m_capacity; W31_Elem16W* Add(int n); };

// 0x006d7750: GrowObj twin of exe_ah.
struct W31_GrowObjW { u8 m_pad[8]; u32 m8; int Grow(int n); };
DECOMP_OFFSET_ASSERT(W31_GrowObjW, m8, 8);

// 0x006d7780: Push2Alloc<8,?> twin of exe_r.
template <int ELEM, int TAG> struct W31_Push2Alloc {
    u32* m_first; u32 m_count; u32 m_cap;
    void Push(void* alloc, const u32* src);
};
template <int ELEM, int TAG> void W31_Push2Alloc<ELEM, TAG>::Push(void* alloc, const u32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) FUN_00597460(alloc, this, ELEM);
    u32* dst = m_first + m_count * (ELEM / 4);
    if (dst != 0) { dst[0] = src[0]; dst[1] = src[1]; }
    ++m_count;
}

// 0x006d87d0: PushBackCopy twin of exe_p.
struct W31_Elem8W { u32 m0; u32 m4; };
template <typename T>
__forceinline void W31_PushBackCopy(T** data, u32* count, u32* cap, void* alloc, int elem_size, const T* src, bool check) {
    if (*count == (*cap & 0x3fffffffu)) FUN_00597460(alloc, data, elem_size);
    void* p = (void*)(*data + *count);
    if (!check || p) {
        *reinterpret_cast<T*>(p) = *src;
    }
    ++*count;
}
struct W31_PushCopy8 { W31_Elem8W* m_data; u32 m_count; u32 m_capacity; void Push(const W31_Elem8W* src); };

// 0x006dde50 / 0x006de350: TlsObjC twin of exe_ab.
struct W31_ExeABAllocVtbl { u8 m_pad[4]; void* (__stdcall* m_alloc)(u32); void (__stdcall* m_free)(void*, u32); };
DECOMP_OFFSET_ASSERT(W31_ExeABAllocVtbl, m_free, 8);
struct W31_ExeABAllocCtx { W31_ExeABAllocVtbl* m_vtbl; };
struct W31_ExeABTls { u8 m_pad[0x2c]; W31_ExeABAllocCtx* m_alloc; };
DECOMP_OFFSET_ASSERT(W31_ExeABTls, m_alloc, 0x2c);
inline W31_ExeABAllocVtbl* W31_ExeABAlloc() {
    W31_ExeABTls* tls = (W31_ExeABTls*)TlsGetValue(g_W31_TlsIdx_cba834);
    return tls->m_alloc->m_vtbl;
}
template <int Size> inline void W31_TlsFree(void* p) { W31_ExeABAlloc()->m_free(p, Size); }
struct W31_TlsObjC {
    void call_6ddd50();
    void call_6e1bd0();
    W31_TlsObjC* method_6dde50(bool b);
    W31_TlsObjC* method_6de350(bool b);
};

// FUNCTION: SpinTires.exe 0x006c51f0 _W31_FUN_006c51f0 size=69
// RELOC: 0x1 DIR32 _g_W31_TlsIdx_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x40 REL32 ?Shrink@W31_TlsHeapW@@QAEXPAXI@Z
extern "C" void __cdecl W31_FUN_006c51f0(void* p, int count) {
    W31_TlsHeapW* h = (W31_TlsHeapW*)TlsGetValue(g_W31_TlsIdx_cba834);
    u32 n = (count * 16 + 0x7f) & ~0x7f;
    u32 a = (n + 0xf) & ~0xf;
    if ((s32)n > h->m_limit || (u32)p + a != h->m_bump || h->m_last == (u32)p) {
        h->Shrink(p, a);
        return;
    }
    h->m_bump = (u32)p;
}

// FUNCTION: SpinTires.exe 0x006c53b0 ?Delete@W31_ConstDelDtor@@QAEPAU1@I@Z size=47
// RELOC: 0xa DIR32 _g_W31_Vtbl_bf65d4
// RELOC: 0x11 DIR32 _g_W31_TlsIdx_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
W31_ConstDelDtor* W31_ConstDelDtor::Delete(unsigned flags) {
    bool doFree = (flags & 1) != 0;
    m_vtbl = &g_W31_Vtbl_bf65d4;
    if (doFree) {
        W31_TlsBlockY* blk = (W31_TlsBlockY*)TlsGetValue(g_W31_TlsIdx_cba834);
        ((W31_TlsObjConst*)blk->m_obj)->m_08(this, 0x30);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x006c5e30 _W31_Y006c5e30 size=52
// RELOC: 0x27 DIR32 _g_W31_Vtbl_bf664c
// RELOC: 0x2c REL32 _W31_Callee52_006c3f10
extern "C" void __cdecl W31_Y006c5e30(int a, int b, int c, int d) {
    W31_PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_W31_Vtbl_bf664c;
    W31_Callee52_006c3f10(b, a, c, &loc);
}
// FUNCTION: SpinTires.exe 0x006c9160 _W31_Y006c9160 size=52
// RELOC: 0x27 DIR32 _g_W31_Vtbl_bf664c
// RELOC: 0x2c REL32 _W31_Callee52_006c8940
extern "C" void __cdecl W31_Y006c9160(int a, int b, int c, int d) {
    W31_PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_W31_Vtbl_bf664c;
    W31_Callee52_006c8940(b, a, c, &loc);
}
// FUNCTION: SpinTires.exe 0x006c5e70 _W31_Y006c5e70 size=57
// RELOC: 0x9 DIR32 _g_W31_Float_c56dc8
// RELOC: 0x2c DIR32 _g_W31_Vtbl_bf662c
// RELOC: 0x31 REL32 _W31_Callee57_006c4320
extern "C" void __cdecl W31_Y006c5e70(int a, int b, int c, int d) {
    W31_PayloadFloat loc = { &g_W31_Vtbl_bf662c, g_W31_Float_c56dc8, d };
    W31_Callee57_006c4320(b, a, c, &loc);
}
// FUNCTION: SpinTires.exe 0x006c91a0 _W31_Y006c91a0 size=57
// RELOC: 0x9 DIR32 _g_W31_Float_c56dc8
// RELOC: 0x2c DIR32 _g_W31_Vtbl_bf662c
// RELOC: 0x31 REL32 _W31_Callee57_006c8540
extern "C" void __cdecl W31_Y006c91a0(int a, int b, int c, int d) {
    W31_PayloadFloat loc = { &g_W31_Vtbl_bf662c, g_W31_Float_c56dc8, d };
    W31_Callee57_006c8540(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x006c7da0 _W31_FUN_006c7da0 size=70
// RELOC: 0x1 DIR32 _g_W31_TlsIdx_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x41 REL32 ?Grow2@W31_AcTlsRegion27@@QAEXII@Z
extern "C" void __cdecl W31_FUN_006c7da0(u32 a, u32 b) {
    W31_AcTlsRegion27* t = (W31_AcTlsRegion27*)TlsGetValue(g_W31_TlsIdx_cba834);
    u32 delta = (b * 8 + 0x7f) & ~0x7fu;
    u32 aligned = (delta + 0xf) & ~0xfu;
    if ((s32)delta > t->m_08 || aligned + a != t->m_0c || t->m_14 == a) {
        t->Grow2(a, aligned);
    } else {
        t->m_0c = a;
    }
}

// FUNCTION: SpinTires.exe 0x006d5990 ?Run@?$W31_WrapEC06W@$00@@QAEHPAH@Z size=49
template struct W31_WrapEC06W<1>;

// FUNCTION: SpinTires.exe 0x006d6930 ?GrowCtx@?$W31_GrowT@$0BA@$03@@QAEPAEPAHH@Z size=68
// RELOC: 0x2d REL32 _FUN_005973d0
template u8* W31_GrowT<16, 4>::GrowCtx(int*, int);

// FUNCTION: SpinTires.exe 0x006d6c60 ?F@?$W31_ReserveExact@$0CA@$00@@QAEHPAXH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
template int W31_ReserveExact<32, 1>::F(void*, int);
// FUNCTION: SpinTires.exe 0x006d6d50 ?F@?$W31_ReserveExact@$03$00@@QAEHPAXH@Z size=42
// RELOC: 0x1b REL32 FUN_005973d0
template int W31_ReserveExact<4, 1>::F(void*, int);
// FUNCTION: SpinTires.exe 0x006d7090 ?F@?$W31_ReserveExact@$03$01@@QAEHPAXH@Z size=42
// RELOC: 0x1b REL32 FUN_005973d0
template int W31_ReserveExact<4, 2>::F(void*, int);

// FUNCTION: SpinTires.exe 0x006d76a0 ?Add@W31_ReserveAdd16A@@QAEPAUW31_Elem16W@@H@Z size=68
// RELOC: 0x28 DIR32 _g_W31_Alloc_c9d034
// RELOC: 0x2d REL32 _FUN_005973d0
W31_Elem16W* W31_ReserveAdd16A::Add(int n) {
    return W31_ReserveAddImpl(&m_data, &m_count, &m_capacity, &g_W31_Alloc_c9d034, 0x10, n);
}

// FUNCTION: SpinTires.exe 0x006d7750 ?Grow@W31_GrowObjW@@QAEHH@Z size=42
// RELOC: 0x16 DIR32 _g_W31_Alloc_c9d034
// RELOC: 0x1b REL32 _FUN_005973d0
int W31_GrowObjW::Grow(int n) {
    if ((int)(m8 & 0x3fffffff) < n) {
        return FUN_005973d0(&g_W31_Alloc_c9d034, this, n, 0x20);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x006d7780 ?Push@?$W31_Push2Alloc@$07$00@@QAEXPAXPBI@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
template void W31_Push2Alloc<8, 1>::Push(void*, const u32*);

// FUNCTION: SpinTires.exe 0x006d87d0 ?Push@W31_PushCopy8@@QAEXPBUW31_Elem8W@@@Z size=65
// RELOC: 0x14 DIR32 _g_W31_Alloc_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
void W31_PushCopy8::Push(const W31_Elem8W* src) {
    W31_PushBackCopy(&m_data, &m_count, &m_capacity, &g_W31_Alloc_c9d034, 8, src, true);
}

// FUNCTION: SpinTires.exe 0x006dde50 ?method_6dde50@W31_TlsObjC@@QAEPAU1@_N@Z size=50
// RELOC: 0x4 REL32 ?call_6ddd50@W31_TlsObjC@@QAEXXZ
// RELOC: 0x14 DIR32 _g_W31_TlsIdx_cba834
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
W31_TlsObjC* W31_TlsObjC::method_6dde50(bool b) {
    call_6ddd50();
    if ((b & 1) && this) W31_TlsFree<0x50>(this);
    return this;
}
// FUNCTION: SpinTires.exe 0x006de350 ?method_6de350@W31_TlsObjC@@QAEPAU1@_N@Z size=50
// RELOC: 0x4 REL32 ?call_6e1bd0@W31_TlsObjC@@QAEXXZ
// RELOC: 0x14 DIR32 _g_W31_TlsIdx_cba834
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
W31_TlsObjC* W31_TlsObjC::method_6de350(bool b) {
    call_6e1bd0();
    if ((b & 1) && this) W31_TlsFree<0x40>(this);
    return this;
}
// === WAVE 31 HARVEST END ===

// ===========================================================================
// Wave 37: Havok hkpSymmetricAgentLinearCast / hkpSymmetricAgent templates
//   - staticLinearCast (252 B, __cdecl): 0x006c5eb0, 0x006c91e0
//   - linearCast       (225 B, __thiscall): 0x006c63d0, 0x006c9450
//   - processCollision (357 B, __thiscall): 0x006c6130
// ===========================================================================
extern "C" {
void __cdecl FUN_006c4990(const void*, const void*, const hk_sym::HkLinearCastInput*, hk_sym::HkFlipCastCollector*, hk_sym::HkFlipCastCollector*);
void __cdecl FUN_006c7f50(const void*, const void*, const hk_sym::HkLinearCastInput*, hk_sym::HkFlipCastCollector*, hk_sym::HkFlipCastCollector*);
}

namespace exe_w_hk {

struct Inner_6c4e80 {
    void __thiscall innerLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, hk_sym::HkFlipCastCollector*, hk_sym::HkFlipCastCollector*);
};
struct Inner_6c8d90 {
    void __thiscall innerLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, hk_sym::HkFlipCastCollector*, hk_sym::HkFlipCastCollector*);
};
struct Inner_6c5850 {
    void __thiscall innerProcessCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*);
};

} // namespace exe_w_hk

// FUNCTION: SpinTires.exe 0x006c5eb0 ??$SymmetricStaticLinearCast@$1?FUN_006c4990@@YAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@3@2@Z@hk_sym@@YAXPBX0PBUHkLinearCastInput@0@PAX2@Z size=252
// RELOC: 0x50 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x7f DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xcb REL32 _FUN_006c4990
// RELOC: 0xef REL32 _FUN_006c4990
template void __cdecl hk_sym::SymmetricStaticLinearCast<FUN_006c4990>(
    const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x006c91e0 ??$SymmetricStaticLinearCast@$1?FUN_006c7f50@@YAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@3@2@Z@hk_sym@@YAXPBX0PBUHkLinearCastInput@0@PAX2@Z size=252
// RELOC: 0x50 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x7f DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xcb REL32 _FUN_006c7f50
// RELOC: 0xef REL32 _FUN_006c7f50
template void __cdecl hk_sym::SymmetricStaticLinearCast<FUN_006c7f50>(
    const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x006c63d0 ?linearCast@?$HkSymmetricAgent@UInner_6c4e80@exe_w_hk@@@hk_sym@@QAEXPBX0PBUHkLinearCastInput@2@PAX2@Z size=225
// RELOC: 0x52 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x81 DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xd5 REL32 ?innerLinearCast@Inner_6c4e80@exe_w_hk@@QAEXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_w_hk::Inner_6c4e80>::linearCast(
    const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x006c9450 ?linearCast@?$HkSymmetricAgent@UInner_6c8d90@exe_w_hk@@@hk_sym@@QAEXPBX0PBUHkLinearCastInput@2@PAX2@Z size=225
// RELOC: 0x52 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x81 DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xd5 REL32 ?innerLinearCast@Inner_6c8d90@exe_w_hk@@QAEXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_w_hk::Inner_6c8d90>::linearCast(
    const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x006c6130 ?processCollision@?$HkSymmetricAgent@UInner_6c5850@exe_w_hk@@@hk_sym@@QAEXPBX00PAUHkProcessOutput@2@@Z size=357
// RELOC: 0x28 REL32 ?innerProcessCollision@Inner_6c5850@exe_w_hk@@QAEXPBX00PAUHkProcessOutput@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_w_hk::Inner_6c5850>::processCollision(
    const void*, const void*, const void*, hk_sym::HkProcessOutput*);

// ===========================================================================
// Wave 37b: Havok hkpSymmetricAgent ctor (42B x 2), getPenetrations (54B x 2),
//           getClosestPoints (59B x 2), and owned-buffer dtors (73B x 3, 113B x 3)
// ===========================================================================
extern "C" {
extern void* g_HkVtbl_bf673c;
extern void* g_HkVtbl_bf6774;
}

namespace exe_w_hk {

struct Ctor_6c6000 {
    void* __thiscall innerCtor(const void*, const void*, const void*, void*);
    static void* vtable() { return &g_HkVtbl_bf673c; }
};
struct Ctor_6c63a0 {
    void* __thiscall innerCtor(const void*, const void*, const void*, void*);
    static void* vtable() { return &g_HkVtbl_bf6774; }
};
struct Pen_6c6320 {
    void __thiscall innerGetPenetrations(const void*, const void*, const void*, hk_sym::HkFlipBodyCollector*);
};
struct Pen_6c93d0 {
    void __thiscall innerGetPenetrations(const void*, const void*, const void*, hk_sym::HkFlipBodyCollector*);
};
struct Cp_6c6360 {
    void __thiscall innerGetClosestPoints(const void*, const void*, const void*, hk_sym::HkFlipPointCollector*);
};
struct Cp_6c9410 {
    void __thiscall innerGetClosestPoints(const void*, const void*, const void*, hk_sym::HkFlipPointCollector*);
};

} // namespace exe_w_hk

// FUNCTION: SpinTires.exe 0x006c6000 ?construct@?$HkSymmetricAgent@UCtor_6c6000@exe_w_hk@@@hk_sym@@QAEPAU12@PBX00PAX@Z size=42
// RELOC: 0x1a REL32 ?innerCtor@Ctor_6c6000@exe_w_hk@@QAEPAXPBX00PAX@Z
// RELOC: 0x20 DIR32 _g_HkVtbl_bf673c
template hk_sym::HkSymmetricAgent<exe_w_hk::Ctor_6c6000>* hk_sym::HkSymmetricAgent<exe_w_hk::Ctor_6c6000>::construct(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x006c63a0 ?construct@?$HkSymmetricAgent@UCtor_6c63a0@exe_w_hk@@@hk_sym@@QAEPAU12@PBX00PAX@Z size=42
// RELOC: 0x1a REL32 ?innerCtor@Ctor_6c63a0@exe_w_hk@@QAEPAXPBX00PAX@Z
// RELOC: 0x20 DIR32 _g_HkVtbl_bf6774
template hk_sym::HkSymmetricAgent<exe_w_hk::Ctor_6c63a0>* hk_sym::HkSymmetricAgent<exe_w_hk::Ctor_6c63a0>::construct(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x006c6320 ?getPenetrations@?$HkSymmetricAgent@UPen_6c6320@exe_w_hk@@@hk_sym@@QAEXPBX00PAX@Z size=54
// RELOC: 0x27 DIR32 _g_HkFlipBodyCollectorVtbl_bf664c
// RELOC: 0x2c REL32 ?innerGetPenetrations@Pen_6c6320@exe_w_hk@@QAEXPBX00PAUHkFlipBodyCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_w_hk::Pen_6c6320>::getPenetrations(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x006c93d0 ?getPenetrations@?$HkSymmetricAgent@UPen_6c93d0@exe_w_hk@@@hk_sym@@QAEXPBX00PAX@Z size=54
// RELOC: 0x27 DIR32 _g_HkFlipBodyCollectorVtbl_bf664c
// RELOC: 0x2c REL32 ?innerGetPenetrations@Pen_6c93d0@exe_w_hk@@QAEXPBX00PAUHkFlipBodyCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_w_hk::Pen_6c93d0>::getPenetrations(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x006c6360 ?getClosestPoints@?$HkSymmetricAgent@UCp_6c6360@exe_w_hk@@@hk_sym@@QAEXPBX00PAX@Z size=59
// RELOC: 0x09 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x2c DIR32 _g_HkFlipPointCollectorVtbl_bf662c
// RELOC: 0x31 REL32 ?innerGetClosestPoints@Cp_6c6360@exe_w_hk@@QAEXPBX00PAUHkFlipPointCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_w_hk::Cp_6c6360>::getClosestPoints(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x006c9410 ?getClosestPoints@?$HkSymmetricAgent@UCp_6c9410@exe_w_hk@@@hk_sym@@QAEXPBX00PAX@Z size=59
// RELOC: 0x09 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x2c DIR32 _g_HkFlipPointCollectorVtbl_bf662c
// RELOC: 0x31 REL32 ?innerGetClosestPoints@Cp_6c9410@exe_w_hk@@QAEXPBX00PAUHkFlipPointCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_w_hk::Cp_6c9410>::getClosestPoints(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x006c56e0 ?destroy@?$HkOwnedBufObj@$00@hk_sym@@QAEXXZ size=73
// RELOC: 0x05 DIR32 _g_HkCollVtbl_bf665c
// RELOC: 0x19 DIR32 _g_HkAlloc_c9d034
// RELOC: 0x2d DIR32 _g_HkAlloc_c9d034
// RELOC: 0x43 DIR32 _g_HkBaseVtbl_bece58
template void hk_sym::HkOwnedBufObj<1>::destroy();

// FUNCTION: SpinTires.exe 0x006c5fb0 ?destroy@?$HkOwnedBufObj@$01@hk_sym@@QAEXXZ size=73
// RELOC: 0x05 DIR32 _g_HkCollVtbl_bf665c
// RELOC: 0x19 DIR32 _g_HkAlloc_c9d034
// RELOC: 0x2d DIR32 _g_HkAlloc_c9d034
// RELOC: 0x43 DIR32 _g_HkBaseVtbl_bece58
template void hk_sym::HkOwnedBufObj<2>::destroy();

// FUNCTION: SpinTires.exe 0x006c64c0 ?destroy@?$HkOwnedBufObj@$02@hk_sym@@QAEXXZ size=73
// RELOC: 0x05 DIR32 _g_HkCollVtbl_bf665c
// RELOC: 0x19 DIR32 _g_HkAlloc_c9d034
// RELOC: 0x2d DIR32 _g_HkAlloc_c9d034
// RELOC: 0x43 DIR32 _g_HkBaseVtbl_bece58
template void hk_sym::HkOwnedBufObj<3>::destroy();

// FUNCTION: SpinTires.exe 0x006c57d0 ?deletingDestroy@?$HkOwnedBufObj@$00@hk_sym@@QAEPAU12@I@Z size=113
// RELOC: 0x05 DIR32 _g_HkCollVtbl_bf665c
// RELOC: 0x19 DIR32 _g_HkAlloc_c9d034
// RELOC: 0x2d DIR32 _g_HkAlloc_c9d034
// RELOC: 0x48 DIR32 _g_HkBaseVtbl_bece58
// RELOC: 0x50 DIR32 _g_HkTlsIdx_cba834
// RELOC: 0x57 DIR32 __imp__TlsGetValue@4
template hk_sym::HkOwnedBufObj<1>* hk_sym::HkOwnedBufObj<1>::deletingDestroy(hk_sym::u32);

// FUNCTION: SpinTires.exe 0x006c62a0 ?deletingDestroy@?$HkOwnedBufObj@$01@hk_sym@@QAEPAU12@I@Z size=113
// RELOC: 0x05 DIR32 _g_HkCollVtbl_bf665c
// RELOC: 0x19 DIR32 _g_HkAlloc_c9d034
// RELOC: 0x2d DIR32 _g_HkAlloc_c9d034
// RELOC: 0x48 DIR32 _g_HkBaseVtbl_bece58
// RELOC: 0x50 DIR32 _g_HkTlsIdx_cba834
// RELOC: 0x57 DIR32 __imp__TlsGetValue@4
template hk_sym::HkOwnedBufObj<2>* hk_sym::HkOwnedBufObj<2>::deletingDestroy(hk_sym::u32);

// FUNCTION: SpinTires.exe 0x006c6510 ?deletingDestroy@?$HkOwnedBufObj@$02@hk_sym@@QAEPAU12@I@Z size=113
// RELOC: 0x05 DIR32 _g_HkCollVtbl_bf665c
// RELOC: 0x19 DIR32 _g_HkAlloc_c9d034
// RELOC: 0x2d DIR32 _g_HkAlloc_c9d034
// RELOC: 0x48 DIR32 _g_HkBaseVtbl_bece58
// RELOC: 0x50 DIR32 _g_HkTlsIdx_cba834
// RELOC: 0x57 DIR32 __imp__TlsGetValue@4
template hk_sym::HkOwnedBufObj<3>* hk_sym::HkOwnedBufObj<3>::deletingDestroy(hk_sym::u32);

// ---------------------------------------------------------------------------
// Wave 39 mid-band twins of TLS heap shrink / vtable install / TLS dispatch.
// ---------------------------------------------------------------------------
template <int Shift>
__forceinline void __cdecl W31_TlsShrink(void* p, int count) {
    W31_TlsHeapW* h = (W31_TlsHeapW*)TlsGetValue(g_W31_TlsIdx_cba834);
    u32 n = (count * (1 << Shift) + 0x7f) & ~0x7fu;
    u32 a = (n + 0xf) & ~0xfu;
    if ((s32)n > h->m_limit || (u32)p + a != h->m_bump || h->m_last == (u32)p) {
        h->Shrink(p, a);
        return;
    }
    h->m_bump = (u32)p;
}

// FUNCTION: SpinTires.exe 0x0064d190 _FUN_0064d190 size=69
// RELOC: 0x01 DIR32 _g_W31_TlsIdx_cba834
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
// RELOC: 0x40 REL32 ?Shrink@W31_TlsHeapW@@QAEXPAXI@Z
extern "C" void __cdecl FUN_0064d190(void* p, int count) { W31_TlsShrink<6>(p, count); }

// FUNCTION: SpinTires.exe 0x006623e0 _FUN_006623e0 size=69
// RELOC: 0x01 DIR32 _g_W31_TlsIdx_cba834
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
// RELOC: 0x40 REL32 ?Shrink@W38_TlsHeap@@QAEXPAXI@Z
extern "C" void __cdecl FUN_006623e0(void* p, int count) { W38_TlsShrink<5>(p, count); }

// FUNCTION: SpinTires.exe 0x006fce60 _W_6fce60 size=81
// RELOC: 0x8 DIR32 _g_W_6fce30
// RELOC: 0xf DIR32 _g_W_6fcac0
// RELOC: 0x1c DIR32 _g_W_6fcc00
// RELOC: 0x23 DIR32 _g_W_6fc9a0
// RELOC: 0x33 DIR32 _g_W_6fc940
// RELOC: 0x3a DIR32 _g_W_6fc8e0
// RELOC: 0x41 DIR32 _g_W_6fc900
// RELOC: 0x48 DIR32 _g_W_6fc8c0
extern "C" int g_W_6fcac0;
extern "C" int g_W_6fcc00;
extern "C" int g_W_6fc9a0;
extern "C" void __cdecl W_6fce60(void* obj) {
    *reinterpret_cast<void**>(obj) = &g_W_6fce30;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x28) = &g_W_6fcac0;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x24) = 0;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x08) = 0;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x2c) = &g_W_6fcc00;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x30) = &g_W_6fc9a0;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x0c) = 0;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x10) = 0;
    *reinterpret_cast<int*>(static_cast<char*>(obj) + 0x14) = 0;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x18) = &g_W_6fc940;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x1c) = &g_W_6fc8e0;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x20) = &g_W_6fc900;
    *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x04) = &g_W_6fc8c0;
    *reinterpret_cast<u8*>(static_cast<char*>(obj) + 0x34) = 1;
}

// FUNCTION: SpinTires.exe 0x006fc830 _W_6fc830 size=30
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
struct W6fc830Obj {
    void* m_vt;
    void __thiscall Call(u32 arg);
};
extern "C" void __cdecl W_6fc830(W6fc830Obj* obj, u32 n) {
    (void)TlsGetValue(g_W_cba834);
    n = 0x200;
    typedef void (__thiscall *Fn)(W6fc830Obj*, u32);
    Fn fn = (Fn)((void**)obj->m_vt)[2];
    fn(obj, n);
}

// Wave 39: 16-byte-scale relative-vector release (62 B, cdecl arg pointer).
struct WAgAlloc { virtual void Pad0() {} virtual void Pad1() {} virtual void Pad2() {} virtual void Pad3() {} virtual void Free(void*, u32) = 0; };
extern "C" u32 g_AG_00C9D034;
struct WAgRelVec16 {
    void* m_data;   // +0
    u32 m_count;    // +4
    u32 m_cap;      // +8
};
DECOMP_OFFSET_ASSERT(WAgRelVec16, m_cap, 8);
// FUNCTION: SpinTires.exe 0x006de590 _FUN_006de590 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_006de590(WAgRelVec16* v) {
    u32 cap = v->m_cap;
    v->m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((WAgAlloc*)&g_AG_00C9D034)->Free(v->m_data, (cap & 0x3fffffffu) * 16);
    }
    v->m_data = 0;
    v->m_cap = 0x80000000u;
}

// Wave 39 skip ledger (mid-band candidates not claimed):
// - 0x006fc830 (30 B, tpl 0x006d6bc0, 71.1%): LTCG tail-call / ABI wall;
//   first differing instruction at +0x15: target `movl $0x200,0x8(%esp);
//   jmpl *%edx` vs base `pushl $0x200; calll *%eax; retl`. Its 8 twins
//   (0x0064d150, 0x006623a0, 0x00662470, 0x00702370, 0x0076f3b0,
//   0x007b48c0, 0x007b82a0, 0x007e22c0, 57 B each, tpl 0x006c51b0) share
//   the TLS-allocator register-coloring + call-vs-jmp wall; first diff at
//   +0x0d: target `movl 0x8(%esp),%edx` vs base `movl 0x8(%esp),%ecx`.
