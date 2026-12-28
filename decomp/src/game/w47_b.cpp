// Game.dll Wave 47b: unclaimed functions in 0x10050000..0x1009ffff.
#include "decomp_macros.h"
#include <xmmintrin.h>

extern "C" void* __stdcall VirtualAlloc(void*, unsigned int, unsigned int, unsigned int);

#pragma optimize("y", off)

struct This13;
struct This21;
extern "C" void __stdcall FUN_1007c070(This13*);
extern "C" void __cdecl FUN_10095530(This21*, This21*);
extern "C" unsigned char g_fn_b67b70[];
extern "C" void __cdecl FUN_1005bd70(int);

namespace {

extern "C" void __stdcall FUN_1005c200(void*);
extern "C" void __cdecl FUN_100a5610(void*);

} // namespace

// FUNCTION: Game.dll 0x100968d0 _FUN_100968d0 size=29
// RELOC: 0x0d REL32 _FUN_1005c200@4
// RELOC: 0x13 REL32 _FUN_100a5610
extern "C" void __cdecl FUN_100968d0(void* p) {
    if (p) {
        FUN_1005c200(p);
        FUN_100a5610(p);
    }
}

#pragma optimize("y", on)

namespace {

struct CmpState {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
};
DECOMP_SIZE_ASSERT(CmpState, 0x1c);
DECOMP_OFFSET_ASSERT(CmpState, m_14, 0x14);
DECOMP_OFFSET_ASSERT(CmpState, m_18, 0x18);

extern "C" int (__stdcall *__imp_InterlockedCompareExchange)(int*, int, int);

} // namespace

// FUNCTION: Game.dll 0x100878d0 _FUN_100878d0 size=54
extern "C" void __cdecl FUN_100878d0(CmpState* s) {
    int (__stdcall *cmp)(int*, int, int) = __imp_InterlockedCompareExchange;
    int* slot = &s->m_14;
    int* const* slotView = &slot;
    for (;;) {
        int old = **slotView;
        s->m_00 = old;
        if (old == -1) continue;
        if (cmp(*slotView, -1, old) == old) break;
    }
    *slot = 0;
    s->m_18 = 0;
}

#pragma optimize("y", off)

namespace {

typedef void* (__cdecl *Fn6)(void*, int, int, int, int, int);
extern "C" unsigned char g_fn_ad51c0[];
extern "C" void* __stdcall FUN_10093b50(void*, void*);

} // namespace

// FUNCTION: Game.dll 0x10092e90 _FUN_10092e90 size=58
// RELOC: 0x1e DIR32 _g_fn_ad51c0
// RELOC: 0x30 REL32 _FUN_10093b50@8
extern "C" void* __cdecl FUN_10092e90(void* a0, int a1, int a2, int a3, int a4, int a5) {
    void* p = ((Fn6)(void*)g_fn_ad51c0)(a0, a1, a2, a3, a4, a5);
    if (p) p = FUN_10093b50(a0, p);
    return p;
}

#pragma optimize("y", on)

namespace {

struct CasNode {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    void* m_14;
    int m_18;
    int pad[7];
    int m_38;
};
DECOMP_SIZE_ASSERT(CasNode, 0x3c);
DECOMP_OFFSET_ASSERT(CasNode, m_14, 0x14);
DECOMP_OFFSET_ASSERT(CasNode, m_18, 0x18);
DECOMP_OFFSET_ASSERT(CasNode, m_38, 0x38);

extern "C" void __cdecl FUN_10087f20(CasNode*);

} // namespace

// FUNCTION: Game.dll 0x10087f50 _FUN_10087f50 size=70
// RELOC: 0x20 DIR32 __imp__InterlockedCompareExchange
// RELOC: 0x3b REL32 _FUN_10087f20
extern "C" void __cdecl FUN_10087f50(CasNode* s, void* out) {
    void** slot = &s->m_14;
    void** const* slotView = &slot;
    for (;;) {
        void* old = **slotView;
        *(void**)out = old;
        if (old == (void*)-1) continue;
        int prev = __imp_InterlockedCompareExchange((int*)*slotView, -1, (int)old);
        if (prev == (int)old) break;
    }
    ++s->m_18;
    int n = s->m_18;
    *slot = out;
    if (n == s->m_04) FUN_10087f20(s);
}

