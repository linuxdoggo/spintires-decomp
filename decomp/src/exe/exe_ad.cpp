#include "exe/exe_ad.h"

#include <math.h>

extern "C" float g_AD_f_00BF5570;  // SpinTires.exe 0x00bf5570
extern "C" float g_AD_f_00C05390;  // SpinTires.exe 0x00c05390
extern "C" float g_AD_f_00BED160;  // SpinTires.exe 0x00bed160
extern "C" float g_AD_f_00C152A0[]; // SpinTires.exe 0x00c152a0 (float table)
extern "C" double g_AD_d_00BF4BF0; // SpinTires.exe 0x00bf4bf0
extern "C" float g_AD_f_00C56DC8;  // SpinTires.exe 0x00c56dc8
extern "C" float g_AD_f_00BF0C8C;  // SpinTires.exe 0x00bf0c8c
extern "C" u32 g_AD_00C030E4;      // SpinTires.exe 0x00c030e4
extern "C" u32 g_AD_00C03274;      // SpinTires.exe 0x00c03274
extern "C" u32 g_AD_00C032DC;      // SpinTires.exe 0x00c032dc
extern "C" u32 g_AD_00C02BD4;      // SpinTires.exe 0x00c02bd4
extern "C" s32 g_AD_00BED100[];    // SpinTires.exe 0x00bed100 (12-int block)

