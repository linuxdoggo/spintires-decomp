#include "exe/exe_ac.h"
#include "exe/wave38_tls.h"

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
    s32* const* slotView = &slot;
    **slotView = *value;
    m_count++;
}

// FUNCTION: SpinTires.exe 0x0079cf30 ?PushBackChecked@VectorB@exe_ac@@QAEXPAH@Z size=26
void VectorB::PushBackChecked(s32* value) {
    s32* slot = m_data + m_count;
    if (slot != 0) {
        *slot = *value;
    }
    m_count++;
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
__declspec(noinline) void CallbackA::Set(s32 value) {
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

// FUNCTION: SpinTires.exe 0x00791930 ?IsMatch@OwnerNodeA@exe_ac@@QBEPA_NPA_N@Z size=23
bool* OwnerNodeA::IsMatch(bool* out) const {
    *out = **m_node == -m_04;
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

// FUNCTION: SpinTires.exe 0x0079ce00 ?CopyChecked@exe_ac@@YAXPAHHPBH@Z size=35
void CopyChecked(s32* dst, s32 n, const s32* src) {
    if (n > 0) {
        s32* d = dst;
        do {
            if (d != 0) { *d = *src; }
            d++;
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
    }
    m_flags &= 0x80000000;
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


// ---------------------------------------------------------------------------
// Trivial leaf families (see the header section of the same name).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00785970 ?Empty_5970@exe_ac@@YAXXZ size=1
void Empty_5970() {}

// FUNCTION: SpinTires.exe 0x00785a00 ?Empty_5a00@exe_ac@@YAXXZ size=1
void Empty_5a00() {}

// FUNCTION: SpinTires.exe 0x00785ab0 ?Empty_5ab0@exe_ac@@YAXXZ size=1
void Empty_5ab0() {}

// FUNCTION: SpinTires.exe 0x00785ad0 ?Empty_5ad0@exe_ac@@YAXXZ size=1
void Empty_5ad0() {}

// FUNCTION: SpinTires.exe 0x00785ae0 ?Empty_5ae0@exe_ac@@YAXXZ size=1
void Empty_5ae0() {}

// FUNCTION: SpinTires.exe 0x0078a7c0 ?Empty_a7c0@exe_ac@@YAXXZ size=1
void Empty_a7c0() {}

// FUNCTION: SpinTires.exe 0x0078a920 ?Empty_a920@exe_ac@@YAXXZ size=1
void Empty_a920() {}

// FUNCTION: SpinTires.exe 0x0078aa40 ?Empty_aa40@exe_ac@@YAXXZ size=1
void Empty_aa40() {}

// FUNCTION: SpinTires.exe 0x0078aae0 ?Empty_aae0@exe_ac@@YAXXZ size=1
void Empty_aae0() {}

// FUNCTION: SpinTires.exe 0x0078aaf0 ?Empty_aaf0@exe_ac@@YAXXZ size=1
void Empty_aaf0() {}

// FUNCTION: SpinTires.exe 0x0078fae0 ?Empty_fae0@exe_ac@@YAXXZ size=1
void Empty_fae0() {}

// FUNCTION: SpinTires.exe 0x0078fb30 ?Empty_fb30@exe_ac@@YAXXZ size=1
void Empty_fb30() {}

// FUNCTION: SpinTires.exe 0x00791170 ?Empty_1170@exe_ac@@YAXXZ size=1
void Empty_1170() {}

// FUNCTION: SpinTires.exe 0x007911c0 ?Empty_11c0@exe_ac@@YAXXZ size=1
void Empty_11c0() {}

// FUNCTION: SpinTires.exe 0x00798d70 ?Empty_8d70@exe_ac@@YAXXZ size=1
void Empty_8d70() {}

// FUNCTION: SpinTires.exe 0x00798dc0 ?Empty_8dc0@exe_ac@@YAXXZ size=1
void Empty_8dc0() {}

// FUNCTION: SpinTires.exe 0x0079cc10 ?Empty_cc10@exe_ac@@YAXXZ size=1
void Empty_cc10() {}

// FUNCTION: SpinTires.exe 0x0079cc70 ?Empty_cc70@exe_ac@@YAXXZ size=1
void Empty_cc70() {}

// FUNCTION: SpinTires.exe 0x0079cca0 ?Empty_cca0@exe_ac@@YAXXZ size=1
void Empty_cca0() {}

// FUNCTION: SpinTires.exe 0x0079cd10 ?Empty_cd10@exe_ac@@YAXXZ size=1
void Empty_cd10() {}

// FUNCTION: SpinTires.exe 0x0079cd20 ?Empty_cd20@exe_ac@@YAXXZ size=1
void Empty_cd20() {}

// FUNCTION: SpinTires.exe 0x0079d810 ?Empty_d810@exe_ac@@YAXXZ size=1
void Empty_d810() {}

// FUNCTION: SpinTires.exe 0x0079d850 ?Empty_d850@exe_ac@@YAXXZ size=1
void Empty_d850() {}

// FUNCTION: SpinTires.exe 0x0079d880 ?Empty_d880@exe_ac@@YAXXZ size=1
void Empty_d880() {}

// FUNCTION: SpinTires.exe 0x0079dfa0 ?Empty_dfa0@exe_ac@@YAXXZ size=1
void Empty_dfa0() {}

// FUNCTION: SpinTires.exe 0x0079dfb0 ?Empty_dfb0@exe_ac@@YAXXZ size=1
void Empty_dfb0() {}

// FUNCTION: SpinTires.exe 0x007800a0 ?Self_00a0@SelfA@exe_ac@@QAEPAU12@XZ size=3
SelfA* SelfA::Self_00a0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00780c50 ?Self_0c50@SelfA@exe_ac@@QAEPAU12@XZ size=3
SelfA* SelfA::Self_0c50() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00783020 ?Self_3020@SelfA@exe_ac@@QAEPAU12@XZ size=3
SelfA* SelfA::Self_3020() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0078a9f0 ?Self_a9f0@SelfA@exe_ac@@QAEPAU12@XZ size=3
SelfA* SelfA::Self_a9f0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0078aa00 ?Self_aa00@SelfA@exe_ac@@QAEPAU12@XZ size=3
SelfA* SelfA::Self_aa00() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0078aa10 ?Self_aa10@SelfA@exe_ac@@QAEPAU12@XZ size=3
SelfA* SelfA::Self_aa10() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0078ef30 ?Self_ef30@SelfA@exe_ac@@QAEPAU12@XZ size=3
SelfA* SelfA::Self_ef30() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0078ef80 ?Self_ef80@SelfA@exe_ac@@QAEPAU12@XZ size=3
SelfA* SelfA::Self_ef80() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0078ef90 ?Self_ef90@SelfA@exe_ac@@QAEPAU12@XZ size=3
SelfA* SelfA::Self_ef90() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00797a60 ?Self_7a60@SelfA@exe_ac@@QAEPAU12@XZ size=3
SelfA* SelfA::Self_7a60() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00797a70 ?Self_7a70@SelfA@exe_ac@@QAEPAU12@XZ size=3
SelfA* SelfA::Self_7a70() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00797ac0 ?Self_7ac0@SelfA@exe_ac@@QAEPAU12@XZ size=3
SelfA* SelfA::Self_7ac0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00797ad0 ?Self_7ad0@SelfA@exe_ac@@QAEPAU12@XZ size=3
SelfA* SelfA::Self_7ad0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0079c5e0 ?Self_c5e0@SelfA@exe_ac@@QAEPAU12@XZ size=3
SelfA* SelfA::Self_c5e0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0079fda0 ?Self_fda0@SelfA@exe_ac@@QAEPAU12@XZ size=3
SelfA* SelfA::Self_fda0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0079cbe0 ?Self_cbe0@SelfArgA@exe_ac@@QAEPAU12@H@Z size=5
SelfArgA* SelfArgA::Self_cbe0(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0079cd90 ?Self_cd90@SelfArgA@exe_ac@@QAEPAU12@H@Z size=5
SelfArgA* SelfArgA::Self_cd90(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0079d7e0 ?Self_d7e0@SelfArgA@exe_ac@@QAEPAU12@H@Z size=5
SelfArgA* SelfArgA::Self_d7e0(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0079d8b0 ?Self_d8b0@SelfArgA@exe_ac@@QAEPAU12@H@Z size=5
SelfArgA* SelfArgA::Self_d8b0(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0079daa0 ?Self_daa0@SelfArgA@exe_ac@@QAEPAU12@H@Z size=5
SelfArgA* SelfArgA::Self_daa0(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0079dab0 ?Self_dab0@SelfArgA@exe_ac@@QAEPAU12@H@Z size=5
SelfArgA* SelfArgA::Self_dab0(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0079dac0 ?Self_dac0@SelfArgA@exe_ac@@QAEPAU12@H@Z size=5
SelfArgA* SelfArgA::Self_dac0(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0079dad0 ?Self_dad0@SelfArgA@exe_ac@@QAEPAU12@H@Z size=5
SelfArgA* SelfArgA::Self_dad0(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0079dfc0 ?Self_dfc0@SelfArgA@exe_ac@@QAEPAU12@H@Z size=5
SelfArgA* SelfArgA::Self_dfc0(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0079e3f0 ?Self_e3f0@SelfArgA@exe_ac@@QAEPAU12@H@Z size=5
SelfArgA* SelfArgA::Self_e3f0(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00782f60 ?Get_2f60@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_2f60() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00782f70 ?Get_2f70@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_2f70() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00782f80 ?Get_2f80@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_2f80() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00782f90 ?Get_2f90@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_2f90() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00782fa0 ?Get_2fa0@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_2fa0() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x007859a0 ?Get_59a0@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_59a0() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00785a30 ?Get_5a30@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_5a30() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00789530 ?Get_9530@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_9530() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x0078a8b0 ?Get_a8b0@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_a8b0() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x0078a910 ?Get_a910@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_a910() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x0078a970 ?Get_a970@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_a970() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x0078a980 ?Get_a980@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_a980() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x0078a9a0 ?Get_a9a0@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_a9a0() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x0078a9b0 ?Get_a9b0@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_a9b0() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x0078a9d0 ?Get_a9d0@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_a9d0() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x0078a9e0 ?Get_a9e0@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_a9e0() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x0078edb0 ?Get_edb0@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_edb0() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x0078ef10 ?Get_ef10@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_ef10() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00797a10 ?Get_7a10@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_7a10() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00797a20 ?Get_7a20@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_7a20() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00797a40 ?Get_7a40@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_7a40() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00797a50 ?Get_7a50@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_7a50() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00797aa0 ?Get_7aa0@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_7aa0() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00797ab0 ?Get_7ab0@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_7ab0() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00798c10 ?Get_8c10@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_8c10() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00798ca0 ?Get_8ca0@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_8ca0() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x0079cc50 ?Get_cc50@Word0A@exe_ac@@QBEHXZ size=3
s32 Word0A::Get_cc50() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00785900 ?Get_5900@Byte0A@exe_ac@@QBEHXZ size=4
s32 Byte0A::Get_5900() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00785910 ?Get_5910@Byte0A@exe_ac@@QBEHXZ size=4
s32 Byte0A::Get_5910() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00785920 ?Get_5920@Byte0A@exe_ac@@QBEHXZ size=4
s32 Byte0A::Get_5920() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00785930 ?Get_5930@Byte0A@exe_ac@@QBEHXZ size=4
s32 Byte0A::Get_5930() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00785940 ?Get_5940@Byte0A@exe_ac@@QBEHXZ size=4
s32 Byte0A::Get_5940() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00789550 ?Get_9550@SByte0A@exe_ac@@QBECXZ size=3
s8 SByte0A::Get_9550() const {
    return m_00;
}

// FUNCTION: SpinTires.exe 0x00782fb0 ?Get_2fb0@WordAt4B@exe_ac@@QBEHXZ size=5
s32 WordAt4B::Get_2fb0() const {
    return m_04;
}

// FUNCTION: SpinTires.exe 0x00786450 ?Get_6450@WordAt4B@exe_ac@@QBEHXZ size=5
s32 WordAt4B::Get_6450() const {
    return m_04;
}

// FUNCTION: SpinTires.exe 0x00789e30 ?Get_9e30@WordAt4B@exe_ac@@QBEHXZ size=5
s32 WordAt4B::Get_9e30() const {
    return m_04;
}

// FUNCTION: SpinTires.exe 0x00788390 ?Zero_8390@exe_ac@@YAHXZ size=3
int Zero_8390() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00789d60 ?Zero_9d60@exe_ac@@YAHXZ size=3
int Zero_9d60() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x0078a830 ?Zero_a830@exe_ac@@YAHXZ size=3
int Zero_a830() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00784620 _ZeroA_4620@4 size=5
int __stdcall ZeroA_4620(int) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00784650 _ZeroA_4650@4 size=5
int __stdcall ZeroA_4650(int) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00788340 _ZeroA_8340@4 size=5
int __stdcall ZeroA_8340(int) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00788350 _ZeroA_8350@4 size=5
int __stdcall ZeroA_8350(int) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x007886e0 _ZeroA_86e0@4 size=5
int __stdcall ZeroA_86e0(int) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x007830e0 ?One_30e0@exe_ac@@YAHXZ size=6
int One_30e0() {
    return 1;
}

// FUNCTION: SpinTires.exe 0x00788700 ?One_8700@exe_ac@@YAHXZ size=6
int One_8700() {
    return 1;
}

// FUNCTION: SpinTires.exe 0x00780090 ?Pass0_0090@exe_ac@@YAHH@Z size=5
int Pass0_0090(int a) {
    return a;
}

// FUNCTION: SpinTires.exe 0x00780c40 ?Pass0_0c40@exe_ac@@YAHH@Z size=5
int Pass0_0c40(int a) {
    return a;
}

// FUNCTION: SpinTires.exe 0x0079fdf0 ?Pass0_fdf0@exe_ac@@YAHH@Z size=5
int Pass0_fdf0(int a) {
    return a;
}

// FUNCTION: SpinTires.exe 0x0079df80 ?Pass1_df80@exe_ac@@YAHHH@Z size=5
int Pass1_df80(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0079df90 ?Pass1_df90@exe_ac@@YAHHH@Z size=5
int Pass1_df90(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x00781e30 _PassA_1e30@4 size=7
int __stdcall PassA_1e30(int a) {
    return a;
}

// FUNCTION: SpinTires.exe 0x0079fd90 _PassA_fd90@4 size=7
int __stdcall PassA_fd90(int a) {
    return a;
}

// FUNCTION: SpinTires.exe 0x00783af0 _Std_3af0@24 size=3
extern "C" void __stdcall Std_3af0(int a0, int a1, int a2, int a3, int a4, int a5) {}

// FUNCTION: SpinTires.exe 0x00788360 _Std_8360@4 size=3
extern "C" void __stdcall Std_8360(int a0) {}

// FUNCTION: SpinTires.exe 0x00788370 _Std_8370@20 size=3
extern "C" void __stdcall Std_8370(int a0, int a1, int a2, int a3, int a4) {}

// FUNCTION: SpinTires.exe 0x00788380 _Std_8380@24 size=3
extern "C" void __stdcall Std_8380(int a0, int a1, int a2, int a3, int a4, int a5) {}

// FUNCTION: SpinTires.exe 0x007883b0 _Std_83b0@12 size=3
extern "C" void __stdcall Std_83b0(int a0, int a1, int a2) {}

// FUNCTION: SpinTires.exe 0x00791140 _Std_1140@4 size=3
extern "C" void __stdcall Std_1140(int a0) {}

// FUNCTION: SpinTires.exe 0x00791150 _Std_1150@4 size=3
extern "C" void __stdcall Std_1150(int a0) {}

// FUNCTION: SpinTires.exe 0x00791160 _Std_1160@8 size=3
extern "C" void __stdcall Std_1160(int a0, int a1) {}

// FUNCTION: SpinTires.exe 0x00799e10 _Std_9e10@4 size=3
extern "C" void __stdcall Std_9e10(int a0) {}

// FUNCTION: SpinTires.exe 0x00799e60 _Std_9e60@4 size=3
extern "C" void __stdcall Std_9e60(int a0) {}

// FUNCTION: SpinTires.exe 0x0079a850 _Std_a850@4 size=3
extern "C" void __stdcall Std_a850(int a0) {}

// FUNCTION: SpinTires.exe 0x0079a860 _Std_a860@4 size=3
extern "C" void __stdcall Std_a860(int a0) {}

// FUNCTION: SpinTires.exe 0x0079a870 _Std_a870@4 size=3
extern "C" void __stdcall Std_a870(int a0) {}

// FUNCTION: SpinTires.exe 0x0079a880 _Std_a880@4 size=3
extern "C" void __stdcall Std_a880(int a0) {}

// FUNCTION: SpinTires.exe 0x0079a890 _Std_a890@4 size=3
extern "C" void __stdcall Std_a890(int a0) {}

// FUNCTION: SpinTires.exe 0x0079a8a0 _Std_a8a0@8 size=3
extern "C" void __stdcall Std_a8a0(int a0, int a1) {}

// FUNCTION: SpinTires.exe 0x0079a8b0 _Std_a8b0@4 size=3
extern "C" void __stdcall Std_a8b0(int a0) {}

// FUNCTION: SpinTires.exe 0x0079a8c0 _Std_a8c0@8 size=3
extern "C" void __stdcall Std_a8c0(int a0, int a1) {}

// FUNCTION: SpinTires.exe 0x0079a8d0 _Std_a8d0@12 size=3
extern "C" void __stdcall Std_a8d0(int a0, int a1, int a2) {}

// FUNCTION: SpinTires.exe 0x0079a8e0 _Std_a8e0@8 size=3
extern "C" void __stdcall Std_a8e0(int a0, int a1) {}

// FUNCTION: SpinTires.exe 0x0079a8f0 _Std_a8f0@8 size=3
extern "C" void __stdcall Std_a8f0(int a0, int a1) {}

// FUNCTION: SpinTires.exe 0x0079ab70 _Std_ab70@8 size=3
extern "C" void __stdcall Std_ab70(int a0, int a1) {}

// FUNCTION: SpinTires.exe 0x0079ab80 _Std_ab80@4 size=3
extern "C" void __stdcall Std_ab80(int a0) {}

// FUNCTION: SpinTires.exe 0x0079ab90 _Std_ab90@4 size=3
extern "C" void __stdcall Std_ab90(int a0) {}

// FUNCTION: SpinTires.exe 0x0079e770 _Std_e770@4 size=3
extern "C" void __stdcall Std_e770(int a0) {}

// FUNCTION: SpinTires.exe 0x00785a20 ?Get_5a20@Read4@exe_ac@@QBEHXZ size=4
s32 Read4::Get_5a20() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007863e0 ?Get_63e0@Read4@exe_ac@@QBEHXZ size=4
s32 Read4::Get_63e0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007863f0 ?Get_63f0@Read4@exe_ac@@QBEHXZ size=4
s32 Read4::Get_63f0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00786400 ?Get_6400@Read4@exe_ac@@QBEHXZ size=4
s32 Read4::Get_6400() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00786410 ?Get_6410@Read4@exe_ac@@QBEHXZ size=4
s32 Read4::Get_6410() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00786420 ?Get_6420@Read4@exe_ac@@QBEHXZ size=4
s32 Read4::Get_6420() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00786430 ?Get_6430@Read4@exe_ac@@QBEHXZ size=4
s32 Read4::Get_6430() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00786440 ?Get_6440@Read4@exe_ac@@QBEHXZ size=4
s32 Read4::Get_6440() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00798c00 ?Get_8c00@Read4@exe_ac@@QBEHXZ size=4
s32 Read4::Get_8c00() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00798c90 ?Get_8c90@Read4@exe_ac@@QBEHXZ size=4
s32 Read4::Get_8c90() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x0079cc30 ?Get_cc30@Read4@exe_ac@@QBEHXZ size=4
s32 Read4::Get_cc30() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x0079d830 ?Get_d830@Read4@exe_ac@@QBEHXZ size=4
s32 Read4::Get_d830() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x0079c4a0 ?Get_c4a0@Read8@exe_ac@@QBEHXZ size=4
s32 Read8::Get_c4a0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007896d0 ?Get_96d0@Read10@exe_ac@@QBEHXZ size=4
s32 Read10::Get_96d0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x0079e760 ?Get_e760@Read18@exe_ac@@QBEHXZ size=4
s32 Read18::Get_e760() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x0079d140 ?Get_d140@Read1C@exe_ac@@QBEHXZ size=4
s32 Read1C::Get_d140() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x0079da20 ?Get_da20@Read1C@exe_ac@@QBEHXZ size=4
s32 Read1C::Get_da20() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00798270 ?Get_8270@Read3C@exe_ac@@QBEHXZ size=4
s32 Read3C::Get_8270() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00782270 ?Get_2270@Addr4@exe_ac@@QAEPAEXZ size=4
u8* Addr4::Get_2270() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x007822a0 ?Get_22a0@Addr4@exe_ac@@QAEPAEXZ size=4
u8* Addr4::Get_22a0() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00782190 ?Get_2190@Addr8@exe_ac@@QAEPAEXZ size=4
u8* Addr8::Get_2190() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x007823f0 ?Get_23f0@Addr8@exe_ac@@QAEPAEXZ size=4
u8* Addr8::Get_23f0() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00782210 ?Get_2210@AddrC@exe_ac@@QAEPAEXZ size=4
u8* AddrC::Get_2210() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00782240 ?Get_2240@AddrC@exe_ac@@QAEPAEXZ size=4
u8* AddrC::Get_2240() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00782360 ?Get_2360@AddrC@exe_ac@@QAEPAEXZ size=4
u8* AddrC::Get_2360() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00782480 ?Get_2480@AddrC@exe_ac@@QAEPAEXZ size=4
u8* AddrC::Get_2480() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x007820f0 ?Get_20f0@Addr10@exe_ac@@QAEPAEXZ size=4
u8* Addr10::Get_20f0() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00782180 ?Get_2180@Addr10@exe_ac@@QAEPAEXZ size=4
u8* Addr10::Get_2180() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x007822d0 ?Get_22d0@Addr10@exe_ac@@QAEPAEXZ size=4
u8* Addr10::Get_22d0() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00782420 ?Get_2420@Addr10@exe_ac@@QAEPAEXZ size=4
u8* Addr10::Get_2420() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x007824b0 ?Get_24b0@Addr10@exe_ac@@QAEPAEXZ size=4
u8* Addr10::Get_24b0() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00788840 ?Get_8840@Addr10@exe_ac@@QAEPAEXZ size=4
u8* Addr10::Get_8840() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x0079eff0 ?Get_eff0@Addr10@exe_ac@@QAEPAEXZ size=4
u8* Addr10::Get_eff0() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00782300 ?Get_2300@Addr14@exe_ac@@QAEPAEXZ size=4
u8* Addr14::Get_2300() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00782330 ?Get_2330@Addr14@exe_ac@@QAEPAEXZ size=4
u8* Addr14::Get_2330() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00782390 ?Get_2390@Addr14@exe_ac@@QAEPAEXZ size=4
u8* Addr14::Get_2390() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00784670 ?Get_4670@Addr20@exe_ac@@QAEPAEXZ size=4
u8* Addr20::Get_4670() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x007821d0 ?Get_21d0@Addr30@exe_ac@@QAEPAEXZ size=4
u8* Addr30::Get_21d0() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00782450 ?Get_2450@Addr40@exe_ac@@QAEPAEXZ size=4
u8* Addr40::Get_2450() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00788910 ?Get_8910@Addr44@exe_ac@@QAEPAEXZ size=4
u8* Addr44::Get_8910() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00788920 ?Get_8920@Addr44@exe_ac@@QAEPAEXZ size=4
u8* Addr44::Get_8920() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x007823c0 ?Get_23c0@Addr50@exe_ac@@QAEPAEXZ size=4
u8* Addr50::Get_23c0() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x007821e0 ?Get_21e0@Addr70@exe_ac@@QAEPAEXZ size=4
u8* Addr70::Get_21e0() {
    return &m_value;
}


// ---------------------------------------------------------------------------
// Field views and constant results, second stratum.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007800b0 ?Const_00b0@exe_ac@@YAHXZ size=6
int Const_00b0() {
    return 0xc0;
}

// FUNCTION: SpinTires.exe 0x00780130 ?Const_0130@exe_ac@@YAHXZ size=6
int Const_0130() {
    return 0x6;
}

// FUNCTION: SpinTires.exe 0x00780c60 ?Const_0c60@exe_ac@@YAHXZ size=6
int Const_0c60() {
    return 0x148;
}

// FUNCTION: SpinTires.exe 0x00780de0 ?Const_0de0@exe_ac@@YAHXZ size=6
int Const_0de0() {
    return 0x7;
}

// FUNCTION: SpinTires.exe 0x00782910 ?Const_2910@exe_ac@@YAHXZ size=6
int Const_2910() {
    return 0xc;
}

// FUNCTION: SpinTires.exe 0x00783030 ?Const_3030@exe_ac@@YAHXZ size=6
int Const_3030() {
    return 0xb4;
}

// FUNCTION: SpinTires.exe 0x0079c600 ?Const_c600@exe_ac@@YAHXZ size=6
int Const_c600() {
    return 0x65;
}

// FUNCTION: SpinTires.exe 0x0079d240 ?Const_d240@exe_ac@@YAHXZ size=6
int Const_d240() {
    return 0x64;
}

// FUNCTION: SpinTires.exe 0x0079f090 ?Const_f090@exe_ac@@YAHXZ size=6
int Const_f090() {
    return 0x16;
}

// FUNCTION: SpinTires.exe 0x0079fdb0 ?Const_fdb0@exe_ac@@YAHXZ size=6
int Const_fdb0() {
    return 0xa0;
}

// FUNCTION: SpinTires.exe 0x0079fe50 ?Const_fe50@exe_ac@@YAHXZ size=6
int Const_fe50() {
    return 0x3;
}

// FUNCTION: SpinTires.exe 0x00787d90 ?Init_7d90@VtSetA@exe_ac@@QAEXXZ size=7
// RELOC: 0x02 DIR32 _g_AcVtblJ
void VtSetA::Init_7d90() {
    m_vtbl = &g_AcVtblJ;
}

// FUNCTION: SpinTires.exe 0x007883f0 ?Init_83f0@VtSetA@exe_ac@@QAEXXZ size=7
// RELOC: 0x02 DIR32 _g_AcVtblJ
void VtSetA::Init_83f0() {
    m_vtbl = &g_AcVtblJ;
}

// FUNCTION: SpinTires.exe 0x00788740 ?Init_8740@VtSetA@exe_ac@@QAEXXZ size=7
// RELOC: 0x02 DIR32 _g_AcVtblJ
void VtSetA::Init_8740() {
    m_vtbl = &g_AcVtblJ;
}

// FUNCTION: SpinTires.exe 0x00789920 ?Init_9920@VtSetA@exe_ac@@QAEXXZ size=7
// RELOC: 0x02 DIR32 _g_AcVtblJ
void VtSetA::Init_9920() {
    m_vtbl = &g_AcVtblJ;
}

// FUNCTION: SpinTires.exe 0x00791180 ?Init_1180@VtSetA@exe_ac@@QAEXXZ size=7
// RELOC: 0x02 DIR32 _g_AcVtblJ
void VtSetA::Init_1180() {
    m_vtbl = &g_AcVtblJ;
}

// FUNCTION: SpinTires.exe 0x00799a00 ?Init_9a00@VtSetA@exe_ac@@QAEXXZ size=7
// RELOC: 0x02 DIR32 _g_AcVtblJ
void VtSetA::Init_9a00() {
    m_vtbl = &g_AcVtblJ;
}

// FUNCTION: SpinTires.exe 0x00799bf0 ?Init_9bf0@VtSetA@exe_ac@@QAEXXZ size=7
// RELOC: 0x02 DIR32 _g_AcVtblJ
void VtSetA::Init_9bf0() {
    m_vtbl = &g_AcVtblJ;
}

// FUNCTION: SpinTires.exe 0x00799df0 ?Init_9df0@VtSetA@exe_ac@@QAEXXZ size=7
// RELOC: 0x02 DIR32 _g_AcVtblB
void VtSetA::Init_9df0() {
    m_vtbl = &g_AcVtblB;
}

// FUNCTION: SpinTires.exe 0x00799e00 ?Init_9e00@VtSetA@exe_ac@@QAEXXZ size=7
// RELOC: 0x02 DIR32 _g_AcVtblC
void VtSetA::Init_9e00() {
    m_vtbl = &g_AcVtblC;
}

// FUNCTION: SpinTires.exe 0x0079cd60 ?Init_cd60@VtSetA@exe_ac@@QAEXXZ size=7
// RELOC: 0x02 DIR32 _g_AcVtblJ
void VtSetA::Init_cd60() {
    m_vtbl = &g_AcVtblJ;
}

// FUNCTION: SpinTires.exe 0x0078a810 ?Get_a810@FloatRead12@exe_ac@@QBEMXZ size=4
float FloatRead12::Get_a810() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007999a0 ?Get_99a0@FloatRead20@exe_ac@@QBEMXZ size=4
float FloatRead20::Get_99a0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00783050 ?Get_3050@FloatReadBC@exe_ac@@QBEMXZ size=7
float FloatReadBC::Get_3050() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00780c80 ?Get_0c80@FloatRead150@exe_ac@@QBEMXZ size=7
float FloatRead150::Get_0c80() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00789a20 ?Get_9a20@FloatRead1AC@exe_ac@@QBEMXZ size=7
float FloatRead1AC::Get_9a20() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x0078a7d0 ?Get_a7d0@WordAt94@exe_ac@@QBEHXZ size=7
s32 WordAt94::Get_a7d0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00780d30 ?Get_0d30@WordAtF0@exe_ac@@QBEHXZ size=7
s32 WordAtF0::Get_0d30() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00780db0 ?Get_0db0@WordAtF4@exe_ac@@QBEHXZ size=7
s32 WordAtF4::Get_0db0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00780d90 ?Get_0d90@WordAtF8@exe_ac@@QBEHXZ size=7
s32 WordAtF8::Get_0d90() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00782fd0 _StoreOne_2fd0@4 size=10
void __stdcall StoreOne_2fd0(u8* p) {
    *p = 1;
}

// FUNCTION: SpinTires.exe 0x0079d130 _StoreOne_d130@4 size=10
void __stdcall StoreOne_d130(u8* p) {
    *p = 1;
}

// FUNCTION: SpinTires.exe 0x0079da10 _StoreOne_da10@4 size=10
void __stdcall StoreOne_da10(u8* p) {
    *p = 1;
}


// FUNCTION: SpinTires.exe 0x00785c40 ?Dispatch@DispatchA@exe_ac@@QAEXHH@Z size=18
void DispatchA::Dispatch(s32 a, s32 b) {
    s32 scaled = b << 5;
    m_target->m_fn(a, scaled);
}

// FUNCTION: SpinTires.exe 0x00785c70 ?Dispatch@DispatchB@exe_ac@@QAEXHH@Z size=18
void DispatchB::Dispatch(s32 a, s32 b) {
    DispatchTarget* target = m_target;
    target->m_fn(a, b << 4);
}

// FUNCTION: SpinTires.exe 0x0078ab00 ?Dispatch@DispatchC@exe_ac@@QAEXHH@Z size=19
void DispatchC::Dispatch(s32 a, s32 b) {
    m_target->m_fn(a, b * 2 * 2);
}

// FUNCTION: SpinTires.exe 0x007886f0 ?NotifyA@exe_ac@@YIXPAUCallHolder@1@@Z size=13
void __fastcall NotifyA(CallHolder* holder) {
    if (holder) {
        holder->m_obj->m_fn(1);
    }
}

// FUNCTION: SpinTires.exe 0x00789d50 ?NotifyB@exe_ac@@YIXPAUCallHolder@1@@Z size=13
void __fastcall NotifyB(CallHolder* holder) {
    if (holder) {
        holder->m_obj->m_fn(1);
    }
}

// FUNCTION: SpinTires.exe 0x00784870 ?Thunk_4870@exe_ac@@YAXXZ size=5
// RELOC: 0x01 REL32 _Fn595340
void Thunk_4870() {
    Fn595340();
}

// FUNCTION: SpinTires.exe 0x00784880 ?Thunk_4880@exe_ac@@YAXXZ size=5
// RELOC: 0x01 REL32 _Fn5953e0
void Thunk_4880() {
    Fn5953e0();
}

// FUNCTION: SpinTires.exe 0x00785a70 ?Thunk_5a70@exe_ac@@YAXXZ size=5
// RELOC: 0x01 REL32 _Fn595590
void Thunk_5a70() {
    Fn595590();
}

// FUNCTION: SpinTires.exe 0x00785c90 ?Set_5c90@FluentByteC@exe_ac@@QAEPAU12@XZ size=6
FluentByteC* FluentByteC::Set_5c90() {
    m_00 = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0078ed00 ?Set_ed00@FluentByteC@exe_ac@@QAEPAU12@XZ size=6
FluentByteC* FluentByteC::Set_ed00() {
    m_00 = 0x0d;
    return this;
}

// FUNCTION: SpinTires.exe 0x0078ed10 ?Set_ed10@FluentByteC@exe_ac@@QAEPAU12@XZ size=6
FluentByteC* FluentByteC::Set_ed10() {
    m_00 = 3;
    return this;
}

// FUNCTION: SpinTires.exe 0x00792960 ?Set_2960@FluentByteC@exe_ac@@QAEPAU12@XZ size=6
FluentByteC* FluentByteC::Set_2960() {
    m_00 = 0x12;
    return this;
}

// FUNCTION: SpinTires.exe 0x0079f000 ?Set_f000@FluentByteC@exe_ac@@QAEPAU12@XZ size=6
FluentByteC* FluentByteC::Set_f000() {
    m_00 = 0x24;
    return this;
}

// FUNCTION: SpinTires.exe 0x007821c0 ?Get_21c0@Addr90@exe_ac@@QAEPAEXZ size=7
u8* Addr90::Get_21c0() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00780cb0 ?Get_0cb0@ByteField14B@exe_ac@@QBEHXZ size=10
s32 ByteField14B::Get_0cb0() const {
    return m_value >> 1;
}

// FUNCTION: SpinTires.exe 0x00780c90 ?Set_0c90@ByteField14B@exe_ac@@QAEPAU12@H@Z size=19
ByteField14B* ByteField14B::Set_0c90(s32 bit) {
    m_value = (u8)(1 << bit);
    return this;
}

// FUNCTION: SpinTires.exe 0x00783080 ?Get_3080@ByteFieldB7@exe_ac@@QBEHXZ size=10
s32 ByteFieldB7::Get_3080() const {
    return m_value >> 1;
}

// FUNCTION: SpinTires.exe 0x00783060 ?Set_3060@ByteFieldB7@exe_ac@@QAEPAU12@H@Z size=19
ByteFieldB7* ByteFieldB7::Set_3060(s32 bit) {
    m_value = (u8)(1 << bit);
    return this;
}

// FUNCTION: SpinTires.exe 0x007883a0 _StoreZero_883a0@12 size=10
void __stdcall StoreZero_883a0(u8* p, int, int) {
    *p = 0;
}

// FUNCTION: SpinTires.exe 0x0079e780 _ZeroB_9e780@8 size=5
int __stdcall ZeroB_9e780(int, int) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00780c70 ?Set@FloatSet150@exe_ac@@QAEXM@Z size=13
void FloatSet150::Set(float value) {
    m_150 = value;
}

// FUNCTION: SpinTires.exe 0x00783040 ?Set@FloatSetBC@exe_ac@@QAEXM@Z size=13
void FloatSetBC::Set(float value) {
    m_bc = value;
}

// FUNCTION: SpinTires.exe 0x00781110 ?Get@FloatOut154@exe_ac@@QBEHPAM@Z size=17
s32 FloatOut154::Get(float* out) const {
    *out = m_154;
    return 0;
}

// FUNCTION: SpinTires.exe 0x00783210 ?Get@FloatOutC0@exe_ac@@QBEHPAM@Z size=17
s32 FloatOutC0::Get(float* out) const {
    *out = m_c0;
    return 0;
}

// FUNCTION: SpinTires.exe 0x00780110 _InitPair_0110@8 size=20
void __stdcall InitPair_0110(int, InitPairA* p) {
    p->m_04 = 8;
    p->m_00 = 0x48;
}

// FUNCTION: SpinTires.exe 0x00780ce0 _InitPair_0ce0@8 size=20
void __stdcall InitPair_0ce0(int, InitPairA* p) {
    p->m_04 = 0x0c;
    p->m_00 = 0x80;
}

// FUNCTION: SpinTires.exe 0x0079f0c0 _InitPair_f0c0@8 size=20
void __stdcall InitPair_f0c0(int, InitPairA* p) {
    p->m_04 = 1;
    p->m_00 = 0x20;
}

// FUNCTION: SpinTires.exe 0x0079fe30 _InitPair_fe30@8 size=20
void __stdcall InitPair_fe30(int, InitPairA* p) {
    p->m_04 = 7;
    p->m_00 = 0x3c;
}

// FUNCTION: SpinTires.exe 0x0078a7e0 ?Get_8a7e0@WordAt20A@exe_ac@@QBEHXZ size=5
s32 WordAt20A::Get_8a7e0() const {
    return m_20;
}

// FUNCTION: SpinTires.exe 0x00785a80 ?Swap_5a80@exe_ac@@YAXPAH0@Z size=19
void Swap_5a80(s32* a, s32* b) {
    s32 t = *a;
    *a = *b;
    *b = t;
}

// FUNCTION: SpinTires.exe 0x0078a930 ?Swap_a930@exe_ac@@YAXPAH0@Z size=19
void Swap_a930(s32* a, s32* b) {
    s32 t = *a;
    *a = *b;
    *b = t;
}

// FUNCTION: SpinTires.exe 0x00792fd0 ?Swap_2fd0@exe_ac@@YAXPAH0@Z size=19
void Swap_2fd0(s32* a, s32* b) {
    s32 t = *a;
    *a = *b;
    *b = t;
}

// FUNCTION: SpinTires.exe 0x00792ff0 ?Swap_2ff0@exe_ac@@YAXPAH0@Z size=19
void Swap_2ff0(s32* a, s32* b) {
    s32 t = *a;
    *a = *b;
    *b = t;
}

// FUNCTION: SpinTires.exe 0x00780140 ?Sqrt_0140@exe_ac@@YAMM@Z size=18
float Sqrt_0140(float x) {
    float t = sqrtf(x);
    return t;
}

// FUNCTION: SpinTires.exe 0x00780e20 ?Sqrt_0e20@exe_ac@@YAMM@Z size=18
float Sqrt_0e20(float x) {
    float t = sqrtf(x);
    return t;
}

// FUNCTION: SpinTires.exe 0x00782870 ?Sqrt_2870@exe_ac@@YAMM@Z size=18
float Sqrt_2870(float x) {
    float t = sqrtf(x);
    return t;
}

// FUNCTION: SpinTires.exe 0x00783120 ?Sqrt_3120@exe_ac@@YAMM@Z size=18
float Sqrt_3120(float x) {
    float t = sqrtf(x);
    return t;
}

// FUNCTION: SpinTires.exe 0x007888f0 ?Sqrt_88f0@exe_ac@@YAMM@Z size=18
float Sqrt_88f0(float x) {
    float t = sqrtf(x);
    return t;
}

// FUNCTION: SpinTires.exe 0x00793050 ?Sqrt_3050@exe_ac@@YAMM@Z size=18
float Sqrt_3050(float x) {
    float t = sqrtf(x);
    return t;
}

// FUNCTION: SpinTires.exe 0x0079d200 ?Sqrt_d200@exe_ac@@YAMM@Z size=18
float Sqrt_d200(float x) {
    float t = sqrtf(x);
    return t;
}

// FUNCTION: SpinTires.exe 0x0079f010 ?Sqrt_f010@exe_ac@@YAMM@Z size=18
float Sqrt_f010(float x) {
    float t = sqrtf(x);
    return t;
}

// FUNCTION: SpinTires.exe 0x0079fe60 ?Sqrt_fe60@exe_ac@@YAMM@Z size=18
float Sqrt_fe60(float x) {
    float t = sqrtf(x);
    return t;
}

// FUNCTION: SpinTires.exe 0x00780160 ?InvSqrt_0160@exe_ac@@YAMM@Z size=30
float InvSqrt_0160(float x) {
    float t = sqrtf(x);
    t = 1.0f / t;
    return t;
}

// FUNCTION: SpinTires.exe 0x00780e40 ?InvSqrt_0e40@exe_ac@@YAMM@Z size=30
float InvSqrt_0e40(float x) {
    float t = sqrtf(x);
    t = 1.0f / t;
    return t;
}

// FUNCTION: SpinTires.exe 0x00782890 ?InvSqrt_2890@exe_ac@@YAMM@Z size=30
float InvSqrt_2890(float x) {
    float t = sqrtf(x);
    t = 1.0f / t;
    return t;
}

// FUNCTION: SpinTires.exe 0x00783140 ?InvSqrt_3140@exe_ac@@YAMM@Z size=30
float InvSqrt_3140(float x) {
    float t = sqrtf(x);
    t = 1.0f / t;
    return t;
}

// FUNCTION: SpinTires.exe 0x0079d220 ?InvSqrt_d220@exe_ac@@YAMM@Z size=30
float InvSqrt_d220(float x) {
    float t = sqrtf(x);
    t = 1.0f / t;
    return t;
}

// FUNCTION: SpinTires.exe 0x0079f030 ?InvSqrt_f030@exe_ac@@YAMM@Z size=30
float InvSqrt_f030(float x) {
    float t = sqrtf(x);
    t = 1.0f / t;
    return t;
}

// FUNCTION: SpinTires.exe 0x0079fe80 ?InvSqrt_fe80@exe_ac@@YAMM@Z size=30
float InvSqrt_fe80(float x) {
    float t = sqrtf(x);
    t = 1.0f / t;
    return t;
}


// FUNCTION: SpinTires.exe 0x00789580 ?MulSqrt_9580@exe_ac@@YAMMM@Z size=30
float MulSqrt_9580(float a, float b) {
    a = a * b;
    a = sqrtf(a);
    return a;
}

// FUNCTION: SpinTires.exe 0x007895a0 ?MulSqrt_95a0@exe_ac@@YAMMM@Z size=30
float MulSqrt_95a0(float a, float b) {
    a = a * b;
    a = sqrtf(a);
    return a;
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
//
// Newly claimed near-matches (coverage pass; register/schedule class only):
//   0x00785c40  ?Dispatch@DispatchA@exe_ac@@QAEXHH@Z              78.3% (18B)
//       target: mov edx,[esp+8] / shl edx,5 / mov [esp+8],edx
//       base:   mov ecx,[esp+8] / shl ecx,5 / mov [esp+8],ecx
//       (same CFG and instructions, scaled argument allocated to ecx not edx)
//   0x00785c70  ?Dispatch@DispatchB@exe_ac@@QAEXHH@Z              78.3% (18B)
//       same register residue as DispatchA (shl edx,4).
//   0x0078ab00  ?Dispatch@DispatchC@exe_ac@@QAEXHH@Z              31.9% (19B)
//       target: mov edx,[esp+8] / add edx,edx / add edx,edx / jmp eax
//       base:   lea edx,[ecx*4] (x*2*2 folded to an lea)
//   0x007886f0  ?NotifyA@exe_ac@@YIXPAUCallHolder@1@@Z            98.6% (13B)
//       target: mov edx,[eax] / call edx
//       base:   mov ecx,[eax] / call ecx (function pointer temp register)
//   0x00789d50  ?NotifyB@exe_ac@@YIXPAUCallHolder@1@@Z            98.6% (13B)
//       same register residue as NotifyA.
//
// Not attempted in this unit (unit is complete:false): the FCMOV/FUCOMI select
// family (never emitted by MSVC 9.0 SP1 from C++ - docs/walls.md / PROJECT.md
// §5.8), the large multi-vtable constructors and the 238-byte FP matrix
// helpers in 0x0078xxxx / 0x00784xxx, and the remaining mid-size functions in
// the range. The fcmov sites are 0x00780df0, 0x007830f0, 0x007888d0,
// 0x007895c0, 0x00791a90, 0x00791ab0, 0x00793010, 0x00793030, 0x0079ac20,
// 0x0079ac40, 0x0079b320, 0x0079bdd0, 0x0079bdf0.

// ---------------------------------------------------------------------------
// Second pass (coverage): verified template families in 0x0078..0x0079.
// ---------------------------------------------------------------------------

// TLS dispatch family (17 sites, byte-identical). Residue: register/schedule —
#define AC_TLS_DISPATCH_DEF(NAME)                                              \
void NAME(AcTlsArg* arg) {                                                     \
    AcTlsThread* t = (AcTlsThread*)TlsGetValue(g_AcTlsIndex);                  \
    t->m_2c->Release(arg, arg->m_04);                                          \
}

void AcTlsDispatchA(AcTlsArg* arg);
void AcTlsDispatchB(AcTlsArg* arg);
void AcTlsDispatchC(AcTlsArg* arg);
void AcTlsDispatchD(AcTlsArg* arg);
void AcTlsDispatchE(AcTlsArg* arg);
void AcTlsDispatchF(AcTlsArg* arg);
void AcTlsDispatchG(AcTlsArg* arg);
void AcTlsDispatchH(AcTlsArg* arg);
void AcTlsDispatchI(AcTlsArg* arg);
void AcTlsDispatchJ(AcTlsArg* arg);
void AcTlsDispatchK(AcTlsArg* arg);
void AcTlsDispatchL(AcTlsArg* arg);
void AcTlsDispatchM(AcTlsArg* arg);
void AcTlsDispatchN(AcTlsArg* arg);
void AcTlsDispatchO(AcTlsArg* arg);
void AcTlsDispatchP(AcTlsArg* arg);
void AcTlsDispatchQ(AcTlsArg* arg);

// FUNCTION: SpinTires.exe 0x007883c0 ?AcTlsDispatchA@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchA)
// FUNCTION: SpinTires.exe 0x00788710 ?AcTlsDispatchB@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchB)
// FUNCTION: SpinTires.exe 0x00788750 ?AcTlsDispatchC@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchC)
// FUNCTION: SpinTires.exe 0x00789930 ?AcTlsDispatchD@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchD)
// FUNCTION: SpinTires.exe 0x00789d20 ?AcTlsDispatchE@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchE)
// FUNCTION: SpinTires.exe 0x00789d80 ?AcTlsDispatchF@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchF)
// FUNCTION: SpinTires.exe 0x00791880 ?AcTlsDispatchG@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchG)
// FUNCTION: SpinTires.exe 0x00791a20 ?AcTlsDispatchH@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchH)
// FUNCTION: SpinTires.exe 0x00799630 ?AcTlsDispatchI@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchI)
// FUNCTION: SpinTires.exe 0x007996d0 ?AcTlsDispatchJ@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchJ)
// FUNCTION: SpinTires.exe 0x00799bc0 ?AcTlsDispatchK@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchK)
// FUNCTION: SpinTires.exe 0x00799c00 ?AcTlsDispatchL@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchL)
// FUNCTION: SpinTires.exe 0x0079a690 ?AcTlsDispatchM@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchM)
// FUNCTION: SpinTires.exe 0x0079a7e0 ?AcTlsDispatchN@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchN)
// FUNCTION: SpinTires.exe 0x0079ce50 ?AcTlsDispatchO@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchO)
// FUNCTION: SpinTires.exe 0x0079d150 ?AcTlsDispatchP@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchP)
// FUNCTION: SpinTires.exe 0x0079da30 ?AcTlsDispatchQ@exe_ac@@YAXPAUAcTlsArg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_DISPATCH_DEF(AcTlsDispatchQ)

// ---------------------------------------------------------------------------
// 12-float zeroing (4 sites, 44B, MATCH).
// ---------------------------------------------------------------------------
#define AC_ZERO12_DEF(NAME)                                                    \
void __stdcall NAME(AcVec12* out) {                                            \
    out->m_00 = 0.0f; out->m_04 = 0.0f; out->m_08 = 0.0f; out->m_0c = 0.0f;   \
    out->m_10 = 0.0f; out->m_14 = 0.0f; out->m_18 = 0.0f; out->m_1c = 0.0f;   \
    out->m_20 = 0.0f; out->m_24 = 0.0f; out->m_28 = 0.0f; out->m_2c = 0.0f;   \
}

// FUNCTION: SpinTires.exe 0x0079a9b0 ?AcZero12A@exe_ac@@YGXPAUAcVec12@1@@Z size=44
AC_ZERO12_DEF(AcZero12A)
// FUNCTION: SpinTires.exe 0x0079a9e0 ?AcZero12B@exe_ac@@YGXPAUAcVec12@1@@Z size=44
AC_ZERO12_DEF(AcZero12B)
// FUNCTION: SpinTires.exe 0x0079aa10 ?AcZero12C@exe_ac@@YGXPAUAcVec12@1@@Z size=44
AC_ZERO12_DEF(AcZero12C)
// FUNCTION: SpinTires.exe 0x0079aa40 ?AcZero12D@exe_ac@@YGXPAUAcVec12@1@@Z size=44
AC_ZERO12_DEF(AcZero12D)

// ---------------------------------------------------------------------------
// Zero 12 floats then broadcast m_c0 to slots 0, 5, 10 (4 sites, 66B).
// Residue: DSE — target retains fst [eax+0] / fst [eax+0x14] that base removes.
// ---------------------------------------------------------------------------
#define AC_ZERO_DIAG_DEF(CLS)                                                  \
struct CLS {                                                                   \
    u8 m_pad00[0xc0];                                                          \
    float m_c0;                                                                \
    void ZeroDiag(AcVec12* out);                                               \
};                                                                             \
DECOMP_OFFSET_ASSERT(CLS, m_c0, 0xc0);                                         \
void CLS::ZeroDiag(AcVec12* out) {                                             \
    float v = m_c0;                                                            \
    out->m_00 = 0.0f; out->m_04 = 0.0f; out->m_08 = 0.0f; out->m_0c = 0.0f;   \
    out->m_10 = 0.0f; out->m_14 = 0.0f; out->m_18 = 0.0f; out->m_1c = 0.0f;   \
    out->m_20 = 0.0f; out->m_24 = 0.0f; out->m_28 = 0.0f; out->m_2c = 0.0f;   \
    out->m_00 = v;                                                             \
    out->m_14 = v;                                                             \
    out->m_28 = v;                                                             \
}

// FUNCTION: SpinTires.exe 0x0079ae20 ?ZeroDiag@AcZeroDiagA@exe_ac@@QAEXPAUAcVec12@2@@Z size=66
AC_ZERO_DIAG_DEF(AcZeroDiagA)
// FUNCTION: SpinTires.exe 0x0079ae70 ?ZeroDiag@AcZeroDiagB@exe_ac@@QAEXPAUAcVec12@2@@Z size=66
AC_ZERO_DIAG_DEF(AcZeroDiagB)
// FUNCTION: SpinTires.exe 0x0079bfd0 ?ZeroDiag@AcZeroDiagC@exe_ac@@QAEXPAUAcVec12@2@@Z size=66
AC_ZERO_DIAG_DEF(AcZeroDiagC)
// FUNCTION: SpinTires.exe 0x0079c020 ?ZeroDiag@AcZeroDiagD@exe_ac@@QAEXPAUAcVec12@2@@Z size=66
AC_ZERO_DIAG_DEF(AcZeroDiagD)

// ---------------------------------------------------------------------------
// 3-word swap (6 sites, 41B, MATCH).
// ---------------------------------------------------------------------------
#define AC_SWAP3_DEF(CLS)                                                      \
struct CLS {                                                                   \
    s32 m_00; s32 m_04; s32 m_08;                                              \
    void Swap(CLS* other);                                                     \
};                                                                             \
DECOMP_OFFSET_ASSERT(CLS, m_04, 0x04);                                         \
DECOMP_OFFSET_ASSERT(CLS, m_08, 0x08);                                         \
void CLS::Swap(CLS* other) {                                                   \
    s32 t0 = m_00; m_00 = other->m_00; other->m_00 = t0;                       \
    s32 t1 = m_04; m_04 = other->m_04; other->m_04 = t1;                       \
    s32 t2 = m_08; m_08 = other->m_08; other->m_08 = t2;                       \
}

// FUNCTION: SpinTires.exe 0x007859b0 ?Swap@AcSwap3A@exe_ac@@QAEXPAU12@@Z size=41
AC_SWAP3_DEF(AcSwap3A)
// FUNCTION: SpinTires.exe 0x00785a40 ?Swap@AcSwap3B@exe_ac@@QAEXPAU12@@Z size=41
AC_SWAP3_DEF(AcSwap3B)
// FUNCTION: SpinTires.exe 0x0078a880 ?Swap@AcSwap3C@exe_ac@@QAEXPAU12@@Z size=41
AC_SWAP3_DEF(AcSwap3C)
// FUNCTION: SpinTires.exe 0x0078a8c0 ?Swap@AcSwap3D@exe_ac@@QAEXPAU12@@Z size=41
AC_SWAP3_DEF(AcSwap3D)
// FUNCTION: SpinTires.exe 0x00798c30 ?Swap@AcSwap3E@exe_ac@@QAEXPAU12@@Z size=41
AC_SWAP3_DEF(AcSwap3E)
// FUNCTION: SpinTires.exe 0x00798dd0 ?Swap@AcSwap3F@exe_ac@@QAEXPAU12@@Z size=41
AC_SWAP3_DEF(AcSwap3F)

// ---------------------------------------------------------------------------
// Touch + TLS release family (49B init-call form, 50B vtable-store form).
// ---------------------------------------------------------------------------
extern "C" void __fastcall FUN_00782920(void* self);
extern "C" void __fastcall FUN_00787d90(void* self);
extern "C" void __fastcall FUN_00789ca0(void* self);
extern "C" void __fastcall FUN_00789460(void* self);
extern "C" void __fastcall FUN_007915e0(void* self);
extern "C" void __fastcall FUN_0075e240(void* self);
extern "C" void __fastcall FUN_0079a470(void* self);
extern "C" void __fastcall FUN_0079c7b0(void* self);
extern "C" void __fastcall FUN_0079d3c0(void* self);

#define AC_TOUCH_INIT_DEF(CLS, INITFN)                                         \
struct CLS {                                                                   \
    u8 m_pad00[0x04];                                                          \
    u16 m_id;                                                                  \
    u8 m_pad06[0x02];                                                          \
    CLS* Touch(u8 flag);                                                       \
};                                                                             \
DECOMP_OFFSET_ASSERT(CLS, m_id, 0x04);                                         \
CLS* CLS::Touch(u8 flag) {                                                     \
    INITFN(this);                                                              \
    if (flag & 1) {                                                            \
        AcTlsThread* t = (AcTlsThread*)TlsGetValue(g_AcTlsIndex);             \
        t->m_2c->Release((AcTlsArg*)this, m_id);                               \
    }                                                                          \
    return this;                                                               \
}

// FUNCTION: SpinTires.exe 0x00782fe0 ?Touch@AcTouchA@exe_ac@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_00782920@4
// RELOC: 0x10 DIR32 _g_AcTlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AC_TOUCH_INIT_DEF(AcTouchA, FUN_00782920)
// FUNCTION: SpinTires.exe 0x00788800 ?Touch@AcTouchB@exe_ac@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_00787d90@4
// RELOC: 0x10 DIR32 _g_AcTlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AC_TOUCH_INIT_DEF(AcTouchB, FUN_00787d90)
// FUNCTION: SpinTires.exe 0x00789db0 ?Touch@AcTouchC@exe_ac@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_00789ca0@4
// RELOC: 0x10 DIR32 _g_AcTlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AC_TOUCH_INIT_DEF(AcTouchC, FUN_00789ca0)
// FUNCTION: SpinTires.exe 0x00789df0 ?Touch@AcTouchD@exe_ac@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_00789460@4
// RELOC: 0x10 DIR32 _g_AcTlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AC_TOUCH_INIT_DEF(AcTouchD, FUN_00789460)
// FUNCTION: SpinTires.exe 0x00791a50 ?Touch@AcTouchE@exe_ac@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_007915e0@4
// RELOC: 0x10 DIR32 _g_AcTlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AC_TOUCH_INIT_DEF(AcTouchE, FUN_007915e0)
// FUNCTION: SpinTires.exe 0x00799660 ?Touch@AcTouchF@exe_ac@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_0075e240@4
// RELOC: 0x10 DIR32 _g_AcTlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AC_TOUCH_INIT_DEF(AcTouchF, FUN_0075e240)
// FUNCTION: SpinTires.exe 0x0079a6c0 ?Touch@AcTouchG@exe_ac@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_0079a470@4
// RELOC: 0x10 DIR32 _g_AcTlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AC_TOUCH_INIT_DEF(AcTouchG, FUN_0079a470)
// FUNCTION: SpinTires.exe 0x0079d1c0 ?Touch@AcTouchH@exe_ac@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_0079c7b0@4
// RELOC: 0x10 DIR32 _g_AcTlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AC_TOUCH_INIT_DEF(AcTouchH, FUN_0079c7b0)
// FUNCTION: SpinTires.exe 0x0079da60 ?Touch@AcTouchI@exe_ac@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_0079d3c0@4
// RELOC: 0x10 DIR32 _g_AcTlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AC_TOUCH_INIT_DEF(AcTouchI, FUN_0079d3c0)

#define AC_TOUCH_VT_DEF(CLS)                                                   \
struct CLS {                                                                   \
    void* m_vtbl;                                                              \
    u16 m_id;                                                                  \
    u8 m_pad06[0x02];                                                          \
    CLS* Touch(u8 flag);                                                       \
};                                                                             \
DECOMP_OFFSET_ASSERT(CLS, m_id, 0x04);                                         \
CLS* CLS::Touch(u8 flag) {                                                     \
    m_vtbl = &g_AcVtblJ;                                                       \
    if (flag & 1) {                                                            \
        AcTlsThread* t = (AcTlsThread*)TlsGetValue(g_AcTlsIndex);             \
        t->m_2c->Release((AcTlsArg*)this, m_id);                               \
    }                                                                          \
    return this;                                                               \
}

// FUNCTION: SpinTires.exe 0x00788780 ?Touch@AcTouchVtA@exe_ac@@QAEPAU12@E@Z size=50
// RELOC: 0xa DIR32 _g_AcVtblJ
// RELOC: 0x11 DIR32 _g_AcTlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
AC_TOUCH_VT_DEF(AcTouchVtA)
// FUNCTION: SpinTires.exe 0x007887c0 ?Touch@AcTouchVtB@exe_ac@@QAEPAU12@E@Z size=50
// RELOC: 0xa DIR32 _g_AcVtblJ
// RELOC: 0x11 DIR32 _g_AcTlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
AC_TOUCH_VT_DEF(AcTouchVtB)
// FUNCTION: SpinTires.exe 0x00789960 ?Touch@AcTouchVtC@exe_ac@@QAEPAU12@E@Z size=50
// RELOC: 0xa DIR32 _g_AcVtblJ
// RELOC: 0x11 DIR32 _g_AcTlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
AC_TOUCH_VT_DEF(AcTouchVtC)
// FUNCTION: SpinTires.exe 0x007918b0 ?Touch@AcTouchVtD@exe_ac@@QAEPAU12@E@Z size=50
// RELOC: 0xa DIR32 _g_AcVtblJ
// RELOC: 0x11 DIR32 _g_AcTlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
AC_TOUCH_VT_DEF(AcTouchVtD)
// FUNCTION: SpinTires.exe 0x00799700 ?Touch@AcTouchVtE@exe_ac@@QAEPAU12@E@Z size=50
// RELOC: 0xa DIR32 _g_AcVtblJ
// RELOC: 0x11 DIR32 _g_AcTlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
AC_TOUCH_VT_DEF(AcTouchVtE)
// FUNCTION: SpinTires.exe 0x00799c30 ?Touch@AcTouchVtF@exe_ac@@QAEPAU12@E@Z size=50
// RELOC: 0xa DIR32 _g_AcVtblJ
// RELOC: 0x11 DIR32 _g_AcTlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
AC_TOUCH_VT_DEF(AcTouchVtF)
// FUNCTION: SpinTires.exe 0x00799c70 ?Touch@AcTouchVtG@exe_ac@@QAEPAU12@E@Z size=50
// RELOC: 0xa DIR32 _g_AcVtblJ
// RELOC: 0x11 DIR32 _g_AcTlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
AC_TOUCH_VT_DEF(AcTouchVtG)
// FUNCTION: SpinTires.exe 0x0079ce80 ?Touch@AcTouchVtH@exe_ac@@QAEPAU12@E@Z size=50
// RELOC: 0xa DIR32 _g_AcVtblJ
// RELOC: 0x11 DIR32 _g_AcTlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
AC_TOUCH_VT_DEF(AcTouchVtH)


// ---------------------------------------------------------------------------
// Second pass (coverage): vector capacity growth family (FUN_005973d0).
// ---------------------------------------------------------------------------
#define AC_GROW_DECL(CLS)                                                      \
struct CLS {                                                                   \
    u8* m_first;                                                               \
    int m_count;                                                               \
    u32 m_cap;                                                                 \
    void GrowCount(void* alloc, int count);                                    \
    void GrowCountGlobal(int count);                                           \
    int ReserveRet(void* alloc, int count);                                    \
    int ReserveSimple(void* alloc, int count);                                 \
    int ReserveSimpleGlobal(int count);                                        \
    u8* Append(void* alloc, int n);                                            \
    u8* AppendGlobal(int n);                                                   \
};                                                                             \
DECOMP_OFFSET_ASSERT(CLS, m_count, 0x04);                                      \
DECOMP_OFFSET_ASSERT(CLS, m_cap, 0x08);

#define AC_GROW_COUNT_DEF(CLS, ELEM)                                           \
void CLS::GrowCount(void* alloc, int count) {                                   \
    int cap = m_cap & 0x3fffffff;                                              \
    if (cap < count) {                                                         \
        cap += cap;                                                            \
        if (count >= cap) {                                                    \
            cap = count;                                                       \
        }                                                                      \
        FUN_005973d0(alloc, this, cap, ELEM);                                  \
    }                                                                          \
    m_count = count;                                                           \
}

#define AC_GROW_COUNT_GLOBAL_DEF(CLS, ELEM)                                    \
void CLS::GrowCountGlobal(int count) {                                         \
    int cap = m_cap & 0x3fffffff;                                              \
    if (cap < count) {                                                         \
        cap += cap;                                                            \
        if (count >= cap) {                                                    \
            cap = count;                                                       \
        }                                                                      \
        FUN_005973d0((void*)0x00c9d034, this, cap, ELEM);                      \
    }                                                                          \
    m_count = count;                                                           \
}

#define AC_RESERVE_RET_DEF(CLS, ELEM)                                          \
int CLS::ReserveRet(void* alloc, int count) {                                   \
    int cap = m_cap & 0x3fffffff;                                              \
    if (cap < count) {                                                         \
        cap += cap;                                                            \
        if (count >= cap) {                                                    \
            cap = count;                                                       \
        }                                                                      \
        return FUN_005973d0(alloc, this, cap, ELEM);                           \
    }                                                                          \
    return 0;                                                                  \
}

#define AC_RESERVE_SIMPLE_DEF(CLS, ELEM)                                       \
int CLS::ReserveSimple(void* alloc, int count) {                                \
    int cap = m_cap & 0x3fffffff;                                              \
    if (cap < count) {                                                         \
        return FUN_005973d0(alloc, this, count, ELEM);                         \
    }                                                                          \
    return 0;                                                                  \
}

#define AC_RESERVE_SIMPLE_GLOBAL_DEF(CLS, ELEM)                                \
int CLS::ReserveSimpleGlobal(int count) {                                      \
    int cap = m_cap & 0x3fffffff;                                              \
    if (cap < count) {                                                         \
        return FUN_005973d0((void*)0x00c9d034, this, count, ELEM);             \
    }                                                                          \
    return 0;                                                                  \
}

#define AC_APPEND_DEF(CLS, ELEM)                                               \
u8* CLS::Append(void* alloc, int n) {                                          \
    int old = m_count;                                                         \
    int need = old + n;                                                        \
    int cap = m_cap & 0x3fffffff;                                              \
    if (cap < need) {                                                          \
        cap += cap;                                                            \
        if (need >= cap) {                                                     \
            cap = need;                                                        \
        }                                                                      \
        FUN_005973d0(alloc, this, cap, ELEM);                                  \
    }                                                                          \
    m_count += n;                                                              \
    return m_first + old * ELEM;                                               \
}


#define AC_APPEND_GLOBAL_DEF(CLS, ELEM)                                        \
u8* CLS::AppendGlobal(int n) {                                                 \
    int old = m_count;                                                         \
    int need = old + n;                                                        \
    int cap = m_cap & 0x3fffffff;                                              \
    if (cap < need) {                                                          \
        cap += cap;                                                            \
        if (need >= cap) {                                                     \
            cap = need;                                                        \
        }                                                                      \
        FUN_005973d0((void*)0x00c9d034, this, cap, ELEM);                      \
    }                                                                          \
    m_count += n;                                                              \
    return m_first + old * ELEM;                                               \
}

AC_GROW_DECL(AcGrowA)
// FUNCTION: SpinTires.exe 0x0078f2a0 ?GrowCountGlobal@AcGrowA@exe_ac@@QAEXH@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
AC_GROW_COUNT_GLOBAL_DEF(AcGrowA, 4)
AC_GROW_DECL(AcGrowB)
// FUNCTION: SpinTires.exe 0x0078f310 ?GrowCountGlobal@AcGrowB@exe_ac@@QAEXH@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
AC_GROW_COUNT_GLOBAL_DEF(AcGrowB, 4)
AC_GROW_DECL(AcGrowC)
// FUNCTION: SpinTires.exe 0x00790e60 ?GrowCountGlobal@AcGrowC@exe_ac@@QAEXH@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
AC_GROW_COUNT_GLOBAL_DEF(AcGrowC, 4)
AC_GROW_DECL(AcGrowD)
// FUNCTION: SpinTires.exe 0x00790ea0 ?GrowCountGlobal@AcGrowD@exe_ac@@QAEXH@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
AC_GROW_COUNT_GLOBAL_DEF(AcGrowD, 4)
AC_GROW_DECL(AcGrowE)
// FUNCTION: SpinTires.exe 0x007991a0 ?GrowCount@AcGrowE@exe_ac@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
AC_GROW_COUNT_DEF(AcGrowE, 12)
AC_GROW_DECL(AcGrowF)
// FUNCTION: SpinTires.exe 0x007991e0 ?GrowCount@AcGrowF@exe_ac@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
AC_GROW_COUNT_DEF(AcGrowF, 16)
AC_GROW_DECL(AcGrowG)
// FUNCTION: SpinTires.exe 0x00799380 ?GrowCountGlobal@AcGrowG@exe_ac@@QAEXH@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
AC_GROW_COUNT_GLOBAL_DEF(AcGrowG, 12)
AC_GROW_DECL(AcGrowH)
// FUNCTION: SpinTires.exe 0x007993c0 ?GrowCountGlobal@AcGrowH@exe_ac@@QAEXH@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
AC_GROW_COUNT_GLOBAL_DEF(AcGrowH, 16)
AC_GROW_DECL(AcGrowI)
// FUNCTION: SpinTires.exe 0x0078aa70 ?ReserveRet@AcGrowI@exe_ac@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 FUN_005973d0
AC_RESERVE_RET_DEF(AcGrowI, 4)
AC_GROW_DECL(AcGrowJ)
// FUNCTION: SpinTires.exe 0x0078faa0 ?ReserveRet@AcGrowJ@exe_ac@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 FUN_005973d0
AC_RESERVE_RET_DEF(AcGrowJ, 4)
AC_GROW_DECL(AcGrowK)
// FUNCTION: SpinTires.exe 0x0078faf0 ?ReserveRet@AcGrowK@exe_ac@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 FUN_005973d0
AC_RESERVE_RET_DEF(AcGrowK, 4)
AC_GROW_DECL(AcGrowL)
// FUNCTION: SpinTires.exe 0x00785d60 ?ReserveRet@AcGrowL@exe_ac@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 FUN_005973d0
AC_RESERVE_RET_DEF(AcGrowL, 16)
AC_GROW_DECL(AcGrowM)
// FUNCTION: SpinTires.exe 0x00798e00 ?ReserveRet@AcGrowM@exe_ac@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 FUN_005973d0
AC_RESERVE_RET_DEF(AcGrowM, 16)
AC_GROW_DECL(AcGrowN)
// FUNCTION: SpinTires.exe 0x00798d10 ?ReserveRet@AcGrowN@exe_ac@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 FUN_005973d0
AC_RESERVE_RET_DEF(AcGrowN, 12)
AC_GROW_DECL(AcGrowO)
// FUNCTION: SpinTires.exe 0x0078ede0 ?ReserveSimple@AcGrowO@exe_ac@@QAEHPAXH@Z size=42
// RELOC: 0x1b REL32 FUN_005973d0
AC_RESERVE_SIMPLE_DEF(AcGrowO, 4)
AC_GROW_DECL(AcGrowP)
// FUNCTION: SpinTires.exe 0x0078ee90 ?ReserveSimple@AcGrowP@exe_ac@@QAEHPAXH@Z size=42
// RELOC: 0x1b REL32 FUN_005973d0
AC_RESERVE_SIMPLE_DEF(AcGrowP, 4)
AC_GROW_DECL(AcGrowQ)
// FUNCTION: SpinTires.exe 0x0078f230 ?ReserveSimpleGlobal@AcGrowQ@exe_ac@@QAEHH@Z size=42
// RELOC: 0x1b REL32 FUN_005973d0
AC_RESERVE_SIMPLE_GLOBAL_DEF(AcGrowQ, 4)
AC_GROW_DECL(AcGrowR)
// FUNCTION: SpinTires.exe 0x0078f2e0 ?ReserveSimpleGlobal@AcGrowR@exe_ac@@QAEHH@Z size=42
// RELOC: 0x1b REL32 FUN_005973d0
AC_RESERVE_SIMPLE_GLOBAL_DEF(AcGrowR, 4)
AC_GROW_DECL(AcGrowS)
// FUNCTION: SpinTires.exe 0x00799040 ?Append@AcGrowS@exe_ac@@QAEPAEPAXH@Z size=69
// RELOC: 0x2d REL32 FUN_005973d0
AC_APPEND_DEF(AcGrowS, 12)
AC_GROW_DECL(AcGrowT)
// FUNCTION: SpinTires.exe 0x00799300 ?AppendGlobal@AcGrowT@exe_ac@@QAEPAEH@Z size=69
// RELOC: 0x2d REL32 FUN_005973d0
AC_APPEND_GLOBAL_DEF(AcGrowT, 12)




// ---------------------------------------------------------------------------
// Second pass (coverage): vector release family.
// ---------------------------------------------------------------------------
struct AcAlloc {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p, int size);
};
extern "C" AcAlloc g_AcAllocGlobal;  // SpinTires.exe 0x00c9d034

#define AC_RELEASE_DECL(CLS)                                                   \
struct CLS {                                                                   \
    u8* m_first;                                                               \
    int m_count;                                                               \
    u32 m_cap;                                                                 \
    void Release(AcAlloc* alloc);                                              \
    void ReleaseGlobal();                                                      \
};                                                                             \
DECOMP_OFFSET_ASSERT(CLS, m_count, 0x04);                                      \
DECOMP_OFFSET_ASSERT(CLS, m_cap, 0x08);

#define AC_RELEASE_DEF(CLS, ELEM)                                              \
void CLS::Release(AcAlloc* alloc) {                                            \
    m_count = 0;                                                               \
    if ((m_cap & 0x80000000u) == 0) {                                          \
        alloc->Free(m_first, (m_cap & 0x3fffffff) * ELEM);                     \
    }                                                                          \
    m_first = 0;                                                               \
    m_cap = 0x80000000;                                                        \
}                                                                              \
void CLS::ReleaseGlobal() {                                                    \
    m_count = 0;                                                               \
    if ((m_cap & 0x80000000u) == 0) {                                          \
        AcAlloc* alloc = &g_AcAllocGlobal;                                     \
        alloc->Free(m_first, (m_cap & 0x3fffffff) * ELEM);                     \
    }                                                                          \
    m_first = 0;                                                               \
    m_cap = 0x80000000;                                                        \
}

#define AC_RELEASE_OFF4_DECL(CLS)                                              \
struct CLS {                                                                   \
    u8 m_pad00[0x04];                                                          \
    u8* m_first;                                                               \
    int m_count;                                                               \
    u32 m_cap;                                                                 \
    void ReleaseGlobal();                                                      \
};                                                                             \
DECOMP_OFFSET_ASSERT(CLS, m_count, 0x08);                                      \
DECOMP_OFFSET_ASSERT(CLS, m_cap, 0x0c);

#define AC_RELEASE_OFF4_GLOBAL_DEF(CLS, ELEM)                                  \
void CLS::ReleaseGlobal() {                                                    \
    m_count = 0;                                                               \
    if ((m_cap & 0x80000000u) == 0) {                                          \
        AcAlloc* alloc = &g_AcAllocGlobal;                                     \
        alloc->Free(m_first, (m_cap & 0x3fffffff) * ELEM);                     \
    }                                                                          \
    m_first = 0;                                                               \
    m_cap = 0x80000000;                                                        \
}

AC_RELEASE_DECL(AcReleaseAA)
// FUNCTION: SpinTires.exe 0x0078f560 ?ReleaseGlobal@AcReleaseAA@exe_ac@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x28 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAA, 4)
AC_RELEASE_DECL(AcReleaseAB)
// FUNCTION: SpinTires.exe 0x0078f5a0 ?ReleaseGlobal@AcReleaseAB@exe_ac@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x28 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAB, 4)
AC_RELEASE_DECL(AcReleaseAC)
// FUNCTION: SpinTires.exe 0x0078f640 ?ReleaseGlobal@AcReleaseAC@exe_ac@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x28 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAC, 4)
AC_RELEASE_DECL(AcReleaseAD)
// FUNCTION: SpinTires.exe 0x0078f680 ?ReleaseGlobal@AcReleaseAD@exe_ac@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x28 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAD, 4)
AC_RELEASE_DECL(AcReleaseAE)
// FUNCTION: SpinTires.exe 0x0078f6c0 ?ReleaseGlobal@AcReleaseAE@exe_ac@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x28 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAE, 4)
AC_RELEASE_DECL(AcReleaseAF)
// FUNCTION: SpinTires.exe 0x0078f770 ?ReleaseGlobal@AcReleaseAF@exe_ac@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x28 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAF, 4)
AC_RELEASE_DECL(AcReleaseAG)
// FUNCTION: SpinTires.exe 0x00791990 ?ReleaseGlobal@AcReleaseAG@exe_ac@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x28 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAG, 4)
AC_RELEASE_DECL(AcReleaseAH)
// FUNCTION: SpinTires.exe 0x007919d0 ?ReleaseGlobal@AcReleaseAH@exe_ac@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x28 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAH, 4)
AC_RELEASE_DECL(AcReleaseAI)
// FUNCTION: SpinTires.exe 0x0079d050 ?ReleaseGlobal@AcReleaseAI@exe_ac@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x28 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAI, 4)
AC_RELEASE_DECL(AcReleaseAJ)
// FUNCTION: SpinTires.exe 0x0079d0d0 ?ReleaseGlobal@AcReleaseAJ@exe_ac@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x28 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAJ, 4)
AC_RELEASE_DECL(AcReleaseAK)
// FUNCTION: SpinTires.exe 0x0079d180 ?ReleaseGlobal@AcReleaseAK@exe_ac@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x28 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAK, 4)
AC_RELEASE_DECL(AcReleaseAL)
// FUNCTION: SpinTires.exe 0x00786260 ?ReleaseGlobal@AcReleaseAL@exe_ac@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x27 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAL, 32)
AC_RELEASE_DECL(AcReleaseAM)
// FUNCTION: SpinTires.exe 0x00786360 ?ReleaseGlobal@AcReleaseAM@exe_ac@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x27 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAM, 32)
AC_RELEASE_DECL(AcReleaseAN)
// FUNCTION: SpinTires.exe 0x0079d010 ?ReleaseGlobal@AcReleaseAN@exe_ac@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x27 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAN, 32)
AC_RELEASE_DECL(AcReleaseAO)
// FUNCTION: SpinTires.exe 0x0079d090 ?ReleaseGlobal@AcReleaseAO@exe_ac@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x27 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAO, 32)
AC_RELEASE_DECL(AcReleaseAP)
// FUNCTION: SpinTires.exe 0x007862a0 ?ReleaseGlobal@AcReleaseAP@exe_ac@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x27 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAP, 16)
AC_RELEASE_DECL(AcReleaseAQ)
// FUNCTION: SpinTires.exe 0x007863a0 ?ReleaseGlobal@AcReleaseAQ@exe_ac@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x27 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAQ, 16)
AC_RELEASE_DECL(AcReleaseAR)
// FUNCTION: SpinTires.exe 0x00789c20 ?ReleaseGlobal@AcReleaseAR@exe_ac@@QAEXXZ size=57
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x24 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAR, 1)
AC_RELEASE_DECL(AcReleaseAS)
// FUNCTION: SpinTires.exe 0x00789c60 ?ReleaseGlobal@AcReleaseAS@exe_ac@@QAEXXZ size=57
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x24 DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAS, 1)
AC_RELEASE_DECL(AcReleaseAT)
// FUNCTION: SpinTires.exe 0x0079d990 ?ReleaseGlobal@AcReleaseAT@exe_ac@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_AcAllocGlobal
// RELOC: 0x2a DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAT, 48)
AC_RELEASE_DECL(AcReleaseAU)
// FUNCTION: SpinTires.exe 0x0079d9d0 ?ReleaseGlobal@AcReleaseAU@exe_ac@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_AcAllocGlobal
// RELOC: 0x2a DIR32 _g_AcAllocGlobal
AC_RELEASE_DEF(AcReleaseAU, 48)
// FUNCTION: SpinTires.exe 0x0078f730 ?ReleaseGlobal@AcReleaseAV@exe_ac@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AcAllocGlobal
// RELOC: 0x29 DIR32 _g_AcAllocGlobal
AC_RELEASE_OFF4_DECL(AcReleaseAV)
AC_RELEASE_OFF4_GLOBAL_DEF(AcReleaseAV, 4)
AC_RELEASE_DECL(AcReleaseAW)
// FUNCTION: SpinTires.exe 0x00785f00 ?Release@AcReleaseAW@exe_ac@@QAEXPAUAcAlloc@2@@Z size=57
AC_RELEASE_DEF(AcReleaseAW, 32)
AC_RELEASE_DECL(AcReleaseAX)
// FUNCTION: SpinTires.exe 0x0079cf50 ?Release@AcReleaseAX@exe_ac@@QAEXPAUAcAlloc@2@@Z size=57
AC_RELEASE_DEF(AcReleaseAX, 32)
AC_RELEASE_DECL(AcReleaseAY)
// FUNCTION: SpinTires.exe 0x0078efa0 ?Release@AcReleaseAY@exe_ac@@QAEXPAUAcAlloc@2@@Z size=58
AC_RELEASE_DEF(AcReleaseAY, 4)
AC_RELEASE_DECL(AcReleaseAZ)
// FUNCTION: SpinTires.exe 0x0079cf90 ?Release@AcReleaseAZ@exe_ac@@QAEXPAUAcAlloc@2@@Z size=58
AC_RELEASE_DEF(AcReleaseAZ, 4)
AC_RELEASE_DECL(AcReleaseBA)
// FUNCTION: SpinTires.exe 0x00785f90 ?Release@AcReleaseBA@exe_ac@@QAEXPAUAcAlloc@2@@Z size=57
AC_RELEASE_DEF(AcReleaseBA, 16)
AC_RELEASE_DECL(AcReleaseBB)
// FUNCTION: SpinTires.exe 0x0079d950 ?Release@AcReleaseBB@exe_ac@@QAEXPAUAcAlloc@2@@Z size=60
AC_RELEASE_DEF(AcReleaseBB, 48)


// ---------------------------------------------------------------------------
// Second pass (coverage): forwarders, flag setters, TLS slot-4 getters,
// callback-guard tail thunks.
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_00781e50(void* p, int tag, void* arg);

#define AC_FWD_DEF(CLS, TAG)                                                   \
struct CLS {                                                                   \
    u8 m_pad00[0x10];                                                          \
    u8 m_data[4];                                                              \
    void Run(void* arg);                                                       \
};                                                                             \
void CLS::Run(void* arg) {                                                     \
    FUN_00781e50(m_data, TAG, arg);                                            \
}

#define AC_FLAG_PAIR_DEF(CLS, OFF2)                                            \
struct CLS {                                                                   \
    u8 m_pad00[0xa2];                                                          \
    u8 m_a2;                                                                   \
    u8 m_padA3[OFF2 - 0xa3];                                                   \
    u8 m_b;                                                                    \
    void Set(int mode);                                                        \
};                                                                             \
DECOMP_OFFSET_ASSERT(CLS, m_a2, 0xa2);                                         \
DECOMP_OFFSET_ASSERT(CLS, m_b, OFF2);                                          \
void CLS::Set(int mode) {                                                      \
    if (mode == 0) {                                                           \
        m_a2 = 1;                                                              \
        m_b = 0;                                                               \
    } else if (mode == 1) {                                                    \
        m_a2 = 0;                                                              \
        m_b = 1;                                                               \
    }                                                                          \
}

struct AcTlsVfn4 {
    virtual void S0();
    virtual AcTlsArg* Get(u16 tag);  // vtable slot +0x04
};
struct AcTlsThread4 {
    u8 m_pad00[0x2c];
    AcTlsVfn4* m_2c;
};
DECOMP_OFFSET_ASSERT(AcTlsThread4, m_2c, 0x2c);

#define AC_TLS_GET4_DEF(NAME)                                                  \
void NAME(u16 tag) {                                                           \
    AcTlsThread4* t = (AcTlsThread4*)TlsGetValue(g_AcTlsIndex);                \
    AcTlsArg* p = t->m_2c->Get(tag);                                           \
    p->m_04 = tag;                                                             \
}

struct AcCbGuard {
    u8 m_pad00[0x204];
    u16 m_204;
};
DECOMP_OFFSET_ASSERT(AcCbGuard, m_204, 0x204);

#define AC_CB_GUARD_DEF(NAME, TARGET)                                          \
void NAME(AcCbGuard* obj, void* arg) {                                         \
    if (obj->m_204 != 0) {                                                     \
        TARGET(obj, arg);                                                      \
    }                                                                          \
}

// FUNCTION: SpinTires.exe 0x007800f0 ?Run@AcFwdA@exe_ac@@QAEXPAX@Z size=25
// RELOC: 0xf REL32 FUN_00781e50
AC_FWD_DEF(AcFwdA, 192)
// FUNCTION: SpinTires.exe 0x00780cc0 ?Run@AcFwdB@exe_ac@@QAEXPAX@Z size=25
// RELOC: 0xf REL32 FUN_00781e50
AC_FWD_DEF(AcFwdB, 328)
// FUNCTION: SpinTires.exe 0x007830c0 ?Run@AcFwdC@exe_ac@@QAEXPAX@Z size=25
// RELOC: 0xf REL32 FUN_00781e50
AC_FWD_DEF(AcFwdC, 180)
// FUNCTION: SpinTires.exe 0x0079f0a0 ?Run@AcFwdD@exe_ac@@QAEXPAX@Z size=25
// RELOC: 0xf REL32 FUN_00781e50
AC_FWD_DEF(AcFwdD, 160)
// FUNCTION: SpinTires.exe 0x007810e0 ?Set@AcFlagPairA@exe_ac@@QAEXH@Z size=47
AC_FLAG_PAIR_DEF(AcFlagPairA, 0x14a)
// FUNCTION: SpinTires.exe 0x007831e0 ?Set@AcFlagPairB@exe_ac@@QAEXH@Z size=47
AC_FLAG_PAIR_DEF(AcFlagPairB, 0xb6)
// FUNCTION: SpinTires.exe 0x00788400 ?AcTlsGet4A@exe_ac@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_GET4_DEF(AcTlsGet4A)
// FUNCTION: SpinTires.exe 0x007897b0 ?AcTlsGet4B@exe_ac@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_GET4_DEF(AcTlsGet4B)
// FUNCTION: SpinTires.exe 0x0079ea40 ?AcTlsGet4C@exe_ac@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_GET4_DEF(AcTlsGet4C)
// FUNCTION: SpinTires.exe 0x0079ead0 ?AcTlsGet4D@exe_ac@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
AC_TLS_GET4_DEF(AcTlsGet4D)
extern "C" void __cdecl FUN_0078a3a0(AcCbGuard*, void*);
extern "C" void __cdecl FUN_0078a710(AcCbGuard*, void*);
extern "C" void __cdecl FUN_0078a660(AcCbGuard*, void*);
extern "C" void __cdecl FUN_0078a5b0(AcCbGuard*, void*);
// FUNCTION: SpinTires.exe 0x00788570 ?AcCbGuardA@exe_ac@@YAXPAUAcCbGuard@1@PAX@Z size=24
// RELOC: 0x13 REL32 FUN_0078a3a0
AC_CB_GUARD_DEF(AcCbGuardA, FUN_0078a3a0)
// FUNCTION: SpinTires.exe 0x00788590 ?AcCbGuardB@exe_ac@@YAXPAUAcCbGuard@1@PAX@Z size=24
// RELOC: 0x13 REL32 FUN_0078a5b0
AC_CB_GUARD_DEF(AcCbGuardB, FUN_0078a5b0)
// FUNCTION: SpinTires.exe 0x007885b0 ?AcCbGuardC@exe_ac@@YAXPAUAcCbGuard@1@PAX@Z size=24
// RELOC: 0x13 REL32 FUN_0078a660
AC_CB_GUARD_DEF(AcCbGuardC, FUN_0078a660)
// FUNCTION: SpinTires.exe 0x007885d0 ?AcCbGuardD@exe_ac@@YAXPAUAcCbGuard@1@PAX@Z size=24
// RELOC: 0x13 REL32 FUN_0078a710
AC_CB_GUARD_DEF(AcCbGuardD, FUN_0078a710)


#include <intrin.h>

extern "C" unsigned long g_AcTraceTlsIndex;   // SpinTires.exe 0x00cc0bd8
extern "C" const char g_AcTraceTagA;          // SpinTires.exe 0x00c0541c
extern "C" const char g_AcTraceEndTag;        // SpinTires.exe 0x00bed22c
extern "C" void __cdecl FUN_00786500();

struct AcTraceBlock {
    u32 m_00;
    u32* m_cur;   // +0x04
    u32 m_08;
    u32* m_end;   // +0x0C
};
DECOMP_OFFSET_ASSERT(AcTraceBlock, m_cur, 0x04);
DECOMP_OFFSET_ASSERT(AcTraceBlock, m_end, 0x0c);

struct AcCbEntryVt {
    virtual void S0();
    virtual void Call(void* arg);   // vtable slot +0x04
};
struct AcCbEntry { AcCbEntryVt* m_vt; };
struct AcCbList { AcCbEntry** m_items; u32 m_count; };

__forceinline void AcTraceLog(const char* tag) {
    AcTraceBlock* t = (AcTraceBlock*)TlsGetValue(g_AcTraceTlsIndex);
    if (t->m_cur < t->m_end) {
        *t->m_cur = (u32)tag;
        u32 lo = (u32)__rdtsc();
        t->m_cur[1] = lo;
        t->m_cur += 3;
    }
}

struct AcCbOwnerA {
    u8 m_pad[0x128];
    AcCbList m_128;
    void Dispatch(void* arg);
};
DECOMP_OFFSET_ASSERT(AcCbOwnerA, m_128, 0x128);

#pragma optimize("y", off)
#pragma optimize("y", off)
extern "C" const char g_AcTraceTagA;  // SpinTires.exe 0x00c0541c
extern "C" const char g_AcTraceTagB;  // SpinTires.exe 0x00c05428
extern "C" const char g_AcTraceTagC;  // SpinTires.exe 0x00c05434
extern "C" const char g_AcTraceTagD;  // SpinTires.exe 0x00c05440
extern "C" const char g_AcTraceTagE;  // SpinTires.exe 0x00c0544c
extern "C" const char g_AcTraceTagF;  // SpinTires.exe 0x00c0545c
extern "C" const char g_AcTraceTagG;  // SpinTires.exe 0x00c05470
extern "C" const char g_AcTraceTagH;  // SpinTires.exe 0x00c0547c
extern "C" const char g_AcTraceTagI;  // SpinTires.exe 0x00c0544c
extern "C" const char g_AcTraceTagJ;  // SpinTires.exe 0x00c05488
extern "C" const char g_AcTraceTagK;  // SpinTires.exe 0x00c05494
extern "C" const char g_AcTraceTagL;  // SpinTires.exe 0x00c054a0
extern "C" const char g_AcTraceTagM;  // SpinTires.exe 0x00c054d4
extern "C" const char g_AcTraceTagN;  // SpinTires.exe 0x00c054e0
extern "C" const char g_AcTraceTagO;  // SpinTires.exe 0x00c05564
// 160B callback-dispatch / rdtsc trace family (15 sites, 73.5%).
// Residue: LTCG-ABI register/stack duplication (ECX=owner plus owner on stack,
// caller-clean ret); base register allocation uses ebp/edi/esi/ebx differently.
#define AC_CB_DISPATCH_DEF(NAME, TAG)                                          \
void __cdecl NAME(AcCbOwnerA* owner, void* arg) {                              \
    void* (__stdcall* getTls)(unsigned long) = TlsGetValue;                    \
    AcCbList* list = &owner->m_128;                                            \
    for (int i = list->m_count - 1; i >= 0; --i) {                             \
        if (list->m_items[i] != 0) {                                           \
            AcTraceBlock* t = (AcTraceBlock*)getTls(g_AcTraceTlsIndex);        \
            if (t->m_cur < t->m_end) {                                         \
                *t->m_cur = (u32)&TAG;                                         \
                u32 lo = (u32)__rdtsc();                                       \
                t->m_cur[1] = lo;                                              \
                t->m_cur += 3;                                                 \
            }                                                                  \
            AcCbEntryVt* vt = list->m_items[i]->m_vt;                          \
            vt->Call(arg);                                                     \
            t = (AcTraceBlock*)getTls(g_AcTraceTlsIndex);                      \
            if (t->m_cur < t->m_end) {                                         \
                *t->m_cur = (u32)&g_AcTraceEndTag;                             \
                u32 lo = (u32)__rdtsc();                                       \
                t->m_cur[1] = lo;                                              \
                t->m_cur += 3;                                                 \
            }                                                                  \
        }                                                                      \
    }                                                                          \
    FUN_00786500();                                                            \
}

// FUNCTION: SpinTires.exe 0x00786550 ?AcCbDispatchA@exe_ac@@YAXPAUAcCbOwnerA@1@PAX@Z size=160
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x2a DIR32 _g_AcTraceTlsIndex
// RELOC: 0x3d DIR32 _g_AcTraceTagA
// RELOC: 0x66 DIR32 _g_AcTraceTlsIndex
// RELOC: 0x79 DIR32 _g_AcTraceEndTag
// RELOC: 0x98 REL32 FUN_00786500
AC_CB_DISPATCH_DEF(AcCbDispatchA, g_AcTraceTagA)
// FUNCTION: SpinTires.exe 0x007865f0 ?AcCbDispatchB@exe_ac@@YAXPAUAcCbOwnerA@1@PAX@Z size=160
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x2a DIR32 _g_AcTraceTlsIndex
// RELOC: 0x3d DIR32 _g_AcTraceTagB
// RELOC: 0x66 DIR32 _g_AcTraceTlsIndex
// RELOC: 0x79 DIR32 _g_AcTraceEndTag
// RELOC: 0x98 REL32 FUN_00786500
AC_CB_DISPATCH_DEF(AcCbDispatchB, g_AcTraceTagB)
// FUNCTION: SpinTires.exe 0x00786690 ?AcCbDispatchC@exe_ac@@YAXPAUAcCbOwnerA@1@PAX@Z size=160
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x2a DIR32 _g_AcTraceTlsIndex
// RELOC: 0x3d DIR32 _g_AcTraceTagC
// RELOC: 0x66 DIR32 _g_AcTraceTlsIndex
// RELOC: 0x79 DIR32 _g_AcTraceEndTag
// RELOC: 0x98 REL32 FUN_00786500
AC_CB_DISPATCH_DEF(AcCbDispatchC, g_AcTraceTagC)
// FUNCTION: SpinTires.exe 0x00786730 ?AcCbDispatchD@exe_ac@@YAXPAUAcCbOwnerA@1@PAX@Z size=160
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x2a DIR32 _g_AcTraceTlsIndex
// RELOC: 0x3d DIR32 _g_AcTraceTagD
// RELOC: 0x66 DIR32 _g_AcTraceTlsIndex
// RELOC: 0x79 DIR32 _g_AcTraceEndTag
// RELOC: 0x98 REL32 FUN_00786500
AC_CB_DISPATCH_DEF(AcCbDispatchD, g_AcTraceTagD)
// FUNCTION: SpinTires.exe 0x007867d0 ?AcCbDispatchE@exe_ac@@YAXPAUAcCbOwnerA@1@PAX@Z size=160
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x2a DIR32 _g_AcTraceTlsIndex
// RELOC: 0x3d DIR32 _g_AcTraceTagE
// RELOC: 0x66 DIR32 _g_AcTraceTlsIndex
// RELOC: 0x79 DIR32 _g_AcTraceEndTag
// RELOC: 0x98 REL32 FUN_00786500
AC_CB_DISPATCH_DEF(AcCbDispatchE, g_AcTraceTagE)
// FUNCTION: SpinTires.exe 0x00786870 ?AcCbDispatchF@exe_ac@@YAXPAUAcCbOwnerA@1@PAX@Z size=160
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x2a DIR32 _g_AcTraceTlsIndex
// RELOC: 0x3d DIR32 _g_AcTraceTagF
// RELOC: 0x66 DIR32 _g_AcTraceTlsIndex
// RELOC: 0x79 DIR32 _g_AcTraceEndTag
// RELOC: 0x98 REL32 FUN_00786500
AC_CB_DISPATCH_DEF(AcCbDispatchF, g_AcTraceTagF)
// FUNCTION: SpinTires.exe 0x00786910 ?AcCbDispatchG@exe_ac@@YAXPAUAcCbOwnerA@1@PAX@Z size=160
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x2a DIR32 _g_AcTraceTlsIndex
// RELOC: 0x3d DIR32 _g_AcTraceTagG
// RELOC: 0x66 DIR32 _g_AcTraceTlsIndex
// RELOC: 0x79 DIR32 _g_AcTraceEndTag
// RELOC: 0x98 REL32 FUN_00786500
AC_CB_DISPATCH_DEF(AcCbDispatchG, g_AcTraceTagG)
// FUNCTION: SpinTires.exe 0x007869b0 ?AcCbDispatchH@exe_ac@@YAXPAUAcCbOwnerA@1@PAX@Z size=160
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x2a DIR32 _g_AcTraceTlsIndex
// RELOC: 0x3d DIR32 _g_AcTraceTagH
// RELOC: 0x66 DIR32 _g_AcTraceTlsIndex
// RELOC: 0x79 DIR32 _g_AcTraceEndTag
// RELOC: 0x98 REL32 FUN_00786500
AC_CB_DISPATCH_DEF(AcCbDispatchH, g_AcTraceTagH)
// FUNCTION: SpinTires.exe 0x00786a50 ?AcCbDispatchI@exe_ac@@YAXPAUAcCbOwnerA@1@PAX@Z size=160
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x2a DIR32 _g_AcTraceTlsIndex
// RELOC: 0x3d DIR32 _g_AcTraceTagI
// RELOC: 0x66 DIR32 _g_AcTraceTlsIndex
// RELOC: 0x79 DIR32 _g_AcTraceEndTag
// RELOC: 0x98 REL32 FUN_00786500
AC_CB_DISPATCH_DEF(AcCbDispatchI, g_AcTraceTagI)
// FUNCTION: SpinTires.exe 0x00786af0 ?AcCbDispatchJ@exe_ac@@YAXPAUAcCbOwnerA@1@PAX@Z size=160
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x2a DIR32 _g_AcTraceTlsIndex
// RELOC: 0x3d DIR32 _g_AcTraceTagJ
// RELOC: 0x66 DIR32 _g_AcTraceTlsIndex
// RELOC: 0x79 DIR32 _g_AcTraceEndTag
// RELOC: 0x98 REL32 FUN_00786500
AC_CB_DISPATCH_DEF(AcCbDispatchJ, g_AcTraceTagJ)
// FUNCTION: SpinTires.exe 0x00786b90 ?AcCbDispatchK@exe_ac@@YAXPAUAcCbOwnerA@1@PAX@Z size=160
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x2a DIR32 _g_AcTraceTlsIndex
// RELOC: 0x3d DIR32 _g_AcTraceTagK
// RELOC: 0x66 DIR32 _g_AcTraceTlsIndex
// RELOC: 0x79 DIR32 _g_AcTraceEndTag
// RELOC: 0x98 REL32 FUN_00786500
AC_CB_DISPATCH_DEF(AcCbDispatchK, g_AcTraceTagK)
// FUNCTION: SpinTires.exe 0x00786c30 ?AcCbDispatchL@exe_ac@@YAXPAUAcCbOwnerA@1@PAX@Z size=160
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x2a DIR32 _g_AcTraceTlsIndex
// RELOC: 0x3d DIR32 _g_AcTraceTagL
// RELOC: 0x66 DIR32 _g_AcTraceTlsIndex
// RELOC: 0x79 DIR32 _g_AcTraceEndTag
// RELOC: 0x98 REL32 FUN_00786500
AC_CB_DISPATCH_DEF(AcCbDispatchL, g_AcTraceTagL)
// FUNCTION: SpinTires.exe 0x00786ed0 ?AcCbDispatchM@exe_ac@@YAXPAUAcCbOwnerA@1@PAX@Z size=160
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x2a DIR32 _g_AcTraceTlsIndex
// RELOC: 0x3d DIR32 _g_AcTraceTagM
// RELOC: 0x66 DIR32 _g_AcTraceTlsIndex
// RELOC: 0x79 DIR32 _g_AcTraceEndTag
// RELOC: 0x98 REL32 FUN_00786500
AC_CB_DISPATCH_DEF(AcCbDispatchM, g_AcTraceTagM)
// FUNCTION: SpinTires.exe 0x00786f70 ?AcCbDispatchN@exe_ac@@YAXPAUAcCbOwnerA@1@PAX@Z size=160
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x2a DIR32 _g_AcTraceTlsIndex
// RELOC: 0x3d DIR32 _g_AcTraceTagN
// RELOC: 0x66 DIR32 _g_AcTraceTlsIndex
// RELOC: 0x79 DIR32 _g_AcTraceEndTag
// RELOC: 0x98 REL32 FUN_00786500
AC_CB_DISPATCH_DEF(AcCbDispatchN, g_AcTraceTagN)
// FUNCTION: SpinTires.exe 0x00787940 ?AcCbDispatchO@exe_ac@@YAXPAUAcCbOwnerA@1@PAX@Z size=160
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x2a DIR32 _g_AcTraceTlsIndex
// RELOC: 0x3d DIR32 _g_AcTraceTagO
// RELOC: 0x66 DIR32 _g_AcTraceTlsIndex
// RELOC: 0x79 DIR32 _g_AcTraceEndTag
// RELOC: 0x98 REL32 FUN_00786500
AC_CB_DISPATCH_DEF(AcCbDispatchO, g_AcTraceTagO)
#pragma optimize("y", on)





// ---------------------------------------------------------------------------
// Second pass (coverage): TLS free with constant, guarded forwarding,
// checked push, and vtable-store init families.
// ---------------------------------------------------------------------------
extern "C" void __fastcall FUN_00595340(void* item);
extern "C" int __cdecl FUN_00597460(void* alloc, void* vec, int elemSize);

extern "C" u32 g_AcVtblP1;  // SpinTires.exe 0x00c053d4
extern "C" u32 g_AcVtblP2;  // SpinTires.exe 0x00c05934
extern "C" u32 g_AcVtblP3;  // SpinTires.exe 0x00c05984

struct AcTlsFreeVfn {
    virtual void S0();
    virtual void S1();
    virtual void FreeConst(AcTlsArg* p, u16 size);  // vtable slot +0x08
};
struct AcTlsFreeThread {
    u8 m_pad00[0x2c];
    AcTlsFreeVfn* m_2c;
};
DECOMP_OFFSET_ASSERT(AcTlsFreeThread, m_2c, 0x2c);

#define AC_TLS_FREE_CONST_DEF(NAME, CONST)                                     \
void NAME(void* p) {                                                           \
    if (p) {                                                                   \
        AcTlsFreeThread* t = (AcTlsFreeThread*)TlsGetValue(g_AcTlsIndex);      \
        t->m_2c->FreeConst((AcTlsArg*)p, CONST);                               \
    }                                                                          \
}

#define AC_GUARD_FWD_DEF(NAME, TARGET)                                         \
void __cdecl NAME(void* p0, int n, void* p2) {                                 \
    if (n > 1) {                                                               \
        TARGET(p0, 0, n - 1, p2);                                              \
    }                                                                          \
}

// Wave 33: AcPushA..D::Push passes the embedded GrowVecAc (this + OFF), not
// `this`, to FUN_00597460; using an explicit GrowVecAc view reproduces retail
// `add esi, 8; cmp [esi+4], eax; ... push esi` (87.6% -> 93.8%, 69 B x4).
// Wave 34 cracked the final `lea eax, [edx+ecx*4]` slot-address form with a
// non-CSE pointer-to-pointer view (`void** const* slotView = &slot`).
struct GrowVecAc {
    u8* m_data; // +0x00
    u32 m_count; // +0x04
    u32 m_cap; // +0x08
};
DECOMP_SIZE_ASSERT(GrowVecAc, 0x0c);

#define AC_PUSH_VEC_DECL(CLS, OFF)                                             \
struct CLS {                                                                   \
    u8 m_pad[OFF];                                                             \
    u8* m_data;                                                                \
    u32 m_count;                                                               \
    u32 m_cap;                                                                 \
    void Push(void* item);                                                     \
};                                                                             \
DECOMP_OFFSET_ASSERT(CLS, m_count, OFF + 4);                                   \
DECOMP_OFFSET_ASSERT(CLS, m_cap, OFF + 8);                                     \
void CLS::Push(void* item) {                                                   \
    if (item) {                                                                \
        FUN_00595340(item);                                                    \
        GrowVecAc* vec = (GrowVecAc*)((u8*)this + OFF);                        \
        u32 cap = vec->m_cap & 0x3fffffff;                                     \
        if (vec->m_count == cap) {                                             \
            FUN_00597460((void*)0x00c9d034, vec, 4);                           \
        }                                                                      \
        void** slot = (void**)vec->m_data + vec->m_count;                      \
        void** const* slotView = &slot;                                        \
        **slotView = item;                                                     \
        vec->m_count++;                                                        \
    }                                                                          \
}

#define AC_INIT_TWOCALL_DECL(CLS, VT)                                          \
struct CLS {                                                                   \
    void* m_vtbl;                                                              \
    u8 m_pad04[8];                                                             \
    void* m_0c;                                                                \
    u8 m_pad10[4];                                                             \
    void* m_14;                                                                \
    CLS* Init(int flag);                                                       \
};                                                                             \
DECOMP_OFFSET_ASSERT(CLS, m_0c, 0x0c);                                         \
DECOMP_OFFSET_ASSERT(CLS, m_14, 0x14);                                         \
CLS* CLS::Init(int flag) {                                                     \
    m_vtbl = &VT;                                                              \
    if (flag) {                                                                \
        ((CallbackA*)&m_0c)->Set((s32)m_14);                                             \
        if (flag) {                                                            \
            ((CallbackA*)&m_0c)->Set((s32)this);                                         \
        }                                                                      \
    }                                                                          \
    return this;                                                               \
}

// FUNCTION: SpinTires.exe 0x00785cc0 ?AcTlsFreeConstA@exe_ac@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_AcTlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
AC_TLS_FREE_CONST_DEF(AcTlsFreeConstA, 32)
// FUNCTION: SpinTires.exe 0x0079a5e0 ?AcTlsFreeConstB@exe_ac@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_AcTlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
AC_TLS_FREE_CONST_DEF(AcTlsFreeConstB, 4)
// FUNCTION: SpinTires.exe 0x0079e3c0 ?AcTlsFreeConstC@exe_ac@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_AcTlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
AC_TLS_FREE_CONST_DEF(AcTlsFreeConstC, 12)
extern "C" void __cdecl FUN_00797b70(void*, int, int, void*);
extern "C" void __cdecl FUN_0079a510(void*, int, int, void*);
extern "C" void __cdecl FUN_00799400(void*, int, int, void*);
extern "C" void __cdecl FUN_00785fd0(void*, int, int, void*);
// FUNCTION: SpinTires.exe 0x00786240 ?AcGuardFwdA@exe_ac@@YAXPAXH0@Z size=32
// RELOC: 0x18 REL32 FUN_00785fd0
AC_GUARD_FWD_DEF(AcGuardFwdA, FUN_00785fd0)
// FUNCTION: SpinTires.exe 0x00798220 ?AcGuardFwdB@exe_ac@@YAXPAXH0@Z size=32
// RELOC: 0x18 REL32 FUN_00797b70
AC_GUARD_FWD_DEF(AcGuardFwdB, FUN_00797b70)
// FUNCTION: SpinTires.exe 0x007995d0 ?AcGuardFwdC@exe_ac@@YAXPAXH0@Z size=32
// RELOC: 0x18 REL32 FUN_00799400
AC_GUARD_FWD_DEF(AcGuardFwdC, FUN_00799400)
// FUNCTION: SpinTires.exe 0x0079a640 ?AcGuardFwdD@exe_ac@@YAXPAXH0@Z size=32
// RELOC: 0x18 REL32 FUN_0079a510
AC_GUARD_FWD_DEF(AcGuardFwdD, FUN_0079a510)
AC_PUSH_VEC_DECL(AcPushA, 0x8)
// FUNCTION: SpinTires.exe 0x007904b0 ?Push@AcPushA@exe_ac@@QAEXPAX@Z size=69
// RELOC: 0xf REL32 @FUN_00595340@4
// RELOC: 0x2c REL32 _FUN_00597460
AC_PUSH_VEC_DECL(AcPushB, 0x2c)
// FUNCTION: SpinTires.exe 0x00790500 ?Push@AcPushB@exe_ac@@QAEXPAX@Z size=69
// RELOC: 0xf REL32 @FUN_00595340@4
// RELOC: 0x2c REL32 _FUN_00597460
AC_PUSH_VEC_DECL(AcPushC, 0x14)
// FUNCTION: SpinTires.exe 0x00790550 ?Push@AcPushC@exe_ac@@QAEXPAX@Z size=69
// RELOC: 0xf REL32 @FUN_00595340@4
// RELOC: 0x2c REL32 _FUN_00597460
AC_PUSH_VEC_DECL(AcPushD, 0x20)
// FUNCTION: SpinTires.exe 0x007905a0 ?Push@AcPushD@exe_ac@@QAEXPAX@Z size=69
// RELOC: 0xf REL32 @FUN_00595340@4
// RELOC: 0x2c REL32 _FUN_00597460
AC_INIT_TWOCALL_DECL(AcInitTwoA, g_AcVtblP1)
// FUNCTION: SpinTires.exe 0x00782bb0 ?Init@AcInitTwoA@exe_ac@@QAEPAU12@H@Z size=53
// RELOC: 0xb DIR32 _g_AcVtblP1
AC_INIT_TWOCALL_DECL(AcInitTwoB, g_AcVtblP2)
// FUNCTION: SpinTires.exe 0x0079c770 ?Init@AcInitTwoB@exe_ac@@QAEPAU12@H@Z size=53
// RELOC: 0xb DIR32 _g_AcVtblP2
AC_INIT_TWOCALL_DECL(AcInitTwoC, g_AcVtblP3)
// FUNCTION: SpinTires.exe 0x0079d380 ?Init@AcInitTwoC@exe_ac@@QAEPAU12@H@Z size=53
// RELOC: 0xb DIR32 _g_AcVtblP3





// ---------------------------------------------------------------------------
// Second pass (coverage): stdcall trampolines, append-slot, constant returns.
// ---------------------------------------------------------------------------
extern "C" void __stdcall FUN_00780d40(int kind, void* p);

#define AC_D40_CALL_DEF(NAME, KIND)                                            \
void __stdcall NAME(void* p) {                                                 \
    FUN_00780d40(KIND, p);                                                     \
}

#define AC_APPEND_SLOT_DECL(CLS, ELEM)                                         \
struct CLS {                                                                   \
    u8* m_data;                                                                \
    u32 m_count;                                                               \
    u32 m_cap;                                                                 \
    u8* Append(void* alloc);                                                   \
};                                                                             \
DECOMP_OFFSET_ASSERT(CLS, m_count, 0x04);                                      \
DECOMP_OFFSET_ASSERT(CLS, m_cap, 0x08);                                        \
u8* CLS::Append(void* alloc) {                                                 \
    u32 cap = m_cap & 0x3fffffff;                                              \
    if (m_count == cap) {                                                      \
        FUN_00597460(alloc, this, ELEM);                                       \
    }                                                                          \
    u8* p = m_data + m_count * ELEM;                                           \
    m_count++;                                                                 \
    return p;                                                                  \
}

// FUNCTION: SpinTires.exe 0x00780d80 ?AcD40CallA@exe_ac@@YGXPAX@Z size=15
// RELOC: 0x8 REL32 _FUN_00780d40@8
AC_D40_CALL_DEF(AcD40CallA, 0)
// FUNCTION: SpinTires.exe 0x00780da0 ?AcD40CallB@exe_ac@@YGXPAX@Z size=15
// RELOC: 0x8 REL32 _FUN_00780d40@8
AC_D40_CALL_DEF(AcD40CallB, 2)
// FUNCTION: SpinTires.exe 0x00780dc0 ?AcD40CallC@exe_ac@@YGXPAX@Z size=15
// RELOC: 0x8 REL32 _FUN_00780d40@8
AC_D40_CALL_DEF(AcD40CallC, 1)
AC_APPEND_SLOT_DECL(AcAppendA, 16)
// FUNCTION: SpinTires.exe 0x00785da0 ?Append@AcAppendA@exe_ac@@QAEPAEPAX@Z size=50
// RELOC: 0x19 REL32 _FUN_00597460
AC_APPEND_SLOT_DECL(AcAppendB, 16)
// FUNCTION: SpinTires.exe 0x00799120 ?Append@AcAppendB@exe_ac@@QAEPAEPAX@Z size=50
// RELOC: 0x19 REL32 _FUN_00597460
AC_APPEND_SLOT_DECL(AcAppendC, 32)
// FUNCTION: SpinTires.exe 0x0079cda0 ?Append@AcAppendC@exe_ac@@QAEPAEPAX@Z size=50
// RELOC: 0x19 REL32 _FUN_00597460
// FUNCTION: SpinTires.exe 0x00789d70 ?AcConstPtrA@exe_ac@@YAHXZ size=6
int AcConstPtrA() { return 0xcc60f4; }
// FUNCTION: SpinTires.exe 0x00791a10 ?AcConstPtrB@exe_ac@@YAHXZ size=6
int AcConstPtrB() { return 0xcc6124; }


// ---------------------------------------------------------------------------
// Second pass (coverage): byte-count / 4 virtual dispatch family (5 sites, MATCH).
// ---------------------------------------------------------------------------
struct AcDiv4Vfn {
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual int Convert(int* bytes);   // vtable slot +0x0c
};

#define AC_DIV4_DEF(CLS)                                                       \
struct CLS : AcDiv4Vfn {                                                       \
    int Run(s32* count);                                                       \
};                                                                             \
int CLS::Run(s32* count) {                                                     \
    int bytes = *count * 4;                                                    \
    int ret = Convert(&bytes);                                                 \
    *count = bytes / 4;                                                        \
    return ret;                                                                \
}
// FUNCTION: SpinTires.exe 0x0078fb70 ?Run@AcDiv4_A@exe_ac@@QAEHPAH@Z size=50
AC_DIV4_DEF(AcDiv4_A)
// FUNCTION: SpinTires.exe 0x0078fbe0 ?Run@AcDiv4_B@exe_ac@@QAEHPAH@Z size=50
AC_DIV4_DEF(AcDiv4_B)
// FUNCTION: SpinTires.exe 0x0078fc50 ?Run@AcDiv4_C@exe_ac@@QAEHPAH@Z size=50
AC_DIV4_DEF(AcDiv4_C)
// FUNCTION: SpinTires.exe 0x0078fcc0 ?Run@AcDiv4_D@exe_ac@@QAEHPAH@Z size=50
AC_DIV4_DEF(AcDiv4_D)
// FUNCTION: SpinTires.exe 0x0079e860 ?Run@AcDiv4_E@exe_ac@@QAEHPAH@Z size=50
AC_DIV4_DEF(AcDiv4_E)
AC_GROW_DECL(AcGrowExA)
// FUNCTION: SpinTires.exe 0x0078ee50 ?GrowCount@AcGrowExA@exe_ac@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
AC_GROW_COUNT_DEF(AcGrowExA, 4)
AC_GROW_DECL(AcGrowExB)
// FUNCTION: SpinTires.exe 0x0078eec0 ?GrowCount@AcGrowExB@exe_ac@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
AC_GROW_COUNT_DEF(AcGrowExB, 4)
AC_GROW_DECL(AcGrowExC)
// FUNCTION: SpinTires.exe 0x0078fd40 ?GrowCount@AcGrowExC@exe_ac@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
AC_GROW_COUNT_DEF(AcGrowExC, 4)
AC_GROW_DECL(AcGrowExD)
// FUNCTION: SpinTires.exe 0x0078fde0 ?GrowCount@AcGrowExD@exe_ac@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
AC_GROW_COUNT_DEF(AcGrowExD, 4)

// ---------------------------------------------------------------------------
// 0x007930a0 (18,743 B) - not reconstructed in this pass. Standard cdecl
//   entry (`7930b1: movl 0x8(%ebp),%ebx`) and standard direct callees
//   (0x005a25a0/0x005a27d0 thiscall, 0x00797b70 cdecl, 0x008bbbe0 stdcall,
//   _CIsqrt, TlsGetValue), but a 18.7 KB x87/virtual-call control-flow body
//   with a 0xba4 aligned frame; no attempt was made to force a stub-like
//   partial. 0x0079b380/0x0079acd0 with FUCOMI+FCMOV selects are FP-wall
//   blocked as documented in PROJECT.md section 5.8.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x0079f1f0 (351 B): full record initializer for a 0xb0-byte object. The zero
// and one float constants are loaded into x87 up front and reused for both
// 4-float runs, while the 12-word default table is copied twice from the
// pinned global g_AcInit351Values (0x00bed100).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0079f1f0 ?Init@AcInit351@exe_ac@@QAEPAU12@XZ size=351
// RELOC: 0x2f DIR32 _g_AcInit351Values addend=0x0
// RELOC: 0x38 DIR32 _g_AcInit351Values addend=0x4
// RELOC: 0x41 DIR32 _g_AcInit351Values addend=0x8
// RELOC: 0x4a DIR32 _g_AcInit351Values addend=0xc
// RELOC: 0x53 DIR32 _g_AcInit351Values addend=0x10
// RELOC: 0x5c DIR32 _g_AcInit351Values addend=0x14
// RELOC: 0x65 DIR32 _g_AcInit351Values addend=0x18
// RELOC: 0x6e DIR32 _g_AcInit351Values addend=0x1c
// RELOC: 0x77 DIR32 _g_AcInit351Values addend=0x20
// RELOC: 0x80 DIR32 _g_AcInit351Values addend=0x24
// RELOC: 0x89 DIR32 _g_AcInit351Values addend=0x28
// RELOC: 0x92 DIR32 _g_AcInit351Values addend=0x2c
// RELOC: 0xa7 DIR32 _g_AcInit351Values addend=0x0
// RELOC: 0xb0 DIR32 _g_AcInit351Values addend=0x4
// RELOC: 0xb9 DIR32 _g_AcInit351Values addend=0x8
// RELOC: 0xc2 DIR32 _g_AcInit351Values addend=0xc
// RELOC: 0xcb DIR32 _g_AcInit351Values addend=0x10
// RELOC: 0xd4 DIR32 _g_AcInit351Values addend=0x14
// RELOC: 0xdd DIR32 _g_AcInit351Values addend=0x18
// RELOC: 0xe6 DIR32 _g_AcInit351Values addend=0x1c
// RELOC: 0xef DIR32 _g_AcInit351Values addend=0x20
// RELOC: 0xfb DIR32 _g_AcInit351Values addend=0x24
// RELOC: 0x107 DIR32 _g_AcInit351Values addend=0x28
// RELOC: 0x113 DIR32 _g_AcInit351Values addend=0x2c
AcInit351* AcInit351::Init() {
    const float zero = 0.0f;
    const u32 zero32 = 0;
    m_00 = 0x00c02e64u;
    m_06 = 1;
    u32* p08 = &m_08;
    u32* const* v08 = &p08;
    **v08 = zero32;
    m_10 = 2;
    m_a0 = 22;
    m_20[0]  = g_AcInit351Values[0];
    m_20[1]  = g_AcInit351Values[1];
    m_20[2]  = g_AcInit351Values[2];
    m_20[3]  = g_AcInit351Values[3];
    m_20[4]  = g_AcInit351Values[4];
    m_20[5]  = g_AcInit351Values[5];
    m_20[6]  = g_AcInit351Values[6];
    m_20[7]  = g_AcInit351Values[7];
    m_20[8]  = g_AcInit351Values[8];
    m_20[9]  = g_AcInit351Values[9];
    m_20[10] = g_AcInit351Values[10];
    u32* p4c = &m_20[11];
    u32* const* v4c = &p4c;
    **v4c = g_AcInit351Values[11];
    m_50[0] = zero;
    m_50[1] = zero;
    m_50[2] = zero;
    m_50[3] = zero;
    m_60[0]  = g_AcInit351Values[0];
    m_60[1]  = g_AcInit351Values[1];
    m_60[2]  = g_AcInit351Values[2];
    m_60[3]  = g_AcInit351Values[3];
    m_60[4]  = g_AcInit351Values[4];
    m_60[5]  = g_AcInit351Values[5];
    m_60[6]  = g_AcInit351Values[6];
    m_60[7]  = g_AcInit351Values[7];
    m_60[8]  = g_AcInit351Values[8];
    m_60[9]  = g_AcInit351Values[9];
    m_60[10] = g_AcInit351Values[10];
    u32* p8c = &m_60[11];
    u32* const* v8c = &p8c;
    **v8c = g_AcInit351Values[11];
    m_90[0] = zero;
    m_90[1] = zero;
    m_90[2] = zero;
    m_90[3] = zero;
    const float one = 1.0f;
    m_a4 = one;
    float* pa8 = &m_a8;
    float* const* va8 = &pa8;
    **va8 = one;
    m_ac = (u8)zero32;
    m_ad = 8;
    m_ae = 0x10;
    m_af = 0x18;
    return this;
}

// ---------------------------------------------------------------------------
// 0x0079f060 (48 B): cdecl tolerance test, |a - b| <= eps.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0079f060 _FUN_0079f060 size=48
extern "C" int __cdecl FUN_0079f060(float a, float b, float eps) {
    float delta = fabsf(a - b);
    return delta < eps ? 1 : 0;
}

// ---------------------------------------------------------------------------
// 0x0079ebc0 (46 B): thiscall prefix initializer that tail-jumps into the
// shared completion routine at 0x0079dd30.
// ---------------------------------------------------------------------------

extern "C" void Fn79dd30();  // SpinTires.exe 0x0079dd30

struct AcCtor46 {
    u32 m_00;            // +0x00 = 0x00c02e00
    u8 m_pad04[4];       // +0x04..+0x07
    u32 m_08;            // +0x08 = 0x00c02df4
    u32 m_0c;            // +0x0c = 0x00c02de0
    u32 m_10;            // +0x10 = 0x00c02dd4
    u32 m_14;            // +0x14 = 0x00c02dc8
    u8 m_pad18[0x28];    // +0x18..+0x3f
    u32 m_40;            // +0x40 = 0x00bfdbf0
    void Init();
};
DECOMP_OFFSET_ASSERT(AcCtor46, m_40, 0x40);
DECOMP_SIZE_ASSERT(AcCtor46, 0x44);

// FUNCTION: SpinTires.exe 0x0079ebc0 ?Init@AcCtor46@exe_ac@@QAEXXZ size=46
// RELOC: 0x2a REL32 _Fn79dd30
void AcCtor46::Init() {
    m_00 = 0x00c02e00u;
    m_08 = 0x00c02df4u;
    m_0c = 0x00c02de0u;
    m_10 = 0x00c02dd4u;
    m_14 = 0x00c02dc8u;
    m_40 = 0x00bfdbf0u;
    Fn79dd30();
}


// ---------------------------------------------------------------------------
// 0x00781080 (83 B): thiscall flag store plus 12-float zeroing of a nested
// object reached through two pointers (p->m_30->m_1c).
// ---------------------------------------------------------------------------

struct AcFloats12 {
    float m_0, m_4, m_8, m_c, m_10, m_14, m_18, m_1c, m_20, m_24, m_28, m_2c;
};
struct AcMid1c {
    u8 m_pad00[0x1c];
    AcFloats12* m_1c;
};
DECOMP_OFFSET_ASSERT(AcMid1c, m_1c, 0x1c);
struct AcTop30 {
    u8 m_pad00[0x30];
    AcMid1c* m_30;
};
DECOMP_OFFSET_ASSERT(AcTop30, m_30, 0x30);
struct AcFlags1080 {
    u8 m_pad00[0xb2];
    u8 m_b2;
    u8 m_padb3[0x4f];
    u8 m_102;
    void Update(AcTop30* top, bool flag);
};
DECOMP_OFFSET_ASSERT(AcFlags1080, m_b2, 0xb2);
DECOMP_OFFSET_ASSERT(AcFlags1080, m_102, 0x102);

// FUNCTION: SpinTires.exe 0x00781080 ?Update@AcFlags1080@exe_ac@@QAEXPAUAcTop30@2@_N@Z size=83
void AcFlags1080::Update(AcTop30* top, bool flag) {
    m_b2 = (u8)flag;
    m_102 = (u8)!flag;
    if (top != 0 && top->m_30 != 0 && top->m_30->m_1c != 0) {
        const float zero = 0.0f;
        AcFloats12* f = top->m_30->m_1c;
        f->m_18 = zero;
        f->m_1c = zero;
        f->m_20 = zero;
        f->m_24 = zero;
        f->m_28 = zero;
        f->m_2c = zero;
        f->m_0 = zero;
        f->m_4 = zero;
        f->m_8 = zero;
        f->m_c = zero;
        f->m_10 = zero;
        f->m_14 = zero;
    }
}


// ---------------------------------------------------------------------------
// 0x00780210 (59 B): sibling of AcFlags1080::Update with 4-float zeroing.
// ---------------------------------------------------------------------------

struct AcTop30B { u8 m_pad00[0x30]; AcMid1c* m_30; };
DECOMP_OFFSET_ASSERT(AcTop30B, m_30, 0x30);

struct AcFlags0210 {
    u8 m_pad00[0xa2];
    u8 m_a2;
    u8 m_pada3[0xf];
    u8 m_b2;
    void Update(AcTop30B* top, bool flag);
};
DECOMP_OFFSET_ASSERT(AcFlags0210, m_a2, 0xa2);
DECOMP_OFFSET_ASSERT(AcFlags0210, m_b2, 0xb2);

// FUNCTION: SpinTires.exe 0x00780210 ?Update@AcFlags0210@exe_ac@@QAEXPAUAcTop30B@2@_N@Z size=59
void AcFlags0210::Update(AcTop30B* top, bool flag) {
    m_a2 = (u8)flag;
    m_b2 = (u8)!flag;
    if (top != 0 && top->m_30 != 0 && top->m_30->m_1c != 0) {
        const float zero = 0.0f;
        float* f = (float*)top->m_30->m_1c;
        f[0] = zero;
        f[1] = zero;
        f[2] = zero;
        f[3] = zero;
    }
}

}  // namespace exe_ac

// ---------------------------------------------------------------------------
// TLS region grow-check family (0x005a27d0 callee, stride parameterised).
// ---------------------------------------------------------------------------

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" unsigned long g_AcTlsIndex;   // SpinTires.exe 0x00cba834

struct AcTlsRegion27 {
    u8 m_pad00[8];
    s32 m_08;            // +0x08 signed byte limit
    u32 m_0c;            // +0x0c current cursor
    u8 m_pad10[4];
    u32 m_14;            // +0x14 cached argument
    void Grow2(u32 first, u32 aligned);  // 0x005a27d0
};
DECOMP_OFFSET_ASSERT(AcTlsRegion27, m_08, 0x08);
DECOMP_OFFSET_ASSERT(AcTlsRegion27, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(AcTlsRegion27, m_14, 0x14);

#define AC_TLS_GROW27_DEF(NAME, SCALE_EXPR)                                   \
    extern "C" void NAME(u32 a, u32 b) {                                                 \
        AcTlsRegion27* t = (AcTlsRegion27*)TlsGetValue(g_AcTlsIndex);         \
        u32 delta = ((SCALE_EXPR) + 0x7f) & ~0x7fu;                           \
        u32 aligned = (delta + 0xf) & ~0xfu;                                  \
        if ((s32)delta > t->m_08 || aligned + a != t->m_0c || t->m_14 == a) {      \
            t->Grow2(a, aligned);                                             \
        } else {                                                              \
            t->m_0c = a;                                                      \
        }                                                                     \
    }

// FUNCTION: SpinTires.exe 0x00797b20 _FUN_00797b20 size=70
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x41 REL32 ?Grow2@AcTlsRegion27@@QAEXII@Z
AC_TLS_GROW27_DEF(FUN_00797b20, b * 8)




// FUNCTION: SpinTires.exe 0x0078f0b0 _FUN_0078f0b0 size=66
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x3d REL32 ?Grow2@AcTlsRegion27@@QAEXII@Z
AC_TLS_GROW27_DEF(FUN_0078f0b0, b)

// FUNCTION: SpinTires.exe 0x0078f140 _FUN_0078f140 size=70
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x41 REL32 ?Grow2@AcTlsRegion27@@QAEXII@Z
AC_TLS_GROW27_DEF(FUN_0078f140, b * 4)

// ---------------------------------------------------------------------------
// 0x00797ae0 (58 B) - register/schedule residue (documented, not forced):
//   TLS grow-check through 0x005a25a0. Target starts `pushl %esi` (a callee-
//   saved register pushed but never used), then `movl %eax,%ecx;
//   movl 0xc(%ecx),%eax` with t in ECX and cursor in EAX; cl.exe emits no
//   `push esi` and uses EAX=t / ECX=end. First differing instruction:
//   target `pushl %esi` at 0x01 vs base `pushl %eax`.
// ---------------------------------------------------------------------------

// ===========================================================================
// Second-pass coverage notes (156 newly claimed functions: 128 MATCH, 5800 B
// exact; 28 near-matches, 3193 B). Verified with msvc9 single-unit build.
//
// MATCH template families:
//   17x 35B TLS vtable-slot-8 dispatch (0x7883c0..0x79da30)
//   17x 49/50B Touch + optional TLS release (0x782fe0..0x79ce80)
//   28x 57-63B vector Release / ReleaseGlobal (0x7859b0..0x79d950)
//   24x 42-69B vector capacity growth / append (0x785d60..0x799300)
//    6x 41B three-word swap, 4x 44B twelve-float zero, 4x 25B forwarders,
//    4x 34B TLS slot-4 getter, 4x 24B callback-guard thunks, 4x 32B guarded
//    forwarding, 5x 50B magic-div-4 / 4 virtual dispatch, 5x 69B checked push,
//    3x 36B TLS free constant, 3x 50B append-slot, 3x 15B stdcall call,
//    2x 6B constant returns.
//
// Near-matches (documented walls, source kept):
//   15x 160B 0x786550..0x787940  73.5%  LTCG-ABI/register-schedule: target
//       receives owner in ECX as well as on stack (caller-clean ret) and keeps
//       ebp=TlsGetValue, edi=trace block, esi=list, ebx=index; base uses
//       edi=TlsGetValue and a different index/list register pair.
//    4x  66B 0x79ae20..0x79c020  84.0%  DSE: target retains fst [eax+0] and
//       fst [eax+0x14] before overwriting slots 0, 5, 10 with m_c0.
//    4x  69B 0x7904b0..0x7905a0  87.6%  register/schedule: target advances
//       esi by OFF after loading cap from [esi+OFF+8]; base folds displacement.
//    3x  53B 0x782bb0..0x9d380   38.5%  register/schedule: target uses esi/edi
//       and keeps the two CallbackA::Set calls out of line; base uses edx.
//    2x  47B 0x7810e0/0x7831e0   45.8%  register/schedule: target sub eax,edx
//       branch polarity and dl zero-register stores; base cmp eax,edx / al.
//
// Skipped: EAX/ECX-input LTCG-ABI leaves (0x781e40, 0x787d30, 0x7889b0)
// and FUCOMI/FCMOV selects (0x780df0, 0x7888d0, 0x895c0, ...).
// ===========================================================================

// ===========================================================================
// Wave 31 exact-twin harvest (32 functions, 1278 B): residual byte-identical
// copies of already-matched templates from earlier exe units.  Every data
// reference is pinned with an explicit RELOC derived from the target bytes.
// ===========================================================================
#include <string.h>
extern "C" int __cdecl FUN_00597460(void*, void*, int);

// Externals for wave31 exact-twin families.  SpinTires.exe has no PE .reloc
// section, so every data reference is pinned with an explicit RELOC line.
extern "C" unsigned long g_exe_r_alloc;        // 0x00c9d034
extern "C" unsigned long g_exe_00c9d034;       // 0x00c9d034
extern "C" unsigned long g_EP_00C9D034;        // 0x00c9d034
extern "C" unsigned long g_S_Allocator_c9d034; // 0x00c9d034
extern "C" unsigned long g_EJ_Alloc_c9d034;    // 0x00c9d034
extern "C" unsigned long g_TlsIdx_00CBA834;    // 0x00CBA834
extern "C" unsigned long g_EM_TlsIndex;        // 0x00CBA834
extern "C" unsigned long g_O_TlsIndex;         // 0x00CBA834
extern "C" unsigned long g_ExeQ_CBA834;        // 0x00CBA834
extern "C" unsigned long g_ExeAB_TlsIndex;     // 0x00CBA834
extern "C" unsigned long g_ExeAB_00CBA834;     // 0x00CBA834
extern "C" unsigned long g_ExeT_TlsIndex;      // 0x00CBA834
extern "C" unsigned long g_Exe_V_CBA834;       // 0x00CBA834
extern "C" unsigned long g_AcTlsIndex;         // 0x00CBA834
extern "C" unsigned long g_exe_00cba834;       // 0x00CBA834
extern "C" unsigned long g_AS_TlsIndex;        // 0x00CBA834
extern "C" unsigned long g_AH_Alloc;           // 0x00c9d034
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
namespace w31 {
// 0x00c9d034 allocator object: Deallocate lives at vtable slot 4 (+0x10).
struct Alloc2 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* p, u32 size);
    virtual void Slot3();
    virtual void Deallocate(void* p, u32 size);
};
struct DeallocVtblThis {
    void* m_slot0; void* m_slot1; void* m_slot2; void* m_slot3;
    void (__thiscall* m_dealloc)(void* self, void* p, u32 bytes);
};
DECOMP_OFFSET_ASSERT(DeallocVtblThis, m_dealloc, 0x10);

struct W31_SomeObj { u32 m_pad[0x10]; };

struct W31_GlobCont12 {
    void* m_data; int m_count; u32 m_flags;
};
DECOMP_OFFSET_ASSERT(W31_GlobCont12, m_flags, 0x08);

struct W31_Alloc12 {
    virtual void m0(); virtual void m1(); virtual void m2();
    virtual void m3(); virtual void Free(void* p, u32 bytes);
};

template<class T>
__forceinline T* PushBackPtr(T** data, u32* count, u32* cap, void* alloc, int elem_size) {
    if (*count == (*cap & 0x3fffffffu)) {
        FUN_00597460(alloc, data, elem_size);
    }
    return *data + (*count)++;
}
} // namespace w31


namespace w31 {
struct DispatchVtbl { virtual void slot0(); virtual void slot1(int arg); };
struct TlsDispatchM { u8 m_pad[0x2c]; DispatchVtbl* m_dispatch; };
DECOMP_OFFSET_ASSERT(TlsDispatchM, m_dispatch, 0x2c);
inline void tlsCallA(int arg) {
    TlsDispatchM* obj = (TlsDispatchM*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot1(arg);
}

struct AoCrAllocO {
    virtual void S0(void*); virtual void S1(void*); virtual void Release(void* p, u32 n);
};
struct AoCrHeapO { u8 m_pad[0x2c]; AoCrAllocO* m_alloc; };
DECOMP_OFFSET_ASSERT(AoCrHeapO, m_alloc, 0x2c);
inline void TlsReleaseO(void* a, void* b) {
    AoCrHeapO* heap = (AoCrHeapO*)TlsGetValue(g_O_TlsIndex);
    heap->m_alloc->Release(a, (u32)b);
}

struct VtFwd {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void slot(s32 a, s32 b);
};
struct CallBase {
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual s32 V3(s32* v);
};
struct Elem12 { u32 m_a[3]; };
struct W31_Arena105Method { void* Alloc(u32 sz); };
struct TlsB2 { u32 m_pad[2]; u32 m_limit; u32 m_cur; u32 m_pad10; u32 m_guard; };
struct Shrink005a27d0 { void Alloc(void* p, u32 bytes); };
} // namespace w31

// Family: TLS int-argument dispatch (2 sites, 28 B).
// FUNCTION: SpinTires.exe 0x00785ca0 ?tlsCallA_785ca0@w31@@YAXH@Z size=28
// RELOC: 0x1 DIR32 _g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
namespace w31 { void tlsCallA_785ca0(int arg) { w31::tlsCallA(arg); } }


// FUNCTION: SpinTires.exe 0x0079e3a0 ?tlsCallA_79e3a0@w31@@YAXH@Z size=28
// RELOC: 0x1 DIR32 _g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
namespace w31 { void tlsCallA_79e3a0(int arg) { w31::tlsCallA(arg); } }


// Family: 16-stride slot push (2 sites, 48 B).
// FUNCTION: SpinTires.exe 0x00786190 ?Push@W31_PushSlot16G_786190@w31@@QAEPAEXZ size=48
// RELOC: 0x14 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
namespace w31 { struct W31_PushSlot16G_786190 {
    u8* m_first; int m_count; u32 m_cap;
    u8* Push();
};
DECOMP_OFFSET_ASSERT(W31_PushSlot16G_786190, m_cap, 0x08);
u8* W31_PushSlot16G_786190::Push() {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        FUN_00597460(&g_S_Allocator_c9d034, this, 16);
    }
    u8* p = m_first + m_count * 16;
    ++m_count;
    return p;
} }


// FUNCTION: SpinTires.exe 0x00799350 ?Push@W31_PushSlot16G_799350@w31@@QAEPAEXZ size=48
// RELOC: 0x14 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
namespace w31 { struct W31_PushSlot16G_799350 {
    u8* m_first; int m_count; u32 m_cap;
    u8* Push();
};
DECOMP_OFFSET_ASSERT(W31_PushSlot16G_799350, m_cap, 0x08);
u8* W31_PushSlot16G_799350::Push() {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        FUN_00597460(&g_S_Allocator_c9d034, this, 16);
    }
    u8* p = m_first + m_count * 16;
    ++m_count;
    return p;
} }


// Family: 32-byte copy-push (2 sites, 64 B).
// FUNCTION: SpinTires.exe 0x007861c0 ?Push@W31_PushCopyAlloc_7861c0@w31@@QAEXPAXPBI@Z size=64
// RELOC: 0x1a REL32 _FUN_00597460
namespace w31 { struct W31_PushCopyAlloc_7861c0 {
    u32* m_first; u32 m_count; u32 m_cap;
    void Push(void* alloc, const u32* src);
};
DECOMP_OFFSET_ASSERT(W31_PushCopyAlloc_7861c0, m_cap, 0x08);
void W31_PushCopyAlloc_7861c0::Push(void* alloc, const u32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(alloc, this, 0x20);
    }
    u32* dst = m_first + m_count * 8;
    if (dst != 0) memcpy(dst, src, 0x20);
    ++m_count;
} }


// FUNCTION: SpinTires.exe 0x007862e0 ?Push@W31_PushCopyGlobal_7862e0@w31@@QAEXPBI@Z size=64
// RELOC: 0x15 DIR32 _g_exe_r_alloc
// RELOC: 0x1a REL32 _FUN_00597460
namespace w31 { struct W31_PushCopyGlobal_7862e0 {
    u32* m_first; u32 m_count; u32 m_cap;
    void Push(const u32* src);
};
DECOMP_OFFSET_ASSERT(W31_PushCopyGlobal_7862e0, m_cap, 0x08);
void W31_PushCopyGlobal_7862e0::Push(const u32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(&g_exe_r_alloc, this, 0x20);
    }
    u32* dst = m_first + m_count * 8;
    if (dst != 0) memcpy(dst, src, 0x20);
    ++m_count;
} }


// Family: TLS release via allocator virtual (1 site, 33 B).
// FUNCTION: SpinTires.exe 0x007899a0 _FUN_007899a0 size=33
// RELOC: 0x1 DIR32 _g_O_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007899a0(void* a, void* b) { w31::TlsReleaseO(a, b); }


// Family: push-view / push-alloc-view with 4-byte stride (4 sites, 55 B).
// FUNCTION: SpinTires.exe 0x0078ee10 ?Push@W31_PushAllocView28_78ee10@w31@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w31 { struct W31_PushAllocView28_78ee10 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push(void* alloc, s32* item);
};
DECOMP_OFFSET_ASSERT(W31_PushAllocView28_78ee10, m_cap, 0x08);
s32* W31_PushAllocView28_78ee10::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
} }


// FUNCTION: SpinTires.exe 0x007929b0 ?Push@W31_PushAllocView28_7929b0@w31@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w31 { struct W31_PushAllocView28_7929b0 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push(void* alloc, s32* item);
};
DECOMP_OFFSET_ASSERT(W31_PushAllocView28_7929b0, m_cap, 0x08);
s32* W31_PushAllocView28_7929b0::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
} }


// FUNCTION: SpinTires.exe 0x0078f260 ?Push4@W31_PushView28_78f260@w31@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w31 { struct W31_PushView28_78f260 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push4(s32* item);
};
DECOMP_OFFSET_ASSERT(W31_PushView28_78f260, m_cap, 0x08);
s32* W31_PushView28_78f260::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
} }


// FUNCTION: SpinTires.exe 0x00792a30 ?Push4@W31_PushView28_792a30@w31@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w31 { struct W31_PushView28_792a30 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push4(s32* item);
};
DECOMP_OFFSET_ASSERT(W31_PushView28_792a30, m_cap, 0x08);
s32* W31_PushView28_792a30::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
} }


