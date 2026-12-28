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

// ---------------------------------------------------------------------------
// Mask-selected component copies: for each output component, read the mask
// nibble/bit that guards it and copy the matching component from one of two
// source vectors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00865890 _FUN_00865890 size=76
extern "C" void __cdecl FUN_00865890(float* out, const u8* mask, const float* a, const float* b) {
    out[0] = (mask[0] & 0xF) ? a[0] : b[0];
    out[1] = (mask[4] & 0xF) ? a[1] : b[1];
}

// FUNCTION: SpinTires.exe 0x00865a90 _FUN_00865a90 size=123
extern "C" void __cdecl FUN_00865a90(float* out, const u8* mask, const float* a, const float* b) {
    out[0] = (mask[0] & 1) ? a[0] : b[0];
    out[1] = (mask[0] & 2) ? a[1] : b[1];
    out[2] = (mask[0] & 4) ? a[2] : b[2];
    out[3] = (mask[0] & 8) ? a[3] : b[3];
}

// FUNCTION: SpinTires.exe 0x00865b90 _FUN_00865b90 size=103
extern "C" void __cdecl FUN_00865b90(float* out, const u8* mask, const float* a, const float* b) {
    out[0] = (mask[0] & 0xF) ? a[0] : b[0];
    out[1] = (mask[4] & 0xF) ? a[1] : b[1];
    out[2] = (mask[8] & 0xF) ? a[2] : b[2];
}

// FUNCTION: SpinTires.exe 0x00865ee0 _FUN_00865ee0 size=223
extern "C" void __cdecl FUN_00865ee0(float* out, const u8* mask, const float* a, const float* b) {
    out[0] = (mask[0] & 1) ? a[0] : b[0];
    out[1] = (mask[0] & 2) ? a[1] : b[1];
    out[2] = (mask[0] & 4) ? a[2] : b[2];
    out[3] = (mask[0] & 8) ? a[3] : b[3];
    out[4] = (mask[4] & 1) ? a[4] : b[4];
    out[5] = (mask[4] & 2) ? a[5] : b[5];
    out[6] = (mask[4] & 4) ? a[6] : b[6];
    out[7] = (mask[4] & 8) ? a[7] : b[7];
}

// FUNCTION: SpinTires.exe 0x0086b620 _FUN_0086b620 size=127
extern "C" void __cdecl FUN_0086b620(float* out, const u8* mask, const float* a, const float* b) {
    out[0] = (mask[0] & 0xF) ? a[0] : b[0];
    out[1] = (mask[4] & 0xF) ? a[1] : b[1];
    out[2] = (mask[8] & 0xF) ? a[2] : b[2];
    out[3] = (mask[0xC] & 0xF) ? a[3] : b[3];
}

// thiscall form of the four-component select (destination is the object).
struct SelF4 {
    float v[4];

    void Select(const u8* mask, const float* a, const float* b);
};

// FUNCTION: SpinTires.exe 0x00871310 ?Select@SelF4@exe_aj@@QAEXPBEPBM1@Z size=127
void SelF4::Select(const u8* mask, const float* a, const float* b) {
    v[0] = (mask[0] & 0xF) ? a[0] : b[0];
    v[1] = (mask[4] & 0xF) ? a[1] : b[1];
    v[2] = (mask[8] & 0xF) ? a[2] : b[2];
    v[3] = (mask[0xC] & 0xF) ? a[3] : b[3];
}

// ---------------------------------------------------------------------------
// Comparison bitmasks: compare one scalar against four/four more components
// and pack the results into one bit per comparison.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00865950 _FUN_00865950 size=142
extern "C" void __cdecl FUN_00865950(const float* a, const float* m, u32* out) {
    float v = Splat(*a).w;
    *out = (v < m[0] ? 1 : 0) | (v < m[1] ? 2 : 0) | (v < m[2] ? 4 : 0) | (v < m[3] ? 8 : 0);
}

// FUNCTION: SpinTires.exe 0x008659e0 _FUN_008659e0 size=142
extern "C" void __cdecl FUN_008659e0(const float* a, const float* m, u32* out) {
    float v = Splat(*a).w;
    *out = (v > m[0] ? 1 : 0) | (v > m[1] ? 2 : 0) | (v > m[2] ? 4 : 0) | (v > m[3] ? 8 : 0);
}