namespace {

struct Vec53 {
    int* m_00;
    int m_04;
    int m_08;
    int* m_0c;
    int* m_10;
};
DECOMP_SIZE_ASSERT(Vec53, 0x14);
DECOMP_OFFSET_ASSERT(Vec53, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(Vec53, m_10, 0x10);

extern "C" void __cdecl FUN_10053fa0(int*, int*, int, int*, int);
extern "C" void __cdecl FUN_1009ff10(Vec53*, int);

} // namespace

// FUNCTION: Game.dll 0x10053cb0 _FUN_10053cb0 size=82
// RELOC: 0x2e REL32 _FUN_10053fa0
// RELOC: 0x45 REL32 _FUN_1009ff10
extern "C" void __cdecl FUN_10053cb0(Vec53* v, int flag) {
    __declspec(align(8)) int scratch[2];
    int* cap = v->m_10;
    if (v->m_0c > cap) __debugbreak();
    int size = (int)v->m_0c;
    int* data = v->m_00;
    Vec53* alias = v;
    Vec53* const* aliasView = &alias;
    if (size > (int)(*aliasView)->m_10) __debugbreak();
    FUN_10053fa0(scratch, data, size, data, (int)cap);
    int mode = 4;
    if (flag & 1) mode = 0xc;
    FUN_1009ff10(v, mode);
}

struct This13 {
    void* m_00;
    This13* __thiscall f13();
};

// FUNCTION: Game.dll 0x1006e1d0 ?f13@This13@@QAEPAU1@XZ size=13
// RELOC: 0x05 REL32 @FUN_1007c070@4
This13* __thiscall This13::f13() {
    FUN_1007c070(this);
    return this;
}

struct This21 {
    void* m_00;
    void __thiscall f21();
};

#pragma optimize("y", off)

// FUNCTION: Game.dll 0x10094e80 ?f21@This21@@QAEXXZ size=21
// RELOC: 0x0a REL32 _FUN_10095530
void __thiscall This21::f21() {
    This21* self = this;
    FUN_10095530(this, self);
}

struct This30 {
    void* m_00;
    void __thiscall f30();
};

// FUNCTION: Game.dll 0x1005bcc0 ?f30@This30@@QAEXXZ size=30
// RELOC: 0x09 DIR32 _g_fn_b67b70
// RELOC: 0x15 REL32 _FUN_1005bd70
void __thiscall This30::f30() {
    ((void (__cdecl *)(void*))(void*)g_fn_b67b70)(this);
    FUN_1005bd70(0);
}

#pragma optimize("y", on)

extern "C" unsigned int g_1013e4c4;
extern "C" unsigned int g_1013e4b0;
extern "C" void* (__stdcall *__imp__VirtualAlloc)(void*, unsigned int, unsigned int, unsigned int);

// FUNCTION: Game.dll 0x10088820 _FUN_10088820 size=89
// RELOC: 0x30 DIR32 _g_1013e4c4
// RELOC: 0x3a DIR32 _g_1013e4b0
extern "C" void* __cdecl FUN_10088820(unsigned int size, unsigned int* out) {
    unsigned int extra = 0x10000;
    if (size < extra || g_1013e4c4 >= extra) extra = 0;
    unsigned int f = g_1013e4b0;
    f = (-(int)(f != 0) & 0x20000000) | 0x103000u;
    void* p = __imp__VirtualAlloc(0, size + extra, f, 4);
    if (p && extra) {
        unsigned int v = extra - (unsigned short)(unsigned int)p + (unsigned int)p;
        *out = v >> 3;
    }
    return p;
}

namespace {

struct MatNode {
    float m_00;
    float m_04[4];
    int m_14[12];
    int m_44;
    MatNode* m_48;
    MatNode* m_4c;
};
DECOMP_SIZE_ASSERT(MatNode, 0x50);
DECOMP_OFFSET_ASSERT(MatNode, m_04, 0x04);
DECOMP_OFFSET_ASSERT(MatNode, m_44, 0x44);
DECOMP_OFFSET_ASSERT(MatNode, m_48, 0x48);
DECOMP_OFFSET_ASSERT(MatNode, m_4c, 0x4c);

struct Mat4 { int v[16]; };
DECOMP_SIZE_ASSERT(Mat4, 64);

extern "C" void __stdcall FUN_100c8010(int*, const int*, const int*);

} // namespace

// FUNCTION: Game.dll 0x1009ddb0 _FUN_1009ddb0 size=105
// RELOC: 0x21 REL32 @FUN_100c8010@12
// RELOC: 0x45 REL32 _FUN_1009ddb0
#pragma optimize("y", off)
extern "C" MatNode* __cdecl FUN_1009ddb0(MatNode* node, int tag, int* out) {
    MatNode* cur = node;
    int* const* outView = &out;
    int const* tagView = &tag;
    for (;;) {
        if (*outView) {
            struct RecFrame { int pad; int tmp[16]; int tail; };
            RecFrame f;
            RecFrame* const fView = &f;
            FUN_100c8010(fView->tmp, (const int*)((char*)cur + 4), *outView);
            *(Mat4*)*outView = *(Mat4*)fView->tmp;
            out = *outView;
        }
        if (cur->m_44 == *tagView) return cur;
        MatNode* next = cur->m_48;
        if (next) {
            MatNode* r = FUN_1009ddb0(next, tag, out);
            if (r) return r;
        }
        cur = cur->m_4c;
        if (!cur) return 0;
    }
}
#pragma optimize("y", on)

namespace {

struct InvNode {
    int* m_00;
    InvNode* next;
};
DECOMP_OFFSET_ASSERT(InvNode, m_00, 0x00);
DECOMP_OFFSET_ASSERT(InvNode, next, 0x04);

extern "C" int g_identity_10131560[16];
extern "C" void __stdcall FUN_100c7fbc(int*, int, const int*);

} // namespace

// FUNCTION: Game.dll 0x1009d1e0 _FUN_1009d1e0 size=126
// RELOC: 0x15 DIR32 _g_identity_10131560
// RELOC: 0x34 REL32 @FUN_100c8010@12
// RELOC: 0x5d REL32 @FUN_100c7fbc@12
// RELOC: 0x71 REL32 @FUN_100c8010@12
#pragma optimize("y", off)
struct InvFrame {
    int pad;
    int mat[16];
    int acc[16];
    int tail;
};
DECOMP_SIZE_ASSERT(InvFrame, 0x88);

extern "C" void* __cdecl FUN_1009d1e0(int* out, const int* mid, InvNode* list) {
    InvFrame f;
    InvFrame* const fView = &f;
    *(Mat4*)fView->acc = *(Mat4*)g_identity_10131560;
    InvNode* const* listView = &list;
    for (InvNode* cur = *listView; cur; cur = cur->next) {
        FUN_100c8010(fView->mat, fView->acc, cur->m_00 + 1);
        *(Mat4*)fView->acc = *(Mat4*)fView->mat;
    }
    FUN_100c7fbc(fView->mat, 0, fView->acc);
    FUN_100c8010(out, mid, fView->mat);
    return out;
}
#pragma optimize("y", on)

namespace {

struct Zero4 { unsigned char b; };
DECOMP_SIZE_ASSERT(Zero4, 1);
extern "C" void* __cdecl FUN_10054080(void*, int, void*, void*, Zero4);

} // namespace

// FUNCTION: Game.dll 0x10054050 _FUN_10054050 size=37
// RELOC: 0x1d REL32 _FUN_10054080
extern "C" void* __cdecl FUN_10054050(void* a0, int a1) {
    Zero4 z = {};
    return FUN_10054080(a0, a1, a0, a0, z);
}

namespace {

extern "C" void* (__cdecl *g_fn_1013e9e0)(void*);
extern "C" void* (__cdecl *g_fn_1013ea8c)(void*, int, int);
extern "C" void (__cdecl *g_fn_1013eb2c)(void*);
extern "C" int __cdecl FUN_1009e8e0();
extern "C" char __stdcall FUN_1009e430(int, void*, void*);

} // namespace

// FUNCTION: Game.dll 0x10053d10 _FUN_10053d10 size=87
// RELOC: 0x0e DIR32 _g_fn_1013e9e0
// RELOC: 0x18 REL32 _FUN_1009e8e0
// RELOC: 0x25 REL32 @FUN_1009e430@12
// RELOC: 0x32 DIR32 _g_fn_1013ea8c
// RELOC: 0x40 DIR32 _g_fn_1013eb2c
#pragma optimize("y", off)
extern "C" void* __cdecl FUN_10053d10(void* p) {
    __declspec(align(8)) __int64 align8;
    void* h = g_fn_1013e9e0(p);
    int tag = FUN_1009e8e0();
    if (!h) return h;
    char ok = FUN_1009e430(1, h, (void*)tag);
    g_fn_1013ea8c(h, 0, 0);
    if (ok) return h;
    g_fn_1013eb2c(h);
    return 0;
}
#pragma optimize("y", on)

// 0x10085870 (43 B): LTCG-ABI wall. First differing instruction at +0x00:
// target `movl 0x4(%esp), %ecx` loads an LTCG ECX receiver that is later
// passed to `movl $0xada410, %eax; call *%eax` with 7 caller-clean stack args;
// single-TU MSVC 9 standard ABIs cannot set ECX while keeping caller-clean ret.

// ---------------------------------------------------------------------------
// Wall ledger (bounded probes; no function left worse than found)
// ---------------------------------------------------------------------------
// 0x1000d670 family (14 x 113 B) and 0x10006e50 family (6 x 128 B):
//   LTCG-ABI wall. First live-in at +0x01 `movl 0xc(%esi), %eax` (113 B) and
//   +0x06 `movl 0x18(%esi), %eax` (128 B): ESI `this` is read before definition.
// 0x10092e90 (58 B, 85.7%): register/schedule residue. First differing
//   instruction at +0x0d: target `movl 0x8(%ebp), %edi` (a0 in EDI, result in
//   ESI) vs compiled `movl 0x8(%ebp), %esi` (a0 in ESI, result in EAX).
// 0x10087f50 (70 B, 96.9%): LTCG-ABI callee 0x10087f20. First differing
//   instruction at +0x36: target `movl 0x38(%ebx), %eax` (EAX custom-arg)
//   before `pushl %ebx; call 0x10087f20`; compiled pushes EBX directly.
// 0x10053cb0 (82 B, 72.7%): register/schedule residue. First differing at
//   +0x06: target `subl $0x8, %esp` + `pushl %edi` (cap in EDI) vs compiled
//   `subl $0xc, %esp` + `pushl %esi` (cap in EDX).
// 0x10088820 (89 B, 50.6%): register/schedule residue. First differing at
//   +0x00: target `movl 0x4(%esp), %eax` (size in EAX, flags in ECX) vs
//   compiled `movl 0x4(%esp), %ecx` (size in ECX, flags in EAX).
// 0x10054050 (37 B, 81.1%): LTCG-ABI callee 0x10054080. First differing at
//   +0x01: target `movl 0x8(%esp), %ecx` (5th callee arg arrives in EAX),
//   compiled passes all 5 arguments on the stack (`addl $0x18, %esp`).
// 0x10053d10 (87 B, 58.0%): LTCG zero-size aligned frame. First differing at
//   +0x03: target `andl $-0x8, %esp` without any aligned local access.
// 0x10094e80 (21 B, 45.0%) and 0x1005bcc0 (30 B, 45.0%): `/Oy-` spill-frame
//   convention. First differing at +0x00 (`pushl %ebp; movl %esp, %ebp` vs
//   FPO `pushl %ecx`), driven by a stack-local ECX spill C2 folds away.
// 0x100915e0 / 0x100975c0 / 0x10088a10 / 0x1009bb20 / 0x100951f0 /
//   0x1009d180 / 0x1009d3a0 / 0x10087610 / 0x10062360 / 0x1007c380 /
//   0x100814d0 / 0x100708c0: LTCG custom-register live-ins (EAX/EDX/ESI/EDI).
// 0x1009e880 / 0x1009ede0 / 0x1009ee80 / 0x10097640 / 0x1009e8e0 /
//   0x1009efc0 / 0x1009fbf0: FS:[0] EH frames skipped per bounded probe budget.
