#include "exe/exe_v.h"
#include <math.h>

// ---------------------------------------------------------------------------
// Referenced globals (SpinTires.exe base 0x00400000).  SpinTires.exe has no PE
// .reloc section, so each data reference is a raw immediate pinned by the
// explicit // RELOC: lines on the owning function.
// ---------------------------------------------------------------------------
extern "C" int g_Exe_V_BF5F78;  // 0x00BF5F78
extern "C" int g_Exe_V_BF5F6C;  // 0x00BF5F6C
extern "C" int g_Exe_V_BF5F84;  // 0x00BF5F84
extern "C" int g_Exe_V_BF6144;  // 0x00BF6144
extern "C" int g_Exe_V_BF634C;  // 0x00BF634C
extern "C" int g_Exe_V_BF60BC;  // 0x00BF60BC
extern "C" int g_Exe_V_BF5F2C;  // 0x00BF5F2C
extern "C" int g_Exe_V_BECE58;  // 0x00BECE58
extern "C" int g_Exe_V_BF60C8;  // 0x00BF60C8
extern "C" int g_Exe_V_BF60FC;  // 0x00BF60FC
extern "C" int g_Exe_V_BF5FDC;  // 0x00BF5FDC
extern "C" int g_Exe_V_BF605C;  // 0x00BF605C
extern "C" int g_Exe_V_BF6358;  // 0x00BF6358
extern "C" int g_Exe_V_BF6364;  // 0x00BF6364
extern "C" int g_Exe_V_BF6370;  // 0x00BF6370
extern "C" int g_Exe_V_BF6088;  // 0x00BF6088
extern "C" int g_Exe_V_BF6068;  // 0x00BF6068
extern "C" float g_Exe_V_BECFA0;  // 0x00BECFA0
extern "C" unsigned long g_Exe_V_CBA834;  // 0x00CBA834 (TLS index)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

