#include "exe/exe_an.h"
#include <string.h>

extern "C" u32 g_AN_Vtbl_c164fc;
extern "C" u32 g_AN_Vtbl_bece58;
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

extern "C" u32 g_AN_TlsIndex;

extern "C" Allocator g_AN_Alloc34;
extern "C" Allocator g_AN_Allocc9d02c;
extern "C" Allocator g_AN_Allocc9d034;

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

// FUNCTION: SpinTires.exe 0x008e3390 ?Copy8x2_8e3390@exe_an@@YAXPAHH0@Z
void Copy8x2_8e3390(s32* dst, s32 n, s32* src) {
    s32* d = dst;
    for (s32 i = 0; i < n; i++) {
        *(Elem8*)(d + i * 2) = *(const Elem8*)src;
    }
}

// FUNCTION: SpinTires.exe 0x008e3740 ?Init136_8e3740@VtblWide@exe_an@@QAEAAU12@HHH@Z
// RELOC: 0x1c DIR32 _g_AN_Vtbl_c168e8
VtblWide& VtblWide::Init136_8e3740(s32 a, s32 b, s32 c) {
    m_type = 1;
    m_c = a;
    m_vtable = &g_AN_Vtbl_c168e8;
    m_10 = b;
    m_14 = 1;
    m_8 = c;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e37d0 ?Init137_8e37d0@VtblWide@exe_an@@QAEAAU12@HHH@Z
// RELOC: 0x1c DIR32 _g_AN_Vtbl_c168e8
VtblWide& VtblWide::Init137_8e37d0(s32 a, s32 b, s32 c) {
    m_type = 1;
    m_c = a;
    m_vtable = &g_AN_Vtbl_c168e8;
    m_10 = b;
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

// FUNCTION: SpinTires.exe 0x008e7090 ?Copy16Checked_8e7090@exe_an@@YAXPAHH0@Z
void Copy16Checked_8e7090(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        s32* d = dst + i * 4;
        if (d) {
            *(Elem16*)d = *(const Elem16*)src;
        }
    }
}

// FUNCTION: SpinTires.exe 0x008e70d0 ?Copy8Checked_8e70d0@exe_an@@YAXPAHH0@Z
void Copy8Checked_8e70d0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        s32* d = dst + i * 2;
        if (d) {
            *(Elem8*)d = *(const Elem8*)src;
        }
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

// FUNCTION: SpinTires.exe 0x008ea780 ?Copy8Checked_8ea780@exe_an@@YAXPAHH0@Z
void Copy8Checked_8ea780(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        s32* d = dst + i * 2;
        if (d) {
            *(Elem8*)d = *(const Elem8*)src;
        }
    }
}

// FUNCTION: SpinTires.exe 0x008ea7b0 ?Copy8Checked_8ea7b0@exe_an@@YAXPAHH0@Z
void Copy8Checked_8ea7b0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        s32* d = dst + i * 2;
        if (d) {
            *(Elem8*)d = *(const Elem8*)src;
        }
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

// FUNCTION: SpinTires.exe 0x008ec8c0 ?Copy8x2_8ec8c0@exe_an@@YAXPAHH0@Z
void Copy8x2_8ec8c0(s32* dst, s32 n, s32* src) {
    s32* d = dst;
    for (s32 i = 0; i < n; i++) {
        *(Elem8*)(d + i * 2) = *(const Elem8*)src;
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

// FUNCTION: SpinTires.exe 0x008ee5c0 ?Copy8x2_8ee5c0@exe_an@@YAXPAHH0@Z
void Copy8x2_8ee5c0(s32* dst, s32 n, s32* src) {
    s32* d = dst;
    for (s32 i = 0; i < n; i++) {
        *(Elem8*)(d + i * 2) = *(const Elem8*)src;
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

// FUNCTION: SpinTires.exe 0x008ee7b0 ?Copy24Checked_8ee7b0@exe_an@@YAXPAHH0@Z
void Copy24Checked_8ee7b0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        s32* d = dst + i * 6;
        if (d) {
            *(Elem24*)d = *(const Elem24*)src;
        }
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

// FUNCTION: SpinTires.exe 0x008f01d0 ?Copy8Checked_8f01d0@exe_an@@YAXPAHH0@Z
void Copy8Checked_8f01d0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        s32* d = dst + i * 2;
        if (d) {
            *(Elem8*)d = *(const Elem8*)src;
        }
    }
}

// FUNCTION: SpinTires.exe 0x008f0200 ?Fill4Checked_8f0200@exe_an@@YAXPAHH0@Z
void Fill4Checked_8f0200(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        s32* d = dst + i;
        if (d)
            *d = *src;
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

// FUNCTION: SpinTires.exe 0x008f31d0 ?Copy8Checked_8f31d0@exe_an@@YAXPAHH0@Z
void Copy8Checked_8f31d0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        s32* d = dst + i * 2;
        if (d) {
            *(Elem8*)d = *(const Elem8*)src;
        }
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

// FUNCTION: SpinTires.exe 0x008f52e0 ?Copy12Checked_8f52e0@exe_an@@YAXPAHH0@Z
void Copy12Checked_8f52e0(s32* dst, s32 n, s32* src) {
    for (s32 i = 0; i < n; i++) {
        s32* d = dst + i * 3;
        if (d) {
            *(Elem12*)d = *(const Elem12*)src;
        }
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
// RELOC: 0x11 DIR32 _g_AN_Vtbl_c1799c
VtblWide& VtblWide::Init130_8fdb80(s32 a, s32 b) {
    m_vtable = &g_AN_Vtbl_c1799c;
    m_type = 0;
    m_8 = 0;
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
// RELOC: 0x11 DIR32 _g_AN_Vtbl_c17adc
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
// RELOC: 0x11 DIR32 _g_AN_Vtbl_c17b7c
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
// RELOC: 0x11 DIR32 _g_AN_Vtbl_c17c1c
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
// RELOC: 0x11 DIR32 _g_AN_Vtbl_c17cbc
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
// RELOC: 0x11 DIR32 _g_AN_Vtbl_c17d5c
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

// FUNCTION: SpinTires.exe 0x008feac0 ?Erase_8feac0@Elem8Array@exe_an@@QAEXH@Z
void Elem8Array::Erase_8feac0(int index) {
    --m_count;
    const int bytes = (m_count - index) * static_cast<int>(sizeof(Elem8));
    unsigned char* dst = reinterpret_cast<unsigned char*>(m_items + index);
    const unsigned char* src = dst + sizeof(Elem8);
    // Copy forward because the tail overlaps the destination.
    for (int offset = 0; offset < bytes; offset += sizeof(s32)) {
        memcpy(dst + offset, src + offset, sizeof(s32));
    }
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

// Probe batch: no annotations yet.
// FUNCTION: SpinTires.exe 0x008e1dc0 ?Nop_8e1dc0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e1dc0() {
}

// FUNCTION: SpinTires.exe 0x008e0c90 ?Get0_8e0c90@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8e0c90() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008e0c80 ?Get4_8e0c80@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8e0c80() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008e17c0 ?Get10_8e17c0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get10_8e17c0() const {
    return m_10;
}

// FUNCTION: SpinTires.exe 0x008e1a20 ?Zero_8e1a20@FieldView@exe_an@@QAEHXZ
s32 FieldView::Zero_8e1a20() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008e1a50 ?Nop2_8e1a50@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1a50(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e0d70 ?ZeroArg_8e0d70@FieldView@exe_an@@QAEHH@Z
s32 FieldView::ZeroArg_8e0d70(s32 v) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008e3aa0 ?Self_8e3aa0@FieldView@exe_an@@QAEAAU12@XZ
FieldView& FieldView::Self_8e3aa0() {
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ef4c0 ?SelfArg_8ef4c0@FieldView@exe_an@@QAEAAU12@H@Z
FieldView& FieldView::SelfArg_8ef4c0(s32 v) {
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e0c50 ?Set_8e0c50@VtblStore@exe_an@@QAEXXZ
// RELOC: 0x2 DIR32 _g_AN_Vtbl_c164fc
void VtblStore::Set_8e0c50() {
    m_vtable = (u32)&g_AN_Vtbl_c164fc;
}

// FUNCTION: SpinTires.exe 0x008ef420 ?GetArg2_8ef420@exe_an@@YAHHH@Z
s32 GetArg2_8ef420(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008e6520 ?Nop_8e6520@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6520() {
}

// FUNCTION: SpinTires.exe 0x008e6550 ?Nop_8e6550@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6550() {
}

// FUNCTION: SpinTires.exe 0x008e65a0 ?Nop_8e65a0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e65a0() {
}

// FUNCTION: SpinTires.exe 0x008e6630 ?Nop_8e6630@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6630() {
}

// FUNCTION: SpinTires.exe 0x008e6670 ?Nop_8e6670@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6670() {
}

// FUNCTION: SpinTires.exe 0x008e66d0 ?Nop_8e66d0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e66d0() {
}

// FUNCTION: SpinTires.exe 0x008e6710 ?Nop_8e6710@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6710() {
}

// FUNCTION: SpinTires.exe 0x008e6770 ?Nop_8e6770@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6770() {
}

// FUNCTION: SpinTires.exe 0x008e6800 ?Nop_8e6800@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6800() {
}

// FUNCTION: SpinTires.exe 0x008e6840 ?Nop_8e6840@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6840() {
}

// FUNCTION: SpinTires.exe 0x008e6890 ?Nop_8e6890@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6890() {
}

// FUNCTION: SpinTires.exe 0x008e6a60 ?Nop_8e6a60@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6a60() {
}

// FUNCTION: SpinTires.exe 0x008e6a70 ?Nop_8e6a70@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6a70() {
}

// FUNCTION: SpinTires.exe 0x008e6a80 ?Nop_8e6a80@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6a80() {
}

// FUNCTION: SpinTires.exe 0x008e6a90 ?Nop_8e6a90@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6a90() {
}

// FUNCTION: SpinTires.exe 0x008e6aa0 ?Nop_8e6aa0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6aa0() {
}

// FUNCTION: SpinTires.exe 0x008e6ab0 ?Nop_8e6ab0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6ab0() {
}

// FUNCTION: SpinTires.exe 0x008e6ac0 ?Nop_8e6ac0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6ac0() {
}

// FUNCTION: SpinTires.exe 0x008e6ad0 ?Nop_8e6ad0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6ad0() {
}

// FUNCTION: SpinTires.exe 0x008e6b60 ?Nop_8e6b60@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8e6b60() {
}

// FUNCTION: SpinTires.exe 0x008ea2e0 ?Nop_8ea2e0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ea2e0() {
}

// FUNCTION: SpinTires.exe 0x008ea330 ?Nop_8ea330@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ea330() {
}

// FUNCTION: SpinTires.exe 0x008ea380 ?Nop_8ea380@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ea380() {
}

// FUNCTION: SpinTires.exe 0x008ea3b0 ?Nop_8ea3b0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ea3b0() {
}

// FUNCTION: SpinTires.exe 0x008ea3c0 ?Nop_8ea3c0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ea3c0() {
}

// FUNCTION: SpinTires.exe 0x008ea3d0 ?Nop_8ea3d0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ea3d0() {
}

// FUNCTION: SpinTires.exe 0x008ea530 ?Nop_8ea530@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ea530() {
}

// FUNCTION: SpinTires.exe 0x008ea540 ?Nop_8ea540@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ea540() {
}

// FUNCTION: SpinTires.exe 0x008ea550 ?Nop_8ea550@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ea550() {
}

// FUNCTION: SpinTires.exe 0x008ea560 ?Nop_8ea560@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ea560() {
}

// FUNCTION: SpinTires.exe 0x008ec7f0 ?Nop_8ec7f0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ec7f0() {
}

// FUNCTION: SpinTires.exe 0x008ec850 ?Nop_8ec850@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ec850() {
}

// FUNCTION: SpinTires.exe 0x008ec890 ?Nop_8ec890@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ec890() {
}

// FUNCTION: SpinTires.exe 0x008ec930 ?Nop_8ec930@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ec930() {
}

// FUNCTION: SpinTires.exe 0x008ec940 ?Nop_8ec940@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ec940() {
}

// FUNCTION: SpinTires.exe 0x008ec950 ?Nop_8ec950@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ec950() {
}

// FUNCTION: SpinTires.exe 0x008ec990 ?Nop_8ec990@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ec990() {
}

// FUNCTION: SpinTires.exe 0x008ec9a0 ?Nop_8ec9a0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ec9a0() {
}

// FUNCTION: SpinTires.exe 0x008ee530 ?Nop_8ee530@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ee530() {
}

// FUNCTION: SpinTires.exe 0x008ee560 ?Nop_8ee560@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ee560() {
}

// FUNCTION: SpinTires.exe 0x008ee590 ?Nop_8ee590@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ee590() {
}

// FUNCTION: SpinTires.exe 0x008ee690 ?Nop_8ee690@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ee690() {
}

// FUNCTION: SpinTires.exe 0x008ee6a0 ?Nop_8ee6a0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ee6a0() {
}

// FUNCTION: SpinTires.exe 0x008ee6b0 ?Nop_8ee6b0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ee6b0() {
}

// FUNCTION: SpinTires.exe 0x008ee6c0 ?Nop_8ee6c0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ee6c0() {
}

// FUNCTION: SpinTires.exe 0x008ef440 ?Nop_8ef440@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ef440() {
}

// FUNCTION: SpinTires.exe 0x008ef450 ?Nop_8ef450@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ef450() {
}

// FUNCTION: SpinTires.exe 0x008ef480 ?Nop_8ef480@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ef480() {
}

// FUNCTION: SpinTires.exe 0x008ef490 ?Nop_8ef490@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ef490() {
}

// FUNCTION: SpinTires.exe 0x008ef530 ?Nop_8ef530@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8ef530() {
}

// FUNCTION: SpinTires.exe 0x008efa50 ?Nop_8efa50@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8efa50() {
}

// FUNCTION: SpinTires.exe 0x008efaa0 ?Nop_8efaa0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8efaa0() {
}

// FUNCTION: SpinTires.exe 0x008efb90 ?Nop_8efb90@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8efb90() {
}

// FUNCTION: SpinTires.exe 0x008f05a0 ?Nop_8f05a0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f05a0() {
}

// FUNCTION: SpinTires.exe 0x008f2350 ?Nop_8f2350@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f2350() {
}

// FUNCTION: SpinTires.exe 0x008f3080 ?Nop_8f3080@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f3080() {
}

// FUNCTION: SpinTires.exe 0x008f3170 ?Nop_8f3170@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f3170() {
}

// FUNCTION: SpinTires.exe 0x008f3e50 ?Nop_8f3e50@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f3e50() {
}

// FUNCTION: SpinTires.exe 0x008f3e60 ?Nop_8f3e60@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f3e60() {
}

// FUNCTION: SpinTires.exe 0x008f3e90 ?Nop_8f3e90@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f3e90() {
}

// FUNCTION: SpinTires.exe 0x008f3ea0 ?Nop_8f3ea0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f3ea0() {
}

// FUNCTION: SpinTires.exe 0x008f3fa0 ?Nop_8f3fa0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f3fa0() {
}

// FUNCTION: SpinTires.exe 0x008f3ff0 ?Nop_8f3ff0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f3ff0() {
}

// FUNCTION: SpinTires.exe 0x008f4030 ?Nop_8f4030@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f4030() {
}

// FUNCTION: SpinTires.exe 0x008f45f0 ?Nop_8f45f0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f45f0() {
}

// FUNCTION: SpinTires.exe 0x008f4610 ?Nop_8f4610@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f4610() {
}

// FUNCTION: SpinTires.exe 0x008f4620 ?Nop_8f4620@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f4620() {
}

// FUNCTION: SpinTires.exe 0x008f4980 ?Nop_8f4980@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f4980() {
}

// FUNCTION: SpinTires.exe 0x008f49a0 ?Nop_8f49a0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f49a0() {
}

// FUNCTION: SpinTires.exe 0x008f49c0 ?Nop_8f49c0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f49c0() {
}

// FUNCTION: SpinTires.exe 0x008f4cd0 ?Nop_8f4cd0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f4cd0() {
}

// FUNCTION: SpinTires.exe 0x008f6cf0 ?Nop_8f6cf0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f6cf0() {
}

// FUNCTION: SpinTires.exe 0x008f6e40 ?Nop_8f6e40@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f6e40() {
}

// FUNCTION: SpinTires.exe 0x008f6e50 ?Nop_8f6e50@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8f6e50() {
}

// FUNCTION: SpinTires.exe 0x008fc8f0 ?Nop_8fc8f0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fc8f0() {
}

// FUNCTION: SpinTires.exe 0x008fc940 ?Nop_8fc940@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fc940() {
}

// FUNCTION: SpinTires.exe 0x008fc980 ?Nop_8fc980@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fc980() {
}

// FUNCTION: SpinTires.exe 0x008fc9b0 ?Nop_8fc9b0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fc9b0() {
}

// FUNCTION: SpinTires.exe 0x008fca50 ?Nop_8fca50@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fca50() {
}

// FUNCTION: SpinTires.exe 0x008fcaa0 ?Nop_8fcaa0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fcaa0() {
}

// FUNCTION: SpinTires.exe 0x008fcb60 ?Nop_8fcb60@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fcb60() {
}

// FUNCTION: SpinTires.exe 0x008fcbb0 ?Nop_8fcbb0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fcbb0() {
}

// FUNCTION: SpinTires.exe 0x008fcbe0 ?Nop_8fcbe0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fcbe0() {
}

// FUNCTION: SpinTires.exe 0x008fcc30 ?Nop_8fcc30@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fcc30() {
}

// FUNCTION: SpinTires.exe 0x008fcc80 ?Nop_8fcc80@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fcc80() {
}

// FUNCTION: SpinTires.exe 0x008fcd30 ?Nop_8fcd30@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fcd30() {
}

// FUNCTION: SpinTires.exe 0x008fcd60 ?Nop_8fcd60@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fcd60() {
}

// FUNCTION: SpinTires.exe 0x008fcdc0 ?Nop_8fcdc0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fcdc0() {
}

// FUNCTION: SpinTires.exe 0x008fce10 ?Nop_8fce10@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fce10() {
}

// FUNCTION: SpinTires.exe 0x008fce50 ?Nop_8fce50@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fce50() {
}

// FUNCTION: SpinTires.exe 0x008fce90 ?Nop_8fce90@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fce90() {
}

// FUNCTION: SpinTires.exe 0x008fceb0 ?Nop_8fceb0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fceb0() {
}

// FUNCTION: SpinTires.exe 0x008fced0 ?Nop_8fced0@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fced0() {
}

// FUNCTION: SpinTires.exe 0x008fcf20 ?Nop_8fcf20@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fcf20() {
}

// FUNCTION: SpinTires.exe 0x008fcf90 ?Nop_8fcf90@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fcf90() {
}

// FUNCTION: SpinTires.exe 0x008fd040 ?Nop_8fd040@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fd040() {
}

// FUNCTION: SpinTires.exe 0x008fd050 ?Nop_8fd050@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fd050() {
}

// FUNCTION: SpinTires.exe 0x008fd060 ?Nop_8fd060@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fd060() {
}

// FUNCTION: SpinTires.exe 0x008fd300 ?Nop_8fd300@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fd300() {
}

// FUNCTION: SpinTires.exe 0x008fd650 ?Nop_8fd650@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fd650() {
}

// FUNCTION: SpinTires.exe 0x008fd690 ?Nop_8fd690@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fd690() {
}

// FUNCTION: SpinTires.exe 0x008fdc70 ?Nop_8fdc70@EmptyBody@exe_an@@QAEXXZ
void EmptyBody::Nop_8fdc70() {
}

// FUNCTION: SpinTires.exe 0x008e6570 ?Get4_8e6570@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8e6570() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008e65d0 ?Get4_8e65d0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8e65d0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008e6740 ?Get4_8e6740@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8e6740() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008e6790 ?Get4_8e6790@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8e6790() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008e6930 ?Get4_8e6930@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8e6930() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008e6970 ?Get4_8e6970@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8e6970() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008e69b0 ?Get4_8e69b0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8e69b0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008e6db0 ?Get4_8e6db0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8e6db0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008ea300 ?Get4_8ea300@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8ea300() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008ea350 ?Get4_8ea350@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8ea350() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008ec6c0 ?Get4_8ec6c0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8ec6c0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008ec6e0 ?Get4_8ec6e0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8ec6e0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008ec740 ?Get4_8ec740@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8ec740() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008ec790 ?Get4_8ec790@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8ec790() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008ec810 ?Get4_8ec810@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8ec810() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008ee650 ?Get4_8ee650@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8ee650() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008efa70 ?Get4_8efa70@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8efa70() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008efac0 ?Get4_8efac0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8efac0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008efad0 ?Get4_8efad0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8efad0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008f3120 ?Get4_8f3120@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8f3120() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008f3fc0 ?Get4_8f3fc0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8f3fc0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008f4020 ?Get4_8f4020@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8f4020() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008f4cb0 ?Get4_8f4cb0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8f4cb0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008f6be0 ?Get4_8f6be0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8f6be0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008fc910 ?Get4_8fc910@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8fc910() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008fc9a0 ?Get4_8fc9a0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8fc9a0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008fca70 ?Get4_8fca70@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8fca70() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008fcad0 ?Get4_8fcad0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8fcad0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008fcb80 ?Get4_8fcb80@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8fcb80() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008fcc00 ?Get4_8fcc00@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8fcc00() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008fcc50 ?Get4_8fcc50@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8fcc50() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008fcca0 ?Get4_8fcca0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8fcca0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008fcf70 ?Get4_8fcf70@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8fcf70() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008fd600 ?Get4_8fd600@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8fd600() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008fe120 ?Get4_8fe120@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get4_8fe120() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x008e1a70 ?Nop2_8e1a70@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1a70(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1a90 ?Nop2_8e1a90@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1a90(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1ac0 ?Nop2_8e1ac0@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1ac0(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1ae0 ?Nop2_8e1ae0@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1ae0(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1b20 ?Nop2_8e1b20@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1b20(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1b40 ?Nop2_8e1b40@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1b40(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1b50 ?Nop2_8e1b50@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1b50(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1b60 ?Nop2_8e1b60@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1b60(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1b70 ?Nop2_8e1b70@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1b70(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1b80 ?Nop2_8e1b80@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1b80(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1b90 ?Nop2_8e1b90@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1b90(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1ba0 ?Nop2_8e1ba0@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1ba0(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1bb0 ?Nop2_8e1bb0@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1bb0(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1bc0 ?Nop2_8e1bc0@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1bc0(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1bd0 ?Nop2_8e1bd0@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1bd0(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1be0 ?Nop2_8e1be0@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1be0(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1bf0 ?Nop2_8e1bf0@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1bf0(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1c00 ?Nop2_8e1c00@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1c00(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1df0 ?Nop2_8e1df0@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e1df0(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e23e0 ?Nop2_8e23e0@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8e23e0(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008fdd20 ?Nop2_8fdd20@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8fdd20(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008fdd30 ?Nop2_8fdd30@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8fdd30(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008fdd40 ?Nop2_8fdd40@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8fdd40(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008fdd50 ?Nop2_8fdd50@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8fdd50(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008fdd60 ?Nop2_8fdd60@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8fdd60(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008fdd70 ?Nop2_8fdd70@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8fdd70(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008fdd80 ?Nop2_8fdd80@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8fdd80(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008fdd90 ?Nop2_8fdd90@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8fdd90(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008fdda0 ?Nop2_8fdda0@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8fdda0(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008fddb0 ?Nop2_8fddb0@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8fddb0(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008fddc0 ?Nop2_8fddc0@FieldView@exe_an@@QAEXHH@Z
void FieldView::Nop2_8fddc0(s32 a, s32 b) {
}

// FUNCTION: SpinTires.exe 0x008e1580 ?Get0_8e1580@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8e1580() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008e15f0 ?Get0_8e15f0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8e15f0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008e1690 ?Get0_8e1690@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8e1690() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008e16a0 ?Get0_8e16a0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8e16a0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008e2400 ?Get0_8e2400@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8e2400() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008e2880 ?Get0_8e2880@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8e2880() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008e2890 ?Get0_8e2890@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8e2890() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008e28a0 ?Get0_8e28a0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8e28a0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008e3b40 ?Get0_8e3b40@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8e3b40() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008e6da0 ?Get0_8e6da0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8e6da0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008e81a0 ?Get0_8e81a0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8e81a0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008ec6f0 ?Get0_8ec6f0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8ec6f0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008ec820 ?Get0_8ec820@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8ec820() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008ef4f0 ?Get0_8ef4f0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8ef4f0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008efc00 ?Get0_8efc00@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8efc00() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008f3090 ?Get0_8f3090@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8f3090() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008f3f00 ?Get0_8f3f00@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8f3f00() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008f4560 ?Get0_8f4560@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8f4560() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008f4910 ?Get0_8f4910@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8f4910() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008f4920 ?Get0_8f4920@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8f4920() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008f4960 ?Get0_8f4960@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8f4960() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008fa5a0 ?Get0_8fa5a0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8fa5a0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008fa600 ?Get0_8fa600@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8fa600() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008fcae0 ?Get0_8fcae0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8fcae0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008fcb30 ?Get0_8fcb30@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8fcb30() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008fcdd0 ?Get0_8fcdd0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8fcdd0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008fd410 ?Get0_8fd410@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8fd410() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008fd610 ?Get0_8fd610@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8fd610() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008fe8d0 ?Get0_8fe8d0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8fe8d0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008fe930 ?Get0_8fe930@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get0_8fe930() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x008e1d60 ?Zero_8e1d60@FieldView@exe_an@@QAEHXZ
s32 FieldView::Zero_8e1d60() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008fd3b0 ?Zero_8fd3b0@FieldView@exe_an@@QAEHXZ
s32 FieldView::Zero_8fd3b0() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008fd5b0 ?Zero_8fd5b0@FieldView@exe_an@@QAEHXZ
s32 FieldView::Zero_8fd5b0() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008fdc40 ?Zero_8fdc40@FieldView@exe_an@@QAEHXZ
s32 FieldView::Zero_8fdc40() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008fdd10 ?Zero_8fdd10@FieldView@exe_an@@QAEHXZ
s32 FieldView::Zero_8fdd10() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008fe210 ?Zero_8fe210@FieldView@exe_an@@QAEHXZ
s32 FieldView::Zero_8fe210() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008fe280 ?Zero_8fe280@FieldView@exe_an@@QAEHXZ
s32 FieldView::Zero_8fe280() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008fe2f0 ?Zero_8fe2f0@FieldView@exe_an@@QAEHXZ
s32 FieldView::Zero_8fe2f0() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008fe360 ?Zero_8fe360@FieldView@exe_an@@QAEHXZ
s32 FieldView::Zero_8fe360() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008fe3d0 ?Zero_8fe3d0@FieldView@exe_an@@QAEHXZ
s32 FieldView::Zero_8fe3d0() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008ef430 ?GetArg2_8ef430@exe_an@@YAHHH@Z
s32 GetArg2_8ef430(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008ef460 ?GetArg2_8ef460@exe_an@@YAHHH@Z
s32 GetArg2_8ef460(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008ef470 ?GetArg2_8ef470@exe_an@@YAHHH@Z
s32 GetArg2_8ef470(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008f3040 ?GetArg2_8f3040@exe_an@@YAHHH@Z
s32 GetArg2_8f3040(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008f3050 ?GetArg2_8f3050@exe_an@@YAHHH@Z
s32 GetArg2_8f3050(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008f3e30 ?GetArg2_8f3e30@exe_an@@YAHHH@Z
s32 GetArg2_8f3e30(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008f3e40 ?GetArg2_8f3e40@exe_an@@YAHHH@Z
s32 GetArg2_8f3e40(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008f3e70 ?GetArg2_8f3e70@exe_an@@YAHHH@Z
s32 GetArg2_8f3e70(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008f3e80 ?GetArg2_8f3e80@exe_an@@YAHHH@Z
s32 GetArg2_8f3e80(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008e1a30 ?ZeroArg_8e1a30@FieldView@exe_an@@QAEHH@Z
s32 FieldView::ZeroArg_8e1a30(s32 v) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008e1a40 ?ZeroArg_8e1a40@FieldView@exe_an@@QAEHH@Z
s32 FieldView::ZeroArg_8e1a40(s32 v) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008e1a60 ?ZeroArg_8e1a60@FieldView@exe_an@@QAEHH@Z
s32 FieldView::ZeroArg_8e1a60(s32 v) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008e1ad0 ?ZeroArg_8e1ad0@FieldView@exe_an@@QAEHH@Z
s32 FieldView::ZeroArg_8e1ad0(s32 v) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008e1b10 ?ZeroArg_8e1b10@FieldView@exe_an@@QAEHH@Z
s32 FieldView::ZeroArg_8e1b10(s32 v) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008e1b30 ?ZeroArg_8e1b30@FieldView@exe_an@@QAEHH@Z
s32 FieldView::ZeroArg_8e1b30(s32 v) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008e39e0 ?ZeroArg_8e39e0@FieldView@exe_an@@QAEHH@Z
s32 FieldView::ZeroArg_8e39e0(s32 v) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008e0cc0 ?SetV_8e0cc0@VtblStore@exe_an@@QAEXXZ
// RELOC: 0x2 DIR32 _g_AN_Vtbl_c164fc
void VtblStore::SetV_8e0cc0() {
    m_vtable = (u32)&g_AN_Vtbl_c164fc;
}

// FUNCTION: SpinTires.exe 0x008e0cf0 ?SetV_8e0cf0@VtblStore@exe_an@@QAEXXZ
// RELOC: 0x2 DIR32 _g_AN_Vtbl_c164fc
void VtblStore::SetV_8e0cf0() {
    m_vtable = (u32)&g_AN_Vtbl_c164fc;
}

// FUNCTION: SpinTires.exe 0x008e18c0 ?SetV_8e18c0@VtblStore@exe_an@@QAEXXZ
// RELOC: 0x2 DIR32 _g_AN_Vtbl_c164fc
void VtblStore::SetV_8e18c0() {
    m_vtable = (u32)&g_AN_Vtbl_c164fc;
}

// FUNCTION: SpinTires.exe 0x008e1c10 ?SetV_8e1c10@VtblStore@exe_an@@QAEXXZ
// RELOC: 0x2 DIR32 _g_AN_Vtbl_c164fc
void VtblStore::SetV_8e1c10() {
    m_vtable = (u32)&g_AN_Vtbl_c164fc;
}

// FUNCTION: SpinTires.exe 0x008e23f0 ?SetV_8e23f0@VtblStore@exe_an@@QAEXXZ
// RELOC: 0x2 DIR32 _g_AN_Vtbl_c164fc
void VtblStore::SetV_8e23f0() {
    m_vtable = (u32)&g_AN_Vtbl_c164fc;
}

// FUNCTION: SpinTires.exe 0x008fad90 ?SetV_8fad90@VtblStore@exe_an@@QAEXXZ
// RELOC: 0x2 DIR32 _g_AN_Vtbl_c164fc
void VtblStore::SetV_8fad90() {
    m_vtable = (u32)&g_AN_Vtbl_c164fc;
}

// FUNCTION: SpinTires.exe 0x008fdcd0 ?SetV_8fdcd0@VtblStore@exe_an@@QAEXXZ
// RELOC: 0x2 DIR32 _g_AN_Vtbl_c164fc
void VtblStore::SetV_8fdcd0() {
    m_vtable = (u32)&g_AN_Vtbl_c164fc;
}

// FUNCTION: SpinTires.exe 0x008fd5c0 ?Get10_8fd5c0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get10_8fd5c0() const {
    return m_10;
}

// FUNCTION: SpinTires.exe 0x008fe220 ?Get10_8fe220@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get10_8fe220() const {
    return m_10;
}

// FUNCTION: SpinTires.exe 0x008fe290 ?Get10_8fe290@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get10_8fe290() const {
    return m_10;
}

// FUNCTION: SpinTires.exe 0x008fe300 ?Get10_8fe300@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get10_8fe300() const {
    return m_10;
}

// FUNCTION: SpinTires.exe 0x008fe370 ?Get10_8fe370@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get10_8fe370() const {
    return m_10;
}

// FUNCTION: SpinTires.exe 0x008fe410 ?Get10_8fe410@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get10_8fe410() const {
    return m_10;
}

// FUNCTION: SpinTires.exe 0x008f3430 ?Get18_8f3430@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get18_8f3430() const {
    return m_18;
}

// FUNCTION: SpinTires.exe 0x008fdd00 ?Get18_8fdd00@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get18_8fdd00() const {
    return m_18;
}

// FUNCTION: SpinTires.exe 0x008fe200 ?Get18_8fe200@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get18_8fe200() const {
    return m_18;
}

