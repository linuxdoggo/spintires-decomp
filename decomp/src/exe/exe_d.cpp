#include "exe/exe_d.h"

// ===========================================================================
// SpinTires.exe 0x00460000..0x0047ffff (unit exe/exe_d).
// Blocked (LTCG custom-register ABI, documented per wave conventions):
//   0x00460070 (54B) / 0x004606a0 (51B) / 0x00460790 (57B) / 0x00460ba0 (60B):
//     /GL copy loops with the destination pointer in EAX (read-before-write
//     at the first `mov [eax]`/`sub eax,0x20`), count/end in ECX/EDX.
//   0x00467230 / 0x00468130 / 0x00468430 / 0x00468670 / 0x004686f0 (36B):
//     copy_8 loop with count in ECX (read-before-write at `dec ecx`),
//     source in EDX, destination from [esp+4].
//   0x0046eaa0 / 0x0046efa0 (29B): copy_4 forward, end in ECX, source in EDX.
//   0x0046f030 (32B): copy_4, destination in EAX (read-before-write).
//   0x0046f0e0 (33B): copy_4 backward, source-end ECX / dest-end EAX inputs.
//   0x0046f110 (36B): copy_4 with null-destination check, destination in EAX.
//   0x004734b0 (52B) / 0x00473920 (54B): copy_16 loop, count ECX, src EDX,
//     destination in EAX.
//   0x00473590 (47B) / 0x004736f0 (50B) / 0x00473890 (51B): copy_16
//     forward/backward, end in EDX, destination in EAX.
//   0x0047e010 (39B): find loop with the 8-byte key in ECX and end pointer
//     in EDX (both read-before-write), cdecl ret.
//   0x004617b0 (53B): lerp helper, src in EDX + base in ECX (both
//     read-before-write) with cdecl ret (no stack cleanup for 2 stack args).
//   0x0046f160 (51B): scale-by-reciprocal with destination pointer in EAX
//     (read-before-write at `fstps (%eax)`), ret 4 with one stack arg.
//   0x00473aa0 (13B): float store to [eax+0xac] with EAX as input
//     (read-before-write), ret 4 with one stack arg.
//   0x004613f0 (104B): quaternion sign-flip/copy; the non-negative path
//     copies 2x8-byte blocks through a pointer-difference loop
//     (`sub edx,eax; mov esi,[edx+eax]` with a constant trip count of 2
//     kept as a real loop — LTCG loop-carried shape; single-TU MSVC unrolls
//     constant-trip loops into straight-line moves).
// Near-matches (single-TU /GL residue, see per-function comments):
//   ?qdot@Vec4ExeD (0x00461200, 68B): x87 field-load hoist order.
//   ?dist2@Vec4ExeD (0x00461460, 99B): `and esp,-16` frame realignment.
//   ?copy48@S48_00461660/6c0 (0x00461660/0x004616c0, 82/81B): mid-copy
//     pointer rebasing (`add eax,0x20; add ecx,0x20` at the 8-element
//     boundary) that single-TU MSVC always rewrites into base+disp addressing.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00467870 @FUN_00467870@4 size=9
extern "C" int __fastcall FUN_00467870(exe_d::S_00467870* self) {
    return self->m_1c == 0;
}

// FUNCTION: SpinTires.exe 0x00467990 @FUN_00467990@4 size=9
extern "C" int __fastcall FUN_00467990(exe_d::S_00467990* self) {
    return self->m_1c == 0;
}

// FUNCTION: SpinTires.exe 0x00469c90 _FUN_00469c90 size=9
// RELOC: 0x1 DIR32 _g_exe_d_00CCE2D4
extern "C" void* __cdecl FUN_00469c90(void) {
    return (u8*)g_exe_d_00CCE2D4 + 8;
}

// FUNCTION: SpinTires.exe 0x00469ca0 _FUN_00469ca0 size=9
// RELOC: 0x1 DIR32 _g_exe_d_00CCE2D4
extern "C" void* __cdecl FUN_00469ca0(void) {
    return (u8*)g_exe_d_00CCE2D4 + 4;
}

