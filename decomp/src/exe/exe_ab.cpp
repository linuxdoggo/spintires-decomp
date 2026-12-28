#include "exe/exe_ab.h"
#include "exe/exe_y.h"
#include "exe/exe_m.h"
#include "exe/wave38_shrink.h"
#include "exe/wave38_obj8.h"

#include <math.h>
#include <string.h>

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00760000..0x0077ffff leaf helpers (unit exe/exe_ab).
//
// Every annotation names the retail VA, the exact mangled symbol MSVC emits
// for the modelled source and (where the COFF section is larger than the code)
// an explicit size.  The method name of each modelled function embeds the VA.
//
// Wall ledger (first differing instruction vs retail):
// - Resolved (Wave 35): VecU32::push_* (55B, 86.4% x3, 85.5% x3) and
//   copy8_guarded_779ea0 (41B, 99.3%) now MATCH. The non-CSE pointer-to-pointer
//   slot view (`u32* slot = ...; u32* const* slotView = &slot; **slotView = *p;`)
//   emits the target's `lea eax,[edx+ecx*4]; mov ...; mov [eax],edx` without
//   placement-new's `test eax,eax; je`. The guarded copy needed `d`/`s` locals
//   declared inside `if (n > 0)` so dst loads into EAX after the `jle` and src
//   into EDX.
// - push3_774680/7751d0/775ef0 (23B, 98.6% x3): target `mov edx,[esp+4]` vs
//   base `mov ecx,[esp+4]`, register/schedule only (same as exe_aa _cb_cbc0@8;
//   tried named temporaries for both args and a const pool pointer, invariant).
// - VtHalf_760010/7600b0/760160 (44B, 81.8% x3): target keeps the second vtable
//   store at the branch merge point after `je`, base hoists it above `je`
//   (DSE/code motion; same wall as exe_aa VtPtr11eB..E::Init_*).
// - VtFlag_77f380::reset_77f380 (85B, 90.2%): target duplicates `mov eax,ecx;
//   ret 4` on the `jne` branch instead of tail-merging (tail-merge wall; an
//   explicit `return this;` in the branch did not stop tail merging).
// - VtQuad_7659d0/765ae0 (82B/96B, 0.0%/54.6%): dead temporary vtable stores
//   survive retail (LTCG inlining after DSE) but are eliminated in single-TU.
// ---------------------------------------------------------------------------

namespace exe_ab {

// ---------------------------------------------------------------------------
// Referenced globals (SpinTires.exe base 0x00400000; addresses pinned by the
// // RELOC: annotations). SpinTires.exe has no PE .reloc section, so a data
// reference is a raw immediate and must be named explicitly.
// ---------------------------------------------------------------------------
extern "C" float g_ExeAB_C152A0[];  // SpinTires.exe 0x00C152A0 float table

// ---------------------------------------------------------------------------
// Three-word container headers: { first, second, flag/capacity }.
// The 23-byte initialisers zero the first two words and store a sentinel in
// the flag word (0x80000000 = empty, 0xFFFFFFFF = npos-like).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00767bb0 ?init_767bb0@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_767bb0() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00767c00 ?init_767c00@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_767c00() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00774710 ?init_774710@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_774710() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x007747b0 ?init_7747b0@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_7747b0() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x007747e0 ?init_7747e0@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_7747e0() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00774860 ?init_774860@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_774860() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00775170 ?init_775170@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_775170() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00775250 ?init_775250@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_775250() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00775270 ?init_775270@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_775270() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00775290 ?init_775290@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_775290() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00779190 ?init_779190@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_779190() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00779220 ?init_779220@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_779220() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x007792b0 ?init_7792b0@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_7792b0() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00779c70 ?init_779c70@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_779c70() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00779c90 ?init_779c90@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_779c90() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00779cb0 ?init_779cb0@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_779cb0() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x0077b450 ?init_77b450@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_77b450() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x0077b850 ?init_77b850@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_77b850() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x0077c8f0 ?init_77c8f0@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_77c8f0() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x0077c920 ?init_77c920@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_77c920() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x0077ccd0 ?init_77ccd0@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_77ccd0() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x0077ccf0 ?init_77ccf0@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_77ccf0() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00764de0 ?init_764de0@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_764de0() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0xFFFFFFFFu;
    return this;
}

// FUNCTION: SpinTires.exe 0x00775230 ?init_775230@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_775230() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0xFFFFFFFFu;
    return this;
}

// FUNCTION: SpinTires.exe 0x00775a70 ?init_775a70@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_775a70() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0xFFFFFFFFu;
    return this;
}

// FUNCTION: SpinTires.exe 0x00775da0 ?init_775da0@Tagged3@exe_ab@@QAEPAU12@H@Z
Tagged3* Tagged3::init_775da0(int size) {
    m_0 = (u32)(this + 1);
    m_4 = (u32) size;
    m_flags = 0x80000002u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00775dc0 ?init_775dc0@Tagged3@exe_ab@@QAEPAU12@H@Z
Tagged3* Tagged3::init_775dc0(int size) {
    m_0 = (u32)(this + 1);
    m_4 = (u32) size;
    m_flags = 0x80000040u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00775de0 ?init_775de0@Tagged3@exe_ab@@QAEPAU12@H@Z
Tagged3* Tagged3::init_775de0(int size) {
    m_0 = (u32)(this + 1);
    m_4 = (u32) size;
    m_flags = 0x80000040u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00776390 ?init_776390@Tagged3@exe_ab@@QAEPAU12@H@Z
Tagged3* Tagged3::init_776390(int size) {
    m_0 = (u32)(this + 1);
    m_4 = (u32) size;
    m_flags = 0x80000040u;
    return this;
}

// FUNCTION: SpinTires.exe 0x007763b0 ?init_7763b0@Tagged3@exe_ab@@QAEPAU12@H@Z
Tagged3* Tagged3::init_7763b0(int size) {
    m_0 = (u32)(this + 1);
    m_4 = (u32) size;
    m_flags = 0x80000020u;
    return this;
}

// ---------------------------------------------------------------------------
// Capacity getters: the flag word with the high bits masked off.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00764f10 ?capacity_764f10@Tagged3@exe_ab@@QBEHXZ
int Tagged3::capacity_764f10() const {
    return (int)(m_flags & 0x3FFFFFFF);
}

// FUNCTION: SpinTires.exe 0x00764f40 ?capacity_764f40@Tagged3@exe_ab@@QBEHXZ
int Tagged3::capacity_764f40() const {
    return (int)(m_flags & 0x3FFFFFFF);
}

// FUNCTION: SpinTires.exe 0x00764f70 ?capacity_764f70@Tagged3@exe_ab@@QBEHXZ
int Tagged3::capacity_764f70() const {
    return (int)(m_flags & 0x3FFFFFFF);
}

// FUNCTION: SpinTires.exe 0x00764fa0 ?capacity_764fa0@Tagged3@exe_ab@@QBEHXZ
int Tagged3::capacity_764fa0() const {
    return (int)(m_flags & 0x3FFFFFFF);
}

// FUNCTION: SpinTires.exe 0x00764fd0 ?capacity_764fd0@Tagged3@exe_ab@@QBEHXZ
int Tagged3::capacity_764fd0() const {
    return (int)(m_flags & 0x3FFFFFFF);
}

// FUNCTION: SpinTires.exe 0x00765000 ?capacity_765000@Tagged3@exe_ab@@QBEHXZ
int Tagged3::capacity_765000() const {
    return (int)(m_flags & 0x3FFFFFFF);
}

// FUNCTION: SpinTires.exe 0x00765030 ?capacity_765030@Tagged3@exe_ab@@QBEHXZ
int Tagged3::capacity_765030() const {
    return (int)(m_flags & 0x3FFFFFFF);
}

// FUNCTION: SpinTires.exe 0x00774760 ?capacity_774760@Tagged3@exe_ab@@QBEHXZ
int Tagged3::capacity_774760() const {
    return (int)(m_flags & 0x3FFFFFFF);
}

// FUNCTION: SpinTires.exe 0x007749b0 ?capacity_7749b0@Tagged3@exe_ab@@QBEHXZ
int Tagged3::capacity_7749b0() const {
    return (int)(m_flags & 0x3FFFFFFF);
}

// FUNCTION: SpinTires.exe 0x00774c10 ?capacity_774c10@Tagged3@exe_ab@@QBEHXZ
int Tagged3::capacity_774c10() const {
    return (int)(m_flags & 0x3FFFFFFF);
}

// FUNCTION: SpinTires.exe 0x00774c70 ?capacity_774c70@Tagged3@exe_ab@@QBEHXZ
int Tagged3::capacity_774c70() const {
    return (int)(m_flags & 0x3FFFFFFF);
}

// FUNCTION: SpinTires.exe 0x007793c0 ?capacity_7793c0@Tagged3@exe_ab@@QBEHXZ
int Tagged3::capacity_7793c0() const {
    return (int)(m_flags & 0x3FFFFFFF);
}

// FUNCTION: SpinTires.exe 0x007795c0 ?capacity_7795c0@Tagged3@exe_ab@@QBEHXZ
int Tagged3::capacity_7795c0() const {
    return (int)(m_flags & 0x3FFFFFFF);
}

// FUNCTION: SpinTires.exe 0x00779610 ?capacity_779610@Tagged3@exe_ab@@QBEHXZ
int Tagged3::capacity_779610() const {
    return (int)(m_flags & 0x3FFFFFFF);
}

// FUNCTION: SpinTires.exe 0x0077b4a0 ?capacity_77b4a0@Tagged3@exe_ab@@QBEHXZ
int Tagged3::capacity_77b4a0() const {
    return (int)(m_flags & 0x3FFFFFFF);
}

// ---------------------------------------------------------------------------
// Two-word headers: reset of the second word.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007658c0 ?reset_7658c0@Pair2@exe_ab@@QAEXXZ
void Pair2::reset_7658c0() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x007658d0 ?reset_7658d0@Pair2@exe_ab@@QAEXXZ
void Pair2::reset_7658d0() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x007658e0 ?reset_7658e0@Pair2@exe_ab@@QAEXXZ
void Pair2::reset_7658e0() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x007658f0 ?reset_7658f0@Pair2@exe_ab@@QAEXXZ
void Pair2::reset_7658f0() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x00765900 ?reset_765900@Pair2@exe_ab@@QAEXXZ
void Pair2::reset_765900() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x00765910 ?reset_765910@Pair2@exe_ab@@QAEXXZ
void Pair2::reset_765910() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x00765920 ?reset_765920@Pair2@exe_ab@@QAEXXZ
void Pair2::reset_765920() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x007752b0 ?reset_7752b0@Pair2@exe_ab@@QAEXXZ
void Pair2::reset_7752b0() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x00775840 ?reset_775840@Pair2@exe_ab@@QAEXXZ
void Pair2::reset_775840() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x00775850 ?reset_775850@Pair2@exe_ab@@QAEXXZ
void Pair2::reset_775850() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x00775860 ?reset_775860@Pair2@exe_ab@@QAEXXZ
void Pair2::reset_775860() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x00779cd0 ?reset_779cd0@Pair2@exe_ab@@QAEXXZ
void Pair2::reset_779cd0() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x00779ff0 ?reset_779ff0@Pair2@exe_ab@@QAEXXZ
void Pair2::reset_779ff0() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x0077a000 ?reset_77a000@Pair2@exe_ab@@QAEXXZ
void Pair2::reset_77a000() {
    m_4 = 0;
}

// FUNCTION: SpinTires.exe 0x0077b870 ?reset_77b870@Pair2@exe_ab@@QAEXXZ
void Pair2::reset_77b870() {
    m_4 = 0;
}

// ---------------------------------------------------------------------------
// Vtable installers.  Each 11-byte constructor stores one vtable pointer and
// returns `this`; the 15-byte __cdecl helpers reset the vtable of an optional
// object (the `if (p)` guard is the null check in the target).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00763350 ?init_763350@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_763350(int) {
    m_vfptr = (void*) 0x00c02bbc;
    return this;
}

// FUNCTION: SpinTires.exe 0x00763430 ?init_763430@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_763430(int) {
    m_vfptr = (void*) 0x00c02bd4;
    return this;
}

// FUNCTION: SpinTires.exe 0x00763720 ?init_763720@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_763720(int) {
    m_vfptr = (void*) 0x00c02c0c;
    return this;
}

// FUNCTION: SpinTires.exe 0x007650d0 ?init_7650d0@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_7650d0(int) {
    m_vfptr = (void*) 0x00c02c24;
    return this;
}

// FUNCTION: SpinTires.exe 0x00765380 ?init_765380@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_765380(int) {
    m_vfptr = (void*) 0x00c02cb0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00765400 ?init_765400@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_765400(int) {
    m_vfptr = (void*) 0x00c02cc0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00765480 ?init_765480@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_765480(int) {
    m_vfptr = (void*) 0x00c02cd0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00765510 ?init_765510@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_765510(int) {
    m_vfptr = (void*) 0x00c02ce0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00765570 ?init_765570@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_765570(int) {
    m_vfptr = (void*) 0x00c02cf0;
    return this;
}

// FUNCTION: SpinTires.exe 0x007655d0 ?init_7655d0@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_7655d0(int) {
    m_vfptr = (void*) 0x00c02d00;
    return this;
}

// FUNCTION: SpinTires.exe 0x007656d0 ?init_7656d0@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_7656d0(int) {
    m_vfptr = (void*) 0x00c02d14;
    return this;
}

// FUNCTION: SpinTires.exe 0x00765c10 ?init_765c10@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_765c10(int) {
    m_vfptr = (void*) 0x00c02e14;
    return this;
}

// FUNCTION: SpinTires.exe 0x00765c80 ?init_765c80@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_765c80(int) {
    m_vfptr = (void*) 0x00c02e64;
    return this;
}

// FUNCTION: SpinTires.exe 0x00765d20 ?init_765d20@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_765d20(int) {
    m_vfptr = (void*) 0x00c02eb4;
    return this;
}

// FUNCTION: SpinTires.exe 0x00765d90 ?init_765d90@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_765d90(int) {
    m_vfptr = (void*) 0x00c02f04;
    return this;
}

// FUNCTION: SpinTires.exe 0x00765e90 ?init_765e90@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_765e90(int) {
    m_vfptr = (void*) 0x00c02fa4;
    return this;
}

// FUNCTION: SpinTires.exe 0x00765f30 ?init_765f30@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_765f30(int) {
    m_vfptr = (void*) 0x00c02ff4;
    return this;
}

// FUNCTION: SpinTires.exe 0x00765f90 ?init_765f90@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_765f90(int) {
    m_vfptr = (void*) 0x00c03044;
    return this;
}

// FUNCTION: SpinTires.exe 0x007660b0 ?init_7660b0@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_7660b0(int) {
    m_vfptr = (void*) 0x00c030e4;
    return this;
}

// FUNCTION: SpinTires.exe 0x00766150 ?init_766150@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_766150(int) {
    m_vfptr = (void*) 0x00c03134;
    return this;
}

// FUNCTION: SpinTires.exe 0x007661c0 ?init_7661c0@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_7661c0(int) {
    m_vfptr = (void*) 0x00c03184;
    return this;
}

// FUNCTION: SpinTires.exe 0x00766260 ?init_766260@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_766260(int) {
    m_vfptr = (void*) 0x00c031d4;
    return this;
}

// FUNCTION: SpinTires.exe 0x007663c0 ?init_7663c0@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_7663c0(int) {
    m_vfptr = (void*) 0x00c03274;
    return this;
}

// FUNCTION: SpinTires.exe 0x00766aa0 ?init_766aa0@VtObj@exe_ab@@QAEPAU12@H@Z
VtObj* VtObj::init_766aa0(int) {
    m_vfptr = (void*) 0x00c032dc;
    return this;
}

// FUNCTION: SpinTires.exe 0x0077a7e0 ?init_77a7e0@VtObj@exe_ab@@QAEPAU12@XZ
VtObj* VtObj::init_77a7e0() {
    m_vfptr = (void*) 0x00c04fa4;
    return this;
}

// FUNCTION: SpinTires.exe 0x0077a810 ?init_77a810@VtObj@exe_ab@@QAEPAU12@XZ
VtObj* VtObj::init_77a810() {
    m_vfptr = (void*) 0x00c04f8c;
    return this;
}

// FUNCTION: SpinTires.exe 0x00779180 ?clear_779180@VtObj@exe_ab@@QAEPAU12@XZ
VtObj* VtObj::clear_779180() {
    m_vfptr = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0077f420 ?clear_77f420@VtObj@exe_ab@@QAEPAU12@XZ
VtObj* VtObj::clear_77f420() {
    m_vfptr = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0077f440 ?clear_77f440@VtObj@exe_ab@@QAEPAU12@XZ
VtObj* VtObj::clear_77f440() {
    m_vfptr = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00764250 ?reset_vt_764250@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_764250(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c02c0c;
    }
}

// FUNCTION: SpinTires.exe 0x00764420 ?reset_vt_764420@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_764420(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c02cd0;
    }
}

// FUNCTION: SpinTires.exe 0x00764440 ?reset_vt_764440@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_764440(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c02ce0;
    }
}

// FUNCTION: SpinTires.exe 0x00764460 ?reset_vt_764460@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_764460(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c02cf0;
    }
}

// FUNCTION: SpinTires.exe 0x00764480 ?reset_vt_764480@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_764480(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c02d00;
    }
}

// FUNCTION: SpinTires.exe 0x007644f0 ?reset_vt_7644f0@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_7644f0(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c02d14;
    }
}

// FUNCTION: SpinTires.exe 0x007645b0 ?reset_vt_7645b0@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_7645b0(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c02e14;
    }
}

// FUNCTION: SpinTires.exe 0x007645e0 ?reset_vt_7645e0@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_7645e0(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c02e64;
    }
}

// FUNCTION: SpinTires.exe 0x00764610 ?reset_vt_764610@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_764610(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c02eb4;
    }
}

// FUNCTION: SpinTires.exe 0x00764640 ?reset_vt_764640@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_764640(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c02f04;
    }
}

// FUNCTION: SpinTires.exe 0x007646b0 ?reset_vt_7646b0@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_7646b0(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c02fa4;
    }
}

// FUNCTION: SpinTires.exe 0x007646e0 ?reset_vt_7646e0@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_7646e0(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c02ff4;
    }
}

// FUNCTION: SpinTires.exe 0x00764710 ?reset_vt_764710@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_764710(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c03044;
    }
}

// FUNCTION: SpinTires.exe 0x00764790 ?reset_vt_764790@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_764790(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c030e4;
    }
}

// FUNCTION: SpinTires.exe 0x007647c0 ?reset_vt_7647c0@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_7647c0(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c03134;
    }
}

// FUNCTION: SpinTires.exe 0x007647f0 ?reset_vt_7647f0@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_7647f0(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c03184;
    }
}

// FUNCTION: SpinTires.exe 0x00764820 ?reset_vt_764820@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_764820(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c031d4;
    }
}

// FUNCTION: SpinTires.exe 0x007648a0 ?reset_vt_7648a0@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_7648a0(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c03274;
    }
}

// FUNCTION: SpinTires.exe 0x00764a80 ?reset_vt_764a80@exe_ab@@YAXPAUVtObj@1@@Z
void reset_vt_764a80(VtObj* p) {
    if (p) {
        p->m_vfptr = (void*) 0x00c032dc;
    }
}

