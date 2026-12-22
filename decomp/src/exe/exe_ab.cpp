#include "exe/exe_ab.h"

#include <math.h>
#include <string.h>

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00760000..0x0077ffff leaf helpers (unit exe/exe_ab).
//
// Every annotation names the retail VA, the exact mangled symbol MSVC emits
// for the modelled source and (where the COFF section is larger than the code)
// an explicit size.  The method name of each modelled function embeds the VA.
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

// Residue: target `movzx ax, byte ptr [esp+0x10]` vs base `mov eax, [esp+0x10]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0076eee0 ?init_76eee0@Word4Rec@exe_ab@@QAEXIIIG@Z
void Word4Rec::init_76eee0(u32 a, u32 b, u32 c, u16 d) {
    m_0 = d + 1;
    m_2 = 1;
    m_4 = a;
    m_8 = b;
    m_c = c;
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

// Residue: target `mov [eax+0x10], ecx` vs base `mov edx, 0x80000000` (register/schedule).
// FUNCTION: SpinTires.exe 0x0077d6e0 ?init_77d6e0@QuadTriple@exe_ab@@QAEPAU12@XZ
QuadTriple* QuadTriple::init_77d6e0() {
    m_w[0] = 0;
    m_w[1] = 0;
    m_w[2] = 0x80000000u;
    m_w[3] = 0;
    m_w[4] = 0;
    m_w[5] = 0x80000000u;
    m_w[6] = 0;
    m_w[7] = 0;
    m_w[8] = 0x80000000u;
    m_w[9] = 0;
    m_w[10] = 0;
    m_w[11] = 0x80000000u;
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

// Residue: target `mov ecx, [esp+0x8]` vs base `mov edx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00779ea0 ?copy8_guarded_779ea0@exe_ab@@YAXPAUElem8@1@HPBU21@@Z
void copy8_guarded_779ea0(Elem8* dst, int n, const Elem8* src) {
    for (int i = 0; i < n; i++) {
        if (dst) {
            *dst = *src;
        }
        dst++;
        src++;
    }
}

// Residue: target `add esi, 0x10` vs base `add edx, 0x10` (register/schedule).
// FUNCTION: SpinTires.exe 0x0077bd30 ?copy_77bd30@Vec16At28@exe_ab@@QAEXHHPBUElem16@2@@Z
void Vec16At28::copy_77bd30(int from, int n, const Elem16* src) {
    for (int i = from; i < from + n; i++) {
        m_data[i] = *src++;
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



// Residue: target `fld st, qword ptr [0xc56d70]` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x0077f340 ?set_77f340@VecStore@exe_ab@@QAEXM@Z
void VecStore::set_77f340(float x) {
    float v = (float)(x * *(double*) 0x00c56d70);
    m_a.set(v);
    v = (float)(v * *(double*) 0x00c56d68);
    m_b.set(v);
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
// Not yet reconstructed (standard ABI, larger bodies):
//   0x007659d0 82B, 0x00765ae0 96B   vtable + member initialisers
//   0x0076c360 65B, 0x0077f600 59B   vtable + float/flag state
//   0x00775870 134B                matrix/vector transform
//   0x007796e0 71B, 0x00779a70 76B record constructors
//   0x0077f380 85B                vtable + x87 compare against a constant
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

}  // namespace exe_ab
