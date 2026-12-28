// Wave 43 leaf sweep, batch 1 (SpinTires.exe unannotated standard-ABI leaves).
// Only 100.000% MATCH functions are annotated; ABI/FP-wall families are documented below.
#include "decomp_macros.h"

extern "C" float g_W43_F_becfa0;   // SpinTires.exe 0x00becfa0 (1.0f)
extern "C" double g_W43_D_c56d68;  // SpinTires.exe 0x00c56d68 (0.5)

namespace {

struct W43_Vec16 { float m[16]; };
DECOMP_SIZE_ASSERT(W43_Vec16, 64);

struct W43_Fields {
    float a, b, c, d;
    float e, f, g, h;
    float i, j, k, l;
    float m, n, o, p;
};
DECOMP_SIZE_ASSERT(W43_Fields, 64);
DECOMP_OFFSET_ASSERT(W43_Fields, d, 0x0c);
DECOMP_OFFSET_ASSERT(W43_Fields, h, 0x1c);
DECOMP_OFFSET_ASSERT(W43_Fields, l, 0x2c);
DECOMP_OFFSET_ASSERT(W43_Fields, p, 0x3c);

struct W43_S588 { float m[24]; }; // 0x60 bytes
DECOMP_SIZE_ASSERT(W43_S588, 96);
DECOMP_OFFSET_ASSERT(W43_S588, m, 0x00);

union W43_FloatBits { float f; s32 i; };
DECOMP_SIZE_ASSERT(W43_FloatBits, 4);

struct W43_HalfPack { s16 a, b, c, d, e, f; float g, h, i, j; };
DECOMP_SIZE_ASSERT(W43_HalfPack, 28);
DECOMP_OFFSET_ASSERT(W43_HalfPack, a, 0x00);
DECOMP_OFFSET_ASSERT(W43_HalfPack, b, 0x02);
DECOMP_OFFSET_ASSERT(W43_HalfPack, c, 0x04);
DECOMP_OFFSET_ASSERT(W43_HalfPack, d, 0x06);
DECOMP_OFFSET_ASSERT(W43_HalfPack, e, 0x08);
DECOMP_OFFSET_ASSERT(W43_HalfPack, f, 0x0a);
DECOMP_OFFSET_ASSERT(W43_HalfPack, g, 0x0c);
DECOMP_OFFSET_ASSERT(W43_HalfPack, h, 0x10);
DECOMP_OFFSET_ASSERT(W43_HalfPack, i, 0x14);
DECOMP_OFFSET_ASSERT(W43_HalfPack, j, 0x18);

} // namespace

// FUNCTION: SpinTires.exe 0x005a7c50 @FUN_005a7c50@4 size=50
extern "C" void __fastcall FUN_005a7c50(W43_Vec16* self) {
    float* p = self->m;
    p[0] = 0.0f;  p[1] = 0.0f;  p[2] = 0.0f;  p[3] = 0.0f;
    p[4] = 0.0f;  p[5] = 0.0f;  p[6] = 0.0f;  p[7] = 0.0f;
    p[8] = 0.0f;  p[9] = 0.0f;  p[10] = 0.0f; p[11] = 0.0f;
    p[12] = 0.0f; p[13] = 0.0f; p[14] = 0.0f; p[15] = 0.0f;
}

// FUNCTION: SpinTires.exe 0x005a81b0 @FUN_005a81b0@4 size=21
// RELOC: 0xd DIR32 _g_W43_F_becfa0
extern "C" void __fastcall FUN_005a81b0(W43_Fields* self) {
    self->d = 0.0f;
    self->h = 0.0f;
    self->l = 0.0f;
    self->p = g_W43_F_becfa0;
}

// FUNCTION: SpinTires.exe 0x005aa800 _FUN_005aa800 size=22
extern "C" int __cdecl FUN_005aa800(int n) {
    if (n == 31)
        return 0;
    return 25 - (n >> 1);
}

