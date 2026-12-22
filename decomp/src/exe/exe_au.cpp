#include "exe/exe_au.h"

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

// Residue: target `fld st, dword ptr [ecx+0x20]` vs base `fld st, dword ptr [eax+0x10]` (register/schedule).
// FUNCTION: SpinTires.exe 0x009c7950 _FUN_009c7950 size=167
// RELOC: 0x75 DIR32 _g_AU_c56d58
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
    b.x = m2[8] * v[4];
    b.y = m2[9] * v[5];
    b.z = m2[10] * v[6];
    a.x = b.x + a.x;
    a.y = b.y + a.y;
    a.z = b.z + a.z;
    s = a.x + g_AU_c56d58;
    s = s + a.y;
    s = s + a.z;
    *out = v[7] - s;
    return out;
}
