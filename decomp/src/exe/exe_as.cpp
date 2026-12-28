#include <math.h>

#include "exe/exe_as.h"

namespace exe_as {

// FUNCTION: SpinTires.exe 0x00982980 ??0Array12@exe_as@@QAE@XZ size=23
Array12::Array12() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

// FUNCTION: SpinTires.exe 0x009829b0 ?GetAt@Array12@exe_as@@QAEPAUElem12@2@H@Z size=15
Elem12* Array12::GetAt(int index) {
    return index + m_data;
}

// FUNCTION: SpinTires.exe 0x00982a20 ?GetCapacity@Array12@exe_as@@QBEIXZ size=9
u32 Array12::GetCapacity() const {
    return m_capacityAndFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00982970 ?IsEmpty@Array12@exe_as@@QBEPA_NPA_N@Z size=16
bool* Array12::IsEmpty(bool* out) const {
    *out = m_size == 0;
    return out;
}

// FUNCTION: SpinTires.exe 0x00982c20 ?SetSizeZero@Array12@exe_as@@QAEXXZ size=8
void Array12::SetSizeZero() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x009829d0 ??0Array20A@exe_as@@QAE@XZ size=23
Array20A::Array20A() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0098c210 ?GetAt@Array20A@exe_as@@QAEPAUElem20@2@H@Z size=15
Elem20* Array20A::GetAt(int index) {
    return index + m_data;
}

// FUNCTION: SpinTires.exe 0x00982a30 ?GetCapacity@Array20A@exe_as@@QBEIXZ size=9
u32 Array20A::GetCapacity() const {
    return m_capacityAndFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0098c460 ?SetSizeZero@Array20A@exe_as@@QAEXXZ size=8
void Array20A::SetSizeZero() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x00982a00 ?GetAt@Array80@exe_as@@QAEPAUElem80@2@H@Z size=15
Elem80* Array80::GetAt(int index) {
    return index + m_data;
}

// FUNCTION: SpinTires.exe 0x0098c3c0 ??0Array80@exe_as@@QAE@XZ size=23
Array80::Array80() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00982be0 ??0Array8@exe_as@@QAE@XZ size=23
Array8::Array8() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00982d30 ?SetSizeZero@Array8@exe_as@@QAEXXZ size=8
void Array8::SetSizeZero() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x00982c00 ??0Array16@exe_as@@QAE@XZ size=23
Array16::Array16() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0098c340 ?GetCapacity@Array16@exe_as@@QBEIXZ size=9
u32 Array16::GetCapacity() const {
    return m_capacityAndFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0098c580 ?SetSizeZero@Array16@exe_as@@QAEXXZ size=8
void Array16::SetSizeZero() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x0098c1d0 ??0Array4@exe_as@@QAE@XZ size=23
Array4::Array4() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0098c370 ?GetCapacity@Array4@exe_as@@QBEIXZ size=9
u32 Array4::GetCapacity() const {
    return m_capacityAndFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0098c290 ??0Array20B@exe_as@@QAE@XZ size=23
Array20B::Array20B() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0098c200 ?GetAt@Array20B@exe_as@@QAEPAUElem20@2@H@Z size=15
Elem20* Array20B::GetAt(int index) {
    return index + m_data;
}

// FUNCTION: SpinTires.exe 0x009828f0 ?SetFlag800@Flags16@exe_as@@QAEXXZ size=10
void Flags16::SetFlag800() {
    m_flags |= 0x800;
}

// FUNCTION: SpinTires.exe 0x00982900 ??0Float4@exe_as@@QAE@XZ size=12
// RELOC: 0x2 DIR32 _g_AS_Float_BFA4B4
Float4::Float4() : m_value(g_AS_Float_BFA4B4) {}

// FUNCTION: SpinTires.exe 0x00982920 ??0VtblAt0@exe_as@@QAE@XZ size=9
// RELOC: 0x4 DIR32 _g_AS_vtbl_c1f72c
VtblAt0::VtblAt0() {
    m_vtable = g_AS_vtbl_c1f72c;
}

// FUNCTION: SpinTires.exe 0x00982930 ?IsNot@ByteValue@exe_as@@QBEPA_NPA_NE@Z size=18
bool* ByteValue::IsNot(bool* out, u8 value) const {
    *out = m_value != value;
    return out;
}

// FUNCTION: SpinTires.exe 0x00982950 ?IsNotEmpty@Range0C@exe_as@@QBEPA_NPA_N@Z size=17
bool* Range0C::IsNotEmpty(bool* out) const {
    *out = m_end != m_begin;
    return out;
}

// ---------------------------------------------------------------------------
// Element-wise copy/fill helpers (template bodies of the hkArray containers).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00982b30 ?copy12@exe_as@@YAXPAUElem12@1@HPBU21@@Z size=52
void copy12(Elem12* dst, int count, const Elem12* src) {
    for (int i = 0; i < count; ++i) {
        Elem12* dstElem = dst + i;
        if (dstElem != 0) {
            *dstElem = src[i];
        }
    }
}

// FUNCTION: SpinTires.exe 0x00982cc0 ?fill12@exe_as@@YAXPAUElem12@1@HPBU21@@Z size=47
void fill12(Elem12* dst, int count, const Elem12* value) {
    if (count > 0) {
        Elem12* p = dst;
        do {
            if (p != 0) {
                *p = *value;
            }
            ++p;
        } while (--count);
    }
}


// FUNCTION: SpinTires.exe 0x009839b0 ??0FloatArrayCtor@exe_as@@QAE@_N@Z size=57
// RELOC: 0x28 DIR32 _g_AS_Float_C57038
FloatArrayCtor::FloatArrayCtor(bool b) : m_a(0), m_b(0), m_c(0x80000000) {
    m_f = b ? 0.0f : g_AS_Float_C57038;
}

// FUNCTION: SpinTires.exe 0x00985230 ?Set@IntAt0@exe_as@@QAEXH@Z size=9
void IntAt0::Set(int value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x009852c0 ?IsPositive@PosCheck@exe_as@@QBEPA_NPA_N@Z size=16
bool* PosCheck::IsPositive(bool* out) const {
    *out = m_value > 0;
    return out;
}

// FUNCTION: SpinTires.exe 0x009859d0 ?Clear@PtrClear@exe_as@@QAEXXZ size=8
void PtrClear::Clear() {
    m_ptr = 0;
}

// FUNCTION: SpinTires.exe 0x009863a0 ?Init@VtblPair2@exe_as@@QAEXXZ size=14
// RELOC: 0x3 DIR32 _g_AS_vtbl_c04fa4
// RELOC: 0x9 DIR32 _g_AS_vtbl_bfdb90
void VtblPair2::Init() {
    m_vtable4 = g_AS_vtbl_c04fa4;
    m_vtable0 = g_AS_vtbl_bfdb90;
}

// FUNCTION: SpinTires.exe 0x00986d50 ??0Rec2C@exe_as@@QAE@ABU01@@Z size=73
Rec2C::Rec2C(const Rec2C& src)
    : m0(src.m0), m1(src.m1), m2(src.m2), m3(src.m3), m4(src.m4), m5(src.m5),
      m6(src.m6), m7(src.m7), m20(src.m20), m24(src.m24), m28(src.m28) {}

// FUNCTION: SpinTires.exe 0x00986ce0 ??0ZeroBlockA@exe_as@@QAE@XZ size=20
ZeroBlockA::ZeroBlockA() {
    m_20 = 0;
    m_24 = 0;
    m_28 = 0;
    m_3c = 0;
    m_3d = 0;
}

// FUNCTION: SpinTires.exe 0x0098cb90 ??0ZeroBlockB@exe_as@@QAE@XZ size=59
ZeroBlockB::ZeroBlockB() {
    m_20 = 0;
    m_24 = 0;
    m_28 = 0;
    m_50 = 0;
    m_54 = 0;
    m_58 = 0;
    m_80 = 0;
    m_84 = 0;
    m_88 = 0;
    m_b0 = 0;
    m_b4 = 0;
    m_b8 = 0;
}

// FUNCTION: SpinTires.exe 0x0098c140 ?GetAt@InlineIntsA@exe_as@@QAEPAHH@Z size=10
int* InlineIntsA::GetAt(int index) {
    return &m_items[index];
}

// FUNCTION: SpinTires.exe 0x0098c150 ?GetAt@InlineIntsB@exe_as@@QAEPAHH@Z size=10
int* InlineIntsB::GetAt(int index) {
    return &m_items[index];
}

// FUNCTION: SpinTires.exe 0x0098c160 ?Push@IntStack4@exe_as@@QAEXH@Z size=16
void IntStack4::Push(int value) {
    m_items[m_count] = value;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0098c180 ?IsFull@IntStack4@exe_as@@QBE_NXZ size=10
bool IntStack4::IsFull() const {
    return m_count >= 4;
}

// FUNCTION: SpinTires.exe 0x0098c7c0 ?Append@Elem20Array@exe_as@@QAEXPBUElem20@2@@Z size=55
void Elem20Array::Append(const Elem20* value) {
    Elem20* p = &m_data[m_size];
    if (p != 0) {
        *p = *value;
    }
    ++m_size;
}

// FUNCTION: SpinTires.exe 0x0098c230 ?Set@Set3C@exe_as@@QAEXHHH@Z size=23
void Set3C::Set(int a, int b, int c) {
    m0 = a;
    m1 = b;
    m2 = c;
}

// FUNCTION: SpinTires.exe 0x0098c2c0 ?Set@Set3D@exe_as@@QAEXHHH@Z size=23
void Set3D::Set(int a, int b, int c) {
    m0 = a;
    m1 = b;
    m2 = c;
}

// FUNCTION: SpinTires.exe 0x0098c190 ?HasElements@Range0C2@exe_as@@QBEPA_NPA_N@Z size=17
bool* Range0C2::HasElements(bool* out) const {
    *out = m_end != m_begin;
    return out;
}

// FUNCTION: SpinTires.exe 0x0099e090 ?SetC1@FloatHolder@exe_as@@QAEXM@Z size=10
void FloatHolder::SetC1(float v) {
    m_c = v;
}

// FUNCTION: SpinTires.exe 0x0099e0a0 ?SetC2@FloatHolder@exe_as@@QAEXM@Z size=10
void FloatHolder::SetC2(float v) {
    m_c = v;
}

// FUNCTION: SpinTires.exe 0x0099e0d0 ?SetC3@FloatHolder@exe_as@@QAEXM@Z size=10
void FloatHolder::SetC3(float v) {
    m_c = v;
}

// FUNCTION: SpinTires.exe 0x0099e0b0 ?Set1C@FloatHolder@exe_as@@QAEXM@Z size=10
void FloatHolder::Set1C(float v) {
    m_1c = v;
}

// FUNCTION: SpinTires.exe 0x0099e0c0 ?Set2C1@FloatHolder@exe_as@@QAEXM@Z size=10
void FloatHolder::Set2C1(float v) {
    m_2c = v;
}

// FUNCTION: SpinTires.exe 0x0099e0e0 ?Set2C2@FloatHolder@exe_as@@QAEXM@Z size=10
void FloatHolder::Set2C2(float v) {
    m_2c = v;
}

// FUNCTION: SpinTires.exe 0x0099ece0 ?Get1C@FloatOut@exe_as@@QBEXPAM@Z size=12
void FloatOut::Get1C(float* out) const {
    *out = m_1c;
}

// FUNCTION: SpinTires.exe 0x0099ecf0 ?Get2C@FloatOut@exe_as@@QBEXPAM@Z size=12
void FloatOut::Get2C(float* out) const {
    *out = m_2c;
}

// FUNCTION: SpinTires.exe 0x0099dec0 ?Get@ByteOut@exe_as@@QBEPAEPAE@Z size=12
u8* ByteOut::Get(u8* out) const {
    *out = m_value;
    return out;
}

// FUNCTION: SpinTires.exe 0x00986af0 ?Take40@BufferCursor@exe_as@@QAEHPAUConsumer@2@@Z size=40
int BufferCursor::Take40(Consumer* out) {
    if (m_38 > m_30) {
        out->m_38 = m_30;
        m_38 -= m_30;
        m_34 += m_30 * 0x40;
        return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00986b20 ?Take30A@BufferCursor@exe_as@@QAEHPAUConsumer@2@@Z size=43
int BufferCursor::Take30A(Consumer* out) {
    if (m_28 > m_20) {
        out->m_28 = m_20;
        m_28 -= m_20;
        m_24 += m_20 * 0x30;
        return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00986b50 ?Take30B@BufferCursor@exe_as@@QAEHPAUConsumer@2@@Z size=43
int BufferCursor::Take30B(Consumer* out) {
    if (m_3c > m_34) {
        out->m_3c = m_34;
        m_3c -= m_34;
        m_38 += m_34 * 0x30;
        return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00986b80 ?Take20@BufferCursor@exe_as@@QAEHPAUConsumer@2@@Z size=40
int BufferCursor::Take20(Consumer* out) {
    if (m_2c > m_24) {
        out->m_2c = m_24;
        m_2c -= m_24;
        m_28 += m_24 * 0x20;
        return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00986bb0 ?Take10@BufferCursor@exe_as@@QAEHPAUConsumer@2@@Z size=40
int BufferCursor::Take10(Consumer* out) {
    if (m_34 > m_2c) {
        out->m_34 = m_2c;
        m_34 -= m_2c;
        m_30 += m_2c * 0x10;
        return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x009882e0 ?Take50@BufferCursor@exe_as@@QAEHPAUConsumer@2@@Z size=43
int BufferCursor::Take50(Consumer* out) {
    if (m_28 > m_20) {
        out->m_28 = m_20;
        m_28 -= m_20;
        m_24 += m_20 * 0x50;
        return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00988310 ?Take40B@BufferCursor@exe_as@@QAEHPAUConsumer@2@@Z size=47
int BufferCursor::Take40B(Consumer* out) {
    if (m_28 > m_20) {
        out->m_28 = m_20;
        m_28 -= m_20;
        m_24 += m_20 * 0x40;
        m_30 = 0;
        return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x0099e9d0 ?SetType@CdRecord@exe_as@@QAEXE@Z size=23
// RELOC: 0x8 DIR32 _g_AS_Double_BF4BF0
void CdRecord::SetType(u8 t) {
    m_w0.f = (float)(m_w0.f + g_AS_Double_BF4BF0);
    m_w1.b[0] = t;
    m_w0.b[0] = 3;
}

// FUNCTION: SpinTires.exe 0x0099e9f0 ?Touch@CdRecord@exe_as@@QAEXH@Z size=16
// RELOC: 0x4 DIR32 _g_AS_Double_BF4BF0
void CdRecord::Touch(int unused) {
    (void)unused;
    m_w0.f = (float)(m_w0.f + g_AS_Double_BF4BF0);
    m_w0.b[0] = 0x0b;
}

// FUNCTION: SpinTires.exe 0x0099ea40 ?Set30@CdRecord@exe_as@@QAEXHMM@Z size=30
// RELOC: 0x12 DIR32 _g_AS_Double_BF4BF0
void CdRecord::Set30(int unused, float a, float b) {
    (void)unused;
    m_wC.f = a;
    m_wD.f = b;
    m_w0.f = (float)(m_w0.f + g_AS_Double_BF4BF0);
    m_w0.b[0] = 7;
}

// FUNCTION: SpinTires.exe 0x0099ea60 ?Next@CdRecord@exe_as@@QAEPAMH@Z size=19
// RELOC: 0x7 DIR32 _g_AS_Double_BF4BF0
float* CdRecord::Next(int unused) {
    (void)unused;
    m_w0.f = (float)(m_w0.f + g_AS_Double_BF4BF0);
    m_w0.b[0] = 0x0f;
    return &m_w8.f;
}

// FUNCTION: SpinTires.exe 0x0099ea80 ?Set20@CdRecord@exe_as@@QAEXHMMM@Z size=37
// RELOC: 0x19 DIR32 _g_AS_Double_BF4BF0
void CdRecord::Set20(int unused, float a, float b, float c) {
    (void)unused;
    m_w8.f = a;
    m_w9.f = b;
    m_wA.f = c;
    m_w0.f = (float)(m_w0.f + g_AS_Double_BF4BF0);
    m_w0.b[0] = 0x0d;
}

// FUNCTION: SpinTires.exe 0x0099eab0 ?TouchB@CdRecord@exe_as@@QAEXXZ size=14
// RELOC: 0x4 DIR32 _g_AS_Double_BF4BF0
void CdRecord::TouchB() {
    m_w0.f = (float)(m_w0.f + g_AS_Double_BF4BF0);
    m_w0.b[0] = 0x10;
}

// FUNCTION: SpinTires.exe 0x0099eac0 ?InitB@CdRecord@exe_as@@QAEXPBM0000@Z size=64
void CdRecord::InitB(const float* a, const float* b, const float* c, const float* d, const float* e) {
    float v = *c;
    m_w0.f = v;
    m_w1.f = v;
    m_w2.f = v;
    m_w3.f = v;
    m_wC.f = *a;
    m_wD.f = *b;
    m_wE.f = *d;
    m_wF.f = *e;
}


// FUNCTION: SpinTires.exe 0x00989110 ??0Set3E@exe_as@@QAE@HHI@Z size=31
Set3E::Set3E(int a, int b, u32 c) : m0(a), m1(b), m2(c | 0x80000000) {}

// FUNCTION: SpinTires.exe 0x009883c0 _CopyRec44 size=81
extern "C" void __cdecl CopyRec44(const Rec44* src, Rec44* dst) {
    dst->m14 = src->m14;
    dst->m1c = src->m1c;
    dst->m10 = src->m10;
    dst->m20 = src->m20;
    dst->m24 = src->m24;
    dst->m38 = src->m38;
    dst->m28 = src->m28;
    dst->m2c = src->m2c;
    dst->m30 = src->m30;
    dst->m3c = src->m3c;
    dst->m34 = src->m34;
    dst->m40 = src->m40;
}

// FUNCTION: SpinTires.exe 0x00986d40 _FUN_00986d40 size=10
// RELOC: 0x5 DIR32 _g_AS_CCB15C
extern "C" void __cdecl FUN_00986d40(int v) {
    g_AS_CCB15C = v;
}

// FUNCTION: SpinTires.exe 0x0098a560 _FUN_0098a560 size=10
// RELOC: 0x5 DIR32 _g_AS_CCB158
extern "C" void __cdecl FUN_0098a560(int v) {
    g_AS_CCB158 = v;
}

// FUNCTION: SpinTires.exe 0x0098a570 _FUN_0098a570 size=10
// RELOC: 0x5 DIR32 _g_AS_CCB158
extern "C" void __cdecl FUN_0098a570(int v) {
    g_AS_CCB158 = v;
}

// FUNCTION: SpinTires.exe 0x0098a7c0 _FUN_0098a7c0 size=11
// RELOC: 0x2 DIR32 _g_AS_CCB158
// RELOC: 0x6 DIR32 _FUN_0098a600
extern "C" void __cdecl FUN_0098a7c0() {
    g_AS_CCB158 = (int)&FUN_0098a600;
}

// FUNCTION: SpinTires.exe 0x0098cb80 _FUN_0098cb80 size=11
// RELOC: 0x2 DIR32 _g_AS_CCB15C
// RELOC: 0x6 DIR32 _FUN_0098ca90
extern "C" void __cdecl FUN_0098cb80() {
    g_AS_CCB15C = (int)&FUN_0098ca90;
}

// FUNCTION: SpinTires.exe 0x0098efc0 @Advance@8 size=26
// RELOC: 0x9 DIR32 _g_AS_Double_BF4BF0
extern "C" void __fastcall Advance(Rec10** pp, u8 flag) {
    Rec10* r = *pp;
    r->m_w1.b[0] = flag;
    r->m_w0.f = (float)(r->m_w0.f + g_AS_Double_BF4BF0);
    r->m_w0.b[0] = 3;
    *pp = r + 1;
}

// FUNCTION: SpinTires.exe 0x0099e110 _FUN_0099e110 size=16
extern "C" void __cdecl FUN_0099e110(CdRecord* p, float x, float y) {
    p->m_w3.f = x * y;
}

// FUNCTION: SpinTires.exe 0x0099e130 _FUN_0099e130 size=16
extern "C" void __cdecl FUN_0099e130(CdRecord* p, float x, float y) {
    p->m_w7.f = x * y;
}

// FUNCTION: SpinTires.exe 0x0098a820 _FUN_0098a820@8 size=51
extern "C" int __stdcall FUN_0098a820(const CdRecord* a, const CdRecord* b) {
    bool less = a->m_w7.f < b->m_w7.f;
    return less ? 1 : 0;
}

// FUNCTION: SpinTires.exe 0x0098c540 _fill20 size=59
extern "C" void fill20(Elem20* dst, int count, const Elem20* value) {
    if (count > 0) {
        Elem20* p = dst;
        do {
            if (p != 0) {
                *p = *value;
            }
            ++p;
        } while (--count);
    }
}

// FUNCTION: SpinTires.exe 0x0098a410 _fill50 size=48
extern "C" void fill50(Elem80* dst, int count, const Elem80* value) {
    if (count > 0) {
        Elem80* p = dst;
        int n = count;
        do {
            if (p != 0) {
                *p = *value;
            }
            ++p;
        } while (--n);
    }
}

// FUNCTION: SpinTires.exe 0x00989390 _absA size=15
extern "C" float __cdecl absA(float x) {
    return (float)fabs(x);
}

// FUNCTION: SpinTires.exe 0x0098aab0 _absB size=15
extern "C" float __cdecl absB(float x) {
    return (float)fabs(x);
}

// FUNCTION: SpinTires.exe 0x0098da90 _absC size=15
extern "C" float __cdecl absC(float x) {
    return (float)fabs(x);
}

// FUNCTION: SpinTires.exe 0x0099fce0 _absD size=15
extern "C" float __cdecl absD(float x) {
    return (float)fabs(x);
}


// FUNCTION: SpinTires.exe 0x00986f30 ??0hkpFixedBufferRayHitCollector@exe_as@@QAE@HH@Z size=41
// RELOC: 0x1c DIR32 ??_7hkpFixedBufferRayHitCollector@exe_as@@6B@
hkpFixedBufferRayHitCollector::hkpFixedBufferRayHitCollector(int a, int b) {
    m_4 = 1.0f;
    m_8 = a;
    m_c = a;
    m_10 = b;
    m_14 = 0;
    m_18 = 0;
}


// FUNCTION: SpinTires.exe 0x00986db0 ?Set2@IntAt0@exe_as@@QAEXH@Z size=9
void IntAt0::Set2(int value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x00986dd0 ?Set3@IntAt0@exe_as@@QAEXH@Z size=9
void IntAt0::Set3(int value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x00988420 ??0Set3F@exe_as@@QAE@HHI@Z size=31
Set3F::Set3F(int a, int b, u32 c) : m0(a), m1(b), m2(c | 0x80000000) {}

// FUNCTION: SpinTires.exe 0x0099e1b0 ?IsNot2@ByteValue@exe_as@@QBEPA_NPA_NE@Z size=18
bool* ByteValue::IsNot2(bool* out, u8 value) const {
    *out = m_value != value;
    return out;
}



// FUNCTION: SpinTires.exe 0x00985200 ?Init@VtblPair@exe_as@@QAEXXZ size=14
// RELOC: 0x3 DIR32 _g_AS_vtbl_c04fa4
// RELOC: 0x9 DIR32 _g_AS_vtbl_bfdb90
void VtblPair::Init() {
    m_vtable4 = g_AS_vtbl_c04fa4;
    m_vtable0 = g_AS_vtbl_bfdb90;
}

// FUNCTION: SpinTires.exe 0x00985910 ??0Set3A@exe_as@@QAE@HHI@Z size=31
Set3A::Set3A(int a, int b, u32 c) : m0(a), m1(b), m2(c | 0x80000000) {}

// FUNCTION: SpinTires.exe 0x00985980 ??0Set3B@exe_as@@QAE@HHI@Z size=31
Set3B::Set3B(int a, int b, u32 c) : m0(a), m1(b), m2(c | 0x80000000) {}

// FUNCTION: SpinTires.exe 0x009859a0 ?fill4@exe_as@@YAXPAHHPBH@Z size=35
void fill4(int* dst, int count, const int* value) {
    if (count > 0) {
        int* p = dst;
        do {
            if (p != 0) {
                *p = *value;
            }
            ++p;
        } while (--count);
    }
}

// FUNCTION: SpinTires.exe 0x00986d10 ?Init@VtblPair3@exe_as@@QAEXXZ size=14
// RELOC: 0x3 DIR32 _g_AS_vtbl_c04fa4
// RELOC: 0x9 DIR32 _g_AS_vtbl_bfdb90
void VtblPair3::Init() {
    m_vtable4 = g_AS_vtbl_c04fa4;
    m_vtable0 = g_AS_vtbl_bfdb90;
}

} // namespace exe_as

// FUNCTION: SpinTires.exe 0x00982a70 _FUN_00982a70 size=11
extern "C" int __cdecl FUN_00982a70(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00982aa0 _FUN_00982aa0 size=11
extern "C" int __cdecl FUN_00982aa0(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00985960 _FUN_00985960 size=11
extern "C" int __cdecl FUN_00985960(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00986aa0 _FUN_00986aa0 size=11
extern "C" int __cdecl FUN_00986aa0(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00986ab0 _FUN_00986ab0 size=11
extern "C" int __cdecl FUN_00986ab0(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00986ac0 _FUN_00986ac0 size=11
extern "C" int __cdecl FUN_00986ac0(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00986ad0 _FUN_00986ad0 size=11
extern "C" int __cdecl FUN_00986ad0(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00986ae0 _FUN_00986ae0 size=11
extern "C" int __cdecl FUN_00986ae0(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x009882c0 _FUN_009882c0 size=11
extern "C" int __cdecl FUN_009882c0(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x009882d0 _FUN_009882d0 size=11
extern "C" int __cdecl FUN_009882d0(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x0098a390 _FUN_0098a390 size=11
extern "C" int __cdecl FUN_0098a390(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x0098c3a0 _FUN_0098c3a0 size=11
extern "C" int __cdecl FUN_0098c3a0(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x0098ca80 _FUN_0098ca80 size=11
extern "C" int __cdecl FUN_0098ca80(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x0099e210 _FUN_0099e210 size=11
extern "C" int __cdecl FUN_0099e210(int a, int b) {
    return a + b;
}

// ---------------------------------------------------------------------------
// Blocked / near-miss functions in 0x00980000..0x0099ffff (NOT annotated).
// Every entry is a clean-ABI leaf from tools/find_abi_leaves.py that could not
// be brought to 100% with standard-ABI single-TU MSVC 9.0 SP1 codegen.
//
// x87 FUCOMI + FCMOV select wall (never emitted by MSVC 9 from C++; see
// PROJECT.md 5.8): 0x00989310, 0x00989330, 0x0098da10, 0x0098da30,
// 0x0099fc80. Shape: `push ecx; flds a; flds b; fucomi st(1),st; fcmovnb/b
// st(1),st; fstps (esp); fstp st(0); flds (esp); pop ecx; ret` - the FCMOV is
// the exact differing instruction (a plain `if (a <= b) b = a; return b;`
// compiles to a branch, not FCMOV).
//
// x87 spill-scheduling wall (large straight-line FP expressions):
//   0x0099e690 (253 B) - target prologue is `push ebp; mov ebp,esp;
//       and esp,0xfffffff0; sub esp,0x30`: the `and esp,-16` proves a
//       16-byte-aligned local (Havok hkVector4). The six `x*x` squares are all
//       spilled to [esp+0x10..0x28] before any multiply; every source
//       permutation tried either kept them on the x87 stack or spilled to
//       different slots. Best attempt 41.8%.
//   0x0099e790 (235 B) - same family, same alignment signature.
//
// Dead-store-eliminated byte inits (ctor stores a byte twice at the same
// offset; MSVC keeps both only when they belong to distinct vptr/bitfield
// semantics, which plain fields cannot express):
//   0x009890a0 (48 B, 44.8%), 0x009890d0 (51 B, 59.7%),
//   0x0098c640 (45 B, 27.0%). Exact differing instruction: the second
//   `movb $0x1,0x2(%eax)` survives but the earlier `movb $0x2,0x2(%eax)` is
//   eliminated.
//
// vptr-ctor scheduling residue (multiple-inheritance vtable stores match, but
// the x87 or xor instruction is scheduled one slot differently):
//   0x00985620 (42 B, 0%), 0x009863b0 (42 B, 0%), 0x00986e60 (45 B, 7.7%):
//       target hoists `flds [const]` above `mov eax,ecx`.
//   0x00983cf0 (24 B, 62.9%): target `movl $vtbl,(%eax)` precedes
//       `xor ecx,ecx`; source order always yields the reverse.
//   0x00985260 (41 B, 67.3%): target loads `mov edx,[esp+8]` before `flds`;
//       every source permutation loads it after.
//
// Other near misses:
//   0x00986d00 (10 B, 50.0%): target `fld1; fstps 0xc(%ecx); movb
//       $0,0x10(%ecx)`; compiler always schedules the byte store first.
//   0x0099e990 (55 B, 15.2%): `faddl` must fall between `mov dx,[esp+0xc]`
//       and `mov [ecx+4],ax`; the scheduler places it one slot away.
//   0x0099fdb0 (46 B, 29.8%): target reuses the incoming argument slot as the
//       float scratch (`fsts 0x4(%esp)`), base allocates `push ecx`.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Coverage batch: small standard-ABI leaves in 0x0098..0x0099 (identity
// unknown; modelled with real ABIs and the verified field offsets).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00982910 _FUN_00982910 size=1
extern "C" void __cdecl FUN_00982910() {}

// FUNCTION: SpinTires.exe 0x0099dea0 _FUN_0099dea0 size=6
extern "C" int __cdecl FUN_0099dea0() { return 100000; }

// FUNCTION: SpinTires.exe 0x0099df50 @FUN_0099df50@4 size=5
extern "C" int __fastcall FUN_0099df50(void* self) { return ((unsigned char*)self)[3]; }

// FUNCTION: SpinTires.exe 0x0099df90 @FUN_0099df90@4 size=5
extern "C" int __fastcall FUN_0099df90(void* self) { return ((unsigned char*)self)[4]; }

// FUNCTION: SpinTires.exe 0x0099e060 @FUN_0099e060@4 size=4
extern "C" void* __fastcall FUN_0099e060(void* self) { return (char*)self + 0x20; }

// FUNCTION: SpinTires.exe 0x0099e080 @FUN_0099e080@4 size=4
extern "C" float __fastcall FUN_0099e080(void* self) { return *(float*)((char*)self + 0xC); }

// ---------------------------------------------------------------------------
// Coverage batch 2: empty bodies, constant getters, field accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x009829a0 _FUN_009829a0 size=1
extern "C" void __cdecl FUN_009829a0() {}
// FUNCTION: SpinTires.exe 0x009829f0 _FUN_009829f0 size=1
extern "C" void __cdecl FUN_009829f0() {}
// FUNCTION: SpinTires.exe 0x00982a40 _FUN_00982a40 size=1
extern "C" void __cdecl FUN_00982a40() {}
// FUNCTION: SpinTires.exe 0x00982b20 _FUN_00982b20 size=1
extern "C" void __cdecl FUN_00982b20() {}
// FUNCTION: SpinTires.exe 0x00985010 _FUN_00985010 size=1
extern "C" void __cdecl FUN_00985010() {}
// FUNCTION: SpinTires.exe 0x00985020 _FUN_00985020 size=1
extern "C" void __cdecl FUN_00985020() {}
// FUNCTION: SpinTires.exe 0x00985930 _FUN_00985930 size=1
extern "C" void __cdecl FUN_00985930() {}
// FUNCTION: SpinTires.exe 0x00985970 _FUN_00985970 size=1
extern "C" void __cdecl FUN_00985970() {}
// FUNCTION: SpinTires.exe 0x009880d0 _FUN_009880d0 size=1
extern "C" void __cdecl FUN_009880d0() {}
// FUNCTION: SpinTires.exe 0x00988340 _FUN_00988340 size=1
extern "C" void __cdecl FUN_00988340() {}
// FUNCTION: SpinTires.exe 0x0098a380 _FUN_0098a380 size=1
extern "C" void __cdecl FUN_0098a380() {}
// FUNCTION: SpinTires.exe 0x0098c1f0 _FUN_0098c1f0 size=1
extern "C" void __cdecl FUN_0098c1f0() {}
// FUNCTION: SpinTires.exe 0x0098c2b0 _FUN_0098c2b0 size=1
extern "C" void __cdecl FUN_0098c2b0() {}
// FUNCTION: SpinTires.exe 0x0098c320 _FUN_0098c320 size=1
extern "C" void __cdecl FUN_0098c320() {}
// FUNCTION: SpinTires.exe 0x0098c330 _FUN_0098c330 size=1
extern "C" void __cdecl FUN_0098c330() {}
// FUNCTION: SpinTires.exe 0x0098c3b0 _FUN_0098c3b0 size=1
extern "C" void __cdecl FUN_0098c3b0() {}
// FUNCTION: SpinTires.exe 0x0098cbe0 _FUN_0098cbe0 size=1
extern "C" void __cdecl FUN_0098cbe0() {}
// FUNCTION: SpinTires.exe 0x0098cbf0 _FUN_0098cbf0 size=1
extern "C" void __cdecl FUN_0098cbf0() {}
// FUNCTION: SpinTires.exe 0x0099e0f0 _FUN_0099e0f0 size=1
extern "C" void __cdecl FUN_0099e0f0() {}
// FUNCTION: SpinTires.exe 0x0099e100 _FUN_0099e100 size=1
extern "C" void __cdecl FUN_0099e100() {}

// FUNCTION: SpinTires.exe 0x00985030 _FUN_00985030@4 size=3
extern "C" void __stdcall FUN_00985030(int) {}
// FUNCTION: SpinTires.exe 0x00985040 _FUN_00985040@4 size=3
extern "C" void __stdcall FUN_00985040(int) {}

// FUNCTION: SpinTires.exe 0x0099de90 _FUN_0099de90 size=3
extern "C" int __cdecl FUN_0099de90() { return 0; }
// FUNCTION: SpinTires.exe 0x0099deb0 _FUN_0099deb0 size=6
extern "C" int __cdecl FUN_0099deb0() { return 3; }
// FUNCTION: SpinTires.exe 0x0099ded0 _FUN_0099ded0 size=6
extern "C" int __cdecl FUN_0099ded0() { return 1; }
// FUNCTION: SpinTires.exe 0x0099dee0 _FUN_0099dee0 size=3
extern "C" int __cdecl FUN_0099dee0() { return 0; }
// FUNCTION: SpinTires.exe 0x0099def0 _FUN_0099def0 size=3
extern "C" int __cdecl FUN_0099def0() { return 0; }
// FUNCTION: SpinTires.exe 0x0099df00 _FUN_0099df00 size=3
extern "C" int __cdecl FUN_0099df00() { return 0; }
// FUNCTION: SpinTires.exe 0x0099df10 _FUN_0099df10 size=6
extern "C" int __cdecl FUN_0099df10() { return 1; }
// FUNCTION: SpinTires.exe 0x0099df20 _FUN_0099df20 size=6
extern "C" int __cdecl FUN_0099df20() { return 1; }
// FUNCTION: SpinTires.exe 0x0099df30 _FUN_0099df30 size=6
extern "C" int __cdecl FUN_0099df30() { return 1; }
// FUNCTION: SpinTires.exe 0x0099df40 _FUN_0099df40 size=6
extern "C" int __cdecl FUN_0099df40() { return 2; }
// FUNCTION: SpinTires.exe 0x0099df60 _FUN_0099df60 size=6
extern "C" int __cdecl FUN_0099df60() { return 1; }
// FUNCTION: SpinTires.exe 0x0099df70 _FUN_0099df70 size=6
extern "C" int __cdecl FUN_0099df70() { return 1; }
// FUNCTION: SpinTires.exe 0x0099df80 _FUN_0099df80 size=6
extern "C" int __cdecl FUN_0099df80() { return 1; }
// FUNCTION: SpinTires.exe 0x0099dfa0 _FUN_0099dfa0 size=6
extern "C" int __cdecl FUN_0099dfa0() { return 1; }
// FUNCTION: SpinTires.exe 0x0099dfb0 _FUN_0099dfb0 size=6
extern "C" int __cdecl FUN_0099dfb0() { return 3; }
// FUNCTION: SpinTires.exe 0x0099dfc0 _FUN_0099dfc0 size=6
extern "C" int __cdecl FUN_0099dfc0() { return 1; }
// FUNCTION: SpinTires.exe 0x0099dfd0 _FUN_0099dfd0 size=6
extern "C" int __cdecl FUN_0099dfd0() { return 1; }
// FUNCTION: SpinTires.exe 0x0099dfe0 _FUN_0099dfe0 size=6
extern "C" int __cdecl FUN_0099dfe0() { return 1; }
// FUNCTION: SpinTires.exe 0x0099dff0 _FUN_0099dff0 size=6
extern "C" int __cdecl FUN_0099dff0() { return 1; }
// FUNCTION: SpinTires.exe 0x0099e000 _FUN_0099e000 size=6
extern "C" int __cdecl FUN_0099e000() { return 1; }
// FUNCTION: SpinTires.exe 0x0099e010 _FUN_0099e010 size=3
extern "C" int __cdecl FUN_0099e010() { return 0; }
// FUNCTION: SpinTires.exe 0x0099e020 _FUN_0099e020 size=3
extern "C" int __cdecl FUN_0099e020() { return 0; }
// FUNCTION: SpinTires.exe 0x0099e030 _FUN_0099e030 size=3
extern "C" int __cdecl FUN_0099e030() { return 0; }
// FUNCTION: SpinTires.exe 0x0099e040 _FUN_0099e040 size=3
extern "C" int __cdecl FUN_0099e040() { return 0; }
// FUNCTION: SpinTires.exe 0x0099e050 _FUN_0099e050 size=3
extern "C" int __cdecl FUN_0099e050() { return 0; }
// FUNCTION: SpinTires.exe 0x0099e070 _FUN_0099e070 size=3
extern "C" int __cdecl FUN_0099e070() { return 0; }

// ---------------------------------------------------------------------------
// Coverage batch 3: field accessors (self-relative) and second-argument
// returns. __fastcall(self) models the __thiscall receiver in ecx.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x009829c0 @FUN_009829c0@4 size=4
extern "C" int __fastcall FUN_009829c0(void* self) { return ((int*)self)[1]; }
// FUNCTION: SpinTires.exe 0x00982a10 @FUN_00982a10@4 size=4
extern "C" int __fastcall FUN_00982a10(void* self) { return ((int*)self)[1]; }
// FUNCTION: SpinTires.exe 0x00982bd0 @FUN_00982bd0@4 size=3
extern "C" void* __fastcall FUN_00982bd0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x009851f0 _FUN_009851f0 size=5
extern "C" int __cdecl FUN_009851f0(int a, int b) { return b; }
// FUNCTION: SpinTires.exe 0x00985210 @FUN_00985210@4 size=3
extern "C" int __fastcall FUN_00985210(void* self) { return ((int*)self)[0]; }
// FUNCTION: SpinTires.exe 0x00985220 @FUN_00985220@4 size=3
extern "C" void* __fastcall FUN_00985220(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x009852f0 @FUN_009852f0@4 size=7
extern "C" float __fastcall FUN_009852f0(void* self) {
    return *reinterpret_cast<float*>(*reinterpret_cast<char**>((char*)self + 8) + 4);
}
// FUNCTION: SpinTires.exe 0x00986440 @FUN_00986440@4 size=7
extern "C" float __fastcall FUN_00986440(void* self) {
    return *reinterpret_cast<float*>(*reinterpret_cast<char**>((char*)self + 8) + 4);
}
// FUNCTION: SpinTires.exe 0x009856d0 @FUN_009856d0@4 size=4
extern "C" int __fastcall FUN_009856d0(void* self) { return ((int*)self)[4]; }
// FUNCTION: SpinTires.exe 0x00986d20 _FUN_00986d20 size=5
extern "C" int __cdecl FUN_00986d20(int a, int b) { return b; }
// FUNCTION: SpinTires.exe 0x00986da0 @FUN_00986da0@4 size=3
extern "C" void* __fastcall FUN_00986da0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00986dc0 @FUN_00986dc0@4 size=3
extern "C" void* __fastcall FUN_00986dc0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00986ea0 @FUN_00986ea0@4 size=4
extern "C" float __fastcall FUN_00986ea0(void* self) { return ((float*)self)[2]; }
// FUNCTION: SpinTires.exe 0x00988090 _FUN_00988090 size=5
extern "C" int __cdecl FUN_00988090(int a, int b) { return b; }
// FUNCTION: SpinTires.exe 0x009891b0 _FUN_009891b0 size=5
extern "C" int __cdecl FUN_009891b0(int a, int b) { return b; }
// FUNCTION: SpinTires.exe 0x0098a800 @FUN_0098a800@4 size=3
extern "C" int __fastcall FUN_0098a800(void* self) { return ((int*)self)[0]; }
// FUNCTION: SpinTires.exe 0x0098a810 @FUN_0098a810@4 size=3
extern "C" int __fastcall FUN_0098a810(void* self) { return ((int*)self)[0]; }
// FUNCTION: SpinTires.exe 0x0098c170 @FUN_0098c170@4 size=4
extern "C" int __fastcall FUN_0098c170(void* self) { return ((int*)self)[4]; }
// FUNCTION: SpinTires.exe 0x0098c1b0 @FUN_0098c1b0@4 size=3
extern "C" int __fastcall FUN_0098c1b0(void* self) { return ((int*)self)[0]; }
// FUNCTION: SpinTires.exe 0x0098c1c0 @FUN_0098c1c0@4 size=3
extern "C" int __fastcall FUN_0098c1c0(void* self) { return ((int*)self)[0]; }
// FUNCTION: SpinTires.exe 0x0098c220 @FUN_0098c220@4 size=4
extern "C" int __fastcall FUN_0098c220(void* self) { return ((int*)self)[1]; }
// FUNCTION: SpinTires.exe 0x0098ca50 @FUN_0098ca50@4 size=3
extern "C" int __fastcall FUN_0098ca50(void* self) { return ((int*)self)[0]; }
// FUNCTION: SpinTires.exe 0x0098ca60 @FUN_0098ca60@4 size=3
extern "C" int __fastcall FUN_0098ca60(void* self) { return ((int*)self)[0]; }
// FUNCTION: SpinTires.exe 0x0098ca70 @FUN_0098ca70@4 size=3
extern "C" int __fastcall FUN_0098ca70(void* self) { return ((int*)self)[0]; }
// FUNCTION: SpinTires.exe 0x0099e1d0 @FUN_0099e1d0@4 size=4
extern "C" unsigned int __fastcall FUN_0099e1d0(unsigned char* self) { return self[0]; }
// FUNCTION: SpinTires.exe 0x0099e1e0 @FUN_0099e1e0@4 size=3
extern "C" int __fastcall FUN_0099e1e0(void* self) { return ((int*)self)[0]; }
// FUNCTION: SpinTires.exe 0x0099e1f0 @FUN_0099e1f0@4 size=3
extern "C" int __fastcall FUN_0099e1f0(void* self) { return ((int*)self)[0]; }
// FUNCTION: SpinTires.exe 0x0099e200 @FUN_0099e200@4 size=3
extern "C" int __fastcall FUN_0099e200(void* self) { return ((int*)self)[0]; }
// FUNCTION: SpinTires.exe 0x0099fc60 @FUN_0099fc60@4 size=3
extern "C" void* __fastcall FUN_0099fc60(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x0099fc70 @FUN_0099fc70@4 size=3
extern "C" void* __fastcall FUN_0099fc70(void* self) { return self; }

// ---------------------------------------------------------------------------
// Coverage batch 4: x87 CRT math wrappers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00985d60 _FUN_00985d60 size=18
extern "C" float __cdecl FUN_00985d60(float x) { return (float)sqrt(x); }
// FUNCTION: SpinTires.exe 0x00986560 _FUN_00986560 size=18
extern "C" float __cdecl FUN_00986560(float x) { return (float)sqrt(x); }
// FUNCTION: SpinTires.exe 0x00989350 _FUN_00989350 size=18
extern "C" float __cdecl FUN_00989350(float x) { return (float)sqrt(x); }
// FUNCTION: SpinTires.exe 0x0098aa70 _FUN_0098aa70 size=18
extern "C" float __cdecl FUN_0098aa70(float x) { return (float)sqrt(x); }
// FUNCTION: SpinTires.exe 0x0099fca0 _FUN_0099fca0 size=18
extern "C" float __cdecl FUN_0099fca0(float x) { return (float)sqrt(x); }

// FUNCTION: SpinTires.exe 0x0098aac0 _FUN_0098aac0 size=22
extern "C" float __cdecl FUN_0098aac0(float x, float y) { return (float)pow(x, y); }
// FUNCTION: SpinTires.exe 0x0098aae0 _FUN_0098aae0 size=18
extern "C" float __cdecl FUN_0098aae0(float x) { return (float)cos(x); }

// ---------------------------------------------------------------------------
// Coverage batch 5: guarded field predicates.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x009852d0 ?IsPositiveA@HolderAt8@exe_as@@QBEPA_NPA_N@Z size=19
bool* exe_as::HolderAt8::IsPositiveA(bool* out) const {
    *out = m_node->m_value > 0;
    return out;
}

// FUNCTION: SpinTires.exe 0x00986420 ?IsPositiveB@HolderAt8@exe_as@@QBEPA_NPA_N@Z size=19
bool* exe_as::HolderAt8::IsPositiveB(bool* out) const {
    *out = m_node->m_value > 0;
    return out;
}

// ---------------------------------------------------------------------------
// Coverage batch 6: reciprocal-square-root and square-root CRT wrappers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0098da50 _FUN_0098da50 size=18
extern "C" float __cdecl FUN_0098da50(float x) { return (float)sqrt(x); }

// FUNCTION: SpinTires.exe 0x00989370 _FUN_00989370 size=30
extern "C" float __cdecl FUN_00989370(float x) { return 1.0f / (float)sqrt(x); }
// FUNCTION: SpinTires.exe 0x0098aa90 _FUN_0098aa90 size=30
extern "C" float __cdecl FUN_0098aa90(float x) { return 1.0f / (float)sqrt(x); }
// FUNCTION: SpinTires.exe 0x0098da70 _FUN_0098da70 size=30
extern "C" float __cdecl FUN_0098da70(float x) { return 1.0f / (float)sqrt(x); }
// FUNCTION: SpinTires.exe 0x0099fcc0 _FUN_0099fcc0 size=30
extern "C" float __cdecl FUN_0099fcc0(float x) { return 1.0f / (float)sqrt(x); }

// ---------------------------------------------------------------------------
// Coverage batch 7: vptr installers, float/int init, byte accessor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x009852b0 ?Init@VtblStoreA@exe_as@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AS_vtbl_bf65d4
void exe_as::VtblStoreA::Init() {
    m_vtable = g_AS_vtbl_bf65d4;
}

// FUNCTION: SpinTires.exe 0x00986d30 ?Init@VtblStoreB@exe_as@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AS_vtbl_bf634c
void exe_as::VtblStoreB::Init() {
    m_vtable = g_AS_vtbl_bf634c;
}

// FUNCTION: SpinTires.exe 0x0098cbd0 ?Init@VtblStoreC@exe_as@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AS_vtbl_c1f674
void exe_as::VtblStoreC::Init() {
    m_vtable = g_AS_vtbl_c1f674;
}

// FUNCTION: SpinTires.exe 0x00985240 ?Init@FloatIntInit@exe_as@@QAEXXZ size=17
// RELOC: 0x2 DIR32 _g_AS_Float_C56DC8
void exe_as::FloatIntInit::Init() {
    m_f = g_AS_Float_C56DC8;
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x00986e90 ?Get@ByteAtC@exe_as@@QBEPAEPAE@Z size=12
u8* exe_as::ByteAtC::Get(u8* out) const {
    *out = m_c;
    return out;
}

// ---------------------------------------------------------------------------
// Coverage batch 8: hkArray<T>::clearAndDeallocate family. The target frees
// through the global allocator's vtable slot +0x10 when the capacity word has
// no flag bit, then resets the header. Distinct element types give each
// instantiation its own symbol.
// ---------------------------------------------------------------------------
namespace exe_as {

extern "C" void* g_AS_Allocator;   // 0x00c9d034, holds the allocator vtable pointer

template<class T>
struct HkArrayFree {
    T* m_data;              // +0x00
    int m_size;             // +0x04
    int m_capacityAndFlags; // +0x08
    void ClearAndDeallocate() {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (!(cap & 0x80000000)) {
            typedef void (__thiscall* FreeFn)(void*, void*, int);
            FreeFn fn = ((FreeFn*)(*(void***)&g_AS_Allocator))[4];
            fn((void*)&g_AS_Allocator, m_data, (cap & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct E4B { int m0; };
struct E4C { int m0; };
struct E4D { int m0; };
struct E4E { int m0; };
struct E4F { int m0; };
struct E12B { int m0; int m1; int m2; };
struct E20B { int m0[5]; };
struct E80B { int m0[20]; };

template struct HkArrayFree<Elem80>;
template struct HkArrayFree<E80B>;
template struct HkArrayFree<Elem12>;
template struct HkArrayFree<E12B>;
template struct HkArrayFree<int>;
template struct HkArrayFree<E4B>;
template struct HkArrayFree<E4C>;
template struct HkArrayFree<E4D>;
template struct HkArrayFree<E4E>;
template struct HkArrayFree<E4F>;
template struct HkArrayFree<Elem20>;
template struct HkArrayFree<E20B>;

template<class T>
struct HkArrayFreeB {
    T* m_data;              // +0x00
    int m_size;             // +0x04
    int m_capacityAndFlags; // +0x08
    void ClearAndDeallocate(void* alloc) {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (!(cap & 0x80000000)) {
            typedef void (__thiscall* FreeFn)(void*, void*, int);
            FreeFn fn = ((FreeFn*)(*(void***)alloc))[4];
            fn(alloc, m_data, (cap & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct EB80 { int m0[20]; };
struct EB12 { int m0[3]; };
struct EB4 { int m0; };
struct EB4b { int m0; };
struct EB20 { int m0[5]; };

template struct HkArrayFreeB<EB80>;
template struct HkArrayFreeB<EB12>;
template struct HkArrayFreeB<EB4>;
template struct HkArrayFreeB<EB4b>;
template struct HkArrayFreeB<EB20>;

} // namespace exe_as

// ---------------------------------------------------------------------------
// hkArray<T>::clearAndDeallocate instantiations (one per stride).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00983750 ?ClearAndDeallocate@?$HkArrayFree@UElem80@exe_as@@@exe_as@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_AS_Allocator
// RELOC: 0x2a DIR32 _g_AS_Allocator
// FUNCTION: SpinTires.exe 0x00982f90 ?ClearAndDeallocate@?$HkArrayFree@UE80B@exe_as@@@exe_as@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_AS_Allocator
// RELOC: 0x2a DIR32 _g_AS_Allocator
// FUNCTION: SpinTires.exe 0x00983790 ?ClearAndDeallocate@?$HkArrayFree@UElem12@exe_as@@@exe_as@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_AS_Allocator
// RELOC: 0x2b DIR32 _g_AS_Allocator
// FUNCTION: SpinTires.exe 0x00983930 ?ClearAndDeallocate@?$HkArrayFree@UE12B@exe_as@@@exe_as@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_AS_Allocator
// RELOC: 0x2b DIR32 _g_AS_Allocator
// FUNCTION: SpinTires.exe 0x00985aa0 ?ClearAndDeallocate@?$HkArrayFree@H@exe_as@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AS_Allocator
// RELOC: 0x28 DIR32 _g_AS_Allocator
// FUNCTION: SpinTires.exe 0x00985ae0 ?ClearAndDeallocate@?$HkArrayFree@UE4B@exe_as@@@exe_as@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AS_Allocator
// RELOC: 0x28 DIR32 _g_AS_Allocator
// FUNCTION: SpinTires.exe 0x00989130 ?ClearAndDeallocate@?$HkArrayFree@UE4C@exe_as@@@exe_as@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AS_Allocator
// RELOC: 0x28 DIR32 _g_AS_Allocator
// FUNCTION: SpinTires.exe 0x00989170 ?ClearAndDeallocate@?$HkArrayFree@UE4D@exe_as@@@exe_as@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AS_Allocator
// RELOC: 0x28 DIR32 _g_AS_Allocator
// FUNCTION: SpinTires.exe 0x0098c8c0 ?ClearAndDeallocate@?$HkArrayFree@UE4E@exe_as@@@exe_as@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AS_Allocator
// RELOC: 0x28 DIR32 _g_AS_Allocator
// FUNCTION: SpinTires.exe 0x0098ca10 ?ClearAndDeallocate@?$HkArrayFree@UE4F@exe_as@@@exe_as@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AS_Allocator
// RELOC: 0x28 DIR32 _g_AS_Allocator
// FUNCTION: SpinTires.exe 0x0098c800 ?ClearAndDeallocate@?$HkArrayFree@UElem20@exe_as@@@exe_as@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_AS_Allocator
// RELOC: 0x2b DIR32 _g_AS_Allocator
// FUNCTION: SpinTires.exe 0x0098c880 ?ClearAndDeallocate@?$HkArrayFree@UE20B@exe_as@@@exe_as@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_AS_Allocator
// RELOC: 0x2b DIR32 _g_AS_Allocator

// ---------------------------------------------------------------------------
// hkArray<T>::clearAndDeallocate with an explicit allocator argument.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00982cf0 ?ClearAndDeallocate@?$HkArrayFreeB@UEB80@exe_as@@@exe_as@@QAEXPAX@Z size=60
// FUNCTION: SpinTires.exe 0x00982fd0 ?ClearAndDeallocate@?$HkArrayFreeB@UEB12@exe_as@@@exe_as@@QAEXPAX@Z size=61
// FUNCTION: SpinTires.exe 0x00985a20 ?ClearAndDeallocate@?$HkArrayFreeB@UEB4@exe_as@@@exe_as@@QAEXPAX@Z size=58
// FUNCTION: SpinTires.exe 0x0098c500 ?ClearAndDeallocate@?$HkArrayFreeB@UEB20@exe_as@@@exe_as@@QAEXPAX@Z size=61
// FUNCTION: SpinTires.exe 0x0098c840 ?ClearAndDeallocate@?$HkArrayFreeB@UEB4b@exe_as@@@exe_as@@QAEXPAX@Z size=58

// ---------------------------------------------------------------------------
// TLS allocator release wrappers (0x00982b70, 0x009855c0, 0x00986f80).
// The TLS slot holds a heap header whose +0x2c pointer is an allocator with
// `Release(void*, u32)` at vtable slot 2 (+0x08); null input is ignored.
// ---------------------------------------------------------------------------

extern "C" unsigned long _g_AS_TlsIndex; // SpinTires.exe 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

namespace exe_as {

struct AsAllocVtbl {
    u8 m_pad00[0x08];
    void (__thiscall* m_release)(void*, void*, u32); // +0x08
};
DECOMP_OFFSET_ASSERT(AsAllocVtbl, m_release, 0x08);
struct AsAllocObj {
    AsAllocVtbl* m_vtable; // +0x00
};
struct AsHeapHeader {
    u8 m_pad00[0x2c];
    AsAllocObj* m_alloc; // +0x2c
};
DECOMP_OFFSET_ASSERT(AsHeapHeader, m_alloc, 0x2c);

inline void TlsReleaseAs(void* p, u32 size) {
    if (p) {
        AsHeapHeader* heap = (AsHeapHeader*)TlsGetValue(_g_AS_TlsIndex);
        AsAllocObj* alloc = heap->m_alloc;
        alloc->m_vtable->m_release(alloc, p, size);
    }
}

} // namespace exe_as

// FUNCTION: SpinTires.exe 0x00982b70 _FUN_00982b70 size=36
// RELOC: 0xa DIR32 __g_AS_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00982b70(void* p) { exe_as::TlsReleaseAs(p, 4); }

// FUNCTION: SpinTires.exe 0x009855c0 _FUN_009855c0 size=36
// RELOC: 0xa DIR32 __g_AS_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_009855c0(void* p) { exe_as::TlsReleaseAs(p, 0x14); }

// FUNCTION: SpinTires.exe 0x00986f80 _FUN_00986f80 size=36
// RELOC: 0xa DIR32 __g_AS_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00986f80(void* p) { exe_as::TlsReleaseAs(p, 0x1c); }

// FUNCTION: SpinTires.exe 0x00986ec0 _FUN_00986ec0 size=39
// RELOC: 0xa DIR32 __g_AS_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00986ec0(void* p) { exe_as::TlsReleaseAs(p, 0x80); }

// FUNCTION: SpinTires.exe 0x00985660 _FUN_00985660 size=39
// RELOC: 0xa DIR32 __g_AS_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00985660(void* p) { exe_as::TlsReleaseAs(p, 0x90); }

// FUNCTION: SpinTires.exe 0x009863f0 _FUN_009863f0 size=39
// RELOC: 0xa DIR32 __g_AS_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_009863f0(void* p) { exe_as::TlsReleaseAs(p, 0x90); }

// FUNCTION: SpinTires.exe 0x0098d9a0 _FUN_0098d9a0 size=39
// RELOC: 0xa DIR32 __g_AS_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0098d9a0(void* p) { exe_as::TlsReleaseAs(p, 0x90); }

// ---------------------------------------------------------------------------
// Conditional vptr-installing constructors (0x00982ba0, 0x009855f0,
// 0x00986fb0, 0x0098d9d0): install the vtable and, when the bool arg is set,
// release the just-constructed object through the TLS allocator.
// ---------------------------------------------------------------------------

namespace exe_as {

#define AS_COND_CTOR(NAME)             \
    struct NAME {                      \
        void* m_vtable;                \
        NAME* Init(u8 flags);          \
    };

AS_COND_CTOR(CondCtor82ba0)
AS_COND_CTOR(CondCtor855f0)
AS_COND_CTOR(CondCtor86fb0)
AS_COND_CTOR(CondCtor98d9d0)

#undef AS_COND_CTOR

} // namespace exe_as

// FUNCTION: SpinTires.exe 0x00982ba0 ?Init@CondCtor82ba0@exe_as@@QAEPAU12@E@Z size=47
// RELOC: 0x11 DIR32 __g_AS_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
exe_as::CondCtor82ba0* exe_as::CondCtor82ba0::Init(u8 flags) {
    m_vtable = (void*)0xc1f72c;
    if (flags & 1) TlsReleaseAs(this, 4);
    return this;
}

// FUNCTION: SpinTires.exe 0x009855f0 ?Init@CondCtor855f0@exe_as@@QAEPAU12@E@Z size=47
// RELOC: 0x11 DIR32 __g_AS_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
exe_as::CondCtor855f0* exe_as::CondCtor855f0::Init(u8 flags) {
    m_vtable = (void*)0xbf65d4;
    if (flags & 1) TlsReleaseAs(this, 0x14);
    return this;
}

// FUNCTION: SpinTires.exe 0x00986fb0 ?Init@CondCtor86fb0@exe_as@@QAEPAU12@E@Z size=47
// RELOC: 0x11 DIR32 __g_AS_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
exe_as::CondCtor86fb0* exe_as::CondCtor86fb0::Init(u8 flags) {
    m_vtable = (void*)0xbf634c;
    if (flags & 1) TlsReleaseAs(this, 0x1c);
    return this;
}

// FUNCTION: SpinTires.exe 0x0098d9d0 ?Init@CondCtor98d9d0@exe_as@@QAEPAU12@E@Z size=50
// RELOC: 0x11 DIR32 __g_AS_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
exe_as::CondCtor98d9d0* exe_as::CondCtor98d9d0::Init(u8 flags) {
    m_vtable = (void*)0xc1f674;
    if (flags & 1) TlsReleaseAs(this, 0x90);
    return this;
}

// ---------------------------------------------------------------------------
// Refcount increment pair (0x009868f0, 0x009880a0, 0x009891c0): bump the
// inline counter (if present) and add one reference to the shared resource.
// ---------------------------------------------------------------------------

extern "C" __declspec(dllimport) long __stdcall InterlockedExchangeAdd(long volatile* addend, long value);
extern "C" void __cdecl FUN_005aba70(void* p, int delta);

namespace exe_as {

inline void TouchRefPair(void** res, int** counter) {
    if (*counter) InterlockedExchangeAdd((long volatile*)*counter, 1);
    if (*res) FUN_005aba70(*res, 1);
}

struct RefPair18 {
    u8 m_pad00[0x10];
    void* m_resource; // +0x10
    u8 m_pad14[0x04];
    int* m_counter;   // +0x18
    void Touch();
    void Touch2();
};
DECOMP_OFFSET_ASSERT(RefPair18, m_resource, 0x10);
DECOMP_OFFSET_ASSERT(RefPair18, m_counter, 0x18);

struct RefPair1C {
    u8 m_pad00[0x10];
    void* m_resource; // +0x10
    u8 m_pad14[0x08];
    int* m_counter;   // +0x1c
    void Touch();
};
DECOMP_OFFSET_ASSERT(RefPair1C, m_resource, 0x10);
DECOMP_OFFSET_ASSERT(RefPair1C, m_counter, 0x1c);

} // namespace exe_as

// FUNCTION: SpinTires.exe 0x009868f0 ?Touch@RefPair1C@exe_as@@QAEXXZ size=39
// RELOC: 0xf DIR32 __imp__InterlockedExchangeAdd@8
// RELOC: 0x1e REL32 _FUN_005aba70
void exe_as::RefPair1C::Touch() { TouchRefPair(&m_resource, &m_counter); }

// FUNCTION: SpinTires.exe 0x009880a0 ?Touch@RefPair18@exe_as@@QAEXXZ size=39
// RELOC: 0xf DIR32 __imp__InterlockedExchangeAdd@8
// RELOC: 0x1e REL32 _FUN_005aba70
void exe_as::RefPair18::Touch() { TouchRefPair(&m_resource, &m_counter); }

// FUNCTION: SpinTires.exe 0x009891c0 ?Touch2@RefPair18@exe_as@@QAEXXZ size=39
// RELOC: 0xf DIR32 __imp__InterlockedExchangeAdd@8
// RELOC: 0x1e REL32 _FUN_005aba70
void exe_as::RefPair18::Touch2() { TouchRefPair(&m_resource, &m_counter); }

// ---------------------------------------------------------------------------
// TLS bump-arena reservation helpers (0x00982c30, 0x0098c470, 0x00982c70,
// 0x0098c4b0).  The TLS slot points at a header with a signed capacity at
// +0x08, a current offset at +0x0c and an unsigned limit at +0x10.
// ---------------------------------------------------------------------------

extern "C" void __stdcall FUN_005a25a0(u32 bytes);
extern "C" void __fastcall FUN_005a27d0(void* ctx, u32 bytes, u32 other);

namespace exe_as {

struct TlsArenaAS {
    u8 m_pad00[0x08];
    s32 m_capacity; // +0x08
    u32 m_offset;   // +0x0c
    u32 m_limit;    // +0x10
};
DECOMP_OFFSET_ASSERT(TlsArenaAS, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(TlsArenaAS, m_offset, 0x0c);
DECOMP_OFFSET_ASSERT(TlsArenaAS, m_limit, 0x10);

template<int Stride>
inline void TlsAdvanceAS(int n) {
    TlsArenaAS* ctx = (TlsArenaAS*)TlsGetValue(_g_AS_TlsIndex);
    u32 bytes = (u32)(n * Stride + 0x7f) & 0xffffff80u;
    u32 next = ctx->m_offset + bytes;
    if ((s32)bytes > ctx->m_capacity || next > ctx->m_limit) {
        FUN_005a25a0(bytes);
        return;
    }
    ctx->m_offset = next;
}

} // namespace exe_as

// Blocked (register/schedule wall, best 67.8% / 66.3% of 60B / 61B):
//   0x00982c30, 0x0098c470 — TLS bump-arena advances of (n*80+0x7f)&~0x7f
//   and (n*20+0x7f)&~0x7f calling __stdcall FUN_005a25a0(u32).  First
//   differing instruction: target `push esi` at +0x05 / `mov ecx, eax` at
//   +0x0d (esi = next, ecx = ctx, edx = bytes) vs base `push eax` at +0x00
//   / `mov ecx, [esp+0x4]` (eax = ctx, ecx = bytes, edx = next).  The target's
//   callee-saved esi coloring plus 60B/61B call frame cannot be reproduced by
//   standard single-TU C++ source.  The recovered source is TlsAdvanceAS<80>
//   and TlsAdvanceAS<20> above.

// ---------------------------------------------------------------------------
// Signed-byte-offset stdcall forwarders (0x00985390, 0x00986540) and TLS
// allocator word writer (0x0098a3a0).
// ---------------------------------------------------------------------------

extern "C" int __stdcall FUN_00985300(u8* p);
extern "C" int __stdcall FUN_00986490(u8* p);

// Blocked (register/schedule wall, 94.8% of 19B each): 0x00985390,
// 0x00986540 — __stdcall 2-arg forwarders to FUN_00985300 / FUN_00986490
// with `p + (s8)p[5]`.  First differing instruction: target
// `mov edx, [esp+0x4]; movsx eax, byte ptr [edx+0x5]` vs base
// `mov eax, [esp+0x8]; movsx ecx, byte ptr [eax+0x5]`.  Single-TU MSVC 9
// always assigns eax to the first loaded pointer and ecx to the sign-extended
// offset; the target's edx/eax coloring is an LTCG backend artifact.

namespace exe_as {
struct AsAllocVtbl1 {
    u8 m_pad00[0x04];
    void* (__thiscall* m_slot1)(void*, u16); // +0x04
};
DECOMP_OFFSET_ASSERT(AsAllocVtbl1, m_slot1, 0x04);
struct AsAllocObj1 {
    AsAllocVtbl1* m_vtable; // +0x00
};
struct AsHeapHeader1 {
    u8 m_pad00[0x2c];
    AsAllocObj1* m_alloc; // +0x2c
};
DECOMP_OFFSET_ASSERT(AsHeapHeader1, m_alloc, 0x2c);
} // namespace exe_as

// FUNCTION: SpinTires.exe 0x0098a3a0 _FUN_0098a3a0 size=34
// RELOC: 0x1 DIR32 __g_AS_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0098a3a0(u16 v) {
    exe_as::AsHeapHeader1* heap = (exe_as::AsHeapHeader1*)TlsGetValue(_g_AS_TlsIndex);
    exe_as::AsAllocObj1* alloc = heap->m_alloc;
    void* obj = alloc->m_vtable->m_slot1(alloc, v);
    *(u16*)((char*)obj + 4) = v;
}

// ---------------------------------------------------------------------------
// Largest unclaimed bodies in this range (documented, not annotated).
// 0x00996460 (31,126 B): register/schedule + unverifiable-layout wall.
//   Prologue `push ebp; mov ebp,esp; and esp,0xfffffff0; mov eax,0x1244;
//   calll 0x8bace0 <__alloca_probe>` — the aligned `__alloca_probe` frame with
//   a 0x1244-byte scratch (first differing instruction vs single-TU C++),
//   followed by `rep movsl` from param_3 into `0x130(%esp)` and ~3,000 lines
//   of unrolled x87 solver arithmetic (00596460.c).  Same wall family as
//   0x009a6ce0 / 0x009b0ba0 / 0x009bbe50 documented in exe_at.cpp.
// ---------------------------------------------------------------------------

// ===========================================================================
// Wave 31 twin harvest (exe_as): exact twins of verified 100% MATCH templates
// in exe_m, exe_y, exe_ao, exe_am, exe_n, exe_a, exe_o and exe_s.
// ===========================================================================
extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
extern "C" void __cdecl FUN_00597460(void*, void*, int);
extern "C" u8 g_W31_AS_c9d034[]; // SpinTires.exe 0x00c9d034
extern "C" void __cdecl FUN_00982e00(void*, int, int, void*);
extern "C" void __cdecl FUN_0098a860(int, int, int, int);

struct W31AS_TailSlot12 {
    void* m_vt;
    void Go(void* p, u32 count);
};
// FUNCTION: SpinTires.exe 0x00982a50 ?Go@W31AS_TailSlot12@@QAEXPAXI@Z size=22
void W31AS_TailSlot12::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = *(void (__thiscall**)(void*, void*, u32))((char*)m_vt + 0x10);
    dealloc(this, p, count * 12);
}

struct W31AS_Obj10 {
    virtual void m_00();
    virtual void m_04();
    virtual void m_08();
    virtual void m_0c();
    virtual void m_10(int a, int b);
};
// FUNCTION: SpinTires.exe 0x00982a80 @W31AS_982a80@16 size=21
extern "C" void __fastcall W31AS_982a80(void* self, int, int a, int b) {
    ((W31AS_Obj10*)self)->m_10(a, b * 80);
}

struct W31AS_Grow12 {
    u8 m_pad[8]; u32 m_cap;
    s32* Reserve(s32* dst, int n);
};
DECOMP_OFFSET_ASSERT(W31AS_Grow12, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x00982ae0 ?Reserve@W31AS_Grow12@@QAEPAHPAHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
s32* W31AS_Grow12::Reserve(s32* dst, int n) {
    u32 cap = m_cap & 0x3fffffff;
    if ((int)cap < n) {
        u32 newCap = cap + cap;
        if (n >= (int)newCap) newCap = n;
        return (s32*)FUN_005973d0(dst, this, newCap, 12);
    }
    return 0;
}

struct W31AS_Triple3 { u32 m_0; u32 m_4; u32 m_8; };
struct W31AS_PushRec3A {
    void* m_data;
    s32 m_count;
    u32 m_cap;
    void Push(void* buf, const W31AS_Triple3* src);
};
DECOMP_OFFSET_ASSERT(W31AS_PushRec3A, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W31AS_PushRec3A, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x00982f40 ?Push@W31AS_PushRec3A@@QAEXPAXPBUW31AS_Triple3@@@Z size=74
// RELOC: 0x19 REL32 _FUN_00597460
void W31AS_PushRec3A::Push(void* buf, const W31AS_Triple3* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460(buf, this, 12);
    }
    W31AS_Triple3* slot = (W31AS_Triple3*)((char*)m_data + m_count * sizeof(W31AS_Triple3));
    if (slot) {
        slot->m_0 = src->m_0; slot->m_4 = src->m_4; slot->m_8 = src->m_8;
    }
    ++m_count;
}

struct W31AS_PushRec3B {
    void* m_data;
    s32 m_count;
    u32 m_cap;
    void Push(const W31AS_Triple3* src);
};
DECOMP_OFFSET_ASSERT(W31AS_PushRec3B, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W31AS_PushRec3B, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x009836b0 ?Push@W31AS_PushRec3B@@QAEXPBUW31AS_Triple3@@@Z size=74
// RELOC: 0x14 DIR32 _g_W31_AS_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
void W31AS_PushRec3B::Push(const W31AS_Triple3* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460((void*)g_W31_AS_c9d034, this, 12);
    }
    W31AS_Triple3* slot = (W31AS_Triple3*)((char*)m_data + m_count * sizeof(W31AS_Triple3));
    if (slot) {
        slot->m_0 = src->m_0; slot->m_4 = src->m_4; slot->m_8 = src->m_8;
    }
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x00983030 _FUN_00983030 size=32
// RELOC: 0x18 REL32 _FUN_00982e00
extern "C" void __cdecl FUN_00983030(void* a, int n, void* c) {
    if (n > 1) FUN_00982e00(a, 0, n - 1, c);
}

struct W31AS_Grow_00983700 { void Grow(void*, u32, u32); };
struct W31AS_WrapA { void Call(u32 a, u32 b); };
// FUNCTION: SpinTires.exe 0x00983800 ?Call@W31AS_WrapA@@QAEXII@Z size=23
// RELOC: 0xb DIR32 _g_W31_AS_c9d034
// RELOC: 0x10 REL32 ?Grow@W31AS_Grow_00983700@@QAEXPAXII@Z
void W31AS_WrapA::Call(u32 a, u32 b) {
    ((W31AS_Grow_00983700*)this)->Grow((void*)g_W31_AS_c9d034, a, b);
}

struct W31AS_DispatchAInner;
struct W31AS_DispatchA {
    W31AS_DispatchAInner* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
};
DECOMP_SIZE_ASSERT(W31AS_DispatchA, 0x0c);
struct W31AS_DispatchAInner {
    void* m_pad[4];
    void (__thiscall* m_fn)(W31AS_DispatchA*, int, int);
};
DECOMP_OFFSET_ASSERT(W31AS_DispatchAInner, m_fn, 0x10);
// FUNCTION: SpinTires.exe 0x00985940 ?Dispatch@W31AS_DispatchA@@QAEXHH@Z size=19
void W31AS_DispatchA::Dispatch(int a, int b) {
    void (__thiscall* fn)(W31AS_DispatchA*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

struct W31AS_DispatchBInner;
struct W31AS_DispatchB {
    W31AS_DispatchBInner* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
};
DECOMP_SIZE_ASSERT(W31AS_DispatchB, 0x0c);
struct W31AS_DispatchBInner {
    void* m_pad[4];
    void (__thiscall* m_fn)(W31AS_DispatchB*, int, int);
};
DECOMP_OFFSET_ASSERT(W31AS_DispatchBInner, m_fn, 0x10);
// FUNCTION: SpinTires.exe 0x0098c350 ?Dispatch@W31AS_DispatchB@@QAEXHH@Z size=19
void W31AS_DispatchB::Dispatch(int a, int b) {
    void (__thiscall* fn)(W31AS_DispatchB*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

template <int Tag> struct W31AS_GrowVec {
    u8 m_pad[8]; u32 m_cap;
    int Grow(void* alloc, int desired);
};
// FUNCTION: SpinTires.exe 0x0098a3d0 ?Grow@?$W31AS_GrowVec@$02@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template <> int W31AS_GrowVec<3>::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0(alloc, this, next, 16);
    }
    return 0;
}

template <int Tag> struct W31AS_ResizeVec {
    void* m_data; s32 m_size; u32 m_cap;
    void ResizeWith(void* alloc, int newSize);
    void Resize(int newSize);
};
DECOMP_OFFSET_ASSERT(W31AS_ResizeVec<0>, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W31AS_ResizeVec<0>, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x0098a440 ?ResizeWith@?$W31AS_ResizeVec@$0BF@@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template <> void W31AS_ResizeVec<21>::ResizeWith(void* alloc, int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0(alloc, this, next, 16);
    }
    m_size = newSize;
}
// FUNCTION: SpinTires.exe 0x0098a4d0 ?Resize@?$W31AS_ResizeVec@$02@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_W31_AS_c9d034
// RELOC: 0x26 REL32 _FUN_005973d0
template <> void W31AS_ResizeVec<3>::Resize(int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0((void*)g_W31_AS_c9d034, this, next, 16);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x0098aa20 _FUN_0098aa20 size=32
// RELOC: 0x18 REL32 _FUN_0098a860
extern "C" void __cdecl FUN_0098aa20(int a, int n, int c) {
    if (n > 1) FUN_0098a860(a, 0, n - 1, c);
}

struct W31AS_ResAlloc {
    virtual void P0() {} virtual void P1() {} virtual void P2() {}
    virtual u32 Reserve(int* bytes) = 0; // vtable +0x0c
};
struct W31AS_ResReq { u32 m_count; };
template<int Tag> struct W31AS_Reserve : W31AS_ResAlloc {
    u32 F(W31AS_ResReq* req);
};
template<int Tag> u32 W31AS_Reserve<Tag>::F(W31AS_ResReq* req) {
    int bytes = req->m_count * 4;
    u32 ret = Reserve(&bytes);
    req->m_count = bytes / 4;
    return ret;
}
// FUNCTION: SpinTires.exe 0x0098c2e0 ?F@?$W31AS_Reserve@$0JIMCOA@@@QAEIPAUW31AS_ResReq@@@Z size=50
template u32 W31AS_Reserve<0x98c2e0>::F(W31AS_ResReq*);

struct W31AS_ScaleVt { void* m_pad[4]; void (__thiscall* m_fn)(void*, int, int); };
struct W31AS_Scale { W31AS_ScaleVt* m_vt; void Forward(int a, int b); };
// FUNCTION: SpinTires.exe 0x0098c380 ?Forward@W31AS_Scale@@QAEXHH@Z size=22
void W31AS_Scale::Forward(int a, int b) { m_vt->m_fn(this, a, b * 20); }

// --- Wave 39: TLS bump-arena shrink twin (shape twin 0x00a0e9e0) ---
namespace w39_as {
struct Block {
    u8 m_pad00[8];
    int m_limit;
    unsigned m_cursor;
    unsigned m_end;
    void ShrinkHook(void* p, int aligned);
};
DECOMP_OFFSET_ASSERT(Block, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(Block, m_cursor, 0x0c);
DECOMP_OFFSET_ASSERT(Block, m_end, 0x10);
void Shrink80(void* p, int n) {
    Block* tb = (Block*)TlsGetValue(_g_AS_TlsIndex);
    int size = (n * 80 + 0x7f) & 0xffffff80;
    int aligned = (size + 0xf) & 0xfffffff0;
    if (size > tb->m_limit || (u8*)p + aligned != (u8*)tb->m_cursor
        || *(unsigned*)((u8*)tb + 0x14) == (unsigned)p) {
        tb->ShrinkHook(p, aligned);
        return;
    }
    tb->m_cursor = (unsigned)p;
}
}
// FUNCTION: SpinTires.exe 0x00982c70 ?Shrink80@w39_as@@YAXPAXH@Z size=72
// RELOC: 0x1 DIR32 _g_AS_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x43 REL32 ?ShrinkHook@Block@w39_as@@QAEXPAXH@Z
void w39_as::Shrink80(void*, int);

// --- Wave 39: 37 B 1-byte-slot forwarders (cracks 0x00703160 wall class) ---
struct W39_Byte1 { char b; };
extern "C" void __cdecl W39_Fun982e00(void*, int, int, W39_Byte1);
extern "C" void __cdecl W39_Fun98a860(int, int, int, W39_Byte1);
// FUNCTION: SpinTires.exe 0x00983720 _FUN_00983720 size=37
// RELOC: 0x1c REL32 _FUN_00982e00
extern "C" void __cdecl FUN_00983720(void* a, int n) {
    W39_Byte1 s;
    s.b = 0;
    if (n > 1)
        W39_Fun982e00(a, 0, n - 1, s);
}
// FUNCTION: SpinTires.exe 0x0098aa40 _FUN_0098aa40 size=37
// RELOC: 0x1c REL32 _FUN_0098a860
extern "C" void __cdecl FUN_0098aa40(int a, int n) {
    W39_Byte1 s;
    s.b = 0;
    if (n > 1)
        W39_Fun98a860(a, 0, n - 1, s);
}

// --- Wave 39: 85 B record writer using one-past-end cursor (tpl 0x009ed5a0) ---
extern "C" double g_As_eps_3e80000000000000;
namespace w39_as {
struct Src { float m0,m4,m8,mc,m10,m14; };
struct Dst { u8 m_pad[4]; float m4; float m8; };
DECOMP_OFFSET_ASSERT(Dst, m4, 0x04);
struct Out { u8 m_pad[0x1c]; float m_c; };
struct Rec40 {
    float m_time;
    u8 m_pad[0x1c];
    float m_20, m_24, m_28, m_2c, m_30;
    u8 m_tail[0xc];
};
DECOMP_SIZE_ASSERT(w39_as::Rec40, 0x40);
DECOMP_OFFSET_ASSERT(Out, m_c, 0x1c);
DECOMP_OFFSET_ASSERT(Rec40, m_20, 0x20);
}
// FUNCTION: SpinTires.exe 0x0098ef60 _FUN_0098ef60 size=85
// RELOC: 0x22 DIR32 __real@3e80000000000000
extern "C" void __cdecl FUN_0098ef60(const w39_as::Src* a, const w39_as::Dst* b,
                                     w39_as::Out* c, w39_as::Rec40** cur) {
    c->m_c = a->m0 * b->m8;
    w39_as::Rec40* end = (*cur) + 1;
    end[-1].m_time += g_As_eps_3e80000000000000;
    *(u8*)&end[-1].m_time = 0x0f;
    *cur = end;
    end[-1].m_20 = a->m8 * b->m4;
    end[-1].m_24 = a->mc * b->m4;
    end[-1].m_28 = a->m4;
    end[-1].m_2c = a->m10;
    end[-1].m_30 = a->m14;
}
// FUNCTION: SpinTires.exe 0x0099fc00 _FUN_0099fc00 size=85
// RELOC: 0x22 DIR32 __real@3e80000000000000
extern "C" void __cdecl FUN_0099fc00(const w39_as::Src* a, const w39_as::Dst* b,
                                     w39_as::Out* c, w39_as::Rec40** cur) {
    c->m_c = a->m0 * b->m8;
    w39_as::Rec40* end = (*cur) + 1;
    end[-1].m_time += g_As_eps_3e80000000000000;
    *(u8*)&end[-1].m_time = 0x0f;
    *cur = end;
    end[-1].m_20 = a->m8 * b->m4;
    end[-1].m_24 = a->mc * b->m4;
    end[-1].m_28 = a->m4;
    end[-1].m_2c = a->m10;
    end[-1].m_30 = a->m14;
}

// --- Wave 39: 69 B tagged-buffer release with vtable reset (tpl 0x005caee0) ---
extern "C" u32 g_As_alloc_c9d034[]; // 0x00c9d034
struct W39_AsAllocVt { u8 m_pad[0x10]; void (__thiscall* m_free)(void*, void*, int); };
DECOMP_OFFSET_ASSERT(W39_AsAllocVt, m_free, 0x10);
struct W39_TaggedBuf {
    void* m_vt;
    u32 m_pad4;
    void* m_data;
    u32 m_size;
    u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W39_TaggedBuf, m_data, 0x08);
DECOMP_OFFSET_ASSERT(W39_TaggedBuf, m_size, 0x0c);
DECOMP_OFFSET_ASSERT(W39_TaggedBuf, m_cap, 0x10);
// FUNCTION: SpinTires.exe 0x00983d70 ?Release@W39_TaggedBuf@@QAEXXZ size=69
// RELOC: 0x13 DIR32 _g_As_alloc_c9d034
// RELOC: 0x29 DIR32 _g_As_alloc_c9d034
void W39_TaggedBuf::Release() {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W39_AsAllocVt* vt = *(W39_AsAllocVt**)&g_As_alloc_c9d034;
        vt->m_free(&g_As_alloc_c9d034, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    u32* capPtr = &m_cap;
    *capPtr = 0x80000000u;
    m_vt = (void*)0x00c1f72c;
}

// Five-int zeroing constructor (raw-scan standalone function, tpl 0x0059d570).
struct FiveIntsAs {
    int m0, m1, m2, m3, m4;
    FiveIntsAs();
};
DECOMP_SIZE_ASSERT(FiveIntsAs, 0x14);
// FUNCTION: SpinTires.exe 0x0098c120 ??0FiveIntsAs@@QAE@XZ size=19
FiveIntsAs::FiveIntsAs() {
    m0 = 0;
    m1 = 0;
    m2 = 0;
    m3 = 0;
    m4 = 0;
}

// Big-body skip: 0x00983890 (147 B, TlsRelease<96,96> wall, 81.0%),
// register/schedule (class 4); first differing instruction at +0x2 target
// `mov eax,[esi+0xc]; push edi` vs compiled `push edi; mov eax,[esi+0xc]`.
