#include "exe/exe_d.h"
#include <new>
#include <string>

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
extern u8 g_exe_d_00BED100;
extern u8 g_exe_d_00BECF90;
extern u8 g_exe_d_00CCF0C4;
extern u8 g_exe_d_00CCF0C8;
extern u8 g_exe_d_00CCF0CC;
extern u8 g_exe_d_00CCF0D0;
extern u8 g_exe_d_00CCF0D4;
extern u8 g_exe_d_00CCF0D8;
extern u8 g_exe_d_00CCF0DC;
extern "C" void* g_exe_d_00CCE2D8;
extern "C" void* g_exe_d_00CCF2E8;

// ===========================================================================
// Wave 21 coverage: previously unclaimed entries in 0x00460000..0x0047ffff.
// Every function below was verified against the retail bytes at its VA
// (analysis/SpinTires.exe/functions.tsv + llvm-objdump); none is annotated
// anywhere else in decomp/src. Bodies are standard ABI (no LTCG custom
// register inputs), so they reproduce exactly in single-TU mode.
// ===========================================================================

// ---- empty bodies: a lone 1-byte `ret` (out-of-line empty functions) ----
// FUNCTION: SpinTires.exe 0x004600e0 _FUN_004600e0 size=1
extern "C" void FUN_004600e0(void) {}
// FUNCTION: SpinTires.exe 0x004601c0 _FUN_004601c0 size=1
extern "C" void FUN_004601c0(void) {}
// FUNCTION: SpinTires.exe 0x004601f0 _FUN_004601f0 size=1
extern "C" void FUN_004601f0(void) {}
// FUNCTION: SpinTires.exe 0x00460280 _FUN_00460280 size=1
extern "C" void FUN_00460280(void) {}
// FUNCTION: SpinTires.exe 0x00460550 _FUN_00460550 size=1
extern "C" void FUN_00460550(void) {}
// FUNCTION: SpinTires.exe 0x00460610 _FUN_00460610 size=1
extern "C" void FUN_00460610(void) {}
// FUNCTION: SpinTires.exe 0x00460640 _FUN_00460640 size=1
extern "C" void FUN_00460640(void) {}
// FUNCTION: SpinTires.exe 0x00460740 _FUN_00460740 size=1
extern "C" void FUN_00460740(void) {}
// FUNCTION: SpinTires.exe 0x00460880 _FUN_00460880 size=1
extern "C" void FUN_00460880(void) {}
// FUNCTION: SpinTires.exe 0x00460cd0 _FUN_00460cd0 size=1
extern "C" void FUN_00460cd0(void) {}
// FUNCTION: SpinTires.exe 0x00460ee0 _FUN_00460ee0 size=1
extern "C" void FUN_00460ee0(void) {}
// FUNCTION: SpinTires.exe 0x00463010 _FUN_00463010 size=1
extern "C" void FUN_00463010(void) {}
// FUNCTION: SpinTires.exe 0x00463130 _FUN_00463130 size=1
extern "C" void FUN_00463130(void) {}
// FUNCTION: SpinTires.exe 0x00463250 _FUN_00463250 size=1
extern "C" void FUN_00463250(void) {}
// FUNCTION: SpinTires.exe 0x00463370 _FUN_00463370 size=1
extern "C" void FUN_00463370(void) {}
// FUNCTION: SpinTires.exe 0x00463490 _FUN_00463490 size=1
extern "C" void FUN_00463490(void) {}
// FUNCTION: SpinTires.exe 0x004634a0 _FUN_004634a0 size=1
extern "C" void FUN_004634a0(void) {}
// FUNCTION: SpinTires.exe 0x004636a0 _FUN_004636a0 size=1
extern "C" void FUN_004636a0(void) {}
// FUNCTION: SpinTires.exe 0x00463aa0 _FUN_00463aa0 size=1
extern "C" void FUN_00463aa0(void) {}
// FUNCTION: SpinTires.exe 0x004643f0 _FUN_004643f0 size=1
extern "C" void FUN_004643f0(void) {}
// FUNCTION: SpinTires.exe 0x00464400 _FUN_00464400 size=1
extern "C" void FUN_00464400(void) {}
// FUNCTION: SpinTires.exe 0x00464550 _FUN_00464550 size=1
extern "C" void FUN_00464550(void) {}
// FUNCTION: SpinTires.exe 0x00464560 _FUN_00464560 size=1
extern "C" void FUN_00464560(void) {}
// FUNCTION: SpinTires.exe 0x004646b0 _FUN_004646b0 size=1
extern "C" void FUN_004646b0(void) {}
// FUNCTION: SpinTires.exe 0x004646c0 _FUN_004646c0 size=1
extern "C" void FUN_004646c0(void) {}
// FUNCTION: SpinTires.exe 0x00464810 _FUN_00464810 size=1
extern "C" void FUN_00464810(void) {}
// FUNCTION: SpinTires.exe 0x00464820 _FUN_00464820 size=1
extern "C" void FUN_00464820(void) {}
// FUNCTION: SpinTires.exe 0x00464970 _FUN_00464970 size=1
extern "C" void FUN_00464970(void) {}
// FUNCTION: SpinTires.exe 0x00464980 _FUN_00464980 size=1
extern "C" void FUN_00464980(void) {}
// FUNCTION: SpinTires.exe 0x00464990 _FUN_00464990 size=1
extern "C" void FUN_00464990(void) {}
// FUNCTION: SpinTires.exe 0x00464c70 _FUN_00464c70 size=1
extern "C" void FUN_00464c70(void) {}
// FUNCTION: SpinTires.exe 0x004650e0 _FUN_004650e0 size=1
extern "C" void FUN_004650e0(void) {}
// FUNCTION: SpinTires.exe 0x00465100 _FUN_00465100 size=1
extern "C" void FUN_00465100(void) {}
// FUNCTION: SpinTires.exe 0x00465110 _FUN_00465110 size=1
extern "C" void FUN_00465110(void) {}
// FUNCTION: SpinTires.exe 0x004672e0 _FUN_004672e0 size=1
extern "C" void FUN_004672e0(void) {}
// FUNCTION: SpinTires.exe 0x004672f0 _FUN_004672f0 size=1
extern "C" void FUN_004672f0(void) {}
// FUNCTION: SpinTires.exe 0x00467300 _FUN_00467300 size=1
extern "C" void FUN_00467300(void) {}
// FUNCTION: SpinTires.exe 0x00467310 _FUN_00467310 size=1
extern "C" void FUN_00467310(void) {}
// FUNCTION: SpinTires.exe 0x00467320 _FUN_00467320 size=1
extern "C" void FUN_00467320(void) {}
// FUNCTION: SpinTires.exe 0x00467330 _FUN_00467330 size=1
extern "C" void FUN_00467330(void) {}
// FUNCTION: SpinTires.exe 0x00467340 _FUN_00467340 size=1
extern "C" void FUN_00467340(void) {}
// FUNCTION: SpinTires.exe 0x00467350 _FUN_00467350 size=1
extern "C" void FUN_00467350(void) {}
// FUNCTION: SpinTires.exe 0x00467360 _FUN_00467360 size=1
extern "C" void FUN_00467360(void) {}
// FUNCTION: SpinTires.exe 0x00467370 _FUN_00467370 size=1
extern "C" void FUN_00467370(void) {}
// FUNCTION: SpinTires.exe 0x00467450 _FUN_00467450 size=1
extern "C" void FUN_00467450(void) {}
// FUNCTION: SpinTires.exe 0x00467460 _FUN_00467460 size=1
extern "C" void FUN_00467460(void) {}
// FUNCTION: SpinTires.exe 0x00467470 _FUN_00467470 size=1
extern "C" void FUN_00467470(void) {}
// FUNCTION: SpinTires.exe 0x00467480 _FUN_00467480 size=1
extern "C" void FUN_00467480(void) {}
// FUNCTION: SpinTires.exe 0x00467490 _FUN_00467490 size=1
extern "C" void FUN_00467490(void) {}
// FUNCTION: SpinTires.exe 0x004674a0 _FUN_004674a0 size=1
extern "C" void FUN_004674a0(void) {}
// FUNCTION: SpinTires.exe 0x004674b0 _FUN_004674b0 size=1
extern "C" void FUN_004674b0(void) {}
// FUNCTION: SpinTires.exe 0x004674c0 _FUN_004674c0 size=1
extern "C" void FUN_004674c0(void) {}
// FUNCTION: SpinTires.exe 0x004674d0 _FUN_004674d0 size=1
extern "C" void FUN_004674d0(void) {}
// FUNCTION: SpinTires.exe 0x004674e0 _FUN_004674e0 size=1
extern "C" void FUN_004674e0(void) {}
// FUNCTION: SpinTires.exe 0x00467500 _FUN_00467500 size=1
extern "C" void FUN_00467500(void) {}
// FUNCTION: SpinTires.exe 0x00467520 _FUN_00467520 size=1
extern "C" void FUN_00467520(void) {}
// FUNCTION: SpinTires.exe 0x00467540 _FUN_00467540 size=1
extern "C" void FUN_00467540(void) {}
// FUNCTION: SpinTires.exe 0x00467560 _FUN_00467560 size=1
extern "C" void FUN_00467560(void) {}
// FUNCTION: SpinTires.exe 0x00467580 _FUN_00467580 size=1
extern "C" void FUN_00467580(void) {}
// FUNCTION: SpinTires.exe 0x00467600 _FUN_00467600 size=1
extern "C" void FUN_00467600(void) {}
// FUNCTION: SpinTires.exe 0x00467610 _FUN_00467610 size=1
extern "C" void FUN_00467610(void) {}
// FUNCTION: SpinTires.exe 0x00467620 _FUN_00467620 size=1
extern "C" void FUN_00467620(void) {}
// FUNCTION: SpinTires.exe 0x00467630 _FUN_00467630 size=1
extern "C" void FUN_00467630(void) {}
// FUNCTION: SpinTires.exe 0x00467640 _FUN_00467640 size=1
extern "C" void FUN_00467640(void) {}
// FUNCTION: SpinTires.exe 0x00467650 _FUN_00467650 size=1
extern "C" void FUN_00467650(void) {}
// FUNCTION: SpinTires.exe 0x00467d00 _FUN_00467d00 size=1
extern "C" void FUN_00467d00(void) {}
// FUNCTION: SpinTires.exe 0x00467d20 _FUN_00467d20 size=1
extern "C" void FUN_00467d20(void) {}
// FUNCTION: SpinTires.exe 0x00468010 _FUN_00468010 size=1
extern "C" void FUN_00468010(void) {}
// FUNCTION: SpinTires.exe 0x00468120 _FUN_00468120 size=1
extern "C" void FUN_00468120(void) {}
// FUNCTION: SpinTires.exe 0x00468300 _FUN_00468300 size=1
extern "C" void FUN_00468300(void) {}
// FUNCTION: SpinTires.exe 0x00468370 _FUN_00468370 size=1
extern "C" void FUN_00468370(void) {}
// FUNCTION: SpinTires.exe 0x00468380 _FUN_00468380 size=1
extern "C" void FUN_00468380(void) {}
// FUNCTION: SpinTires.exe 0x00468390 _FUN_00468390 size=1
extern "C" void FUN_00468390(void) {}
// FUNCTION: SpinTires.exe 0x00468630 _FUN_00468630 size=1
extern "C" void FUN_00468630(void) {}
// FUNCTION: SpinTires.exe 0x00468660 _FUN_00468660 size=1
extern "C" void FUN_00468660(void) {}
// FUNCTION: SpinTires.exe 0x004688a0 _FUN_004688a0 size=1
extern "C" void FUN_004688a0(void) {}
// FUNCTION: SpinTires.exe 0x00469970 _FUN_00469970 size=1
extern "C" void FUN_00469970(void) {}
// FUNCTION: SpinTires.exe 0x004699a0 _FUN_004699a0 size=1
extern "C" void FUN_004699a0(void) {}
// FUNCTION: SpinTires.exe 0x00469d00 _FUN_00469d00 size=1
extern "C" void FUN_00469d00(void) {}
// FUNCTION: SpinTires.exe 0x0046a010 _FUN_0046a010 size=1
extern "C" void FUN_0046a010(void) {}
// FUNCTION: SpinTires.exe 0x0046a3a0 _FUN_0046a3a0 size=1
extern "C" void FUN_0046a3a0(void) {}
// FUNCTION: SpinTires.exe 0x0046a450 _FUN_0046a450 size=1
extern "C" void FUN_0046a450(void) {}
// FUNCTION: SpinTires.exe 0x0046a880 _FUN_0046a880 size=1
extern "C" void FUN_0046a880(void) {}
// FUNCTION: SpinTires.exe 0x0046ac00 _FUN_0046ac00 size=1
extern "C" void FUN_0046ac00(void) {}
// FUNCTION: SpinTires.exe 0x0046ae10 _FUN_0046ae10 size=1
extern "C" void FUN_0046ae10(void) {}
// FUNCTION: SpinTires.exe 0x0046b3b0 _FUN_0046b3b0 size=1
extern "C" void FUN_0046b3b0(void) {}
// FUNCTION: SpinTires.exe 0x0046b3c0 _FUN_0046b3c0 size=1
extern "C" void FUN_0046b3c0(void) {}
// FUNCTION: SpinTires.exe 0x0046b3e0 _FUN_0046b3e0 size=1
extern "C" void FUN_0046b3e0(void) {}
// FUNCTION: SpinTires.exe 0x0046b870 _FUN_0046b870 size=1
extern "C" void FUN_0046b870(void) {}
// FUNCTION: SpinTires.exe 0x0046b890 _FUN_0046b890 size=1
extern "C" void FUN_0046b890(void) {}
// FUNCTION: SpinTires.exe 0x0046b8b0 _FUN_0046b8b0 size=1
extern "C" void FUN_0046b8b0(void) {}
// FUNCTION: SpinTires.exe 0x0046bd30 _FUN_0046bd30 size=1
extern "C" void FUN_0046bd30(void) {}
// FUNCTION: SpinTires.exe 0x0046bd50 _FUN_0046bd50 size=1
extern "C" void FUN_0046bd50(void) {}
// FUNCTION: SpinTires.exe 0x0046bd60 _FUN_0046bd60 size=1
extern "C" void FUN_0046bd60(void) {}
// FUNCTION: SpinTires.exe 0x0046c3c0 _FUN_0046c3c0 size=1
extern "C" void FUN_0046c3c0(void) {}
// FUNCTION: SpinTires.exe 0x0046c430 _FUN_0046c430 size=1
extern "C" void FUN_0046c430(void) {}
// FUNCTION: SpinTires.exe 0x0046c8f0 _FUN_0046c8f0 size=1
extern "C" void FUN_0046c8f0(void) {}
// FUNCTION: SpinTires.exe 0x0046c910 _FUN_0046c910 size=1
extern "C" void FUN_0046c910(void) {}
// FUNCTION: SpinTires.exe 0x0046d990 _FUN_0046d990 size=1
extern "C" void FUN_0046d990(void) {}
// FUNCTION: SpinTires.exe 0x0046e4e0 _FUN_0046e4e0 size=1
extern "C" void FUN_0046e4e0(void) {}
// FUNCTION: SpinTires.exe 0x0046e700 _FUN_0046e700 size=1
extern "C" void FUN_0046e700(void) {}
// FUNCTION: SpinTires.exe 0x0046ea60 _FUN_0046ea60 size=1
extern "C" void FUN_0046ea60(void) {}
// FUNCTION: SpinTires.exe 0x0046eb60 _FUN_0046eb60 size=1
extern "C" void FUN_0046eb60(void) {}
// FUNCTION: SpinTires.exe 0x0046eb70 _FUN_0046eb70 size=1
extern "C" void FUN_0046eb70(void) {}
// FUNCTION: SpinTires.exe 0x0046eb80 _FUN_0046eb80 size=1
extern "C" void FUN_0046eb80(void) {}
// FUNCTION: SpinTires.exe 0x0046eb90 _FUN_0046eb90 size=1
extern "C" void FUN_0046eb90(void) {}
// FUNCTION: SpinTires.exe 0x0046eba0 _FUN_0046eba0 size=1
extern "C" void FUN_0046eba0(void) {}
// FUNCTION: SpinTires.exe 0x0046ebb0 _FUN_0046ebb0 size=1
extern "C" void FUN_0046ebb0(void) {}
// FUNCTION: SpinTires.exe 0x0046ebc0 _FUN_0046ebc0 size=1
extern "C" void FUN_0046ebc0(void) {}
// FUNCTION: SpinTires.exe 0x0046ec30 _FUN_0046ec30 size=1
extern "C" void FUN_0046ec30(void) {}
// FUNCTION: SpinTires.exe 0x0046ec40 _FUN_0046ec40 size=1
extern "C" void FUN_0046ec40(void) {}
// FUNCTION: SpinTires.exe 0x0046eca0 _FUN_0046eca0 size=1
extern "C" void FUN_0046eca0(void) {}
// FUNCTION: SpinTires.exe 0x0046ecb0 _FUN_0046ecb0 size=1
extern "C" void FUN_0046ecb0(void) {}
// FUNCTION: SpinTires.exe 0x0046ecc0 _FUN_0046ecc0 size=1
extern "C" void FUN_0046ecc0(void) {}
// FUNCTION: SpinTires.exe 0x0046ece0 _FUN_0046ece0 size=1
extern "C" void FUN_0046ece0(void) {}
// FUNCTION: SpinTires.exe 0x0046ed50 _FUN_0046ed50 size=1
extern "C" void FUN_0046ed50(void) {}
// FUNCTION: SpinTires.exe 0x0046ed70 _FUN_0046ed70 size=1
extern "C" void FUN_0046ed70(void) {}
// FUNCTION: SpinTires.exe 0x0046edf0 _FUN_0046edf0 size=1
extern "C" void FUN_0046edf0(void) {}
// FUNCTION: SpinTires.exe 0x0046ee10 _FUN_0046ee10 size=1
extern "C" void FUN_0046ee10(void) {}
// FUNCTION: SpinTires.exe 0x0046ee70 _FUN_0046ee70 size=1
extern "C" void FUN_0046ee70(void) {}
// FUNCTION: SpinTires.exe 0x0046ee90 _FUN_0046ee90 size=1
extern "C" void FUN_0046ee90(void) {}
// FUNCTION: SpinTires.exe 0x0046eea0 _FUN_0046eea0 size=1
extern "C" void FUN_0046eea0(void) {}
// FUNCTION: SpinTires.exe 0x0046eeb0 _FUN_0046eeb0 size=1
extern "C" void FUN_0046eeb0(void) {}
// FUNCTION: SpinTires.exe 0x0046eef0 _FUN_0046eef0 size=1
extern "C" void FUN_0046eef0(void) {}
// FUNCTION: SpinTires.exe 0x0046ef70 _FUN_0046ef70 size=1
extern "C" void FUN_0046ef70(void) {}
// FUNCTION: SpinTires.exe 0x0046f010 _FUN_0046f010 size=1
extern "C" void FUN_0046f010(void) {}
// FUNCTION: SpinTires.exe 0x0046f0b0 _FUN_0046f0b0 size=1
extern "C" void FUN_0046f0b0(void) {}
// FUNCTION: SpinTires.exe 0x0046f650 _FUN_0046f650 size=1
extern "C" void FUN_0046f650(void) {}
// FUNCTION: SpinTires.exe 0x0046f790 _FUN_0046f790 size=1
extern "C" void FUN_0046f790(void) {}
// FUNCTION: SpinTires.exe 0x00470450 _FUN_00470450 size=1
extern "C" void FUN_00470450(void) {}
// FUNCTION: SpinTires.exe 0x004706d0 _FUN_004706d0 size=1
extern "C" void FUN_004706d0(void) {}
// FUNCTION: SpinTires.exe 0x004709e0 _FUN_004709e0 size=1
extern "C" void FUN_004709e0(void) {}
// FUNCTION: SpinTires.exe 0x00470d00 _FUN_00470d00 size=1
extern "C" void FUN_00470d00(void) {}
// FUNCTION: SpinTires.exe 0x00470f80 _FUN_00470f80 size=1
extern "C" void FUN_00470f80(void) {}
// FUNCTION: SpinTires.exe 0x004712b0 _FUN_004712b0 size=1
extern "C" void FUN_004712b0(void) {}
// FUNCTION: SpinTires.exe 0x00471550 _FUN_00471550 size=1
extern "C" void FUN_00471550(void) {}
// FUNCTION: SpinTires.exe 0x004719f0 _FUN_004719f0 size=1
extern "C" void FUN_004719f0(void) {}
// FUNCTION: SpinTires.exe 0x00471a10 _FUN_00471a10 size=1
extern "C" void FUN_00471a10(void) {}
// FUNCTION: SpinTires.exe 0x00471a30 _FUN_00471a30 size=1
extern "C" void FUN_00471a30(void) {}
// FUNCTION: SpinTires.exe 0x00471ed0 _FUN_00471ed0 size=1
extern "C" void FUN_00471ed0(void) {}
// FUNCTION: SpinTires.exe 0x00471ef0 _FUN_00471ef0 size=1
extern "C" void FUN_00471ef0(void) {}
// FUNCTION: SpinTires.exe 0x00472dd0 _FUN_00472dd0 size=1
extern "C" void FUN_00472dd0(void) {}
// FUNCTION: SpinTires.exe 0x00472e90 _FUN_00472e90 size=1
extern "C" void FUN_00472e90(void) {}
// FUNCTION: SpinTires.exe 0x004730e0 _FUN_004730e0 size=1
extern "C" void FUN_004730e0(void) {}
// FUNCTION: SpinTires.exe 0x00473170 _FUN_00473170 size=1
extern "C" void FUN_00473170(void) {}
// FUNCTION: SpinTires.exe 0x004731d0 _FUN_004731d0 size=1
extern "C" void FUN_004731d0(void) {}
// FUNCTION: SpinTires.exe 0x00473260 _FUN_00473260 size=1
extern "C" void FUN_00473260(void) {}
// FUNCTION: SpinTires.exe 0x004732d0 _FUN_004732d0 size=1
extern "C" void FUN_004732d0(void) {}
// FUNCTION: SpinTires.exe 0x004732e0 _FUN_004732e0 size=1
extern "C" void FUN_004732e0(void) {}
// FUNCTION: SpinTires.exe 0x004732f0 _FUN_004732f0 size=1
extern "C" void FUN_004732f0(void) {}
// FUNCTION: SpinTires.exe 0x00473300 _FUN_00473300 size=1
extern "C" void FUN_00473300(void) {}
// FUNCTION: SpinTires.exe 0x00473370 _FUN_00473370 size=1
extern "C" void FUN_00473370(void) {}
// FUNCTION: SpinTires.exe 0x00473390 _FUN_00473390 size=1
extern "C" void FUN_00473390(void) {}
// FUNCTION: SpinTires.exe 0x00473400 _FUN_00473400 size=1
extern "C" void FUN_00473400(void) {}
// FUNCTION: SpinTires.exe 0x00473420 _FUN_00473420 size=1
extern "C" void FUN_00473420(void) {}
// FUNCTION: SpinTires.exe 0x00473430 _FUN_00473430 size=1
extern "C" void FUN_00473430(void) {}
// FUNCTION: SpinTires.exe 0x00473450 _FUN_00473450 size=1
extern "C" void FUN_00473450(void) {}
// FUNCTION: SpinTires.exe 0x00473500 _FUN_00473500 size=1
extern "C" void FUN_00473500(void) {}
// FUNCTION: SpinTires.exe 0x00473560 _FUN_00473560 size=1
extern "C" void FUN_00473560(void) {}
// FUNCTION: SpinTires.exe 0x00473610 _FUN_00473610 size=1
extern "C" void FUN_00473610(void) {}
// FUNCTION: SpinTires.exe 0x004736d0 _FUN_004736d0 size=1
extern "C" void FUN_004736d0(void) {}
// FUNCTION: SpinTires.exe 0x00473830 _FUN_00473830 size=1
extern "C" void FUN_00473830(void) {}
// FUNCTION: SpinTires.exe 0x00473840 _FUN_00473840 size=1
extern "C" void FUN_00473840(void) {}
// FUNCTION: SpinTires.exe 0x00473a90 _FUN_00473a90 size=1
extern "C" void FUN_00473a90(void) {}
// FUNCTION: SpinTires.exe 0x00473e80 _FUN_00473e80 size=1
extern "C" void FUN_00473e80(void) {}
// FUNCTION: SpinTires.exe 0x00473f90 _FUN_00473f90 size=1
extern "C" void FUN_00473f90(void) {}
// FUNCTION: SpinTires.exe 0x004741c0 _FUN_004741c0 size=1
extern "C" void FUN_004741c0(void) {}
// FUNCTION: SpinTires.exe 0x00474a40 _FUN_00474a40 size=1
extern "C" void FUN_00474a40(void) {}
// FUNCTION: SpinTires.exe 0x004752a0 _FUN_004752a0 size=1
extern "C" void FUN_004752a0(void) {}
// FUNCTION: SpinTires.exe 0x00475340 _FUN_00475340 size=1
extern "C" void FUN_00475340(void) {}
// FUNCTION: SpinTires.exe 0x00476a80 _FUN_00476a80 size=1
extern "C" void FUN_00476a80(void) {}
// FUNCTION: SpinTires.exe 0x00479d60 _FUN_00479d60 size=1
extern "C" void FUN_00479d60(void) {}
// FUNCTION: SpinTires.exe 0x00479f60 _FUN_00479f60 size=1
extern "C" void FUN_00479f60(void) {}
// FUNCTION: SpinTires.exe 0x0047a200 _FUN_0047a200 size=1
extern "C" void FUN_0047a200(void) {}
// FUNCTION: SpinTires.exe 0x0047a410 _FUN_0047a410 size=1
extern "C" void FUN_0047a410(void) {}
// FUNCTION: SpinTires.exe 0x0047a5f0 _FUN_0047a5f0 size=1
extern "C" void FUN_0047a5f0(void) {}
// FUNCTION: SpinTires.exe 0x0047a6c0 _FUN_0047a6c0 size=1
extern "C" void FUN_0047a6c0(void) {}
// FUNCTION: SpinTires.exe 0x0047afc0 _FUN_0047afc0 size=1
extern "C" void FUN_0047afc0(void) {}
// FUNCTION: SpinTires.exe 0x0047b7b0 _FUN_0047b7b0 size=1
extern "C" void FUN_0047b7b0(void) {}
// FUNCTION: SpinTires.exe 0x0047c770 _FUN_0047c770 size=1
extern "C" void FUN_0047c770(void) {}
// FUNCTION: SpinTires.exe 0x0047c870 _FUN_0047c870 size=1
extern "C" void FUN_0047c870(void) {}
// FUNCTION: SpinTires.exe 0x0047c8e0 _FUN_0047c8e0 size=1
extern "C" void FUN_0047c8e0(void) {}
// FUNCTION: SpinTires.exe 0x0047c960 _FUN_0047c960 size=1
extern "C" void FUN_0047c960(void) {}
// FUNCTION: SpinTires.exe 0x0047ca60 _FUN_0047ca60 size=1
extern "C" void FUN_0047ca60(void) {}
// FUNCTION: SpinTires.exe 0x0047cb50 _FUN_0047cb50 size=1
extern "C" void FUN_0047cb50(void) {}
// FUNCTION: SpinTires.exe 0x0047cbe0 _FUN_0047cbe0 size=1
extern "C" void FUN_0047cbe0(void) {}
// FUNCTION: SpinTires.exe 0x0047ce10 _FUN_0047ce10 size=1
extern "C" void FUN_0047ce10(void) {}
// FUNCTION: SpinTires.exe 0x0047cfe0 _FUN_0047cfe0 size=1
extern "C" void FUN_0047cfe0(void) {}
// FUNCTION: SpinTires.exe 0x0047d330 _FUN_0047d330 size=1
extern "C" void FUN_0047d330(void) {}
// FUNCTION: SpinTires.exe 0x0047d3a0 _FUN_0047d3a0 size=1
extern "C" void FUN_0047d3a0(void) {}
// FUNCTION: SpinTires.exe 0x0047d4d0 _FUN_0047d4d0 size=1
extern "C" void FUN_0047d4d0(void) {}
// FUNCTION: SpinTires.exe 0x0047d520 _FUN_0047d520 size=1
extern "C" void FUN_0047d520(void) {}
// FUNCTION: SpinTires.exe 0x0047d590 _FUN_0047d590 size=1
extern "C" void FUN_0047d590(void) {}
// FUNCTION: SpinTires.exe 0x0047d740 _FUN_0047d740 size=1
extern "C" void FUN_0047d740(void) {}
// FUNCTION: SpinTires.exe 0x0047de60 _FUN_0047de60 size=1
extern "C" void FUN_0047de60(void) {}
// FUNCTION: SpinTires.exe 0x0047e6e0 _FUN_0047e6e0 size=1
extern "C" void FUN_0047e6e0(void) {}

