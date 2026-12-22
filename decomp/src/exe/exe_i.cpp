#include "exe/exe_i.h"

// 48-byte constant template in .data (SpinTires.exe 0x00bed100); the RELOC
// pins on Copy48::Set / Copy64::Init name it.
extern "C" exe_i::Tpl48 g_Tpl48;

// std::vector-like (first, last, end) pointer triples in .data; addresses
// pinned by the // RELOC: annotations on the helpers below.
extern "C" s32 g_EI_VecA_First;  // 0x00cceb80
extern "C" s32 g_EI_VecA_Last;   // 0x00cceb84
extern "C" s32 g_EI_VecA_End;    // 0x00cceb88
extern "C" s32 g_EI_VecB_First;  // 0x00ccec84
extern "C" s32 g_EI_VecB_Last;   // 0x00ccec88
extern "C" s32 g_EI_VecB_End;    // 0x00ccec8c
extern "C" s32 g_EI_VecC_First;  // 0x00ccec9c
extern "C" s32 g_EI_VecC_Last;   // 0x00cceca0
extern "C" s32 g_EI_VecC_End;    // 0x00cceca4
extern "C" s32 g_EI_VecD_First;  // 0x00cced74
extern "C" s32 g_EI_VecD_Last;   // 0x00cced78
extern "C" s32 g_EI_VecD_End;    // 0x00cced7c
extern "C" s32 g_EI_VecE_First;  // 0x00ccede8
extern "C" s32 g_EI_VecE_Last;   // 0x00ccedec
extern "C" s32 g_EI_VecE_End;    // 0x00ccedf0

// Globals referenced by the cleanup helpers further below.
extern "C" s32 g_EI_D00CCEB74;  // 0x00cceb74
extern "C" s32 g_EI_D00CCEC78;  // 0x00ccec78
extern "C" s32 g_EI_D00CCEC90;  // 0x00ccec90
extern "C" s32 g_EI_D00CCED68;  // 0x00cced68
extern "C" s32 g_EI_D00CCEDDC;  // 0x00cceddc
extern "C" s32 g_EI_D00CCF2B4;  // 0x00ccf2b4
extern "C" s32 g_EI_D00CCF2C0;  // 0x00ccf2c0
extern "C" s32 g_EI_D00CCF2C4;  // 0x00ccf2c4
extern "C" s32 g_EI_D00CCF2C8;  // 0x00ccf2c8