// 0x007588d0 (112B, near-match 44.4%, register/schedule wall): x87 stack-slot
// scheduling. First 38 bytes match (`flds [esp+4]` .. `fdiv %st(3),%st`); first
// differing instruction at 0x25: target `fstps 0x50(%ecx)` (pop straight to
// field) vs base `fstps 0x4(%esp)` (spill, reload, `fsts 0x50(%ecx)`). Source
// variants with named locals / direct field stores / double divisions all keep
// the 0x25 spill; no standard C++ shape changes C2's x87 allocator.
extern "C" void FUN_007588d0(W43_S588* s, float x, float y) {
    s->m[1] = x;
    float hx = (float)(g_W43_D_c56d68 * x);
    s->m[3] = hx;
    s->m[2] = y;
    s->m[20] = y / x;
    s->m[22] = y / hx;
    s->m[21] = x / y;
    s->m[23] = y / hx;
    s->m[12] = s->m[21]; s->m[13] = s->m[21];
    s->m[14] = s->m[21]; s->m[15] = s->m[21];
    s->m[16] = s->m[20]; s->m[17] = s->m[20];
    s->m[18] = s->m[20]; s->m[19] = s->m[20];
}

// 0x007bbdc0 (86B, near-match 21.0%, register/schedule wall): x87 zero
// bit-pattern re-materialization. Target re-spills `fsts (%esp)` before each
// `sarl $0x10` high-word extraction (5 spills / 4 shifts); MSVC 9 CSEs the
// `W43_FloatBits` zero into one spill and one `sarl $0x10` (54B). First
// differing instruction: target at 0x05 `xorl %eax,%eax` / at 0x1a `fsts
// (%esp)` vs base `fsts 0x10(%ecx)`.
extern "C" void FUN_007bbdc0(W43_HalfPack* t) {
    W43_FloatBits z;
    z.f = 0.0f;
    t->a = (s16)z.i;
    t->g = 0.0f;
    t->b = 3;
    t->d = (s16)(z.i >> 16);
    t->e = (s16)(z.i >> 16);
    t->f = (s16)(z.i >> 16);
    t->c = (s16)(z.i >> 16);
    t->h = 0.0f;
    t->i = 0.0f;
    t->j = 0.0f;
}

// --- Bounded ABI/FP wall probes (one per family; NOT claimed) ---
// All remaining 281 candidates in /tmp/opencode/leaves_w43_1.tsv carry either
// LTCG custom-register live-ins (eax/ebx/esi/edi/ebp read before definition,
// often with >2 register inputs) or fucomi/fcmov FP selects.
//
// 1) FP/isel wall — 43 x 23B `fucomi`+`fcmovnb` float selects (1,009 B),
//    probed at 0x006b0250 (0.0%): first differing instruction `fucomi st,
//    st(1)` (target) vs `fcom` (base); MSVC 9 /O2 never emits fucomi+fcmov.
// 2) LTCG-ABI wall — 75 + 52 x EAX-live-in x87 Vec3/Vec4 math (7,197 B),
//    probed at 0x00403dc0 (95.5%, 25B): first differing instruction
//    `fld st, dword ptr [eax]` (target) vs `fld st, dword ptr [ecx]` (base);
//    LTCG passes dst in EAX, src in ECX (no standard ABI).
// 3) LTCG-ABI wall — 96 x 35B EAX/ECX/EDX 8-byte copy loops (4,569 B),
//    probed at 0x00409200 (92.5%, 35B): first differing instruction
//    `cmp eax, edx` (target) vs `cmp ecx, eax` (base), plus caller-clean
//    `ret` vs `ret 0x4` in base.
// 4) LTCG-ABI wall — 0x0044df60 (24B, 0.0%) custom EAX index live-in with
//    7*n magic arithmetic: first differing instruction `jne short 0xa`
//    (target) vs `je short 0x14` (base).
// 5) LTCG-ABI wall — remaining EAX/ESI copy/fill/allocator and EAX/EBP
//    aligned-frame x87 bodies (e.g. 0x005a41b0 161B, 0x0059a270 156B), plus
//    EBX/ESI/EDI/EBP live-in leaves; no standard ABI can place inputs there.