namespace exe_v {

// FUNCTION: SpinTires.exe 0x006a3e10 ?GetBit0@Flags16@exe_v@@QBEHXZ size=8
int Flags16::GetBit0() const {
    return m_flags & 1;
}

// FUNCTION: SpinTires.exe 0x006a3e40 ?Set@Word0@exe_v@@QAEXH@Z size=9
// FUNCTION: SpinTires.exe 0x006a4530 ?SetB@Word0@exe_v@@QAEXH@Z size=9
// FUNCTION: SpinTires.exe 0x006a4550 ?SetC@Word0@exe_v@@QAEXH@Z size=9
void Word0::Set(s32 v) { m_v = v; }
void Word0::SetB(s32 v) { m_v = v; }
void Word0::SetC(s32 v) { m_v = v; }

// FUNCTION: SpinTires.exe 0x006a3e60 ??0VtblCtorA@exe_v@@QAE@XZ size=9
// RELOC: 0x4 DIR32 _g_Exe_V_BF5F78
VtblCtorA::VtblCtorA() { m_vt = &g_Exe_V_BF5F78; }

// FUNCTION: SpinTires.exe 0x006a3ea0 ?Clear@Zero4@exe_v@@QAEXXZ size=14
void Zero4::Clear() {
    m_a = 0;
    m_b = 0;
    m_c = 0;
    m_d = 0;
}

// FUNCTION: SpinTires.exe 0x006a3eb0 ?Set@Four4@exe_v@@QAEXHHHH@Z size=30
void Four4::Set(s32 a, s32 b, s32 c, s32 d) {
    m_a = a;
    m_b = b;
    m_c = c;
    m_d = d;
}

// Residue: target `add ecx, 0x40` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x006a4050 ?CopyTo@Mat12@exe_v@@QBEXPAUTwelve@2@@Z size=83
void Mat12::CopyTo(Twelve* out) const {
    out->m_w[0] = m_v.m_w[0];
    out->m_w[1] = m_v.m_w[1];
    out->m_w[2] = m_v.m_w[2];
    out->m_w[3] = m_v.m_w[3];
    out->m_w[4] = m_v.m_w[4];
    out->m_w[5] = m_v.m_w[5];
    out->m_w[6] = m_v.m_w[6];
    out->m_w[7] = m_v.m_w[7];
    out->m_w[8] = m_v.m_w[8];
    out->m_w[9] = m_v.m_w[9];
    out->m_w[10] = m_v.m_w[10];
    out->m_w[11] = m_v.m_w[11];
}

// Residue: target `add ecx, 0x20` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x006a4190 ?CopyTo@Mat12b@exe_v@@QBEXPAUTwelve@2@@Z size=82
void Mat12b::CopyTo(Twelve* out) const {
    out->m_w[0] = m_v.m_w[0];
    out->m_w[1] = m_v.m_w[1];
    out->m_w[2] = m_v.m_w[2];
    out->m_w[3] = m_v.m_w[3];
    out->m_w[4] = m_v.m_w[4];
    out->m_w[5] = m_v.m_w[5];
    out->m_w[6] = m_v.m_w[6];
    out->m_w[7] = m_v.m_w[7];
    out->m_w[8] = m_v.m_w[8];
    out->m_w[9] = m_v.m_w[9];
    out->m_w[10] = m_v.m_w[10];
    out->m_w[11] = m_v.m_w[11];
}

// FUNCTION: SpinTires.exe 0x006a41f0 ?Set@FloatAt10@exe_v@@QAEXM@Z size=10
void FloatAt10::Set(float v) { m_v = v; }

// FUNCTION: SpinTires.exe 0x006a42d0 ?SetBits@Bits3c@exe_v@@QAEXH@Z size=15
// FUNCTION: SpinTires.exe 0x006a42e0 ?GetBits@Bits3c@exe_v@@QBEHXZ size=9
// FUNCTION: SpinTires.exe 0x006a42f0 ?IsEmpty@Bits3c@exe_v@@QBEHXZ size=14
void Bits3c::SetBits(s32 v) { m_bits = v | 0x3f000000; }
s32 Bits3c::GetBits() const { return m_bits & 0xc0ffffff; }
int Bits3c::IsEmpty() const { return (m_bits & 0xc0ffffff) == 0; }

// FUNCTION: SpinTires.exe 0x006a4330 ?GetLow@Flags16c@exe_v@@QBEHXZ size=10
// FUNCTION: SpinTires.exe 0x006a4340 ?GetBit11@Flags16c@exe_v@@QBEHXZ size=11
int Flags16c::GetLow() const { return m_flags & 0xff; }
int Flags16c::GetBit11() const { return (m_flags >> 11) & 1; }

// FUNCTION: SpinTires.exe 0x006a4350 ?Add@Pool@exe_v@@QAEXH@Z size=10
// FUNCTION: SpinTires.exe 0x006a4360 ?Store@Pool@exe_v@@QAEXH@Z size=14
void Pool::Add(s32 v) { m_count += v; }
void Pool::Store(s32 v) { m_items[m_count] = v; }

// FUNCTION: SpinTires.exe 0x006a4380 ?Get@Mask5c@exe_v@@QBEHXZ size=9
s32 Mask5c::Get() const { return m_bits & 0xc0ffffff; }

// FUNCTION: SpinTires.exe 0x006a43c0 ?Set@U16Slot@exe_v@@QAEXG@Z size=12
void U16Slot::Set(u16 v) { m_v = v; }

// FUNCTION: SpinTires.exe 0x006a4420 ?Set@ByteSlot@exe_v@@QAEXE@Z size=9
// FUNCTION: SpinTires.exe 0x006a44d0 ?SetB@ByteSlot@exe_v@@QAEXE@Z size=9
void ByteSlot::Set(u8 v) { m_v = v; }
void ByteSlot::SetB(u8 v) { m_v = v; }

// FUNCTION: SpinTires.exe 0x006a4440 ?Set@Self16A@exe_v@@QAEPAU12@G@Z size=13
// FUNCTION: SpinTires.exe 0x006a4450 ?Set@Self16B@exe_v@@QAEPAU12@G@Z size=13
Self16A* Self16A::Set(u16 v) {
    m_v = v;
    return this;
}
Self16B* Self16B::Set(u16 v) {
    m_v = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x006a4480 ?IsSet@U16Cmp@exe_v@@QBE_NXZ size=16
bool U16Cmp::IsSet() const { return m_v != 0xffff; }

// FUNCTION: SpinTires.exe 0x006a44b0 ?Set@Self8@exe_v@@QAEPAU12@E@Z size=11
Self8* Self8::Set(u8 v) {
    m_v = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x006a44e0 ?At@Tab64@exe_v@@QAEPAUElem64@2@H@Z size=12
// FUNCTION: SpinTires.exe 0x006a44f0 ?AtB@Tab64@exe_v@@QAEPAUElem64@2@H@Z size=12
// FUNCTION: SpinTires.exe 0x006a4500 ?AtC@Tab64@exe_v@@QAEPAUElem64@2@H@Z size=12
Elem64* Tab64::At(int i) { return &m_base[i]; }
Elem64* Tab64::AtB(int i) { return &m_base[i]; }
Elem64* Tab64::AtC(int i) { return &m_base[i]; }

// FUNCTION: SpinTires.exe 0x006a4540 ?At@Elem6Tab@exe_v@@QAEPAUElem6@2@H@Z size=15
Elem6* Elem6Tab::At(int i) { return &m_base[i]; }

// FUNCTION: SpinTires.exe 0x006a4560 ?At@Elem48Tab@exe_v@@QAEPAUElem48@2@H@Z size=15
// FUNCTION: SpinTires.exe 0x006a4570 ?AtB@Elem48Tab@exe_v@@QAEPAUElem48@2@H@Z size=15
Elem48* Elem48Tab::At(int i) { return &m_base[i]; }
Elem48* Elem48Tab::AtB(int i) { return &m_base[i]; }

// FUNCTION: SpinTires.exe 0x006a45e0 ?Set@Triple3@exe_v@@QAEXHHH@Z size=23
void Triple3::Set(s32 a, s32 b, s32 c) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x006a4600 ?Init@TwoVtbl@exe_v@@QAEXXZ size=14
// RELOC: 0x3 DIR32 _g_Exe_V_BF5F2C
// RELOC: 0x9 DIR32 _g_Exe_V_BECE58
void TwoVtbl::Init() {
    m_vt2 = &g_Exe_V_BF5F2C;
    m_vt = &g_Exe_V_BECE58;
}

// FUNCTION: SpinTires.exe 0x006a4940 ??0VtblCtorB@exe_v@@QAE@XZ size=9
// RELOC: 0x4 DIR32 _g_Exe_V_BF5F84
VtblCtorB::VtblCtorB() { m_vt = &g_Exe_V_BF5F84; }

// FUNCTION: SpinTires.exe 0x006a49b0 ?At@At8@exe_v@@QAEPAUElem16@2@HH@Z size=13
Elem16* At8::At(int i, int unused) { return &m_base[i]; }

// FUNCTION: SpinTires.exe 0x006a49c0 ?GetA@FloatAt1c@exe_v@@QBEXPAM@Z size=12
// FUNCTION: SpinTires.exe 0x006a49d0 ?GetB@FloatAt1c@exe_v@@QBEXPAM@Z size=12
void FloatAt1c::GetA(float* out) const { *out = m_a; }
void FloatAt1c::GetB(float* out) const { *out = m_b; }

// FUNCTION: SpinTires.exe 0x006a52d0 ?Set@ByteAt16@exe_v@@QAEXE@Z size=10
void ByteAt16::Set(u8 v) { m_v = v; }

// FUNCTION: SpinTires.exe 0x006a5420 ?Less@Less16@exe_v@@QBE_NG@Z size=15
bool Less16::Less(u16 v) const { return m_v < v; }

// FUNCTION: SpinTires.exe 0x006a5430 ?At@Tab64b@exe_v@@QAEPAUElem64@2@G@Z size=13
// FUNCTION: SpinTires.exe 0x006a5440 ?AtB@Tab64b@exe_v@@QAEPAUElem64@2@G@Z size=13
// FUNCTION: SpinTires.exe 0x006a5450 ?AtC@Tab64b@exe_v@@QAEPAUElem64@2@G@Z size=13
// FUNCTION: SpinTires.exe 0x006a5460 ?AtD@Tab64b@exe_v@@QAEPAUElem64@2@G@Z size=13
Elem64* Tab64b::At(u16 i) { return &m_base[i]; }
Elem64* Tab64b::AtB(u16 i) { return &m_base[i]; }
Elem64* Tab64b::AtC(u16 i) { return &m_base[i]; }
Elem64* Tab64b::AtD(u16 i) { return &m_base[i]; }

// FUNCTION: SpinTires.exe 0x006a54f0 ?Set@Four3@exe_v@@QAEXHHHH@Z size=23
void Four3::Set(s32 a, s32 b, s32 c, s32 unused) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x006a55d0 ?AtA@Tab64c@exe_v@@QAEPAUElem64@2@G@Z size=14
// FUNCTION: SpinTires.exe 0x006a55e0 ?AtB@Tab64c@exe_v@@QAEPAUElem64@2@G@Z size=14
Elem64* Tab64c::AtA(u16 i) { return &m_at18[i]; }
Elem64* Tab64c::AtB(u16 i) { return &m_at08[i]; }

// FUNCTION: SpinTires.exe 0x006a55f0 ??0VtblCtorC@exe_v@@QAE@XZ size=9
// RELOC: 0x4 DIR32 _g_Exe_V_BF60BC
VtblCtorC::VtblCtorC() { m_vt = &g_Exe_V_BF60BC; }

// FUNCTION: SpinTires.exe 0x006a5670 ?Init@CtorA@exe_v@@QAEPAU12@H@Z size=34
// RELOC: 0x1b DIR32 _g_Exe_V_BF60C8
CtorA* CtorA::Init(s32 arg) {
    m_6 = 1;
    m_8 = 0;
    m_c = arg;
    m_vt = &g_Exe_V_BF60C8;
    return this;
}

// FUNCTION: SpinTires.exe 0x006a5710 ?Init@CtorB@exe_v@@QAEPAU12@HM@Z size=41
// RELOC: 0x22 DIR32 _g_Exe_V_BF60FC
CtorB* CtorB::Init(s32 arg, float f) {
    m_6 = 1;
    m_8 = 0;
    m_c = arg;
    m_10 = f;
    m_vt = &g_Exe_V_BF60FC;
    return this;
}

// FUNCTION: SpinTires.exe 0x006aa230 ?Get@U16At4@exe_v@@QBEPAGPAG@Z size=14
u16* U16At4::Get(u16* out) const { *out = m_v; return out; }

// FUNCTION: SpinTires.exe 0x006aa280 ?Set@TripleOr@exe_v@@QAEXHHH@Z size=28
void TripleOr::Set(s32 a, s32 b, s32 c) {
    m_a = a;
    m_b = b;
    m_c = c | 0x80000000;
}

// FUNCTION: SpinTires.exe 0x006aee30 ?Assign@LinkPair@exe_v@@QAEPAU12@PAU12@@Z size=18
LinkPair* LinkPair::Assign(LinkPair* p) {
    m_c = (s32)p;
    m_8 = p->m_8;
    return this;
}

// FUNCTION: SpinTires.exe 0x006aee50 ?Set@Pair2@exe_v@@QAEXHH@Z size=16
void Pair2::Set(s32 a, s32 b) {
    m_a = a;
    m_b = b;
}

// FUNCTION: SpinTires.exe 0x006af2d0 ?CopyFrom@FloatAtC@exe_v@@QAEXPAU12@@Z size=13
void FloatAtC::CopyFrom(FloatAtC* p) { m_c = p->m_c; }

// FUNCTION: SpinTires.exe 0x006afff0 ?Assign2@LinkPair@exe_v@@QAEPAU12@HH@Z size=19
LinkPair* LinkPair::Assign2(s32 a, s32 b) {
    m_c = a;
    m_8 = b;
    return this;
}

// FUNCTION: SpinTires.exe 0x006b2f70 ?Init@Init2@exe_v@@QAEXXZ size=14
void Init2::Init() {
    m_0 = 1;
    m_10 = 0;
}

// FUNCTION: SpinTires.exe 0x006b2f80 ?Init@InitBig@exe_v@@QAEPAU12@XZ size=30
InitBig* InitBig::Init() {
    m_20 = 0;
    m_22 = 0;
    m_24 = 0;
    m_28 = 0;
    m_0 = 1;
    m_10 = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x006b31a0 ?Clear@Clear3@exe_v@@QAEPAU12@XZ size=14
Clear3* Clear3::Clear() {
    m_20 = 0;
    m_24 = 0;
    m_28 = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x006b3950 ?Set@Set1c@exe_v@@QAEXH@Z size=10
void Set1c::Set(s32 v) { m_v = v; }

// FUNCTION: SpinTires.exe 0x006ba7f0 ?IsPositive@SignCheck@exe_v@@QBE_NXZ size=11
bool SignCheck::IsPositive() const {
    bool negative = !((m_v & 0x80000000u) == 0);
    return !negative;
}

// FUNCTION: SpinTires.exe 0x006ba8a0 ?Set@Self8B@exe_v@@QAEPAU12@E@Z size=11
Self8B* Self8B::Set(u8 v) {
    m_v = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x006ba8b0 ?Init@Init8000@exe_v@@QAEPAU12@XZ size=23
// FUNCTION: SpinTires.exe 0x006bb130 ?InitB@Init8000@exe_v@@QAEPAU12@XZ size=23
// FUNCTION: SpinTires.exe 0x006be120 ?InitC@Init8000@exe_v@@QAEPAU12@XZ size=23
Init8000* Init8000::Init() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
    return this;
}
Init8000* Init8000::InitB() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
    return this;
}
Init8000* Init8000::InitC() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x006ba8e0 ?At@Tab20@exe_v@@QAEPAUElem20@2@H@Z size=15
// FUNCTION: SpinTires.exe 0x006ba8f0 ?AtB@Tab20@exe_v@@QAEPAUElem20@2@H@Z size=15
Elem20* Tab20::At(int i) { return &m_base[i]; }
Elem20* Tab20::AtB(int i) { return &m_base[i]; }

// FUNCTION: SpinTires.exe 0x006ba9d0 ?Get@Mask8@exe_v@@QBEHXZ size=9
s32 Mask8::Get() const { return m_v & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x006baa00 ?Set@Float4@exe_v@@QAEXM@Z size=20
void Float4::Set(float v) {
    m_c = 0.0f;
    m_0 = v;
    m_4 = v;
    m_8 = v;
}

// ---------------------------------------------------------------------------
// Batch 2: four-float helpers, initialisers with vtable-like pointers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006b1740 ?Set@Copy4@exe_v@@QAEXPBUVec4@2@@Z size=29
Vec4::Vec4(float x, float y, float z, float w) : m_0(x), m_4(y), m_8(z), m_c(w) {}

void Copy4::Set(const Vec4* p) { m_v = *p; }

// FUNCTION: SpinTires.exe 0x006b1760 ?Sum@SumVec@exe_v@@QBEXPAUVec4@2@@Z size=41
void SumVec::Sum(Vec4* out) const {
    out->m_0 = m_hi.m_0 + m_lo.m_0;
    out->m_4 = m_hi.m_4 + m_lo.m_4;
    out->m_8 = m_hi.m_8 + m_lo.m_8;
    out->m_c = m_hi.m_c + m_lo.m_c;
}

// FUNCTION: SpinTires.exe 0x006ba950 ?RotL1@Rot4@exe_v@@QAEXPBUVec4@2@@Z size=57
void Rot4::RotL1(const Vec4* p) {
    // p may alias *this, so cache the components that are read after the
    // first store before overwriting them.
    float t0 = p->m_8;
    float t1 = p->m_c;
    float t2 = p->m_0;
    m_v.m_0 = p->m_4;
    m_v.m_4 = t0;
    m_v.m_8 = t1;
    m_v.m_c = t2;
}

// FUNCTION: SpinTires.exe 0x006ba990 ?RotR1@Rot4@exe_v@@QAEXPBUVec4@2@@Z size=57
void Rot4::RotR1(const Vec4* p) {
    float t0 = p->m_0;
    float t1 = p->m_4;
    float t2 = p->m_8;
    m_v.m_0 = p->m_c;
    m_v.m_4 = t0;
    m_v.m_8 = t1;
    m_v.m_c = t2;
}

// FUNCTION: SpinTires.exe 0x006baab0 ?RotL2@Rot4@exe_v@@QAEXPBUVec4@2@@Z size=57
void Rot4::RotL2(const Vec4* p) {
    float t0 = p->m_c;
    float t1 = p->m_0;
    float t2 = p->m_4;
    m_v.m_0 = p->m_8;
    m_v.m_4 = t0;
    m_v.m_8 = t1;
    m_v.m_c = t2;
}

// FUNCTION: SpinTires.exe 0x006beda0 ?SetAt@SetElem@exe_v@@QAEXHPBUElem16@2@@Z size=41
void SetElem::SetAt(int i, const Elem16* v) { m_elems[i + 2] = *v; }

// FUNCTION: SpinTires.exe 0x006a4ce0 ?Init@CondInit@exe_v@@QAEPAU12@H@Z size=25
// RELOC: 0x9 DIR32 _g_Exe_V_BF5FDC
CondInit* CondInit::Init(s32 p) {
    m_vt = &g_Exe_V_BF5FDC;
    if (p) {
        m_c = 0;
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x006a4d70 ?Init2@CondInit@exe_v@@QAEPAU12@H@Z size=34
// RELOC: 0x11 DIR32 _g_Exe_V_BF5FDC
CondInit* CondInit::Init2(s32 p) {
    m_6 = 1;
    m_vt = &g_Exe_V_BF5FDC;
    m_8 = 0;
    m_c = p;
    return this;
}

// FUNCTION: SpinTires.exe 0x006a5390 ?Init@TwoArgInit@exe_v@@QAEPAU12@HPAX@Z size=43
// RELOC: 0xf DIR32 _g_Exe_V_BF605C
TwoArgInit* TwoArgInit::Init(s32 a, void* b) {
    m_8 = a;
    m_vt = &g_Exe_V_BF605C;
    m_c = (s32)b;
    m_10 = b ? (s32)((u8*)b + 0x10) : 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x006ba830 ?Init@FloatObjA@exe_v@@QAEPAU12@PAX@Z size=33
// RELOC: 0xd DIR32 _g_Exe_V_BF6358
FloatObjA* FloatObjA::Init(void* p) {
    m_4 = 1.0f;
    m_vt = &g_Exe_V_BF6358;
    m_8 = 0;
    m_c = (s32)p;
    m_4 = *(float*)((u8*)p + 0x10);
    return this;
}

// FUNCTION: SpinTires.exe 0x006ba870 ?Init@FloatObjB@exe_v@@QAEPAU12@PAX@Z size=29
// RELOC: 0xd DIR32 _g_Exe_V_BF6364
FloatObjB* FloatObjB::Init(void* p) {
    m_4 = 1.0f;
    m_vt = &g_Exe_V_BF6364;
    m_8 = (s32)p;
    m_4 = *(float*)((u8*)p + 0x04);
    return this;
}

// FUNCTION: SpinTires.exe 0x006bb2b0 ?Init@CtorC@exe_v@@QAEPAU12@H@Z size=34
// RELOC: 0x1b DIR32 _g_Exe_V_BF6370
CtorC* CtorC::Init(s32 arg) {
    m_6 = 1;
    m_8 = 0;
    m_c = arg;
    m_vt = &g_Exe_V_BF6370;
    return this;
}

// Residue: target `sub esp, 0xc` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x006a4ca0 ?Get@RowExtract@exe_v@@QBE?AUVec4@2@XZ size=61
// RELOC: 0x5 DIR32 _g_Exe_V_BECFA0
Vec4 RowExtract::Get() const {
    return Vec4(m_0c, m_1c, m_2c, g_Exe_V_BECFA0);
}

// Residue: target `fld st, dword ptr [edx+0x10]` vs base `fld st, dword ptr [eax+0x10]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006a46d0 ?Mul@MulVec@exe_v@@QAEXPBU12@0@Z size=116
void MulVec::Mul(const MulVec* a, const MulVec* b) {
    m_r0.m_0 = a->m_r0.m_0 * b->m_r0.m_0;
    m_r0.m_4 = a->m_r0.m_4 * b->m_r0.m_4;
    m_r0.m_8 = a->m_r0.m_8 * b->m_r0.m_8;
    m_r0.m_c = a->m_r0.m_c * b->m_r0.m_c;
    m_r1.m_0 = b->m_r1.m_0 * a->m_r1.m_0;
    m_r1.m_4 = b->m_r1.m_4 * a->m_r1.m_4;
    m_r1.m_8 = b->m_r1.m_8 * a->m_r1.m_8;
    m_r1.m_c = b->m_r1.m_c * a->m_r1.m_c;
    m_r2.m_0 = a->m_r2.m_0 * b->m_r2.m_0;
    m_r2.m_4 = a->m_r2.m_4 * b->m_r2.m_4;
    m_r2.m_8 = a->m_r2.m_8 * b->m_r2.m_8;
    m_r2.m_c = a->m_r2.m_c * b->m_r2.m_c;
}

// FUNCTION: SpinTires.exe 0x006a48e0 ?Apply@SignApply@exe_v@@QAEXPBUVec4@2@PBH@Z size=93
void SignApply::Apply(const Vec4* v, const s32* mask) {
    m_v.m_0 = (mask[0] & 1) ? -v->m_0 : v->m_0;
    m_v.m_4 = (mask[0] & 2) ? -v->m_4 : v->m_4;
    m_v.m_8 = (mask[0] & 4) ? -v->m_8 : v->m_8;
    m_v.m_c = (mask[0] & 8) ? -v->m_c : v->m_c;
}

// Residue: target `mov dword ptr [eax+0x10], _g_Exe_V_BF5F2C` vs base `mov dword ptr [eax], _g_Exe_V_BF6088` (referent).
// FUNCTION: SpinTires.exe 0x006a5510 ?Init@MultiVtbl@exe_v@@QAEPAU12@H@Z size=61
// RELOC: 0x8 DIR32 _g_Exe_V_BF5FDC
// RELOC: 0x1a DIR32 _g_Exe_V_BF5F2C
// RELOC: 0x20 DIR32 _g_Exe_V_BF6088
// RELOC: 0x27 DIR32 _g_Exe_V_BF6068
MultiVtbl* MultiVtbl::Init(s32 p) {
    m_vt = &g_Exe_V_BF5FDC;
    if (p) {
        m_c = 0;
    }
    m_10 = (s32)&g_Exe_V_BF5F2C;
    m_vt = &g_Exe_V_BF6088;
    m_10 = (s32)&g_Exe_V_BF6068;
    if (p) {
        m_c = 7;
        m_15 = 3;
    }
    return this;
}

}  // namespace exe_v

// ---------------------------------------------------------------------------
// Free functions (extern "C" keeps the retail COFF names).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006a4390 _FUN_006a4390 size=14
extern "C" int FUN_006a4390(int a, u32 b) {
    return a + ((b >> 1) & 1);
}

// FUNCTION: SpinTires.exe 0x006a4490 _FUN_006a4490 size=13
extern "C" u16* FUN_006a4490(u16* p) { *p = 0xffff; return p; }

// FUNCTION: SpinTires.exe 0x006b36c0 _FUN_006b36c0 size=12
extern "C" int FUN_006b36c0(int n) { return 1 << n; }

// FUNCTION: SpinTires.exe 0x006be140 _FUN_006be140 size=46
extern "C" void FUN_006be140(exe_v::Elem14* p, int n) {
    if (n > 0) {
        do {
            if (p) {
                p->m_0 = 0;
                p->m_4 = 0;
                p->m_8 = 0x80000000;
            }
            p++;
        } while (--n);
    }
}

// FUNCTION: SpinTires.exe 0x006be570 _FUN_006be570@4 size=14
extern "C" u32 __stdcall FUN_006be570(u32 x) { return (x >> 1) & 0x7fff; }

// FUNCTION: SpinTires.exe 0x006be580 _FUN_006be580@4 size=10
extern "C" u32 __stdcall FUN_006be580(u32 x) { return x >> 16; }

// ---------------------------------------------------------------------------
// Free x87 helpers: absolute value (four identical VAs) and a word add.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006a3e00 _FUN_006a3e00 size=15
extern "C" float FUN_006a3e00(float x) { return fabsf(x); }
// FUNCTION: SpinTires.exe 0x006b0290 _FUN_006b0290 size=15
extern "C" float FUN_006b0290(float x) { return fabsf(x); }
// FUNCTION: SpinTires.exe 0x006b38b0 _FUN_006b38b0 size=15
extern "C" float FUN_006b38b0(float x) { return fabsf(x); }
// FUNCTION: SpinTires.exe 0x006befc0 _FUN_006befc0 size=15
extern "C" float FUN_006befc0(float x) { return fabsf(x); }

// FUNCTION: SpinTires.exe 0x006b1730 _FUN_006b1730 size=11
extern "C" int FUN_006b1730(int a, int b) { return b + a; }

// ---------------------------------------------------------------------------
// Walls and near matches (documented, never forced)
//
// FCMOV select family - MSVC 9.0 SP1 never emits FCMOV from C++ source, and
// exhaustive spellings/flags in earlier units only produced FCOM/FNSTSW/TEST
// (see exe_p.cpp). These VAs are left unannotated:
//   0x006b0250 0x006b0270 0x006b3830 0x006b3850 0x006be590 0x006be5b0
//   0x006bef80 0x006befa0 (23B float min/max each), 0x006ba800 (47B),
//   0x006bec60 0x006bed00 (158B four-float min/max each).
//
// Near matches kept at their best source (all are optimizer-schedule walls:
// the retail /GL+/LTCG build's backend performs the transformation below,
// single-TU cl.exe /c cannot be coaxed into it):
//   90.5% 0x006a4050 / 0x006a4190  Twelve-word copy: the retail code copies
//          eight words, then bumps both induction pointers (add ecx,0x40 /
//          add eax,0x20) and uses small displacements for the remaining four
//          (an 8x-unrolled 12-iteration loop). Ours keeps constant
//          displacements. Indexed, pointer and 8+4 split spellings all
//          unroll without the pointer bump.
//   99.0% 0x006a46d0  Component-wise 3x4 multiply. Only the middle row differs:
//          retail starts that row from the second operand (fld [edx]; fmul
//          [eax]); MSVC canonicalises the commutative product to load from the
//          first parameter, whichever order the source writes it in.
//   84.3% 0x006a5510  Two-vtable initialiser. The retail code keeps the first
//          m_10 vtable store that the second one overwrites; ours drops the
//          dead store. Two pointer views, a union and a casted offset all
//          still dead-store-eliminate it.
//   45.0% 0x006a4ca0  Row extract returning Vec4 by value: retail evaluates
//          the constructor arguments right-to-left into stack temporaries
//          before storing to the sret buffer; ours stores each field directly
//          (even explicit temporaries are forwarded away).
//   99.0% 0x006ba7f0  Sign test: retail `not al` where ours emits `not eax`
//          (byte-width boolean conversion); only a contrived u8 cast produces
//          the byte form.
//
// Unclaimed due to the frame/FP convention wall:
//   0x006a40f0 (38B) Four-word copy with an `and esp,-16` aligned frame and
//          no locals in the body; not reproducible from clean C++ here.
//   0x006a4b30 0x006a81f0 0x006aa2a0 4x4 matrix constructors built from a
//          constant table with heavy x87 spill scheduling.
//   0x006a46d0 (claimed); the remaining large vector helpers are handled in
//          the coverage pass below.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Coverage pass: clean standard-ABI accessors, vtable installers and small
// x87 helpers in 0x006a..0x006b.  Single-register ECX inputs are modelled with
// __fastcall (one register argument, no stack arguments); thiscall methods
// with stack arguments are members of local structs.
// ---------------------------------------------------------------------------

// u16 word getters (movw off(%ecx), %ax; ret).
// FUNCTION: SpinTires.exe 0x006a3e20 @FUN_006a3e20@4 size=5
extern "C" u16 __fastcall FUN_006a3e20(void* self) { return *(u16*)((u8*)self + 0x20); }
// FUNCTION: SpinTires.exe 0x006a3e30 @FUN_006a3e30@4 size=5
extern "C" u16 __fastcall FUN_006a3e30(void* self) { return *(u16*)((u8*)self + 0x36); }
// FUNCTION: SpinTires.exe 0x006a43b0 @FUN_006a43b0@4 size=5
extern "C" u16 __fastcall FUN_006a43b0(void* self) { return *(u16*)((u8*)self + 0x14); }

// Zero-extended word/byte getters.
// FUNCTION: SpinTires.exe 0x006a40b0 @FUN_006a40b0@4 size=5
extern "C" u32 __fastcall FUN_006a40b0(void* self) { return *(u16*)((u8*)self + 0x0c); }
// FUNCTION: SpinTires.exe 0x006a44c0 @FUN_006a44c0@4 size=4
extern "C" u32 __fastcall FUN_006a44c0(void* self) { return *(u8*)self; }
// FUNCTION: SpinTires.exe 0x006a52c0 @FUN_006a52c0@4 size=5
extern "C" u32 __fastcall FUN_006a52c0(void* self) { return *(u8*)((u8*)self + 0x16); }

// Word/dword field getters (movl off(%ecx), %eax; ret).
// FUNCTION: SpinTires.exe 0x006a4510 @FUN_006a4510@4 size=4
extern "C" u32 __fastcall FUN_006a4510(void* self) { return *(u32*)((u8*)self + 0x04); }
// FUNCTION: SpinTires.exe 0x006a5470 @FUN_006a5470@4 size=4
extern "C" u32 __fastcall FUN_006a5470(void* self) { return *(u32*)((u8*)self + 0x04); }
// FUNCTION: SpinTires.exe 0x006af2c0 @FUN_006af2c0@4 size=4
extern "C" u32 __fastcall FUN_006af2c0(void* self) { return *(u32*)((u8*)self + 0x04); }
// FUNCTION: SpinTires.exe 0x006b2650 @FUN_006b2650@4 size=4
extern "C" u32 __fastcall FUN_006b2650(void* self) { return *(u32*)((u8*)self + 0x04); }
// FUNCTION: SpinTires.exe 0x006affe0 @FUN_006affe0@4 size=4
extern "C" u32 __fastcall FUN_006affe0(void* self) { return *(u32*)((u8*)self + 0x08); }
// FUNCTION: SpinTires.exe 0x006be690 @FUN_006be690@4 size=4
extern "C" u32 __fastcall FUN_006be690(void* self) { return *(u32*)((u8*)self + 0x18); }
// FUNCTION: SpinTires.exe 0x006bef70 @FUN_006bef70@4 size=4
extern "C" u32 __fastcall FUN_006bef70(void* self) { return *(u32*)((u8*)self + 0x18); }

// Pointer-to-member accessors (leal off(%ecx), %eax; ret).
// FUNCTION: SpinTires.exe 0x006a40e0 @FUN_006a40e0@4 size=4
extern "C" void* __fastcall FUN_006a40e0(void* self) { return (u8*)self + 0x10; }
// FUNCTION: SpinTires.exe 0x006a4130 @FUN_006a4130@4 size=4
extern "C" void* __fastcall FUN_006a4130(void* self) { return (u8*)self + 0x10; }
// FUNCTION: SpinTires.exe 0x006a4150 @FUN_006a4150@4 size=4
extern "C" void* __fastcall FUN_006a4150(void* self) { return (u8*)self + 0x10; }
// FUNCTION: SpinTires.exe 0x006a4170 @FUN_006a4170@4 size=4
extern "C" void* __fastcall FUN_006a4170(void* self) { return (u8*)self + 0x10; }
// FUNCTION: SpinTires.exe 0x006a4180 @FUN_006a4180@4 size=4
extern "C" void* __fastcall FUN_006a4180(void* self) { return (u8*)self + 0x20; }
// FUNCTION: SpinTires.exe 0x006a4310 @FUN_006a4310@4 size=4
extern "C" void* __fastcall FUN_006a4310(void* self) { return (u8*)self + 0x30; }
// FUNCTION: SpinTires.exe 0x006a43d0 @FUN_006a43d0@4 size=4
extern "C" void* __fastcall FUN_006a43d0(void* self) { return (u8*)self + 0x20; }
// FUNCTION: SpinTires.exe 0x006be560 @FUN_006be560@4 size=4
extern "C" void* __fastcall FUN_006be560(void* self) { return (u8*)self + 0x30; }

// Vtable installers (movl $vt, (%ecx); ret), pinned by RELOC.
// FUNCTION: SpinTires.exe 0x006a3e50 @FUN_006a3e50@4 size=7
// RELOC: 0x2 DIR32 _g_Exe_V_BF5F78
extern "C" void __fastcall FUN_006a3e50(void* self) { *(void**)self = &g_Exe_V_BF5F78; }
// FUNCTION: SpinTires.exe 0x006a43f0 @FUN_006a43f0@4 size=7
// RELOC: 0x2 DIR32 _g_Exe_V_BF5F78
extern "C" void __fastcall FUN_006a43f0(void* self) { *(void**)self = &g_Exe_V_BF5F78; }
// FUNCTION: SpinTires.exe 0x006a4400 @FUN_006a4400@4 size=7
// RELOC: 0x2 DIR32 _g_Exe_V_BF5F6C
extern "C" void __fastcall FUN_006a4400(void* self) { *(void**)self = &g_Exe_V_BF5F6C; }
// FUNCTION: SpinTires.exe 0x006a87b0 @FUN_006a87b0@4 size=7
// RELOC: 0x2 DIR32 _g_Exe_V_BECE58
extern "C" void __fastcall FUN_006a87b0(void* self) { *(void**)self = &g_Exe_V_BECE58; }
// FUNCTION: SpinTires.exe 0x006b0400 @FUN_006b0400@4 size=7
// RELOC: 0x2 DIR32 _g_Exe_V_BECE58
extern "C" __declspec(noinline) void __fastcall FUN_006b0400(void* self) { *(void**)self = &g_Exe_V_BECE58; }
// FUNCTION: SpinTires.exe 0x006ba860 @FUN_006ba860@4 size=7
// RELOC: 0x2 DIR32 _g_Exe_V_BF634C
extern "C" void __fastcall FUN_006ba860(void* self) { *(void**)self = &g_Exe_V_BF634C; }
// FUNCTION: SpinTires.exe 0x006ba890 @FUN_006ba890@4 size=7
// RELOC: 0x2 DIR32 _g_Exe_V_BF634C
extern "C" void __fastcall FUN_006ba890(void* self) { *(void**)self = &g_Exe_V_BF634C; }
// FUNCTION: SpinTires.exe 0x006bab40 @FUN_006bab40@4 size=7
// RELOC: 0x2 DIR32 _g_Exe_V_BECE58
extern "C" void __fastcall FUN_006bab40(void* self) { *(void**)self = &g_Exe_V_BECE58; }

// Second-argument identity forwarders (movl 0x8(%esp), %eax; ret).
// FUNCTION: SpinTires.exe 0x006a4200 _FUN_006a4200 size=5
extern "C" u32 FUN_006a4200(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x006a4210 _FUN_006a4210 size=5
extern "C" u32 FUN_006a4210(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x006a4220 _FUN_006a4220 size=5
extern "C" u32 FUN_006a4220(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x006a4230 _FUN_006a4230 size=5
extern "C" u32 FUN_006a4230(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x006a4260 _FUN_006a4260 size=5
extern "C" u32 FUN_006a4260(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x006a4270 _FUN_006a4270 size=5
extern "C" u32 FUN_006a4270(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x006a43a0 _FUN_006a43a0 size=5
extern "C" u32 FUN_006a43a0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x006a43e0 _FUN_006a43e0 size=5
extern "C" u32 FUN_006a43e0(u32, u32 b) { return b; }

// stdcall three-argument first-arg identity.
// FUNCTION: SpinTires.exe 0x006a3e70 _FUN_006a3e70@12 size=7
extern "C" u32 __stdcall FUN_006a3e70(u32 a, u32, u32) { return a; }

// Bit-0 flag test and u16 increment.
// FUNCTION: SpinTires.exe 0x006a4300 @FUN_006a4300@4 size=7
extern "C" u32 __fastcall FUN_006a4300(void* self) { return *(u32*)((u8*)self + 0x3c) & 1; }
// FUNCTION: SpinTires.exe 0x006a4460 @FUN_006a4460@4 size=4
extern "C" void __fastcall FUN_006a4460(void* self) { ++*(u16*)self; }

// x87 float getter (flds 0x20(%ecx); ret).
// FUNCTION: SpinTires.exe 0x006bef60 @FUN_006bef60@4 size=4
extern "C" float __fastcall FUN_006bef60(void* self) { return *(float*)((u8*)self + 0x20); }

namespace exe_v {

// ---------------------------------------------------------------------------
// Structured initialiser: 0x006a8720 (thiscall, three stack arguments).
// ---------------------------------------------------------------------------
struct Init3_006a8720 {
    void* m_vt;       // +0x00
    u8 m_pad04[2];    // +0x04..+0x05
    u16 m_6;          // +0x06
    u32 m_8;          // +0x08
    u32 m_c;          // +0x0C
    float m_10;       // +0x10
    u16 m_14;         // +0x14
    u8 m_16;          // +0x16
    u8 m_17;          // +0x17
    u8 m_pad18[0x38]; // +0x18..+0x4F
    float m_50;       // +0x50
    float m_54;       // +0x54
    float m_58;       // +0x58
    float m_5c;       // +0x5C
    void Init(float a, u16 b, u8 c);
};
DECOMP_OFFSET_ASSERT(Init3_006a8720, m_6, 0x06);
DECOMP_OFFSET_ASSERT(Init3_006a8720, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Init3_006a8720, m_16, 0x16);
DECOMP_OFFSET_ASSERT(Init3_006a8720, m_50, 0x50);

// FUNCTION: SpinTires.exe 0x006a8720 ?Init@Init3_006a8720@exe_v@@QAEXMGE@Z size=72
// RELOC: 0x2f DIR32 _g_Exe_V_BF6144
void Init3_006a8720::Init(float a, u16 b, u8 c) {
    m_10 = a;
    m_14 = b;
    m_6 = 1;
    m_8 = 0;
    m_c = 3;
    m_vt = &g_Exe_V_BF6144;
    m_16 = c;
    m_50 = 0.0f;
    m_54 = 0.0f;
    m_58 = 0.0f;
    m_5c = 0.0f;
    m_17 = 0;
}

// ---------------------------------------------------------------------------
// Reciprocal row: 0x006aef00.
// ---------------------------------------------------------------------------
struct Row3_006aef00 {
    u8 m_pad00[0x0c];  // +0x00..+0x0B
    float m_0c;        // +0x0C
    u8 m_pad10[0x0c];  // +0x10..+0x1B
    float m_1c;        // +0x1C
    u8 m_pad20[0x0c];  // +0x20..+0x2B
    float m_2c;        // +0x2C
    void Recip(float* out) const;
};
DECOMP_OFFSET_ASSERT(Row3_006aef00, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(Row3_006aef00, m_1c, 0x1c);
DECOMP_OFFSET_ASSERT(Row3_006aef00, m_2c, 0x2c);

// FUNCTION: SpinTires.exe 0x006aef00 ?Recip@Row3_006aef00@exe_v@@QBEXPAM@Z size=86
// RELOC: 0x22 DIR32 _g_Exe_V_BECFA0
void Row3_006aef00::Recip(float* out) const {
    out[0] = 1.0f / m_0c;
    out[1] = 1.0f / m_1c;
    out[2] = 1.0f / m_2c;
    out[3] = 1.0f / g_Exe_V_BECFA0;
}

// ---------------------------------------------------------------------------
// 3x4 matrix-vector multiply and lerp.
// ---------------------------------------------------------------------------
struct Vec4_006b {
    float m_0, m_4, m_8, m_c;
    void Mul3x4(const float* m, const float* v);
    void Lerp(const Vec4_006b* a, const Vec4_006b* b, float t);
};
DECOMP_SIZE_ASSERT(Vec4_006b, 0x10);

// FUNCTION: SpinTires.exe 0x006b2540 ?Mul3x4@Vec4_006b@exe_v@@QAEXPBM0@Z size=143
void Vec4_006b::Mul3x4(const float* m, const float* v) {
    m_0 = v[0] * m[0] + v[1] * m[4] + v[2] * m[8];
    m_4 = v[1] * m[1] + v[0] * m[5] + v[2] * m[9];
    m_8 = v[2] * m[2] + v[0] * m[6] + v[1] * m[10];
    m_c = v[2] * m[3] + v[1] * m[7] + v[0] * m[11];
}

// FUNCTION: SpinTires.exe 0x006bb200 ?Lerp@Vec4_006b@exe_v@@QAEXPBU12@0M@Z size=116
void Vec4_006b::Lerp(const Vec4_006b* a, const Vec4_006b* b, float t) {
    m_0 = a->m_0 + t * (b->m_0 - a->m_0);
    m_4 = a->m_4 + t * (b->m_4 - a->m_4);
    m_8 = a->m_8 + t * (b->m_8 - a->m_8);
    m_c = a->m_c + t * (b->m_c - a->m_c);
}

}  // namespace exe_v

// FUNCTION: SpinTires.exe 0x006b1640 _FUN_006b1640 size=113
extern "C" void FUN_006b1640(float* dst, const u32* signs) {
    for (int i = 0; i < 4; ++i) {
        float v = dst[i];
        if ((signs[i] >> 31) & 1) v = -v;
        dst[i] = v;
    }
}

// ---------------------------------------------------------------------------
// TLS-backed allocation/size dispatch family (0x00cba834 TLS index, vtable
// slot +8).  One helper per dispatch shape, instantiated across the stratum.
// ---------------------------------------------------------------------------
namespace exe_v {

struct TlsVtblV {
    u8 m_pad0[4];  // +0x00..+0x03
    u8* (__thiscall *slot4)(void* holder, u32 p);  // +0x04
    void (__stdcall *slot8)(u32 p, u32 tag);  // +0x08
    u8 m_pad0c[0x24];  // +0x0C..+0x2F
    void (__thiscall *slot30)(void* holder, float* p);  // +0x30
    u8 m_pad34[0x0c];  // +0x34..+0x3F
    void (__thiscall *slot40)(void* holder, float* p);  // +0x40
};
DECOMP_OFFSET_ASSERT(TlsVtblV, slot4, 0x04);
DECOMP_OFFSET_ASSERT(TlsVtblV, slot8, 0x08);
DECOMP_OFFSET_ASSERT(TlsVtblV, slot30, 0x30);
DECOMP_OFFSET_ASSERT(TlsVtblV, slot40, 0x40);

struct TlsHolderV {
    TlsVtblV* m_vt;  // +0x00
};
DECOMP_OFFSET_ASSERT(TlsHolderV, m_vt, 0x00);

struct TlsBlockV {
    u8 m_pad00[0x2c];     // +0x00..+0x2B
    TlsHolderV* m_holder; // +0x2C
};
DECOMP_OFFSET_ASSERT(TlsBlockV, m_holder, 0x2c);

__forceinline void TlsDispatch(u32 p, u32 tag) {
    TlsBlockV* b = (TlsBlockV*)TlsGetValue(g_Exe_V_CBA834);
    b->m_holder->m_vt->slot8(p, tag);
}

template <int V>
struct VtPtr;
template <> struct VtPtr<0> { static void* Get() { return &g_Exe_V_BF5F6C; } };
template <> struct VtPtr<1> { static void* Get() { return &g_Exe_V_BF5F78; } };
template <> struct VtPtr<2> { static void* Get() { return &g_Exe_V_BECE58; } };

template <int V, u32 Tag>
__forceinline void* TlsInitTagImpl(void* self, u8 flag) {
    *(void**)self = VtPtr<V>::Get();
    if (flag & 1) {
        TlsDispatch((u32)self, Tag);
    }
    return self;
}

struct TlsInit_006a4670 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TlsInit_006a4670, m_vt, 0x00);

void* TlsInit_006a4670::Init(u8 flag) { return TlsInitTagImpl<0, 4>(this, flag); }

// Wave 34 cracked the 5 TlsInitU16::Init (50B), 4 InitCall_...::Init (49B)
// and 8 TlsDispatchU16 forwarders (35B) via the explicit int-returning
// __thiscall vtable slot view below: the TLS holder stays in ECX and the
// slot +8 pointer loads into EDX (`mov edx,[edx+8]; call edx`).
struct TlsU16HolderV {
    u8 m_pad[8];
    int (__thiscall *slot8)(void* holder, u32 p, u16 v);  // +0x08
};
DECOMP_OFFSET_ASSERT(TlsU16HolderV, slot8, 0x08);
struct TlsU16Holder { TlsU16HolderV* m_vt; };
DECOMP_OFFSET_ASSERT(TlsU16Holder, m_vt, 0x00);

__forceinline void TlsDispatchU16(u32 p) {
    TlsBlockV* b = (TlsBlockV*)TlsGetValue(g_Exe_V_CBA834);
    TlsU16Holder* h = (TlsU16Holder*)b->m_holder;
    u16 v = *(u16*)(p + 4);
    h->m_vt->slot8(h, p, v);
}

template <int V>
__forceinline void* TlsInitU16Impl(void* self, u8 flag) {
    *(void**)self = VtPtr<V>::Get();
    if (flag & 1) {
        TlsDispatchU16((u32)self);
    }
    return self;
}

struct TlsInitU16_006a4d30 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TlsInitU16_006a4d30, m_vt, 0x00);

void* TlsInitU16_006a4d30::Init(u8 flag) { return TlsInitU16Impl<2>(this, flag); }

}  // namespace exe_v

// FUNCTION: SpinTires.exe 0x006a4d00 _FUN_006a4d00 size=35
// RELOC: 0x01 DIR32 _g_Exe_V_CBA834
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006a4d00(u32 p) { exe_v::TlsDispatchU16(p); }

// FUNCTION: SpinTires.exe 0x006a4610 _FUN_006a4610 size=36
// RELOC: 0x0a DIR32 _g_Exe_V_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006a4610(u32 p) {
    if (p) exe_v::TlsDispatch(p, 4);
}

// FUNCTION: SpinTires.exe 0x006a4d30 ?Init@TlsInitU16_006a4d30@exe_v@@QAEPAXE@Z size=50
// RELOC: 0x0a DIR32 _g_Exe_V_BECE58
// RELOC: 0x11 DIR32 _g_Exe_V_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4

// FUNCTION: SpinTires.exe 0x006a4670 ?Init@TlsInit_006a4670@exe_v@@QAEPAXE@Z size=47
// RELOC: 0x0a DIR32 _g_Exe_V_BF5F6C
// RELOC: 0x11 DIR32 _g_Exe_V_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4

// FUNCTION: SpinTires.exe 0x006a8800 _FUN_006a8800 size=91
// RELOC: 0x3c DIR32 _g_Exe_V_BF6144
extern "C" u32 FUN_006a8800(u32** cursor, float a, u8 c, u16 b) {
    u32* p = *cursor;
    if (p != 0) {
        *(float*)((u8*)p + 0x10) = a;
        *(u16*)((u8*)p + 0x06) = 1;
        *(u16*)((u8*)p + 0x14) = b;
        *(u8*)((u8*)p + 0x16) = c;
        p[2] = 0;
        p[3] = 3;
        *p = (u32)&g_Exe_V_BF6144;
        *(float*)((u8*)p + 0x50) = 0.0f;
        *(float*)((u8*)p + 0x54) = 0.0f;
        *(float*)((u8*)p + 0x58) = 0.0f;
        *(float*)((u8*)p + 0x5c) = 0.0f;
        *(u8*)((u8*)p + 0x17) = 0;
    }
    *cursor += 0x18;
    return (u32)p;
}

// ---------------------------------------------------------------------------
// TLS dispatch template families (one verified shape per instruction family).
// ---------------------------------------------------------------------------
namespace exe_v {
struct TlsInit_006a46a0 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TlsInit_006a46a0, m_vt, 0x00);

struct TlsInit_006a4980 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TlsInit_006a4980, m_vt, 0x00);

struct TlsInit_006a53f0 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TlsInit_006a53f0, m_vt, 0x00);

struct TlsInit_006a5640 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TlsInit_006a5640, m_vt, 0x00);

struct TlsInit_006aa3c0 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TlsInit_006aa3c0, m_vt, 0x00);

struct TlsInit_006aee60 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TlsInit_006aee60, m_vt, 0x00);

struct TlsInit_006af050 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TlsInit_006af050, m_vt, 0x00);

struct TlsInitU16_006a56d0 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TlsInitU16_006a56d0, m_vt, 0x00);

struct TlsInitU16_006a5770 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TlsInitU16_006a5770, m_vt, 0x00);

struct TlsInitU16_006a87c0 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TlsInitU16_006a87c0, m_vt, 0x00);

struct TlsInitU16_006bb310 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TlsInitU16_006bb310, m_vt, 0x00);

}  // namespace exe_v

