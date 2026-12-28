#include "exe/exe_ad.h"
#include "exe/wave38_tls.h"
#include "exe/wave38_tls2.h"

#include <math.h>
#include <string.h>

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
// FUNCTION: SpinTires.exe 0x007b8960 ?take1@SignedBitReader@exe_ad@@QAEHPAUBitOut@2@@Z size=35
s32 SignedBitReader::take1(BitOut* o) {
    if (m_20 > 1) {
        m_10 += 1;
        --m_20;
        o->m_20 = 1;
        return 1;
    }
    return 0;
}
// FUNCTION: SpinTires.exe 0x007b8990 ?take80A@BitReader@exe_ad@@QAEHPAUBitOut@2@@Z size=50
s32 BitReader::take80A(BitOut* o) {
    if (m_26 > 0x80) {
        m_26 -= 0x80;
        m_24 += 0x80;
        o->m_26 = 0x80;
        return 1;
    }
    return 0;
}
// FUNCTION: SpinTires.exe 0x007b89e0 ?take80B@BitReader@exe_ad@@QAEHPAUBitOut@2@@Z size=65
s32 BitReader::take80B(BitOut* o) {
    if (m_34 > 0x80) {
        m_34 -= 0x80;
        m_36 += 0x80;
        o->m_34 = 0x80;
        return 1;
    }
    if (m_20 != 0) {
        m_00 = 0x0a;
        return 1;
    }
    return 0;
}
// FUNCTION: SpinTires.exe 0x007b8a30 ?take4A@BitReader@exe_ad@@QAEHPAUBitOut@2@@Z size=63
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
// FUNCTION: SpinTires.exe 0x007b8ac0 ?take4B@BitReader@exe_ad@@QAEHPAUBitOut@2@@Z size=63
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
// FUNCTION: SpinTires.exe 0x007b8a70 ?take4C@BitReader@exe_ad@@QAEHPAUBitOut@2@@Z size=67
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
// FUNCTION: SpinTires.exe 0x007b8b00 ?take4G@BitReader@exe_ad@@QAEHPAUBitOut@2@@Z size=56
s32 BitReader::take4G(BitOut* o) {
    if (m_26 > m_28) {
        u16 rem = m_26 - m_28;
        u32 step = m_28 * 4;
        m_26 = rem;
        m_24 += 1;
        m_2c += step;
        o->m_26 = m_28;
        return 1;
    }
    return 0;
}
// FUNCTION: SpinTires.exe 0x007b8b80 ?take4I@BitReader@exe_ad@@QAEHPAUBitOut@2@@Z size=56
s32 BitReader::take4I(BitOut* o) {
    if (m_26 > m_28) {
        u16 rem = m_26 - m_28;
        u32 step = m_28 * 4;
        m_26 = rem;
        m_24 += 1;
        m_2c += step;
        o->m_26 = m_28;
        return 1;
    }
    return 0;
}
// FUNCTION: SpinTires.exe 0x007b8b40 ?take4H@BitReader@exe_ad@@QAEHPAUBitOut@2@@Z size=60
s32 BitReader::take4H(BitOut* o) {
    if (m_26 > m_28) {
        u32 step = m_28 * 4;
        u16 rem = m_26 - m_28;
        m_2c += step;
        m_26 = rem;
        m_24 += 1;
        m_40 += 0x10;
        o->m_26 = m_28;
        return 1;
    }
    return 0;
}
// FUNCTION: SpinTires.exe 0x007b8bc0 ?advanceA@BitAdvance@exe_ad@@QAEHPAU12@@Z size=36
s32 BitAdvance::advanceA(BitAdvance* o) {
    u32 n = m_20 + 0x4000;
    if (n < m_24) {
        m_20 = n;
        o->m_24 = n;
        return 1;
    }
    return 0;
}
// FUNCTION: SpinTires.exe 0x007b8c30 ?advanceB@BitAdvance@exe_ad@@QAEHPAU12@@Z size=36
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
// FUNCTION: SpinTires.exe 0x007b8bf0 ?nextA@BitLink@exe_ad@@QAEHPAUBitOut@2@@Z size=26
// FUNCTION: SpinTires.exe 0x007b8c60 ?nextB@BitLink@exe_ad@@QAEHPAUBitOut@2@@Z size=26
s32 BitLink::nextA(BitOut* o) {
    if (*m_20) {
        m_20 = (u32*)*m_20;
        return 1;
    }
    return 0;
}
s32 BitLink::nextB(BitOut* o) {
    if (*m_20) {
        m_20 = (u32*)*m_20;
        return 1;
    }
    return 0;
}
// FUNCTION: SpinTires.exe 0x007b8c10 ?treeNext@BitReader@exe_ad@@QAEHPAUBitOut@2@@Z size=27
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
// FUNCTION: SpinTires.exe 0x007b8370 ?fill8Loop@exe_ad@@YAXPAHHPBH@Z size=41
void fill8Loop(s32* dst, s32 count, const s32* value) {
    if (count <= 0) return;
    s32* d = dst;
    const s32* s = value;
    do {
        if (d) { d[0] = s[0]; d[1] = s[1]; }
        d += 2;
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

namespace exe_ad {

// Wide-offset getters and vtable installer.
// FUNCTION: SpinTires.exe 0x007a88d0 ?get@GetC0@exe_ad@@QBEHXZ size=7
s32 GetC0::get() const { return m_c0; }
// FUNCTION: SpinTires.exe 0x007a88e0 ?get@GetAC@exe_ad@@QBEHXZ size=7
s32 GetAC::get() const { return m_ac; }
// FUNCTION: SpinTires.exe 0x007b4300 ?set@VtblBECE58@exe_ad@@QAEXXZ size=7
void VtblBECE58::set() { m_vptr = (void*)0x00bece58; }
// FUNCTION: SpinTires.exe 0x007b8940 ?copyTo@Big128@exe_ad@@QAEHPAX@Z size=22
s32 Big128::copyTo(void* dst) {
    memcpy(dst, this, 0x80);
    return 0;
}
// FUNCTION: SpinTires.exe 0x007a2320 ?isPos@ZeroF44@exe_ad@@QBEPAEPAE@Z size=30
u8* ZeroF44::isPos(u8* out) const {
    *out = (u8)(m_44 > 0.0f);
    return out;
}
// FUNCTION: SpinTires.exe 0x007a39b0 ?chk@ZeroF70@exe_ad@@QBEPAEPAE@Z size=46
u8* ZeroF70::chk(u8* out) const {
    *out = (u8)(m_70 > 0.0f && m_74 > 0.0f);
    return out;
}
// FUNCTION: SpinTires.exe 0x007b42d0 ?orFlag@OrHost3@exe_ad@@QAEXPAUPtr30@2@I@Z size=33
void OrHost3::orFlag(Ptr30* p, u32 v) {
    if (p->m_30) {
        Ptr30* const* pp = (Ptr30* const*)&p->m_30;
        (*pp)->m_12 |= (u8)v;
    } else {
        m_20 |= v;
    }
}
// FUNCTION: SpinTires.exe 0x007b10b0 ?set@PackedA@exe_ad@@QAEXHI@Z size=37
void PackedA::set(int index, u32 v) {
    u16 w = m_a[index];
    w &= 0x7f;
    w |= (u16)(v << 7);
    w = (u16)(w << 7);
    m_a[index] = w;
}
// FUNCTION: SpinTires.exe 0x007ba1b0 ?calc@Src1c@exe_ad@@QAEXHPAUOut12@2@@Z size=32
void Src1c::calc(s32 unused, Out12* out) {
    (void)unused;
    u32 n = m_1c;
    u32 a = n * 3;
    a += a;
    out->m_04 = a;
    u32 b = a + n * 2;
    u32 c = (n + 3) & ~3;
    out->m_00 = c + b * 8;
}
// FUNCTION: SpinTires.exe 0x007ba160 ?calcFull@Src1c@exe_ad@@QAEXPAUOut6@2@@Z size=69
void Src1c::calcFull(Out6* out) {
    out->m_10 = (u32)((u8*)this + 0xc);
    out->m_08 = 0;
    out->m_0c = 0;
    out->m_00 = 0;
    out->m_04 = 0x10;
    out->m_14 = 0xc;
    u32 n = m_1c;
    u32 a = n * 3;
    a += a;
    u32 b = n * 0x534 + 0x53;
    b &= ~0xf;
    b += 0x10;
    out->m_04 = b;
    out->m_08 = a;
    out->m_0c = a;
}

} // namespace exe_ad

// FUNCTION: SpinTires.exe 0x007a1330 _FUN_007a1330 size=48
extern "C" int FUN_007a1330(float a, float b, float c) {
    return fabsf(a - b) < c;
}

// Positive-argument float selector.
// FUNCTION: SpinTires.exe 0x007bbe20 _FUN_007bbe20 size=39
extern "C" float FUN_007bbe20(float a, float b, float c) {
    return a > 0.0f ? b : c;
}

// Span capacity check against (count + (m_14 == m_0c)) * 0x80.
// FUNCTION: SpinTires.exe 0x007a9b50 _FUN_007a9b50 size=44
extern "C" bool* FUN_007a9b50(bool* out, const exe_ad::SpanInfo* s, int unused, int count) {
    s32 avail = s->m_10 - s->m_14;
    if (s->m_14 == s->m_0c) ++count;
    avail += -0x10;
    s32 need = count << 7;
    if (need > avail) { *out = false; return out; }
    *out = true;
    return out;
}

// Two-dword stdcall record initializers: { b ? size : 0, b ? tag : 0 }.
// FUNCTION: SpinTires.exe 0x007a0bc0 _FUN_007a0bc0@8 size=43
extern "C" void __stdcall FUN_007a0bc0(bool b, exe_ad::Out2* p) {
    if (b) {
        p->m_04 = 1;
        p->m_00 = 8;
    } else {
        p->m_04 = 0;
        p->m_00 = 0;
    }
}
// FUNCTION: SpinTires.exe 0x007a22f0 _FUN_007a22f0@8 size=43
extern "C" void __stdcall FUN_007a22f0(bool b, exe_ad::Out2* p) {
    if (b) {
        p->m_04 = 1;
        p->m_00 = 8;
    } else {
        p->m_04 = 0;
        p->m_00 = 0;
    }
}
// FUNCTION: SpinTires.exe 0x007a2440 _FUN_007a2440@8 size=43
extern "C" void __stdcall FUN_007a2440(bool b, exe_ad::Out2* p) {
    if (b) {
        p->m_04 = 3;
        p->m_00 = 0x18;
    } else {
        p->m_04 = 0;
        p->m_00 = 0;
    }
}
// FUNCTION: SpinTires.exe 0x007a3980 _FUN_007a3980@8 size=43
extern "C" void __stdcall FUN_007a3980(bool b, exe_ad::Out2* p) {
    if (b) {
        p->m_04 = 1;
        p->m_00 = 8;
    } else {
        p->m_04 = 0;
        p->m_00 = 0;
    }
}

// x87 linear blend: ((a - b) * (e - d)) / (c - b) + d.
// FUNCTION: SpinTires.exe 0x007bef10 _FUN_007bef10 size=47
extern "C" float FUN_007bef10(float a, float b, float c, float d, float e) {
    return ((a - b) * (e - d)) / (c - b) + d;
}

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
//
// Second-pass residue (coverage-only):
//
// 0x007b1080 (48 B): sibling packed-word setter of PackedA::set (0x007b10b0,
//   MATCH). Register/schedule wall: target starts `movzwl 0xa(%ecx,%edx,2),%eax;
//   ... sarl $0x6,%esi` and builds the second term in esi via two `shll $0x7`,
//   while the natural C++ spelling emits `shrl $0x6,%esi` and `shll $0xe,%eax`.
//
// 0x007b4220 (31 B): buffer push of two dwords at +m_00+m_04. Register/schedule
//   wall: target `push esi` follows `movl 0x4(%ecx),%edx` and uses
//   `addl %ecx,%eax` with `(%eax,%edx)` addressing; equivalent source uses edx
//   for the first argument and `addl 0x4(%ecx),%eax`.
//
// 0x007a76e0 0x007a9c10 0x007ac460 0x007ac470 0x007b3080 0x007b36f0
// 0x007b65a0 0x007bba50 0x007bba60 0x007bbec0 (7 B each): `cmpl %eax,%ecx;
//   jle/jge; movl %ecx,%eax; ret` min/max helpers reading EAX before any
//   write - LTCG-ABI wall, skipped by policy.
//
// 0x007b9f10 0x007b9f70 0x007b9fd0 0x007ba030 0x007a5630 0x007a61a0
// 0x007a5f80 0x007b6590: EDX/EBX/EDI-input LTCG-ABI bodies (e.g. `orl $-1,%edx`
//   at 0x007b9f70, `leal (%ebx),%ebx` at 0x007a5630), skipped by policy.
//
// 0x007ba1d0 0x007ba210 (59 B each): 2-bit packed-byte field setters with an
//   EBP frame and three stack arguments; layout of the bit-packed array not
//   verifiable from the unit's callers.
// ---------------------------------------------------------------------------

namespace exe_ad {

// FUNCTION: SpinTires.exe 0x007a0bb0 ?self@SelfA@exe_ad@@QAEPAU12@XZ size=3
SelfA* SelfA::self() { return this; }
// FUNCTION: SpinTires.exe 0x007a2290 ?self@SelfB@exe_ad@@QAEPAU12@XZ size=3
SelfB* SelfB::self() { return this; }
// FUNCTION: SpinTires.exe 0x007a22e0 ?self@SelfC@exe_ad@@QAEPAU12@XZ size=3
SelfC* SelfC::self() { return this; }
// FUNCTION: SpinTires.exe 0x007a2400 ?self@SelfD@exe_ad@@QAEPAU12@XZ size=3
SelfD* SelfD::self() { return this; }
// FUNCTION: SpinTires.exe 0x007a26b0 ?self@SelfE@exe_ad@@QAEPAU12@XZ size=3
SelfE* SelfE::self() { return this; }
// FUNCTION: SpinTires.exe 0x007a2e50 ?self@SelfF@exe_ad@@QAEPAU12@XZ size=3
SelfF* SelfF::self() { return this; }
// FUNCTION: SpinTires.exe 0x007a3970 ?self@SelfG@exe_ad@@QAEPAU12@XZ size=3
SelfG* SelfG::self() { return this; }
// FUNCTION: SpinTires.exe 0x007a8080 ?self@SelfH@exe_ad@@QAEPAU12@XZ size=3
SelfH* SelfH::self() { return this; }
// FUNCTION: SpinTires.exe 0x007ab5c0 ?self@SelfI@exe_ad@@QAEPAU12@XZ size=3
SelfI* SelfI::self() { return this; }
// FUNCTION: SpinTires.exe 0x007ab5f0 ?self@SelfJ@exe_ad@@QAEPAU12@XZ size=3
SelfJ* SelfJ::self() { return this; }
// FUNCTION: SpinTires.exe 0x007ab610 ?self@SelfK@exe_ad@@QAEPAU12@XZ size=3
SelfK* SelfK::self() { return this; }
// FUNCTION: SpinTires.exe 0x007aba90 ?self@SelfL@exe_ad@@QAEPAU12@XZ size=3
SelfL* SelfL::self() { return this; }
// FUNCTION: SpinTires.exe 0x007abaa0 ?self@SelfM@exe_ad@@QAEPAU12@XZ size=3
SelfM* SelfM::self() { return this; }
// FUNCTION: SpinTires.exe 0x007b2e70 ?self@SelfN@exe_ad@@QAEPAU12@XZ size=3
SelfN* SelfN::self() { return this; }
// FUNCTION: SpinTires.exe 0x007b2e80 ?self@SelfO@exe_ad@@QAEPAU12@XZ size=3
SelfO* SelfO::self() { return this; }
// FUNCTION: SpinTires.exe 0x007b35f0 ?self@SelfP@exe_ad@@QAEPAU12@XZ size=3
SelfP* SelfP::self() { return this; }
// FUNCTION: SpinTires.exe 0x007b3610 ?self@SelfQ@exe_ad@@QAEPAU12@XZ size=3
SelfQ* SelfQ::self() { return this; }
// FUNCTION: SpinTires.exe 0x007b36b0 ?self@SelfR@exe_ad@@QAEPAU12@XZ size=3
SelfR* SelfR::self() { return this; }
// FUNCTION: SpinTires.exe 0x007b4480 ?self@SelfS@exe_ad@@QAEPAU12@XZ size=3
SelfS* SelfS::self() { return this; }
// FUNCTION: SpinTires.exe 0x007b48b0 ?self@SelfT@exe_ad@@QAEPAU12@XZ size=3
SelfT* SelfT::self() { return this; }
// FUNCTION: SpinTires.exe 0x007b5ff0 ?self@SelfU@exe_ad@@QAEPAU12@XZ size=3
SelfU* SelfU::self() { return this; }
// FUNCTION: SpinTires.exe 0x007b9c00 ?self@SelfV@exe_ad@@QAEPAU12@XZ size=3
SelfV* SelfV::self() { return this; }
// FUNCTION: SpinTires.exe 0x007bb440 ?self@SelfW@exe_ad@@QAEPAU12@XZ size=3
SelfW* SelfW::self() { return this; }
// FUNCTION: SpinTires.exe 0x007a5f40 ?get@Get00A@exe_ad@@QBEHXZ size=3
s32 Get00A::get() const { return m_00; }
// FUNCTION: SpinTires.exe 0x007a6a20 ?get@Get00B@exe_ad@@QBEHXZ size=3
s32 Get00B::get() const { return m_00; }
// FUNCTION: SpinTires.exe 0x007ab5e0 ?get@Get00C@exe_ad@@QBEHXZ size=3
s32 Get00C::get() const { return m_00; }
// FUNCTION: SpinTires.exe 0x007ab680 ?get@Get00D@exe_ad@@QBEHXZ size=3
s32 Get00D::get() const { return m_00; }
// FUNCTION: SpinTires.exe 0x007b3680 ?get@Get00E@exe_ad@@QBEHXZ size=3
s32 Get00E::get() const { return m_00; }
// FUNCTION: SpinTires.exe 0x007b3690 ?get@Get00F@exe_ad@@QBEHXZ size=3
s32 Get00F::get() const { return m_00; }
// FUNCTION: SpinTires.exe 0x007b4460 ?get@Get00G@exe_ad@@QBEHXZ size=3
s32 Get00G::get() const { return m_00; }
// FUNCTION: SpinTires.exe 0x007b4470 ?get@Get00H@exe_ad@@QBEHXZ size=3
s32 Get00H::get() const { return m_00; }
// FUNCTION: SpinTires.exe 0x007b48a0 ?get@Get00I@exe_ad@@QBEHXZ size=3
s32 Get00I::get() const { return m_00; }
// FUNCTION: SpinTires.exe 0x007b7df0 ?get@Get00J@exe_ad@@QBEHXZ size=3
s32 Get00J::get() const { return m_00; }
// FUNCTION: SpinTires.exe 0x007bb350 ?get@Get00K@exe_ad@@QBEHXZ size=3
s32 Get00K::get() const { return m_00; }
// FUNCTION: SpinTires.exe 0x007bb3d0 ?get@Get00L@exe_ad@@QBEHXZ size=3
s32 Get00L::get() const { return m_00; }
// FUNCTION: SpinTires.exe 0x007a5f30 ?get@Get04A@exe_ad@@QBEHXZ size=4
s32 Get04A::get() const { return m_04; }
// FUNCTION: SpinTires.exe 0x007a6a10 ?get@Get04B@exe_ad@@QBEHXZ size=4
s32 Get04B::get() const { return m_04; }
// FUNCTION: SpinTires.exe 0x007ab670 ?get@Get04C@exe_ad@@QBEHXZ size=4
s32 Get04C::get() const { return m_04; }
// FUNCTION: SpinTires.exe 0x007b7de0 ?get@Get04D@exe_ad@@QBEHXZ size=4
s32 Get04D::get() const { return m_04; }
// FUNCTION: SpinTires.exe 0x007b7e50 ?get@Get04E@exe_ad@@QBEHXZ size=4
s32 Get04E::get() const { return m_04; }
// FUNCTION: SpinTires.exe 0x007bb3b0 ?get@Get04F@exe_ad@@QBEHXZ size=4
s32 Get04F::get() const { return m_04; }
// FUNCTION: SpinTires.exe 0x007bc920 ?get@Get04G@exe_ad@@QBEHXZ size=4
s32 Get04G::get() const { return m_04; }
// FUNCTION: SpinTires.exe 0x007a8040 ?get@Get0cA@exe_ad@@QBEHXZ size=4
s32 Get0cA::get() const { return m_0c; }
// FUNCTION: SpinTires.exe 0x007a88f0 ?get@Get18A@exe_ad@@QBEHXZ size=4
s32 Get18A::get() const { return m_18; }
// FUNCTION: SpinTires.exe 0x007a8900 ?get@Get18B@exe_ad@@QBEHXZ size=4
s32 Get18B::get() const { return m_18; }
// FUNCTION: SpinTires.exe 0x007bb900 ?get@Get1cA@exe_ad@@QBEHXZ size=4
s32 Get1cA::get() const { return m_1c; }
// FUNCTION: SpinTires.exe 0x007a9980 ?get@Get34A@exe_ad@@QBEHXZ size=4
s32 Get34A::get() const { return m_34; }
// FUNCTION: SpinTires.exe 0x007a81c0 ?get@Addr10A@exe_ad@@QAEPAEXZ size=4
u8* Addr10A::get() { return &m_10; }
// FUNCTION: SpinTires.exe 0x007ab760 ?get@Addr10B@exe_ad@@QAEPAEXZ size=4
u8* Addr10B::get() { return &m_10; }
// FUNCTION: SpinTires.exe 0x007b3270 ?get@Addr28A@exe_ad@@QAEPAEXZ size=4
u8* Addr28A::get() { return &m_28; }
// FUNCTION: SpinTires.exe 0x007a9990 ?get@Addr40A@exe_ad@@QAEPAEXZ size=4
u8* Addr40A::get() { return &m_40; }
// FUNCTION: SpinTires.exe 0x007a99a0 ?get@Addr40B@exe_ad@@QAEPAEXZ size=4
u8* Addr40B::get() { return &m_40; }
// FUNCTION: SpinTires.exe 0x007ac3b0 ?get@Addr40C@exe_ad@@QAEPAEXZ size=4
u8* Addr40C::get() { return &m_40; }
// FUNCTION: SpinTires.exe 0x007a99b0 ?get@Addr50A@exe_ad@@QAEPAEXZ size=4
u8* Addr50A::get() { return &m_50; }
// FUNCTION: SpinTires.exe 0x007ac3c0 ?get@Addr50B@exe_ad@@QAEPAEXZ size=4
u8* Addr50B::get() { return &m_50; }
// FUNCTION: SpinTires.exe 0x007a99c0 ?get@Addr60A@exe_ad@@QAEPAEXZ size=4
u8* Addr60A::get() { return &m_60; }
// FUNCTION: SpinTires.exe 0x007b1fc0 ?get@Addr70A@exe_ad@@QAEPAEXZ size=4
u8* Addr70A::get() { return &m_70; }
// FUNCTION: SpinTires.exe 0x007a5280 ?get@AddrA0A@exe_ad@@QAEPAEXZ size=7
u8* AddrA0A::get() { return &m_a0; }
// FUNCTION: SpinTires.exe 0x007b3280 ?get@GetByteA@exe_ad@@QBEIXZ size=4
u32 GetByteA::get() const { return m_00; }
// FUNCTION: SpinTires.exe 0x007bccc0 ?get@GetByteB@exe_ad@@QBEIXZ size=4
u32 GetByteB::get() const { return m_00; }
// FUNCTION: SpinTires.exe 0x007a0b60 ?get@GetSByteA@exe_ad@@QBEHXZ size=4
s32 GetSByteA::get() const { return m_00; }
// FUNCTION: SpinTires.exe 0x007a3af0 ?get@GetFloat08A@exe_ad@@QBEMXZ size=4
float GetFloat08A::get() const { return m_08; }
// FUNCTION: SpinTires.exe 0x007ab750 ?get@GetWord10A@exe_ad@@QBEGXZ size=5
u16 GetWord10A::get() const { return m_10; }
// FUNCTION: SpinTires.exe 0x007bbed0 ?owner@Sub14A@exe_ad@@QAEPAEXZ size=4
u8* Sub14A::owner() { return (u8*)this - 0x14; }
// FUNCTION: SpinTires.exe 0x007a7fe0 ?sum@Sum04A@exe_ad@@QBEHXZ size=6
s32 Sum04A::sum() const { return m_00 + m_04; }
// FUNCTION: SpinTires.exe 0x007a3bf0 ?get@IntToFloat24A@exe_ad@@QBEMXZ size=13
float IntToFloat24A::get() const { return (float)(m_24 - 1); }
// FUNCTION: SpinTires.exe 0x007b42b0 ?push@CountPairA@exe_ad@@QAEXPAX@Z size=13
void CountPairA::push(void* p) { m_1c = p; ++m_18; }
// FUNCTION: SpinTires.exe 0x007b42c0 ?push@CountPairB@exe_ad@@QAEXPAX@Z size=13
void CountPairB::push(void* p) { m_1c = p; --m_18; }
// FUNCTION: SpinTires.exe 0x007a3ad0 ?get@ByteOut0cA@exe_ad@@QBEPACPAC@Z size=12
s8* ByteOut0cA::get(s8* out) const { *out = m_0c; return out; }
// FUNCTION: SpinTires.exe 0x007bb360 ?tag@ThisArgA@exe_ad@@QAEPAU12@H@Z size=5
ThisArgA* ThisArgA::tag(s32 value) { (void)value; return this; }
// FUNCTION: SpinTires.exe 0x007bb520 ?tag@ThisArgB@exe_ad@@QAEPAU12@H@Z size=5
ThisArgB* ThisArgB::tag(s32 value) { (void)value; return this; }
// FUNCTION: SpinTires.exe 0x007b3230 ?get@RelPtrA@exe_ad@@QAEPAEXZ size=5
u8* RelPtrA::get() { return (u8*)this + m_00; }
// FUNCTION: SpinTires.exe 0x007b4030 ?get@RelPtrB@exe_ad@@QAEPAEXZ size=5
u8* RelPtrB::get() { return (u8*)this + m_00; }
// FUNCTION: SpinTires.exe 0x007a3ae0 ?get@ZeroFloatA@exe_ad@@QBEMXZ size=3
float ZeroFloatA::get() const { return 0.0f; }
// FUNCTION: SpinTires.exe 0x007a2fa0 ?set@FlagByteA@exe_ad@@QAEX_N@Z size=20
void FlagByteA::set(bool b) { m_9a = (b != 0) << 4; }
// FUNCTION: SpinTires.exe 0x007b7ee0 ?invokeA@DispV8@exe_ad@@QAEXHH@Z size=19
void DispV8::invokeA(s32 a, s32 b) { v2(a, b * 4); }
// FUNCTION: SpinTires.exe 0x007b7f20 ?invokeB@DispV8@exe_ad@@QAEXHH@Z size=19
void DispV8::invokeB(s32 a, s32 b) { v2(a, b * 4); }
// FUNCTION: SpinTires.exe 0x007ab720 ?invoke4A@DispV16@exe_ad@@QAEXHH@Z size=19
void DispV16::invoke4A(s32 a, s32 b) { v4(a, b * 4); }
// FUNCTION: SpinTires.exe 0x007bc9a0 ?invoke4B@DispV16@exe_ad@@QAEXHH@Z size=19
void DispV16::invoke4B(s32 a, s32 b) { v4(a, b * 4); }
// FUNCTION: SpinTires.exe 0x007b7f80 ?invoke16@DispV16@exe_ad@@QAEXHH@Z size=18
void DispV16::invoke16(s32 a, s32 b) { v4(a, b * 16); }
// FUNCTION: SpinTires.exe 0x007bb490 ?invoke64@DispV16@exe_ad@@QAEXHH@Z size=18
void DispV16::invoke64(s32 a, s32 b) { v4(a, b * 64); }

// Sub-object initializers forwarded to the shared helper at 0x00781e50.
extern "C" void FUN_00781e50(void* obj, int tag, void* p);
// FUNCTION: SpinTires.exe 0x007a0c50 ?init@Init94A@exe_ad@@QAEXPAX@Z size=25
// RELOC: 0xf REL32 _FUN_00781e50
void Init94A::init(void* p) { FUN_00781e50(&m_10, 0x94, p); }
// FUNCTION: SpinTires.exe 0x007a1370 ?init@Init9cA@exe_ad@@QAEXPAX@Z size=25
// RELOC: 0xf REL32 _FUN_00781e50
void Init9cA::init(void* p) { FUN_00781e50(&m_10, 0x9c, p); }
// FUNCTION: SpinTires.exe 0x007a2350 ?init@Init38A@exe_ad@@QAEXPAX@Z size=22
// RELOC: 0xc REL32 _FUN_00781e50
void Init38A::init(void* p) { FUN_00781e50(&m_10, 0x38, p); }
// FUNCTION: SpinTires.exe 0x007a24d0 ?init@Init74A@exe_ad@@QAEXPAX@Z size=22
// RELOC: 0xc REL32 _FUN_00781e50
void Init74A::init(void* p) { FUN_00781e50(&m_10, 0x74, p); }
// FUNCTION: SpinTires.exe 0x007a2790 ?init@Init84A@exe_ad@@QAEXPAX@Z size=25
// RELOC: 0xf REL32 _FUN_00781e50
void Init84A::init(void* p) { FUN_00781e50(&m_10, 0x84, p); }
// FUNCTION: SpinTires.exe 0x007a2e70 ?init@InitAcA@exe_ad@@QAEXPAX@Z size=25
// RELOC: 0xf REL32 _FUN_00781e50
void InitAcA::init(void* p) { FUN_00781e50(&m_10, 0xac, p); }
// FUNCTION: SpinTires.exe 0x007a39f0 ?init@Init70A@exe_ad@@QAEXPAX@Z size=22
// RELOC: 0xc REL32 _FUN_00781e50
void Init70A::init(void* p) { FUN_00781e50(&m_10, 0x70, p); }
// FUNCTION: SpinTires.exe 0x007bbe50 ?init@InitOdd@exe_ad@@QAEXPAX@Z size=25
// RELOC: 0xf REL32 _FUN_00781e50
void InitOdd::init(void* p) { FUN_00781e50(m_28, m_28->m_02, p); }

} // namespace exe_ad

// ---------------------------------------------------------------------------
// Second sweep: free-function leaves (no `this`), all standard ABIs.
// ---------------------------------------------------------------------------

// No-argument helpers: constant sizes, zero float, an empty stdcall body.
// FUNCTION: SpinTires.exe 0x007a8030 _FUN_007a8030@12 size=3
extern "C" void __stdcall FUN_007a8030(int a, int b, int c) { (void)a; (void)b; (void)c; }

// FUNCTION: SpinTires.exe 0x007a0bf0 _FUN_007a0bf0 size=6
extern "C" int FUN_007a0bf0() { return 0x0e; }
// FUNCTION: SpinTires.exe 0x007a12b0 _FUN_007a12b0 size=6
extern "C" int FUN_007a12b0() { return 0x94; }
// FUNCTION: SpinTires.exe 0x007a1360 _FUN_007a1360 size=6
extern "C" int FUN_007a1360() { return 0x15; }
// FUNCTION: SpinTires.exe 0x007a22a0 _FUN_007a22a0 size=6
extern "C" int FUN_007a22a0() { return 0x9c; }
// FUNCTION: SpinTires.exe 0x007a2340 _FUN_007a2340 size=6
extern "C" int FUN_007a2340() { return 0x08; }
// FUNCTION: SpinTires.exe 0x007a23c0 _FUN_007a23c0 size=6
extern "C" int FUN_007a23c0() { return 0x38; }
// FUNCTION: SpinTires.exe 0x007a24c0 _FUN_007a24c0 size=6
extern "C" int FUN_007a24c0() { return 0x10; }
// FUNCTION: SpinTires.exe 0x007a2730 _FUN_007a2730 size=6
extern "C" int FUN_007a2730() { return 0x12; }
// FUNCTION: SpinTires.exe 0x007a2e10 _FUN_007a2e10 size=6
extern "C" int FUN_007a2e10() { return 0x84; }
// FUNCTION: SpinTires.exe 0x007a2e60 _FUN_007a2e60 size=6
extern "C" int FUN_007a2e60() { return 0xac; }
// FUNCTION: SpinTires.exe 0x007a2fc0 _FUN_007a2fc0 size=6
extern "C" int FUN_007a2fc0() { return 0x13; }
// FUNCTION: SpinTires.exe 0x007a39e0 _FUN_007a39e0 size=6
extern "C" int FUN_007a39e0() { return 0x0f; }
// FUNCTION: SpinTires.exe 0x007a3a80 _FUN_007a3a80 size=6
extern "C" int FUN_007a3a80() { return 0x70; }
// FUNCTION: SpinTires.exe 0x007a5560 _FUN_007a5560 size=6
extern "C" int FUN_007a5560() { return 0x02; }
// FUNCTION: SpinTires.exe 0x007a6190 _FUN_007a6190 size=6
extern "C" int FUN_007a6190() { return 0x01; }
// FUNCTION: SpinTires.exe 0x007ba150 _FUN_007ba150 size=6
extern "C" int FUN_007ba150() { return 0x66; }
// FUNCTION: SpinTires.exe 0x007bbeb0 _FUN_007bbeb0 size=6
extern "C" int FUN_007bbeb0() { return 0x0b; }

// Two arguments, the second returned.
// FUNCTION: SpinTires.exe 0x007b4420 _FUN_007b4420 size=5
extern "C" int FUN_007b4420(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x007b4430 _FUN_007b4430 size=5
extern "C" int FUN_007b4430(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x007b4440 _FUN_007b4440 size=5
extern "C" int FUN_007b4440(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x007b57d0 _FUN_007b57d0 size=5
extern "C" int FUN_007b57d0(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x007b59c0 _FUN_007b59c0 size=5
extern "C" int FUN_007b59c0(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x007b6580 _FUN_007b6580 size=5
extern "C" int FUN_007b6580(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x007b88c0 _FUN_007b88c0 size=5
extern "C" int FUN_007b88c0(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x007b88d0 _FUN_007b88d0 size=5
extern "C" int FUN_007b88d0(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x007b88e0 _FUN_007b88e0 size=5
extern "C" int FUN_007b88e0(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x007b88f0 _FUN_007b88f0 size=5
extern "C" int FUN_007b88f0(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x007b8900 _FUN_007b8900 size=5
extern "C" int FUN_007b8900(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x007b8910 _FUN_007b8910 size=5
extern "C" int FUN_007b8910(int a, int b) { (void)a; return b; }
// FUNCTION: SpinTires.exe 0x007b8930 _FUN_007b8930 size=5
extern "C" int FUN_007b8930(int a, int b) { (void)a; return b; }

// One-argument stdcall leaves.
// FUNCTION: SpinTires.exe 0x007a2280 _FUN_007a2280@4 size=7
extern "C" int __stdcall FUN_007a2280(int a) { return a; }
// FUNCTION: SpinTires.exe 0x007bb8f0 _FUN_007bb8f0@4 size=7
extern "C" int __stdcall FUN_007bb8f0(int a) { return a; }
// FUNCTION: SpinTires.exe 0x007b89d0 _FUN_007b89d0@4 size=5
extern "C" int __stdcall FUN_007b89d0(int a) { (void)a; return 0; }
// FUNCTION: SpinTires.exe 0x007bbe90 _FUN_007bbe90@4 size=5
extern "C" int __stdcall FUN_007bbe90(int a) { (void)a; return 0; }
// FUNCTION: SpinTires.exe 0x007befb0 _FUN_007befb0@8 size=5
extern "C" int __stdcall FUN_007befb0(int a, int b) { (void)a; (void)b; return 0; }

// FUNCTION: SpinTires.exe 0x007bb8e0 _FUN_007bb8e0@4 size=10
extern "C" void __stdcall FUN_007bb8e0(u8* p) { *p = 1; }
// FUNCTION: SpinTires.exe 0x007bbea0 _FUN_007bbea0@4 size=10
extern "C" void __stdcall FUN_007bbea0(u8* p) { *p = 1; }

// Two-dword record initializers (the second argument is the record).
// FUNCTION: SpinTires.exe 0x007a1390 _FUN_007a1390@8 size=20
extern "C" void __stdcall FUN_007a1390(int x, exe_ad::Out2* p) { (void)x; p->m_04 = 1; p->m_00 = 0x14; }
// FUNCTION: SpinTires.exe 0x007a26c0 _FUN_007a26c0@8 size=20
extern "C" void __stdcall FUN_007a26c0(int x, exe_ad::Out2* p) { (void)x; p->m_04 = 3; p->m_00 = 0x1c; }
// FUNCTION: SpinTires.exe 0x007a2e90 _FUN_007a2e90@8 size=20
extern "C" void __stdcall FUN_007a2e90(int x, exe_ad::Out2* p) { (void)x; p->m_04 = 3; p->m_00 = 0x1c; }
// FUNCTION: SpinTires.exe 0x007bbe70 _FUN_007bbe70@8 size=20
extern "C" void __stdcall FUN_007bbe70(int x, exe_ad::Out2* p) { (void)x; p->m_00 = 0; p->m_04 = 0; }

// Masked word-table lookup.
extern "C" u16 g_AD_tab_00C059D8[];
// FUNCTION: SpinTires.exe 0x007a7650 _FUN_007a7650 size=17
// RELOC: 0xc DIR32 _g_AD_tab_00C059D8
extern "C" u16 FUN_007a7650(u8 x) { return g_AD_tab_00C059D8[x & 7]; }

// ---------------------------------------------------------------------------
// Blocked leaf shapes found in this sweep (documented evidence only):
//
// 0x007b7ec0 0x007b7f00 (19 B each): virtual dispatch thunks (vtable slot +0x04,
//   first stack argument scaled by 4). Target order is
//   `mov edx,[esp+4]; mov eax,[ecx]; add edx,edx; add edx,edx; mov [esp+4],edx;
//   mov eax,[eax+4]; jmp eax` - the vtable-slot load is scheduled AFTER the
//   scaling. The natural source `v1(a * 4, b)` (also tried via a named temp,
//   `a + a + a + a` and `a * sizeof(int)`) always hoists `mov eax,[eax+4]`
//   before the adds (register/schedule wall). The same template at slots
//   +0x08/+0x10 matches (DispV8/DispV16).
//
// 0x007a5540 0x007a6170 0x007a99f0 0x007ac410 0x007b1fd0 0x007bcdd0 0x007be950
// 0x007bf3c0 (18 B each): `flds arg; call _CIsqrt; fstps arg; flds arg; ret`
//   float sqrt wrappers. The callee is the IAT thunk at 0x008bab04, whose
//   functions.tsv name is `MSVCR90.DLL::_CIsqrt`; no C++ declaration reproduces
//   that symbol name (referent wall).
//
// 0x007bf320 0x007bf330 (8 B each): adjustor thunks `sub ecx,N; jmp 0x007bf340`.
//   The tail-call target 0x007bf340 is unclaimed (49 B TLS/virtual release
//   body); its target-side symbol would be the tsv name `FUN_007bf340` while the
//   base spelling is `_FUN_007bf340@8` (referent wall).
// ---------------------------------------------------------------------------

// --- W30A twin harvest ---
extern "C" void FUN_00595590(void);
extern "C" void FUN_007923c0(void);
// FUNCTION: SpinTires.exe 0x007a5f50 _FUN_007a5f50 size=1
extern "C" void FUN_007a5f50(void) {}
// FUNCTION: SpinTires.exe 0x007a6a30 _FUN_007a6a30 size=1
extern "C" void FUN_007a6a30(void) {}
// FUNCTION: SpinTires.exe 0x007a9b40 _FUN_007a9b40 size=1
extern "C" void FUN_007a9b40(void) {}
// FUNCTION: SpinTires.exe 0x007a9c00 _FUN_007a9c00 size=1
extern "C" void FUN_007a9c00(void) {}
// FUNCTION: SpinTires.exe 0x007ab6c0 _FUN_007ab6c0 size=1
extern "C" void FUN_007ab6c0(void) {}
// FUNCTION: SpinTires.exe 0x007ab710 _FUN_007ab710 size=1
extern "C" void FUN_007ab710(void) {}
// FUNCTION: SpinTires.exe 0x007ab740 _FUN_007ab740 size=1
extern "C" void FUN_007ab740(void) {}
// FUNCTION: SpinTires.exe 0x007b3070 _FUN_007b3070 size=1
extern "C" void FUN_007b3070(void) {}
// FUNCTION: SpinTires.exe 0x007b3290 _FUN_007b3290 size=1
extern "C" void FUN_007b3290(void) {}
// FUNCTION: SpinTires.exe 0x007b32a0 _FUN_007b32a0 size=1
extern "C" void FUN_007b32a0(void) {}
// FUNCTION: SpinTires.exe 0x007b35e0 _FUN_007b35e0 size=1
extern "C" void FUN_007b35e0(void) {}
// FUNCTION: SpinTires.exe 0x007b36c0 _FUN_007b36c0 size=1
extern "C" void FUN_007b36c0(void) {}
// FUNCTION: SpinTires.exe 0x007b36e0 _FUN_007b36e0 size=1
extern "C" void FUN_007b36e0(void) {}
// FUNCTION: SpinTires.exe 0x007b4110 _FUN_007b4110 size=1
extern "C" void FUN_007b4110(void) {}
// FUNCTION: SpinTires.exe 0x007b4160 _FUN_007b4160 size=1
extern "C" void FUN_007b4160(void) {}
// FUNCTION: SpinTires.exe 0x007b7dc0 _FUN_007b7dc0 size=1
extern "C" void FUN_007b7dc0(void) {}
// FUNCTION: SpinTires.exe 0x007b7e30 _FUN_007b7e30 size=1
extern "C" void FUN_007b7e30(void) {}
// FUNCTION: SpinTires.exe 0x007b7e60 _FUN_007b7e60 size=1
extern "C" void FUN_007b7e60(void) {}
// FUNCTION: SpinTires.exe 0x007b7e80 _FUN_007b7e80 size=1
extern "C" void FUN_007b7e80(void) {}
// FUNCTION: SpinTires.exe 0x007b7e90 _FUN_007b7e90 size=1
extern "C" void FUN_007b7e90(void) {}
// FUNCTION: SpinTires.exe 0x007b7ea0 _FUN_007b7ea0 size=1
extern "C" void FUN_007b7ea0(void) {}
// FUNCTION: SpinTires.exe 0x007b7eb0 _FUN_007b7eb0 size=1
extern "C" void FUN_007b7eb0(void) {}
// FUNCTION: SpinTires.exe 0x007b8c80 _FUN_007b8c80 size=1
extern "C" void FUN_007b8c80(void) {}
// FUNCTION: SpinTires.exe 0x007bb390 _FUN_007bb390 size=1
extern "C" void FUN_007bb390(void) {}
// FUNCTION: SpinTires.exe 0x007bb410 _FUN_007bb410 size=1
extern "C" void FUN_007bb410(void) {}
// FUNCTION: SpinTires.exe 0x007bb420 _FUN_007bb420 size=1
extern "C" void FUN_007bb420(void) {}
// FUNCTION: SpinTires.exe 0x007bb430 _FUN_007bb430 size=1
extern "C" void FUN_007bb430(void) {}
// FUNCTION: SpinTires.exe 0x007bb4b0 _FUN_007bb4b0 size=1
extern "C" void FUN_007bb4b0(void) {}
// FUNCTION: SpinTires.exe 0x007bb5a0 _FUN_007bb5a0 size=1
extern "C" void FUN_007bb5a0(void) {}
// FUNCTION: SpinTires.exe 0x007bc950 _FUN_007bc950 size=1
extern "C" void FUN_007bc950(void) {}
// FUNCTION: SpinTires.exe 0x007bc9c0 _FUN_007bc9c0 size=1
extern "C" void FUN_007bc9c0(void) {}
// FUNCTION: SpinTires.exe 0x007a0c00 _w30_sqrt_007a0c00 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007a0c00(float x) { return sqrt(x); }
// FUNCTION: SpinTires.exe 0x007a0c20 _w30_sqrt_007a0c20 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007a0c20(float x) { return 1.0f / sqrt(x); }
// FUNCTION: SpinTires.exe 0x007a12e0 _w30_sqrt_007a12e0 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007a12e0(float x) { return sqrt(x); }
// FUNCTION: SpinTires.exe 0x007a1300 _w30_sqrt_007a1300 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007a1300(float x) { return 1.0f / sqrt(x); }
// FUNCTION: SpinTires.exe 0x007a2740 _w30_sqrt_007a2740 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007a2740(float x) { return sqrt(x); }
// FUNCTION: SpinTires.exe 0x007a2760 _w30_sqrt_007a2760 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007a2760(float x) { return 1.0f / sqrt(x); }
// FUNCTION: SpinTires.exe 0x007a2fd0 _w30_sqrt_007a2fd0 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007a2fd0(float x) { return sqrt(x); }
// FUNCTION: SpinTires.exe 0x007a2ff0 _w30_sqrt_007a2ff0 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007a2ff0(float x) { return 1.0f / sqrt(x); }
// FUNCTION: SpinTires.exe 0x007a3b10 _w30_sqrt_007a3b10 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007a3b10(float x) { return sqrt(x); }
// FUNCTION: SpinTires.exe 0x007a3b30 _w30_sqrt_007a3b30 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007a3b30(float x) { return 1.0f / sqrt(x); }
// FUNCTION: SpinTires.exe 0x007a5290 _FUN_007a5290 size=5
// RELOC: 0x1 REL32 _FUN_007923c0
extern "C" void FUN_007a5290(void) { FUN_007923c0(); }
// FUNCTION: SpinTires.exe 0x007a5540 _w30_sqrt_007a5540 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007a5540(float x) { return sqrt(x); }
// FUNCTION: SpinTires.exe 0x007a6170 _w30_sqrt_007a6170 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007a6170(float x) { return sqrt(x); }
// FUNCTION: SpinTires.exe 0x007a99f0 _w30_sqrt_007a99f0 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007a99f0(float x) { return sqrt(x); }
// FUNCTION: SpinTires.exe 0x007ac410 _w30_sqrt_007ac410 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007ac410(float x) { return sqrt(x); }
// FUNCTION: SpinTires.exe 0x007ac430 _w30_sqrt_007ac430 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007ac430(float x) { return 1.0f / sqrt(x); }
// FUNCTION: SpinTires.exe 0x007b1fd0 _w30_sqrt_007b1fd0 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007b1fd0(float x) { return sqrt(x); }
// FUNCTION: SpinTires.exe 0x007b1ff0 _w30_sqrt_007b1ff0 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007b1ff0(float x) { return 1.0f / sqrt(x); }
// FUNCTION: SpinTires.exe 0x007bcdd0 _w30_sqrt_007bcdd0 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007bcdd0(float x) { return sqrt(x); }
// FUNCTION: SpinTires.exe 0x007bcdf0 _w30_sqrt_007bcdf0 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007bcdf0(float x) { return 1.0f / sqrt(x); }
// FUNCTION: SpinTires.exe 0x007be950 _w30_sqrt_007be950 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_007be950(float x) { return sqrt(x); }

// --- W30B twin harvest ---
extern "C" u32 g_W30_AJ_TlsIdx;
namespace exe_aj { struct TlsHeap { u8 m_pad00[8]; s32 m_limit; u32 m_bump; u32 m_end; u32 m_last; void Shrink(void*, u32); void* Allocate(u32); }; DECOMP_OFFSET_ASSERT(TlsHeap, m_bump, 0x0c); DECOMP_OFFSET_ASSERT(TlsHeap, m_last, 0x14); }

extern "C" void __cdecl FUN_007a5ff0(void*, int, int, void*);

extern "C" void __cdecl FUN_007a6ab0(void*, int, int, void*);

namespace w30 { struct Obj10 { virtual void m_00(); virtual void m_04(); virtual void m_08(); virtual void m_0c(); virtual void m_10(int a, int b); virtual void m_14(); }; }

namespace w30 { struct __declspec(align(16)) Swap4 { s32 m_a, m_b, m_c, m_d; }; DECOMP_OFFSET_ASSERT(w30::Swap4, m_d, 0x0c); }


// Shared TLS / global-vector helpers (verified layout, SpinTires.exe).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" u32 g_W30_TlsIdx;
extern "C" u8 g_W30_GlobAlloc[];
namespace w30_a {
struct TlsVtable28;
struct TlsObj28 {
    TlsVtable28* m_vt;
    void* Set(short arg);
    void Notify(void* p, u16 w);
};
struct TlsVtable28 {
    u8 m_pad00[4];
    void* (__thiscall TlsObj28::*m_set)(short);
    void (__thiscall TlsObj28::*m_notify)(void*, u16);
};
DECOMP_OFFSET_ASSERT(TlsVtable28, m_set, 0x04);
DECOMP_OFFSET_ASSERT(TlsVtable28, m_notify, 0x08);
struct TlsContext28 { u8 m_pad00[0x2c]; TlsObj28* m_obj; };
DECOMP_OFFSET_ASSERT(TlsContext28, m_obj, 0x2c);
struct TlsVtbl4 { void* m_pad0; u8* (__stdcall *slot1)(u32 p); };
DECOMP_OFFSET_ASSERT(TlsVtbl4, slot1, 4);
struct TlsHolder4 { TlsVtbl4* m_vt; };
struct TlsBlock4 { u8 m_pad00[0x2c]; TlsHolder4* m_holder; };
DECOMP_OFFSET_ASSERT(TlsBlock4, m_holder, 0x2c);
struct GlobalAlloc28 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p, u32 size);
};
struct GlobVec28 { u8* m_first; int m_count; u32 m_cap; };
DECOMP_OFFSET_ASSERT(GlobVec28, m_count, 0x04);
DECOMP_OFFSET_ASSERT(GlobVec28, m_cap, 0x08);
inline void NotifyTls28(void* p) {
    TlsContext28* ctx = (TlsContext28*)TlsGetValue(g_W30_TlsIdx);
    TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
inline void SetTls28(u32 p) {
    TlsBlock4* b = (TlsBlock4*)TlsGetValue(g_W30_TlsIdx);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}
inline void ReleaseGlob4(GlobVec28* v) {
    v->m_count = 0;
    u32 cap = v->m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((GlobalAlloc28*)g_W30_GlobAlloc)->Free(v->m_first, (cap & 0x3fffffffu) * 4);
    }
    v->m_first = 0;
    v->m_cap = 0x80000000u;
}
} // namespace w30_a
// FUNCTION: SpinTires.exe 0x007a5010 _FUN_007a5010 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007a5010(u32 p) { w30_a::SetTls28(p); }
// FUNCTION: SpinTires.exe 0x007a60b0 _FUN_007a60b0 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007a60b0(u32 p) { w30_a::SetTls28(p); }
// FUNCTION: SpinTires.exe 0x007a6b40 _FUN_007a6b40 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007a6b40(u32 p) { w30_a::SetTls28(p); }
// FUNCTION: SpinTires.exe 0x007a8910 _FUN_007a8910 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007a8910(u32 p) { w30_a::SetTls28(p); }
// FUNCTION: SpinTires.exe 0x007a8940 _FUN_007a8940 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007a8940(u32 p) { w30_a::SetTls28(p); }
// FUNCTION: SpinTires.exe 0x007a8970 _FUN_007a8970 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007a8970(u32 p) { w30_a::SetTls28(p); }
// FUNCTION: SpinTires.exe 0x007a89a0 _FUN_007a89a0 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007a89a0(u32 p) { w30_a::SetTls28(p); }
// FUNCTION: SpinTires.exe 0x007a89d0 _FUN_007a89d0 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007a89d0(u32 p) { w30_a::SetTls28(p); }
// FUNCTION: SpinTires.exe 0x007a9180 _FUN_007a9180 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007a9180(u32 p) { w30_a::SetTls28(p); }
// FUNCTION: SpinTires.exe 0x007abef0 @FUN_007abef0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_007abef0(w30_a::GlobVec28* self) { w30_a::ReleaseGlob4(self); }
// FUNCTION: SpinTires.exe 0x007abf30 @FUN_007abf30@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_007abf30(w30_a::GlobVec28* self) { w30_a::ReleaseGlob4(self); }
// FUNCTION: SpinTires.exe 0x007ac010 @FUN_007ac010@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_007ac010(w30_a::GlobVec28* self) { w30_a::ReleaseGlob4(self); }
// FUNCTION: SpinTires.exe 0x007b4280 _FUN_007b4280 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007b4280(void* p) { w30_a::NotifyTls28(p); }
// FUNCTION: SpinTires.exe 0x007bb450 @FUN_007bb450@16 size=21
extern "C" void __fastcall FUN_007bb450(void* self, int, int a, int b) {
    ((w30::Obj10*)self)->m_10(a, b * 80);
}
// FUNCTION: SpinTires.exe 0x007bb530 _FUN_007bb530 size=77
extern "C" void __cdecl FUN_007bb530(w30::Swap4* a, w30::Swap4* b) {
    w30::Swap4 t = *a;
    *a = *b;
    *b = t;
}
// FUNCTION: SpinTires.exe 0x007bb910 _FUN_007bb910 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007bb910(void* p) { w30_a::NotifyTls28(p); }
// FUNCTION: SpinTires.exe 0x007bcb30 @FUN_007bcb30@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_007bcb30(w30_a::GlobVec28* self) { w30_a::ReleaseGlob4(self); }
// FUNCTION: SpinTires.exe 0x007bcb70 @FUN_007bcb70@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_007bcb70(w30_a::GlobVec28* self) { w30_a::ReleaseGlob4(self); }
// FUNCTION: SpinTires.exe 0x007bcbd0 @FUN_007bcbd0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_007bcbd0(w30_a::GlobVec28* self) { w30_a::ReleaseGlob4(self); }
// FUNCTION: SpinTires.exe 0x007a6110 _FUN_007a6110 size=32
// RELOC: 0x18 REL32 _FUN_007a5ff0
extern "C" void __cdecl FUN_007a6110(void* a, int n, void* c) {
    if (n > 1) FUN_007a5ff0(a, 0, n - 1, c);
}
// FUNCTION: SpinTires.exe 0x007a6ba0 _FUN_007a6ba0 size=32
// RELOC: 0x18 REL32 _FUN_007a6ab0
extern "C" void __cdecl FUN_007a6ba0(void* a, int n, void* c) {
    if (n > 1) FUN_007a6ab0(a, 0, n - 1, c);
}
// FUNCTION: SpinTires.exe 0x007b4900 _FUN_007b4900 size=69
// RELOC: 0x1 DIR32 _g_W30_AJ_TlsIdx
// RELOC: 0x40 REL32 ?Shrink@TlsHeap@exe_aj@@QAEXPAXI@Z
extern "C" void __cdecl FUN_007b4900(void* p, int count) {
    exe_aj::TlsHeap* h = (exe_aj::TlsHeap*) TlsGetValue(g_W30_AJ_TlsIdx);
    u32 n = (count * 16 + 0x7f) & ~0x7f;
    u32 a = (n + 0xf) & ~0xf;
    if ((s32) n > h->m_limit || (u32) p + a != h->m_bump || h->m_last == (u32) p) {
        h->Shrink(p, a);
        return;
    }
    h->m_bump = (u32) p;
}
// FUNCTION: SpinTires.exe 0x007b82e0 _FUN_007b82e0 size=69
// RELOC: 0x1 DIR32 _g_W30_AJ_TlsIdx
// RELOC: 0x40 REL32 ?Shrink@TlsHeap@exe_aj@@QAEXPAXI@Z
extern "C" void __cdecl FUN_007b82e0(void* p, int count) {
    exe_aj::TlsHeap* h = (exe_aj::TlsHeap*) TlsGetValue(g_W30_AJ_TlsIdx);
    u32 n = (count * 16 + 0x7f) & ~0x7f;
    u32 a = (n + 0xf) & ~0xf;
    if ((s32) n > h->m_limit || (u32) p + a != h->m_bump || h->m_last == (u32) p) {
        h->Shrink(p, a);
        return;
    }
    h->m_bump = (u32) p;
}

// --- W30C twin harvest ---

#include "exe/exe_o.h"
#include "exe/exe_r.h"
#include "exe/exe_s.h"
#include "exe/exe_al.h"
#include <string.h>

extern "C" u32 g_exe_r_alloc[];
namespace exe_o {
extern "C" void __stdcall FUN_005bf2e0(void*);
extern "C" void __fastcall FUN_00595340(void*);
extern "C" void __fastcall FUN_005953e0(void*);
extern "C" void __fastcall FUN_00595ad0(void*, int);
extern "C" void __fastcall FUN_00595ae0(void*, int);
struct ReleaseTail { void Method(); };
template <int Tag> struct GlobalRelease {
    void Go() {
        FUN_005bf2e0((void*)0x00c9d034);
        ((ReleaseTail*)this)->Method();
    }
};
template <int Tag> struct RefSlot {
    void* m_ptr;   // +0x00
    void Assign(void* p) {
        if (p) FUN_00595340(p);
        if (m_ptr) FUN_005953e0(m_ptr);
        m_ptr = p;
    }
};
template <int Tag> void __cdecl ClearPtrArray(void** data, int size) {
    for (int i = size - 1; i >= 0; --i) {
        void* p = data[i];
        if (p) {
            FUN_005953e0(p);
        }
        data[i] = 0;
    }
}
template <int Tag, int Scale> void TailSlot<Tag, Scale>::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = m_vt->m_dealloc;
    dealloc(this, p, count * Scale);
}
template <int Tag, int Scale> void TailSlot1<Tag, Scale>::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = m_vt->m_dealloc;
    dealloc(this, p, count * Scale);
}
template <int Tag> void PtrVecT<Tag>::Clear() {
    void** data = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        void* p = data[i];
        if (p) {
            FUN_005953e0(p);
        }
        data[i] = 0;
    }
    m_size = 0;
}
} // namespace exe_o
namespace exe_r {
template<int ELEM, int TAG> void RelVec<ELEM, TAG>::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((Alloc2*)g_exe_r_alloc)->Deallocate(m_first, (cap & 0x3fffffffu) * ELEM);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}
template<int ELEM, int TAG> u32* MakeRoomAlloc<ELEM, TAG>::MakeRoom(void* alloc) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(alloc, this, ELEM);
    }
    u32& n = m_count;
    u32* p = m_first + n * (ELEM / 4);
    ++n;
    return p;
}
template<int ELEM, int TAG> void PushCopyAlloc<ELEM, TAG>::Push(void* alloc, const u32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(alloc, this, ELEM);
    }
    u32* dst = m_first + m_count * (ELEM / 4);
    if (dst != 0) {
        memcpy(dst, src, ELEM);
    }
    ++m_count;
}
template<int ELEM, int TAG> void PushCopyGlobal<ELEM, TAG>::Push(const u32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, ELEM);
    }
    u32* dst = m_first + m_count * (ELEM / 4);
    if (dst != 0) {
        memcpy(dst, src, ELEM);
    }
    ++m_count;
}
template<int ELEM, int TAG> void Push2Alloc<ELEM, TAG>::Push(void* alloc, const u32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(alloc, this, ELEM);
    }
    u32* dst = m_first + m_count * (ELEM / 4);
    if (dst != 0) {
        dst[0] = src[0];
        dst[1] = src[1];
    }
    ++m_count;
}
template<int ELEM, int TAG> int ReserveExact<ELEM, TAG>::Reserve(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        return FUN_005973d0(g_exe_r_alloc, this, n, ELEM);
    }
    return 0;
}
template<int OFF, int WHICH, int TAG> u32* PoolGet<OFF, WHICH, TAG>::Get() {
    u32* holder = m_ptr;
    if (holder == 0 || ((u32*)((u8*)holder + OFF))[0] == 0) {
        holder = (u32*)PoolSource<WHICH>::Get();
    }
    if (holder != 0) {
        u32** link = (u32**)((u8*)holder + OFF);
        u32* node = *link;
        *link = (u32*)node[0];
        ((u32**)node)[(0x20 + (OFF - 0x600) / 0x20) / 4] = holder;
        ++*((s32*)((u8*)holder + OFF + 0xC));
        return node;
    }
    return 0;
}
} // namespace exe_r
// FUNCTION: SpinTires.exe 0x007b7f40 ?Go@?$TailSlot@$0HLHPEA@$07@exe_o@@QAEXPAXI@Z size=21
template struct exe_o::TailSlot<8093504, 8>;
// FUNCTION: SpinTires.exe 0x007b84f0 ?Release@?$RelVec@$07$0HLIEPA@@exe_r@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
template struct exe_r::RelVec<8, 8094960>;
// FUNCTION: SpinTires.exe 0x007b8530 ?Release@?$RelVec@$0BA@$0HLIFDA@@exe_r@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
template struct exe_r::RelVec<16, 8095024>;
// FUNCTION: SpinTires.exe 0x007b85b0 ?Release@?$RelVec@$07$0HLIFLA@@exe_r@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
template struct exe_r::RelVec<8, 8095152>;
// FUNCTION: SpinTires.exe 0x007b85f0 ?Release@?$RelVec@$0BA@$0HLIFPA@@exe_r@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
template struct exe_r::RelVec<16, 8095216>;
// FUNCTION: SpinTires.exe 0x007bb6c0 ?Release@?$RelVec@$0EA@$0HLLGMA@@exe_r@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
template struct exe_r::RelVec<64, 8107712>;
// FUNCTION: SpinTires.exe 0x007bb7c0 ?Release@?$RelVec@$0EA@$0HLLHMA@@exe_r@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
template struct exe_r::RelVec<64, 8107968>;
// FUNCTION: SpinTires.exe 0x007bb860 ?Release@?$RelVec@$0EA@$0HLLIGA@@exe_r@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
template struct exe_r::RelVec<64, 8108128>;
// FUNCTION: SpinTires.exe 0x007a5fc0 ?MakeRoom@?$MakeRoomAlloc@$07$0HKFPMA@@exe_r@@QAEPAIPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
template struct exe_r::MakeRoomAlloc<8, 8019904>;