// FUNCTION: SpinTires.exe 0x008fe270 ?Get18_8fe270@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get18_8fe270() const {
    return m_18;
}

// FUNCTION: SpinTires.exe 0x008fe2e0 ?Get18_8fe2e0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get18_8fe2e0() const {
    return m_18;
}

// FUNCTION: SpinTires.exe 0x008fe350 ?Get18_8fe350@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get18_8fe350() const {
    return m_18;
}

// FUNCTION: SpinTires.exe 0x008fe3c0 ?Get18_8fe3c0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get18_8fe3c0() const {
    return m_18;
}

// FUNCTION: SpinTires.exe 0x008fdcf0 ?Get1C_8fdcf0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get1C_8fdcf0() const {
    return m_1c;
}

// FUNCTION: SpinTires.exe 0x008fe1f0 ?Get1C_8fe1f0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get1C_8fe1f0() const {
    return m_1c;
}

// FUNCTION: SpinTires.exe 0x008fe260 ?Get1C_8fe260@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get1C_8fe260() const {
    return m_1c;
}

// FUNCTION: SpinTires.exe 0x008fe2d0 ?Get1C_8fe2d0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get1C_8fe2d0() const {
    return m_1c;
}

// FUNCTION: SpinTires.exe 0x008fe340 ?Get1C_8fe340@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get1C_8fe340() const {
    return m_1c;
}

// FUNCTION: SpinTires.exe 0x008fe3b0 ?Get1C_8fe3b0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get1C_8fe3b0() const {
    return m_1c;
}

// FUNCTION: SpinTires.exe 0x008e1f10 ?GetC_8e1f10@FieldView@exe_an@@QBEHXZ
s32 FieldView::GetC_8e1f10() const {
    return m_c;
}

// FUNCTION: SpinTires.exe 0x008facd0 ?GetC_8facd0@FieldView@exe_an@@QBEHXZ
s32 FieldView::GetC_8facd0() const {
    return m_c;
}

// FUNCTION: SpinTires.exe 0x008fd560 ?GetC_8fd560@FieldView@exe_an@@QBEHXZ
s32 FieldView::GetC_8fd560() const {
    return m_c;
}

// FUNCTION: SpinTires.exe 0x008fdc20 ?GetC_8fdc20@FieldView@exe_an@@QBEHXZ
s32 FieldView::GetC_8fdc20() const {
    return m_c;
}

// FUNCTION: SpinTires.exe 0x008ff0e0 ?GetC_8ff0e0@FieldView@exe_an@@QBEHXZ
s32 FieldView::GetC_8ff0e0() const {
    return m_c;
}

// FUNCTION: SpinTires.exe 0x008e3700 ?Get8_8e3700@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get8_8e3700() const {
    return m_8;
}

// FUNCTION: SpinTires.exe 0x008f3820 ?Get8_8f3820@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get8_8f3820() const {
    return m_8;
}

// FUNCTION: SpinTires.exe 0x008fa670 ?Get8_8fa670@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get8_8fa670() const {
    return m_8;
}

// FUNCTION: SpinTires.exe 0x008e0d20 ?SetV2_8e0d20@VtblStore@exe_an@@QAEXXZ
// RELOC: 0x2 DIR32 _g_AN_Vtbl_bece58
void VtblStore::SetV2_8e0d20() {
    m_vtable = (u32)&g_AN_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008e39d0 ?SetV2_8e39d0@VtblStore@exe_an@@QAEXXZ
// RELOC: 0x2 DIR32 _g_AN_Vtbl_bece58
void VtblStore::SetV2_8e39d0() {
    m_vtable = (u32)&g_AN_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008ecb50 ?SetV2_8ecb50@VtblStore@exe_an@@QAEXXZ
// RELOC: 0x2 DIR32 _g_AN_Vtbl_bece58
void VtblStore::SetV2_8ecb50() {
    m_vtable = (u32)&g_AN_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008f3180 ?SetV2_8f3180@VtblStore@exe_an@@QAEXXZ
// RELOC: 0x2 DIR32 _g_AN_Vtbl_bece58
void VtblStore::SetV2_8f3180() {
    m_vtable = (u32)&g_AN_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008fa680 ?SetV2_8fa680@VtblStore@exe_an@@QAEXXZ
// RELOC: 0x2 DIR32 _g_AN_Vtbl_bece58
void VtblStore::SetV2_8fa680() {
    m_vtable = (u32)&g_AN_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008fa8f0 ?Nop1_8fa8f0@FieldView@exe_an@@QAEXH@Z
void FieldView::Nop1_8fa8f0(s32 v) {
}

// FUNCTION: SpinTires.exe 0x008fa900 ?Nop1_8fa900@FieldView@exe_an@@QAEXH@Z
void FieldView::Nop1_8fa900(s32 v) {
}

// FUNCTION: SpinTires.exe 0x008fdc50 ?Nop1_8fdc50@FieldView@exe_an@@QAEXH@Z
void FieldView::Nop1_8fdc50(s32 v) {
}

// FUNCTION: SpinTires.exe 0x008fdc60 ?Nop1_8fdc60@FieldView@exe_an@@QAEXH@Z
void FieldView::Nop1_8fdc60(s32 v) {
}

// FUNCTION: SpinTires.exe 0x008eff30 ?SelfArg_8eff30@FieldView@exe_an@@QAEAAU12@H@Z
FieldView& FieldView::SelfArg_8eff30(s32 v) {
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f3ed0 ?SelfArg_8f3ed0@FieldView@exe_an@@QAEAAU12@H@Z
FieldView& FieldView::SelfArg_8f3ed0(s32 v) {
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f4e50 ?SelfArg_8f4e50@FieldView@exe_an@@QAEAAU12@H@Z
FieldView& FieldView::SelfArg_8f4e50(s32 v) {
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e6380 ?Self_8e6380@FieldView@exe_an@@QAEAAU12@XZ
FieldView& FieldView::Self_8e6380() {
    return *this;
}

// FUNCTION: SpinTires.exe 0x008f4d00 ?Self_8f4d00@FieldView@exe_an@@QAEAAU12@XZ
FieldView& FieldView::Self_8f4d00() {
    return *this;
}

// FUNCTION: SpinTires.exe 0x008e3bb0 ?AddrC_8e3bb0@FieldView@exe_an@@QAEPAHXZ
s32* FieldView::AddrC_8e3bb0() {
    return &m_c;
}

// FUNCTION: SpinTires.exe 0x008ef410 ?AddrC_8ef410@FieldView@exe_an@@QAEPAHXZ
s32* FieldView::AddrC_8ef410() {
    return &m_c;
}

// FUNCTION: SpinTires.exe 0x008e1d90 ?IncArg_8e1d90@FieldView@exe_an@@QAEHH@Z
s32 FieldView::IncArg_8e1d90(s32 v) {
    return v + 1;
}

// FUNCTION: SpinTires.exe 0x008fd3c0 ?IncArg_8fd3c0@FieldView@exe_an@@QAEHH@Z
s32 FieldView::IncArg_8fd3c0(s32 v) {
    return v + 1;
}

// FUNCTION: SpinTires.exe 0x008fa9f0 ?OneArg_8fa9f0@FieldView@exe_an@@QAEHH@Z
s32 FieldView::OneArg_8fa9f0(s32 v) {
    return 1;
}

// FUNCTION: SpinTires.exe 0x008fad80 ?OneArg_8fad80@FieldView@exe_an@@QAEHH@Z
s32 FieldView::OneArg_8fad80(s32 v) {
    return 1;
}

// FUNCTION: SpinTires.exe 0x008e68f0 ?F_8e68f0@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8e68f0(int a, int b) {
    m_vtable->m_fn(this, a, b * 4);
}

// FUNCTION: SpinTires.exe 0x008e6910 ?F_8e6910@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8e6910(int a, int b) {
    m_vtable->m_fn(this, a, b * 4);
}
// FUNCTION: SpinTires.exe 0x008ea4e0 ?F_8ea4e0@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8ea4e0(int a, int b) {
    m_vtable->m_fn(this, a, b * 4);
}
// FUNCTION: SpinTires.exe 0x008ea500 ?F_8ea500@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8ea500(int a, int b) {
    m_vtable->m_fn(this, a, b * 4);
}
// FUNCTION: SpinTires.exe 0x008efb60 ?F_8efb60@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8efb60(int a, int b) {
    m_vtable->m_fn(this, a, b * 4);
}
// FUNCTION: SpinTires.exe 0x008f6e70 ?F_8f6e70@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8f6e70(int a, int b) {
    m_vtable->m_fn(this, a, b * 4);
}
// FUNCTION: SpinTires.exe 0x008fcd40 ?F_8fcd40@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8fcd40(int a, int b) {
    m_vtable->m_fn(this, a, b * 4);
}
// FUNCTION: SpinTires.exe 0x008fcdf0 ?F_8fcdf0@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8fcdf0(int a, int b) {
    m_vtable->m_fn(this, a, b * 4);
}
// FUNCTION: SpinTires.exe 0x008fd000 ?F_8fd000@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8fd000(int a, int b) {
    m_vtable->m_fn(this, a, b * 4);
}
// FUNCTION: SpinTires.exe 0x008fd020 ?F_8fd020@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8fd020(int a, int b) {
    m_vtable->m_fn(this, a, b * 4);
}
// FUNCTION: SpinTires.exe 0x008e6a00 ?F_8e6a00@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8e6a00(int a, int b) {
    m_vtable->m_fn(this, a, b << 4);
}
// FUNCTION: SpinTires.exe 0x008f4c60 ?F_8f4c60@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8f4c60(int a, int b) {
    m_vtable->m_fn(this, a, b << 4);
}
// FUNCTION: SpinTires.exe 0x008fce70 ?F_8fce70@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8fce70(int a, int b) {
    m_vtable->m_fn(this, a, b << 4);
}
// FUNCTION: SpinTires.exe 0x008e68c0 ?F_8e68c0@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8e68c0(int a, int b) {
    m_vtable->m_fn(this, a, b * 12);
}
// FUNCTION: SpinTires.exe 0x008f4ce0 ?F_8f4ce0@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8f4ce0(int a, int b) {
    m_vtable->m_fn(this, a, b * 12);
}
// FUNCTION: SpinTires.exe 0x008ee600 ?F_8ee600@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8ee600(int a, int b) {
    m_vtable->m_fn(this, a, b * 24);
}
// FUNCTION: SpinTires.exe 0x008fce30 ?F_8fce30@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8fce30(int a, int b) {
    m_vtable->m_fn(this, a, b * 24);
}

// FUNCTION: SpinTires.exe 0x008e6950 ?F_8e6950@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8e6950(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}
// FUNCTION: SpinTires.exe 0x008e6990 ?F_8e6990@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8e6990(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}
// FUNCTION: SpinTires.exe 0x008e69d0 ?F_8e69d0@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8e69d0(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}
// FUNCTION: SpinTires.exe 0x008e6a30 ?F_8e6a30@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8e6a30(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}
// FUNCTION: SpinTires.exe 0x008ea460 ?F_8ea460@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8ea460(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}
// FUNCTION: SpinTires.exe 0x008ea480 ?F_8ea480@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8ea480(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}
// FUNCTION: SpinTires.exe 0x008ea4b0 ?F_8ea4b0@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8ea4b0(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}
// FUNCTION: SpinTires.exe 0x008eca10 ?F_8eca10@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8eca10(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}
// FUNCTION: SpinTires.exe 0x008ee630 ?F_8ee630@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8ee630(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}
// FUNCTION: SpinTires.exe 0x008ee670 ?F_8ee670@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8ee670(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}
// FUNCTION: SpinTires.exe 0x008efb30 ?F_8efb30@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8efb30(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}
// FUNCTION: SpinTires.exe 0x008f3140 ?F_8f3140@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8f3140(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}
// FUNCTION: SpinTires.exe 0x008f4c80 ?F_8f4c80@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8f4c80(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}
// FUNCTION: SpinTires.exe 0x008fcda0 ?F_8fcda0@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8fcda0(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}
// FUNCTION: SpinTires.exe 0x008fcfa0 ?F_8fcfa0@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8fcfa0(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}
// FUNCTION: SpinTires.exe 0x008fcfd0 ?F_8fcfd0@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8fcfd0(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}
// FUNCTION: SpinTires.exe 0x008fd630 ?F_8fd630@VtblDispatch@exe_an@@QAEXHH@Z
void VtblDispatch::F_8fd630(int a, int b) {
    m_vtable->m_fn(this, a, b * 8);
}

// FUNCTION: SpinTires.exe 0x008fc7b0 ?Get2_8fc7b0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get2_8fc7b0() const {
    return *reinterpret_cast<s32*>(m_18 + 0xc);
}
// FUNCTION: SpinTires.exe 0x008fc7c0 ?Get2_8fc7c0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get2_8fc7c0() const {
    return *reinterpret_cast<s32*>(m_18 + 0xc);
}
// FUNCTION: SpinTires.exe 0x008fc7d0 ?Get2_8fc7d0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get2_8fc7d0() const {
    return *reinterpret_cast<s32*>(m_18 + 0xc);
}
// FUNCTION: SpinTires.exe 0x008fc7e0 ?Get2_8fc7e0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get2_8fc7e0() const {
    return *reinterpret_cast<s32*>(m_18 + 0xc);
}
// FUNCTION: SpinTires.exe 0x008fc7f0 ?Get2_8fc7f0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get2_8fc7f0() const {
    return *reinterpret_cast<s32*>(m_18 + 0xc);
}
// FUNCTION: SpinTires.exe 0x008fdce0 ?Get2_8fdce0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get2_8fdce0() const {
    return *reinterpret_cast<s32*>(m_18 + 0xc);
}
// FUNCTION: SpinTires.exe 0x008fa7f0 ?Get2_8fa7f0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get2_8fa7f0() const {
    return *reinterpret_cast<s32*>(m_c + 0xc);
}
// FUNCTION: SpinTires.exe 0x008fd430 ?Get2_8fd430@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get2_8fd430() const {
    return *reinterpret_cast<s32*>(m_c + 0xc);
}
// FUNCTION: SpinTires.exe 0x008fd5d0 ?Get2_8fd5d0@FieldView@exe_an@@QBEHXZ
s32 FieldView::Get2_8fd5d0() const {
    return *reinterpret_cast<s32*>(m_c + 0xc);
}
// FUNCTION: SpinTires.exe 0x008ff570 ?Clear10_8ff570@FieldView@exe_an@@QAEXXZ
void FieldView::Clear10_8ff570() {
    m_10 = 0;
}
// FUNCTION: SpinTires.exe 0x008ffa50 ?Clear10_8ffa50@FieldView@exe_an@@QAEXXZ
void FieldView::Clear10_8ffa50() {
    m_10 = 0;
}
// FUNCTION: SpinTires.exe 0x008ffb50 ?Clear10_8ffb50@FieldView@exe_an@@QAEXXZ
void FieldView::Clear10_8ffb50() {
    m_10 = 0;
}
// FUNCTION: SpinTires.exe 0x008ffc40 ?Clear10_8ffc40@FieldView@exe_an@@QAEXXZ
void FieldView::Clear10_8ffc40() {
    m_10 = 0;
}
// FUNCTION: SpinTires.exe 0x008ffd30 ?Clear10_8ffd30@FieldView@exe_an@@QAEXXZ
void FieldView::Clear10_8ffd30() {
    m_10 = 0;
}
// FUNCTION: SpinTires.exe 0x008ffe20 ?Clear10_8ffe20@FieldView@exe_an@@QAEXXZ
void FieldView::Clear10_8ffe20() {
    m_10 = 0;
}

// FUNCTION: SpinTires.exe 0x008e78e0 ?Release_8e78e0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8e78e0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e7920 ?Release_8e7920@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8e7920() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008e7960 ?Release_8e7960@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8e7960() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008e79a0 ?Release_8e79a0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8e79a0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008e7ba0 ?Release_8e7ba0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8e7ba0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008e7c30 ?Release_8e7c30@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8e7c30() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008e7cd0 ?Release_8e7cd0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8e7cd0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008e7d60 ?Release_8e7d60@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8e7d60() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008eaca0 ?Release_8eaca0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8eaca0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008eace0 ?Release_8eace0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8eace0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008ead20 ?Release_8ead20@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8ead20() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008eaec0 ?Release_8eaec0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8eaec0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008eaf00 ?Release_8eaf00@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8eaf00() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008eaf40 ?Release_8eaf40@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8eaf40() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008ed110 ?Release_8ed110@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8ed110() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008ed2e0 ?Release_8ed2e0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8ed2e0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008eeb00 ?Release_8eeb00@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8eeb00() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008eeb40 ?Release_8eeb40@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8eeb40() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008eec10 ?Release_8eec10@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8eec10() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008eec50 ?Release_8eec50@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8eec50() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008f0c20 ?Release_8f0c20@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8f0c20() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008f12d0 ?Release_8f12d0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8f12d0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008f3390 ?Release_8f3390@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8f3390() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x008f34d0 ?Release_8f34d0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Alloc34
// RELOC: 0x2a DIR32 _g_AN_Alloc34
void ReleaseObj::Release_8f34d0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Alloc34;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e7600 ?Release_8e7600@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8e7600(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e7010 ?Release_8e7010@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8e7010(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e7050 ?Release_8e7050@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8e7050(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 16);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e7500 ?Release_8e7500@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x28 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8e7500() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e7540 ?Release_8e7540@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x27 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8e7540() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 16);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e7580 ?Release_8e7580@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8e7580(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e75c0 ?Release_8e75c0@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8e75c0(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e7640 ?Release_8e7640@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8e7640(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e7680 ?Release_8e7680@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8e7680(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e76e0 ?Release_8e76e0@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8e76e0(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e7800 ?Release_8e7800@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x28 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8e7800() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e7860 ?Release_8e7860@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x27 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8e7860() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 16);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e78a0 ?Release_8e78a0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x15 DIR32 _g_AN_Allocc9d034
// RELOC: 0x2b DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8e78a0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e79e0 ?Release_8e79e0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d02c
// RELOC: 0x28 DIR32 _g_AN_Allocc9d02c
void ReleaseObj::Release_8e79e0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d02c;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e7b00 ?Release_8e7b00@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x27 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8e7b00() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 16);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e7b60 ?Release_8e7b60@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x15 DIR32 _g_AN_Allocc9d034
// RELOC: 0x2b DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8e7b60() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e7da0 ?Release_8e7da0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d02c
// RELOC: 0x28 DIR32 _g_AN_Allocc9d02c
void ReleaseObj::Release_8e7da0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d02c;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008eaa20 ?Release_8eaa20@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8eaa20(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008eaa60 ?Release_8eaa60@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8eaa60(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008eaaa0 ?Release_8eaaa0@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8eaaa0(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008eaae0 ?Release_8eaae0@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8eaae0(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008eac60 ?Release_8eac60@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x28 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8eac60() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008ead60 ?Release_8ead60@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x28 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8ead60() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008eae80 ?Release_8eae80@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x28 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8eae80() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008eaf80 ?Release_8eaf80@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x28 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8eaf80() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008ecd80 ?Release_8ecd80@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8ecd80(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 48);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008ece00 ?Release_8ece00@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8ece00(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008ed0d0 ?Release_8ed0d0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x15 DIR32 _g_AN_Allocc9d034
// RELOC: 0x2a DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8ed0d0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 48);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008ed2a0 ?Release_8ed2a0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x15 DIR32 _g_AN_Allocc9d034
// RELOC: 0x2a DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8ed2a0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 48);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008ed3a0 ?Release_8ed3a0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x24 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8ed3a0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 1);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008ee960 ?Release_8ee960@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8ee960(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 24);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008ee9a0 ?Release_8ee9a0@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8ee9a0(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008ee9e0 ?Release_8ee9e0@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8ee9e0(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008eeab0 ?Release_8eeab0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x15 DIR32 _g_AN_Allocc9d034
// RELOC: 0x2d DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8eeab0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 24);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008eebc0 ?Release_8eebc0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x15 DIR32 _g_AN_Allocc9d034
// RELOC: 0x2d DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8eebc0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 24);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f0560 ?Release_8f0560@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8f0560(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f1260 ?Release_8f1260@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x24 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8f1260() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 1);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f1310 ?Release_8f1310@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8f1310(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f1520 ?Release_8f1520@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x28 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8f1520() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f1710 ?Release_8f1710@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x28 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8f1710() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f3300 ?Release_8f3300@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8f3300(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f5260 ?Release_8f5260@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8f5260(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 16);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f52a0 ?Release_8f52a0@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8f52a0(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f5320 ?Release_8f5320@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8f5320(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f58b0 ?Release_8f58b0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d02c
// RELOC: 0x27 DIR32 _g_AN_Allocc9d02c
void ReleaseObj::Release_8f58b0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d02c;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 16);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f58f0 ?Release_8f58f0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d02c
// RELOC: 0x2a DIR32 _g_AN_Allocc9d02c
void ReleaseObj::Release_8f58f0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d02c;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f5930 ?Release_8f5930@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x15 DIR32 _g_AN_Allocc9d034
// RELOC: 0x2b DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8f5930() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f5c50 ?Release_8f5c50@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d02c
// RELOC: 0x27 DIR32 _g_AN_Allocc9d02c
void ReleaseObj::Release_8f5c50() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d02c;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 16);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f5c90 ?Release_8f5c90@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d02c
// RELOC: 0x2a DIR32 _g_AN_Allocc9d02c
void ReleaseObj::Release_8f5c90() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d02c;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f5cd0 ?Release_8f5cd0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x15 DIR32 _g_AN_Allocc9d034
// RELOC: 0x2b DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8f5cd0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f7410 ?Release_8f7410@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8f7410(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f7630 ?Release_8f7630@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d02c
// RELOC: 0x28 DIR32 _g_AN_Allocc9d02c
void ReleaseObj::Release_8f7630() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d02c;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f7670 ?Release_8f7670@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x27 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8f7670() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 16);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f76b0 ?Release_8f76b0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x28 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8f76b0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f79c0 ?Release_8f79c0@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d02c
// RELOC: 0x28 DIR32 _g_AN_Allocc9d02c
void ReleaseObj::Release_8f79c0() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d02c;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f7a00 ?Release_8f7a00@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x27 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8f7a00() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 16);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f7a40 ?Release_8f7a40@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x28 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8f7a40() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f7a80 ?Release_8f7a80@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x28 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8f7a80() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008f8060 ?Release_8f8060@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d034
// RELOC: 0x28 DIR32 _g_AN_Allocc9d034
void ReleaseObj::Release_8f8060() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008fe680 ?Release_8fe680@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8fe680(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008fed00 ?Release_8fed00@ReleaseObj@exe_an@@QAEXXZ
// RELOC: 0x13 DIR32 _g_AN_Allocc9d02c
// RELOC: 0x28 DIR32 _g_AN_Allocc9d02c
void ReleaseObj::Release_8fed00() {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = &g_AN_Allocc9d02c;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008fed50 ?Release_8fed50@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8fed50(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 8);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008fee90 ?Release_8fee90@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8fee90(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008feed0 ?Release_8feed0@ReleaseObj@exe_an@@QAEXI@Z
void ReleaseObj::Release_8feed0(u32 arg) {
    m_4 = 0;
    if (!(m_8 & 0x80000000u)) {
        Allocator* a = (Allocator*)arg;
        a->m_vtable->m_free(a, m_ptr, (m_8 & 0x3fffffff) * 4);
    }
    m_ptr = 0;
    m_8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008e16e0 ?TlsCall_8e16e0@exe_an@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCall_8e16e0(TlsArg* p) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn(o, p, p->m_4);
}

// FUNCTION: SpinTires.exe 0x008e1750 ?TlsCall_8e1750@exe_an@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCall_8e1750(TlsArg* p) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn(o, p, p->m_4);
}
// FUNCTION: SpinTires.exe 0x008e32f0 ?TlsCall_8e32f0@exe_an@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCall_8e32f0(TlsArg* p) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn(o, p, p->m_4);
}
// FUNCTION: SpinTires.exe 0x008e38c0 ?TlsCall_8e38c0@exe_an@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCall_8e38c0(TlsArg* p) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn(o, p, p->m_4);
}
// FUNCTION: SpinTires.exe 0x008e3ad0 ?TlsCall_8e3ad0@exe_an@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCall_8e3ad0(TlsArg* p) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn(o, p, p->m_4);
}
// FUNCTION: SpinTires.exe 0x008e6ba0 ?TlsCall_8e6ba0@exe_an@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCall_8e6ba0(TlsArg* p) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn(o, p, p->m_4);
}
// FUNCTION: SpinTires.exe 0x008e6be0 ?TlsCall_8e6be0@exe_an@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCall_8e6be0(TlsArg* p) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn(o, p, p->m_4);
}
// FUNCTION: SpinTires.exe 0x008e7e60 ?TlsCall_8e7e60@exe_an@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCall_8e7e60(TlsArg* p) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn(o, p, p->m_4);
}
// FUNCTION: SpinTires.exe 0x008ecb60 ?TlsCall_8ecb60@exe_an@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCall_8ecb60(TlsArg* p) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn(o, p, p->m_4);
}
// FUNCTION: SpinTires.exe 0x008ecf00 ?TlsCall_8ecf00@exe_an@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCall_8ecf00(TlsArg* p) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn(o, p, p->m_4);
}
// FUNCTION: SpinTires.exe 0x008eed40 ?TlsCall_8eed40@exe_an@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCall_8eed40(TlsArg* p) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn(o, p, p->m_4);
}
// FUNCTION: SpinTires.exe 0x008f3240 ?TlsCall_8f3240@exe_an@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCall_8f3240(TlsArg* p) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn(o, p, p->m_4);
}
// FUNCTION: SpinTires.exe 0x008f6fc0 ?TlsCall_8f6fc0@exe_an@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCall_8f6fc0(TlsArg* p) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn(o, p, p->m_4);
}
// FUNCTION: SpinTires.exe 0x008fd0a0 ?TlsCall_8fd0a0@exe_an@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCall_8fd0a0(TlsArg* p) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn(o, p, p->m_4);
}

// FUNCTION: SpinTires.exe 0x008e1710 ?Destroy_8e1710@DtorObj@exe_an@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_AN_Vtbl_c164fc
// RELOC: 0x11 DIR32 _g_AN_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DtorObj* DtorObj::Destroy_8e1710(u32 flags) {
    m_vtable = (u32)&g_AN_Vtbl_c164fc;
    if (flags & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, this, m_4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x008e18e0 ?Destroy_8e18e0@DtorObj@exe_an@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_AN_Vtbl_c164fc
// RELOC: 0x11 DIR32 _g_AN_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DtorObj* DtorObj::Destroy_8e18e0(u32 flags) {
    m_vtable = (u32)&g_AN_Vtbl_c164fc;
    if (flags & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, this, m_4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x008e1920 ?Destroy_8e1920@DtorObj@exe_an@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_AN_Vtbl_c164fc
// RELOC: 0x11 DIR32 _g_AN_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DtorObj* DtorObj::Destroy_8e1920(u32 flags) {
    m_vtable = (u32)&g_AN_Vtbl_c164fc;
    if (flags & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, this, m_4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x008e25c0 ?Destroy_8e25c0@DtorObj@exe_an@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_AN_Vtbl_c164fc
// RELOC: 0x11 DIR32 _g_AN_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DtorObj* DtorObj::Destroy_8e25c0(u32 flags) {
    m_vtable = (u32)&g_AN_Vtbl_c164fc;
    if (flags & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, this, m_4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x008e2600 ?Destroy_8e2600@DtorObj@exe_an@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_AN_Vtbl_c164fc
// RELOC: 0x11 DIR32 _g_AN_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DtorObj* DtorObj::Destroy_8e2600(u32 flags) {
    m_vtable = (u32)&g_AN_Vtbl_c164fc;
    if (flags & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, this, m_4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x008e27c0 ?Destroy_8e27c0@DtorObj@exe_an@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_AN_Vtbl_c164fc
// RELOC: 0x11 DIR32 _g_AN_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DtorObj* DtorObj::Destroy_8e27c0(u32 flags) {
    m_vtable = (u32)&g_AN_Vtbl_c164fc;
    if (flags & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, this, m_4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x008fdad0 ?Destroy_8fdad0@DtorObj@exe_an@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_AN_Vtbl_c164fc
// RELOC: 0x11 DIR32 _g_AN_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DtorObj* DtorObj::Destroy_8fdad0(u32 flags) {
    m_vtable = (u32)&g_AN_Vtbl_c164fc;
    if (flags & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, this, m_4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x008fdde0 ?Destroy_8fdde0@DtorObj@exe_an@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_AN_Vtbl_c164fc
// RELOC: 0x11 DIR32 _g_AN_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DtorObj* DtorObj::Destroy_8fdde0(u32 flags) {
    m_vtable = (u32)&g_AN_Vtbl_c164fc;
    if (flags & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, this, m_4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x008e2800 ?Destroy_8e2800@DtorObj@exe_an@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_AN_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AN_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DtorObj* DtorObj::Destroy_8e2800(u32 flags) {
    m_vtable = (u32)&g_AN_Vtbl_bece58;
    if (flags & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, this, m_4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x008e38f0 ?Destroy_8e38f0@DtorObj@exe_an@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_AN_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AN_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DtorObj* DtorObj::Destroy_8e38f0(u32 flags) {
    m_vtable = (u32)&g_AN_Vtbl_bece58;
    if (flags & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, this, m_4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x008e3b00 ?Destroy_8e3b00@DtorObj@exe_an@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_AN_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AN_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DtorObj* DtorObj::Destroy_8e3b00(u32 flags) {
    m_vtable = (u32)&g_AN_Vtbl_bece58;
    if (flags & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, this, m_4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x008e6c10 ?Destroy_8e6c10@DtorObj@exe_an@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_AN_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AN_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DtorObj* DtorObj::Destroy_8e6c10(u32 flags) {
    m_vtable = (u32)&g_AN_Vtbl_bece58;
    if (flags & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, this, m_4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x008ecf30 ?Destroy_8ecf30@DtorObj@exe_an@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_AN_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AN_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DtorObj* DtorObj::Destroy_8ecf30(u32 flags) {
    m_vtable = (u32)&g_AN_Vtbl_bece58;
    if (flags & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, this, m_4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x008f3270 ?Destroy_8f3270@DtorObj@exe_an@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_AN_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AN_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DtorObj* DtorObj::Destroy_8f3270(u32 flags) {
    m_vtable = (u32)&g_AN_Vtbl_bece58;
    if (flags & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, this, m_4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x008f6ff0 ?Destroy_8f6ff0@DtorObj@exe_an@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_AN_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AN_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DtorObj* DtorObj::Destroy_8f6ff0(u32 flags) {
    m_vtable = (u32)&g_AN_Vtbl_bece58;
    if (flags & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, this, m_4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x008fd0d0 ?Destroy_8fd0d0@DtorObj@exe_an@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_AN_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AN_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DtorObj* DtorObj::Destroy_8fd0d0(u32 flags) {
    m_vtable = (u32)&g_AN_Vtbl_bece58;
    if (flags & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, this, m_4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x008eff00 ?TlsCallC_8eff00@exe_an@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AN_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void TlsCallC_8eff00(void* p) {
    if (p) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, p, 0xc);
    }
}

// FUNCTION: SpinTires.exe 0x008e16b0 ?TlsCallRet_8e16b0@exe_an@@YAXI@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCallRet_8e16b0(u32 v) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    TlsArg* r = o->m_vtable->m_fn4(o, v);
    r->m_4 = (u16)v;
}

// FUNCTION: SpinTires.exe 0x008e6b70 ?TlsCallRet_8e6b70@exe_an@@YAXI@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCallRet_8e6b70(u32 v) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    TlsArg* r = o->m_vtable->m_fn4(o, v);
    r->m_4 = (u16)v;
}
// FUNCTION: SpinTires.exe 0x008f3210 ?TlsCallRet_8f3210@exe_an@@YAXI@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCallRet_8f3210(u32 v) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    TlsArg* r = o->m_vtable->m_fn4(o, v);
    r->m_4 = (u16)v;
}
// FUNCTION: SpinTires.exe 0x008f4d10 ?TlsCallRet_8f4d10@exe_an@@YAXI@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCallRet_8f4d10(u32 v) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    TlsArg* r = o->m_vtable->m_fn4(o, v);
    r->m_4 = (u16)v;
}
// FUNCTION: SpinTires.exe 0x008f4d40 ?TlsCallRet_8f4d40@exe_an@@YAXI@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCallRet_8f4d40(u32 v) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    TlsArg* r = o->m_vtable->m_fn4(o, v);
    r->m_4 = (u16)v;
}
// FUNCTION: SpinTires.exe 0x008fd070 ?TlsCallRet_8fd070@exe_an@@YAXI@Z
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void TlsCallRet_8fd070(u32 v) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    TlsArg* r = o->m_vtable->m_fn4(o, v);
    r->m_4 = (u16)v;
}

// FUNCTION: SpinTires.exe 0x008e3610 ?TlsCallC_8e3610@exe_an@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AN_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void TlsCallC_8e3610(void* p) {
    if (p) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, p, 0x10);
    }
}
// FUNCTION: SpinTires.exe 0x008e6c70 ?TlsCallC_8e6c70@exe_an@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AN_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void TlsCallC_8e6c70(void* p) {
    if (p) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, p, 0x2c);
    }
}
// FUNCTION: SpinTires.exe 0x008ea590 ?TlsCallC_8ea590@exe_an@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AN_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void TlsCallC_8ea590(void* p) {
    if (p) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, p, 0x1c);
    }
}
// FUNCTION: SpinTires.exe 0x008ecb90 ?TlsCallC_8ecb90@exe_an@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AN_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void TlsCallC_8ecb90(void* p) {
    if (p) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, p, 0x34);
    }
}
// FUNCTION: SpinTires.exe 0x008efbd0 ?TlsCallC_8efbd0@exe_an@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AN_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void TlsCallC_8efbd0(void* p) {
    if (p) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, p, 0x4);
    }
}
// FUNCTION: SpinTires.exe 0x008eff90 ?TlsCallC_8eff90@exe_an@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AN_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void TlsCallC_8eff90(void* p) {
    if (p) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, p, 0xc);
    }
}
// FUNCTION: SpinTires.exe 0x008f4e20 ?TlsCallC_8f4e20@exe_an@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AN_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void TlsCallC_8f4e20(void* p) {
    if (p) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, p, 0xc);
    }
}
// FUNCTION: SpinTires.exe 0x008f4ec0 ?TlsCallC_8f4ec0@exe_an@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AN_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void TlsCallC_8f4ec0(void* p) {
    if (p) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, p, 0xc);
    }
}
// FUNCTION: SpinTires.exe 0x008f6eb0 ?TlsCallC_8f6eb0@exe_an@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AN_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void TlsCallC_8f6eb0(void* p) {
    if (p) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, p, 0x18);
    }
}
// FUNCTION: SpinTires.exe 0x008fd180 ?TlsCallC_8fd180@exe_an@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AN_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void TlsCallC_8fd180(void* p) {
    if (p) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, p, 0x7c);
    }
}
// FUNCTION: SpinTires.exe 0x008fd1d0 ?TlsCallC_8fd1d0@exe_an@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AN_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void TlsCallC_8fd1d0(void* p) {
    if (p) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, p, 0x10);
    }
}
// FUNCTION: SpinTires.exe 0x008fe440 ?TlsCallC_8fe440@exe_an@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_AN_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void TlsCallC_8fe440(void* p) {
    if (p) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        o->m_vtable->m_fn(o, p, 0xc);
    }
}

