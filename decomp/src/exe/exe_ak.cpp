#include "exe/exe_ak.h"

#include <math.h>

namespace exe_ak {

// FUNCTION: SpinTires.exe 0x00887ea0 ?AddA@exe_ak@@YAHHH@Z
int AddA(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00887eb0 ?AddB@exe_ak@@YAHHH@Z
int AddB(int a, int b) {
    return b + a;
}

// FUNCTION: SpinTires.exe 0x00887ec0 ?AddC@exe_ak@@YAHHH@Z
int AddC(int a, int b) {
    int s = a;
    s += b;
    return s;
}

// FUNCTION: SpinTires.exe 0x00889260 ?AddD@exe_ak@@YAHHH@Z
int AddD(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00888540 ??0Init18@exe_ak@@QAE@XZ
Init18::Init18() {
    m_w6 = 1;
    m_p0 = (void*)0x00C0E768;
}

// FUNCTION: SpinTires.exe 0x00888a60 ?SetShifted@Tag16@exe_ak@@QAEXH@Z
void Tag16::SetShifted(int v) {
    v >>= 1;
    m_b3 = (u8)((v >> 16) | 0x80);
    m_w4 = (u16)v;
}

// FUNCTION: SpinTires.exe 0x00888a80 ?SetMasked@Tag16@exe_ak@@QAEXH@Z
void Tag16::SetMasked(int v) {
    m_b3 = (u8)((v >> 16) & 0x7F);
    m_w4 = (u16)v;
}

// FUNCTION: SpinTires.exe 0x00888aa0 ??0RecA@exe_ak@@QAE@XZ
RecA::RecA() {
    m_0 = 4;
    m_4 = 0xFFFF;
    m_8 = 0;
}

// FUNCTION: SpinTires.exe 0x00888ac0 ?Self@RecA@exe_ak@@QAEPAU12@XZ
RecA* RecA::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00888ad0 ?Set@RecA@exe_ak@@QAEPAU12@H@Z
RecA* RecA::Set(int v) {
    m_0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00888ae0 ??0RecB@exe_ak@@QAE@XZ
RecB::RecB() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00888b00 ?GetAt@RecB@exe_ak@@QAEHH@Z
int RecB::GetAt(int i) {
    return m_slots[i];
}

// FUNCTION: SpinTires.exe 0x00888b10 ?SetAt@RecB@exe_ak@@QAEXHH@Z
void RecB::SetAt(int i, int v) {
    m_slots[i] = v;
}

// FUNCTION: SpinTires.exe 0x00888b20 ?Get28@RecB@exe_ak@@QAEHXZ
int RecB::Get28() {
    return m_slots[1];
}

// FUNCTION: SpinTires.exe 0x00888b30 ?Get20@RecB@exe_ak@@QAEHXZ
int RecB::Get20() {
    return m_20;
}

// FUNCTION: SpinTires.exe 0x00888b40 ?Set20@RecB@exe_ak@@QAEXH@Z
void RecB::Set20(int v) {
    m_20 = v;
}

// FUNCTION: SpinTires.exe 0x00888b50 ?Get24@RecB@exe_ak@@QAEHXZ
int RecB::Get24() {
    return m_slots[0];
}

// FUNCTION: SpinTires.exe 0x00888b60 ?Set@RecC@exe_ak@@QAEPAU12@H@Z
RecC* RecC::Set(int v) {
    m_0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00888b70 ?Set2@RecC@exe_ak@@QAEPAU12@HH@Z
RecC* RecC::Set2(int a, int b) {
    m_0 = a;
    m_4 = b;
    return this;
}

// FUNCTION: SpinTires.exe 0x00888b90 ?At@RecD@exe_ak@@QAEPAUElem48@2@H@Z
Elem48* RecD::At(int i) {
    return m_arr + i;
}

// FUNCTION: SpinTires.exe 0x00888ba0 ?Get4@RecD@exe_ak@@QAEHXZ
int RecD::Get4() {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x00888c20 ?Get@Get0A@exe_ak@@QAEHXZ
int Get0A::Get() {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00888c30 ?Get@Get0B@exe_ak@@QAEHXZ
int Get0B::Get() {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00888c40 ?SwapWith@Swap3@exe_ak@@QAEXPAU12@@Z
void Swap3::SwapWith(Swap3* other) {
    s32 tmp;
    tmp = m_0; m_0 = other->m_0; other->m_0 = tmp;
    tmp = m_4; m_4 = other->m_4; other->m_4 = tmp;
    tmp = m_8; m_8 = other->m_8; other->m_8 = tmp;
}

// FUNCTION: SpinTires.exe 0x00888c70 ??0RecF@exe_ak@@QAE@XZ
RecF::RecF() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00888ca0 ?At@RecG@exe_ak@@QAEPAHH@Z
s32* RecG::At(int i) {
    return m_begin + i;
}

// FUNCTION: SpinTires.exe 0x00888cb0 ?Last@RecG@exe_ak@@QAEPAHXZ
s32* RecG::Last() {
    return m_begin + (m_count - 1);
}

// FUNCTION: SpinTires.exe 0x00888cc0 ?GetCount@RecG@exe_ak@@QAEHXZ
int RecG::GetCount() {
    return m_count;
}

// FUNCTION: SpinTires.exe 0x00888cd0 ?Set28@RecB@exe_ak@@QAEXH@Z
void RecB::Set28(int v) {
    m_slots[1] = v;
}

// FUNCTION: SpinTires.exe 0x00888ce0 ??0RecH@exe_ak@@QAE@XZ
RecH::RecH() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00888d10 ?At64@RecI@exe_ak@@QAEPAUElem64@2@H@Z
Elem64* RecI::At64(int i) {
    return (Elem64*)m_base + i;
}

// FUNCTION: SpinTires.exe 0x00888d20 ?At6@RecI@exe_ak@@QAEPAUElem6@2@H@Z
Elem6* RecI::At6(int i) {
    return (Elem6*)m_base + i;
}

// FUNCTION: SpinTires.exe 0x00888d50 ??0RecJ@exe_ak@@QAE@XZ
RecJ::RecJ() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00888d80 ?At8@RecK@exe_ak@@QAEPAUElem8@2@H@Z
Elem8* RecK::At8(int i) {
    return m_arr + i;
}

// FUNCTION: SpinTires.exe 0x00888d90 ?Get4@RecK@exe_ak@@QAEHXZ
int RecK::Get4() {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x00888da0 ?Set3@RecL@exe_ak@@QAEXHHH@Z
void RecL::Set3(int a, int b, int c) {
    m_0 = a;
    m_4 = b;
    m_8 = c;
}

// FUNCTION: SpinTires.exe 0x00888dc0 ?Get8@RecL@exe_ak@@QAEHXZ
int RecL::Get8() {
    return m_8;
}

// FUNCTION: SpinTires.exe 0x00888f10 ?StoreLast@RecD@exe_ak@@QAEXH@Z
void RecD::StoreLast(int i) {
    m_arr[i].m_value = m_last;
    m_last = i;
}

// FUNCTION: SpinTires.exe 0x00888f30 ?Fail@BoolA@exe_ak@@QAE_NXZ
bool BoolA::Fail() {
    return false;
}

// FUNCTION: SpinTires.exe 0x00888f40 ?Fail@BoolB@exe_ak@@QAE_NXZ
bool BoolB::Fail() {
    return false;
}

// FUNCTION: SpinTires.exe 0x00888f50 ?GetCount@FlagA@exe_ak@@QBEHXZ
int FlagA::GetCount() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00888fb0 ?FillDwords@exe_ak@@YAXPAHHPBH@Z
void FillDwords(int* dst, int count, const int* src) {
    for (int i = 0; i < count; ++i)
        dst[i] = *src;
}

// FUNCTION: SpinTires.exe 0x00888fe0 ?CopyDwords@exe_ak@@YAXPAHHPBH@Z
void CopyDwords(int* dst, int count, const int* src) {
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];
}

// FUNCTION: SpinTires.exe 0x00889060 ?GetCount@FlagB@exe_ak@@QBEHXZ
int FlagB::GetCount() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00889090 ?GetCount@FlagC@exe_ak@@QBEHXZ
int FlagC::GetCount() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008890c0 ?GetCount@FlagD@exe_ak@@QBEHXZ
int FlagD::GetCount() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008890f0 ?GetThis@SelfA@exe_ak@@QAEPAU12@XZ
SelfA* SelfA::GetThis() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00889100 ?GetSlot@PtrA@exe_ak@@QAEPAHXZ
s32* PtrA::GetSlot() {
    return &m_4;
}

// FUNCTION: SpinTires.exe 0x00889110 ?GetThis@SelfB@exe_ak@@QAEPAU12@XZ
SelfB* SelfB::GetThis() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00889120 ?GetSlot@PtrB@exe_ak@@QAEPAHXZ
s32* PtrB::GetSlot() {
    return &m_4;
}

// FUNCTION: SpinTires.exe 0x00889130 ?Clear@ClearA@exe_ak@@QAEXXZ
void ClearA::Clear() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x00889160 ?GetCount@FlagE@exe_ak@@QBEHXZ
int FlagE::GetCount() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00889280 ?GetCount@FlagF@exe_ak@@QBEHXZ
int FlagF::GetCount() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008892c0 ?GetMasked@RecN@exe_ak@@QBEHXZ
int RecN::GetMasked() const {
    return m_flags & 0xC0FFFFFF;
}

// FUNCTION: SpinTires.exe 0x008892d0 ?GetThis@SelfC@exe_ak@@QAEPAU12@XZ
SelfC* SelfC::GetThis() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00889350 ??0RecO@exe_ak@@QAE@XZ
RecO::RecO() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008893f0 ?Get@Get0C@exe_ak@@QAEHXZ
int Get0C::Get() {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00889420 ?At@RecQ@exe_ak@@QAEPAUElem48@2@H@Z
Elem48* RecQ::At(int i) {
    return m_arr + i;
}

// FUNCTION: SpinTires.exe 0x00889430 ?At@RecR@exe_ak@@QAEPAUElem6@2@H@Z
Elem6* RecR::At(int i) {
    return m_arr + i;
}

// FUNCTION: SpinTires.exe 0x00888c90 ?NoopA@exe_ak@@YAXXZ
void NoopA() {}

// FUNCTION: SpinTires.exe 0x00888d00 ?NoopB@exe_ak@@YAXXZ
void NoopB() {}

// FUNCTION: SpinTires.exe 0x00888d30 ?NoopC@exe_ak@@YAXXZ
void NoopC() {}

// FUNCTION: SpinTires.exe 0x00888d40 ?NoopD@exe_ak@@YAXXZ
void NoopD() {}

// FUNCTION: SpinTires.exe 0x00888d70 ?NoopE@exe_ak@@YAXXZ
void NoopE() {}

// FUNCTION: SpinTires.exe 0x00888fa0 ?NoopF@exe_ak@@YAXXZ
void NoopF() {}

// FUNCTION: SpinTires.exe 0x00889050 ?NoopG@exe_ak@@YAXXZ
void NoopG() {}

// FUNCTION: SpinTires.exe 0x00889250 ?NoopH@exe_ak@@YAXXZ
void NoopH() {}

// FUNCTION: SpinTires.exe 0x00889270 ?NoopI@exe_ak@@YAXXZ
void NoopI() {}

// FUNCTION: SpinTires.exe 0x008892b0 ?NoopJ@exe_ak@@YAXXZ
void NoopJ() {}

// --- batch 2 -------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008895b0 ?Sub@Sub4A@exe_ak@@QAEXH@Z
void Sub4A::Sub(int v) {
    m_4 -= v;
}

// FUNCTION: SpinTires.exe 0x00889bb0 ?Check28@RecS@exe_ak@@QAEHHH@Z
int RecS::Check28(int i, int v) {
    return m_arr[i].m_value28 == v;
}

// FUNCTION: SpinTires.exe 0x00889ff0 ?Clear@ClearB@exe_ak@@QAEXXZ
void ClearB::Clear() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x0088a000 ?Fill8@exe_ak@@YAXPAUElem8@1@HPBU21@@Z
void Fill8(Elem8* dst, int count, const Elem8* src) {
    if (count <= 0) return;
    Elem8* d = dst;
    const Elem8* s = src;
    do {
        if (d) { d[0] = s[0]; }
        d += 1;
    } while (--count);
}

// FUNCTION: SpinTires.exe 0x0088a470 ?Clear@ClearC@exe_ak@@QAEXXZ
void ClearC::Clear() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x0088a480 ?Count@RecT@exe_ak@@QAEHPAUElem48@2@@Z
int RecT::Count(Elem48* end) {
    return end - m_begin;
}

// FUNCTION: SpinTires.exe 0x0088a500 ?Clear@ClearD@exe_ak@@QAEXXZ
void ClearD::Clear() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x0088b420 ??0RecU@exe_ak@@QAE@HH@Z
RecU::RecU(int a, int b) {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
    m_C = a;
    m_10 = b;
}

// FUNCTION: SpinTires.exe 0x0088bce0 ??0RecV@exe_ak@@QAE@H@Z
RecV::RecV(int a) {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
    m_C = a;
    m_10 = 0;
}

// FUNCTION: SpinTires.exe 0x0088c4d0 ??0RecW@exe_ak@@QAE@XZ
RecW::RecW() {
    m_4 = 0;
    m_0 = 0;
    m_8 = 0x80000000;
    m_C = 0;
}

// FUNCTION: SpinTires.exe 0x0088d7d0 ??0RecW2@exe_ak@@QAE@XZ
RecW2::RecW2() {
    m_4 = 0;
    m_0 = 0;
    m_8 = 0x80000000;
    m_C = 0;
}

// FUNCTION: SpinTires.exe 0x0088dd80 ??0RecW3@exe_ak@@QAE@XZ
RecW3::RecW3() {
    m_4 = 0;
    m_0 = 0;
    m_8 = 0x80000000;
    m_C = 0;
}

// FUNCTION: SpinTires.exe 0x0088dda0 ??0RecX@exe_ak@@QAE@XZ
RecX::RecX() {
    m_4 = 0;
    m_0 = 0;
    m_8 = 0x80000000;
    m_C = 0;
    m_18 = 0;
    m_10 = 0;
    m_14 = 0;
}

// FUNCTION: SpinTires.exe 0x0088e1f0 ??0RecX2@exe_ak@@QAE@XZ
RecX2::RecX2() {
    m_4 = 0;
    m_0 = 0;
    m_8 = 0x80000000;
    m_C = 0;
    m_18 = 0;
    m_10 = 0;
    m_14 = 0;
}

// FUNCTION: SpinTires.exe 0x00891af0 ??0RecY@exe_ak@@QAE@H@Z
RecY::RecY(int v) {
    (void)v;
    m_vtbl = (void*)0x00C10C30;
}

// FUNCTION: SpinTires.exe 0x008940f0 ?TableAt@exe_ak@@YAPAUElem16@1@H@Z
// RELOC: 0x8 DIR32 _g_AK_Table_00c14ef0
Elem16* TableAt(int i) {
    return &g_AK_Table_00c14ef0[i];
}

// FUNCTION: SpinTires.exe 0x00894100 ?GetSpan@RecZ@exe_ak@@QAEHXZ
int RecZ::GetSpan() {
    return 2 * m_54 + 0x70;
}

// FUNCTION: SpinTires.exe 0x0089bdf0 ?MulMasked@RecAA@exe_ak@@QAEHXZ
int RecAA::MulMasked() {
    return (2 * (m_6c & 0xC0FFFFFF) - 2) * ((m_5c & 0xC0FFFFFF) - 1);
}

// FUNCTION: SpinTires.exe 0x00891e90 ?GetVtbl_891e90@exe_ak@@YAPAXXZ
void* GetVtbl_891e90() { return (void*)0x00CC86A4; }

// FUNCTION: SpinTires.exe 0x00891ea0 ?SetVtbl_891ea0@exe_ak@@YAXPAPAX@Z
void SetVtbl_891ea0(void** p) { if (p) *p = (void*)0x00C10C30; }

// FUNCTION: SpinTires.exe 0x00891ec0 ?GetVtbl_891ec0@exe_ak@@YAPAXXZ
void* GetVtbl_891ec0() { return (void*)0x00C10C30; }

// FUNCTION: SpinTires.exe 0x00891ed0 ?GetVtbl_891ed0@exe_ak@@YAPAXXZ
void* GetVtbl_891ed0() { return (void*)0x00CC86EC; }

// FUNCTION: SpinTires.exe 0x00891ee0 ?NoopK@exe_ak@@YAXXZ
void NoopK() {}

// FUNCTION: SpinTires.exe 0x00891ef0 ?GetVtbl_891ef0@exe_ak@@YAPAXXZ
void* GetVtbl_891ef0() { return (void*)0x00CC8734; }

// FUNCTION: SpinTires.exe 0x00891f00 ?NoopL@exe_ak@@YAXXZ
void NoopL() {}

// FUNCTION: SpinTires.exe 0x00891f10 ?SetVtbl_891f10@exe_ak@@YAXPAPAX@Z
void SetVtbl_891f10(void** p) { if (p) *p = (void*)0x00C10C6C; }

// FUNCTION: SpinTires.exe 0x00891f20 ?GetVtbl_891f20@exe_ak@@YAPAXXZ
void* GetVtbl_891f20() { return (void*)0x00C10C6C; }

// FUNCTION: SpinTires.exe 0x00891f30 ?SetVtbl_891f30@exe_ak@@YAXPAPAX@Z
void SetVtbl_891f30(void** p) { if (p) *p = (void*)0x00C10C78; }

// FUNCTION: SpinTires.exe 0x00891f40 ?GetVtbl_891f40@exe_ak@@YAPAXXZ
void* GetVtbl_891f40() { return (void*)0x00C10C78; }

// FUNCTION: SpinTires.exe 0x00891f50 ?SetVtbl_891f50@exe_ak@@YAXPAPAX@Z
void SetVtbl_891f50(void** p) { if (p) *p = (void*)0x00C10C84; }

// FUNCTION: SpinTires.exe 0x00891f60 ?GetVtbl_891f60@exe_ak@@YAPAXXZ
void* GetVtbl_891f60() { return (void*)0x00C10C84; }

// FUNCTION: SpinTires.exe 0x00891f70 ?SetVtbl_891f70@exe_ak@@YAXPAPAX@Z
void SetVtbl_891f70(void** p) { if (p) *p = (void*)0x00C10C60; }

// FUNCTION: SpinTires.exe 0x00891f80 ?GetVtbl_891f80@exe_ak@@YAPAXXZ
void* GetVtbl_891f80() { return (void*)0x00C10C60; }

// FUNCTION: SpinTires.exe 0x00891f90 ?SetVtbl_891f90@exe_ak@@YAXPAPAX@Z
void SetVtbl_891f90(void** p) { if (p) *p = (void*)0x00C10C54; }

// FUNCTION: SpinTires.exe 0x00891fa0 ?GetVtbl_891fa0@exe_ak@@YAPAXXZ
void* GetVtbl_891fa0() { return (void*)0x00C10C54; }

// FUNCTION: SpinTires.exe 0x00891fb0 ?NoopM@exe_ak@@YAXXZ
void NoopM() {}

// FUNCTION: SpinTires.exe 0x00891fc0 ?SetVtbl_891fc0@exe_ak@@YAXPAPAX@Z
void SetVtbl_891fc0(void** p) { if (p) *p = (void*)0x00C10C48; }

// FUNCTION: SpinTires.exe 0x00891fd0 ?GetVtbl_891fd0@exe_ak@@YAPAXXZ
void* GetVtbl_891fd0() { return (void*)0x00C10C48; }

// FUNCTION: SpinTires.exe 0x00892000 ?SetVtbl_892000@exe_ak@@YAXPAPAX@Z
void SetVtbl_892000(void** p) { if (p) *p = (void*)0x00C11C6C; }

// FUNCTION: SpinTires.exe 0x00892010 ?GetVtbl_892010@exe_ak@@YAPAXXZ
void* GetVtbl_892010() { return (void*)0x00C11C6C; }

// FUNCTION: SpinTires.exe 0x00892020 ?SetVtbl_892020@exe_ak@@YAXPAPAX@Z
void SetVtbl_892020(void** p) { if (p) *p = (void*)0x00C11C84; }

// FUNCTION: SpinTires.exe 0x00892030 ?GetVtbl_892030@exe_ak@@YAPAXXZ
void* GetVtbl_892030() { return (void*)0x00C11C84; }

// FUNCTION: SpinTires.exe 0x00892040 ?SetVtbl_892040@exe_ak@@YAXPAPAX@Z
void SetVtbl_892040(void** p) { if (p) *p = (void*)0x00C11C90; }

// FUNCTION: SpinTires.exe 0x00892050 ?GetVtbl_892050@exe_ak@@YAPAXXZ
void* GetVtbl_892050() { return (void*)0x00C11C90; }

// FUNCTION: SpinTires.exe 0x00892060 ?SetVtbl_892060@exe_ak@@YAXPAPAX@Z
void SetVtbl_892060(void** p) { if (p) *p = (void*)0x00C11C9C; }

// FUNCTION: SpinTires.exe 0x00892070 ?GetVtbl_892070@exe_ak@@YAPAXXZ
void* GetVtbl_892070() { return (void*)0x00C11C9C; }

// FUNCTION: SpinTires.exe 0x00892080 ?SetVtbl_892080@exe_ak@@YAXPAPAX@Z
void SetVtbl_892080(void** p) { if (p) *p = (void*)0x00C11CA8; }

// FUNCTION: SpinTires.exe 0x00892090 ?GetVtbl_892090@exe_ak@@YAPAXXZ
void* GetVtbl_892090() { return (void*)0x00C11CA8; }

// FUNCTION: SpinTires.exe 0x008920a0 ?NoopN@exe_ak@@YAXXZ
void NoopN() {}

// FUNCTION: SpinTires.exe 0x008920b0 ?SetVtbl_8920b0@exe_ak@@YAXPAPAX@Z
void SetVtbl_8920b0(void** p) { if (p) *p = (void*)0x00C11CB4; }

// FUNCTION: SpinTires.exe 0x008920c0 ?GetVtbl_8920c0@exe_ak@@YAPAXXZ
void* GetVtbl_8920c0() { return (void*)0x00C11CB4; }

// FUNCTION: SpinTires.exe 0x008920d0 ?NoopO@exe_ak@@YAXXZ
void NoopO() {}

// FUNCTION: SpinTires.exe 0x008920e0 ?NoopP@exe_ak@@YAXXZ
void NoopP() {}

// FUNCTION: SpinTires.exe 0x008920f0 ?SetVtbl_8920f0@exe_ak@@YAXPAPAX@Z
void SetVtbl_8920f0(void** p) { if (p) *p = (void*)0x00C11C78; }

// FUNCTION: SpinTires.exe 0x00892100 ?GetVtbl_892100@exe_ak@@YAPAXXZ
void* GetVtbl_892100() { return (void*)0x00C11C78; }

// FUNCTION: SpinTires.exe 0x00892110 ?SetVtbl_892110@exe_ak@@YAXPAPAX@Z
void SetVtbl_892110(void** p) { if (p) *p = (void*)0x00C11CC0; }

// FUNCTION: SpinTires.exe 0x00892120 ?GetVtbl_892120@exe_ak@@YAPAXXZ
void* GetVtbl_892120() { return (void*)0x00C11CC0; }

// FUNCTION: SpinTires.exe 0x00892130 ?SetVtbl_892130@exe_ak@@YAXPAPAX@Z
void SetVtbl_892130(void** p) { if (p) *p = (void*)0x00C10D40; }

// FUNCTION: SpinTires.exe 0x00892140 ?GetVtbl_892140@exe_ak@@YAPAXXZ
void* GetVtbl_892140() { return (void*)0x00C10D40; }


// --- batch 3 -------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008949f0 ?SetRet@VecA@exe_ak@@QAEPAU12@E@Z
VecA* VecA::SetRet(u8 v) {
    m_0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00894a00 ?Set@VecA@exe_ak@@QAEXE@Z
void VecA::Set(u8 v) {
    m_0 = v;
}

// FUNCTION: SpinTires.exe 0x00894a10 ??0VecA@exe_ak@@QAE@XZ
VecA::VecA() {
    m_0 = 0xFF;
}

// FUNCTION: SpinTires.exe 0x00894a20 ?SetAndMinus1@VecA@exe_ak@@QAEXE@Z
void VecA::SetAndMinus1(u8 v) {
    m_0 = v;
    m_4 = -1;
}

// FUNCTION: SpinTires.exe 0x00894a30 ?SetRet2@VecA@exe_ak@@QAEPAU12@E@Z
VecA* VecA::SetRet2(u8 v) {
    m_0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00894a40 ?Set2@VecA@exe_ak@@QAEXE@Z
void VecA::Set2(u8 v) {
    m_0 = v;
}

// FUNCTION: SpinTires.exe 0x00894a60 ?GetPlus20@VecA@exe_ak@@QAEHXZ
int VecA::GetPlus20() {
    return m_4 + 0x20;
}

// FUNCTION: SpinTires.exe 0x00894a70 ?GetScaled@VecA@exe_ak@@QAEHXZ
int VecA::GetScaled() {
    return m_4 * 4 + 0xC;
}

// FUNCTION: SpinTires.exe 0x00894b10 ??0VecB@exe_ak@@QAE@XZ
VecB::VecB() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
    m_c = 0xFF;
    m_d = 0xFF;
    m_10 = 0;
}

// FUNCTION: SpinTires.exe 0x00894bb0 ?Store8@VecC@exe_ak@@QAEXH@Z
void VecC::Store8(int v) {
    m_p->m_8 = v;
}

// FUNCTION: SpinTires.exe 0x00894d70 ?At@Vec80A@exe_ak@@QAEPAUElem80@2@H@Z
Elem80* Vec80A::At(int i) {
    return m_begin + i;
}

// FUNCTION: SpinTires.exe 0x00894d80 ?Last@Vec80B@exe_ak@@QAEPAUElem80@2@XZ
Elem80* Vec80B::Last() {
    return m_begin + (m_count - 1);
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00894d90 ?IsEmpty@BoolSink@exe_ak@@QAEXPAD@Z
void BoolSink::IsEmpty(char* out) {
    *out = (char)(m_4 == 0);
}

// FUNCTION: SpinTires.exe 0x00894dc0 ?At@Vec80C@exe_ak@@QAEPAUElem80@2@H@Z
Elem80* Vec80C::At(int i) {
    return m_begin + i;
}

// FUNCTION: SpinTires.exe 0x00894dd0 ?Get@IntGet4A@exe_ak@@QAEHXZ
int IntGet4A::Get() {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x00894da0 ??0ZeroA@exe_ak@@QAE@XZ size=23
ZeroA::ZeroA() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00894de0 ??0ZeroB@exe_ak@@QAE@XZ
ZeroB::ZeroB() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00894e20 ??0Triple31@exe_ak@@QAE@HHH@Z
Triple31::Triple31(int a, int b, int c) {
    m_0 = a;
    m_4 = b;
    m_8 = c | 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00894e50 ??0ZeroC@exe_ak@@QAE@XZ
ZeroC::ZeroC() {
    m_0 = 0;
}

// FUNCTION: SpinTires.exe 0x00894e60 ?AddE@exe_ak@@YAHHH@Z
int AddE(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00894e90 ?At@Vec80D@exe_ak@@QAEPAUElem80@2@H@Z
Elem80* Vec80D::At(int i) {
    return m_begin + i;
}

// FUNCTION: SpinTires.exe 0x00894ea0 ?Get@IntGetCA@exe_ak@@QAEHXZ
int IntGetCA::Get() {
    return m_c;
}

// FUNCTION: SpinTires.exe 0x00894eb0 ??0ZeroD@exe_ak@@QAE@XZ
ZeroD::ZeroD() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00894ed0 ??0ZeroE@exe_ak@@QAE@XZ
ZeroE::ZeroE() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00894ef0 ?Sub@Sub4B@exe_ak@@QAEXH@Z
void Sub4B::Sub(int v) {
    m_4 -= v;
}

// FUNCTION: SpinTires.exe 0x00889510 ??0ZeroF@exe_ak@@QAE@XZ
ZeroF::ZeroF() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00889860 ?At@Vec80E@exe_ak@@QAEPAUElem48@2@HH@Z
Elem48* Vec80E::At(int i, int unused) {
    (void)unused;
    return m_begin + i;
}

// FUNCTION: SpinTires.exe 0x008921e0 ?SetVtbl_8921e0@exe_ak@@YAXPAPAX@Z
void SetVtbl_8921e0(void** p) { if (p) *p = (void*)0x00C11CCC; }

// FUNCTION: SpinTires.exe 0x008921f0 ?GetVtbl_8921f0@exe_ak@@YAPAXXZ
void* GetVtbl_8921f0() { return (void*)0x00C11CCC; }

// --- batch 4 -------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00892200 ?GetThis@SelfD@exe_ak@@QAEPAU12@XZ
SelfD* SelfD::GetThis() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00892210 ?GetThis@SelfE@exe_ak@@QAEPAU12@XZ
SelfE* SelfE::GetThis() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00892220 ?GetThis@SelfF@exe_ak@@QAEPAU12@XZ
SelfF* SelfF::GetThis() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00892230 ?Keep@RetThisA@exe_ak@@QAEPAU12@H@Z
RetThisA* RetThisA::Keep(int v) {
    (void)v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00892240 ?Keep@RetThisB@exe_ak@@QAEPAU12@H@Z
RetThisB* RetThisB::Keep(int v) {
    (void)v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00892250 ?Keep@RetThisC@exe_ak@@QAEPAU12@H@Z
RetThisC* RetThisC::Keep(int v) {
    (void)v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00892260 ?Keep@RetThisD@exe_ak@@QAEPAU12@H@Z
RetThisD* RetThisD::Keep(int v) {
    (void)v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00892270 ?NoopQ@exe_ak@@YAXXZ
void NoopQ() {}

// FUNCTION: SpinTires.exe 0x00892280 ?NoopR@exe_ak@@YAXXZ
void NoopR() {}

// FUNCTION: SpinTires.exe 0x00892290 ?NoopS@exe_ak@@YAXXZ
void NoopS() {}

// FUNCTION: SpinTires.exe 0x008922a0 ?GetCount@FlagG@exe_ak@@QBEHXZ
int FlagG::GetCount() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008922d0 ?GetCount@FlagH@exe_ak@@QBEHXZ
int FlagH::GetCount() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00892300 ?GetCount@FlagI@exe_ak@@QBEHXZ
int FlagI::GetCount() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00889480 ??0ZeroG@exe_ak@@QAE@XZ
ZeroG::ZeroG() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008894a0 ??0ZeroH@exe_ak@@QAE@XZ
ZeroH::ZeroH() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
}

// --- batch 5 -------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00891e80 ?FwdA@exe_ak@@YAXPAUFwdObj@1@@Z
void FwdA(FwdObj* p) {
    p->Slot(0);
}

// FUNCTION: SpinTires.exe 0x00891eb0 ?FwdB@exe_ak@@YAXPAUFwdObj@1@@Z
void FwdB(FwdObj* p) {
    p->Slot(0);
}

// FUNCTION: SpinTires.exe 0x00892330 ?NoopT@exe_ak@@YAXXZ
void NoopT() {}

// FUNCTION: SpinTires.exe 0x00892360 ?Keep@RetThisE@exe_ak@@QAEPAU12@H@Z
RetThisE* RetThisE::Keep(int v) { (void)v; return this; }

// FUNCTION: SpinTires.exe 0x00892370 ??0VbA@exe_ak@@QAE@H@Z
VbA::VbA(int v) { (void)v; m_vtbl = (void*)0x00C10C48; }

// FUNCTION: SpinTires.exe 0x00892380 ??0VbB@exe_ak@@QAE@H@Z
VbB::VbB(int v) { (void)v; m_vtbl = (void*)0x00C10C54; }

// FUNCTION: SpinTires.exe 0x00892390 ??0VbC@exe_ak@@QAE@H@Z
VbC::VbC(int v) { (void)v; m_vtbl = (void*)0x00C10C60; }

// FUNCTION: SpinTires.exe 0x008923a0 ??0VbD@exe_ak@@QAE@H@Z
VbD::VbD(int v) { (void)v; m_vtbl = (void*)0x00C10C6C; }

// FUNCTION: SpinTires.exe 0x008923b0 ??0VbE@exe_ak@@QAE@H@Z
VbE::VbE(int v) { (void)v; m_vtbl = (void*)0x00C10C78; }

// FUNCTION: SpinTires.exe 0x008923c0 ??0VbF@exe_ak@@QAE@H@Z
VbF::VbF(int v) { (void)v; m_vtbl = (void*)0x00C10C84; }

// FUNCTION: SpinTires.exe 0x008923d0 ?Keep@RetThisF@exe_ak@@QAEPAU12@H@Z
RetThisF* RetThisF::Keep(int v) { (void)v; return this; }

// FUNCTION: SpinTires.exe 0x00892430 ?Keep@RetThisG@exe_ak@@QAEPAU12@H@Z
RetThisG* RetThisG::Keep(int v) { (void)v; return this; }

// FUNCTION: SpinTires.exe 0x00892440 ?Keep@RetThisH@exe_ak@@QAEPAU12@H@Z
RetThisH* RetThisH::Keep(int v) { (void)v; return this; }

// FUNCTION: SpinTires.exe 0x00892450 ?Keep@RetThisI@exe_ak@@QAEPAU12@H@Z
RetThisI* RetThisI::Keep(int v) { (void)v; return this; }

// FUNCTION: SpinTires.exe 0x00892460 ?Clear@ClearE@exe_ak@@QAEXXZ
void ClearE::Clear() {
    m_4 = 0;
}

// --- batch 6: newly claimed standard-ABI leaves ---------------------------

// `ret`-only no-ops.
// FUNCTION: SpinTires.exe 0x008874e0 ?NoopU@exe_ak@@YAXXZ
void NoopU() {}
// FUNCTION: SpinTires.exe 0x008874f0 ?NoopV@exe_ak@@YAXXZ
void NoopV() {}
// FUNCTION: SpinTires.exe 0x00889850 ?NoopW@exe_ak@@YAXXZ
void NoopW() {}
// FUNCTION: SpinTires.exe 0x00891bf0 ?NoopX@exe_ak@@YAXXZ
void NoopX() {}
// FUNCTION: SpinTires.exe 0x00891c60 ?NoopY@exe_ak@@YAXXZ
void NoopY() {}
// FUNCTION: SpinTires.exe 0x00891cc0 ?NoopZ@exe_ak@@YAXXZ
void NoopZ() {}
// FUNCTION: SpinTires.exe 0x00891e30 ?NoopAA@exe_ak@@YAXXZ
void NoopAA() {}
// FUNCTION: SpinTires.exe 0x00894e40 ?NoopAB@exe_ak@@YAXXZ
void NoopAB() {}

// Returns its second stack argument: `mov eax,[esp+8]; ret`.
// FUNCTION: SpinTires.exe 0x00891ae0 ?RetArgA@exe_ak@@YAHHH@Z
int RetArgA(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x00891b00 ?RetArgB@exe_ak@@YAHHH@Z
int RetArgB(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x00891b10 ?RetArgC@exe_ak@@YAHHH@Z
int RetArgC(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x00891b20 ?RetArgD@exe_ak@@YAHHH@Z
int RetArgD(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x00891b30 ?RetArgE@exe_ak@@YAHHH@Z
int RetArgE(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x00891b40 ?RetArgF@exe_ak@@YAHHH@Z
int RetArgF(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x00891b50 ?RetArgG@exe_ak@@YAHHH@Z
int RetArgG(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x00891b60 ?RetArgH@exe_ak@@YAHHH@Z
int RetArgH(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x00891b70 ?RetArgI@exe_ak@@YAHHH@Z
int RetArgI(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x00891b80 ?RetArgJ@exe_ak@@YAHHH@Z
int RetArgJ(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x00891b90 ?RetArgK@exe_ak@@YAHHH@Z
int RetArgK(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x00891ba0 ?RetArgL@exe_ak@@YAHHH@Z
int RetArgL(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x00891bb0 ?RetArgM@exe_ak@@YAHHH@Z
int RetArgM(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x00891bc0 ?RetArgN@exe_ak@@YAHHH@Z
int RetArgN(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x00891bd0 ?RetArgO@exe_ak@@YAHHH@Z
int RetArgO(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x00891be0 ?RetArgP@exe_ak@@YAHHH@Z
int RetArgP(int a, int b) { (void)a; return b; }

// Constant-address returners: `mov eax,imm32; ret`.
// FUNCTION: SpinTires.exe 0x00891c10 ?GetPtr_891c10@exe_ak@@YAPAXXZ
void* GetPtr_891c10() { return (void*)0x00CC811C; }
// FUNCTION: SpinTires.exe 0x00891c30 ?GetPtr_891c30@exe_ak@@YAPAXXZ
void* GetPtr_891c30() { return (void*)0x00CC8164; }
// FUNCTION: SpinTires.exe 0x00891c50 ?GetPtr_891c50@exe_ak@@YAPAXXZ
void* GetPtr_891c50() { return (void*)0x00CC81AC; }
// FUNCTION: SpinTires.exe 0x00891c70 ?GetPtr_891c70@exe_ak@@YAPAXXZ
void* GetPtr_891c70() { return (void*)0x00CC81F4; }
// FUNCTION: SpinTires.exe 0x00891c90 ?GetPtr_891c90@exe_ak@@YAPAXXZ
void* GetPtr_891c90() { return (void*)0x00CC8224; }
// FUNCTION: SpinTires.exe 0x00891cb0 ?GetPtr_891cb0@exe_ak@@YAPAXXZ
void* GetPtr_891cb0() { return (void*)0x00CC826C; }
// FUNCTION: SpinTires.exe 0x00891cd0 ?GetPtr_891cd0@exe_ak@@YAPAXXZ
void* GetPtr_891cd0() { return (void*)0x00CC82B4; }
// FUNCTION: SpinTires.exe 0x00891ce0 ?GetPtr_891ce0@exe_ak@@YAPAXXZ
void* GetPtr_891ce0() { return (void*)0x00CC82E4; }
// FUNCTION: SpinTires.exe 0x00891d00 ?GetPtr_891d00@exe_ak@@YAPAXXZ
void* GetPtr_891d00() { return (void*)0x00CC8314; }
// FUNCTION: SpinTires.exe 0x00891d10 ?GetPtr_891d10@exe_ak@@YAPAXXZ
void* GetPtr_891d10() { return (void*)0x00CC835C; }
// FUNCTION: SpinTires.exe 0x00891d20 ?GetPtr_891d20@exe_ak@@YAPAXXZ
void* GetPtr_891d20() { return (void*)0x00CC838C; }
// FUNCTION: SpinTires.exe 0x00891d40 ?GetPtr_891d40@exe_ak@@YAPAXXZ
void* GetPtr_891d40() { return (void*)0x00CC83BC; }
// FUNCTION: SpinTires.exe 0x00891d60 ?GetPtr_891d60@exe_ak@@YAPAXXZ
void* GetPtr_891d60() { return (void*)0x00CC8404; }
// FUNCTION: SpinTires.exe 0x00891d80 ?GetPtr_891d80@exe_ak@@YAPAXXZ
void* GetPtr_891d80() { return (void*)0x00CC844C; }
// FUNCTION: SpinTires.exe 0x00891da0 ?GetPtr_891da0@exe_ak@@YAPAXXZ
void* GetPtr_891da0() { return (void*)0x00CC8494; }
// FUNCTION: SpinTires.exe 0x00891dc0 ?GetPtr_891dc0@exe_ak@@YAPAXXZ
void* GetPtr_891dc0() { return (void*)0x00CC84DC; }
// FUNCTION: SpinTires.exe 0x00891de0 ?GetPtr_891de0@exe_ak@@YAPAXXZ
void* GetPtr_891de0() { return (void*)0x00CC8524; }
// FUNCTION: SpinTires.exe 0x00891e00 ?GetPtr_891e00@exe_ak@@YAPAXXZ
void* GetPtr_891e00() { return (void*)0x00CC856C; }
// FUNCTION: SpinTires.exe 0x00891e20 ?GetPtr_891e20@exe_ak@@YAPAXXZ
void* GetPtr_891e20() { return (void*)0x00CC85B4; }
// FUNCTION: SpinTires.exe 0x00891e40 ?GetPtr_891e40@exe_ak@@YAPAXXZ
void* GetPtr_891e40() { return (void*)0x00CC85FC; }
// FUNCTION: SpinTires.exe 0x00891e60 ?GetPtr_891e60@exe_ak@@YAPAXXZ
void* GetPtr_891e60() { return (void*)0x00CC862C; }
// FUNCTION: SpinTires.exe 0x00891e70 ?GetPtr_891e70@exe_ak@@YAPAXXZ
void* GetPtr_891e70() { return (void*)0x00CC8674; }
// FUNCTION: SpinTires.exe 0x0089c940 ?GetInt_89c940@exe_ak@@YAHXZ
int GetInt_89c940() { return 0x1C; }
// FUNCTION: SpinTires.exe 0x0089faf0 ?GetInt_89faf0@exe_ak@@YAHXZ
int GetInt_89faf0() { return 0x1C; }
// FUNCTION: SpinTires.exe 0x0089fb00 ?GetInt_89fb00@exe_ak@@YAHXZ
int GetInt_89fb00() { return 0x50; }
// FUNCTION: SpinTires.exe 0x0089fb10 ?GetInt_89fb10@exe_ak@@YAHXZ
int GetInt_89fb10() { return 0x50; }

// Virtual slot-0 dispatchers: `p->Slot0(0)`.
struct DispatchObj {
    virtual void Slot0(int v);
};
// FUNCTION: SpinTires.exe 0x00891c00 ?Dispatch_891c00@exe_ak@@YAXPAUDispatchObj@1@@Z
void Dispatch_891c00(DispatchObj* o) { o->Slot0(0); }
// FUNCTION: SpinTires.exe 0x00891c20 ?Dispatch_891c20@exe_ak@@YAXPAUDispatchObj@1@@Z
void Dispatch_891c20(DispatchObj* o) { o->Slot0(0); }
// FUNCTION: SpinTires.exe 0x00891c40 ?Dispatch_891c40@exe_ak@@YAXPAUDispatchObj@1@@Z
void Dispatch_891c40(DispatchObj* o) { o->Slot0(0); }
// FUNCTION: SpinTires.exe 0x00891c80 ?Dispatch_891c80@exe_ak@@YAXPAUDispatchObj@1@@Z
void Dispatch_891c80(DispatchObj* o) { o->Slot0(0); }
// FUNCTION: SpinTires.exe 0x00891ca0 ?Dispatch_891ca0@exe_ak@@YAXPAUDispatchObj@1@@Z
void Dispatch_891ca0(DispatchObj* o) { o->Slot0(0); }
// FUNCTION: SpinTires.exe 0x00891cf0 ?Dispatch_891cf0@exe_ak@@YAXPAUDispatchObj@1@@Z
void Dispatch_891cf0(DispatchObj* o) { o->Slot0(0); }
// FUNCTION: SpinTires.exe 0x00891d30 ?Dispatch_891d30@exe_ak@@YAXPAUDispatchObj@1@@Z
void Dispatch_891d30(DispatchObj* o) { o->Slot0(0); }
// FUNCTION: SpinTires.exe 0x00891d50 ?Dispatch_891d50@exe_ak@@YAXPAUDispatchObj@1@@Z
void Dispatch_891d50(DispatchObj* o) { o->Slot0(0); }
// FUNCTION: SpinTires.exe 0x00891d70 ?Dispatch_891d70@exe_ak@@YAXPAUDispatchObj@1@@Z
void Dispatch_891d70(DispatchObj* o) { o->Slot0(0); }
// FUNCTION: SpinTires.exe 0x00891d90 ?Dispatch_891d90@exe_ak@@YAXPAUDispatchObj@1@@Z
void Dispatch_891d90(DispatchObj* o) { o->Slot0(0); }
// FUNCTION: SpinTires.exe 0x00891db0 ?Dispatch_891db0@exe_ak@@YAXPAUDispatchObj@1@@Z
void Dispatch_891db0(DispatchObj* o) { o->Slot0(0); }
// FUNCTION: SpinTires.exe 0x00891dd0 ?Dispatch_891dd0@exe_ak@@YAXPAUDispatchObj@1@@Z
void Dispatch_891dd0(DispatchObj* o) { o->Slot0(0); }
// FUNCTION: SpinTires.exe 0x00891df0 ?Dispatch_891df0@exe_ak@@YAXPAUDispatchObj@1@@Z
void Dispatch_891df0(DispatchObj* o) { o->Slot0(0); }
// FUNCTION: SpinTires.exe 0x00891e10 ?Dispatch_891e10@exe_ak@@YAXPAUDispatchObj@1@@Z
void Dispatch_891e10(DispatchObj* o) { o->Slot0(0); }
// FUNCTION: SpinTires.exe 0x00891e50 ?Dispatch_891e50@exe_ak@@YAXPAUDispatchObj@1@@Z
void Dispatch_891e50(DispatchObj* o) { o->Slot0(0); }

// Vtable installers: `this->vtbl = <addr>; ret 4` (one stack arg).
#define AK_VT_INSTALL(cls, addr)                                              \
    struct cls {                                                              \
        void* m_vtbl;                                                         \
        cls(int v);                                                           \
    };                                                                        \
    cls::cls(int v) {                                                         \
        (void)v;                                                              \
        m_vtbl = (void*)(addr);                                                \
    }

// FUNCTION: SpinTires.exe 0x00892630 ??0Vt_892630@exe_ak@@QAE@H@Z
AK_VT_INSTALL(Vt_892630, 0x00C11C6C);
// FUNCTION: SpinTires.exe 0x00892820 ??0Vt_892820@exe_ak@@QAE@H@Z
AK_VT_INSTALL(Vt_892820, 0x00C11C78);
// FUNCTION: SpinTires.exe 0x00892860 ??0Vt_892860@exe_ak@@QAE@H@Z
AK_VT_INSTALL(Vt_892860, 0x00C11C84);
// FUNCTION: SpinTires.exe 0x008928f0 ??0Vt_8928f0@exe_ak@@QAE@H@Z
AK_VT_INSTALL(Vt_8928f0, 0x00C11C90);
// FUNCTION: SpinTires.exe 0x008929e0 ??0Vt_8929e0@exe_ak@@QAE@H@Z
AK_VT_INSTALL(Vt_8929e0, 0x00C11C9C);
// FUNCTION: SpinTires.exe 0x00892a70 ??0Vt_892a70@exe_ak@@QAE@H@Z
AK_VT_INSTALL(Vt_892a70, 0x00C11CA8);
// FUNCTION: SpinTires.exe 0x00892bd0 ??0Vt_892bd0@exe_ak@@QAE@H@Z
AK_VT_INSTALL(Vt_892bd0, 0x00C11CB4);
// FUNCTION: SpinTires.exe 0x00892c60 ??0Vt_892c60@exe_ak@@QAE@H@Z
AK_VT_INSTALL(Vt_892c60, 0x00C11CC0);
// FUNCTION: SpinTires.exe 0x00892cf0 ??0Vt_892cf0@exe_ak@@QAE@H@Z
AK_VT_INSTALL(Vt_892cf0, 0x00C10D40);
// FUNCTION: SpinTires.exe 0x00893230 ??0Vt_893230@exe_ak@@QAE@H@Z
AK_VT_INSTALL(Vt_893230, 0x00C11CCC);

// `this`-returning stubs that ignore one stack argument.
struct KeepThisA {
    KeepThisA* KeepA(int v);
    KeepThisA* KeepB(int v);
    KeepThisA* KeepC(int v);
};
// FUNCTION: SpinTires.exe 0x00892780 ?KeepA@KeepThisA@exe_ak@@QAEPAU12@H@Z
KeepThisA* KeepThisA::KeepA(int v) { (void)v; return this; }
// FUNCTION: SpinTires.exe 0x00892790 ?KeepB@KeepThisA@exe_ak@@QAEPAU12@H@Z
KeepThisA* KeepThisA::KeepB(int v) { (void)v; return this; }
// FUNCTION: SpinTires.exe 0x00892b40 ?KeepC@KeepThisA@exe_ak@@QAEPAU12@H@Z
KeepThisA* KeepThisA::KeepC(int v) { (void)v; return this; }

// `this`-returning identity stubs.
struct SelfX {
    SelfX* GetA();
    SelfX* GetB();
};
// FUNCTION: SpinTires.exe 0x0089a460 ?GetA@SelfX@exe_ak@@QAEPAU12@XZ
SelfX* SelfX::GetA() { return this; }
// FUNCTION: SpinTires.exe 0x0089a4b0 ?GetB@SelfX@exe_ak@@QAEPAU12@XZ
SelfX* SelfX::GetB() { return this; }

// Ctor zeroing three fields (third = 0x80000000).
struct Ctor3 {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    Ctor3();
};
// FUNCTION: SpinTires.exe 0x0088bbb0 ??0Ctor3@exe_ak@@QAE@XZ
Ctor3::Ctor3() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
}

// Single-field getters.
struct GetF0 {
    s32 m_0;
    int Get0();
};
struct GetF0B {
    s32 m_0;
    int Get();
};
struct GetF4C {
    u8 m_pad[0x4C];
    s32 m_4C;
    int Get4C();
};
DECOMP_OFFSET_ASSERT(GetF4C, m_4C, 0x4C);
// FUNCTION: SpinTires.exe 0x00889530 ?Get0@GetF0@exe_ak@@QAEHXZ
int GetF0::Get0() { return m_0; }
// FUNCTION: SpinTires.exe 0x0089b080 ?Get@GetF0B@exe_ak@@QAEHXZ
int GetF0B::Get() { return m_0; }
// FUNCTION: SpinTires.exe 0x0089a680 ?Get4C@GetF4C@exe_ak@@QAEHXZ
int GetF4C::Get4C() { return m_4C; }

// Float store through a pointer argument.
struct FloatAt1C {
    u8 m_pad[0x1C];
    float m_1C;
    void Set(float* p);
};
// FUNCTION: SpinTires.exe 0x0089a4f0 ?Set@FloatAt1C@exe_ak@@QAEXPAM@Z
void FloatAt1C::Set(float* p) { m_1C = *p; }

// Three-argument init returning this: `m_8 = c | 0x80000000`.
struct TripleInit {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    TripleInit* Init(int a, int b, int c);
};
// FUNCTION: SpinTires.exe 0x00894f40 ?Init@TripleInit@exe_ak@@QAEPAU12@HHH@Z
TripleInit* TripleInit::Init(int a, int b, int c) {
    m_0 = a;
    m_4 = b;
    m_8 = c | 0x80000000;
    return this;
}

// x87 wrappers around _CIsqrt.
// FUNCTION: SpinTires.exe 0x00887520 ?SqrtA@exe_ak@@YAMM@Z
float SqrtA(float x) { return sqrtf(x); }
// FUNCTION: SpinTires.exe 0x00893850 ?SqrtB@exe_ak@@YAMM@Z
float SqrtB(float x) { return sqrtf(x); }
// FUNCTION: SpinTires.exe 0x00895990 ?SqrtC@exe_ak@@YAMM@Z
float SqrtC(float x) { return sqrtf(x); }
// FUNCTION: SpinTires.exe 0x0089a800 ?SqrtD@exe_ak@@YAMM@Z
float SqrtD(float x) { return sqrtf(x); }
// FUNCTION: SpinTires.exe 0x0089b090 ?SqrtE@exe_ak@@YAMM@Z
float SqrtE(float x) { return sqrtf(x); }
// FUNCTION: SpinTires.exe 0x0089bd70 ?SqrtF@exe_ak@@YAMM@Z
float SqrtF(float x) { return sqrtf(x); }
// FUNCTION: SpinTires.exe 0x00887540 ?InvSqrtA@exe_ak@@YAMM@Z
float InvSqrtA(float x) { return 1.0f / sqrtf(x); }
// FUNCTION: SpinTires.exe 0x00893870 ?InvSqrtB@exe_ak@@YAMM@Z
float InvSqrtB(float x) { return 1.0f / sqrtf(x); }
// FUNCTION: SpinTires.exe 0x008959b0 ?InvSqrtC@exe_ak@@YAMM@Z
float InvSqrtC(float x) { return 1.0f / sqrtf(x); }
// FUNCTION: SpinTires.exe 0x0089a820 ?InvSqrtD@exe_ak@@YAMM@Z
float InvSqrtD(float x) { return 1.0f / sqrtf(x); }
// FUNCTION: SpinTires.exe 0x0089b0b0 ?InvSqrtE@exe_ak@@YAMM@Z
float InvSqrtE(float x) { return 1.0f / sqrtf(x); }
// FUNCTION: SpinTires.exe 0x0089bd90 ?InvSqrtF@exe_ak@@YAMM@Z
float InvSqrtF(float x) { return 1.0f / sqrtf(x); }
// FUNCTION: SpinTires.exe 0x008959d0 ?AbsA@exe_ak@@YAMM@Z
float AbsA(float x) { return fabsf(x); }

// 52-byte record assignment returning this.
struct Rec52 {
    s32 m_0;  s32 m_4;  s32 m_8;  s32 m_C;  s32 m_10; s32 m_14; s32 m_18;
    s32 m_1C; s32 m_20; s32 m_24; s32 m_28; s32 m_2C; s32 m_30;
    Rec52* Assign(Rec52* in);
};
// FUNCTION: SpinTires.exe 0x008880d0 ?Assign@Rec52@exe_ak@@QAEPAU12@PAU12@@Z
Rec52* Rec52::Assign(Rec52* in) {
    m_0 = in->m_0;   m_4 = in->m_4;   m_8 = in->m_8;   m_C = in->m_C;
    m_10 = in->m_10; m_14 = in->m_14; m_18 = in->m_18; m_1C = in->m_1C;
    m_20 = in->m_20; m_24 = in->m_24; m_28 = in->m_28; m_2C = in->m_2C;
    m_30 = in->m_30;
    return this;
}

// 32-byte record copies (two 16-byte blocks).
struct Vec4 {
    s32 m[4];
};
struct Rec32A {
    Vec4 m_a;
    Vec4 m_b;
    void CopyTo(Rec32A* out) const;
};
struct Rec32B {
    Vec4 m_a;
    Vec4 m_b;
    void CopyFrom(Rec32B* in);
};
// FUNCTION: SpinTires.exe 0x00889370 ?CopyTo@Rec32A@exe_ak@@QBEXPAU12@@Z
void Rec32A::CopyTo(Rec32A* out) const {
    out->m_a = m_a;
    out->m_b = m_b;
}
// FUNCTION: SpinTires.exe 0x008893b0 ?CopyFrom@Rec32B@exe_ak@@QAEXPAU12@@Z
void Rec32B::CopyFrom(Rec32B* in) {
    m_a = in->m_a;
    m_b = in->m_b;
}

// Two 16-byte blocks copied into this: ret 8.
struct Pair16 {
    Vec4 m_a;
    Vec4 m_b;
    Pair16* Set(Vec4* a, Vec4* b);
};
// FUNCTION: SpinTires.exe 0x0089a470 ?Set@Pair16@exe_ak@@QAEPAU12@PAUVec4@2@0@Z
Pair16* Pair16::Set(Vec4* a, Vec4* b) {
    m_a = *a;
    m_b = *b;
    return this;
}

// Record ctor installing a vtable and initialising two flag words.
struct C11 {
    void* m_vtbl;       // +0x00
    u16 m_4;            // +0x04
    u16 m_6;            // +0x06
    s32 m_8;            // +0x08
    s32 m_C;            // +0x0C
    s32 m_10;           // +0x10
    s32 m_14;           // +0x14
    s32 m_18;           // +0x18
    s32 m_1C;           // +0x1C
    C11();
};
DECOMP_OFFSET_ASSERT(C11, m_6, 0x06);
DECOMP_OFFSET_ASSERT(C11, m_8, 0x08);
DECOMP_OFFSET_ASSERT(C11, m_1C, 0x1C);
// Residue (register/schedule): target `mov dword ptr [eax],0xc11ccc` is scheduled
// right after the +0x6 word store; base delays it past the zero-register setup.
// FUNCTION: SpinTires.exe 0x00895410 ??0C11@exe_ak@@QAE@XZ
C11::C11() {
    m_vtbl = (void*)0x00C11CCC;
    m_6 = 1;
    m_8 = 0;
    m_C = 0;
    m_10 = 0x80000000;
    m_14 = 0;
    m_18 = 0;
    m_1C = 0x80000000;
}

// Shape record: 3-dword header + tag + float/block tail.
struct Vec3i {
    s32 m[3];
};
struct Shape {
    s32 m_0;  s32 m_4;  s32 m_8;  s32 m_C;
    float m_10; float m_14; float m_18; float m_1C;
    s32 m_20; s32 m_24; s32 m_28;
    union {
        s32 m_2Ci;
        float m_2Cf;
    };
    Vec3i* Init1(Vec3i* p, float* q);
    void Init2(Vec3i* p, Vec4* q, float* r, float* s);
    void Init3(Vec3i* p, float* q, float* r);
    void Init4(Vec3i* p, float* q, float* r, float* s);
    void Init5(Vec3i* p, Vec4* q, float* r, float* s);
};
// FUNCTION: SpinTires.exe 0x0089a500 ?Init1@Shape@exe_ak@@QAEPAUVec3i@2@PAU32@PAM@Z
Vec3i* Shape::Init1(Vec3i* p, float* q) {
    m_0 = p->m[0];
    m_4 = p->m[1];
    m_8 = p->m[2];
    m_C = 0x3F000001;
    m_1C = *q;
    return p;
}
// Residue (register/schedule, invariant across 8 hoisted-local / statement-order
// spellings): first differing instruction at +0x0e is target
// `mov edx,[eax+0x8]; mov eax,[esp+0xc]; mov [ecx+0x8],edx` (delayed store,
// early r load) vs base `mov eax,[eax+0x8]; mov edx,[esp+0x10]`.
// FUNCTION: SpinTires.exe 0x0089a530 ?Init2@Shape@exe_ak@@QAEXPAUVec3i@2@PAUVec4@2@PAM2@Z
void Shape::Init2(Vec3i* p, Vec4* q, float* r, float* s) {
    m_0 = p->m[0];
    m_4 = p->m[1];
    m_8 = p->m[2];
    m_C = 0x3F000002;
    m_10 = r[0];
    m_14 = r[1];
    m_18 = r[2];
    m_1C = *s;
    m_20 = q->m[0];
    m_24 = q->m[1];
    m_28 = q->m[2];
    m_2Ci = q->m[3];
}
// Residue (LTCG-ABI/register-schedule): target loads the third header dword into
// edx (`mov edx,[eax+0x8]`) and then loads the float-triple pointer into eax;
// single-TU base reuses eax for the third dword and loads the pointers in reverse.
// FUNCTION: SpinTires.exe 0x0089a590 ?Init3@Shape@exe_ak@@QAEXPAUVec3i@2@PAM1@Z
void Shape::Init3(Vec3i* p, float* q, float* r) {
    m_0 = p->m[0];
    m_4 = p->m[1];
    m_8 = p->m[2];
    m_C = 0x3F000003;
    m_10 = q[0];
    m_14 = q[1];
    m_18 = q[2];
    m_1C = *r;
}
// Residue (register/schedule): target keeps the header pointer in eax and uses
// edx for the third dword copy (`mov edx,[eax+0x8]`); base reuses eax.
// FUNCTION: SpinTires.exe 0x0089a5d0 ?Init4@Shape@exe_ak@@QAEXPAUVec3i@2@PAM11@Z
void Shape::Init4(Vec3i* p, float* q, float* r, float* s) {
    m_0 = p->m[0];
    m_4 = p->m[1];
    m_8 = p->m[2];
    m_C = 0x3F000004;
    m_10 = q[0];
    m_14 = q[1];
    m_18 = q[2];
    m_1C = *s;
    m_2Cf = *r;
}
// Residue (LTCG-ABI/register-schedule): same 4-instruction load-order permutation
// as Init2 (`mov edx,[eax+0x8]` vs `mov eax,[eax+0x8]` at +0x0e).
// FUNCTION: SpinTires.exe 0x0089a620 ?Init5@Shape@exe_ak@@QAEXPAUVec3i@2@PAUVec4@2@PAM2@Z
void Shape::Init5(Vec3i* p, Vec4* q, float* r, float* s) {
    m_0 = p->m[0];
    m_4 = p->m[1];
    m_8 = p->m[2];
    m_C = 0x3F000005;
    m_10 = r[0];
    m_14 = r[1];
    m_18 = r[2];
    m_1C = *s;
    m_20 = q->m[0];
    m_24 = q->m[1];
    m_28 = q->m[2];
    m_2Ci = q->m[3];
}

// Release helpers: free the payload through FUN_005953e0 then null the field.
extern "C" void __fastcall FUN_005953e0(void* p);
struct Handle {
    void* m_p;
    void Release();
    void Release2();
};
// FUNCTION: SpinTires.exe 0x00892340 ?Release@Handle@exe_ak@@QAEXXZ
void Handle::Release() {
    if (m_p)
        FUN_005953e0(m_p);
    m_p = 0;
}
// FUNCTION: SpinTires.exe 0x00892410 ?Release2@Handle@exe_ak@@QAEXXZ
void Handle::Release2() {
    if (m_p)
        FUN_005953e0(m_p);
    m_p = 0;
}
// FUNCTION: SpinTires.exe 0x00891fe0 ?ReleaseHandle@exe_ak@@YAXPAUHandle@1@@Z
void ReleaseHandle(Handle* h) {
    if (h->m_p)
        FUN_005953e0(h->m_p);
    h->m_p = 0;
}

// Vector reserve/push template: 16-byte elements in an embedded vector at +0x48.
extern "C" void* __cdecl FUN_005973d0(void* alloc, void* vec, unsigned need, unsigned elemSize);
struct Elem16b {
    s32 m[4];
};
struct Vec16 {
    Elem16b* m_begin;   // +0x00
    s32 m_count;        // +0x04
    s32 m_capFlags;     // +0x08
    void Reserve(s32 need) {
        s32 cap = m_capFlags & 0x3FFFFFFF;
        if (cap < need) {
            s32 newCap = cap * 2;
            if (need >= newCap)
                newCap = need;
            FUN_005973d0((void*)0x00C9D034, this, newCap, 0x10);
        }
    }
};
struct OuterV {
    u8 m_pad[0x48];
    Vec16 m_v;
    Elem16b* Push2();
    Elem16b* Push3();
    Elem16b* Push2b();
    Elem16b* Push3b();
    Elem16b* Push3c();
};
// FUNCTION: SpinTires.exe 0x0089a6c0 ?Push2@OuterV@exe_ak@@QAEPAUElem16b@2@XZ
// RELOC: 0x29 REL32 FUN_005973d0
Elem16b* OuterV::Push2() {
    Vec16* v = &m_v;
    s32 old = v->m_count;
    v->Reserve(old + 2);
    v->m_count += 2;
    return &v->m_begin[old];
}
// FUNCTION: SpinTires.exe 0x0089a700 ?Push3@OuterV@exe_ak@@QAEPAUElem16b@2@XZ
// RELOC: 0x29 REL32 FUN_005973d0
Elem16b* OuterV::Push3() {
    Vec16* v = &m_v;
    s32 old = v->m_count;
    v->Reserve(old + 3);
    v->m_count += 3;
    return &v->m_begin[old];
}
// FUNCTION: SpinTires.exe 0x0089a740 ?Push2b@OuterV@exe_ak@@QAEPAUElem16b@2@XZ
// RELOC: 0x29 REL32 FUN_005973d0
Elem16b* OuterV::Push2b() {
    Vec16* v = &m_v;
    s32 old = v->m_count;
    v->Reserve(old + 2);
    v->m_count += 2;
    return &v->m_begin[old];
}
// FUNCTION: SpinTires.exe 0x0089a780 ?Push3b@OuterV@exe_ak@@QAEPAUElem16b@2@XZ
// RELOC: 0x29 REL32 FUN_005973d0
Elem16b* OuterV::Push3b() {
    Vec16* v = &m_v;
    s32 old = v->m_count;
    v->Reserve(old + 3);
    v->m_count += 3;
    return &v->m_begin[old];
}
// FUNCTION: SpinTires.exe 0x0089a7c0 ?Push3c@OuterV@exe_ak@@QAEPAUElem16b@2@XZ
// RELOC: 0x29 REL32 FUN_005973d0
Elem16b* OuterV::Push3c() {
    Vec16* v = &m_v;
    s32 old = v->m_count;
    v->Reserve(old + 3);
    v->m_count += 3;
    return &v->m_begin[old];
}

// ---------------------------------------------------------------------------
// Second pass: TLS-backed pool dispatch (TLS slot 0x00cba834, +0x2c holder).
// ---------------------------------------------------------------------------

extern "C" u32 g_AK_TlsIndex;                 // SpinTires.exe 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(u32 index);

struct AkArg {
    s32 m_f0;           // +0x00
    u16 m_f4;           // +0x04
};
struct AkRet {
    s32 m_f0;           // +0x00
    s16 m_f4;           // +0x04
};
struct AkVObj {
    virtual void v0();
    virtual AkRet* v1(u32 x);
    virtual void v2(AkArg* a, u16 n);
};
struct AkTlsBlock {
    u8 m_pad[0x2c];     // +0x00..+0x2b
    AkVObj* m_obj;      // +0x2c
};
DECOMP_OFFSET_ASSERT(AkArg, m_f4, 0x04);
DECOMP_OFFSET_ASSERT(AkRet, m_f4, 0x04);
DECOMP_OFFSET_ASSERT(AkTlsBlock, m_obj, 0x2c);

// FUNCTION: SpinTires.exe 0x008892e0 ?TlsDispatch_92e0@exe_ak@@YAXI@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void TlsDispatch_92e0(u32 p) {
    AkTlsBlock* td = (AkTlsBlock*)TlsGetValue(g_AK_TlsIndex);
    td->m_obj->v1(p);
}

// FUNCTION: SpinTires.exe 0x008923e0 ?TlsDispatch_23e0@exe_ak@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AK_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void TlsDispatch_23e0(void* p) {
    if (p) {
        AkTlsBlock* td = (AkTlsBlock*)TlsGetValue(g_AK_TlsIndex);
        td->m_obj->v2((AkArg*)p, 0x18);
    }
}

// FUNCTION: SpinTires.exe 0x0089fb20 ?TlsDispatch_fb20@exe_ak@@YAXI@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsDispatch_fb20(u32 p) {
    AkTlsBlock* td = (AkTlsBlock*)TlsGetValue(g_AK_TlsIndex);
    AkRet* r = td->m_obj->v1(p);
    r->m_f4 = (s16)p;
}

// FUNCTION: SpinTires.exe 0x0088c580 ?TlsDispatch_c580@exe_ak@@YAXPAUAkArg@1@@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsDispatch_c580(AkArg* a) {
    AkTlsBlock* td = (AkTlsBlock*)TlsGetValue(g_AK_TlsIndex);
    td->m_obj->v2(a, a->m_f4);
}

// 35B family: TLS dispatch with a->m_f4 as the second argument.
template <int> void TlsArgF4(AkArg* a) {
    AkTlsBlock* td = (AkTlsBlock*)TlsGetValue(g_AK_TlsIndex);
    td->m_obj->v2(a, a->m_f4);
}
// FUNCTION: SpinTires.exe 0x00892640 ??$TlsArgF4@$0A@@exe_ak@@YAXPAUAkArg@0@@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsArgF4<0>(AkArg*);
// FUNCTION: SpinTires.exe 0x00892830 ??$TlsArgF4@$00@exe_ak@@YAXPAUAkArg@0@@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsArgF4<1>(AkArg*);
// FUNCTION: SpinTires.exe 0x00892870 ??$TlsArgF4@$01@exe_ak@@YAXPAUAkArg@0@@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsArgF4<2>(AkArg*);
// FUNCTION: SpinTires.exe 0x00892900 ??$TlsArgF4@$02@exe_ak@@YAXPAUAkArg@0@@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsArgF4<3>(AkArg*);
// FUNCTION: SpinTires.exe 0x008929f0 ??$TlsArgF4@$03@exe_ak@@YAXPAUAkArg@0@@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsArgF4<4>(AkArg*);
// FUNCTION: SpinTires.exe 0x00892a80 ??$TlsArgF4@$04@exe_ak@@YAXPAUAkArg@0@@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsArgF4<5>(AkArg*);
// FUNCTION: SpinTires.exe 0x00892be0 ??$TlsArgF4@$05@exe_ak@@YAXPAUAkArg@0@@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsArgF4<6>(AkArg*);
// FUNCTION: SpinTires.exe 0x00892c70 ??$TlsArgF4@$06@exe_ak@@YAXPAUAkArg@0@@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsArgF4<7>(AkArg*);
// FUNCTION: SpinTires.exe 0x00893240 ??$TlsArgF4@$07@exe_ak@@YAXPAUAkArg@0@@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsArgF4<8>(AkArg*);

// 28B family: TLS v1 dispatch (result discarded).
template <int> void TlsDropTag(u32 p) {
    AkTlsBlock* td = (AkTlsBlock*)TlsGetValue(g_AK_TlsIndex);
    td->m_obj->v1(p);
}
// FUNCTION: SpinTires.exe 0x008894c0 ??$TlsDropTag@$0A@@exe_ak@@YAXI@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void TlsDropTag<0>(u32);
// FUNCTION: SpinTires.exe 0x008896a0 ??$TlsDropTag@$00@exe_ak@@YAXI@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void TlsDropTag<1>(u32);

// 36B family: guarded TLS v2 dispatch with a constant tag.
template <u16 Tag> void TlsGuardTag(void* p) {
    if (p) {
        AkTlsBlock* td = (AkTlsBlock*)TlsGetValue(g_AK_TlsIndex);
        td->m_obj->v2((AkArg*)p, Tag);
    }
}
// FUNCTION: SpinTires.exe 0x00892470 ??$TlsGuardTag@$03@exe_ak@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AK_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void TlsGuardTag<4>(void*);
// FUNCTION: SpinTires.exe 0x00889300 ??$TlsGuardTag@$0M@@exe_ak@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AK_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void TlsGuardTag<12>(void*);
// FUNCTION: SpinTires.exe 0x008894e0 ??$TlsGuardTag@$0BE@@exe_ak@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AK_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void TlsGuardTag<20>(void*);
// FUNCTION: SpinTires.exe 0x0088a030 ??$TlsGuardTag@$0EA@@exe_ak@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AK_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void TlsGuardTag<64>(void*);
// FUNCTION: SpinTires.exe 0x0088a440 ??$TlsGuardTag2@$0M@$00@exe_ak@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AK_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template <u16 Tag, int Id>
__forceinline void TlsGuardTag2(void* p) { TlsGuardTag<Tag>(p); }
template void TlsGuardTag2<12, 1>(void*);

// 34B family: TLS v1 dispatch and store (u16)p at result+4.
template <int> void TlsWriteF4(u32 p) {
    AkTlsBlock* td = (AkTlsBlock*)TlsGetValue(g_AK_TlsIndex);
    AkRet* r = td->m_obj->v1(p);
    r->m_f4 = (s16)p;
}
// FUNCTION: SpinTires.exe 0x0089fb50 ??$TlsWriteF4@$0A@@exe_ak@@YAXI@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsWriteF4<0>(u32);
// FUNCTION: SpinTires.exe 0x0089fb80 ??$TlsWriteF4@$00@exe_ak@@YAXI@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsWriteF4<1>(u32);
// FUNCTION: SpinTires.exe 0x0089fbb0 ??$TlsWriteF4@$01@exe_ak@@YAXI@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsWriteF4<2>(u32);
// FUNCTION: SpinTires.exe 0x0089fbe0 ??$TlsWriteF4@$02@exe_ak@@YAXI@Z
// RELOC: 0x1 DIR32 _g_AK_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsWriteF4<3>(u32);

// ---------------------------------------------------------------------------
// Second pass: vector reset through allocator 0x00c9d034 (61 B / 63 B).
// ---------------------------------------------------------------------------

struct AkAllocVtbl {
    u8 m_pad[0x10];                                // +0x00..+0x0F
    void (__thiscall *m_free)(void*, void*, unsigned); // +0x10
};
struct AkAlloc {
    AkAllocVtbl* m_vtbl;                           // +0x00
};
DECOMP_OFFSET_ASSERT(AkAllocVtbl, m_free, 0x10);
extern "C" AkAlloc g_AK_Alloc_00c9d034;            // 0x00c9d034

struct AkTag0 {};
struct AkTag1 {};
struct AkTag2 {};
struct AkTag3 {};
struct AkTag4 {};

template <unsigned Scale, typename Tag>
struct AkVecReset {
    void* m_data;       // +0x00
    s32 m_count;        // +0x04
    u32 m_cap;          // +0x08
    void Reset();
};
typedef AkVecReset<4, AkTag0> AkVecResetCheck;
DECOMP_OFFSET_ASSERT(AkVecResetCheck, m_cap, 0x08);

template <unsigned Scale, typename Tag>
void AkVecReset<Scale, Tag>::Reset() {
    m_count = 0;
    if (!(m_cap & 0x80000000u)) {
        g_AK_Alloc_00c9d034.m_vtbl->m_free(&g_AK_Alloc_00c9d034,
                                           m_data, (m_cap & 0x3fffffffu) * Scale);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0088a6b0 ?Reset@?$AkVecReset@$03UAkTag4@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x28 DIR32 _g_AK_Alloc_00c9d034
template struct AkVecReset<4, AkTag4>;
// FUNCTION: SpinTires.exe 0x0088b2c0 ?Reset@?$AkVecReset@$03UAkTag0@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x28 DIR32 _g_AK_Alloc_00c9d034
template struct AkVecReset<4, AkTag0>;
// FUNCTION: SpinTires.exe 0x0088b990 ?Reset@?$AkVecReset@$03UAkTag1@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x28 DIR32 _g_AK_Alloc_00c9d034
template struct AkVecReset<4, AkTag1>;
// FUNCTION: SpinTires.exe 0x0088bbd0 ?Reset@?$AkVecReset@$03UAkTag2@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x28 DIR32 _g_AK_Alloc_00c9d034
template struct AkVecReset<4, AkTag2>;
// FUNCTION: SpinTires.exe 0x0088c410 ?Reset@?$AkVecReset@$03UAkTag3@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x28 DIR32 _g_AK_Alloc_00c9d034
template struct AkVecReset<4, AkTag3>;

// FUNCTION: SpinTires.exe 0x0088b390 ?Reset@?$AkVecReset@$07UAkTag4@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x2a DIR32 _g_AK_Alloc_00c9d034
template struct AkVecReset<8, AkTag4>;
// FUNCTION: SpinTires.exe 0x0088bc10 ?Reset@?$AkVecReset@$07UAkTag0@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x2a DIR32 _g_AK_Alloc_00c9d034
template struct AkVecReset<8, AkTag0>;
// FUNCTION: SpinTires.exe 0x0088bca0 ?Reset@?$AkVecReset@$07UAkTag1@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x2a DIR32 _g_AK_Alloc_00c9d034
template struct AkVecReset<8, AkTag1>;
// FUNCTION: SpinTires.exe 0x0088c450 ?Reset@?$AkVecReset@$07UAkTag2@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x2a DIR32 _g_AK_Alloc_00c9d034
template struct AkVecReset<8, AkTag2>;
// FUNCTION: SpinTires.exe 0x0088c490 ?Reset@?$AkVecReset@$07UAkTag3@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x2a DIR32 _g_AK_Alloc_00c9d034
template struct AkVecReset<8, AkTag3>;

// ---------------------------------------------------------------------------
// Second pass: guarded release + conditional TLS v2 dispatch (49 B).
// ---------------------------------------------------------------------------

extern "C" void __fastcall FUN_008927a0(void* self);
extern "C" void __fastcall FUN_00892930(void* self);
extern "C" void __fastcall FUN_00895530(void* self);

template <void (__fastcall *ClearFn)(void*)>
struct AkGuard {
    u8 m_pad[4];        // +0x00..+0x03
    u16 m_key;          // +0x04
    AkGuard* Flush(int notify);
};
typedef AkGuard<FUN_008927a0> AkGuardObj;
DECOMP_OFFSET_ASSERT(AkGuardObj, m_key, 0x04);

template <void (__fastcall *ClearFn)(void*)>
AkGuard<ClearFn>* AkGuard<ClearFn>::Flush(int notify) {
    ClearFn(this);
    if (notify & 1) {
        AkTlsBlock* td = (AkTlsBlock*)TlsGetValue(g_AK_TlsIndex);
        td->m_obj->v2((AkArg*)this, m_key);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00892e20 ?Flush@?$AkGuard@$1?FUN_008927a0@exe_ak@@YIXPAX@Z@exe_ak@@QAEPAU12@H@Z
// RELOC: 0x4 REL32 FUN_008927a0
// RELOC: 0x10 DIR32 _g_AK_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template AkGuard<FUN_008927a0>* AkGuard<FUN_008927a0>::Flush(int);

// FUNCTION: SpinTires.exe 0x00892ed0 ?Flush@?$AkGuard@$1?FUN_00892930@exe_ak@@YIXPAX@Z@exe_ak@@QAEPAU12@H@Z
// RELOC: 0x4 REL32 FUN_00892930
// RELOC: 0x10 DIR32 _g_AK_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template AkGuard<FUN_00892930>* AkGuard<FUN_00892930>::Flush(int);

// FUNCTION: SpinTires.exe 0x00893270 ?Flush@?$AkGuard@$1?FUN_00895530@exe_ak@@YIXPAX@Z@exe_ak@@QAEPAU12@H@Z
// RELOC: 0x4 REL32 FUN_00895530
// RELOC: 0x10 DIR32 _g_AK_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template AkGuard<FUN_00895530>* AkGuard<FUN_00895530>::Flush(int);

// ---------------------------------------------------------------------------
// Second pass: drain an intrusive list of 0x610-byte nodes (94 B).
// ---------------------------------------------------------------------------

struct AkFreeVtbl {
    u8 m_pad[8];                                      // +0x00..+0x07
    void (__thiscall *m_free)(void*, void*, unsigned); // +0x08
};
DECOMP_OFFSET_ASSERT(AkFreeVtbl, m_free, 0x08);
struct AkFreeAlloc {
    AkFreeVtbl* m_vt;                                 // +0x00
};
extern "C" AkFreeAlloc g_AK_FreeAlloc_00c9d034;

template <unsigned Off, unsigned Sz, typename Tag>
struct AkDrain610 {
    AkDrain610* m_head;        // +0x00
    u8 m_pad[Off - 4];         // +0x04..
    AkDrain610* m_prev;        // +Off
    AkDrain610* m_next;        // +Off+4
    u8 m_tail[0x20];
    void Drain();
};
typedef AkDrain610<0x604, 0x610, AkTag0> AkDrain610Check;
DECOMP_OFFSET_ASSERT(AkDrain610Check, m_prev, 0x604);
DECOMP_OFFSET_ASSERT(AkDrain610Check, m_next, 0x608);

template <unsigned Off, unsigned Sz, typename Tag>
void AkDrain610<Off, Sz, Tag>::Drain() {
    while (m_head != 0) {
        AkDrain610* n = m_head;
        if (n->m_prev != 0) {
            n->m_prev->m_next = n->m_next;
        } else {
            m_head = n->m_next;
        }
        if (n->m_next != 0) {
            n->m_next->m_prev = n->m_prev;
        }
        g_AK_FreeAlloc_00c9d034.m_vt->m_free(&g_AK_FreeAlloc_00c9d034, n, Sz);
    }
}

// FUNCTION: SpinTires.exe 0x00889f10 ?Drain@?$AkDrain610@$0GAE@$0GBA@UAkTag0@exe_ak@@@exe_ak@@QAEXXZ size=100
// RELOC: 0x4f DIR32 _g_AK_FreeAlloc_00c9d034
// RELOC: 0x57 DIR32 _g_AK_FreeAlloc_00c9d034
template struct AkDrain610<0x604, 0x610, AkTag0>;
// FUNCTION: SpinTires.exe 0x00889f80 ?Drain@?$AkDrain610@$0KAE@$0KBA@UAkTag1@exe_ak@@@exe_ak@@QAEXXZ size=100
// RELOC: 0x4f DIR32 _g_AK_FreeAlloc_00c9d034
// RELOC: 0x57 DIR32 _g_AK_FreeAlloc_00c9d034
template struct AkDrain610<0xa04, 0xa10, AkTag1>;
// FUNCTION: SpinTires.exe 0x0088b160 ?Drain@?$AkDrain610@$0GAE@$0GBA@UAkTag2@exe_ak@@@exe_ak@@QAEXXZ size=100
// RELOC: 0x4f DIR32 _g_AK_FreeAlloc_00c9d034
// RELOC: 0x57 DIR32 _g_AK_FreeAlloc_00c9d034
template struct AkDrain610<0x604, 0x610, AkTag2>;
// FUNCTION: SpinTires.exe 0x0088b210 ?Drain@?$AkDrain610@$0KAE@$0KBA@UAkTag3@exe_ak@@@exe_ak@@QAEXXZ size=100
// RELOC: 0x4f DIR32 _g_AK_FreeAlloc_00c9d034
// RELOC: 0x57 DIR32 _g_AK_FreeAlloc_00c9d034
template struct AkDrain610<0xa04, 0xa10, AkTag3>;

// ---------------------------------------------------------------------------
// Second pass: nested vector clear (145 B).
// ---------------------------------------------------------------------------

struct AkSub {
    void* m_data;       // +0x00
    s32 m_count;        // +0x04
    u32 m_cap;          // +0x08
};
DECOMP_OFFSET_ASSERT(AkSub, m_cap, 0x08);

template <unsigned InnerScale, bool RevInner, typename Tag>
struct AkVecVec {
    AkSub* m_base;      // +0x00
    s32 m_count;        // +0x04
    u32 m_cap;          // +0x08
    void Clear();
};
typedef AkVecVec<8, false, AkTag0> AkVecVecCheck;
DECOMP_OFFSET_ASSERT(AkVecVecCheck, m_cap, 0x08);

template <unsigned InnerScale, bool RevInner, typename Tag>
void AkVecVec<InnerScale, RevInner, Tag>::Clear() {
    AkSub* base = m_base;
    s32 n = m_count - 1;
    s32 zero = 0;
    for (s32 i = n; i >= zero; --i) {
        AkSub* s = &base[i];
        s->m_count = zero;
        if (!(s->m_cap & 0x80000000u)) {
            u32 cap = s->m_cap & 0x3fffffffu;
            g_AK_Alloc_00c9d034.m_vtbl->m_free(&g_AK_Alloc_00c9d034,
                                               s->m_data, RevInner ? InnerScale * cap : cap * InnerScale);
        }
        s->m_data = (void*)zero;
        s->m_cap = 0x80000000u;
    }
    m_count = zero;
    if (!(m_cap & 0x80000000u)) {
        g_AK_Alloc_00c9d034.m_vtbl->m_free(&g_AK_Alloc_00c9d034,
                                           m_base, (m_cap & 0x3fffffffu) * 12);
    }
    m_base = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00891680 ?Clear@?$AkVecVec@$07$0A@UAkTag0@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x39 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x42 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x68 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x7e DIR32 _g_AK_Alloc_00c9d034
template struct AkVecVec<8, false, AkTag0>;
// FUNCTION: SpinTires.exe 0x008917b0 ?Clear@?$AkVecVec@$07$0A@UAkTag1@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x39 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x42 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x68 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x7e DIR32 _g_AK_Alloc_00c9d034
template struct AkVecVec<8, false, AkTag1>;
// FUNCTION: SpinTires.exe 0x008918e0 ?Clear@?$AkVecVec@$07$0A@UAkTag2@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x39 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x42 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x68 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x7e DIR32 _g_AK_Alloc_00c9d034
template struct AkVecVec<8, false, AkTag2>;
// FUNCTION: SpinTires.exe 0x00891720 ?Clear@?$AkVecVec@$03$00UAkTag3@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x37 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x40 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x66 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x7c DIR32 _g_AK_Alloc_00c9d034
template struct AkVecVec<4, true, AkTag3>;
// FUNCTION: SpinTires.exe 0x00891850 ?Clear@?$AkVecVec@$03$00UAkTag4@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x37 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x40 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x66 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x7c DIR32 _g_AK_Alloc_00c9d034
template struct AkVecVec<4, true, AkTag4>;

// ---------------------------------------------------------------------------
// Second pass: nested vector clear with 64-byte elements (139 B).
// ---------------------------------------------------------------------------

struct AkSub64 {
    void* m_data;       // +0x00
    s32 m_count;        // +0x04
    u32 m_cap;          // +0x08
    u8 m_pad[52];       // +0x0c..+0x3f
};
DECOMP_SIZE_ASSERT(AkSub64, 0x40);
DECOMP_OFFSET_ASSERT(AkSub64, m_cap, 0x08);

template <unsigned InnerScale, bool RevInner, unsigned OuterScale, bool RevOuter, typename Tag>
struct AkVecVec64 {
    AkSub64* m_base;    // +0x00
    s32 m_count;        // +0x04
    u32 m_cap;          // +0x08
    void Clear();
};
typedef AkVecVec64<4, true, 64, false, AkTag0> AkVecVec64Check;
DECOMP_OFFSET_ASSERT(AkVecVec64Check, m_cap, 0x08);

template <unsigned InnerScale, bool RevInner, unsigned OuterScale, bool RevOuter, typename Tag>
void AkVecVec64<InnerScale, RevInner, OuterScale, RevOuter, Tag>::Clear() {
    AkSub64* base = m_base;
    s32 n = m_count - 1;
    s32 zero = 0;
    for (s32 i = n; i >= zero; --i) {
        AkSub64* s = &base[i];
        s->m_count = zero;
        if (!(s->m_cap & 0x80000000u)) {
            u32 cap = s->m_cap & 0x3fffffffu;
            g_AK_Alloc_00c9d034.m_vtbl->m_free(&g_AK_Alloc_00c9d034,
                                               s->m_data, RevInner ? InnerScale * cap : cap * InnerScale);
        }
        s->m_data = (void*)zero;
        s->m_cap = 0x80000000u;
    }
    m_count = zero;
    if (!(m_cap & 0x80000000u)) {
        u32 cap = m_cap & 0x3fffffffu;
        g_AK_Alloc_00c9d034.m_vtbl->m_free(&g_AK_Alloc_00c9d034,
                                           m_base, RevOuter ? OuterScale * cap : cap * OuterScale);
    }
    m_base = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0088e080 ?Clear@?$AkVecVec64@$03$00$0EA@$0A@UAkTag0@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x37 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x40 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x64 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x78 DIR32 _g_AK_Alloc_00c9d034
template struct AkVecVec64<4, true, 64, false, AkTag0>;
// FUNCTION: SpinTires.exe 0x0088e4e0 ?Clear@?$AkVecVec64@$03$00$0EA@$0A@UAkTag1@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x37 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x40 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x64 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x78 DIR32 _g_AK_Alloc_00c9d034
template struct AkVecVec64<4, true, 64, false, AkTag1>;

// ---------------------------------------------------------------------------
// Second pass: two-step drain/release sequences (16 B).
// ---------------------------------------------------------------------------

extern "C" void __fastcall FUN_0088ba20(void* self);
extern "C" void __fastcall FUN_0088ba90(void* self);
extern "C" void __fastcall FUN_0088b160(void* self);
extern "C" void __fastcall FUN_0088b210(void* self);

template <void (__fastcall *First)(void*), void (__fastcall *Second)(void*)>
struct AkTwoStep {
    void Run();
};
template <void (__fastcall *First)(void*), void (__fastcall *Second)(void*)>
void AkTwoStep<First, Second>::Run() {
    First(this);
    Second(this);
}

// FUNCTION: SpinTires.exe 0x0088c350 ?Run@?$AkTwoStep@$1?FUN_0088ba20@exe_ak@@YIXPAX@Z$1?FUN_0088b160@2@YIX0@Z@exe_ak@@QAEXXZ
// RELOC: 0x4 REL32 FUN_0088ba20
// RELOC: 0xc REL32 FUN_0088b160
template struct AkTwoStep<FUN_0088ba20, FUN_0088b160>;
// FUNCTION: SpinTires.exe 0x0088c360 ?Run@?$AkTwoStep@$1?FUN_0088ba90@exe_ak@@YIXPAX@Z$1?FUN_0088b210@2@YIX0@Z@exe_ak@@QAEXXZ
// RELOC: 0x4 REL32 FUN_0088ba90
// RELOC: 0xc REL32 FUN_0088b210
template struct AkTwoStep<FUN_0088ba90, FUN_0088b210>;

// FUNCTION: SpinTires.exe 0x0088c5b0 ?Run@AkFieldPair@exe_ak@@QAEXXZ
// RELOC: 0x7 REL32 FUN_0088ba20
// RELOC: 0x10 REL32 FUN_0088ba90
struct AkFieldPair {
    u8 m_pad[8];        // +0x00..+0x07
    u8 m_a[0x10];       // +0x08
    u8 m_b[0x10];       // +0x18
    void Run();
};
DECOMP_OFFSET_ASSERT(AkFieldPair, m_a, 0x08);
DECOMP_OFFSET_ASSERT(AkFieldPair, m_b, 0x18);
void AkFieldPair::Run() {
    FUN_0088ba20(m_a);
    FUN_0088ba90(m_b);
}

struct AkBe20Forward {
    void Be20(u32 n);
    void Forward(int n);
};
// FUNCTION: SpinTires.exe 0x0088c630 ?Forward@AkBe20Forward@exe_ak@@QAEXH@Z
// RELOC: 0xc REL32 FUN_0088be20
void AkBe20Forward::Forward(int n) {
    u32 v = (u32)n;
    Be20(v + v);
}

// ---------------------------------------------------------------------------
// Second pass: guarded ref-decrement with tail dispatch (32 B).
// ---------------------------------------------------------------------------

struct AkRefInner {
    u8 m_pad[0x60c];    // +0x00..+0x60b
    s32 m_refs;         // +0x60c
};
DECOMP_OFFSET_ASSERT(AkRefInner, m_refs, 0x60c);

struct AkRefInnerA0C {
    u8 m_pad[0xa0c];    // +0x00..+0xa0b
    s32 m_refs;         // +0xa0c
};
DECOMP_OFFSET_ASSERT(AkRefInnerA0C, m_refs, 0xa0c);

template <unsigned InnerOff, typename Inner>
struct AkRefOuter {
    u8 m_pad[InnerOff]; // +0x00..
    Inner* m_inner;     // +InnerOff
};
typedef AkRefOuter<0x20, AkRefInner> AkRefOuterCheck;
DECOMP_OFFSET_ASSERT(AkRefOuterCheck, m_inner, 0x20);

extern "C" void __stdcall FUN_00889190(AkRefInner* p);
extern "C" void __stdcall FUN_00891f0(AkRefInnerA0C* p);

template <unsigned InnerOff, typename Inner, void (__stdcall *Tail)(Inner*)>
void __stdcall ReleaseRef(AkRefOuter<InnerOff, Inner>* p) {
    if (!p)
        return;
    Inner* q = p->m_inner;
    if ((q->m_refs += -1) == 0)
        Tail(q);
}

// FUNCTION: SpinTires.exe 0x0088a060 ??$ReleaseRef@$0CA@UAkRefInner@exe_ak@@$1?FUN_00889190@2@YGXPAU12@@Z@exe_ak@@YGXPAU?$AkRefOuter@$0CA@UAkRefInner@exe_ak@@@0@@Z
// RELOC: 0x19 REL32 FUN_00889190
template void ReleaseRef<0x20, AkRefInner, FUN_00889190>(AkRefOuter<0x20, AkRefInner>*);
// FUNCTION: SpinTires.exe 0x0088a080 ??$ReleaseRef@$0EA@UAkRefInnerA0C@exe_ak@@$1?FUN_00891f0@2@YGXPAU12@@Z@exe_ak@@YGXPAU?$AkRefOuter@$0EA@UAkRefInnerA0C@exe_ak@@@0@@Z
// RELOC: 0x19 REL32 FUN_00891f0
template void ReleaseRef<0x40, AkRefInnerA0C, FUN_00891f0>(AkRefOuter<0x40, AkRefInnerA0C>*);

// ---------------------------------------------------------------------------
// Second pass: clear a range of 12-byte sub-vectors (__cdecl, 91-93 B).
// ---------------------------------------------------------------------------

template <unsigned ElemBytes, bool Rev, typename Tag>
void AkClearSubs(AkSub* base, s32 count) {
    s32 zero = 0;
    for (s32 i = count - 1; i >= zero; --i) {
        AkSub* s = &base[i];
        s->m_count = zero;
        if (!(s->m_cap & 0x80000000u)) {
            g_AK_Alloc_00c9d034.m_vtbl->m_free(&g_AK_Alloc_00c9d034, s->m_data,
                Rev ? ElemBytes * (s->m_cap & 0x3fffffffu)
                    : (s->m_cap & 0x3fffffffu) * ElemBytes);
        }
        s->m_data = (void*)zero;
        s->m_cap = 0x80000000u;
    }
}

// FUNCTION: SpinTires.exe 0x0088dcc0 ??$AkClearSubs@$07$0A@UAkTag0@exe_ak@@@exe_ak@@YAXPAUAkSub@0@H@Z
// RELOC: 0x39 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x42 DIR32 _g_AK_Alloc_00c9d034
template void AkClearSubs<8, false, AkTag0>(AkSub*, s32);
// FUNCTION: SpinTires.exe 0x0088dd20 ??$AkClearSubs@$03$00UAkTag1@exe_ak@@@exe_ak@@YAXPAUAkSub@0@H@Z
// RELOC: 0x37 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x40 DIR32 _g_AK_Alloc_00c9d034
template void AkClearSubs<4, true, AkTag1>(AkSub*, s32);

// ---------------------------------------------------------------------------
// Second pass: scaled virtual allocator forwarding thunks (18-22 B).
// ---------------------------------------------------------------------------

struct AkVBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void AllocRaw(int a, int n);   // vtable +0x10
};

template <unsigned Scale, typename Tag>
struct AkScaleThunk : AkVBase {
    void Forward(int a, int n);
};

template <unsigned Scale, typename Tag>
void AkScaleThunk<Scale, Tag>::Forward(int a, int n) {
    AllocRaw(a, n * Scale);
}

// FUNCTION: SpinTires.exe 0x00889070 ?Forward@?$AkScaleThunk@$0M@UAkTag0@exe_ak@@@exe_ak@@QAEXHH@Z
template struct AkScaleThunk<12, AkTag0>;

template <unsigned Scale, typename Tag>
struct AkScaleThunkR : AkVBase {
    void Forward(int a, int n);
};
template <unsigned Scale, typename Tag>
void AkScaleThunkR<Scale, Tag>::Forward(int a, int n) {
    AllocRaw(a, Scale * n);
}
// FUNCTION: SpinTires.exe 0x008890d0 ?Forward@?$AkScaleThunkR@$07UAkTag0@exe_ak@@@exe_ak@@QAEXHH@Z
template struct AkScaleThunkR<8, AkTag0>;
// FUNCTION: SpinTires.exe 0x008890a0 ?Forward@?$AkScaleThunk@$0M@UAkTag1@exe_ak@@@exe_ak@@QAEXHH@Z
template struct AkScaleThunk<12, AkTag1>;
// FUNCTION: SpinTires.exe 0x00889140 ?Forward@?$AkScaleThunkR@$03UAkTag0@exe_ak@@@exe_ak@@QAEXHH@Z
template struct AkScaleThunkR<4, AkTag0>;
// FUNCTION: SpinTires.exe 0x00889170 ?Forward@?$AkScaleThunkR@$0EA@UAkTag0@exe_ak@@@exe_ak@@QAEXHH@Z
template struct AkScaleThunkR<64, AkTag0>;
// FUNCTION: SpinTires.exe 0x00889290 ?Forward@?$AkScaleThunkR@$07UAkTag1@exe_ak@@@exe_ak@@QAEXHH@Z
template struct AkScaleThunkR<8, AkTag1>;
// FUNCTION: SpinTires.exe 0x008922b0 ?Forward@?$AkScaleThunk@$05UAkTag2@exe_ak@@@exe_ak@@QAEXHH@Z
template struct AkScaleThunk<6, AkTag2>;
// FUNCTION: SpinTires.exe 0x008922e0 ?Forward@?$AkScaleThunk@$0FA@UAkTag0@exe_ak@@@exe_ak@@QAEXHH@Z
template struct AkScaleThunk<80, AkTag0>;
// FUNCTION: SpinTires.exe 0x00892310 ?Forward@?$AkScaleThunkR@$03UAkTag1@exe_ak@@@exe_ak@@QAEXHH@Z
template struct AkScaleThunkR<4, AkTag1>;

// ---------------------------------------------------------------------------
// Second-pass blockers (remaining unclaimed VAs in 0x00887500..0x008a0ec0):
//   * 8 x 23B FUCOMI+FCMOV min/max selects (0x00887500, 0x00887ed0,
//     0x00888560, 0x00888580, 0x00895950, 0x00895970, 0x0089c950,
//     0x0089c970): FP/frame/EH wall — `fucomi %st(1),%st; fcmovb/fcmovnb`
//     never emitted by MSVC 9.0 SP1 from C++ (PROJECT.md §5.8).
//   * 6 x 8B EAX-input leaves (0x00887560, 0x00893890, 0x008959e0,
//     0x0089a840, 0x0089b0d0, 0x0089bdb0): `mov (%eax),%eax` reads EAX
//     before any write — LTCG-ABI wall, skip.
//   * 2 x 7B EAX/ECX clamps (0x008885a0, 0x00894a50): `cmp %eax,%ecx`
//     with EAX input — LTCG-ABI wall, skip.
//   * Internal helper call families (`FUN_00197290`, `FUN_001973d0`,
//     `FUN_00197460`, `FUN_00195340`, `FUN_001953e0`, `FUN_005bf2e0`):
//     LTCG-ABI wall — caller-clean `ret` with custom-register `this`/input,
//     e.g. 0x0088c3a0 `push esi; mov esi,ecx; ... call FUN_00197290`.
//   * 0x0088e570 / 0x0088e600: nested clear with stack-passed allocator
//     (`mov ecx,[esp+0x10]`) and `ret 4`; referent/call-set differs from
//     the global-allocator family above.
// ---------------------------------------------------------------------------

} // namespace exe_ak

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
struct Ensure_00888bb0 { void* m_data; int m_count; u32 m_cap; int EnsureDoubled(void* alloc, int n); };
// FUNCTION: SpinTires.exe 0x00888bb0 ?EnsureDoubled@Ensure_00888bb0@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 FUN_005973d0
int Ensure_00888bb0::EnsureDoubled(void* alloc, int n) { return EnsureDoubledImpl<0x30>(&m_cap, this, alloc, n); }

struct Ensure_00888bf0 { void* m_data; int m_count; u32 m_cap; int Ensure(void* alloc, int n); };
// FUNCTION: SpinTires.exe 0x00888bf0 ?Ensure@Ensure_00888bf0@@QAEHPAXH@Z size=42
// RELOC: 0x1b REL32 FUN_005973d0
int Ensure_00888bf0::Ensure(void* alloc, int n) { return EnsureImpl<0x30>(&m_cap, this, alloc, n); }

struct GrowVec_00888f60 { void* m_data; u32 m_size; u32 m_cap; int Grow(void* alloc, int desired); };
// FUNCTION: SpinTires.exe 0x00888f60 ?Grow@GrowVec_00888f60@@QAEHPAXH@Z size=49
int GrowVec_00888f60::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0(alloc, this, next, 4);
    }
    return 0;
}

extern "C" void __stdcall FUN_005bf2e0(void*);
struct GlobalRelease_00889330 { void* m_pad; void Go(); void Method(); };
// FUNCTION: SpinTires.exe 0x00889330 ?Go@GlobalRelease_00889330@@QAEXXZ size=21
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 _FUN_005bed80
void GlobalRelease_00889330::Go() {
    FUN_005bf2e0((void*)0x00c9d034);
    ((W30_ReleaseTail*)this)->Method();
}

struct GrowVec_00889440 { void* m_data; u32 m_size; u32 m_cap; int GrowGlobal(int desired); };
// FUNCTION: SpinTires.exe 0x00889440 ?GrowGlobal@GrowVec_00889440@@QAEHH@Z size=49
int GrowVec_00889440::GrowGlobal(int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0((void*)0x00c9d034, this, next, 4);
    }
    return 0;
}

struct Ensure_00889540 { void* m_data; int m_count; u32 m_cap; int Ensure(int n); };
// FUNCTION: SpinTires.exe 0x00889540 ?Ensure@Ensure_00889540@@QAEHH@Z size=49
// RELOC: 0x22 REL32 FUN_005973d0
int Ensure_00889540::Ensure(int n) { return EnsureDoubledImpl<0x30>(&m_cap, this, (void*)0x00c9d034, n); }

struct Ensure_00889580 { void* m_data; int m_count; u32 m_cap; int Ensure(int n); };
// FUNCTION: SpinTires.exe 0x00889580 ?Ensure@Ensure_00889580@@QAEHH@Z size=42
// RELOC: 0x1b REL32 FUN_005973d0
int Ensure_00889580::Ensure(int n) { return EnsureImpl<0x30>(&m_cap, this, (void*)0x00c9d034, n); }

struct PushView_008895c0 { s32* m_data; int m_size; u32 m_cap; s32* Push(void* alloc, s32* item); };
DECOMP_OFFSET_ASSERT(PushView_008895c0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushView_008895c0, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x008895c0 ?Push@PushView_008895c0@@QAEPAHPAXPAH@Z size=55
s32* PushView_008895c0::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

struct BufVec28_00889e90 { void* m_data; int m_size; u32 m_cap; void ReleaseWithAlloc(void* alloc); };
// FUNCTION: SpinTires.exe 0x00889e90 ?ReleaseWithAlloc@BufVec28_00889e90@@QAEXPAX@Z size=58
void BufVec28_00889e90::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtblThis* vt = *(W30_DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0; m_cap = 0x80000000u;
}

struct GrowVec_00889ed0 { void* m_data; u32 m_size; u32 m_cap; int Grow(void* alloc, int desired); };
// FUNCTION: SpinTires.exe 0x00889ed0 ?Grow@GrowVec_00889ed0@@QAEHPAXH@Z size=49
int GrowVec_00889ed0::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0(alloc, this, next, 64);
    }
    return 0;
}

struct PushView_0088a4a0 { s32* m_data; int m_size; u32 m_cap; s32* Push4(s32* item); };
DECOMP_OFFSET_ASSERT(PushView_0088a4a0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushView_0088a4a0, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x0088a4a0 ?Push4@PushView_0088a4a0@@QAEPAHPAH@Z size=55
s32* PushView_0088a4a0::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

struct TaggedBufVec_0088a620 { void* m_data; int m_size; u32 m_cap; void ReleaseWithAlloc(void* alloc); };
// FUNCTION: SpinTires.exe 0x0088a620 ?ReleaseWithAlloc@TaggedBufVec_0088a620@@QAEXPAX@Z size=60
void TaggedBufVec_0088a620::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtblThis* vt = *(W30_DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 8);
    }
    m_data = 0; m_cap = 0x80000000u;
}

struct TaggedBufVec_0088b280 { void* m_data; int m_size; u32 m_cap; void ReleaseWithAlloc(void* alloc); };
// FUNCTION: SpinTires.exe 0x0088b280 ?ReleaseWithAlloc@TaggedBufVec_0088b280@@QAEXPAX@Z size=60
void TaggedBufVec_0088b280::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtblThis* vt = *(W30_DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 8);
    }
    m_data = 0; m_cap = 0x80000000u;
}

extern "C" void __cdecl W30Wrap_0088b9d0(void*, int, int, void*);
// FUNCTION: SpinTires.exe 0x0088b9d0 _FUN_0088b9d0 size=32
// RELOC: 0x18 REL32 _FUN_0088a840
extern "C" void __cdecl FUN_0088b9d0(void* a, int n, void* c) {
    if (n > 1) W30Wrap_0088b9d0(a, 0, n - 1, c);
}

extern "C" void __cdecl W30Wrap_0088b9f0(void*, int, int, void*, void*);
// FUNCTION: SpinTires.exe 0x0088b9f0 _FUN_0088b9f0 size=37
// RELOC: 0x1d REL32 _FUN_0088acf0
extern "C" void __cdecl FUN_0088b9f0(void* a, int n, void* c, void* d) {
    if (n > 1) W30Wrap_0088b9f0(a, 0, n - 1, c, d);
}

extern "C" void __fastcall W30Tail_00892b50(void*);
// FUNCTION: SpinTires.exe 0x00892150 ?call_00892150@@YAXPAX@Z size=9
// RELOC: 0x5 REL32 FUN_00892b50
void __cdecl call_00892150(void* p) { W30Tail_00892b50(p); }

struct AgRelVec_008921a0 { void* m_data; u32 m_count; u32 m_cap; };
// FUNCTION: SpinTires.exe 0x008921a0 _FUN_008921a0 size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
extern "C" void __cdecl FUN_008921a0(AgRelVec_008921a0* self) {
    self->m_count = 0;
    u32 cap = self->m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(self->m_data, (cap & 0x3fffffffu) * 4);
    }
    self->m_data = 0; self->m_cap = 0x80000000u;
}

struct AgRelVec_00892580 { void* m_data; u32 m_count; u32 m_cap; void Release(); };
// FUNCTION: SpinTires.exe 0x00892580 ?Release@AgRelVec_00892580@@QAEXXZ size=62
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x29 DIR32 _g_exe_00c9d034
void AgRelVec_00892580::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(m_data, (cap & 0x3fffffffu) * 6);
    }
    m_data = 0; m_cap = 0x80000000u;
}

struct AgRelVec_00892690 { void* m_data; u32 m_count; u32 m_cap; void Release(); };
// FUNCTION: SpinTires.exe 0x00892690 ?Release@AgRelVec_00892690@@QAEXXZ size=62
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x29 DIR32 _g_exe_00c9d034
void AgRelVec_00892690::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(m_data, (cap & 0x3fffffffu) * 6);
    }
    m_data = 0; m_cap = 0x80000000u;
}

struct RefSlot_00894d40 { void* m_p; void Assign(void* p); };
// FUNCTION: SpinTires.exe 0x00894d40 ?Assign@RefSlot_00894d40@@QAEXPAX@Z size=37
// RELOC: 0xf REL32 @FUN_00595340@4
// RELOC: 0x1a REL32 @FUN_005953e0@4
extern "C" void __fastcall W30RefA_595340(void*);
extern "C" void __fastcall W30RefB_5953e0(void*);
void RefSlot_00894d40::Assign(void* p) {
    if (p) W30RefA_595340(p);
    void* old = m_p;
    if (old) W30RefB_5953e0(old);
    m_p = p;
}

// === WAVE 30 END ===

// === WAVE 31 HARVEST BEGIN ===
extern "C" unsigned long g_AK_TlsIdx_cba834; // 0x00cba834
extern "C" char g_AK_Alloc_c9d034[];          // 0x00c9d034
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" void __fastcall FUN_005953e0(void* p);
extern "C" void __fastcall FUN_00595340(void* p);

struct W31_Alloc2AK {
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(void* p, u32 size);
    virtual void Slot3(); virtual void Deallocate(void* p, u32 size);
};
struct W31_AKVt2 { virtual void m0(); virtual void m1(); virtual void m2(void* p, u32 n); };
struct W31_AgVt2 { virtual void m0(); virtual void m1(); virtual void m2(void* p, u32 n); };
struct W31_AgCtx2 { u8 m_pad00[0x2c]; W31_AgVt2* m_vt; };
DECOMP_OFFSET_ASSERT(W31_AgCtx2, m_vt, 0x2c);

// 0x00889010: CapGrowArg<Tag,6>::Grow twin of exe_al.
struct W31_CapGrowTagAK {};
template <typename T, unsigned Elem> struct W31_CapGrowArg {
    s32 m_a; s32 m_count; u32 m_cap;
    int Grow(W31_Alloc2AK* alloc, int need);
};
template <typename T, unsigned Elem> int W31_CapGrowArg<T, Elem>::Grow(W31_Alloc2AK* alloc, int need) {
    int cap = m_cap & 0x3fffffff;
    if (cap < need) {
        cap += cap;
        if (need >= cap) cap = need;
        return FUN_005973d0(alloc, this, cap, Elem);
    }
    return 0;
}

// 0x00889190: intrusive RB tree Unlink twin of exe_q::Unlink610a.
struct W31_Unlink610a {
    void* m_root;
    u8 m_pad[0x600];
    W31_Unlink610a* m_left;   // +0x604
    W31_Unlink610a* m_right;  // +0x608
    u8 m_tail[0x610 - 0x60c];
    void Unlink(W31_Unlink610a* node);
};
DECOMP_OFFSET_ASSERT(W31_Unlink610a, m_left, 0x604);
DECOMP_OFFSET_ASSERT(W31_Unlink610a, m_right, 0x608);
DECOMP_SIZE_ASSERT(W31_Unlink610a, 0x610);

// 0x0088a4e0: wrapped Grow call twin of w30::WrapA005b2220.
struct W31_GrowTargetAK { void Grow(void* alloc, u32 a, u32 b); };
struct W31_WrapGrowAK { void Call(u32 a, u32 b); };

// 0x0088a660: Push2Alloc<8> twin of exe_r.
template <int ELEM, int TAG> struct W31_Push2AllocAK {
    u32* m_first; u32 m_count; u32 m_cap;
    void Push(void* alloc, const u32* src);
};
template <int ELEM, int TAG> void W31_Push2AllocAK<ELEM, TAG>::Push(void* alloc, const u32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) FUN_00597460(alloc, this, ELEM);
    u32* dst = m_first + m_count * (ELEM / 4);
    if (dst != 0) { dst[0] = src[0]; dst[1] = src[1]; }
    ++m_count;
}

// 0x0088a7b0: GridWrite48 twin of exe_p.
struct W31_GridWrite48 { u8* m_data; int m_index; void Write(int index, int key, int value); };

// 0x0088b120: OwnerC::Pop twin of exe_r.
struct W31_InnerCAK { u8 m_pad[0x60c]; s32 m_refs; };
DECOMP_OFFSET_ASSERT(W31_InnerCAK, m_refs, 0x60c);
struct W31_NodeCAK {
    W31_NodeCAK* m_next; W31_NodeCAK* m_prev;
    u8 m_pad[0x18];
    W31_InnerCAK* m_owner;   // +0x20
};
DECOMP_OFFSET_ASSERT(W31_NodeCAK, m_owner, 0x20);
struct W31_OwnerCAK {
    u32 m_pad00;
    void* m_head;            // +0x04
    s32 m_count;             // +0x08
    void Pop(W31_NodeCAK* n);
};
DECOMP_OFFSET_ASSERT(W31_OwnerCAK, m_head, 0x04);
DECOMP_OFFSET_ASSERT(W31_OwnerCAK, m_count, 0x08);

// 0x0088b3d0: PushCopy8 twin of exe_p (check=true).
struct W31_Elem8AK { u32 m0; u32 m4; };
template <typename T>
__forceinline void W31_PushBackCopyAK(T** data, u32* count, u32* cap, void* alloc, int elem_size, const T* src, bool check) {
    if (*count == (*cap & 0x3fffffffu)) FUN_00597460(alloc, data, elem_size);
    void* p = (void*)(*data + *count);
    if (!check || p) *reinterpret_cast<T*>(p) = *src;
    ++*count;
}
struct W31_PushCopy8AK { W31_Elem8AK* m_data; u32 m_count; u32 m_capacity; void Push(const W31_Elem8AK* src); };

// 0x0088b450: ReserveAddImpl twin of exe_p.
template <typename T>
__forceinline T* W31_ReserveAddImplAK(T** data, u32* count, u32* cap, void* alloc, int elem_size, int n) {
    u32 c = *count;
    int need = (int)c + n;
    int capacity = (int)(*cap & 0x3fffffffu);
    if (capacity < need) {
        int want = capacity + capacity;
        if (need >= want) want = need;
        FUN_005973d0(alloc, data, want, elem_size);
    }
    *count += n;
    return *data + c;
}
struct W31_Elem48AK { u8 m_a[0x30]; };
struct W31_ReserveAdd48AK { W31_Elem48AK* m_data; u32 m_count; u32 m_capacity; W31_Elem48AK* Add(int n); };

// 0x0088ba20: SpliceLoopClear<0x604,7>::Drain twin of exe_r.
template <int OFF, int TAG> struct W31_SpliceNodeAK {
    u8 m_pad[OFF];
    W31_SpliceNodeAK* m_prev;   // +OFF
    W31_SpliceNodeAK* m_next;   // +OFF+4
};
typedef W31_SpliceNodeAK<0x604, 7> W31_SpliceNodeAKCheck;
DECOMP_OFFSET_ASSERT(W31_SpliceNodeAKCheck, m_prev, 0x604);
DECOMP_OFFSET_ASSERT(W31_SpliceNodeAKCheck, m_next, 0x608);
template <int OFF, int TAG> struct W31_SpliceLoopClear {
    W31_SpliceNodeAK<OFF, TAG>* m_head; u32 m_d4; u32 m_d8;
    void Drain();
};
template <int OFF, int TAG> void W31_SpliceLoopClear<OFF, TAG>::Drain() {
    while (m_head != 0) {
        W31_SpliceNodeAK<OFF, TAG>* n = m_head;
        if (n->m_prev != 0) n->m_prev->m_next = n->m_next;
        else m_head = n->m_next;
        if (n->m_next != 0) n->m_next->m_prev = n->m_prev;
        ((W31_Alloc2AK*)&g_AK_Alloc_c9d034)->Slot2(n, OFF + 0xc);
    }
    m_d4 = 0;
    m_d8 = 0;
}

// 0x0088bd00: Vec8Push<Tag,6>::Push twin of exe_al.
struct W31_Elem8Pair { void* m_a; u32 m_b; };
template <typename T, unsigned N> struct W31_Vec8Push {
    W31_Elem8Pair* m_data; s32 m_count; s32 m_cap;
    int Push(void* v);
};
template <typename T, unsigned N> int W31_Vec8Push<T, N>::Push(void* v) {
    W31_Elem8Pair tmp; tmp.m_a = v; tmp.m_b = N;
    if (m_count == (m_cap & 0x3fffffff)) FUN_00597460(&g_AK_Alloc_c9d034, this, 8);
    W31_Elem8Pair* e = m_data + m_count;
    if (e) *e = tmp;
    m_count++;
    return 0;
}
struct W31_Vec8PushTagAK {};

// 0x0088d6f0: AgTlsVec<4,12,1>::Detach twin of exe_ag.
struct W31_AgTlsVec {
    void* m_data; u32 m_count; u32 m_cap;
    W31_AgTlsVec* Detach(u32 flags);
};

// FUNCTION: SpinTires.exe 0x00889010 ?Grow@?$W31_CapGrowArg@UW31_CapGrowTagAK@@$05@@QAEHPAUW31_Alloc2AK@@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template int W31_CapGrowArg<W31_CapGrowTagAK, 6>::Grow(W31_Alloc2AK*, int);

// FUNCTION: SpinTires.exe 0x00889190 ?Unlink@W31_Unlink610a@@QAEXPAU1@@Z size=82
// RELOC: 0x41 DIR32 _g_AK_Alloc_c9d034
// RELOC: 0x49 DIR32 _g_AK_Alloc_c9d034
void W31_Unlink610a::Unlink(W31_Unlink610a* node) {
    if (node->m_left != 0) node->m_left->m_right = node->m_right;
    else m_root = node->m_right;
    W31_Unlink610a* next = node->m_right;
    if (next != 0) next->m_left = node->m_left;
    ((W31_Alloc2AK*)&g_AK_Alloc_c9d034)->Slot2(node, 0x610);
}

// FUNCTION: SpinTires.exe 0x0088a4e0 ?Call@W31_WrapGrowAK@@QAEXII@Z size=23
// RELOC: 0xb DIR32 _g_AK_Alloc_c9d034
// RELOC: 0x10 REL32 ?Grow@W31_GrowTargetAK@@QAEXPAXII@Z
void W31_WrapGrowAK::Call(u32 a, u32 b) {
    ((W31_GrowTargetAK*)this)->Grow(&g_AK_Alloc_c9d034, a, b);
}

// FUNCTION: SpinTires.exe 0x0088a660 ?Push@?$W31_Push2AllocAK@$07$00@@QAEXPAXPBI@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
template void W31_Push2AllocAK<8, 1>::Push(void*, const u32*);

// FUNCTION: SpinTires.exe 0x0088a7b0 ?Write@W31_GridWrite48@@QAEXHHH@Z size=44
void W31_GridWrite48::Write(int index, int key, int value) {
    int eq = (*(s32*)(m_data + index * 48 + 0x28) == key) ? 1 : 0;
    *(s32*)(m_data + index * 48 + 0x24 + eq * 4) = value;
}

// FUNCTION: SpinTires.exe 0x0088b120 ?Pop@W31_OwnerCAK@@QAEXPAUW31_NodeCAK@@@Z size=58
// RELOC: 0x33 REL32 _FUN_00889190@4
extern "C" void __stdcall FUN_00889190(void*);
void W31_OwnerCAK::Pop(W31_NodeCAK* n) {
    W31_NodeCAK* next = n->m_next;
    W31_NodeCAK* prev = n->m_prev;
    if (next != 0) next->m_prev = prev;
    if (prev != 0) prev->m_next = next;
    else m_head = next;
    m_count += -1;
    W31_InnerCAK* owner = n->m_owner;
    if ((owner->m_refs += -1) == 0) {
        FUN_00889190(owner);
    }
}

// FUNCTION: SpinTires.exe 0x0088b3d0 ?Push@W31_PushCopy8AK@@QAEXPBUW31_Elem8AK@@@Z size=65
// RELOC: 0x14 DIR32 _g_AK_Alloc_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
void W31_PushCopy8AK::Push(const W31_Elem8AK* src) {
    W31_PushBackCopyAK(&m_data, &m_count, &m_capacity, &g_AK_Alloc_c9d034, 8, src, true);
}

// FUNCTION: SpinTires.exe 0x0088b450 ?Add@W31_ReserveAdd48AK@@QAEPAUW31_Elem48AK@@H@Z size=69
// RELOC: 0x28 DIR32 _g_AK_Alloc_c9d034
// RELOC: 0x2d REL32 _FUN_005973d0
W31_Elem48AK* W31_ReserveAdd48AK::Add(int n) {
    return W31_ReserveAddImplAK(&m_data, &m_count, &m_capacity, &g_AK_Alloc_c9d034, 0x30, n);
}

// FUNCTION: SpinTires.exe 0x0088ba20 ?Drain@?$W31_SpliceLoopClear@$0GAE@$06@@QAEXXZ size=106
// RELOC: 0x4f DIR32 _g_AK_Alloc_c9d034
// RELOC: 0x57 DIR32 _g_AK_Alloc_c9d034
template void W31_SpliceLoopClear<0x604, 7>::Drain();
// FUNCTION: SpinTires.exe 0x0088ba90 ?Drain@?$W31_SpliceLoopClear@$0KAE@$06@@QAEXXZ size=106
// RELOC: 0x4f DIR32 _g_AK_Alloc_c9d034
// RELOC: 0x57 DIR32 _g_AK_Alloc_c9d034
template void W31_SpliceLoopClear<0xa04, 7>::Drain();

// --- Wave 38: PushBackPtr variant (shape twin 0x005e65c0, elem 0x50) ---
struct AkElem50 { u8 m_a[0x50]; };
struct AkPush50_894fa0 { AkElem50* m_data; u32 m_count; u32 m_capacity; AkElem50* Push(); };
DECOMP_OFFSET_ASSERT(AkPush50_894fa0, m_capacity, 0x08);
template<class T>
__forceinline T* AkPushBackPtr(T** data, u32* count, u32* cap, void* alloc) {
    if (*count == (*cap & 0x3fffffffu)) {
        FUN_00597460(alloc, data, sizeof(T));
    }
    return *data + (*count)++;
}
// FUNCTION: SpinTires.exe 0x00894fa0 ?Push@AkPush50_894fa0@@QAEPAUAkElem50@@XZ size=49
// RELOC: 0x14 DIR32 _g_AK_Alloc_c9d034
// RELOC: 0x19 REL32 FUN_00597460
AkElem50* AkPush50_894fa0::Push() {
    return AkPushBackPtr(&m_data, &m_count, &m_capacity, &g_AK_Alloc_c9d034);
}

// --- Wave 38: VtDrain::Destroy variant (shape twin 0x00623070) ---
extern "C" u32 g_AK_VtC10EF4;
extern "C" u32 g_AK_VtBECE58;
extern "C" void __fastcall FUN_0088ba90(void*);
extern "C" void __fastcall FUN_0088b210(void*);
extern "C" void __fastcall FUN_0088ba20(void*);
extern "C" void __fastcall FUN_0088b160(void*);
struct AkVtDrainDestroy_88c540 { void* m_vptr; void Destroy(); };
DECOMP_OFFSET_ASSERT(AkVtDrainDestroy_88c540, m_vptr, 0x00);
// FUNCTION: SpinTires.exe 0x0088c540 ?Destroy@AkVtDrainDestroy_88c540@@QAEXXZ size=53
// RELOC: 0xb DIR32 _g_AK_VtC10EF4
// RELOC: 0x10 REL32 ?Drain@?$W31_SpliceLoopClear@$0KAE@$06@@QAEXXZ
// RELOC: 0x17 REL32 ?Drain@?$AkDrain610@$0KAE@$0KBA@UAkTag3@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x21 REL32 ?Drain@?$W31_SpliceLoopClear@$0GAE@$06@@QAEXXZ
// RELOC: 0x28 REL32 ?Drain@?$AkDrain610@$0GAE@$0GBA@UAkTag2@exe_ak@@@exe_ak@@QAEXXZ
// RELOC: 0x2f DIR32 _g_AK_VtBECE58
void AkVtDrainDestroy_88c540::Destroy() {
    m_vptr = (void*)&g_AK_VtC10EF4;
    FUN_0088ba90((u8*)this + 0x18);
    FUN_0088b210((u8*)this + 0x18);
    FUN_0088ba20((u8*)this + 0x8);
    FUN_0088b160((u8*)this + 0x8);
    m_vptr = (void*)&g_AK_VtBECE58;
}

// FUNCTION: SpinTires.exe 0x0088bd00 ?Push@?$W31_Vec8Push@UW31_Vec8PushTagAK@@$05@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AK_Alloc_c9d034
// RELOC: 0x24 REL32 _FUN_00597460
template int W31_Vec8Push<W31_Vec8PushTagAK, 6>::Push(void*);

// FUNCTION: SpinTires.exe 0x0088d6f0 ?Detach@W31_AgTlsVec@@QAEPAU1@I@Z size=98
// RELOC: 0x13 DIR32 _g_AK_Alloc_c9d034
// RELOC: 0x28 DIR32 _g_AK_Alloc_c9d034
// RELOC: 0x44 DIR32 _g_AK_TlsIdx_cba834
// RELOC: 0x4b DIR32 __imp__TlsGetValue@4
W31_AgTlsVec* W31_AgTlsVec::Detach(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((W31_Alloc2AK*)&g_AK_Alloc_c9d034)->Deallocate(m_data, (cap & 0x3fffffffu) * 4);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        W31_AgCtx2* ctx = (W31_AgCtx2*)TlsGetValue(g_AK_TlsIdx_cba834);
        ctx->m_vt->m2(this, 12);
    }
    return this;
}

// === WAVE 31 PART 2 ===
// 0x008924c0: AgRelVec<6>::RelAlloc twin of exe_ag.
struct W31_AgRelVec6 {
    void* m_data; u32 m_count; u32 m_cap;
    void RelAlloc(W31_Alloc2AK* alloc);
};

// 0x00892540: PtrHolderFlag::Release twin of exe_o.
struct W31_TlsAllocVtAK { u8 m_pad[8]; void (__stdcall* m_free)(void*, u32); };
DECOMP_OFFSET_ASSERT(W31_TlsAllocVtAK, m_free, 8);
struct W31_TlsAllocObjAK { W31_TlsAllocVtAK* m_vt; };
struct W31_TlsBlockHeaderAK { u8 m_pad00[0x2c]; W31_TlsAllocObjAK* m_heap; };
DECOMP_OFFSET_ASSERT(W31_TlsBlockHeaderAK, m_heap, 0x2c);
template <int Tag> struct W31_PtrHolderFlagAK {
    void* m_p;
    void* Release(bool freeBlock);
};

// 0x00892600 / 0x00892740: clear pointer array / vector twins of exe_o.
template <int Tag> void __cdecl W31_ClearPtrArrayAK(void** data, int size);
template <int Tag> struct W31_PtrVecTAK {
    void** m_data; int m_size;
    void Clear();
};

// 0x00892db0 / 0x00893150 / 0x008931c0: RefVecT twins of exe_x.
template <int Tag> struct W31_RefVecTAK {
    void** m_first; int m_count; u32 m_cap;
    void ClearAndRelease(W31_Alloc2AK* alloc);
    void ClearAndReleaseGlobal();
};
template <int Tag> void W31_RefVecTAK<Tag>::ClearAndRelease(W31_Alloc2AK* alloc) {
    void** base = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            void* p = base[i];
            if (p) FUN_005953e0(p);
            base[i] = 0;
        } while (--i >= 0);
    }
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        alloc->Deallocate(m_first, (cap & 0x3fffffff) * 4);
    }
    m_cap = 0x80000000;
    m_first = 0;
}
template <int Tag> void W31_RefVecTAK<Tag>::ClearAndReleaseGlobal() {
    void** base = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            void* p = base[i];
            if (p) FUN_005953e0(p);
            base[i] = 0;
        } while (--i >= 0);
    }
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        W31_Alloc2AK* alloc = (W31_Alloc2AK*)&g_AK_Alloc_c9d034;
        alloc->Deallocate(m_first, (cap & 0x3fffffff) * 4);
    }
    m_cap = 0x80000000;
    m_first = 0;
}

// 0x00894bc0 / 0x00894c20: ResizeFillAlloc / ResizeFill twins of exe_r.
template <int ELEM, int TAG> struct W31_ResizeFillAllocAK {
    u32* m_first; u32 m_count; u32 m_cap;
    void Resize(void* alloc, int n, const u32* value);
};
template <int ELEM, int TAG> struct W31_ResizeFillAK {
    u32* m_first; u32 m_count; u32 m_cap;
    void Resize(int n, const u32* value);
};
template <int ELEM, int TAG> void W31_ResizeFillAllocAK<ELEM, TAG>::Resize(void* alloc, int n, const u32* value) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0(alloc, this, cap, ELEM);
    }
    int old = m_count;
    int add = n - old;
    u32* dst = m_first + old * (ELEM / 4);
    for (int i = 0; i < add; ++i) dst[i] = *value;
    m_count = n;
}
template <int ELEM, int TAG> void W31_ResizeFillAK<ELEM, TAG>::Resize(int n, const u32* value) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0(&g_AK_Alloc_c9d034, this, cap, ELEM);
    }
    int old = m_count;
    int add = n - old;
    u32* dst = m_first + old * (ELEM / 4);
    for (int i = 0; i < add; ++i) dst[i] = *value;
    m_count = n;
}

// 0x00894c80 / 0x00894ce0: AssignFill twins of exe_aw.
template <int ElemSize, int Tag> struct W31_AssignFillAK {
    u8* m_data; int m_size; int m_capacity;
    void AssignCtx(int* ctx, int n, const u8* value);
    void AssignGlobal(int n, const u8* value);
private:
    __forceinline void Impl(int* ctx, int n, const u8* value) {
        int cap0 = m_capacity & 0x3fffffff;
        if (cap0 < n) {
            int cap = cap0 * 2;
            if (n >= cap) cap = n;
            FUN_005973d0(ctx, this, cap, ElemSize);
        }
        int old = m_size;
        int count = n - old;
        u8* base = m_data + old;
        for (int i = 0; i < count; ++i) base[i] = *value;
        m_size = n;
    }
};
template <int ElemSize, int Tag> void W31_AssignFillAK<ElemSize, Tag>::AssignCtx(int* ctx, int n, const u8* value) { Impl(ctx, n, value); }
template <int ElemSize, int Tag> void W31_AssignFillAK<ElemSize, Tag>::AssignGlobal(int n, const u8* value) { Impl((int*)0x00c9d034, n, value); }

// 0x00894e00 / 0x00894f60: AssignPtr / CopyPtrN twins of exe_o.
struct W31_AssignPtrAK { void* m_p; void* Assign(void* p); };
void __cdecl W31_CopyPtrNAK(void* dst, int count, const void* src);

// 0x00895880: Destroy_9ce0 twin of exe_ah.
struct W31_Item8AK { u8 m_a[8]; };
void __cdecl W31_DestroyStride50AK(W31_Item8AK* p, int n);

// FUNCTION: SpinTires.exe 0x008924c0 ?RelAlloc@W31_AgRelVec6@@QAEXPAUW31_Alloc2AK@@@Z size=59
void W31_AgRelVec6::RelAlloc(W31_Alloc2AK* alloc) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) alloc->Deallocate(m_data, (cap & 0x3fffffffu) * 6);
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00892540 ?Release@?$W31_PtrHolderFlagAK@$00@@QAEPAX_N@Z size=58
// RELOC: 0xa REL32 @FUN_005953e0@4
// RELOC: 0x1c DIR32 _g_AK_TlsIdx_cba834
// RELOC: 0x23 DIR32 __imp__TlsGetValue@4
template <int Tag> void* W31_PtrHolderFlagAK<Tag>::Release(bool freeBlock) {
    void* p = m_p;
    if (p) FUN_005953e0(p);
    m_p = 0;
    if (freeBlock & 1) {
        W31_TlsBlockHeaderAK* tb = (W31_TlsBlockHeaderAK*)TlsGetValue(g_AK_TlsIdx_cba834);
        tb->m_heap->m_vt->m_free(this, 4);
    }
    return this;
}
template struct W31_PtrHolderFlagAK<1>;

// FUNCTION: SpinTires.exe 0x00892600 ??$W31_ClearPtrArrayAK@$00@@YAXPAPAXH@Z size=44
// RELOC: 0x18 REL32 @FUN_005953e0@4
template <int Tag> void __cdecl W31_ClearPtrArrayAK(void** data, int size) {
    for (int i = size - 1; i >= 0; --i) {
        void* p = data[i];
        if (p) FUN_005953e0(p);
        data[i] = 0;
    }
}
template void __cdecl W31_ClearPtrArrayAK<1>(void**, int);

// FUNCTION: SpinTires.exe 0x00892740 ?Clear@?$W31_PtrVecTAK@$00@@QAEXXZ size=52
// RELOC: 0x18 REL32 @FUN_005953e0@4
template <int Tag> void W31_PtrVecTAK<Tag>::Clear() {
    void** data = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        void* p = data[i];
        if (p) FUN_005953e0(p);
        data[i] = 0;
    }
    m_size = 0;
}
template struct W31_PtrVecTAK<1>;

// FUNCTION: SpinTires.exe 0x00892db0 ?ClearAndRelease@?$W31_RefVecTAK@$0ND@@@QAEXPAUW31_Alloc2AK@@@Z size=99
// RELOC: 0x18 REL32 @FUN_005953e0@4
template void W31_RefVecTAK<211>::ClearAndRelease(W31_Alloc2AK*);

// FUNCTION: SpinTires.exe 0x00893150 ?ClearAndReleaseGlobal@?$W31_RefVecTAK@$0NE@@@QAEXXZ size=102
// RELOC: 0x18 REL32 @FUN_005953e0@4
// RELOC: 0x3e DIR32 _g_AK_Alloc_c9d034
// RELOC: 0x53 DIR32 _g_AK_Alloc_c9d034
template void W31_RefVecTAK<212>::ClearAndReleaseGlobal();
// FUNCTION: SpinTires.exe 0x008931c0 ?ClearAndReleaseGlobal@?$W31_RefVecTAK@$0NF@@@QAEXXZ size=102
// RELOC: 0x18 REL32 @FUN_005953e0@4
// RELOC: 0x3e DIR32 _g_AK_Alloc_c9d034
// RELOC: 0x53 DIR32 _g_AK_Alloc_c9d034
template void W31_RefVecTAK<213>::ClearAndReleaseGlobal();

// FUNCTION: SpinTires.exe 0x00894bc0 ?Resize@?$W31_ResizeFillAllocAK@$03$00@@QAEXPAXHPBI@Z size=89
// RELOC: 0x26 REL32 _FUN_005973d0
template void W31_ResizeFillAllocAK<4, 1>::Resize(void*, int, const u32*);
// FUNCTION: SpinTires.exe 0x00894c20 ?Resize@?$W31_ResizeFillAK@$03$00@@QAEXHPBI@Z size=89
// RELOC: 0x21 DIR32 _g_AK_Alloc_c9d034
// RELOC: 0x26 REL32 _FUN_005973d0
template void W31_ResizeFillAK<4, 1>::Resize(int, const u32*);

// FUNCTION: SpinTires.exe 0x00894c80 ?AssignCtx@?$W31_AssignFillAK@$00$00@@QAEXPAHHPBE@Z size=88
// RELOC: 0x27 REL32 _FUN_005973d0
template void W31_AssignFillAK<1, 1>::AssignCtx(int*, int, const u8*);
// FUNCTION: SpinTires.exe 0x00894ce0 ?AssignGlobal@?$W31_AssignFillAK@$00$01@@QAEXHPBE@Z size=88
// RELOC: 0x27 REL32 _FUN_005973d0
template void W31_AssignFillAK<1, 2>::AssignGlobal(int, const u8*);

// FUNCTION: SpinTires.exe 0x00894e00 ?Assign@W31_AssignPtrAK@@QAEPAXPAX@Z size=28
// RELOC: 0xf REL32 @FUN_00595340@4
void* W31_AssignPtrAK::Assign(void* p) {
    if (p) FUN_00595340(p);
    m_p = p;
    return this;
}

// FUNCTION: SpinTires.exe 0x00894f60 ?W31_CopyPtrNAK@@YAXPAXHPBX@Z size=52
// RELOC: 0x20 REL32 @FUN_00595340@4
void __cdecl W31_CopyPtrNAK(void* dst, int count, const void* src) {
    if (count > 0) {
        for (int i = count; i != 0; --i) {
            if (dst) {
                void* p = *(void* const*)src;
                if (p) FUN_00595340(p);
                *(void**)dst = *(void* const*)src;
            }
            dst = (u8*)dst + 4;
        }
    }
}

// FUNCTION: SpinTires.exe 0x00895880 ?W31_DestroyStride50AK@@YAXPAUW31_Item8AK@@H@Z size=38
// RELOC: 0x17 REL32 @FUN_00895750@4
extern "C" void __fastcall FUN_00895750(void*);
void __cdecl W31_DestroyStride50AK(W31_Item8AK* p, int n) {
    if (n > 0) {
        do {
            if (p) FUN_00895750(p);
            p = (W31_Item8AK*)((u8*)p + 0x50);
        } while (--n);
    }
}
// === WAVE 31 END ===

// === WAVE 38 BEGIN ===
#include "exe/hk_bvh_w38.h"

// FUNCTION: SpinTires.exe 0x0088a840 ??$quickSortRecursive@HUCompareAabbMetric@hk_bvh_w38@@@hk_bvh_w38@@YAXPAHHHUCompareAabbMetric@0@@Z size=1200
template void hk_bvh_w38::quickSortRecursive<int, hk_bvh_w38::CompareAabbMetric>(
    int*, int, int, hk_bvh_w38::CompareAabbMetric);

// FUNCTION: SpinTires.exe 0x0088acf0 ??$quickSortRecursive@HUCompareAabbCenterAxis@hk_bvh_w38@@@hk_bvh_w38@@YAXPAHHHUCompareAabbCenterAxis@0@@Z size=1068
// RELOC: 0x08 DIR32 _g_hkHalf_00bed080 addend=0xc
// RELOC: 0x11 DIR32 _g_hkHalf_00bed080 addend=0x8
// RELOC: 0x1d DIR32 _g_hkHalf_00bed080 addend=0x4
// RELOC: 0x24 DIR32 _g_hkHalf_00bed080
// RELOC: 0x3b7 DIR32 _g_hkHalf_00bed080 addend=0xc
// RELOC: 0x3bd DIR32 _g_hkHalf_00bed080 addend=0x8
// RELOC: 0x3c3 DIR32 _g_hkHalf_00bed080 addend=0x4
// RELOC: 0x3c9 DIR32 _g_hkHalf_00bed080
// RELOC: 0x3f5 DIR32 _g_hkHalf_00bed080 addend=0xc
// RELOC: 0x3fb DIR32 _g_hkHalf_00bed080 addend=0x8
// RELOC: 0x404 DIR32 _g_hkHalf_00bed080 addend=0x4
// RELOC: 0x40a DIR32 _g_hkHalf_00bed080
template void hk_bvh_w38::quickSortRecursive<int, hk_bvh_w38::CompareAabbCenterAxis>(
    int*, int, int, hk_bvh_w38::CompareAabbCenterAxis);

// FUNCTION: SpinTires.exe 0x00889bd0 ??$chooseBestChild@$00@hk_bvh_w38@@YGHPBUHkAabb@0@00@Z size=703
template int __stdcall hk_bvh_w38::chooseBestChild<1>(
    const hk_bvh_w38::HkAabb*, const hk_bvh_w38::HkAabb*, const hk_bvh_w38::HkAabb*);
// === WAVE 38 END ===

// Wave 39 skipped twin candidate (evidence only, not annotated):
// - 0x0088c640 (35 B, template 0x005fb930 [97.5%]): register/schedule wall;
//   first differing instruction at +0x11 target `mov edx,[esi]; lea ecx,[eax+eax*2]`
//   vs compiled `mov ecx,[esi]; lea eax,[eax+eax*2]`.
// - 0x00895660 (229 B, exact-byte twin of 0x00837b60): CRACKED in Wave 41 via
//   a float zero local `z` plus a pointer alias `float* p = &m40; *p = z; ...`.
// ---------------------------------------------------------------------------
// Wave 41: Camera::Init twin of 0x00837b60 (pointer-alias store ordering).
extern "C" float g_AK_F_becfa0;
extern "C" float g_AK_F_bed100;
extern "C" float g_AK_F_bed104;
extern "C" float g_AK_F_bed108;
extern "C" float g_AK_F_bed110;
extern "C" float g_AK_F_bed114;
extern "C" float g_AK_F_bed118;
extern "C" float g_AK_F_bed120;
extern "C" float g_AK_F_bed124;
extern "C" float g_AK_F_bed128;
struct __declspec(align(16)) AkCameraBasis {
    float x, y, z, w;
};
struct AkCamera {
    u8 m_pad00[0x10];           // +0x00..+0x0f
    AkCameraBasis m_basis[3];   // +0x10..+0x3f
    float m40;                  // +0x40
    float m44;                  // +0x44
    float m48;                  // +0x48
    float m4c;                  // +0x4c
    AkCamera* Init_895660();
};
DECOMP_OFFSET_ASSERT(AkCamera, m_basis, 0x10);
DECOMP_OFFSET_ASSERT(AkCamera, m40, 0x40);
DECOMP_OFFSET_ASSERT(AkCamera, m4c, 0x4c);
// FUNCTION: SpinTires.exe 0x00895660 ?Init_895660@AkCamera@@QAEPAU1@XZ size=229
// RELOC: 0xb DIR32 _g_AK_F_becfa0
// RELOC: 0x17 DIR32 _g_AK_F_bed100
// RELOC: 0x25 DIR32 _g_AK_F_bed104
// RELOC: 0x33 DIR32 _g_AK_F_bed108
// RELOC: 0x45 DIR32 _g_AK_F_bed110
// RELOC: 0x4f DIR32 _g_AK_F_bed114
// RELOC: 0x59 DIR32 _g_AK_F_bed118
// RELOC: 0x67 DIR32 _g_AK_F_bed120
// RELOC: 0x71 DIR32 _g_AK_F_bed124
// RELOC: 0x7b DIR32 _g_AK_F_bed128
AkCamera* AkCamera::Init_895660() {
    float a = g_AK_F_becfa0;
    float z = 0.0f;
    AkCameraBasis b[3];
    b[0].x = g_AK_F_bed100;
    b[0].y = g_AK_F_bed104;
    b[0].z = g_AK_F_bed108;
    b[0].w = a;
    b[1].x = g_AK_F_bed110;
    b[1].y = g_AK_F_bed114;
    b[1].z = g_AK_F_bed118;
    b[1].w = a;
    b[2].x = g_AK_F_bed120;
    b[2].y = g_AK_F_bed124;
    b[2].z = g_AK_F_bed128;
    b[2].w = a;
    m_basis[0] = b[0];
    m_basis[1] = b[1];
    m_basis[2] = b[2];
    float* p = &m40;
    *p = z;
    p[1] = z;
    p[2] = z;
    p[3] = z;
    return this;
}