// FUNCTION: SpinTires.exe 0x0046c8a0 _FUN_0046c8a0 size=9
// RELOC: 0x1 DIR32 _g_exe_d_00CCF2E4
extern "C" void* __cdecl FUN_0046c8a0(void) {
    return (u8*)g_exe_d_00CCF2E4 + 8;
}

// FUNCTION: SpinTires.exe 0x0046ddd0 _FUN_0046ddd0 size=9
// RELOC: 0x1 DIR32 _g_exe_d_00CCF2E4
extern "C" void* __cdecl FUN_0046ddd0(void) {
    return (u8*)g_exe_d_00CCF2E4 + 4;
}

// FUNCTION: SpinTires.exe 0x00469010 _FUN_00469010 size=12
// RELOC: 0x4 DIR32 _g_exe_d_00CCF308
extern "C" int __cdecl FUN_00469010(void) {
    return g_exe_d_00CCF308 == 0;
}

// FUNCTION: SpinTires.exe 0x00468b20 _FUN_00468b20 size=15
// RELOC: 0x1 DIR32 _g_exe_d_00CCE2B4
// RELOC: 0x7 DIR32 _g_exe_d_00CCE2B0
extern "C" int __cdecl FUN_00468b20(void) {
    return (g_exe_d_00CCE2B4 - g_exe_d_00CCE2B0) >> 2;
}

// FUNCTION: SpinTires.exe 0x00468b30 _FUN_00468b30 size=20
// RELOC: 0x1 DIR32 _g_exe_d_00CCE2B4
// RELOC: 0x7 DIR32 _g_exe_d_00CCE2B0
extern "C" int __cdecl FUN_00468b30(void) {
    return ((g_exe_d_00CCE2B4 - g_exe_d_00CCE2B0) & 0xfffffffc) == 0;
}

// FUNCTION: SpinTires.exe 0x0046fa50 @FUN_0046fa50@4 size=10
extern "C" int __fastcall FUN_0046fa50(exe_d::SpanC10* self) {
    return (self->m_10 - self->m_0c) >> 4;
}

// FUNCTION: SpinTires.exe 0x0046fbc0 @FUN_0046fbc0@4 size=10
extern "C" int __fastcall FUN_0046fbc0(exe_d::SpanC10* self) {
    return (self->m_10 - self->m_0c) >> 2;
}

// FUNCTION: SpinTires.exe 0x00461fd0 @FUN_00461fd0@4 size=10
extern "C" int __fastcall FUN_00461fd0(exe_d::SpanC10* self) {
    return (self->m_10 - self->m_0c) >> 3;
}

// FUNCTION: SpinTires.exe 0x00479990 @FUN_00479990@4 size=10
extern "C" int __fastcall FUN_00479990(exe_d::SpanC10* self) {
    return (self->m_10 - self->m_0c) >> 5;
}

// FUNCTION: SpinTires.exe 0x0047a460 @FUN_0047a460@4 size=10
extern "C" int __fastcall FUN_0047a460(exe_d::SpanC10* self) {
    return (self->m_10 - self->m_0c) >> 2;
}

// FUNCTION: SpinTires.exe 0x004678a0 @FUN_004678a0@4 size=23
extern "C" void __fastcall FUN_004678a0(exe_d::S_004678a0* self) {
    u32 n = self->m_1c;
    if (n != 0) {
        self->m_1c = n - 1;
        if (n - 1 == 0) {
            self->m_18 = 0;
        }
    }
}

// FUNCTION: SpinTires.exe 0x00467a60 @FUN_00467a60@4 size=23
extern "C" void __fastcall FUN_00467a60(exe_d::S_00467a60* self) {
    u32 n = self->m_1c;
    if (n != 0) {
        self->m_1c = n - 1;
        if (n - 1 == 0) {
            self->m_18 = 0;
        }
    }
}

// FUNCTION: SpinTires.exe 0x004696c0 _FUN_004696c0 size=24
// RELOC: 0x2 DIR32 _g_exe_d_00CCE2B0
// RELOC: 0xe DIR32 _g_exe_d_00CCE2B8
extern "C" int __cdecl FUN_004696c0(void) {
    s32* begin = (s32*)g_exe_d_00CCE2B0;
    if (begin == 0) {
        return 0;
    }
    return (s32*)g_exe_d_00CCE2B8 - begin;
}

