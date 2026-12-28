#include "exe/exe_au.h"

#include <math.h>

// Byte lookup table at SpinTires.exe 0x00caa3d4 (pinned by // RELOC: below).
extern "C" u8 g_AU_caa3d4[];

// Bias added to the first matrix product (double global, zero in the image).
extern "C" const double g_AU_c56d58;

// Havok-style 16-byte-aligned vector: a local of this type forces the aligned
// frame prologue (and esp,-16) seen on every framed function in this range.
struct __declspec(align(16)) Vec4A {
    float x, y, z, w;
};

// ---------------------------------------------------------------------------
// SpinTires.exe 0x009c0000..0x009dffff leaf helpers (unit exe/exe_au).
// x87 throughout: no /arch:SSE2, /fp:precise.
// ---------------------------------------------------------------------------

namespace exe_au {

// --- Vec3 add / sub (0x009c5d20 / 0x009c5d40) ------------------------------

// FUNCTION: SpinTires.exe 0x009c5d20 ?Add@Vec3At0@exe_au@@QAEXPBU12@@Z size=31
void Vec3At0::Add(const Vec3At0* other) {
    m_x += other->m_x;
    m_y += other->m_y;
    m_z += other->m_z;
}

// FUNCTION: SpinTires.exe 0x009c5d40 ?Sub@Vec3At0@exe_au@@QAEXPBU12@@Z size=31
void Vec3At0::Sub(const Vec3At0* other) {
    m_x -= other->m_x;
    m_y -= other->m_y;
    m_z -= other->m_z;
}

// --- this+offset accessors --------------------------------------------------

// FUNCTION: SpinTires.exe 0x009c5d60 ?Data@Obj10@exe_au@@QAEPAEXZ size=4
u8* Obj10::Data() {
    return m_data;
}

// FUNCTION: SpinTires.exe 0x009c5dc0 ?Data@Obj0C@exe_au@@QAEPAEXZ size=4
u8* Obj0C::Data() {
    return m_data;
}

// FUNCTION: SpinTires.exe 0x009c5da0 ?Data@Obj60@exe_au@@QAEPAEXZ size=4
u8* Obj60::Data() {
    return m_data;
}

// --- packed 2-bit field -----------------------------------------------------

// FUNCTION: SpinTires.exe 0x009c5d80 ?GetBits@BitsAt0@exe_au@@QBEIH@Z size=20
u32 BitsAt0::GetBits(int index) const {
    return (m_bits >> (index * 2)) & 3;
}

// --- single float at +0x1c --------------------------------------------------

// FUNCTION: SpinTires.exe 0x009c5db0 ?Get@Float1C_A@exe_au@@QBEMXZ size=4
float Float1C_A::Get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x009c5dd0 ?Get@Float1C_B@exe_au@@QBEMXZ size=4
float Float1C_B::Get() const {
    return m_value;
}

// --- count-scaled offsets ---------------------------------------------------

// FUNCTION: SpinTires.exe 0x009c5de0 ?Offset@Word4@exe_au@@QBEHH@Z size=14
s32 Word4::Offset(s32 index) const {
    return m_count * 128 + index;
}

// FUNCTION: SpinTires.exe 0x009c5df0 ?Offset@Word6@exe_au@@QBEHH@Z size=14
s32 Word6::Offset(s32 index) const {
    return m_count * 128 + index;
}

// --- strided inline arrays --------------------------------------------------

// FUNCTION: SpinTires.exe 0x009c5e10 ?Element@Mesh48@exe_au@@QAEPAEXZ size=15
u8* Mesh48::Element() {
    return m_data + m_count * 48;
}

// FUNCTION: SpinTires.exe 0x009c5e20 ?Element@Mesh60@exe_au@@QAEPAEXZ size=16
u8* Mesh60::Element() {
    return m_data + m_count * 60;
}

// FUNCTION: SpinTires.exe 0x009c5e30 ?Element@Mesh64@exe_au@@QAEPAEXZ size=12
u8* Mesh64::Element() {
    return m_data + m_count * 64;
}

// --- eight-float helpers ----------------------------------------------------

// FUNCTION: SpinTires.exe 0x009c5e50 ?SetZero@Floats8@exe_au@@QAEXXZ size=26
void Floats8::SetZero() {
    m_value[0] = 0.0f;
    m_value[1] = 0.0f;
    m_value[2] = 0.0f;
    m_value[3] = 0.0f;
    m_value[4] = 0.0f;
    m_value[5] = 0.0f;
    m_value[6] = 0.0f;
    m_value[7] = 0.0f;
}

// FUNCTION: SpinTires.exe 0x009c5e70 ?Sub@Vec8Diff@exe_au@@QAEXPBM0@Z size=80
void Vec8Diff::Sub(const float* a, const float* b) {
    m_value[0] = a[0] - b[0];
    m_value[1] = a[1] - b[1];
    m_value[2] = a[2] - b[2];
    m_value[3] = a[3] - b[3];
    m_value[4] = a[4] - b[4];
    m_value[5] = a[5] - b[5];
    m_value[6] = a[6] - b[6];
    m_value[7] = a[7] - b[7];
}

// --- byte slots -------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x009c5f50 ?Get@ByteSlotA@exe_au@@QBEHXZ size=4
int ByteSlotA::Get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x009c5f60 ?CompareEq@ByteSlotA@exe_au@@QBEPAEPAEE@Z size=18
u8* ByteSlotA::CompareEq(u8* out, u8 value) const {
    *out = m_value == value;
    return out;
}

// FUNCTION: SpinTires.exe 0x009c5f80 ?Get@ByteSlotB@exe_au@@QBEHXZ size=4
int ByteSlotB::Get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x009c5f90 ?CompareNe@ByteSlotB@exe_au@@QBEPACPACC@Z size=18
s8* ByteSlotB::CompareNe(s8* out, s8 value) const {
    *out = m_value != value;
    return out;
}

// --- int slots --------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x009c5fc0 ?Set@SlotA@exe_au@@QAEXH@Z size=9
void SlotA::Set(s32 value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x009c5fd0 ?Get@SlotA@exe_au@@QBEHXZ size=3
s32 SlotA::Get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x009c5fe0 ?Self@SlotA@exe_au@@QAEPAU12@XZ size=3
SlotA* SlotA::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x009c5ff0 ?Set@SlotB@exe_au@@QAEXH@Z size=9
void SlotB::Set(s32 value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x009c6000 ?Get@SlotB@exe_au@@QBEHXZ size=3
s32 SlotB::Get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x009c6010 ?Self@SlotB@exe_au@@QAEPAU12@XZ size=3
SlotB* SlotB::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x009c6020 ?Set@SlotC@exe_au@@QAEXH@Z size=9
void SlotC::Set(s32 value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x009c6030 ?Get@SlotC@exe_au@@QBEHXZ size=3
s32 SlotC::Get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x009c6040 ?Self@SlotC@exe_au@@QAEPAU12@XZ size=3
SlotC* SlotC::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x009c6050 ?Set@SlotD@exe_au@@QAEXH@Z size=9
void SlotD::Set(s32 value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x009c6060 ?Self@SlotD@exe_au@@QAEPAU12@XZ size=3
SlotD* SlotD::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x009c6070 ?Set@SlotE@exe_au@@QAEXH@Z size=9
void SlotE::Set(s32 value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x009c6080 ?Get@SlotE@exe_au@@QBEHXZ size=3
s32 SlotE::Get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x009c6090 ?Self@SlotE@exe_au@@QAEPAU12@XZ size=3
SlotE* SlotE::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x009c60a0 ?Set@SlotF@exe_au@@QAEXH@Z size=9
void SlotF::Set(s32 value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x009c60b0 ?Get@SlotF@exe_au@@QBEHXZ size=3
s32 SlotF::Get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x009c60c0 ?Self@SlotF@exe_au@@QAEPAU12@XZ size=3
SlotF* SlotF::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x009c60d0 ?Set@SlotG@exe_au@@QAEXH@Z size=9
void SlotG::Set(s32 value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x009c60e0 ?Get@SlotG@exe_au@@QBEHXZ size=3
s32 SlotG::Get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x009c5d70 ?Self@SlotI@exe_au@@QAEPAU12@XZ size=3
SlotI* SlotI::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x009c5fb0 ?Self@SlotJ@exe_au@@QAEPAU12@XZ size=3
SlotJ* SlotJ::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x009ccc00 ?Self@SlotH@exe_au@@QAEPAU12@XZ size=3
SlotH* SlotH::Self() {
    return this;
}

} // namespace exe_au

// ---------------------------------------------------------------------------
// Free helpers (cdecl).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x009c5e00 _FUN_009c5e00 size=8
extern "C" u8* FUN_009c5e00(u8* self) {
    return self + 0x20;
}

// FUNCTION: SpinTires.exe 0x009c5e40 _FUN_009c5e40 size=8
extern "C" u8* FUN_009c5e40(u8* self) {
    return self + 0x20;
}

// FUNCTION: SpinTires.exe 0x009c5ec0 _FUN_009c5ec0 size=8
extern "C" u8* FUN_009c5ec0(u8* self) {
    return self + 0x20;
}

// FUNCTION: SpinTires.exe 0x009c5ed0 _FUN_009c5ed0 size=19
extern "C" u8* FUN_009c5ed0(u8* base, int index) {
    return base + 0x20 + index * 0x90;
}

// FUNCTION: SpinTires.exe 0x009c5ef0 _FUN_009c5ef0 size=1
extern "C" void FUN_009c5ef0() {}

// FUNCTION: SpinTires.exe 0x009c5f00 _FUN_009c5f00 size=1
extern "C" void FUN_009c5f00() {}

// FUNCTION: SpinTires.exe 0x009c5f10 _FUN_009c5f10 size=1
extern "C" void FUN_009c5f10() {}

// FUNCTION: SpinTires.exe 0x009c5f20 _FUN_009c5f20 size=1
extern "C" void FUN_009c5f20() {}

// FUNCTION: SpinTires.exe 0x009c5f30 _FUN_009c5f30 size=1
extern "C" void FUN_009c5f30() {}

// FUNCTION: SpinTires.exe 0x009c5f40 _FUN_009c5f40 size=1
extern "C" void FUN_009c5f40() {}

// FUNCTION: SpinTires.exe 0x009c61f0 _FUN_009c61f0 size=11
extern "C" int FUN_009c61f0(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x009c6200 _FUN_009c6200 size=11
extern "C" int FUN_009c6200(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x009c6210 _FUN_009c6210 size=11
extern "C" int FUN_009c6210(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x009c6220 _FUN_009c6220 size=11
extern "C" int FUN_009c6220(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x009c6230 _FUN_009c6230 size=11
extern "C" int FUN_009c6230(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x009c6240 _FUN_009c6240 size=11
extern "C" int FUN_009c6240(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x009c6250 _FUN_009c6250 size=21
extern "C" int FUN_009c6250(int cond, int b, int c) {
    return b ^ ((b ^ c) & -cond);
}

// ---------------------------------------------------------------------------
// Swizzle copies (0x009c60f0..0x009c61e6).
// ---------------------------------------------------------------------------

namespace exe_au {

// FUNCTION: SpinTires.exe 0x009c60f0 ?Set@SwzA@exe_au@@QAEXPBM@Z size=57
void SwzA::Set(const float* v) {
    // The destination may alias the source, so the components are saved
    // before the first store.
    float x = v[0];
    float y = v[1];
    float w = v[3];
    m_x = v[2];
    m_y = x;
    m_z = y;
    m_w = w;
}

// FUNCTION: SpinTires.exe 0x009c6130 ?Set@SwzB@exe_au@@QAEXPBM@Z size=57
void SwzB::Set(const float* v) {
    float y = v[3];
    float z = v[3];
    float w = v[3];
    float x = v[0];
    m_x = x;
    m_y = y;
    m_z = z;
    m_w = w;
}

// FUNCTION: SpinTires.exe 0x009c6170 ?Set@SwzC@exe_au@@QAEXPBM@Z size=57
void SwzC::Set(const float* v) {
    float y = v[0];
    float z = v[3];
    float w = v[3];
    float x = v[3];
    m_x = x;
    m_y = y;
    m_z = z;
    m_w = w;
}

// FUNCTION: SpinTires.exe 0x009c61b0 ?Set@SwzD@exe_au@@QAEXPBM@Z size=57
void SwzD::Set(const float* v) {
    float y = v[3];
    float z = v[0];
    float w = v[3];
    float x = v[3];
    m_x = x;
    m_y = y;
    m_z = z;
    m_w = w;
}

// ---------------------------------------------------------------------------
// Float store-to-out accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x009c68f0 ?AddDiag@Mat34@exe_au@@QAEXPBM@Z size=128
void Mat34::AddDiag(const float* p) {
    Vec4A d;
    d.x = *p;
    m[0] += d.x;
    m[1] += 0.0f;
    m[2] += 0.0f;
    m[3] += 0.0f;
    m[4] += 0.0f;
    m[5] += d.x;
    m[6] += 0.0f;
    m[7] += 0.0f;
    m[8] += 0.0f;
    m[9] += 0.0f;
    m[10] += d.x;
    m[11] += 0.0f;
}

// FUNCTION: SpinTires.exe 0x009c6970 ?Get@Float0C_A@exe_au@@QBEXPAM@Z size=12
void Float0C_A::Get(float* out) const {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x009c6980 ?Get@Float1C_C@exe_au@@QBEXPAM@Z size=12
void Float1C_C::Get(float* out) const {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x009c6990 ?Get@Float0C_B@exe_au@@QBEXPAM@Z size=12
void Float0C_B::Get(float* out) const {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x009c69a0 ?Get@Float1C_D@exe_au@@QBEXPAM@Z size=12
void Float1C_D::Get(float* out) const {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x009c69b0 ?Get@Float2C_A@exe_au@@QBEXPAM@Z size=12
void Float2C_A::Get(float* out) const {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x009c69c0 ?Get@Float0C_C@exe_au@@QBEXPAM@Z size=12
void Float0C_C::Get(float* out) const {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x009c69d0 ?Get@Float2C_B@exe_au@@QBEXPAM@Z size=12
void Float2C_B::Get(float* out) const {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x009c6d40 ?Get@Float30@exe_au@@QBEXPAM@Z size=12
void Float30::Get(float* out) const {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x009c6d50 ?Get@Float34@exe_au@@QBEXPAM@Z size=12
void Float34::Get(float* out) const {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x009c6d60 ?Get@Float38@exe_au@@QBEXPAM@Z size=12
void Float38::Get(float* out) const {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x009c6d70 ?Get@Float3C@exe_au@@QBEXPAM@Z size=12
void Float3C::Get(float* out) const {
    *out = m_value;
}

// ---------------------------------------------------------------------------
// Strided inline arrays.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x009c6a10 ?Element@Mesh144@exe_au@@QAEPAEXZ size=15
u8* Mesh144::Element() {
    return m_data + m_count * 144;
}

// FUNCTION: SpinTires.exe 0x009c6a20 ?Element@Mesh288@exe_au@@QAEPAEXZ size=15
u8* Mesh288::Element() {
    return m_data + m_count * 288;
}

// FUNCTION: SpinTires.exe 0x009c6a30 ?Element@Mesh304@exe_au@@QAEPAEXZ size=15
u8* Mesh304::Element() {
    return m_data + m_count * 304;
}

// FUNCTION: SpinTires.exe 0x009c6cf0 ?Element@Mesh240@exe_au@@QAEPAEXZ size=15
u8* Mesh240::Element() {
    return m_data + m_count * 240;
}

// FUNCTION: SpinTires.exe 0x009c6d00 ?Element@Mesh1200@exe_au@@QAEPAEXZ size=15
u8* Mesh1200::Element() {
    return m_data + m_count * 1200;
}

// FUNCTION: SpinTires.exe 0x009c6d10 ?Element@Mesh1232@exe_au@@QAEPAEXZ size=15
u8* Mesh1232::Element() {
    return m_data + m_count * 1232;
}

// FUNCTION: SpinTires.exe 0x009c6d20 ?Element@Mesh1264@exe_au@@QAEPAEXZ size=15
u8* Mesh1264::Element() {
    return m_data + m_count * 1264;
}

// FUNCTION: SpinTires.exe 0x009c6d30 ?Element@Mesh1268@exe_au@@QAEPAEXZ size=15
u8* Mesh1268::Element() {
    return m_data + m_count * 1268;
}

// ---------------------------------------------------------------------------
// int slots.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x009c6ce0 ?Set@SlotRet@exe_au@@QAEPAU12@H@Z size=11
SlotRet* SlotRet::Set(s32 value) {
    m_value = value;
    return this;
}

// FUNCTION: SpinTires.exe 0x009c6a00 ?Offset@SlotIndexed@exe_au@@QBEHH@Z size=9
s32 SlotIndexed::Offset(s32 index) const {
    return m_value + index;
}

} // namespace exe_au

// ---------------------------------------------------------------------------
// Free helpers (cdecl).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x009c69e0 _FUN_009c69e0 size=13
extern "C" u8* FUN_009c69e0(u8* dst, const u8* src) {
    *dst = *src;
    return dst;
}

// FUNCTION: SpinTires.exe 0x009c69f0 _FUN_009c69f0 size=15
// RELOC: 0xa DIR32 _g_AU_caa3d4
extern "C" int FUN_009c69f0(const s8* index) {
    return g_AU_caa3d4[*index];
}

// FUNCTION: SpinTires.exe 0x009c82e0 _FUN_009c82e0 size=247
extern "C" void FUN_009c82e0(float* a, float* b, exe_au::Mat44* m1, exe_au::Mat44* m2, float* out) {
    float s = *a;
    Vec4A q;
    q.x = m1->m[12] * s;
    q.y = m1->m[13] * s;
    q.z = s * m1->m[14];
    float t = *a;
    Vec4A r;
    r.x = m2->m[12] * t;
    r.y = m2->m[13] * t;
    r.z = t * m2->m[14];
    q.x *= b[0];
    q.y *= b[1];
    q.z *= b[2];
    r.x *= b[4];
    r.y *= b[5];
    r.z *= b[6];
    float o = *out;
    m1->m[8] += q.x;
    m1->m[9] += q.y;
    m1->m[10] += q.z;
    m2->m[8] += r.x;
    m2->m[9] += r.y;
    m2->m[10] += r.z;
    *out = *a + o;
}
// BLOCKED (register/schedule, 95.9%): target `fld dword ptr [esp+0xc]; fld st(0);
// fmul dword ptr [eax+0x30]` for q.x (4 instructions) vs cl's 5-instruction
// `fld [eax+0x30]; fld [esp+0xc]; fld st(0); fmulp st(2),st; fxch` chain.
// FUNCTION: SpinTires.exe 0x009c8a00 _FUN_009c8a00 size=243
extern "C" void FUN_009c8a00(float* a, float* b, exe_au::Mat44* m1, exe_au::Mat44* m2, float* out) {
    float s = *a;
    Vec4A q;
    q.x = s * m1->m[12];
    q.y = m1->m[13] * s;
    q.z = s * m1->m[14];
    float t = *a;
    Vec4A r;
    r.x = m2->m[12] * t;
    r.y = m2->m[13] * t;
    r.z = t * m2->m[14];
    q.x *= b[0];
    q.y *= b[1];
    q.z *= b[2];
    r.x *= b[4];
    r.y *= b[5];
    r.z *= b[6];
    float o = *out;
    m1->m[8] += q.x;
    m1->m[9] += q.y;
    m1->m[10] += q.z;
    m2->m[8] += r.x;
    m2->m[9] += r.y;
    m2->m[10] += r.z;
    *out = *a + o;
}

// BLOCKED (register/schedule, 93.6%): same float op multiset; target assigns
// p3->edx / p4->ecx, cl assigns p3->ecx / p4->edx, so every [reg+disp] operand differs.
// FUNCTION: SpinTires.exe 0x009c7420 _FUN_009c7420 size=266
// RELOC: 0xda DIR32 _g_AU_c56d58
extern "C" void FUN_009c7420(float* out, const float* v, const exe_au::Mat44* a, const exe_au::Mat44* b) {
    const float* pb = b->m;
    const float* pa = a->m;
    Vec4A d;
    d.x = pa[4] - pb[4];
    d.y = pa[5] - pb[5];
    d.z = pa[6] - pb[6];
    Vec4A c;
    c.x = pa[8] * v[4];
    c.y = pa[9] * v[5];
    c.z = pa[10] * v[6];
    Vec4A e;
    const float* pb2 = b->m + 4;
    e.x = pb2[4] * v[8];
    e.y = pb2[5] * v[9];
    e.z = pb2[6] * v[10];
    d.x *= v[0];
    d.y *= v[1];
    d.z *= v[2];
    c.x += e.x;
    c.y += e.y;
    c.z += e.z;
    c.x += d.x;
    c.y += d.y;
    c.z += d.z;
    float s = c.x + g_AU_c56d58;
    s = s + c.y;
    s = s + c.z;
    float* ps = &s;
    *out = v[3] - *ps;
}

// FUNCTION: SpinTires.exe 0x009c83e0 _FUN_009c83e0 size=390
extern "C" void FUN_009c83e0(float* a, float* b, exe_au::Mat44* m1, exe_au::Mat44* m2, float* out) {
    float s = *a;
    Vec4A t;
    t.x = m1->m[12] * s;
    t.y = m1->m[13] * s;
    t.z = m1->m[14] * s;
    t.w = s * m1->m[15];
    float t2 = *a;
    Vec4A u;
    u.x = m2->m[12] * t2;
    u.y = m2->m[13] * t2;
    u.z = m2->m[14] * t2;
    u.w = t2 * m2->m[15];
    Vec4A v;
    v.x = t.w * b[0];
    v.y = t.w * b[1];
    v.z = t.w * b[2];
    Vec4A w;
    w.x = u.w * b[0];
    w.y = u.w * b[1];
    w.z = u.w * b[2];
    float* p1 = m1->m;
    p1[4] += v.x;
    p1[5] += v.y;
    p1[6] += v.z;
    m2->m[4] -= w.x;
    m2->m[5] -= w.y;
    m2->m[6] -= w.z;
    t.x = b[4] * t.x;
    t.y *= b[5];
    t.z *= b[6];
    u.x *= b[8];
    u.y *= b[9];
    u.z *= b[10];
    float o = *out;
    m1->m[8] += t.x;
    m1->m[9] += t.y;
    m1->m[10] += t.z;
    m2->m[8] += u.x;
    m2->m[9] += u.y;
    m2->m[10] += u.z;
    *out = *a + o;
}
// FUNCTION: SpinTires.exe 0x009c8570 _FUN_009c8570 size=390
extern "C" void FUN_009c8570(float* a, float* b, exe_au::Mat44* m1, exe_au::Mat44* m2, float* out) {
    float s = *a;
    Vec4A t;
    t.x = m1->m[12] * s;
    t.y = m1->m[13] * s;
    t.z = m1->m[14] * s;
    t.w = s * m1->m[15];
    float t2 = *a;
    Vec4A u;
    u.x = m2->m[12] * t2;
    u.y = m2->m[13] * t2;
    u.z = m2->m[14] * t2;
    u.w = t2 * m2->m[15];
    Vec4A v;
    v.x = t.w * b[0];
    v.y = t.w * b[1];
    v.z = t.w * b[2];
    Vec4A w;
    w.x = u.w * b[0];
    w.y = u.w * b[1];
    w.z = u.w * b[2];
    float* p1 = m1->m;
    p1[4] += v.x;
    p1[5] += v.y;
    p1[6] += v.z;
    m2->m[4] -= w.x;
    m2->m[5] -= w.y;
    m2->m[6] -= w.z;
    t.x = b[4] * t.x;
    t.y *= b[5];
    t.z *= b[6];
    u.x *= b[8];
    u.y *= b[9];
    u.z *= b[10];
    float o = *out;
    m1->m[8] += t.x;
    m1->m[9] += t.y;
    m1->m[10] += t.z;
    m2->m[8] += u.x;
    m2->m[9] += u.y;
    m2->m[10] += u.z;
    *out = *a + o;
}
// BLOCKED (register/schedule, 99.92%, 390B): target `fld dword ptr [esp+0x10];
// fmul dword ptr [edx+0x10]` (t.x * b[4]) vs cl's `fld dword ptr [edx+0x10];
// fmul dword ptr [esp+0x10]`; the other five multiplies and all six m1/m2
// add/sub pairs agree exactly. Source operand swaps are canonicalised by cl;
// forcing the opposite load order via `float* pt = &t.x; *pt *= b[4];` flips
// this pair but perturbs five commutative FADDs elsewhere (best 99.8%, 2 diffs).
// FUNCTION: SpinTires.exe 0x009c7fc0 _FUN_009c7fc0 size=390
extern "C" void FUN_009c7fc0(float* a, float* b, exe_au::Mat44* m1, exe_au::Mat44* m2, float* out) {
    float s = *a;
    Vec4A t;
    t.x = m1->m[12] * s;
    t.y = m1->m[13] * s;
    t.z = m1->m[14] * s;
    t.w = s * m1->m[15];
    float t2 = *a;
    Vec4A u;
    u.x = m2->m[12] * t2;
    u.y = m2->m[13] * t2;
    u.z = m2->m[14] * t2;
    u.w = t2 * m2->m[15];
    Vec4A v;
    v.x = t.w * b[0];
    v.y = t.w * b[1];
    v.z = t.w * b[2];
    Vec4A w;
    w.x = u.w * b[0];
    w.y = u.w * b[1];
    w.z = u.w * b[2];
    float* p1 = m1->m;
    p1[4] += v.x;
    p1[5] += v.y;
    p1[6] += v.z;
    m2->m[4] -= w.x;
    m2->m[5] -= w.y;
    m2->m[6] -= w.z;
    t.x = b[4] * t.x;
    t.y *= b[5];
    t.z *= b[6];
    u.x *= b[8];
    u.y *= b[9];
    u.z *= b[10];
    float o = *out;
    m1->m[8] += t.x;
    m1->m[9] += t.y;
    m1->m[10] += t.z;
    m2->m[8] += u.x;
    m2->m[9] += u.y;
    m2->m[10] += u.z;
    *out = *a + o;
}

// Residue: target `fld st, dword ptr [ecx+0x20]` vs base `fld st, dword ptr [eax+0x10]` (register/schedule).
// FUNCTION: SpinTires.exe 0x009c7950 _FUN_009c7950 size=167
// RELOC: 0x77 DIR32 _g_AU_c56d58
// BLOCKED (register/schedule wall, 49.5%): the frame prologue
// (`and esp,-16; sub esp,0x30`, reproduced by the 16-byte-aligned locals) and
// the whole instruction multiset agree, but two scheduling choices differ:
//   - second product group: target `flds [ecx+0x20]; fmuls [eax+0x10]`,
//     ours `flds [eax+0x10]; fmuls [ecx+0x20]` (operand order ignored by cl),
//   - target loads `flds [eax+0x1c]` (v[7]) only after the accumulation chain;
//     cl hoists it before the chain.
// Neither is source-controllable across the variants tried (operand swaps,
// named partial sums, += spelling, void vs pointer return).
extern "C" float* FUN_009c7950(float* out, const float* v, const float* m1, const float* m2) {
    Vec4A a;
    Vec4A b;
    float s;
    a.x = m1[8] * v[0];
    a.y = m1[9] * v[1];
    a.z = m1[10] * v[2];
    const float* pm2 = m2 + 4;
    b.x = pm2[4] * v[4];
    b.y = pm2[5] * v[5];
    b.z = pm2[6] * v[6];
    a.x = b.x + a.x;
    a.y = b.y + a.y;
    a.z = b.z + a.z;
    s = a.x + g_AU_c56d58;
    s = s + a.y;
    s = s + a.z;
    float* ps = &s;
    *out = v[7] - *ps;
    return out;
}

// ---------------------------------------------------------------------------
// Contact-impulse solver body at 0x009cbbb0.
//
// The first parameter is the LTCG stack-passed `this` (unused here); the
// remaining four are the contact point, the two rigid bodies and the 3-float
// impulse accumulator. Callee is the CRT's _CIsqrt (x87 ST(0) -> ST(0)).
// ---------------------------------------------------------------------------

// BLOCKED (register/schedule wall, 96.8%, 867B): the full math, aligned frame
// (`and esp,-16; sub esp,0x34`), argument-to-register assignment and x87
// spill-slot layout match. First differing instruction at 0x009cbbf2: target
// `flds [ebx+0x24]; fmuls [esi+0x14]` (angular velocity of body B loaded first)
// vs base `flds [esi+0x14]; fmuls [ebx+0x24]`; the same commutative-FMUL load
// ordering recurs at 0x009cbc03, 0x009cbc6c, 0x009cbcc1, 0x009cbd05 plus
// 20 B of extra `fstp/fld` roundtrips around the _CIsqrt ratio/result.
// FUNCTION: SpinTires.exe 0x009cbbb0 _FUN_009cbbb0 size=867
// RELOC: 0x191 REL32 __CIsqrt
extern "C" void __cdecl FUN_009cbbb0(void*, const exe_au::SolverContact* c,
                                     exe_au::SolverBody* a, exe_au::SolverBody* b,
                                     float* out) {
    struct __declspec(align(16)) Scratch { float f[20]; } t;

    // First contact axis: angular-velocity dot products for both bodies.
    t.f[4] = a->m_ang[0] * c->m_a[0];
    t.f[5] = a->m_ang[1] * c->m_a[1];
    t.f[6] = a->m_ang[2] * c->m_a[2];
    t.f[8] = c->m_b[0] * b->m_ang[0];
    t.f[9] = c->m_b[1] * b->m_ang[1];
    t.f[10] = c->m_b[2] * b->m_ang[2];
    t.f[4] += t.f[8];
    t.f[5] += t.f[9];
    t.f[6] += t.f[10];
    t.f[1] = t.f[4] + 0.0f;
    t.f[1] += t.f[5];
    t.f[1] += t.f[6];
    t.f[0] = c->m_b[3] - t.f[1];

    // Second contact axis.
    t.f[4] = c->m_c[0] * a->m_ang[0];
    t.f[5] = c->m_c[1] * a->m_ang[1];
    t.f[6] = a->m_ang[2] * c->m_c[2];
    t.f[8] = c->m_d[0] * b->m_ang[0];
    t.f[9] = c->m_d[1] * b->m_ang[1];
    t.f[10] = c->m_d[2] * b->m_ang[2];
    t.f[4] += t.f[8];
    t.f[5] += t.f[9];
    t.f[6] += t.f[10];
    t.f[1] = t.f[4] + 0.0f;
    t.f[1] += t.f[5];
    t.f[2] = t.f[1] + t.f[6];
    t.f[1] = c->m_limit;
    t.f[3] = t.f[1] * t.f[1];
    t.f[0] = t.f[0] * c->m_a[3];
    t.f[2] = c->m_d[3] - t.f[2];
    t.f[1] = t.f[2] * c->m_c[3];

    t.f[2] = t.f[0] * t.f[0] + t.f[1] * t.f[1];
    if (t.f[2] > t.f[3]) {
        t.f[3] = (float)sqrt((double)(t.f[3] / t.f[2]));
        t.f[0] *= t.f[3];
        t.f[1] *= t.f[3];
        out[2] = t.f[3];
    } else {
        out[2] = 1.0f;
    }

    t.f[4] = a->m_basis[0] * t.f[0];
    t.f[5] = a->m_basis[1] * t.f[0];
    t.f[6] = a->m_basis[2] * t.f[0];
    t.f[8] = b->m_basis[0] * t.f[0];
    t.f[9] = b->m_basis[1] * t.f[0];
    t.f[10] = b->m_basis[2] * t.f[0];
    t.f[4] *= c->m_a[0];
    t.f[5] *= c->m_a[1];
    t.f[6] *= c->m_a[2];
    t.f[8] *= c->m_b[0];
    t.f[9] *= c->m_b[1];
    t.f[10] *= c->m_b[2];
    t.f[3] = out[0];
    a->m_ang[0] += t.f[4];
    a->m_ang[1] += t.f[5];
    a->m_ang[2] = t.f[6] + a->m_ang[2];
    b->m_ang[0] += t.f[8];
    b->m_ang[1] += t.f[9];
    b->m_ang[2] = t.f[10] + b->m_ang[2];
    out[0] = t.f[3] + t.f[0];

    t.f[8] = a->m_basis[0] * t.f[1];
    t.f[9] = a->m_basis[1] * t.f[1];
    t.f[10] = a->m_basis[2] * t.f[1];
    t.f[4] = b->m_basis[0] * t.f[1];
    t.f[5] = b->m_basis[1] * t.f[1];
    t.f[6] = b->m_basis[2] * t.f[1];
    t.f[8] *= c->m_c[0];
    t.f[9] *= c->m_c[1];
    t.f[10] *= c->m_c[2];
    t.f[4] *= c->m_b[0];
    t.f[5] *= c->m_b[1];
    t.f[6] *= c->m_b[2];
    t.f[3] = out[1];
    a->m_ang[0] += t.f[8];
    a->m_ang[1] = t.f[9] + a->m_ang[1];
    a->m_ang[2] += t.f[10];
    b->m_ang[0] += t.f[4];
    b->m_ang[1] = t.f[5] + b->m_ang[1];
    b->m_ang[2] += t.f[6];
    out[1] = t.f[3] + t.f[1];
}

// ---------------------------------------------------------------------------
// Two-axis contact-impulse solver body at 0x009cb660 (sibling of 0x009cbbb0).
// Same LTCG stack-passed `this` + contact + two bodies + 3-float accumulator.
// ---------------------------------------------------------------------------

// BLOCKED (register/schedule wall, 88.5%, 1356B): all contact/body field
// referents, 16-byte-aligned frame (`and esp,-16; sub esp,0x54`), branch test
// (`test ah,0x5; jp`) and x87 scratch-slot layout agree. First differing
// instruction at 0x009cb66a: target `mov ebx,[ebp+0x10]` (plus body) vs base
// `mov ebx,[ebp+0x14]`; target also hoists `flds [ebx+0x10]` above the
// esi/edi loads, and its six velocity-delta subtractions store straight into
// [esp+0x30..0x38] while single-TU cl spills each through an extra local at
// [esp+0xc] (`fstp [esp+0xc]; fld [esp+0xc]; fst [esp+0x30]`).
// FUNCTION: SpinTires.exe 0x009cb660 _FUN_009cb660 size=1356
// RELOC: 0x26b REL32 __CIsqrt
extern "C" void __cdecl FUN_009cb660(void*, const exe_au::SolverContactLong* c,
                                     exe_au::SolverBody* plus,
                                     exe_au::SolverBody* minus,
                                     float* out) {
    struct __declspec(align(16)) Scratch { float f[20]; } t;

    // Constraint 0: relative linear velocity projected through m_00, plus
    // angular-velocity terms with m_10 / m_20.
    t.f[8] = plus->m_vel[0] - minus->m_vel[0];
    t.f[9] = plus->m_vel[1] - minus->m_vel[1];
    t.f[10] = plus->m_vel[2] - minus->m_vel[2];
    t.f[4] = plus->m_ang[0] * c->m_10[0];
    t.f[5] = plus->m_ang[1] * c->m_10[1];
    t.f[6] = plus->m_ang[2] * c->m_10[2];
    t.f[12] = minus->m_ang[0] * c->m_20[0];
    t.f[13] = minus->m_ang[1] * c->m_20[1];
    t.f[14] = minus->m_ang[2] * c->m_20[2];
    t.f[8] *= c->m_00[0];
    t.f[9] *= c->m_00[1];
    t.f[10] *= c->m_00[2];
    t.f[4] = t.f[12] + t.f[4];
    t.f[5] = t.f[13] + t.f[5];
    t.f[6] = t.f[14] + t.f[6];
    t.f[4] = t.f[8] + t.f[4];
    t.f[5] = t.f[9] + t.f[5];
    t.f[6] = t.f[10] + t.f[6];
    t.f[1] = t.f[4] + 0.0f;
    t.f[1] += t.f[5];
    t.f[1] += t.f[6];
    t.f[16] = c->m_00[3] - t.f[1];

    // Constraint 1: relative angular velocity projected through m_40 / m_50
    // and m_10 / m_30.
    t.f[8] = plus->m_vel[0] - minus->m_vel[0];
    t.f[9] = plus->m_vel[1] - minus->m_vel[1];
    t.f[10] = plus->m_vel[2] - minus->m_vel[2];
    t.f[4] = plus->m_ang[0] * c->m_40[0];
    t.f[5] = plus->m_ang[1] * c->m_40[1];
    t.f[6] = plus->m_ang[2] * c->m_40[2];
    t.f[12] = minus->m_ang[0] * c->m_50[0];
    t.f[13] = minus->m_ang[1] * c->m_50[1];
    t.f[14] = minus->m_ang[2] * c->m_50[2];
    t.f[8] *= c->m_30[0];
    t.f[9] *= c->m_30[1];
    t.f[10] *= c->m_30[2];
    t.f[4] = t.f[12] + t.f[4];
    t.f[5] = t.f[13] + t.f[5];
    t.f[6] = t.f[14] + t.f[6];
    t.f[4] = t.f[8] + t.f[4];
    t.f[5] = t.f[9] + t.f[5];
    t.f[6] = t.f[10] + t.f[6];
    t.f[1] = 0.0f + t.f[4];
    t.f[1] += t.f[5];
    t.f[1] += t.f[6];
    t.f[17] = c->m_30[3] - t.f[1];

    t.f[1] = c->m_64;
    t.f[3] = t.f[1] * t.f[1];
    t.f[0] = c->m_20[3] * t.f[16] + c->m_60 * t.f[17];
    t.f[1] = c->m_50[3] * t.f[16] + c->m_60 * t.f[17];
    t.f[2] = t.f[0] * t.f[0] + t.f[1] * t.f[1];
    if (t.f[2] > t.f[3]) {
        t.f[3] = (float)sqrt((double)(t.f[3] / t.f[2]));
        t.f[0] *= t.f[3];
        t.f[1] *= t.f[3];
        out[2] = t.f[3];
    } else {
        out[2] = 1.0f;
    }

    // First impulse (k0 = t.f[0]).
    t.f[4] = plus->m_basis[0] * t.f[0];
    t.f[5] = plus->m_basis[1] * t.f[0];
    t.f[6] = plus->m_basis[2] * t.f[0];
    t.f[7] = plus->m_basisW * t.f[0];
    t.f[8] = minus->m_basis[0] * t.f[0];
    t.f[9] = minus->m_basis[1] * t.f[0];
    t.f[10] = minus->m_basis[2] * t.f[0];
    t.f[11] = minus->m_basisW * t.f[0];
    t.f[12] = c->m_00[0] * t.f[7];
    t.f[13] = c->m_00[1] * t.f[7];
    t.f[14] = c->m_00[2] * t.f[7];
    t.f[16] = c->m_00[0] * t.f[11];
    t.f[17] = c->m_00[1] * t.f[11];
    t.f[18] = c->m_00[2] * t.f[11];
    plus->m_vel[0] += t.f[12];
    plus->m_vel[1] += t.f[13];
    plus->m_vel[2] += t.f[14];
    minus->m_vel[0] -= t.f[16];
    minus->m_vel[1] -= t.f[17];
    minus->m_vel[2] -= t.f[18];
    t.f[4] *= c->m_10[0];
    t.f[5] *= c->m_10[1];
    t.f[6] *= c->m_10[2];
    t.f[8] *= c->m_20[0];
    t.f[9] *= c->m_20[1];
    t.f[10] *= c->m_20[2];
    plus->m_ang[0] += t.f[4];
    plus->m_ang[1] += t.f[5];
    plus->m_ang[2] += t.f[6];
    minus->m_ang[0] += t.f[8];
    minus->m_ang[1] += t.f[9];
    minus->m_ang[2] += t.f[10];
    out[0] += t.f[0];

    // Second impulse (k1 = t.f[1]).
    t.f[8] = plus->m_basis[0] * t.f[1];
    t.f[9] = plus->m_basis[1] * t.f[1];
    t.f[10] = plus->m_basis[2] * t.f[1];
    t.f[11] = plus->m_basisW * t.f[1];
    t.f[4] = minus->m_basis[0] * t.f[1];
    t.f[5] = minus->m_basis[1] * t.f[1];
    t.f[6] = minus->m_basis[2] * t.f[1];
    t.f[7] = minus->m_basisW * t.f[1];
    t.f[16] = c->m_30[0] * t.f[11];
    t.f[17] = c->m_30[1] * t.f[11];
    t.f[18] = c->m_30[2] * t.f[11];
    t.f[12] = c->m_30[0] * t.f[7];
    t.f[13] = c->m_30[1] * t.f[7];
    t.f[14] = c->m_30[2] * t.f[7];
    plus->m_vel[0] += t.f[16];
    plus->m_vel[1] += t.f[17];
    plus->m_vel[2] += t.f[18];
    minus->m_vel[0] -= t.f[12];
    minus->m_vel[1] -= t.f[13];
    minus->m_vel[2] -= t.f[14];
    t.f[8] *= c->m_40[0];
    t.f[9] *= c->m_40[1];
    t.f[10] *= c->m_40[2];
    t.f[4] *= c->m_50[0];
    t.f[5] *= c->m_50[1];
    t.f[6] *= c->m_50[2];
    plus->m_ang[0] += t.f[8];
    plus->m_ang[1] += t.f[9];
    plus->m_ang[2] += t.f[10];
    minus->m_ang[0] += t.f[4];
    minus->m_ang[1] += t.f[5];
    minus->m_ang[2] += t.f[6];
    out[1] += t.f[1];
}

// ---------------------------------------------------------------------------
// Aligned-frame straight-line x87 projection helpers (0x009c7a00 family).
// ---------------------------------------------------------------------------

// BLOCKED (register/schedule wall, 61.9%, 299B): prologue/frame, stack-slot
// layout, subtraction and accumulation chain all match byte for byte. First
// differing instruction at 0x009c7a0f: target `flds (%eax); fmuls 0x10(%ecx)`
// vs base `flds 0x10(%ecx); fmuls (%eax)`; the same LTCG commutative-FMUL
// load-order flip recurs at 0x009c7a1b, 0x009c7a25, 0x009c7a39, 0x009c7a43,
// 0x009c7a4d, 0x009c7a57, 0x009c7a75 and 0x009c7a7f (single-TU cl prefers
// [eax] as flds; LTCG emitted source order).
// FUNCTION: SpinTires.exe 0x009c7a00 _FUN_009c7a00 size=299
// RELOC: 0xfb DIR32 _g_AU_c56d58
extern "C" void __cdecl FUN_009c7a00(float* out, const float* v,
                                      const exe_au::Rot60* a,
                                      const exe_au::Rot60* b) {
    struct __declspec(align(16)) Scratch { float f[19]; } t;
    float sum;

    const float* pa1 = a->m_row1;
    const float* pb0 = b->m_row0;
    const float* pb1 = b->m_row1;
    const float* pv = v;

    t.f[4] = pv[0] * a->m_row0[0];
    t.f[5] = a->m_row0[1] * v[1];
    t.f[6] = a->m_row0[2] * v[2];
    t.f[8] = v[4] * b->m_row0[0];
    t.f[9] = pb0[1] * v[5];
    t.f[10] = pb0[2] * v[6];
    t.f[0] = pa1[0] * v[8];
    t.f[1] = pa1[1] * v[9];
    t.f[2] = pa1[2] * v[10];
    t.f[12] = v[12] * b->m_row1[0];
    t.f[13] = pb1[1] * v[13];
    t.f[14] = pb1[2] * v[14];
    t.f[16] = t.f[4] - t.f[8];
    t.f[17] = t.f[5] - t.f[9];
    t.f[18] = t.f[6] - t.f[10];
    t.f[0] = t.f[12] + t.f[0];
    t.f[1] = t.f[13] + t.f[1];
    t.f[2] = t.f[14] + t.f[2];
    t.f[0] = t.f[16] + t.f[0];
    t.f[1] = t.f[17] + t.f[1];
    t.f[2] = t.f[18] + t.f[2];
    sum = t.f[0] + g_AU_c56d58;
    sum = sum + t.f[1];
    sum = sum + t.f[2];
    float* ps = &sum;
    *out = v[3] - *ps;
}

// BLOCKED (register/schedule wall, 98.6%, 284B): every instruction, register,
// aligned frame (`and esp,-16; sub esp,0x30`) and scratch slot agrees except
// two commutative load orders. `float* p1 = m1->m;` pointer aliases fix the
// `m1->m[10]` FADD; first differing instruction at 0x009c8b32: target
// `flds (%edx); fmuls 0x30(%ecx)` vs base `flds 0x30(%ecx); fmuls (%edx)`,
// plus `flds [esp+0x18]; fadds [eax+0x28]` vs `flds [eax+0x28]; fadds [esp+0x18]`.
// FUNCTION: SpinTires.exe 0x009c8b00 _FUN_009c8b00 size=284
extern "C" void __cdecl FUN_009c8b00(const float* v, const float* v2,
                                      const float* v3, exe_au::Mat44* m1,
                                      exe_au::Mat44* m2) {
    struct __declspec(align(16)) Scratch { float f[8]; } t;
    float s;

    t.f[0] = m1->m[12] * v2[0];
    t.f[1] = m1->m[13] * v2[1];
    t.f[2] = m1->m[14] * v2[2];
    t.f[4] = v3[0] * m2->m[12];
    t.f[5] = m2->m[13] * v3[1];
    t.f[6] = m2->m[14] * v3[2];
    float* p1 = m1->m;
    float* p10 = &p1[10];
    p1[8] += t.f[0];
    p1[9] += t.f[1];
    *p10 = t.f[2] + p10[0];
    m2->m[8] -= t.f[4];
    m2->m[9] -= t.f[5];
    m2->m[10] -= t.f[6];
    s = m1->m[15];
    t.f[4] = v[0] * s;
    t.f[5] = v[1] * s;
    t.f[6] = v[2] * s;
    s = m2->m[15];
    t.f[0] = v[0] * s;
    t.f[1] = v[1] * s;
    t.f[2] = v[2] * s;
    p1[4] += t.f[4];
    p1[5] += t.f[5];
    p1[6] += t.f[6];
    m2->m[4] -= t.f[0];
    m2->m[5] -= t.f[1];
    m2->m[6] -= t.f[2];
}

// BLOCKED (register/schedule wall, 0x009c9e50, 379B): aligned 0x30 frame,
// scratch-slot layout and full 6-product math agree. First differing
// instruction at 0x009c9f5f: target `flds 0x1c(%eax)` (v[7]) appears only
// after the `faddl g_AU_c56d58` accumulation chain (at 0x009c9ee7), while
// single-TU cl hoists it ahead of the chain (3-byte shift, 0x78 vs 0x75 for
// the g_AU_c56d58 RELOC); commutative FMUL load orders also flip at
// 0x009c9e5f, 0x009c9e7f, 0x009c9e89, 0x009c9e93. Same LTCG x87 scheduling
// wall as _FUN_009c7950.

// ---------------------------------------------------------------------------
// Documented walls in the remaining unclaimed 0x009c0000..0x009dffff .text
// functions. All are generated Havok x87 constraint-solver bodies; no source
// is annotated for them because single-TU MSVC 9.0 SP1 cannot emit their
// LTCG backend idioms (PROJECT.md §5.8, §9; docs/walls.md §4, §6).
//
// FP/frame/EH convention wall (unwallable `FUCOMI` + `FCMOV*` x87 selects):
//   0x009de660  45,390B (real 45,395B, functions.tsv 5B short):
//     first `fucomi %st(1),%st` at 0x009def5f, `fcmovb %st(1),%st` at
//     0x009def61; 9 such pairs in total (18 instructions). Also three
//     embedded switch jump tables (first `jmpl *0x9e97b4(,%eax,4)` at
//     0x009de6ba) and `__alloca_probe` (0x19a4) at 0x009de66b, 31 calls.
//   0x009d47c0  40,438B:
//     first `fucomi %st(1),%st` at 0x009d4ba0, `fcmovb %st(1),%st` at
//     0x009d4ba2; 9 pairs in total; `__alloca_probe` (0x1884) at
//     0x009d47cb, 37 calls.
//   0x009d2070  10,051B: `fucomi` at 0x009d4398, `fcmovb` at 0x009d439a.
//   0x009d0430   7,225B: `fucomi` at 0x009d1c97, `fcmovb` at 0x009d1c99.
//   0x009ca7a0   2,014B: `fucomi` at 0x009cacc9, `fcmovb` at 0x009caccb.
//   0x009c96c0, 0x009ca260, 0x009c9fd0, 0x009c6370, 0x009c6270: 2-4
//     `fucomi`/`fcmov*` instructions each.
//
// Register/schedule wall (LTCG x87 spill/commutative-FMUL load order):
//   0x009ccfe0  5,249B (straight-line 12-param projection, 226 FMULs);
//     0x009ce8f0 3,688B (switch + jump table at 0x009cf758);
//     0x009caf80 1,757B, 0x009cfed0 1,362B, 0x009cf770 1,055B (_CIsqrt);
//     0x009cc6e0 1,303B, 0x009c9990 1,215B, 0x009c8c20 1,050B,
//     0x009c9040 1,033B, 0x009ccc10 975B, 0x009c70d0 848B,
//     0x009c6d80 840B, 0x009cc390 834B, 0x009cfbb0 792B,
//     0x009c8700 755B, 0x009cbf20 688B, 0x009c6a40 669B,
//     0x009ca510 655B, 0x009c7d30 645B, 0x009c9450 621B,
//     0x009c6680 611B (__thiscall, 12-float x87 stack transform),
//     0x009c7740 522B, 0x009c7530 514B, 0x009c6470 514B,
//     0x009c7b30 505B, 0x009cc1d0 446B, 0x009c8150 391B.
//   Representative first differing instructions (verified by compiling
//   faithful clean C++ transcriptions):
//     0x009c7a00 (61.9%, 299B): `flds (%eax); fmuls 0x10(%ecx)` vs base
//       `flds 0x10(%ecx); fmuls (%eax)` (LTCG source-order FMUL vs single-TU
//       `flds [eax]` preference; recurs at 8 further products).
//     0x009c8b00 (98.4%, 284B): `flds (%edx); fmuls 0x30(%ecx)` vs base
//       `flds 0x30(%ecx); fmuls (%edx)` (single instruction pair).
//     0x009c9e50 (379B): `flds 0x1c(%eax)` (v[7]) hoisted before the
//       `faddl g_AU_c56d58` chain by single-TU cl; target loads it at
//       0x009c9ee7 after the chain (3-byte RELOC shift, 0x78 vs 0x75).
//     0x009c6d80 (840B): aligned frame `and esp,-16; sub esp,0x6c; push esi`
//       plus LTCG materialisation of all 27 x87 spill slots; single-TU cl
//       collapses 20+ `fstp/fld` roundtrips.
// ---------------------------------------------------------------------------