// FUNCTION: SpinTires.exe 0x006a46a0 ?Init@TlsInit_006a46a0@exe_v@@QAEPAXE@Z size=47
// RELOC: 0xa DIR32 _g_Exe_V_BF5F78
// RELOC: 0x11 DIR32 _g_Exe_V_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* exe_v::TlsInit_006a46a0::Init(u8 flag) { return exe_v::TlsInitTagImpl<1, 0x4>(this, flag); }

// FUNCTION: SpinTires.exe 0x006a4980 ?Init@TlsInit_006a4980@exe_v@@QAEPAXE@Z size=47
// RELOC: 0xa DIR32 _g_Exe_V_BF5F78
// RELOC: 0x11 DIR32 _g_Exe_V_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* exe_v::TlsInit_006a4980::Init(u8 flag) { return exe_v::TlsInitTagImpl<1, 0x8>(this, flag); }

// FUNCTION: SpinTires.exe 0x006a53f0 ?Init@TlsInit_006a53f0@exe_v@@QAEPAXE@Z size=47
// RELOC: 0xa DIR32 _g_Exe_V_BF5F78
// RELOC: 0x11 DIR32 _g_Exe_V_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* exe_v::TlsInit_006a53f0::Init(u8 flag) { return exe_v::TlsInitTagImpl<1, 0x8>(this, flag); }