// FUNCTION: SpinTires.exe 0x00474480 _FUN_00474480 size=30
// RELOC: 0x2 DIR32 _g_exe_d_00CCE358
// RELOC: 0x8 DIR32 _g_exe_d_00CCE354
extern "C" int __cdecl FUN_00474480(void) {
    return (g_exe_d_00CCE358 - g_exe_d_00CCE354) / 48;
}

// FUNCTION: SpinTires.exe 0x00474850 _FUN_00474850 size=35
// RELOC: 0x2 DIR32 _g_exe_d_00CCE358
// RELOC: 0x8 DIR32 _g_exe_d_00CCE354
extern "C" int __cdecl FUN_00474850(void) {
    return ((g_exe_d_00CCE358 - g_exe_d_00CCE354) / 48) == 0;
}

// FUNCTION: SpinTires.exe 0x00475070 _FUN_00475070 size=36
// RELOC: 0x1 DIR32 _g_exe_d_00CCE354
// RELOC: 0xc DIR32 _g_exe_d_00CCE35C
extern "C" int __cdecl FUN_00475070(void) {
    int begin = g_exe_d_00CCE354;
    if (begin == 0) {
        return begin;
    }
    return (g_exe_d_00CCE35C - begin) / 48;
}

// FUNCTION: SpinTires.exe 0x00479d70 @FUN_00479d70@4 size=31
extern "C" int __fastcall FUN_00479d70(exe_d::Cap_0c14* self) {
    int base = self->m_0c;
    if (base == 0) {
        return base;
    }
    return (self->m_14 - base) / 40;
}

// FUNCTION: SpinTires.exe 0x00479f80 @FUN_00479f80@4 size=31
extern "C" int __fastcall FUN_00479f80(exe_d::Cap_0c14* self) {
    int base = self->m_0c;
    if (base == 0) {
        return base;
    }
    return (self->m_14 - base) / 9776;
}

// FUNCTION: SpinTires.exe 0x0047a220 @FUN_0047a220@4 size=31
extern "C" int __fastcall FUN_0047a220(exe_d::Cap_0c14* self) {
    int base = self->m_0c;
    if (base == 0) {
        return base;
    }
    return (self->m_14 - base) / 36;
}

// FUNCTION: SpinTires.exe 0x00479ab0 @FUN_00479ab0@4 size=33
extern "C" int __fastcall FUN_00479ab0(exe_d::Cap_0c14* self) {
    int base = self->m_0c;
    if (base == 0) {
        return base;
    }
    return (self->m_14 - base) / 60;
}

// FUNCTION: SpinTires.exe 0x0047ff40 @FUN_0047ff40@4 size=30
extern "C" int __fastcall FUN_0047ff40(exe_d::Cap_0c14* self) {
    int base = self->m_0c;
    if (base == 0) {
        return base;
    }
    return (self->m_14 - base) / 9;
}

// FUNCTION: SpinTires.exe 0x0047e720 _FUN_0047e720@8 size=28
// RELOC: 0x1 DIR32 _g_exe_d_00CCC4AC
extern "C" void __stdcall FUN_0047e720(s32 a, s32 b) {
    u8* p = (u8*)g_exe_d_00CCC4AC;
    *(s32*)(p + 0xe0) = a;
    *(s32*)(p + 0xe4) = b;
}

// FUNCTION: SpinTires.exe 0x0046b290 @FUN_0046b290@4 size=69
// RELOC: 0x1b DIR32 _g_exe_d_00CCE2D4
extern "C" void __fastcall FUN_0046b290(exe_d::RbNode11g* node) {
    exe_d::RbNode11g* right = node->m_right;
    node->m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = node;
    }
    right->m_parent = node->m_parent;
    exe_d::RbNode11g* head = (exe_d::RbNode11g*)g_exe_d_00CCE2D4;
    if (node == head->m_parent) {
        head->m_parent = right;
        right->m_left = node;
        node->m_parent = right;
        return;
    }
    exe_d::RbNode11g* parent = node->m_parent;
    if (node == parent->m_left) {
        parent->m_left = right;
    } else {
        parent->m_right = right;
    }
    right->m_left = node;
    node->m_parent = right;
}

