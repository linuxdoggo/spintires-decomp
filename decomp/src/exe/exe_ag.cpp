#include <math.h>

#include "exe/exe_ag.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00800000..0x0081ffff leaf helpers (unit exe/exe_ag).
//
// Base 0x00400000, no .reloc section, so data references are raw immediates:
// globals are declared extern here and pinned with explicit // RELOC: lines
// that name the same symbol the compiler emits.
// ---------------------------------------------------------------------------

// Vtable pointers and float constants referenced by the constructors in this
// range. Names are local to the unit; each comment gives the retail address.
extern "C" u32 g_AG_Vtbl_8075a0;    // SpinTires.exe 0x00c0e768
extern "C" u32 g_AG_Vtbl_8075c0;    // SpinTires.exe 0x00c0e768
extern "C" u32 g_AG_Vtbl_809e40;    // SpinTires.exe 0x00c0fb44
extern "C" u32 g_AG_Vtbl_80bf80;    // SpinTires.exe 0x00c0fb44
extern "C" u32 g_AG_Vtbl_801330;    // SpinTires.exe 0x00c0dc70
extern "C" u32 g_AG_Vtbl_81bb90;    // SpinTires.exe 0x00c10c30
extern "C" u32 g_AG_Vtbl_800700;    // SpinTires.exe 0x00c0dc24
extern "C" u32 g_AG_Data_800700_24a;  // SpinTires.exe 0x00c0585c
extern "C" u32 g_AG_Data_800700_24b;  // SpinTires.exe 0x00c0da8c
extern "C" u32 g_AG_Data_800700_1c;   // SpinTires.exe 0x00c0da9c
extern "C" float g_AG_F_800700;     // SpinTires.exe 0x00beff60
extern "C" float g_AG_F_816400a;    // SpinTires.exe 0x00c10bdc
extern "C" float g_AG_F_816400b;    // SpinTires.exe 0x00c56dc8
extern "C" float g_AG_F_816a00a;    // SpinTires.exe 0x00bed140
extern "C" float g_AG_F_816a00b;    // SpinTires.exe 0x00bed144
extern "C" float g_AG_F_816a00c;    // SpinTires.exe 0x00bed148
extern "C" float g_AG_F_816a00d;    // SpinTires.exe 0x00bed14c
extern u8 g_AG_00C0E768;   // SpinTires.exe 0x00c0e768
extern u8 g_AG_00CC74A4;   // SpinTires.exe 0x00cc74a4
extern u8 g_AG_00CC760C;   // SpinTires.exe 0x00cc760c
extern u8 g_AG_00CC763C;   // SpinTires.exe 0x00cc763c
extern u8 g_AG_00CC766C;   // SpinTires.exe 0x00cc766c
extern u8 g_AG_00CC769C;   // SpinTires.exe 0x00cc769c
extern u8 g_AG_00CC76CC;   // SpinTires.exe 0x00cc76cc
extern u8 g_AG_00CC76FC;   // SpinTires.exe 0x00cc76fc
extern u8 g_AG_00CC772C;   // SpinTires.exe 0x00cc772c
extern u8 g_AG_00CC775C;   // SpinTires.exe 0x00cc775c
extern u8 g_AG_00CC778C;   // SpinTires.exe 0x00cc778c
extern u8 g_AG_00CC77BC;   // SpinTires.exe 0x00cc77bc
extern u8 g_AG_00CC77EC;   // SpinTires.exe 0x00cc77ec
extern u8 g_AG_00CC781C;   // SpinTires.exe 0x00cc781c
extern u8 g_AG_00CC7864;   // SpinTires.exe 0x00cc7864
extern u8 g_AG_00CC78AC;   // SpinTires.exe 0x00cc78ac
extern u8 g_AG_00CC78DC;   // SpinTires.exe 0x00cc78dc
extern u8 g_AG_00CC790C;   // SpinTires.exe 0x00cc790c
extern u8 g_AG_00CC79CC;   // SpinTires.exe 0x00cc79cc
extern u8 g_AG_00CC79FC;   // SpinTires.exe 0x00cc79fc
extern u8 g_AG_00CC7A2C;   // SpinTires.exe 0x00cc7a2c
extern u8 g_AG_00CC7A5C;   // SpinTires.exe 0x00cc7a5c
extern u8 g_AG_00CC7AEC;   // SpinTires.exe 0x00cc7aec
extern u8 g_AG_00CC7B1C;   // SpinTires.exe 0x00cc7b1c
extern u8 g_AG_00CC7B4C;   // SpinTires.exe 0x00cc7b4c
extern u8 g_AG_00CC7B7C;   // SpinTires.exe 0x00cc7b7c
extern u8 g_AG_00CC7BAC;   // SpinTires.exe 0x00cc7bac
extern u8 g_AG_00CC7BDC;   // SpinTires.exe 0x00cc7bdc
extern u8 g_AG_00CC7D2C;   // SpinTires.exe 0x00cc7d2c
extern u8 g_AG_00CC7D5C;   // SpinTires.exe 0x00cc7d5c
extern u8 g_AG_00CC7D8C;   // SpinTires.exe 0x00cc7d8c
extern u8 g_AG_00CC7DBC;   // SpinTires.exe 0x00cc7dbc
extern u8 g_AG_00CC7EAC;   // SpinTires.exe 0x00cc7eac
extern u8 g_AG_00CC7EDC;   // SpinTires.exe 0x00cc7edc
extern u8 g_AG_00CC7F0C;   // SpinTires.exe 0x00cc7f0c
extern u8 g_AG_00CC7F3C;   // SpinTires.exe 0x00cc7f3c
extern u8 g_AG_00CC7F6C;   // SpinTires.exe 0x00cc7f6c
extern u8 g_AG_00CC7F9C;   // SpinTires.exe 0x00cc7f9c
extern u8 g_AG_00CC7FCC;   // SpinTires.exe 0x00cc7fcc
extern u8 g_AG_00CC7FFC;   // SpinTires.exe 0x00cc7ffc
extern u8 g_AG_00CC802C;   // SpinTires.exe 0x00cc802c
extern u8 g_AG_00C0FB44;   // SpinTires.exe 0x00c0fb44
extern u8 g_AG_00CC8770;   // SpinTires.exe 0x00cc8770

namespace exe_ag {

// ===========================================================================
// (begin, last, limit) triples: ctor clears begin/last, limit = 0x80000000.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00800b10 ??0RangeA@exe_ag@@QAE@XZ size=23
RangeA::RangeA() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00800bd0 ??0RangeB@exe_ag@@QAE@XZ size=23
RangeB::RangeB() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00800d00 ??0RangeC@exe_ag@@QAE@XZ size=23
RangeC::RangeC() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00800d40 ??0RangeD@exe_ag@@QAE@XZ size=23
RangeD::RangeD() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008014d0 ??0RangeE@exe_ag@@QAE@XZ size=23
RangeE::RangeE() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008014f0 ??0RangeF@exe_ag@@QAE@XZ size=23
RangeF::RangeF() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008016b0 ??0RangeG@exe_ag@@QAE@XZ size=23
RangeG::RangeG() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008016d0 ??0RangeH@exe_ag@@QAE@XZ size=23
RangeH::RangeH() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00801f20 ??0RangeI@exe_ag@@QAE@XZ size=23
RangeI::RangeI() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00801f40 ??0RangeJ@exe_ag@@QAE@XZ size=23
RangeJ::RangeJ() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008064b0 ??0RangeK@exe_ag@@QAE@XZ size=23
RangeK::RangeK() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00806670 ??0RangeL@exe_ag@@QAE@XZ size=23
RangeL::RangeL() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
}

// ===========================================================================
// Byte-addressed table accessors: base + index * element size.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00800b30 ?At@Table96@exe_ag@@QAEPAXH@Z size=15
void* Table96::At(int index) {
    return m_data + index * 0x60;
}

// FUNCTION: SpinTires.exe 0x00800b40 ?At@Table4A@exe_ag@@QAEPAXH@Z size=12
void* Table4A::At(int index) {
    return m_data + index * 0x04;
}

// FUNCTION: SpinTires.exe 0x00800d20 ?At@Table32A@exe_ag@@QAEPAXH@Z size=12
void* Table32A::At(int index) {
    return m_data + index * 0x20;
}

// FUNCTION: SpinTires.exe 0x00800d30 ?At@Table32B@exe_ag@@QAEPAXH@Z size=12
void* Table32B::At(int index) {
    return m_data + index * 0x20;
}

// FUNCTION: SpinTires.exe 0x00800d60 ?At@Table4B@exe_ag@@QAEPAXH@Z size=12
void* Table4B::At(int index) {
    return m_data + index * 0x04;
}

// FUNCTION: SpinTires.exe 0x00800d70 ?At@Table4C@exe_ag@@QAEPAXH@Z size=12
void* Table4C::At(int index) {
    return m_data + index * 0x04;
}

// FUNCTION: SpinTires.exe 0x008016f0 ?At@Table48@exe_ag@@QAEPAXH@Z size=15
void* Table48::At(int index) {
    return m_data + index * 0x30;
}

// FUNCTION: SpinTires.exe 0x008064d0 ?At@Table224@exe_ag@@QAEPAXH@Z size=15
void* Table224::At(int index) {
    return m_data + index * 0xE0;
}

// FUNCTION: SpinTires.exe 0x008074a0 ?At@Table12@exe_ag@@QAEPAXH@Z size=15
void* Table12::At(int index) {
    return m_data + index * 0x0C;
}

// ===========================================================================
// Count words at +0x04.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00808230 ?Clear@CountA@exe_ag@@QAEXXZ size=8
void CountA::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x00808240 ?Clear@CountB@exe_ag@@QAEXXZ size=8
void CountB::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x0080adb0 ?Clear@CountC@exe_ag@@QAEXXZ size=8
void CountC::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x0080adc0 ?Clear@CountD@exe_ag@@QAEXXZ size=8
void CountD::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x0080add0 ?Clear@CountE@exe_ag@@QAEXXZ size=8
void CountE::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x0080ade0 ?Clear@CountF@exe_ag@@QAEXXZ size=8
void CountF::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x0080adf0 ?Clear@CountG@exe_ag@@QAEXXZ size=8
void CountG::Clear() {
    m_count = 0;
}

