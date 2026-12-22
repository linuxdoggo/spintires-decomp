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

}  // namespace exe_ag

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
