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