namespace exe_i {

// ---------------------------------------------------------------------------
// (last - first) >> 2 element-count accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0050b800 ?Size@Arr2A@exe_i@@QBEHXZ size=10
int Arr2A::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x0050b8c0 ?Size@Arr2B@exe_i@@QBEHXZ size=10
int Arr2B::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x0050b980 ?Size@Arr2C@exe_i@@QBEHXZ size=10
int Arr2C::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x0050bbe0 ?Size@Arr2D@exe_i@@QBEHXZ size=10
int Arr2D::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x0050fb70 ?Size@Arr2E@exe_i@@QBEHXZ size=10
int Arr2E::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x005104d0 ?Size@Arr2F@exe_i@@QBEHXZ size=10
int Arr2F::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x00515a80 ?Size@Arr2G@exe_i@@QBEHXZ size=10
int Arr2G::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x00517ac0 ?Size@Arr2H@exe_i@@QBEHXZ size=10
int Arr2H::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x00518220 ?Size@Arr2I@exe_i@@QBEHXZ size=10
int Arr2I::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x00518430 ?Size@Arr2J@exe_i@@QBEHXZ size=10
int Arr2J::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x0051aed0 ?Size@Arr2K@exe_i@@QBEHXZ size=10
int Arr2K::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x0051f410 ?Size@Arr2L@exe_i@@QBEHXZ size=10
int Arr2L::Size() const {
    return (m_last - m_first) >> 2;
}

// ---------------------------------------------------------------------------
// (last - first) >> 3 element-count accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00502910 ?Size@Arr3A@exe_i@@QBEHXZ size=10
int Arr3A::Size() const {
    return (m_last - m_first) >> 3;
}

// FUNCTION: SpinTires.exe 0x0050a890 ?Size@Arr3B@exe_i@@QBEHXZ size=10
int Arr3B::Size() const {
    return (m_last - m_first) >> 3;
}

// ---------------------------------------------------------------------------
// (last - first) >> 4 element-count accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005027a0 ?Size@Arr4M@exe_i@@QBEHXZ size=10
int Arr4M::Size() const {
    return (m_last - m_first) >> 4;
}

// FUNCTION: SpinTires.exe 0x00506770 ?Size@Arr4N@exe_i@@QBEHXZ size=10
int Arr4N::Size() const {
    return (m_last - m_first) >> 4;
}

// FUNCTION: SpinTires.exe 0x0050b780 ?Size@Arr4P@exe_i@@QBEHXZ size=10
int Arr4P::Size() const {
    return (m_last - m_first) >> 4;
}

// FUNCTION: SpinTires.exe 0x00513160 ?Size@Arr4Q@exe_i@@QBEHXZ size=10
int Arr4Q::Size() const {
    return (m_last - m_first) >> 4;
}

// ---------------------------------------------------------------------------
// "Has no complete element" probes.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005027b0 ?IsEmpty@EmpFA@exe_i@@QBEHXZ size=15
int EmpFA::IsEmpty() const {
    return ((m_last - m_first) & 0xfffffff0) == 0;
}

// FUNCTION: SpinTires.exe 0x00502920 ?IsEmpty@Emp7A@exe_i@@QBEHXZ size=15
int Emp7A::IsEmpty() const {
    return ((m_last - m_first) & 0xfffffff8) == 0;
}

// FUNCTION: SpinTires.exe 0x00515190 ?IsEmpty@Emp3A@exe_i@@QBEHXZ size=15
int Emp3A::IsEmpty() const {
    return ((m_last - m_first) & 0xfffffffc) == 0;
}

// FUNCTION: SpinTires.exe 0x005152e0 ?IsEmpty@Emp3B@exe_i@@QBEHXZ size=15
int Emp3B::IsEmpty() const {
    return ((m_last - m_first) & 0xfffffffc) == 0;
}

// FUNCTION: SpinTires.exe 0x0051f140 ?IsEmpty@Emp3C@exe_i@@QBEHXZ size=15
int Emp3C::IsEmpty() const {
    return ((m_last - m_first) & 0xfffffffc) == 0;
}

// FUNCTION: SpinTires.exe 0x00502b80 ?IsEmpty@EqDiffA@exe_i@@QBEHXZ size=12
int EqDiffA::IsEmpty() const {
    return (m_last - m_first) == 0;
}

// ---------------------------------------------------------------------------
// Whole-object zero probe.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00503850 ?IsZero@Zero0A@exe_i@@QBEHXZ size=8
int Zero0A::IsZero() const {
    return m_val == 0;
}

// ---------------------------------------------------------------------------
// Sentinel probes at +0x1C.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0050a790 ?IsNil@Nil1CA@exe_i@@QBEHXZ size=9
int Nil1CA::IsNil() const {
    return m_val == 0;
}

// FUNCTION: SpinTires.exe 0x0050a980 ?IsNil@Nil1CB@exe_i@@QBEHXZ size=9
int Nil1CB::IsNil() const {
    return m_val == 0;
}

// FUNCTION: SpinTires.exe 0x0050b1d0 ?IsNil@Nil1CC@exe_i@@QBEHXZ size=9
int Nil1CC::IsNil() const {
    return m_val == 0;
}

// FUNCTION: SpinTires.exe 0x0050b500 ?IsNil@Nil1CD@exe_i@@QBEHXZ size=9
int Nil1CD::IsNil() const {
    return m_val == 0;
}

// FUNCTION: SpinTires.exe 0x005132d0 ?IsNil@Nil1CE@exe_i@@QBEHXZ size=9
int Nil1CE::IsNil() const {
    return m_val == 0;
}

// FUNCTION: SpinTires.exe 0x0051f0d0 ?IsNil@Nil1CF@exe_i@@QBEHXZ size=9
int Nil1CF::IsNil() const {
    return m_val == 0;
}

// FUNCTION: SpinTires.exe 0x0051f4e0 ?IsNil@Nil1CG@exe_i@@QBEHXZ size=9
int Nil1CG::IsNil() const {
    return m_val == 0;
}

// FUNCTION: SpinTires.exe 0x0051ff40 ?IsNil@Nil1CH@exe_i@@QBEHXZ size=9
int Nil1CH::IsNil() const {
    return m_val == 0;
}

// ---------------------------------------------------------------------------
// Guarded decrement of the reference counter at +0x1C.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0050a7c0 ?Release@RefDecA@exe_i@@QAEXXZ size=23
void RefDecA::Release() {
    if (m_refs != 0 && (m_refs += -1) == 0) {
        m_ptr = 0;
    }
}

// FUNCTION: SpinTires.exe 0x0050a9b0 ?Release@RefDecB@exe_i@@QAEXXZ size=23
void RefDecB::Release() {
    if (m_refs != 0 && (m_refs += -1) == 0) {
        m_ptr = 0;
    }
}

// FUNCTION: SpinTires.exe 0x0050b2a0 ?Release@RefDecC@exe_i@@QAEXXZ size=23
void RefDecC::Release() {
    if (m_refs != 0 && (m_refs += -1) == 0) {
        m_ptr = 0;
    }
}

// FUNCTION: SpinTires.exe 0x0050b5d0 ?Release@RefDecD@exe_i@@QAEXXZ size=23
void RefDecD::Release() {
    if (m_refs != 0 && (m_refs += -1) == 0) {
        m_ptr = 0;
    }
}

// FUNCTION: SpinTires.exe 0x0051f100 ?Release@RefDecE@exe_i@@QAEXXZ size=23
void RefDecE::Release() {
    if (m_refs != 0 && (m_refs += -1) == 0) {
        m_ptr = 0;
    }
}

// FUNCTION: SpinTires.exe 0x0051f510 ?Release@RefDecF@exe_i@@QAEXXZ size=23
void RefDecF::Release() {
    if (m_refs != 0 && (m_refs += -1) == 0) {
        m_ptr = 0;
    }
}

// ---------------------------------------------------------------------------
// Row-major table element accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0050a730 ?GetAt@At16A@exe_i@@QAEPAEHH@Z size=20
u8* At16A::GetAt(int col, int row) {
    return m_base + ((col + row * m_pitch) << 4);
}

// FUNCTION: SpinTires.exe 0x0050b170 ?GetAt@At16B@exe_i@@QAEPAEHH@Z size=20
u8* At16B::GetAt(int col, int row) {
    return m_base + ((col + row * m_pitch) << 4);
}

// FUNCTION: SpinTires.exe 0x005058d0 ?GetAt@At16C@exe_i@@QAEPAEH@Z size=12
u8* At16C::GetAt(int index) {
    return reinterpret_cast<u8*>(this) + (index << 4);
}

// FUNCTION: SpinTires.exe 0x00515410 ?GetAt@At12A@exe_i@@QAEPAEHH@Z size=23
u8* At12A::GetAt(int col, int row) {
    return m_base + (col + row * m_pitch) * 12;
}

// FUNCTION: SpinTires.exe 0x00515430 ?GetAt@At12B@exe_i@@QAEPAEHH@Z size=23
u8* At12B::GetAt(int col, int row) {
    return m_base + (col + row * m_pitch) * 12;
}

// ---------------------------------------------------------------------------
// Byte flag store.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005056e0 ?Set@Byte0A@exe_i@@QAEX_N@Z size=9
void Byte0A::Set(bool v) {
    m_b = v;
}

// ---------------------------------------------------------------------------
// Null-checked magic-division element counters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005116d0 ?GetCount@Cnt20A@exe_i@@QBEHXZ size=31
int Cnt20A::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 20;
}

// FUNCTION: SpinTires.exe 0x00511820 ?GetCount@Cnt24A@exe_i@@QBEHXZ size=31
int Cnt24A::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 24;
}

// FUNCTION: SpinTires.exe 0x00519f60 ?GetCount@Cnt24B@exe_i@@QBEHXZ size=31
int Cnt24B::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 24;
}

// FUNCTION: SpinTires.exe 0x00518c10 ?GetCount@Cnt56A@exe_i@@QBEHXZ size=33
int Cnt56A::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 56;
}

// FUNCTION: SpinTires.exe 0x00516480 ?GetCount@Cnt48A@exe_i@@QBEHXZ size=31
int Cnt48A::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 48;
}

// ---------------------------------------------------------------------------
// Mixed-size total.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0050af50 ?GetTotal@Sum29@exe_i@@QBEHXZ size=29
int Sum29::GetTotal() const {
    return m_base + ((m_aLast - m_aFirst) >> 2) - ((m_bLast - m_bFirst) >> 1);
}

