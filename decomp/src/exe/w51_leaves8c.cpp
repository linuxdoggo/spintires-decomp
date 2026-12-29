#include "exe/w51_leaves8c.h"

extern "C" {
extern float g_W51_HalfVec[4];   // 0x00bed080 {0.5f, 0.5f, 0.5f, 0.5f}
extern float g_W51_One;          // 0x00becfa0 1.0f
extern float g_W51_Identity[12]; // 0x00bed100 identity 3x4
extern double g_W51_ZeroD;       // 0x00c56d58 0.0
extern double g_W51_EpsD;        // 0x00bf4bf0 FLT_EPSILON (1.1920928955078125e-7)
}

namespace w51_leaves8c {

// ---------------------------------------------------------------------------
// 6x6 matrix (48 floats) in-place add/sub pairs.
// ---------------------------------------------------------------------------

static __forceinline void vec4_add4(Vec4Unaligned& dst, const Vec4Unaligned& b) {
    dst.x += b.x;
    dst.y += b.y;
    dst.z += b.z;
    dst.w += b.w;
}

static __forceinline void mat3_add(Mat3& dst, const Mat3& b) {
    vec4_add4(dst.c0, b.c0);
    vec4_add4(dst.c1, b.c1);
    vec4_add4(dst.c2, b.c2);
}

static __forceinline void vec4_add4_byte(void* dst, const void* b) {
    float* d = (float*)dst;
    const float* s = (const float*)b;
    d[0] = d[0] + s[0];
    d[1] = d[1] + s[1];
    d[2] = d[2] + s[2];
    d[3] = d[3] + s[3];
}

static __forceinline void vec4_add4_rev(const Vec4Unaligned& b, Vec4Unaligned& dst) {
    dst.x += b.x;
    dst.y += b.y;
    dst.z += b.z;
    dst.w += b.w;
}

// FUNCTION: SpinTires.exe 0x00a021e0 _FUN_00a021e0 size=582
extern "C" void __cdecl FUN_00a021e0(Mat3* a, const Mat3* b) {
    float* fa = (float*)a;
    const float* fb = (const float*)b;
    vec4_add4(a[0].c0, b[0].c0);
    fa[4] += fb[4]; fa[5] += fb[5]; fa[6] += fb[6]; fa[7] += fb[7];
    vec4_add4_byte((u8*)a + 0x20, (const u8*)b + 0x20);
    vec4_add4(a[1].c0, b[1].c0);
    vec4_add4(a[1].c1, b[1].c1);
    vec4_add4(a[1].c2, b[1].c2);
    fa[24] += fb[24]; fa[25] += fb[25]; fa[26] += fb[26]; fa[27] += fb[27];
    fa[28] += fb[28]; fa[29] += fb[29]; fa[30] += fb[30]; fa[31] += fb[31];
    vec4_add4(a[2].c2, b[2].c2);
    fa[36] += fb[36]; fa[37] += fb[37]; fa[38] += fb[38]; fa[39] += fb[39];
    fa[40] += fb[40]; fa[41] += fb[41]; fa[42] += fb[42]; fa[43] += fb[43];
    vec4_add4_rev(b[3].c2, a[3].c2);
}

// FUNCTION: SpinTires.exe 0x00a02430 _FUN_00a02430 size=582
extern "C" void __cdecl FUN_00a02430(float* a, const float* b) {
    a[0] -= b[0]; a[1] -= b[1]; a[2] -= b[2]; a[3] -= b[3];
    a[4] -= b[4]; a[5] -= b[5]; a[6] -= b[6]; a[7] -= b[7];
    a[8] -= b[8]; a[9] -= b[9]; a[10] -= b[10]; a[11] -= b[11];
    a[12] -= b[12]; a[13] -= b[13]; a[14] -= b[14]; a[15] -= b[15];
    a[16] -= b[16]; a[17] -= b[17]; a[18] -= b[18]; a[19] -= b[19];
    a[20] -= b[20]; a[21] -= b[21]; a[22] -= b[22]; a[23] -= b[23];
    a[24] -= b[24]; a[25] -= b[25]; a[26] -= b[26]; a[27] -= b[27];
    a[28] -= b[28]; a[29] -= b[29]; a[30] -= b[30]; a[31] -= b[31];
    a[32] -= b[32]; a[33] -= b[33]; a[34] -= b[34]; a[35] -= b[35];
    a[36] -= b[36]; a[37] -= b[37]; a[38] -= b[38]; a[39] -= b[39];
    a[40] -= b[40]; a[41] -= b[41]; a[42] -= b[42]; a[43] -= b[43];
    a[44] -= b[44]; a[45] -= b[45]; a[46] -= b[46]; a[47] -= b[47];
}

// FUNCTION: SpinTires.exe 0x00a03960 ?Add@Mat6@w51_leaves8c@@QAEXPBU12@@Z size=580
void Mat6::Add(const Mat6* rhs) {
    Mat3* a = (Mat3*)m;
    const Mat3* b = (const Mat3*)rhs->m;
    float* fa = m;
    const float* fb = rhs->m;
    fa[0] += fb[0]; fa[1] += fb[1]; fa[2] += fb[2]; fa[3] += fb[3];
    vec4_add4_rev(b[0].c1, a[0].c1);
    fa[8] += fb[8]; fa[9] += fb[9]; fa[10] += fb[10]; fa[11] += fb[11];
    mat3_add(a[1], b[1]);
    fa[24] += fb[24]; fa[25] += fb[25]; fa[26] += fb[26]; fa[27] += fb[27];
    fa[28] += fb[28]; fa[29] += fb[29]; fa[30] += fb[30]; fa[31] += fb[31];
    vec4_add4_rev(b[2].c2, a[2].c2);
    fa[36] += fb[36]; fa[37] += fb[37]; fa[38] += fb[38]; fa[39] += fb[39];
    vec4_add4(a[3].c1, b[3].c1);
    fa[44] += fb[44]; fa[45] += fb[45]; fa[46] += fb[46]; fa[47] += fb[47];
}

// FUNCTION: SpinTires.exe 0x00a03bb0 ?Sub@Mat6@w51_leaves8c@@QAEXPBU12@@Z size=580
void Mat6::Sub(const Mat6* rhs) {
    m[0] -= rhs->m[0]; m[1] -= rhs->m[1]; m[2] -= rhs->m[2]; m[3] -= rhs->m[3];
    m[4] -= rhs->m[4]; m[5] -= rhs->m[5]; m[6] -= rhs->m[6]; m[7] -= rhs->m[7];
    m[8] -= rhs->m[8]; m[9] -= rhs->m[9]; m[10] -= rhs->m[10]; m[11] -= rhs->m[11];
    m[12] -= rhs->m[12]; m[13] -= rhs->m[13]; m[14] -= rhs->m[14]; m[15] -= rhs->m[15];
    m[16] -= rhs->m[16]; m[17] -= rhs->m[17]; m[18] -= rhs->m[18]; m[19] -= rhs->m[19];
    m[20] -= rhs->m[20]; m[21] -= rhs->m[21]; m[22] -= rhs->m[22]; m[23] -= rhs->m[23];
    m[24] -= rhs->m[24]; m[25] -= rhs->m[25]; m[26] -= rhs->m[26]; m[27] -= rhs->m[27];
    m[28] -= rhs->m[28]; m[29] -= rhs->m[29]; m[30] -= rhs->m[30]; m[31] -= rhs->m[31];
    m[32] -= rhs->m[32]; m[33] -= rhs->m[33]; m[34] -= rhs->m[34]; m[35] -= rhs->m[35];
    m[36] -= rhs->m[36]; m[37] -= rhs->m[37]; m[38] -= rhs->m[38]; m[39] -= rhs->m[39];
    m[40] -= rhs->m[40]; m[41] -= rhs->m[41]; m[42] -= rhs->m[42]; m[43] -= rhs->m[43];
    m[44] -= rhs->m[44]; m[45] -= rhs->m[45]; m[46] -= rhs->m[46]; m[47] -= rhs->m[47];
}

// ---------------------------------------------------------------------------
// 3x4 matrix * vector (aligned stack temporaries for each scaled column).
// ---------------------------------------------------------------------------

static __forceinline void mat3_mul_vec_impl(
    const Vec4* mc, const Vec4& v, Vec4Unaligned& out) {
    float vx = v.x;
    float vy = v.y;
    float vz = v.z;
    Vec4 t0, t1, t2;
    t0.x = mc[0].x * vx;
    t0.y = mc[0].y * vx;
    t0.z = mc[0].z * vx;
    t0.w = mc[0].w * vx;
    t1.x = mc[1].x * vy;
    t1.y = mc[1].y * vy;
    t1.z = mc[1].z * vy;
    t1.w = mc[1].w * vy;
    t2.x = mc[2].x * vz;
    t2.y = mc[2].y * vz;
    t2.z = mc[2].z * vz;
    t2.w = mc[2].w * vz;
    float rx = t1.x + t0.x;
    out.x = rx + t2.x;
    float ry = t1.y + t0.y;
    out.y = ry + t2.y;
    float rz = t0.z + t1.z;
    out.z = rz + t2.z;
    float rw = t1.w + t0.w;
    out.w = rw + t2.w;
}

// FUNCTION: SpinTires.exe 0x006f25e0 ?MulVec@Mat3@w51_leaves8c@@QBEXPBUVec4Unaligned@2@PAU32@@Z size=253
void Mat3::MulVec(const Vec4Unaligned* v, Vec4Unaligned* out) const {
    mat3_mul_vec_impl((const Vec4*)this, *(const Vec4*)v, *out);
}

// ---------------------------------------------------------------------------
// BoxShape-like ctor: copies extents, sets center=(min+max)*0.5, half=(max-min)*0.5.
// ---------------------------------------------------------------------------

static __forceinline void aabb_get_center(const Aabb& aabb, Vec4Unaligned& out) {
    Vec4 sum;
    sum.x = aabb.minV.x + aabb.maxV.x;
    sum.y = aabb.minV.y + aabb.maxV.y;
    sum.z = aabb.minV.z + aabb.maxV.z;
    sum.w = aabb.minV.w + aabb.maxV.w;
    out.x = g_W51_HalfVec[0] * sum.x;
    out.y = g_W51_HalfVec[1] * sum.y;
    out.z = g_W51_HalfVec[2] * sum.z;
    out.w = g_W51_HalfVec[3] * sum.w;
}

static __forceinline void aabb_get_half(const Aabb& aabb, Vec4Unaligned& out) {
    Vec4 diff;
    diff.x = aabb.maxV.x - aabb.minV.x;
    diff.y = aabb.maxV.y - aabb.minV.y;
    diff.z = aabb.maxV.z - aabb.minV.z;
    diff.w = aabb.maxV.w - aabb.minV.w;
    out.x = g_W51_HalfVec[0] * diff.x;
    out.y = g_W51_HalfVec[1] * diff.y;
    out.z = g_W51_HalfVec[2] * diff.z;
    out.w = g_W51_HalfVec[3] * diff.w;
}

// FUNCTION: SpinTires.exe 0x0070cb80 ?Init@BoxShapeInit@w51_leaves8c@@QAEPAU12@PBUVec4Unaligned@2@PBUAabb@2@@Z size=253
// RELOC: 0x6d DIR32 _g_W51_HalfVec addend=0
// RELOC: 0x79 DIR32 _g_W51_HalfVec addend=4
// RELOC: 0x86 DIR32 _g_W51_HalfVec addend=8
// RELOC: 0x93 DIR32 _g_W51_HalfVec addend=12
// RELOC: 0xc6 DIR32 _g_W51_HalfVec addend=0
// RELOC: 0xd2 DIR32 _g_W51_HalfVec addend=4
// RELOC: 0xdf DIR32 _g_W51_HalfVec addend=8
// RELOC: 0xec DIR32 _g_W51_HalfVec addend=12
BoxShapeInit* BoxShapeInit::Init(const Vec4Unaligned* ext, const Aabb* aabb) {
    m_userData = 0;
    m_shapeType = 0x1d;
    m_vfptr = (void*)0x00bf9cfc;
    m_refCount = 1;
    m_ext = *ext;
    aabb_get_center(*aabb, m_center);
    aabb_get_half(*aabb, m_half);
    return this;
}

// ---------------------------------------------------------------------------
// Identity transform holders (two variants: virtual vtable vs null header).
// ---------------------------------------------------------------------------

__forceinline IdentityMat3::IdentityMat3() {
    float one = g_W51_One;
    Vec4 t0, t1, t2;
    t0.x = g_W51_Identity[0];
    t0.y = g_W51_Identity[1];
    t0.z = g_W51_Identity[2];
    t0.w = one;
    t1.x = g_W51_Identity[4];
    t1.y = g_W51_Identity[5];
    t1.z = g_W51_Identity[6];
    t1.w = one;
    t2.x = g_W51_Identity[8];
    t2.y = g_W51_Identity[9];
    t2.z = g_W51_Identity[10];
    t2.w = one;
    c0 = *(const Vec4Unaligned*)&t0;
    c1 = *(const Vec4Unaligned*)&t1;
    c2 = *(const Vec4Unaligned*)&t2;
}

static __forceinline void vec4_zero(Vec4Unaligned& v) {
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
}

// FUNCTION: SpinTires.exe 0x006aa2a0 ??0TransformHolderVtbl@w51_leaves8c@@QAE@XZ size=235
// RELOC: 0x0d DIR32 ??_7TransformHolderVtbl@w51_leaves8c@@6B@
// RELOC: 0x13 DIR32 _g_W51_One
// RELOC: 0x1d DIR32 _g_W51_Identity addend=0
// RELOC: 0x2b DIR32 _g_W51_Identity addend=4
// RELOC: 0x39 DIR32 _g_W51_Identity addend=8
// RELOC: 0x4b DIR32 _g_W51_Identity addend=16
// RELOC: 0x55 DIR32 _g_W51_Identity addend=20
// RELOC: 0x5f DIR32 _g_W51_Identity addend=24
// RELOC: 0x6d DIR32 _g_W51_Identity addend=32
// RELOC: 0x77 DIR32 _g_W51_Identity addend=36
// RELOC: 0x81 DIR32 _g_W51_Identity addend=40
TransformHolderVtbl::TransformHolderVtbl() {
    vec4_zero(m_pos);
}

// FUNCTION: SpinTires.exe 0x00895750 ??0TransformHolderZero@w51_leaves8c@@QAE@XZ size=235
// RELOC: 0x13 DIR32 _g_W51_One
// RELOC: 0x1d DIR32 _g_W51_Identity addend=0
// RELOC: 0x2b DIR32 _g_W51_Identity addend=4
// RELOC: 0x39 DIR32 _g_W51_Identity addend=8
// RELOC: 0x4b DIR32 _g_W51_Identity addend=16
// RELOC: 0x55 DIR32 _g_W51_Identity addend=20
// RELOC: 0x5f DIR32 _g_W51_Identity addend=24
// RELOC: 0x6d DIR32 _g_W51_Identity addend=32
// RELOC: 0x77 DIR32 _g_W51_Identity addend=36
// RELOC: 0x81 DIR32 _g_W51_Identity addend=40
TransformHolderZero::TransformHolderZero() : m_head(0) {
    vec4_zero(m_pos);
}

// ---------------------------------------------------------------------------
// VehicleChassis ctor.
// ---------------------------------------------------------------------------

static __forceinline void init_chassis_params(ChassisParams& p) {
    p.m_f[0] = 0.0f;
    p.m_f[1] = 0.0f;
    p.m_f[2] = 0.0f;
    p.m_f[3] = 0.0f;
    p.m_f[4] = 0.0f;
    p.m_f[5] = 0.0f;
    p.m_f[6] = 0.0f;
    p.m_f[7] = 0.0f;
    p.m_f[8] = 0.0f;
    p.m_f[9] = 0.0f;
    p.m_f[10] = 0.0f;
    p.m_f[11] = 0.0f;
    p.m_f[12] = 0.0f;
    p.m_f[13] = 0.0f;
    p.m_f[14] = 1.0f;
    p.m_f[15] = 0.0f;
    p.m_f[16] = 10.0f;
    p.m_f[17] = 1.0f;
    p.m_f[18] = 1.0f;
    p.m_f[19] = 1.0f;
    p.m_f[20] = 0.0f;
    p.m_f[21] = 0.1f;
}

// FUNCTION: SpinTires.exe 0x00801e30 ??0VehicleChassis@w51_leaves8c@@QAE@XZ size=210
// RELOC: 0x06 DIR32 ??_7VehicleChassis@w51_leaves8c@@6B@
// RELOC: 0x77 DIR32 __real@41200000
// RELOC: 0x91 DIR32 __real@3dcccccd
// RELOC: 0xc7 DIR32 __real@41f00000
VehicleChassis::VehicleChassis() : m_refCount(1) {
    m_flag20 = 0;
    init_chassis_params(m_params);
    vec4_zero(m_v180);
    vec4_zero(m_v10);
    m_flag190 = 0;
    m_params.m_f[22] = 30.0f;
}

// ---------------------------------------------------------------------------
// Scale two body vectors by (body->m_scale5c * s).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00963b10 _FUN_00963b10 size=210
extern "C" void __cdecl FUN_00963b10(const ImpulseBody* a, const ImpulseBody* b, float s,
                                     Vec4Unaligned* outA, Vec4Unaligned* outB) {
    float sa = a->m_scale5c * s;
    Vec4 ta;
    ta.x = a->m_vec90.x * sa;
    ta.y = a->m_vec90.y * sa;
    ta.z = a->m_vec90.z * sa;
    ta.w = a->m_vec90.w * sa;
    float sb = s * b->m_scale5c;
    Vec4 tb;
    tb.x = b->m_vec90.x * sb;
    tb.y = b->m_vec90.y * sb;
    tb.z = b->m_vec90.z * sb;
    tb.w = b->m_vec90.w * sb;
    *outA = *(Vec4Unaligned*)&ta;
    *outB = *(Vec4Unaligned*)&tb;
}

// ---------------------------------------------------------------------------
// Jacobian diagonal evaluators (dot of squared vectors with inverse inertia).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0099e790 ?EvalNoMass@JacDiag@w51_leaves8c@@QBEMPBUBodyInertia@2@0@Z size=235
// RELOC: 0xb3 DIR32 _g_W51_ZeroD
// RELOC: 0xd9 DIR32 _g_W51_EpsD
float JacDiag::EvalNoMass(const BodyInertia* a, const BodyInertia* b) const {
    const Vec4Unaligned* p1 = &m_v1;
    const Vec4Unaligned* const* q1 = &p1;
    Vec4 s0, s1;
    s0.x = m_v0.x * m_v0.x;
    s0.y = m_v0.y * m_v0.y;
    s0.z = m_v0.z * m_v0.z;
    s1.x = m_v1.x * (*q1)->x;
    s1.y = m_v1.y * (*q1)->y;
    s1.z = m_v1.z * (*q1)->z;
    s0.x = a->m_invI.x * s0.x;
    s0.y = a->m_invI.y * s0.y;
    s0.z = a->m_invI.z * s0.z;
    s1.x = b->m_invI.x * s1.x;
    s1.y = b->m_invI.y * s1.y;
    s1.z = b->m_invI.z * s1.z;
    s0.x = s1.x + s0.x;
    s0.y = s1.y + s0.y;
    s0.z = s1.z + s0.z;
    float sum = (float)(s0.x + g_W51_ZeroD);
    sum = sum + s0.y;
    sum = sum + s0.z;
    sum = (float)(sum + g_W51_EpsD);
    return sum;
}

// FUNCTION: SpinTires.exe 0x0099e690 ?EvalWithMass@JacDiag@w51_leaves8c@@QBEMPBUBodyInertia@2@0@Z size=253
// RELOC: 0xb9 DIR32 _g_W51_EpsD
// RELOC: 0xc7 DIR32 _g_W51_ZeroD
float JacDiag::EvalWithMass(const BodyInertia* a, const BodyInertia* b) const {
    const Vec4Unaligned* p1 = &m_v1;
    const Vec4Unaligned* const* q1 = &p1;
    const Vec4Unaligned* p2 = &m_v2;
    const Vec4Unaligned* const* q2 = &p2;
    Vec4 s1, s2;
    s1.x = m_v1.x * (*q1)->x;
    s1.y = m_v1.y * (*q1)->y;
    s1.z = m_v1.z * (*q1)->z;
    s2.x = m_v2.x * (*q2)->x;
    s2.y = m_v2.y * (*q2)->y;
    s2.z = m_v2.z * (*q2)->z;
    s1.x = a->m_invI.x * s1.x;
    s1.y = a->m_invI.y * s1.y;
    s1.z = a->m_invI.z * s1.z;
    s2.x = b->m_invI.x * s2.x;
    s2.y = b->m_invI.y * s2.y;
    s2.z = b->m_invI.z * s2.z;
    s1.x = s2.x + s1.x;
    s1.y = s2.y + s1.y;
    s1.z = s2.z + s1.z;
    float massSum = (float)(a->m_invI.w + b->m_invI.w + g_W51_EpsD);
    float sum = (float)(s1.x + g_W51_ZeroD);
    float* pm = &massSum;
    float* ps = &sum;
    *ps = *ps + s1.y;
    *ps = *ps + s1.z;
    *pm = *ps + *pm;
    return massSum;
}

// ---------------------------------------------------------------------------
// Reverse scan trim loop (4x unrolled by MSVC 9 /O2).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0096b250 ?Trim@EventQueue@w51_leaves8c@@QAEXM@Z size=268
void EventQueue::Trim(float t) {
    for (int i = m_count - 1; i >= 0; --i) {
        if (!m_items[i]) {
            break;
        }
        if (!(m_items[i]->m_time < t)) {
            break;
        }
        m_last = m_items[i];
        m_items[i] = 0;
        --m_count;
    }
}

// ---------------------------------------------------------------------------
// Quaternion inverse-multiply pairs (268 B each).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0076f0e0 ?SetMulInvA@Quat@w51_leaves8c@@QAEXPBU12@0@Z size=268
// RELOC: 0xb3 DIR32 _g_W51_ZeroD
void Quat::SetMulInvA(const Quat* a, const Quat* b) {
    Vec4 v;
    v.x = a->z * b->y - a->y * b->z;
    v.y = a->x * b->z - b->x * a->z;
    v.z = a->y * b->x - a->x * b->y;
    float aw = a->w;
    v.x = b->x * aw + v.x;
    v.y = aw * b->y + v.y;
    v.z = aw * b->z + v.z;
    float bw = b->w;
    v.x = v.x - a->x * bw;
    v.y = v.y - a->y * bw;
    v.z = v.z - a->z * bw;
    float dot = (float)(a->x * b->x + g_W51_ZeroD);
    dot = dot + a->y * b->y;
    dot = dot + b->z * a->z;
    dot = dot + a->w * b->w;
    x = v.x;
    y = v.y;
    z = v.z;
    w = dot;
}

// FUNCTION: SpinTires.exe 0x007be620 ?SetMulInvB@Quat@w51_leaves8c@@QAEXPBU12@0@Z size=268
// RELOC: 0xb3 DIR32 _g_W51_ZeroD
void Quat::SetMulInvB(const Quat* a, const Quat* b) {
    Vec4 v;
    v.x = a->z * b->y - a->y * b->z;
    v.y = a->x * b->z - b->x * a->z;
    v.z = a->y * b->x - a->x * b->y;
    float aw = a->w;
    v.x = v.x - b->x * aw;
    v.y = v.y - aw * b->y;
    v.z = v.z - b->z * aw;
    float bw = b->w;
    v.x = a->x * bw + v.x;
    v.y = a->y * bw + v.y;
    v.z = bw * a->z + v.z;
    float dot = (float)(a->x * b->x + g_W51_ZeroD);
    dot = dot + a->y * b->y;
    dot = dot + b->z * a->z;
    dot = dot + a->w * b->w;
    x = v.x;
    y = v.y;
    z = v.z;
    w = dot;
}

// ---------------------------------------------------------------------------
// Orthogonal projection add/sub pair (238 B each).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00784310 ?AddOrth@OrthProj@w51_leaves8c@@QBEXPBUAabb@2@IIIPAUVec4Unaligned@2@@Z size=238
// RELOC: 0x37 DIR32 _g_W51_ZeroD
void OrthProj::AddOrth(const Aabb* a, u32 p1, u32 p2, u32 p3, Vec4Unaligned* out) const {
    (void)p1;
    (void)p2;
    (void)p3;
    Vec4 v;
    *(Vec4Unaligned*)&v = m_v20;
    float vy = v.y;
    float vz = v.z;
    float d = (float)(a->maxV.x * v.x + g_W51_ZeroD);
    d = a->maxV.y * vy + d;
    d = a->maxV.z * vz + d;
    Vec4 p;
    p.x = v.x * d;
    p.y = d * vy;
    p.z = d * vz;
    p.w = v.w * d;
    v.x = v.x - p.x;
    v.y = vy - p.y;
    v.z = vz - p.z;
    v.w = v.w - p.w;
    Vec4Unaligned projected = { v.x, v.y, v.z, v.w };
    vec4_add4(*out, projected);
}

// FUNCTION: SpinTires.exe 0x00784400 ?SubOrth@OrthProj@w51_leaves8c@@QBEXPBUAabb@2@IIIIPAUVec4Unaligned@2@@Z size=238
// RELOC: 0x37 DIR32 _g_W51_ZeroD
void OrthProj::SubOrth(const Aabb* a, u32 p1, u32 p2, u32 p3, u32 p4, Vec4Unaligned* out) const {
    (void)p1;
    (void)p2;
    (void)p3;
    (void)p4;
    Vec4 v;
    *(Vec4Unaligned*)&v = m_v20;
    float vy = v.y;
    float vz = v.z;
    float d = (float)(a->maxV.x * v.x + g_W51_ZeroD);
    d = a->maxV.y * vy + d;
    d = a->maxV.z * vz + d;
    Vec4 p;
    p.x = v.x * d;
    p.y = d * vy;
    p.z = d * vz;
    p.w = v.w * d;
    v.x = v.x - p.x;
    v.y = vy - p.y;
    v.z = vz - p.z;
    v.w = v.w - p.w;
    out->x = out->x - v.x;
    out->y = out->y - v.y;
    out->z = out->z - v.z;
    out->w = out->w - v.w;
}

// ---------------------------------------------------------------------------
// 6x6 matrix * 6-vector (664 B).
// ---------------------------------------------------------------------------

static __forceinline void mat3_mul_vec_direct(Vec4Unaligned& out, const Mat3& m, const Vec4Unaligned& v) {
    float x = v.x;
    float y = v.y;
    float z = v.z;
    out.x = m.c1.x * y + m.c0.x * x + m.c2.x * z;
    out.y = m.c1.y * y + m.c0.y * x + m.c2.y * z;
    out.z = m.c1.z * y + m.c0.z * x + m.c2.z * z;
    out.w = m.c1.w * y + m.c0.w * x + m.c2.w * z;
}

static __forceinline void mat3_mul_vec_direct_r(
    Vec4Unaligned& out,
    const Vec4Unaligned& c0, const Vec4Unaligned& c1, const Vec4Unaligned& c2,
    const Vec4Unaligned& v) {
    float x = v.x;
    float y = v.y;
    float z = v.z;
    out.x = c1.x * y + x * c0.x + c2.x * z;
    out.y = c1.y * y + c0.y * x + c2.y * z;
    out.z = c1.z * y + c0.z * x + c2.z * z;
    out.w = c1.w * y + c0.w * x + c2.w * z;
}

// FUNCTION: SpinTires.exe 0x00a02a70 _FUN_00a02a70 size=664
extern "C" void __cdecl FUN_00a02a70(Vec6* out, const Mat6* m, const Vec6* v) {
    const Mat3* mb = (const Mat3*)m->m;
    Vec4 t0, t1;
    mat3_mul_vec_direct(*(Vec4Unaligned*)&t0, mb[0], v->v0);
    mat3_mul_vec_direct(out->v0, mb[1], v->v1);
    mat3_mul_vec_direct(*(Vec4Unaligned*)&t1, mb[2], v->v0);
    mat3_mul_vec_direct_r(out->v1, mb[3].c0, mb[3].c1, mb[3].c2, v->v1);
    vec4_add4(out->v0, *(const Vec4Unaligned*)&t0);
    vec4_add4(out->v1, *(const Vec4Unaligned*)&t1);
}

// ---------------------------------------------------------------------------
// 3x3 matrix multiply pair (825 B each).
// ---------------------------------------------------------------------------

static __forceinline void vec4_mul_mat3_col(
    Vec4& out, const Vec4* ac, const Vec4Unaligned& col) {
    float bx = col.x;
    float by = col.y;
    float bz = col.z;
    Vec4 t0, t1, t2;
    t0.x = ac[0].x * bx;
    t0.y = ac[0].y * bx;
    t0.z = ac[0].z * bx;
    t0.w = ac[0].w * bx;
    t1.setMul4r(by, *(const Vec4Unaligned*)&ac[1]);
    t2.setMul4(*(const Vec4Unaligned*)&ac[2], bz);
    out.x = t0.x + t1.x;
    out.y = t0.y + t1.y;
    out.z = t0.z + t1.z;
    out.w = t0.w + t1.w;
    vec4_add4(*(Vec4Unaligned*)&out, *(const Vec4Unaligned*)&t2);
}

static __forceinline void vec4_set_mul4_wrap(Vec4& dst, float r, const Vec4& a) {
    dst.x = r * a.x;
    dst.y = r * a.y;
    dst.z = r * a.z;
    dst.w = r * a.w;
}

static __forceinline void vec4_mul_mat3_col_a2(
    Vec4& out, const Vec4* ac, const Vec4Unaligned& col) {
    float bx = col.x;
    float by = col.y;
    float bz = col.z;
    Vec4 t0, t1, t2;
    t0.x = ac[0].x * bx;
    t0.y = ac[0].y * bx;
    t0.z = ac[0].z * bx;
    t0.w = ac[0].w * bx;
    vec4_set_mul4_wrap(t1, by, ac[1]);
    t2.setMul4(*(const Vec4Unaligned*)&ac[2], bz);
    out.x = t0.x + t1.x;
    out.y = t0.y + t1.y;
    out.z = t0.z + t1.z;
    out.w = t0.w + t1.w;
    vec4_add4(*(Vec4Unaligned*)&out, *(const Vec4Unaligned*)&t2);
}

// FUNCTION: SpinTires.exe 0x008c1ba0 ?SetMulA@Mat3@w51_leaves8c@@QAEXPBU12@0@Z size=825
void Mat3::SetMulA(const Mat3* b, const Mat3* a) {
    const Vec4* ac = (const Vec4*)a;
    Vec4 r0, r1, r2;
    vec4_mul_mat3_col(r0, ac, b->c0);
    vec4_mul_mat3_col(r1, ac, b->c1);
    vec4_mul_mat3_col_a2(r2, ac, b->c2);
    c0 = *(const Vec4Unaligned*)&r0;
    c1 = *(const Vec4Unaligned*)&r1;
    c2 = *(const Vec4Unaligned*)&r2;
}

// FUNCTION: SpinTires.exe 0x008c2170 ?SetMulB@Mat3@w51_leaves8c@@QAEXPBU12@0@Z size=825
void Mat3::SetMulB(const Mat3* b, const Mat3* a) {
    Vec4 r0, r1, r2;
    {
        float bx = b->c0.x;
        float by = b->c0.y;
        float bz = b->c0.z;
        Vec4 t1, t0, t2;
        t0.setMul4(a->c0, bx);
        t1.setMul4r(by, a->c1);
        t2.setMul4r(bz, a->c2);
        r0.x = t1.x + t0.x; r0.y = t1.y + t0.y; r0.z = t1.z + t0.z; r0.w = t1.w + t0.w;
        r0.x = t2.x + r0.x; r0.y = t2.y + r0.y; r0.z = r0.z + t2.z; r0.w = r0.w + t2.w;
    }
    {
        float bx = b->c1.x;
        float by = b->c1.y;
        float bz = b->c1.z;
        Vec4 t1, t0, t2;
        t0.setMul4(a->c0, bx);
        t1.setMul4r(by, a->c1);
        t2.setMul4r(bz, a->c2);
        r1.x = t1.x + t0.x; r1.y = t1.y + t0.y; r1.z = t1.z + t0.z; r1.w = t1.w + t0.w;
        r1.x = t2.x + r1.x; r1.y = r1.y + t2.y; r1.z = r1.z + t2.z; r1.w = r1.w + t2.w;
    }
    {
        float bx = b->c2.x;
        float by = b->c2.y;
        float bz = b->c2.z;
        Vec4 t1, t0, t2;
        t0.setMul4(a->c0, bx);
        t1.setMul4r(by, a->c1);
        t2.setMul4(a->c2, bz);
        r2.x = t1.x + t0.x; r2.y = t1.y + t0.y; r2.z = t1.z + t0.z; r2.w = t1.w + t0.w;
        r2.x = t2.x + r2.x; r2.y = r2.y + t2.y; r2.z = r2.z + t2.z; r2.w = r2.w + t2.w;
    }
    c0 = *(const Vec4Unaligned*)&r0;
    c1 = *(const Vec4Unaligned*)&r1;
    c2 = *(const Vec4Unaligned*)&r2;
}

// ---------------------------------------------------------------------------
// QTransform compose pair (661 B each).
// ---------------------------------------------------------------------------

static __forceinline float qt_dot3(const Vec4& a, const Vec4& b) {
    float sum = 0.0f;
    sum += a.x * b.x;
    sum += a.y * b.y;
    sum += a.z * b.z;
    return sum;
}

static __forceinline void qt_set_cross(Vec4& dst, const Vec4& a, const Vec4& b) {
    dst.x = a.y * b.z - a.z * b.y;
    dst.y = a.z * b.x - a.x * b.z;
    dst.z = a.x * b.y - a.y * b.x;
    dst.w = 0.0f;
}

static __forceinline void qt_set_mul4(Vec4& dst, float s, const Vec4& v) {
    dst.x = v.x * s;
    dst.y = v.y * s;
    dst.z = v.z * s;
    dst.w = v.w * s;
}

static __forceinline void qt_add_mul4(Vec4& dst, const Vec4& v, float s) {
    dst.x += v.x * s;
    dst.y += v.y * s;
    dst.z += v.z * s;
    dst.w += v.w * s;
}

static __forceinline void qt_rotate_dir(Vec4& out, const Vec4& q, const Vec4& d) {
    float qreal = q.w;
    float q2 = qreal * qreal;
    float q2m1 = q2 - g_W51_HalfVec[0];
    Vec4 v0;
    qt_set_mul4(v0, q2m1, d);
    float dot = qt_dot3(q, d);
    qt_add_mul4(v0, q, dot);
    Vec4 cross;
    qt_set_cross(cross, q, d);
    qt_add_mul4(v0, cross, qreal);
    out.x = v0.x + v0.x;
    out.y = v0.y + v0.y;
    out.z = v0.z + v0.z;
    out.w = v0.w + v0.w;
}

static __forceinline void qt_quat_mul(Vec4& out, const Vec4& q0, const Vec4& q1) {
    Vec4 vec;
    qt_set_cross(vec, q0, q1);
    float r0 = q0.w;
    qt_add_mul4(vec, q1, r0);
    float r1 = q1.w;
    qt_add_mul4(vec, q0, r1);
    float w0 = q0.w;
    float w1 = q1.w;
    float d = qt_dot3(q0, q1);
    out = vec;
    out.w = w0 * w1 - d;
}

static __forceinline void qtransform_set_mul(Vec4* out, const Vec4* a, const Vec4* b) {
    Vec4 rotPos;
    qt_rotate_dir(rotPos, a[0], b[1]);
    out[1].x = rotPos.x + a[1].x;
    out[1].y = a[1].y + rotPos.y;
    out[1].z = a[1].z + rotPos.z;
    out[1].w = a[1].w + rotPos.w;
    qt_quat_mul(out[0], a[0], b[0]);
}

// FUNCTION: SpinTires.exe 0x008c9070 ?SetMulA@QTransform@w51_leaves8c@@QAEXPBU12@0@Z size=661
// RELOC: 0x28 DIR32 _g_W51_HalfVec
void QTransform::SetMulA(const QTransform* a, const QTransform* b) {
    qtransform_set_mul((Vec4*)this, (const Vec4*)a, (const Vec4*)b);
}

// FUNCTION: SpinTires.exe 0x008cb190 ?SetMulB@QTransform@w51_leaves8c@@QAEXPBU12@0@Z size=661
// RELOC: 0x28 DIR32 _g_W51_HalfVec
void QTransform::SetMulB(const QTransform* a, const QTransform* b) {
    qtransform_set_mul((Vec4*)this, (const Vec4*)a, (const Vec4*)b);
}

} // namespace w51_leaves8c
