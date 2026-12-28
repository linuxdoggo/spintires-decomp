#include "exe/exe_z.h"
#include "exe/hk_symmetric_agent.h"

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
// Single-expression, reference-cell and precomputed-index spellings all reproduce
// the base allocation; the target's CL/EAX pairing is a backend tie-break.
// FUNCTION: SpinTires.exe 0x0073b7f0 ?Get@ObjDual@exe_z@@QBEXPAEHH@Z size=36
void ObjDual::Get(u8* out, int a, int b) const {
    u8 v = m_table.m_rec32[a + 0xd].m_data[b];
    *out = m_table.m_rec20[v + 0x7c].m_data[0];
}

// === W30 HARVEST START ===

// ---------------------------------------------------------------------------
// Wave 30: systematic twin harvest. Each function below is a standalone
// SpinTires.exe function whose instruction stream matches an already-MATCHed
// template elsewhere in the image, differing only in REL32 call/jump operands.
// DIR32 data references and IAT slots are pinned from the target byte stream.
// ---------------------------------------------------------------------------

extern "C" unsigned long g_TlsIdx_00CBA834; // SpinTires.exe 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" u32 g_exe_00bece58;  // SpinTires.exe 0x00bece58
extern "C" u32 g_exe_00c9d034;  // SpinTires.exe 0x00c9d034
extern "C" u32 g_exe_00c9d02c;  // SpinTires.exe 0x00c9d02c
extern "C" void* g_exe_00bf664c; // SpinTires.exe 0x00bf664c
extern "C" void* g_exe_00bf662c; // SpinTires.exe 0x00bf662c
extern "C" float g_exe_00c56dc8; // SpinTires.exe 0x00c56dc8

struct W30_TlsVtable28;
struct W30_TlsObj28 {
    W30_TlsVtable28* m_vt;
    void* Set(short arg);
    void Notify(void* p, u16 w);
};
struct W30_TlsVtable28 {
    u8 m_pad00[4];
    void* (__thiscall W30_TlsObj28::*m_set)(short);        // +0x04
    void (__thiscall W30_TlsObj28::*m_notify)(void*, u16); // +0x08
};
DECOMP_OFFSET_ASSERT(W30_TlsVtable28, m_set, 0x04);
DECOMP_OFFSET_ASSERT(W30_TlsVtable28, m_notify, 0x08);
struct W30_TlsContext28 {
    u8 m_pad00[0x2c];
    W30_TlsObj28* m_obj; // +0x2c
};
DECOMP_OFFSET_ASSERT(W30_TlsContext28, m_obj, 0x2c);
struct W30_TlsVtbl4 { void* m_pad0; u8* (__stdcall *slot1)(u32 p); };
struct W30_TlsHolder4 { W30_TlsVtbl4* m_vt; };
struct W30_AllocVt8 {
    virtual void P0() {} virtual void P1() {}
    virtual void Free(void* p, u32 size) = 0;
};
struct W30_TlsBlock4 { u8 m_pad00[0x2c]; W30_TlsHolder4* m_holder; };
DECOMP_OFFSET_ASSERT(W30_TlsBlock4, m_holder, 0x2c);
struct W30_GlobalAlloc28 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p, u32 size);
};
struct W30_GlobVec28 {
    u8* m_first; // +0x00
    int m_count; // +0x04
    u32 m_cap;   // +0x08
};
DECOMP_OFFSET_ASSERT(W30_GlobVec28, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_GlobVec28, m_cap, 0x08);
struct W30_DeallocVtbl28 { u8 m_pad00[0x10]; void (__thiscall *m_dealloc)(void*, void*, u32); };
DECOMP_OFFSET_ASSERT(W30_DeallocVtbl28, m_dealloc, 0x10);

inline void W30_NotifyTls28(void* p) {
    W30_TlsContext28* ctx = (W30_TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    W30_TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
inline void W30_SetTls28(u32 p) {
    W30_TlsBlock4* b = (W30_TlsBlock4*)TlsGetValue(g_TlsIdx_00CBA834);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}
inline void W30_FreeTlsFlag28(void* self) {
    W30_TlsContext28* tb = (W30_TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    W30_TlsObj28* obj = tb->m_obj;
    (obj->*obj->m_vt->m_notify)(self, *(u16*)((char*)self + 4));
}
inline void W30_ReleaseGlob4(W30_GlobVec28* v) {
    v->m_count = 0;
    u32 cap = v->m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_GlobalAlloc28*)&g_exe_00c9d034)->Free(v->m_first, (cap & 0x3fffffffu) * 4);
    }
    v->m_first = 0;
    v->m_cap = 0x80000000u;
}
struct W30_BufAlloc {
    virtual void Pad0() {} virtual void Pad1() {} virtual void Pad2() {}
    virtual void* Alloc(int* bytes) = 0;
    virtual void Free(void* ptr, u32 bytes) = 0;
};
struct W30_RelVecAlloc {
    virtual void Pad0() {} virtual void Pad1() {} virtual void Pad2() {}
    virtual void Deallocate(void* ptr, u32 bytes) = 0;
};
struct W30_RelVecAlloc4 {
    virtual void Pad0() {} virtual void Pad1() {} virtual void Pad2() {} virtual void Pad3() {}
    virtual void Deallocate(void* ptr, u32 bytes) = 0;
};
struct W30_Elem8 { u32 m_a; u32 m_b; };
struct W30_Elem12 { u32 m_v[3]; };
struct W30_ZeroArg { int m_zero; };
extern "C" int __cdecl W30_Callee_5973d0(void*, void*, int, int);
extern "C" void __fastcall W30_Callee_5953e0(void* p);
struct W30_PayloadByte {
    void* m_vtbl; // +0x00
    u8 m_flag;    // +0x04
    int m_value;  // +0x08
};
DECOMP_OFFSET_ASSERT(W30_PayloadByte, m_flag, 0x04);
DECOMP_OFFSET_ASSERT(W30_PayloadByte, m_value, 0x08);
struct W30_PayloadFloat {
    void* m_vtbl; // +0x00
    float m_f;    // +0x04
    u32 m_value;  // +0x08
};
DECOMP_OFFSET_ASSERT(W30_PayloadFloat, m_f, 0x04);
DECOMP_OFFSET_ASSERT(W30_PayloadFloat, m_value, 0x08);


// Opaque cdecl callees (pinned by REL32 from the target stream).
extern "C" void __cdecl W30_Callee_597460(...);
extern "C" void __cdecl W30_Callee_71fc20(...);
extern "C" void __cdecl W30_Callee_720180(...);
extern "C" void __cdecl W30_Callee_721a20(...);
extern "C" void __cdecl W30_Callee_7222c0(...);
extern "C" void __cdecl W30_Callee_724cf0(...);
extern "C" void __cdecl W30_Callee_725720(...);
extern "C" void __cdecl W30_Callee_727ec0(...);
extern "C" void __cdecl W30_Callee_7294a0(...);
extern "C" void __cdecl W30_Callee_729a00(...);
extern "C" void __cdecl W30_Callee_72aa10(...);
extern "C" void __cdecl W30_Callee_72b0e0(...);
extern "C" void __cdecl W30_Callee_72cbc0(...);
extern "C" void __cdecl W30_Callee_72d0e0(...);
extern "C" void __cdecl W30_Callee_72ea60(...);
extern "C" void __cdecl W30_Callee_72fa90(...);
extern "C" void __cdecl W30_Callee_72fe30(...);
extern "C" void __cdecl W30_Callee_7335a0(...);
extern "C" void __cdecl W30_Callee_733690(...);
extern "C" void __cdecl W30_Callee_735770(...);
extern "C" void __cdecl W30_Callee_735dd0(...);
extern "C" void __cdecl W30_Callee_737530(...);
extern "C" void __cdecl W30_Callee_737810(...);

// FUNCTION: SpinTires.exe 0x007207a0 ?Grow@W30_GrowVec_7207a0@exe_z@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _W30_Callee_5973d0
struct W30_GrowVec_7207a0 { u8 m_pad[8]; u32 m_cap; int Grow(void* alloc, int desired); };
DECOMP_OFFSET_ASSERT(W30_GrowVec_7207a0, m_cap, 0x08);
int W30_GrowVec_7207a0::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) {
            next = desired;
        }
        return W30_Callee_5973d0(alloc, this, next, 2);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x007207e0 ?ResizeWith@W30_ResizeVec_7207e0@exe_z@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _W30_Callee_5973d0
struct W30_ResizeVec_7207e0 { u8 m_pad[4]; int m_size; u32 m_cap; void ResizeWith(void* alloc, int newSize); };
DECOMP_OFFSET_ASSERT(W30_ResizeVec_7207e0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_ResizeVec_7207e0, m_cap, 0x08);
void W30_ResizeVec_7207e0::ResizeWith(void* alloc, int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) {
            next = newSize;
        }
        W30_Callee_5973d0(alloc, this, next, 2);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x00720820 _Y_720820 size=52
