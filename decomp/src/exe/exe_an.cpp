#include "exe/exe_an.h"

extern "C" u32 g_AN_Vtbl_c164fc;
extern "C" u32 g_AN_Vtbl_c16504;
extern "C" u32 g_AN_Vtbl_c1653c;
extern "C" u32 g_AN_Vtbl_c165b4;
extern "C" u32 g_AN_Vtbl_c166c4;
extern "C" u32 g_AN_Vtbl_c16b7c;
extern "C" u32 g_AN_Vtbl_c16c2c;
extern "C" u32 g_AN_Vtbl_c17360;
extern "C" u32 g_AN_Vtbl_c1767c;
extern "C" u32 g_AN_Vtbl_c17730;
extern "C" u32 g_AN_Vtbl_c16614;
extern "C" u32 g_AN_Vtbl_c177dc;
extern "C" u32 g_AN_Vtbl_c17a3c;
extern "C" u32 g_AN_Vtbl_c1799c;
extern "C" u32 g_AN_Vtbl_c17adc;
extern "C" u32 g_AN_Vtbl_c17b7c;
extern "C" u32 g_AN_Vtbl_c17c1c;
extern "C" u32 g_AN_Vtbl_c17cbc;
extern "C" u32 g_AN_Vtbl_c17d5c;
extern "C" u32 g_AN_Vtbl_c168e8;

