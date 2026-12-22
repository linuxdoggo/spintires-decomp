#include "exe/exe_z.h"

#include <math.h>
#include <string.h>

// Data addresses referenced as raw immediates in the target (no PE .reloc).
extern "C" s32 g_exe_00bf5f2c;  // SpinTires.exe 0x00bf5f2c
extern "C" s32 g_exe_00bece58;  // SpinTires.exe 0x00bece58

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00720000..0x0073ffff leaves (unit exe/exe_z).
// The exe has no PE .reloc section; data references are pinned with explicit
// // RELOC: annotations next to their // FUNCTION: line.
// ---------------------------------------------------------------------------

namespace exe_z {

// FUNCTION: SpinTires.exe 0x007363c0 ?Clear@Obj04A@exe_z@@QAEXXZ size=8
void Obj04A::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x0073bc10 ?Clear@Obj04B@exe_z@@QAEXXZ size=8
void Obj04B::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x0073b7e0 ?Scale64@exe_z@@YAHH@Z size=8
int Scale64(int value) {
    return value << 6;
}

// FUNCTION: SpinTires.exe 0x0073bad0 ?GetScaled@Obj02@exe_z@@QBEHXZ size=8
int Obj02::GetScaled() const {
    return m_count << 6;
}

// FUNCTION: SpinTires.exe 0x00731350 ?GetAt@ObjCount8@exe_z@@QAEPAUItem8@2@XZ size=9
Item8* ObjCount8::GetAt() {
    return &m_items[m_count];
}

// FUNCTION: SpinTires.exe 0x00735350 ?GetMasked@ObjMask8A@exe_z@@QBEIXZ size=9
u32 ObjMask8A::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0073b9f0 ?GetMasked@ObjMask8B@exe_z@@QBEIXZ size=9
u32 ObjMask8B::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0073b8f0 ?Set@ObjSetA@exe_z@@QAEXH@Z size=9
void ObjSetA::Set(s32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x0073b910 ?Set@ObjSetB@exe_z@@QAEXE@Z size=9
void ObjSetB::Set(u8 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x0073b9b0 ?Set@ObjSetC@exe_z@@QAEXH@Z size=9
void ObjSetC::Set(s32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x0073f5b0 ?Clear@ObjRetA@exe_z@@QAEPAU12@XZ size=9
ObjRetA* ObjRetA::Clear() {
    m_value = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0072f4f0 ?At@ObjAt4@exe_z@@QAEPAHH@Z size=10
s32* ObjAt4::At(int index) {
    return &m_items[index];
}

// FUNCTION: SpinTires.exe 0x007320d0 ?Set@Obj14@exe_z@@QAEXH@Z size=10
void Obj14::Set(s32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00732160 ?Clear@ObjRetB@exe_z@@QAEPAU12@XZ size=10
ObjRetB* ObjRetB::Clear() {
    m_value = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0073b960 ?Last@ObjVec@exe_z@@QAEPAHXZ size=10
s32* ObjVec::Last() {
    return &m_begin[m_count - 1];
}

// FUNCTION: SpinTires.exe 0x0073bc20 ?Sub@Obj04C@exe_z@@QAEXH@Z size=10
void Obj04C::Sub(s32 n) {
    m_count -= n;
}

// FUNCTION: SpinTires.exe 0x00731370 ?AddScaled@ObjAdd@exe_z@@QAEXH@Z size=12
void ObjAdd::AddScaled(s32 n) {
    m_value += n * -48;
}

// FUNCTION: SpinTires.exe 0x007343d0 ?At@ObjElem8A@exe_z@@QAEPAUItem8B@2@H@Z size=12
Item8B* ObjElem8A::At(int index) {
    return &m_items[index];
}

// FUNCTION: SpinTires.exe 0x007352f0 ?At@ObjElem8B@exe_z@@QAEPAUItem8B@2@H@Z size=12
Item8B* ObjElem8B::At(int index) {
    return &m_items[index];
}

// FUNCTION: SpinTires.exe 0x0073b920 ?At@ObjElem8C@exe_z@@QAEPAUItem8B@2@H@Z size=12
Item8B* ObjElem8C::At(int index) {
    return &m_items[index];
}

// FUNCTION: SpinTires.exe 0x0073b930 ?At@ObjElem8D@exe_z@@QAEPAUItem8B@2@H@Z size=12
Item8B* ObjElem8D::At(int index) {
    return &m_items[index];
}

// FUNCTION: SpinTires.exe 0x0073b950 ?At@ObjElem4@exe_z@@QAEPAHH@Z size=12
s32* ObjElem4::At(int index) {
    return &m_items[index];
}

// FUNCTION: SpinTires.exe 0x0073b8c0 ?At@ObjTable64@exe_z@@QAEPAUItem64@2@D@Z size=16
Item64* ObjTable64::At(char index) {
    return &m_table[index + 0x73];
}

// Residue: target `<nop>` vs base `mov edx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0073baf0 ?IsInline@ObjSSO@exe_z@@QBEXPA_N@Z size=17
void ObjSSO::IsInline(bool* result) const {
    bool value = m_ptr == (const void*)m_buffer;
    *result = value;
}

// FUNCTION: SpinTires.exe 0x007351b0 ?Grow@ObjGrow8A@exe_z@@QAEPAUItem8B@2@H@Z size=20
Item8B* ObjGrow8A::Grow(s32 n) {
    s32 old = m_count;
    m_count = old + n;
    return &m_begin[old];
}

// FUNCTION: SpinTires.exe 0x00736380 ?Grow@ObjGrow8B@exe_z@@QAEPAUItem8B@2@H@Z size=20
Item8B* ObjGrow8B::Grow(s32 n) {
    s32 old = m_count;
    m_count = old + n;
    return &m_begin[old];
}

// FUNCTION: SpinTires.exe 0x00731330 ?Compute@ObjHash@exe_z@@QBEHXZ size=21
int ObjHash::Compute() const {
    return 4 + ((m_b2 * 4 + m_b1) + m_b0) * 2;
}

// FUNCTION: SpinTires.exe 0x00723c20 ?CopyFrom@ObjCopy16@exe_z@@QAEXPBU12@@Z size=29
void ObjCopy16::CopyFrom(const ObjCopy16* src) {
    m_v[0] = src->m_v[0];
    m_v[1] = src->m_v[1];
    m_v[2] = src->m_v[2];
    m_v[3] = src->m_v[3];
}

// FUNCTION: SpinTires.exe 0x00721390 ?Set@ObjCopy16B@exe_z@@QAEXPBH@Z size=30
void ObjCopy16B::Set(const s32* src) {
    m_v[0] = src[0];
    m_v[1] = src[1];
    m_v[2] = src[2];
    m_v[3] = src[3];
}

// FUNCTION: SpinTires.exe 0x0073bf60 ?Equals@ObjPair@exe_z@@QBEHPBU12@@Z size=31
int ObjPair::Equals(const ObjPair* other) const {
    if (m_count == other->m_count) {
        if (m_ptr == other->m_ptr) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00720740 ?Init@ObjTripleA@exe_z@@QAEPAU12@HHI@Z size=31
ObjTripleA* ObjTripleA::Init(s32 a, s32 b, u32 c) {
    m_a = a;
    m_b = b;
    m_c = c | 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00734400 ?Init@ObjTripleB@exe_z@@QAEPAU12@HHI@Z size=31
ObjTripleB* ObjTripleB::Init(s32 a, s32 b, u32 c) {
    m_a = a;
    m_b = b;
    m_c = c | 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x007351d0 ?Init@ObjTripleC@exe_z@@QAEPAU12@HHI@Z size=31
ObjTripleC* ObjTripleC::Init(s32 a, s32 b, u32 c) {
    m_a = a;
    m_b = b;
    m_c = c | 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00735320 ?Init@ObjTripleD@exe_z@@QAEPAU12@HHI@Z size=31
ObjTripleD* ObjTripleD::Init(s32 a, s32 b, u32 c) {
    m_a = a;
    m_b = b;
    m_c = c | 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x007363a0 ?Init@ObjTripleE@exe_z@@QAEPAU12@HHI@Z size=31
ObjTripleE* ObjTripleE::Init(s32 a, s32 b, u32 c) {
    m_a = a;
    m_b = b;
    m_c = c | 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00723c00 ?SetVec3@ObjF3@exe_z@@QAEXPBM@Z size=24
void ObjF3::SetVec3(const float* v) {
    m_x = v[0];
    m_y = v[1];
    m_z = v[2];
}

// Residue: target `mov edx, [eax+0x8]` vs base `mov eax, [eax+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x007212f0 ?Set@ObjF4@exe_z@@QAEXPBUVec3i@2@M@Z size=31
void ObjF4::Set(const Vec3i* v, float w) {
    memcpy(&m_v, v, sizeof(m_v));
    m_w = w;
}


// FUNCTION: SpinTires.exe 0x0073b820 ?Get2C@Obj16B0@exe_z@@QBEHH@Z size=20
s32 Obj16B0::Get2C(int index) const {
    return m_table[index].m_f2C;
}

// FUNCTION: SpinTires.exe 0x0073b840 ?Get30@Obj16B0@exe_z@@QBEHH@Z size=20
s32 Obj16B0::Get30(int index) const {
    return m_table[index].m_f30;
}

// FUNCTION: SpinTires.exe 0x0073b860 ?Get1C@Obj16B0@exe_z@@QBEHH@Z size=20
s32 Obj16B0::Get1C(int index) const {
    return m_table[index].m_f1C;
}

// FUNCTION: SpinTires.exe 0x0073b880 ?Get20@Obj16B0@exe_z@@QBEHH@Z size=20
s32 Obj16B0::Get20(int index) const {
    return m_table[index].m_f20;
}

// FUNCTION: SpinTires.exe 0x0073bf80 ?Get0C@Obj16B0@exe_z@@QBEHH@Z size=20
s32 Obj16B0::Get0C(int index) const {
    return m_table[index].m_f0C;
}

// FUNCTION: SpinTires.exe 0x0073bfa0 ?Get10@Obj16B0@exe_z@@QBEHH@Z size=20
s32 Obj16B0::Get10(int index) const {
    return m_table[index].m_f10;
}

// FUNCTION: SpinTires.exe 0x0073bfc0 ?Get14@Obj16B0@exe_z@@QBEHH@Z size=20
s32 Obj16B0::Get14(int index) const {
    return m_table[index].m_f14;
}

// ---------------------------------------------------------------------------
// Absolute-address initializer (addresses pinned by RELOC).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0073dc30 ?Init@ObjTwoPtr@exe_z@@QAEXXZ size=14
// RELOC: 0x3 DIR32 _g_exe_00bf5f2c
// RELOC: 0x9 DIR32 _g_exe_00bece58
void ObjTwoPtr::Init() {
    m_p14 = &g_exe_00bf5f2c;
    m_p0 = &g_exe_00bece58;
}

} // namespace exe_z

// ---------------------------------------------------------------------------
// x87 absolute-value helpers (three /OPT:ICF-identical copies).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007288c0 ?AbsA@@YAMM@Z size=15
float AbsA(float x) {
    x = (float)fabs(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x0072c160 ?AbsB@@YAMM@Z size=15
float AbsB(float x) {
    x = (float)fabs(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x00730250 ?AbsC@@YAMM@Z size=15
float AbsC(float x) {
    x = (float)fabs(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x0073b9d0 _Add size=11
extern "C" int Add(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x0073ba10 _Fill4 size=33
extern "C" void Fill4(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x0073ba80 _CopyWords size=34
extern "C" void CopyWords(int* dst, int n, const int* src) {
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}

// ---------------------------------------------------------------------------
// Constructors / initializers (second batch).
// ---------------------------------------------------------------------------

// Code addresses referenced as raw immediates in the target (no PE .reloc).
extern "C" void FUN_00723d00();
extern "C" void FUN_00725720();
extern "C" void FUN_00724cf0();
extern "C" void FUN_007401f0();
extern "C" void FUN_00723dc0();
extern "C" void FUN_00726c40();
extern "C" void FUN_00726cc0();
extern "C" void FUN_00725cb0();
extern "C" void FUN_0072a790();
extern "C" void FUN_0072aa10();
extern "C" void FUN_0072b0e0();
extern "C" void FUN_0072a830();
extern "C" void FUN_0072b860();
extern "C" void FUN_0072bf70();
extern "C" void FUN_0072b6c0();
extern "C" void FUN_0072f6a0();
extern "C" void FUN_0072fe30();
extern "C" void FUN_0073e740();
extern "C" void FUN_0073f6d0();
extern "C" void FUN_0073e130();
extern "C" void FUN_0072ef40();
extern "C" void FUN_0072efe0();
extern "C" void FUN_0072ef60();
extern "C" void FUN_0072eeb0();
extern "C" void FUN_0072eef0();
extern "C" void FUN_0072ef30();
extern "C" void FUN_0072efc0();
extern "C" void FUN_00731840();
extern "C" void FUN_007319e0();
extern "C" void FUN_007318a0();
extern "C" void FUN_007317d0();
extern "C" void FUN_00731720();
extern "C" void FUN_00731760();
extern "C" void FUN_007317a0();
extern "C" void FUN_00731820();
extern "C" void FUN_0072e2e0();
extern "C" void FUN_0072ea60();
extern "C" void FUN_0072e820();

// Vtable/data words referenced as raw immediates.
extern "C" s32 g_exe_00bfb374;  // SpinTires.exe 0x00bfb374
extern "C" s32 g_exe_00bfb3ac;  // SpinTires.exe 0x00bfb3ac
extern "C" s32 g_exe_00bfb46c;  // SpinTires.exe 0x00bfb46c
extern "C" s32 g_exe_00bfb4a4;  // SpinTires.exe 0x00bfb4a4
extern "C" s32 g_exe_00bfb4ec;  // SpinTires.exe 0x00bfb4ec
extern "C" s32 g_exe_00bfb330;  // SpinTires.exe 0x00bfb330
extern "C" s32 g_exe_00bfbb30;  // SpinTires.exe 0x00bfbb30
extern "C" s32 g_exe_00bfbbd4;  // SpinTires.exe 0x00bfbbd4
extern "C" s32 g_exe_00bfbbb0;  // SpinTires.exe 0x00bfbbb0
extern "C" float g_exe_00c56dc8;  // SpinTires.exe 0x00c56dc8

namespace exe_z {

// FUNCTION: SpinTires.exe 0x00729da0 ?InitA@CtorSmall@exe_z@@QAEPAU12@H@Z size=36
// RELOC: 0x19 DIR32 _g_exe_00bfb374
CtorSmall* CtorSmall::InitA(s32 a) {
    m_f6 = 1;
    m_f8 = a;
    m_p0 = &g_exe_00bfb374;
    m_fC = 0xffff;
    return this;
}

// FUNCTION: SpinTires.exe 0x00729e10 ?InitB@CtorSmall@exe_z@@QAEPAU12@H@Z size=36
// RELOC: 0x1d DIR32 _g_exe_00bfb3ac
CtorSmall* CtorSmall::InitB(s32 a) {
    m_f6 = 1;
    m_f8 = a;
    m_fC = 0xffff;
    m_p0 = &g_exe_00bfb3ac;
    return this;
}

// FUNCTION: SpinTires.exe 0x0072d460 ?InitC@CtorSmall@exe_z@@QAEPAU12@HHHH@Z size=36
// RELOC: 0x19 DIR32 _g_exe_00bfb46c
CtorSmall* CtorSmall::InitC(s32 a, s32 b, s32 c, s32 d) {
    m_f6 = 1;
    m_f8 = d;
    m_p0 = &g_exe_00bfb46c;
    m_fC = 0xffff;
    return this;
}

// FUNCTION: SpinTires.exe 0x0072d4d0 ?InitD@CtorSmall@exe_z@@QAEPAU12@HHHH@Z size=36
// RELOC: 0x1d DIR32 _g_exe_00bfb4a4
CtorSmall* CtorSmall::InitD(s32 a, s32 b, s32 c, s32 d) {
    m_f6 = 1;
    m_f8 = d;
    m_fC = 0xffff;
    m_p0 = &g_exe_00bfb4a4;
    return this;
}

// FUNCTION: SpinTires.exe 0x0072ec40 ?InitE@CtorSmall@exe_z@@QAEPAU12@H@Z size=36
// RELOC: 0x19 DIR32 _g_exe_00bfb4ec
CtorSmall* CtorSmall::InitE(s32 a) {
    m_f6 = 1;
    m_f8 = a;
    m_p0 = &g_exe_00bfb4ec;
    m_fC = 0xffff;
    return this;
}

// FUNCTION: SpinTires.exe 0x00726ea0 ?InitF@CtorSmall@exe_z@@QAEPAU12@HHHH@Z size=46
// RELOC: 0x1b DIR32 _g_exe_00bfb330
CtorSmall* CtorSmall::InitF(s32 a, s32 b, s32 c, s32 d) {
    m_f6 = 1;
    m_f8 = d;
    m_p0 = &g_exe_00bfb330;
    m_fC = 0xffff;
    m_fE = 0xffff;
    m_f10 = 0xffff;
    return this;
}

// FUNCTION: SpinTires.exe 0x007385d0 ?InitG@CtorSmall@exe_z@@QAEPAU12@XZ size=25
// RELOC: 0x14 DIR32 _g_exe_00bfbb30
CtorSmall* CtorSmall::InitG() {
    m_f6 = 1;
    m_f8 = 0;
    m_p0 = &g_exe_00bfbb30;
    return this;
}

// Residue: target `mov dword ptr [eax+0x14], _g_exe_00bf5f2c` vs base `mov dword ptr [eax], _g_exe_00bfbbd4` (referent).
// FUNCTION: SpinTires.exe 0x0073d950 ?Init@CtorF10@exe_z@@QAEPAU12@M@Z size=55
// RELOC: 0x23 DIR32 _g_exe_00bf5f2c
// RELOC: 0x29 DIR32 _g_exe_00bfbbd4
// RELOC: 0x30 DIR32 _g_exe_00bfbbb0
CtorF10* CtorF10::Init(float v) {
    m_f10 = v;
    m_f6 = 1;
    m_f8 = 0;
    m_fC = 0x15;
    m_f14 = &g_exe_00bf5f2c;
    m_p0 = &g_exe_00bfbbd4;
    m_f14 = &g_exe_00bfbbb0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0073bb20 ?InitA@CtorWide@exe_z@@QAEXXZ size=28
// RELOC: 0x2 DIR32 _g_exe_00c56dc8
void CtorWide::InitA() {
    m_f3030 = g_exe_00c56dc8;
    m_p0 = m_buf;
    m_f3080 = 0;
}

// FUNCTION: SpinTires.exe 0x0073bf00 ?InitB@CtorWide@exe_z@@QAEPAU12@PAX@Z size=38
// RELOC: 0x2 DIR32 _g_exe_00c56dc8
CtorWide* CtorWide::InitB(void* v) {
    m_f3030 = g_exe_00c56dc8;
    m_p4 = v;
    m_f3050 = 0.0f;
    m_f3054 = 0.0f;
    return this;
}

// FUNCTION: SpinTires.exe 0x0073bf30 ?InitC@CtorWide@exe_z@@QAEPAU12@PAX@Z size=38
// RELOC: 0x2 DIR32 _g_exe_00c56dc8
CtorWide* CtorWide::InitC(void* v) {
    m_f3030 = g_exe_00c56dc8;
    m_p4 = v;
    m_f3050 = 0.0f;
    m_f3054 = 0.0f;
    return this;
}

} // namespace exe_z

// FUNCTION: SpinTires.exe 0x00725b40 _InitVt1 size=40
// RELOC: 0x8 DIR32 _FUN_00723d00
// RELOC: 0xf DIR32 _FUN_00725720
// RELOC: 0x16 DIR32 _FUN_00724cf0
// RELOC: 0x1d DIR32 _FUN_007401f0
extern "C" void InitVt1(exe_z::VtObj20* p) {
    p->m_p0 = FUN_00723d00;
    p->m_p4 = FUN_00725720;
    p->m_p8 = FUN_00724cf0;
    p->m_pC = FUN_007401f0;
    p->m_b10 = 0;
    p->m_b11 = 0;
}

// FUNCTION: SpinTires.exe 0x00725b70 _InitVt2 size=40
// RELOC: 0x6 DIR32 _FUN_00723dc0
// RELOC: 0xd DIR32 _FUN_00726c40
// RELOC: 0x14 DIR32 _FUN_00726cc0
// RELOC: 0x1b DIR32 _FUN_00725cb0
extern "C" void InitVt2(exe_z::VtObj20* p) {
    p->m_p0 = FUN_00723dc0;
    p->m_p4 = FUN_00726c40;
    p->m_p8 = FUN_00726cc0;
    p->m_pC = FUN_00725cb0;
    p->m_b10 = 1;
    p->m_b11 = 0;
}

// FUNCTION: SpinTires.exe 0x0072b550 _InitVt3 size=40
// RELOC: 0x8 DIR32 _FUN_0072a790
// RELOC: 0xf DIR32 _FUN_0072aa10
// RELOC: 0x16 DIR32 _FUN_0072b0e0
// RELOC: 0x1d DIR32 _FUN_007401f0
extern "C" void InitVt3(exe_z::VtObj20* p) {
    p->m_p0 = FUN_0072a790;
    p->m_p4 = FUN_0072aa10;
    p->m_p8 = FUN_0072b0e0;
    p->m_pC = FUN_007401f0;
    p->m_b10 = 0;
    p->m_b11 = 0;
}

// FUNCTION: SpinTires.exe 0x0072b580 _InitVt4 size=40
// RELOC: 0x6 DIR32 _FUN_0072a830
// RELOC: 0xd DIR32 _FUN_0072b860
// RELOC: 0x14 DIR32 _FUN_0072bf70
// RELOC: 0x1b DIR32 _FUN_0072b6c0
extern "C" void InitVt4(exe_z::VtObj20* p) {
    p->m_p0 = FUN_0072a830;
    p->m_p4 = FUN_0072b860;
    p->m_p8 = FUN_0072bf70;
    p->m_pC = FUN_0072b6c0;
    p->m_b10 = 1;
    p->m_b11 = 0;
}

// FUNCTION: SpinTires.exe 0x00730150 _InitVt5 size=40
// RELOC: 0x8 DIR32 _FUN_0072f6a0
// RELOC: 0xf DIR32 _FUN_0072fe30
// RELOC: 0x16 DIR32 _FUN_0073e740
// RELOC: 0x1d DIR32 _FUN_007401f0
extern "C" void InitVt5(exe_z::VtObj20* p) {
    p->m_p0 = FUN_0072f6a0;
    p->m_p4 = FUN_0072fe30;
    p->m_p8 = FUN_0073e740;
    p->m_pC = FUN_007401f0;
    p->m_b10 = 0;
    p->m_b11 = 0;
}

// FUNCTION: SpinTires.exe 0x0073f750 _InitVt6 size=40
// RELOC: 0x8 DIR32 _FUN_0073f6d0
// RELOC: 0xf DIR32 _FUN_0073e130
// RELOC: 0x16 DIR32 _FUN_0073e740
// RELOC: 0x1d DIR32 _FUN_007401f0
extern "C" void InitVt6(exe_z::VtObj20* p) {
    p->m_p0 = FUN_0073f6d0;
    p->m_p4 = FUN_0073e130;
    p->m_p8 = FUN_0073e740;
    p->m_pC = FUN_007401f0;
    p->m_b10 = 0;
    p->m_b11 = 0;
}

// FUNCTION: SpinTires.exe 0x0072f280 _InitVt7 size=64
// RELOC: 0x8 DIR32 _FUN_0072ef40
// RELOC: 0xf DIR32 _FUN_0072efe0
// RELOC: 0x19 DIR32 _FUN_0072ef60
// RELOC: 0x20 DIR32 _FUN_0072eeb0
// RELOC: 0x27 DIR32 _FUN_0072eef0
// RELOC: 0x2e DIR32 _FUN_0072ef30
// RELOC: 0x38 DIR32 _FUN_0072efc0
extern "C" void InitVt7(exe_z::VtObj34* p) {
    p->m_p0 = FUN_0072ef40;
    p->m_p28 = FUN_0072efe0;
    p->m_p24 = 0;
    p->m_p8 = FUN_0072ef60;
    p->m_pC = FUN_0072eeb0;
    p->m_p10 = FUN_0072eef0;
    p->m_p14 = FUN_0072ef30;
    p->m_p18 = 0;
    p->m_p4 = FUN_0072efc0;
    p->m_b34 = 0;
}

// FUNCTION: SpinTires.exe 0x00731fd0 _InitVt8 size=64
// RELOC: 0x6 DIR32 _FUN_00731840
// RELOC: 0xd DIR32 _FUN_007319e0
// RELOC: 0x14 DIR32 _FUN_007318a0
// RELOC: 0x1b DIR32 _FUN_007317d0
// RELOC: 0x22 DIR32 _FUN_00731720
// RELOC: 0x29 DIR32 _FUN_00731760
// RELOC: 0x30 DIR32 _FUN_007317a0
// RELOC: 0x37 DIR32 _FUN_00731820
extern "C" void InitVt8(exe_z::VtObj34* p) {
    p->m_p0 = FUN_00731840;
    p->m_p28 = FUN_007319e0;
    p->m_p24 = FUN_007318a0;
    p->m_p8 = FUN_007317d0;
    p->m_pC = FUN_00731720;
    p->m_p10 = FUN_00731760;
    p->m_p14 = FUN_007317a0;
    p->m_p4 = FUN_00731820;
    p->m_b34 = 1;
}

// FUNCTION: SpinTires.exe 0x0072eb70 _InitVt9 size=32
// RELOC: 0x6 DIR32 _FUN_0072e2e0
// RELOC: 0xd DIR32 _FUN_0072ea60
// RELOC: 0x14 DIR32 _FUN_0072e820
// RELOC: 0x1b DIR32 _FUN_007401f0
extern "C" void InitVt9(exe_z::VtObj10* p) {
    p->m_p0 = FUN_0072e2e0;
    p->m_p4 = FUN_0072ea60;
    p->m_p8 = FUN_0072e820;
    p->m_pC = FUN_007401f0;
}

// ---------------------------------------------------------------------------
// Third batch: inline-buffer ctors, record accessors, block copies.
// ---------------------------------------------------------------------------

namespace exe_z {

// FUNCTION: SpinTires.exe 0x00720960 ?Init@InlineVecA@exe_z@@QAEPAU12@H@Z size=24
InlineVecA* InlineVecA::Init(s32 n) {
    m_ptr = m_inline;
    m_count = n;
    m_flags = 0x80000004;
    return this;
}

// FUNCTION: SpinTires.exe 0x00735260 ?Init@InlineVecB@exe_z@@QAEPAU12@H@Z size=24
InlineVecB* InlineVecB::Init(s32 n) {
    m_ptr = m_inline;
    m_count = n;
    m_flags = 0x80000004;
    return this;
}

// FUNCTION: SpinTires.exe 0x00736650 ?Init@InlineVecC@exe_z@@QAEPAU12@H@Z size=24
InlineVecC* InlineVecC::Init(s32 n) {
    m_ptr = m_inline;
    m_count = n;
    m_flags = 0x80000004;
    return this;
}

// FUNCTION: SpinTires.exe 0x0073b8a0 ?Get@Obj1C50@exe_z@@QBEEHH@Z size=24
u8 Obj1C50::Get(int a, int b) const {
    return m_table[a].m_data[b];
}

// FUNCTION: SpinTires.exe 0x0073bab0 ?Get@ObjWord8@exe_z@@QBEHH@Z size=24
int ObjWord8::Get(int i) const {
    if (i + 1 == m_f8) {
        return m_f0;
    }
    return 0x200;
}

// FUNCTION: SpinTires.exe 0x0073d320 ?CopyFrom@Obj9@exe_z@@QAEPAU12@PBU12@@Z size=61
Obj9* Obj9::CopyFrom(const Obj9* src) {
    m_v[0] = src->m_v[0];
    m_v[1] = src->m_v[1];
    m_v[2] = src->m_v[2];
    m_v[3] = src->m_v[3];
    m_v[4] = src->m_v[4];
    m_v[5] = src->m_v[5];
    m_v[6] = src->m_v[6];
    m_v[7] = src->m_v[7];
    m_v[8] = src->m_v[8];
    return this;
}

// Residue: target `mov edx, [eax+0x8]` vs base `mov eax, [eax+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0073fbc0 ?Set@ObjMix@exe_z@@QAEXPBUVec4i@2@PBUVec3i@2@M@Z size=57
void ObjMix::Set(const Vec4i* a, const Vec3i* b, float w) {
    m_a = *a;
    m_b = *b;
    m_w = w;
}

// FUNCTION: SpinTires.exe 0x0073ede0 ?SubMul@Vec4@exe_z@@QAEXPBMPBU12@@Z size=70
void Vec4::SubMul(const float* s, const Vec4* a) {
    float v = *s;
    x -= a->x * v;
    y -= a->y * v;
    z -= a->z * v;
    w -= a->w * v;
}

} // namespace exe_z

namespace exe_z {

// FUNCTION: SpinTires.exe 0x0072f5a0 ?Update@MatObj@exe_z@@QAEXXZ size=193
void MatObj::Update() {
    m_c = m_row5;
    float x0 = m_c.x;
    float x1 = m_c.y;
    float x2 = m_c.z;
    m_d.x = m_row2.x * x0 + m_row2.y * x1 + m_row2.z * x2;
    m_d.y = m_row3.x * x0 + m_row3.y * x1 + m_row3.z * x2;
    m_d.z = m_row4.x * x0 + m_row4.y * x1 + m_row4.z * x2;
    m_d.w = m_row5.x * x0 + m_row5.y * x1 + m_row5.z * x2;
}

} // namespace exe_z

// FUNCTION: SpinTires.exe 0x007382e0 _UnwindChain size=84
extern "C" int UnwindChain(int* dst, int limit, exe_z::Node34* node) {
    exe_z::Node34* stack[8];
    int count = 0;
    exe_z::Node34* p = node;
    while (p->m_next != 0) {
        stack[count] = p;
        count++;
        p = p->m_next;
    }
    int i = 0;
    if (count > 0) {
        int max = limit - 1;
        do {
            if (i >= max) {
                break;
            }
            exe_z::Node34* q = stack[--count];
            dst[i] = q->m_value;
            i++;
        } while (count > 0);
    }
    dst[i] = -1;
    return i + 1;
}

namespace exe_z {

// Residue: target `mov cl, [ecx+edx*0x4]` vs base `mov al, [ecx+edx*0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0073b7f0 ?Get@ObjDual@exe_z@@QBEXPAEHH@Z size=36
void ObjDual::Get(u8* out, int a, int b) const {
    u8 v = m_table.m_rec32[a + 0xd].m_data[b];
    *out = m_table.m_rec20[v + 0x7c].m_data[0];
}

} // namespace exe_z

// ---------------------------------------------------------------------------
// Documented blockers (not annotated; no pure C++ spelling reproduces the
// target's x87 select / register assignment in single-TU MSVC 9.0 SP1).
//
// x87 FUCOMI+FCMOV selects (PROJECT.md section 5.8: never emitted from C++):
//   0x00728860 (23B)  fucomi st(1),st ; fcmovnb st(1),st   (max-like)
//   0x007301f0 (23B)  fucomi st(1),st ; fcmovnb st(1),st   (max-like)
//   0x00731700 (23B)  fucomi st(1),st ; fcmovnb st(1),st   (max-like)
//   0x00732170 (23B)  fucomi st(1),st ; fcmovnb st(1),st   (max-like)
//   0x0073d400 (23B)  fucomi st(1),st ; fcmovnb st(1),st   (max-like)
//   0x0073d420 (23B)  fucomi st(1),st ; fcmovb  st(1),st   (min-like)
//   0x0073dc80 (23B)  fucomi st(1),st ; fcmovnb st(1),st   (max-like)
//
// Register/schedule wall (best known source kept):
//   0x0073baf0 (17B, 65.8%)  target: lea eax,[ecx+0x10]; cmp [ecx],eax;
//       mov eax,[esp+0x4]; sete cl; mov [eax],cl -- the out pointer is loaded
//       after the compare into eax; our build loads it into edx before the lea.
//   0x007212f0 (31B, 79.5%)  target copies the third vector word with
//       mov edx,[eax+0x8]; mov [ecx+0x18],edx BEFORE fstp [ecx+0x1c];
//       our build reuses eax for the load and sinks the store after fstp.
//   0x0073d950 (55B, 80.0%)  target keeps the dead store
//       mov dword ptr [eax+0x14], _g_exe_00bf5f2c (overwritten at +0x14 a few
//       instructions later); single-TU MSVC 9 eliminates it.
//   0x0073fbc0 (57B, 89.2%)  same eax/edx reuse on the third Vec3i word as
//       0x007212f0.
//   0x0073b7f0 (36B, 98.2%)  target: mov cl,[ecx+edx*0x4]; mov eax,[esp+0x4];
//       mov [eax],cl -- our build materializes the byte in al and the out
//       pointer in ecx.
// ---------------------------------------------------------------------------
