// Wave 46 twin batch 2: unannotated SpinTires.exe shape twins reconstructed
// from exact verified source shapes in earlier units, parameterized per target.
#include "decomp_macros.h"

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" unsigned long g_TlsIdx_00CBA834; // 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" char g_Alloc_00C9D034[];         // 0x00c9d034
extern "C" void __cdecl FUN_00597460(void* alloc, void* vec, int bytes);
extern "C" void __cdecl FUN_005a3870(void* a, void* b);

// ---------------------------------------------------------------------------
// Stride-20 push twin of w44_fam0's @w44_push_009216a0@4 (stride 12).
// ---------------------------------------------------------------------------
struct W46Vec20 {
    void* m00; // +0x00
    u32 m04;   // +0x04
    u32 m08;   // +0x08
};
DECOMP_OFFSET_ASSERT(W46Vec20, m08, 0x08);
DECOMP_SIZE_ASSERT(W46Vec20, 12);
struct W46Rec20 { u32 m0; u32 m1; u32 m2; };
DECOMP_SIZE_ASSERT(W46Rec20, 12);

// FUNCTION: SpinTires.exe 0x006be2a0 @w46_push_006be2a0@4 size=84
// RELOC: 0x14 DIR32 _g_Alloc_00C9D034
// RELOC: 0x19 REL32 _FUN_00597460
extern "C" W46Rec20* __fastcall w46_push_006be2a0(W46Vec20* v) {
    u32 cap = v->m08;
    if (v->m04 == (cap & 0x3fffffffu))
        FUN_00597460(&g_Alloc_00C9D034, v, 0x14);
    W46Rec20* p = (W46Rec20*)((char*)v->m00 + v->m04 * 20);
    if (p) { p->m0 = 0; p->m1 = 0; p->m2 = 0x80000000u; }
    return (W46Rec20*)((char*)v->m00 + v->m04++ * 20);
}

// ---------------------------------------------------------------------------
// Stride-8 push with two tagged-init virtual calls (ret 4 caller-clean).
// ---------------------------------------------------------------------------
struct W46Slot8 {
    u32 m0; // +0x00
    void __thiscall Init(int* tag);
};
DECOMP_SIZE_ASSERT(W46Slot8, 4);
struct W46Vec8 {
    void* m00; // +0x00
    u32 m04;   // +0x04
    u32 m08;   // +0x08
    void __thiscall Push(void* val);
};
DECOMP_OFFSET_ASSERT(W46Vec8, m08, 0x08);

// FUNCTION: SpinTires.exe 0x005ce820 ?Push@W46Vec8@@QAEXPAX@Z size=79
// RELOC: 0x15 DIR32 _g_Alloc_00C9D034
// RELOC: 0x1a REL32 _FUN_00597460
// RELOC: 0x36 REL32 ?Init@W46Slot8@@QAEXPAH@Z
// RELOC: 0x42 REL32 ?Init@W46Slot8@@QAEXPAH@Z
void W46Vec8::Push(void* val) {
    u32 cap = m08;
    if (m04 == (cap & 0x3fffffffu))
        FUN_00597460(&g_Alloc_00C9D034, this, 8);
    W46Slot8* p = (W46Slot8*)((char*)m00 + m04 * 8);
    if (p) {
        int* tag = (int*)val;
        p->Init(tag);
        (p + 1)->Init(tag + 1);
    }
    m04++;
}

// Skip 0x0088c640 (35 B, 97.5% with exe_p.cpp ChainNode::Advance shape):
// byte-identical modulo the Grow REL32 to 0x005fb930; class-4 coloring wall,
// first differing instruction target `8b 16 mov edx,[esi]` (data pointer) vs
// compiled `8b 0e mov ecx,[esi]`.

// ---------------------------------------------------------------------------
// TLS dispatch family (exe_aa/w31::Scale16 shape), parameterized by context
// offset, virtual slot, and argument multiplier spelling.
// ---------------------------------------------------------------------------
struct W46Vt2C {
    virtual void slot0();
    virtual void slot1(int v);
};
struct W46Ctx2C { u8 m_pad[0x2c]; W46Vt2C* m_vt; };
DECOMP_OFFSET_ASSERT(W46Ctx2C, m_vt, 0x2c);

// FUNCTION: SpinTires.exe 0x00785e00 _FUN_00785e00 size=32
// RELOC: 0x01 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00785e00(int v) {
    W46Ctx2C* h = (W46Ctx2C*)TlsGetValue(g_TlsIdx_00CBA834);
    h->m_vt->slot1((v + v) * 2);
}

// FUNCTION: SpinTires.exe 0x007b81e0 _FUN_007b81e0 size=34
// RELOC: 0x01 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007b81e0(int v) {
    W46Ctx2C* h = (W46Ctx2C*)TlsGetValue(g_TlsIdx_00CBA834);
    h->m_vt->slot1((v + v + v + v) * 2);
}

// Skip 0x007b8160 (37 B, near-match 78.5%): class-4 register/schedule wall.
// First differing instruction at target 0x18: `pushl %eax` (raw v) vs compiled
// `addl %eax,%eax` (scaled first); argument push order invariant across
// argument-order, named-local and pointer-alias permutations.

// ---------------------------------------------------------------------------
// Static vtable-pointer triple store (probe of exe_w.cpp _W_6dc150 shape).
// ---------------------------------------------------------------------------
extern "C" char g_W46_00c0585c[];
extern "C" char g_W46_00c0da9c[];
extern "C" char g_W46_00c0da8c[];
struct W46Triple { void* m0; u32 m4; void* m8; };
DECOMP_OFFSET_ASSERT(W46Triple, m8, 0x08);
DECOMP_SIZE_ASSERT(W46Triple, 12);

// FUNCTION: SpinTires.exe 0x007f8c20 _FUN_007f8c20 size=29
// RELOC: 0x0b DIR32 _g_W46_00c0585c
// RELOC: 0x11 DIR32 _g_W46_00c0da9c
// RELOC: 0x18 DIR32 _g_W46_00c0da8c
extern "C" void __cdecl FUN_007f8c20(W46Triple* p) {
    if (!p) return;
    void** a = &p->m8;
    *a = &g_W46_00c0585c;
    void** b = &p->m0;
    *b = &g_W46_00c0da9c;
    void** c = &p->m8;
    *c = &g_W46_00c0da8c;
}

// Skip 0x008c0040 (64 B, 84.3% with exe_af.cpp Make64 shape): same class-4
// xor-ecx scheduling wall as 0x007e1d60. First differing instruction at target
// 0x36: `33 c9 xor ecx,ecx` after `c7 00 0c 52 c1 00` vs compiled `33 c9`
// hoisted before `c7 00 0c 52 c1 00`.

// ---------------------------------------------------------------------------
// TLS call-forwarders to standalone __cdecl helpers (w41_lo_twins shape).
// ---------------------------------------------------------------------------
struct W46Ctx30 { u8 m_pad[0x2c]; void* m_obj; };
DECOMP_OFFSET_ASSERT(W46Ctx30, m_obj, 0x2c);

// FUNCTION: SpinTires.exe 0x005a3b70 _FUN_005a3b70 size=30
// RELOC: 0x01 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
// RELOC: 0x16 REL32 _FUN_005a3870
extern "C" void __cdecl FUN_005a3b70(void* arg) {
    void* obj = *(void**)((char*)TlsGetValue(g_TlsIdx_00CBA834) + 0x2c);
    FUN_005a3870(arg, obj);
}