// ---------------------------------------------------------------------------
// Three-way state getter.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0050fd70 ?GetState@StateGet@exe_i@@QBEHXZ size=29
int StateGet::GetState() const {
    if (m_mode == 1) {
        return 0;
    }
    if (m_mode == 2) {
        return 1;
    }
    return m_sub->m_val;
}

// ---------------------------------------------------------------------------
// 4-float vector helpers (x87).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00517910 ?NegateFrom@Vec4A@exe_i@@QAEXPBM@Z size=37
void Vec4A::NegateFrom(const float* src) {
    m[0] = -src[0];
    m[1] = -src[1];
    m[2] = -src[2];
    m[3] = -src[3];
}

// FUNCTION: SpinTires.exe 0x00517990 ?NegateFrom@Vec4B@exe_i@@QAEXPBM@Z size=37
void Vec4B::NegateFrom(const float* src) {
    m[0] = -src[0];
    m[1] = -src[1];
    m[2] = -src[2];
    m[3] = -src[3];
}

// FUNCTION: SpinTires.exe 0x00517940 ?AddFrom@Vec4C@exe_i@@QAEXPBM@Z size=40
void Vec4C::AddFrom(const float* src) {
    m[0] += src[0];
    m[1] += src[1];
    m[2] += src[2];
    m[3] += src[3];
}

// ---------------------------------------------------------------------------
// Intrusive-list splices.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00513f50 ?SpliceAlt@NodeI@exe_i@@QAEXPAUOwnerI@2@@Z size=76
void NodeI::SpliceAlt(OwnerI* owner) {
    NodeI* t = m_next;
    m_next = t->m_alt;
    if (t->m_alt->m_isnil == 0) {
        t->m_alt->m_prev = this;
    }
    t->m_prev = m_prev;
    NodeI* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_alt = this;
        m_prev = t;
        return;
    }
    NodeI* p = m_prev;
    if (this == p->m_alt) {
        p->m_alt = t;
        t->m_alt = this;
        m_prev = t;
        return;
    }
    p->m_next = t;
    t->m_alt = this;
    m_prev = t;
}

// FUNCTION: SpinTires.exe 0x00513fb0 ?SpliceNext@NodeI@exe_i@@QAEXPAUOwnerI@2@@Z size=80
void NodeI::SpliceNext(OwnerI* owner) {
    NodeI* t = m_alt;
    m_alt = t->m_next;
    if (t->m_next->m_isnil == 0) {
        t->m_next->m_prev = this;
    }
    t->m_prev = m_prev;
    NodeI* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_next = this;
        m_prev = t;
        return;
    }
    NodeI* p = m_prev;
    if (this == p->m_next) {
        p->m_next = t;
        t->m_next = this;
        m_prev = t;
        return;
    }
    p->m_alt = t;
    t->m_next = this;
    m_prev = t;
}

// ---------------------------------------------------------------------------
// Packed nibble counters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0050f470 ?Add@NibA@exe_i@@QAEX_N@Z size=53
void NibA::Add(bool hi) {
    if (!hi) {
        m_lo++;
    } else {
        m_hi++;
    }
}

// FUNCTION: SpinTires.exe 0x0050f4b0 ?Sub@NibA@exe_i@@QAEX_N@Z size=61
void NibA::Sub(bool hi) {
    if (!hi) {
        m_lo--;
    } else {
        m_hi--;
    }
}

// ---------------------------------------------------------------------------
// 48-byte global template copies.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00505910 ?Set@Copy48@exe_i@@QAEXXZ size=102
// RELOC: 0x1 DIR32 _g_Tpl48 addend=0
// RELOC: 0x9 DIR32 _g_Tpl48 addend=4
// RELOC: 0x11 DIR32 _g_Tpl48 addend=8
// RELOC: 0x1a DIR32 _g_Tpl48 addend=0xc
// RELOC: 0x22 DIR32 _g_Tpl48 addend=0x10
// RELOC: 0x2b DIR32 _g_Tpl48 addend=0x14
// RELOC: 0x33 DIR32 _g_Tpl48 addend=0x18
// RELOC: 0x3c DIR32 _g_Tpl48 addend=0x1c
// RELOC: 0x44 DIR32 _g_Tpl48 addend=0x20
// RELOC: 0x4d DIR32 _g_Tpl48 addend=0x24
// RELOC: 0x55 DIR32 _g_Tpl48 addend=0x28
// RELOC: 0x5e DIR32 _g_Tpl48 addend=0x2c
void Copy48::Set() {
    m_t.m_d[0] = g_Tpl48.m_d[0];
    m_t.m_d[1] = g_Tpl48.m_d[1];
    m_t.m_d[2] = g_Tpl48.m_d[2];
    m_t.m_d[3] = g_Tpl48.m_d[3];
    m_t.m_d[4] = g_Tpl48.m_d[4];
    m_t.m_d[5] = g_Tpl48.m_d[5];
    m_t.m_d[6] = g_Tpl48.m_d[6];
    m_t.m_d[7] = g_Tpl48.m_d[7];
    m_t.m_d[8] = g_Tpl48.m_d[8];
    m_t.m_d[9] = g_Tpl48.m_d[9];
    m_t.m_d[10] = g_Tpl48.m_d[10];
    m_t.m_d[11] = g_Tpl48.m_d[11];
}

