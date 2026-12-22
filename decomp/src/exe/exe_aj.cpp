#include "exe/exe_aj.h"

namespace exe_aj {

// ---------------------------------------------------------------------------
// In-place 3-float subtract: this->v -= *v.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00865350 ?Sub3@Obj86@exe_aj@@QAEXPAUVec3@2@@Z size=31
void Obj86::Sub3(Vec3* v) {
    Vec3* self = (Vec3*) this;
    self->x -= v->x;
    self->y -= v->y;
    self->z -= v->z;
}

// ---------------------------------------------------------------------------
// *out = (m_0C != m_00).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008653a0 ?IsNotEqual@Obj86@exe_aj@@QBEPA_NPA_N@Z size=17
bool* Obj86::IsNotEqual(bool* out) const {
    *out = m_0C != (u32) m_vfptr;
    return out;
}

// ---------------------------------------------------------------------------
// Four-word copies of the Quad members.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008653c0 ?Get10@Obj86@exe_aj@@QBE?AUQuad@2@XZ size=30
Quad Obj86::Get10() const {
    return m_q10;
}

// FUNCTION: SpinTires.exe 0x008653e0 ?Get00@Obj86@exe_aj@@QBE?AUQuad@2@XZ size=29
Quad Obj86::Get00() const {
    return *(const Quad*) this;
}

// FUNCTION: SpinTires.exe 0x00865400 ?Get30@Obj86@exe_aj@@QBE?AUQuad@2@XZ size=30
Quad Obj86::Get30() const {
    return m_q30;
}

// FUNCTION: SpinTires.exe 0x00865420 ?Get20@Obj86@exe_aj@@QBE?AUQuad@2@XZ size=30
Quad Obj86::Get20() const {
    return m_q20;
}

// ---------------------------------------------------------------------------
// Small initialisers / accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00865440 ?InitA@Obj86@exe_aj@@QAEPAU12@XZ size=23
Obj86* Obj86::InitA() {
    m_vfptr = 0;
    m_04 = 0;
    m_08 = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00865480 ?InstallVtblA@Obj86@exe_aj@@QAEPAU12@XZ size=9
Obj86* Obj86::InstallVtblA() {
    m_vfptr = (void*) 0x00c10e10;
    return this;
}

// FUNCTION: SpinTires.exe 0x008654b0 ?GetMasked08@Obj86@exe_aj@@QBEIXZ size=9
u32 Obj86::GetMasked08() const {
    return m_08 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008654e0 ?Get60@Obj86@exe_aj@@QBEXPAM@Z size=12
void Obj86::Get60(float* out) const {
    *out = m_60;
}

// FUNCTION: SpinTires.exe 0x008654f0 ?Get64@Obj86@exe_aj@@QBEXPAM@Z size=12
void Obj86::Get64(float* out) const {
    *out = m_64;
}

// FUNCTION: SpinTires.exe 0x00865370 ?InstallVtblC@Obj86@exe_aj@@QAEXXZ size=7
void Obj86::InstallVtblC() {
    m_vfptr = (void*) 0x00bf4d1c;
}

// FUNCTION: SpinTires.exe 0x00865380 ?SelfA@Obj86@exe_aj@@QAEPAU12@XZ size=3
Obj86* Obj86::SelfA() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00865390 ?SelfB@Obj86@exe_aj@@QAEPAU12@XZ size=3
Obj86* Obj86::SelfB() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00865460 ?NoopA@Obj86@exe_aj@@QAEXXZ size=1
void Obj86::NoopA() {
}

// FUNCTION: SpinTires.exe 0x00865470 ?GetVfptr@Obj86@exe_aj@@QBEPAXXZ size=3
void* Obj86::GetVfptr() const {
    return m_vfptr;
}

// FUNCTION: SpinTires.exe 0x00865490 ?InstallVtblD@Obj86@exe_aj@@QAEXXZ size=7
void Obj86::InstallVtblD() {
    m_vfptr = (void*) 0x00bf4d1c;
}

// FUNCTION: SpinTires.exe 0x008654a0 ?NoopB@Obj86@exe_aj@@QAEXXZ size=1
void Obj86::NoopB() {
}

// FUNCTION: SpinTires.exe 0x008657f0 ?SelfC@Obj86@exe_aj@@QAEPAU12@XZ size=3
Obj86* Obj86::SelfC() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00865b10 ?SelfD@Obj86@exe_aj@@QAEPAU12@XZ size=3
Obj86* Obj86::SelfD() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00865610 ?InstallVtblB@Obj86@exe_aj@@QAEPAU12@XZ size=9
Obj86* Obj86::InstallVtblB() {
    m_vfptr = (void*) 0x00c10e1c;
    return this;
}

// FUNCTION: SpinTires.exe 0x00865650 ?InitB@Obj86@exe_aj@@QAEPAU12@XZ size=23
Obj86* Obj86::InitB() {
    m_vfptr = 0;
    m_04 = 0;
    m_08 = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00865670 ?Assign@Obj86@exe_aj@@QAEPAUQuad@2@PBU32@@Z size=31
Quad* Obj86::Assign(const Quad* src) {
    *(Quad*) this = *src;
    return (Quad*) this;
}

// FUNCTION: SpinTires.exe 0x00865750 ?Clear04@Obj86@exe_aj@@QAEXXZ size=8
void Obj86::Clear04() {
    m_04 = 0;
}

// ---------------------------------------------------------------------------
// Component broadcasts: write one scalar across four consecutive floats. The
// value is read out of a vector returned by value, which is why the compiler
// keeps a 16-byte aligned temporary and only materialises its last component.
// ---------------------------------------------------------------------------

Vec4 Splat(float v) {
    Vec4 t;
    t.x = v;
    t.y = v;
    t.z = v;
    t.w = v;
    return t;
}

// FUNCTION: SpinTires.exe 0x00865620 ?Destroy4@DtorObj@exe_aj@@QAEPAU12@D@Z size=47
// RELOC: 0x11 DIR32 _g_AJ_TlsIndex
DtorObj* DtorObj::Destroy4(char flags) {
    m_vfptr = (void*) 0x00bf4d1c;
    if (flags & 1) {
        TlsBlock* b = (TlsBlock*) TlsGetValue(g_AJ_TlsIndex);
        b->m_alloc->Free(this, 4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00865b20 ?Destroy12@DtorObj@exe_aj@@QAEPAU12@D@Z size=47
// RELOC: 0x11 DIR32 _g_AJ_TlsIndex
DtorObj* DtorObj::Destroy12(char flags) {
    m_vfptr = (void*) 0x00bf4d1c;
    if (flags & 1) {
        TlsBlock* b = (TlsBlock*) TlsGetValue(g_AJ_TlsIndex);
        b->m_alloc->Free(this, 12);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00865830 ?Release@Span16@exe_aj@@QAEXPAUAllocator@2@@Z size=57
void Span16::Release(Allocator* a) {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        a->Deallocate(m_data, (n & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00865b50 ?ReleaseGlobal@Span16@exe_aj@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AJ_Alloc
// RELOC: 0x27 DIR32 _g_AJ_Alloc
void Span16::ReleaseGlobal() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        Allocator& alloc = g_AJ_Alloc;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_size = 0x80000000;
}

// Residue: target `call dword ptr [__imp__TlsGetValue]` vs base `call dword ptr [__imp__TlsGetValue@4]` (control-flow).
// FUNCTION: SpinTires.exe 0x00865760 _FUN_00865760 size=57
// RELOC: 0x1 DIR32 _g_AJ_TlsIndex
// RELOC: 0x33 REL32 _FUN_005a25a0
//
// BLOCKED (66.5%, register/schedule residue): the bump allocation logic, the
// limit checks and the slow-path call agree, but the target keeps the TLS
// block in ecx (`mov ecx, eax` right after TlsGetValue) and materialises the
// rounded size as `shl edx, 4; add edx, 0x7f; and edx, -0x80`, while this build
// folds it to `(size + 7) << 4 & -0x80` in ecx and tail-calls the slow path:
//   target: push edx; call _FUN_005a25a0; pop esi; ret
//   base:   mov [esp+4], ecx; jmp _FUN_005a25a0
extern "C" void* __cdecl FUN_00865760(int size) {
    TlsHeap* h = (TlsHeap*) TlsGetValue(g_AJ_TlsIndex);
    int n = ((size << 4) + 0x7f) & ~0x7f;
    u32 old = h->m_bump;
    u32 p = old + n;
    if (n <= h->m_limit && p <= h->m_end) {
        h->m_bump = p;
        return (void*) old;
    }
    return FUN_005a25a0(n);
}

// FUNCTION: SpinTires.exe 0x00865800 _FUN_00865800 size=36
// RELOC: 0xa DIR32 _g_AJ_TlsIndex
extern "C" void __cdecl FUN_00865800(void* p) {
    if (p) {
        TlsBlock* b = (TlsBlock*) TlsGetValue(g_AJ_TlsIndex);
        b->m_alloc->Free(p, 12);
    }
}

// FUNCTION: SpinTires.exe 0x00865690 ?SplatY@Obj86@exe_aj@@QBEXPAUVec4@2@@Z size=40
void Obj86::SplatY(Vec4* out) const {
    float v = Splat(*(const float*) &m_04).w;
    out->x = v;
    out->y = v;
    out->z = v;
    out->w = v;
}

// FUNCTION: SpinTires.exe 0x008656c0 ?SplatX@Obj86@exe_aj@@QBEXPAUVec4@2@@Z size=39
void Obj86::SplatX(Vec4* out) const {
    float v = Splat(*(const float*) &m_vfptr).w;
    out->x = v;
    out->y = v;
    out->z = v;
    out->w = v;
}

// FUNCTION: SpinTires.exe 0x008656f0 ?SplatW@Obj86@exe_aj@@QBEXPAUVec4@2@@Z size=40
void Obj86::SplatW(Vec4* out) const {
    float v = Splat(*(const float*) &m_0C).w;
    out->x = v;
    out->y = v;
    out->z = v;
    out->w = v;
}

// FUNCTION: SpinTires.exe 0x00865720 ?SplatZ@Obj86@exe_aj@@QBEXPAUVec4@2@@Z size=40
void Obj86::SplatZ(Vec4* out) const {
    float v = Splat(*(const float*) &m_08).w;
    out->x = v;
    out->y = v;
    out->z = v;
    out->w = v;
}

// Residue: target `push ebx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00865580 ?CopyIndexed@Table@exe_aj@@QAEXPBEHPAUQuad@2@@Z size=64
//
// BLOCKED (27.4%, register allocation): the loop shape, the 16-byte element
// copy and the `ret 0xc` epilogue agree, but the target assigns
//   arg1 (indices) -> esi,  arg2 (count) -> ebx,  arg3 (dst) -> edi
// and re-copies dst to edx at the top of each iteration (`mov edx, edi`),
// while this build assigns
//   arg1 -> edi,  arg2 -> esi,  arg3 -> edx   (`movzx eax, byte ptr [edi]`).
// Same instruction multiset, different registers: a /GL + /LTCG backend choice.
void Table::CopyIndexed(const u8* indices, int count, Quad* dst) {
    do {
        *dst = m_base[*indices];
        indices++;
        dst++;
    } while (--count);
}

// ---------------------------------------------------------------------------
// 64-byte block copies.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0086b770 _FUN_0086b770 size=108
extern "C" void __cdecl FUN_0086b770(Quad4* dst, const Quad4* src) {
    dst->q0 = src->q0;
    dst->q1 = src->q1;
    dst->q2 = src->q2;
    dst->q3 = src->q3;
}

// FUNCTION: SpinTires.exe 0x00871460 ?CopyFrom@Quad4@exe_aj@@QAEXPBU12@@Z size=106
void Quad4::CopyFrom(const Quad4* src) {
    q0 = src->q0;
    q1 = src->q1;
    q2 = src->q2;
    q3 = src->q3;
}

// ---------------------------------------------------------------------------
// Single-float broadcasts into a 4-float vector: each component of the source
// is splatted across four consecutive floats.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00865a70 _FUN_00865a70 size=30
extern "C" void __cdecl FUN_00865a70(float* dst, const float* src) {
    float v = src[0];
    dst[0] = v;
    dst[1] = v;
    dst[2] = v;
    dst[3] = v;
}

// FUNCTION: SpinTires.exe 0x00865ea0 _FUN_00865ea0 size=53
extern "C" void __cdecl FUN_00865ea0(float* dst, const float* src) {
    float v = src[0];
    dst[0] = v;
    dst[1] = v;
    dst[2] = v;
    dst[3] = v;
    float w = src[1];
    dst[4] = w;
    dst[5] = w;
    dst[6] = w;
    dst[7] = w;
}

// FUNCTION: SpinTires.exe 0x00871070 _FUN_00871070 size=76
extern "C" void __cdecl FUN_00871070(float* dst, const float* src) {
    float v = src[0];
    dst[0] = v;
    dst[1] = v;
    dst[2] = v;
    dst[3] = v;
    float w = src[1];
    dst[4] = w;
    dst[5] = w;
    dst[6] = w;
    dst[7] = w;
    float u = src[2];
    dst[8] = u;
    dst[9] = u;
    dst[10] = u;
    dst[11] = u;
}

// FUNCTION: SpinTires.exe 0x008718f0 _FUN_008718f0 size=99
extern "C" void __cdecl FUN_008718f0(float* dst, const float* src) {
    float v = src[0];
    dst[0] = v;
    dst[1] = v;
    dst[2] = v;
    dst[3] = v;
    float w = src[1];
    dst[4] = w;
    dst[5] = w;
    dst[6] = w;
    dst[7] = w;
    float u = src[2];
    dst[8] = u;
    dst[9] = u;
    dst[10] = u;
    dst[11] = u;
    float t = src[3];
    dst[12] = t;
    dst[13] = t;
    dst[14] = t;
    dst[15] = t;
}

// ---------------------------------------------------------------------------
// Broadcast a source vector's components over a 16-float block (thiscall
// form: the destination is the object).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00871eb0 ?BroadcastFrom@Floats16@exe_aj@@QAEPAU12@PBM@Z size=99
Floats16* Floats16::BroadcastFrom(const float* src) {
    float v = src[0];
    f[0] = v;
    f[1] = v;
    f[2] = v;
    f[3] = v;
    float w = src[1];
    f[4] = w;
    f[5] = w;
    f[6] = w;
    f[7] = w;
    float u = src[2];
    f[8] = u;
    f[9] = u;
    f[10] = u;
    f[11] = u;
    float t = src[3];
    f[12] = t;
    f[13] = t;
    f[14] = t;
    f[15] = t;
    return this;
}

// ---------------------------------------------------------------------------
// Small x87 helpers over 3-float vectors.
// ---------------------------------------------------------------------------

// Residue: target `push ecx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00865500 _FUN_00865500 size=53
// RELOC: 0x15 DIR32 _g_AJ_Zero
//
// BLOCKED (76.7%, frame slot): every instruction of the body agrees except the
// storage of the two float roundings. The target reserves a fresh 4-byte local
// (`push ecx` prologue, `fstps (%esp)` / `flds (%esp)` / `fadds (%esp)`) while
// this build coalesces the temporary into the dead argument slot:
//   target: 51           push ecx
//   base:   (none)       - temp lives at 0x8(%esp), the vacated `a` slot
// The x87 value sequence (a1*b1, a0*b0 + 0.0, round, round, a2*b2) is identical.
extern "C" void __cdecl FUN_00865500(float* out, const float* a, const float* b) {
    float d = a[0] * b[0] + g_AJ_Zero;
    float e = a[1] * b[1] + d;
    *out = a[2] * b[2] + e;
}

// FUNCTION: SpinTires.exe 0x00865540 _FUN_00865540 size=51
extern "C" void __cdecl FUN_00865540(float* out, const u8* flags, const float* a, const float* b) {
    *out = (*flags & 0xF) ? *a : *b;
}

// ---------------------------------------------------------------------------
// 3x4 matrix times 3-vector, one row per output component. The accumulator
// is a single float carried across the rows, exactly as the target keeps its
// value on the x87 stack.
// ---------------------------------------------------------------------------

// Dot of one matrix row (4-float stride, first three components) with the
// vector. The running sum is threaded through the calls as a value.
static float DotRow(const float* a, const float* m, float s) {
    for (int j = 0; j < 3; j++) {
        s += a[j] * m[j];
    }
    return s;
}

// FUNCTION: SpinTires.exe 0x008658e0 _FUN_008658e0 size=105
extern "C" void __cdecl FUN_008658e0(float* out, const float* a, const float* m) {
    float s = 0;
    out[0] = DotRow(a, m, s);
    out[1] = DotRow(a, m + 4, s);
}

// FUNCTION: SpinTires.exe 0x00865c00 _FUN_00865c00 size=155
extern "C" void __cdecl FUN_00865c00(float* out, const float* a, const float* m) {
    float s = 0;
    out[0] = DotRow(a, m, s);
    out[1] = DotRow(a, m + 4, s);
    out[2] = DotRow(a, m + 8, s);
}

// FUNCTION: SpinTires.exe 0x0086b6a0 _FUN_0086b6a0 size=205
extern "C" void __cdecl FUN_0086b6a0(float* out, const float* a, const float* m) {
    float s = 0;
    out[0] = DotRow(a, m, s);
    out[1] = DotRow(a, m + 4, s);
    out[2] = DotRow(a, m + 8, s);
    out[3] = DotRow(a, m + 12, s);
}

// FUNCTION: SpinTires.exe 0x00871390 ?Mul@Mat4@exe_aj@@QAEXPBM0@Z size=205
void Mat4::Mul(const float* a, const float* m) {
    float s = 0;
    v[0] = DotRow(a, m, s);
    v[1] = DotRow(a, m + 4, s);
    v[2] = DotRow(a, m + 8, s);
    v[3] = DotRow(a, m + 12, s);
}

} // namespace exe_aj