// FUNCTION: SpinTires.exe 0x006a5640 ?Init@TlsInit_006a5640@exe_v@@QAEPAXE@Z size=47
// RELOC: 0xa DIR32 _g_Exe_V_BF5F78
// RELOC: 0x11 DIR32 _g_Exe_V_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* exe_v::TlsInit_006a5640::Init(u8 flag) { return exe_v::TlsInitTagImpl<1, 0x8>(this, flag); }

// FUNCTION: SpinTires.exe 0x006aa3c0 ?Init@TlsInit_006aa3c0@exe_v@@QAEPAXE@Z size=47
// RELOC: 0xa DIR32 _g_Exe_V_BF5F6C
// RELOC: 0x11 DIR32 _g_Exe_V_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* exe_v::TlsInit_006aa3c0::Init(u8 flag) { return exe_v::TlsInitTagImpl<0, 0x50>(this, flag); }

// FUNCTION: SpinTires.exe 0x006aee60 ?Init@TlsInit_006aee60@exe_v@@QAEPAXE@Z size=47
// RELOC: 0xa DIR32 _g_Exe_V_BF5F6C
// RELOC: 0x11 DIR32 _g_Exe_V_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* exe_v::TlsInit_006aee60::Init(u8 flag) { return exe_v::TlsInitTagImpl<0, 0x50>(this, flag); }

