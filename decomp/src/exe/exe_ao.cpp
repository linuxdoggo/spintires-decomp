#include <math.h>

// ---------------------------------------------------------------------------
// Not reconstructed from this range (kept out of the unit on purpose):
//
//   0x00904c20 (57B) hkObjectCopier ctor - the target keeps byte members that
//       overlap 32-bit fields (bytes at +0x09 / +0x0D read back against the
//       4-byte stores at +0x08 / +0x0C); no clean member model reproduces it.
//   0x009106f0 (10B) __thiscall body that stores its first stack argument but
//       returns with `ret 8` (a second, unused stack argument). LTCG-ABI wall:
//       no standard C++ signature has that shape.
//   0x009120c0 (14B), 0x009120d0 (17B), 0x009120f0 (23B) - the first stack
//       argument is never read and the second is used as a base pointer;
//       the arguments do not sit where a standard convention puts them.
//   0x00912110 (63B), 0x009121c0 (144B) - 16-byte-aligned frame
//       (`and esp,-16`) with x87 values round-tripped through stack temporaries
//       (LTCG backend artifact), not expressible as ordinary C++ source.
//   0x009139f0 (23B), 0x00913a10 (23B), 0x0091a950 (23B) - FCMOV min/max
//       selection; FP-convention wall (documented and skipped).
//   0x0091eec0 (33B) - comparison whose signed/unsigned expression mix is not
//       yet recovered.
//   0x0091f2e0 (37B) - function-local static initialization guard whose guard
//       and object live at fixed absolute .data addresses.
//   0x0091fc70 (149B) - binary search over 8-byte records; not attempted.
// ---------------------------------------------------------------------------
#include "exe/exe_ao.h"

