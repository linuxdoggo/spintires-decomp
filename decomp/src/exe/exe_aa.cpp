#include "exe/exe_aa.h"
#include "exe/wave38_tls.h"
#include <math.h>

// Wave 32 wall ledger (first differing instruction vs retail):
// - 0x0075cbc0 _cb_cbc0@8 (23B, 98.6%): target `mov edx,[esp+4]` vs base
//   `mov ecx,[esp+4]`; register/schedule residue only. Same shape as exe_ab
//   `push3_774680/7751d0/775ef0` (23B, 98.6%).
// - 0x00750c00/0x00750c20 _fn_0c00/_fn_0c20 (25B, 97.8%): target
//   `mov ecx,[esp+4]; test ecx,ecx` vs base `mov eax,[esp+4]; test eax,eax`
//   (register/schedule; inlined __thiscall Store helper still folds to eax).
// Resolved (Wave 34): all 49 push-family members now MATCH without placement-new:
// GrowVec::PushA_* (55B, x18), GrowVec::PushB_* (55B, x18),
// HolderVec_*::PushValue_* (60B, x13). A non-CSE pointer-to-pointer view of the
// element slot (`s32* slot = ...; s32* const* slotView = &slot; **slotView = ...;`)
// forces the target's `lea eax,[base+index*4]; mov edx,[value]; mov [eax],edx`
// without the 4B `test eax,eax; je` that placement-new emits. PushA also required
// correcting grow_597460's first parameter from Allocator** to void* (pass `alloc`,
// not `&alloc`).
// - VtPtr11eB..E::Init_* (44B, 81.8%, x4): both stores target m_vt at +0
//   (bfe02c then bfdf4c/bfdfbc/bfe094/bfe10c), but base hoists the second
//   store above `je` while retail keeps it at the merge point (DSE/code-motion).
// Resolved (Wave 34): ReleaseStride_cec0/d590/d970/e180::Release (60B, x4)
//   MATCH via `(cap & 0x3fffffff) * 32` (or `* 16`), which retains the target's
//   `and eax,0x3fffffff; shl eax,N` (the `<< N` spelling let MSVC drop the
//   redundant mask after `test/js`). ReleaseStride_d930/e140::Release (64B, x2)
//   MATCH after fixing target-derived DIR32 RELOC offsets 0x15/0x2b and keeping
//   the trailing `m_cap` store ahead of `m_data` via `s32* capSlot = &m_cap;`.
// - WideClear::Clear_5200 (50B, 87.1%): target groups all CX stores before DX
//   stores; base interleaves them (register/schedule).