// ---- constant getters: `mov eax, <imm32>; ret` ----
// FUNCTION: SpinTires.exe 0x00460f70 _FUN_00460f70 size=6
extern "C" int FUN_00460f70(void) { return 134217727; }
// FUNCTION: SpinTires.exe 0x00460f80 _FUN_00460f80 size=6
extern "C" int FUN_00460f80(void) { return 134217727; }
// FUNCTION: SpinTires.exe 0x004624a0 _FUN_004624a0 size=6
extern "C" int FUN_004624a0(void) { return 24; }
// FUNCTION: SpinTires.exe 0x00462540 _FUN_00462540 size=6
extern "C" int FUN_00462540(void) { return 20; }
// FUNCTION: SpinTires.exe 0x004625e0 _FUN_004625e0 size=6
extern "C" int FUN_004625e0(void) { return 1; }
// FUNCTION: SpinTires.exe 0x00462680 _FUN_00462680 size=6
extern "C" int FUN_00462680(void) { return 4; }
// FUNCTION: SpinTires.exe 0x00462720 _FUN_00462720 size=6
extern "C" int FUN_00462720(void) { return 4; }
// FUNCTION: SpinTires.exe 0x004627c0 _FUN_004627c0 size=6
extern "C" int FUN_004627c0(void) { return 1; }
// FUNCTION: SpinTires.exe 0x00462860 _FUN_00462860 size=6
extern "C" int FUN_00462860(void) { return 8; }
// FUNCTION: SpinTires.exe 0x00462900 _FUN_00462900 size=6
extern "C" int FUN_00462900(void) { return 9; }
// FUNCTION: SpinTires.exe 0x004629a0 _FUN_004629a0 size=6
extern "C" int FUN_004629a0(void) { return 1; }
// FUNCTION: SpinTires.exe 0x00462a40 _FUN_00462a40 size=6
extern "C" int FUN_00462a40(void) { return 1; }
// FUNCTION: SpinTires.exe 0x00462ae0 _FUN_00462ae0 size=6
extern "C" int FUN_00462ae0(void) { return 24; }
// FUNCTION: SpinTires.exe 0x00462b80 _FUN_00462b80 size=6
extern "C" int FUN_00462b80(void) { return 16; }
// FUNCTION: SpinTires.exe 0x00462c20 _FUN_00462c20 size=6
extern "C" int FUN_00462c20(void) { return 152; }
// FUNCTION: SpinTires.exe 0x004649f0 _FUN_004649f0 size=6
extern "C" int FUN_004649f0(void) { return 536870911; }
// FUNCTION: SpinTires.exe 0x004665d0 _FUN_004665d0 size=6
extern "C" int FUN_004665d0(void) { return 536870911; }
// FUNCTION: SpinTires.exe 0x00466610 _FUN_00466610 size=6
extern "C" int FUN_00466610(void) { return 536870911; }
// FUNCTION: SpinTires.exe 0x00466e50 _FUN_00466e50 size=6
extern "C" int FUN_00466e50(void) { return 536870911; }
// FUNCTION: SpinTires.exe 0x00467d70 _FUN_00467d70 size=6
extern "C" int FUN_00467d70(void) { return 1073741823; }
// FUNCTION: SpinTires.exe 0x00467f30 _FUN_00467f30 size=6
extern "C" int FUN_00467f30(void) { return 1073741823; }
// FUNCTION: SpinTires.exe 0x0046ae00 _FUN_0046ae00 size=6
extern "C" int FUN_0046ae00(void) { return 1073741823; }
// FUNCTION: SpinTires.exe 0x0046b180 _FUN_0046b180 size=6
extern "C" int FUN_0046b180(void) { return 1073741823; }
// FUNCTION: SpinTires.exe 0x0046be50 _FUN_0046be50 size=6
extern "C" int FUN_0046be50(void) { return 2147483647; }
// FUNCTION: SpinTires.exe 0x0046cba0 _FUN_0046cba0 size=6
extern "C" int FUN_0046cba0(void) { return 1073741823; }
// FUNCTION: SpinTires.exe 0x0046cf30 _FUN_0046cf30 size=6
extern "C" int FUN_0046cf30(void) { return 536870911; }
// FUNCTION: SpinTires.exe 0x0046d3b0 _FUN_0046d3b0 size=6
extern "C" int FUN_0046d3b0(void) { return 536870911; }
// FUNCTION: SpinTires.exe 0x0046da70 _FUN_0046da70 size=6
extern "C" int FUN_0046da70(void) { return 268435455; }
// FUNCTION: SpinTires.exe 0x0046e4c0 _FUN_0046e4c0 size=6
extern "C" int FUN_0046e4c0(void) { return 536870911; }
// FUNCTION: SpinTires.exe 0x0046e560 _FUN_0046e560 size=6
extern "C" int FUN_0046e560(void) { return 536870911; }
// FUNCTION: SpinTires.exe 0x0046e6e0 _FUN_0046e6e0 size=6
extern "C" int FUN_0046e6e0(void) { return 268435455; }
// FUNCTION: SpinTires.exe 0x0046f660 _FUN_0046f660 size=6
extern "C" int FUN_0046f660(void) { return 76695844; }
// FUNCTION: SpinTires.exe 0x0046f770 _FUN_0046f770 size=6
extern "C" int FUN_0046f770(void) { return 76695844; }
// FUNCTION: SpinTires.exe 0x00470f70 _FUN_00470f70 size=6
extern "C" int FUN_00470f70(void) { return 268435455; }
// FUNCTION: SpinTires.exe 0x004712a0 _FUN_004712a0 size=6
extern "C" int FUN_004712a0(void) { return 1073741823; }
// FUNCTION: SpinTires.exe 0x00472130 _FUN_00472130 size=6
extern "C" int FUN_00472130(void) { return 268435455; }
// FUNCTION: SpinTires.exe 0x00472140 _FUN_00472140 size=6
extern "C" int FUN_00472140(void) { return 1073741823; }
// FUNCTION: SpinTires.exe 0x00472180 _FUN_00472180 size=6
extern "C" int FUN_00472180(void) { return 536870911; }
// FUNCTION: SpinTires.exe 0x004725f0 _FUN_004725f0 size=6
extern "C" int FUN_004725f0(void) { return 536870911; }
// FUNCTION: SpinTires.exe 0x00472db0 _FUN_00472db0 size=6
extern "C" int FUN_00472db0(void) { return 536870911; }
// FUNCTION: SpinTires.exe 0x00472e70 _FUN_00472e70 size=6
extern "C" int FUN_00472e70(void) { return 536870911; }
// FUNCTION: SpinTires.exe 0x00473e90 _FUN_00473e90 size=6
extern "C" int FUN_00473e90(void) { return 76695844; }
// FUNCTION: SpinTires.exe 0x00473f70 _FUN_00473f70 size=6
extern "C" int FUN_00473f70(void) { return 76695844; }
// FUNCTION: SpinTires.exe 0x004742f0 _FUN_004742f0 size=6
extern "C" int FUN_004742f0(void) { return 16; }
// FUNCTION: SpinTires.exe 0x00474b10 _FUN_00474b10 size=6
extern "C" int FUN_00474b10(void) { return 89478485; }
// FUNCTION: SpinTires.exe 0x004750d0 _FUN_004750d0 size=6
extern "C" int FUN_004750d0(void) { return 89478485; }
// FUNCTION: SpinTires.exe 0x004795f0 _FUN_004795f0 size=6
extern "C" int FUN_004795f0(void) { return 24; }
// FUNCTION: SpinTires.exe 0x0047a700 _FUN_0047a700 size=6
extern "C" int FUN_0047a700(void) { return 71582788; }
// FUNCTION: SpinTires.exe 0x0047ab60 _FUN_0047ab60 size=6
extern "C" int FUN_0047ab60(void) { return 107374182; }
// FUNCTION: SpinTires.exe 0x0047afb0 _FUN_0047afb0 size=6
extern "C" int FUN_0047afb0(void) { return 439337; }
// FUNCTION: SpinTires.exe 0x0047b370 _FUN_0047b370 size=6
extern "C" int FUN_0047b370(void) { return 119304647; }
// FUNCTION: SpinTires.exe 0x0047b7a0 _FUN_0047b7a0 size=6
extern "C" int FUN_0047b7a0(void) { return 1073741823; }
// FUNCTION: SpinTires.exe 0x0047ba40 _FUN_0047ba40 size=6
extern "C" int FUN_0047ba40(void) { return 134217727; }
// FUNCTION: SpinTires.exe 0x0047bf50 _FUN_0047bf50 size=6
extern "C" int FUN_0047bf50(void) { return 71582788; }
// FUNCTION: SpinTires.exe 0x0047bf60 _FUN_0047bf60 size=6
extern "C" int FUN_0047bf60(void) { return 107374182; }
// FUNCTION: SpinTires.exe 0x0047bf70 _FUN_0047bf70 size=6
extern "C" int FUN_0047bf70(void) { return 439337; }
// FUNCTION: SpinTires.exe 0x0047bf80 _FUN_0047bf80 size=6
extern "C" int FUN_0047bf80(void) { return 119304647; }
// FUNCTION: SpinTires.exe 0x0047bf90 _FUN_0047bf90 size=6
extern "C" int FUN_0047bf90(void) { return 1073741823; }
// FUNCTION: SpinTires.exe 0x0047bfa0 _FUN_0047bfa0 size=6
extern "C" int FUN_0047bfa0(void) { return 134217727; }
// FUNCTION: SpinTires.exe 0x0047f900 _FUN_0047f900 size=6
extern "C" int FUN_0047f900(void) { return 16; }
// FUNCTION: SpinTires.exe 0x0047f9a0 _FUN_0047f9a0 size=6
extern "C" int FUN_0047f9a0(void) { return 24; }
// FUNCTION: SpinTires.exe 0x0047fa40 _FUN_0047fa40 size=6
extern "C" int FUN_0047fa40(void) { return 32; }
// FUNCTION: SpinTires.exe 0x0047fae0 _FUN_0047fae0 size=6
extern "C" int FUN_0047fae0(void) { return 24; }
// FUNCTION: SpinTires.exe 0x0047fc00 _FUN_0047fc00 size=6
extern "C" int FUN_0047fc00(void) { return 4; }
// FUNCTION: SpinTires.exe 0x0047fd20 _FUN_0047fd20 size=6
extern "C" int FUN_0047fd20(void) { return 16; }
// FUNCTION: SpinTires.exe 0x0047fe40 _FUN_0047fe40 size=6
extern "C" int FUN_0047fe40(void) { return 24; }