namespace exe_an {

// FUNCTION: SpinTires.exe 0x008e0c60 ?Init59_8e0c60@VtblInit@exe_an@@QAEAAU12@XZ
// RELOC: 0x6 DIR32 _g_AN_Vtbl_c164fc
VtblInit& VtblInit::Init59_8e0c60() {
    m_vtable = &g_AN_Vtbl_c164fc;
    m_type = 0;
    m_8 = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e0ca0 ?Init60_8e0ca0@VtblInit@exe_an@@QAEAAU12@XZ
// RELOC: 0xd DIR32 _g_AN_Vtbl_c16504
VtblInit& VtblInit::Init60_8e0ca0() {
    m_type = 0;
    m_8 = 0;
    m_vtable = &g_AN_Vtbl_c16504;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e0cd0 ?Init61_8e0cd0@VtblInit@exe_an@@QAEAAU12@XZ
// RELOC: 0xd DIR32 _g_AN_Vtbl_c1653c
VtblInit& VtblInit::Init61_8e0cd0() {
    m_type = 0;
    m_8 = 0;
    m_vtable = &g_AN_Vtbl_c1653c;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e0d00 ?Init62_8e0d00@VtblInit@exe_an@@QAEAAU12@XZ
// RELOC: 0xd DIR32 _g_AN_Vtbl_c165b4
VtblInit& VtblInit::Init62_8e0d00() {
    m_type = 1;
    m_vtable = &g_AN_Vtbl_c165b4;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e1530 ?Set_8e1530@Set1@exe_an@@QAEAAU12@H@Z size=11
Set1& Set1::Set_8e1530(s32 v) {
    m_v = v;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e1540 ?Init_8e1540@Zero1@exe_an@@QAEAAU12@XZ size=9
Zero1& Zero1::Init_8e1540() {
    m_v = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e1590 ?Init_8e1590@Zero1@exe_an@@QAEAAU12@XZ size=9
Zero1& Zero1::Init_8e1590() {
    m_v = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e1600 ?Init_8e1600@Zero1@exe_an@@QAEAAU12@XZ size=9
Zero1& Zero1::Init_8e1600() {
    m_v = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e1660 ?Fill4_8e1660@exe_an@@YAXPAHH0@Z size=33
void Fill4_8e1660(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++)
        dst[i] = *src;
}

// FUNCTION: SpinTires.exe 0x008e1780 ?Init103_8e1780@VtblWide@exe_an@@QAEAAU12@HH@Z
// RELOC: 0x15 DIR32 _g_AN_Vtbl_c16614
VtblWide& VtblWide::Init103_8e1780(s32 a, s32 b) {
    m_type = 0;
    m_8 = 0;
    m_vtable = &g_AN_Vtbl_c16614;
    m_c = a;
    m_10 = b;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e17b0 ?Get_8e17b0@Fib@exe_an@@QBEHH@Z size=11
s32 Fib::Get_8e17b0(int index) const {
    return m_v[index];
}

// FUNCTION: SpinTires.exe 0x008e18d0 ?End16_8e18d0@Range16@exe_an@@QAEPAUElem16@2@XZ size=9
Elem16* Range16::End16_8e18d0() {
    return m_begin + m_size;
}

// FUNCTION: SpinTires.exe 0x008e19a0 ?Set_8e19a0@Set2@exe_an@@QAEAAU12@HH@Z size=18
Set2& Set2::Set_8e19a0(s32 a, s32 b) {
    m_a = a;
    m_b = b;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e1a00 ?Init63_8e1a00@VtblInit@exe_an@@QAEAAU12@XZ
// RELOC: 0xd DIR32 _g_AN_Vtbl_c166c4
VtblInit& VtblInit::Init63_8e1a00() {
    m_type = 0;
    m_8 = 0;
    m_vtable = &g_AN_Vtbl_c166c4;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e1e00 ?End4_8e1e00@Range3@exe_an@@QAEPAHXZ size=9
s32* Range3::End4_8e1e00() {
    return m_begin + m_size;
}

// FUNCTION: SpinTires.exe 0x008e3360 ?Set_8e3360@Set2@exe_an@@QAEAAU12@HH@Z size=18
Set2& Set2::Set_8e3360(s32 a, s32 b) {
    m_a = a;
    m_b = b;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e3380 ?At8_8e3380@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8e3380(int index) {
    return m_begin + index;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008e3390 ?Copy8x2_8e3390@exe_an@@YAXPAHH0@Z
void Copy8x2_8e3390(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst += 2;
    }
}

// Residue: target `mov dword ptr [eax], 0xc168e8` vs base `mov [eax+0x10], ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x008e3740 ?Init136_8e3740@VtblWide@exe_an@@QAEAAU12@HHH@Z
// RELOC: 0x1f DIR32 _g_AN_Vtbl_c168e8
VtblWide& VtblWide::Init136_8e3740(s32 a, s32 b, s32 c) {
    m_type = 1;
    m_c = a;
    m_10 = b;
    m_vtable = &g_AN_Vtbl_c168e8;
    m_14 = 1;
    m_8 = c;
    return *this;
}

// Residue: target `mov dword ptr [eax], 0xc168e8` vs base `mov [eax+0x10], ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x008e37d0 ?Init137_8e37d0@VtblWide@exe_an@@QAEAAU12@HHH@Z
// RELOC: 0x1f DIR32 _g_AN_Vtbl_c168e8
VtblWide& VtblWide::Init137_8e37d0(s32 a, s32 b, s32 c) {
    m_type = 1;
    m_c = a;
    m_10 = b;
    m_vtable = &g_AN_Vtbl_c168e8;
    m_14 = 0;
    m_8 = c;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e3ab0 ?Init64_8e3ab0@VtblInit@exe_an@@QAEAAU12@XZ
// RELOC: 0xd DIR32 _g_AN_Vtbl_c16b7c
VtblInit& VtblInit::Init64_8e3ab0() {
    m_type = 1;
    m_vtable = &g_AN_Vtbl_c16b7c;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e3b50 ?IsZero_8e3b50@Zero1@exe_an@@QBE_NXZ size=8
bool Zero1::IsZero_8e3b50() const {
    return m_v == 0;
}

// FUNCTION: SpinTires.exe 0x008e3b70 ?Init65_8e3b70@VtblInit@exe_an@@QAEAAU12@XZ
// RELOC: 0xd DIR32 _g_AN_Vtbl_c16c2c
VtblInit& VtblInit::Init65_8e3b70() {
    m_type = 1;
    m_vtable = &g_AN_Vtbl_c16c2c;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e3ce0 ?Get_8e3ce0@Fib10@exe_an@@QBEHHH@Z size=13
s32 Fib10::Get_8e3ce0(int index, s32) const {
    return m_arr[index];
}

// FUNCTION: SpinTires.exe 0x008e6340 ?Less4_8e6340@Count8@exe_an@@QBE_NHHHH@Z size=15
bool Count8::Less4_8e6340(s32, s32, s32 c, s32) const {
    return m_count < c;
}

// FUNCTION: SpinTires.exe 0x008e6350 ?EqBig_8e6350@Pair@exe_an@@QBEHUBig16@2@@Z size=30
s32 Pair::EqBig_8e6350(Big16 other) const {
    return m_a == other.m_0 && m_b == other.m_4;
}

// FUNCTION: SpinTires.exe 0x008e63a0 ?Eq_8e63a0@Pair3C@exe_an@@QBEPA_NPA_NH@Z size=18
bool* Pair3C::Eq_8e63a0(bool* result, s32 v) const {
    *result = m_0 == v;
    return result;
}

// FUNCTION: SpinTires.exe 0x008e6500 ?Init800_8e6500@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e6500() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e6530 ?Init800_8e6530@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e6530() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e6560 ?At4_8e6560@Range3@exe_an@@QAEPAHH@Z size=12
s32* Range3::At4_8e6560(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008e6580 ?Init800_8e6580@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e6580() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e65b0 ?At4_8e65b0@Range3@exe_an@@QAEPAHH@Z size=12
s32* Range3::At4_8e65b0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008e65c0 ?At4_8e65c0@Range3@exe_an@@QAEPAHH@Z size=12
s32* Range3::At4_8e65c0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008e6610 ?Init800_8e6610@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e6610() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e6640 ?At8_8e6640@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8e6640(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008e6650 ?Init800_8e6650@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e6650() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e6680 ?At8_8e6680@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8e6680(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008e66b0 ?Init800_8e66b0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e66b0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e66e0 ?At8_8e66e0@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8e66e0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008e66f0 ?Init800_8e66f0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e66f0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e6720 ?At16_8e6720@Range16@exe_an@@QAEPAUElem16@2@H@Z size=12
Elem16* Range16::At16_8e6720(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008e6730 ?At16_8e6730@Range16@exe_an@@QAEPAUElem16@2@H@Z size=12
Elem16* Range16::At16_8e6730(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008e6750 ?Init800_8e6750@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e6750() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e6780 ?At8_8e6780@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8e6780(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008e67b0 ?Mask30_8e67b0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8e67b0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008e6810 ?Fill4_8e6810@exe_an@@YAXPAHH0@Z size=33
void Fill4_8e6810(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++)
        dst[i] = *src;
}

// FUNCTION: SpinTires.exe 0x008e6850 ?At8_8e6850@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8e6850(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008e6860 ?At8_8e6860@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8e6860(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008e6870 ?At8_8e6870@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8e6870(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008e6880 ?Mask30_8e6880@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8e6880() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008e68a0 ?Mask30_8e68a0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8e68a0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008e68b0 ?Mask30_8e68b0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8e68b0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008e68e0 ?Mask30_8e68e0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8e68e0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008e6940 ?Mask30_8e6940@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8e6940() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008e6980 ?Mask30_8e6980@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8e6980() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008e69c0 ?Mask30_8e69c0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8e69c0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008e69f0 ?ClearSize_8e69f0@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8e69f0() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008e6a20 ?Add2_8e6a20@exe_an@@YAHHH@Z size=11
s32 Add2_8e6a20(s32 a, s32 b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x008e6a50 ?Add2_8e6a50@exe_an@@YAHHH@Z size=11
s32 Add2_8e6a50(s32 a, s32 b) {
    return a + b;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008e6b20 ?Copy16Skip_8e6b20@exe_an@@YAXPAHH0@Z
void Copy16Skip_8e6b20(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        if (dst) {
            dst[0] = src[0];
            dst[2] = src[2];
            dst[3] = src[3];
            dst[4] = src[4];
            dst[5] = src[5];
        }
        dst += 6;
    }
}

// FUNCTION: SpinTires.exe 0x008e6bd0 ?Get_8e6bd0@FibC@exe_an@@QBEHH@Z size=13
s32 FibC::Get_8e6bd0(int index) const {
    return m_arr[index];
}

// FUNCTION: SpinTires.exe 0x008e6ca0 ?Init800_8e6ca0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e6ca0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e6cc0 ?Init800_8e6cc0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e6cc0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e6d00 ?Mask31Size_8e6d00@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask31Size_8e6d00() const {
    return m_size & 0x7FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008e6d10 ?At8_8e6d10@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8e6d10(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008e6d20 ?GetExtra_8e6d20@Range8@exe_an@@QBEHH@Z size=13
s32 Range8::GetExtra_8e6d20(int index) const {
    return m_begin[index].m_extra;
}

// FUNCTION: SpinTires.exe 0x008e6d30 ?GetKey_8e6d30@Range8@exe_an@@QBEHH@Z size=12
s32 Range8::GetKey_8e6d30(int index) const {
    return m_begin[index].m_key;
}

// FUNCTION: SpinTires.exe 0x008e6d40 ?CheckLE_8e6d40@Count8@exe_an@@QBEPA_NPA_NH@Z size=19
bool* Count8::CheckLE_8e6d40(bool* result, s32 v) const {
    *result = v <= m_count;
    return result;
}

// FUNCTION: SpinTires.exe 0x008e6d60 ?At8_8e6d60@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8e6d60(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008e6d70 ?GetExtra_8e6d70@Range8@exe_an@@QBEHH@Z size=13
s32 Range8::GetExtra_8e6d70(int index) const {
    return m_begin[index].m_extra;
}

// FUNCTION: SpinTires.exe 0x008e6d80 ?At8_8e6d80@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8e6d80(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008e6d90 ?GetExtra_8e6d90@Range8@exe_an@@QBEHH@Z size=13
s32 Range8::GetExtra_8e6d90(int index) const {
    return m_begin[index].m_extra;
}

// FUNCTION: SpinTires.exe 0x008e6e00 ?Init800_8e6e00@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e6e00() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e6e20 ?Init800_8e6e20@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e6e20() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e6e40 ?Init800_8e6e40@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e6e40() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e6e60 ?Init800_8e6e60@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e6e60() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e6e80 ?Init800_8e6e80@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e6e80() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e6ea0 ?Init800_8e6ea0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e6ea0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e6ec0 ?ClearSize_8e6ec0@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8e6ec0() {
    m_size = 0;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008e7090 ?Copy16Checked_8e7090@exe_an@@YAXPAHH0@Z
void Copy16Checked_8e7090(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        if (dst) {
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = src[3];
        }
        dst += 4;
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008e70d0 ?Copy8Checked_8e70d0@exe_an@@YAXPAHH0@Z
void Copy8Checked_8e70d0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        if (dst) {
            dst[0] = src[0];
            dst[1] = src[1];
        }
        dst += 2;
    }
}

// FUNCTION: SpinTires.exe 0x008e7100 ?ClearSize_8e7100@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8e7100() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008e7110 ?ClearSize_8e7110@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8e7110() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008e7120 ?ClearSize_8e7120@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8e7120() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008e7160 ?ClearSize_8e7160@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8e7160() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008e71a0 ?ClearSize_8e71a0@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8e71a0() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008e7290 ?ClearSize_8e7290@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8e7290() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008e73e0 ?FindNext_8e73e0@FindRange8@exe_an@@QBEHH@Z size=33
int FindRange8::FindNext_8e73e0(int index) const {
    int i = index + 1;
    if (i <= m_count) {
        Elem8* p = m_begin + i;
        do {
            if (p->m_key != -1)
                break;
            ++i;
            ++p;
        } while (i <= m_count);
    }
    return i;
}

// FUNCTION: SpinTires.exe 0x008e74d0 ?PushChecked_8e74d0@Range8@exe_an@@QAEXPAUElem8@2@@Z size=34
void Range8::PushChecked_8e74d0(Elem8* v) {
    Elem8* p = m_begin + m_size;
    if (p)
        *p = *v;
    m_size++;
}

// FUNCTION: SpinTires.exe 0x008e7ae0 ?Init800_8e7ae0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8e7ae0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e7fb0 ?Init800_8e7fb0@Tail3@exe_an@@QAEAAU12@XZ size=18
Tail3& Tail3::Init800_8e7fb0() {
    m_c = 0;
    m_10 = 0;
    m_14 = 0x80000000;
    return *this;
}

// Residue: target `mov dword ptr [eax+0x8], 0x80000000` vs base `mov [eax+0xc], ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x008e8020 ?Init_8e8020@Wide7@exe_an@@QAEAAU12@XZ
Wide7& Wide7::Init_8e8020() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
    m_c = 0;
    m_10 = 0;
    m_14 = -1;
    m_18 = -1;
    return *this;
}

// Residue: target `mov dword ptr [eax+0x8], 0x80000000` vs base `mov [eax+0xc], ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x008e8040 ?Init_8e8040@Wide7@exe_an@@QAEAAU12@XZ
Wide7& Wide7::Init_8e8040() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
    m_c = 0;
    m_10 = 0;
    m_14 = -1;
    m_18 = -1;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e8190 ?Is2_8e8190@TypeObj@exe_an@@QBEPA_NPA_N@Z size=15
bool* TypeObj::Is2_8e8190(bool* result) const {
    *result = m_type == 2;
    return result;
}

// FUNCTION: SpinTires.exe 0x008e81b0 ?Init_8e81b0@Zero1@exe_an@@QAEAAU12@XZ size=9
Zero1& Zero1::Init_8e81b0() {
    m_v = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ea2b0 ?Last4_8ea2b0@Range3@exe_an@@QAEPAHXZ size=10
s32* Range3::Last4_8ea2b0() {
    return m_begin + m_size - 1;
}

// FUNCTION: SpinTires.exe 0x008ea2c0 ?Init800_8ea2c0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ea2c0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ea2f0 ?At8_8ea2f0@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8ea2f0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008ea310 ?Init800_8ea310@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ea310() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ea340 ?At8_8ea340@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8ea340(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008ea360 ?Init800_8ea360@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ea360() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ea390 ?Init800_8ea390@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ea390() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ea3e0 ?Mask30_8ea3e0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8ea3e0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008ea3f0 ?Mask30_8ea3f0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8ea3f0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008ea400 ?Mask30_8ea400@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8ea400() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008ea410 ?Fill4_8ea410@exe_an@@YAXPAHH0@Z size=33
void Fill4_8ea410(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++)
        dst[i] = *src;
}

// FUNCTION: SpinTires.exe 0x008ea440 ?Mask30_8ea440@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8ea440() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008ea450 ?Mask30_8ea450@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8ea450() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008ea4a0 ?Add2_8ea4a0@exe_an@@YAHHH@Z size=11
s32 Add2_8ea4a0(s32 a, s32 b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x008ea4d0 ?Add2_8ea4d0@exe_an@@YAHHH@Z size=11
s32 Add2_8ea4d0(s32 a, s32 b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x008ea520 ?Add2_8ea520@exe_an@@YAHHH@Z size=11
s32 Add2_8ea520(s32 a, s32 b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x008ea650 ?Init800_8ea650@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ea650() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ea670 ?Init800_8ea670@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ea670() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ea690 ?Init800_8ea690@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ea690() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ea6b0 ?Init800_8ea6b0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ea6b0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ea6d0 ?Init800_8ea6d0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ea6d0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ea6f0 ?SubSize_8ea6f0@Range3@exe_an@@QAEXH@Z size=10
void Range3::SubSize_8ea6f0(s32 v) {
    m_size -= v;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008ea780 ?Copy8Checked_8ea780@exe_an@@YAXPAHH0@Z
void Copy8Checked_8ea780(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        if (dst) {
            dst[0] = src[0];
            dst[1] = src[1];
        }
        dst += 2;
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008ea7b0 ?Copy8Checked_8ea7b0@exe_an@@YAXPAHH0@Z
void Copy8Checked_8ea7b0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        if (dst) {
            dst[0] = src[0];
            dst[1] = src[1];
        }
        dst += 2;
    }
}

// Residue: target `mov eax, [esp+0x8]` vs base `mov edx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008ea7e0 ?CopyRef_8ea7e0@exe_an@@YAXPAPAURefObj@1@H0@Z
void CopyRef_8ea7e0(RefObj** dst, int n, RefObj** src) {
    for (; n > 0; n--) {
        if (!dst)
            break;
        RefObj* p = *src;
        *dst = p;
        if (!p)
            break;
        p->m_refs16 += 1;
        p->m_refs32 += 1;
        dst++;
        src++;
    }
}

// FUNCTION: SpinTires.exe 0x008ea820 ?ClearSize_8ea820@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8ea820() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008ea830 ?ClearSize_8ea830@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8ea830() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008ea840 ?ClearSize_8ea840@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8ea840() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008ea850 ?ClearSize_8ea850@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8ea850() {
    m_size = 0;
}

// Residue: target `mov [eax], ecx` vs base `mov edx, 0x80000000` (register/schedule).
// FUNCTION: SpinTires.exe 0x008eb030 ?Init800x2_8eb030@Wide8@exe_an@@QAEAAU12@XZ
Wide8& Wide8::Init800x2_8eb030() {
    m_v[0] = 0;
    m_v[1] = 0;
    m_v[2] = 0;
    m_v[3] = 0x80000000;
    m_v[4] = 0;
    m_v[5] = 0;
    m_v[6] = 0x80000000;
    m_v[7] = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008eb530 ?Set_8eb530@Set2@exe_an@@QAEAAU12@HH@Z size=18
Set2& Set2::Set_8eb530(s32 a, s32 b) {
    m_a = a;
    m_b = b;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ec6b0 ?At24_8ec6b0@Range24@exe_an@@QAEPAUElem24@2@H@Z size=15
Elem24* Range24::At24_8ec6b0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008ec6d0 ?At4_8ec6d0@Range3@exe_an@@QAEPAHH@Z size=12
s32* Range3::At4_8ec6d0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008ec730 ?At8_8ec730@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8ec730(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008ec780 ?At8_8ec780@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8ec780(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008ec7d0 ?Init800_8ec7d0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ec7d0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ec800 ?At48_8ec800@Range48@exe_an@@QAEPAUElem48@2@H@Z size=15
Elem48* Range48::At48_8ec800(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008ec830 ?Init800_8ec830@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ec830() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ec860 ?At8_8ec860@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8ec860(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008ec870 ?Init800_8ec870@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ec870() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ec8a0 ?At52_8ec8a0@Range52@exe_an@@QAEPAUElem52@2@H@Z size=12
Elem52* Range52::At52_8ec8a0(int index) {
    return m_items + index;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008ec8c0 ?Copy8x2_8ec8c0@exe_an@@YAXPAHH0@Z
void Copy8x2_8ec8c0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst += 2;
    }
}

// FUNCTION: SpinTires.exe 0x008ec9b0 ?Mask30_8ec9b0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8ec9b0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008ec9c0 ?ClearSize_8ec9c0@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8ec9c0() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008ec9f0 ?Mask30_8ec9f0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8ec9f0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008eca00 ?ClearSize_8eca00@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8eca00() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008eca30 ?Mask30_8eca30@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8eca30() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008ecc30 ?Init800_8ecc30@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ecc30() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ecc50 ?Init800_8ecc50@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ecc50() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ecc70 ?Init800_8ecc70@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ecc70() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// Residue: target `<nop>` vs base `mov edx, ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x008eccd0 ?Erase_8eccd0@Elem16Vec@exe_an@@QAEXH@Z
void Elem16Vec::Erase_8eccd0(int index) {
    m_count--;
    if (index != m_count)
        m_items[index] = m_items[m_count];
}

// FUNCTION: SpinTires.exe 0x008ed320 ?Init80_8ed320@SmallVec@exe_an@@QAEAAU12@H@Z size=24
SmallVec& SmallVec::Init80_8ed320(s32 size) {
    m_begin = m_buf;
    m_size = size;
    m_limit = 0x80000020;
    return *this;
}

// Residue: target `push edi` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x008ed450 ?Fill34Zero_8ed450@exe_an@@YAXPAHH@Z
void Fill34Zero_8ed450(s32* dst, s32 n) {
    for (; n > 0; n--) {
        if (dst) {
            dst[0] = 0;
            dst[1] = 0;
            dst[2] = 0x80000000;
            dst[3] = 0;
            dst[4] = 0;
            dst[5] = 0x80000000;
            dst[6] = 0;
            dst[7] = 0;
            dst[8] = 0x80000000;
            dst[9] = 0;
            dst[10] = 0;
            dst[11] = 0x80000000;
            dst[12] = 0;
        }
        dst += 13;
    }
}

// FUNCTION: SpinTires.exe 0x008ee500 ?SetVoid_8ee500@Set1@exe_an@@QAEXH@Z size=9
void Set1::SetVoid_8ee500(s32 v) {
    m_v = v;
}

// FUNCTION: SpinTires.exe 0x008ee510 ?Init800_8ee510@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ee510() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ee540 ?Init800_8ee540@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ee540() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ee570 ?Init800_8ee570@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ee570() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ee5a0 ?Mask30_8ee5a0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8ee5a0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008ee5b0 ?Mask30_8ee5b0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8ee5b0() const {
    return m_limit & 0x3FFFFFFF;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008ee5c0 ?Copy8x2_8ee5c0@exe_an@@YAXPAHH0@Z
void Copy8x2_8ee5c0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst += 2;
    }
}

// FUNCTION: SpinTires.exe 0x008ee5f0 ?At8_8ee5f0@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8ee5f0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008ee620 ?Add2_8ee620@exe_an@@YAHHH@Z size=11
s32 Add2_8ee620(s32 a, s32 b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x008ee660 ?Mask30_8ee660@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8ee660() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008ee6f0 ?Init800_8ee6f0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ee6f0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ee730 ?Init800_8ee730@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ee730() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ee750 ?Init800_8ee750@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ee750() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008ee7b0 ?Copy24Checked_8ee7b0@exe_an@@YAXPAHH0@Z
void Copy24Checked_8ee7b0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        if (dst) {
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = src[3];
            dst[4] = src[4];
            dst[5] = src[5];
        }
        dst += 6;
    }
}

// FUNCTION: SpinTires.exe 0x008ee800 ?ClearSize_8ee800@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8ee800() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008ee810 ?ClearSize_8ee810@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8ee810() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008ee820 ?ClearSize_8ee820@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8ee820() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008ee860 ?InitFF_8ee860@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8ee860() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xFFFFFFFF;
    return *this;
}

// Residue: target `mov dword ptr [eax+0x8], 0x80000000` vs base `mov [eax+0xc], ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x008eed70 ?Init_8eed70@Wide7@exe_an@@QAEAAU12@XZ
Wide7& Wide7::Init_8eed70() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
    m_c = 0;
    m_10 = 0;
    m_14 = -1;
    m_18 = -1;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008eedd0 ?Is7_8eedd0@TypeObj@exe_an@@QBEPA_NPA_N@Z size=15
bool* TypeObj::Is7_8eedd0(bool* result) const {
    *result = m_type == 7;
    return result;
}

// FUNCTION: SpinTires.exe 0x008eede0 ?Is4_8eede0@TypeObj@exe_an@@QBEPA_NPA_N@Z size=15
bool* TypeObj::Is4_8eede0(bool* result) const {
    *result = m_type == 4;
    return result;
}

// FUNCTION: SpinTires.exe 0x008eedf0 ?Is5_8eedf0@TypeObj@exe_an@@QBEPA_NPA_N@Z size=15
bool* TypeObj::Is5_8eedf0(bool* result) const {
    *result = m_type == 5;
    return result;
}

// FUNCTION: SpinTires.exe 0x008eee00 ?NeMember_8eee00@Pair@exe_an@@QBE_NPAU12@@Z size=31
bool Pair::NeMember_8eee00(Pair* other) const {
    return m_a != other->m_a || m_b != other->m_b;
}

// FUNCTION: SpinTires.exe 0x008ef3a0 ?Hash_8ef3a0@exe_an@@YAIPAHI@Z size=20
u32 Hash_8ef3a0(s32* p, u32 mask) {
    return ((u32)*p >> 4) * 0x9E3779B1u & mask;
}

// FUNCTION: SpinTires.exe 0x008ef3c0 ?OutFF_8ef3c0@exe_an@@YAXPAH@Z size=11
void OutFF_8ef3c0(s32* out) {
    *out = -1;
}

// FUNCTION: SpinTires.exe 0x008ef3d0 ?Valid_8ef3d0@exe_an@@YA_NPAH@Z size=13
bool Valid_8ef3d0(s32* p) {
    return *p != -1;
}

// FUNCTION: SpinTires.exe 0x008ef3e0 ?EqPtr_8ef3e0@exe_an@@YA_NPAUPair@1@0@Z size=31
bool EqPtr_8ef3e0(Pair* a, Pair* b) {
    return a->m_a == b->m_a && a->m_b == b->m_b;
}

// FUNCTION: SpinTires.exe 0x008ef4a0 ?InitFF_8ef4a0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8ef4a0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xFFFFFFFF;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ef4d0 ?Mask31Size_8ef4d0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask31Size_8ef4d0() const {
    return m_size & 0x7FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008ef4e0 ?NextCap_8ef4e0@Range3@exe_an@@QBEIXZ size=10
u32 Range3::NextCap_8ef4e0() const {
    return (m_limit + 1) & 0x7FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008ef500 ?CheckClear_8ef500@Flags4@exe_an@@QBEPA_NPA_N@Z size=19
bool* Flags4::CheckClear_8ef500(bool* result) const {
    int v = m_flags & 0x80000000;
    *result = v == 0;
    return result;
}

// FUNCTION: SpinTires.exe 0x008ef520 ?IsPow2_8ef520@exe_an@@YA_NI@Z size=15
bool IsPow2_8ef520(u32 v) {
    return (v & (v - 1)) == 0;
}

// FUNCTION: SpinTires.exe 0x008ef580 ?Get8_8ef580@Range12@exe_an@@QBEHH@Z size=16
s32 Range12::Get8_8ef580(int index) const {
    return m_begin[index].m_v[2];
}

// FUNCTION: SpinTires.exe 0x008ef5b0 ?FindNext12_8ef5b0@FindRange12@exe_an@@QBEHH@Z size=38
int FindRange12::FindNext12_8ef5b0(int index) const {
    int i = index + 1;
    if (i <= m_count) {
        Elem12* p = m_begin + i;
        do {
            if (p->m_v[0] != -1)
                break;
            ++i;
            ++p;
        } while (i <= m_count);
    }
    return i;
}

// FUNCTION: SpinTires.exe 0x008ef5e0 ?CheckLE_8ef5e0@Count8@exe_an@@QBEPA_NPA_NH@Z size=19
bool* Count8::CheckLE_8ef5e0(bool* result, s32 v) const {
    *result = v <= m_count;
    return result;
}

// FUNCTION: SpinTires.exe 0x008ef880 ?Size12_8ef880@Count8@exe_an@@QBEHXZ size=12
s32 Count8::Size12_8ef880() const {
    return (m_count + 1) * 12;
}

// FUNCTION: SpinTires.exe 0x008ef970 ?InitDec_8ef970@Range3@exe_an@@QAEXPAHHH@Z size=30
void Range3::InitDec_8ef970(s32* begin, s32 size, s32 limit) {
    m_begin = begin;
    m_size = size | 0x80000000;
    m_limit = limit - 1;
}

// FUNCTION: SpinTires.exe 0x008ef990 ?RoundCap12_8ef990@exe_an@@YAHH@Z size=30
s32 RoundCap12_8ef990(s32 n) {
    s32 c = n * 2;
    s32 cap = 8;
    while (cap < c)
        cap *= 2;
    return cap * 12;
}

// FUNCTION: SpinTires.exe 0x008efa30 ?Init800_8efa30@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8efa30() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008efa60 ?At8_8efa60@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8efa60(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008efa80 ?Init800_8efa80@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8efa80() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008efab0 ?At4_8efab0@Range3@exe_an@@QAEPAHH@Z size=12
s32* Range3::At4_8efab0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008efae0 ?Mask30_8efae0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8efae0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008efaf0 ?FillZero4_8efaf0@exe_an@@YAXPAHH@Z size=35
void FillZero4_8efaf0(s32* dst, s32 n) {
    if (n > 0) {
        do {
            if (dst)
                *dst = 0;
            dst++;
        } while (--n);
    }
}

// FUNCTION: SpinTires.exe 0x008efb20 ?Mask30_8efb20@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8efb20() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008efb50 ?Add2_8efb50@exe_an@@YAHHH@Z size=11
s32 Add2_8efb50(s32 a, s32 b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x008efb80 ?Add2_8efb80@exe_an@@YAHHH@Z size=11
s32 Add2_8efb80(s32 a, s32 b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x008efba0 ?Check76_8efba0@TypeObjSub@exe_an@@QBEPA_NPA_N@Z size=35
bool* TypeObjSub::Check76_8efba0(bool* result) const {
    bool ok;
    if (m_type == 7 && m_sub->m_type == 6)
        ok = true;
    else
        ok = false;
    *result = ok;
    return result;
}

// FUNCTION: SpinTires.exe 0x008efff0 ?Init800_8efff0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8efff0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f0010 ?Init800_8f0010@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8f0010() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f0030 ?Init800_8f0030@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8f0030() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008f01d0 ?Copy8Checked_8f01d0@exe_an@@YAXPAHH0@Z
void Copy8Checked_8f01d0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        if (dst) {
            dst[0] = src[0];
            dst[1] = src[1];
        }
        dst += 2;
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008f0200 ?Fill4Checked_8f0200@exe_an@@YAXPAHH0@Z
void Fill4Checked_8f0200(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        if (dst)
            *dst = *src;
        dst++;
    }
}

// FUNCTION: SpinTires.exe 0x008f0270 ?ClearSize_8f0270@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8f0270() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008f0c60 ?ClearSize_8f0c60@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8f0c60() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008f2330 ?Init68_8f2330@VtblInit@exe_an@@QAEAAU12@XZ
// RELOC: 0xd DIR32 _g_AN_Vtbl_c17360
VtblInit& VtblInit::Init68_8f2330() {
    m_type = 1;
    m_vtable = &g_AN_Vtbl_c17360;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f25f0 ?Validate_8f25f0@exe_an@@YAPAHPAHH@Z size=80
s32* Validate_8f25f0(s32* p, s32 size) {
    if (!p || size < 0x40)
        return 0;
    if (p[0] != 0x57E0E057 || p[1] != 0x10C0C010)
        return 0;
    s32 n = p[5];
    if (n <= 0)
        return 0;
    s32 need = n * 48 + 0x40;
    if (size < need)
        return 0;
    s32 idx = p[8];
    s32 off = *(s32*)((u8*)p + idx * 48 + 0x54) + p[9];
    if (off > size)
        return 0;
    return (s32*)((u8*)p + off);
}

// FUNCTION: SpinTires.exe 0x008f3060 ?InitOr_8f3060@Range3@exe_an@@QAEAAU12@PAHHI@Z size=31
Range3& Range3::InitOr_8f3060(s32* begin, s32 size, u32 limit) {
    m_begin = begin;
    m_size = size;
    m_limit = limit | 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f30a0 ?End8_8f30a0@Range8@exe_an@@QAEPAUElem8@2@XZ size=9
Elem8* Range8::End8_8f30a0() {
    return m_begin + m_size;
}

// FUNCTION: SpinTires.exe 0x008f30b0 ?InitOr_8f30b0@Range3@exe_an@@QAEAAU12@PAHHI@Z size=31
Range3& Range3::InitOr_8f30b0(s32* begin, s32 size, u32 limit) {
    m_begin = begin;
    m_size = size;
    m_limit = limit | 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f30d0 ?At48_8f30d0@Range48@exe_an@@QAEPAUElem48@2@H@Z size=15
Elem48* Range48::At48_8f30d0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008f3110 ?At8_8f3110@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8f3110(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008f3130 ?Mask30_8f3130@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8f3130() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008f3160 ?Add2_8f3160@exe_an@@YAHHH@Z size=11
s32 Add2_8f3160(s32 a, s32 b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x008f3190 ?InitOr_8f3190@Range3@exe_an@@QAEAAU12@PAHHI@Z size=31
Range3& Range3::InitOr_8f3190(s32* begin, s32 size, u32 limit) {
    m_begin = begin;
    m_size = size;
    m_limit = limit | 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f31b0 ?InitOr_8f31b0@Range3@exe_an@@QAEAAU12@PAHHI@Z size=31
Range3& Range3::InitOr_8f31b0(s32* begin, s32 size, u32 limit) {
    m_begin = begin;
    m_size = size;
    m_limit = limit | 0x80000000;
    return *this;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008f31d0 ?Copy8Checked_8f31d0@exe_an@@YAXPAHH0@Z
void Copy8Checked_8f31d0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        if (dst) {
            dst[0] = src[0];
            dst[1] = src[1];
        }
        dst += 2;
    }
}

// FUNCTION: SpinTires.exe 0x008f3200 ?ClearSize_8f3200@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8f3200() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008f3830 ?EqMember2_8f3830@Pair@exe_an@@QBEHPAU12@@Z size=31
s32 Pair::EqMember2_8f3830(Pair* other) const {
    return m_a == other->m_a && m_b == other->m_b;
}

// FUNCTION: SpinTires.exe 0x008f3850 ?Hash_8f3850@exe_an@@YAIPAHI@Z size=20
u32 Hash_8f3850(s32* p, u32 mask) {
    return ((u32)*p >> 4) * 0x9E3779B1u & mask;
}

// FUNCTION: SpinTires.exe 0x008f3870 ?OutFF_8f3870@exe_an@@YAXPAH@Z size=11
void OutFF_8f3870(s32* out) {
    *out = -1;
}

// FUNCTION: SpinTires.exe 0x008f3880 ?Valid_8f3880@exe_an@@YA_NPAH@Z size=13
bool Valid_8f3880(s32* p) {
    return *p != -1;
}

// FUNCTION: SpinTires.exe 0x008f3890 ?EqPtr2_8f3890@exe_an@@YAHPAUPair@1@0@Z size=31
s32 EqPtr2_8f3890(Pair* a, Pair* b) {
    return a->m_a == b->m_a && a->m_b == b->m_b;
}

// FUNCTION: SpinTires.exe 0x008f38c0 ?Set_8f38c0@Set2@exe_an@@QAEAAU12@HH@Z size=18
Set2& Set2::Set_8f38c0(s32 a, s32 b) {
    m_a = a;
    m_b = b;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f38e0 ?Clear30_8f38e0@Field30@exe_an@@QAEXXZ size=8
void Field30::Clear30_8f38e0() {
    m_30 = 0;
}

// FUNCTION: SpinTires.exe 0x008f38f0 ?Init3_8f38f0@Triple3@exe_an@@QAEAAU12@HHH@Z size=25
Triple3& Triple3::Init3_8f38f0(s32 a, s32 b, s32 c) {
    m_a = a;
    m_b = b;
    m_c = c;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f3910 ?Init_8f3910@Wide4@exe_an@@QAEAAU12@XZ size=20
Wide4& Wide4::Init_8f3910() {
    m_v[2] = 0;
    m_v[3] = -1;
    m_v[0] = 0;
    m_v[1] = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f3eb0 ?InitFF_8f3eb0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8f3eb0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xFFFFFFFF;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f3ee0 ?Mask31Size_8f3ee0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask31Size_8f3ee0() const {
    return m_size & 0x7FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008f3ef0 ?NextCap_8f3ef0@Range3@exe_an@@QBEIXZ size=10
u32 Range3::NextCap_8f3ef0() const {
    return (m_limit + 1) & 0x7FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008f3f10 ?CheckClear_8f3f10@Flags4@exe_an@@QBEPA_NPA_N@Z size=19
bool* Flags4::CheckClear_8f3f10(bool* result) const {
    int v = m_flags & 0x80000000;
    *result = v == 0;
    return result;
}

// FUNCTION: SpinTires.exe 0x008f3f30 ?IsPow2_8f3f30@exe_an@@YA_NI@Z size=15
bool IsPow2_8f3f30(u32 v) {
    return (v & (v - 1)) == 0;
}

// FUNCTION: SpinTires.exe 0x008f3f40 ?InitFF_8f3f40@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8f3f40() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xFFFFFFFF;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f3f60 ?InitFF_8f3f60@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8f3f60() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xFFFFFFFF;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f3f80 ?Init800_8f3f80@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8f3f80() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f3fb0 ?At16_8f3fb0@Range16@exe_an@@QAEPAUElem16@2@H@Z size=12
Elem16* Range16::At16_8f3fb0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008f3fd0 ?Init800_8f3fd0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8f3fd0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f4000 ?At8_8f4000@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8f4000(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008f4010 ?At8_8f4010@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8f4010(int index) {
    return m_begin + index;
}

// Residue: target `mov edx, [esp+0x8]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008f40a0 ?Set8C_8f40a0@Range16@exe_an@@QAEXHHH@Z
void Range16::Set8C_8f40a0(int index, s32 a, s32 b) {
    Elem16* p = m_begin + index;
    p->m_v[2] = a;
    p->m_v[3] = b;
}

// FUNCTION: SpinTires.exe 0x008f40f0 ?CheckLE_8f40f0@Count8@exe_an@@QBEPA_NPA_NH@Z size=19
bool* Count8::CheckLE_8f40f0(bool* result, s32 v) const {
    *result = v <= m_count;
    return result;
}

// FUNCTION: SpinTires.exe 0x008f43b0 ?Size16_8f43b0@Count8@exe_an@@QBEHXZ size=8
s32 Count8::Size16_8f43b0() const {
    return (m_count + 1) << 4;
}

// FUNCTION: SpinTires.exe 0x008f4490 ?InitDec_8f4490@Range3@exe_an@@QAEXPAHHH@Z size=30
void Range3::InitDec_8f4490(s32* begin, s32 size, s32 limit) {
    m_begin = begin;
    m_size = size | 0x80000000;
    m_limit = limit - 1;
}

// FUNCTION: SpinTires.exe 0x008f44b0 ?RoundCap16_8f44b0@exe_an@@YAHH@Z size=26
s32 RoundCap16_8f44b0(s32 n) {
    s32 c = n * 2;
    s32 cap = 8;
    while (cap < c)
        cap *= 2;
    return cap << 4;
}

// FUNCTION: SpinTires.exe 0x008f44d0 ?InitRange_8f44d0@Elem16Array@exe_an@@QAEXPAUElem16@2@I@Z size=54
void Elem16Array::InitRange_8f44d0(Elem16* begin, u32 bytes) {
    s32 n = bytes >> 4;
    m_items = begin;
    m_limit = 0x80000000;
    m_count = n - 1;
    for (s32 i = 0; i < n; i++)
        m_items[i].m_v[0] = -1;
}

// FUNCTION: SpinTires.exe 0x008f4570 ?End8_8f4570@Range8@exe_an@@QAEPAUElem8@2@XZ size=9
Elem8* Range8::End8_8f4570() {
    return m_begin + m_size;
}

// FUNCTION: SpinTires.exe 0x008f4580 ?Last8_8f4580@Range8@exe_an@@QAEPAUElem8@2@XZ size=10
Elem8* Range8::Last8_8f4580() {
    return m_begin + m_size - 1;
}

// FUNCTION: SpinTires.exe 0x008f4590 ?FindPair_8f4590@Range8@exe_an@@QBEHPAUPair@2@HH@Z size=62
int Range8::FindPair_8f4590(Pair* key, int start, int count) const {
    if (count < 0)
        count = m_size;
    for (int i = start; i < count; i++)
        if (m_begin[i].m_key == key->m_a && m_begin[i].m_extra == key->m_b)
            return i;
    return -1;
}

// FUNCTION: SpinTires.exe 0x008f45d0 ?Init800_8f45d0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8f45d0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f4600 ?At12_8f4600@Range12@exe_an@@QAEPAUElem12@2@H@Z size=15
Elem12* Range12::At12_8f4600(int index) {
    return m_begin + index;
}

// Residue: target `mov eax, [esp+0x8]` vs base `mov ecx, [ecx]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008f4650 ?Get16_8f4650@Range24@exe_an@@QAEXPAUOutPair@2@H@Z
void Range24::Get16_8f4650(OutPair* out, int index) {
    s32* q = &m_begin[index].m_v[2];
    out->m_0 = q[0];
    out->m_4 = q[1];
    out->m_8 = q[2];
    out->m_c = q[3];
}

// Residue: target `mov [eax], edx` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008f4680 ?SetTail4_8f4680@Range24@exe_an@@QAEXHHHHH@Z
void Range24::SetTail4_8f4680(int index, s32 a, s32 b, s32 c, s32 d) {
    s32* q = &m_begin[index].m_v[2];
    q[0] = a;
    q[1] = b;
    q[2] = c;
    q[3] = d;
}

// FUNCTION: SpinTires.exe 0x008f46b0 ?FindNext24_8f46b0@FindRange24@exe_an@@QBEHH@Z size=38
int FindRange24::FindNext24_8f46b0(int index) const {
    int i = index + 1;
    if (i <= m_count) {
        Elem24* p = m_begin + i;
        do {
            if (p->m_v[0] != -1)
                break;
            ++i;
            ++p;
        } while (i <= m_count);
    }
    return i;
}

// FUNCTION: SpinTires.exe 0x008f46e0 ?CheckLE_8f46e0@Count8@exe_an@@QBEPA_NPA_NH@Z size=19
bool* Count8::CheckLE_8f46e0(bool* result, s32 v) const {
    *result = v <= m_count;
    return result;
}

// FUNCTION: SpinTires.exe 0x008f48b0 ?Init_8f48b0@Zero1@exe_an@@QAEAAU12@XZ size=9
Zero1& Zero1::Init_8f48b0() {
    m_v = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f4970 ?Mask30_8f4970@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8f4970() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008f4990 ?Mask30_8f4990@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8f4990() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008f49b0 ?Mask30_8f49b0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8f49b0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008f49d0 ?At12_8f49d0@Range12@exe_an@@QAEPAUElem12@2@H@Z size=15
Elem12* Range12::At12_8f49d0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008f49e0 ?Get8_8f49e0@Range12@exe_an@@QBEHH@Z size=16
s32 Range12::Get8_8f49e0(int index) const {
    return m_begin[index].m_v[2];
}

// FUNCTION: SpinTires.exe 0x008f4ca0 ?Add2_8f4ca0@exe_an@@YAHHH@Z size=11
s32 Add2_8f4ca0(s32 a, s32 b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x008f4cc0 ?Mask30_8f4cc0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8f4cc0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008f4dc0 ?Init800_8f4dc0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8f4dc0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f4de0 ?Init800_8f4de0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8f4de0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f4f20 ?At12_8f4f20@Range12@exe_an@@QAEPAUElem12@2@H@Z size=15
Elem12* Range12::At12_8f4f20(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008f4f30 ?Get8_8f4f30@Range12@exe_an@@QBEHH@Z size=16
s32 Range12::Get8_8f4f30(int index) const {
    return m_begin[index].m_v[2];
}

// FUNCTION: SpinTires.exe 0x008f4f90 ?Init800_8f4f90@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8f4f90() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f4fb0 ?ClearSize_8f4fb0@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8f4fb0() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008f5000 ?ClearSize_8f5000@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8f5000() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008f5140 ?ClearSize_8f5140@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8f5140() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008f5150 ?SubSize_8f5150@Range3@exe_an@@QAEXH@Z size=10
void Range3::SubSize_8f5150(s32 v) {
    m_size -= v;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008f52e0 ?Copy12Checked_8f52e0@exe_an@@YAXPAHH0@Z
void Copy12Checked_8f52e0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        if (dst) {
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
        }
        dst += 3;
    }
}

// FUNCTION: SpinTires.exe 0x008f5310 ?ClearSize_8f5310@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8f5310() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008f5540 ?InitFFTail_8f5540@Range3@exe_an@@QAEAAU12@XZ size=10
Range3& Range3::InitFFTail_8f5540() {
    m_limit = 0xFFFFFFFF;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f5550 ?Clear3_8f5550@Wide3Clear@exe_an@@QAEXXZ size=12
void Wide3Clear::Clear3_8f5550() {
    m_30 = 0;
    m_38 = 0;
    m_44 = 0;
}

// FUNCTION: SpinTires.exe 0x008f5970 ?Fill12F_8f5970@exe_an@@YAXPAHH@Z size=32
void Fill12F_8f5970(s32* dst, s32 n) {
    if (n > 0) {
        do {
            if (dst)
                dst[2] = -1;
            dst += 3;
        } while (--n);
    }
}

// Residue: target `mov dword ptr [eax+0x8], 0x80000000` vs base `mov [eax+0xc], ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x008f61b0 ?Init_8f61b0@Wide7@exe_an@@QAEAAU12@XZ
Wide7& Wide7::Init_8f61b0() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
    m_c = 0;
    m_10 = 0;
    m_14 = -1;
    m_18 = -1;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f6b70 ?NeC_8f6b70@Pair3C@exe_an@@QBEPA_NPA_N@Z size=17
bool* Pair3C::NeC_8f6b70(bool* result) const {
    *result = m_c != m_0;
    return result;
}

// FUNCTION: SpinTires.exe 0x008f6b90 ?NeC_8f6b90@Pair3C@exe_an@@QBEPA_NPA_N@Z size=17
bool* Pair3C::NeC_8f6b90(bool* result) const {
    *result = m_c != m_0;
    return result;
}

// FUNCTION: SpinTires.exe 0x008f6bb0 ?NeC_8f6bb0@Pair3C@exe_an@@QBEPA_NPA_N@Z size=17
bool* Pair3C::NeC_8f6bb0(bool* result) const {
    *result = m_c != m_0;
    return result;
}

// FUNCTION: SpinTires.exe 0x008f6bd0 ?At12_8f6bd0@Range12@exe_an@@QAEPAUElem12@2@H@Z size=15
Elem12* Range12::At12_8f6bd0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008f6cd0 ?Init800_8f6cd0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8f6cd0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f6d00 ?At4_8f6d00@Range3@exe_an@@QAEPAHH@Z size=12
s32* Range3::At4_8f6d00(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008f6d80 ?Fill4_8f6d80@exe_an@@YAXPAHH0@Z size=33
void Fill4_8f6d80(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++)
        dst[i] = *src;
}

// FUNCTION: SpinTires.exe 0x008f6df0 ?Copy4_8f6df0@exe_an@@YAXPAHH0@Z size=34
void Copy4_8f6df0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++)
        dst[i] = src[i];
}

// FUNCTION: SpinTires.exe 0x008f6e20 ?Set3_8f6e20@Triple3@exe_an@@QAEXHHH@Z size=23
void Triple3::Set3_8f6e20(s32 a, s32 b, s32 c) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x008f6e60 ?Mask30_8f6e60@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8f6e60() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008f6f60 ?Init69_8f6f60@VtblInit@exe_an@@QAEAAU12@XZ
// RELOC: 0xd DIR32 _g_AN_Vtbl_c1767c
VtblInit& VtblInit::Init69_8f6f60() {
    m_type = 1;
    m_vtable = &g_AN_Vtbl_c1767c;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f7030 ?Init800_8f7030@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8f7030() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f7050 ?GetExtra_8f7050@Range8@exe_an@@QBEHH@Z size=13
s32 Range8::GetExtra_8f7050(int index) const {
    return m_begin[index].m_extra;
}

// FUNCTION: SpinTires.exe 0x008f7060 ?CheckLE_8f7060@Count8@exe_an@@QBEPA_NPA_NH@Z size=19
bool* Count8::CheckLE_8f7060(bool* result, s32 v) const {
    *result = v <= m_count;
    return result;
}

// FUNCTION: SpinTires.exe 0x008f7080 ?Init800_8f7080@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8f7080() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f70a0 ?Init800_8f70a0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8f70a0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f70c0 ?Init800_8f70c0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8f70c0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f7250 ?ClearSize_8f7250@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8f7250() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008f7260 ?Set4_8f7260@Field4@exe_an@@QAEXH@Z size=10
void Field4::Set4_8f7260(s32 v) {
    m_4 = v;
}

// FUNCTION: SpinTires.exe 0x008f73b0 ?SetExtra_8f73b0@Range8@exe_an@@QAEXHH@Z size=17
void Range8::SetExtra_8f73b0(int index, s32 v) {
    m_begin[index].m_extra = v;
}

// FUNCTION: SpinTires.exe 0x008f75d0 ?InitFF_8f75d0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8f75d0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xFFFFFFFF;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f80a0 ?Init800_8f80a0@Wide6@exe_an@@QAEAAU12@XZ size=27
Wide6& Wide6::Init800_8f80a0() {
    m_v[0] = 0;
    m_v[1] = 0;
    m_v[2] = 0x80000000;
    m_v[3] = 0;
    m_v[4] = 0;
    m_v[5] = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fa5d0 ?Init_8fa5d0@Zero1@exe_an@@QAEAAU12@XZ size=9
Zero1& Zero1::Init_8fa5d0() {
    m_v = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fa5e0 ?EqInt_8fa5e0@Pair@exe_an@@QBEHPAU12@@Z size=18
s32 Pair::EqInt_8fa5e0(Pair* other) const {
    return m_a == other->m_a;
}

// FUNCTION: SpinTires.exe 0x008fa610 ?Set_8fa610@Set1@exe_an@@QAEAAU12@H@Z size=11
Set1& Set1::Set_8fa610(s32 v) {
    m_v = v;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fa620 ?Init106_8fa620@VtblInit@exe_an@@QAEAAU12@XZ
// RELOC: 0x12 DIR32 _g_AN_Vtbl_c17730
VtblInit& VtblInit::Init106_8fa620() {
    m_type = 1;
    m_vtable = &g_AN_Vtbl_c17730;
    m_8 = 0;
    m_4 = 0xc;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fa650 ?Init83_8fa650@VtblInit@exe_an@@QAEAAU12@PAH@Z
// RELOC: 0x11 DIR32 _g_AN_Vtbl_c17730
VtblInit& VtblInit::Init83_8fa650(s32* v) {
    m_type = 1;
    m_vtable = &g_AN_Vtbl_c17730;
    m_8 = *v;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fa7b0 ?Init_8fa7b0@Wide5@exe_an@@QAEAAU12@XZ size=16
Wide5& Wide5::Init_8fa7b0() {
    m_v0 = 0;
    m_v10 = 0;
    m_v8 = 0;
    m_vC = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fa7c0 ?AssignFrom_8fa7c0@Wide6@exe_an@@QAEAAU12@PAU12@@Z size=37
Wide6& Wide6::AssignFrom_8fa7c0(Wide6* src) {
    m_v[0] = src->m_v[0];
    m_v[2] = src->m_v[2];
    m_v[3] = src->m_v[3];
    m_v[4] = src->m_v[4];
    m_v[5] = src->m_v[5];
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fa800 ?Set14_8fa800@Field14@exe_an@@QAEXH@Z size=10
void Field14::Set14_8fa800(s32 v) {
    m_14 = v;
}

// FUNCTION: SpinTires.exe 0x008fa850 ?Init107_8fa850@VtblWide@exe_an@@QAEAAU12@HH@Z
// RELOC: 0x15 DIR32 _g_AN_Vtbl_c177dc
VtblWide& VtblWide::Init107_8fa850(s32 a, s32 b) {
    m_type = 0;
    m_8 = 0;
    m_vtable = &g_AN_Vtbl_c177dc;
    m_c = a;
    m_10 = b;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fc800 ?NeC_8fc800@Pair3C@exe_an@@QBEPA_NPA_N@Z size=17
bool* Pair3C::NeC_8fc800(bool* result) const {
    *result = m_c != m_0;
    return result;
}

// FUNCTION: SpinTires.exe 0x008fc820 ?NeC_8fc820@Pair3C@exe_an@@QBEPA_NPA_N@Z size=17
bool* Pair3C::NeC_8fc820(bool* result) const {
    *result = m_c != m_0;
    return result;
}

// FUNCTION: SpinTires.exe 0x008fc840 ?At12_8fc840@Range12@exe_an@@QAEPAUElem12@2@H@Z size=15
Elem12* Range12::At12_8fc840(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fc870 ?Init_8fc870@Zero1@exe_an@@QAEAAU12@XZ size=9
Zero1& Zero1::Init_8fc870() {
    m_v = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fc8d0 ?Init800_8fc8d0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8fc8d0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fc900 ?At4_8fc900@Range3@exe_an@@QAEPAHH@Z size=12
s32* Range3::At4_8fc900(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fc920 ?Init800_8fc920@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8fc920() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fc950 ?At8_8fc950@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8fc950(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fc960 ?Init800_8fc960@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8fc960() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fc990 ?At8_8fc990@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8fc990(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fc9c0 ?Assign_8fc9c0@SmartPtr@exe_an@@QAEAAU12@PAURefObj@2@@Z size=18
SmartPtr& SmartPtr::Assign_8fc9c0(RefObj* p) {
    if (p)
        p->m_refs32++;
    m_ptr = p;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fca30 ?Init800_8fca30@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8fca30() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fca60 ?At4_8fca60@Range3@exe_an@@QAEPAHH@Z size=12
s32* Range3::At4_8fca60(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fca80 ?Init800_8fca80@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8fca80() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fcab0 ?At24_8fcab0@Range24@exe_an@@QAEPAUElem24@2@H@Z size=15
Elem24* Range24::At24_8fcab0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fcac0 ?At24_8fcac0@Range24@exe_an@@QAEPAUElem24@2@H@Z size=15
Elem24* Range24::At24_8fcac0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fcaf0 ?Assign2_8fcaf0@SmartPtr@exe_an@@QAEAAU12@PAURefObj@2@@Z size=18
SmartPtr& SmartPtr::Assign2_8fcaf0(RefObj* p) {
    if (p)
        p->m_refs32++;
    m_ptr = p;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fcb40 ?Init800_8fcb40@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8fcb40() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fcb70 ?At16_8fcb70@Range16@exe_an@@QAEPAUElem16@2@H@Z size=12
Elem16* Range16::At16_8fcb70(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fcb90 ?Init800_8fcb90@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8fcb90() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fcbc0 ?Init800_8fcbc0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8fcbc0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fcbf0 ?At8_8fcbf0@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8fcbf0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fcc10 ?Init800_8fcc10@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8fcc10() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fcc40 ?At4_8fcc40@Range3@exe_an@@QAEPAHH@Z size=12
s32* Range3::At4_8fcc40(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fcc60 ?Init800_8fcc60@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8fcc60() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fcc90 ?At4_8fcc90@Range3@exe_an@@QAEPAHH@Z size=12
s32* Range3::At4_8fcc90(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fcd00 ?GetExtra_8fcd00@Range8@exe_an@@QBEHH@Z size=13
s32 Range8::GetExtra_8fcd00(int index) const {
    return m_begin[index].m_extra;
}

// FUNCTION: SpinTires.exe 0x008fcd20 ?Mask30_8fcd20@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8fcd20() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008fcd70 ?At8_8fcd70@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8fcd70(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fcd80 ?At8_8fcd80@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8fcd80(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fcd90 ?Mask30_8fcd90@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8fcd90() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008fcde0 ?Mask30_8fcde0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8fcde0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008fce20 ?Mask30_8fce20@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8fce20() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008fce60 ?Mask30_8fce60@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8fce60() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008fcea0 ?Mask30_8fcea0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8fcea0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008fcec0 ?Mask30_8fcec0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8fcec0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008fcee0 ?Fill4_8fcee0@exe_an@@YAXPAHH0@Z size=33
void Fill4_8fcee0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++)
        dst[i] = *src;
}

// FUNCTION: SpinTires.exe 0x008fcf10 ?Mask30_8fcf10@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8fcf10() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008fcf30 ?Fill4_8fcf30@exe_an@@YAXPAHH0@Z size=33
void Fill4_8fcf30(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++)
        dst[i] = *src;
}

// FUNCTION: SpinTires.exe 0x008fcf60 ?Init_8fcf60@Zero1@exe_an@@QAEAAU12@XZ size=9
Zero1& Zero1::Init_8fcf60() {
    m_v = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fcf80 ?Mask30_8fcf80@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8fcf80() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008fcfc0 ?Mask30_8fcfc0@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8fcfc0() const {
    return m_limit & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008fcff0 ?Add2_8fcff0@exe_an@@YAHHH@Z size=11
s32 Add2_8fcff0(s32 a, s32 b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x008fd200 ?Find24_8fd200@exe_an@@YAHHPAURange24@1@@Z size=40
s32 Find24_8fd200(s32 key, Range24* r) {
    for (s32 i = r->m_size - 1; i >= 0; --i)
        if (r->m_begin[i].m_v[0] == key)
            return i;
    return -1;
}

// FUNCTION: SpinTires.exe 0x008fd310 ?Get3_8fd310@Link3@exe_an@@QBEHXZ size=10
s32 Link3::Get3_8fd310() const {
    Link3* a = m_next;
    Link3* b = a->m_next;
    return (s32)b->m_next;
}

// FUNCTION: SpinTires.exe 0x008fd360 ?Get_8fd360@OutSrc@exe_an@@QBEXHPAUOutPair@2@@Z size=30
void OutSrc::Get_8fd360(s32 v, OutPair* out) const {
    out->m_0 = m_0;
    out->m_4 = v;
    out->m_8 = m_10;
    out->m_c = m_14;
}

// FUNCTION: SpinTires.exe 0x008fd380 ?Set_8fd380@Set2@exe_an@@QAEAAU12@HH@Z size=18
Set2& Set2::Set_8fd380(s32 a, s32 b) {
    m_a = a;
    m_b = b;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fd400 ?At16_8fd400@Range16@exe_an@@QAEPAUElem16@2@H@Z size=12
Elem16* Range16::At16_8fd400(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fd420 ?Init_8fd420@Zero1@exe_an@@QAEAAU12@XZ size=9
Zero1& Zero1::Init_8fd420() {
    m_v = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fd440 ?Store_8fd440@Search16@exe_an@@QAEXHH@Z size=52
void Search16::Store_8fd440(s32 key, s32 value) {
    for (s32 i = 0; i < m_count; i++)
        if (m_items[i].m_v[0] == key) {
            m_items[i].m_v[0] = value;
            break;
        }
}

// FUNCTION: SpinTires.exe 0x008fd5e0 ?At8_8fd5e0@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8fd5e0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fd5f0 ?At8_8fd5f0@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8fd5f0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fd620 ?Mask30_8fd620@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask30_8fd620() const {
    return m_limit & 0x3FFFFFFF;
}

// Residue: target `mov dword ptr [eax], 0xc1799c` vs base `mov [eax+0xc], ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x008fdb80 ?Init130_8fdb80@VtblWide@exe_an@@QAEAAU12@HH@Z
// RELOC: 0x1b DIR32 _g_AN_Vtbl_c1799c
VtblWide& VtblWide::Init130_8fdb80(s32 a, s32 b) {
    m_type = 0;
    m_8 = 0;
    m_vtable = &g_AN_Vtbl_c1799c;
    m_c = 0;
    m_10 = 0;
    m_14 = 0x80000000;
    m_18 = a;
    m_1c = b;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fdbb0 ?Init125_8fdbb0@VtblWide@exe_an@@QAEAAU12@HHH@Z
// RELOC: 0x1c DIR32 _g_AN_Vtbl_c17a3c
VtblWide& VtblWide::Init125_8fdbb0(s32 a, s32 b, s32 c) {
    m_type = 0;
    m_8 = 0;
    m_c = a;
    m_vtable = &g_AN_Vtbl_c17a3c;
    m_10 = b;
    m_14 = c;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fe130 ?At8_8fe130@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8fe130(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fe140 ?GetExtra_8fe140@Range8@exe_an@@QBEHH@Z size=13
s32 Range8::GetExtra_8fe140(int index) const {
    return m_begin[index].m_extra;
}

// FUNCTION: SpinTires.exe 0x008fe150 ?At8_8fe150@Range8@exe_an@@QAEPAUElem8@2@H@Z size=12
Elem8* Range8::At8_8fe150(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008fe160 ?GetExtra_8fe160@Range8@exe_an@@QBEHH@Z size=13
s32 Range8::GetExtra_8fe160(int index) const {
    return m_begin[index].m_extra;
}

// FUNCTION: SpinTires.exe 0x008fe190 ?GetExtra_8fe190@Range8@exe_an@@QBEHH@Z size=13
s32 Range8::GetExtra_8fe190(int index) const {
    return m_begin[index].m_extra;
}

// FUNCTION: SpinTires.exe 0x008fe1a0 ?CheckLE_8fe1a0@Count8@exe_an@@QBEPA_NPA_NH@Z size=19
bool* Count8::CheckLE_8fe1a0(bool* result, s32 v) const {
    *result = v <= m_count;
    return result;
}

// Residue: target `mov dword ptr [eax], 0xc17adc` vs base `mov [eax+0xc], ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x008fe1c0 ?Init131_8fe1c0@VtblWide@exe_an@@QAEAAU12@HH@Z
// RELOC: 0x1b DIR32 _g_AN_Vtbl_c17adc
VtblWide& VtblWide::Init131_8fe1c0(s32 a, s32 b) {
    m_type = 0;
    m_8 = 0;
    m_vtable = &g_AN_Vtbl_c17adc;
    m_c = 0;
    m_10 = 0;
    m_14 = 0x80000000;
    m_18 = a;
    m_1c = b;
    return *this;
}

// Residue: target `mov dword ptr [eax], 0xc17b7c` vs base `mov [eax+0xc], ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x008fe230 ?Init132_8fe230@VtblWide@exe_an@@QAEAAU12@HH@Z
// RELOC: 0x1b DIR32 _g_AN_Vtbl_c17b7c
VtblWide& VtblWide::Init132_8fe230(s32 a, s32 b) {
    m_type = 0;
    m_8 = 0;
    m_vtable = &g_AN_Vtbl_c17b7c;
    m_c = 0;
    m_10 = 0;
    m_14 = 0x80000000;
    m_18 = a;
    m_1c = b;
    return *this;
}

// Residue: target `mov dword ptr [eax], 0xc17c1c` vs base `mov [eax+0xc], ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x008fe2a0 ?Init133_8fe2a0@VtblWide@exe_an@@QAEAAU12@HH@Z
// RELOC: 0x1b DIR32 _g_AN_Vtbl_c17c1c
VtblWide& VtblWide::Init133_8fe2a0(s32 a, s32 b) {
    m_type = 0;
    m_8 = 0;
    m_vtable = &g_AN_Vtbl_c17c1c;
    m_c = 0;
    m_10 = 0;
    m_14 = 0x80000000;
    m_18 = a;
    m_1c = b;
    return *this;
}

// Residue: target `mov dword ptr [eax], 0xc17cbc` vs base `mov [eax+0xc], ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x008fe310 ?Init134_8fe310@VtblWide@exe_an@@QAEAAU12@HH@Z
// RELOC: 0x1b DIR32 _g_AN_Vtbl_c17cbc
VtblWide& VtblWide::Init134_8fe310(s32 a, s32 b) {
    m_type = 0;
    m_8 = 0;
    m_vtable = &g_AN_Vtbl_c17cbc;
    m_c = 0;
    m_10 = 0;
    m_14 = 0x80000000;
    m_18 = a;
    m_1c = b;
    return *this;
}

// Residue: target `mov dword ptr [eax], 0xc17d5c` vs base `mov [eax+0xc], ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x008fe380 ?Init135_8fe380@VtblWide@exe_an@@QAEAAU12@HH@Z
// RELOC: 0x1b DIR32 _g_AN_Vtbl_c17d5c
VtblWide& VtblWide::Init135_8fe380(s32 a, s32 b) {
    m_type = 0;
    m_8 = 0;
    m_vtable = &g_AN_Vtbl_c17d5c;
    m_c = 0;
    m_10 = 0;
    m_14 = 0x80000000;
    m_18 = a;
    m_1c = b;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fe3e0 ?Fill4_8fe3e0@exe_an@@YAXPAHH0@Z size=33
void Fill4_8fe3e0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++)
        dst[i] = *src;
}

// FUNCTION: SpinTires.exe 0x008fe490 ?Mask31Size_8fe490@Range3@exe_an@@QBEIXZ size=9
u32 Range3::Mask31Size_8fe490() const {
    return m_size & 0x7FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x008fe4a0 ?GetKey_8fe4a0@Range8@exe_an@@QBEHH@Z size=12
s32 Range8::GetKey_8fe4a0(int index) const {
    return m_begin[index].m_key;
}

// FUNCTION: SpinTires.exe 0x008fe4b0 ?CheckLE_8fe4b0@Count8@exe_an@@QBEPA_NPA_NH@Z size=19
bool* Count8::CheckLE_8fe4b0(bool* result, s32 v) const {
    *result = v <= m_count;
    return result;
}

// FUNCTION: SpinTires.exe 0x008fe4d0 ?Init800_8fe4d0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8fe4d0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fe4f0 ?Init800_8fe4f0@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8fe4f0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fe510 ?Init800_8fe510@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8fe510() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fe530 ?Init800_8fe530@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8fe530() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fe550 ?Init800_8fe550@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8fe550() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fe570 ?Push_8fe570@Push4@exe_an@@QAEPAHPAH@Z size=22
s32* Push4::Push_8fe570(s32* v) {
    s32* p = m_items + m_count;
    *p = *v;
    m_count++;
    return p;
}

// FUNCTION: SpinTires.exe 0x008fe670 ?ClearSize_8fe670@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8fe670() {
    m_size = 0;
}

// Residue: target `<nop>` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x008fe940 ?Erase2_8fe940@Elem16VecB@exe_an@@QAEXH@Z
void Elem16VecB::Erase2_8fe940(int index) {
    m_count--;
    if (index != m_count)
        m_items[index].m_a = m_items[m_count].m_a;
}

// Residue: target `mov eax, [ecx+0x4]` vs base `mov edx, [ecx+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008feac0 ?Erase_8feac0@Elem8Array@exe_an@@QAEXH@Z
void Elem8Array::Erase_8feac0(int index) {
    m_count--;
    if (index != m_count)
        m_items[index] = m_items[m_count];
}

// FUNCTION: SpinTires.exe 0x008feb00 ?ClearSize_8feb00@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8feb00() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008feb50 ?ClearSize_8feb50@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8feb50() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008feba0 ?Push_8feba0@Push4@exe_an@@QAEPAHPAH@Z size=22
s32* Push4::Push_8feba0(s32* v) {
    s32* p = m_items + m_count;
    *p = *v;
    m_count++;
    return p;
}

// FUNCTION: SpinTires.exe 0x008fece0 ?SetExtra_8fece0@Range8@exe_an@@QAEXHH@Z size=17
void Range8::SetExtra_8fece0(int index, s32 v) {
    m_begin[index].m_extra = v;
}

// FUNCTION: SpinTires.exe 0x008fed40 ?ClearSize_8fed40@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8fed40() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008fed90 ?ClearSize_8fed90@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8fed90() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008feda0 ?ClearSize_8feda0@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8feda0() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008fedb0 ?ClearSize_8fedb0@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8fedb0() {
    m_size = 0;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008fedc0 ?Copy24Skip_8fedc0@exe_an@@YAXPAHH0@Z
void Copy24Skip_8fedc0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        if (dst) {
            dst[0] = src[0];
            dst[2] = src[2];
            dst[3] = src[3];
            dst[4] = src[4];
            dst[5] = src[5];
        }
        dst += 6;
    }
}

// FUNCTION: SpinTires.exe 0x008fee10 ?ClearSize_8fee10@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8fee10() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008fee20 ?FillZero16_8fee20@exe_an@@YAXPAHH@Z size=35
void FillZero16_8fee20(s32* dst, s32 n) {
    if (n > 0) {
        do {
            if (dst)
                *dst = 0;
            dst += 4;
        } while (--n);
    }
}

// FUNCTION: SpinTires.exe 0x008fee50 ?ClearSize_8fee50@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8fee50() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008fee60 ?FillZero8_8fee60@exe_an@@YAXPAHH@Z size=35
void FillZero8_8fee60(s32* dst, s32 n) {
    if (n > 0) {
        do {
            if (dst)
                *dst = 0;
            dst += 2;
        } while (--n);
    }
}

// FUNCTION: SpinTires.exe 0x008fef40 ?ClearSize_8fef40@Range3@exe_an@@QAEXXZ size=8
void Range3::ClearSize_8fef40() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008ff990 ?InitFF_8ff990@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8ff990() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xFFFFFFFF;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ff9d0 ?FindNext_8ff9d0@FindRange8@exe_an@@QBEHH@Z size=33
int FindRange8::FindNext_8ff9d0(int index) const {
    int i = index + 1;
    if (i <= m_count) {
        Elem8* p = m_begin + i;
        do {
            if (p->m_key != -1)
                break;
            ++i;
            ++p;
        } while (i <= m_count);
    }
    return i;
}

// FUNCTION: SpinTires.exe 0x008fff40 ?InitFF_8fff40@Range3@exe_an@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8fff40() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xFFFFFFFF;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008fff80 ?FindNext_8fff80@FindRange8@exe_an@@QBEHH@Z size=33
int FindRange8::FindNext_8fff80(int index) const {
    int i = index + 1;
    if (i <= m_count) {
        Elem8* p = m_begin + i;
        do {
            if (p->m_key != -1)
                break;
            ++i;
            ++p;
        } while (i <= m_count);
    }
    return i;
}

} // namespace exe_an