// --- W30D twin harvest ---


#include "decomp_macros.h"
extern "C" int __cdecl FUN_005973d0(void* alloc, void* vec, u32 cap, u32 elemSize);
extern "C" void __fastcall FUN_00595340(void* p);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" u32 g_W30_TlsIdx_00CBA834;
namespace w30m {
struct TlsAllocVtbl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* p, u32 size);
};
struct TlsBlockHeader { u8 m_pad00[0x2c]; TlsAllocVtbl* m_heap; };
DECOMP_OFFSET_ASSERT(TlsBlockHeader, m_heap, 0x2c);
struct TlsBlock { u32 m_word0; u16 m_size; };
DECOMP_OFFSET_ASSERT(TlsBlock, m_size, 0x04);
struct DeallocVtblThis {
    void* m_slot0; void* m_slot1; void* m_slot2; void* m_slot3;
    void (__thiscall *m_dealloc)(void* self, void* p, u32 bytes);
};
DECOMP_OFFSET_ASSERT(DeallocVtblThis, m_dealloc, 0x10);

template <int Id, int ElemSize> struct GrowVec {
    void* m_data; s32 m_size; u32 m_cap;
    int Grow(void* alloc, int desired) {
        int cap = (int)(m_cap & 0x3fffffffu);
        if (cap < desired) {
            int next = cap * 2;
            if (desired >= next) next = desired;
            return FUN_005973d0(alloc, this, next, ElemSize);
        }
        return 0;
    }
};
template <int Id, int Alloc, int ElemSize> struct ResizeVec {
    void* m_data; s32 m_size; u32 m_cap;
    void Resize(int newSize) {
        int cap = (int)(m_cap & 0x3fffffffu);
        if (cap < newSize) {
            int next = cap * 2;
            if (newSize >= next) next = newSize;
            FUN_005973d0((void*)Alloc, this, next, ElemSize);
        }
        m_size = newSize;
    }
};
template <int Id, int ElemSize> struct ResizeWithVec {
    void* m_data; s32 m_size; u32 m_cap;
    void ResizeWith(void* alloc, int newSize) {
        int cap = (int)(m_cap & 0x3fffffffu);
        if (cap < newSize) {
            int next = cap * 2;
            if (newSize >= next) next = newSize;
            FUN_005973d0(alloc, this, next, ElemSize);
        }
        m_size = newSize;
    }
};
template <int Id, int ElemSize> struct EnsureVec {
    void* m_data; s32 m_size; u32 m_cap;
    int Ensure(void* alloc, int desired) {
        int cap = (int)(m_cap & 0x3fffffffu);
        if (cap < desired) return FUN_005973d0(alloc, this, desired, ElemSize);
        return 0;
    }
    int EnsureGlobal(int desired) {
        int cap = (int)(m_cap & 0x3fffffffu);
        if (cap < desired) return FUN_005973d0((void*)0x00c9d034, this, desired, ElemSize);
        return 0;
    }
};
template <int Id> struct AssignPtr {
    void* m_p;
    void* Assign(void* p) {
        if (p) FUN_00595340(p);
        m_p = p;
        return this;
    }
};
template <int Id, int Scale> struct TaggedBufVec {
    void* m_data; s32 m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc) {
        u32 cap = m_cap;
        m_size = 0;
        if ((cap & 0x80000000u) == 0) {
            DeallocVtblThis* vt = *(DeallocVtblThis**)alloc;
            void (__thiscall* dealloc)(void*, void*, u32) = vt->m_dealloc;
            dealloc(alloc, m_data, (cap & 0x3fffffffu) * Scale);
        }
        m_data = 0;
        m_cap = 0x80000000u;
    }
};
template <int Id> void __cdecl CopyPtrN(void* dst, int count, const void* src) {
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
template <int Id> struct FlagCtor {
    u32 m_word0;
    u16 m_size;    // +0x04
    void* Construct(bool freeBlock);
};
DECOMP_OFFSET_ASSERT(FlagCtor<0>, m_size, 0x04);
} // namespace w30m
// FUNCTION: SpinTires.exe 0x007b8330 ?ReleaseWithAlloc@?$TaggedBufVec@$0HLIDDA@$07@w30m@@QAEXPAX@Z size=60
template struct w30m::TaggedBufVec<8094512, 8>;
// FUNCTION: SpinTires.exe 0x007b83a0 ?ReleaseWithAlloc@?$TaggedBufVec@$0HLIDKA@$0BA@@w30m@@QAEXPAX@Z size=57
template struct w30m::TaggedBufVec<8094624, 16>;
// FUNCTION: SpinTires.exe 0x007b80c0 ?Grow@?$GrowVec@$0HLIAMA@$07@w30m@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct w30m::GrowVec<8093888, 8>;
// FUNCTION: SpinTires.exe 0x007bb5f0 ?Grow@?$GrowVec@$0HLLFPA@$0EA@@w30m@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct w30m::GrowVec<8107504, 64>;