// FUNCTION: SpinTires.exe 0x00865ca0 _FUN_00865ca0 size=247
extern "C" void __cdecl FUN_00865ca0(const float* a, const float* m, u32* out) {
    Vec4 vy = Splat(a[1]);
    Vec4 vx = Splat(a[0]);
    out[0] = (vx.w < m[0] ? 1 : 0) | (vx.w < m[1] ? 2 : 0) | (vx.w < m[2] ? 4 : 0) | (vx.w < m[3] ? 8 : 0);
    out[1] = (vy.w < m[4] ? 1 : 0) | (vy.w < m[5] ? 2 : 0) | (vy.w < m[6] ? 4 : 0) | (vy.w < m[7] ? 8 : 0);
}

// FUNCTION: SpinTires.exe 0x00865da0 _FUN_00865da0 size=247
extern "C" void __cdecl FUN_00865da0(const float* a, const float* m, u32* out) {
    Vec4 vy = Splat(a[1]);
    Vec4 vx = Splat(a[0]);
    out[0] = (vx.w > m[0] ? 1 : 0) | (vx.w > m[1] ? 2 : 0) | (vx.w > m[2] ? 4 : 0) | (vx.w > m[3] ? 8 : 0);
    out[1] = (vy.w > m[4] ? 1 : 0) | (vy.w > m[5] ? 2 : 0) | (vy.w > m[6] ? 4 : 0) | (vy.w > m[7] ? 8 : 0);
}

