// Wave 42 group 3: unclaimed shape-identical family harvest (SpinTires.exe).
// Every annotation is a pure C++ reconstruction with RELOCs pinned from target bytes.
//
// WALL LEDGER (class 5, LTCG-ABI): 25 of the 26 families in /tmp/opencode/std_grp3.tsv
// have LTCG custom-register inputs with caller-clean `ret`. Bounded probes:
//   * 0x00403850 (197x 32 B, + 0x00409c70 150x 33 B, 0x004036d0 36x 42 B,
//     0x004038b0 36x 41 B, 0x0042a7e0 10x 33 B): EDX live-in pushed as an
//     argument, plus a dead `mov eax,[esp+0x10]` required by the callee's
//     custom EAX register input. Standard `__fastcall` emits
//     `mov edx,[esp+0x4]; mov eax,ecx; ...; ret 0xc` (22 B) instead of the
//     target's `push ecx; mov ecx,[esp+0xc]; mov byte ptr [esp],0x0` (32 B).
//   * 0x004386f0 (15x 47 B), 0x0049efd0 (5x 59 B), 0x0046eaa0 (10x 29 B):
//     ECX/EDX live-in inputs with caller-clean `ret` (LTCG caller-clean family,
//     PROJECT.md §5.9). Standard `__fastcall` reproduces every instruction
//     except the epilogue `ret 0x4` vs target `ret` (96.7% / 97.3% / 95.0%).
//     Variadic `__fastcall` yields `ret` but forces all parameters onto the
//     stack (`mov eax,[esp+0xc]; mov edx,[esp+0x8]; mov ecx,[esp+0x4]`).
//   * EAX/ESI/EDI live-in families: 0x0040a740 (170x 12 B), 0x00420ba0 (56x 14 B),
//     0x00422940 (48x 22 B), 0x0040f680 (36x 63 B), 0x00402ae0 (10x 62 B),
//     0x00491b90 (11x 74 B), 0x00466af0 (10x 68 B), 0x0046eaa0-type copy loops
//     (0x0042d300 8x 48 B, 0x0042c350 6x 44 B, 0x0046f110 5x 36 B,
//     0x004278f0 5x 32 B), 0x004b9be0 (5x 21 B), 0x004b6700 (6x 24 B),
//     0x00406ba0 (9x 48 B), 0x00446db0 (9x 58 B), 0x0049efd0 (5x 59 B).
//     First differing instruction in every case is the entry read of the
//     uninitialized custom-register input (e.g. `mov esi,eax` vs `mov esi,ecx`).
// The remaining family 0x005fc560 (5x 254 B) has a genuine standard __cdecl
// ABI (no register live-ins, caller-clean stack) and is reconstructed below to
// 99.7% (254 B / 254 B, 5 differing bytes): class-4 register/schedule residue.
// First differing instruction (target offset 0xa6):
//   target:  8d 72 0f  lea esi, [edx+0xf]
//   compiled:8d 4a 0f  lea ecx, [edx+0xf]
// invariant across signed/unsigned, mul/shift, compound assignment, /O1,
// /Og off and an inlined reference helper; only LTCG whole-program coloring
// keeps the aligned16 temporary in ESI (target also `and esi,-0x10` at 0xa9,
// `lea edx,[esi+edi]` at 0xb2, `push esi` at 0xc2).
#include "decomp_macros.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern "C" unsigned long g_TlsIdx_00CBA834; // 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" char g_Alloc_00C9D034[];         // 0x00c9d034

struct W42_Arena {
    u8 m_pad00[8];
    s32 m08;   // +0x08
    u32 m0c;   // +0x0c
    u32 m10;   // +0x10
    u32 m14;   // +0x14
};
DECOMP_OFFSET_ASSERT(W42_Arena, m08, 0x08);
DECOMP_OFFSET_ASSERT(W42_Arena, m14, 0x14);

struct W42_Buf20 {
    void* m0;  // +0x00: arena pointer / buffer
    u32 m1;    // +0x04
    s32 m2;    // +0x08: status word
    void* m3;  // +0x0c
    u32 m4;    // +0x10
};
DECOMP_SIZE_ASSERT(W42_Buf20, 20);
DECOMP_OFFSET_ASSERT(W42_Buf20, m4, 0x10);

struct W42_AllocVtbl {
    void* m_pad[4];
    void (__thiscall* m_free)(void* self, void* p, u32 size); // +0x10
};
DECOMP_OFFSET_ASSERT(W42_AllocVtbl, m_free, 0x10);

extern "C" void __cdecl FUN_005fadd0(int arg0, W42_Buf20* buf, int arg1);
struct W42_ArenaGrow { void* __thiscall Grow(u32 bytes); };
struct W42_ArenaCommit { void __thiscall Commit(int aligned, void* ptr); };

// FUNCTION: SpinTires.exe 0x005fc560 _FUN_005fc560 size=254
// RELOC: 0x04 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x0b DIR32 __imp__TlsGetValue@4
// RELOC: 0x55 REL32 ?Grow@W42_ArenaGrow@@QAEPAXI@Z
// RELOC: 0x79 REL32 _FUN_005fadd0
// RELOC: 0x90 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0xc7 REL32 ?Commit@W42_ArenaCommit@@QAEXHPAX@Z
// RELOC: 0xdd DIR32 _g_Alloc_00C9D034
// RELOC: 0xf4 DIR32 _g_Alloc_00C9D034
extern "C" void __cdecl FUN_005fc560(int arg0, int arg1) {
    W42_Buf20 buf;
    buf.m0 = 0;
    buf.m1 = 0;
    buf.m2 = (s32)0x80000000u;
    buf.m4 = 0x40;
    W42_Arena* ctx = (W42_Arena*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 old = ctx->m0c;
    u32 next = old + 0x100;
    void* p;
    if ((s32)ctx->m08 < 0x100 || next > ctx->m10) {
        p = ((W42_ArenaGrow*)ctx)->Grow(0x100);
    } else {
        ctx->m0c = next;
        p = (void*)old;
    }
    buf.m0 = p;
    buf.m3 = p;
    buf.m2 = (s32)0x80000040u;
    FUN_005fadd0(arg0, &buf, arg1);
    int d = (int)buf.m3;
    if ((void*)d == buf.m0) {
        buf.m1 = 0;
    }
    int e = (int)buf.m4;
    ctx = (W42_Arena*)TlsGetValue(g_TlsIdx_00CBA834);
    int aligned = (e * 4 + 0x7f) & ~0x7f;
    e = (aligned + 0xf) & ~0xf;
    if (aligned > (int)ctx->m08 || (u32)(e + d) != ctx->m0c ||
        ctx->m14 == (u32)d) {
        ((W42_ArenaCommit*)ctx)->Commit(e, (void*)d);
    } else {
        ctx->m0c = (u32)d;
    }
    u32 status = (u32)buf.m2;
    buf.m1 = 0;
    if (!(status & 0x80000000u)) {
        u32 size = (status & 0x3fffffffu) * 4u;
        W42_AllocVtbl* vt = *(W42_AllocVtbl**)&g_Alloc_00C9D034;
        vt->m_free(&g_Alloc_00C9D034, buf.m0, size);
    }
}