// FUNCTION: SpinTires.exe 0x008e65e0 ?Swap_8e65e0@Tri@exe_an@@QAEXPAU12@@Z
void Tri::Swap_8e65e0(Tri* other) {
    s32 t0 = m_0;
    m_0 = other->m_0;
    other->m_0 = t0;
    s32 t1 = m_4;
    m_4 = other->m_4;
    other->m_4 = t1;
    s32 t2 = m_8;
    m_8 = other->m_8;
    other->m_8 = t2;
}

// FUNCTION: SpinTires.exe 0x008ec700 ?Swap_8ec700@Tri@exe_an@@QAEXPAU12@@Z
void Tri::Swap_8ec700(Tri* other) {
    s32 t0 = m_0;
    m_0 = other->m_0;
    other->m_0 = t0;
    s32 t1 = m_4;
    m_4 = other->m_4;
    other->m_4 = t1;
    s32 t2 = m_8;
    m_8 = other->m_8;
    other->m_8 = t2;
}
// FUNCTION: SpinTires.exe 0x008ec750 ?Swap_8ec750@Tri@exe_an@@QAEXPAU12@@Z
void Tri::Swap_8ec750(Tri* other) {
    s32 t0 = m_0;
    m_0 = other->m_0;
    other->m_0 = t0;
    s32 t1 = m_4;
    m_4 = other->m_4;
    other->m_4 = t1;
    s32 t2 = m_8;
    m_8 = other->m_8;
    other->m_8 = t2;
}
// FUNCTION: SpinTires.exe 0x008ec7a0 ?Swap_8ec7a0@Tri@exe_an@@QAEXPAU12@@Z
void Tri::Swap_8ec7a0(Tri* other) {
    s32 t0 = m_0;
    m_0 = other->m_0;
    other->m_0 = t0;
    s32 t1 = m_4;
    m_4 = other->m_4;
    other->m_4 = t1;
    s32 t2 = m_8;
    m_8 = other->m_8;
    other->m_8 = t2;
}
// FUNCTION: SpinTires.exe 0x008f30e0 ?Swap_8f30e0@Tri@exe_an@@QAEXPAU12@@Z
void Tri::Swap_8f30e0(Tri* other) {
    s32 t0 = m_0;
    m_0 = other->m_0;
    other->m_0 = t0;
    s32 t1 = m_4;
    m_4 = other->m_4;
    other->m_4 = t1;
    s32 t2 = m_8;
    m_8 = other->m_8;
    other->m_8 = t2;
}



// ---------------------------------------------------------------------------
// Small leaf accessors over a shared catch-all layout.
// ---------------------------------------------------------------------------

extern "C" u32 g_AN_Data_c175d0;
extern "C" u32 g_AN_Data_bf0db8;

struct LeafHead {
    u16 m_0;
    u16 m_2;
    u16 m_4;
    s16 m_6;
    u16 Get0_8e1e10();
    u8* GetOff_8e1e20();
    s32 GetS6_8fa590();
};
DECOMP_OFFSET_ASSERT(LeafHead, m_0, 0x00);
DECOMP_OFFSET_ASSERT(LeafHead, m_2, 0x02);
DECOMP_OFFSET_ASSERT(LeafHead, m_6, 0x06);

struct LeafInner {
    u8 m_pad[0xc];
    s32 m_c;
};
DECOMP_OFFSET_ASSERT(LeafInner, m_c, 0x0c);

struct LeafInner2 {
    u8 m_pad[0x2c];
    s32 m_2c;
};
DECOMP_OFFSET_ASSERT(LeafInner2, m_2c, 0x2c);

struct LeafSpan {
    u8 m_pad0c[0xc];
    s32 m_c;
    s32 m_10;
    s32 m_14;
    s32 m_18;
    s32 m_1c;
    s32 m_20;
    s32 m_24;
    s32 m_28;
    s32 m_2c;
    s32 m_30;
    u8 m_pad34[0x74 - 0x34];
    s32 m_74;
    s32 Get14_8fdc30();
    s32 Get28_8e1f00();
    s32* Addr30_8e32e0();
    s32 Get74_8e83e0();
    s32 Get30_8fadd0();
    s32 SizeA_8f22e0();
    s32 SizeB_8f22f0();
    s32 SizeC_8f2300();
    s32 SizeD_8f2310();
    s32 SizeE_8f2320();
    s32 GetPtr_8fada0();
    s32 GetPtr2_8fd540();
    s32* Addr28_8ef400();
    s32* Addr10_8e3b60();
};
DECOMP_OFFSET_ASSERT(LeafSpan, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(LeafSpan, m_10, 0x10);
DECOMP_OFFSET_ASSERT(LeafSpan, m_14, 0x14);
DECOMP_OFFSET_ASSERT(LeafSpan, m_18, 0x18);
DECOMP_OFFSET_ASSERT(LeafSpan, m_1c, 0x1c);
DECOMP_OFFSET_ASSERT(LeafSpan, m_20, 0x20);
DECOMP_OFFSET_ASSERT(LeafSpan, m_24, 0x24);
DECOMP_OFFSET_ASSERT(LeafSpan, m_28, 0x28);
DECOMP_OFFSET_ASSERT(LeafSpan, m_2c, 0x2c);
DECOMP_OFFSET_ASSERT(LeafSpan, m_30, 0x30);
DECOMP_OFFSET_ASSERT(LeafSpan, m_74, 0x74);

struct MiscLeaf {
    s32 ZeroRet12_8e0d80(s32 a, s32 b, s32 c);
    float Float0_8e1a80(s32 a);
    __int64 Int64Zero_8e1af0(s32 a);
    void Empty4_8e1b00(s32 a, s32 b, s32 c);
    s32 Arg2_8e3ba0(s32 a, s32 b);
};

// FUNCTION: SpinTires.exe 0x008e1e10 ?Get0_8e1e10@LeafHead@exe_an@@QAEGXZ
u16 LeafHead::Get0_8e1e10() { return m_0; }
// FUNCTION: SpinTires.exe 0x008e1e20 ?GetOff_8e1e20@LeafHead@exe_an@@QAEPAEXZ
u8* LeafHead::GetOff_8e1e20() { return (u8*)this + m_2; }
// FUNCTION: SpinTires.exe 0x008fa590 ?GetS6_8fa590@LeafHead@exe_an@@QAEHXZ
s32 LeafHead::GetS6_8fa590() { return m_6; }

// FUNCTION: SpinTires.exe 0x008fdc30 ?Get14_8fdc30@LeafSpan@exe_an@@QAEHXZ
s32 LeafSpan::Get14_8fdc30() { return m_14; }
// FUNCTION: SpinTires.exe 0x008e1f00 ?Get28_8e1f00@LeafSpan@exe_an@@QAEHXZ
s32 LeafSpan::Get28_8e1f00() { return m_28; }
// FUNCTION: SpinTires.exe 0x008e32e0 ?Addr30_8e32e0@LeafSpan@exe_an@@QAEPAHXZ
s32* LeafSpan::Addr30_8e32e0() { return &m_30; }
// FUNCTION: SpinTires.exe 0x008e83e0 ?Get74_8e83e0@LeafSpan@exe_an@@QAEHXZ
s32 LeafSpan::Get74_8e83e0() { return m_74; }
// FUNCTION: SpinTires.exe 0x008fadd0 ?Get30_8fadd0@LeafSpan@exe_an@@QAEHXZ
s32 LeafSpan::Get30_8fadd0() { return m_30; }
// FUNCTION: SpinTires.exe 0x008f22e0 ?SizeA_8f22e0@LeafSpan@exe_an@@QAEHXZ
s32 LeafSpan::SizeA_8f22e0() { return m_1c - m_18; }
// FUNCTION: SpinTires.exe 0x008f22f0 ?SizeB_8f22f0@LeafSpan@exe_an@@QAEHXZ
s32 LeafSpan::SizeB_8f22f0() { return m_20 - m_1c; }
// FUNCTION: SpinTires.exe 0x008f2300 ?SizeC_8f2300@LeafSpan@exe_an@@QAEHXZ
s32 LeafSpan::SizeC_8f2300() { return m_24 - m_20; }
// FUNCTION: SpinTires.exe 0x008f2310 ?SizeD_8f2310@LeafSpan@exe_an@@QAEHXZ
s32 LeafSpan::SizeD_8f2310() { return m_28 - m_24; }
// FUNCTION: SpinTires.exe 0x008f2320 ?SizeE_8f2320@LeafSpan@exe_an@@QAEHXZ
s32 LeafSpan::SizeE_8f2320() { return m_2c - m_28; }
// FUNCTION: SpinTires.exe 0x008fada0 ?GetPtr_8fada0@LeafSpan@exe_an@@QAEHXZ
s32 LeafSpan::GetPtr_8fada0() { return ((LeafInner*)m_24)->m_c; }
// FUNCTION: SpinTires.exe 0x008fd540 ?GetPtr2_8fd540@LeafSpan@exe_an@@QAEHXZ
s32 LeafSpan::GetPtr2_8fd540() { return ((LeafInner2*)m_c)->m_2c; }
// FUNCTION: SpinTires.exe 0x008ef400 ?Addr28_8ef400@LeafSpan@exe_an@@QAEPAHXZ
s32* LeafSpan::Addr28_8ef400() { return &m_28; }
// FUNCTION: SpinTires.exe 0x008e3b60 ?Addr10_8e3b60@LeafSpan@exe_an@@QAEPAHXZ
s32* LeafSpan::Addr10_8e3b60() { return &m_10; }

// FUNCTION: SpinTires.exe 0x008e0d80 ?ZeroRet12_8e0d80@MiscLeaf@exe_an@@QAEHHHH@Z
s32 MiscLeaf::ZeroRet12_8e0d80(s32 a, s32 b, s32 c) { return 0; }
// FUNCTION: SpinTires.exe 0x008e1a80 ?Float0_8e1a80@MiscLeaf@exe_an@@QAEMH@Z
float MiscLeaf::Float0_8e1a80(s32 a) { return 0.0f; }
// FUNCTION: SpinTires.exe 0x008e1af0 ?Int64Zero_8e1af0@MiscLeaf@exe_an@@QAE_JH@Z
__int64 MiscLeaf::Int64Zero_8e1af0(s32 a) { return 0; }
// FUNCTION: SpinTires.exe 0x008e1b00 ?Empty4_8e1b00@MiscLeaf@exe_an@@QAEXHHH@Z
void MiscLeaf::Empty4_8e1b00(s32 a, s32 b, s32 c) {}
// FUNCTION: SpinTires.exe 0x008e3ba0 ?Arg2_8e3ba0@MiscLeaf@exe_an@@QAEHHH@Z
s32 MiscLeaf::Arg2_8e3ba0(s32 a, s32 b) { return b; }
// FUNCTION: SpinTires.exe 0x008f3420 ?Const1_8f3420@exe_an@@YAHXZ
// RELOC: 0x1 DIR32 _g_AN_Data_c175d0
s32 Const1_8f3420() { return (s32)&g_AN_Data_c175d0; }
// FUNCTION: SpinTires.exe 0x008f3680 ?Const2_8f3680@exe_an@@YAHXZ
// RELOC: 0x1 DIR32 _g_AN_Data_bf0db8
s32 Const2_8f3680() { return (s32)&g_AN_Data_bf0db8; }

// ---------------------------------------------------------------------------
// Sentinel scans over a packed array: count leading -1 keys.
// ---------------------------------------------------------------------------

struct Sentinel8 {
    s32 m_key;
    s32 m_1;
};
struct Sentinel12 {
    s32 m_key;
    s32 m_1;
    s32 m_2;
};
struct Sentinel16 {
    s32 m_key;
    s32 m_a[3];
};
struct Sentinel24 {
    s32 m_key;
    s32 m_a[5];
};

struct SentinelView {
    u8* m_0;
    s32 m_4;
    s32 m_8;
    s32 Count8_8e73c0();
    s32 Count12_8ef540();
    s32 Count16_8f4040();
    s32 Count24_8f4630();
    s32 Count8_8ff9b0();
    s32 Count8_8fff60();
};
DECOMP_OFFSET_ASSERT(SentinelView, m_0, 0x00);
DECOMP_OFFSET_ASSERT(SentinelView, m_8, 0x08);

// FUNCTION: SpinTires.exe 0x008e73c0 ?Count8_8e73c0@SentinelView@exe_an@@QAEHXZ size=30
s32 SentinelView::Count8_8e73c0() {
    s32 n = m_8;
    s32 i = 0;
    if (n >= 0) {
        Sentinel8* p = (Sentinel8*)m_0;
        do {
            if (p->m_key != -1)
                break;
            i++;
            p++;
        } while (i <= n);
    }
    return i;
}
// FUNCTION: SpinTires.exe 0x008ef540 ?Count12_8ef540@SentinelView@exe_an@@QAEHXZ size=30
s32 SentinelView::Count12_8ef540() {
    s32 n = m_8;
    s32 i = 0;
    if (n >= 0) {
        Sentinel12* p = (Sentinel12*)m_0;
        do {
            if (p->m_key != -1)
                break;
            i++;
            p++;
        } while (i <= n);
    }
    return i;
}
// FUNCTION: SpinTires.exe 0x008f4040 ?Count16_8f4040@SentinelView@exe_an@@QAEHXZ size=30
s32 SentinelView::Count16_8f4040() {
    s32 n = m_8;
    s32 i = 0;
    if (n >= 0) {
        Sentinel16* p = (Sentinel16*)m_0;
        do {
            if (p->m_key != -1)
                break;
            i++;
            p++;
        } while (i <= n);
    }
    return i;
}
// FUNCTION: SpinTires.exe 0x008f4630 ?Count24_8f4630@SentinelView@exe_an@@QAEHXZ size=30
s32 SentinelView::Count24_8f4630() {
    s32 n = m_8;
    s32 i = 0;
    if (n >= 0) {
        Sentinel24* p = (Sentinel24*)m_0;
        do {
            if (p->m_key != -1)
                break;
            i++;
            p++;
        } while (i <= n);
    }
    return i;
}
// FUNCTION: SpinTires.exe 0x008ff9b0 ?Count8_8ff9b0@SentinelView@exe_an@@QAEHXZ size=30
s32 SentinelView::Count8_8ff9b0() {
    s32 n = m_8;
    s32 i = 0;
    if (n >= 0) {
        Sentinel8* p = (Sentinel8*)m_0;
        do {
            if (p->m_key != -1)
                break;
            i++;
            p++;
        } while (i <= n);
    }
    return i;
}
// FUNCTION: SpinTires.exe 0x008fff60 ?Count8_8fff60@SentinelView@exe_an@@QAEHXZ size=30
s32 SentinelView::Count8_8fff60() {
    s32 n = m_8;
    s32 i = 0;
    if (n >= 0) {
        Sentinel8* p = (Sentinel8*)m_0;
        do {
            if (p->m_key != -1)
                break;
            i++;
            p++;
        } while (i <= n);
    }
    return i;
}

// ---------------------------------------------------------------------------
// Masked-size setters: grow via FUN_005973d0, then record the element count.
// ---------------------------------------------------------------------------

extern "C" s32 FUN_005973d0(s32 x, void* self, s32 n, s32 sz);

struct GrowSetView {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    void Set4_8e7330(s32 idx);
    void Set16_8ecfb0(s32 idx);
    void Set8_8ed260(s32 idx);
    void Set12_8f7900(s32 idx);
    void Set4_8f7940(s32 idx);
    void Set4_8f7980(s32 idx);
};
DECOMP_OFFSET_ASSERT(GrowSetView, m_4, 0x04);
DECOMP_OFFSET_ASSERT(GrowSetView, m_8, 0x08);

// FUNCTION: SpinTires.exe 0x008e7330 ?Set4_8e7330@GrowSetView@exe_an@@QAEXH@Z
void GrowSetView::Set4_8e7330(s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        FUN_005973d0((s32)&g_AN_Allocc9d034, this, n, 4);
    }
    m_4 = idx;
}
// FUNCTION: SpinTires.exe 0x008ecfb0 ?Set16_8ecfb0@GrowSetView@exe_an@@QAEXH@Z
void GrowSetView::Set16_8ecfb0(s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        FUN_005973d0((s32)&g_AN_Allocc9d034, this, n, 16);
    }
    m_4 = idx;
}
// FUNCTION: SpinTires.exe 0x008ed260 ?Set8_8ed260@GrowSetView@exe_an@@QAEXH@Z
void GrowSetView::Set8_8ed260(s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        FUN_005973d0((s32)&g_AN_Allocc9d034, this, n, 8);
    }
    m_4 = idx;
}
// FUNCTION: SpinTires.exe 0x008f7900 ?Set12_8f7900@GrowSetView@exe_an@@QAEXH@Z
void GrowSetView::Set12_8f7900(s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        FUN_005973d0((s32)&g_AN_Allocc9d034, this, n, 12);
    }
    m_4 = idx;
}
// FUNCTION: SpinTires.exe 0x008f7940 ?Set4_8f7940@GrowSetView@exe_an@@QAEXH@Z
void GrowSetView::Set4_8f7940(s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        FUN_005973d0((s32)&g_AN_Allocc9d02c, this, n, 4);
    }
    m_4 = idx;
}
// FUNCTION: SpinTires.exe 0x008f7980 ?Set4_8f7980@GrowSetView@exe_an@@QAEXH@Z
void GrowSetView::Set4_8f7980(s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        FUN_005973d0((s32)&g_AN_Allocc9d02c, this, n, 4);
    }
    m_4 = idx;
}

// ---------------------------------------------------------------------------
// 4-byte element push_back: grow via FUN_00597460 when the count hits capacity.
// ---------------------------------------------------------------------------

extern "C" void FUN_00597460(void* alloc, void* self, s32 sz);

struct PushView {
    s32* m_0;
    s32 m_4;
    s32 m_8;
    s32* Push4_8e32a0(s32* item);
    s32* Push4_8e72f0(s32* item);
    s32* Push4_8ea8a0(s32* item);
    s32* Push4_8ea8e0(s32* item);
    s32* Push4_8f7570(s32* item);
    s32* Push4_8ffec0(s32* item);
    s32* Push4_8fff00(s32* item);
};
DECOMP_OFFSET_ASSERT(PushView, m_0, 0x00);
DECOMP_OFFSET_ASSERT(PushView, m_4, 0x04);
DECOMP_OFFSET_ASSERT(PushView, m_8, 0x08);

// FUNCTION: SpinTires.exe 0x008e32a0 ?Push4_8e32a0@PushView@exe_an@@QAEPAHPAH@Z
s32* PushView::Push4_8e32a0(s32* item) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(&g_AN_Allocc9d02c, this, 4);
    s32* dst = &m_0[m_4];
    *dst = *item;
    m_4++;
    return dst;
}
// FUNCTION: SpinTires.exe 0x008e72f0 ?Push4_8e72f0@PushView@exe_an@@QAEPAHPAH@Z
s32* PushView::Push4_8e72f0(s32* item) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(&g_AN_Allocc9d034, this, 4);
    s32* dst = &m_0[m_4];
    *dst = *item;
    m_4++;
    return dst;
}
// FUNCTION: SpinTires.exe 0x008ea8a0 ?Push4_8ea8a0@PushView@exe_an@@QAEPAHPAH@Z
s32* PushView::Push4_8ea8a0(s32* item) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(&g_AN_Allocc9d034, this, 4);
    s32* dst = &m_0[m_4];
    *dst = *item;
    m_4++;
    return dst;
}
// FUNCTION: SpinTires.exe 0x008ea8e0 ?Push4_8ea8e0@PushView@exe_an@@QAEPAHPAH@Z
s32* PushView::Push4_8ea8e0(s32* item) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(&g_AN_Allocc9d034, this, 4);
    s32* dst = &m_0[m_4];
    *dst = *item;
    m_4++;
    return dst;
}
// FUNCTION: SpinTires.exe 0x008f7570 ?Push4_8f7570@PushView@exe_an@@QAEPAHPAH@Z
s32* PushView::Push4_8f7570(s32* item) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(&g_AN_Allocc9d034, this, 4);
    s32* dst = &m_0[m_4];
    *dst = *item;
    m_4++;
    return dst;
}
// FUNCTION: SpinTires.exe 0x008ffec0 ?Push4_8ffec0@PushView@exe_an@@QAEPAHPAH@Z
s32* PushView::Push4_8ffec0(s32* item) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(&g_AN_Allocc9d034, this, 4);
    s32* dst = &m_0[m_4];
    *dst = *item;
    m_4++;
    return dst;
}
// FUNCTION: SpinTires.exe 0x008fff00 ?Push4_8fff00@PushView@exe_an@@QAEPAHPAH@Z
s32* PushView::Push4_8fff00(s32* item) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(&g_AN_Allocc9d034, this, 4);
    s32* dst = &m_0[m_4];
    *dst = *item;
    m_4++;
    return dst;
}

// ---------------------------------------------------------------------------
// 8-byte slot allocators: grow via FUN_00597460, return the next slot.
// ---------------------------------------------------------------------------

struct Slot8 {
    s32 m_0;
    s32 m_4;
};

struct SlotView {
    Slot8* m_0;
    s32 m_4;
    s32 m_8;
    Slot8* Add_8e7130(void* alloc);
    Slot8* Add_8e7170(void* alloc);
    Slot8* Add_8e71b0(void* alloc);
    Slot8* Add_8ecd50(void* alloc);
    Slot8* Add_8ee830(void* alloc);
    Slot8* Add_8fef10(void* alloc);
    Slot8* Add_8fef50(void* alloc);
    Slot8* AddDefault_8e7720();
    Slot8* AddDefault_8e7750();
    Slot8* AddDefault_8e7780();
    Slot8* AddDefault_8ecff0();
    Slot8* AddDefault_8eea20();
};
DECOMP_OFFSET_ASSERT(SlotView, m_0, 0x00);
DECOMP_OFFSET_ASSERT(SlotView, m_4, 0x04);
DECOMP_OFFSET_ASSERT(SlotView, m_8, 0x08);

// FUNCTION: SpinTires.exe 0x008e7130 ?Add_8e7130@SlotView@exe_an@@QAEPAUSlot8@2@PAX@Z
Slot8* SlotView::Add_8e7130(void* alloc) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(alloc, this, 8);
    return &m_0[m_4++];
}
// FUNCTION: SpinTires.exe 0x008e7170 ?Add_8e7170@SlotView@exe_an@@QAEPAUSlot8@2@PAX@Z
Slot8* SlotView::Add_8e7170(void* alloc) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(alloc, this, 8);
    return &m_0[m_4++];
}
// FUNCTION: SpinTires.exe 0x008e71b0 ?Add_8e71b0@SlotView@exe_an@@QAEPAUSlot8@2@PAX@Z
Slot8* SlotView::Add_8e71b0(void* alloc) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(alloc, this, 8);
    return &m_0[m_4++];
}
// FUNCTION: SpinTires.exe 0x008ecd50 ?Add_8ecd50@SlotView@exe_an@@QAEPAUSlot8@2@PAX@Z
Slot8* SlotView::Add_8ecd50(void* alloc) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(alloc, this, 8);
    return &m_0[m_4++];
}
// FUNCTION: SpinTires.exe 0x008ee830 ?Add_8ee830@SlotView@exe_an@@QAEPAUSlot8@2@PAX@Z
Slot8* SlotView::Add_8ee830(void* alloc) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(alloc, this, 8);
    return &m_0[m_4++];
}
// FUNCTION: SpinTires.exe 0x008fef10 ?Add_8fef10@SlotView@exe_an@@QAEPAUSlot8@2@PAX@Z
Slot8* SlotView::Add_8fef10(void* alloc) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(alloc, this, 8);
    return &m_0[m_4++];
}
// FUNCTION: SpinTires.exe 0x008fef50 ?Add_8fef50@SlotView@exe_an@@QAEPAUSlot8@2@PAX@Z
Slot8* SlotView::Add_8fef50(void* alloc) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(alloc, this, 8);
    return &m_0[m_4++];
}

// FUNCTION: SpinTires.exe 0x008e7720 ?AddDefault_8e7720@SlotView@exe_an@@QAEPAUSlot8@2@XZ
Slot8* SlotView::AddDefault_8e7720() {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(&g_AN_Allocc9d034, this, 8);
    return &m_0[m_4++];
}
// FUNCTION: SpinTires.exe 0x008e7750 ?AddDefault_8e7750@SlotView@exe_an@@QAEPAUSlot8@2@XZ
Slot8* SlotView::AddDefault_8e7750() {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(&g_AN_Allocc9d034, this, 8);
    return &m_0[m_4++];
}
// FUNCTION: SpinTires.exe 0x008e7780 ?AddDefault_8e7780@SlotView@exe_an@@QAEPAUSlot8@2@XZ
Slot8* SlotView::AddDefault_8e7780() {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(&g_AN_Allocc9d034, this, 8);
    return &m_0[m_4++];
}
// FUNCTION: SpinTires.exe 0x008ecff0 ?AddDefault_8ecff0@SlotView@exe_an@@QAEPAUSlot8@2@XZ
Slot8* SlotView::AddDefault_8ecff0() {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(&g_AN_Allocc9d034, this, 8);
    return &m_0[m_4++];
}
// FUNCTION: SpinTires.exe 0x008eea20 ?AddDefault_8eea20@SlotView@exe_an@@QAEPAUSlot8@2@XZ
Slot8* SlotView::AddDefault_8eea20() {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(&g_AN_Allocc9d034, this, 8);
    return &m_0[m_4++];
}

// ---------------------------------------------------------------------------
// 4-byte element push_back with an explicit allocator argument.
// ---------------------------------------------------------------------------

struct PushAllocView {
    s32* m_0;
    s32 m_4;
    s32 m_8;
    s32* Push_8e2840(void* alloc, s32* item);
    s32* Push_8e6ed0(void* alloc, s32* item);
    s32* Push_8ea740(void* alloc, s32* item);
    s32* Push_8f70e0(void* alloc, s32* item);
    s32* Push_8feb10(void* alloc, s32* item);
    s32* Push_8feb60(void* alloc, s32* item);
};
DECOMP_OFFSET_ASSERT(PushAllocView, m_0, 0x00);
DECOMP_OFFSET_ASSERT(PushAllocView, m_4, 0x04);
DECOMP_OFFSET_ASSERT(PushAllocView, m_8, 0x08);