// FUNCTION: SpinTires.exe 0x006af050 ?Init@TlsInit_006af050@exe_v@@QAEPAXE@Z size=47
// RELOC: 0xa DIR32 _g_Exe_V_BF5F6C
// RELOC: 0x11 DIR32 _g_Exe_V_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* exe_v::TlsInit_006af050::Init(u8 flag) { return exe_v::TlsInitTagImpl<0, 0x70>(this, flag); }

// FUNCTION: SpinTires.exe 0x006a5360 _FUN_006a5360 size=35
// RELOC: 0x1 DIR32 _g_Exe_V_CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006a5360(u32 p) { exe_v::TlsDispatchU16(p); }

// FUNCTION: SpinTires.exe 0x006a5560 _FUN_006a5560 size=35
// RELOC: 0x1 DIR32 _g_Exe_V_CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006a5560(u32 p) { exe_v::TlsDispatchU16(p); }

// FUNCTION: SpinTires.exe 0x006a56a0 _FUN_006a56a0 size=35
// RELOC: 0x1 DIR32 _g_Exe_V_CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006a56a0(u32 p) { exe_v::TlsDispatchU16(p); }

// FUNCTION: SpinTires.exe 0x006a5740 _FUN_006a5740 size=35
// RELOC: 0x1 DIR32 _g_Exe_V_CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006a5740(u32 p) { exe_v::TlsDispatchU16(p); }

// FUNCTION: SpinTires.exe 0x006a8780 _FUN_006a8780 size=35
// RELOC: 0x1 DIR32 _g_Exe_V_CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006a8780(u32 p) { exe_v::TlsDispatchU16(p); }

// FUNCTION: SpinTires.exe 0x006b25d0 _FUN_006b25d0 size=35
// RELOC: 0x1 DIR32 _g_Exe_V_CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006b25d0(u32 p) { exe_v::TlsDispatchU16(p); }

// FUNCTION: SpinTires.exe 0x006bb2e0 _FUN_006bb2e0 size=35
// RELOC: 0x1 DIR32 _g_Exe_V_CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006bb2e0(u32 p) { exe_v::TlsDispatchU16(p); }

// FUNCTION: SpinTires.exe 0x006a4640 _FUN_006a4640 size=36
// RELOC: 0xa DIR32 _g_Exe_V_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006a4640(u32 p) { if (p) exe_v::TlsDispatch(p, 0x4); }

// FUNCTION: SpinTires.exe 0x006a4950 _FUN_006a4950 size=36
// RELOC: 0xa DIR32 _g_Exe_V_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006a4950(u32 p) { if (p) exe_v::TlsDispatch(p, 0x8); }

// FUNCTION: SpinTires.exe 0x006a5610 _FUN_006a5610 size=36
// RELOC: 0xa DIR32 _g_Exe_V_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006a5610(u32 p) { if (p) exe_v::TlsDispatch(p, 0x8); }

// FUNCTION: SpinTires.exe 0x006aa390 _FUN_006aa390 size=36
// RELOC: 0xa DIR32 _g_Exe_V_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006aa390(u32 p) { if (p) exe_v::TlsDispatch(p, 0x50); }

// FUNCTION: SpinTires.exe 0x006af020 _FUN_006af020 size=36
// RELOC: 0xa DIR32 _g_Exe_V_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006af020(u32 p) { if (p) exe_v::TlsDispatch(p, 0x70); }

// FUNCTION: SpinTires.exe 0x006bb350 _FUN_006bb350 size=36
// RELOC: 0xa DIR32 _g_Exe_V_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006bb350(u32 p) { if (p) exe_v::TlsDispatch(p, 0x14); }

// FUNCTION: SpinTires.exe 0x006a56d0 ?Init@TlsInitU16_006a56d0@exe_v@@QAEPAXE@Z size=50
// RELOC: 0xa DIR32 _g_Exe_V_BECE58
// RELOC: 0x11 DIR32 _g_Exe_V_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* exe_v::TlsInitU16_006a56d0::Init(u8 flag) { return exe_v::TlsInitU16Impl<2>(this, flag); }

// FUNCTION: SpinTires.exe 0x006a5770 ?Init@TlsInitU16_006a5770@exe_v@@QAEPAXE@Z size=50
// RELOC: 0xa DIR32 _g_Exe_V_BECE58
// RELOC: 0x11 DIR32 _g_Exe_V_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* exe_v::TlsInitU16_006a5770::Init(u8 flag) { return exe_v::TlsInitU16Impl<2>(this, flag); }

// FUNCTION: SpinTires.exe 0x006a87c0 ?Init@TlsInitU16_006a87c0@exe_v@@QAEPAXE@Z size=50
// RELOC: 0xa DIR32 _g_Exe_V_BECE58
// RELOC: 0x11 DIR32 _g_Exe_V_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* exe_v::TlsInitU16_006a87c0::Init(u8 flag) { return exe_v::TlsInitU16Impl<2>(this, flag); }

// FUNCTION: SpinTires.exe 0x006bb310 ?Init@TlsInitU16_006bb310@exe_v@@QAEPAXE@Z size=50
// RELOC: 0xa DIR32 _g_Exe_V_BECE58
// RELOC: 0x11 DIR32 _g_Exe_V_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* exe_v::TlsInitU16_006bb310::Init(u8 flag) { return exe_v::TlsInitU16Impl<2>(this, flag); }

// ---------------------------------------------------------------------------
// Second coverage pass: compact stdcall/thiscall helpers and dispatch thunks.
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_00593f9a(void* p);

namespace exe_v {

// 0x006a3e80 / 0x006b1620: float sign classification (thiscall, one stack arg).
struct FloatSign_006a3e80 {
    float m_v;  // +0x00
    void Classify(u32* out) const;
};
DECOMP_OFFSET_ASSERT(FloatSign_006a3e80, m_v, 0x00);

void FloatSign_006a3e80::Classify(u32* out) const { *out = (m_v > 0.0f) ? 0x0f : 0; }

struct FloatSign_006b1620 {
    float m_v;  // +0x00
    void Classify(u32* out) const;
};
DECOMP_OFFSET_ASSERT(FloatSign_006b1620, m_v, 0x00);

void FloatSign_006b1620::Classify(u32* out) const { *out = (m_v > 0.0f) ? 0x0f : 0; }

// 0x006bb0f0 / 0x006bb110: purecall vtable install + optional operator delete.
struct TlsDelete_006bb0f0 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TlsDelete_006bb0f0, m_vt, 0x00);

void* TlsDelete_006bb0f0::Init(u8 flag) {
    m_vt = &g_Exe_V_BF634C;
    if (flag & 1) FUN_00593f9a(this);
    return this;
}

// 0x006b2930 / 0x006b2970: virtual call + four-float component-wise add.
struct VecAdd_006b2930 {
    u8 m_pad00[0x18];  // +0x00..+0x17
    u32 m_obj;         // +0x18
    u8 m_pad1c[4];     // +0x1C..+0x1F
    float m_20, m_24, m_28, m_2c;  // +0x20..+0x2F
    void Add(float* v);
};
DECOMP_OFFSET_ASSERT(VecAdd_006b2930, m_obj, 0x18);
DECOMP_OFFSET_ASSERT(VecAdd_006b2930, m_20, 0x20);

void VecAdd_006b2930::Add(float* v) {
    TlsHolderV* h = (TlsHolderV*)m_obj;
    h->m_vt->slot40(h, v);
    v[0] += m_20;
    v[1] += m_24;
    v[2] += m_28;
    v[3] += m_2c;
}

}  // namespace exe_v

