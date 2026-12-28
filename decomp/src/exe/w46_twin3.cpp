// SpinTires.exe unannotated twin candidates, block w46_twin3.
// Candidate list: /tmp/opencode/twin_w46_3.tsv (58 functions, 6,142 B).
// Only 100.000% MATCH functions are annotated. Every other candidate is a
// documented wall or a family twin of a documented wall; no function is left
// annotated below 100%.
//
// Claimed (2 / 145 B):
//   0x008d8150 (32 B): TLS context virtual-dispatch quadruple argument.
//   0x0092d060 (113 B): double tagged-capacity buffer destroy, strides 4/24.
//
// Wall ledger (wall class | exact first differing instruction):
//   0x005a3ca0 (37 B, 96.4% probe): register/schedule (class 4); target
//     `mov ecx,[esp+0x8]; xor edx,edx; cmp ecx,edx; jle` vs compiled
//     `mov edx,[esp+0x8]; xor ecx,ecx; cmp edx,ecx; jle`. Unsigned n flips
//     ECX/EDX but changes `jle` to `jbe`; signed `int n` always colors n EDX.
//   0x005d09e0 (79 B, 93.1% probe): register/schedule (class 4); target
//     `xor edx,edx` at +0x2e (after `mov [eax+4],cx`) vs compiled at +0x24
//     (hoisted before `mov [eax],0`). Declaring the short zero after the store
//     is inert under C2 block-level xor hoisting.
//   0x006b3130 (37 B, 78.6% probe): register/schedule / argument push order
//     (class 4), same residue as w46_twin2's `0x007b8160`; target at +0x12
//     `push eax` (scaled `(v+v)*2` first) then `mov eax,[esp+8]; push eax`
//     (raw v) vs compiled `push eax` (raw v) then `add eax,eax; add eax,eax;
//     push eax` (scaled). Reversing argument order folds the scale to
//     `lea esi,[eax*0x4]` with an extra `push esi` frame.
//   0x00985620 (42 B, 22.2% probe): FP/frame convention (class 6); target
//     `flds [g]; mov eax,ecx; mov [eax+4],0xc04fa4; ...; fstps [eax+0x80]`
//     vs compiled `push ecx; flds [g]; fstps [esp]; flds [esp]; ...; pop ecx`
//     under /fp:precise, or `fstps [eax+0x80]` before the integer stores under
//     /fp:fast. `__restrict` on the parameter removes the spill exactly but
//     changes the mangled symbol (`?FUN_00985620@@YIPAIPIAI@Z`), so it cannot
//     be annotated for `?FUN_00985620@@YIPAIPAI@Z`.
//   0x00595d60, 0x005b7960 (32 B, 62.2% probe with `__stdcall` callee):
//     LTCG-ABI/tail-call stack slot (class 5); target `mov [esp+8],ecx;
//     mov [esp+4],eax; jmp FUN_00595040` (reusing the incoming arg slot)
//     vs single-TU `push ecx; push eax; call FUN_00595040@8`.
//   0x0090f210/420/570/6d0 (46/63/73/65 B, 74.8/66.8/66.1/62.6% probes):
//     stack-slot LTCG residue; target reuses incoming `[esp+8]` arg slot for
//     the address-taken local `v`, first differing instruction target `<nop>`
//     vs compiled `push ecx` at +0x00; same wall as exe_ao.cpp `0x0090f180`.
//   25 x 32 B `0x00402c60` twins: LTCG-ABI (live-in EDI/ESI), documented in
//     w42_grp2.cpp; first diff at +0x01 `8b 5f 10 mov ebx,[edi+0x10]` vs
//     `push esi; push edi; mov edi,ecx; mov ebx,[edi+0x10]`.
//   0x006c0ce0, 0x008ade80 (113 B): exact twins of `0x00add300` FloatScale
//     (84.5% LTCG-ABI wall in exe_bc.cpp); first diff `mov edx,[esp+4]` vs
//     `flds [esp+4]; fstps [esp+4]; mov ecx,[esp+4]`.
//   0x0063e840 (254 B): REL32-only twin of `0x005fc560` (99.7% C2 coloring
//     wall in w42_grp3.cpp); first diff at +0xa6 `lea esi,[edx+0xf]` vs
//     `lea ecx,[edx+0xf]`.
//   0x0070f470 (1428 B): REL32-only twin of `0x0070e2d0` (94.9% wall,
//     exe_y.cpp); 0x004c4aa0 (1428 B) same-prefix twin of the same body.
//   0x00709b10 (137 B): `0x00695710` Vec64A::Destroy family (91.0% register/
//     schedule wall, exe_u.cpp); first diff `mov eax,[ebx]` before `push edi`.
//   0x009581f0 (116 B): exact twin of `0x008171a0` AgVec4::Normalize (84.0%
//     x87 convention wall, exe_ag.cpp).
//   0x00458410 (176 B): DIR32-only twin of `0x00458150` (57.2%, w45_solo0.cpp).
//   0x0063da20 (146 B), 0x006be240 (90 B): twins of `0x0063f510` (65.9%) /
//     `0x0063af20` (27.1%), register/schedule walls documented in exe_r.cpp;
//     first diff `test eax,eax; js` vs `cmpl $0,[...]; jl`.
//   0x005fc6c0 (105 B), 0x006326a0 (93 B), 0x00982c30 (60 B),
//     0x005bd390/006d73d0/008ba310/008f7300/00906a80 (58 B),
//     0x00662470/009188e0 (57 B), 0x00be9f90 (28 B): documented LTCG-ABI /
//     register-schedule twins in exe_j.cpp, exe_r.cpp, exe_ah.cpp,
//     w41_lo_twins.cpp and exe_l.cpp.
#include "../include/decomp_macros.h"