extern "C" u32 g_exe_00bfdb80;
extern "C" u32 g_exe_00bfdb90;
extern "C" s8 g_exe_00bfbcca[];
extern "C" s8 g_exe_00bfbcc8[];
extern "C" float g_exe_00bf0c8c;
extern "C" float g_exe_00beff60;
extern "C" u32 g_exe_00bfdb9c;
extern "C" u32 g_exe_00bfdc20;
extern "C" u32 g_exe_00bfdb70;
extern "C" u32 g_exe_00bfdb48;
extern "C" u32 g_exe_00bfdbb8;
extern "C" u32 g_exe_00bfdba8;
extern "C" u32 g_exe_00bfdbd4;
extern "C" u32 g_exe_00bfdbc4;
extern "C" u32 g_exe_00bfdc10;
extern "C" u32 g_exe_00bece58;
extern "C" s32 g_exe_00cc0bf4;
extern "C" float g_exe_00bf48a8;
extern "C" float g_exe_00bfa4b8;
extern "C" u32 g_exe_00bfe02c;
extern "C" u32 g_exe_00bfdf4c;
extern "C" u32 g_exe_00bfdfbc;
extern "C" u32 g_exe_00bfe094;
extern "C" u32 g_exe_00bfe10c;
extern "C" u32 g_exe_00bfdc2c;
extern "C" double g_exe_00bfbdc0;
extern "C" u32 g_exe_00c9d034;
extern "C" u32 g_exe_00c9d02c;
namespace exe_aa {

// FUNCTION: SpinTires.exe 0x00759070 ?At_9070@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9070(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759080 ?At_9080@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9080(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759110 ?At_9110@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9110(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759120 ?At_9120@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9120(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x007591c0 ?At_91c0@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_91c0(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759240 ?At_9240@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9240(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x007592c0 ?At_92c0@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_92c0(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759340 ?At_9340@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9340(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x007593c0 ?At_93c0@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_93c0(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759440 ?At_9440@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9440(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x007594c0 ?At_94c0@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_94c0(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759540 ?At_9540@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9540(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x007595c0 ?At_95c0@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_95c0(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759640 ?At_9640@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9640(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x007596c0 ?At_96c0@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_96c0(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759740 ?At_9740@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9740(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x007597c0 ?At_97c0@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_97c0(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759840 ?At_9840@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9840(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759850 ?At_9850@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9850(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x007598b0 ?At_98b0@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_98b0(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759900 ?At_9900@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9900(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759910 ?At_9910@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9910(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759990 ?At_9990@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9990(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759ac0 ?At_9ac0@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9ac0(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759ad0 ?At_9ad0@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9ad0(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759af0 ?At_9af0@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_9af0(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x0075f5c0 ?At_f5c0@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_f5c0(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x0075f6c0 ?At_f6c0@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_f6c0(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x0075f710 ?At_f710@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_f710(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x0075f780 ?At_f780@Vec4View@exe_aa@@QAEPAHH@Z size=12
s32* Vec4View::At_f780(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00759040 ?Reset_9040@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_9040() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x007590e0 ?Reset_90e0@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_90e0() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00759190 ?Reset_9190@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_9190() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00759210 ?Reset_9210@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_9210() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00759290 ?Reset_9290@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_9290() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00759310 ?Reset_9310@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_9310() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00759390 ?Reset_9390@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_9390() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00759410 ?Reset_9410@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_9410() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00759490 ?Reset_9490@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_9490() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00759510 ?Reset_9510@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_9510() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00759590 ?Reset_9590@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_9590() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00759610 ?Reset_9610@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_9610() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00759690 ?Reset_9690@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_9690() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00759710 ?Reset_9710@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_9710() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00759790 ?Reset_9790@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_9790() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00759810 ?Reset_9810@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_9810() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x007598d0 ?Reset_98d0@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_98d0() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00759a90 ?Reset_9a90@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_9a90() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075a140 ?Reset_a140@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_a140() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b830 ?Reset_b830@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_b830() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b850 ?Reset_b850@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_b850() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b880 ?Reset_b880@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_b880() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b8a0 ?Reset_b8a0@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_b8a0() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b8c0 ?Reset_b8c0@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_b8c0() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b8e0 ?Reset_b8e0@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_b8e0() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b900 ?Reset_b900@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_b900() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b920 ?Reset_b920@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_b920() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b940 ?Reset_b940@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_b940() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b960 ?Reset_b960@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_b960() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b980 ?Reset_b980@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_b980() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b9a0 ?Reset_b9a0@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_b9a0() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b9c0 ?Reset_b9c0@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_b9c0() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b9e0 ?Reset_b9e0@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_b9e0() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075ba00 ?Reset_ba00@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_ba00() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075ba20 ?Reset_ba20@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_ba20() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075ba40 ?Reset_ba40@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_ba40() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075ba60 ?Reset_ba60@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_ba60() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075ba80 ?Reset_ba80@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_ba80() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075baa0 ?Reset_baa0@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_baa0() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075bac0 ?Reset_bac0@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_bac0() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075bae0 ?Reset_bae0@Span3@exe_aa@@QAEPAU12@XZ size=23
Span3* Span3::Reset_bae0() {
    m_begin = 0;
    m_end = 0;
    m_cap = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00759b80 ?Get_9b80@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_9b80() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00759bd0 ?Get_9bd0@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_9bd0() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00759c20 ?Get_9c20@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_9c20() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00759c60 ?Get_9c60@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_9c60() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00759ca0 ?Get_9ca0@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_9ca0() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00759ce0 ?Get_9ce0@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_9ce0() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00759d20 ?Get_9d20@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_9d20() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00759d60 ?Get_9d60@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_9d60() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00759da0 ?Get_9da0@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_9da0() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00759de0 ?Get_9de0@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_9de0() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00759e20 ?Get_9e20@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_9e20() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00759e60 ?Get_9e60@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_9e60() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00759ea0 ?Get_9ea0@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_9ea0() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00759ee0 ?Get_9ee0@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_9ee0() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00759f20 ?Get_9f20@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_9f20() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00759f60 ?Get_9f60@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_9f60() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0075a080 ?Get_a080@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_a080() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0075a0e0 ?Get_a0e0@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_a0e0() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0075a1e0 ?Get_a1e0@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_a1e0() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0075a480 ?Get_a480@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_a480() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0075a4b0 ?Get_a4b0@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_a4b0() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0075a520 ?Get_a520@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_a520() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0075f970 ?Get_f970@Mask3@exe_aa@@QBEIXZ size=9
u32 Mask3::Get_f970() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0075a220 ?Clear_a220@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_a220() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075a250 ?Clear_a250@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_a250() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075a420 ?Clear_a420@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_a420() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075a450 ?Clear_a450@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_a450() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c080 ?Clear_c080@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c080() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c120 ?Clear_c120@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c120() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c5e0 ?Clear_c5e0@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c5e0() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c5f0 ?Clear_c5f0@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c5f0() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c600 ?Clear_c600@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c600() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c610 ?Clear_c610@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c610() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c620 ?Clear_c620@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c620() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c630 ?Clear_c630@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c630() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c640 ?Clear_c640@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c640() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c650 ?Clear_c650@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c650() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c660 ?Clear_c660@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c660() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c670 ?Clear_c670@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c670() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c680 ?Clear_c680@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c680() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c690 ?Clear_c690@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c690() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c6a0 ?Clear_c6a0@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c6a0() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c6b0 ?Clear_c6b0@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c6b0() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c6c0 ?Clear_c6c0@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c6c0() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075c6d0 ?Clear_c6d0@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_c6d0() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0075fe40 ?Clear_fe40@ClearAt4@exe_aa@@QAEXXZ size=8
void ClearAt4::Clear_fe40() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x00759090 ?Last_9090@DynArray4@exe_aa@@QAEPAHXZ size=10
s32* DynArray4::Last_9090() {
    return &m_data[m_count - 1];
}

// FUNCTION: SpinTires.exe 0x007590a0 ?Last_90a0@DynArray4@exe_aa@@QAEPAHXZ size=10
s32* DynArray4::Last_90a0() {
    return &m_data[m_count - 1];
}

// FUNCTION: SpinTires.exe 0x00759a00 ?Last_9a00@DynArray4@exe_aa@@QAEPAHXZ size=10
s32* DynArray4::Last_9a00() {
    return &m_data[m_count - 1];
}

// FUNCTION: SpinTires.exe 0x0075bb80 ?RemoveAt_bb80@DynArray4@exe_aa@@QAEXH@Z size=25
void DynArray4::RemoveAt_bb80(int index) {
    m_count--;
    if (m_count != index) {
        m_data[index] = m_data[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x0075bf20 ?RemoveAt_bf20@DynArray4@exe_aa@@QAEXH@Z size=25
void DynArray4::RemoveAt_bf20(int index) {
    m_count--;
    if (m_count != index) {
        m_data[index] = m_data[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x0075bf80 ?RemoveAt_bf80@DynArray4@exe_aa@@QAEXH@Z size=25
void DynArray4::RemoveAt_bf80(int index) {
    m_count--;
    if (m_count != index) {
        m_data[index] = m_data[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x00759140 ?Find_9140@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_9140(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x007591d0 ?Find_91d0@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_91d0(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00759250 ?Find_9250@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_9250(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x007592d0 ?Find_92d0@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_92d0(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00759350 ?Find_9350@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_9350(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x007593d0 ?Find_93d0@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_93d0(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00759450 ?Find_9450@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_9450(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x007594d0 ?Find_94d0@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_94d0(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00759550 ?Find_9550@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_9550(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x007595d0 ?Find_95d0@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_95d0(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00759650 ?Find_9650@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_9650(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x007596d0 ?Find_96d0@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_96d0(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00759750 ?Find_9750@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_9750(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x007597d0 ?Find_97d0@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_97d0(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00759870 ?Find_9870@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_9870(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00759930 ?Find_9930@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_9930(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x007599a0 ?Find_99a0@IntArray@exe_aa@@QAEHPBHHH@Z size=51
int IntArray::Find_99a0(const s32* value, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    for (int i = start; i < end; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00759fb0 ?Set_9fb0@TripleSet@exe_aa@@QAEPAU12@HHH@Z size=31
TripleSet* TripleSet::Set_9fb0(int a, int b, int c) {
    m0 = a;
    m4 = b;
    m8 = c | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075a010 ?Set_a010@TripleSet@exe_aa@@QAEPAU12@HHH@Z size=31
TripleSet* TripleSet::Set_a010(int a, int b, int c) {
    m0 = a;
    m4 = b;
    m8 = c | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075a050 ?Set_a050@TripleSet@exe_aa@@QAEPAU12@HHH@Z size=31
TripleSet* TripleSet::Set_a050(int a, int b, int c) {
    m0 = a;
    m4 = b;
    m8 = c | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075c400 ?Set_c400@TripleSet@exe_aa@@QAEPAU12@HHH@Z size=31
TripleSet* TripleSet::Set_c400(int a, int b, int c) {
    m0 = a;
    m4 = b;
    m8 = c | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075c420 ?Set_c420@TripleSet@exe_aa@@QAEPAU12@HHH@Z size=31
TripleSet* TripleSet::Set_c420(int a, int b, int c) {
    m0 = a;
    m4 = b;
    m8 = c | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075c440 ?Set_c440@TripleSet@exe_aa@@QAEPAU12@HHH@Z size=31
TripleSet* TripleSet::Set_c440(int a, int b, int c) {
    m0 = a;
    m4 = b;
    m8 = c | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00758c50 ?Set_8c50@Byte0@exe_aa@@QAEXD@Z size=9
void Byte0::Set_8c50(char value) {
    m0 = value;
}

// FUNCTION: SpinTires.exe 0x00758e30 ?Set_8e30@Byte0@exe_aa@@QAEXD@Z size=9
void Byte0::Set_8e30(char value) {
    m0 = value;
}

// FUNCTION: SpinTires.exe 0x00758e50 ?Set_8e50@Byte0@exe_aa@@QAEXD@Z size=9
void Byte0::Set_8e50(char value) {
    m0 = value;
}

// FUNCTION: SpinTires.exe 0x00758e70 ?Set_8e70@Byte0@exe_aa@@QAEXD@Z size=9
void Byte0::Set_8e70(char value) {
    m0 = value;
}

// FUNCTION: SpinTires.exe 0x00758e90 ?Set_8e90@Byte0@exe_aa@@QAEXD@Z size=9
void Byte0::Set_8e90(char value) {
    m0 = value;
}

// FUNCTION: SpinTires.exe 0x00758c30 ?SetRef_8c30@Byte0@exe_aa@@QAEAAU12@D@Z size=11
Byte0& Byte0::SetRef_8c30(char value) {
    m0 = value;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00758c40 ?SetRef_8c40@Byte0@exe_aa@@QAEAAU12@D@Z size=11
Byte0& Byte0::SetRef_8c40(char value) {
    m0 = value;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00758e10 ?SetRef_8e10@Byte0@exe_aa@@QAEAAU12@D@Z size=11
Byte0& Byte0::SetRef_8e10(char value) {
    m0 = value;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0075b290 ?SetRef_b290@Byte0@exe_aa@@QAEAAU12@D@Z size=11
Byte0& Byte0::SetRef_b290(char value) {
    m0 = value;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0075a0d0 ?Get_a0d0@Word6@exe_aa@@QBEHXZ size=10
int Word6::Get_a0d0() const {
    return m6 & 0x3fff;
}

// FUNCTION: SpinTires.exe 0x0075f7a0 ?Get_f7a0@Word6@exe_aa@@QBEHXZ size=10
int Word6::Get_f7a0() const {
    return m6 & 0x3fff;
}

// FUNCTION: SpinTires.exe 0x0075f800 ?Get_f800@Word6@exe_aa@@QBEHXZ size=10
int Word6::Get_f800() const {
    return m6 & 0x3fff;
}

// FUNCTION: SpinTires.exe 0x0075f9b0 ?Get_f9b0@Word6@exe_aa@@QBEHXZ size=10
int Word6::Get_f9b0() const {
    return m6 & 0x3fff;
}

// FUNCTION: SpinTires.exe 0x0075f9c0 ?Get_f9c0@Word6@exe_aa@@QBEHXZ size=10
int Word6::Get_f9c0() const {
    return m6 & 0x3fff;
}

// FUNCTION: SpinTires.exe 0x0075f5a0 ?Init_f5a0@InitWord@exe_aa@@QAEAAU12@XZ size=24
InitWord& InitWord::Init_f5a0() {
    m0 = 0;
    m4 = 0;
    m6 = 0x8000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0075f600 ?Init_f600@InitWord@exe_aa@@QAEAAU12@XZ size=24
InitWord& InitWord::Init_f600() {
    m0 = 0;
    m4 = 0;
    m6 = 0x8000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0075f630 ?Init_f630@InitWord@exe_aa@@QAEAAU12@XZ size=24
InitWord& InitWord::Init_f630() {
    m0 = 0;
    m4 = 0;
    m6 = 0x8000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0075f920 ?Init_f920@InitWord@exe_aa@@QAEAAU12@XZ size=24
InitWord& InitWord::Init_f920() {
    m0 = 0;
    m4 = 0;
    m6 = 0x8000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0075f940 ?Init_f940@InitWord@exe_aa@@QAEAAU12@XZ size=24
InitWord& InitWord::Init_f940() {
    m0 = 0;
    m4 = 0;
    m6 = 0x8000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00758b80 ?Eq_8b80@CmpByte@exe_aa@@QAEPADPADD@Z size=18
char* CmpByte::Eq_8b80(char* out, char other) {
    *out = m0 == other;
    return out;
}

// FUNCTION: SpinTires.exe 0x00758c80 ?Eq_8c80@CmpByte@exe_aa@@QAEPADPADD@Z size=18
char* CmpByte::Eq_8c80(char* out, char other) {
    *out = m0 == other;
    return out;
}

// FUNCTION: SpinTires.exe 0x00758d10 ?Eq_8d10@CmpByte@exe_aa@@QAEPADPADD@Z size=18
char* CmpByte::Eq_8d10(char* out, char other) {
    *out = m0 == other;
    return out;
}

// FUNCTION: SpinTires.exe 0x00758ca0 ?Ne_8ca0@CmpByte@exe_aa@@QAEPADPADD@Z size=18
char* CmpByte::Ne_8ca0(char* out, char other) {
    *out = m0 != other;
    return out;
}

// FUNCTION: SpinTires.exe 0x00758cd0 ?Ne_8cd0@CmpByte@exe_aa@@QAEPADPADD@Z size=18
char* CmpByte::Ne_8cd0(char* out, char other) {
    *out = m0 != other;
    return out;
}

// FUNCTION: SpinTires.exe 0x00758d40 ?Ne_8d40@CmpByte@exe_aa@@QAEPADPADD@Z size=18
char* CmpByte::Ne_8d40(char* out, char other) {
    *out = m0 != other;
    return out;
}

// FUNCTION: SpinTires.exe 0x00758eb0 ?IsEmpty_8eb0@SpanWords@exe_aa@@QAEPADPAD@Z size=17
char* SpanWords::IsEmpty_8eb0(char* out) {
    *out = m_end != m_begin;
    return out;
}

// FUNCTION: SpinTires.exe 0x00758ed0 ?IsEmpty_8ed0@SpanWords@exe_aa@@QAEPADPAD@Z size=17
char* SpanWords::IsEmpty_8ed0(char* out) {
    *out = m_end != m_begin;
    return out;
}

// FUNCTION: SpinTires.exe 0x00758ef0 ?IsEmpty_8ef0@SpanWords@exe_aa@@QAEPADPAD@Z size=17
char* SpanWords::IsEmpty_8ef0(char* out) {
    *out = m_end != m_begin;
    return out;
}

// FUNCTION: SpinTires.exe 0x00758fd0 ?Clear_8fd0@Clear0@exe_aa@@QAEAAU12@XZ size=9
Clear0& Clear0::Clear_8fd0() {
    m0 = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0075b0d0 ?Clear_b0d0@Clear0@exe_aa@@QAEAAU12@XZ size=9
Clear0& Clear0::Clear_b0d0() {
    m0 = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0075f680 ?Clear_f680@Clear0@exe_aa@@QAEAAU12@XZ size=9
Clear0& Clear0::Clear_f680() {
    m0 = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00759ba0 _fill4_9ba0 size=33
void fill4_9ba0(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00759bf0 _fill4_9bf0 size=33
void fill4_9bf0(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00759c30 _fill4_9c30 size=33
void fill4_9c30(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00759c70 _fill4_9c70 size=33
void fill4_9c70(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00759cb0 _fill4_9cb0 size=33
void fill4_9cb0(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00759cf0 _fill4_9cf0 size=33
void fill4_9cf0(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00759d30 _fill4_9d30 size=33
void fill4_9d30(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00759d70 _fill4_9d70 size=33
void fill4_9d70(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00759db0 _fill4_9db0 size=33
void fill4_9db0(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00759df0 _fill4_9df0 size=33
void fill4_9df0(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00759e30 _fill4_9e30 size=33
void fill4_9e30(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00759e70 _fill4_9e70 size=33
void fill4_9e70(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00759eb0 _fill4_9eb0 size=33
void fill4_9eb0(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00759ef0 _fill4_9ef0 size=33
void fill4_9ef0(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00759f30 _fill4_9f30 size=33
void fill4_9f30(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00759f80 _fill4_9f80 size=33
void fill4_9f80(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x0075a0a0 _fill4_a0a0 size=33
void fill4_a0a0(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x0075a100 _fill4_a100 size=33
void fill4_a100(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x0075a1f0 _fill4_a1f0 size=33
void fill4_a1f0(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00758840 ?Set_8840@Set8@exe_aa@@QAEXH@Z size=10
void Set8::Set_8840(int value) {
    m8 = value;
}

// FUNCTION: SpinTires.exe 0x007588c0 ?Set_88c0@Set8@exe_aa@@QAEXH@Z size=10
void Set8::Set_88c0(int value) {
    m8 = value;
}

// FUNCTION: SpinTires.exe 0x0075bb30 ?Sub_bb30@Sub4@exe_aa@@QAEXH@Z size=10
void Sub4::Sub_bb30(int value) {
    m4 -= value;
}

// FUNCTION: SpinTires.exe 0x0075c090 ?Sub_c090@Sub4@exe_aa@@QAEXH@Z size=10
void Sub4::Sub_c090(int value) {
    m4 -= value;
}

// FUNCTION: SpinTires.exe 0x0075c180 ?Set_c180@Set4@exe_aa@@QAEXH@Z size=10
void Set4::Set_c180(int value) {
    m4 = value;
}

// FUNCTION: SpinTires.exe 0x00758d80 ?Set_8d80@Set0@exe_aa@@QAEXH@Z size=9
void Set0::Set_8d80(int value) {
    m0 = value;
}

// FUNCTION: SpinTires.exe 0x0075f590 ?Set_f590@Set0Ref@exe_aa@@QAEAAU12@H@Z size=11
Set0Ref& Set0Ref::Set_f590(int value) {
    m0 = value;
    return *this;
}

// FUNCTION: SpinTires.exe 0x007590d0 ?End_90d0@DynArray4@exe_aa@@QAEPAHXZ size=9
s32* DynArray4::End_90d0() {
    return &m_data[m_count];
}

// FUNCTION: SpinTires.exe 0x0075f910 _hash3_f910 size=13
int hash3_f910(int a, int b, int c) {
    return a ^ b ^ c;
}

// FUNCTION: SpinTires.exe 0x0075fbd0 ?Hash_fbd0@Hash14@exe_aa@@QAEHH@Z size=13
int Hash14::Hash_fbd0(int value) {
    return m18 ^ m14 ^ value;
}

// FUNCTION: SpinTires.exe 0x0075e500 _mask94_e500 size=14
u32 mask94_e500(const Mask94* obj) {
    return obj->m94 & ~1u;
}

// FUNCTION: SpinTires.exe 0x0075e790 ?Total_e790@TotalAC@exe_aa@@QBEHXZ size=14
int TotalAC::Total_e790() const {
    return m_ac + m_b4;
}

// FUNCTION: SpinTires.exe 0x0075f820 ?Get_f820@Words10@exe_aa@@QAEHH@Z size=15
int Words10::Get_f820(int index) {
    return m_words[index] & 0x7f;
}

// FUNCTION: SpinTires.exe 0x0075e4a0 ?Set_e4a0@CopyWord2@exe_aa@@QAEAAU12@PBUWordSource@2@@Z size=16
CopyWord2& CopyWord2::Set_e4a0(const WordSource* src) {
    m0 = src->m2;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0075c760 ?Clear_c760@Clear88@exe_aa@@QAEAAU12@XZ size=17
Clear88& Clear88::Clear_c760() {
    m88 = 0;
    m_e4 = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00758d90 ?Eq_8d90@EqWord@exe_aa@@QAEPADPADH@Z size=18
char* EqWord::Eq_8d90(char* out, int value) {
    *out = m0 == value;
    return out;
}

// FUNCTION: SpinTires.exe 0x0075c190 ?Advance_c190@PackPos@exe_aa@@QAEHH@Z size=20
int PackPos::Advance_c190(int delta) {
    int pos = m_pos;
    m_pos = pos + delta;
    return m_base + (pos << 5);
}

// FUNCTION: SpinTires.exe 0x00758670 ?Set_8670@Grid8@exe_aa@@QAEXHHH@Z size=21
void Grid8::Set_8670(int value, int row, int column) {
    m_grid[row * 8 + column] = value;
}

// FUNCTION: SpinTires.exe 0x0075c130 ?PushBack_c130@VecPush@exe_aa@@QAEPAHPBH@Z size=22
s32* VecPush::PushBack_c130(const s32* value) {
    s32* p = &m_data[m_count];
    *p = *value;
    m_count++;
    return p;
}

// FUNCTION: SpinTires.exe 0x0075a170 ?Set_a170@Triple3@exe_aa@@QAEXHHH@Z size=23
void Triple3::Set_a170(int a, int b, int c) {
    m0 = a;
    m4 = b;
    m8 = c;
}

// FUNCTION: SpinTires.exe 0x0075f890 ?Init_f890@InitWord01@exe_aa@@QAEAAU12@XZ size=23
InitWord01& InitWord01::Init_f890() {
    m0 = 0;
    m4 = 0;
    m6 = 3;
    m7 = 1;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0074b5a0 _set2_b5a0@8 size=24
void __stdcall set2_b5a0(Set2Obj* obj, const u8* src) {
    obj->m38 = src[0];
    obj->m3c = src[1];
}

// FUNCTION: SpinTires.exe 0x0074b970 ?Count_b970@PtrSpan48@exe_aa@@QBEHXZ size=25
int PtrSpan48::Count_b970() const {
    return ((char*)m_end - (char*)&m_start) / 48;
}

// FUNCTION: SpinTires.exe 0x0075b270 _skipNodes_b270 size=26
Node26* skipNodes_b270(Node26* node) {
    node = node->m_next;
    while (node->m_key >= 0x1a) {
        node = node->m_next2;
    }
    return node;
}

// FUNCTION: SpinTires.exe 0x00744780 _leFloat_4780 size=28
bool leFloat_4780(float a, const float* b) {
    return a <= *b;
}

// FUNCTION: SpinTires.exe 0x007511a0 ?Set_11a0@SetFour2@exe_aa@@QAEXPBH@Z size=30
void SetFour2::Set_11a0(const s32* values) {
    m10 = values[0];
    m14 = values[1];
    m18 = values[2];
    m1c = values[3];
}

// FUNCTION: SpinTires.exe 0x00759a20 ?RemoveAt_9a20@WordArray4@exe_aa@@QAEXH@Z size=31
void WordArray4::RemoveAt_9a20(int index) {
    m_count += -1;
    m_data[index] = m_data[m_count];
}

// FUNCTION: SpinTires.exe 0x00759b20 _copy4_9b20 size=34
void copy4_9b20(int* dst, const int* src, int count) {
    for (int i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x00759fe0 _copy4b_9fe0 size=34
void copy4b_9fe0(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x0075a670 ?Set_a670@RectSet@exe_aa@@QAEAAU12@DDFD@Z size=43
RectSet& RectSet::Set_a670(char x, char y, short w, char h) {
    m0 = y;
    m1 = x;
    m2 = h;
    m4 = w;
    m6 = -1;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0075ac00 ?Set_ac00@TagSetA@exe_aa@@QAEAAU12@DF@Z size=51
TagSetA& TagSetA::Set_ac00(char a, short b) {
    m0 = a;
    m1 = 2;
    m2 = 2;
    m4 = b;
    m6 = -1;
    m10 = 0;
    m1c = 0;
    m14 = 0;
    m18 = 0;
    return *this;
}

// Residue: target `mov dx, [esp+0x8]` vs base `mov eax, ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x0075add0 ?Set_add0@TagSetB@exe_aa@@QAEAAU12@DF@Z size=52
TagSetB& TagSetB::Set_add0(char a, short b) {
    m0 = a;
    m1 = 3;
    m2 = 2;
    m6 = -1;
    m4 = b;
    m10 = 0;
    m18 = 0;
    m2 = 1;
    m14 = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00744740 ?Get_4740@Vec3Out@exe_aa@@QAEXHPAM@Z size=51
void Vec3Out::Get_4740(int index, float* out) {
    float a = m_y[index];
    float b = m_z[index];
    float c = m_x[index];
    out[0] = c;
    out[1] = a;
    out[2] = b;
    out[3] = 0.0f;
}

// FUNCTION: SpinTires.exe 0x00758660 ?Init_8660@VtInit80@exe_aa@@QAEAAU12@XZ size=9
// RELOC: 0x4 DIR32 _g_exe_00bfdb80
VtInit80& VtInit80::Init_8660() {
    m_vt = &g_exe_00bfdb80;
    return *this;
}

// FUNCTION: SpinTires.exe 0x007586f0 ?Init_86f0@VtInit90@exe_aa@@QAEAAU12@XZ size=9
// RELOC: 0x4 DIR32 _g_exe_00bfdb90
VtInit90& VtInit90::Init_86f0() {
    m_vt = &g_exe_00bfdb90;
    return *this;
}

// FUNCTION: SpinTires.exe 0x007416a0 _tableAt_16a0 size=12
// RELOC: 0x7 DIR32 _g_exe_00bfbcca
int tableAt_16a0(int index) {
    return g_exe_00bfbcca[index];
}

// FUNCTION: SpinTires.exe 0x007416b0 _tableAt2_16b0 size=12
// RELOC: 0x7 DIR32 _g_exe_00bfbcc8
int tableAt2_16b0(int index) {
    return g_exe_00bfbcc8[index];
}

// FUNCTION: SpinTires.exe 0x00758690 ?Init_8690@FloatInit@exe_aa@@QAEAAU12@XZ size=18
// RELOC: 0x2 DIR32 _g_exe_00bf0c8c
FloatInit& FloatInit::Init_8690() {
    m0 = g_exe_00bf0c8c;
    m4 = 0x14;
    return *this;
}

// Residue: target `mov dword ptr [eax+0x8], 0x0` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x0075aa20 ?Init_aa20@FloatInit2@exe_aa@@QAEAAU12@XZ size=19
// RELOC: 0x2 DIR32 _g_exe_00beff60
FloatInit2& FloatInit2::Init_aa20() {
    m60 = g_exe_00beff60;
    m8 = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00758700 ?Init_8700@VtZero40@exe_aa@@QAEAAU12@XZ size=20
// RELOC: 0x6 DIR32 _g_exe_00bfdb9c
VtZero40& VtZero40::Init_8700() {
    m_vt = &g_exe_00bfdb9c;
    m40 = 0;
    m44 = 0;
    m48 = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0075aa90 ?Init_aa90@VtZero30@exe_aa@@QAEAAU12@XZ size=20
// RELOC: 0x6 DIR32 _g_exe_00bfdc20
VtZero30& VtZero30::Init_aa90() {
    m_vt = &g_exe_00bfdc20;
    m30 = 0;
    m34 = 0;
    m38 = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00758600 ?Init_8600@VtWord6@exe_aa@@QAEAAU12@XZ size=18
// RELOC: 0xd DIR32 _g_exe_00bfdb70
VtWord6& VtWord6::Init_8600() {
    m6 = 1;
    m_vt = &g_exe_00bfdb70;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00758560 ?Init_8560@VtWord6b@exe_aa@@QAEAAU12@XZ size=25
// RELOC: 0x14 DIR32 _g_exe_00bfdb48
VtWord6b& VtWord6b::Init_8560() {
    m6 = 1;
    m8 = 3;
    m_vt = &g_exe_00bfdb48;
    return *this;
}

// Residue: target `mov dword ptr [eax+0x8], _g_exe_00bfdb80` vs base `mov dword ptr [eax], _g_exe_00bfdbb8` (referent).
// FUNCTION: SpinTires.exe 0x00758850 ?Init_8850@TwoVtA@exe_aa@@QAEAAU12@XZ size=32
// RELOC: 0xe DIR32 _g_exe_00bfdb80
// RELOC: 0x14 DIR32 _g_exe_00bfdbb8
// RELOC: 0x1b DIR32 _g_exe_00bfdba8
TwoVtA& TwoVtA::Init_8850() {
    m6 = 1;
    m_vt8 = &g_exe_00bfdb80;
    m_vt0 = &g_exe_00bfdbb8;
    m_vt8 = &g_exe_00bfdba8;
    return *this;
}

// Residue: target `mov dword ptr [eax+0x8], _g_exe_00bfdb80` vs base `mov dword ptr [eax], _g_exe_00bfdbd4` (referent).
// FUNCTION: SpinTires.exe 0x00758880 ?Init_8880@TwoVtB@exe_aa@@QAEAAU12@XZ size=32
// RELOC: 0xe DIR32 _g_exe_00bfdb80
// RELOC: 0x14 DIR32 _g_exe_00bfdbd4
// RELOC: 0x1b DIR32 _g_exe_00bfdbc4
TwoVtB& TwoVtB::Init_8880() {
    m6 = 1;
    m_vt8 = &g_exe_00bfdb80;
    m_vt0 = &g_exe_00bfdbd4;
    m_vt8 = &g_exe_00bfdbc4;
    return *this;
}

// Residue: target `mov [eax+0x6], cx` vs base `mov edx, ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x0075a7e0 ?Init_a7e0@VtWordE@exe_aa@@QAEAAU12@XZ size=38
// RELOC: 0xd DIR32 _g_exe_00bfdc10
// RELOC: 0x21 DIR32 _g_exe_00bfdb48
VtWordE& VtWordE::Init_a7e0() {
    m6 = 1;
    m_vt0 = &g_exe_00bfdc10;
    m_e = 1;
    m10 = 3;
    m_vt8 = &g_exe_00bfdb48;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0075a820 ?Init_a820@DualVtSame@exe_aa@@QAEXXZ size=14
// RELOC: 0x3 DIR32 _g_exe_00bece58
// RELOC: 0x9 DIR32 _g_exe_00bece58
void DualVtSame::Init_a820() {
    m_vt8 = &g_exe_00bece58;
    m_vt0 = &g_exe_00bece58;
}

// FUNCTION: SpinTires.exe 0x00758870 ?Init_8870@DualVtAB@exe_aa@@QAEXXZ size=14
// RELOC: 0x3 DIR32 _g_exe_00bfdb80
// RELOC: 0x9 DIR32 _g_exe_00bece58
void DualVtAB::Init_8870() {
    m_vt8 = &g_exe_00bfdb80;
    m_vt0 = &g_exe_00bece58;
}

// FUNCTION: SpinTires.exe 0x007588a0 ?Init_88a0@DualVtAB@exe_aa@@QAEXXZ size=14
// RELOC: 0x3 DIR32 _g_exe_00bfdb80
// RELOC: 0x9 DIR32 _g_exe_00bece58
void DualVtAB::Init_88a0() {
    m_vt8 = &g_exe_00bfdb80;
    m_vt0 = &g_exe_00bece58;
}

// FUNCTION: SpinTires.exe 0x00759a80 ?At_9a80@Rec48Array@exe_aa@@QAEPAURecord48@2@H@Z size=15
Record48* Rec48Array::At_9a80(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x0075f620 ?At_f620@Rec48Array@exe_aa@@QAEPAURecord48@2@H@Z size=15
Record48* Rec48Array::At_f620(int index) {
    return &m_data[index];
}

// FUNCTION: SpinTires.exe 0x00741720 _absFloat_1720 size=15
float absFloat_1720(float value) {
    value = fabsf(value);
    return value;
}

// FUNCTION: SpinTires.exe 0x007456d0 _absFloat_56d0 size=15
float absFloat_56d0(float value) {
    value = fabsf(value);
    return value;
}

// FUNCTION: SpinTires.exe 0x007514c0 ?IsActive_14c0@ActiveFlag@exe_aa@@QBE_NXZ size=32
// RELOC: 0x10 DIR32 _g_exe_00cc0bf4
bool ActiveFlag::IsActive_14c0() const {
    return (m_b0 & 0x8000) || g_exe_00cc0bf4 == 0;
}

// FUNCTION: SpinTires.exe 0x0075aea0 _nameOf_aea0 size=20
char* nameOf_aea0(char* obj) {
    if (obj[0x18] == 2) {
        return obj + (signed char)obj[0x10];
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x0075d4d0 ?Init20_d4d0@SmallVecInit@exe_aa@@QAEAAU12@PAX@Z size=24
SmallVecInit& SmallVecInit::Init20_d4d0(void* value) {
    m_first = m_buf;
    m_last = value;
    m_end = 0x80000020;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0075d4f0 ?Init80_d4f0@SmallVecInit@exe_aa@@QAEAAU12@PAX@Z size=24
SmallVecInit& SmallVecInit::Init80_d4f0(void* value) {
    m_first = m_buf;
    m_last = value;
    m_end = 0x80000080;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0075d5d0 ?Init40_d5d0@SmallVecInit@exe_aa@@QAEAAU12@PAX@Z size=24
SmallVecInit& SmallVecInit::Init40_d5d0(void* value) {
    m_first = m_buf;
    m_last = value;
    m_end = 0x80000004;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00758950 ?IsDefault_8950@Default20@exe_aa@@QAEPADPAD@Z size=21
char* Default20::IsDefault_8950(char* out) {
    *out = m20 == 0xffff;
    return out;
}

// FUNCTION: SpinTires.exe 0x0074b650 ?IsFull_b650@Full21@exe_aa@@QAEPADPAD@Z size=16
char* Full21::IsFull_b650(char* out) {
    *out = m21 >= 8;
    return out;
}

// FUNCTION: SpinTires.exe 0x0075f650 ?IsZero_f650@ZeroWord4@exe_aa@@QAEPADPAD@Z size=17
char* ZeroWord4::IsZero_f650(char* out) {
    *out = m4 == 0;
    return out;
}

// FUNCTION: SpinTires.exe 0x0075b250 ?IsFive_b250@Eq5@exe_aa@@QAEPADPAD@Z size=19
char* Eq5::IsFive_b250(char* out) {
    *out = m_e8 == 5;
    return out;
}

// Residue: target `mov byte ptr [ecx+0x22], 0x0` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00745290 ?RemoveAt_5290@ByteCount@exe_aa@@QAEXH@Z size=25
void ByteCount::RemoveAt_5290(int index) {
    m_flag2 = 0;
    s32 last = m_data[m_count - 1];
    m_data[index] = last;
    m_count--;
}

// Residue: target `je short 0x19` vs base `je short 0x18` (control-flow).
// FUNCTION: SpinTires.exe 0x0075fe10 ?IsSpecial_fe10@SpecialE8@exe_aa@@QAEPADPAD@Z size=36
char* SpecialE8::IsSpecial_fe10(char* out) {
    if (m_e8 == 5 || m_e8 == 4) {
        *out = 1;
        return out;
    }
    *out = 0;
    return out;
}

// FUNCTION: SpinTires.exe 0x0075e660 ?Get_e660@PtrC8@exe_aa@@QAEPADPAD@Z size=38
char* PtrC8::Get_e660(char* out) {
    if (m_c8 == 0) {
        *out = 0;
        return out;
    }
    *out = (m_c8->m26 >> 2) & 3;
    return out;
}

// Residue: target `<nop>` vs base `fstp dword ptr [eax+0x4], st` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x0075fb10 ?Init_fb10@FloatBits3@exe_aa@@QAEAAU12@XZ size=38
// RELOC: 0xa DIR32 _g_exe_00bf48a8
// RELOC: 0x1d DIR32 _g_exe_00bfa4b8
FloatBits3& FloatBits3::Init_fb10() {
    FloatBits tmp;
    tmp.m_f = 0.0f;
    m4 = g_exe_00bf48a8;
    m0.m_w[1] = (u16)(tmp.m_i >> 16);
    m8 = g_exe_00bfa4b8;
    return *this;
}

// FUNCTION: SpinTires.exe 0x0075fbe0 ?Init_fbe0@VtPtr11e@exe_aa@@QAEAAU12@H@Z size=38
// RELOC: 0x9 DIR32 _g_exe_00bfe02c
VtPtr11e& VtPtr11e::Init_fbe0(int count) {
    m_vt = &g_exe_00bfe02c;
    if (count == 0) {
        return *this;
    }
    union { float f; s32 i; } one;
    one.f = 1.0f;
    m_w11e = (u16)(one.i >> 16);
    return *this;
}

// Referent: both vtable stores target m_vt (+0); residual is store hoisting above `je` (81.8%).
// FUNCTION: SpinTires.exe 0x0075fcb0 ?Init_fcb0@VtPtr11eB@exe_aa@@QAEAAU12@H@Z size=44
// RELOC: 0x9 DIR32 _g_exe_00bfe02c
// RELOC: 0x25 DIR32 _g_exe_00bfdf4c
VtPtr11eB& VtPtr11eB::Init_fcb0(int count) {
    u32** view = &m_vt;
    *view = &g_exe_00bfe02c;
    if (count != 0) {
        union { float f; s32 i; } one;
        one.f = 1.0f;
        m_w11e = (u16)(one.i >> 16);
    }
    *view = &g_exe_00bfdf4c;
    return *this;
}

// Referent: both vtable stores target m_vt (+0); residual is store hoisting above `je` (81.8%).
// FUNCTION: SpinTires.exe 0x0075fd50 ?Init_fd50@VtPtr11eC@exe_aa@@QAEAAU12@H@Z size=44
// RELOC: 0x9 DIR32 _g_exe_00bfe02c
// RELOC: 0x25 DIR32 _g_exe_00bfdfbc
VtPtr11eC& VtPtr11eC::Init_fd50(int count) {
    u32** view = &m_vt;
    *view = &g_exe_00bfe02c;
    if (count != 0) {
        union { float f; s32 i; } one;
        one.f = 1.0f;
        m_w11e = (u16)(one.i >> 16);
    }
    *view = &g_exe_00bfdfbc;
    return *this;
}

// Referent: both vtable stores target m_vt (+0); residual is store hoisting above `je` (81.8%).
// FUNCTION: SpinTires.exe 0x0075feb0 ?Init_feb0@VtPtr11eD@exe_aa@@QAEAAU12@H@Z size=44
// RELOC: 0x9 DIR32 _g_exe_00bfe02c
// RELOC: 0x25 DIR32 _g_exe_00bfe094
VtPtr11eD& VtPtr11eD::Init_feb0(int count) {
    u32** view = &m_vt;
    *view = &g_exe_00bfe02c;
    if (count != 0) {
        union { float f; s32 i; } one;
        one.f = 1.0f;
        m_w11e = (u16)(one.i >> 16);
    }
    *view = &g_exe_00bfe094;
    return *this;
}

// Referent: both vtable stores target m_vt (+0); residual is store hoisting above `je` (81.8%).
// FUNCTION: SpinTires.exe 0x0075ff60 ?Init_ff60@VtPtr11eE@exe_aa@@QAEAAU12@H@Z size=44
// RELOC: 0x9 DIR32 _g_exe_00bfe02c
// RELOC: 0x25 DIR32 _g_exe_00bfe10c
VtPtr11eE& VtPtr11eE::Init_ff60(int count) {
    u32** view = &m_vt;
    *view = &g_exe_00bfe02c;
    if (count != 0) {
        union { float f; s32 i; } one;
        one.f = 1.0f;
        m_w11e = (u16)(one.i >> 16);
    }
    *view = &g_exe_00bfe10c;
    return *this;
}

// FUNCTION: SpinTires.exe 0x007451b0 ?Clear_51b0@ClearWord2@exe_aa@@QAEAAU12@XZ size=9
ClearWord2& ClearWord2::Clear_51b0() {
    m2 = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x007510d0 ?Init_10d0@Init70@exe_aa@@QAEAAU12@XZ size=9
Init70& Init70::Init_10d0() {
    m0 = 0x46;
    return *this;
}

// FUNCTION: SpinTires.exe 0x007452c0 ?Set_52c0@Byte22@exe_aa@@QAEXD@Z size=10
void Byte22::Set_52c0(char value) {
    m22 = value;
}

// FUNCTION: SpinTires.exe 0x00758a50 ?Set_8a50@Byte40@exe_aa@@QAEXD@Z size=10
void Byte40::Set_8a50(char value) {
    m40 = value;
}

// FUNCTION: SpinTires.exe 0x007452b0 ?Get_52b0@Byte22Get@exe_aa@@QAEPADPAD@Z size=12
char* Byte22Get::Get_52b0(char* out) {
    *out = m22;
    return out;
}

// FUNCTION: SpinTires.exe 0x00758a40 ?Get_8a40@Byte40Get@exe_aa@@QAEPADPAD@Z size=12
char* Byte40Get::Get_8a40(char* out) {
    *out = m40;
    return out;
}

// FUNCTION: SpinTires.exe 0x0075a9e0 ?Clear_a9e0@Clear8_64@exe_aa@@QAEAAU12@XZ size=11
Clear8_64& Clear8_64::Clear_a9e0() {
    m8 = 0;
    m64 = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x007587d0 ?Sum_87d0@Sum94@exe_aa@@QBEHXZ size=13
int Sum94::Sum_87d0() const {
    return m98 + m94;
}

// FUNCTION: SpinTires.exe 0x007587e0 ?Set_87e0@Byte9C@exe_aa@@QAEXD@Z size=13
void Byte9C::Set_87e0(char value) {
    m9c = value;
}

// FUNCTION: SpinTires.exe 0x007587f0 ?Set_87f0@Byte9D@exe_aa@@QAEXD@Z size=13
void Byte9D::Set_87f0(char value) {
    m9d = value;
}

// Residue: target `mov dword ptr [eax], 0x2c` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x0075ab70 ?Init_ab70@VtFloat80@exe_aa@@QAEAAU12@XZ size=28
// RELOC: 0x2 DIR32 _g_exe_00beff60
// RELOC: 0xb DIR32 _g_exe_00bfdc2c
VtFloat80& VtFloat80::Init_ab70() {
    m80 = g_exe_00beff60;
    m_vt = &g_exe_00bfdc2c;
    m28 = 0;
    return *this;
}

// Residue: target `<nop>` vs base `xor edx, edx` (register/schedule).
// FUNCTION: SpinTires.exe 0x00745200 ?Clear_5200@WideClear@exe_aa@@QAEAAU12@XZ size=50
WideClear& WideClear::Clear_5200() {
    m2 = 0;
    ma = 0;
    m12 = 0;
    m1a = 0;
    m6 = 0;
    me = 0;
    m16 = 0;
    m1e = 0;
    m21 = 0;
    m20 = 0;
    m22 = 0;
    return *this;
}

// Residue: target `push ecx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00741660 _dot3_1660 size=57
float dot3_1660(const float* a, const float* b) {
    return a[1] * b[1] + a[0] * b[0] + a[2] * b[2];
}

// FUNCTION: SpinTires.exe 0x0075e7a0 ?At_e7a0@SplitArray@exe_aa@@QAEHH@Z size=47
int SplitArray::At_e7a0(int index) {
    if (index < m_inlineCount) {
        return m_inline[index].m_id;
    }
    return m_extra[index - m_inlineCount];
}

// FUNCTION: SpinTires.exe 0x0075e7d0 ?At_e7d0@SplitArray@exe_aa@@QAEHH@Z size=47
int SplitArray::At_e7d0(int index) {
    if (index < m_inlineCount) {
        return m_inline[index].m_id;
    }
    return m_extra[index - m_inlineCount];
}

// Residue: target `push ebp` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x0074b5d0 _unpackColor_b5d0 size=119
// RELOC: 0x1f DIR32 _g_exe_00bfbdc0
void unpackColor_b5d0(u32 color, float* out) {
    out[0] = ((int)(color & 0xff) - 0x80) * g_exe_00bfbdc0;
    out[1] = ((int)((color >> 8) & 0xff) - 0x80) * g_exe_00bfbdc0;
    out[2] = ((int)((color >> 16) & 0xff) - 0x80) * g_exe_00bfbdc0;
    out[3] = ((int)(color >> 24) - 0x80) * g_exe_00bfbdc0;
}

// FUNCTION: SpinTires.exe 0x00750750 _empty_0750 size=1
void empty_0750() {
}

// FUNCTION: SpinTires.exe 0x00750770 _empty_0770 size=1
void empty_0770() {
}

// FUNCTION: SpinTires.exe 0x00750790 _empty_0790 size=1
void empty_0790() {
}

// FUNCTION: SpinTires.exe 0x007507b0 _empty_07b0 size=1
void empty_07b0() {
}

// FUNCTION: SpinTires.exe 0x007507f0 _empty_07f0 size=1
void empty_07f0() {
}

// FUNCTION: SpinTires.exe 0x00750810 _empty_0810 size=1
void empty_0810() {
}

// FUNCTION: SpinTires.exe 0x00750830 _empty_0830 size=1
void empty_0830() {
}

// FUNCTION: SpinTires.exe 0x00750850 _empty_0850 size=1
void empty_0850() {
}

// FUNCTION: SpinTires.exe 0x00750870 _empty_0870 size=1
void empty_0870() {
}

// FUNCTION: SpinTires.exe 0x00750890 _empty_0890 size=1
void empty_0890() {
}

// FUNCTION: SpinTires.exe 0x007508b0 _empty_08b0 size=1
void empty_08b0() {
}

// FUNCTION: SpinTires.exe 0x007508d0 _empty_08d0 size=1
void empty_08d0() {
}

// FUNCTION: SpinTires.exe 0x007508f0 _empty_08f0 size=1
void empty_08f0() {
}

// FUNCTION: SpinTires.exe 0x00750910 _empty_0910 size=1
void empty_0910() {
}

// FUNCTION: SpinTires.exe 0x00750930 _empty_0930 size=1
void empty_0930() {
}

// FUNCTION: SpinTires.exe 0x00750950 _empty_0950 size=1
void empty_0950() {
}

// FUNCTION: SpinTires.exe 0x00750970 _empty_0970 size=1
void empty_0970() {
}

// FUNCTION: SpinTires.exe 0x00750990 _empty_0990 size=1
void empty_0990() {
}

// FUNCTION: SpinTires.exe 0x007509b0 _empty_09b0 size=1
void empty_09b0() {
}

// FUNCTION: SpinTires.exe 0x007509d0 _empty_09d0 size=1
void empty_09d0() {
}

// FUNCTION: SpinTires.exe 0x007509f0 _empty_09f0 size=1
void empty_09f0() {
}

// FUNCTION: SpinTires.exe 0x00750a10 _empty_0a10 size=1
void empty_0a10() {
}

// FUNCTION: SpinTires.exe 0x00750a30 _empty_0a30 size=1
void empty_0a30() {
}

// FUNCTION: SpinTires.exe 0x00750a50 _empty_0a50 size=1
void empty_0a50() {
}

// FUNCTION: SpinTires.exe 0x00750a70 _empty_0a70 size=1
void empty_0a70() {
}

// FUNCTION: SpinTires.exe 0x00750a90 _empty_0a90 size=1
void empty_0a90() {
}

// FUNCTION: SpinTires.exe 0x00750ab0 _empty_0ab0 size=1
void empty_0ab0() {
}

// FUNCTION: SpinTires.exe 0x00750ad0 _empty_0ad0 size=1
void empty_0ad0() {
}

// FUNCTION: SpinTires.exe 0x00750af0 _empty_0af0 size=1
void empty_0af0() {
}

// FUNCTION: SpinTires.exe 0x00750b10 _empty_0b10 size=1
void empty_0b10() {
}

// FUNCTION: SpinTires.exe 0x00750b30 _empty_0b30 size=1
void empty_0b30() {
}

// FUNCTION: SpinTires.exe 0x00750b50 _empty_0b50 size=1
void empty_0b50() {
}

// FUNCTION: SpinTires.exe 0x00750b70 _empty_0b70 size=1
void empty_0b70() {
}

// FUNCTION: SpinTires.exe 0x00750b90 _empty_0b90 size=1
void empty_0b90() {
}

// FUNCTION: SpinTires.exe 0x00750bb0 _empty_0bb0 size=1
void empty_0bb0() {
}

// FUNCTION: SpinTires.exe 0x00750bc0 _empty_0bc0 size=1
void empty_0bc0() {
}

// FUNCTION: SpinTires.exe 0x00750be0 _empty_0be0 size=1
void empty_0be0() {
}

// FUNCTION: SpinTires.exe 0x00750bf0 _empty_0bf0 size=1
void empty_0bf0() {
}

// FUNCTION: SpinTires.exe 0x00750c40 _empty_0c40 size=1
void empty_0c40() {
}

// FUNCTION: SpinTires.exe 0x00750c50 _empty_0c50 size=1
void empty_0c50() {
}

// FUNCTION: SpinTires.exe 0x00750c60 _empty_0c60 size=1
void empty_0c60() {
}

// FUNCTION: SpinTires.exe 0x00750c70 _empty_0c70 size=1
void empty_0c70() {
}

// FUNCTION: SpinTires.exe 0x00750c80 _empty_0c80 size=1
void empty_0c80() {
}

// FUNCTION: SpinTires.exe 0x00750c90 _empty_0c90 size=1
void empty_0c90() {
}

// FUNCTION: SpinTires.exe 0x00750ca0 _empty_0ca0 size=1
void empty_0ca0() {
}

// FUNCTION: SpinTires.exe 0x00750cb0 _empty_0cb0 size=1
void empty_0cb0() {
}

// FUNCTION: SpinTires.exe 0x00750cc0 _empty_0cc0 size=1
void empty_0cc0() {
}

// FUNCTION: SpinTires.exe 0x00750cd0 _empty_0cd0 size=1
void empty_0cd0() {
}

// FUNCTION: SpinTires.exe 0x00750ce0 _empty_0ce0 size=1
void empty_0ce0() {
}

// FUNCTION: SpinTires.exe 0x00750cf0 _empty_0cf0 size=1
void empty_0cf0() {
}

// FUNCTION: SpinTires.exe 0x00750d00 _empty_0d00 size=1
void empty_0d00() {
}

// FUNCTION: SpinTires.exe 0x00750d10 _empty_0d10 size=1
void empty_0d10() {
}

// FUNCTION: SpinTires.exe 0x00750d20 _empty_0d20 size=1
void empty_0d20() {
}

// FUNCTION: SpinTires.exe 0x00750d30 _empty_0d30 size=1
void empty_0d30() {
}

// FUNCTION: SpinTires.exe 0x00750d40 _empty_0d40 size=1
void empty_0d40() {
}

// FUNCTION: SpinTires.exe 0x00750d50 _empty_0d50 size=1
void empty_0d50() {
}

// FUNCTION: SpinTires.exe 0x00750d60 _empty_0d60 size=1
void empty_0d60() {
}

// FUNCTION: SpinTires.exe 0x00750d70 _empty_0d70 size=1
void empty_0d70() {
}

// FUNCTION: SpinTires.exe 0x00750d80 _empty_0d80 size=1
void empty_0d80() {
}

// FUNCTION: SpinTires.exe 0x00750d90 _empty_0d90 size=1
void empty_0d90() {
}

// FUNCTION: SpinTires.exe 0x00750da0 _empty_0da0 size=1
void empty_0da0() {
}

// FUNCTION: SpinTires.exe 0x00750db0 _empty_0db0 size=1
void empty_0db0() {
}

// FUNCTION: SpinTires.exe 0x00750dc0 _empty_0dc0 size=1
void empty_0dc0() {
}

// FUNCTION: SpinTires.exe 0x00750dd0 _empty_0dd0 size=1
void empty_0dd0() {
}

// FUNCTION: SpinTires.exe 0x00750de0 _empty_0de0 size=1
void empty_0de0() {
}

// FUNCTION: SpinTires.exe 0x00750df0 _empty_0df0 size=1
void empty_0df0() {
}

// FUNCTION: SpinTires.exe 0x00750e00 _empty_0e00 size=1
void empty_0e00() {
}

// FUNCTION: SpinTires.exe 0x00751250 _empty_1250 size=1
void empty_1250() {
}

// FUNCTION: SpinTires.exe 0x00751260 _empty_1260 size=1
void empty_1260() {
}

// FUNCTION: SpinTires.exe 0x007513a0 _empty_13a0 size=1
void empty_13a0() {
}

// FUNCTION: SpinTires.exe 0x007513b0 _empty_13b0 size=1
void empty_13b0() {
}

// FUNCTION: SpinTires.exe 0x007585e0 _empty_85e0 size=1
void empty_85e0() {
}

// FUNCTION: SpinTires.exe 0x007589a0 _empty_89a0 size=1
void empty_89a0() {
}

// FUNCTION: SpinTires.exe 0x00759060 _empty_9060 size=1
void empty_9060() {
}

// FUNCTION: SpinTires.exe 0x00759100 _empty_9100 size=1
void empty_9100() {
}

// FUNCTION: SpinTires.exe 0x007591b0 _empty_91b0 size=1
void empty_91b0() {
}

// FUNCTION: SpinTires.exe 0x00759230 _empty_9230 size=1
void empty_9230() {
}

// FUNCTION: SpinTires.exe 0x007592b0 _empty_92b0 size=1
void empty_92b0() {
}

// FUNCTION: SpinTires.exe 0x00759330 _empty_9330 size=1
void empty_9330() {
}

// FUNCTION: SpinTires.exe 0x007593b0 _empty_93b0 size=1
void empty_93b0() {
}

// FUNCTION: SpinTires.exe 0x00759430 _empty_9430 size=1
void empty_9430() {
}

// FUNCTION: SpinTires.exe 0x007594b0 _empty_94b0 size=1
void empty_94b0() {
}

// FUNCTION: SpinTires.exe 0x00759530 _empty_9530 size=1
void empty_9530() {
}

// FUNCTION: SpinTires.exe 0x007595b0 _empty_95b0 size=1
void empty_95b0() {
}

// FUNCTION: SpinTires.exe 0x00759630 _empty_9630 size=1
void empty_9630() {
}

// FUNCTION: SpinTires.exe 0x007596b0 _empty_96b0 size=1
void empty_96b0() {
}

// FUNCTION: SpinTires.exe 0x00759730 _empty_9730 size=1
void empty_9730() {
}

// FUNCTION: SpinTires.exe 0x007597b0 _empty_97b0 size=1
void empty_97b0() {
}

// FUNCTION: SpinTires.exe 0x00759830 _empty_9830 size=1
void empty_9830() {
}

// FUNCTION: SpinTires.exe 0x007598f0 _empty_98f0 size=1
void empty_98f0() {
}

// FUNCTION: SpinTires.exe 0x00759ab0 _empty_9ab0 size=1
void empty_9ab0() {
}

// FUNCTION: SpinTires.exe 0x00759b90 _empty_9b90 size=1
void empty_9b90() {
}

// FUNCTION: SpinTires.exe 0x00759be0 _empty_9be0 size=1
void empty_9be0() {
}

// FUNCTION: SpinTires.exe 0x00759f70 _empty_9f70 size=1
void empty_9f70() {
}

// FUNCTION: SpinTires.exe 0x00759fd0 _empty_9fd0 size=1
void empty_9fd0() {
}

// FUNCTION: SpinTires.exe 0x0075a030 _empty_a030 size=1
void empty_a030() {
}

// FUNCTION: SpinTires.exe 0x0075a040 _empty_a040 size=1
void empty_a040() {
}

// FUNCTION: SpinTires.exe 0x0075a070 _empty_a070 size=1
void empty_a070() {
}

// FUNCTION: SpinTires.exe 0x0075a090 _empty_a090 size=1
void empty_a090() {
}

// FUNCTION: SpinTires.exe 0x0075a0f0 _empty_a0f0 size=1
void empty_a0f0() {
}

// FUNCTION: SpinTires.exe 0x0075a130 _empty_a130 size=1
void empty_a130() {
}

// FUNCTION: SpinTires.exe 0x0075a160 _empty_a160 size=1
void empty_a160() {
}

// FUNCTION: SpinTires.exe 0x0075a1d0 _empty_a1d0 size=1
void empty_a1d0() {
}

// FUNCTION: SpinTires.exe 0x0075a550 _empty_a550 size=1
void empty_a550() {
}

// FUNCTION: SpinTires.exe 0x0075a560 _empty_a560 size=1
void empty_a560() {
}

// FUNCTION: SpinTires.exe 0x0075a570 _empty_a570 size=1
void empty_a570() {
}

// FUNCTION: SpinTires.exe 0x0075a580 _empty_a580 size=1
void empty_a580() {
}

// FUNCTION: SpinTires.exe 0x0075a590 _empty_a590 size=1
void empty_a590() {
}

// FUNCTION: SpinTires.exe 0x0075a5a0 _empty_a5a0 size=1
void empty_a5a0() {
}

// FUNCTION: SpinTires.exe 0x0075a5b0 _empty_a5b0 size=1
void empty_a5b0() {
}

// FUNCTION: SpinTires.exe 0x0075a5c0 _empty_a5c0 size=1
void empty_a5c0() {
}

// FUNCTION: SpinTires.exe 0x0075a5d0 _empty_a5d0 size=1
void empty_a5d0() {
}

// FUNCTION: SpinTires.exe 0x0075a5e0 _empty_a5e0 size=1
void empty_a5e0() {
}

// FUNCTION: SpinTires.exe 0x0075a5f0 _empty_a5f0 size=1
void empty_a5f0() {
}

// FUNCTION: SpinTires.exe 0x0075a600 _empty_a600 size=1
void empty_a600() {
}

// FUNCTION: SpinTires.exe 0x0075a610 _empty_a610 size=1
void empty_a610() {
}

// FUNCTION: SpinTires.exe 0x0075a620 _empty_a620 size=1
void empty_a620() {
}

// FUNCTION: SpinTires.exe 0x0075a630 _empty_a630 size=1
void empty_a630() {
}

// FUNCTION: SpinTires.exe 0x0075a640 _empty_a640 size=1
void empty_a640() {
}

// FUNCTION: SpinTires.exe 0x0075f750 _empty_f750 size=1
void empty_f750() {
}

// FUNCTION: SpinTires.exe 0x0075f760 _empty_f760 size=1
void empty_f760() {
}

// FUNCTION: SpinTires.exe 0x0075f7f0 _empty_f7f0 size=1
void empty_f7f0() {
}

// FUNCTION: SpinTires.exe 0x0075f960 _empty_f960 size=1
void empty_f960() {
}

// FUNCTION: SpinTires.exe 0x0075f9a0 _empty_f9a0 size=1
void empty_f9a0() {
}

// FUNCTION: SpinTires.exe 0x00750510 _retArg2_0510 size=5
int retArg2_0510(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750530 _retArg2_0530 size=5
int retArg2_0530(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750540 _retArg2_0540 size=5
int retArg2_0540(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750550 _retArg2_0550 size=5
int retArg2_0550(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750560 _retArg2_0560 size=5
int retArg2_0560(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750570 _retArg2_0570 size=5
int retArg2_0570(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750580 _retArg2_0580 size=5
int retArg2_0580(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750590 _retArg2_0590 size=5
int retArg2_0590(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x007505a0 _retArg2_05a0 size=5
int retArg2_05a0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x007505b0 _retArg2_05b0 size=5
int retArg2_05b0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x007505c0 _retArg2_05c0 size=5
int retArg2_05c0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x007505d0 _retArg2_05d0 size=5
int retArg2_05d0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x007505e0 _retArg2_05e0 size=5
int retArg2_05e0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x007505f0 _retArg2_05f0 size=5
int retArg2_05f0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750600 _retArg2_0600 size=5
int retArg2_0600(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750610 _retArg2_0610 size=5
int retArg2_0610(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750620 _retArg2_0620 size=5
int retArg2_0620(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750630 _retArg2_0630 size=5
int retArg2_0630(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750640 _retArg2_0640 size=5
int retArg2_0640(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750650 _retArg2_0650 size=5
int retArg2_0650(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750660 _retArg2_0660 size=5
int retArg2_0660(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750670 _retArg2_0670 size=5
int retArg2_0670(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750680 _retArg2_0680 size=5
int retArg2_0680(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750690 _retArg2_0690 size=5
int retArg2_0690(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x007506a0 _retArg2_06a0 size=5
int retArg2_06a0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x007506b0 _retArg2_06b0 size=5
int retArg2_06b0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x007506c0 _retArg2_06c0 size=5
int retArg2_06c0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x007506d0 _retArg2_06d0 size=5
int retArg2_06d0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x007506e0 _retArg2_06e0 size=5
int retArg2_06e0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x007506f0 _retArg2_06f0 size=5
int retArg2_06f0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750700 _retArg2_0700 size=5
int retArg2_0700(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750710 _retArg2_0710 size=5
int retArg2_0710(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750720 _retArg2_0720 size=5
int retArg2_0720(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750730 _retArg2_0730 size=5
int retArg2_0730(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750740 _retArg2_0740 size=5
int retArg2_0740(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x0075e4b0 _retArg2_e4b0 size=5
int retArg2_e4b0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x0075e4c0 _retArg2_e4c0 size=5
int retArg2_e4c0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x0075e4d0 _retArg2_e4d0 size=5
int retArg2_e4d0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x0075e4e0 _retArg2_e4e0 size=5
int retArg2_e4e0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x0075e4f0 _retArg2_e4f0 size=5
int retArg2_e4f0(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x0075f830 _retArg2_f830 size=5
int retArg2_f830(int first, int second) {
    return second;
}

// FUNCTION: SpinTires.exe 0x00750520 ?Ignore_0520@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0520(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750e40 ?Ignore_0e40@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0e40(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750e50 ?Ignore_0e50@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0e50(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750ea0 ?Ignore_0ea0@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0ea0(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750eb0 ?Ignore_0eb0@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0eb0(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750ec0 ?Ignore_0ec0@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0ec0(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750ed0 ?Ignore_0ed0@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0ed0(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750ee0 ?Ignore_0ee0@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0ee0(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750ef0 ?Ignore_0ef0@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0ef0(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750f00 ?Ignore_0f00@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0f00(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750f10 ?Ignore_0f10@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0f10(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750f20 ?Ignore_0f20@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0f20(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750f30 ?Ignore_0f30@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0f30(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750f40 ?Ignore_0f40@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0f40(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750f50 ?Ignore_0f50@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0f50(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750f60 ?Ignore_0f60@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0f60(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750f70 ?Ignore_0f70@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0f70(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750f80 ?Ignore_0f80@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0f80(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750f90 ?Ignore_0f90@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0f90(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750fa0 ?Ignore_0fa0@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0fa0(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750fb0 ?Ignore_0fb0@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0fb0(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750fc0 ?Ignore_0fc0@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0fc0(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750fd0 ?Ignore_0fd0@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0fd0(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750fe0 ?Ignore_0fe0@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0fe0(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750ff0 ?Ignore_0ff0@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_0ff0(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00751000 ?Ignore_1000@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_1000(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00751010 ?Ignore_1010@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_1010(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00751020 ?Ignore_1020@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_1020(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00751030 ?Ignore_1030@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_1030(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00751040 ?Ignore_1040@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_1040(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00751050 ?Ignore_1050@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_1050(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00751060 ?Ignore_1060@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_1060(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758ea0 ?Ignore_8ea0@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_8ea0(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b870 ?Ignore_b870@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_b870(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0075f670 ?Ignore_f670@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_f670(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0075f8b0 ?Ignore_f8b0@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_f8b0(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0075fb00 ?Ignore_fb00@IgnoreArg@exe_aa@@QAEPAU12@H@Z size=5
IgnoreArg* IgnoreArg::Ignore_fb00(int unused) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750e10 ?Self_0e10@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_0e10() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750e20 ?Self_0e20@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_0e20() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00750e30 ?Self_0e30@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_0e30() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758c10 ?Self_8c10@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_8c10() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758c20 ?Self_8c20@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_8c20() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758c60 ?Self_8c60@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_8c60() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758c70 ?Self_8c70@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_8c70() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758cf0 ?Self_8cf0@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_8cf0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758d60 ?Self_8d60@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_8d60() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758db0 ?Self_8db0@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_8db0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758dc0 ?Self_8dc0@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_8dc0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758dd0 ?Self_8dd0@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_8dd0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758de0 ?Self_8de0@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_8de0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758df0 ?Self_8df0@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_8df0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758e00 ?Self_8e00@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_8e00() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758e20 ?Self_8e20@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_8e20() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758e40 ?Self_8e40@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_8e40() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758e60 ?Self_8e60@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_8e60() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00758e80 ?Self_8e80@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_8e80() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b040 ?Self_b040@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_b040() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0075b480 ?Self_b480@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_b480() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0075c6e0 ?Self_c6e0@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_c6e0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0075f8f0 ?Self_f8f0@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_f8f0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0075f900 ?Self_f900@SelfPtr@exe_aa@@QAEPAU12@XZ size=3
SelfPtr* SelfPtr::Self_f900() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0074b990 ?Get_b990@Get0@exe_aa@@QAEHXZ size=3
int Get0::Get_b990() {
    return m0;
}

// FUNCTION: SpinTires.exe 0x00758d70 ?Get_8d70@Get0@exe_aa@@QAEHXZ size=3
int Get0::Get_8d70() {
    return m0;
}

// FUNCTION: SpinTires.exe 0x007590c0 ?Get_90c0@Get0@exe_aa@@QAEHXZ size=3
int Get0::Get_90c0() {
    return m0;
}

// FUNCTION: SpinTires.exe 0x00759180 ?Get_9180@Get0@exe_aa@@QAEHXZ size=3
int Get0::Get_9180() {
    return m0;
}

// FUNCTION: SpinTires.exe 0x00759970 ?Get_9970@Get0@exe_aa@@QAEHXZ size=3
int Get0::Get_9970() {
    return m0;
}

// FUNCTION: SpinTires.exe 0x00759980 ?Get_9980@Get0@exe_aa@@QAEHXZ size=3
int Get0::Get_9980() {
    return m0;
}

// FUNCTION: SpinTires.exe 0x007599e0 ?Get_99e0@Get0@exe_aa@@QAEHXZ size=3
int Get0::Get_99e0() {
    return m0;
}

// FUNCTION: SpinTires.exe 0x007599f0 ?Get_99f0@Get0@exe_aa@@QAEHXZ size=3
int Get0::Get_99f0() {
    return m0;
}

// FUNCTION: SpinTires.exe 0x00759b10 ?Get_9b10@Get0@exe_aa@@QAEHXZ size=3
int Get0::Get_9b10() {
    return m0;
}

// FUNCTION: SpinTires.exe 0x00759b50 ?Get_9b50@Get0@exe_aa@@QAEHXZ size=3
int Get0::Get_9b50() {
    return m0;
}

// FUNCTION: SpinTires.exe 0x00759b60 ?Get_9b60@Get0@exe_aa@@QAEHXZ size=3
int Get0::Get_9b60() {
    return m0;
}

// FUNCTION: SpinTires.exe 0x00759b70 ?Get_9b70@Get0@exe_aa@@QAEHXZ size=3
int Get0::Get_9b70() {
    return m0;
}

// FUNCTION: SpinTires.exe 0x0075bb00 ?Get_bb00@Get0@exe_aa@@QAEHXZ size=3
int Get0::Get_bb00() {
    return m0;
}

// FUNCTION: SpinTires.exe 0x0075bb10 ?Get_bb10@Get0@exe_aa@@QAEHXZ size=3
int Get0::Get_bb10() {
    return m0;
}

// FUNCTION: SpinTires.exe 0x0075bb20 ?Get_bb20@Get0@exe_aa@@QAEHXZ size=3
int Get0::Get_bb20() {
    return m0;
}

// FUNCTION: SpinTires.exe 0x0075f790 ?Get_f790@Get0@exe_aa@@QAEHXZ size=3
int Get0::Get_f790() {
    return m0;
}

// FUNCTION: SpinTires.exe 0x007590b0 ?Get_90b0@Get4@exe_aa@@QAEHXZ size=4
int Get4::Get_90b0() {
    return m4;
}

// FUNCTION: SpinTires.exe 0x00759130 ?Get_9130@Get4@exe_aa@@QAEHXZ size=4
int Get4::Get_9130() {
    return m4;
}

// FUNCTION: SpinTires.exe 0x00759860 ?Get_9860@Get4@exe_aa@@QAEHXZ size=4
int Get4::Get_9860() {
    return m4;
}

// FUNCTION: SpinTires.exe 0x007598c0 ?Get_98c0@Get4@exe_aa@@QAEHXZ size=4
int Get4::Get_98c0() {
    return m4;
}

// FUNCTION: SpinTires.exe 0x00759920 ?Get_9920@Get4@exe_aa@@QAEHXZ size=4
int Get4::Get_9920() {
    return m4;
}

// FUNCTION: SpinTires.exe 0x00759a10 ?Get_9a10@Get4@exe_aa@@QAEHXZ size=4
int Get4::Get_9a10() {
    return m4;
}

// FUNCTION: SpinTires.exe 0x00759ae0 ?Get_9ae0@Get4@exe_aa@@QAEHXZ size=4
int Get4::Get_9ae0() {
    return m4;
}

// FUNCTION: SpinTires.exe 0x00759b00 ?Get_9b00@Get4@exe_aa@@QAEHXZ size=4
int Get4::Get_9b00() {
    return m4;
}

// FUNCTION: SpinTires.exe 0x00758830 ?Get_8830@GetC@exe_aa@@QAEHXZ size=4
int GetC::Get_8830() {
    return mc;
}

// FUNCTION: SpinTires.exe 0x007589f0 ?Get_89f0@GetC@exe_aa@@QAEHXZ size=4
int GetC::Get_89f0() {
    return mc;
}

// FUNCTION: SpinTires.exe 0x00758a60 ?Get_8a60@GetC@exe_aa@@QAEHXZ size=4
int GetC::Get_8a60() {
    return mc;
}

// FUNCTION: SpinTires.exe 0x00758ac0 ?Get_8ac0@GetC@exe_aa@@QAEHXZ size=4
int GetC::Get_8ac0() {
    return mc;
}

// FUNCTION: SpinTires.exe 0x00758ba0 ?Get_8ba0@GetC@exe_aa@@QAEHXZ size=4
int GetC::Get_8ba0() {
    return mc;
}

// FUNCTION: SpinTires.exe 0x007585f0 ?Init_85f0@VtOnly@exe_aa@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
void VtOnly::Init_85f0() {
    m_vt = &g_exe_00bece58;
}

// FUNCTION: SpinTires.exe 0x00758620 ?Init_8620@VtOnly@exe_aa@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
void VtOnly::Init_8620() {
    m_vt = &g_exe_00bece58;
}

// FUNCTION: SpinTires.exe 0x00758c00 ?Init_8c00@VtOnly@exe_aa@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
void VtOnly::Init_8c00() {
    m_vt = &g_exe_00bece58;
}

// FUNCTION: SpinTires.exe 0x0075f810 ?Init_f810@VtOnly@exe_aa@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
void VtOnly::Init_f810() {
    m_vt = &g_exe_00bece58;
}

// FUNCTION: SpinTires.exe 0x0075f9f0 ?Init_f9f0@VtOnly@exe_aa@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
void VtOnly::Init_f9f0() {
    m_vt = &g_exe_00bece58;
}

// FUNCTION: SpinTires.exe 0x0075ffc0 ?Init_ffc0@VtOnly@exe_aa@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
void VtOnly::Init_ffc0() {
    m_vt = &g_exe_00bece58;
}

// FUNCTION: SpinTires.exe 0x0075a230 ?Adjust_a230@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a230(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a260 ?Adjust_a260@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a260(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a280 ?Adjust_a280@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a280(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a2a0 ?Adjust_a2a0@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a2a0(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a2c0 ?Adjust_a2c0@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a2c0(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a2e0 ?Adjust_a2e0@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a2e0(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a300 ?Adjust_a300@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a300(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a320 ?Adjust_a320@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a320(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a340 ?Adjust_a340@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a340(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a360 ?Adjust_a360@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a360(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a380 ?Adjust_a380@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a380(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a3a0 ?Adjust_a3a0@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a3a0(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a3c0 ?Adjust_a3c0@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a3c0(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a3e0 ?Adjust_a3e0@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a3e0(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a400 ?Adjust_a400@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a400(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a430 ?Adjust_a430@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a430(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a460 ?Adjust_a460@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a460(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a4e0 ?Adjust_a4e0@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a4e0(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a500 ?Adjust_a500@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a500(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075a530 ?Adjust_a530@VtIface@exe_aa@@QAEXHH@Z size=19
void VtIface::Adjust_a530(int a, int b) {
    Call(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0075c460 ?Release_c460@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_c460(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075c4a0 ?Release_c4a0@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_c4a0(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075c4e0 ?Release_c4e0@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_c4e0(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075c520 ?Release_c520@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_c520(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075c560 ?Release_c560@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_c560(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075c5a0 ?Release_c5a0@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_c5a0(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075cf00 ?Release_cf00@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_cf00(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075cf40 ?Release_cf40@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_cf40(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075cf80 ?Release_cf80@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_cf80(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075cfc0 ?Release_cfc0@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_cfc0(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d000 ?Release_d000@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_d000(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d040 ?Release_d040@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_d040(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d080 ?Release_d080@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_d080(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d0c0 ?Release_d0c0@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_d0c0(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d100 ?Release_d100@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_d100(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d140 ?Release_d140@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_d140(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d180 ?Release_d180@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_d180(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d1c0 ?Release_d1c0@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_d1c0(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d200 ?Release_d200@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_d200(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d2c0 ?Release_d2c0@FreeVec@exe_aa@@QAEXPAUAllocator@2@@Z size=58
void FreeVec::Release_d2c0(Allocator* alloc) {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075ccc0 ?Release_ccc0@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_ccc0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075cd00 ?Release_cd00@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_cd00() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075cd40 ?Release_cd40@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_cd40() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075cd80 ?Release_cd80@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_cd80() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075ce00 ?Release_ce00@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_ce00() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075ce40 ?Release_ce40@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_ce40() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d350 ?Release_d350@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d350() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d390 ?Release_d390@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d390() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d3d0 ?Release_d3d0@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d3d0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d410 ?Release_d410@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d410() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d490 ?Release_d490@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d490() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d510 ?Release_d510@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d510() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d5f0 ?Release_d5f0@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d5f0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d630 ?Release_d630@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d630() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d670 ?Release_d670@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d670() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d6b0 ?Release_d6b0@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d6b0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d6f0 ?Release_d6f0@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d6f0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d730 ?Release_d730@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d730() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d770 ?Release_d770@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d770() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d7b0 ?Release_d7b0@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d7b0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d7f0 ?Release_d7f0@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d7f0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d830 ?Release_d830@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d830() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d870 ?Release_d870@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d870() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d8b0 ?Release_d8b0@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d8b0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d8f0 ?Release_d8f0@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d8f0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d9b0 ?Release_d9b0@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_d9b0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075da30 ?Release_da30@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_da30() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075dbc0 ?Release_dbc0@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_dbc0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075de00 ?Release_de00@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_de00() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075de40 ?Release_de40@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_de40() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075de80 ?Release_de80@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_de80() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075dec0 ?Release_dec0@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_dec0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075df00 ?Release_df00@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_df00() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075df40 ?Release_df40@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_df40() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075df80 ?Release_df80@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_df80() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075dfc0 ?Release_dfc0@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_dfc0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075e000 ?Release_e000@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_e000() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075e040 ?Release_e040@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_e040() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075e080 ?Release_e080@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_e080() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075e0c0 ?Release_e0c0@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_e0c0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075e100 ?Release_e100@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_e100() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075e1c0 ?Release_e1c0@FreeVecG@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void FreeVecG::Release_e1c0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075cdc0 ?Release_cdc0@FreeVecG2@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d02c
// RELOC: 0x28 DIR32 _g_exe_00c9d02c
void FreeVecG2::Release_cdc0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d02c)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075ce80 ?Release_ce80@FreeVecG2@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d02c
// RELOC: 0x28 DIR32 _g_exe_00c9d02c
void FreeVecG2::Release_ce80() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d02c)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d450 ?Release_d450@FreeVecG2@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d02c
// RELOC: 0x28 DIR32 _g_exe_00c9d02c
void FreeVecG2::Release_d450() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d02c)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d550 ?Release_d550@FreeVecG2@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d02c
// RELOC: 0x28 DIR32 _g_exe_00c9d02c
void FreeVecG2::Release_d550() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d02c)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075d9f0 ?Release_d9f0@FreeVecG2@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d02c
// RELOC: 0x28 DIR32 _g_exe_00c9d02c
void FreeVecG2::Release_d9f0() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d02c)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0075e200 ?Release_e200@FreeVecG2@exe_aa@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d02c
// RELOC: 0x28 DIR32 _g_exe_00c9d02c
void FreeVecG2::Release_e200() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d02c)->Free(m_data, (cap & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00758b60 ?Items_8b60@OffsetA8@exe_aa@@QAEPAEXZ size=7
u8* OffsetA8::Items_8b60() {
    return m_items;
}

// FUNCTION: SpinTires.exe 0x0075e540 ?Items_e540@OffsetA8@exe_aa@@QAEPAEXZ size=7
u8* OffsetA8::Items_e540() {
    return m_items;
}

// FUNCTION: SpinTires.exe 0x0075e550 ?Items_e550@OffsetA8@exe_aa@@QAEPAEXZ size=7
u8* OffsetA8::Items_e550() {
    return m_items;
}

// FUNCTION: SpinTires.exe 0x0075f8d0 ?Items_f8d0@OffsetA8@exe_aa@@QAEPAEXZ size=7
u8* OffsetA8::Items_f8d0() {
    return m_items;
}

// FUNCTION: SpinTires.exe 0x007586b0 ?Init_86b0@VtOnly90@exe_aa@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_exe_00bfdb90
void VtOnly90::Init_86b0() {
    m_vt = &g_exe_00bfdb90;
}

// FUNCTION: SpinTires.exe 0x007586e0 ?Init_86e0@VtOnly90@exe_aa@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_exe_00bfdb90
void VtOnly90::Init_86e0() {
    m_vt = &g_exe_00bfdb90;
}

// FUNCTION: SpinTires.exe 0x00758720 ?Init_8720@VtOnly90@exe_aa@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_exe_00bfdb90
void VtOnly90::Init_8720() {
    m_vt = &g_exe_00bfdb90;
}

// FUNCTION: SpinTires.exe 0x00758730 ?Init_8730@VtOnly90@exe_aa@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_exe_00bfdb90
void VtOnly90::Init_8730() {
    m_vt = &g_exe_00bfdb90;
}

// FUNCTION: SpinTires.exe 0x00759a40 ?Find_9a40@FindWord@exe_aa@@QAEHPBH@Z size=38
int FindWord::Find_9a40(const s32* value) {
    for (int i = 0; i < m_count; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x0075f5d0 ?Find_f5d0@FindWord@exe_aa@@QAEHPBH@Z size=38
int FindWord::Find_f5d0(const s32* value) {
    for (int i = 0; i < m_count; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x0075f6d0 ?Find_f6d0@FindWord@exe_aa@@QAEHPBH@Z size=38
int FindWord::Find_f6d0(const s32* value) {
    for (int i = 0; i < m_count; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x0075f720 ?Find_f720@FindWord@exe_aa@@QAEHPBH@Z size=38
int FindWord::Find_f720(const s32* value) {
    for (int i = 0; i < m_count; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}
extern "C" void __cdecl grow_597460(void* alloc, void* vec, int elem);

// Tagged vector push family: grow on capacity exhaustion, then append one s32.
struct GrowVec {
    s32* m_data;    // +0x00
    s32 m_count;    // +0x04
    s32 m_cap;      // +0x08
    void PushA_bb40(Allocator* alloc, const s32* src);
    void PushA_bba0(Allocator* alloc, const s32* src);
    void PushA_bbe0(Allocator* alloc, const s32* src);
    void PushA_bc20(Allocator* alloc, const s32* src);
    void PushA_bc60(Allocator* alloc, const s32* src);
    void PushA_bca0(Allocator* alloc, const s32* src);
    void PushA_bce0(Allocator* alloc, const s32* src);
    void PushA_bd20(Allocator* alloc, const s32* src);
    void PushA_bd60(Allocator* alloc, const s32* src);
    void PushA_bda0(Allocator* alloc, const s32* src);
    void PushA_bde0(Allocator* alloc, const s32* src);
    void PushA_be20(Allocator* alloc, const s32* src);
    void PushA_be60(Allocator* alloc, const s32* src);
    void PushA_bea0(Allocator* alloc, const s32* src);
    void PushA_bee0(Allocator* alloc, const s32* src);
    void PushA_bf40(Allocator* alloc, const s32* src);
    void PushA_c0a0(Allocator* alloc, const s32* src);
    void PushA_c2a0(Allocator* alloc, const s32* src);
    void PushB_c780(const s32* src);
    void PushB_c7c0(const s32* src);
    void PushB_c800(const s32* src);
    void PushB_c840(const s32* src);
    void PushB_c880(const s32* src);
    void PushB_c8c0(const s32* src);
    void PushB_c900(const s32* src);
    void PushB_c940(const s32* src);
    void PushB_c980(const s32* src);
    void PushB_c9c0(const s32* src);
    void PushB_ca00(const s32* src);
    void PushB_ca40(const s32* src);
    void PushB_ca80(const s32* src);
    void PushB_cac0(const s32* src);
    void PushB_cb00(const s32* src);
    void PushB_cb40(const s32* src);
    void PushB_cbe0(const s32* src);
    void PushB_cc80(const s32* src);
};
DECOMP_OFFSET_ASSERT(GrowVec, m_count, 0x04);
DECOMP_OFFSET_ASSERT(GrowVec, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x0075bb40 ?PushA_bb40@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_bb40(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075bba0 ?PushA_bba0@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_bba0(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075bbe0 ?PushA_bbe0@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_bbe0(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075bc20 ?PushA_bc20@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_bc20(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075bc60 ?PushA_bc60@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_bc60(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075bca0 ?PushA_bca0@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_bca0(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075bce0 ?PushA_bce0@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_bce0(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075bd20 ?PushA_bd20@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_bd20(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075bd60 ?PushA_bd60@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_bd60(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075bda0 ?PushA_bda0@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_bda0(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075bde0 ?PushA_bde0@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_bde0(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075be20 ?PushA_be20@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_be20(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075be60 ?PushA_be60@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_be60(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075bea0 ?PushA_bea0@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_bea0(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075bee0 ?PushA_bee0@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_bee0(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075bf40 ?PushA_bf40@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_bf40(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075c0a0 ?PushA_c0a0@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_c0a0(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075c2a0 ?PushA_c2a0@GrowVec@exe_aa@@QAEXPAUAllocator@2@PBH@Z size=55
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushA_c2a0(Allocator* alloc, const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460(alloc, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075c780 ?PushB_c780@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_c780(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075c7c0 ?PushB_c7c0@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_c7c0(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075c800 ?PushB_c800@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_c800(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075c840 ?PushB_c840@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_c840(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075c880 ?PushB_c880@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_c880(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075c8c0 ?PushB_c8c0@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_c8c0(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075c900 ?PushB_c900@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_c900(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075c940 ?PushB_c940@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_c940(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075c980 ?PushB_c980@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_c980(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075c9c0 ?PushB_c9c0@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_c9c0(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075ca00 ?PushB_ca00@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_ca00(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075ca40 ?PushB_ca40@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_ca40(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075ca80 ?PushB_ca80@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_ca80(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075cac0 ?PushB_cac0@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_cac0(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075cb00 ?PushB_cb00@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_cb00(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075cb40 ?PushB_cb40@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_cb40(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075cbe0 ?PushB_cbe0@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_cbe0(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075cc80 ?PushB_cc80@GrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _grow_597460
void GrowVec::PushB_cc80(const s32* src) {
    if (m_count == (m_cap & 0x3fffffff)) {
        grow_597460((void*)&g_exe_00c9d034, this, 4);
    }
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}
// Tagged sparse arrays: scan for a value and clear its slot (or the sentinel at -1).
struct ClearFound_1910 {
    u8 m_pad[0x128];
    s32* m_data;    // 0x128
    s32 m_count;    // 0x12c
    void ClearValue_1910(s32 value);
};
DECOMP_OFFSET_ASSERT(ClearFound_1910, m_data, 0x128);
DECOMP_OFFSET_ASSERT(ClearFound_1910, m_count, 0x12c);

// FUNCTION: SpinTires.exe 0x00751910 ?ClearValue_1910@ClearFound_1910@exe_aa@@QAEXH@Z size=75
void ClearFound_1910::ClearValue_1910(s32 value) {
    int i = 0;
    int count = m_count;
    s32** slot = &m_data;
    if (count > 0) {
        const s32* p = *slot;
        do {
            if (*p == value) {
                (*slot)[i] = 0;
                return;
            }
            ++i;
            ++p;
        } while (i < count);
    }
    (*slot)[-1] = 0;
}

struct ClearFound_1960 {
    u8 m_pad[0x14c];
    s32* m_data;    // 0x14c
    s32 m_count;    // 0x150
    void ClearValue_1960(s32 value);
};
DECOMP_OFFSET_ASSERT(ClearFound_1960, m_data, 0x14c);
DECOMP_OFFSET_ASSERT(ClearFound_1960, m_count, 0x150);

// FUNCTION: SpinTires.exe 0x00751960 ?ClearValue_1960@ClearFound_1960@exe_aa@@QAEXH@Z size=75
void ClearFound_1960::ClearValue_1960(s32 value) {
    int i = 0;
    int count = m_count;
    s32** slot = &m_data;
    if (count > 0) {
        const s32* p = *slot;
        do {
            if (*p == value) {
                (*slot)[i] = 0;
                return;
            }
            ++i;
            ++p;
        } while (i < count);
    }
    (*slot)[-1] = 0;
}

struct ClearFound_19b0 {
    u8 m_pad[0x134];
    s32* m_data;    // 0x134
    s32 m_count;    // 0x138
    void ClearValue_19b0(s32 value);
};
DECOMP_OFFSET_ASSERT(ClearFound_19b0, m_data, 0x134);
DECOMP_OFFSET_ASSERT(ClearFound_19b0, m_count, 0x138);

// FUNCTION: SpinTires.exe 0x007519b0 ?ClearValue_19b0@ClearFound_19b0@exe_aa@@QAEXH@Z size=75
void ClearFound_19b0::ClearValue_19b0(s32 value) {
    int i = 0;
    int count = m_count;
    s32** slot = &m_data;
    if (count > 0) {
        const s32* p = *slot;
        do {
            if (*p == value) {
                (*slot)[i] = 0;
                return;
            }
            ++i;
            ++p;
        } while (i < count);
    }
    (*slot)[-1] = 0;
}

struct ClearFound_1a00 {
    u8 m_pad[0x140];
    s32* m_data;    // 0x140
    s32 m_count;    // 0x144
    void ClearValue_1a00(s32 value);
};
DECOMP_OFFSET_ASSERT(ClearFound_1a00, m_data, 0x140);
DECOMP_OFFSET_ASSERT(ClearFound_1a00, m_count, 0x144);

// FUNCTION: SpinTires.exe 0x00751a00 ?ClearValue_1a00@ClearFound_1a00@exe_aa@@QAEXH@Z size=75
void ClearFound_1a00::ClearValue_1a00(s32 value) {
    int i = 0;
    int count = m_count;
    s32** slot = &m_data;
    if (count > 0) {
        const s32* p = *slot;
        do {
            if (*p == value) {
                (*slot)[i] = 0;
                return;
            }
            ++i;
            ++p;
        } while (i < count);
    }
    (*slot)[-1] = 0;
}

struct ClearFound_1a50 {
    u8 m_pad[0x164];
    s32* m_data;    // 0x164
    s32 m_count;    // 0x168
    void ClearValue_1a50(s32 value);
};
DECOMP_OFFSET_ASSERT(ClearFound_1a50, m_data, 0x164);
DECOMP_OFFSET_ASSERT(ClearFound_1a50, m_count, 0x168);

// FUNCTION: SpinTires.exe 0x00751a50 ?ClearValue_1a50@ClearFound_1a50@exe_aa@@QAEXH@Z size=75
void ClearFound_1a50::ClearValue_1a50(s32 value) {
    int i = 0;
    int count = m_count;
    s32** slot = &m_data;
    if (count > 0) {
        const s32* p = *slot;
        do {
            if (*p == value) {
                (*slot)[i] = 0;
                return;
            }
            ++i;
            ++p;
        } while (i < count);
    }
    (*slot)[-1] = 0;
}

struct ClearFound_1aa0 {
    u8 m_pad[0x188];
    s32* m_data;    // 0x188
    s32 m_count;    // 0x18c
    void ClearValue_1aa0(s32 value);
};
DECOMP_OFFSET_ASSERT(ClearFound_1aa0, m_data, 0x188);
DECOMP_OFFSET_ASSERT(ClearFound_1aa0, m_count, 0x18c);

// FUNCTION: SpinTires.exe 0x00751aa0 ?ClearValue_1aa0@ClearFound_1aa0@exe_aa@@QAEXH@Z size=75
void ClearFound_1aa0::ClearValue_1aa0(s32 value) {
    int i = 0;
    int count = m_count;
    s32** slot = &m_data;
    if (count > 0) {
        const s32* p = *slot;
        do {
            if (*p == value) {
                (*slot)[i] = 0;
                return;
            }
            ++i;
            ++p;
        } while (i < count);
    }
    (*slot)[-1] = 0;
}

struct ClearFound_1af0 {
    u8 m_pad[0x170];
    s32* m_data;    // 0x170
    s32 m_count;    // 0x174
    void ClearValue_1af0(s32 value);
};
DECOMP_OFFSET_ASSERT(ClearFound_1af0, m_data, 0x170);
DECOMP_OFFSET_ASSERT(ClearFound_1af0, m_count, 0x174);

// FUNCTION: SpinTires.exe 0x00751af0 ?ClearValue_1af0@ClearFound_1af0@exe_aa@@QAEXH@Z size=75
void ClearFound_1af0::ClearValue_1af0(s32 value) {
    int i = 0;
    int count = m_count;
    s32** slot = &m_data;
    if (count > 0) {
        const s32* p = *slot;
        do {
            if (*p == value) {
                (*slot)[i] = 0;
                return;
            }
            ++i;
            ++p;
        } while (i < count);
    }
    (*slot)[-1] = 0;
}

struct ClearFound_1b40 {
    u8 m_pad[0x17c];
    s32* m_data;    // 0x17c
    s32 m_count;    // 0x180
    void ClearValue_1b40(s32 value);
};
DECOMP_OFFSET_ASSERT(ClearFound_1b40, m_data, 0x17c);
DECOMP_OFFSET_ASSERT(ClearFound_1b40, m_count, 0x180);

// FUNCTION: SpinTires.exe 0x00751b40 ?ClearValue_1b40@ClearFound_1b40@exe_aa@@QAEXH@Z size=75
void ClearFound_1b40::ClearValue_1b40(s32 value) {
    int i = 0;
    int count = m_count;
    s32** slot = &m_data;
    if (count > 0) {
        const s32* p = *slot;
        do {
            if (*p == value) {
                (*slot)[i] = 0;
                return;
            }
            ++i;
            ++p;
        } while (i < count);
    }
    (*slot)[-1] = 0;
}

struct ClearFound_1b90 {
    u8 m_pad[0x1a0];
    s32* m_data;    // 0x1a0
    s32 m_count;    // 0x1a4
    void ClearValue_1b90(s32 value);
};
DECOMP_OFFSET_ASSERT(ClearFound_1b90, m_data, 0x1a0);
DECOMP_OFFSET_ASSERT(ClearFound_1b90, m_count, 0x1a4);

// FUNCTION: SpinTires.exe 0x00751b90 ?ClearValue_1b90@ClearFound_1b90@exe_aa@@QAEXH@Z size=75
void ClearFound_1b90::ClearValue_1b90(s32 value) {
    int i = 0;
    int count = m_count;
    s32** slot = &m_data;
    if (count > 0) {
        const s32* p = *slot;
        do {
            if (*p == value) {
                (*slot)[i] = 0;
                return;
            }
            ++i;
            ++p;
        } while (i < count);
    }
    (*slot)[-1] = 0;
}

struct ClearFound_1be0 {
    u8 m_pad[0x194];
    s32* m_data;    // 0x194
    s32 m_count;    // 0x198
    void ClearValue_1be0(s32 value);
};
DECOMP_OFFSET_ASSERT(ClearFound_1be0, m_data, 0x194);
DECOMP_OFFSET_ASSERT(ClearFound_1be0, m_count, 0x198);

// FUNCTION: SpinTires.exe 0x00751be0 ?ClearValue_1be0@ClearFound_1be0@exe_aa@@QAEXH@Z size=75
void ClearFound_1be0::ClearValue_1be0(s32 value) {
    int i = 0;
    int count = m_count;
    s32** slot = &m_data;
    if (count > 0) {
        const s32* p = *slot;
        do {
            if (*p == value) {
                (*slot)[i] = 0;
                return;
            }
            ++i;
            ++p;
        } while (i < count);
    }
    (*slot)[-1] = 0;
}

struct ClearFound_1c30 {
    u8 m_pad[0x1ac];
    s32* m_data;    // 0x1ac
    s32 m_count;    // 0x1b0
    void ClearValue_1c30(s32 value);
};
DECOMP_OFFSET_ASSERT(ClearFound_1c30, m_data, 0x1ac);
DECOMP_OFFSET_ASSERT(ClearFound_1c30, m_count, 0x1b0);

// FUNCTION: SpinTires.exe 0x00751c30 ?ClearValue_1c30@ClearFound_1c30@exe_aa@@QAEXH@Z size=75
void ClearFound_1c30::ClearValue_1c30(s32 value) {
    int i = 0;
    int count = m_count;
    s32** slot = &m_data;
    if (count > 0) {
        const s32* p = *slot;
        do {
            if (*p == value) {
                (*slot)[i] = 0;
                return;
            }
            ++i;
            ++p;
        } while (i < count);
    }
    (*slot)[-1] = 0;
}

struct ClearFound_1c80 {
    u8 m_pad[0x158];
    s32* m_data;    // 0x158
    s32 m_count;    // 0x15c
    void ClearValue_1c80(s32 value);
};
DECOMP_OFFSET_ASSERT(ClearFound_1c80, m_data, 0x158);
DECOMP_OFFSET_ASSERT(ClearFound_1c80, m_count, 0x15c);

// FUNCTION: SpinTires.exe 0x00751c80 ?ClearValue_1c80@ClearFound_1c80@exe_aa@@QAEXH@Z size=75
void ClearFound_1c80::ClearValue_1c80(s32 value) {
    int i = 0;
    int count = m_count;
    s32** slot = &m_data;
    if (count > 0) {
        const s32* p = *slot;
        do {
            if (*p == value) {
                (*slot)[i] = 0;
                return;
            }
            ++i;
            ++p;
        } while (i < count);
    }
    (*slot)[-1] = 0;
}

struct ClearFound_1cd0 {
    u8 m_pad[0x1b8];
    s32* m_data;    // 0x1b8
    s32 m_count;    // 0x1bc
    void ClearValue_1cd0(s32 value);
};
DECOMP_OFFSET_ASSERT(ClearFound_1cd0, m_data, 0x1b8);
DECOMP_OFFSET_ASSERT(ClearFound_1cd0, m_count, 0x1bc);

// FUNCTION: SpinTires.exe 0x00751cd0 ?ClearValue_1cd0@ClearFound_1cd0@exe_aa@@QAEXH@Z size=75
void ClearFound_1cd0::ClearValue_1cd0(s32 value) {
    int i = 0;
    int count = m_count;
    s32** slot = &m_data;
    if (count > 0) {
        const s32* p = *slot;
        do {
            if (*p == value) {
                (*slot)[i] = 0;
                return;
            }
            ++i;
            ++p;
        } while (i < count);
    }
    (*slot)[-1] = 0;
}
// Embedded growable vectors at a family of offsets, pushing a value by value.
struct HolderVec_0128 {
    u8 m_pad[0x128];
    GrowVec m_vec;
    void PushValue_32b0(s32 value);
};
DECOMP_OFFSET_ASSERT(HolderVec_0128, m_vec, 0x128);

// FUNCTION: SpinTires.exe 0x007532b0 ?PushValue_32b0@HolderVec_0128@exe_aa@@QAEXH@Z size=60
// RELOC: 0x1b DIR32 _g_exe_00c9d034
// RELOC: 0x20 REL32 _grow_597460
void HolderVec_0128::PushValue_32b0(s32 value) {
    s32 cap = *(s32*)((char*)this + 0x130);
    GrowVec* vec = (GrowVec*)((char*)this + 0x128);
    if (vec->m_count == (cap & 0x3fffffff)) {
        grow_597460((Allocator**)&g_exe_00c9d034, vec, 4);
    }
    s32* slot = vec->m_data + vec->m_count;
    s32* const* slotView = &slot;
    **slotView = value;
    ++vec->m_count;
}

struct HolderVec_014c {
    u8 m_pad[0x14c];
    GrowVec m_vec;
    void PushValue_32f0(s32 value);
};
DECOMP_OFFSET_ASSERT(HolderVec_014c, m_vec, 0x14c);

// FUNCTION: SpinTires.exe 0x007532f0 ?PushValue_32f0@HolderVec_014c@exe_aa@@QAEXH@Z size=60
// RELOC: 0x1b DIR32 _g_exe_00c9d034
// RELOC: 0x20 REL32 _grow_597460
void HolderVec_014c::PushValue_32f0(s32 value) {
    s32 cap = *(s32*)((char*)this + 0x154);
    GrowVec* vec = (GrowVec*)((char*)this + 0x14c);
    if (vec->m_count == (cap & 0x3fffffff)) {
        grow_597460((Allocator**)&g_exe_00c9d034, vec, 4);
    }
    s32* slot = vec->m_data + vec->m_count;
    s32* const* slotView = &slot;
    **slotView = value;
    ++vec->m_count;
}

struct HolderVec_0134 {
    u8 m_pad[0x134];
    GrowVec m_vec;
    void PushValue_3330(s32 value);
};
DECOMP_OFFSET_ASSERT(HolderVec_0134, m_vec, 0x134);

// FUNCTION: SpinTires.exe 0x00753330 ?PushValue_3330@HolderVec_0134@exe_aa@@QAEXH@Z size=60
// RELOC: 0x1b DIR32 _g_exe_00c9d034
// RELOC: 0x20 REL32 _grow_597460
void HolderVec_0134::PushValue_3330(s32 value) {
    s32 cap = *(s32*)((char*)this + 0x13c);
    GrowVec* vec = (GrowVec*)((char*)this + 0x134);
    if (vec->m_count == (cap & 0x3fffffff)) {
        grow_597460((Allocator**)&g_exe_00c9d034, vec, 4);
    }
    s32* slot = vec->m_data + vec->m_count;
    s32* const* slotView = &slot;
    **slotView = value;
    ++vec->m_count;
}

struct HolderVec_0140 {
    u8 m_pad[0x140];
    GrowVec m_vec;
    void PushValue_3370(s32 value);
};
DECOMP_OFFSET_ASSERT(HolderVec_0140, m_vec, 0x140);

// FUNCTION: SpinTires.exe 0x00753370 ?PushValue_3370@HolderVec_0140@exe_aa@@QAEXH@Z size=60
// RELOC: 0x1b DIR32 _g_exe_00c9d034
// RELOC: 0x20 REL32 _grow_597460
void HolderVec_0140::PushValue_3370(s32 value) {
    s32 cap = *(s32*)((char*)this + 0x148);
    GrowVec* vec = (GrowVec*)((char*)this + 0x140);
    if (vec->m_count == (cap & 0x3fffffff)) {
        grow_597460((Allocator**)&g_exe_00c9d034, vec, 4);
    }
    s32* slot = vec->m_data + vec->m_count;
    s32* const* slotView = &slot;
    **slotView = value;
    ++vec->m_count;
}

struct HolderVec_0164 {
    u8 m_pad[0x164];
    GrowVec m_vec;
    void PushValue_33b0(s32 value);
};
DECOMP_OFFSET_ASSERT(HolderVec_0164, m_vec, 0x164);

// FUNCTION: SpinTires.exe 0x007533b0 ?PushValue_33b0@HolderVec_0164@exe_aa@@QAEXH@Z size=60
// RELOC: 0x1b DIR32 _g_exe_00c9d034
// RELOC: 0x20 REL32 _grow_597460
void HolderVec_0164::PushValue_33b0(s32 value) {
    s32 cap = *(s32*)((char*)this + 0x16c);
    GrowVec* vec = (GrowVec*)((char*)this + 0x164);
    if (vec->m_count == (cap & 0x3fffffff)) {
        grow_597460((Allocator**)&g_exe_00c9d034, vec, 4);
    }
    s32* slot = vec->m_data + vec->m_count;
    s32* const* slotView = &slot;
    **slotView = value;
    ++vec->m_count;
}

struct HolderVec_0188 {
    u8 m_pad[0x188];
    GrowVec m_vec;
    void PushValue_33f0(s32 value);
};
DECOMP_OFFSET_ASSERT(HolderVec_0188, m_vec, 0x188);

// FUNCTION: SpinTires.exe 0x007533f0 ?PushValue_33f0@HolderVec_0188@exe_aa@@QAEXH@Z size=60
// RELOC: 0x1b DIR32 _g_exe_00c9d034
// RELOC: 0x20 REL32 _grow_597460
void HolderVec_0188::PushValue_33f0(s32 value) {
    s32 cap = *(s32*)((char*)this + 0x190);
    GrowVec* vec = (GrowVec*)((char*)this + 0x188);
    if (vec->m_count == (cap & 0x3fffffff)) {
        grow_597460((Allocator**)&g_exe_00c9d034, vec, 4);
    }
    s32* slot = vec->m_data + vec->m_count;
    s32* const* slotView = &slot;
    **slotView = value;
    ++vec->m_count;
}

struct HolderVec_0170 {
    u8 m_pad[0x170];
    GrowVec m_vec;
    void PushValue_3430(s32 value);
};
DECOMP_OFFSET_ASSERT(HolderVec_0170, m_vec, 0x170);

// FUNCTION: SpinTires.exe 0x00753430 ?PushValue_3430@HolderVec_0170@exe_aa@@QAEXH@Z size=60
// RELOC: 0x1b DIR32 _g_exe_00c9d034
// RELOC: 0x20 REL32 _grow_597460
void HolderVec_0170::PushValue_3430(s32 value) {
    s32 cap = *(s32*)((char*)this + 0x178);
    GrowVec* vec = (GrowVec*)((char*)this + 0x170);
    if (vec->m_count == (cap & 0x3fffffff)) {
        grow_597460((Allocator**)&g_exe_00c9d034, vec, 4);
    }
    s32* slot = vec->m_data + vec->m_count;
    s32* const* slotView = &slot;
    **slotView = value;
    ++vec->m_count;
}

struct HolderVec_017c {
    u8 m_pad[0x17c];
    GrowVec m_vec;
    void PushValue_3470(s32 value);
};
DECOMP_OFFSET_ASSERT(HolderVec_017c, m_vec, 0x17c);

// FUNCTION: SpinTires.exe 0x00753470 ?PushValue_3470@HolderVec_017c@exe_aa@@QAEXH@Z size=60
// RELOC: 0x1b DIR32 _g_exe_00c9d034
// RELOC: 0x20 REL32 _grow_597460
void HolderVec_017c::PushValue_3470(s32 value) {
    s32 cap = *(s32*)((char*)this + 0x184);
    GrowVec* vec = (GrowVec*)((char*)this + 0x17c);
    if (vec->m_count == (cap & 0x3fffffff)) {
        grow_597460((Allocator**)&g_exe_00c9d034, vec, 4);
    }
    s32* slot = vec->m_data + vec->m_count;
    s32* const* slotView = &slot;
    **slotView = value;
    ++vec->m_count;
}

struct HolderVec_01a0 {
    u8 m_pad[0x1a0];
    GrowVec m_vec;
    void PushValue_34b0(s32 value);
};
DECOMP_OFFSET_ASSERT(HolderVec_01a0, m_vec, 0x1a0);

// FUNCTION: SpinTires.exe 0x007534b0 ?PushValue_34b0@HolderVec_01a0@exe_aa@@QAEXH@Z size=60
// RELOC: 0x1b DIR32 _g_exe_00c9d034
// RELOC: 0x20 REL32 _grow_597460
void HolderVec_01a0::PushValue_34b0(s32 value) {
    s32 cap = *(s32*)((char*)this + 0x1a8);
    GrowVec* vec = (GrowVec*)((char*)this + 0x1a0);
    if (vec->m_count == (cap & 0x3fffffff)) {
        grow_597460((Allocator**)&g_exe_00c9d034, vec, 4);
    }
    s32* slot = vec->m_data + vec->m_count;
    s32* const* slotView = &slot;
    **slotView = value;
    ++vec->m_count;
}

struct HolderVec_0194 {
    u8 m_pad[0x194];
    GrowVec m_vec;
    void PushValue_34f0(s32 value);
};
DECOMP_OFFSET_ASSERT(HolderVec_0194, m_vec, 0x194);

// FUNCTION: SpinTires.exe 0x007534f0 ?PushValue_34f0@HolderVec_0194@exe_aa@@QAEXH@Z size=60
// RELOC: 0x1b DIR32 _g_exe_00c9d034
// RELOC: 0x20 REL32 _grow_597460
void HolderVec_0194::PushValue_34f0(s32 value) {
    s32 cap = *(s32*)((char*)this + 0x19c);
    GrowVec* vec = (GrowVec*)((char*)this + 0x194);
    if (vec->m_count == (cap & 0x3fffffff)) {
        grow_597460((Allocator**)&g_exe_00c9d034, vec, 4);
    }
    s32* slot = vec->m_data + vec->m_count;
    s32* const* slotView = &slot;
    **slotView = value;
    ++vec->m_count;
}

struct HolderVec_01ac {
    u8 m_pad[0x1ac];
    GrowVec m_vec;
    void PushValue_3530(s32 value);
};
DECOMP_OFFSET_ASSERT(HolderVec_01ac, m_vec, 0x1ac);

// FUNCTION: SpinTires.exe 0x00753530 ?PushValue_3530@HolderVec_01ac@exe_aa@@QAEXH@Z size=60
// RELOC: 0x1b DIR32 _g_exe_00c9d034
// RELOC: 0x20 REL32 _grow_597460
void HolderVec_01ac::PushValue_3530(s32 value) {
    s32 cap = *(s32*)((char*)this + 0x1b4);
    GrowVec* vec = (GrowVec*)((char*)this + 0x1ac);
    if (vec->m_count == (cap & 0x3fffffff)) {
        grow_597460((Allocator**)&g_exe_00c9d034, vec, 4);
    }
    s32* slot = vec->m_data + vec->m_count;
    s32* const* slotView = &slot;
    **slotView = value;
    ++vec->m_count;
}

struct HolderVec_0158 {
    u8 m_pad[0x158];
    GrowVec m_vec;
    void PushValue_3570(s32 value);
};
DECOMP_OFFSET_ASSERT(HolderVec_0158, m_vec, 0x158);

// FUNCTION: SpinTires.exe 0x00753570 ?PushValue_3570@HolderVec_0158@exe_aa@@QAEXH@Z size=60
// RELOC: 0x1b DIR32 _g_exe_00c9d034
// RELOC: 0x20 REL32 _grow_597460
void HolderVec_0158::PushValue_3570(s32 value) {
    s32 cap = *(s32*)((char*)this + 0x160);
    GrowVec* vec = (GrowVec*)((char*)this + 0x158);
    if (vec->m_count == (cap & 0x3fffffff)) {
        grow_597460((Allocator**)&g_exe_00c9d034, vec, 4);
    }
    s32* slot = vec->m_data + vec->m_count;
    s32* const* slotView = &slot;
    **slotView = value;
    ++vec->m_count;
}

struct HolderVec_01b8 {
    u8 m_pad[0x1b8];
    GrowVec m_vec;
    void PushValue_35b0(s32 value);
};
DECOMP_OFFSET_ASSERT(HolderVec_01b8, m_vec, 0x1b8);

// FUNCTION: SpinTires.exe 0x007535b0 ?PushValue_35b0@HolderVec_01b8@exe_aa@@QAEXH@Z size=60
// RELOC: 0x1b DIR32 _g_exe_00c9d034
// RELOC: 0x20 REL32 _grow_597460
void HolderVec_01b8::PushValue_35b0(s32 value) {
    s32 cap = *(s32*)((char*)this + 0x1c0);
    GrowVec* vec = (GrowVec*)((char*)this + 0x1b8);
    if (vec->m_count == (cap & 0x3fffffff)) {
        grow_597460((Allocator**)&g_exe_00c9d034, vec, 4);
    }
    s32* slot = vec->m_data + vec->m_count;
    s32* const* slotView = &slot;
    **slotView = value;
    ++vec->m_count;
}
// TLS-resident allocator table: index global 0x00cba834 -> TlsGetValue -> +0x2c -> vtbl.
extern "C" u32 g_exe_00cba834;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The +0x2c TLS slot is a polymorphic allocator context (__thiscall virtual
// slots +0x04, +0x08), NOT a __stdcall function-pointer table: the target keeps
// `this` in ECX across TlsGetValue and dispatches through the class vtable.
struct TlsVirt {
    virtual void v0();
    virtual void* v1(u32 a);
    virtual void v2(u32 a, u16 w);
};
struct TlsBlock {
    u8 m_pad[0x2c];
    TlsVirt* m2c;
};
DECOMP_OFFSET_ASSERT(TlsBlock, m2c, 0x2c);

// FUNCTION: SpinTires.exe 0x0075a8e0 _fn_a8e0 size=28
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_a8e0(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v1(a);
}

// FUNCTION: SpinTires.exe 0x0075a990 _fn_a990 size=28
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_a990(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v1(a);
}

// FUNCTION: SpinTires.exe 0x0075aa40 _fn_aa40 size=28
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_aa40(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v1(a);
}

// FUNCTION: SpinTires.exe 0x0075b080 _fn_b080 size=28
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_b080(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v1(a);
}

// FUNCTION: SpinTires.exe 0x0075b200 _fn_b200 size=28
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_b200(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v1(a);
}

// FUNCTION: SpinTires.exe 0x0075b3d0 _fn_b3d0 size=28
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_b3d0(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v1(a);
}

// FUNCTION: SpinTires.exe 0x0075fdc0 _fn_fdc0 size=28
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_fdc0(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v1(a);
}

// FUNCTION: SpinTires.exe 0x0075a6e0 _fn_a6e0 size=34
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_a6e0(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    void* p = h->m2c->v1(a);
    *(u16*)((char*)p + 4) = (u16)a;
}

// FUNCTION: SpinTires.exe 0x0075a7b0 _fn_a7b0 size=34
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_a7b0(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    void* p = h->m2c->v1(a);
    *(u16*)((char*)p + 4) = (u16)a;
}

// FUNCTION: SpinTires.exe 0x0075a930 _fn_a930 size=34
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_a930(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    void* p = h->m2c->v1(a);
    *(u16*)((char*)p + 4) = (u16)a;
}

// FUNCTION: SpinTires.exe 0x0075a960 _fn_a960 size=34
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_a960(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    void* p = h->m2c->v1(a);
    *(u16*)((char*)p + 4) = (u16)a;
}

// FUNCTION: SpinTires.exe 0x0075aed0 _fn_aed0 size=34
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_aed0(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    void* p = h->m2c->v1(a);
    *(u16*)((char*)p + 4) = (u16)a;
}

// FUNCTION: SpinTires.exe 0x0075af70 _fn_af70 size=34
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_af70(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    void* p = h->m2c->v1(a);
    *(u16*)((char*)p + 4) = (u16)a;
}

// FUNCTION: SpinTires.exe 0x0075afa0 _fn_afa0 size=34
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_afa0(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    void* p = h->m2c->v1(a);
    *(u16*)((char*)p + 4) = (u16)a;
}

// FUNCTION: SpinTires.exe 0x0075b050 _fn_b050 size=34
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_b050(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    void* p = h->m2c->v1(a);
    *(u16*)((char*)p + 4) = (u16)a;
}

// FUNCTION: SpinTires.exe 0x0075b120 _fn_b120 size=34
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_b120(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    void* p = h->m2c->v1(a);
    *(u16*)((char*)p + 4) = (u16)a;
}

// FUNCTION: SpinTires.exe 0x0075b170 _fn_b170 size=34
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_b170(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    void* p = h->m2c->v1(a);
    *(u16*)((char*)p + 4) = (u16)a;
}

// FUNCTION: SpinTires.exe 0x0075b1a0 _fn_b1a0 size=34
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_b1a0(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    void* p = h->m2c->v1(a);
    *(u16*)((char*)p + 4) = (u16)a;
}

// FUNCTION: SpinTires.exe 0x0075b1d0 _fn_b1d0 size=34
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_b1d0(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    void* p = h->m2c->v1(a);
    *(u16*)((char*)p + 4) = (u16)a;
}

// FUNCTION: SpinTires.exe 0x0075b420 _fn_b420 size=34
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_b420(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    void* p = h->m2c->v1(a);
    *(u16*)((char*)p + 4) = (u16)a;
}

// FUNCTION: SpinTires.exe 0x0075b450 _fn_b450 size=34
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_b450(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    void* p = h->m2c->v1(a);
    *(u16*)((char*)p + 4) = (u16)a;
}

// FUNCTION: SpinTires.exe 0x0075a710 _fn_a710 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_a710(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v2(a, *(u16*)(a + 4));
}

// FUNCTION: SpinTires.exe 0x0075a740 _fn_a740 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_a740(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v2(a, *(u16*)(a + 4));
}

// FUNCTION: SpinTires.exe 0x0075a830 _fn_a830 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_a830(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v2(a, *(u16*)(a + 4));
}

// FUNCTION: SpinTires.exe 0x0075af00 _fn_af00 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_af00(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v2(a, *(u16*)(a + 4));
}

// FUNCTION: SpinTires.exe 0x0075afd0 _fn_afd0 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_afd0(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v2(a, *(u16*)(a + 4));
}

// FUNCTION: SpinTires.exe 0x0075e330 _fn_e330 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_e330(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v2(a, *(u16*)(a + 4));
}

// FUNCTION: SpinTires.exe 0x0075fc10 _fn_fc10 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_fc10(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v2(a, *(u16*)(a + 4));
}

// FUNCTION: SpinTires.exe 0x0075fc80 _fn_fc80 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_fc80(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v2(a, *(u16*)(a + 4));
}

// FUNCTION: SpinTires.exe 0x0075fd20 _fn_fd20 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_fd20(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v2(a, *(u16*)(a + 4));
}

// FUNCTION: SpinTires.exe 0x0075fef0 _fn_fef0 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_fef0(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v2(a, *(u16*)(a + 4));
}

// FUNCTION: SpinTires.exe 0x0075ff90 _fn_ff90 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_ff90(u32 a) {
    TlsBlock* h = (TlsBlock*)TlsGetValue(g_exe_00cba834);
    h->m2c->v2(a, *(u16*)(a + 4));
}
extern "C" void __cdecl grow_8c8060(void* vec, int elem);

// Short-count growable vector (16-bit size/capacity), append one s32.
struct ShortGrowVec {
    s32* m_data;    // +0x00
    u16 m_count;    // +0x04
    u16 m_cap;      // +0x06
    void Push_c0e0(const s32* src);
    void Push_fa00(const s32* src);
    void Push_fa40(const s32* src);
    void Push_fa80(const s32* src);
};
DECOMP_OFFSET_ASSERT(ShortGrowVec, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ShortGrowVec, m_cap, 0x06);

// FUNCTION: SpinTires.exe 0x0075c0e0 ?Push_c0e0@ShortGrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x19 REL32 _grow_8c8060
void ShortGrowVec::Push_c0e0(const s32* src) {
    if (m_count == (m_cap & 0x3fff)) {
        grow_8c8060(this, 4);
    }
    m_data[m_count] = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075fa00 ?Push_fa00@ShortGrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x19 REL32 _grow_8c8060
void ShortGrowVec::Push_fa00(const s32* src) {
    if (m_count == (m_cap & 0x3fff)) {
        grow_8c8060(this, 4);
    }
    m_data[m_count] = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075fa40 ?Push_fa40@ShortGrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x19 REL32 _grow_8c8060
void ShortGrowVec::Push_fa40(const s32* src) {
    if (m_count == (m_cap & 0x3fff)) {
        grow_8c8060(this, 4);
    }
    m_data[m_count] = *src;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0075fa80 ?Push_fa80@ShortGrowVec@exe_aa@@QAEXPBH@Z size=55
// RELOC: 0x19 REL32 _grow_8c8060
void ShortGrowVec::Push_fa80(const s32* src) {
    if (m_count == (m_cap & 0x3fff)) {
        grow_8c8060(this, 4);
    }
    m_data[m_count] = *src;
    ++m_count;
}
// TLS-backed tagged object initializer: installs vtable, conditionally notifies.
struct TlsVirt2 {
    virtual void v0();
    virtual void* v1(u32);
    virtual void v2(void* obj, u16 tag);
};
struct TlsBlock2 {
    u8 m_pad[0x2c];
    TlsVirt2* m2c;
};
DECOMP_OFFSET_ASSERT(TlsBlock2, m2c, 0x2c);

struct TaggedObj_a770 {
    void* m_vtbl;   // +0
    u16 m4;         // +4
    TaggedObj_a770* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TaggedObj_a770, m4, 0x04);

// FUNCTION: SpinTires.exe 0x0075a770 ?Init@TaggedObj_a770@exe_aa@@QAEPAU12@E@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_exe_00cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
TaggedObj_a770* TaggedObj_a770::Init(u8 flag) {
    m_vtbl = &g_exe_00bece58;
    if (flag & 1) {
        TlsBlock2* h = (TlsBlock2*)TlsGetValue(g_exe_00cba834);
        h->m2c->v2(this, m4);
    }
    return this;
}

struct TaggedObj_a8a0 {
    void* m_vtbl;   // +0
    u16 m4;         // +4
    TaggedObj_a8a0* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TaggedObj_a8a0, m4, 0x04);

// FUNCTION: SpinTires.exe 0x0075a8a0 ?Init@TaggedObj_a8a0@exe_aa@@QAEPAU12@E@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_exe_00cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
TaggedObj_a8a0* TaggedObj_a8a0::Init(u8 flag) {
    m_vtbl = &g_exe_00bece58;
    if (flag & 1) {
        TlsBlock2* h = (TlsBlock2*)TlsGetValue(g_exe_00cba834);
        h->m2c->v2(this, m4);
    }
    return this;
}

struct TaggedObj_fc40 {
    void* m_vtbl;   // +0
    u16 m4;         // +4
    TaggedObj_fc40* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TaggedObj_fc40, m4, 0x04);

// FUNCTION: SpinTires.exe 0x0075fc40 ?Init@TaggedObj_fc40@exe_aa@@QAEPAU12@E@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_exe_00cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
TaggedObj_fc40* TaggedObj_fc40::Init(u8 flag) {
    m_vtbl = &g_exe_00bece58;
    if (flag & 1) {
        TlsBlock2* h = (TlsBlock2*)TlsGetValue(g_exe_00cba834);
        h->m2c->v2(this, m4);
    }
    return this;
}

struct TaggedObj_ffd0 {
    void* m_vtbl;   // +0
    u16 m4;         // +4
    TaggedObj_ffd0* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(TaggedObj_ffd0, m4, 0x04);

// FUNCTION: SpinTires.exe 0x0075ffd0 ?Init@TaggedObj_ffd0@exe_aa@@QAEPAU12@E@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_exe_00cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
TaggedObj_ffd0* TaggedObj_ffd0::Init(u8 flag) {
    m_vtbl = &g_exe_00bece58;
    if (flag & 1) {
        TlsBlock2* h = (TlsBlock2*)TlsGetValue(g_exe_00cba834);
        h->m2c->v2(this, m4);
    }
    return this;
}
extern "C" void __fastcall init_756340(void* self);
extern "C" void __fastcall init_79a990(void* self);

struct NotifyObj_e460 {
    u8 m_pad[4];
    u16 m4;         // +4
    NotifyObj_e460* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(NotifyObj_e460, m4, 0x04);

// FUNCTION: SpinTires.exe 0x0075e460 ?Init@NotifyObj_e460@exe_aa@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @init_756340@4
// RELOC: 0x10 DIR32 _g_exe_00cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
NotifyObj_e460* NotifyObj_e460::Init(u8 flag) {
    init_756340(this);
    if (flag & 1) {
        TlsBlock2* h = (TlsBlock2*)TlsGetValue(g_exe_00cba834);
        h->m2c->v2(this, m4);
    }
    return this;
}

struct NotifyObj_fce0 {
    u8 m_pad[4];
    u16 m4;         // +4
    NotifyObj_fce0* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(NotifyObj_fce0, m4, 0x04);

// FUNCTION: SpinTires.exe 0x0075fce0 ?Init@NotifyObj_fce0@exe_aa@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @init_79a990@4
// RELOC: 0x10 DIR32 _g_exe_00cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
NotifyObj_fce0* NotifyObj_fce0::Init(u8 flag) {
    init_79a990(this);
    if (flag & 1) {
        TlsBlock2* h = (TlsBlock2*)TlsGetValue(g_exe_00cba834);
        h->m2c->v2(this, m4);
    }
    return this;
}

struct NotifyObj_fd80 {
    u8 m_pad[4];
    u16 m4;         // +4
    NotifyObj_fd80* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(NotifyObj_fd80, m4, 0x04);

// FUNCTION: SpinTires.exe 0x0075fd80 ?Init@NotifyObj_fd80@exe_aa@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @init_79a990@4
// RELOC: 0x10 DIR32 _g_exe_00cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
NotifyObj_fd80* NotifyObj_fd80::Init(u8 flag) {
    init_79a990(this);
    if (flag & 1) {
        TlsBlock2* h = (TlsBlock2*)TlsGetValue(g_exe_00cba834);
        h->m2c->v2(this, m4);
    }
    return this;
}

struct NotifyObj_ff20 {
    u8 m_pad[4];
    u16 m4;         // +4
    NotifyObj_ff20* Init(u8 flag);
};
DECOMP_OFFSET_ASSERT(NotifyObj_ff20, m4, 0x04);

// FUNCTION: SpinTires.exe 0x0075ff20 ?Init@NotifyObj_ff20@exe_aa@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @init_79a990@4
// RELOC: 0x10 DIR32 _g_exe_00cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
NotifyObj_ff20* NotifyObj_ff20::Init(u8 flag) {
    init_79a990(this);
    if (flag & 1) {
        TlsBlock2* h = (TlsBlock2*)TlsGetValue(g_exe_00cba834);
        h->m2c->v2(this, m4);
    }
    return this;
}
// TLS allocator notification with 4x-scaled size argument.
struct TlsVtbl3 {
    u8 m_pad[4];
    void* (__stdcall* m4)(u32);
    void (__stdcall* m8)(u32, u32);
};
struct TlsCtx3 { TlsVtbl3* m_vtbl; };
struct TlsBlock3 {
    u8 m_pad[0x2c];
    TlsCtx3* m2c;
};
DECOMP_OFFSET_ASSERT(TlsBlock3, m2c, 0x2c);

// FUNCTION: SpinTires.exe 0x0075fb40 _fn_fb40 size=37
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_fb40(u32 a) {
    TlsVtbl3* v = ((TlsBlock3*)TlsGetValue(g_exe_00cba834))->m2c->m_vtbl;
    v->m8(a, a * 4);
}

// FUNCTION: SpinTires.exe 0x0075fba0 _fn_fba0 size=37
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_fba0(u32 a) {
    TlsVtbl3* v = ((TlsBlock3*)TlsGetValue(g_exe_00cba834))->m2c->m_vtbl;
    v->m8(a, a * 4);
}

// FUNCTION: SpinTires.exe 0x0075fe50 _fn_fe50 size=37
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_fe50(u32 a) {
    TlsVtbl3* v = ((TlsBlock3*)TlsGetValue(g_exe_00cba834))->m2c->m_vtbl;
    v->m8(a, a * 4);
}

// FUNCTION: SpinTires.exe 0x0075fe80 _fn_fe80 size=37
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl fn_fe80(u32 a) {
    TlsVtbl3* v = ((TlsBlock3*)TlsGetValue(g_exe_00cba834))->m2c->m_vtbl;
    v->m8(a, a * 4);
}
extern "C" u32 g_exe_00c9d02c;
extern "C" u32 g_exe_00c9d034;

struct ReleaseStride_cec0 {
    void* m_data;   // +0
    s32 m_count;    // +4
    s32 m_cap;      // +8
    void __fastcall Release();
};
DECOMP_OFFSET_ASSERT(ReleaseStride_cec0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ReleaseStride_cec0, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x0075cec0 ?Release@ReleaseStride_cec0@exe_aa@@QAIXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d02c
// RELOC: 0x27 DIR32 _g_exe_00c9d02c
void __fastcall ReleaseStride_cec0::Release() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d02c)->Free(m_data, (cap & 0x3fffffff) * 32);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

struct ReleaseStride_d590 {
    void* m_data;   // +0
    s32 m_count;    // +4
    s32 m_cap;      // +8
    void __fastcall Release();
};
DECOMP_OFFSET_ASSERT(ReleaseStride_d590, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ReleaseStride_d590, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x0075d590 ?Release@ReleaseStride_d590@exe_aa@@QAIXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d02c
// RELOC: 0x27 DIR32 _g_exe_00c9d02c
void __fastcall ReleaseStride_d590::Release() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d02c)->Free(m_data, (cap & 0x3fffffff) * 32);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

struct ReleaseStride_d970 {
    void* m_data;   // +0
    s32 m_count;    // +4
    s32 m_cap;      // +8
    void __fastcall Release();
};
DECOMP_OFFSET_ASSERT(ReleaseStride_d970, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ReleaseStride_d970, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x0075d970 ?Release@ReleaseStride_d970@exe_aa@@QAIXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
void __fastcall ReleaseStride_d970::Release() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

struct ReleaseStride_e180 {
    void* m_data;   // +0
    s32 m_count;    // +4
    s32 m_cap;      // +8
    void __fastcall Release();
};
DECOMP_OFFSET_ASSERT(ReleaseStride_e180, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ReleaseStride_e180, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x0075e180 ?Release@ReleaseStride_e180@exe_aa@@QAIXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
void __fastcall ReleaseStride_e180::Release() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

struct ReleaseStride_d930 {
    void* m_data;   // +0
    s32 m_count;    // +4
    s32 m_cap;      // +8
    void __fastcall Release();
};
DECOMP_OFFSET_ASSERT(ReleaseStride_d930, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ReleaseStride_d930, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x0075d930 ?Release@ReleaseStride_d930@exe_aa@@QAIXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
void __fastcall ReleaseStride_d930::Release() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 12);
    }
    s32* capSlot = &m_cap;
    *capSlot = 0x80000000;
    m_data = 0;
}

struct ReleaseStride_e140 {
    void* m_data;   // +0
    s32 m_count;    // +4
    s32 m_cap;      // +8
    void __fastcall Release();
};
DECOMP_OFFSET_ASSERT(ReleaseStride_e140, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ReleaseStride_e140, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x0075e140 ?Release@ReleaseStride_e140@exe_aa@@QAIXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
void __fastcall ReleaseStride_e140::Release() {
    int cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_data, (cap & 0x3fffffff) * 12);
    }
    s32* capSlot = &m_cap;
    *capSlot = 0x80000000;
    m_data = 0;
}


// Restored fastcall/stdcall accessor and global-address helper family.
struct G { bool g() const; };
extern "C" void __cdecl thunk_target_e3d0();
extern "C" void __cdecl thunk_target_a990();

extern "C" u8 g_exe_00bed160;
extern "C" u8 g_exe_00bfdb80;
extern "C" u8 g_exe_00bfdbe0;
extern "C" u8 g_exe_00cc441c;
extern "C" u8 g_exe_00cc444c;
extern "C" u8 g_exe_00cc447c;
extern "C" u8 g_exe_00cc44ac;
extern "C" u8 g_exe_00cc44dc;
extern "C" u8 g_exe_00cc450c;
extern "C" u8 g_exe_00cc453c;
extern "C" u8 g_exe_00cc456c;
extern "C" u8 g_exe_00cc459c;
extern "C" u8 g_exe_00cc45cc;
extern "C" u8 g_exe_00cc45fc;
extern "C" u8 g_exe_00cc462c;
extern "C" u8 g_exe_00cc465c;
extern "C" u8 g_exe_00cc468c;
extern "C" u8 g_exe_00cc46bc;
extern "C" u8 g_exe_00cc46ec;
extern "C" u8 g_exe_00cc471c;
extern "C" u8 g_exe_00cc474c;
extern "C" u8 g_exe_00cc477c;
extern "C" u8 g_exe_00cc47ac;
extern "C" u8 g_exe_00cc47dc;
extern "C" u8 g_exe_00cc480c;
extern "C" u8 g_exe_00cc483c;
extern "C" u8 g_exe_00cc486c;
extern "C" u8 g_exe_00cc489c;
extern "C" u8 g_exe_00cc48cc;
extern "C" u8 g_exe_00cc48fc;
extern "C" u8 g_exe_00cc492c;
extern "C" u8 g_exe_00cc495c;
extern "C" u8 g_exe_00cc498c;
extern "C" u8 g_exe_00cc49bc;
extern "C" u8 g_exe_00cc49ec;
extern "C" u8 g_exe_00cc4a1c;
extern "C" u8 g_exe_00cc4a4c;
extern "C" u8 g_exe_00cc4a7c;
// FUNCTION: SpinTires.exe 0x0074b5c0 _addr_b5c0 size=6
// RELOC: 0x1 DIR32 _g_exe_00bed160
extern "C" void* __cdecl addr_b5c0();
void* __cdecl addr_b5c0() {
    return &g_exe_00bed160;
}

// FUNCTION: SpinTires.exe 0x00751240 _empty_1240@4 size=3
extern "C" void __stdcall empty_1240(int a0);
void __stdcall empty_1240(int a0) {
    (void)a0;
}

// FUNCTION: SpinTires.exe 0x007513c0 _true_13c0 size=3
extern "C" bool __cdecl true_13c0();
bool __cdecl true_13c0() {
    return true;
}

// FUNCTION: SpinTires.exe 0x00758580 _zero_8580@24 size=5
extern "C" int __stdcall zero_8580(int a0, int a1, int a2, int a3, int a4, int a5);
int __stdcall zero_8580(int a0, int a1, int a2, int a3, int a4, int a5) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00758590 _empty_8590@8 size=3
extern "C" void __stdcall empty_8590(int a0, int a1);
void __stdcall empty_8590(int a0, int a1) {
    (void)a0; (void)a1;
}

// FUNCTION: SpinTires.exe 0x007585a0 _empty_85a0@16 size=3
extern "C" void __stdcall empty_85a0(int a0, int a1, int a2, int a3);
void __stdcall empty_85a0(int a0, int a1, int a2, int a3) {
    (void)a0; (void)a1; (void)a2; (void)a3;
}

// FUNCTION: SpinTires.exe 0x007585b0 _zero_85b0@36 size=5
extern "C" int __stdcall zero_85b0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
int __stdcall zero_85b0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x007585c0 _empty_85c0@8 size=3
extern "C" void __stdcall empty_85c0(int a0, int a1);
void __stdcall empty_85c0(int a0, int a1) {
    (void)a0; (void)a1;
}

// FUNCTION: SpinTires.exe 0x007585d0 _zero_85d0@4 size=5
extern "C" int __stdcall zero_85d0(int a0);
int __stdcall zero_85d0(int a0) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00758800 _true_8800 size=3
extern "C" bool __cdecl true_8800();
bool __cdecl true_8800() {
    return true;
}

// FUNCTION: SpinTires.exe 0x00758810 _true_8810 size=3
extern "C" bool __cdecl true_8810();
bool __cdecl true_8810() {
    return true;
}

// FUNCTION: SpinTires.exe 0x007589c0 _empty_89c0@4 size=3
extern "C" void __stdcall empty_89c0(int a0);
void __stdcall empty_89c0(int a0) {
    (void)a0;
}

// FUNCTION: SpinTires.exe 0x00759a70 @word4_9a70@4 size=5
extern "C" u32 __fastcall word4_9a70(void* self);
u32 __fastcall word4_9a70(void* self) {
    return (u32)*(u16*)((u8*)self + 0x4);
}

// FUNCTION: SpinTires.exe 0x0075f6b0 @word4_f6b0@4 size=5
extern "C" u32 __fastcall word4_f6b0(void* self);
u32 __fastcall word4_f6b0(void* self) {
    return (u32)*(u16*)((u8*)self + 0x4);
}

// FUNCTION: SpinTires.exe 0x00740830 @set4_0830@16 size=7
extern "C" void __fastcall set4_0830(void* self, int a1, int a2, int a3);
void __fastcall set4_0830(void* self, int a1, int a2, int a3) {
    *(u8*)((u8*)self + 4) = 1;
}

// FUNCTION: SpinTires.exe 0x00752cf0 @get50_2cf0@4 size=4
extern "C" u32 __fastcall get50_2cf0(void* self);
u32 __fastcall get50_2cf0(void* self) {
    return *(u32*)((u8*)self + 0x50);
}

// FUNCTION: SpinTires.exe 0x00758740 @get58_8740@4 size=4
extern "C" u32 __fastcall get58_8740(void* self);
u32 __fastcall get58_8740(void* self) {
    return *(u32*)((u8*)self + 0x58);
}

// FUNCTION: SpinTires.exe 0x00758750 @get20_8750@4 size=4
extern "C" u32 __fastcall get20_8750(void* self);
u32 __fastcall get20_8750(void* self) {
    return *(u32*)((u8*)self + 0x20);
}

// FUNCTION: SpinTires.exe 0x00758760 @ptr34_8760@4 size=4
extern "C" void* __fastcall ptr34_8760(void* self);
void* __fastcall ptr34_8760(void* self) {
    return (u8*)self + 0x34;
}

// FUNCTION: SpinTires.exe 0x00758770 @ptr28_8770@4 size=4
extern "C" void* __fastcall ptr28_8770(void* self);
void* __fastcall ptr28_8770(void* self) {
    return (u8*)self + 0x28;
}

// FUNCTION: SpinTires.exe 0x00758790 @get7c_8790@4 size=4
extern "C" u32 __fastcall get7c_8790(void* self);
u32 __fastcall get7c_8790(void* self) {
    return *(u32*)((u8*)self + 0x7c);
}

// FUNCTION: SpinTires.exe 0x007588b0 @ptr10_88b0@4 size=4
extern "C" void* __fastcall ptr10_88b0(void* self);
void* __fastcall ptr10_88b0(void* self) {
    return (u8*)self + 0x10;
}

// FUNCTION: SpinTires.exe 0x00758940 @get18_8940@4 size=4
extern "C" u32 __fastcall get18_8940(void* self);
u32 __fastcall get18_8940(void* self) {
    return *(u32*)((u8*)self + 0x18);
}

// FUNCTION: SpinTires.exe 0x00758970 @ptr4c_8970@4 size=4
extern "C" void* __fastcall ptr4c_8970(void* self);
void* __fastcall ptr4c_8970(void* self) {
    return (u8*)self + 0x4c;
}

// FUNCTION: SpinTires.exe 0x00758980 @ptr3c_8980@4 size=4
extern "C" void* __fastcall ptr3c_8980(void* self);
void* __fastcall ptr3c_8980(void* self) {
    return (u8*)self + 0x3c;
}

// FUNCTION: SpinTires.exe 0x00758a00 @ptr08_8a00@4 size=4
extern "C" void* __fastcall ptr08_8a00(void* self);
void* __fastcall ptr08_8a00(void* self) {
    return (u8*)self + 0x8;
}

// FUNCTION: SpinTires.exe 0x00758a10 @ptr14_8a10@4 size=4
extern "C" void* __fastcall ptr14_8a10(void* self);
void* __fastcall ptr14_8a10(void* self) {
    return (u8*)self + 0x14;
}

// FUNCTION: SpinTires.exe 0x00758a20 @ptr20_8a20@4 size=4
extern "C" void* __fastcall ptr20_8a20(void* self);
void* __fastcall ptr20_8a20(void* self) {
    return (u8*)self + 0x20;
}

// FUNCTION: SpinTires.exe 0x00758a30 @ptr2c_8a30@4 size=4
extern "C" void* __fastcall ptr2c_8a30(void* self);
void* __fastcall ptr2c_8a30(void* self) {
    return (u8*)self + 0x2c;
}

// FUNCTION: SpinTires.exe 0x00758a70 @flt14_8a70@4 size=4
extern "C" float __fastcall flt14_8a70(void* self);
float __fastcall flt14_8a70(void* self) {
    return *(float*)((u8*)self + 0x14);
}

// FUNCTION: SpinTires.exe 0x00758a80 @flt18_8a80@4 size=4
extern "C" float __fastcall flt18_8a80(void* self);
float __fastcall flt18_8a80(void* self) {
    return *(float*)((u8*)self + 0x18);
}

// FUNCTION: SpinTires.exe 0x00758a90 @get08_8a90@4 size=4
extern "C" u32 __fastcall get08_8a90(void* self);
u32 __fastcall get08_8a90(void* self) {
    return *(u32*)((u8*)self + 0x8);
}

// FUNCTION: SpinTires.exe 0x00758aa0 @flt1c_8aa0@4 size=4
extern "C" float __fastcall flt1c_8aa0(void* self);
float __fastcall flt1c_8aa0(void* self) {
    return *(float*)((u8*)self + 0x1c);
}

// FUNCTION: SpinTires.exe 0x00758ab0 @get18_8ab0@4 size=4
extern "C" u32 __fastcall get18_8ab0(void* self);
u32 __fastcall get18_8ab0(void* self) {
    return *(u32*)((u8*)self + 0x18);
}

// FUNCTION: SpinTires.exe 0x00758ad0 @ptr10_8ad0@4 size=4
extern "C" void* __fastcall ptr10_8ad0(void* self);
void* __fastcall ptr10_8ad0(void* self) {
    return (u8*)self + 0x10;
}

// FUNCTION: SpinTires.exe 0x00758b70 @word0_8b70@4 size=4
extern "C" u32 __fastcall word0_8b70(void* self);
u32 __fastcall word0_8b70(void* self) {
    return (u32)*(u16*)self;
}

// FUNCTION: SpinTires.exe 0x00758cc0 @sbyte0_8cc0@4 size=4
extern "C" s32 __fastcall sbyte0_8cc0(void* self);
s32 __fastcall sbyte0_8cc0(void* self) {
    return *(s8*)self;
}

// FUNCTION: SpinTires.exe 0x00758d00 @sbyte0_8d00@4 size=4
extern "C" s32 __fastcall sbyte0_8d00(void* self);
s32 __fastcall sbyte0_8d00(void* self) {
    return *(s8*)self;
}

// FUNCTION: SpinTires.exe 0x00758d30 @sbyte0_8d30@4 size=4
extern "C" s32 __fastcall sbyte0_8d30(void* self);
s32 __fastcall sbyte0_8d30(void* self) {
    return *(s8*)self;
}

// FUNCTION: SpinTires.exe 0x0075b150 @word0_b150@4 size=4
extern "C" u32 __fastcall word0_b150(void* self);
u32 __fastcall word0_b150(void* self) {
    return (u32)*(u16*)self;
}

// FUNCTION: SpinTires.exe 0x0075f770 @ptr10_f770@4 size=4
extern "C" void* __fastcall ptr10_f770(void* self);
void* __fastcall ptr10_f770(void* self) {
    return (u8*)self + 0x10;
}

// FUNCTION: SpinTires.exe 0x00750760 _addr_0760 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc495c
extern "C" void* __cdecl addr_0760();
void* __cdecl addr_0760() {
    return &g_exe_00cc495c;
}

// FUNCTION: SpinTires.exe 0x00750780 _addr_0780 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc486c
extern "C" void* __cdecl addr_0780();
void* __cdecl addr_0780() {
    return &g_exe_00cc486c;
}

// FUNCTION: SpinTires.exe 0x007507a0 _addr_07a0 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc447c
extern "C" void* __cdecl addr_07a0();
void* __cdecl addr_07a0() {
    return &g_exe_00cc447c;
}

// FUNCTION: SpinTires.exe 0x007507c0 _addr_07c0 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc489c
extern "C" void* __cdecl addr_07c0();
void* __cdecl addr_07c0() {
    return &g_exe_00cc489c;
}

// FUNCTION: SpinTires.exe 0x00750800 _addr_0800 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc47ac
extern "C" void* __cdecl addr_0800();
void* __cdecl addr_0800() {
    return &g_exe_00cc47ac;
}

// FUNCTION: SpinTires.exe 0x00750820 _addr_0820 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc45cc
extern "C" void* __cdecl addr_0820();
void* __cdecl addr_0820() {
    return &g_exe_00cc45cc;
}

// FUNCTION: SpinTires.exe 0x00750840 _addr_0840 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc4a7c
extern "C" void* __cdecl addr_0840();
void* __cdecl addr_0840() {
    return &g_exe_00cc4a7c;
}

// FUNCTION: SpinTires.exe 0x00750860 _addr_0860 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc471c
extern "C" void* __cdecl addr_0860();
void* __cdecl addr_0860() {
    return &g_exe_00cc471c;
}

// FUNCTION: SpinTires.exe 0x00750880 _addr_0880 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc4a4c
extern "C" void* __cdecl addr_0880();
void* __cdecl addr_0880() {
    return &g_exe_00cc4a4c;
}

// FUNCTION: SpinTires.exe 0x007508a0 _addr_08a0 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc44ac
extern "C" void* __cdecl addr_08a0();
void* __cdecl addr_08a0() {
    return &g_exe_00cc44ac;
}

// FUNCTION: SpinTires.exe 0x007508c0 _addr_08c0 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc498c
extern "C" void* __cdecl addr_08c0();
void* __cdecl addr_08c0() {
    return &g_exe_00cc498c;
}

// FUNCTION: SpinTires.exe 0x007508e0 _addr_08e0 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc441c
extern "C" void* __cdecl addr_08e0();
void* __cdecl addr_08e0() {
    return &g_exe_00cc441c;
}

// FUNCTION: SpinTires.exe 0x00750900 _addr_0900 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc48cc
extern "C" void* __cdecl addr_0900();
void* __cdecl addr_0900() {
    return &g_exe_00cc48cc;
}

// FUNCTION: SpinTires.exe 0x00750920 _addr_0920 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc49ec
extern "C" void* __cdecl addr_0920();
void* __cdecl addr_0920() {
    return &g_exe_00cc49ec;
}

// FUNCTION: SpinTires.exe 0x00750940 _addr_0940 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc47dc
extern "C" void* __cdecl addr_0940();
void* __cdecl addr_0940() {
    return &g_exe_00cc47dc;
}

// FUNCTION: SpinTires.exe 0x00750960 _addr_0960 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc48fc
extern "C" void* __cdecl addr_0960();
void* __cdecl addr_0960() {
    return &g_exe_00cc48fc;
}

// FUNCTION: SpinTires.exe 0x00750980 _addr_0980 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc474c
extern "C" void* __cdecl addr_0980();
void* __cdecl addr_0980() {
    return &g_exe_00cc474c;
}

// FUNCTION: SpinTires.exe 0x007509a0 _addr_09a0 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc45fc
extern "C" void* __cdecl addr_09a0();
void* __cdecl addr_09a0() {
    return &g_exe_00cc45fc;
}

// FUNCTION: SpinTires.exe 0x007509c0 _addr_09c0 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc477c
extern "C" void* __cdecl addr_09c0();
void* __cdecl addr_09c0() {
    return &g_exe_00cc477c;
}

// FUNCTION: SpinTires.exe 0x007509e0 _addr_09e0 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc44dc
extern "C" void* __cdecl addr_09e0();
void* __cdecl addr_09e0() {
    return &g_exe_00cc44dc;
}

// FUNCTION: SpinTires.exe 0x00750a00 _addr_0a00 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc46bc
extern "C" void* __cdecl addr_0a00();
void* __cdecl addr_0a00() {
    return &g_exe_00cc46bc;
}

// FUNCTION: SpinTires.exe 0x00750a20 _addr_0a20 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc492c
extern "C" void* __cdecl addr_0a20();
void* __cdecl addr_0a20() {
    return &g_exe_00cc492c;
}

// FUNCTION: SpinTires.exe 0x00750a40 _addr_0a40 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc459c
extern "C" void* __cdecl addr_0a40();
void* __cdecl addr_0a40() {
    return &g_exe_00cc459c;
}

// FUNCTION: SpinTires.exe 0x00750a60 _addr_0a60 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc468c
extern "C" void* __cdecl addr_0a60();
void* __cdecl addr_0a60() {
    return &g_exe_00cc468c;
}

// FUNCTION: SpinTires.exe 0x00750a80 _addr_0a80 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc462c
extern "C" void* __cdecl addr_0a80();
void* __cdecl addr_0a80() {
    return &g_exe_00cc462c;
}

// FUNCTION: SpinTires.exe 0x00750aa0 _addr_0aa0 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc4a1c
extern "C" void* __cdecl addr_0aa0();
void* __cdecl addr_0aa0() {
    return &g_exe_00cc4a1c;
}

// FUNCTION: SpinTires.exe 0x00750ac0 _addr_0ac0 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc465c
extern "C" void* __cdecl addr_0ac0();
void* __cdecl addr_0ac0() {
    return &g_exe_00cc465c;
}

// FUNCTION: SpinTires.exe 0x00750ae0 _addr_0ae0 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc444c
extern "C" void* __cdecl addr_0ae0();
void* __cdecl addr_0ae0() {
    return &g_exe_00cc444c;
}

// FUNCTION: SpinTires.exe 0x00750b00 _addr_0b00 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc450c
extern "C" void* __cdecl addr_0b00();
void* __cdecl addr_0b00() {
    return &g_exe_00cc450c;
}

// FUNCTION: SpinTires.exe 0x00750b20 _addr_0b20 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc49bc
extern "C" void* __cdecl addr_0b20();
void* __cdecl addr_0b20() {
    return &g_exe_00cc49bc;
}

// FUNCTION: SpinTires.exe 0x00750b40 _addr_0b40 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc456c
extern "C" void* __cdecl addr_0b40();
void* __cdecl addr_0b40() {
    return &g_exe_00cc456c;
}

// FUNCTION: SpinTires.exe 0x00750b60 _addr_0b60 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc483c
extern "C" void* __cdecl addr_0b60();
void* __cdecl addr_0b60() {
    return &g_exe_00cc483c;
}

// FUNCTION: SpinTires.exe 0x00750b80 _addr_0b80 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc480c
extern "C" void* __cdecl addr_0b80();
void* __cdecl addr_0b80() {
    return &g_exe_00cc480c;
}

// FUNCTION: SpinTires.exe 0x00750ba0 _addr_0ba0 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc453c
extern "C" void* __cdecl addr_0ba0();
void* __cdecl addr_0ba0() {
    return &g_exe_00cc453c;
}

// FUNCTION: SpinTires.exe 0x00750bd0 _addr_0bd0 size=6
// RELOC: 0x1 DIR32 _g_exe_00cc46ec
extern "C" void* __cdecl addr_0bd0();
void* __cdecl addr_0bd0() {
    return &g_exe_00cc46ec;
}

// FUNCTION: SpinTires.exe 0x0075b2a0 @tag01_b2a0@4 size=6
extern "C" void* __fastcall tag01_b2a0(void* self);
void* __fastcall tag01_b2a0(void* self) {
    *(u8*)self = 0x1;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b2b0 @tag02_b2b0@4 size=6
extern "C" void* __fastcall tag02_b2b0(void* self);
void* __fastcall tag02_b2b0(void* self) {
    *(u8*)self = 0x2;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b2c0 @tag07_b2c0@4 size=6
extern "C" void* __fastcall tag07_b2c0(void* self);
void* __fastcall tag07_b2c0(void* self) {
    *(u8*)self = 0x7;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b2d0 @tag08_b2d0@4 size=6
extern "C" void* __fastcall tag08_b2d0(void* self);
void* __fastcall tag08_b2d0(void* self) {
    *(u8*)self = 0x8;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b2e0 @tag09_b2e0@4 size=6
extern "C" void* __fastcall tag09_b2e0(void* self);
void* __fastcall tag09_b2e0(void* self) {
    *(u8*)self = 0x9;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b2f0 @tag0a_b2f0@4 size=6
extern "C" void* __fastcall tag0a_b2f0(void* self);
void* __fastcall tag0a_b2f0(void* self) {
    *(u8*)self = 0xa;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b300 @tag0b_b300@4 size=6
extern "C" void* __fastcall tag0b_b300(void* self);
void* __fastcall tag0b_b300(void* self) {
    *(u8*)self = 0xb;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b310 @tag0c_b310@4 size=6
extern "C" void* __fastcall tag0c_b310(void* self);
void* __fastcall tag0c_b310(void* self) {
    *(u8*)self = 0xc;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b320 @tag0e_b320@4 size=6
extern "C" void* __fastcall tag0e_b320(void* self);
void* __fastcall tag0e_b320(void* self) {
    *(u8*)self = 0xe;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b330 @tag0f_b330@4 size=6
extern "C" void* __fastcall tag0f_b330(void* self);
void* __fastcall tag0f_b330(void* self) {
    *(u8*)self = 0xf;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b340 @tag10_b340@4 size=6
extern "C" void* __fastcall tag10_b340(void* self);
void* __fastcall tag10_b340(void* self) {
    *(u8*)self = 0x10;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b350 @tag11_b350@4 size=6
extern "C" void* __fastcall tag11_b350(void* self);
void* __fastcall tag11_b350(void* self) {
    *(u8*)self = 0x11;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b360 @tag13_b360@4 size=6
extern "C" void* __fastcall tag13_b360(void* self);
void* __fastcall tag13_b360(void* self) {
    *(u8*)self = 0x13;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b370 @tag14_b370@4 size=6
extern "C" void* __fastcall tag14_b370(void* self);
void* __fastcall tag14_b370(void* self) {
    *(u8*)self = 0x14;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b380 @tag15_b380@4 size=6
extern "C" void* __fastcall tag15_b380(void* self);
void* __fastcall tag15_b380(void* self) {
    *(u8*)self = 0x15;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b390 @tag16_b390@4 size=6
extern "C" void* __fastcall tag16_b390(void* self);
void* __fastcall tag16_b390(void* self) {
    *(u8*)self = 0x16;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b3a0 @tag18_b3a0@4 size=6
extern "C" void* __fastcall tag18_b3a0(void* self);
void* __fastcall tag18_b3a0(void* self) {
    *(u8*)self = 0x18;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b3b0 @tag21_b3b0@4 size=6
extern "C" void* __fastcall tag21_b3b0(void* self);
void* __fastcall tag21_b3b0(void* self) {
    *(u8*)self = 0x21;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075b3c0 @tag25_b3c0@4 size=6
extern "C" void* __fastcall tag25_b3c0(void* self);
void* __fastcall tag25_b3c0(void* self) {
    *(u8*)self = 0x25;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075f9d0 @tag22_f9d0@4 size=6
extern "C" void* __fastcall tag22_f9d0(void* self);
void* __fastcall tag22_f9d0(void* self) {
    *(u8*)self = 0x22;
    return self;
}

// FUNCTION: SpinTires.exe 0x0075f9e0 @tag23_f9e0@4 size=6
extern "C" void* __fastcall tag23_f9e0(void* self);
void* __fastcall tag23_f9e0(void* self) {
    *(u8*)self = 0x23;
    return self;
}

// FUNCTION: SpinTires.exe 0x007511c0 @fltptr14_11c0@4 size=7
extern "C" float __fastcall fltptr14_11c0(void* self);
float __fastcall fltptr14_11c0(void* self) {
    return *(float*)((u8*)*(void**)((u8*)self + 8) + 0x14);
}

// FUNCTION: SpinTires.exe 0x007511d0 @fltptr18_11d0@4 size=7
extern "C" float __fastcall fltptr18_11d0(void* self);
float __fastcall fltptr18_11d0(void* self) {
    return *(float*)((u8*)*(void**)((u8*)self + 8) + 0x18);
}

// FUNCTION: SpinTires.exe 0x007512b0 @get1d4_12b0@4 size=7
extern "C" u32 __fastcall get1d4_12b0(void* self);
u32 __fastcall get1d4_12b0(void* self) {
    return *(u32*)((u8*)self + 0x1d4);
}

// FUNCTION: SpinTires.exe 0x00758630 @store0_8630@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bfdb80
extern "C" void __fastcall store0_8630(void* self);
void __fastcall store0_8630(void* self) {
    *(u32*)self = (u32)&g_exe_00bfdb80;
}

// FUNCTION: SpinTires.exe 0x00758780 @ptr11c_8780@4 size=7
extern "C" void* __fastcall ptr11c_8780(void* self);
void* __fastcall ptr11c_8780(void* self) {
    return (u8*)self + 0x11c;
}

// FUNCTION: SpinTires.exe 0x007587a0 @inc94_87a0@4 size=7
extern "C" void __fastcall inc94_87a0(void* self);
void __fastcall inc94_87a0(void* self) {
    ++*(u32*)((u8*)self + 0x94);
}

// FUNCTION: SpinTires.exe 0x007587b0 @dec94_87b0@4 size=7
extern "C" void __fastcall dec94_87b0(void* self);
void __fastcall dec94_87b0(void* self) {
    --*(u32*)((u8*)self + 0x94);
}

// FUNCTION: SpinTires.exe 0x007587c0 @get94_87c0@4 size=7
extern "C" u32 __fastcall get94_87c0(void* self);
u32 __fastcall get94_87c0(void* self) {
    return *(u32*)((u8*)self + 0x94);
}

// FUNCTION: SpinTires.exe 0x00758820 @ptrA0_8820@4 size=7
extern "C" void* __fastcall ptrA0_8820(void* self);
void* __fastcall ptrA0_8820(void* self) {
    return (u8*)self + 0xa0;
}

// FUNCTION: SpinTires.exe 0x00758990 @store0_8990@4 size=7
extern "C" void __fastcall store0_8990(void* self);
void __fastcall store0_8990(void* self) {
    *(u32*)self = 0;
}

// FUNCTION: SpinTires.exe 0x007589b0 @store0_89b0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bfdbe0
extern "C" void __fastcall store0_89b0(void* self);
void __fastcall store0_89b0(void* self) {
    *(u32*)self = (u32)&g_exe_00bfdbe0;
}

// FUNCTION: SpinTires.exe 0x00758b40 @ptrE0_8b40@4 size=7
extern "C" void* __fastcall ptrE0_8b40(void* self);
void* __fastcall ptrE0_8b40(void* self) {
    return (u8*)self + 0xe0;
}

// FUNCTION: SpinTires.exe 0x00758b50 @getC8_8b50@4 size=7
extern "C" u32 __fastcall getC8_8b50(void* self);
u32 __fastcall getC8_8b50(void* self) {
    return *(u32*)((u8*)self + 0xc8);
}

// FUNCTION: SpinTires.exe 0x0075aec0 @ptrA0_aec0@4 size=7
extern "C" void* __fastcall ptrA0_aec0(void* self);
void* __fastcall ptrA0_aec0(void* self) {
    return (u8*)self + 0xa0;
}

// FUNCTION: SpinTires.exe 0x0075e9d0 @ptrB0_e9d0@4 size=7
extern "C" void* __fastcall ptrB0_e9d0(void* self);
void* __fastcall ptrB0_e9d0(void* self) {
    return (u8*)self + 0xb0;
}

// FUNCTION: SpinTires.exe 0x0075f8c0 @getD0_f8c0@4 size=7
extern "C" u32 __fastcall getD0_f8c0(void* self);
u32 __fastcall getD0_f8c0(void* self) {
    return *(u32*)((u8*)self + 0xd0);
}

// FUNCTION: SpinTires.exe 0x0075f8e0 @ptrB0_f8e0@4 size=7
extern "C" void* __fastcall ptrB0_f8e0(void* self);
void* __fastcall ptrB0_f8e0(void* self) {
    return (u8*)self + 0xb0;
}

// FUNCTION: SpinTires.exe 0x0075b160 @ge1a_b160@4 size=8
extern "C" u32 __fastcall ge1a_b160(void* self);
u32 __fastcall ge1a_b160(void* self) {
    return (u32)(*(u16*)self >= 0x1a);
}

// FUNCTION: SpinTires.exe 0x0075f700 @word4_f700@4 size=5
extern "C" u32 __fastcall word4_f700(void* self);
u32 __fastcall word4_f700(void* self) {
    return (u32)*(u16*)((u8*)self + 0x4);
}

// FUNCTION: SpinTires.exe 0x0075a810 @ptr08_a810@20 size=6
extern "C" void* __fastcall ptr08_a810(void* self, int a1, int a2, int a3, int a4);
void* __fastcall ptr08_a810(void* self, int a1, int a2, int a3, int a4) {
    return (u8*)self + 8;
}

// FUNCTION: SpinTires.exe 0x007408a0 _sqrtf_08a0 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl sqrtf_08a0(float x);
float __cdecl sqrtf_08a0(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007416e0 _sqrtf_16e0 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl sqrtf_16e0(float x);
float __cdecl sqrtf_16e0(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x00745690 _sqrtf_5690 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl sqrtf_5690(float x);
float __cdecl sqrtf_5690(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007408c0 _rsqrtf_08c0 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl rsqrtf_08c0(float x);
float __cdecl rsqrtf_08c0(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x00741700 _rsqrtf_1700 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl rsqrtf_1700(float x);
float __cdecl rsqrtf_1700(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007456b0 _rsqrtf_56b0 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl rsqrtf_56b0(float x);
float __cdecl rsqrtf_56b0(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x00751090 _sqrtf_1090 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl sqrtf_1090(float x);
float __cdecl sqrtf_1090(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x0075e450 _thunk_e450 size=5
// RELOC: 0x1 REL32 _thunk_target_e3d0
extern "C" void __cdecl thunk_e450();
void __cdecl thunk_e450() {
    thunk_target_e3d0();
}

// FUNCTION: SpinTires.exe 0x0075f880 _thunk_f880 size=5
// RELOC: 0x1 REL32 _thunk_target_a990
extern "C" void __cdecl thunk_f880();
void __cdecl thunk_f880() {
    thunk_target_a990();
}

// FUNCTION: SpinTires.exe 0x0075fee0 _thunk_fee0 size=5
// RELOC: 0x1 REL32 _thunk_target_a990
extern "C" void __cdecl thunk_fee0();
void __cdecl thunk_fee0() {
    thunk_target_a990();
}

// FUNCTION: SpinTires.exe 0x00751200 @fwd_1200@4 size=8
// RELOC: 0x4 REL32 ?g@G@exe_aa@@QBE_NXZ
extern "C" void __fastcall fwd_1200(void* self);
void __fastcall fwd_1200(void* self) {
    ((G*)*(G**)((u8*)self + 8))->g();
}

struct DtorA {
    void* m0;
    void* Destroy(int flags);
    void* Destroy2(int flags);
    void* Destroy3(int flags);
};
// FUNCTION: SpinTires.exe 0x00758640 ?Destroy@DtorA@exe_aa@@QAEPAXH@Z size=31
// RELOC: 0xa DIR32 _g_exe_00bfdb80
void* DtorA::Destroy(int flags) {
    m0 = &g_exe_00bfdb80;
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007586c0 ?Destroy2@DtorA@exe_aa@@QAEPAXH@Z size=31
// RELOC: 0xa DIR32 _g_exe_00bfdb90
void* DtorA::Destroy2(int flags) {
    m0 = &g_exe_00bfdb90;
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007589d0 ?Destroy3@DtorA@exe_aa@@QAEPAXH@Z size=31
// RELOC: 0xa DIR32 _g_exe_00bfdbe0
void* DtorA::Destroy3(int flags) {
    m0 = &g_exe_00bfdbe0;
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct Releaser {
    void release();
};
struct Holder {
    Releaser* m0;
    void Clear();
};
// FUNCTION: SpinTires.exe 0x0075f690 ?Clear@Holder@exe_aa@@QAEXXZ size=22
// RELOC: 0xa REL32 ?release@Releaser@exe_aa@@QAEXXZ
void Holder::Clear() {
    if (m0) {
        m0->release();
    }
    m0 = 0;
}

struct CtorBase {
    void init();
};
struct CtorX : CtorBase {
    u8 m_pad[0x118];
    u32 m118;
    CtorX* InitA();
    CtorX* InitB();
};
// FUNCTION: SpinTires.exe 0x0075f840 ?InitA@CtorX@exe_aa@@QAEPAU12@XZ size=28
// RELOC: 0x4 REL32 ?init@CtorBase@exe_aa@@QAEXXZ
// RELOC: 0xa DIR32 _g_exe_00bfdf4c
CtorX* CtorX::InitA() {
    CtorBase::init();
    *(void**)this = &g_exe_00bfdf4c;
    m118 = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0075f860 ?InitB@CtorX@exe_aa@@QAEPAU12@XZ size=28
// RELOC: 0x4 REL32 ?init@CtorBase@exe_aa@@QAEXXZ
// RELOC: 0x14 DIR32 _g_exe_00bfdfbc
CtorX* CtorX::InitB() {
    CtorBase::init();
    m118 = 0;
    *(void**)this = &g_exe_00bfdfbc;
    return this;
}

extern "C" u32 g_exe_00bfdbf0;

struct Sub18 {
    void init();
};
struct E360 {
    u8 m_pad[0x14];
    u32 m14;
    Sub18 m18;
    void Init();
};
// FUNCTION: SpinTires.exe 0x0075e360 ?Init@E360@exe_aa@@QAEXXZ size=26
// RELOC: 0x7 REL32 ?init@Sub18@exe_aa@@QAEXXZ
// RELOC: 0xe DIR32 _g_exe_00bfdbf0
// RELOC: 0x14 DIR32 _g_exe_00bece58
void E360::Init() {
    m18.init();
    m14 = (u32)&g_exe_00bfdbf0;
    *(void**)this = &g_exe_00bece58;
}

extern "C" void __stdcall target_cbc0(void* p, int a, int b);
// Residue: target `mov edx, [esp+0x4]` vs base `mov ecx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0075cbc0 _cb_cbc0@8 size=23
// RELOC: 0xb DIR32 _g_exe_00c9d02c
// RELOC: 0x10 REL32 _target_cbc0@12
extern "C" void __stdcall cb_cbc0(int a, int b) {
    target_cbc0(&g_exe_00c9d02c, a, b);
}


// Guarded ref-count assignment and critical-section dispatch helpers.
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" void __fastcall addref_595340(void* p);
extern "C" void __fastcall release_5953e0(void* p);
extern "C" void __stdcall release_783ad0(void* p);
extern "C" void __fastcall cleanup_784ff0(void* p);

struct RefAssign_8f10 {
    void* m0;
    RefAssign_8f10* Assign(RefAssign_8f10* src);
};

// FUNCTION: SpinTires.exe 0x00758f10 ?Assign@RefAssign_8f10@exe_aa@@QAEPAU12@PAU12@@Z size=30
// RELOC: 0xf REL32 @addref_595340@4
RefAssign_8f10* RefAssign_8f10::Assign(RefAssign_8f10* src) {
    void* p = src->m0;
    if (p) {
        addref_595340(p);
    }
    m0 = src->m0;
    return this;
}

struct RefAssign_8f60 {
    void* m0;
    RefAssign_8f60* Assign(RefAssign_8f60* src);
};

// FUNCTION: SpinTires.exe 0x00758f60 ?Assign@RefAssign_8f60@exe_aa@@QAEPAU12@PAU12@@Z size=30
// RELOC: 0xf REL32 @addref_595340@4
RefAssign_8f60* RefAssign_8f60::Assign(RefAssign_8f60* src) {
    void* p = src->m0;
    if (p) {
        addref_595340(p);
    }
    m0 = src->m0;
    return this;
}

struct RefAssign_8fb0 {
    void* m0;
    RefAssign_8fb0* Assign(RefAssign_8fb0* src);
};

// FUNCTION: SpinTires.exe 0x00758fb0 ?Assign@RefAssign_8fb0@exe_aa@@QAEPAU12@PAU12@@Z size=30
// RELOC: 0xf REL32 @addref_595340@4
RefAssign_8fb0* RefAssign_8fb0::Assign(RefAssign_8fb0* src) {
    void* p = src->m0;
    if (p) {
        addref_595340(p);
    }
    m0 = src->m0;
    return this;
}

struct RefSet_8f30 {
    void* m0;
    void Set(void* p);
};

// FUNCTION: SpinTires.exe 0x00758f30 ?Set@RefSet_8f30@exe_aa@@QAEXPAX@Z size=37
// RELOC: 0xf REL32 @addref_595340@4
// RELOC: 0x1a REL32 @release_5953e0@4
void RefSet_8f30::Set(void* p) {
    if (p) {
        addref_595340(p);
    }
    void* old = m0;
    if (old) {
        release_5953e0(old);
    }
    m0 = p;
}

struct RefSet_8f80 {
    void* m0;
    void Set(void* p);
};

// FUNCTION: SpinTires.exe 0x00758f80 ?Set@RefSet_8f80@exe_aa@@QAEXPAX@Z size=37
// RELOC: 0xf REL32 @addref_595340@4
// RELOC: 0x1a REL32 @release_5953e0@4
void RefSet_8f80::Set(void* p) {
    if (p) {
        addref_595340(p);
    }
    void* old = m0;
    if (old) {
        release_5953e0(old);
    }
    m0 = p;
}

struct RefSet_8fe0 {
    void* m0;
    void Set(void* p);
};

// FUNCTION: SpinTires.exe 0x00758fe0 ?Set@RefSet_8fe0@exe_aa@@QAEXPAX@Z size=37
// RELOC: 0xf REL32 @addref_595340@4
// RELOC: 0x1a REL32 @release_5953e0@4
void RefSet_8fe0::Set(void* p) {
    if (p) {
        addref_595340(p);
    }
    void* old = m0;
    if (old) {
        release_5953e0(old);
    }
    m0 = p;
}

struct CSLock_13d0 {
    u8 m_pad[0xbc];
    void* m_cs;
    void enter(int a);
};
DECOMP_OFFSET_ASSERT(CSLock_13d0, m_cs, 0xbc);

// FUNCTION: SpinTires.exe 0x007513d0 ?enter@CSLock_13d0@exe_aa@@QAEXH@Z size=23
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
void CSLock_13d0::enter(int a) {
    if (m_cs) {
        EnterCriticalSection(m_cs);
    }
}

struct CSLock_13f0 {
    u8 m_pad[0xbc];
    void* m_cs;
    void enter(int a);
};
DECOMP_OFFSET_ASSERT(CSLock_13f0, m_cs, 0xbc);

// FUNCTION: SpinTires.exe 0x007513f0 ?enter@CSLock_13f0@exe_aa@@QAEXH@Z size=23
// RELOC: 0x10 DIR32 __imp__EnterCriticalSection@4
void CSLock_13f0::enter(int a) {
    if (m_cs) {
        EnterCriticalSection(m_cs);
    }
}

struct CSLock_1410 {
    u8 m_pad[0xbc];
    void* m_cs;
    void leave(int a);
};
DECOMP_OFFSET_ASSERT(CSLock_1410, m_cs, 0xbc);

// FUNCTION: SpinTires.exe 0x00751410 ?leave@CSLock_1410@exe_aa@@QAEXH@Z size=23
// RELOC: 0x10 DIR32 __imp__LeaveCriticalSection@4
void CSLock_1410::leave(int a) {
    if (m_cs) {
        LeaveCriticalSection(m_cs);
    }
}

struct CSLock_1430 {
    u8 m_pad[0xbc];
    void* m_cs;
    void leave(int a);
};
DECOMP_OFFSET_ASSERT(CSLock_1430, m_cs, 0xbc);

// FUNCTION: SpinTires.exe 0x00751430 ?leave@CSLock_1430@exe_aa@@QAEXH@Z size=23
// RELOC: 0x10 DIR32 __imp__LeaveCriticalSection@4
void CSLock_1430::leave(int a) {
    if (m_cs) {
        LeaveCriticalSection(m_cs);
    }
}

struct RelObj_0e60 { void* m0; void* Fn_0e60(int flag); };
struct RelObj_0e80 { void* m0; void* Fn_0e80(int flag); };

// FUNCTION: SpinTires.exe 0x00750c00 _fn_0c00 size=25
// RELOC: 0x14 REL32 _release_783ad0@4
extern "C" void __cdecl fn_0c00(void* p, int flag) {
    if (p && flag) {
        release_783ad0(*(void**)((u8*)p + 8));
    }
}

// FUNCTION: SpinTires.exe 0x00750c20 _fn_0c20 size=25
// RELOC: 0x14 REL32 _release_783ad0@4
extern "C" void __cdecl fn_0c20(void* p, int flag) {
    if (p && flag) {
        release_783ad0(*(void**)((u8*)p + 8));
    }
}

// FUNCTION: SpinTires.exe 0x00750e60 ?Fn_0e60@RelObj_0e60@exe_aa@@QAEPAXH@Z size=25
// RELOC: 0xf REL32 _release_783ad0@4
void* RelObj_0e60::Fn_0e60(int flag) {
    if (flag) {
        release_783ad0(*(void**)((u8*)this + 8));
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00750e80 ?Fn_0e80@RelObj_0e80@exe_aa@@QAEPAXH@Z size=25
// RELOC: 0xf REL32 _release_783ad0@4
void* RelObj_0e80::Fn_0e80(int flag) {
    if (flag) {
        release_783ad0(*(void**)((u8*)this + 8));
    }
    return this;
}

struct Cleanup_12c0 { u8 m_pad[0x8c]; u32 m_field; void Run(); };

// FUNCTION: SpinTires.exe 0x007512c0 ?Run@Cleanup_12c0@exe_aa@@QAEXXZ size=21
// RELOC: 0x11 REL32 @cleanup_784ff0@4
void Cleanup_12c0::Run() {
    *(u32*)((u8*)this + 0x8c) = 0;
    cleanup_784ff0(*(void**)((u8*)this + 0x88));
}

struct Cleanup_12e0 { u8 m_pad[0x90]; u32 m_field; void Run(); };

// FUNCTION: SpinTires.exe 0x007512e0 ?Run@Cleanup_12e0@exe_aa@@QAEXXZ size=21
// RELOC: 0x11 REL32 @cleanup_784ff0@4
void Cleanup_12e0::Run() {
    *(u32*)((u8*)this + 0x90) = 0;
    cleanup_784ff0(*(void**)((u8*)this + 0x88));
}

} // namespace exe_aa

// ---------------------------------------------------------------------------
// Blocked functions in 0x00740000..0x0075ffff (documented evidence only; NOT
// annotated, so they are not claimed by this unit):
//
//   0x007416c0  23 B  float min(a,b)
//   0x00751070  23 B  float min(a,b)      (identical body to 0x007416c0)
//       51 d9442408 d944240c dbe9 dac1 d91c24 ddd8 d90424 59 c3
//       = push ecx; flds [esp+8]; flds [esp+0xc]; fucomi st,st(1);
//         fcmovb st,st(1); fstps [esp]; fstp st(0); flds [esp]; pop ecx; ret
//       `FUCOMI` + `FCMOV*` x87 selects are never emitted by MSVC 9.0 SP1 from
//       C++ (verified across flag/source permutations, PROJECT.md §5.8).
//
//   0x00745670  23 B  float max(a,b)
//       51 d9442408 d944240c dbe9 dbc1 d91c24 ddd8 d90424 59 c3
//       same shape with fcmovnb instead of fcmovb.
//
//   0x0075e640  25 B  void Get(bool* out) const
//       8b89c8000000 85c9 7503 8808 c3 8a5126 c0ea02 80e203 8810 c3
//       The `mov [eax],cl` store takes its destination in eax before any write
//       to eax: a /GL+/LTCG custom-register convention, not expressible with a
//       standard ABI in single-TU .obj mode.
// ---------------------------------------------------------------------------

// ===========================================================================
// Wave 31 exact-twin harvest (27 functions, 1284 B): residual byte-identical
// copies of already-matched templates from earlier exe units.  Every data
// reference is pinned with an explicit RELOC derived from the target bytes.
// ===========================================================================

// Externals for wave31 exact-twin families.  SpinTires.exe has no PE .reloc
// section, so every data reference is pinned with an explicit RELOC line.
extern "C" unsigned long g_exe_r_alloc;        // 0x00c9d034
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
extern "C" unsigned long g_AS_TlsIndex;        // 0x00CBA834
extern "C" unsigned long g_AH_Alloc;           // 0x00c9d034
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" void __cdecl FUN_00597460(void*, void*, int);
extern "C" int __cdecl FUN_005973d0(void*, void*, int, int);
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
// TLS dispatch layouts reused by several wrapper families.
struct ExeABAllocVtbl {
    u8 m_pad[4];
    void* (__stdcall* m_alloc)(u32);
    void (__stdcall* m_free)(void*, u32);
};
DECOMP_OFFSET_ASSERT(ExeABAllocVtbl, m_free, 0x08);
struct ExeABAllocCtx { ExeABAllocVtbl* m_vtbl; };
struct ExeABTls { u8 m_pad[0x2c]; ExeABAllocCtx* m_alloc; };
DECOMP_OFFSET_ASSERT(ExeABTls, m_alloc, 0x2c);
inline void tls_free_ab(void* p, u32 size) {
    ExeABTls* tls = (ExeABTls*)TlsGetValue(g_ExeAB_00CBA834);
    tls->m_alloc->m_vtbl->m_free(p, size);
}

struct DispatchVtbl2 {
    virtual void slot0(); virtual void* slot1(int); virtual void slot2(void*, int);
};
struct TlsDispatch2 { u8 m_pad[0x2c]; DispatchVtbl2* m_dispatch; };
DECOMP_OFFSET_ASSERT(TlsDispatch2, m_dispatch, 0x2c);

struct AsAllocVtbl {
    u8 m_pad00[0x08];
    void (__thiscall* m_release)(void*, void*, u32); // +0x08
};
DECOMP_OFFSET_ASSERT(AsAllocVtbl, m_release, 0x08);
struct AsAllocObj { AsAllocVtbl* m_vtable; };
struct AsHeapHeader { u8 m_pad00[0x2c]; AsAllocObj* m_alloc; };
DECOMP_OFFSET_ASSERT(AsHeapHeader, m_alloc, 0x2c);
inline void TlsReleaseAs(void* p, u32 size) {
    if (p) {
        AsHeapHeader* heap = (AsHeapHeader*)TlsGetValue(g_AS_TlsIndex);
        AsAllocObj* alloc = heap->m_alloc;
        alloc->m_vtable->m_release(alloc, p, size);
    }
}

struct TlsVtable;
struct TlsObj { TlsVtable* m_vt; };
struct TlsVtable {
    u8 m_pad00[4];
    void* (__thiscall TlsObj::*m_acquire)(u32 size);
    void (__thiscall TlsObj::*m_release)(void* p, u32 size);
};
DECOMP_OFFSET_ASSERT(TlsVtable, m_release, 0x08);
struct TlsContext { u8 m_pad00[0x2c]; TlsObj* m_obj; };
DECOMP_OFFSET_ASSERT(TlsContext, m_obj, 0x2c);
template <u32 SIZE> inline void TlsReleaseSized(void* p) {
    if (p) {
        TlsContext* ctx = (TlsContext*)TlsGetValue(g_ExeT_TlsIndex);
        TlsObj* obj = ctx->m_obj;
        (obj->*obj->m_vt->m_release)(p, SIZE);
    }
}

struct TlsVtblV {
    u8 m_pad0[4];
    void (__stdcall *slot4)(u32 p);
    void (__stdcall *slot8)(u32 p, u32 tag);
    u8 m_pad0c[0x24];
    void (__stdcall *slot30)(float* p);
    u8 m_pad34[0x0c];
    void (__stdcall *slot40)(float* p);
};
DECOMP_OFFSET_ASSERT(TlsVtblV, slot8, 0x08);
struct TlsHolderV { TlsVtblV* m_vt; };
struct TlsBlockV { u8 m_pad00[0x2c]; TlsHolderV* m_holder; };
DECOMP_OFFSET_ASSERT(TlsBlockV, m_holder, 0x2c);
inline void TlsDispatchV(u32 p, u32 tag) {
    TlsBlockV* b = (TlsBlockV*)TlsGetValue(g_Exe_V_CBA834);
    b->m_holder->m_vt->slot8(p, tag);
}

struct VtCall1 { virtual void v0(); virtual void v1(int v); };
struct TlsHolder1 { char m_pad[0x2c]; VtCall1* m_vt; };
DECOMP_OFFSET_ASSERT(TlsHolder1, m_vt, 0x2c);
inline void Scale16(int v) {
    TlsHolder1* h = (TlsHolder1*)TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v1(v * 16);
}

struct TlsSubAp {
    virtual void Slot0();
    virtual void* Acquire(void* p);
    virtual void Dispatch(void* p, int v);
};
struct TlsBlockAp { u8 m_pad00[0x2c]; TlsSubAp* m_sub; };
DECOMP_OFFSET_ASSERT(TlsBlockAp, m_sub, 0x2c);
inline void TlsFreeAp(void* p, u32 tag) {
    if (p) {
        TlsBlockAp* b = (TlsBlockAp*)TlsGetValue(::exe_aa::g_exe_00cba834);
        b->m_sub->Dispatch(p, tag);
    }
}

struct AfTlsArena {
    u8 m_pad00[8]; u32 m_limit; u32 m_cur; u32 m_end; u32 m_guard;
};
DECOMP_OFFSET_ASSERT(AfTlsArena, m_limit, 8);
DECOMP_OFFSET_ASSERT(AfTlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(AfTlsArena, m_end, 0x10);
DECOMP_OFFSET_ASSERT(AfTlsArena, m_guard, 0x14);
struct Arena105Method { void* Alloc(u32 sz); };
struct TlsAllocHelper { void Alloc(void* p, u32 n); };
struct TlsB2 { u32 m_pad[2]; u32 m_limit; u32 m_cur; u32 m_pad10; u32 m_guard; };
struct Shrink005a27d0 { void Alloc(void* p, u32 bytes); };
struct AcTlsRegion27 {
    u8 m_pad00[8]; s32 m_08; u32 m_0c; u8 m_pad10[4]; u32 m_14;
    void Grow2(u32 first, u32 aligned);
};
DECOMP_OFFSET_ASSERT(AcTlsRegion27, m_08, 0x08);
DECOMP_OFFSET_ASSERT(AcTlsRegion27, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(AcTlsRegion27, m_14, 0x14);
} // namespace w31

// Family: guarded call forwarder (1 site, 19 B).
// FUNCTION: SpinTires.exe 0x007507d0 ?guardCallA@w31@@YAXPAUW31_OpaqueCallA@1@H@Z size=19
// RELOC: 0xe REL32 ?invoke@W31_OpaqueCallA@w31@@QAEXH@Z
namespace w31 { struct W31_OpaqueCallA { void invoke(int arg); };
void __cdecl guardCallA(W31_OpaqueCallA* p, int arg) {
    if (p != 0) p->invoke(arg);
} }


// Family: reserve request through virtual slot +0x0c (1 site, 50 B).
// FUNCTION: SpinTires.exe 0x0075a190 ?F@S_Reserve@w31@@QAEIPAUS_ResReq@2@@Z size=50
namespace w31 {
struct S_ResAlloc {
    virtual void P0(); virtual void P1(); virtual void P2();
    virtual u32 Reserve(int* bytes);
};
struct S_ResReq { u32 m_count; };
struct S_Reserve : S_ResAlloc { u32 F(S_ResReq* req); };
u32 S_Reserve::F(S_ResReq* req) {
    int bytes = req->m_count * 4;
    u32 ret = Reserve(&bytes);
    req->m_count = bytes / 4;
    return ret;
}
}


// Family: vtable slot-4 deallocation forward (2 sites, 22/18 B).
// FUNCTION: SpinTires.exe 0x0075a490 ?Go@W31_TailSlot12@w31@@QAEXPAXI@Z size=22
namespace w31 { struct W31_TailSlot12 {
    void* m_vt;
    void Go(void* p, u32 count);
};
void W31_TailSlot12::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = *(void (__thiscall**)(void*, void*, u32))((char*)m_vt + 0x10);
    dealloc(this, p, count * 12);
} }


// FUNCTION: SpinTires.exe 0x0075a4c0 ?Go@W31_TailSlot16@w31@@QAEXPAXI@Z size=18
namespace w31 { struct W31_TailSlot16 {
    void* m_vt;
    void Go(void* p, u32 count);
};
void W31_TailSlot16::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = *(void (__thiscall**)(void*, void*, u32))((char*)m_vt + 0x10);
    dealloc(this, p, count * 16);
} }


// FUNCTION: SpinTires.exe 0x0075f980 ?Go@W31_TailSlot16b@w31@@QAEXPAXI@Z size=18
namespace w31 { struct W31_TailSlot16b {
    void* m_vt;
    void Go(void* p, u32 count);
};
void W31_TailSlot16b::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = *(void (__thiscall**)(void*, void*, u32))((char*)m_vt + 0x10);
    dealloc(this, p, count * 16);
} }


// Family: TLS size-tagged release wrappers (7 sites, 31-39 B).
// FUNCTION: SpinTires.exe 0x0075a9b0 ?TlsFree_75a9b0@w31@@YAXPAX@Z size=39
// RELOC: 0xa DIR32 _g_AS_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
namespace w31 { void TlsFree_75a9b0(void* p) { w31::TlsReleaseAs(p, 0x80); } }


// FUNCTION: SpinTires.exe 0x0075aa60 ?TlsCallK_75aa60@w31@@YAXPAUW31_SomeObj@1@@Z size=36
// RELOC: 0xa DIR32 _g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
namespace w31 {
void __cdecl TlsCallK_75aa60(W31_SomeObj* p) {
    if (p != 0) {
        TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2(p, 0x10);
    }
}}


// FUNCTION: SpinTires.exe 0x0075fde0 ?TlsCallK_75fde0@w31@@YAXPAUW31_SomeObj@1@@Z size=36
// RELOC: 0xa DIR32 _g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
namespace w31 {
void __cdecl TlsCallK_75fde0(W31_SomeObj* p) {
    if (p != 0) {
        TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2(p, 0x10);
    }
}}


// FUNCTION: SpinTires.exe 0x0075aab0 ?TlsRelease_75aab0@w31@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_ExeT_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
namespace w31 { void TlsRelease_75aab0(void* p) { w31::TlsReleaseSized<0x40>(p); } }


// FUNCTION: SpinTires.exe 0x0075ab10 ?TlsRelease_75ab10@w31@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_Exe_V_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
namespace w31 { void TlsRelease_75ab10(void* p) { if (p) w31::TlsDispatchV((u32)p, 0x50); } }


// FUNCTION: SpinTires.exe 0x0075ab90 ?free_75ab90@w31@@YAXPAX@Z size=39
// RELOC: 0xa DIR32 _g_ExeAB_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
namespace w31 { void free_75ab90(void* p) {
    if (p) w31::tls_free_ab(p, 0x90);
} }


// FUNCTION: SpinTires.exe 0x0075b3f0 ?TlsFree_75b3f0@w31@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_exe_00cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
namespace w31 { void TlsFree_75b3f0(void* p) { w31::TlsFreeAp(p, 40); } }


// FUNCTION: SpinTires.exe 0x0075c250 ?scale16_75c250@w31@@YAXH@Z size=31
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
namespace w31 { void scale16_75c250(int v) { w31::Scale16(v); } }


// Family: capacity doubling / resizing (5 sites, 42-53 B).
// FUNCTION: SpinTires.exe 0x0075bfa0 ?Grow@W31_GrowV_75bfa0@w31@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w31 { struct W31_GrowV_75bfa0 {
    void* m_pad; int m_size; u32 m_cap;
    int Grow(void* alloc, int desired);
};
DECOMP_OFFSET_ASSERT(W31_GrowV_75bfa0, m_cap, 0x08);
int W31_GrowV_75bfa0::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0(alloc, this, next, 4);
    }
    return 0;
} }


// FUNCTION: SpinTires.exe 0x0075f7b0 ?Grow@W31_GrowV_75f7b0@w31@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w31 { struct W31_GrowV_75f7b0 {
    void* m_pad; int m_size; u32 m_cap;
    int Grow(void* alloc, int desired);
};
DECOMP_OFFSET_ASSERT(W31_GrowV_75f7b0, m_cap, 0x08);
int W31_GrowV_75f7b0::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0(alloc, this, next, 4);
    }
    return 0;
} }


// FUNCTION: SpinTires.exe 0x0075fac0 ?ResizeWith@W31_ResizeV_75fac0@w31@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
namespace w31 { struct W31_ResizeV_75fac0 {
    void* m_pad; int m_size; u32 m_cap;
    void ResizeWith(void* alloc, int newSize);
};
DECOMP_OFFSET_ASSERT(W31_ResizeV_75fac0, m_cap, 0x08);
void W31_ResizeV_75fac0::ResizeWith(void* alloc, int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0(alloc, this, next, 4);
    }
    m_size = newSize;
} }


// FUNCTION: SpinTires.exe 0x0075c150 ?ReserveSimple@W31_AcGrowO_75c150@w31@@QAEHPAXH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
namespace w31 { struct W31_AcGrowO_75c150 {
    u8* m_first; int m_count; u32 m_cap;
    int ReserveSimple(void* alloc, int count);
};
DECOMP_OFFSET_ASSERT(W31_AcGrowO_75c150, m_cap, 0x08);
int W31_AcGrowO_75c150::ReserveSimple(void* alloc, int count) {
    int cap = m_cap & 0x3fffffff;
    if (cap < count) return FUN_005973d0(alloc, this, count, 4);
    return 0;
} }


// Family: remove-at-index with 2-word stride (1 site, 49 B).
// FUNCTION: SpinTires.exe 0x0075c040 ?RemoveAt@W31_RemoveAt2_75c040@w31@@QAEXH@Z size=49
namespace w31 { struct W31_RemoveAt2_75c040 {
    int* m_first; int m_count;
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(W31_RemoveAt2_75c040, m_count, 0x04);
void W31_RemoveAt2_75c040::RemoveAt(int index) {
    --m_count;
    if (m_count != index) {
        int* q = m_first + m_count * 2;
        int* p = m_first + index * 2;
        for (int i = 0; i != 2; ++i) p[i] = q[i];
    }
} }


// Family: capacity-mask vector release (1 site, 63 B).
// FUNCTION: SpinTires.exe 0x0075db80 ?Release@W31_RelVec8_75db80@w31@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
namespace w31 { struct W31_RelVec8_75db80 {
    u32* m_first; u32 m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W31_RelVec8_75db80, m_cap, 0x08);
void W31_RelVec8_75db80::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0)
        ((Alloc2*)&g_exe_r_alloc)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    m_first = 0; m_cap = 0x80000000u;
} }


// Family: grow-global / tagged-buffer release (2 sites, 49/57 B).
// FUNCTION: SpinTires.exe 0x0075cb80 ?GrowGlobal@W31_GrowG_75cb80@w31@@QAEHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w31 { struct W31_GrowG_75cb80 {
    void* m_data; u32 m_size; u32 m_cap;
    int GrowGlobal(int desired);
};
DECOMP_OFFSET_ASSERT(W31_GrowG_75cb80, m_cap, 0x08);
int W31_GrowG_75cb80::GrowGlobal(int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0((void*)0x00c9d034, this, next, 4);
    }
    return 0;
} }


// FUNCTION: SpinTires.exe 0x0075d280 ?ReleaseWithAlloc@W31_TaggedBuf16_75d280@w31@@QAEXPAX@Z size=57
namespace w31 { struct W31_TaggedBuf16_75d280 {
    u8* m_data; u32 m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W31_TaggedBuf16_75d280, m_cap, 0x08);
void W31_TaggedBuf16_75d280::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtblThis* vt = *(DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 16);
    }
    m_data = 0; m_cap = 0x80000000u;
} }


// FUNCTION: SpinTires.exe 0x0075d240 ?Release@W31_BufRelA_75d240@w31@@QAEXPAUW31_Alloc12@2@@Z size=61
namespace w31 { struct W31_BufRelA_75d240 {
    void* m_ptr; int m_count; u32 m_size;
    void Release(W31_Alloc12* a);
};
DECOMP_OFFSET_ASSERT(W31_BufRelA_75d240, m_size, 0x08);
void W31_BufRelA_75d240::Release(W31_Alloc12* a) {
    m_count = 0;
    if (!(m_size & 0x80000000u)) a->Free(m_ptr, (m_size & 0x3fffffffu) * 12);
    m_ptr = 0; m_size = 0x80000000u;
} }


// Family: TLS arena init/destroy (2 sites, 105/143 B).
// FUNCTION: SpinTires.exe 0x0075dc00 ?Init@W31_Reserve105_75dc00@w31@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@Arena105Method@w31@@QAEPAXI@Z
namespace w31 { struct W31_Reserve105_75dc00 {
    void* m_data; u32 m_count; u32 m_cap; void* m_tail; u32 m_n;
    void* Init(u32 n);
};
DECOMP_OFFSET_ASSERT(W31_Reserve105_75dc00, m_n, 0x10);
void* W31_Reserve105_75dc00::Init(u32 n) {
    m_data = 0; m_count = 0; m_cap = 0x80000000u; m_n = n;
    void* p = 0;
    if (n != 0) {
        AfTlsArena* a = (AfTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
        u32 sz = (n * 4 + 0x7f) & ~0x7fu;
        u32 cur = a->m_cur;
        u32 next = cur + sz;
        if ((s32)sz <= (s32)a->m_limit && next <= a->m_end) {
            a->m_cur = next; p = (void*)cur;
        } else {
            p = ((Arena105Method*)a)->Alloc(sz);
        }
    }
    m_cap = n | 0x80000000u;
    m_data = p; m_tail = p;
    return this;
} }


// FUNCTION: SpinTires.exe 0x0075dc70 ?Destroy@W31_AfDestruct143_75dc70@w31@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@TlsAllocHelper@w31@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_exe_00c9d034
// RELOC: 0x7d DIR32 _g_exe_00c9d034
namespace w31 { struct W31_AfDestruct143_75dc70 {
    void* m_data; u32 m_count; u32 m_capacity; void* m_tail; u32 m_n;
    void Destroy();
};
DECOMP_OFFSET_ASSERT(W31_AfDestruct143_75dc70, m_n, 0x10);
void W31_AfDestruct143_75dc70::Destroy() {
    void* p = m_tail;
    if (p == m_data) { m_count = 0; }
    u32 n = m_n;
    AfTlsArena* a = (AfTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 bytes = (n * 4 + 0x7f) & ~0x7fu;
    u32 aligned = (bytes + 0xf) & ~0xfu;
    if ((s32)bytes <= (s32)a->m_limit && (u32)p + aligned == a->m_cur && a->m_guard != (u32)p) {
        a->m_cur = (u32)p;
    } else {
        ((TlsAllocHelper*)a)->Alloc(p, aligned);
    }
    m_count = 0;
    u32 cap = m_capacity;
    u32 own = 0x80000000u;
    if (!(cap & own)) {
        ((Alloc2*)&g_exe_00c9d034)->Deallocate(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_capacity = own;
    m_data = 0;
} }


// Family: TLS arena grow checks (2 sites, 70 B).
// FUNCTION: SpinTires.exe 0x0075c320 _FUN_0075c320 size=70
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x41 REL32 ?Grow2@AcTlsRegion27@w31@@QAEXII@Z
extern "C" void __cdecl FUN_0075c320(u32 a, u32 b) {
    w31::AcTlsRegion27* t = (w31::AcTlsRegion27*)TlsGetValue(g_AcTlsIndex);
    u32 delta = (b * 8 + 0x7f) & ~0x7fu;
    u32 aligned = (delta + 0xf) & ~0xfu;
    if ((s32)delta > t->m_08 || aligned + a != t->m_0c || t->m_14 == a) {
        t->Grow2(a, aligned);
    } else {
        t->m_0c = a;
    }
}


// FUNCTION: SpinTires.exe 0x0075c3b0 ?W31_TlsB2Grow@w31@@YAXPAXH@Z size=70
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x41 REL32 ?Alloc@Shrink005a27d0@w31@@QAEXPAXI@Z
namespace w31 { void W31_TlsB2Grow(void* p, int count) {
    TlsB2* b = (TlsB2*)TlsGetValue(g_ExeQ_CBA834);
    u32 n = (count * 4 + 0x7f) & ~0x7fu;
    u32 a = (n + 0xf) & ~0xfu;
    if ((int)n > (int)b->m_limit || (u32)((char*)p + a) != b->m_cur || b->m_guard == (u32)p) {
        ((Shrink005a27d0*)b)->Alloc(p, a);
        return;
    }
    b->m_cur = (u32)p;
} }


// Family: 16-byte this-adjustor thunk (1 site, 8 B).
template<u32 Off> struct W31_AdjBaseA { char m_pad[Off - 4]; virtual void Method(); };
template<u32 Off> struct W31_AdjBaseB { virtual void Method(); };
// FUNCTION: SpinTires.exe 0x0075e320 ?Method@W31_Adj_75e320@@WBE@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@W31_Adj_75e320@@UAEXXZ
struct W31_Adj_75e320 : W31_AdjBaseA<20>, W31_AdjBaseB<20> {
    void Method();
};
extern "C" void __fastcall FUN_0075e380(void* self);
void W31_Adj_75e320::Method() { FUN_0075e380(this); }
W31_Adj_75e320 g_W31_Adj_75e320;


// ---------------------------------------------------------------------------
// Wave 31 harvest notes: claimed 27/27 candidates at 100.0% MATCH (1284 B
// exact); 0 skips.  Every DIR32/REL32 is pinned from the target byte stream.
// ---------------------------------------------------------------------------

// TLS holder vtable dispatch through the +0x2C block (31 B).
extern "C" unsigned long g_Exe_V_CBA834;
struct TlsDispatchVtblAA {
    u8 m_pad0[4];  // +0x00..+0x03
    void (__thiscall* m_slot4)(void*, u32);  // +0x04
};
DECOMP_OFFSET_ASSERT(TlsDispatchVtblAA, m_slot4, 0x04);
struct TlsDispatchHolderAA { TlsDispatchVtblAA* m_vt; };
DECOMP_OFFSET_ASSERT(TlsDispatchHolderAA, m_vt, 0x00);
struct TlsDispatchBlockAA {
    u8 m_pad0[0x2c];  // +0x00..+0x2B
    TlsDispatchHolderAA* m_holder;  // +0x2C
};
DECOMP_OFFSET_ASSERT(TlsDispatchBlockAA, m_holder, 0x2c);

// FUNCTION: SpinTires.exe 0x0075c1b0 _FUN_0075c1b0 size=31
// RELOC: 0x01 DIR32 _g_Exe_V_CBA834
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
extern "C" void FUN_0075c1b0(u32 p) {
    TlsDispatchBlockAA* b = (TlsDispatchBlockAA*)TlsGetValue(g_Exe_V_CBA834);
    b->m_holder->m_vt->m_slot4(b->m_holder, p << 5);
}

// TLS dispatch with constant tag (39 B).
// FUNCTION: SpinTires.exe 0x0075b0a0 _FUN_0075b0a0 size=39
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0075b0a0(exe_m::SomeObj* p) { w38::tlsCallQ<0x204, 0x2c>(p); }

// FUNCTION: SpinTires.exe 0x0075a900 _FUN_0075a900 size=39
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0075a900(exe_m::SomeObj* p) { w38::tlsCallQ<0x10c, 0x2c>(p); }

// FUNCTION: SpinTires.exe 0x0075b220 _FUN_0075b220 size=39
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0075b220(exe_m::SomeObj* p) { w38::tlsCallQ<0x110, 0x2c>(p); }

// TLS dispatch with shifted flags (36 B).
// FUNCTION: SpinTires.exe 0x0075c270 _FUN_0075c270 size=36
// RELOC: 0x01 DIR32 g_EM_TlsIndex
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0075c270(exe_m::SomeObj* p, int flags) { w38::tlsShiftA<4>(p, flags); }

// Wave 39: TLS shifted-flags twin of 0x00785ed0 (36 B).
// FUNCTION: SpinTires.exe 0x006b3100 _FUN_006b3100 size=36
// RELOC: 0x01 DIR32 g_EM_TlsIndex
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_006b3100(exe_m::SomeObj* p, int flags) { w38::tlsShiftA<5>(p, flags); }