namespace exe_ad {

// ---------------------------------------------------------------------------
// Flag getters: (dword at +0x08) & 0x3fffffff.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007ab6d0 ?get@FlagsA@exe_ad@@QBEHXZ size=9
s32 FlagsA::get() const {
    return m_08 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007b7e70 ?get@FlagsB@exe_ad@@QBEHXZ size=9
s32 FlagsB::get() const {
    return m_08 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007b7f70 ?get@FlagsC@exe_ad@@QBEHXZ size=9
s32 FlagsC::get() const {
    return m_08 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007bb3e0 ?get@FlagsD@exe_ad@@QBEHXZ size=9
s32 FlagsD::get() const {
    return m_08 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007bb470 ?get@FlagsE@exe_ad@@QBEHXZ size=9
s32 FlagsE::get() const {
    return m_08 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007bc960 ?get@FlagsF@exe_ad@@QBEHXZ size=9
s32 FlagsF::get() const {
    return m_08 & 0x3fffffff;
}

// ---------------------------------------------------------------------------
// Clear family.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007abbf0 ?clear@Clear4A@exe_ad@@QAEXXZ size=8
void Clear4A::clear() {
    m_04 = 0;
}

// FUNCTION: SpinTires.exe 0x007b80b0 ?clear@Clear4B@exe_ad@@QAEXXZ size=8
void Clear4B::clear() {
    m_04 = 0;
}

// FUNCTION: SpinTires.exe 0x007b8110 ?clear@Clear4C@exe_ad@@QAEXXZ size=8
void Clear4C::clear() {
    m_04 = 0;
}

// FUNCTION: SpinTires.exe 0x007bb480 ?clear@Clear4D@exe_ad@@QAEXXZ size=8
void Clear4D::clear() {
    m_04 = 0;
}

// FUNCTION: SpinTires.exe 0x007bb630 ?clear@Clear4E@exe_ad@@QAEXXZ size=8
void Clear4E::clear() {
    m_04 = 0;
}

// FUNCTION: SpinTires.exe 0x007bca40 ?clear@Clear4F@exe_ad@@QAEXXZ size=8
void Clear4F::clear() {
    m_04 = 0;
}

// ---------------------------------------------------------------------------
// Empty range initializers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007b7da0 ?init@RangeA@exe_ad@@QAEPAU12@XZ size=23
RangeA* RangeA::init() {
    RangeA* p = this;
    p->m_00 = 0;
    p->m_04 = 0;
    p->m_08 = (s32)0x80000000;
    return p;
}

// FUNCTION: SpinTires.exe 0x007b7e10 ?init@RangeB@exe_ad@@QAEPAU12@XZ size=23
RangeB* RangeB::init() {
    RangeB* p = this;
    p->m_00 = 0;
    p->m_04 = 0;
    p->m_08 = (s32)0x80000000;
    return p;
}

// FUNCTION: SpinTires.exe 0x007b8050 ?init@RangeC@exe_ad@@QAEPAU12@XZ size=23
RangeC* RangeC::init() {
    RangeC* p = this;
    p->m_00 = 0;
    p->m_04 = 0;
    p->m_08 = (s32)0x80000000;
    return p;
}

// FUNCTION: SpinTires.exe 0x007b8070 ?init@RangeD@exe_ad@@QAEPAU12@XZ size=23
RangeD* RangeD::init() {
    RangeD* p = this;
    p->m_00 = 0;
    p->m_04 = 0;
    p->m_08 = (s32)0x80000000;
    return p;
}

// FUNCTION: SpinTires.exe 0x007b8090 ?init@RangeE@exe_ad@@QAEPAU12@XZ size=23
RangeE* RangeE::init() {
    RangeE* p = this;
    p->m_00 = 0;
    p->m_04 = 0;
    p->m_08 = (s32)0x80000000;
    return p;
}

// FUNCTION: SpinTires.exe 0x007bb370 ?init@RangeF@exe_ad@@QAEPAU12@XZ size=23
RangeF* RangeF::init() {
    RangeF* p = this;
    p->m_00 = 0;
    p->m_04 = 0;
    p->m_08 = (s32)0x80000000;
    return p;
}

// FUNCTION: SpinTires.exe 0x007bb500 ?init@RangeG@exe_ad@@QAEPAU12@XZ size=23
RangeG* RangeG::init() {
    RangeG* p = this;
    p->m_00 = 0;
    p->m_04 = 0;
    p->m_08 = (s32)0x80000000;
    return p;
}

// ---------------------------------------------------------------------------
// Int setters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007ab5d0 ?set@SetIntA@exe_ad@@QAEXH@Z size=9
void SetIntA::set(s32 value) {
    m_00 = value;
}

// FUNCTION: SpinTires.exe 0x007b3600 ?set@SetIntB@exe_ad@@QAEXH@Z size=9
void SetIntB::set(s32 value) {
    m_00 = value;
}

// FUNCTION: SpinTires.exe 0x007b4450 ?set@SetIntC@exe_ad@@QAEXH@Z size=9
void SetIntC::set(s32 value) {
    m_00 = value;
}

// ---------------------------------------------------------------------------
// Byte setters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007ab600 ?set@SetByteA@exe_ad@@QAEXC@Z size=9
void SetByteA::set(s8 value) {
    m_00 = value;
}

// FUNCTION: SpinTires.exe 0x007ab620 ?set@SetByteB@exe_ad@@QAEXC@Z size=9
void SetByteB::set(s8 value) {
    m_00 = value;
}

// FUNCTION: SpinTires.exe 0x007bbd90 ?set@SetByteC@exe_ad@@QAEXC@Z size=9
void SetByteC::set(s8 value) {
    m_00 = value;
}

// ---------------------------------------------------------------------------
// Byte setters returning the object.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007a0b50 ?set@ThisByteA@exe_ad@@QAEPAU12@E@Z size=11
ThisByteA* ThisByteA::set(u8 value) {
    m_00 = value;
    return this;
}

// FUNCTION: SpinTires.exe 0x007ab630 ?set@ThisByteB@exe_ad@@QAEPAU12@E@Z size=11
ThisByteB* ThisByteB::set(u8 value) {
    m_00 = value;
    return this;
}

// FUNCTION: SpinTires.exe 0x007b36a0 ?set@ThisByteC@exe_ad@@QAEPAU12@E@Z size=11
ThisByteC* ThisByteC::set(u8 value) {
    m_00 = value;
    return this;
}

// FUNCTION: SpinTires.exe 0x007b4100 ?set@ThisByteD@exe_ad@@QAEPAU12@E@Z size=11
ThisByteD* ThisByteD::set(u8 value) {
    m_00 = value;
    return this;
}

// ---------------------------------------------------------------------------
// Byte comparisons.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007a0b70 ?eq@EqByteA@exe_ad@@QBEPA_NPA_NE@Z size=18
bool* EqByteA::eq(bool* out, u8 value) const {
    *out = (m_00 == value);
    return out;
}

// FUNCTION: SpinTires.exe 0x007a0b90 ?ne@NeByteA@exe_ad@@QBEPA_NPA_NE@Z size=18
bool* NeByteA::ne(bool* out, u8 value) const {
    *out = (m_00 != value);
    return out;
}

// FUNCTION: SpinTires.exe 0x007b1010 ?ne@NeByteB@exe_ad@@QBEPA_NPA_NE@Z size=18
bool* NeByteB::ne(bool* out, u8 value) const {
    *out = (m_00 != value);
    return out;
}

// ---------------------------------------------------------------------------
// Three-dword tagged setters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007ab6a0 ?set@TripleA@exe_ad@@QAEPAU12@HHH@Z size=31
TripleA* TripleA::set(s32 a, s32 b, s32 c) {
    TripleA* p = this;
    p->m_00 = a;
    p->m_04 = b;
    p->m_08 = c | (s32)0x80000000;
    return p;
}

// FUNCTION: SpinTires.exe 0x007abbd0 ?set@TripleB@exe_ad@@QAEPAU12@HHH@Z size=31
TripleB* TripleB::set(s32 a, s32 b, s32 c) {
    TripleB* p = this;
    p->m_00 = a;
    p->m_04 = b;
    p->m_08 = c | (s32)0x80000000;
    return p;
}

// FUNCTION: SpinTires.exe 0x007bb3f0 ?set@TripleC@exe_ad@@QAEPAU12@HHH@Z size=31
TripleC* TripleC::set(s32 a, s32 b, s32 c) {
    TripleC* p = this;
    p->m_00 = a;
    p->m_04 = b;
    p->m_08 = c | (s32)0x80000000;
    return p;
}

// FUNCTION: SpinTires.exe 0x007bb580 ?set@TripleD@exe_ad@@QAEPAU12@HHH@Z size=31
TripleD* TripleD::set(s32 a, s32 b, s32 c) {
    TripleD* p = this;
    p->m_00 = a;
    p->m_04 = b;
    p->m_08 = c | (s32)0x80000000;
    return p;
}

// FUNCTION: SpinTires.exe 0x007bc930 ?set@TripleE@exe_ad@@QAEPAU12@HHH@Z size=31
TripleE* TripleE::set(s32 a, s32 b, s32 c) {
    TripleE* p = this;
    p->m_00 = a;
    p->m_04 = b;
    p->m_08 = c | (s32)0x80000000;
    return p;
}

// FUNCTION: SpinTires.exe 0x007bca20 ?set@TripleF@exe_ad@@QAEPAU12@HHH@Z size=31
TripleF* TripleF::set(s32 a, s32 b, s32 c) {
    TripleF* p = this;
    p->m_00 = a;
    p->m_04 = b;
    p->m_08 = c | (s32)0x80000000;
    return p;
}


// Key-node compare.
// FUNCTION: SpinTires.exe 0x007a5f60 ?lessKeyA@exe_ad@@YGXPA_NPBUKeyHolderA@1@1@Z size=32
void __stdcall lessKeyA(bool* out, const KeyHolderA* a, const KeyHolderA* b) { *out = a->m_node->m_key < b->m_node->m_key; }
// FUNCTION: SpinTires.exe 0x007a6a40 ?lessKeyB@exe_ad@@YGXPA_NPBUKeyHolderB@1@1@Z size=30
void __stdcall lessKeyB(bool* out, const KeyHolderB* a, const KeyHolderB* b) { *out = a->m_node->m_key < b->m_node->m_key; }

// Tree walkers.
// FUNCTION: SpinTires.exe 0x007a7a10 ?treeLast@exe_ad@@YAPAUTreeNode@1@PAUTree@1@@Z size=33
TreeNode* treeLast(Tree* t) {
    TreeNode* n = t->m_root;
    if (!n) return n;
    TreeNode* p = n->m_next;
    while (p->m_key >= 0x1a) { n = p; p = p->m_next; }
    return n;
}

// Element fills.
// FUNCTION: SpinTires.exe 0x007ab6e0 ?fillInt32A@exe_ad@@YAXPAHHPBH@Z size=33
void fillInt32A(s32* dst, s32 count, const s32* value) {
    for (s32 i = 0; i < count; i++) dst[i] = *value;
}
// FUNCTION: SpinTires.exe 0x007bc970 ?fillInt32B@exe_ad@@YAXPAHHPBH@Z size=33
void fillInt32B(s32* dst, s32 count, const s32* value) {
    for (s32 i = 0; i < count; i++) dst[i] = *value;
}
// FUNCTION: SpinTires.exe 0x007bbda0 ?fillStos@exe_ad@@YAXPAHHH@Z size=25
void fillStos(s32* dst, s32 value, s32 count) {
    for (s32 i = count - 1; i >= 0; i--) *dst++ = value;
}

// Pair vector push.
// FUNCTION: SpinTires.exe 0x007b84c0 ?push@VecPair@exe_ad@@QAEXPBUPair@2@@Z size=34
void VecPair::push(const Pair* v) {
    Pair* p = m_base + m_count;
    if (p) *p = *v;
    m_count++;
}

// Round up to the next size class.
// FUNCTION: SpinTires.exe 0x007bb980 ?roundUpSize@exe_ad@@YAHH@Z size=202
s32 roundUpSize(s32 n) {
    if (n <= 0x10) return 0x10;
    if (n <= 0x20) return 0x20;
    if (n <= 0x30) return 0x30;
    if (n <= 0x40) return 0x40;
    if (n <= 0x60) return 0x60;
    if (n <= 0x80) return 0x80;
    if (n <= 0xa0) return 0xa0;
    if (n <= 0xc0) return 0xc0;
    if (n <= 0x100) return 0x100;
    if (n <= 0x140) return 0x140;
    if (n <= 0x200) return 0x200;
    if (n <= 0x280) return 0x280;
    if (n <= 0x400) return 0x400;
    if (n <= 0x800) return 0x800;
    if (n <= 0x1000) return 0x1000;
    if (n <= 0x2000) return 0x2000;
    return n;
}

// Word setter.
// FUNCTION: SpinTires.exe 0x007bbd80 ?set@WordA@exe_ad@@QAEXG@Z size=11
void WordA::set(u16 value) { m_00 = value; }

// Remove element i by moving the last element into its slot.
// FUNCTION: SpinTires.exe 0x007a6a60 ?removeAt@PtrArr@exe_ad@@QAEXH@Z size=25
void PtrArr::removeAt(s32 index) {
    --m_count;
    if (m_count == index) return;
    m_items[index] = m_items[m_count];
}

// Two-dword compare against +0x0c.
// FUNCTION: SpinTires.exe 0x007b7d60 ?ne@Cmp0cA@exe_ad@@QBEPA_NPA_N@Z size=17
bool* Cmp0cA::ne(bool* out) const { *out = (m_0c != m_00); return out; }
// FUNCTION: SpinTires.exe 0x007b7d80 ?ne@Cmp0cB@exe_ad@@QBEPA_NPA_N@Z size=17
bool* Cmp0cB::ne(bool* out) const { *out = (m_0c != m_00); return out; }


// 48-byte element accessors at +0x1c.
// FUNCTION: SpinTires.exe 0x007bb4c0 ?getAt@Count48A@exe_ad@@QAEPAUT48@2@H@Z size=16
T48* Count48A::getAt(s32 base) { return (T48*)base + m_count; }
// FUNCTION: SpinTires.exe 0x007bb4d0 ?getAt@Count48B@exe_ad@@QAEPAUT48@2@H@Z size=24
T48* Count48B::getAt(s32 base) { return (T48*)(base + ((m_count + 3) & ~3)) + m_count; }

// FUNCTION: SpinTires.exe 0x007bb4f0 ?set@FloatField1c@exe_ad@@QAEXM@Z size=10
void FloatField1c::set(float value) { m_1c = value; }

// FUNCTION: SpinTires.exe 0x007abc00 ?getAt@SlotArr16@exe_ad@@QAEPAUT16@2@H@Z size=13
T16* SlotArr16::getAt(s32 index) { return &m_items[index + 1]; }

// Small tagged setters.
// FUNCTION: SpinTires.exe 0x007b4170 ?set@Setter2A@exe_ad@@QAEPAU12@HH@Z size=22
Setter2A* Setter2A::set(s32 a, s32 b) { m_00 = 0; m_04 = a; m_08 = b; return this; }
// FUNCTION: SpinTires.exe 0x007b4190 ?set@Setter1A@exe_ad@@QAEPAU12@H@Z size=15
Setter1A* Setter1A::set(s32 value) { m_00 = 1; m_04 = value; return this; }
// FUNCTION: SpinTires.exe 0x007b41b0 ?attach@AttachA@exe_ad@@QAEXPAH@Z size=21
void AttachA::attach(s32* p) { m_00 = p; m_04 = *p; m_08 = 0; }
// FUNCTION: SpinTires.exe 0x007b41f0 ?store@BumpStore@exe_ad@@QAEXHHH@Z size=34
void BumpStore::store(s32 a, s32 b, s32 c) {
    s32* p = (s32*)((char*)this + m_base + m_used);
    p[0] = a;
    p[1] = b;
    p[2] = c;
    m_used += 16;
}

// Float outputs.
// FUNCTION: SpinTires.exe 0x007be610 _FUN_007be610 size=13
// RELOC: 0x2 DIR32 _g_AD_f_00BED160
extern "C" void FUN_007be610(float* out) { *out = g_AD_f_00BED160; }
// FUNCTION: SpinTires.exe 0x007bc9d0 ?get@FloatTable@exe_ad@@QBEMXZ size=12
// RELOC: 0x7 DIR32 _g_AD_f_00C152A0
float FloatTable::get() const { return g_AD_f_00C152A0[m_index]; }

// Tagged floats.
// FUNCTION: SpinTires.exe 0x007ab8c0 ?set@TaggedFloatA@exe_ad@@QAEXH@Z size=25
// RELOC: 0x8 DIR32 _g_AD_d_00BF4BF0
void TaggedFloatA::set(s32 p) {
    m_value.m_f += g_AD_d_00BF4BF0;
    m_08 = p - (s32)this;
    m_value.m_tag = 2;
}
// FUNCTION: SpinTires.exe 0x007b6000 ?set@TaggedFloatB@exe_ad@@QAEXH@Z size=23
// RELOC: 0x8 DIR32 _g_AD_d_00BF4BF0
void TaggedFloatB::set(s32 p) {
    m_value.m_f += g_AD_d_00BF4BF0;
    m_08 = p;
    m_value.m_tag = 2;
}

// SSO buffer initializers.
// FUNCTION: SpinTires.exe 0x007abf70 ?init@SSO100@exe_ad@@QAEPAU12@I@Z size=24
SSO100* SSO100::init(u32 size) { SSO100* p = this; p->m_data = p->m_buf; p->m_size = size; p->m_capFlags = 0x80000100; return p; }
// FUNCTION: SpinTires.exe 0x007bb800 ?init@SSO32@exe_ad@@QAEPAU12@I@Z size=24
SSO32* SSO32::init(u32 size) { SSO32* p = this; p->m_data = p->m_buf; p->m_size = size; p->m_capFlags = 0x80000020; return p; }
// FUNCTION: SpinTires.exe 0x007bcbb0 ?init@SSO16@exe_ad@@QAEPAU12@I@Z size=24
SSO16* SSO16::init(u32 size) { SSO16* p = this; p->m_data = p->m_buf; p->m_size = size; p->m_capFlags = 0x80000010; return p; }
// FUNCTION: SpinTires.exe 0x007bcc10 ?init@SSO8A@exe_ad@@QAEPAU12@I@Z size=24
SSO8A* SSO8A::init(u32 size) { SSO8A* p = this; p->m_data = p->m_buf; p->m_size = size; p->m_capFlags = 0x80000008; return p; }
// FUNCTION: SpinTires.exe 0x007bcc30 ?init@SSO8B@exe_ad@@QAEPAU12@XZ size=22
SSO8B* SSO8B::init() { SSO8B* p = this; p->m_data = p->m_buf; p->m_size = 0; p->m_capFlags = 0x80000008; return p; }

// Wide multi-field initializer.
// FUNCTION: SpinTires.exe 0x007abf90 ?init@MultiInit@exe_ad@@QAEPAU12@XZ size=57
MultiInit* MultiInit::init() {
    MultiInit* p = this;
    p->m_0c = 1;
    p->m_10 = 1;
    p->m_14 = 0;
    p->m_18 = 0;
    p->m_1c = 0;
    p->m_5c = 0;
    p->m_60 = 0;
    p->m_64 = (s32)0x80000000;
    p->m_68 = 0;
    p->m_6c = 0;
    p->m_70 = 0;
    p->m_74 = 0;
    p->m_78 = 0;
    p->m_7c = 0;
    return p;
}

// Sixteen ones followed by three copies of a global float.
// Residue: target `<nop>` vs base `push ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x007bce70 ?init@FloatPairInit@exe_ad@@QAEPAU12@XZ size=67
// RELOC: 0x35 DIR32 _g_AD_f_00C56DC8
FloatPairInit* FloatPairInit::init() {
    FloatPairInit* p = this;
    p->m_f00 = 1.0f;
    p->m_f04 = 1.0f;
    p->m_f08 = 1.0f;
    p->m_f0c = 1.0f;
    p->m_f10 = 1.0f;
    p->m_f14 = 1.0f;
    p->m_f18 = 1.0f;
    p->m_f1c = 1.0f;
    p->m_f20 = 1.0f;
    p->m_f24 = 1.0f;
    p->m_f28 = 1.0f;
    p->m_f2c = 1.0f;
    p->m_f30 = 1.0f;
    p->m_f34 = 1.0f;
    p->m_f38 = 1.0f;
    p->m_f3c = 1.0f;
    float v = g_AD_f_00C56DC8;
    p->m_f40 = v;
    p->m_f44 = v;
    p->m_f48 = v;
    return p;
}


// Bit-reader family.
s32 BitReader::take1(BitOut* o) {
    if (m_20 > 1) {
        m_10 += 1;
        --m_20;
        o->m_20 = 1;
        return 1;
    }
    return 0;
}
s32 BitReader::take80A(BitOut* o) {
    if (m_26 > 0x80) {
        m_26 -= 0x80;
        m_24 += 0x80;
        o->m_26 = 0x80;
        return 1;
    }
    return 0;
}
s32 BitReader::take80B(BitOut* o) {
    if (m_34 > 0x80) {
        m_34 -= 0x80;
        m_36 += 0x80;
        o->m_34 = 0x80;
        return 1;
    }
    if (m_20 == 0) return 0;
    m_00 = 0x0a;
    return 1;
}
s32 BitReader::take4A(BitOut* o) {
    if (m_26 > m_28) {
        ++m_24;
        m_26 -= m_28;
        m_2c += m_28 * 4;
        o->m_26 = m_28;
        o->m_44 = 0x200;
        return 1;
    }
    return 0;
}
s32 BitReader::take4B(BitOut* o) {
    if (m_26 > m_28) {
        ++m_24;
        m_26 -= m_28;
        m_2c += m_28 * 4;
        o->m_26 = m_28;
        o->m_44 = 0x200;
        return 1;
    }
    return 0;
}
s32 BitReader::take4C(BitOut* o) {
    if (m_26 > m_28) {
        ++m_24;
        m_26 -= m_28;
        m_2c += m_28 * 4;
        m_40 += 0x10;
        o->m_26 = m_28;
        o->m_44 = 0x200;
        return 1;
    }
    return 0;
}
s32 BitReader::take4D(BitOut* o) {
    if (m_26 > m_28) {
        ++m_24;
        m_26 -= m_28;
        m_2c += m_28 * 4;
        o->m_26 = m_28;
        return 1;
    }
    return 0;
}
s32 BitReader::take4E(BitOut* o) {
    if (m_26 > m_28) {
        ++m_24;
        m_26 -= m_28;
        m_2c += m_28 * 4;
        o->m_26 = m_28;
        return 1;
    }
    return 0;
}
s32 BitReader::take4F(BitOut* o) {
    if (m_26 > m_28) {
        ++m_24;
        m_26 -= m_28;
        m_2c += m_28 * 4;
        m_40 += 0x10;
        o->m_26 = m_28;
        return 1;
    }
    return 0;
}
s32 BitAdvance::advanceA(BitAdvance* o) {
    u32 n = m_20 + 0x4000;
    if (n < m_24) {
        m_20 = n;
        o->m_24 = n;
        return 1;
    }
    return 0;
}
s32 BitAdvance::advanceB(BitAdvance* o) {
    u32 n = m_20 + 0x4000;
    if (n < m_24) {
        m_20 = n;
        o->m_24 = n;
        return 1;
    }
    return 0;
}
s32 BitReader::nextA(BitOut* o) {
    BitNode* n = (BitNode*)m_20;
    if (n->m_00) {
        m_20 = n->m_00;
        return 1;
    }
    return 0;
}
s32 BitReader::nextB(BitOut* o) {
    BitNode* n = (BitNode*)m_20;
    if (n->m_00) {
        m_20 = n->m_00;
        return 1;
    }
    return 0;
}
s32 BitReader::treeNext(BitOut* o) {
    BitNode* n = (BitNode*)m_2c;
    if (n->m_1c == 0) {
        m_2c = n->m_00;
        return 1;
    }
    return 0;
}


// Vtable-storing initializers.
// Residue: target `<nop>` vs base `fst dword ptr [eax+0x20], st` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x007a2370 ?init@VtblInitA@exe_ad@@QAEPAU12@XZ size=72
// RELOC: 0xd DIR32 _g_AD_00C030E4
VtblInitA* VtblInitA::init() {
    VtblInitA* p = this;
    p->m_08 = 0;
    p->m_vtbl = (u32)&g_AD_00C030E4;
    p->m_06 = 1;
    p->m_10 = 3;
    p->m_40 = 6;
    p->m_f20 = 0.0f;
    p->m_f24 = 0.0f;
    p->m_f28 = 0.0f;
    p->m_f2c = 0.0f;
    p->m_f30 = 0.0f;
    p->m_f34 = 0.0f;
    p->m_f38 = 0.0f;
    p->m_f3c = 0.0f;
    p->m_f44 = 0.0f;
    return p;
}
// Residue: target `<nop>` vs base `fst dword ptr [eax+0x20], st` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x007a3a10 ?init@VtblInitB@exe_ad@@QAEPAU12@XZ size=101
// RELOC: 0xd DIR32 _g_AD_00C03274
VtblInitB* VtblInitB::init() {
    VtblInitB* p = this;
    p->m_08 = 0;
    p->m_vtbl = (u32)&g_AD_00C03274;
    p->m_06 = 1;
    p->m_10 = 3;
    p->m_40 = 0x14;
    p->m_f20 = 0.0f;
    p->m_f24 = 0.0f;
    p->m_f28 = 0.0f;
    p->m_f2c = 0.0f;
    p->m_f30 = 0.0f;
    p->m_f34 = 0.0f;
    p->m_f38 = 0.0f;
    p->m_f3c = 0.0f;
    p->m_f50 = 0.0f;
    p->m_f54 = 0.0f;
    p->m_f58 = 0.0f;
    p->m_f5c = 0.0f;
    p->m_f60 = 0.0f;
    p->m_f64 = 0.0f;
    p->m_f68 = 0.0f;
    p->m_f6c = 0.0f;
    p->m_f70 = 0.0f;
    p->m_f74 = 1.0f;
    return p;
}
// Residue: target `mov dword ptr [eax], _g_AD_00C032DC` vs base `mov ecx, 0x1` (register/schedule).
// FUNCTION: SpinTires.exe 0x007a4e10 ?init@VtblInitC@exe_ad@@QAEPAU12@XZ size=71
// RELOC: 0x2 DIR32 _g_AD_f_00BF0C8C
// RELOC: 0xd DIR32 _g_AD_00C032DC
VtblInitC* VtblInitC::init() {
    VtblInitC* p = this;
    p->m_f08 = g_AD_f_00BF0C8C;
    p->m_vtbl = (u32)&g_AD_00C032DC;
    p->m_06 = 1;
    p->m_0c = 0;
    p->m_20 = 0;
    p->m_24 = 0;
    p->m_28 = (s32)0x80000000;
    p->m_2c = 0;
    p->m_30 = 0;
    p->m_34 = (s32)0x80000000;
    p->m_f10 = 0.0f;
    p->m_f14 = 1.0f;
    p->m_f18 = 0.0f;
    p->m_f1c = 0.0f;
    return p;
}
// FUNCTION: SpinTires.exe 0x007a4ff0 ?init@VtblInitD@exe_ad@@QAEPAU12@XZ size=18
// RELOC: 0xd DIR32 _g_AD_00C02BD4
VtblInitD* VtblInitD::init() {
    VtblInitD* p = this;
    p->m_06 = 1;
    p->m_vtbl = (u32)&g_AD_00C02BD4;
    return p;
}

// Descriptor initializers.
// Residue: target `mov byte ptr [eax], 0xc` vs base `mov ecx, 0x30` (register/schedule).
// FUNCTION: SpinTires.exe 0x007b8000 ?init@DescA@exe_ad@@QAEPAU12@PBUDescSrc@2@H@Z size=78
DescA* DescA::init(const DescSrc* src, s32 v) {
    DescDst* p = &m_dst;
    p->m_04 = 0x30;
    p->m_06 = -1;
    p->m_10 = src->m_10;
    p->m_14 = src->m_14;
    p->m_18 = src->m_18;
    p->m_1c = src->m_1c;
    p->m_18 = v;
    p->m_20 = 1;
    return this;
}
// Residue: target `mov cl, [esp+0x8]` vs base `mov ecx, 0xffff` (register/schedule).
// FUNCTION: SpinTires.exe 0x007b83e0 ?init@DescB@exe_ad@@QAEPAU12@PBUDescSrc@2@H@Z size=67
DescB* DescB::init(const DescSrc* src, s32 v) {
    DescDst* p = &m_dst;
    p->m_06 = -1;
    p->m_04 = 0x30;
    p->m_10 = src->m_10;
    p->m_14 = src->m_14;
    p->m_18 = src->m_18;
    p->m_1c = src->m_1c;
    p->m_18 = v;
    p->m_00 = 1;
    p->m_01 = 0;
    p->m_02 = 1;
    return this;
}
// Residue: target `mov byte ptr [eax], 0x2` vs base `mov ecx, 0xffff` (register/schedule).
// FUNCTION: SpinTires.exe 0x007b8430 ?init@DescC@exe_ad@@QAEPAU12@PBUDescSrc@2@H@Z size=69
DescC* DescC::init(const DescSrc* src, s32 v) {
    DescDst* p = &m_dst;
    p->m_06 = -1;
    p->m_04 = 0x30;
    p->m_10 = src->m_10;
    p->m_14 = src->m_14;
    p->m_18 = src->m_18;
    p->m_1c = src->m_1c;
    p->m_18 = v;
    p->m_00 = 2;
    p->m_01 = 0;
    p->m_02 = 1;
    return this;
}
// Residue: target `mov byte ptr [eax], 0x4` vs base `mov ecx, 0xffff` (register/schedule).
// FUNCTION: SpinTires.exe 0x007b9e60 ?init@DescD@exe_ad@@QAEPAU12@PBUDescSrc@2@H@Z size=85
DescD* DescD::init(const DescSrc* src, s32 v) {
    DescDst* p = &m_dst;
    p->m_06 = -1;
    p->m_04 = 0x30;
    p->m_10 = src->m_10;
    p->m_14 = src->m_14;
    p->m_18 = src->m_18;
    p->m_1c = src->m_1c;
    p->m_18 = v;
    p->m_00 = 4;
    p->m_01 = 0;
    p->m_02 = 1;
    return this;
}
// Residue: target `mov byte ptr [eax], 0x7` vs base `mov ecx, 0xffff` (register/schedule).
// FUNCTION: SpinTires.exe 0x007b9ec0 ?init@DescE@exe_ad@@QAEPAU12@PBUDescSrc@2@H@Z size=78
DescE* DescE::init(const DescSrc* src, s32 v) {
    DescDst* p = &m_dst;
    p->m_06 = -1;
    p->m_04 = 0x30;
    p->m_10 = src->m_10;
    p->m_14 = src->m_14;
    p->m_18 = src->m_18;
    p->m_1c = src->m_1c;
    p->m_18 = v;
    p->m_00 = 7;
    p->m_01 = 0;
    p->m_02 = 1;
    return this;
}
// Residue: target `mov byte ptr [eax], 0x3` vs base `mov ecx, 0xffff` (register/schedule).
// FUNCTION: SpinTires.exe 0x007ba110 ?init@DescF@exe_ad@@QAEPAU12@PBUDescSrc@2@H@Z size=62
DescF* DescF::init(const DescSrc* src, s32 v) {
    DescDst* p = &m_dst;
    p->m_06 = -1;
    p->m_04 = 0x20;
    p->m_10 = src->m_10;
    p->m_14 = src->m_14;
    p->m_18 = src->m_18;
    p->m_1c = src->m_1c;
    p->m_18 = v;
    p->m_00 = 3;
    p->m_01 = 0;
    p->m_02 = 2;
    return this;
}


// 16-byte copy loop / 8-byte fill loop.
// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x007b59d0 ?copy16Loop@exe_ad@@YAXPAUV4@1@PBU21@H@Z size=52
void copy16Loop(V4* dst, const V4* src, s32 n) {
    if (n > 0) do { *dst = *src; dst++; } while (--n);
}
// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x007b8370 ?fill8Loop@exe_ad@@YAXPAHHPBH@Z size=41
void fill8Loop(s32* dst, s32 count, const s32* value) {
    if (count > 0) do {
        if (dst) { dst[0] = value[0]; dst[1] = value[1]; }
        dst += 2;
    } while (--count);
}

// Global 12-int block.
// FUNCTION: SpinTires.exe 0x007ab780 ?init@GlobalVec@exe_ad@@QAEXXZ size=103
void GlobalVec::init() {
    m_40 = g_AD_00BED100[0];
    m_44 = g_AD_00BED100[1];
    m_48 = g_AD_00BED100[2];
    m_4c = g_AD_00BED100[3];
    m_50 = g_AD_00BED100[4];
    m_54 = g_AD_00BED100[5];
    m_58 = g_AD_00BED100[6];
    m_5c = g_AD_00BED100[7];
    m_60 = g_AD_00BED100[8];
    m_64 = g_AD_00BED100[9];
    m_68 = g_AD_00BED100[10];
    m_6c = g_AD_00BED100[11];
}
// FUNCTION: SpinTires.exe 0x007ab7f0 ?reset@GlobalVec@exe_ad@@QAEXXZ size=163
void GlobalVec::reset() {
    m_01 = 0;
    m_f08 = 0.0f;
    m_00 = 1;
    m_f30 = 0.0f;
    m_f34 = 0.0f;
    m_f38 = 0.0f;
    m_f3c = 0.0f;
    m_f10 = 0.0f;
    m_f14 = 0.0f;
    m_f18 = 0.0f;
    m_f1c = 0.0f;
    m_f20 = 0.0f;
    m_f24 = 0.0f;
    m_f28 = 0.0f;
    m_f2c = 0.0f;
    m_f70 = 0.0f;
    m_f74 = 0.0f;
    m_f78 = 0.0f;
    m_f7c = 0.0f;
    m_40 = g_AD_00BED100[0];
    m_44 = g_AD_00BED100[1];
    m_48 = g_AD_00BED100[2];
    m_4c = g_AD_00BED100[3];
    m_50 = g_AD_00BED100[4];
    m_54 = g_AD_00BED100[5];
    m_58 = g_AD_00BED100[6];
    m_5c = g_AD_00BED100[7];
    m_60 = g_AD_00BED100[8];
    m_64 = g_AD_00BED100[9];
    m_68 = g_AD_00BED100[10];
    m_6c = g_AD_00BED100[11];
}


// Self-relative sub-object initializer.
// Residue: target `lea edx, [eax+0x10]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x007b9c10 ?init@RelObj@exe_ad@@QAEPAU12@H@Z size=29
RelObj* RelObj::init(s32 v) {
    RelObj* p = this;
    p->m_sub.m_00 = (s32)p - (s32)&p->m_sub.m_00 + 0x20;
    p->m_sub.m_04 = 0;
    p->m_sub.m_08 = v;
    return p;
}

} // namespace exe_ad

// ---------------------------------------------------------------------------
// __cdecl leaf helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007ab640 _FUN_007ab640 size=11
extern "C" int FUN_007ab640(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x007ab650 _FUN_007ab650 size=11
extern "C" int FUN_007ab650(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x007ab770 _FUN_007ab770 size=11
extern "C" int FUN_007ab770(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x007b1030 _FUN_007b1030 size=11
extern "C" int FUN_007b1030(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x007b3220 _FUN_007b3220 size=11
extern "C" int FUN_007b3220(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x007b4040 _FUN_007b4040 size=11
extern "C" int FUN_007b4040(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x007b7f60 _FUN_007b7f60 size=11
extern "C" int FUN_007b7f60(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x007bc900 _FUN_007bc900 size=11
extern "C" int FUN_007bc900(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x007a0c40 _FUN_007a0c40 size=15
extern "C" float FUN_007a0c40(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x007a1320 _FUN_007a1320 size=15
extern "C" float FUN_007a1320(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x007a2780 _FUN_007a2780 size=15
extern "C" float FUN_007a2780(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x007a3b50 _FUN_007a3b50 size=15
extern "C" float FUN_007a3b50(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x007ac450 _FUN_007ac450 size=15
extern "C" float FUN_007ac450(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x007b2010 _FUN_007b2010 size=15
extern "C" float FUN_007b2010(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x007bce10 _FUN_007bce10 size=15
extern "C" float FUN_007bce10(float x) {
    return fabsf(x);
}

namespace exe_ad {

// Word-tag initializers.
// FUNCTION: SpinTires.exe 0x007a12c0 ?init@TagA@exe_ad@@QAEPAU12@XZ size=23
TagA* TagA::init() { TagA* p = this; p->m_00 = 2; p->m_90 = 7; return p; }
// FUNCTION: SpinTires.exe 0x007a22b0 ?init@TagB@exe_ad@@QAEPAU12@XZ size=11
TagB* TagB::init() { TagB* p = this; p->m_00 = 0x15; return p; }
// FUNCTION: SpinTires.exe 0x007a22c0 ?init@TagC@exe_ad@@QAEPAU12@XZ size=23
TagC* TagC::init() { TagC* p = this; p->m_00 = 2; p->m_90 = 0x15; return p; }
// FUNCTION: SpinTires.exe 0x007a23d0 ?init@TagD@exe_ad@@QAEPAU12@XZ size=11
TagD* TagD::init() { TagD* p = this; p->m_00 = 6; return p; }
// FUNCTION: SpinTires.exe 0x007a23e0 ?init@TagE@exe_ad@@QAEPAU12@XZ size=20
TagE* TagE::init() { TagE* p = this; p->m_00 = 3; p->m_30 = 6; return p; }
// FUNCTION: SpinTires.exe 0x007a2690 ?init@TagF@exe_ad@@QAEPAU12@XZ size=20
TagF* TagF::init() { TagF* p = this; p->m_00 = 4; p->m_70 = 0xd; return p; }
// FUNCTION: SpinTires.exe 0x007a2e20 ?init@TagG@exe_ad@@QAEPAU12@XZ size=36
TagG* TagG::init() { TagG* p = this; p->m_00 = 4; p->m_70 = 0xe; p->m_72 = 1; p->m_80 = 0xc; return p; }
// FUNCTION: SpinTires.exe 0x007a3a90 ?init@TagH@exe_ad@@QAEPAU12@XZ size=11
TagH* TagH::init() { TagH* p = this; p->m_00 = 0x14; return p; }
// FUNCTION: SpinTires.exe 0x007a3aa0 ?init@TagI@exe_ad@@QAEPAU12@XZ size=20
TagI* TagI::init() { TagI* p = this; p->m_00 = 3; p->m_30 = 0x14; return p; }
// FUNCTION: SpinTires.exe 0x007a7570 ?init@TagL@exe_ad@@QAEPAU12@XZ size=20
TagL* TagL::init() { TagL* p = this; p->m_00 = 0x1f; p->m_10 = 0x40; return p; }
// FUNCTION: SpinTires.exe 0x007a75b0 ?init@TagM@exe_ad@@QAEPAU12@XZ size=20
TagM* TagM::init() { TagM* p = this; p->m_00 = 0x1c; p->m_10 = 0x20; return p; }
// FUNCTION: SpinTires.exe 0x007a75f0 ?init@TagN@exe_ad@@QAEPAU12@XZ size=20
TagN* TagN::init() { TagN* p = this; p->m_00 = 0x1d; p->m_10 = 0x30; return p; }
// FUNCTION: SpinTires.exe 0x007a7630 ?init@TagO@exe_ad@@QAEPAU12@XZ size=20
TagO* TagO::init() { TagO* p = this; p->m_00 = 0x1e; p->m_10 = 0x20; return p; }

// Field setters.
// FUNCTION: SpinTires.exe 0x007a3ac0 ?set@ByteSetC@exe_ad@@QAEXC@Z size=10
void ByteSetC::set(s8 value) { m_0c = value; }
// FUNCTION: SpinTires.exe 0x007a3b00 ?set@FloatSetA@exe_ad@@QAEXM@Z size=10
void FloatSetA::set(float value) { m_08 = value; }
// FUNCTION: SpinTires.exe 0x007b1040 ?set@FloatSetB@exe_ad@@QAEXPBM@Z size=28
void FloatSetB::set(const float* src) { m_00 = src[0]; m_04 = src[1]; m_08 = src[2]; m_0c = 0.0f; }
// FUNCTION: SpinTires.exe 0x007b1060 ?calc@FloatCalc@exe_ad@@QBEMM@Z size=21
float FloatCalc::calc(float value) const { return (value - m_0c) * m_1c; }
// FUNCTION: SpinTires.exe 0x007b10e0 ?set@V4Set@exe_ad@@QAEXPBH@Z size=30
void V4Set::set(const s32* src) { m_70[0] = src[0]; m_70[1] = src[1]; m_70[2] = src[2]; m_70[3] = src[3]; }

// Element accessors.
// FUNCTION: SpinTires.exe 0x007a5f20 ?getAt@GetAt8A@exe_ad@@QAEPAUT8@2@H@Z size=12
T8* GetAt8A::getAt(s32 index) { return m_base + index; }
// FUNCTION: SpinTires.exe 0x007b7dd0 ?getAt@GetAt8B@exe_ad@@QAEPAUT8@2@H@Z size=12
T8* GetAt8B::getAt(s32 index) { return m_base + index; }
// FUNCTION: SpinTires.exe 0x007ab660 ?getAt@GetAt4A@exe_ad@@QAEPAUT4@2@H@Z size=12
T4* GetAt4A::getAt(s32 index) { return m_base + index; }
// FUNCTION: SpinTires.exe 0x007bc910 ?getAt@GetAt4B@exe_ad@@QAEPAUT4@2@H@Z size=12
T4* GetAt4B::getAt(s32 index) { return m_base + index; }
// FUNCTION: SpinTires.exe 0x007b7e00 ?end@End8@exe_ad@@QAEPAUT8@2@XZ size=9
T8* End8::end() { return m_base + m_count; }
// FUNCTION: SpinTires.exe 0x007b7e40 ?getAt@GetAt16@exe_ad@@QAEPAUT16@2@H@Z size=12
T16* GetAt16::getAt(s32 index) { return m_base + index; }
// FUNCTION: SpinTires.exe 0x007bb3a0 ?getAt@GetAt80@exe_ad@@QAEPAUT80@2@H@Z size=15
T80* GetAt80::getAt(s32 index) { return m_base + index; }
// FUNCTION: SpinTires.exe 0x007bb3c0 ?getAt@GetAt64@exe_ad@@QAEPAUT64@2@H@Z size=12
T64* GetAt64::getAt(s32 index) { return m_base + index; }
// FUNCTION: SpinTires.exe 0x007ab690 ?end@End48@exe_ad@@QAEPAUT48@2@XZ size=13
T48* End48::end() { return m_base + m_count; }
// FUNCTION: SpinTires.exe 0x007a7fc0 ?last@Last48@exe_ad@@QAEPAUT48@2@XZ size=17
T48* Last48::last() { return m_base + m_count - 1; }
// FUNCTION: SpinTires.exe 0x007a7ff0 ?last@Last4@exe_ad@@QAEPAHXZ size=10
s32* Last4::last() { return m_base + m_count - 1; }

// Indexed element read.
// FUNCTION: SpinTires.exe 0x007a8050 ?get@Indexed4@exe_ad@@QAEHXZ size=15
s32 Indexed4::get() { return m_data[2 - m_index1a]; }

// Word clears / subtractions.
// FUNCTION: SpinTires.exe 0x007a8060 ?clear@WordClear@exe_ad@@QAEXXZ size=17
void WordClear::clear() { m_16 = 0; m_18 = 0; m_14 = 0; }
// FUNCTION: SpinTires.exe 0x007a8090 ?sub@Sub4A@exe_ad@@QAEXH@Z size=10
void Sub4A::sub(s32 value) { m_04 -= value; }
// FUNCTION: SpinTires.exe 0x007a80d0 ?sub@Sub4B@exe_ad@@QAEXH@Z size=10
void Sub4B::sub(s32 value) { m_04 -= value; }
// FUNCTION: SpinTires.exe 0x007a7fb0 ?sub@SubWord4@exe_ad@@QAEXG@Z size=12
void SubWord4::sub(u16 value) { m_04 -= value; }

// Signed-short indexed table read.
// FUNCTION: SpinTires.exe 0x007b3060 ?get@Table14@exe_ad@@QBEHF@Z size=12
s32 Table14::get(s16 index) const { return m_table[index]; }

// Self-relative offset setters.
// FUNCTION: SpinTires.exe 0x007b36d0 ?set@OffsetA@exe_ad@@QAEXH@Z size=11
void OffsetA::set(s32 value) { m_00 = value - (s32)this; }
// FUNCTION: SpinTires.exe 0x007b4140 ?init@OffsetC@exe_ad@@QAEPAU12@HH@Z size=27
OffsetC* OffsetC::init(s32 base, s32 size) { OffsetC* p = this; p->m_00 = base - (s32)p; p->m_04 = 0; p->m_08 = size; return p; }
// FUNCTION: SpinTires.exe 0x007b4120 ?init@OffsetD@exe_ad@@QAEXHH@Z size=25
void OffsetD::init(s32 base, s32 size) { m_00 = base - (s32)this; m_04 = 0; m_08 = size; }
// FUNCTION: SpinTires.exe 0x007b8100 ?set@SetInt4@exe_ad@@QAEXH@Z size=10
void SetInt4::set(s32 value) { m_04 = value; }
// FUNCTION: SpinTires.exe 0x007b8120 ?alloc@Bump16@exe_ad@@QAEPAUT16@2@H@Z size=20
T16* Bump16::alloc(s32 n) { int i = m_count; m_count += n; return m_base + i; }

// Zeroing initializers.
// FUNCTION: SpinTires.exe 0x007ab4d0 ?init@Zero4A@exe_ad@@QAEPAU12@XZ size=16
Zero4A* Zero4A::init() { Zero4A* p = this; p->m_00 = 0; p->m_04 = 0; p->m_08 = 0; p->m_0c = 0; return p; }
// FUNCTION: SpinTires.exe 0x007ab4e0 ?init@Zero4B@exe_ad@@QAEPAU12@XZ size=15
Zero4B* Zero4B::init() { Zero4B* p = this; p->m_00 = 0; p->m_04 = 0; return p; }
// FUNCTION: SpinTires.exe 0x007b3620 ?init@Zero2A@exe_ad@@QAEPAU12@XZ size=16
Zero2A* Zero2A::init() { Zero2A* p = this; p->m_00 = 0; p->m_0c = 0; return p; }
// FUNCTION: SpinTires.exe 0x007b3630 ?init@Zero2B@exe_ad@@QAEPAU12@XZ size=16
Zero2B* Zero2B::init() { Zero2B* p = this; p->m_00 = 0; p->m_0c = 0; return p; }
// FUNCTION: SpinTires.exe 0x007b41a0 ?init@Zero2C@exe_ad@@QAEPAU12@XZ size=16
Zero2C* Zero2C::init() { Zero2C* p = this; p->m_04 = 0; p->m_00 = 0; return p; }
// FUNCTION: SpinTires.exe 0x007b43d0 ?init@Zero2D@exe_ad@@QAEPAU12@XZ size=16
Zero2D* Zero2D::init() { Zero2D* p = this; p->m_04 = 0; p->m_00 = 0; return p; }
// Residue: target `<nop>` vs base `xor edx, edx` (register/schedule).
// FUNCTION: SpinTires.exe 0x007b6550 ?init@ZeroBigA@exe_ad@@QAEPAU12@XZ size=19
ZeroBigA* ZeroBigA::init() { ZeroBigA* p = this; p->m_00 = 0; p->m_1c = 0; p->m_1e = 0; p->m_20 = 0; return p; }
// FUNCTION: SpinTires.exe 0x007b6570 ?init@ZeroBigB@exe_ad@@QAEPAU12@XZ size=13
ZeroBigB* ZeroBigB::init() { ZeroBigB* p = this; p->m_14 = 0; p->m_10 = 0; p->m_00 = 0; return p; }
// FUNCTION: SpinTires.exe 0x007b41d0 ?init@SetFieldsA@exe_ad@@QAEPAU12@XZ size=23
SetFieldsA* SetFieldsA::init() { SetFieldsA* p = this; p->m_00 = 0x10; p->m_04 = 0; p->m_08 = 0x200; return p; }

// Float-tagged initializer.
// Residue: target `<nop>` vs base `mov ecx, 0x1a` (register/schedule).
// FUNCTION: SpinTires.exe 0x007a7520 ?init@FloatTag@exe_ad@@QAEPAU12@XZ size=38
// RELOC: 0x2 DIR32 _g_AD_f_00BF5570
// RELOC: 0x12 DIR32 _g_AD_f_00C05390
FloatTag* FloatTag::init() { FloatTag* p = this; p->m_20 = g_AD_f_00BF5570; p->m_00 = 0x1a; p->m_24 = g_AD_f_00C05390; p->m_10 = 0x30; return p; }

// Wide field-wise copy.
// FUNCTION: SpinTires.exe 0x007a91e0 ?assign@Copy4C@exe_ad@@QAEPAU12@PBU12@@Z size=127
Copy4C* Copy4C::assign(const Copy4C* src) {
    m_00 = src->m_00;
    m_02 = src->m_02;
    m_04 = src->m_04;
    m_06 = src->m_06;
    m_10 = src->m_10;
    m_14 = src->m_14;
    m_18 = src->m_18;
    m_1c = src->m_1c;
    m_20 = src->m_20;
    m_24 = src->m_24;
    m_28 = src->m_28;
    m_2c = src->m_2c;
    m_30 = src->m_30;
    m_34 = src->m_34;
    m_38 = src->m_38;
    m_3c = src->m_3c;
    m_40 = src->m_40;
    m_44 = src->m_44;
    m_48 = src->m_48;
    return this;
}

} // namespace exe_ad

// FUNCTION: SpinTires.exe 0x007ab8a0 _FUN_007ab8a0 size=21
// RELOC: 0xc DIR32 _g_AD_d_00BF4BF0
extern "C" void FUN_007ab8a0(float* p, unsigned char tag) {
    *p += g_AD_d_00BF4BF0;
    *(unsigned char*)p = tag;
}

// FUNCTION: SpinTires.exe 0x007b8880 _FUN_007b8880 size=9
extern "C" int FUN_007b8880(int a, int b) { return b - a; }
// FUNCTION: SpinTires.exe 0x007b8890 _FUN_007b8890 size=13
extern "C" int FUN_007b8890(int* p, int v) { int x = *p; x += v; *p = x; return x; }
// FUNCTION: SpinTires.exe 0x007b88a0 _FUN_007b88a0 size=11
extern "C" void FUN_007b88a0(int* p, int v) { *p = v; }
// FUNCTION: SpinTires.exe 0x007b88b0 _FUN_007b88b0 size=11
extern "C" void FUN_007b88b0(unsigned char* p, unsigned char v) { *p = v; }

// ---------------------------------------------------------------------------
// Blocked / not-yet-matched functions in this range (documented evidence
// only, not annotated):
//
// 0x007a5500 0x007a5520 0x007a6130 0x007a6150 0x007a99d0 0x007ac3d0
// 0x007ac3f0 0x007bf380 0x007bf3a0 (23 B each) and 0x007bf420 (180 B):
//   x87 min/max selects built from FUCOMI + FCMOVB/FCMOVNB. MSVC 9.0 SP1
//   never emits FCMOV from C++ (see PROJECT.md 5.8), so these are unwallable.
//   Shape: push ecx; flds arg0; flds arg1; fucomi st(1),st; fcmovnb st(1),st;
//   fstps [esp]; fstp st(0); flds [esp]; pop ecx; ret.
//
// 0x007a31d0 0x007a3230 0x007abc10: 12-dword block copies (83 B each) whose
//   codegen rebases both pointers after the 8th store (add ecx,0x40;
//   add eax,0x20). Plain field-by-field or struct assignments produce a
//   straight 12-store run or rep movsl instead; the rebase implies two
//   inlined sub-object copies. Left at best-known source: none.
//
// 0x007ab4f0 (203 B) 0x007bf4e0 (131 B): field-wise copies of a 0x80-byte
//   object with a float member at +8 and unrolled dword runs; the exact
//   member decomposition is unknown.
//
// 0x007b5ee0 (68 B) 0x007b5f30 (78 B): descriptor builders with mixed
//   byte/word/dword initializers.
//
// 0x007bbdc0 (86 B): float bit-pattern splitter - stores st(0) to a stack
//   temp and re-reads it as 16-bit halves (sarl $0x10) into words at
//   +6/+8/+0xa/+4 while writing the float to +0xc/+0x10/+0x14/+0x18/+0x1c.
//
// 0x007ac480 (139 B) 0x007b1300 (121 B): x87 vector/matrix math; 0x007b1300
//   also needs an EBP frame (and esp,-0x10 aligned).
//
// 0x007ba250 (52 B): __fastcall-style transform (out in ecx, matrix in edx,
//   src in [esp+4], out2 in [esp+8]).
//
// 0x007b8920 (13 B): returns (int*)(0x14 + index * 4) with no `this` use.
//
// 0x007a79e0 (42 B): tree lookup; target keeps node key in edx and the
//   argument in ecx while reloading the key after the 0x1a bound check.
// ---------------------------------------------------------------------------