// Family: TLS arena grow check (1 site, 70 B).
// FUNCTION: SpinTires.exe 0x0078f020 ?W31_TlsB2Grow_78f020@w31@@YAXPAXH@Z size=70
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x41 REL32 ?Alloc@Shrink005a27d0@w31@@QAEXPAXI@Z
namespace w31 { void W31_TlsB2Grow_78f020(void* p, int count) {
    TlsB2* b = (TlsB2*)TlsGetValue(g_ExeQ_CBA834);
    u32 n = (count * 4 + 0x7f) & ~0x7fu;
    u32 a = (n + 0xf) & ~0xfu;
    if ((int)n > (int)b->m_limit || (u32)((char*)p + a) != b->m_cur || b->m_guard == (u32)p) {
        ((Shrink005a27d0*)b)->Alloc(p, a);
        return;
    }
    b->m_cur = (u32)p;
} }


// Family: linear search in int array (2 sites, 51 B).
// FUNCTION: SpinTires.exe 0x00791840 ?IndexOf@W31_IntArray_791840@w31@@QBEHPBHHH@Z size=51
namespace w31 { struct W31_IntArray_791840 {
    s32* m_data; s32 m_count;
    s32 IndexOf(const s32* value, s32 start, s32 end) const;
};
DECOMP_OFFSET_ASSERT(W31_IntArray_791840, m_count, 0x04);
s32 W31_IntArray_791840::IndexOf(const s32* value, s32 start, s32 end) const {
    if (end < 0) end = m_count;
    for (s32 i = start; i < end; ++i) {
        if (m_data[i] == *value) return i;
    }
    return -1;
} }