// --- W30E twin harvest ---

#include "exe/exe_p.h"
#include "exe/exe_r.h"
#include "exe/exe_m.h"
#include "exe/exe_ah.h"
#include <string.h>
extern "C" void __cdecl FUN_00597460(void* alloc, void* vec, u32 elemSize);
extern "C" u32 g_EP_00C9D034;
extern "C" exe_ah::Allocator g_AH_Alloc;
extern "C" void __cdecl sub_00597460(const exe_m::Elem12*, void*, int);

namespace exe_an { struct Callee_5bf0f0 { int FUN_005bf0f0(int); }; }

namespace w30e {
template <int Id> struct Limit8 {
    u32 m_pad[2]; s32 m_8;
    bool* Check(bool* out, s32 a) {
        s32 r = ((exe_an::Callee_5bf0f0*)this)->FUN_005bf0f0(a);
        *out = (r <= m_8);
        return out;
    }
};
template <int Id> struct PushBack4 {
    s32* m_data; u32 m_count; u32 m_capacity;
    s32* Push(void* alloc) { return exe_p::PushBackPtr(&m_data, &m_count, &m_capacity, alloc, 4); }
};
template <int Id> struct PushAllocView28 {
    s32* m_data; u32 m_size; u32 m_cap;
    s32* Push(void* alloc, s32* item) {
        if (m_size == (m_cap & 0x3fffffff)) FUN_00597460(alloc, this, 4);
        s32* dst = &m_data[m_size];
        *dst = *item;
        m_size++;
        return dst;
    }
};
template <int Id> struct PushView28 {
    s32* m_data; u32 m_size; u32 m_cap;
    s32* Push4(s32* item) {
        if (m_size == (m_cap & 0x3fffffff)) FUN_00597460((void*)0x00c9d034, this, 4);
        s32* dst = &m_data[m_size];
        *dst = *item;
        m_size++;
        return dst;
    }
};
template <int Id> struct Vec12W {
    exe_m::Elem12* m_data; u32 m_size; u32 m_capacityAndFlags;
    exe_m::Elem12* push(const exe_m::Elem12& value) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) sub_00597460(&value, this, 0xc);
        exe_m::Elem12* result = &m_data[m_size];
        ++m_size;
        return result;
    }
};
template <int Id> struct Grow12W {
    u32 m_pad[2]; u32 m_cap;
    s32* Reserve(s32* dst, int n) {
        u32 cap = m_cap & 0x3fffffff;
        if ((int)cap < n) {
            u32 newCap = cap + cap;
            if (n >= (int)newCap) newCap = n;
            return (s32*)FUN_005973d0(dst, this, newCap, 12);
        }
        return 0;
    }
};
template <int Id> struct Vec8AW {
    exe_r::Elem8* m_first; u32 m_count; u32 m_cap;
    exe_r::Elem8* MakeRoom() {
        if (m_count == (m_cap & 0x3fffffffu)) FUN_00597460(g_exe_r_alloc, this, 8);
        return &m_first[m_count++];
    }
};
template <int Id> struct PushBack4GW {
    s32* m_data; u32 m_count; u32 m_capacity;
    s32* Push() { return exe_p::PushBackPtr(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 4); }
};
template <int Id> struct PushBack12GW {
    exe_p::Elem12* m_data; u32 m_count; u32 m_capacity;
    exe_p::Elem12* Push() { return exe_p::PushBackPtr(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 12); }
};
template <int Id> struct PushObjRel {
    u8* m_data; s32 m_count; u32 m8;
    void Rel() {
        m_count = 0;
        if (!(m8 & 0x80000000)) {
            void* data = m_data;
            exe_ah::Allocator* a = &g_AH_Alloc;
            u32 size = (m8 & 0x3fffffff) * 0x50;
            a->m_vptr->Free(a, data, size);
        }
        m_data = 0;
        m8 = 0x80000000;
    }
};
template <int Id> struct Flag10A {
    u8 m_pad[0x10]; s32 m_value;
    bool* NotZero(bool* out) const { *out = m_value != 0; return out; }
};
DECOMP_OFFSET_ASSERT(Flag10A<0>, m_value, 0x10);
template <int Id> struct SetU32 {
    u32 m_pad[2]; u32 m_8;
    void set(u32 v) { m_8 = v; }
};
DECOMP_OFFSET_ASSERT(SetU32<0>, m_8, 0x08);
template <int Id> struct NegFlag4 {
    s32 m_0; u32 m_flags;
    bool* CheckClear(bool* result) const { int v = m_flags & 0x80000000; *result = v == 0; return result; }
};
DECOMP_OFFSET_ASSERT(NegFlag4<0>, m_flags, 0x04);
template <int Id> struct Words3 { u32 m_v[3]; void CopyTo(u32* dst) { for (int i = 0; i != 3; ++i) dst[i] = m_v[i]; } };
} // namespace w30e
// FUNCTION: SpinTires.exe 0x007bb820 ?Rel@?$PushObjRel@$0HLLICA@@w30e@@QAEXXZ size=63
template struct w30e::PushObjRel<8108064>;
// FUNCTION: SpinTires.exe 0x007bb8a0 ?Rel@?$PushObjRel@$0HLLIKA@@w30e@@QAEXXZ size=63
template struct w30e::PushObjRel<8108192>;
// FUNCTION: SpinTires.exe 0x007a60e0 ?MakeRoom@?$Vec8AW@$0HKGAOA@@w30e@@QAEPAUElem8@exe_r@@XZ size=46
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::Vec8AW<8020192>;
// FUNCTION: SpinTires.exe 0x007a6a80 ?Push@?$PushBack4@$0HKGKIA@@w30e@@QAEPAHPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::PushBack4<8022656>;
// FUNCTION: SpinTires.exe 0x007a6b70 ?Push@?$PushBack4GW@$0HKGLHA@@w30e@@QAEPAHXZ size=46
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::PushBack4GW<8022896>;
// FUNCTION: SpinTires.exe 0x007abab0 ?Push@?$PushAllocView28@$0HKLKLA@@w30e@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::PushAllocView28<8043184>;
// FUNCTION: SpinTires.exe 0x007abb90 ?push@?$Vec12W@$0HKLLJA@@w30e@@QAEPAUElem12@exe_m@@ABU34@@Z size=51
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::Vec12W<8043408>;
// FUNCTION: SpinTires.exe 0x007abc70 ?Push4@?$PushView28@$0HKLMHA@@w30e@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::PushView28<8043632>;
// FUNCTION: SpinTires.exe 0x007abcb0 ?Push@?$PushBack12GW@$0HKLMLA@@w30e@@QAEPAUElem12@exe_p@@XZ size=49
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::PushBack12GW<8043696>;
// FUNCTION: SpinTires.exe 0x007bc9e0 ?Push@?$PushAllocView28@$0HLMJOA@@w30e@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::PushAllocView28<8112608>;
// FUNCTION: SpinTires.exe 0x007bca50 ?Push4@?$PushView28@$0HLMKFA@@w30e@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::PushView28<8112720>;