// FUNCTION: SpinTires.exe 0x006a3e80 ?Classify@FloatSign_006a3e80@exe_v@@QBEXPAI@Z size=32
// FUNCTION: SpinTires.exe 0x006b1620 ?Classify@FloatSign_006b1620@exe_v@@QBEXPAI@Z size=32

// FUNCTION: SpinTires.exe 0x006bb0f0 ?Init@TlsDelete_006bb0f0@exe_v@@QAEPAXE@Z size=31
// RELOC: 0x0a DIR32 _g_Exe_V_BF634C
// RELOC: 0x12 REL32 _FUN_00593f9a

// FUNCTION: SpinTires.exe 0x006b2930 ?Add@VecAdd_006b2930@exe_v@@QAEXPAM@Z size=58

// FUNCTION: SpinTires.exe 0x006b03d0 _FUN_006b03d0@4 size=20
extern "C" void __stdcall FUN_006b03d0(float* out) {
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    out[3] = 0.0f;
}

// FUNCTION: SpinTires.exe 0x006b3870 _FUN_006b3870 size=18
// RELOC: 0x5 REL32 _CIsqrt
extern "C" float __cdecl FUN_006b3870(float x) { x = sqrtf(x); return x; }

// FUNCTION: SpinTires.exe 0x006b3890 _FUN_006b3890 size=30
// RELOC: 0x5 REL32 _CIsqrt
extern "C" float __cdecl FUN_006b3890(float x) {
    x = sqrtf(x);
    return 1.0f / x;
}

// FUNCTION: SpinTires.exe 0x006a49e0 _FUN_006a49e0 size=34
// RELOC: 0x01 DIR32 _g_Exe_V_CBA834
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006a49e0(u32 p) {
    exe_v::TlsBlockV* b = (exe_v::TlsBlockV*)TlsGetValue(g_Exe_V_CBA834);
    u8* r = b->m_holder->m_vt->slot4(b->m_holder, p);
    *(u16*)(r + 4) = (u16)p;
}

// ---------------------------------------------------------------------------
// Third coverage pass: second instances of verified families, plus tiny
// constant/tail-dispatch leaves.
// ---------------------------------------------------------------------------
namespace exe_v {

struct TlsDelete_006bb110 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TlsDelete_006bb110, m_vt, 0x00);

void* TlsDelete_006bb110::Init(u8 flag) {
    m_vt = &g_Exe_V_BF634C;
    if (flag & 1) FUN_00593f9a(this);
    return this;
}

struct VecAdd_006b2970 {
    u8 m_pad00[0x18];  // +0x00..+0x17
    u32 m_obj;         // +0x18
    u8 m_pad1c[4];     // +0x1C..+0x1F
    float m_20, m_24, m_28, m_2c;  // +0x20..+0x2F
    void Add(float* v);
};
DECOMP_OFFSET_ASSERT(VecAdd_006b2970, m_obj, 0x18);
DECOMP_OFFSET_ASSERT(VecAdd_006b2970, m_20, 0x20);

void VecAdd_006b2970::Add(float* v) {
    TlsHolderV* h = (TlsHolderV*)m_obj;
    h->m_vt->slot30(h, v);
    v[0] += m_20;
    v[1] += m_24;
    v[2] += m_28;
    v[3] += m_2c;
}

// Virtual tail-dispatch thunks (one vtable slot, ECX = this).
template <int Slot>
__forceinline int VtTailImpl(void* self) {
    typedef int (__thiscall *Fn)(void*);
    void** const vt = *reinterpret_cast<void***>(self);
    return ((Fn)vt[Slot])(self);
}

}  // namespace exe_v

// FUNCTION: SpinTires.exe 0x006b2970 ?Add@VecAdd_006b2970@exe_v@@QAEXPAM@Z size=58

// FUNCTION: SpinTires.exe 0x006bb110 ?Init@TlsDelete_006bb110@exe_v@@QAEPAXE@Z size=31
// RELOC: 0x0a DIR32 _g_Exe_V_BF634C
// RELOC: 0x12 REL32 _FUN_00593f9a