// Residue: target `mov [ecx+0x2c], edx` vs base `<nop>` (register/schedule: store moved after the first fst pair).
// FUNCTION: SpinTires.exe 0x00505980 ?Init@Copy64@exe_i@@QAEXXZ size=116
// RELOC: 0x1 DIR32 _g_Tpl48 addend=0
// RELOC: 0xb DIR32 _g_Tpl48 addend=4
// RELOC: 0x13 DIR32 _g_Tpl48 addend=8
// RELOC: 0x1c DIR32 _g_Tpl48 addend=0xc
// RELOC: 0x24 DIR32 _g_Tpl48 addend=0x10
// RELOC: 0x2d DIR32 _g_Tpl48 addend=0x14
// RELOC: 0x35 DIR32 _g_Tpl48 addend=0x18
// RELOC: 0x3e DIR32 _g_Tpl48 addend=0x1c
// RELOC: 0x46 DIR32 _g_Tpl48 addend=0x20
// RELOC: 0x4f DIR32 _g_Tpl48 addend=0x24
// RELOC: 0x57 DIR32 _g_Tpl48 addend=0x28
// RELOC: 0x60 DIR32 _g_Tpl48 addend=0x2c
void Copy64::Init() {
    m_t.m_d[0] = g_Tpl48.m_d[0];
    m_t.m_d[1] = g_Tpl48.m_d[1];
    m_t.m_d[2] = g_Tpl48.m_d[2];
    m_t.m_d[3] = g_Tpl48.m_d[3];
    m_t.m_d[4] = g_Tpl48.m_d[4];
    m_t.m_d[5] = g_Tpl48.m_d[5];
    m_t.m_d[6] = g_Tpl48.m_d[6];
    m_t.m_d[7] = g_Tpl48.m_d[7];
    m_t.m_d[8] = g_Tpl48.m_d[8];
    m_t.m_d[9] = g_Tpl48.m_d[9];
    m_t.m_d[10] = g_Tpl48.m_d[10];
    m_t.m_d[11] = g_Tpl48.m_d[11];
    m_z30 = 0.0f;
    m_z34 = 0.0f;
    m_z38 = 0.0f;
    m_z3c = 0.0f;
}

// ---------------------------------------------------------------------------
// Clamp-to-[0,1] setter returning this.
// ---------------------------------------------------------------------------

// Residue: target `sub esp, 0x8` vs base `<nop>`, then x87 select `fcomp`/`lea [esp]` (98B) vs base `fcom`/`jp` (62B) (FP/frame/EH: x87 min/max select).
// FUNCTION: SpinTires.exe 0x005057b0 ?Set@ClampA@exe_i@@QAEPAU12@M@Z size=98
ClampA* ClampA::Set(float v) {
    float lo = 0.0f;
    float hi = 1.0f;
    m_v = v < lo ? lo : (v > hi ? hi : v);
    return this;
}

// ---------------------------------------------------------------------------
// Round up to the next power of two.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005012d0 @FUN_005012d0@4 size=37
extern "C" unsigned __fastcall FUN_005012d0(unsigned n) {
    n--;
    n |= n >> 1;
    n |= n >> 2;
    n |= n >> 4;
    n |= n >> 8;
    n |= n >> 16;
    return n + 1;
}

// ---------------------------------------------------------------------------
// Three-field zeroing helper returning this.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0050a6a0 ?Clear@Zero3@exe_i@@QAEPAU12@XZ size=13
Zero3* Zero3::Clear() {
    m0 = m4 = m8 = 0;
    return this;
}

// ---------------------------------------------------------------------------
// Float comparison leaves (cdecl pointer pairs).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00505890 _FUN_00505890 size=30
extern "C" int __cdecl FUN_00505890(const float* a, const float* b) {
    return *a > *b;
}

// FUNCTION: SpinTires.exe 0x005058b0 _FUN_005058b0 size=30
extern "C" int __cdecl FUN_005058b0(const float* a, const float* b) {
    return *a < *b;
}

// FUNCTION: SpinTires.exe 0x005178f0 _FUN_005178f0 size=28
extern "C" int __cdecl FUN_005178f0(float v, const float* p) {
    return v > *p;
}

} // namespace exe_i

// ---------------------------------------------------------------------------
// Global std::vector-like size helpers (extern "C"; .data pointer triples).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00501400 _FUN_00501400 size=15
// RELOC: 0x1 DIR32 _g_EI_VecA_Last
// RELOC: 0x7 DIR32 _g_EI_VecA_First
extern "C" int __cdecl FUN_00501400() {
    return (g_EI_VecA_Last - g_EI_VecA_First) >> 2;
}

// FUNCTION: SpinTires.exe 0x00501410 _FUN_00501410 size=20
// RELOC: 0x1 DIR32 _g_EI_VecA_Last
// RELOC: 0x7 DIR32 _g_EI_VecA_First
extern "C" int __cdecl FUN_00501410() {
    return ((g_EI_VecA_Last - g_EI_VecA_First) & 0xfffffffc) == 0;
}

// FUNCTION: SpinTires.exe 0x00501970 _FUN_00501970 size=24
// RELOC: 0x2 DIR32 _g_EI_VecA_First
// RELOC: 0xe DIR32 _g_EI_VecA_End
extern "C" int __cdecl FUN_00501970() {
    if (g_EI_VecA_First == 0) {
        return 0;
    }
    return (g_EI_VecA_End - g_EI_VecA_First) >> 2;
}

// FUNCTION: SpinTires.exe 0x005062a0 _FUN_005062a0 size=30
// RELOC: 0x2 DIR32 _g_EI_VecB_Last
// RELOC: 0x8 DIR32 _g_EI_VecB_First
extern "C" int __cdecl FUN_005062a0() {
    return (g_EI_VecB_Last - g_EI_VecB_First) / 104;
}

// FUNCTION: SpinTires.exe 0x00506500 _FUN_00506500 size=29
// RELOC: 0x2 DIR32 _g_EI_VecC_Last
// RELOC: 0x8 DIR32 _g_EI_VecC_First
extern "C" int __cdecl FUN_00506500() {
    return (g_EI_VecC_Last - g_EI_VecC_First) / 12;
}

// FUNCTION: SpinTires.exe 0x00506520 _FUN_00506520 size=34
// RELOC: 0x2 DIR32 _g_EI_VecC_Last
// RELOC: 0x8 DIR32 _g_EI_VecC_First
extern "C" int __cdecl FUN_00506520() {
    return (g_EI_VecC_Last - g_EI_VecC_First) / 12 == 0;
}

// FUNCTION: SpinTires.exe 0x005082b0 _FUN_005082b0 size=36
// RELOC: 0x1 DIR32 _g_EI_VecB_First
// RELOC: 0xc DIR32 _g_EI_VecB_End
extern "C" int __cdecl FUN_005082b0() {
    if (g_EI_VecB_First == 0) {
        return 0;
    }
    return (g_EI_VecB_End - g_EI_VecB_First) / 104;
}

// FUNCTION: SpinTires.exe 0x00508320 _FUN_00508320 size=35
// RELOC: 0x1 DIR32 _g_EI_VecC_First
// RELOC: 0xc DIR32 _g_EI_VecC_End
extern "C" int __cdecl FUN_00508320() {
    if (g_EI_VecC_First == 0) {
        return 0;
    }
    return (g_EI_VecC_End - g_EI_VecC_First) / 12;
}

