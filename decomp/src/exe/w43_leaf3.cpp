// exe/w43_leaf3 — unclaimed standard-ABI leaves (candidate batch 3).
//
// Wall ledger (bounded probes, exact first differing instruction):
//
// * 22 x 23 B `fucomi %st(1),%st; fcmovb` (0x006c0d80, ...) and 10 x 23 B
//   `fucomi; fcmovnb` (0x006df550, ...): probe `_FUN_006c0d80` with
//   `a < b ? a : b` differs at 0x8 — target `fucomi %st(1),%st` vs compiled
//   `fcom st(1); fnstsw ax; test ah,0x41; jne`. Wall class: FP/isel
//   (PROJECT.md §5.8, §10).
// * 0x005ffea0 / 0x0065add0 (2 x 98 B identical twins): `and esp,-16;
//   sub esp,0x20` reproduced with
//   `__declspec(align(16)) float t[4]`, but result is stored through EAX
//   live-in (`fstps (%eax)` with no defining mov). Probe `Diff3::Norm`
//   (62.3%) first differs at 0x29 — target `flds 0x10(%esp); fld st(0)`
//   vs compiled `fld dword ptr [esp+0x10]; fld dword ptr [esp+0x14]`.
//   Wall class: LTCG-ABI (EAX output pointer) + x87 evaluation order.
// * 0x008fdfb0 SetOrFind (99.4%, 43 B): register/schedule — target
//   `movl 0xc(%esp),%eax` on the found branch vs compiled
//   `movl 0x8(%esp),%edx` (EAX vs EDX for the stored value).
// * 0x00787c50 (99.9%, 109 B): C2 arg coloring — target
//   `movl 0x10(%esp),%edx` vs compiled `movl 0x4(%esp),%edx` at 0x0.
// * 0x009734b0 MATCH (25 B) after `Cmp14Ptr::m_ptr` moved to +0x04;
//   0x005bee80 MATCH (20 B) by returning `unsigned __int64` in EAX:EDX.
// * 0x005b9a20 Push (22.9%, 19 B): target `movb (%edx),%dl; movb %dl,(%eax)`
//   with no callee-saved spill; single-TU MSVC 9 emits `push ebx;
//   mov bl,[esp+8]`. Register/schedule wall.
// * 0x007fe5b0 (81.7%, 32 B): target keeps `add eax,0xf; and eax,-0x10`
//   after `shl eax,4`; C2 folds the align of an already 16-aligned value.
// * 0x005b9e10 StoreTransposed (94.1%, 101 B): target `movl 0x4(%esp),%eax`
//   before `flds (%ecx)`; compiled schedules `flds (%ecx)` first.
// * DSE wall (inline base/derived ctor chains: dead stores retained by
//   target, removed by single-TU C2): 0x005a7c90
//   `ZeroDiag` (81.9%, 79 B; target `fsts (%ecx)` first vs compiled dead-
//   store elimination on m[0]), 0x007f9590 `Init9590` (56.0%, 25 B;
//   target keeps `movl $0xc0585c,0x8(%eax)` overwritten at 0x9),
//   0x006ed750 `InitED750` (76.2%, 56 B; target keeps
//   `movl $0xbf5f2c,0x10(%eax)` overwritten at 0x10).
// * x87 zero-block scheduling (`fldz` block interleaved with integer
//   stores): 0x007fdbb0 (79.7%), 0x007ff200 (76.5%), 0x0097b810 (86.6%),
//   0x007ff5d0 (81.6%). First difference typically `fstps` at 0x9 (target)
//   vs `mov word ptr [eax+0x6],cx` ahead of the delayed float store.
// * 0x006f6d20 (92.4%, 180 B): x87 row-1 commutation — target
//   `flds 0x8(%esp); fld %st(0); fmuls 0x10(%ecx)` vs compiled
//   `flds 0x10(%ecx); flds 0x8(%esp); fld %st(0); fmulp %st,%st(2)`.
// * 0x006f5fa0 (94.0%, 150 B): x87 cross-product evaluation order — target
//   `flds 0x4(%ecx); fmuls (%eax)` for y vs compiled `flds (%eax+0x8);
//   fmuls (%ecx+0x4)` (z scheduled first).
// * 0x006e2810 (97.5%, 195 B): target `addl $0x60,%ecx` between load and
//   store of `src->d[0x17]`; compiled emits `add` after the store.
// * 0x005aa9a0 (95.7%, 176 B): target `leal 0xb4(%ecx),%edx` before
//   `movl %eax,(%edx)`; compiled folds to `mov [ecx+0xb4],eax` then `lea`.
// * 0x005dd370 (89.9%, 47 B): target `addl $0x14,%ecx` pointer step;
//   compiled uses direct `[ecx+0x14]` addressing.
// * 0x006dc740 Copy8 (93.7%, 24 B): target `mov ecx,[ecx+0x410]` before
//   `mov [eax],edx`; compiled stores `[eax]` before loading `m_410`.
// * 0x0096c470 (56.2%, 51 B): target `fnstsw %ax; testb $0x41,%ah; jne`
//   plus `movb $1,%al; xorl %edx,%edx; testb %al,%al; setne %dl`; single-TU
//   MSVC 9 emits `jp` + `mov eax,1; ret 8` for `>=`, `>`, `!(a < b)`.
// * 0x005da0b0 (50.6%, 51 B): target `movl 0x4(%esp),%eax` and `jne`
//   short-circuit with no push; compiled pushes ESI and uses bool locals.
// * 0x005b4320 (40.2%, 47 B): target loads count (`[esp+8]`) into ECX
//   before base (`[esp+4]`), uses ESI scratch and a single `test; je` guard;
//   compiled combines `n<=0 || !p` into two branches plus alignment nops.
// * 205 further candidates in `/tmp/opencode/leaves_w43_3.tsv` are already
//   documented LTCG-ABI / FP walls in earlier exe units (e.g. exe_a..exe_be,
//   w42_grp0..3); not re-litigated here.
#include "exe/w43_leaf3.h"

