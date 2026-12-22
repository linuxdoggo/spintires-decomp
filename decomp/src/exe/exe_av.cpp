#include "exe/exe_av.h"

#include <math.h>
#include <string.h>

// ---------------------------------------------------------------------------
// SpinTires.exe 0x009e0000..0x009fffff leaf helpers (unit exe/exe_av).
// See exe_av.h for the recovered layouts.
// ---------------------------------------------------------------------------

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

// Residue: target `mov edx, [ecx+0x1c]` vs base `<nop>` (register/schedule).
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
// RELOC: 0x37 DIR32 __real@0000000000000000
float DotObj::Dot(const DotObj* p, const DotObj* q) const {
    float x = m_v.m_x * q->m_a.m_x;
    float y = m_v.m_y * q->m_a.m_y;
    float z = m_v.m_z * q->m_a.m_z;
    x *= p->m_b.m_x;
    y *= p->m_b.m_y;
    z *= p->m_b.m_z;
    float r = x + 0.0;
    r += y;
    r += z;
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
// RELOC: 0x3b DIR32 __real@0000000000000000
extern "C" float __cdecl FUN_009f2390(const exe_av::VecAt50A* a, const exe_av::VecAt50B* b,
                                      const exe_av::CtxC* c, float s1, float s2) {
    float t1 = a->m_v.m_x * c->m_p0.m_x;
    float t2 = a->m_v.m_y * c->m_p0.m_y;
    float t3 = a->m_v.m_z * c->m_p0.m_z;
    float t4 = b->m_v.m_x * c->m_p1.m_x;
    float t5 = c->m_p1.m_y * b->m_v.m_y;
    float t6 = c->m_p1.m_z * b->m_v.m_z;
    t1 += t4;
    t2 += t5;
    t3 += t6;
    float s = t1 + 0.0;
    s += t2;
    s += t3;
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
// RELOC: 0xb6 DIR32 __real@0000000000000000
#pragma optimize("y", off)
float DotObj2::Dot(const DotA* a, const DotB* b, const DotC* c) const {
    float tx = c->m_0.m_x * m_a.m_x;
    float ty = c->m_0.m_y * m_a.m_y;
    float tz = c->m_0.m_z * m_a.m_z;
    float ux = c->m_1.m_x * m_b.m_x;
    float uy = c->m_1.m_y * m_b.m_y;
    float uz = c->m_1.m_z * m_b.m_z;
    tx *= a->m_w.m_x;
    ty *= a->m_w.m_y;
    tz *= a->m_w.m_z;
    ux *= b->m_w.m_x;
    uy *= b->m_w.m_y;
    uz *= b->m_w.m_z;
    tx += ux;
    ty += uy;
    tz += uz;
    float s = tx + 0.0;
    s += ty;
    s += tz;
    return s;
}
#pragma optimize("y", on)

} // namespace exe_av

namespace exe_av {

// Residue: target `push ebp` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x009ef6f0 ?DotC@MixThisA@exe_av@@QBEMPBUMixSrc2@2@PBUMixSrc1@2@@Z size=229
// RELOC: 0xb9 DIR32 __real@0000000000000000
float MixThisA::DotC(const MixSrc2* s2, const MixSrc1* s1) const {
    float t0 = s1->m_p0.m_x * m_a.m_x;
    float t1 = s1->m_p0.m_y * m_a.m_y;
    float t2 = s1->m_p0.m_z * m_a.m_z;
    float t3 = s1->m_p1.m_x * m_c.m_x;
    float t4 = s1->m_p1.m_y * m_c.m_y;
    float t5 = s1->m_p1.m_z * m_c.m_z;
    float w = s2->m_k;
    float u0 = w * t0;
    float u1 = w * t1;
    float u2 = w * t2;
    t0 *= s2->m_w.m_x;
    t1 *= s2->m_w.m_y;
    t2 *= s2->m_w.m_z;
    t0 -= u0;
    t1 -= u1;
    t2 -= u2;
    float s = t0 + 0.0;
    s += t1;
    s += t2;
    return s;
}

// Residue: target `push ebp` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x009fa650 ?DotB@MixThisA@exe_av@@QBEMPBUMixSrc2@2@PBUMixSrc1@2@@Z size=229
// RELOC: 0xb9 DIR32 __real@0000000000000000
float MixThisA::DotB(const MixSrc2* s2, const MixSrc1* s1) const {
    float t0 = s1->m_p0.m_x * m_a.m_x;
    float t1 = s1->m_p0.m_y * m_a.m_y;
    float t2 = s1->m_p0.m_z * m_a.m_z;
    float t3 = s1->m_p1.m_x * m_b.m_x;
    float t4 = s1->m_p1.m_y * m_b.m_y;
    float t5 = s1->m_p1.m_z * m_b.m_z;
    float w = s2->m_k;
    float u0 = w * t0;
    float u1 = w * t1;
    float u2 = w * t2;
    t0 *= s2->m_w.m_x;
    t1 *= s2->m_w.m_y;
    t2 *= s2->m_w.m_z;
    t0 -= u0;
    t1 -= u1;
    t2 -= u2;
    float s = t0 + 0.0;
    s += t1;
    s += t2;
    return s;
}

} // namespace exe_av

// Residue: target `push ebp` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x009ea7a0 _FUN_009ea7a0 size=258
// RELOC: 0xd8 DIR32 __real@0000000000000000
extern "C" float __cdecl FUN_009ea7a0(const exe_av::FrmA* a, const exe_av::FrmB* b, const exe_av::FrmC* c) {
    float t0 = a->m_e.m_x * c->m_1.m_x;
    float t1 = a->m_e.m_y * c->m_1.m_y;
    float t2 = a->m_e.m_z * c->m_1.m_z;
    float d0 = a->m_d.m_x - b->m_d.m_x;
    float d1 = a->m_d.m_y - b->m_d.m_y;
    float d2 = a->m_d.m_z - b->m_d.m_z;
    float u0 = b->m_e.m_x * c->m_2.m_x;
    float u1 = b->m_e.m_y * c->m_2.m_y;
    float u2 = b->m_e.m_z * c->m_2.m_z;
    d0 *= c->m_0.m_x;
    d1 *= c->m_0.m_y;
    d2 *= c->m_0.m_z;
    t0 += u0;
    t1 += u1;
    t2 += u2;
    t0 += d0;
    t1 += d1;
    t2 += d2;
    float s = t0 + 0.0;
    s += t1;
    s += t2;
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

// Residue (99.7%): target stores the invalid result through eax
// (`mov eax,[esp+0xc]; movb [eax],0`), base through edx - the two registers are
// both dead there (register/schedule).
// FUNCTION: SpinTires.exe 0x009fe720 _FUN_009fe720 size=66
extern "C" void __cdecl FUN_009fe720(u8* out, const exe_av::LimitA* b, const exe_av::WordArrA* a) {
    for (int i = 0; i < a->m_count; ++i) {
        s16 w = a->m_array[i];
        if (w < 0 || w >= b->m_limit) {
            *out = 0;
            return;
        }
    }
    *out = 1;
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
// RELOC: 0x8 DIR32 __real@3e80000000000000
void Rec130::Begin(int index, const u32* src, float a, float b) {
    m_time += 1.1920928955078125e-07;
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
    exe_av::Rec50* r = (*cur)++;
    r->m_time += 1.1920928955078125e-07;
    *reinterpret_cast<u8*>(&r->m_time) = 0x0A;
    r->m_30 = a->m_8 * b->m_4;
    r->m_34 = a->m_c * b->m_4;
    r->m_38 = a->m_4;
    r->m_3c = a->m_10;
    r->m_40 = a->m_14;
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

} // namespace exe_av
