#include "exe/exe_at.h"

#include <math.h>

namespace exe_at {

// FUNCTION: SpinTires.exe 0x009a1e30 ?setType@Record@exe_at@@QAEXHE@Z size=21
// RELOC: 0x8 DIR32 _g_AT_Eps
void Record::setType(int unused, u8 type) {
    m_score = (float)(m_score + g_AT_Eps);
    m_type = type + 0x11;
}

// FUNCTION: SpinTires.exe 0x009a1e50 ?setFloat@Record@exe_at@@QAEXHME@Z size=28
// RELOC: 0x11 DIR32 _g_AT_Eps
void Record::setFloat(int unused, float value, u8 type) {
    m_f60 = value;
    m_score = (float)(m_score + g_AT_Eps);
    m_type = type + 0x15;
}

// FUNCTION: SpinTires.exe 0x009a1e70 ?setThree@Record@exe_at@@QAEXHMMH@Z size=37
// RELOC: 0x19 DIR32 _g_AT_Eps
void Record::setThree(int unused, float a, float b, int c) {
    m_f60 = b;
    m_i68 = c;
    m_f64 = a;
    m_score = (float)(m_score + g_AT_Eps);
    m_type = 0x17;
}

// FUNCTION: SpinTires.exe 0x009a1ea0 ?setFour@Record@exe_at@@QAEXHMMMH@Z size=56
// RELOC: 0x2c DIR32 _g_AT_Eps
void Record::setFour(int unused, float a, float b, float c, int d) {
    m_f80 = b;
    m_i8c = d;
    m_f84 = a;
    m_f88 = c;
    m_score = (float)(m_score + g_AT_Eps);
    m_type = 0x18;
}

// FUNCTION: SpinTires.exe 0x009a1ee0 ?setMixed@Record@exe_at@@QAEXHMHF@Z size=39
// RELOC: 0x17 DIR32 _g_AT_Eps
void Record::setMixed(int unused, float a, int b, s16 c) {
    m_f40 = a;
    m_i44 = b;
    m_score = (float)(m_score + g_AT_Eps);
    m_s48 = c;
    m_type = 0x19;
}

} // namespace exe_at

// ---------------------------------------------------------------------------
// Free arithmetic helpers (__cdecl) and simple accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x009a1be0 ?Get@FloatHolder@exe_at@@QBEMXZ size=4
float exe_at::FloatHolder::Get() const {
    return m_value;
}

// Empty functions (1-byte `ret`).

// FUNCTION: SpinTires.exe 0x009a1bf0 _FUN_009a1bf0 size=1
extern "C" void __cdecl FUN_009a1bf0() {}

// FUNCTION: SpinTires.exe 0x009a1c10 _FUN_009a1c10 size=1
extern "C" void __cdecl FUN_009a1c10() {}

// FUNCTION: SpinTires.exe 0x009a2460 _FUN_009a2460 size=1
extern "C" void __cdecl FUN_009a2460() {}

// FUNCTION: SpinTires.exe 0x009a2470 _FUN_009a2470 size=1
extern "C" void __cdecl FUN_009a2470() {}

// FUNCTION: SpinTires.exe 0x009a1c00 _FUN_009a1c00 size=15
extern "C" void __cdecl FUN_009a1c00(exe_at::Vec4* v, float s) {
    v->v[3] = s * v->v[3];
}

// FUNCTION: SpinTires.exe 0x009a1c20 _FUN_009a1c20 size=83
extern "C" void __cdecl FUN_009a1c20(exe_at::Vec4* a, exe_at::Vec4* b, exe_at::Vec4* c, exe_at::Vec4* d) {
    for (int i = 0; i < 4; ++i) {
        c->v[i] += a->v[i];
    }
    for (int i = 0; i < 4; ++i) {
        d->v[i] += b->v[i];
    }
}

// Square root and reciprocal square root wrappers around the CRT
// _CIsqrt entry (the call target at 0x008bab04 is the import thunk).