// FUNCTION: SpinTires.exe 0x008e2840 ?Push_8e2840@PushAllocView@exe_an@@QAEPAHPAXPAH@Z
s32* PushAllocView::Push_8e2840(void* alloc, s32* item) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_0[m_4];
    *dst = *item;
    m_4++;
    return dst;
}
// FUNCTION: SpinTires.exe 0x008e6ed0 ?Push_8e6ed0@PushAllocView@exe_an@@QAEPAHPAXPAH@Z
s32* PushAllocView::Push_8e6ed0(void* alloc, s32* item) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_0[m_4];
    *dst = *item;
    m_4++;
    return dst;
}
// FUNCTION: SpinTires.exe 0x008ea740 ?Push_8ea740@PushAllocView@exe_an@@QAEPAHPAXPAH@Z
s32* PushAllocView::Push_8ea740(void* alloc, s32* item) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_0[m_4];
    *dst = *item;
    m_4++;
    return dst;
}
// FUNCTION: SpinTires.exe 0x008f70e0 ?Push_8f70e0@PushAllocView@exe_an@@QAEPAHPAXPAH@Z
s32* PushAllocView::Push_8f70e0(void* alloc, s32* item) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_0[m_4];
    *dst = *item;
    m_4++;
    return dst;
}
// FUNCTION: SpinTires.exe 0x008feb10 ?Push_8feb10@PushAllocView@exe_an@@QAEPAHPAXPAH@Z
s32* PushAllocView::Push_8feb10(void* alloc, s32* item) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_0[m_4];
    *dst = *item;
    m_4++;
    return dst;
}
// FUNCTION: SpinTires.exe 0x008feb60 ?Push_8feb60@PushAllocView@exe_an@@QAEPAHPAXPAH@Z
s32* PushAllocView::Push_8feb60(void* alloc, s32* item) {
    if (m_4 == (m_8 & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_0[m_4];
    *dst = *item;
    m_4++;
    return dst;
}

// ---------------------------------------------------------------------------
// Masked-size index accessors: grow the backing store via FUN_005973d0.
// ---------------------------------------------------------------------------

extern "C" s32 FUN_005973d0(s32 x, void* self, s32 n, s32 sz);

struct GrowView {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    s32 At_8e3880(s32 x, s32 idx);
    s32 At_8e67c0(s32 x, s32 idx);
    s32 At_8e6ae0(s32 x, s32 idx);
    s32 At_8ec8f0(s32 x, s32 idx);
    s32 At_8ecdc0(s32 x, s32 idx);
    s32 At_8ece40(s32 x, s32 idx);
    s32 At_8ece80(s32 x, s32 idx);
    s32 At_8f0230(s32 x, s32 idx);
    s32 At_8f4fc0(s32 x, s32 idx);
    s32 At_8f6db0(s32 x, s32 idx);
    s32 At_8f73d0(s32 x, s32 idx);
    s32 At_8fe590(s32 x, s32 idx);
    s32 At_8fe5d0(s32 x, s32 idx);
    s32 At_8fe6c0(s32 x, s32 idx);
    s32 At_8fe980(s32 x, s32 idx);
};
DECOMP_OFFSET_ASSERT(GrowView, m_8, 0x08);

// FUNCTION: SpinTires.exe 0x008e3880 ?At_8e3880@GrowView@exe_an@@QAEHHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32 GrowView::At_8e3880(s32 x, s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        return FUN_005973d0(x, this, n, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008e67c0 ?At_8e67c0@GrowView@exe_an@@QAEHHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32 GrowView::At_8e67c0(s32 x, s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        return FUN_005973d0(x, this, n, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008e6ae0 ?At_8e6ae0@GrowView@exe_an@@QAEHHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32 GrowView::At_8e6ae0(s32 x, s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        return FUN_005973d0(x, this, n, 16);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008ec8f0 ?At_8ec8f0@GrowView@exe_an@@QAEHHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32 GrowView::At_8ec8f0(s32 x, s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        return FUN_005973d0(x, this, n, 16);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008ecdc0 ?At_8ecdc0@GrowView@exe_an@@QAEHHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32 GrowView::At_8ecdc0(s32 x, s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        return FUN_005973d0(x, this, n, 48);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008ece40 ?At_8ece40@GrowView@exe_an@@QAEHHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32 GrowView::At_8ece40(s32 x, s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        return FUN_005973d0(x, this, n, 8);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008ece80 ?At_8ece80@GrowView@exe_an@@QAEHHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32 GrowView::At_8ece80(s32 x, s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        return FUN_005973d0(x, this, n, 52);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008f0230 ?At_8f0230@GrowView@exe_an@@QAEHHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32 GrowView::At_8f0230(s32 x, s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        return FUN_005973d0(x, this, n, 16);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008f4fc0 ?At_8f4fc0@GrowView@exe_an@@QAEHHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32 GrowView::At_8f4fc0(s32 x, s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        return FUN_005973d0(x, this, n, 16);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008f6db0 ?At_8f6db0@GrowView@exe_an@@QAEHHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32 GrowView::At_8f6db0(s32 x, s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        return FUN_005973d0(x, this, n, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008f73d0 ?At_8f73d0@GrowView@exe_an@@QAEHHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32 GrowView::At_8f73d0(s32 x, s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        return FUN_005973d0(x, this, n, 12);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008fe590 ?At_8fe590@GrowView@exe_an@@QAEHHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32 GrowView::At_8fe590(s32 x, s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        return FUN_005973d0(x, this, n, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008fe5d0 ?At_8fe5d0@GrowView@exe_an@@QAEHHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32 GrowView::At_8fe5d0(s32 x, s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        return FUN_005973d0(x, this, n, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008fe6c0 ?At_8fe6c0@GrowView@exe_an@@QAEHHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32 GrowView::At_8fe6c0(s32 x, s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        return FUN_005973d0(x, this, n, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008fe980 ?At_8fe980@GrowView@exe_an@@QAEHHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32 GrowView::At_8fe980(s32 x, s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n)
            n = idx;
        return FUN_005973d0(x, this, n, 8);
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Tail-call thunks: the whole body is `jmp <callee>`.
// ---------------------------------------------------------------------------

extern "C" void FUN_005b7ca0();
extern "C" void FUN_005b7cd0();
extern "C" void FUN_005b7d00();
extern "C" void FUN_005b7d30();
extern "C" void FUN_005b8100();
extern "C" void FUN_005b8140();
extern "C" void FUN_005b81e0();
extern "C" void FUN_005b8460();
extern "C" void FUN_005bf0f0();
extern "C" void FUN_005bf130();
extern "C" void FUN_005bf1b0();
extern "C" void FUN_005bf2b0();
extern "C" void FUN_005bf790();
extern "C" void FUN_008eb190();
extern "C" void FUN_008eb2b0();
extern "C" void FUN_008edb10();

// FUNCTION: SpinTires.exe 0x008e0d30 ?thunk_008e0d30@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8100
void thunk_008e0d30() {
    FUN_005b8100();
}
// FUNCTION: SpinTires.exe 0x008e14c0 ?thunk_008e14c0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7d30
void thunk_008e14c0() {
    FUN_005b7d30();
}
// FUNCTION: SpinTires.exe 0x008e14d0 ?thunk_008e14d0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8460
void thunk_008e14d0() {
    FUN_005b8460();
}
// FUNCTION: SpinTires.exe 0x008e14e0 ?thunk_008e14e0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7ca0
void thunk_008e14e0() {
    FUN_005b7ca0();
}
// FUNCTION: SpinTires.exe 0x008e14f0 ?thunk_008e14f0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7cd0
void thunk_008e14f0() {
    FUN_005b7cd0();
}
// FUNCTION: SpinTires.exe 0x008e1500 ?thunk_008e1500@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7d00
void thunk_008e1500() {
    FUN_005b7d00();
}
// FUNCTION: SpinTires.exe 0x008e3b90 ?thunk_008e3b90@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8100
void thunk_008e3b90() {
    FUN_005b8100();
}
// FUNCTION: SpinTires.exe 0x008e6370 ?thunk_008e6370@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8100
void thunk_008e6370() {
    FUN_005b8100();
}
// FUNCTION: SpinTires.exe 0x008e6390 ?thunk_008e6390@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005bf790
void thunk_008e6390() {
    FUN_005bf790();
}
// FUNCTION: SpinTires.exe 0x008e63c0 ?thunk_008e63c0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8140
void thunk_008e63c0() {
    FUN_005b8140();
}
// FUNCTION: SpinTires.exe 0x008e63f0 ?thunk_008e63f0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7d30
void thunk_008e63f0() {
    FUN_005b7d30();
}
// FUNCTION: SpinTires.exe 0x008e6400 ?thunk_008e6400@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8460
void thunk_008e6400() {
    FUN_005b8460();
}
// FUNCTION: SpinTires.exe 0x008e6410 ?thunk_008e6410@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7ca0
void thunk_008e6410() {
    FUN_005b7ca0();
}
// FUNCTION: SpinTires.exe 0x008e6420 ?thunk_008e6420@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7cd0
void thunk_008e6420() {
    FUN_005b7cd0();
}
// FUNCTION: SpinTires.exe 0x008e6430 ?thunk_008e6430@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7d00
void thunk_008e6430() {
    FUN_005b7d00();
}
// FUNCTION: SpinTires.exe 0x008e6480 ?thunk_008e6480@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7d30
void thunk_008e6480() {
    FUN_005b7d30();
}
// FUNCTION: SpinTires.exe 0x008e6490 ?thunk_008e6490@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8460
void thunk_008e6490() {
    FUN_005b8460();
}
// FUNCTION: SpinTires.exe 0x008e64a0 ?thunk_008e64a0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b81e0
void thunk_008e64a0() {
    FUN_005b81e0();
}
// FUNCTION: SpinTires.exe 0x008e64b0 ?thunk_008e64b0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7ca0
void thunk_008e64b0() {
    FUN_005b7ca0();
}
// FUNCTION: SpinTires.exe 0x008e64c0 ?thunk_008e64c0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7cd0
void thunk_008e64c0() {
    FUN_005b7cd0();
}
// FUNCTION: SpinTires.exe 0x008e64d0 ?thunk_008e64d0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7d00
void thunk_008e64d0() {
    FUN_005b7d00();
}
// FUNCTION: SpinTires.exe 0x008e67a0 ?thunk_008e67a0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005bf130
void thunk_008e67a0() {
    FUN_005bf130();
}
// FUNCTION: SpinTires.exe 0x008e83f0 ?thunk_008e83f0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8100
void thunk_008e83f0() {
    FUN_005b8100();
}
// FUNCTION: SpinTires.exe 0x008ea240 ?thunk_008ea240@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7d30
void thunk_008ea240() {
    FUN_005b7d30();
}
// FUNCTION: SpinTires.exe 0x008ea250 ?thunk_008ea250@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8460
void thunk_008ea250() {
    FUN_005b8460();
}
// FUNCTION: SpinTires.exe 0x008ea260 ?thunk_008ea260@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7ca0
void thunk_008ea260() {
    FUN_005b7ca0();
}
// FUNCTION: SpinTires.exe 0x008ea270 ?thunk_008ea270@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7cd0
void thunk_008ea270() {
    FUN_005b7cd0();
}
// FUNCTION: SpinTires.exe 0x008ea280 ?thunk_008ea280@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7d00
void thunk_008ea280() {
    FUN_005b7d00();
}
// FUNCTION: SpinTires.exe 0x008eb440 ?thunk_008eb440@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_008eb190
void thunk_008eb440() {
    FUN_008eb190();
}
// FUNCTION: SpinTires.exe 0x008eb450 ?thunk_008eb450@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_008eb2b0
void thunk_008eb450() {
    FUN_008eb2b0();
}
// FUNCTION: SpinTires.exe 0x008ec620 ?thunk_008ec620@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8100
void thunk_008ec620() {
    FUN_005b8100();
}
// FUNCTION: SpinTires.exe 0x008ec630 ?thunk_008ec630@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005bf130
void thunk_008ec630() {
    FUN_005bf130();
}
// FUNCTION: SpinTires.exe 0x008ec670 ?thunk_008ec670@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005bf130
void thunk_008ec670() {
    FUN_005bf130();
}
// FUNCTION: SpinTires.exe 0x008ec6a0 ?thunk_008ec6a0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7d30
void thunk_008ec6a0() {
    FUN_005b7d30();
}
// FUNCTION: SpinTires.exe 0x008ed7f0 ?thunk_008ed7f0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8100
void thunk_008ed7f0() {
    FUN_005b8100();
}
// FUNCTION: SpinTires.exe 0x008edc10 ?thunk_008edc10@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_008edb10
void thunk_008edc10() {
    FUN_008edb10();
}
// FUNCTION: SpinTires.exe 0x008ee490 ?thunk_008ee490@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7d30
void thunk_008ee490() {
    FUN_005b7d30();
}
// FUNCTION: SpinTires.exe 0x008ee4a0 ?thunk_008ee4a0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8460
void thunk_008ee4a0() {
    FUN_005b8460();
}
// FUNCTION: SpinTires.exe 0x008ee4e0 ?thunk_008ee4e0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005bf130
void thunk_008ee4e0() {
    FUN_005bf130();
}
// FUNCTION: SpinTires.exe 0x008ee4f0 ?thunk_008ee4f0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8460
void thunk_008ee4f0() {
    FUN_005b8460();
}
// FUNCTION: SpinTires.exe 0x008f6b50 ?thunk_008f6b50@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005bf0f0
void thunk_008f6b50() {
    FUN_005bf0f0();
}
// FUNCTION: SpinTires.exe 0x008f6b60 ?thunk_008f6b60@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005bf1b0
void thunk_008f6b60() {
    FUN_005bf1b0();
}
// FUNCTION: SpinTires.exe 0x008fadb0 ?thunk_008fadb0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8100
void thunk_008fadb0() {
    FUN_005b8100();
}
// FUNCTION: SpinTires.exe 0x008fadc0 ?thunk_008fadc0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8100
void thunk_008fadc0() {
    FUN_005b8100();
}
// FUNCTION: SpinTires.exe 0x008fc680 ?thunk_008fc680@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7d30
void thunk_008fc680() {
    FUN_005b7d30();
}
// FUNCTION: SpinTires.exe 0x008fc690 ?thunk_008fc690@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8460
void thunk_008fc690() {
    FUN_005b8460();
}
// FUNCTION: SpinTires.exe 0x008fc6a0 ?thunk_008fc6a0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b81e0
void thunk_008fc6a0() {
    FUN_005b81e0();
}
// FUNCTION: SpinTires.exe 0x008fc6b0 ?thunk_008fc6b0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7ca0
void thunk_008fc6b0() {
    FUN_005b7ca0();
}
// FUNCTION: SpinTires.exe 0x008fc6c0 ?thunk_008fc6c0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7cd0
void thunk_008fc6c0() {
    FUN_005b7cd0();
}
// FUNCTION: SpinTires.exe 0x008fc6d0 ?thunk_008fc6d0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7d00
void thunk_008fc6d0() {
    FUN_005b7d00();
}
// FUNCTION: SpinTires.exe 0x008fc720 ?thunk_008fc720@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7d30
void thunk_008fc720() {
    FUN_005b7d30();
}
// FUNCTION: SpinTires.exe 0x008fc730 ?thunk_008fc730@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b8460
void thunk_008fc730() {
    FUN_005b8460();
}
// FUNCTION: SpinTires.exe 0x008fc740 ?thunk_008fc740@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b81e0
void thunk_008fc740() {
    FUN_005b81e0();
}
// FUNCTION: SpinTires.exe 0x008fc750 ?thunk_008fc750@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7ca0
void thunk_008fc750() {
    FUN_005b7ca0();
}
// FUNCTION: SpinTires.exe 0x008fc760 ?thunk_008fc760@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7cd0
void thunk_008fc760() {
    FUN_005b7cd0();
}
// FUNCTION: SpinTires.exe 0x008fc770 ?thunk_008fc770@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005b7d00
void thunk_008fc770() {
    FUN_005b7d00();
}
// FUNCTION: SpinTires.exe 0x008fc7a0 ?thunk_008fc7a0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005bf130
void thunk_008fc7a0() {
    FUN_005bf130();
}
// FUNCTION: SpinTires.exe 0x008fccd0 ?thunk_008fccd0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005bf0f0
void thunk_008fccd0() {
    FUN_005bf0f0();
}
// FUNCTION: SpinTires.exe 0x008fcce0 ?thunk_008fcce0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005bf130
void thunk_008fcce0() {
    FUN_005bf130();
}
// FUNCTION: SpinTires.exe 0x008fccf0 ?thunk_008fccf0@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005bf1b0
void thunk_008fccf0() {
    FUN_005bf1b0();
}
// FUNCTION: SpinTires.exe 0x008fcd10 ?thunk_008fcd10@exe_an@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005bf2b0
void thunk_008fcd10() {
    FUN_005bf2b0();
}

// ---------------------------------------------------------------------------
// Coverage wave 3: this-adjusting forwarders.
// ---------------------------------------------------------------------------

// Targets are thiscall methods reached through a subobject pointer; the
// wrapper only adjusts `this` and tail-jumps, so stack arguments (and the
// return value) pass through untouched.
extern "C" s32 __fastcall FUN_005abf50(void* self);
extern "C" s32 __fastcall FUN_005ac330(void* self);
extern "C" s32 __fastcall FUN_005ac180(void* self);
extern "C" s32 __fastcall FUN_005ac110(void* self);
extern "C" s32 __fastcall FUN_00907040(void* self);
extern "C" s32 __fastcall FUN_005ac290(void* self, int a);
extern "C" s32 __fastcall FUN_005ac240(void* self, int a);
extern "C" s32 __fastcall FUN_008e3d50(void* self, int a, int b);
extern "C" s32 __fastcall FUN_00901f00(void* self, int a);
extern "C" s32 __fastcall FUN_008fefe0(void* self, int a);

// FUNCTION: SpinTires.exe 0x008e17d0 @Fwd_8e17d0@4 size=8
// RELOC: 0x4 REL32 @FUN_005abf50@4
extern "C" s32 __fastcall Fwd_8e17d0(void* self) {
    return FUN_005abf50(*(void**)((char*)self + 0xc));
}
// FUNCTION: SpinTires.exe 0x008e17e0 @Fwd_8e17e0@4 size=8
// RELOC: 0x4 REL32 @FUN_005ac330@4
extern "C" s32 __fastcall Fwd_8e17e0(void* self) {
    return FUN_005ac330(*(void**)((char*)self + 0xc));
}
// FUNCTION: SpinTires.exe 0x008e1880 @Fwd_8e1880@4 size=8
// RELOC: 0x4 REL32 @FUN_005ac180@4
extern "C" s32 __fastcall Fwd_8e1880(void* self) {
    return FUN_005ac180(*(void**)((char*)self + 0xc));
}
// FUNCTION: SpinTires.exe 0x008e1890 @Fwd_8e1890@8 size=8
// RELOC: 0x4 REL32 @FUN_005ac290@8
extern "C" s32 __fastcall Fwd_8e1890(void* self, int a) {
    return FUN_005ac290(*(void**)((char*)self + 0xc), a);
}
// FUNCTION: SpinTires.exe 0x008e18a0 @Fwd_8e18a0@4 size=8
// RELOC: 0x4 REL32 @FUN_005ac110@4
extern "C" s32 __fastcall Fwd_8e18a0(void* self) {
    return FUN_005ac110(*(void**)((char*)self + 0xc));
}
// FUNCTION: SpinTires.exe 0x008e18b0 @Fwd_8e18b0@8 size=8
// RELOC: 0x4 REL32 @FUN_005ac240@8
extern "C" s32 __fastcall Fwd_8e18b0(void* self, int a) {
    return FUN_005ac240(*(void**)((char*)self + 0xc), a);
}
// FUNCTION: SpinTires.exe 0x008e3dc0 @Fwd_8e3dc0@12 size=8
// RELOC: 0x4 REL32 @FUN_008e3d50@12
extern "C" s32 __fastcall Fwd_8e3dc0(void* self, int a, int b) {
    return FUN_008e3d50(*(void**)((char*)self + 0x8), a, b);
}
// FUNCTION: SpinTires.exe 0x008faf60 @Fwd_8faf60@8 size=8
// RELOC: 0x4 REL32 @FUN_00901f00@8
extern "C" s32 __fastcall Fwd_8faf60(void* self, int a) {
    return FUN_00901f00(*(void**)((char*)self + 0x8), a);
}
// FUNCTION: SpinTires.exe 0x008fddd0 @Fwd_8fddd0@4 size=8
// RELOC: 0x4 REL32 @FUN_00907040@4
extern "C" s32 __fastcall Fwd_8fddd0(void* self) {
    return FUN_00907040(*(void**)((char*)self + 0x1c));
}
// FUNCTION: SpinTires.exe 0x008ff0f0 @Fwd_8ff0f0@8 size=8
// RELOC: 0x4 REL32 @FUN_008fefe0@8
extern "C" s32 __fastcall Fwd_8ff0f0(void* self, int a) {
    return FUN_008fefe0(*(void**)((char*)self + 0xc), a);
}

// FUNCTION: SpinTires.exe 0x008e35f0 ?TlsCall28_8e35f0@exe_an@@YAXH@Z size=28
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void TlsCall28_8e35f0(int arg) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn4(o, arg);
}

// FUNCTION: SpinTires.exe 0x008e6c50 ?TlsCall28_008e6c50@exe_an@@YAXH@Z size=28
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void TlsCall28_008e6c50(int arg) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn4(o, arg);
}

// FUNCTION: SpinTires.exe 0x008ea570 ?TlsCall28_008ea570@exe_an@@YAXH@Z size=28
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void TlsCall28_008ea570(int arg) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn4(o, arg);
}

// FUNCTION: SpinTires.exe 0x008efee0 ?TlsCall28_008efee0@exe_an@@YAXH@Z size=28
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void TlsCall28_008efee0(int arg) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn4(o, arg);
}

// FUNCTION: SpinTires.exe 0x008eff70 ?TlsCall28_008eff70@exe_an@@YAXH@Z size=28
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void TlsCall28_008eff70(int arg) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn4(o, arg);
}

// FUNCTION: SpinTires.exe 0x008f4e00 ?TlsCall28_008f4e00@exe_an@@YAXH@Z size=28
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void TlsCall28_008f4e00(int arg) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn4(o, arg);
}

// FUNCTION: SpinTires.exe 0x008f4ea0 ?TlsCall28_008f4ea0@exe_an@@YAXH@Z size=28
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void TlsCall28_008f4ea0(int arg) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn4(o, arg);
}

// FUNCTION: SpinTires.exe 0x008f6e90 ?TlsCall28_008f6e90@exe_an@@YAXH@Z size=28
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void TlsCall28_008f6e90(int arg) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn4(o, arg);
}

// FUNCTION: SpinTires.exe 0x008fd160 ?TlsCall28_008fd160@exe_an@@YAXH@Z size=28
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void TlsCall28_008fd160(int arg) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn4(o, arg);
}

// FUNCTION: SpinTires.exe 0x008fe420 ?TlsCall28_008fe420@exe_an@@YAXH@Z size=28
// RELOC: 0x1 DIR32 _g_AN_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void TlsCall28_008fe420(int arg) {
    TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
    TlsObj* o = h->m_obj;
    o->m_vtable->m_fn4(o, arg);
}

// FUNCTION: SpinTires.exe 0x008e8310 ?Call4_8e8310@AnVHolder@exe_an@@QAEHXZ size=9
int AnVHolder::Call4_8e8310() {
    typedef int (__thiscall *Fn)(AnVObj*);
    void** const vt = *reinterpret_cast<void***>(m_p);
    Fn fn = (Fn)vt[4];
    return fn(m_p);
}

// FUNCTION: SpinTires.exe 0x008ee710 ?Release_8ee710@AnPool@exe_an@@QAEXPAXI@Z size=23
// RELOC: 0xb DIR32 _g_AN_Allocc9d034
// RELOC: 0x10 REL32 ?Helper@AnAllocTarget@exe_an@@QAEXPAUAllocator@2@PAXI@Z
void AnPool::Release_8ee710(void* p, u32 n) {
    ((AnAllocTarget*)this)->Helper(&g_AN_Allocc9d034, p, n);
}

// FUNCTION: SpinTires.exe 0x008e7b40 ?Release_008e7b40@AnPool@exe_an@@QAEXPAXI@Z size=23
// RELOC: 0xb DIR32 _g_AN_Allocc9d034
// RELOC: 0x10 REL32 ?Helper_8e7840@AnAllocTarget@exe_an@@QAEXPAUAllocator@2@PAXI@Z
void AnPool::Release_008e7b40(void* p, u32 n) {
    ((AnAllocTarget*)this)->Helper_8e7840(&g_AN_Allocc9d034, p, n);
}

// FUNCTION: SpinTires.exe 0x008f5ba0 ?Release_008f5ba0@AnPool@exe_an@@QAEXPAXI@Z size=23
// RELOC: 0xb DIR32 _g_AN_Allocc9d034
// RELOC: 0x10 REL32 ?Helper_5bf070@AnAllocTarget@exe_an@@QAEXPAUAllocator@2@PAXI@Z
void AnPool::Release_008f5ba0(void* p, u32 n) {
    ((AnAllocTarget*)this)->Helper_5bf070(&g_AN_Allocc9d034, p, n);
}

// FUNCTION: SpinTires.exe 0x008f7390 ?Release_008f7390@AnPool@exe_an@@QAEXPAXI@Z size=23
// RELOC: 0xb DIR32 _g_AN_Allocc9d034
// RELOC: 0x10 REL32 ?Helper_5bfb80@AnAllocTarget@exe_an@@QAEXPAUAllocator@2@PAXI@Z
void AnPool::Release_008f7390(void* p, u32 n) {
    ((AnAllocTarget*)this)->Helper_5bfb80(&g_AN_Allocc9d034, p, n);
}

// FUNCTION: SpinTires.exe 0x008f75b0 ?Release_008f75b0@AnPool@exe_an@@QAEXPAXI@Z size=23
// RELOC: 0xb DIR32 _g_AN_Allocc9d034
// RELOC: 0x10 REL32 ?Helper_8f7120@AnAllocTarget@exe_an@@QAEXPAUAllocator@2@PAXI@Z
void AnPool::Release_008f75b0(void* p, u32 n) {
    ((AnAllocTarget*)this)->Helper_8f7120(&g_AN_Allocc9d034, p, n);
}

// FUNCTION: SpinTires.exe 0x008fccb0 ?Release_008fccb0@AnPool@exe_an@@QAEXPAXI@Z size=23
// RELOC: 0xb DIR32 _g_AN_Allocc9d034
// RELOC: 0x10 REL32 ?Helper_5bf070@AnAllocTarget@exe_an@@QAEXPAUAllocator@2@PAXI@Z
void AnPool::Release_008fccb0(void* p, u32 n) {
    ((AnAllocTarget*)this)->Helper_5bf070(&g_AN_Allocc9d034, p, n);
}

// FUNCTION: SpinTires.exe 0x008fe170 ?Release_008fe170@AnPool@exe_an@@QAEXPAXI@Z size=23
// RELOC: 0xb DIR32 _g_AN_Allocc9d034
// RELOC: 0x10 REL32 ?Helper_5bf070@AnAllocTarget@exe_an@@QAEXPAUAllocator@2@PAXI@Z
void AnPool::Release_008fe170(void* p, u32 n) {
    ((AnAllocTarget*)this)->Helper_5bf070(&g_AN_Allocc9d034, p, n);
}

// FUNCTION: SpinTires.exe 0x008fe470 ?Release_008fe470@AnPool@exe_an@@QAEXPAXI@Z size=23
// RELOC: 0xb DIR32 _g_AN_Allocc9d034
// RELOC: 0x10 REL32 ?Helper_5bf070@AnAllocTarget@exe_an@@QAEXPAUAllocator@2@PAXI@Z
void AnPool::Release_008fe470(void* p, u32 n) {
    ((AnAllocTarget*)this)->Helper_5bf070(&g_AN_Allocc9d034, p, n);
}


// Kind-tagged row copy family: the tag selects a fixed row in a global table;
// when the tag matches, call the vtable hook then memcpy row.m_8 * count bytes.
struct AnRow {
    u8 m_pad[0x08];     // +0x00..+0x07
    s16 m_8;            // +0x08
};
DECOMP_OFFSET_ASSERT(AnRow, m_8, 0x08);

struct AnKindVtbl {
    u8 m_pad[0x10];     // +0x00..+0x0f
    s32 (__thiscall *m_fn10)(AnKindObj* self, s32 count);  // +0x10
};
DECOMP_OFFSET_ASSERT(AnKindVtbl, m_fn10, 0x10);

extern "C" const AnRow* FUN_005bd8c0(s32 k);
extern "C" void* memcpy(void* dst, const void* src, u32 n);

template<s32 K> __forceinline void AnKindObj::CopyKind(void* src, s32 count) {
    if (m_1c == K) {
        m_vtable->m_fn10(this, count);
        s32 bytes = (s16)FUN_005bd8c0(K)->m_8;
        bytes *= count;
        memcpy(m_10, src, bytes);
    }
}

// FUNCTION: SpinTires.exe 0x008e20c0 ?Copy1_8e20c0@AnKindObj@exe_an@@QAEXPAXH@Z
// RELOC: 0x19 REL32 _FUN_005bd8c0
// RELOC: 0x2f REL32 _memcpy
void AnKindObj::Copy1_8e20c0(void* src, s32 count) { CopyKind<1>(src, count); }

// FUNCTION: SpinTires.exe 0x008e2100 ?Copy2_8e2100@AnKindObj@exe_an@@QAEXPAXH@Z
// RELOC: 0x19 REL32 _FUN_005bd8c0
// RELOC: 0x2f REL32 _memcpy
void AnKindObj::Copy2_8e2100(void* src, s32 count) { CopyKind<2>(src, count); }

// FUNCTION: SpinTires.exe 0x008e2140 ?Copy3_8e2140@AnKindObj@exe_an@@QAEXPAXH@Z
// RELOC: 0x19 REL32 _FUN_005bd8c0
// RELOC: 0x2f REL32 _memcpy
void AnKindObj::Copy3_8e2140(void* src, s32 count) { CopyKind<3>(src, count); }

// FUNCTION: SpinTires.exe 0x008e21e0 ?Copy5_8e21e0@AnKindObj@exe_an@@QAEXPAXH@Z
// RELOC: 0x19 REL32 _FUN_005bd8c0
// RELOC: 0x2f REL32 _memcpy
void AnKindObj::Copy5_8e21e0(void* src, s32 count) { CopyKind<5>(src, count); }

// FUNCTION: SpinTires.exe 0x008e2220 ?Copy6_8e2220@AnKindObj@exe_an@@QAEXPAXH@Z
// RELOC: 0x19 REL32 _FUN_005bd8c0
// RELOC: 0x2f REL32 _memcpy
void AnKindObj::Copy6_8e2220(void* src, s32 count) { CopyKind<6>(src, count); }

// FUNCTION: SpinTires.exe 0x008e2260 ?Copy7_8e2260@AnKindObj@exe_an@@QAEXPAXH@Z
// RELOC: 0x19 REL32 _FUN_005bd8c0
// RELOC: 0x2f REL32 _memcpy
void AnKindObj::Copy7_8e2260(void* src, s32 count) { CopyKind<7>(src, count); }

// FUNCTION: SpinTires.exe 0x008e22a0 ?Copy8_8e22a0@AnKindObj@exe_an@@QAEXPAXH@Z
// RELOC: 0x19 REL32 _FUN_005bd8c0
// RELOC: 0x2f REL32 _memcpy
void AnKindObj::Copy8_8e22a0(void* src, s32 count) { CopyKind<8>(src, count); }

// FUNCTION: SpinTires.exe 0x008e22e0 ?Copy9_8e22e0@AnKindObj@exe_an@@QAEXPAXH@Z
// RELOC: 0x19 REL32 _FUN_005bd8c0
// RELOC: 0x2f REL32 _memcpy
void AnKindObj::Copy9_8e22e0(void* src, s32 count) { CopyKind<9>(src, count); }

// FUNCTION: SpinTires.exe 0x008e2320 ?Copy10_8e2320@AnKindObj@exe_an@@QAEXPAXH@Z
// RELOC: 0x19 REL32 _FUN_005bd8c0
// RELOC: 0x2f REL32 _memcpy
void AnKindObj::Copy10_8e2320(void* src, s32 count) { CopyKind<10>(src, count); }

// FUNCTION: SpinTires.exe 0x008e2360 ?Copy11_8e2360@AnKindObj@exe_an@@QAEXPAXH@Z
// RELOC: 0x19 REL32 _FUN_005bd8c0
// RELOC: 0x2f REL32 _memcpy
void AnKindObj::Copy11_8e2360(void* src, s32 count) { CopyKind<11>(src, count); }

// FUNCTION: SpinTires.exe 0x008e23a0 ?Copy20_8e23a0@AnKindObj@exe_an@@QAEXPAXH@Z
// RELOC: 0x19 REL32 _FUN_005bd8c0
// RELOC: 0x2f REL32 _memcpy
void AnKindObj::Copy20_8e23a0(void* src, s32 count) { CopyKind<32>(src, count); }


// Vtable-slot dispatchers: tail-call and two-argument forwarding methods.
// FUNCTION: SpinTires.exe 0x008faa00 ?Call_8faa00@?$TDispatcher@$0CM@@exe_an@@QAEXH@Z
void TDispatcher<0x2c>::Call_8faa00(s32 a) { Call(a); }

// FUNCTION: SpinTires.exe 0x008faa50 ?Call_8faa50@?$TDispatcher@$0DE@@exe_an@@QAEXH@Z
void TDispatcher<0x34>::Call_8faa50(s32 a) { Call(a); }

// FUNCTION: SpinTires.exe 0x008faaa0 ?Call_8faaa0@?$TDispatcher@$0DM@@exe_an@@QAEXH@Z
void TDispatcher<0x3c>::Call_8faaa0(s32 a) { Call(a); }

// FUNCTION: SpinTires.exe 0x008faaf0 ?Call_8faaf0@?$TDispatcher@$0EM@@exe_an@@QAEXH@Z
void TDispatcher<0x4c>::Call_8faaf0(s32 a) { Call(a); }

// FUNCTION: SpinTires.exe 0x008fab40 ?Call_8fab40@?$TDispatcher@$0FE@@exe_an@@QAEXH@Z
void TDispatcher<0x54>::Call_8fab40(s32 a) { Call(a); }

// FUNCTION: SpinTires.exe 0x008fab90 ?Call_8fab90@?$TDispatcher@$0FM@@exe_an@@QAEXH@Z
void TDispatcher<0x5c>::Call_8fab90(s32 a) { Call(a); }

// FUNCTION: SpinTires.exe 0x008fabe0 ?Call_8fabe0@?$TDispatcher@$0GE@@exe_an@@QAEXH@Z
void TDispatcher<0x64>::Call_8fabe0(s32 a) { Call(a); }

// FUNCTION: SpinTires.exe 0x008faa20 ?Call_8faa20@?$TDispatcher2@$0DA@@exe_an@@QAEXHH@Z
void TDispatcher2<0x30>::Call_8faa20(s32 a, s32 b) { Call(a, b); }

// FUNCTION: SpinTires.exe 0x008faa70 ?Call_8faa70@?$TDispatcher2@$0DI@@exe_an@@QAEXHH@Z
void TDispatcher2<0x38>::Call_8faa70(s32 a, s32 b) { Call(a, b); }

// FUNCTION: SpinTires.exe 0x008fab10 ?Call_8fab10@?$TDispatcher2@$0FA@@exe_an@@QAEXHH@Z
void TDispatcher2<0x50>::Call_8fab10(s32 a, s32 b) { Call(a, b); }

// FUNCTION: SpinTires.exe 0x008fabb0 ?Call_8fabb0@?$TDispatcher2@$0GA@@exe_an@@QAEXHH@Z
void TDispatcher2<0x60>::Call_8fabb0(s32 a, s32 b) { Call(a, b); }

// FUNCTION: SpinTires.exe 0x008fac00 ?Call_8fac00@?$TDispatcher2@$0GI@@exe_an@@QAEXHH@Z
void TDispatcher2<0x68>::Call_8fac00(s32 a, s32 b) { Call(a, b); }