extern "C" unsigned long g_W46_TlsIdx; // 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

// 0x008d8150: TLS context virtual-dispatch with `(v+v)*2` spelling, which
// preserves `add eax,eax; add eax,eax` instead of folding to `lea [eax*4]`.
struct W46_VtSlot1 {
    virtual void slot0();
    virtual int slot1(int v);
};
struct W46_Ctx2C { unsigned char m_pad[0x2c]; W46_VtSlot1* m_vt; };
DECOMP_OFFSET_ASSERT(W46_Ctx2C, m_vt, 0x2c);

// FUNCTION: SpinTires.exe 0x008d8150 _FUN_008d8150 size=32
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" int __cdecl FUN_008d8150(int v) {
    W46_Ctx2C* h = (W46_Ctx2C*)TlsGetValue(g_W46_TlsIdx);
    return h->m_vt->slot1((v + v) * 2);
}

typedef unsigned int w46_u32;
typedef int w46_s32;

struct W46_AllocVtbl {
    unsigned char m_pad[0x10];
    void (__thiscall* m_free)(void*, void*, int);
};
DECOMP_OFFSET_ASSERT(W46_AllocVtbl, m_free, 0x10);
extern "C" w46_u32 g_W46_alloc_c9d034;

// 0x0092d060: double tagged-capacity buffer destroy, strides 4 and 24.
// Same structural family as 0x006e4f80 (w44_fam2.cpp) with per-buffer stride
// and vtable-load-order variation; every RELOC is pinned from the target bytes.
struct W46_Buf92 {
    w46_u32 m_size0;   // +0x00
    void* m_data0;     // +0x04
    w46_u32 m_cap0;    // +0x08
    w46_u32 m_cap1b;   // +0x0c
    void* m_data1;     // +0x10
    w46_s32 m_size1;   // +0x14
    w46_u32 m_cap1;    // +0x18
    void destroy();
};
DECOMP_OFFSET_ASSERT(W46_Buf92, m_data1, 0x10);
DECOMP_OFFSET_ASSERT(W46_Buf92, m_cap1, 0x18);

// FUNCTION: SpinTires.exe 0x0092d060 ?destroy@W46_Buf92@@QAEXXZ size=113
// RELOC: 0x12 DIR32 _g_W46_alloc_c9d034
// RELOC: 0x28 DIR32 _g_W46_alloc_c9d034
// RELOC: 0x4e DIR32 _g_W46_alloc_c9d034
// RELOC: 0x5e DIR32 _g_W46_alloc_c9d034
void W46_Buf92::destroy() {
    w46_u32 cap1 = m_cap1;
    w46_u32 zero = 0;
    m_size1 = 0;
    if ((cap1 & 0x80000000u) == 0) {
        W46_AllocVtbl* vt = *(W46_AllocVtbl**)&g_W46_alloc_c9d034;
        vt->m_free(&g_W46_alloc_c9d034, m_data1, (cap1 & 0x3fffffffu) * 4);
    }
    void** d1View = &m_data1;
    *d1View = 0;
    w46_u32* c1View = &m_cap1;
    *c1View = 0x80000000u;
    w46_u32 cap0 = m_cap1b;
    m_cap0 = 0;
    if ((cap0 & 0x80000000u) == 0) {
        void* p0 = m_data0;
        W46_AllocVtbl* vt = *(W46_AllocVtbl**)&g_W46_alloc_c9d034;
        vt->m_free(&g_W46_alloc_c9d034, p0, (cap0 & 0x3fffffffu) * 24);
    }
    m_data0 = 0;
    m_cap1b = 0x80000000u;
}