// FUNCTION: SpinTires.exe 0x00518500 _FUN_00518500 size=15
// RELOC: 0x1 DIR32 _g_EI_VecD_Last
// RELOC: 0x7 DIR32 _g_EI_VecD_First
extern "C" int __cdecl FUN_00518500() {
    return (g_EI_VecD_Last - g_EI_VecD_First) >> 2;
}

// FUNCTION: SpinTires.exe 0x0051b7a0 _FUN_0051b7a0 size=24
// RELOC: 0x2 DIR32 _g_EI_VecD_First
// RELOC: 0xe DIR32 _g_EI_VecD_End
extern "C" int __cdecl FUN_0051b7a0() {
    if (g_EI_VecD_First == 0) {
        return 0;
    }
    return (g_EI_VecD_End - g_EI_VecD_First) >> 2;
}

// FUNCTION: SpinTires.exe 0x0051ef80 _FUN_0051ef80 size=15
// RELOC: 0x1 DIR32 _g_EI_VecE_Last
// RELOC: 0x7 DIR32 _g_EI_VecE_First
extern "C" int __cdecl FUN_0051ef80() {
    return (g_EI_VecE_Last - g_EI_VecE_First) >> 2;
}

// FUNCTION: SpinTires.exe 0x0051fc30 _FUN_0051fc30 size=24
// RELOC: 0x2 DIR32 _g_EI_VecE_First
// RELOC: 0xe DIR32 _g_EI_VecE_End
extern "C" int __cdecl FUN_0051fc30() {
    if (g_EI_VecE_First == 0) {
        return 0;
    }
    return (g_EI_VecE_End - g_EI_VecE_First) >> 2;
}

// ---------------------------------------------------------------------------
// Scalar deleting destructor.
// ---------------------------------------------------------------------------

extern "C" void __stdcall FUN_00ab6450(void* self);
extern "C" void __cdecl FUN_00593f9a(void* p);