// FUNCTION: SpinTires.exe 0x006a5290 _FUN_006a5290 size=34
// RELOC: 0x01 DIR32 _g_Exe_V_CBA834
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006a5290(u32 p) {
    exe_v::TlsBlockV* b = (exe_v::TlsBlockV*)TlsGetValue(g_Exe_V_CBA834);
    u8* r = b->m_holder->m_vt->slot4(b->m_holder, p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x006b03f0 _FUN_006b03f0 size=6
extern "C" u32 FUN_006b03f0() { return 8; }

// FUNCTION: SpinTires.exe 0x006a5330 _FUN_006a5330@8 size=8
extern "C" u32 __stdcall FUN_006a5330(u32, u32) { return 0x20; }

// FUNCTION: SpinTires.exe 0x006a8770 _FUN_006a8770@8 size=8
extern "C" u32 __stdcall FUN_006a8770(u32, u32) { return 0x60; }

// FUNCTION: SpinTires.exe 0x006b2260 _FUN_006b2260@8 size=8
extern "C" u32 __stdcall FUN_006b2260(u32, u32) { return 0x30; }

// FUNCTION: SpinTires.exe 0x006b22b0 _FUN_006b22b0@28 size=8
extern "C" u32 __stdcall FUN_006b22b0(u32, u32, u32, u32, u32, u32, u32) { return 2; }

// FUNCTION: SpinTires.exe 0x006b2f20 _FUN_006b2f20@4 size=5
extern "C" u32 __stdcall FUN_006b2f20(u32) { return 0; }

// FUNCTION: SpinTires.exe 0x006be680 _FUN_006be680@4 size=5
extern "C" u32 __stdcall FUN_006be680(u32) { return 0; }

// FUNCTION: SpinTires.exe 0x006af2b0 @FUN_006af2b0@4 size=7
extern "C" int __fastcall FUN_006af2b0(void* self) { return exe_v::VtTailImpl<0x2c / 4>(self); }

// FUNCTION: SpinTires.exe 0x006af2e0 @FUN_006af2e0@4 size=7
extern "C" int __fastcall FUN_006af2e0(void* self) { return exe_v::VtTailImpl<0x34 / 4>(self); }
// FUNCTION: SpinTires.exe 0x006af2f0 @FUN_006af2f0@4 size=7
extern "C" int __fastcall FUN_006af2f0(void* self) { return exe_v::VtTailImpl<0x38 / 4>(self); }
// FUNCTION: SpinTires.exe 0x006af300 @FUN_006af300@4 size=7
extern "C" int __fastcall FUN_006af300(void* self) { return exe_v::VtTailImpl<0x40 / 4>(self); }
// FUNCTION: SpinTires.exe 0x006affd0 @FUN_006affd0@4 size=7
extern "C" int __fastcall FUN_006affd0(void* self) { return exe_v::VtTailImpl<0x20 / 4>(self); }

// ---------------------------------------------------------------------------
// Fourth coverage pass: capacity-check reserve wrappers (thiscall, 1-2 stack
// args) over the global allocator FUN_005973d0.
// ---------------------------------------------------------------------------
extern "C" u8 g_Exe_V_C9D034[];  // 0x00C9D034
extern "C" s32 __cdecl FUN_005973d0(u32 alloc, void* self, s32 cap, u32 elem);

namespace exe_v {

struct Reserve_006bb150 {
    u8 m_pad00[8];  // +0x00..+0x07
    s32 m_cap;      // +0x08
    s32 Reserve(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(Reserve_006bb150, m_cap, 0x08);

s32 Reserve_006bb150::Reserve(s32 a, s32 b) {
    if ((m_cap & 0x3fffffff) < b) {
        return FUN_005973d0((u32)a, this, b, 0x14);
    }
    return 0;
}

struct Reserve_006bc910 {
    u8 m_pad00[8];  // +0x00..+0x07
    s32 m_cap;      // +0x08
    s32 Reserve(s32 b);
};
DECOMP_OFFSET_ASSERT(Reserve_006bc910, m_cap, 0x08);

s32 Reserve_006bc910::Reserve(s32 b) {
    if ((m_cap & 0x3fffffff) < b) {
        return FUN_005973d0((u32)g_Exe_V_C9D034, this, b, 0x14);
    }
    return 0;
}


struct Reserve_006beeb0 {
    u8 m_pad00[8];  // +0x00..+0x07
    s32 m_cap;      // +0x08
    s32 Reserve(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(Reserve_006beeb0, m_cap, 0x08);

s32 Reserve_006beeb0::Reserve(s32 a, s32 b) {
    if ((m_cap & 0x3fffffff) < b) {
        return FUN_005973d0((u32)a, this, b, 0x02);
    }
    return 0;
}

struct Reserve_006beee0 {
    u8 m_pad00[8];  // +0x00..+0x07
    s32 m_cap;      // +0x08
    s32 Reserve(s32 b);
};
DECOMP_OFFSET_ASSERT(Reserve_006beee0, m_cap, 0x08);

s32 Reserve_006beee0::Reserve(s32 b) {
    if ((m_cap & 0x3fffffff) < b) {
        return FUN_005973d0((u32)g_Exe_V_C9D034, this, b, 0x02);
    }
    return 0;
}

}  // namespace exe_v

// FUNCTION: SpinTires.exe 0x006bb150 ?Reserve@Reserve_006bb150@exe_v@@QAEHHH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0

// FUNCTION: SpinTires.exe 0x006beeb0 ?Reserve@Reserve_006beeb0@exe_v@@QAEHHH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0

// FUNCTION: SpinTires.exe 0x006bc910 ?Reserve@Reserve_006bc910@exe_v@@QAEHH@Z size=42
// RELOC: 0x16 DIR32 _g_Exe_V_C9D034
// RELOC: 0x1b REL32 _FUN_005973d0

// FUNCTION: SpinTires.exe 0x006beee0 ?Reserve@Reserve_006beee0@exe_v@@QAEHH@Z size=42
// RELOC: 0x16 DIR32 _g_Exe_V_C9D034
// RELOC: 0x1b REL32 _FUN_005973d0

// ---------------------------------------------------------------------------
// Fifth coverage pass: compact fastcall/stdcall/thiscall leaves.
// ---------------------------------------------------------------------------
namespace exe_v {
struct Word4_006b2f60 {
    u8 m_pad00[4];  // +0x00..+0x03
    u32 m_4;        // +0x04
    u32 Get(u32, u32) const;
};
DECOMP_OFFSET_ASSERT(Word4_006b2f60, m_4, 0x04);

u32 Word4_006b2f60::Get(u32, u32) const { return m_4; }
}  // namespace exe_v

// FUNCTION: SpinTires.exe 0x006a5310 @FUN_006a5310@4 size=9
extern "C" int __fastcall FUN_006a5310(void* self) { return *(u8*)((u8*)self + 4) == 0; }

// FUNCTION: SpinTires.exe 0x006a5320 @FUN_006a5320@4 size=11
extern "C" void* __fastcall FUN_006a5320(void* self) {
    return self ? (u8*)self + 0x10 : 0;
}

// FUNCTION: SpinTires.exe 0x006a5340 @FUN_006a5340@4 size=10
extern "C" void __fastcall FUN_006a5340(void* self) {
    void** const vt = *(void***)self;
    ((void (__thiscall *)(void*, int))vt[3])(self, -1);
}

// FUNCTION: SpinTires.exe 0x006a5600 _FUN_006a5600@8 size=10
extern "C" void __stdcall FUN_006a5600(u8* p, u32) { *p = 1; }

// FUNCTION: SpinTires.exe 0x006af320 @FUN_006af320@4 size=4
extern "C" void* __fastcall FUN_006af320(void* self) { return (u8*)self + 0x14; }

// FUNCTION: SpinTires.exe 0x006b29c0 @FUN_006b29c0@4 size=4
extern "C" void* __fastcall FUN_006b29c0(void* self) { return (u8*)self + 0x14; }

// FUNCTION: SpinTires.exe 0x006b2f60 ?Get@Word4_006b2f60@exe_v@@QBEIII@Z size=6

// ---------------------------------------------------------------------------
// Sixth coverage pass: helper-call + TLS-dispatch conditional initialisers.
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_0069c230();

namespace exe_v {

template <int Dummy>
__forceinline void* InitCallTlsImpl(void* self, u8 flag) {
    FUN_0069c230();
    if (flag & 1) {
        TlsDispatchU16((u32)self);
    }
    return self;
}

struct InitCall_006aa1f0 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(InitCall_006aa1f0, m_vt, 0x00);

void* InitCall_006aa1f0::Init(u8 flag) { return InitCallTlsImpl<0>(this, flag); }

// 0x006affb0: virtual call with three stack args, returning the first.
struct VCall3_006affb0 {
    u32 m_vt;  // +0x00
    u32 Call(u32 a, u32 b, u32 c);
};
DECOMP_OFFSET_ASSERT(VCall3_006affb0, m_vt, 0x00);

u32 VCall3_006affb0::Call(u32 a, u32 b, u32 c) {
    void** vt = *(void***)this;
    ((void (__stdcall *)(u32, u32, u32))vt[7])(a, b, c);
    return a;
}

// 0x006bb060 / 0x006bb280: two-iteration 8-byte block copy.
struct Copy16_006bb060 {
    u32 m_w[4];  // +0x00..+0x0F
    void CopyTo(u32* dst);
};
DECOMP_SIZE_ASSERT(Copy16_006bb060, 0x10);

void Copy16_006bb060::CopyTo(u32* dst) {
    u32* src = m_w;
    u32 n = 2;
    do {
        dst[0] = src[0];
        dst[1] = src[1];
        dst += 2;
        src += 2;
    } while (--n);
}

}  // namespace exe_v

// FUNCTION: SpinTires.exe 0x006aa1f0 ?Init@InitCall_006aa1f0@exe_v@@QAEPAXE@Z size=49
// RELOC: 0x04 REL32 _FUN_0069c230
// RELOC: 0x10 DIR32 _g_Exe_V_CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4

// FUNCTION: SpinTires.exe 0x006affb0 ?Call@VCall3_006affb0@exe_v@@QAEIIII@Z size=29

// FUNCTION: SpinTires.exe 0x006bb060 ?CopyTo@Copy16_006bb060@exe_v@@QAEXPAI@Z size=40

// Remaining instances of the helper-call + TLS-dispatch family.
extern "C" void __fastcall FUN_006b0400(void* self);
extern "C" void __cdecl FUN_006b9bd0();
extern "C" void __cdecl FUN_006beb50();

namespace exe_v {

struct InitCall_006b2270 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(InitCall_006b2270, m_vt, 0x00);

void* InitCall_006b2270::Init(u8 flag) {
    FUN_006b0400(this);
    if (flag & 1) TlsDispatchU16((u32)this);
    return this;
}

struct InitCall_006be520 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(InitCall_006be520, m_vt, 0x00);

void* InitCall_006be520::Init(u8 flag) {
    FUN_006b9bd0();
    if (flag & 1) TlsDispatchU16((u32)this);
    return this;
}

struct InitCall_006bef20 {
    void* m_vt;  // +0x00
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(InitCall_006bef20, m_vt, 0x00);

void* InitCall_006bef20::Init(u8 flag) {
    FUN_006beb50();
    if (flag & 1) TlsDispatchU16((u32)this);
    return this;
}

}  // namespace exe_v

// FUNCTION: SpinTires.exe 0x006b2270 ?Init@InitCall_006b2270@exe_v@@QAEPAXE@Z size=49
// RELOC: 0x04 REL32 _FUN_006b0400@4
// RELOC: 0x10 DIR32 _g_Exe_V_CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4

// FUNCTION: SpinTires.exe 0x006be520 ?Init@InitCall_006be520@exe_v@@QAEPAXE@Z size=49
// RELOC: 0x04 REL32 _FUN_006b9bd0
// RELOC: 0x10 DIR32 _g_Exe_V_CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4

// FUNCTION: SpinTires.exe 0x006bef20 ?Init@InitCall_006bef20@exe_v@@QAEPAXE@Z size=49
// RELOC: 0x04 REL32 _FUN_006beb50
// RELOC: 0x10 DIR32 _g_Exe_V_CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4

// ---------------------------------------------------------------------------
// Seventh coverage pass: TLS slot-4 size dispatch and clean comparison/copy
// helpers.
// ---------------------------------------------------------------------------
namespace exe_v {

// 0x006a3ed0: four-component >= comparison producing an 8|4|2|1 mask.
struct Cmp4_006a3ed0 {
    s32 m_0, m_4, m_8, m_c;
    void Compare(const Cmp4_006a3ed0* other, u32* out) const;
};
DECOMP_SIZE_ASSERT(Cmp4_006a3ed0, 0x10);

void Cmp4_006a3ed0::Compare(const Cmp4_006a3ed0* other, u32* out) const {
    u32 mask = 0;
    mask |= ((s32)(m_c >= other->m_c) - 1) & 8;
    mask |= ((s32)(m_8 >= other->m_8) - 1) & 4;
    mask |= ((s32)(m_4 >= other->m_4) - 1) & 2;
    mask |= (s32)(m_0 < other->m_0);
    *out = mask;
}

// 0x006a3f80 / 0x006a3fb0: widen four u16 words into four u32 words.
struct Widen4_006a3f80 {
    u32 m_w[4];
    void Widen(const u16* src);
};
DECOMP_SIZE_ASSERT(Widen4_006a3f80, 0x10);

void Widen4_006a3f80::Widen(const u16* src) {
    struct __declspec(align(16)) Tmp { u32 w[4]; } tmp;
    tmp.w[0] = src[0];
    tmp.w[1] = src[1];
    tmp.w[2] = src[2];
    tmp.w[3] = src[3];
    m_w[0] = tmp.w[0];
    m_w[1] = tmp.w[1];
    m_w[2] = tmp.w[2];
    m_w[3] = tmp.w[3];
}

struct Widen4_006a3fb0 {
    u32 m_w[4];
    void Widen(const u16* src);
};
DECOMP_SIZE_ASSERT(Widen4_006a3fb0, 0x10);

void Widen4_006a3fb0::Widen(const u16* src) {
    struct __declspec(align(16)) Tmp { u32 w[4]; } tmp;
    tmp.w[0] = src[0];
    tmp.w[1] = src[1];
    tmp.w[2] = src[2];
    tmp.w[3] = src[3];
    m_w[0] = tmp.w[0];
    m_w[1] = tmp.w[1];
    m_w[2] = tmp.w[2];
    m_w[3] = tmp.w[3];
}

// 0x006befd0: bounded virtual size fetch.
struct Bounded_006befd0 {
    u8 m_pad00[0x18];  // +0x00..+0x17
    u32 m_obj;         // +0x18
    u32 m_size;        // +0x1C
    u32 Get(u32 p);
};
DECOMP_OFFSET_ASSERT(Bounded_006befd0, m_obj, 0x18);
DECOMP_OFFSET_ASSERT(Bounded_006befd0, m_size, 0x1c);

u32 Bounded_006befd0::Get(u32 p) {
    struct V {
        u8 pad[0x14];
        u32 (__stdcall *slot14)(u32, u32);
    };
    u32 r = ((V*)(*(u32*)m_obj))->slot14(p, 0x100);
    if (r <= 0x100) {
        m_size = r;
        return 0x30;
    }
    return 0xffffffffu;
}

}  // namespace exe_v

// FUNCTION: SpinTires.exe 0x006b3160 _FUN_006b3160 size=31
// RELOC: 0x01 DIR32 _g_Exe_V_CBA834
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_006b3160(u32 p) {
    exe_v::TlsBlockV* b = (exe_v::TlsBlockV*)TlsGetValue(g_Exe_V_CBA834);
    b->m_holder->m_vt->slot4(b->m_holder, p << 5);
}

// FUNCTION: SpinTires.exe 0x006a3ed0 ?Compare@Cmp4_006a3ed0@exe_v@@QBEXPBU12@PAI@Z size=77
// FUNCTION: SpinTires.exe 0x006a3f80 ?Widen@Widen4_006a3f80@exe_v@@QAEXPBG@Z size=48
// FUNCTION: SpinTires.exe 0x006a3fb0 ?Widen@Widen4_006a3fb0@exe_v@@QAEXPBG@Z size=49
// FUNCTION: SpinTires.exe 0x006befd0 ?Get@Bounded_006befd0@exe_v@@QAEII@Z size=49

// ---------------------------------------------------------------------------
// Eighth coverage pass: nested-pointer tail jumps and mixed-arg virtual call.
// ---------------------------------------------------------------------------
namespace exe_v {

template <int Slot>
__forceinline void VtTailIndirect(void* self) {
    void* obj = *(void**)((u8*)self + 0x18);
    void** const vt = *(void***)obj;
    ((void (__thiscall *)(void*))vt[Slot])(obj);
}

struct VCallF_006bf010 {
    u8 m_pad00[0x18];  // +0x00..+0x17
    u32 m_obj;         // +0x18
    void Call(u32 b, float a, u32 c);
};
DECOMP_OFFSET_ASSERT(VCallF_006bf010, m_obj, 0x18);

void VCallF_006bf010::Call(u32 b, float a, u32 c) {
    struct V {
        u8 pad[0x18];
        void (__stdcall *slot18)(u32, float, u32);
    };
    ((V*)(*(u32*)m_obj))->slot18(b, a, c);
}

}  // namespace exe_v

// FUNCTION: SpinTires.exe 0x006af310 @FUN_006af310@4 size=10
extern "C" void __fastcall FUN_006af310(void* self) { exe_v::VtTailIndirect<0x28 / 4>(self); }

// FUNCTION: SpinTires.exe 0x006b29b0 @FUN_006b29b0@4 size=10
extern "C" void __fastcall FUN_006b29b0(void* self) { exe_v::VtTailIndirect<0x28 / 4>(self); }

// FUNCTION: SpinTires.exe 0x006bf010 ?Call@VCallF_006bf010@exe_v@@QAEXIMI@Z size=31

// ---------------------------------------------------------------------------
// Ninth coverage pass: two-stage vtable install + TLS dispatch (76B).
// ---------------------------------------------------------------------------
extern "C" int g_Exe_V_BF5F4C;  // 0x00BF5F4C
extern "C" void __cdecl FUN_005953e0();

namespace exe_v {

struct InitTwoVtbl_006b0090 {
    void* m_vt;   // +0x00
    u8 m_pad04[0x10];  // +0x04..+0x13
    void* m_14;   // +0x14
    void* m_18;   // +0x18
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(InitTwoVtbl_006b0090, m_14, 0x14);
DECOMP_OFFSET_ASSERT(InitTwoVtbl_006b0090, m_18, 0x18);

void* InitTwoVtbl_006b0090::Init(u8 flag) {
    m_14 = &g_Exe_V_BF5F4C;
    void* obj = m_18;
    if (obj) {
        FUN_005953e0();
    }
    m_14 = &g_Exe_V_BF5F2C;
    m_vt = &g_Exe_V_BECE58;
    if (flag & 1) TlsDispatchU16((u32)this);
    return this;
}

}  // namespace exe_v

// FUNCTION: SpinTires.exe 0x006b0090 ?Init@InitTwoVtbl_006b0090@exe_v@@QAEPAXE@Z size=76
// RELOC: 0x09 DIR32 _g_Exe_V_BF5F4C
// RELOC: 0x12 REL32 _FUN_005953E0
// RELOC: 0x1e DIR32 _g_Exe_V_BF5F2C
// RELOC: 0x24 DIR32 _g_Exe_V_BECE58
// RELOC: 0x2b DIR32 _g_Exe_V_CBA834
// RELOC: 0x32 DIR32 __imp__TlsGetValue@4

namespace exe_v {
struct InitTwoVtbl_006b2600 {
    void* m_vt;        // +0x00
    u8 m_pad04[0x10];  // +0x04..+0x13
    void* m_14;        // +0x14
    void* m_18;        // +0x18
    void* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(InitTwoVtbl_006b2600, m_14, 0x14);
DECOMP_OFFSET_ASSERT(InitTwoVtbl_006b2600, m_18, 0x18);

void* InitTwoVtbl_006b2600::Init(u8 flag) {
    m_14 = &g_Exe_V_BF5F4C;
    void* obj = m_18;
    if (obj) FUN_005953e0();
    m_14 = &g_Exe_V_BF5F2C;
    m_vt = &g_Exe_V_BECE58;
    if (flag & 1) TlsDispatchU16((u32)this);
    return this;
}
}  // namespace exe_v

// FUNCTION: SpinTires.exe 0x006b2600 ?Init@InitTwoVtbl_006b2600@exe_v@@QAEPAXE@Z size=76
// RELOC: 0x09 DIR32 _g_Exe_V_BF5F4C
// RELOC: 0x12 REL32 _FUN_005953E0
// RELOC: 0x1e DIR32 _g_Exe_V_BF5F2C
// RELOC: 0x24 DIR32 _g_Exe_V_BECE58
// RELOC: 0x2b DIR32 _g_Exe_V_CBA834
// RELOC: 0x32 DIR32 __imp__TlsGetValue@4

// ---------------------------------------------------------------------------
// Coverage-pass wall notes (exact first differing instruction + taxonomy).
// All of these are clean C++ source kept at their best-known shape; none are
// forced with asm, volatile carriers, or byte arrays.
// ---------------------------------------------------------------------------
//   40.9% 0x006a8720  Register/schedule: target groups integer stores in ecx
//          (`mov [eax+0x6],cx` ... `xor ecx,ecx`) before the `fldz` broadcast;
//          single-TU cl.exe interleaves the float stores at +0x50..+0x5c.
//   50.7% 0x006aef00  FP/frame convention: target has `and esp,-16; sub esp,0x10`
//          and spills four float operands through `[esp]` before `fdivrp st(2)`;
//          single-TU cl.exe computes the divisions directly from the fields.
//   47.4% 0x006b2540  FP/frame convention: target spills `v[0..2]` into `[esp]`
//          (`fstps (%esp)` / `fstps 0x10(%esp)`) before the 3x4 x87 product;
//          ours uses in-place `flds [edx+..]; fmul [eax+..]`.
//   33.7% 0x006bb200  FP/frame convention: `push ebp; and esp,-16; sub esp,0x20`
//          with four `fstps [esp+0x10..0x1c]` difference spills; ours computes
//          each lerp term directly without the aligned spill frame.
//   43.5% 0x006b1640  LTCG/register idiom: target extracts the sign bit via
//          `shr reg,0x1f; test al,0x1; je`, while MSVC9 folds the `(s>>31)&1`
//          spelling to `test dword ptr [ecx],0x80000000; je`.
//   65.6% 0x006a4d00 + 7 clones (0x006a5360, 0x006a5560, 0x006a56a0,
//          0x006a5740, 0x006a8780, 0x006b25d0, 0x006bb2e0)
//          Register/schedule: target saves esi (`push esi; mov esi,[esp+8]`)
//          and uses `movzx esi,word ptr [eax+4]`; ours omits the callee-save
//          and uses `movzx ecx,word ptr [eax+4]`.
//   99.4% 0x006a4d30 + 4 clones; 99.4% 0x006aa1f0 + 3 clones;
//          98.8% 0x006befd0;
//          98.0% 0x006a5340; 96.7% 5 vtable tail thunks;
//          95.0% 0x006af310/0x006b29b0
//          Register/schedule residue: `mov ecx,[edx+8]; call ecx` vs target
//          `mov edx,[edx+8]; call edx` (and the analogous one-register swap in
//          the nested-pointer and slot-4 dispatch clones).
//   51.5% 0x006a8800  Register/schedule: target issues `fldz` then delays the
//          four `fst/fstp [eax+0x50..0x5c]` until after all integer stores;
//          ours emits the float zero stores immediately after `fldz`.
//   62.9% 0x006a3e80 / 62.8% 0x006b1620
//          Register/schedule: target loads `out` into eax before `jp` and uses
//          ecx for the 0x0f/0 constants; ours loads `out` into a scratch after
//          `jp` and uses eax for the constants.
//   74.2% 0x006affb0 / 70.2% 0x006bf010 / 76.4% 0x006bb060 / 0x006bb280
//          Register/schedule: argument-load ordering and the LTCG pointer-
//          difference strength reduction (`sub ecx,eax; mov [ecx+eax]`) that
//          single-TU cl.exe emits as two induction pointers.
//   91.8% 0x006a3ed0  Register/schedule: target loads `out` at the tail
//          (`mov eax,[esp+4]` after `pop esi`), ours loads it at `[esp+0x10]`
//          before the last comparison.
//   84.0% 0x006a3f80 / 80.8% 0x006a3fb0 / 84.6% 0x006b0090 + 0x006b2600
//          Register/schedule store-order residue inside the aligned/LTCG
//          frame; instruction multisets and relocations agree.
// ---------------------------------------------------------------------------




// ===========================================================================
// Wave 31 exact-twin harvest (28 functions, 283 B): residual byte-identical
// copies of already-matched templates from earlier exe units.  Every data
// reference is pinned with an explicit RELOC derived from the target bytes.
// ===========================================================================

extern "C" unsigned long _g_EJ_Alloc_c9d034;      // 0x00c9d034
extern "C" unsigned long _g_S_Allocator_c9d034;   // 0x00c9d034
extern "C" void _FUN_00597460(void*, void*, int);
extern "C" void __fastcall FUN_006aa1f0(void* self);
extern "C" void __fastcall FUN_006bef20(void* self);

// Family: fastcall identity (14 sites, 3 B).
// FUNCTION: SpinTires.exe 0x006a40c0 @FUN_006a40c0@4 size=3
extern "C" void* __fastcall FUN_006a40c0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x006a40d0 @FUN_006a40d0@4 size=3
extern "C" void* __fastcall FUN_006a40d0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x006a4120 @FUN_006a4120@4 size=3
extern "C" void* __fastcall FUN_006a4120(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x006a4140 @FUN_006a4140@4 size=3
extern "C" void* __fastcall FUN_006a4140(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x006a4160 @FUN_006a4160@4 size=3
extern "C" void* __fastcall FUN_006a4160(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x006a4320 @FUN_006a4320@4 size=3
extern "C" void* __fastcall FUN_006a4320(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x006a4410 @FUN_006a4410@4 size=3
extern "C" void* __fastcall FUN_006a4410(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x006a4430 @FUN_006a4430@4 size=3
extern "C" void* __fastcall FUN_006a4430(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x006a4470 @FUN_006a4470@4 size=3
extern "C" void* __fastcall FUN_006a4470(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x006a44a0 @FUN_006a44a0@4 size=3
extern "C" void* __fastcall FUN_006a44a0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x006a4520 @FUN_006a4520@4 size=3
extern "C" void* __fastcall FUN_006a4520(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x006aee20 @FUN_006aee20@4 size=3
extern "C" void* __fastcall FUN_006aee20(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x006aff90 @FUN_006aff90@4 size=3
extern "C" void* __fastcall FUN_006aff90(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x006affa0 @FUN_006affa0@4 size=3
extern "C" void* __fastcall FUN_006affa0(void* self) { return self; }

// Family: fastcall first-pointer load (2 sites, 3 B).
// FUNCTION: SpinTires.exe 0x006a4370 @FUN_006a4370@4 size=3
extern "C" void* __fastcall FUN_006a4370(void* self) { return *(void**)self; }
// FUNCTION: SpinTires.exe 0x006a4580 @FUN_006a4580@4 size=3
extern "C" void* __fastcall FUN_006a4580(void* self) { return *(void**)self; }

// Family: empty / stdcall-empty / zero constant (5 sites, 1-3 B).
// FUNCTION: SpinTires.exe 0x006b2660 _FUN_006b2660 size=1
extern "C" void FUN_006b2660(void) {}
// FUNCTION: SpinTires.exe 0x006b31b0 _FUN_006b31b0 size=1
extern "C" void FUN_006b31b0(void) {}
// FUNCTION: SpinTires.exe 0x006ba8d0 _FUN_006ba8d0 size=1
extern "C" void FUN_006ba8d0(void) {}
// FUNCTION: SpinTires.exe 0x006b3940 _FUN_006b3940@4 size=3
extern "C" void __stdcall FUN_006b3940(void* a) {}
// FUNCTION: SpinTires.exe 0x006be5d0 _FUN_006be5d0 size=3
extern "C" s32 __cdecl FUN_006be5d0(void) { return 0; }

// Family: multiple-inheritance this-adjustor thunks (2 sites, 8 B).
// Each shifts `this` past the first virtual base before tail-jumping.

template<u32 Off> struct W31V_AdjBaseA { char m_pad[Off - 4]; virtual void Method(); };
template<u32 Off> struct W31V_AdjBaseB { virtual void Method(); };

// FUNCTION: SpinTires.exe 0x006a5350 ?Method@W31V_Adj_006a5350@@WBA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@W31V_Adj_006a5350@@UAEXXZ
struct W31V_Adj_006a5350 : W31V_AdjBaseA<16>, W31V_AdjBaseB<16> {
    void Method();
};
void W31V_Adj_006a5350::Method() { FUN_006aa1f0(this); }
W31V_Adj_006a5350 g_W31V_Adj_006a5350;

// FUNCTION: SpinTires.exe 0x006bef10 ?Method@W31V_Adj_006bef10@@WBA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@W31V_Adj_006bef10@@UAEXXZ
struct W31V_Adj_006bef10 : W31V_AdjBaseA<16>, W31V_AdjBaseB<16> {
    void Method();
};
void W31V_Adj_006bef10::Method() { FUN_006bef20(this); }
W31V_Adj_006bef10 g_W31V_Adj_006bef10;


// Family: 16-byte quad copy-out (1 site, 30 B, ret 4).
namespace w31v {
struct Quad16 { u32 m0, m1, m2, m3; };
DECOMP_SIZE_ASSERT(Quad16, 16);
struct Quad16Out_6b02b0 {
    u8 m_pad[0x20];     // +0x00
    Quad16 m_value;     // +0x20
    void CopyTo(Quad16* out) const;
};
DECOMP_OFFSET_ASSERT(Quad16Out_6b02b0, m_value, 0x20);
}
// FUNCTION: SpinTires.exe 0x006b02b0 ?CopyTo@Quad16Out_6b02b0@w31v@@QBEXPAUQuad16@2@@Z size=30
void w31v::Quad16Out_6b02b0::CopyTo(Quad16* out) const { *out = m_value; }


// Family: 16-stride slot push, with and without caller-supplied allocator.
namespace w31v {
struct PushSlot16A {
    u8* m_first;    // +0x00
    int m_count;    // +0x04
    u32 m_cap;      // +0x08
    u8* Push(void* alloc);
};
struct PushSlot16G {
    u8* m_first;    // +0x00
    int m_count;    // +0x04
    u32 m_cap;      // +0x08
    u8* Push();
};
DECOMP_OFFSET_ASSERT(PushSlot16A, m_cap, 0x08);
DECOMP_OFFSET_ASSERT(PushSlot16G, m_cap, 0x08);
}
// FUNCTION: SpinTires.exe 0x006b2670 ?Push@PushSlot16A@w31v@@QAEPAEPAX@Z size=50
// RELOC: 0x19 REL32 __FUN_00597460
u8* w31v::PushSlot16A::Push(void* alloc) {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        _FUN_00597460(alloc, this, 16);
    }
    u8* p = m_first + m_count * 16;
    ++m_count;
    return p;
}

// FUNCTION: SpinTires.exe 0x006b26b0 ?Push@PushSlot16G@w31v@@QAEPAEXZ size=48
// RELOC: 0x14 DIR32 __g_S_Allocator_c9d034
// RELOC: 0x19 REL32 __FUN_00597460
u8* w31v::PushSlot16G::Push() {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        _FUN_00597460(&_g_S_Allocator_c9d034, this, 16);
    }
    u8* p = m_first + m_count * 16;
    ++m_count;
    return p;
}


// Family: vtable slot-4 tail forward with scaled index (1 site, 22 B).
namespace w31v {
struct ScaleVt_6ba9e0 {
    void* m_pad[4];     // +0x00..+0x0f
    void (__thiscall* m_fn)(void*, int, int);   // +0x10
};
DECOMP_OFFSET_ASSERT(ScaleVt_6ba9e0, m_fn, 0x10);
struct Scale_6ba9e0 {
    ScaleVt_6ba9e0* m_vt;   // +0x00
    void Forward(int a, int b);
};
}
// FUNCTION: SpinTires.exe 0x006ba9e0 ?Forward@Scale_6ba9e0@w31v@@QAEXHH@Z size=22
void w31v::Scale_6ba9e0::Forward(int a, int b) { m_vt->m_fn(this, a, b * 20); }


// Family: vector release against global allocator (1 site, 60 B).
namespace w31v {
struct AllocEJ {
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual void Deallocate(void* p, u32 bytes);
};
struct RelVec_6be0e0 {
    u32* m_first;   // +0x00
    u32 m_count;    // +0x04
    u32 m_cap;      // +0x08
    void Release();
};
DECOMP_OFFSET_ASSERT(RelVec_6be0e0, m_cap, 0x08);
}
// FUNCTION: SpinTires.exe 0x006be0e0 ?Release@RelVec_6be0e0@w31v@@QAEXXZ size=60
// RELOC: 0x13 DIR32 __g_EJ_Alloc_c9d034
// RELOC: 0x27 DIR32 __g_EJ_Alloc_c9d034
void w31v::RelVec_6be0e0::Release() {
    u32 cap = m_cap; m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((w31v::AllocEJ*)&_g_EJ_Alloc_c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 16);
    }
    m_first = 0; m_cap = 0x80000000u;
}


// ---------------------------------------------------------------------------
// Wave 31 harvest notes: claimed 28/28 candidates at 100.0% MATCH (283 B
// exact); 0 skips.  Every DIR32/REL32 is pinned from the target byte stream.
// ---------------------------------------------------------------------------