// ---------------------------------------------------------------------------
// Scalar fields: one-word and one-byte stores.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00762370 ?set_762370@DwordField@exe_ab@@QAEXI@Z
void DwordField::set_762370(u32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x0076ef20 ?set_76ef20@DwordField@exe_ab@@QAEXI@Z
void DwordField::set_76ef20(u32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00774940 ?set_774940@DwordField@exe_ab@@QAEXI@Z
void DwordField::set_774940(u32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00779100 ?set_779100@DwordField@exe_ab@@QAEXI@Z
void DwordField::set_779100(u32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00779140 ?set_779140@DwordField@exe_ab@@QAEXI@Z
void DwordField::set_779140(u32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00779150 ?set_779150@DwordField@exe_ab@@QAEXI@Z
void DwordField::set_779150(u32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00779300 ?set_779300@DwordField@exe_ab@@QAEXI@Z
void DwordField::set_779300(u32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00779330 ?set_779330@DwordField@exe_ab@@QAEXI@Z
void DwordField::set_779330(u32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00779360 ?set_779360@DwordField@exe_ab@@QAEXI@Z
void DwordField::set_779360(u32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x0077c870 ?set_77c870@DwordField@exe_ab@@QAEXI@Z
void DwordField::set_77c870(u32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x0077c890 ?set_77c890@DwordField@exe_ab@@QAEXI@Z
void DwordField::set_77c890(u32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x0077c8e0 ?set_77c8e0@DwordField@exe_ab@@QAEXI@Z
void DwordField::set_77c8e0(u32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00760bb0 ?set_760bb0@ByteField@exe_ab@@QAEXE@Z
void ByteField::set_760bb0(u8 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x007623e0 ?set_7623e0@ByteField@exe_ab@@QAEXE@Z
void ByteField::set_7623e0(u8 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00762910 ?set_762910@ByteField@exe_ab@@QAEXE@Z
void ByteField::set_762910(u8 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x007698b0 ?set_7698b0@ByteField@exe_ab@@QAEXE@Z
void ByteField::set_7698b0(u8 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x0076ef30 ?set_76ef30@ByteField@exe_ab@@QAEXE@Z
void ByteField::set_76ef30(u8 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x007790d0 ?set_7790d0@ByteField@exe_ab@@QAEXE@Z
void ByteField::set_7790d0(u8 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x007790f0 ?set_7790f0@ByteField@exe_ab@@QAEXE@Z
void ByteField::set_7790f0(u8 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00779130 ?set_779130@ByteField@exe_ab@@QAEXE@Z
void ByteField::set_779130(u8 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x0077f3f0 ?set_77f3f0@ByteField@exe_ab@@QAEXE@Z
void ByteField::set_77f3f0(u8 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00764d10 ?set_764d10@ByteRet@exe_ab@@QAEPAU12@E@Z
ByteRet* ByteRet::set_764d10(u8 v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00764d20 ?set_764d20@ByteRet@exe_ab@@QAEPAU12@E@Z
ByteRet* ByteRet::set_764d20(u8 v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00764d30 ?set_764d30@ByteRet@exe_ab@@QAEPAU12@E@Z
ByteRet* ByteRet::set_764d30(u8 v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00768e00 ?set_768e00@ByteRet@exe_ab@@QAEPAU12@E@Z
ByteRet* ByteRet::set_768e00(u8 v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00768e20 ?set_768e20@ByteRet@exe_ab@@QAEPAU12@E@Z
ByteRet* ByteRet::set_768e20(u8 v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00769930 ?set_769930@ByteRet@exe_ab@@QAEPAU12@E@Z
ByteRet* ByteRet::set_769930(u8 v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x0077b3f0 ?set_77b3f0@ByteRet@exe_ab@@QAEPAU12@E@Z
ByteRet* ByteRet::set_77b3f0(u8 v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00768e70 ?set_768e70@WordRet@exe_ab@@QAEPAU12@G@Z
WordRet* WordRet::set_768e70(u16 v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00768ed0 ?set_768ed0@WordRet@exe_ab@@QAEPAU12@G@Z
WordRet* WordRet::set_768ed0(u16 v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00768ee0 ?set_768ee0@WordPair@exe_ab@@QAEPAU12@GG@Z
WordPair* WordPair::set_768ee0(u16 type, u16 count) {
    m_type = type;
    m_count = count;
    return this;
}

// FUNCTION: SpinTires.exe 0x00768f20 ?init_768f20@WordPair@exe_ab@@QAEPAU12@XZ
WordPair* WordPair::init_768f20() {
    m_type = 0x1B;
    m_count = 0x40;
    return this;
}

// ---------------------------------------------------------------------------
// Half-float packing shared by the 16-bit float accessors below: the target
// keeps only the high half of the float bit pattern.
// ---------------------------------------------------------------------------
static __forceinline s16 pack_half(float f) {
    union {
        float f;
        int i;
    } u;
    u.f = f;
    return (s16)(u.i >> 16);
}

static __forceinline float unpack_half(s16 v) {
    int i = v;
    i <<= 16;
    return *(float*) &i;
}

// FUNCTION: SpinTires.exe 0x007623a0 ?get_7623a0@HalfFloat3@exe_ab@@QBEMXZ
float HalfFloat3::get_7623a0() const {
    return unpack_half(m_half02);
}

// FUNCTION: SpinTires.exe 0x007623b0 ?set_7623b0@HalfFloat3@exe_ab@@QAEXM@Z
void HalfFloat3::set_7623b0(float f) {
    m_f04 = f;
}

// FUNCTION: SpinTires.exe 0x007623c0 ?set_7623c0@HalfFloat3@exe_ab@@QAEXM@Z
void HalfFloat3::set_7623c0(float f) {
    m_f08 = f;
}

// FUNCTION: SpinTires.exe 0x007614f0 ?set_7614f0@PackedHalf8A@exe_ab@@QAEXM@Z
void PackedHalf8A::set_7614f0(float f) {
    m_half8a = pack_half(f);
}

// FUNCTION: SpinTires.exe 0x007614e0 ?set_7614e0@PackedHalf8A@exe_ab@@QAEXM@Z
void PackedHalf8A::set_7614e0(float f) {
    m_f8c = f;
}

// FUNCTION: SpinTires.exe 0x00761510 ?set_761510@PackedHalf8A@exe_ab@@QAEXM@Z
void PackedHalf8A::set_761510(float f) {
    m_f90 = f;
}

// FUNCTION: SpinTires.exe 0x00762510 ?get_762510@PackedWords@exe_ab@@QBEMXZ
float PackedWords::get_762510() const {
    return unpack_half(m_halfb4);
}

// FUNCTION: SpinTires.exe 0x00762530 ?get_762530@PackedWords@exe_ab@@QBEMXZ
float PackedWords::get_762530() const {
    return unpack_half(m_halfb6);
}

// FUNCTION: SpinTires.exe 0x00762550 ?set_762550@PackedWords@exe_ab@@QAEXM@Z
void PackedWords::set_762550(float f) {
    int bits = *(int*) &f;
    m_halfb4 = (s16)(bits >> 16);
}

// FUNCTION: SpinTires.exe 0x00762570 ?set_762570@PackedWords@exe_ab@@QAEXM@Z
void PackedWords::set_762570(float f) {
    int bits = *(int*) &f;
    m_halfb6 = (s16)(bits >> 16);
}

// FUNCTION: SpinTires.exe 0x00762590 ?set_762590@PackedWords@exe_ab@@QAEXM@Z
void PackedWords::set_762590(float f) {
    int bits = *(int*) &f;
    m_halfb8 = (s16)(bits >> 16);
}

// FUNCTION: SpinTires.exe 0x007625b0 ?get_7625b0@PackedWords@exe_ab@@QBEHXZ
int PackedWords::get_7625b0() const {
    return m_flagbc;
}

// FUNCTION: SpinTires.exe 0x00762700 ?get_762700@PackedHalf194@exe_ab@@QBEMXZ
float PackedHalf194::get_762700() const {
    return unpack_half(m_half194);
}

// FUNCTION: SpinTires.exe 0x00762720 ?get_762720@PackedHalf194@exe_ab@@QBEMXZ
float PackedHalf194::get_762720() const {
    return unpack_half(m_half196);
}

// FUNCTION: SpinTires.exe 0x00762740 ?set_762740@PackedHalf194@exe_ab@@QAEXM@Z
void PackedHalf194::set_762740(float f) {
    m_half194 = pack_half(f);
}

// FUNCTION: SpinTires.exe 0x00762760 ?set_762760@PackedHalf194@exe_ab@@QAEXM@Z
void PackedHalf194::set_762760(float f) {
    m_half196 = pack_half(f);
}

// FUNCTION: SpinTires.exe 0x00762780 ?set_762780@PackedHalf194@exe_ab@@QAEXM@Z
void PackedHalf194::set_762780(float f) {
    m_half198 = pack_half(f);
}

// FUNCTION: SpinTires.exe 0x007627a0 ?table_7627a0@PackedHalf194@exe_ab@@QBEMXZ
float PackedHalf194::table_7627a0() const {
    return g_ExeAB_C152A0[m_idx19a];
}

// FUNCTION: SpinTires.exe 0x007627b0 ?table_7627b0@PackedHalf194@exe_ab@@QBEMXZ
float PackedHalf194::table_7627b0() const {
    return g_ExeAB_C152A0[m_idx19b];
}

// FUNCTION: SpinTires.exe 0x007691d0 ?set_7691d0@Float1C@exe_ab@@QAEXM@Z
void Float1C::set_7691d0(float f) {
    m_value = f;
}

// FUNCTION: SpinTires.exe 0x00760dd0 ?lookup_760dd0@TableIndex@exe_ab@@QBEMXZ
float TableIndex::lookup_760dd0() const {
    return g_ExeAB_C152A0[m_index];
}

// FUNCTION: SpinTires.exe 0x0076eff0 ?lookup_76eff0@TableIndex4@exe_ab@@QBEMXZ
float TableIndex4::lookup_76eff0() const {
    return g_ExeAB_C152A0[m_index];
}

// FUNCTION: SpinTires.exe 0x00769450 ?set_769450@SmallInit@exe_ab@@QAEPAU12@XZ
SmallInit* SmallInit::set_769450() {
    m_type = 1;
    return this;
}

// FUNCTION: SpinTires.exe 0x00769460 ?set_769460@SmallInit@exe_ab@@QAEPAU12@XZ
SmallInit* SmallInit::set_769460() {
    m_type = 1;
    return this;
}

// FUNCTION: SpinTires.exe 0x007699b0 ?set_7699b0@SmallInit@exe_ab@@QAEPAU12@XZ
SmallInit* SmallInit::set_7699b0() {
    m_type = 3;
    return this;
}

// FUNCTION: SpinTires.exe 0x0076c020 ?set_76c020@SmallInit@exe_ab@@QAEPAU12@XZ
SmallInit* SmallInit::set_76c020() {
    m_type = 2;
    return this;
}

// FUNCTION: SpinTires.exe 0x0076c030 ?set_76c030@SmallInit@exe_ab@@QAEPAU12@XZ
SmallInit* SmallInit::set_76c030() {
    m_type = 4;
    return this;
}

// FUNCTION: SpinTires.exe 0x0076c040 ?set_76c040@SmallInit@exe_ab@@QAEPAU12@XZ
SmallInit* SmallInit::set_76c040() {
    m_type = 7;
    return this;
}

// FUNCTION: SpinTires.exe 0x0076c050 ?set_76c050@SmallInit@exe_ab@@QAEPAU12@XZ
SmallInit* SmallInit::set_76c050() {
    m_type = 8;
    return this;
}

// FUNCTION: SpinTires.exe 0x0076c060 ?set_76c060@SmallInit@exe_ab@@QAEPAU12@XZ
SmallInit* SmallInit::set_76c060() {
    m_type = 9;
    return this;
}

// FUNCTION: SpinTires.exe 0x0076c070 ?set_76c070@SmallInit@exe_ab@@QAEPAU12@XZ
SmallInit* SmallInit::set_76c070() {
    m_type = 0x0C;
    return this;
}

// FUNCTION: SpinTires.exe 0x0077ff70 ?set_77ff70@SmallInit@exe_ab@@QAEPAU12@XZ
SmallInit* SmallInit::set_77ff70() {
    m_type = 0x0E;
    m_flag02 = 1;
    return this;
}

// FUNCTION: SpinTires.exe 0x0077ff80 ?set_77ff80@SmallInit@exe_ab@@QAEPAU12@XZ
SmallInit* SmallInit::set_77ff80() {
    m_type = 0x11;
    m_flag02 = 1;
    m_flag04 = 1;
    return this;
}

// Residue: target `mov byte ptr [eax+0x2], 0x1` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x0077ffa0 ?init_77ffa0@SmallInitA@exe_ab@@QAEPAU12@XZ
SmallInitA* SmallInitA::init_77ffa0() {
    m_type = 0x12;
    m_w04 = 0;
    m_w06 = 0;
    m_flag02 = 1;
    return this;
}

// FUNCTION: SpinTires.exe 0x00762850 ?init_762850@KindInit@exe_ab@@QAEPAU12@XZ
KindInit* KindInit::init_762850() {
    m_kind = 6;
    m_value = 0;
    return this;
}

// ---------------------------------------------------------------------------
// Indexed element accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00768e30 ?at_768e30@Span4@exe_ab@@QAEPAHH@Z
int* Span4::at_768e30(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x0076a570 ?at_76a570@Span4@exe_ab@@QAEPAHH@Z
int* Span4::at_76a570(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x0076a590 ?at_76a590@Span4@exe_ab@@QAEPAHH@Z
int* Span4::at_76a590(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x0076ef90 ?at_76ef90@Span4@exe_ab@@QAEPAHH@Z
int* Span4::at_76ef90(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x0077c940 ?at_77c940@Span4@exe_ab@@QAEPAHH@Z
int* Span4::at_77c940(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x00779dd0 ?at_779dd0@Span4@exe_ab@@QAEPAHH@Z
int* Span4::at_779dd0(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x00774810 ?at_774810@Span8@exe_ab@@QAEPAUElem8@2@H@Z
Elem8* Span8::at_774810(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x007791c0 ?at_7791c0@Span8@exe_ab@@QAEPAUElem8@2@H@Z
Elem8* Span8::at_7791c0(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x007791f0 ?end_7791f0@Span8@exe_ab@@QAEPAUElem8@2@XZ
Elem8* Span8::end_7791f0() {
    return m_data + m_count;
}

// FUNCTION: SpinTires.exe 0x007792e0 ?at_7792e0@Span12@exe_ab@@QAEPAUElem12@2@H@Z
Elem12* Span12::at_7792e0(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x00767bd0 ?at_767bd0@Span16@exe_ab@@QAEPAUElem16@2@H@Z
Elem16* Span16::at_767bd0(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x0077bd20 ?at_77bd20@Span16x28@exe_ab@@QAEPAUElem16@2@H@Z
Elem16* Span16x28::at_77bd20(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x00779270 ?back_779270@Span28@exe_ab@@QAEPAUElem28@2@XZ
Elem28* Span28::back_779270() {
    return m_data + m_count - 1;
}

// FUNCTION: SpinTires.exe 0x00779e20 ?at_779e20@Span48@exe_ab@@QAEPAUElem48@2@H@Z
Elem48* Span48::at_779e20(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x00774740 ?at_774740@Span112@exe_ab@@QAEPAUElem112@2@H@Z
Elem112* Span112::at_774740(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x0077ed40 ?end_77ed40@Span4Count@exe_ab@@QAEPAHXZ
int* Span4Count::end_77ed40() {
    return m_data + m_count;
}

// FUNCTION: SpinTires.exe 0x007753f0 ?add_7753f0@ByteSpan@exe_ab@@QAEPAEH@Z
u8* ByteSpan::add_7753f0(int n) {
    return m_data + n;
}

// FUNCTION: SpinTires.exe 0x00775400 ?add_775400@ByteSpan@exe_ab@@QAEPAEH@Z
u8* ByteSpan::add_775400(int n) {
    return m_data + n;
}

// FUNCTION: SpinTires.exe 0x00774890 ?sum_774890@exe_ab@@YAHHH@Z
int sum_774890(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00774cf0 ?sum_774cf0@exe_ab@@YAHHH@Z
int sum_774cf0(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00774d00 ?sum_774d00@exe_ab@@YAHHH@Z
int sum_774d00(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00779650 ?sum_779650@exe_ab@@YAHHH@Z
int sum_779650(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00774830 ?xor3_774830@exe_ab@@YAHHHH@Z
int xor3_774830(int a, int b, int c) {
    return a ^ b ^ c;
}

// FUNCTION: SpinTires.exe 0x00774920 ?hash_774920@XorHash@exe_ab@@QBEHH@Z
int XorHash::hash_774920(int v) const {
    return (int)(m_8 ^ m_4 ^ (u32) v);
}

// FUNCTION: SpinTires.exe 0x007746b0 ?test_7746b0@PairCompare@exe_ab@@QBEPAEPAE@Z
u8* PairCompare::test_7746b0(u8* out) const {
    *out = m_c != m_0;
    return out;
}

// FUNCTION: SpinTires.exe 0x007746d0 ?test_7746d0@PairCompare@exe_ab@@QBEPAEPAE@Z
u8* PairCompare::test_7746d0(u8* out) const {
    *out = m_c != m_0;
    return out;
}

// FUNCTION: SpinTires.exe 0x007746f0 ?test_7746f0@PairCompare@exe_ab@@QBEPAEPAE@Z
u8* PairCompare::test_7746f0(u8* out) const {
    *out = m_c != m_0;
    return out;
}

// FUNCTION: SpinTires.exe 0x00774610 ?test_774610@exe_ab@@YAPAEPAEPBUOffsetC@1@H@Z
u8* test_774610(u8* out, const OffsetC* p, int v) {
    *out = v <= p->m_value;
    return out;
}

// ---------------------------------------------------------------------------
// Byte flags and fixed-offset views.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007634f0 ?ne_7634f0@FlagAt126@exe_ab@@QBEPAEPAE@Z
u8* FlagAt126::ne_7634f0(u8* out) const {
    *out = m_flag != 0;
    return out;
}

// FUNCTION: SpinTires.exe 0x007635d0 ?ne_7635d0@FlagAt9A@exe_ab@@QBEPAEPAE@Z
u8* FlagAt9A::ne_7635d0(u8* out) const {
    *out = m_flag != 0;
    return out;
}

// FUNCTION: SpinTires.exe 0x00761490 ?ne_ff_761490@FlagAtE9@exe_ab@@QBEHXZ
int FlagAtE9::ne_ff_761490() const {
    return m_flag != 0xFF;
}

// FUNCTION: SpinTires.exe 0x00762600 ?ne_ff_762600@FlagAt09@exe_ab@@QBEHXZ
int FlagAt09::ne_ff_762600() const {
    return m_flag != 0xFF;
}

// FUNCTION: SpinTires.exe 0x00763280 ?get_763280@FloatAtCC@exe_ab@@QBEXPAM@Z
void FloatAtCC::get_763280(float* out) const {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x00765180 ?mask_765180@WordAt6@exe_ab@@QBEHXZ
int WordAt6::mask_765180() const {
    return m_value & 0x3FFF;
}

// FUNCTION: SpinTires.exe 0x00765160 ?init_765160@InitWords@exe_ab@@QAEPAU12@XZ
InitWords* InitWords::init_765160() {
    m_0 = 0;
    m_4 = 0;
    m_6 = 0x8000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00775210 ?le_775210@CountAt8@exe_ab@@QBEPAEPAEH@Z
u8* CountAt8::le_775210(u8* out, int v) const {
    *out = v <= m_count;
    return out;
}

// FUNCTION: SpinTires.exe 0x00775a50 ?le_775a50@exe_ab@@YAPAEPAEPBUCountAt1C@1@H@Z
u8* le_775a50(u8* out, const CountAt1C* p, int v) {
    *out = v <= p->m_value;
    return out;
}

// FUNCTION: SpinTires.exe 0x0076c210 ?add_76c210@FloatAdd@exe_ab@@QAEXM@Z
void FloatAdd::add_76c210(float v) {
    m_b = m_a + v;
}

// FUNCTION: SpinTires.exe 0x0076ade0 ?fabs_76ade0@exe_ab@@YAMM@Z
float fabs_76ade0(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x0076c190 ?fabs_76c190@exe_ab@@YAMM@Z
float fabs_76c190(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x0076f510 ?fabs_76f510@exe_ab@@YAMM@Z
float fabs_76f510(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x0077bb80 ?fabs_77bb80@exe_ab@@YAMM@Z
float fabs_77bb80(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x0077f5d0 ?fabs_77f5d0@exe_ab@@YAMM@Z
float fabs_77f5d0(float x) {
    return fabsf(x);
}


// FUNCTION: SpinTires.exe 0x00764e40 ?init_764e40@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_764e40() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00764e70 ?init_764e70@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_764e70() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00764ea0 ?init_764ea0@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_764ea0() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00764ed0 ?init_764ed0@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_764ed0() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00765820 ?init_765820@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_765820() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00765840 ?init_765840@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_765840() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00765860 ?init_765860@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_765860() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00765880 ?init_765880@Tagged3@exe_ab@@QAEPAU12@XZ
Tagged3* Tagged3::init_765880() {
    m_0 = 0;
    m_4 = 0;
    m_flags = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x007623d0 ?set_7623d0@HalfFloat3@exe_ab@@QAEXM@Z
void HalfFloat3::set_7623d0(float f) {
    int bits = *(int*) &f;
    m_half02 = (s16)(bits >> 16);
}

// FUNCTION: SpinTires.exe 0x00768e10 ?set_768e10@ByteField@exe_ab@@QAEXE@Z
void ByteField::set_768e10(u8 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00762400 ?eq_762400@ByteField@exe_ab@@QBEPAEPAEE@Z
u8* ByteField::eq_762400(u8* out, u8 v) const {
    *out = m_value == v;
    return out;
}

// FUNCTION: SpinTires.exe 0x00762440 ?eq_762440@ByteField@exe_ab@@QBEPAEPAEE@Z
u8* ByteField::eq_762440(u8* out, u8 v) const {
    *out = m_value != v;
    return out;
}

// FUNCTION: SpinTires.exe 0x007698c0 ?eq_7698c0@ByteField@exe_ab@@QBEPAEPAEE@Z
u8* ByteField::eq_7698c0(u8* out, u8 v) const {
    *out = m_value == v;
    return out;
}

// FUNCTION: SpinTires.exe 0x0077b400 ?eq_77b400@ByteField@exe_ab@@QBEPAEPAEE@Z
u8* ByteField::eq_77b400(u8* out, u8 v) const {
    *out = m_value == v;
    return out;
}

// FUNCTION: SpinTires.exe 0x007693b0 ?eq_7693b0@WordRet@exe_ab@@QBEPAEPAEG@Z
u8* WordRet::eq_7693b0(u8* out, u16 v) const {
    *out = m_value == v;
    return out;
}

// ---------------------------------------------------------------------------
// Container/node shapes.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0076eee0 ?init_76eee0@Word4Rec@exe_ab@@QAEXIIIG@Z
void Word4Rec::init_76eee0(u32 a, u32 b, u32 c, u16 d) {
    m_0 = (u8)d + 1;
    m_2 = 1;
    m_4 = a;
    m_c = c;
    m_8 = b;
}

// FUNCTION: SpinTires.exe 0x007743b0 ?init_7743b0@Int12@exe_ab@@QAEPAU12@XZ
Int12* Int12::init_7743b0() {
    m_4 = 1000;
    m_8 = 1000;
    m_c = 1000;
    m_10 = 4;
    m_14 = 4;
    m_0 = 3;
    m_18 = 0;
    m_1c = 0;
    m_20 = 0;
    m_24 = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00774400 ?attach_774400@Attacher@exe_ab@@QAEPAU12@PAURefObj@2@@Z
Attacher* Attacher::attach_774400(RefObj* p) {
    m_p = p;
    p->m_refs++;
    return this;
}

// FUNCTION: SpinTires.exe 0x007748a0 ?at_7748a0@Span12@exe_ab@@QAEPAUElem12@2@H@Z
Elem12* Span12::at_7748a0(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x007748b0 ?at_7748b0@Span12@exe_ab@@QAEPAUElem12@2@H@Z
Elem12* Span12::at_7748b0(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x00779250 ?at_779250@Span28@exe_ab@@QAEPAUElem28@2@H@Z
Elem28* Span28::at_779250(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x00774900 ?slot_774900@SlotTable@exe_ab@@QBEHXZ
int SlotTable::slot_774900() const {
    return (int) m_slots[m_index];
}

// FUNCTION: SpinTires.exe 0x00774910 ?slot_774910@SlotOwner@exe_ab@@QBEHXZ
int SlotOwner::slot_774910() const {
    return (int) m_owner->m_slots[m_owner->m_index];
}

// FUNCTION: SpinTires.exe 0x007751f0 ?mask_7751f0@MaskWord4@exe_ab@@QBEHXZ
int MaskWord4::mask_7751f0() const {
    return (int)(m_value & 0x7FFFFFFF);
}

// FUNCTION: SpinTires.exe 0x00775200 ?at_775200@Span8Field@exe_ab@@QBEHH@Z
int Span8Field::at_775200(int i) const {
    return m_data[i].b;
}

// FUNCTION: SpinTires.exe 0x007753b0 ?set_7753b0@Pair2@exe_ab@@QAEXI@Z
void Pair2::set_7753b0(u32 v) {
    m_4 = v;
}

// FUNCTION: SpinTires.exe 0x0077eed0 ?set_77eed0@PairSet@exe_ab@@QAEXHH@Z
void PairSet::set_77eed0(int a, int b) {
    m_a = a;
    m_b = b;
}

// FUNCTION: SpinTires.exe 0x0077edb0 ?add_77edb0@Counters3@exe_ab@@QAEXHHH@Z
void Counters3::add_77edb0(int a, int b, int c) {
    m_4 += a;
    m_8 += b;
    m_c += c;
}

// FUNCTION: SpinTires.exe 0x0077eee0 ?store_77eee0@IndexedStore@exe_ab@@QAEXEI@Z
void IndexedStore::store_77eee0(u8 i, u32 v) {
    m_data[i] = v;
}

// FUNCTION: SpinTires.exe 0x0077d000 ?init_77d000@Floats2At8@exe_ab@@QAEPAU12@XZ
Floats2At8* Floats2At8::init_77d000() {
    m_a = 0.0f;
    m_b = 0.0f;
    return this;
}

// FUNCTION: SpinTires.exe 0x0077c990 ?init_77c990@QuadZero@exe_ab@@QAEXXZ
void QuadZero::init_77c990() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0;
    m_c = 0;
}

// FUNCTION: SpinTires.exe 0x0077d6e0 ?init_77d6e0@QuadTriple@exe_ab@@QAEPAU12@XZ
static __forceinline void InitQuadRest(u32* w) {
    w[2] = 0x80000000u;
    w[3] = 0;
    w[4] = 0;
    w[5] = 0x80000000u;
    w[6] = 0;
    w[7] = 0;
    w[8] = 0x80000000u;
    w[9] = 0;
    w[10] = 0;
    w[11] = 0x80000000u;
}
QuadTriple* QuadTriple::init_77d6e0() {
    m_w[0] = 0;
    m_w[1] = 0;
    InitQuadRest(m_w);
    return this;
}

// FUNCTION: SpinTires.exe 0x007790a0 ?init_7790a0@SevenWords@exe_ab@@QAEPAU12@XZ
SevenWords* SevenWords::init_7790a0() {
    m_w[0] = 0;
    m_w[1] = 0;
    m_w[3] = 0;
    m_w[5] = 0;
    m_w[2] = 0;
    m_w[4] = 0;
    m_w[6] = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00776580 ?init_776580@VtZero@exe_ab@@QAEPAU12@XZ
VtZero* VtZero::init_776580() {
    m_vfptr = (void*) 0x00c04dec;
    m_value = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00776590 ?init_776590@VtZero@exe_ab@@QAEPAU12@XZ
VtZero* VtZero::init_776590() {
    m_vfptr = (void*) 0x00c04dfc;
    m_value = 0;
    return this;
}

// Residue: target `lea eax, [edx+eax*0x4]` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x0077b880 ?push_77b880@Vector4@exe_ab@@QAEXPBI@Z
void Vector4::push_77b880(const u32* v) {
    u32* p = m_data;
    p += m_size;
    *p = *v;
    m_size++;
}

// Residue: target `lea eax, [edx+eax*0x4]` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x0076f390 ?push_76f390@Vector4b@exe_ab@@QAEXPBI@Z
void Vector4b::push_76f390(const u32* v) {
    u32* p = m_data + m_size;
    *p = *v;
    m_size++;
}

// FUNCTION: SpinTires.exe 0x00779c60 ?first_779c60@exe_ab@@YAHPBUByteAt0E@1@@Z
int first_779c60(const ByteAt0E* p) {
    return p->m_value - 1;
}

// ---------------------------------------------------------------------------
// Word/byte record initialisers and small state queries.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00760940 ?init_760940@InitWords2@exe_ab@@QAEPAU12@XZ
InitWords2* InitWords2::init_760940() {
    m_0 = 0;
    m_4 = 0;
    m_6 = 0x8000;
    m_8 = 0;
    m_c = 0;
    m_e = 0x8000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00761ad0 ?get_761ad0@KindState@exe_ab@@QBEHXZ
int KindState::get_761ad0() const {
    if (m_kind == 4 || m_kind == 5) {
        return m_value;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00761af0 ?get_761af0@KindState@exe_ab@@QBEHXZ
int KindState::get_761af0() const {
    if (m_kind == 4 || m_kind == 5) {
        return m_value;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00767e20 ?set_767e20@Node1C@exe_ab@@QAEXE@Z
void Node1C::set_767e20(u8 v) {
    m_value = v;
    if (m_child) {
        m_child->m_flag = v;
    }
}

// Residue: target `jne short 0xf` vs base `jne short 0x16` (control-flow).
// FUNCTION: SpinTires.exe 0x00767fa0 ?get_767fa0@Owner18@exe_ab@@QBEPAUInnerC8@2@XZ
InnerC8* Owner18::get_767fa0() const {
    InnerC8* p = m_a->m_kind == 5 ? m_b : m_a;
    return p->m_owner;
}

// FUNCTION: SpinTires.exe 0x00767350 ?get_767350@Holder48@exe_ab@@QBEPAUInnerC8@2@XZ
InnerC8* Holder48::get_767350() const {
    InnerC8* p = m_a->m_owner;
    if (p->m_flags == 0xFFFF) {
        p = m_b->m_owner;
    }
    return p;
}

// Residue: target `sub al, cl` vs base `sub al, [ecx]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00767be0 ?set_767be0@Sub10@exe_ab@@QAEXE@Z
void Sub10::set_767be0(u8 v) {
    m_value = (u8)(v - m_base);
}

// FUNCTION: SpinTires.exe 0x00767d30 ?set_767d30@Mix44@exe_ab@@QAEXPBUBlk4@2@0M@Z
void Mix44::set_767d30(const Blk4* a, const Blk4* b, float f) {
    m_a = *a;
    m_b = *b;
    m_f = f;
}

// Residue: target `mov eax, [eax+0xc]` vs base `mov edx, [eax+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00769770 ?set_769770@Mix3C@exe_ab@@QAEXPBUBlk8@2@PBUBlk4@2@@Z
void Mix3C::set_769770(const Blk8* a, const Blk4* b) {
    for (int i = 0; i < 8; i++) {
        m_a.w[i] = a->w[i];
    }
    *(Blk4*)((char*) this + 0x30) = *b;
}

// Residue: target `<nop>` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x00767880 ?set_767880@FindTable@exe_ab@@QAEXHHH@Z
void FindTable::set_767880(int key, int a, int b) {
    for (int i = 0; i < m_count; i++) {
        if (m_data[i].m_key == key) {
            m_data[i].m_a = a;
            m_data[i].m_b = b;
            return;
        }
    }
}

// FUNCTION: SpinTires.exe 0x00762680 ?copy16_762680@exe_ab@@YAXPAUElem16@1@PBU21@H@Z
void copy16_762680(Elem16* dst, const Elem16* src, int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x007626c0 ?copy16_guarded_7626c0@exe_ab@@YAXPAUElem16@1@HPBU21@@Z
void copy16_guarded_7626c0(Elem16* dst, int n, const Elem16* src) {
    for (int i = 0; i < n; i++) {
        if (dst) {
            *dst = *src;
        }
        dst++;
        src++;
    }
}

// FUNCTION: SpinTires.exe 0x0076a630 ?copy4_76a630@exe_ab@@YAXPAHPBHH@Z
void copy4_76a630(int* dst, const int* src, int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x0076a6b0 ?copy4_76a6b0@exe_ab@@YAXPAHPBHH@Z
void copy4_76a6b0(int* dst, const int* src, int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x0076a600 ?fill4_76a600@exe_ab@@YAXPAHHPBH@Z
void fill4_76a600(int* dst, int n, const int* value) {
    for (int i = 0; i < n; i++) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x0076a8d0 ?erase_76a8d0@EraseVec@exe_ab@@QAEXH@Z
void EraseVec::erase_76a8d0(int i) {
    m_size--;
    if (m_size != i) {
        m_data[i] = m_data[m_size];
    }
}

// FUNCTION: SpinTires.exe 0x0076f590 ?test_76f590@exe_ab@@YAPAEPAEPBUObjD0@1@1@Z
u8* test_76f590(u8* out, const ObjD0* a, const ObjD0* b) {
    *out = a->m_value < b->m_value;
    return out;
}

// ---------------------------------------------------------------------------
// Polymorphic records.
// ---------------------------------------------------------------------------

VtHalfBase::VtHalfBase(int arg) {
    m_vfptr = (void*) 0x00bfe02c;
    if (arg) {
        union {
            float f;
            int i;
        } u;
        u.f = 1.0f;
        m_half = (s16)(u.i >> 16);
    }
}

// Residue: target `<nop>` vs base `mov dword ptr [eax], 0xbfe174` (register/schedule).
// FUNCTION: SpinTires.exe 0x00760010 ??0VtHalf_760010@exe_ab@@QAE@H@Z
VtHalf_760010::VtHalf_760010(int arg) : VtHalfBase(arg) {
    m_vfptr = (void*) 0x00bfe174;
}

// Residue: target `<nop>` vs base `mov dword ptr [eax], 0xbfe1dc` (register/schedule).
// FUNCTION: SpinTires.exe 0x007600b0 ??0VtHalf_7600b0@exe_ab@@QAE@H@Z
VtHalf_7600b0::VtHalf_7600b0(int arg) : VtHalfBase(arg) {
    m_vfptr = (void*) 0x00bfe1dc;
}

// Residue: target `<nop>` vs base `mov dword ptr [eax], 0xbfe244` (register/schedule).
// FUNCTION: SpinTires.exe 0x00760160 ??0VtHalf_760160@exe_ab@@QAE@H@Z
VtHalf_760160::VtHalf_760160(int arg) : VtHalfBase(arg) {
    m_vfptr = (void*) 0x00bfe244;
}

// FUNCTION: SpinTires.exe 0x0077a6f0 ?init_77a6f0@VtWord@exe_ab@@QAEPAU12@XZ
VtWord* VtWord::init_77a6f0() {
    m_word06 = 1;
    m_vfptr = (void*) 0x00c04f44;
    m_value0c = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0077b600 ?init_77b600@Vt5@exe_ab@@QAEPAU12@XZ
Vt5* Vt5::init_77b600() {
    m_vfptr = (void*) 0x00c04fb8;
    m_w[0] = 0;
    m_w[1] = 0;
    m_w[2] = 0;
    m_w[3] = 0;
    m_w[4] = 0;
    return this;
}

// Residue: target `mov dword ptr [eax], 0xc04fcc` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x0077b680 ?init_77b680@VtFloat80@exe_ab@@QAEPAU12@XZ
VtFloat80* VtFloat80::init_77b680() {
    m_f80 = *(float*) 0x00beff60;
    m_vfptr = (void*) 0x00c04fcc;
    m_zero28 = 0;
    return this;
}

// Residue: target `mov [eax], cx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00769950 ?init_769950@VtType@exe_ab@@QAEPAU12@XZ
VtType* VtType::init_769950() {
    m_f = *(float*) 0x00c04af4;
    m_type = 0x17;
    m_flag = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0077c960 ?dot_77c960@Vec3f@exe_ab@@QBEMPBM@Z
float Vec3f::dot_77c960(const float* v) const {
    return m_y * v[1] + m_x * v[0] + m_z * v[2];
}

// FUNCTION: SpinTires.exe 0x00775300 ?push_775300@Vec112@exe_ab@@QAEPAUElem112@2@H@Z
Elem112* Vec112::push_775300(int n) {
    int i = m_count;
    m_count += n;
    return &m_data[i];
}

// FUNCTION: SpinTires.exe 0x0077b4c0 ?fill4_77b4c0@exe_ab@@YAXPAHHPBH@Z
void fill4_77b4c0(int* dst, int n, const int* value) {
    for (int i = 0; i < n; i++) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x0077ed50 ?fill4_77ed50@exe_ab@@YAXPAHHPBH@Z
void fill4_77ed50(int* dst, int n, const int* value) {
    for (int i = 0; i < n; i++) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x0077ed80 ?fill4_77ed80@exe_ab@@YAXPAHHPBH@Z
void fill4_77ed80(int* dst, int n, const int* value) {
    for (int i = 0; i < n; i++) {
        dst[i] = *value;
    }
}


// FUNCTION: SpinTires.exe 0x007627c0 ?set_7627c0@ByteAt2A@exe_ab@@QAEXE@Z
void ByteAt2A::set_7627c0(u8 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00762ce0 ?set_762ce0@PackedWords@exe_ab@@QAEXE@Z
void PackedWords::set_762ce0(u8 v) {
    m_flagbc = v;
}

// FUNCTION: SpinTires.exe 0x007749d0 ?init_7749d0@Tagged3@exe_ab@@QAEPAU12@HHH@Z
Tagged3* Tagged3::init_7749d0(int a, int b, int c) {
    m_0 = (u32) a;
    m_4 = (u32) b;
    m_flags = (u32) c | 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00774a00 ?init_774a00@Tagged3@exe_ab@@QAEPAU12@HHH@Z
Tagged3* Tagged3::init_774a00(int a, int b, int c) {
    m_0 = (u32) a;
    m_4 = (u32) b;
    m_flags = (u32) c | 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00774be0 ?init_774be0@Tagged3@exe_ab@@QAEPAU12@HHH@Z
Tagged3* Tagged3::init_774be0(int a, int b, int c) {
    m_0 = (u32) a;
    m_4 = (u32) b;
    m_flags = (u32) c | 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00775660 ?init_775660@Tagged3@exe_ab@@QAEPAU12@HHH@Z
Tagged3* Tagged3::init_775660(int a, int b, int c) {
    m_0 = (u32) a;
    m_4 = (u32) b;
    m_flags = (u32) c | 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00775690 ?init_775690@Tagged3@exe_ab@@QAEPAU12@HHH@Z
Tagged3* Tagged3::init_775690(int a, int b, int c) {
    m_0 = (u32) a;
    m_4 = (u32) b;
    m_flags = (u32) c | 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x007756b0 ?init_7756b0@Tagged3@exe_ab@@QAEPAU12@HHH@Z
Tagged3* Tagged3::init_7756b0(int a, int b, int c) {
    m_0 = (u32) a;
    m_4 = (u32) b;
    m_flags = (u32) c | 0x80000000u;
    return this;
}

// ---------------------------------------------------------------------------
// Static initialisers that publish function addresses into global slots.
// The slots and the stored addresses are raw immediates in the target
// (SpinTires.exe has no .reloc), so they are written as literal stores.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0076c3e0 ?init_76c3e0@exe_ab@@YAXXZ
void init_76c3e0() {
    *(int*) 0x00cc5fc8 = 0x0076c3b0;
}

// FUNCTION: SpinTires.exe 0x00770eb0 ?init_770eb0@exe_ab@@YAXXZ
void init_770eb0() {
    *(int*) 0x00cc5fcc = 0x00770e80;
}

// FUNCTION: SpinTires.exe 0x00778620 ?init_778620@exe_ab@@YAXXZ
void init_778620() {
    *(int*) 0x00cc5fcc = 0x00770e80;
    *(int*) 0x00cc5fd0 = 0x007785e0;
}

// FUNCTION: SpinTires.exe 0x0077a920 ?init_77a920@exe_ab@@YAXXZ
void init_77a920() {
    *(int*) 0x00cc6154 = 0x0077a8e0;
    *(int*) 0x00cc6158 = 0x00912e00;
}


// FUNCTION: SpinTires.exe 0x007648c0 ?reset_vt_7648c0@exe_ab@@YAXPAUVtHalfBase@1@H@Z
void reset_vt_7648c0(VtHalfBase* p, int arg) {
    if (p) {
        p->m_vfptr = (void*) 0x00bfe02c;
        if (arg) {
            union {
                float f;
                int i;
            } u;
            u.f = 1.0f;
            p->m_half = (s16)(u.i >> 16);
        }
        p->m_vfptr = (void*) 0x00bfe1dc;
    }
}

// FUNCTION: SpinTires.exe 0x00764900 ?reset_vt_764900@exe_ab@@YAXPAUVtHalfBase@1@H@Z
void reset_vt_764900(VtHalfBase* p, int arg) {
    if (p) {
        p->m_vfptr = (void*) 0x00bfe02c;
        if (arg) {
            union {
                float f;
                int i;
            } u;
            u.f = 1.0f;
            p->m_half = (s16)(u.i >> 16);
        }
        p->m_vfptr = (void*) 0x00bfe174;
    }
}

// FUNCTION: SpinTires.exe 0x00764940 ?reset_vt_764940@exe_ab@@YAXPAUVtHalfBase@1@H@Z
void reset_vt_764940(VtHalfBase* p, int arg) {
    if (p) {
        p->m_vfptr = (void*) 0x00bfe02c;
        if (arg) {
            union {
                float f;
                int i;
            } u;
            u.f = 1.0f;
            p->m_half = (s16)(u.i >> 16);
        }
        p->m_vfptr = (void*) 0x00bfe244;
    }
}

// FUNCTION: SpinTires.exe 0x00764980 ?reset_vt_764980@exe_ab@@YAXPAUVtHalfBase@1@H@Z
void reset_vt_764980(VtHalfBase* p, int arg) {
    if (p) {
        p->m_vfptr = (void*) 0x00bfe02c;
        if (arg) {
            union {
                float f;
                int i;
            } u;
            u.f = 1.0f;
            p->m_half = (s16)(u.i >> 16);
        }
        p->m_vfptr = (void*) 0x00bfe094;
    }
}

// FUNCTION: SpinTires.exe 0x007649c0 ?reset_vt_7649c0@exe_ab@@YAXPAUVtHalfBase@1@H@Z
void reset_vt_7649c0(VtHalfBase* p, int arg) {
    if (p) {
        p->m_vfptr = (void*) 0x00bfe02c;
        if (arg) {
            union {
                float f;
                int i;
            } u;
            u.f = 1.0f;
            p->m_half = (s16)(u.i >> 16);
        }
        p->m_vfptr = (void*) 0x00bfdf4c;
    }
}

// FUNCTION: SpinTires.exe 0x00764a00 ?reset_vt_764a00@exe_ab@@YAXPAUVtHalfBase@1@H@Z
void reset_vt_764a00(VtHalfBase* p, int arg) {
    if (p) {
        p->m_vfptr = (void*) 0x00bfe02c;
        if (arg) {
            union {
                float f;
                int i;
            } u;
            u.f = 1.0f;
            p->m_half = (s16)(u.i >> 16);
        }
        p->m_vfptr = (void*) 0x00bfdfbc;
    }
}

// FUNCTION: SpinTires.exe 0x00764a40 ?reset_vt_764a40@exe_ab@@YAXPAUVtHalfBase@1@H@Z
void reset_vt_764a40(VtHalfBase* p, int arg) {
    if (p) {
        p->m_vfptr = (void*) 0x00bfe02c;
        if (arg) {
            union {
                float f;
                int i;
            } u;
            u.f = 1.0f;
            p->m_half = (s16)(u.i >> 16);
        }
        p->m_vfptr = (void*) 0x00bfe10c;
    }
}

// ---------------------------------------------------------------------------
// Remaining node/record helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00779ea0 ?copy8_guarded_779ea0@exe_ab@@YAXPAUElem8@1@HPBU21@@Z
void copy8_guarded_779ea0(Elem8* dst, int n, const Elem8* src) {
    if (n > 0) {
        Elem8* d = dst;
        const Elem8* s = src;
        do {
            if (d) {
                *d = *s;
            }
            d++;
        } while (--n);
    }
}

// FUNCTION: SpinTires.exe 0x0077bd30 ?copy_77bd30@Vec16At28@exe_ab@@QAEXHHPBUElem16@2@@Z
void Vec16At28::copy_77bd30(int from, int n, const Elem16* src) {
    for (int i = from; i < from + n; ) {
        m_data[i] = *src;
        ++i;
        ++src;
    }
}

// FUNCTION: SpinTires.exe 0x0076a5a0 ?find_76a5a0@SearchVec@exe_ab@@QBEHPBHHH@Z
int SearchVec::find_76a5a0(const int* value, int start, int n) const {
    if (n < 0) {
        n = m_count;
    }
    for (int i = start; i < n; i++) {
        if (m_data[i] == *value) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x0076a8b0 ?test_76a8b0@exe_ab@@YGPAEPAEPBUObj14@1@1@Z
u8* __stdcall test_76a8b0(u8* out, const Obj14* a, const Obj14* b) {
    *out = a->m_value < b->m_value;
    return out;
}

// FUNCTION: SpinTires.exe 0x00776a00 ?test_776a00@exe_ab@@YAPAEPAEPBUPtr4C@1@1@Z
u8* test_776a00(u8* out, const Ptr4C* a, const Ptr4C* b) {
    *out = a->m_p->m_p->m_value < b->m_p->m_p->m_value;
    return out;
}

// FUNCTION: SpinTires.exe 0x00767ea0 ?test_767ea0@Holder18x@exe_ab@@QBEPAEPAE@Z
u8* Holder18x::test_767ea0(u8* out) const {
    *out = m_value == 0 || (m_chain->m_node && m_value == m_chain->m_node->m_key);
    return out;
}

// FUNCTION: SpinTires.exe 0x007693f0 ?init_7693f0@VtWord8@exe_ab@@QAEPAU12@XZ
VtWord8* VtWord8::init_7693f0() {
    m_word06 = 1;
    m_vfptr = (void*) 0x00c02c24;
    m_value08 = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0076f000 ?get_76f000@ScaleByte@exe_ab@@QBEMXZ
float ScaleByte::get_76f000() const {
    return (float)(m_count * *(double*) 0x00c57100);
}

// FUNCTION: SpinTires.exe 0x00775150 ?at_775150@Grid48@exe_ab@@QBEPAEF@Z
u8* Grid48::at_775150(s16 i) const {
    return (u8*) this + 0x30 + m_stride * 0x20 + i * m_elem;
}

// Residue: target `mov [eax], cl` vs base `mov [eax+0x2], dl` (referent).
// FUNCTION: SpinTires.exe 0x00779730 ?init_779730@Rec10@exe_ab@@QAEPAU12@EEIE@Z
Rec10* Rec10::init_779730(u8 a, u8 b, u32, u8 c) {
    m_0 = a;
    m_1 = 0;
    m_2 = c;
    m_4 = b;
    m_6 = 0xFFFFFFFFu;
    m_10 = 0xFFFF;
    m_14 = 0;
    m_18 = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00775ab0 ?next_775ab0@FreeList@exe_ab@@QBEHH@Z
int FreeList::next_775ab0(int i) const {
    i++;
    while (i <= m_count && m_data[i].a == -1) {
        i++;
    }
    return i;
}


// FUNCTION: SpinTires.exe 0x007631f0 ?copy_7631f0@Rec50@exe_ab@@QAEPAU12@PBU12@@Z
Rec50* Rec50::copy_7631f0(const Rec50* s) {
    m_blk[0] = s->m_blk[0];
    m_blk[1] = s->m_blk[1];
    m_blk[2] = s->m_blk[2];
    m_blk[3] = s->m_blk[3];
    m_blk[4] = s->m_blk[4];
    return this;
}

// FUNCTION: SpinTires.exe 0x0076aae0 ?copy_76aae0@Rec50b@exe_ab@@QAEPAU12@PBU12@@Z
Rec50b* Rec50b::copy_76aae0(const Rec50b* s) {
    m_a = s->m_a;
    m_b = s->m_b;
    m_c = s->m_c;
    m_d = s->m_d;
    m_e = s->m_e;
    return this;
}

// FUNCTION: SpinTires.exe 0x0076a7e0 ?copy_76a7e0@Rec30@exe_ab@@QAEPAU12@PBU12@@Z
Rec30* Rec30::copy_76a7e0(const Rec30* s) {
    m_blk[0] = s->m_blk[0];
    m_blk[1] = s->m_blk[1];
    m_blk[2] = s->m_blk[2];
    return this;
}


// FUNCTION: SpinTires.exe 0x00760d50 ?set_760d50@Dst50@exe_ab@@QAEXPBUSrcD50@2@@Z
void Dst50::set_760d50(const SrcD50* s) {
    m_f = s->m_f;
    m_a[0] = s->m_a[0];
    m_a[1] = s->m_a[1];
    m_a[2] = s->m_a[2];
    m_b = s->m_b;
}



// FUNCTION: SpinTires.exe 0x0077f340 ?set_77f340@VecStore@exe_ab@@QAEXM@Z
void VecStore::set_77f340(float x) {
    float v = (float)(x * *(double*) 0x00c56d70);
    m_a.set(v);
    float w = (float)(x * *(double*) 0x00c56d68);
    m_b.set(w);
}


// Residue: target `mov dx, [esp+0x8]` vs base `mov eax, ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x0077b710 ?init_77b710@Rec8@exe_ab@@QAEPAU12@EG@Z
Rec8* Rec8::init_77b710(u8 a, u16 b) {
    m_0 = a;
    m_1 = 4;
    m_2 = 2;
    m_6 = 0xFFFF;
    m_4 = b;
    m_10 = 0;
    m_18 = 0;
    m_2 = 1;
    m_14 = 0;
    return this;
}

// Residue: target `mov byte ptr [eax], 0x1` vs base `mov ecx, 0x50` (register/schedule).
// FUNCTION: SpinTires.exe 0x0077b750 ?init_77b750@Rec8@exe_ab@@QAEPAU12@I@Z
Rec8* Rec8::init_77b750(u32 p) {
    m_0 = 1;
    m_1 = 4;
    m_2 = 2;
    m_4 = 0x50;
    m_10 = 0;
    m_18 = 0;
    m_30 = 0;
    m_6 = 0xFFFF;
    m_2 = 1;
    m_14 = p;
    return this;
}

// Residue: target `mov byte ptr [eax+0x1], 0x4` vs base `mov ecx, 0xffff` (register/schedule).
// FUNCTION: SpinTires.exe 0x0077b790 ?init_77b790@Rec8@exe_ab@@QAEPAU12@IPBU12@@Z
Rec8* Rec8::init_77b790(u32 p, const Rec8* s) {
    m_1 = 4;
    m_2 = 2;
    m_6 = 0xFFFF;
    m_10 = 0;
    m_18 = 0;
    m_30 = 0;
    m_14 = p;
    m_2 = 1;
    m_0 = 4;
    m_4 = 0x60;
    m_1c = s->m_1c;
    return this;
}


// Residue: target `<nop>` vs base `mov ecx, [ecx]` (register/schedule).
// FUNCTION: SpinTires.exe 0x007752c0 ?erase_7752c0@Vec112b@exe_ab@@QAEXH@Z
void Vec112b::erase_7752c0(int i) {
    m_count--;
    if (m_count != i) {
        Elem8* d = (Elem8*)&m_data[i];
        Elem8* s = (Elem8*)&m_data[m_count];
        for (int k = 0; k < 0x0e; k++) {
            d[k] = s[k];
        }
    }
}


// Residue: target `<nop>` vs base `mov edx, 0x30` (register/schedule).
// FUNCTION: SpinTires.exe 0x00779770 ?init_779770@Rec10@exe_ab@@QAEPAU12@I@Z
Rec10* Rec10::init_779770(u32 p) {
    m_0 = 0;
    m_1 = 0;
    m_2 = 2;
    m_4 = 0x30;
    m_6 = 0xFFFF;
    m_14 = 0;
    m_18 = 0;
    m_10 = 0;
    m_20 = p;
    return this;
}

// ---------------------------------------------------------------------------
// Empty functions: a lone `ret` (95 sites).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00762460 ?empty_762460@exe_ab@@YAXXZ
void empty_762460() {}

// FUNCTION: SpinTires.exe 0x00762470 ?empty_762470@exe_ab@@YAXXZ
void empty_762470() {}

// FUNCTION: SpinTires.exe 0x00762480 ?empty_762480@exe_ab@@YAXXZ
void empty_762480() {}

// FUNCTION: SpinTires.exe 0x00762490 ?empty_762490@exe_ab@@YAXXZ
void empty_762490() {}

// FUNCTION: SpinTires.exe 0x007624a0 ?empty_7624a0@exe_ab@@YAXXZ
void empty_7624a0() {}

// FUNCTION: SpinTires.exe 0x007624e0 ?empty_7624e0@exe_ab@@YAXXZ
void empty_7624e0() {}

// FUNCTION: SpinTires.exe 0x007624f0 ?empty_7624f0@exe_ab@@YAXXZ
void empty_7624f0() {}

// FUNCTION: SpinTires.exe 0x007637c0 ?empty_7637c0@exe_ab@@YAXXZ
void empty_7637c0() {}

// FUNCTION: SpinTires.exe 0x00763800 ?empty_763800@exe_ab@@YAXXZ
void empty_763800() {}

// FUNCTION: SpinTires.exe 0x00763820 ?empty_763820@exe_ab@@YAXXZ
void empty_763820() {}

// FUNCTION: SpinTires.exe 0x00763840 ?empty_763840@exe_ab@@YAXXZ
void empty_763840() {}

// FUNCTION: SpinTires.exe 0x00763860 ?empty_763860@exe_ab@@YAXXZ
void empty_763860() {}

// FUNCTION: SpinTires.exe 0x007638a0 ?empty_7638a0@exe_ab@@YAXXZ
void empty_7638a0() {}

// FUNCTION: SpinTires.exe 0x007638e0 ?empty_7638e0@exe_ab@@YAXXZ
void empty_7638e0() {}

// FUNCTION: SpinTires.exe 0x00763920 ?empty_763920@exe_ab@@YAXXZ
void empty_763920() {}

// FUNCTION: SpinTires.exe 0x007639b0 ?empty_7639b0@exe_ab@@YAXXZ
void empty_7639b0() {}

// FUNCTION: SpinTires.exe 0x007639f0 ?empty_7639f0@exe_ab@@YAXXZ
void empty_7639f0() {}

// FUNCTION: SpinTires.exe 0x00763a30 ?empty_763a30@exe_ab@@YAXXZ
void empty_763a30() {}

// FUNCTION: SpinTires.exe 0x00763a70 ?empty_763a70@exe_ab@@YAXXZ
void empty_763a70() {}

// FUNCTION: SpinTires.exe 0x00763ab0 ?empty_763ab0@exe_ab@@YAXXZ
void empty_763ab0() {}

// FUNCTION: SpinTires.exe 0x00763af0 ?empty_763af0@exe_ab@@YAXXZ
void empty_763af0() {}

// FUNCTION: SpinTires.exe 0x00763b30 ?empty_763b30@exe_ab@@YAXXZ
void empty_763b30() {}

// FUNCTION: SpinTires.exe 0x00763bd0 ?empty_763bd0@exe_ab@@YAXXZ
void empty_763bd0() {}

// FUNCTION: SpinTires.exe 0x00763c50 ?empty_763c50@exe_ab@@YAXXZ
void empty_763c50() {}

// FUNCTION: SpinTires.exe 0x00763c90 ?empty_763c90@exe_ab@@YAXXZ
void empty_763c90() {}

// FUNCTION: SpinTires.exe 0x00763cd0 ?empty_763cd0@exe_ab@@YAXXZ
void empty_763cd0() {}

// FUNCTION: SpinTires.exe 0x00763e00 ?empty_763e00@exe_ab@@YAXXZ
void empty_763e00() {}

// FUNCTION: SpinTires.exe 0x00763f50 ?empty_763f50@exe_ab@@YAXXZ
void empty_763f50() {}

// FUNCTION: SpinTires.exe 0x00763fa0 ?empty_763fa0@exe_ab@@YAXXZ
void empty_763fa0() {}

// FUNCTION: SpinTires.exe 0x00763ff0 ?empty_763ff0@exe_ab@@YAXXZ
void empty_763ff0() {}

// FUNCTION: SpinTires.exe 0x00764010 ?empty_764010@exe_ab@@YAXXZ
void empty_764010() {}

// FUNCTION: SpinTires.exe 0x00764210 ?empty_764210@exe_ab@@YAXXZ
void empty_764210() {}

// FUNCTION: SpinTires.exe 0x007643b0 ?empty_7643b0@exe_ab@@YAXXZ
void empty_7643b0() {}

// FUNCTION: SpinTires.exe 0x007644a0 ?empty_7644a0@exe_ab@@YAXXZ
void empty_7644a0() {}

// FUNCTION: SpinTires.exe 0x00764590 ?empty_764590@exe_ab@@YAXXZ
void empty_764590() {}

// FUNCTION: SpinTires.exe 0x007645a0 ?empty_7645a0@exe_ab@@YAXXZ
void empty_7645a0() {}

// FUNCTION: SpinTires.exe 0x007645d0 ?empty_7645d0@exe_ab@@YAXXZ
void empty_7645d0() {}

// FUNCTION: SpinTires.exe 0x00764600 ?empty_764600@exe_ab@@YAXXZ
void empty_764600() {}

// FUNCTION: SpinTires.exe 0x00764630 ?empty_764630@exe_ab@@YAXXZ
void empty_764630() {}

// FUNCTION: SpinTires.exe 0x007646a0 ?empty_7646a0@exe_ab@@YAXXZ
void empty_7646a0() {}

// FUNCTION: SpinTires.exe 0x007646d0 ?empty_7646d0@exe_ab@@YAXXZ
void empty_7646d0() {}

// FUNCTION: SpinTires.exe 0x00764700 ?empty_764700@exe_ab@@YAXXZ
void empty_764700() {}

// FUNCTION: SpinTires.exe 0x00764730 ?empty_764730@exe_ab@@YAXXZ
void empty_764730() {}

// FUNCTION: SpinTires.exe 0x00764780 ?empty_764780@exe_ab@@YAXXZ
void empty_764780() {}

// FUNCTION: SpinTires.exe 0x007647b0 ?empty_7647b0@exe_ab@@YAXXZ
void empty_7647b0() {}

// FUNCTION: SpinTires.exe 0x007647e0 ?empty_7647e0@exe_ab@@YAXXZ
void empty_7647e0() {}

// FUNCTION: SpinTires.exe 0x00764810 ?empty_764810@exe_ab@@YAXXZ
void empty_764810() {}

// FUNCTION: SpinTires.exe 0x00764840 ?empty_764840@exe_ab@@YAXXZ
void empty_764840() {}

// FUNCTION: SpinTires.exe 0x00764890 ?empty_764890@exe_ab@@YAXXZ
void empty_764890() {}

// FUNCTION: SpinTires.exe 0x00764e20 ?empty_764e20@exe_ab@@YAXXZ
void empty_764e20() {}

// FUNCTION: SpinTires.exe 0x00764e30 ?empty_764e30@exe_ab@@YAXXZ
void empty_764e30() {}

// FUNCTION: SpinTires.exe 0x00764e60 ?empty_764e60@exe_ab@@YAXXZ
void empty_764e60() {}

// FUNCTION: SpinTires.exe 0x00764e90 ?empty_764e90@exe_ab@@YAXXZ
void empty_764e90() {}

// FUNCTION: SpinTires.exe 0x00764ec0 ?empty_764ec0@exe_ab@@YAXXZ
void empty_764ec0() {}

// FUNCTION: SpinTires.exe 0x00764ef0 ?empty_764ef0@exe_ab@@YAXXZ
void empty_764ef0() {}

// FUNCTION: SpinTires.exe 0x00764f00 ?empty_764f00@exe_ab@@YAXXZ
void empty_764f00() {}

// FUNCTION: SpinTires.exe 0x00765060 ?empty_765060@exe_ab@@YAXXZ
void empty_765060() {}

// FUNCTION: SpinTires.exe 0x00765070 ?empty_765070@exe_ab@@YAXXZ
void empty_765070() {}

// FUNCTION: SpinTires.exe 0x00765080 ?empty_765080@exe_ab@@YAXXZ
void empty_765080() {}

// FUNCTION: SpinTires.exe 0x00765090 ?empty_765090@exe_ab@@YAXXZ
void empty_765090() {}

// FUNCTION: SpinTires.exe 0x007650a0 ?empty_7650a0@exe_ab@@YAXXZ
void empty_7650a0() {}

// FUNCTION: SpinTires.exe 0x007650b0 ?empty_7650b0@exe_ab@@YAXXZ
void empty_7650b0() {}

// FUNCTION: SpinTires.exe 0x007650c0 ?empty_7650c0@exe_ab@@YAXXZ
void empty_7650c0() {}

// FUNCTION: SpinTires.exe 0x00767850 ?empty_767850@exe_ab@@YAXXZ
void empty_767850() {}

// FUNCTION: SpinTires.exe 0x00767860 ?empty_767860@exe_ab@@YAXXZ
void empty_767860() {}

// FUNCTION: SpinTires.exe 0x00767870 ?empty_767870@exe_ab@@YAXXZ
void empty_767870() {}

// FUNCTION: SpinTires.exe 0x00767c80 ?empty_767c80@exe_ab@@YAXXZ
void empty_767c80() {}

// FUNCTION: SpinTires.exe 0x0076f520 ?empty_76f520@exe_ab@@YAXXZ
void empty_76f520() {}

// FUNCTION: SpinTires.exe 0x0076f540 ?empty_76f540@exe_ab@@YAXXZ
void empty_76f540() {}

// FUNCTION: SpinTires.exe 0x007743f0 ?empty_7743f0@exe_ab@@YAXXZ
void empty_7743f0() {}

// FUNCTION: SpinTires.exe 0x00774730 ?empty_774730@exe_ab@@YAXXZ
void empty_774730() {}

// FUNCTION: SpinTires.exe 0x00774800 ?empty_774800@exe_ab@@YAXXZ
void empty_774800() {}

// FUNCTION: SpinTires.exe 0x00774980 ?empty_774980@exe_ab@@YAXXZ
void empty_774980() {}

// FUNCTION: SpinTires.exe 0x00774990 ?empty_774990@exe_ab@@YAXXZ
void empty_774990() {}

// FUNCTION: SpinTires.exe 0x007749a0 ?empty_7749a0@exe_ab@@YAXXZ
void empty_7749a0() {}

// FUNCTION: SpinTires.exe 0x007749c0 ?empty_7749c0@exe_ab@@YAXXZ
void empty_7749c0() {}

// FUNCTION: SpinTires.exe 0x007749f0 ?empty_7749f0@exe_ab@@YAXXZ
void empty_7749f0() {}

// FUNCTION: SpinTires.exe 0x00774c00 ?empty_774c00@exe_ab@@YAXXZ
void empty_774c00() {}

// FUNCTION: SpinTires.exe 0x00774c20 ?empty_774c20@exe_ab@@YAXXZ
void empty_774c20() {}

// FUNCTION: SpinTires.exe 0x00774cc0 ?empty_774cc0@exe_ab@@YAXXZ
void empty_774cc0() {}

// FUNCTION: SpinTires.exe 0x00774cd0 ?empty_774cd0@exe_ab@@YAXXZ
void empty_774cd0() {}

// FUNCTION: SpinTires.exe 0x00774ce0 ?empty_774ce0@exe_ab@@YAXXZ
void empty_774ce0() {}

// FUNCTION: SpinTires.exe 0x00776510 ?empty_776510@exe_ab@@YAXXZ
void empty_776510() {}

// FUNCTION: SpinTires.exe 0x00776520 ?empty_776520@exe_ab@@YAXXZ
void empty_776520() {}

// FUNCTION: SpinTires.exe 0x007791b0 ?empty_7791b0@exe_ab@@YAXXZ
void empty_7791b0() {}

// FUNCTION: SpinTires.exe 0x00779240 ?empty_779240@exe_ab@@YAXXZ
void empty_779240() {}

// FUNCTION: SpinTires.exe 0x007792d0 ?empty_7792d0@exe_ab@@YAXXZ
void empty_7792d0() {}

// FUNCTION: SpinTires.exe 0x007793d0 ?empty_7793d0@exe_ab@@YAXXZ
void empty_7793d0() {}

// FUNCTION: SpinTires.exe 0x00779620 ?empty_779620@exe_ab@@YAXXZ
void empty_779620() {}

// FUNCTION: SpinTires.exe 0x007796b0 ?empty_7796b0@exe_ab@@YAXXZ
void empty_7796b0() {}

// FUNCTION: SpinTires.exe 0x007796c0 ?empty_7796c0@exe_ab@@YAXXZ
void empty_7796c0() {}

// FUNCTION: SpinTires.exe 0x0077b470 ?empty_77b470@exe_ab@@YAXXZ
void empty_77b470() {}

// FUNCTION: SpinTires.exe 0x0077b4b0 ?empty_77b4b0@exe_ab@@YAXXZ
void empty_77b4b0() {}

// FUNCTION: SpinTires.exe 0x0077bac0 ?empty_77bac0@exe_ab@@YAXXZ
void empty_77bac0() {}

// FUNCTION: SpinTires.exe 0x0077c840 ?empty_77c840@exe_ab@@YAXXZ
void empty_77c840() {}

// ---------------------------------------------------------------------------
// Second-argument return: `mov eax, [esp+8]`.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00763360 ?second_763360@exe_ab@@YAHHH@Z
int second_763360(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763370 ?second_763370@exe_ab@@YAHHH@Z
int second_763370(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763380 ?second_763380@exe_ab@@YAHHH@Z
int second_763380(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763390 ?second_763390@exe_ab@@YAHHH@Z
int second_763390(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007633a0 ?second_7633a0@exe_ab@@YAHHH@Z
int second_7633a0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007633b0 ?second_7633b0@exe_ab@@YAHHH@Z
int second_7633b0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007633c0 ?second_7633c0@exe_ab@@YAHHH@Z
int second_7633c0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007633d0 ?second_7633d0@exe_ab@@YAHHH@Z
int second_7633d0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007633e0 ?second_7633e0@exe_ab@@YAHHH@Z
int second_7633e0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007633f0 ?second_7633f0@exe_ab@@YAHHH@Z
int second_7633f0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763400 ?second_763400@exe_ab@@YAHHH@Z
int second_763400(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763410 ?second_763410@exe_ab@@YAHHH@Z
int second_763410(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763420 ?second_763420@exe_ab@@YAHHH@Z
int second_763420(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763450 ?second_763450@exe_ab@@YAHHH@Z
int second_763450(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763460 ?second_763460@exe_ab@@YAHHH@Z
int second_763460(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763470 ?second_763470@exe_ab@@YAHHH@Z
int second_763470(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763480 ?second_763480@exe_ab@@YAHHH@Z
int second_763480(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763490 ?second_763490@exe_ab@@YAHHH@Z
int second_763490(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007634a0 ?second_7634a0@exe_ab@@YAHHH@Z
int second_7634a0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007634b0 ?second_7634b0@exe_ab@@YAHHH@Z
int second_7634b0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007634c0 ?second_7634c0@exe_ab@@YAHHH@Z
int second_7634c0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007634d0 ?second_7634d0@exe_ab@@YAHHH@Z
int second_7634d0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007634e0 ?second_7634e0@exe_ab@@YAHHH@Z
int second_7634e0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763510 ?second_763510@exe_ab@@YAHHH@Z
int second_763510(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763520 ?second_763520@exe_ab@@YAHHH@Z
int second_763520(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763530 ?second_763530@exe_ab@@YAHHH@Z
int second_763530(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763540 ?second_763540@exe_ab@@YAHHH@Z
int second_763540(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763550 ?second_763550@exe_ab@@YAHHH@Z
int second_763550(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763560 ?second_763560@exe_ab@@YAHHH@Z
int second_763560(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763570 ?second_763570@exe_ab@@YAHHH@Z
int second_763570(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763580 ?second_763580@exe_ab@@YAHHH@Z
int second_763580(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763590 ?second_763590@exe_ab@@YAHHH@Z
int second_763590(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007635a0 ?second_7635a0@exe_ab@@YAHHH@Z
int second_7635a0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007635b0 ?second_7635b0@exe_ab@@YAHHH@Z
int second_7635b0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007635c0 ?second_7635c0@exe_ab@@YAHHH@Z
int second_7635c0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007635f0 ?second_7635f0@exe_ab@@YAHHH@Z
int second_7635f0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763600 ?second_763600@exe_ab@@YAHHH@Z
int second_763600(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763610 ?second_763610@exe_ab@@YAHHH@Z
int second_763610(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763620 ?second_763620@exe_ab@@YAHHH@Z
int second_763620(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763630 ?second_763630@exe_ab@@YAHHH@Z
int second_763630(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763640 ?second_763640@exe_ab@@YAHHH@Z
int second_763640(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763670 ?second_763670@exe_ab@@YAHHH@Z
int second_763670(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763680 ?second_763680@exe_ab@@YAHHH@Z
int second_763680(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763690 ?second_763690@exe_ab@@YAHHH@Z
int second_763690(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007636a0 ?second_7636a0@exe_ab@@YAHHH@Z
int second_7636a0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007636b0 ?second_7636b0@exe_ab@@YAHHH@Z
int second_7636b0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007636c0 ?second_7636c0@exe_ab@@YAHHH@Z
int second_7636c0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007636d0 ?second_7636d0@exe_ab@@YAHHH@Z
int second_7636d0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x007636f0 ?second_7636f0@exe_ab@@YAHHH@Z
int second_7636f0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763700 ?second_763700@exe_ab@@YAHHH@Z
int second_763700(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763710 ?second_763710@exe_ab@@YAHHH@Z
int second_763710(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763740 ?second_763740@exe_ab@@YAHHH@Z
int second_763740(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00763750 ?second_763750@exe_ab@@YAHHH@Z
int second_763750(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00764ce0 ?second_764ce0@exe_ab@@YAHHH@Z
int second_764ce0(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00764d00 ?second_764d00@exe_ab@@YAHHH@Z
int second_764d00(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00765100 ?second_765100@exe_ab@@YAHHH@Z
int second_765100(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00765110 ?second_765110@exe_ab@@YAHHH@Z
int second_765110(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00765120 ?second_765120@exe_ab@@YAHHH@Z
int second_765120(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00765130 ?second_765130@exe_ab@@YAHHH@Z
int second_765130(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00776540 ?second_776540@exe_ab@@YAHHH@Z
int second_776540(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00776550 ?second_776550@exe_ab@@YAHHH@Z
int second_776550(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00776560 ?second_776560@exe_ab@@YAHHH@Z
int second_776560(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00776570 ?second_776570@exe_ab@@YAHHH@Z
int second_776570(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00779090 ?second_779090@exe_ab@@YAHHH@Z
int second_779090(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00779110 ?second_779110@exe_ab@@YAHHH@Z
int second_779110(int a, int b) {
    (void) a;
    return b;
}

// FUNCTION: SpinTires.exe 0x0077bab0 ?second_77bab0@exe_ab@@YAHHH@Z
int second_77bab0(int a, int b) {
    (void) a;
    return b;
}

// ---------------------------------------------------------------------------
// Return `this`: a lone `mov eax, ecx` (42 sites).
// ---------------------------------------------------------------------------

struct SelfRet {
    SelfRet* self_760b40();
    SelfRet* self_760b50();
    SelfRet* self_760b60();
    SelfRet* self_764d60();
    SelfRet* self_764d70();
    SelfRet* self_764d80();
    SelfRet* self_764d90();
    SelfRet* self_765140();
    SelfRet* self_765150();
    SelfRet* self_767bf0();
    SelfRet* self_7693d0();
    SelfRet* self_769670();
    SelfRet* self_769a20();
    SelfRet* self_76ef10();
    SelfRet* self_774640();
    SelfRet* self_774970();
    SelfRet* self_775680();
    SelfRet* self_7790e0();
    SelfRet* self_779120();
    SelfRet* self_779390();
    SelfRet* self_7793a0();
    SelfRet* self_7793b0();
    SelfRet* self_779e30();
    SelfRet* self_779e40();
    SelfRet* self_779e50();
    SelfRet* self_77b420();
    SelfRet* self_77c820();
    SelfRet* self_77c830();
    SelfRet* self_77c850();
    SelfRet* self_77c860();
    SelfRet* self_77c880();
    SelfRet* self_77c8d0();
    SelfRet* self_77cbd0();
    SelfRet* self_77cbe0();
    SelfRet* self_77cc90();
    SelfRet* self_77cca0();
    SelfRet* self_77ccb0();
    SelfRet* self_77ccc0();
    SelfRet* self_77d010();
    SelfRet* self_77f3e0();
    SelfRet* self_77f400();
    SelfRet* self_77f470();
};

// FUNCTION: SpinTires.exe 0x00760b40 ?self_760b40@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_760b40() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00760b50 ?self_760b50@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_760b50() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00760b60 ?self_760b60@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_760b60() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00764d60 ?self_764d60@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_764d60() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00764d70 ?self_764d70@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_764d70() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00764d80 ?self_764d80@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_764d80() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00764d90 ?self_764d90@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_764d90() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00765140 ?self_765140@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_765140() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00765150 ?self_765150@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_765150() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00767bf0 ?self_767bf0@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_767bf0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x007693d0 ?self_7693d0@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_7693d0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00769670 ?self_769670@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_769670() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00769a20 ?self_769a20@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_769a20() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0076ef10 ?self_76ef10@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_76ef10() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00774640 ?self_774640@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_774640() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00774970 ?self_774970@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_774970() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00775680 ?self_775680@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_775680() {
    return this;
}

// FUNCTION: SpinTires.exe 0x007790e0 ?self_7790e0@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_7790e0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00779120 ?self_779120@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_779120() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00779390 ?self_779390@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_779390() {
    return this;
}

// FUNCTION: SpinTires.exe 0x007793a0 ?self_7793a0@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_7793a0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x007793b0 ?self_7793b0@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_7793b0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00779e30 ?self_779e30@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_779e30() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00779e40 ?self_779e40@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_779e40() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00779e50 ?self_779e50@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_779e50() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077b420 ?self_77b420@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77b420() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077c820 ?self_77c820@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77c820() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077c830 ?self_77c830@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77c830() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077c850 ?self_77c850@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77c850() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077c860 ?self_77c860@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77c860() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077c880 ?self_77c880@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77c880() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077c8d0 ?self_77c8d0@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77c8d0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077cbd0 ?self_77cbd0@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77cbd0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077cbe0 ?self_77cbe0@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77cbe0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077cc90 ?self_77cc90@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77cc90() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077cca0 ?self_77cca0@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77cca0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077ccb0 ?self_77ccb0@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77ccb0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077ccc0 ?self_77ccc0@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77ccc0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077d010 ?self_77d010@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77d010() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077f3e0 ?self_77f3e0@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77f3e0() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077f400 ?self_77f400@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77f400() {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077f470 ?self_77f470@SelfRet@exe_ab@@QAEPAU12@XZ

SelfRet* SelfRet::self_77f470() {
    return this;
}

// ---------------------------------------------------------------------------
// First-word getter: `mov eax, [ecx]` (29 sites).
// ---------------------------------------------------------------------------

struct Word0 {
    int m_0;

    int get_762500() const;
    int get_762930() const;
    int get_76a5e0() const;
    int get_76a5f0() const;
    int get_7747d0() const;
    int get_774880() const;
    int get_774950() const;
    int get_774960() const;
    int get_775410() const;
    int get_779160() const;
    int get_7791e0() const;
    int get_7792a0() const;
    int get_779310() const;
    int get_779320() const;
    int get_779340() const;
    int get_779350() const;
    int get_779370() const;
    int get_779380() const;
    int get_779de0() const;
    int get_779df0() const;
    int get_77b430() const;
    int get_77b440() const;
    int get_77b490() const;
    int get_77b510() const;
    int get_77c8a0() const;
    int get_77c8b0() const;
    int get_77c8c0() const;
    int get_77c910() const;
    int get_77ed30() const;
};

// FUNCTION: SpinTires.exe 0x00762500 ?get_762500@Word0@exe_ab@@QBEHXZ

int Word0::get_762500() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00762930 ?get_762930@Word0@exe_ab@@QBEHXZ

int Word0::get_762930() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x0076a5e0 ?get_76a5e0@Word0@exe_ab@@QBEHXZ

int Word0::get_76a5e0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x0076a5f0 ?get_76a5f0@Word0@exe_ab@@QBEHXZ

int Word0::get_76a5f0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x007747d0 ?get_7747d0@Word0@exe_ab@@QBEHXZ

int Word0::get_7747d0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00774880 ?get_774880@Word0@exe_ab@@QBEHXZ

int Word0::get_774880() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00774950 ?get_774950@Word0@exe_ab@@QBEHXZ

int Word0::get_774950() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00774960 ?get_774960@Word0@exe_ab@@QBEHXZ

int Word0::get_774960() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00775410 ?get_775410@Word0@exe_ab@@QBEHXZ

int Word0::get_775410() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00779160 ?get_779160@Word0@exe_ab@@QBEHXZ

int Word0::get_779160() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x007791e0 ?get_7791e0@Word0@exe_ab@@QBEHXZ

int Word0::get_7791e0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x007792a0 ?get_7792a0@Word0@exe_ab@@QBEHXZ

int Word0::get_7792a0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00779310 ?get_779310@Word0@exe_ab@@QBEHXZ

int Word0::get_779310() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00779320 ?get_779320@Word0@exe_ab@@QBEHXZ

int Word0::get_779320() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00779340 ?get_779340@Word0@exe_ab@@QBEHXZ

int Word0::get_779340() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00779350 ?get_779350@Word0@exe_ab@@QBEHXZ

int Word0::get_779350() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00779370 ?get_779370@Word0@exe_ab@@QBEHXZ

int Word0::get_779370() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00779380 ?get_779380@Word0@exe_ab@@QBEHXZ

int Word0::get_779380() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00779de0 ?get_779de0@Word0@exe_ab@@QBEHXZ

int Word0::get_779de0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x00779df0 ?get_779df0@Word0@exe_ab@@QBEHXZ

int Word0::get_779df0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x0077b430 ?get_77b430@Word0@exe_ab@@QBEHXZ

int Word0::get_77b430() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x0077b440 ?get_77b440@Word0@exe_ab@@QBEHXZ

int Word0::get_77b440() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x0077b490 ?get_77b490@Word0@exe_ab@@QBEHXZ

int Word0::get_77b490() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x0077b510 ?get_77b510@Word0@exe_ab@@QBEHXZ

int Word0::get_77b510() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x0077c8a0 ?get_77c8a0@Word0@exe_ab@@QBEHXZ

int Word0::get_77c8a0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x0077c8b0 ?get_77c8b0@Word0@exe_ab@@QBEHXZ

int Word0::get_77c8b0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x0077c8c0 ?get_77c8c0@Word0@exe_ab@@QBEHXZ

int Word0::get_77c8c0() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x0077c910 ?get_77c910@Word0@exe_ab@@QBEHXZ

int Word0::get_77c910() const {
    return m_0;
}

// FUNCTION: SpinTires.exe 0x0077ed30 ?get_77ed30@Word0@exe_ab@@QBEHXZ

int Word0::get_77ed30() const {
    return m_0;
}

// ---------------------------------------------------------------------------
// Second-word getter: `mov eax, [ecx+4]` (17 sites).
// ---------------------------------------------------------------------------

struct Word4 {
    int m_0;
    int m_4;

    int get_76a580() const;
    int get_76a6a0() const;
    int get_76ef40() const;
    int get_76ef50() const;
    int get_76ef60() const;
    int get_76ef70() const;
    int get_76ef80() const;
    int get_774750() const;
    int get_774820() const;
    int get_7748c0() const;
    int get_7764f0() const;
    int get_779170() const;
    int get_7791d0() const;
    int get_779290() const;
    int get_7792f0() const;
    int get_77b480() const;
    int get_77c950() const;
};

// FUNCTION: SpinTires.exe 0x0076a580 ?get_76a580@Word4@exe_ab@@QBEHXZ

int Word4::get_76a580() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x0076a6a0 ?get_76a6a0@Word4@exe_ab@@QBEHXZ

int Word4::get_76a6a0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x0076ef40 ?get_76ef40@Word4@exe_ab@@QBEHXZ

int Word4::get_76ef40() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x0076ef50 ?get_76ef50@Word4@exe_ab@@QBEHXZ

int Word4::get_76ef50() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x0076ef60 ?get_76ef60@Word4@exe_ab@@QBEHXZ

int Word4::get_76ef60() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x0076ef70 ?get_76ef70@Word4@exe_ab@@QBEHXZ

int Word4::get_76ef70() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x0076ef80 ?get_76ef80@Word4@exe_ab@@QBEHXZ

int Word4::get_76ef80() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x00774750 ?get_774750@Word4@exe_ab@@QBEHXZ

int Word4::get_774750() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x00774820 ?get_774820@Word4@exe_ab@@QBEHXZ

int Word4::get_774820() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x007748c0 ?get_7748c0@Word4@exe_ab@@QBEHXZ

int Word4::get_7748c0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x007764f0 ?get_7764f0@Word4@exe_ab@@QBEHXZ

int Word4::get_7764f0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x00779170 ?get_779170@Word4@exe_ab@@QBEHXZ

int Word4::get_779170() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x007791d0 ?get_7791d0@Word4@exe_ab@@QBEHXZ

int Word4::get_7791d0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x00779290 ?get_779290@Word4@exe_ab@@QBEHXZ

int Word4::get_779290() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x007792f0 ?get_7792f0@Word4@exe_ab@@QBEHXZ

int Word4::get_7792f0() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x0077b480 ?get_77b480@Word4@exe_ab@@QBEHXZ

int Word4::get_77b480() const {
    return m_4;
}

// FUNCTION: SpinTires.exe 0x0077c950 ?get_77c950@Word4@exe_ab@@QBEHXZ

int Word4::get_77c950() const {
    return m_4;
}

// ---------------------------------------------------------------------------
// Word at +0x0C getter (3 sites).
// ---------------------------------------------------------------------------

struct WordC {
    int m_0;
    int m_4;
    int m_8;
    int m_c;

    int get_769220() const;
    int get_769230() const;
    int get_776530() const;
};

// FUNCTION: SpinTires.exe 0x00769220 ?get_769220@WordC@exe_ab@@QBEHXZ

int WordC::get_769220() const {
    return m_c;
}

// FUNCTION: SpinTires.exe 0x00769230 ?get_769230@WordC@exe_ab@@QBEHXZ

int WordC::get_769230() const {
    return m_c;
}

// FUNCTION: SpinTires.exe 0x00776530 ?get_776530@WordC@exe_ab@@QBEHXZ

int WordC::get_776530() const {
    return m_c;
}

// ---------------------------------------------------------------------------
// Signed-byte getter: `movsx eax, byte ptr [ecx]` (5 sites).
// ---------------------------------------------------------------------------

struct Char0 {
    signed char m_c;

    int get_7623f0() const;
    int get_762420() const;
    int get_762430() const;
    int get_762630() const;
    int get_762920() const;
};

// FUNCTION: SpinTires.exe 0x007623f0 ?get_7623f0@Char0@exe_ab@@QBEHXZ

int Char0::get_7623f0() const {
    return m_c;
}

// FUNCTION: SpinTires.exe 0x00762420 ?get_762420@Char0@exe_ab@@QBEHXZ

int Char0::get_762420() const {
    return m_c;
}

// FUNCTION: SpinTires.exe 0x00762430 ?get_762430@Char0@exe_ab@@QBEHXZ

int Char0::get_762430() const {
    return m_c;
}

// FUNCTION: SpinTires.exe 0x00762630 ?get_762630@Char0@exe_ab@@QBEHXZ

int Char0::get_762630() const {
    return m_c;
}

// FUNCTION: SpinTires.exe 0x00762920 ?get_762920@Char0@exe_ab@@QBEHXZ

int Char0::get_762920() const {
    return m_c;
}

// ---------------------------------------------------------------------------
// Constant zero: `xor eax, eax` (4 sites).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00760ac0 ?zero_760ac0@exe_ab@@YAHXZ

int zero_760ac0() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00766a50 ?zero_766a50@exe_ab@@YAHXZ

int zero_766a50() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00769730 ?zero_769730@exe_ab@@YAHXZ

int zero_769730() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00769a50 ?zero_769a50@exe_ab@@YAHXZ

int zero_769a50() {
    return 0;
}

// ---------------------------------------------------------------------------
// Empty one-argument member: `ret 4` (14 sites).
// ---------------------------------------------------------------------------

struct EmptyArg {
    void ret4_765700(int);
    void ret4_765730(int);
    void ret4_765740(int);
    void ret4_765750(int);
    void ret4_767d70(int);
    void ret4_767d80(int);
    void ret4_76c3f0(int);
    void ret4_76f550(int);
    void ret4_776950(int);
    void ret4_77a720(int);
    void ret4_77a750(int);
    void ret4_77a760(int);
    void ret4_77a770(int);
    void ret4_77a830(int);
};

// FUNCTION: SpinTires.exe 0x00765700 ?ret4_765700@EmptyArg@exe_ab@@QAEXH@Z

void EmptyArg::ret4_765700(int) {}

// FUNCTION: SpinTires.exe 0x00765730 ?ret4_765730@EmptyArg@exe_ab@@QAEXH@Z

void EmptyArg::ret4_765730(int) {}

// FUNCTION: SpinTires.exe 0x00765740 ?ret4_765740@EmptyArg@exe_ab@@QAEXH@Z

void EmptyArg::ret4_765740(int) {}

// FUNCTION: SpinTires.exe 0x00765750 ?ret4_765750@EmptyArg@exe_ab@@QAEXH@Z

void EmptyArg::ret4_765750(int) {}

// FUNCTION: SpinTires.exe 0x00767d70 ?ret4_767d70@EmptyArg@exe_ab@@QAEXH@Z

void EmptyArg::ret4_767d70(int) {}

// FUNCTION: SpinTires.exe 0x00767d80 ?ret4_767d80@EmptyArg@exe_ab@@QAEXH@Z

void EmptyArg::ret4_767d80(int) {}

// FUNCTION: SpinTires.exe 0x0076c3f0 ?ret4_76c3f0@EmptyArg@exe_ab@@QAEXH@Z

void EmptyArg::ret4_76c3f0(int) {}

// FUNCTION: SpinTires.exe 0x0076f550 ?ret4_76f550@EmptyArg@exe_ab@@QAEXH@Z

void EmptyArg::ret4_76f550(int) {}

// FUNCTION: SpinTires.exe 0x00776950 ?ret4_776950@EmptyArg@exe_ab@@QAEXH@Z

void EmptyArg::ret4_776950(int) {}

// FUNCTION: SpinTires.exe 0x0077a720 ?ret4_77a720@EmptyArg@exe_ab@@QAEXH@Z

void EmptyArg::ret4_77a720(int) {}

// FUNCTION: SpinTires.exe 0x0077a750 ?ret4_77a750@EmptyArg@exe_ab@@QAEXH@Z

void EmptyArg::ret4_77a750(int) {}

// FUNCTION: SpinTires.exe 0x0077a760 ?ret4_77a760@EmptyArg@exe_ab@@QAEXH@Z

void EmptyArg::ret4_77a760(int) {}

// FUNCTION: SpinTires.exe 0x0077a770 ?ret4_77a770@EmptyArg@exe_ab@@QAEXH@Z

void EmptyArg::ret4_77a770(int) {}

// FUNCTION: SpinTires.exe 0x0077a830 ?ret4_77a830@EmptyArg@exe_ab@@QAEXH@Z

void EmptyArg::ret4_77a830(int) {}

// ---------------------------------------------------------------------------
// Return `this` with one stack argument: `mov eax, ecx; ret 4` (28 sites).
// ---------------------------------------------------------------------------

struct SelfArg {
    SelfArg* self_764cf0(int);
    SelfArg* self_764da0(int);
    SelfArg* self_764db0(int);
    SelfArg* self_764e00(int);
    SelfArg* self_764e10(int);
    SelfArg* self_7657d0(int);
    SelfArg* self_7657e0(int);
    SelfArg* self_7658a0(int);
    SelfArg* self_7658b0(int);
    SelfArg* self_765c00(int);
    SelfArg* self_765c70(int);
    SelfArg* self_765d10(int);
    SelfArg* self_765d80(int);
    SelfArg* self_765e80(int);
    SelfArg* self_765f20(int);
    SelfArg* self_765f80(int);
    SelfArg* self_766020(int);
    SelfArg* self_7660a0(int);
    SelfArg* self_766140(int);
    SelfArg* self_7661b0(int);
    SelfArg* self_766250(int);
    SelfArg* self_7662f0(int);
    SelfArg* self_7663b0(int);
    SelfArg* self_767ba0(int);
    SelfArg* self_767c20(int);
    SelfArg* self_77f410(int);
    SelfArg* self_77f430(int);
    SelfArg* self_77f450(int);
};

// FUNCTION: SpinTires.exe 0x00764cf0 ?self_764cf0@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_764cf0(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00764da0 ?self_764da0@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_764da0(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00764db0 ?self_764db0@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_764db0(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00764e00 ?self_764e00@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_764e00(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00764e10 ?self_764e10@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_764e10(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007657d0 ?self_7657d0@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_7657d0(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007657e0 ?self_7657e0@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_7657e0(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007658a0 ?self_7658a0@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_7658a0(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007658b0 ?self_7658b0@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_7658b0(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00765c00 ?self_765c00@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_765c00(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00765c70 ?self_765c70@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_765c70(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00765d10 ?self_765d10@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_765d10(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00765d80 ?self_765d80@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_765d80(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00765e80 ?self_765e80@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_765e80(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00765f20 ?self_765f20@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_765f20(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00765f80 ?self_765f80@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_765f80(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00766020 ?self_766020@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_766020(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007660a0 ?self_7660a0@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_7660a0(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00766140 ?self_766140@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_766140(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007661b0 ?self_7661b0@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_7661b0(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00766250 ?self_766250@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_766250(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007662f0 ?self_7662f0@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_7662f0(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007663b0 ?self_7663b0@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_7663b0(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00767ba0 ?self_767ba0@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_767ba0(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x00767c20 ?self_767c20@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_767c20(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077f410 ?self_77f410@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_77f410(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077f430 ?self_77f430@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_77f430(int) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0077f450 ?self_77f450@SelfArg@exe_ab@@QAEPAU12@H@Z

SelfArg* SelfArg::self_77f450(int) {
    return this;
}

// ---------------------------------------------------------------------------
// Vtable-pointer installers without a return value: `mov [ecx], imm32`.
// ---------------------------------------------------------------------------

struct VtOnly {
    void* m_vfptr;

    void init_760110();
    void init_7601c0();
    void init_763340();
    void init_763440();
    void init_763650();
    void init_763660();
    void init_763730();
    void init_7650f0();
    void init_765490();
    void init_765520();
    void init_765580();
    void init_7655e0();
    void init_765c20();
    void init_765cc0();
    void init_765d30();
    void init_765ed0();
    void init_765fd0();
    void init_7660f0();
    void init_766160();
    void init_766200();
    void init_7662a0();
    void init_766360();
    void init_766400();
    void init_76c200();
    void init_7765c0();
    void init_7765d0();
    void init_77a730();
    void init_77a740();
    void init_77a7b0();
    void init_77a7f0();
    void init_77a800();
    void init_77b3e0();
    void init_77b840();
};

// FUNCTION: SpinTires.exe 0x00760110 ?init_760110@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_760110() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x007601c0 ?init_7601c0@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_7601c0() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00763340 ?init_763340@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_763340() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00763440 ?init_763440@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_763440() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00763650 ?init_763650@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_763650() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00763660 ?init_763660@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_763660() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00763730 ?init_763730@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_763730() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x007650f0 ?init_7650f0@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_7650f0() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00765490 ?init_765490@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_765490() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00765520 ?init_765520@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_765520() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00765580 ?init_765580@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_765580() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x007655e0 ?init_7655e0@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_7655e0() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00765c20 ?init_765c20@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_765c20() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00765cc0 ?init_765cc0@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_765cc0() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00765d30 ?init_765d30@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_765d30() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00765ed0 ?init_765ed0@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_765ed0() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00765fd0 ?init_765fd0@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_765fd0() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x007660f0 ?init_7660f0@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_7660f0() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00766160 ?init_766160@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_766160() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00766200 ?init_766200@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_766200() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x007662a0 ?init_7662a0@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_7662a0() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00766360 ?init_766360@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_766360() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00766400 ?init_766400@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_766400() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x0076c200 ?init_76c200@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_76c200() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x007765c0 ?init_7765c0@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_7765c0() {
    m_vfptr = (void*) 0x00bfdb80;
}

// FUNCTION: SpinTires.exe 0x007765d0 ?init_7765d0@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_7765d0() {
    m_vfptr = (void*) 0x00bfdb80;
}

// FUNCTION: SpinTires.exe 0x0077a730 ?init_77a730@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_77a730() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x0077a740 ?init_77a740@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_77a740() {
    m_vfptr = (void*) 0x00c04f8c;
}

// FUNCTION: SpinTires.exe 0x0077a7b0 ?init_77a7b0@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_77a7b0() {
    m_vfptr = (void*) 0x00c04fa4;
}

// FUNCTION: SpinTires.exe 0x0077a7f0 ?init_77a7f0@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_77a7f0() {
    m_vfptr = (void*) 0x00c04fa4;
}

// FUNCTION: SpinTires.exe 0x0077a800 ?init_77a800@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_77a800() {
    m_vfptr = (void*) 0x00c04fa4;
}

// FUNCTION: SpinTires.exe 0x0077b3e0 ?init_77b3e0@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_77b3e0() {
    m_vfptr = (void*) 0x00bece58;
}

// FUNCTION: SpinTires.exe 0x0077b840 ?init_77b840@VtOnly@exe_ab@@QAEXXZ

void VtOnly::init_77b840() {
    m_vfptr = (void*) 0x00bece58;
}

// ---------------------------------------------------------------------------
// Virtual dispatch thunks: `mov ecx,[esp+4]; mov eax,[ecx]; mov edx,[eax];
// push 0; call edx` - a member call through the object vtable with one int
// argument.
// ---------------------------------------------------------------------------

struct VtCall0 {
    virtual void m(int) = 0;
};

// FUNCTION: SpinTires.exe 0x007637a0 ?call0_7637a0@exe_ab@@YAXPAUVtCall0@1@@Z

void call0_7637a0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x007637e0 ?call0_7637e0@exe_ab@@YAXPAUVtCall0@1@@Z

void call0_7637e0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763880 ?call0_763880@exe_ab@@YAXPAUVtCall0@1@@Z

void call0_763880(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x007638c0 ?call0_7638c0@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_7638c0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763900 ?call0_763900@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763900(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763940 ?call0_763940@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763940(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763960 ?call0_763960@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763960(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763990 ?call0_763990@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763990(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x007639d0 ?call0_7639d0@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_7639d0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763a10 ?call0_763a10@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763a10(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763a50 ?call0_763a50@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763a50(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763a90 ?call0_763a90@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763a90(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763ad0 ?call0_763ad0@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763ad0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763b10 ?call0_763b10@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763b10(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763b50 ?call0_763b50@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763b50(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763b90 ?call0_763b90@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763b90(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763c10 ?call0_763c10@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763c10(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763c70 ?call0_763c70@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763c70(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763cb0 ?call0_763cb0@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763cb0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763d10 ?call0_763d10@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763d10(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763d60 ?call0_763d60@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763d60(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763d80 ?call0_763d80@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763d80(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763dc0 ?call0_763dc0@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763dc0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763e70 ?call0_763e70@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763e70(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763eb0 ?call0_763eb0@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763eb0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763ed0 ?call0_763ed0@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763ed0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763ef0 ?call0_763ef0@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763ef0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763f10 ?call0_763f10@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763f10(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763f70 ?call0_763f70@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763f70(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00763fc0 ?call0_763fc0@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_763fc0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00764040 ?call0_764040@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_764040(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00764080 ?call0_764080@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_764080(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x007640c0 ?call0_7640c0@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_7640c0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x007640e0 ?call0_7640e0@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_7640e0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00764100 ?call0_764100@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_764100(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00764120 ?call0_764120@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_764120(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00764140 ?call0_764140@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_764140(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00764160 ?call0_764160@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_764160(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00764180 ?call0_764180@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_764180(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x007641b0 ?call0_7641b0@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_7641b0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x007641d0 ?call0_7641d0@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_7641d0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00764230 ?call0_764230@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_764230(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00764260 ?call0_764260@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_764260(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x007642a0 ?call0_7642a0@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_7642a0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x007642c0 ?call0_7642c0@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_7642c0(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00764300 ?call0_764300@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_764300(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x00764360 ?call0_764360@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_764360(VtCall0* p) {
    p->m(0);
}

// FUNCTION: SpinTires.exe 0x0077bb00 ?call0_77bb00@exe_ab@@YAXPAUVtCall0@1@@Z
void call0_77bb00(VtCall0* p) {
    p->m(0);
}

// ---------------------------------------------------------------------------
// Virtual tail calls: scale the second stack argument and jump to vtable
// slot 4 (`mov [esp+8], scaled; jmp eax`).  The scaling factor is the size of
// the element type: 4, 8 and 12 bytes.
// ---------------------------------------------------------------------------

struct VtTail4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(int a, int b);

    void scale_764f20(int a, int i);
    void scale_764f50(int a, int i);
    void scale_764f80(int a, int i);
    void scale_764fb0(int a, int i);
    void scale_765010(int a, int i);
    void scale_765040(int a, int i);
    void scale_77b4f0(int a, int i);
};

// FUNCTION: SpinTires.exe 0x00764f20 ?scale_764f20@VtTail4@exe_ab@@QAEXHH@Z

void VtTail4::scale_764f20(int a, int i) {
    v4(a, i * 4);
}

// FUNCTION: SpinTires.exe 0x00764f50 ?scale_764f50@VtTail4@exe_ab@@QAEXHH@Z

void VtTail4::scale_764f50(int a, int i) {
    v4(a, i * 4);
}

// FUNCTION: SpinTires.exe 0x00764f80 ?scale_764f80@VtTail4@exe_ab@@QAEXHH@Z

void VtTail4::scale_764f80(int a, int i) {
    v4(a, i * 4);
}

// FUNCTION: SpinTires.exe 0x00764fb0 ?scale_764fb0@VtTail4@exe_ab@@QAEXHH@Z

void VtTail4::scale_764fb0(int a, int i) {
    v4(a, i * 4);
}

// FUNCTION: SpinTires.exe 0x00765010 ?scale_765010@VtTail4@exe_ab@@QAEXHH@Z

void VtTail4::scale_765010(int a, int i) {
    v4(a, i * 4);
}

// FUNCTION: SpinTires.exe 0x00765040 ?scale_765040@VtTail4@exe_ab@@QAEXHH@Z

void VtTail4::scale_765040(int a, int i) {
    v4(a, i * 4);
}

// FUNCTION: SpinTires.exe 0x0077b4f0 ?scale_77b4f0@VtTail4@exe_ab@@QAEXHH@Z

void VtTail4::scale_77b4f0(int a, int i) {
    v4(a, i * 4);
}

struct VtTail8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(int a, int b);

    void scale_764fe0(int a, int i);
    void scale_774c50(int a, int i);
    void scale_779630(int a, int i);
};

// FUNCTION: SpinTires.exe 0x00764fe0 ?scale_764fe0@VtTail8@exe_ab@@QAEXHH@Z

void VtTail8::scale_764fe0(int a, int i) {
    v4(a, i * 8);
}

// FUNCTION: SpinTires.exe 0x00774c50 ?scale_774c50@VtTail8@exe_ab@@QAEXHH@Z

void VtTail8::scale_774c50(int a, int i) {
    v4(a, i * 8);
}

// FUNCTION: SpinTires.exe 0x00779630 ?scale_779630@VtTail8@exe_ab@@QAEXHH@Z

void VtTail8::scale_779630(int a, int i) {
    v4(a, i * 8);
}

struct VtTail12 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(int a, int b);

    void scale_774c80(int a, int i);
    void scale_774ca0(int a, int i);
    void scale_779690(int a, int i);
};

// FUNCTION: SpinTires.exe 0x00774c80 ?scale_774c80@VtTail12@exe_ab@@QAEXHH@Z

void VtTail12::scale_774c80(int a, int i) {
    v4(a, i * 12);
}

// FUNCTION: SpinTires.exe 0x00774ca0 ?scale_774ca0@VtTail12@exe_ab@@QAEXHH@Z

void VtTail12::scale_774ca0(int a, int i) {
    v4(a, i * 12);
}

// FUNCTION: SpinTires.exe 0x00779690 ?scale_779690@VtTail12@exe_ab@@QAEXHH@Z

void VtTail12::scale_779690(int a, int i) {
    v4(a, i * 12);
}

// ---------------------------------------------------------------------------
// Argument-space-only returns: an empty body with stack arguments still
// pops them (`ret N`).
// ---------------------------------------------------------------------------

struct EmptyArg3 {

    void retc_765720(int, int, int);
    void retc_76f530(int, int, int);
    void retc_776960(int, int, int);
};

// FUNCTION: SpinTires.exe 0x00765720 ?retc_765720@EmptyArg3@exe_ab@@QAEXHHH@Z

void EmptyArg3::retc_765720(int, int, int) {}

// FUNCTION: SpinTires.exe 0x0076f530 ?retc_76f530@EmptyArg3@exe_ab@@QAEXHHH@Z

void EmptyArg3::retc_76f530(int, int, int) {}

// FUNCTION: SpinTires.exe 0x00776960 ?retc_776960@EmptyArg3@exe_ab@@QAEXHHH@Z

void EmptyArg3::retc_776960(int, int, int) {}

struct EmptyArg2 {

    void ret8_7650e0(int, int);
    void ret8_765710(int, int);
};

// FUNCTION: SpinTires.exe 0x007650e0 ?ret8_7650e0@EmptyArg2@exe_ab@@QAEXHH@Z

void EmptyArg2::ret8_7650e0(int, int) {}

// FUNCTION: SpinTires.exe 0x00765710 ?ret8_765710@EmptyArg2@exe_ab@@QAEXHH@Z

void EmptyArg2::ret8_765710(int, int) {}

struct ZeroArg2 {

    int zero_7656e0(int, int);
    int zero_7656f0(int, int);
};

// FUNCTION: SpinTires.exe 0x007656e0 ?zero_7656e0@ZeroArg2@exe_ab@@QAEHHH@Z

int ZeroArg2::zero_7656e0(int, int) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x007656f0 ?zero_7656f0@ZeroArg2@exe_ab@@QAEHHH@Z

int ZeroArg2::zero_7656f0(int, int) {
    return 0;
}

struct OneArg {

    int one_7677f0(int);
    int one_767800(int);
};

// FUNCTION: SpinTires.exe 0x007677f0 ?one_7677f0@OneArg@exe_ab@@QAEHH@Z

int OneArg::one_7677f0(int) {
    return 1;
}

// FUNCTION: SpinTires.exe 0x00767800 ?one_767800@OneArg@exe_ab@@QAEHH@Z

int OneArg::one_767800(int) {
    return 1;
}

// ---------------------------------------------------------------------------
// Address-of-member getters: `lea eax, [ecx+0x88]`.
// ---------------------------------------------------------------------------

struct Member88 {
    char m_pad[0x88];
    int m_value;

    int* get_762610();
    int* get_762620();
};

// FUNCTION: SpinTires.exe 0x00762610 ?get_762610@Member88@exe_ab@@QAEPAHXZ

int* Member88::get_762610() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x00762620 ?get_762620@Member88@exe_ab@@QAEPAHXZ

int* Member88::get_762620() {
    return &m_value;
}

// ---------------------------------------------------------------------------
// TLS heap dispatch: the per-thread heap pointer comes from
// TlsGetValue(g_ExeAB_TlsIndex) and its +0x2C field is a polymorphic object.
// Each thunk forwards to a vtable slot with the argument record.
// ---------------------------------------------------------------------------

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" unsigned long g_ExeAB_TlsIndex;

struct TlsArg {
    void* m_0;
    unsigned short m_4;
};

struct VtSlot2 {
    virtual void v0();
    virtual void v1();
    virtual void v2(TlsArg* a, unsigned short w);
};

struct TlsHolder {
    char m_pad[0x2c];
    VtSlot2* m_vt;
};

DECOMP_OFFSET_ASSERT(TlsArg, m_4, 0x04);
DECOMP_OFFSET_ASSERT(TlsHolder, m_vt, 0x2c);


void dispatch_7600e0(TlsArg* a);
void dispatch_760190(TlsArg* a);
void dispatch_760a50(TlsArg* a);
void dispatch_760ad0(TlsArg* a);
void dispatch_7651b0(TlsArg* a);
void dispatch_765220(TlsArg* a);
void dispatch_7652c0(TlsArg* a);
void dispatch_765390(TlsArg* a);
void dispatch_765410(TlsArg* a);
void dispatch_7654a0(TlsArg* a);
void dispatch_7655f0(TlsArg* a);
void dispatch_765660(TlsArg* a);
void dispatch_765760(TlsArg* a);
void dispatch_765930(TlsArg* a);
void dispatch_765a70(TlsArg* a);
void dispatch_765b90(TlsArg* a);
void dispatch_765c90(TlsArg* a);
void dispatch_765e10(TlsArg* a);
void dispatch_765ea0(TlsArg* a);
void dispatch_765fa0(TlsArg* a);
void dispatch_7660c0(TlsArg* a);
void dispatch_7661d0(TlsArg* a);
void dispatch_766270(TlsArg* a);
void dispatch_766330(TlsArg* a);
void dispatch_7663d0(TlsArg* a);
void dispatch_766ab0(TlsArg* a);
void dispatch_766bb0(TlsArg* a);
void dispatch_766c50(TlsArg* a);
void dispatch_766e20(TlsArg* a);
void dispatch_766f80(TlsArg* a);
void dispatch_767050(TlsArg* a);
void dispatch_767120(TlsArg* a);
void dispatch_769140(TlsArg* a);
void dispatch_775ec0(TlsArg* a);
void dispatch_77a5c0(TlsArg* a);
void dispatch_77b530(TlsArg* a);
void dispatch_77b810(TlsArg* a);

// FUNCTION: SpinTires.exe 0x007600e0 ?dispatch_7600e0@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_7600e0(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00760190 ?dispatch_760190@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_760190(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00760a50 ?dispatch_760a50@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_760a50(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00760ad0 ?dispatch_760ad0@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_760ad0(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x007651b0 ?dispatch_7651b0@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_7651b0(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00765220 ?dispatch_765220@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_765220(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x007652c0 ?dispatch_7652c0@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_7652c0(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00765390 ?dispatch_765390@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_765390(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00765410 ?dispatch_765410@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_765410(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x007654a0 ?dispatch_7654a0@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_7654a0(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x007655f0 ?dispatch_7655f0@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_7655f0(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00765660 ?dispatch_765660@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_765660(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00765760 ?dispatch_765760@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_765760(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00765930 ?dispatch_765930@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_765930(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00765a70 ?dispatch_765a70@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_765a70(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00765b90 ?dispatch_765b90@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_765b90(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00765c90 ?dispatch_765c90@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_765c90(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00765e10 ?dispatch_765e10@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_765e10(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00765ea0 ?dispatch_765ea0@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_765ea0(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00765fa0 ?dispatch_765fa0@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_765fa0(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x007660c0 ?dispatch_7660c0@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_7660c0(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x007661d0 ?dispatch_7661d0@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_7661d0(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00766270 ?dispatch_766270@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_766270(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00766330 ?dispatch_766330@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_766330(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x007663d0 ?dispatch_7663d0@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_7663d0(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00766ab0 ?dispatch_766ab0@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_766ab0(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00766bb0 ?dispatch_766bb0@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_766bb0(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00766c50 ?dispatch_766c50@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_766c50(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00766e20 ?dispatch_766e20@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_766e20(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00766f80 ?dispatch_766f80@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_766f80(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00767050 ?dispatch_767050@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_767050(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00767120 ?dispatch_767120@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_767120(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00769140 ?dispatch_769140@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_769140(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x00775ec0 ?dispatch_775ec0@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_775ec0(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x0077a5c0 ?dispatch_77a5c0@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_77a5c0(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x0077b530 ?dispatch_77b530@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_77b530(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// FUNCTION: SpinTires.exe 0x0077b810 ?dispatch_77b810@exe_ab@@YAXPAUTlsArg@1@@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void dispatch_77b810(TlsArg* a) {
    TlsHolder* h = (TlsHolder*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v2(a, a->m_4);
}

// ---------------------------------------------------------------------------
// TLS heap accessors: variants of the dispatch thunk that return the vtable
// result, store the truncated argument into its +0x04 word, or scale the
// forwarded index by the element size.
// ---------------------------------------------------------------------------

struct TlsNode {
    int m_0;
    unsigned short m_4;
};

struct VtRet1 {
    virtual void v0();
    virtual TlsNode* v1(unsigned int v);
};

struct TlsHolderR {
    char m_pad[0x2c];
    VtRet1* m_vt;
};

DECOMP_OFFSET_ASSERT(TlsNode, m_4, 0x04);
DECOMP_OFFSET_ASSERT(TlsHolderR, m_vt, 0x2c);

TlsNode* assign_76f0b0(unsigned int v);
TlsNode* assign_774d40(unsigned int v);
TlsNode* assign_774ff0(unsigned int v);
TlsNode* assign_779ac0(unsigned int v);
TlsNode* assign_77b5d0(unsigned int v);

// FUNCTION: SpinTires.exe 0x0076f0b0 ?assign_76f0b0@exe_ab@@YAPAUTlsNode@1@I@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TlsNode* assign_76f0b0(unsigned int v) {
    TlsHolderR* h = (TlsHolderR*) TlsGetValue(g_ExeAB_TlsIndex);
    TlsNode* r = h->m_vt->v1(v);
    r->m_4 = (unsigned short) v;
    return r;
}

// FUNCTION: SpinTires.exe 0x00774d40 ?assign_774d40@exe_ab@@YAPAUTlsNode@1@I@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TlsNode* assign_774d40(unsigned int v) {
    TlsHolderR* h = (TlsHolderR*) TlsGetValue(g_ExeAB_TlsIndex);
    TlsNode* r = h->m_vt->v1(v);
    r->m_4 = (unsigned short) v;
    return r;
}

// FUNCTION: SpinTires.exe 0x00774ff0 ?assign_774ff0@exe_ab@@YAPAUTlsNode@1@I@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TlsNode* assign_774ff0(unsigned int v) {
    TlsHolderR* h = (TlsHolderR*) TlsGetValue(g_ExeAB_TlsIndex);
    TlsNode* r = h->m_vt->v1(v);
    r->m_4 = (unsigned short) v;
    return r;
}

// FUNCTION: SpinTires.exe 0x00779ac0 ?assign_779ac0@exe_ab@@YAPAUTlsNode@1@I@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TlsNode* assign_779ac0(unsigned int v) {
    TlsHolderR* h = (TlsHolderR*) TlsGetValue(g_ExeAB_TlsIndex);
    TlsNode* r = h->m_vt->v1(v);
    r->m_4 = (unsigned short) v;
    return r;
}

// FUNCTION: SpinTires.exe 0x0077b5d0 ?assign_77b5d0@exe_ab@@YAPAUTlsNode@1@I@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TlsNode* assign_77b5d0(unsigned int v) {
    TlsHolderR* h = (TlsHolderR*) TlsGetValue(g_ExeAB_TlsIndex);
    TlsNode* r = h->m_vt->v1(v);
    r->m_4 = (unsigned short) v;
    return r;
}

struct VtCall1 {
    virtual void v0();
    virtual void v1(int v);
};

struct TlsHolder1 {
    char m_pad[0x2c];
    VtCall1* m_vt;
};

DECOMP_OFFSET_ASSERT(TlsHolder1, m_vt, 0x2c);

void call1_768f00(int v);
void call1_77b920(int v);
void scale16_762940(int v);
void scale16_779e00(int v);

// FUNCTION: SpinTires.exe 0x00768f00 ?call1_768f00@exe_ab@@YAXH@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void call1_768f00(int v) {
    TlsHolder1* h = (TlsHolder1*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v1(v);
}

// FUNCTION: SpinTires.exe 0x0077b920 ?call1_77b920@exe_ab@@YAXH@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void call1_77b920(int v) {
    TlsHolder1* h = (TlsHolder1*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v1(v);
}

// FUNCTION: SpinTires.exe 0x00762940 ?scale16_762940@exe_ab@@YAXH@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void scale16_762940(int v) {
    TlsHolder1* h = (TlsHolder1*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v1(v * 16);
}

// FUNCTION: SpinTires.exe 0x00779e00 ?scale16_779e00@exe_ab@@YAXH@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void scale16_779e00(int v) {
    TlsHolder1* h = (TlsHolder1*) TlsGetValue(g_ExeAB_TlsIndex);
    h->m_vt->v1(v * 16);
}


// FUNCTION: SpinTires.exe 0x00762960 ?assign_762960@exe_ab@@YAPAUTlsNode@1@I@Z
// RELOC: 0x1 DIR32 _g_ExeAB_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TlsNode* assign_762960(unsigned int v) {
    TlsHolderR* h = (TlsHolderR*) TlsGetValue(g_ExeAB_TlsIndex);
    TlsNode* r = h->m_vt->v1(v);
    r->m_4 = (unsigned short) v;
    return r;
}

// ---------------------------------------------------------------------------
// Constant-address getters: `mov eax, imm32` (vtable pointers, global tables and
// small integer constants).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00763760 ?addr_763760@exe_ab@@YAPAXXZ
void* addr_763760() {
    return (void*) 0x00cc4ab0;
}

// FUNCTION: SpinTires.exe 0x00763770 ?addr_763770@exe_ab@@YAPAXXZ
void* addr_763770() {
    return (void*) 0x00cc4ae0;
}

// FUNCTION: SpinTires.exe 0x00763780 ?addr_763780@exe_ab@@YAPAXXZ
void* addr_763780() {
    return (void*) 0x00cc4b10;
}

// FUNCTION: SpinTires.exe 0x00763790 ?addr_763790@exe_ab@@YAPAXXZ
void* addr_763790() {
    return (void*) 0x00cc4b40;
}

// FUNCTION: SpinTires.exe 0x007637b0 ?addr_7637b0@exe_ab@@YAPAXXZ
void* addr_7637b0() {
    return (void*) 0x00cc4b70;
}

// FUNCTION: SpinTires.exe 0x007637d0 ?addr_7637d0@exe_ab@@YAPAXXZ
void* addr_7637d0() {
    return (void*) 0x00cc4bb8;
}

// FUNCTION: SpinTires.exe 0x007637f0 ?addr_7637f0@exe_ab@@YAPAXXZ
void* addr_7637f0() {
    return (void*) 0x00cc4be8;
}

// FUNCTION: SpinTires.exe 0x00763810 ?addr_763810@exe_ab@@YAPAXXZ
void* addr_763810() {
    return (void*) 0x00cc4c30;
}

// FUNCTION: SpinTires.exe 0x00763830 ?addr_763830@exe_ab@@YAPAXXZ
void* addr_763830() {
    return (void*) 0x00cc4c60;
}

// FUNCTION: SpinTires.exe 0x00763850 ?addr_763850@exe_ab@@YAPAXXZ
void* addr_763850() {
    return (void*) 0x00cc4c90;
}

// FUNCTION: SpinTires.exe 0x00763870 ?addr_763870@exe_ab@@YAPAXXZ
void* addr_763870() {
    return (void*) 0x00cc4cc0;
}

// FUNCTION: SpinTires.exe 0x00763890 ?addr_763890@exe_ab@@YAPAXXZ
void* addr_763890() {
    return (void*) 0x00cc4cf0;
}

// FUNCTION: SpinTires.exe 0x007638b0 ?addr_7638b0@exe_ab@@YAPAXXZ
void* addr_7638b0() {
    return (void*) 0x00cc4d38;
}

// FUNCTION: SpinTires.exe 0x007638d0 ?addr_7638d0@exe_ab@@YAPAXXZ
void* addr_7638d0() {
    return (void*) 0x00cc4d68;
}

// FUNCTION: SpinTires.exe 0x007638f0 ?addr_7638f0@exe_ab@@YAPAXXZ
void* addr_7638f0() {
    return (void*) 0x00cc4db0;
}

// FUNCTION: SpinTires.exe 0x00763910 ?addr_763910@exe_ab@@YAPAXXZ
void* addr_763910() {
    return (void*) 0x00cc4de0;
}

// FUNCTION: SpinTires.exe 0x00763930 ?addr_763930@exe_ab@@YAPAXXZ
void* addr_763930() {
    return (void*) 0x00cc4e28;
}

// FUNCTION: SpinTires.exe 0x00763950 ?addr_763950@exe_ab@@YAPAXXZ
void* addr_763950() {
    return (void*) 0x00cc4e58;
}

// FUNCTION: SpinTires.exe 0x00763970 ?addr_763970@exe_ab@@YAPAXXZ
void* addr_763970() {
    return (void*) 0x00cc4ea0;
}

// FUNCTION: SpinTires.exe 0x00763980 ?addr_763980@exe_ab@@YAPAXXZ
void* addr_763980() {
    return (void*) 0x00cc4ee8;
}

// FUNCTION: SpinTires.exe 0x007639a0 ?addr_7639a0@exe_ab@@YAPAXXZ
void* addr_7639a0() {
    return (void*) 0x00cc4f18;
}

// FUNCTION: SpinTires.exe 0x007639c0 ?addr_7639c0@exe_ab@@YAPAXXZ
void* addr_7639c0() {
    return (void*) 0x00cc4f60;
}

// FUNCTION: SpinTires.exe 0x007639e0 ?addr_7639e0@exe_ab@@YAPAXXZ
void* addr_7639e0() {
    return (void*) 0x00cc4f90;
}

// FUNCTION: SpinTires.exe 0x00763a00 ?addr_763a00@exe_ab@@YAPAXXZ
void* addr_763a00() {
    return (void*) 0x00cc4fd8;
}

// FUNCTION: SpinTires.exe 0x00763a20 ?addr_763a20@exe_ab@@YAPAXXZ
void* addr_763a20() {
    return (void*) 0x00cc5008;
}

// FUNCTION: SpinTires.exe 0x00763a40 ?addr_763a40@exe_ab@@YAPAXXZ
void* addr_763a40() {
    return (void*) 0x00cc5050;
}

// FUNCTION: SpinTires.exe 0x00763a60 ?addr_763a60@exe_ab@@YAPAXXZ
void* addr_763a60() {
    return (void*) 0x00cc5080;
}

// FUNCTION: SpinTires.exe 0x00763a80 ?addr_763a80@exe_ab@@YAPAXXZ
void* addr_763a80() {
    return (void*) 0x00cc50c8;
}

// FUNCTION: SpinTires.exe 0x00763aa0 ?addr_763aa0@exe_ab@@YAPAXXZ
void* addr_763aa0() {
    return (void*) 0x00cc50f8;
}

// FUNCTION: SpinTires.exe 0x00763ac0 ?addr_763ac0@exe_ab@@YAPAXXZ
void* addr_763ac0() {
    return (void*) 0x00cc5140;
}

// FUNCTION: SpinTires.exe 0x00763ae0 ?addr_763ae0@exe_ab@@YAPAXXZ
void* addr_763ae0() {
    return (void*) 0x00cc5170;
}

// FUNCTION: SpinTires.exe 0x00763b00 ?addr_763b00@exe_ab@@YAPAXXZ
void* addr_763b00() {
    return (void*) 0x00cc51b8;
}

// FUNCTION: SpinTires.exe 0x00763b20 ?addr_763b20@exe_ab@@YAPAXXZ
void* addr_763b20() {
    return (void*) 0x00cc51e8;
}

// FUNCTION: SpinTires.exe 0x00763b40 ?addr_763b40@exe_ab@@YAPAXXZ
void* addr_763b40() {
    return (void*) 0x00cc5230;
}

// FUNCTION: SpinTires.exe 0x00763b60 ?addr_763b60@exe_ab@@YAPAXXZ
void* addr_763b60() {
    return (void*) 0x00cc5260;
}

// FUNCTION: SpinTires.exe 0x00763bc0 ?addr_763bc0@exe_ab@@YAPAXXZ
void* addr_763bc0() {
    return (void*) 0x00cc52a8;
}

// FUNCTION: SpinTires.exe 0x00763be0 ?addr_763be0@exe_ab@@YAPAXXZ
void* addr_763be0() {
    return (void*) 0x00cc52f0;
}

// FUNCTION: SpinTires.exe 0x00763c40 ?addr_763c40@exe_ab@@YAPAXXZ
void* addr_763c40() {
    return (void*) 0x00cc5320;
}

// FUNCTION: SpinTires.exe 0x00763c60 ?addr_763c60@exe_ab@@YAPAXXZ
void* addr_763c60() {
    return (void*) 0x00cc5368;
}

// FUNCTION: SpinTires.exe 0x00763c80 ?addr_763c80@exe_ab@@YAPAXXZ
void* addr_763c80() {
    return (void*) 0x00cc5398;
}

// FUNCTION: SpinTires.exe 0x00763ca0 ?addr_763ca0@exe_ab@@YAPAXXZ
void* addr_763ca0() {
    return (void*) 0x00cc53e0;
}

// FUNCTION: SpinTires.exe 0x00763cc0 ?addr_763cc0@exe_ab@@YAPAXXZ
void* addr_763cc0() {
    return (void*) 0x00cc5410;
}

// FUNCTION: SpinTires.exe 0x00763ce0 ?addr_763ce0@exe_ab@@YAPAXXZ
void* addr_763ce0() {
    return (void*) 0x00cc5458;
}

// FUNCTION: SpinTires.exe 0x00763d40 ?addr_763d40@exe_ab@@YAPAXXZ
void* addr_763d40() {
    return (void*) 0x00cc5488;
}

// FUNCTION: SpinTires.exe 0x00763d50 ?addr_763d50@exe_ab@@YAPAXXZ
void* addr_763d50() {
    return (void*) 0x00cc54d0;
}

// FUNCTION: SpinTires.exe 0x00763d70 ?addr_763d70@exe_ab@@YAPAXXZ
void* addr_763d70() {
    return (void*) 0x00cc5500;
}

// FUNCTION: SpinTires.exe 0x00763d90 ?addr_763d90@exe_ab@@YAPAXXZ
void* addr_763d90() {
    return (void*) 0x00cc5548;
}

// FUNCTION: SpinTires.exe 0x00763df0 ?addr_763df0@exe_ab@@YAPAXXZ
void* addr_763df0() {
    return (void*) 0x00cc5590;
}

// FUNCTION: SpinTires.exe 0x00763e10 ?addr_763e10@exe_ab@@YAPAXXZ
void* addr_763e10() {
    return (void*) 0x00cc55d8;
}

// FUNCTION: SpinTires.exe 0x00763e40 ?addr_763e40@exe_ab@@YAPAXXZ
void* addr_763e40() {
    return (void*) 0x00cc5608;
}

// FUNCTION: SpinTires.exe 0x00763ea0 ?addr_763ea0@exe_ab@@YAPAXXZ
void* addr_763ea0() {
    return (void*) 0x00cc5638;
}

// FUNCTION: SpinTires.exe 0x00763ec0 ?addr_763ec0@exe_ab@@YAPAXXZ
void* addr_763ec0() {
    return (void*) 0x00cc5680;
}

// FUNCTION: SpinTires.exe 0x00763ee0 ?addr_763ee0@exe_ab@@YAPAXXZ
void* addr_763ee0() {
    return (void*) 0x00cc56c8;
}

// FUNCTION: SpinTires.exe 0x00763f00 ?addr_763f00@exe_ab@@YAPAXXZ
void* addr_763f00() {
    return (void*) 0x00cc5710;
}

// FUNCTION: SpinTires.exe 0x00763f20 ?addr_763f20@exe_ab@@YAPAXXZ
void* addr_763f20() {
    return (void*) 0x00cc5758;
}

// FUNCTION: SpinTires.exe 0x00763f30 ?addr_763f30@exe_ab@@YAPAXXZ
void* addr_763f30() {
    return (void*) 0x00cc57a0;
}

// FUNCTION: SpinTires.exe 0x00763f40 ?addr_763f40@exe_ab@@YAPAXXZ
void* addr_763f40() {
    return (void*) 0x00cc57d0;
}

// FUNCTION: SpinTires.exe 0x00763f60 ?addr_763f60@exe_ab@@YAPAXXZ
void* addr_763f60() {
    return (void*) 0x00cc5800;
}

// FUNCTION: SpinTires.exe 0x00763f80 ?addr_763f80@exe_ab@@YAPAXXZ
void* addr_763f80() {
    return (void*) 0x00cc5830;
}

// FUNCTION: SpinTires.exe 0x00763f90 ?addr_763f90@exe_ab@@YAPAXXZ
void* addr_763f90() {
    return (void*) 0x00cc5878;
}

// FUNCTION: SpinTires.exe 0x00763fb0 ?addr_763fb0@exe_ab@@YAPAXXZ
void* addr_763fb0() {
    return (void*) 0x00cc58a8;
}

// FUNCTION: SpinTires.exe 0x00763fd0 ?addr_763fd0@exe_ab@@YAPAXXZ
void* addr_763fd0() {
    return (void*) 0x00cc58d8;
}

// FUNCTION: SpinTires.exe 0x00763fe0 ?addr_763fe0@exe_ab@@YAPAXXZ
void* addr_763fe0() {
    return (void*) 0x00cc5920;
}

// FUNCTION: SpinTires.exe 0x00764000 ?addr_764000@exe_ab@@YAPAXXZ
void* addr_764000() {
    return (void*) 0x00cc5950;
}

// FUNCTION: SpinTires.exe 0x00764020 ?addr_764020@exe_ab@@YAPAXXZ
void* addr_764020() {
    return (void*) 0x00cc5980;
}

// FUNCTION: SpinTires.exe 0x00764030 ?addr_764030@exe_ab@@YAPAXXZ
void* addr_764030() {
    return (void*) 0x00cc59b0;
}

// FUNCTION: SpinTires.exe 0x00764050 ?addr_764050@exe_ab@@YAPAXXZ
void* addr_764050() {
    return (void*) 0x00cc59e0;
}

// FUNCTION: SpinTires.exe 0x007640b0 ?addr_7640b0@exe_ab@@YAPAXXZ
void* addr_7640b0() {
    return (void*) 0x00cc5a28;
}

// FUNCTION: SpinTires.exe 0x007640d0 ?addr_7640d0@exe_ab@@YAPAXXZ
void* addr_7640d0() {
    return (void*) 0x00cc5a70;
}

// FUNCTION: SpinTires.exe 0x007640f0 ?addr_7640f0@exe_ab@@YAPAXXZ
void* addr_7640f0() {
    return (void*) 0x00cc5ab8;
}

// FUNCTION: SpinTires.exe 0x00764110 ?addr_764110@exe_ab@@YAPAXXZ
void* addr_764110() {
    return (void*) 0x00cc5b00;
}

// FUNCTION: SpinTires.exe 0x00764130 ?addr_764130@exe_ab@@YAPAXXZ
void* addr_764130() {
    return (void*) 0x00cc5b48;
}

// FUNCTION: SpinTires.exe 0x00764150 ?addr_764150@exe_ab@@YAPAXXZ
void* addr_764150() {
    return (void*) 0x00cc5b90;
}

// FUNCTION: SpinTires.exe 0x00764170 ?addr_764170@exe_ab@@YAPAXXZ
void* addr_764170() {
    return (void*) 0x00cc5bd8;
}

// FUNCTION: SpinTires.exe 0x00764190 ?addr_764190@exe_ab@@YAPAXXZ
void* addr_764190() {
    return (void*) 0x00cc5c20;
}

// FUNCTION: SpinTires.exe 0x007641a0 ?addr_7641a0@exe_ab@@YAPAXXZ
void* addr_7641a0() {
    return (void*) 0x00cc5c68;
}

// FUNCTION: SpinTires.exe 0x007641c0 ?addr_7641c0@exe_ab@@YAPAXXZ
void* addr_7641c0() {
    return (void*) 0x00cc5c98;
}

// FUNCTION: SpinTires.exe 0x007641e0 ?addr_7641e0@exe_ab@@YAPAXXZ
void* addr_7641e0() {
    return (void*) 0x00cc5ce0;
}

// FUNCTION: SpinTires.exe 0x007641f0 ?addr_7641f0@exe_ab@@YAPAXXZ
void* addr_7641f0() {
    return (void*) 0x00cc5d28;
}

// FUNCTION: SpinTires.exe 0x00764200 ?addr_764200@exe_ab@@YAPAXXZ
void* addr_764200() {
    return (void*) 0x00cc5d58;
}

// FUNCTION: SpinTires.exe 0x00764220 ?addr_764220@exe_ab@@YAPAXXZ
void* addr_764220() {
    return (void*) 0x00cc5d88;
}

// FUNCTION: SpinTires.exe 0x00764240 ?addr_764240@exe_ab@@YAPAXXZ
void* addr_764240() {
    return (void*) 0x00cc5db8;
}

// FUNCTION: SpinTires.exe 0x00764270 ?addr_764270@exe_ab@@YAPAXXZ
void* addr_764270() {
    return (void*) 0x00c02c0c;
}

// FUNCTION: SpinTires.exe 0x00764280 ?addr_764280@exe_ab@@YAPAXXZ
void* addr_764280() {
    return (void*) 0x00cc5e00;
}

// FUNCTION: SpinTires.exe 0x00764290 ?addr_764290@exe_ab@@YAPAXXZ
void* addr_764290() {
    return (void*) 0x00cc5e48;
}

// FUNCTION: SpinTires.exe 0x007642b0 ?addr_7642b0@exe_ab@@YAPAXXZ
void* addr_7642b0() {
    return (void*) 0x00cc5e78;
}

// FUNCTION: SpinTires.exe 0x007642d0 ?addr_7642d0@exe_ab@@YAPAXXZ
void* addr_7642d0() {
    return (void*) 0x00cc5ec0;
}

// FUNCTION: SpinTires.exe 0x00764330 ?addr_764330@exe_ab@@YAPAXXZ
void* addr_764330() {
    return (void*) 0x00cc5f08;
}

// FUNCTION: SpinTires.exe 0x00764390 ?addr_764390@exe_ab@@YAPAXXZ
void* addr_764390() {
    return (void*) 0x00cc5f50;
}

// FUNCTION: SpinTires.exe 0x007643a0 ?addr_7643a0@exe_ab@@YAPAXXZ
void* addr_7643a0() {
    return (void*) 0x00cc5f98;
}

// FUNCTION: SpinTires.exe 0x00764430 ?addr_764430@exe_ab@@YAPAXXZ
void* addr_764430() {
    return (void*) 0x00c02cd0;
}

// FUNCTION: SpinTires.exe 0x00764450 ?addr_764450@exe_ab@@YAPAXXZ
void* addr_764450() {
    return (void*) 0x00c02ce0;
}

// FUNCTION: SpinTires.exe 0x00764470 ?addr_764470@exe_ab@@YAPAXXZ
void* addr_764470() {
    return (void*) 0x00c02cf0;
}

// FUNCTION: SpinTires.exe 0x00764490 ?addr_764490@exe_ab@@YAPAXXZ
void* addr_764490() {
    return (void*) 0x00c02d00;
}

// FUNCTION: SpinTires.exe 0x00764500 ?addr_764500@exe_ab@@YAPAXXZ
void* addr_764500() {
    return (void*) 0x00c02d14;
}

// FUNCTION: SpinTires.exe 0x007645c0 ?addr_7645c0@exe_ab@@YAPAXXZ
void* addr_7645c0() {
    return (void*) 0x00c02e14;
}

// FUNCTION: SpinTires.exe 0x007645f0 ?addr_7645f0@exe_ab@@YAPAXXZ
void* addr_7645f0() {
    return (void*) 0x00c02e64;
}

// FUNCTION: SpinTires.exe 0x00764620 ?addr_764620@exe_ab@@YAPAXXZ
void* addr_764620() {
    return (void*) 0x00c02eb4;
}

// FUNCTION: SpinTires.exe 0x00764650 ?addr_764650@exe_ab@@YAPAXXZ
void* addr_764650() {
    return (void*) 0x00c02f04;
}

// FUNCTION: SpinTires.exe 0x00764690 ?addr_764690@exe_ab@@YAPAXXZ
void* addr_764690() {
    return (void*) 0x00c02f54;
}

// FUNCTION: SpinTires.exe 0x007646c0 ?addr_7646c0@exe_ab@@YAPAXXZ
void* addr_7646c0() {
    return (void*) 0x00c02fa4;
}

// FUNCTION: SpinTires.exe 0x007646f0 ?addr_7646f0@exe_ab@@YAPAXXZ
void* addr_7646f0() {
    return (void*) 0x00c02ff4;
}

// FUNCTION: SpinTires.exe 0x00764720 ?addr_764720@exe_ab@@YAPAXXZ
void* addr_764720() {
    return (void*) 0x00c03044;
}

// FUNCTION: SpinTires.exe 0x00764770 ?addr_764770@exe_ab@@YAPAXXZ
void* addr_764770() {
    return (void*) 0x00c03094;
}

// FUNCTION: SpinTires.exe 0x007647a0 ?addr_7647a0@exe_ab@@YAPAXXZ
void* addr_7647a0() {
    return (void*) 0x00c030e4;
}

// FUNCTION: SpinTires.exe 0x007647d0 ?addr_7647d0@exe_ab@@YAPAXXZ
void* addr_7647d0() {
    return (void*) 0x00c03134;
}

// FUNCTION: SpinTires.exe 0x00764800 ?addr_764800@exe_ab@@YAPAXXZ
void* addr_764800() {
    return (void*) 0x00c03184;
}

// FUNCTION: SpinTires.exe 0x00764830 ?addr_764830@exe_ab@@YAPAXXZ
void* addr_764830() {
    return (void*) 0x00c031d4;
}

// FUNCTION: SpinTires.exe 0x00764880 ?addr_764880@exe_ab@@YAPAXXZ
void* addr_764880() {
    return (void*) 0x00c03224;
}

// FUNCTION: SpinTires.exe 0x007648b0 ?addr_7648b0@exe_ab@@YAPAXXZ
void* addr_7648b0() {
    return (void*) 0x00c03274;
}

// FUNCTION: SpinTires.exe 0x007648f0 ?addr_7648f0@exe_ab@@YAPAXXZ
void* addr_7648f0() {
    return (void*) 0x00bfe1dc;
}

// FUNCTION: SpinTires.exe 0x00764930 ?addr_764930@exe_ab@@YAPAXXZ
void* addr_764930() {
    return (void*) 0x00bfe174;
}

// FUNCTION: SpinTires.exe 0x00764970 ?addr_764970@exe_ab@@YAPAXXZ
void* addr_764970() {
    return (void*) 0x00bfe244;
}

// FUNCTION: SpinTires.exe 0x007649b0 ?addr_7649b0@exe_ab@@YAPAXXZ
void* addr_7649b0() {
    return (void*) 0x00bfe094;
}

// FUNCTION: SpinTires.exe 0x007649f0 ?addr_7649f0@exe_ab@@YAPAXXZ
void* addr_7649f0() {
    return (void*) 0x00bfdf4c;
}

// FUNCTION: SpinTires.exe 0x00764a30 ?addr_764a30@exe_ab@@YAPAXXZ
void* addr_764a30() {
    return (void*) 0x00bfdfbc;
}

// FUNCTION: SpinTires.exe 0x00764a70 ?addr_764a70@exe_ab@@YAPAXXZ
void* addr_764a70() {
    return (void*) 0x00bfe10c;
}

// FUNCTION: SpinTires.exe 0x00764a90 ?addr_764a90@exe_ab@@YAPAXXZ
void* addr_764a90() {
    return (void*) 0x00c032dc;
}

// FUNCTION: SpinTires.exe 0x00766ba0 ?value_766ba0@exe_ab@@YAHXZ
int value_766ba0() {
    return 1;
}

// FUNCTION: SpinTires.exe 0x00769210 ?value_769210@exe_ab@@YAHXZ
int value_769210() {
    return 13;
}

// FUNCTION: SpinTires.exe 0x007693e0 ?value_7693e0@exe_ab@@YAHXZ
int value_7693e0() {
    return 12;
}

// FUNCTION: SpinTires.exe 0x00769940 ?value_769940@exe_ab@@YAHXZ
int value_769940() {
    return 80;
}

// FUNCTION: SpinTires.exe 0x0076ad90 ?value_76ad90@exe_ab@@YAHXZ
int value_76ad90() {
    return 9;
}

// FUNCTION: SpinTires.exe 0x0076c010 ?value_76c010@exe_ab@@YAHXZ
int value_76c010() {
    return 292;
}

// FUNCTION: SpinTires.exe 0x0077bad0 ?addr_77bad0@exe_ab@@YAPAXXZ
void* addr_77bad0() {
    return (void*) 0x00cc5fd4;
}

// FUNCTION: SpinTires.exe 0x0077bb30 ?addr_77bb30@exe_ab@@YAPAXXZ
void* addr_77bb30() {
    return (void*) 0x00cc6004;
}

// FUNCTION: SpinTires.exe 0x0077bcd0 ?value_77bcd0@exe_ab@@YAHXZ
int value_77bcd0() {
    return 10;
}

// FUNCTION: SpinTires.exe 0x0077f480 ?value_77f480@exe_ab@@YAHXZ
int value_77f480() {
    return 228;
}

// FUNCTION: SpinTires.exe 0x0077f550 ?value_77f550@exe_ab@@YAHXZ
int value_77f550() {
    return 2;
}

// ---------------------------------------------------------------------------
// Single-field getters and setters.  Each struct models only the field the
// function touches (padding up to the verified offset).
// ---------------------------------------------------------------------------

struct FldAt4 {
    char m_pad[0x4];
    float m_value;
    float get_762380() const;
};

DECOMP_OFFSET_ASSERT(FldAt4, m_value, 0x4);

// FUNCTION: SpinTires.exe 0x00762380 ?get_762380@FldAt4@exe_ab@@QBEMXZ
float FldAt4::get_762380() const {
    return m_value;
}

struct FldAt8 {
    char m_pad[0x8];
    float m_value;
    float get_762390() const;
};

DECOMP_OFFSET_ASSERT(FldAt8, m_value, 0x8);

// FUNCTION: SpinTires.exe 0x00762390 ?get_762390@FldAt8@exe_ab@@QBEMXZ
float FldAt8::get_762390() const {
    return m_value;
}

struct FldAtc {
    char m_pad[0xc];
    float m_value;
    float get_7698e0() const;
};

DECOMP_OFFSET_ASSERT(FldAtc, m_value, 0xc);

// FUNCTION: SpinTires.exe 0x007698e0 ?get_7698e0@FldAtc@exe_ab@@QBEMXZ
float FldAtc::get_7698e0() const {
    return m_value;
}

struct FldAt1c {
    char m_pad[0x1c];
    float m_value;
    float get_7691e0() const;
};

DECOMP_OFFSET_ASSERT(FldAt1c, m_value, 0x1c);

// FUNCTION: SpinTires.exe 0x007691e0 ?get_7691e0@FldAt1c@exe_ab@@QBEMXZ
float FldAt1c::get_7691e0() const {
    return m_value;
}

struct FldAt58 {
    char m_pad[0x58];
    float m_value;
    float get_7696c0() const;
};

DECOMP_OFFSET_ASSERT(FldAt58, m_value, 0x58);

// FUNCTION: SpinTires.exe 0x007696c0 ?get_7696c0@FldAt58@exe_ab@@QBEMXZ
float FldAt58::get_7696c0() const {
    return m_value;
}

struct FldAtec {
    char m_pad[0xec];
    float m_value;
    float get_77f4a0() const;
};

DECOMP_OFFSET_ASSERT(FldAtec, m_value, 0xec);

// FUNCTION: SpinTires.exe 0x0077f4a0 ?get_77f4a0@FldAtec@exe_ab@@QBEMXZ
float FldAtec::get_77f4a0() const {
    return m_value;
}

struct WordAt10 {
    char m_pad[0x10];
    int m_value;
    int get_77a6c0() const;
};

DECOMP_OFFSET_ASSERT(WordAt10, m_value, 0x10);

// FUNCTION: SpinTires.exe 0x0077a6c0 ?get_77a6c0@WordAt10@exe_ab@@QBEHXZ
int WordAt10::get_77a6c0() const {
    return m_value;
}

struct WordAt18 {
    char m_pad[0x18];
    int m_value;
    int get_77a6d0() const;
};

DECOMP_OFFSET_ASSERT(WordAt18, m_value, 0x18);

// FUNCTION: SpinTires.exe 0x0077a6d0 ?get_77a6d0@WordAt18@exe_ab@@QBEHXZ
int WordAt18::get_77a6d0() const {
    return m_value;
}

struct WordAt1c {
    char m_pad[0x1c];
    int m_value;
    int get_77b520() const;
};

DECOMP_OFFSET_ASSERT(WordAt1c, m_value, 0x1c);

// FUNCTION: SpinTires.exe 0x0077b520 ?get_77b520@WordAt1c@exe_ab@@QBEHXZ
int WordAt1c::get_77b520() const {
    return m_value;
}

struct WordAt24 {
    char m_pad[0x24];
    int m_value;
    int get_77a7a0() const;
};

DECOMP_OFFSET_ASSERT(WordAt24, m_value, 0x24);

// FUNCTION: SpinTires.exe 0x0077a7a0 ?get_77a7a0@WordAt24@exe_ab@@QBEHXZ
int WordAt24::get_77a7a0() const {
    return m_value;
}

struct WordAt30 {
    char m_pad[0x30];
    int m_value;
    int get_774930() const;
};

DECOMP_OFFSET_ASSERT(WordAt30, m_value, 0x30);

// FUNCTION: SpinTires.exe 0x00774930 ?get_774930@WordAt30@exe_ab@@QBEHXZ
int WordAt30::get_774930() const {
    return m_value;
}

struct WordAt58 {
    char m_pad[0x58];
    int m_value;
    int get_776500() const;
};

DECOMP_OFFSET_ASSERT(WordAt58, m_value, 0x58);

// FUNCTION: SpinTires.exe 0x00776500 ?get_776500@WordAt58@exe_ab@@QBEHXZ
int WordAt58::get_776500() const {
    return m_value;
}

struct WordAt78 {
    char m_pad[0x78];
    int m_value;
    int get_76f500() const;
};

DECOMP_OFFSET_ASSERT(WordAt78, m_value, 0x78);

// FUNCTION: SpinTires.exe 0x0076f500 ?get_76f500@WordAt78@exe_ab@@QBEHXZ
int WordAt78::get_76f500() const {
    return m_value;
}

struct MemberAt4 {
    char m_pad[0x4];
    int m_value;
    int* get_76c000();
};

DECOMP_OFFSET_ASSERT(MemberAt4, m_value, 0x4);

// FUNCTION: SpinTires.exe 0x0076c000 ?get_76c000@MemberAt4@exe_ab@@QAEPAHXZ
int* MemberAt4::get_76c000() {
    return &m_value;
}

struct MemberAt18 {
    char m_pad[0x18];
    int m_value;
    int* get_77bcb0();
};

DECOMP_OFFSET_ASSERT(MemberAt18, m_value, 0x18);

// FUNCTION: SpinTires.exe 0x0077bcb0 ?get_77bcb0@MemberAt18@exe_ab@@QAEPAHXZ
int* MemberAt18::get_77bcb0() {
    return &m_value;
}

struct MemberAt30 {
    char m_pad[0x30];
    int m_value;
    int* get_774630();
};

DECOMP_OFFSET_ASSERT(MemberAt30, m_value, 0x30);

// FUNCTION: SpinTires.exe 0x00774630 ?get_774630@MemberAt30@exe_ab@@QAEPAHXZ
int* MemberAt30::get_774630() {
    return &m_value;
}

struct MemberAtf0 {
    char m_pad[0xf0];
    int m_value;
    int* get_761270();
};

DECOMP_OFFSET_ASSERT(MemberAtf0, m_value, 0xf0);

// FUNCTION: SpinTires.exe 0x00761270 ?get_761270@MemberAtf0@exe_ab@@QAEPAHXZ
int* MemberAtf0::get_761270() {
    return &m_value;
}

struct ByteAta {
    char m_pad[0xa];
    unsigned char m_value;
    unsigned int get_774650() const;
};

DECOMP_OFFSET_ASSERT(ByteAta, m_value, 0xa);

// FUNCTION: SpinTires.exe 0x00774650 ?get_774650@ByteAta@exe_ab@@QBEIXZ
unsigned int ByteAta::get_774650() const {
    return m_value;
}

struct ByteAt1c {
    char m_pad[0x1c];
    unsigned char m_value;
    unsigned int get_7754a0() const;
};

DECOMP_OFFSET_ASSERT(ByteAt1c, m_value, 0x1c);

// FUNCTION: SpinTires.exe 0x007754a0 ?get_7754a0@ByteAt1c@exe_ab@@QBEIXZ
unsigned int ByteAt1c::get_7754a0() const {
    return m_value;
}

struct SelfByte {
    unsigned char m_0;
    SelfByte* set_762830();
    SelfByte* set_762840();
    SelfByte* set_762860();
    SelfByte* set_762870();
    SelfByte* set_762880();
    SelfByte* set_762890();
    SelfByte* set_7628a0();
    SelfByte* set_7628b0();
    SelfByte* set_7628c0();
};

// FUNCTION: SpinTires.exe 0x00762830 ?set_762830@SelfByte@exe_ab@@QAEPAU12@XZ
SelfByte* SelfByte::set_762830() {
    m_0 = 4;
    return this;
}

// FUNCTION: SpinTires.exe 0x00762840 ?set_762840@SelfByte@exe_ab@@QAEPAU12@XZ
SelfByte* SelfByte::set_762840() {
    m_0 = 5;
    return this;
}

// FUNCTION: SpinTires.exe 0x00762860 ?set_762860@SelfByte@exe_ab@@QAEPAU12@XZ
SelfByte* SelfByte::set_762860() {
    m_0 = 23;
    return this;
}

// FUNCTION: SpinTires.exe 0x00762870 ?set_762870@SelfByte@exe_ab@@QAEPAU12@XZ
SelfByte* SelfByte::set_762870() {
    m_0 = 25;
    return this;
}

// FUNCTION: SpinTires.exe 0x00762880 ?set_762880@SelfByte@exe_ab@@QAEPAU12@XZ
SelfByte* SelfByte::set_762880() {
    m_0 = 26;
    return this;
}

// FUNCTION: SpinTires.exe 0x00762890 ?set_762890@SelfByte@exe_ab@@QAEPAU12@XZ
SelfByte* SelfByte::set_762890() {
    m_0 = 27;
    return this;
}

// FUNCTION: SpinTires.exe 0x007628a0 ?set_7628a0@SelfByte@exe_ab@@QAEPAU12@XZ
SelfByte* SelfByte::set_7628a0() {
    m_0 = 28;
    return this;
}

// FUNCTION: SpinTires.exe 0x007628b0 ?set_7628b0@SelfByte@exe_ab@@QAEPAU12@XZ
SelfByte* SelfByte::set_7628b0() {
    m_0 = 29;
    return this;
}

// FUNCTION: SpinTires.exe 0x007628c0 ?set_7628c0@SelfByte@exe_ab@@QAEPAU12@XZ
SelfByte* SelfByte::set_7628c0() {
    m_0 = 30;
    return this;
}

struct Counter98 {
    char m_pad[0x98];
    int m_value;

    void inc_76eec0();
    void dec_76eed0();
};

DECOMP_OFFSET_ASSERT(Counter98, m_value, 0x98);

// FUNCTION: SpinTires.exe 0x0076eec0 ?inc_76eec0@Counter98@exe_ab@@QAEXXZ
void Counter98::inc_76eec0() {
    m_value++;
}

// FUNCTION: SpinTires.exe 0x0076eed0 ?dec_76eed0@Counter98@exe_ab@@QAEXXZ
void Counter98::dec_76eed0() {
    m_value--;
}

struct SumAt8 {
    char m_pad[0x4];
    int m_a;
    int m_b;

    int sum_7790c0() const;
};

// FUNCTION: SpinTires.exe 0x007790c0 ?sum_7790c0@SumAt8@exe_ab@@QBEHXZ
int SumAt8::sum_7790c0() const {
    return m_b + m_a;
}

struct SumAt18 {
    char m_pad[0x14];
    int m_a;
    int m_b;

    int sum_77a6e0() const;
};

// FUNCTION: SpinTires.exe 0x0077a6e0 ?sum_77a6e0@SumAt18@exe_ab@@QBEHXZ
int SumAt18::sum_77a6e0() const {
    return m_b + m_a;
}

// FUNCTION: SpinTires.exe 0x0077f460 ?ident_77f460@exe_ab@@YAHH@Z
int ident_77f460(int x) {
    return x;
}

// ---------------------------------------------------------------------------
// Tail-call thunks: the whole body is `jmp <callee>`.
// ---------------------------------------------------------------------------

extern "C" void FUN_005bf130();

// FUNCTION: SpinTires.exe 0x00774660 ?thunk_774660@exe_ab@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005bf130
void thunk_774660() {
    FUN_005bf130();
}

extern "C" void FUN_005bf2b0();

// FUNCTION: SpinTires.exe 0x00774670 ?thunk_774670@exe_ab@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005bf2b0
void thunk_774670() {
    FUN_005bf2b0();
}

extern "C" void FUN_005bf130();

// FUNCTION: SpinTires.exe 0x007746a0 ?thunk_7746a0@exe_ab@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005bf130
void thunk_7746a0() {
    FUN_005bf130();
}

extern "C" void FUN_005954c0();

// FUNCTION: SpinTires.exe 0x00774840 ?thunk_774840@exe_ab@@YAXXZ
// RELOC: 0x1 REL32 _FUN_005954c0
void thunk_774840() {
    FUN_005954c0();
}

extern "C" void FUN_00595590();

// FUNCTION: SpinTires.exe 0x00774850 ?thunk_774850@exe_ab@@YAXXZ
// RELOC: 0x1 REL32 _FUN_00595590
void thunk_774850() {
    FUN_00595590();
}

struct TailObj7608d0 {
    void g_7608d0();
};

// FUNCTION: SpinTires.exe 0x00764c00 ?call_764c00@exe_ab@@YAXPAUTailObj7608d0@1@@Z
// RELOC: 0x5 REL32 ?g_7608d0@TailObj7608d0@exe_ab@@QAEXXZ
void call_764c00(TailObj7608d0* p) {
    p->g_7608d0();
}

struct TailObj766cc0 {
    void g_766cc0();
};

// FUNCTION: SpinTires.exe 0x00764cd0 ?call_764cd0@exe_ab@@YAXPAUTailObj766cc0@1@@Z
// RELOC: 0x5 REL32 ?g_766cc0@TailObj766cc0@exe_ab@@QAEXXZ
void call_764cd0(TailObj766cc0* p) {
    p->g_766cc0();
}

struct BoolAt1c {
    char m_pad[0x1c];
    unsigned char m_value;

    bool is_zero_77b7d0() const;
};

DECOMP_OFFSET_ASSERT(BoolAt1c, m_value, 0x1c);

// FUNCTION: SpinTires.exe 0x0077b7d0 ?is_zero_77b7d0@BoolAt1c@exe_ab@@QBE_NXZ
bool BoolAt1c::is_zero_77b7d0() const {
    return m_value == 0;
}

struct CounterAt4 {
    char m_pad[0x4];
    int m_value;

    void add_77c9a0();
};

DECOMP_OFFSET_ASSERT(CounterAt4, m_value, 0x4);

// FUNCTION: SpinTires.exe 0x0077c9a0 ?add_77c9a0@CounterAt4@exe_ab@@QAEXXZ
void CounterAt4::add_77c9a0() {
    m_value += 16;
}

struct FldSetcc {
    char m_pad[0xcc];
    float m_value;

    void set_762cf0(float f);
};

DECOMP_OFFSET_ASSERT(FldSetcc, m_value, 0xcc);

// FUNCTION: SpinTires.exe 0x00762cf0 ?set_762cf0@FldSetcc@exe_ab@@QAEXM@Z
void FldSetcc::set_762cf0(float f) {
    m_value = f;
}

struct FldSet58 {
    char m_pad[0x58];
    float m_value;

    void set_7696b0(float f);
};

DECOMP_OFFSET_ASSERT(FldSet58, m_value, 0x58);

// FUNCTION: SpinTires.exe 0x007696b0 ?set_7696b0@FldSet58@exe_ab@@QAEXM@Z
void FldSet58::set_7696b0(float f) {
    m_value = f;
}

struct FldSetec {
    char m_pad[0xec];
    float m_value;

    void set_77f490(float f);
};

DECOMP_OFFSET_ASSERT(FldSetec, m_value, 0xec);

// FUNCTION: SpinTires.exe 0x0077f490 ?set_77f490@FldSetec@exe_ab@@QAEXM@Z
void FldSetec::set_77f490(float f) {
    m_value = f;
}

struct PtrStore {

    void store_766c40(unsigned char* p);
    void store_77bcc0(unsigned char* p);
};

// FUNCTION: SpinTires.exe 0x00766c40 ?store_766c40@PtrStore@exe_ab@@QAEXPAE@Z
void PtrStore::store_766c40(unsigned char* p) {
    *p = 0;
}

// FUNCTION: SpinTires.exe 0x0077bcc0 ?store_77bcc0@PtrStore@exe_ab@@QAEXPAE@Z
void PtrStore::store_77bcc0(unsigned char* p) {
    *p = 1;
}

struct ZeroMember1 {
    int zero_77a710(int);
};

// FUNCTION: SpinTires.exe 0x0077a710 ?zero_77a710@ZeroMember1@exe_ab@@QAEHH@Z
int ZeroMember1::zero_77a710(int) {
    return 0;
}

// ---------------------------------------------------------------------------
// Further single-field accessors, block copies and trivial state updates.
// ---------------------------------------------------------------------------

struct FlagShift53 {
    char m_pad[0x53];
    unsigned char m_value;

    unsigned int shr1_7696e0() const;
};

DECOMP_OFFSET_ASSERT(FlagShift53, m_value, 0x53);

// FUNCTION: SpinTires.exe 0x007696e0 ?shr1_7696e0@FlagShift53@exe_ab@@QBEIXZ
unsigned int FlagShift53::shr1_7696e0() const {
    return m_value >> 1;
}

struct FlagShiftE7 {
    char m_pad[0xe7];
    unsigned char m_value;

    unsigned int shr1_77f4d0() const;
};

DECOMP_OFFSET_ASSERT(FlagShiftE7, m_value, 0xe7);

// FUNCTION: SpinTires.exe 0x0077f4d0 ?shr1_77f4d0@FlagShiftE7@exe_ab@@QBEIXZ
unsigned int FlagShiftE7::shr1_77f4d0() const {
    return m_value >> 1;
}

struct Blk4x4 {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
};

struct CopyToD0 {
    char m_pad[0xd0];
    int m_0;
    int m_4;
    int m_8;
    int m_c;

    void set_762d20(const Blk4x4* s);
};

DECOMP_OFFSET_ASSERT(CopyToD0, m_0, 0xd0);
DECOMP_OFFSET_ASSERT(CopyToD0, m_c, 0xdc);

// FUNCTION: SpinTires.exe 0x00762d20 ?set_762d20@CopyToD0@exe_ab@@QAEXPBUBlk4x4@2@@Z
void CopyToD0::set_762d20(const Blk4x4* s) {
    m_0 = s->m_0;
    m_4 = s->m_4;
    m_8 = s->m_8;
    m_c = s->m_c;
}

struct BitAt53 {
    char m_pad[0x53];
    unsigned char m_value;

    BitAt53* set_7696d0(int bit);
};

DECOMP_OFFSET_ASSERT(BitAt53, m_value, 0x53);

// FUNCTION: SpinTires.exe 0x007696d0 ?set_7696d0@BitAt53@exe_ab@@QAEPAU12@H@Z
BitAt53* BitAt53::set_7696d0(int bit) {
    m_value = (unsigned char)(1 << bit);
    return this;
}

struct FldOut5c {
    char m_pad[0x5c];
    float m_value;

    int get_769820(float* out) const;
};

DECOMP_OFFSET_ASSERT(FldOut5c, m_value, 0x5c);

// FUNCTION: SpinTires.exe 0x00769820 ?get_769820@FldOut5c@exe_ab@@QBEHPAM@Z
int FldOut5c::get_769820(float* out) const {
    *out = m_value;
    return 0;
}

struct WordB4 {
    char m_pad[0xb4];
    int m_value;

    void get_776930(int* out) const;
    void set_776940(const int* p, int);
};

DECOMP_OFFSET_ASSERT(WordB4, m_value, 0xb4);

// FUNCTION: SpinTires.exe 0x00776930 ?get_776930@WordB4@exe_ab@@QBEXPAH@Z
void WordB4::get_776930(int* out) const {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x00776940 ?set_776940@WordB4@exe_ab@@QAEXPBHH@Z
void WordB4::set_776940(const int* p, int) {
    m_value = *p;
}

// FUNCTION: SpinTires.exe 0x00779200 ?swap_779200@exe_ab@@YAXPAPAH0@Z
void swap_779200(int** a, int** b) {
    int* t = *a;
    *a = *b;
    *b = t;
}

// Chain: struct Outer { Inner* m_30; };  Inner { char pad[0x1c]; int m_1c; }
struct ChainInner {
    char m_pad[0x1c];
    int m_value;
};

struct ChainOuter {
    char m_pad[0x30];
    ChainInner* m_inner;

    int get_77ff60() const;
};

DECOMP_OFFSET_ASSERT(ChainOuter, m_inner, 0x30);
DECOMP_OFFSET_ASSERT(ChainInner, m_value, 0x1c);

// FUNCTION: SpinTires.exe 0x0077ff60 ?get_77ff60@ChainOuter@exe_ab@@QBEHXZ
int ChainOuter::get_77ff60() const {
    return m_inner->m_value;
}

struct ByteC {
    char m_pad[0xc];
    unsigned char m_value;

    void set_77a820(int);
};

DECOMP_OFFSET_ASSERT(ByteC, m_value, 0xc);

// FUNCTION: SpinTires.exe 0x0077a820 ?set_77a820@ByteC@exe_ab@@QAEXH@Z
void ByteC::set_77a820(int) {
    m_value = 1;
}

struct Byte1C {
    char m_pad[0x1c];
    unsigned char m_value;

    void set_77b7e0(bool b);
};

DECOMP_OFFSET_ASSERT(Byte1C, m_value, 0x1c);

// FUNCTION: SpinTires.exe 0x0077b7e0 ?set_77b7e0@Byte1C@exe_ab@@QAEX_N@Z
void Byte1C::set_77b7e0(bool b) {
    m_value = !b;
}

struct Count20 {
    char m_pad[0x20];
    int m_count;

    void get_77bc90(int, int* out) const;
};

DECOMP_OFFSET_ASSERT(Count20, m_count, 0x20);

// FUNCTION: SpinTires.exe 0x0077bc90 ?get_77bc90@Count20@exe_ab@@QBEXHPAH@Z
void Count20::get_77bc90(int, int* out) const {
    int n = m_count;
    out[1] = n;
    out[0] = n * 8;
}

// FUNCTION: SpinTires.exe 0x0077f530 ?get_77f530@exe_ab@@YGXHPAH@Z
void __stdcall get_77f530(int, int* out) {
    out[1] = 8;
    out[0] = 0x50;
}

// ---------------------------------------------------------------------------
// Small conditional setters, out-parameter copies and float compares.
// ---------------------------------------------------------------------------

struct HoldA8 {
    int m_0;
    int m_4;
    unsigned char m_8;

    void update_77a980(int* p);
};

DECOMP_OFFSET_ASSERT(HoldA8, m_8, 0x8);

// FUNCTION: SpinTires.exe 0x0077a980 ?update_77a980@HoldA8@exe_ab@@QAEXPAH@Z
void HoldA8::update_77a980(int* p) {
    if (p[4]) {
        m_8 = 1;
    }
}

struct OutBlk {
    int m_0;
    int m_4;
};

// FUNCTION: SpinTires.exe 0x0076ad60 ?fill_76ad60@exe_ab@@YGX_NPAUOutBlk@1@@Z
void __stdcall fill_76ad60(bool b, OutBlk* out) {
    if (b) {
        out->m_4 = 6;
        out->m_0 = 0x30;
    } else {
        out->m_4 = 0;
        out->m_0 = 0;
    }
}

struct Dst16 {
    char m_pad[0xa0];
    Blk4 m_a;
    Blk4 m_b;

    void copy_769a60(int* out) const;
};

DECOMP_OFFSET_ASSERT(Dst16, m_a, 0xa0);
DECOMP_OFFSET_ASSERT(Dst16, m_b, 0xb0);

// FUNCTION: SpinTires.exe 0x00769a60 ?copy_769a60@Dst16@exe_ab@@QBEXPAH@Z
void Dst16::copy_769a60(int* out) const {
    *(Blk4*) out = m_a;
    *(Blk4*) (out + 4) = m_b;
}

struct CmpPair {
    char m_pad[0x14];
    float m_a;
    char m_gap[0x8];
    float m_b;

    bool equal_76c220() const;
};

DECOMP_OFFSET_ASSERT(CmpPair, m_a, 0x14);
DECOMP_OFFSET_ASSERT(CmpPair, m_b, 0x20);

// FUNCTION: SpinTires.exe 0x0076c220 ?equal_76c220@CmpPair@exe_ab@@QBE_NXZ
bool CmpPair::equal_76c220() const {
    return m_a == m_b;
}

struct OutRec {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
};

struct InitOut {
    char m_pad[0xc];
    int m_c;
    char m_gap[0x8];
    int m_18;
    int m_1c;
    int m_20;
    int m_24;

    void init_77bce0(OutRec* out);
};

DECOMP_OFFSET_ASSERT(InitOut, m_c, 0xc);
DECOMP_OFFSET_ASSERT(InitOut, m_18, 0x18);

// FUNCTION: SpinTires.exe 0x0077bce0 ?init_77bce0@InitOut@exe_ab@@QAEXPAUOutRec@2@@Z
void InitOut::init_77bce0(OutRec* out) {
    out->m_10 = (int) &m_c;
    out->m_0 = 0;
    out->m_4 = 0;
    out->m_8 = 0;
    out->m_c = 0;
    out->m_14 = 0xc;
    out->m_0 = m_18;
    out->m_4 = m_1c;
    out->m_8 = m_20;
    out->m_c = m_24;
}

// ---------------------------------------------------------------------------
// Guarded single-argument forwarders: `if (p) p->g(v);` with a distinct callee
// per site (the callee is pinned with a REL32 override because the exe has no
// .reloc section).
// ---------------------------------------------------------------------------

struct Iface79c770 {
    void g_79c770(int);
};

struct Iface79d380 {
    void g_79d380(int);
};

struct Iface77c6f0 {
    void g_77c6f0(int);
};

struct Iface79dae0 {
    void g_79dae0(int);
};

struct Iface769370 {
    void g_769370(int);
};

struct Iface760ee0 {
    void g_760ee0(int);
};

struct Iface753890 {
    void g_753890(int);
};

struct Iface77f380 {
    void g_77f380(int);
};

struct Iface75f270 {
    void g_75f270(int);
};

struct Iface765ae0 {
    void g_765ae0(int);
};

struct Iface7659d0 {
    void g_7659d0(int);
};

struct Iface766e90 {
    void g_766e90(int);
};

struct Iface766ff0 {
    void g_766ff0(int);
};

struct Iface7670c0 {
    void g_7670c0(int);
};

struct Iface7ba520 {
    void g_7ba520(int);
};

// FUNCTION: SpinTires.exe 0x00763bf0 ?call_763bf0@exe_ab@@YAXPAUIface79c770@1@H@Z
// RELOC: 0xe REL32 ?g_79c770@Iface79c770@exe_ab@@QAEXH@Z
void call_763bf0(Iface79c770* p, int v) {
    if (p) {
        p->g_79c770(v);
    }
}

// FUNCTION: SpinTires.exe 0x00763cf0 ?call_763cf0@exe_ab@@YAXPAUIface79d380@1@H@Z
// RELOC: 0xe REL32 ?g_79d380@Iface79d380@exe_ab@@QAEXH@Z
void call_763cf0(Iface79d380* p, int v) {
    if (p) {
        p->g_79d380(v);
    }
}

// FUNCTION: SpinTires.exe 0x00763da0 ?call_763da0@exe_ab@@YAXPAUIface77c6f0@1@H@Z
// RELOC: 0xe REL32 ?g_77c6f0@Iface77c6f0@exe_ab@@QAEXH@Z
void call_763da0(Iface77c6f0* p, int v) {
    if (p) {
        p->g_77c6f0(v);
    }
}

// FUNCTION: SpinTires.exe 0x00763e20 ?call_763e20@exe_ab@@YAXPAUIface79dae0@1@H@Z
// RELOC: 0xe REL32 ?g_79dae0@Iface79dae0@exe_ab@@QAEXH@Z
void call_763e20(Iface79dae0* p, int v) {
    if (p) {
        p->g_79dae0(v);
    }
}

// FUNCTION: SpinTires.exe 0x00763e50 ?call_763e50@exe_ab@@YAXPAUIface769370@1@H@Z
// RELOC: 0xe REL32 ?g_769370@Iface769370@exe_ab@@QAEXH@Z
void call_763e50(Iface769370* p, int v) {
    if (p) {
        p->g_769370(v);
    }
}

// FUNCTION: SpinTires.exe 0x00764060 ?call_764060@exe_ab@@YAXPAUIface760ee0@1@H@Z
// RELOC: 0xe REL32 ?g_760ee0@Iface760ee0@exe_ab@@QAEXH@Z
void call_764060(Iface760ee0* p, int v) {
    if (p) {
        p->g_760ee0(v);
    }
}

// FUNCTION: SpinTires.exe 0x007642e0 ?call_7642e0@exe_ab@@YAXPAUIface753890@1@H@Z
// RELOC: 0xe REL32 ?g_753890@Iface753890@exe_ab@@QAEXH@Z
void call_7642e0(Iface753890* p, int v) {
    if (p) {
        p->g_753890(v);
    }
}

// FUNCTION: SpinTires.exe 0x00764340 ?call_764340@exe_ab@@YAXPAUIface77f380@1@H@Z
// RELOC: 0xe REL32 ?g_77f380@Iface77f380@exe_ab@@QAEXH@Z
void call_764340(Iface77f380* p, int v) {
    if (p) {
        p->g_77f380(v);
    }
}

// FUNCTION: SpinTires.exe 0x007644b0 ?call_7644b0@exe_ab@@YAXPAUIface75f270@1@H@Z
// RELOC: 0xe REL32 ?g_75f270@Iface75f270@exe_ab@@QAEXH@Z
void call_7644b0(Iface75f270* p, int v) {
    if (p) {
        p->g_75f270(v);
    }
}

// FUNCTION: SpinTires.exe 0x00764510 ?call_764510@exe_ab@@YAXPAUIface765ae0@1@H@Z
// RELOC: 0xe REL32 ?g_765ae0@Iface765ae0@exe_ab@@QAEXH@Z
void call_764510(Iface765ae0* p, int v) {
    if (p) {
        p->g_765ae0(v);
    }
}

// FUNCTION: SpinTires.exe 0x00764550 ?call_764550@exe_ab@@YAXPAUIface7659d0@1@H@Z
// RELOC: 0xe REL32 ?g_7659d0@Iface7659d0@exe_ab@@QAEXH@Z
void call_764550(Iface7659d0* p, int v) {
    if (p) {
        p->g_7659d0(v);
    }
}

// FUNCTION: SpinTires.exe 0x00764c10 ?call_764c10@exe_ab@@YAXPAUIface766e90@1@H@Z
// RELOC: 0xe REL32 ?g_766e90@Iface766e90@exe_ab@@QAEXH@Z
void call_764c10(Iface766e90* p, int v) {
    if (p) {
        p->g_766e90(v);
    }
}

// FUNCTION: SpinTires.exe 0x00764c50 ?call_764c50@exe_ab@@YAXPAUIface766ff0@1@H@Z
// RELOC: 0xe REL32 ?g_766ff0@Iface766ff0@exe_ab@@QAEXH@Z
void call_764c50(Iface766ff0* p, int v) {
    if (p) {
        p->g_766ff0(v);
    }
}

// FUNCTION: SpinTires.exe 0x00764c90 ?call_764c90@exe_ab@@YAXPAUIface7670c0@1@H@Z
// RELOC: 0xe REL32 ?g_7670c0@Iface7670c0@exe_ab@@QAEXH@Z
void call_764c90(Iface7670c0* p, int v) {
    if (p) {
        p->g_7670c0(v);
    }
}

// FUNCTION: SpinTires.exe 0x0077bae0 ?call_77bae0@exe_ab@@YAXPAUIface7ba520@1@H@Z
// RELOC: 0xe REL32 ?g_7ba520@Iface7ba520@exe_ab@@QAEXH@Z
void call_77bae0(Iface7ba520* p, int v) {
    if (p) {
        p->g_7ba520(v);
    }
}

struct Iface782bb0 {
    void g_782bb0(int);
};

// FUNCTION: SpinTires.exe 0x00763b70 ?call_763b70@exe_ab@@YAXPAUIface782bb0@1@H@Z
// RELOC: 0xe REL32 ?g_782bb0@Iface782bb0@exe_ab@@QAEXH@Z
void call_763b70(Iface782bb0* p, int v) {
    if (p) {
        p->g_782bb0(v);
    }
}

// ---------------------------------------------------------------------------
// Blocked / partial functions in 0x00760000..0x0077ffff.
//
// Every entry below was attempted in this unit and kept at its best-known
// source; the exact first differing instruction is recorded so a later worker
// can resume without replaying the analysis.
//
// x87 FCMOV selects (not annotated - MSVC 9.0 SP1 never emits FUCOMI+FCMOV
// from C++; verified with min/max/ternary/__min/__max probes, which all
// produced `fcom / fnstsw / test / jne`):
//   0x00760e00 23B  target: fucomi st(1),st ; fcmovnb st(1),st
//   0x00760e20 23B  target: fucomi st(1),st ; fcmovb  st(1),st
//   0x00769740 33B  target: fucomi st(1),st ; fcmovb / fucomi st(2),st ; fcmovnb
//   0x007698f0 54B  target: fucomi st(1),st ; fcmovb / fucomi st(2),st ; fcmovnb
//   0x0076c110 23B  target: fucomi st(1),st ; fcmovnb st(1),st
//   0x0076c130 23B  target: fucomi st(1),st ; fcmovb  st(1),st
//   0x0077f560 33B  target: fucomi st(1),st ; fcmovb / fucomi st(2),st ; fcmovnb
//
// Dead x87 zero store (not annotated):
//   0x00760b70 60B  target keeps `fsts (%ecx)` before the three parameter
//                   stores; MSVC deletes it as a dead store (base 52B).
//
// Register / schedule wall (annotated at the recorded match):
//   0x00760010 81.8%  second `mov [eax],0xbfe174` hoisted above `je`
//   0x007623d0 ..    packed-half stores: target `mov [esp+4]` roundtrip differs
//   0x00767e20 99.9%  child field is +0x13, one store short of exact
//   0x00767fa0 64.2%  target duplicates `mov eax,[eax+0xc8]` per branch
//   0x00767be0 85.0%  target `sub al, cl` (value in ECX) vs `sub al, [ecx]`
//   0x007676e0 94.2%  target `movzx ax, byte [esp+0x10]; inc ax` (16-bit inc)
//   0x00767d6e 92.4%  constant `0x80000000` load hoisted before the stores
//   0x0077b880 70.5%  target `lea eax,[edx+eax*4]` then value in EDX
//   0x0076f390 70.5%  same push_back shape
//   0x00767d30 20.4%  overlapping 0x30-byte copy; 8-word struct copy becomes rep movsd
//   0x00767880 65.6%  loop cursor (ECX) and index (EAX) both live in target
//   0x007626c0 79.5%  register assignment of the guarded 16-byte copy
//   0x00779ea0 91.6%  register assignment of the guarded 8-byte copy
//   0x0077bd30 99.7%  `add esi,0x10 / add edx,0x10 / sub edi,1` order
//   0x0077b680 33.3%  x87 store scheduled before the integer stores
//   0x00769950 42.9%  x87 store scheduled before the word/byte stores
//   0x00779730 56.8%  store order of the record initialiser
//   0x00779770 56.5%  store order of the record initialiser
//   0x0077b710 34.2%  store order of the record initialiser
//   0x0077b750 37.5%  store order of the record initialiser
//   0x0077b790 70.8%  store order of the record initialiser
//   0x0077f340 87.1%  target `fld qword [0xc56d70]; fmul st,st(1)` vs fmul mem
//   0x007752c0 45.2%  register assignment in the inlined 0x70-byte copy
//
// Second-pass status of the former "not yet reconstructed" set:
//   0x00768e80 4B   MATCH (u32 return widens the u8 load to movzx eax, byte [ecx])
//   0x00775870 134B MATCH (differences stored first, then w = src->m_50[3] and scale)
//   0x0077f600 59B  MATCH (FlagsC8::set_77f600)
//   0x0077f380 85B  90.2% (register/schedule: target `mov eax,ecx` before `jne`,
//                   keeping two separate `ret 4` blocks; base tail-merges them)
//   0x007796e0 71B  74.8% (register/schedule: target keeps `this` in EAX and src
//                   in ECX with `mov edx,-1`; base uses ECX/EAX and `mov edx,0xffff`)
//   0x00779a70 76B  LTCG-ABI blocked (`orl $-1,%edx`: EDX read before write)
//   0x007659d0 82B (0.0%), 0x00765ae0 96B (54.6%) DSE wall: target keeps the dead
//                   base vtable stores at +0x08..+0x14 from `mov eax,ecx` onwards;
//                   single-TU MSVC 9 eliminates them (same wall as 0x006a5510).
//   0x0076c360 65B  77.8% (unchanged register/schedule residue annotated above)
//
// Second-pass near-matches (annotated, register/schedule walls):
//   0x00763ba0 family (15 sites, 91.2% -> raised to MATCH by passing a
//                   zero-initialised `ZeroArg` struct by value to the ctor)
//   0x00774680 family (3 sites, 98.6%): target `mov edx,[esp+4]; push edx` vs
//                   base `mov ecx,[esp+4]; push ecx` (register colouring)
//   0x00761c10 family (3 sites, 90.0%): target `mov eax,[esi+0xe0] ;
//                   mov eax,[eax+0x2c] ; lea ecx,[esi+0xe0] ; push edx ;
//                   call eax`, base keeps the pointer in EDX and folds the load
//                   into `[esi+0x10c]` with arg in EAX.
//   0x0076a8f0 / 0x0076ab80 families (6 sites, 86.4% / 85.5%): target computes
//                   `lea eax,[edx+ecx*4] ; mov edx,[ecx] ; mov [eax],edx`,
//                   base emits `mov [reg+idx*4],reg` directly.
//
// Compiler-generated thunks (no C++ spelling reproduces them):
//   11 x `sub ecx, N ; jmp <callee>`  (0x00765a30 and neighbours, 0x0077b7f0)
//       Base always emits `add ecx, -N` for a source-level base adjustment
//       (`((Base*)((char*)this - N))->g()`), never `sub ecx, N`.
//   3 x `mov eax,[ecx+0xe0] ; mov eax,[eax+0x10|0x18|0x1c] ; add ecx,0xe0 ; jmp eax`
//       (0x00760de0, 0x00761520, 0x00761540): virtual-base vcall thunks,
//       emitted only by the compiler for virtual inheritance.
//
// Register / schedule walls in reconstruction (not annotated):
//   0x00766650 61B (51-site family, best 86.8%): the allocator vtable slot is
//       loaded before the argument pushes in base (`mov edx,[edx+0x10]`) but
//       after them in the target (`mov eax,[edx+0x10] ; mov ecx,imm ; call eax`).
//   0x007602a0 56B (10-site family, best 11.4%): the flag word stays in EAX and
//       `this` in ECX across the TLS call in the target; base pushes ESI/EDI in
//       the prologue and moves `this` to EDI.
//   0x00760e40 18B (float CRT wrappers, best 44.0%): the target reuses the
//       incoming argument slot for the result spill (`fstp [esp+4]`), base
//       pushes a scratch slot (`push ecx ; fstp [esp]`).
// ---------------------------------------------------------------------------


// Residue: target `<nop>` vs base `mov [eax+0x6], cx` (register/schedule).
// FUNCTION: SpinTires.exe 0x0076c360 ?init_76c360@Rec65@exe_ab@@QAEPAU12@I@Z
Rec65* Rec65::init_76c360(u32 c) {
    m_14 = 0.0f;
    m_18 = 0.0f;
    m_6 = 1;
    m_20 = *(float*) 0x00c56e28;
    m_24 = *(float*) 0x00bf4c28;
    m_vfptr = (void*) 0x00c02d14;
    m_c = c;
    m_28 = 0;
    m_10 = 1;
    m_8 = 0;
    return this;
}

// ---------------------------------------------------------------------------
// Second-pass coverage additions.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00768e80 ?get_768e80@ByteAt0@exe_ab@@QBEIXZ
u32 ByteAt0::get_768e80() const {
    return m_0;
}

static __forceinline void init_vt_quad(VtQuadBase* p) {
    p->m_08 = (void*) 0x00bf64d4;
    p->m_0c = (void*) 0x00bf64ec;
    p->m_10 = (void*) 0x00bf6500;
    p->m_14 = (void*) 0x00bf64e0;
}

// FUNCTION: SpinTires.exe 0x007659d0 ?init_7659d0@VtQuad_7659d0@exe_ab@@QAEXH@Z
void VtQuad_7659d0::init_7659d0(int) {
    init_vt_quad(&m_base);
    m_base.m_vfptr = (void*) 0x00c02d98;
    m_base.m_08 = (void*) 0x00c02d8c;
    m_base.m_0c = (void*) 0x00c02d78;
    m_base.m_10 = (void*) 0x00c02d6c;
    m_base.m_14 = (void*) 0x00c02d60;
    m_30 = 0;
    m_34 = 0;
    m_38 = 0xffffffffu;
}

// FUNCTION: SpinTires.exe 0x00765ae0 ?init_765ae0@VtQuad_765ae0@exe_ab@@QAEXH@Z
void VtQuad_765ae0::init_765ae0(int) {
    m_38 = 0xffffffffu;
    m_30 = 0;
    m_34 = 0;
    m_40 = (void*) 0x00bfdbf0;
    init_vt_quad(&m_base);
    m_base.m_vfptr = (void*) 0x00c02e00;
    m_base.m_08 = (void*) 0x00c02df4;
    m_base.m_0c = (void*) 0x00c02de0;
    m_base.m_10 = (void*) 0x00c02dd4;
    m_base.m_14 = (void*) 0x00c02dc8;
    m_40 = (void*) 0x00c02da8;
}

// FUNCTION: SpinTires.exe 0x00775870 ?transform_775870@exe_ab@@YAXPBUTransformSrc@1@PAM1@Z
void transform_775870(const TransformSrc* src, float* out, float* out2) {
    for (int i = 0; i < 4; ++i) {
        out[i] = src->m_50[i] - src->m_40[i];
    }
    float w = src->m_50[3];
    for (int i = 0; i < 4; ++i) {
        out[i] *= w;
    }
    for (int i = 0; i < 4; ++i) {
        out2[i] = src->m_90[i] * w;
    }
}

// FUNCTION: SpinTires.exe 0x007796e0 ?init_7796e0@Rec20@exe_ab@@QAEXEEPBURec20Src@2@E@Z
void Rec20::init_7796e0(u8 a, u8 b, const Rec20Src* src, u8 d) {
    m_0 = a;
    m_1 = 0;
    m_2 = d;
    m_4 = b;
    m_6 = (u16) -1;
    m_10 = src->m_10;
    m_14 = src->m_14;
    m_18 = src->m_18;
    m_1c = src->m_1c;
}

// FUNCTION: SpinTires.exe 0x0077f380 ?reset_77f380@VtFlag_77f380@exe_ab@@QAEPAU12@H@Z
VtFlag_77f380* VtFlag_77f380::reset_77f380(int flag) {
    m_vfptr = (void*) 0x00bfdc38;
    if (!flag) {
        return this;
    }
    if (m_24 == *(double*) 0x00c56d58) {
        m_24 = 1.0f;
    }
    if (m_c0 == 0xffffffffu) {
        m_c0 = 4;
    }
    if (m_c4 == 0xffffffffu) {
        m_c4 = 0xc;
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0077f600 ?set_77f600@FlagsC8@exe_ab@@QAEXPAUHolder30@2@E@Z
void FlagsC8::set_77f600(Holder30* p, u8 v) {
    m_b2 = v;
    m_c6 = (v == 0);
    if (p && p->m_30) {
        float* q = ((Inner1C*) p->m_30)->m_1c;
        if (q) {
            q[0] = 0.0f;
            q[1] = 0.0f;
            q[2] = 0.0f;
            q[3] = 0.0f;
        }
    }
}

// FUNCTION: SpinTires.exe 0x00762c40 ?forward_762c40@Forward10@exe_ab@@QAEXH@Z
// RELOC: 0xa REL32 ?helper_8c5910@exe_ab@@YAXHPAX@Z
void Forward10::forward_762c40(int a) {
    helper_8c5910(a, (char*) this + 0x10);
}

// FUNCTION: SpinTires.exe 0x00762c60 ?forward_762c60@Forward10@exe_ab@@QAEXH@Z
// RELOC: 0xa REL32 ?helper_8c5b50@exe_ab@@YAXHPAX@Z
void Forward10::forward_762c60(int a) {
    helper_8c5b50(a, (char*) this + 0x10);
}

// FUNCTION: SpinTires.exe 0x00762c80 ?forward_762c80@Forward10@exe_ab@@QAEXH@Z
// RELOC: 0xa REL32 ?helper_8c5c90@exe_ab@@YAXHPAX@Z
void Forward10::forward_762c80(int a) {
    helper_8c5c90(a, (char*) this + 0x10);
}

// FUNCTION: SpinTires.exe 0x00762cc0 ?forward_762cc0@Forward10@exe_ab@@QAEXH@Z
// RELOC: 0xa REL32 ?helper_8c71e0@exe_ab@@YAXHPAX@Z
void Forward10::forward_762cc0(int a) {
    helper_8c71e0(a, (char*) this + 0x10);
}

// FUNCTION: SpinTires.exe 0x00774680 ?push3_774680@exe_ab@@YGXHH@Z
// RELOC: 0x10 REL32 ?helper_5bf070@exe_ab@@YGXPAXHH@Z
void __stdcall push3_774680(int a, int b) {
    helper_5bf070((void*) 0x00c9d034, a, b);
}

// FUNCTION: SpinTires.exe 0x007751d0 ?push3_7751d0@exe_ab@@YGXHH@Z
// RELOC: 0x10 REL32 ?helper_5bf070@exe_ab@@YGXPAXHH@Z
void __stdcall push3_7751d0(int a, int b) {
    helper_5bf070((void*) 0x00c9d034, a, b);
}

// FUNCTION: SpinTires.exe 0x00775ef0 ?push3_775ef0@exe_ab@@YGXHH@Z
// RELOC: 0x10 REL32 ?helper_775d80@exe_ab@@YGXPAXHH@Z
void __stdcall push3_775ef0(int a, int b) {
    helper_775d80((void*) 0x00c9d034, a, b);
}

// FUNCTION: SpinTires.exe 0x007607b0 ?recurse_7607b0@exe_ab@@YAXPAXH0@Z
// RELOC: 0x18 REL32 ?helper_760360@exe_ab@@YAXPAXHH0@Z
void recurse_7607b0(void* p, int n, void* q) {
    if (n > 1) {
        helper_760360(p, 0, n - 1, q);
    }
}

// FUNCTION: SpinTires.exe 0x0076ace0 ?recurse_76ace0@exe_ab@@YAXPAXH0@Z
// RELOC: 0x18 REL32 ?helper_76aa50@exe_ab@@YAXPAXHH0@Z
void recurse_76ace0(void* p, int n, void* q) {
    if (n > 1) {
        helper_76aa50(p, 0, n - 1, q);
    }
}

// FUNCTION: SpinTires.exe 0x00775420 ?recurse_775420@exe_ab@@YAXPAXH0@Z
// RELOC: 0x18 REL32 ?helper_774a20@exe_ab@@YAXPAXHH0@Z
void recurse_775420(void* p, int n, void* q) {
    if (n > 1) {
        helper_774a20(p, 0, n - 1, q);
    }
}

// FUNCTION: SpinTires.exe 0x00775440 ?recurse_775440@exe_ab@@YAXPAXH0@Z
// RELOC: 0x18 REL32 ?helper_774b00@exe_ab@@YAXPAXHH0@Z
void recurse_775440(void* p, int n, void* q) {
    if (n > 1) {
        helper_774b00(p, 0, n - 1, q);
    }
}

// FUNCTION: SpinTires.exe 0x00779ce0 ?recurse_779ce0@exe_ab@@YAXPAXH0@Z
// RELOC: 0x18 REL32 ?helper_7793e0@exe_ab@@YAXPAXHH0@Z
void recurse_779ce0(void* p, int n, void* q) {
    if (n > 1) {
        helper_7793e0(p, 0, n - 1, q);
    }
}

// FUNCTION: SpinTires.exe 0x00779d00 ?recurse_779d00@exe_ab@@YAXPAXH0@Z
// RELOC: 0x18 REL32 ?helper_7794e0@exe_ab@@YAXPAXHH0@Z
void recurse_779d00(void* p, int n, void* q) {
    if (n > 1) {
        helper_7794e0(p, 0, n - 1, q);
    }
}

// FUNCTION: SpinTires.exe 0x00762640 ?visit_762640@CapAt8@exe_ab@@QAEHPAXH@Z
// RELOC: 0x22 REL32 ?helper_5973d0@exe_ab@@YAHPAX0HH@Z
int CapAt8::visit_762640(void* a, int n) {
    u32 cap = m_cap & 0x3fffffffu;
    if ((int) cap < n) {
        int grown = (int) (cap + cap);
        int idx = (n < grown) ? grown : n;
        return helper_5973d0(a, this, idx, 0x10);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00774770 ?visit_774770@CapAt8@exe_ab@@QAEHPAXH@Z
// RELOC: 0x22 REL32 ?helper_5973d0@exe_ab@@YAHPAX0HH@Z
int CapAt8::visit_774770(void* a, int n) {
    u32 cap = m_cap & 0x3fffffffu;
    if ((int) cap < n) {
        int grown = (int) (cap + cap);
        int idx = (n < grown) ? grown : n;
        return helper_5973d0(a, this, idx, 0x70);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x0077b8a0 ?visit_77b8a0@CapAt8@exe_ab@@QAEHPAXH@Z
// RELOC: 0x22 REL32 ?helper_5973d0@exe_ab@@YAHPAX0HH@Z
int CapAt8::visit_77b8a0(void* a, int n) {
    u32 cap = m_cap & 0x3fffffffu;
    if ((int) cap < n) {
        int grown = (int) (cap + cap);
        int idx = (n < grown) ? grown : n;
        return helper_5973d0(a, this, idx, 0x4);
    }
    return 0;
}

// VtE0 slots +0x2c/+0x30/+0x38 are 4-byte single-inheritance __thiscall
// pointer-to-member-function values invoked on the embedded m_e0 (+0xe0);
// the pointer-to-member typedef must follow a complete (non-polymorphic)
// class or MSVC uses the 8-byte general representation.
struct VtE0PmfPtr;
struct VtE0PmfTable;
struct VtE0PmfPtr { VtE0PmfTable* m_vt; };
typedef void (__thiscall VtE0PmfPtr::*VtE0Pmf)(int);
struct VtE0PmfTable {
    u8 m_pad[0x2c];
    VtE0Pmf m_2c;
    VtE0Pmf m_30;
    u32 m_34;
    VtE0Pmf m_38;
};
DECOMP_OFFSET_ASSERT(VtE0PmfTable, m_2c, 0x2c);
DECOMP_OFFSET_ASSERT(VtE0PmfTable, m_30, 0x30);
DECOMP_OFFSET_ASSERT(VtE0PmfTable, m_38, 0x38);
struct OuterE0Pmf { u8 m_pad[0xe0]; VtE0PmfPtr m_e0; };
DECOMP_OFFSET_ASSERT(OuterE0Pmf, m_e0, 0xe0);

// FUNCTION: SpinTires.exe 0x00761c10 ?op_761c10@OuterE0@exe_ab@@QAEXH@Z
// RELOC: 0x1b REL32 ?helper_761b10@exe_ab@@YAXPAX@Z
void OuterE0::op_761c10(int a) {
    OuterE0Pmf* self = (OuterE0Pmf*)this;
    (self->m_e0.*self->m_e0.m_vt->m_2c)(a);
    helper_761b10(this);
}

// FUNCTION: SpinTires.exe 0x00761c40 ?op_761c40@OuterE0@exe_ab@@QAEXH@Z
// RELOC: 0x1b REL32 ?helper_761b10@exe_ab@@YAXPAX@Z
void OuterE0::op_761c40(int a) {
    OuterE0Pmf* self = (OuterE0Pmf*)this;
    (self->m_e0.*self->m_e0.m_vt->m_30)(a);
    helper_761b10(this);
}

// FUNCTION: SpinTires.exe 0x00761ca0 ?op_761ca0@OuterE0@exe_ab@@QAEXH@Z
// RELOC: 0x1b REL32 ?helper_761b10@exe_ab@@YAXPAX@Z
void OuterE0::op_761ca0(int a) {
    OuterE0Pmf* self = (OuterE0Pmf*)this;
    (self->m_e0.*self->m_e0.m_vt->m_38)(a);
    helper_761b10(this);
}

// FUNCTION: SpinTires.exe 0x00766e90 ?init_766e90@BigObj_766e90@exe_ab@@QAEPAU12@H@Z
// RELOC: 0x9 REL32 ?helper_767a80@exe_ab@@YGXH@Z
BigObj_766e90* BigObj_766e90::init_766e90(int a) {
    helper_767a80(a);
    m_88.init();
    m_94.init();
    m_vfptr = (void*) 0x00c03380;
    m_c0.init();
    return this;
}

// FUNCTION: SpinTires.exe 0x00766ff0 ?init_766ff0@BigObj_766e90@exe_ab@@QAEPAU12@H@Z
// RELOC: 0x9 REL32 ?helper_767a80@exe_ab@@YGXH@Z
BigObj_766e90* BigObj_766e90::init_766ff0(int a) {
    helper_767a80(a);
    m_88.init();
    m_94.init();
    m_vfptr = (void*) 0x00c0340c;
    m_150.init();
    return this;
}

// FUNCTION: SpinTires.exe 0x007670c0 ?init_7670c0@BigObj_766e90@exe_ab@@QAEPAU12@H@Z
// RELOC: 0x9 REL32 ?helper_767a80@exe_ab@@YGXH@Z
BigObj_766e90* BigObj_766e90::init_7670c0(int a) {
    helper_767a80(a);
    m_88.init();
    m_94.init();
    m_vfptr = (void*) 0x00c0345c;
    m_150.init();
    return this;
}

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

static inline ExeABAllocVtbl* ExeABAlloc() {
    ExeABTls* tls = (ExeABTls*) TlsGetValue(g_ExeAB_00CBA834);
    return tls->m_alloc->m_vtbl;
}

template <int Size>
static inline void tls_free(void* p) {
    ExeABAlloc()->m_free(p, Size);
}

// FUNCTION: SpinTires.exe 0x00765350 ?free_765350@exe_ab@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_ExeAB_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void free_765350(void* p) {
    if (p) {
        tls_free<0x40>(p);
    }
}

// FUNCTION: SpinTires.exe 0x00779af0 ?free_779af0@exe_ab@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_ExeAB_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void free_779af0(void* p) {
    if (p) {
        tls_free<0x8>(p);
    }
}

// FUNCTION: SpinTires.exe 0x00779b20 ?free_779b20@exe_ab@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_ExeAB_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void free_779b20(void* p) {
    if (p) {
        tls_free<0x8>(p);
    }
}

// FUNCTION: SpinTires.exe 0x00779b50 ?free_779b50@exe_ab@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_ExeAB_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void free_779b50(void* p) {
    if (p) {
        tls_free<0x8>(p);
    }
}

// FUNCTION: SpinTires.exe 0x0077b620 ?free_77b620@exe_ab@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_ExeAB_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void free_77b620(void* p) {
    if (p) {
        tls_free<0x18>(p);
    }
}

// FUNCTION: SpinTires.exe 0x0077b6a0 ?free_77b6a0@exe_ab@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_ExeAB_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void free_77b6a0(void* p) {
    if (p) {
        tls_free<0x90>(p);
    }
}

// FUNCTION: SpinTires.exe 0x0077b940 ?free_77b940@exe_ab@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_ExeAB_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void free_77b940(void* p) {
    if (p) {
        tls_free<0x50>(p);
    }
}

// FUNCTION: SpinTires.exe 0x00779b80 ?ctor_779b80@TlsCtorB@exe_ab@@QAEPAU12@_N@Z
// RELOC: 0x11 DIR32 _g_ExeAB_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
TlsCtorB* TlsCtorB::ctor_779b80(bool b) {
    m_vfptr = (void*) 0x00bfdb80;
    if (b & 1) {
        tls_free<0x8>(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00779bb0 ?ctor_779bb0@TlsCtorB@exe_ab@@QAEPAU12@_N@Z
// RELOC: 0x11 DIR32 _g_ExeAB_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
TlsCtorB* TlsCtorB::ctor_779bb0(bool b) {
    m_vfptr = (void*) 0x00bfdb80;
    if (b & 1) {
        tls_free<0x8>(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00779be0 ?ctor_779be0@TlsCtorB@exe_ab@@QAEPAU12@_N@Z
// RELOC: 0x11 DIR32 _g_ExeAB_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
TlsCtorB* TlsCtorB::ctor_779be0(bool b) {
    m_vfptr = (void*) 0x00bfdb80;
    if (b & 1) {
        tls_free<0x8>(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0077b650 ?ctor_77b650@TlsCtorB@exe_ab@@QAEPAU12@_N@Z
// RELOC: 0x11 DIR32 _g_ExeAB_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
TlsCtorB* TlsCtorB::ctor_77b650(bool b) {
    m_vfptr = (void*) 0x00c04fa4;
    if (b & 1) {
        tls_free<0x18>(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0077b6d0 ?ctor_77b6d0@TlsCtorB@exe_ab@@QAEPAU12@_N@Z
// RELOC: 0x11 DIR32 _g_ExeAB_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
TlsCtorB* TlsCtorB::ctor_77b6d0(bool b) {
    m_vfptr = (void*) 0x00c04fa4;
    if (b & 1) {
        tls_free<0x90>(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00760970 ?method_760970@TlsObjC@exe_ab@@QAEPAU12@_N@Z
// RELOC: 0x4 REL32 ?call_7608d0@TlsObjC@exe_ab@@QAEXXZ
// RELOC: 0x14 DIR32 _g_ExeAB_00CBA834
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
TlsObjC* TlsObjC::method_760970(bool b) {
    call_7608d0();
    if ((b & 1) && this) {
        tls_free<0x10>(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00767190 ?method_767190@TlsObjC@exe_ab@@QAEPAU12@_N@Z
// RELOC: 0x4 REL32 ?call_766cc0@TlsObjC@exe_ab@@QAEXXZ
// RELOC: 0x14 DIR32 _g_ExeAB_00CBA834
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
TlsObjC* TlsObjC::method_767190(bool b) {
    call_766cc0();
    if ((b & 1) && this) {
        tls_free<0x40>(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0077b970 ?method_77b970@TlsObjC@exe_ab@@QAEPAU12@_N@Z
// RELOC: 0x4 REL32 ?call_9133f0@TlsObjC@exe_ab@@QAEXXZ
// RELOC: 0x14 DIR32 _g_ExeAB_00CBA834
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
TlsObjC* TlsObjC::method_77b970(bool b) {
    call_9133f0();
    if ((b & 1) && this) {
        tls_free<0x50>(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0076a8f0 ?push_76a8f0@VecU32@exe_ab@@QAEXPAXPBI@Z
// RELOC: 0x19 REL32 ?helper_597460@exe_ab@@YAXPAX0H@Z
void VecU32::push_76a8f0(void* grow, const u32* p) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        helper_597460(grow, this, 4);
    }
    u32* slot = m_data + m_count;
    u32* const* slotView = &slot;
    **slotView = *p;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0077edd0 ?push_77edd0@VecU32@exe_ab@@QAEXPAXPBI@Z
// RELOC: 0x19 REL32 ?helper_597460@exe_ab@@YAXPAX0H@Z
void VecU32::push_77edd0(void* grow, const u32* p) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        helper_597460(grow, this, 4);
    }
    u32* slot = m_data + m_count;
    u32* const* slotView = &slot;
    **slotView = *p;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0077ee10 ?push_77ee10@VecU32@exe_ab@@QAEXPAXPBI@Z
// RELOC: 0x19 REL32 ?helper_597460@exe_ab@@YAXPAX0H@Z
void VecU32::push_77ee10(void* grow, const u32* p) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        helper_597460(grow, this, 4);
    }
    u32* slot = m_data + m_count;
    u32* const* slotView = &slot;
    **slotView = *p;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0076ab80 ?push_76ab80@VecU32@exe_ab@@QAEXPBI@Z
// RELOC: 0x19 REL32 ?helper_597460@exe_ab@@YAXPAX0H@Z
void VecU32::push_76ab80(const u32* p) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        helper_597460((void*) 0x00c9d034, this, 4);
    }
    u32* slot = m_data + m_count;
    u32* const* slotView = &slot;
    **slotView = *p;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0077ee50 ?push_77ee50@VecU32@exe_ab@@QAEXPBI@Z
// RELOC: 0x19 REL32 ?helper_597460@exe_ab@@YAXPAX0H@Z
void VecU32::push_77ee50(const u32* p) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        helper_597460((void*) 0x00c9d034, this, 4);
    }
    u32* slot = m_data + m_count;
    u32* const* slotView = &slot;
    **slotView = *p;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0077ee90 ?push_77ee90@VecU32@exe_ab@@QAEXPBI@Z
// RELOC: 0x19 REL32 ?helper_597460@exe_ab@@YAXPAX0H@Z
void VecU32::push_77ee90(const u32* p) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        helper_597460((void*) 0x00c9d034, this, 4);
    }
    u32* slot = m_data + m_count;
    u32* const* slotView = &slot;
    **slotView = *p;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x00763ba0 ?make_00763ba0@exe_ab@@YAHXZ
// RELOC: 0x11 REL32 ?ctor_782bb0@Aligned30@exe_ab@@QAEXUZeroArg@2@Z
int make_00763ba0() {
    Aligned30 obj;
    ZeroArg z = { 0 };
    obj.ctor_782bb0(z);
    return (int) obj.m_first;
}

// FUNCTION: SpinTires.exe 0x00763c20 ?make_00763c20@exe_ab@@YAHXZ
// RELOC: 0x11 REL32 ?ctor_79c770@Aligned40@exe_ab@@QAEXUZeroArg@2@@Z
int make_00763c20() {
    Aligned40 obj;
    ZeroArg z = { 0 };
    obj.ctor_79c770(z);
    return (int) obj.m_first;
}

// FUNCTION: SpinTires.exe 0x00763d20 ?make_00763d20@exe_ab@@YAHXZ
// RELOC: 0x11 REL32 ?ctor_79d380@Aligned30@exe_ab@@QAEXUZeroArg@2@@Z
int make_00763d20() {
    Aligned30 obj;
    ZeroArg z = { 0 };
    obj.ctor_79d380(z);
    return (int) obj.m_first;
}

// FUNCTION: SpinTires.exe 0x00763dd0 ?make_00763dd0@exe_ab@@YAHXZ
// RELOC: 0x11 REL32 ?ctor_77c6f0@Aligned60@exe_ab@@QAEXUZeroArg@2@@Z
int make_00763dd0() {
    Aligned60 obj;
    ZeroArg z = { 0 };
    obj.ctor_77c6f0(z);
    return (int) obj.m_first;
}

// FUNCTION: SpinTires.exe 0x00763e80 ?make_00763e80@exe_ab@@YAHXZ
// RELOC: 0x11 REL32 ?ctor_769370@Aligned20@exe_ab@@QAEXUZeroArg@2@@Z
int make_00763e80() {
    Aligned20 obj;
    ZeroArg z = { 0 };
    obj.ctor_769370(z);
    return (int) obj.m_first;
}

// FUNCTION: SpinTires.exe 0x00764370 ?make_00764370@exe_ab@@YAHXZ
// RELOC: 0x14 REL32 ?ctor_77f380@AlignedF0@exe_ab@@QAEXUZeroArg@2@@Z
int make_00764370() {
    AlignedF0 obj;
    ZeroArg z = { 0 };
    obj.ctor_77f380(z);
    return (int) obj.m_first;
}

// FUNCTION: SpinTires.exe 0x00764530 ?make_00764530@exe_ab@@YAHXZ
// RELOC: 0x11 REL32 ?ctor_765ae0@Aligned50@exe_ab@@QAEXUZeroArg@2@@Z
int make_00764530() {
    Aligned50 obj;
    ZeroArg z = { 0 };
    obj.ctor_765ae0(z);
    return (int) obj.m_first;
}

// FUNCTION: SpinTires.exe 0x00764570 ?make_00764570@exe_ab@@YAHXZ
// RELOC: 0x11 REL32 ?ctor_7659d0@Aligned40@exe_ab@@QAEXUZeroArg@2@@Z
int make_00764570() {
    Aligned40 obj;
    ZeroArg z = { 0 };
    obj.ctor_7659d0(z);
    return (int) obj.m_first;
}

// FUNCTION: SpinTires.exe 0x00764c30 ?make_00764c30@exe_ab@@YAHXZ
// RELOC: 0x14 REL32 ?ctor_766e90@AlignedD0@exe_ab@@QAEXUZeroArg@2@@Z
int make_00764c30() {
    AlignedD0 obj;
    ZeroArg z = { 0 };
    obj.ctor_766e90(z);
    return (int) obj.m_first;
}

// FUNCTION: SpinTires.exe 0x0077bb10 ?make_0077bb10@exe_ab@@YAHXZ
// RELOC: 0x11 REL32 ?ctor_7ba520@Aligned40@exe_ab@@QAEXUZeroArg@2@@Z
int make_0077bb10() {
    Aligned40 obj;
    ZeroArg z = { 0 };
    obj.ctor_7ba520(z);
    return (int) obj.m_first;
}

// FUNCTION: SpinTires.exe 0x00764090 ?make_00764090@exe_ab@@YAHXZ
// RELOC: 0x14 REL32 ?ctor_760ee0@Aligned220@exe_ab@@QAEXUZeroArg@2@@Z
int make_00764090() {
    Aligned220 obj;
    ZeroArg z = { 0 };
    obj.ctor_760ee0(z);
    return (int) obj.m_first;
}

// FUNCTION: SpinTires.exe 0x00764310 ?make_00764310@exe_ab@@YAHXZ
// RELOC: 0x14 REL32 ?ctor_753890@Aligned380@exe_ab@@QAEXUZeroArg@2@@Z
int make_00764310() {
    Aligned380 obj;
    ZeroArg z = { 0 };
    obj.ctor_753890(z);
    return (int) obj.m_first;
}

// FUNCTION: SpinTires.exe 0x007644d0 ?make_007644d0@exe_ab@@YAHXZ
// RELOC: 0x14 REL32 ?ctor_75f270@Aligned220@exe_ab@@QAEXUZeroArg@2@@Z
int make_007644d0() {
    Aligned220 obj;
    ZeroArg z = { 0 };
    obj.ctor_75f270(z);
    return (int) obj.m_first;
}

// FUNCTION: SpinTires.exe 0x00764c70 ?make_00764c70@exe_ab@@YAHXZ
// RELOC: 0x14 REL32 ?ctor_766ff0@Aligned160@exe_ab@@QAEXUZeroArg@2@@Z
int make_00764c70() {
    Aligned160 obj;
    ZeroArg z = { 0 };
    obj.ctor_766ff0(z);
    return (int) obj.m_first;
}

// FUNCTION: SpinTires.exe 0x00764cb0 ?make_00764cb0@exe_ab@@YAHXZ
// RELOC: 0x14 REL32 ?ctor_7670c0@Aligned160@exe_ab@@QAEXUZeroArg@2@@Z
int make_00764cb0() {
    Aligned160 obj;
    ZeroArg z = { 0 };
    obj.ctor_7670c0(z);
    return (int) obj.m_first;
}

// === W30 HARVEST START ===

// ---------------------------------------------------------------------------
// Wave 30: systematic twin harvest. Each function below is a standalone
// SpinTires.exe function whose instruction stream matches an already-MATCHed
// template elsewhere in the image, differing only in REL32 call/jump operands.
// DIR32 data references and IAT slots are pinned from the target byte stream.
// ---------------------------------------------------------------------------

extern "C" unsigned long g_TlsIdx_00CBA834; // SpinTires.exe 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" u32 g_exe_00bece58;  // SpinTires.exe 0x00bece58
extern "C" u32 g_exe_00c9d034;  // SpinTires.exe 0x00c9d034
extern "C" u32 g_exe_00c9d02c;  // SpinTires.exe 0x00c9d02c
extern "C" void* g_exe_00bf664c; // SpinTires.exe 0x00bf664c
extern "C" void* g_exe_00bf662c; // SpinTires.exe 0x00bf662c
extern "C" float g_exe_00c56dc8; // SpinTires.exe 0x00c56dc8

struct W30_TlsVtable28;
struct W30_TlsObj28 {
    W30_TlsVtable28* m_vt;
    void* Set(short arg);
    void Notify(void* p, u16 w);
};
struct W30_TlsVtable28 {
    u8 m_pad00[4];
    void* (__thiscall W30_TlsObj28::*m_set)(short);        // +0x04
    void (__thiscall W30_TlsObj28::*m_notify)(void*, u16); // +0x08
};
DECOMP_OFFSET_ASSERT(W30_TlsVtable28, m_set, 0x04);
DECOMP_OFFSET_ASSERT(W30_TlsVtable28, m_notify, 0x08);
struct W30_TlsContext28 {
    u8 m_pad00[0x2c];
    W30_TlsObj28* m_obj; // +0x2c
};
DECOMP_OFFSET_ASSERT(W30_TlsContext28, m_obj, 0x2c);
struct W30_TlsVtbl4 { void* m_pad0; u8* (__stdcall *slot1)(u32 p); };
struct W30_TlsHolder4 { W30_TlsVtbl4* m_vt; };
struct W30_AllocVt8 {
    virtual void P0() {} virtual void P1() {}
    virtual void Free(void* p, u32 size) = 0;
};
struct W30_TlsBlock4 { u8 m_pad00[0x2c]; W30_TlsHolder4* m_holder; };
DECOMP_OFFSET_ASSERT(W30_TlsBlock4, m_holder, 0x2c);
struct W30_GlobalAlloc28 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p, u32 size);
};
struct W30_GlobVec28 {
    u8* m_first; // +0x00
    int m_count; // +0x04
    u32 m_cap;   // +0x08
};
DECOMP_OFFSET_ASSERT(W30_GlobVec28, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_GlobVec28, m_cap, 0x08);
struct W30_DeallocVtbl28 { u8 m_pad00[0x10]; void (__thiscall *m_dealloc)(void*, void*, u32); };
DECOMP_OFFSET_ASSERT(W30_DeallocVtbl28, m_dealloc, 0x10);

inline void W30_NotifyTls28(void* p) {
    W30_TlsContext28* ctx = (W30_TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    W30_TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
inline void W30_SetTls28(u32 p) {
    W30_TlsBlock4* b = (W30_TlsBlock4*)TlsGetValue(g_TlsIdx_00CBA834);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}
inline void W30_FreeTlsFlag28(void* self) {
    W30_TlsContext28* tb = (W30_TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    W30_TlsObj28* obj = tb->m_obj;
    (obj->*obj->m_vt->m_notify)(self, *(u16*)((char*)self + 4));
}
inline void W30_ReleaseGlob4(W30_GlobVec28* v) {
    v->m_count = 0;
    u32 cap = v->m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_GlobalAlloc28*)&g_exe_00c9d034)->Free(v->m_first, (cap & 0x3fffffffu) * 4);
    }
    v->m_first = 0;
    v->m_cap = 0x80000000u;
}
struct W30_BufAlloc {
    virtual void Pad0() {} virtual void Pad1() {} virtual void Pad2() {}
    virtual void* Alloc(int* bytes) = 0;
    virtual void Free(void* ptr, u32 bytes) = 0;
};
struct W30_RelVecAlloc {
    virtual void Pad0() {} virtual void Pad1() {} virtual void Pad2() {}
    virtual void Deallocate(void* ptr, u32 bytes) = 0;
};
struct W30_RelVecAlloc4 {
    virtual void Pad0() {} virtual void Pad1() {} virtual void Pad2() {} virtual void Pad3() {}
    virtual void Deallocate(void* ptr, u32 bytes) = 0;
};
struct W30_Elem8 { u32 m_a; u32 m_b; };
struct W30_Elem12 { u32 m_v[3]; };
struct W30_ZeroArg { int m_zero; };
extern "C" int __cdecl W30_Callee_5973d0(void*, void*, int, int);
extern "C" void __fastcall W30_Callee_5953e0(void* p);
struct W30_PayloadByte {
    void* m_vtbl; // +0x00
    u8 m_flag;    // +0x04
    int m_value;  // +0x08
};
DECOMP_OFFSET_ASSERT(W30_PayloadByte, m_flag, 0x04);
DECOMP_OFFSET_ASSERT(W30_PayloadByte, m_value, 0x08);
struct W30_PayloadFloat {
    void* m_vtbl; // +0x00
    float m_f;    // +0x04
    u32 m_value;  // +0x08
};
DECOMP_OFFSET_ASSERT(W30_PayloadFloat, m_f, 0x04);
DECOMP_OFFSET_ASSERT(W30_PayloadFloat, m_value, 0x08);


// Opaque cdecl callees (pinned by REL32 from the target stream).
extern "C" void __cdecl W30_Callee_597460(...);
extern "C" void __cdecl W30_Callee_7927a0(...);


template<u32 Off> struct W30_AdjBaseA { char m_pad[Off - 4]; virtual void Method(); };
template<u32 Off> struct W30_AdjBaseB { virtual void Method(); };


// FUNCTION: SpinTires.exe 0x00760040 _FUN_760040 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_760040(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00760070 ?ConstructVt@W30_CtorVt_760070@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_760070 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_760070, m_size, 0x04);
void* W30_CtorVt_760070::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00760120 ?ConstructVt@W30_CtorVt_760120@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_760120 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_760120, m_size, 0x04);
void* W30_CtorVt_760120::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007601d0 ?ConstructVt@W30_CtorVt_7601d0@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_7601d0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_7601d0, m_size, 0x04);
void* W30_CtorVt_7601d0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00760260 ?Resize@W30_ResizeVec_760260@exe_ab@@QAEXH@Z size=53
// RELOC: 0x26 REL32 _W30_Callee_5973d0
struct W30_ResizeVec_760260 { u8 m_pad[4]; int m_size; u32 m_cap; void Resize(int newSize); };
DECOMP_OFFSET_ASSERT(W30_ResizeVec_760260, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_ResizeVec_760260, m_cap, 0x08);
void W30_ResizeVec_760260::Resize(int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) {
            next = newSize;
        }
        W30_Callee_5973d0((void*)0x00c9d034, this, next, 4);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x007607d0 ?Release@W30_RelVec_7607d0@exe_ab@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
struct W30_RelVec_7607d0 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_7607d0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_7607d0, m_cap, 0x08);
void W30_RelVec_7607d0::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 16);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00760810 ?Release@W30_RelVec_760810@exe_ab@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
struct W30_RelVec_760810 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_760810, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_760810, m_cap, 0x08);
void W30_RelVec_760810::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 16);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00760a80 ?Construct@W30_FlagCtor_760a80@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7609b0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7609b0(void* self);
struct W30_FlagCtor_760a80 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_760a80, m_size, 0x04);
void* W30_FlagCtor_760a80::Construct(bool freeBlock) {
    FUN_7609b0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00760b00 ?Construct@W30_FlagCtor_760b00@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_75f3d0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_75f3d0(void* self);
struct W30_FlagCtor_760b00 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_760b00, m_size, 0x04);
void* W30_FlagCtor_760b00::Construct(bool freeBlock) {
    FUN_75f3d0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00760e40 ?sqrt_760e40@exe_ab@@YAMM@Z size=18
float __cdecl sqrt_760e40(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007628d0 ?Construct@W30_FlagCtor_7628d0@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @W30_Callee_760f00@4
// RELOC: 0x4 REL32 _W30_Callee_760f00
extern "C" void __fastcall W30_Callee_760f00(void* self);
struct W30_FlagCtor_7628d0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7628d0, m_size, 0x04);
void* W30_FlagCtor_7628d0::Construct(bool freeBlock) {
    W30_Callee_760f00(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007636e0 _FUN_7636e0 size=5
// RELOC: 0x1 REL32 _W30_Callee_7927a0
extern "C" void __cdecl FUN_7636e0(void) { W30_Callee_7927a0(); }

// FUNCTION: SpinTires.exe 0x007651e0 ?ConstructVt@W30_CtorVt_7651e0@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_7651e0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_7651e0, m_size, 0x04);
void* W30_CtorVt_7651e0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765250 ?ConstructVt@W30_CtorVt_765250@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_765250 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_765250, m_size, 0x04);
void* W30_CtorVt_765250::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007653c0 ?ConstructVt@W30_CtorVt_7653c0@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_7653c0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_7653c0, m_size, 0x04);
void* W30_CtorVt_7653c0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765440 ?ConstructVt@W30_CtorVt_765440@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_765440 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_765440, m_size, 0x04);
void* W30_CtorVt_765440::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007654d0 ?ConstructVt@W30_CtorVt_7654d0@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_7654d0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_7654d0, m_size, 0x04);
void* W30_CtorVt_7654d0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765530 ?ConstructVt@W30_CtorVt_765530@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_765530 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_765530, m_size, 0x04);
void* W30_CtorVt_765530::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765590 ?ConstructVt@W30_CtorVt_765590@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_765590 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_765590, m_size, 0x04);
void* W30_CtorVt_765590::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765620 ?ConstructVt@W30_CtorVt_765620@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_765620 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_765620, m_size, 0x04);
void* W30_CtorVt_765620::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765690 ?ConstructVt@W30_CtorVt_765690@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_765690 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_765690, m_size, 0x04);
void* W30_CtorVt_765690::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765790 ?Construct@W30_FlagCtor_765790@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_76c200@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_76c200(void* self);
struct W30_FlagCtor_765790 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_765790, m_size, 0x04);
void* W30_FlagCtor_765790::Construct(bool freeBlock) {
    FUN_76c200(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765960 ?ConstructVt@W30_CtorVt_765960@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_765960 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_765960, m_size, 0x04);
void* W30_CtorVt_765960::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765a30 ?Method@W30_Adj_765a30@exe_ab@@W7AEXXZ size=8
// RELOC: 0x4 REL32 @W30_Callee_765aa0@4
extern "C" void __fastcall W30_Callee_765aa0(void* self);
struct W30_Adj_765a30 : W30_AdjBaseA<8>, W30_AdjBaseB<8> {
    void Method();
};
void W30_Adj_765a30::Method() { W30_Callee_765aa0(this); }
W30_Adj_765a30 g_W30_Adj_765a30;

// FUNCTION: SpinTires.exe 0x00765a40 ?Method@W30_Adj_765a40@exe_ab@@WM@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_765aa0@4
extern "C" void __fastcall FUN_765aa0(void* self);
struct W30_Adj_765a40 : W30_AdjBaseA<12>, W30_AdjBaseB<12> {
    void Method();
};
void W30_Adj_765a40::Method() { FUN_765aa0(this); }
W30_Adj_765a40 g_W30_Adj_765a40;

// FUNCTION: SpinTires.exe 0x00765a50 ?Method@W30_Adj_765a50@exe_ab@@WBA@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_765aa0@4
extern "C" void __fastcall FUN_765aa0(void* self);
struct W30_Adj_765a50 : W30_AdjBaseA<16>, W30_AdjBaseB<16> {
    void Method();
};
void W30_Adj_765a50::Method() { FUN_765aa0(this); }
W30_Adj_765a50 g_W30_Adj_765a50;

// FUNCTION: SpinTires.exe 0x00765a60 ?Method@W30_Adj_765a60@exe_ab@@WBE@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_765aa0@4
extern "C" void __fastcall FUN_765aa0(void* self);
struct W30_Adj_765a60 : W30_AdjBaseA<20>, W30_AdjBaseB<20> {
    void Method();
};
void W30_Adj_765a60::Method() { FUN_765aa0(this); }
W30_Adj_765a60 g_W30_Adj_765a60;

// FUNCTION: SpinTires.exe 0x00765aa0 ?Construct@W30_FlagCtor_765aa0@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_79dd30@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_79dd30(void* self);
struct W30_FlagCtor_765aa0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_765aa0, m_size, 0x04);
void* W30_FlagCtor_765aa0::Construct(bool freeBlock) {
    FUN_79dd30(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765b40 ?Method@W30_Adj_765b40@exe_ab@@WBE@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_765bc0@4
extern "C" void __fastcall FUN_765bc0(void* self);
struct W30_Adj_765b40 : W30_AdjBaseA<20>, W30_AdjBaseB<20> {
    void Method();
};
void W30_Adj_765b40::Method() { FUN_765bc0(this); }
W30_Adj_765b40 g_W30_Adj_765b40;

// FUNCTION: SpinTires.exe 0x00765b50 ?Method@W30_Adj_765b50@exe_ab@@WEA@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_765bc0@4
extern "C" void __fastcall FUN_765bc0(void* self);
struct W30_Adj_765b50 : W30_AdjBaseA<64>, W30_AdjBaseB<64> {
    void Method();
};
void W30_Adj_765b50::Method() { FUN_765bc0(this); }
W30_Adj_765b50 g_W30_Adj_765b50;

// FUNCTION: SpinTires.exe 0x00765b60 ?Method@W30_Adj_765b60@exe_ab@@W7AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_765bc0@4
extern "C" void __fastcall FUN_765bc0(void* self);
struct W30_Adj_765b60 : W30_AdjBaseA<8>, W30_AdjBaseB<8> {
    void Method();
};
void W30_Adj_765b60::Method() { FUN_765bc0(this); }
W30_Adj_765b60 g_W30_Adj_765b60;

// FUNCTION: SpinTires.exe 0x00765b70 ?Method@W30_Adj_765b70@exe_ab@@WM@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_765bc0@4
extern "C" void __fastcall FUN_765bc0(void* self);
struct W30_Adj_765b70 : W30_AdjBaseA<12>, W30_AdjBaseB<12> {
    void Method();
};
void W30_Adj_765b70::Method() { FUN_765bc0(this); }
W30_Adj_765b70 g_W30_Adj_765b70;

// FUNCTION: SpinTires.exe 0x00765b80 ?Method@W30_Adj_765b80@exe_ab@@WBA@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_765bc0@4
extern "C" void __fastcall FUN_765bc0(void* self);
struct W30_Adj_765b80 : W30_AdjBaseA<16>, W30_AdjBaseB<16> {
    void Method();
};
void W30_Adj_765b80::Method() { FUN_765bc0(this); }
W30_Adj_765b80 g_W30_Adj_765b80;

// FUNCTION: SpinTires.exe 0x00765bc0 ?Construct@W30_FlagCtor_765bc0@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_79ebc0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_79ebc0(void* self);
struct W30_FlagCtor_765bc0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_765bc0, m_size, 0x04);
void* W30_FlagCtor_765bc0::Construct(bool freeBlock) {
    FUN_79ebc0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765c30 ?ConstructVt@W30_CtorVt_765c30@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_765c30 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_765c30, m_size, 0x04);
void* W30_CtorVt_765c30::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765cd0 ?ConstructVt@W30_CtorVt_765cd0@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_765cd0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_765cd0, m_size, 0x04);
void* W30_CtorVt_765cd0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765d40 ?ConstructVt@W30_CtorVt_765d40@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_765d40 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_765d40, m_size, 0x04);
void* W30_CtorVt_765d40::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765da0 ?Construct@W30_FlagCtor_765da0@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_77f5e0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_77f5e0(void* self);
struct W30_FlagCtor_765da0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_765da0, m_size, 0x04);
void* W30_FlagCtor_765da0::Construct(bool freeBlock) {
    FUN_77f5e0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765e40 ?Construct@W30_FlagCtor_765e40@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_79feb0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_79feb0(void* self);
struct W30_FlagCtor_765e40 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_765e40, m_size, 0x04);
void* W30_FlagCtor_765e40::Construct(bool freeBlock) {
    FUN_79feb0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765ee0 ?ConstructVt@W30_CtorVt_765ee0@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_765ee0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_765ee0, m_size, 0x04);
void* W30_CtorVt_765ee0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765f40 ?Construct@W30_FlagCtor_765f40@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_780190@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_780190(void* self);
struct W30_FlagCtor_765f40 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_765f40, m_size, 0x04);
void* W30_FlagCtor_765f40::Construct(bool freeBlock) {
    FUN_780190(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00765fe0 ?ConstructVt@W30_CtorVt_765fe0@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_765fe0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_765fe0, m_size, 0x04);
void* W30_CtorVt_765fe0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00766060 ?Construct@W30_FlagCtor_766060@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_780fe0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_780fe0(void* self);
struct W30_FlagCtor_766060 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_766060, m_size, 0x04);
void* W30_FlagCtor_766060::Construct(bool freeBlock) {
    FUN_780fe0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00766100 ?ConstructVt@W30_CtorVt_766100@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_766100 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_766100, m_size, 0x04);
void* W30_CtorVt_766100::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00766170 ?ConstructVt@W30_CtorVt_766170@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_766170 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_766170, m_size, 0x04);
void* W30_CtorVt_766170::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00766210 ?ConstructVt@W30_CtorVt_766210@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_766210 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_766210, m_size, 0x04);
void* W30_CtorVt_766210::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007662b0 ?ConstructVt@W30_CtorVt_7662b0@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_7662b0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_7662b0, m_size, 0x04);
void* W30_CtorVt_7662b0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00766370 ?ConstructVt@W30_CtorVt_766370@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_766370 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_766370, m_size, 0x04);
void* W30_CtorVt_766370::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00766410 ?ConstructVt@W30_CtorVt_766410@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_766410 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_766410, m_size, 0x04);
void* W30_CtorVt_766410::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00766450 ?ReleaseWithAlloc@W30_BufVec_766450@exe_ab@@QAEXPAX@Z size=58
struct W30_BufVec_766450 {
    void* m_data; int m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W30_BufVec_766450, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_BufVec_766450, m_cap, 0x08);
void W30_BufVec_766450::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtbl28* vt = *(W30_DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00766490 ?ReleaseWithAlloc@W30_BufVec_766490@exe_ab@@QAEXPAX@Z size=58
struct W30_BufVec_766490 {
    void* m_data; int m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W30_BufVec_766490, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_BufVec_766490, m_cap, 0x08);
void W30_BufVec_766490::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtbl28* vt = *(W30_DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007664d0 ?ReleaseWithAlloc@W30_BufVec_7664d0@exe_ab@@QAEXPAX@Z size=58
struct W30_BufVec_7664d0 {
    void* m_data; int m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W30_BufVec_7664d0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_BufVec_7664d0, m_cap, 0x08);
void W30_BufVec_7664d0::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtbl28* vt = *(W30_DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00766510 ?ReleaseWithAlloc@W30_BufVec_766510@exe_ab@@QAEXPAX@Z size=58
struct W30_BufVec_766510 {
    void* m_data; int m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W30_BufVec_766510, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_BufVec_766510, m_cap, 0x08);
void W30_BufVec_766510::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtbl28* vt = *(W30_DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00766550 ?ReleaseWithAlloc@W30_TagBufVec_766550@exe_ab@@QAEXPAX@Z size=60
struct W30_TagBufVec_766550 {
    void* m_data; int m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W30_TagBufVec_766550, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_TagBufVec_766550, m_cap, 0x08);
void W30_TagBufVec_766550::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtbl28* vt = *(W30_DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00766590 ?ReleaseWithAlloc@W30_BufVec_766590@exe_ab@@QAEXPAX@Z size=58
struct W30_BufVec_766590 {
    void* m_data; int m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W30_BufVec_766590, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_BufVec_766590, m_cap, 0x08);
void W30_BufVec_766590::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtbl28* vt = *(W30_DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007665d0 ?ReleaseWithAlloc@W30_BufVec_7665d0@exe_ab@@QAEXPAX@Z size=58
struct W30_BufVec_7665d0 {
    void* m_data; int m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W30_BufVec_7665d0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_BufVec_7665d0, m_cap, 0x08);
void W30_BufVec_7665d0::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtbl28* vt = *(W30_DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00766650 @FUN_766650@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_766650(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x00766690 @FUN_766690@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_766690(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007666d0 @FUN_7666d0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7666d0(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x00766710 @FUN_766710@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_766710(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x00766750 ?Release@W30_RelVec_766750@exe_ab@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_RelVec_766750 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_766750, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_766750, m_cap, 0x08);
void W30_RelVec_766750::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00766790 @FUN_766790@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_766790(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007667d0 @FUN_7667d0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7667d0(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x00766850 @FUN_766850@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_766850(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x00766890 @FUN_766890@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_766890(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007668d0 @FUN_7668d0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7668d0(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x00766910 @FUN_766910@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_766910(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x00766950 ?Release@W30_RelVec_766950@exe_ab@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_RelVec_766950 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_766950, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_766950, m_cap, 0x08);
void W30_RelVec_766950::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00766990 @FUN_766990@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_766990(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007669d0 @FUN_7669d0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7669d0(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x00766a60 ?Construct@W30_FlagCtor_766a60@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_768d40@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_768d40(void* self);
struct W30_FlagCtor_766a60 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_766a60, m_size, 0x04);
void* W30_FlagCtor_766a60::Construct(bool freeBlock) {
    FUN_768d40(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00766be0 ?Construct@W30_FlagCtor_766be0@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7a51e0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7a51e0(void* self);
struct W30_FlagCtor_766be0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_766be0, m_size, 0x04);
void* W30_FlagCtor_766be0::Construct(bool freeBlock) {
    FUN_7a51e0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00766c80 ?Construct@W30_FlagCtor_766c80@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7908c0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7908c0(void* self);
struct W30_FlagCtor_766c80 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_766c80, m_size, 0x04);
void* W30_FlagCtor_766c80::Construct(bool freeBlock) {
    FUN_7908c0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00766d90 ?Construct@W30_FlagCtor_766d90@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_766ae0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_766ae0(void* self);
struct W30_FlagCtor_766d90 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_766d90, m_size, 0x04);
void* W30_FlagCtor_766d90::Construct(bool freeBlock) {
    FUN_766ae0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00766e50 ?Construct@W30_FlagCtor_766e50@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7927a0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7927a0(void* self);
struct W30_FlagCtor_766e50 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_766e50, m_size, 0x04);
void* W30_FlagCtor_766e50::Construct(bool freeBlock) {
    FUN_7927a0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00766ef0 ?Construct@W30_FlagCtor_766ef0@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_76a250@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_76a250(void* self);
struct W30_FlagCtor_766ef0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_766ef0, m_size, 0x04);
void* W30_FlagCtor_766ef0::Construct(bool freeBlock) {
    FUN_76a250(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00766fb0 ?Construct@W30_FlagCtor_766fb0@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7927a0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7927a0(void* self);
struct W30_FlagCtor_766fb0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_766fb0, m_size, 0x04);
void* W30_FlagCtor_766fb0::Construct(bool freeBlock) {
    FUN_7927a0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00767080 ?Construct@W30_FlagCtor_767080@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7a5ac0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7a5ac0(void* self);
struct W30_FlagCtor_767080 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_767080, m_size, 0x04);
void* W30_FlagCtor_767080::Construct(bool freeBlock) {
    FUN_7a5ac0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00767150 ?Construct@W30_FlagCtor_767150@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7a67b0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7a67b0(void* self);
struct W30_FlagCtor_767150 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_767150, m_size, 0x04);
void* W30_FlagCtor_767150::Construct(bool freeBlock) {
    FUN_7a67b0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00767310 ?Construct@W30_FlagCtor_767310@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @W30_Callee_767290@4
// RELOC: 0x4 REL32 _W30_Callee_767290
extern "C" void __fastcall W30_Callee_767290(void* self);
struct W30_FlagCtor_767310 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_767310, m_size, 0x04);
void* W30_FlagCtor_767310::Construct(bool freeBlock) {
    W30_Callee_767290(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00767c90 ?F@W30_PushSlot_767c90@exe_ab@@QAEPAEPAUW30_BufAlloc@2@@Z size=50
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushSlot_767c90 { u8* m_first; int m_count; u32 m_cap; u8* F(W30_BufAlloc* alloc); };
DECOMP_OFFSET_ASSERT(W30_PushSlot_767c90, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushSlot_767c90, m_cap, 0x08);
u8* W30_PushSlot_767c90::F(W30_BufAlloc* alloc) {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(alloc, this, 16);
    }
    u8* p = m_first + m_count * 16;
    ++m_count;
    return p;
}

// FUNCTION: SpinTires.exe 0x00767cd0 ?F@W30_PushSlot_767cd0@exe_ab@@QAEPAEXZ size=48
// RELOC: 0x19 REL32 _W30_Callee_597460
// RELOC: 0x14 DIR32 _g_exe_00c9d034
struct W30_PushSlot_767cd0 { u8* m_first; int m_count; u32 m_cap; u8* F(); };
DECOMP_OFFSET_ASSERT(W30_PushSlot_767cd0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushSlot_767cd0, m_cap, 0x08);
u8* W30_PushSlot_767cd0::F() {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(&g_exe_00c9d034, this, 16);
    }
    u8* p = m_first + m_count * 16;
    ++m_count;
    return p;
}

// FUNCTION: SpinTires.exe 0x00769170 ?Construct@W30_FlagCtor_769170@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_769080@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_769080(void* self);
struct W30_FlagCtor_769170 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_769170, m_size, 0x04);
void* W30_FlagCtor_769170::Construct(bool freeBlock) {
    FUN_769080(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00769470 ?Construct@W30_FlagCtor_769470@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_769240@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_769240(void* self);
struct W30_FlagCtor_769470 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_769470, m_size, 0x04);
void* W30_FlagCtor_769470::Construct(bool freeBlock) {
    FUN_769240(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00769a30 ?sqrt_769a30@exe_ab@@YAMM@Z size=18
float __cdecl sqrt_769a30(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x0076a660 ?F@W30_SReserve_76a660@exe_ab@@QAEIPAUW30_SResReq_76a660@2@@Z size=50
struct W30_SResReq_76a660 { u32 m_count; };
struct W30_SResAlloc_76a660 {
    virtual void P0() {} virtual void P1() {} virtual void P2() {}
    virtual u32 DoReserve(int* bytes) = 0;
};
struct W30_SReserve_76a660 : W30_SResAlloc_76a660 {
    u32 F(W30_SResReq_76a660* req);
};
u32 W30_SReserve_76a660::F(W30_SResReq_76a660* req) {
    int bytes = req->m_count * 4;
    u32 ret = DoReserve(&bytes);
    req->m_count = bytes / 4;
    return ret;
}

// FUNCTION: SpinTires.exe 0x0076a6e0 ?F@W30_SReserve_76a6e0@exe_ab@@QAEIPAUW30_SResReq_76a6e0@2@@Z size=50
struct W30_SResReq_76a6e0 { u32 m_count; };
struct W30_SResAlloc_76a6e0 {
    virtual void P0() {} virtual void P1() {} virtual void P2() {}
    virtual u32 DoReserve(int* bytes) = 0;
};
struct W30_SReserve_76a6e0 : W30_SResAlloc_76a6e0 {
    u32 F(W30_SResReq_76a6e0* req);
};
u32 W30_SReserve_76a6e0::F(W30_SResReq_76a6e0* req) {
    int bytes = req->m_count * 4;
    u32 ret = DoReserve(&bytes);
    req->m_count = bytes / 4;
    return ret;
}

// FUNCTION: SpinTires.exe 0x0076ada0 ?sqrt_76ada0@exe_ab@@YAMM@Z size=18
float __cdecl sqrt_76ada0(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x0076adc0 ?rsqrt_76adc0@exe_ab@@YAMM@Z size=30
float __cdecl rsqrt_76adc0(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x0076adf0 ?sqrt_76adf0@exe_ab@@YAMM@Z size=18
float __cdecl sqrt_76adf0(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x0076c0f0 ?sqrt_76c0f0@exe_ab@@YAMM@Z size=18
float __cdecl sqrt_76c0f0(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x0076c150 ?sqrt_76c150@exe_ab@@YAMM@Z size=18
float __cdecl sqrt_76c150(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x0076c170 ?rsqrt_76c170@exe_ab@@YAMM@Z size=30
float __cdecl rsqrt_76c170(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x00775020 ?Go@W30_GlobalRel_775020@exe_ab@@QAEXXZ size=21
// RELOC: 0x9 REL32 _W30_Callee_5bf2e0@4
// RELOC: 0x11 REL32 ?Method@W30_GlobalRel_775020@exe_ab@@QAEXXZ
// RELOC: 0x9 REL32 _W30_Callee_5bf2e0
extern "C" void __stdcall W30_Callee_5bf2e0(void* alloc);
struct W30_GlobalRel_775020 { void Method(); void Go(); };
void W30_GlobalRel_775020::Go() {
    W30_Callee_5bf2e0((void*)0x00c9d034);
    Method();
}

// FUNCTION: SpinTires.exe 0x00775040 ?Go@W30_GlobalRel_775040@exe_ab@@QAEXXZ size=21
// RELOC: 0x9 REL32 _W30_Callee_5bf2e0@4
// RELOC: 0x11 REL32 ?Method@W30_GlobalRel_775040@exe_ab@@QAEXXZ
// RELOC: 0x9 REL32 _W30_Callee_5bf2e0
extern "C" void __stdcall W30_Callee_5bf2e0(void* alloc);
struct W30_GlobalRel_775040 { void Method(); void Go(); };
void W30_GlobalRel_775040::Go() {
    W30_Callee_5bf2e0((void*)0x00c9d034);
    Method();
}

// FUNCTION: SpinTires.exe 0x00775360 _FUN_775360 size=70
// RELOC: 0x41 REL32 ?Alloc@W30_TlsAlloc_775360@exe_ab@@QAEXPAXI@Z
struct W30_TlsAlloc2_775360 {
    u8 m_pad[8]; u32 m_limit; u32 m_cur; u8 m_pad2[4]; u32 m_14;
    void Alloc(void* p, u32 alignedSz);
};
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2_775360, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2_775360, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2_775360, m_14, 0x14);
extern "C" void __cdecl FUN_775360(void* p, u32 n) {
    W30_TlsAlloc2_775360* b = (W30_TlsAlloc2_775360*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 sz = (n * 4 + 0x7f) & 0xffffff80u;
    u32 asz = (sz + 0xf) & 0xfffffff0u;
    if ((int)sz > (int)b->m_limit || (u32)((char*)p + asz) != b->m_cur || b->m_14 == (u32)p) {
        b->Alloc(p, asz);
        return;
    }
    b->m_cur = (u32)p;
}

// FUNCTION: SpinTires.exe 0x007753c0 ?MakeRoom@W30_MakeRoomAlloc_7753c0@exe_ab@@QAEPAUW30_Elem8@2@PAX@Z size=48
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_MakeRoomAlloc_7753c0 { W30_Elem8* m_first; int m_count; u32 m_cap; W30_Elem8* MakeRoom(void* alloc); };
DECOMP_OFFSET_ASSERT(W30_MakeRoomAlloc_7753c0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_MakeRoomAlloc_7753c0, m_cap, 0x08);
W30_Elem8* W30_MakeRoomAlloc_7753c0::MakeRoom(void* alloc) {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(alloc, this, 8);
    }
    return &m_first[m_count++];
}

// FUNCTION: SpinTires.exe 0x00775460 ?push@W30_Vec12_775460@exe_ab@@QAEPAUW30_Elem12@2@ABU32@@Z size=51
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_Vec12_775460 { W30_Elem12* m_data; int m_size; u32 m_cap; W30_Elem12* push(const W30_Elem12& value); };
DECOMP_OFFSET_ASSERT(W30_Vec12_775460, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_Vec12_775460, m_cap, 0x08);
W30_Elem12* W30_Vec12_775460::push(const W30_Elem12& value) {
    if (m_size == (m_cap & 0x3fffffff)) {
        W30_Callee_597460(&value, this, 12);
    }
    W30_Elem12* result = &m_data[m_size];
    ++m_size;
    return result;
}

// FUNCTION: SpinTires.exe 0x00775580 _FUN_775580 size=70
// RELOC: 0x41 REL32 ?Alloc@W30_TlsAlloc_775580@exe_ab@@QAEXPAXI@Z
struct W30_TlsAlloc2_775580 {
    u8 m_pad[8]; u32 m_limit; u32 m_cur; u8 m_pad2[4]; u32 m_14;
    void Alloc(void* p, u32 alignedSz);
};
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2_775580, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2_775580, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2_775580, m_14, 0x14);
extern "C" void __cdecl FUN_775580(void* p, u32 n) {
    W30_TlsAlloc2_775580* b = (W30_TlsAlloc2_775580*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 sz = (n * 4 + 0x7f) & 0xffffff80u;
    u32 asz = (sz + 0xf) & 0xfffffff0u;
    if ((int)sz > (int)b->m_limit || (u32)((char*)p + asz) != b->m_cur || b->m_14 == (u32)p) {
        b->Alloc(p, asz);
        return;
    }
    b->m_cur = (u32)p;
}

// FUNCTION: SpinTires.exe 0x00775610 _FUN_775610 size=70
// RELOC: 0x41 REL32 ?Alloc@W30_TlsAlloc_775610@exe_ab@@QAEXPAXI@Z
struct W30_TlsAlloc2_775610 {
    u8 m_pad[8]; u32 m_limit; u32 m_cur; u8 m_pad2[4]; u32 m_14;
    void Alloc(void* p, u32 alignedSz);
};
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2_775610, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2_775610, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2_775610, m_14, 0x14);
extern "C" void __cdecl FUN_775610(void* p, u32 n) {
    W30_TlsAlloc2_775610* b = (W30_TlsAlloc2_775610*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 sz = (n * 4 + 0x7f) & 0xffffff80u;
    u32 asz = (sz + 0xf) & 0xfffffff0u;
    if ((int)sz > (int)b->m_limit || (u32)((char*)p + asz) != b->m_cur || b->m_14 == (u32)p) {
        b->Alloc(p, asz);
        return;
    }
    b->m_cur = (u32)p;
}

// FUNCTION: SpinTires.exe 0x00775ae0 ?MakeRoom@W30_MakeRoom_775ae0@exe_ab@@QAEPAUW30_Elem8@2@XZ size=46
// RELOC: 0x19 REL32 _W30_Callee_597460
// RELOC: 0x14 DIR32 _g_exe_00c9d034
struct W30_MakeRoom_775ae0 { W30_Elem8* m_first; int m_count; u32 m_cap; W30_Elem8* MakeRoom(); };
DECOMP_OFFSET_ASSERT(W30_MakeRoom_775ae0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_MakeRoom_775ae0, m_cap, 0x08);
W30_Elem8* W30_MakeRoom_775ae0::MakeRoom() {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(&g_exe_00c9d034, this, 8);
    }
    return &m_first[m_count++];
}

// FUNCTION: SpinTires.exe 0x00775b10 ?Push@W30_Vec12_775b10@exe_ab@@QAEPAUW30_Elem12@2@XZ size=49
// RELOC: 0x19 REL32 _W30_Callee_597460
// RELOC: 0x14 DIR32 _g_exe_00c9d034
struct W30_Vec12_775b10 { W30_Elem12* m_data; int m_size; u32 m_cap; W30_Elem12* Push(); };
DECOMP_OFFSET_ASSERT(W30_Vec12_775b10, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_Vec12_775b10, m_cap, 0x08);
W30_Elem12* W30_Vec12_775b10::Push() {
    if (m_size == (m_cap & 0x3fffffff)) {
        W30_Callee_597460(&g_exe_00c9d034, this, 12);
    }
    W30_Elem12* result = &m_data[m_size];
    ++m_size;
    return result;
}

// FUNCTION: SpinTires.exe 0x00775c20 ?Release@W30_RelVec_775c20@exe_ab@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
struct W30_RelVec_775c20 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_775c20, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_775c20, m_cap, 0x08);
void W30_RelVec_775c20::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 112);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00775c60 ?ReleaseWithAlloc@W30_TagBufVec_775c60@exe_ab@@QAEXPAX@Z size=60
struct W30_TagBufVec_775c60 {
    void* m_data; int m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W30_TagBufVec_775c60, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_TagBufVec_775c60, m_cap, 0x08);
void W30_TagBufVec_775c60::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtbl28* vt = *(W30_DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00775ca0 ?Release@W30_SBufRelA_775ca0@exe_ab@@QAEXPAUW30_BufAlloc@2@@Z size=61
struct W30_SBufRelA_775ca0 { void* m_ptr; int m_unused; u32 m_size; void Release(W30_BufAlloc* alloc); };
DECOMP_OFFSET_ASSERT(W30_SBufRelA_775ca0, m_size, 0x08);
void W30_SBufRelA_775ca0::Release(W30_BufAlloc* alloc) {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        alloc->Free(m_ptr, (m_size & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00775ce0 ?Release@W30_SBufRelA_775ce0@exe_ab@@QAEXPAUW30_BufAlloc@2@@Z size=61
struct W30_SBufRelA_775ce0 { void* m_ptr; int m_unused; u32 m_size; void Release(W30_BufAlloc* alloc); };
DECOMP_OFFSET_ASSERT(W30_SBufRelA_775ce0, m_size, 0x08);
void W30_SBufRelA_775ce0::Release(W30_BufAlloc* alloc) {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        alloc->Free(m_ptr, (m_size & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00775d40 ?Release@W30_RelVec_775d40@exe_ab@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
struct W30_RelVec_775d40 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_775d40, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_775d40, m_cap, 0x08);
void W30_RelVec_775d40::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 112);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00775e00 ?Release@W30_RelVec_775e00@exe_ab@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_RelVec_775e00 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_775e00, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_775e00, m_cap, 0x08);
void W30_RelVec_775e00::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00775e40 ?Release@W30_BufRel_775e40@exe_ab@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
struct W30_BufRel_775e40 { void* m_ptr; int m_unused; u32 m_size; void Release(); };
DECOMP_OFFSET_ASSERT(W30_BufRel_775e40, m_size, 0x08);
void W30_BufRel_775e40::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((W30_BufAlloc*)&g_exe_00c9d034)->Free(m_ptr, (m_size & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00775e80 ?Release@W30_BufRel_775e80@exe_ab@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
struct W30_BufRel_775e80 { void* m_ptr; int m_unused; u32 m_size; void Release(); };
DECOMP_OFFSET_ASSERT(W30_BufRel_775e80, m_size, 0x08);
void W30_BufRel_775e80::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((W30_BufAlloc*)&g_exe_00c9d034)->Free(m_ptr, (m_size & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00776010 @FUN_776010@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_776010(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x00776050 @FUN_776050@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_776050(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x00776290 @FUN_776290@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_776290(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007762d0 ?Release@W30_RelVec_7762d0@exe_ab@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_RelVec_7762d0 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_7762d0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_7762d0, m_cap, 0x08);
void W30_RelVec_7762d0::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00776310 ?Release@W30_BufRel_776310@exe_ab@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
struct W30_BufRel_776310 { void* m_ptr; int m_unused; u32 m_size; void Release(); };
DECOMP_OFFSET_ASSERT(W30_BufRel_776310, m_size, 0x08);
void W30_BufRel_776310::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((W30_BufAlloc*)&g_exe_00c9d034)->Free(m_ptr, (m_size & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00776350 ?Release@W30_BufRel_776350@exe_ab@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
struct W30_BufRel_776350 { void* m_ptr; int m_unused; u32 m_size; void Release(); };
DECOMP_OFFSET_ASSERT(W30_BufRel_776350, m_size, 0x08);
void W30_BufRel_776350::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((W30_BufAlloc*)&g_exe_00c9d034)->Free(m_ptr, (m_size & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x007763d0 ?Construct@W30_FlagCtor_7763d0@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_770e00@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_770e00(void* self);
struct W30_FlagCtor_7763d0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7763d0, m_size, 0x04);
void* W30_FlagCtor_7763d0::Construct(bool freeBlock) {
    FUN_770e00(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00776460 ?Release@W30_BufRel_776460@exe_ab@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
struct W30_BufRel_776460 { void* m_ptr; int m_unused; u32 m_size; void Release(); };
DECOMP_OFFSET_ASSERT(W30_BufRel_776460, m_size, 0x08);
void W30_BufRel_776460::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((W30_BufAlloc*)&g_exe_00c9d034)->Free(m_ptr, (m_size & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x007764a0 ?Release@W30_BufRel_7764a0@exe_ab@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
struct W30_BufRel_7764a0 { void* m_ptr; int m_unused; u32 m_size; void Release(); };
DECOMP_OFFSET_ASSERT(W30_BufRel_7764a0, m_size, 0x08);
void W30_BufRel_7764a0::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((W30_BufAlloc*)&g_exe_00c9d034)->Free(m_ptr, (m_size & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x007796d0 @FUN_7796d0@4 size=12
// RELOC: 0x4 REL32 @W30_Callee_779180@4
// RELOC: 0x4 REL32 _W30_Callee_779180
extern "C" void* __fastcall W30_Callee_779180(void* self);
extern "C" void* __fastcall FUN_7796d0(void* self) { W30_Callee_779180(self); return self; }

// FUNCTION: SpinTires.exe 0x00779d90 ?push@W30_Vec12_779d90@exe_ab@@QAEPAUW30_Elem12@2@ABU32@@Z size=51
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_Vec12_779d90 { W30_Elem12* m_data; int m_size; u32 m_cap; W30_Elem12* push(const W30_Elem12& value); };
DECOMP_OFFSET_ASSERT(W30_Vec12_779d90, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_Vec12_779d90, m_cap, 0x08);
W30_Elem12* W30_Vec12_779d90::push(const W30_Elem12& value) {
    if (m_size == (m_cap & 0x3fffffff)) {
        W30_Callee_597460(&value, this, 12);
    }
    W30_Elem12* result = &m_data[m_size];
    ++m_size;
    return result;
}

// FUNCTION: SpinTires.exe 0x00779e60 ?ReleaseWithAlloc@W30_TagBufVec_779e60@exe_ab@@QAEXPAX@Z size=60
struct W30_TagBufVec_779e60 {
    void* m_data; int m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W30_TagBufVec_779e60, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_TagBufVec_779e60, m_cap, 0x08);
void W30_TagBufVec_779e60::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtbl28* vt = *(W30_DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0077a080 ?Push@W30_Vec12_77a080@exe_ab@@QAEPAUW30_Elem12@2@XZ size=49
// RELOC: 0x19 REL32 _W30_Callee_597460
// RELOC: 0x14 DIR32 _g_exe_00c9d034
struct W30_Vec12_77a080 { W30_Elem12* m_data; int m_size; u32 m_cap; W30_Elem12* Push(); };
DECOMP_OFFSET_ASSERT(W30_Vec12_77a080, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_Vec12_77a080, m_cap, 0x08);
W30_Elem12* W30_Vec12_77a080::Push() {
    if (m_size == (m_cap & 0x3fffffff)) {
        W30_Callee_597460(&g_exe_00c9d034, this, 12);
    }
    W30_Elem12* result = &m_data[m_size];
    ++m_size;
    return result;
}

// FUNCTION: SpinTires.exe 0x0077a0c0 ?Push@W30_Push2_77a0c0@exe_ab@@QAEXPAXPBUW30_Elem8@2@@Z size=65
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_Push2_77a0c0 { W30_Elem8* m_first; int m_count; u32 m_cap; void Push(void* alloc, const W30_Elem8* src); };
DECOMP_OFFSET_ASSERT(W30_Push2_77a0c0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_Push2_77a0c0, m_cap, 0x08);
void W30_Push2_77a0c0::Push(void* alloc, const W30_Elem8* src) {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(alloc, this, 8);
    }
    W30_Elem8* p = m_first + m_count;
    if (p) { *p = *src; }
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0077a320 ?Release@W30_RelVec_77a320@exe_ab@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_RelVec_77a320 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_77a320, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_77a320, m_cap, 0x08);
void W30_RelVec_77a320::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0077a3b0 ?Release@W30_SBufRelA_77a3b0@exe_ab@@QAEXPAUW30_BufAlloc@2@@Z size=61
struct W30_SBufRelA_77a3b0 { void* m_ptr; int m_unused; u32 m_size; void Release(W30_BufAlloc* alloc); };
DECOMP_OFFSET_ASSERT(W30_SBufRelA_77a3b0, m_size, 0x08);
void W30_SBufRelA_77a3b0::Release(W30_BufAlloc* alloc) {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        alloc->Free(m_ptr, (m_size & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0077a4a0 ?Push@W30_PushCopy8_77a4a0@exe_ab@@QAEXPBUW30_Elem8@2@@Z size=65
// RELOC: 0x19 REL32 _W30_Callee_597460
// RELOC: 0x14 DIR32 _g_exe_00c9d034
struct W30_PushCopy8_77a4a0 { W30_Elem8* m_data; int m_size; u32 m_cap; void Push(const W30_Elem8* src); };
DECOMP_OFFSET_ASSERT(W30_PushCopy8_77a4a0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushCopy8_77a4a0, m_cap, 0x08);
void W30_PushCopy8_77a4a0::Push(const W30_Elem8* src) {
    if (m_size == (m_cap & 0x3fffffffu)) {
        W30_Callee_597460(&g_exe_00c9d034, this, 8);
    }
    W30_Elem8* p = m_data + m_size;
    if (p) { *p = *src; }
    ++m_size;
}

// FUNCTION: SpinTires.exe 0x0077a4f0 ?Release@W30_RelVec_77a4f0@exe_ab@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_RelVec_77a4f0 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_77a4f0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_77a4f0, m_cap, 0x08);
void W30_RelVec_77a4f0::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0077a580 ?Release@W30_BufRel_77a580@exe_ab@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
struct W30_BufRel_77a580 { void* m_ptr; int m_unused; u32 m_size; void Release(); };
DECOMP_OFFSET_ASSERT(W30_BufRel_77a580, m_size, 0x08);
void W30_BufRel_77a580::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((W30_BufAlloc*)&g_exe_00c9d034)->Free(m_ptr, (m_size & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0077a640 ?Release@W30_BufRel_77a640@exe_ab@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
struct W30_BufRel_77a640 { void* m_ptr; int m_unused; u32 m_size; void Release(); };
DECOMP_OFFSET_ASSERT(W30_BufRel_77a640, m_size, 0x08);
void W30_BufRel_77a640::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((W30_BufAlloc*)&g_exe_00c9d034)->Free(m_ptr, (m_size & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0077a680 ?Construct@W30_FlagCtor_77a680@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_778510@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_778510(void* self);
struct W30_FlagCtor_77a680 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_77a680, m_size, 0x04);
void* W30_FlagCtor_77a680::Construct(bool freeBlock) {
    FUN_778510(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0077b560 ?ConstructVt@W30_CtorVt_77b560@exe_ab@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_77b560 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_77b560, m_size, 0x04);
void* W30_CtorVt_77b560::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0077b7f0 ?Method@W30_Adj_77b7f0@exe_ab@@WBA@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_77ba70@4
extern "C" void __fastcall FUN_77ba70(void* self);
struct W30_Adj_77b7f0 : W30_AdjBaseA<16>, W30_AdjBaseB<16> {
    void Method();
};
void W30_Adj_77b7f0::Method() { FUN_77ba70(this); }
W30_Adj_77b7f0 g_W30_Adj_77b7f0;

// FUNCTION: SpinTires.exe 0x0077b800 ?Method@W30_Adj_77b800@exe_ab@@WBE@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_77ba70@4
extern "C" void __fastcall FUN_77ba70(void* self);
struct W30_Adj_77b800 : W30_AdjBaseA<20>, W30_AdjBaseB<20> {
    void Method();
};
void W30_Adj_77b800::Method() { FUN_77ba70(this); }
W30_Adj_77b800 g_W30_Adj_77b800;

// FUNCTION: SpinTires.exe 0x0077b8e0 ?ReleaseWithAlloc@W30_BufVec_77b8e0@exe_ab@@QAEXPAX@Z size=58
struct W30_BufVec_77b8e0 {
    void* m_data; int m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W30_BufVec_77b8e0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_BufVec_77b8e0, m_cap, 0x08);
void W30_BufVec_77b8e0::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        W30_DeallocVtbl28* vt = *(W30_DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0077b9f0 @W30_77b9f0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d02c
// RELOC: 0x28 DIR32 _g_exe_00c9d02c
struct W30_WCont_77b9f0 { void* m_data; int m_count; int m_flags; };
extern "C" void __fastcall W30_77b9f0(W30_WCont_77b9f0* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((W30_BufAlloc*)&g_exe_00c9d02c)->Free(self->m_data, (self->m_flags & 0x3fffffff) * 4);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0077ba30 @W30_77ba30@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d02c
// RELOC: 0x28 DIR32 _g_exe_00c9d02c
struct W30_WCont_77ba30 { void* m_data; int m_count; int m_flags; };
extern "C" void __fastcall W30_77ba30(W30_WCont_77ba30* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((W30_BufAlloc*)&g_exe_00c9d02c)->Free(self->m_data, (self->m_flags & 0x3fffffff) * 4);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0077ba70 ?Construct@W30_FlagCtor_77ba70@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_77ac90@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_77ac90(void* self);
struct W30_FlagCtor_77ba70 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_77ba70, m_size, 0x04);
void* W30_FlagCtor_77ba70::Construct(bool freeBlock) {
    FUN_77ac90(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0077bb40 ?sqrt_77bb40@exe_ab@@YAMM@Z size=18
float __cdecl sqrt_77bb40(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x0077bb60 ?rsqrt_77bb60@exe_ab@@YAMM@Z size=30
float __cdecl rsqrt_77bb60(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x0077d710 ?Construct@W30_FlagCtor_77d710@exe_ab@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_77c740@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_77c740(void* self);
struct W30_FlagCtor_77d710 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_77d710, m_size, 0x04);
void* W30_FlagCtor_77d710::Construct(bool freeBlock) {
    FUN_77c740(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0077d750 ?sqrt_77d750@exe_ab@@YAMM@Z size=18
float __cdecl sqrt_77d750(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x0077d770 ?sqrt_77d770@exe_ab@@YAMM@Z size=18
float __cdecl sqrt_77d770(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x0077f590 ?sqrt_77f590@exe_ab@@YAMM@Z size=18
float __cdecl sqrt_77f590(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x0077f5b0 ?rsqrt_77f5b0@exe_ab@@YAMM@Z size=30
float __cdecl rsqrt_77f5b0(float x) {
    return 1.0f / sqrt(x);
}

// ---------------------------------------------------------------------------
// Wave 30 skipped candidates (no 100.0% MATCH source; wall class + first
// differing instruction against the twin template / compiled shape):
//   0x00760450 ( 57B, twin of 0x005c6570) [inline/call-set (REL32 callee divergence)]: no raw-byte difference from template (unrecovered template source)
//   0x007624b0 ( 37B, twin of 0x005c7450) [inline/call-set (REL32 callee divergence)]: 0x007624be: calll	0x595340 <.text+0x194340>
//   0x00764dc0 ( 18B, twin of 0x005daed0) [inline/call-set (REL32 callee divergence)]: 0x00764dca: calll	0x79e6e0 <.text+0x39d6e0>
//   0x007657f0 ( 48B, twin of 0x008f12a0) [inline/call-set (REL32 callee divergence)]: 0x00765815: calll	0x79e6e0 <.text+0x39d6e0>
//   0x00768e40 ( 38B, twin of 0x00759a40) [inline/call-set (REL32 callee divergence)]: no raw-byte difference from template (unrecovered template source)
//   0x00768e90 ( 55B, twin of 0x0075c0e0) [inline/call-set (REL32 callee divergence)]: 0x00768ea8: calll	0x8c8060 <.text+0x4c7060>
//   0x00774c30 ( 18B, twin of 0x006115e0) [inline/call-set (REL32 callee divergence)]: no raw-byte difference from template (unrecovered template source)
//   0x007756d0 ( 57B, twin of 0x00616a50) [inline/call-set (REL32 callee divergence)]: no raw-byte difference from template (unrecovered template source)
//   0x00776090 (105B, twin of 0x007e27f0) [inline/call-set (REL32 callee divergence)]: 0x007760de: calll	0x5a25a0 <.text+0x1a15a0>
//   0x00776100 (143B, twin of 0x007e2860) [inline/call-set (REL32 callee divergence)]: 0x0077614e: calll	0x5a27d0 <.text+0x1a17d0>
//   0x00776190 (105B, twin of 0x007e27f0) [inline/call-set (REL32 callee divergence)]: 0x007761de: calll	0x5a25a0 <.text+0x1a15a0>
//   0x00776200 (143B, twin of 0x007e2860) [inline/call-set (REL32 callee divergence)]: 0x0077624e: calll	0x5a27d0 <.text+0x1a17d0>
//   0x0077b9b0 ( 49B, twin of 0x008ad8b0) [inline/call-set (REL32 callee divergence)]: 0x0077b9d1: calll	0x5973d0 <.text+0x1963d0>
// ---------------------------------------------------------------------------
// === W30 HARVEST END ===

}  // namespace exe_ab

// ===========================================================================
// Wave 31 twin harvest (exe_ab): TLS region grow-check twins of 0x0078f0b0.
// ===========================================================================
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" unsigned long g_W31_AB_TlsIdx; // SpinTires.exe 0x00cba834

struct W31AB_TlsRegion27 {
    u8 m_pad00[8];
    s32 m_08;            // +0x08 signed byte limit
    u32 m_0c;            // +0x0c current cursor
    u8 m_pad10[4];
    u32 m_14;            // +0x14 cached argument
    void Grow2(u32 first, u32 aligned);  // 0x005a27d0
};
DECOMP_OFFSET_ASSERT(W31AB_TlsRegion27, m_08, 0x08);
DECOMP_OFFSET_ASSERT(W31AB_TlsRegion27, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(W31AB_TlsRegion27, m_14, 0x14);

inline void W31AB_TlsGrow27(u32 a, u32 b) {
    W31AB_TlsRegion27* t = (W31AB_TlsRegion27*)TlsGetValue(g_W31_AB_TlsIdx);
    u32 delta = (b + 0x7f) & ~0x7fu;
    u32 aligned = (delta + 0xf) & ~0xfu;
    if ((s32)delta > t->m_08 || aligned + a != t->m_0c || t->m_14 == a) {
        t->Grow2(a, aligned);
    } else {
        t->m_0c = a;
    }
}

// FUNCTION: SpinTires.exe 0x007754f0 _FUN_007754f0 size=66
// RELOC: 0x1 DIR32 _g_W31_AB_TlsIdx
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x3d REL32 ?Grow2@W31AB_TlsRegion27@@QAEXII@Z
extern "C" void FUN_007754f0(u32 a, u32 b) { W31AB_TlsGrow27(a, b); }

// FUNCTION: SpinTires.exe 0x007757f0 _FUN_007757f0 size=66
// RELOC: 0x1 DIR32 _g_W31_AB_TlsIdx
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x3d REL32 ?Grow2@W31AB_TlsRegion27@@QAEXII@Z
extern "C" void FUN_007757f0(u32 a, u32 b) { W31AB_TlsGrow27(a, b); }

namespace exe_y {
struct CountList {
    Record8* m_data;  // +0x00
    int m_pad04;      // +0x04
    int m_count;      // +0x08
    int Count() const;
};
DECOMP_OFFSET_ASSERT(CountList, m_count, 0x08);
}

// FUNCTION: SpinTires.exe 0x00775a90 ?Count@CountList@exe_y@@QBEHXZ size=30
int exe_y::CountList::Count() const {
    int n = 0;
    if (m_count >= 0) {
        Record8* p = m_data;
        do {
            if (p->m_key != -1)
                break;
            ++n;
            ++p;
        } while (n <= m_count);
    }
    return n;
}

// TLS heap shrink (69 B).
// FUNCTION: SpinTires.exe 0x0076f3f0 _W_76f3f0 size=69
// RELOC: 0x01 DIR32 _g_W31_TlsIdx_cba834
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
// RELOC: 0x40 REL32 ?Shrink@W38_TlsHeap@@QAEXPAXI@Z
extern "C" void __cdecl W_76f3f0(void* p, int count) { W38_TlsShrink<5>(p, count); }

// Embedded subobject initialization (28 B).
// FUNCTION: SpinTires.exe 0x00764bb0 _Destroy_764bb0 size=28
// RELOC: 0x17 REL32 ?getA@SubInit@exe_m@@QAEPAU12@H@Z
extern "C" void __cdecl Destroy_764bb0(W38_CtorObj* p, int arg) { W38_DESTROY_OBJ_BODY(0x00c03330, 0x38, exe_m::SubInit, getA); }