// RELOC: 0x2c REL32 _W30_Callee_720180
// RELOC: 0x27 DIR32 _g_exe_00bf664c
extern "C" void Y_720820(int a, int b, int c, int d) {
    W30_PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_00bf664c;
    W30_Callee_720180(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x00720860 _Y_720860 size=57
// RELOC: 0x31 REL32 _W30_Callee_71fc20
// RELOC: 0x9 DIR32 _g_exe_00c56dc8
// RELOC: 0x2c DIR32 _g_exe_00bf662c
extern "C" void Y_720860(int a, int b, int c, int d) {
    W30_PayloadFloat loc = { &g_exe_00bf662c, g_exe_00c56dc8, d };
    W30_Callee_71fc20(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x007208a0 @W30_7208a0@4 size=59
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x26 DIR32 _g_exe_00c9d034
struct W30_WCont_7208a0 { void* m_data; int m_count; int m_flags; };
extern "C" void __fastcall W30_7208a0(W30_WCont_7208a0* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((W30_BufAlloc*)&g_exe_00c9d034)->Free(self->m_data, (self->m_flags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x007208e0 ?Resize@W30_ResizeVec_7208e0@exe_z@@QAEXH@Z size=53
// RELOC: 0x26 REL32 _W30_Callee_5973d0
struct W30_ResizeVec_7208e0 { u8 m_pad[4]; int m_size; u32 m_cap; void Resize(int newSize); };
DECOMP_OFFSET_ASSERT(W30_ResizeVec_7208e0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_ResizeVec_7208e0, m_cap, 0x08);
void W30_ResizeVec_7208e0::Resize(int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) {
            next = newSize;
        }
        W30_Callee_5973d0((void*)0x00c9d034, this, next, 2);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x00720920 @W30_720920@4 size=59
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x26 DIR32 _g_exe_00c9d034
struct W30_WCont_720920 { void* m_data; int m_count; int m_flags; };
extern "C" void __fastcall W30_720920(W30_WCont_720920* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((W30_BufAlloc*)&g_exe_00c9d034)->Free(self->m_data, (self->m_flags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00720980 @W30_720980@4 size=59
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x26 DIR32 _g_exe_00c9d034
struct W30_WCont_720980 { void* m_data; int m_count; int m_flags; };
extern "C" void __fastcall W30_720980(W30_WCont_720980* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((W30_BufAlloc*)&g_exe_00c9d034)->Free(self->m_data, (self->m_flags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x007209c0 _FUN_7209c0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_7209c0(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00720fb0 _FUN_720fb0@16 size=3
extern "C" void __stdcall FUN_720fb0(int a0, int a1, int a2, int a3) {}

// FUNCTION: SpinTires.exe 0x007212e0 @FUN_7212e0@4 size=4
extern "C" u8* __fastcall FUN_7212e0(void* self) { return (u8*)self + 32; }

// FUNCTION: SpinTires.exe 0x00721310 _FUN_721310 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_721310(u32 p) { W30_SetTls28(p); }

// FUNCTION: SpinTires.exe 0x007213b0 _FUN_7213b0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_7213b0(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x007213e0 @FUN_7213e0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_7213e0(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00722850 _FUN_722850@16 size=3
extern "C" void __stdcall FUN_722850(int a0, int a1, int a2, int a3) {}

// FUNCTION: SpinTires.exe 0x00722860 @FUN_722860@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_722860(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00722870 ?ConstructVt@W30_CtorVt_722870@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_722870 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_722870, m_size, 0x04);
void* W30_CtorVt_722870::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007228b0 ?ConstructVt@W30_CtorVt_7228b0@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_7228b0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_7228b0, m_size, 0x04);
void* W30_CtorVt_7228b0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00722e30 _Y_722e30 size=52
// RELOC: 0x2c REL32 _W30_Callee_7222c0
// RELOC: 0x27 DIR32 _g_exe_00bf664c
extern "C" void Y_722e30(int a, int b, int c, int d) {
    W30_PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_00bf664c;
    W30_Callee_7222c0(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x00722eb0 _Y_722eb0 size=57
// RELOC: 0x31 REL32 _W30_Callee_721a20
// RELOC: 0x9 DIR32 _g_exe_00c56dc8
// RELOC: 0x2c DIR32 _g_exe_00bf662c
extern "C" void Y_722eb0(int a, int b, int c, int d) {
    W30_PayloadFloat loc = { &g_exe_00bf662c, g_exe_00c56dc8, d };
    W30_Callee_721a20(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x007230d0 _FUN_7230d0 size=1
extern "C" void FUN_7230d0(void) {}

// FUNCTION: SpinTires.exe 0x00723c40 _FUN_723c40 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_723c40(u32 p) { W30_SetTls28(p); }

// FUNCTION: SpinTires.exe 0x00723cc0 _FUN_723cc0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_723cc0(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00723cf0 @FUN_723cf0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_723cf0(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00725db0 _FUN_725db0@16 size=3
extern "C" void __stdcall FUN_725db0(int a0, int a1, int a2, int a3) {}

// FUNCTION: SpinTires.exe 0x00725dc0 @FUN_725dc0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_725dc0(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00725dd0 ?ConstructVt@W30_CtorVt_725dd0@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_725dd0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_725dd0, m_size, 0x04);
void* W30_CtorVt_725dd0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00725e10 ?ConstructVt@W30_CtorVt_725e10@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_725e10 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_725e10, m_size, 0x04);
void* W30_CtorVt_725e10::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00726c40 _Y_726c40 size=52
// RELOC: 0x2c REL32 _W30_Callee_725720
// RELOC: 0x27 DIR32 _g_exe_00bf664c
extern "C" void Y_726c40(int a, int b, int c, int d) {
    W30_PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_00bf664c;
    W30_Callee_725720(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x00726cc0 _Y_726cc0 size=57
// RELOC: 0x31 REL32 _W30_Callee_724cf0
// RELOC: 0x9 DIR32 _g_exe_00c56dc8
// RELOC: 0x2c DIR32 _g_exe_00bf662c
extern "C" void Y_726cc0(int a, int b, int c, int d) {
    W30_PayloadFloat loc = { &g_exe_00bf662c, g_exe_00c56dc8, d };
    W30_Callee_724cf0(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x00726e70 _FUN_726e70 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_726e70(u32 p) { W30_SetTls28(p); }

// FUNCTION: SpinTires.exe 0x00726ed0 _FUN_726ed0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_726ed0(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00726f00 @FUN_726f00@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_726f00(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00728300 _W_728300@16 size=31
// RELOC: 0x15 REL32 _W30_Callee_727ec0
extern "C" void __stdcall W_728300(int a, int b, int c, int d) {
    W30_Callee_727ec0(a, b, c, d);
}

// FUNCTION: SpinTires.exe 0x00728370 @FUN_728370@4 size=3
extern "C" void* __fastcall FUN_728370(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x00728380 ?ConstructVt@W30_CtorVt_728380@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_728380 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_728380, m_size, 0x04);
void* W30_CtorVt_728380::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00728880 ?sqrt_728880@exe_z@@YAMM@Z size=18
float __cdecl sqrt_728880(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007288a0 ?rsqrt_7288a0@exe_z@@YAMM@Z size=30
float __cdecl rsqrt_7288a0(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x00729cc0 _W_729cc0@16 size=31
// RELOC: 0x15 REL32 _W30_Callee_729a00
extern "C" void __stdcall W_729cc0(int a, int b, int c, int d) {
    W30_Callee_729a00(a, b, c, d);
}

// FUNCTION: SpinTires.exe 0x00729d70 _FUN_729d70 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_729d70(u32 p) { W30_SetTls28(p); }

// FUNCTION: SpinTires.exe 0x00729dd0 _FUN_729dd0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_729dd0(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00729e00 @FUN_729e00@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_729e00(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00729e40 @FUN_729e40@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_729e40(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00729f50 _FUN_729f50@16 size=3
extern "C" void __stdcall FUN_729f50(int a0, int a1, int a2, int a3) {}

// FUNCTION: SpinTires.exe 0x00729f60 ?ConstructVt@W30_CtorVt_729f60@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_729f60 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_729f60, m_size, 0x04);
void* W30_CtorVt_729f60::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0072a430 ?ConstructVt@W30_CtorVt_72a430@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_72a430 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_72a430, m_size, 0x04);
void* W30_CtorVt_72a430::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0072a4b0 _Y_72a4b0 size=52
// RELOC: 0x2c REL32 _W30_Callee_729a00
// RELOC: 0x27 DIR32 _g_exe_00bf664c
extern "C" void Y_72a4b0(int a, int b, int c, int d) {
    W30_PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_00bf664c;
    W30_Callee_729a00(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x0072a530 _Y_72a530 size=57
// RELOC: 0x31 REL32 _W30_Callee_7294a0
// RELOC: 0x9 DIR32 _g_exe_00c56dc8
// RELOC: 0x2c DIR32 _g_exe_00bf662c
extern "C" void Y_72a530(int a, int b, int c, int d) {
    W30_PayloadFloat loc = { &g_exe_00bf662c, g_exe_00c56dc8, d };
    W30_Callee_7294a0(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x0072a6e0 _FUN_72a6e0 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_72a6e0(u32 p) { W30_SetTls28(p); }

// FUNCTION: SpinTires.exe 0x0072a750 _FUN_72a750 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_72a750(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x0072a780 @FUN_72a780@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_72a780(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x0072b7c0 _FUN_72b7c0@16 size=3
extern "C" void __stdcall FUN_72b7c0(int a0, int a1, int a2, int a3) {}

// FUNCTION: SpinTires.exe 0x0072b7d0 @FUN_72b7d0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_72b7d0(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x0072b7e0 ?ConstructVt@W30_CtorVt_72b7e0@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_72b7e0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_72b7e0, m_size, 0x04);
void* W30_CtorVt_72b7e0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0072b860 _Y_72b860 size=52
// RELOC: 0x2c REL32 _W30_Callee_72aa10
// RELOC: 0x27 DIR32 _g_exe_00bf664c
extern "C" void Y_72b860(int a, int b, int c, int d) {
    W30_PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_00bf664c;
    W30_Callee_72aa10(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x0072b8a0 ?ConstructVt@W30_CtorVt_72b8a0@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_72b8a0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_72b8a0, m_size, 0x04);
void* W30_CtorVt_72b8a0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0072bf70 _Y_72bf70 size=57
// RELOC: 0x31 REL32 _W30_Callee_72b0e0
// RELOC: 0x9 DIR32 _g_exe_00c56dc8
// RELOC: 0x2c DIR32 _g_exe_00bf662c
extern "C" void Y_72bf70(int a, int b, int c, int d) {
    W30_PayloadFloat loc = { &g_exe_00bf662c, g_exe_00c56dc8, d };
    W30_Callee_72b0e0(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x0072c120 ?sqrt_72c120@exe_z@@YAMM@Z size=18
float __cdecl sqrt_72c120(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x0072c140 ?rsqrt_72c140@exe_z@@YAMM@Z size=30
float __cdecl rsqrt_72c140(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x0072d380 _W_72d380@16 size=31
// RELOC: 0x15 REL32 _W30_Callee_72d0e0
extern "C" void __stdcall W_72d380(int a, int b, int c, int d) {
    W30_Callee_72d0e0(a, b, c, d);
}

// FUNCTION: SpinTires.exe 0x0072d430 _FUN_72d430 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_72d430(u32 p) { W30_SetTls28(p); }

// FUNCTION: SpinTires.exe 0x0072d490 _FUN_72d490 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_72d490(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x0072d4c0 @FUN_72d4c0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_72d4c0(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x0072d600 _FUN_72d600@16 size=3
extern "C" void __stdcall FUN_72d600(int a0, int a1, int a2, int a3) {}

// FUNCTION: SpinTires.exe 0x0072d610 @FUN_72d610@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_72d610(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x0072d620 ?ConstructVt@W30_CtorVt_72d620@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_72d620 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_72d620, m_size, 0x04);
void* W30_CtorVt_72d620::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0072d660 ?ConstructVt@W30_CtorVt_72d660@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_72d660 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_72d660, m_size, 0x04);
void* W30_CtorVt_72d660::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0072e070 _Y_72e070 size=52
// RELOC: 0x2c REL32 _W30_Callee_72d0e0
// RELOC: 0x27 DIR32 _g_exe_00bf664c
extern "C" void Y_72e070(int a, int b, int c, int d) {
    W30_PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_00bf664c;
    W30_Callee_72d0e0(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x0072e0f0 _Y_72e0f0 size=57
// RELOC: 0x31 REL32 _W30_Callee_72cbc0
// RELOC: 0x9 DIR32 _g_exe_00c56dc8
// RELOC: 0x2c DIR32 _g_exe_00bf662c
extern "C" void Y_72e0f0(int a, int b, int c, int d) {
    W30_PayloadFloat loc = { &g_exe_00bf662c, g_exe_00c56dc8, d };
    W30_Callee_72cbc0(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x0072e2a0 ?sqrt_72e2a0@exe_z@@YAMM@Z size=18
float __cdecl sqrt_72e2a0(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x0072e2c0 ?rsqrt_72e2c0@exe_z@@YAMM@Z size=30
float __cdecl rsqrt_72e2c0(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x0072ebf0 _W_72ebf0@16 size=31
// RELOC: 0x15 REL32 _W30_Callee_72ea60
extern "C" void __stdcall W_72ebf0(int a, int b, int c, int d) {
    W30_Callee_72ea60(a, b, c, d);
}

// FUNCTION: SpinTires.exe 0x0072ec10 _FUN_72ec10 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_72ec10(u32 p) { W30_SetTls28(p); }

// FUNCTION: SpinTires.exe 0x0072ec70 _FUN_72ec70 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_72ec70(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x0072eca0 @FUN_72eca0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_72eca0(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x0072ecb0 ?ConstructVt@W30_CtorVt_72ecb0@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_72ecb0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_72ecb0, m_size, 0x04);
void* W30_CtorVt_72ecb0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0072ee90 ?second_72ee90@exe_z@@YAHHH@Z size=5
int __cdecl second_72ee90(int a, int b) { return b; }

// FUNCTION: SpinTires.exe 0x0072ef30 _FUN_72ef30 size=1
extern "C" void FUN_72ef30(void) {}

// FUNCTION: SpinTires.exe 0x0072f500 _FUN_72f500 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_72f500(u32 p) { W30_SetTls28(p); }

// FUNCTION: SpinTires.exe 0x0072f560 _FUN_72f560 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_72f560(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x0072f590 @FUN_72f590@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_72f590(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x0072fe10 _W_72fe10@16 size=31
// RELOC: 0x15 REL32 _W30_Callee_72fa90
extern "C" void __stdcall W_72fe10(int a, int b, int c, int d) {
    W30_Callee_72fa90(a, b, c, d);
}

// FUNCTION: SpinTires.exe 0x00730130 _Y_730130@16 size=31
// RELOC: 0x15 REL32 _W30_Callee_72fe30
extern "C" void __stdcall Y_730130(int a, int b, int c, int d) { W30_Callee_72fe30(a, b, c, d); }

// FUNCTION: SpinTires.exe 0x007301b0 ?ConstructVt@W30_CtorVt_7301b0@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_7301b0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_7301b0, m_size, 0x04);
void* W30_CtorVt_7301b0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00730210 ?sqrt_730210@exe_z@@YAMM@Z size=18
float __cdecl sqrt_730210(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x00730230 ?rsqrt_730230@exe_z@@YAMM@Z size=30
float __cdecl rsqrt_730230(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x00731360 @FUN_731360@4 size=3
extern "C" void* __fastcall FUN_731360(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x00732070 _FUN_732070 size=1
extern "C" void FUN_732070(void) {}

// FUNCTION: SpinTires.exe 0x00732080 _FUN_732080 size=1
extern "C" void FUN_732080(void) {}

// FUNCTION: SpinTires.exe 0x00732090 _FUN_732090 size=1
extern "C" void FUN_732090(void) {}

// FUNCTION: SpinTires.exe 0x007320a0 _FUN_7320a0 size=1
extern "C" void FUN_7320a0(void) {}

// FUNCTION: SpinTires.exe 0x007320b0 _FUN_7320b0 size=1
extern "C" void FUN_7320b0(void) {}

// FUNCTION: SpinTires.exe 0x007320c0 _FUN_7320c0 size=1
extern "C" void FUN_7320c0(void) {}

// FUNCTION: SpinTires.exe 0x00732b30 _FUN_732b30 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_732b30(u32 p) { W30_SetTls28(p); }

// FUNCTION: SpinTires.exe 0x00732bb0 _FUN_732bb0@16 size=3
extern "C" void __stdcall FUN_732bb0(int a0, int a1, int a2, int a3) {}

// FUNCTION: SpinTires.exe 0x00732c00 _FUN_732c00@16 size=3
extern "C" void __stdcall FUN_732c00(int a0, int a1, int a2, int a3) {}

// FUNCTION: SpinTires.exe 0x00732c10 _FUN_732c10 size=1
extern "C" void FUN_732c10(void) {}

// FUNCTION: SpinTires.exe 0x00732c20 _FUN_732c20@20 size=3
extern "C" void __stdcall FUN_732c20(int,int,int,int,int) {}

// FUNCTION: SpinTires.exe 0x00732c30 _FUN_732c30 size=1
extern "C" void FUN_732c30(void) {}

// FUNCTION: SpinTires.exe 0x00732e70 _FUN_732e70 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_732e70(u32 p) { W30_SetTls28(p); }

// FUNCTION: SpinTires.exe 0x00732ea0 @FUN_732ea0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_732ea0(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00732eb0 _FUN_732eb0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_732eb0(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00732ee0 ?ConstructVt@W30_CtorVt_732ee0@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_732ee0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_732ee0, m_size, 0x04);
void* W30_CtorVt_732ee0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00732f20 @FUN_732f20@4 size=4
extern "C" u8* __fastcall FUN_732f20(void* self) { return (u8*)self + 48; }

// FUNCTION: SpinTires.exe 0x00732f30 @FUN_732f30@4 size=4
extern "C" u8* __fastcall FUN_732f30(void* self) { return (u8*)self + 32; }

// FUNCTION: SpinTires.exe 0x007339f0 @FUN_7339f0@4 size=3
extern "C" void* __fastcall FUN_7339f0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x00733a00 ?get@W30_Acc_733a00@exe_z@@QAEPAXXZ size=4
struct W30_Acc_733a00 { char m_pad[64]; void* m_field; void* get(); };
void* W30_Acc_733a00::get() { return &m_field; }

// FUNCTION: SpinTires.exe 0x00733a10 @FUN_733a10@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_733a10(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00733a20 @FUN_733a20@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_733a20(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00733a30 _FUN_733a30 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_733a30(u32 p) { W30_SetTls28(p); }

// FUNCTION: SpinTires.exe 0x00733a60 _Y_733a60 size=52
// RELOC: 0x2c REL32 _W30_Callee_733690
// RELOC: 0x27 DIR32 _g_exe_00bf664c
extern "C" void Y_733a60(int a, int b, int c, int d) {
    W30_PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_00bf664c;
    W30_Callee_733690(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x00733aa0 _Y_733aa0 size=57
// RELOC: 0x31 REL32 _W30_Callee_7335a0
// RELOC: 0x9 DIR32 _g_exe_00c56dc8
// RELOC: 0x2c DIR32 _g_exe_00bf662c
extern "C" void Y_733aa0(int a, int b, int c, int d) {
    W30_PayloadFloat loc = { &g_exe_00bf662c, g_exe_00c56dc8, d };
    W30_Callee_7335a0(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x00733e30 _FUN_733e30 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_733e30(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00733e60 ?ConstructVt@W30_CtorVt_733e60@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_733e60 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_733e60, m_size, 0x04);
void* W30_CtorVt_733e60::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00734010 ?ConstructVt@W30_CtorVt_734010@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_734010 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_734010, m_size, 0x04);
void* W30_CtorVt_734010::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00734290 @FUN_734290@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_734290(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00734390 ?ConstructVt@W30_CtorVt_734390@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_734390 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_734390, m_size, 0x04);
void* W30_CtorVt_734390::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007343e0 @FUN_7343e0@4 size=4
extern "C" u32 __fastcall FUN_7343e0(const void* self) { return *(const u32*)((const u8*)self + 4); }

// FUNCTION: SpinTires.exe 0x007343f0 ?get@W30_Acc_7343f0@exe_z@@QAEPAXXZ size=3
struct W30_Acc_7343f0 { void* m_p; void* get(); };
void* W30_Acc_7343f0::get() { return m_p; }

// FUNCTION: SpinTires.exe 0x00734420 _FUN_734420 size=1
extern "C" void FUN_734420(void) {}

// FUNCTION: SpinTires.exe 0x00735100 ?RemoveAt@W30_RemoveAt_735100@exe_z@@QAEXH@Z size=49
struct W30_RemoveAt_735100 { int* m_first; int m_count; void RemoveAt(int index); };
DECOMP_OFFSET_ASSERT(W30_RemoveAt_735100, m_count, 0x04);
void W30_RemoveAt_735100::RemoveAt(int index) {
    --m_count;
    if (m_count != index) {
        int* q = m_first + m_count * 2;
        int* p = m_first + index * 2;
        for (int i = 0; i != 2; ++i) p[i] = q[i];
    }
}

// FUNCTION: SpinTires.exe 0x00735140 ?Grow@W30_GrowVec_735140@exe_z@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _W30_Callee_5973d0
struct W30_GrowVec_735140 { u8 m_pad[8]; u32 m_cap; int Grow(void* alloc, int desired); };
DECOMP_OFFSET_ASSERT(W30_GrowVec_735140, m_cap, 0x08);
int W30_GrowVec_735140::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) {
            next = desired;
        }
        return W30_Callee_5973d0(alloc, this, next, 8);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00735180 ?MakeRoom@W30_MakeRoomAlloc_735180@exe_z@@QAEPAUW30_Elem8@2@PAX@Z size=48
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_MakeRoomAlloc_735180 { W30_Elem8* m_first; int m_count; u32 m_cap; W30_Elem8* MakeRoom(void* alloc); };
DECOMP_OFFSET_ASSERT(W30_MakeRoomAlloc_735180, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_MakeRoomAlloc_735180, m_cap, 0x08);
W30_Elem8* W30_MakeRoomAlloc_735180::MakeRoom(void* alloc) {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(alloc, this, 8);
    }
    return &m_first[m_count++];
}

// FUNCTION: SpinTires.exe 0x007351f0 ?Reserve@W30_Vec8B_7351f0@exe_z@@QAEHH@Z size=49
// RELOC: 0x22 REL32 _W30_Callee_5973d0
// RELOC: 0x1d DIR32 _g_exe_00c9d034
struct W30_Vec8B_7351f0 { u8 m_pad[8]; u32 m_cap; int Reserve(int n); };
DECOMP_OFFSET_ASSERT(W30_Vec8B_7351f0, m_cap, 0x08);
int W30_Vec8B_7351f0::Reserve(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) { cap = n; }
        return W30_Callee_5973d0(&g_exe_00c9d034, this, cap, 8);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00735230 ?MakeRoom@W30_MakeRoom_735230@exe_z@@QAEPAUW30_Elem8@2@XZ size=46
// RELOC: 0x19 REL32 _W30_Callee_597460
// RELOC: 0x14 DIR32 _g_exe_00c9d034
struct W30_MakeRoom_735230 { W30_Elem8* m_first; int m_count; u32 m_cap; W30_Elem8* MakeRoom(); };
DECOMP_OFFSET_ASSERT(W30_MakeRoom_735230, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_MakeRoom_735230, m_cap, 0x08);
W30_Elem8* W30_MakeRoom_735230::MakeRoom() {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(&g_exe_00c9d034, this, 8);
    }
    return &m_first[m_count++];
}

// FUNCTION: SpinTires.exe 0x00735300 @FUN_735300@4 size=4
extern "C" u32 __fastcall FUN_735300(const void* self) { return *(const u32*)((const u8*)self + 4); }

// FUNCTION: SpinTires.exe 0x00735310 ?get@W30_Acc_735310@exe_z@@QAEPAXXZ size=3
struct W30_Acc_735310 { void* m_p; void* get(); };
void* W30_Acc_735310::get() { return m_p; }

// FUNCTION: SpinTires.exe 0x00735340 _FUN_735340 size=1
extern "C" void FUN_735340(void) {}

// FUNCTION: SpinTires.exe 0x00735360 _FUN_735360 size=1
extern "C" void FUN_735360(void) {}

// FUNCTION: SpinTires.exe 0x00735390 _FUN_735390 size=1
extern "C" void FUN_735390(void) {}

// FUNCTION: SpinTires.exe 0x007353a0 _FUN_7353a0 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_7353a0(u32 p) { W30_SetTls28(p); }

// FUNCTION: SpinTires.exe 0x00736340 ?Grow@W30_GrowVec_736340@exe_z@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _W30_Callee_5973d0
struct W30_GrowVec_736340 { u8 m_pad[8]; u32 m_cap; int Grow(void* alloc, int desired); };
DECOMP_OFFSET_ASSERT(W30_GrowVec_736340, m_cap, 0x08);
int W30_GrowVec_736340::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) {
            next = desired;
        }
        return W30_Callee_5973d0(alloc, this, next, 8);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x007363d0 ?Reserve@W30_Vec8B_7363d0@exe_z@@QAEHH@Z size=49
// RELOC: 0x22 REL32 _W30_Callee_5973d0
// RELOC: 0x1d DIR32 _g_exe_00c9d034
struct W30_Vec8B_7363d0 { u8 m_pad[8]; u32 m_cap; int Reserve(int n); };
DECOMP_OFFSET_ASSERT(W30_Vec8B_7363d0, m_cap, 0x08);
int W30_Vec8B_7363d0::Reserve(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) { cap = n; }
        return W30_Callee_5973d0(&g_exe_00c9d034, this, cap, 8);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00736410 ?ReleaseWithAlloc@W30_TagBufVec_736410@exe_z@@QAEXPAX@Z size=60
struct W30_TagBufVec_736410 {
    void* m_data; int m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W30_TagBufVec_736410, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_TagBufVec_736410, m_cap, 0x08);
void W30_TagBufVec_736410::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtbl28* vt = *(W30_DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00736450 _Y_736450 size=52
// RELOC: 0x2c REL32 _W30_Callee_735dd0
// RELOC: 0x27 DIR32 _g_exe_00bf664c
extern "C" void Y_736450(int a, int b, int c, int d) {
    W30_PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_00bf664c;
    W30_Callee_735dd0(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x00736490 _Y_736490 size=57
// RELOC: 0x31 REL32 _W30_Callee_735770
// RELOC: 0x9 DIR32 _g_exe_00c56dc8
// RELOC: 0x2c DIR32 _g_exe_00bf662c
extern "C" void Y_736490(int a, int b, int c, int d) {
    W30_PayloadFloat loc = { &g_exe_00bf662c, g_exe_00c56dc8, d };
    W30_Callee_735770(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x007365d0 ?Release@W30_RelVec_7365d0@exe_z@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_RelVec_7365d0 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_7365d0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_7365d0, m_cap, 0x08);
void W30_RelVec_7365d0::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00736610 ?Release@W30_RelVec_736610@exe_z@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_RelVec_736610 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_736610, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_736610, m_cap, 0x08);
void W30_RelVec_736610::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00736670 ?Release@W30_RelVec_736670@exe_z@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_RelVec_736670 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_736670, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_736670, m_cap, 0x08);
void W30_RelVec_736670::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007366b0 _FUN_7366b0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_7366b0(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x007367b0 _FUN_7367b0@16 size=3
extern "C" void __stdcall FUN_7367b0(int a0, int a1, int a2, int a3) {}

// FUNCTION: SpinTires.exe 0x00737a50 ?get@W30_Acc_737a50@exe_z@@QAEPAXXZ size=3
struct W30_Acc_737a50 { void* m_p; void* get(); };
void* W30_Acc_737a50::get() { return m_p; }

// FUNCTION: SpinTires.exe 0x00737a60 @FUN_737a60@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_737a60(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00737a70 @FUN_737a70@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_737a70(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00737a80 _FUN_737a80 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_737a80(u32 p) { W30_SetTls28(p); }

// FUNCTION: SpinTires.exe 0x00737ab0 _FUN_737ab0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_737ab0(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00737ae0 ?ConstructVt@W30_CtorVt_737ae0@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_737ae0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_737ae0, m_size, 0x04);
void* W30_CtorVt_737ae0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00737b20 _Y_737b20 size=52
// RELOC: 0x2c REL32 _W30_Callee_737810
// RELOC: 0x27 DIR32 _g_exe_00bf664c
extern "C" void Y_737b20(int a, int b, int c, int d) {
    W30_PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_00bf664c;
    W30_Callee_737810(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x00737b60 _Y_737b60 size=57
// RELOC: 0x31 REL32 _W30_Callee_737530
// RELOC: 0x9 DIR32 _g_exe_00c56dc8
// RELOC: 0x2c DIR32 _g_exe_00bf662c
extern "C" void Y_737b60(int a, int b, int c, int d) {
    W30_PayloadFloat loc = { &g_exe_00bf662c, g_exe_00c56dc8, d };
    W30_Callee_737530(b, a, c, &loc);
}

// FUNCTION: SpinTires.exe 0x00737d70 ?ConstructVt@W30_CtorVt_737d70@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_737d70 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_737d70, m_size, 0x04);
void* W30_CtorVt_737d70::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00737f50 @FUN_737f50@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_737f50(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00738050 ?ConstructVt@W30_CtorVt_738050@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_738050 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_738050, m_size, 0x04);
void* W30_CtorVt_738050::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00738580 _FUN_738580 size=1
extern "C" void FUN_738580(void) {}

// FUNCTION: SpinTires.exe 0x00738590 _FUN_738590 size=1
extern "C" void FUN_738590(void) {}

// FUNCTION: SpinTires.exe 0x007385a0 _FUN_7385a0 size=1
extern "C" void FUN_7385a0(void) {}

// FUNCTION: SpinTires.exe 0x007385f0 @FUN_7385f0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_7385f0(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00738600 _FUN_738600@16 size=3
extern "C" void __stdcall FUN_738600(int a0, int a1, int a2, int a3) {}

// FUNCTION: SpinTires.exe 0x00738610 _FUN_738610@16 size=3
extern "C" void __stdcall FUN_738610(int a0, int a1, int a2, int a3) {}

// FUNCTION: SpinTires.exe 0x00738620 _FUN_738620@20 size=3
extern "C" void __stdcall FUN_738620(int,int,int,int,int) {}

// FUNCTION: SpinTires.exe 0x00738630 _FUN_738630@16 size=3
extern "C" void __stdcall FUN_738630(int a0, int a1, int a2, int a3) {}

// FUNCTION: SpinTires.exe 0x00738640 _FUN_738640@4 size=3
extern "C" void __stdcall FUN_738640(void* a) {}

// FUNCTION: SpinTires.exe 0x00738650 _FUN_738650 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_738650(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00738680 ?ConstructVt@W30_CtorVt_738680@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_738680 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_738680, m_size, 0x04);
void* W30_CtorVt_738680::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007386c0 ?Get_23c0@W30_Addr_7386c0@exe_z@@QAEPAEXZ size=4
struct W30_Addr_7386c0 { char m_pad[80]; u8 m_value; u8* Get_23c0(); };
u8* W30_Addr_7386c0::Get_23c0() { return &m_value; }

// FUNCTION: SpinTires.exe 0x007386d0 ?Get_23c0@W30_Addr_7386d0@exe_z@@QAEPAEXZ size=4
struct W30_Addr_7386d0 { char m_pad[80]; u8 m_value; u8* Get_23c0(); };
u8* W30_Addr_7386d0::Get_23c0() { return &m_value; }

// FUNCTION: SpinTires.exe 0x007386e0 _FUN_7386e0 size=1
extern "C" void FUN_7386e0(void) {}

// FUNCTION: SpinTires.exe 0x007386f0 _FUN_7386f0 size=1
extern "C" void FUN_7386f0(void) {}

// FUNCTION: SpinTires.exe 0x0073b7b0 @FUN_73b7b0@4 size=4
extern "C" u32 __fastcall FUN_73b7b0(const void* self) { return *(const u32*)((const u8*)self + 20); }

// FUNCTION: SpinTires.exe 0x0073b7c0 @FUN_73b7c0@4 size=3
extern "C" void* __fastcall FUN_73b7c0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0073b7d0 ?Ptr@W30_Ptr_73b7d0@exe_z@@QAEPAEXZ size=7
struct W30_Ptr_73b7d0 { char m_pad[512]; u8 m_dummy; u8* Ptr(); };
u8* W30_Ptr_73b7d0::Ptr() { return (u8*)this + 512; }

// FUNCTION: SpinTires.exe 0x0073b8d0 @FUN_73b8d0@4 size=5
extern "C" int __fastcall FUN_73b8d0(const char* self) { return *(const signed char*)(self + 26); }

// FUNCTION: SpinTires.exe 0x0073b8e0 @FUN_73b8e0@4 size=3
extern "C" float __fastcall FUN_73b8e0(const void* self) { return *(const float*)self; }

// FUNCTION: SpinTires.exe 0x0073b900 ?get@W30_ByteCell_73b900@exe_z@@QBEHXZ size=4
struct W30_ByteCell_73b900 { u8 m_value; int get() const; };
int W30_ByteCell_73b900::get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x0073b940 @FUN_73b940@4 size=4
extern "C" u32 __fastcall FUN_73b940(const void* self) { return *(const u32*)((const u8*)self + 4); }

// FUNCTION: SpinTires.exe 0x0073b970 @FUN_73b970@4 size=4
extern "C" u32 __fastcall FUN_73b970(const void* self) { return *(const u32*)((const u8*)self + 4); }

// FUNCTION: SpinTires.exe 0x0073b980 @FUN_73b980@4 size=3
extern "C" void* __fastcall FUN_73b980(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0073b990 ?get@W30_Acc_73b990@exe_z@@QAEPAXXZ size=3
struct W30_Acc_73b990 { void* m_p; void* get(); };
void* W30_Acc_73b990::get() { return m_p; }

// FUNCTION: SpinTires.exe 0x0073b9a0 @FUN_73b9a0@4 size=3
extern "C" void* __fastcall FUN_73b9a0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0073b9c0 @FUN_73b9c0@4 size=3
extern "C" void* __fastcall FUN_73b9c0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0073b9e0 _FUN_73b9e0 size=1
extern "C" void FUN_73b9e0(void) {}

// FUNCTION: SpinTires.exe 0x0073ba00 _FUN_73ba00 size=1
extern "C" void FUN_73ba00(void) {}

// FUNCTION: SpinTires.exe 0x0073ba40 ?Grow@W30_GrowVec_73ba40@exe_z@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _W30_Callee_5973d0
struct W30_GrowVec_73ba40 { u8 m_pad[8]; u32 m_cap; int Grow(void* alloc, int desired); };
DECOMP_OFFSET_ASSERT(W30_GrowVec_73ba40, m_cap, 0x08);
int W30_GrowVec_73ba40::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) {
            next = desired;
        }
        return W30_Callee_5973d0(alloc, this, next, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x0073bae0 @FUN_73bae0@4 size=3
extern "C" void* __fastcall FUN_73bae0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0073bb10 @FUN_73bb10@4 size=3
extern "C" void* __fastcall FUN_73bb10(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0073bba0 ?RemoveAt@W30_RemoveAt_73bba0@exe_z@@QAEXH@Z size=49
struct W30_RemoveAt_73bba0 { int* m_first; int m_count; void RemoveAt(int index); };
DECOMP_OFFSET_ASSERT(W30_RemoveAt_73bba0, m_count, 0x04);
void W30_RemoveAt_73bba0::RemoveAt(int index) {
    --m_count;
    if (m_count != index) {
        int* q = m_first + m_count * 2;
        int* p = m_first + index * 2;
        for (int i = 0; i != 2; ++i) p[i] = q[i];
    }
}

// FUNCTION: SpinTires.exe 0x0073bbe0 ?MakeRoom@W30_MakeRoomAlloc_73bbe0@exe_z@@QAEPAUW30_Elem8@2@PAX@Z size=48
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_MakeRoomAlloc_73bbe0 { W30_Elem8* m_first; int m_count; u32 m_cap; W30_Elem8* MakeRoom(void* alloc); };
DECOMP_OFFSET_ASSERT(W30_MakeRoomAlloc_73bbe0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_MakeRoomAlloc_73bbe0, m_cap, 0x08);
W30_Elem8* W30_MakeRoomAlloc_73bbe0::MakeRoom(void* alloc) {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(alloc, this, 8);
    }
    return &m_first[m_count++];
}

// FUNCTION: SpinTires.exe 0x0073bc30 ?Push@W30_PushView_73bc30@exe_z@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_73bc30 { s32* m_data; int m_size; u32 m_cap; s32* Push(void* alloc, s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_73bc30, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_73bc30, m_cap, 0x08);
s32* W30_PushView_73bc30::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x0073bd00 ?tls_73bd00@exe_z@@YAXH@Z size=28
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
struct W30_DispatchVtbl_73bd00 { virtual void slot0(); virtual void slot1(int arg); };
struct W30_TlsDispatch_73bd00 { u8 m_pad[0x2c]; W30_DispatchVtbl_73bd00* m_dispatch; };
DECOMP_OFFSET_ASSERT(W30_TlsDispatch_73bd00, m_dispatch, 0x2c);
void __cdecl tls_73bd00(int arg) {
    W30_TlsDispatch_73bd00* obj = (W30_TlsDispatch_73bd00*)TlsGetValue(g_TlsIdx_00CBA834);
    obj->m_dispatch->slot1(arg);
}

// FUNCTION: SpinTires.exe 0x0073bd20 _FUN_73bd20 size=33
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_73bd20(void* a, void* b) {
    W30_TlsContext28* heap = (W30_TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    ((W30_AllocVt8*)heap->m_obj)->Free(a, (u32)b);
}

// FUNCTION: SpinTires.exe 0x0073be50 ?MakeRoom@W30_MakeRoom_73be50@exe_z@@QAEPAUW30_Elem8@2@XZ size=46
// RELOC: 0x19 REL32 _W30_Callee_597460
// RELOC: 0x14 DIR32 _g_exe_00c9d034
struct W30_MakeRoom_73be50 { W30_Elem8* m_first; int m_count; u32 m_cap; W30_Elem8* MakeRoom(); };
DECOMP_OFFSET_ASSERT(W30_MakeRoom_73be50, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_MakeRoom_73be50, m_cap, 0x08);
W30_Elem8* W30_MakeRoom_73be50::MakeRoom() {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(&g_exe_00c9d034, this, 8);
    }
    return &m_first[m_count++];
}

// FUNCTION: SpinTires.exe 0x0073be80 ?Push4@W30_PushView_73be80@exe_z@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_73be80 { s32* m_data; int m_size; u32 m_cap; s32* Push4(s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_73be80, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_73be80, m_cap, 0x08);
s32* W30_PushView_73be80::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x0073d360 ?Push@W30_PushBack_73d360@exe_z@@QAEPAHPAX@Z size=48
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushBack_73d360 { int* m_data; int m_count; u32 m_cap; int* Push(void* alloc); };
DECOMP_OFFSET_ASSERT(W30_PushBack_73d360, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushBack_73d360, m_cap, 0x08);
int* W30_PushBack_73d360::Push(void* alloc) {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(alloc, this, 4);
    }
    return &m_data[m_count++];
}

// FUNCTION: SpinTires.exe 0x0073d390 ?GrowGlobal@W30_GrowVec_73d390@exe_z@@QAEHH@Z size=49
// RELOC: 0x22 REL32 _W30_Callee_5973d0
struct W30_GrowVec_73d390 { u8 m_pad[8]; u32 m_cap; int GrowGlobal(int desired); };
DECOMP_OFFSET_ASSERT(W30_GrowVec_73d390, m_cap, 0x08);
int W30_GrowVec_73d390::GrowGlobal(int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) {
            next = desired;
        }
        return W30_Callee_5973d0((void*)0x00c9d034, this, next, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x0073d3d0 ?Push@W30_PushBack_73d3d0@exe_z@@QAEPAHXZ size=46
// RELOC: 0x19 REL32 _W30_Callee_597460
// RELOC: 0x14 DIR32 _g_exe_00c9d034
struct W30_PushBack_73d3d0 { int* m_data; int m_count; u32 m_cap; int* Push(); };
DECOMP_OFFSET_ASSERT(W30_PushBack_73d3d0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushBack_73d3d0, m_cap, 0x08);
int* W30_PushBack_73d3d0::Push() {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(&g_exe_00c9d034, this, 4);
    }
    return &m_data[m_count++];
}

// FUNCTION: SpinTires.exe 0x0073d460 ?get@W30_Acc_73d460@exe_z@@QBEIXZ size=4
struct W30_Acc_73d460 { char m_pad[28]; u32 m_v; u32 get() const; };
u32 W30_Acc_73d460::get() const { return m_v; }

// FUNCTION: SpinTires.exe 0x0073d510 @FUN_73d510@4 size=11
extern "C" void* __fastcall FUN_73d510(void* self) { if (self) return (char*)self + 20; return 0; }

// FUNCTION: SpinTires.exe 0x0073d520 _FUN_73d520 size=3
extern "C" s32 __cdecl FUN_73d520(void) { return 0; }

// FUNCTION: SpinTires.exe 0x0073dc00 _FUN_73dc00 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_73dc00(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x0073dca0 _FUN_73dca0@16 size=3
extern "C" void __stdcall FUN_73dca0(int a0, int a1, int a2, int a3) {}

// FUNCTION: SpinTires.exe 0x0073ee30 @FUN_73ee30@4 size=3
extern "C" void* __fastcall FUN_73ee30(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0073ee40 _FUN_73ee40 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_73ee40(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x0073ee70 ?ConstructVt@W30_CtorVt_73ee70@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_73ee70 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_73ee70, m_size, 0x04);
void* W30_CtorVt_73ee70::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0073f5a0 @FUN_73f5a0@4 size=3
extern "C" void* __fastcall FUN_73f5a0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0073fa40 _FUN_73fa40 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_73fa40(u32 p) { W30_SetTls28(p); }

// FUNCTION: SpinTires.exe 0x0073fa70 _FUN_73fa70 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_73fa70(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x0073faa0 ?ConstructVt@W30_CtorVt_73faa0@exe_z@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_73faa0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_73faa0, m_size, 0x04);
void* W30_CtorVt_73faa0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0073fae0 @FUN_73fae0@4 size=4
extern "C" u8* __fastcall FUN_73fae0(void* self) { return (u8*)self + 32; }

// FUNCTION: SpinTires.exe 0x0073fbb0 ?get@W30_Acc_73fbb0@exe_z@@QAEPAXXZ size=4
struct W30_Acc_73fbb0 { char m_pad[64]; void* m_field; void* get(); };
void* W30_Acc_73fbb0::get() { return &m_field; }

// ---------------------------------------------------------------------------
// Wave 30 skipped candidates (no 100.0% MATCH source; wall class + first
// differing instruction against the twin template / compiled shape):
//   0x00720760 ( 56B, twin of 0x005c9f20) [inline/call-set (REL32 callee divergence)]: no raw-byte difference from template (unrecovered template source)
//   0x007350d0 ( 36B, twin of 0x00902760) [inline/call-set (REL32 callee divergence)]: no raw-byte difference from template (unrecovered template source)
//   0x00735370 ( 21B, twin of 0x005c5f30) [inline/call-set (REL32 callee divergence)]: no raw-byte difference from template (unrecovered template source)
// ---------------------------------------------------------------------------
// === W30 HARVEST END ===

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

// ===========================================================================
// Wave 37: Havok hkpSymmetricAgentLinearCast / hkpSymmetricAgent templates
//   - staticLinearCast (252 B x 9 = 2,268 B)
//   - linearCast       (225 B x 3 =   675 B)
//   - processCollision (357 B x 9 = 3,213 B)
//   Total: 21 functions, 6,156 B
// ===========================================================================
namespace exe_z_hk {

#define Z_DECL_SLC(name) struct name { static void __cdecl innerStaticLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, hk_sym::HkFlipCastCollector*, hk_sym::HkFlipCastCollector*); }
#define Z_DECL_LC(name)  struct name { void __thiscall innerLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, hk_sym::HkFlipCastCollector*, hk_sym::HkFlipCastCollector*); }
#define Z_DECL_PC(name)  struct name { void __thiscall innerProcessCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*); }

Z_DECL_SLC(SLC_720640);
Z_DECL_SLC(SLC_722750);
Z_DECL_SLC(SLC_725cb0);
Z_DECL_SLC(SLC_729e50);
Z_DECL_SLC(SLC_72b6c0);
Z_DECL_SLC(SLC_72d500);
Z_DECL_SLC(SLC_733ae0);
Z_DECL_SLC(SLC_7364d0);
Z_DECL_SLC(SLC_737ba0);

Z_DECL_LC(LC_7342a0);
Z_DECL_LC(LC_736ac0);
Z_DECL_LC(LC_737f60);

Z_DECL_PC(PC_721040);
Z_DECL_PC(PC_722ef0);
Z_DECL_PC(PC_726d00);
Z_DECL_PC(PC_72a570);
Z_DECL_PC(PC_72bfb0);
Z_DECL_PC(PC_72e130);
Z_DECL_PC(PC_734050);
Z_DECL_PC(PC_736840);
Z_DECL_PC(PC_737db0);

#undef Z_DECL_SLC
#undef Z_DECL_LC
#undef Z_DECL_PC

} // namespace exe_z_hk

// staticLinearCast (252 B x 9 = 2,268 B)
// FUNCTION: SpinTires.exe 0x00720640 ?staticLinearCast@?$HkSymmetricAgent@USLC_720640@exe_z_hk@@@hk_sym@@SAXPBX0PBUHkLinearCastInput@2@PAX2@Z size=252
// RELOC: 0x50 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x7f DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xcb REL32 ?innerStaticLinearCast@SLC_720640@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
// RELOC: 0xef REL32 ?innerStaticLinearCast@SLC_720640@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::SLC_720640>::staticLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x00722750 ?staticLinearCast@?$HkSymmetricAgent@USLC_722750@exe_z_hk@@@hk_sym@@SAXPBX0PBUHkLinearCastInput@2@PAX2@Z size=252
// RELOC: 0x50 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x7f DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xcb REL32 ?innerStaticLinearCast@SLC_722750@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
// RELOC: 0xef REL32 ?innerStaticLinearCast@SLC_722750@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::SLC_722750>::staticLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x00725cb0 ?staticLinearCast@?$HkSymmetricAgent@USLC_725cb0@exe_z_hk@@@hk_sym@@SAXPBX0PBUHkLinearCastInput@2@PAX2@Z size=252
// RELOC: 0x50 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x7f DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xcb REL32 ?innerStaticLinearCast@SLC_725cb0@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
// RELOC: 0xef REL32 ?innerStaticLinearCast@SLC_725cb0@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::SLC_725cb0>::staticLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x00729e50 ?staticLinearCast@?$HkSymmetricAgent@USLC_729e50@exe_z_hk@@@hk_sym@@SAXPBX0PBUHkLinearCastInput@2@PAX2@Z size=252
// RELOC: 0x50 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x7f DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xcb REL32 ?innerStaticLinearCast@SLC_729e50@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
// RELOC: 0xef REL32 ?innerStaticLinearCast@SLC_729e50@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::SLC_729e50>::staticLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x0072b6c0 ?staticLinearCast@?$HkSymmetricAgent@USLC_72b6c0@exe_z_hk@@@hk_sym@@SAXPBX0PBUHkLinearCastInput@2@PAX2@Z size=252
// RELOC: 0x50 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x7f DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xcb REL32 ?innerStaticLinearCast@SLC_72b6c0@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
// RELOC: 0xef REL32 ?innerStaticLinearCast@SLC_72b6c0@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::SLC_72b6c0>::staticLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x0072d500 ?staticLinearCast@?$HkSymmetricAgent@USLC_72d500@exe_z_hk@@@hk_sym@@SAXPBX0PBUHkLinearCastInput@2@PAX2@Z size=252
// RELOC: 0x50 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x7f DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xcb REL32 ?innerStaticLinearCast@SLC_72d500@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
// RELOC: 0xef REL32 ?innerStaticLinearCast@SLC_72d500@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::SLC_72d500>::staticLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x00733ae0 ?staticLinearCast@?$HkSymmetricAgent@USLC_733ae0@exe_z_hk@@@hk_sym@@SAXPBX0PBUHkLinearCastInput@2@PAX2@Z size=252
// RELOC: 0x50 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x7f DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xcb REL32 ?innerStaticLinearCast@SLC_733ae0@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
// RELOC: 0xef REL32 ?innerStaticLinearCast@SLC_733ae0@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::SLC_733ae0>::staticLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x007364d0 ?staticLinearCast@?$HkSymmetricAgent@USLC_7364d0@exe_z_hk@@@hk_sym@@SAXPBX0PBUHkLinearCastInput@2@PAX2@Z size=252
// RELOC: 0x50 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x7f DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xcb REL32 ?innerStaticLinearCast@SLC_7364d0@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
// RELOC: 0xef REL32 ?innerStaticLinearCast@SLC_7364d0@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::SLC_7364d0>::staticLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x00737ba0 ?staticLinearCast@?$HkSymmetricAgent@USLC_737ba0@exe_z_hk@@@hk_sym@@SAXPBX0PBUHkLinearCastInput@2@PAX2@Z size=252
// RELOC: 0x50 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x7f DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xcb REL32 ?innerStaticLinearCast@SLC_737ba0@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
// RELOC: 0xef REL32 ?innerStaticLinearCast@SLC_737ba0@exe_z_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::SLC_737ba0>::staticLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// linearCast (225 B x 3 = 675 B)
// FUNCTION: SpinTires.exe 0x007342a0 ?linearCast@?$HkSymmetricAgent@ULC_7342a0@exe_z_hk@@@hk_sym@@QAEXPBX0PBUHkLinearCastInput@2@PAX2@Z size=225
// RELOC: 0x52 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x81 DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xd5 REL32 ?innerLinearCast@LC_7342a0@exe_z_hk@@QAEXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::LC_7342a0>::linearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x00736ac0 ?linearCast@?$HkSymmetricAgent@ULC_736ac0@exe_z_hk@@@hk_sym@@QAEXPBX0PBUHkLinearCastInput@2@PAX2@Z size=225
// RELOC: 0x52 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x81 DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xd5 REL32 ?innerLinearCast@LC_736ac0@exe_z_hk@@QAEXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::LC_736ac0>::linearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x00737f60 ?linearCast@?$HkSymmetricAgent@ULC_737f60@exe_z_hk@@@hk_sym@@QAEXPBX0PBUHkLinearCastInput@2@PAX2@Z size=225
// RELOC: 0x52 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x81 DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xd5 REL32 ?innerLinearCast@LC_737f60@exe_z_hk@@QAEXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::LC_737f60>::linearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// processCollision (357 B x 9 = 3,213 B)
// FUNCTION: SpinTires.exe 0x00721040 ?processCollision@?$HkSymmetricAgent@UPC_721040@exe_z_hk@@@hk_sym@@QAEXPBX00PAUHkProcessOutput@2@@Z size=357
// RELOC: 0x28 REL32 ?innerProcessCollision@PC_721040@exe_z_hk@@QAEXPBX00PAUHkProcessOutput@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::PC_721040>::processCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*);

// FUNCTION: SpinTires.exe 0x00722ef0 ?processCollision@?$HkSymmetricAgent@UPC_722ef0@exe_z_hk@@@hk_sym@@QAEXPBX00PAUHkProcessOutput@2@@Z size=357
// RELOC: 0x28 REL32 ?innerProcessCollision@PC_722ef0@exe_z_hk@@QAEXPBX00PAUHkProcessOutput@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::PC_722ef0>::processCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*);

// FUNCTION: SpinTires.exe 0x00726d00 ?processCollision@?$HkSymmetricAgent@UPC_726d00@exe_z_hk@@@hk_sym@@QAEXPBX00PAUHkProcessOutput@2@@Z size=357
// RELOC: 0x28 REL32 ?innerProcessCollision@PC_726d00@exe_z_hk@@QAEXPBX00PAUHkProcessOutput@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::PC_726d00>::processCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*);

// FUNCTION: SpinTires.exe 0x0072a570 ?processCollision@?$HkSymmetricAgent@UPC_72a570@exe_z_hk@@@hk_sym@@QAEXPBX00PAUHkProcessOutput@2@@Z size=357
// RELOC: 0x28 REL32 ?innerProcessCollision@PC_72a570@exe_z_hk@@QAEXPBX00PAUHkProcessOutput@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::PC_72a570>::processCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*);

// FUNCTION: SpinTires.exe 0x0072bfb0 ?processCollision@?$HkSymmetricAgent@UPC_72bfb0@exe_z_hk@@@hk_sym@@QAEXPBX00PAUHkProcessOutput@2@@Z size=357
// RELOC: 0x28 REL32 ?innerProcessCollision@PC_72bfb0@exe_z_hk@@QAEXPBX00PAUHkProcessOutput@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::PC_72bfb0>::processCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*);

// FUNCTION: SpinTires.exe 0x0072e130 ?processCollision@?$HkSymmetricAgent@UPC_72e130@exe_z_hk@@@hk_sym@@QAEXPBX00PAUHkProcessOutput@2@@Z size=357
// RELOC: 0x28 REL32 ?innerProcessCollision@PC_72e130@exe_z_hk@@QAEXPBX00PAUHkProcessOutput@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::PC_72e130>::processCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*);

// FUNCTION: SpinTires.exe 0x00734050 ?processCollision@?$HkSymmetricAgent@UPC_734050@exe_z_hk@@@hk_sym@@QAEXPBX00PAUHkProcessOutput@2@@Z size=357
// RELOC: 0x28 REL32 ?innerProcessCollision@PC_734050@exe_z_hk@@QAEXPBX00PAUHkProcessOutput@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::PC_734050>::processCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*);

// FUNCTION: SpinTires.exe 0x00736840 ?processCollision@?$HkSymmetricAgent@UPC_736840@exe_z_hk@@@hk_sym@@QAEXPBX00PAUHkProcessOutput@2@@Z size=357
// RELOC: 0x28 REL32 ?innerProcessCollision@PC_736840@exe_z_hk@@QAEXPBX00PAUHkProcessOutput@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::PC_736840>::processCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*);

// FUNCTION: SpinTires.exe 0x00737db0 ?processCollision@?$HkSymmetricAgent@UPC_737db0@exe_z_hk@@@hk_sym@@QAEXPBX00PAUHkProcessOutput@2@@Z size=357
// RELOC: 0x28 REL32 ?innerProcessCollision@PC_737db0@exe_z_hk@@QAEXPBX00PAUHkProcessOutput@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::PC_737db0>::processCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*);

// ===========================================================================
// Wave 37b: Havok hkpSymmetricAgent ctor (42B x 5), getPenetrations (54B x 9),
//           getClosestPoints (59B x 9) = 23 functions, 1,227 B
// ===========================================================================
extern "C" {
extern void* g_HkVtbl_bfb1c0;
extern void* g_HkVtbl_bfb714;
extern void* g_HkVtbl_bfb74c;
extern void* g_HkVtbl_bfb7dc;
extern void* g_HkVtbl_bfb814;
}

namespace exe_z_hk {

#define Z_DECL_CTOR(name, vt) struct name { void* __thiscall innerCtor(const void*, const void*, const void*, void*); static void* vtable() { return &vt; } }
#define Z_DECL_PEN(name) struct name { void __thiscall innerGetPenetrations(const void*, const void*, const void*, hk_sym::HkFlipBodyCollector*); }
#define Z_DECL_CP(name)  struct name { void __thiscall innerGetClosestPoints(const void*, const void*, const void*, hk_sym::HkFlipPointCollector*); }

Z_DECL_CTOR(Ctor_720f80, g_HkVtbl_bfb1c0);
Z_DECL_CTOR(Ctor_736780, g_HkVtbl_bfb714);
Z_DECL_CTOR(Ctor_736a90, g_HkVtbl_bfb74c);
Z_DECL_CTOR(Ctor_737ca0, g_HkVtbl_bfb7dc);
Z_DECL_CTOR(Ctor_737f20, g_HkVtbl_bfb814);

Z_DECL_PEN(Pen_721000);
Z_DECL_PEN(Pen_722df0);
Z_DECL_PEN(Pen_726c00);
Z_DECL_PEN(Pen_72a470);
Z_DECL_PEN(Pen_72b820);
Z_DECL_PEN(Pen_72e030);
Z_DECL_PEN(Pen_733f70);
Z_DECL_PEN(Pen_7367c0);
Z_DECL_PEN(Pen_737cf0);

Z_DECL_CP(Cp_720fc0);
Z_DECL_CP(Cp_722e70);
Z_DECL_CP(Cp_726c80);
Z_DECL_CP(Cp_72a4f0);
Z_DECL_CP(Cp_72bf30);
Z_DECL_CP(Cp_72e0b0);
Z_DECL_CP(Cp_733fb0);
Z_DECL_CP(Cp_736800);
Z_DECL_CP(Cp_737d30);

#undef Z_DECL_CTOR
#undef Z_DECL_PEN
#undef Z_DECL_CP

} // namespace exe_z_hk

// ctor (42 B x 5 = 210 B)
// FUNCTION: SpinTires.exe 0x00720f80 ?construct@?$HkSymmetricAgent@UCtor_720f80@exe_z_hk@@@hk_sym@@QAEPAU12@PBX00PAX@Z size=42
// RELOC: 0x1a REL32 ?innerCtor@Ctor_720f80@exe_z_hk@@QAEPAXPBX00PAX@Z
// RELOC: 0x20 DIR32 _g_HkVtbl_bfb1c0
template hk_sym::HkSymmetricAgent<exe_z_hk::Ctor_720f80>* hk_sym::HkSymmetricAgent<exe_z_hk::Ctor_720f80>::construct(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x00736780 ?construct@?$HkSymmetricAgent@UCtor_736780@exe_z_hk@@@hk_sym@@QAEPAU12@PBX00PAX@Z size=42
// RELOC: 0x1a REL32 ?innerCtor@Ctor_736780@exe_z_hk@@QAEPAXPBX00PAX@Z
// RELOC: 0x20 DIR32 _g_HkVtbl_bfb714
template hk_sym::HkSymmetricAgent<exe_z_hk::Ctor_736780>* hk_sym::HkSymmetricAgent<exe_z_hk::Ctor_736780>::construct(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x00736a90 ?construct@?$HkSymmetricAgent@UCtor_736a90@exe_z_hk@@@hk_sym@@QAEPAU12@PBX00PAX@Z size=42
// RELOC: 0x1a REL32 ?innerCtor@Ctor_736a90@exe_z_hk@@QAEPAXPBX00PAX@Z
// RELOC: 0x20 DIR32 _g_HkVtbl_bfb74c
template hk_sym::HkSymmetricAgent<exe_z_hk::Ctor_736a90>* hk_sym::HkSymmetricAgent<exe_z_hk::Ctor_736a90>::construct(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x00737ca0 ?construct@?$HkSymmetricAgent@UCtor_737ca0@exe_z_hk@@@hk_sym@@QAEPAU12@PBX00PAX@Z size=42
// RELOC: 0x1a REL32 ?innerCtor@Ctor_737ca0@exe_z_hk@@QAEPAXPBX00PAX@Z
// RELOC: 0x20 DIR32 _g_HkVtbl_bfb7dc
template hk_sym::HkSymmetricAgent<exe_z_hk::Ctor_737ca0>* hk_sym::HkSymmetricAgent<exe_z_hk::Ctor_737ca0>::construct(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x00737f20 ?construct@?$HkSymmetricAgent@UCtor_737f20@exe_z_hk@@@hk_sym@@QAEPAU12@PBX00PAX@Z size=42
// RELOC: 0x1a REL32 ?innerCtor@Ctor_737f20@exe_z_hk@@QAEPAXPBX00PAX@Z
// RELOC: 0x20 DIR32 _g_HkVtbl_bfb814
template hk_sym::HkSymmetricAgent<exe_z_hk::Ctor_737f20>* hk_sym::HkSymmetricAgent<exe_z_hk::Ctor_737f20>::construct(const void*, const void*, const void*, void*);

// getPenetrations (54 B x 9 = 486 B)
// FUNCTION: SpinTires.exe 0x00721000 ?getPenetrations@?$HkSymmetricAgent@UPen_721000@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=54
// RELOC: 0x27 DIR32 _g_HkFlipBodyCollectorVtbl_bf664c
// RELOC: 0x2c REL32 ?innerGetPenetrations@Pen_721000@exe_z_hk@@QAEXPBX00PAUHkFlipBodyCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Pen_721000>::getPenetrations(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x00722df0 ?getPenetrations@?$HkSymmetricAgent@UPen_722df0@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=54
// RELOC: 0x27 DIR32 _g_HkFlipBodyCollectorVtbl_bf664c
// RELOC: 0x2c REL32 ?innerGetPenetrations@Pen_722df0@exe_z_hk@@QAEXPBX00PAUHkFlipBodyCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Pen_722df0>::getPenetrations(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x00726c00 ?getPenetrations@?$HkSymmetricAgent@UPen_726c00@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=54
// RELOC: 0x27 DIR32 _g_HkFlipBodyCollectorVtbl_bf664c
// RELOC: 0x2c REL32 ?innerGetPenetrations@Pen_726c00@exe_z_hk@@QAEXPBX00PAUHkFlipBodyCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Pen_726c00>::getPenetrations(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x0072a470 ?getPenetrations@?$HkSymmetricAgent@UPen_72a470@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=54
// RELOC: 0x27 DIR32 _g_HkFlipBodyCollectorVtbl_bf664c
// RELOC: 0x2c REL32 ?innerGetPenetrations@Pen_72a470@exe_z_hk@@QAEXPBX00PAUHkFlipBodyCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Pen_72a470>::getPenetrations(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x0072b820 ?getPenetrations@?$HkSymmetricAgent@UPen_72b820@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=54
// RELOC: 0x27 DIR32 _g_HkFlipBodyCollectorVtbl_bf664c
// RELOC: 0x2c REL32 ?innerGetPenetrations@Pen_72b820@exe_z_hk@@QAEXPBX00PAUHkFlipBodyCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Pen_72b820>::getPenetrations(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x0072e030 ?getPenetrations@?$HkSymmetricAgent@UPen_72e030@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=54
// RELOC: 0x27 DIR32 _g_HkFlipBodyCollectorVtbl_bf664c
// RELOC: 0x2c REL32 ?innerGetPenetrations@Pen_72e030@exe_z_hk@@QAEXPBX00PAUHkFlipBodyCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Pen_72e030>::getPenetrations(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x00733f70 ?getPenetrations@?$HkSymmetricAgent@UPen_733f70@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=54
// RELOC: 0x27 DIR32 _g_HkFlipBodyCollectorVtbl_bf664c
// RELOC: 0x2c REL32 ?innerGetPenetrations@Pen_733f70@exe_z_hk@@QAEXPBX00PAUHkFlipBodyCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Pen_733f70>::getPenetrations(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x007367c0 ?getPenetrations@?$HkSymmetricAgent@UPen_7367c0@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=54
// RELOC: 0x27 DIR32 _g_HkFlipBodyCollectorVtbl_bf664c
// RELOC: 0x2c REL32 ?innerGetPenetrations@Pen_7367c0@exe_z_hk@@QAEXPBX00PAUHkFlipBodyCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Pen_7367c0>::getPenetrations(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x00737cf0 ?getPenetrations@?$HkSymmetricAgent@UPen_737cf0@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=54
// RELOC: 0x27 DIR32 _g_HkFlipBodyCollectorVtbl_bf664c
// RELOC: 0x2c REL32 ?innerGetPenetrations@Pen_737cf0@exe_z_hk@@QAEXPBX00PAUHkFlipBodyCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Pen_737cf0>::getPenetrations(const void*, const void*, const void*, void*);

// getClosestPoints (59 B x 9 = 531 B)
// FUNCTION: SpinTires.exe 0x00720fc0 ?getClosestPoints@?$HkSymmetricAgent@UCp_720fc0@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=59
// RELOC: 0x09 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x2c DIR32 _g_HkFlipPointCollectorVtbl_bf662c
// RELOC: 0x31 REL32 ?innerGetClosestPoints@Cp_720fc0@exe_z_hk@@QAEXPBX00PAUHkFlipPointCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Cp_720fc0>::getClosestPoints(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x00722e70 ?getClosestPoints@?$HkSymmetricAgent@UCp_722e70@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=59
// RELOC: 0x09 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x2c DIR32 _g_HkFlipPointCollectorVtbl_bf662c
// RELOC: 0x31 REL32 ?innerGetClosestPoints@Cp_722e70@exe_z_hk@@QAEXPBX00PAUHkFlipPointCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Cp_722e70>::getClosestPoints(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x00726c80 ?getClosestPoints@?$HkSymmetricAgent@UCp_726c80@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=59
// RELOC: 0x09 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x2c DIR32 _g_HkFlipPointCollectorVtbl_bf662c
// RELOC: 0x31 REL32 ?innerGetClosestPoints@Cp_726c80@exe_z_hk@@QAEXPBX00PAUHkFlipPointCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Cp_726c80>::getClosestPoints(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x0072a4f0 ?getClosestPoints@?$HkSymmetricAgent@UCp_72a4f0@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=59
// RELOC: 0x09 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x2c DIR32 _g_HkFlipPointCollectorVtbl_bf662c
// RELOC: 0x31 REL32 ?innerGetClosestPoints@Cp_72a4f0@exe_z_hk@@QAEXPBX00PAUHkFlipPointCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Cp_72a4f0>::getClosestPoints(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x0072bf30 ?getClosestPoints@?$HkSymmetricAgent@UCp_72bf30@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=59
// RELOC: 0x09 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x2c DIR32 _g_HkFlipPointCollectorVtbl_bf662c
// RELOC: 0x31 REL32 ?innerGetClosestPoints@Cp_72bf30@exe_z_hk@@QAEXPBX00PAUHkFlipPointCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Cp_72bf30>::getClosestPoints(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x0072e0b0 ?getClosestPoints@?$HkSymmetricAgent@UCp_72e0b0@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=59
// RELOC: 0x09 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x2c DIR32 _g_HkFlipPointCollectorVtbl_bf662c
// RELOC: 0x31 REL32 ?innerGetClosestPoints@Cp_72e0b0@exe_z_hk@@QAEXPBX00PAUHkFlipPointCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Cp_72e0b0>::getClosestPoints(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x00733fb0 ?getClosestPoints@?$HkSymmetricAgent@UCp_733fb0@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=59
// RELOC: 0x09 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x2c DIR32 _g_HkFlipPointCollectorVtbl_bf662c
// RELOC: 0x31 REL32 ?innerGetClosestPoints@Cp_733fb0@exe_z_hk@@QAEXPBX00PAUHkFlipPointCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Cp_733fb0>::getClosestPoints(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x00736800 ?getClosestPoints@?$HkSymmetricAgent@UCp_736800@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=59
// RELOC: 0x09 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x2c DIR32 _g_HkFlipPointCollectorVtbl_bf662c
// RELOC: 0x31 REL32 ?innerGetClosestPoints@Cp_736800@exe_z_hk@@QAEXPBX00PAUHkFlipPointCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Cp_736800>::getClosestPoints(const void*, const void*, const void*, void*);

// FUNCTION: SpinTires.exe 0x00737d30 ?getClosestPoints@?$HkSymmetricAgent@UCp_737d30@exe_z_hk@@@hk_sym@@QAEXPBX00PAX@Z size=59
// RELOC: 0x09 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x2c DIR32 _g_HkFlipPointCollectorVtbl_bf662c
// RELOC: 0x31 REL32 ?innerGetClosestPoints@Cp_737d30@exe_z_hk@@QAEXPBX00PAUHkFlipPointCollector@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_z_hk::Cp_737d30>::getClosestPoints(const void*, const void*, const void*, void*);

// Family: constant return (`mov eax, imm32; ret`, 6 B sites).
// FUNCTION: SpinTires.exe 0x007385b0 _FUN_007385b0 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_007385b0(void) { return 0xcc4410u; }
// FUNCTION: SpinTires.exe 0x007385c0 _FUN_007385c0 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_007385c0(void) { return 0xcc4410u; }