// FUNCTION: SpinTires.exe 0x00792840 ?IndexOf@W31_IntArray_792840@w31@@QBEHPBHHH@Z size=51
namespace w31 { struct W31_IntArray_792840 {
    s32* m_data; s32 m_count;
    s32 IndexOf(const s32* value, s32 start, s32 end) const;
};
DECOMP_OFFSET_ASSERT(W31_IntArray_792840, m_count, 0x04);
s32 W31_IntArray_792840::IndexOf(const s32* value, s32 start, s32 end) const {
    if (end < 0) end = m_count;
    for (s32 i = start; i < end; ++i) {
        if (m_data[i] == *value) return i;
    }
    return -1;
} }


// Family: scaled virtual forward (1 site, 49 B).
// FUNCTION: SpinTires.exe 0x00798e60 ?Run@W31_WrapEC06W_798e60@w31@@QAEHPAH@Z size=49
namespace w31 { struct W31_WrapEC06W_798e60 {
    void* m_vt;
    s32 Run(s32* io);
};
s32 W31_WrapEC06W_798e60::Run(s32* io) {
    s32 v = *io * 16;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v / 16;
    return r;
} }


// Family: 12-byte element push (1 site, 51 B).
// FUNCTION: SpinTires.exe 0x00799000 ?push@W31_Vec12_799000@w31@@QAEPAUElem12@2@ABU32@@Z size=51
// RELOC: 0x19 REL32 _FUN_00597460
namespace w31 { struct W31_Vec12_799000 {
    Elem12* m_data; int m_size; int m_capacityAndFlags;
    Elem12* push(const Elem12& value);
};
DECOMP_OFFSET_ASSERT(W31_Vec12_799000, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W31_Vec12_799000, m_capacityAndFlags, 0x08);
Elem12* W31_Vec12_799000::push(const Elem12& value) {
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        FUN_00597460((void*)&value, this, 0xc);
    }
    Elem12* result = &m_data[m_size];
    ++m_size;
    return result;
} }