// FUNCTION: SpinTires.exe 0x008e8230 ?Call_8e8230@?$T25Outer@$0EE@@exe_an@@QAEXH@Z
void T25Outer<0x44>::Call_8e8230(s32 a) { Call1(a); }

// FUNCTION: SpinTires.exe 0x008e8250 ?Call_8e8250@?$T25Outer@$0FM@@exe_an@@QAEXH@Z
void T25Outer<0x5c>::Call_8e8250(s32 a) { Call1(a); }

// FUNCTION: SpinTires.exe 0x008e82f0 ?Call_8e82f0@?$T25Outer@$0FE@@exe_an@@QAEXH@Z
void T25Outer<0x54>::Call_8e82f0(s32 a) { Call1(a); }

// FUNCTION: SpinTires.exe 0x008e8380 ?Call_8e8380@?$T25Outer@$0DA@@exe_an@@QAEXHH@Z
void T25Outer<0x30>::Call_8e8380(s32 a, s32 b) { Call2(a, b); }

// FUNCTION: SpinTires.exe 0x008e83a0 ?Call_8e83a0@?$T25Outer@$0FA@@exe_an@@QAEXH@Z
void T25Outer<0x50>::Call_8e83a0(s32 a) { Call1(a); }

// FUNCTION: SpinTires.exe 0x008e83c0 ?Call_8e83c0@?$T25Outer@$0DI@@exe_an@@QAEXH@Z
void T25Outer<0x38>::Call_8e83c0(s32 a) { Call1(a); }

// FUNCTION: SpinTires.exe 0x008f38b0 ?Call@?$DOuter0@$0GM@@exe_an@@QAEXXZ
void DOuter0<0x6c>::Call() { m_inner->Dispatch(); }

// FUN_005973d0 grow-template families and 10B tail dispatchers.
// FUNCTION: SpinTires.exe 0x008e6f10 ?Set_8e6f10@?$Grow53@$03@exe_an@@QAEXHH@Z
// RELOC: 0x26 REL32 _FUN_005973d0
void Grow53<4>::Set_8e6f10(s32 x, s32 n) { Set(x, n); }

// FUNCTION: SpinTires.exe 0x008ecd10 ?Set_8ecd10@?$Grow53@$0BA@@exe_an@@QAEXHH@Z
// RELOC: 0x26 REL32 _FUN_005973d0
void Grow53<16>::Set_8ecd10(s32 x, s32 n) { Set(x, n); }

// FUNCTION: SpinTires.exe 0x008ed090 ?Set_8ed090@?$Grow53@$07@exe_an@@QAEXHH@Z
// RELOC: 0x26 REL32 _FUN_005973d0
void Grow53<8>::Set_8ed090(s32 x, s32 n) { Set(x, n); }

// FUNCTION: SpinTires.exe 0x008f75f0 ?Set_8f75f0@?$Grow53@$0M@@exe_an@@QAEXHH@Z
// RELOC: 0x26 REL32 _FUN_005973d0
void Grow53<12>::Set_8f75f0(s32 x, s32 n) { Set(x, n); }

// FUNCTION: SpinTires.exe 0x008fea20 ?Set_8fea20@?$Grow53@$07@exe_an@@QAEXHH@Z
// RELOC: 0x26 REL32 _FUN_005973d0
void Grow53<8>::Set_8fea20(s32 x, s32 n) { Set(x, n); }

// FUNCTION: SpinTires.exe 0x008e3930 ?Append_8e3930@?$Append66@$0A@@exe_an@@QAEPAHHH@Z
// RELOC: 0x2d REL32 _FUN_005973d0
s32* Append66<0>::Append_8e3930(s32 x, s32 n) { return AppendA(x, n); }

// FUNCTION: SpinTires.exe 0x008e3980 ?Append_8e3980@?$Append66@$0MJNADE@@exe_an@@QAEPAHH@Z
// RELOC: 0x2d REL32 _FUN_005973d0
s32* Append66<0xc9d034>::Append_8e3980(s32 n) { return AppendB(n); }

// FUNCTION: SpinTires.exe 0x008fe760 ?Append_8fe760@?$Append66@$0A@@exe_an@@QAEPAHHH@Z
// RELOC: 0x2d REL32 _FUN_005973d0
s32* Append66<0>::Append_8fe760(s32 x, s32 n) { return AppendA(x, n); }

// FUNCTION: SpinTires.exe 0x008fffb0 ?Append_8fffb0@?$Append66@$0MJNACM@@exe_an@@QAEPAHH@Z
// RELOC: 0x2d REL32 _FUN_005973d0
s32* Append66<0xc9d02c>::Append_8fffb0(s32 n) { return AppendB(n); }

// FUNCTION: SpinTires.exe 0x008f5670 ?Grow_8f5670@?$Grow49@$0MJNACM@$0BA@@exe_an@@QAEPAHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32* Grow49<0xc9d02c, 16>::Grow_8f5670(s32 n) { return Grow(n); }

// FUNCTION: SpinTires.exe 0x008ff950 ?Grow_8ff950@?$Grow49@$0MJNADE@$0M@@exe_an@@QAEPAHH@Z
// RELOC: 0x22 REL32 _FUN_005973d0
s32* Grow49<0xc9d034, 12>::Grow_8ff950(s32 n) { return Grow(n); }

// FUNCTION: SpinTires.exe 0x008ecac0 ?Call@?$DOuterAt@$07$0BA@@exe_an@@QAEXXZ
void DOuterAt<8, 0x10>::Call() { m_inner->Dispatch(); }

// FUNCTION: SpinTires.exe 0x008fa890 ?Call@?$DOuterAt@$0M@$0BM@@exe_an@@QAEXXZ
void DOuterAt<0xc, 0x1c>::Call() { m_inner->Dispatch(); }

// FUNCTION: SpinTires.exe 0x008fad10 ?Call@?$DOuterAt@$0BA@$07@exe_an@@QAEXXZ
void DOuterAt<0x10, 0x8>::Call() { m_inner->Dispatch(); }

// Comparator / hash-table wrapper families.
// FUNCTION: SpinTires.exe 0x008e1510 ?Set_8e1510@W22@exe_an@@QAEPA_NPA_NH@Z
// RELOC: 0x0c REL32 ?LessEq@CmpC@exe_an@@QAEXPA_NH@Z
bool* W22::Set_8e1510(bool* out, s32 v) { m_cmp.LessEq(out, v); return out; }

// FUNCTION: SpinTires.exe 0x008e6440 ?Set_8e6440@W22@exe_an@@QAEPA_NPA_NH@Z
// RELOC: 0x0c REL32 ?LessEq@CmpC@exe_an@@QAEXPA_NH@Z
bool* W22::Set_8e6440(bool* out, s32 v) { m_cmp.LessEq(out, v); return out; }

// FUNCTION: SpinTires.exe 0x008e64e0 ?Set_8e64e0@W22@exe_an@@QAEPA_NPA_NH@Z
// RELOC: 0x0c REL32 ?LessEq@CmpC@exe_an@@QAEXPA_NH@Z
bool* W22::Set_8e64e0(bool* out, s32 v) { m_cmp.LessEq(out, v); return out; }

// FUNCTION: SpinTires.exe 0x008ea290 ?Set_8ea290@W22@exe_an@@QAEPA_NPA_NH@Z
// RELOC: 0x0c REL32 ?LessEq@CmpC@exe_an@@QAEXPA_NH@Z
bool* W22::Set_8ea290(bool* out, s32 v) { m_cmp.LessEq(out, v); return out; }

// FUNCTION: SpinTires.exe 0x008fc6e0 ?Set_8fc6e0@W22@exe_an@@QAEPA_NPA_NH@Z
// RELOC: 0x0c REL32 ?LessEq@CmpC@exe_an@@QAEXPA_NH@Z
bool* W22::Set_8fc6e0(bool* out, s32 v) { m_cmp.LessEq(out, v); return out; }

// FUNCTION: SpinTires.exe 0x008fc780 ?Set_8fc780@W22@exe_an@@QAEPA_NPA_NH@Z
// RELOC: 0x0c REL32 ?LessEq@CmpC@exe_an@@QAEXPA_NH@Z
bool* W22::Set_8fc780(bool* out, s32 v) { m_cmp.LessEq(out, v); return out; }

// FUNCTION: SpinTires.exe 0x008e6f50 ?Lookup_8e6f50@W18@exe_an@@QAEHH@Z
// RELOC: 0xb REL32 ?Find@Table@exe_an@@QAEHH@Z
s32 W18::Lookup_8e6f50(s32 key) { return m_tab.Find(key, -1); }

// FUNCTION: SpinTires.exe 0x008e6f70 ?Lookup_8e6f70@W18@exe_an@@QAEHH@Z
// RELOC: 0xb REL32 ?Find@Table@exe_an@@QAEHH@Z
s32 W18::Lookup_8e6f70(s32 key) { return m_tab.Find(key, -1); }

// FUNCTION: SpinTires.exe 0x008fe7b0 ?Lookup_8fe7b0@W18@exe_an@@QAEHH@Z
// RELOC: 0xb REL32 ?Find@Table@exe_an@@QAEHH@Z
s32 W18::Lookup_8fe7b0(s32 key) { return m_tab.Find(key, -1); }

// FUNCTION: SpinTires.exe 0x008fe840 ?Lookup_8fe840@W18@exe_an@@QAEHH@Z
// RELOC: 0xb REL32 ?Find@Table@exe_an@@QAEHH@Z
s32 W18::Lookup_8fe840(s32 key) { return m_tab.Find(key, -1); }

// Ref-counted pointer holder families.
// FUNCTION: SpinTires.exe 0x008e15a0 ?Clear_8e15a0@RefHolder22@exe_an@@QAEXXZ
// RELOC: 0x0a REL32 ?Release@Ref5953@exe_an@@QAEXXZ
void RefHolder22::Clear_8e15a0() { if (m_ptr) m_ptr->Release(); m_ptr = 0; }

// FUNCTION: SpinTires.exe 0x008e1610 ?Clear_8e1610@RefHolder22@exe_an@@QAEXXZ
// RELOC: 0x0a REL32 ?Release@Ref5953@exe_an@@QAEXXZ
void RefHolder22::Clear_8e1610() { if (m_ptr) m_ptr->Release(); m_ptr = 0; }

// FUNCTION: SpinTires.exe 0x008f48c0 ?Clear_8f48c0@RefHolder22@exe_an@@QAEXXZ
// RELOC: 0x0a REL32 ?Release@Ref5953@exe_an@@QAEXXZ
void RefHolder22::Clear_8f48c0() { if (m_ptr) m_ptr->Release(); m_ptr = 0; }

// FUNCTION: SpinTires.exe 0x008fc880 ?Clear_8fc880@RefHolder22@exe_an@@QAEXXZ
// RELOC: 0x0a REL32 ?Release@Ref5953@exe_an@@QAEXXZ
void RefHolder22::Clear_8fc880() { if (m_ptr) m_ptr->Release(); m_ptr = 0; }

// FUNCTION: SpinTires.exe 0x008fd2e0 ?Clear_8fd2e0@RefHolder22@exe_an@@QAEXXZ
// RELOC: 0x0a REL32 ?Release@Ref5953@exe_an@@QAEXXZ
void RefHolder22::Clear_8fd2e0() { if (m_ptr) m_ptr->Release(); m_ptr = 0; }

// FUNCTION: SpinTires.exe 0x008e1550 ?Assign_8e1550@RefHolder22@exe_an@@QAEXPAURef5953@2@@Z
// RELOC: 0x0f REL32 ?AddRef@Ref5953@exe_an@@QAEXXZ
// RELOC: 0x1a REL32 ?Release@Ref5953@exe_an@@QAEXXZ
void RefHolder22::Assign_8e1550(Ref5953* p) { if (p) p->AddRef(); if (m_ptr) m_ptr->Release(); m_ptr = p; }

// FUNCTION: SpinTires.exe 0x008e15c0 ?Assign_8e15c0@RefHolder22@exe_an@@QAEXPAURef5953@2@@Z
// RELOC: 0x0f REL32 ?AddRef@Ref5953@exe_an@@QAEXXZ
// RELOC: 0x1a REL32 ?Release@Ref5953@exe_an@@QAEXXZ
void RefHolder22::Assign_8e15c0(Ref5953* p) { if (p) p->AddRef(); if (m_ptr) m_ptr->Release(); m_ptr = p; }

// FUNCTION: SpinTires.exe 0x008e1630 ?Assign_8e1630@RefHolder22@exe_an@@QAEXPAURef5953@2@@Z
// RELOC: 0x0f REL32 ?AddRef@Ref5953@exe_an@@QAEXXZ
// RELOC: 0x1a REL32 ?Release@Ref5953@exe_an@@QAEXXZ
void RefHolder22::Assign_8e1630(Ref5953* p) { if (p) p->AddRef(); if (m_ptr) m_ptr->Release(); m_ptr = p; }

// FUNCTION: SpinTires.exe 0x008f48e0 ?Assign_8f48e0@RefHolder22@exe_an@@QAEXPAURef5953@2@@Z
// RELOC: 0x0f REL32 ?AddRef@Ref5953@exe_an@@QAEXXZ
// RELOC: 0x1a REL32 ?Release@Ref5953@exe_an@@QAEXXZ
void RefHolder22::Assign_8f48e0(Ref5953* p) { if (p) p->AddRef(); if (m_ptr) m_ptr->Release(); m_ptr = p; }

// FUNCTION: SpinTires.exe 0x008fc8a0 ?Assign_8fc8a0@RefHolder22@exe_an@@QAEXPAURef5953@2@@Z
// RELOC: 0x0f REL32 ?AddRef@Ref5953@exe_an@@QAEXXZ
// RELOC: 0x1a REL32 ?Release@Ref5953@exe_an@@QAEXXZ
void RefHolder22::Assign_8fc8a0(Ref5953* p) { if (p) p->AddRef(); if (m_ptr) m_ptr->Release(); m_ptr = p; }

// Capacity-rounding forwarders (double-and-clamp, then tail call).
extern "C" s32 FUN_008f00a0(s32 a, s32 cap);
extern "C" s32 FUN_008f5060(s32 a, s32 cap);
extern "C" s32 FUN_008f5360(s32 a, s32 cap);
extern "C" s32 FUN_008f5440(s32 a, s32 cap);
template<s32 (*TAIL)(s32, s32)> __forceinline s32 RoundCap31(s32 a, s32 n) {
    s32 x = n * 2;
    s32 cap = 8;
    if (cap < x) {
        do { cap *= 2; } while (cap < x);
    }
    return TAIL(a, cap);
}

// FUNCTION: SpinTires.exe 0x008f0440 ?RoundCap_8f0440@exe_an@@YAHHH@Z
// RELOC: 0x1b REL32 _FUN_008f00a0
s32 RoundCap_8f0440(s32 a, s32 n) { return RoundCap31<FUN_008f00a0>(a, n); }

// FUNCTION: SpinTires.exe 0x008f57e0 ?RoundCap_8f57e0@exe_an@@YAHHH@Z
// RELOC: 0x1b REL32 _FUN_008f5060
s32 RoundCap_8f57e0(s32 a, s32 n) { return RoundCap31<FUN_008f5060>(a, n); }

// FUNCTION: SpinTires.exe 0x008f5850 ?RoundCap_8f5850@exe_an@@YAHHH@Z
// RELOC: 0x1b REL32 _FUN_008f5360
s32 RoundCap_8f5850(s32 a, s32 n) { return RoundCap31<FUN_008f5360>(a, n); }

// FUNCTION: SpinTires.exe 0x008f5890 ?RoundCap_8f5890@exe_an@@YAHHH@Z
// RELOC: 0x1b REL32 _FUN_008f5440
s32 RoundCap_8f5890(s32 a, s32 n) { return RoundCap31<FUN_008f5440>(a, n); }

// Buffer-destructor family.
template<u32 VT> void Dtor72Destroy(Dtor72* self) {
    self->m_vtable = VT;
    Allocator* a = self->m_18->m_alloc;
    s32 n = self->m_14;
    self->m_10 = 0;
    if ((n & 0x80000000) == 0)
        a->m_vtable->m_free(a, self->m_c, (n & 0x3fffffff) * 4);
    self->m_c = 0;
    self->m_14 = (s32)0x80000000;
    self->m_vtable = 0x00c164fc;
}

// FUNCTION: SpinTires.exe 0x008ff520 ?Destroy_8ff520@Dtor72@exe_an@@QAEXXZ
void Dtor72::Destroy_8ff520() { Dtor72Destroy<0x00c1799c>(this); }

// FUNCTION: SpinTires.exe 0x008ffb00 ?Destroy_8ffb00@Dtor72@exe_an@@QAEXXZ
void Dtor72::Destroy_8ffb00() { Dtor72Destroy<0x00c17b7c>(this); }

// FUNCTION: SpinTires.exe 0x008ffbf0 ?Destroy_8ffbf0@Dtor72@exe_an@@QAEXXZ
void Dtor72::Destroy_8ffbf0() { Dtor72Destroy<0x00c17c1c>(this); }

// FUNCTION: SpinTires.exe 0x008ffce0 ?Destroy_8ffce0@Dtor72@exe_an@@QAEXXZ
void Dtor72::Destroy_8ffce0() { Dtor72Destroy<0x00c17cbc>(this); }

// FUNCTION: SpinTires.exe 0x008ffdd0 ?Destroy_8ffdd0@Dtor72@exe_an@@QAEXXZ
void Dtor72::Destroy_8ffdd0() { Dtor72Destroy<0x00c17d5c>(this); }

// ---------------------------------------------------------------------------
// Third-pass coverage: compact stdcall/thiscall leaf families.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008e1040 ?ZeroOut_8e1040@exe_an@@YGXPAH@Z size=13
void __stdcall ZeroOut_8e1040(s32* p) { *p = 0; }

struct MaskView {
    s32 m_val;      // +0x00
    bool TestMask_8e1480(s32 a) const;
};
DECOMP_OFFSET_ASSERT(MaskView, m_val, 0x00);

// FUNCTION: SpinTires.exe 0x008e1480 ?TestMask_8e1480@MaskView@exe_an@@QBE_NH@Z
bool MaskView::TestMask_8e1480(s32 a) const { return (m_val & a) == a; }

struct Flag9View {
    u8 m_pad[0x1c]; // +0x00..+0x1b
    s32 m_1c;       // +0x1c
    s32 Flag9Size_8e1f70() const;
};
DECOMP_OFFSET_ASSERT(Flag9View, m_1c, 0x1c);

// FUNCTION: SpinTires.exe 0x008e1f70 ?Flag9Size_8e1f70@Flag9View@exe_an@@QBEHXZ
s32 Flag9View::Flag9Size_8e1f70() const { return m_1c == 9 ? 8 : 4; }

struct StrideView {
    u8 m_pad[0x10]; // +0x00..+0x0f
    s32 m_10;       // +0x10
    s32 m_14;       // +0x14
    s32 m_18;       // +0x18
    s32 Offset_8e25b0(s32 k) const;
};
DECOMP_OFFSET_ASSERT(StrideView, m_10, 0x10);
DECOMP_OFFSET_ASSERT(StrideView, m_18, 0x18);

// FUNCTION: SpinTires.exe 0x008e25b0 ?Offset_8e25b0@StrideView@exe_an@@QBEHH@Z
s32 StrideView::Offset_8e25b0(s32 k) const { return m_18 * k + m_10; }

