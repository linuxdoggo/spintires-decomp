#include "exe/exe_av.h"

#include <math.h>
#include <string.h>

// ---------------------------------------------------------------------------
// SpinTires.exe 0x009e0000..0x009fffff leaf helpers (unit exe/exe_av).
// See exe_av.h for the recovered layouts.
// ---------------------------------------------------------------------------

extern "C" double g_00c56d58;
extern "C" double g_Av_eps_3e80000000000000;

namespace exe_av {

// FUNCTION: SpinTires.exe 0x009fc6f0 ?GetFlags@Mask8A@exe_av@@QBEIXZ size=9
u32 Mask8A::GetFlags() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x009fc730 ?GetFlags@Mask8B@exe_av@@QBEIXZ size=9
u32 Mask8B::GetFlags() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x009fd160 ?GetFlags@Mask8C@exe_av@@QBEIXZ size=9
u32 Mask8C::GetFlags() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x009fca00 ?Clear@Clr4A@exe_av@@QAEXXZ size=8
void Clr4A::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x009fd1c0 ?Clear@Clr4B@exe_av@@QAEXXZ size=8
void Clr4B::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x009fc770 ?Clear@Clr4C@exe_av@@QAEXXZ size=8
void Clr4C::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x009fd100 ?Last@Arr8A@exe_av@@QBEPAUElem8@2@XZ size=10
Elem8* Arr8A::Last() const {
    return &m_first[m_count - 1];
}

// FUNCTION: SpinTires.exe 0x009ef530 ?Add@ValA@exe_av@@QAEHH@Z size=9
s32 ValA::Add(s32 x) {
    return m_value + x;
}

// FUNCTION: SpinTires.exe 0x009fd210 ?Sub@CntA@exe_av@@QAEXH@Z size=10
void CntA::Sub(s32 n) {
    m_count -= n;
}

// FUNCTION: SpinTires.exe 0x009fc630 ??0TriA@exe_av@@QAE@XZ size=23
TriA::TriA() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x009fc690 ??0TriB@exe_av@@QAE@XZ size=23
TriB::TriB() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x009fc8d0 ??0TriC@exe_av@@QAE@XZ size=23
TriC::TriC() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x009fc8f0 ??0TriD@exe_av@@QAE@XZ size=23
TriD::TriD() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x009fd0c0 ??0TriE@exe_av@@QAE@XZ size=23
TriE::TriE() : m_a(0), m_b(0), m_c(0x80000000) {}

} // namespace exe_av

// ---------------------------------------------------------------------------
// Free helpers (standard ABI).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x009ef8d0 _FUN_009ef8d0 size=8
extern "C" int* __cdecl FUN_009ef8d0(int* p) {
    return p + 8;
}

// FUNCTION: SpinTires.exe 0x009ef8e0 _FUN_009ef8e0 size=8
extern "C" int* __cdecl FUN_009ef8e0(int* p) {
    return p + 8;
}

// FUNCTION: SpinTires.exe 0x009ef8f0 _FUN_009ef8f0 size=8
extern "C" int* __cdecl FUN_009ef8f0(int* p) {
    return p + 8;
}

// FUNCTION: SpinTires.exe 0x009faae0 _FUN_009faae0 size=10
extern "C" int __cdecl FUN_009faae0(u8* p) {
    *p = 1;
    return 0;
}

// FUNCTION: SpinTires.exe 0x009fab10 _FUN_009fab10 size=11
extern "C" u32 __cdecl FUN_009fab10(u32 x) {
    return (x >> 10) & 0x1F;
}

