#include "exe/exe_v.h"
#include <math.h>

// ---------------------------------------------------------------------------
// Referenced globals (SpinTires.exe base 0x00400000).  SpinTires.exe has no PE
// .reloc section, so each data reference is a raw immediate pinned by the
// explicit // RELOC: lines on the owning function.
// ---------------------------------------------------------------------------
extern "C" int g_Exe_V_BF5F78;  // 0x00BF5F78
extern "C" int g_Exe_V_BF5F84;  // 0x00BF5F84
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

// Residue: target `mov edx, [esp+0x4]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x006a5710 ?Init@CtorB@exe_v@@QAEPAU12@HM@Z size=41
// RELOC: 0x22 DIR32 _g_Exe_V_BF60FC
CtorB* CtorB::Init(s32 arg, float f) {
    m_10 = f;
    m_6 = 1;
    m_8 = 0;
    m_c = arg;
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

// Residue: target `not al` vs base `not eax` (register/schedule).
// FUNCTION: SpinTires.exe 0x006ba7f0 ?IsPositive@SignCheck@exe_v@@QBE_NXZ size=11
bool SignCheck::IsPositive() const { return !(bool)(m_v >> 31); }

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

// Residue: target `sub esp, 0x8` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x006ba950 ?RotL1@Rot4@exe_v@@QAEXPBUVec4@2@@Z size=57
void Rot4::RotL1(const Vec4* p) {
    m_v.m_0 = p->m_4;
    m_v.m_4 = p->m_8;
    m_v.m_8 = p->m_c;
    m_v.m_c = p->m_0;
}

// Residue: target `sub esp, 0x8` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x006ba990 ?RotR1@Rot4@exe_v@@QAEXPBUVec4@2@@Z size=57
void Rot4::RotR1(const Vec4* p) {
    m_v.m_0 = p->m_c;
    m_v.m_4 = p->m_0;
    m_v.m_8 = p->m_4;
    m_v.m_c = p->m_8;
}

// Residue: target `sub esp, 0x8` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x006baab0 ?RotL2@Rot4@exe_v@@QAEXPBUVec4@2@@Z size=57
void Rot4::RotL2(const Vec4* p) {
    m_v.m_0 = p->m_8;
    m_v.m_4 = p->m_c;
    m_v.m_8 = p->m_0;
    m_v.m_c = p->m_4;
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

// Residue: target `mov dword ptr [eax], 0xbf605c` vs base `mov dword ptr [eax], _g_Exe_V_BF605C` (referent).
// FUNCTION: SpinTires.exe 0x006a5390 ?Init@TwoArgInit@exe_v@@QAEPAU12@HPAX@Z size=43
// RELOC: 0x1f DIR32 _g_Exe_V_BF605C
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
    m_r1.m_0 = a->m_r1.m_0 * b->m_r1.m_0;
    m_r1.m_4 = a->m_r1.m_4 * b->m_r1.m_4;
    m_r1.m_8 = a->m_r1.m_8 * b->m_r1.m_8;
    m_r1.m_c = a->m_r1.m_c * b->m_r1.m_c;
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
// Near matches kept at their best source:
//   90.5% 0x006a4050 / 0x006a4190  Twelve-word copy: the retail code bumps
//          both pointers after eight words (add ecx,0x40 / add eax,0x20) and
//          then uses small displacements; ours keeps the large displacements.
//   99.0% 0x006a46d0  Component-wise 3x4 multiply. Only the middle row differs:
//          retail starts that row from the second operand (fld [edx]; fmul
//          [eax]); MSVC canonicalises the commutative product to a*b.
//   84.3% 0x006a5510  Two-vtable initialiser. The retail code keeps the first
//          m_10 vtable store that the second one overwrites; ours drops the
//          dead store.
//   73.4% 0x006a5710  Init with float: retail loads the integer argument
//          (mov edx,[esp+4]) before the fld; ours schedules the fld first.
//   81.3% 0x006a5390  Two-argument initialiser: branch layout after the
//          conditional pointer store differs.
//   45.0% 0x006a4ca0  Row extract returning Vec4 by value: retail evaluates
//          the constructor arguments right-to-left into stack temporaries
//          before storing to the sret buffer; ours stores each field directly.
//   38.4% 0x006ba950 / 0x006ba990 / 0x006baab0  Four-float rotations: retail
//          pre-loads the source values into stack temporaries protected from
//          the aliasing stores; ours stores directly.
//   99.0% 0x006ba7f0  Sign test: retail `not al` where ours emits `not eax`
//          (byte-width boolean conversion).
//
// Unclaimed due to the frame/FP convention wall:
//   0x006a40f0 (38B) Four-word copy with an `and esp,-16` aligned frame and
//          no locals in the body; not reproducible from clean C++ here.
//   0x006a4b30 0x006a81f0 0x006aa2a0 4x4 matrix constructors built from a
//          constant table with heavy x87 spill scheduling.
//   0x006a46d0 (claimed) and the remaining large vector helpers
//          (0x006aef00, 0x006b1640, 0x006b2540, 0x006bb200) were out of the
//          time budget for this wave.
// ---------------------------------------------------------------------------
