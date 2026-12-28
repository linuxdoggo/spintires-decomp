#include "exe/exe_p.h"

#include <math.h>

// ---------------------------------------------------------------------------
// Referenced globals (SpinTires.exe base 0x00400000; addresses pinned by the
// // RELOC: annotations below).
// ---------------------------------------------------------------------------
extern "C" s32 g_EP_00BF4BFC;   // SpinTires.exe 0x00bf4bfc (.rdata)
extern "C" s32 g_EP_00BF4C08;   // SpinTires.exe 0x00bf4c08 (.rdata)
extern "C" s32 g_EP_00BF4A60;   // SpinTires.exe 0x00bf4a60 (.rdata)
extern "C" double g_EP_00C56D58; // SpinTires.exe 0x00c56d58 (.rdata)
extern "C" float g_EP_00C56D88;  // SpinTires.exe 0x00c56d88 (.rdata)
extern "C" double g_EP_00BF4BD8; // SpinTires.exe 0x00bf4bd8 (.rdata)
extern "C" float g_EP_00BED080;  // SpinTires.exe 0x00bed080 (.rdata)
extern "C" float g_EP_00BED084;  // SpinTires.exe 0x00bed084 (.rdata)
extern "C" float g_EP_00BED088;  // SpinTires.exe 0x00bed088 (.rdata)
extern "C" float g_EP_00BED08C;  // SpinTires.exe 0x00bed08c (.rdata)
extern "C" float g_EP_00BED150;  // SpinTires.exe 0x00bed150 (.rdata)
extern "C" float g_EP_00BECFA0;  // SpinTires.exe 0x00becfa0 (.rdata)
extern "C" float g_EP_00C14F40;  // SpinTires.exe 0x00c14f40 (.rdata)
extern "C" u32 g_EP_00BECE58;    // SpinTires.exe 0x00bece58 (.rdata)
extern "C" u32 g_EP_00C9D034;    // SpinTires.exe 0x00c9d034 (allocator view)
extern "C" u32 g_EP_00CBA834;    // SpinTires.exe 0x00cba834 (TLS index)