// FUNCTION: SpinTires.exe 0x0046b2e0 @FUN_0046b2e0@4 size=73
// RELOC: 0x1b DIR32 _g_exe_d_00CCE2D4
extern "C" void __fastcall FUN_0046b2e0(exe_d::RbNode11g* node) {
    exe_d::RbNode11g* left = node->m_left;
    node->m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = node;
    }
    left->m_parent = node->m_parent;
    exe_d::RbNode11g* head = (exe_d::RbNode11g*)g_exe_d_00CCE2D4;
    if (node == head->m_parent) {
        head->m_parent = left;
        left->m_right = node;
        node->m_parent = left;
        return;
    }
    exe_d::RbNode11g* parent = node->m_parent;
    if (node == parent->m_right) {
        parent->m_right = left;
    } else {
        parent->m_left = left;
    }
    left->m_right = node;
    node->m_parent = left;
}

// FUNCTION: SpinTires.exe 0x0046dd80 @FUN_0046dd80@4 size=69
// RELOC: 0x1b DIR32 _g_exe_d_00CCF2E4
extern "C" void __fastcall FUN_0046dd80(exe_d::RbNode1dh* node) {
    exe_d::RbNode1dh* right = node->m_right;
    node->m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = node;
    }
    right->m_parent = node->m_parent;
    exe_d::RbNode1dh* head = (exe_d::RbNode1dh*)g_exe_d_00CCF2E4;
    if (node == head->m_parent) {
        head->m_parent = right;
        right->m_left = node;
        node->m_parent = right;
        return;
    }
    exe_d::RbNode1dh* parent = node->m_parent;
    if (node == parent->m_left) {
        parent->m_left = right;
    } else {
        parent->m_right = right;
    }
    right->m_left = node;
    node->m_parent = right;
}

// FUNCTION: SpinTires.exe 0x0046dde0 @FUN_0046dde0@4 size=73
// RELOC: 0x1b DIR32 _g_exe_d_00CCF2E4
extern "C" void __fastcall FUN_0046dde0(exe_d::RbNode1dh* node) {
    exe_d::RbNode1dh* left = node->m_left;
    node->m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = node;
    }
    left->m_parent = node->m_parent;
    exe_d::RbNode1dh* head = (exe_d::RbNode1dh*)g_exe_d_00CCF2E4;
    if (node == head->m_parent) {
        head->m_parent = left;
        left->m_right = node;
        node->m_parent = left;
        return;
    }
    exe_d::RbNode1dh* parent = node->m_parent;
    if (node == parent->m_right) {
        parent->m_right = left;
    } else {
        parent->m_left = left;
    }
    left->m_right = node;
    node->m_parent = left;
}

