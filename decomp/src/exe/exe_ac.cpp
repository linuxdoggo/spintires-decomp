#include "exe/exe_ac.h"

#include <math.h>

// ---------------------------------------------------------------------------
// Referenced globals (exe address pinned by the // RELOC: annotations below;
// SpinTires.exe has no .reloc section so data references need explicit DIR32
// relocation lines). These are vtable pointers stored by the initializers.
// ---------------------------------------------------------------------------
extern "C" u32 g_AcVtblA;  // SpinTires.exe 0x00BFDBE0
extern "C" u32 g_AcVtblB;  // SpinTires.exe 0x00C0585C
extern "C" u32 g_AcVtblC;  // SpinTires.exe 0x00C0586C
extern "C" u32 g_AcVtblD;  // SpinTires.exe 0x00C058DC
extern "C" u32 g_AcVtblE;  // SpinTires.exe 0x00C02BBC
extern "C" u32 g_AcVtblF;  // SpinTires.exe 0x00C05750
extern "C" u32 g_AcVtblG;  // SpinTires.exe 0x00C05800
extern "C" u32 g_AcVtblH;  // SpinTires.exe 0x00C02CB0
extern "C" u32 g_AcVtblI;  // SpinTires.exe 0x00BFDB80
extern "C" u32 g_AcVtblJ;  // SpinTires.exe 0x00BECE58
extern "C" u32 g_AcVtblK;  // SpinTires.exe 0x00C0559C
extern "C" u32 g_AcVtblL;  // SpinTires.exe 0x00C02C0C
extern "C" u32 g_AcVtblM;  // SpinTires.exe 0x00C05638
extern "C" u32 g_AcVtblN;  // SpinTires.exe 0x00C05648
extern "C" void Fn783ab0();  // SpinTires.exe 0x00783AB0
extern "C" u32 g_AcVtblO;   // SpinTires.exe 0x00C05818
extern "C" float g_AcFltA;  // SpinTires.exe 0x00C05830
extern "C" float g_AcFltB;  // SpinTires.exe 0x00C0582C