// Family: remove-at-index with 3-word stride (1 site, 53 B).
// FUNCTION: SpinTires.exe 0x00799160 ?RemoveAt@W31_S646d90_799160@w31@@QAEXH@Z size=53
namespace w31 { struct W31_S646d90_799160 {
    int* m_first; int m_count;
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(W31_S646d90_799160, m_count, 0x04);
void W31_S646d90_799160::RemoveAt(int index) {
    --m_count;
    if (m_count != index) {
        int* q = m_first + m_count * 3;
        int* p = m_first + index * 3;
        for (int i = 0; i != 3; ++i) p[i] = q[i];
    }
} }


// Family: push-back pointer with 12-byte stride (1 site, 49 B).
// FUNCTION: SpinTires.exe 0x007992c0 ?Push@W31_PushBack12G_7992c0@w31@@QAEPAUElem12@2@XZ size=49
// RELOC: 0x14 DIR32 _g_EP_00C9D034
// RELOC: 0x19 REL32 _FUN_00597460
namespace w31 { struct W31_PushBack12G_7992c0 {
    Elem12* m_data; u32 m_count; u32 m_capacity;
    Elem12* Push();
};
DECOMP_OFFSET_ASSERT(W31_PushBack12G_7992c0, m_capacity, 0x08);
Elem12* W31_PushBack12G_7992c0::Push() {
    return PushBackPtr(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 12);
} }


// Family: this-adjustor thunks (4 sites, 8 B).
template<u32 Off> struct W31_AdjBaseA { char m_pad[Off - 4]; virtual void Method(); };
template<u32 Off> struct W31_AdjBaseB { virtual void Method(); };

// FUNCTION: SpinTires.exe 0x00799620 ?Method@W31_Adj_799620@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@W31_Adj_799620@@UAEXXZ
extern "C" void __fastcall FUN_00799660(void* self);
struct W31_Adj_799620 : W31_AdjBaseA<8>, W31_AdjBaseB<8> {
    void Method();
};
void W31_Adj_799620::Method() { FUN_00799660(this); }
W31_Adj_799620 g_W31_Adj_799620;


// FUNCTION: SpinTires.exe 0x0079a660 ?Method@W31_Adj_79a660@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@W31_Adj_79a660@@UAEXXZ
extern "C" void __fastcall FUN_0079a6c0(void* self);
struct W31_Adj_79a660 : W31_AdjBaseA<8>, W31_AdjBaseB<8> {
    void Method();
};
void W31_Adj_79a660::Method() { FUN_0079a6c0(this); }
W31_Adj_79a660 g_W31_Adj_79a660;


// FUNCTION: SpinTires.exe 0x0079a670 ?Method@W31_Adj_79a670@@WM@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@W31_Adj_79a670@@UAEXXZ
extern "C" void __fastcall FUN_0079a6c0(void* self);
struct W31_Adj_79a670 : W31_AdjBaseA<12>, W31_AdjBaseB<12> {
    void Method();
};
void W31_Adj_79a670::Method() { FUN_0079a6c0(this); }
W31_Adj_79a670 g_W31_Adj_79a670;


// FUNCTION: SpinTires.exe 0x0079a680 ?Method@W31_Adj_79a680@@WBA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@W31_Adj_79a680@@UAEXXZ
extern "C" void __fastcall FUN_0079a6c0(void* self);
struct W31_Adj_79a680 : W31_AdjBaseA<16>, W31_AdjBaseB<16> {
    void Method();
};
void W31_Adj_79a680::Method() { FUN_0079a6c0(this); }
W31_Adj_79a680 g_W31_Adj_79a680;


// Family: virtual slot-4 tail forward with 32x index (1 site, 18 B).
// FUNCTION: SpinTires.exe 0x0079ccc0 ?Forward@W31_Scale32_79ccc0@w31@@QAEXHH@Z size=18
namespace w31 { struct W31_Scale32_79ccc0 : VtFwd { void Forward(s32 a, s32 b); };
void W31_Scale32_79ccc0::Forward(s32 a, s32 b) { slot(a, b * 32); }
}


// Family: nested virtual dispatch (1 site, 19 B).
// FUNCTION: SpinTires.exe 0x0079cce0 ?Dispatch@W31_Dispatch28_79cce0@w31@@QAEXHH@Z size=19
namespace w31 { struct W31_Dispatch28_79cce0;
struct W31_Inner_79cce0 {
    void* m_pad[4];
    void (__thiscall* m_fn)(W31_Dispatch28_79cce0*, int, int);
};
struct W31_Dispatch28_79cce0 {
    W31_Inner_79cce0* m_p; void* m_pad[2];
    void Dispatch(int a, int b);
};
DECOMP_SIZE_ASSERT(W31_Dispatch28_79cce0, 0x0c);
DECOMP_OFFSET_ASSERT(W31_Inner_79cce0, m_fn, 0x10);
void W31_Dispatch28_79cce0::Dispatch(int a, int b) {
    void (__thiscall* fn)(W31_Dispatch28_79cce0*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
} }


// Family: 32-byte MakeRoom (1 site, 48 B).
// FUNCTION: SpinTires.exe 0x0079cec0 ?MakeRoom@W31_Vec32_79cec0@w31@@QAEPAUElem32@2@XZ size=48
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
namespace w31 { struct Elem32 { u32 m_a[8]; };
struct W31_Vec32_79cec0 {
    Elem32* m_first; u32 m_count; u32 m_cap;
    Elem32* MakeRoom();
};
DECOMP_OFFSET_ASSERT(W31_Vec32_79cec0, m_cap, 0x08);
Elem32* W31_Vec32_79cec0::MakeRoom() {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(&g_exe_r_alloc, this, 0x20);
    }
    return &m_first[m_count++];
} }


// Family: 0x30-scaled slot getter (1 site, 21 B).
// FUNCTION: SpinTires.exe 0x0079d860 ?Call30@W31_VtSlot4_79d860@w31@@QAEXII@Z size=21
namespace w31 { struct W31_VtSlot4_79d860 : VtFwd { void Call30(u32 pad, u32 index); };
void W31_VtSlot4_79d860::Call30(u32 pad, u32 index) { slot(pad, index * 0x30); }
}


// Family: 0x30-stride push (2 sites, 51/49 B).
// FUNCTION: SpinTires.exe 0x0079d8c0 ?Push@W31_PushObj_79d8c0@w31@@QAEPAEPAI@Z size=51
// RELOC: 0x19 REL32 _FUN_00597460
namespace w31 { struct W31_PushObj_79d8c0 {
    u8* m_data; int m_count; int m8;
    u8* Push(u32* ctx);
};
DECOMP_OFFSET_ASSERT(W31_PushObj_79d8c0, m8, 0x08);
u8* W31_PushObj_79d8c0::Push(u32* ctx) {
    if (m_count == (int)(m8 & 0x3fffffff)) {
        FUN_00597460(ctx, this, 0x30);
    }
    u8* p = m_data + m_count * 0x30;
    m_count++;
    return p;
} }


// FUNCTION: SpinTires.exe 0x0079d910 ?Push@W31_PushObj_79d910@w31@@QAEPAEXZ size=49
// RELOC: 0x14 DIR32 _g_AH_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
namespace w31 { struct W31_PushObj_79d910 {
    u8* m_data; int m_count; int m8;
    u8* Push();
};
DECOMP_OFFSET_ASSERT(W31_PushObj_79d910, m8, 0x08);
u8* W31_PushObj_79d910::Push() {
    if (m_count == (int)(m8 & 0x3fffffff)) {
        FUN_00597460(&g_AH_Alloc, this, 0x30);
    }
    u8* p = m_data + m_count * 0x30;
    m_count++;
    return p;
} }


// Family: three-word swap (1 site, 45 B).
// FUNCTION: SpinTires.exe 0x0079e220 ?Swap@W31_AoSwap3_79e220@@QAEXPAU1@@Z size=45
struct W31_AoSwap3_79e220 { s32 m_0, m_4, m_8; void Swap(W31_AoSwap3_79e220* other); };
void W31_AoSwap3_79e220::Swap(W31_AoSwap3_79e220* other) {
    s32 a = m_0, b = m_4, c = m_8;
    m_0 = other->m_0; m_4 = other->m_4; m_8 = other->m_8;
    other->m_0 = a; other->m_4 = b; other->m_8 = c;
}


// Family: conditional setter / forwarder (3 sites, 26/36 B).
// FUNCTION: SpinTires.exe 0x0079e430 ?Check_8e7370@W31_Limit8C_79e430@w31@@QAEXPA_NHH@Z size=36
// RELOC: 0x10 REL32 ?Call@W31_Call_79e430@w31@@QAEHHH@Z
namespace w31 { struct W31_Call_79e430 { int Call(int a, int b); };
struct W31_Limit8C_79e430 {
    u8 m_pad[8]; int m_8;
    void Check_8e7370(bool* out, s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(W31_Limit8C_79e430, m_8, 0x08);
void W31_Limit8C_79e430::Check_8e7370(bool* out, s32 a, s32 b) {
    s32 r = ((W31_Call_79e430*)this)->Call(a, b);
    *out = (r <= m_8);
} }


// FUNCTION: SpinTires.exe 0x0079e460 ?Fwd@W31_Chain_79e460@w31@@QAEPAU12@HH@Z size=26
// RELOC: 0x10 REL32 ?Call_0079e360@W31_Target_79e460@w31@@QAEHHH@Z
namespace w31 { struct W31_Target_79e460 { int Call_0079e360(int a, int b); };
struct W31_Chain_79e460 { W31_Chain_79e460* Fwd(s32 a, s32 b); };
W31_Chain_79e460* W31_Chain_79e460::Fwd(s32 a, s32 b) {
    ((W31_Target_79e460*)this)->Call_0079e360(a, b);
    return this;
} }


// FUNCTION: SpinTires.exe 0x0079e5a0 ?Fwd@W31_Chain_79e5a0@w31@@QAEPAU12@HH@Z size=26
// RELOC: 0x10 REL32 ?Call_0079e460@W31_Target_79e5a0@w31@@QAEHHH@Z
namespace w31 { struct W31_Target_79e5a0 { int Call_0079e460(int a, int b); };
struct W31_Chain_79e5a0 { W31_Chain_79e5a0* Fwd(s32 a, s32 b); };
W31_Chain_79e5a0* W31_Chain_79e5a0::Fwd(s32 a, s32 b) {
    ((W31_Target_79e5a0*)this)->Call_0079e460(a, b);
    return this;
} }


// ---------------------------------------------------------------------------
// Wave 31 harvest notes: claimed 32/32 candidates at 100.0% MATCH (1278 B
// exact); 0 skips.  Every DIR32/REL32 is pinned from the target byte stream.
// ---------------------------------------------------------------------------

// TLS dispatch with shifted flags (36 B).
// FUNCTION: SpinTires.exe 0x00785ea0 _FUN_00785ea0 size=36
// RELOC: 0x01 DIR32 g_EM_TlsIndex
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00785ea0(exe_m::SomeObj* p, int flags) { w38::tlsShiftA<4>(p, flags); }
// FUNCTION: SpinTires.exe 0x00785ed0 _FUN_00785ed0 size=36
// RELOC: 0x01 DIR32 g_EM_TlsIndex
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00785ed0(exe_m::SomeObj* p, int flags) { w38::tlsShiftA<5>(p, flags); }