// FUNCTION: SpinTires.exe 0x0086b5e0 @FUN_0086b5e0@4 size=60
// RELOC: 0x13 DIR32 _g_AJ_Alloc
// RELOC: 0x27 DIR32 _g_AJ_Alloc
extern "C" void __fastcall FUN_0086b5e0(Span16* s) {
    s32 n = s->m_size;
    s->m_04 = 0;
    if ((n & 0x80000000) == 0) {
        Allocator& alloc = g_AJ_Alloc;
        alloc.Deallocate(s->m_data, (n & 0x3fffffff) * 16);
    }
    s->m_data = 0;
    s->m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008657a0 _FUN_008657a0 size=69
// RELOC: 0x1 DIR32 _g_AJ_TlsIndex
// RELOC: 0x40 REL32 ?Shrink@TlsHeap@exe_aj@@QAEXPAXI@Z
extern "C" void __cdecl FUN_008657a0(void* p, int count) {
    TlsHeap* h = (TlsHeap*) TlsGetValue(g_AJ_TlsIndex);
    u32 n = (count * 16 + 0x7f) & ~0x7f;
    u32 a = (n + 0xf) & ~0xf;
    if ((s32) n > h->m_limit || (u32) p + a != h->m_bump || h->m_last == (u32) p) {
        h->Shrink(p, a);
        return;
    }
    h->m_bump = (u32) p;
}

// ---------------------------------------------------------------------------
// Span with capacity: data, spare word, tagged size, second data view and a
// capacity word. Initialises from an element count, bump-allocating the
// backing store when the TLS heap has room.
// ---------------------------------------------------------------------------

struct Span5 {
    void* m_data;       // +0x00
    u32 m_04;           // +0x04
    s32 m_size;         // +0x08
    void* m_0C;         // +0x0C
    u32 m_cap;          // +0x10

    Span5* Init(u32 count);
    void Release();
};
DECOMP_SIZE_ASSERT(Span5, 0x14);

// FUNCTION: SpinTires.exe 0x00871210 ?Init@Span5@exe_aj@@QAEPAU12@I@Z size=106
// RELOC: 0x1e DIR32 _g_AJ_TlsIndex
// RELOC: 0x50 REL32 ?Allocate@TlsHeap@exe_aj@@QAEPAXI@Z
Span5* Span5::Init(u32 count) {
    m_data = 0;
    m_04 = 0;
    m_size = 0x80000000;
    m_cap = count;
    void* p = 0;
    if (count != 0) {
        TlsHeap* h = (TlsHeap*) TlsGetValue(g_AJ_TlsIndex);
        u32 n = (count * 16 + 0x7f) & ~0x7f;
        u8* old = (u8*) h->m_bump;
        u8* end = old + n;
        if ((s32) n > h->m_limit || (u32) end > h->m_end) {
            p = h->Allocate(n);
        } else {
            h->m_bump = (u32) end;
            p = old;
        }
    }
    m_size = count | 0x80000000;
    m_data = p;
    m_0C = p;
    return this;
}

// FUNCTION: SpinTires.exe 0x00871280 ?Release@Span5@exe_aj@@QAEXXZ size=141
// RELOC: 0x14 DIR32 _g_AJ_TlsIndex
// RELOC: 0x4d REL32 ?Shrink@TlsHeap@exe_aj@@QAEXPAXI@Z
// RELOC: 0x66 DIR32 _g_AJ_Alloc
// RELOC: 0x7a DIR32 _g_AJ_Alloc
void Span5::Release() {
    void* p = m_0C;
    if (m_0C == m_data) {
        m_04 = 0;
    }
    u32 cap = m_cap;
    TlsHeap* h = (TlsHeap*) TlsGetValue(g_AJ_TlsIndex);
    u32 n = (cap * 16 + 0x7f) & ~0x7f;
    u32 a = (n + 0xf) & ~0xf;
    if ((s32) n > h->m_limit || (u32) p + a != h->m_bump || h->m_last == (u32) p) {
        h->Shrink(p, a);
    } else {
        h->m_bump = (u32) p;
    }
    m_04 = 0;
    if ((m_size & 0x80000000) == 0) {
        Allocator& alloc = g_AJ_Alloc;
        alloc.Deallocate(m_data, (m_size & 0x3fffffff) * 16);
    }
    m_size = 0x80000000;
    m_data = 0;
}

// ---------------------------------------------------------------------------
// Split a packed nibble byte and copy from two tables: the high nibble selects
// a run from the first table, the low nibble from the second.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008655c0 _FUN_008655c0@28 size=75
extern "C" void __stdcall FUN_008655c0(const u8* idx, Table* t1, Table* t2,
                                       u32* c1, Quad* d1, u32* c2, Quad* d2) {
    u32 v = idx[4];
    *c1 = v >> 4;
    *c2 = v & 0xf;
    t1->CopyIndexed(idx, *c1, d1);
    t2->CopyIndexed(idx + *c1, *c2, d2);
}

// FUNCTION: SpinTires.exe 0x00865870 _FUN_00865870@28 size=31
extern "C" void __stdcall FUN_00865870(void* u1, Table* t, void* u3, void* u4, Quad* dst, void* u6, void* u7) {
    u8 index = 0;
    t->CopyIndexed(&index, 1, dst);
}

// ---------------------------------------------------------------------------
// Virtual dispatch thunk: forward to vtable slot 4 with the index scaled by
// the element size (16 bytes).
// ---------------------------------------------------------------------------

struct Disp {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Call(void* p, int index);

    void Wrap(void* p, int index);
};

// FUNCTION: SpinTires.exe 0x008654c0 ?Wrap@Disp@exe_aj@@QAEXPAXH@Z size=18
void Disp::Wrap(void* p, int index) {
    Call(p, index * 16);
}

// ---------------------------------------------------------------------------
// Integer mask-selected copies (same shape as the float selects, u32 data).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008710c0 _FUN_008710c0 size=323
extern "C" void __cdecl FUN_008710c0(float* out, const u8* mask, const float* a, const float* b) {
    out[0] = (mask[0] & 1) ? a[0] : b[0];
    out[1] = (mask[0] & 2) ? a[1] : b[1];
    out[2] = (mask[0] & 4) ? a[2] : b[2];
    out[3] = (mask[0] & 8) ? a[3] : b[3];
    out[4] = (mask[4] & 1) ? a[4] : b[4];
    out[5] = (mask[4] & 2) ? a[5] : b[5];
    out[6] = (mask[4] & 4) ? a[6] : b[6];
    out[7] = (mask[4] & 8) ? a[7] : b[7];
    out[8] = (mask[8] & 1) ? a[8] : b[8];
    out[9] = (mask[8] & 2) ? a[9] : b[9];
    out[10] = (mask[8] & 4) ? a[10] : b[10];
    out[11] = (mask[8] & 8) ? a[11] : b[11];
}

// FUNCTION: SpinTires.exe 0x00871960 _FUN_00871960 size=423
extern "C" void __cdecl FUN_00871960(float* out, const u8* mask, const float* a, const float* b) {
    out[0] = (mask[0] & 1) ? a[0] : b[0];
    out[1] = (mask[0] & 2) ? a[1] : b[1];
    out[2] = (mask[0] & 4) ? a[2] : b[2];
    out[3] = (mask[0] & 8) ? a[3] : b[3];
    out[4] = (mask[4] & 1) ? a[4] : b[4];
    out[5] = (mask[4] & 2) ? a[5] : b[5];
    out[6] = (mask[4] & 4) ? a[6] : b[6];
    out[7] = (mask[4] & 8) ? a[7] : b[7];
    out[8] = (mask[8] & 1) ? a[8] : b[8];
    out[9] = (mask[8] & 2) ? a[9] : b[9];
    out[10] = (mask[8] & 4) ? a[10] : b[10];
    out[11] = (mask[8] & 8) ? a[11] : b[11];
    out[12] = (mask[0xC] & 1) ? a[12] : b[12];
    out[13] = (mask[0xC] & 2) ? a[13] : b[13];
    out[14] = (mask[0xC] & 4) ? a[14] : b[14];
    out[15] = (mask[0xC] & 8) ? a[15] : b[15];
}

struct SelI16 {
    float v[16];

    void Select(const u8* mask, const float* a, const float* b);
};

// FUNCTION: SpinTires.exe 0x00871f20 ?Select@SelI16@exe_aj@@QAEXPBEPBM1@Z size=423
void SelI16::Select(const u8* mask, const float* a, const float* b) {
    v[0] = (mask[0] & 1) ? a[0] : b[0];
    v[1] = (mask[0] & 2) ? a[1] : b[1];
    v[2] = (mask[0] & 4) ? a[2] : b[2];
    v[3] = (mask[0] & 8) ? a[3] : b[3];
    v[4] = (mask[4] & 1) ? a[4] : b[4];
    v[5] = (mask[4] & 2) ? a[5] : b[5];
    v[6] = (mask[4] & 4) ? a[6] : b[6];
    v[7] = (mask[4] & 8) ? a[7] : b[7];
    v[8] = (mask[8] & 1) ? a[8] : b[8];
    v[9] = (mask[8] & 2) ? a[9] : b[9];
    v[10] = (mask[8] & 4) ? a[10] : b[10];
    v[11] = (mask[8] & 8) ? a[11] : b[11];
    v[12] = (mask[0xC] & 1) ? a[12] : b[12];
    v[13] = (mask[0xC] & 2) ? a[13] : b[13];
    v[14] = (mask[0xC] & 4) ? a[14] : b[14];
    v[15] = (mask[0xC] & 8) ? a[15] : b[15];
}

// ---------------------------------------------------------------------------
// Multi-row comparison bitmasks: one row per source component, four
// comparisons per row.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00870db0 _FUN_00870db0 size=351
extern "C" void __cdecl FUN_00870db0(const float* a, const float* m, u32* out) {
    Vec4 vz = Splat(a[2]);
    Vec4 vy = Splat(a[1]);
    Vec4 vx = Splat(a[0]);
    out[0] = (vx.w < m[0] ? 1 : 0) | (vx.w < m[1] ? 2 : 0) | (vx.w < m[2] ? 4 : 0) | (vx.w < m[3] ? 8 : 0);
    out[1] = (vy.w < m[4] ? 1 : 0) | (vy.w < m[5] ? 2 : 0) | (vy.w < m[6] ? 4 : 0) | (vy.w < m[7] ? 8 : 0);
    out[2] = (vz.w < m[8] ? 1 : 0) | (vz.w < m[9] ? 2 : 0) | (vz.w < m[10] ? 4 : 0) | (vz.w < m[11] ? 8 : 0);
}

// FUNCTION: SpinTires.exe 0x00870f10 _FUN_00870f10 size=351
extern "C" void __cdecl FUN_00870f10(const float* a, const float* m, u32* out) {
    Vec4 vz = Splat(a[2]);
    Vec4 vy = Splat(a[1]);
    Vec4 vx = Splat(a[0]);
    out[0] = (vx.w > m[0] ? 1 : 0) | (vx.w > m[1] ? 2 : 0) | (vx.w > m[2] ? 4 : 0) | (vx.w > m[3] ? 8 : 0);
    out[1] = (vy.w > m[4] ? 1 : 0) | (vy.w > m[5] ? 2 : 0) | (vy.w > m[6] ? 4 : 0) | (vy.w > m[7] ? 8 : 0);
    out[2] = (vz.w > m[8] ? 1 : 0) | (vz.w > m[9] ? 2 : 0) | (vz.w > m[10] ? 4 : 0) | (vz.w > m[11] ? 8 : 0);
}

// FUNCTION: SpinTires.exe 0x00871550 _FUN_00871550 size=455
extern "C" void __cdecl FUN_00871550(const float* a, const float* m, u32* out) {
    Vec4 vw = Splat(a[3]);
    Vec4 vz = Splat(a[2]);
    Vec4 vy = Splat(a[1]);
    Vec4 vx = Splat(a[0]);
    out[0] = (vx.w < m[0] ? 1 : 0) | (vx.w < m[1] ? 2 : 0) | (vx.w < m[2] ? 4 : 0) | (vx.w < m[3] ? 8 : 0);
    out[1] = (vy.w < m[4] ? 1 : 0) | (vy.w < m[5] ? 2 : 0) | (vy.w < m[6] ? 4 : 0) | (vy.w < m[7] ? 8 : 0);
    out[2] = (vz.w < m[8] ? 1 : 0) | (vz.w < m[9] ? 2 : 0) | (vz.w < m[10] ? 4 : 0) | (vz.w < m[11] ? 8 : 0);
    out[3] = (vw.w < m[12] ? 1 : 0) | (vw.w < m[13] ? 2 : 0) | (vw.w < m[14] ? 4 : 0) | (vw.w < m[15] ? 8 : 0);
}

// FUNCTION: SpinTires.exe 0x00871720 _FUN_00871720 size=455
extern "C" void __cdecl FUN_00871720(const float* a, const float* m, u32* out) {
    Vec4 vw = Splat(a[3]);
    Vec4 vz = Splat(a[2]);
    Vec4 vy = Splat(a[1]);
    Vec4 vx = Splat(a[0]);
    out[0] = (vx.w > m[0] ? 1 : 0) | (vx.w > m[1] ? 2 : 0) | (vx.w > m[2] ? 4 : 0) | (vx.w > m[3] ? 8 : 0);
    out[1] = (vy.w > m[4] ? 1 : 0) | (vy.w > m[5] ? 2 : 0) | (vy.w > m[6] ? 4 : 0) | (vy.w > m[7] ? 8 : 0);
    out[2] = (vz.w > m[8] ? 1 : 0) | (vz.w > m[9] ? 2 : 0) | (vz.w > m[10] ? 4 : 0) | (vz.w > m[11] ? 8 : 0);
    out[3] = (vw.w > m[12] ? 1 : 0) | (vw.w > m[13] ? 2 : 0) | (vw.w > m[14] ? 4 : 0) | (vw.w > m[15] ? 8 : 0);
}

struct MaskRows4 {
    float v[4];

    void Less(const float* m, u32* out);
    void Greater(const float* m, u32* out);
};

// FUNCTION: SpinTires.exe 0x00871b10 ?Less@MaskRows4@exe_aj@@QAEXPBMPAI@Z size=456
void MaskRows4::Less(const float* m, u32* out) {
    Vec4 vw = Splat(v[3]);
    Vec4 vz = Splat(v[2]);
    Vec4 vy = Splat(v[1]);
    Vec4 vx = Splat(v[0]);
    out[0] = (vx.w < m[0] ? 1 : 0) | (vx.w < m[1] ? 2 : 0) | (vx.w < m[2] ? 4 : 0) | (vx.w < m[3] ? 8 : 0);
    out[1] = (vy.w < m[4] ? 1 : 0) | (vy.w < m[5] ? 2 : 0) | (vy.w < m[6] ? 4 : 0) | (vy.w < m[7] ? 8 : 0);
    out[2] = (vz.w < m[8] ? 1 : 0) | (vz.w < m[9] ? 2 : 0) | (vz.w < m[10] ? 4 : 0) | (vz.w < m[11] ? 8 : 0);
    out[3] = (vw.w < m[12] ? 1 : 0) | (vw.w < m[13] ? 2 : 0) | (vw.w < m[14] ? 4 : 0) | (vw.w < m[15] ? 8 : 0);
}

// FUNCTION: SpinTires.exe 0x00871ce0 ?Greater@MaskRows4@exe_aj@@QAEXPBMPAI@Z size=456
void MaskRows4::Greater(const float* m, u32* out) {
    Vec4 vw = Splat(v[3]);
    Vec4 vz = Splat(v[2]);
    Vec4 vy = Splat(v[1]);
    Vec4 vx = Splat(v[0]);
    out[0] = (vx.w > m[0] ? 1 : 0) | (vx.w > m[1] ? 2 : 0) | (vx.w > m[2] ? 4 : 0) | (vx.w > m[3] ? 8 : 0);
    out[1] = (vy.w > m[4] ? 1 : 0) | (vy.w > m[5] ? 2 : 0) | (vy.w > m[6] ? 4 : 0) | (vy.w > m[7] ? 8 : 0);
    out[2] = (vz.w > m[8] ? 1 : 0) | (vz.w > m[9] ? 2 : 0) | (vz.w > m[10] ? 4 : 0) | (vz.w > m[11] ? 8 : 0);
    out[3] = (vw.w > m[12] ? 1 : 0) | (vw.w > m[13] ? 2 : 0) | (vw.w > m[14] ? 4 : 0) | (vw.w > m[15] ? 8 : 0);
}

// ---------------------------------------------------------------------------
// Zero two 4-float blocks, then forward to the big matrix helper.
// ---------------------------------------------------------------------------

struct Big {
    void Run(void* a, void* b);
};

// FUNCTION: SpinTires.exe 0x0087f520 _FUN_0087f520@28 size=54
// RELOC: 0x2f REL32 ?Run@Big@exe_aj@@QAEXPAX0@Z
extern "C" void __stdcall FUN_0087f520(Big* self, void* a, void* c, void* d, void* b, float* p6, float* p7) {
    p6[0] = 0;
    p6[1] = 0;
    p6[2] = 0;
    p6[3] = 0;
    p7[0] = 0;
    p7[1] = 0;
    p7[2] = 0;
    p7[3] = 0;
    self->Run(a, b);
}

// ---------------------------------------------------------------------------
// Coverage survey (third pass): the only functions.tsv entries in
// 0x00860000..0x0087ffff with no // FUNCTION: owner are the nine below. All
// are large aligned-frame x87 solver/matrix bodies (2,491..32,490 B) or a
// wrapper over one. WALL CLASSIFICATION: FP/frame/EH + LTCG-ABI (not attempted
// as byte-exact reconstructions). Their entry instructions already witness the
// wall: `andl $-0x10, %esp` plus `__alloca_probe(0x10f4)` at 0x0087f56b,
// `__alloca_probe(0x1094)` at 0x008776ab, `__alloca_probe(0x1154)` at
// 0x0085cdbb (0x005a25a0 __thiscall slow path), and multi-KB aligned frames
// (`subl $0xcb4,%esp` at 0x00865fc6, `subl $0xc94,%esp` at 0x0086b7e6,
// `subl $0x664,%esp` at 0x00840876) with opaque 2..3 KB local layouts and
// custom-register `this` (e.g. `movl (%ecx), %edx` at 0x00840886 before any
// write to ecx). Under single-TU MSVC 9 neither the dynamic aligned frame nor
// the LTCG register ABI can be expressed in clean C++.
//   0x00865fc0 (21932 B) - aligned 0xcb4 frame, x87 solver loop, ret $0x20
//   0x0086b7e0 (21850 B) - aligned 0xc94 frame, __stdcall ret 0x20, bool out
//   0x008714d0 (113 B)   - wrapper calling 0x0086b7e0 with a 0xdc frame,
//                          literal table 0xc10e10 and global 0x00becf90
//   0x008720d0 (2491 B)  - aligned 0xf4 frame, x87 matrix-vector loop
//   0x00872a90 (8461 B)  - aligned 0x1a4 frame, negated x87 vector math
//   0x00874ba0 (2492 B)  - aligned 0xf4 frame, x87 row dot products
//   0x00875560 (8499 B)  - aligned 0x1b4 frame, negated x87 vector math
//   0x008776a0 (32243 B) - __alloca_probe(0x1094), x87 solver body, ret $0x20
//   0x0087f560 (32490 B) - __alloca_probe(0x10f4), x87 solver body, ret $0x18
// ---------------------------------------------------------------------------

} // namespace exe_aj