// --- W30F twin harvest ---
extern "C" void __fastcall FUN_00769080(void*);
extern "C" void __fastcall FUN_007ba560(void*);

namespace w30f_a {
struct TlsVtable28;
struct TlsObj28 { TlsVtable28* m_vt; void* Set(short); void Notify(void*, u16); };
struct TlsVtable28 {
    u8 m_pad00[4];
    void* (__thiscall TlsObj28::*m_set)(short);
    void (__thiscall TlsObj28::*m_notify)(void*, u16);
};
struct TlsContext28 { u8 m_pad00[0x2c]; TlsObj28* m_obj; };
DECOMP_OFFSET_ASSERT(TlsContext28, m_obj, 0x2c);
inline void NotifyTls28(void* p) {
    TlsContext28* ctx = (TlsContext28*)TlsGetValue(g_W30_TlsIdx);
    TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
}

#include "exe/exe_m.h"
#include "exe/exe_ap.h"
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" u32 g_EM_TlsIndex;
namespace w30f {
template <int Id> void __cdecl tlsCall(int arg) {
    exe_m::TlsDispatch* obj = (exe_m::TlsDispatch*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot1(arg);
}
template <int Id> void __cdecl guardCall(void* p, int arg);
template <int Id> struct FlagCtor28 {
    void* m_vt; u16 m_size;
    void* Construct(bool freeBlock);
};
} // namespace w30f
// FUNCTION: SpinTires.exe 0x007a7500 ??$tlsCall@$0HKHFAA@@w30f@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void __cdecl w30f::tlsCall<8025344>(int);
// FUNCTION: SpinTires.exe 0x007a7550 ??$tlsCall@$0HKHFFA@@w30f@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void __cdecl w30f::tlsCall<8025424>(int);
// FUNCTION: SpinTires.exe 0x007a7590 ??$tlsCall@$0HKHFJA@@w30f@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void __cdecl w30f::tlsCall<8025488>(int);
// FUNCTION: SpinTires.exe 0x007a75d0 ??$tlsCall@$0HKHFNA@@w30f@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void __cdecl w30f::tlsCall<8025552>(int);
// FUNCTION: SpinTires.exe 0x007a7610 ??$tlsCall@$0HKHGBA@@w30f@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void __cdecl w30f::tlsCall<8025616>(int);
// FUNCTION: SpinTires.exe 0x007b7fa0 ??$tlsCall@$0HLHPKA@@w30f@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void __cdecl w30f::tlsCall<8093600>(int);
// FUNCTION: SpinTires.exe 0x007b7fc0 ??$tlsCall@$0HLHPMA@@w30f@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void __cdecl w30f::tlsCall<8093632>(int);
// FUNCTION: SpinTires.exe 0x007b7fe0 ??$tlsCall@$0HLHPOA@@w30f@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void __cdecl w30f::tlsCall<8093664>(int);
// FUNCTION: SpinTires.exe 0x007bb940 ?Construct@?$FlagCtor28@$0HLLJEA@@w30f@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_007ba560@4
// RELOC: 0x10 DIR32 _g_W30_TlsIdx
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template <> void* w30f::FlagCtor28<8108352>::Construct(bool freeBlock) { FUN_007ba560(this); if (freeBlock & 1) w30f_a::NotifyTls28(this); return this; }
// FUNCTION: SpinTires.exe 0x007beed0 ?Construct@?$FlagCtor28@$0HLOONA@@w30f@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_00769080@4
// RELOC: 0x10 DIR32 _g_W30_TlsIdx
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template <> void* w30f::FlagCtor28<8122064>::Construct(bool freeBlock) { FUN_00769080(this); if (freeBlock & 1) w30f_a::NotifyTls28(this); return this; }

// --- W30G twin harvest ---


#include "exe/exe_s.h"
namespace exe_ao { struct CallBase { virtual void V0(); virtual void V1(); virtual void V2(); virtual s32 V3(s32*); }; }
namespace exe_an { struct ChainTarget_008ef9b0 { void Call_008ef9b0(int a, int b); }; }
namespace w30g {
struct DeallocVtbl28 { u8 m_pad[0x10]; void (__thiscall* m_dealloc)(void*, void*, u32); };
DECOMP_OFFSET_ASSERT(DeallocVtbl28, m_dealloc, 0x10);
struct S_BufAlloc { virtual void Pad0() {} virtual void Pad1() {} virtual void Pad2() {} virtual void* Alloc(int* bytes) = 0; virtual void Free(void* p, u32 bytes) = 0; };
struct S_BufAllocObj { void* m_vtbl; };
template <int Id> struct BufVec28W {
    void* m_data; u32 m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc) {
        u32 cap = m_cap;
        m_size = 0;
        if ((cap & 0x80000000u) == 0) {
            DeallocVtbl28* vt = *(DeallocVtbl28**)alloc;
            vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
        }
        m_data = 0;
        m_cap = 0x80000000u;
    }
};
template <int Id> struct Swap3W {
    u32 m_a, m_b, m_c;
    void Swap(Swap3W* other) {
        u32 t = m_a; m_a = other->m_a; other->m_a = t;
        t = m_b; m_b = other->m_b; other->m_b = t;
        t = m_c; m_c = other->m_c; other->m_c = t;
    }
};
template <int Id> struct WrapEC06W {
    void* m_vt;
    s32 Run(s32* io) {
        s32 v = *io * 16;
        s32 r = ((exe_ao::CallBase*)this)->V3(&v);
        *io = v / 16;
        return r;
    }
};
extern "C" S_BufAllocObj g_S_Allocator_c9d034;
template <int Id> struct BufReleaseGW {
    void* m_ptr; int m_unused; u32 m_size;
    void Release() {
        m_unused = 0;
        if ((m_size & 0x80000000u) == 0) {
            ((S_BufAlloc*)&g_S_Allocator_c9d034)->Free(m_ptr, (m_size & 0x3fffffff) * 24);
        }
        m_ptr = 0;
        m_size = 0x80000000;
    }
};
template <int Id> void __fastcall DrainPair(void* self) {
    W30_DRAIN1(self);
    W30_DRAIN2(self);
}
template <int Id> struct ChainW {
    void* m_vt;
    ChainW* Fwd(s32 a, s32 b) { ((exe_an::ChainTarget_008ef9b0*)this)->Call_008ef9b0(a, b); return this; }
};
} // namespace w30g
// FUNCTION: SpinTires.exe 0x007abcf0 ?ReleaseWithAlloc@?$BufVec28W@$0HKLMPA@@w30g@@QAEXPAX@Z size=58
template struct w30g::BufVec28W<8043760>;
// FUNCTION: SpinTires.exe 0x007bca90 ?ReleaseWithAlloc@?$BufVec28W@$0HLMKJA@@w30g@@QAEXPAX@Z size=58
template struct w30g::BufVec28W<8112784>;

// --- W30H twin harvest ---

#include "exe/exe_p.h"
#include "exe/exe_m.h"
#include "exe/exe_ah.h"
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" void __fastcall FUN_005953e0(void* p);
extern "C" u32 g_ExeAf_TlsIndex;
extern "C" u32 g_AN_Allocc9d034;
extern "C" u32 g_exe_00bece58;
extern "C" u32 g_TlsIdx_00CBA834;

namespace w30h {
template <int Id> void __cdecl SwapA(s32* a, s32* b) { s32 t = *a; *a = *b; *b = t; }
template <int Id> struct ReleaseHandleH { void* m_p; };
template <int Id> void __cdecl ReleaseHandle(ReleaseHandleH<Id>* h) {
    if (h->m_p) FUN_005953e0(h->m_p);
    h->m_p = 0;
}
template <int Id> struct GrowObjH {
    u8 m_pad[8]; u32 m8;
    u32* Grow_ff0(u32* ctx, int n) {
        if ((int)(m8 & 0x3fffffff) < n) return (u32*)FUN_005973d0(ctx, this, n, 0x40);
        return 0;
    }
    u32* Grow_d370(int n) {
        if ((int)(m8 & 0x3fffffff) < n) return (u32*)FUN_005973d0(&g_AH_Alloc, this, n, 0x40);
        return 0;
    }
};
template <int Id> struct PushObjH {
    u8* m_data; s32 m_count; u32 m8;
    u8* Push_4d0(u32* ctx) {
        if (m_count == (int)(m8 & 0x3fffffff)) FUN_00597460(ctx, this, 0x2);
        u8* p = m_data + m_count * 0x2;
        m_count++;
        return p;
    }
    u8* Push_d860() {
        if (m_count == (int)(m8 & 0x3fffffff)) FUN_00597460(&g_AH_Alloc, this, 0x2);
        u8* p = m_data + m_count * 0x2;
        m_count++;
        return p;
    }
};
template <int Id> void __cdecl tlsCallK(void* p) {
    if (p != 0) {
        exe_m::TlsDispatch2* obj = (exe_m::TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2((exe_m::SomeObj*)p, 0x10);
    }
}
template <int Id> struct VtFlagCtor28H {
    void* m_vt; u16 m_size;
    void* ConstructVt(bool freeBlock) {
        bool doFree = (freeBlock & 1) != 0;
        m_vt = &g_exe_00bece58;
        if (doFree) w30h::NotifyTls(this);
        return this;
    }
};
struct TlsVtable28;
struct TlsObj28 { TlsVtable28* m_vt; void* Set(short); void Notify(void*, u16); };
struct TlsVtable28 {
    u8 m_pad00[4];
    void* (__thiscall TlsObj28::*m_set)(short);
    void (__thiscall TlsObj28::*m_notify)(void*, u16);
};
struct TlsContext28 { u8 m_pad00[0x2c]; TlsObj28* m_obj; };
DECOMP_OFFSET_ASSERT(TlsContext28, m_obj, 0x2c);
inline void NotifyTls(void* p) {
    TlsContext28* ctx = (TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
} // namespace w30h
// FUNCTION: SpinTires.exe 0x007b4310 ?ConstructVt@?$VtFlagCtor28H@$0HLEDBA@@w30h@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
template struct w30h::VtFlagCtor28H<8078096>;

// --- W30K twin harvest ---

#include "decomp_macros.h"
#include "exe/exe_p.h"
extern "C" void __fastcall FUN_005b8100(void* p);
extern "C" u32 g_S_Vtbl_bece58[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" u32 g_W_cba834;
namespace w30k {
template <int Id, int Stride> struct RemoveAtN {
    int* m_first; int m_count;
    void RemoveAt(int index) {
        --m_count;
        if (m_count != index) {
            int* q = m_first + m_count * Stride;
            int* p = m_first + index * Stride;
            for (int i = 0; i != Stride; ++i) p[i] = q[i];
        }
    }
};
struct InnerB340 { void F() { FUN_005b8100(this); } };
template <int Id> struct B340 {
    u32 m_vtbl; u8 m_pad[4]; InnerB340 m_in;
    void F() { m_in.F(); m_vtbl = (u32)g_S_Vtbl_bece58; }
};
template <int Id> struct PushCopy8 {
    exe_p::Elem8* m_data; u32 m_count; u32 m_capacity;
    void Push(const exe_p::Elem8* src) {
        exe_p::PushBackCopy(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 8, src, true);
    }
};
struct VtSlot4Base { virtual void P0(); virtual void P1(); virtual void P2(); virtual void P3(); virtual void Call(u32 pad, u32 index); };
template <int Id> struct VtSlot4 : VtSlot4Base { void Call28(u32 pad, u32 index) { Call(pad, index * 0x28); } };
struct WAlloc { virtual void m0(); virtual void m1(); virtual void m2(void* obj, unsigned short size); };
struct WHeapMgr { char m_pad00[0x2c]; WAlloc* m_alloc; };
DECOMP_OFFSET_ASSERT(WHeapMgr, m_alloc, 0x2c);
} // namespace w30k
template <int Id> void __cdecl W_TLS_RELEASE_CONST_K(void* p) {
    if (p) {
        w30k::WHeapMgr* heap = static_cast<w30k::WHeapMgr*>(TlsGetValue(g_W_cba834));
        heap->m_alloc->m2(p, 0x30);
    }
}
// FUNCTION: SpinTires.exe 0x007a5f80 ?RemoveAt@?$RemoveAtN@$0HKFPIA@$01@w30k@@QAEXH@Z size=49
template struct w30k::RemoveAtN<8019840, 2>;
// FUNCTION: SpinTires.exe 0x007b44f0 ??$W_TLS_RELEASE_CONST_K@$0HLEEPA@@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_W_cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void __cdecl W_TLS_RELEASE_CONST_K<8078576>(void*);

// --- Wave 30 skipped candidates (documented walls) ---
// 0x007b8570 (63B), 0x007b8630 (63B): template 0x008c52f0 is not a 100%-MATCH
//   annotated function in any unit (referent wall: no verified template body).
// 0x007b87f0 (141B), 0x0093f4e0 (141B): Span5::Release (template 0x00871280)
//   requires the exe_aj TlsHeap/Allocator family; inline/call-set wall, not
//   reconstructed in this unit (first differing instruction not measured).
// 0x007bb5b0 (57B): EXEQ_VEC_RELEASE_DEF(64) (template 0x00616a10), macro
//   family not replicated here (inline/call-set wall).
// 0x007bb700 (60B): DEF_ARRAY_RELEASE(80) (template 0x007cbd20), macro family
//   not replicated here (inline/call-set wall).

// === WAVE 31 EXACT-TWIN HARVEST (exe_ad) ===
extern "C" unsigned long _g_AS_TlsIndex;   // SpinTires.exe 0x00cba834
extern "C" unsigned long g_AcTlsIndex;      // SpinTires.exe 0x00cba834

namespace w31_ad {
struct AsAllocVtbl {
    u8 m_pad00[0x08];
    void (__thiscall *m_release)(void*, void*, u32);
};
DECOMP_OFFSET_ASSERT(AsAllocVtbl, m_release, 0x08);
struct AsAllocObj { AsAllocVtbl* m_vtable; };
struct AsHeapHeader { u8 m_pad00[0x2c]; AsAllocObj* m_alloc; };
DECOMP_OFFSET_ASSERT(AsHeapHeader, m_alloc, 0x2c);
inline void TlsReleaseAs(void* p, u32 size) {
    if (p) {
        AsHeapHeader* heap = (AsHeapHeader*)TlsGetValue(_g_AS_TlsIndex);
        AsAllocObj* alloc = heap->m_alloc;
        alloc->m_vtable->m_release(alloc, p, size);
    }
}
struct AcTlsRegion27 {
    u8 m_pad00[8];
    s32 m_08;
    u32 m_0c;
    u8 m_pad10[4];
    u32 m_14;
    void Grow2(u32 first, u32 aligned);
};
DECOMP_OFFSET_ASSERT(AcTlsRegion27, m_08, 0x08);
DECOMP_OFFSET_ASSERT(AcTlsRegion27, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(AcTlsRegion27, m_14, 0x14);
struct Span5_007b8780 {
    void* m_data;
    u32 m_04;
    s32 m_size;
    void* m_0C;
    u32 m_cap;
    Span5_007b8780* Init(u32 count);
};
DECOMP_SIZE_ASSERT(Span5_007b8780, 0x14);
} // namespace w31_ad

// FUNCTION: SpinTires.exe 0x007b44c0 _FUN_007b44c0 size=39
// RELOC: 0xa DIR32 __g_AS_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007b44c0(void* p) { w31_ad::TlsReleaseAs(p, 0x80); }

// FUNCTION: SpinTires.exe 0x007b8250 _FUN_007b8250 size=70
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x41 REL32 ?Grow2@AcTlsRegion27@w31_ad@@QAEXII@Z
extern "C" void __cdecl FUN_007b8250(u32 a, u32 b) {
    w31_ad::AcTlsRegion27* t = (w31_ad::AcTlsRegion27*)TlsGetValue(g_AcTlsIndex);
    u32 delta = ((b * 8) + 0x7f) & ~0x7fu;
    u32 aligned = (delta + 0xf) & ~0xfu;
    if ((s32)delta > t->m_08 || aligned + a != t->m_0c || t->m_14 == a) {
        t->Grow2(a, aligned);
    } else {
        t->m_0c = a;
    }
}

// FUNCTION: SpinTires.exe 0x007b8780 ?Init@Span5_007b8780@w31_ad@@QAEPAU12@I@Z size=106
// RELOC: 0x1e DIR32 _g_W30_AJ_TlsIdx
// RELOC: 0x50 REL32 ?Allocate@TlsHeap@exe_aj@@QAEPAXI@Z
w31_ad::Span5_007b8780* w31_ad::Span5_007b8780::Init(u32 count) {
    m_data = 0;
    m_04 = 0;
    m_size = 0x80000000;
    m_cap = count;
    void* p = 0;
    if (count != 0) {
        exe_aj::TlsHeap* h = (exe_aj::TlsHeap*) TlsGetValue(g_W30_AJ_TlsIdx);
        u32 n = (count * 16 + 0x7f) & ~0x7f;
        u8* old = (u8*) h->m_bump;
        u8* end = old + n;
        if ((s32) n > h->m_limit || (u32) end > h->m_end) {
            p = h->Allocate(n);
        } else {
            h->m_bump = (u32) end;
            p = old;
        }
    }
    m_size = count | 0x80000000;
    m_data = p;
    m_0C = p;
    return this;
}

// Reciprocal square root (30 B); callee resolved to _CIsqrt (0x008bab04).
// FUNCTION: SpinTires.exe 0x007bf3e0 ?rsqrtA@@YAMM@Z size=30
// RELOC: 0x05 REL32 _CIsqrt
float __cdecl rsqrtA(float x) {
    return 1.0f / sqrt(x);
}

// TLS dispatch with shifted flags / constant tag.
// FUNCTION: SpinTires.exe 0x007b3240 _FUN_007b3240 size=36
// RELOC: 0x01 DIR32 g_EM_TlsIndex
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007b3240(exe_m::SomeObj* p, int flags) { w38::tlsShiftA<4>(p, flags); }
// FUNCTION: SpinTires.exe 0x007b4490 _FUN_007b4490 size=39
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007b4490(exe_m::SomeObj* p) { w38::tlsCallQ<0x1000, 0x2c>(p); }

// TLS allocator release (33 B).
// FUNCTION: SpinTires.exe 0x007abb20 _FUN_007abb20 size=33
// RELOC: 0x01 DIR32 _g_O_TlsIndex
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007abb20(void* a, void* b) { W38_TlsRelease<0x34, 0x10>(a, b); }

// Wave 39: PushBackPtr twin of exe_ak 0x00894fa0 (49 B).
struct AdElem50 { u8 m_a[0x50]; };
struct AdPush50 {
    AdElem50* m_data;   // +0x00
    u32 m_count;        // +0x04
    u32 m_capacity;     // +0x08
    AdElem50* Push();
};
DECOMP_OFFSET_ASSERT(AdPush50, m_capacity, 0x08);
extern "C" u32 g_AK_Alloc_c9d034;
// FUNCTION: SpinTires.exe 0x007bb740 ?Push@AdPush50@@QAEPAUAdElem50@@XZ size=49
// RELOC: 0x14 DIR32 _g_AK_Alloc_c9d034
// RELOC: 0x19 REL32 FUN_00597460
AdElem50* AdPush50::Push() {
    if (m_count == (m_capacity & 0x3fffffffu)) {
        FUN_00597460(&g_AK_Alloc_c9d034, &m_data, sizeof(AdElem50));
    }
    return m_data + m_count++;
}
