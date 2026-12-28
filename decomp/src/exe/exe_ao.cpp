#include <math.h>
#include <string.h>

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

#include "exe/exe_ao.h"

// Wave 35 wall ledger:
// - Resolved: VecPush02A..D / VecPushArgA..B (55B x6) and AoReserveStaticA
//   (53B), AoInit12 (69B), CopySamePair (41B) now MATCH. The push family uses
//   the verified non-CSE slot view (`s32* slot = ...; s32* const* slotView =
//   &slot; **slotView = *v;`), CopySamePair declares `d`/`s` locals inside
//   `if (n > 0)` to schedule dst into EAX after `jle`, and the two size=
//   annotations were 2 B short of the retail `ret` (verified with
//   tools/decomp_inspect.py; matching target-derived RELOCs).
// - Wave 36: AoReserveDirectA/B cracked (42B MATCH each): the real size is 42B
//   (37B truncation cut off `xor eax,eax; ret`), and the original returns the
//   grow result or 0 (`if (cap < n) return FUN(...); return 0;`).
// - Remaining near-matches are LTCG register-coloring residue:
//   OutFlagA..E / ContainsAmp / IsAlpha / IsSpace / Get@Word1C (96.0-99.4%):
//   target loads the out pointer into EAX on every exit, base uses ECX/EDX on
//   the loop-exit path (`mov ecx,[esp+0x4]` vs `mov eax,[esp+0x4]` at +0x1a in
//   ContainsAmp); IsDigit (70.7%): target loads `[esp+4]` into EAX after
//   `cmp al,9`, base hoists it into EDX before `sub al,0x30`.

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