// FUNCTION: SpinTires.exe 0x009eca50 _FUN_009eca50 size=11
extern "C" int __cdecl FUN_009eca50(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x009ef320 _FUN_009ef320 size=11
extern "C" int __cdecl FUN_009ef320(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x009ef330 _FUN_009ef330 size=11
extern "C" int __cdecl FUN_009ef330(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x009fc7a0 _FUN_009fc7a0 size=11
extern "C" int __cdecl FUN_009fc7a0(int a, int b) {
    return a + b;
}

// ---------------------------------------------------------------------------
// Data referenced by raw immediates (no PE .reloc): pinned with // RELOC.
// ---------------------------------------------------------------------------
extern "C" const u8 g_AV_CharClass[256];  // SpinTires.exe 0x00caa3b0

// FUNCTION: SpinTires.exe 0x009ea790 _FUN_009ea790 size=15
// RELOC: 0xa DIR32 _g_AV_CharClass
extern "C" u32 __cdecl FUN_009ea790(const s8* p) {
    return g_AV_CharClass[*p];
}

// FUNCTION: SpinTires.exe 0x009ef900 _FUN_009ef900 size=19
extern "C" u8* __cdecl FUN_009ef900(u8* base, int index) {
    return base + 0x20 + index * 144;
}

// fabs-and-store-back family (parameter roundtrips through its stack slot).
// FUNCTION: SpinTires.exe 0x009ecc30 _FUN_009ecc30 size=15
extern "C" float __cdecl FUN_009ecc30(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x009ed050 _FUN_009ed050 size=15
extern "C" float __cdecl FUN_009ed050(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x009ef960 _FUN_009ef960 size=15
extern "C" float __cdecl FUN_009ef960(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x009f3b70 _FUN_009f3b70 size=15
extern "C" float __cdecl FUN_009f3b70(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x009f8320 _FUN_009f8320 size=15
extern "C" float __cdecl FUN_009f8320(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x009fac40 _FUN_009fac40 size=15
extern "C" float __cdecl FUN_009fac40(float x) {
    x = fabsf(x);
    return x;
}

namespace exe_av {

// FUNCTION: SpinTires.exe 0x009f1e90 ?Get@Getter68A@exe_av@@QAEXPAH@Z size=12
void Getter68A::Get(s32* out) {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x009f1eb0 ?Get@Getter44A@exe_av@@QAEXPAH@Z size=12
void Getter44A::Get(s32* out) {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x009f1ec0 ?Get@FloatAtC@exe_av@@QAEXPAM@Z size=12
void FloatAtC::Get(float* out) {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x009fd0f0 ?At@Arr8B@exe_av@@QAEPAUElem8@2@H@Z size=12
Elem8* Arr8B::At(int index) {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x009fd130 ?Set@Set28A@exe_av@@QAEXH@Z size=10
void Set28A::Set(s32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x009fc660 ?At@Arr4H@exe_av@@QAEPAUElem4@2@H@Z size=12
Elem4* Arr4H::At(int index) {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x009ea620 ?Offset@Shift7A@exe_av@@QAEPAEH@Z size=14
u8* Shift7A::Offset(int index) {
    return reinterpret_cast<u8*>(m_scale << 7) + index;
}

// FUNCTION: SpinTires.exe 0x009ea630 ?Offset@Shift7B@exe_av@@QAEPAEH@Z size=14
u8* Shift7B::Offset(int index) {
    return reinterpret_cast<u8*>(m_scale << 7) + index;
}

// FUNCTION: SpinTires.exe 0x009fac70 ?Clear@QuadA@exe_av@@QAEXXZ size=14
void QuadA::Clear() {
    m_a = 0;
    m_b = 0;
    m_c = 0;
    m_d = 0;
}

// FUNCTION: SpinTires.exe 0x009ef310 ?Get@ScaleArrA@exe_av@@QAEPAEXZ size=16
u8* ScaleArrA::Get() {
    return &m_items[m_index * 68];
}

// FUNCTION: SpinTires.exe 0x009ef7e0 ?Get@ScaleArrB@exe_av@@QAEPAEXZ size=15
u8* ScaleArrB::Get() {
    return &m_items[m_index * 0x134];
}

// FUNCTION: SpinTires.exe 0x009f79e0 ?Get@ScaleArrC@exe_av@@QAEPAEXZ size=15
u8* ScaleArrC::Get() {
    return &m_items[m_index * 0x534];
}

// FUNCTION: SpinTires.exe 0x009ea770 ?IsEqual@ByteCmpA@exe_av@@QBEPAEPAEE@Z size=18
u8* ByteCmpA::IsEqual(u8* out, u8 v) const {
    *out = (m_value == v);
    return out;
}

// FUNCTION: SpinTires.exe 0x009fc6c0 ?At@Arr12A@exe_av@@QAEPAUElem12@2@H@Z size=15
Elem12* Arr12A::At(int index) {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x009fc6d0 ?At@Arr12B@exe_av@@QAEPAUElem12@2@H@Z size=15
Elem12* Arr12B::At(int index) {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x009ed630 ?Update@TimeUpdA@exe_av@@QAEPAEI@Z size=19
// RELOC: 0x7 DIR32 __real@3e80000000000000
u8* TimeUpdA::Update(u32 param) {
    m_time += 1.1920928955078125e-07;
    *reinterpret_cast<u8*>(&m_time) = 0x0A;
    return &m_stage;
}

// FUNCTION: SpinTires.exe 0x009fd140 ??0Copy8A@exe_av@@QAE@ABU01@@Z size=19
Copy8A::Copy8A(const Copy8A& src) : m_f(src.m_f), m_i(src.m_i) {}

} // namespace exe_av

// ---------------------------------------------------------------------------
// Data referenced by raw immediates in this batch.
// ---------------------------------------------------------------------------
extern "C" u32 g_AV_TypeA;  // SpinTires.exe 0x00c1fc18

namespace exe_av {

// FUNCTION: SpinTires.exe 0x009fac50 ??0InitA@exe_av@@QAE@XZ size=20
InitA::InitA() : m_a(0), m_b(0), m_c(1) {}

// FUNCTION: SpinTires.exe 0x009fcf30 ?GetAt@Outer48A@exe_av@@QAEHH@Z size=22
s32 Outer48A::GetAt(int index) {
    return m_inner->m_array[index].m_value;
}

// FUNCTION: SpinTires.exe 0x009fcf50 ?SetAt@Outer48B@exe_av@@QAEXHH@Z size=26
void Outer48B::SetAt(int index, s32 v) {
    m_inner->m_array[index].m_value = v;
}

// FUNCTION: SpinTires.exe 0x009fcdf0 ??0VtInitA@exe_av@@QAE@H@Z size=27
// RELOC: 0x11 DIR32 _g_AV_TypeA
VtInitA::VtInitA(s32 v) {
    m_flags = 1;
    m_type = &g_AV_TypeA;
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x009eca70 ?Set@TimeSetA@exe_av@@QAEXIM@Z size=23
// RELOC: 0xb DIR32 __real@3e80000000000000
void TimeSetA::Set(u32 id, float v) {
    m_stage = v;
    m_time += 1.1920928955078125e-07;
    *reinterpret_cast<u8*>(&m_time) = 9;
}

// FUNCTION: SpinTires.exe 0x009eca90 ?Set@TimeSetB@exe_av@@QAEXIM@Z size=23
// RELOC: 0xb DIR32 __real@3e80000000000000
void TimeSetB::Set(u32 id, float v) {
    m_stage = v;
    m_time += 1.1920928955078125e-07;
    *reinterpret_cast<u8*>(&m_time) = 0xE;
}

// FUNCTION: SpinTires.exe 0x009ecab0 ?Set@TimeSetC@exe_av@@QAEXIMM@Z size=30
// RELOC: 0x12 DIR32 __real@3e80000000000000
void TimeSetC::Set(u32 id, float a, float b) {
    m_stage30 = a;
    m_stage34 = b;
    m_time += 1.1920928955078125e-07;
    *reinterpret_cast<u8*>(&m_time) = 8;
}

} // namespace exe_av

// FUNCTION: SpinTires.exe 0x009fe690 _FUN_009fe690 size=31
extern "C" void __cdecl FUN_009fe690(exe_av::LoopObjA* o) {
    int count = o->m_count;
    for (int i = 0; i < count; ++i) {
        o->m_items[i].m_flag = 0;
    }
}

// FUNCTION: SpinTires.exe 0x009fc700 _FUN_009fc700 size=33
extern "C" void __cdecl FUN_009fc700(int* dst, int count, const int* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *src;
    }
}

namespace exe_av {

// FUNCTION: SpinTires.exe 0x009fd190 ?IsLess@FloatCmpA@exe_av@@QBEHPBM@Z size=36
int FloatCmpA::IsLess(const float* p) const {
    int r = (m_value < *p);
    return (u8)r;
}

// FUNCTION: SpinTires.exe 0x009f7460 ??0Block32@exe_av@@QAE@ABU01@@Z size=57
Block32::Block32(const Block32& src) : m_a(src.m_a), m_b(src.m_b) {}

// FUNCTION: SpinTires.exe 0x009ecad0 ?Set@TimeQuadA@exe_av@@QAEXPBUQuad@2@0@Z size=69
// RELOC: 0x22 DIR32 __real@3e80000000000000
void TimeQuadA::Set(const Quad* head, const Quad* tail) {
    m_head = *head;
    m_tail = *tail;
    *reinterpret_cast<float*>(&m_head) += 1.1920928955078125e-07;
    *reinterpret_cast<u8*>(&m_head) = 0x1A;
}

// FUNCTION: SpinTires.exe 0x009ecb20 ?Set@TimeQuadB@exe_av@@QAEXPBUQuad@2@I@Z size=49
// RELOC: 0x22 DIR32 __real@3e80000000000000
void TimeQuadB::Set(const Quad* head, u32 id) {
    m_head = *head;
    *reinterpret_cast<float*>(&m_head) += 1.1920928955078125e-07;
    m_id = id;
    *reinterpret_cast<u8*>(&m_head) = 0x1B;
}

// FUNCTION: SpinTires.exe 0x009fcee0 ?GetAt@Outer48C@exe_av@@QAEXHPAUBlock32@2@@Z size=73
void Outer48C::GetAt(int index, Block32* out) {
    Elem48* e = &m_inner->m_array[index];
    out->m_a = e->m_block.m_a;
    out->m_b = e->m_block.m_b;
}

// FUNCTION: SpinTires.exe 0x009f72f0 ?Add@Vec8F@exe_av@@QAEXPBU12@@Z size=76
void Vec8F::Add(const Vec8F* p) {
    for (int i = 0; i < 4; ++i) {
        m_f[i] += p->m_f[i];
    }
    for (int i = 4; i < 8; ++i) {
        m_f[i] += p->m_f[i];
    }
}

// FUNCTION: SpinTires.exe 0x009eca60 ?Set@TimeSetD@exe_av@@QAEXI@Z size=16
// RELOC: 0x4 DIR32 __real@3e80000000000000
void TimeSetD::Set(u32 id) {
    m_time += 1.1920928955078125e-07;
    *reinterpret_cast<u8*>(&m_time) = 0x0C;
}

// FUNCTION: SpinTires.exe 0x009f1ea0 ?Get@Getter8CA@exe_av@@QAEXPAH@Z size=15
void Getter8CA::Get(s32* out) {
    *out = m_value;
}

} // namespace exe_av

// FUNCTION: SpinTires.exe 0x009fd300 _FUN_009fd300@8 size=40
extern "C" int __stdcall FUN_009fd300(const float* a, const float* b) {
    int r = (*a < *b);
    return (u8)r;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x009fc9d0 _FUN_009fc9d0 size=47
extern "C" void __cdecl FUN_009fc9d0(exe_av::Elem12* dst, int count, const exe_av::Elem12* src) {
    if (count <= 0) {
        return;
    }
    exe_av::Elem12* d = dst;
    const exe_av::Elem12* s = src;
    do {
        if (d) {
            d->m_a = s->m_a;
            d->m_b = s->m_b;
            d->m_c = s->m_c;
        }
        ++d;
    } while (--count != 0);
}

// Residue: single-TU MSVC 9 CSE turns the constant `1` store into the induction
// value (`movb dl`) and folds it into the increment (`add eax,edx`); the LTCG
// target stores the immediate and does `inc eax` (LTCG-blocked).
// FUNCTION: SpinTires.exe 0x009fe600 _FUN_009fe600 size=48
extern "C" void __cdecl FUN_009fe600(exe_av::LoopObjB* o, u8 force) {
    for (int i = 0; i < o->m_count; ++i) {
        if (o->m_words[i] > 0 || force) {
            o->m_items[i].m_flag = 1;
        }
    }
}

namespace exe_av {

// FUNCTION: SpinTires.exe 0x009ef4c0 ?Sub@Vec12F@exe_av@@QAEXPBU12@@Z size=112
void Vec12F::Sub(const Vec12F* p) {
    for (int i = 0; i < 4; ++i) {
        m_f[i] -= p->m_f[i];
    }
    for (int i = 4; i < 8; ++i) {
        m_f[i] -= p->m_f[i];
    }
    for (int i = 8; i < 12; ++i) {
        m_f[i] -= p->m_f[i];
    }
}

// FUNCTION: SpinTires.exe 0x009f7690 ?Dot@DotObj@exe_av@@QBEMPBU12@0@Z size=125
// RELOC: 0x53 DIR32 _g_00c56d58
float DotObj::Dot(const DotObj* p, const DotObj* q) const {
    __declspec(align(16)) Vec3F t;
    t.m_x = m_v.m_x * q->m_a.m_x;
    t.m_y = m_v.m_y * q->m_a.m_y;
    t.m_z = m_v.m_z * q->m_a.m_z;
    const float& mx = p->m_b.m_x;
    t.m_x = t.m_x * mx;
    t.m_y = p->m_b.m_y * t.m_y;
    t.m_z = p->m_b.m_z * t.m_z;
    float r = t.m_x + g_00c56d58;
    r += t.m_y;
    r += t.m_z;
    return r;
}

// FUNCTION: SpinTires.exe 0x009f3ca0 _FUN_009f3ca0 size=146
extern "C" void __cdecl FUN_009f3ca0(const u8* flags, exe_av::MaskObj* o) {
    if (*flags == 0) {
        return;
    }
    float z = 0.0f;
    if (*flags & 3) {
        for (int i = 0; i < 4; ++i) o->m_a0[i] = z;
        for (int i = 0; i < 4; ++i) o->m_b0[i] = z;
    }
    if (*flags & 0xC) {
        for (int i = 0; i < 4; ++i) o->m_a1[i] = z;
        for (int i = 0; i < 4; ++i) o->m_b1[i] = z;
    }
    if (*flags & 0x30) {
        for (int i = 0; i < 4; ++i) o->m_a2[i] = z;
        for (int i = 0; i < 4; ++i) o->m_b2[i] = z;
    }
}

} // namespace exe_av

namespace exe_av {

// Residue: target `mov eax, [esp+0x4]` vs base `mov eax, ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x009ecb60 ?Set@TimeBigA@exe_av@@QAEXPBUBlock48@2@0@Z size=171
// RELOC: 0x9f DIR32 __real@3e80000000000000
void TimeBigA::Set(const Block48* a, const Block48* b) {
    memcpy(&m_head, a, sizeof(m_head));
    memcpy(&m_tail, b, sizeof(m_tail));
    *reinterpret_cast<float*>(&m_head) += 1.1920928955078125e-07;
    *reinterpret_cast<u8*>(&m_head) = 0x1C;
}

} // namespace exe_av

// Residue: target `push ebp` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x009f2390 _FUN_009f2390 size=178
// RELOC: 0x77 DIR32 _g_00c56d58
extern "C" float __cdecl FUN_009f2390(const exe_av::VecAt50A* a, const exe_av::VecAt50B* b,
                                      const exe_av::CtxC* c, float s1, float s2) {
    __declspec(align(16)) float t[4];
    __declspec(align(16)) float u[4];
    t[0] = a->m_v.m_x * c->m_p0.m_x;
    t[1] = a->m_v.m_y * c->m_p0.m_y;
    t[2] = a->m_v.m_z * c->m_p0.m_z;
    u[0] = b->m_v.m_x * c->m_p1.m_x;
    u[1] = c->m_p1.m_y * b->m_v.m_y;
    u[2] = c->m_p1.m_z * b->m_v.m_z;
    t[0] = u[0] + t[0];
    t[1] = t[1] + u[1];
    t[2] = u[2] + t[2];
    float s = t[0] + g_00c56d58;
    s += t[1];
    s += t[2];
    float x = c->m_w * s1;
    return s * s2 - x;
}

namespace exe_av {

// FUNCTION: SpinTires.exe 0x009f7350 ?Clear@Big48F@exe_av@@QAEXXZ size=194
void Big48F::Clear() {
    float z = 0.0f;
    m_f[0] = z;
    m_f[1] = z;
    m_f[2] = z;
    m_f[3] = z;
    m_f[4] = z;
    m_f[5] = z;
    m_f[6] = z;
    m_f[7] = z;
    m_f[8] = z;
    m_f[9] = z;
    m_f[10] = z;
    m_f[11] = z;
    m_f[12] = z;
    m_f[13] = z;
    m_f[14] = z;
    m_f[15] = z;
    m_f[16] = z;
    m_f[17] = z;
    m_f[18] = z;
    m_f[19] = z;
    m_f[20] = z;
    m_f[21] = z;
    m_f[22] = z;
    m_f[23] = z;
    m_f[24] = z;
    m_f[25] = z;
    m_f[26] = z;
    m_f[27] = z;
    m_f[28] = z;
    m_f[29] = z;
    m_f[30] = z;
    m_f[31] = z;
    m_f[32] = z;
    m_f[33] = z;
    m_f[34] = z;
    m_f[35] = z;
    m_f[36] = z;
    m_f[37] = z;
    m_f[38] = z;
    m_f[39] = z;
    m_f[40] = z;
    m_f[41] = z;
    m_f[42] = z;
    m_f[43] = z;
    m_f[44] = z;
    m_f[45] = z;
    m_f[46] = z;
    m_f[47] = z;
}

// Residue: target `and esp, 0xfffffff0` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x009f74b0 ?Dot@DotObj2@exe_av@@QBEMPBUDotA@2@PBUDotB@2@PBUDotC@2@@Z size=226
// RELOC: 0xb8 DIR32 _g_00c56d58
float DotObj2::Dot(const DotA* a, const DotB* b, const DotC* c) const {
    __declspec(align(16)) float t[4];
    __declspec(align(16)) float u[4];
    t[0] = c->m_0.m_x * m_a.m_x;
    t[1] = c->m_0.m_y * m_a.m_y;
    t[2] = c->m_0.m_z * m_a.m_z;
    u[0] = c->m_1.m_x * m_b.m_x;
    u[1] = c->m_1.m_y * m_b.m_y;
    u[2] = c->m_1.m_z * m_b.m_z;
    t[0] *= a->m_w.m_x;
    t[1] *= a->m_w.m_y;
    t[2] *= a->m_w.m_z;
    u[0] *= b->m_w.m_x;
    u[1] *= b->m_w.m_y;
    u[2] *= b->m_w.m_z;
    t[0] = u[0] + t[0];
    t[1] = u[1] + t[1];
    t[2] = u[2] + t[2];
    float s = t[0] + g_00c56d58;
    s += t[1];
    s += t[2];
    return s;
}

} // namespace exe_av

namespace exe_av {

// Residue: target `push ebp` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x009ef6f0 ?DotC@MixThisA@exe_av@@QBEMPBUMixSrc2@2@PBUMixSrc1@2@@Z size=229
// RELOC: 0xbb DIR32 _g_00c56d58
float MixThisA::DotC(const MixSrc2* s2, const MixSrc1* s1) const {
    __declspec(align(16)) float t[4];
    __declspec(align(16)) float u[4];
    __declspec(align(16)) float v[4];
    t[0] = s1->m_p0.m_x * m_a.m_x;
    t[1] = s1->m_p0.m_y * m_a.m_y;
    t[2] = s1->m_p0.m_z * m_a.m_z;
    u[0] = s1->m_p1.m_x * m_c.m_x;
    u[1] = s1->m_p1.m_y * m_c.m_y;
    u[2] = s1->m_p1.m_z * m_c.m_z;
    float w = s2->m_k;
    v[0] = w * t[0];
    v[1] = w * t[1];
    v[2] = w * t[2];
    u[0] *= s2->m_w.m_x;
    u[1] *= s2->m_w.m_y;
    u[2] *= s2->m_w.m_z;
    u[0] -= v[0];
    u[1] -= v[1];
    u[2] -= v[2];
    float s = u[0] + g_00c56d58;
    s += u[1];
    s += u[2];
    return s;
}

// Residue: target `push ebp` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x009fa650 ?DotB@MixThisA@exe_av@@QBEMPBUMixSrc2@2@PBUMixSrc1@2@@Z size=229
// RELOC: 0xbb DIR32 _g_00c56d58
float MixThisA::DotB(const MixSrc2* s2, const MixSrc1* s1) const {
    __declspec(align(16)) float t[4];
    __declspec(align(16)) float u[4];
    __declspec(align(16)) float v[4];
    t[0] = s1->m_p0.m_x * m_a.m_x;
    t[1] = s1->m_p0.m_y * m_a.m_y;
    t[2] = s1->m_p0.m_z * m_a.m_z;
    u[0] = s1->m_p1.m_x * m_b.m_x;
    u[1] = s1->m_p1.m_y * m_b.m_y;
    u[2] = s1->m_p1.m_z * m_b.m_z;
    float w = s2->m_k;
    v[0] = w * t[0];
    v[1] = w * t[1];
    v[2] = w * t[2];
    u[0] *= s2->m_w.m_x;
    u[1] *= s2->m_w.m_y;
    u[2] *= s2->m_w.m_z;
    u[0] = v[0] + u[0];
    u[1] = v[1] + u[1];
    u[2] = v[2] + u[2];
    float s = u[0] + g_00c56d58;
    s += u[1];
    s += u[2];
    return s;
}

} // namespace exe_av

// Residue: target `push ebp` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x009ea7a0 _FUN_009ea7a0 size=258
// RELOC: 0xda DIR32 _g_00c56d58
extern "C" float __cdecl FUN_009ea7a0(const exe_av::FrmA* a, const exe_av::FrmB* b, const exe_av::FrmC* c) {
    __declspec(align(16)) float t[4];
    __declspec(align(16)) float d[4];
    __declspec(align(16)) float u[4];
    t[0] = a->m_e.m_x * c->m_1.m_x;
    t[1] = a->m_e.m_y * c->m_1.m_y;
    t[2] = a->m_e.m_z * c->m_1.m_z;
    d[0] = a->m_d.m_x - b->m_d.m_x;
    d[1] = a->m_d.m_y - b->m_d.m_y;
    d[2] = a->m_d.m_z - b->m_d.m_z;
    u[0] = b->m_e.m_x * c->m_2.m_x;
    u[1] = b->m_e.m_y * c->m_2.m_y;
    u[2] = b->m_e.m_z * c->m_2.m_z;
    d[0] *= c->m_0.m_x;
    d[1] *= c->m_0.m_y;
    d[2] *= c->m_0.m_z;
    t[0] = u[0] + t[0];
    t[1] = u[1] + t[1];
    t[2] = u[2] + t[2];
    t[0] = d[0] + t[0];
    t[1] = d[1] + t[1];
    t[2] = d[2] + t[2];
    float s = t[0] + g_00c56d58;
    s += t[1];
    s += t[2];
    return s;
}

// ---------------------------------------------------------------------------
// Documented residue in 0x009e0000..0x009fffff (not MATCH; evidence only).
//
// 1. /GL+/LTCG 16-byte-aligned frames. The target prologue is
//    `push ebp; mov ebp, esp; and esp, -16; sub esp, N` and spills float
//    temporaries to [esp+N] slots. Single-TU cl.exe only takes that frame when
//    it must, and in these functions it reuses the incoming argument slots
//    ([ebp+8..]) instead of reserving aligned locals; no source spelling tried
//    reproduces the and esp,-16 frame. All of these are the same x87 helper
//    family (dot products / vector mixes):
//      0x009f7690  125B  ?Dot@DotObj        (0.0%, frame only)
//      0x009ea7a0  258B  _FUN_009ea7a0      (28.2%)
//      0x009f2390  178B  _FUN_009f2390      (44.8%)
//      0x009f74b0  226B  ?Dot@DotObj2       (30.9%)
//      0x009f75a0  226B  (duplicate shape of 0x009f74b0, unclaimed)
//      0x009ef6f0  229B  ?DotC@MixThisA     (20.8%)
//      0x009fa650  229B  ?DotB@MixThisA     (20.6%)
//      0x009fa8f0  230B  _FUN_009fa8f0      (28.2% as DotObj-style, unclaimed)
//      0x009fa9e0  255B  _FUN_009fa9e0      (unclaimed, same frame family)
//
// 2. FUCOMI/FCMOV x87 selects are never emitted by MSVC 9.0 SP1 from C++
//    (verified across flag/source permutations in earlier waves):
//      0x009e9860 0x009ed020 0x009ed660 0x009ef920 0x009ef940 0x009f2450
//      0x009f2470 0x009f3b50 0x009f8290 0x009f82b0 0x009fcdb0 0x009fcdd0
//      0x009fe330 0x009fe350
//
// 3. Custom-register ABI (eax is an input before any write - LTCG this/out):
//      0x009ef970  fstps 0x4(eax): eax=this, float arg on stack
//      0x009ef980  fstps (eax), 0x4(eax): eax=this, two float args
//      0x009ef990  fstps (eax)..0xc(eax): eax=this, four float args
//      0x009fce70  fstps (eax): eax=out pointer, this in ecx (98B)
//
// 4. Near-matches, with the exact differing instruction:
//      _FUN_009fc9d0       99.4%  target loads dst before src, base the reverse
//      _FUN_009fe600       56.6%  target caches count in edx and stores
//                                 immediate 1, base reloads and stores dl
//      ?Set@TimeBigA        1.0%  target expands the 0x30-byte copies to
//                                 12 movs, base emits rep movsd (the 0x30
//                                 struct copy crosses cl's memcpy threshold)
// ---------------------------------------------------------------------------

namespace exe_av {

// FUNCTION: SpinTires.exe 0x009fd1f0 ??0TriF@exe_av@@QAE@XZ size=23
TriF::TriF() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x009ea8b0 ?CopyTo@Words3@exe_av@@QAEXPAI@Z size=33
void Words3::CopyTo(u32* dst) {
    for (int i = 0; i != 3; ++i) {
        dst[i] = m_v[i];
    }
}

// FUNCTION: SpinTires.exe 0x009fc8a0 ?IndexOf@ElemArr@exe_av@@QAEHI@Z size=35
s32 ElemArr::IndexOf(u32 key) {
    for (int i = 0; i < m_count; ++i) {
        if (m_array[i].m_a == key) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x009f72b0 ?SetField@BitFieldA@exe_av@@QAEXHE@Z size=38
void BitFieldA::SetField(int index, u8 value) {
    int shift = index * 2;
    u8 mask = (u8)(3 << shift);
    u8 v = (u8)((value & 3) << shift);
    m_byte = (m_byte & ~mask) | v;
}

// FUNCTION: SpinTires.exe 0x009fd290 _FUN_009fd290 size=44
extern "C" void __cdecl FUN_009fd290(exe_av::Pair8* a, exe_av::Pair8* b) {
    exe_av::Pair8 tmp = *a;
    a->m_f = b->m_f;
    a->m_i = b->m_i;
    b->m_f = tmp.m_f;
    b->m_i = tmp.m_i;
}

// FUNCTION: SpinTires.exe 0x009fc7c0 ?FindValue@ElemArr@exe_av@@QAEHI@Z size=50
s32 ElemArr::FindValue(u32 key) {
    for (int i = 0; i < m_count; ++i) {
        if (m_array[i].m_a == key) {
            return m_array[i].m_b;
        }
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x009fc950 ?RemoveAt@ElemArr@exe_av@@QAEXH@Z size=53
void ElemArr::RemoveAt(int index) {
    --m_count;
    if (m_count == index) {
        return;
    }
    const u32* src = reinterpret_cast<const u32*>(&m_array[m_count]);
    u32* dst = reinterpret_cast<u32*>(&m_array[index]);
    for (int i = 0; i != 3; ++i) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x009fc800 ?FindValue2@ElemArr@exe_av@@QAEHI@Z size=55
s32 ElemArr::FindValue2(u32 key) {
    for (int i = 0; i < m_count; ++i) {
        if (m_array[i].m_a == key || m_array[i].m_b == key) {
            return m_array[i].m_c;
        }
    }
    return 0;
}

// The target epilogue leaves `out` in eax on both exits, so the helper returns
// the out pointer it was given.
// FUNCTION: SpinTires.exe 0x009fe720 _FUN_009fe720 size=66
extern "C" u8* __cdecl FUN_009fe720(u8* out, const exe_av::LimitA* b, const exe_av::WordArrA* a) {
    for (int i = 0; i < a->m_count; ++i) {
        s16 w = a->m_array[i];
        if (w < 0 || w >= b->m_limit) {
            *out = 0;
            return out;
        }
    }
    *out = 1;
    return out;
}

// FUNCTION: SpinTires.exe 0x009fe3c0 _FUN_009fe3c0 size=76
extern "C" void __cdecl FUN_009fe3c0(const exe_av::SelObj* o, exe_av::Elem30* out) {
    int count = o->m_count;
    for (int i = 0; i < count; ++i) {
        if (o->m_items[i].m_flag) {
            out[i].m_w = o->m_data[i].m_w;
        }
    }
}

// FUNCTION: SpinTires.exe 0x009fe410 _FUN_009fe410 size=80
extern "C" void __cdecl FUN_009fe410(const exe_av::SelObj* o, const exe_av::Elem30* src, exe_av::Elem30* out) {
    int count = o->m_count;
    for (int i = 0; i < count; ++i) {
        if (o->m_items[i].m_flag) {
            out[i].m_w = src[i].m_w;
        }
    }
}

// FUNCTION: SpinTires.exe 0x009f8350 _FUN_009f8350 size=48
extern "C" int __cdecl FUN_009f8350(float a, float b, float c) {
    float d = a - b;
    d = fabsf(d);
    return d < c;
}

// Residue (85.0%): target keeps the second argument in edx and reads the base
// pointer from the stack twice; base keeps the base pointer in edx and reloads
// the second argument (register/schedule).
// FUNCTION: SpinTires.exe 0x009f3d40 _FUN_009f3d40 size=85
extern "C" void __cdecl FUN_009f3d40(int a, int b, u8* base) {
    u32 shift = b * 2;
    u8* p = base + a * 0x40;
    u8* q = base + a * 0x20;
    u8 sel = (*p >> shift) & 3;
    float v;
    if (sel == 1) {
        v = *reinterpret_cast<const float*>(p + b * 0x14 + 4);
    } else {
        v = *reinterpret_cast<const float*>(p + b * 0x14 + 8);
    }
    *reinterpret_cast<float*>(q + b * 4 + 0x10) = v;
}

// Residue (68.4%): target keeps the word copy as a countdown loop with two
// advancing pointers (`add eax,0x4 / add ecx,0x4 / sub edx,0x1 / jne`); base
// strength-reduces it to a pointer-difference loop (`sub ecx,eax`).
// FUNCTION: SpinTires.exe 0x009ef7f0 ?Begin@Rec130@exe_av@@QAEXHPBIMM@Z size=99
// RELOC: 0x8 DIR32 _g_Av_eps_3e80000000000000
void Rec130::Begin(int index, const u32* src, float a, float b) {
    m_time += g_Av_eps_3e80000000000000;
    m_a = a;
    m_b = b;
    u32* d = reinterpret_cast<u32*>(reinterpret_cast<u8*>(this) + 0x30 + (u16)index * 0x130);
    m_size = (((u16)index * 0x134) + 0x43) & ~0xF;
    *reinterpret_cast<u8*>(&m_time) = 0x1F;
    m_index = (u16)index;
    const u32* s = src;
    int count = index + 1;
    for (int i = 0; i < count; ++i) {
        d[i] = s[i];
    }
}

// FUNCTION: SpinTires.exe 0x009fd2c0 ?Release@BufObj@exe_av@@QAEXPAUAllocBase@2@@Z size=60
void BufObj::Release(AllocBase* alloc) {
    u32 flags = m_flags;
    m_used = 0;
    if ((flags & 0x80000000u) == 0) {
        alloc->Free(m_ptr, (flags & 0x3FFFFFFF) * 8);
    }
    m_ptr = 0;
    m_flags = 0x80000000;
}

// Residue (67.2%): target advances the write cursor in place
// (`add eax,0x50`, stores via negative displacements) and stores it back late;
// base materialises the advanced pointer in edi and stores it early
// (register/schedule).
// FUNCTION: SpinTires.exe 0x009ed5a0 _FUN_009ed5a0 size=85
// RELOC: 0x22 DIR32 __real@3e80000000000000
extern "C" void __cdecl FUN_009ed5a0(const exe_av::Src6F* a, const exe_av::Src2F* b,
                                     exe_av::OutC* c, exe_av::Rec50** cur) {
    c->m_c = a->m_0 * b->m_8;
    exe_av::Rec50* end = (*cur) + 1;
    end[-1].m_time += g_Av_eps_3e80000000000000;
    *reinterpret_cast<u8*>(&end[-1].m_time) = 0x0A;
    *cur = end;
    end[-1].m_30 = a->m_8 * b->m_4;
    end[-1].m_34 = a->m_c * b->m_4;
    end[-1].m_38 = a->m_4;
    end[-1].m_3c = a->m_10;
    end[-1].m_40 = a->m_14;
}

// FUNCTION: SpinTires.exe 0x009fac80 ??0QuadHolder@exe_av@@QAE@XZ size=21
QuadHolder::QuadHolder() {
    m_q.m_a = 0;
    m_q.m_b = 0;
    m_q.m_c = 0;
    m_q.m_d = 0;
    m_q.Clear();
}

// FUNCTION: SpinTires.exe 0x009fc780 ?Release12@AllocObj@exe_av@@QAEXPAXH@Z size=22
void AllocObj::Release12(void* p, int count) {
    AllocBase* a = this;
    a->Free(p, count * 12);
}

// FUNCTION: SpinTires.exe 0x009fd1d0 ?Release8@AllocObj@exe_av@@QAEXPAXH@Z size=21
void AllocObj::Release8(void* p, int count) {
    AllocBase* a = this;
    a->Free(p, count * 8);
}

extern "C" exe_av::AllocBase g_AllocBuf;  // SpinTires.exe 0x00c9d034

// FUNCTION: SpinTires.exe 0x009fd3d0 ?ReleaseGlobalA@BufObj@exe_av@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AllocBuf
// RELOC: 0x2a DIR32 _g_AllocBuf
void BufObj::ReleaseGlobalA() {
    u32 flags = m_flags;
    m_used = 0;
    if ((flags & 0x80000000u) == 0) {
        exe_av::AllocBase* p = &g_AllocBuf;
        p->Free(m_ptr, (flags & 0x3FFFFFFF) * 8);
    }
    m_ptr = 0;
    m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x009fd530 ?ReleaseGlobalB@BufObj@exe_av@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AllocBuf
// RELOC: 0x2a DIR32 _g_AllocBuf
void BufObj::ReleaseGlobalB() {
    u32 flags = m_flags;
    m_used = 0;
    if ((flags & 0x80000000u) == 0) {
        exe_av::AllocBase* p = &g_AllocBuf;
        p->Free(m_ptr, (flags & 0x3FFFFFFF) * 8);
    }
    m_ptr = 0;
    m_flags = 0x80000000;
}

extern "C" const u32 g_AV_Init30[12];  // SpinTires.exe 0x00bed100

// FUNCTION: SpinTires.exe 0x009f7890 ?Reset@C0Obj@exe_av@@QAEXXZ size=326
// RELOC: 0x1 DIR32 _g_AV_Init30
// RELOC: 0xb DIR32 _g_AV_Init30
// RELOC: 0x13 DIR32 _g_AV_Init30
// RELOC: 0x1c DIR32 _g_AV_Init30
// RELOC: 0x24 DIR32 _g_AV_Init30
// RELOC: 0x2d DIR32 _g_AV_Init30
// RELOC: 0x35 DIR32 _g_AV_Init30
// RELOC: 0x3e DIR32 _g_AV_Init30
// RELOC: 0x46 DIR32 _g_AV_Init30
// RELOC: 0x4f DIR32 _g_AV_Init30
// RELOC: 0x57 DIR32 _g_AV_Init30
// RELOC: 0x60 DIR32 _g_AV_Init30
// RELOC: 0xbc DIR32 _g_AV_Init30
// RELOC: 0xc8 DIR32 _g_AV_Init30
// RELOC: 0xd3 DIR32 _g_AV_Init30
// RELOC: 0xdf DIR32 _g_AV_Init30
// RELOC: 0xea DIR32 _g_AV_Init30
// RELOC: 0xf6 DIR32 _g_AV_Init30
// RELOC: 0x101 DIR32 _g_AV_Init30
// RELOC: 0x10d DIR32 _g_AV_Init30
// RELOC: 0x118 DIR32 _g_AV_Init30
// RELOC: 0x124 DIR32 _g_AV_Init30
// RELOC: 0x12f DIR32 _g_AV_Init30
// RELOC: 0x13b DIR32 _g_AV_Init30
static __forceinline void Clear24(float* p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
    p[14] = 0;
    p[15] = 0;
    p[16] = 0;
    p[17] = 0;
    p[18] = 0;
    p[19] = 0;
    p[20] = 0;
    p[21] = 0;
    p[22] = 0;
    p[23] = 0;
}

void C0Obj::Reset() {
    m_hdr.m_q[0].m_v[0] = g_AV_Init30[0];
    m_hdr.m_q[0].m_v[1] = g_AV_Init30[1];
    m_hdr.m_q[0].m_v[2] = g_AV_Init30[2];
    m_hdr.m_q[0].m_v[3] = g_AV_Init30[3];
    m_hdr.m_q[1].m_v[0] = g_AV_Init30[4];
    m_hdr.m_q[1].m_v[1] = g_AV_Init30[5];
    m_hdr.m_q[1].m_v[2] = g_AV_Init30[6];
    m_hdr.m_q[1].m_v[3] = g_AV_Init30[7];
    m_hdr.m_q[2].m_v[0] = g_AV_Init30[8];
    m_hdr.m_q[2].m_v[1] = g_AV_Init30[9];
    m_hdr.m_q[2].m_v[2] = g_AV_Init30[10];
    m_hdr.m_q[2].m_v[3] = g_AV_Init30[11];
    Clear24(m_f);
    m_tail.m_q[0].m_v[0] = g_AV_Init30[0];
    m_tail.m_q[0].m_v[1] = g_AV_Init30[1];
    m_tail.m_q[0].m_v[2] = g_AV_Init30[2];
    m_tail.m_q[0].m_v[3] = g_AV_Init30[3];
    m_tail.m_q[1].m_v[0] = g_AV_Init30[4];
    m_tail.m_q[1].m_v[1] = g_AV_Init30[5];
    m_tail.m_q[1].m_v[2] = g_AV_Init30[6];
    m_tail.m_q[1].m_v[3] = g_AV_Init30[7];
    m_tail.m_q[2].m_v[0] = g_AV_Init30[8];
    m_tail.m_q[2].m_v[1] = g_AV_Init30[9];
    m_tail.m_q[2].m_v[2] = g_AV_Init30[10];
    m_tail.m_q[2].m_v[3] = g_AV_Init30[11];
}

// FUNCTION: SpinTires.exe 0x009ec950 _FUN_009ec950 size=80
// RELOC: 0x29 DIR32 __real@3e80000000000000
extern "C" void __cdecl FUN_009ec950(const exe_av::Quad* a, const exe_av::Quad* b, exe_av::Rec32** out) {
    exe_av::Rec32* d = *out;
    d->m_a = *a;
    float t = *reinterpret_cast<float*>(&d->m_a) + 1.1920928955078125e-07;
    d->m_b = *b;
    *reinterpret_cast<float*>(&d->m_a) = t;
    *reinterpret_cast<u8*>(&d->m_a) = 0x1A;
    *out = d + 1;
}

// FUNCTION: SpinTires.exe 0x009ec9a0 _FUN_009ec9a0 size=62
// RELOC: 0x25 DIR32 __real@3e80000000000000
extern "C" void __cdecl FUN_009ec9a0(const exe_av::Quad* a, void* b, exe_av::Rec32** out) {
    exe_av::Rec32* d = *out;
    d->m_a = *a;
    *reinterpret_cast<float*>(&d->m_a) += 1.1920928955078125e-07;
    *reinterpret_cast<void**>(&d->m_b) = b;
    *reinterpret_cast<u8*>(&d->m_a) = 0x1B;
    *out = d + 1;
}

// FUNCTION: SpinTires.exe 0x009f7710 ?CopyFrom@BlockC0@exe_av@@QAEXPBU12@@Z size=378
void BlockC0::CopyFrom(const BlockC0* src) {
    m_q[0] = src->m_q[0];
    m_q[1] = src->m_q[1];
    m_q[2] = src->m_q[2];
    m_q[3] = src->m_q[3];
    m_q[4] = src->m_q[4];
    m_q[5] = src->m_q[5];
    m_q[6] = src->m_q[6];
    m_q[7] = src->m_q[7];
    m_q[8] = src->m_q[8];
    m_q[9] = src->m_q[9];
    m_q[10] = src->m_q[10];
    m_q[11] = src->m_q[11];
}

// Blocked (LTCG-ABI wall): SpinTires.exe 0x009ef840 (19 B) is a byte-exact
// twin of 0x009ef8b0 (both absent from functions.tsv; 9 int3 pad bytes
// after the 19 B body).  The target takes inputs in eax (dst), ecx (src)
// and edx (count) and ends with `pop esi; ret 0x10`; no standard C++ ABI
// places three arguments in eax/ecx/edx alongside 16 stack bytes.
// First differing instruction: `mov esi, [ecx]` (a standard ABI loads its
// first argument from `[esp+4]`).  Documented, not forced.

} // namespace exe_av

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
// FUNCTION: SpinTires.exe 0x009ea8e0 ?sqrtA_009ea8e0@@YAMM@Z size=18
// RELOC: 0x5 REL32 _CIsqrt
float __cdecl sqrtA_009ea8e0(float x) { return sqrt(x); }

// FUNCTION: SpinTires.exe 0x009ea900 _FUN_009ea900 size=1
extern "C" void FUN_009ea900(void) {}

// FUNCTION: SpinTires.exe 0x009eca10 @FUN_009eca10@4 size=4
extern "C" u32* __fastcall FUN_009eca10(void* self) { return (u32*)((char*)self + 0xc); }

// FUNCTION: SpinTires.exe 0x009eca20 @FUN_009eca20@4 size=3
extern "C" void* __fastcall FUN_009eca20(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x009eca30 @FUN_009eca30@4 size=3
extern "C" void* __fastcall FUN_009eca30(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x009eca40 @FUN_009eca40@4 size=3
extern "C" void* __fastcall FUN_009eca40(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x009ecc10 ?sqrtA_009ecc10@@YAMM@Z size=18
// RELOC: 0x5 REL32 _CIsqrt
float __cdecl sqrtA_009ecc10(float x) { return sqrt(x); }

// FUNCTION: SpinTires.exe 0x009ed600 _FUN_009ed600 size=1
extern "C" void FUN_009ed600(void) {}

// FUNCTION: SpinTires.exe 0x009ed610 @FUN_009ed610@4 size=3
extern "C" void* __fastcall FUN_009ed610(void* self) { return *(void**)self; }

struct S8At0_009ed620 { int Get() const; };
// FUNCTION: SpinTires.exe 0x009ed620 ?Get@S8At0_009ed620@@QBEHXZ size=4
int S8At0_009ed620::Get() const { return *(const s8*)this; }

extern "C" void __cdecl FUN_009ef9b0();
// FUNCTION: SpinTires.exe 0x009f1e60 _FUN_009f1e60 size=5
// RELOC: 0x1 REL32 _FUN_009ef9b0
extern "C" void FUN_009f1e60(void) { FUN_009ef9b0(); }

// FUNCTION: SpinTires.exe 0x009f1e70 @FUN_009f1e70@4 size=4
extern "C" float __fastcall FUN_009f1e70(void* self) { return *(float*)((char*)self + 0xc); }

// FUNCTION: SpinTires.exe 0x009f1e80 @FUN_009f1e80@4 size=5
extern "C" int __fastcall FUN_009f1e80(void* self) { return ((unsigned char*)self)[4]; }

// FUNCTION: SpinTires.exe 0x009f2490 ?sqrtA_009f2490@@YAMM@Z size=18
// RELOC: 0x5 REL32 _CIsqrt
float __cdecl sqrtA_009f2490(float x) { return sqrt(x); }

// FUNCTION: SpinTires.exe 0x009f72e0 @FUN_009f72e0@4 size=4
extern "C" u8* __fastcall FUN_009f72e0(void* self) { return (u8*)self + 0x10; }

// FUNCTION: SpinTires.exe 0x009f7340 @FUN_009f7340@4 size=3
extern "C" void* __fastcall FUN_009f7340(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x009f74a0 @FUN_009f74a0@4 size=3
extern "C" void* __fastcall FUN_009f74a0(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x009f8300 ?sqrtA_009f8300@@YAMM@Z size=18
// RELOC: 0x5 REL32 _CIsqrt
float __cdecl sqrtA_009f8300(float x) { return sqrt(x); }

// FUNCTION: SpinTires.exe 0x009f8330 _FUN_009f8330 size=22
extern "C" float __cdecl FUN_009f8330(float x, float y) { return (float)pow(x, y); }

// FUNCTION: SpinTires.exe 0x009faaf0 _FUN_009faaf0 size=1
extern "C" void FUN_009faaf0(void) {}

// FUNCTION: SpinTires.exe 0x009fab00 _FUN_009fab00 size=1
extern "C" void FUN_009fab00(void) {}

// FUNCTION: SpinTires.exe 0x009fac20 ?sqrtA_009fac20@@YAMM@Z size=18
// RELOC: 0x5 REL32 _CIsqrt
float __cdecl sqrtA_009fac20(float x) { return sqrt(x); }

// FUNCTION: SpinTires.exe 0x009fc650 _FUN_009fc650 size=1
extern "C" void FUN_009fc650(void) {}

// FUNCTION: SpinTires.exe 0x009fc670 @FUN_009fc670@4 size=4
extern "C" u32 __fastcall FUN_009fc670(const void* self) { return *(const u32*)((const u8*)self + 4); }

// FUNCTION: SpinTires.exe 0x009fc680 @FUN_009fc680@4 size=3
extern "C" void* __fastcall FUN_009fc680(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x009fc6b0 _FUN_009fc6b0 size=1
extern "C" void FUN_009fc6b0(void) {}

// FUNCTION: SpinTires.exe 0x009fc6e0 @FUN_009fc6e0@4 size=4
extern "C" u32 __fastcall FUN_009fc6e0(const void* self) { return *(const u32*)((const u8*)self + 4); }

// FUNCTION: SpinTires.exe 0x009fc740 _FUN_009fc740 size=1
extern "C" void FUN_009fc740(void) {}

struct Dispatch28_009fc750 { W30_DispInner* m_p; void* m_pad[2]; void Dispatch(int a, int b); };
// FUNCTION: SpinTires.exe 0x009fc750 ?Dispatch@Dispatch28_009fc750@@QAEXHH@Z size=19
void Dispatch28_009fc750::Dispatch(int a, int b) {
    void (__thiscall* fn)(void*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

// FUNCTION: SpinTires.exe 0x009fc7b0 _FUN_009fc7b0 size=1
extern "C" void FUN_009fc7b0(void) {}

struct PushView_009fc910 { s32* m_data; int m_size; u32 m_cap; s32* Push(void* alloc, s32* item); };
DECOMP_OFFSET_ASSERT(PushView_009fc910, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushView_009fc910, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x009fc910 ?Push@PushView_009fc910@@QAEPAHPAXPAH@Z size=55
s32* PushView_009fc910::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

struct PushView_009fca90 { s32* m_data; int m_size; u32 m_cap; s32* Push4(s32* item); };
DECOMP_OFFSET_ASSERT(PushView_009fca90, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushView_009fca90, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x009fca90 ?Push4@PushView_009fca90@@QAEPAHPAH@Z size=55
s32* PushView_009fca90::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

struct W30_SBufRel_009fcb20 { void* m_ptr; int m_unused; u32 m_size; void Release(); };
// FUNCTION: SpinTires.exe 0x009fcb20 ?Release@W30_SBufRel_009fcb20@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
void W30_SBufRel_009fcb20::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((W30_SBufAlloc*)&g_exe_00c9d034)->Free(m_ptr, (m_size & 0x3fffffffu) * 12);
    }
    m_ptr = 0; m_size = 0x80000000u;
}

struct BufVec28_009fcb60 { void* m_data; int m_size; u32 m_cap; void ReleaseWithAlloc(void* alloc); };
// FUNCTION: SpinTires.exe 0x009fcb60 ?ReleaseWithAlloc@BufVec28_009fcb60@@QAEXPAX@Z size=58
void BufVec28_009fcb60::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtblThis* vt = *(W30_DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0; m_cap = 0x80000000u;
}

struct W30_SBufRel_009fcbf0 { void* m_ptr; int m_unused; u32 m_size; void Release(); };
// FUNCTION: SpinTires.exe 0x009fcbf0 ?Release@W30_SBufRel_009fcbf0@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
void W30_SBufRel_009fcbf0::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((W30_SBufAlloc*)&g_exe_00c9d034)->Free(m_ptr, (m_size & 0x3fffffffu) * 12);
    }
    m_ptr = 0; m_size = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x009fcc30 @FUN_009fcc30@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_009fcc30(GlobVec28* self) { ReleaseGlob<4>(self); }

// FUNCTION: SpinTires.exe 0x009fccf0 @FUN_009fccf0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_009fccf0(GlobVec28* self) { ReleaseGlob<4>(self); }

// FUNCTION: SpinTires.exe 0x009fd0e0 _FUN_009fd0e0 size=1
extern "C" void FUN_009fd0e0(void) {}

// FUNCTION: SpinTires.exe 0x009fd110 @FUN_009fd110@4 size=4
extern "C" u32 __fastcall FUN_009fd110(const void* self) { return *(const u32*)((const u8*)self + 4); }

// FUNCTION: SpinTires.exe 0x009fd120 @FUN_009fd120@4 size=3
extern "C" void* __fastcall FUN_009fd120(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x009fd170 _FUN_009fd170 size=1
extern "C" void FUN_009fd170(void) {}

// FUNCTION: SpinTires.exe 0x009fd180 _FUN_009fd180 size=1
extern "C" void FUN_009fd180(void) {}

extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
struct GrowVec_009fd220 { void* m_data; u32 m_size; u32 m_cap; int Grow(void* alloc, int desired); };
// FUNCTION: SpinTires.exe 0x009fd220 ?Grow@GrowVec_009fd220@@QAEHPAXH@Z size=49
int GrowVec_009fd220::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0(alloc, this, next, 8);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x009fd330 _FUN_009fd330 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_009fd330(void* p) { NotifyTls28(p); }

struct FlagCtor_009fe2f0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
extern "C" void __fastcall W30Fast_009fd070(void*);
// FUNCTION: SpinTires.exe 0x009fe2f0 ?Construct@FlagCtor_009fe2f0@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_009fd070@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* FlagCtor_009fe2f0::Construct(bool freeBlock) {
    W30Fast_009fd070(this);
    if (freeBlock & 1) {
        FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x009fe370 ?sqrtA_009fe370@@YAMM@Z size=18
// RELOC: 0x5 REL32 _CIsqrt
float __cdecl sqrtA_009fe370(float x) { return sqrt(x); }

// FUNCTION: SpinTires.exe 0x009fe390 ?rsqrtA_009fe390@@YAMM@Z size=30
// RELOC: 0x5 REL32 _CIsqrt
float __cdecl rsqrtA_009fe390(float x) { return 1.0f / sqrt(x); }

// === WAVE 30 END ===

// === WAVE 31 EXACT-TWIN HARVEST (exe_av) ===
extern "C" char g_exe_r_alloc[];
extern "C" char g_Alloc[];
extern "C" void __cdecl FUN_00597460(void* alloc, void* cont, int size);

namespace w31_av {
struct Alloc_0059dc00 {
    virtual void m0(); virtual void m1(); virtual void m2();
    virtual void m3(); virtual void Free(void* p, u32 bytes);
};
struct BufRelA_009fc990 {
    void* m_ptr; int m_count; u32 m_size;
    void Release(Alloc_0059dc00* a);
};
struct AoTriple3 { u32 m_0; u32 m_4; u32 m_8; };
struct AoPushRec3A_009fcad0 {
    void* m_data; s32 m_count; u32 m_cap;
    void Push(void* buf, const AoTriple3* src);
};
struct AoPushRec3B_009fcba0 {
    void* m_data; s32 m_count; u32 m_cap;
    void Push(const AoTriple3* src);
};
struct Elem8 { u32 m_d[2]; };
struct Vec8B_009fd360 { Elem8* m_first; u32 m_count; u32 m_cap; int Reserve(int n); };
DECOMP_OFFSET_ASSERT(Vec8B_009fd360, m_cap, 0x08);
struct Vec8A_009fd3a0 { Elem8* m_first; u32 m_count; u32 m_cap; Elem8* MakeRoom(); };
DECOMP_OFFSET_ASSERT(Vec8A_009fd3a0, m_cap, 0x08);
struct MakeRoomAlloc_009fd260 { u32* m_first; u32 m_count; u32 m_cap; u32* MakeRoom(void* alloc); };
DECOMP_OFFSET_ASSERT(MakeRoomAlloc_009fd260, m_cap, 0x08);
struct Callee_009fd8b0 { void Method(); };
struct TailLoad_009fd030 { u8 m_pad[8]; void* m_target; void Go(); };
DECOMP_OFFSET_ASSERT(TailLoad_009fd030, m_target, 0x8);
} // namespace w31_av

// FUNCTION: SpinTires.exe 0x009fc990 ?Release@BufRelA_009fc990@w31_av@@QAEXPAUAlloc_0059dc00@2@@Z size=61
void w31_av::BufRelA_009fc990::Release(Alloc_0059dc00* a) {
    m_count = 0;
    if (!(m_size & 0x80000000u)) a->Free(m_ptr, (m_size & 0x3fffffffu) * 12);
    m_ptr = 0; m_size = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x009fcad0 ?Push@AoPushRec3A_009fcad0@w31_av@@QAEXPAXPBUAoTriple3@2@@Z size=74
// RELOC: 0x19 REL32 _FUN_00597460
void w31_av::AoPushRec3A_009fcad0::Push(void* buf, const AoTriple3* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460(buf, this, 12);
    }
    AoTriple3* slot = (AoTriple3*)((char*)m_data + m_count * sizeof(AoTriple3));
    if (slot) {
        slot->m_0 = src->m_0; slot->m_4 = src->m_4; slot->m_8 = src->m_8;
    }
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x009fcba0 ?Push@AoPushRec3B_009fcba0@w31_av@@QAEXPBUAoTriple3@2@@Z size=74
// RELOC: 0x14 DIR32 _g_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
void w31_av::AoPushRec3B_009fcba0::Push(const AoTriple3* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460(&g_Alloc, this, 12);
    }
    AoTriple3* slot = (AoTriple3*)((char*)m_data + m_count * sizeof(AoTriple3));
    if (slot) {
        slot->m_0 = src->m_0; slot->m_4 = src->m_4; slot->m_8 = src->m_8;
    }
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x009fd030 ?Go@TailLoad_009fd030@w31_av@@QAEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Callee_009fd8b0@w31_av@@QAEXXZ
void w31_av::TailLoad_009fd030::Go() {
    ((Callee_009fd8b0*)m_target)->Method();
}

// FUNCTION: SpinTires.exe 0x009fd260 ?MakeRoom@MakeRoomAlloc_009fd260@w31_av@@QAEPAIPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
u32* w31_av::MakeRoomAlloc_009fd260::MakeRoom(void* alloc) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(alloc, this, 8);
    }
    u32& n = m_count;
    u32* p = m_first + n * 2;
    ++n;
    return p;
}

// FUNCTION: SpinTires.exe 0x009fd360 ?Reserve@Vec8B_009fd360@w31_av@@QAEHH@Z size=49
// RELOC: 0x1d DIR32 _g_exe_r_alloc
// RELOC: 0x22 REL32 _FUN_005973d0
int w31_av::Vec8B_009fd360::Reserve(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        return FUN_005973d0(g_exe_r_alloc, this, cap, 8);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x009fd3a0 ?MakeRoom@Vec8A_009fd3a0@w31_av@@QAEPAUElem8@2@XZ size=46
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
w31_av::Elem8* w31_av::Vec8A_009fd3a0::MakeRoom() {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, 8);
    }
    return &m_first[m_count++];
}