// ---- boolean getters: `mov al, 1; ret` / `mov al, 1; ret N` ----
// FUNCTION: SpinTires.exe 0x004771f0 _FUN_004771f0 size=3
extern "C" bool FUN_004771f0(void) { return true; }
// FUNCTION: SpinTires.exe 0x0047e6c0 _FUN_0047e6c0@12 size=5
extern "C" bool __stdcall FUN_0047e6c0(int, int, int) { return true; }
// FUNCTION: SpinTires.exe 0x0047e740 _FUN_0047e740 size=3
extern "C" bool FUN_0047e740(void) { return true; }

// ---- return-this / this+offset (this in ecx, fastcall ABI) ----
// FUNCTION: SpinTires.exe 0x00461260 @FUN_00461260@4 size=3
extern "C" void* __fastcall FUN_00461260(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00461520 @FUN_00461520@4 size=3
extern "C" void* __fastcall FUN_00461520(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00461720 @FUN_00461720@4 size=3
extern "C" void* __fastcall FUN_00461720(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00461760 @FUN_00461760@4 size=3
extern "C" void* __fastcall FUN_00461760(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00461740 @FUN_00461740@4 size=4
extern "C" void* __fastcall FUN_00461740(void* self) { return (char*)self + 48; }

// ---- global accessors (`mov eax, <address>; ret` / `mov eax, [<address>]; ret`) ----
// Data references are raw immediates in the exe (no PE .reloc), so each is
// pinned with an explicit DIR32 RELOC naming an extern global.
// FUNCTION: SpinTires.exe 0x004611b0 _FUN_004611b0 size=6
// RELOC: 0x1 DIR32 _g_exe_d_00BED100
extern "C" void* FUN_004611b0(void) { return &g_exe_d_00BED100; }
// FUNCTION: SpinTires.exe 0x00461790 _FUN_00461790 size=6
// RELOC: 0x1 DIR32 _g_exe_d_00BECF90
extern "C" void* FUN_00461790(void) { return &g_exe_d_00BECF90; }
// FUNCTION: SpinTires.exe 0x004617a0 _FUN_004617a0 size=6
// RELOC: 0x1 DIR32 _g_exe_d_00BECF90
extern "C" void* FUN_004617a0(void) { return &g_exe_d_00BECF90; }
// FUNCTION: SpinTires.exe 0x004696b0 _FUN_004696b0 size=6
// RELOC: 0x1 DIR32 _g_exe_d_00CCF0C4
extern "C" __declspec(noinline) void* FUN_004696b0(void) { return &g_exe_d_00CCF0C4; }
// FUNCTION: SpinTires.exe 0x00473dc0 _FUN_00473dc0 size=6
// RELOC: 0x1 DIR32 _g_exe_d_00CCF0C8
extern "C" void* FUN_00473dc0(void) { return &g_exe_d_00CCF0C8; }
// FUNCTION: SpinTires.exe 0x004741a0 _FUN_004741a0 size=6
// RELOC: 0x1 DIR32 _g_exe_d_00CCF0CC
extern "C" void* FUN_004741a0(void) { return &g_exe_d_00CCF0CC; }
// FUNCTION: SpinTires.exe 0x004746c0 _FUN_004746c0 size=6
// RELOC: 0x1 DIR32 _g_exe_d_00CCF0D0
extern "C" __declspec(noinline) void* FUN_004746c0(void) { return &g_exe_d_00CCF0D0; }
// FUNCTION: SpinTires.exe 0x004746d0 _FUN_004746d0 size=6
// RELOC: 0x1 DIR32 _g_exe_d_00CCF0D4
extern "C" __declspec(noinline) void* FUN_004746d0(void) { return &g_exe_d_00CCF0D4; }
// FUNCTION: SpinTires.exe 0x00479f70 _FUN_00479f70 size=6
// RELOC: 0x1 DIR32 _g_exe_d_00CCF0D8
extern "C" __declspec(noinline) void* FUN_00479f70(void) { return &g_exe_d_00CCF0D8; }
// FUNCTION: SpinTires.exe 0x0047a210 _FUN_0047a210 size=6
// RELOC: 0x1 DIR32 _g_exe_d_00CCF0DC
extern "C" __declspec(noinline) void* FUN_0047a210(void) { return &g_exe_d_00CCF0DC; }
// FUNCTION: SpinTires.exe 0x00468cb0 _FUN_00468cb0 size=6
// RELOC: 0x1 DIR32 _g_exe_d_00CCE2D8
extern "C" void* FUN_00468cb0(void) { return g_exe_d_00CCE2D8; }
// FUNCTION: SpinTires.exe 0x00469c80 _FUN_00469c80 size=6
// RELOC: 0x1 DIR32 _g_exe_d_00CCE2D4
extern "C" void* FUN_00469c80(void) { return g_exe_d_00CCE2D4; }
// FUNCTION: SpinTires.exe 0x0046c490 _FUN_0046c490 size=6
// RELOC: 0x1 DIR32 _g_exe_d_00CCF2E8
extern "C" void* FUN_0046c490(void) { return g_exe_d_00CCF2E8; }
// FUNCTION: SpinTires.exe 0x0046dd70 _FUN_0046dd70 size=6
// RELOC: 0x1 DIR32 _g_exe_d_00CCF2E4
extern "C" void* FUN_0046dd70(void) { return g_exe_d_00CCF2E4; }

// ---- forwarders: pass `this` (ecx) as the callee's single argument ----
// `push ecx; call <callee>; ret` when the callee is callee-clean (ret 4),
// `push ecx; call <callee>; pop ecx; ret` when it is __cdecl.
extern "C" void __stdcall FUN_00461b90(void* p);
extern "C" void __stdcall FUN_00461c20(void* p);
extern "C" void __stdcall FUN_00461cb0(void* p);
extern "C" void __stdcall FUN_00461dd0(void* p);
extern "C" void __stdcall FUN_00461d40(void* p);
extern "C" void FUN_004679a0(void* p);

// FUNCTION: SpinTires.exe 0x00461a60 @FUN_00461a60@4 size=7
// RELOC: 0x2 REL32 _FUN_00461b90@4
extern "C" void __fastcall FUN_00461a60(void* self) { FUN_00461b90(self); }

// FUNCTION: SpinTires.exe 0x00461a70 @FUN_00461a70@4 size=7
// RELOC: 0x2 REL32 _FUN_00461c20@4
extern "C" void __fastcall FUN_00461a70(void* self) { FUN_00461c20(self); }

// FUNCTION: SpinTires.exe 0x00461a80 @FUN_00461a80@4 size=7
// RELOC: 0x2 REL32 _FUN_00461cb0@4
extern "C" void __fastcall FUN_00461a80(void* self) { FUN_00461cb0(self); }

// FUNCTION: SpinTires.exe 0x00461a90 @FUN_00461a90@4 size=7
// RELOC: 0x2 REL32 _FUN_00461dd0@4
extern "C" void __fastcall FUN_00461a90(void* self) { FUN_00461dd0(self); }

// FUNCTION: SpinTires.exe 0x00461aa0 @FUN_00461aa0@4 size=7
// RELOC: 0x2 REL32 _FUN_00461d40@4
extern "C" void __fastcall FUN_00461aa0(void* self) { FUN_00461d40(self); }

// FUNCTION: SpinTires.exe 0x00467880 @FUN_00467880@4 size=8
// RELOC: 0x2 REL32 _FUN_004679a0
extern "C" void __fastcall FUN_00467880(void* self) { FUN_004679a0(self); }

// ---- global-vector teardown (operator delete of two globals + reset) ----
extern "C" s32 g_exe_d_00CCE2A4; // 0x00cce2a4

// FUNCTION: SpinTires.exe 0x00468ae0 _FUN_00468ae0 size=61
// RELOC: 0x1 DIR32 _g_exe_d_00CCE2B0
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_d_00CCE2A4
// RELOC: 0x1a DIR32 _g_exe_d_00CCE2B0
// RELOC: 0x24 DIR32 _g_exe_d_00CCE2B4
// RELOC: 0x2e DIR32 _g_exe_d_00CCE2B8
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00468ae0(void) {
    if (g_exe_d_00CCE2B0 != 0) {
        operator delete((void*)g_exe_d_00CCE2B0);
    }
    g_exe_d_00CCE2B0 = 0;
    g_exe_d_00CCE2B4 = 0;
    g_exe_d_00CCE2B8 = 0;
    operator delete((void*)g_exe_d_00CCE2A4);
}

// ---- RB-tree head reset (tree object at 0x00cce2bc, head global 0x00cce2d4) ----
namespace exe_d {
struct RbNode11g;
struct RbNode1dh;
struct RbTreeView {
    u8 m_pad[0x18];
    void eraseNode(RbNode11g* n);
};
struct RbTreeView2 {
    u8 m_pad[0x18];
    void eraseNode(RbNode1dh* n);
};
}
extern "C" exe_d::RbTreeView g_exe_d_00CCE2BC;
extern "C" exe_d::RbTreeView2 g_exe_d_00CCF2CC;

// FUNCTION: SpinTires.exe 0x00468db0 _FUN_00468db0 size=53
// RELOC: 0x1 DIR32 _g_exe_d_00CCE2D4
// RELOC: 0xa DIR32 _g_exe_d_00CCE2BC
// RELOC: 0xf REL32 ?eraseNode@RbTreeView@exe_d@@QAEXPAURbNode11g@2@@Z
// RELOC: 0x14 DIR32 _g_exe_d_00CCE2D4
// RELOC: 0x1c DIR32 _g_exe_d_00CCE2D4
// RELOC: 0x22 DIR32 _g_exe_d_00CCE2D8
// RELOC: 0x2d DIR32 _g_exe_d_00CCE2D4
extern "C" void FUN_00468db0(void) {
    g_exe_d_00CCE2BC.eraseNode(((exe_d::RbNode11g*)g_exe_d_00CCE2D4)->m_parent);
    ((exe_d::RbNode11g*)g_exe_d_00CCE2D4)->m_parent = (exe_d::RbNode11g*)g_exe_d_00CCE2D4;
    g_exe_d_00CCE2D8 = 0;
    ((exe_d::RbNode11g*)g_exe_d_00CCE2D4)->m_left = (exe_d::RbNode11g*)g_exe_d_00CCE2D4;
    ((exe_d::RbNode11g*)g_exe_d_00CCE2D4)->m_right = (exe_d::RbNode11g*)g_exe_d_00CCE2D4;
}

// ---- second RB-tree head reset (tree at 0x00ccf2cc, head 0x00ccf2e4) ----
// FUNCTION: SpinTires.exe 0x0046dd30 _FUN_0046dd30 size=53
// RELOC: 0x1 DIR32 _g_exe_d_00CCF2E4
// RELOC: 0xa DIR32 _g_exe_d_00CCF2CC
// RELOC: 0xf REL32 ?eraseNode@RbTreeView2@exe_d@@QAEXPAURbNode1dh@2@@Z
// RELOC: 0x14 DIR32 _g_exe_d_00CCF2E4
// RELOC: 0x1c DIR32 _g_exe_d_00CCF2E4
// RELOC: 0x22 DIR32 _g_exe_d_00CCF2E8
// RELOC: 0x2d DIR32 _g_exe_d_00CCF2E4
extern "C" void FUN_0046dd30(void) {
    g_exe_d_00CCF2CC.eraseNode(((exe_d::RbNode1dh*)g_exe_d_00CCF2E4)->m_parent);
    ((exe_d::RbNode1dh*)g_exe_d_00CCF2E4)->m_parent = (exe_d::RbNode1dh*)g_exe_d_00CCF2E4;
    g_exe_d_00CCF2E8 = 0;
    ((exe_d::RbNode1dh*)g_exe_d_00CCF2E4)->m_left = (exe_d::RbNode1dh*)g_exe_d_00CCF2E4;
    ((exe_d::RbNode1dh*)g_exe_d_00CCF2E4)->m_right = (exe_d::RbNode1dh*)g_exe_d_00CCF2E4;
}

// FUNCTION: SpinTires.exe 0x004698d0 _FUN_004698d0 size=49
// RELOC: 0x1 DIR32 _g_exe_d_00CCE2B0
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x14 DIR32 _g_exe_d_00CCE2B0
// RELOC: 0x1e DIR32 _g_exe_d_00CCE2B4
// RELOC: 0x28 DIR32 _g_exe_d_00CCE2B8
extern "C" void FUN_004698d0(void) {
    if (g_exe_d_00CCE2B0 != 0) {
        operator delete((void*)g_exe_d_00CCE2B0);
    }
    g_exe_d_00CCE2B0 = 0;
    g_exe_d_00CCE2B4 = 0;
    g_exe_d_00CCE2B8 = 0;
}

// ---- global delete helpers (`operator delete(<global>);`, 13x 13B) ----
extern "C" void* g_exe_d_00CCE348;

// FUNCTION: SpinTires.exe 0x00469560 _FUN_00469560 size=13
// RELOC: 0x1 DIR32 _g_exe_d_00CCE2A4
extern "C" void FUN_00469560(void) { operator delete((void*)g_exe_d_00CCE2A4); }
// FUNCTION: SpinTires.exe 0x00469570 _FUN_00469570 size=13
// RELOC: 0x1 DIR32 _g_exe_d_00CCE2BC
extern "C" void FUN_00469570(void) { operator delete(*(void**)&g_exe_d_00CCE2BC); }
// FUNCTION: SpinTires.exe 0x004695b0 _FUN_004695b0 size=13
// RELOC: 0x1 DIR32 _g_exe_d_00CCF2CC
extern "C" void FUN_004695b0(void) { operator delete(*(void**)&g_exe_d_00CCF2CC); }
// FUNCTION: SpinTires.exe 0x004695c0 _FUN_004695c0 size=13
// RELOC: 0x1 DIR32 _g_exe_d_00CCE2BC
extern "C" void FUN_004695c0(void) { operator delete(*(void**)&g_exe_d_00CCE2BC); }
// FUNCTION: SpinTires.exe 0x00469600 _FUN_00469600 size=13
// RELOC: 0x1 DIR32 _g_exe_d_00CCF2CC
extern "C" void FUN_00469600(void) { operator delete(*(void**)&g_exe_d_00CCF2CC); }
// FUNCTION: SpinTires.exe 0x00469610 _FUN_00469610 size=13
// RELOC: 0x1 DIR32 _g_exe_d_00CCE2BC
extern "C" void FUN_00469610(void) { operator delete(*(void**)&g_exe_d_00CCE2BC); }
// FUNCTION: SpinTires.exe 0x00469650 _FUN_00469650 size=13
// RELOC: 0x1 DIR32 _g_exe_d_00CCF2CC
extern "C" void FUN_00469650(void) { operator delete(*(void**)&g_exe_d_00CCF2CC); }
// FUNCTION: SpinTires.exe 0x00469660 _FUN_00469660 size=13
// RELOC: 0x1 DIR32 _g_exe_d_00CCE2BC
extern "C" void FUN_00469660(void) { operator delete(*(void**)&g_exe_d_00CCE2BC); }
// FUNCTION: SpinTires.exe 0x004696a0 _FUN_004696a0 size=13
// RELOC: 0x1 DIR32 _g_exe_d_00CCF2CC
extern "C" void FUN_004696a0(void) { operator delete(*(void**)&g_exe_d_00CCF2CC); }
// FUNCTION: SpinTires.exe 0x00469960 _FUN_00469960 size=13
// RELOC: 0x1 DIR32 _g_exe_d_00CCE2A4
extern "C" void FUN_00469960(void) { operator delete((void*)g_exe_d_00CCE2A4); }
// FUNCTION: SpinTires.exe 0x0046abf0 _FUN_0046abf0 size=13
// RELOC: 0x1 DIR32 _g_exe_d_00CCF2CC
extern "C" void FUN_0046abf0(void) { operator delete(*(void**)&g_exe_d_00CCF2CC); }
// FUNCTION: SpinTires.exe 0x00474640 _FUN_00474640 size=13
// RELOC: 0x1 DIR32 _g_exe_d_00CCE348
extern "C" void FUN_00474640(void) { operator delete((void*)g_exe_d_00CCE348); }
// FUNCTION: SpinTires.exe 0x00474a30 _FUN_00474a30 size=13
// RELOC: 0x1 DIR32 _g_exe_d_00CCE348
extern "C" void FUN_00474a30(void) { operator delete((void*)g_exe_d_00CCE348); }

// ---- 4-arg guard + dispatch (verified fields +0x10..+0x24) ----
// Two identical 52-byte instantiations (0x004795b0, 0x0047fe00) of one shape:
// the second/third arguments are compared against +0x10/+0x14, both fields are
// then cleared and a function pointer at +0x20 is called with `this` =
// *(void**)(+0x24) + (+0x18) and the first two arguments.
namespace exe_d {
typedef void(__thiscall* Vfn)(void* self, int a, int b);
struct GateTagA {};
struct GateTagB {};
template <class T>
struct SGate {
    u8 m_pad[0x10];
    int m_10;
    int m_14;
    int m_18;
    u8 m_pad20[4];
    Vfn m_fn20;
    void* m_24;
    void f(int a, int b, int c, int d);
};
template <class T>
void SGate<T>::f(int a, int b, int c, int d) {
    if (c != m_10 || d != m_14) {
        return;
    }
    m_10 = 0;
    m_14 = 0;
    m_fn20((char*)m_24 + m_18, a, b);
}
}
DECOMP_OFFSET_ASSERT(exe_d::SGate<exe_d::GateTagA>, m_10, 0x10);
DECOMP_OFFSET_ASSERT(exe_d::SGate<exe_d::GateTagA>, m_14, 0x14);
DECOMP_OFFSET_ASSERT(exe_d::SGate<exe_d::GateTagA>, m_18, 0x18);
DECOMP_OFFSET_ASSERT(exe_d::SGate<exe_d::GateTagA>, m_fn20, 0x20);
DECOMP_OFFSET_ASSERT(exe_d::SGate<exe_d::GateTagA>, m_24, 0x24);
template struct exe_d::SGate<exe_d::GateTagA>;
template struct exe_d::SGate<exe_d::GateTagB>;

// FUNCTION: SpinTires.exe 0x004795b0 ?f@?$SGate@UGateTagA@exe_d@@@exe_d@@QAEXHHHH@Z size=52
// FUNCTION: SpinTires.exe 0x0047fe00 ?f@?$SGate@UGateTagB@exe_d@@@exe_d@@QAEXHHHH@Z size=52

// ---- interface dispatch thunks: `jmp [this+0x10]` with this' = this->+0x0c ----
// 13 identical 10-byte instantiations (0x00462470 .. 0x00462bf0, stride 0xa0).
namespace exe_d {
struct DispTagA {};
struct DispTagB {};
struct DispTagC {};
template <class T>
struct SDisp {
    u8 m_pad[0x0c];
    void* m_iface;
    void(__thiscall* m_fn)(void* self);
    void f();
};
template <class T>
void SDisp<T>::f() {
    m_fn(m_iface);
}
}
template struct exe_d::SDisp<exe_d::DispTagA>;

// Residual diff (97.5%, register/schedule): the target loads the function
// pointer into EDX (`mov edx,[eax+0x10]; jmp edx`); single-TU MSVC reuses EAX
// (`mov eax,[eax+0x10]; jmp eax`) for every spelling tried (void/int/pointer
// return, fn local first, cast at call site, fields swapped). Same instruction
// multiset and CFG; the 13 twins share the shape, so only one is claimed.
// FUNCTION: SpinTires.exe 0x00462470 ?f@?$SDisp@UDispTagA@exe_d@@@exe_d@@QAEXXZ size=10

// ---- 13x 18B `__thiscall` COM-proxy forwarders ----
// `m_fn(m_iface, a)` with 4 stack args (ret 16); m_iface at +0xc, m_fn at +0x10.
namespace exe_d {
struct Proxy18Tag0 {};
struct Proxy18Tag1 {};
struct Proxy18Tag2 {};
struct Proxy18Tag3 {};
struct Proxy18Tag4 {};
struct Proxy18Tag5 {};
struct Proxy18Tag6 {};
struct Proxy18Tag7 {};
struct Proxy18Tag8 {};
struct Proxy18Tag9 {};
struct Proxy18TagA {};
struct Proxy18TagB {};
struct Proxy18TagC {};
template <class T>
struct SProxy18 {
    u8 m_pad[0x0c];
    void* m_iface;
    void (__thiscall* m_fn)(void* self, int a);
    void call(int a, int b, int c, int d) { m_fn(m_iface, a); }
};
template struct SProxy18<Proxy18Tag0>;
template struct SProxy18<Proxy18Tag1>;
template struct SProxy18<Proxy18Tag2>;
template struct SProxy18<Proxy18Tag3>;
template struct SProxy18<Proxy18Tag4>;
template struct SProxy18<Proxy18Tag5>;
template struct SProxy18<Proxy18Tag6>;
template struct SProxy18<Proxy18Tag7>;
template struct SProxy18<Proxy18Tag8>;
template struct SProxy18<Proxy18Tag9>;
template struct SProxy18<Proxy18TagA>;
template struct SProxy18<Proxy18TagB>;
template struct SProxy18<Proxy18TagC>;
}
DECOMP_OFFSET_ASSERT(exe_d::SProxy18<exe_d::Proxy18Tag0>, m_iface, 0x0c);
DECOMP_OFFSET_ASSERT(exe_d::SProxy18<exe_d::Proxy18Tag0>, m_fn, 0x10);

// FUNCTION: SpinTires.exe 0x00462480 ?call@?$SProxy18@UProxy18Tag0@exe_d@@@exe_d@@QAEXHHHH@Z size=18
// FUNCTION: SpinTires.exe 0x00462520 ?call@?$SProxy18@UProxy18Tag1@exe_d@@@exe_d@@QAEXHHHH@Z size=18
// FUNCTION: SpinTires.exe 0x004625c0 ?call@?$SProxy18@UProxy18Tag2@exe_d@@@exe_d@@QAEXHHHH@Z size=18
// FUNCTION: SpinTires.exe 0x00462660 ?call@?$SProxy18@UProxy18Tag3@exe_d@@@exe_d@@QAEXHHHH@Z size=18
// FUNCTION: SpinTires.exe 0x00462700 ?call@?$SProxy18@UProxy18Tag4@exe_d@@@exe_d@@QAEXHHHH@Z size=18
// FUNCTION: SpinTires.exe 0x004627a0 ?call@?$SProxy18@UProxy18Tag5@exe_d@@@exe_d@@QAEXHHHH@Z size=18
// FUNCTION: SpinTires.exe 0x00462840 ?call@?$SProxy18@UProxy18Tag6@exe_d@@@exe_d@@QAEXHHHH@Z size=18
// FUNCTION: SpinTires.exe 0x004628e0 ?call@?$SProxy18@UProxy18Tag7@exe_d@@@exe_d@@QAEXHHHH@Z size=18
// FUNCTION: SpinTires.exe 0x00462980 ?call@?$SProxy18@UProxy18Tag8@exe_d@@@exe_d@@QAEXHHHH@Z size=18
// FUNCTION: SpinTires.exe 0x00462a20 ?call@?$SProxy18@UProxy18Tag9@exe_d@@@exe_d@@QAEXHHHH@Z size=18
// FUNCTION: SpinTires.exe 0x00462ac0 ?call@?$SProxy18@UProxy18TagA@exe_d@@@exe_d@@QAEXHHHH@Z size=18
// FUNCTION: SpinTires.exe 0x00462b60 ?call@?$SProxy18@UProxy18TagB@exe_d@@@exe_d@@QAEXHHHH@Z size=18
// FUNCTION: SpinTires.exe 0x00462c00 ?call@?$SProxy18@UProxy18TagC@exe_d@@@exe_d@@QAEXHHHH@Z size=18

// ---- 13B / 21B `__thiscall` offset-proxy forwarders ----
// `m_fn(m_base + m_off)` (13B tail call) and `m_fn(m_base + m_off, a)` (21B,
// ret 16); m_base +0xc, m_fn +0x10, m_off +0x14.
namespace exe_d {
struct ProxyOffTag0 {};
struct ProxyOffTag1 {};
struct ProxyOffTag2 {};
struct ProxyOffTag3 {};
struct ProxyOffTag4 {};
template <class T>
struct SProxyOff {
    u8 m_pad[0x0c];
    void* m_base;
    void (__thiscall* m_fn)(void* self);
    int m_off;
    void tail() { m_fn((char*)m_base + m_off); }
    void call(int a, int b, int c, int d) {
        ((void (__thiscall*)(void*, int))m_fn)((char*)m_base + m_off, a);
    }
};
template struct SProxyOff<ProxyOffTag0>;
template struct SProxyOff<ProxyOffTag1>;
template struct SProxyOff<ProxyOffTag2>;
template struct SProxyOff<ProxyOffTag3>;
template struct SProxyOff<ProxyOffTag4>;
}
DECOMP_OFFSET_ASSERT(exe_d::SProxyOff<exe_d::ProxyOffTag0>, m_base, 0x0c);
DECOMP_OFFSET_ASSERT(exe_d::SProxyOff<exe_d::ProxyOffTag0>, m_fn, 0x10);
DECOMP_OFFSET_ASSERT(exe_d::SProxyOff<exe_d::ProxyOffTag0>, m_off, 0x14);

// Residue on `tail` (98.0%, register/schedule): target loads the function
// pointer into EDX (`mov edx,[eax+0x10]; jmp edx`); single-TU MSVC reuses EAX
// (same documented LTCG residual as `SDisp::f` at 0x00462470).
// FUNCTION: SpinTires.exe 0x004742c0 ?tail@?$SProxyOff@UProxyOffTag0@exe_d@@@exe_d@@QAEXXZ size=13
// FUNCTION: SpinTires.exe 0x004742d0 ?call@?$SProxyOff@UProxyOffTag0@exe_d@@@exe_d@@QAEXHHHH@Z size=21
// FUNCTION: SpinTires.exe 0x0047f8d0 ?tail@?$SProxyOff@UProxyOffTag1@exe_d@@@exe_d@@QAEXXZ size=13
// FUNCTION: SpinTires.exe 0x0047f8e0 ?call@?$SProxyOff@UProxyOffTag1@exe_d@@@exe_d@@QAEXHHHH@Z size=21
// FUNCTION: SpinTires.exe 0x0047f970 ?tail@?$SProxyOff@UProxyOffTag2@exe_d@@@exe_d@@QAEXXZ size=13
// FUNCTION: SpinTires.exe 0x0047f980 ?call@?$SProxyOff@UProxyOffTag2@exe_d@@@exe_d@@QAEXHHHH@Z size=21
// FUNCTION: SpinTires.exe 0x0047fa10 ?tail@?$SProxyOff@UProxyOffTag3@exe_d@@@exe_d@@QAEXXZ size=13
// FUNCTION: SpinTires.exe 0x0047fa20 ?call@?$SProxyOff@UProxyOffTag3@exe_d@@@exe_d@@QAEXHHHH@Z size=21
// FUNCTION: SpinTires.exe 0x0047fab0 ?tail@?$SProxyOff@UProxyOffTag4@exe_d@@@exe_d@@QAEXXZ size=13
// FUNCTION: SpinTires.exe 0x0047fac0 ?call@?$SProxyOff@UProxyOffTag4@exe_d@@@exe_d@@QAEXHHHH@Z size=21

// ---- 30B `__thiscall` clear-and-forward (4 instantiations) ----
// Clears +0x10/+0x14, calls `m_fn(m_base + m_off, a, 0)` (ret 4).
namespace exe_d {
struct ProxyResetTag0 {};
struct ProxyResetTag1 {};
struct ProxyResetTag2 {};
struct ProxyResetTag3 {};
template <class T>
struct SProxyReset {
    u8 m_pad[0x10];
    int m_10;
    int m_14;
    int m_off;
    u8 m_pad1c[4];
    void (__thiscall* m_fn)(void* self, int a, int b);
    void* m_base;
    void call(int a) {
        int zero = 0;
        m_10 = zero;
        m_14 = zero;
        m_fn((char*)m_base + m_off, a, zero);
    }
};
template struct SProxyReset<ProxyResetTag0>;
template struct SProxyReset<ProxyResetTag1>;
template struct SProxyReset<ProxyResetTag2>;
template struct SProxyReset<ProxyResetTag3>;
}
DECOMP_OFFSET_ASSERT(exe_d::SProxyReset<exe_d::ProxyResetTag0>, m_10, 0x10);
DECOMP_OFFSET_ASSERT(exe_d::SProxyReset<exe_d::ProxyResetTag0>, m_14, 0x14);
DECOMP_OFFSET_ASSERT(exe_d::SProxyReset<exe_d::ProxyResetTag0>, m_off, 0x18);
DECOMP_OFFSET_ASSERT(exe_d::SProxyReset<exe_d::ProxyResetTag0>, m_fn, 0x20);
DECOMP_OFFSET_ASSERT(exe_d::SProxyReset<exe_d::ProxyResetTag0>, m_base, 0x24);

// FUNCTION: SpinTires.exe 0x00479590 ?call@?$SProxyReset@UProxyResetTag0@exe_d@@@exe_d@@QAEXH@Z size=30
// FUNCTION: SpinTires.exe 0x0047fba0 ?call@?$SProxyReset@UProxyResetTag1@exe_d@@@exe_d@@QAEXH@Z size=30
// FUNCTION: SpinTires.exe 0x0047fcc0 ?call@?$SProxyReset@UProxyResetTag2@exe_d@@@exe_d@@QAEXH@Z size=30
// FUNCTION: SpinTires.exe 0x0047fde0 ?call@?$SProxyReset@UProxyResetTag3@exe_d@@@exe_d@@QAEXH@Z size=30

// ---- init-and-return-global wrappers, cdecl leaf thunks, string dtors ----
extern "C" void FUN_004699c0(void);
extern "C" void FUN_0046a920(void);
extern "C" void __stdcall FUN_00a4e090(int);
extern "C" void FUN_00467e80(void);
extern "C" void FUN_00475650(void);

// FUNCTION: SpinTires.exe 0x00468c60 _FUN_00468c60 size=11
// RELOC: 0x6 DIR32 _g_exe_d_00CCE2BC
extern "C" void* FUN_00468c60(void) { FUN_004699c0(); return &g_exe_d_00CCE2BC; }

// FUNCTION: SpinTires.exe 0x00469370 _FUN_00469370 size=11
// RELOC: 0x6 DIR32 _g_exe_d_00CCF2CC
extern "C" void* FUN_00469370(void) { FUN_0046a920(); return &g_exe_d_00CCF2CC; }

// FUNCTION: SpinTires.exe 0x00473a20 _FUN_00473a20 size=8
// RELOC: 0x3 REL32 _FUN_00a4e090@4
extern "C" void FUN_00473a20(void) { FUN_00a4e090(4); }

// FUNCTION: SpinTires.exe 0x00467d30 _FUN_00467d30 size=5
// RELOC: 0x1 REL32 _FUN_00467e80
extern "C" void FUN_00467d30(void) { FUN_00467e80(); }

// FUNCTION: SpinTires.exe 0x00475540 _FUN_00475540 size=5
// RELOC: 0x1 REL32 _FUN_00475650
extern "C" void FUN_00475540(void) { FUN_00475650(); }

// `jmp [__imp_??1?$basic_string@...@std@@QAE@XZ]`: destructor of a struct
// whose only member is a std::string (4 identical instantiations).
struct ExeDStrTag0 {};
struct ExeDStrTag1 {};
struct ExeDStrTag2 {};
struct ExeDStrTag3 {};
template <class T>
struct ExeDStrT {
    std::string m_s;
    ~ExeDStrT();
};
template <class T>
ExeDStrT<T>::~ExeDStrT() {}
template struct ExeDStrT<ExeDStrTag0>;
template struct ExeDStrT<ExeDStrTag1>;
template struct ExeDStrT<ExeDStrTag2>;
template struct ExeDStrT<ExeDStrTag3>;
DECOMP_SIZE_ASSERT(ExeDStrT<ExeDStrTag0>, 0x1c);

// FUNCTION: SpinTires.exe 0x004602f0 ??1?$ExeDStrT@UExeDStrTag0@@@@QAE@XZ size=6
// FUNCTION: SpinTires.exe 0x00478e50 ??1?$ExeDStrT@UExeDStrTag1@@@@QAE@XZ size=6
// FUNCTION: SpinTires.exe 0x0047d7a0 ??1?$ExeDStrT@UExeDStrTag2@@@@QAE@XZ size=6
// FUNCTION: SpinTires.exe 0x0047dec0 ??1?$ExeDStrT@UExeDStrTag3@@@@QAE@XZ size=6

// 9B MI-adjusted destructor: `add ecx, 8; jmp [__imp_~basic_string]`.
struct ExeDStrDerived {
    u8 m_pad[8];
    ExeDStrT<ExeDStrTag0> m_base;
    ~ExeDStrDerived();
};
ExeDStrDerived::~ExeDStrDerived() {}

// FUNCTION: SpinTires.exe 0x00475550 ??1ExeDStrDerived@@QAE@XZ size=9

// 14B thiscall tail call: `m_p->m_fn(this)` after storing 0x12c at +0x6c.
struct ExeDTail14;
struct ExeDInner14 {
    u8 m_pad[0x4c];
    void (__thiscall* m_fn)(ExeDTail14* self);
};
struct ExeDTail14 {
    ExeDInner14* m_p;
    u8 m_pad[0x68];
    int m_6c;
    void f();
};
void ExeDTail14::f() {
    void (__thiscall* fn)(ExeDTail14*) = m_p->m_fn;
    m_6c = 0x12c;
    fn(this);
}
DECOMP_OFFSET_ASSERT(ExeDInner14, m_fn, 0x4c);
DECOMP_OFFSET_ASSERT(ExeDTail14, m_6c, 0x6c);

// Residue (97.5%, register/schedule): target loads the callee into EDX
// (`mov edx,[eax+0x4c]; ... jmp edx`), single-TU MSVC reuses EAX
// (same LTCG tail-call register residual as `SDisp::f`).
// FUNCTION: SpinTires.exe 0x00473a60 ?f@ExeDTail14@@QAEXXZ size=14

// ---------------------------------------------------------------------------
// Remaining unclaimed entries in 0x00460000..0x0047ffff are blocked (documented
// here instead of forcing a match):
//  - LTCG custom-register ABI (class 5): `this`/count/source in EAX/ECX/EDX at
//    entry - field getters (`mov 0x4(%eax),%eax; ret`), `mov $0,(%eax); ret`
//    clears, `mov (%eax),%ecx; push ecx; call operator_delete; pop ecx; ret`
//    release helpers, `add $N,%eax; ret` address getters, copy loops, and the
//    `push esi; mov eax,esi; call X; mov esi,eax; pop esi; ret` factories.
//  - EH frames: the `mov fs:0,eax; push -1; push <handler>; ...` prologue bakes
//    the handler address in as a raw immediate (the exe has no .reloc), so the
//    base's `__ehhandler$...` relocation can never agree with the target.
//  - MI adjustor thunks (`sub $N,%ecx; jmp X`): need the full class hierarchy
//    that emits them; not verifiable from a leaf.
//  - Second-pass largest residual families (all class 5):
//      79x 10B `mov (%eax),%ecx; push ecx; call operator_delete; pop ecx; ret`
//      67x 32B `mov $I,%ecx; call; mov %esi,(%eax); mov %eax,(%esi); ...`
//      15x 20B `test %ecx,%ecx; ja; push 0; call operator_new; ...; jmp 0x460ff0`
//      29x 7B `push %ecx; movb 3(%esp),%al; pop %ecx; ret` high-byte extractors
//      ~40x 32..37B `push %ecx; movb $0,(%esp); ... call <EH helper>` wrappers
//        (EDI/ESI pass-through into 0x0046f810 / 0x00460ba0 / 0x00460af0)
// ---------------------------------------------------------------------------

// === WAVE 30 BEGIN ===
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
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
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043f5b0(void) { return 0x00ccf07cu; }
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043f5a0(void) { return 0x00ccf078u; }
extern "C" __declspec(noinline) unsigned int __cdecl FUN_004803c0(void) { return 0x00ccf0e0u; }

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00460ff0(u32);
// FUNCTION: SpinTires.exe 0x00461040 @FUN_00461040@4 size=20
// RELOC: 0x10 REL32 @FUN_00460ff0@4
extern "C" void __fastcall FUN_00461040(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00460ff0(n);
}

// FUNCTION: SpinTires.exe 0x00461180 _FUN_00461180 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00461180(u32 p) { SetTls28(p); }

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00467380(u32);
// FUNCTION: SpinTires.exe 0x004649a0 @FUN_004649a0@4 size=20
// RELOC: 0x10 REL32 @FUN_00467380@4
extern "C" void __fastcall FUN_004649a0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00467380(n);
}

extern "C" int __fastcall FUN_00467590(int);
// FUNCTION: SpinTires.exe 0x00466e60 _FUN_00466e60 size=10
// RELOC: 0x6 REL32 @FUN_00467590@4
extern "C" int __cdecl FUN_00466e60() { return FUN_00467590(1); }

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_004683a0(u32);
// FUNCTION: SpinTires.exe 0x00467e10 @FUN_00467e10@4 size=20
// RELOC: 0x10 REL32 @FUN_004683a0@4
extern "C" void __fastcall FUN_00467e10(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004683a0(n);
}

struct CtorStd_004688f0 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00b35920(void*);
// FUNCTION: SpinTires.exe 0x004688f0 ?Init@CtorStd_004688f0@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b35920@4
void* __thiscall CtorStd_004688f0::Init(u32 flags) {
    FUN_00b35920(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00468a50 _FUN_00468a50 size=15
extern "C" bool __cdecl FUN_00468a50(void) {
    return *(void**)FUN_004696b0() != 0;
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0046eb00(u32);
// FUNCTION: SpinTires.exe 0x0046b110 @FUN_0046b110@4 size=20
// RELOC: 0x10 REL32 @FUN_0046eb00@4
extern "C" void __fastcall FUN_0046b110(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0046eb00(n);
}

extern "C" int __fastcall FUN_0046ecf0(int);
// FUNCTION: SpinTires.exe 0x0046e4d0 _FUN_0046e4d0 size=10
// RELOC: 0x6 REL32 @FUN_0046ecf0@4
extern "C" int __cdecl FUN_0046e4d0() { return FUN_0046ecf0(1); }

extern "C" int __fastcall FUN_0046ed80(int);
// FUNCTION: SpinTires.exe 0x0046e570 _FUN_0046e570 size=10
// RELOC: 0x6 REL32 @FUN_0046ed80@4
extern "C" int __cdecl FUN_0046e570() { return FUN_0046ed80(1); }

extern "C" int __fastcall FUN_0046ee20(int);
// FUNCTION: SpinTires.exe 0x0046e6f0 _FUN_0046e6f0 size=10
// RELOC: 0x6 REL32 @FUN_0046ee20@4
extern "C" int __cdecl FUN_0046e6f0() { return FUN_0046ee20(1); }

struct CtorStd_0046f280 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00b325c0(void*);
// FUNCTION: SpinTires.exe 0x0046f280 ?Init@CtorStd_0046f280@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b325c0@4
void* __thiscall CtorStd_0046f280::Init(u32 flags) {
    FUN_00b325c0(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0046f7a0(u32);
// FUNCTION: SpinTires.exe 0x0046f720 @FUN_0046f720@4 size=20
// RELOC: 0x10 REL32 @FUN_0046f7a0@4
extern "C" void __fastcall FUN_0046f720(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0046f7a0(n);
}

struct CtorStd_0046f8e0 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00b30e10(void*);
// FUNCTION: SpinTires.exe 0x0046f8e0 ?Init@CtorStd_0046f8e0@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b30e10@4
void* __thiscall CtorStd_0046f8e0::Init(u32 flags) {
    FUN_00b30e10(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00473180(u32);
// FUNCTION: SpinTires.exe 0x00471250 @FUN_00471250@4 size=20
// RELOC: 0x10 REL32 @FUN_00473180@4
extern "C" void __fastcall FUN_00471250(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00473180(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00473270(u32);
// FUNCTION: SpinTires.exe 0x00471520 @FUN_00471520@4 size=20
// RELOC: 0x10 REL32 @FUN_00473270@4
extern "C" void __fastcall FUN_00471520(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00473270(n);
}

extern "C" int __fastcall FUN_00473310(int);
// FUNCTION: SpinTires.exe 0x00472dc0 _FUN_00472dc0 size=10
// RELOC: 0x6 REL32 @FUN_00473310@4
extern "C" int __cdecl FUN_00472dc0() { return FUN_00473310(1); }

extern "C" int __fastcall FUN_004733a0(int);
// FUNCTION: SpinTires.exe 0x00472e80 _FUN_00472e80 size=10
// RELOC: 0x6 REL32 @FUN_004733a0@4
extern "C" int __cdecl FUN_00472e80() { return FUN_004733a0(1); }

struct CtorStd_00473ac0 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00b2ca60(void*);
// FUNCTION: SpinTires.exe 0x00473ac0 ?Init@CtorStd_00473ac0@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b2ca60@4
void* __thiscall CtorStd_00473ac0::Init(u32 flags) {
    FUN_00b2ca60(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

extern "C" __declspec(noinline) static unsigned int W30_Getter_00473dc0(void) { return 0x00ccf0c8u; }
extern "C" unsigned int __cdecl W30_Getter_00473dc0();
// FUNCTION: SpinTires.exe 0x00473ba0 _FUN_00473ba0 size=22
// RELOC: 0x1 REL32 _FUN_00473dc0
extern "C" void __cdecl FUN_00473ba0(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)W30_Getter_00473dc0();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" unsigned int __cdecl FUN_0043f5b0();
// FUNCTION: SpinTires.exe 0x00473bc0 _FUN_00473bc0 size=22
extern "C" void __cdecl FUN_00473bc0(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_0043f5b0();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" unsigned int __cdecl FUN_0043f5a0();
// FUNCTION: SpinTires.exe 0x00473be0 _FUN_00473be0 size=22
extern "C" void __cdecl FUN_00473be0(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_0043f5a0();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" __declspec(noinline) static unsigned int W30_Getter_004696b0(void) { return 0x00ccf0c4u; }
extern "C" unsigned int __cdecl W30_Getter_004696b0();
// FUNCTION: SpinTires.exe 0x00473c00 _FUN_00473c00 size=22
// RELOC: 0x1 REL32 _FUN_004696b0
extern "C" void __cdecl FUN_00473c00(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)W30_Getter_004696b0();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00473fa0(u32);
// FUNCTION: SpinTires.exe 0x00473f50 @FUN_00473f50@4 size=20
// RELOC: 0x10 REL32 @FUN_00473fa0@4
extern "C" void __fastcall FUN_00473f50(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00473fa0(n);
}

struct CtorStd_00474120 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00b2ba10(void*);
// FUNCTION: SpinTires.exe 0x00474120 ?Init@CtorStd_00474120@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b2ba10@4
void* __thiscall CtorStd_00474120::Init(u32 flags) {
    FUN_00b2ba10(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_004741e0 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00b29430(void*);
// FUNCTION: SpinTires.exe 0x004741e0 ?Init@CtorStd_004741e0@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b29430@4
void* __thiscall CtorStd_004741e0::Init(u32 flags) {
    FUN_00b29430(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00474300 _FUN_00474300 size=15
extern "C" bool __cdecl FUN_00474300(void) {
    return *(void**)FUN_004746c0() != 0;
}

extern "C" __declspec(noinline) static unsigned int W30_Getter_004746c0(void) { return 0x00ccf0d0u; }
extern "C" unsigned int __cdecl W30_Getter_004746c0();
// FUNCTION: SpinTires.exe 0x00474330 _FUN_00474330 size=22
// RELOC: 0x1 REL32 _FUN_004746c0
extern "C" void __cdecl FUN_00474330(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)W30_Getter_004746c0();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

// FUNCTION: SpinTires.exe 0x00474350 _FUN_00474350 size=15
extern "C" bool __cdecl FUN_00474350(void) {
    return *(void**)FUN_004746d0() != 0;
}

struct ExeStrD_00474660 {
    u8 m_pad[8];
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_base;
    ~ExeStrD_00474660();
};
DECOMP_OFFSET_ASSERT(ExeStrD_00474660, m_base, 8);
// FUNCTION: SpinTires.exe 0x00474660 ??1ExeStrD_00474660@@QAE@XZ size=9
ExeStrD_00474660::~ExeStrD_00474660() {}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_004752b0(u32);
// FUNCTION: SpinTires.exe 0x00474f30 @FUN_00474f30@4 size=20
// RELOC: 0x10 REL32 @FUN_004752b0@4
extern "C" void __fastcall FUN_00474f30(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004752b0(n);
}

extern "C" void* __fastcall FUN_00475160(void*);
// FUNCTION: SpinTires.exe 0x004750e0 @FUN_004750e0@4 size=12
// RELOC: 0x4 REL32 @FUN_00475160@4
extern "C" void* __fastcall FUN_004750e0(void* self) {
    FUN_00475160(self);
    return self;
}

struct ExeStrD_004756b0 {
    u8 m_pad[8];
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_base;
    ~ExeStrD_004756b0();
};
DECOMP_OFFSET_ASSERT(ExeStrD_004756b0, m_base, 8);
// FUNCTION: SpinTires.exe 0x004756b0 ??1ExeStrD_004756b0@@QAE@XZ size=9
ExeStrD_004756b0::~ExeStrD_004756b0() {}

struct CtorStd_004771c0 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00476810(void*);
// FUNCTION: SpinTires.exe 0x004771c0 ?Init@CtorStd_004771c0@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00476810@4
void* __thiscall CtorStd_004771c0::Init(u32 flags) {
    FUN_00476810(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct ExeStrD_004771e0 {
    u8 m_pad[8];
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_base;
    ~ExeStrD_004771e0();
};
DECOMP_OFFSET_ASSERT(ExeStrD_004771e0, m_base, 8);
// FUNCTION: SpinTires.exe 0x004771e0 ??1ExeStrD_004771e0@@QAE@XZ size=9
ExeStrD_004771e0::~ExeStrD_004771e0() {}

struct CtorStd_00478e20 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00477ce0(void*);
// FUNCTION: SpinTires.exe 0x00478e20 ?Init@CtorStd_00478e20@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00477ce0@4
void* __thiscall CtorStd_00478e20::Init(u32 flags) {
    FUN_00477ce0(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_00478e60 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00b26190(void*);
// FUNCTION: SpinTires.exe 0x00478e60 ?Init@CtorStd_00478e60@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b26190@4
void* __thiscall CtorStd_00478e60::Init(u32 flags) {
    FUN_00b26190(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x004792f0 _FUN_004792f0 size=15
extern "C" bool __cdecl FUN_004792f0(void) {
    return *(void**)FUN_00479f70() != 0;
}

extern "C" __declspec(noinline) static unsigned int W30_Getter_00479f70(void) { return 0x00ccf0d8u; }
extern "C" unsigned int __cdecl W30_Getter_00479f70();
// FUNCTION: SpinTires.exe 0x00479300 _FUN_00479300 size=22
// RELOC: 0x1 REL32 _FUN_00479f70
extern "C" void __cdecl FUN_00479300(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)W30_Getter_00479f70();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

// FUNCTION: SpinTires.exe 0x00479630 _FUN_00479630 size=15
extern "C" bool __cdecl FUN_00479630(void) {
    return *(void**)FUN_0047a210() != 0;
}

extern "C" __declspec(noinline) static unsigned int W30_Getter_0047a210(void) { return 0x00ccf0dcu; }
extern "C" unsigned int __cdecl W30_Getter_0047a210();
// FUNCTION: SpinTires.exe 0x00479640 _FUN_00479640 size=22
// RELOC: 0x1 REL32 _FUN_0047a210
extern "C" void __cdecl FUN_00479640(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)W30_Getter_0047a210();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0047c780(u32);
// FUNCTION: SpinTires.exe 0x0047ab20 @FUN_0047ab20@4 size=20
// RELOC: 0x10 REL32 @FUN_0047c780@4
extern "C" void __fastcall FUN_0047ab20(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0047c780(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0047c880(u32);
// FUNCTION: SpinTires.exe 0x0047af60 @FUN_0047af60@4 size=20
// RELOC: 0x10 REL32 @FUN_0047c880@4
extern "C" void __fastcall FUN_0047af60(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0047c880(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0047c970(u32);
// FUNCTION: SpinTires.exe 0x0047b330 @FUN_0047b330@4 size=20
// RELOC: 0x10 REL32 @FUN_0047c970@4
extern "C" void __fastcall FUN_0047b330(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0047c970(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0047ca70(u32);
// FUNCTION: SpinTires.exe 0x0047b760 @FUN_0047b760@4 size=20
// RELOC: 0x10 REL32 @FUN_0047ca70@4
extern "C" void __fastcall FUN_0047b760(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0047ca70(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0047cb60(u32);
// FUNCTION: SpinTires.exe 0x0047ba20 @FUN_0047ba20@4 size=20
// RELOC: 0x10 REL32 @FUN_0047cb60@4
extern "C" void __fastcall FUN_0047ba20(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0047cb60(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0047cbf0(u32);
// FUNCTION: SpinTires.exe 0x0047bb20 @FUN_0047bb20@4 size=20
// RELOC: 0x10 REL32 @FUN_0047cbf0@4
extern "C" void __fastcall FUN_0047bb20(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0047cbf0(n);
}

extern "C" void* __fastcall FUN_0047c230(void*);
// FUNCTION: SpinTires.exe 0x0047c010 @FUN_0047c010@4 size=12
// RELOC: 0x4 REL32 @FUN_0047c230@4
extern "C" void* __fastcall FUN_0047c010(void* self) {
    FUN_0047c230(self);
    return self;
}

extern "C" void* __fastcall FUN_0047c2d0(void*);
// FUNCTION: SpinTires.exe 0x0047c0b0 @FUN_0047c0b0@4 size=12
// RELOC: 0x4 REL32 @FUN_0047c2d0@4
extern "C" void* __fastcall FUN_0047c0b0(void* self) {
    FUN_0047c2d0(self);
    return self;
}

struct ExeStrD_0047d710 {
    u8 m_pad[8];
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_base;
    ~ExeStrD_0047d710();
};
DECOMP_OFFSET_ASSERT(ExeStrD_0047d710, m_base, 8);
// FUNCTION: SpinTires.exe 0x0047d710 ??1ExeStrD_0047d710@@QAE@XZ size=9
ExeStrD_0047d710::~ExeStrD_0047d710() {}

struct ExeStrD_0047de30 {
    u8 m_pad[8];
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_base;
    ~ExeStrD_0047de30();
};
DECOMP_OFFSET_ASSERT(ExeStrD_0047de30, m_base, 8);
// FUNCTION: SpinTires.exe 0x0047de30 ??1ExeStrD_0047de30@@QAE@XZ size=9
ExeStrD_0047de30::~ExeStrD_0047de30() {}

struct CtorStd_0047f600 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_0047ef80(void*);
// FUNCTION: SpinTires.exe 0x0047f600 ?Init@CtorStd_0047f600@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_0047ef80@4
void* __thiscall CtorStd_0047f600::Init(u32 flags) {
    FUN_0047ef80(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_0047f620 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00b1f050(void*);
// FUNCTION: SpinTires.exe 0x0047f620 ?Init@CtorStd_0047f620@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b1f050@4
void* __thiscall CtorStd_0047f620::Init(u32 flags) {
    FUN_00b1f050(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

extern "C" __declspec(noinline) static unsigned int W30_Getter_004746d0(void) { return 0x00ccf0d4u; }
extern "C" unsigned int __cdecl W30_Getter_004746d0();
// FUNCTION: SpinTires.exe 0x0047fe50 _FUN_0047fe50 size=22
// RELOC: 0x1 REL32 _FUN_004746d0
extern "C" void __cdecl FUN_0047fe50(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)W30_Getter_004746d0();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" unsigned int __cdecl FUN_004803c0();
// FUNCTION: SpinTires.exe 0x0047fea0 _FUN_0047fea0 size=15
extern "C" bool __cdecl FUN_0047fea0(void) {
    return *(void**)FUN_004803c0() != 0;
}

extern "C" unsigned int __cdecl FUN_004803c0();
// FUNCTION: SpinTires.exe 0x0047feb0 _FUN_0047feb0 size=22
extern "C" void __cdecl FUN_0047feb0(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_004803c0();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

// === WAVE 30 END ===

// === WAVE 31 EXACT-TWIN HARVEST (exe_d) ===
namespace exe_d { struct GateTagC {}; struct GateTagD {}; }

// FUNCTION: SpinTires.exe 0x0047fbc0 ?f@?$SGate@UGateTagC@exe_d@@@exe_d@@QAEXHHHH@Z size=52
template struct exe_d::SGate<exe_d::GateTagC>;

// FUNCTION: SpinTires.exe 0x0047fce0 ?f@?$SGate@UGateTagD@exe_d@@@exe_d@@QAEXHHHH@Z size=52
template struct exe_d::SGate<exe_d::GateTagD>;

// === WAVE 38 ===
// Blocked (Class-5 LTCG-ABI wall): 0x00467b20 (372B, exact twin of 0x004557f0 in exe_c).
#include "exe/exe_w38_misc.h"

// FUNCTION: SpinTires.exe 0x00460ff0 ?Alloc@?$AllocChecked@$0CA@$0A@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<32, 0>;
// FUNCTION: SpinTires.exe 0x00467380 ?Alloc@?$AllocChecked@$07$00@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 1>;
// FUNCTION: SpinTires.exe 0x00467590 ?Alloc@?$AllocChecked@$0BI@$01@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 2>;
// FUNCTION: SpinTires.exe 0x00468310 ?Alloc@?$AllocChecked@$03$02@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 3>;
// FUNCTION: SpinTires.exe 0x004683a0 ?Alloc@?$AllocChecked@$03$03@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 4>;
// FUNCTION: SpinTires.exe 0x0046eb00 ?Alloc@?$AllocChecked@$03$04@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 5>;
// FUNCTION: SpinTires.exe 0x0046ebd0 ?Alloc@?$AllocChecked@$0BE@$05@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<20, 6>;
// FUNCTION: SpinTires.exe 0x0046ec50 ?Alloc@?$AllocChecked@$0BA@$06@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 7>;
// FUNCTION: SpinTires.exe 0x0046ecf0 ?Alloc@?$AllocChecked@$0BI@$07@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 8>;
// FUNCTION: SpinTires.exe 0x0046ed80 ?Alloc@?$AllocChecked@$0BI@$08@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 9>;
// FUNCTION: SpinTires.exe 0x0046ee20 ?Alloc@?$AllocChecked@$0CA@$09@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<32, 10>;
// FUNCTION: SpinTires.exe 0x0046f7a0 ?Alloc@?$AllocChecked@$0DI@$0L@@exe_w38@@SIPAXI@Z size=88
template struct exe_w38::AllocChecked<56, 11>;
// FUNCTION: SpinTires.exe 0x00473180 ?Alloc@?$AllocChecked@$0BA@$0M@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 12>;
// FUNCTION: SpinTires.exe 0x00473270 ?Alloc@?$AllocChecked@$03$0N@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 13>;
// FUNCTION: SpinTires.exe 0x00473310 ?Alloc@?$AllocChecked@$0BI@$0O@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 14>;
// FUNCTION: SpinTires.exe 0x004733a0 ?Alloc@?$AllocChecked@$0BI@$0P@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 15>;
// FUNCTION: SpinTires.exe 0x00473fa0 ?Alloc@?$AllocChecked@$0DI@$0BA@@exe_w38@@SIPAXI@Z size=88
template struct exe_w38::AllocChecked<56, 16>;
// FUNCTION: SpinTires.exe 0x004752b0 ?Alloc@?$AllocChecked@$0DA@$0BB@@exe_w38@@SIPAXI@Z size=79
template struct exe_w38::AllocChecked<48, 17>;
// FUNCTION: SpinTires.exe 0x0047c780 ?Alloc@?$AllocChecked@$0DM@$0BC@@exe_w38@@SIPAXI@Z size=84
template struct exe_w38::AllocChecked<60, 18>;
// FUNCTION: SpinTires.exe 0x0047c880 ?Alloc@?$AllocChecked@$0CI@$0BD@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<40, 19>;
// FUNCTION: SpinTires.exe 0x0047c970 ?Alloc@?$AllocChecked@$0CGDA@$0BE@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<9776, 20>;
// FUNCTION: SpinTires.exe 0x0047ca70 ?Alloc@?$AllocChecked@$0CE@$0BF@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<36, 21>;
// FUNCTION: SpinTires.exe 0x0047cb60 ?Alloc@?$AllocChecked@$03$0BG@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 22>;
// FUNCTION: SpinTires.exe 0x0047cbf0 ?Alloc@?$AllocChecked@$0CA@$0BH@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<32, 23>;

// FUNCTION: SpinTires.exe 0x00462f80 ?Erase@?$TreeErase@$0EFI@$0A@@exe_w38@@QAEXPAU?$RbNode@$0EFI@@2@@Z size=59
template struct exe_w38::TreeErase<0x458, 0>;
// FUNCTION: SpinTires.exe 0x004630a0 ?Erase@?$TreeErase@$0EHA@$00@exe_w38@@QAEXPAU?$RbNode@$0EHA@@2@@Z size=59
template struct exe_w38::TreeErase<0x470, 1>;
// FUNCTION: SpinTires.exe 0x004631c0 ?Erase@?$TreeErase@$0EJA@$01@exe_w38@@QAEXPAU?$RbNode@$0EJA@@2@@Z size=59
template struct exe_w38::TreeErase<0x490, 2>;
// FUNCTION: SpinTires.exe 0x004632e0 ?Erase@?$TreeErase@$0EHI@$02@exe_w38@@QAEXPAU?$RbNode@$0EHI@@2@@Z size=59
template struct exe_w38::TreeErase<0x478, 3>;
// FUNCTION: SpinTires.exe 0x00463400 ?Erase@?$TreeErase@$0EDI@$03@exe_w38@@QAEXPAU?$RbNode@$0EDI@@2@@Z size=59
template struct exe_w38::TreeErase<0x438, 4>;
// FUNCTION: SpinTires.exe 0x004639e0 ?Erase@?$TreeErase@$0BE@$04@exe_w38@@QAEXPAU?$RbNode@$0BE@@2@@Z size=53
template struct exe_w38::TreeErase<0x14, 5>;
// FUNCTION: SpinTires.exe 0x00469a60 ?Erase@?$TreeErase@$0BA@$05@exe_w38@@QAEXPAU?$RbNode@$0BA@@2@@Z size=53
template struct exe_w38::TreeErase<0x10, 6>;
// FUNCTION: SpinTires.exe 0x0046a2e0 ?Erase@?$TreeErase@$0BE@$06@exe_w38@@QAEXPAU?$RbNode@$0BE@@2@@Z size=53
template struct exe_w38::TreeErase<0x14, 7>;
// FUNCTION: SpinTires.exe 0x0046d8e0 ?Erase@?$TreeErase@$0O@$07@exe_w38@@QAEXPAU?$RbNode@$0O@@2@@Z size=53
template struct exe_w38::TreeErase<0xe, 8>;
// FUNCTION: SpinTires.exe 0x0046e420 ?Erase@?$TreeErase@$0BE@$08@exe_w38@@QAEXPAU?$RbNode@$0BE@@2@@Z size=53
template struct exe_w38::TreeErase<0x14, 9>;
// FUNCTION: SpinTires.exe 0x0046e630 ?Erase@?$TreeErase@$0BM@$09@exe_w38@@QAEXPAU?$RbNode@$0BM@@2@@Z size=53
template struct exe_w38::TreeErase<0x1c, 10>;
// FUNCTION: SpinTires.exe 0x00472d30 ?Erase@?$TreeErase@$0BE@$0L@@exe_w38@@QAEXPAU?$RbNode@$0BE@@2@@Z size=53
template struct exe_w38::TreeErase<0x14, 11>;
// FUNCTION: SpinTires.exe 0x00472df0 ?Erase@?$TreeErase@$0BE@$0M@@exe_w38@@QAEXPAU?$RbNode@$0BE@@2@@Z size=53
template struct exe_w38::TreeErase<0x14, 12>;

extern "C" void* __fastcall W38_Alloc_0045eff0(u32);
extern "C" void* __fastcall W38_Alloc_0045f050(u32);
extern "C" void* __fastcall W38_Alloc_0045f0b0(u32);
extern "C" void* __fastcall W38_Alloc_0045f110(u32);
extern "C" void* __fastcall W38_Alloc_0045f170(u32);
// FUNCTION: SpinTires.exe 0x004656b0 ?Buynode@?$TreeBuynode@$0EFI@$1?W38_Alloc_0045eff0@@YIPAXI@Z$0A@@exe_w38@@SAPAU?$RbNode@$0EFI@@2@XZ size=61
// RELOC: 0x6 REL32 @W38_Alloc_0045eff0@4
template struct exe_w38::TreeBuynode<0x458, W38_Alloc_0045eff0, 0>;
// FUNCTION: SpinTires.exe 0x00465a60 ?Buynode@?$TreeBuynode@$0EHA@$1?W38_Alloc_0045f050@@YIPAXI@Z$00@exe_w38@@SAPAU?$RbNode@$0EHA@@2@XZ size=61
// RELOC: 0x6 REL32 @W38_Alloc_0045f050@4
template struct exe_w38::TreeBuynode<0x470, W38_Alloc_0045f050, 1>;
// FUNCTION: SpinTires.exe 0x00465e10 ?Buynode@?$TreeBuynode@$0EJA@$1?W38_Alloc_0045f0b0@@YIPAXI@Z$01@exe_w38@@SAPAU?$RbNode@$0EJA@@2@XZ size=61
// RELOC: 0x6 REL32 @W38_Alloc_0045f0b0@4
template struct exe_w38::TreeBuynode<0x490, W38_Alloc_0045f0b0, 2>;
// FUNCTION: SpinTires.exe 0x004661c0 ?Buynode@?$TreeBuynode@$0EHI@$1?W38_Alloc_0045f110@@YIPAXI@Z$02@exe_w38@@SAPAU?$RbNode@$0EHI@@2@XZ size=61
// RELOC: 0x6 REL32 @W38_Alloc_0045f110@4
template struct exe_w38::TreeBuynode<0x478, W38_Alloc_0045f110, 3>;
// FUNCTION: SpinTires.exe 0x00466570 ?Buynode@?$TreeBuynode@$0EDI@$1?W38_Alloc_0045f170@@YIPAXI@Z$03@exe_w38@@SAPAU?$RbNode@$0EDI@@2@XZ size=61
// RELOC: 0x6 REL32 @W38_Alloc_0045f170@4
template struct exe_w38::TreeBuynode<0x438, W38_Alloc_0045f170, 4>;
// FUNCTION: SpinTires.exe 0x00466990 ?Buynode@?$TreeBuynode@$0BE@$1?Alloc@?$AllocChecked@$0BI@$01@exe_w38@@SIPAXI@Z$04@exe_w38@@SAPAU?$RbNode@$0BE@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x14, &exe_w38::AllocChecked<24, 2>::Alloc, 5>;
// FUNCTION: SpinTires.exe 0x0046ce80 ?Buynode@?$TreeBuynode@$0BA@$1?Alloc@?$AllocChecked@$0BE@$05@exe_w38@@SIPAXI@Z$05@exe_w38@@SAPAU?$RbNode@$0BA@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x10, &exe_w38::AllocChecked<20, 6>::Alloc, 6>;
// FUNCTION: SpinTires.exe 0x0046d2e0 ?Buynode@?$TreeBuynode@$0BE@$1?Alloc@?$AllocChecked@$0BI@$07@exe_w38@@SIPAXI@Z$06@exe_w38@@SAPAU?$RbNode@$0BE@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x14, &exe_w38::AllocChecked<24, 8>::Alloc, 7>;
// FUNCTION: SpinTires.exe 0x0046d710 ?Buynode@?$TreeBuynode@$0BE@$1?Alloc@?$AllocChecked@$0BI@$08@exe_w38@@SIPAXI@Z$07@exe_w38@@SAPAU?$RbNode@$0BE@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x14, &exe_w38::AllocChecked<24, 9>::Alloc, 8>;
// FUNCTION: SpinTires.exe 0x0046d920 ?Buynode@?$TreeBuynode@$0O@$1?Alloc@?$AllocChecked@$0BA@$06@exe_w38@@SIPAXI@Z$08@exe_w38@@SAPAU?$RbNode@$0O@@2@XZ size=55
template struct exe_w38::TreeBuynode<0xe, &exe_w38::AllocChecked<16, 7>::Alloc, 9>;
// FUNCTION: SpinTires.exe 0x0046de30 ?Buynode@?$TreeBuynode@$0BM@$1?Alloc@?$AllocChecked@$0CA@$09@exe_w38@@SIPAXI@Z$09@exe_w38@@SAPAU?$RbNode@$0BM@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x1c, &exe_w38::AllocChecked<32, 10>::Alloc, 10>;
// FUNCTION: SpinTires.exe 0x00472520 ?Buynode@?$TreeBuynode@$0BE@$1?Alloc@?$AllocChecked@$0BI@$0O@@exe_w38@@SIPAXI@Z$0L@@exe_w38@@SAPAU?$RbNode@$0BE@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x14, &exe_w38::AllocChecked<24, 14>::Alloc, 11>;
// FUNCTION: SpinTires.exe 0x00472990 ?Buynode@?$TreeBuynode@$0BE@$1?Alloc@?$AllocChecked@$0BI@$0P@@exe_w38@@SIPAXI@Z$0M@@exe_w38@@SAPAU?$RbNode@$0BE@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x14, &exe_w38::AllocChecked<24, 15>::Alloc, 12>;

extern "C" u32 g_W38_exe_d_Vtbl_00c500ec;
extern "C" u32 g_W38_exe_d_Vtbl_00c50124;
extern "C" u32 g_W38_exe_d_Vtbl_00c50484;
extern "C" u32 g_W38_exe_d_Vtbl_00c504d8;
extern "C" u32 g_W38_exe_d_Vtbl_00c50508;
extern "C" u32 g_W38_exe_d_Vtbl_00c50540;
extern "C" u32 g_W38_exe_d_Vtbl_00c50590;
extern "C" u32 g_W38_exe_d_Vtbl_00c50888;
extern "C" u32 g_W38_exe_d_Vtbl_00c508c8;
extern "C" u32 g_W38_exe_d_Vtbl_00c50918;
extern "C" u32 g_W38_exe_d_Vtbl_00c50a18;
extern "C" u32 g_W38_exe_d_Vtbl_00c50ab8;
extern "C" void** __cdecl W38_exe_d_Slot_00414c10(void);
extern "C" void** __cdecl W38_exe_d_Slot_00414c20(void);
extern "C" void** __cdecl W38_exe_d_Slot_0043f590(void);
extern "C" void** __cdecl W38_exe_d_Slot_0043f5a0(void);
extern "C" void** __cdecl W38_exe_d_Slot_004696b0(void);
extern "C" void** __cdecl W38_exe_d_Slot_00473dc0(void);
extern "C" void** __cdecl W38_exe_d_Slot_004741a0(void);
extern "C" void** __cdecl W38_exe_d_Slot_004746c0(void);
extern "C" void** __cdecl W38_exe_d_Slot_004746d0(void);
extern "C" void** __cdecl W38_exe_d_Slot_00479f70(void);
extern "C" void** __cdecl W38_exe_d_Slot_0047a210(void);
extern "C" void** __cdecl W38_exe_d_Slot_004803c0(void);
// FUNCTION: SpinTires.exe 0x00469530 ?Delete@?$DelDtorSlot@$1?g_W38_exe_d_Vtbl_00c500ec@@3IA$1?W38_exe_d_Slot_004696b0@@YAPAPAXXZ$0A@@exe_w38@@QAEPAXI@Z size=42
// RELOC: 0x5 DIR32 _g_W38_exe_d_Vtbl_00c500ec
// RELOC: 0xa REL32 _W38_exe_d_Slot_004696b0
template struct exe_w38::DelDtorSlot<&g_W38_exe_d_Vtbl_00c500ec, W38_exe_d_Slot_004696b0, 0>;
// FUNCTION: SpinTires.exe 0x0046f4a0 ?Delete@?$DelDtorSlot@$1?g_W38_exe_d_Vtbl_00c50124@@3IA$1?W38_exe_d_Slot_00414c20@@YAPAPAXXZ$00@exe_w38@@QAEPAXI@Z size=42
// RELOC: 0x5 DIR32 _g_W38_exe_d_Vtbl_00c50124
// RELOC: 0xa REL32 _W38_exe_d_Slot_00414c20
template struct exe_w38::DelDtorSlot<&g_W38_exe_d_Vtbl_00c50124, W38_exe_d_Slot_00414c20, 1>;
// FUNCTION: SpinTires.exe 0x00470110 ?Delete@?$DelDtorSlot@$1?g_W38_exe_d_Vtbl_00c50484@@3IA$1?W38_exe_d_Slot_0043f5a0@@YAPAPAXXZ$01@exe_w38@@QAEPAXI@Z size=42
// RELOC: 0x5 DIR32 _g_W38_exe_d_Vtbl_00c50484
// RELOC: 0xa REL32 _W38_exe_d_Slot_0043f5a0
template struct exe_w38::DelDtorSlot<&g_W38_exe_d_Vtbl_00c50484, W38_exe_d_Slot_0043f5a0, 2>;
// FUNCTION: SpinTires.exe 0x00473d40 ?Delete@?$DelDtorSlot@$1?g_W38_exe_d_Vtbl_00c504d8@@3IA$1?W38_exe_d_Slot_00414c10@@YAPAPAXXZ$02@exe_w38@@QAEPAXI@Z size=42
// RELOC: 0x5 DIR32 _g_W38_exe_d_Vtbl_00c504d8
// RELOC: 0xa REL32 _W38_exe_d_Slot_00414c10
template struct exe_w38::DelDtorSlot<&g_W38_exe_d_Vtbl_00c504d8, W38_exe_d_Slot_00414c10, 3>;
// FUNCTION: SpinTires.exe 0x00473d70 ?Delete@?$DelDtorSlot@$1?g_W38_exe_d_Vtbl_00c50508@@3IA$1?W38_exe_d_Slot_00473dc0@@YAPAPAXXZ$03@exe_w38@@QAEPAXI@Z size=42
// RELOC: 0x5 DIR32 _g_W38_exe_d_Vtbl_00c50508
// RELOC: 0xa REL32 _W38_exe_d_Slot_00473dc0
template struct exe_w38::DelDtorSlot<&g_W38_exe_d_Vtbl_00c50508, W38_exe_d_Slot_00473dc0, 4>;
// FUNCTION: SpinTires.exe 0x00474170 ?Delete@?$DelDtorSlot@$1?g_W38_exe_d_Vtbl_00c50540@@3IA$1?W38_exe_d_Slot_004741a0@@YAPAPAXXZ$04@exe_w38@@QAEPAXI@Z size=42
// RELOC: 0x5 DIR32 _g_W38_exe_d_Vtbl_00c50540
// RELOC: 0xa REL32 _W38_exe_d_Slot_004741a0
template struct exe_w38::DelDtorSlot<&g_W38_exe_d_Vtbl_00c50540, W38_exe_d_Slot_004741a0, 5>;
// FUNCTION: SpinTires.exe 0x00474610 ?Delete@?$DelDtorSlot@$1?g_W38_exe_d_Vtbl_00c50590@@3IA$1?W38_exe_d_Slot_0043f590@@YAPAPAXXZ$05@exe_w38@@QAEPAXI@Z size=42
// RELOC: 0x5 DIR32 _g_W38_exe_d_Vtbl_00c50590
// RELOC: 0xa REL32 _W38_exe_d_Slot_0043f590
template struct exe_w38::DelDtorSlot<&g_W38_exe_d_Vtbl_00c50590, W38_exe_d_Slot_0043f590, 6>;
// FUNCTION: SpinTires.exe 0x004799c0 ?Delete@?$DelDtorSlot@$1?g_W38_exe_d_Vtbl_00c50888@@3IA$1?W38_exe_d_Slot_004746d0@@YAPAPAXXZ$06@exe_w38@@QAEPAXI@Z size=42
// RELOC: 0x5 DIR32 _g_W38_exe_d_Vtbl_00c50888
// RELOC: 0xa REL32 _W38_exe_d_Slot_004746d0
template struct exe_w38::DelDtorSlot<&g_W38_exe_d_Vtbl_00c50888, W38_exe_d_Slot_004746d0, 7>;
// FUNCTION: SpinTires.exe 0x00479a10 ?Delete@?$DelDtorSlot@$1?g_W38_exe_d_Vtbl_00c508c8@@3IA$1?W38_exe_d_Slot_00479f70@@YAPAPAXXZ$07@exe_w38@@QAEPAXI@Z size=42
// RELOC: 0x5 DIR32 _g_W38_exe_d_Vtbl_00c508c8
// RELOC: 0xa REL32 _W38_exe_d_Slot_00479f70
template struct exe_w38::DelDtorSlot<&g_W38_exe_d_Vtbl_00c508c8, W38_exe_d_Slot_00479f70, 8>;
// FUNCTION: SpinTires.exe 0x00479a50 ?Delete@?$DelDtorSlot@$1?g_W38_exe_d_Vtbl_00c50918@@3IA$1?W38_exe_d_Slot_0047a210@@YAPAPAXXZ$08@exe_w38@@QAEPAXI@Z size=42
// RELOC: 0x5 DIR32 _g_W38_exe_d_Vtbl_00c50918
// RELOC: 0xa REL32 _W38_exe_d_Slot_0047a210
template struct exe_w38::DelDtorSlot<&g_W38_exe_d_Vtbl_00c50918, W38_exe_d_Slot_0047a210, 9>;
// FUNCTION: SpinTires.exe 0x0047fed0 ?Delete@?$DelDtorSlot@$1?g_W38_exe_d_Vtbl_00c50a18@@3IA$1?W38_exe_d_Slot_004746c0@@YAPAPAXXZ$09@exe_w38@@QAEPAXI@Z size=42
// RELOC: 0x5 DIR32 _g_W38_exe_d_Vtbl_00c50a18
// RELOC: 0xa REL32 _W38_exe_d_Slot_004746c0
template struct exe_w38::DelDtorSlot<&g_W38_exe_d_Vtbl_00c50a18, W38_exe_d_Slot_004746c0, 10>;
// FUNCTION: SpinTires.exe 0x0047ff10 ?Delete@?$DelDtorSlot@$1?g_W38_exe_d_Vtbl_00c50ab8@@3IA$1?W38_exe_d_Slot_004803c0@@YAPAPAXXZ$0L@@exe_w38@@QAEPAXI@Z size=42
// RELOC: 0x5 DIR32 _g_W38_exe_d_Vtbl_00c50ab8
// RELOC: 0xa REL32 _W38_exe_d_Slot_004803c0
template struct exe_w38::DelDtorSlot<&g_W38_exe_d_Vtbl_00c50ab8, W38_exe_d_Slot_004803c0, 11>;

extern "C" void* __fastcall W38_exe_d_AuxAlloc_00404710(u32);
extern "C" void* g_W38_exe_d_Aux_00cce2a4;
extern "C" void* g_W38_exe_d_Aux_00cce2bc;
extern "C" void* g_W38_exe_d_Aux_00cce348;
extern "C" void* g_W38_exe_d_Aux_00ccf2cc;
// FUNCTION: SpinTires.exe 0x00469930 ?Init@?$AuxGlobalInit@$1?g_W38_exe_d_Aux_00cce2a4@@3PAXA$1?W38_exe_d_AuxAlloc_00404710@@YIPAXI@Z$0A@@exe_w38@@SGPAXH@Z size=48
// RELOC: 0x6 REL32 @W38_exe_d_AuxAlloc_00404710@4
// RELOC: 0x10 DIR32 _g_W38_exe_d_Aux_00cce2a4
// RELOC: 0x15 DIR32 _g_W38_exe_d_Aux_00cce2a4
// RELOC: 0x1a DIR32 _g_W38_exe_d_Aux_00cce2a4
// RELOC: 0x24 DIR32 _g_W38_exe_d_Aux_00cce2a4
// RELOC: 0x29 DIR32 _g_W38_exe_d_Aux_00cce2a4
template struct exe_w38::AuxGlobalInit<&g_W38_exe_d_Aux_00cce2a4, W38_exe_d_AuxAlloc_00404710, 0>;
// FUNCTION: SpinTires.exe 0x0046b0c0 ?Init@?$AuxGlobalInit@$1?g_W38_exe_d_Aux_00cce2a4@@3PAXA$1?W38_exe_d_AuxAlloc_00404710@@YIPAXI@Z$00@exe_w38@@SGPAXH@Z size=48
// RELOC: 0x6 REL32 @W38_exe_d_AuxAlloc_00404710@4
// RELOC: 0x10 DIR32 _g_W38_exe_d_Aux_00cce2a4
// RELOC: 0x15 DIR32 _g_W38_exe_d_Aux_00cce2a4
// RELOC: 0x1a DIR32 _g_W38_exe_d_Aux_00cce2a4
// RELOC: 0x24 DIR32 _g_W38_exe_d_Aux_00cce2a4
// RELOC: 0x29 DIR32 _g_W38_exe_d_Aux_00cce2a4
template struct exe_w38::AuxGlobalInit<&g_W38_exe_d_Aux_00cce2a4, W38_exe_d_AuxAlloc_00404710, 1>;
// FUNCTION: SpinTires.exe 0x0046b370 ?Init@?$AuxGlobalInit@$1?g_W38_exe_d_Aux_00cce2bc@@3PAXA$1?W38_exe_d_AuxAlloc_00404710@@YIPAXI@Z$01@exe_w38@@SGPAXH@Z size=48
// RELOC: 0x6 REL32 @W38_exe_d_AuxAlloc_00404710@4
// RELOC: 0x10 DIR32 _g_W38_exe_d_Aux_00cce2bc
// RELOC: 0x15 DIR32 _g_W38_exe_d_Aux_00cce2bc
// RELOC: 0x1a DIR32 _g_W38_exe_d_Aux_00cce2bc
// RELOC: 0x24 DIR32 _g_W38_exe_d_Aux_00cce2bc
// RELOC: 0x29 DIR32 _g_W38_exe_d_Aux_00cce2bc
template struct exe_w38::AuxGlobalInit<&g_W38_exe_d_Aux_00cce2bc, W38_exe_d_AuxAlloc_00404710, 2>;
// FUNCTION: SpinTires.exe 0x0046c8b0 ?Init@?$AuxGlobalInit@$1?g_W38_exe_d_Aux_00ccf2cc@@3PAXA$1?W38_exe_d_AuxAlloc_00404710@@YIPAXI@Z$02@exe_w38@@SGPAXH@Z size=48
// RELOC: 0x6 REL32 @W38_exe_d_AuxAlloc_00404710@4
// RELOC: 0x10 DIR32 _g_W38_exe_d_Aux_00ccf2cc
// RELOC: 0x15 DIR32 _g_W38_exe_d_Aux_00ccf2cc
// RELOC: 0x1a DIR32 _g_W38_exe_d_Aux_00ccf2cc
// RELOC: 0x24 DIR32 _g_W38_exe_d_Aux_00ccf2cc
// RELOC: 0x29 DIR32 _g_W38_exe_d_Aux_00ccf2cc
template struct exe_w38::AuxGlobalInit<&g_W38_exe_d_Aux_00ccf2cc, W38_exe_d_AuxAlloc_00404710, 3>;
// FUNCTION: SpinTires.exe 0x0046cec0 ?Init@?$AuxGlobalInit@$1?g_W38_exe_d_Aux_00cce2bc@@3PAXA$1?W38_exe_d_AuxAlloc_00404710@@YIPAXI@Z$03@exe_w38@@SGPAXH@Z size=48
// RELOC: 0x6 REL32 @W38_exe_d_AuxAlloc_00404710@4
// RELOC: 0x10 DIR32 _g_W38_exe_d_Aux_00cce2bc
// RELOC: 0x15 DIR32 _g_W38_exe_d_Aux_00cce2bc
// RELOC: 0x1a DIR32 _g_W38_exe_d_Aux_00cce2bc
// RELOC: 0x24 DIR32 _g_W38_exe_d_Aux_00cce2bc
// RELOC: 0x29 DIR32 _g_W38_exe_d_Aux_00cce2bc
template struct exe_w38::AuxGlobalInit<&g_W38_exe_d_Aux_00cce2bc, W38_exe_d_AuxAlloc_00404710, 4>;
// FUNCTION: SpinTires.exe 0x0046dec0 ?Init@?$AuxGlobalInit@$1?g_W38_exe_d_Aux_00ccf2cc@@3PAXA$1?W38_exe_d_AuxAlloc_00404710@@YIPAXI@Z$04@exe_w38@@SGPAXH@Z size=48
// RELOC: 0x6 REL32 @W38_exe_d_AuxAlloc_00404710@4
// RELOC: 0x10 DIR32 _g_W38_exe_d_Aux_00ccf2cc
// RELOC: 0x15 DIR32 _g_W38_exe_d_Aux_00ccf2cc
// RELOC: 0x1a DIR32 _g_W38_exe_d_Aux_00ccf2cc
// RELOC: 0x24 DIR32 _g_W38_exe_d_Aux_00ccf2cc
// RELOC: 0x29 DIR32 _g_W38_exe_d_Aux_00ccf2cc
template struct exe_w38::AuxGlobalInit<&g_W38_exe_d_Aux_00ccf2cc, W38_exe_d_AuxAlloc_00404710, 5>;
// FUNCTION: SpinTires.exe 0x0046e3e0 ?Init@?$AuxGlobalInit@$1?g_W38_exe_d_Aux_00cce2bc@@3PAXA$1?W38_exe_d_AuxAlloc_00404710@@YIPAXI@Z$05@exe_w38@@SGPAXH@Z size=48
// RELOC: 0x6 REL32 @W38_exe_d_AuxAlloc_00404710@4
// RELOC: 0x10 DIR32 _g_W38_exe_d_Aux_00cce2bc
// RELOC: 0x15 DIR32 _g_W38_exe_d_Aux_00cce2bc
// RELOC: 0x1a DIR32 _g_W38_exe_d_Aux_00cce2bc
// RELOC: 0x24 DIR32 _g_W38_exe_d_Aux_00cce2bc
// RELOC: 0x29 DIR32 _g_W38_exe_d_Aux_00cce2bc
template struct exe_w38::AuxGlobalInit<&g_W38_exe_d_Aux_00cce2bc, W38_exe_d_AuxAlloc_00404710, 6>;
// FUNCTION: SpinTires.exe 0x0046e6b0 ?Init@?$AuxGlobalInit@$1?g_W38_exe_d_Aux_00ccf2cc@@3PAXA$1?W38_exe_d_AuxAlloc_00404710@@YIPAXI@Z$06@exe_w38@@SGPAXH@Z size=48
// RELOC: 0x6 REL32 @W38_exe_d_AuxAlloc_00404710@4
// RELOC: 0x10 DIR32 _g_W38_exe_d_Aux_00ccf2cc
// RELOC: 0x15 DIR32 _g_W38_exe_d_Aux_00ccf2cc
// RELOC: 0x1a DIR32 _g_W38_exe_d_Aux_00ccf2cc
// RELOC: 0x24 DIR32 _g_W38_exe_d_Aux_00ccf2cc
// RELOC: 0x29 DIR32 _g_W38_exe_d_Aux_00ccf2cc
template struct exe_w38::AuxGlobalInit<&g_W38_exe_d_Aux_00ccf2cc, W38_exe_d_AuxAlloc_00404710, 7>;
// FUNCTION: SpinTires.exe 0x00474a00 ?Init@?$AuxGlobalInit@$1?g_W38_exe_d_Aux_00cce348@@3PAXA$1?W38_exe_d_AuxAlloc_00404710@@YIPAXI@Z$07@exe_w38@@SGPAXH@Z size=48
// RELOC: 0x6 REL32 @W38_exe_d_AuxAlloc_00404710@4
// RELOC: 0x10 DIR32 _g_W38_exe_d_Aux_00cce348
// RELOC: 0x15 DIR32 _g_W38_exe_d_Aux_00cce348
// RELOC: 0x1a DIR32 _g_W38_exe_d_Aux_00cce348
// RELOC: 0x24 DIR32 _g_W38_exe_d_Aux_00cce348
// RELOC: 0x29 DIR32 _g_W38_exe_d_Aux_00cce348
template struct exe_w38::AuxGlobalInit<&g_W38_exe_d_Aux_00cce348, W38_exe_d_AuxAlloc_00404710, 8>;
// FUNCTION: SpinTires.exe 0x00474ee0 ?Init@?$AuxGlobalInit@$1?g_W38_exe_d_Aux_00cce348@@3PAXA$1?W38_exe_d_AuxAlloc_00404710@@YIPAXI@Z$08@exe_w38@@SGPAXH@Z size=48
// RELOC: 0x6 REL32 @W38_exe_d_AuxAlloc_00404710@4
// RELOC: 0x10 DIR32 _g_W38_exe_d_Aux_00cce348
// RELOC: 0x15 DIR32 _g_W38_exe_d_Aux_00cce348
// RELOC: 0x1a DIR32 _g_W38_exe_d_Aux_00cce348
// RELOC: 0x24 DIR32 _g_W38_exe_d_Aux_00cce348
// RELOC: 0x29 DIR32 _g_W38_exe_d_Aux_00cce348
template struct exe_w38::AuxGlobalInit<&g_W38_exe_d_Aux_00cce348, W38_exe_d_AuxAlloc_00404710, 9>;