// FUNCTION: SpinTires.exe 0x00501330 ?Delete@DelDtorA@exe_i@@QAEPAXI@Z size=31
void* exe_i::DelDtorA::Delete(unsigned flags) {
    FUN_00ab6450(this);
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

extern "C" void __stdcall FUN_00ab2ee0(void* self);
extern "C" void __stdcall FUN_00aa85e0(void* self);
extern "C" void __stdcall FUN_00505400(void* self);
extern "C" void __stdcall FUN_00aa8ba0(void* self);
extern "C" void __stdcall FUN_00505a40(void* self);
extern "C" void __stdcall FUN_0050a220(void* self);
extern "C" void __stdcall FUN_0050f660(void* self);
extern "C" void __stdcall FUN_00a9b370(void* self);
extern "C" void __stdcall FUN_00a94c00(void* self);

// FUNCTION: SpinTires.exe 0x00502640 ?Delete@DelDtorB@exe_i@@QAEPAXI@Z size=31
void* exe_i::DelDtorB::Delete(unsigned flags) {
    FUN_00ab2ee0(this);
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00504860 ?Delete@DelDtorC@exe_i@@QAEPAXI@Z size=31
void* exe_i::DelDtorC::Delete(unsigned flags) {
    FUN_00aa85e0(this);
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00505480 ?Delete@DelDtorD@exe_i@@QAEPAXI@Z size=31
void* exe_i::DelDtorD::Delete(unsigned flags) {
    FUN_00505400(this);
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00505610 ?Delete@DelDtorE@exe_i@@QAEPAXI@Z size=31
void* exe_i::DelDtorE::Delete(unsigned flags) {
    FUN_00aa8ba0(this);
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00506040 ?Delete@DelDtorF@exe_i@@QAEPAXI@Z size=31
void* exe_i::DelDtorF::Delete(unsigned flags) {
    FUN_00505a40(this);
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0050a3f0 ?Delete@DelDtorG@exe_i@@QAEPAXI@Z size=31
void* exe_i::DelDtorG::Delete(unsigned flags) {
    FUN_0050a220(this);
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0050f770 ?Delete@DelDtorH@exe_i@@QAEPAXI@Z size=31
void* exe_i::DelDtorH::Delete(unsigned flags) {
    FUN_0050f660(this);
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x005130b0 ?Delete@DelDtorI@exe_i@@QAEPAXI@Z size=31
void* exe_i::DelDtorI::Delete(unsigned flags) {
    FUN_00a9b370(this);
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00517f10 ?Delete@DelDtorJ@exe_i@@QAEPAXI@Z size=31
void* exe_i::DelDtorJ::Delete(unsigned flags) {
    FUN_00a94c00(this);
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0050b000 ?Delete@DelDtorL@exe_i@@QAEPAXI@Z size=30
void* exe_i::DelDtorL::Delete(unsigned flags) {
    BaseDtor();
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

extern "C" int g_EI_Vt532DC;  // 0x00c532dc
extern "C" int g_EI_Vt53300;  // 0x00c53300

// FUNCTION: SpinTires.exe 0x00517e90 ?Delete@DelVtA@exe_i@@QAEPAXI@Z size=31
// RELOC: 0xa DIR32 _g_EI_Vt532DC
void* exe_i::DelVtA::Delete(unsigned flags) {
    m_vt = &g_EI_Vt532DC;
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00517eb0 ?Delete@DelVtB@exe_i@@QAEPAXI@Z size=31
// RELOC: 0xa DIR32 _g_EI_Vt53300
void* exe_i::DelVtB::Delete(unsigned flags) {
    m_vt = &g_EI_Vt53300;
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

extern "C" int g_EI_Vt52D60;  // 0x00c52d60
extern "C" int g_EI_Vt532BC;  // 0x00c532bc
extern "C" int* __cdecl FUN_0044be20();
extern "C" int* __cdecl FUN_0042f840();

// FUNCTION: SpinTires.exe 0x00502b90 ?Delete@DelVtC@exe_i@@QAEPAXI@Z size=42
// RELOC: 0x5 DIR32 _g_EI_Vt52D60
void* exe_i::DelVtC::Delete(unsigned flags) {
    m_vt = &g_EI_Vt52D60;
    *FUN_0044be20() = 0;
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00517a70 ?Delete@DelVtD@exe_i@@QAEPAXI@Z size=42
// RELOC: 0x5 DIR32 _g_EI_Vt532BC
void* exe_i::DelVtD::Delete(unsigned flags) {
    m_vt = &g_EI_Vt532BC;
    *FUN_0042f840() = 0;
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x005048a0 ?Foo@TwoCallA@exe_i@@QAEXH@Z size=24
void exe_i::TwoCallA::Foo(int arg) {
    reinterpret_cast<exe_i::Base1*>(this)->Dtor1();
    reinterpret_cast<exe_i::Base2*>(this)->Method(arg);
}

// ---------------------------------------------------------------------------
// Imported-CRT wrapper.
// ---------------------------------------------------------------------------

extern "C" char g_EI_StrSrc;  // 0x00c3fd88
extern "C" char g_EI_StrDst;  // 0x00ccc570

extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* dst, unsigned int size, const char* src);

// FUNCTION: SpinTires.exe 0x0051a8f0 _FUN_0051a8f0 size=25
// RELOC: 0x1 DIR32 _g_EI_StrSrc
// RELOC: 0xb DIR32 _g_EI_StrDst
extern "C" void __cdecl FUN_0051a8f0() {
    strcpy_s(&g_EI_StrDst, 0x80, &g_EI_StrSrc);
}

// FUNCTION: SpinTires.exe 0x005013c0 _FUN_005013c0 size=61
// RELOC: 0x1 DIR32 _g_EI_VecA_First
// RELOC: 0x13 DIR32 _g_EI_D00CCEB74
// RELOC: 0x1a DIR32 _g_EI_VecA_First
// RELOC: 0x24 DIR32 _g_EI_VecA_Last
// RELOC: 0x2e DIR32 _g_EI_VecA_End
extern "C" void __cdecl FUN_005013c0() {
    if (g_EI_VecA_First != 0) {
        FUN_00593f9a((void*)g_EI_VecA_First);
    }
    g_EI_VecA_First = 0;
    g_EI_VecA_Last = 0;
    g_EI_VecA_End = 0;
    FUN_00593f9a((void*)g_EI_D00CCEB74);
}

// FUNCTION: SpinTires.exe 0x00506240 _FUN_00506240 size=61
// RELOC: 0x1 DIR32 _g_EI_VecB_First
// RELOC: 0x13 DIR32 _g_EI_D00CCEC78
// RELOC: 0x1a DIR32 _g_EI_VecB_First
// RELOC: 0x24 DIR32 _g_EI_VecB_Last
// RELOC: 0x2e DIR32 _g_EI_VecB_End
extern "C" void __cdecl FUN_00506240() {
    if (g_EI_VecB_First != 0) {
        FUN_00593f9a((void*)g_EI_VecB_First);
    }
    g_EI_VecB_First = 0;
    g_EI_VecB_Last = 0;
    g_EI_VecB_End = 0;
    FUN_00593f9a((void*)g_EI_D00CCEC78);
}

// FUNCTION: SpinTires.exe 0x00506480 _FUN_00506480 size=61
// RELOC: 0x1 DIR32 _g_EI_VecC_First
// RELOC: 0x13 DIR32 _g_EI_D00CCEC90
// RELOC: 0x1a DIR32 _g_EI_VecC_First
// RELOC: 0x24 DIR32 _g_EI_VecC_Last
// RELOC: 0x2e DIR32 _g_EI_VecC_End
extern "C" void __cdecl FUN_00506480() {
    if (g_EI_VecC_First != 0) {
        FUN_00593f9a((void*)g_EI_VecC_First);
    }
    g_EI_VecC_First = 0;
    g_EI_VecC_Last = 0;
    g_EI_VecC_End = 0;
    FUN_00593f9a((void*)g_EI_D00CCEC90);
}

// FUNCTION: SpinTires.exe 0x005183f0 _FUN_005183f0 size=61
// RELOC: 0x1 DIR32 _g_EI_D00CCF2C0
// RELOC: 0x13 DIR32 _g_EI_D00CCF2B4
// RELOC: 0x1a DIR32 _g_EI_D00CCF2C0
// RELOC: 0x24 DIR32 _g_EI_D00CCF2C4
// RELOC: 0x2e DIR32 _g_EI_D00CCF2C8
extern "C" void __cdecl FUN_005183f0() {
    if (g_EI_D00CCF2C0 != 0) {
        FUN_00593f9a((void*)g_EI_D00CCF2C0);
    }
    g_EI_D00CCF2C0 = 0;
    g_EI_D00CCF2C4 = 0;
    g_EI_D00CCF2C8 = 0;
    FUN_00593f9a((void*)g_EI_D00CCF2B4);
}

// FUNCTION: SpinTires.exe 0x005184c0 _FUN_005184c0 size=61
// RELOC: 0x1 DIR32 _g_EI_VecD_First
// RELOC: 0x13 DIR32 _g_EI_D00CCED68
// RELOC: 0x1a DIR32 _g_EI_VecD_First
// RELOC: 0x24 DIR32 _g_EI_VecD_Last
// RELOC: 0x2e DIR32 _g_EI_VecD_End
extern "C" void __cdecl FUN_005184c0() {
    if (g_EI_VecD_First != 0) {
        FUN_00593f9a((void*)g_EI_VecD_First);
    }
    g_EI_VecD_First = 0;
    g_EI_VecD_Last = 0;
    g_EI_VecD_End = 0;
    FUN_00593f9a((void*)g_EI_D00CCED68);
}

// FUNCTION: SpinTires.exe 0x0051ef40 _FUN_0051ef40 size=61
// RELOC: 0x1 DIR32 _g_EI_VecE_First
// RELOC: 0x13 DIR32 _g_EI_D00CCEDDC
// RELOC: 0x1a DIR32 _g_EI_VecE_First
// RELOC: 0x24 DIR32 _g_EI_VecE_Last
// RELOC: 0x2e DIR32 _g_EI_VecE_End
extern "C" void __cdecl FUN_0051ef40() {
    if (g_EI_VecE_First != 0) {
        FUN_00593f9a((void*)g_EI_VecE_First);
    }
    g_EI_VecE_First = 0;
    g_EI_VecE_Last = 0;
    g_EI_VecE_End = 0;
    FUN_00593f9a((void*)g_EI_D00CCEDDC);
}

// ---------------------------------------------------------------------------
// LTCG custom-register blockers (NOT annotated; evidence only).
// Each entry reads at least one argument register before writing it, which no
// standard C++ calling convention can express in single-TU .obj mode; they are
// /GL+/LTCG block copy/compare helpers and float accessors. Format:
//   VA  size  live-in registers (eax/ebx/ecx/edx/esi/edi read before write)
//   0x00500800   58B  live-in: ecx,edx
//   0x005009c0   47B  live-in: ecx,edx
//   0x00500ad0   53B  live-in: ecx,edx
//   0x00500c50   52B  live-in: ecx,edx
//   0x00500de0   50B  live-in: edx
//   0x00500e90   56B  live-in: edx
//   0x00501100   51B  live-in: eax,ecx
//   0x00501160   57B  live-in: eax,ecx
//   0x00501210   54B  live-in: eax,edx
//   0x00501250   60B  live-in: eax,edx
//   0x00502660   30B  live-in: -
//   0x00503e50   35B  live-in: ecx,edx
//   0x00504040   40B  live-in: ecx,edx
//   0x005040a0   47B  live-in: ecx,edx
//   0x00504150   35B  live-in: ecx,edx
//   0x005041d0   52B  live-in: ecx,edx
//   0x00504280   50B  live-in: edx
//   0x005042d0   38B  live-in: edx
//   0x00504440   51B  live-in: eax,ecx
//   0x005044a0   39B  live-in: eax,ecx
//   0x005044e0   54B  live-in: eax,edx
//   0x00504520   42B  live-in: eax,edx
//   0x00504560   51B  live-in: -
//   0x005049c0   13B  live-in: -
//   0x005049d0   13B  live-in: -
//   0x005049e0   13B  live-in: -
//   0x005049f0   13B  live-in: -
//   0x00508850   86B  live-in: -
//   0x005088b0   86B  live-in: -
//   0x00508b70   41B  live-in: ecx,edx
//   0x00508f40   52B  live-in: ecx,edx
//   0x00509100   41B  live-in: ecx,edx
//   0x00509280   47B  live-in: ecx,edx
//   0x00509340   46B  live-in: ecx,edx
//   0x005094f0   44B  live-in: edx
//   0x005099f0   45B  live-in: eax,ecx
//   0x00509a40   51B  live-in: eax,ecx
//   0x00509b20   48B  live-in: eax,edx
//   0x00509b50   54B  live-in: eax,edx
//   0x00509be0   54B  live-in: eax,edx
//   0x00509e40   61B  live-in: -
//   0x0050a360   10B  live-in: -
//   0x0050a470   31B  live-in: -
//   0x0050de40   35B  live-in: ecx,edx
//   0x0050e5f0   35B  live-in: ecx,edx
//   0x0050e770   47B  live-in: ecx,edx
//   0x0050e990   40B  live-in: ecx,edx
//   0x0050e9d0   52B  live-in: ecx,edx
//   0x0050eb90   38B  live-in: edx
//   0x0050ec60   50B  live-in: edx
//   0x0050f020   39B  live-in: eax,ecx
//   0x0050f0a0   51B  live-in: eax,ecx
//   0x0050f200   42B  live-in: eax,edx
//   0x0050f250   54B  live-in: eax,edx
//   0x0050f3a0   54B  live-in: eax,edx
//   0x0050f410   22B  live-in: -
//   0x0050f430   22B  live-in: -
//   0x0050f540   15B  live-in: -
//   0x0050f550   15B  live-in: -
//   0x0050fd30   62B  live-in: ecx,esi
//   0x00511f70   29B  live-in: ecx,edx
//   0x005122f0   53B  live-in: ecx,edx
//   0x00512500   29B  live-in: ecx,edx
//   0x00512650   58B  live-in: ecx,edx
//   0x005129a0   32B  live-in: edx
//   0x005129f0   56B  live-in: edx
//   0x00512c40   60B  live-in: eax,edx
//   0x00512e10   57B  live-in: eax,ecx
//   0x00512ed0   33B  live-in: eax,ecx
//   0x00512f70   60B  live-in: eax,edx
//   0x00513040   36B  live-in: eax,edx
//   0x00514ae0   52B  live-in: ecx,edx
//   0x00514b50   47B  live-in: ecx,edx
//   0x00514c10   50B  live-in: edx
//   0x00514d00   51B  live-in: eax,ecx
//   0x00514d40   54B  live-in: eax,edx
//   0x00517970   18B  live-in: -
//   0x005179d0   11B  live-in: -
//   0x0051e930  255B  live-in: -
//   0x0051ea30   30B  live-in: -
//   0x0051ea50   32B  live-in: -

// ---------------------------------------------------------------------------
// Other documented non-matches:
//   0x005057b0 ClampA::Set (98 B, 0%): the body is a [0,1] clamp but the target
//     uses a caller-clean `ret` epilogue (this in ECX, float argument cleaned by
//     the caller) - an LTCG custom convention, so the epilogue can never match a
//     thiscall spelling (which emits `ret 4`).
//   0x00505980 Copy64::Init (116 B, 93.3%): every instruction matches except
//     that the target schedules `mov [ecx+0x2c],edx` before the four x87 zero
//     stores while MSVC 9 schedules it after the first two (`fst [ecx+0x30]`,
//     `fst [ecx+0x34]`). Twelve source shapes were tried (separate/chained
///    stores, zeros first, interleaved); none reproduces the target schedule.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Global cleanup helpers (delete + reset of .data pointer triples).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00501520 _FUN_00501520 size=13
// RELOC: 0x1 DIR32 _g_EI_D00CCEB74
extern "C" void __cdecl FUN_00501520() {
    FUN_00593f9a((void*)g_EI_D00CCEB74);
}

// FUNCTION: SpinTires.exe 0x00501570 _FUN_00501570 size=49
// RELOC: 0x1 DIR32 _g_EI_VecA_First
// RELOC: 0x14 DIR32 _g_EI_VecA_First
// RELOC: 0x1e DIR32 _g_EI_VecA_Last
// RELOC: 0x28 DIR32 _g_EI_VecA_End
extern "C" void __cdecl FUN_00501570() {
    if (g_EI_VecA_First != 0) {
        FUN_00593f9a((void*)g_EI_VecA_First);
    }
    g_EI_VecA_First = 0;
    g_EI_VecA_Last = 0;
    g_EI_VecA_End = 0;
}

// FUNCTION: SpinTires.exe 0x005015e0 _FUN_005015e0 size=13
// RELOC: 0x1 DIR32 _g_EI_D00CCEB74
extern "C" void __cdecl FUN_005015e0() {
    FUN_00593f9a((void*)g_EI_D00CCEB74);
}

// FUNCTION: SpinTires.exe 0x00506820 _FUN_00506820 size=13
// RELOC: 0x1 DIR32 _g_EI_D00CCEC78
extern "C" void __cdecl FUN_00506820() {
    FUN_00593f9a((void*)g_EI_D00CCEC78);
}

// FUNCTION: SpinTires.exe 0x00506840 _FUN_00506840 size=13
// RELOC: 0x1 DIR32 _g_EI_D00CCEC90
extern "C" void __cdecl FUN_00506840() {
    FUN_00593f9a((void*)g_EI_D00CCEC90);
}

// FUNCTION: SpinTires.exe 0x00506a90 _FUN_00506a90 size=49
// RELOC: 0x1 DIR32 _g_EI_VecB_First
// RELOC: 0x14 DIR32 _g_EI_VecB_First
// RELOC: 0x1e DIR32 _g_EI_VecB_Last
// RELOC: 0x28 DIR32 _g_EI_VecB_End
extern "C" void __cdecl FUN_00506a90() {
    if (g_EI_VecB_First != 0) {
        FUN_00593f9a((void*)g_EI_VecB_First);
    }
    g_EI_VecB_First = 0;
    g_EI_VecB_Last = 0;
    g_EI_VecB_End = 0;
}

// FUNCTION: SpinTires.exe 0x00506b00 _FUN_00506b00 size=13
// RELOC: 0x1 DIR32 _g_EI_D00CCEC78
extern "C" void __cdecl FUN_00506b00() {
    FUN_00593f9a((void*)g_EI_D00CCEC78);
}

// FUNCTION: SpinTires.exe 0x00506e50 _FUN_00506e50 size=49
// RELOC: 0x1 DIR32 _g_EI_VecC_First
// RELOC: 0x14 DIR32 _g_EI_VecC_First
// RELOC: 0x1e DIR32 _g_EI_VecC_Last
// RELOC: 0x28 DIR32 _g_EI_VecC_End
extern "C" void __cdecl FUN_00506e50() {
    if (g_EI_VecC_First != 0) {
        FUN_00593f9a((void*)g_EI_VecC_First);
    }
    g_EI_VecC_First = 0;
    g_EI_VecC_Last = 0;
    g_EI_VecC_End = 0;
}

// FUNCTION: SpinTires.exe 0x00506ec0 _FUN_00506ec0 size=13
// RELOC: 0x1 DIR32 _g_EI_D00CCEC90
extern "C" void __cdecl FUN_00506ec0() {
    FUN_00593f9a((void*)g_EI_D00CCEC90);
}

// FUNCTION: SpinTires.exe 0x00518560 _FUN_00518560 size=13
// RELOC: 0x1 DIR32 _g_EI_D00CCF2B4
extern "C" void __cdecl FUN_00518560() {
    FUN_00593f9a((void*)g_EI_D00CCF2B4);
}

// FUNCTION: SpinTires.exe 0x00518570 _FUN_00518570 size=13
// RELOC: 0x1 DIR32 _g_EI_D00CCED68
extern "C" void __cdecl FUN_00518570() {
    FUN_00593f9a((void*)g_EI_D00CCED68);
}

// FUNCTION: SpinTires.exe 0x00518d90 _FUN_00518d90 size=49
// RELOC: 0x1 DIR32 _g_EI_D00CCF2C0
// RELOC: 0x14 DIR32 _g_EI_D00CCF2C0
// RELOC: 0x1e DIR32 _g_EI_D00CCF2C4
// RELOC: 0x28 DIR32 _g_EI_D00CCF2C8
extern "C" void __cdecl FUN_00518d90() {
    if (g_EI_D00CCF2C0 != 0) {
        FUN_00593f9a((void*)g_EI_D00CCF2C0);
    }
    g_EI_D00CCF2C0 = 0;
    g_EI_D00CCF2C4 = 0;
    g_EI_D00CCF2C8 = 0;
}

// FUNCTION: SpinTires.exe 0x00518e00 _FUN_00518e00 size=13
// RELOC: 0x1 DIR32 _g_EI_D00CCF2B4
extern "C" void __cdecl FUN_00518e00() {
    FUN_00593f9a((void*)g_EI_D00CCF2B4);
}

// FUNCTION: SpinTires.exe 0x00518e60 _FUN_00518e60 size=49
// RELOC: 0x1 DIR32 _g_EI_VecD_First
// RELOC: 0x14 DIR32 _g_EI_VecD_First
// RELOC: 0x1e DIR32 _g_EI_VecD_Last
// RELOC: 0x28 DIR32 _g_EI_VecD_End
extern "C" void __cdecl FUN_00518e60() {
    if (g_EI_VecD_First != 0) {
        FUN_00593f9a((void*)g_EI_VecD_First);
    }
    g_EI_VecD_First = 0;
    g_EI_VecD_Last = 0;
    g_EI_VecD_End = 0;
}

// FUNCTION: SpinTires.exe 0x00518ed0 _FUN_00518ed0 size=13
// RELOC: 0x1 DIR32 _g_EI_D00CCED68
extern "C" void __cdecl FUN_00518ed0() {
    FUN_00593f9a((void*)g_EI_D00CCED68);
}

// FUNCTION: SpinTires.exe 0x0051f5e0 _FUN_0051f5e0 size=13
// RELOC: 0x1 DIR32 _g_EI_D00CCEDDC
extern "C" void __cdecl FUN_0051f5e0() {
    FUN_00593f9a((void*)g_EI_D00CCEDDC);
}

// FUNCTION: SpinTires.exe 0x0051fe40 _FUN_0051fe40 size=49
// RELOC: 0x1 DIR32 _g_EI_VecE_First
// RELOC: 0x14 DIR32 _g_EI_VecE_First
// RELOC: 0x1e DIR32 _g_EI_VecE_Last
// RELOC: 0x28 DIR32 _g_EI_VecE_End
extern "C" void __cdecl FUN_0051fe40() {
    if (g_EI_VecE_First != 0) {
        FUN_00593f9a((void*)g_EI_VecE_First);
    }
    g_EI_VecE_First = 0;
    g_EI_VecE_Last = 0;
    g_EI_VecE_End = 0;
}

// FUNCTION: SpinTires.exe 0x0051fee0 _FUN_0051fee0 size=13
// RELOC: 0x1 DIR32 _g_EI_D00CCEDDC
extern "C" void __cdecl FUN_0051fee0() {
    FUN_00593f9a((void*)g_EI_D00CCEDDC);
}