namespace exe_p {

// FUNCTION: SpinTires.exe 0x005f52f0 ?Reset@Zero4A@exe_p@@QAEXXZ size=8
void Zero4A::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x005f5cc0 ?Reset@Zero4B@exe_p@@QAEXXZ size=8
void Zero4B::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x005f5d80 ?Reset@Zero4C@exe_p@@QAEXXZ size=8
void Zero4C::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x005f4490 ??0CtorZero@exe_p@@QAE@XZ size=9
CtorZero::CtorZero() {
    m_p0 = 0;
}

// FUNCTION: SpinTires.exe 0x005f44d0 ??0CtorVtbl@exe_p@@QAE@XZ size=9
// RELOC: 0x4 DIR32 _g_EP_00BF4BFC
CtorVtbl::CtorVtbl() {
    m_p0 = (s32)&g_EP_00BF4BFC;
}

// FUNCTION: SpinTires.exe 0x005f4980 ?GetFlags@Mask30A@exe_p@@QBEHXZ size=9
int Mask30A::GetFlags() const {
    return m_flags & 0x3fffffffu;
}

// FUNCTION: SpinTires.exe 0x005f5110 ?GetFlags@Mask30B@exe_p@@QBEHXZ size=9
int Mask30B::GetFlags() const {
    return m_flags & 0x3fffffffu;
}

// FUNCTION: SpinTires.exe 0x005f5360 ?GetFlags@Mask30C@exe_p@@QBEHXZ size=9
int Mask30C::GetFlags() const {
    return m_flags & 0x3fffffffu;
}

// FUNCTION: SpinTires.exe 0x005f52a0 ?IsNull@Null18@exe_p@@QAEHXZ size=9
int Null18::IsNull() {
    return m_ptr == 0;
}

// FUNCTION: SpinTires.exe 0x005f6ac0 ?Clear@Clear2@exe_p@@QAEXXZ size=9
void Clear2::Clear() {
    m_10 = 0;
    m_04 = 0;
}

// FUNCTION: SpinTires.exe 0x005f4900 ?Set@Set20@exe_p@@QAEXH@Z size=10
void Set20::Set(int v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x005f4aa0 ?Set@Set28@exe_p@@QAEXH@Z size=10
void Set28::Set(int v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x005f5320 ?Sub@Sub4A@exe_p@@QAEXH@Z size=10
void Sub4A::Sub(int v) {
    m_value -= v;
}

// FUNCTION: SpinTires.exe 0x005f5cd0 ?Sub@Sub4B@exe_p@@QAEXH@Z size=10
void Sub4B::Sub(int v) {
    m_value -= v;
}

// FUNCTION: SpinTires.exe 0x005f4a80 ?GetLast@Last4@exe_p@@QAEPAHXZ size=10
s32* Last4::GetLast() {
    return m_data + m_count - 1;
}

// FUNCTION: SpinTires.exe 0x005f4190 ?Set@IntToFloat@exe_p@@QAEXPBH@Z size=11
void IntToFloat::Set(const s32* src) {
    m_value = (float)*src;
}

// FUNCTION: SpinTires.exe 0x005f48d0 ?Get@Arr24@exe_p@@QAEHH@Z size=11
int Arr24::Get(int index) {
    return m_items[index];
}

// FUNCTION: SpinTires.exe 0x005f4920 ??0CtorIntA@exe_p@@QAE@H@Z size=11
CtorIntA::CtorIntA(int v) {
    m_p0 = v;
}

// FUNCTION: SpinTires.exe 0x005f4950 ??0CtorIntB@exe_p@@QAE@H@Z size=11
CtorIntB::CtorIntB(int v) {
    m_p0 = v;
}

// FUNCTION: SpinTires.exe 0x005f4a70 ?Get@Ptr4A@exe_p@@QAEPAHH@Z size=12
s32* Ptr4A::Get(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005f4b00 ?Get@Ptr64@exe_p@@QAEPAUElem64@2@H@Z size=12
Elem64* Ptr64::Get(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005f4960 ?Get@Ptr48A@exe_p@@QAEPAUElem48@2@H@Z size=15
Elem48* Ptr48A::Get(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005f5ee0 ?Get@Ptr48B@exe_p@@QAEPAUElem48@2@HH@Z size=15
Elem48* Ptr48B::Get(int index, int unused) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005f7720 ?Get@Ptr48C@exe_p@@QAEPAUElem48@2@H@Z size=15
Elem48* Ptr48C::Get(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005e1210 ??0TriZeroA@exe_p@@QAE@XZ size=13
TriZeroA::TriZeroA() : m_a(0), m_b(0), m_c(0) {}

// FUNCTION: SpinTires.exe 0x005e1220 ??0TriZeroB@exe_p@@QAE@XZ size=13
TriZeroB::TriZeroB() : m_a(0), m_b(0), m_c(0) {}

// FUNCTION: SpinTires.exe 0x005ef7c0 ??0Broadcast2@exe_p@@QAE@H@Z size=14
Broadcast2::Broadcast2(int v) : m_a(v), m_b(v) {}

// FUNCTION: SpinTires.exe 0x005f48e0 ?Set@Arr24Set@exe_p@@QAEXHH@Z size=15
void Arr24Set::Set(int index, int value) {
    m_items[index] = value;
}

// FUNCTION: SpinTires.exe 0x005f6050 ?Pop@Pop4@exe_p@@QAEPAHXZ size=16
s32* Pop4::Pop() {
    int n = m_count;
    m_count = n - 1;
    return &m_data[n - 1];
}

// FUNCTION: SpinTires.exe 0x005f5840 ?Get@FloatArr@exe_p@@QAEPAMPAMH@Z size=16
float* FloatArr::Get(float* out, int index) {
    *out = m_items[index];
    return out;
}

// FUNCTION: SpinTires.exe 0x005f4160 ?And@AndStore@exe_p@@QAEXPAH0@Z size=17
void AndStore::And(s32* a, s32* b) {
    m_value = *a & *b;
}

// FUNCTION: SpinTires.exe 0x005f4780 ?Set4@Quad4@exe_p@@QAEXXZ size=17
void Quad4::Set4() {
    m_a = 4;
    m_b = 4;
    m_c = 4;
    m_d = 4;
}

// FUNCTION: SpinTires.exe 0x005f4e20 ?Probe@NeqBool@exe_p@@QAEPA_NPA_N@Z size=17
bool* NeqBool::Probe(bool* out) {
    *out = m_c != m_a;
    return out;
}

// FUNCTION: SpinTires.exe 0x005e11f0 ?IsWordEmpty@Counted@exe_p@@QAEHXZ size=18
int Counted::IsWordEmpty() {
    return (m_block->m_items[m_count] & 0xfffffffc) == 0;
}

// FUNCTION: SpinTires.exe 0x005ef7d0 ?Next@Lcg@exe_p@@QAEXXZ size=18
void Lcg::Next() {
    m_seed = m_seed * 0x19660d + 0x3c6ef35f;
}

// FUNCTION: SpinTires.exe 0x005f4140 ??0CtorIF@exe_p@@QAE@HM@Z size=18
CtorIF::CtorIF(int i, float f) {
    m_i = i;
    m_f = f;
}

// FUNCTION: SpinTires.exe 0x005f5ad0 ??0CtorVf@exe_p@@QAE@PBM@Z size=20
// RELOC: 0x8 DIR32 _g_EP_00BF4C08
CtorVf::CtorVf(const float* src) {
    m_vtbl = (s32)&g_EP_00BF4C08;
    m_f = *src;
}

// FUNCTION: SpinTires.exe 0x005f45f0 ??0RangeInitA@exe_p@@QAE@XZ size=23
RangeInitA::RangeInitA() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005f47d0 ??0RangeInitB@exe_p@@QAE@XZ size=23
RangeInitB::RangeInitB() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005f4a40 ??0RangeInitC@exe_p@@QAE@XZ size=23
RangeInitC::RangeInitC() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005f4ad0 ??0RangeInitD@exe_p@@QAE@XZ size=23
RangeInitD::RangeInitD() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005f5b00 ??0RangeInitE@exe_p@@QAE@XZ size=23
RangeInitE::RangeInitE() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005f5b40 ??0RangeInitF@exe_p@@QAE@XZ size=23
RangeInitF::RangeInitF() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005e3890 ??0SsoA@exe_p@@QAE@H@Z size=24
SsoA::SsoA(int len) {
    m_data = m_buf;
    m_len = len;
    m_cap = 0x80000020;
}

// FUNCTION: SpinTires.exe 0x005e38e0 ??0SsoB@exe_p@@QAE@H@Z size=24
SsoB::SsoB(int len) {
    m_data = m_buf;
    m_len = len;
    m_cap = 0x80000020;
}

// FUNCTION: SpinTires.exe 0x005f5dd0 ?RemoveAt@VecRemove@exe_p@@QAEXH@Z size=25
void VecRemove::RemoveAt(int index) {
    m_count--;
    if (m_count != index) {
        m_data[index] = m_data[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x005e39a0 ?Check@Counted2@exe_p@@QAE_NXZ size=26
bool Counted2::Check() {
    Block14* block = m_block;
    Block14* elem = reinterpret_cast<Block14*>(block->m_items[m_count] & 0xfffffffc);
    return block->m_f38 == elem->m_f38;
}

// FUNCTION: SpinTires.exe 0x005e11a0 ?GetRef@Counted3@exe_p@@QAEPAUSplitRef@2@PAU32@@Z size=29
SplitRef* Counted3::GetRef(SplitRef* out) {
    s32 word = m_block->m_items[m_count];
    out->m_flags = word & 3;
    out->m_ptr = word & 0xfffffffc;
    return out;
}

// FUNCTION: SpinTires.exe 0x005f5b60 ?SetFrom@Broadcast4@exe_p@@QAEXPBUSrcF@2@@Z size=29
void Broadcast4::SetFrom(const SrcF* src) {
    float v = src->m_value;
    m_f0 = v;
    m_f4 = v;
    m_f8 = v;
    m_fc = v;
}

// FUNCTION: SpinTires.exe 0x005f5ef0 ?Equals@Arr48Eq@exe_p@@QAEHHH@Z size=30
int Arr48Eq::Equals(int index, int value) {
    return m_data[index].m_f28 == value;
}

// FUNCTION: SpinTires.exe 0x005f4500 ?Compute@Accum3@exe_p@@QAEXPAM@Z size=37
// RELOC: 0x9 DIR32 _g_EP_00C56D58
void Accum3::Compute(float* out) {
    float v = m_f0 + g_EP_00C56D58;
    v = v + m_f4;
    v = v + m_f8;
    *out = v;
}

// FUNCTION: SpinTires.exe 0x005e42e0 ??0BigCtor@exe_p@@QAE@XZ size=38
// RELOC: 0xf DIR32 _g_EP_00BF4A60
BigCtor::BigCtor() {
    m_06 = 1;
    m_vtbl = (s32)&g_EP_00BF4A60;
    m_08 = 0;
    m_0c = 0;
    m_10 = 0;
    m_18 = 0;
    m_1c = 0;
    m_20 = 0;
}

// FUNCTION: SpinTires.exe 0x005f5470 ?Zero@Float12@exe_p@@QAEPAU12@XZ size=40
Float12* Float12::Zero() {
    m_f[0] = 0.0f;
    m_f[1] = 0.0f;
    m_f[2] = 0.0f;
    m_f[3] = 0.0f;
    m_f[4] = 0.0f;
    m_f[5] = 0.0f;
    m_f[6] = 0.0f;
    m_f[7] = 0.0f;
    m_f[8] = 0.0f;
    m_f[9] = 0.0f;
    m_f[10] = 0.0f;
    m_f[11] = 0.0f;
    return this;
}

// FUNCTION: SpinTires.exe 0x005f5b80 ??0RangeInitG@exe_p@@QAE@XZ size=23
RangeInitG::RangeInitG() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005f5bf0 ??0RangeInitH@exe_p@@QAE@XZ size=23
RangeInitH::RangeInitH() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005fa560 ??0RangeInitI@exe_p@@QAE@XZ size=23
RangeInitI::RangeInitI() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005fb8b0 ??0Ctor4A@exe_p@@QAE@XZ size=20
Ctor4A::Ctor4A() {
    m_4 = 0;
    m_0 = 0;
    m_8 = 0x80000000;
    m_c = 0;
}

// FUNCTION: SpinTires.exe 0x005fc770 ??0Ctor4B@exe_p@@QAE@XZ size=20
Ctor4B::Ctor4B() {
    m_4 = 0;
    m_0 = 0;
    m_8 = 0x80000000;
    m_c = 0;
}

// FUNCTION: SpinTires.exe 0x005fcba0 ??0Ctor4C@exe_p@@QAE@XZ size=20
Ctor4C::Ctor4C() {
    m_4 = 0;
    m_0 = 0;
    m_8 = 0x80000000;
    m_c = 0;
}

// FUNCTION: SpinTires.exe 0x005fcbc0 ??0Ctor7@exe_p@@QAE@XZ size=29
Ctor7::Ctor7() {
    m_4 = 0;
    m_0 = 0;
    m_8 = 0x80000000;
    m_c = 0;
    m_18 = 0;
    m_10 = 0;
    m_14 = 0;
}

// FUNCTION: SpinTires.exe 0x005f9e60 ??0CtorPair@exe_p@@QAE@HH@Z size=39
CtorPair::CtorPair(int a, int b) {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
    m_c = a;
    m_10 = b;
}

// Residue: target `and edx, 0x3` vs base `and edx, 0xfffffffc` (referent).
// FUNCTION: SpinTires.exe 0x005e3140 ?Get@GetInfoA@exe_p@@QAEPAUInfo2@2@PAU32@@Z size=42
Info2* GetInfoA::Get(Info2* out) {
    s32 word = m_block->m_items[m_count];
    out->m_ptr = word & 0xfffffffc;
    out->m_kind = (9 >> ((word & 3) * 2)) & 3;
    return out;
}

// Residue: target `and edx, 0x3` vs base `and edx, 0xfffffffc` (referent).
// FUNCTION: SpinTires.exe 0x005e11c0 ?Get@GetInfoC@exe_p@@QAEPAUInfo2@2@PAU32@@Z size=42
Info2* GetInfoC::Get(Info2* out) {
    s32 word = m_block->m_items[m_count];
    out->m_ptr = word & 0xfffffffc;
    out->m_kind = (9 >> ((word & 3) * 2)) & 3;
    return out;
}

// Residue: target `sub esp, 0x8` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x005f4530 ?Set@SplatA@exe_p@@QAEXABUSrc4@2@@Z size=54
void SplatA::Set(const Src4& s) {
    // The target keeps three duplicate copies on the x87 stack, stores one
    // straight to m_a, then flushes the spilled copies to m_b..m_d.
    float t0 = s.x;
    float t1 = s.x;
    float t2 = s.x;
    m_a = s.x;
    m_b = t0;
    m_c = t1;
    m_d = t2;
}

// Residue: target `sub esp, 0x8` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x005f4570 ?Set@SplatB@exe_p@@QAEXABUSrc4@2@@Z size=58
void SplatB::Set(const Src4& s) {
    // The target keeps three duplicate copies on the x87 stack, stores one
    // straight to m_a, then flushes the spilled copies to m_b..m_d.
    float t0 = s.y;
    float t1 = s.y;
    float t2 = s.y;
    m_a = s.y;
    m_b = t0;
    m_c = t1;
    m_d = t2;
}

// Residue: target `sub esp, 0x8` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x005f45b0 ?Set@SplatC@exe_p@@QAEXABUSrc4@2@@Z size=58
void SplatC::Set(const Src4& s) {
    // The target keeps three duplicate copies on the x87 stack, stores one
    // straight to m_a, then flushes the spilled copies to m_b..m_d.
    float t0 = s.z;
    float t1 = s.z;
    float t2 = s.z;
    m_a = s.z;
    m_b = t0;
    m_c = t1;
    m_d = t2;
}

// Residue: target `sub esp, 0x8` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x005f4630 ?Set@Swz1@exe_p@@QAEXABU12@@Z size=57
void Swz1::Set(const Swz1& o) {
    float t0 = o.m_c;
    float t1 = o.m_a;
    float t2 = o.m_d;
    m_a = o.m_b;
    m_b = t0;
    m_c = t1;
    m_d = t2;
}

// Residue: target `sub esp, 0x8` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x005f46f0 ?Set@Swz2@exe_p@@QAEXABU12@@Z size=57
void Swz2::Set(const Swz2& o) {
    float t0 = o.m_a;
    float t1 = o.m_b;
    float t2 = o.m_c;
    m_a = o.m_c;
    m_b = t0;
    m_c = t1;
    m_d = t2;
}

// Residue: target `sub esp, 0x8` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x005f4730 ?Set@Swz3@exe_p@@QAEXABU12@@Z size=57
void Swz3::Set(const Swz3& o) {
    float t0 = o.m_c;
    float t1 = o.m_a;
    float t2 = o.m_c;
    m_a = o.m_b;
    m_b = t0;
    m_c = t1;
    m_d = t2;
}

// FUNCTION: SpinTires.exe 0x005f4810 ??0Block32@exe_p@@QAE@ABU01@@Z size=57
Block32::Block32(const Block32& src) : m_lo(src.m_lo), m_hi(src.m_hi) {}

// FUNCTION: SpinTires.exe 0x005f4850 ?CopyTo@Block32@exe_p@@QBEXPAU12@@Z size=58
void Block32::CopyTo(Block32* out) const {
    out->m_lo = m_lo;
    out->m_hi = m_hi;
}

// FUNCTION: SpinTires.exe 0x005f4890 ?CopyFrom@Block32@exe_p@@QAEXPBU12@@Z size=58
void Block32::CopyFrom(const Block32* src) {
    m_lo = src->m_lo;
    m_hi = src->m_hi;
}

// FUNCTION: SpinTires.exe 0x005f5900 ?ScaleAdd@F8@exe_p@@QAEXPAUF4@2@@Z size=106
// RELOC: 0x34 DIR32 _g_EP_00BED080
// RELOC: 0x3f DIR32 _g_EP_00BED084
// RELOC: 0x4c DIR32 _g_EP_00BED088
// RELOC: 0x59 DIR32 _g_EP_00BED08C
void F8::ScaleAdd(F4* out) {
    __declspec(align(16)) float t[4];
    t[0] = hi.x + lo.x;
    t[1] = hi.y + lo.y;
    t[2] = hi.z + lo.z;
    t[3] = hi.w + lo.w;
    out->x = g_EP_00BED080 * t[0];
    out->y = g_EP_00BED084 * t[1];
    out->z = g_EP_00BED088 * t[2];
    out->w = g_EP_00BED08C * t[3];
}

// FUNCTION: SpinTires.exe 0x005f5970 ?ScaleSub@F8@exe_p@@QAEXPAUF4@2@@Z size=106
// RELOC: 0x34 DIR32 _g_EP_00BED080
// RELOC: 0x3f DIR32 _g_EP_00BED084
// RELOC: 0x4c DIR32 _g_EP_00BED088
// RELOC: 0x59 DIR32 _g_EP_00BED08C
void F8::ScaleSub(F4* out) {
    __declspec(align(16)) float t[4];
    t[0] = hi.x - lo.x;
    t[1] = hi.y - lo.y;
    t[2] = hi.z - lo.z;
    t[3] = hi.w - lo.w;
    out->x = g_EP_00BED080 * t[0];
    out->y = g_EP_00BED084 * t[1];
    out->z = g_EP_00BED088 * t[2];
    out->w = g_EP_00BED08C * t[3];
}

// FUNCTION: SpinTires.exe 0x005f5250 ?Copy@Wide14@exe_p@@QAEPAU12@PBU12@@Z size=73
Wide14* Wide14::Copy(const Wide14* src) {
    m_0 = src->m_0;
    m_10 = src->m_10;
    m_14 = src->m_14;
    m_18 = src->m_18;
    m_1c = src->m_1c;
    m_20 = src->m_20;
    m_24 = src->m_24;
    m_28 = src->m_28;
    m_2c = src->m_2c;
    m_30 = src->m_30;
    m_34 = src->m_34;
    return this;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x005f8600 ?Get@Holder@exe_p@@QAEXPAUView@2@H@Z size=83
void Holder::Get(View* out, int unused) {
    out->m_owner = this;
    out->m_index = m_index;
    Item48* item = &m_data[m_index];
    out->m_item = item;
    out->m_vec.m_a = item->m_vec.m_a;
    out->m_vec.m_b = item->m_vec.m_b;
}

// Residue: target `sub esp, 0x8` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x005f55d0 ?Set@Mat12@exe_p@@QAEXABUF3@2@@Z size=146
void Mat12::Set(const F3& v) {
    float t0 = v.x;
    float t1 = v.x;
    float t2 = v.x;
    m_f[0] = v.x;
    m_f[1] = t0;
    m_f[2] = t1;
    m_f[3] = t2;
    float u0 = v.y;
    float u1 = v.y;
    float u2 = v.y;
    m_f[4] = v.y;
    m_f[5] = u0;
    m_f[6] = u1;
    m_f[7] = u2;
    float w0 = v.z;
    float w1 = v.z;
    float w2 = v.z;
    m_f[8] = v.z;
    m_f[9] = w0;
    m_f[10] = w1;
    m_f[11] = w2;
}

// Residue: target `push ecx` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x005f53b0 ?Rand4@LcgF@exe_p@@QAEXPAM@Z size=177
// LcgF::Next inlined: seed = seed*0x19660d + 0x3c6ef35f, then
// (float)seed * 2^-32. The unsigned-to-float conversion adds 2^32f for
// negative seeds and the 2^-32 constant is a double; both are literal-pool
// entries in the target, pinned below.
// RELOC: 0x1e DIR32 __real@4f800000
// RELOC: 0x24 DIR32 __real@3df0000000000000
// RELOC: 0x52 DIR32 __real@4f800000
// RELOC: 0x7b DIR32 __real@4f800000
// RELOC: 0xa4 DIR32 __real@4f800000
void LcgF::Rand4(float* out) {
    float c = 2.3283064365386963e-10;
    u32 s = m_seed = m_seed * 0x19660d + 0x3c6ef35f;
    out[0] = (float)s * c;
    s = m_seed = m_seed * 0x19660d + 0x3c6ef35f;
    out[1] = (float)s * c;
    s = m_seed = m_seed * 0x19660d + 0x3c6ef35f;
    out[2] = (float)s * c;
    s = m_seed = m_seed * 0x19660d + 0x3c6ef35f;
    out[3] = (float)s * c;
}

} // namespace exe_p

// FUNCTION: SpinTires.exe 0x005efa30 _Lerp8 size=108
extern "C" exe_p::F8* __cdecl Lerp8(exe_p::F8* out, const exe_p::F8* a, const exe_p::F4* t) {
    __declspec(align(16)) float d[4];
    d[0] = a->hi.x - a->lo.x;
    d[1] = a->hi.y - a->lo.y;
    d[2] = a->hi.z - a->lo.z;
    d[3] = a->hi.w - a->lo.w;
    out->lo.x = t->x * d[0] + a->lo.x;
    out->lo.y = t->y * d[1] + a->lo.y;
    out->lo.z = t->z * d[2] + a->lo.z;
    out->lo.w = t->w * d[3] + a->lo.w;
    return out;
}

// FUNCTION: SpinTires.exe 0x005f0d40 _LerpS size=118
// RELOC: 0x3a DIR32 _g_EP_00BED080
extern "C" exe_p::F4* __cdecl LerpS(exe_p::F4* out, const exe_p::F4* a, const exe_p::F4* b) {
    __declspec(align(16)) float d[4];
    d[0] = b->x - a->x;
    d[1] = b->y - a->y;
    d[2] = b->z - a->z;
    d[3] = b->w - a->w;
    float t = g_EP_00BED080;
    out->x = t * d[0] + a->x;
    out->y = t * d[1] + a->y;
    out->z = t * d[2] + a->z;
    out->w = t * d[3] + a->w;
    return out;
}

// FUNCTION: SpinTires.exe 0x005f5770 _Split8@8 size=80
extern "C" void __stdcall Split8(const exe_p::F8* in, exe_p::F8* out) {
    const float* a = &in->lo.x;
    const float* b = &in->hi.x;
    float* d = &out->lo.x;
    d[0] = b[0] + a[0];
    float t1 = b[1];
    d[1] = t1 + a[1];
    d[2] = b[2] + a[2];
    d[3] = b[3] + a[3];
    d[4] = b[0] - a[0];
    d[5] = b[1] - a[1];
    d[6] = b[2] - a[2];
    d[7] = b[3] - a[3];
}

// FUNCTION: SpinTires.exe 0x005e0530 _Copy38 size=76
extern "C" void __cdecl Copy38(const exe_p::Pay38* src, exe_p::Pay38* dst) {
    dst->m_10 = src->m_10;
    dst->m_14 = src->m_14;
    dst->m_18 = src->m_18;
    dst->m_1c = src->m_1c;
    dst->m_20 = src->m_20;
    dst->m_24 = src->m_24;
    dst->m_28 = src->m_28;
    dst->m_f2c = src->m_f2c;
    dst->m_30 = src->m_30;
    dst->m_34 = src->m_34;
    dst->m_30 = 0;
}

// FUNCTION: SpinTires.exe 0x005fada0 _InitItems size=46
extern "C" void __cdecl InitItems(exe_p::Item64* p, int count) {
    if (count > 0) {
        do {
            if (p) {
                p->m_a = 0;
                p->m_b = 0;
                p->m_c = 0x80000000;
            }
            p++;
        } while (--count);
    }
}

// FUNCTION: SpinTires.exe 0x005f88e0 _FUN_005f88e0 size=8
extern "C" int __cdecl FUN_005f88e0(exe_p::Field24* object) {
    return object->m_value;
}

// FUNCTION: SpinTires.exe 0x005ffd30 _AbsF2 size=15
extern "C" float __cdecl AbsF2(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x005f5170 _FillInts size=33
extern "C" void __cdecl FillInts(int* dst, int count, const int* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x005f51f0 _FillInts2 size=33
extern "C" void __cdecl FillInts2(int* dst, int count, const int* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x005f51a0 _CopyInts size=34
extern "C" void __cdecl CopyInts(int* dst, int count, const int* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x005f5220 _CopyInts2 size=34
extern "C" void __cdecl CopyInts2(int* dst, int count, const int* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x005f42e0 _CopyV4 size=38
extern "C" exe_p::A4 __cdecl CopyV4(const exe_p::A4* src) {
    exe_p::A4 tmp = *src;
    return tmp;
}

extern "C" float __cdecl MinF(float a, float b) {
    return a < b ? a : b;
}

extern "C" float __cdecl MaxF(float a, float b) {
    return a > b ? a : b;
}

// FUNCTION: SpinTires.exe 0x005ef8d0 _AbsF size=15
extern "C" float __cdecl AbsF(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x005f52e0 _FUN_005f52e0@8 size=16
extern "C" void __stdcall FUN_005f52e0(exe_p::Field34* object, s32* out) {
    *out = object->m_value;
}

// FUNCTION: SpinTires.exe 0x005f6630 _FUN_005f6630 size=8
extern "C" int __cdecl FUN_005f6630(exe_p::Field24* object) {
    return object->m_value;
}

// ---------------------------------------------------------------------------
// Second pass: compact standard-ABI leaves and template families.
// ---------------------------------------------------------------------------

namespace exe_p {

// 1-byte `ret` empty methods.
// FUNCTION: SpinTires.exe 0x005e38b0 ?Touch@Empty01@exe_p@@QAEXXZ size=1
void Empty01::Touch() {}

// FUNCTION: SpinTires.exe 0x005effc0 ?Touch@Empty02@exe_p@@QAEXXZ size=1
void Empty02::Touch() {}

// FUNCTION: SpinTires.exe 0x005f4610 ?Touch@Empty03@exe_p@@QAEXXZ size=1
void Empty03::Touch() {}

// FUNCTION: SpinTires.exe 0x005f47f0 ?Touch@Empty04@exe_p@@QAEXXZ size=1
void Empty04::Touch() {}

// FUNCTION: SpinTires.exe 0x005f4a60 ?Touch@Empty05@exe_p@@QAEXXZ size=1
void Empty05::Touch() {}

// FUNCTION: SpinTires.exe 0x005f4af0 ?Touch@Empty06@exe_p@@QAEXXZ size=1
void Empty06::Touch() {}

// FUNCTION: SpinTires.exe 0x005f4b10 ?Touch@Empty07@exe_p@@QAEXXZ size=1
void Empty07::Touch() {}

// FUNCTION: SpinTires.exe 0x005f4e40 ?Touch@Empty08@exe_p@@QAEXXZ size=1
void Empty08::Touch() {}

// FUNCTION: SpinTires.exe 0x005f5160 ?Touch@Empty09@exe_p@@QAEXXZ size=1
void Empty09::Touch() {}

// FUNCTION: SpinTires.exe 0x005f52d0 ?Touch@Empty10@exe_p@@QAEXXZ size=1
void Empty10::Touch() {}

// FUNCTION: SpinTires.exe 0x005f5390 ?Touch@Empty11@exe_p@@QAEXXZ size=1
void Empty11::Touch() {}

// FUNCTION: SpinTires.exe 0x005f5ed0 ?Touch@Empty12@exe_p@@QAEXXZ size=1
void Empty12::Touch() {}

// FUNCTION: SpinTires.exe 0x005f60f0 ?Touch@Empty13@exe_p@@QAEXXZ size=1
void Empty13::Touch() {}

// 3-byte `mov eax, ecx; ret` placeholder constructors.
// FUNCTION: SpinTires.exe 0x005f3f80 ??0CtorEmptyA@exe_p@@QAE@XZ size=3
CtorEmptyA::CtorEmptyA() {}

// FUNCTION: SpinTires.exe 0x005f44a0 ??0CtorEmptyB@exe_p@@QAE@XZ size=3
CtorEmptyB::CtorEmptyB() {}

// FUNCTION: SpinTires.exe 0x005f52b0 ??0CtorEmptyC@exe_p@@QAE@XZ size=3
CtorEmptyC::CtorEmptyC() {}

// FUNCTION: SpinTires.exe 0x005f5760 ??0CtorEmptyD@exe_p@@QAE@XZ size=3
CtorEmptyD::CtorEmptyD() {}

// Dword getters.
// FUNCTION: SpinTires.exe 0x005f4180 ?Get@GetPtr00A@exe_p@@QBEHXZ size=3
int GetPtr00A::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005f4670 ?Get@GetPtr00B@exe_p@@QBEHXZ size=3
int GetPtr00B::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005f4a00 ?Get@GetPtr00C@exe_p@@QBEHXZ size=3
int GetPtr00C::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005f4a10 ?Get@GetPtr00D@exe_p@@QBEHXZ size=3
int GetPtr00D::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005f4ac0 ?Get@GetPtr00E@exe_p@@QBEHXZ size=3
int GetPtr00E::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005f5c30 ?Get@GetPtr00F@exe_p@@QBEHXZ size=3
int GetPtr00F::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005f5c40 ?Get@GetPtr00G@exe_p@@QBEHXZ size=3
int GetPtr00G::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005f4970 ?Get@GetInt04A@exe_p@@QBEHXZ size=4
int GetInt04A::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005f4a90 ?Get@GetInt04B@exe_p@@QBEHXZ size=4
int GetInt04B::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005f4ab0 ?Get@GetInt04C@exe_p@@QBEHXZ size=4
int GetInt04C::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005f52c0 ?Get@GetInt04D@exe_p@@QBEHXZ size=4
int GetInt04D::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005f4b20 ?Get@GetInt20@exe_p@@QBEHXZ size=4
int GetInt20::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005f4910 ?Get@GetInt24@exe_p@@QBEHXZ size=4
int GetInt24::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005f48f0 ?Get@GetInt28@exe_p@@QBEHXZ size=4
int GetInt28::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005f44b0 ?Get@GetInt30@exe_p@@QBEHXZ size=4
int GetInt30::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005ffdd0 ?Get@GetPtr6C@exe_p@@QBEHXZ size=4
int GetPtr6C::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005f4800 ?Get@AddrGet28@exe_p@@QAEPAHXZ size=4
s32* AddrGet28::Get() { return &m_value; }

// FUNCTION: SpinTires.exe 0x005f53a0 ?Get@DwordGet24Arg@exe_p@@QBEHH@Z size=6
int DwordGet24Arg::Get(int) const { return m_value; }

// FUNCTION: SpinTires.exe 0x005f5af0 ?Get@FloatGet04Arg@exe_p@@QBEMH@Z size=6
float FloatGet04Arg::Get(int) const { return m_value; }

// Static address getters.
// FUNCTION: SpinTires.exe 0x005f4620 ?Get@StaticAddrA@exe_p@@SAPAHXZ size=6
// RELOC: 0x1 DIR32 _g_EP_00BED080
s32* StaticAddrA::Get() { return (s32*)&g_EP_00BED080; }

// FUNCTION: SpinTires.exe 0x005f4680 ?Get@StaticAddrB@exe_p@@SAPAHXZ size=6
// RELOC: 0x1 DIR32 _g_EP_00BED150
s32* StaticAddrB::Get() { return (s32*)&g_EP_00BED150; }

// FUNCTION: SpinTires.exe 0x005f4690 ?Get@StaticAddrC@exe_p@@SAPAHXZ size=6
// RELOC: 0x1 DIR32 _g_EP_00BECFA0
s32* StaticAddrC::Get() { return (s32*)&g_EP_00BECFA0; }

// FUNCTION: SpinTires.exe 0x005f4770 ?Get@StaticAddrD@exe_p@@SAPAHXZ size=6
// RELOC: 0x1 DIR32 _g_EP_00C14F40
s32* StaticAddrD::Get() { return (s32*)&g_EP_00C14F40; }

// Vtable installers.
// FUNCTION: SpinTires.exe 0x005f44c0 ?Store@VtblStoreA@exe_p@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_EP_00BF4BFC
void VtblStoreA::Store() { m_vtbl = (s32)&g_EP_00BF4BFC; }

// FUNCTION: SpinTires.exe 0x005f5ac0 ?Store@VtblStoreB@exe_p@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_EP_00BF4BFC
void VtblStoreB::Store() { m_vtbl = (s32)&g_EP_00BF4BFC; }

// Flag setters.
// FUNCTION: SpinTires.exe 0x005ffe60 ?Mark@FlagSet8A@exe_p@@QAEXHH@Z size=7
void FlagSet8A::Mark(int, int) { m_flag = 1; }

// FUNCTION: SpinTires.exe 0x005ffe70 ?Mark@FlagSet8B@exe_p@@QAEXHH@Z size=7
void FlagSet8B::Mark(int, int) { m_flag = 1; }

// FUNCTION: SpinTires.exe 0x005ffe80 ?Mark@FlagSet8C@exe_p@@QAEXHH@Z size=7
void FlagSet8C::Mark(int, int) { m_flag = 1; }

// FUNCTION: SpinTires.exe 0x005ffe50 ?Mark@FlagSet12A@exe_p@@QAEXHHH@Z size=7
void FlagSet12A::Mark(int, int, int) { m_flag = 1; }

// Sign-bit probes.
extern "C" void __fastcall FUN_005df260(void*);
extern "C" void __fastcall FUN_005df2d0(void*);
extern "C" void __fastcall FUN_005de870(void*);
extern "C" void __fastcall FUN_005de8e0(void*);

template<int Tag> CtorCondDel<Tag>* CtorCondDel<Tag>::Init(u32 flags) {
    m_vtbl = (s32)&g_EP_00BF4BFC;
    if (flags & 1) operator delete(this);
    return this;
}

template<int Tag, int Elem> void ClearViaArg<Tag, Elem>::Clear(void* ctx) {
    ClearViaArgImpl<Elem>(&m_data, &m_count, &m_capacity, ctx);
}

// FUNCTION: SpinTires.exe 0x005f5d90 ?Clear@?$ClearViaArg@$00$03@exe_p@@QAEXPAX@Z size=58
template struct ClearViaArg<0, 4>;

// FUNCTION: SpinTires.exe 0x005f5f10 ?Clear@?$ClearViaArg@$0A@$03@exe_p@@QAEXPAX@Z size=58
template struct ClearViaArg<1, 4>;

// FUNCTION: SpinTires.exe 0x005ef7f0 ?Next@LcgFloat@exe_p@@QAEMXZ size=48
// RELOC: 0x1e DIR32 _g_EP_00C56D88
// RELOC: 0x24 DIR32 _g_EP_00BF4BD8
float LcgFloat::Next() {
    s32 s = m_seed * 0x19660d + 0x3c6ef35f;
    m_seed = s;
    double d = (double)s;
    if (s < 0) d += (double)g_EP_00C56D88;
    d *= g_EP_00BF4BD8;
    return (float)d;
}

// 0x005f51d0 / 0x005f5300 (19 B) and 0x005f5370 (18 B) tail-dispatch through
// vtable slot +0x10 after scaling their second stack arg. Target loads the arg
// into EDX first (`mov edx,[esp+8]; mov eax,[ecx]; mov eax,[eax+0x10]`), then
// `add edx,edx` twice; single-TU MSVC loads the vtable first and uses
// `lea edx,[ecx*4]` with the function pointer in EDX (31.9-78.3%).
// Register/schedule wall, left unannotated.

// FUNCTION: SpinTires.exe 0x005e6600 ?Check@ReleaseIfPtr@exe_p@@QAEPAU12@XZ size=17
// RELOC: 0x9 REL32 ?Release@ReleaseIfPtr@exe_p@@QAEXXZ
ReleaseIfPtr* ReleaseIfPtr::Check() {
    if (m_ptr) Release();
    return this;
}

// FUNCTION: SpinTires.exe 0x005ea820 ?Forward@ForwardCallA@exe_p@@QAEPAXPAUCallTarget6620@2@@Z size=25
// RELOC: 0xf REL32 ?Call@CallTarget6620@exe_p@@QAEXPAXH@Z
void* ForwardCallA::Forward(CallTarget6620* dst) {
    int zero = 0;
    dst->Call(m_ctx, zero);
    return dst;
}

// FUNCTION: SpinTires.exe 0x005fb930 ?Advance@ChainNode@exe_p@@QAEXXZ size=35
// RELOC: 0xc REL32 ?Grow@ChainNode@exe_p@@QAEXH@Z
void ChainNode::Advance() {
    if (m_next == 0) Grow(1);
    m_next = *(s32*)(m_data + m_next * 48);
}

// FUNCTION: SpinTires.exe 0x005fb920 ?GrowTwice@ChainNode@exe_p@@QAEXH@Z size=16
// RELOC: 0xc REL32 ?Grow@ChainNode@exe_p@@QAEXH@Z
void ChainNode::GrowTwice(int n) {
    Grow(n + n);
}

// FUNCTION: SpinTires.exe 0x005f44e0 ?Init@?$CtorCondDel@$00@exe_p@@QAEPAU12@I@Z size=31
// RELOC: 0xa DIR32 _g_EP_00BF4BFC
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
template struct CtorCondDel<0>;

// FUNCTION: SpinTires.exe 0x005f5b20 ?Init@?$CtorCondDel@$0A@@exe_p@@QAEPAU12@I@Z size=31
// RELOC: 0xa DIR32 _g_EP_00BF4BFC
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
template struct CtorCondDel<1>;

// FUNCTION: SpinTires.exe 0x005f4310 ?Add@Add4I@exe_p@@QAEXABUVec4I@2@0@Z size=46
void Add4I::Add(const Vec4I& a, const Vec4I& b) {
    m_value.m_a[0] = a.m_a[0] + b.m_a[0];
    m_value.m_a[1] = a.m_a[1] + b.m_a[1];
    s32 s2 = a.m_a[2] + b.m_a[2];
    s32 s3 = a.m_a[3] + b.m_a[3];
    m_value.m_a[2] = s2;
    m_value.m_a[3] = s3;
}

// FUNCTION: SpinTires.exe 0x005f4340 ?Select@MaskSelect4@exe_p@@QAEXPBIPBUVec4I@2@1@Z size=84
void MaskSelect4::Select(const u32* mask, const Vec4I* a, const Vec4I* b) {
    u32 bits = *mask;
    m_out.m_a[0] = (bits & 1) ? a->m_a[0] : b->m_a[0];
    m_out.m_a[1] = (bits & 2) ? a->m_a[1] : b->m_a[1];
    m_out.m_a[2] = (bits & 4) ? a->m_a[2] : b->m_a[2];
    m_out.m_a[3] = (bits & 8) ? a->m_a[3] : b->m_a[3];
}

// FUNCTION: SpinTires.exe 0x005f4e00 ?Store@StoreAt48@exe_p@@QAEXH@Z size=28
void StoreAt48::Store(int index) {
    *(s32*)(m_data + index * 48) = m_index;
    m_index = index;
}

// FUNCTION: SpinTires.exe 0x005f7920 ?Write@GridWrite48@exe_p@@QAEXHHH@Z size=44
void GridWrite48::Write(int index, int key, int value) {
    int eq = (*(s32*)(m_data + index * 48 + 0x28) == key) ? 1 : 0;
    *(s32*)(m_data + index * 48 + 0x24 + eq * 4) = value;
}

// FUNCTION: SpinTires.exe 0x005e1150 ?Add@ReserveAdd16A@exe_p@@QAEPAUElem16@2@H@Z size=68
// RELOC: 0x28 DIR32 _g_EP_00C9D034
// RELOC: 0x2d REL32 _FUN_005973d0
Elem16* ReserveAdd16A::Add(int n) {
    return ReserveAddImpl(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 0x10, n);
}

// FUNCTION: SpinTires.exe 0x005f9d10 ?Add@ReserveAdd48A@exe_p@@QAEPAUElem48@2@H@Z size=69
// RELOC: 0x28 DIR32 _g_EP_00C9D034
// RELOC: 0x2d REL32 _FUN_005973d0
Elem48* ReserveAdd48A::Add(int n) {
    return ReserveAddImpl(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 0x30, n);
}

// FUNCTION: SpinTires.exe 0x005f9e90 ?Add@ReserveAdd48B@exe_p@@QAEPAUElem48@2@H@Z size=69
// RELOC: 0x28 DIR32 _g_EP_00C9D034
// RELOC: 0x2d REL32 _FUN_005973d0
Elem48* ReserveAdd48B::Add(int n) {
    return ReserveAddImpl(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 0x30, n);
}

// FUNCTION: SpinTires.exe 0x005f5ba0 _AllocPtrB size=28
// RELOC: 0x1 DIR32 _g_EP_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl AllocPtrB(void* p) {
    ExePAlloc()->m_alloc((u32)p);
}

// 0x005e12c0 / 0x005e6590 (35 B) free a tagged word through the TLS
// allocator's m_free slot. Target preserves `p` in ESI across TlsGetValue
// (`push esi; ... movzx esi,[eax+4]`); single-TU MSVC reloads `p` from the
// stack and uses ECX/EDX (61.1%, first differing instruction `push esi`).
// Register/schedule wall, left unannotated.

// FUNCTION: SpinTires.exe 0x005f5bc0 _Free20 size=36
// RELOC: 0xa DIR32 _g_EP_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Free20(void* p) {
    if (p) exe_p::ExePAlloc()->m_free(p, 0x14);
}

// FUNCTION: SpinTires.exe 0x005f6020 _Free40 size=36
// RELOC: 0xa DIR32 _g_EP_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Free40(void* p) {
    if (p) exe_p::ExePAlloc()->m_free(p, 0x40);
}

// FUNCTION: SpinTires.exe 0x005e12f0 ?Destroy@DtorPairA@exe_p@@QAEXXZ size=20
// RELOC: 0x7 REL32 _FUN_005df260@4
// RELOC: 0x10 REL32 _FUN_005df2d0@4
void DtorPairA::Destroy() {
    FUN_005df260(&m_a);
    FUN_005df2d0(&m_b);
}

// FUNCTION: SpinTires.exe 0x005e1280 ?Destroy@DtorPairB@exe_p@@QAEXXZ size=53
// RELOC: 0xb DIR32 _g_EP_00BF4A60
// RELOC: 0x10 REL32 _FUN_005df2d0@4
// RELOC: 0x17 REL32 _FUN_005de8e0@4
// RELOC: 0x21 REL32 _FUN_005df260@4
// RELOC: 0x28 REL32 _FUN_005de870@4
// RELOC: 0x2f DIR32 _g_EP_00BECE58
void DtorPairB::Destroy() {
    m_vtbl = (s32)&g_EP_00BF4A60;
    FUN_005df2d0(&m_b);
    FUN_005de8e0(&m_b);
    FUN_005df260(&m_a);
    FUN_005de870(&m_a);
    m_vtbl = (s32)&g_EP_00BECE58;
}

// FUNCTION: SpinTires.exe 0x005e0210 ??0SplitWord@exe_p@@QAE@I@Z size=22
SplitWord::SplitWord(u32 v) { m_tag = v & 3u; m_base = (s32)(v & ~3u); }

// FUNCTION: SpinTires.exe 0x005f7730 ?Slots@Span48@exe_p@@QBEHH@Z size=26
int Span48::Slots(int end) const { return (end - m_start) / 48; }

// FUNCTION: SpinTires.exe 0x005f4930 ?Set@PairSet@exe_p@@QAEPAU12@HH@Z size=18
PairSet* PairSet::Set(s32 a, s32 b) { m_a = a; m_b = b; return this; }

// x87 wrappers around the CRT _CI* entry points (import thunks at 0x008bab*).
// FUNCTION: SpinTires.exe 0x005ef890 _SqrtA size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl SqrtA(float x) { x = sqrtf(x); return x; }

// FUNCTION: SpinTires.exe 0x005ef8b0 _SqrtB size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl SqrtB(float x) { x = 1.0f / sqrtf(x); return x; }

// FUNCTION: SpinTires.exe 0x005ef8e0 _SinA size=18
// RELOC: 0x5 REL32 __CIsin
extern "C" float __cdecl SinA(float x) { return sin(x); }

// FUNCTION: SpinTires.exe 0x005ef900 _CosA size=18
// RELOC: 0x5 REL32 __CIcos
extern "C" float __cdecl CosA(float x) { return cos(x); }

// FUNCTION: SpinTires.exe 0x005ffcf0 _SqrtC size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl SqrtC(float x) { x = sqrtf(x); return x; }

// FUNCTION: SpinTires.exe 0x005ffd10 _SqrtD size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl SqrtD(float x) { x = 1.0f / sqrtf(x); return x; }

// FUNCTION: SpinTires.exe 0x005ffd40 _SinB size=18
// RELOC: 0x5 REL32 __CIsin
extern "C" float __cdecl SinB(float x) { return sin(x); }

// FUNCTION: SpinTires.exe 0x005ffd60 _CosB size=18
// RELOC: 0x5 REL32 __CIcos
extern "C" float __cdecl CosB(float x) { return cos(x); }

// FUNCTION: SpinTires.exe 0x005f49d0 ?Ensure@Ensure30@exe_p@@QAEPAXPAXH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
void* Ensure30::Ensure(void* alloc, int n) {
    return EnsureImpl<0x30>(&m_capacity, this, alloc, n);
}

// FUNCTION: SpinTires.exe 0x005f4990 ?EnsureDoubled@Ensure30@exe_p@@QAEPAXPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
void* Ensure30::EnsureDoubled(void* alloc, int n) {
    return EnsureDoubledImpl<0x30>(&m_capacity, this, alloc, n);
}

// FUNCTION: SpinTires.exe 0x005f5e90 ?Ensure@EnsureDoubled30A@exe_p@@QAEPAXPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
void* EnsureDoubled30A::Ensure(void* alloc, int n) {
    return EnsureDoubledImpl<0x30>(&m_capacity, this, alloc, n);
}

// FUNCTION: SpinTires.exe 0x005f5f50 ?Ensure@EnsureDoubled40A@exe_p@@QAEPAXPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
void* EnsureDoubled40A::Ensure(void* alloc, int n) {
    return EnsureDoubledImpl<0x40>(&m_capacity, this, alloc, n);
}

// FUNCTION: SpinTires.exe 0x005f5120 ?Ensure@EnsureDoubled04A@exe_p@@QAEPAXPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
void* EnsureDoubled04A::Ensure(void* alloc, int n) {
    return EnsureDoubledImpl<4>(&m_capacity, this, alloc, n);
}

// FUNCTION: SpinTires.exe 0x005f5c50 ?Ensure@EnsureDoubled30G@exe_p@@QAEPAXH@Z size=49
// RELOC: 0x1d DIR32 _g_EP_00C9D034
// RELOC: 0x22 REL32 _FUN_005973d0
void* EnsureDoubled30G::Ensure(int n) {
    return EnsureDoubledImpl<0x30>(&m_capacity, this, &g_EP_00C9D034, n);
}

// FUNCTION: SpinTires.exe 0x005f77d0 ?Ensure@EnsureDoubled04G@exe_p@@QAEPAXH@Z size=49
// RELOC: 0x1d DIR32 _g_EP_00C9D034
// RELOC: 0x22 REL32 _FUN_005973d0
void* EnsureDoubled04G::Ensure(int n) {
    return EnsureDoubledImpl<4>(&m_capacity, this, &g_EP_00C9D034, n);
}

// FUNCTION: SpinTires.exe 0x005f5c90 ?Ensure@Ensure30G@exe_p@@QAEPAXH@Z size=42
// RELOC: 0x16 DIR32 _g_EP_00C9D034
// RELOC: 0x1b REL32 _FUN_005973d0
void* Ensure30G::Ensure(int n) {
    return EnsureImpl<0x30>(&m_capacity, this, &g_EP_00C9D034, n);
}

// FUNCTION: SpinTires.exe 0x005f5330 ?Push@PushBack4@exe_p@@QAEPAHPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
s32* PushBack4::Push(void* alloc) {
    return PushBackPtr(&m_data, &m_count, &m_capacity, alloc, 4);
}

// FUNCTION: SpinTires.exe 0x005e49c0 ?Push@PushBack12Arg@exe_p@@QAEPAUElem12@2@PAX@Z size=51
// RELOC: 0x19 REL32 _FUN_00597460
Elem12* PushBack12Arg::Push(void* alloc) {
    return PushBackPtr(&m_data, &m_count, &m_capacity, alloc, 12);
}

// FUNCTION: SpinTires.exe 0x005e65c0 ?Push@PushBack12G@exe_p@@QAEPAUElem12@2@XZ size=49
// RELOC: 0x14 DIR32 _g_EP_00C9D034
// RELOC: 0x19 REL32 _FUN_00597460
Elem12* PushBack12G::Push() {
    return PushBackPtr(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 12);
}

// FUNCTION: SpinTires.exe 0x005f6060 ?Push@PushBack4G@exe_p@@QAEPAHXZ size=46
// RELOC: 0x14 DIR32 _g_EP_00C9D034
// RELOC: 0x19 REL32 _FUN_00597460
s32* PushBack4G::Push() {
    return PushBackPtr(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 4);
}

// FUNCTION: SpinTires.exe 0x005f85d0 ?Push@PushBack4GB@exe_p@@QAEPAHXZ size=46
// RELOC: 0x14 DIR32 _g_EP_00C9D034
// RELOC: 0x19 REL32 _FUN_00597460
s32* PushBack4GB::Push() {
    return PushBackPtr(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 4);
}

// FUNCTION: SpinTires.exe 0x005f7790 ?Push@PushCopy4A@exe_p@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_EP_00C9D034
// RELOC: 0x19 REL32 _FUN_00597460
void PushCopy4A::Push(const s32* src) {
    PushBackCopy(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 4, src, false);
}

// FUNCTION: SpinTires.exe 0x005f7830 ?Push@PushCopy4B@exe_p@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_EP_00C9D034
// RELOC: 0x19 REL32 _FUN_00597460
void PushCopy4B::Push(const s32* src) {
    PushBackCopy(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 4, src, false);
}

// FUNCTION: SpinTires.exe 0x005e34d0 ?Push@PushCopy8@exe_p@@QAEXPBUElem8@2@@Z size=65
// RELOC: 0x14 DIR32 _g_EP_00C9D034
// RELOC: 0x19 REL32 _FUN_00597460
void PushCopy8::Push(const Elem8* src) {
    PushBackCopy(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 8, src, true);
}

} // namespace exe_p

extern "C" void __cdecl FUN_005dfad0(void*, int, int, void*);
extern "C" void __cdecl FUN_005dfd70(void*, int, int, void*);
extern "C" void __cdecl FUN_005dfe80(void*, int, int, void*);
extern "C" void __cdecl FUN_005f7cf0(void*, int, int, void*);
extern "C" void __cdecl FUN_005f81a0(void*, int, int, void*, void*);

// FUNCTION: SpinTires.exe 0x005e3830 _WrapFad0 size=32
// RELOC: 0x18 REL32 _FUN_005dfad0
extern "C" void __cdecl WrapFad0(void* a, int n, void* c) {
    if (n > 1) FUN_005dfad0(a, 0, n - 1, c);
}

// FUNCTION: SpinTires.exe 0x005fa430 _Wrap81A0 size=37
// RELOC: 0x1d REL32 _FUN_005f81a0
extern "C" void __cdecl Wrap81A0(void* a, int n, void* c, void* d) {
    if (n > 1) FUN_005f81a0(a, 0, n - 1, c, d);
}

// FUNCTION: SpinTires.exe 0x005e38c0 _WrapFdd70 size=32
// RELOC: 0x18 REL32 _FUN_005dfd70
extern "C" void __cdecl WrapFdd70(void* a, int n, void* c) {
    if (n > 1) FUN_005dfd70(a, 0, n - 1, c);
}

// FUNCTION: SpinTires.exe 0x005e3980 _WrapFe80 size=32
// RELOC: 0x18 REL32 _FUN_005dfe80
extern "C" void __cdecl WrapFe80(void* a, int n, void* c) {
    if (n > 1) FUN_005dfe80(a, 0, n - 1, c);
}

// FUNCTION: SpinTires.exe 0x005fa410 _Wrap7Cf0 size=32
// RELOC: 0x18 REL32 _FUN_005f7cf0
extern "C" void __cdecl Wrap7Cf0(void* a, int n, void* c) {
    if (n > 1) FUN_005f7cf0(a, 0, n - 1, c);
}

// 0x005f7790 / 0x005f7830 (55 B) share the PushCopy8 body but copy a single
// dword without the null check. Target computes `lea eax,[edx+ecx*4]` first,
// then loads the source; base folds the destination address into
// `mov [edx+ecx*4],eax` (91.2%, first differing instruction).
// Register/schedule wall, left as a documented near-match.

// Residue (register/schedule):
//   0x005ef7f0 (48 B, LcgFloat::Next): target `test eax,eax; jge` vs base
//     `jns` reusing the SF from `add eax,0x3c6ef35f` (89.3%).
//   0x005f4310 (46 B, Add4I::Add): target stores [ecx+8] before [ecx+0xc]
//     after computing both sums; base reverses the final two stores (87.9%).
//   0x005ea820 (25 B, ForwardCallA::Forward): `mov 0x1c(%ecx),%ecx; xor eax,eax`
//     vs base `mov 0x1c(%ecx),%eax; push 0` (89.5%).
//   0x005fb930 (35 B, ChainNode::Advance): `lea ecx,[eax+eax*2]` vs base
//     `lea eax,[eax+eax*2]` (97.5%).

// 0x005f5d90 / 0x005f5f10 (58 B) and 0x005f7690 (60 B) clear a tagged-capacity
// buffer via the free slot at +0x10 of the argument's vtable. First differing
// instruction: `mov 0x10(%edx),%ecx` vs base `mov 0x10(%edx),%edx` (99.5% for
// the 4-byte stride, 86.8% for the 48-byte stride); register/schedule.

// 0x005f5ba0 / 0x005f5bc0 / 0x005f6020 (TLS allocator wrappers): 97.0-98.7%
// near-matches; first differing instruction `mov edx,[ecx]` vs base
// `mov eax,[ecx]` (register/schedule).

// 0x005f7810 / 0x005f7870 and 0x005f5c50-family Residue: target
// `mov edx,[esp+4]` vs base `mov ecx,[esp+4]` (register/schedule).

// 0x005e4990 / 0x005e50f0 / 0x005e5800 (37 B) are the same wrappers with a
// stack-resident `int zero = 0` slot (`push ecx; movb $0,[esp]`). MSVC /O2
// folds our zero local into `push 0` (77.1%, first differing instruction
// `push ecx` vs base `mov eax,[esp+8]`); register/schedule wall, left
// unannotated.

extern "C" u32 g_EP_00C9D034; // SpinTires.exe 0x00c9d034 (allocator view)
extern "C" void __stdcall FUN_005f5e30(void*, void*, void*);
extern "C" void __stdcall FUN_005f5d20(void*, void*, void*);

// FUNCTION: SpinTires.exe 0x005f7810 _Wrap5e30@8 size=23
// RELOC: 0xb DIR32 _g_EP_00C9D034
// RELOC: 0x10 REL32 _FUN_005f5e30@12
extern "C" void __stdcall Wrap5e30(void* a, void* b) {
    void* self = &g_EP_00C9D034;
    FUN_005f5e30(self, a, b);
}

// FUNCTION: SpinTires.exe 0x005f7870 _Wrap5d20@8 size=23
// RELOC: 0xb DIR32 _g_EP_00C9D034
// RELOC: 0x10 REL32 _FUN_005f5d20@12
extern "C" void __stdcall Wrap5d20(void* a, void* b) {
    void* self = &g_EP_00C9D034;
    FUN_005f5d20(self, a, b);
}

// 0x005e1380 and its ~20 siblings (59-71 B) clear a tagged-capacity buffer
// through the global allocator vtable at 0x00c9d034. Single-TU MSVC 9 emits
// `call dword ptr [0x00c9d034+0x10]` after loading EDX/ECX (79.0% at
// 0x005e1380, first differing instruction `mov edx,[0xc9d034]` vs base
// `push ecx`), whereas the LTCG backend emitted
// `mov edx,0xc9d034; mov eax,[edx+0x10]; ... call *eax`. Left unannotated.

// 0x005ef920 / 0x005fff10 (8 B): `mov eax,[eax]; shr eax,0x1f; and al,1; ret`
// read their pointer argument from EAX (LTCG custom-register input; no
// standard C++ ABI places an argument there). Left unannotated.

// ---------------------------------------------------------------------------
// Blocked x87 select family (NOT annotated; documented evidence only).
//
// These functions are hand-optimized branchless floating-point selects built
// from FCMOV, an instruction MSVC 9.0 SP1 never emits from C++ source. The
// exact target sequences are:
//   0x005ef820 (23B) min(a,b): fld a; fld b; fucomi st(1),st; fcmovnb st(1),st;
//                    fstp [esp]; fstp st(0); fld [esp]; ret
//   0x005ef840 (23B) max(a,b): same with fcmovb
//   0x005ef860 (33B) 3-way clamp: fucomi/fcmovb then fucomi/fcmovnb
//   0x005ffc70 (23B) max(a,b): same body as 0x005ef840
//   0x005ffc90 (33B) 3-way clamp: same body as 0x005ef860
//   0x005ffd30 (15B) fabs: matched (AbsF2).
//
// Exhaustive local search over source spellings (ternary in both operand
// orders, if/else forms, local temporaries, __min-style templates) and over
// flag sets (/O1, /O2, /Os, /Ox, /fp:precise, /fp:fast, /arch:SSE2) always
// produced FCOM + FNSTSW + TEST + branch (or SSE) instead of FUCOMI + FCMOV.
// The differing instruction is the FCMOV itself; it is not expressible in
// pure standard C++ with this toolchain, so these are left unannotated.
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
extern "C" void __fastcall W30DrainA_005df260(void*);
extern "C" void __fastcall W30DrainB_005de870(void*);
// FUNCTION: SpinTires.exe 0x005e1260 ?FUN_005e1260@@YIXPAX@Z size=16
// RELOC: 0x4 REL32 @FUN_005df260@4
// RELOC: 0xc REL32 @FUN_005de870@4
void __fastcall FUN_005e1260(void* self) { W30DrainA_005df260(self); W30DrainB_005de870(self); }

extern "C" void __fastcall W30DrainA_005df2d0(void*);
extern "C" void __fastcall W30DrainB_005de8e0(void*);
// FUNCTION: SpinTires.exe 0x005e1270 ?FUN_005e1270@@YIXPAX@Z size=16
// RELOC: 0x4 REL32 @FUN_005df2d0@4
// RELOC: 0xc REL32 @FUN_005de8e0@4
void __fastcall FUN_005e1270(void* self) { W30DrainA_005df2d0(self); W30DrainB_005de8e0(self); }

// FUNCTION: SpinTires.exe 0x005e12c0 _FUN_005e12c0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005e12c0(void* p) { NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005e1380 @FUN_005e1380@4 size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005e1380(GlobVec28* self) { ReleaseGlob<48>(self); }

struct W30_SBufRel_005e13c0 { void* m_ptr; int m_unused; u32 m_size; void Release(); };
// FUNCTION: SpinTires.exe 0x005e13c0 ?Release@W30_SBufRel_005e13c0@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
void W30_SBufRel_005e13c0::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((W30_SBufAlloc*)&g_exe_00c9d034)->Free(m_ptr, (m_size & 0x3fffffffu) * 12);
    }
    m_ptr = 0; m_size = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005e1400 @FUN_005e1400@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005e1400(GlobVec28* self) { ReleaseGlob<4>(self); }

// FUNCTION: SpinTires.exe 0x005e3520 @FUN_005e3520@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005e3520(GlobVec28* self) { ReleaseGlob<4>(self); }

struct RelVec_005e3850 { u32* m_first; u32 m_count; u32 m_cap; void Release(); };
// FUNCTION: SpinTires.exe 0x005e3850 ?Release@RelVec_005e3850@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
void RelVec_005e3850::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0; m_cap = 0x80000000u;
}

struct RelVec_005e3900 { u32* m_first; u32 m_count; u32 m_cap; void Release(); };
// FUNCTION: SpinTires.exe 0x005e3900 ?Release@RelVec_005e3900@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
void RelVec_005e3900::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005e3940 @FUN_005e3940@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005e3940(GlobVec28* self) { ReleaseGlob<4>(self); }

extern "C" void __cdecl FUN_005e1440();
// FUNCTION: SpinTires.exe 0x005e4080 _FUN_005e4080 size=5
// RELOC: 0x1 REL32 _FUN_005e1440
extern "C" void FUN_005e4080(void) { FUN_005e1440(); }

// FUNCTION: SpinTires.exe 0x005e5780 @FUN_005e5780@4 size=59
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x26 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005e5780(W30_WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((W30_WAlloc2*)&g_exe_00c9d034)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}

struct RelVec_005e57c0 { u32* m_first; u32 m_count; u32 m_cap; void Release(); };
// FUNCTION: SpinTires.exe 0x005e57c0 ?Release@RelVec_005e57c0@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
void RelVec_005e57c0::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005e5830 @FUN_005e5830@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005e5830(GlobVec28* self) { ReleaseGlob<4>(self); }

// FUNCTION: SpinTires.exe 0x005e6590 _FUN_005e6590 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005e6590(void* p) { NotifyTls28(p); }

struct FlagCtor_005e8960 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
extern "C" void __fastcall W30Fast_005d6d70(void*);
// FUNCTION: SpinTires.exe 0x005e8960 ?Construct@FlagCtor_005e8960@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_005d6d70@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* FlagCtor_005e8960::Construct(bool freeBlock) {
    W30Fast_005d6d70(this);
    if (freeBlock & 1) {
        FreeTlsFlag28(this);
    }
    return this;
}

extern "C" void __cdecl FUN_005e66a0();
// FUNCTION: SpinTires.exe 0x005ea450 _FUN_005ea450 size=5
// RELOC: 0x1 REL32 _FUN_005e66a0
extern "C" void FUN_005ea450(void) { FUN_005e66a0(); }

struct Pair2_005f47a0 { int m_a, m_b; };
// FUNCTION: SpinTires.exe 0x005f47a0 _FUN_005f47a0 size=33
extern "C" void __cdecl FUN_005f47a0(Pair2_005f47a0* a, Pair2_005f47a0* b) {
    int t0 = a->m_a, t1 = a->m_b;
    a->m_a = b->m_a; a->m_b = b->m_b;
    b->m_a = t0; b->m_b = t1;
}

struct TailSlot_005f4a20Vt { u8 m_pad[16]; void (__thiscall* m_slot)(void*, void*, u32); };
struct TailSlot_005f4a20 { void** m_vt; void Go(u32 pad, u32 index); };
// FUNCTION: SpinTires.exe 0x005f4a20 ?Go@TailSlot_005f4a20@@QAEXII@Z size=21
void TailSlot_005f4a20::Go(u32 pad, u32 index) {
    void (__thiscall* fn)(void*, void*, u32) = ((TailSlot_005f4a20Vt*)*(void**)this)->m_slot;
    fn(this, (void*)pad, index * 48);
}

struct Dispatch28_005f51d0 { W30_DispInner* m_p; void* m_pad[2]; void Dispatch(int a, int b); };
// FUNCTION: SpinTires.exe 0x005f51d0 ?Dispatch@Dispatch28_005f51d0@@QAEXHH@Z size=19
void Dispatch28_005f51d0::Dispatch(int a, int b) {
    void (__thiscall* fn)(void*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

struct Dispatch28_005f5300 { W30_DispInner* m_p; void* m_pad[2]; void Dispatch(int a, int b); };
// FUNCTION: SpinTires.exe 0x005f5300 ?Dispatch@Dispatch28_005f5300@@QAEXHH@Z size=19
void Dispatch28_005f5300::Dispatch(int a, int b) {
    void (__thiscall* fn)(void*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

struct ScaleFwd_005f5370 { void Forward(s32 a, s32 b); };
// FUNCTION: SpinTires.exe 0x005f5370 ?Forward@ScaleFwd_005f5370@@QAEXHH@Z size=18
void ScaleFwd_005f5370::Forward(s32 a, s32 b) { ((W30_VtFwd*)this)->slot(a, b * 64); }

struct Pair1A_005f5c10 { void* m_p; int m_one; Pair1A_005f5c10(void* p); };
// FUNCTION: SpinTires.exe 0x005f5c10 ??0Pair1A_005f5c10@@QAE@PAX@Z size=18
Pair1A_005f5c10::Pair1A_005f5c10(void* p) : m_p(p), m_one(1) {}

struct PushView_005f5ce0 { s32* m_data; int m_size; u32 m_cap; s32* Push(void* alloc, s32* item); };
DECOMP_OFFSET_ASSERT(PushView_005f5ce0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushView_005f5ce0, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x005f5ce0 ?Push@PushView_005f5ce0@@QAEPAHPAXPAH@Z size=55
s32* PushView_005f5ce0::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

struct PushView_005f5df0 { s32* m_data; int m_size; u32 m_cap; s32* Push(void* alloc, s32* item); };
DECOMP_OFFSET_ASSERT(PushView_005f5df0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushView_005f5df0, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x005f5df0 ?Push@PushView_005f5df0@@QAEPAHPAXPAH@Z size=55
s32* PushView_005f5df0::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x005f5fd0 _FUN_005f5fd0 size=70
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005f5fd0(void* p, u32 n) {
    W30_TlsAlloc2* b = (W30_TlsAlloc2*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 sz = (n * 4 + 0x7f) & 0xffffff80u;
    u32 asz = (sz + 0xf) & 0xfffffff0u;
    if ((int)sz > (int)b->m_limit || (u32)((char*)p + asz) != b->m_cur || b->m_14 == (u32)p) {
        ((exe_q::TlsAllocHelper*)b)->Alloc(p, asz);
        return;
    }
    b->m_cur = (u32)p;
}

struct BufVec28_005f7690 { void* m_data; int m_size; u32 m_cap; void ReleaseWithAlloc(void* alloc); };
// FUNCTION: SpinTires.exe 0x005f7690 ?ReleaseWithAlloc@BufVec28_005f7690@@QAEXPAX@Z size=60
void BufVec28_005f7690::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtblThis* vt = *(W30_DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 48);
    }
    m_data = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005f7750 @FUN_005f7750@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005f7750(GlobVec28* self) { ReleaseGlob<4>(self); }

// FUNCTION: SpinTires.exe 0x005f78e0 @FUN_005f78e0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005f78e0(GlobVec28* self) { ReleaseGlob<4>(self); }

// FUNCTION: SpinTires.exe 0x005f9d60 @FUN_005f9d60@4 size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005f9d60(GlobVec28* self) { ReleaseGlob<48>(self); }

// FUNCTION: SpinTires.exe 0x005f9da0 @FUN_005f9da0@4 size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005f9da0(GlobVec28* self) { ReleaseGlob<48>(self); }

// FUNCTION: SpinTires.exe 0x005f9de0 @FUN_005f9de0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005f9de0(GlobVec28* self) { ReleaseGlob<4>(self); }

// FUNCTION: SpinTires.exe 0x005f9e20 @FUN_005f9e20@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005f9e20(GlobVec28* self) { ReleaseGlob<4>(self); }

// FUNCTION: SpinTires.exe 0x005fa3d0 @FUN_005fa3d0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005fa3d0(GlobVec28* self) { ReleaseGlob<4>(self); }

struct W30_Arena105Method { void* Alloc(u32 sz); };
struct Reserve105_005fa460 {
    void* m_data;  // +0x00
    u32 m_count;   // +0x04
    u32 m_cap;     // +0x08
    void* m_tail;  // +0x0c
    u32 m_n;       // +0x10
    void* Init(u32 n);
};
DECOMP_OFFSET_ASSERT(Reserve105_005fa460, m_tail, 0x0c);
DECOMP_OFFSET_ASSERT(Reserve105_005fa460, m_n, 0x10);
// FUNCTION: SpinTires.exe 0x005fa460 ?Init@Reserve105_005fa460@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 @FUN_005a25a0@4
void* Reserve105_005fa460::Init(u32 n) {
    m_data = 0; m_count = 0; m_cap = 0x80000000u; m_n = n;
    void* p = 0;
    if (n != 0) {
        W30_AfTlsArena* a = (W30_AfTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
        u32 sz = (n * 4 + 0x7f) & ~0x7fu;
        u32 cur = a->m_cur;
        u32 next = cur + sz;
        if ((s32)sz <= (s32)a->m_limit && next <= a->m_end) {
            a->m_cur = next;
            p = (void*)cur;
        } else {
            p = ((W30_Arena105Method*)a)->Alloc(sz);
        }
    }
    m_cap = n | 0x80000000u;
    m_data = p;
    m_tail = p;
    return this;
}

struct AfDestruct143_005fa4d0 {
    void* m_data;   // +0x00
    u32 m_count;    // +0x04
    u32 m_capacity; // +0x08
    void* m_tail;   // +0x0c
    u32 m_n;        // +0x10
    void Destroy();
};
DECOMP_OFFSET_ASSERT(AfDestruct143_005fa4d0, m_n, 0x10);
// FUNCTION: SpinTires.exe 0x005fa4d0 ?Destroy@AfDestruct143_005fa4d0@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@TlsAllocHelper@exe_q@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_exe_00c9d034
// RELOC: 0x7d DIR32 _g_exe_00c9d034
void AfDestruct143_005fa4d0::Destroy() {
    void* p = m_tail;
    if (p == m_data) { m_count = 0; }
    u32 n = m_n;
    W30_AfTlsArena* a = (W30_AfTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 bytes = (n * 4 + 0x7f) & ~0x7fu;
    u32 aligned = (bytes + 0xf) & ~0xfu;
    if ((s32)bytes <= (s32)a->m_limit && (u32)p + aligned == a->m_cur && a->m_guard != (u32)p) {
        a->m_cur = (u32)p;
    } else {
        ((exe_q::TlsAllocHelper*)a)->Alloc(p, aligned);
    }
    m_count = 0;
    u32 cap = m_capacity;
    u32 own = 0x80000000u;
    if (!(cap & own)) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_capacity = own;
    m_data = 0;
}

// FUNCTION: SpinTires.exe 0x005fa580 @FUN_005fa580@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005fa580(GlobVec28* self) { ReleaseGlob<4>(self); }

// FUNCTION: SpinTires.exe 0x005faa70 @FUN_005faa70@4 size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005faa70(GlobVec28* self) { ReleaseGlob<48>(self); }

struct AfDestruct143_005fad10 {
    void* m_data;   // +0x00
    u32 m_count;    // +0x04
    u32 m_capacity; // +0x08
    void* m_tail;   // +0x0c
    u32 m_n;        // +0x10
    void Destroy();
};
DECOMP_OFFSET_ASSERT(AfDestruct143_005fad10, m_n, 0x10);
// FUNCTION: SpinTires.exe 0x005fad10 ?Destroy@AfDestruct143_005fad10@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@TlsAllocHelper@exe_q@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_exe_00c9d034
// RELOC: 0x7d DIR32 _g_exe_00c9d034
void AfDestruct143_005fad10::Destroy() {
    void* p = m_tail;
    if (p == m_data) { m_count = 0; }
    u32 n = m_n;
    W30_AfTlsArena* a = (W30_AfTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 bytes = (n * 4 + 0x7f) & ~0x7fu;
    u32 aligned = (bytes + 0xf) & ~0xfu;
    if ((s32)bytes <= (s32)a->m_limit && (u32)p + aligned == a->m_cur && a->m_guard != (u32)p) {
        a->m_cur = (u32)p;
    } else {
        ((exe_q::TlsAllocHelper*)a)->Alloc(p, aligned);
    }
    m_count = 0;
    u32 cap = m_capacity;
    u32 own = 0x80000000u;
    if (!(cap & own)) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_capacity = own;
    m_data = 0;
}

// FUNCTION: SpinTires.exe 0x005fb830 @FUN_005fb830@4 size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005fb830(GlobVec28* self) { ReleaseGlob<48>(self); }

// FUNCTION: SpinTires.exe 0x005fb870 @FUN_005fb870@4 size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005fb870(GlobVec28* self) { ReleaseGlob<48>(self); }

// FUNCTION: SpinTires.exe 0x005fc730 @FUN_005fc730@4 size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005fc730(GlobVec28* self) { ReleaseGlob<48>(self); }

// === WAVE 30 END ===

// === WAVE 31 EXACT-TWIN HARVEST (exe_p) ===
namespace w31_p {
struct AkAllocVtbl {
    u8 m_pad[0x10];
    void (__thiscall *m_free)(void*, void*, unsigned);
};
DECOMP_OFFSET_ASSERT(AkAllocVtbl, m_free, 0x10);
struct AkAlloc { AkAllocVtbl* m_vtbl; };
extern "C" AkAlloc g_AK_Alloc_00c9d034;

struct AkSub64 { void* m_data; s32 m_count; u32 m_cap; u8 m_pad[52]; };
DECOMP_SIZE_ASSERT(AkSub64, 0x40);
DECOMP_OFFSET_ASSERT(AkSub64, m_cap, 0x08);

template <unsigned InnerScale, bool RevInner, unsigned OuterScale, bool RevOuter, typename Tag>
struct AkVecVec64 {
    AkSub64* m_base;
    s32 m_count;
    u32 m_cap;
    void Clear();
};
template <unsigned InnerScale, bool RevInner, unsigned OuterScale, bool RevOuter, typename Tag>
void AkVecVec64<InnerScale, RevInner, OuterScale, RevOuter, Tag>::Clear() {
    AkSub64* base = m_base;
    s32 n = m_count - 1;
    s32 zero = 0;
    for (s32 i = n; i >= zero; --i) {
        AkSub64* s = &base[i];
        s->m_count = zero;
        if (!(s->m_cap & 0x80000000u)) {
            u32 cap = s->m_cap & 0x3fffffffu;
            g_AK_Alloc_00c9d034.m_vtbl->m_free(&g_AK_Alloc_00c9d034,
                                               s->m_data, RevInner ? InnerScale * cap : cap * InnerScale);
        }
        s->m_data = (void*)zero;
        s->m_cap = 0x80000000u;
    }
    m_count = zero;
    if (!(m_cap & 0x80000000u)) {
        u32 cap = m_cap & 0x3fffffffu;
        g_AK_Alloc_00c9d034.m_vtbl->m_free(&g_AK_Alloc_00c9d034,
                                           m_base, RevOuter ? OuterScale * cap : cap * OuterScale);
    }
    m_base = 0;
    m_cap = 0x80000000u;
}
struct W31_AkTagA {};
struct W31_AkTagB {};
} // namespace w31_p

// FUNCTION: SpinTires.exe 0x005fccb0 ?Clear@?$AkVecVec64@$03$00$0EA@$0A@UW31_AkTagA@w31_p@@@w31_p@@QAEXXZ size=139
// RELOC: 0x37 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x40 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x64 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x78 DIR32 _g_AK_Alloc_00c9d034
template void w31_p::AkVecVec64<4, true, 64, false, w31_p::W31_AkTagA>::Clear();

// FUNCTION: SpinTires.exe 0x005fcd40 ?Clear@?$AkVecVec64@$03$00$0EA@$0A@UW31_AkTagB@w31_p@@@w31_p@@QAEXXZ size=139
// RELOC: 0x37 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x40 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x64 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x78 DIR32 _g_AK_Alloc_00c9d034
template void w31_p::AkVecVec64<4, true, 64, false, w31_p::W31_AkTagB>::Clear();

// === WAVE 38 BEGIN ===
#include "exe/hk_bvh_w38.h"

// FUNCTION: SpinTires.exe 0x005f7cf0 ??$quickSortRecursive@HUCompareAabbMetric@hk_bvh_w38@@@hk_bvh_w38@@YAXPAHHHUCompareAabbMetric@0@@Z size=1200
template void hk_bvh_w38::quickSortRecursive<int, hk_bvh_w38::CompareAabbMetric>(
    int*, int, int, hk_bvh_w38::CompareAabbMetric);

// FUNCTION: SpinTires.exe 0x005f81a0 ??$quickSortRecursive@HUCompareAabbCenterAxis@hk_bvh_w38@@@hk_bvh_w38@@YAXPAHHHUCompareAabbCenterAxis@0@@Z size=1068
// RELOC: 0x08 DIR32 _g_hkHalf_00bed080 addend=0xc
// RELOC: 0x11 DIR32 _g_hkHalf_00bed080 addend=0x8
// RELOC: 0x1d DIR32 _g_hkHalf_00bed080 addend=0x4
// RELOC: 0x24 DIR32 _g_hkHalf_00bed080
// RELOC: 0x3b7 DIR32 _g_hkHalf_00bed080 addend=0xc
// RELOC: 0x3bd DIR32 _g_hkHalf_00bed080 addend=0x8
// RELOC: 0x3c3 DIR32 _g_hkHalf_00bed080 addend=0x4
// RELOC: 0x3c9 DIR32 _g_hkHalf_00bed080
// RELOC: 0x3f5 DIR32 _g_hkHalf_00bed080 addend=0xc
// RELOC: 0x3fb DIR32 _g_hkHalf_00bed080 addend=0x8
// RELOC: 0x404 DIR32 _g_hkHalf_00bed080 addend=0x4
// RELOC: 0x40a DIR32 _g_hkHalf_00bed080
template void hk_bvh_w38::quickSortRecursive<int, hk_bvh_w38::CompareAabbCenterAxis>(
    int*, int, int, hk_bvh_w38::CompareAabbCenterAxis);

// FUNCTION: SpinTires.exe 0x005f7c90 ?getNextNode@?$HkAabbTreeOps@$0A@@hk_bvh_w38@@QBEHHH@Z size=87
template int hk_bvh_w38::HkAabbTreeOps<0>::getNextNode(int, int) const;

// FUNCTION: SpinTires.exe 0x005f6100 ?eval@?$CompareAabbMetricOut@$0A@@hk_bvh_w38@@QBEIHH@Z size=505
template u32 hk_bvh_w38::CompareAabbMetricOut<0>::eval(int, int) const;

// FUNCTION: SpinTires.exe 0x005f6300 ?eval@?$CompareAabbCenterAxisOut@$0A@@hk_bvh_w38@@QBEIHH@Z size=409
// RELOC: 0xac DIR32 _g_hkHalf_00bed080
// RELOC: 0xd9 DIR32 _g_hkHalf_00bed080 addend=0x4
// RELOC: 0xed DIR32 _g_hkHalf_00bed080 addend=0x8
// RELOC: 0x101 DIR32 _g_hkHalf_00bed080 addend=0xc
template u32 hk_bvh_w38::CompareAabbCenterAxisOut<0>::eval(int, int) const;

// BLOCKED (register/schedule, 99.95122%, 703B): first differing instruction
// at +0x412 target `fld st, dword ptr [eax+0x10]; fadd st, dword ptr [esp+0x10]`
// vs base `fld st, dword ptr [esp+0x10]; fadd st, dword ptr [eax+0x10]` (the
// first lane of aExtent.setAdd4(query->m_max, aExtent)).  Commutative x87 FADD
// load order; a local-hoist operand probe dropped to 94.1%.
// FUNCTION: SpinTires.exe 0x005f4e50 ??$chooseBestChild@$0A@@hk_bvh_w38@@YGHPBUHkAabb@0@00@Z size=703
template int __stdcall hk_bvh_w38::chooseBestChild<0>(
    const hk_bvh_w38::HkAabb*, const hk_bvh_w38::HkAabb*, const hk_bvh_w38::HkAabb*);
// === WAVE 38 END ===