namespace exe_d {

// FUNCTION: SpinTires.exe 0x00461780 ?at@S_00461780@exe_d@@QAEPAHH@Z size=10
int* S_00461780::at(int i) {
    return (int*)this + i;
}

// FUNCTION: SpinTires.exe 0x00461630 ?slot@S_00461630@exe_d@@QAEPAXH@Z size=12
void* S_00461630::slot(int i) {
    return (char*)this + i * 0x10;
}

// FUNCTION: SpinTires.exe 0x00461730 ?slot@S_00461730@exe_d@@QAEPAXH@Z size=12
void* S_00461730::slot(int i) {
    return (char*)this + i * 0x10;
}

// FUNCTION: SpinTires.exe 0x00461770 ?getf@S_00461770@exe_d@@QAEXPAM@Z size=12
void S_00461770::getf(float* out) {
    *out = m_f0c;
}

// FUNCTION: SpinTires.exe 0x004611e0 ?at2@S_004611e0@exe_d@@QAEPAIHH@Z size=17
u32* S_004611e0::at2(int x, int y) {
    return &m_grid[y][x];
}

// FUNCTION: SpinTires.exe 0x00461640 ?at2@S_00461640@exe_d@@QAEPAIHH@Z size=17
u32* S_00461640::at2(int x, int y) {
    return &m_grid[y][x];
}

// FUNCTION: SpinTires.exe 0x0047e690 ?clear@S_0047e690@exe_d@@QAEPAXXZ size=13
void* S_0047e690::clear() {
    u8* p = (u8*)this;
    p[0x100] = 0;
    p[0] = 0;
    return p;
}

// FUNCTION: SpinTires.exe 0x00461a00 ?clear@S_00461a00@exe_d@@QAEPAXXZ size=19
void* S_00461a00::clear() {
    u8* p = (u8*)this;
    *(u16*)p = 0xFFFF;
    p[2] = 0;
    p[3] = 0;
    return p;
}

// FUNCTION: SpinTires.exe 0x00461fe0 ?check@S_00461fe0@exe_d@@QAE_NXZ size=15
bool S_00461fe0::check() {
    return ((m_10 - m_0c) & 0xfffffff8) == 0;
}

// FUNCTION: SpinTires.exe 0x00461750 ?set@S_00461750@exe_d@@QAEPAXE@Z size=11
void* S_00461750::set(u8 v) {
    u8* p = (u8*)this;
    p[0] = v;
    return p;
}

// ---- vec4 float ops (x87; unit compiled without /arch:SSE2, /fp:precise) ----

// FUNCTION: SpinTires.exe 0x00461580 ?add@Vec4ExeD@exe_d@@QAEXPAM@Z size=40
void Vec4ExeD::add(float* v) {
    m[0] += v[0];
    m[1] += v[1];
    m[2] += v[2];
    m[3] += v[3];
}

// FUNCTION: SpinTires.exe 0x00461600 ?sub@Vec4ExeD@exe_d@@QAEXPAM0@Z size=44
void Vec4ExeD::sub(float* a, float* b) {
    m[0] = a[0] - b[0];
    m[1] = a[1] - b[1];
    m[2] = a[2] - b[2];
    m[3] = a[3] - b[3];
}

// FUNCTION: SpinTires.exe 0x004614d0 ?msub@Vec4ExeD@exe_d@@QAEXPAM0@Z size=70
void Vec4ExeD::msub(float* a, float* b) {
    float s = a[0];
    m[0] -= s * b[0];
    m[1] -= s * b[1];
    m[2] -= s * b[2];
    m[3] -= s * b[3];
}

// FUNCTION: SpinTires.exe 0x00461530 ?fma@Vec4ExeD@exe_d@@QAEXPAM00@Z size=74
void Vec4ExeD::fma(float* a, float* b, float* c) {
    float s = c[0];
    m[0] = a[0] - b[0] * s;
    m[1] = a[1] - b[1] * s;
    m[2] = a[2] - b[2] * s;
    m[3] = a[3] - b[3] * s;
}

// FUNCTION: SpinTires.exe 0x004615b0 ?cross@Vec4ExeD@exe_d@@QAEXPAM0@Z size=78
void Vec4ExeD::cross(float* a, float* b) {
    float x = a[2] * b[0] - a[0] * b[2];
    float y = a[0] * b[1] - a[1] * b[0];
    m[0] = a[1] * b[2] - a[2] * b[1];
    m[1] = x;
    m[2] = y;
    m[3] = 0.0f;
}

// Residue: target `fld st, dword ptr [ecx]` vs base `fld st, dword ptr [ecx+0x4]` (register/schedule: x87 evaluation order).
// FUNCTION: SpinTires.exe 0x00461200 ?qdot@Vec4ExeD@exe_d@@QAEXPAM@Z size=68
// RELOC: 0x18 DIR32 _g_exe_d_00C56D58
// Residual diff (78.1%): the target hoists the m[0] field load before m[1]
// (flds (%ecx) first); single-TU MSVC hoists m[1] first regardless of the
// accumulation spelling (+=, =r+X, =X+r, loops and float locals all tested).
// Suspected /GL whole-program scheduling residue; instruction sequence and
// square order otherwise identical.
void Vec4ExeD::qdot(float* out) {
    float r = (float)(m[0] * m[0] + g_exe_d_00C56D58);
    r += m[1] * m[1];
    r += m[2] * m[2];
    r += m[3] * m[3];
    *out = r;
}

// Residue: target `and esp, 0xfffffff0` vs base `<nop>` (FP/frame/EH: aligned frame).
// FUNCTION: SpinTires.exe 0x00461460 ?dist2@Vec4ExeD@exe_d@@QAEXPAM0@Z size=99
// RELOC: 0x3f DIR32 _g_exe_d_00C56D58
// Residual diff (94.8%): the target realigns the frame (`and esp,-16; sub
// esp,0x20`) and uses [esp+0xc..0x18] local slots; single-TU MSVC emits a
// plain ebp frame (`sub esp,8`, [ebp-..]/arg-slot locals) with an otherwise
// instruction-identical body. The realignment trigger (align(8)/(16) arrays,
// live/dead double locals, /fp:strict) was not reproducible single-TU;
// suspected /GL frame-layout residue.
#pragma optimize("y", off)
void Vec4ExeD::dist2(float* out, float* rhs) {
    float a = m[0] - rhs[0];
    float b = m[1] - rhs[1];
    float c = m[2] - rhs[2];
    float r = (float)(a * a + g_exe_d_00C56D58);
    r += b * b;
    r += c * c;
    *out = r;
}
#pragma optimize("y", on)

// ---- 0x30-byte block copies ----

// Residue: target `add eax, 0x20` vs base `mov [ecx+0x20], edx` after `mov edx, [eax+0x20]` (register/schedule: unroller rebase); base param mangles PAU12@@Z vs target PAU1@ (referent).
// FUNCTION: SpinTires.exe 0x00461660 ?copy48@S48_00461660@exe_d@@QAEXPAU1@@Z size=82
// Residual diff: the target rebases both pointers mid-copy (`add eax,0x20;
// add ecx,0x20` around the 9th dword: load via old+0x20, store via new+0x00).
// Single-TU MSVC rewrites every spelling (explicit 12 assignments, 8+4
// two-loop, pointer-reference chunk helper, while(n>=8) peel) into straight
// base+disp pairs without the adds — suspected /GL unroller residue.
void S48_00461660::copy48(S48_00461660* s) {
    u32* d = m_d;
    const u32* p = s->m_d;
    for (int i = 0; i < 8; i++) {
        d[i] = p[i];
    }
    d += 8;
    p += 8;
    for (int i = 0; i < 4; i++) {
        d[i] = p[i];
    }
}

// Residue: target `add ecx, 0x20` vs base `mov [eax+0x1c], edx` after `mov edx, [ecx+0x1c]` (register/schedule: unroller rebase); base param mangles PAU12@@Z vs target PAU1@ (referent).
// FUNCTION: SpinTires.exe 0x004616c0 ?copy48@S48_004616c0@exe_d@@QAEPAU1@PAU1@@Z size=81
// Residual diff: same mid-copy source-pointer rebase (`add ecx,0x20` after
// the 8th element's load, its store still via [eax+0x1c]) — /GL unroller
// residue as with 0x00461660.
S48_004616c0* S48_004616c0::copy48(S48_004616c0* s) {
    u32* d = m_d;
    const u32* p = s->m_d;
    for (int i = 0; i < 8; i++) {
        d[i] = p[i];
    }
    d += 8;
    p += 8;
    for (int i = 0; i < 4; i++) {
        d[i] = p[i];
    }
    return this;
}

// ---- RB-tree rotates (tree argument; head at tree+0x18) ----

// FUNCTION: SpinTires.exe 0x004668d0 ?lrotate@RbNode15a@exe_d@@QAEXPAURbTree46@2@@Z size=76
void RbNode15a::lrotate(RbTree46* tree) {
    RbNode15a* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    RbNode15a* head = (RbNode15a*)tree->m_myhead;
    if (this == head->m_parent) {
        head->m_parent = right;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = right;
    } else {
        m_parent->m_right = right;
    }
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x00466940 ?rrotate@RbNode15a@exe_d@@QAEXPAURbTree46@2@@Z size=80
void RbNode15a::rrotate(RbTree46* tree) {
    RbNode15a* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    RbNode15a* head = (RbNode15a*)tree->m_myhead;
    if (this == head->m_parent) {
        head->m_parent = left;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = left;
    } else {
        m_parent->m_left = left;
    }
    left->m_right = this;
    m_parent = left;
}

// FUNCTION: SpinTires.exe 0x0046d230 ?lrotate@RbNode15b@exe_d@@QAEXPAURbTree46@2@@Z size=76
void RbNode15b::lrotate(RbTree46* tree) {
    RbNode15b* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    RbNode15b* head = (RbNode15b*)tree->m_myhead;
    if (this == head->m_parent) {
        head->m_parent = right;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = right;
    } else {
        m_parent->m_right = right;
    }
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x0046d290 ?rrotate@RbNode15b@exe_d@@QAEXPAURbTree46@2@@Z size=80
void RbNode15b::rrotate(RbTree46* tree) {
    RbNode15b* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    RbNode15b* head = (RbNode15b*)tree->m_myhead;
    if (this == head->m_parent) {
        head->m_parent = left;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = left;
    } else {
        m_parent->m_left = left;
    }
    left->m_right = this;
    m_parent = left;
}

// FUNCTION: SpinTires.exe 0x0046d670 ?lrotate@RbNode15c@exe_d@@QAEXPAURbTree46@2@@Z size=76
void RbNode15c::lrotate(RbTree46* tree) {
    RbNode15c* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    RbNode15c* head = (RbNode15c*)tree->m_myhead;
    if (this == head->m_parent) {
        head->m_parent = right;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = right;
    } else {
        m_parent->m_right = right;
    }
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x0046d6c0 ?rrotate@RbNode15c@exe_d@@QAEXPAURbTree46@2@@Z size=80
void RbNode15c::rrotate(RbTree46* tree) {
    RbNode15c* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    RbNode15c* head = (RbNode15c*)tree->m_myhead;
    if (this == head->m_parent) {
        head->m_parent = left;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = left;
    } else {
        m_parent->m_left = left;
    }
    left->m_right = this;
    m_parent = left;
}

// FUNCTION: SpinTires.exe 0x00472470 ?lrotate@RbNode15d@exe_d@@QAEXPAURbTree46@2@@Z size=76
void RbNode15d::lrotate(RbTree46* tree) {
    RbNode15d* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    RbNode15d* head = (RbNode15d*)tree->m_myhead;
    if (this == head->m_parent) {
        head->m_parent = right;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = right;
    } else {
        m_parent->m_right = right;
    }
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x004724d0 ?rrotate@RbNode15d@exe_d@@QAEXPAURbTree46@2@@Z size=80
void RbNode15d::rrotate(RbTree46* tree) {
    RbNode15d* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    RbNode15d* head = (RbNode15d*)tree->m_myhead;
    if (this == head->m_parent) {
        head->m_parent = left;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = left;
    } else {
        m_parent->m_left = left;
    }
    left->m_right = this;
    m_parent = left;
}

// FUNCTION: SpinTires.exe 0x004728e0 ?lrotate@RbNode15e@exe_d@@QAEXPAURbTree46@2@@Z size=76
void RbNode15e::lrotate(RbTree46* tree) {
    RbNode15e* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    RbNode15e* head = (RbNode15e*)tree->m_myhead;
    if (this == head->m_parent) {
        head->m_parent = right;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = right;
    } else {
        m_parent->m_right = right;
    }
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x00472940 ?rrotate@RbNode15e@exe_d@@QAEXPAURbTree46@2@@Z size=80
void RbNode15e::rrotate(RbTree46* tree) {
    RbNode15e* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    RbNode15e* head = (RbNode15e*)tree->m_myhead;
    if (this == head->m_parent) {
        head->m_parent = left;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = left;
    } else {
        m_parent->m_left = left;
    }
    left->m_right = this;
    m_parent = left;
}

// FUNCTION: SpinTires.exe 0x0046c260 ?lrotate@RbNode0f@exe_d@@QAEXPAURbTree46@2@@Z size=76
void RbNode0f::lrotate(RbTree46* tree) {
    RbNode0f* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    RbNode0f* head = (RbNode0f*)tree->m_myhead;
    if (this == head->m_parent) {
        head->m_parent = right;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = right;
    } else {
        m_parent->m_right = right;
    }
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x0046c300 ?rrotate@RbNode0f@exe_d@@QAEXPAURbTree46@2@@Z size=80
void RbNode0f::rrotate(RbTree46* tree) {
    RbNode0f* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    RbNode0f* head = (RbNode0f*)tree->m_myhead;
    if (this == head->m_parent) {
        head->m_parent = left;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = left;
    } else {
        m_parent->m_left = left;
    }
    left->m_right = this;
    m_parent = left;
}

} // namespace exe_d
