#include "exe/exe_aq.h"
#include <math.h>

// ---------------------------------------------------------------------------
// Data referenced by immediate stores (SpinTires.exe has no PE .reloc, so the
// addresses are pinned by the // RELOC: annotations below).
// ---------------------------------------------------------------------------
extern "C" void* g_vtbl_hkBaseObject;      // SpinTires.exe 0x00bece58
extern "C" void* g_vtbl_hkpMoppMediator;   // SpinTires.exe 0x00c1f37c
extern "C" void* g_vtbl_hkpMoppShapeMediator;        // SpinTires.exe 0x00c1f3a4
extern "C" void* g_vtbl_hkpMoppCachedShapeMediator;   // SpinTires.exe 0x00c1f3cc
extern "C" float g_half;                    // SpinTires.exe 0x00bf48a8 (0.5f)
extern "C" double g_zero_double;           // SpinTires.exe 0x00c56d58 (0.0)

// Base-object destructor shared by the deleting destructor at 0x009497b0
// (this VA is reconstructed as a bare __fastcall self argument, PROJECT.md 5.8).
extern "C" void __fastcall FUN_009494f0(void* self);
extern "C" float g_tenth;                  // SpinTires.exe 0x00bf5570 (0.1f)
extern "C" float g_twentieth;              // SpinTires.exe 0x00bfa4b4 (0.05f)
extern "C" float g_fifth;                  // SpinTires.exe 0x00bfa4c0 (0.2f)

