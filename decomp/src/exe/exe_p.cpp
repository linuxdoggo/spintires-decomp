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
    m_a = s.x;
    m_b = s.x;
    m_c = s.x;
    m_d = s.x;
}

// Residue: target `sub esp, 0x8` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x005f4570 ?Set@SplatB@exe_p@@QAEXABUSrc4@2@@Z size=58
void SplatB::Set(const Src4& s) {
    m_a = s.y;
    m_b = s.y;
    m_c = s.y;
    m_d = s.y;
}

// Residue: target `sub esp, 0x8` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x005f45b0 ?Set@SplatC@exe_p@@QAEXABUSrc4@2@@Z size=58
void SplatC::Set(const Src4& s) {
    m_a = s.z;
    m_b = s.z;
    m_c = s.z;
    m_d = s.z;
}

// Residue: target `sub esp, 0x8` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x005f4630 ?Set@Swz1@exe_p@@QAEXABU12@@Z size=57
void Swz1::Set(const Swz1& o) {
    m_a = o.m_b;
    m_b = o.m_c;
    m_c = o.m_a;
    m_d = o.m_d;
}

// Residue: target `sub esp, 0x8` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x005f46f0 ?Set@Swz2@exe_p@@QAEXABU12@@Z size=57
void Swz2::Set(const Swz2& o) {
    m_a = o.m_c;
    m_b = o.m_a;
    m_c = o.m_b;
    m_d = o.m_c;
}

// Residue: target `sub esp, 0x8` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x005f4730 ?Set@Swz3@exe_p@@QAEXABU12@@Z size=57
void Swz3::Set(const Swz3& o) {
    m_a = o.m_b;
    m_b = o.m_c;
    m_c = o.m_a;
    m_d = o.m_c;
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
    Item48* item = m_data + m_index;
    out->m_item = item;
    out->m_vec.m_a = item->m_vec.m_a;
    out->m_vec.m_b = item->m_vec.m_b;
}

// Residue: target `sub esp, 0x8` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x005f55d0 ?Set@Mat12@exe_p@@QAEXABUF3@2@@Z size=146
void Mat12::Set(const F3& v) {
    m_f[0] = v.x;
    m_f[1] = v.x;
    m_f[2] = v.x;
    m_f[3] = v.x;
    m_f[4] = v.y;
    m_f[5] = v.y;
    m_f[6] = v.y;
    m_f[7] = v.y;
    m_f[8] = v.z;
    m_f[9] = v.z;
    m_f[10] = v.z;
    m_f[11] = v.z;
}

// Residue: target `push ecx` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x005f53b0 ?Rand4@LcgF@exe_p@@QAEXPAM@Z size=177
void LcgF::Rand4(float* out) {
    out[0] = Next();
    out[1] = Next();
    out[2] = Next();
    out[3] = Next();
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

// Residue: target `fld st, dword ptr [eax+0x10]` vs base `fld st, dword ptr [eax]` (referent).
// FUNCTION: SpinTires.exe 0x005f5770 _Split8@8 size=80
extern "C" void __stdcall Split8(const exe_p::F8* in, exe_p::F8* out) {
    float t = in->hi.x;
    out->lo.x = t + in->lo.x;
    out->lo.y = in->hi.y + in->lo.y;
    out->lo.z = in->hi.z + in->lo.z;
    out->lo.w = in->hi.w + in->lo.w;
    out->hi.x = in->hi.x - in->lo.x;
    out->hi.y = in->hi.y - in->lo.y;
    out->hi.z = in->hi.z - in->lo.z;
    out->hi.w = in->hi.w - in->lo.w;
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