namespace exe_ao {

// FUNCTION: SpinTires.exe 0x009002b0 ??0Vec3A@exe_ao@@QAE@XZ size=23
Vec3A::Vec3A() {
    m_begin = 0;
    m_end = 0;
    m_capacity = -1;
}

// FUNCTION: SpinTires.exe 0x009041d0 ??0Vec3B@exe_ao@@QAE@XZ size=23
Vec3B::Vec3B() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x0091fdb0 ??0Vec3C@exe_ao@@QAE@XZ size=13
Vec3C::Vec3C() {
    m_a = 0;
    m_b = 0;
    m_c = 0;
}

// Residue: target `mov dword ptr [eax+0x8], 0x80000000` vs base `mov [eax+0xc], ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x00903190 ??0Rope7A@exe_ao@@QAE@XZ size=32
Rope7A::Rope7A() {
    m_begin = 0;
    m_end = 0;
    m_capacity = 0x80000000u;
    m_count = 0;
    m_extra = 0;
    m_invalidA = -1;
    m_invalidB = -1;
}

// FUNCTION: SpinTires.exe 0x00904230 ?Length@PackedLenA@exe_ao@@QBEHXZ size=9
int PackedLenA::Length() const {
    return m_lenFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x009016e0 ?At@Arr4A@exe_ao@@QBEPAHH@Z size=12
s32* Arr4A::At(int index) const {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x009085d0 ?Last@Range4A@exe_ao@@QBEPAHXZ size=10
s32* Range4A::Last() const {
    return m_base + m_count - 1;
}

// FUNCTION: SpinTires.exe 0x00902a60 ?Clear@HeadCountA@exe_ao@@QAEXXZ size=8
void HeadCountA::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x009085f0 ??0Range3A@exe_ao@@QAE@HHI@Z size=31
Range3A::Range3A(s32 begin, s32 end, u32 flags) {
    m_begin = begin;
    m_end = end;
    m_flags = flags | 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00908840 ??0Range3B@exe_ao@@QAE@HHI@Z size=31
Range3B::Range3B(s32 begin, s32 end, u32 flags) {
    m_begin = begin;
    m_end = end;
    m_flags = flags | 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00904b90 ??0QuadA@exe_ao@@QAE@HHHH@Z size=32
QuadA::QuadA(s32 a, s32 b, s32 c, s32 d) {
    m_a = a;
    m_b = b;
    m_c = c;
    m_d = d;
}

// FUNCTION: SpinTires.exe 0x00908b00 ?Set@PairA@exe_ao@@QAEXHH@Z size=16
void PairA::Set(s32 a, s32 b) {
    m_a = a;
    m_b = b;
}

// FUNCTION: SpinTires.exe 0x0091ed90 ?Set@PairB@exe_ao@@QAEPAU12@HH@Z size=18
PairB* PairB::Set(s32 a, s32 b) {
    m_a = a;
    m_b = b;
    return this;
}

// FUNCTION: SpinTires.exe 0x00904220 ?AddInts@exe_ao@@YAHHH@Z size=11
int AddInts(int a, int b) {
    return b + a;
}

// FUNCTION: SpinTires.exe 0x00906850 ?MinInt@exe_ao@@YAHHH@Z size=15
int MinInt(int a, int b) {
    return a < b ? a : b;
}

// FUNCTION: SpinTires.exe 0x009042c0 ??0VecCap02@exe_ao@@QAE@XZ size=23
VecCap02::VecCap02() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x00906800 ??0VecCap03@exe_ao@@QAE@XZ size=23
VecCap03::VecCap03() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x009069a0 ??0VecCap04@exe_ao@@QAE@XZ size=23
VecCap04::VecCap04() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x00908590 ??0VecCap05@exe_ao@@QAE@XZ size=23
VecCap05::VecCap05() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x00908740 ??0VecCap06@exe_ao@@QAE@XZ size=23
VecCap06::VecCap06() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x00909fe0 ??0VecCap07@exe_ao@@QAE@XZ size=23
VecCap07::VecCap07() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x0090a0d0 ??0VecCap08@exe_ao@@QAE@XZ size=23
VecCap08::VecCap08() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x0090a930 ??0VecCap09@exe_ao@@QAE@XZ size=23
VecCap09::VecCap09() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x0090bc30 ??0VecCap10@exe_ao@@QAE@XZ size=23
VecCap10::VecCap10() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x00910eb0 ??0VecCap11@exe_ao@@QAE@XZ size=23
VecCap11::VecCap11() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x00910f00 ??0VecCap12@exe_ao@@QAE@XZ size=23
VecCap12::VecCap12() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x00910f50 ??0VecCap13@exe_ao@@QAE@XZ size=23
VecCap13::VecCap13() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x00911210 ??0VecCap14@exe_ao@@QAE@XZ size=23
VecCap14::VecCap14() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x00911230 ??0VecCap15@exe_ao@@QAE@XZ size=23
VecCap15::VecCap15() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x00911250 ??0VecCap16@exe_ao@@QAE@XZ size=23
VecCap16::VecCap16() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x00913120 ??0VecCap17@exe_ao@@QAE@XZ size=23
VecCap17::VecCap17() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x00913170 ??0VecCap18@exe_ao@@QAE@XZ size=23
VecCap18::VecCap18() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x00913550 ??0VecCap19@exe_ao@@QAE@XZ size=23
VecCap19::VecCap19() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x00913570 ??0VecCap20@exe_ao@@QAE@XZ size=23
VecCap20::VecCap20() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x0091ef30 ??0VecCap21@exe_ao@@QAE@XZ size=23
VecCap21::VecCap21() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x0091ef50 ??0VecCap22@exe_ao@@QAE@XZ size=23
VecCap22::VecCap22() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x0091ef90 ??0VecCap23@exe_ao@@QAE@XZ size=23
VecCap23::VecCap23() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x0091f440 ??0VecCap24@exe_ao@@QAE@XZ size=23
VecCap24::VecCap24() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x0091f460 ??0VecCap25@exe_ao@@QAE@XZ size=23
VecCap25::VecCap25() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x0091f480 ??0VecCap26@exe_ao@@QAE@XZ size=23
VecCap26::VecCap26() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x0091f4a0 ??0VecCap27@exe_ao@@QAE@XZ size=23
VecCap27::VecCap27() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x0091f960 ??0VecCap28@exe_ao@@QAE@XZ size=23
VecCap28::VecCap28() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x00904a10 ??0VecNeg02@exe_ao@@QAE@XZ size=23
VecNeg02::VecNeg02() {
    m_begin = 0;
    m_end = 0;
    m_capacity = -1;
}

// FUNCTION: SpinTires.exe 0x009114f0 ??0VecNeg03@exe_ao@@QAE@XZ size=23
VecNeg03::VecNeg03() {
    m_begin = 0;
    m_end = 0;
    m_capacity = -1;
}

// FUNCTION: SpinTires.exe 0x0091fa50 ??0VecNeg04@exe_ao@@QAE@XZ size=23
VecNeg04::VecNeg04() {
    m_begin = 0;
    m_end = 0;
    m_capacity = -1;
}

// FUNCTION: SpinTires.exe 0x0091fdc0 ??0VecZero02@exe_ao@@QAE@XZ size=13
VecZero02::VecZero02() {
    m_a = 0;
    m_b = 0;
    m_c = 0;
}

// FUNCTION: SpinTires.exe 0x00906930 ?Length@PackedLen02@exe_ao@@QBEHXZ size=9
int PackedLen02::Length() const {
    return m_lenFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00908610 ?Length@PackedLen03@exe_ao@@QBEHXZ size=9
int PackedLen03::Length() const {
    return m_lenFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0090a5a0 ?Length@PackedLen04@exe_ao@@QBEHXZ size=9
int PackedLen04::Length() const {
    return m_lenFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0090a5b0 ?Length@PackedLen05@exe_ao@@QBEHXZ size=9
int PackedLen05::Length() const {
    return m_lenFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0090aba0 ?Length@PackedLen06@exe_ao@@QBEHXZ size=9
int PackedLen06::Length() const {
    return m_lenFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x009131d0 ?Length@PackedLen07@exe_ao@@QBEHXZ size=9
int PackedLen07::Length() const {
    return m_lenFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00913200 ?Length@PackedLen08@exe_ao@@QBEHXZ size=9
int PackedLen08::Length() const {
    return m_lenFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0091f0d0 ?Length@PackedLen09@exe_ao@@QBEHXZ size=9
int PackedLen09::Length() const {
    return m_lenFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0091f0f0 ?Length@PackedLen10@exe_ao@@QBEHXZ size=9
int PackedLen10::Length() const {
    return m_lenFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00901860 ?At@Arr402@exe_ao@@QBEPAHH@Z size=12
s32* Arr402::At(int index) const {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x009019b0 ?At@Arr403@exe_ao@@QBEPAHH@Z size=12
s32* Arr403::At(int index) const {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x009085c0 ?At@Arr404@exe_ao@@QBEPAHH@Z size=12
s32* Arr404::At(int index) const {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x00909fd0 ?At@Arr405@exe_ao@@QBEPAHH@Z size=12
s32* Arr405::At(int index) const {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x0091f020 ?At@Arr406@exe_ao@@QBEPAHH@Z size=12
s32* Arr406::At(int index) const {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x00902730 ?At@Arr801@exe_ao@@QBEPAHH@Z size=12
s32* Arr801::At(int index) const {
    return m_data + index * 2;
}

// FUNCTION: SpinTires.exe 0x00906a50 ?At@Arr802@exe_ao@@QBEPAHH@Z size=12
s32* Arr802::At(int index) const {
    return m_data + index * 2;
}

// FUNCTION: SpinTires.exe 0x0090a000 ?At@Arr803@exe_ao@@QBEPAHH@Z size=12
s32* Arr803::At(int index) const {
    return m_data + index * 2;
}

// FUNCTION: SpinTires.exe 0x0090a010 ?At@Arr804@exe_ao@@QBEPAHH@Z size=12
s32* Arr804::At(int index) const {
    return m_data + index * 2;
}

// FUNCTION: SpinTires.exe 0x00910f30 ?At@Arr805@exe_ao@@QBEPAHH@Z size=12
s32* Arr805::At(int index) const {
    return m_data + index * 2;
}

// FUNCTION: SpinTires.exe 0x00910f80 ?At@Arr806@exe_ao@@QBEPAHH@Z size=12
s32* Arr806::At(int index) const {
    return m_data + index * 2;
}

// FUNCTION: SpinTires.exe 0x00913150 ?At@Arr807@exe_ao@@QBEPAHH@Z size=12
s32* Arr807::At(int index) const {
    return m_data + index * 2;
}

// FUNCTION: SpinTires.exe 0x0091efc0 ?At@Arr808@exe_ao@@QBEPAHH@Z size=12
s32* Arr808::At(int index) const {
    return m_data + index * 2;
}

// FUNCTION: SpinTires.exe 0x0091f0b0 ?At@Arr809@exe_ao@@QBEPAHH@Z size=12
s32* Arr809::At(int index) const {
    return m_data + index * 2;
}

// FUNCTION: SpinTires.exe 0x00906830 ?At@Arr1601@exe_ao@@QBEPAHH@Z size=12
s32* Arr1601::At(int index) const {
    return m_data + index * 4;
}

// FUNCTION: SpinTires.exe 0x009131a0 ?At@Arr1602@exe_ao@@QBEPAHH@Z size=12
s32* Arr1602::At(int index) const {
    return m_data + index * 4;
}

// FUNCTION: SpinTires.exe 0x00904200 ?At@Arr1201@exe_ao@@QBEPAHH@Z size=15
s32* Arr1201::At(int index) const {
    return m_data + index * 3;
}

// FUNCTION: SpinTires.exe 0x00910ee0 ?At@Arr1202@exe_ao@@QBEPAHH@Z size=15
s32* Arr1202::At(int index) const {
    return m_data + index * 3;
}

// FUNCTION: SpinTires.exe 0x0091ef70 ?At@Arr1203@exe_ao@@QBEPAHH@Z size=15
s32* Arr1203::At(int index) const {
    return m_data + index * 3;
}

// FUNCTION: SpinTires.exe 0x0091f090 ?At@Arr1204@exe_ao@@QBEPAHH@Z size=15
s32* Arr1204::At(int index) const {
    return m_data + index * 3;
}

// FUNCTION: SpinTires.exe 0x0090a960 ?At@Arr2401@exe_ao@@QBEPAHH@Z size=15
s32* Arr2401::At(int index) const {
    return m_data + index * 6;
}

// FUNCTION: SpinTires.exe 0x0091efd0 ?Last@End8A@exe_ao@@QBEPAHXZ size=10
s32* End8A::Last() const {
    return m_base + m_count * 2 + (-2);
}

// FUNCTION: SpinTires.exe 0x0091f030 ?Last@End4A@exe_ao@@QBEPAHXZ size=10
s32* End4A::Last() const {
    return m_base + m_count * 1 + (-1);
}

// FUNCTION: SpinTires.exe 0x00904330 ?Clear@HeadCount02@exe_ao@@QAEXXZ size=8
void HeadCount02::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x00906b50 ?Clear@HeadCount03@exe_ao@@QAEXXZ size=8
void HeadCount03::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x00911000 ?Clear@HeadCount04@exe_ao@@QAEXXZ size=8
void HeadCount04::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x009110d0 ?Clear@HeadCount05@exe_ao@@QAEXXZ size=8
void HeadCount05::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x00913210 ?Clear@HeadCount06@exe_ao@@QAEXXZ size=8
void HeadCount06::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x00913800 ?Clear@HeadCount07@exe_ao@@QAEXXZ size=8
void HeadCount07::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x0091f1d0 ?Clear@HeadCount08@exe_ao@@QAEXXZ size=8
void HeadCount08::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x0091f520 ?Clear@HeadCount09@exe_ao@@QAEXXZ size=8
void HeadCount09::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x0090c540 ?Set@PairC@exe_ao@@QAEXHH@Z size=16
void PairC::Set(s32 a, s32 b) {
    m_a = a;
    m_b = b;
}

// FUNCTION: SpinTires.exe 0x0091f270 ?Set@PairD@exe_ao@@QAEPAU12@HH@Z size=18
PairD* PairD::Set(s32 a, s32 b) {
    m_a = a;
    m_b = b;
    return this;
}

// FUNCTION: SpinTires.exe 0x00906960 ?AddInts2@exe_ao@@YAHHH@Z size=11
int AddInts2(int a, int b) {
    return b + a;
}

// FUNCTION: SpinTires.exe 0x0091ec60 ?AddInts3@exe_ao@@YAHHH@Z size=11
int AddInts3(int a, int b) {
    return b + a;
}

// FUNCTION: SpinTires.exe 0x0091f1c0 ?AddInts4@exe_ao@@YAHHH@Z size=11
int AddInts4(int a, int b) {
    return b + a;
}


// FUNCTION: SpinTires.exe 0x00904100 ??0Ctor1A@exe_ao@@QAE@H@Z size=11
Ctor1A::Ctor1A(s32 v) {
    m_v = v;
}

// FUNCTION: SpinTires.exe 0x0091eeb0 ??0Ctor1B@exe_ao@@QAE@H@Z size=11
Ctor1B::Ctor1B(s32 v) {
    m_v = v;
}

// FUNCTION: SpinTires.exe 0x0091ee80 ??0OneA@exe_ao@@QAE@XZ size=9
OneA::OneA() {
    m_v = 0;
}

// FUNCTION: SpinTires.exe 0x0091eea0 ??0OneB@exe_ao@@QAE@XZ size=9
OneB::OneB() {
    m_v = 0;
}

// FUNCTION: SpinTires.exe 0x00906880 ?Set@SetA@exe_ao@@QAEXH@Z size=9
void SetA::Set(s32 v) {
    m_v = v;
}

// FUNCTION: SpinTires.exe 0x00918740 ?Set@SetB@exe_ao@@QAEXH@Z size=9
void SetB::Set(s32 v) {
    m_v = v;
}

// FUNCTION: SpinTires.exe 0x00912010 ??0PairMinA@exe_ao@@QAE@XZ size=16
PairMinA::PairMinA() {
    m_a = 0x7fffffff;
    m_b = 0;
}

// FUNCTION: SpinTires.exe 0x00912150 ??0PairMinB@exe_ao@@QAE@XZ size=24
PairMinB::PairMinB() {
    m_a = 0x7fffffff;
    m_b = 0;
    m_c = 0x7fffffff;
    m_d = 0;
}

// FUNCTION: SpinTires.exe 0x0091a750 ??0WideA@exe_ao@@QAE@XZ size=17
WideA::WideA() {
    m_x8 = -1;
    m_x34 = 7;
}

// FUNCTION: SpinTires.exe 0x00913080 ?Init@Short6A@exe_ao@@QAEXXZ size=35
void Short6A::Init() {
    m_4 = 0xffff;
    m_2 = 0xffff;
    m_0 = 0xffff;
    m_c = 0;
    m_a = 0;
    m_8 = 0;
}

// FUNCTION: SpinTires.exe 0x00919ee0 ?Init@Short6B@exe_ao@@QAEXXZ size=35
void Short6B::Init() {
    m_4 = 0;
    m_2 = 0;
    m_0 = 0;
    m_c = 0xffff;
    m_a = 0xffff;
    m_8 = 0xffff;
}

// FUNCTION: SpinTires.exe 0x0090c4f0 ?NonEmpty@FlagA@exe_ao@@QBE_NXZ size=8
bool FlagA::NonEmpty() const {
    return m_v != 0;
}

// FUNCTION: SpinTires.exe 0x00910840 ?NonEmpty@FlagB@exe_ao@@QBE_NXZ size=9
bool FlagB::NonEmpty() const {
    return m_v != 0;
}

// FUNCTION: SpinTires.exe 0x0091edd0 ?NonEmpty@FlagC@exe_ao@@QBE_NXZ size=8
bool FlagC::NonEmpty() const {
    return m_v != 0;
}

// FUNCTION: SpinTires.exe 0x00912090 ?NonNegative@SignA@exe_ao@@QBE_NXZ size=8
bool SignA::NonNegative() const {
    return m_v >= 0;
}

// FUNCTION: SpinTires.exe 0x009120a0 ?IsMax@MaxA@exe_ao@@QBE_NXZ size=12
bool MaxA::IsMax() const {
    return m_v == 0x7fffffff;
}

// FUNCTION: SpinTires.exe 0x00912050 ?ClearSign@MaskA@exe_ao@@QBEIXZ size=8
u32 MaskA::ClearSign() const {
    return m_v & 0x7fffffff;
}

// FUNCTION: SpinTires.exe 0x0090a6f0 ?ClearSign@MaskB@exe_ao@@QBEIXZ size=9
u32 MaskB::ClearSign() const {
    return m_v & 0x7fffffff;
}

// FUNCTION: SpinTires.exe 0x0090a700 ?BumpAndClearSign@MaskPlusA@exe_ao@@QBEIXZ size=10
u32 MaskPlusA::BumpAndClearSign() const {
    return (m_v + 1) & 0x7fffffff;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00906980 ?Store@OutFlagA@exe_ao@@QBEXPA_N@Z size=16
void OutFlagA::Store(bool* out) const {
    *out = m_v ? true : false;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00908720 ?Store@OutFlagB@exe_ao@@QBEXPAEH@Z size=19
void OutFlagB::Store(u8* out, s32 limit) const {
    *out = limit <= m_v;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0090aa10 ?Store@OutFlagC@exe_ao@@QBEXPAEH@Z size=19
void OutFlagC::Store(u8* out, s32 limit) const {
    bool flag = limit <= m_v;
    *out = flag;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x009111e0 ?Store@OutFlagD@exe_ao@@QBEXPAEH@Z size=19
void OutFlagD::Store(u8* out, s32 limit) const {
    *out = (limit <= m_v) ? true : false;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x009067e0 ?Store@OutFlagE@exe_ao@@QBEXPAE@Z size=17
void OutFlagE::Store(u8* out) const {
    *out = m_other != m_v;
}

// Residue: target `test dword ptr [ecx+0x4], 0x80000000` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x0090a720 ?Store@OutFlagF@exe_ao@@QBEXPAE@Z size=19
void OutFlagF::Store(u8* out) const {
    *out = (m_v & 0x80000000) ? false : true;
}

// FUNCTION: SpinTires.exe 0x009067d0 ?And@AndA@exe_ao@@QBEII@Z size=9
u32 AndA::And(u32 mask) const {
    return m_v & mask;
}

// FUNCTION: SpinTires.exe 0x0090a740 ?IsPow2@exe_ao@@YA_NI@Z size=15
bool IsPow2(u32 v) {
    return (v & (v - 1)) == 0;
}

// FUNCTION: SpinTires.exe 0x0090ab00 ?RoundUpPow2Times12@exe_ao@@YAHH@Z size=30
int RoundUpPow2Times12(int n) {
    int n2 = n * 2;
    int r = 8;
    while (r < n2) {
        r *= 2;
    }
    return r * 12;
}

// FUNCTION: SpinTires.exe 0x009130d0 ?Linear@exe_ao@@YAHH@Z size=9
int Linear(int n) {
    return n * 2 + 8;
}

// FUNCTION: SpinTires.exe 0x009130e0 ?SafeDiv@exe_ao@@YAHHH@Z size=19
int SafeDiv(int a, int b) {
    if (b == 0) {
        return 0;
    }
    return a / b;
}

// FUNCTION: SpinTires.exe 0x0091eef0 ?ShiftPairA@exe_ao@@YAHH@Z size=17
int ShiftPairA(int i) {
    return (9 >> (i * 2)) & 3;
}

// FUNCTION: SpinTires.exe 0x0091ef10 ?ShiftPairB@exe_ao@@YAHH@Z size=17
int ShiftPairB(int i) {
    return (0x12 >> (i * 2)) & 3;
}

// FUNCTION: SpinTires.exe 0x0090aae0 ?Set@Ctor3A@exe_ao@@QAEXHIH@Z size=30
void Ctor3A::Set(s32 a, u32 b, s32 c) {
    m_a = a;
    m_b = b | 0x80000000;
    m_c = c - 1;
}

// Residue: target `mov [eax+0x4], edx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x0090b470 ??0Ctor2A@exe_ao@@QAE@HH@Z size=33
Ctor2A::Ctor2A(s32 a, s32 b) {
    m_a = a;
    m_b = b;
    m_c = 0;
    m_d = 0;
    m_e = -1;
}


// FUNCTION: SpinTires.exe 0x0090a580 ?ReadInt@exe_ao@@YAHPBEPAH@Z size=19
int ReadInt(const u8* base, int* cursor) {
    int offset = *cursor;
    *cursor = offset + 4;
    return *(const s32*)(base + offset);
}

// FUNCTION: SpinTires.exe 0x0091f140 ?SplitBitsA@exe_ao@@YAXHPAH0@Z size=25
void SplitBitsA(int v, int* aligned, int* tag) {
    *tag = v & 3;
    *aligned = v & ~3;
}

// FUNCTION: SpinTires.exe 0x0091f610 ?SplitBitsB@exe_ao@@YAXHPAH0@Z size=25
void SplitBitsB(int v, int* aligned, int* tag) {
    *tag = v & 3;
    *aligned = v & ~3;
}

// FUNCTION: SpinTires.exe 0x0091fa30 ??0PackedA@exe_ao@@QAE@PBI@Z size=24
PackedA::PackedA(const u32* p) {
    u32 v = *p;
    m_tag = v & 3;
    m_value = v & ~3;
}

// FUNCTION: SpinTires.exe 0x0091fd70 ??0PackedB@exe_ao@@QAE@H@Z size=22
PackedB::PackedB(int v) {
    m_tag = v & 3;
    m_value = v & ~3;
}

// Residue: target `mov ecx, [ecx+eax*0x4+0x14]` vs base `mov eax, [ecx+eax*0x4+0x14]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0091fd90 ?Get@PackedVecA@exe_ao@@QBEXPAH@Z size=29
void PackedVecA::Get(s32* out) const {
    u32 v = m_data[m_index + 5];
    out[1] = v & 3;
    out[0] = v & ~3;
}

// FUNCTION: SpinTires.exe 0x0091fe20 ?IsEmpty@PackedVecA@exe_ao@@QBE_NXZ size=18
bool PackedVecA::IsEmpty() const {
    return (m_data[m_index + 5] & ~3) == 0;
}

// FUNCTION: SpinTires.exe 0x00919f30 ?Set@Set3A@exe_ao@@QAEXHHH@Z size=23
void Set3A::Set(s32 a, s32 b, s32 c) {
    m_0 = a;
    m_4 = b;
    m_8 = c;
}

// Residue: target `mov ecx, [ecx+0x4]` vs base `mov [eax], edx` (register/schedule).
// FUNCTION: SpinTires.exe 0x0091ee50 ?Get@PairHolderA@exe_ao@@QBEXPAUPair@2@@Z size=17
void PairHolderA::Get(Pair* out) const {
    *out = m_pair;
}

// FUNCTION: SpinTires.exe 0x0091ed20 ??0PairHolderB@exe_ao@@QAE@PBUPair@1@@Z size=19
PairHolderB::PairHolderB(const Pair* p) {
    m_a = p->m_a;
    m_b = p->m_b;
}

// FUNCTION: SpinTires.exe 0x0091ed40 ?Set@Ptr3A@exe_ao@@QAEXPBH00@Z size=30
void Ptr3A::Set(const s32* a, const s32* b, const s32* c) {
    m_8 = *a;
    m_c = *b;
    m_10 = *c;
}

// FUNCTION: SpinTires.exe 0x0091ed60 ?Get@InlineArrA@exe_ao@@QBEHH@Z size=11
s32 InlineArrA::Get(int i) const {
    return m_arr[i];
}

// FUNCTION: SpinTires.exe 0x0091ed70 ?At@InlineArrA@exe_ao@@QAEPAHH@Z size=11
s32* InlineArrA::At(int i) {
    return &m_arr[i];
}

// FUNCTION: SpinTires.exe 0x0091ee90 ?At@InlineArrB@exe_ao@@QAEPAHH@Z size=11
s32* InlineArrB::At(int i) {
    return &m_arr[i];
}

// Residue: target `mov eax, ecx` vs base `mov eax, [ecx]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0091ee20 ?Advance@LinkA@exe_ao@@QAEXXZ size=13
void LinkA::Advance() {
    LinkA* p = this;
    if (p->m_next) {
        p->m_next = p->m_next->m_next;
    }
}

// FUNCTION: SpinTires.exe 0x0091ee40 ?SelfIfSet@LinkA@exe_ao@@QAEPAU12@XZ size=9
LinkA* LinkA::SelfIfSet() {
    return m_next ? this : 0;
}

// FUNCTION: SpinTires.exe 0x0091ee70 ?SelfIfSet@LinkB@exe_ao@@QAEPAU12@XZ size=9
LinkB* LinkB::SelfIfSet() {
    return m_next ? this : 0;
}

// FUNCTION: SpinTires.exe 0x0091f240 ?Total@TripleA@exe_ao@@QBEHXZ size=19
int TripleA::Total() const {
    return m_p10->m_value + m_pC->m_value + m_p8->m_value;
}

// Residue: target `mov ecx, [ecx+0x4]` vs base `mov [eax], edx` (register/schedule).
// FUNCTION: SpinTires.exe 0x0091f310 ?Get@BitPairA@exe_ao@@QBEXPAH@Z size=29
void BitPairA::Get(s32* out) const {
    out[0] = (s32)m_value;
    out[1] = (9 >> (m_tag * 2)) & 3;
}

// Residue: target `mov ecx, [ecx+0x4]` vs base `mov [eax], edx` (register/schedule).
// FUNCTION: SpinTires.exe 0x0091f330 ?Get@BitPairB@exe_ao@@QBEXPAH@Z size=29
void BitPairB::Get(s32* out) const {
    out[0] = (s32)m_value;
    out[1] = (0x12 >> (m_tag * 2)) & 3;
}

// FUNCTION: SpinTires.exe 0x0091f350 ?Slot@BitPairA@exe_ao@@QBEPAHXZ size=24
s32* BitPairA::Slot() const {
    return m_value + 2 + ((9 >> (m_tag * 2)) & 3);
}

// FUNCTION: SpinTires.exe 0x0091f370 ?Slot@BitPairB@exe_ao@@QBEPAHXZ size=24
s32* BitPairB::Slot() const {
    return m_value + 2 + ((0x12 >> (m_tag * 2)) & 3);
}

// Residue: target `mov ecx, [ecx+0x1c]` vs base `mov eax, [ecx+0x1c]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0091f3f0 ?Get@Word1C@exe_ao@@QBEXAAH@Z size=12
void Word1C::Get(s32& out) const {
    out = m_word;
}

// FUNCTION: SpinTires.exe 0x0091f4f0 ?MixInts@exe_ao@@YAHII@Z size=46
int MixInts(u32 a, u32 b) {
    if (a < b) {
        return a * 0x3442a5 ^ b * 0x1958e9;
    }
    return b * 0x3442a5 ^ a * 0x1958e9;
}

// FUNCTION: SpinTires.exe 0x0091f570 ?Shrink@CountVecA@exe_ao@@QAEXH@Z size=10
void CountVecA::Shrink(int n) {
    m_count -= n;
}

// Residue: target `lea eax, [edx+eax*0x4]` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x0091f5c0 ?Push@CountVecA@exe_ao@@QAEXPBH@Z size=22
void CountVecA::Push(const s32* v) {
    s32* p = m_data + m_count;
    *p = *v;
    m_count++;
}

// FUNCTION: SpinTires.exe 0x0091f630 ?ModAt@CountVecA@exe_ao@@QAEPAHH@Z size=20
s32* CountVecA::ModAt(int i) {
    u32 index = (u32)i % (u32)m_count;
    return m_data + index * 3;
}

// FUNCTION: SpinTires.exe 0x0091ec70 ?Copy@Block3A@exe_ao@@QBEXPAUVec4@2@00@Z size=83
void Block3A::Copy(Vec4* a, Vec4* b, Vec4* c) const {
    *a = m_a;
    *b = m_b;
    *c = m_c;
}


// FUNCTION: SpinTires.exe 0x00910fb0 ?End@End8B@exe_ao@@QBEPAHXZ size=9
s32* End8B::End() const {
    return m_base + m_count * 2;
}

// FUNCTION: SpinTires.exe 0x009111c0 ?GetKey@Elem8A@exe_ao@@QBEHH@Z size=12
s32 Elem8A::GetKey(int i) const {
    return m_data[i].m_a;
}

// FUNCTION: SpinTires.exe 0x009111d0 ?GetValue@Elem8A@exe_ao@@QBEHH@Z size=13
s32 Elem8A::GetValue(int i) const {
    return m_data[i].m_b;
}

// FUNCTION: SpinTires.exe 0x00908930 ?NextUsed@Find8A@exe_ao@@QBEHH@Z size=33
int Find8A::NextUsed(int i) const {
    for (i++; i <= m_count; i++) {
        if (m_data[i].m_a != -1) {
            break;
        }
    }
    return i;
}

// FUNCTION: SpinTires.exe 0x00911530 ?NextUsed@Find8B@exe_ao@@QBEHH@Z size=33
int Find8B::NextUsed(int i) const {
    for (i++; i <= m_count; i++) {
        if (m_data[i].m_a != -1) {
            break;
        }
    }
    return i;
}

// FUNCTION: SpinTires.exe 0x0090a9e0 ?NextUsed@Find12A@exe_ao@@QBEHH@Z size=38
int Find12A::NextUsed(int i) const {
    for (i++; i <= m_count; i++) {
        if (m_data[i].m_key != -1) {
            break;
        }
    }
    return i;
}

// FUNCTION: SpinTires.exe 0x00911050 ?CopyPairsA@exe_ao@@YAXPAUPair@1@PBU21@H@Z size=41
void CopyPairsA(Pair* dst, const Pair* src, int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

// Residue: target `mov edx, [esp+0x8]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x009110a0 ?CopyPairsCheckA@exe_ao@@YAXPAUPair@1@PBU21@H@Z size=45
void CopyPairsCheckA(Pair* dst, const Pair* src, int n) {
    if (n > 0) {
        do {
            if (dst) {
                *dst = *src;
            }
            dst++;
            src++;
        } while (--n);
    }
}

// FUNCTION: SpinTires.exe 0x00911120 ?CopyPairsB@exe_ao@@YAXPAUPair@1@PBU21@H@Z size=41
void CopyPairsB(Pair* dst, const Pair* src, int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

// Residue: target `mov edx, [esp+0x8]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00911170 ?CopyPairsCheckB@exe_ao@@YAXPAUPair@1@PBU21@H@Z size=45
void CopyPairsCheckB(Pair* dst, const Pair* src, int n) {
    if (n > 0) {
        do {
            if (dst) {
                *dst = *src;
            }
            dst++;
            src++;
        } while (--n);
    }
}

// FUNCTION: SpinTires.exe 0x009135d0 ?FillPairsA@exe_ao@@YAXPAUPair@1@H@Z size=38
void FillPairsA(Pair* p, int n) {
    if (n > 0) {
        do {
            if (p) {
                p->m_a = 0x7fffffff;
                p->m_b = 0;
            }
            p++;
        } while (--n);
    }
}

// FUNCTION: SpinTires.exe 0x00908630 ?FillScalarA@exe_ao@@YAXPAHHPBH@Z size=33
void FillScalarA(s32* dst, int n, const s32* src) {
    for (int i = 0; i < n; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x0091f110 ?FillScalarB@exe_ao@@YAXPAHHPBH@Z size=33
void FillScalarB(s32* dst, int n, const s32* src) {
    for (int i = 0; i < n; i++) {
        dst[i] = *src;
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00911920 ?IsAlpha@exe_ao@@YAXPAED@Z size=36
void IsAlpha(u8* out, char c) {
    *out = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00911950 ?IsSpace@exe_ao@@YAXPAED@Z size=38
void IsSpace(u8* out, char c) {
    *out = c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

// FUNCTION: SpinTires.exe 0x00911980 ?Std12@exe_ao@@YGHH@Z size=8
int __stdcall Std12(int unused) {
    return 12;
}

// FUNCTION: SpinTires.exe 0x00911ed0 ?Trim@TrimA@exe_ao@@QAEXXZ size=18
void TrimA::Trim() {
    if (m_10 > m_14 + m_0C) {
        m_10--;
    }
}

// FUNCTION: SpinTires.exe 0x00913100 ??0CtorByteA@exe_ao@@QAE@E@Z size=11
CtorByteA::CtorByteA(u8 v) {
    m_v = v;
}

// FUNCTION: SpinTires.exe 0x009139d0 ?Set@Ftor3A@exe_ao@@QAEXHMM@Z size=23
void Ftor3A::Set(s32 a, float b, float c) {
    m_b = b;
    m_a = a;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x00919ea0 ?Copy@Block16A@exe_ao@@QAEXPBH@Z size=29
void Block16A::Copy(const s32* src) {
    m_v[0] = src[0];
    m_v[1] = src[1];
    m_v[2] = src[2];
    m_v[3] = src[3];
}

// FUNCTION: SpinTires.exe 0x00919ec0 ?Store@ShortPackA@exe_ao@@QAEXI@Z size=18
void ShortPackA::Store(u32 v) {
    m_6 = (u16)v;
    m_e = (u16)(v >> 16);
}

// FUNCTION: SpinTires.exe 0x00919f10 ?OrBits@FlagBitsA@exe_ao@@QAEXI@Z size=16
void FlagBitsA::OrBits(u32 v) {
    m_v = (m_v & 0x80000003) | v;
}

// FUNCTION: SpinTires.exe 0x0091a9b0 ?AbsFloat@exe_ao@@YAMM@Z size=15
float AbsFloat(float f) {
    f = fabs(f);
    return f;
}


// FUNCTION: SpinTires.exe 0x00901420 ??0VtA@exe_ao@@QAE@HH@Z size=47
// RELOC: 40 DIR32 ??_7VtA@exe_ao@@6B@
VtA::VtA(s32 a, s32 b) : VtBaseA(a, b) {
}

// FUNCTION: SpinTires.exe 0x00901570 ??0VtB@exe_ao@@QAE@HH@Z size=47
// RELOC: 40 DIR32 ??_7VtB@exe_ao@@6B@
VtB::VtB(s32 a, s32 b) : VtBaseB(a, b) {
}
// FUNCTION: SpinTires.exe 0x009016a0 ??0VtC@exe_ao@@QAE@HH@Z size=47
// RELOC: 40 DIR32 ??_7VtC@exe_ao@@6B@
VtC::VtC(s32 a, s32 b) : VtBaseC(a, b) {
}
// FUNCTION: SpinTires.exe 0x00901820 ??0VtD@exe_ao@@QAE@HH@Z size=47
// RELOC: 40 DIR32 ??_7VtD@exe_ao@@6B@
VtD::VtD(s32 a, s32 b) : VtBaseD(a, b) {
}
// FUNCTION: SpinTires.exe 0x00902620 ??0VtE@exe_ao@@QAE@HH@Z size=34
// RELOC: 21 DIR32 ??_7VtE@exe_ao@@6B@
VtE::VtE(s32 a, s32 b) : VtBaseE() {
    m_c = a;
    m_10 = b;
}

// FUNCTION: SpinTires.exe 0x0091eff0 ??0VecCap29@exe_ao@@QAE@XZ size=23
VecCap29::VecCap29() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// FUNCTION: SpinTires.exe 0x0091f220 ??0VecCap30@exe_ao@@QAE@XZ size=23
VecCap30::VecCap30() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
}

// Residue: target `mov dword ptr [eax+0x8], 0x80000000` vs base `mov [eax+0xc], ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x00904070 ??0Rope7B@exe_ao@@QAE@XZ size=32
Rope7B::Rope7B() {
    m_begin = 0;
    m_end = 0;
    m_capacity = (s32)0x80000000;
    m_count = 0;
    m_extra = 0;
    m_invalidA = -1;
    m_invalidB = -1;
}

// FUNCTION: SpinTires.exe 0x00904190 ??0Ctor3B@exe_ao@@QAE@HHH@Z size=25
Ctor3B::Ctor3B(s32 a, s32 b, s32 c) {
    m_0 = a;
    m_4 = b;
    m_8 = c;
}

// FUNCTION: SpinTires.exe 0x00904260 ?AddInts5@exe_ao@@YAHHH@Z size=11
int AddInts5(int a, int b) {
    return b + a;
}

// Residue: target `mov edx, [esp+0x8]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00904300 ?CopyTriples@exe_ao@@YAXPAUTriple@1@PBU21@H@Z size=47
void CopyTriples(Triple* dst, const Triple* src, int n) {
    if (n > 0) {
        do {
            if (dst) {
                *dst = *src;
            }
            dst++;
            src++;
        } while (--n);
    }
}

// FUNCTION: SpinTires.exe 0x00904bd0 ?InRange@exe_ao@@YA_NHHH@Z size=25
bool InRange(int v, int lo, int hi) {
    return v >= lo && v < hi;
}

// Residue: target `mov edx, [esp+0x8]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x009068c0 ?CopyQuads@exe_ao@@YAXPAUVec4@1@PBU21@H@Z size=49
void CopyQuads(Vec4* dst, const Vec4* src, int n) {
    if (n > 0) {
        do {
            *dst = *src;
            dst++;
            src++;
        } while (--n);
    }
}

// Residue: target `mov edx, [esp+0x8]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00906b10 ?CopyQuadsCheck@exe_ao@@YAXPAUVec4@1@PBU21@H@Z size=53
void CopyQuadsCheck(Vec4* dst, const Vec4* src, int n) {
    if (n > 0) {
        do {
            if (dst) {
                *dst = *src;
            }
            dst++;
            src++;
        } while (--n);
    }
}

// Residue: target `mov edx, [esp+0x8]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00906900 ?CopyPairsC@exe_ao@@YAXPAUPair@1@PBU21@H@Z size=37
void CopyPairsC(Pair* dst, const Pair* src, int n) {
    if (n > 0) {
        do {
            *dst = *src;
            dst++;
            src++;
        } while (--n);
    }
}

// FUNCTION: SpinTires.exe 0x00907040 ?Get@TagGetA@exe_ao@@QBEHXZ size=13
int TagGetA::Get() const {
    if (m_kind == 9) {
        return m_value;
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00907050 ?Get@TagGetB@exe_ao@@QBEHXZ size=12
int TagGetB::Get() const {
    if (m_kind == 6) {
        return m_value;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00907110 ?Tail@TailNode@exe_ao@@QAEPAU12@XZ size=26
TailNode* TailNode::Tail() {
    TailNode* p = this;
    while (p->m_next) {
        p = p->m_next;
    }
    return p;
}

// FUNCTION: SpinTires.exe 0x00908710 ?Get@Elem8B@exe_ao@@QBEHH@Z size=13
s32 Elem8B::Get(int i) const {
    return m_data[i].m_b;
}

// FUNCTION: SpinTires.exe 0x00908a60 ??0InlineVecA@exe_ao@@QAE@H@Z size=24
InlineVecA::InlineVecA(s32 n) {
    m_data = m_inline;
    m_count = n;
    m_capacity = 0x80000010;
}

// FUNCTION: SpinTires.exe 0x00909170 ?Sum@Off3A@exe_ao@@QBEHXZ size=10
int Off3A::Sum() const {
    return m_18 - m_10 + m_14;
}

// FUNCTION: SpinTires.exe 0x009091f0 ?Add@OffAddA@exe_ao@@QAEXH@Z size=16
void OffAddA::Add(s32 v) {
    m_10 = m_14 + m_c + v;
}

// Residue: target `<nop>` vs base `mov edx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x009095a0 ?IsDigit@exe_ao@@YAXPAED@Z size=18
void IsDigit(u8* out, char c) {
    u8 digit = (u8)(c - '0') <= 9;
    *out = digit;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x009096f0 ?ContainsAmp@exe_ao@@YAXPAEPBUCharRange@1@@Z size=42
void ContainsAmp(u8* out, const CharRange* r) {
    char* p = r->m_first;
    while (p < r->m_last) {
        if (*p == '&') {
            *out = 1;
            return;
        }
        p++;
    }
    *out = 0;
}

// Residue: target `cmp dword ptr [ecx+0x6c], 0x0` vs base `cmp dword ptr [ecx+0x6c], 0x1` (referent).
// FUNCTION: SpinTires.exe 0x00909970 ?Get@SpanA@exe_ao@@QBEXPAH@Z size=54
void SpanA::Get(s32* out) const {
    if (m_6c < 1) {
        out[0] = 0;
        out[1] = 0;
        return;
    }
    s32 base = m_4c + m_40;
    out[0] = m_68[0] + base;
    out[1] = m_68[1] + base;
}

// Residue: target `mov ecx, [ecx+0x48]` vs base `mov [eax], edx` (register/schedule).
// FUNCTION: SpinTires.exe 0x009099b0 ?Get@SpanB@exe_ao@@QBEXPAH@Z size=21
void SpanB::Get(s32* out) const {
    out[0] = m_4c + m_44;
    out[1] = m_48;
}

// FUNCTION: SpinTires.exe 0x0090a050 ?Sum@Off3D@exe_ao@@QBEHXZ size=10
int Off3D::Sum() const {
    return m_10 - m_14 - m_8;
}

// Residue: target `mov edx, [ecx+0x14]` vs base `mov eax, [ecx+0x14]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0090a060 ?Get@OutPairD@exe_ao@@QBEXPAHHH@Z size=31
void OutPairD::Get(s32* out, s32 a, s32 b) const {
    s32 base = m_14 + m_8;
    out[0] = base + a;
    out[1] = base + b;
}

// Residue: target `mov ecx, [ecx+0x18]` vs base `mov [eax], edx` (register/schedule).
// FUNCTION: SpinTires.exe 0x0090a080 ?Get@OutPairE@exe_ao@@QBEXPAH@Z size=21
void OutPairE::Get(s32* out) const {
    s32 v = m_1c + m_14;
    out[0] = v;
    out[1] = m_18;
}

// FUNCTION: SpinTires.exe 0x0090a0a0 ?Sum@Off3B@exe_ao@@QBEHXZ size=10
int Off3B::Sum() const {
    return m_18 - m_1c - m_10;
}

// Residue: target `mov edx, [ecx+0x1c]` vs base `mov eax, [ecx+0x1c]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0090a0b0 ?Get@OutPairF@exe_ao@@QBEXPAHHH@Z size=31
void OutPairF::Get(s32* out, s32 a, s32 b) const {
    s32 base = m_1c + m_10;
    out[0] = base + a;
    out[1] = base + b;
}

// FUNCTION: SpinTires.exe 0x0090a9c0 ?Set@Elem12SetA@exe_ao@@QAEXHH@Z size=20
void Elem12SetA::Set(int i, s32 v) {
    m_data[i].m_c = v;
}

// FUNCTION: SpinTires.exe 0x0090aa70 ?Bytes@Mul12A@exe_ao@@QBEHXZ size=12
int Mul12A::Bytes() const {
    return (m_count + 1) * 12;
}

// Residue: target `add eax, 0x14` vs base `mov edi, edi` (register/schedule).
// FUNCTION: SpinTires.exe 0x0090bf60 ?InitWideElems@exe_ao@@YAXPAUWideElemA@1@H@Z size=47
void InitWideElems(WideElemA* p, int n) {
    if (n > 0) {
        do {
            if (p) {
                p->m_c = 0;
                p->m_10 = 0;
                p->m_14 = 0x80000000;
            }
            p++;
        } while (--n);
    }
}

// FUNCTION: SpinTires.exe 0x00912060 ?Data@MaskPtrA@exe_ao@@QAEPAEXZ size=10
u8* MaskPtrA::Data() {
    return (u8*)this + (m_len & 0x7ffffffc);
}

// FUNCTION: SpinTires.exe 0x00912070 ?DataEnd@MaskPtrA@exe_ao@@QAEPAEXZ size=12
u8* MaskPtrA::DataEnd() {
    return (u8*)this + (m_len & 0x7ffffffc) + 8;
}


// FUNCTION: SpinTires.exe 0x0090a1d0 ?ClassifyFloatBits@exe_ao@@YAHI@Z size=74
int ClassifyFloatBits(u32 bits) {
    if ((bits & 0x7f800000) != 0x7f800000) {
        return 5;
    }
    if (bits == 0x7f800000) {
        return 1;
    }
    if (bits == 0xff800000) {
        return 0;
    }
    if (bits == 0xffc00000) {
        return 4;
    }
    return (~(bits >> 31) & 1) | 2;
}

// FUNCTION: SpinTires.exe 0x0090a1c0 ?GetFloatAt@exe_ao@@YAMH@Z size=12
// RELOC: 7 DIR32 g_FloatTable
float GetFloatAt(int i) {
    return g_FloatTable[i];
}

// FUNCTION: SpinTires.exe 0x0091ecd0 ?GetFloatConst@exe_ao@@YAXPAM@Z size=13
// RELOC: 2 DIR32 g_FloatAtBed090
void GetFloatConst(float* out) {
    *out = g_FloatAtBed090;
}

// FUNCTION: SpinTires.exe 0x0091edc0 ?Last@End4C@exe_ao@@QBEPAHXZ size=10
s32* End4C::Last() const {
    return m_base + m_count + 2;
}

// FUNCTION: SpinTires.exe 0x0091fd40 ?FillElems@exe_ao@@YAXPAUFillElem@1@H@Z size=46
void FillElems(FillElem* p, int n) {
    if (n > 0) {
        do {
            if (p) {
                p->m_0 = 0;
                p->m_4 = 0;
                p->m_8 = 0x80000000;
            }
            p++;
        } while (--n);
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0091f6f0 ?CopySamePair@exe_ao@@YAXPAUPair@1@HPBU21@@Z size=41
void CopySamePair(Pair* dst, int n, const Pair* src) {
    if (n > 0) {
        do {
            if (dst) {
                *dst = *src;
            }
            dst++;
        } while (--n);
    }
}


// Residue: target `mov edx, [ecx]` vs base `mov eax, [ecx]` (register/schedule).
// FUNCTION: SpinTires.exe 0x009070c0 ?Equals@Cmp3A@exe_ao@@QBEXPAEPBU12@@Z size=68
void Cmp3A::Equals(u8* out, const Cmp3A* o) const {
    if (m_kind != o->m_kind || m_id != o->m_id) {
        *out = 0;
        return;
    }
    if (m_kind == 6 || m_kind == 9) {
        *out = m_value == o->m_value;
        return;
    }
    *out = 1;
}

// Residue: target `je short 0x60` vs base `je short 0x68` (referent).
// FUNCTION: SpinTires.exe 0x00907310 ?IsIdentifier@exe_ao@@YAXPAEPBD@Z size=104
void IsIdentifier(u8* out, const char* s) {
    if (!s || !*s) {
        *out = 0;
        return;
    }
    char c = *s;
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_') {
        c = *++s;
        while (c) {
            if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                  (c >= '0' && c <= '9') || c == ':' || c == '_')) {
                *out = 0;
                return;
            }
            c = *++s;
        }
        *out = 1;
        return;
    }
    *out = 0;
}

// Residue: target `<nop>` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x009107e0 ?Erase@PairVecA@exe_ao@@QAEXH@Z size=81
void PairVecA::Erase(s32 value) {
    int i = m_count - 1;
    if (i < 0) {
        return;
    }
    while (m_data[i].m_b != value) {
        i--;
        if (i < 0) {
            return;
        }
    }
    m_count--;
    if (m_count != i) {
        m_data[i] = m_data[m_count];
    }
}

// Residue: target `mov eax, [ecx+0x4]` vs base `mov edx, [ecx+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0091f530 ?EraseAt@IntVecA@exe_ao@@QAEXH@Z size=53
void IntVecA::EraseAt(int i) {
    m_count--;
    for (int j = i; j < m_count; j++) {
        m_data[j] = m_data[j + 1];
    }
}

// FUNCTION: SpinTires.exe 0x00918790 ?Set@MatSetA@exe_ao@@QAEXPAXPBUVec4@2@1PBH@Z size=72
void MatSetA::Set(void* p, const Vec4* a, const Vec4* b, const s32* w) {
    m_ptr = p;
    m_rowA = *a;
    m_rowB = *b;
    m_w = *w;
}

// FUNCTION: SpinTires.exe 0x00911fe0 ?ScaleU16@exe_ao@@YAMGMM@Z size=36
// RELOC: 15 DIR32 g_DivisorDouble
float ScaleU16(u16 x, float a, float b) {
    return a + (x / g_DivisorDouble) * b;
}

// FUNCTION: SpinTires.exe 0x009132b0 ??0MatRowA@exe_ao@@QAE@XZ size=85
// RELOC: 18 DIR32 g_RowAtBed140
// RELOC: 27 DIR32 g_RowAtBed140 addend=4
// RELOC: 36 DIR32 g_RowAtBed140 addend=8
// RELOC: 45 DIR32 g_RowAtBed140 addend=12
MatRowA::MatRowA() {
    m_0 = -1;
    m_4 = 2;
    m_5 = 1;
    m_row = g_RowAtBed140;
    m_neg.m_x = -m_row.m_x;
    m_neg.m_y = -m_row.m_y;
    m_neg.m_z = -m_row.m_z;
    m_neg.m_w = -m_row.m_w;
}


// FUNCTION: SpinTires.exe 0x00911fb0 ?Get@ShortPackB@exe_ao@@QBEIXZ size=23
u32 ShortPackB::Get() const {
    union {
        u16 m_s[2];
        u32 m_v;
    } u;
    u.m_s[0] = m_6;
    u.m_s[1] = m_e;
    return u.m_v;
}

// Residue: target `mov eax, [ecx+0x8]` vs base `mov eax, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0091ecf0 ?Compare@CmpLenA@exe_ao@@QBEHPBU12@@Z size=27
int CmpLenA::Compare(const CmpLenA* o) const {
    if (o->m_len > m_len) {
        return -1;
    }
    return m_len > o->m_len;
}


// FUNCTION: SpinTires.exe 0x00901970 ??0VtF@exe_ao@@QAE@HH@Z size=47
// RELOC: 40 DIR32 ??_7VtF@exe_ao@@6B@
VtF::VtF(s32 a, s32 b) : VtBaseF2(a, b) {
}

} // namespace exe_ao