namespace exe_aq {

// Residue: target `push edi` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00948280 ??0Big82@exe_aq@@QAE@H@Z size=94
// RELOC: 0xd REL32 ??0Config82@exe_aq@@QAE@H@Z
// RELOC: 0x16 REL32 ??0Floats6@exe_aq@@QAE@H@Z
// RELOC: 0x1c DIR32 _g_half
// RELOC: 0x2c DIR32 _g_fifth
// RELOC: 0x43 DIR32 _g_twentieth
Big82::Big82(int arg)
    : m_cfg(arg)
    , m_fl(arg) {
    m_f40 = g_half;
    m_f44 = g_fifth;
    m_f48 = 1.0f;
    m_f50 = g_fifth;
    m_f54 = g_fifth;
    m_f58 = g_twentieth;
    m_f5c = 0.0f;
    m_p60 = 5;
    m_b64 = 1;
    m_p4 = 0;
}


// FUNCTION: SpinTires.exe 0x00949680 ?Clear@Slot04A@exe_aq@@QAEXXZ size=8
void Slot04A::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x009590c0 ?Clear@Slot04B@exe_aq@@QAEXXZ size=8
void Slot04B::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x0095e540 ?AddOffset@Offset9A@exe_aq@@QAEHH@Z size=9
int Offset9A::AddOffset(int value) {
    return value + (int)this;
}

// FUNCTION: SpinTires.exe 0x0095e550 ?AddOffset@Offset9B@exe_aq@@QAEHH@Z size=9
int Offset9B::AddOffset(int value) {
    return value + (int)this;
}

// FUNCTION: SpinTires.exe 0x0095ebc0 ?HasFlag@Flag17@exe_aq@@QBE_NXZ size=9
bool Flag17::HasFlag() const {
    return m_flag != 0;
}

// FUNCTION: SpinTires.exe 0x009487b0 ?GetAt@Elem8A@exe_aq@@QAEPAEH@Z size=12
u8* Elem8A::GetAt(int index) {
    return m_base + index * 8;
}

// FUNCTION: SpinTires.exe 0x009487d0 ?GetAt@Elem8B@exe_aq@@QAEPAEH@Z size=12
u8* Elem8B::GetAt(int index) {
    return m_base + index * 8;
}

// FUNCTION: SpinTires.exe 0x00949580 ?GetAt@Elem108@exe_aq@@QAEPAEH@Z size=12
u8* Elem108::GetAt(int index) {
    return m_base + index * 108;
}

// FUNCTION: SpinTires.exe 0x00948200 ?Set@PairSet@exe_aq@@QAEXE@Z size=13
void PairSet::Set(u8 value) {
    m_first = value;
    m_second = value;
}

// FUNCTION: SpinTires.exe 0x009489f0 ?Reset@SlotPtr@exe_aq@@QAEXXZ size=14
// RELOC: 0x9 DIR32 _g_vtbl_hkBaseObject
void SlotPtr::Reset() {
    m_field8 = 0;
    m_vtbl = &g_vtbl_hkBaseObject;
}

// FUNCTION: SpinTires.exe 0x00949950 ?AbsA@exe_aq@@YAMM@Z size=15
float AbsA(float x) {
    return (float)fabs(x);
}

// FUNCTION: SpinTires.exe 0x009532f0 ?AbsB@exe_aq@@YAMM@Z size=15
float AbsB(float x) {
    return (float)fabs(x);
}

// FUNCTION: SpinTires.exe 0x0095f440 ?AbsC@exe_aq@@YAMM@Z size=15
float AbsC(float x) {
    return (float)fabs(x);
}

// FUNCTION: SpinTires.exe 0x00942af0 ?Set@MaskSet@exe_aq@@QAEXPBI@Z size=16
void MaskSet::Set(const u32* bits) {
    m_value = ~*bits & 0xf;
}

// FUNCTION: SpinTires.exe 0x009489d0 ??0Init18@exe_aq@@QAE@XZ size=18
// RELOC: 0xd DIR32 _g_vtbl_hkpMoppMediator
Init18::Init18() {
    m_flags06 = 1;
    m_vtbl = &g_vtbl_hkpMoppMediator;
}

// FUNCTION: SpinTires.exe 0x00949550 ??0TripletA@exe_aq@@QAE@XZ size=23
TripletA::TripletA() {
    m_a = 0;
    m_b = 0;
    m_c = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x00949620 ??0TripletB@exe_aq@@QAE@XZ size=23
TripletB::TripletB() {
    m_a = 0;
    m_b = 0;
    m_c = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x009497f0 _Read3 size=26
extern "C" int __cdecl Read3(const u8* p) {
    return (p[0] << 16) + (p[1] << 8) + p[2];
}

// FUNCTION: SpinTires.exe 0x00942b00 ?Copy@V4CopyA@exe_aq@@QAEXPBUV4@2@@Z size=29
void V4CopyA::Copy(const V4* src) {
    m_value = *src;
}

// FUNCTION: SpinTires.exe 0x0095f3c0 ?Copy@V4CopyB@exe_aq@@QAEXPBUV4@2@@Z size=29
void V4CopyB::Copy(const V4* src) {
    m_value = *src;
}

// FUNCTION: SpinTires.exe 0x009488d0 ??0Floats6@exe_aq@@QAE@H@Z size=30
// RELOC: 0x14 DIR32 _g_half
Floats6::Floats6(int unused) {
    m_f0 = 1.0f;
    m_f1 = 1.0f;
    m_f2 = 1.0f;
    m_f3 = 1.0f;
    m_f4 = 1.0f;
    m_f5 = g_half;
}

// FUNCTION: SpinTires.exe 0x0095e450 ?Get@Lookup@exe_aq@@QAEGPBEH@Z size=30
u16 Lookup::Get(const u8* p, int n) {
    return *reinterpret_cast<u16*>((u8*)this + m_index * 8 + 4 + (p[n + 4] >> 3));
}

// FUNCTION: SpinTires.exe 0x00948240 ?Get@Bytes15@exe_aq@@QBEHXZ size=32
int Bytes15::Get() const {
    return (((m_b1 << 8) + m_b2 << 8) + m_b3 << 8) + m_b4;
}

// FUNCTION: SpinTires.exe 0x00947b50 ?SetB@Vec4f@exe_aq@@QAEXHPBM@Z size=33
void Vec4f::SetB(int i, const float* p) {
    float v = p[i];
    m_x = v;
    m_y = v;
    m_z = v;
    m_w = v;
}

// FUNCTION: SpinTires.exe 0x00947b80 ?SetA@Vec4f@exe_aq@@QAEXPBMH@Z size=33
void Vec4f::SetA(const float* p, int i) {
    float v = p[i];
    m_x = v;
    m_y = v;
    m_z = v;
    m_w = v;
}

// FUNCTION: SpinTires.exe 0x009481a0 ?Copy@C24A@exe_aq@@QAEXPBUS6@2@@Z size=42
void C24A::Copy(const S6* src) {
    m_value = *src;
}

// FUNCTION: SpinTires.exe 0x009481d0 ?Copy@C24C@exe_aq@@QAEXPBUS6@2@@Z size=42
void C24C::Copy(const S6* src) {
    m_value = *src;
}

// FUNCTION: SpinTires.exe 0x009488f0 ?Copy@C24B@exe_aq@@QAEXPBUS6@2@@Z size=42
void C24B::Copy(const S6* src) {
    m_value = *src;
}

// FUNCTION: SpinTires.exe 0x009410b0 ??4C32@exe_aq@@QAEAAU01@ABUS8@1@@Z size=55
C32& C32::operator=(const S8& src) {
    m_value.m_a = src.m_a;
    m_value.m_b = src.m_b;
    m_value.m_c = src.m_c;
    m_value.m_d = src.m_d;
    m_value.m_e = src.m_e;
    m_value.m_f = src.m_f;
    m_value.m_g = src.m_g;
    m_value.m_h = src.m_h;
    return *this;
}

// FUNCTION: SpinTires.exe 0x009482e0 ?Copy@Dst28@exe_aq@@QAEXPBUSrc28@2@@Z size=60
void Dst28::Copy(const Src28* src) {
    m_f0 = src->m_f0;
    m_f1 = src->m_f1;
    m_f2 = src->m_f2;
    m_a = src->m_a;
    m_b = src->m_b;
    m_c = src->m_c;
    m_d = src->m_d;
    m_e = src->m_e;
    m_flag = src->m_flag;
}

// FUNCTION: SpinTires.exe 0x009487f0 ??4Data25@exe_aq@@QAEAAU01@ABU01@@Z size=61
Data25& Data25::operator=(const Data25& src) {
    m_f0 = src.m_f0;
    m_f1 = src.m_f1;
    m_f2 = src.m_f2;
    m_a = src.m_a;
    m_b = src.m_b;
    m_c = src.m_c;
    m_d = src.m_d;
    m_e = src.m_e;
    m_flag = src.m_flag;
    return *this;
}

// FUNCTION: SpinTires.exe 0x009519f0 ?Sum@Vec3@exe_aq@@QAEXPAM@Z size=37
// RELOC: 0x9 DIR32 _g_zero_double
void Vec3::Sum(float* out) {
    float t = m_x + g_zero_double;
    t = t + m_y;
    *out = t + m_z;
}

// FUNCTION: SpinTires.exe 0x009410f0 ??4Wide44@exe_aq@@QAEAAU01@ABUEleven@1@@Z size=73
Wide44& Wide44::operator=(const Eleven& src) {
    m_value.m_a = src.m_a;
    m_value.m_b = src.m_b;
    m_value.m_c = src.m_c;
    m_value.m_d = src.m_d;
    m_value.m_e = src.m_e;
    m_value.m_f = src.m_f;
    m_value.m_g = src.m_g;
    m_value.m_h = src.m_h;
    m_value.m_i = src.m_i;
    m_value.m_j = src.m_j;
    m_value.m_k = src.m_k;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00947aa0 ??4Wide34@exe_aq@@QAEAAU01@ABUSrc34@1@@Z size=73
Wide34& Wide34::operator=(const Src34& src) {
    m_a = src.m_a;
    m_b = src.m_b;
    m_c = src.m_c;
    m_d = src.m_d;
    m_e = src.m_e;
    m_f = src.m_f;
    m_g = src.m_g;
    m_h = src.m_h;
    m_i = src.m_i;
    m_j = src.m_j;
    m_k = src.m_k;
    return *this;
}

// Residue: target `add ecx, 0x20` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00947af0 ??4Wide48@exe_aq@@QAEAAU01@ABUTwelve@1@@Z size=81
Wide48& Wide48::operator=(const Twelve& src) {
    m_value.m_0 = src.m_0;
    m_value.m_1 = src.m_1;
    m_value.m_2 = src.m_2;
    m_value.m_3 = src.m_3;
    m_value.m_4 = src.m_4;
    m_value.m_5 = src.m_5;
    m_value.m_6 = src.m_6;
    m_value.m_7 = src.m_7;
    m_value.m_8 = src.m_8;
    m_value.m_9 = src.m_9;
    m_value.m_a = src.m_a;
    m_value.m_b = src.m_b;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00948870 ??0Config82@exe_aq@@QAE@H@Z size=82
// RELOC: 0x2 DIR32 _g_tenth
// RELOC: 0x37 DIR32 _g_twentieth
// RELOC: 0x49 DIR32 _g_fifth
Config82::Config82(int type) {
    m_f0 = g_tenth;
    m_p10 = 5;
    m_p0c = 5;
    m_p4 = 1000;
    m_p8 = 10;
    m_b14 = 1;
    switch (type) {
    case 0:
        m_f0 = g_fifth;
        break;
    case 1:
        m_f0 = g_twentieth;
        m_p8 = 30;
        break;
    }
}

// FUNCTION: SpinTires.exe 0x00951990 ??4Wide52@exe_aq@@QAEAAU01@ABUMixed13@1@@Z size=85
Wide52& Wide52::operator=(const Mixed13& src) {
    m_value.m_0 = src.m_0;
    m_value.m_1 = src.m_1;
    m_value.m_2 = src.m_2;
    m_value.m_3 = src.m_3;
    m_value.m_4 = src.m_4;
    m_value.m_5 = src.m_5;
    m_value.m_6 = src.m_6;
    m_value.m_7 = src.m_7;
    m_value.m_f20 = src.m_f20;
    m_value.m_24 = src.m_24;
    m_value.m_f28 = src.m_f28;
    m_value.m_2c = src.m_2c;
    m_value.m_30 = src.m_30;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00949590 ?Get@Mask30@exe_aq@@QBEHXZ size=9
int Mask30::Get() const {
    return m_value & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0094a880 ?Copy@Vec3Copy@exe_aq@@QAEXPBM@Z size=23
void Vec3Copy::Copy(const float* src) {
    m_x = src[0];
    m_y = src[1];
    m_z = src[2];
}

// ---------------------------------------------------------------------------
// Trivial leaf shapes (see the header note). Each annotation carries its site
// VA; the method suffix repeats the low 16 bits.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00948160 ?Init_8160@VtblSet@exe_aq@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_vtbl_hkBaseObject
void VtblSet::Init_8160() {
    m_vtbl = &g_vtbl_hkBaseObject;
}

// FUNCTION: SpinTires.exe 0x009489c0 ?Init_89c0@VtblSet@exe_aq@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_vtbl_hkBaseObject
void VtblSet::Init_89c0() {
    m_vtbl = &g_vtbl_hkBaseObject;
}

// FUNCTION: SpinTires.exe 0x00948190 ?Nop_8190@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_8190() {}

// FUNCTION: SpinTires.exe 0x00949570 ?Nop_9570@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_9570() {}

// FUNCTION: SpinTires.exe 0x009495a0 ?Nop_95a0@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_95a0() {}

// FUNCTION: SpinTires.exe 0x009495d0 ?Nop_95d0@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_95d0() {}

// FUNCTION: SpinTires.exe 0x00949820 ?Nop_9820@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_9820() {}

// FUNCTION: SpinTires.exe 0x00949840 ?Nop_9840@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_9840() {}

// FUNCTION: SpinTires.exe 0x00949860 ?Nop_9860@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_9860() {}

// FUNCTION: SpinTires.exe 0x00949870 ?Nop_9870@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_9870() {}

// FUNCTION: SpinTires.exe 0x0094a870 ?Nop_a870@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_a870() {}

// FUNCTION: SpinTires.exe 0x0094a950 ?Nop_a950@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_a950() {}

// FUNCTION: SpinTires.exe 0x0094a960 ?Nop_a960@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_a960() {}

// FUNCTION: SpinTires.exe 0x0094a980 ?Nop_a980@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_a980() {}

// FUNCTION: SpinTires.exe 0x0094a9a0 ?Nop_a9a0@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_a9a0() {}

// FUNCTION: SpinTires.exe 0x0094b6b0 ?Nop_b6b0@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_b6b0() {}

// FUNCTION: SpinTires.exe 0x0094b6c0 ?Nop_b6c0@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_b6c0() {}

// FUNCTION: SpinTires.exe 0x0094b6e0 ?Nop_b6e0@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_b6e0() {}

// FUNCTION: SpinTires.exe 0x0094b700 ?Nop_b700@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_b700() {}

// FUNCTION: SpinTires.exe 0x00953300 ?Nop_3300@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_3300() {}

// FUNCTION: SpinTires.exe 0x00953310 ?Nop_3310@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_3310() {}

// FUNCTION: SpinTires.exe 0x00953320 ?Nop_3320@Empty@exe_aq@@QAEXXZ size=1
void Empty::Nop_3320() {}

// FUNCTION: SpinTires.exe 0x00948a00 ?Nop2_8a00@Empty@exe_aq@@QAEXHH@Z size=3
void Empty::Nop2_8a00(int a, int b) {}

// FUNCTION: SpinTires.exe 0x00949810 ?Self_9810@Self@exe_aq@@QAEPAU12@XZ size=3
Self* Self::Self_9810() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00949830 ?Self_9830@Self@exe_aq@@QAEPAU12@XZ size=3
Self* Self::Self_9830() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00949850 ?Self_9850@Self@exe_aq@@QAEPAU12@XZ size=3
Self* Self::Self_9850() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0094a860 ?Self_a860@Self@exe_aq@@QAEPAU12@XZ size=3
Self* Self::Self_a860() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0094a8d0 ?Self_a8d0@Self@exe_aq@@QAEPAU12@XZ size=3
Self* Self::Self_a8d0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0094a970 ?Self_a970@Self@exe_aq@@QAEPAU12@XZ size=3
Self* Self::Self_a970() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0094a990 ?Self_a990@Self@exe_aq@@QAEPAU12@XZ size=3
Self* Self::Self_a990() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0094b6d0 ?Self_b6d0@Self@exe_aq@@QAEPAU12@XZ size=3
Self* Self::Self_b6d0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0094b6f0 ?Self_b6f0@Self@exe_aq@@QAEPAU12@XZ size=3
Self* Self::Self_b6f0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0094b710 ?Self_b710@Self@exe_aq@@QAEPAU12@XZ size=3
Self* Self::Self_b710() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0094b720 ?Self_b720@Self@exe_aq@@QAEPAU12@XZ size=3
Self* Self::Self_b720() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0094bde0 ?Self_bde0@Self@exe_aq@@QAEPAU12@XZ size=3
Self* Self::Self_bde0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0094bdf0 ?Self_bdf0@Self@exe_aq@@QAEPAU12@XZ size=3
Self* Self::Self_bdf0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00948170 ?GetC_8170@Fields@exe_aq@@QBEIXZ size=4
u32 Fields::GetC_8170() const {
    return m_c;
}

// FUNCTION: SpinTires.exe 0x00948180 ?Get8_8180@Fields@exe_aq@@QBEIXZ size=4
u32 Fields::Get8_8180() const {
    return m_8;
}

// FUNCTION: SpinTires.exe 0x009487c0 ?Get4_87c0@Fields@exe_aq@@QBEIXZ size=4
u32 Fields::Get4_87c0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x009487e0 ?Get4_87e0@Fields@exe_aq@@QBEIXZ size=4
u32 Fields::Get4_87e0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x00948ab0 ?GetC_8ab0@Fields@exe_aq@@QBEIXZ size=4
u32 Fields::GetC_8ab0() const {
    return m_c;
}

// FUNCTION: SpinTires.exe 0x00949030 ?Get18_9030@Fields@exe_aq@@QBEIXZ size=4
u32 Fields::Get18_9030() const {
    return m_18;
}

// FUNCTION: SpinTires.exe 0x009581d0 ?Get0_81d0@Fields@exe_aq@@QBEIXZ size=3
u32 Fields::Get0_81d0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x009581e0 ?Get0_81e0@Fields@exe_aq@@QBEIXZ size=3
u32 Fields::Get0_81e0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x0095ebd0 ?Get0_ebd0@Fields@exe_aq@@QBEIXZ size=3
u32 Fields::Get0_ebd0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00948fa0 ?Set@ZeroOut@exe_aq@@QAEHHPAI@Z size=18
int ZeroOut::Set(int unused, u32* out) {
    *out = 0;
    return 1;
}

// FUNCTION: SpinTires.exe 0x00948a10 ?Read4_8a10@VtblReader@exe_aq@@QAEHPAUSrc2@2@PAI@Z size=21
int VtblReader::Read4_8a10(Src2* src, u32* out) {
    *out = src->m_4;
    return 1;
}

// FUNCTION: SpinTires.exe 0x00948a80 ?Copy5_8a80@VtblReader@exe_aq@@QAEXPBIHHHPAI@Z size=39
void VtblReader::Copy5_8a80(const u32* src, int, int, int, u32* dst) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
}

// FUNCTION: SpinTires.exe 0x00949000 ?Copy5_9000@VtblReader@exe_aq@@QAEXPBIHHHPAI@Z size=39
void VtblReader::Copy5_9000(const u32* src, int, int, int, u32* dst) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
}

// FUNCTION: SpinTires.exe 0x009532b0 ?SqrtA@exe_aq@@YAMM@Z size=18
float SqrtA(float x) {
    return (float)sqrt(x);
}

// FUNCTION: SpinTires.exe 0x009590d0 ?SqrtB@exe_aq@@YAMM@Z size=18
float SqrtB(float x) {
    return (float)sqrt(x);
}

// FUNCTION: SpinTires.exe 0x0095f420 ?SqrtC@exe_aq@@YAMM@Z size=18
float SqrtC(float x) {
    return (float)sqrt(x);
}

// FUNCTION: SpinTires.exe 0x009532d0 ?InvSqrtA@exe_aq@@YAMM@Z size=30
float InvSqrtA(float x) {
    return (float)(1.0 / sqrt(x));
}

// FUNCTION: SpinTires.exe 0x009590f0 ?InvSqrtB@exe_aq@@YAMM@Z size=30
float InvSqrtB(float x) {
    return (float)(1.0 / sqrt(x));
}

// FUNCTION: SpinTires.exe 0x0095e420 _SwapPair size=33
extern "C" void __cdecl SwapPair(Pair2* a, Pair2* b) {
    Pair2 t = *a;
    *a = *b;
    *b = t;
}

// FUNCTION: SpinTires.exe 0x00948950 _ReleaseA size=35
// RELOC: 0x1 DIR32 _g_tls_index
extern "C" void __cdecl ReleaseA(TlsArg* arg) {
    TlsBlock* tls = (TlsBlock*)TlsGetValue(g_tls_index);
    tls->m_p2c->Release(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x00948df0 _ReleaseB size=35
// RELOC: 0x1 DIR32 _g_tls_index
extern "C" void __cdecl ReleaseB(TlsArg* arg) {
    TlsBlock* tls = (TlsBlock*)TlsGetValue(g_tls_index);
    tls->m_p2c->Release(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x00948e60 _ReleaseC size=35
// RELOC: 0x1 DIR32 _g_tls_index
extern "C" void __cdecl ReleaseC(TlsArg* arg) {
    TlsBlock* tls = (TlsBlock*)TlsGetValue(g_tls_index);
    tls->m_p2c->Release(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x00949780 _ReleaseD size=35
// RELOC: 0x1 DIR32 _g_tls_index
extern "C" void __cdecl ReleaseD(TlsArg* arg) {
    TlsBlock* tls = (TlsBlock*)TlsGetValue(g_tls_index);
    tls->m_p2c->Release(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x00942b20 ?Call@VirtCaller@exe_aq@@QAEHHHHH@Z size=34
int VirtCaller::Call(int a1, int a2, int a3, int a4) {
    Method(a1, a2, a3, a4);
    return a1;
}

// FUNCTION: SpinTires.exe 0x00941040 ?PushBack@Vec4@exe_aq@@QAEPAIXZ size=46
// RELOC: 0x14 DIR32 _g_alloc_00c9d034
// RELOC: 0x19 REL32 _GrowArray
u32* Vec4::PushBack() {
    if (m_count == (m_capacityFlags & 0x3fffffff)) {
        GrowArray(&g_alloc_00c9d034, this, 4);
    }
    u32* p = &m_data[m_count];
    ++m_count;
    return p;
}

// FUNCTION: SpinTires.exe 0x00940b00 ?PushBackArg@Vec4@exe_aq@@QAEPAIPAX@Z size=48
// RELOC: 0x19 REL32 _GrowArray
u32* Vec4::PushBackArg(void* alloc) {
    if (m_count == (m_capacityFlags & 0x3fffffff)) {
        GrowArray(alloc, this, 4);
    }
    u32* p = &m_data[m_count];
    ++m_count;
    return p;
}

// FUNCTION: SpinTires.exe 0x00949690 ?PushBack@Vec108@exe_aq@@QAEPAEXZ size=48
// RELOC: 0x14 DIR32 _g_alloc_00c9d034
// RELOC: 0x19 REL32 _GrowArray
u8* Vec108::PushBack() {
    if (m_count == (m_capacityFlags & 0x3fffffff)) {
        GrowArray(&g_alloc_00c9d034, this, 108);
    }
    u8* p = m_data + m_count * 108;
    ++m_count;
    return p;
}

// FUNCTION: SpinTires.exe 0x0095f450 ?NearA@exe_aq@@YA_NMMM@Z size=48
bool NearA(float a, float b, float c) {
    float d = a - b;
    return fabs(d) < c;
}

// FUNCTION: SpinTires.exe 0x00949640 ?PushBackArg@Vec108@exe_aq@@QAEPAEPAX@Z size=50
// RELOC: 0x19 REL32 _GrowArray
u8* Vec108::PushBackArg(void* alloc) {
    if (m_count == (m_capacityFlags & 0x3fffffff)) {
        GrowArray(alloc, this, 108);
    }
    u8* p = m_data + m_count * 108;
    ++m_count;
    return p;
}

// FUNCTION: SpinTires.exe 0x00948e90 ?Destroy@Dtor49A@exe_aq@@QAEPAUSlotPtr@2@I@Z size=49
// RELOC: 0x4 REL32 ?Reset@SlotPtr@exe_aq@@QAEXXZ
// RELOC: 0x10 DIR32 _g_tls_index
SlotPtr* Dtor49A::Destroy(u32 flags) {
    Reset();
    if (flags & 1) {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(g_tls_index);
        tls->m_p2c->Release(this, m_word4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x009497b0 ?Destroy@Dtor49B@exe_aq@@QAEPAUSlotPtr@2@I@Z size=49
// RELOC: 0x4 REL32 _FUN_009494f0@4
// RELOC: 0x10 DIR32 _g_tls_index
SlotPtr* Dtor49B::Destroy(u32 flags) {
    FUN_009494f0(this);
    if (flags & 1) {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(g_tls_index);
        tls->m_p2c->Release(this, m_word4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00948980 ?Destroy@Dtor50A@exe_aq@@QAEPAUSlotPtr@2@I@Z size=50
// RELOC: 0xa DIR32 _g_vtbl_hkBaseObject
// RELOC: 0x11 DIR32 _g_tls_index
SlotPtr* Dtor50A::Destroy(u32 flags) {
    m_vtbl = &g_vtbl_hkBaseObject;
    if (flags & 1) {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(g_tls_index);
        tls->m_p2c->Release(this, m_word4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00948e20 ?Destroy@Dtor50B@exe_aq@@QAEPAUSlotPtr@2@I@Z size=50
// RELOC: 0xa DIR32 _g_vtbl_hkBaseObject
// RELOC: 0x11 DIR32 _g_tls_index
SlotPtr* Dtor50B::Destroy(u32 flags) {
    m_vtbl = &g_vtbl_hkBaseObject;
    if (flags & 1) {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(g_tls_index);
        tls->m_p2c->Release(this, m_word4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x009496c0 ?Release@Vec108@exe_aq@@QAEXPAUAllocator@2@@Z size=57
void Vec108::Release(Allocator* alloc) {
    m_count = 0;
    if (!(m_capacityFlags & 0x80000000u)) {
        alloc->Free(m_data, (m_capacityFlags & 0x3fffffff) * 108);
    }
    m_data = 0;
    m_capacityFlags = 0x80000000;
}

// Residue: target `mov edx, [_g_alloc_00c9d034]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00949700 ?ReleaseGlobal@Vec108@exe_aq@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_alloc_00c9d034
// RELOC: 0x27 DIR32 _g_alloc_00c9d034
void Vec108::ReleaseGlobal() {
    m_count = 0;
    if (!(m_capacityFlags & 0x80000000u)) {
        g_alloc_00c9d034.Free(m_data, (m_capacityFlags & 0x3fffffff) * 108);
    }
    m_data = 0;
    m_capacityFlags = 0x80000000;
}

// Residue: target `mov edx, [_g_alloc_00c9d034]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00949740 ?ReleaseGlobal2@Vec108@exe_aq@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_alloc_00c9d034
// RELOC: 0x27 DIR32 _g_alloc_00c9d034
void Vec108::ReleaseGlobal2() {
    m_count = 0;
    if (!(m_capacityFlags & 0x80000000u)) {
        g_alloc_00c9d034.Free(m_data, (m_capacityFlags & 0x3fffffff) * 108);
    }
    m_data = 0;
    m_capacityFlags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00941070 ?Push@VecHolder@exe_aq@@QAEXII@Z size=54
// RELOC: 0x14 DIR32 _g_alloc_00c9d034
// RELOC: 0x19 REL32 _GrowArray
void VecHolder::Push(u32 value, u32 unused) {
    Vec4* v = m_vec;
    if (v->m_count == (v->m_capacityFlags & 0x3fffffff)) {
        GrowArray(&g_alloc_00c9d034, v, 4);
    }
    u32* p = &v->m_data[v->m_count];
    ++v->m_count;
    *p = value;
}

// FUNCTION: SpinTires.exe 0x00948ac0 ??0ShapeMediator@exe_aq@@QAE@PAUVirtBase@1@@Z size=41
// RELOC: 0x12 DIR32 _g_vtbl_hkpMoppShapeMediator
ShapeMediator::ShapeMediator(VirtBase* src) {
    m_flags6 = 1;
    m_vtbl = &g_vtbl_hkpMoppShapeMediator;
    m_p8 = src;
    m_p0c = src->v1();
}

// Residue: target `mov dword ptr [esi], _g_vtbl_hkpMoppCachedShapeMediator` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x009494b0 ??0CachedMediator@exe_aq@@QAE@PAUVirtBase@1@@Z size=56
// RELOC: 0x12 DIR32 _g_vtbl_hkpMoppCachedShapeMediator
CachedMediator::CachedMediator(VirtBase* src) {
    m_flags6 = 1;
    m_vtbl = &g_vtbl_hkpMoppCachedShapeMediator;
    m_p8 = 0;
    m_p0c = 0;
    m_p10 = 0x80000000;
    m_p14 = src;
    m_p18 = src->v1();
}

// FUNCTION: SpinTires.exe 0x009498c0 ?WrapA@exe_aq@@YAXHHH@Z size=34
// RELOC: 0x1a REL32 ?Ctor@Align16A@exe_aq@@QAEXHHH@Z
void WrapA(int a, int b, int c) {
    Align16A local;
    local.Ctor(a, b, c);
}

// FUNCTION: SpinTires.exe 0x009499c0 ?WrapB@exe_aq@@YAXHHH@Z size=34
// RELOC: 0x1a REL32 ?Ctor@Align16B@exe_aq@@QAEXHHH@Z
void WrapB(int a, int b, int c) {
    Align16B local;
    local.Ctor(a, b, c);
}

// FUNCTION: SpinTires.exe 0x009499f0 ?WrapC@exe_aq@@YAXHHH@Z size=34
// RELOC: 0x1a REL32 ?Ctor@Align16C@exe_aq@@QAEXHHH@Z
void WrapC(int a, int b, int c) {
    Align16C local;
    local.Ctor(a, b, c);
}

// Residue: target `<nop>` vs base `call eax` (inline/call-set).
// FUNCTION: SpinTires.exe 0x00948a30 ?Run@Loop66@exe_aq@@QAEXPAUOut14@2@@Z size=66
void Loop66::Run(Out14* out) {
    int n = m_p0c;
    void* value = m_p8->Fetch();
    for (int i = 0; i < n; ++i) {
        out->m_a = value;
        out->m_b = 0;
        value = m_p8->Step(value);
        out = (Out14*)((u8*)out + 0x14);
    }
}

} // namespace exe_aq

// FUNCTION: SpinTires.exe 0x0095e410 _Sum2 size=11
extern "C" int __cdecl Sum2(int a, int b) {
    return b + a;
}

// ---------------------------------------------------------------------------
// Blocked / not reconstructed (documented evidence only).
//
// 1) FUCOMI + FCMOV x87 selects (unwallable FP idiom, PROJECT.md 5.8) - the
//    target is `fucomi` followed by `fcmovnb`/`fcmovb` plus the store/reload
//    dance; MSVC 9.0 SP1 emits `fcom`/`fnstsw`/branch pairs from every C++
//    spelling tried (min/max, ?:, ternaries with float temps):
//      0x00948f60  23 B  fcmovnb  -> min(a, b)
//      0x00948f80  23 B  fcmovb   -> max(a, b)
//      0x00949930  23 B  fcmovnb
//      0x0095f3e0  23 B  fcmovnb
//      0x0095f400  23 B  fcmovb
//
// 2) LTCG custom-register inputs (no standard C++ ABI places these) - skipped:
//      0x00942bf0  18 B  eax = first dword, edx = second dword
//                        (mov (%eax),%ecx; not; and 0xf; or (%edx),%ecx; ... sete)
//      0x00948260  28 B  eax = packed value (mov %eax,%edx; shr $0x18 ... four
//                        byte stores at +1..+4)
//      0x0095e580   8 B  eax = source (mov (%eax),%eax; shr $0x1f; and $1)
//
// 3) Near matches kept in the unit and their exact first difference:
//      0x00947af0  Wide48::operator=  94.2% - target advances the source
//                  pointer mid-copy: after `mov %edx,0x1c(%eax)` it has
//                  `add %ecx,0x20` and then reads `(%ecx)..0xc(%ecx)`; our
//                  field-wise copy keeps using disp8 offsets from the base.
//      0x00949700/0x00949740  ReleaseGlobal/2  86.1% - target loads the
//                  allocator vptr early (`mov %edx,[0x00c9d034]` right after
//                  the sign test) and reuses edx; our build loads it at the
//                  call site (`mov %ecx,[...]; mov %eax,[%ecx]; mov %eax,[%eax+0x10]`).
//      0x009494b0  CachedMediator ctor  75.6% - target store order is
//                  vtable, zeros at +8/+0xc, 0x10, +0x14; our build emits the
//                  vtable store after the two zero stores.
//      0x00948a30  Loop66::Run  92.6% - target schedules `add %esi,0x14`
//                  before `call *%eax` (our build calls first) and pads one
//                  nop; the loop count is cached (`mov %ebx,[%edi+0xc]`)
//                  before the first virtual call.
//      0x00948280  Big82 ctor  63.6% - target keeps `this` in esi (saved) and
//                  the argument in edi across both member-ctor calls; our
//                  single-TU build proves the callees leave edx alone and
//                  keeps `this` in edx unsaved. It also CSEs the 0.2f global
//                  across three stores where we reload it.
//      0x00948830  (51 B, not annotated) hkpMoppCode-like ctor storing vtable
//                  0x00bf5e0c, word +6 = 1, 0x80000000 at +0x28, zero at
//                  +0x20/+0x24, fldz stores at +0x10..+0x1c, byte 2 at +0x2c.
//                  Same scheduling wall: target keeps the vtable store first,
//                  our builds hoist the x87 stores ahead of it.
//
// 4) The remaining functions of 0x00940000..0x0095ffff belong to larger
//    Havok/CRT machinery (126 KB total in the range) and are not part of this
//    unit; every function above is annotated at its site with its VA.
// ---------------------------------------------------------------------------