namespace exe_ac {

// ---------------------------------------------------------------------------
// Clear family: store 0 into the field at +0x04.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00785d30 ?Clear@Clear4A@exe_ac@@QAEXXZ size=8
void Clear4A::Clear() {
    m_04 = 0;
}

// FUNCTION: SpinTires.exe 0x00785d50 ?Clear@Clear4B@exe_ac@@QAEXXZ size=8
void Clear4B::Clear() {
    m_04 = 0;
}

// FUNCTION: SpinTires.exe 0x0079ce30 ?Clear@Clear4C@exe_ac@@QAEXXZ size=8
void Clear4C::Clear() {
    m_04 = 0;
}

// FUNCTION: SpinTires.exe 0x0079ce40 ?Clear@Clear4D@exe_ac@@QAEXXZ size=8
void Clear4D::Clear() {
    m_04 = 0;
}

// FUNCTION: SpinTires.exe 0x0079d900 ?Clear@Clear4E@exe_ac@@QAEXXZ size=8
void Clear4E::Clear() {
    m_04 = 0;
}

// ---------------------------------------------------------------------------
// Set word family: store the argument at +0x00.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00789690 ?Set@SetWordA@exe_ac@@QAEXH@Z size=9
void SetWordA::Set(s32 value) {
    m_00 = value;
}

// FUNCTION: SpinTires.exe 0x0078a960 ?Set@SetWordB@exe_ac@@QAEXH@Z size=9
void SetWordB::Set(s32 value) {
    m_00 = value;
}

// FUNCTION: SpinTires.exe 0x0078a990 ?Set@SetWordC@exe_ac@@QAEXH@Z size=9
void SetWordC::Set(s32 value) {
    m_00 = value;
}

// FUNCTION: SpinTires.exe 0x0078a9c0 ?Set@SetWordD@exe_ac@@QAEXH@Z size=9
void SetWordD::Set(s32 value) {
    m_00 = value;
}

// FUNCTION: SpinTires.exe 0x00797a00 ?Set@SetWordE@exe_ac@@QAEXH@Z size=9
void SetWordE::Set(s32 value) {
    m_00 = value;
}

// FUNCTION: SpinTires.exe 0x00797a30 ?Set@SetWordF@exe_ac@@QAEXH@Z size=9
void SetWordF::Set(s32 value) {
    m_00 = value;
}

// FUNCTION: SpinTires.exe 0x0079cbc0 ?Set@SetWordG@exe_ac@@QAEXH@Z size=9
void SetWordG::Set(s32 value) {
    m_00 = value;
}

// FUNCTION: SpinTires.exe 0x0079cbd0 ?Set@SetWordH@exe_ac@@QAEXH@Z size=9
void SetWordH::Set(s32 value) {
    m_00 = value;
}

// ---------------------------------------------------------------------------
// Flags family: (field at +0x08) & 0x3fffffff.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00785aa0 ?Get@FlagsA@exe_ac@@QBEHXZ size=9
s32 FlagsA::Get() const {
    return m_08 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00785ac0 ?Get@FlagsB@exe_ac@@QBEHXZ size=9
s32 FlagsB::Get() const {
    return m_08 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0079cc60 ?Get@FlagsC@exe_ac@@QBEHXZ size=9
s32 FlagsC::Get() const {
    return m_08 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0079ccb0 ?Get@FlagsD@exe_ac@@QBEHXZ size=9
s32 FlagsD::Get() const {
    return m_08 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0079d840 ?Get@FlagsE@exe_ac@@QBEHXZ size=9
s32 FlagsE::Get() const {
    return m_08 & 0x3fffffff;
}

// ---------------------------------------------------------------------------
// Byte setters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00781cc0 ?Set@SetByteA@exe_ac@@QAEXC@Z size=9
void SetByteA::Set(s8 value) {
    m_00 = value;
}

// FUNCTION: SpinTires.exe 0x00782550 ?Set@SetByteB@exe_ac@@QAEXC@Z size=9
void SetByteB::Set(s8 value) {
    m_00 = value;
}

// FUNCTION: SpinTires.exe 0x00782540 ?Set@FluentByteA@exe_ac@@QAEAAU12@C@Z size=11
FluentByteA& FluentByteA::Set(s8 value) {
    m_00 = value;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00789540 ?Set@FluentByteB@exe_ac@@QAEAAU12@C@Z size=11
FluentByteB& FluentByteB::Set(s8 value) {
    m_00 = value;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00787d20 ?Set@FluentWordA@exe_ac@@QAEAAU12@H@Z size=11
FluentWordA& FluentWordA::Set(s32 value) {
    m_00 = value;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0079e9c0 ?Set@FluentWordB@exe_ac@@QAEAAU12@H@Z size=11
FluentWordB& FluentWordB::Set(s32 value) {
    m_00 = value;
    return *this;
}

// ---------------------------------------------------------------------------
// Element accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007864a0 ?At@At4A@exe_ac@@QAEAAHH@Z size=12
s32& At4A::At(s32 index) {
    return m_data[index];
}

// FUNCTION: SpinTires.exe 0x00789e40 ?At@At4B@exe_ac@@QAEAAHH@Z size=12
s32& At4B::At(s32 index) {
    return m_data[index];
}

// FUNCTION: SpinTires.exe 0x0078eda0 ?At@At4C@exe_ac@@QAEAAHH@Z size=12
s32& At4C::At(s32 index) {
    return m_data[index];
}

// FUNCTION: SpinTires.exe 0x0078ef20 ?At@At4D@exe_ac@@QAEAAHH@Z size=12
s32& At4D::At(s32 index) {
    return m_data[index];
}

// FUNCTION: SpinTires.exe 0x00785a10 ?At@At16A@exe_ac@@QAEPAEH@Z size=12
u8* At16A::At(s32 index) {
    return m_data + index * 16;
}

// FUNCTION: SpinTires.exe 0x00798c80 ?At@At16B@exe_ac@@QAEPAEH@Z size=12
u8* At16B::At(s32 index) {
    return m_data + index * 16;
}

// FUNCTION: SpinTires.exe 0x00785980 ?At@At32A@exe_ac@@QAEPAEH@Z size=12
u8* At32A::At(s32 index) {
    return m_data + index * 32;
}

// FUNCTION: SpinTires.exe 0x0079cc20 ?At@At32B@exe_ac@@QAEPAEH@Z size=12
u8* At32B::At(s32 index) {
    return m_data + index * 32;
}

// ---------------------------------------------------------------------------
// Pointer range constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00785950 ??0RangeA@exe_ac@@QAE@XZ size=23
RangeA::RangeA() : m_begin(0), m_end(0), m_capacity(0x80000000) {}

// FUNCTION: SpinTires.exe 0x007859e0 ??0RangeB@exe_ac@@QAE@XZ size=23
RangeB::RangeB() : m_begin(0), m_end(0), m_capacity(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00785cf0 ??0RangeC@exe_ac@@QAE@XZ size=23
RangeC::RangeC() : m_begin(0), m_end(0), m_capacity(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00785d10 ??0RangeD@exe_ac@@QAE@XZ size=23
RangeD::RangeD() : m_begin(0), m_end(0), m_capacity(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0078fa80 ??0RangeE@exe_ac@@QAE@XZ size=23
RangeE::RangeE() : m_begin(0), m_end(0), m_capacity(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0078fd00 ??0RangeF@exe_ac@@QAE@XZ size=23
RangeF::RangeF() : m_begin(0), m_end(0), m_capacity(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00798bd0 ??0RangeG@exe_ac@@QAE@XZ size=23
RangeG::RangeG() : m_begin(0), m_end(0), m_capacity(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00798c60 ??0RangeH@exe_ac@@QAE@XZ size=23
RangeH::RangeH() : m_begin(0), m_end(0), m_capacity(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00798fc0 ??0RangeI@exe_ac@@QAE@XZ size=23
RangeI::RangeI() : m_begin(0), m_end(0), m_capacity(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00798fe0 ??0RangeJ@exe_ac@@QAE@XZ size=23
RangeJ::RangeJ() : m_begin(0), m_end(0), m_capacity(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0079cbf0 ??0RangeK@exe_ac@@QAE@XZ size=23
RangeK::RangeK() : m_begin(0), m_end(0), m_capacity(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0079cd70 ??0RangeL@exe_ac@@QAE@XZ size=23
RangeL::RangeL() : m_begin(0), m_end(0), m_capacity(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0079d7f0 ??0RangeM@exe_ac@@QAE@XZ size=23
RangeM::RangeM() : m_begin(0), m_end(0), m_capacity(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0079d890 ??0RangeN@exe_ac@@QAE@XZ size=23
RangeN::RangeN() : m_begin(0), m_end(0), m_capacity(0x80000000) {}

// ---------------------------------------------------------------------------
// Delta family: field at +0x04 minus the argument.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00785d40 ?Sub@Delta4A@exe_ac@@QAEXH@Z size=10
void Delta4A::Sub(s32 value) {
    m_04 -= value;
}

// FUNCTION: SpinTires.exe 0x007918f0 ?Sub@Delta4B@exe_ac@@QAEXH@Z size=10
void Delta4B::Sub(s32 value) {
    m_04 -= value;
}

// ---------------------------------------------------------------------------
// Integer add helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007820e0 ?AddA@exe_ac@@YAHHH@Z size=11
int AddA(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00785c60 ?AddB@exe_ac@@YAHHH@Z size=11
int AddB(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00789570 ?AddC@exe_ac@@YAHHH@Z size=11
int AddC(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x007896e0 ?AddD@exe_ac@@YAHHH@Z size=11
int AddD(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x0078a950 ?AddE@exe_ac@@YAHHH@Z size=11
int AddE(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x0079cc40 ?AddF@exe_ac@@YAHHH@Z size=11
int AddF(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x0079cd00 ?AddG@exe_ac@@YAHHH@Z size=11
int AddG(int a, int b) {
    return a + b;
}

// ---------------------------------------------------------------------------
// 16-bit field getters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00788310 ?Get@WordA6@exe_ac@@QBEGXZ size=8
u16 WordA6::Get() const {
    return m_a6;
}

// FUNCTION: SpinTires.exe 0x0078f1a0 ?Get@Word20C@exe_ac@@QBEIXZ size=8
u32 Word20C::Get() const {
    return m_20c;
}

// ---------------------------------------------------------------------------
// Strided end pointer.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00798cb0 ?End@Stride16A@exe_ac@@QBEPAEXZ size=9
u8* Stride16A::End() const {
    return m_data + m_count * 16;
}

// ---------------------------------------------------------------------------
// First field plus argument.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0078ef00 ?Sum@PairA@exe_ac@@QBEHH@Z size=9
s32 PairA::Sum(s32 value) const {
    return m_00 + value;
}

// ---------------------------------------------------------------------------
// Vtable-store initializers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00798280 ?Init@VtA@exe_ac@@QAEPAU12@XZ size=9
// RELOC: 0x04 DIR32 _g_AcVtblA
VtA* VtA::Init() {
    VtA* p = this;
    p->m_vtbl = &g_AcVtblA;
    return p;
}

// FUNCTION: SpinTires.exe 0x00799e50 ?Init@VtB@exe_ac@@QAEPAU12@XZ size=9
// RELOC: 0x04 DIR32 _g_AcVtblB
VtB* VtB::Init() {
    VtB* p = this;
    p->m_vtbl = &g_AcVtblB;
    return p;
}

// FUNCTION: SpinTires.exe 0x00799e40 ?Init@VtC@exe_ac@@QAEPAU12@XZ size=9
// RELOC: 0x04 DIR32 _g_AcVtblC
VtC* VtC::Init() {
    VtC* p = this;
    p->m_vtbl = &g_AcVtblC;
    return p;
}

// FUNCTION: SpinTires.exe 0x0079cd50 ?Init@VtD@exe_ac@@QAEPAU12@H@Z size=11
// RELOC: 0x04 DIR32 _g_AcVtblD
VtD* VtD::Init(s32 arg) {
    VtD* p = this;
    p->m_vtbl = &g_AcVtblD;
    return p;
}

// ---------------------------------------------------------------------------
// Float setters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007999b0 ?Set@FloatAt14@exe_ac@@QAEXM@Z size=10
void FloatAt14::Set(float value) {
    m_14 = value;
}

// FUNCTION: SpinTires.exe 0x007999c0 ?Set@FloatAt18@exe_ac@@QAEXM@Z size=10
void FloatAt18::Set(float value) {
    m_18 = value;
}

// FUNCTION: SpinTires.exe 0x007999d0 ?Set@FloatAt20@exe_ac@@QAEXM@Z size=10
void FloatAt20::Set(float value) {
    m_20 = value;
}

// ---------------------------------------------------------------------------
// Byte / word setters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0079a5d0 ?Set@ByteAt4A@exe_ac@@QAEXC@Z size=10
void ByteAt4A::Set(s8 value) {
    m_04 = value;
}

// FUNCTION: SpinTires.exe 0x0078ab20 ?Set@WordAt8A@exe_ac@@QAEXH@Z size=10
void WordAt8A::Set(s32 value) {
    m_08 = value;
}

// FUNCTION: SpinTires.exe 0x0078a820 ?Set@WordAtCA@exe_ac@@QAEXH@Z size=10
void WordAtCA::Set(s32 value) {
    m_0c = value;
}

// ---------------------------------------------------------------------------
// Two-byte flag pair constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00784860 ??0BytePairA@exe_ac@@QAE@XZ size=10
BytePairA::BytePairA() {
    m_00 = 0;
    m_01 = 1;
}

// ---------------------------------------------------------------------------
// Float out-parameter getter.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0079bdc0 ?Get@FloatA@exe_ac@@QBEXPAM@Z size=11
void FloatA::Get(float* out) const {
    *out = m_00;
}

// ---------------------------------------------------------------------------
// Tag-word constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00780b90 ??0Tag16A@exe_ac@@QAE@XZ size=11
Tag16A::Tag16A() {
    m_tag = 0x0d;
}

// FUNCTION: SpinTires.exe 0x0079fdc0 ??0Tag16B@exe_ac@@QAE@XZ size=11
Tag16B::Tag16B() {
    m_tag = 0x16;
}

// FUNCTION: SpinTires.exe 0x00780ba0 ??0Tag16ByteA@exe_ac@@QAE@XZ size=15
Tag16ByteA::Tag16ByteA() {
    m_tag = 0x0a;
    m_flag = 1;
}

// FUNCTION: SpinTires.exe 0x00781cd0 ??0Tag16ByteB@exe_ac@@QAE@XZ size=15
Tag16ByteB::Tag16ByteB() {
    m_tag = 0x0f;
    m_flag = 1;
}

// ---------------------------------------------------------------------------
// Fluent span setter.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0079c5f0 ?Set@FluentSpanA@exe_ac@@QAEAAU12@HH@Z size=15
FluentSpanA& FluentSpanA::Set(s32 first, s32 last) {
    m_00 = last - first;
    return *this;
}

// ---------------------------------------------------------------------------
// 16-bit compare through out pointer.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007899e0 ?HasValue@Word204A@exe_ac@@QBEHXZ size=15
s32 Word204A::HasValue() const {
    return m_204 > 0;
}

// ---------------------------------------------------------------------------
// Absolute value.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00780180 ?AbsFloatA@exe_ac@@YAMM@Z size=15
float AbsFloatA(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x00783160 ?AbsFloatB@exe_ac@@YAMM@Z size=15
float AbsFloatB(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x0079f050 ?AbsFloatC@exe_ac@@YAMM@Z size=15
float AbsFloatC(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x0079fea0 ?AbsFloatD@exe_ac@@YAMM@Z size=15
float AbsFloatD(float x) {
    return fabsf(x);
}

// ---------------------------------------------------------------------------
// Indexed pointer array.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0078f190 ?Get@IndexPtrA@exe_ac@@QBEHH@Z size=16
s32 IndexPtrA::Get(s32 index) const {
    return m_items[index];
}

// ---------------------------------------------------------------------------
// Header advance helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00784630 ?Advance50A@exe_ac@@YGHPAUHeaderA@1@@Z size=13
int __stdcall Advance50A(HeaderA* header) {
    header->m_04 += 0x50;
    return 0;
}

// FUNCTION: SpinTires.exe 0x00784640 ?AdvanceD0@exe_ac@@YGHPAUHeaderA@1@@Z size=16
int __stdcall AdvanceD0(HeaderA* header) {
    header->m_04 += 0xd0;
    return 0;
}

// FUNCTION: SpinTires.exe 0x00784660 ?Advance50B@exe_ac@@YGHPAUHeaderA@1@@Z size=13
int __stdcall Advance50B(HeaderA* header) {
    header->m_04 += 0x50;
    return 0;
}

// ---------------------------------------------------------------------------
// Quad byte reset.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00788300 ?Reset@QuadByteA@exe_ac@@QAEXXZ size=16
void QuadByteA::Reset() {
    m_04 = 0;
    m_06 = 0;
    m_05 = 0;
    m_07 = 1;
}

// ---------------------------------------------------------------------------
// Negated pair.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00782500 ?Set@NegPairA@exe_ac@@QAEXM@Z size=17
void NegPairA::Set(float value) {
    m_0c = -value;
    m_10 = value;
}

// ---------------------------------------------------------------------------
// Vtable + tag initializers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0079c460 ?Init@VtTagA@exe_ac@@QAEPAU12@XZ size=18
// RELOC: 0x0d DIR32 _g_AcVtblE
VtTagA* VtTagA::Init() {
    VtTagA* p = this;
    p->m_tag = 1;
    p->m_vtbl = &g_AcVtblE;
    return p;
}

// FUNCTION: SpinTires.exe 0x00791120 ?Init@VtTagB@exe_ac@@QAEPAU12@XZ size=18
// RELOC: 0x0d DIR32 _g_AcVtblF
VtTagB* VtTagB::Init() {
    VtTagB* p = this;
    p->m_tag = 1;
    p->m_vtbl = &g_AcVtblF;
    return p;
}

// FUNCTION: SpinTires.exe 0x007999e0 ?Init@VtTagC@exe_ac@@QAEPAU12@XZ size=18
// RELOC: 0x0d DIR32 _g_AcVtblG
VtTagC* VtTagC::Init() {
    VtTagC* p = this;
    p->m_tag = 1;
    p->m_vtbl = &g_AcVtblG;
    return p;
}

// FUNCTION: SpinTires.exe 0x00782560 ?Init@VtTagByteA@exe_ac@@QAEPAU12@XZ size=22
// RELOC: 0x0d DIR32 _g_AcVtblH
VtTagByteA* VtTagByteA::Init() {
    VtTagByteA* p = this;
    p->m_tag = 1;
    p->m_vtbl = &g_AcVtblH;
    p->m_flag = 0;
    return p;
}

// FUNCTION: SpinTires.exe 0x0079cd30 ?Init@VtTagWordA@exe_ac@@QAEPAU12@XZ size=25
// RELOC: 0x14 DIR32 _g_AcVtblD
VtTagWordA* VtTagWordA::Init() {
    VtTagWordA* p = this;
    p->m_tag = 1;
    p->m_08 = 0;
    p->m_vtbl = &g_AcVtblD;
    return p;
}

// FUNCTION: SpinTires.exe 0x0078a8f0 ?IsEmpty@Word4A@exe_ac@@QBEPA_NPA_N@Z size=17
bool* Word4A::IsEmpty(bool* out) const {
    *out = m_04 == 0;
    return out;
}

// ---------------------------------------------------------------------------
// Strided containers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00798c20 ?End@Stride12A@exe_ac@@QBEPAHXZ size=12
s32* Stride12A::End() const {
    return m_data + m_count * 3;
}

// FUNCTION: SpinTires.exe 0x00798bf0 ?At@Stride12B@exe_ac@@QBEPAHH@Z size=15
s32* Stride12B::At(s32 index) const {
    return m_data + index * 3;
}

// FUNCTION: SpinTires.exe 0x00789780 ?Get@ByteArrayA@exe_ac@@QBECH@Z size=12
s8 ByteArrayA::Get(s32 index) const {
    return m_data[index];
}

// FUNCTION: SpinTires.exe 0x007899d0 ?At@Stride32A@exe_ac@@QBEPAEXZ size=12
u8* Stride32A::At() const {
    return (u8*)this + 0x30 + (m_index << 5);
}

// FUNCTION: SpinTires.exe 0x00785990 ?Last@Stride32B@exe_ac@@QBEPAEXZ size=13
u8* Stride32B::Last() const {
    return m_data + ((m_count - 1) << 5);
}

// FUNCTION: SpinTires.exe 0x0079d820 ?At@Stride48A@exe_ac@@QBEPAEH@Z size=15
u8* Stride48A::At(s32 index) const {
    return m_data + index * 48;
}

// ---------------------------------------------------------------------------
// Field setters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00780d00 ?Set@FloatAt108@exe_ac@@QAEXM@Z size=13
void FloatAt108::Set(float value) {
    m_108 = value;
}

// FUNCTION: SpinTires.exe 0x00789740 ?Fill@ByteIndexA@exe_ac@@QBEXPAC@Z size=13
void ByteIndexA::Fill(s8* buffer) const {
    buffer[m_00] = -1;
}

// FUNCTION: SpinTires.exe 0x00789510 ?Set@Owner3C@exe_ac@@QAEXH@Z size=17
void Owner3C::Set(s32 value) {
    m_owner->m_14 = (u16)(value >> 16);
}

// ---------------------------------------------------------------------------
// Mixed helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00782fc0 ?AddOffset@exe_ac@@YAHPBUWord1C@1@H@Z size=13
s32 AddOffset(const Word1C* p, s32 value) {
    return p->m_1c + value;
}

// FUNCTION: SpinTires.exe 0x00789560 ?Xor3@exe_ac@@YAHHHH@Z size=13
s32 Xor3(s32 a, s32 b, s32 c) {
    return a ^ b ^ c;
}

// FUNCTION: SpinTires.exe 0x0078ecf0 ?MaxInt@exe_ac@@YAHHH@Z size=15
s32 MaxInt(s32 a, s32 b) {
    return a > b ? a : b;
}

// FUNCTION: SpinTires.exe 0x0079db50 ?ZeroPair@exe_ac@@YAXPAH@Z size=18
void ZeroPair(s32* p) {
    p[0] = 0;
    p[1] = 0;
}

// ---------------------------------------------------------------------------
// Bool field getter.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00780dd0 ?Get@BoolAtB2@exe_ac@@QBEPA_NPA_N@Z size=15
bool* BoolAtB2::Get(bool* out) const {
    *out = m_b2;
    return out;
}

// ---------------------------------------------------------------------------
// Unsigned key comparison.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007979f0 ?Less@LessA@exe_ac@@QBE_NPBU12@@Z size=15
bool LessA::Less(const LessA* other) const {
    return m_00 < other->m_00;
}

// ---------------------------------------------------------------------------
// Byte key comparisons.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0078a840 ?Eq@CmpA@exe_ac@@QBEPA_NPA_NC@Z size=18
bool* CmpA::Eq(bool* out, s8 value) const {
    *out = m_00 == value;
    return out;
}

// FUNCTION: SpinTires.exe 0x0078a860 ?Ne@CmpB@exe_ac@@QBEPA_NPA_NC@Z size=18
bool* CmpB::Ne(bool* out, s8 value) const {
    *out = m_00 != value;
    return out;
}

// ---------------------------------------------------------------------------
// 8-column grid accessor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00792a70 ?Get@GridA@exe_ac@@QBEHHH@Z size=18
s32 GridA::Get(s32 row, s32 column) const {
    return *((s32*)this + (0x0c / 4 + row * 8 + column));
}

// ---------------------------------------------------------------------------
// {pointer, count} vectors.
// ---------------------------------------------------------------------------

// Residue: target `lea eax, [edx+eax*0x4]` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x0078edc0 ?PushBack@VectorA@exe_ac@@QAEXPAH@Z size=22
void VectorA::PushBack(s32* value) {
    s32* slot = m_data + m_count;
    *slot = *value;
    m_count++;
}

// Residue: target `je short 0x14` vs base `je short 0x17` (control-flow).
// FUNCTION: SpinTires.exe 0x0079cf30 ?PushBackChecked@VectorB@exe_ac@@QAEXPAH@Z size=26
void VectorB::PushBackChecked(s32* value) {
    s32* slot = m_data + m_count;
    if (slot != 0) {
        *slot = *value;
        m_count++;
    }
}

// ---------------------------------------------------------------------------
// Byte count applied to a header.
// ---------------------------------------------------------------------------

// Residue: target `<nop>` vs base `mov cl, [ecx+0x3]` (register/schedule).
// FUNCTION: SpinTires.exe 0x007822b0 ?Apply@StrideCountA@exe_ac@@QBEXPAUHeaderA@2@@Z size=25
void StrideCountA::Apply(HeaderA* header) const {
    u8 n = m_n;
    header->m_08 += n;
    header->m_0c += n;
    header->m_04 += n * 32;
}

// ---------------------------------------------------------------------------
// Tag + zero-word constructors.
// ---------------------------------------------------------------------------

// Residue: target `mov byte ptr [eax+0x2], 0x1` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00781d00 ??0Tag16Byte2A@exe_ac@@QAE@XZ size=27
Tag16Byte2A::Tag16Byte2A() {
    m_tag = 0x13;
    m_flag = 1;
    m_w4 = 0;
    m_w6 = 0;
}

// Residue: target `mov byte ptr [eax+0x2], 0x1` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00780bb0 ??0Tag16Byte2B@exe_ac@@QAE@XZ size=27
Tag16Byte2B::Tag16Byte2B() {
    m_tag = 0x0b;
    m_flag = 1;
    m_w4 = 0;
    m_w6 = 0;
}

// FUNCTION: SpinTires.exe 0x00781ce0 ??0Tag16ByteC@exe_ac@@QAE@XZ size=19
Tag16ByteC::Tag16ByteC() {
    m_tag = 0x10;
    m_flag = 1;
    m_06 = 0;
}

// ---------------------------------------------------------------------------
// Free comparisons.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00797a80 ?LessPtrA@exe_ac@@YG_NPBI0@Z size=19
bool __stdcall LessPtrA(const u32* a, const u32* b) {
    return *a < *b;
}

// FUNCTION: SpinTires.exe 0x0078a7f0 ?IsLessA@exe_ac@@YA_NPBUThingB8@1@H@Z size=20
bool IsLessA(const ThingB8* thing, s32 value) {
    return value < thing->m_b8;
}

// FUNCTION: SpinTires.exe 0x0079dfe0 ?Le@Word8A@exe_ac@@QBEPA_NPA_NH@Z size=19
bool* Word8A::Le(bool* out, s32 value) const {
    *out = value <= m_08;
    return out;
}

// ---------------------------------------------------------------------------
// Fluent quad update.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00783b00 ?Update@FluentQuadA@exe_ac@@QAEPAU12@H@Z size=28
FluentQuadA* FluentQuadA::Update(s32 enabled) {
    FluentQuadA* p = this;
    if (enabled) {
        p->m_0a = (u8)((p->m_09 + p->m_08 + 5) * 4);
    }
    return p;
}

// ---------------------------------------------------------------------------
// Integer equality of two coordinate pairs.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0079db90 ?EqualInts@exe_ac@@YA_NHHHH@Z size=29
bool EqualInts(s32 x1, s32 y1, s32 x2, s32 y2) {
    return x1 == x2 && y1 == y2;
}

// ---------------------------------------------------------------------------
// Min/max through an out pointer.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0079dbb0 ?MinMaxU32@exe_ac@@YGXIIPAI@Z size=32
void __stdcall MinMaxU32(u32 a, u32 b, u32* out) {
    if (a < b) {
        out[0] = a;
        out[1] = b;
    } else {
        out[0] = b;
        out[1] = a;
    }
}

// ---------------------------------------------------------------------------
// Range assignment with capacity flag.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0078aa20 ?Assign@AssignA@exe_ac@@QAEPAU12@HHI@Z size=31
AssignA* AssignA::Assign(s32 first, s32 last, u32 capacity) {
    AssignA* p = this;
    p->m_begin = first;
    p->m_end = last;
    p->m_capacity = capacity | 0x80000000;
    return p;
}

// FUNCTION: SpinTires.exe 0x0078aa50 ?Assign@AssignB@exe_ac@@QAEPAU12@HHI@Z size=31
AssignB* AssignB::Assign(s32 first, s32 last, u32 capacity) {
    AssignB* p = this;
    p->m_begin = first;
    p->m_end = last;
    p->m_capacity = capacity | 0x80000000;
    return p;
}

// FUNCTION: SpinTires.exe 0x0078ef40 ?Assign@AssignC@exe_ac@@QAEPAU12@HHI@Z size=31
AssignC* AssignC::Assign(s32 first, s32 last, u32 capacity) {
    AssignC* p = this;
    p->m_begin = first;
    p->m_end = last;
    p->m_capacity = capacity | 0x80000000;
    return p;
}

// FUNCTION: SpinTires.exe 0x0078ef60 ?Assign@AssignD@exe_ac@@QAEPAU12@HHI@Z size=31
AssignD* AssignD::Assign(s32 first, s32 last, u32 capacity) {
    AssignD* p = this;
    p->m_begin = first;
    p->m_end = last;
    p->m_capacity = capacity | 0x80000000;
    return p;
}

// FUNCTION: SpinTires.exe 0x0079cc80 ?Assign@AssignE@exe_ac@@QAEPAU12@HHI@Z size=31
AssignE* AssignE::Assign(s32 first, s32 last, u32 capacity) {
    AssignE* p = this;
    p->m_begin = first;
    p->m_end = last;
    p->m_capacity = capacity | 0x80000000;
    return p;
}

// FUNCTION: SpinTires.exe 0x0079cde0 ?Assign@AssignF@exe_ac@@QAEPAU12@HHI@Z size=31
AssignF* AssignF::Assign(s32 first, s32 last, u32 capacity) {
    AssignF* p = this;
    p->m_begin = first;
    p->m_end = last;
    p->m_capacity = capacity | 0x80000000;
    return p;
}

// ---------------------------------------------------------------------------
// Four-argument constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00787c30 ??0QuadCtorA@exe_ac@@QAE@HHHH@Z size=32
QuadCtorA::QuadCtorA(s32 a, s32 b, s32 c, s32 d) {
    m_00 = a;
    m_0c = d;
    m_04 = b;
    m_08 = c;
}

// FUNCTION: SpinTires.exe 0x00782850 ??0QuadCtorB@exe_ac@@QAE@HHHH@Z size=32
QuadCtorB::QuadCtorB(s32 a, s32 b, s32 c, s32 d) : m_00(a), m_04(b), m_08(c), m_0c(d) {}

// ---------------------------------------------------------------------------
// Word fill / copy loops.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0078aab0 ?FillWords@exe_ac@@YAXPAHHPBH@Z size=33
void FillWords(s32* dst, s32 count, const s32* value) {
    for (s32 i = 0; i < count; i++) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x00792930 ?FillWordsB@exe_ac@@YAXPAHHPBH@Z size=33
void FillWordsB(s32* dst, s32 count, const s32* value) {
    for (s32 i = 0; i < count; i++) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x0078fb40 ?CopyWords@exe_ac@@YAXPAH0H@Z size=34
void CopyWords(s32* dst, s32* src, s32 count) {
    for (s32 i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x0078fbb0 ?CopyWordsB@exe_ac@@YAXPAH0H@Z size=34
void CopyWordsB(s32* dst, s32* src, s32 count) {
    for (s32 i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x0078fc20 ?CopyWordsC@exe_ac@@YAXPAH0H@Z size=34
void CopyWordsC(s32* dst, s32* src, s32 count) {
    for (s32 i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x0078fc90 ?CopyWordsD@exe_ac@@YAXPAH0H@Z size=34
void CopyWordsD(s32* dst, s32* src, s32 count) {
    for (s32 i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x0079e830 ?CopyWordsE@exe_ac@@YAXPAH0H@Z size=34
void CopyWordsE(s32* dst, s32* src, s32 count) {
    for (s32 i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// ---------------------------------------------------------------------------
// Three 16-bit fields widened into an out array.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0078ab30 ?Get@Words3A@exe_ac@@QBEXPAH@Z size=34
void Words3A::Get(s32* out) const {
    out[0] = m_14;
    out[1] = m_14;
    out[2] = m_16;
    out[3] = m_18;
}

// ---------------------------------------------------------------------------
// Kind check on a tagged sub-object.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00789ab0 ?IsKind@Owner54A@exe_ac@@QBEPA_NPA_N@Z size=35
bool* Owner54A::IsKind(bool* out) const {
    bool kind = m_thing != 0 && m_thing->m_kind == 0x1e;
    *out = kind;
    return out;
}


// ---------------------------------------------------------------------------
// Small-buffer container constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0078f5e0 ??0SsoA@exe_ac@@QAE@PAH@Z size=24
SsoA::SsoA(s32* data) {
    m_ptr = m_buffer;
    m_data = data;
    m_capacity = 0x80000001;
}

// FUNCTION: SpinTires.exe 0x00791950 ??0SsoB@exe_ac@@QAE@PAH@Z size=24
SsoB::SsoB(s32* data) {
    m_ptr = m_buffer;
    m_data = data;
    m_capacity = 0x80000001;
}

// FUNCTION: SpinTires.exe 0x0078f600 ??0SsoC@exe_ac@@QAE@PAH@Z size=24
SsoC::SsoC(s32* data) {
    m_ptr = m_buffer;
    m_data = data;
    m_capacity = 0x80000010;
}

// FUNCTION: SpinTires.exe 0x0078f620 ??0SsoD@exe_ac@@QAE@PAH@Z size=24
SsoD::SsoD(s32* data) {
    m_ptr = m_buffer;
    m_data = data;
    m_capacity = 0x80000010;
}

// FUNCTION: SpinTires.exe 0x0078f7b0 ??0SsoE@exe_ac@@QAE@PAH@Z size=24
SsoE::SsoE(s32* data) {
    m_ptr = m_buffer;
    m_data = data;
    m_capacity = 0x80000010;
}

// FUNCTION: SpinTires.exe 0x00791970 ??0SsoF@exe_ac@@QAE@PAH@Z size=24
SsoF::SsoF(s32* data) {
    m_ptr = m_buffer;
    m_data = data;
    m_capacity = 0x8000000a;
}

// FUNCTION: SpinTires.exe 0x0079d110 ??0SsoG@exe_ac@@QAE@PAH@Z size=24
SsoG::SsoG(s32* data) {
    m_ptr = m_buffer;
    m_data = data;
    m_capacity = 0x80000020;
}

// ---------------------------------------------------------------------------
// Three-word setters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00798d50 ?Set@TripleA@exe_ac@@QAEXHHH@Z size=23
void TripleA::Set(s32 a, s32 b, s32 c) {
    m_00 = a;
    m_04 = b;
    m_08 = c;
}

// FUNCTION: SpinTires.exe 0x00798e40 ?Set@TripleB@exe_ac@@QAEXHHH@Z size=23
void TripleB::Set(s32 a, s32 b, s32 c) {
    m_00 = a;
    m_04 = b;
    m_08 = c;
}

// ---------------------------------------------------------------------------
// Byte-index lookup.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00789790 ?Get@IndexA@exe_ac@@QBEPAEH@Z size=24
u8* IndexA::Get(s32 index) const {
    u8 k = m_indexes[index];
    return (u8*)m_table + 0x30 + (k << 5);
}

// ---------------------------------------------------------------------------
// Header advance helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007821a0 ?Advance30A@exe_ac@@YGXPAUHeaderA@1@@Z size=22
void __stdcall Advance30A(HeaderA* header) {
    header->m_04 += 0x30;
    header->m_08 += 1;
    header->m_0c += 1;
}

// FUNCTION: SpinTires.exe 0x007821f0 ?Advance30B@exe_ac@@YGXPAUHeaderA@1@@Z size=22
void __stdcall Advance30B(HeaderA* header) {
    header->m_04 += 0x30;
    header->m_08 += 1;
    header->m_0c += 1;
}

// FUNCTION: SpinTires.exe 0x007822e0 ?Advance30C@exe_ac@@YGXPAUHeaderA@1@@Z size=22
void __stdcall Advance30C(HeaderA* header) {
    header->m_04 += 0x30;
    header->m_08 += 1;
    header->m_0c += 1;
}

// FUNCTION: SpinTires.exe 0x00782310 ?Advance30D@exe_ac@@YGXPAUHeaderA@1@@Z size=22
void __stdcall Advance30D(HeaderA* header) {
    header->m_04 += 0x30;
    header->m_08 += 1;
    header->m_0c += 1;
}

// FUNCTION: SpinTires.exe 0x00782340 ?Advance30E@exe_ac@@YGXPAUHeaderA@1@@Z size=22
void __stdcall Advance30E(HeaderA* header) {
    header->m_04 += 0x30;
    header->m_08 += 1;
    header->m_0c += 1;
}

// FUNCTION: SpinTires.exe 0x00782220 ?Advance40A@exe_ac@@YGXPAUHeaderA@1@@Z size=22
void __stdcall Advance40A(HeaderA* header) {
    header->m_04 += 0x40;
    header->m_08 += 1;
    header->m_0c += 1;
}

// FUNCTION: SpinTires.exe 0x00782250 ?Advance40B@exe_ac@@YGXPAUHeaderA@1@@Z size=22
void __stdcall Advance40B(HeaderA* header) {
    header->m_04 += 0x40;
    header->m_08 += 1;
    header->m_0c += 1;
}

// FUNCTION: SpinTires.exe 0x00782460 ?Advance40C@exe_ac@@YGXPAUHeaderA@1@@Z size=22
void __stdcall Advance40C(HeaderA* header) {
    header->m_04 += 0x40;
    header->m_08 += 1;
    header->m_0c += 1;
}

// FUNCTION: SpinTires.exe 0x00782490 ?Advance40D@exe_ac@@YGXPAUHeaderA@1@@Z size=22
void __stdcall Advance40D(HeaderA* header) {
    header->m_04 += 0x40;
    header->m_08 += 1;
    header->m_0c += 1;
}

// FUNCTION: SpinTires.exe 0x007824c0 ?Advance40E@exe_ac@@YGXPAUHeaderA@1@@Z size=22
void __stdcall Advance40E(HeaderA* header) {
    header->m_04 += 0x40;
    header->m_08 += 1;
    header->m_0c += 1;
}

// FUNCTION: SpinTires.exe 0x00782280 ?Advance40F@exe_ac@@YGXPAUHeaderA@1@@Z size=22
void __stdcall Advance40F(HeaderA* header) {
    header->m_04 += 0x40;
    header->m_08 += 2;
    header->m_0c += 2;
}

// FUNCTION: SpinTires.exe 0x00782400 ?Advance40G@exe_ac@@YGXPAUHeaderA@1@@Z size=18
void __stdcall Advance40G(HeaderA* header) {
    header->m_04 += 0x40;
    header->m_08++;
    header->m_0c += 2;
}

// FUNCTION: SpinTires.exe 0x007823a0 ?Advance40H@exe_ac@@YGXPAUHeaderA@1@@Z size=18
void __stdcall Advance40H(HeaderA* header) {
    header->m_04 += 0x40;
    header->m_08++;
    header->m_0c += 3;
}

// FUNCTION: SpinTires.exe 0x00782430 ?Advance50C@exe_ac@@YGXPAUHeaderA@1@@Z size=18
void __stdcall Advance50C(HeaderA* header) {
    header->m_04 += 0x50;
    header->m_08++;
    header->m_0c += 3;
}

// FUNCTION: SpinTires.exe 0x007824e0 ?Advance90A@exe_ac@@YGXPAUHeaderA@1@@Z size=25
void __stdcall Advance90A(HeaderA* header) {
    header->m_04 += 0x90;
    header->m_08 += 3;
    header->m_0c += 3;
}

// FUNCTION: SpinTires.exe 0x007823d0 ?AdvanceC0A@exe_ac@@YGXPAUHeaderA@1@@Z size=22
void __stdcall AdvanceC0A(HeaderA* header) {
    header->m_04 += 0xc0;
    header->m_08 += 3;
    header->m_0c += 9;
}


// ---------------------------------------------------------------------------
// Two-vtable store.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0079a7c0 ?Init@TwoVtA@exe_ac@@QAEXXZ size=14
void TwoVtA::Init() {
    m_08 = &g_AcVtblI;
    m_00 = &g_AcVtblJ;
}

// ---------------------------------------------------------------------------
// Offset selector.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00792a90 ?Get@SelectorA@exe_ac@@QAEPAEH@Z size=16
u8* SelectorA::Get(s32 index) {
    return index == 2 ? (u8*)this + 0x70 : (u8*)this + 0x5c;
}

// ---------------------------------------------------------------------------
// Callback setter.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00783ad0 ?Set@CallbackA@exe_ac@@QAEXH@Z size=17
void CallbackA::Set(s32 value) {
    m_08 = value;
    m_04 = Fn783ab0;
}

// ---------------------------------------------------------------------------
// Bool helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0079db70 ?BothNonZero@exe_ac@@YA_NHH@Z size=23
bool BothNonZero(s32 a, s32 b) {
    return a != 0 && b != 0;
}

// Residue: target `mov edx, [ecx]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00791930 ?IsMatch@OwnerNodeA@exe_ac@@QBEPA_NPA_N@Z size=23
bool* OwnerNodeA::IsMatch(bool* out) const {
    *out = m_node->m_00 == -m_04;
    return out;
}

// ---------------------------------------------------------------------------
// Tag pair constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0079fdd0 ??0Tag16TwoA@exe_ac@@QAE@XZ size=23
Tag16TwoA::Tag16TwoA() {
    m_00 = 2;
    m_90 = 0x16;
}

// ---------------------------------------------------------------------------
// Vector remove-at.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0078fd20 ?RemoveAt@VectorC@exe_ac@@QAEXH@Z size=25
void VectorC::RemoveAt(s32 index) {
    m_count--;
    if (m_count != index) {
        m_data[index] = m_data[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x0078fd80 ?RemoveAt@VectorD@exe_ac@@QAEXH@Z size=25
void VectorD::RemoveAt(s32 index) {
    m_count--;
    if (m_count != index) {
        m_data[index] = m_data[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x0078fe20 ?RemoveAt@VectorE@exe_ac@@QAEXH@Z size=25
void VectorE::RemoveAt(s32 index) {
    m_count--;
    if (m_count != index) {
        m_data[index] = m_data[m_count];
    }
}

// ---------------------------------------------------------------------------
// Key comparison.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00799f10 ?LessD0@exe_ac@@YA_NPBUThingD0@1@0@Z size=25
bool LessD0(const ThingD0* a, const ThingD0* b) {
    return a->m_d0 < b->m_d0;
}

// ---------------------------------------------------------------------------
// Three-word vector subtract.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007895e0 ?Sub@Vec3At4A@exe_ac@@QAEXPBU12@@Z size=25
void Vec3At4A::Sub(const Vec3At4A* other) {
    m_04 -= other->m_04;
    m_08 -= other->m_08;
    m_0c -= other->m_0c;
}

// ---------------------------------------------------------------------------
// Vtable + tag + word initializers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00788320 ?Init@VtTagWordB@exe_ac@@QAEPAU12@H@Z size=27
VtTagWordB* VtTagWordB::Init(s32 value) {
    VtTagWordB* p = this;
    p->m_tag = 1;
    p->m_08 = value;
    p->m_vtbl = &g_AcVtblK;
    return p;
}

// FUNCTION: SpinTires.exe 0x0079c480 ?Init@VtTagWordC@exe_ac@@QAEPAU12@H@Z size=27
VtTagWordC* VtTagWordC::Init(s32 value) {
    VtTagWordC* p = this;
    p->m_tag = 1;
    p->m_vtbl = &g_AcVtblL;
    p->m_08 = value;
    return p;
}

// FUNCTION: SpinTires.exe 0x00788150 ?Init@VtTagWordD@exe_ac@@QAEPAU12@H@Z size=27
VtTagWordD* VtTagWordD::Init(s32 value) {
    VtTagWordD* p = this;
    p->m_tag = 1;
    p->m_vtbl = &g_AcVtblM;
    p->m_08 = value;
    return p;
}

// FUNCTION: SpinTires.exe 0x00788b70 ?Init@VtTagWordE@exe_ac@@QAEPAU12@H@Z size=27
VtTagWordE* VtTagWordE::Init(s32 value) {
    VtTagWordE* p = this;
    p->m_tag = 1;
    p->m_vtbl = &g_AcVtblN;
    p->m_08 = value;
    return p;
}

// FUNCTION: SpinTires.exe 0x00782520 ?Init@VtTagCopyA@exe_ac@@QAEPAU12@PBU12@@Z size=30
VtTagCopyA* VtTagCopyA::Init(const VtTagCopyA* src) {
    VtTagCopyA* p = this;
    p->m_tag = 1;
    p->m_vtbl = &g_AcVtblH;
    p->m_08 = src->m_08;
    return p;
}


// ---------------------------------------------------------------------------
// Block fills.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00785f70 ?ClearEntries@exe_ac@@YAXPAUEntry32A@1@H@Z size=32
void ClearEntries(Entry32A* p, s32 n) {
    if (n > 0) {
        do {
            if (p) {
                p->m_00 = 0;
            }
            p++;
        } while (--n);
    }
}

// Residue: target `mov ecx, [esp+0x8]` vs base `mov edx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00785f40 ?FillEntries@exe_ac@@YAXPAUBlock32@1@HPBU21@@Z size=48
void FillEntries(Block32* dst, s32 n, const Block32* src) {
    if (n > 0) {
        do {
            if (dst) {
                *dst = *src;
            }
            dst++;
        } while (--n);
    }
}

// ---------------------------------------------------------------------------
// Eight-word copy constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00784680 ??0Copy32A@exe_ac@@QAE@ABU01@@Z size=57
Copy32A::Copy32A(const Copy32A& src)
    : m_lo(src.m_lo),
      m_hi(src.m_hi) {}

// ---------------------------------------------------------------------------
// Twelve-word block getters.
// ---------------------------------------------------------------------------

// Residue: target `add ecx, 0x40` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00781410 ?Get@Block12A@exe_ac@@QBEXPAH@Z size=83
void Block12A::Get(s32* out) const {
    out[0] = m_20;
    out[1] = m_24;
    out[2] = m_28;
    out[3] = m_2c;
    out[4] = m_30;
    out[5] = m_34;
    out[6] = m_38;
    out[7] = m_3c;
    out[8] = m_40;
    out[9] = m_44;
    out[10] = m_48;
    out[11] = m_4c;
}

// Residue: target `sub ecx, 0xffffff80` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00781470 ?Get@Block12B@exe_ac@@QBEXPAH@Z size=86
void Block12B::Get(s32* out) const {
    out[0] = m_60;
    out[1] = m_64;
    out[2] = m_68;
    out[3] = m_6c;
    out[4] = m_70;
    out[5] = m_74;
    out[6] = m_78;
    out[7] = m_7c;
    out[8] = m_80;
    out[9] = m_84;
    out[10] = m_88;
    out[11] = m_8c;
}

// ---------------------------------------------------------------------------
// Three-word key compare.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00798290 ?Equals@Key3A@exe_ac@@QBEPA_NPA_NPBU12@@Z size=48
bool* Key3A::Equals(bool* out, const Key3A* other) const {
    bool equal = other->m_00 == m_00 && other->m_04 == m_04 && other->m_08 == m_08;
    *out = equal;
    return out;
}

// ---------------------------------------------------------------------------
// Checked forward copy.
// ---------------------------------------------------------------------------

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0079ce00 ?CopyChecked@exe_ac@@YAXPAHHPBH@Z size=35
void CopyChecked(s32* dst, s32 n, const s32* src) {
    if (n > 0) {
        do {
            if (dst) {
                *dst = *src;
            }
            dst++;
        } while (--n);
    }
}

// ---------------------------------------------------------------------------
// Per-element initialization.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00793070 ?InitItems@exe_ac@@YAXPAPAUItemA@1@H@Z size=42
void InitItems(ItemA** items, s32 n) {
    for (s32 i = 0; i < n; i++) {
        ItemA* item = (ItemA*)((u8*)items[i] + 0x30);
        item->m_00 = 1;
        item->m_10 = 0;
    }
}

// ---------------------------------------------------------------------------
// Pool reset / init.
// ---------------------------------------------------------------------------

// Residue: target `jle short 0x2a` vs base `jle short 0x31` (control-flow).
// FUNCTION: SpinTires.exe 0x0079e1a0 ?Reset@PoolA@exe_ac@@QAEXXZ size=50
void PoolA::Reset() {
    s32 n = m_count + 1;
    if (n > 0) {
        for (s32 i = 0; i < n; i++) {
            Entry16& e = m_data[i];
            e.m_00 = 0;
            e.m_04 = 0;
        }
        m_flags &= 0x80000000;
    }
}

// FUNCTION: SpinTires.exe 0x0079e360 ?Init@PoolA@exe_ac@@QAEXPAUEntry16@2@I@Z size=64
void PoolA::Init(Entry16* data, u32 size) {
    u32 n = size >> 4;
    m_data = data;
    m_flags = 0x80000000;
    m_count = n - 1;
    for (s32 i = 0; i < (s32)n; i++) {
        Entry16& e = m_data[i];
        e.m_00 = 0;
        e.m_04 = 0;
    }
}

// ---------------------------------------------------------------------------
// Vtable + float initializer.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00799a30 ?Init@VtFloatA@exe_ac@@QAEPAU12@XZ size=36
VtFloatA* VtFloatA::Init() {
    VtFloatA* p = this;
    p->m_08 = g_AcFltA;
    p->m_0c = g_AcFltB;
    p->m_tag = 1;
    p->m_vtbl = &g_AcVtblO;
    return p;
}


// ---------------------------------------------------------------------------
// Four-float multiply-add.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0079b2c0 ?Madd@Vec4A@exe_ac@@QAEXPBU12@0@Z size=55
void Vec4A::Madd(const Vec4A* a, const Vec4A* b) {
    m_x += a->m_x * b->m_x;
    m_y += a->m_y * b->m_y;
    m_z += a->m_z * b->m_z;
    m_w += a->m_w * b->m_w;
}


// ===========================================================================
// Incomplete functions (best-known source kept; exact first differing
// instruction documented). All are standard-ABI; the residue is in the
// register/schedule class (docs/walls.md §4) unless noted.
// ===========================================================================
//   0x0078edc0  ?PushBack@VectorA@exe_ac@@QAEXPAH@Z              70.5% (22B)
//       target: lea eax,[edx+eax*4] then mov edx,[esp+4]
//       base:   push esi / mov esi,[esp+8] / mov [edx+eax*4],esi
//       (slot address materialised before the value load vs folded into the store)
//   0x0079cf30  ?PushBackChecked@VectorB@exe_ac@@QAEXPAH@Z       99.5% (26B)
//       all instructions identical; only the je's displayed target label differs.
//   0x007822b0  ?Apply@StrideCountA@exe_ac@@QBEXPAUHeaderA@2@@Z  41.2% (25B)
//       target: movzx ecx, byte ptr [ecx+3] (m_n loaded once)
//       base:   mov cl,[ecx+3]; movzx ecx,cl and reloads of m_n
//   0x00781d00  ??0Tag16Byte2A@exe_ac@@QAE@XZ                     70.4% (27B)
//       target: mov byte ptr [eax+2],0x1 before xor edx,edx / xor ecx,ecx
//       base:   the two constant zeroings are hoisted before the flag store
//   0x00780bb0  ??0Tag16Byte2B@exe_ac@@QAE@XZ                     70.4% (27B)
//       same scheduling difference as Tag16Byte2A.
//   0x00791930  ?IsMatch@OwnerNodeA@exe_ac@@QBEPA_NPA_N@Z         87.2% (23B)
//       target: sete cl ; base: sete dl (bool temp register)
//   0x00785f40  ?FillEntries@exe_ac@@YAXPAUBlock32@1@HPBU21@@Z    94.8% (48B)
//       target: mov ecx,[esp+8] / ... mov edx,ecx ; base: mov edx,[esp+8]
//       (trip count in ecx/esi vs edx)
//   0x00781410  ?Get@Block12A@exe_ac@@QBEXPAH@Z                   90.5% (83B)
//       target: add ecx,0x40 ; add eax,0x20 before the last four stores
//       base:   keeps [ecx+0x40].. addressing
//   0x00781470  ?Get@Block12B@exe_ac@@QBEXPAH@Z                   90.5% (86B)
//       same pointer-advance difference as Block12A.
//   0x0079ce00  ?CopyChecked@exe_ac@@YAXPAHHPBH@Z                 99.2% (35B)
//       target: mov eax,[esp+4] (dst) before mov edx,[esp+0xc] (src)
//       base:   the two loads are swapped
//   0x0079e1a0  ?Reset@PoolA@exe_ac@@QAEXXZ                       88.6% (50B)
//       target: pop esi before and dword ptr [ecx+4],0x80000000
//       base:   the and is scheduled before pop esi
//
// Not attempted in this unit (unit is complete:false): the FCMOV/FUCOMI select
// family (never emitted by MSVC 9.0 SP1 from C++ - docs/walls.md / PROJECT.md
// §5.8), the large multi-vtable constructors and the 238-byte FP matrix
// helpers in 0x0078xxxx / 0x00784xxx, and the remaining mid-size functions in
// the range. The fcmov sites are 0x00780df0, 0x007830f0, 0x007888d0,
// 0x007895c0, 0x00791a90, 0x00791ab0, 0x00793010, 0x00793030, 0x0079ac20,
// 0x0079ac40, 0x0079b320, 0x0079bdd0, 0x0079bdf0.

}  // namespace exe_ac
