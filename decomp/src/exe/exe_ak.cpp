#include "exe/exe_ak.h"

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

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0088a000 ?Fill8@exe_ak@@YAXPAUElem8@1@HPBU21@@Z
void Fill8(Elem8* dst, int count, const Elem8* src) {
    if (count > 0) {
        do {
            if (dst)
                *dst = *src;
            ++dst;
        } while (--count);
    }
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

} // namespace exe_ak