struct Span2 {
    s32 m_0;        // +0x00
    s32 m_4;        // +0x04
    void SetSpan_8e8170(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(Span2, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Span2, m_4, 0x04);

// FUNCTION: SpinTires.exe 0x008e8170 ?SetSpan_8e8170@Span2@exe_an@@QAEXHH@Z
void Span2::SetSpan_8e8170(s32 a, s32 b) { s32* p = &m_0; p[0] = a; p[1] = a + b; }

// FUNCTION: SpinTires.exe 0x008ec8b0 ?Size48Ptr_8ec8b0@exe_an@@YAIPAUCount48@1@@Z
struct Count48 { s32 m_0; s32 m_4; };
DECOMP_OFFSET_ASSERT(Count48, m_4, 0x04);
u32 __cdecl Size48Ptr_8ec8b0(Count48* p) { return p->m_4 * 48; }

// FUNCTION: SpinTires.exe 0x008fae40 ?SetOne_8fae40@exe_an@@YGXPAH@Z size=13
void __stdcall SetOne_8fae40(s32* p) { *p = 1; }

struct Inner14 {
    u8 m_pad[0x14]; // +0x00..+0x13
    s32 m_14;       // +0x14
};
DECOMP_OFFSET_ASSERT(Inner14, m_14, 0x14);

struct Outer14 {
    Inner14* m_0;   // +0x00
};
DECOMP_OFFSET_ASSERT(Outer14, m_0, 0x00);

// FUNCTION: SpinTires.exe 0x008fae20 ?SetInner14_8fae20@exe_an@@YGXPAUOuter14@1@H@Z
void __stdcall SetInner14_8fae20(Outer14* p, s32 v) { p->m_0->m_14 = v; }

struct Out2 {
    void* m_0;      // +0x00
    s32 m_4;        // +0x04
};
DECOMP_OFFSET_ASSERT(Out2, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Out2, m_4, 0x04);

struct SelfOut {
    void StoreSelf_8fd3a0(Out2* out);
};

// FUNCTION: SpinTires.exe 0x008fd3a0 ?StoreSelf_8fd3a0@SelfOut@exe_an@@QAEXPAUOut2@2@@Z
void SelfOut::StoreSelf_8fd3a0(Out2* out) { out->m_0 = this; out->m_4 = 0; }

struct Out4 {
    s32 m_0;        // +0x00
    s32 m_4;        // +0x04
    s32 m_8;        // +0x08
    s32 m_c;        // +0x0c
};
DECOMP_OFFSET_ASSERT(Out4, m_c, 0x0c);

struct SrcOut {
    s32 m_0;        // +0x00
    u8 m_pad[0xc];  // +0x04..+0x0f
    s32 m_10;       // +0x10
    s32 m_14;       // +0x14
};
DECOMP_OFFSET_ASSERT(SrcOut, m_10, 0x10);
DECOMP_OFFSET_ASSERT(SrcOut, m_14, 0x14);

// FUNCTION: SpinTires.exe 0x008fd3d0 ?CopySrcOut_8fd3d0@exe_an@@YGXPAUSrcOut@1@PAUOut4@1@@Z
void __stdcall CopySrcOut_8fd3d0(SrcOut* src, Out4* out) {
    out->m_0 = src->m_0;
    out->m_4 = 0;
    out->m_8 = src->m_10;
    out->m_c = src->m_14;
}

struct Less14 {
    u8 m_pad[0x14]; // +0x00..+0x13
    s32 m_14;       // +0x14
    bool Less14_8fd480(s32 a) const;
};
DECOMP_OFFSET_ASSERT(Less14, m_14, 0x14);

// FUNCTION: SpinTires.exe 0x008fd480 ?Less14_8fd480@Less14@exe_an@@QBE_NH@Z
bool Less14::Less14_8fd480(s32 a) const { return a < m_14; }

struct Out2Self;
struct Elem16At {
    s32 m_0;        // +0x00
    u8 m_pad[0xc];  // +0x04..+0x0f
};
DECOMP_SIZE_ASSERT(Elem16At, 16);

struct Ptr16 {
    u8 m_pad[0x10]; // +0x00..+0x0f
    Elem16At* m_10; // +0x10
    s32 At16_8fd490(s32 i) const;
    void At16Out_8fd4a0(Out2Self* out, s32 i);
};
DECOMP_OFFSET_ASSERT(Ptr16, m_10, 0x10);

// FUNCTION: SpinTires.exe 0x008fd490 ?At16_8fd490@Ptr16@exe_an@@QBEHH@Z
s32 Ptr16::At16_8fd490(s32 i) const { return m_10[i].m_0; }

struct Out2Self {
    void* m_0;      // +0x00
    s32 m_4;        // +0x04
};

// FUNCTION: SpinTires.exe 0x008fd4a0 ?At16Out_8fd4a0@Ptr16@exe_an@@QAEXPAUOut2Self@2@H@Z
void Ptr16::At16Out_8fd4a0(Out2Self* out, s32 i) {
    out->m_0 = this;
    out->m_4 = m_10[i].m_0;
}

struct Flag10 {
    u8 m_pad[0x10]; // +0x00..+0x0f
    s32 m_10;       // +0x10
    s32 Flag10Size_8fd550() const;
};
DECOMP_OFFSET_ASSERT(Flag10, m_10, 0x10);

// FUNCTION: SpinTires.exe 0x008fd550 ?Flag10Size_8fd550@Flag10@exe_an@@QBEHXZ
s32 Flag10::Flag10Size_8fd550() const { return m_10 != 0 ? 8 : 4; }

struct Float10 {
    u8 m_pad[0x10]; // +0x00..+0x0f
    float* m_10;    // +0x10
    float GetFloat_8fdbe0(s32 i) const;
    void SetFloat_8fdbf0(s32 i, float v);
};
DECOMP_OFFSET_ASSERT(Float10, m_10, 0x10);

// FUNCTION: SpinTires.exe 0x008fdbe0 ?GetFloat_8fdbe0@Float10@exe_an@@QBEMH@Z
float Float10::GetFloat_8fdbe0(s32 i) const { return m_10[i]; }

// FUNCTION: SpinTires.exe 0x008fdbf0 ?SetFloat_8fdbf0@Float10@exe_an@@QAEXHM@Z
void Float10::SetFloat_8fdbf0(s32 i, float v) { m_10[i] = v; }

struct Out5 {
    s32 m_0;        // +0x00
    s32 m_4;        // +0x04
    s32 m_8;        // +0x08
    s32 m_c;        // +0x0c
    s32 m_10;       // +0x10
};
DECOMP_OFFSET_ASSERT(Out5, m_10, 0x10);

struct Ptr14 {
    u8 m_pad[0x10]; // +0x00..+0x0f
    s32 m_10;       // +0x10
    s32 m_14;       // +0x14
    s32 InitOut5_8fdc80(Out5* out);
};
DECOMP_OFFSET_ASSERT(Ptr14, m_14, 0x14);

// FUNCTION: SpinTires.exe 0x008fdc80 ?InitOut5_8fdc80@Ptr14@exe_an@@QAEHPAUOut5@2@@Z
s32 Ptr14::InitOut5_8fdc80(Out5* out) {
    out->m_8 = m_10;
    out->m_c = m_14;
    out->m_10 = 4;
    out->m_4 = 1;
    out->m_0 = 0xb;
    return 0;
}

// ---------------------------------------------------------------------------
// Third-pass coverage: repeated dispatch/forwarder template families.
// ---------------------------------------------------------------------------

template<int SLOT> struct VJInner;
template<int SLOT> struct VJVtbl {
    u8 m_pad[SLOT];
    void (__thiscall *m_fn)(VJInner<SLOT>* self);
};
template<int SLOT> struct VJInner {
    VJVtbl<SLOT>* m_vt;  // +0x00
    void Call();
};
template<int SLOT> void VJInner<SLOT>::Call() { m_vt->m_fn(this); }

template<int OFF, int SLOT> struct VJOuter {
    u8 m_pad[OFF];
    VJInner<SLOT>* m_inner;
    void Dispatch();
};
template<int OFF, int SLOT> void VJOuter<OFF, SLOT>::Dispatch() { m_inner->Call(); }

struct VJ_8f69f0 { VJInner<0x70>* m_inner; int Dispatch_8f69f0(); };
struct VJ_8f6a60 { VJInner<0x70>* m_inner; int Dispatch_8f6a60(); };
struct VJ_8f6a70 { VJInner<0x20>* m_inner; int Dispatch_8f6a70(); };
struct VJ_8f6a40 { VJInner<0x8c>* m_inner; int Dispatch_8f6a40(); };
struct VJ_8f6a50 { VJInner<0x80>* m_inner; int Dispatch_8f6a50(); };

// FUNCTION: SpinTires.exe 0x008f69f0 ?Dispatch_8f69f0@VJ_8f69f0@exe_an@@QAEHXZ
int VJ_8f69f0::Dispatch_8f69f0() {
    typedef int (__thiscall *Fn)(VJInner<0x70>*);
    void** const vt = *reinterpret_cast<void***>(m_inner);
    Fn fn = (Fn)vt[0x70 / 4];
    return fn(m_inner);
}
// FUNCTION: SpinTires.exe 0x008f6a60 ?Dispatch_8f6a60@VJ_8f6a60@exe_an@@QAEHXZ
int VJ_8f6a60::Dispatch_8f6a60() {
    typedef int (__thiscall *Fn)(VJInner<0x70>*);
    void** const vt = *reinterpret_cast<void***>(m_inner);
    Fn fn = (Fn)vt[0x70 / 4];
    return fn(m_inner);
}
// FUNCTION: SpinTires.exe 0x008f6a70 ?Dispatch_8f6a70@VJ_8f6a70@exe_an@@QAEHXZ
int VJ_8f6a70::Dispatch_8f6a70() {
    typedef int (__thiscall *Fn)(VJInner<0x20>*);
    void** const vt = *reinterpret_cast<void***>(m_inner);
    Fn fn = (Fn)vt[0x20 / 4];
    return fn(m_inner);
}
// Int-returning __thiscall slot dispatch forces the target's `jmp eax`
// tail-call (void-returning `m_inner->Call()` gave `mov edx; jmp edx`).
// FUNCTION: SpinTires.exe 0x008f6a40 ?Dispatch_8f6a40@VJ_8f6a40@exe_an@@QAEHXZ
int VJ_8f6a40::Dispatch_8f6a40() {
    typedef int (__thiscall *Fn)(VJInner<0x8c>*);
    void** const vt = *reinterpret_cast<void***>(m_inner);
    Fn fn = (Fn)vt[0x8c / 4];
    return fn(m_inner);
}
// FUNCTION: SpinTires.exe 0x008f6a50 ?Dispatch_8f6a50@VJ_8f6a50@exe_an@@QAEHXZ
int VJ_8f6a50::Dispatch_8f6a50() {
    typedef int (__thiscall *Fn)(VJInner<0x80>*);
    void** const vt = *reinterpret_cast<void***>(m_inner);
    Fn fn = (Fn)vt[0x80 / 4];
    return fn(m_inner);
}

// Global allocator-pinned thunk family.
extern "C" void __stdcall FUN_008ef920(void* p);
extern "C" void __stdcall FUN_008f4450(void* p);
extern "C" void __stdcall FUN_008f4860(void* p);
extern "C" void __stdcall FUN_008f5160(void* p);
extern "C" void __stdcall FUN_008f0440(void* g, s32 a);
extern "C" void __stdcall FUN_008f57e0(void* g, s32 a);
extern "C" void __stdcall FUN_008f5890(void* g, s32 a);
extern "C" void __stdcall FUN_008f5850(void* g, s32 a);

// FUNCTION: SpinTires.exe 0x008eff40 ?Thunk_8eff40@exe_an@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_AN_Allocc9d034
// RELOC: 0x6 REL32 _FUN_008ef920@4
void Thunk_8eff40() { FUN_008ef920(&g_AN_Allocc9d034); }

// FUNCTION: SpinTires.exe 0x008f4e60 ?Thunk_8f4e60@exe_an@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_AN_Allocc9d034
// RELOC: 0x6 REL32 _FUN_008f4450@4
void Thunk_8f4e60() { FUN_008f4450(&g_AN_Allocc9d034); }

// FUNCTION: SpinTires.exe 0x008f4f40 ?Thunk_8f4f40@exe_an@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_AN_Allocc9d034
// RELOC: 0x6 REL32 _FUN_008f4860@4
void Thunk_8f4f40() { FUN_008f4860(&g_AN_Allocc9d034); }

// FUNCTION: SpinTires.exe 0x008f56d0 ?Thunk_8f56d0@exe_an@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_AN_Allocc9d034
// RELOC: 0x6 REL32 _FUN_008f5160@4
void Thunk_8f56d0() { FUN_008f5160(&g_AN_Allocc9d034); }

// FUNCTION: SpinTires.exe 0x008f0b00 ?Fwd_8f0b00@exe_an@@YGXH@Z size=18
// RELOC: 0x6 DIR32 _g_AN_Allocc9d034
// RELOC: 0xb REL32 _FUN_008f0440@8
void __stdcall Fwd_8f0b00(s32 a) { FUN_008f0440(&g_AN_Allocc9d034, a); }

// FUNCTION: SpinTires.exe 0x008f5b80 ?Fwd_8f5b80@exe_an@@YGXH@Z size=18
// RELOC: 0x6 DIR32 _g_AN_Allocc9d034
// RELOC: 0xb REL32 _FUN_008f57e0@8
void __stdcall Fwd_8f5b80(s32 a) { FUN_008f57e0(&g_AN_Allocc9d034, a); }

// FUNCTION: SpinTires.exe 0x008f5c10 ?Fwd_8f5c10@exe_an@@YGXH@Z size=18
// RELOC: 0x6 DIR32 _g_AN_Allocc9d034
// RELOC: 0xb REL32 _FUN_008f5890@8
void __stdcall Fwd_8f5c10(s32 a) { FUN_008f5890(&g_AN_Allocc9d034, a); }

// FUNCTION: SpinTires.exe 0x008f5c30 ?Fwd_8f5c30@exe_an@@YGXH@Z size=18
// RELOC: 0x6 DIR32 _g_AN_Allocc9d034
// RELOC: 0xb REL32 _FUN_008f5850@8
void __stdcall Fwd_8f5c30(s32 a) { FUN_008f5850(&g_AN_Allocc9d034, a); }

// Two-argument thiscall forwarding family.
struct ChainTarget_008ef9b0 { s32 Call_008ef9b0(s32 a, s32 b); };
struct ChainTarget_008f0050 { s32 Call_008f0050(s32 a, s32 b); };
struct ChainTarget_008f44d0 { s32 Call_008f44d0(s32 a, s32 b); };
struct ChainTarget_008f5010 { s32 Call_008f5010(s32 a, s32 b); };

struct Chain {
    Chain* Fwd_8f0050(s32 a, s32 b);
    Chain* Fwd_8f02f0(s32 a, s32 b);
    Chain* Fwd_8f5010(s32 a, s32 b);
    Chain* Fwd_8f56b0(s32 a, s32 b);
};

// FUNCTION: SpinTires.exe 0x008f0050 ?Fwd_8f0050@Chain@exe_an@@QAEPAU12@HH@Z size=26
// RELOC: 0x10 REL32 ?Call_008ef9b0@ChainTarget_008ef9b0@exe_an@@QAEHHH@Z
Chain* Chain::Fwd_8f0050(s32 a, s32 b) {
    ((ChainTarget_008ef9b0*)this)->Call_008ef9b0(a, b);
    return this;
}

// FUNCTION: SpinTires.exe 0x008f02f0 ?Fwd_8f02f0@Chain@exe_an@@QAEPAU12@HH@Z size=26
// RELOC: 0x10 REL32 ?Call_008f0050@ChainTarget_008f0050@exe_an@@QAEHHH@Z
Chain* Chain::Fwd_8f02f0(s32 a, s32 b) {
    ((ChainTarget_008f0050*)this)->Call_008f0050(a, b);
    return this;
}

// FUNCTION: SpinTires.exe 0x008f5010 ?Fwd_8f5010@Chain@exe_an@@QAEPAU12@HH@Z size=26
// RELOC: 0x10 REL32 ?Call_008f44d0@ChainTarget_008f44d0@exe_an@@QAEHHH@Z
Chain* Chain::Fwd_8f5010(s32 a, s32 b) {
    ((ChainTarget_008f44d0*)this)->Call_008f44d0(a, b);
    return this;
}

// FUNCTION: SpinTires.exe 0x008f56b0 ?Fwd_8f56b0@Chain@exe_an@@QAEPAU12@HH@Z size=26
// RELOC: 0x10 REL32 ?Call_008f5010@ChainTarget_008f5010@exe_an@@QAEHHH@Z
Chain* Chain::Fwd_8f56b0(s32 a, s32 b) {
    ((ChainTarget_008f5010*)this)->Call_008f5010(a, b);
    return this;
}

// Guarded free-tail family.
extern "C" void __stdcall FUN_005bf2e0(void* g);
struct EmptyTail { void FUN_005bed80(); };

struct GuardTail {
    void Call_8ee6d0();
    void Call_8f6f40();
    void Call_8fdfe0();
    void Call_8fe000();
    void Call_8fe020();
};


// Sentinel fill family.
struct FillSentinel {
    s32* m_0;       // +0x00
    u32 m_4;        // +0x04
    s32 m_8;        // +0x08
    template<int STRIDE> void Fill();
    void Fill_8ef8f0();
    void Fill_8f4420();
    void Fill_8f4830();
    void Fill_8f4c30();
};
DECOMP_OFFSET_ASSERT(FillSentinel, m_8, 0x08);

template<int STRIDE> void FillSentinel::Fill() {
    s32 i = 0;
    s32 n = m_8 + 1;
    if (n > 0) {
        do {
            m_0[i * (STRIDE / 4)] = -1;
            ++i;
        } while (--n);
    }
    m_4 &= 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x008ef8f0 ?Fill_8ef8f0@FillSentinel@exe_an@@QAEXXZ
void FillSentinel::Fill_8ef8f0() { Fill<12>(); }
// FUNCTION: SpinTires.exe 0x008f4420 ?Fill_8f4420@FillSentinel@exe_an@@QAEXXZ
void FillSentinel::Fill_8f4420() { Fill<16>(); }
// FUNCTION: SpinTires.exe 0x008f4830 ?Fill_8f4830@FillSentinel@exe_an@@QAEXXZ
void FillSentinel::Fill_8f4830() { Fill<24>(); }
// FUNCTION: SpinTires.exe 0x008f4c30 ?Fill_8f4c30@FillSentinel@exe_an@@QAEXXZ
void FillSentinel::Fill_8f4c30() { Fill<12>(); }


// FUNCTION: SpinTires.exe 0x008ee6d0 ?Call_8ee6d0@GuardTail@exe_an@@QAEXXZ size=21
// RELOC: 0x2 DIR32 _g_AN_Allocc9d034
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 ?FUN_005bed80@EmptyTail@exe_an@@QAEXXZ
void GuardTail::Call_8ee6d0() { FUN_005bf2e0(&g_AN_Allocc9d034); ((EmptyTail*)this)->FUN_005bed80(); }

// FUNCTION: SpinTires.exe 0x008f6f40 ?Call_8f6f40@GuardTail@exe_an@@QAEXXZ size=21
// RELOC: 0x2 DIR32 _g_AN_Allocc9d034
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 ?FUN_005bed80@EmptyTail@exe_an@@QAEXXZ
void GuardTail::Call_8f6f40() { FUN_005bf2e0(&g_AN_Allocc9d034); ((EmptyTail*)this)->FUN_005bed80(); }

// FUNCTION: SpinTires.exe 0x008fdfe0 ?Call_8fdfe0@GuardTail@exe_an@@QAEXXZ size=21
// RELOC: 0x2 DIR32 _g_AN_Allocc9d034
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 ?FUN_005bed80@EmptyTail@exe_an@@QAEXXZ
void GuardTail::Call_8fdfe0() { FUN_005bf2e0(&g_AN_Allocc9d034); ((EmptyTail*)this)->FUN_005bed80(); }

// FUNCTION: SpinTires.exe 0x008fe000 ?Call_8fe000@GuardTail@exe_an@@QAEXXZ size=21
// RELOC: 0x2 DIR32 _g_AN_Allocc9d034
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 ?FUN_005bed80@EmptyTail@exe_an@@QAEXXZ
void GuardTail::Call_8fe000() { FUN_005bf2e0(&g_AN_Allocc9d034); ((EmptyTail*)this)->FUN_005bed80(); }

// FUNCTION: SpinTires.exe 0x008fe020 ?Call_8fe020@GuardTail@exe_an@@QAEXXZ size=21
// RELOC: 0x2 DIR32 _g_AN_Allocc9d034
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 ?FUN_005bed80@EmptyTail@exe_an@@QAEXXZ
void GuardTail::Call_8fe020() { FUN_005bf2e0(&g_AN_Allocc9d034); ((EmptyTail*)this)->FUN_005bed80(); }
// Eight-site boolean-init family.
struct Callee_5b80c0 { void* FUN_005b80c0(bool b); };
struct InitC0 {
    void* Init_8e14a0();
    void* Init_8e63d0();
    void* Init_8e6460();
    void* Init_8ea220();
    void* Init_8ec680();
    void* Init_8ee470();
    void* Init_8fc660();
    void* Init_8fc700();
};

// FUNCTION: SpinTires.exe 0x008e14a0 ?Init_8e14a0@InitC0@exe_an@@QAEPAXXZ size=24
// RELOC: 0xf REL32 ?FUN_005b80c0@Callee_5b80c0@exe_an@@QAEPAX_N@Z
__forceinline void SetFalseFlag(bool* p) { *p = false; }
void* InitC0::Init_8e14a0() {
    bool b;
    SetFalseFlag(&b);
    ((Callee_5b80c0*)this)->FUN_005b80c0(b);
    return this;
}

// FUNCTION: SpinTires.exe 0x008e63d0 ?Init_8e63d0@InitC0@exe_an@@QAEPAXXZ size=24
// RELOC: 0xf REL32 ?FUN_005b80c0@Callee_5b80c0@exe_an@@QAEPAX_N@Z
void* InitC0::Init_8e63d0() {
    bool b = false;
    ((Callee_5b80c0*)this)->FUN_005b80c0(b);
    return this;
}

// FUNCTION: SpinTires.exe 0x008e6460 ?Init_8e6460@InitC0@exe_an@@QAEPAXXZ size=24
// RELOC: 0xf REL32 ?FUN_005b80c0@Callee_5b80c0@exe_an@@QAEPAX_N@Z
void* InitC0::Init_8e6460() {
    bool b = false;
    ((Callee_5b80c0*)this)->FUN_005b80c0(b);
    return this;
}

// FUNCTION: SpinTires.exe 0x008ea220 ?Init_8ea220@InitC0@exe_an@@QAEPAXXZ size=24
// RELOC: 0xf REL32 ?FUN_005b80c0@Callee_5b80c0@exe_an@@QAEPAX_N@Z
void* InitC0::Init_8ea220() {
    bool b = false;
    ((Callee_5b80c0*)this)->FUN_005b80c0(b);
    return this;
}

// FUNCTION: SpinTires.exe 0x008ec680 ?Init_8ec680@InitC0@exe_an@@QAEPAXXZ size=24
// RELOC: 0xf REL32 ?FUN_005b80c0@Callee_5b80c0@exe_an@@QAEPAX_N@Z
void* InitC0::Init_8ec680() {
    bool b = false;
    ((Callee_5b80c0*)this)->FUN_005b80c0(b);
    return this;
}

// FUNCTION: SpinTires.exe 0x008ee470 ?Init_8ee470@InitC0@exe_an@@QAEPAXXZ size=24
// RELOC: 0xf REL32 ?FUN_005b80c0@Callee_5b80c0@exe_an@@QAEPAX_N@Z
void* InitC0::Init_8ee470() {
    bool b = false;
    ((Callee_5b80c0*)this)->FUN_005b80c0(b);
    return this;
}

// FUNCTION: SpinTires.exe 0x008fc660 ?Init_8fc660@InitC0@exe_an@@QAEPAXXZ size=24
// RELOC: 0xf REL32 ?FUN_005b80c0@Callee_5b80c0@exe_an@@QAEPAX_N@Z
void* InitC0::Init_8fc660() {
    bool b = false;
    ((Callee_5b80c0*)this)->FUN_005b80c0(b);
    return this;
}

// FUNCTION: SpinTires.exe 0x008fc700 ?Init_8fc700@InitC0@exe_an@@QAEPAXXZ size=24
// RELOC: 0xf REL32 ?FUN_005b80c0@Callee_5b80c0@exe_an@@QAEPAX_N@Z
void* InitC0::Init_8fc700() {
    bool b = false;
    ((Callee_5b80c0*)this)->FUN_005b80c0(b);
    return this;
}

extern "C" void __stdcall FUN_008ef600(void* g, s32 a, s32 b, s32 c);
// FUNCTION: SpinTires.exe 0x008eff50 ?Fwd_8eff50@exe_an@@YGXHHH@Z size=28
// RELOC: 0x10 DIR32 _g_AN_Allocc9d034
// RELOC: 0x15 REL32 _FUN_008ef600@16
void __stdcall Fwd_8eff50(s32 a, s32 b, s32 c) { FUN_008ef600(&g_AN_Allocc9d034, a, b, c); }

extern "C" void __stdcall FUN_008f03b0(void* g, s32 a, s32 b, s32 c);
// FUNCTION: SpinTires.exe 0x008f0ae0 ?Fwd_8f0ae0@exe_an@@YGXHHH@Z size=28
// RELOC: 0x10 DIR32 _g_AN_Allocc9d034
// RELOC: 0x15 REL32 _FUN_008f03b0@16
void __stdcall Fwd_8f0ae0(s32 a, s32 b, s32 c) { FUN_008f03b0(&g_AN_Allocc9d034, a, b, c); }

extern "C" void __stdcall FUN_008f49f0(void* g, s32 a, s32 b, s32 c);
// FUNCTION: SpinTires.exe 0x008f5240 ?Fwd_8f5240@exe_an@@YGXHHH@Z size=28
// RELOC: 0x10 DIR32 _g_AN_Allocc9d034
// RELOC: 0x15 REL32 _FUN_008f49f0@16
void __stdcall Fwd_8f5240(s32 a, s32 b, s32 c) { FUN_008f49f0(&g_AN_Allocc9d034, a, b, c); }

extern "C" void __stdcall FUN_008f0350(void* g, s32 a, s32 b, s32 c, s32 d);
// FUNCTION: SpinTires.exe 0x008f0ab0 ?Fwd_8f0ab0@exe_an@@YGXHHHH@Z size=33
// RELOC: 0x15 DIR32 _g_AN_Allocc9d034
// RELOC: 0x1a REL32 _FUN_008f0350@20
void __stdcall Fwd_8f0ab0(s32 a, s32 b, s32 c, s32 d) { FUN_008f0350(&g_AN_Allocc9d034, a, b, c, d); }

extern "C" void __stdcall FUN_008f4110(void* g, s32 a, s32 b, s32 c, s32 d);
// FUNCTION: SpinTires.exe 0x008f4e70 ?Fwd_8f4e70@exe_an@@YGXHHHH@Z size=33
// RELOC: 0x15 DIR32 _g_AN_Allocc9d034
// RELOC: 0x1a REL32 _FUN_008f4110@20
void __stdcall Fwd_8f4e70(s32 a, s32 b, s32 c, s32 d) { FUN_008f4110(&g_AN_Allocc9d034, a, b, c, d); }

extern "C" void __stdcall FUN_008f5750(void* g, s32 a, s32 b, s32 c, s32 d);
// FUNCTION: SpinTires.exe 0x008f5b50 ?Fwd_8f5b50@exe_an@@YGXHHHH@Z size=33
// RELOC: 0x15 DIR32 _g_AN_Allocc9d034
// RELOC: 0x1a REL32 _FUN_008f5750@20
void __stdcall Fwd_8f5b50(s32 a, s32 b, s32 c, s32 d) { FUN_008f5750(&g_AN_Allocc9d034, a, b, c, d); }

// Vtable-dispatch wrapper families (1- and 2-argument).
template<int SLOT> struct D3Inner;
template<int SLOT> struct D2Inner;
template<int SLOT> struct D3Vtbl {
    u8 m_pad[SLOT];
    void (__thiscall *m_fn)(D3Inner<SLOT>* self, void* a, void* obj);
};
template<int SLOT> struct D3Inner { D3Vtbl<SLOT>* m_vt; };
struct W_8e8270 { D3Inner<0x5c>* m_inner; void* m_4; void Call_8e8270(void* p); };
struct W_8e8320 { D3Inner<0x60>* m_inner; void* m_4; void Call_8e8320(void* p); };
struct W_8fa5b0 { D3Inner<0x58>* m_inner; void* m_4; void Call_8fa5b0(void* p); };
// FUNCTION: SpinTires.exe 0x008e8270 ?Call_8e8270@W_8e8270@exe_an@@QAEXPAX@Z size=27
void W_8e8270::Call_8e8270(void* p) { D3Inner<0x5c>* inner = m_inner; void* obj = *(void**)p; inner->m_vt->m_fn(inner, m_4, obj); }
// FUNCTION: SpinTires.exe 0x008e8320 ?Call_8e8320@W_8e8320@exe_an@@QAEXPAX@Z size=27
void W_8e8320::Call_8e8320(void* p) { D3Inner<0x60>* inner = m_inner; void* obj = *(void**)p; inner->m_vt->m_fn(inner, m_4, obj); }
// FUNCTION: SpinTires.exe 0x008fa5b0 ?Call_8fa5b0@W_8fa5b0@exe_an@@QAEXPAX@Z size=27
void W_8fa5b0::Call_8fa5b0(void* p) { D3Inner<0x58>* inner = m_inner; void* obj = *(void**)p; inner->m_vt->m_fn(inner, m_4, obj); }

template<int SLOT> struct D2Vtbl {
    u8 m_pad[SLOT];
    void (__thiscall *m_fn)(D2Inner<SLOT>* self, void* a, s32 b, s32 c);
};
template<int SLOT> struct D2Inner { D2Vtbl<SLOT>* m_vt; };
struct W_8e82d0 { D2Inner<0x48>* m_inner; void* m_4; void Call_8e82d0(s32 a, s32 b); };
struct W_8f6a00 { D2Inner<0x40>* m_inner; void* m_4; void Call_8f6a00(s32 a, s32 b); };
struct W_8f6a20 { D2Inner<0x58>* m_inner; void* m_4; void Call_8f6a20(s32 a, s32 b); };
// FUNCTION: SpinTires.exe 0x008e82d0 ?Call_8e82d0@W_8e82d0@exe_an@@QAEXHH@Z size=30
void W_8e82d0::Call_8e82d0(s32 a, s32 b) { D2Inner<0x48>* inner = m_inner; inner->m_vt->m_fn(inner, m_4, a, b); }
// FUNCTION: SpinTires.exe 0x008f6a00 ?Call_8f6a00@W_8f6a00@exe_an@@QAEXHH@Z size=30
void W_8f6a00::Call_8f6a00(s32 a, s32 b) { D2Inner<0x40>* inner = m_inner; inner->m_vt->m_fn(inner, m_4, a, b); }
// FUNCTION: SpinTires.exe 0x008f6a20 ?Call_8f6a20@W_8f6a20@exe_an@@QAEXHH@Z size=30
void W_8f6a20::Call_8f6a20(s32 a, s32 b) { D2Inner<0x58>* inner = m_inner; inner->m_vt->m_fn(inner, m_4, a, b); }

// Bounded-lookup boolean family.
struct Callee_5bf0f0 { s32 FUN_005bf0f0(s32 a); };
struct Limit8 {
    s32 m_0;        // +0x00
    s32 m_4;        // +0x04
    s32 m_8;        // +0x08
    void* Check_8e73a0(bool* out, s32 a);
    void* Check_8ee880(bool* out, s32 a);
    void* Check_8ee8e0(bool* out, s32 a);
};
DECOMP_OFFSET_ASSERT(Limit8, m_8, 0x08);
template<int VA> bool Limit8_Check(Limit8* self, s32 a, bool* out) {
    s32 r = ((Callee_5bf0f0*)self)->FUN_005bf0f0(a);
    *out = (r <= self->m_8);
    return *out;
}

// FUNCTION: SpinTires.exe 0x008e73a0 ?Check_8e73a0@Limit8@exe_an@@QAEPAXPA_NH@Z size=29
// RELOC: 0x9 REL32 ?FUN_005bf0f0@Callee_5bf0f0@exe_an@@QAEHH@Z
void* Limit8::Check_8e73a0(bool* out, s32 a) { s32 r = ((Callee_5bf0f0*)this)->FUN_005bf0f0(a); *out = (r <= m_8); return out; }

// FUNCTION: SpinTires.exe 0x008ee880 ?Check_8ee880@Limit8@exe_an@@QAEPAXPA_NH@Z size=29
// RELOC: 0x9 REL32 ?FUN_005bf0f0@Callee_5bf0f0@exe_an@@QAEHH@Z
void* Limit8::Check_8ee880(bool* out, s32 a) { s32 r = ((Callee_5bf0f0*)this)->FUN_005bf0f0(a); *out = (r <= m_8); return out; }

// FUNCTION: SpinTires.exe 0x008ee8e0 ?Check_8ee8e0@Limit8@exe_an@@QAEPAXPA_NH@Z size=29
// RELOC: 0x9 REL32 ?FUN_005bf0f0@Callee_5bf0f0@exe_an@@QAEHH@Z
void* Limit8::Check_8ee8e0(bool* out, s32 a) { s32 r = ((Callee_5bf0f0*)this)->FUN_005bf0f0(a); *out = (r <= m_8); return out; }

// Capacity-growth request family (FUN_005973d0).
struct GrowHolder18 {
    u8 m_pad[0xc];  // +0x00..+0x0b
    s32 m_c;        // +0x0c
};
struct Grow51 {
    u8 m_pad[0xc];  // +0x00..+0x0b
    s32 m_c;        // +0x0c
    s32 m_10;       // +0x10
    u32 m_14;       // +0x14
    GrowHolder18* m_18; // +0x18
};
DECOMP_OFFSET_ASSERT(Grow51, m_18, 0x18);
DECOMP_OFFSET_ASSERT(Grow51, m_14, 0x14);

struct Grow51Site_8ffa60 { void Ensure_8ffa60(s32 n); };
struct Grow51Site_8ffb60 { void Ensure_8ffb60(s32 n); };
struct Grow51Site_8ffc50 { void Ensure_8ffc50(s32 n); };
struct Grow51Site_8ffd40 { void Ensure_8ffd40(s32 n); };
struct Grow51Site_8ffe30 { void Ensure_8ffe30(s32 n); };

template<int SZ> void Grow51_Ensure(Grow51* self, s32 n) {
    s32 n0 = n;
    GrowHolder18* h = self->m_18;
    s32* p = &self->m_c;
    s32 cap = (s32)(self->m_14 & 0x3fffffffu);
    if (cap < n0) {
        s32 want = cap * 2;
        if (n0 >= want) want = n0;
        FUN_005973d0((s32)h->m_c, (void*)p, want, SZ);
    }
}
template<int SZ> struct Grow51Site {
    u8 m_pad[0xc];
    void Ensure(s32 n) { Grow51_Ensure<SZ>((Grow51*)this, n); }
};

// FUNCTION: SpinTires.exe 0x008ffa60 ?Ensure_8ffa60@Grow51Site_8ffa60@exe_an@@QAEXH@Z size=51
// RELOC: 0x28 REL32 _FUN_005973d0
void Grow51Site_8ffa60::Ensure_8ffa60(s32 n) { Grow51_Ensure<1>((Grow51*)this, n); }

// FUNCTION: SpinTires.exe 0x008ffb60 ?Ensure_8ffb60@Grow51Site_8ffb60@exe_an@@QAEXH@Z size=51
// RELOC: 0x28 REL32 _FUN_005973d0
void Grow51Site_8ffb60::Ensure_8ffb60(s32 n) { Grow51_Ensure<4>((Grow51*)this, n); }

// FUNCTION: SpinTires.exe 0x008ffc50 ?Ensure_8ffc50@Grow51Site_8ffc50@exe_an@@QAEXH@Z size=51
// RELOC: 0x28 REL32 _FUN_005973d0
void Grow51Site_8ffc50::Ensure_8ffc50(s32 n) { Grow51_Ensure<4>((Grow51*)this, n); }

// FUNCTION: SpinTires.exe 0x008ffd40 ?Ensure_8ffd40@Grow51Site_8ffd40@exe_an@@QAEXH@Z size=51
// RELOC: 0x28 REL32 _FUN_005973d0
void Grow51Site_8ffd40::Ensure_8ffd40(s32 n) { Grow51_Ensure<4>((Grow51*)this, n); }

// FUNCTION: SpinTires.exe 0x008ffe30 ?Ensure_8ffe30@Grow51Site_8ffe30@exe_an@@QAEXH@Z size=51
// RELOC: 0x28 REL32 _FUN_005973d0
void Grow51Site_8ffe30::Ensure_8ffe30(s32 n) { Grow51_Ensure<4>((Grow51*)this, n); }

struct Callee_5bf530 { s32 FUN_005bf530(s32 a, s32 b); };
struct Limit8C {
    s32 m_0;        // +0x00
    s32 m_4;        // +0x04
    s32 m_8;        // +0x08
    void Check_8e7370(bool* out, s32 a, s32 b);
    void Check_8effc0(bool* out, s32 a, s32 b);
    void Check_8f4ef0(bool* out, s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(Limit8C, m_8, 0x08);

// FUNCTION: SpinTires.exe 0x008e7370 ?Check_8e7370@Limit8C@exe_an@@QAEXPA_NHH@Z size=36
// RELOC: 0x10 REL32 ?FUN_005bf530@Callee_5bf530@exe_an@@QAEHHH@Z
void Limit8C::Check_8e7370(bool* out, s32 a, s32 b) {
    s32 r = ((Callee_5bf530*)this)->FUN_005bf530(a, b);
    *out = (r <= m_8);
}
struct Callee_8ef6b0 { s32 FUN_008ef6b0(s32 a, s32 b); };

// FUNCTION: SpinTires.exe 0x008effc0 ?Check_8effc0@Limit8C@exe_an@@QAEXPA_NHH@Z size=36
// RELOC: 0x10 REL32 ?FUN_008ef6b0@Callee_8ef6b0@exe_an@@QAEHHH@Z
void Limit8C::Check_8effc0(bool* out, s32 a, s32 b) {
    s32 r = ((Callee_8ef6b0*)this)->FUN_008ef6b0(a, b);
    *out = (r <= m_8);
}
struct Callee_8f41c0 { s32 FUN_008f41c0(s32 a, s32 b); };

// FUNCTION: SpinTires.exe 0x008f4ef0 ?Check_8f4ef0@Limit8C@exe_an@@QAEXPA_NHH@Z size=36
// RELOC: 0x10 REL32 ?FUN_008f41c0@Callee_8f41c0@exe_an@@QAEHHH@Z
void Limit8C::Check_8f4ef0(bool* out, s32 a, s32 b) {
    s32 r = ((Callee_8f41c0*)this)->FUN_008f41c0(a, b);
    *out = (r <= m_8);
}

struct Init48 {
    s32 m_0;        // +0x00
    s32 m_4;        // +0x04
    s32 m_8;        // +0x08
    Init48* Init_8f12a0(s32 n);
    Init48* Init_8f5ff0(s32 n);
    Init48* Init_8f6020(s32 n);
};
DECOMP_OFFSET_ASSERT(Init48, m_8, 0x08);

// FUNCTION: SpinTires.exe 0x008f12a0 ?Init_8f12a0@Init48@exe_an@@QAEPAU12@H@Z size=48
// RELOC: 0x21 DIR32 _g_AN_Allocc9d034
// RELOC: 0x26 REL32 _FUN_008f0440@8
Init48* Init48::Init_8f12a0(s32 n) {
    m_0 = 0;
    m_4 = 0;
    m_8 = -1;
    if (n) FUN_008f0440(&g_AN_Allocc9d034, n);
    return this;
}

// FUNCTION: SpinTires.exe 0x008f5ff0 ?Init_8f5ff0@Init48@exe_an@@QAEPAU12@H@Z size=48
// RELOC: 0x21 DIR32 _g_AN_Allocc9d034
// RELOC: 0x26 REL32 _FUN_008f0440@8
Init48* Init48::Init_8f5ff0(s32 n) {
    m_0 = 0;
    m_4 = 0;
    m_8 = -1;
    if (n) FUN_008f0440(&g_AN_Allocc9d034, n);
    return this;
}

// FUNCTION: SpinTires.exe 0x008f6020 ?Init_8f6020@Init48@exe_an@@QAEPAU12@H@Z size=48
// RELOC: 0x21 DIR32 _g_AN_Allocc9d034
// RELOC: 0x26 REL32 _FUN_008f0440@8
Init48* Init48::Init_8f6020(s32 n) {
    m_0 = 0;
    m_4 = 0;
    m_8 = -1;
    if (n) FUN_008f0440(&g_AN_Allocc9d034, n);
    return this;
}

// Static-guard plus TLS-dispatch family.
struct TlsDispatchVtbl {
    void* m_0;      // +0x00
    void* m_4;      // +0x04
    void (__thiscall *m_fn)(void* self, void* arg, u16 tag);  // +0x08
};
DECOMP_OFFSET_ASSERT(TlsDispatchVtbl, m_fn, 0x08);

struct GuardTls {
    u8 m_pad[4];    // +0x00..+0x03
    u16 m_4;        // +0x04
        GuardTls* Call_8e3320(u8 flag);
    GuardTls* Call_8e8130(u8 flag);
    GuardTls* Call_8ecbc0(u8 flag);
    GuardTls* Call_8eed90(u8 flag);
    GuardTls* Call_8f3640(u8 flag);
};
DECOMP_OFFSET_ASSERT(GuardTls, m_4, 0x04);

extern "C" void __fastcall FUN_008e12b0(void* self);
extern "C" void __fastcall FUN_008e4000(void* self);
extern "C" void __fastcall FUN_008eb5d0(void* self);
extern "C" void __fastcall FUN_008edd30(void* self);
extern "C" void __fastcall FUN_008f35e0(void* self);

template<void (__fastcall *PREP)(void*)> GuardTls* GuardTls_Call(GuardTls* self, u8 flag) {
    PREP(self);
    if (flag & 1) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        ((TlsDispatchVtbl*)o->m_vtable)->m_fn(o, self, self->m_4);
    }
    return self;
}

// FUNCTION: SpinTires.exe 0x008e3320 ?Call_8e3320@GuardTls@exe_an@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_008e12b0@4
// RELOC: 0x10 DIR32 _g_AN_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
GuardTls* GuardTls::Call_8e3320(u8 flag) { return GuardTls_Call<FUN_008e12b0>(this, flag); }

// FUNCTION: SpinTires.exe 0x008e8130 ?Call_8e8130@GuardTls@exe_an@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_008e4000@4
// RELOC: 0x10 DIR32 _g_AN_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
GuardTls* GuardTls::Call_8e8130(u8 flag) { return GuardTls_Call<FUN_008e4000>(this, flag); }

// FUNCTION: SpinTires.exe 0x008ecbc0 ?Call_8ecbc0@GuardTls@exe_an@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_008eb5d0@4
// RELOC: 0x10 DIR32 _g_AN_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
GuardTls* GuardTls::Call_8ecbc0(u8 flag) { return GuardTls_Call<FUN_008eb5d0>(this, flag); }

// FUNCTION: SpinTires.exe 0x008eed90 ?Call_8eed90@GuardTls@exe_an@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_008edd30@4
// RELOC: 0x10 DIR32 _g_AN_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
GuardTls* GuardTls::Call_8eed90(u8 flag) { return GuardTls_Call<FUN_008edd30>(this, flag); }

// FUNCTION: SpinTires.exe 0x008f3640 ?Call_8f3640@GuardTls@exe_an@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_008f35e0@4
// RELOC: 0x10 DIR32 _g_AN_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
GuardTls* GuardTls::Call_8f3640(u8 flag) { return GuardTls_Call<FUN_008f35e0>(this, flag); }

// Vector push-back families (FUN_00597460 capacity check).
struct Pair8 { s32 m_0; s32 m_4; };
DECOMP_SIZE_ASSERT(Pair8, 8);
struct VecPushA {
    Pair8* m_0;     // +0x00
    s32 m_4;        // +0x04
    u32 m_8;        // +0x08
    void Push_8e3680(const Pair8* p);
    void Push_8ecf70(const Pair8* p);
    void Push_8ee8a0(const Pair8* p);
};
DECOMP_OFFSET_ASSERT(VecPushA, m_8, 0x08);
template<int OFF, int MODE> void VecPushA_Impl(void* self, const Pair8* p) {
    VecPushA* v = (VecPushA*)((char*)self - OFF);
    u32 cap = v->m_8 & 0x3fffffffu;
    if (v->m_4 == (s32)cap) {
        if (MODE == 0)
            FUN_00597460(&g_AN_Allocc9d034, v, 8);
        else
            FUN_00597460((void*)p, v, 8);
    }
    Pair8* dst = v->m_0 + v->m_4;
    dst->m_0 = p->m_0;
    dst->m_4 = p->m_4;
    v->m_4 += 1;
}

// FUNCTION: SpinTires.exe 0x008e3680 ?Push_8e3680@VecPushA@exe_an@@QAEXPBUPair8@2@@Z size=61
// RELOC: 0x14 DIR32 _g_AN_Allocc9d034
// RELOC: 0x19 REL32 _FUN_00597460
void VecPushA::Push_8e3680(const Pair8* p) { VecPushA_Impl<0, 0>(this, p); }

// FUNCTION: SpinTires.exe 0x008ecf70 ?Push_8ecf70@VecPushA@exe_an@@QAEXPBUPair8@2@@Z size=61
// RELOC: 0x14 DIR32 _g_AN_Allocc9d034
// RELOC: 0x19 REL32 _FUN_00597460
void VecPushA::Push_8ecf70(const Pair8* p) { VecPushA_Impl<0, 0>(this, p); }

// FUNCTION: SpinTires.exe 0x008ee8a0 ?Push_8ee8a0@VecPushA@exe_an@@QAEXPBUPair8@2@@Z size=61
// RELOC: 0x14 DIR32 _g_AN_Allocc9d034
// RELOC: 0x19 REL32 _FUN_00597460
void VecPushA::Push_8ee8a0(const Pair8* p) { VecPushA_Impl<0, 0>(this, p); }

// Type B: capacity check, caller-provided allocator pointer.
struct VecPushB {
    Pair8* m_0;     // +0x00
    s32 m_4;        // +0x04
    u32 m_8;        // +0x08
    void Push_8ea920(void* a, const Pair8* p);
    void Push_8f0460(void* a, const Pair8* p);
    void Push_8f32b0(void* a, const Pair8* p);
    void Push_8e3640(void* a, const Pair8* p);
};
DECOMP_OFFSET_ASSERT(VecPushB, m_8, 0x08);
template<int OFF> void VecPushB_Impl(void* self, void* a, const Pair8* p) {
    VecPushB* v = (VecPushB*)((char*)self - OFF);
    u32 cap = v->m_8 & 0x3fffffffu;
    if (v->m_4 == (s32)cap)
        FUN_00597460(a, v, 8);
    Pair8* dst = v->m_0 + v->m_4;
    if (dst) {
        dst->m_0 = p->m_0;
        dst->m_4 = p->m_4;
    }
    v->m_4 += 1;
}

// FUNCTION: SpinTires.exe 0x008ea920 ?Push_8ea920@VecPushB@exe_an@@QAEXPAXPBUPair8@2@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
void VecPushB::Push_8ea920(void* a, const Pair8* p) { VecPushB_Impl<0>(this, a, p); }

// FUNCTION: SpinTires.exe 0x008f0460 ?Push_8f0460@VecPushB@exe_an@@QAEXPAXPBUPair8@2@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
void VecPushB::Push_8f0460(void* a, const Pair8* p) { VecPushB_Impl<0>(this, a, p); }

// FUNCTION: SpinTires.exe 0x008f32b0 ?Push_8f32b0@VecPushB@exe_an@@QAEXPAXPBUPair8@2@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
void VecPushB::Push_8f32b0(void* a, const Pair8* p) { VecPushB_Impl<0>(this, a, p); }

// FUNCTION: SpinTires.exe 0x008e3640 ?Push_8e3640@VecPushB@exe_an@@QAEXPAXPBUPair8@2@@Z size=61
// RELOC: 0x19 REL32 _FUN_00597460
void VecPushB::Push_8e3640(void* a, const Pair8* p) {
    u32 cap = m_8 & 0x3fffffffu;
    if (m_4 == (s32)cap) FUN_00597460(a, this, 8);
    Pair8* dst = m_0 + m_4;
    dst->m_0 = p->m_0;
    dst->m_4 = p->m_4;
    m_4 += 1;
}

// Type C: embedded vector at +0x10, global allocator, pair passed as two scalars.
struct VecPushC {
    Pair8* m_0;     // +0x00 (relative to embedded vector at this+0x10)
    s32 m_4;        // +0x04
    u32 m_8;        // +0x08
    void Push_8eade0(s32 a, s32 b);
    void Push_8eae30(s32 a, s32 b);
    void Push_8f7c90(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(VecPushC, m_8, 0x08);
template<int OFF> void VecPushC_Impl(void* self, s32 a, s32 b) {
    VecPushC* v = (VecPushC*)((char*)self + OFF);
    u32 cap = v->m_8 & 0x3fffffffu;
    if (v->m_4 == (s32)cap)
        FUN_00597460(&g_AN_Allocc9d034, v, 8);
    Pair8* dst = v->m_0 + v->m_4;
    if (dst) {
        dst->m_0 = a;
        dst->m_4 = b;
    }
    v->m_4 += 1;
}

// FUNCTION: SpinTires.exe 0x008eade0 ?Push_8eade0@VecPushC@exe_an@@QAEXHH@Z size=65
// RELOC: 0x15 DIR32 _g_AN_Allocc9d034
// RELOC: 0x1a REL32 _FUN_00597460
void VecPushC::Push_8eade0(s32 a, s32 b) { VecPushC_Impl<0x10>(this, a, b); }

// FUNCTION: SpinTires.exe 0x008eae30 ?Push_8eae30@VecPushC@exe_an@@QAEXHH@Z size=65
// RELOC: 0x15 DIR32 _g_AN_Allocc9d034
// RELOC: 0x1a REL32 _FUN_00597460
void VecPushC::Push_8eae30(s32 a, s32 b) { VecPushC_Impl<0x04>(this, a, b); }

// FUNCTION: SpinTires.exe 0x008f7c90 ?Push_8f7c90@VecPushC@exe_an@@QAEXHH@Z size=65
// RELOC: 0x15 DIR32 _g_AN_Allocc9d034
// RELOC: 0x1a REL32 _FUN_00597460
void VecPushC::Push_8f7c90(s32 a, s32 b) { VecPushC_Impl<0x0c>(this, a, b); }

// Wrapper-to-vtable dispatch family.
template<int SLOT> struct WrapVtblI {
    u8 m_pad[SLOT];
    void (__thiscall *m_fn)(void* self, void* a, s32 b);
};
template<int SLOT> struct WrapVtblF {
    u8 m_pad[SLOT];
    void (__thiscall *m_fn)(void* self, void* a, float b);
};
template<int SLOT> struct WrapInnerI { WrapVtblI<SLOT>* m_vt; };
template<int SLOT> struct WrapInnerF { WrapVtblF<SLOT>* m_vt; };
struct W_8e8290 { WrapInnerI<0x44>* m_inner; void* m_4; void Call_8e8290(); };
struct W_8e8340 { WrapInnerI<0x60>* m_inner; void* m_4; void Call_8e8340(); };
struct W_8e82b0 { WrapInnerF<0x50>* m_inner; void* m_4; void Call_8e82b0(float a); };
struct W_8e8360 { WrapInnerF<0x40>* m_inner; void* m_4; void Call_8e8360(float a); };
DECOMP_OFFSET_ASSERT(W_8e8290, m_4, 0x04);

// FUNCTION: SpinTires.exe 0x008e8290 ?Call_8e8290@W_8e8290@exe_an@@QAEXXZ size=18
void W_8e8290::Call_8e8290() { WrapInnerI<0x44>* p = m_inner; p->m_vt->m_fn(p, m_4, 0); }
// FUNCTION: SpinTires.exe 0x008e8340 ?Call_8e8340@W_8e8340@exe_an@@QAEXXZ size=18
void W_8e8340::Call_8e8340() { WrapInnerI<0x60>* p = m_inner; p->m_vt->m_fn(p, m_4, 0); }
// FUNCTION: SpinTires.exe 0x008e82b0 ?Call_8e82b0@W_8e82b0@exe_an@@QAEXM@Z size=26
void W_8e82b0::Call_8e82b0(float a) { WrapInnerF<0x50>* p = m_inner; p->m_vt->m_fn(p, m_4, a); }
// FUNCTION: SpinTires.exe 0x008e8360 ?Call_8e8360@W_8e8360@exe_an@@QAEXM@Z size=26
void W_8e8360::Call_8e8360(float a) { WrapInnerF<0x40>* p = m_inner; p->m_vt->m_fn(p, m_4, a); }


// Compact stride-accessor leaves.
struct Pair8;
struct Stride12 {
    s32* m_0;       // +0x00
    void Set_8ef590(s32 i, s32 v);
};
DECOMP_OFFSET_ASSERT(Stride12, m_0, 0x00);
// FUNCTION: SpinTires.exe 0x008ef590 ?Set_8ef590@Stride12@exe_an@@QAEXHH@Z size=20
void Stride12::Set_8ef590(s32 i, s32 v) { m_0[i * 3 + 2] = v; }

struct Stride16 {
    s32* m_0;       // +0x00
    s32 m_4;        // +0x04
    s32 m_8;        // +0x08
    s32 FindSet_8f40c0(s32 i);
};
DECOMP_OFFSET_ASSERT(Stride16, m_8, 0x08);
// FUNCTION: SpinTires.exe 0x008f40c0 ?FindSet_8f40c0@Stride16@exe_an@@QAEHH@Z size=37
s32 Stride16::FindSet_8f40c0(s32 i) {
    s32 j = i + 1;
    while (j <= m_8 && m_0[j * 4] == -1) ++j;
    return j;
}

// Tail-jump dispatch at non-zero outer offset.
struct VJ_8ecab0 { u8 m_pad[8]; VJInner<0xc>* m_inner; int Dispatch_8ecab0(); };
// FUNCTION: SpinTires.exe 0x008ecab0 ?Dispatch_8ecab0@VJ_8ecab0@exe_an@@QAEHXZ size=10
int VJ_8ecab0::Dispatch_8ecab0() {
    typedef int (__thiscall *Fn)(VJInner<0xc>*);
    void** const vt = *reinterpret_cast<void***>(m_inner);
    Fn fn = (Fn)vt[0xc / 4];
    return fn(m_inner);
}

// Guarded TLS-dispatch family with fixed size argument.
struct TlsConstVtbl {
    void* m_0;      // +0x00
    void* m_4;      // +0x04
    void (__thiscall *m_fn)(void* self, void* arg, s32 n);  // +0x08
};
DECOMP_OFFSET_ASSERT(TlsConstVtbl, m_fn, 0x08);
extern "C" void __fastcall FUN_008e3f40(void* self);
extern "C" void __fastcall FUN_008eb110(void* self);
extern "C" void __fastcall FUN_008e34f0(void* self);

struct GuardTlsConst {
    void* Call_8e7e20(u8 flag);
    void* Call_8eb460(u8 flag);
    void* Call_8ecec0(u8 flag);
};
template<void (__fastcall *PREP)(void*), int N> __forceinline void* GuardTlsConst_Impl(void* self, u8 flag) {
    PREP(self);
    if ((flag & 1) && self) {
        TlsHolder* h = (TlsHolder*)TlsGetValue(g_AN_TlsIndex);
        TlsObj* o = h->m_obj;
        ((TlsConstVtbl*)o->m_vtable)->m_fn(o, self, N);
    }
    return self;
}

// FUNCTION: SpinTires.exe 0x008e7e20 ?Call_8e7e20@GuardTlsConst@exe_an@@QAEPAXE@Z size=50
// RELOC: 0x4 REL32 @FUN_008e3f40@4
// RELOC: 0x14 DIR32 _g_AN_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
void* GuardTlsConst::Call_8e7e20(u8 flag) { return GuardTlsConst_Impl<FUN_008e3f40, 44>(this, flag); }

// FUNCTION: SpinTires.exe 0x008eb460 ?Call_8eb460@GuardTlsConst@exe_an@@QAEPAXE@Z size=50
// RELOC: 0x4 REL32 @FUN_008eb110@4
// RELOC: 0x14 DIR32 _g_AN_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
void* GuardTlsConst::Call_8eb460(u8 flag) { return GuardTlsConst_Impl<FUN_008eb110, 28>(this, flag); }

// FUNCTION: SpinTires.exe 0x008ecec0 ?Call_8ecec0@GuardTlsConst@exe_an@@QAEPAXE@Z size=50
// RELOC: 0x4 REL32 @FUN_008e34f0@4
// RELOC: 0x14 DIR32 _g_AN_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
void* GuardTlsConst::Call_8ecec0(u8 flag) { return GuardTlsConst_Impl<FUN_008e34f0, 52>(this, flag); }

// Buffer-release family (Wave 41 MATCH, 88B ×4): FUN_005bf7d0 / FUN_005bf2e0
// are __thiscall callees (ECX = self+0xc, stack arg = &g_AN_Allocc9d034), so
// model P1 as an __thiscall member on an alias pointer `(u8*)self + 0xc`;
// hoist the 0x80000000 sentinel into a named local to keep `test edi,eax` and
// the reversed trailing stores `m_8 = sentinel; m_0 = 0;`.
extern "C" void __stdcall FUN_005bf7d0(void* g);
extern "C" void __fastcall FUN_005bee50(void* self);
extern "C" void __stdcall FUN_005bf2e0(void* g);
extern "C" void __fastcall FUN_005bed80(void* self);
struct ReleaseBuf {
    void* m_0;      // +0x00
    s32 m_4;        // +0x04
    u32 m_8;        // +0x08
    u8 m_pad[4];    // +0x0c..+0x0f
    void Destroy_8e7e90();
    void Destroy_8e7ef0();
    void Destroy_8e7f50();
    void Destroy_8eece0();
};
DECOMP_OFFSET_ASSERT(ReleaseBuf, m_8, 0x08);
template<void (__stdcall *P1)(void*)> struct ReleaseBufP1 {
    void Call(void* g);           // __thiscall: ECX = self+0xc, [esp+4] = g
};
template<void (__stdcall *P1)(void*), void (__fastcall *P2)(void*)> __forceinline void ReleaseBuf_Impl(ReleaseBuf* self) {
    u8* alias = (u8*)self + 0xc;
    ((ReleaseBufP1<P1>*)alias)->Call(&g_AN_Allocc9d034);
    P2(alias);
    u32 flags = self->m_8;
    u32 sentinel = 0x80000000u;
    self->m_4 = 0;
    if ((flags & sentinel) == 0) {
        Allocator* a = &g_AN_Allocc9d034;
        a->m_vtable->m_free(a, self->m_0, (flags & 0x3fffffffu) * 8);
    }
    self->m_8 = sentinel;
    self->m_0 = 0;
}

// FUNCTION: SpinTires.exe 0x008e7e90 ?Destroy_8e7e90@ReleaseBuf@exe_an@@QAEXXZ size=88
// RELOC: 0x8 DIR32 _g_AN_Allocc9d034
// RELOC: 0xf REL32 _FUN_005bf7d0@4
// RELOC: 0x16 REL32 @FUN_005bee50@4
// RELOC: 0x2f DIR32 _g_AN_Allocc9d034
// RELOC: 0x46 DIR32 _g_AN_Allocc9d034
void ReleaseBuf::Destroy_8e7e90() { ReleaseBuf_Impl<FUN_005bf7d0, FUN_005bee50>(this); }

// FUNCTION: SpinTires.exe 0x008e7ef0 ?Destroy_8e7ef0@ReleaseBuf@exe_an@@QAEXXZ size=88
// RELOC: 0x8 DIR32 _g_AN_Allocc9d034
// RELOC: 0xf REL32 _FUN_005bf2e0@4
// RELOC: 0x16 REL32 @FUN_005bed80@4
// RELOC: 0x2f DIR32 _g_AN_Allocc9d034
// RELOC: 0x46 DIR32 _g_AN_Allocc9d034
void ReleaseBuf::Destroy_8e7ef0() { ReleaseBuf_Impl<FUN_005bf2e0, FUN_005bed80>(this); }

// FUNCTION: SpinTires.exe 0x008e7f50 ?Destroy_8e7f50@ReleaseBuf@exe_an@@QAEXXZ size=88
// RELOC: 0x8 DIR32 _g_AN_Allocc9d034
// RELOC: 0xf REL32 _FUN_005bf2e0@4
// RELOC: 0x16 REL32 @FUN_005bed80@4
// RELOC: 0x2f DIR32 _g_AN_Allocc9d034
// RELOC: 0x46 DIR32 _g_AN_Allocc9d034
void ReleaseBuf::Destroy_8e7f50() { ReleaseBuf_Impl<FUN_005bf2e0, FUN_005bed80>(this); }

// FUNCTION: SpinTires.exe 0x008eece0 ?Destroy_8eece0@ReleaseBuf@exe_an@@QAEXXZ size=88
// RELOC: 0x8 DIR32 _g_AN_Allocc9d034
// RELOC: 0xf REL32 _FUN_005bf2e0@4
// RELOC: 0x16 REL32 @FUN_005bed80@4
// RELOC: 0x2f DIR32 _g_AN_Allocc9d034
// RELOC: 0x46 DIR32 _g_AN_Allocc9d034
void ReleaseBuf::Destroy_8eece0() { ReleaseBuf_Impl<FUN_005bf2e0, FUN_005bed80>(this); }
extern "C" void __stdcall FUN_005bf2e0(void* g);
extern "C" void __fastcall FUN_005bed80(void* self);


// Compact stdcall/thiscall forwarder families (callee signatures recovered from
// the retail callee epilogues: @4 = cdecl/stdcall 1 arg, @8 = 2 args, etc.).
extern "C" void FUN_00908e50(void* self, s32 a, s32 b);
extern "C" void FUN_005c2cf0(s32 a, s32 b);
extern "C" void FUN_005c21d0(s32 a, s32 b);
extern "C" void FUN_005c2310(s32 a, s32 b, s32 c);
extern "C" void FUN_008f37a0(void* a, s32 b);

struct FwdSelf { void F_8e1dd0(s32 a, s32 b); };
// FUNCTION: SpinTires.exe 0x008e1dd0 ?F_8e1dd0@FwdSelf@exe_an@@QAEXHH@Z size=22
// RELOC: 0xc REL32 _FUN_00908e50
void FwdSelf::F_8e1dd0(s32 a, s32 b) { FUN_00908e50(this, a, b); }

struct Callee_8e3ba0 { void Call(s32 a, s32 b); };
struct Callee_8e3ce0 { void Call(s32 a, s32 b); };
struct FwdPtr8 {
    u8 m_pad[8];    // +0x00..+0x07
    void* m_8;      // +0x08
    void F_8e3bc0(s32 a, s32 b);
    void F_8e3d30(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(FwdPtr8, m_8, 0x08);
// 99.7% (register/schedule, invariant): target loads `[esp+8]` into EAX and
// `[esp+4]` into EDX before the two pushes; single-TU cl.exe loads `[esp+4]`
// into EAX first. Flipping the Call(a,b) argument order only enables tail-jmp
// (`mov ecx,[ecx+8]; jmp Call`, 8 B), so both loads are a C2 schedule residue.
// FUNCTION: SpinTires.exe 0x008e3bc0 ?F_8e3bc0@FwdPtr8@exe_an@@QAEXHH@Z size=21
// RELOC: 0xe REL32 ?Call@Callee_8e3ba0@exe_an@@QAEXHH@Z
void FwdPtr8::F_8e3bc0(s32 a, s32 b) { ((Callee_8e3ba0*)m_8)->Call(b, a); }
// FUNCTION: SpinTires.exe 0x008e3d30 ?F_8e3d30@FwdPtr8@exe_an@@QAEXHH@Z size=21
// RELOC: 0xe REL32 ?Call@Callee_8e3ce0@exe_an@@QAEXHH@Z
void FwdPtr8::F_8e3d30(s32 a, s32 b) { ((Callee_8e3ce0*)m_8)->Call(b, a); }

struct Callee_595ae0 { s32 Call(s32 vt); };
struct Init7 { s32 m_0; };

// FUNCTION: SpinTires.exe 0x008e39f0 ?F_8e39f0@exe_an@@YGHHHHHHPAUInit7@1@@Z
// RELOC: 0x17 REL32 ?Call@Callee_595ae0@exe_an@@QAEHH@Z
s32 __stdcall F_8e39f0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, Init7* p) {
    if (p) { p->m_0 = 7; ((Callee_595ae0*)((char*)p + 4))->Call((s32)0x00c16b98); }
    return 1;
}

// FUNCTION: SpinTires.exe 0x008e3a20 ?F_8e3a20@exe_an@@YGHHHPAUInit7@1@@Z
// RELOC: 0x17 REL32 ?Call@Callee_595ae0@exe_an@@QAEHH@Z
s32 __stdcall F_8e3a20(s32 a0, s32 a1, Init7* p) {
    if (p) { p->m_0 = 7; ((Callee_595ae0*)((char*)p + 4))->Call((s32)0x00c16900); }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008e3a40 ?F_8e3a40@exe_an@@YGHHHPAUInit7@1@@Z
// RELOC: 0x17 REL32 ?Call@Callee_595ae0@exe_an@@QAEHH@Z
s32 __stdcall F_8e3a40(s32 a0, s32 a1, Init7* p) {
    if (p) { p->m_0 = 7; ((Callee_595ae0*)((char*)p + 4))->Call((s32)0x00c16900); }
    return 0;
}

struct CheckInit {
    u8 m_pad[0xc];  // +0x00..+0x0b
    s32 m_c;        // +0x0c
    s32 m_10;       // +0x10
    s32 m_14;       // +0x14
    u8 m_pad2[4];   // +0x18..+0x1b
    void Check_8e3710();
};
DECOMP_OFFSET_ASSERT(CheckInit, m_14, 0x14);
// FUNCTION: SpinTires.exe 0x008e3710 ?Check_8e3710@CheckInit@exe_an@@QAEXXZ size=34
// RELOC: 0x12 REL32 _FUN_008f37a0
void CheckInit::Check_8e3710() { if (m_14 == 0) { FUN_008f37a0((void*)m_c, m_10); m_14 = 1; } }

struct Callee_5ac130 { void* Call(s32 a); };
struct DerefCall {
    u8 m_pad0[0x10]; // +0x00..+0x0f
    void* m_10;     // +0x10
    u8 m_pad[8];    // +0x14..+0x1b
    s32 F_8e26b0(s32 a);
};
DECOMP_OFFSET_ASSERT(DerefCall, m_10, 0x10);
// FUNCTION: SpinTires.exe 0x008e26b0 ?F_8e26b0@DerefCall@exe_an@@QAEHH@Z size=18
// RELOC: 0x9 REL32 ?Call@Callee_5ac130@exe_an@@QAEPAXH@Z
s32 DerefCall::F_8e26b0(s32 a) { return *(s32*)((Callee_5ac130*)m_10)->Call(a); }


// Additional compact forwarder leaves.
struct Callee_5bf580 { void Call(s32 a, s32 b, s32 c, s32 d); };
struct F_8e6690 {
    void Call_8e6690(s32 a, s32 b); void Call(s32 a, s32 b); };
// FUNCTION: SpinTires.exe 0x008e6690 ?Call_8e6690@F_8e6690@exe_an@@QAEXHH@Z size=25
// RELOC: 0x12 REL32 ?Call@Callee_5bf580@exe_an@@QAEXHHHH@Z
void F_8e6690::Call_8e6690(s32 a, s32 b) { ((Callee_5bf580*)((char*)this + 0xc))->Call(a, b, -1, 0); }




extern "C" void __fastcall FUN_009092e0(void* self);
struct F_8e8400 {
    u32 m_vtable;   // +0x00
    void Call();
};
// FUNCTION: SpinTires.exe 0x008e8400 ?Call@F_8e8400@exe_an@@QAEXXZ size=19
// RELOC: 0x7 REL32 @FUN_009092e0@4
void F_8e8400::Call() { FUN_009092e0((char*)this + 8); m_vtable = 0x00bece58; }

struct Callee_5b8460 { void Call(s32 a, s32 b); };
struct F_8e8660 { void Call(s32 a); };
// FUNCTION: SpinTires.exe 0x008e8660 ?Call@F_8e8660@exe_an@@QAEXH@Z size=21
// RELOC: 0xe REL32 ?Call@Callee_5b8460@exe_an@@QAEXHH@Z
void F_8e8660::Call(s32 a) { ((Callee_5b8460*)((char*)this + 0xb4))->Call(a, 0); }

extern "C" void* __cdecl memset(void* dst, int c, u32 n);
struct F_8eb510 { void* Call(); };
// FUNCTION: SpinTires.exe 0x008eb510 ?Call@F_8eb510@exe_an@@QAEPAXXZ size=20
// RELOC: 0x9 REL32 _memset
void* F_8eb510::Call() {
    void* (__cdecl *fn)(void*, int, u32) = memset;
    fn(this, 0, 4);
    return this;
}

struct Tail_8edd30 { void Call(); };
struct F_8eb5d0 {
    u32 m_vtable;   // +0x00
    void Call();
};
// FUNCTION: SpinTires.exe 0x008eb5d0 ?Call@F_8eb5d0@exe_an@@QAEXXZ size=11
// RELOC: 0x7 REL32 ?Call@Tail_8edd30@exe_an@@QAEXXZ
void F_8eb5d0::Call() { m_vtable = 0x00c16f10; ((Tail_8edd30*)this)->Call(); }

extern "C" void __cdecl FUN_005a3670(s32 a, s32 b, s32 c, s32 d);
// FUNCTION: SpinTires.exe 0x008ed830 ?F_8ed830@exe_an@@YAXHH@Z size=29
// RELOC: 0x15 REL32 _FUN_005a3670
void __cdecl F_8ed830(s32 a, s32 b) { FUN_005a3670(a, b, 0x00befd6c, 0x00bf0db8); }

struct Callee_5bf070 { void Call(void* g, s32 b, s32 a); };
struct F_8ed8d0 { void Call(s32 b, s32 a); };
// FUNCTION: SpinTires.exe 0x008ed8d0 ?Call@F_8ed8d0@exe_an@@QAEXHH@Z size=26
// RELOC: 0xb DIR32 _g_AN_Allocc9d034
// RELOC: 0x13 REL32 ?Call@Callee_5bf070@exe_an@@QAEXPAXHH@Z
void F_8ed8d0::Call(s32 b, s32 a) { ((Callee_5bf070*)((char*)this + 0x2c))->Call(&g_AN_Allocc9d034, b, a); }

extern "C" void __cdecl FUN_005c39e0(s32 a, s32 b, s32 c, s32 d);
struct F_8e2ae0 {
    u8 m_pad[0xc];  // +0x00..+0x0b
    void* m_c;      // +0x0c
    u8 m_pad2[0xc]; // +0x10..+0x1b
    s32 m_1c;       // +0x1c
    u8 m_pad3[4];   // +0x20..+0x23
    s32 m_24;       // +0x24
    u8 m_pad4[8];   // +0x28..+0x2f
    s32 m_30;       // +0x30
    u8 m_pad5[4];   // +0x34..+0x37
    void Call();
};
DECOMP_OFFSET_ASSERT(F_8e2ae0, m_30, 0x30);
// FUNCTION: SpinTires.exe 0x008e2ae0 ?Call@F_8e2ae0@exe_an@@QAEXXZ size=28
// RELOC: 0x14 REL32 _FUN_005c39e0
void F_8e2ae0::Call() { FUN_005c39e0(*(s32*)((char*)m_c + 0x10), m_30, m_1c, m_24); }


// Coverage-pass near-match walls (classified, not forced):
// - InitC0 8x24B (56.8%): inline/call-set + register/schedule wall; target reserves
//   a 4-byte stack slot with `push ecx; mov byte [esp+4], 0; mov eax, [esp+4];
//   push eax`, while single-TU MSVC 9.0 emits `push 0` for the bool argument to
//   FUN_005b80c0.
// - Grow51 5x51B (70.6%): register/schedule wall; target loads `mov eax,[ecx+0x18]`
//   then `lea edx,[ecx+0xc]; mov ecx,[esp+4]` before `push esi`, compiled code
//   schedules the capacity load first.
// - ReleaseBuf 4x88B (76.0%): register/schedule wall; target keeps the embedded
//   vector pointer in EDI via `lea edi,[esi+0xc]` and tests `test edi,eax`, while
//   compiled code emits `test eax,eax; js`.
// - VecPushC 3x65B (94.8%): register/schedule wall; first differing instruction
//   `mov edx,[esp+0xc]` vs `mov [eax],ecx` load/store order.
// - Wave 33 resolved VJ_* tail dispatchers (5x9..10B, 97.5%) plus
//   Call4_8e8310 via explicit int-returning __thiscall slot dispatch
//   (`mov eax,[eax+SLOT]; jmp eax` MATCH).
//
// Wave 32 cracked families (pure C++ source shape, no barriers):
// - Copy8x2 3x37B, Copy8Checked 5x41B, Copy16Checked 53B, Copy24Checked 65B,
//   Copy12Checked 47B, Fill4Checked 35B: destination pointer derived by index
//   (`s32* d = dst + i * STRIDE`) and 8/12/16/24-byte struct copy; this loads
//   dst into eax before src and matches the loop's single incremented pointer.
// - F_8ed8d0 26B: callee argument order `Call(&g, b, a)` (was `a, b`).
// - Remaining walls: RoundCap 4x31B (97.7%, `mov edx,[esp+8]` vs `mov ecx,[esp+8]`),
//   VecPushC 3x65B (94.8%, store/load interleaving), FwdPtr8 2x21B (99.7%,
//   argument-load order `mov eax,[esp+8]` vs `mov eax,[esp+4]`).
// Wave 29 exact-twin candidate skipped (referent wall: not a standalone function):
//   0x008e7970 17B, identical PE bytes to MATCHed 0x009116d0, is +0x10 inside
//   FUN_008e7960 (63B); first instruction `1f` `popl %ds` is a mid-instruction
//   split byte, so it has no function entry and cannot be annotated.

} // namespace exe_an

// ---------------------------------------------------------------------------
// === WAVE 31 TWIN HARVEST (exe_an) ===
// Standalone functions in 0x008e..0x008f that are byte twins of already-MATCHed
// templates elsewhere in the image, with every DIR32/REL32 pinned from the
// target instruction stream.
// ---------------------------------------------------------------------------

#include "exe/exe_aj.h"

namespace w31an {

using exe_an::FUN_005973d0;
using exe_an::FUN_00597460;
using exe_an::g_AN_Allocc9d034;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(u32 index);
extern "C" u32 g_TlsIdx_00CBA834;   // 0x00cba834
extern "C" u32 g_ExeQ_CBA834;       // 0x00cba834
extern "C" u32 g_exe_r_TlsIndex;    // 0x00cba834
extern "C" u32 g_exe_00c9d034;      // 0x00c9d034
extern "C" void __fastcall FUN_00595340(void* p);
extern "C" void __stdcall FUN_005bf2e0(void* p);
extern "C" void __fastcall FUN_005bed80(void* p);

struct Elem8 { u32 m_0, m_4; };
struct Elem12 { u32 m_0, m_4, m_8; };
struct Elem16 { u32 m_0, m_4, m_8, m_c; };
struct Pair8 { u32 m_0, m_4; };

struct Callee_005a25a0 { void* Allocate(u32 size); };
struct Callee_005a27d0 { void Shrink(void* p, u32 size); };
struct Callee_008ef6b0 { int Call(u32 a, u32 b); };
struct Callee_008f1350 { void Method(); };

struct AfTlsArena {
    u8 m_pad00[8];
    u32 m_limit; // +0x08
    u32 m_cur;   // +0x0c
    u32 m_end;   // +0x10
    u32 m_guard; // +0x14
};
DECOMP_OFFSET_ASSERT(AfTlsArena, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(AfTlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(AfTlsArena, m_end, 0x10);
DECOMP_OFFSET_ASSERT(AfTlsArena, m_guard, 0x14);

struct TlsB2 {
    u8 m_pad00[8];
    u32 m_limit; // +0x08
    u32 m_cur;   // +0x0c
    u32 m_pad10;
    u32 m_guard; // +0x14
};
DECOMP_OFFSET_ASSERT(TlsB2, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(TlsB2, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(TlsB2, m_guard, 0x14);

struct HeapAllocObj {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* p, u32 n);
};
struct Heap { u8 m_pad[0x2c]; HeapAllocObj* m_alloc; };
DECOMP_OFFSET_ASSERT(Heap, m_alloc, 0x2c);

} // namespace w31an


namespace w31an { struct Ensure8_8e6fe0 { u8 m_pad[8]; u32 m_cap; int Ensure(void* alloc, int desired); };
// FUNCTION: SpinTires.exe 0x008e6fe0 ?Ensure@Ensure8_8e6fe0@w31an@@QAEHPAXH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
int Ensure8_8e6fe0::Ensure(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) return FUN_005973d0((s32)alloc, this, desired, 8);
    return 0;
} }


namespace w31an { struct EnsureGlobal8_8e7450 { u8 m_pad[8]; u32 m_cap; int EnsureGlobal(int desired); };
// FUNCTION: SpinTires.exe 0x008e7450 ?EnsureGlobal@EnsureGlobal8_8e7450@w31an@@QAEHH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
int EnsureGlobal8_8e7450::EnsureGlobal(int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) return FUN_005973d0((s32)(void*)0x00c9d034, this, desired, 8);
    return 0;
} }


namespace w31an { struct PushRec4_8e7480 {
    void* m_data; s32 m_count; u32 m_cap;
    void Push(void* buf, const Elem16* src);
};
// FUNCTION: SpinTires.exe 0x008e7480 ?Push@PushRec4_8e7480@w31an@@QAEXPAXPBUElem16@2@@Z size=75
// RELOC: 0x19 REL32 _FUN_00597460
void PushRec4_8e7480::Push(void* buf, const Elem16* src) {
    if (m_count == (s32)(m_cap & 0x3fffffffu)) FUN_00597460(buf, this, 16);
    Elem16* slot = (Elem16*)((char*)m_data + m_count * 16);
    if (slot) {
        slot->m_0 = src->m_0; slot->m_4 = src->m_4;
        slot->m_8 = src->m_8; slot->m_c = src->m_c;
    }
    ++m_count;
} }


namespace w31an { struct Push12_8ea700 {
    Elem12* m_data; u32 m_count; u32 m_cap;
    Elem12* push(const Elem12& value);
};
// FUNCTION: SpinTires.exe 0x008ea700 ?push@Push12_8ea700@w31an@@QAEPAUElem12@2@ABU32@@Z size=51
// RELOC: 0x19 REL32 _FUN_00597460
Elem12* Push12_8ea700::push(const Elem12& value) {
    if (m_count == (m_cap & 0x3fffffffu)) FUN_00597460(const_cast<Elem12*>(&value), this, 12);
    Elem12* result = &m_data[m_count];
    ++m_count;
    return result;
} }


namespace w31an { struct PushBack12G_8ea860 {
    Elem12* m_data; u32 m_count; u32 m_cap;
    Elem12* Push();
};
// FUNCTION: SpinTires.exe 0x008ea860 ?Push@PushBack12G_8ea860@w31an@@QAEPAUElem12@2@XZ size=49
// RELOC: 0x14 DIR32 _g_AN_Allocc9d034
// RELOC: 0x19 REL32 _FUN_00597460
Elem12* PushBack12G_8ea860::Push() {
    if (m_count == (m_cap & 0x3fffffffu)) FUN_00597460(&g_AN_Allocc9d034, this, 12);
    return &m_data[m_count++];
} }


namespace w31an { struct Push2Alloc_8ea970 {
    Elem8* m_data; u32 m_count; u32 m_cap;
    void Push(void* alloc, const Elem8* src);
};
// FUNCTION: SpinTires.exe 0x008ea970 ?Push@Push2Alloc_8ea970@w31an@@QAEXPAXPBUElem8@2@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
void Push2Alloc_8ea970::Push(void* alloc, const Elem8* src) {
    if (m_count == (m_cap & 0x3fffffffu)) FUN_00597460(alloc, this, 8);
    Elem8* dst = m_data + m_count;
    if (dst != 0) { dst->m_0 = src->m_0; dst->m_4 = src->m_4; }
    ++m_count;
} }


namespace w31an { struct PushCopy8_008eab60 {
    Elem8* m_data; u32 m_count; u32 m_cap;
    void Push(const Elem8* src);
};
// FUNCTION: SpinTires.exe 0x008eab60 ?Push@PushCopy8_008eab60@w31an@@QAEXPBUElem8@2@@Z size=65
// RELOC: 0x14 DIR32 _g_AN_Allocc9d034
// RELOC: 0x19 REL32 _FUN_00597460
void PushCopy8_008eab60::Push(const Elem8* src) {
    if (m_count == (m_cap & 0x3fffffffu)) FUN_00597460(&g_AN_Allocc9d034, this, 8);
    Elem8* dst = m_data + m_count;
    if (dst != 0) { *dst = *src; }
    ++m_count;
} }


namespace w31an { struct PushCopy8_008eabb0 {
    Elem8* m_data; u32 m_count; u32 m_cap;
    void Push(const Elem8* src);
};
// FUNCTION: SpinTires.exe 0x008eabb0 ?Push@PushCopy8_008eabb0@w31an@@QAEXPBUElem8@2@@Z size=65
// RELOC: 0x14 DIR32 _g_AN_Allocc9d034
// RELOC: 0x19 REL32 _FUN_00597460
void PushCopy8_008eabb0::Push(const Elem8* src) {
    if (m_count == (m_cap & 0x3fffffffu)) FUN_00597460(&g_AN_Allocc9d034, this, 8);
    Elem8* dst = m_data + m_count;
    if (dst != 0) { *dst = *src; }
    ++m_count;
} }


namespace w31an { struct PushCopy8_008f0b20 {
    Elem8* m_data; u32 m_count; u32 m_cap;
    void Push(const Elem8* src);
};
// FUNCTION: SpinTires.exe 0x008f0b20 ?Push@PushCopy8_008f0b20@w31an@@QAEXPBUElem8@2@@Z size=65
// RELOC: 0x14 DIR32 _g_AN_Allocc9d034
// RELOC: 0x19 REL32 _FUN_00597460
void PushCopy8_008f0b20::Push(const Elem8* src) {
    if (m_count == (m_cap & 0x3fffffffu)) FUN_00597460(&g_AN_Allocc9d034, this, 8);
    Elem8* dst = m_data + m_count;
    if (dst != 0) { *dst = *src; }
    ++m_count;
} }


namespace w31an { struct PushCopy8_008f3340 {
    Elem8* m_data; u32 m_count; u32 m_cap;
    void Push(const Elem8* src);
};
// FUNCTION: SpinTires.exe 0x008f3340 ?Push@PushCopy8_008f3340@w31an@@QAEXPBUElem8@2@@Z size=65
// RELOC: 0x14 DIR32 _g_AN_Allocc9d034
// RELOC: 0x19 REL32 _FUN_00597460
void PushCopy8_008f3340::Push(const Elem8* src) {
    if (m_count == (m_cap & 0x3fffffffu)) FUN_00597460(&g_AN_Allocc9d034, this, 8);
    Elem8* dst = m_data + m_count;
    if (dst != 0) { *dst = *src; }
    ++m_count;
} }


namespace w31an {
struct VtSlot4_8ec9d0 {
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Call(u32 pad, u32 index);
    void Call30(u32 pad, u32 index);
};
// FUNCTION: SpinTires.exe 0x008ec9d0 ?Call30@VtSlot4_8ec9d0@w31an@@QAEXII@Z size=21
void VtSlot4_8ec9d0::Call30(u32 pad, u32 index) { Call(pad, index * 0x30); }
}


namespace w31an {
struct Obj8_8eca90 { virtual void m0(); virtual void m1(); virtual void Slot8(int x); };
struct Pass8_8eca90 { u8 m_pad[8]; Obj8_8eca90* m_obj; int F(int x); };
// FUNCTION: SpinTires.exe 0x008eca90 ?F@Pass8_8eca90@w31an@@QAEHH@Z size=22
int Pass8_8eca90::F(int x) { m_obj->Slot8(x); return x; }
}


namespace w31an { struct VecPushB_008ecc90 {
    Pair8* m_0; s32 m_4; u32 m_8; void* m_c;
    void Push(void* a, const Pair8* p);
};
// FUNCTION: SpinTires.exe 0x008ecc90 ?Push@VecPushB_008ecc90@w31an@@QAEXPAXPBUPair8@2@@Z size=61
// RELOC: 0x19 REL32 _FUN_00597460
void VecPushB_008ecc90::Push(void* a, const Pair8* p) {
    u32 cap = m_8 & 0x3fffffffu;
    if (m_4 == (s32)cap) FUN_00597460(a, this, 8);
    Pair8* dst = m_0 + m_4;
    dst->m_0 = p->m_0;
    dst->m_4 = p->m_4;
    m_4 += 1;
} }


namespace w31an { struct VecPushB_008ee770 {
    Pair8* m_0; s32 m_4; u32 m_8; void* m_c;
    void Push(void* a, const Pair8* p);
};
// FUNCTION: SpinTires.exe 0x008ee770 ?Push@VecPushB_008ee770@w31an@@QAEXPAXPBUPair8@2@@Z size=61
// RELOC: 0x19 REL32 _FUN_00597460
void VecPushB_008ee770::Push(void* a, const Pair8* p) {
    u32 cap = m_8 & 0x3fffffffu;
    if (m_4 == (s32)cap) FUN_00597460(a, this, 8);
    Pair8* dst = m_0 + m_4;
    dst->m_0 = p->m_0;
    dst->m_4 = p->m_4;
    m_4 += 1;
} }


namespace w31an { struct Lookup12_8ef770 {
    s32* m_data; s32 m_pad; s32 m_count;
    s32 Lookup(u32 a, u32 b, s32* out);
};
// FUNCTION: SpinTires.exe 0x008ef770 ?Lookup@Lookup12_8ef770@w31an@@QAEHIIPAH@Z size=55
// RELOC: 0x10 REL32 ?Call@Callee_008ef6b0@w31an@@QAEHHH@Z
s32 Lookup12_8ef770::Lookup(u32 a, u32 b, s32* out) {
    s32 idx = ((Callee_008ef6b0*)this)->Call(a, b);
    if (idx <= m_count) { *out = m_data[idx * 3 + 2]; return 0; }
    return 1;
} }


namespace w31an { struct Swap3_008efa00 { s32 m_0, m_4, m_8; void Swap(Swap3_008efa00* other); };
// FUNCTION: SpinTires.exe 0x008efa00 ?Swap@Swap3_008efa00@w31an@@QAEXPAU12@@Z size=45
void Swap3_008efa00::Swap(Swap3_008efa00* other) {
    s32 a = m_0, b = m_4, c = m_8;
    m_0 = other->m_0; m_4 = other->m_4; m_8 = other->m_8;
    other->m_0 = a; other->m_4 = b; other->m_8 = c;
} }


namespace w31an { struct Swap3_008f4510 { s32 m_0, m_4, m_8; void Swap(Swap3_008f4510* other); };
// FUNCTION: SpinTires.exe 0x008f4510 ?Swap@Swap3_008f4510@w31an@@QAEXPAU12@@Z size=45
void Swap3_008f4510::Swap(Swap3_008f4510* other) {
    s32 a = m_0, b = m_4, c = m_8;
    m_0 = other->m_0; m_4 = other->m_4; m_8 = other->m_8;
    other->m_0 = a; other->m_4 = b; other->m_8 = c;
} }


namespace w31an { struct TailAdjust_8f1510 { void Go(); };
// FUNCTION: SpinTires.exe 0x008f1510 ?Go@TailAdjust_8f1510@w31an@@QAEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Callee_008f1350@w31an@@QAEXXZ
void TailAdjust_8f1510::Go() { ((Callee_008f1350*)((u8*)this + 0x14))->Method(); } }


extern "C" void __fastcall FUN_008f3510(void*);
namespace w31an { struct CtorFast_8f3590 { void* Init(u32 flags); };
// FUNCTION: SpinTires.exe 0x008f3590 ?Init@CtorFast_8f3590@w31an@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_008f3510@4
// RELOC: 0x11 REL32 _FUN_00593f9a
void* CtorFast_8f3590::Init(u32 flags) {
    FUN_008f3510(this);
    if (flags & 1) { ::operator delete(this); }
    return this;
} }


namespace w31an { struct AssignPtr_8f4540 { void* m_p; void* Assign(void* p); };
// FUNCTION: SpinTires.exe 0x008f4540 ?Assign@AssignPtr_8f4540@w31an@@QAEPAXPAX@Z size=28
// RELOC: 0xf REL32 @FUN_00595340@4
void* AssignPtr_8f4540::Assign(void* p) {
    if (p) FUN_00595340(p);
    m_p = p;
    return this;
} }


namespace w31an { struct PushRec3_008f5800 {
    void* m_data; s32 m_count; u32 m_cap;
    void Push(void* buf, const Elem12* src);
};
// FUNCTION: SpinTires.exe 0x008f5800 ?Push@PushRec3_008f5800@w31an@@QAEXPAXPBUElem12@2@@Z size=74
// RELOC: 0x19 REL32 _FUN_00597460
void PushRec3_008f5800::Push(void* buf, const Elem12* src) {
    if (m_count == (s32)(m_cap & 0x3fffffffu)) FUN_00597460(buf, this, 12);
    Elem12* slot = (Elem12*)((char*)m_data + m_count * 12);
    if (slot) { slot->m_0 = src->m_0; slot->m_4 = src->m_4; slot->m_8 = src->m_8; }
    ++m_count;
} }


namespace w31an { struct PushRec3_008f5bc0 {
    void* m_data; s32 m_count; u32 m_cap;
    void Push(const Elem12* src);
};
// FUNCTION: SpinTires.exe 0x008f5bc0 ?Push@PushRec3_008f5bc0@w31an@@QAEXPBUElem12@2@@Z size=74
// RELOC: 0x14 DIR32 _g_AN_Allocc9d034
// RELOC: 0x19 REL32 _FUN_00597460
void PushRec3_008f5bc0::Push(const Elem12* src) {
    if (m_count == (s32)(m_cap & 0x3fffffffu)) FUN_00597460(&g_AN_Allocc9d034, this, 12);
    Elem12* slot = (Elem12*)((char*)m_data + m_count * 12);
    if (slot) { slot->m_0 = src->m_0; slot->m_4 = src->m_4; slot->m_8 = src->m_8; }
    ++m_count;
} }

// FUNCTION: SpinTires.exe 0x008f72b0 _FUN_008f72b0 size=69
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x40 REL32 ?Shrink@Callee_005a27d0@w31an@@QAEXPAXI@Z

extern "C" void __cdecl FUN_008f72b0(void* p, int count) {
    w31an::TlsB2* b = (w31an::TlsB2*)w31an::TlsGetValue(w31an::g_ExeQ_CBA834);
    u32 n = (count * 16 + 0x7f) & ~0x7fu;
    u32 a = (n + 0xf) & ~0xfu;
    if ((int)n > (int)b->m_limit || (u32)((char*)p + a) != b->m_cur || b->m_guard == (u32)p) {
        ((w31an::Callee_005a27d0*)b)->Shrink(p, a);
        return;
    }
    b->m_cur = (u32)p;
}

// FUNCTION: SpinTires.exe 0x008f7340 _FUN_008f7340 size=70
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x41 REL32 ?Shrink@Callee_005a27d0@w31an@@QAEXPAXI@Z

extern "C" void __cdecl FUN_008f7340(void* p, int count) {
    w31an::TlsB2* b = (w31an::TlsB2*)w31an::TlsGetValue(w31an::g_ExeQ_CBA834);
    u32 n = (count * 4 + 0x7f) & ~0x7fu;
    u32 a = (n + 0xf) & ~0xfu;
    if ((int)n > (int)b->m_limit || (u32)((char*)p + a) != b->m_cur || b->m_guard == (u32)p) {
        ((w31an::Callee_005a27d0*)b)->Shrink(p, a);
        return;
    }
    b->m_cur = (u32)p;
}

// FUNCTION: SpinTires.exe 0x008fec00 _FUN_008fec00 size=70
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x41 REL32 ?Shrink@Callee_005a27d0@w31an@@QAEXPAXI@Z

extern "C" void __cdecl FUN_008fec00(void* p, int count) {
    w31an::TlsB2* b = (w31an::TlsB2*)w31an::TlsGetValue(w31an::g_ExeQ_CBA834);
    u32 n = (count * 4 + 0x7f) & ~0x7fu;
    u32 a = (n + 0xf) & ~0xfu;
    if ((int)n > (int)b->m_limit || (u32)((char*)p + a) != b->m_cur || b->m_guard == (u32)p) {
        ((w31an::Callee_005a27d0*)b)->Shrink(p, a);
        return;
    }
    b->m_cur = (u32)p;
}

// FUNCTION: SpinTires.exe 0x008fec90 _FUN_008fec90 size=70
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x41 REL32 ?Shrink@Callee_005a27d0@w31an@@QAEXPAXI@Z

extern "C" void __cdecl FUN_008fec90(void* p, int count) {
    w31an::TlsB2* b = (w31an::TlsB2*)w31an::TlsGetValue(w31an::g_ExeQ_CBA834);
    u32 n = (count * 4 + 0x7f) & ~0x7fu;
    u32 a = (n + 0xf) & ~0xfu;
    if ((int)n > (int)b->m_limit || (u32)((char*)p + a) != b->m_cur || b->m_guard == (u32)p) {
        ((w31an::Callee_005a27d0*)b)->Shrink(p, a);
        return;
    }
    b->m_cur = (u32)p;
}


namespace w31an { struct InitSpan5_8f7e60 {
    void* m_data; u32 m_04; s32 m_size; void* m_0C; u32 m_cap;
    InitSpan5_8f7e60* Init(u32 count);
};
// FUNCTION: SpinTires.exe 0x008f7e60 ?Init@InitSpan5_8f7e60@w31an@@QAEPAU12@I@Z size=106
// RELOC: 0x1e DIR32 _g_AJ_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x50 REL32 ?Allocate@Callee_005a25a0@w31an@@QAEPAXI@Z
InitSpan5_8f7e60* InitSpan5_8f7e60::Init(u32 count) {
    m_data = 0; m_04 = 0; m_size = 0x80000000; m_cap = count;
    void* p = 0;
    if (count != 0) {
        exe_aj::TlsHeap* h = (exe_aj::TlsHeap*) TlsGetValue(exe_aj::g_AJ_TlsIndex);
        u32 n = (count * 16 + 0x7f) & ~0x7f;
        u8* old = (u8*) h->m_bump;
        u8* end = old + n;
        if ((s32) n > h->m_limit || (u32) end > h->m_end) {
            p = ((Callee_005a25a0*)h)->Allocate(n);
        } else {
            h->m_bump = (u32) end;
            p = old;
        }
    }
    m_size = count | 0x80000000;
    m_data = p;
    m_0C = p;
    return this;
} }


namespace w31an { struct RelSpan5_8f7ed0 {
    void* m_data; u32 m_04; s32 m_size; void* m_0C; u32 m_cap;
    void Release();
};
// FUNCTION: SpinTires.exe 0x008f7ed0 ?Release@RelSpan5_8f7ed0@w31an@@QAEXXZ size=141
// RELOC: 0x14 DIR32 _g_AJ_TlsIndex
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4d REL32 ?Shrink@Callee_005a27d0@w31an@@QAEXPAXI@Z
// RELOC: 0x66 DIR32 _g_AJ_Alloc
// RELOC: 0x7a DIR32 _g_AJ_Alloc
void RelSpan5_8f7ed0::Release() {
    void* p = m_0C;
    if (m_0C == m_data) { m_04 = 0; }
    u32 cap = m_cap;
    exe_aj::TlsHeap* h = (exe_aj::TlsHeap*) TlsGetValue(exe_aj::g_AJ_TlsIndex);
    u32 n = (cap * 16 + 0x7f) & ~0x7f;
    u32 a = (n + 0xf) & ~0xf;
    if ((s32) n > h->m_limit || (u32) p + a != h->m_bump || h->m_last == (u32) p) {
        ((Callee_005a27d0*)h)->Shrink(p, a);
    } else {
        h->m_bump = (u32) p;
    }
    m_04 = 0;
    if ((m_size & 0x80000000) == 0) {
        exe_aj::Allocator& alloc = exe_aj::g_AJ_Alloc;
        alloc.Deallocate(m_data, (m_size & 0x3fffffff) * 16);
    }
    m_size = 0x80000000;
    m_data = 0;
} }


namespace w31an { struct Reserve105_8f7f60 {
    void* m_data;  // +0x00
    u32 m_count;   // +0x04
    u32 m_cap;     // +0x08
    void* m_tail;  // +0x0c
    u32 m_n;       // +0x10
    void* Init(u32 n);
};
DECOMP_OFFSET_ASSERT(Reserve105_8f7f60, m_tail, 0x0c);
DECOMP_OFFSET_ASSERT(Reserve105_8f7f60, m_n, 0x10);
// FUNCTION: SpinTires.exe 0x008f7f60 ?Init@Reserve105_8f7f60@w31an@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Allocate@Callee_005a25a0@w31an@@QAEPAXI@Z
void* Reserve105_8f7f60::Init(u32 n) {
    m_data = 0; m_count = 0; m_cap = 0x80000000; m_n = n;
    void* p = 0;
    if (n != 0) {
        AfTlsArena* a = (AfTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
        u32 sz = (n * 4 + 0x7f) & ~0x7fu;
        u32 cur = a->m_cur;
        u32 next = cur + sz;
        if ((s32)sz <= (s32)a->m_limit && next <= a->m_end) {
            a->m_cur = next;
            p = (void*)cur;
        } else {
            p = ((Callee_005a25a0*)a)->Allocate(sz);
        }
    }
    m_cap = n | 0x80000000u;
    m_data = p;
    m_tail = p;
    return this;
} }


namespace w31an { struct Destruct143_8f7fd0 {
    void* m_data;  // +0x00
    u32 m_count;   // +0x04
    s32 m_size;    // +0x08
    void* m_tail;  // +0x0c
    u32 m_n;       // +0x10
    void Destroy();
};
DECOMP_OFFSET_ASSERT(Destruct143_8f7fd0, m_tail, 0x0c);
DECOMP_OFFSET_ASSERT(Destruct143_8f7fd0, m_n, 0x10);
// FUNCTION: SpinTires.exe 0x008f7fd0 ?Destroy@Destruct143_8f7fd0@w31an@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Shrink@Callee_005a27d0@w31an@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_exe_00c9d034
// RELOC: 0x7d DIR32 _g_exe_00c9d034
void Destruct143_8f7fd0::Destroy() {
    void* p = m_tail;
    if (p == m_data) { m_count = 0; }
    u32 n = m_n;
    AfTlsArena* a = (AfTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 bytes = (n * 4 + 0x7f) & ~0x7fu;
    u32 aligned = (bytes + 0xf) & ~0xfu;
    if ((s32)bytes <= (s32)a->m_limit && (u32)p + aligned == a->m_cur && a->m_guard != (u32)p) {
        a->m_cur = (u32)p;
    } else {
        ((Callee_005a27d0*)a)->Shrink(p, aligned);
    }
    m_count = 0;
    u32 cap = (u32)m_size;
    u32 own = 0x80000000u;
    if (!(cap & own)) {
        ((exe_aj::Allocator*)&g_exe_00c9d034)->Deallocate(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_size = (s32)own;
    m_data = 0;
} }


namespace w31an { struct ResizeFill_008fe610 {
    u32* m_data; u32 m_count; u32 m_cap;
    void Resize(void* alloc, int n, const u32* value);
};
// FUNCTION: SpinTires.exe 0x008fe610 ?Resize@ResizeFill_008fe610@w31an@@QAEXPAXHPBI@Z size=89
// RELOC: 0x26 REL32 _FUN_005973d0
void ResizeFill_008fe610::Resize(void* alloc, int n, const u32* value) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0((s32)alloc, this, cap, 4);
    }
    int old = (int)m_count;
    int add = n - old;
    u32* dst = m_data + old;
    for (int i = 0; i < add; ++i) dst[i] = *value;
    m_count = (u32)n;
} }


namespace w31an { struct ResizeFill_008fe700 {
    u32* m_data; u32 m_count; u32 m_cap;
    void Resize(void* alloc, int n, const u32* value);
};
// FUNCTION: SpinTires.exe 0x008fe700 ?Resize@ResizeFill_008fe700@w31an@@QAEXPAXHPBI@Z size=89
// RELOC: 0x26 REL32 _FUN_005973d0
void ResizeFill_008fe700::Resize(void* alloc, int n, const u32* value) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0((s32)alloc, this, cap, 4);
    }
    int old = (int)m_count;
    int add = n - old;
    u32* dst = m_data + old;
    for (int i = 0; i < add; ++i) dst[i] = *value;
    m_count = (u32)n;
} }


namespace w31an { struct ResizeFill_008fea60 {
    u32* m_data; u32 m_count; u32 m_cap;
    void Resize(void* alloc, int n, const u32* value);
};
// FUNCTION: SpinTires.exe 0x008fea60 ?Resize@ResizeFill_008fea60@w31an@@QAEXPAXHPBI@Z size=89
// RELOC: 0x26 REL32 _FUN_005973d0
void ResizeFill_008fea60::Resize(void* alloc, int n, const u32* value) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0((s32)alloc, this, cap, 4);
    }
    int old = (int)m_count;
    int add = n - old;
    u32* dst = m_data + old;
    for (int i = 0; i < add; ++i) dst[i] = *value;
    m_count = (u32)n;
} }


namespace w31an { struct DelD_8ff7a0 { void* m_pad; void* Destroy(u8 flags); };
// FUNCTION: SpinTires.exe 0x008ff7a0 ?Destroy@DelD_8ff7a0@w31an@@QAEPAXE@Z size=62
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x10 REL32 @FUN_005bed80@4
// RELOC: 0x20 DIR32 _g_exe_r_TlsIndex
// RELOC: 0x27 DIR32 __imp__TlsGetValue@4
void* DelD_8ff7a0::Destroy(u8 flags) {
    FUN_005bf2e0((void*)0x00c9d034);
    FUN_005bed80(this);
    if ((flags & 1) && this != 0) {
        Heap* heap = (Heap*)TlsGetValue(g_exe_r_TlsIndex);
        heap->m_alloc->Release(this, 0xc);
    }
    return this;
} }


namespace w31an {
struct AoReleaseAlloc { virtual void R0(); virtual void R1(); virtual void R2(void*, int);
    virtual void R3(); virtual void R4(void* p, int bytes); };
struct AoAllocHolder { u8 m_pad[0x0c]; AoReleaseAlloc* m_alloc; };
struct AoVecTidy_8ffa00 {
    u32* m_vtable; u16 m_tag; u16 m_pad06; u32 m_pad08;
    void* m_data; s32 m_count; s32 m_lenFlags; AoAllocHolder* m_holder;
    void Clear();
};
DECOMP_OFFSET_ASSERT(AoVecTidy_8ffa00, m_data, 0x0c);
DECOMP_OFFSET_ASSERT(AoVecTidy_8ffa00, m_count, 0x10);
DECOMP_OFFSET_ASSERT(AoVecTidy_8ffa00, m_lenFlags, 0x14);
DECOMP_OFFSET_ASSERT(AoVecTidy_8ffa00, m_holder, 0x18);
extern "C" u32 g_Ao_VtC17ADC;
extern "C" u32 g_Ao_VtC164FC;
// FUNCTION: SpinTires.exe 0x008ffa00 ?Clear@AoVecTidy_8ffa00@w31an@@QAEXXZ size=68
// RELOC: 0x8 DIR32 _g_Ao_VtC17ADC
// RELOC: 0x3e DIR32 _g_Ao_VtC164FC
void AoVecTidy_8ffa00::Clear() {
    m_vtable = &g_Ao_VtC17ADC;
    AoReleaseAlloc* alloc = m_holder->m_alloc;
    u32 len = (u32)m_lenFlags;
    m_count = 0;
    if (!(len & 0x80000000u)) {
        alloc->R4(m_data, (int)((len & 0x3fffffffu) * 1u));
    }
    m_data = 0;
    m_lenFlags = (s32)0x80000000;
    m_vtable = &g_Ao_VtC164FC;
} }

// --- Wave 38: AoResetIndex::Reset shape twin (0x009002d0) ---
struct AnResetIndex_8f5870 { u8 m_pad[0x0c]; void Reset(); };
DECOMP_SIZE_ASSERT(AnResetIndex_8f5870, 0x0c);
// FUNCTION: SpinTires.exe 0x008f5870 ?Reset@AnResetIndex_8f5870@@QAEXXZ size=27
// RELOC: 0xe REL32 ?Fill_8f4c30@FillSentinel@exe_an@@QAEXXZ
extern "C" void __cdecl FUN_008f4c30();
typedef void (__fastcall *AnResetFillFn)(void*);
void AnResetIndex_8f5870::Reset() {
    *(s32*)((char*)this + 0x4) = 0;
    ((AnResetFillFn)FUN_008f4c30)((char*)this + 0xc);
    *(s32*)((char*)this + 0x18) = -1;
}

// --- Wave 38: AoWalkIdx::Next shape twin (0x00902290, 4 sites) ---
namespace w31an {
struct AnIdxRec8 { u32 m_0; u32 m_4; };
#define AN_WALK_IDX_STRUCT(NAME)                                                \
struct NAME {                                                                   \
    AnIdxRec8* m_data;         /* +0x00 */                                     \
    s32 m_count;               /* +0x04 */                                     \
    u32 m_cap;                 /* +0x08 */                                     \
    u8 m_pad0c[0x0c];          /* +0x0c..+0x17 */                              \
    s32 m_index;               /* +0x18 */                                     \
    s32 Next();                                                                \
};
#define AN_WALK_IDX_NEXT(NAME)                                                  \
s32 NAME::Next() {                                                              \
    s32 idx = m_index;                                                          \
    if (idx != -1) {                                                            \
        m_index = m_data[idx].m_4;                                              \
        return idx;                                                             \
    }                                                                           \
    idx = m_count;                                                              \
    if (m_count == (s32)(m_cap & 0x3fffffffu)) {                                \
        FUN_00597460(&g_AN_Allocc9d034, this, 8);                               \
    }                                                                           \
    ++m_count;                                                                  \
    return idx;                                                                 \
}
AN_WALK_IDX_STRUCT(AnWalkIdx_8e7a20);
AN_WALK_IDX_STRUCT(AnWalkIdx_8e7a60);
AN_WALK_IDX_STRUCT(AnWalkIdx_8e7aa0);
AN_WALK_IDX_STRUCT(AnWalkIdx_8eeb80);
DECOMP_OFFSET_ASSERT(AnWalkIdx_8e7a20, m_index, 0x18);

// FUNCTION: SpinTires.exe 0x008e7a20 ?Next@AnWalkIdx_8e7a20@w31an@@QAEHXZ size=62
// RELOC: 0x2a DIR32 _g_AN_Allocc9d034
// RELOC: 0x2f REL32 FUN_00597460
AN_WALK_IDX_NEXT(AnWalkIdx_8e7a20);
// FUNCTION: SpinTires.exe 0x008e7a60 ?Next@AnWalkIdx_8e7a60@w31an@@QAEHXZ size=62
// RELOC: 0x2a DIR32 _g_AN_Allocc9d034
// RELOC: 0x2f REL32 FUN_00597460
AN_WALK_IDX_NEXT(AnWalkIdx_8e7a60);
// FUNCTION: SpinTires.exe 0x008e7aa0 ?Next@AnWalkIdx_8e7aa0@w31an@@QAEHXZ size=62
// RELOC: 0x2a DIR32 _g_AN_Allocc9d034
// RELOC: 0x2f REL32 FUN_00597460
AN_WALK_IDX_NEXT(AnWalkIdx_8e7aa0);
// FUNCTION: SpinTires.exe 0x008eeb80 ?Next@AnWalkIdx_8eeb80@w31an@@QAEHXZ size=62
// RELOC: 0x2a DIR32 _g_AN_Allocc9d034
// RELOC: 0x2f REL32 FUN_00597460
AN_WALK_IDX_NEXT(AnWalkIdx_8eeb80);
#undef AN_WALK_IDX_STRUCT
#undef AN_WALK_IDX_NEXT
} // namespace w31an

// --- Wave 39: 48 B descending 0x34-record clear (tpl 0x005b44e0) ---
extern "C" void __fastcall FUN_008e34f0(void*);
struct W39_AnRefVec {
    u8* m_first;
    s32 m_count;
    void Clear52();
};
DECOMP_OFFSET_ASSERT(W39_AnRefVec, m_count, 0x04);
// FUNCTION: SpinTires.exe 0x008ed180 ?Clear52@W39_AnRefVec@@QAEXXZ size=48
// RELOC: 0x19 REL32 @FUN_008e34f0@4
void W39_AnRefVec::Clear52() {
    u8* p = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            FUN_008e34f0(p + i * 0x34);
        } while (--i >= 0);
    }
    m_count = 0;
}

// --- Wave 39: 71 B room-with-zero for 12-byte elements (tpl 0x00665580) ---
extern "C" u32 g_An_alloc_c9d034[];
extern "C" void __cdecl FUN_00597460(void* alloc, void* vec, unsigned elemSize);
struct W39_AnGVec {
    u8* m_data;
    u32 m_size;
    u32 m_capFlags;
    u32* Room12();
};
DECOMP_OFFSET_ASSERT(W39_AnGVec, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W39_AnGVec, m_capFlags, 0x08);
// FUNCTION: SpinTires.exe 0x008f6080 ?Room12@W39_AnGVec@@QAEPAIXZ size=71
// RELOC: 0x14 DIR32 _g_An_alloc_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
u32* W39_AnGVec::Room12() {
    if (m_size == (m_capFlags & 0x3fffffffu)) {
        FUN_00597460(g_An_alloc_c9d034, this, 12);
    }
    u32* dst = (u32*)(m_data + m_size * 12);
    if (dst) {
        dst[2] = 0xffffffffu;
    }
    return (u32*)(m_data + m_size++ * 12);
}