// FUNCTION: SpinTires.exe 0x0091f6f0 ?CopySamePair@exe_ao@@YAXPAUPair@1@HPBU21@@Z size=41
void CopySamePair(Pair* dst, int n, const Pair* src) {
    if (n > 0) {
        Pair* d = dst;
        const Pair* s = src;
        do {
            if (d) {
                *d = *s;
            }
            d++;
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

// ---------------------------------------------------------------------------
// Coverage batch (trial shapes).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x009008e0 ?Get@FG01@exe_ao@@QBEHXZ size=4
int FG01::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00900900 ?Get@DG01@exe_ao@@QBEHXZ size=3
int DG01::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x009068b0 ?Self@SG01@exe_ao@@QAEPAU12@XZ size=3
SG01* SG01::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0090a6a0 ?AG01@exe_ao@@YAHHH@Z size=5
int AG01(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x009016d0 ?CR01@exe_ao@@YGHH@Z size=8
int __stdcall CR01(int a) {
    return 1;
}

// FUNCTION: SpinTires.exe 0x00902710 ?Reset@CS01@exe_ao@@QAEXXZ size=7
void CS01::Reset() {
    m_v = 0xC164FC;
}

// FUNCTION: SpinTires.exe 0x00906860 ?Get@WG01@exe_ao@@QBEGXZ size=5
u16 WG01::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00902670 ?ZR01@exe_ao@@YAHXZ size=3
int ZR01() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00909160 ?Get@AS01@exe_ao@@QBEHXZ size=6
int AS01::Get() const {
    return m_4 + m_0;
}

// FUNCTION: SpinTires.exe 0x009095c0 ?At@LG01@exe_ao@@QAEPAHXZ size=4
s32* LG01::At() {
    return &m_v;
}

// FUNCTION: SpinTires.exe 0x0090a6e0 ?Self@SR01@exe_ao@@QAEPAU12@H@Z size=5
SR01* SR01::Self(int a) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00912020 ?Get@MG01@exe_ao@@QBEIXZ size=6
u32 MG01::Get() const {
    return m_v & 3;
}

// FUNCTION: SpinTires.exe 0x00902690 ?ER01@exe_ao@@YAXXZ size=1
void ER01() {
}

// FUNCTION: SpinTires.exe 0x009016f0 ?At@IA01@exe_ao@@QBEHH@Z size=13
s32 IA01::At(int i) const {
    return m_data[i];
}

// FUNCTION: SpinTires.exe 0x00901460 ?Store@BS01@exe_ao@@QAEXPAEE@Z size=17
void BS01::Store(u8* p, u8 v) {
    p[m_off] = v;
}

// FUNCTION: SpinTires.exe 0x009008f0 ?Get@FA01@exe_ao@@QBEHXZ size=4
int FA01::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00900930 ?Get@FA02@exe_ao@@QBEHXZ size=4
int FA02::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00900970 ?Get@FA03@exe_ao@@QBEHXZ size=4
int FA03::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x009026e0 ?Get@FA04@exe_ao@@QBEHXZ size=4
int FA04::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x009026f0 ?Get@FA05@exe_ao@@QBEHXZ size=4
int FA05::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00902700 ?Get@FA06@exe_ao@@QBEHXZ size=4
int FA06::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00902bb0 ?Get@FA07@exe_ao@@QBEHXZ size=4
int FA07::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00904210 ?Get@FA08@exe_ao@@QBEHXZ size=4
int FA08::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00906840 ?Get@FA09@exe_ao@@QBEHXZ size=4
int FA09::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x009085e0 ?Get@FA10@exe_ao@@QBEHXZ size=4
int FA10::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00909150 ?Get@FA11@exe_ao@@QBEHXZ size=4
int FA11::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00909560 ?Get@FA12@exe_ao@@QBEHXZ size=4
int FA12::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x0090a020 ?Get@FA13@exe_ao@@QBEHXZ size=4
int FA13::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x0090a970 ?Get@FA14@exe_ao@@QBEHXZ size=4
int FA14::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00910ef0 ?Get@FA15@exe_ao@@QBEHXZ size=4
int FA15::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00910f40 ?Get@FA16@exe_ao@@QBEHXZ size=4
int FA16::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00910f90 ?Get@FA17@exe_ao@@QBEHXZ size=4
int FA17::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00911200 ?Get@FA18@exe_ao@@QBEHXZ size=4
int FA18::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00911880 ?Get@FA19@exe_ao@@QBEHXZ size=4
int FA19::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00912080 ?Get@FA20@exe_ao@@QBEHXZ size=4
int FA20::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x009121b0 ?Get@FA21@exe_ao@@QBEHXZ size=4
int FA21::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00913160 ?Get@FA22@exe_ao@@QBEHXZ size=4
int FA22::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x009131b0 ?Get@FA23@exe_ao@@QBEHXZ size=4
int FA23::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x0091ede0 ?Get@FA24@exe_ao@@QBEHXZ size=4
int FA24::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x0091edf0 ?Get@FA25@exe_ao@@QBEHXZ size=4
int FA25::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x0091ee00 ?Get@FA26@exe_ao@@QBEHXZ size=4
int FA26::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x0091ef80 ?Get@FA27@exe_ao@@QBEHXZ size=4
int FA27::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x0091efe0 ?Get@FA28@exe_ao@@QBEHXZ size=4
int FA28::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x0091f040 ?Get@FA29@exe_ao@@QBEHXZ size=4
int FA29::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x0091f050 ?Get@FA30@exe_ao@@QBEHXZ size=4
int FA30::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x0091f0a0 ?Get@FA31@exe_ao@@QBEHXZ size=4
int FA31::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x0091f0c0 ?Get@FA32@exe_ao@@QBEHXZ size=4
int FA32::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00906890 ?Get@DB01@exe_ao@@QBEHXZ size=3
int DB01::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x009068a0 ?Get@DB02@exe_ao@@QBEHXZ size=3
int DB02::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00906a60 ?Get@DB03@exe_ao@@QBEHXZ size=3
int DB03::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x0090a710 ?Get@DB04@exe_ao@@QBEHXZ size=3
int DB04::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00910600 ?Get@DB05@exe_ao@@QBEHXZ size=3
int DB05::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00910fa0 ?Get@DB06@exe_ao@@QBEHXZ size=3
int DB06::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00912180 ?Get@DB07@exe_ao@@QBEHXZ size=3
int DB07::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00912190 ?Get@DB08@exe_ao@@QBEHXZ size=3
int DB08::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x009121a0 ?Get@DB09@exe_ao@@QBEHXZ size=3
int DB09::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00918750 ?Get@DB10@exe_ao@@QBEHXZ size=3
int DB10::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x0091edb0 ?Get@DB11@exe_ao@@QBEHXZ size=3
int DB11::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x0091ee30 ?Get@DB12@exe_ao@@QBEHXZ size=3
int DB12::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00906a70 ?Self@SC01@exe_ao@@QAEPAU12@XZ size=3
SC01* SC01::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0090eff0 ?Self@SC02@exe_ao@@QAEPAU12@XZ size=3
SC02* SC02::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0091ed80 ?Self@SC03@exe_ao@@QAEPAU12@XZ size=3
SC03* SC03::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0091f070 ?Self@SC04@exe_ao@@QAEPAU12@XZ size=3
SC04* SC04::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0091f080 ?Self@SC05@exe_ao@@QAEPAU12@XZ size=3
SC05* SC05::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0091f260 ?Self@SC06@exe_ao@@QAEPAU12@XZ size=3
SC06* SC06::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0091f290 ?Self@SC07@exe_ao@@QAEPAU12@XZ size=3
SC07* SC07::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0091f650 ?Self@SC08@exe_ao@@QAEPAU12@XZ size=3
SC08* SC08::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0091f660 ?Self@SC09@exe_ao@@QAEPAU12@XZ size=3
SC09* SC09::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0091fbd0 ?Self@SC10@exe_ao@@QAEPAU12@XZ size=3
SC10* SC10::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0091fbe0 ?Self@SC11@exe_ao@@QAEPAU12@XZ size=3
SC11* SC11::Self() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00908b50 ?RD01@exe_ao@@YGXHH@Z size=3
void __stdcall RD01(int a0, int a1) {
}

// FUNCTION: SpinTires.exe 0x00908b60 ?RD02@exe_ao@@YGXH@Z size=3
void __stdcall RD02(int a0) {
}

// FUNCTION: SpinTires.exe 0x00908b70 ?RD03@exe_ao@@YGXHH@Z size=3
void __stdcall RD03(int a0, int a1) {
}

// FUNCTION: SpinTires.exe 0x00908b80 ?RD04@exe_ao@@YGXHH@Z size=3
void __stdcall RD04(int a0, int a1) {
}

// FUNCTION: SpinTires.exe 0x00908b90 ?RD05@exe_ao@@YGXHHH@Z size=3
void __stdcall RD05(int a0, int a1, int a2) {
}

// FUNCTION: SpinTires.exe 0x00908ba0 ?RD06@exe_ao@@YGXHH@Z size=3
void __stdcall RD06(int a0, int a1) {
}

// FUNCTION: SpinTires.exe 0x00908bb0 ?RD07@exe_ao@@YGXHH@Z size=3
void __stdcall RD07(int a0, int a1) {
}

// FUNCTION: SpinTires.exe 0x00908bc0 ?RD08@exe_ao@@YGXHH@Z size=3
void __stdcall RD08(int a0, int a1) {
}

// FUNCTION: SpinTires.exe 0x00908bd0 ?RD09@exe_ao@@YGXHH@Z size=3
void __stdcall RD09(int a0, int a1) {
}

// FUNCTION: SpinTires.exe 0x00908be0 ?RD10@exe_ao@@YGXHHH@Z size=3
void __stdcall RD10(int a0, int a1, int a2) {
}

// FUNCTION: SpinTires.exe 0x00908c00 ?RD11@exe_ao@@YGXHHHH@Z size=3
void __stdcall RD11(int a0, int a1, int a2, int a3) {
}

// FUNCTION: SpinTires.exe 0x009103b0 ?RD12@exe_ao@@YGXHH@Z size=3
void __stdcall RD12(int a0, int a1) {
}

// FUNCTION: SpinTires.exe 0x0090a6b0 ?AE01@exe_ao@@YAHHH@Z size=5
int AE01(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0090a750 ?AE02@exe_ao@@YAHHH@Z size=5
int AE02(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0090a760 ?AE03@exe_ao@@YAHHH@Z size=5
int AE03(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x009120b0 ?AE04@exe_ao@@YAHH@Z size=5
int AE04(int a) {
    return a;
}

// FUNCTION: SpinTires.exe 0x00913070 ?AE05@exe_ao@@YAHHH@Z size=5
int AE05(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0091ece0 ?AE06@exe_ao@@YAHHH@Z size=5
int AE06(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0091ed10 ?AE07@exe_ao@@YAHHH@Z size=5
int AE07(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0091f200 ?AE08@exe_ao@@YAHHH@Z size=5
int AE08(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0091f210 ?AE09@exe_ao@@YAHHH@Z size=5
int AE09(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x00901850 ?CF01@exe_ao@@YGHH@Z size=8
int __stdcall CF01(int a) {
    return 1;
}

// FUNCTION: SpinTires.exe 0x009019a0 ?CF02@exe_ao@@YGHH@Z size=8
int __stdcall CF02(int a) {
    return 1;
}

// FUNCTION: SpinTires.exe 0x00902610 ?CF03@exe_ao@@YGHH@Z size=8
int __stdcall CF03(int a) {
    return 1;
}

// FUNCTION: SpinTires.exe 0x00904bf0 ?Reset@CG01@exe_ao@@QAEXXZ size=7
void CG01::Reset() {
    m_v = 0xBECE58;
}

// FUNCTION: SpinTires.exe 0x009130c0 ?Reset@CG02@exe_ao@@QAEXXZ size=7
void CG02::Reset() {
    m_v = 0x7FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00912030 ?Get@WH01@exe_ao@@QBEGXZ size=5
u16 WH01::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00912040 ?Get@WH02@exe_ao@@QBEGXZ size=5
u16 WH02::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x009103a0 ?ZI01@exe_ao@@YAHXZ size=3
int ZI01() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x0091f060 ?Get@AJ01@exe_ao@@QBEHXZ size=6
int AJ01::Get() const {
    return m_4 + m_0;
}

// FUNCTION: SpinTires.exe 0x00909570 ?Get@AJ02@exe_ao@@QBEHXZ size=7
int AJ02::Get() const {
    return m_c - m_8;
}

// FUNCTION: SpinTires.exe 0x00909580 ?Get@AJ03@exe_ao@@QBEHXZ size=7
int AJ03::Get() const {
    return m_14 - m_10;
}

// FUNCTION: SpinTires.exe 0x0090a040 ?Get@AJ04@exe_ao@@QBEHXZ size=7
int AJ04::Get() const {
    return m_14 + m_c;
}

// FUNCTION: SpinTires.exe 0x00911fd0 ?At@LK01@exe_ao@@QAEPAHXZ size=4
s32* LK01::At() {
    return &m_v;
}

// FUNCTION: SpinTires.exe 0x0090bd20 ?Self@SL01@exe_ao@@QAEPAU12@H@Z size=5
SL01* SL01::Self(int a) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00913110 ?Get@MB01@exe_ao@@QBEHXZ size=4
int MB01::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x00900920 ?Get@MP01@exe_ao@@QBEHXZ size=7
int MP01::Get() const {
    return m_p->m_v;
}

// FUNCTION: SpinTires.exe 0x009026a0 ?EN01@exe_ao@@YAXXZ size=1
void EN01() {
}

// FUNCTION: SpinTires.exe 0x009041f0 ?EN02@exe_ao@@YAXXZ size=1
void EN02() {
}

// FUNCTION: SpinTires.exe 0x00904270 ?EN03@exe_ao@@YAXXZ size=1
void EN03() {
}

// FUNCTION: SpinTires.exe 0x00906820 ?EN04@exe_ao@@YAXXZ size=1
void EN04() {
}

// FUNCTION: SpinTires.exe 0x00906970 ?EN05@exe_ao@@YAXXZ size=1
void EN05() {
}

// FUNCTION: SpinTires.exe 0x009085b0 ?EN06@exe_ao@@YAXXZ size=1
void EN06() {
}

// FUNCTION: SpinTires.exe 0x00908620 ?EN07@exe_ao@@YAXXZ size=1
void EN07() {
}

// FUNCTION: SpinTires.exe 0x0090a030 ?EN08@exe_ao@@YAXXZ size=1
void EN08() {
}

// FUNCTION: SpinTires.exe 0x0090a5c0 ?EN09@exe_ao@@YAXXZ size=1
void EN09() {
}

// FUNCTION: SpinTires.exe 0x0090a5d0 ?EN10@exe_ao@@YAXXZ size=1
void EN10() {
}

// FUNCTION: SpinTires.exe 0x0090a6c0 ?EN11@exe_ao@@YAXXZ size=1
void EN11() {
}

// FUNCTION: SpinTires.exe 0x0090a6d0 ?EN12@exe_ao@@YAXXZ size=1
void EN12() {
}

// FUNCTION: SpinTires.exe 0x0090a770 ?EN13@exe_ao@@YAXXZ size=1
void EN13() {
}

// FUNCTION: SpinTires.exe 0x0090a780 ?EN14@exe_ao@@YAXXZ size=1
void EN14() {
}

// FUNCTION: SpinTires.exe 0x0090a950 ?EN15@exe_ao@@YAXXZ size=1
void EN15() {
}

// FUNCTION: SpinTires.exe 0x0090ec50 ?EN16@exe_ao@@YAXXZ size=1
void EN16() {
}

// FUNCTION: SpinTires.exe 0x0090f7a0 ?EN17@exe_ao@@YAXXZ size=1
void EN17() {
}

// FUNCTION: SpinTires.exe 0x00910ed0 ?EN18@exe_ao@@YAXXZ size=1
void EN18() {
}

// FUNCTION: SpinTires.exe 0x00910f20 ?EN19@exe_ao@@YAXXZ size=1
void EN19() {
}

// FUNCTION: SpinTires.exe 0x00910f70 ?EN20@exe_ao@@YAXXZ size=1
void EN20() {
}

// FUNCTION: SpinTires.exe 0x00910fc0 ?EN21@exe_ao@@YAXXZ size=1
void EN21() {
}

// FUNCTION: SpinTires.exe 0x00910fd0 ?EN22@exe_ao@@YAXXZ size=1
void EN22() {
}

// FUNCTION: SpinTires.exe 0x00911fa0 ?EN23@exe_ao@@YAXXZ size=1
void EN23() {
}

// FUNCTION: SpinTires.exe 0x00912170 ?EN24@exe_ao@@YAXXZ size=1
void EN24() {
}

// FUNCTION: SpinTires.exe 0x00913140 ?EN25@exe_ao@@YAXXZ size=1
void EN25() {
}

// FUNCTION: SpinTires.exe 0x00913190 ?EN26@exe_ao@@YAXXZ size=1
void EN26() {
}

// FUNCTION: SpinTires.exe 0x009131c0 ?EN27@exe_ao@@YAXXZ size=1
void EN27() {
}

// FUNCTION: SpinTires.exe 0x00913680 ?EN28@exe_ao@@YAXXZ size=1
void EN28() {
}

// FUNCTION: SpinTires.exe 0x009137f0 ?EN29@exe_ao@@YAXXZ size=1
void EN29() {
}

// FUNCTION: SpinTires.exe 0x00919f90 ?EN30@exe_ao@@YAXXZ size=1
void EN30() {
}

// FUNCTION: SpinTires.exe 0x0091efb0 ?EN31@exe_ao@@YAXXZ size=1
void EN31() {
}

// FUNCTION: SpinTires.exe 0x0091f010 ?EN32@exe_ao@@YAXXZ size=1
void EN32() {
}

// FUNCTION: SpinTires.exe 0x0091f0e0 ?EN33@exe_ao@@YAXXZ size=1
void EN33() {
}

// FUNCTION: SpinTires.exe 0x0091f100 ?EN34@exe_ao@@YAXXZ size=1
void EN34() {
}

// FUNCTION: SpinTires.exe 0x0091f950 ?EN35@exe_ao@@YAXXZ size=1
void EN35() {
}

// FUNCTION: SpinTires.exe 0x00901870 ?At@IB01@exe_ao@@QBEHH@Z size=13
s32 IB01::At(int i) const {
    return m_data[i];
}

// FUNCTION: SpinTires.exe 0x00901480 ?Store@BT01@exe_ao@@QAEXPAEEH@Z size=17
void BT01::Store(u8* p, u8 v, int unused) {
    p[m_off] = v;
}

// --- second coverage batch ---
// FUNCTION: SpinTires.exe 0x00902660 ?Get@SH01@exe_ao@@QAEXPAUOutM@2@@Z size=16
void SH01::Get(OutM* out) {
    out->m_p = this;
    out->m_v = 0;
}

// FUNCTION: SpinTires.exe 0x00902680 ?IN01@exe_ao@@YGHH@Z size=8
int __stdcall IN01(int a) {
    return a + 1;
}

// FUNCTION: SpinTires.exe 0x00902850 ?Less@FL01@exe_ao@@QBEHH@Z size=20
int FL01::Less(int v) const {
    return v < m_p->m_v;
}

// FUNCTION: SpinTires.exe 0x009130b0 ?Dbl01@exe_ao@@YAHH@Z size=7
int Dbl01(int a) {
    return a + a;
}

// FUNCTION: SpinTires.exe 0x00906870 ?At@WO01@exe_ao@@QAEPAEXZ size=7
u8* WO01::At() {
    return (u8*)this + m_off;
}

// FUNCTION: SpinTires.exe 0x00900910 ?Get@PC01@exe_ao@@QBEHXZ size=6
int PC01::Get() const {
    return m_p->m_v;
}

// --- third coverage batch ---
// FUNCTION: SpinTires.exe 0x0090ec60 ?Run@WrapEC01@exe_ao@@QAEHPAH@Z size=33
s32 WrapEC01::Run(s32* io) {
    s32 v = *io;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v;
    return r;
}

// FUNCTION: SpinTires.exe 0x0090ec90 ?Run@WrapEC02@exe_ao@@QAEHPAH@Z size=44
s32 WrapEC02::Run(s32* io) {
    s32 v = *io * 2;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v / 2;
    return r;
}

// FUNCTION: SpinTires.exe 0x0090ecc0 ?Run@WrapEC03@exe_ao@@QAEHPAH@Z size=52
s32 WrapEC03::Run(s32* io) {
    s32 v = *io * 8;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v / 8;
    return r;
}

// FUNCTION: SpinTires.exe 0x0090ed00 ?Run@WrapEC04@exe_ao@@QAEHPAH@Z size=52
s32 WrapEC04::Run(s32* io) {
    s32 v = *io * 8;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v / 8;
    return r;
}

// FUNCTION: SpinTires.exe 0x0090ed40 ?Run@WrapEC05@exe_ao@@QAEHPAH@Z size=44
s32 WrapEC05::Run(s32* io) {
    s32 v = *io * 2;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v / 2;
    return r;
}

// FUNCTION: SpinTires.exe 0x0090ed70 ?Run@WrapEC06@exe_ao@@QAEHPAH@Z size=49
s32 WrapEC06::Run(s32* io) {
    s32 v = *io * 16;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v / 16;
    return r;
}

// FUNCTION: SpinTires.exe 0x0090edb0 ?Run@WrapEC07@exe_ao@@QAEHPAH@Z size=60
s32 WrapEC07::Run(s32* io) {
    s32 v = *io * 48;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v / 48;
    return r;
}

// FUNCTION: SpinTires.exe 0x0090edf0 ?Run@WrapEC08@exe_ao@@QAEHPAH@Z size=60
s32 WrapEC08::Run(s32* io) {
    s32 v = *io * 48;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v / 48;
    return r;
}

// FUNCTION: SpinTires.exe 0x0090ee30 ?Run@WrapEC09@exe_ao@@QAEHPAH@Z size=60
s32 WrapEC09::Run(s32* io) {
    s32 v = *io * 48;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v / 48;
    return r;
}

// FUNCTION: SpinTires.exe 0x0090ee70 ?Run@WrapEC10@exe_ao@@QAEHPAH@Z size=49
s32 WrapEC10::Run(s32* io) {
    s32 v = *io * 64;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v / 64;
    return r;
}

// FUNCTION: SpinTires.exe 0x0090eeb0 ?Run@WrapEC11@exe_ao@@QAEHPAH@Z size=49
s32 WrapEC11::Run(s32* io) {
    s32 v = *io * 64;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v / 64;
    return r;
}

// FUNCTION: SpinTires.exe 0x0090eef0 ?Run@WrapEC12@exe_ao@@QAEHPAH@Z size=50
s32 WrapEC12::Run(s32* io) {
    s32 v = *io * 4;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v / 4;
    return r;
}

// FUNCTION: SpinTires.exe 0x0090ef30 ?Run@WrapEC13@exe_ao@@QAEHPAH@Z size=52
s32 WrapEC13::Run(s32* io) {
    s32 v = *io * 8;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v / 8;
    return r;
}

// FUNCTION: SpinTires.exe 0x0090ef70 ?Run@WrapEC14@exe_ao@@QAEHPAH@Z size=50
s32 WrapEC14::Run(s32* io) {
    s32 v = *io * 4;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v / 4;
    return r;
}

// FUNCTION: SpinTires.exe 0x0090efb0 ?Run@WrapEC15@exe_ao@@QAEHPAH@Z size=50
s32 WrapEC15::Run(s32* io) {
    s32 v = *io * 4;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v / 4;
    return r;
}

// --- fourth coverage batch ---
// FUNCTION: SpinTires.exe 0x00902760 ?Find@Find8C@exe_ao@@QBEHH@Z size=36
int Find8C::Find(int key) const {
    for (int i = 0; i < m_count; i++) {
        if (m_data[i].m_a == key) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00902790 ?Find@Find8D@exe_ao@@QBEHPBH@Z size=38
int Find8D::Find(const s32* key) const {
    for (int i = 0; i < m_count; i++) {
        if (m_data[i].m_a == *key) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00911270 ?Erase@Erase8A@exe_ao@@QAEXH@Z size=49
void Erase8A::Erase(s32 index) {
    m_count--;
    if (m_count != index) {
        const s32* src = (const s32*)&m_data[m_count];
        s32* dst = (s32*)&m_data[index];
        int i = 0;
        int n = 2;
        do {
            dst[i] = src[i];
            i++;
        } while (--n);
    }
}

// FUNCTION: SpinTires.exe 0x009112b0 ?Erase@Erase8B@exe_ao@@QAEXH@Z size=49
void Erase8B::Erase(s32 index) {
    m_count--;
    if (m_count != index) {
        const s32* src = (const s32*)&m_data[m_count];
        s32* dst = (s32*)&m_data[index];
        int i = 0;
        int n = 2;
        do {
            dst[i] = src[i];
            i++;
        } while (--n);
    }
}

// --- fifth coverage batch ---
// Virtual dispatch through the object stored at +0x0, passing the word at
// +0x4 and an element size.  One shape, several instantiations.

// FUNCTION: SpinTires.exe 0x0090f000 ?Release@VCall01@exe_ao@@QAEXXZ size=18
void VCall01::Release() {
    m_sub->V14(m_val, 4);
}

// FUNCTION: SpinTires.exe 0x0090f020 ?Release@VCall02@exe_ao@@QAEXXZ size=18
void VCall02::Release() {
    m_sub->V14(m_val, 4);
}

// FUNCTION: SpinTires.exe 0x0090f040 ?Release@VCall03@exe_ao@@QAEXXZ size=18
void VCall03::Release() {
    m_sub->V14(m_val, 12);
}

// FUNCTION: SpinTires.exe 0x0090f060 ?Release@VCall04@exe_ao@@QAEXXZ size=18
void VCall04::Release() {
    m_sub->V14(m_val, 12);
}

// FUNCTION: SpinTires.exe 0x0090f080 ?Release@VCall05@exe_ao@@QAEXXZ size=18
void VCall05::Release() {
    m_sub->V14(m_val, 12);
}

// FUNCTION: SpinTires.exe 0x0090f0a0 ?Release@VCall06@exe_ao@@QAEXXZ size=18
void VCall06::Release() {
    m_sub->V14(m_val, 16);
}

// FUNCTION: SpinTires.exe 0x0090f0c0 ?Release@VCall07@exe_ao@@QAEXXZ size=18
void VCall07::Release() {
    m_sub->V14(m_val, 16);
}

// FUNCTION: SpinTires.exe 0x0090f0e0 ?ReleaseShort@VCall08@exe_ao@@QAEXXZ size=16
void VCall08::ReleaseShort() {
    m_sub->V11(m_val);
}

// ---------------------------------------------------------------------------
// Bare tail-call thunks: `jmp <target>`.
// ---------------------------------------------------------------------------

extern "C" void FUN_005bfbf0(void);
extern "C" void FUN_005bf130(void);
extern "C" void FUN_005b8100(void);
extern "C" void FUN_005b8460(void);
extern "C" void FUN_008bde00(void);
extern "C" void FUN_008bde60(void);
extern "C" void FUN_008bed00(void);
extern "C" void FUN_005b7d30(void);
extern "C" void FUN_005b7df0(void);
extern "C" void FUN_005b7cc0(void);
extern "C" void FUN_005b7ce0(void);
extern "C" void FUN_005b7e70(void);
extern "C" void FUN_005b7ca0(void);
extern "C" void FUN_005b7d00(void);
extern "C" void FUN_005b7fc0(void);
extern "C" void FUN_0064dc40(void);
extern "C" void FUN_005bf2b0(void);
extern "C" void FUN_00924930(void);

// FUNCTION: SpinTires.exe 0x00902720 _thunk_FUN_005bfbf0 size=5
// RELOC: 0x1 REL32 _FUN_005bfbf0
extern "C" void thunk_FUN_005bfbf0(void) {
    FUN_005bfbf0();
}

// FUNCTION: SpinTires.exe 0x009041b0 _thunk_FUN_005bf130 size=5
// RELOC: 0x1 REL32 _FUN_005bf130
extern "C" void thunk_FUN_005bf130(void) {
    FUN_005bf130();
}

// FUNCTION: SpinTires.exe 0x009041c0 _thunk_FUN_005bf130_2 size=5
// RELOC: 0x1 REL32 _FUN_005bf130
extern "C" void thunk_FUN_005bf130_2(void) {
    FUN_005bf130();
}

// FUNCTION: SpinTires.exe 0x00908470 _thunk_FUN_005b8100 size=5
// RELOC: 0x1 REL32 _FUN_005b8100
extern "C" void thunk_FUN_005b8100(void) {
    FUN_005b8100();
}

// FUNCTION: SpinTires.exe 0x009084a0 _thunk_FUN_005b8460 size=5
// RELOC: 0x1 REL32 _FUN_005b8460
extern "C" void thunk_FUN_005b8460(void) {
    FUN_005b8460();
}

// FUNCTION: SpinTires.exe 0x009084c0 _thunk_FUN_008bde00 size=5
// RELOC: 0x1 REL32 _FUN_008bde00
extern "C" void thunk_FUN_008bde00(void) {
    FUN_008bde00();
}

// FUNCTION: SpinTires.exe 0x009084d0 _thunk_FUN_008bde60 size=5
// RELOC: 0x1 REL32 _FUN_008bde60
extern "C" void thunk_FUN_008bde60(void) {
    FUN_008bde60();
}

// FUNCTION: SpinTires.exe 0x009084e0 _thunk_FUN_008bed00 size=5
// RELOC: 0x1 REL32 _FUN_008bed00
extern "C" void thunk_FUN_008bed00(void) {
    FUN_008bed00();
}

// FUNCTION: SpinTires.exe 0x009084f0 _thunk_FUN_005b7d30 size=5
// RELOC: 0x1 REL32 _FUN_005b7d30
extern "C" void thunk_FUN_005b7d30(void) {
    FUN_005b7d30();
}

// FUNCTION: SpinTires.exe 0x00908500 _thunk_FUN_005b7df0 size=5
// RELOC: 0x1 REL32 _FUN_005b7df0
extern "C" void thunk_FUN_005b7df0(void) {
    FUN_005b7df0();
}

// FUNCTION: SpinTires.exe 0x00908510 _thunk_FUN_005b7cc0 size=5
// RELOC: 0x1 REL32 _FUN_005b7cc0
extern "C" void thunk_FUN_005b7cc0(void) {
    FUN_005b7cc0();
}

// FUNCTION: SpinTires.exe 0x00908520 _thunk_FUN_005b7ce0 size=5
// RELOC: 0x1 REL32 _FUN_005b7ce0
extern "C" void thunk_FUN_005b7ce0(void) {
    FUN_005b7ce0();
}

// FUNCTION: SpinTires.exe 0x00908550 _thunk_FUN_005b7e70 size=5
// RELOC: 0x1 REL32 _FUN_005b7e70
extern "C" void thunk_FUN_005b7e70(void) {
    FUN_005b7e70();
}

// FUNCTION: SpinTires.exe 0x00908560 _thunk_FUN_005b7ca0 size=5
// RELOC: 0x1 REL32 _FUN_005b7ca0
extern "C" void thunk_FUN_005b7ca0(void) {
    FUN_005b7ca0();
}

// FUNCTION: SpinTires.exe 0x00908570 _thunk_FUN_005b7d00 size=5
// RELOC: 0x1 REL32 _FUN_005b7d00
extern "C" void thunk_FUN_005b7d00(void) {
    FUN_005b7d00();
}

// FUNCTION: SpinTires.exe 0x00908580 _thunk_FUN_005b7fc0 size=5
// RELOC: 0x1 REL32 _FUN_005b7fc0
extern "C" void thunk_FUN_005b7fc0(void) {
    FUN_005b7fc0();
}

// FUNCTION: SpinTires.exe 0x00908960 _thunk_FUN_0064dc40 size=5
// RELOC: 0x1 REL32 _FUN_0064dc40
extern "C" void thunk_FUN_0064dc40(void) {
    FUN_0064dc40();
}

// FUNCTION: SpinTires.exe 0x00910e80 _thunk_FUN_005bf130_3 size=5
// RELOC: 0x1 REL32 _FUN_005bf130
extern "C" void thunk_FUN_005bf130_3(void) {
    FUN_005bf130();
}

// FUNCTION: SpinTires.exe 0x00910e90 _thunk_FUN_005bf2b0 size=5
// RELOC: 0x1 REL32 _FUN_005bf2b0
extern "C" void thunk_FUN_005bf2b0(void) {
    FUN_005bf2b0();
}

// FUNCTION: SpinTires.exe 0x00910ea0 _thunk_FUN_005b7fc0_2 size=5
// RELOC: 0x1 REL32 _FUN_005b7fc0
extern "C" void thunk_FUN_005b7fc0_2(void) {
    FUN_005b7fc0();
}

// FUNCTION: SpinTires.exe 0x0091a940 _thunk_FUN_00924930 size=5
// RELOC: 0x1 REL32 _FUN_00924930
extern "C" void thunk_FUN_00924930(void) {
    FUN_00924930();
}

// FUNCTION: SpinTires.exe 0x0091ee10 _thunk_FUN_005bf130_4 size=5
// RELOC: 0x1 REL32 _FUN_005bf130
extern "C" void thunk_FUN_005bf130_4(void) {
    FUN_005bf130();
}

// --- sixth coverage batch ---
// FUNCTION: SpinTires.exe 0x00900700 ?Tidy@FreeVecA@exe_ao@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x2a DIR32 _g_Alloc
void FreeVecA::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00900740 ?Tidy@FreeVecB@exe_ao@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x28 DIR32 _g_Alloc
void FreeVecB::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00906ea0 ?Tidy@FreeVecC@exe_ao@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_Alloc2
// RELOC: 0x27 DIR32 _g_Alloc2
void FreeVecC::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc2)->W4(m_data, (cap & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00904b10 ?Tidy@FreeVecD@exe_ao@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_Alloc
// RELOC: 0x2b DIR32 _g_Alloc
void FreeVecD::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 12);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00900480 ?Tidy@FreeVecE@exe_ao@@QAEXPAUAllocView@2@@Z size=60
void FreeVecE::Tidy(AllocView* a) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        a->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}


// FUNCTION: SpinTires.exe 0x00902190 ?Tidy@G8_1@exe_ao@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x2a DIR32 _g_Alloc
void G8_1::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00902250 ?Tidy@G8_2@exe_ao@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x2a DIR32 _g_Alloc
void G8_2::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00903400 ?Tidy@G8_3@exe_ao@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x2a DIR32 _g_Alloc
void G8_3::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x009116c0 ?Tidy@G8_4@exe_ao@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x2a DIR32 _g_Alloc
void G8_4::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00911700 ?Tidy@G8_5@exe_ao@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x2a DIR32 _g_Alloc
void G8_5::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00911780 ?Tidy@G8_6@exe_ao@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x2a DIR32 _g_Alloc
void G8_6::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x009117c0 ?Tidy@G8_7@exe_ao@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x2a DIR32 _g_Alloc
void G8_7::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00913950 ?Tidy@G8_8@exe_ao@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x2a DIR32 _g_Alloc
void G8_8::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00913990 ?Tidy@G8_9@exe_ao@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x2a DIR32 _g_Alloc
void G8_9::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0091fb50 ?Tidy@G8_10@exe_ao@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x2a DIR32 _g_Alloc
void G8_10::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00900780 ?Tidy@G4_1@exe_ao@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x28 DIR32 _g_Alloc
void G4_1::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x009021d0 ?Tidy@G4_2@exe_ao@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x28 DIR32 _g_Alloc
void G4_2::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00902210 ?Tidy@G4_3@exe_ao@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x28 DIR32 _g_Alloc
void G4_3::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x009089b0 ?Tidy@G4_4@exe_ao@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x28 DIR32 _g_Alloc
void G4_4::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00908a20 ?Tidy@G4_5@exe_ao@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x28 DIR32 _g_Alloc
void G4_5::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00908ac0 ?Tidy@G4_6@exe_ao@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x28 DIR32 _g_Alloc
void G4_6::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0091fb90 ?Tidy@G4_7@exe_ao@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x28 DIR32 _g_Alloc
void G4_7::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00906fe0 ?Tidy@G16_1@exe_ao@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_Alloc2
// RELOC: 0x27 DIR32 _g_Alloc2
void G16_1::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc2)->W4(m_data, (cap & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0091a7f0 ?Tidy@G16_2@exe_ao@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_Alloc2
// RELOC: 0x27 DIR32 _g_Alloc2
void G16_2::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc2)->W4(m_data, (cap & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0091a830 ?Tidy@G16_3@exe_ao@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_Alloc2
// RELOC: 0x27 DIR32 _g_Alloc2
void G16_3::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc2)->W4(m_data, (cap & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00904b50 ?Tidy@G12_1@exe_ao@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_Alloc
// RELOC: 0x2b DIR32 _g_Alloc
void G12_1::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 12);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00911800 ?Tidy@G12_2@exe_ao@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_Alloc
// RELOC: 0x2b DIR32 _g_Alloc
void G12_2::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 12);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00911840 ?Tidy@G12_3@exe_ao@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_Alloc
// RELOC: 0x2b DIR32 _g_Alloc
void G12_3::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 12);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00900630 ?Tidy@A8_1@exe_ao@@QAEXPAUAllocView@2@@Z size=60
void A8_1::Tidy(AllocView* a) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        a->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x009007c0 ?Tidy@A8_2@exe_ao@@QAEXPAUAllocView@2@@Z size=60
void A8_2::Tidy(AllocView* a) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        a->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00902be0 ?Tidy@A8_3@exe_ao@@QAEXPAUAllocView@2@@Z size=60
void A8_3::Tidy(AllocView* a) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        a->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00911310 ?Tidy@A8_4@exe_ao@@QAEXPAUAllocView@2@@Z size=60
void A8_4::Tidy(AllocView* a) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        a->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00911400 ?Tidy@A8_5@exe_ao@@QAEXPAUAllocView@2@@Z size=60
void A8_5::Tidy(AllocView* a) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        a->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x009138b0 ?Tidy@A8_6@exe_ao@@QAEXPAUAllocView@2@@Z size=60
void A8_6::Tidy(AllocView* a) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        a->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0091f6b0 ?Tidy@A8_7@exe_ao@@QAEXPAUAllocView@2@@Z size=60
void A8_7::Tidy(AllocView* a) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        a->W4(m_data, (cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x009004c0 ?Tidy@A4_1@exe_ao@@QAEXPAUAllocView@2@@Z size=58
void A4_1::Tidy(AllocView* a) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        a->W4(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00908860 ?Tidy@A4_2@exe_ao@@QAEXPAUAllocView@2@@Z size=58
void A4_2::Tidy(AllocView* a) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        a->W4(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0091f720 ?Tidy@A4_3@exe_ao@@QAEXPAUAllocView@2@@Z size=58
void A4_3::Tidy(AllocView* a) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        a->W4(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x009005a0 ?Tidy@A16_1@exe_ao@@QAEXPAUAllocView@2@@Z size=57
void A16_1::Tidy(AllocView* a) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        a->W4(m_data, (cap & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00906d60 ?Tidy@A16_2@exe_ao@@QAEXPAUAllocView@2@@Z size=57
void A16_2::Tidy(AllocView* a) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        a->W4(m_data, (cap & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00913600 ?Tidy@A16_3@exe_ao@@QAEXPAUAllocView@2@@Z size=57
void A16_3::Tidy(AllocView* a) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        a->W4(m_data, (cap & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00902740 ?Run@Fwd21@exe_ao@@QAEXHH@Z size=21
void Fwd21::Run(int a, int b) {
    W4(a, b * 8);
}

// FUNCTION: SpinTires.exe 0x00913a30 ?F@SqrtA@exe_ao@@SAMM@Z size=18
// RELOC: 0x5 REL32 __CIsqrt
float SqrtA::F(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x00913a50 ?F@InvSqrtA@exe_ao@@SAMM@Z size=30
// RELOC: 0x5 REL32 __CIsqrt
float InvSqrtA::F(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x00911080 ?Run@Fwd22@exe_ao@@QAEXHH@Z size=21
void Fwd22::Run(int a, int b) {
    W4(a, b * 8);
}

// FUNCTION: SpinTires.exe 0x00911150 ?Run@Fwd23@exe_ao@@QAEXHH@Z size=21
void Fwd23::Run(int a, int b) {
    W4(a, b * 8);
}

// FUNCTION: SpinTires.exe 0x009131e0 ?Run@Fwd24@exe_ao@@QAEXHH@Z size=21
void Fwd24::Run(int a, int b) {
    W4(a, b * 8);
}

// FUNCTION: SpinTires.exe 0x0091f1a0 ?Run@Fwd25@exe_ao@@QAEXHH@Z size=21
void Fwd25::Run(int a, int b) {
    W4(a, b * 8);
}

// FUNCTION: SpinTires.exe 0x0091a970 ?F@SqrtB@exe_ao@@SAMM@Z size=18
// RELOC: 0x5 REL32 __CIsqrt
float SqrtB::F(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x0091a990 ?F@InvSqrtB@exe_ao@@SAMM@Z size=30
// RELOC: 0x5 REL32 __CIsqrt
float InvSqrtB::F(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x0090f0f0 ?ReleaseShort@VCall09@exe_ao@@QAEXXZ size=16
void VCall09::ReleaseShort() {
    m_sub->V11(m_val);
}

// FUNCTION: SpinTires.exe 0x00901450 ?At@ByteViewA@exe_ao@@QBEHH@Z size=14
int ByteViewA::At(int i) const {
    return m_data[i];
}

// FUNCTION: SpinTires.exe 0x009015a0 ?At@FloatViewA@exe_ao@@QBEMH@Z size=13
float FloatViewA::At(int i) const {
    return m_data[i];
}

// FUNCTION: SpinTires.exe 0x00902870 ?GetA@Rec8Owner@exe_ao@@QBEHH@Z size=16
s32 Rec8Owner::GetA(int i) const {
    return m_p->m_data[i].m_a;
}

// FUNCTION: SpinTires.exe 0x00908bf0 _Zero2@8 size=5
extern "C" int __stdcall Zero2(int a, int b) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00906990 _IdOne@4 size=7
extern "C" int __stdcall IdOne(int a) {
    return a;
}

// FUNCTION: SpinTires.exe 0x009084b0 ?Run@InitA@exe_ao@@QAEPAU12@XZ size=12
// RELOC: 0x4 REL32 ?Init@InitA@exe_ao@@QAEXXZ
InitA* InitA::Run() {
    Init();
    return this;
}

// FUNCTION: SpinTires.exe 0x00907020 ?Run@InitB@exe_ao@@QAEXXZ size=16
// RELOC: 0x4 REL32 ?Init@InitB@exe_ao@@QAEXXZ
// RELOC: 0xc REL32 ?Tail@InitB@exe_ao@@QAEXXZ
void InitB::Run() {
    Init();
    Tail();
}

// FUNCTION: SpinTires.exe 0x00909ec0 ?Update@Elem74@exe_ao@@QAEXXZ size=13
// RELOC: 0x4 REL32 ?Compute@Elem74@exe_ao@@QAEHXZ
void Elem74::Update() {
    m_74 = Compute();
}

// FUNCTION: SpinTires.exe 0x009103f0 ?Run@HolderC@exe_ao@@QAEXXZ size=8
// RELOC: 0x4 REL32 ?Run@InnerC@exe_ao@@QAEXXZ
void HolderC::Run() {
    m_p->Run();
}

// FUNCTION: SpinTires.exe 0x00909590 ?Run@Holder8@exe_ao@@QAEXXZ size=8
// RELOC: 0x4 REL32 ?Run@Sub8@exe_ao@@QAEXXZ
void Holder8::Run() {
    m_sub.Run();
}

// FUNCTION: SpinTires.exe 0x00906940 ?Run@Fwd26@exe_ao@@QAEXHH@Z size=18
void Fwd26::Run(int a, int b) {
    W4(a, b * 16);
}

// FUNCTION: SpinTires.exe 0x00913220 ?Run@Fwd27@exe_ao@@QAEXHH@Z size=18
void Fwd27::Run(int a, int b) {
    W4(a, b * 16);
}

// FUNCTION: SpinTires.exe 0x00908660 ?Run@Fwd28@exe_ao@@QAEXHH@Z size=19
void Fwd28::Run(int a, int b) {
    W4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0091f1e0 ?Run@Fwd29@exe_ao@@QAEXHH@Z size=19
void Fwd29::Run(int a, int b) {
    W4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x00904240 ?Run@Fwd30@exe_ao@@QAEXHH@Z size=22
void Fwd30::Run(int a, int b) {
    W4(a, b * 12);
}

// FUNCTION: SpinTires.exe 0x00910fe0 ?Run@Fwd31@exe_ao@@QAEXHH@Z size=22
void Fwd31::Run(int a, int b) {
    W4(a, b * 12);
}

// FUNCTION: SpinTires.exe 0x00913700 ?Tidy@G16b_1@exe_ao@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x27 DIR32 _g_Alloc
void G16b_1::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x009137b0 ?Tidy@G16b_2@exe_ao@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_Alloc
// RELOC: 0x27 DIR32 _g_Alloc
void G16b_2::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc)->W4(m_data, (cap & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00904a80 ?Tidy@A12_1@exe_ao@@QAEXPAUAllocView@2@@Z size=61
void A12_1::Tidy(AllocView* a) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        a->W4(m_data, (cap & 0x3fffffff) * 12);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00911740 ?Tidy@A12_2@exe_ao@@QAEXPAUAllocView@2@@Z size=61
void A12_2::Tidy(AllocView* a) {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        a->W4(m_data, (cap & 0x3fffffff) * 12);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00900a80 ?Sum@WalkA@exe_ao@@QBEHXZ size=27
int WalkA::Sum() const {
    WalkNode* p = m_head;
    int sum = m_value;
    while (p) {
        sum += p->m_value;
        p = p->m_next;
    }
    return sum;
}

// FUNCTION: SpinTires.exe 0x009015b0 ?Set@FloatViewB@exe_ao@@QBEXHM@Z size=17
void FloatViewB::Set(int i, float v) const {
    m_data[i] = v;
}

// FUNCTION: SpinTires.exe 0x00904090 ?ReleaseBlock01@exe_ao@@YAXPAUBlock@1@@Z size=35
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void __cdecl ReleaseBlock01(Block* block) {
    CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);
    heap->m_alloc->Release(block, block->m_size);
}

// FUNCTION: SpinTires.exe 0x00906b60 ?ReleaseBlock02@exe_ao@@YAXPAUBlock@1@@Z size=35
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void __cdecl ReleaseBlock02(Block* block) {
    CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);
    heap->m_alloc->Release(block, block->m_size);
}

// FUNCTION: SpinTires.exe 0x009089f0 ?ReleaseBlock03@exe_ao@@YAXPAUBlock@1@@Z size=35
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void __cdecl ReleaseBlock03(Block* block) {
    CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);
    heap->m_alloc->Release(block, block->m_size);
}

// FUNCTION: SpinTires.exe 0x009094c0 ?ReleaseBlock04@exe_ao@@YAXPAUBlock@1@@Z size=35
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void __cdecl ReleaseBlock04(Block* block) {
    CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);
    heap->m_alloc->Release(block, block->m_size);
}

// FUNCTION: SpinTires.exe 0x0090a150 ?ReleaseBlock05@exe_ao@@YAXPAUBlock@1@@Z size=35
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void __cdecl ReleaseBlock05(Block* block) {
    CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);
    heap->m_alloc->Release(block, block->m_size);
}

// FUNCTION: SpinTires.exe 0x00910640 ?ReleaseBlock06@exe_ao@@YAXPAUBlock@1@@Z size=35
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void __cdecl ReleaseBlock06(Block* block) {
    CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);
    heap->m_alloc->Release(block, block->m_size);
}

// FUNCTION: SpinTires.exe 0x00911890 ?ReleaseBlock07@exe_ao@@YAXPAUBlock@1@@Z size=35
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void __cdecl ReleaseBlock07(Block* block) {
    CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);
    heap->m_alloc->Release(block, block->m_size);
}

// FUNCTION: SpinTires.exe 0x00911f30 ?ReleaseBlock08@exe_ao@@YAXPAUBlock@1@@Z size=35
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void __cdecl ReleaseBlock08(Block* block) {
    CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);
    heap->m_alloc->Release(block, block->m_size);
}

// FUNCTION: SpinTires.exe 0x0090bc50 ?PeekAlloc01@exe_ao@@YAXPAX@Z size=28
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void __cdecl PeekAlloc01(void* p) {
    CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);
    heap->m_alloc->S1(p);
}

// FUNCTION: SpinTires.exe 0x0090bcd0 ?PeekAlloc02@exe_ao@@YAXPAX@Z size=28
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void __cdecl PeekAlloc02(void* p) {
    CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);
    heap->m_alloc->S1(p);
}

// FUNCTION: SpinTires.exe 0x0090bc70 ?CondRelease01@exe_ao@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_Ao_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl CondRelease01(void* p) {
    if (p) {
        CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);
        heap->m_alloc->Release(p, 12);
    }
}

// FUNCTION: SpinTires.exe 0x0090bcf0 ?CondRelease02@exe_ao@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_Ao_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl CondRelease02(void* p) {
    if (p) {
        CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);
        heap->m_alloc->Release(p, 12);
    }
}

// FUNCTION: SpinTires.exe 0x0090f2c0 ?Scale01@exe_ao@@YAHPAH@Z size=63
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
int __cdecl Scale01(int* io) {
    CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);
    int v = *io * 4;
    int r = heap->m_alloc->S3(&v);
    *io = v / 4;
    return r;
}

// --- eighth coverage batch: TLS-heap byte/count round-trip template ---
template <int N>
__forceinline int ScaleRoundTrip(int* io) {
    CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);
    CrAlloc* alloc = heap->m_alloc;
    int v = *io * N;
    int r = alloc->S3(&v);
    *io = v / N;
    return r;
}

// --- eighth coverage batch: TLS touch + vector growth template families ---
extern "C" void __fastcall FUN_00901260(void* self);
extern "C" void __fastcall FUN_00901760(void* self);
extern "C" void __fastcall FUN_009018c0(void* self);
extern "C" void __fastcall FUN_00901a60(void* self);
extern "C" void __fastcall FUN_00903040(void* self);
extern "C" void __fastcall FUN_008fc350(void* self);
extern "C" void __fastcall FUN_00904bf0(void* self);
extern "C" void __fastcall FUN_00907700(void* self);
extern "C" void __fastcall FUN_009092e0(void* self);
extern "C" void __fastcall FUN_008eb050(void* self);
extern "C" void __fastcall FUN_009104d0(void* self);
extern "C" void __fastcall FUN_00910ca0(void* self);

#define AO_TOUCH_DEF(Cls, InitFn)                                             \
    struct Cls {                                                              \
        u8 m_pad[4];                                                          \
        u16 m_id;                                                             \
        u8 m_pad2[2];                                                         \
        Cls* Touch(u8 flag);                                                  \
    };                                                                        \
    DECOMP_OFFSET_ASSERT(Cls, m_id, 0x04);                                    \
    Cls* Cls::Touch(u8 flag) {                                                \
        InitFn(this);                                                         \
        if (flag & 1) {                                                       \
            CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);               \
            heap->m_alloc->Release(this, m_id);                               \
        }                                                                     \
        return this;                                                          \
    }
// FUNCTION: SpinTires.exe 0x009013e0 ?Touch@Touch12A@exe_ao@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_00901260@4
// RELOC: 0x10 DIR32 _g_Ao_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AO_TOUCH_DEF(Touch12A, FUN_00901260)
// FUNCTION: SpinTires.exe 0x009017e0 ?Touch@Touch12B@exe_ao@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_00901760@4
// RELOC: 0x10 DIR32 _g_Ao_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AO_TOUCH_DEF(Touch12B, FUN_00901760)
// FUNCTION: SpinTires.exe 0x00901930 ?Touch@Touch12C@exe_ao@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_009018c0@4
// RELOC: 0x10 DIR32 _g_Ao_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AO_TOUCH_DEF(Touch12C, FUN_009018c0)
// FUNCTION: SpinTires.exe 0x00901b40 ?Touch@Touch12D@exe_ao@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_00901a60@4
// RELOC: 0x10 DIR32 _g_Ao_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AO_TOUCH_DEF(Touch12D, FUN_00901a60)
// FUNCTION: SpinTires.exe 0x009030f0 ?Touch@Touch12E@exe_ao@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_00903040@4
// RELOC: 0x10 DIR32 _g_Ao_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AO_TOUCH_DEF(Touch12E, FUN_00903040)
// FUNCTION: SpinTires.exe 0x009040c0 ?Touch@Touch12F@exe_ao@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_008fc350@4
// RELOC: 0x10 DIR32 _g_Ao_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AO_TOUCH_DEF(Touch12F, FUN_008fc350)
// FUNCTION: SpinTires.exe 0x00906b90 ?Touch@Touch12G@exe_ao@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_00904bf0@4
// RELOC: 0x10 DIR32 _g_Ao_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AO_TOUCH_DEF(Touch12G, FUN_00904bf0)
// FUNCTION: SpinTires.exe 0x00908a80 ?Touch@Touch12H@exe_ao@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_00907700@4
// RELOC: 0x10 DIR32 _g_Ao_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AO_TOUCH_DEF(Touch12H, FUN_00907700)
// FUNCTION: SpinTires.exe 0x00909520 ?Touch@Touch12I@exe_ao@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_009092e0@4
// RELOC: 0x10 DIR32 _g_Ao_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AO_TOUCH_DEF(Touch12I, FUN_009092e0)
// FUNCTION: SpinTires.exe 0x0090a180 ?Touch@Touch12J@exe_ao@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_008eb050@4
// RELOC: 0x10 DIR32 _g_Ao_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AO_TOUCH_DEF(Touch12J, FUN_008eb050)
// FUNCTION: SpinTires.exe 0x00910670 ?Touch@Touch12K@exe_ao@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_009104d0@4
// RELOC: 0x10 DIR32 _g_Ao_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AO_TOUCH_DEF(Touch12K, FUN_009104d0)
// FUNCTION: SpinTires.exe 0x009118c0 ?Touch@Touch12L@exe_ao@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_00910ca0@4
// RELOC: 0x10 DIR32 _g_Ao_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
AO_TOUCH_DEF(Touch12L, FUN_00910ca0)

#undef AO_TOUCH_DEF

extern "C" void __cdecl FUN_00597460(void* pool, void* self, int elemSize);

#define AO_APPEND_SLOT_DEF(Cls, ElemSize, PoolExpr)                           \
    struct Cls {                                                              \
        u8* m_data;                                                           \
        s32 m_count;                                                          \
        u32 m_cap;                                                            \
        u8* AppendSlot();                                                     \
    };                                                                        \
    DECOMP_OFFSET_ASSERT(Cls, m_count, 0x04);                                 \
    DECOMP_OFFSET_ASSERT(Cls, m_cap, 0x08);                                   \
    u8* Cls::AppendSlot() {                                                   \
        u32 cap = m_cap & 0x3fffffff;                                         \
        if (m_count == (int)cap) {                                            \
            FUN_00597460((PoolExpr), this, (ElemSize));                       \
        }                                                                     \
        int n = m_count;                                                      \
        u8* p = m_data + n * (ElemSize);                                      \
        ++m_count;                                                            \
        return p;                                                             \
    }

#define AO_APPEND_SLOT_ARG_DEF(Cls, ElemSize)                                 \
    struct Cls {                                                              \
        u8* m_data;                                                           \
        s32 m_count;                                                          \
        u32 m_cap;                                                            \
        u8* AppendSlot(void* pool);                                           \
    };                                                                        \
    DECOMP_OFFSET_ASSERT(Cls, m_count, 0x04);                                 \
    DECOMP_OFFSET_ASSERT(Cls, m_cap, 0x08);                                   \
    u8* Cls::AppendSlot(void* pool) {                                         \
        u32 cap = m_cap & 0x3fffffff;                                         \
        if (m_count == (int)cap) {                                            \
            FUN_00597460(pool, this, (ElemSize));                             \
        }                                                                     \
        int n = m_count;                                                      \
        u8* p = m_data + n * (ElemSize);                                      \
        ++m_count;                                                            \
        return p;                                                             \
    }
// FUNCTION: SpinTires.exe 0x00900800 ?AppendSlot@VecGrow08A@exe_ao@@QAEPAEXZ size=46
// RELOC: 0x14 DIR32 _g_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
AO_APPEND_SLOT_DEF(VecGrow08A, 8, &g_Alloc)
// FUNCTION: SpinTires.exe 0x00900830 ?AppendSlot@VecGrow08B@exe_ao@@QAEPAEXZ size=46
// RELOC: 0x14 DIR32 _g_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
AO_APPEND_SLOT_DEF(VecGrow08B, 8, &g_Alloc)
// FUNCTION: SpinTires.exe 0x0090a120 ?AppendSlot@VecGrow08C@exe_ao@@QAEPAEXZ size=46
// RELOC: 0x14 DIR32 _g_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
AO_APPEND_SLOT_DEF(VecGrow08C, 8, &g_Alloc)
// FUNCTION: SpinTires.exe 0x0090a640 ?AppendSlot@VecGrow08D@exe_ao@@QAEPAEXZ size=46
// RELOC: 0x14 DIR32 _g_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
AO_APPEND_SLOT_DEF(VecGrow08D, 8, &g_Alloc)
// FUNCTION: SpinTires.exe 0x0090a670 ?AppendSlot@VecGrow08E@exe_ao@@QAEPAEXZ size=46
// RELOC: 0x14 DIR32 _g_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
AO_APPEND_SLOT_DEF(VecGrow08E, 8, &g_Alloc)
// FUNCTION: SpinTires.exe 0x0090f7b0 ?AppendSlot@VecGrow08F@exe_ao@@QAEPAEXZ size=46
// RELOC: 0x14 DIR32 _g_Alloc2
// RELOC: 0x19 REL32 _FUN_00597460
AO_APPEND_SLOT_DEF(VecGrow08F, 8, &g_Alloc2)
// FUNCTION: SpinTires.exe 0x0090f860 ?AppendSlot@VecGrow16G@exe_ao@@QAEPAEXZ size=48
// RELOC: 0x14 DIR32 _g_Alloc2
// RELOC: 0x19 REL32 _FUN_00597460
AO_APPEND_SLOT_DEF(VecGrow16G, 16, &g_Alloc2)

// FUNCTION: SpinTires.exe 0x0090a0f0 ?AppendSlot@VecArg08A@exe_ao@@QAEPAEPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
AO_APPEND_SLOT_ARG_DEF(VecArg08A, 8)
// FUNCTION: SpinTires.exe 0x0090a5e0 ?AppendSlot@VecArg08B@exe_ao@@QAEPAEPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
AO_APPEND_SLOT_ARG_DEF(VecArg08B, 8)
// FUNCTION: SpinTires.exe 0x0090a610 ?AppendSlot@VecArg08C@exe_ao@@QAEPAEPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
AO_APPEND_SLOT_ARG_DEF(VecArg08C, 8)
// FUNCTION: SpinTires.exe 0x0090f150 ?AppendSlot@VecArg08D@exe_ao@@QAEPAEPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
AO_APPEND_SLOT_ARG_DEF(VecArg08D, 8)
// FUNCTION: SpinTires.exe 0x0091fd10 ?AppendSlot@VecArg08E@exe_ao@@QAEPAEPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
AO_APPEND_SLOT_ARG_DEF(VecArg08E, 8)
// FUNCTION: SpinTires.exe 0x0090f7e0 ?AppendSlot@VecArg16F@exe_ao@@QAEPAEPAX@Z size=50
// RELOC: 0x19 REL32 _FUN_00597460
AO_APPEND_SLOT_ARG_DEF(VecArg16F, 16)

#undef AO_APPEND_SLOT_DEF
#undef AO_APPEND_SLOT_ARG_DEF

#define AO_PUSH_INT_DEF(Cls, ElemSize, PoolExpr)                              \
    struct Cls {                                                              \
        u8* m_data;                                                           \
        s32 m_count;                                                          \
        u32 m_cap;                                                            \
        void Push(const s32* v);                                              \
    };                                                                        \
    DECOMP_OFFSET_ASSERT(Cls, m_count, 0x04);                                 \
    DECOMP_OFFSET_ASSERT(Cls, m_cap, 0x08);                                   \
    void Cls::Push(const s32* v) {                                            \
        u32 cap = m_cap & 0x3fffffff;                                         \
        if (m_count == (int)cap) {                                            \
            FUN_00597460((PoolExpr), this, (ElemSize));                       \
        }                                                                     \
        s32* slot = (s32*)(m_data + m_count * (ElemSize));                    \
        s32* const* slotView = &slot;                                         \
        **slotView = *v;                                                      \
        ++m_count;                                                            \
    }

#define AO_PUSH_INT_ARG_DEF(Cls, ElemSize)                                    \
    struct Cls {                                                              \
        u8* m_data;                                                           \
        s32 m_count;                                                          \
        u32 m_cap;                                                            \
        void Push(void* pool, const s32* v);                                  \
    };                                                                        \
    DECOMP_OFFSET_ASSERT(Cls, m_count, 0x04);                                 \
    DECOMP_OFFSET_ASSERT(Cls, m_cap, 0x08);                                   \
    void Cls::Push(void* pool, const s32* v) {                                \
        u32 cap = m_cap & 0x3fffffff;                                         \
        if (m_count == (int)cap) {                                            \
            FUN_00597460(pool, this, (ElemSize));                             \
        }                                                                     \
        s32* slot = (s32*)(m_data + m_count * (ElemSize));                    \
        s32* const* slotView = &slot;                                         \
        **slotView = *v;                                                      \
        ++m_count;                                                            \
    }
// FUNCTION: SpinTires.exe 0x00900040 ?Push@VecPush02A@exe_ao@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_Alloc2
// RELOC: 0x19 REL32 _FUN_00597460
AO_PUSH_INT_DEF(VecPush02A, 4, &g_Alloc2)
// FUNCTION: SpinTires.exe 0x00912440 ?Push@VecPush02B@exe_ao@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_Alloc2
// RELOC: 0x19 REL32 _FUN_00597460
AO_PUSH_INT_DEF(VecPush02B, 4, &g_Alloc2)
// FUNCTION: SpinTires.exe 0x00908970 ?Push@VecPush02C@exe_ao@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
AO_PUSH_INT_DEF(VecPush02C, 4, &g_Alloc)
// FUNCTION: SpinTires.exe 0x0091fa70 ?Push@VecPush02D@exe_ao@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
AO_PUSH_INT_DEF(VecPush02D, 4, &g_Alloc)
// FUNCTION: SpinTires.exe 0x00908800 ?Push@VecPushArgA@exe_ao@@QAEXPAXPBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
AO_PUSH_INT_ARG_DEF(VecPushArgA, 4)
// FUNCTION: SpinTires.exe 0x0091f580 ?Push@VecPushArgB@exe_ao@@QAEXPAXPBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
AO_PUSH_INT_ARG_DEF(VecPushArgB, 4)

#undef AO_PUSH_INT_DEF
#undef AO_PUSH_INT_ARG_DEF

// FUNCTION: SpinTires.exe 0x0090f240 ?Scale02A@exe_ao@@YAHPAH@Z size=57
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
int __cdecl Scale02A(int* io) { return ScaleRoundTrip<2>(io); }

// FUNCTION: SpinTires.exe 0x0090f300 ?Scale04A@exe_ao@@YAHPAH@Z size=63
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
int __cdecl Scale04A(int* io) { return ScaleRoundTrip<4>(io); }

// FUNCTION: SpinTires.exe 0x0090f340 ?Scale08A@exe_ao@@YAHPAH@Z size=65
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
int __cdecl Scale08A(int* io) { return ScaleRoundTrip<8>(io); }

// FUNCTION: SpinTires.exe 0x0090f4a0 ?Scale16A@exe_ao@@YAHPAH@Z size=62
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
int __cdecl Scale16A(int* io) { return ScaleRoundTrip<16>(io); }

// FUNCTION: SpinTires.exe 0x0090f610 ?Scale32A@exe_ao@@YAHPAH@Z size=62
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
int __cdecl Scale32A(int* io) { return ScaleRoundTrip<32>(io); }

// FUNCTION: SpinTires.exe 0x0090f520 ?Scale48A@exe_ao@@YAHPAH@Z size=73
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
int __cdecl Scale48A(int* io) { return ScaleRoundTrip<48>(io); }

// --- second pass: TLS allocator round-trip over the caller's in-out slot ---
template <int N>
__forceinline int TlsScaleInPlace(int* io) {
    CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);
    int v = *io * N;
    int r = heap->m_alloc->S3(&v);
    *io = v / N;
    return r;
}

// FUNCTION: SpinTires.exe 0x0090f3e0 _FUN_0090f3e0 size=63
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" int __cdecl FUN_0090f3e0(int* io) { return TlsScaleInPlace<4>(io); }

// FUNCTION: SpinTires.exe 0x0090f180 _FUN_0090f180 size=46
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0090f180(int* io) {
    CrHeap* heap = (CrHeap*)TlsGetValue(g_Ao_TlsIndex);
    int v = *io;
    heap->m_alloc->S3(&v);
    *io = v;
}

// --- second pass: vector-object tidy family with two vtable installs ---
extern "C" u32 g_Ao_VtC17ADC;   // 0x00c17adc
extern "C" u32 g_Ao_VtC17B7C;   // 0x00c17b7c
extern "C" u32 g_Ao_VtC17C1C;   // 0x00c17c1c
extern "C" u32 g_Ao_VtC17CBC;   // 0x00c17cbc
extern "C" u32 g_Ao_VtC17D5C;   // 0x00c17d5c
extern "C" u32 g_Ao_VtC17FFC;   // 0x00c17ffc
extern "C" u32 g_Ao_VtC178F4;   // 0x00c178f4
extern "C" u32 g_Ao_VtC1809C;   // 0x00c1809c
extern "C" u32 g_Ao_VtC1813C;   // 0x00c1813c
extern "C" u32 g_Ao_VtC164FC;   // 0x00c164fc

struct AoReleaseAlloc {
    virtual void R0();
    virtual void R1();
    virtual void R2(void* p, int n);
    virtual void R3();
    virtual void R4(void* p, int bytes);
};
struct AoAllocHolder {
    u8 m_pad[0x0c];
    AoReleaseAlloc* m_alloc;    // +0x0c
};
struct AoVecTidyObj;

struct AoThreadAlloc {
    virtual void T0();
    virtual void T1();
    virtual void T2(AoVecTidyObj* p, u16 tag);
};
struct AoThreadHeap {
    u8 m_pad[0x2C];
    AoThreadAlloc* m_alloc;     // +0x2C
};

#define AO_TIDY_DEF(NAME, VT, SCALE)                                            \
struct NAME {                                                                   \
    u32* m_vtable;                 /* +0x00 */                                  \
    u16 m_tag;                     /* +0x04 */                                  \
    u16 m_pad06;                                                                \
    u32 m_pad08;                                                                \
    void* m_data;                  /* +0x0c */                                  \
    s32 m_count;                   /* +0x10 */                                  \
    s32 m_lenFlags;                /* +0x14 */                                  \
    AoAllocHolder* m_holder;       /* +0x18 */                                  \
    NAME* Tidy(u8 flag);                                                        \
    void Clear();                                                               \
};                                                                              \
NAME* NAME::Tidy(u8 flag) {                                                     \
    m_vtable = &(VT);                                                           \
    AoReleaseAlloc* alloc = m_holder->m_alloc;                                   \
    u32 len = m_lenFlags;                                                       \
    m_count = 0;                                                                \
    if (!(len & 0x80000000u)) {                                                 \
        alloc->R4(m_data, (len & 0x3fffffff) * (SCALE));                         \
    }                                                                           \
    bool notify = (flag & 1) != 0;                                              \
    m_data = 0;                                                                 \
    m_lenFlags = (s32)0x80000000;                                                \
    m_vtable = &g_Ao_VtC164FC;                                                   \
    if (notify) {                                                               \
        AoThreadHeap* heap = (AoThreadHeap*)TlsGetValue(g_Ao_TlsIndex);          \
        heap->m_alloc->T2((AoVecTidyObj*)this, m_tag);                           \
    }                                                                           \
    return this;                                                                \
}

AO_TIDY_DEF(AoVecTidyObj, g_Ao_VtC17ADC, 1);
AO_TIDY_DEF(AoVecTidyObj2, g_Ao_VtC17ADC, 1);
AO_TIDY_DEF(AoVecTidyB, g_Ao_VtC17B7C, 4);
AO_TIDY_DEF(AoVecTidyC, g_Ao_VtC17C1C, 4);
AO_TIDY_DEF(AoVecTidyD, g_Ao_VtC17CBC, 4);
AO_TIDY_DEF(AoVecTidyE, g_Ao_VtC17D5C, 4);
AO_TIDY_DEF(AoVecTidyF, g_Ao_VtC17B7C, 4);
DECOMP_OFFSET_ASSERT(AoVecTidyObj, m_data, 0x0c);
DECOMP_OFFSET_ASSERT(AoVecTidyObj, m_count, 0x10);
DECOMP_OFFSET_ASSERT(AoVecTidyObj, m_lenFlags, 0x14);
DECOMP_OFFSET_ASSERT(AoVecTidyObj, m_holder, 0x18);
DECOMP_OFFSET_ASSERT(AoThreadHeap, m_alloc, 0x2c);

// FUNCTION: SpinTires.exe 0x00900080 ?Tidy@AoVecTidyObj@exe_ao@@QAEPAU12@E@Z size=107
// RELOC: 0x8 DIR32 _g_Ao_VtC17ADC
// RELOC: 0x43 DIR32 _g_Ao_VtC164FC
// RELOC: 0x4a DIR32 _g_Ao_TlsIndex
// RELOC: 0x51 DIR32 __imp__TlsGetValue@4
// (definition generated by AO_TIDY_DEF)

// FUNCTION: SpinTires.exe 0x00902470 ?Tidy@AoVecTidyObj2@exe_ao@@QAEPAU12@E@Z size=107
// RELOC: 0x8 DIR32 _g_Ao_VtC17ADC
// RELOC: 0x43 DIR32 _g_Ao_VtC164FC
// RELOC: 0x4a DIR32 _g_Ao_TlsIndex
// RELOC: 0x51 DIR32 __imp__TlsGetValue@4

// FUNCTION: SpinTires.exe 0x009000f0 ?Tidy@AoVecTidyB@exe_ao@@QAEPAU12@E@Z size=111
// RELOC: 0x8 DIR32 _g_Ao_VtC17B7C
// RELOC: 0x47 DIR32 _g_Ao_VtC164FC
// RELOC: 0x4e DIR32 _g_Ao_TlsIndex
// RELOC: 0x55 DIR32 __imp__TlsGetValue@4

// FUNCTION: SpinTires.exe 0x00900160 ?Tidy@AoVecTidyC@exe_ao@@QAEPAU12@E@Z size=111
// RELOC: 0x8 DIR32 _g_Ao_VtC17C1C
// RELOC: 0x47 DIR32 _g_Ao_VtC164FC
// RELOC: 0x4e DIR32 _g_Ao_TlsIndex
// RELOC: 0x55 DIR32 __imp__TlsGetValue@4

// FUNCTION: SpinTires.exe 0x009001d0 ?Tidy@AoVecTidyD@exe_ao@@QAEPAU12@E@Z size=111
// RELOC: 0x8 DIR32 _g_Ao_VtC17CBC
// RELOC: 0x47 DIR32 _g_Ao_VtC164FC
// RELOC: 0x4e DIR32 _g_Ao_TlsIndex
// RELOC: 0x55 DIR32 __imp__TlsGetValue@4

// FUNCTION: SpinTires.exe 0x00900240 ?Tidy@AoVecTidyE@exe_ao@@QAEPAU12@E@Z size=111
// RELOC: 0x8 DIR32 _g_Ao_VtC17D5C
// RELOC: 0x47 DIR32 _g_Ao_VtC164FC
// RELOC: 0x4e DIR32 _g_Ao_TlsIndex
// RELOC: 0x55 DIR32 __imp__TlsGetValue@4

// FUNCTION: SpinTires.exe 0x009024e0 ?Tidy@AoVecTidyF@exe_ao@@QAEPAU12@E@Z size=111
// RELOC: 0x8 DIR32 _g_Ao_VtC17B7C
// RELOC: 0x47 DIR32 _g_Ao_VtC164FC
// RELOC: 0x4e DIR32 _g_Ao_TlsIndex
// RELOC: 0x55 DIR32 __imp__TlsGetValue@4

// Clear without the TLS notification: same vector release, no `T2` call.
#define AO_CLEAR_DEF(NAME, VT, SCALE)                                           \
void NAME::Clear() {                                                            \
    m_vtable = &(VT);                                                           \
    AoReleaseAlloc* alloc = m_holder->m_alloc;                                   \
    u32 len = m_lenFlags;                                                       \
    m_count = 0;                                                                \
    if (!(len & 0x80000000u)) {                                                 \
        alloc->R4(m_data, (len & 0x3fffffff) * (SCALE));                         \
    }                                                                           \
    m_data = 0;                                                                 \
    m_lenFlags = (s32)0x80000000;                                                \
    m_vtable = &g_Ao_VtC164FC;                                                   \
}

// FUNCTION: SpinTires.exe 0x00901520 ?Clear@AoVecTidyObj@exe_ao@@QAEXXZ size=68
// RELOC: 0x8 DIR32 _g_Ao_VtC17ADC
// RELOC: 0x3e DIR32 _g_Ao_VtC164FC
AO_CLEAR_DEF(AoVecTidyObj, g_Ao_VtC17ADC, 1);
// FUNCTION: SpinTires.exe 0x00901650 ?Clear@AoVecTidyB@exe_ao@@QAEXXZ size=72
// RELOC: 0x8 DIR32 _g_Ao_VtC17B7C
// RELOC: 0x42 DIR32 _g_Ao_VtC164FC
AO_CLEAR_DEF(AoVecTidyB, g_Ao_VtC17B7C, 4);

#undef AO_CLEAR_DEF
#undef AO_TIDY_DEF

// --- exact-shape relatives of already-matched templates ---
struct FreeVecB2 {
    void* m_data;
    s32 m_count;
    u32 m_cap;
    void Tidy();
};
DECOMP_OFFSET_ASSERT(FreeVecB2, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x009006c0 ?Tidy@FreeVecB2@exe_ao@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_Alloc2
// RELOC: 0x28 DIR32 _g_Alloc2
void FreeVecB2::Tidy() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((AllocView*)&g_Alloc2)->W4(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

struct WrapEC06B { s32 Run(s32* io); };

// FUNCTION: SpinTires.exe 0x00919f50 ?Run@WrapEC06B@exe_ao@@QAEHPAH@Z size=49
s32 WrapEC06B::Run(s32* io) {
    s32 v = *io * 16;
    s32 r = ((CallBase*)this)->V3(&v);
    *io = v / 16;
    return r;
}

// --- second pass: index-dispatch virtual slot family ---
struct AoFindKey { u32 m_key; u32 m_pad; };
struct AoFinder { int Find(const AoFindKey* key); };

struct AoVtObj {
    virtual void V0(s32, s32);  virtual void V1(s32, s32);
    virtual void V2(s32, s32);  virtual void V3(s32, s32);
    virtual void V4(s32, s32);  virtual void V5(s32, s32);
    virtual void V6(s32, s32);  virtual void V7(s32, s32);
    virtual void V8(s32, s32);  virtual void V9(s32, s32);
    virtual void V10(s32, s32); virtual void V11(s32, s32);
    virtual void V12(s32, s32); virtual void V13(s32, s32);
    virtual void V14(s32, s32); virtual void V15(s32, s32);
    virtual void V16(s32, s32); virtual void V17(s32, s32);
    virtual void V18(s32, s32); virtual void V19(s32, s32);
    virtual void V20(s32, s32); virtual void V21(s32, s32);
    virtual void V22(s32, s32); virtual void V23(s32, s32);
    virtual void V24(s32, s32); virtual void V25(s32, s32);
    virtual void V26(s32, s32);
};
struct AoRec { u32 m_key; AoVtObj* m_obj; };
DECOMP_OFFSET_ASSERT(AoRec, m_obj, 0x04);
struct AoRecTable { u8 m_pad[0x0c]; AoRec* m_recs; };
DECOMP_OFFSET_ASSERT(AoRecTable, m_recs, 0x0c);

#define AO_DISPATCH_DEF(NAME, SLOT, ARGTYPE)                                    \
struct NAME {                                                                   \
    u8 m_pad[0x0c];                                                             \
    AoRecTable* m_table;               /* +0x0c */                              \
    s32 m_value;                       /* +0x10 */                              \
    void Run(const AoFindKey* key, ARGTYPE a);                                  \
};                                                                              \
void NAME::Run(const AoFindKey* key, ARGTYPE a) {                               \
    AoFinder* finder = (AoFinder*)m_table;                                      \
    int idx = finder->Find(key);                                                \
    AoVtObj* obj = m_table->m_recs[idx].m_obj;                                  \
    obj->SLOT(m_value, a);                                                      \
}

struct AoVtObj1 {
    virtual void W0(s32);  virtual void W1(s32);  virtual void W2(s32);  virtual void W3(s32);
    virtual void W4(s32);  virtual void W5(s32);  virtual void W6(s32);  virtual void W7(s32);
    virtual void W8(s32);  virtual void W9(s32);  virtual void W10(s32); virtual void W11(s32);
    virtual void W12(s32); virtual void W13(s32); virtual void W14(s32); virtual void W15(s32);
    virtual void W16(s32); virtual void W17(s32); virtual void W18(s32); virtual void W19(s32);
    virtual void W20(s32); virtual void W21(s32); virtual void W22(s32); virtual void W23(s32);
    virtual void W24(s32); virtual void W25(s32); virtual void W26(s32);
};
struct AoRec1 { u32 m_key; AoVtObj1* m_obj; };
struct AoRecTable1 { u8 m_pad[0x0c]; AoRec1* m_recs; };

// Tail-call form: the virtual slot takes only m_value and the dispatch returns void.
#define AO_DISPATCH_TAIL_DEF(NAME, SLOT)                                        \
struct NAME {                                                                   \
    u8 m_pad[0x0c];                                                             \
    AoRecTable1* m_table;              /* +0x0c */                              \
    s32 m_value;                       /* +0x10 */                              \
    void Run(const AoFindKey* key);                                             \
};                                                                              \
void NAME::Run(const AoFindKey* key) {                                          \
    AoFinder* finder = (AoFinder*)m_table;                                      \
    int idx = finder->Find(key);                                                \
    AoVtObj1* obj = m_table->m_recs[idx].m_obj;                                 \
    obj->SLOT(m_value);                                                         \
}

AO_DISPATCH_DEF(AoDisp0, V24, s32);
DECOMP_OFFSET_ASSERT(AoDisp0, m_table, 0x0c);
DECOMP_OFFSET_ASSERT(AoDisp0, m_value, 0x10);

// FUNCTION: SpinTires.exe 0x00902e40 ?Run@AoDisp0@exe_ao@@QAEXPBUAoFindKey@2@H@Z size=46
// RELOC: 0xc REL32 @FUN_00902c40@4

AO_DISPATCH_DEF(AoDisp1, V26, s32);
// FUNCTION: SpinTires.exe 0x00902e70 ?Run@AoDisp1@exe_ao@@QAEXPBUAoFindKey@2@H@Z size=46
// RELOC: 0xc REL32 @FUN_00902c40@4

AO_DISPATCH_DEF(AoDisp2, V14, s32);
// FUNCTION: SpinTires.exe 0x00902ea0 ?Run@AoDisp2@exe_ao@@QAEXPBUAoFindKey@2@H@Z size=46
// RELOC: 0xc REL32 @FUN_00902c40@4

AO_DISPATCH_DEF(AoDisp3, V18, s32);
// FUNCTION: SpinTires.exe 0x00902f10 ?Run@AoDisp3@exe_ao@@QAEXPBUAoFindKey@2@H@Z size=46
// RELOC: 0xc REL32 @FUN_00902c40@4

AO_DISPATCH_DEF(AoDisp5, V20, s16);
// FUNCTION: SpinTires.exe 0x00902fa0 ?Run@AoDisp5@exe_ao@@QAEXPBUAoFindKey@2@F@Z size=47
// RELOC: 0xc REL32 @FUN_00902c40@4

AO_DISPATCH_DEF(AoDisp6, V20, s32);
// FUNCTION: SpinTires.exe 0x00902fd0 ?Run@AoDisp6@exe_ao@@QAEXPBUAoFindKey@2@H@Z size=46
// RELOC: 0xc REL32 @FUN_00902c40@4

AO_DISPATCH_DEF(AoDisp7, V20, signed char);
// FUNCTION: SpinTires.exe 0x00902f70 ?Run@AoDisp7@exe_ao@@QAEXPBUAoFindKey@2@C@Z size=47
// RELOC: 0xc REL32 @FUN_00902c40@4

#define AO_DISPATCH_3ARG_DEF(NAME, SLOT)                                        \
struct NAME {                                                                   \
    u8 m_pad[0x0c];                                                             \
    AoRecTable* m_table;               /* +0x0c */                              \
    s32 m_value;                       /* +0x10 */                              \
    void Run(const AoFindKey* key, s32 a, s32 unused);                          \
};                                                                              \
void NAME::Run(const AoFindKey* key, s32 a, s32 unused) {                       \
    AoFinder* finder = (AoFinder*)m_table;                                      \
    int idx = finder->Find(key);                                                \
    AoVtObj* obj = m_table->m_recs[idx].m_obj;                                  \
    obj->SLOT(m_value, a);                                                      \
}

AO_DISPATCH_3ARG_DEF(AoDisp8, V12);
// FUNCTION: SpinTires.exe 0x00902f40 ?Run@AoDisp8@exe_ao@@QAEXPBUAoFindKey@2@HH@Z size=46
// RELOC: 0xc REL32 @FUN_00902c40@4

#define AO_DISPATCH_1V_DEF(NAME, SLOT)                                          \
struct NAME {                                                                   \
    u8 m_pad[0x0c];                                                             \
    AoRecTable1* m_table;              /* +0x0c */                              \
    s32 m_value;                       /* +0x10 */                              \
    void Run(const AoFindKey* key, s32 unused);                                 \
};                                                                              \
void NAME::Run(const AoFindKey* key, s32 unused) {                              \
    AoFinder* finder = (AoFinder*)m_table;                                      \
    int idx = finder->Find(key);                                                \
    AoVtObj1* obj = m_table->m_recs[idx].m_obj;                                 \
    obj->SLOT(m_value);                                                         \
}

AO_DISPATCH_1V_DEF(AoDisp9, W11);
// FUNCTION: SpinTires.exe 0x00902c90 ?Run@AoDisp9@exe_ao@@QAEXPBUAoFindKey@2@H@Z size=41
// RELOC: 0xc REL32 @FUN_00902c40@4

AO_DISPATCH_TAIL_DEF(AoTail0, W13);
// FUNCTION: SpinTires.exe 0x00902cc0 ?Run@AoTail0@exe_ao@@QAEXPBUAoFindKey@2@@Z size=41
// RELOC: 0xc REL32 @FUN_00902c40@4

AO_DISPATCH_TAIL_DEF(AoTail1, W25);
// FUNCTION: SpinTires.exe 0x00902cf0 ?Run@AoTail1@exe_ao@@QAEXPBUAoFindKey@2@@Z size=41
// RELOC: 0xc REL32 @FUN_00902c40@4

AO_DISPATCH_TAIL_DEF(AoTail2, W21);
// FUNCTION: SpinTires.exe 0x00902d50 ?Run@AoTail2@exe_ao@@QAEXPBUAoFindKey@2@@Z size=41
// RELOC: 0xc REL32 @FUN_00902c40@4

AO_DISPATCH_TAIL_DEF(AoTail3, W15);
// FUNCTION: SpinTires.exe 0x00902d80 ?Run@AoTail3@exe_ao@@QAEXPBUAoFindKey@2@@Z size=41
// RELOC: 0xc REL32 @FUN_00902c40@4

AO_DISPATCH_TAIL_DEF(AoTail4, W23);
// FUNCTION: SpinTires.exe 0x00902de0 ?Run@AoTail4@exe_ao@@QAEXPBUAoFindKey@2@@Z size=41
// RELOC: 0xc REL32 @FUN_00902c40@4

// --- remaining dispatch relatives ---
struct AoDispB {
    u8 m_pad[0x0c];
    AoRecTable* m_table;               // +0x0c
    s32 m_value;                       // +0x10
    s32 Run(s32 a1, const AoFindKey* key);
};
DECOMP_OFFSET_ASSERT(AoDispB, m_table, 0x0c);

// FUNCTION: SpinTires.exe 0x00902db0 ?Run@AoDispB@exe_ao@@QAEHHPBUAoFindKey@2@@Z size=48
// RELOC: 0xc REL32 @FUN_00902c40@4
s32 AoDispB::Run(s32 a1, const AoFindKey* key) {
    AoFinder* finder = (AoFinder*)m_table;
    int idx = finder->Find(key);
    AoVtObj* obj = m_table->m_recs[idx].m_obj;
    obj->V17(a1, m_value);
    return a1;
}

struct AoApply { void Apply(s32 m_value, s32 a); };
struct AoDispC {
    u8 m_pad[0x0c];
    AoRecTable* m_table;               // +0x0c
    s32 m_value;                       // +0x10
    void Run(const AoFindKey* key, s32 a);
};

// FUNCTION: SpinTires.exe 0x00902e10 ?Run@AoDispC@exe_ao@@QAEXPBUAoFindKey@2@H@Z size=44
// RELOC: 0xc REL32 @FUN_00902c40@4
// RELOC: 0x24 REL32 @FUN_00908f90@8
void AoDispC::Run(const AoFindKey* key, s32 a) {
    AoFinder* finder = (AoFinder*)m_table;
    int idx = finder->Find(key);
    AoVtObj* obj = m_table->m_recs[idx].m_obj;
    ((AoApply*)obj)->Apply(m_value, a);
}

struct AoVtObjF {
    virtual void F0(s32, float);  virtual void F1(s32, float);
    virtual void F2(s32, float);  virtual void F3(s32, float);
    virtual void F4(s32, float);  virtual void F5(s32, float);
    virtual void F6(s32, float);  virtual void F7(s32, float);
    virtual void F8(s32, float);  virtual void F9(s32, float);
    virtual void F10(s32, float); virtual void F11(s32, float);
    virtual void F12(s32, float); virtual void F13(s32, float);
    virtual void F14(s32, float); virtual void F15(s32, float);
    virtual void F16(s32, float);
};
struct AoRecF { u32 m_key; AoVtObjF* m_obj; };
struct AoRecTableF { u8 m_pad[0x0c]; AoRecF* m_recs; };
struct AoDispD {
    u8 m_pad[0x0c];
    AoRecTableF* m_table;              // +0x0c
    s32 m_value;                       // +0x10
    void Run(const AoFindKey* key, float a);
};

// FUNCTION: SpinTires.exe 0x00902ed0 ?Run@AoDispD@exe_ao@@QAEXPBUAoFindKey@2@M@Z size=49
// RELOC: 0xc REL32 @FUN_00902c40@4
void AoDispD::Run(const AoFindKey* key, float a) {
    AoFinder* finder = (AoFinder*)m_table;
    int idx = finder->Find(key);
    AoVtObjF* obj = m_table->m_recs[idx].m_obj;
    obj->F16(m_value, a);
}

struct AoVtObj3 {
    virtual void T0(s32, s32, s32);  virtual void T1(s32, s32, s32);
    virtual void T2(s32, s32, s32);  virtual void T3(s32, s32, s32);
    virtual void T4(s32, s32, s32);  virtual void T5(s32, s32, s32);
    virtual void T6(s32, s32, s32);  virtual void T7(s32, s32, s32);
    virtual void T8(s32, s32, s32);  virtual void T9(s32, s32, s32);
    virtual void T10(s32, s32, s32); virtual void T11(s32, s32, s32);
    virtual void T12(s32, s32, s32); virtual void T13(s32, s32, s32);
    virtual void T14(s32, s32, s32); virtual void T15(s32, s32, s32);
    virtual void T16(s32, s32, s32); virtual void T17(s32, s32, s32);
    virtual void T18(s32, s32, s32); virtual void T19(s32, s32, s32);
    virtual void T20(s32, s32, s32); virtual void T21(s32, s32, s32);
    virtual void T22(s32, s32, s32);
};
struct AoRec3 { u32 m_key; AoVtObj3* m_obj; };
struct AoRecTable3 { u8 m_pad[0x0c]; AoRec3* m_recs; };
struct AoDispE {
    u8 m_pad[0x0c];
    AoRecTable3* m_table;              // +0x0c
    s32 m_value;                       // +0x10
    void Run(const AoFindKey* key, s32 b, s32 a);
};

// FUNCTION: SpinTires.exe 0x00903000 ?Run@AoDispE@exe_ao@@QAEXPBUAoFindKey@2@HH@Z size=51
// RELOC: 0xc REL32 @FUN_00902c40@4
void AoDispE::Run(const AoFindKey* key, s32 b, s32 a) {
    AoFinder* finder = (AoFinder*)m_table;
    int idx = finder->Find(key);
    AoVtObj3* obj = m_table->m_recs[idx].m_obj;
    obj->T22(m_value, b, a);
}

#undef AO_DISPATCH_DEF
#undef AO_DISPATCH_TAIL_DEF
#undef AO_DISPATCH_3ARG_DEF
#undef AO_DISPATCH_1V_DEF

// --- second pass: compact standard-ABI leaves and virtual dispatchers ---
struct AoCopy4Src { u8 m_pad[0x10]; u32 m_10; u32 m_14; };
struct AoCopy4Dst { u32 m_0; u32 m_4; u32 m_8; u32 m_c; };
DECOMP_OFFSET_ASSERT(AoCopy4Src, m_10, 0x10);
DECOMP_OFFSET_ASSERT(AoCopy4Src, m_14, 0x14);

// FUNCTION: SpinTires.exe 0x009026b0 _FUN_009026b0@8 size=34
extern "C" void __stdcall FUN_009026b0(const AoCopy4Src* src, AoCopy4Dst* dst) {
    dst->m_0 = *(const u32*)src;
    dst->m_4 = 0;
    dst->m_8 = src->m_10;
    dst->m_c = src->m_14;
}

struct AoIdxRec8 { u32 m_0; u32 m_4; };
struct AoIdxDst { u32 m_0; u32 m_4; };
struct AoIdxInner { u8 m_pad[0x0c]; AoIdxRec8* m_recs; };
struct AoIdxHolder {
    u8 m_pad[0x0c];
    AoIdxInner* m_inner;
    void Copy(AoIdxDst* dst, int idx);
};
DECOMP_OFFSET_ASSERT(AoIdxHolder, m_inner, 0x0c);
DECOMP_OFFSET_ASSERT(AoIdxInner, m_recs, 0x0c);

// FUNCTION: SpinTires.exe 0x00902880 ?Copy@AoIdxHolder@exe_ao@@QAEXPAUAoIdxDst@2@H@Z size=25
void AoIdxHolder::Copy(AoIdxDst* dst, int idx) {
    dst->m_0 = (u32)this;
    dst->m_4 = m_inner->m_recs[idx].m_0;
}

struct AoRec12 { u32 m_0; u32 m_4; u32 m_8; };
struct AoStride12View {
    AoRec12* m_recs;
    void CopyPair(AoIdxDst* dst, int idx);
};
DECOMP_SIZE_ASSERT(AoRec12, 12);

// FUNCTION: SpinTires.exe 0x0090a9a0 ?CopyPair@AoStride12View@exe_ao@@QAEXPAUAoIdxDst@2@H@Z size=30
void AoStride12View::CopyPair(AoIdxDst* dst, int idx) {
    const AoRec12* r = &m_recs[idx];
    dst->m_0 = r->m_0;
    dst->m_4 = r->m_4;
}

struct AoVtCall25 {
    virtual void V0(s32, s32);  virtual void V1(s32, s32);
    virtual void V2(s32, s32);  virtual void V3(s32, s32);
    virtual void V4(s32, s32);  virtual void V5(s32, s32);
    virtual void V6(s32, s32);  virtual void V7(s32, s32);
    virtual void V8(s32, s32);  virtual void V9(s32, s32);
    virtual void V10(s32, s32); virtual void V11(s32, s32);
    virtual void V12(s32, s32); virtual void V13(s32, s32);
    virtual void V14(s32, s32); virtual void V15(s32, s32);
    virtual void V16(s32, s32); virtual void V17(s32, s32);
    virtual void V18(s32, s32); virtual void V19(s32, s32);
    virtual void V20(s32, s32); virtual void V21(s32, s32);
    virtual void V22(s32, s32); virtual void V23(s32, s32);
    virtual void V24(s32, s32); virtual void V25(s32, s32);
};
struct AoVtOuter { AoVtCall25* m_vtable; s32 m_id; void Call(s32 a); };
DECOMP_OFFSET_ASSERT(AoVtOuter, m_id, 0x04);

// FUNCTION: SpinTires.exe 0x0090c520 ?Call@AoVtOuter@exe_ao@@QAEXH@Z size=25
void AoVtOuter::Call(s32 a) {
    s32 v = a;
    m_vtable->V25(m_id, v);
}

struct AoDescOut { u32 m_0; u32 m_4; u32 m_8; u32 m_c; u32 m_10; };
struct AoDescSrc {
    u8 m_pad[0x0c];
    u32 m_c;
    u32 m_10;
    s32 Describe(AoDescOut* out);
    s32 Describe2(AoDescOut* out);
};

// FUNCTION: SpinTires.exe 0x009014a0 ?Describe@AoDescSrc@exe_ao@@QAEHPAUAoDescOut@2@@Z size=38
s32 AoDescSrc::Describe(AoDescOut* out) {
    out->m_0 = 4;
    out->m_c = m_10;
    out->m_8 = m_c;
    out->m_4 = 1;
    out->m_10 = 1;
    return 0;
}

// FUNCTION: SpinTires.exe 0x009015d0 ?Describe2@AoDescSrc@exe_ao@@QAEHPAUAoDescOut@2@@Z size=41
s32 AoDescSrc::Describe2(AoDescOut* out) {
    out->m_8 = m_c;
    out->m_c = m_10;
    out->m_10 = 4;
    out->m_0 = 0xb;
    out->m_4 = 1;
    return 0;
}

// --- second pass: TLS-guarded release thunks and vector push-back ---
struct AoReleaseArgs { void* m_ptr; u32 m_id; };
struct AoCrAlloc2 {
    virtual void S0();
    virtual void S1(void*);
    virtual void Release(void* p, u32 n);
};
struct AoCrHeap2 { u8 m_pad[0x2c]; AoCrAlloc2* m_alloc; };
DECOMP_OFFSET_ASSERT(AoCrHeap2, m_alloc, 0x2c);

// FUNCTION: SpinTires.exe 0x0090bc00 _FUN_0090bc00 size=36
// RELOC: 0xa DIR32 _g_Ao_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0090bc00(void* p) {
    if (p) {
        AoCrHeap2* heap = (AoCrHeap2*)TlsGetValue(g_Ao_TlsIndex);
        heap->m_alloc->Release(p, 0x18);
    }
}

// FUNCTION: SpinTires.exe 0x00913690 _FUN_00913690 size=36
// RELOC: 0xa DIR32 _g_Ao_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00913690(void* p) {
    if (p) {
        AoCrHeap2* heap = (AoCrHeap2*)TlsGetValue(g_Ao_TlsIndex);
        heap->m_alloc->Release(p, 0x08);
    }
}

extern "C" void __cdecl FUN_00595090(AoCrAlloc2* alloc, void* p);

// FUNCTION: SpinTires.exe 0x00910610 _FUN_00910610 size=33
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00910610(void* a, void* b) {
    AoCrHeap2* heap = (AoCrHeap2*)TlsGetValue(g_Ao_TlsIndex);
    heap->m_alloc->Release(a, (u32)b);
}

// FUNCTION: SpinTires.exe 0x009112f0 _FUN_009112f0 size=30
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x16 REL32 _FUN_00595090
extern "C" void __cdecl FUN_009112f0(void* p) {
    AoCrHeap2* heap = (AoCrHeap2*)TlsGetValue(g_Ao_TlsIndex);
    FUN_00595090(heap->m_alloc, p);
}

extern "C" void __cdecl FUN_00597460(void* buf, void* vec, int initCap);

template <void* Buf>
struct AoVecPushPair {
    void* m_data;                  // +0x00
    s32 m_count;                   // +0x04
    u32 m_cap;                     // +0x08
    void PushPair(const AoIdxRec8* src);
};

#define AO_PUSH_PAIR_DEF(BUF)                                                   \
void AoVecPushPair<BUF>::PushPair(const AoIdxRec8* src) {                       \
    if (m_count == (s32)(m_cap & 0x3fffffff)) {                                 \
        FUN_00597460(BUF, this, 8);                                             \
    }                                                                           \
    AoIdxRec8* slot = (AoIdxRec8*)((char*)m_data + m_count * 8);                \
    slot->m_0 = src->m_0;                                                       \
    slot->m_4 = src->m_4;                                                       \
    ++m_count;                                                                  \
}

AO_PUSH_PAIR_DEF(&g_Alloc);
// FUNCTION: SpinTires.exe 0x00906c20 ?PushPair@?$AoVecPushPair@$1?g_Alloc@exe_ao@@3UAllocBase@2@A@exe_ao@@QAEXPBUAoIdxRec8@2@@Z size=61
// RELOC: 0x14 DIR32 _g_Alloc
// RELOC: 0x19 REL32 _FUN_00597460

#undef AO_PUSH_PAIR_DEF

struct AoVecPushPairBuf {
    void* m_data;                  // +0x00
    s32 m_count;                   // +0x04
    u32 m_cap;                     // +0x08
    void PushPair(void* buf, const AoIdxRec8* src);
};

// FUNCTION: SpinTires.exe 0x00906a10 ?PushPair@AoVecPushPairBuf@exe_ao@@QAEXPAXPBUAoIdxRec8@2@@Z size=61
// RELOC: 0x19 REL32 _FUN_00597460
void AoVecPushPairBuf::PushPair(void* buf, const AoIdxRec8* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460(buf, this, 8);
    }
    AoIdxRec8* slot = (AoIdxRec8*)((char*)m_data + m_count * 8);
    slot->m_0 = src->m_0;
    slot->m_4 = src->m_4;
    ++m_count;
}

// --- second pass: small thiscall wrappers ---
struct AoGetOrOne {
    s32 Get();
    s32 Run();
};

// FUNCTION: SpinTires.exe 0x00904c00 ?Run@AoGetOrOne@exe_ao@@QAEHXZ size=24
// RELOC: 0x3 REL32 @FUN_005bd960@4
// RELOC: 0xe REL32 @FUN_005bd960@4
s32 AoGetOrOne::Run() {
    if (Get()) return Get();
    return 1;
}

struct AoFind2 { s32 Find(s32 key); };
struct AoFindHolder2 {
    u8 m_pad[0x0c];
    AoIdxRec8* m_recs;
    s32 Lookup(s32 key);
};
DECOMP_OFFSET_ASSERT(AoFindHolder2, m_recs, 0x0c);

// FUNCTION: SpinTires.exe 0x00902bc0 ?Lookup@AoFindHolder2@exe_ao@@QAEHH@Z size=24
// RELOC: 0x9 REL32 @FUN_00902a90@4
s32 AoFindHolder2::Lookup(s32 key) {
    int idx = ((AoFind2*)this)->Find(key);
    return m_recs[idx].m_4;
}

struct AoResetHelper { void Clear(); };
struct AoResetIndex {
    u8 m_pad[0x0c];
    void Reset();
};

// FUNCTION: SpinTires.exe 0x009002d0 ?Reset@AoResetIndex@exe_ao@@QAEXXZ size=27
// RELOC: 0xe REL32 _FUN_005bf2b0
void AoResetIndex::Reset() {
    *(s32*)((char*)this + 0x4) = 0;
    ((AoResetHelper*)((char*)this + 0x0c))->Clear();
    *(s32*)((char*)this + 0x18) = -1;
}

struct AoF2E0 { void Run(void* p); };
struct AoNoop { void Noop(); };

#define AO_FLUSH_DEF(NAME)                                                      \
struct NAME { void Flush(); };                                                  \
void NAME::Flush() {                                                            \
    ((AoF2E0*)this)->Run(&g_Alloc);                                             \
    ((AoNoop*)this)->Noop();                                                    \
}

AO_FLUSH_DEF(AoFlushA);
AO_FLUSH_DEF(AoFlushB);
#undef AO_FLUSH_DEF

// FUNCTION: SpinTires.exe 0x00904280 ?Flush@AoFlushA@exe_ao@@QAEXXZ size=21
// RELOC: 0x2 DIR32 _g_Alloc
// RELOC: 0x9 REL32 @FUN_005bf2e0@4
// RELOC: 0x11 REL32 @FUN_005bed80@4
// FUNCTION: SpinTires.exe 0x009111a0 ?Flush@AoFlushB@exe_ao@@QAEXXZ size=21
// RELOC: 0x2 DIR32 _g_Alloc
// RELOC: 0x9 REL32 @FUN_005bf2e0@4
// RELOC: 0x11 REL32 @FUN_005bed80@4

// --- second pass: tagged lookup family (FUN_00900f50) ---
struct AoF50Out { u32 m_0; u32 m_index; };
DECOMP_SIZE_ASSERT(AoF50Out, 8);
struct AoF50 { void Get(AoF50Out* out, s32 payload, s32 tag); };
struct AoRefObj { u8 m_pad[0x08]; s32 m_refs; };
DECOMP_OFFSET_ASSERT(AoRefObj, m_refs, 0x08);
struct AoF50Base {
    u8 m_pad[0x10];
    u8* m_table;
    void Insert(s32 key, AoRefObj* obj);
    void SetInt(s32 key, s32 v);
    void SetFloat(s32 key, float v);
};
DECOMP_OFFSET_ASSERT(AoF50Base, m_table, 0x10);

// FUNCTION: SpinTires.exe 0x00901000 ?Insert@AoF50Base@exe_ao@@QAEXHPAUAoRefObj@2@@Z size=59
// RELOC: 0x21 REL32 @FUN_00900f50@12
void AoF50Base::Insert(s32 key, AoRefObj* obj) {
    if (obj) ++obj->m_refs;
    AoF50Out out;
    ((AoF50*)this)->Get(&out, (s32)obj, 6);
    *(AoRefObj**)((char*)m_table + out.m_index * 16 + 8) = obj;
}

extern "C" s32 __cdecl FUN_005a3b70(s32 v);

// FUNCTION: SpinTires.exe 0x009010d0 ?SetInt@AoF50Base@exe_ao@@QAEXHH@Z size=67
// RELOC: 0x15 REL32 @FUN_00900f50@12
// RELOC: 0x23 REL32 _FUN_005a3b70
void AoF50Base::SetInt(s32 key, s32 v) {
    AoF50Out out;
    ((AoF50*)this)->Get(&out, v, 5);
    s32 r = v ? FUN_005a3b70(v) : 0;
    *(s32*)((char*)m_table + out.m_index * 16 + 8) = r;
}

// FUNCTION: SpinTires.exe 0x00901120 ?SetFloat@AoF50Base@exe_ao@@QAEXHM@Z size=50
// RELOC: 0x15 REL32 @FUN_00900f50@12
void AoF50Base::SetFloat(s32 key, float v) {
    AoF50Out out;
    ((AoF50*)this)->Get(&out, key, 3);
    *(float*)((char*)m_table + out.m_index * 16 + 8) = v;
}

// --- second pass: tagged lookup family (FUN_00903490) ---
struct AoLookupOut { u32 m_0; u32 m_index; };
DECOMP_SIZE_ASSERT(AoLookupOut, 8);
struct AoLookup490 { void Get(AoLookupOut* out, s32 key, s32 tag); };

template <int Tag, typename Ret>
struct AoQuery490 {
    u8 m_pad[0x10];
    u32* m_table;                      // +0x10
    Ret Get(s32 key);
};

#define AO_QUERY490_DEF(NAME, TAG, RET)                                         \
RET AoQuery490<TAG, RET>::Get(s32 key) {                                        \
    AoLookupOut out;                                                            \
    ((AoLookup490*)this)->Get(&out, key, TAG);                                  \
    return *(RET*)((char*)m_table + out.m_index * 16 + 8);                      \
}

AO_QUERY490_DEF(0, 8, s32);
AO_QUERY490_DEF(1, 5, s32);
AO_QUERY490_DEF(2, 6, s32);
AO_QUERY490_DEF(3, 3, float);
#undef AO_QUERY490_DEF

// FUNCTION: SpinTires.exe 0x009036a0 ?Get@?$AoQuery490@$07H@exe_ao@@QAEHH@Z size=46
// RELOC: 0x15 REL32 @FUN_00903490@12
// FUNCTION: SpinTires.exe 0x009036d0 ?Get@?$AoQuery490@$04H@exe_ao@@QAEHH@Z size=46
// RELOC: 0x15 REL32 @FUN_00903490@12
// FUNCTION: SpinTires.exe 0x00903750 ?Get@?$AoQuery490@$05H@exe_ao@@QAEHH@Z size=46
// RELOC: 0x15 REL32 @FUN_00903490@12
// FUNCTION: SpinTires.exe 0x009037c0 ?Get@?$AoQuery490@$02M@exe_ao@@QAEMH@Z size=46
// RELOC: 0x15 REL32 @FUN_00903490@12

// --- second pass: capacity-growth check family ---
extern "C" s32 __cdecl FUN_005973d0(void* buf, void* vec, s32 want, s32 init);
struct AoGrowCheckBase { s32 m_0; s32 m_count; u32 m_cap; };
DECOMP_OFFSET_ASSERT(AoGrowCheckBase, m_cap, 0x08);

#define AO_GROW_CHECK_BUF(NAME, INIT)                                           \
struct NAME : AoGrowCheckBase { s32 Check(void* buf, s32 n); };                 \
s32 NAME::Check(void* buf, s32 n) {                                             \
    s32 cap = (s32)(m_cap & 0x3fffffff);                                        \
    if (cap < n) {                                                              \
        s32 want = (n < cap * 2) ? cap * 2 : n;                                 \
        return FUN_005973d0(buf, this, want, INIT);                             \
    }                                                                           \
    return 0;                                                                   \
}

#define AO_GROW_CHECK_STATIC(NAME, INIT, BUF)                                   \
struct NAME : AoGrowCheckBase { s32 Check(s32 n); };                            \
s32 NAME::Check(s32 n) {                                                        \
    s32 cap = (s32)(m_cap & 0x3fffffff);                                        \
    if (cap < n) {                                                              \
        s32 want = (n < cap * 2) ? cap * 2 : n;                                 \
        return FUN_005973d0(BUF, this, want, INIT);                             \
    }                                                                           \
    return 0;                                                                   \
}

AO_GROW_CHECK_BUF(AoGrowChk8A, 8);
AO_GROW_CHECK_BUF(AoGrowChk16, 16);
AO_GROW_CHECK_BUF(AoGrowChk12, 12);
AO_GROW_CHECK_BUF(AoGrowChk24A, 24);
AO_GROW_CHECK_STATIC(AoGrowChk24B, 24, &g_Alloc2);
AO_GROW_CHECK_BUF(AoGrowChk8B, 8);
AO_GROW_CHECK_BUF(AoGrowChk8C, 8);
#undef AO_GROW_CHECK_BUF
#undef AO_GROW_CHECK_STATIC

// --- second pass: reserve-with-count-update family ---
#define AO_RESERVE_BUF_DEF(NAME, INIT)                                          \
struct NAME : AoGrowCheckBase { void Reserve(void* buf, s32 n); };              \
void NAME::Reserve(void* buf, s32 n) {                                          \
    s32 cap = (s32)(m_cap & 0x3fffffff);                                        \
    if (cap < n) {                                                              \
        s32 want = (n < cap * 2) ? cap * 2 : n;                                 \
        FUN_005973d0(buf, this, want, INIT);                                    \
    }                                                                           \
    m_count = n;                                                                \
}

#define AO_RESERVE_STATIC_DEF(NAME, INIT, BUF)                                  \
struct NAME : AoGrowCheckBase { void Reserve(s32 n); };                         \
void NAME::Reserve(s32 n) {                                                     \
    s32 cap = (s32)(m_cap & 0x3fffffff);                                        \
    if (cap < n) {                                                              \
        s32 want = (n < cap * 2) ? cap * 2 : n;                                 \
        FUN_005973d0(BUF, this, want, INIT);                                    \
    }                                                                           \
    m_count = n;                                                                \
}

AO_RESERVE_BUF_DEF(AoReserveBufA, 16);
AO_RESERVE_STATIC_DEF(AoReserveStaticA, 16, &g_Alloc);
#undef AO_RESERVE_BUF_DEF
#undef AO_RESERVE_STATIC_DEF

struct AoReserveEmbedded {
    u8 m_pad0[0x10];
    s32 m_10;
    u8 m_pad[0x08];
    AoGrowCheckBase m_vec;             // +0x1c
    void Reserve(s32 n);
};
DECOMP_OFFSET_ASSERT(AoReserveEmbedded, m_10, 0x10);
DECOMP_OFFSET_ASSERT(AoReserveEmbedded, m_vec, 0x1c);

// FUNCTION: SpinTires.exe 0x00913810 ?Reserve@AoReserveEmbedded@exe_ao@@QAEXH@Z size=57
// RELOC: 0x25 DIR32 _g_Alloc
// RELOC: 0x2a REL32 _FUN_005973d0
void AoReserveEmbedded::Reserve(s32 n) {
    AoGrowCheckBase* vec = &m_vec;
    m_10 = n;
    s32 cap = (s32)(vec->m_cap & 0x3fffffff);
    if (cap < n) {
        s32 want = (n < cap * 2) ? cap * 2 : n;
        FUN_005973d0(&g_Alloc, vec, want, 16);
    }
    vec->m_count = n;
}

#define AO_RESERVE_DIRECT_BUF(NAME)                                             \
struct NAME : AoGrowCheckBase { s32 Reserve(void* buf, s32 n); };               \
s32 NAME::Reserve(void* buf, s32 n) {                                           \
    if ((s32)(m_cap & 0x3fffffff) < n) return FUN_005973d0(buf, this, n, 4);    \
    return 0;                                                                   \
}

#define AO_RESERVE_DIRECT_STATIC(NAME)                                          \
struct NAME : AoGrowCheckBase { s32 Reserve(s32 n); };                          \
s32 NAME::Reserve(s32 n) {                                                      \
    if ((s32)(m_cap & 0x3fffffff) < n) return FUN_005973d0(&g_Alloc, this, n, 4); \
    return 0;                                                                   \
}

AO_RESERVE_DIRECT_BUF(AoReserveDirectA);
AO_RESERVE_DIRECT_STATIC(AoReserveDirectB);
#undef AO_RESERVE_DIRECT_BUF
#undef AO_RESERVE_DIRECT_STATIC

// FUNCTION: SpinTires.exe 0x009136c0 ?Reserve@AoReserveBufA@exe_ao@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
// FUNCTION: SpinTires.exe 0x00913770 ?Reserve@AoReserveStaticA@exe_ao@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_Alloc
// RELOC: 0x26 REL32 _FUN_005973d0
// FUNCTION: SpinTires.exe 0x0091f5e0 ?Reserve@AoReserveDirectA@exe_ao@@QAEHPAXH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
// FUNCTION: SpinTires.exe 0x0091fab0 ?Reserve@AoReserveDirectB@exe_ao@@QAEHH@Z size=42
// RELOC: 0x16 DIR32 _g_Alloc
// RELOC: 0x1b REL32 _FUN_005973d0

// FUNCTION: SpinTires.exe 0x00913590 ?Check@AoGrowChk8A@exe_ao@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
// FUNCTION: SpinTires.exe 0x00913640 ?Check@AoGrowChk16@exe_ao@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
// FUNCTION: SpinTires.exe 0x0091f160 ?Check@AoGrowChk12@exe_ao@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
// FUNCTION: SpinTires.exe 0x0090bd30 ?Check@AoGrowChk24A@exe_ao@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
// FUNCTION: SpinTires.exe 0x0090bdc0 ?Check@AoGrowChk24B@exe_ao@@QAEHH@Z size=49
// RELOC: 0x1d DIR32 _g_Alloc2
// RELOC: 0x22 REL32 _FUN_005973d0
// FUNCTION: SpinTires.exe 0x00911010 ?Check@AoGrowChk8B@exe_ao@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
// FUNCTION: SpinTires.exe 0x009110e0 ?Check@AoGrowChk8C@exe_ao@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0

// --- second pass: compact standard-ABI leaves (second batch) ---
struct AoCopyElem12 {
    u32 m_0; u32 m_4; u32 m_8; u32 m_c; u32 m_10; u32 m_14;
};
DECOMP_SIZE_ASSERT(AoCopyElem12, 24);
struct AoCopyOut4 { u32 m_0; u32 m_4; u32 m_8; u32 m_c; };
struct AoCopyView {
    u8 m_pad[0x28];
    AoCopyElem12* m_table;             // +0x28
    void Copy(const AoCopyElem12* e, AoCopyOut4* out);
};
DECOMP_OFFSET_ASSERT(AoCopyView, m_table, 0x28);

// FUNCTION: SpinTires.exe 0x00900940 ?Copy@AoCopyView@exe_ao@@QAEXPBUAoCopyElem12@2@PAUAoCopyOut4@2@@Z size=41
void AoCopyView::Copy(const AoCopyElem12* e, AoCopyOut4* out) {
    const AoCopyElem12* r = &m_table[e->m_0 * 3];
    out->m_0 = r->m_0;
    out->m_4 = (u32)this;
    out->m_8 = r->m_10;
    out->m_c = r->m_14;
}

struct AoContainsKey { u32 m_key; };
struct AoContainsRec { u32 m_pad; AoContainsKey* m_obj; };
struct AoContainsList { u8 m_pad[0x0c]; AoContainsRec* m_recs; s32 m_count; };
DECOMP_OFFSET_ASSERT(AoContainsList, m_recs, 0x0c);
DECOMP_OFFSET_ASSERT(AoContainsList, m_count, 0x10);
struct AoContainsHolder { u8 m_pad[0x0c]; AoContainsList* m_list; bool Contains(const AoContainsKey* key); };
DECOMP_OFFSET_ASSERT(AoContainsHolder, m_list, 0x0c);

// FUNCTION: SpinTires.exe 0x00902810 ?Contains@AoContainsHolder@exe_ao@@QAE_NPBUAoContainsKey@2@@Z size=51
bool AoContainsHolder::Contains(const AoContainsKey* key) {
    AoContainsList* list = m_list;
    s32 n = list->m_count;
    AoContainsRec* recs = list->m_recs;
    u32 k = key->m_key;
    for (s32 i = 0; i < n; ++i) {
        if (recs[i].m_obj->m_key == k) return true;
    }
    return false;
}

struct AoAlignBuf { u8* m_ptr; };

// FUNCTION: SpinTires.exe 0x0090a3f0 _AlignAdvance size=44
extern "C" void __cdecl AlignAdvance(int offset, AoAlignBuf* buf) {
    u8* base = buf->m_ptr;
    u8* s = base + offset;
    int n = 0;
    while (s[n]) ++n;
    ++n;
    while (n & 3) ++n;
    buf->m_ptr = base + n;
}

struct AoFlagsPair { u8 m_pad[0x0c]; u8 m_c; u8 m_d; };
DECOMP_OFFSET_ASSERT(AoFlagsPair, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(AoFlagsPair, m_d, 0x0d);

// FUNCTION: SpinTires.exe 0x00904dc0 _FUN_00904dc0@8 size=41
extern "C" bool __stdcall FUN_00904dc0(const AoFlagsPair* a, const AoFlagsPair* b) {
    return a->m_c == b->m_c && (a->m_d == b->m_d || a->m_c == 0x18);
}

struct AoVtReset5 {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual s32 V5(s32 a, s32 b);
};
struct AoVtResetObj : AoVtReset5 {
    s32 m_4;
    s32 m_8;
    s32 m_c;
    void Run(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(AoVtResetObj, m_8, 0x08);
DECOMP_OFFSET_ASSERT(AoVtResetObj, m_c, 0x0c);

// FUNCTION: SpinTires.exe 0x009103c0 ?Run@AoVtResetObj@exe_ao@@QAEXHH@Z size=38
void AoVtResetObj::Run(s32 a, s32 b) {
    if (V5(b, a) != 0) {
        m_8 = 0;
        m_c = 0;
    }
}

struct AoChainObj {
    virtual AoChainObj* C0();
    virtual AoChainObj* C1();
    virtual AoChainObj* C2();
    virtual void C3(AoChainObj* p);
};
struct AoChainSrc { AoChainObj* m_ptr; };
struct AoChainThis { AoChainObj* m_ptr; void Run(AoChainSrc* src); };

// FUNCTION: SpinTires.exe 0x0090c550 ?Run@AoChainThis@exe_ao@@QAEXPAUAoChainSrc@2@@Z size=39
void AoChainThis::Run(AoChainSrc* src) {
    AoChainObj* p1 = src->m_ptr->C2();
    AoChainObj* p2 = p1->C2();
    m_ptr->C3(p2);
}

struct AoTailVt {
    virtual void T0(); virtual void T1(); virtual void T2(); virtual void T3();
    virtual void T4(); virtual void T5(); virtual void T6();
};
struct AoTailHolder {
    u8 m_pad[0x0c];
    AoTailVt* m_inner;
    void Dispatch();
};
DECOMP_OFFSET_ASSERT(AoTailHolder, m_inner, 0x0c);

// FUNCTION: SpinTires.exe 0x00902650 ?Dispatch@AoTailHolder@exe_ao@@QAEXXZ size=10
void AoTailHolder::Dispatch() {
    m_inner->T6();
}

// --- second pass: allocator helper wrappers ---
struct AoF070 { void Call(void* g, s32 a, s32 b); };

#define AO_F070_DEF(NAME)                                                       \
struct NAME {                                                                   \
    void Call(s32 a, s32 b);                                                    \
};                                                                              \
void NAME::Call(s32 a, s32 b) {                                                 \
    ((AoF070*)this)->Call(&g_Alloc, a, b);                                      \
}

AO_F070_DEF(AoF070A);
AO_F070_DEF(AoF070B);
AO_F070_DEF(AoF070C);
#undef AO_F070_DEF

// FUNCTION: SpinTires.exe 0x009042a0 ?Call@AoF070A@exe_ao@@QAEXHH@Z size=23
// RELOC: 0xb DIR32 _g_Alloc
// RELOC: 0x10 REL32 @FUN_005bf070@12

// FUNCTION: SpinTires.exe 0x009042e0 ?Call@AoF070B@exe_ao@@QAEXHH@Z size=23
// RELOC: 0xb DIR32 _g_Alloc
// RELOC: 0x10 REL32 @FUN_005bf070@12

// FUNCTION: SpinTires.exe 0x0091f400 ?Call@AoF070C@exe_ao@@QAEXHH@Z size=23
// RELOC: 0xb DIR32 _g_Alloc
// RELOC: 0x10 REL32 @FUN_005bf070@12

extern "C" void __stdcall FUN_005bfc20(void* g, s32 n);
struct AoF070D { void Call(s32 n); };

// FUNCTION: SpinTires.exe 0x0091f420 ?Call@AoF070D@exe_ao@@QAEXH@Z size=18
// RELOC: 0x6 DIR32 _g_Alloc
// RELOC: 0xb REL32 _FUN_005bfc20
void AoF070D::Call(s32 n) {
    FUN_005bfc20(&g_Alloc, n);
}

// --- second pass: zero-slot push and index-walk families ---
template <int InitCap, int Stride>
struct AoVecPushZero {
    void* m_data;
    s32 m_count;
    u32 m_cap;
    void* PushZero(void* buf);
};

#define AO_PUSH_ZERO_DEF(INIT, STRIDE)                                          \
void* AoVecPushZero<INIT, STRIDE>::PushZero(void* buf) {                        \
    if (m_count == (s32)(m_cap & 0x3fffffff)) {                                 \
        FUN_00597460(buf, this, INIT);                                          \
    }                                                                           \
    u32* slot = (u32*)((char*)m_data + m_count * (STRIDE));                     \
    if (slot) { *slot = 0; }                                                    \
    s32 idx = m_count;                                                          \
    ++m_count;                                                                  \
    return (char*)m_data + idx * (STRIDE);                                      \
}

AO_PUSH_ZERO_DEF(16, 16);
// FUNCTION: SpinTires.exe 0x009005e0 ?PushZero@?$AoVecPushZero@$0BA@$0BA@@exe_ao@@QAEPAXPAX@Z size=66
// RELOC: 0x19 REL32 _FUN_00597460

AO_PUSH_ZERO_DEF(8, 8);
// FUNCTION: SpinTires.exe 0x00900670 ?PushZero@?$AoVecPushZero@$07$07@exe_ao@@QAEPAXPAX@Z size=66
// RELOC: 0x19 REL32 _FUN_00597460

#undef AO_PUSH_ZERO_DEF

#define AO_WALK_IDX_DEF(NAME)                                                   \
struct NAME {                                                                   \
    AoIdxRec8* m_data;                 /* +0x00 */                              \
    s32 m_count;                       /* +0x04 */                              \
    u32 m_cap;                         /* +0x08 */                              \
    u8 m_pad0c[0x0c];                  /* +0x0c..+0x17 */                       \
    s32 m_index;                       /* +0x18 */                              \
    s32 Next();                                                                 \
};                                                                              \
s32 NAME::Next() {                                                              \
    s32 idx = m_index;                                                          \
    if (idx != -1) {                                                            \
        m_index = m_data[idx].m_4;                                              \
        return idx;                                                             \
    }                                                                           \
    idx = m_count;                                                              \
    if (m_count == (s32)(m_cap & 0x3fffffff)) {                                 \
        FUN_00597460(&g_Alloc, this, 8);                                        \
    }                                                                           \
    ++m_count;                                                                  \
    return idx;                                                                 \
}

AO_WALK_IDX_DEF(AoWalkIdx);
AO_WALK_IDX_DEF(AoWalkIdx2);
DECOMP_OFFSET_ASSERT(AoWalkIdx, m_index, 0x18);
#undef AO_WALK_IDX_DEF

// FUNCTION: SpinTires.exe 0x00902290 ?Next@AoWalkIdx@exe_ao@@QAEHXZ size=62
// RELOC: 0x2a DIR32 _g_Alloc
// RELOC: 0x2f REL32 _FUN_00597460

// FUNCTION: SpinTires.exe 0x009022d0 ?Next@AoWalkIdx2@exe_ao@@QAEHXZ size=62
// RELOC: 0x2a DIR32 _g_Alloc
// RELOC: 0x2f REL32 _FUN_00597460

// --- second pass: N-dword record push-back family ---
struct AoRec4 { u32 m_0; u32 m_4; u32 m_8; u32 m_c; };
struct AoTriple3 { u32 m_0; u32 m_4; u32 m_8; };

#define AO_PUSH_REC_COPY4(D, S)                                                 \
    ((D)->m_0 = (S)->m_0, (D)->m_4 = (S)->m_4,                                 \
     (D)->m_8 = (S)->m_8, (D)->m_c = (S)->m_c)

#define AO_PUSH_REC_COPY3(D, S)                                                 \
    ((D)->m_0 = (S)->m_0, (D)->m_4 = (S)->m_4, (D)->m_8 = (S)->m_8)

#define AO_PUSH_REC_STATIC(NAME, REC, COPY, INIT, BUF, COND)                    \
struct NAME {                                                                   \
    void* m_data;                                                               \
    s32 m_count;                                                                \
    u32 m_cap;                                                                  \
    void Push(const REC* src);                                                  \
};                                                                              \
void NAME::Push(const REC* src) {                                               \
    if (m_count == (s32)(m_cap & 0x3fffffff)) {                                 \
        FUN_00597460(BUF, this, INIT);                                          \
    }                                                                           \
    REC* slot = (REC*)((char*)m_data + m_count * sizeof(REC));                  \
    COND { COPY(slot, src); }                                                   \
    ++m_count;                                                                  \
}

#define AO_PUSH_REC_DYN(NAME, REC, COPY, INIT, COND)                            \
struct NAME {                                                                   \
    void* m_data;                                                               \
    s32 m_count;                                                                \
    u32 m_cap;                                                                  \
    void Push(void* buf, const REC* src);                                       \
};                                                                              \
void NAME::Push(void* buf, const REC* src) {                                    \
    if (m_count == (s32)(m_cap & 0x3fffffff)) {                                 \
        FUN_00597460(buf, this, INIT);                                          \
    }                                                                           \
    REC* slot = (REC*)((char*)m_data + m_count * sizeof(REC));                  \
    COND { COPY(slot, src); }                                                   \
    ++m_count;                                                                  \
}

AO_PUSH_REC_DYN(AoPushRec4A, AoRec4, AO_PUSH_REC_COPY4, 16, );
AO_PUSH_REC_STATIC(AoPushRec4B, AoRec4, AO_PUSH_REC_COPY4, 16, &g_Alloc, );
AO_PUSH_REC_DYN(AoPushRec4C, AoRec4, AO_PUSH_REC_COPY4, 16, if (slot));
AO_PUSH_REC_STATIC(AoPushRec4D, AoRec4, AO_PUSH_REC_COPY4, 16, &g_Alloc2, if (slot));
AO_PUSH_REC_DYN(AoPushRec3A, AoTriple3, AO_PUSH_REC_COPY3, 12, if (slot));
AO_PUSH_REC_STATIC(AoPushRec3B, AoTriple3, AO_PUSH_REC_COPY3, 12, &g_Alloc, if (slot));

#undef AO_PUSH_REC_COPY4
#undef AO_PUSH_REC_COPY3
#undef AO_PUSH_REC_STATIC
#undef AO_PUSH_REC_DYN

// FUNCTION: SpinTires.exe 0x009069c0 ?Push@AoPushRec4A@exe_ao@@QAEXPAXPBUAoRec4@2@@Z size=73
// RELOC: 0x19 REL32 _FUN_00597460

// FUNCTION: SpinTires.exe 0x00906bd0 ?Push@AoPushRec4B@exe_ao@@QAEXPBUAoRec4@2@@Z size=73
// RELOC: 0x14 DIR32 _g_Alloc
// RELOC: 0x19 REL32 _FUN_00597460

// FUNCTION: SpinTires.exe 0x00906d10 ?Push@AoPushRec4C@exe_ao@@QAEXPAXPBUAoRec4@2@@Z size=75
// RELOC: 0x19 REL32 _FUN_00597460

// FUNCTION: SpinTires.exe 0x00906e50 ?Push@AoPushRec4D@exe_ao@@QAEXPBUAoRec4@2@@Z size=75
// RELOC: 0x14 DIR32 _g_Alloc2
// RELOC: 0x19 REL32 _FUN_00597460

// FUNCTION: SpinTires.exe 0x00904a30 ?Push@AoPushRec3A@exe_ao@@QAEXPAXPBUAoTriple3@2@@Z size=74
// RELOC: 0x19 REL32 _FUN_00597460

// FUNCTION: SpinTires.exe 0x00904ac0 ?Push@AoPushRec3B@exe_ao@@QAEXPBUAoTriple3@2@@Z size=74
// RELOC: 0x14 DIR32 _g_Alloc
// RELOC: 0x19 REL32 _FUN_00597460

// --- second pass: embedded vector push-back family ---
struct AoVecInner {
    AoIdxRec8* m_data;                 // +0
    s32 m_count;                       // +4
    u32 m_cap;                         // +8
};
template <int VecOff, void* Buf>
struct AoVecAt2 {
    u8 m_pad[VecOff];
    AoVecInner m_vec;                  // +VecOff
    void Push2(u32 a, u32 b);
};

#define AO_VEC_AT2_DEF(OFF, BUF)                                                \
void AoVecAt2<OFF, BUF>::Push2(u32 a, u32 b) {                                  \
    AoVecInner& vec = m_vec;                                                    \
    if (vec.m_count == (s32)(vec.m_cap & 0x3fffffff)) {                         \
        FUN_00597460(BUF, &vec, 8);                                             \
    }                                                                           \
    AoIdxRec8* slot = vec.m_data + vec.m_count;                                 \
    ++vec.m_count;                                                              \
    slot->m_0 = a;                                                              \
    slot->m_4 = b;                                                              \
}

AO_VEC_AT2_DEF(0x0c, &g_Alloc2);
// FUNCTION: SpinTires.exe 0x0090f820 ?Push2@?$AoVecAt2@$0M@$1?g_Alloc2@exe_ao@@3UAllocBase@2@A@exe_ao@@QAEXII@Z size=62
// RELOC: 0x15 DIR32 _g_Alloc2
// RELOC: 0x1a REL32 _FUN_00597460

AO_VEC_AT2_DEF(0x4c, &g_Alloc);
// FUNCTION: SpinTires.exe 0x00910a30 ?Push2@?$AoVecAt2@$0EM@$1?g_Alloc@exe_ao@@3UAllocBase@2@A@exe_ao@@QAEXII@Z size=62
// RELOC: 0x15 DIR32 _g_Alloc
// RELOC: 0x1a REL32 _FUN_00597460

AO_VEC_AT2_DEF(0x58, &g_Alloc);
// FUNCTION: SpinTires.exe 0x00910a70 ?Push2@?$AoVecAt2@$0FI@$1?g_Alloc@exe_ao@@3UAllocBase@2@A@exe_ao@@QAEXII@Z size=62
// RELOC: 0x15 DIR32 _g_Alloc
// RELOC: 0x1a REL32 _FUN_00597460

#undef AO_VEC_AT2_DEF

struct AoVecPushPairChecked {
    void* m_data;
    s32 m_count;
    u32 m_cap;
    void PushPair(void* buf, const AoIdxRec8* src);
};
DECOMP_OFFSET_ASSERT(AoVecPushPairChecked, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x0091fae0 ?PushPair@AoVecPushPairChecked@exe_ao@@QAEXPAXPBUAoIdxRec8@2@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
void AoVecPushPairChecked::PushPair(void* buf, const AoIdxRec8* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460(buf, this, 8);
    }
    AoIdxRec8* slot = (AoIdxRec8*)((char*)m_data + m_count * 8);
    if (slot) {
        slot->m_0 = src->m_0;
        slot->m_4 = src->m_4;
    }
    ++m_count;
}

struct AoVecPushPairChecked2 {
    void* m_data;
    s32 m_count;
    u32 m_cap;
    void PushPair(const AoIdxRec8* src);
};

// FUNCTION: SpinTires.exe 0x0091fdd0 ?PushPair@AoVecPushPairChecked2@exe_ao@@QAEXPBUAoIdxRec8@2@@Z size=65
// RELOC: 0x14 DIR32 _g_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
void AoVecPushPairChecked2::PushPair(const AoIdxRec8* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460(&g_Alloc, this, 8);
    }
    AoIdxRec8* slot = (AoIdxRec8*)((char*)m_data + m_count * 8);
    if (slot) {
        slot->m_0 = src->m_0;
        slot->m_4 = src->m_4;
    }
    ++m_count;
}

// --- second pass: vector slot-growth family ---

template <void* Buf, int InitCap, int Stride>
struct AoVecGrowSlot {
    void* m_data;                  // +0x00
    s32 m_count;                   // +0x04
    u32 m_cap;                     // +0x08
    void* PushSlot();
};

// --- third pass: additional instantiations of verified template shapes ---

struct AoGrowCheck4 : AoGrowCheckBase { s32 Check(s32 n); };

// FUNCTION: SpinTires.exe 0x00900000 ?Check@AoGrowCheck4@exe_ao@@QAEHH@Z size=49
// RELOC: 0x1d DIR32 _g_Alloc2
// RELOC: 0x22 REL32 _FUN_005973d0
s32 AoGrowCheck4::Check(s32 n) {
    s32 cap = (s32)(m_cap & 0x3fffffff);
    if (cap < n) {
        s32 want = (n < cap * 2) ? cap * 2 : n;
        return FUN_005973d0(&g_Alloc2, this, want, 4);
    }
    return 0;
}

struct AoRec24 {
    u32 m_0, m_4, m_8, m_c, m_10, m_14;
};
DECOMP_SIZE_ASSERT(AoRec24, 24);

#define AO_PUSH_REC24_INIT(NAME, BUF)                                           \
struct NAME {                                                                   \
    u8* m_data;                                                                 \
    s32 m_count;                                                                \
    u32 m_cap;                                                                  \
    AoRec24* Push(void* pool);                                                  \
};                                                                              \
AoRec24* NAME::Push(void* pool) {                                                \
    if (m_count == (s32)(m_cap & 0x3fffffff)) {                                 \
        FUN_00597460(pool, this, 24);                                           \
    }                                                                           \
    AoRec24* slot = (AoRec24*)(m_data + m_count * 24);                          \
    if (slot) {                                                                 \
        slot->m_c = 0;                                                          \
        slot->m_10 = 0;                                                         \
        slot->m_14 = 0x80000000;                                                \
    }                                                                           \
    return (AoRec24*)(m_data + m_count++ * 24);                                  \
}

// FUNCTION: SpinTires.exe 0x0090c000 ?Push@AoPush24InitA@exe_ao@@QAEPAUAoRec24@2@PAX@Z size=81
// RELOC: 0x19 REL32 _FUN_00597460
AO_PUSH_REC24_INIT(AoPush24InitA, pool);

#define AO_PUSH_REC24_INIT_STATIC(NAME, BUF)                                    \
struct NAME {                                                                   \
    u8* m_data;                                                                 \
    s32 m_count;                                                                \
    u32 m_cap;                                                                  \
    AoRec24* Push();                                                            \
};                                                                              \
AoRec24* NAME::Push() {                                                         \
    if (m_count == (s32)(m_cap & 0x3fffffff)) {                                 \
        FUN_00597460(BUF, this, 24);                                            \
    }                                                                           \
    AoRec24* slot = (AoRec24*)(m_data + m_count * 24);                          \
    if (slot) {                                                                 \
        slot->m_c = 0;                                                          \
        slot->m_10 = 0;                                                         \
        slot->m_14 = 0x80000000;                                                \
    }                                                                           \
    return (AoRec24*)(m_data + m_count++ * 24);                                  \
}

// FUNCTION: SpinTires.exe 0x0090c0c0 ?Push@AoPush24InitB@exe_ao@@QAEPAUAoRec24@2@XZ size=79
// RELOC: 0x19 REL32 _FUN_00597460
AO_PUSH_REC24_INIT_STATIC(AoPush24InitB, (void*)0x00c9d02c);

#undef AO_PUSH_REC24_INIT
#undef AO_PUSH_REC24_INIT_STATIC

// Push-back into an embedded vector at a fixed offset, with a literal pool
// address: the target passes the pool as an immediate rather than a DIR32.
#define AO_EMB_PUSH4(NAME, OFF, BUF)                                            \
struct NAME {                                                                   \
    u8 m_pad[OFF];                                                              \
    AoVecInner m_vec;                                                           \
    void Push(u32 a, u32 b, u32 c, u32 d);                                      \
};                                                                              \
DECOMP_OFFSET_ASSERT(NAME, m_vec, OFF);                                        \
void NAME::Push(u32 a, u32 b, u32 c, u32 d) {                                   \
    AoVecInner& vec = m_vec;                                                    \
    if (vec.m_count == (s32)(vec.m_cap & 0x3fffffff)) {                         \
        FUN_00597460((BUF), &vec, 16);                                          \
    }                                                                           \
    AoRec4* slot = (AoRec4*)((char*)vec.m_data + vec.m_count * 16);              \
    slot->m_0 = a;                                                              \
    slot->m_4 = b;                                                              \
    slot->m_8 = c;                                                              \
    slot->m_c = d;                                                              \
    ++vec.m_count;                                                              \
}

#define AO_EMB_PUSH2(NAME, OFF, BUF)                                            \
struct NAME {                                                                   \
    u8 m_pad[OFF];                                                              \
    AoVecInner m_vec;                                                           \
    void Push(u32 a, u32 b);                                                    \
};                                                                              \
DECOMP_OFFSET_ASSERT(NAME, m_vec, OFF);                                        \
void NAME::Push(u32 a, u32 b) {                                                 \
    AoVecInner& vec = m_vec;                                                    \
    if (vec.m_count == (s32)(vec.m_cap & 0x3fffffff)) {                         \
        FUN_00597460((BUF), &vec, 8);                                           \
    }                                                                           \
    AoIdxRec8* slot = vec.m_data + vec.m_count;                                 \
    slot->m_0 = a;                                                              \
    slot->m_4 = b;                                                              \
    ++vec.m_count;                                                              \
}

// Residue: target `push ebx; mov ebx,[esp+0xc]` preloads stack args into
// callee-saved registers before the grow call (register/schedule wall).
// FUNCTION: SpinTires.exe 0x00906da0 ?Push@AoEmbPush16@exe_ao@@QAEXIIII@Z size=81
// RELOC: 0x29 REL32 _FUN_00597460
AO_EMB_PUSH4(AoEmbPush16, 0x0c, (void*)0x00c9d034);

// Residue: target `push ebx; mov ebx,[esp+0xc]` preloads stack args before
// the grow call (register/schedule wall).
// FUNCTION: SpinTires.exe 0x00906e00 ?Push@AoEmbPush8@exe_ao@@QAEXII@Z size=65
// RELOC: 0x24 REL32 _FUN_00597460
AO_EMB_PUSH2(AoEmbPush8, 0x18, (void*)0x00c9d034);

#undef AO_EMB_PUSH4
#undef AO_EMB_PUSH2

struct AoPush24Copy {
    u8* m_data;
    s32 m_count;
    u32 m_cap;
    void Push(void* pool, const AoRec24* src);
};

// FUNCTION: SpinTires.exe 0x00900540 ?Push@AoPush24Copy@exe_ao@@QAEXPAXPBUAoRec24@2@@Z size=86
// RELOC: 0x19 REL32 _FUN_00597460
void AoPush24Copy::Push(void* pool, const AoRec24* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460(pool, this, 24);
    }
    AoRec24* slot = (AoRec24*)(m_data + m_count * 24);
    if (slot) {
        slot->m_0 = src->m_0;
        slot->m_8 = src->m_8;
        slot->m_c = src->m_c;
        slot->m_10 = src->m_10;
        slot->m_14 = src->m_14;
    }
    ++m_count;
}

struct AoEmbPush24Args {
    u8 m_pad[0x28];
    AoVecInner m_vec;
    void Push(u32 a, u32 b, u32 c);
};
DECOMP_OFFSET_ASSERT(AoEmbPush24Args, m_vec, 0x28);

// Residue: target `push ebx; mov ebx,[esp+0x20]` preloads stack args into
// callee-saved registers before the grow call (register/schedule wall).
// FUNCTION: SpinTires.exe 0x00900be0 ?Push@AoEmbPush24Args@exe_ao@@QAEXIII@Z size=103
// RELOC: 0x2e REL32 _FUN_00597460
void AoEmbPush24Args::Push(u32 a, u32 b, u32 c) {
    AoVecInner& vec = m_vec;
    if (vec.m_count == (s32)(vec.m_cap & 0x3fffffff)) {
        FUN_00597460(**(void***)((char*)this + 0x0c), &vec, 24);
    }
    AoRec24* slot = (AoRec24*)((char*)vec.m_data + vec.m_count * 24);
    if (slot) {
        slot->m_0 = a;
        slot->m_8 = 0;
        slot->m_c = 0;
        slot->m_10 = b;
        slot->m_14 = c;
    }
    ++vec.m_count;
}

struct AoListNode4 {
    u8 m_pad[0x04];
    AoListNode4* m_next;
};
struct AoListToVec {
    static void __cdecl Copy(AoListNode4* p, AoVecInner* vec);
};

// Residue: target `lea eax,[edx+ecx*0x4]; mov [eax],edi` vs base
// `mov [edx+ecx*0x4],edi` (register/schedule wall).
// FUNCTION: SpinTires.exe 0x009076b0 ?Copy@AoListToVec@exe_ao@@SAXPAUAoListNode4@2@PAUAoVecInner@2@@Z size=73
// RELOC: 0x2b REL32 _FUN_00597460
void __cdecl AoListToVec::Copy(AoListNode4* p, AoVecInner* vec) {
    vec->m_count = 0;
    for (; p; p = p->m_next) {
        if (vec->m_count == (s32)(vec->m_cap & 0x3fffffff)) {
            FUN_00597460((void*)0x00c9d034, vec, 4);
        }
        s32* slot = (s32*)vec->m_data + vec->m_count;
        *slot = (s32)p;
        ++vec->m_count;
    }
}

struct AoPushIfEmpty {
    s32 m_v;
    static void __cdecl Push(AoPushIfEmpty* item, s32 flag, char cond, s32 unused, AoVecInner* vec);
};

// Residue: target `lea eax,[edx+ecx*0x4]; mov [eax],edi` vs base
// `mov [edx+ecx*0x4],edi` (register/schedule wall).
// FUNCTION: SpinTires.exe 0x00907940 ?Push@AoPushIfEmpty@exe_ao@@SAXPAU12@HDHPAUAoVecInner@2@@Z size=67
// RELOC: 0x2c REL32 _FUN_00597460
void __cdecl AoPushIfEmpty::Push(AoPushIfEmpty* item, s32 flag, char cond, s32 unused, AoVecInner* vec) {
    if (cond != 0 && item->m_v == 0) {
        if (vec->m_count == (s32)(vec->m_cap & 0x3fffffff)) {
            FUN_00597460((void*)0x00c9d034, vec, 4);
        }
        s32* slot = (s32*)vec->m_data + vec->m_count;
        *slot = (s32)item;
        ++vec->m_count;
    }
}

struct AoSpanPairPush {
    u8 m_pad[0x40];
    s32 m_40;
    s32 m_44;
    s32 m_48;
    s32 m_4c;
    u8 m_pad50[0x18];
    AoVecInner m_vec;              // +0x68
    void Push();
};
DECOMP_OFFSET_ASSERT(AoSpanPairPush, m_vec, 0x68);

// FUNCTION: SpinTires.exe 0x00909b50 ?Push@AoSpanPairPush@exe_ao@@QAEXXZ size=71
// RELOC: 0x1d REL32 _FUN_00597460
void AoSpanPairPush::Push() {
    AoVecInner& vec = m_vec;
    if (vec.m_count == (s32)(vec.m_cap & 0x3fffffff)) {
        FUN_00597460((void*)0x00c9d034, &vec, 8);
    }
    AoIdxRec8* slot = vec.m_data + vec.m_count;
    int idx = vec.m_count;
    ++vec.m_count;
    slot->m_0 = m_44 - m_40;
    slot->m_4 = (m_48 - m_4c) - m_40;
}

// --- third pass: vtable-installing init/destructor family ---

struct AoRefRelease {
    virtual void Release(bool b);
};
struct AoRefItem {
    AoRefRelease* m_vtable;
    s32 m_pad;
    s32 m_refs;
};
DECOMP_OFFSET_ASSERT(AoRefItem, m_refs, 0x08);

struct AoReleaseArrayObj {
    u8 m_pad[0x0c];
    AoRefItem** m_items;       // +0x0c
    s32 m_count;               // +0x10
    void ReleaseAll();
};

// Residue: target `mov ecx,[eax+esi*0x4]` vs base `mov eax,[eax+esi*0x4]`
// (register/schedule wall).
// FUNCTION: SpinTires.exe 0x009019c0 ?ReleaseAll@AoReleaseArrayObj@exe_ao@@QAEXXZ size=46
void AoReleaseArrayObj::ReleaseAll() {
    for (s32 i = 0; i < m_count; ++i) {
        AoRefItem* p = m_items[i];
        if (p) {
            p->m_refs += -1;
            if (p->m_refs == 0) {
                AoRefRelease* vt = p->m_vtable;
                vt->Release(true);
            }
        }
    }
}

struct AoInitA60 : AoVecTidyE {
    void Reset();
};

// FUNCTION: SpinTires.exe 0x00901a60 ?Reset@AoInitA60@exe_ao@@QAEXXZ size=83
// RELOC: 0x5 DIR32 _g_Ao_VtC1813C
// RELOC: 0xa REL32 ?ReleaseAll@AoReleaseArrayObj@exe_ao@@QAEXXZ
// RELOC: 0x13 DIR32 _g_Ao_VtC17D5C
// RELOC: 0x4d DIR32 _g_Ao_VtC164FC
void AoInitA60::Reset() {
    m_vtable = &g_Ao_VtC1813C;
    ((AoReleaseArrayObj*)this)->ReleaseAll();
    m_vtable = &g_Ao_VtC17D5C;
    AoReleaseAlloc* alloc = m_holder->m_alloc;
    u32 len = m_lenFlags;
    m_count = 0;
    if (!(len & 0x80000000u)) {
        alloc->R4(m_data, (len & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_lenFlags = (s32)0x80000000;
    m_vtable = &g_Ao_VtC164FC;
}

struct AoInit8C0 : AoVecTidyC {
    void Reset();
};
extern "C" void __cdecl FUN_005a3b50(void* p);

// Residue: target `pop edi` after the final `_g_Ao_VtC164FC` store vs base
// `pop edi` before it (register/schedule wall).
// FUNCTION: SpinTires.exe 0x009018c0 ?Reset@AoInit8C0@exe_ao@@QAEXXZ size=108
// RELOC: 0xb DIR32 _g_Ao_VtC1809C
// RELOC: 0x19 REL32 _FUN_005a3b50
// RELOC: 0x2b DIR32 _g_Ao_VtC17C1C
// RELOC: 0x66 DIR32 _g_Ao_VtC164FC
void AoInit8C0::Reset() {
    m_vtable = &g_Ao_VtC1809C;
    for (s32 i = 0; i < m_count; ++i) {
        FUN_005a3b50(((void**)m_data)[i]);
    }
    m_vtable = &g_Ao_VtC17C1C;
    AoReleaseAlloc* alloc = m_holder->m_alloc;
    u32 len = m_lenFlags;
    m_count = 0;
    if (!(len & 0x80000000u)) {
        alloc->R4(m_data, (len & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_lenFlags = (s32)0x80000000;
    m_vtable = &g_Ao_VtC164FC;
}

struct AoInit760 : AoVecTidyC {
    void Reset();
};

// Residue: target `cmp dword ptr [eax+edi*0x4],0x0; lea eax,[eax+edi*0x4]`
// vs base `mov eax,[eax+edi*0x4]; test eax,eax` (register/schedule wall).
// FUNCTION: SpinTires.exe 0x00901760 ?Reset@AoInit760@exe_ao@@QAEXXZ size=121
// RELOC: 0xb DIR32 _g_Ao_VtC17FFC
// RELOC: 0x38 DIR32 _g_Ao_VtC17C1C
// RELOC: 0x73 DIR32 _g_Ao_VtC164FC
void AoInit760::Reset() {
    m_vtable = &g_Ao_VtC17FFC;
    for (s32 i = 0; i < m_count; ++i) {
        AoRefItem* p = ((AoRefItem**)m_data)[i];
        if (p) {
            p->m_refs += -1;
            if (p->m_refs == 0) {
                AoRefRelease* vt = p->m_vtable;
                vt->Release(true);
            }
        }
    }
    m_vtable = &g_Ao_VtC17C1C;
    AoReleaseAlloc* alloc = m_holder->m_alloc;
    u32 len = m_lenFlags;
    m_count = 0;
    if (!(len & 0x80000000u)) {
        alloc->R4(m_data, (len & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_lenFlags = (s32)0x80000000;
    m_vtable = &g_Ao_VtC164FC;
}

struct AoInit260 {
    u32* m_vtable;                     // +0x00
    u16 m_4, m_6;                      // +0x04
    u32 m_pad8;                        // +0x08
    AoAllocHolder* m_holder;           // +0x0c
    u32 m_pad10;                       // +0x10
    void* m_data1;                     // +0x14
    s32 m_count1;                      // +0x18
    u32 m_cap1;                        // +0x1c
    void* m_data2;                     // +0x20
    s32 m_count2;                      // +0x24
    u32 m_cap2;                        // +0x28
    void Init();
};
DECOMP_OFFSET_ASSERT(AoInit260, m_holder, 0x0c);
DECOMP_OFFSET_ASSERT(AoInit260, m_cap1, 0x1c);
DECOMP_OFFSET_ASSERT(AoInit260, m_cap2, 0x28);

// Residue: target `mov [esi+0x14],edi; mov [esi+0x1c],0x80000000` before
// reloading `[esi+0xc]`, base reloads first (register/schedule wall).
// FUNCTION: SpinTires.exe 0x00901260 ?Init@AoInit260@exe_ao@@QAEXXZ size=117
// RELOC: 0x8 DIR32 _g_Ao_VtC178F4
// RELOC: 0x6f DIR32 _g_Ao_VtC164FC
void AoInit260::Init() {
    AoAllocHolder* holder = m_holder;
    m_vtable = &g_Ao_VtC178F4;
    AoReleaseAlloc* alloc = holder->m_alloc;
    u32 len1 = m_cap1;
    m_count1 = 0;
    if (!(len1 & 0x80000000u)) {
        alloc->R4(m_data1, (len1 & 0x3fffffff) * 4);
    }
    m_data1 = 0;
    m_cap1 = 0x80000000;
    holder = m_holder;
    alloc = holder->m_alloc;
    u32 len2 = m_cap2;
    m_count2 = 0;
    if (!(len2 & 0x80000000u)) {
        alloc->R4(m_data2, (len2 & 0x3fffffff) * 8);
    }
    m_data2 = 0;
    m_cap2 = 0x80000000;
    m_vtable = &g_Ao_VtC164FC;
}

// --- third pass: virtual-source pair fetch + 16-byte vector push ---
struct AoPairOut {
    u32 m_0;
    u32 m_4;
};
struct AoPairScratch {
    u32 m_0;
    u32 m_4;
};
struct AoSourceVt {
    virtual void V0();
    virtual AoPairOut* GetPair(void* scratch);
};
struct AoSrcHolder {
    AoSourceVt* m_ptr;
};
struct AoVal16 {
    u32 m_0, m_4, m_8;
    u8 m_c, m_d;
};
DECOMP_SIZE_ASSERT(AoVal16, 16);

#define AO_VAL_PUSH_DEF(NAME, CFLAG)                                            \
struct NAME {                                                                   \
    u8* m_data;                                                                 \
    s32 m_count;                                                                \
    u32 m_cap;                                                                  \
    void Push(AoSrcHolder* h, u32 p3, s32 flag);                                \
};                                                                              \
void NAME::Push(AoSrcHolder* h, u32 p3, s32 flag) {                              \
    AoPairOut empty = { 0, 0 };                                                 \
    AoPairScratch scratch;                                                      \
    AoPairOut* out = h->m_ptr ? h->m_ptr->GetPair(&scratch) : &empty;            \
    u32 v0 = out->m_0;                                                          \
    u32 v1 = out->m_4;                                                          \
    if (v0 || v1) {                                                             \
        if (m_count == (s32)(m_cap & 0x3fffffff)) {                             \
            FUN_00597460((void*)0x00c9d02c, this, 16);                          \
        }                                                                       \
        AoVal16* slot = (AoVal16*)(m_data + m_count * 16);                      \
        int idx = m_count++;                                                    \
        slot->m_0 = v0;                                                         \
        slot->m_4 = v1;                                                         \
        slot->m_8 = p3;                                                         \
        slot->m_d = (flag != 0);                                                \
        slot->m_c = (CFLAG);                                                    \
    }                                                                           \
}

// Residue: target `setne dl` after the three slot stores vs base `setne dl`
// before them (register/schedule wall).
// FUNCTION: SpinTires.exe 0x0090f890 ?Push@AoValPushA@exe_ao@@QAEXPAUAoSrcHolder@2@IH@Z size=144
// RELOC: 0x57 REL32 _FUN_00597460
AO_VAL_PUSH_DEF(AoValPushA, 0);

// FUNCTION: SpinTires.exe 0x0090f920 ?Push@AoValPushB@exe_ao@@QAEXPAUAoSrcHolder@2@IH@Z size=144
// RELOC: 0x57 REL32 _FUN_00597460
AO_VAL_PUSH_DEF(AoValPushB, 1);

#undef AO_VAL_PUSH_DEF

// --- third pass: small thiscall forwarders and vtable-install destructors ---
struct AoFef80Callee {
    void* Call(void* a, void* b);
};

struct AoFwdA70 {
    u8 m_pad[0x18];
    AoFef80Callee* m_ptr;         // +0x18
    void* Call(void* a, void* b);
};
DECOMP_OFFSET_ASSERT(AoFwdA70, m_ptr, 0x18);

// FUNCTION: SpinTires.exe 0x00902a70 ?Call@AoFwdA70@exe_ao@@QAEPAXPAX0@Z size=25
// RELOC: 0xf REL32 @FUN_008fef80@12
void* AoFwdA70::Call(void* a, void* b) {
    m_ptr->Call(a, b);
    return a;
}

struct AoFwdB90 {
    u8 m_pad[0x0c];
    AoFwdA70* m_inner;            // +0x0c
    void* Call(void* a, void* b);
};
DECOMP_OFFSET_ASSERT(AoFwdB90, m_inner, 0x0c);

// FUNCTION: SpinTires.exe 0x00902b90 ?Call@AoFwdB90@exe_ao@@QAEPAXPAX0@Z size=28
// RELOC: 0x12 REL32 @FUN_008fef80@12
void* AoFwdB90::Call(void* a, void* b) {
    m_inner->m_ptr->Call(a, b);
    return a;
}

extern "C" u32 g_Ao_VtC1787C;   // 0x00c1787c
extern "C" u32 g_Ao_VtC17E84;   // 0x00c17e84
extern "C" void __fastcall FUN_00900dc0(void* self);
extern "C" void __fastcall FUN_00900cd0(void* self);
struct Ao953e0Callee {
    void Run();
};

struct AoDtor3D0 {
    u32* m_vtable;                // +0x00
    u8 m_pad[0x08];
    AoRefItem* m_item;            // +0x0c
    void Destroy();
};
DECOMP_OFFSET_ASSERT(AoDtor3D0, m_item, 0x0c);

// Residue: target `mov ecx,[esi+0xc]` vs base `mov eax,[esi+0xc]`
// (register/schedule wall).
// FUNCTION: SpinTires.exe 0x009023d0 ?Destroy@AoDtor3D0@exe_ao@@QAEXXZ size=50
// RELOC: 0x5 DIR32 _g_Ao_VtC1787C
// RELOC: 0xa REL32 @FUN_00900dc0@4
// RELOC: 0x2c DIR32 _g_Ao_VtC164FC
void AoDtor3D0::Destroy() {
    m_vtable = &g_Ao_VtC1787C;
    FUN_00900dc0(this);
    AoRefItem* p = m_item;
    if (p) {
        p->m_refs += -1;
        if (p->m_refs == 0) {
            p->m_vtable->Release(true);
        }
    }
    m_item = 0;
    m_vtable = &g_Ao_VtC164FC;
}

struct AoDtor310 {
    u32* m_vtable;                // +0x00
    u8 m_pad[0x0c];
    void* m_ptr10;                // +0x10
    u8 m_pad14[0x04];
    AoRefItem* m_item18;          // +0x18
    void Destroy();
};
DECOMP_OFFSET_ASSERT(AoDtor310, m_ptr10, 0x10);
DECOMP_OFFSET_ASSERT(AoDtor310, m_item18, 0x18);

// Residue: target `mov ecx,[esi+0x18]` vs base `mov eax,[esi+0x18]`, plus
// store order before `FUN_005953e0` (register/schedule wall).
// FUNCTION: SpinTires.exe 0x00902310 ?Destroy@AoDtor310@exe_ao@@QAEXXZ size=69
// RELOC: 0x5 DIR32 _g_Ao_VtC17E84
// RELOC: 0xa REL32 @FUN_00900cd0@4
// RELOC: 0x32 REL32 _FUN_005953e0
// RELOC: 0x3f DIR32 _g_Ao_VtC164FC
void AoDtor310::Destroy() {
    m_vtable = &g_Ao_VtC17E84;
    FUN_00900cd0(this);
    AoRefItem* p = m_item18;
    if (p) {
        p->m_refs += -1;
        if (p->m_refs == 0) {
            p->m_vtable->Release(true);
        }
    }
    m_item18 = 0;
    if (m_ptr10) {
        ((Ao953e0Callee*)m_ptr10)->Run();
    }
    m_ptr10 = 0;
    m_vtable = &g_Ao_VtC164FC;
}

// --- third pass: compact forwarders and pointer-array dispatch loops ---
struct AoFef890Callee {
    void* Call(void* a, void* b);
};
struct AoFwd0860Inner {
    u8 m_pad[0x08];
    AoFef890Callee* m_callee;     // +0x08
};
struct AoFwd0860 {
    u8 m_pad[0x0c];
    AoFwd0860Inner* m_inner;      // +0x0c
    void* Call(void* a, void* b);
};
DECOMP_OFFSET_ASSERT(AoFwd0860, m_inner, 0x0c);
DECOMP_OFFSET_ASSERT(AoFwd0860Inner, m_callee, 0x08);

// FUNCTION: SpinTires.exe 0x00900860 ?Call@AoFwd0860@exe_ao@@QAEPAXPAX0@Z size=28
// RELOC: 0x12 REL32 @FUN_008ff890@12
void* AoFwd0860::Call(void* a, void* b) {
    m_inner->m_callee->Call(a, b);
    return a;
}

struct AoFefE0Callee {
    void Run();
};
struct AoFwdB80Inner {
    u8 m_pad[0x18];
    AoFefE0Callee* m_callee;      // +0x18
};
struct AoFwdB80 {
    u8 m_pad[0x0c];
    AoFwdB80Inner* m_inner;       // +0x0c
    void Run();
};
DECOMP_OFFSET_ASSERT(AoFwdB80, m_inner, 0x0c);
DECOMP_OFFSET_ASSERT(AoFwdB80Inner, m_callee, 0x18);

// Residue: target `mov ecx,[ecx+0xc]` vs base `mov eax,[ecx+0xc]`
// (register/schedule wall).
// FUNCTION: SpinTires.exe 0x00902b80 ?Run@AoFwdB80@exe_ao@@QAEXXZ size=11
// RELOC: 0x7 REL32 @FUN_008fefe0@4
void AoFwdB80::Run() {
    m_inner->m_callee->Run();
}

struct AoBf130Callee {
    void* Call(s32 a, s32 b);
};
struct AoBfbf0Callee {
    void Run(void* p);
};

struct AoItemV6 {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual s32 V6();
};
struct AoDoA30 {
    u8 m_pad[0x70];
    void Run(AoItemV6* p);
};

// FUNCTION: SpinTires.exe 0x00902a30 ?Run@AoDoA30@exe_ao@@QAEXPAUAoItemV6@2@@Z size=41
// RELOC: 0x18 REL32 @FUN_005bf130@12
// RELOC: 0x20 REL32 @FUN_005bfbf0@4
void AoDoA30::Run(AoItemV6* p) {
    s32 r = p->V6();
    void* self = ((AoBf130Callee*)((char*)this + 0x70))->Call(r, 0);
    ((AoBfbf0Callee*)self)->Run(p);
}

struct AoDispatchVt2 {
    virtual void V0();
    virtual void V1();
    virtual void V2();
};
struct AoDispatchRec8 {
    s32 m_0;
    AoDispatchVt2* m_vtable;
};
struct AoCallAll2 {
    u8 m_pad[0x0c];
    AoDispatchRec8* m_recs;       // +0x0c
    s32 m_count;                  // +0x10
    u8 m_pad14[0x0c];
    s32 m_20;                     // +0x20
    void Run();
};
DECOMP_OFFSET_ASSERT(AoCallAll2, m_recs, 0x0c);
DECOMP_OFFSET_ASSERT(AoCallAll2, m_count, 0x10);
DECOMP_OFFSET_ASSERT(AoCallAll2, m_20, 0x20);

// FUNCTION: SpinTires.exe 0x00902950 ?Run@AoCallAll2@exe_ao@@QAEXXZ size=52
void AoCallAll2::Run() {
    for (s32 i = 0; i < m_count; ++i) {
        m_recs[i].m_vtable->V2();
    }
    m_20 = 0;
}

struct AoDispatchVt3 : AoDispatchVt2 {
    virtual void V3(s32 a);
};
struct AoCallAll3 {
    u8 m_pad[0x0c];
    AoDispatchRec8* m_recs;       // +0x0c
    s32 m_count;                  // +0x10
    void Run(s32 a);
};

// FUNCTION: SpinTires.exe 0x00902990 ?Run@AoCallAll3@exe_ao@@QAEXH@Z size=43
void AoCallAll3::Run(s32 a) {
    for (s32 i = 0; i < m_count; ++i) {
        ((AoDispatchVt3*)m_recs[i].m_vtable)->V3(a);
    }
}

// --- third pass: small swaps, tail virtual jump, and counted -1 scans ---
struct AoSwap3 {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    void Swap(AoSwap3* other);
};

// FUNCTION: SpinTires.exe 0x0090ab70 ?Swap@AoSwap3@exe_ao@@QAEXPAU12@@Z size=45
void AoSwap3::Swap(AoSwap3* other) {
    s32 a = m_0, b = m_4, c = m_8;
    m_0 = other->m_0;
    m_4 = other->m_4;
    m_8 = other->m_8;
    other->m_0 = a;
    other->m_4 = b;
    other->m_8 = c;
}

struct AoVtTail4 {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(u32 a, u32 b);
};
struct AoVtHolder4 : AoVtTail4 {
    void Call(u32 a, u32 b);
};

// FUNCTION: SpinTires.exe 0x0090abb0 ?Call@AoVtHolder4@exe_ao@@QAEXII@Z size=24
void AoVtHolder4::Call(u32 a, u32 b) {
    V4(a, b * 24);
}

struct AoIdxLookupCallee {
    s32 Call(u32 a, u32 b);
};
struct AoIdxLookup12 {
    s32* m_data;
    u32 m_pad04;
    s32 m_count;
    s32 Lookup(u32 a, u32 b, s32* out);
};
DECOMP_OFFSET_ASSERT(AoIdxLookup12, m_count, 0x08);

// FUNCTION: SpinTires.exe 0x0090aa30 ?Lookup@AoIdxLookup12@exe_ao@@QAEHIIPAH@Z size=55
// RELOC: 0x10 REL32 @FUN_008f4aa0@12
s32 AoIdxLookup12::Lookup(u32 a, u32 b, s32* out) {
    s32 idx = ((AoIdxLookupCallee*)this)->Call(a, b);
    if (idx <= m_count) {
        *out = m_data[idx * 3 + 2];
        return 0;
    }
    return 1;
}

struct AoMinusOne12 {
    s32* m_data;
    u32 m_pad04;
    s32 m_count;
    s32 Count() const;
};
DECOMP_OFFSET_ASSERT(AoMinusOne12, m_count, 0x08);

// Residue: target `xor eax,eax; test edx,edx` vs base `mov ecx,[ecx]; xor eax,eax`
// (register/schedule wall).
// FUNCTION: SpinTires.exe 0x0090a980 ?Count@AoMinusOne12@exe_ao@@QBEHXZ size=27
s32 AoMinusOne12::Count() const {
    s32 n = 0;
    s32 count = m_count;
    const s32* p = m_data;
    while (n <= count) {
        if (*p != -1) {
            break;
        }
        ++n;
        p += 3;
    }
    return n;
}

// --- third pass: refcounted slot replacement ---
#define AO_SLOT_SET_DEF(NAME)                                                   \
struct NAME {                                                                   \
    u8 m_pad[0x0c];                                                             \
    AoRefItem** m_slots;                                                        \
    void Set(u32 idx, AoRefItem* p);                                            \
};                                                                              \
DECOMP_OFFSET_ASSERT(NAME, m_slots, 0x0c);                                      \
void NAME::Set(u32 idx, AoRefItem* p) {                                         \
    if (p) {                                                                    \
        ++p->m_refs;                                                            \
    }                                                                           \
    AoRefItem** slot = &m_slots[idx];                                           \
    if (!*slot) {                                                               \
        *slot = p;                                                              \
        return;                                                                 \
    }                                                                           \
    AoRefItem* old = *slot;                                                     \
    old->m_refs += -1;                                                          \
    if (old->m_refs == 0) {                                                     \
        old->m_vtable->Release(true);                                           \
    }                                                                           \
    *slot = p;                                                                  \
}

// Residue: target keeps three unmerged `mov [reg+ebx*4], edi; pop; pop; pop; ret 8`
// tails (control-flow / tail-merge artifact).
// FUNCTION: SpinTires.exe 0x00901700 ?Set@AoSlotSetA@exe_ao@@QAEXIPAUAoRefItem@2@@Z size=84
AO_SLOT_SET_DEF(AoSlotSetA);
// FUNCTION: SpinTires.exe 0x00901a00 ?Set@AoSlotSetB@exe_ao@@QAEXIPAUAoRefItem@2@@Z size=84
AO_SLOT_SET_DEF(AoSlotSetB);

#undef AO_SLOT_SET_DEF

// --- third pass: small stdcall/thiscall forwarders and tagged lookups ---
struct AoB8120Callee {
    void* Call(void* a, void* b);
};
struct AoFwd8530 : AoB8120Callee {
    void* Call2(void* a, void* b);
};

// FUNCTION: SpinTires.exe 0x00908530 ?Call2@AoFwd8530@exe_ao@@QAEPAXPAX0@Z size=22
// RELOC: 0xc REL32 @FUN_005b8120@12
void* AoFwd8530::Call2(void* a, void* b) {
    ((AoB8120Callee*)this)->Call(a, b);
    return a;
}

extern "C" u32 __cdecl FUN_00907060(void* p);

struct AoHashSentinel {
    u32 Get();
};

// FUNCTION: SpinTires.exe 0x009070a0 ?Get@AoHashSentinel@exe_ao@@QAEIXZ size=20
// RELOC: 0x2 REL32 _FUN_00907060
u32 AoHashSentinel::Get() {
    u32 h = FUN_00907060(this);
    return (h == 0xffffffffu) ? 0x7af1f32au : h;
}

struct AoLimitAdd {
    u8 m_pad[0x10];
    s32 m_10;
    s32 m_14;
    s32 m_18;
    void Add(s32 v);
};
DECOMP_OFFSET_ASSERT(AoLimitAdd, m_10, 0x10);
DECOMP_OFFSET_ASSERT(AoLimitAdd, m_18, 0x18);

// Residue: target `sub esi,eax; add esi,[ecx+0x14]` vs base
// `add esi,[ecx+0x14]; sub esi,eax` (register/schedule wall).
// FUNCTION: SpinTires.exe 0x00909180 ?Add@AoLimitAdd@exe_ao@@QAEXH@Z size=29
void AoLimitAdd::Add(s32 v) {
    s32 limit = m_14 + (m_18 - m_10);
    if (v <= limit) {
        m_10 += v;
    }
}

extern "C" s32 __stdcall AoB8460(s32 a, s32 b);
struct AoPairBase {
    u8 m_pad[0x40];
    s32 m_40;
    u8 m_pad44[0x08];
    s32 m_4c;
    u8 m_pad50[0x18];
    Pair* m_68;
    __declspec(noinline) s32 Lookup(s32 a, Pair* out);
};
DECOMP_OFFSET_ASSERT(AoPairBase, m_40, 0x40);
DECOMP_OFFSET_ASSERT(AoPairBase, m_4c, 0x4c);
DECOMP_OFFSET_ASSERT(AoPairBase, m_68, 0x68);

// Residue: target `lea ecx,[esi+0x8]` before `call _FUN_005b8460` (unused
// ECX setup left by LTCG) and different pair-load register assignment.
// FUNCTION: SpinTires.exe 0x00909920 ?Lookup@AoPairBase@exe_ao@@QAEHHPAUPair@2@@Z size=67
// RELOC: 0xe REL32 _FUN_005b8460
s32 AoPairBase::Lookup(s32 a, Pair* out) {
    s32 idx = AoB8460(a, -1);
    if (idx < 0) {
        return 1;
    }
    s32 base = m_4c + m_40;
    const Pair& p = m_68[idx];
    out->m_a = p.m_a + base;
    out->m_b = p.m_b + base;
    return 0;
}

struct AoPairCheck : AoPairBase {
    void Check(s32 a, u8* out);
};

// Residue: target relies on incoming ECX for the `Lookup` call vs base
// `mov ecx,[esp+0x14]` reload (LTCG-ABI register reuse).
// FUNCTION: SpinTires.exe 0x00909ac0 ?Check@AoPairCheck@exe_ao@@QAEXHPAE@Z size=34
// RELOC: 0xd REL32 ?Lookup@AoPairBase@exe_ao@@QAEHHPAUPair@2@@Z
void AoPairCheck::Check(s32 a, u8* out) {
    Pair tmp;
    s32 r = Lookup(a, &tmp);
    *out = (r == 0) ? 1 : 0;
}

// --- fourth pass: TLS allocator resize-by-index family (blocked) ---
//   0x0090f1b0/0x0090f1e0/0x0090f210 (46B each, stride 1),
//   0x0090f280/0x0090f460 (57B, stride 2), 0x0090f420/0x0090f690/0x0090f720/
//   0x0090f760 (63B, stride 4), 0x0090f390/0x0090f6d0 (65B, stride 8),
//   0x0090f4e0/0x0090f650 (62B, stride 16/64), 0x0090f570/0x0090f5c0 (73B,
//   stride 48): all call TlsGetValue(g_00cba834)->m_ctx(+0x2c)->m_vt(+0xc)
//   with `&p`, where `p` lives in the dead incoming argument home [esp+8]
//   (target `mov [esp+8],edx; lea edx,[esp+8]`, no local frame). Single-TU
//   MSVC 9 always emits `push ecx`/`pop ecx` plus a separate local at
//   [esp+4] (`lea ecx,[esp+4]; mov [esp+4],edx`) and `call edx` instead of
//   `call eax` (LTCG parameter-home reuse / register-schedule wall, ~60-67%).

// --- fourth pass: bit blend, sentinel scans, dispatch loops ---
struct AoBlendOut { u32 m_value; };

struct AoBitBlend {
    u32 m_value;                 // +0x00
    void Blend(const u32* a, const u32* b, const u32* mask);
};

// FUNCTION: SpinTires.exe 0x00918760 ?Blend@AoBitBlend@exe_ao@@QAEXPBI00@Z size=33
void AoBitBlend::Blend(const u32* a, const u32* b, const u32* mask) {
    u32 v = *a;
    m_value = (~v & *mask) | (v & *b);
}

struct AoScanSentinel8 {
    u8* m_data;                  // +0x00
    u32 m_pad04;
    s32 m_last;                  // +0x08
    s32 Count();
};
DECOMP_OFFSET_ASSERT(AoScanSentinel8, m_last, 0x08);

#define AO_SCAN_SENTINEL8_DEF(NAME)                                             \
s32 NAME::Count() {                                                             \
    s32 n = 0;                                                                  \
    s32 last = m_last;                                                          \
    if (last >= 0) {                                                            \
        u8* p = m_data;                                                         \
        do {                                                                    \
            if (*(s32*)p != -1) {                                               \
                break;                                                          \
            }                                                                   \
            ++n;                                                                \
            p += 8;                                                             \
        } while (n <= last);                                                    \
    }                                                                           \
    return n;                                                                   \
}

// FUNCTION: SpinTires.exe 0x00908910 ?Count@AoScanA@exe_ao@@QAEHXZ size=30
struct AoScanA : AoScanSentinel8 { s32 Count(); };
AO_SCAN_SENTINEL8_DEF(AoScanA)
// FUNCTION: SpinTires.exe 0x00911510 ?Count@AoScanB@exe_ao@@QAEHXZ size=30
struct AoScanB : AoScanSentinel8 { s32 Count(); };
AO_SCAN_SENTINEL8_DEF(AoScanB)

#undef AO_SCAN_SENTINEL8_DEF

struct AoDispatchVtF10 {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(u32 v);
};
// AoDispatchVtF10::V4 is vtable slot 4 (offset 0x10).
struct AoDispatchRecF10 {
    u32 m_0;
    AoDispatchVtF10* m_vt;       // +0x04
};
struct AoDispatchSetF10 {
    u8 m_pad[0x0c];
    AoDispatchRecF10* m_recs;    // +0x0c
    s32 m_count;                 // +0x10
    u8 m_pad14[0x0c];
    u32 m_20;                    // +0x20
    void Set(u32 v);
};
DECOMP_OFFSET_ASSERT(AoDispatchSetF10, m_recs, 0x0c);
DECOMP_OFFSET_ASSERT(AoDispatchSetF10, m_count, 0x10);
DECOMP_OFFSET_ASSERT(AoDispatchSetF10, m_20, 0x20);

// FUNCTION: SpinTires.exe 0x009029c0 ?Set@AoDispatchSetF10@exe_ao@@QAEXI@Z size=46
void AoDispatchSetF10::Set(u32 v) {
    m_20 = v;
    for (s32 i = 0; i < m_count; ++i) {
        m_recs[i].m_vt->V4(v);
    }
}

struct AoVtF68 {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual s32 F68(u32 v);
};
// AoVtF68::F68 is vtable slot 26 (offset 0x68).
struct AoCheckVtF68 {
    AoVtF68* m_ptr;              // +0x00
    u32 m_val;                   // +0x04
    s32 Check();
};

// FUNCTION: SpinTires.exe 0x0090c500 ?Check@AoCheckVtF68@exe_ao@@QAEHXZ size=32
s32 AoCheckVtF68::Check() {
    if (m_ptr) {
        if (m_ptr->F68(m_val)) {
            return 1;
        }
    }
    return 0;
}

// --- fourth pass: TLS tidy/allocate helpers and vector clear ---
extern "C" unsigned long g_Ao_TlsIndex;   // SpinTires.exe 0x00cba834 (TLS index)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern "C" u32 g_Ao_VtC164FC;   // 0x00c164fc
extern "C" u32 g_Ao_VtC1827C;   // 0x00c1827c

struct AoTlsHeapBase {
    u8 m_pad[0x2c];
    AoThreadAlloc* m_alloc;      // +0x2c
};
DECOMP_OFFSET_ASSERT(AoTlsHeapBase, m_alloc, 0x2c);

// FUNCTION: SpinTires.exe 0x009029f0 ?Tidy@AoTidy9029F0@exe_ao@@QAEPAU12@E@Z size=50
// RELOC: 0xa DIR32 _g_Ao_VtC164FC
// RELOC: 0x11 DIR32 _g_Ao_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct AoTidy9029F0 : AoVecTidyObj {
    AoTidy9029F0* Tidy(u8 flag);
};
AoTidy9029F0* AoTidy9029F0::Tidy(u8 flag) {
    m_vtable = &g_Ao_VtC164FC;
    if (flag & 1) {
        AoTlsHeapBase* heap = (AoTlsHeapBase*)TlsGetValue(g_Ao_TlsIndex);
        heap->m_alloc->T2((AoVecTidyObj*)this, m_tag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00913740 ?Tidy@AoFree913740@exe_ao@@QAEPAUAoVecTidyObj@2@E@Z size=45
// RELOC: 0xf DIR32 _g_Ao_TlsIndex
// RELOC: 0x16 DIR32 __imp__TlsGetValue@4
struct AoFree913740 {
    AoVecTidyObj* Tidy(u8 flag);
};
AoVecTidyObj* AoFree913740::Tidy(u8 flag) {
    AoVecTidyObj* p = (AoVecTidyObj*)this;
    if ((flag & 1) && p) {
        AoTlsHeapBase* heap = (AoTlsHeapBase*)TlsGetValue(g_Ao_TlsIndex);
        heap->m_alloc->T2(p, 8);
    }
    return p;
}

struct AoAlloc20 {
    u32* m_vtable;               // +0x00
    u16 m_size;                  // +0x04
    u16 m_pad06;
    u32 m_pad08;
    void* m_ptr0c;               // +0x0c
    u32 m_val10;                 // +0x10
};
DECOMP_OFFSET_ASSERT(AoAlloc20, m_size, 0x04);
DECOMP_OFFSET_ASSERT(AoAlloc20, m_ptr0c, 0x0c);
DECOMP_OFFSET_ASSERT(AoAlloc20, m_val10, 0x10);

struct AoTlsAlloc20Vt {
    virtual void A0();
    virtual AoAlloc20* Alloc(u32 bytes);   // slot 1 (+0x04)
};
// FUNCTION: SpinTires.exe 0x009028a0 ?Make@AoMake9028A0@exe_ao@@QAEPAUAoAlloc20@2@I@Z size=65
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0xb DIR32 __imp__TlsGetValue@4
// RELOC: 0x36 DIR32 _g_Ao_VtC1827C
struct AoMake9028A0 {
    AoAlloc20* Make(u32 v);
};
AoAlloc20* AoMake9028A0::Make(u32 v) {
    AoTlsHeapBase* heap = (AoTlsHeapBase*)TlsGetValue(g_Ao_TlsIndex);
    AoAlloc20* p = ((AoTlsAlloc20Vt*)heap->m_alloc)->Alloc(0x14);
    p->m_size = 0x14;
    p->m_ptr0c = this;
    p->m_pad06 = 0;
    p->m_pad08 = 0;
    p->m_vtable = &g_Ao_VtC1827C;
    p->m_val10 = v;
    return p;
}

struct AoClear24 {
    void* m_data;                // +0x00
    s32 m_count;                 // +0x04
    u32 m_lenFlags;              // +0x08
    void Clear(AoReleaseAlloc* alloc);
};
DECOMP_OFFSET_ASSERT(AoClear24, m_count, 0x04);
DECOMP_OFFSET_ASSERT(AoClear24, m_lenFlags, 0x08);

// FUNCTION: SpinTires.exe 0x00900500 ?Clear@AoClear24@exe_ao@@QAEXPAUAoReleaseAlloc@2@@Z size=63
void AoClear24::Clear(AoReleaseAlloc* alloc) {
    u32 len = m_lenFlags;
    m_count = 0;
    if (!(len & 0x80000000u)) {
        alloc->R4(m_data, (len & 0x3fffffff) * 0x18);
    }
    m_data = 0;
    m_lenFlags = 0x80000000u;
}

// --- fourth pass: /12 sentinel init, hash over nodes, virtual dispatch loops ---
struct AoInit12 {
    void* m_data;                // +0x00
    u32 m_lenFlags;              // +0x04
    s32 m_last;                  // +0x08
    void Init(void* data, u32 bytes);
};
DECOMP_OFFSET_ASSERT(AoInit12, m_lenFlags, 0x04);
DECOMP_OFFSET_ASSERT(AoInit12, m_last, 0x08);

// FUNCTION: SpinTires.exe 0x0090ab20 ?Init@AoInit12@exe_ao@@QAEXPAXI@Z size=69
void AoInit12::Init(void* data, u32 bytes) {
    s32 n = bytes / 12;
    m_data = data;
    m_lenFlags = 0x80000000u;
    m_last = n - 1;
    if (n > 0) {
        u32 off = 0;
        do {
            *(s32*)((u8*)m_data + off) = -1;
            off += 12;
        } while (--n != 0);
    }
}

struct AoHashNode {
    s32 m_type;                  // +0x00
    AoHashNode* m_next;          // +0x04
    u32 m_val8;                  // +0x08
};
DECOMP_OFFSET_ASSERT(AoHashNode, m_next, 0x04);
DECOMP_OFFSET_ASSERT(AoHashNode, m_val8, 0x08);

// 97.3% (register/schedule, invariant): target keeps the node pointer in EDX
// across the hash loop (`mov edx,[esp+0x4]`); base uses ECX.
// FUNCTION: SpinTires.exe 0x00907060 _FUN_00907060 size=56
extern "C" u32 __cdecl FUN_00907060(void* ptr) {
    AoHashNode* p = (AoHashNode*)ptr;
    u32 h = 0;
    do {
        s32 t = p->m_type;
        h = ((h << 1) | (h >> 31)) ^ ((u32)t * 0x9e3779b1u);
        switch (t) {
        case 6: h ^= (u32)p; break;
        case 9: h ^= p->m_val8; break;
        }
        p = p->m_next;
    } while (p);
    return h;
}

struct AoVt64 {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void F64(u32 v, u32* out);
};
// AoVt64::F64 is vtable slot 25 (offset 0x64).
struct AoCall64 {
    AoVt64* m_vt;                // +0x00
    u32 m_val;                   // +0x04
    u32 Get();
};

// FUNCTION: SpinTires.exe 0x00908b10 ?Get@AoCall64@exe_ao@@QAEIXZ size=51
u32 AoCall64::Get() {
    u32 out[4] = { 0, 0, 0, 0 };
    m_vt->F64(m_val, out);
    return out[2];
}

struct AoVt18_1C {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual s32 Count();
    virtual void Fill(s32 i, u32* dst);
};
// AoVt18_1C::Count is slot 6 (+0x18), Fill is slot 7 (+0x1c).
struct AoFillLoop1C {
    AoVt18_1C* m_vt;             // +0x00
    void Run(u8** pDst);
};

// FUNCTION: SpinTires.exe 0x00908c10 ?Run@AoFillLoop1C@exe_ao@@QAEXPAPAE@Z size=66
void AoFillLoop1C::Run(u8** pDst) {
    s32 n = m_vt->Count();
    for (s32 i = 0; i < n; ++i) {
        m_vt->Fill(i, (u32*)(*pDst + i * 16));
    }
}

struct AoCrLfScan {
    u8 m_pad[0x0c];
    char* m_begin;               // +0x0c
    char* m_end;                 // +0x10
    u32 m_off14;                 // +0x14
    u8 m_pad18[0x0c];
    s32 m_lines;                 // +0x24
    s32 m_flags28;               // +0x28
    void Scan();
};
DECOMP_OFFSET_ASSERT(AoCrLfScan, m_begin, 0x0c);
DECOMP_OFFSET_ASSERT(AoCrLfScan, m_end, 0x10);
DECOMP_OFFSET_ASSERT(AoCrLfScan, m_off14, 0x14);
DECOMP_OFFSET_ASSERT(AoCrLfScan, m_lines, 0x24);
DECOMP_OFFSET_ASSERT(AoCrLfScan, m_flags28, 0x28);

// FUNCTION: SpinTires.exe 0x009091a0 ?Scan@AoCrLfScan@exe_ao@@QAEXXZ size=66
void AoCrLfScan::Scan() {
    char* p = m_begin + m_off14;
    char* end = m_end;
    if (p < end) {
        do {
            char c = *p;
            if (c == '\r' || c == '\n') {
                ++m_lines;
                m_flags28 = 0;
            }
            ++p;
        } while (p < end);
    }
    m_begin = m_end - m_off14;
}

// --- fourth pass: reverse vector tidy, key probe, TLS pair alloc/free, float loop ---
struct AoGlobalAllocVt {
    u8 m_pad[0x10];
    void (__thiscall* m_r4)(void* self, void* p, int bytes);   // +0x10
};
struct AoGlobalAllocObj { AoGlobalAllocVt* m_vt; };
extern "C" AoGlobalAllocObj g_Ao_00C9D034;   // 0x00c9d034

struct AoTidyRec24 {
    void* m_data;                // +0x00
    u32 m_count;                 // +0x04
    u32 m_lenFlags;              // +0x08
};
DECOMP_OFFSET_ASSERT(AoTidyRec24, m_count, 0x04);
DECOMP_OFFSET_ASSERT(AoTidyRec24, m_lenFlags, 0x08);

// FUNCTION: SpinTires.exe 0x0090c060 _FUN_0090c060 size=95
// RELOC: 0x3b DIR32 _g_Ao_00C9D034
// RELOC: 0x44 DIR32 _g_Ao_00C9D034
extern "C" void __cdecl FUN_0090c060(u8* base, s32 count) {
    s32 i = count - 1;
    s32 zero = 0;
    if (i >= zero) {
        AoTidyRec24* rec = (AoTidyRec24*)(base + i * 24 + 0x0c);
        u32* p = &rec->m_lenFlags;
        do {
            u32 len = *p;
            *(p - 1) = zero;
            if (!(len & 0x80000000u)) {
                g_Ao_00C9D034.m_vt->m_r4(&g_Ao_00C9D034, *(void**)(p - 2), (len & 0x3fffffff) * 0x0c);
            }
            *(void**)(p - 2) = (void*)zero;
            *p = 0x80000000u;
            --i;
            p -= 6;
        } while (i >= zero);
    }
}

struct AoReverse24 {
    AoTidyRec24* m_recs;         // +0x00
    s32 m_count;                 // +0x04
    void Tidy();
};

// FUNCTION: SpinTires.exe 0x0090c110 ?Tidy@AoReverse24@exe_ao@@QAEXXZ size=109
// RELOC: 0x3b DIR32 _g_Ao_00C9D034
// RELOC: 0x44 DIR32 _g_Ao_00C9D034
void AoReverse24::Tidy() {
    AoTidyRec24* recs = m_recs;
    s32 i = m_count - 1;
    s32 zero = 0;
    if (i >= zero) {
        AoTidyRec24* rec = (AoTidyRec24*)((u8*)recs + i * 24 + 0x0c);
        u32* p = &rec->m_lenFlags;
        do {
            u32 len = *p;
            *(p - 1) = zero;
            if (!(len & 0x80000000u)) {
                g_Ao_00C9D034.m_vt->m_r4(&g_Ao_00C9D034, *(void**)(p - 2), (len & 0x3fffffff) * 0x0c);
            }
            *(void**)(p - 2) = (void*)zero;
            *p = 0x80000000u;
            --i;
            p -= 6;
        } while (i >= zero);
    }
    m_count = zero;
}

struct AoVt74 {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void F74(u32* pKey, u32 key);
};
// AoVt74::F74 is vtable slot 29 (offset 0x74).
struct AoKeyTable8 {
    u32 m_key;                   // +0x00
    u32 m_pad;
};
struct AoKeySub {
    u8 m_pad[0x0c];
    AoKeyTable8* m_entries;      // +0x0c
    s32 m_count;                 // +0x10
};
struct AoKeyProbe {
    void* m_vt;                  // +0x00
    u8 m_pad[0x08];
    AoKeySub* m_sub;             // +0x0c
    s32 Probe(u32 key);
};
DECOMP_OFFSET_ASSERT(AoKeyProbe, m_sub, 0x0c);
DECOMP_OFFSET_ASSERT(AoKeySub, m_entries, 0x0c);
DECOMP_OFFSET_ASSERT(AoKeySub, m_count, 0x10);

// FUNCTION: SpinTires.exe 0x009027c0 ?Probe@AoKeyProbe@exe_ao@@QAEHI@Z size=75
s32 AoKeyProbe::Probe(u32 key) {
    ((AoVt74*)m_vt)->F74(&key, key);
    AoKeySub* sub = m_sub;
    s32 n = sub->m_count;
    if (n > 0) {
        for (s32 i = 0; i < n; ++i) {
            if (sub->m_entries[i].m_key == key) {
                return 1;
            }
        }
    }
    return 0;
}

struct AoTlsHeap28 {
    u8 m_pad[0x28];
    AoThreadAlloc* m_alloc;      // +0x28
};
DECOMP_OFFSET_ASSERT(AoTlsHeap28, m_alloc, 0x28);
struct AoPairAllocResult {
    void* m_begin;               // +0x00
    void* m_end;                 // +0x04
};

struct AoTlsVt28 {
    virtual void V0();
    virtual void* Alloc(u32 bytes);                  // slot 1 (+0x04)
    virtual void Free(void* p, u32 bytes);           // slot 2 (+0x08)
};

// FUNCTION: SpinTires.exe 0x0091a280 _FUN_0091a280 size=72
// RELOC: 0xa DIR32 _g_Ao_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0091a280(AoPairAllocResult* out, s32 n) {
    if (n > 0) {
        AoTlsHeap28* heap = (AoTlsHeap28*)TlsGetValue(g_Ao_TlsIndex);
        void* base = ((AoTlsVt28*)heap->m_alloc)->Alloc((u32)n << 5);
        out->m_end = (u8*)base + (n << 4);
        out->m_begin = base;
    } else {
        out->m_begin = 0;
        out->m_end = 0;
    }
}

// FUNCTION: SpinTires.exe 0x0091a2d0 _FUN_0091a2d0 size=47
// RELOC: 0xb DIR32 _g_Ao_TlsIndex
// RELOC: 0x19 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0091a2d0(AoPairAllocResult* out, s32 n) {
    if (n > 0) {
        void* p = out->m_begin;
        AoTlsHeap28* heap = (AoTlsHeap28*)TlsGetValue(g_Ao_TlsIndex);
        ((AoTlsVt28*)heap->m_alloc)->Free(p, (u32)n << 5);
    }
}

struct AoFloatVec16 {
    u8* m_data;                  // +0x00
    s32 m_count;                 // +0x04
};
DECOMP_OFFSET_ASSERT(AoFloatVec16, m_count, 0x04);

// FUNCTION: SpinTires.exe 0x0091a9c0 _FUN_0091a9c0 size=45
extern "C" void __cdecl FUN_0091a9c0(AoFloatVec16* v, float delta) {
    for (s32 i = 0; i < v->m_count; ++i) {
        float* p = (float*)(v->m_data + i * 16 + 0x0c);
        *p = *p - delta;
    }
}

// --- fourth pass: small hash-table / sum / erase helpers ---
struct AoVal10 {
    u8 m_pad[0x10];
    s32 m_val;                   // +0x10
};
DECOMP_OFFSET_ASSERT(AoVal10, m_val, 0x10);

struct AoSumTriple {
    u8 m_pad[0x08];
    const AoVal10* m_8;          // +0x08
    const AoVal10* m_c;          // +0x0c
    const AoVal10* m_10;         // +0x10
};
DECOMP_OFFSET_ASSERT(AoSumTriple, m_10, 0x10);

struct AoSumCompare {
    s32 Compare(const AoSumTriple* a, const AoSumTriple* b);
};

// FUNCTION: SpinTires.exe 0x0091f2a0 ?Compare@AoSumCompare@exe_ao@@QAEHPBUAoSumTriple@2@0@Z size=56
s32 AoSumCompare::Compare(const AoSumTriple* a, const AoSumTriple* b) {
    s32 sa = a->m_10->m_val + a->m_c->m_val + a->m_8->m_val;
    s32 sb = b->m_10->m_val + b->m_c->m_val + b->m_8->m_val;
    return sa < sb;
}

struct AoPairIdx {
    u8* m_data;                  // +0x00
    s32 m_idx;                   // +0x04
};
DECOMP_OFFSET_ASSERT(AoPairIdx, m_idx, 0x04);

struct AoLinkBack {
    u8* m_data;                  // +0x00
    s32 m_idx;                   // +0x04
    void Link(AoPairIdx* other);
};
DECOMP_OFFSET_ASSERT(AoLinkBack, m_idx, 0x04);

// FUNCTION: SpinTires.exe 0x0091f4c0 ?Link@AoLinkBack@exe_ao@@QAEXPAUAoPairIdx@2@@Z size=43
void AoLinkBack::Link(AoPairIdx* other) {
    ((u32*)m_data)[m_idx + 5] = (u32)(other->m_data + other->m_idx);
    if (other->m_data) {
        ((u32*)other->m_data)[other->m_idx + 5] = (u32)(m_data + m_idx);
    }
}

// Fourth-pass residue notes (documented, not forced):
//   0x0091f670 (49B) - 8-byte erase uses a 2-iteration dword copy loop
//     (`mov esi,0x2; mov ebp,[edx+eax]; mov [eax],ebp; add eax,0x4; sub esi,1;
//     jne`) vs explicit two-dword assignment (55.8%, register/schedule wall).
//   0x0091f980 (70B) / 0x0091f390 (85B, ICF twin 0x0091f9d0) - ring hash/compare
//     differ in operand register assignment and extra `and ecx,0x1f` shift-mask
//     (62.3% / 0%, register/schedule wall).
//   0x00907a80 (24B) - tail-forward branch polarity: target `jne` to the
//     `_FUN_009079c0@4` tail jump with `ret 4` in between vs base `je` to `ret 4`
//     (30%, control-flow wall).
//   0x00910790 (76B) - reverse 8-byte erase uses the same 2-iteration dword
//     copy loop (`sub edx,eax; mov esi,0x2; ...`) (55.1%, register/schedule).

// --- fourth pass: small ABI forwarders ---
extern "C" void __stdcall FUN_005b80c0(u32 a, u32 b);
extern "C" s32 __stdcall FUN_0090ab20(u32 a, u32 b);
extern "C" u32 __stdcall FUN_00909330(u32 v);
extern "C" s32 __stdcall FUN_008f4aa0(u32 a, u32 b);
extern "C" void __stdcall FUN_0090bd70(u32 a, u32 b);

// 0x00908480 / 0x00908680 (24B, ICF copies): `u8 zero=0; FUN_005b80c0(zero,zero);
// return this;` - target keeps a 4-byte zero local in its frame
// (`movb $0,[esp+4]; mov eax,[esp+4]; push eax`) that single-TU MSVC folds to
// `push 0; push 0` (16B). LTCG stack-slot artifact; documented, not forced.

// 0x009079c0 (34B) / 0x009079f0 (42B): target reserves a 12-byte frame
// (`sub esp,0xc; lea edx,[esp]; push edx; mov [esp+4],8/9; mov [esp+8],eax`)
// while MSVC 9 single-TU schedules the three `__stdcall` arguments as pushes
// with an 8-byte frame (41.4% / 46.6%, register/schedule wall).

struct AoInitFwdBD70 {
    AoInitFwdBD70* Init(void* data, u32 bytes);
};

// FUNCTION: SpinTires.exe 0x0090bd70 ?Init@AoInitFwdBD70@exe_ao@@QAEPAU12@PAXI@Z size=26
// RELOC: 0x10 REL32 _FUN_0090ab20@8
AoInitFwdBD70* AoInitFwdBD70::Init(void* data, u32 bytes) {
    FUN_0090ab20((u32)data, bytes);
    return this;
}

struct AoInitFwdBE00 {
    AoInitFwdBE00* Init(void* data, u32 bytes);
};

// FUNCTION: SpinTires.exe 0x0090be00 ?Init@AoInitFwdBE00@exe_ao@@QAEPAU12@PAXI@Z size=26
// RELOC: 0x10 REL32 @FUN_0090bd70@8
AoInitFwdBE00* AoInitFwdBE00::Init(void* data, u32 bytes) {
    FUN_0090bd70((u32)data, bytes);
    return this;
}

struct AoRun595340 { void Run(); };
struct AoSetPtr5E0 {
    void* m_ptr;                 // +0x00
    AoSetPtr5E0* Set(void* p);
};

// FUNCTION: SpinTires.exe 0x009105e0 ?Set@AoSetPtr5E0@exe_ao@@QAEPAU12@PAX@Z size=28
// RELOC: 0xf REL32 _FUN_00595340
AoSetPtr5E0* AoSetPtr5E0::Set(void* p) {
    if (p) {
        ((AoRun595340*)p)->Run();
    }
    m_ptr = p;
    return this;
}

struct AoBF130Callee2 {
    s32 Call(u32 a, u32 b);
};
struct AoCallBF130 {
    u8 m_pad[0x08];
    void* m_ptr8;                // +0x08
    s32 Get();
};
DECOMP_OFFSET_ASSERT(AoCallBF130, m_ptr8, 0x08);

// FUNCTION: SpinTires.exe 0x00910700 ?Get@AoCallBF130@exe_ao@@QAEHXZ size=22
// RELOC: 0xe REL32 ?Call@AoBF130Callee2@exe_ao@@QAEHII@Z
s32 AoCallBF130::Get() {
    void* p = m_ptr8;
    if (p) {
        return ((AoBF130Callee2*)((u8*)p + 0x10))->Call((u32)p, 0);
    }
    return 0;
}

struct AoEnsureTag {
    u8 m_pad[0x10];
    u8* m_ptr10;                 // +0x10
    s32 Ensure();
};
DECOMP_OFFSET_ASSERT(AoEnsureTag, m_ptr10, 0x10);

// FUNCTION: SpinTires.exe 0x00911900 ?Ensure@AoEnsureTag@exe_ao@@QAEHXZ size=29
// RELOC: 0x12 REL32 _FUN_00909330@4
s32 AoEnsureTag::Ensure() {
    if (*m_ptr10 == 0) {
        FUN_00909330(0x100);
    }
    return *m_ptr10;
}

struct AoCheckCountBCA0 {
    u8 m_pad[0x08];
    s32 m_count;                 // +0x08
    void Check(u8* out, u32 a, u32 b);
};
DECOMP_OFFSET_ASSERT(AoCheckCountBCA0, m_count, 0x08);

// FUNCTION: SpinTires.exe 0x0090bca0 ?Check@AoCheckCountBCA0@exe_ao@@QAEXPAEII@Z size=36
// RELOC: 0x10 REL32 _FUN_008f4aa0@8
void AoCheckCountBCA0::Check(u8* out, u32 a, u32 b) {
    s32 r = FUN_008f4aa0(a, b);
    *out = (r <= m_count);
}

// --- fourth pass: multi-field vector reset and reverse erase ---
struct AoReset12E0 {
    u8 m_pad[0x0c];
    AoAllocHolder* m_holder;     // +0x0c
    s32 m_10;                    // +0x10
    u32 m_pad14;
    s32 m_18;                    // +0x18
    u32 m_pad1c;
    void* m_data;                // +0x20
    s32 m_count;                 // +0x24
    u32 m_lenFlags;              // +0x28
    u8 m_flag2c;                 // +0x2c
    void Reset();
};
DECOMP_OFFSET_ASSERT(AoReset12E0, m_holder, 0x0c);
DECOMP_OFFSET_ASSERT(AoReset12E0, m_18, 0x18);
DECOMP_OFFSET_ASSERT(AoReset12E0, m_lenFlags, 0x28);
DECOMP_OFFSET_ASSERT(AoReset12E0, m_flag2c, 0x2c);

// 95.5% (register/schedule, invariant): target emits
// `mov [esi+0x28],0x80000000` before `mov [esi+0x10],ebx`; base schedules the
// immediate store last (invariant under trailing-store reordering).
// FUNCTION: SpinTires.exe 0x009012e0 ?Reset@AoReset12E0@exe_ao@@QAEXXZ size=67
void AoReset12E0::Reset() {
    s32 zero = 0;
    u32 sentinel = 0x80000000u;
    m_18 = zero;
    AoReleaseAlloc* alloc = m_holder->m_alloc;
    u32 len = m_lenFlags;
    m_count = zero;
    if (!(len & 0x80000000u)) {
        alloc->R4(m_data, (len & 0x3fffffff) * 8);
    }
    m_data = (void*)zero;
    m_lenFlags = sentinel;
    m_10 = zero;
    m_flag2c = (u8)zero;
}

struct AoKeyRec8 {
    u32 m_pad;                   // +0x00
    u32 m_key;                   // +0x04
};
} // namespace exe_ao

// ===========================================================================
// Wave 31 twin harvest (exe_ao): exact twins of verified 100% MATCH templates
// in exe_p, exe_ac, exe_s, exe_n and exe_r, with RELOCs pinned from target.
// ===========================================================================
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" unsigned long g_W31AO_TlsIdx; // SpinTires.exe 0x00cba834
extern "C" u8 g_W31AO_Alloc_c9d034[];    // SpinTires.exe 0x00c9d034
extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
extern "C" void __cdecl FUN_00597460(void*, void*, int);
extern "C" void* __cdecl FUN_0091f870();
extern "C" void __cdecl FUN_00908790(void*);
extern "C" void __fastcall FUN_009092e0(void*);
extern "C" void __fastcall FUN_005b8100(void*);

struct W31AO_TlsArena {
    u8 m_pad00[8];
    u32 m_limit; // +0x08
    u32 m_cur;   // +0x0c
    u32 m_end;   // +0x10
    u32 m_guard; // +0x14
};
DECOMP_OFFSET_ASSERT(W31AO_TlsArena, m_limit, 8);
DECOMP_OFFSET_ASSERT(W31AO_TlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W31AO_TlsArena, m_guard, 0x14);
struct W31AO_ArenaMethod { void* Alloc(u32 sz); }; // 0x005a25a0
struct W31AO_ShrinkMethod { void Alloc(void* p, u32 sz); }; // 0x005a27d0

template <int Tag> struct W31AO_Reserve105 {
    void* m_data;  // +0x00
    u32 m_count;   // +0x04
    u32 m_cap;     // +0x08
    void* m_tail;  // +0x0c
    u32 m_n;       // +0x10
    void* Init(u32 n);
};
DECOMP_OFFSET_ASSERT(W31AO_Reserve105<0>, m_tail, 0x0c);
DECOMP_OFFSET_ASSERT(W31AO_Reserve105<0>, m_n, 0x10);
template <int Tag> void* W31AO_Reserve105<Tag>::Init(u32 n) {
    m_data = 0; m_count = 0; m_cap = 0x80000000u; m_n = n;
    void* p = 0;
    if (n != 0) {
        W31AO_TlsArena* a = (W31AO_TlsArena*)TlsGetValue(g_W31AO_TlsIdx);
        u32 sz = (n * 4 + 0x7f) & ~0x7fu;
        u32 cur = a->m_cur;
        u32 next = cur + sz;
        if ((s32)sz <= (s32)a->m_limit && next <= a->m_end) {
            a->m_cur = next;
            p = (void*)cur;
        } else {
            p = ((W31AO_ArenaMethod*)a)->Alloc(sz);
        }
    }
    m_cap = n | 0x80000000u;
    m_data = p;
    m_tail = p;
    return this;
}

struct W31AO_Alloc2 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* p, u32 size);
    virtual void Slot3();
    virtual void Deallocate(void* p, u32 size);
};
template <int Tag> struct W31AO_Destroy143 {
    void* m_data;   // +0x00
    u32 m_count;    // +0x04
    u32 m_capacity; // +0x08
    void* m_tail;   // +0x0c
    u32 m_n;        // +0x10
    void Destroy();
};
DECOMP_OFFSET_ASSERT(W31AO_Destroy143<0>, m_n, 0x10);
template <int Tag> void W31AO_Destroy143<Tag>::Destroy() {
    void* p = m_tail;
    if (p == m_data) { m_count = 0; }
    u32 n = m_n;
    W31AO_TlsArena* a = (W31AO_TlsArena*)TlsGetValue(g_W31AO_TlsIdx);
    u32 bytes = (n * 4 + 0x7f) & ~0x7fu;
    u32 aligned = (bytes + 0xf) & ~0xfu;
    if ((s32)bytes <= (s32)a->m_limit && (u32)p + aligned == a->m_cur && a->m_guard != (u32)p) {
        a->m_cur = (u32)p;
    } else {
        ((W31AO_ShrinkMethod*)a)->Alloc(p, aligned);
    }
    m_count = 0;
    u32 cap = m_capacity;
    u32 own = 0x80000000u;
    if (!(cap & own)) {
        ((W31AO_Alloc2*)g_W31AO_Alloc_c9d034)->Deallocate(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_capacity = own;
    m_data = 0;
}

struct W31AO_TlsRegion27 {
    u8 m_pad00[8];
    s32 m_08;  // +0x08 signed byte limit
    u32 m_0c;  // +0x0c current cursor
    u8 m_pad10[4];
    u32 m_14;  // +0x14 cached argument
    void Grow2(u32 first, u32 aligned);
};
DECOMP_OFFSET_ASSERT(W31AO_TlsRegion27, m_08, 0x08);
DECOMP_OFFSET_ASSERT(W31AO_TlsRegion27, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(W31AO_TlsRegion27, m_14, 0x14);

// FUNCTION: SpinTires.exe 0x00906ac0 _FUN_00906ac0 size=70
// RELOC: 0x1 DIR32 _g_W31AO_TlsIdx
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x41 REL32 ?Grow2@W31AO_TlsRegion27@@QAEXII@Z
extern "C" void __cdecl FUN_00906ac0(u32 a, u32 b) {
    W31AO_TlsRegion27* t = (W31AO_TlsRegion27*)TlsGetValue(g_W31AO_TlsIdx);
    u32 delta = ((b * 8) + 0x7f) & ~0x7fu;
    u32 aligned = (delta + 0xf) & ~0xfu;
    if ((s32)delta > t->m_08 || aligned + a != t->m_0c || t->m_14 == a) {
        t->Grow2(a, aligned);
    } else {
        t->m_0c = a;
    }
}

struct W31AO_Call908790 { void F(); };
// FUNCTION: SpinTires.exe 0x009088a0 ?FUN_009088a0@@YIXPAX@Z size=16
// RELOC: 0x4 REL32 ?F@W31AO_Call908790@@QAEXXZ
// RELOC: 0xc REL32 @FUN_005b8100@4
void __fastcall FUN_009088a0(void* self) { ((W31AO_Call908790*)self)->F(); FUN_005b8100(self); }

extern "C" u8 g_W31AO_Vtbl_bece58[]; // SpinTires.exe 0x00bece58
struct W31AO_Call8bdcf0 { u32 m_a, m_b; void F(); };
struct W31AO_TlsOwnerU16 {
    virtual void P0() {}
    virtual void P1() {}
    virtual void Dispatch(void* p, u16 w) = 0;
};
struct W31AO_TlsBlock {
    u8 m_pad00[0x2c];
    W31AO_TlsOwnerU16* m_owner; // +0x2c
};
DECOMP_OFFSET_ASSERT(W31AO_TlsBlock, m_owner, 0x2c);
struct W31AO_TlsDeleteB4b0 {
    u32 m_vtbl;     // +0x00
    u16 m_w4;       // +0x04
    W31AO_Call8bdcf0 m_inner;  // +0x08
    void* F(u8 flags);
};
DECOMP_OFFSET_ASSERT(W31AO_TlsDeleteB4b0, m_w4, 0x04);
DECOMP_OFFSET_ASSERT(W31AO_TlsDeleteB4b0, m_inner, 0x08);
// FUNCTION: SpinTires.exe 0x00911f60 ?F@W31AO_TlsDeleteB4b0@@QAEPAXE@Z size=58
// RELOC: 0x7 REL32 ?F@W31AO_Call8bdcf0@@QAEXXZ
// RELOC: 0x12 DIR32 _g_W31AO_Vtbl_bece58
// RELOC: 0x19 DIR32 _g_W31AO_TlsIdx
// RELOC: 0x20 DIR32 __imp__TlsGetValue@4
void* W31AO_TlsDeleteB4b0::F(u8 flags) {
    m_inner.F();
    m_vtbl = (u32)g_W31AO_Vtbl_bece58;
    if (flags & 1) {
        W31AO_TlsBlock* tls = (W31AO_TlsBlock*)TlsGetValue(g_W31AO_TlsIdx);
        ((W31AO_TlsOwnerU16*)tls->m_owner)->Dispatch(this, m_w4);
    }
    return this;
}

struct W31AO_TlsB2 { u32 m_pad[2]; u32 m_limit; u32 m_cur; u32 m_pad10; u32 m_guard; };
DECOMP_OFFSET_ASSERT(W31AO_TlsB2, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W31AO_TlsB2, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W31AO_TlsB2, m_guard, 0x14);
// FUNCTION: SpinTires.exe 0x00912290 _FUN_00912290 size=70
// RELOC: 0x1 DIR32 _g_W31AO_TlsIdx
// RELOC: 0x41 REL32 ?Alloc@W31AO_ShrinkMethod@@QAEXPAXI@Z
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00912290(void* p, int count) {
    W31AO_TlsB2* b = (W31AO_TlsB2*)TlsGetValue(g_W31AO_TlsIdx);
    u32 n = (count * 4 + 0x7f) & ~0x7fu;
    u32 a = (n + 0xf) & ~0xfu;
    if ((int)n > (int)b->m_limit || (u32)((char*)p + a) != b->m_cur || b->m_guard == (u32)p) {
        ((W31AO_ShrinkMethod*)b)->Alloc(p, a);
        return;
    }
    b->m_cur = (u32)p;
}

struct W31AO_TlsHeap {
    u8 m_pad00[8];
    s32 m_limit; // +0x08
    u32 m_bump;  // +0x0c
    u32 m_pad10;
    u32 m_last;  // +0x14
    void Shrink(void* p, u32 size);
};
DECOMP_OFFSET_ASSERT(W31AO_TlsHeap, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W31AO_TlsHeap, m_bump, 0x0c);
DECOMP_OFFSET_ASSERT(W31AO_TlsHeap, m_last, 0x14);
// FUNCTION: SpinTires.exe 0x00918920 _FUN_00918920 size=69
// RELOC: 0x1 DIR32 _g_W31AO_TlsIdx
// RELOC: 0x40 REL32 ?Shrink@W31AO_TlsHeap@@QAEXPAXI@Z
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00918920(void* p, int count) {
    W31AO_TlsHeap* h = (W31AO_TlsHeap*)TlsGetValue(g_W31AO_TlsIdx);
    u32 n = (count * 16 + 0x7f) & ~0x7f;
    u32 a = (n + 0xf) & ~0xf;
    if ((s32) n > h->m_limit || (u32) p + a != h->m_bump || h->m_last == (u32) p) {
        h->Shrink(p, a);
        return;
    }
    h->m_bump = (u32) p;
}

extern "C" void __cdecl FUN_0091f760(void*, int, int, void*);
// FUNCTION: SpinTires.exe 0x0091fb30 _FUN_0091fb30 size=32
// RELOC: 0x18 REL32 _FUN_0091f760
extern "C" void __cdecl FUN_0091fb30(void* a, int n, void* c) {
    if (n > 1) FUN_0091f760(a, 0, n - 1, c);
}

// FUNCTION: SpinTires.exe 0x0091fbf0 ?Get@W31AO_PoolGet@@QAEPAIXZ size=53
// RELOC: 0x10 REL32 _FUN_0091f870
struct W31AO_PoolGet { u32* m_ptr; u32* Get(); };
u32* W31AO_PoolGet::Get() {
    u32* holder = m_ptr;
    if (holder == 0 || holder[0x180] == 0) {
        holder = (u32*)FUN_0091f870();
    }
    if (holder != 0) {
        u32** link = (u32**)((u8*)holder + 0x600);
        u32* node = *link;
        *link = (u32*)node[0];
        ((u32**)node)[8] = holder;
        ++*((s32*)((u8*)holder + 0x60c));
        return node;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x009031b0 ?Init@?$W31AO_Reserve105@$0JADBLA@@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_W31AO_TlsIdx
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@W31AO_ArenaMethod@@QAEPAXI@Z
template void* W31AO_Reserve105<0x9031b0>::Init(u32);
// FUNCTION: SpinTires.exe 0x009032b0 ?Init@?$W31AO_Reserve105@$0JADCLA@@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_W31AO_TlsIdx
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@W31AO_ArenaMethod@@QAEPAXI@Z
template void* W31AO_Reserve105<0x9032b0>::Init(u32);
// FUNCTION: SpinTires.exe 0x00903220 ?Destroy@?$W31AO_Destroy143@$0JADCCA@@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_W31AO_TlsIdx
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@W31AO_ShrinkMethod@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_W31AO_Alloc_c9d034
// RELOC: 0x7d DIR32 _g_W31AO_Alloc_c9d034
template void W31AO_Destroy143<0x903220>::Destroy();
// FUNCTION: SpinTires.exe 0x00903320 ?Destroy@?$W31AO_Destroy143@$0JADDCA@@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_W31AO_TlsIdx
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@W31AO_ShrinkMethod@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_W31AO_Alloc_c9d034
// RELOC: 0x7d DIR32 _g_W31AO_Alloc_c9d034
template void W31AO_Destroy143<0x903320>::Destroy();
// ---------------------------------------------------------------------------

// --- Wave 38: 32-node free-list pool refill (shape twin 0x00617300) ---
extern "C" u32 g_Ao_PoolAlloc_c9d034[];
struct AoPoolAlloc {
    virtual void* Slot0(u32 n);
    virtual void* Slot1(u32 n);
};
template<int SIZE, int STRIDE, int OFF, int TAG>
struct AoPoolRefill {
    u8 m_pad00[0x08];
    static void __fastcall Refill(void** holder);
};
template<int SIZE, int STRIDE, int OFF, int TAG>
void __fastcall AoPoolRefill<SIZE, STRIDE, OFF, TAG>::Refill(void** holder) {
    u32* prev = 0;
    // The allocator request covers OFF plus the 16-byte pool header.
    u8* chunk = (u8*)((AoPoolAlloc*)g_Ao_PoolAlloc_c9d034)->Slot1(OFF + 0x10);
    if (chunk != 0) {
        u32* tail = 0;
        int k = 31;
        u32* cur = (u32*)(chunk + OFF - STRIDE);
        do {
            *cur = (u32)prev;
            tail = cur;
            prev = cur;
            --k;
            cur -= STRIDE / 4;
        } while (k >= 0);
        *(u32**)(chunk + OFF) = tail;
        *(u32*)(chunk + OFF + 0xC) = 0;
        *(u32*)(chunk + OFF + 4) = 0;
        *(u32**)(chunk + OFF + 8) = (u32*)*holder;
        *holder = chunk;
        void* old = *(void**)(chunk + OFF + 8);
        if (old != 0) {
            *(u32**)((u8*)old + OFF + 4) = (u32*)chunk;
        }
    }
}
// FUNCTION: SpinTires.exe 0x0091f8e0 ?Refill@?$AoPoolRefill@$0KBA@$0FA@$0KAA@$0A@@@SIXPAPAX@Z size=110
// RELOC: 0x1 DIR32 _g_Ao_PoolAlloc_c9d034
// RELOC: 0x12 DIR32 _g_Ao_PoolAlloc_c9d034
template void __fastcall AoPoolRefill<0xa10, 0x50, 0xa00, 0>::Refill(void**);
// FUNCTION: SpinTires.exe 0x0091f870 ?Refill@?$AoPoolRefill@$0GAA@$0DA@$0GAA@$0A@@@SIXPAPAX@Z size=110
// RELOC: 0x1 DIR32 _g_Ao_PoolAlloc_c9d034
// RELOC: 0x12 DIR32 _g_Ao_PoolAlloc_c9d034
template void __fastcall AoPoolRefill<0x600, 0x30, 0x600, 0>::Refill(void**);

// --- Wave 38: one-time init guard (shape twin 0x00614d40) ---
extern "C" u32 g_Ao_Guard_ccac48;
extern "C" s32 g_Ao_Init_ccac40;
extern "C" s32 g_Ao_Init_ccac44;
// FUNCTION: SpinTires.exe 0x0091f2e0 _FUN_0091f2e0 size=37
// RELOC: 0x7 DIR32 _g_Ao_Guard_ccac48
// RELOC: 0xf DIR32 _g_Ao_Guard_ccac48
// RELOC: 0x16 DIR32 _g_Ao_Init_ccac40
// RELOC: 0x1b DIR32 _g_Ao_Init_ccac44
// RELOC: 0x20 DIR32 _g_Ao_Init_ccac40
extern "C" s32* __cdecl FUN_0091f2e0() {
    if ((g_Ao_Guard_ccac48 & 1) == 0) {
        g_Ao_Guard_ccac48 |= 1;
        g_Ao_Init_ccac40 = 0;
        g_Ao_Init_ccac44 = 0;
    }
    return &g_Ao_Init_ccac40;
}

// Wave 38 skipped twin candidates (evidence only, not annotated):
// - Scale01/02A/04A/08A/16A/32A/48A + _FUN_0090f180 family (0x0090f1b0,
//   0x0090f420, 0x0090f570, ...): LTCG stack-slot / register-schedule wall;
//   first differing instruction `push ecx` / `mov [esp+4],<v>` (compiled)
//   vs target's reuse of the caller's argument home `[esp+8]` with no push.
// - 0x00908480 / 0x00908680 (24 B, ICF copies): already documented LTCG
//   stack-slot artifact (target `movb $0,[esp+4]` vs base `push 0; push 0`).

// --- Wave 39: TLS bump-arena advance (shape twin 0x006c51f0, stride 64) ---
struct W39_AoHeap {
    u8 m_pad0[8];
    u32 m_limit;
    u32 m_bump;
    u8 m_pad14[4];
    u32 m_last;
    void Shrink(void* p, u32 size);
};
DECOMP_OFFSET_ASSERT(W39_AoHeap, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W39_AoHeap, m_bump, 0x0c);
DECOMP_OFFSET_ASSERT(W39_AoHeap, m_last, 0x14);
// FUNCTION: SpinTires.exe 0x009189b0 ?Advance64@@YAXPAXH@Z size=69
// RELOC: 0x1 DIR32 _g_Ao_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x40 REL32 ?Shrink@W39_AoHeap@@QAEXPAXI@Z
void __cdecl Advance64(void* p, int count) {
    W39_AoHeap* h = (W39_AoHeap*)TlsGetValue(exe_ao::g_Ao_TlsIndex);
    u32 n = (count * 64 + 0x7f) & ~0x7f;
    u32 a = (n + 0xf) & ~0xf;
    if ((s32)n > (s32)h->m_limit || (u32)p + a != h->m_bump || h->m_last == (u32)p) {
        h->Shrink(p, a);
        return;
    }
    h->m_bump = (u32)p;
}

// Big-body twin: byte-tagged word dispatch (24 B). Refutes the earlier
// "LTCG stack-slot" note at 0x00908480 / 0x00908680: the union byte store
// reproduces the target's 4-byte zero local without any stack-slot artifact.
extern "C" void __stdcall FUN_005b80c0(u32);
// FUNCTION: SpinTires.exe 0x00908480 @tagword_908480@4 size=24
// RELOC: 0xf REL32 _FUN_005b80c0@4
extern "C" u32 __fastcall tagword_908480(u32 x) {
    union {
        u32 v;
        u8 b;
    } u;
    u.b = 0;
    FUN_005b80c0(u.v);
    return x;
}
// FUNCTION: SpinTires.exe 0x00908680 @tagword_908680@4 size=24
// RELOC: 0xf REL32 _FUN_005b80c0@4
extern "C" u32 __fastcall tagword_908680(u32 x) {
    union {
        u32 v;
        u8 b;
    } u;
    u.b = 0;
    FUN_005b80c0(u.v);
    return x;
}

// Big-body skip: 0x0090c180 (146 B, exact-byte twin of 0x0063f510 [65.9%]),
// register/schedule wall (class 4); first differing instruction `test eax,eax;
// js` (target) vs `cmp ebx,eax; jl` (compiled), documented in exe_r.cpp.