// ===========================================================================
// Flag words at +0x08: low 30 bits are the value.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00807cf0 ?GetFlags@BitsA@exe_ag@@QBEIXZ size=9
u32 BitsA::GetFlags() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00807d40 ?GetFlags@BitsB@exe_ag@@QBEIXZ size=9
u32 BitsB::GetFlags() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00807d70 ?GetFlags@BitsC@exe_ag@@QBEIXZ size=9
u32 BitsC::GetFlags() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00807da0 ?GetFlags@BitsD@exe_ag@@QBEIXZ size=9
u32 BitsD::GetFlags() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00807dd0 ?GetFlags@BitsE@exe_ag@@QBEIXZ size=9
u32 BitsE::GetFlags() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00807e00 ?GetFlags@BitsF@exe_ag@@QBEIXZ size=9
u32 BitsF::GetFlags() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0080a790 ?GetFlags@BitsG@exe_ag@@QBEIXZ size=9
u32 BitsG::GetFlags() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0080a7d0 ?GetFlags@BitsH@exe_ag@@QBEIXZ size=9
u32 BitsH::GetFlags() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0080a800 ?GetFlags@BitsI@exe_ag@@QBEIXZ size=9
u32 BitsI::GetFlags() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0080a830 ?GetFlags@BitsJ@exe_ag@@QBEIXZ size=9
u32 BitsJ::GetFlags() const {
    return m_flags & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0080a860 ?GetFlags@BitsK@exe_ag@@QBEIXZ size=9
u32 BitsK::GetFlags() const {
    return m_flags & 0x3FFFFFFF;
}

// ===========================================================================
// Single-word slots: Set() stores its argument.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x008161b0 ?Set@SlotA@exe_ag@@QAEXI@Z size=9
void SlotA::Set(u32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x008161e0 ?Set@SlotB@exe_ag@@QAEXI@Z size=9
void SlotB::Set(u32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00816210 ?Set@SlotC@exe_ag@@QAEXI@Z size=9
void SlotC::Set(u32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00816240 ?Set@SlotD@exe_ag@@QAEXI@Z size=9
void SlotD::Set(u32 v) {
    m_value = v;
}

// ===========================================================================
// Member-wise copies (copy constructors; retail keeps this in eax).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00800b80 ??0Copy48@exe_ag@@QAE@ABU01@@Z size=79
Copy48::Copy48(const Copy48& src) :
    m_w0(src.m_w0),   m_w1(src.m_w1),   m_w2(src.m_w2),   m_w3(src.m_w3),
    m_w4(src.m_w4),   m_w5(src.m_w5),   m_w6(src.m_w6),   m_w7(src.m_w7),
    m_w8(src.m_w8),   m_w9(src.m_w9),   m_w10(src.m_w10), m_w11(src.m_w11) {
}

// FUNCTION: SpinTires.exe 0x00801490 ??0Copy32@exe_ag@@QAE@ABU01@@Z size=57
Copy32::Copy32(const Copy32& src) :
    m_lo(src.m_lo),
    m_hi(src.m_hi) {
}

// FUNCTION: SpinTires.exe 0x00816920 ??0Copy48F@exe_ag@@QAE@ABU01@@Z size=115
Copy48F::Copy48F(const Copy48F& src) :
    m_w0(src.m_w0),   m_w1(src.m_w1),   m_w2(src.m_w2),   m_w3(src.m_w3),
    m_w4(src.m_w4),   m_w5(src.m_w5),   m_w6(src.m_w6),   m_w7(src.m_w7),
    m_w8(src.m_w8),   m_w9(src.m_w9),   m_w10(src.m_w10), m_w11(src.m_w11),
    m_w12(src.m_w12), m_w13(src.m_w13), m_w14(src.m_w14), m_w15(src.m_w15),
    m_f(src.m_f),
    m_g(src.m_g) {
}

// ===========================================================================
// Float initialisation.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00800db0 ??0F8@exe_ag@@QAE@XZ size=28
F8::F8() {
    for (int i = 0; i < 8; i++) {
        m_v[i] = 0.0f;
    }
}

// FUNCTION: SpinTires.exe 0x008065c0 ?Init@F9@exe_ag@@QAEXXZ size=29
void F9::Init() {
    for (int i = 0; i < 9; i++) {
        m_v[i] = 0.0f;
    }
}

// FUNCTION: SpinTires.exe 0x008065e0 ??0F18@exe_ag@@QAE@XZ size=58
F18::F18() {
    m_v[0] = 0.0f;  m_v[1] = 0.0f;  m_v[2] = 0.0f;  m_v[3] = 0.0f;  m_v[4] = 0.0f;  m_v[5] = 0.0f;
    m_v[6] = 0.0f;  m_v[7] = 0.0f;  m_v[8] = 0.0f;  m_v[9] = 0.0f;  m_v[10] = 0.0f; m_v[11] = 0.0f;
    m_v[12] = 0.0f; m_v[13] = 0.0f; m_v[14] = 0.0f; m_v[15] = 0.0f; m_v[16] = 0.0f; m_v[17] = 0.0f;
}

// Residue: target `<nop>` vs base `mov [ecx+0x30], eax` (register/schedule).
// FUNCTION: SpinTires.exe 0x00806620 ?Init@Mixed@exe_ag@@QAEXXZ size=67
void Mixed::Init() {
    m_f[0] = 0.0f; m_f[1] = 0.0f; m_f[2] = 0.0f; m_f[3] = 0.0f;
    m_f[4] = 0.0f; m_f[5] = 0.0f; m_f[6] = 0.0f; m_f[7] = 0.0f;
    m_f[8] = 0.0f; m_f[9] = 0.0f; m_f[10] = 0.0f; m_f[11] = 0.0f;
    m_x = 0;
    m_y = 0;
    m_g[0] = 0.0f; m_g[1] = 0.0f; m_g[2] = 0.0f;
    m_g[3] = 0.0f; m_g[4] = 0.0f; m_g[5] = 0.0f;
    m_b = 0;
}

// ---------------------------------------------------------------------------
// Two float members initialised from global constants.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00816400 ?Init@PairF@exe_ag@@QAEXXZ size=18
// RELOC: 0x2 DIR32 _g_AG_F_816400a
// RELOC: 0xa DIR32 _g_AG_F_816400b
void PairF::Init() {
    m_a = g_AG_F_816400a;
    m_b = g_AG_F_816400b;
}

// ---------------------------------------------------------------------------
// Four floats negated from global constants, then eight floats cleared.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00816a00 ?Init@MatX@exe_ag@@QAEXXZ size=70
// RELOC: 0x2 DIR32 _g_AG_F_816a00a
// RELOC: 0xd DIR32 _g_AG_F_816a00b
// RELOC: 0x18 DIR32 _g_AG_F_816a00c
// RELOC: 0x23 DIR32 _g_AG_F_816a00d
void MatX::Init() {
    m_b[0] = -g_AG_F_816a00a;
    m_b[1] = -g_AG_F_816a00b;
    m_b[2] = -g_AG_F_816a00c;
    m_b[3] = -g_AG_F_816a00d;
    for (int i = 0; i < 8; i++) {
        m_a[i] = 0.0f;
    }
}

// ===========================================================================
// Float comparison with an out parameter.
// ===========================================================================

// Residue: target `mov eax, [esp+0x4]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00800b50 ?Compare@FCmp@exe_ag@@QAEXPA_NPAU12@@Z size=37
void FCmp::Compare(bool* result, FCmp* other) {
    bool less = m_f < other->m_f;
    *result = less;
}

// FUNCTION: SpinTires.exe 0x008162a0 ?Compare@FCmp1@exe_ag@@QBE_NPBU12@@Z size=30
bool FCmp1::Compare(const FCmp1* other) const {
    return m_f >= other->m_f;
}

// ===========================================================================
// Hash table slot lookup.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00800dd0 ?At@HashTable@exe_ag@@QAEPAXH@Z size=22
void* HashTable::At(int index) {
    return m_table + ((m_cur + index) % m_count) * 0x20;
}

// ===========================================================================
// Addition helper.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00800da0 _FUN_00800da0 size=11
extern "C" int __cdecl FUN_00800da0(int a, int b) {
    return a + b;
}

// ===========================================================================
// Record resets: word at +0x36, then the dword pair at +0x24/+0x28.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x008076a0 ?Reset@Item80A@exe_ag@@QAEXXZ size=13
void Item80A::Reset() {
    m_c = 0;
    m_a = 0;
    m_b = 0;
}

// FUNCTION: SpinTires.exe 0x00807e60 ?Reset@Item80B@exe_ag@@QAEXXZ size=13
void Item80B::Reset() {
    m_c = 0;
    m_a = 0;
    m_b = 0;
}

// FUNCTION: SpinTires.exe 0x00807890 _FUN_00807890 size=17
extern "C" void __cdecl FUN_00807890(Item80A* item) {
    item->m_c = 0;
    item->m_a = 0;
    item->m_b = 0;
}

// FUNCTION: SpinTires.exe 0x008078b0 _FUN_008078b0 size=11
extern "C" void __cdecl FUN_008078b0(Item8* item) {
    item->m_b = 0;
}

// ===========================================================================
// Array clears over the 0x40-byte records.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00808290 _FUN_00808290 size=53
extern "C" void __cdecl FUN_00808290(Item64* items, int count) {
    for (int i = count - 1; i >= 0; --i) {
        items[i].m_c = 0;
        items[i].m_a = 0;
        items[i].m_b = 0;
    }
}

// FUNCTION: SpinTires.exe 0x008082d0 _FUN_008082d0 size=31
extern "C" void __cdecl FUN_008082d0(Item8* items, int count) {
    for (int i = count - 1; i >= 0; --i) {
        items[i].m_b = 0;
    }
}

// Residue: target `mov eax, [ecx]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00808330 ?Clear@Pool64@exe_ag@@QAEXXZ size=56
void Pool64::Clear() {
    for (s32 i = m_count - 1; i >= 0; --i) {
        m_items[i].m_c = 0;
        m_items[i].m_a = 0;
        m_items[i].m_b = 0;
    }
    m_count = 0;
}

// Residue: target `sub eax, 0x1` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00808370 ?Clear@Pool8@exe_ag@@QAEXXZ size=38
void Pool8::Clear() {
    Item8* p = &m_items[m_count - 1];
    for (s32 i = m_count - 1; i >= 0; --i, --p) {
        p->m_b = 0;
    }
    m_count = 0;
}

// ===========================================================================
// Pointer ranges with a flag bit: ctor stores begin/end and flags|0x80000000.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x008064e0 ??0PtrRangeA@exe_ag@@QAE@III@Z size=31
PtrRangeA::PtrRangeA(u32 begin, u32 end, u32 flags) {
    m_begin = begin;
    m_end = end;
    m_flags = flags | 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00806500 ??0PtrRangeB@exe_ag@@QAE@III@Z size=31
PtrRangeB::PtrRangeB(u32 begin, u32 end, u32 flags) {
    m_begin = begin;
    m_end = end;
    m_flags = flags | 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00806690 ??0PtrRangeC@exe_ag@@QAE@III@Z size=31
PtrRangeC::PtrRangeC(u32 begin, u32 end, u32 flags) {
    m_begin = begin;
    m_end = end;
    m_flags = flags | 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008066b0 ??0PtrRangeD@exe_ag@@QAE@III@Z size=31
PtrRangeD::PtrRangeD(u32 begin, u32 end, u32 flags) {
    m_begin = begin;
    m_end = end;
    m_flags = flags | 0x80000000;
}

// ===========================================================================
// Inline-buffer vectors.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00807320 ??0InlineVecA@exe_ag@@QAE@I@Z size=24
InlineVecA::InlineVecA(u32 n) {
    m_data = m_buf;
    m_size = n;
    m_capacity = 0x80000020;
}

// FUNCTION: SpinTires.exe 0x00807340 ??0InlineVecB@exe_ag@@QAE@I@Z size=24
InlineVecB::InlineVecB(u32 n) {
    m_data = m_buf;
    m_size = n;
    m_capacity = 0x80000020;
}

// FUNCTION: SpinTires.exe 0x00807360 ??0InlineVecC@exe_ag@@QAE@I@Z size=24
InlineVecC::InlineVecC(u32 n) {
    m_data = m_buf;
    m_size = n;
    m_capacity = 0x80000010;
}

// FUNCTION: SpinTires.exe 0x00807380 ??0InlineVecD@exe_ag@@QAE@XZ size=23
InlineVecD::InlineVecD() {
    m_data = m_buf;
    m_size = 0;
    m_capacity = 0x80000020;
}

// ===========================================================================
// Vtable stores (base-class destructor/constructor fragments).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x008075a0 ??0VtA@exe_ag@@QAE@I@Z size=11
// RELOC: 0x4 DIR32 _g_AG_Vtbl_8075a0
// The body never reads `unused`; retail still cleans one stack argument (ret 4).
VtA::VtA(u32 unused) {
    m_vtbl = &g_AG_Vtbl_8075a0;
}

// FUNCTION: SpinTires.exe 0x008075c0 _FUN_008075c0 size=15
// RELOC: 0xa DIR32 _g_AG_Vtbl_8075c0
extern "C" void __cdecl FUN_008075c0(VtA* p) {
    if (p != 0) {
        p->m_vtbl = &g_AG_Vtbl_8075c0;
    }
}

// FUNCTION: SpinTires.exe 0x00809e40 _FUN_00809e40 size=15
// RELOC: 0xa DIR32 _g_AG_Vtbl_809e40
extern "C" void __cdecl FUN_00809e40(VtA* p) {
    if (p != 0) {
        p->m_vtbl = &g_AG_Vtbl_809e40;
    }
}

// FUNCTION: SpinTires.exe 0x0080bf80 ??0VtB@exe_ag@@QAE@I@Z size=11
// RELOC: 0x4 DIR32 _g_AG_Vtbl_80bf80
// As VtA: one stack argument is cleaned but never read.
VtB::VtB(u32 unused) {
    m_vtbl = &g_AG_Vtbl_80bf80;
}

// ===========================================================================
// Two-array pool reset: the 0x50-byte records first, then the 0x40-byte ones.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x008165d0 ?Reset@Pool2@exe_ag@@QAEXXZ size=64
void Pool2::Reset() {
    for (s32 i = 0; i < m_count50; i++) {
        m_rec50[i].m_state = 0;
    }
    for (s32 i = 0; i < m_count40; i++) {
        m_rec40[i].m_state = 0;
    }
}

// ===========================================================================
// Slot ring: Push() takes the next slot and clears its state dword.
// ===========================================================================

// Residue: target `mov edx, [ecx+0x8]` vs base `mov eax, [ecx+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008167f0 ?Push@SlotPool@exe_ag@@QAEXXZ size=24
void SlotPool::Push() {
    Slot64* slot = &m_items[m_count++];
    slot->m_state = 0;
}

// ===========================================================================
// Record copy-out with the w component forced to zero.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x0081d070 ?Get@CopyElem@exe_ag@@QAEXPAUMat4x2@2@@Z size=62
void CopyElem::Get(Mat4x2* out) {
    Mat4x2* src = &m_items[m_index];
    out->m_f0 = src->m_f0;
    out->m_f1 = src->m_f1;
    out->m_f2 = src->m_f2;
    out->m_f3 = 0.0f;
    out->m_w0 = src->m_w0;
    out->m_w1 = src->m_w1;
    out->m_w2 = src->m_w2;
    out->m_w3 = src->m_w3;
}

// ===========================================================================
// Handle table lookups (u16 index in the high half of the handle).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x0081c900 ?Get@HandleTable@exe_ag@@QAEIII@Z size=38
u32 HandleTable::Get(u32 handle, u32 extra) {
    u16 index = (u16)(handle >> 16);
    if (index == 0xffff) {
        return 0;
    }
    return m_items[index].m_28;
}

// Residue: target `jne short 0x42` vs base `je short 0x51` (control-flow).
// FUNCTION: SpinTires.exe 0x0081caa0 ?Get2@HandleTable@exe_ag@@QAEIII@Z size=105
u32 HandleTable::Get2(u32 handle, u32 extra) {
    u16 index = (u16)(handle >> 16);
    if (index == 0xffff) {
        return 0;
    }
    HandleItem* item = &m_items[index];
    u32 flag = item->m_w36 & 0x04;
    Node* node = item->m_node;
    if (item->m_b20 & 0x80) {
        if (flag != 0) {
            return m_map[item->m_idx38 * 3]->m_04;
        }
        return node->m_p38[1];
    }
    if (flag != 0) {
        return item->m_idx38;
    }
    return node->m_18;
}

// Residue: target `mov eax, 0x1` vs base `mov al, 0x1` (register/schedule).
// FUNCTION: SpinTires.exe 0x0081cca0 ?Set@HandleTable@exe_ag@@QAE_NII@Z size=136
bool HandleTable::Set(u32 handle, u32 value) {
    u16 index = (u16)(handle >> 16);
    if (index == 0xffff) {
        return true;
    }
    HandleItem* item = &m_items[index];
    u32 flag = item->m_w36 & 0x04;
    Node* node = item->m_node;
    if (item->m_b20 & 0x80) {
        if (flag != 0) {
            m_map[item->m_idx38 * 3]->m_04 = value;
            return false;
        }
        node->m_p38[1] = value;
        return false;
    }
    if (flag != 0) {
        item->m_idx38 = value;
        return false;
    }
    node->m_18 = value;
    return false;
}

// ===========================================================================
// Constructed object with a vtable.
// ===========================================================================

// Residue: target `fld st, dword ptr [_g_AG_F_800700]` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x00800700 ??0Obj700@exe_ag@@QAE@XZ size=82
// RELOC: 0x2 DIR32 _g_AG_F_800700
// RELOC: 0xa DIR32 _g_AG_Vtbl_800700
// RELOC: 0x32 DIR32 _g_AG_Data_800700_24a
// RELOC: 0x39 DIR32 _g_AG_Data_800700_1c
// RELOC: 0x40 DIR32 _g_AG_Data_800700_24b
// +0x24 is written twice: the retail ctor initialises a base subobject's
// vtable there and then overwrites it with another.
Obj700::Obj700() {
    m_vtbl = &g_AG_Vtbl_800700;
    m_w06 = 1;
    m_18 = 0x80000000;
    m_10 = 0;
    m_14 = 0;
    m_w22 = 1;
    m_24 = (u32)&g_AG_Data_800700_24a;
    m_1C = (u32)&g_AG_Data_800700_1c;
    m_24 = (u32)&g_AG_Data_800700_24b;
    m_2C = m_30 = g_AG_F_800700;
    m_b08 = 0;
    m_b09 = 2;
}

// ===========================================================================
// Constructed object with a vtable.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00801330 ??0Obj1330@exe_ag@@QAE@XZ size=39
// RELOC: 0xf DIR32 _g_AG_Vtbl_801330
// Store order mirrors the retail schedule (the +0x06 word is written first).
Obj1330::Obj1330() {
    m_w06 = 1;
    m_vtbl = &g_AG_Vtbl_801330;
    m_10 = 0;
    m_18 = 0x80000000;
    m_0C = 0;
    m_08 = 0;
    m_14 = 0;
}

// ===========================================================================
// Fill helper: copies the same 0x20-byte value into every element of an
// array, skipping null slots.
// ===========================================================================

// Residue: target `mov ecx, [esp+0x8]` vs base `mov edx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00801510 _FUN_00801510 size=48
extern "C" void __cdecl FUN_00801510(Elem32* dst, int count, const Elem32* src) {
    if (count > 0) {
        do {
            if (dst != 0) {
                *dst = *src;
            }
            ++dst;
        } while (--count);
    }
}

// ===========================================================================
// Threshold predicate.
// ===========================================================================

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00816610 ?Check@Cmp37@exe_ag@@QAEXPA_N@Z size=16
void Cmp37::Check(bool* out) {
    *out = m_value < 0x37;
}

// ===========================================================================
// Float absolute value (x87 fabs).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00801710 _FUN_00801710 size=15
extern "C" float __cdecl FUN_00801710(float x) {
    return (float)fabs((double)x);
}

// FUNCTION: SpinTires.exe 0x008020a0 _FUN_008020a0 size=15
extern "C" float __cdecl FUN_008020a0(float x) {
    return (float)fabs((double)x);
}

// FUNCTION: SpinTires.exe 0x008117d0 _FUN_008117d0 size=15
extern "C" float __cdecl FUN_008117d0(float x) {
    return (float)fabs((double)x);
}

// FUNCTION: SpinTires.exe 0x0081bc70 _FUN_0081bc70 size=15
extern "C" float __cdecl FUN_0081bc70(float x) {
    return (float)fabs((double)x);
}

// ===========================================================================
// Fill helper over 0xE0-byte elements.
// ===========================================================================

// Residue: target `mov ecx, [esp+0x8]` vs base `mov edx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00806530 _FUN_00806530 size=53
extern "C" void __cdecl FUN_00806530(Elem224* dst, int count, const Elem224* src) {
    if (count > 0) {
        do {
            if (dst != 0) {
                *dst = *src;
            }
            ++dst;
        } while (--count);
    }
}

// ===========================================================================
// Object with a vtable at +0x00, a word at +0x06, a float at +0x08 and a
// word at +0x0C.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x0081bb90 ??0Obj1bb90@exe_ag@@QAE@EM@Z size=37
// RELOC: 0x1a DIR32 _g_AG_Vtbl_81bb90
Obj1bb90::Obj1bb90(u8 a, float f) {
    m_w06 = 1;
    m_f08 = f;
    m_vtbl = &g_AG_Vtbl_81bb90;
    m_w0C = a;
}

// FUNCTION: SpinTires.exe 0x0081bbc0 ?SetFlag@Obj1bb90@exe_ag@@QAEXXZ size=10
void Obj1bb90::SetFlag() {
    m_w0C |= 0x200;
}

// ===========================================================================
// Empty bodies: the retail function is a bare `ret`.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00800c70 _FUN_00800c70 size=1
extern "C" void FUN_00800c70(void) {}
// FUNCTION: SpinTires.exe 0x00800d90 _FUN_00800d90 size=1
extern "C" void FUN_00800d90(void) {}
// FUNCTION: SpinTires.exe 0x00801700 _FUN_00801700 size=1
extern "C" void FUN_00801700(void) {}
// FUNCTION: SpinTires.exe 0x00806710 _FUN_00806710 size=1
extern "C" void FUN_00806710(void) {}
// FUNCTION: SpinTires.exe 0x00807580 _FUN_00807580 size=1
extern "C" void FUN_00807580(void) {}
// FUNCTION: SpinTires.exe 0x00807670 _FUN_00807670 size=1
extern "C" void FUN_00807670(void) {}
// FUNCTION: SpinTires.exe 0x00807680 _FUN_00807680 size=1
extern "C" void FUN_00807680(void) {}
// FUNCTION: SpinTires.exe 0x008077e0 _FUN_008077e0 size=1
extern "C" void FUN_008077e0(void) {}
// FUNCTION: SpinTires.exe 0x008077f0 _FUN_008077f0 size=1
extern "C" void FUN_008077f0(void) {}
// FUNCTION: SpinTires.exe 0x008078c0 _FUN_008078c0 size=1
extern "C" void FUN_008078c0(void) {}
// FUNCTION: SpinTires.exe 0x00807910 _FUN_00807910 size=1
extern "C" void FUN_00807910(void) {}
// FUNCTION: SpinTires.exe 0x00807970 _FUN_00807970 size=1
extern "C" void FUN_00807970(void) {}
// FUNCTION: SpinTires.exe 0x00807980 _FUN_00807980 size=1
extern "C" void FUN_00807980(void) {}
// FUNCTION: SpinTires.exe 0x00807990 _FUN_00807990 size=1
extern "C" void FUN_00807990(void) {}
// FUNCTION: SpinTires.exe 0x008079a0 _FUN_008079a0 size=1
extern "C" void FUN_008079a0(void) {}
// FUNCTION: SpinTires.exe 0x008079c0 _FUN_008079c0 size=1
extern "C" void FUN_008079c0(void) {}
// FUNCTION: SpinTires.exe 0x00807a20 _FUN_00807a20 size=1
extern "C" void FUN_00807a20(void) {}
// FUNCTION: SpinTires.exe 0x00807a30 _FUN_00807a30 size=1
extern "C" void FUN_00807a30(void) {}
// FUNCTION: SpinTires.exe 0x00807ad0 _FUN_00807ad0 size=1
extern "C" void FUN_00807ad0(void) {}
// FUNCTION: SpinTires.exe 0x00807b40 _FUN_00807b40 size=1
extern "C" void FUN_00807b40(void) {}
// FUNCTION: SpinTires.exe 0x00807b60 _FUN_00807b60 size=1
extern "C" void FUN_00807b60(void) {}
// FUNCTION: SpinTires.exe 0x00807b80 _FUN_00807b80 size=1
extern "C" void FUN_00807b80(void) {}
// FUNCTION: SpinTires.exe 0x00807b90 _FUN_00807b90 size=1
extern "C" void FUN_00807b90(void) {}
// FUNCTION: SpinTires.exe 0x00807c90 _FUN_00807c90 size=1
extern "C" void FUN_00807c90(void) {}
// FUNCTION: SpinTires.exe 0x00807ca0 _FUN_00807ca0 size=1
extern "C" void FUN_00807ca0(void) {}
// FUNCTION: SpinTires.exe 0x00807cb0 _FUN_00807cb0 size=1
extern "C" void FUN_00807cb0(void) {}
// FUNCTION: SpinTires.exe 0x00807cc0 _FUN_00807cc0 size=1
extern "C" void FUN_00807cc0(void) {}
// FUNCTION: SpinTires.exe 0x00807cd0 _FUN_00807cd0 size=1
extern "C" void FUN_00807cd0(void) {}
// FUNCTION: SpinTires.exe 0x00807ce0 _FUN_00807ce0 size=1
extern "C" void FUN_00807ce0(void) {}
// FUNCTION: SpinTires.exe 0x00807d00 _FUN_00807d00 size=1
extern "C" void FUN_00807d00(void) {}
// FUNCTION: SpinTires.exe 0x00807d10 _FUN_00807d10 size=1
extern "C" void FUN_00807d10(void) {}
// FUNCTION: SpinTires.exe 0x008097e0 _FUN_008097e0 size=1
extern "C" void FUN_008097e0(void) {}
// FUNCTION: SpinTires.exe 0x008097f0 _FUN_008097f0 size=1
extern "C" void FUN_008097f0(void) {}
// FUNCTION: SpinTires.exe 0x00809810 _FUN_00809810 size=1
extern "C" void FUN_00809810(void) {}
// FUNCTION: SpinTires.exe 0x00809830 _FUN_00809830 size=1
extern "C" void FUN_00809830(void) {}
// FUNCTION: SpinTires.exe 0x00809850 _FUN_00809850 size=1
extern "C" void FUN_00809850(void) {}
// FUNCTION: SpinTires.exe 0x00809870 _FUN_00809870 size=1
extern "C" void FUN_00809870(void) {}
// FUNCTION: SpinTires.exe 0x00809880 _FUN_00809880 size=1
extern "C" void FUN_00809880(void) {}
// FUNCTION: SpinTires.exe 0x00809890 _FUN_00809890 size=1
extern "C" void FUN_00809890(void) {}
// FUNCTION: SpinTires.exe 0x008098b0 _FUN_008098b0 size=1
extern "C" void FUN_008098b0(void) {}
// FUNCTION: SpinTires.exe 0x008098d0 _FUN_008098d0 size=1
extern "C" void FUN_008098d0(void) {}
// FUNCTION: SpinTires.exe 0x008098e0 _FUN_008098e0 size=1
extern "C" void FUN_008098e0(void) {}
// FUNCTION: SpinTires.exe 0x00809970 _FUN_00809970 size=1
extern "C" void FUN_00809970(void) {}
// FUNCTION: SpinTires.exe 0x00809990 _FUN_00809990 size=1
extern "C" void FUN_00809990(void) {}
// FUNCTION: SpinTires.exe 0x008099b0 _FUN_008099b0 size=1
extern "C" void FUN_008099b0(void) {}
// FUNCTION: SpinTires.exe 0x008099d0 _FUN_008099d0 size=1
extern "C" void FUN_008099d0(void) {}
// FUNCTION: SpinTires.exe 0x008099f0 _FUN_008099f0 size=1
extern "C" void FUN_008099f0(void) {}
// FUNCTION: SpinTires.exe 0x00809a50 _FUN_00809a50 size=1
extern "C" void FUN_00809a50(void) {}
// FUNCTION: SpinTires.exe 0x00809a60 _FUN_00809a60 size=1
extern "C" void FUN_00809a60(void) {}
// FUNCTION: SpinTires.exe 0x00809a70 _FUN_00809a70 size=1
extern "C" void FUN_00809a70(void) {}
// FUNCTION: SpinTires.exe 0x00809a80 _FUN_00809a80 size=1
extern "C" void FUN_00809a80(void) {}
// FUNCTION: SpinTires.exe 0x00809a90 _FUN_00809a90 size=1
extern "C" void FUN_00809a90(void) {}
// FUNCTION: SpinTires.exe 0x00809af0 _FUN_00809af0 size=1
extern "C" void FUN_00809af0(void) {}
// FUNCTION: SpinTires.exe 0x00809b50 _FUN_00809b50 size=1
extern "C" void FUN_00809b50(void) {}
// FUNCTION: SpinTires.exe 0x00809ba0 _FUN_00809ba0 size=1
extern "C" void FUN_00809ba0(void) {}
// FUNCTION: SpinTires.exe 0x00809c00 _FUN_00809c00 size=1
extern "C" void FUN_00809c00(void) {}
// FUNCTION: SpinTires.exe 0x00809c60 _FUN_00809c60 size=1
extern "C" void FUN_00809c60(void) {}
// FUNCTION: SpinTires.exe 0x00809cb0 _FUN_00809cb0 size=1
extern "C" void FUN_00809cb0(void) {}
// FUNCTION: SpinTires.exe 0x00809d10 _FUN_00809d10 size=1
extern "C" void FUN_00809d10(void) {}
// FUNCTION: SpinTires.exe 0x00809d70 _FUN_00809d70 size=1
extern "C" void FUN_00809d70(void) {}
// FUNCTION: SpinTires.exe 0x00809dc0 _FUN_00809dc0 size=1
extern "C" void FUN_00809dc0(void) {}
// FUNCTION: SpinTires.exe 0x00809dd0 _FUN_00809dd0 size=1
extern "C" void FUN_00809dd0(void) {}
// FUNCTION: SpinTires.exe 0x00809de0 _FUN_00809de0 size=1
extern "C" void FUN_00809de0(void) {}
// FUNCTION: SpinTires.exe 0x00809df0 _FUN_00809df0 size=1
extern "C" void FUN_00809df0(void) {}
// FUNCTION: SpinTires.exe 0x00809e00 _FUN_00809e00 size=1
extern "C" void FUN_00809e00(void) {}
// FUNCTION: SpinTires.exe 0x00809e10 _FUN_00809e10 size=1
extern "C" void FUN_00809e10(void) {}
// FUNCTION: SpinTires.exe 0x00809e20 _FUN_00809e20 size=1
extern "C" void FUN_00809e20(void) {}
// FUNCTION: SpinTires.exe 0x00809e30 _FUN_00809e30 size=1
extern "C" void FUN_00809e30(void) {}
// FUNCTION: SpinTires.exe 0x00809e60 _FUN_00809e60 size=1
extern "C" void FUN_00809e60(void) {}
// FUNCTION: SpinTires.exe 0x00809e70 _FUN_00809e70 size=1
extern "C" void FUN_00809e70(void) {}
// FUNCTION: SpinTires.exe 0x00809e80 _FUN_00809e80 size=1
extern "C" void FUN_00809e80(void) {}
// FUNCTION: SpinTires.exe 0x00809e90 _FUN_00809e90 size=1
extern "C" void FUN_00809e90(void) {}
// FUNCTION: SpinTires.exe 0x00809ef0 _FUN_00809ef0 size=1
extern "C" void FUN_00809ef0(void) {}
// FUNCTION: SpinTires.exe 0x00809f50 _FUN_00809f50 size=1
extern "C" void FUN_00809f50(void) {}
// FUNCTION: SpinTires.exe 0x00809fa0 _FUN_00809fa0 size=1
extern "C" void FUN_00809fa0(void) {}
// FUNCTION: SpinTires.exe 0x00809fb0 _FUN_00809fb0 size=1
extern "C" void FUN_00809fb0(void) {}
// FUNCTION: SpinTires.exe 0x00809fc0 _FUN_00809fc0 size=1
extern "C" void FUN_00809fc0(void) {}
// FUNCTION: SpinTires.exe 0x00809fd0 _FUN_00809fd0 size=1
extern "C" void FUN_00809fd0(void) {}
// FUNCTION: SpinTires.exe 0x00809fe0 _FUN_00809fe0 size=1
extern "C" void FUN_00809fe0(void) {}
// FUNCTION: SpinTires.exe 0x00809ff0 _FUN_00809ff0 size=1
extern "C" void FUN_00809ff0(void) {}
// FUNCTION: SpinTires.exe 0x0080a000 _FUN_0080a000 size=1
extern "C" void FUN_0080a000(void) {}
// FUNCTION: SpinTires.exe 0x0080a010 _FUN_0080a010 size=1
extern "C" void FUN_0080a010(void) {}
// FUNCTION: SpinTires.exe 0x0080a5e0 _FUN_0080a5e0 size=1
extern "C" void FUN_0080a5e0(void) {}
// FUNCTION: SpinTires.exe 0x0080a600 _FUN_0080a600 size=1
extern "C" void FUN_0080a600(void) {}
// FUNCTION: SpinTires.exe 0x0080a620 _FUN_0080a620 size=1
extern "C" void FUN_0080a620(void) {}
// FUNCTION: SpinTires.exe 0x0080a640 _FUN_0080a640 size=1
extern "C" void FUN_0080a640(void) {}
// FUNCTION: SpinTires.exe 0x0080a660 _FUN_0080a660 size=1
extern "C" void FUN_0080a660(void) {}
// FUNCTION: SpinTires.exe 0x0080a680 _FUN_0080a680 size=1
extern "C" void FUN_0080a680(void) {}
// FUNCTION: SpinTires.exe 0x0080a6a0 _FUN_0080a6a0 size=1
extern "C" void FUN_0080a6a0(void) {}
// FUNCTION: SpinTires.exe 0x0080a6c0 _FUN_0080a6c0 size=1
extern "C" void FUN_0080a6c0(void) {}
// FUNCTION: SpinTires.exe 0x0080a740 _FUN_0080a740 size=1
extern "C" void FUN_0080a740(void) {}
// FUNCTION: SpinTires.exe 0x0080a750 _FUN_0080a750 size=1
extern "C" void FUN_0080a750(void) {}
// FUNCTION: SpinTires.exe 0x0080a760 _FUN_0080a760 size=1
extern "C" void FUN_0080a760(void) {}
// FUNCTION: SpinTires.exe 0x0080a770 _FUN_0080a770 size=1
extern "C" void FUN_0080a770(void) {}
// FUNCTION: SpinTires.exe 0x0080a780 _FUN_0080a780 size=1
extern "C" void FUN_0080a780(void) {}
// FUNCTION: SpinTires.exe 0x0080a7c0 _FUN_0080a7c0 size=1
extern "C" void FUN_0080a7c0(void) {}
// FUNCTION: SpinTires.exe 0x0080a890 _FUN_0080a890 size=1
extern "C" void FUN_0080a890(void) {}
// FUNCTION: SpinTires.exe 0x0080a8a0 _FUN_0080a8a0 size=1
extern "C" void FUN_0080a8a0(void) {}
// FUNCTION: SpinTires.exe 0x0080a8b0 _FUN_0080a8b0 size=1
extern "C" void FUN_0080a8b0(void) {}
// FUNCTION: SpinTires.exe 0x0080a8c0 _FUN_0080a8c0 size=1
extern "C" void FUN_0080a8c0(void) {}
// FUNCTION: SpinTires.exe 0x00811760 _FUN_00811760 size=1
extern "C" void FUN_00811760(void) {}
// FUNCTION: SpinTires.exe 0x0081bd40 _FUN_0081bd40 size=1
extern "C" void FUN_0081bd40(void) {}

// ===========================================================================
// Return `this`, cleaning one stack argument (`mov eax,ecx; ret 4`).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00807730 @FUN_00807730@12 size=5
extern "C" void* __fastcall FUN_00807730(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00807c20 @FUN_00807c20@12 size=5
extern "C" void* __fastcall FUN_00807c20(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00807c30 @FUN_00807c30@12 size=5
extern "C" void* __fastcall FUN_00807c30(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00807c40 @FUN_00807c40@12 size=5
extern "C" void* __fastcall FUN_00807c40(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00807c50 @FUN_00807c50@12 size=5
extern "C" void* __fastcall FUN_00807c50(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00807c60 @FUN_00807c60@12 size=5
extern "C" void* __fastcall FUN_00807c60(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00807c70 @FUN_00807c70@12 size=5
extern "C" void* __fastcall FUN_00807c70(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00807c80 @FUN_00807c80@12 size=5
extern "C" void* __fastcall FUN_00807c80(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x008081c0 @FUN_008081c0@12 size=5
extern "C" void* __fastcall FUN_008081c0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x008081d0 @FUN_008081d0@12 size=5
extern "C" void* __fastcall FUN_008081d0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x008081e0 @FUN_008081e0@12 size=5
extern "C" void* __fastcall FUN_008081e0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x008081f0 @FUN_008081f0@12 size=5
extern "C" void* __fastcall FUN_008081f0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00808200 @FUN_00808200@12 size=5
extern "C" void* __fastcall FUN_00808200(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00808210 @FUN_00808210@12 size=5
extern "C" void* __fastcall FUN_00808210(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00808220 @FUN_00808220@12 size=5
extern "C" void* __fastcall FUN_00808220(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00808810 @FUN_00808810@12 size=5
extern "C" void* __fastcall FUN_00808810(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00808820 @FUN_00808820@12 size=5
extern "C" void* __fastcall FUN_00808820(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00808980 @FUN_00808980@12 size=5
extern "C" void* __fastcall FUN_00808980(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00808990 @FUN_00808990@12 size=5
extern "C" void* __fastcall FUN_00808990(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x008089a0 @FUN_008089a0@12 size=5
extern "C" void* __fastcall FUN_008089a0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00808cf0 @FUN_00808cf0@12 size=5
extern "C" void* __fastcall FUN_00808cf0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00808d00 @FUN_00808d00@12 size=5
extern "C" void* __fastcall FUN_00808d00(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00808da0 @FUN_00808da0@12 size=5
extern "C" void* __fastcall FUN_00808da0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00808db0 @FUN_00808db0@12 size=5
extern "C" void* __fastcall FUN_00808db0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00808dc0 @FUN_00808dc0@12 size=5
extern "C" void* __fastcall FUN_00808dc0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00809580 @FUN_00809580@12 size=5
extern "C" void* __fastcall FUN_00809580(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00809590 @FUN_00809590@12 size=5
extern "C" void* __fastcall FUN_00809590(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x008095a0 @FUN_008095a0@12 size=5
extern "C" void* __fastcall FUN_008095a0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x008095b0 @FUN_008095b0@12 size=5
extern "C" void* __fastcall FUN_008095b0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00809650 @FUN_00809650@12 size=5
extern "C" void* __fastcall FUN_00809650(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x00809690 @FUN_00809690@12 size=5
extern "C" void* __fastcall FUN_00809690(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080a510 @FUN_0080a510@12 size=5
extern "C" void* __fastcall FUN_0080a510(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080a530 @FUN_0080a530@12 size=5
extern "C" void* __fastcall FUN_0080a530(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080a6d0 @FUN_0080a6d0@12 size=5
extern "C" void* __fastcall FUN_0080a6d0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080a6e0 @FUN_0080a6e0@12 size=5
extern "C" void* __fastcall FUN_0080a6e0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080a6f0 @FUN_0080a6f0@12 size=5
extern "C" void* __fastcall FUN_0080a6f0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080a700 @FUN_0080a700@12 size=5
extern "C" void* __fastcall FUN_0080a700(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080a710 @FUN_0080a710@12 size=5
extern "C" void* __fastcall FUN_0080a710(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080a720 @FUN_0080a720@12 size=5
extern "C" void* __fastcall FUN_0080a720(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080a730 @FUN_0080a730@12 size=5
extern "C" void* __fastcall FUN_0080a730(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080a8d0 @FUN_0080a8d0@12 size=5
extern "C" void* __fastcall FUN_0080a8d0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080a8e0 @FUN_0080a8e0@12 size=5
extern "C" void* __fastcall FUN_0080a8e0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080ad40 @FUN_0080ad40@12 size=5
extern "C" void* __fastcall FUN_0080ad40(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080ad50 @FUN_0080ad50@12 size=5
extern "C" void* __fastcall FUN_0080ad50(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080ad60 @FUN_0080ad60@12 size=5
extern "C" void* __fastcall FUN_0080ad60(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080ad70 @FUN_0080ad70@12 size=5
extern "C" void* __fastcall FUN_0080ad70(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080ad80 @FUN_0080ad80@12 size=5
extern "C" void* __fastcall FUN_0080ad80(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080ad90 @FUN_0080ad90@12 size=5
extern "C" void* __fastcall FUN_0080ad90(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080ada0 @FUN_0080ada0@12 size=5
extern "C" void* __fastcall FUN_0080ada0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b250 @FUN_0080b250@12 size=5
extern "C" void* __fastcall FUN_0080b250(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b260 @FUN_0080b260@12 size=5
extern "C" void* __fastcall FUN_0080b260(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b270 @FUN_0080b270@12 size=5
extern "C" void* __fastcall FUN_0080b270(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b6a0 @FUN_0080b6a0@12 size=5
extern "C" void* __fastcall FUN_0080b6a0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b6b0 @FUN_0080b6b0@12 size=5
extern "C" void* __fastcall FUN_0080b6b0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b6c0 @FUN_0080b6c0@12 size=5
extern "C" void* __fastcall FUN_0080b6c0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b710 @FUN_0080b710@12 size=5
extern "C" void* __fastcall FUN_0080b710(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b760 @FUN_0080b760@12 size=5
extern "C" void* __fastcall FUN_0080b760(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b7b0 @FUN_0080b7b0@12 size=5
extern "C" void* __fastcall FUN_0080b7b0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b800 @FUN_0080b800@12 size=5
extern "C" void* __fastcall FUN_0080b800(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b810 @FUN_0080b810@12 size=5
extern "C" void* __fastcall FUN_0080b810(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b820 @FUN_0080b820@12 size=5
extern "C" void* __fastcall FUN_0080b820(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b830 @FUN_0080b830@12 size=5
extern "C" void* __fastcall FUN_0080b830(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b880 @FUN_0080b880@12 size=5
extern "C" void* __fastcall FUN_0080b880(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b890 @FUN_0080b890@12 size=5
extern "C" void* __fastcall FUN_0080b890(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b8e0 @FUN_0080b8e0@12 size=5
extern "C" void* __fastcall FUN_0080b8e0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080b8f0 @FUN_0080b8f0@12 size=5
extern "C" void* __fastcall FUN_0080b8f0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080bd60 @FUN_0080bd60@12 size=5
extern "C" void* __fastcall FUN_0080bd60(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080bd70 @FUN_0080bd70@12 size=5
extern "C" void* __fastcall FUN_0080bd70(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080bd80 @FUN_0080bd80@12 size=5
extern "C" void* __fastcall FUN_0080bd80(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080bdd0 @FUN_0080bdd0@12 size=5
extern "C" void* __fastcall FUN_0080bdd0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080be20 @FUN_0080be20@12 size=5
extern "C" void* __fastcall FUN_0080be20(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080be70 @FUN_0080be70@12 size=5
extern "C" void* __fastcall FUN_0080be70(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080bec0 @FUN_0080bec0@12 size=5
extern "C" void* __fastcall FUN_0080bec0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080bed0 @FUN_0080bed0@12 size=5
extern "C" void* __fastcall FUN_0080bed0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080bee0 @FUN_0080bee0@12 size=5
extern "C" void* __fastcall FUN_0080bee0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080bef0 @FUN_0080bef0@12 size=5
extern "C" void* __fastcall FUN_0080bef0(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080bf00 @FUN_0080bf00@12 size=5
extern "C" void* __fastcall FUN_0080bf00(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080bf10 @FUN_0080bf10@12 size=5
extern "C" void* __fastcall FUN_0080bf10(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080bf60 @FUN_0080bf60@12 size=5
extern "C" void* __fastcall FUN_0080bf60(void* self, u32, u32) { return self; }
// FUNCTION: SpinTires.exe 0x0080bf70 @FUN_0080bf70@12 size=5
extern "C" void* __fastcall FUN_0080bf70(void* self, u32, u32) { return self; }

// ===========================================================================
// Return the second stack argument (`mov eax,[esp+8]; ret`).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00807590 _FUN_00807590 size=5
extern "C" u32 FUN_00807590(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00807690 _FUN_00807690 size=5
extern "C" u32 FUN_00807690(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x008076c0 _FUN_008076c0 size=5
extern "C" u32 FUN_008076c0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x008076d0 _FUN_008076d0 size=5
extern "C" u32 FUN_008076d0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x008076e0 _FUN_008076e0 size=5
extern "C" u32 FUN_008076e0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x008076f0 _FUN_008076f0 size=5
extern "C" u32 FUN_008076f0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00807700 _FUN_00807700 size=5
extern "C" u32 FUN_00807700(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00807710 _FUN_00807710 size=5
extern "C" u32 FUN_00807710(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00807720 _FUN_00807720 size=5
extern "C" u32 FUN_00807720(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00807740 _FUN_00807740 size=5
extern "C" u32 FUN_00807740(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00807750 _FUN_00807750 size=5
extern "C" u32 FUN_00807750(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00807bc0 _FUN_00807bc0 size=5
extern "C" u32 FUN_00807bc0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00807bd0 _FUN_00807bd0 size=5
extern "C" u32 FUN_00807bd0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00807be0 _FUN_00807be0 size=5
extern "C" u32 FUN_00807be0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00807bf0 _FUN_00807bf0 size=5
extern "C" u32 FUN_00807bf0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00807c00 _FUN_00807c00 size=5
extern "C" u32 FUN_00807c00(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00807c10 _FUN_00807c10 size=5
extern "C" u32 FUN_00807c10(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00809640 _FUN_00809640 size=5
extern "C" u32 FUN_00809640(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00809660 _FUN_00809660 size=5
extern "C" u32 FUN_00809660(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00809670 _FUN_00809670 size=5
extern "C" u32 FUN_00809670(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00809680 _FUN_00809680 size=5
extern "C" u32 FUN_00809680(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x008096a0 _FUN_008096a0 size=5
extern "C" u32 FUN_008096a0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x008096b0 _FUN_008096b0 size=5
extern "C" u32 FUN_008096b0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x008096c0 _FUN_008096c0 size=5
extern "C" u32 FUN_008096c0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x008096d0 _FUN_008096d0 size=5
extern "C" u32 FUN_008096d0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x008096e0 _FUN_008096e0 size=5
extern "C" u32 FUN_008096e0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x008096f0 _FUN_008096f0 size=5
extern "C" u32 FUN_008096f0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00809700 _FUN_00809700 size=5
extern "C" u32 FUN_00809700(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00809710 _FUN_00809710 size=5
extern "C" u32 FUN_00809710(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00809720 _FUN_00809720 size=5
extern "C" u32 FUN_00809720(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00809730 _FUN_00809730 size=5
extern "C" u32 FUN_00809730(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00809740 _FUN_00809740 size=5
extern "C" u32 FUN_00809740(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00809750 _FUN_00809750 size=5
extern "C" u32 FUN_00809750(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00809760 _FUN_00809760 size=5
extern "C" u32 FUN_00809760(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00809770 _FUN_00809770 size=5
extern "C" u32 FUN_00809770(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x00809780 _FUN_00809780 size=5
extern "C" u32 FUN_00809780(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a500 _FUN_0080a500 size=5
extern "C" u32 FUN_0080a500(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a520 _FUN_0080a520 size=5
extern "C" u32 FUN_0080a520(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a540 _FUN_0080a540 size=5
extern "C" u32 FUN_0080a540(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a550 _FUN_0080a550 size=5
extern "C" u32 FUN_0080a550(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a560 _FUN_0080a560 size=5
extern "C" u32 FUN_0080a560(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a570 _FUN_0080a570 size=5
extern "C" u32 FUN_0080a570(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a580 _FUN_0080a580 size=5
extern "C" u32 FUN_0080a580(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a590 _FUN_0080a590 size=5
extern "C" u32 FUN_0080a590(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a5a0 _FUN_0080a5a0 size=5
extern "C" u32 FUN_0080a5a0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a5b0 _FUN_0080a5b0 size=5
extern "C" u32 FUN_0080a5b0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a5c0 _FUN_0080a5c0 size=5
extern "C" u32 FUN_0080a5c0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a5d0 _FUN_0080a5d0 size=5
extern "C" u32 FUN_0080a5d0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a5f0 _FUN_0080a5f0 size=5
extern "C" u32 FUN_0080a5f0(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a610 _FUN_0080a610 size=5
extern "C" u32 FUN_0080a610(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a630 _FUN_0080a630 size=5
extern "C" u32 FUN_0080a630(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a650 _FUN_0080a650 size=5
extern "C" u32 FUN_0080a650(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a670 _FUN_0080a670 size=5
extern "C" u32 FUN_0080a670(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a690 _FUN_0080a690 size=5
extern "C" u32 FUN_0080a690(u32, u32 b) { return b; }
// FUNCTION: SpinTires.exe 0x0080a6b0 _FUN_0080a6b0 size=5
extern "C" u32 FUN_0080a6b0(u32, u32 b) { return b; }

// ===========================================================================
// Return `this` (`mov eax,ecx; ret`).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00800c30 @FUN_00800c30@4 size=3
extern "C" void* __fastcall FUN_00800c30(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00801f10 @FUN_00801f10@4 size=3
extern "C" void* __fastcall FUN_00801f10(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00806490 @FUN_00806490@4 size=3
extern "C" void* __fastcall FUN_00806490(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x008064a0 @FUN_008064a0@4 size=3
extern "C" void* __fastcall FUN_008064a0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00806520 @FUN_00806520@4 size=3
extern "C" void* __fastcall FUN_00806520(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00806b00 @FUN_00806b00@4 size=3
extern "C" void* __fastcall FUN_00806b00(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x008161a0 @FUN_008161a0@4 size=3
extern "C" void* __fastcall FUN_008161a0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x008161d0 @FUN_008161d0@4 size=3
extern "C" void* __fastcall FUN_008161d0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00816200 @FUN_00816200@4 size=3
extern "C" void* __fastcall FUN_00816200(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00816230 @FUN_00816230@4 size=3
extern "C" void* __fastcall FUN_00816230(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00816880 @FUN_00816880@4 size=3
extern "C" void* __fastcall FUN_00816880(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00816a50 @FUN_00816a50@4 size=3
extern "C" void* __fastcall FUN_00816a50(void* self) { return self; }

// ===========================================================================
// Read the first dword through `this` (`mov eax,[ecx]; ret`).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x008161c0 @FUN_008161c0@4 size=3
extern "C" u32 __fastcall FUN_008161c0(const u32* self) { return *self; }
// FUNCTION: SpinTires.exe 0x008161f0 @FUN_008161f0@4 size=3
extern "C" u32 __fastcall FUN_008161f0(const u32* self) { return *self; }
// FUNCTION: SpinTires.exe 0x00816220 @FUN_00816220@4 size=3
extern "C" u32 __fastcall FUN_00816220(const u32* self) { return *self; }
// FUNCTION: SpinTires.exe 0x00816250 @FUN_00816250@4 size=3
extern "C" u32 __fastcall FUN_00816250(const u32* self) { return *self; }

// ===========================================================================
// Address getters: one global address each (`mov eax,<address>; ret`).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x008075e0 _FUN_008075e0 size=6
// RELOC: 0x1 DIR32 _g_AG_00C0E768
extern "C" void* FUN_008075e0(void) { return &g_AG_00C0E768; }
// FUNCTION: SpinTires.exe 0x008075f0 _FUN_008075f0 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC74A4
extern "C" void* FUN_008075f0(void) { return &g_AG_00CC74A4; }
// FUNCTION: SpinTires.exe 0x00807760 _FUN_00807760 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC760C
extern "C" void* FUN_00807760(void) { return &g_AG_00CC760C; }
// FUNCTION: SpinTires.exe 0x00807770 _FUN_00807770 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC763C
extern "C" void* FUN_00807770(void) { return &g_AG_00CC763C; }
// FUNCTION: SpinTires.exe 0x00807780 _FUN_00807780 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC766C
extern "C" void* FUN_00807780(void) { return &g_AG_00CC766C; }
// FUNCTION: SpinTires.exe 0x00807790 _FUN_00807790 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC769C
extern "C" void* FUN_00807790(void) { return &g_AG_00CC769C; }
// FUNCTION: SpinTires.exe 0x008077a0 _FUN_008077a0 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC76CC
extern "C" void* FUN_008077a0(void) { return &g_AG_00CC76CC; }
// FUNCTION: SpinTires.exe 0x008077b0 _FUN_008077b0 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC76FC
extern "C" void* FUN_008077b0(void) { return &g_AG_00CC76FC; }
// FUNCTION: SpinTires.exe 0x008077c0 _FUN_008077c0 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC772C
extern "C" void* FUN_008077c0(void) { return &g_AG_00CC772C; }
// FUNCTION: SpinTires.exe 0x008077d0 _FUN_008077d0 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC775C
extern "C" void* FUN_008077d0(void) { return &g_AG_00CC775C; }
// FUNCTION: SpinTires.exe 0x00807800 _FUN_00807800 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC778C
extern "C" void* FUN_00807800(void) { return &g_AG_00CC778C; }
// FUNCTION: SpinTires.exe 0x00807810 _FUN_00807810 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC77BC
extern "C" void* FUN_00807810(void) { return &g_AG_00CC77BC; }
// FUNCTION: SpinTires.exe 0x00807820 _FUN_00807820 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC77EC
extern "C" void* FUN_00807820(void) { return &g_AG_00CC77EC; }
// FUNCTION: SpinTires.exe 0x00807880 _FUN_00807880 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC781C
extern "C" void* FUN_00807880(void) { return &g_AG_00CC781C; }
// FUNCTION: SpinTires.exe 0x008097a0 _FUN_008097a0 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7864
extern "C" void* FUN_008097a0(void) { return &g_AG_00CC7864; }
// FUNCTION: SpinTires.exe 0x008097b0 _FUN_008097b0 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC78AC
extern "C" void* FUN_008097b0(void) { return &g_AG_00CC78AC; }
// FUNCTION: SpinTires.exe 0x008097c0 _FUN_008097c0 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC78DC
extern "C" void* FUN_008097c0(void) { return &g_AG_00CC78DC; }
// FUNCTION: SpinTires.exe 0x008097d0 _FUN_008097d0 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC790C
extern "C" void* FUN_008097d0(void) { return &g_AG_00CC790C; }
// FUNCTION: SpinTires.exe 0x00809800 _FUN_00809800 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC79CC
extern "C" void* FUN_00809800(void) { return &g_AG_00CC79CC; }
// FUNCTION: SpinTires.exe 0x00809820 _FUN_00809820 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC79FC
extern "C" void* FUN_00809820(void) { return &g_AG_00CC79FC; }
// FUNCTION: SpinTires.exe 0x00809840 _FUN_00809840 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7A2C
extern "C" void* FUN_00809840(void) { return &g_AG_00CC7A2C; }
// FUNCTION: SpinTires.exe 0x00809860 _FUN_00809860 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7A5C
extern "C" void* FUN_00809860(void) { return &g_AG_00CC7A5C; }
// FUNCTION: SpinTires.exe 0x008098a0 _FUN_008098a0 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7AEC
extern "C" void* FUN_008098a0(void) { return &g_AG_00CC7AEC; }
// FUNCTION: SpinTires.exe 0x008098c0 _FUN_008098c0 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7B1C
extern "C" void* FUN_008098c0(void) { return &g_AG_00CC7B1C; }
// FUNCTION: SpinTires.exe 0x008098f0 _FUN_008098f0 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7B4C
extern "C" void* FUN_008098f0(void) { return &g_AG_00CC7B4C; }
// FUNCTION: SpinTires.exe 0x00809900 _FUN_00809900 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7B7C
extern "C" void* FUN_00809900(void) { return &g_AG_00CC7B7C; }
// FUNCTION: SpinTires.exe 0x00809910 _FUN_00809910 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7BAC
extern "C" void* FUN_00809910(void) { return &g_AG_00CC7BAC; }
// FUNCTION: SpinTires.exe 0x00809920 _FUN_00809920 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7BDC
extern "C" void* FUN_00809920(void) { return &g_AG_00CC7BDC; }
// FUNCTION: SpinTires.exe 0x00809930 _FUN_00809930 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7D2C
extern "C" void* FUN_00809930(void) { return &g_AG_00CC7D2C; }
// FUNCTION: SpinTires.exe 0x00809940 _FUN_00809940 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7D5C
extern "C" void* FUN_00809940(void) { return &g_AG_00CC7D5C; }
// FUNCTION: SpinTires.exe 0x00809950 _FUN_00809950 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7D8C
extern "C" void* FUN_00809950(void) { return &g_AG_00CC7D8C; }
// FUNCTION: SpinTires.exe 0x00809960 _FUN_00809960 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7DBC
extern "C" void* FUN_00809960(void) { return &g_AG_00CC7DBC; }
// FUNCTION: SpinTires.exe 0x00809980 _FUN_00809980 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7EAC
extern "C" void* FUN_00809980(void) { return &g_AG_00CC7EAC; }
// FUNCTION: SpinTires.exe 0x008099a0 _FUN_008099a0 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7EDC
extern "C" void* FUN_008099a0(void) { return &g_AG_00CC7EDC; }
// FUNCTION: SpinTires.exe 0x008099c0 _FUN_008099c0 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7F0C
extern "C" void* FUN_008099c0(void) { return &g_AG_00CC7F0C; }
// FUNCTION: SpinTires.exe 0x008099e0 _FUN_008099e0 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7F3C
extern "C" void* FUN_008099e0(void) { return &g_AG_00CC7F3C; }
// FUNCTION: SpinTires.exe 0x00809a00 _FUN_00809a00 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7F6C
extern "C" void* FUN_00809a00(void) { return &g_AG_00CC7F6C; }
// FUNCTION: SpinTires.exe 0x00809a10 _FUN_00809a10 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7F9C
extern "C" void* FUN_00809a10(void) { return &g_AG_00CC7F9C; }
// FUNCTION: SpinTires.exe 0x00809a20 _FUN_00809a20 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7FCC
extern "C" void* FUN_00809a20(void) { return &g_AG_00CC7FCC; }
// FUNCTION: SpinTires.exe 0x00809a30 _FUN_00809a30 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC7FFC
extern "C" void* FUN_00809a30(void) { return &g_AG_00CC7FFC; }
// FUNCTION: SpinTires.exe 0x00809a40 _FUN_00809a40 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC802C
extern "C" void* FUN_00809a40(void) { return &g_AG_00CC802C; }
// FUNCTION: SpinTires.exe 0x00809e50 _FUN_00809e50 size=6
// RELOC: 0x1 DIR32 _g_AG_00C0FB44
extern "C" void* FUN_00809e50(void) { return &g_AG_00C0FB44; }
// FUNCTION: SpinTires.exe 0x0081bb70 _FUN_0081bb70 size=6
// RELOC: 0x1 DIR32 _g_AG_00CC8770
extern "C" void* FUN_0081bb70(void) { return &g_AG_00CC8770; }

// ===========================================================================
// TLS-backed object release: fetch the thread-local context, then dispatch the
// object through a virtual slot with a per-call size argument.
// ===========================================================================

extern "C" u32 g_AG_TlsIndex;   // SpinTires.exe 0x00cba834
extern "C" void* (__stdcall* _imp__TlsGetValue)(u32 index);

struct AgVt2 {
    virtual void m0();
    virtual void m1();
    virtual void m2(void* p, u32 n);
};

struct AgCtx2 {
    u8 m_pad00[0x2c];   // +0x00..+0x2B
    AgVt2* m_vt;        // +0x2C
};

// FUNCTION: SpinTires.exe 0x00807e30 _FUN_00807e30 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00807e30(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x40);
    }
}

// FUNCTION: SpinTires.exe 0x00807e70 _FUN_00807e70 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00807e70(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x8);
    }
}

// FUNCTION: SpinTires.exe 0x00807eb0 _FUN_00807eb0 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00807eb0(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x00807ee0 _FUN_00807ee0 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00807ee0(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x00807f10 _FUN_00807f10 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00807f10(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x00807f40 _FUN_00807f40 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00807f40(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x00807f70 _FUN_00807f70 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00807f70(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x00807fa0 _FUN_00807fa0 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00807fa0(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x00807fd0 _FUN_00807fd0 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00807fd0(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x00808000 _FUN_00808000 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00808000(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x1c);
    }
}

// FUNCTION: SpinTires.exe 0x008080a0 _FUN_008080a0 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_008080a0(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x008080d0 _FUN_008080d0 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_008080d0(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x00808100 _FUN_00808100 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00808100(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x00808130 _FUN_00808130 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00808130(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x00808160 _FUN_00808160 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00808160(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x00808190 _FUN_00808190 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00808190(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x0080a8f0 _FUN_0080a8f0 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080a8f0(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x0080a920 _FUN_0080a920 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080a920(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x0080a950 _FUN_0080a950 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080a950(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x0080a980 _FUN_0080a980 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080a980(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x1c);
    }
}

// FUNCTION: SpinTires.exe 0x0080a9b0 _FUN_0080a9b0 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080a9b0(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x1c);
    }
}

// FUNCTION: SpinTires.exe 0x0080a9e0 _FUN_0080a9e0 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080a9e0(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x1c);
    }
}

// FUNCTION: SpinTires.exe 0x0080aa10 _FUN_0080aa10 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080aa10(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0xc);
    }
}

// FUNCTION: SpinTires.exe 0x0080aa40 _FUN_0080aa40 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080aa40(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0xc);
    }
}

// FUNCTION: SpinTires.exe 0x0080aa70 _FUN_0080aa70 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080aa70(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0xc);
    }
}

// FUNCTION: SpinTires.exe 0x0080aaa0 _FUN_0080aaa0 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080aaa0(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0xc);
    }
}

// FUNCTION: SpinTires.exe 0x0080aad0 _FUN_0080aad0 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080aad0(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x30);
    }
}

// FUNCTION: SpinTires.exe 0x0080ab00 _FUN_0080ab00 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080ab00(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x30);
    }
}

// FUNCTION: SpinTires.exe 0x0080ab30 _FUN_0080ab30 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080ab30(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x30);
    }
}

// FUNCTION: SpinTires.exe 0x0080ab60 _FUN_0080ab60 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080ab60(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x30);
    }
}

// FUNCTION: SpinTires.exe 0x0080ab90 _FUN_0080ab90 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080ab90(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x0080abc0 _FUN_0080abc0 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080abc0(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x0080abf0 _FUN_0080abf0 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080abf0(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x0080ac20 _FUN_0080ac20 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080ac20(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x0080ac50 _FUN_0080ac50 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080ac50(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x0080ac80 _FUN_0080ac80 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080ac80(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x0080acb0 _FUN_0080acb0 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080acb0(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x1c);
    }
}

// FUNCTION: SpinTires.exe 0x0080ace0 _FUN_0080ace0 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080ace0(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x1c);
    }
}

// FUNCTION: SpinTires.exe 0x0080ad10 _FUN_0080ad10 size=36
// RELOC: 0xa DIR32 _g_AG_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080ad10(void* p) {
    if (p) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(p, 0x1c);
    }
}

// ---------------------------------------------------------------------------
// TLS-backed record release through a returning virtual slot.
// ---------------------------------------------------------------------------

struct AgVt3 {
    virtual void m0();
    virtual void* m1(u32 v);
};

struct AgSub3 {
    u8 m_pad00[0x04];   // +0x00
    u16 m_w04;          // +0x04
};

// FUNCTION: SpinTires.exe 0x00800c40 _FUN_00800c40 size=34
// RELOC: 0x1 DIR32 _g_AG_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00800c40(u32 v) {
    AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
    AgSub3* r = (AgSub3*)((AgVt3*)ctx->m_vt)->m1(v);
    r->m_w04 = (u16)v;
}

// FUNCTION: SpinTires.exe 0x00807600 _FUN_00807600 size=35
// RELOC: 0x1 DIR32 _g_AG_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00807600(AgSub3* o) {
    AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
    ctx->m_vt->m2(o, o->m_w04);
}

// FUNCTION: SpinTires.exe 0x00801580 _FUN_00801580 size=34
// RELOC: 0x1 DIR32 _g_AG_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00801580(u32 v) {
    AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
    AgSub3* r = (AgSub3*)((AgVt3*)ctx->m_vt)->m1(v);
    r->m_w04 = (u16)v;
}

// FUNCTION: SpinTires.exe 0x00806ad0 _FUN_00806ad0 size=34
// RELOC: 0x1 DIR32 _g_AG_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00806ad0(u32 v) {
    AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
    AgSub3* r = (AgSub3*)((AgVt3*)ctx->m_vt)->m1(v);
    r->m_w04 = (u16)v;
}

// FUNCTION: SpinTires.exe 0x0080bf90 _FUN_0080bf90 size=35
// RELOC: 0x1 DIR32 _g_AG_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_0080bf90(AgSub3* o) {
    AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
    ctx->m_vt->m2(o, o->m_w04);
}

// ---------------------------------------------------------------------------
// Vtable stores and small field accessors.
// ---------------------------------------------------------------------------

extern u32 g_AG_Vtbl_bece58;   // SpinTires.exe 0x00bece58
extern u32 g_AG_Vtbl_c10c3c;   // SpinTires.exe 0x00c10c3c

// FUNCTION: SpinTires.exe 0x008075b0 @FUN_008075b0@4 size=7
// RELOC: 0x2 DIR32 _g_AG_Vtbl_bece58
extern "C" void __fastcall FUN_008075b0(void** self) {
    *self = &g_AG_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x0081bb80 @FUN_0081bb80@4 size=7
// RELOC: 0x2 DIR32 _g_AG_Vtbl_bece58
extern "C" void __fastcall FUN_0081bb80(void** self) {
    *self = &g_AG_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x0081bbd0 @FUN_0081bbd0@4 size=7
// RELOC: 0x2 DIR32 _g_AG_Vtbl_c10c3c
extern "C" void __fastcall FUN_0081bbd0(void** self) {
    *self = &g_AG_Vtbl_c10c3c;
}

// FUNCTION: SpinTires.exe 0x008076b0 @FUN_008076b0@4 size=7
extern "C" void __fastcall FUN_008076b0(u16* self) {
    self[2] = 0;
}

// FUNCTION: SpinTires.exe 0x00807ea0 @FUN_00807ea0@4 size=7
extern "C" void __fastcall FUN_00807ea0(u16* self) {
    self[2] = 0;
}

// FUNCTION: SpinTires.exe 0x00800d80 @FUN_00800d80@4 size=4
extern "C" u32 __fastcall FUN_00800d80(const u32* self) {
    return self[1];
}

// FUNCTION: SpinTires.exe 0x0081bbe0 @FUN_0081bbe0@4 size=4
extern "C" u32 __fastcall FUN_0081bbe0(const u32* self) {
    return self[4];
}

// FUNCTION: SpinTires.exe 0x00802210 @FUN_00802210@4 size=7
extern "C" float __fastcall FUN_00802210(const float* self) {
    return self[0x2e];
}

// ---------------------------------------------------------------------------
// Virtual dispatch forwarders: `this` arrives on the stack.
// ---------------------------------------------------------------------------

struct AgVt0 {
    virtual void m0(u32);
};

struct AgObj0 : AgVt0 {
};

// FUNCTION: SpinTires.exe 0x008075d0 _FUN_008075d0 size=13
extern "C" void __cdecl FUN_008075d0(AgObj0* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x00807850 _FUN_00807850 size=13
extern "C" void __cdecl FUN_00807850(AgObj0* p) {
    p->m0(0);
}

// FUNCTION: SpinTires.exe 0x00809790 _FUN_00809790 size=13
extern "C" void __cdecl FUN_00809790(AgObj0* p) {
    p->m0(0);
}

// ---------------------------------------------------------------------------
// Square root and reciprocal square root wrappers around the CRT _CIsqrt
// entry (the call target at 0x008bab04 is the import thunk).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00802060 _FUN_00802060 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_00802060(float x) {
    x = sqrtf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x00811790 _FUN_00811790 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_00811790(float x) {
    x = sqrtf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x0081bc30 _FUN_0081bc30 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_0081bc30(float x) {
    x = sqrtf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x00802080 _FUN_00802080 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_00802080(float x) {
    x = 1.0f / sqrtf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x008117b0 _FUN_008117b0 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_008117b0(float x) {
    x = 1.0f / sqrtf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x0081bc50 _FUN_0081bc50 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_0081bc50(float x) {
    x = 1.0f / sqrtf(x);
    return x;
}

// ---------------------------------------------------------------------------
// cdecl-to-thiscall forwarders: `this` arrives on the stack and is moved to
// ecx, then the call tail-jumps to the callee.
// ---------------------------------------------------------------------------

extern "C" void __fastcall FUN_008089b0(void* self);
extern "C" void __fastcall FUN_00808a20(void* self);
extern "C" void __fastcall FUN_008093c0(void* self);
extern "C" void __fastcall FUN_00809450(void* self);

// FUNCTION: SpinTires.exe 0x008079b0 _FUN_008079b0 size=9
// RELOC: 0x5 REL32 @FUN_008089b0@4
extern "C" void __cdecl FUN_008079b0(void* p) {
    FUN_008089b0(p);
}

// FUNCTION: SpinTires.exe 0x008079d0 _FUN_008079d0 size=9
// RELOC: 0x5 REL32 @FUN_00808a20@4
extern "C" void __cdecl FUN_008079d0(void* p) {
    FUN_00808a20(p);
}

// FUNCTION: SpinTires.exe 0x00807ae0 _FUN_00807ae0 size=9
// RELOC: 0x5 REL32 @FUN_008089b0@4
extern "C" void __cdecl FUN_00807ae0(void* p) {
    FUN_008089b0(p);
}

// FUNCTION: SpinTires.exe 0x00807af0 _FUN_00807af0 size=9
// RELOC: 0x5 REL32 @FUN_00808a20@4
extern "C" void __cdecl FUN_00807af0(void* p) {
    FUN_00808a20(p);
}

// FUNCTION: SpinTires.exe 0x00807b50 _FUN_00807b50 size=9
// RELOC: 0x5 REL32 @FUN_008093c0@4
extern "C" void __cdecl FUN_00807b50(void* p) {
    FUN_008093c0(p);
}

// FUNCTION: SpinTires.exe 0x00807b70 _FUN_00807b70 size=9
// RELOC: 0x5 REL32 @FUN_00809450@4
extern "C" void __cdecl FUN_00807b70(void* p) {
    FUN_00809450(p);
}

// FUNCTION: SpinTires.exe 0x00807ba0 _FUN_00807ba0 size=9
// RELOC: 0x5 REL32 @FUN_008093c0@4
extern "C" void __cdecl FUN_00807ba0(void* p) {
    FUN_008093c0(p);
}

// FUNCTION: SpinTires.exe 0x00807bb0 _FUN_00807bb0 size=9
// RELOC: 0x5 REL32 @FUN_00809450@4
extern "C" void __cdecl FUN_00807bb0(void* p) {
    FUN_00809450(p);
}

// ---------------------------------------------------------------------------
// Bare tail-call thunks: `jmp <target>`.
// ---------------------------------------------------------------------------

extern "C" void FUN_008000e0(void);
extern "C" void FUN_007671f0(void);
extern "C" void FUN_00806360(void);
extern "C" void FUN_008089b0_thunk(void);
extern "C" void FUN_00808a20_thunk(void);
extern "C" void FUN_008093c0_thunk(void);
extern "C" void FUN_00809450_thunk(void);

// FUNCTION: SpinTires.exe 0x00800610 _thunk_FUN_008000e0 size=5
// RELOC: 0x1 REL32 _FUN_008000e0
extern "C" void thunk_FUN_008000e0(void) {
    FUN_008000e0();
}

// FUNCTION: SpinTires.exe 0x008020b0 _thunk_FUN_007671f0 size=5
// RELOC: 0x1 REL32 _FUN_007671f0
extern "C" void thunk_FUN_007671f0(void) {
    FUN_007671f0();
}

// FUNCTION: SpinTires.exe 0x00806480 _thunk_FUN_00806360 size=5
// RELOC: 0x1 REL32 _FUN_00806360
extern "C" void thunk_FUN_00806360(void) {
    FUN_00806360();
}

// FUNCTION: SpinTires.exe 0x00808bb0 _thunk_FUN_008089b0 size=5
// RELOC: 0x1 REL32 _FUN_008089b0_thunk
extern "C" void thunk_FUN_008089b0(void) {
    FUN_008089b0_thunk();
}

// FUNCTION: SpinTires.exe 0x00808bc0 _thunk_FUN_00808a20 size=5
// RELOC: 0x1 REL32 _FUN_00808a20_thunk
extern "C" void thunk_FUN_00808a20(void) {
    FUN_00808a20_thunk();
}

// FUNCTION: SpinTires.exe 0x00809560 _thunk_FUN_008093c0 size=5
// RELOC: 0x1 REL32 _FUN_008093c0_thunk
extern "C" void thunk_FUN_008093c0(void) {
    FUN_008093c0_thunk();
}

// FUNCTION: SpinTires.exe 0x00809570 _thunk_FUN_00809450 size=5
// RELOC: 0x1 REL32 _FUN_00809450_thunk
extern "C" void thunk_FUN_00809450(void) {
    FUN_00809450_thunk();
}

// FUNCTION: SpinTires.exe 0x00800df0 @FUN_00800df0@4 size=4
extern "C" float __fastcall FUN_00800df0(const float* self) {
    return self[7];
}

// ---------------------------------------------------------------------------
// Capacity growth for a flagged inline buffer whose capacity word sits at
// +0x08: doubles the current capacity unless the request is larger, then hands
// the buffer to the reallocator. Returns the new storage or null.
// ---------------------------------------------------------------------------

extern "C" void* __cdecl FUN_005973d0(u32 arg, void* self, int capacity, int elemSize);

struct ReserveA {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u32 m_capacity;     // +0x08
    void* Reserve(u32 arg, int n);
};

// FUNCTION: SpinTires.exe 0x00800bf0 ?Reserve@ReserveA@exe_ag@@QAEPAXIH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
void* ReserveA::Reserve(u32 arg, int n) {
    int cap = m_capacity & 0x3FFFFFFF;
    if (cap < n) {
        int grown = cap * 2;
        if (n >= grown) {
            grown = n;
        }
        return FUN_005973d0(arg, this, grown, 0x60);
    }
    return 0;
}

struct ReserveB {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u32 m_capacity;     // +0x08
    void* Reserve(u32 arg, int n);
};

// FUNCTION: SpinTires.exe 0x00801540 ?Reserve@ReserveB@exe_ag@@QAEPAXIH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
void* ReserveB::Reserve(u32 arg, int n) {
    int cap = m_capacity & 0x3FFFFFFF;
    if (cap < n) {
        int grown = cap * 2;
        if (n >= grown) {
            grown = n;
        }
        return FUN_005973d0(arg, this, grown, 0x04);
    }
    return 0;
}

struct ReserveC {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u32 m_capacity;     // +0x08
    void* Reserve(u32 arg, int n);
};

// FUNCTION: SpinTires.exe 0x00801f60 ?Reserve@ReserveC@exe_ag@@QAEPAXIH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
void* ReserveC::Reserve(u32 arg, int n) {
    int cap = m_capacity & 0x3FFFFFFF;
    if (cap < n) {
        int grown = cap * 2;
        if (n >= grown) {
            grown = n;
        }
        return FUN_005973d0(arg, this, grown, 0x01);
    }
    return 0;
}

struct ReserveD {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u32 m_capacity;     // +0x08
    void* Reserve(u32 arg, int n);
};

// FUNCTION: SpinTires.exe 0x00806720 ?Reserve@ReserveD@exe_ag@@QAEPAXIH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
void* ReserveD::Reserve(u32 arg, int n) {
    int cap = m_capacity & 0x3FFFFFFF;
    if (cap < n) {
        int grown = cap * 2;
        if (n >= grown) {
            grown = n;
        }
        return FUN_005973d0(arg, this, grown, 0x01);
    }
    return 0;
}

struct ReserveE {
    u8 m_pad00[0x08];   // +0x00..+0x07
    u32 m_capacity;     // +0x08
    void* Reserve(u32 arg, int n);
};

// FUNCTION: SpinTires.exe 0x008066d0 ?Reserve@ReserveE@exe_ag@@QAEPAXIH@Z size=52
// RELOC: 0x25 REL32 _FUN_005973d0
void* ReserveE::Reserve(u32 arg, int n) {
    int cap = m_capacity & 0x3FFFFFFF;
    if (cap < n) {
        int grown = cap * 2;
        if (n >= grown) {
            grown = n;
        }
        return FUN_005973d0(arg, this, grown, 0xE0);
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Conditional release: run the base destructor, then hand the object back to
// the TLS context's virtual release slot when the low flag bit is set.
// ---------------------------------------------------------------------------

struct AgBase6 {
    void Destroy();
};

struct AgObj6 : AgBase6 {
    u16 m_w04;          // +0x04
    AgObj6* Release(u32 flags);
};

// FUNCTION: SpinTires.exe 0x00808ac0 ?Release@AgObj6@exe_ag@@QAEPAU12@I@Z size=50
// RELOC: 0x4 REL32 ?Destroy@AgBase6@exe_ag@@QAEXXZ
// RELOC: 0x14 DIR32 _g_AG_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue
AgObj6* AgObj6::Release(u32 flags) {
    Destroy();
    if ((flags & 1) && this) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 0x10);
    }
    return this;
}

struct AgBase7 {
    void Destroy();
};

struct AgObj7 : AgBase7 {
    u16 m_w04;          // +0x04
    AgObj7* Release(u32 flags);
};

// FUNCTION: SpinTires.exe 0x00808b00 ?Release@AgObj7@exe_ag@@QAEPAU12@I@Z size=50
// RELOC: 0x4 REL32 ?Destroy@AgBase7@exe_ag@@QAEXXZ
// RELOC: 0x14 DIR32 _g_AG_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue
AgObj7* AgObj7::Release(u32 flags) {
    Destroy();
    if ((flags & 1) && this) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 0x10);
    }
    return this;
}

struct AgBase8 {
    void Destroy();
};

struct AgObj8 : AgBase8 {
    u16 m_w04;          // +0x04
    AgObj8* Release(u32 flags);
};

// FUNCTION: SpinTires.exe 0x00808dd0 ?Release@AgObj8@exe_ag@@QAEPAU12@I@Z size=50
// RELOC: 0x4 REL32 ?Destroy@AgBase8@exe_ag@@QAEXXZ
// RELOC: 0x14 DIR32 _g_AG_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue
AgObj8* AgObj8::Release(u32 flags) {
    Destroy();
    if ((flags & 1) && this) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 0x10);
    }
    return this;
}

struct AgBase9 {
    void Destroy();
};

struct AgObj9 : AgBase9 {
    u16 m_w04;          // +0x04
    AgObj9* Release(u32 flags);
};

// FUNCTION: SpinTires.exe 0x00808e10 ?Release@AgObj9@exe_ag@@QAEPAU12@I@Z size=50
// RELOC: 0x4 REL32 ?Destroy@AgBase9@exe_ag@@QAEXXZ
// RELOC: 0x14 DIR32 _g_AG_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue
AgObj9* AgObj9::Release(u32 flags) {
    Destroy();
    if ((flags & 1) && this) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 0x10);
    }
    return this;
}

struct AgBase10 {
    void Destroy();
};

struct AgObj10 : AgBase10 {
    u16 m_w04;          // +0x04
    AgObj10* Release(u32 flags);
};

// FUNCTION: SpinTires.exe 0x008094e0 ?Release@AgObj10@exe_ag@@QAEPAU12@I@Z size=50
// RELOC: 0x4 REL32 ?Destroy@AgBase10@exe_ag@@QAEXXZ
// RELOC: 0x14 DIR32 _g_AG_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue
AgObj10* AgObj10::Release(u32 flags) {
    Destroy();
    if ((flags & 1) && this) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 0x10);
    }
    return this;
}

struct AgBase11 {
    void Destroy();
};

struct AgObj11 : AgBase11 {
    u16 m_w04;          // +0x04
    AgObj11* Release(u32 flags);
};

// FUNCTION: SpinTires.exe 0x00809520 ?Release@AgObj11@exe_ag@@QAEPAU12@I@Z size=50
// RELOC: 0x4 REL32 ?Destroy@AgBase11@exe_ag@@QAEXXZ
// RELOC: 0x14 DIR32 _g_AG_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue
AgObj11* AgObj11::Release(u32 flags) {
    Destroy();
    if ((flags & 1) && this) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 0x10);
    }
    return this;
}

struct AgBase12 {
    void Destroy();
};

struct AgObj12 : AgBase12 {
    u16 m_w04;          // +0x04
    AgObj12* Release(u32 flags);
};

// FUNCTION: SpinTires.exe 0x008095c0 ?Release@AgObj12@exe_ag@@QAEPAU12@I@Z size=50
// RELOC: 0x4 REL32 ?Destroy@AgBase12@exe_ag@@QAEXXZ
// RELOC: 0x14 DIR32 _g_AG_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue
AgObj12* AgObj12::Release(u32 flags) {
    Destroy();
    if ((flags & 1) && this) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 0x10);
    }
    return this;
}

struct AgBase13 {
    void Destroy();
};

struct AgObj13 : AgBase13 {
    u16 m_w04;          // +0x04
    AgObj13* Release(u32 flags);
};

// FUNCTION: SpinTires.exe 0x00809600 ?Release@AgObj13@exe_ag@@QAEPAU12@I@Z size=50
// RELOC: 0x4 REL32 ?Destroy@AgBase13@exe_ag@@QAEXXZ
// RELOC: 0x14 DIR32 _g_AG_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue
AgObj13* AgObj13::Release(u32 flags) {
    Destroy();
    if ((flags & 1) && this) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 0x10);
    }
    return this;
}

// ---------------------------------------------------------------------------
// Buffer-release template family (SpinTires.exe 0x00807xxx..0x0080cxxx).
// A tagged capacity at +8 (bit 31 = inline/unowned) and a byte size of
// (capacity & 0x3fffffff) * element_size; the global allocator at 0x00c9d034
// receives (m_data, bytes) through vtable slot +0x10.
// ---------------------------------------------------------------------------

struct AgAlloc {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void* Realloc(u32* inout);
    virtual void Free(void* ptr, u32 size);
};
extern "C" u32 g_AG_00C9D034;

template<int K> struct AgRelVec {
    void* m_data;   // +0
    u32 m_count;    // +4
    u32 m_cap;      // +8

    void Release() {
        u32 cap = m_cap;
        m_count = 0;
        if (!(cap & 0x80000000u)) {
            ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * K);
        }
        m_data = 0;
        m_cap = 0x80000000u;
    }
    AgRelVec* ReleaseRet(u32) {
        u32 cap = m_cap;
        m_count = 0;
        if (!(cap & 0x80000000u)) {
            ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * K);
        }
        m_data = 0;
        m_cap = 0x80000000u;
        return this;
    }
    AgRelVec* Ret_00808d10(u32 flags);
    AgRelVec* Ret_00808d50(u32 flags);
    AgRelVec* Ret_0080bc40(u32 flags);
    AgRelVec* Ret_0080c290(u32 flags);
    AgRelVec* Ret_0080bc90(u32 flags);
    AgRelVec* Ret_0080c2e0(u32 flags);
    AgRelVec* Ret_0080bcd0(u32 flags);
    AgRelVec* Ret_0080c320(u32 flags);
    AgRelVec* Ret_0080bd20(u32 flags);
    AgRelVec* Ret_0080c370(u32 flags);
    void RelAlloc_00808250(AgAlloc* alloc);
    void RelAlloc_008082f0(AgAlloc* alloc);
    void RelAlloc_0080ae00(AgAlloc* alloc);
    void RelAlloc_0080ae40(AgAlloc* alloc);
    void RelAlloc_0080ae80(AgAlloc* alloc);
    void RelAlloc_0080aec0(AgAlloc* alloc);
    void RelAlloc_0080af00(AgAlloc* alloc);
};

// FUNCTION: SpinTires.exe 0x008072a0 @FUN_008072a0@4 size=57
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x24 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_008072a0(AgRelVec<1>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00808940 @FUN_00808940@4 size=57
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x24 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_00808940(AgRelVec<1>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00808d10 ?Ret_00808d10@?$AgRelVec@$00@exe_ag@@QAEPAU12@I@Z size=61
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x24 DIR32 _g_AG_00C9D034
AgRelVec<1>* AgRelVec<1>::Ret_00808d10(u32 flags) {
    return ReleaseRet(flags);
}

// FUNCTION: SpinTires.exe 0x0080a060 _FUN_0080a060 size=63
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a060(AgRelVec<4>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080a280 _FUN_0080a280 size=63
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a280(AgRelVec<4>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080a380 _FUN_0080a380 size=63
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a380(AgRelVec<4>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080a440 _FUN_0080a440 size=63
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a440(AgRelVec<4>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00807260 @FUN_00807260@4 size=61
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x28 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_00807260(AgRelVec<4>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x008072e0 @FUN_008072e0@4 size=61
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x28 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_008072e0(AgRelVec<4>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00808900 @FUN_00808900@4 size=61
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x28 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_00808900(AgRelVec<4>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080afc0 @FUN_0080afc0@4 size=61
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x28 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080afc0(AgRelVec<4>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b280 @FUN_0080b280@4 size=61
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x28 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b280(AgRelVec<4>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b6d0 @FUN_0080b6d0@4 size=61
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x28 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b6d0(AgRelVec<4>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080bb10 @FUN_0080bb10@4 size=61
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x28 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080bb10(AgRelVec<4>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080bd90 @FUN_0080bd90@4 size=61
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x28 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080bd90(AgRelVec<4>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080c160 @FUN_0080c160@4 size=61
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x28 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080c160(AgRelVec<4>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00808d50 ?Ret_00808d50@?$AgRelVec@$03@exe_ag@@QAEPAU12@I@Z size=65
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x28 DIR32 _g_AG_00C9D034
AgRelVec<4>* AgRelVec<4>::Ret_00808d50(u32 flags) {
    return ReleaseRet(flags);
}

// FUNCTION: SpinTires.exe 0x0080bc40 ?Ret_0080bc40@?$AgRelVec@$03@exe_ag@@QAEPAU12@I@Z size=65
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x28 DIR32 _g_AG_00C9D034
AgRelVec<4>* AgRelVec<4>::Ret_0080bc40(u32 flags) {
    return ReleaseRet(flags);
}

// FUNCTION: SpinTires.exe 0x0080c290 ?Ret_0080c290@?$AgRelVec@$03@exe_ag@@QAEPAU12@I@Z size=65
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x28 DIR32 _g_AG_00C9D034
AgRelVec<4>* AgRelVec<4>::Ret_0080c290(u32 flags) {
    return ReleaseRet(flags);
}

// FUNCTION: SpinTires.exe 0x0080a0a0 _FUN_0080a0a0 size=62
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a0a0(AgRelVec<5>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080a2c0 _FUN_0080a2c0 size=62
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a2c0(AgRelVec<5>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080a3c0 _FUN_0080a3c0 size=62
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a3c0(AgRelVec<5>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080a480 _FUN_0080a480 size=62
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a480(AgRelVec<5>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b000 @FUN_0080b000@4 size=60
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b000(AgRelVec<5>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b2c0 @FUN_0080b2c0@4 size=60
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b2c0(AgRelVec<5>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b720 @FUN_0080b720@4 size=60
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b720(AgRelVec<5>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080bb50 @FUN_0080bb50@4 size=60
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080bb50(AgRelVec<5>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080bde0 @FUN_0080bde0@4 size=60
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080bde0(AgRelVec<5>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080c1a0 @FUN_0080c1a0@4 size=60
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080c1a0(AgRelVec<5>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080bc90 ?Ret_0080bc90@?$AgRelVec@$04@exe_ag@@QAEPAU12@I@Z size=64
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
AgRelVec<5>* AgRelVec<5>::Ret_0080bc90(u32 flags) {
    return ReleaseRet(flags);
}

// FUNCTION: SpinTires.exe 0x0080c2e0 ?Ret_0080c2e0@?$AgRelVec@$04@exe_ag@@QAEPAU12@I@Z size=64
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
AgRelVec<5>* AgRelVec<5>::Ret_0080c2e0(u32 flags) {
    return ReleaseRet(flags);
}

// FUNCTION: SpinTires.exe 0x0080a020 _FUN_0080a020 size=64
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x2b DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a020(AgRelVec<6>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080a0e0 _FUN_0080a0e0 size=64
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x2b DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a0e0(AgRelVec<6>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080a240 _FUN_0080a240 size=64
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x2b DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a240(AgRelVec<6>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080a300 _FUN_0080a300 size=64
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x2b DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a300(AgRelVec<6>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b040 @FUN_0080b040@4 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b040(AgRelVec<6>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b300 @FUN_0080b300@4 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b300(AgRelVec<6>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b770 @FUN_0080b770@4 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b770(AgRelVec<6>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b8a0 @FUN_0080b8a0@4 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b8a0(AgRelVec<6>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080be30 @FUN_0080be30@4 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080be30(AgRelVec<6>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080bf20 @FUN_0080bf20@4 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080bf20(AgRelVec<6>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080bcd0 ?Ret_0080bcd0@?$AgRelVec@$05@exe_ag@@QAEPAU12@I@Z size=66
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
AgRelVec<6>* AgRelVec<6>::Ret_0080bcd0(u32 flags) {
    return ReleaseRet(flags);
}

// FUNCTION: SpinTires.exe 0x0080c320 ?Ret_0080c320@?$AgRelVec@$05@exe_ag@@QAEPAU12@I@Z size=66
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
AgRelVec<6>* AgRelVec<6>::Ret_0080c320(u32 flags) {
    return ReleaseRet(flags);
}

// FUNCTION: SpinTires.exe 0x00807920 _FUN_00807920 size=65
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2c DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00807920(AgRelVec<8>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00807a40 _FUN_00807a40 size=65
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2c DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00807a40(AgRelVec<8>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x008083e0 @FUN_008083e0@4 size=63
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_008083e0(AgRelVec<8>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00808520 @FUN_00808520@4 size=63
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_00808520(AgRelVec<8>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00808670 @FUN_00808670@4 size=63
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_00808670(AgRelVec<8>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x008087d0 @FUN_008087d0@4 size=63
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_008087d0(AgRelVec<8>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00807a90 _FUN_00807a90 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00807a90(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00807b00 _FUN_00807b00 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00807b00(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00809b60 _FUN_00809b60 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00809b60(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00809c70 _FUN_00809c70 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00809c70(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00809d80 _FUN_00809d80 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00809d80(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00809f60 _FUN_00809f60 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00809f60(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080a120 _FUN_0080a120 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a120(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080a200 _FUN_0080a200 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a200(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080a340 _FUN_0080a340 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a340(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080a400 _FUN_0080a400 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a400(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080a4c0 _FUN_0080a4c0 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a4c0(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00808a80 @FUN_00808a80@4 size=60
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_00808a80(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00808cb0 @FUN_00808cb0@4 size=60
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_00808cb0(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b080 @FUN_0080b080@4 size=60
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b080(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b340 @FUN_0080b340@4 size=60
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b340(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b7c0 @FUN_0080b7c0@4 size=60
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b7c0(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b980 @FUN_0080b980@4 size=60
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b980(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080bc00 @FUN_0080bc00@4 size=60
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080bc00(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080be80 @FUN_0080be80@4 size=60
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080be80(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080c250 @FUN_0080c250@4 size=60
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080c250(AgRelVec<32>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080bd20 ?Ret_0080bd20@?$AgRelVec@$0CA@@exe_ag@@QAEPAU12@I@Z size=64
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
AgRelVec<32>* AgRelVec<32>::Ret_0080bd20(u32 flags) {
    return ReleaseRet(flags);
}

// FUNCTION: SpinTires.exe 0x0080c370 ?Ret_0080c370@?$AgRelVec@$0CA@@exe_ag@@QAEPAU12@I@Z size=64
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
AgRelVec<32>* AgRelVec<32>::Ret_0080c370(u32 flags) {
    return ReleaseRet(flags);
}

// FUNCTION: SpinTires.exe 0x00809aa0 _FUN_00809aa0 size=65
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x2c DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00809aa0(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00809b00 _FUN_00809b00 size=65
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x2c DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00809b00(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00809bb0 _FUN_00809bb0 size=65
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x2c DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00809bb0(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00809c10 _FUN_00809c10 size=65
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x2c DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00809c10(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00809cc0 _FUN_00809cc0 size=65
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x2c DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00809cc0(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00809d20 _FUN_00809d20 size=65
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x2c DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00809d20(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00809ea0 _FUN_00809ea0 size=65
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x2c DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00809ea0(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00809f00 _FUN_00809f00 size=65
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x2c DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00809f00(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080a160 _FUN_0080a160 size=65
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x2c DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a160(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080a1b0 _FUN_0080a1b0 size=65
// RELOC: 0x17 DIR32 _g_AG_00C9D034
// RELOC: 0x2c DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_0080a1b0(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080af40 @FUN_0080af40@4 size=63
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080af40(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080af80 @FUN_0080af80@4 size=63
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080af80(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b0c0 @FUN_0080b0c0@4 size=63
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b0c0(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b380 @FUN_0080b380@4 size=63
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b380(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b3c0 @FUN_0080b3c0@4 size=63
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b3c0(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b840 @FUN_0080b840@4 size=63
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b840(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b900 @FUN_0080b900@4 size=63
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b900(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x0080b940 @FUN_0080b940@4 size=63
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_0080b940(AgRelVec<48>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x008078d0 _FUN_008078d0 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_008078d0(AgRelVec<64>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x008079e0 _FUN_008079e0 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_008079e0(AgRelVec<64>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x008083a0 @FUN_008083a0@4 size=60
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_008083a0(AgRelVec<64>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x008084e0 @FUN_008084e0@4 size=60
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_008084e0(AgRelVec<64>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00808630 @FUN_00808630@4 size=60
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_00808630(AgRelVec<64>* v) {
    v->Release();
}

// FUNCTION: SpinTires.exe 0x00808790 @FUN_00808790@4 size=60
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
extern "C" void __fastcall FUN_00808790(AgRelVec<64>* v) {
    v->Release();
}

// ---------------------------------------------------------------------------
// Tagged release followed by conditional TLS-context detach. The stack flag
// selects the virtual release slot on the TLS context (size TLS_ARG).
// ---------------------------------------------------------------------------

template<int K, int TLS_ARG, int ORDER> struct AgTlsVec {
    void* m_data;   // +0
    u32 m_count;    // +4
    u32 m_cap;      // +8

    AgTlsVec* Detach_008086b0(u32 flags);
    AgTlsVec* Detach_00808720(u32 flags);
    AgTlsVec* Detach_00808b40(u32 flags);
    AgTlsVec* Detach_00808bd0(u32 flags);
    AgTlsVec* Detach_00808c40(u32 flags);
    AgTlsVec* Detach_00808e50(u32 flags);
    AgTlsVec* Detach_0080b100(u32 flags);
    AgTlsVec* Detach_0080b170(u32 flags);
    AgTlsVec* Detach_0080b1e0(u32 flags);
    AgTlsVec* Detach_0080b400(u32 flags);
    AgTlsVec* Detach_0080b470(u32 flags);
    AgTlsVec* Detach_0080b4e0(u32 flags);
    AgTlsVec* Detach_0080b550(u32 flags);
    AgTlsVec* Detach_0080b5c0(u32 flags);
    AgTlsVec* Detach_0080b630(u32 flags);
    AgTlsVec* Detach_0080b9c0(u32 flags);
    AgTlsVec* Detach_0080ba30(u32 flags);
    AgTlsVec* Detach_0080baa0(u32 flags);
    AgTlsVec* Detach_0080bb90(u32 flags);
    AgTlsVec* Detach_0080c010(u32 flags);
    AgTlsVec* Detach_0080c080(u32 flags);
    AgTlsVec* Detach_0080c0f0(u32 flags);
    AgTlsVec* Detach_0080c1e0(u32 flags);
    AgTlsVec* Detach_0080c3b0(u32 flags);
    AgTlsVec* Detach_0080c420(u32 flags);
    AgTlsVec* Detach_0080c490(u32 flags);
    AgTlsVec* Detach_0080c570(u32 flags);
    AgTlsVec* Detach_0080c5e0(u32 flags);
    AgTlsVec* Detach_0080c650(u32 flags);
};


// FUNCTION: SpinTires.exe 0x0080c3b0 ?Detach_0080c3b0@?$AgTlsVec@$03$0M@$00@exe_ag@@QAEPAU12@I@Z size=98
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x28 DIR32 _g_AG_00C9D034
// RELOC: 0x44 DIR32 _g_AG_TlsIndex
// RELOC: 0x4b DIR32 __imp__TlsGetValue
AgTlsVec<4, 12, 1>* AgTlsVec<4, 12, 1>::Detach_0080c3b0(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 4);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 12);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080c570 ?Detach_0080c570@?$AgTlsVec@$03$0DA@$00@exe_ag@@QAEPAU12@I@Z size=98
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x28 DIR32 _g_AG_00C9D034
// RELOC: 0x44 DIR32 _g_AG_TlsIndex
// RELOC: 0x4b DIR32 __imp__TlsGetValue
AgTlsVec<4, 48, 1>* AgTlsVec<4, 48, 1>::Detach_0080c570(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 4);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 48);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080c420 ?Detach_0080c420@?$AgTlsVec@$04$0M@$00@exe_ag@@QAEPAU12@I@Z size=97
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
// RELOC: 0x43 DIR32 _g_AG_TlsIndex
// RELOC: 0x4a DIR32 __imp__TlsGetValue
AgTlsVec<5, 12, 1>* AgTlsVec<5, 12, 1>::Detach_0080c420(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 5);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 12);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080c5e0 ?Detach_0080c5e0@?$AgTlsVec@$04$0DA@$00@exe_ag@@QAEPAU12@I@Z size=97
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
// RELOC: 0x43 DIR32 _g_AG_TlsIndex
// RELOC: 0x4a DIR32 __imp__TlsGetValue
AgTlsVec<5, 48, 1>* AgTlsVec<5, 48, 1>::Detach_0080c5e0(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 5);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 48);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080bb90 ?Detach_0080bb90@?$AgTlsVec@$05$0M@$00@exe_ag@@QAEPAU12@I@Z size=99
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
// RELOC: 0x45 DIR32 _g_AG_TlsIndex
// RELOC: 0x4c DIR32 __imp__TlsGetValue
AgTlsVec<6, 12, 1>* AgTlsVec<6, 12, 1>::Detach_0080bb90(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 6);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 12);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080c1e0 ?Detach_0080c1e0@?$AgTlsVec@$05$0DA@$00@exe_ag@@QAEPAU12@I@Z size=99
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
// RELOC: 0x45 DIR32 _g_AG_TlsIndex
// RELOC: 0x4c DIR32 __imp__TlsGetValue
AgTlsVec<6, 48, 1>* AgTlsVec<6, 48, 1>::Detach_0080c1e0(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 6);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 48);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00808720 ?Detach_00808720@?$AgTlsVec@$07$0BA@$00@exe_ag@@QAEPAU12@I@Z size=100
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
// RELOC: 0x46 DIR32 _g_AG_TlsIndex
// RELOC: 0x4d DIR32 __imp__TlsGetValue
AgTlsVec<8, 16, 1>* AgTlsVec<8, 16, 1>::Detach_00808720(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 8);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 16);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00808bd0 ?Detach_00808bd0@?$AgTlsVec@$07$0BA@$00@exe_ag@@QAEPAU12@I@Z size=100
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
// RELOC: 0x46 DIR32 _g_AG_TlsIndex
// RELOC: 0x4d DIR32 __imp__TlsGetValue
AgTlsVec<8, 16, 1>* AgTlsVec<8, 16, 1>::Detach_00808bd0(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 8);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 16);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080c490 ?Detach_0080c490@?$AgTlsVec@$0CA@$0M@$00@exe_ag@@QAEPAU12@I@Z size=97
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
// RELOC: 0x43 DIR32 _g_AG_TlsIndex
// RELOC: 0x4a DIR32 __imp__TlsGetValue
AgTlsVec<32, 12, 1>* AgTlsVec<32, 12, 1>::Detach_0080c490(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 32);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 12);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00808c40 ?Detach_00808c40@?$AgTlsVec@$0CA@$0BA@$00@exe_ag@@QAEPAU12@I@Z size=97
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
// RELOC: 0x43 DIR32 _g_AG_TlsIndex
// RELOC: 0x4a DIR32 __imp__TlsGetValue
AgTlsVec<32, 16, 1>* AgTlsVec<32, 16, 1>::Detach_00808c40(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 32);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 16);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080b1e0 ?Detach_0080b1e0@?$AgTlsVec@$0CA@$0BA@$00@exe_ag@@QAEPAU12@I@Z size=97
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
// RELOC: 0x43 DIR32 _g_AG_TlsIndex
// RELOC: 0x4a DIR32 __imp__TlsGetValue
AgTlsVec<32, 16, 1>* AgTlsVec<32, 16, 1>::Detach_0080b1e0(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 32);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 16);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080b4e0 ?Detach_0080b4e0@?$AgTlsVec@$0CA@$0BA@$00@exe_ag@@QAEPAU12@I@Z size=97
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
// RELOC: 0x43 DIR32 _g_AG_TlsIndex
// RELOC: 0x4a DIR32 __imp__TlsGetValue
AgTlsVec<32, 16, 1>* AgTlsVec<32, 16, 1>::Detach_0080b4e0(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 32);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 16);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080b630 ?Detach_0080b630@?$AgTlsVec@$0CA@$0BA@$00@exe_ag@@QAEPAU12@I@Z size=97
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
// RELOC: 0x43 DIR32 _g_AG_TlsIndex
// RELOC: 0x4a DIR32 __imp__TlsGetValue
AgTlsVec<32, 16, 1>* AgTlsVec<32, 16, 1>::Detach_0080b630(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 32);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 16);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00808e50 ?Detach_00808e50@?$AgTlsVec@$0CA@$0BM@$00@exe_ag@@QAEPAU12@I@Z size=97
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
// RELOC: 0x43 DIR32 _g_AG_TlsIndex
// RELOC: 0x4a DIR32 __imp__TlsGetValue
AgTlsVec<32, 28, 1>* AgTlsVec<32, 28, 1>::Detach_00808e50(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 32);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 28);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080baa0 ?Detach_0080baa0@?$AgTlsVec@$0CA@$0BM@$00@exe_ag@@QAEPAU12@I@Z size=97
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
// RELOC: 0x43 DIR32 _g_AG_TlsIndex
// RELOC: 0x4a DIR32 __imp__TlsGetValue
AgTlsVec<32, 28, 1>* AgTlsVec<32, 28, 1>::Detach_0080baa0(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 32);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 28);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080c0f0 ?Detach_0080c0f0@?$AgTlsVec@$0CA@$0BM@$00@exe_ag@@QAEPAU12@I@Z size=97
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
// RELOC: 0x43 DIR32 _g_AG_TlsIndex
// RELOC: 0x4a DIR32 __imp__TlsGetValue
AgTlsVec<32, 28, 1>* AgTlsVec<32, 28, 1>::Detach_0080c0f0(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 32);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 28);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080c650 ?Detach_0080c650@?$AgTlsVec@$0CA@$0DA@$00@exe_ag@@QAEPAU12@I@Z size=97
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
// RELOC: 0x43 DIR32 _g_AG_TlsIndex
// RELOC: 0x4a DIR32 __imp__TlsGetValue
AgTlsVec<32, 48, 1>* AgTlsVec<32, 48, 1>::Detach_0080c650(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 32);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 48);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080b100 ?Detach_0080b100@?$AgTlsVec@$0DA@$0BA@$00@exe_ag@@QAEPAU12@I@Z size=100
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
// RELOC: 0x46 DIR32 _g_AG_TlsIndex
// RELOC: 0x4d DIR32 __imp__TlsGetValue
AgTlsVec<48, 16, 1>* AgTlsVec<48, 16, 1>::Detach_0080b100(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 48);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 16);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080b170 ?Detach_0080b170@?$AgTlsVec@$0DA@$0BA@$00@exe_ag@@QAEPAU12@I@Z size=100
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
// RELOC: 0x46 DIR32 _g_AG_TlsIndex
// RELOC: 0x4d DIR32 __imp__TlsGetValue
AgTlsVec<48, 16, 1>* AgTlsVec<48, 16, 1>::Detach_0080b170(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 48);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 16);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080b400 ?Detach_0080b400@?$AgTlsVec@$0DA@$0BA@$00@exe_ag@@QAEPAU12@I@Z size=100
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
// RELOC: 0x46 DIR32 _g_AG_TlsIndex
// RELOC: 0x4d DIR32 __imp__TlsGetValue
AgTlsVec<48, 16, 1>* AgTlsVec<48, 16, 1>::Detach_0080b400(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 48);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 16);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080b470 ?Detach_0080b470@?$AgTlsVec@$0DA@$0BA@$00@exe_ag@@QAEPAU12@I@Z size=100
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
// RELOC: 0x46 DIR32 _g_AG_TlsIndex
// RELOC: 0x4d DIR32 __imp__TlsGetValue
AgTlsVec<48, 16, 1>* AgTlsVec<48, 16, 1>::Detach_0080b470(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 48);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 16);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080b550 ?Detach_0080b550@?$AgTlsVec@$0DA@$0BA@$00@exe_ag@@QAEPAU12@I@Z size=100
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
// RELOC: 0x46 DIR32 _g_AG_TlsIndex
// RELOC: 0x4d DIR32 __imp__TlsGetValue
AgTlsVec<48, 16, 1>* AgTlsVec<48, 16, 1>::Detach_0080b550(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 48);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 16);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080b5c0 ?Detach_0080b5c0@?$AgTlsVec@$0DA@$0BA@$00@exe_ag@@QAEPAU12@I@Z size=100
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
// RELOC: 0x46 DIR32 _g_AG_TlsIndex
// RELOC: 0x4d DIR32 __imp__TlsGetValue
AgTlsVec<48, 16, 1>* AgTlsVec<48, 16, 1>::Detach_0080b5c0(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 48);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 16);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080b9c0 ?Detach_0080b9c0@?$AgTlsVec@$0DA@$0BM@$00@exe_ag@@QAEPAU12@I@Z size=100
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
// RELOC: 0x46 DIR32 _g_AG_TlsIndex
// RELOC: 0x4d DIR32 __imp__TlsGetValue
AgTlsVec<48, 28, 1>* AgTlsVec<48, 28, 1>::Detach_0080b9c0(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 48);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 28);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080ba30 ?Detach_0080ba30@?$AgTlsVec@$0DA@$0BM@$00@exe_ag@@QAEPAU12@I@Z size=100
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
// RELOC: 0x46 DIR32 _g_AG_TlsIndex
// RELOC: 0x4d DIR32 __imp__TlsGetValue
AgTlsVec<48, 28, 1>* AgTlsVec<48, 28, 1>::Detach_0080ba30(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 48);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 28);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080c010 ?Detach_0080c010@?$AgTlsVec@$0DA@$0BM@$00@exe_ag@@QAEPAU12@I@Z size=100
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
// RELOC: 0x46 DIR32 _g_AG_TlsIndex
// RELOC: 0x4d DIR32 __imp__TlsGetValue
AgTlsVec<48, 28, 1>* AgTlsVec<48, 28, 1>::Detach_0080c010(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 48);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 28);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0080c080 ?Detach_0080c080@?$AgTlsVec@$0DA@$0BM@$00@exe_ag@@QAEPAU12@I@Z size=100
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
// RELOC: 0x46 DIR32 _g_AG_TlsIndex
// RELOC: 0x4d DIR32 __imp__TlsGetValue
AgTlsVec<48, 28, 1>* AgTlsVec<48, 28, 1>::Detach_0080c080(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 48);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 28);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x008086b0 ?Detach_008086b0@?$AgTlsVec@$0EA@$0BA@$00@exe_ag@@QAEPAU12@I@Z size=97
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
// RELOC: 0x43 DIR32 _g_AG_TlsIndex
// RELOC: 0x4a DIR32 __imp__TlsGetValue
AgTlsVec<64, 16, 1>* AgTlsVec<64, 16, 1>::Detach_008086b0(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 64);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 16);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00808b40 ?Detach_00808b40@?$AgTlsVec@$0EA@$0BA@$00@exe_ag@@QAEPAU12@I@Z size=97
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x27 DIR32 _g_AG_00C9D034
// RELOC: 0x43 DIR32 _g_AG_TlsIndex
// RELOC: 0x4a DIR32 __imp__TlsGetValue
AgTlsVec<64, 16, 1>* AgTlsVec<64, 16, 1>::Detach_00808b40(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 64);
    }
    bool do_detach = (flags & 1) != 0;
    m_data = 0;
    m_cap = 0x80000000u;
    if (do_detach) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 16);
    }
    return this;
}

// ---------------------------------------------------------------------------
// Reciprocal square root: store 1.0f / sqrt(m_x) through an out pointer.
// ---------------------------------------------------------------------------

struct AgSqrtObj {
    float m_x;  // +0
    void InvSqrt_816260(float* out);
    void InvSqrt_816280(float* out);
};

// FUNCTION: SpinTires.exe 0x00816260 ?InvSqrt_816260@AgSqrtObj@exe_ag@@QAEXPAM@Z size=28
// RELOC: 0x4 REL32 __CIsqrt
void AgSqrtObj::InvSqrt_816260(float* out) {
    *out = 1.0f / sqrt(m_x);
}

// FUNCTION: SpinTires.exe 0x00816280 ?InvSqrt_816280@AgSqrtObj@exe_ag@@QAEXPAM@Z size=28
// RELOC: 0x4 REL32 __CIsqrt
void AgSqrtObj::InvSqrt_816280(float* out) {
    *out = 1.0f / sqrt(m_x);
}

// ---------------------------------------------------------------------------
// Capacity-doubling resize: grow to max(2*cap, n) through FUN_005973d0,
// then publish n as the element count. The tag selects the source site.
// ---------------------------------------------------------------------------

template<int ELEM, int TAG> struct AgResizeDouble {
    u32 m_data;   // +0
    int m_count;  // +4
    int m_cap;    // +8

    void ResizeA_00800c80(void* alloc, int n);
    void ResizeA_008015f0(void* alloc, int n);
    void ResizeA_00801fa0(void* alloc, int n);
    void ResizeA_00806c10(void* alloc, int n);
    void ResizeA_00806b50(void* alloc, int n);
    void Resize_00800cc0(int n);
    void Resize_00801670(int n);
    void Resize_00801fe0(int n);
    void Resize_00806cd0(int n);
    void Resize_00806d10(int n);
};


// FUNCTION: SpinTires.exe 0x00800c80 ?ResizeA_00800c80@?$AgResizeDouble@$0GA@$0A@@exe_ag@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
void AgResizeDouble<96,0>::ResizeA_00800c80(void* alloc, int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0((u32)alloc, this, cap, 96);
    }
    m_count = n;
}

// FUNCTION: SpinTires.exe 0x008015f0 ?ResizeA_008015f0@?$AgResizeDouble@$03$0A@@exe_ag@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
void AgResizeDouble<4,0>::ResizeA_008015f0(void* alloc, int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0((u32)alloc, this, cap, 4);
    }
    m_count = n;
}

// FUNCTION: SpinTires.exe 0x00801fa0 ?ResizeA_00801fa0@?$AgResizeDouble@$00$0A@@exe_ag@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
void AgResizeDouble<1,0>::ResizeA_00801fa0(void* alloc, int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0((u32)alloc, this, cap, 1);
    }
    m_count = n;
}

// FUNCTION: SpinTires.exe 0x00806c10 ?ResizeA_00806c10@?$AgResizeDouble@$00$0A@@exe_ag@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
void AgResizeDouble<1,0>::ResizeA_00806c10(void* alloc, int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0((u32)alloc, this, cap, 1);
    }
    m_count = n;
}

// FUNCTION: SpinTires.exe 0x00806b50 ?ResizeA_00806b50@?$AgResizeDouble@$0OA@$0A@@exe_ag@@QAEXPAXH@Z size=56
// RELOC: 0x29 REL32 _FUN_005973d0
void AgResizeDouble<224,0>::ResizeA_00806b50(void* alloc, int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0((u32)alloc, this, cap, 224);
    }
    m_count = n;
}

// FUNCTION: SpinTires.exe 0x00800cc0 ?Resize_00800cc0@?$AgResizeDouble@$0GA@$0A@@exe_ag@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_AG_00C9D034
// RELOC: 0x26 REL32 _FUN_005973d0
void AgResizeDouble<96,0>::Resize_00800cc0(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0((u32)&g_AG_00C9D034, this, cap, 96);
    }
    m_count = n;
}

// FUNCTION: SpinTires.exe 0x00801670 ?Resize_00801670@?$AgResizeDouble@$03$0A@@exe_ag@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_AG_00C9D034
// RELOC: 0x26 REL32 _FUN_005973d0
void AgResizeDouble<4,0>::Resize_00801670(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0((u32)&g_AG_00C9D034, this, cap, 4);
    }
    m_count = n;
}

// FUNCTION: SpinTires.exe 0x00801fe0 ?Resize_00801fe0@?$AgResizeDouble@$00$0A@@exe_ag@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_AG_00C9D034
// RELOC: 0x26 REL32 _FUN_005973d0
void AgResizeDouble<1,0>::Resize_00801fe0(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0((u32)&g_AG_00C9D034, this, cap, 1);
    }
    m_count = n;
}

// FUNCTION: SpinTires.exe 0x00806cd0 ?Resize_00806cd0@?$AgResizeDouble@$00$0A@@exe_ag@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_AG_00C9D034
// RELOC: 0x26 REL32 _FUN_005973d0
void AgResizeDouble<1,0>::Resize_00806cd0(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0((u32)&g_AG_00C9D034, this, cap, 1);
    }
    m_count = n;
}

// FUNCTION: SpinTires.exe 0x00806d10 ?Resize_00806d10@?$AgResizeDouble@$0OA@$0A@@exe_ag@@QAEXH@Z size=56
// RELOC: 0x24 DIR32 _g_AG_00C9D034
// RELOC: 0x29 REL32 _FUN_005973d0
void AgResizeDouble<224,0>::Resize_00806d10(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0((u32)&g_AG_00C9D034, this, cap, 224);
    }
    m_count = n;
}

// ---------------------------------------------------------------------------
// Tail-jump vtable forwarders: scale the second stack argument by the element
// size, then tail-jump to virtual slot +0x10.
// ---------------------------------------------------------------------------

template<int K> struct AgVtTail {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void Slot(u32 a, u32 i);   // vtable slot +0x10
    void Forward(u32 a, u32 i) { Slot(a, i * K); }
};


struct AgVtTail_00807d20 : AgVtTail<64> {
    void Forward(u32 a, u32 i);
};

// FUNCTION: SpinTires.exe 0x00807d20 ?Forward@AgVtTail_00807d20@exe_ag@@QAEXII@Z size=18
void AgVtTail_00807d20::Forward(u32 a, u32 i) {
    Slot(a, i * 64);
}

struct AgVtTail_00807d50 : AgVtTail<64> {
    void Forward(u32 a, u32 i);
};

// FUNCTION: SpinTires.exe 0x00807d50 ?Forward@AgVtTail_00807d50@exe_ag@@QAEXII@Z size=18
void AgVtTail_00807d50::Forward(u32 a, u32 i) {
    Slot(a, i * 64);
}

struct AgVtTail_00807de0 : AgVtTail<32> {
    void Forward(u32 a, u32 i);
};

// FUNCTION: SpinTires.exe 0x00807de0 ?Forward@AgVtTail_00807de0@exe_ag@@QAEXII@Z size=18
void AgVtTail_00807de0::Forward(u32 a, u32 i) {
    Slot(a, i * 32);
}

struct AgVtTail_0080a870 : AgVtTail<32> {
    void Forward(u32 a, u32 i);
};

// FUNCTION: SpinTires.exe 0x0080a870 ?Forward@AgVtTail_0080a870@exe_ag@@QAEXII@Z size=18
void AgVtTail_0080a870::Forward(u32 a, u32 i) {
    Slot(a, i * 32);
}

struct AgVtTail_00807d80 : AgVtTail<8> {
    void Forward(u32 a, u32 i);
};

// FUNCTION: SpinTires.exe 0x00807d80 ?Forward@AgVtTail_00807d80@exe_ag@@QAEXII@Z size=21
void AgVtTail_00807d80::Forward(u32 a, u32 i) {
    Slot(a, i * 8);
}

struct AgVtTail_00807db0 : AgVtTail<8> {
    void Forward(u32 a, u32 i);
};

// FUNCTION: SpinTires.exe 0x00807db0 ?Forward@AgVtTail_00807db0@exe_ag@@QAEXII@Z size=21
void AgVtTail_00807db0::Forward(u32 a, u32 i) {
    Slot(a, i * 8);
}

struct AgVtTail_0080a7e0 : AgVtTail<4> {
    void Forward(u32 a, u32 i);
};

// FUNCTION: SpinTires.exe 0x0080a7e0 ?Forward@AgVtTail_0080a7e0@exe_ag@@QAEXII@Z size=19
void AgVtTail_0080a7e0::Forward(u32 a, u32 i) {
    Slot(a, i * 4);
}

struct AgVtTail_0080a810 : AgVtTail<5> {
    void Forward(u32 a, u32 i);
};

// FUNCTION: SpinTires.exe 0x0080a810 ?Forward@AgVtTail_0080a810@exe_ag@@QAEXII@Z size=18
void AgVtTail_0080a810::Forward(u32 a, u32 i) {
    Slot(a, i * 5);
}

struct AgVtTail_0080a7a0 : AgVtTail<48> {
    void Forward(u32 a, u32 i);
};

// FUNCTION: SpinTires.exe 0x0080a7a0 ?Forward@AgVtTail_0080a7a0@exe_ag@@QAEXII@Z size=21
void AgVtTail_0080a7a0::Forward(u32 a, u32 i) {
    Slot(a, i * 48);
}

struct AgVtTail_0080a840 : AgVtTail<6> {
    void Forward(u32 a, u32 i);
};

// FUNCTION: SpinTires.exe 0x0080a840 ?Forward@AgVtTail_0080a840@exe_ag@@QAEXII@Z size=20
void AgVtTail_0080a840::Forward(u32 a, u32 i) {
    Slot(a, i * 6);
}

struct AgVtTail_00807e10 : AgVtTail<12> {
    void Forward(u32 a, u32 i);
};

// FUNCTION: SpinTires.exe 0x00807e10 ?Forward@AgVtTail_00807e10@exe_ag@@QAEXII@Z size=22
void AgVtTail_00807e10::Forward(u32 a, u32 i) {
    Slot(a, i * 12);
}

// ---------------------------------------------------------------------------
// Tagged release through a caller-supplied allocator (virtual slot +0x10).
// ---------------------------------------------------------------------------


// FUNCTION: SpinTires.exe 0x00808250 ?RelAlloc_00808250@?$AgRelVec@$0EA@@exe_ag@@QAEXPAUAgAlloc@2@@Z size=57
void AgRelVec<64>::RelAlloc_00808250(AgAlloc* alloc) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        alloc->Free(m_data, (cap & 0x3fffffffu) * 64);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x008082f0 ?RelAlloc_008082f0@?$AgRelVec@$07@exe_ag@@QAEXPAUAgAlloc@2@@Z size=60
void AgRelVec<8>::RelAlloc_008082f0(AgAlloc* alloc) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        alloc->Free(m_data, (cap & 0x3fffffffu) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0080ae00 ?RelAlloc_0080ae00@?$AgRelVec@$0DA@@exe_ag@@QAEXPAUAgAlloc@2@@Z size=60
void AgRelVec<48>::RelAlloc_0080ae00(AgAlloc* alloc) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        alloc->Free(m_data, (cap & 0x3fffffffu) * 48);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0080ae40 ?RelAlloc_0080ae40@?$AgRelVec@$03@exe_ag@@QAEXPAUAgAlloc@2@@Z size=58
void AgRelVec<4>::RelAlloc_0080ae40(AgAlloc* alloc) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        alloc->Free(m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0080ae80 ?RelAlloc_0080ae80@?$AgRelVec@$04@exe_ag@@QAEXPAUAgAlloc@2@@Z size=57
void AgRelVec<5>::RelAlloc_0080ae80(AgAlloc* alloc) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        alloc->Free(m_data, (cap & 0x3fffffffu) * 5);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0080aec0 ?RelAlloc_0080aec0@?$AgRelVec@$05@exe_ag@@QAEXPAUAgAlloc@2@@Z size=59
void AgRelVec<6>::RelAlloc_0080aec0(AgAlloc* alloc) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        alloc->Free(m_data, (cap & 0x3fffffffu) * 6);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0080af00 ?RelAlloc_0080af00@?$AgRelVec@$0CA@@exe_ag@@QAEXPAUAgAlloc@2@@Z size=57
void AgRelVec<32>::RelAlloc_0080af00(AgAlloc* alloc) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        alloc->Free(m_data, (cap & 0x3fffffffu) * 32);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// ---------------------------------------------------------------------------
// Small flag/vtable helpers and an overlapping-safe byte copy.
// ---------------------------------------------------------------------------

struct AgFlagObj {
    u32 m_pad00;    // +0
    u16 m_w04;      // +4
    AgFlagObj* Reset_808070(u32 flags);
};
DECOMP_OFFSET_ASSERT(AgFlagObj, m_w04, 0x04);

// FUNCTION: SpinTires.exe 0x00808070 ?Reset_808070@AgFlagObj@exe_ag@@QAEPAU12@I@Z size=48
// RELOC: 0x12 DIR32 _g_AG_TlsIndex
// RELOC: 0x19 DIR32 __imp__TlsGetValue
AgFlagObj* AgFlagObj::Reset_808070(u32 flags) {
    m_w04 = 0;
    if (flags & 1) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 8);
    }
    return this;
}

struct AgVtInitObj {
    u32* m_vptr;    // +0
    u16 m_w04;      // +4
    AgVtInitObj* Reset_807630(u32 flags);
};
DECOMP_OFFSET_ASSERT(AgVtInitObj, m_w04, 0x04);

// FUNCTION: SpinTires.exe 0x00807630 ?Reset_807630@AgVtInitObj@exe_ag@@QAEPAU12@I@Z size=50
// RELOC: 0x11 DIR32 _g_AG_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue
AgVtInitObj* AgVtInitObj::Reset_807630(u32 flags) {
    m_vptr = (u32*)0x00bece58;
    if (flags & 1) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, m_w04);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00806570 _FUN_00806570 size=32
extern "C" void __cdecl FUN_00806570(u8* dst, u8* src, int n) {
    if (n > 0) {
        u8* d = dst;
        u8* s = src;
        int delta = (int)(s - d);
        do { *d = d[delta]; ++d; } while (--n != 0);
    }
}

// ---------------------------------------------------------------------------
// Conditional vtable installation through the constructor at 0x008207a0.
// ---------------------------------------------------------------------------

struct AgVtCtor {
    u32 m_vptr;     // +0
    void Ctor(u32* vt);
};

// FUNCTION: SpinTires.exe 0x00807830 _FUN_00807830 size=19
// RELOC: 0xe REL32 _FUN_008207a0
extern "C" void __cdecl FUN_00807830(AgVtCtor* p, u32* vt) {
    if (p) p->Ctor(vt);
}

// ---------------------------------------------------------------------------
// Inline-storage range initializer and two TLS-release helpers.
// ---------------------------------------------------------------------------

struct AgRangeInit {
    u32 m_ptr00;          // +0x00
    u32 m_count04;        // +0x04
    u32 m_cap08;          // +0x08
    u8 m_pad0c[0x80];     // +0x0c..+0x8b
    u32 m_8c;             // +0x8c
    u32 m_90;             // +0x90
    u32 m_94;             // +0x94
    AgRangeInit();
};
DECOMP_SIZE_ASSERT(AgRangeInit, 0x98);

// FUNCTION: SpinTires.exe 0x008073e0 ??0AgRangeInit@exe_ag@@QAE@XZ size=47
AgRangeInit::AgRangeInit() {
    m_ptr00 = (u32)((u8*)this + 0xc);
    m_count04 = 0;
    m_cap08 = 0x80000020u;
    m_8c = (u32)((u8*)this + 0x98);
    m_90 = 0;
    m_94 = 0x80000020u;
}

struct AgClear8030 {
    u8 m_pad00[0x24];
    u32 m_24;
    u32 m_28;
    u8 m_pad2c[0x0a];
    u16 m_36;
    AgClear8030* Reset_808030(u32 flags);
};
DECOMP_OFFSET_ASSERT(AgClear8030, m_36, 0x36);

// FUNCTION: SpinTires.exe 0x00808030 ?Reset_808030@AgClear8030@exe_ag@@QAEPAU12@I@Z size=54
// RELOC: 0x18 DIR32 _g_AG_TlsIndex
// RELOC: 0x1f DIR32 __imp__TlsGetValue
AgClear8030* AgClear8030::Reset_808030(u32 flags) {
    m_36 = 0;
    m_24 = 0;
    m_28 = 0;
    if (flags & 1) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, 0x40);
    }
    return this;
}


// ---------------------------------------------------------------------------
// Capacity-doubling append of a 32-byte record via FUN_00597460.
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_00597460(void* alloc, void* p, u32 elem);

struct AgRec32 {
    u32 m_w[8];
};
DECOMP_SIZE_ASSERT(AgRec32, 0x20);

struct AgPush32 {
    u32 m_data;     // +0
    u32 m_count;    // +4
    u32 m_cap;      // +8
    void Push32_8015b0(void* alloc, const AgRec32* src);
    void Push32_801630(const AgRec32* src);
};
DECOMP_OFFSET_ASSERT(AgPush32, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x008015b0 ?Push32_8015b0@AgPush32@exe_ag@@QAEXPAXPBUAgRec32@2@@Z size=64
// RELOC: 0x1a REL32 _FUN_00597460
void AgPush32::Push32_8015b0(void* alloc, const AgRec32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(alloc, this, 0x20);
    }
    AgRec32* dst = (AgRec32*)(m_data + m_count * 0x20);
    if (dst) {
        *dst = *src;
    }
    m_count += 1;
}

// FUNCTION: SpinTires.exe 0x00801630 ?Push32_801630@AgPush32@exe_ag@@QAEXPBUAgRec32@2@@Z size=64
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x1a REL32 _FUN_00597460
void AgPush32::Push32_801630(const AgRec32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460((void*)&g_AG_00C9D034, this, 0x20);
    }
    AgRec32* dst = (AgRec32*)(m_data + m_count * 0x20);
    if (dst) {
        *dst = *src;
    }
    m_count += 1;
}

// ---------------------------------------------------------------------------
// First set flag bit after a given index, or 0xFFFF.
// ---------------------------------------------------------------------------

struct AgFlagScan {
    u8 m_pad00[8];        // +0x00..+0x07
    const u8* m_flags8;   // +0x08
    u32 m_countC;         // +0x0c
    u8 m_pad10[0x18];     // +0x10..+0x27
    const u8* m_flags28;  // +0x28
    u32 m_count2C;        // +0x2c
    void Find_81c840(u16* out, u16 after);
    void Find_81c8a0(u16* out, u16 after);
};
DECOMP_OFFSET_ASSERT(AgFlagScan, m_count2C, 0x2c);

// FUNCTION: SpinTires.exe 0x0081c840 ?Find_81c840@AgFlagScan@exe_ag@@QAEXPAGG@Z size=75
void AgFlagScan::Find_81c840(u16* out, u16 after) {
    u16 idx = after + 1;
    if (idx < (u16)m_count2C) {
        do {
            if (m_flags28[idx * 8 + 4] & 1) {
                *out = idx;
                return;
            }
            idx = idx + 1;
        } while (idx < (u16)m_count2C);
    }
    *out = 0xffff;
}

// FUNCTION: SpinTires.exe 0x0081c8a0 ?Find_81c8a0@AgFlagScan@exe_ag@@QAEXPAGG@Z size=78
void AgFlagScan::Find_81c8a0(u16* out, u16 after) {
    u16 idx = after + 1;
    if (idx < (u16)m_countC) {
        do {
            if (m_flags8[idx * 0x40 + 0x36] & 1) {
                *out = idx;
                return;
            }
            idx = idx + 1;
        } while (idx < (u16)m_countC);
    }
    *out = 0xffff;
}

// ---------------------------------------------------------------------------
// Twelve-word scatter copy to three destination pointers in the owner.
// ---------------------------------------------------------------------------

struct AgCopy12 {
    u8 m_pad00[0x64];   // +0x00..+0x63
    u32* m_64;          // +0x64
    u32* m_68;          // +0x68
    u32* m_6c;          // +0x6c
    u32 m_70;           // +0x70
    void Copy_816a60(const u32* src);
};
DECOMP_OFFSET_ASSERT(AgCopy12, m_6c, 0x6c);

// FUNCTION: SpinTires.exe 0x00816a60 ?Copy_816a60@AgCopy12@exe_ag@@QAEXPBI@Z size=93
void AgCopy12::Copy_816a60(const u32* src) {
    u32* d0 = m_6c;
    d0[0] = src[0];
    d0[1] = src[1];
    d0[2] = src[2];
    d0[3] = src[3];
    u32* d1 = m_64;
    d1[0] = src[4];
    d1[1] = src[5];
    d1[2] = src[6];
    d1[3] = src[7];
    u32* d2 = m_68;
    d2[0] = src[8];
    d2[1] = src[9];
    d2[2] = src[10];
    d2[3] = src[11];
    m_70 = 1;
}


// ---------------------------------------------------------------------------
// Twelve-word scatter copy with a per-instantiation destination offset.
// ---------------------------------------------------------------------------

template<int D> struct AgCopy12Off {
    u8 m_pad00[0x64];   // +0x00..+0x63
    u32* m_64;          // +0x64
    u32* m_68;          // +0x68
    u32* m_6c;          // +0x6c
    u32 m_70;           // +0x70
    __forceinline void CopyImpl(const u32* src) {
        u32* d0 = (u32*)((u8*)m_6c + D);
        d0[0] = src[0];
        d0[1] = src[1];
        d0[2] = src[2];
        d0[3] = src[3];
        u32* d1 = (u32*)((u8*)m_64 + D);
        d1[0] = src[4];
        d1[1] = src[5];
        d1[2] = src[6];
        d1[3] = src[7];
        u32* d2 = (u32*)((u8*)m_68 + D);
        d2[0] = src[8];
        d2[1] = src[9];
        d2[2] = src[10];
        d2[3] = src[11];
        m_70 = 2;
    }
    void Copy_816ac0(const u32* src);
    void Copy_816b30(const u32* src);
    void Copy_816ba0(const u32* src);
};
DECOMP_OFFSET_ASSERT(AgCopy12Off<0x10>, m_6c, 0x6c);

// FUNCTION: SpinTires.exe 0x00816ac0 ?Copy_816ac0@?$AgCopy12Off@$0BA@@exe_ag@@QAEXPBI@Z size=108
void AgCopy12Off<0x10>::Copy_816ac0(const u32* src) { CopyImpl(src); }

// FUNCTION: SpinTires.exe 0x00816b30 ?Copy_816b30@?$AgCopy12Off@$0CA@@exe_ag@@QAEXPBI@Z size=108
void AgCopy12Off<0x20>::Copy_816b30(const u32* src) { CopyImpl(src); }

// FUNCTION: SpinTires.exe 0x00816ba0 ?Copy_816ba0@?$AgCopy12Off@$0DA@@exe_ag@@QAEXPBI@Z size=108
void AgCopy12Off<0x30>::Copy_816ba0(const u32* src) { CopyImpl(src); }

// ---------------------------------------------------------------------------
// Propagate a tag to every non-null element of a 0x60-stride pointer array.
// ---------------------------------------------------------------------------

struct AgSet2c {
    u8 m_pad00[0x0c];  // +0x00..+0x0b
    u32 m_0c;          // +0x0c
    u32* m_data;       // +0x10
    u32 m_count;       // +0x14
    void Set_8000b0(u32 val);
};
DECOMP_OFFSET_ASSERT(AgSet2c, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(AgSet2c, m_data, 0x10);
DECOMP_OFFSET_ASSERT(AgSet2c, m_count, 0x14);

// FUNCTION: SpinTires.exe 0x008000b0 ?Set_8000b0@AgSet2c@exe_ag@@QAEXI@Z size=46
void AgSet2c::Set_8000b0(u32 val) {
    m_0c = val;
    int total = (int)m_count;
    if (total > 0) {
        int remaining = total;
        int off = 0;
        do {
            u32* el = *(u32**)(((u8*)m_data) + off);
            if (el) {
                *(u32*)((u8*)el + 0x2c) = val;
            }
            off += 0x60;
            --remaining;
        } while (remaining != 0);
    }
}


extern "C" void __fastcall FUN_005953e0(void* elem);

struct AgDestrVec {
    u32* m_vptr;        // +0x00
    u8 m_pad04[0x0c];   // +0x04..+0x0f
    void** m_data;      // +0x10
    int m_count;        // +0x14
    u32 m_cap;          // +0x18
    void Release_801420();
};
DECOMP_OFFSET_ASSERT(AgDestrVec, m_data, 0x10);
DECOMP_OFFSET_ASSERT(AgDestrVec, m_cap, 0x18);

// FUNCTION: SpinTires.exe 0x00801420 ?Release_801420@AgDestrVec@exe_ag@@QAEXXZ size=101
// RELOC: 0x18 REL32 @FUN_005953e0@4
// RELOC: 0x35 DIR32 _g_AG_00C9D034
// RELOC: 0x48 DIR32 _g_AG_00C9D034
void AgDestrVec::Release_801420() {
    m_vptr = (u32*)0x00c0dc7c;
    for (int i = 0; i < m_count; ++i) {
        FUN_005953e0(m_data[i]);
    }
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
    m_vptr = (u32*)0x00bece58;
}


// ---------------------------------------------------------------------------
// Slot-table lookup at 0x00800dd0 and 32-byte record copy loop.

// Third-pass residue note: 0x00804fe0 (248B, functions.tsv truncates to 242B).
// Two capacity-doubling resizes via FUN_005973d0 (inner elem=1, outer elem=4),
// byte copies and a vtable slot +8 call. First differing instruction:
// `push ebp` (target saves four callee-saved regs ebx/ebp/esi/edi) vs
// `push esi` / different register pressure in single-TU MSVC9. LTCG register-
// allocation residue; documented, not forced.



// ---------------------------------------------------------------------------
// Slot-table lookup at 0x00800dd0 and 32-byte record copy loop.
// ---------------------------------------------------------------------------

struct AgRec8 { u32 m_w[8]; };
DECOMP_SIZE_ASSERT(AgRec8, 0x20);

struct AgSlotTable {
    u8 m_pad00[8];      // +0x00..+0x07
    int m_off08;        // +0x08
    int m_mod0c;        // +0x0c
    u32 m_base10;       // +0x10
    __declspec(noinline) void* At_800dd0(int i);
};
DECOMP_OFFSET_ASSERT(AgSlotTable, m_mod0c, 0x0c);
DECOMP_OFFSET_ASSERT(AgSlotTable, m_base10, 0x10);

void* AgSlotTable::At_800dd0(int i) {
    int rem = (m_off08 + i) % m_mod0c;
    return (void*)(m_base10 + rem * 0x20);
}

struct AgSlotOwner {
    u8 m_pad00[0x10];     // +0x00..+0x0f
    AgSlotTable** m_tbl;  // +0x10
    void Copy_800e00(int unused, int idx, AgRec8* out);
};
DECOMP_OFFSET_ASSERT(AgSlotOwner, m_tbl, 0x10);

// FUNCTION: SpinTires.exe 0x00800e00 ?Copy_800e00@AgSlotOwner@exe_ag@@QAEXHHPAUAgRec8@2@@Z size=100
// RELOC: 0x22 REL32 ?At_800dd0@AgSlotTable@exe_ag@@QAEPAXH@Z
void AgSlotOwner::Copy_800e00(int unused, int idx, AgRec8* out) {
    (void)unused;
    AgSlotTable* tbl = m_tbl[idx];
    int n = tbl->m_mod0c;
    for (int i = 0; i < n; ++i) {
        u32* src = (u32*)tbl->At_800dd0(i);
        u32* dst = (u32*)out;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        src += 4;
        dst[4] = src[0];
        dst[5] = src[1];
        dst[6] = src[2];
        dst[7] = src[3];
        out = (AgRec8*)(dst + 8);
    }
}


// ---------------------------------------------------------------------------
// Float-zero and global-table initializer at 0x00802220.
// ---------------------------------------------------------------------------

extern "C" u32 g_AG_0000BED100, g_AG_0000BED104, g_AG_0000BED108, g_AG_0000BED10C;
extern "C" u32 g_AG_0000BED110, g_AG_0000BED114, g_AG_0000BED118, g_AG_0000BED11C;
extern "C" u32 g_AG_0000BED120, g_AG_0000BED124, g_AG_0000BED128, g_AG_0000BED12C;

struct AgInit802220 {
    u8 m_00;            // +0x00
    u8 m_01;            // +0x01
    u8 m_pad02[6];      // +0x02..+0x07
    float m_08;         // +0x08
    u8 m_pad0c[4];      // +0x0c..+0x0f
    float m_10[8];      // +0x10..+0x2f
    float m_30[4];      // +0x30..+0x3f
    u32 m_40[12];       // +0x40..+0x6c
    float m_70[4];      // +0x70..+0x7f
};
DECOMP_OFFSET_ASSERT(AgInit802220, m_30, 0x30);
DECOMP_OFFSET_ASSERT(AgInit802220, m_40, 0x40);
DECOMP_OFFSET_ASSERT(AgInit802220, m_70, 0x70);

// FUNCTION: SpinTires.exe 0x00802220 _FUN_00802220@8 size=175
// RELOC: 0x42 DIR32 _g_AG_0000BED100
// RELOC: 0x4b DIR32 _g_AG_0000BED104
// RELOC: 0x54 DIR32 _g_AG_0000BED108
// RELOC: 0x5d DIR32 _g_AG_0000BED10C
// RELOC: 0x66 DIR32 _g_AG_0000BED110
// RELOC: 0x6f DIR32 _g_AG_0000BED114
// RELOC: 0x78 DIR32 _g_AG_0000BED118
// RELOC: 0x81 DIR32 _g_AG_0000BED11C
// RELOC: 0x8a DIR32 _g_AG_0000BED120
// RELOC: 0x93 DIR32 _g_AG_0000BED124
// RELOC: 0x9c DIR32 _g_AG_0000BED128
// RELOC: 0xa5 DIR32 _g_AG_0000BED12C
extern "C" void __stdcall FUN_00802220(void* unused, AgInit802220* p) {
    (void)unused;
    p->m_08 = 0.0f;
    p->m_01 = 0;
    p->m_00 = 1;
    for (int i = 0; i < 4; ++i) p->m_30[i] = 0.0f;
    for (int i = 0; i < 8; ++i) p->m_10[i] = 0.0f;
    for (int i = 0; i < 4; ++i) p->m_70[i] = 0.0f;
    p->m_40[0] = g_AG_0000BED100;
    p->m_40[1] = g_AG_0000BED104;
    p->m_40[2] = g_AG_0000BED108;
    p->m_40[3] = g_AG_0000BED10C;
    p->m_40[4] = g_AG_0000BED110;
    p->m_40[5] = g_AG_0000BED114;
    p->m_40[6] = g_AG_0000BED118;
    p->m_40[7] = g_AG_0000BED11C;
    p->m_40[8] = g_AG_0000BED120;
    p->m_40[9] = g_AG_0000BED124;
    p->m_40[10] = g_AG_0000BED128;
    p->m_40[11] = g_AG_0000BED12C;
}


// ---------------------------------------------------------------------------
// Field-wise struct copy followed by tail-object copy at 0x00595b00.
// ---------------------------------------------------------------------------

struct AgTail {
    void CopyFrom(void* src);
};

struct AgPart {
    u8 m_pad00[4];     // +0x00..+0x03
    u16 m_w04;         // +0x04
    u16 m_w06;         // +0x06
    u32 m_d08;         // +0x08
    u32 m_d0c;         // +0x0c
    u32 m_d10;         // +0x10
    AgTail m_tail;     // +0x14
    u32 m_d18;         // +0x18
    AgPart* Copy_806b10(const AgPart* src);
    AgPart* Copy_806c80(const AgPart* src);
};
DECOMP_OFFSET_ASSERT(AgPart, m_tail, 0x14);
DECOMP_OFFSET_ASSERT(AgPart, m_d18, 0x18);

// FUNCTION: SpinTires.exe 0x00806b10 ?Copy_806b10@AgPart@exe_ag@@QAEPAU12@PBU12@@Z size=59
// RELOC: 0x31 REL32 ?CopyFrom@AgTail@exe_ag@@QAEXPAX@Z
AgPart* AgPart::Copy_806b10(const AgPart* src) {
    m_w04 = src->m_w04;
    m_w06 = src->m_w06;
    m_d08 = src->m_d08;
    m_d0c = src->m_d0c;
    m_d10 = src->m_d10;
    m_tail.CopyFrom((void*)&src->m_tail);
    return this;
}

// FUNCTION: SpinTires.exe 0x00806c80 ?Copy_806c80@AgPart@exe_ag@@QAEPAU12@PBU12@@Z size=67
// RELOC: 0x32 REL32 ?CopyFrom@AgTail@exe_ag@@QAEXPAX@Z
AgPart* AgPart::Copy_806c80(const AgPart* src) {
    m_w04 = src->m_w04;
    m_w06 = src->m_w06;
    m_d08 = src->m_d08;
    m_d0c = src->m_d0c;
    m_d10 = src->m_d10;
    m_tail.CopyFrom((void*)&src->m_tail);
    m_d18 = src->m_d18;
    return this;
}


// ---------------------------------------------------------------------------
// Push 4-byte values sampled at 0x60 stride from a byte buffer into a vector.
// ---------------------------------------------------------------------------

struct AgIntVec {
    u32 m_data;     // +0
    int m_count;    // +4
    u32 m_cap;      // +8
};

struct AgPushFrom {
    u8 m_pad00[0x10];  // +0x00..+0x0f
    const u8* m_src10; // +0x10
    int m_count14;     // +0x14
    u8 m_pad18[4];     // +0x18..+0x1b
    void Push_8006a0(AgIntVec* dst);
};
DECOMP_OFFSET_ASSERT(AgPushFrom, m_count14, 0x14);

// FUNCTION: SpinTires.exe 0x008006a0 ?Push_8006a0@AgPushFrom@exe_ag@@QAEXPAUAgIntVec@2@@Z size=92
// RELOC: 0x2f DIR32 _g_AG_00C9D034
// RELOC: 0x34 REL32 _FUN_00597460
void AgPushFrom::Push_8006a0(AgIntVec* dst) {
    int n = m_count14;
    if (n > 0) {
        int off = 0;
        do {
            u32 val = *(const u32*)(m_src10 + off);
            u32 cap = dst->m_cap & 0x3fffffffu;
            if (dst->m_count == (int)cap) {
                FUN_00597460((void*)&g_AG_00C9D034, dst, 4);
            }
            ((u32*)dst->m_data)[dst->m_count] = val;
            dst->m_count += 1;
            off += 0x60;
            --n;
        } while (n != 0);
    }
}

}  // namespace exe_ag

// ---------------------------------------------------------------------------
// Second-pass residue notes (unclaimed or documented near-matches).
//
// Reverse-order element-clear + tagged-release families (~94-96% near-match):
//   0x008085d0, 0x008088a0, 0x00808a20 (90B, K=8)
//   0x00808560, 0x00808830, 0x008089b0 (98B, K=64)
//   0x00808480 (87B, K=8)  0x00808420 (95B, K=64) — allocator passed in
// First differing instruction: `mov eax,[esi]` (m_data load) before `js`
// vs single-TU `js` before the load; register/schedule residue only.
//
// Nested-vector destructors (6 functions, 135B/143B):
//   0x00809180, 0x008092a0, 0x008093c0 (135B)  0x00809210, 0x00809330,
//   0x00809450 (143B)
// Same source family as exe_r's `VecOfVec<TAG>::Destroy`; target keeps
// `mov ebp,0` + `test eax,eax; js`, single-TU keeps `mov ebp,0x80000000`
// + `test ebp,eax; jne` (constant CSE / LTCG residue).
//
// Other small residue:
//   0x00806590 33B: first diff `mov ecx,[esp+0x8]` vs `mov eax,[esp+0x8]`
//   0x008020c0 10B: first diff `jmp eax` vs `jmp edx` (slot register)
//   0x008073e0 47B: annotated at 70.1%, first diff `mov [eax],ecx` vs
//                   `push esi` (store scheduling before frame save)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Documented blockers (not annotated; evidence only).
//
// FCMOV-select float min/max, 23B each, seven copies:
//   0x00802020 (max)  0x00802040 (min)  0x0080c6c0 (max)  0x0080c6e0 (min)
//   0x00811770 (min)  0x0081bbf0 (max)  0x0081bc10 (min)
// Retail form: `fucomi %st(1), %st` then `fcmovnb %st(1), %st` (max) or
// `fcmovb %st(1), %st` (min). MSVC 9 under /fp:precise emits a branchy
// `fcom`/`fnstsw`/`jp` sequence instead of the conditional move, and this TU
// cannot switch FP models per function (no float_control pragma in VS2008).
//
// Not yet reconstructed (large x87 bodies, standard ABI):
//   0x00801e30 210B ctor: vtable + ~40 float members (mixed fldz/fld1/global
//               constants with x87 stack juggling)
//   0x00802db0 190B aligned-frame (and esp,-16) vector transform
//   0x008162c0 103B aligned-frame dot product (faddl of a double constant)
//   0x0081bcd0  98B aligned-frame cross/dot product
//   0x008169a0  80B pseudo-random float generator (imul + fild + fmull)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Third pass: further instantiations of the verified tagged-buffer-release
// template family (buffer at varying offsets within a record).
// ---------------------------------------------------------------------------

namespace exe_ag {

struct AgRel4At4 {
    u32 m_pad00;        // +0x00
    void* m_data;       // +0x04
    u32 m_count;        // +0x08
    u32 m_cap;          // +0x0c
    void Release();
};
DECOMP_OFFSET_ASSERT(AgRel4At4, m_cap, 0x0c);

// FUNCTION: SpinTires.exe 0x008073a0 ?Release@AgRel4At4@exe_ag@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
void AgRel4At4::Release() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

struct AgVtRel6 {
    u32* m_vptr;        // +0x00
    u8 m_pad04[0x0c];   // +0x04..+0x0f
    void* m_data;       // +0x10
    u32 m_count;        // +0x14
    u32 m_cap;          // +0x18
    void Release();
    AgVtRel6* ReleaseDetach(u32 flags);
};
DECOMP_OFFSET_ASSERT(AgVtRel6, m_data, 0x10);
DECOMP_OFFSET_ASSERT(AgVtRel6, m_cap, 0x18);

// FUNCTION: SpinTires.exe 0x0080bfc0 ?Release@AgVtRel6@exe_ag@@QAEXXZ size=70
// RELOC: 0x16 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
void AgVtRel6::Release() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 6);
    }
    m_data = 0;
    m_cap = 0x80000000u;
    m_vptr = (u32*)0x00bece58;
}

// FUNCTION: SpinTires.exe 0x0080c500 ?ReleaseDetach@AgVtRel6@exe_ag@@QAEPAU12@I@Z size=110
// RELOC: 0x16 DIR32 _g_AG_00C9D034
// RELOC: 0x2a DIR32 _g_AG_00C9D034
// RELOC: 0x4d DIR32 _g_AG_TlsIndex
// RELOC: 0x54 DIR32 __imp__TlsGetValue
AgVtRel6* AgVtRel6::ReleaseDetach(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 6);
    }
    m_data = 0;
    m_cap = 0x80000000u;
    m_vptr = (u32*)0x00bece58;
    if (flags & 1) {
        AgCtx2* ctx = (AgCtx2*)_imp__TlsGetValue(g_AG_TlsIndex);
        ctx->m_vt->m2(this, *(u16*)((u8*)this + 4));
    }
    return this;
}

struct AgTwoRel {
    u8 m_pad00[0x8c];   // +0x00..+0x8b
    void* m_data8c;     // +0x8c
    u32 m_count90;      // +0x90
    u32 m_cap94;        // +0x94
    u8 m_pad98[0x74];   // +0x98..+0x10b
    void Release();
};
DECOMP_OFFSET_ASSERT(AgTwoRel, m_cap94, 0x94);

// FUNCTION: SpinTires.exe 0x00807410 ?Release@AgTwoRel@exe_ag@@QAEXXZ size=130
// RELOC: 0x19 DIR32 _g_AG_00C9D034
// RELOC: 0x2e DIR32 _g_AG_00C9D034
// RELOC: 0x5a DIR32 _g_AG_00C9D034
// RELOC: 0x6d DIR32 _g_AG_00C9D034
void AgTwoRel::Release() {
    u32* cap94 = (u32*)((u8*)this + 0x94);
    u32* count90 = (u32*)((u8*)this + 0x90);
    void** data8c = (void**)((u8*)this + 0x8c);
    u32 cap = *cap94;
    *count90 = 0;
    if (!(cap & 0x80000000u)) {
        ((AgAlloc*)&g_AG_00C9D034)->Free(*data8c, cap & 0x3fffffffu);
    }
    *data8c = 0;
    *cap94 = 0x80000000u;
    AgRelVec<4>* first = (AgRelVec<4>*)this;
    first->Release();
}


// ---------------------------------------------------------------------------
// Array-of-tagged-buffers release family: iterate an array of AgRelVec<K>
// elements in reverse order and release each buffer through the global
// allocator at 0x00c9d034.
// ---------------------------------------------------------------------------

template<int STRIDE, int K> struct AgArrayClear {
    void* m_data;   // +0
    int m_count;    // +4
    void Clear();
};
typedef AgArrayClear<0x20, 1> AgArrayClear20;
DECOMP_OFFSET_ASSERT(AgArrayClear20, m_count, 0x04);

// FUNCTION: SpinTires.exe 0x00808ec0 _FUN_00808ec0 size=87
// RELOC: 0x33 DIR32 _g_AG_00C9D034
// RELOC: 0x3c DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00808ec0(void* base, int count) {
    for (int i = count - 1; i >= 0; --i) {
        ((AgRelVec<1>*)((u8*)base + i * 0x20))->Release();
    }
}

// FUNCTION: SpinTires.exe 0x00808f20 _FUN_00808f20 size=91
// RELOC: 0x37 DIR32 _g_AG_00C9D034
// RELOC: 0x40 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_00808f20(void* base, int count) {
    for (int i = count - 1; i >= 0; --i) {
        ((AgRelVec<4>*)((u8*)base + i * 0xc))->Release();
    }
}

// FUNCTION: SpinTires.exe 0x00808f80 ?Clear@?$AgArrayClear@$0CA@$00@exe_ag@@QAEXXZ size=101
// RELOC: 0x33 DIR32 _g_AG_00C9D034
// RELOC: 0x3c DIR32 _g_AG_00C9D034
void AgArrayClear<0x20, 1>::Clear() {
    int i = m_count - 1;
    if (i >= 0) {
        AgRelVec<1>* e = (AgRelVec<1>*)((u8*)m_data + i * 0x20);
        do {
            e->Release();
            --i;
            e = (AgRelVec<1>*)((u8*)e - 0x20);
        } while (i >= 0);
    }
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x00808ff0 ?Clear@?$AgArrayClear@$0M@$03@exe_ag@@QAEXXZ size=105
// RELOC: 0x37 DIR32 _g_AG_00C9D034
// RELOC: 0x40 DIR32 _g_AG_00C9D034
void AgArrayClear<0xc, 4>::Clear() {
    int i = m_count - 1;
    if (i >= 0) {
        AgRelVec<4>* e = (AgRelVec<4>*)((u8*)m_data + i * 0xc);
        do {
            e->Release();
            --i;
            e = (AgRelVec<4>*)((u8*)e - 0xc);
        } while (i >= 0);
    }
    m_count = 0;
}

}  // namespace exe_ag

// ---------------------------------------------------------------------------
// Fourth pass: virtual-dispatch wrappers with x87 float arguments.
// ---------------------------------------------------------------------------

namespace exe_ag {

struct AgVtFloat3 {
    u32 m_pad00[2];   // +0x00..+0x07
    void (__stdcall* m2)(float, void*, void*, void*);   // +0x08
};
DECOMP_OFFSET_ASSERT(AgVtFloat3, m2, 0x08);

struct AgVtFloat5 {
    u32 m_pad00[2];   // +0x00..+0x07
    void (__stdcall* m2)(float, void*, void*, u32, void*);   // +0x08
};
DECOMP_OFFSET_ASSERT(AgVtFloat5, m2, 0x08);

struct AgWrap21f0 {
    u8 m_pad00[0x38];       // +0x00..+0x37
    AgVtFloat3* m_vt38;     // +0x38
    void Call(float a, void* p);
};
DECOMP_OFFSET_ASSERT(AgWrap21f0, m_vt38, 0x38);

// FUNCTION: SpinTires.exe 0x008021f0 ?Call@AgWrap21f0@exe_ag@@QAEXMPAX@Z size=31
void AgWrap21f0::Call(float a, void* p) {
    AgWrap21f0* self = this;
    AgVtFloat3* sub = self->m_vt38;
    AgVtFloat3* vt = *(AgVtFloat3**)sub;
    vt->m2(a, sub, self, p);
}

struct AgWrap22d0 {
    u8 m_pad00[0x34];       // +0x00..+0x33
    AgVtFloat3* m_vt34;     // +0x34
    void Call(float a, void* p, void* q);
};
DECOMP_OFFSET_ASSERT(AgWrap22d0, m_vt34, 0x34);

// FUNCTION: SpinTires.exe 0x008022d0 ?Call@AgWrap22d0@exe_ag@@QAEXMPAX0@Z size=38
void AgWrap22d0::Call(float a, void* p, void* q) {
    AgVtFloat3* sub = m_vt34;
    sub->m2(a, sub, this, *reinterpret_cast<void**>(q));
}

struct AgWrap20d0 {
    u8 m_pad00[0x20];       // +0x00..+0x1f
    void* m_vt20;           // +0x20
    u8 m_pad24[0x78];       // +0x24..+0x9b
    u32 m_9c;               // +0x9c
    u8 m_padA0[0x10];       // +0xa0..+0xaf
    u8 m_b0;                // +0xb0
    void Call(float a, u8* out);
};
DECOMP_OFFSET_ASSERT(AgWrap20d0, m_vt20, 0x20);
DECOMP_OFFSET_ASSERT(AgWrap20d0, m_9c, 0x9c);
DECOMP_OFFSET_ASSERT(AgWrap20d0, m_b0, 0xb0);

// FUNCTION: SpinTires.exe 0x008020d0 ?Call@AgWrap20d0@exe_ag@@QAEXMPAE@Z size=60
void AgWrap20d0::Call(float a, u8* out) {
    u32 saved = m_b0;
    out[0x0d] = (u8)saved;
    void* sub = m_vt20;
    AgVtFloat5* vt = *(AgVtFloat5**)sub;
    vt->m2(a, sub, this, m_9c, out);
    u32 updated = (u8)out[0x0d];
    m_b0 = (u8)updated;
}

}  // namespace exe_ag

// ---------------------------------------------------------------------------
// Fourth pass: x87 speed-magnitude helpers (sqrt(v0^2+v1^2+v2^2)/D*3600).
// ---------------------------------------------------------------------------

namespace exe_ag {

extern "C" double g_AG_D_c56d58;    // SpinTires.exe 0x00c56d58 (0.0)
extern "C" double g_AG_D_c56e98;    // SpinTires.exe 0x00c56e98 (1000.0)
extern "C" double g_AG_D_c0e650;    // SpinTires.exe 0x00c0e650 (1609.3)
extern "C" double g_AG_D_c57438;    // SpinTires.exe 0x00c57438 (3600.0)

template<int WHICH> struct AgSpeed {
    u8 m_pad00[0x18];       // +0x00..+0x17
    u8* m_v;                // +0x18
    float Calc();
};
typedef AgSpeed<0> AgSpeedKmh;
typedef AgSpeed<1> AgSpeedMph;
DECOMP_OFFSET_ASSERT(AgSpeedKmh, m_v, 0x18);

// FUNCTION: SpinTires.exe 0x008048d0 ?Calc@?$AgSpeed@$00@exe_ag@@QAEMXZ size=90
// RELOC: 0x1d DIR32 _g_AG_D_c56d58
// RELOC: 0x3c REL32 __CIsqrt
// RELOC: 0x48 DIR32 _g_AG_D_c56e98
// RELOC: 0x4e DIR32 _g_AG_D_c57438
template<int WHICH> float AgSpeed<WHICH>::Calc() {
    u8* p = m_v;
    float* v = (float*)(p + 0x1b0);
    float s = (float)(v[0] * v[0] + g_AG_D_c56d58);
    s = (float)(v[1] * v[1] + s);
    s = (float)(v[2] * v[2] + s);
    float r = sqrt(s);
    return (float)(r / (WHICH ? g_AG_D_c56e98 : g_AG_D_c0e650) * g_AG_D_c57438);
}

// FUNCTION: SpinTires.exe 0x00804930 ?Calc@?$AgSpeed@$0A@@exe_ag@@QAEMXZ size=90
// RELOC: 0x1d DIR32 _g_AG_D_c56d58
// RELOC: 0x3c REL32 __CIsqrt
// RELOC: 0x48 DIR32 _g_AG_D_c0e650
// RELOC: 0x4e DIR32 _g_AG_D_c57438
template float AgSpeedKmh::Calc();
template float AgSpeedMph::Calc();

struct AgAligned90 {
    __declspec(align(16)) u32 m_vtbl;   // +0x00
    u8 m_pad[0x8c];                    // +0x04..+0x8f
    void Ctor(struct Z4 unused);
};
struct Z4 { int v; };
DECOMP_SIZE_ASSERT(AgAligned90, 0x90);

// FUNCTION: SpinTires.exe 0x00807860 _FUN_00807860 size=31
// RELOC: 0x14 REL32 ?Ctor@AgAligned90@exe_ag@@QAEXH@Z
extern "C" u32 __cdecl FUN_00807860() {
    AgAligned90 obj;
    Z4 zero = { 0 };
    obj.Ctor(zero);
    return obj.m_vtbl;
}

struct AgElemD8 {
    u32 m_000; // +0x0
    u32 m_004; // +0x4
    u32 m_008; // +0x8
    u32 m_00c; // +0xc
    u32 m_010; // +0x10
    u32 m_014; // +0x14
    u32 m_018; // +0x18
    u32 m_01c; // +0x1c
    float m_020; // +0x20
    u32 m_024; // +0x24
    u32 m_028; // +0x28
    u32 m_02c; // +0x2c
    u32 m_030; // +0x30
    u32 m_034; // +0x34
    u32 m_038; // +0x38
    u32 m_03c; // +0x3c
    u32 m_040; // +0x40
    u32 m_044; // +0x44
    u8 m_pad048[0x8]; // +0x48
    u32 m_050; // +0x50
    u32 m_054; // +0x54
    u32 m_058; // +0x58
    u32 m_05c; // +0x5c
    u32 m_060; // +0x60
    u32 m_064; // +0x64
    u32 m_068; // +0x68
    u32 m_06c; // +0x6c
    float m_070; // +0x70
    u8 m_pad074[0xc]; // +0x74
    u32 m_080; // +0x80
    u32 m_084; // +0x84
    u32 m_088; // +0x88
    u32 m_08c; // +0x8c
    u32 m_090; // +0x90
    u32 m_094; // +0x94
    u32 m_098; // +0x98
    u32 m_09c; // +0x9c
    u32 m_0a0; // +0xa0
    u32 m_0a4; // +0xa4
    u32 m_0a8; // +0xa8
    u32 m_0ac; // +0xac
    u32 m_0b0; // +0xb0
    u32 m_0b4; // +0xb4
    u32 m_0b8; // +0xb8
    u32 m_0bc; // +0xbc
    float m_0c0; // +0xc0
    float m_0c4; // +0xc4
    float m_0c8; // +0xc8
    float m_0cc; // +0xcc
    float m_0d0; // +0xd0
    float m_0d4; // +0xd4
    u8 m_pad0d8[0x0]; // +0xd8
    void Assign(const AgElemD8& src);
};
DECOMP_SIZE_ASSERT(AgElemD8, 0xd8);

// FUNCTION: SpinTires.exe 0x008067e0 ?Assign@AgElemD8@exe_ag@@QAEXABU12@@Z size=433
void AgElemD8::Assign(const AgElemD8& src) {
    m_000 = src.m_000;
    m_004 = src.m_004;
    m_008 = src.m_008;
    m_00c = src.m_00c;
    m_010 = src.m_010;
    m_014 = src.m_014;
    m_018 = src.m_018;
    m_01c = src.m_01c;
    m_020 = src.m_020;
    m_024 = src.m_024;
    m_028 = src.m_028;
    m_02c = src.m_02c;
    m_030 = src.m_030;
    m_034 = src.m_034;
    m_038 = src.m_038;
    m_03c = src.m_03c;
    m_040 = src.m_040;
    m_044 = src.m_044;
    m_050 = src.m_050;
    m_054 = src.m_054;
    m_058 = src.m_058;
    m_05c = src.m_05c;
    m_060 = src.m_060;
    m_064 = src.m_064;
    m_068 = src.m_068;
    m_06c = src.m_06c;
    m_070 = src.m_070;
    m_080 = src.m_080;
    m_084 = src.m_084;
    m_088 = src.m_088;
    m_08c = src.m_08c;
    m_090 = src.m_090;
    m_094 = src.m_094;
    m_098 = src.m_098;
    m_09c = src.m_09c;
    m_0a0 = src.m_0a0;
    m_0a4 = src.m_0a4;
    m_0a8 = src.m_0a8;
    m_0ac = src.m_0ac;
    m_0b0 = src.m_0b0;
    m_0b4 = src.m_0b4;
    m_0b8 = src.m_0b8;
    m_0bc = src.m_0bc;
    m_0c0 = src.m_0c0;
    m_0c4 = src.m_0c4;
    m_0c8 = src.m_0c8;
    m_0cc = src.m_0cc;
    m_0d0 = src.m_0d0;
    m_0d4 = src.m_0d4;
}

struct AgVecE0Alloc {
    u8* m_data;     // +0x00
    int m_count;    // +0x04
    u32 m_cap;      // +0x08
    void Assign(u32 alloc, const AgVecE0Alloc* src, int unused);
};
DECOMP_OFFSET_ASSERT(AgVecE0Alloc, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x00806d50 ?Assign@AgVecE0Alloc@exe_ag@@QAEXIPBU12@H@Z size=204
// RELOC: 0x40 REL32 _FUN_005973d0
// RELOC: 0x67 REL32 ?Assign@AgElemD8@exe_ag@@QAEXABU12@@Z
void AgVecE0Alloc::Assign(u32 alloc, const AgVecE0Alloc* src, int unused) {
    (void)unused;
    int nsrc = src->m_count;
    int n = m_count;
    if (nsrc > n) {
        n = nsrc;
    }
    int cap = m_cap & 0x3fffffff;
    if (cap < nsrc) {
        int grown = cap + cap;
        if (grown < nsrc) {
            grown = nsrc;
        }
        FUN_005973d0(alloc, this, grown, 0xe0);
    }
    const AgElemD8* s = (const AgElemD8*)src->m_data;
    AgElemD8* d = (AgElemD8*)m_data;
    if (n > 0) {
        ptrdiff_t delta = (const u8*)s - (const u8*)d;
        int i = n;
        do {
            d->Assign(*(const AgElemD8*)((const u8*)d + delta));
            d = (AgElemD8*)((u8*)d + 0xe0);
        } while (--i);
    }
    int rest = nsrc - n;
    if (rest > 0) {
        u32* dst = (u32*)((u8*)m_data + n * 0xe0);
        const u32* sr = (const u32*)((const u8*)src->m_data + n * 0xe0);
        if (dst) {
            ptrdiff_t off = sr - dst;
            int c = 0x38;
            do {
                *dst++ = dst[off];
            } while (--c);
        }
    }
    m_count = nsrc;
}

struct AgVecE0Global {
    u8* m_data;     // +0x00
    int m_count;    // +0x04
    u32 m_cap;      // +0x08
    void Assign(const AgVecE0Global* src);
};
DECOMP_OFFSET_ASSERT(AgVecE0Global, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x00806e20 ?Assign@AgVecE0Global@exe_ag@@QAEXPBU12@@Z size=204
// RELOC: 0x3b DIR32 _g_AG_00C9D034
// RELOC: 0x40 REL32 _FUN_005973d0
// RELOC: 0x67 REL32 ?Assign@AgElemD8@exe_ag@@QAEXABU12@@Z
void AgVecE0Global::Assign(const AgVecE0Global* src) {
    int nsrc = src->m_count;
    int n = m_count;
    if (nsrc > n) {
        n = nsrc;
    }
    int cap = m_cap & 0x3fffffff;
    if (cap < nsrc) {
        int grown = cap + cap;
        if (grown < nsrc) {
            grown = nsrc;
        }
        FUN_005973d0((u32)&g_AG_00C9D034, this, grown, 0xe0);
    }
    const AgElemD8* s = (const AgElemD8*)src->m_data;
    AgElemD8* d = (AgElemD8*)m_data;
    if (n > 0) {
        ptrdiff_t delta = (const u8*)s - (const u8*)d;
        int i = n;
        do {
            d->Assign(*(const AgElemD8*)((const u8*)d + delta));
            d = (AgElemD8*)((u8*)d + 0xe0);
        } while (--i);
    }
    int rest = nsrc - n;
    if (rest > 0) {
        u32* dst = (u32*)((u8*)m_data + n * 0xe0);
        const u32* sr = (const u32*)((const u8*)src->m_data + n * 0xe0);
        if (dst) {
            ptrdiff_t off = sr - dst;
            int c = 0x38;
            do {
                *dst++ = dst[off];
            } while (--c);
        }
    }
    m_count = nsrc;
}

// ---------------------------------------------------------------------------
// Fourth pass: 0x60-stride record iteration helpers.
// ---------------------------------------------------------------------------

struct AgRec60 {
    u8 m_pad[0x60];
    void Visit(void* arg);
};
DECOMP_SIZE_ASSERT(AgRec60, 0x60);

struct AgRec60V;
struct AgVisitor60 {
    void Visit(AgRec60V* rec);
};

struct AgPtrSlot60 {
    AgRec60* m_ptr;     // +0x00
    u8 m_pad[0x5c];     // +0x04..+0x5f
};
DECOMP_SIZE_ASSERT(AgPtrSlot60, 0x60);

struct AgArgVisitor {
    void Visit(AgRec60* rec);
};

struct AgList60 {
    u8 m_pad00[0x10];   // +0x00..+0x0f
    AgPtrSlot60* m_data; // +0x10
    int m_count;        // +0x14
    void ForEach50(void* arg);
    void ForEach80();
};
DECOMP_OFFSET_ASSERT(AgList60, m_count, 0x14);

// 99.6% (register/schedule, invariant): first differing instruction is the
// loop load, target `mov ecx, [eax+esi]` (base=ptr, index=off) vs base
// `mov ecx, [esi+eax]`. Both operand orders in source emit SIB 0x30; C2 always
// places the offset in the base slot here (same residue as 0x00b3a3e0).
// FUNCTION: SpinTires.exe 0x00800050 ?ForEach50@AgList60@exe_ag@@QAEXPAX@Z size=48
// RELOC: 0x1d REL32 ?Visit@AgArgVisitor@exe_ag@@QAEXPAUAgRec60@2@@Z
void AgList60::ForEach50(void* arg) {
    int n = m_count;
    if (n > 0) {
        int off = 0;
        do {
            AgPtrSlot60* slot = (AgPtrSlot60*)((u8*)m_data + off);
            AgRec60* rec = slot->m_ptr;
            ((AgArgVisitor*)arg)->Visit(rec);
            off += 0x60;
        } while (--n);
    }
}

struct AgRec60V {
    u32 m_pad00[2];      // +0x00..+0x07
    AgVisitor60* m_vis;  // +0x08
};
DECOMP_OFFSET_ASSERT(AgRec60V, m_vis, 0x08);

// FUNCTION: SpinTires.exe 0x00800080 ?ForEach80@AgList60@exe_ag@@QAEXXZ size=43
// RELOC: 0x1b REL32 ?Visit@AgVisitor60@exe_ag@@QAEXPAUAgRec60V@2@@Z
void AgList60::ForEach80() {
    int n = m_count;
    if (n > 0) {
        int off = 0;
        do {
            AgRec60V* rec = (AgRec60V*)((u8*)m_data + off);
            rec->m_vis->Visit(rec);
            off += 0x60;
        } while (--n);
    }
}

struct AgElemE0 {
    u8 m_pad[0xe0];
    void Assign(const AgElemE0* src);
};
DECOMP_SIZE_ASSERT(AgElemE0, 0xe0);

// FUNCTION: SpinTires.exe 0x00806c50 _FUN_00806c50 size=47
// RELOC: 0x1c REL32 ?Assign@AgElemE0@exe_ag@@QAEXPBU12@@Z
extern "C" void __cdecl FUN_00806c50(AgElemE0* p, const AgElemE0* src, int count, int unused) {
    (void)unused;
    if (count > 0) {
        ptrdiff_t d = (u8*)src - (u8*)p;
        do {
            p->Assign((const AgElemE0*)((u8*)p + d));
            p = (AgElemE0*)((u8*)p + 0xe0);
        } while (--count);
    }
}

// ---------------------------------------------------------------------------
// Fourth pass: byte-buffer assignment with in-place capacity growth.
// ---------------------------------------------------------------------------

struct AgAssignBuf {
    u8* m_data;     // +0x00
    int m_count;    // +0x04
    u32 m_cap;      // +0x08
    AgAssignBuf* Assign(const AgAssignBuf* src);
};
DECOMP_OFFSET_ASSERT(AgAssignBuf, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x00806b90 ?Assign@AgAssignBuf@exe_ag@@QAEPAU12@PBU12@@Z size=119
// RELOC: 0x1d DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
// RELOC: 0x33 DIR32 _g_AG_00C9D034
// RELOC: 0x44 DIR32 _g_AG_00C9D034
AgAssignBuf* AgAssignBuf::Assign(const AgAssignBuf* src) {
    int cap = m_cap & 0x3fffffff;
    if (cap < src->m_count) {
        if (!(m_cap & 0x80000000u)) {
            ((AgAlloc*)&g_AG_00C9D034)->Free(m_data, cap);
        }
        u32 newcap = src->m_count;
        m_data = (u8*)((AgAlloc*)&g_AG_00C9D034)->Realloc(&newcap);
        m_cap = newcap;
    }
    int n = src->m_count;
    u8* s = src->m_data;
    u8* dst = m_data;
    m_count = n;
    if (n > 0) {
        ptrdiff_t delta = s - dst;
        int i = n;
        do {
            *dst++ = dst[delta];
        } while (--i);
    }
    return this;
}

struct AgAssignBuf2 {
    u8* m_data;     // +0x00
    int m_count;    // +0x04
    u32 m_cap;      // +0x08
    AgAssignBuf2* Assign(AgAlloc* alloc, const AgAssignBuf2* src, int unused);
};
DECOMP_OFFSET_ASSERT(AgAssignBuf2, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x00806760 ?Assign@AgAssignBuf2@exe_ag@@QAEPAU12@PAUAgAlloc@2@PBU12@H@Z size=114
AgAssignBuf2* AgAssignBuf2::Assign(AgAlloc* alloc, const AgAssignBuf2* src, int unused) {
    (void)unused;
    int cap = m_cap & 0x3fffffff;
    if (cap < src->m_count) {
        if (!(m_cap & 0x80000000u)) {
            alloc->Free(m_data, cap);
        }
        u32 newcap = src->m_count;
        m_data = (u8*)alloc->Realloc(&newcap);
        m_cap = newcap;
    }
    int n = src->m_count;
    u8* s = src->m_data;
    u8* dst = m_data;
    m_count = n;
    if (n > 0) {
        ptrdiff_t delta = s - dst;
        int i = n;
        do {
            *dst++ = dst[delta];
        } while (--i);
    }
    return this;
}




}  // namespace exe_ag

// ---------------------------------------------------------------------------
// Fourth pass: x87 vector normalization.
// ---------------------------------------------------------------------------

namespace exe_ag {

struct AgVec4 {
    float m_x;  // +0x00
    float m_y;  // +0x04
    float m_z;  // +0x08
    float m_w;  // +0x0c
    void Normalize();
};
DECOMP_SIZE_ASSERT(AgVec4, 0x10);

// FUNCTION: SpinTires.exe 0x008171a0 ?Normalize@AgVec4@exe_ag@@QAEXXZ size=116
// RELOC: 0x14 DIR32 _g_AG_D_c56d58
// RELOC: 0x39 REL32 __CIsqrt
void AgVec4::Normalize() {
    float s = (float)(m_x * m_x + g_AG_D_c56d58);
    s = (float)(m_y * m_y + s);
    s = (float)(m_z * m_z + s);
    float inv = 1.0f / sqrtf(s);
    m_x *= inv;
    m_y *= inv;
    m_z *= inv;
    m_w *= inv;
}

}  // namespace exe_ag

// ---------------------------------------------------------------------------
// Third-pass residue notes (newly annotated near-matches; LTCG register /
// schedule residue, first differing instruction recorded).
//   0x00808f80 (101B) / 0x00808ff0 (105B), AgArrayClear::Clear (61.4 / 65.7%):
//     `mov eax,[ebp]` vs `push edi`; target uses ebp=this and ebx=0 across the
//     call, single-TU spills this to the stack.
//   0x0081c840 (75B) / 0x0081c8a0 (78B), AgFlagScan::Find (63.5 / 65.0%):
//     `mov dx,[esp+0x8]` vs `mov eax,[esp+0x8]`; per-iteration stack spill of
//     the u16 loop counter is LTCG schedule residue.
//   0x00816ac0 / 0x00816b30 / 0x00816ba0 (108B each, 91.1%):
//     `mov eax,[ecx+0x6c]` vs `mov edx,[ecx+0x6c]`; register coloring and a
//     folded third-block `add eax,D` (target keeps the explicit add).
//   0x008000b0 (46B, 86.7%): `mov eax,[ecx+0x10]` vs `mov esi,eax` (schedule).
//   0x00801420 (101B, 93.9%): only `pop edi` floating above the final three
//     stores (callee-saved register liveness / schedule).
//   0x008006a0 (92B, 83.1%): `mov eax,[ecx+0x14]` vs `mov ebp,[ecx+0x14]`;
//     target saves five callee-saved registers and computes the destination
//     with `lea` (LTCG register allocation).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Fourth-pass residue notes (newly annotated impressions; exact MATCH: 0x00806c50).
// All gaps below are register-coloring / x87-scheduling residue (class 4/5);
// the control flow, callees, offsets and sizes agree.
//   0x00800050 (48B, 99.6%): `mov ecx,[eax+esi]` vs `mov ecx,[esi+eax]` (SIB
//     base/index selection in the 0x60-stride pointer load).
//   0x00800080 (43B, 94.3%): `mov eax,[esi+eax]; mov ecx,[eax+0x8]` vs
//     `mov ecx,[eax+esi+0x8]; add eax,esi` (load folding).
//   0x00807860 (31B, 91.2%): `xor eax,eax; push eax` vs `push 0x0`.
//   0x00806b90 (119B, 96.6%) / 0x00806760 (114B, 96.9%): tail copy loop uses
//     `mov edi,ecx; mov cl,[edx+eax]; sub edi,0x1` in the target vs
//     `mov edi,edx; mov dl,[edi+eax]; sub ecx,0x1` in single-TU MSVC9.
//   0x008067e0 (433B, 89.6%): `mov eax,ecx; mov ecx,[esp+0x4]` (this in EAX,
//     src in ECX) vs `mov eax,[esp+0x4]` (this in ECX); all 49 field copies agree.
//   0x008171a0 (116B, 84.0%) / 0x008048d0, 0x00804930 (90B each, 82.4%):
//     x87 operand hoisting order `flds [esi]; flds [esi+0x4]` vs
//     `flds [esi+0x4]; flds [esi]` (invariant across /fp:precise source spellings).
//   0x00806d50 / 0x00806e20 (204B each, functions.tsv truncates at 201B;
//     36.3% / 39.5%): `sub esp,0x8` + spilled this/count vs `push ecx` and
//     EBP-held this; loop registers differ (LTCG frame/register residue).
//   0x008020d0 / 0x008021f0 / 0x008022d0 (60/31/38B):
//     virtual-dispatch wrappers with x87 float argument; register/schedule
//     residue only (target keeps `this` in EAX and `sub` in ECX).
// ---------------------------------------------------------------------------
// Wave 29 exact-twin harvest (0x0080..0x0081): all 27 owned candidates already
// 100% MATCH. Skipped 5 unassigned VAs in this range:
//   0x00803ae0 (271B standalone FUN_00803ae0; template 0x00921ff0, 5B prefix):
//     only the 5B aligned prologue agrees; wall = inline/call-set (not an exact
//     twin). First differing instruction at +5: `sub esp,0x20` vs `sub esp,0x18`.
//   0x00806730 (7B; template 0x00801550): mid-function split fragment of
//     FUN_00806720 (49B). First differing instruction at +7: `push 0x1` vs
//     `push 0x4` (control-flow / fragment, not standalone).
//   0x008081b0 (21B; template 0x009263e0): mid-function tail + int3 run of
//     FUN_00808190 (36B) plus next function 0x008081c0; both already MATCH.
//     First differing instruction at +16 vs the enclosing function: `int3`.
//   0x00809c50 (17B; template 0x009c5f30): int3 padding run / split fragment
//     (FUN_00809c10 ends at 0x00809c51, 0x00809c60 is annotated 1B MATCH).
//   0x008129b0 (6B; template 0x00b64110): mid-function split fragment of
//     FUN_008117f0 (7647B). First differing instruction at +6: `jp 0x8129be`
//     vs `jp 0xb64132` (control-flow / fragment, different successor block).
// ---------------------------------------------------------------------------

// Big-body twins (>128 B): nested vector clear through allocator 0x00c9d034.
struct AGAllocVtbl {
    u8 m_pad[0x10];                                   // +0x00..+0x0F
    void (__thiscall *m_free)(void*, void*, unsigned); // +0x10
};
struct AGAlloc {
    AGAllocVtbl* m_vtbl;                              // +0x00
};
DECOMP_OFFSET_ASSERT(AGAllocVtbl, m_free, 0x10);
extern "C" AGAlloc g_AK_Alloc_00c9d034;               // 0x00c9d034
struct AGTag3a {};
struct AGTag3b {};
struct AGTag3c {};
struct AGSub {
    void* m_data;       // +0x00
    s32 m_count;        // +0x04
    u32 m_cap;          // +0x08
};
DECOMP_OFFSET_ASSERT(AGSub, m_cap, 0x08);

template <unsigned InnerScale, bool RevInner, typename Tag>
struct AGVecVec {
    AGSub* m_base;      // +0x00
    s32 m_count;        // +0x04
    u32 m_cap;          // +0x08
    void Clear();
};
typedef AGVecVec<4, true, AGTag3a> AGVecVecClear;
DECOMP_OFFSET_ASSERT(AGVecVecClear, m_cap, 0x08);

template <unsigned InnerScale, bool RevInner, typename Tag>
void AGVecVec<InnerScale, RevInner, Tag>::Clear() {
    AGSub* base = m_base;
    s32 n = m_count - 1;
    s32 zero = 0;
    for (s32 i = n; i >= zero; --i) {
        AGSub* s = &base[i];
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

// FUNCTION: SpinTires.exe 0x00809210 ?Clear@?$AGVecVec@$03$00UAGTag3a@@@@QAEXXZ
// RELOC: 0x37 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x40 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x66 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x7c DIR32 _g_AK_Alloc_00c9d034
template struct AGVecVec<4, true, AGTag3a>;
// FUNCTION: SpinTires.exe 0x00809330 ?Clear@?$AGVecVec@$03$00UAGTag3b@@@@QAEXXZ
// RELOC: 0x37 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x40 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x66 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x7c DIR32 _g_AK_Alloc_00c9d034
template struct AGVecVec<4, true, AGTag3b>;
// FUNCTION: SpinTires.exe 0x00809450 ?Clear@?$AGVecVec@$03$00UAGTag3c@@@@QAEXXZ
// RELOC: 0x37 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x40 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x66 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x7c DIR32 _g_AK_Alloc_00c9d034
template struct AGVecVec<4, true, AGTag3c>;

// TLS-indexed 16-bit word write (34 B).
extern "C" u32 g_AG_TlsIndex;   // SpinTires.exe 0x00cba834
extern "C" void* (__stdcall* _imp__TlsGetValue)(u32 index);
struct AGTlsVtbl4 { void* m_pad0; u8* (__stdcall *slot1)(u32 p); };
struct AGTlsHolder4 { AGTlsVtbl4* m_vt; };
struct AGTlsBlock4 { u8 m_pad00[0x2c]; AGTlsHolder4* m_holder; };
DECOMP_OFFSET_ASSERT(AGTlsBlock4, m_holder, 0x2c);
inline void AGSetTls28(u32 p) {
    AGTlsBlock4* b = (AGTlsBlock4*)_imp__TlsGetValue(g_AG_TlsIndex);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}
// FUNCTION: SpinTires.exe 0x00823740 _FUN_00823740 size=34
// RELOC: 0x1 DIR32 _g_AG_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue
extern "C" void __cdecl FUN_00823740(u32 p) { AGSetTls28(p); }