extern "C" float g_w43_00BED150;
extern "C" float g_w43_00BECFB0;
extern "C" u32 g_w43_00C9E078[];

// ---- simple flag / byte / slot accessors ----

// FUNCTION: SpinTires.exe 0x005aa570 ?Set3@Flag4@w43@@QAEXH@Z size=13
void __thiscall w43::Flag4::Set3(s32 v) { m_tag = v | 3; }

// FUNCTION: SpinTires.exe 0x005bd740 ?Set8@Byte08@w43@@QAEXE@Z size=10
void __thiscall w43::Byte08::Set8(u8 v) { m_b8 = v; }

// FUNCTION: SpinTires.exe 0x005bb560 ?At94@Table16@w43@@QAEHH@Z size=14
s32 __thiscall w43::Table16::At94(s32 i) { return m_table[i]; }

// BLOCKED: SpinTires.exe 0x005b9a20 ?Push@ByteBuf@w43@@QAEXD@Z size=19
void __thiscall w43::ByteBuf::Push(char v) {
    char* p = m_ptr;
    *(p + m_count) = v;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x005be1e0 ?Has@Mask16@w43@@QAE_NG@Z size=24
// (bool return)
bool __thiscall w43::Mask16::Has(u16 mask) { return (m_mask & mask) == mask; }

// FUNCTION: SpinTires.exe 0x005bba50 ?SetPair@PairSet@w43@@QAEXHH@Z size=31
void __thiscall w43::PairSet::SetPair(s32 a, s32 b) {
    if (a) { m_04 = a; m_08 = b; } else { m_04 = 0; }
}

// FUNCTION: SpinTires.exe 0x005bb500 ?SwapPtr@PairUpd@w43@@QAEXPAX@Z size=16
void __thiscall w43::PairUpd::SwapPtr(void* p) {
    void* old = m_ptr;
    ++m_cur;
    *reinterpret_cast<void**>(p) = old;
    m_ptr = p;
}

// FUNCTION: SpinTires.exe 0x005bc6c0 ?Clear@Clear54@w43@@QAEPAU12@XZ size=40
w43::Clear54* __thiscall w43::Clear54::Clear() {
    m_field[0] = 0;
    m_field[3] = 0;
    m_field[4] = 0;
    m_field[5] = 0;
    m_field[6] = 0;
    m_field[8] = 0;
    m_field[9] = 0;
    m_field[13] = 0;
    m_field[12] = 0;
    m_field[11] = 0;
    m_field[10] = 0;
    m_field[1] = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x005bff10 ?Init@Small20@w43@@QAEPAU12@XZ size=22
w43::Small20* __thiscall w43::Small20::Init() {
    m_00 = 0;
    m_04 = 0;
    m_08 = 0xFFFFFFFFu;
    m_0c = 0xFFFFFFFFu;
    m_10 = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x005b4020 ?Reset@Clear54@w43@@QAEPAU12@XZ size=18
w43::Clear54* __thiscall w43::Clear54::Reset() {
    m_field[18] = 0;
    m_field[19] = 0;
    m_field[20] = 0x80000000u;
    return this;
}

// ---- free functions ----

// FUNCTION: SpinTires.exe 0x005aa840 _FUN_005aa840 size=13
extern "C" int __cdecl FUN_005aa840(int x) {
    int y = x + x;
    return y | -y;
}

// FUNCTION: SpinTires.exe 0x005ad1e0 _FUN_005ad1e0 size=23
extern "C" int __cdecl FUN_005ad1e0(int a, int b, int c, int d, int e) {
    return ((a / b) - d) / c - e;
}

// FUNCTION: SpinTires.exe 0x005bc950 _FUN_005bc950 size=24
extern "C" char* __cdecl FUN_005bc950(char* p, unsigned n) {
    return n <= 16 ? p + 16 : p + n;
}

// FUNCTION: SpinTires.exe 0x005bd8c0 _FUN_005bd8c0 size=15
// RELOC: 0xa DIR32 _g_w43_00C9E078
extern "C" int __cdecl FUN_005bd8c0(int i) {
    return (int)&g_w43_00C9E078[i * 3];
}

// FUNCTION: SpinTires.exe 0x005a6660 _FUN_005a6660 size=13
// RELOC: 0x2 DIR32 _g_w43_00BED150
extern "C" void __cdecl FUN_005a6660(float* out) { *out = g_w43_00BED150; }

// FUNCTION: SpinTires.exe 0x005a66a0 _FUN_005a66a0 size=13
// RELOC: 0x2 DIR32 _g_w43_00BECFB0
extern "C" void __cdecl FUN_005a66a0(float* out) { *out = g_w43_00BECFB0; }

// BLOCKED: SpinTires.exe 0x007fe5b0 _FUN_007fe5b0 size=32
extern "C" void __cdecl FUN_007fe5b0(w43::Small20* s, int add, w43::Small20* out) {
    int n = (s->m_04 << 4);
    n = (n + 15) & ~15;
    n += add;
    out->m_00 = add;
    out->m_04 = n;
}

// FUNCTION: SpinTires.exe 0x0097f1c0 _FUN_0097f1c0 size=29
extern "C" u32 __cdecl FUN_0097f1c0(u32 bits, unsigned idx, u32 val) {
    unsigned sh = idx * 5;
    return (bits & ~(0x1Fu << sh)) | (val << sh);
}

// ---- x87 4x4 / 3x4 matrix helpers ----

// BLOCKED: SpinTires.exe 0x005b9e10 ?StoreTransposed@Mat4@w43@@QAEXPAN@Z size=101
void __thiscall w43::Mat4::StoreTransposed(double* out) {
    double* d = out;
    d[0] = m[0];  d[4] = m[1];  d[8]  = m[2];  d[12] = m[3];
    out[1] = m[4];  out[5] = m[5];  out[9]  = m[6];  out[13] = m[7];
    out[2] = m[8];  out[6] = m[9];  out[10] = m[10]; out[14] = m[11];
    out[3] = m[12]; out[7] = m[13]; out[11] = m[14]; out[15] = m[15];
}

// FUNCTION: SpinTires.exe 0x005b9fd0 ?Assign@Mat4@w43@@QAEXPBM@Z size=101
void __thiscall w43::Mat4::Assign(const float* src) {
    m[0] = src[0];   m[1] = src[1];   m[2] = src[2];   m[3] = src[3];
    m[4] = src[4];   m[5] = src[5];   m[6] = src[6];   m[7] = src[7];
    m[8] = src[8];   m[9] = src[9];   m[10] = src[10]; m[11] = src[11];
    m[12] = src[12]; m[13] = src[13]; m[14] = src[14]; m[15] = src[15];
}

// FUNCTION: SpinTires.exe 0x005ba1c0 ?Transpose@Mat4@w43@@QAEXXZ size=111
void __thiscall w43::Mat4::Transpose() {
    float t = m[4];  m[4] = m[1];  m[1] = t;
    t = m[8];  m[8] = m[2];  m[2] = t;
    t = m[9];  m[9] = m[6];  m[6] = t;
    t = m[12]; m[12] = m[3]; m[3] = t;
    t = m[13]; m[13] = m[7]; m[7] = t;
    t = m[14]; m[14] = m[11]; m[11] = t;
}

// BLOCKED: SpinTires.exe 0x005a7c90 ?ZeroDiag@Mat4@w43@@QAEXMMMM@Z size=79
void __thiscall w43::Mat4::ZeroDiag(float a, float b, float c, float d) {
    m[0] = 0.0f;  m[1] = 0.0f;  m[2] = 0.0f;  m[3] = 0.0f;
    m[4] = 0.0f;  m[5] = 0.0f;  m[6] = 0.0f;  m[7] = 0.0f;
    m[8] = 0.0f;  m[9] = 0.0f;  m[10] = 0.0f; m[11] = 0.0f;
    m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 0.0f;
    m[0] = a; m[5] = b; m[10] = c; m[15] = d;
}

// FUNCTION: SpinTires.exe 0x006eece0 ?ScaleCols@Mat3x4@w43@@QAEXPBUVec4@2@@Z size=110
void __thiscall w43::Mat3x4::ScaleCols(const Vec4* v) {
    m[0] = m[0] * v->v[0];
    m[1] = m[1] * v->v[1];
    m[2] = m[2] * v->v[2];
    m[3] = m[3] * v->v[3];
    m[4] = m[4] * v->v[0];
    m[5] = m[5] * v->v[1];
    m[6] = m[6] * v->v[2];
    m[7] = m[7] * v->v[3];
    m[8] = m[8] * v->v[0];
    m[9] = m[9] * v->v[1];
    m[10] = m[10] * v->v[2];
    m[11] = m[11] * v->v[3];
}

// FUNCTION: SpinTires.exe 0x006f62e0 _FUN_006f62e0 size=118
extern "C" void __cdecl FUN_006f62e0(float* out, const float* a, const float* b) {
    out[0] = a[0] - b[0];   out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];   out[3] = a[3] - b[3];
    out[4] = a[4] - b[4];   out[5] = a[5] - b[5];
    out[6] = a[6] - b[6];   out[7] = a[7] - b[7];
    out[8] = a[8] - b[8];   out[9] = a[9] - b[9];
    out[10] = a[10] - b[10]; out[11] = a[11] - b[11];
}

// FUNCTION: SpinTires.exe 0x006f68e0 ?Sub@Mat3x4@w43@@QAEXPBU12@0@Z size=116
void __thiscall w43::Mat3x4::Sub(const Mat3x4* a, const Mat3x4* b) {
    m[0] = a->m[0] - b->m[0];   m[1] = a->m[1] - b->m[1];
    m[2] = a->m[2] - b->m[2];   m[3] = a->m[3] - b->m[3];
    m[4] = a->m[4] - b->m[4];   m[5] = a->m[5] - b->m[5];
    m[6] = a->m[6] - b->m[6];   m[7] = a->m[7] - b->m[7];
    m[8] = a->m[8] - b->m[8];   m[9] = a->m[9] - b->m[9];
    m[10] = a->m[10] - b->m[10]; m[11] = a->m[11] - b->m[11];
}

// ---- bounded wall probes ----

// PROBE (FP/isel wall): 22 x 23 B fucomi+fcmovb / 10 x 23 B fucomi+fcmovnb
// e.g. 0x006c0d80, 0x006df550: target `fucomi %st(1),%st; fcmovb %st(1),%st`;
// single-TU MSVC 9 emits fcom/fcomip/comiss, never fucomi+fcmov.
// Probed (0.0%): `_FUN_006c0d80` with `a < b ? a : b` emits `fcom st(1);
// fnstsw ax; test ah,0x41; jne` — first differing instruction at 0x8:
// target `fucomi %st(1),%st` vs compiled `fcom st(1)`.

// PROBE (LTCG-ABI + aligned frame): 0x005ffea0 / 0x0065add0 (2 x 98 B
// identical bodies) realign esp (`and esp,-16; sub esp,0x20`) and write the
// result through EAX live-in (`fstps (%eax)` with no defining mov).
// FUNCTION: SpinTires.exe 0x006ec800 ?Init6EC800@CtorBlob@w43@@QAEPAT12@XZ size=53
// RELOC: 0xf DIR32 _g_w43_00C9FC1C
// RELOC: 0x1b DIR32 _g_w43_00BFA4B4
// RELOC: 0x24 DIR32 _g_w43_00BFA5B0
// RELOC: 0x2d DIR32 _g_w43_00C572C0
w43::CtorBlob* __thiscall w43::CtorBlob::Init6EC800() {
    b[0] = 0; b[1] = 1; b[2] = 0;
    f[1] = g_w43_00C9FC1C;
    d[2] = 0;
    f[3] = g_w43_00BFA4B4;
    f[4] = g_w43_00BFA5B0;
    f[5] = g_w43_00C572C0;
    return this;
}

// BLOCKED: SpinTires.exe 0x006f5fa0 _FUN_006f5fa0 size=150
extern "C" void __cdecl FUN_006f5fa0(float* out, const float* b, const float* a) {
    float x = a[0] * b[2] - b[0] * a[2];
    float y = b[1] * a[0] - a[1] * b[0];
    float z = a[1] * b[2] - b[1] * a[2];
    out[0] = x; out[1] = y; out[2] = z; out[3] = 0.0f;
    float u = a[4] * b[6] - b[4] * a[6];
    float v = b[5] * a[4] - a[5] * b[4];
    float w = a[5] * b[6] - b[5] * a[6];
    out[4] = u; out[5] = v; out[6] = w; out[7] = 0.0f;
}

// BLOCKED: SpinTires.exe 0x005da0b0 _FUN_005da0b0 size=51
extern "C" bool __cdecl FUN_005da0b0(const w43::Cmp24* a, const w43::Cmp24* b) {
    bool eq = false;
    if (a->m_20 == b->m_20 && a->m_24 == b->m_24) eq = true;
    return !eq;
}

// BLOCKED: SpinTires.exe 0x005b4320 _FUN_005b4320 size=47
extern "C" void __cdecl FUN_005b4320(u8* base, int n) {
    u32* p = (u32*)(base + 0x50);
    if (n <= 0 || !p) return;
    do {
        p[-2] = 0;
        p[-1] = 0;
        p[0] = 0x80000000u;
        p += 0x70 / 4;
    } while (--n);
}

// ---- search / compare helpers ----

// BLOCKED: SpinTires.exe 0x008fdfb0 ?SetOrFind@PairVec@w43@@QAEHII@Z size=43
int __thiscall w43::PairVec::SetOrFind(u32 val, u32 key) {
    int n = m_count;
    if (n <= 0) return 0;
    Pair32* p = m_data;
    int i;
    for (i = 0; i < n; ++i, ++p) {
        if (p->key == key) { p->key = val; break; }
    }
    return i;
}

// BLOCKED: SpinTires.exe 0x0096c470 _FUN_0096c470@8 size=51
extern "C" int __stdcall FUN_0096c470(const w43::CmpF8* a, const w43::CmpF8* b) {
    return a->m_08 >= b->m_08;
}

// ---- large record copy / init helpers ----

// BLOCKED: SpinTires.exe 0x006e2810 ?CopyFrom@Copy70@w43@@QAEPAT12@PBT12@@Z size=195
w43::Copy70* __thiscall w43::Copy70::CopyFrom(const Copy70* src) {
    d[0] = src->d[0]; d[1] = src->d[1]; d[2] = src->d[2]; d[3] = src->d[3];
    d[4] = src->d[4]; d[5] = src->d[5]; d[6] = src->d[6]; d[7] = src->d[7];
    d[8] = src->d[8];
    w[0x12] = src->w[0x12];
    d[0x0a] = src->d[0x0a];
    w[0x16] = src->w[0x16];
    b[0x2e] = src->b[0x2e];
    b[0x2f] = src->b[0x2f];
    d[0x0c] = src->d[0x0c]; d[0x0d] = src->d[0x0d];
    d[0x0e] = src->d[0x0e]; d[0x0f] = src->d[0x0f];
    d[0x10] = src->d[0x10]; d[0x11] = src->d[0x11];
    d[0x12] = src->d[0x12]; d[0x13] = src->d[0x13];
    d[0x14] = src->d[0x14]; d[0x15] = src->d[0x15];
    d[0x16] = src->d[0x16];
    const u32* tail = &src->d[0x18];
    d[0x17] = tail[-1];
    d[0x18] = tail[0]; d[0x19] = tail[1]; d[0x1a] = tail[2]; d[0x1b] = tail[3];
    return this;
}

// BLOCKED: SpinTires.exe 0x005aa9a0 ?Reset@ResetDC@w43@@QAEXXZ size=176
void __thiscall w43::ResetDC::Reset() {
    d[0x36] = 0; d[0x35] = 0;
    d[3] = 0;
    for (int i = 4; i < 0x27; ++i) d[i] = 0;
    u32* p = &d[0x2d];
    *p = 0;
    d[6] = 0;
    u32* q = &d[0x2f];
    d[0x2e] = 3;
    d[5] = (u32)p;
    d[0x30] = (u32)q;
    *q = (u32)q;
}

// BLOCKED: SpinTires.exe 0x00787c50 ?Init787C50@BigInit@w43@@QAEPAT12@HHHHHHHHHHHHHHH@Z size=109
w43::BigInit* __thiscall w43::BigInit::Init787C50(s32 a4, s32 a8, s32 ac, s32 a10,
    s32 a14, s32 a18, s32 a1c, s32 a20, s32 a24, s32 a28, s32 a2c,
    s32 a30, s32 a34, s32 a38, s32 a3c) {
    d[0] = (u32)a10;
    d[3] = (u32)a4;
    d[1] = (u32)a8;
    d[2] = (u32)ac;
    d[4] = (u32)a14;
    d[5] = (u32)a18;
    d[6] = (u32)a1c;
    b[0x1c] = (u8)a28;
    b[0x1d] = (u8)a2c;
    b[0x1e] = (u8)a30;
    d[8] = (u32)a20;
    d[9] = (u32)a24;
    d[10] = (u32)a34;
    d[11] = (u32)a38;
    d[12] = (u32)a3c;
    return this;
}

// FUNCTION: SpinTires.exe 0x00974460 ?Init@BigInit@w43@@QAEPAT12@XZ size=103
w43::BigInit* __thiscall w43::BigInit::Init() {
    u32 hi = 0xFFFFFFFFu;
    f[4] = 1.0f;
    f[0x18] = 1.0f;
    f[0x2c] = 1.0f;
    d[6] = hi;
    f[0x40] = 1.0f;
    d[5] = hi;
    d[0x10] = 0;
    d[8] = hi;
    d[0x1a] = hi;
    d[0x19] = hi;
    d[0x24] = 0;
    d[0x1c] = hi;
    d[0x2e] = hi;
    d[0x2d] = hi;
    d[0x38] = 0;
    d[0x30] = hi;
    d[0x42] = hi;
    d[0x41] = hi;
    d[0x4c] = 0;
    d[0x44] = hi;
    return this;
}

// ---- additional x87 vector helpers ----

// FUNCTION: SpinTires.exe 0x006f23c0 ?Zero@Vec24@w43@@QAEPAU12@XZ size=76
w43::Vec24* __thiscall w43::Vec24::Zero() {
    v[0] = 0.0f;  v[1] = 0.0f;  v[2] = 0.0f;  v[3] = 0.0f;
    v[4] = 0.0f;  v[5] = 0.0f;  v[6] = 0.0f;  v[7] = 0.0f;
    v[8] = 0.0f;  v[9] = 0.0f;  v[10] = 0.0f; v[11] = 0.0f;
    v[12] = 0.0f; v[13] = 0.0f; v[14] = 0.0f; v[15] = 0.0f;
    v[16] = 0.0f; v[17] = 0.0f; v[18] = 0.0f; v[19] = 0.0f;
    v[20] = 0.0f; v[21] = 0.0f; v[22] = 0.0f; v[23] = 0.0f;
    return this;
}

// FUNCTION: SpinTires.exe 0x005dbad0 ?Dot3Plus@Vec4Ex@w43@@QAEXPAMPBU12@@Z size=36
void __thiscall w43::Vec4Ex::Dot3Plus(float* out, const Vec4Ex* rhs) {
    *out = rhs->v[1] * v[1] + rhs->v[0] * v[0] + rhs->v[2] * v[2] + v[3];
}

// FUNCTION: SpinTires.exe 0x005a4540 ?ScaleRows@Rows3x4@w43@@QAEXPBMPBU12@@Z size=141
void __thiscall w43::Rows3x4::ScaleRows(const float* scale, const Rows3x4* src) {
    {
        float s = scale[0];
        m[0] = src->m[0] * s; m[1] = src->m[1] * s;
        m[2] = src->m[2] * s; m[3] = src->m[3] * s;
    }
    {
        float s = scale[0];
        m[4] = src->m[4] * s; m[5] = src->m[5] * s;
        m[6] = src->m[6] * s; m[7] = src->m[7] * s;
    }
    {
        float s = scale[0];
        m[8] = src->m[8] * s; m[9] = src->m[9] * s;
        m[10] = src->m[10] * s; m[11] = src->m[11] * s;
    }
}

// ---- small record constructors returning `this` ----

static __forceinline void w43_zero_floats(float* p, int n) {
    for (int i = 0; i < n; ++i) p[i] = 0.0f;
}

// BLOCKED: SpinTires.exe 0x007f9590 ?Init9590@CtorBlob@w43@@QAEPAT12@H@Z size=25
w43::CtorBlob* __thiscall w43::CtorBlob::Init9590(s32) {
    d[2] = 0x00c0585cu;
    d[0] = 0x00c0da9cu;
    d[2] = 0x00c0da8cu;
    return this;
}

// FUNCTION: SpinTires.exe 0x005b6970 ?Init6970@CtorBlob@w43@@QAEPAT12@HH@Z size=34
w43::CtorBlob* __thiscall w43::CtorBlob::Init6970(s32 a, s32 b) {
    w[3] = 1;
    d[0] = 0x00bf137cu;
    d[2] = (u32)a;
    d[3] = (u32)b;
    return this;
}

// BLOCKED: SpinTires.exe 0x006ed750 ?InitED750@CtorBlob@w43@@QAEPAT12@HE@Z size=56
w43::CtorBlob* __thiscall w43::CtorBlob::InitED750(s32 a, u8 byteVal) {
    w[3] = 1;
    d[2] = 0;
    d[3] = (u32)a;
    d[4] = 0x00bf5f2cu;
    d[0] = 0x00bf6088u;
    d[4] = 0x00bf6068u;
    b[0x14] = 0;
    b[0x15] = byteVal;
    return this;
}

// FUNCTION: SpinTires.exe 0x007fcb70 ?InitFCB70@CtorBlob@w43@@QAEPAT12@XZ size=31
w43::CtorBlob* __thiscall w43::CtorBlob::InitFCB70() {
    f[2] = 0.0f;
    f[3] = 0.0f;
    w[3] = 1;
    f[4] = 1.0f;
    d[0] = 0x00c0da7cu;
    return this;
}

// BLOCKED: SpinTires.exe 0x007fdbb0 ?InitFDBB0@CtorBlob@w43@@QAEPAT12@XZ size=38
w43::CtorBlob* __thiscall w43::CtorBlob::InitFDBB0() {
    w[3] = 1;
    d[0] = 0x00c0db20u;
    d[2] = 0;
    d[3] = 0;
    d[4] = 0x80000000u;
    f[5] = 0.0f;
    return this;
}

// BLOCKED: SpinTires.exe 0x007ff200 ?InitFF200@CtorBlob@w43@@QAEPAT12@XZ size=41
w43::CtorBlob* __thiscall w43::CtorBlob::InitFF200() {
    w[3] = 1;
    d[0] = 0x00c0dbe8u;
    d[4] = 0;
    d[5] = 0;
    d[6] = 0x80000000u;
    w43_zero_floats(&f[2], 2);
    return this;
}

// BLOCKED: SpinTires.exe 0x0097b810 ?Init7B810@CtorBlob@w43@@QAEPAT12@XZ size=46
w43::CtorBlob* __thiscall w43::CtorBlob::Init7B810() {
    d[4] = 0;
    d[5] = 0;
    d[6] = 0x80000000u;
    u16 mask = 0xffff;
    w43_zero_floats(&f[0], 4);
    w[0x0e] = mask;
    w[0x0f] = mask;
    return this;
}

// BLOCKED: SpinTires.exe 0x007ff5d0 ?InitFF5D0@CtorBlob@w43@@QAEPAT12@XZ size=60
w43::CtorBlob* __thiscall w43::CtorBlob::InitFF5D0() {
    w[3] = 1;
    d[0] = 0x00c0dbfcu;
    u32 hi = 0x80000000u;
    d[7] = 0;
    d[8] = 0;
    d[9] = hi;
    d[10] = 0;
    d[11] = 0;
    d[12] = hi;
    w43_zero_floats(&f[2], 5);
    return this;
}

// FUNCTION: SpinTires.exe 0x005aa5b0 ?Pack@TaggedPair@w43@@QAEXHPAI@Z size=26
void __thiscall w43::TaggedPair::Pack(s32 a, u32* b) {
    b[1] &= ~1u;
    m_04 = (u32)a | 1u;
    *(u32*)((char*)this + a) = (u32)a;
}

// FUNCTION: SpinTires.exe 0x005bee80 ?GetPair@TablePtr@w43@@QAE_KH@Z size=20
unsigned __int64 __thiscall w43::TablePtr::GetPair(int i) {
    const char* p = m_ptr + (i << 4);
    return *(const unsigned __int64*)(p + 8);
}

// FUNCTION: SpinTires.exe 0x009734b0 _FUN_009734b0 size=25
extern "C" int __cdecl FUN_009734b0(const w43::Cmp14Ptr* a, const w43::Cmp14Ptr* b) {
    return a->m_ptr->m_14 < b->m_ptr->m_14;
}

// ---- small record / copy helpers ----

// FUNCTION: SpinTires.exe 0x005acaa0 ?Init@Init18@w43@@QAEXHH@Z size=23
void __thiscall w43::Init18::Init(s32 a, s32 b) {
    m_00 = 0x18;
    m_10 = a;
    m_14 = b;
}

// BLOCKED: SpinTires.exe 0x006fbfb0 ?Copy8@Copy40C@w43@@QAEXPAX@Z size=24
void __thiscall w43::Copy40C::Copy8(void* out) {
    u32 a = m_40c;
    u32* p = (u32*)out;
    u32 b = m_410;
    p[0] = a;
    p[1] = b;
}

// BLOCKED: SpinTires.exe 0x005dd370 ?Copy24From@Copy24@w43@@QAEPAU12@PBU12@@Z size=47
w43::Copy24* __thiscall w43::Copy24::Copy24From(const Copy24* src) {
    m_08 = src->m_08;
    m_0c = src->m_0c;
    m_10 = src->m_10;
    m_14 = src->m_14;
    m_18 = src->m_18;
    m_1c = src->m_1c;
    return this;
}

// FUNCTION: SpinTires.exe 0x00968400 ?CopyFrom@Copy37@w43@@QAEXPBUCopy37Src@2@@Z size=60
void __thiscall w43::Copy37::CopyFrom(const Copy37Src* src) {
    m_50 = src->m_00;
    m_54 = src->m_04;
    m_58 = src->m_08;
    m_60 = src->m_10;
    m_64 = src->m_14;
    m_68 = src->m_18;
    m_6c = src->m_1c;
    m_70 = src->m_20;
    m_74 = src->m_24;
}

// FUNCTION: SpinTires.exe 0x007fc8b0 ?CopyFrom@Copy18@w43@@QAEPAU12@PBU12@@Z size=49
w43::Copy18* __thiscall w43::Copy18::CopyFrom(const Copy18* src) {
    m_04 = src->m_04;
    m_06 = src->m_06;
    m_08 = src->m_08;
    m_0c = src->m_0c;
    m_10 = src->m_10;
    m_11 = src->m_11;
    return this;
}

// FUNCTION: SpinTires.exe 0x005baf40 ?Splat1@Vec4@w43@@QAEXPBM@Z size=29
// FUNCTION: SpinTires.exe 0x005baf60 ?Splat2@Vec4@w43@@QAEXPBM@Z size=29
#define W43_SPLAT_DEF(VA, METHOD, OFF)                                        \
    /* FUNCTION: SpinTires.exe VA ?METHOD@Vec4@w43@@QAEXPBM@Z size=29 */       \
    void __thiscall w43::Vec4::METHOD(const float* src) {                      \
        float t = src[OFF];                                                   \
        v[0] = t; v[1] = t; v[2] = t; v[3] = t;                               \
    }
W43_SPLAT_DEF(0x005baf40, Splat1, 1)
W43_SPLAT_DEF(0x005baf60, Splat2, 2)

// FUNCTION: SpinTires.exe 0x007e88f0 _FUN_007e88f0 size=125
extern "C" int __cdecl FUN_007e88f0(const void* p) {
    if (p == (const void*)0x0072efe0) return 1;
    if (p == (const void*)0x00723560) return 2;
    if (p == (const void*)0x007319e0) return 3;
    if (p == (const void*)0x00730640) return 4;
    if (p == (const void*)0x0071b7c0) return 5;
    if (p == (const void*)0x006fcac0) return 6;
    if (p == (const void*)0x00712890) return 7;
    if (p == (const void*)0x00701950) return 8;
    return p == (const void*)0x0071e730 ? 9 : 0;
}

// FUNCTION: SpinTires.exe 0x005ce010 @FUN_005ce010@4 size=32
extern "C" bool __fastcall FUN_005ce010(char* p) {
    for (;;) {
        char c = *p;
        if (!c) return 0;
        if (c <= 0x20 || c == '=' || c == ';') return 1;
        ++p;
    }
}

// FUNCTION: SpinTires.exe 0x006f6710 _FUN_006f6710 size=127
extern "C" void __cdecl FUN_006f6710(float* a, const float* s, const float* b) {
    float s0 = s[0];
    a[0] += b[0] * s0; a[1] += b[1] * s0;
    a[2] += b[2] * s0; a[3] += b[3] * s0;
    float s1 = s[1];
    a[4] += b[4] * s1; a[5] += b[5] * s1;
    a[6] += b[6] * s1; a[7] += b[7] * s1;
}

// BLOCKED: SpinTires.exe 0x006f6d20 _FUN_006f6d20 size=180
extern "C" void __cdecl FUN_006f6d20(float* a, const float* s, const float* b) {
    float s0 = s[0];
    a[0] += b[0] * s0; a[1] += b[1] * s0;
    a[2] += b[2] * s0; a[3] += b[3] * s0;
    float s1 = s[1];
    a[4] += s1 * b[4]; a[5] += b[5] * s1;
    a[6] += b[6] * s1; a[7] += b[7] * s1;
    float s2 = s[2];
    a[8] += b[8] * s2; a[9] += b[9] * s2;
    a[10] += b[10] * s2; a[11] += b[11] * s2;
}