// FUNCTION: SpinTires.exe 0x009a2410 _FUN_009a2410 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_009a2410(float x) {
    x = sqrtf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x009a2430 _FUN_009a2430 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_009a2430(float x) {
    x = 1.0f / sqrtf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x009a2450 _FUN_009a2450 size=15
extern "C" float __cdecl FUN_009a2450(float x) {
    x = (float)fabs(x);
    return x;
}

// ---------------------------------------------------------------------------
// LTCG FCMOV-select blockers (NOT annotated; documented evidence only).
// The retail code is the LTCG backend's if-converted float select:
//   0x009a23d0 (23B): push ecx; flds [esp+8]; flds [esp+0xc];
//                     fucomi st,st(1); fcmovnb st(1),st; fstps [esp];
//                     fstp st(0); flds [esp]; pop ecx; ret
//                     (min: b < a ? b : a)
//   0x009a23f0 (23B): same with fcmovb (max: b < a ? a : b)
// The first differing instruction is `fucomi st,st(1)`; in single-TU
// cl.exe /c mode every equivalent ternary (and __min/__max/std::min/std::max,
// /O1, /Os, /fp:fast) lowers to `fcom st(1); fnstsw ax; test ah,...; jne`,
// never to fucomi+fcmov. This is an LTCG codegen artifact, not expressible
// with the standard compiler.
// ---------------------------------------------------------------------------

namespace exe_at {

struct __declspec(align(16)) V4 {
    float x, y, z, w;
};

struct __declspec(align(16)) Mat4 {
    union {
        float m[16];
        V4 v[4];
    };
    float Eval(const Mat4* A, const Mat4* B, const float* p) const;
};

DECOMP_SIZE_ASSERT(V4, 0x10);
DECOMP_OFFSET_ASSERT(Mat4, v, 0x0);
DECOMP_SIZE_ASSERT(Mat4, 0x40);

extern "C" double g_AT_Zero; // SpinTires.exe 0x00c56d58 (0.0)

// Residue (register/schedule, 99.8%): three commutative-operand swaps only.
//   target `fld [ecx+0x10]; fmul [eax+0x10]`  vs base `fld [eax+0x10]; fmul [ecx+0x10]`
//   target `fld [esp+0x10]; fmul [eax+0x30]`  vs base `fld [eax+0x30]; fmul [esp+0x10]`
//   target `fld [esp+0x40]; fadd [esp+0x30]`  vs base `fld [esp+0x30]; fadd [esp+0x40]`
// Every other instruction (frame, four 16-byte vector slots, the shared-scalar
// x87 dance and the double-constant tail) is exact. Operand spellings, `*=`,
// `+=`, union views and declaration permutations were all tried and are inert.
// FUNCTION: SpinTires.exe 0x009a1c80 ?Eval@Mat4@exe_at@@QBEMPBU12@0PBM@Z size=418
// RELOC: 0x178 DIR32 _g_AT_Zero
float Mat4::Eval(const Mat4* A, const Mat4* B, const float* p) const {
    V4 v[4];
    const float* pm = m + 2;
    const float* pp4 = p + 4;
    v[3].x = p[0] * m[0];
    v[3].y = p[1] * m[1];
    v[3].z = p[2] * m[2];
    v[0].x = pm[2] * pp4[0];
    v[0].y = m[5] * p[5];
    v[0].z = m[6] * p[6];
    v[1].x = m[8] * p[8];
    v[1].y = m[9] * p[9];
    v[1].z = m[10] * p[10];
    float aw = A->m[15];
    float bw = B->m[15];
    v[2].x = v[3].x * aw;
    v[2].y = v[3].y * aw;
    v[2].z = v[3].z * aw;
    v[3].x = v[3].x * bw;
    v[3].y = v[3].y * bw;
    v[3].z = v[3].z * bw;
    const float* pa12 = A->m + 12;
    v[0].x = v[0].x * pa12[0];
    v[0].y = v[0].y * A->m[13];
    v[0].z = v[0].z * A->m[14];
    v[1].x = v[1].x * B->m[12];
    v[1].y = v[1].y * B->m[13];
    v[1].z = v[1].z * B->m[14];
    const V4& addend = v[3];
    v[2].x = addend.x + v[2].x;
    v[2].y = addend.y + v[2].y;
    v[2].z = addend.z + v[2].z;
    v[0].x = v[0].x + v[1].x;
    v[0].y = v[0].y + v[1].y;
    v[0].z = v[0].z + v[1].z;
    v[0].x = v[0].x + v[2].x;
    v[0].y = v[0].y + v[2].y;
    v[0].z = v[0].z + v[2].z;
    float s = v[0].x + g_AT_Zero;
    s = s + v[0].y;
    s = s + v[0].z;
    return s;
}

} // namespace exe_at

// ---------------------------------------------------------------------------
// Contact solver helpers (0x009a1f10..0x009a5da0). These operate on two rigid
// bodies and a manifold scratch block; only the touched fields are modelled.
// ---------------------------------------------------------------------------

namespace exe_at {

struct AT_Body {
    u8  m_pad00[0x30];
    V4  m_rot;           // +0x30 (w = inverse mass)
    V4  m_inertia0;      // +0x40
    V4  m_inertia1;      // +0x50
    V4  m_inertia2;      // +0x60
    V4  m_pos;           // +0x70
};
DECOMP_OFFSET_ASSERT(AT_Body, m_rot, 0x30);
DECOMP_OFFSET_ASSERT(AT_Body, m_inertia0, 0x40);
DECOMP_OFFSET_ASSERT(AT_Body, m_inertia1, 0x50);
DECOMP_OFFSET_ASSERT(AT_Body, m_inertia2, 0x60);
DECOMP_OFFSET_ASSERT(AT_Body, m_pos, 0x70);

// Six V4 rows; the two impulse scalars ride in the w lanes of rows 2 and 5.
struct AT_Manifold {
    V4 m_dir;   // +0x00
    V4 m_ra;    // +0x10
    V4 m_rb;    // +0x20 (w = impulse A)
    V4 m_n;     // +0x30
    V4 m_ia;    // +0x40
    V4 m_ib;    // +0x50 (w = impulse B)
};
DECOMP_OFFSET_ASSERT(AT_Manifold, m_dir, 0x00);
DECOMP_OFFSET_ASSERT(AT_Manifold, m_ra, 0x10);
DECOMP_OFFSET_ASSERT(AT_Manifold, m_rb, 0x20);
DECOMP_OFFSET_ASSERT(AT_Manifold, m_n, 0x30);
DECOMP_OFFSET_ASSERT(AT_Manifold, m_ia, 0x40);
DECOMP_OFFSET_ASSERT(AT_Manifold, m_ib, 0x50);
DECOMP_SIZE_ASSERT(AT_Manifold, 0x60);

// FUNCTION: SpinTires.exe 0x009a21d0 _FUN_009a21d0 size=511
// RELOC: 0x179 DIR32 _g_AT_Zero
extern "C" float __cdecl FUN_009a21d0(AT_Body* a, AT_Body* b, AT_Manifold* m, float scale, float dt) {
    V4 v[4];
    const V4& ra = m->m_ra;
    const V4& iaVector = m->m_ia;
    const V4& rb = m->m_rb;
    const V4& ibVector = m->m_ib;

    v[3].x = m->m_n.x * m->m_dir.x;
    v[3].y = m->m_n.y * m->m_dir.y;
    v[3].z = m->m_n.z * m->m_dir.z;

    v[0].x = ra.x * iaVector.x;
    v[0].y = ra.y * iaVector.y;
    v[0].z = ra.z * iaVector.z;

    v[1].x = rb.x * ibVector.x;
    v[1].y = rb.y * ibVector.y;
    v[1].z = rb.z * ibVector.z;

    float ma = a->m_rot.w;
    float mb = b->m_rot.w;

    v[2].x = ma * v[3].x;
    v[2].y = ma * v[3].y;
    v[2].z = ma * v[3].z;

    v[3].x = mb * v[3].x;
    v[3].y = mb * v[3].y;
    v[3].z = mb * v[3].z;

    v[0].x = a->m_rot.x * v[0].x;
    v[0].y = a->m_rot.y * v[0].y;
    v[0].z = a->m_rot.z * v[0].z;

    v[1].x = b->m_rot.x * v[1].x;
    v[1].y = b->m_rot.y * v[1].y;
    v[1].z = b->m_rot.z * v[1].z;

    float v3x = v[3].x;
    float v3y = v[3].y;
    float v3z = v[3].z;
    v[2].x = v3x + v[2].x;
    v[2].y = v3y + v[2].y;
    v[2].z = v3z + v[2].z;

    v[0].x = v[0].x + v[1].x;
    v[0].y = v[0].y + v[1].y;
    v[0].z = v[0].z + v[1].z;

    v[0].x = v[0].x + v[2].x;
    v[0].y = v[0].y + v[2].y;
    v[0].z = v[0].z + v[2].z;

    float ib;
    float w = v[0].x + g_AT_Zero;
    w = w + v[0].y;
    w = w + v[0].z;
    float* pw = &w;

    float ia = m->m_rb.w;
    ib = m->m_ib.w;
    w = (*pw) * dt;
    float s = scale / (ia * ib - w * w);
    m->m_rb.w = ib * s;
    m->m_ib.w = ia * s;
    return -w * s;
}

// FUNCTION: SpinTires.exe 0x009a1f10 _FUN_009a1f10 size=701
// RELOC: 0x278 DIR32 _g_AT_Eps
// RELOC: 0x286 DIR32 _g_AT_Zero
extern "C" void __cdecl FUN_009a1f10(AT_Body* a, AT_Body* b, const V4* p, const V4* n, float k, V4* out) {
    out[0] = *n;

    float rax = p->x - a->m_pos.x;
    float ray = p->y - a->m_pos.y;
    float raz = p->z - a->m_pos.z;

    float rbx = p->x - b->m_pos.x;
    float rby = p->y - b->m_pos.y;
    float rbz = p->z - b->m_pos.z;

    float jax = ray * n->z - raz * n->y;
    float jay = raz * n->x - rax * n->z;
    float jaz = rax * n->y - ray * n->x;

    float jbx = n->y * rbz - n->z * rby;
    float jby = n->z * rbx - n->x * rbz;
    float jbz = n->x * rby - n->y * rbx;

    out[1].x = a->m_inertia1.x * jay + a->m_inertia0.x * jax + a->m_inertia2.x * jaz;
    out[1].y = a->m_inertia1.y * jay + a->m_inertia0.y * jax + a->m_inertia2.y * jaz;
    out[1].z = a->m_inertia1.z * jay + a->m_inertia0.z * jax + a->m_inertia2.z * jaz;
    out[1].w = a->m_inertia1.w * jay + a->m_inertia0.w * jax + a->m_inertia2.w * jaz;

    out[2].x = b->m_inertia1.x * jby + b->m_inertia0.x * jbx + b->m_inertia2.x * jbz;
    out[2].y = b->m_inertia1.y * jby + b->m_inertia0.y * jbx + b->m_inertia2.y * jbz;
    out[2].z = b->m_inertia1.z * jby + b->m_inertia0.z * jbx + b->m_inertia2.z * jbz;
    out[2].w = b->m_inertia1.w * jby + b->m_inertia0.w * jbx + b->m_inertia2.w * jbz;

    float w = out[2].x * out[2].x * b->m_rot.x + out[1].x * out[1].x * a->m_rot.x
            + g_AT_Zero
            + out[2].y * out[2].y * b->m_rot.y + out[1].y * out[1].y * a->m_rot.y
            + out[2].z * out[2].z * b->m_rot.z + out[1].z * out[1].z * a->m_rot.z
            + a->m_rot.w + b->m_rot.w + g_AT_Eps;

    out[2].w = w;
    out[1].w = k / w;
}

} // namespace exe_at

// ---------------------------------------------------------------------------
// Coverage audit: remaining SpinTires.exe 0x009a0000..0x009bffff VAs
// (analysis/SpinTires.exe/functions.tsv; grep decomp/src confirms no other
// owner).  Every entry below is deliberately NOT annotated.
// ---------------------------------------------------------------------------
//
// 0x009a23d0 (23B), 0x009a23f0 (23B): documented above (FP / FCMOV wall).
//
// 0x009a2480 (222B): FP convention + LTCG-ABI wall.  At +0x19
//   `fucomi st(1),st; fcmovb st(1),st` and at +0xac
//   `fucomi st(1),st; fcmovnb st(1),st` (MSVC 9.0 SP1 never if-converts a
//   ternary to fucomi/fcmov from C++), and the entry reads `flds (%eax)` /
//   `flds (%esi)` and writes `fstps (%edi)` with no matching stack arguments.
//
// 0x009a2560 (560B): LTCG-ABI wall (EAX/ESI custom-register inputs).
//   First instruction after the aligned frame is `flds 0x8(%eax)` at +0x09,
//   before any read of [ebp+8]; the else arm also reads `unaff_ESI` (pseudocode
//   005a2560.c) and the body is a 560B unrolled x87 solver step.
//
// 0x009a2790 (1774B): register/schedule + unverifiable-layout wall.
//   Standard __cdecl 5-arg entry (`mov edi, [ebp+0x14]` at +0x11), but the
//   body is a 1774B unrolled constraint loop with three interleaved pointer
//   strides (`*0x40 + 0x24`, `*0x30 + 0x20`, `*0x3c + 0x24` off `u16` at
//   +0x04) and ~60 x87 operations per expression (005a2790.c); the scratch
//   block layout cannot be verified from the available evidence.
//
// 0x009a2e80 (5607B): same wall family as 0x009a2790 (`*0x130` stride,
//   5607B unrolled x87 solver body, 005a2e80.c).
//
// 0x009a4470 (3830B): same wall family plus 7 unresolved internal callees
//   (`call 0x009f3db0`, `0x009f3d40`, `0x009f4600`, `0x009f4860`,
//   `0x009f4970`, `0x009f4b80`, `0x009f6e00`; 005a4470.c).  The manifold
//   scratch strides (`*0x90`, `*0x4f0`, `*0xf0`, `*0x4f4`) are unverifiable.
//
// 0x009a5370 (1460B): LTCG-ABI wall (EAX/ESI/EDI custom-register inputs).
//   `__thiscall` frame reads `flds (%ecx)` at +0x0c, but pseudocode 005a5370.c
//   also reads `in_EAX`, `unaff_ESI`, `unaff_EDI` in the unrolled x87 product
//   chains; no standard ABI delivers three extra pointer inputs.
//
// 0x009a5930 (1100B incl. trailing int3): register/schedule + switch-table
//   wall.  Standard __cdecl 3-arg entry, but `jmpl *0x009a5d84(,%eax,4)`
//   dispatches four duplicated unrolled case arms with `fcom/fnstsw ax;
//   test ah,0x41` selects, `_CIsqrt` calls and `_DAT_00c56d68` divisions
//   (005a5930.c); matching the duplicated arms and jump-table relocations
//   is not achievable from pure C++ in this pass.
//
// 0x009a5da0 (3876B): same wall family as 0x009a5930 (3876B __cdecl
//   contact-generation body with unrolled x87 math, 005a5da0.c).
//
// 0x009a6ce0 (40472B), 0x009b0ba0 (45563B), 0x009bbe50 (40429B), plus
// 0x00996460 (31126B, in exe_as's range): register/schedule +
//   unverifiable-layout wall (stop at wall class 4/5; no stub-like partial).
//   All four begin `push ebp; mov ebp,esp; and esp,0xfffffff0; mov eax,
//   0x1894|0x19a4|0x1244; calll 0x8bace0 <__alloca_probe>` — the first
//   differing instruction against standard single-TU C++ is the aligned
//   `calll __alloca_probe` prologue with a 0x1244..0x19a4-byte stack scratch
//   (e.g. 0x009a6ce0's `fsts 0x460(%esp)` and 0x00996460's 0x70-byte
//   `rep movsl` into `0x130(%esp)`), plus the static-init guard
//   `cmpb $0, 0x00ccb160; call 0x009faaf0; call 0x009faae0` in 0x009b0ba0
//   and 0x009bbe50.  Pseudocode 005a6ce0.c / 005b0ba0.c / 005bbe50.c /
//   00596460.c shows 3,000-4,900 lines of unrolled x87 solver arithmetic
//   with hundreds of stack slots, `__CIsqrt` calls and LTCG-blocked callees
//   (0x009a2790 / 0x009a2e80 / 0x009a4470).  Not attempted as a partial.
//
// Near-misses already annotated above (register/schedule wall, exact first
// differing instruction):
//   _FUN_009a21d0 (511B, 98.5%): target `fld [eax+0x10]; fmul [eax+0x40]`
//     vs base `fld [eax+0x40]; fmul [eax+0x10]` (six commutative pairs) plus
//     one scheduling swap (`fld [esp+8]; fmul [ebp+0x18]` before
//     `fld [eax+0x2c]`).
//   _FUN_009a1f10 (701B, 64.4%): target interleaves the 16 x87 squares with
//     integer loads; first differing instruction is `push ebp` (target's
//     aligned frame with `and esp,-0x10; sub esp,0x38` vs base's straight-line
//     spill schedule), and base substitutes `<nop>` for 20 target instructions.
