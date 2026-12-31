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
    // The four tail floats are one contiguous block zeroed in a loop: this
    // keeps a single fldz hoisted to the top and makes MSVC 9 issue all four
    // x87 stores after the template copy, as the target does.
    float* tail = &m_z30;
    for (int i = 0; i < 4; ++i) {
        tail[i] = 0.0f;
    }
}

// ---------------------------------------------------------------------------
// Clamp-to-[0,1] setter returning this.
// ---------------------------------------------------------------------------

// Residue: target `sub esp, 0x8` vs base `<nop>`, then x87 select `fcomp`/`lea [esp]` (98B) vs base `fcom`/`jp` (62B) (FP/frame/EH: x87 min/max select).
// FUNCTION: SpinTires.exe 0x005057b0 ?Set@ClampA@exe_i@@QAEPAU12@M@Z size=98
ClampA* ClampA::Set(float v) { float lo = 0.0f; float hi = 1.0f; float value = v; if (lo > value) { m_v = lo; return this; } if (hi < value) { value = hi; } m_v = value; return this; }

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

// Globals referenced by the small accessor families appended below.
extern "C" int g_EI_D00C52EF4;   // 0x00c52ef4
extern "C" int g_EI_D00C52CFC;   // 0x00c52cfc
extern "C" int g_EI_D00C52D10;   // 0x00c52d10
extern "C" int g_EI_D00CCC604;   // 0x00ccc604
extern "C" int g_EI_D00CCED9C;   // 0x00cced9c

// ---------------------------------------------------------------------------
// One-byte empty bodies (`ret` only) - 218 stubs across the range.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00500230 _FUN_00500230 size=1
extern "C" void __cdecl FUN_00500230(void) {}

// FUNCTION: SpinTires.exe 0x00500260 _FUN_00500260 size=1
extern "C" void __cdecl FUN_00500260(void) {}

// FUNCTION: SpinTires.exe 0x00500290 _FUN_00500290 size=1
extern "C" void __cdecl FUN_00500290(void) {}

// FUNCTION: SpinTires.exe 0x00500340 _FUN_00500340 size=1
extern "C" void __cdecl FUN_00500340(void) {}

// FUNCTION: SpinTires.exe 0x005003e0 _FUN_005003e0 size=1
extern "C" void __cdecl FUN_005003e0(void) {}

// FUNCTION: SpinTires.exe 0x00500470 _FUN_00500470 size=1
extern "C" void __cdecl FUN_00500470(void) {}

// FUNCTION: SpinTires.exe 0x00500590 _FUN_00500590 size=1
extern "C" void __cdecl FUN_00500590(void) {}

// FUNCTION: SpinTires.exe 0x005006b0 _FUN_005006b0 size=1
extern "C" void __cdecl FUN_005006b0(void) {}

// FUNCTION: SpinTires.exe 0x00500740 _FUN_00500740 size=1
extern "C" void __cdecl FUN_00500740(void) {}

// FUNCTION: SpinTires.exe 0x005007b0 _FUN_005007b0 size=1
extern "C" void __cdecl FUN_005007b0(void) {}

// FUNCTION: SpinTires.exe 0x005007f0 _FUN_005007f0 size=1
extern "C" void __cdecl FUN_005007f0(void) {}

// FUNCTION: SpinTires.exe 0x00500850 _FUN_00500850 size=1
extern "C" void __cdecl FUN_00500850(void) {}

// FUNCTION: SpinTires.exe 0x00500930 _FUN_00500930 size=1
extern "C" void __cdecl FUN_00500930(void) {}

// FUNCTION: SpinTires.exe 0x00500990 _FUN_00500990 size=1
extern "C" void __cdecl FUN_00500990(void) {}

// FUNCTION: SpinTires.exe 0x00500a50 _FUN_00500a50 size=1
extern "C" void __cdecl FUN_00500a50(void) {}

// FUNCTION: SpinTires.exe 0x00500b60 _FUN_00500b60 size=1
extern "C" void __cdecl FUN_00500b60(void) {}

// FUNCTION: SpinTires.exe 0x00500cb0 _FUN_00500cb0 size=1
extern "C" void __cdecl FUN_00500cb0(void) {}

// FUNCTION: SpinTires.exe 0x00500cf0 _FUN_00500cf0 size=1
extern "C" void __cdecl FUN_00500cf0(void) {}

// FUNCTION: SpinTires.exe 0x00500d20 _FUN_00500d20 size=1
extern "C" void __cdecl FUN_00500d20(void) {}

// FUNCTION: SpinTires.exe 0x00501030 _FUN_00501030 size=1
extern "C" void __cdecl FUN_00501030(void) {}

// FUNCTION: SpinTires.exe 0x00501070 _FUN_00501070 size=1
extern "C" void __cdecl FUN_00501070(void) {}

// FUNCTION: SpinTires.exe 0x005010a0 _FUN_005010a0 size=1
extern "C" void __cdecl FUN_005010a0(void) {}

// FUNCTION: SpinTires.exe 0x005010b0 _FUN_005010b0 size=1
extern "C" void __cdecl FUN_005010b0(void) {}

// FUNCTION: SpinTires.exe 0x00501350 _FUN_00501350 size=1
extern "C" void __cdecl FUN_00501350(void) {}

// FUNCTION: SpinTires.exe 0x005015f0 _FUN_005015f0 size=1
extern "C" void __cdecl FUN_005015f0(void) {}

// FUNCTION: SpinTires.exe 0x00501680 _FUN_00501680 size=1
extern "C" void __cdecl FUN_00501680(void) {}

// FUNCTION: SpinTires.exe 0x00501820 _FUN_00501820 size=1
extern "C" void __cdecl FUN_00501820(void) {}

// FUNCTION: SpinTires.exe 0x00501830 _FUN_00501830 size=1
extern "C" void __cdecl FUN_00501830(void) {}

// FUNCTION: SpinTires.exe 0x005020b0 _FUN_005020b0 size=1
extern "C" void __cdecl FUN_005020b0(void) {}

// FUNCTION: SpinTires.exe 0x005021c0 _FUN_005021c0 size=1
extern "C" void __cdecl FUN_005021c0(void) {}

// FUNCTION: SpinTires.exe 0x00502300 _FUN_00502300 size=1
extern "C" void __cdecl FUN_00502300(void) {}

// FUNCTION: SpinTires.exe 0x00502690 _FUN_00502690 size=1
extern "C" void __cdecl FUN_00502690(void) {}

// FUNCTION: SpinTires.exe 0x00502e40 _FUN_00502e40 size=1
extern "C" void __cdecl FUN_00502e40(void) {}

// FUNCTION: SpinTires.exe 0x005030b0 _FUN_005030b0 size=1
extern "C" void __cdecl FUN_005030b0(void) {}

// FUNCTION: SpinTires.exe 0x00503210 _FUN_00503210 size=1
extern "C" void __cdecl FUN_00503210(void) {}

// FUNCTION: SpinTires.exe 0x00503570 _FUN_00503570 size=1
extern "C" void __cdecl FUN_00503570(void) {}

// FUNCTION: SpinTires.exe 0x00503d20 _FUN_00503d20 size=1
extern "C" void __cdecl FUN_00503d20(void) {}

// FUNCTION: SpinTires.exe 0x00503db0 _FUN_00503db0 size=1
extern "C" void __cdecl FUN_00503db0(void) {}

// FUNCTION: SpinTires.exe 0x00503e10 _FUN_00503e10 size=1
extern "C" void __cdecl FUN_00503e10(void) {}

// FUNCTION: SpinTires.exe 0x00503ec0 _FUN_00503ec0 size=1
extern "C" void __cdecl FUN_00503ec0(void) {}

// FUNCTION: SpinTires.exe 0x00503f80 _FUN_00503f80 size=1
extern "C" void __cdecl FUN_00503f80(void) {}

// FUNCTION: SpinTires.exe 0x00503ff0 _FUN_00503ff0 size=1
extern "C" void __cdecl FUN_00503ff0(void) {}

// FUNCTION: SpinTires.exe 0x00504070 _FUN_00504070 size=1
extern "C" void __cdecl FUN_00504070(void) {}

// FUNCTION: SpinTires.exe 0x00504120 _FUN_00504120 size=1
extern "C" void __cdecl FUN_00504120(void) {}

// FUNCTION: SpinTires.exe 0x00504230 _FUN_00504230 size=1
extern "C" void __cdecl FUN_00504230(void) {}

// FUNCTION: SpinTires.exe 0x00504250 _FUN_00504250 size=1
extern "C" void __cdecl FUN_00504250(void) {}

// FUNCTION: SpinTires.exe 0x005043e0 _FUN_005043e0 size=1
extern "C" void __cdecl FUN_005043e0(void) {}

// FUNCTION: SpinTires.exe 0x00504400 _FUN_00504400 size=1
extern "C" void __cdecl FUN_00504400(void) {}

// FUNCTION: SpinTires.exe 0x00504950 _FUN_00504950 size=1
extern "C" void __cdecl FUN_00504950(void) {}

// FUNCTION: SpinTires.exe 0x00506830 _FUN_00506830 size=1
extern "C" void __cdecl FUN_00506830(void) {}

// FUNCTION: SpinTires.exe 0x00506b10 _FUN_00506b10 size=1
extern "C" void __cdecl FUN_00506b10(void) {}

// FUNCTION: SpinTires.exe 0x00506ed0 _FUN_00506ed0 size=1
extern "C" void __cdecl FUN_00506ed0(void) {}

// FUNCTION: SpinTires.exe 0x00507000 _FUN_00507000 size=1
extern "C" void __cdecl FUN_00507000(void) {}

// FUNCTION: SpinTires.exe 0x005072b0 _FUN_005072b0 size=1
extern "C" void __cdecl FUN_005072b0(void) {}

// FUNCTION: SpinTires.exe 0x00507870 _FUN_00507870 size=1
extern "C" void __cdecl FUN_00507870(void) {}

// FUNCTION: SpinTires.exe 0x00507fd0 _FUN_00507fd0 size=1
extern "C" void __cdecl FUN_00507fd0(void) {}

// FUNCTION: SpinTires.exe 0x00508420 _FUN_00508420 size=1
extern "C" void __cdecl FUN_00508420(void) {}

// FUNCTION: SpinTires.exe 0x005089b0 _FUN_005089b0 size=1
extern "C" void __cdecl FUN_005089b0(void) {}

// FUNCTION: SpinTires.exe 0x00508a50 _FUN_00508a50 size=1
extern "C" void __cdecl FUN_00508a50(void) {}

// FUNCTION: SpinTires.exe 0x00508b30 _FUN_00508b30 size=1
extern "C" void __cdecl FUN_00508b30(void) {}

// FUNCTION: SpinTires.exe 0x00508bd0 _FUN_00508bd0 size=1
extern "C" void __cdecl FUN_00508bd0(void) {}

// FUNCTION: SpinTires.exe 0x00508da0 _FUN_00508da0 size=1
extern "C" void __cdecl FUN_00508da0(void) {}

// FUNCTION: SpinTires.exe 0x00508db0 _FUN_00508db0 size=1
extern "C" void __cdecl FUN_00508db0(void) {}

// FUNCTION: SpinTires.exe 0x00508e20 _FUN_00508e20 size=1
extern "C" void __cdecl FUN_00508e20(void) {}

// FUNCTION: SpinTires.exe 0x00508ec0 _FUN_00508ec0 size=1
extern "C" void __cdecl FUN_00508ec0(void) {}

// FUNCTION: SpinTires.exe 0x00508f80 _FUN_00508f80 size=1
extern "C" void __cdecl FUN_00508f80(void) {}

// FUNCTION: SpinTires.exe 0x00509080 _FUN_00509080 size=1
extern "C" void __cdecl FUN_00509080(void) {}

// FUNCTION: SpinTires.exe 0x005090d0 _FUN_005090d0 size=1
extern "C" void __cdecl FUN_005090d0(void) {}

// FUNCTION: SpinTires.exe 0x005092b0 _FUN_005092b0 size=1
extern "C" void __cdecl FUN_005092b0(void) {}

// FUNCTION: SpinTires.exe 0x00509370 _FUN_00509370 size=1
extern "C" void __cdecl FUN_00509370(void) {}

// FUNCTION: SpinTires.exe 0x005093a0 _FUN_005093a0 size=1
extern "C" void __cdecl FUN_005093a0(void) {}

// FUNCTION: SpinTires.exe 0x005093d0 _FUN_005093d0 size=1
extern "C" void __cdecl FUN_005093d0(void) {}

// FUNCTION: SpinTires.exe 0x00509470 _FUN_00509470 size=1
extern "C" void __cdecl FUN_00509470(void) {}

// FUNCTION: SpinTires.exe 0x005096f0 _FUN_005096f0 size=1
extern "C" void __cdecl FUN_005096f0(void) {}

// FUNCTION: SpinTires.exe 0x00509720 _FUN_00509720 size=1
extern "C" void __cdecl FUN_00509720(void) {}

// FUNCTION: SpinTires.exe 0x005097c0 _FUN_005097c0 size=1
extern "C" void __cdecl FUN_005097c0(void) {}

// FUNCTION: SpinTires.exe 0x0050a460 _FUN_0050a460 size=1
extern "C" void __cdecl FUN_0050a460(void) {}

// FUNCTION: SpinTires.exe 0x0050a490 _FUN_0050a490 size=1
extern "C" void __cdecl FUN_0050a490(void) {}

// FUNCTION: SpinTires.exe 0x0050b4b0 _FUN_0050b4b0 size=1
extern "C" void __cdecl FUN_0050b4b0(void) {}

// FUNCTION: SpinTires.exe 0x0050b870 _FUN_0050b870 size=1
extern "C" void __cdecl FUN_0050b870(void) {}

// FUNCTION: SpinTires.exe 0x0050b930 _FUN_0050b930 size=1
extern "C" void __cdecl FUN_0050b930(void) {}

// FUNCTION: SpinTires.exe 0x0050b9f0 _FUN_0050b9f0 size=1
extern "C" void __cdecl FUN_0050b9f0(void) {}

// FUNCTION: SpinTires.exe 0x0050bb20 _FUN_0050bb20 size=1
extern "C" void __cdecl FUN_0050bb20(void) {}

// FUNCTION: SpinTires.exe 0x0050bc70 _FUN_0050bc70 size=1
extern "C" void __cdecl FUN_0050bc70(void) {}

// FUNCTION: SpinTires.exe 0x0050c070 _FUN_0050c070 size=1
extern "C" void __cdecl FUN_0050c070(void) {}

// FUNCTION: SpinTires.exe 0x0050c090 _FUN_0050c090 size=1
extern "C" void __cdecl FUN_0050c090(void) {}

// FUNCTION: SpinTires.exe 0x0050c160 _FUN_0050c160 size=1
extern "C" void __cdecl FUN_0050c160(void) {}

// FUNCTION: SpinTires.exe 0x0050c650 _FUN_0050c650 size=1
extern "C" void __cdecl FUN_0050c650(void) {}

// FUNCTION: SpinTires.exe 0x0050ca50 _FUN_0050ca50 size=1
extern "C" void __cdecl FUN_0050ca50(void) {}

// FUNCTION: SpinTires.exe 0x0050cab0 _FUN_0050cab0 size=1
extern "C" void __cdecl FUN_0050cab0(void) {}

// FUNCTION: SpinTires.exe 0x0050cb90 _FUN_0050cb90 size=1
extern "C" void __cdecl FUN_0050cb90(void) {}

// FUNCTION: SpinTires.exe 0x0050cc70 _FUN_0050cc70 size=1
extern "C" void __cdecl FUN_0050cc70(void) {}

// FUNCTION: SpinTires.exe 0x0050d250 _FUN_0050d250 size=1
extern "C" void __cdecl FUN_0050d250(void) {}

// FUNCTION: SpinTires.exe 0x0050dc60 _FUN_0050dc60 size=1
extern "C" void __cdecl FUN_0050dc60(void) {}

// FUNCTION: SpinTires.exe 0x0050dd40 _FUN_0050dd40 size=1
extern "C" void __cdecl FUN_0050dd40(void) {}

// FUNCTION: SpinTires.exe 0x0050ddb0 _FUN_0050ddb0 size=1
extern "C" void __cdecl FUN_0050ddb0(void) {}

// FUNCTION: SpinTires.exe 0x0050ddc0 _FUN_0050ddc0 size=1
extern "C" void __cdecl FUN_0050ddc0(void) {}

// FUNCTION: SpinTires.exe 0x0050de00 _FUN_0050de00 size=1
extern "C" void __cdecl FUN_0050de00(void) {}

// FUNCTION: SpinTires.exe 0x0050deb0 _FUN_0050deb0 size=1
extern "C" void __cdecl FUN_0050deb0(void) {}

// FUNCTION: SpinTires.exe 0x0050df60 _FUN_0050df60 size=1
extern "C" void __cdecl FUN_0050df60(void) {}

// FUNCTION: SpinTires.exe 0x0050df70 _FUN_0050df70 size=1
extern "C" void __cdecl FUN_0050df70(void) {}

// FUNCTION: SpinTires.exe 0x0050e040 _FUN_0050e040 size=1
extern "C" void __cdecl FUN_0050e040(void) {}

// FUNCTION: SpinTires.exe 0x0050e070 _FUN_0050e070 size=1
extern "C" void __cdecl FUN_0050e070(void) {}

// FUNCTION: SpinTires.exe 0x0050e080 _FUN_0050e080 size=1
extern "C" void __cdecl FUN_0050e080(void) {}

// FUNCTION: SpinTires.exe 0x0050e0b0 _FUN_0050e0b0 size=1
extern "C" void __cdecl FUN_0050e0b0(void) {}

// FUNCTION: SpinTires.exe 0x0050e0c0 _FUN_0050e0c0 size=1
extern "C" void __cdecl FUN_0050e0c0(void) {}

// FUNCTION: SpinTires.exe 0x0050e0f0 _FUN_0050e0f0 size=1
extern "C" void __cdecl FUN_0050e0f0(void) {}

// FUNCTION: SpinTires.exe 0x0050e150 _FUN_0050e150 size=1
extern "C" void __cdecl FUN_0050e150(void) {}

// FUNCTION: SpinTires.exe 0x0050e1d0 _FUN_0050e1d0 size=1
extern "C" void __cdecl FUN_0050e1d0(void) {}

// FUNCTION: SpinTires.exe 0x0050e260 _FUN_0050e260 size=1
extern "C" void __cdecl FUN_0050e260(void) {}

// FUNCTION: SpinTires.exe 0x0050e410 _FUN_0050e410 size=1
extern "C" void __cdecl FUN_0050e410(void) {}

// FUNCTION: SpinTires.exe 0x0050e4a0 _FUN_0050e4a0 size=1
extern "C" void __cdecl FUN_0050e4a0(void) {}

// FUNCTION: SpinTires.exe 0x0050e550 _FUN_0050e550 size=1
extern "C" void __cdecl FUN_0050e550(void) {}

// FUNCTION: SpinTires.exe 0x0050e570 _FUN_0050e570 size=1
extern "C" void __cdecl FUN_0050e570(void) {}

// FUNCTION: SpinTires.exe 0x0050e5c0 _FUN_0050e5c0 size=1
extern "C" void __cdecl FUN_0050e5c0(void) {}

// FUNCTION: SpinTires.exe 0x0050e6d0 _FUN_0050e6d0 size=1
extern "C" void __cdecl FUN_0050e6d0(void) {}

// FUNCTION: SpinTires.exe 0x0050e6f0 _FUN_0050e6f0 size=1
extern "C" void __cdecl FUN_0050e6f0(void) {}

// FUNCTION: SpinTires.exe 0x0050e800 _FUN_0050e800 size=1
extern "C" void __cdecl FUN_0050e800(void) {}

// FUNCTION: SpinTires.exe 0x0050e840 _FUN_0050e840 size=1
extern "C" void __cdecl FUN_0050e840(void) {}

// FUNCTION: SpinTires.exe 0x0050e880 _FUN_0050e880 size=1
extern "C" void __cdecl FUN_0050e880(void) {}

// FUNCTION: SpinTires.exe 0x0050e9c0 _FUN_0050e9c0 size=1
extern "C" void __cdecl FUN_0050e9c0(void) {}

// FUNCTION: SpinTires.exe 0x0050ea20 _FUN_0050ea20 size=1
extern "C" void __cdecl FUN_0050ea20(void) {}

// FUNCTION: SpinTires.exe 0x0050ea50 _FUN_0050ea50 size=1
extern "C" void __cdecl FUN_0050ea50(void) {}

// FUNCTION: SpinTires.exe 0x0050ed70 _FUN_0050ed70 size=1
extern "C" void __cdecl FUN_0050ed70(void) {}

// FUNCTION: SpinTires.exe 0x0050eda0 _FUN_0050eda0 size=1
extern "C" void __cdecl FUN_0050eda0(void) {}

// FUNCTION: SpinTires.exe 0x0050efd0 _FUN_0050efd0 size=1
extern "C" void __cdecl FUN_0050efd0(void) {}

// FUNCTION: SpinTires.exe 0x0050f050 _FUN_0050f050 size=1
extern "C" void __cdecl FUN_0050f050(void) {}

// FUNCTION: SpinTires.exe 0x0050f0e0 _FUN_0050f0e0 size=1
extern "C" void __cdecl FUN_0050f0e0(void) {}

// FUNCTION: SpinTires.exe 0x0050f110 _FUN_0050f110 size=1
extern "C" void __cdecl FUN_0050f110(void) {}

// FUNCTION: SpinTires.exe 0x0050f140 _FUN_0050f140 size=1
extern "C" void __cdecl FUN_0050f140(void) {}

// FUNCTION: SpinTires.exe 0x00510140 _FUN_00510140 size=1
extern "C" void __cdecl FUN_00510140(void) {}

// FUNCTION: SpinTires.exe 0x005103b0 _FUN_005103b0 size=1
extern "C" void __cdecl FUN_005103b0(void) {}

// FUNCTION: SpinTires.exe 0x005109a0 _FUN_005109a0 size=1
extern "C" void __cdecl FUN_005109a0(void) {}

// FUNCTION: SpinTires.exe 0x00510ef0 _FUN_00510ef0 size=1
extern "C" void __cdecl FUN_00510ef0(void) {}

// FUNCTION: SpinTires.exe 0x00511730 _FUN_00511730 size=1
extern "C" void __cdecl FUN_00511730(void) {}

// FUNCTION: SpinTires.exe 0x00511ec0 _FUN_00511ec0 size=1
extern "C" void __cdecl FUN_00511ec0(void) {}

// FUNCTION: SpinTires.exe 0x00511f30 _FUN_00511f30 size=1
extern "C" void __cdecl FUN_00511f30(void) {}

// FUNCTION: SpinTires.exe 0x005120d0 _FUN_005120d0 size=1
extern "C" void __cdecl FUN_005120d0(void) {}

// FUNCTION: SpinTires.exe 0x00512100 _FUN_00512100 size=1
extern "C" void __cdecl FUN_00512100(void) {}

// FUNCTION: SpinTires.exe 0x005121b0 _FUN_005121b0 size=1
extern "C" void __cdecl FUN_005121b0(void) {}

// FUNCTION: SpinTires.exe 0x00512260 _FUN_00512260 size=1
extern "C" void __cdecl FUN_00512260(void) {}

// FUNCTION: SpinTires.exe 0x00512380 _FUN_00512380 size=1
extern "C" void __cdecl FUN_00512380(void) {}

// FUNCTION: SpinTires.exe 0x005124d0 _FUN_005124d0 size=1
extern "C" void __cdecl FUN_005124d0(void) {}

// FUNCTION: SpinTires.exe 0x005125c0 _FUN_005125c0 size=1
extern "C" void __cdecl FUN_005125c0(void) {}

// FUNCTION: SpinTires.exe 0x00512640 _FUN_00512640 size=1
extern "C" void __cdecl FUN_00512640(void) {}

// FUNCTION: SpinTires.exe 0x005128b0 _FUN_005128b0 size=1
extern "C" void __cdecl FUN_005128b0(void) {}

// FUNCTION: SpinTires.exe 0x00512940 _FUN_00512940 size=1
extern "C" void __cdecl FUN_00512940(void) {}

// FUNCTION: SpinTires.exe 0x00512ce0 _FUN_00512ce0 size=1
extern "C" void __cdecl FUN_00512ce0(void) {}

// FUNCTION: SpinTires.exe 0x00512d70 _FUN_00512d70 size=1
extern "C" void __cdecl FUN_00512d70(void) {}

// FUNCTION: SpinTires.exe 0x00512dc0 _FUN_00512dc0 size=1
extern "C" void __cdecl FUN_00512dc0(void) {}

// FUNCTION: SpinTires.exe 0x00513730 _FUN_00513730 size=1
extern "C" void __cdecl FUN_00513730(void) {}

// FUNCTION: SpinTires.exe 0x00513760 _FUN_00513760 size=1
extern "C" void __cdecl FUN_00513760(void) {}

// FUNCTION: SpinTires.exe 0x00513a00 _FUN_00513a00 size=1
extern "C" void __cdecl FUN_00513a00(void) {}

// FUNCTION: SpinTires.exe 0x00513b10 _FUN_00513b10 size=1
extern "C" void __cdecl FUN_00513b10(void) {}

// FUNCTION: SpinTires.exe 0x00514070 _FUN_00514070 size=1
extern "C" void __cdecl FUN_00514070(void) {}

// FUNCTION: SpinTires.exe 0x005148e0 _FUN_005148e0 size=1
extern "C" void __cdecl FUN_005148e0(void) {}

// FUNCTION: SpinTires.exe 0x00514970 _FUN_00514970 size=1
extern "C" void __cdecl FUN_00514970(void) {}

// FUNCTION: SpinTires.exe 0x005149d0 _FUN_005149d0 size=1
extern "C" void __cdecl FUN_005149d0(void) {}

// FUNCTION: SpinTires.exe 0x005149e0 _FUN_005149e0 size=1
extern "C" void __cdecl FUN_005149e0(void) {}

// FUNCTION: SpinTires.exe 0x00514a50 _FUN_00514a50 size=1
extern "C" void __cdecl FUN_00514a50(void) {}

// FUNCTION: SpinTires.exe 0x00514a80 _FUN_00514a80 size=1
extern "C" void __cdecl FUN_00514a80(void) {}

// FUNCTION: SpinTires.exe 0x00514b20 _FUN_00514b20 size=1
extern "C" void __cdecl FUN_00514b20(void) {}

// FUNCTION: SpinTires.exe 0x00514bf0 _FUN_00514bf0 size=1
extern "C" void __cdecl FUN_00514bf0(void) {}

// FUNCTION: SpinTires.exe 0x00514cd0 _FUN_00514cd0 size=1
extern "C" void __cdecl FUN_00514cd0(void) {}

// FUNCTION: SpinTires.exe 0x00515470 _FUN_00515470 size=1
extern "C" void __cdecl FUN_00515470(void) {}

// FUNCTION: SpinTires.exe 0x005157d0 _FUN_005157d0 size=1
extern "C" void __cdecl FUN_005157d0(void) {}

// FUNCTION: SpinTires.exe 0x00515a50 _FUN_00515a50 size=1
extern "C" void __cdecl FUN_00515a50(void) {}

// FUNCTION: SpinTires.exe 0x00515dc0 _FUN_00515dc0 size=1
extern "C" void __cdecl FUN_00515dc0(void) {}

// FUNCTION: SpinTires.exe 0x00516090 _FUN_00516090 size=1
extern "C" void __cdecl FUN_00516090(void) {}

// FUNCTION: SpinTires.exe 0x005168d0 _FUN_005168d0 size=1
extern "C" void __cdecl FUN_005168d0(void) {}

// FUNCTION: SpinTires.exe 0x00516960 _FUN_00516960 size=1
extern "C" void __cdecl FUN_00516960(void) {}

// FUNCTION: SpinTires.exe 0x00516a50 _FUN_00516a50 size=1
extern "C" void __cdecl FUN_00516a50(void) {}

// FUNCTION: SpinTires.exe 0x00516b20 _FUN_00516b20 size=1
extern "C" void __cdecl FUN_00516b20(void) {}

// FUNCTION: SpinTires.exe 0x00516b90 _FUN_00516b90 size=1
extern "C" void __cdecl FUN_00516b90(void) {}

// FUNCTION: SpinTires.exe 0x00516c80 _FUN_00516c80 size=1
extern "C" void __cdecl FUN_00516c80(void) {}

// FUNCTION: SpinTires.exe 0x00516d20 _FUN_00516d20 size=1
extern "C" void __cdecl FUN_00516d20(void) {}

// FUNCTION: SpinTires.exe 0x00517310 _FUN_00517310 size=1
extern "C" void __cdecl FUN_00517310(void) {}

// FUNCTION: SpinTires.exe 0x00517340 _FUN_00517340 size=1
extern "C" void __cdecl FUN_00517340(void) {}

// FUNCTION: SpinTires.exe 0x00517da0 _FUN_00517da0 size=1
extern "C" void __cdecl FUN_00517da0(void) {}

// FUNCTION: SpinTires.exe 0x00517db0 _FUN_00517db0 size=1
extern "C" void __cdecl FUN_00517db0(void) {}

// FUNCTION: SpinTires.exe 0x00517dd0 _FUN_00517dd0 size=1
extern "C" void __cdecl FUN_00517dd0(void) {}

// FUNCTION: SpinTires.exe 0x00518a40 _FUN_00518a40 size=1
extern "C" void __cdecl FUN_00518a40(void) {}

// FUNCTION: SpinTires.exe 0x00518c00 _FUN_00518c00 size=1
extern "C" void __cdecl FUN_00518c00(void) {}

// FUNCTION: SpinTires.exe 0x00518e10 _FUN_00518e10 size=1
extern "C" void __cdecl FUN_00518e10(void) {}

// FUNCTION: SpinTires.exe 0x00518ee0 _FUN_00518ee0 size=1
extern "C" void __cdecl FUN_00518ee0(void) {}

// FUNCTION: SpinTires.exe 0x00518f30 _FUN_00518f30 size=1
extern "C" void __cdecl FUN_00518f30(void) {}

// FUNCTION: SpinTires.exe 0x00519550 _FUN_00519550 size=1
extern "C" void __cdecl FUN_00519550(void) {}

// FUNCTION: SpinTires.exe 0x00519ba0 _FUN_00519ba0 size=1
extern "C" void __cdecl FUN_00519ba0(void) {}

// FUNCTION: SpinTires.exe 0x00519c90 _FUN_00519c90 size=1
extern "C" void __cdecl FUN_00519c90(void) {}

// FUNCTION: SpinTires.exe 0x00519f40 _FUN_00519f40 size=1
extern "C" void __cdecl FUN_00519f40(void) {}

// FUNCTION: SpinTires.exe 0x0051ab30 _FUN_0051ab30 size=1
extern "C" void __cdecl FUN_0051ab30(void) {}

// FUNCTION: SpinTires.exe 0x0051ab40 _FUN_0051ab40 size=1
extern "C" void __cdecl FUN_0051ab40(void) {}

// FUNCTION: SpinTires.exe 0x0051abd0 _FUN_0051abd0 size=1
extern "C" void __cdecl FUN_0051abd0(void) {}

// FUNCTION: SpinTires.exe 0x0051aca0 _FUN_0051aca0 size=1
extern "C" void __cdecl FUN_0051aca0(void) {}

// FUNCTION: SpinTires.exe 0x0051acb0 _FUN_0051acb0 size=1
extern "C" void __cdecl FUN_0051acb0(void) {}

// FUNCTION: SpinTires.exe 0x0051ad20 _FUN_0051ad20 size=1
extern "C" void __cdecl FUN_0051ad20(void) {}

// FUNCTION: SpinTires.exe 0x0051ade0 _FUN_0051ade0 size=1
extern "C" void __cdecl FUN_0051ade0(void) {}

// FUNCTION: SpinTires.exe 0x0051c970 _FUN_0051c970 size=1
extern "C" void __cdecl FUN_0051c970(void) {}

// FUNCTION: SpinTires.exe 0x0051ce40 _FUN_0051ce40 size=1
extern "C" void __cdecl FUN_0051ce40(void) {}

// FUNCTION: SpinTires.exe 0x0051cfe0 _FUN_0051cfe0 size=1
extern "C" void __cdecl FUN_0051cfe0(void) {}

// FUNCTION: SpinTires.exe 0x0051d120 _FUN_0051d120 size=1
extern "C" void __cdecl FUN_0051d120(void) {}

// FUNCTION: SpinTires.exe 0x0051d190 _FUN_0051d190 size=1
extern "C" void __cdecl FUN_0051d190(void) {}

// FUNCTION: SpinTires.exe 0x0051d260 _FUN_0051d260 size=1
extern "C" void __cdecl FUN_0051d260(void) {}

// FUNCTION: SpinTires.exe 0x0051d2f0 _FUN_0051d2f0 size=1
extern "C" void __cdecl FUN_0051d2f0(void) {}

// FUNCTION: SpinTires.exe 0x0051d310 _FUN_0051d310 size=1
extern "C" void __cdecl FUN_0051d310(void) {}

// FUNCTION: SpinTires.exe 0x0051d720 _FUN_0051d720 size=1
extern "C" void __cdecl FUN_0051d720(void) {}

// FUNCTION: SpinTires.exe 0x0051de30 _FUN_0051de30 size=1
extern "C" void __cdecl FUN_0051de30(void) {}

// FUNCTION: SpinTires.exe 0x0051df20 _FUN_0051df20 size=1
extern "C" void __cdecl FUN_0051df20(void) {}

// FUNCTION: SpinTires.exe 0x0051dff0 _FUN_0051dff0 size=1
extern "C" void __cdecl FUN_0051dff0(void) {}

// FUNCTION: SpinTires.exe 0x0051e0b0 _FUN_0051e0b0 size=1
extern "C" void __cdecl FUN_0051e0b0(void) {}

// FUNCTION: SpinTires.exe 0x0051e1a0 _FUN_0051e1a0 size=1
extern "C" void __cdecl FUN_0051e1a0(void) {}

// FUNCTION: SpinTires.exe 0x0051e1e0 _FUN_0051e1e0 size=1
extern "C" void __cdecl FUN_0051e1e0(void) {}

// FUNCTION: SpinTires.exe 0x0051e4e0 _FUN_0051e4e0 size=1
extern "C" void __cdecl FUN_0051e4e0(void) {}

// FUNCTION: SpinTires.exe 0x0051e510 _FUN_0051e510 size=1
extern "C" void __cdecl FUN_0051e510(void) {}

// FUNCTION: SpinTires.exe 0x0051e540 _FUN_0051e540 size=1
extern "C" void __cdecl FUN_0051e540(void) {}

// FUNCTION: SpinTires.exe 0x0051e570 _FUN_0051e570 size=1
extern "C" void __cdecl FUN_0051e570(void) {}

// FUNCTION: SpinTires.exe 0x0051fbd0 _FUN_0051fbd0 size=1
extern "C" void __cdecl FUN_0051fbd0(void) {}

// FUNCTION: SpinTires.exe 0x0051fef0 _FUN_0051fef0 size=1
extern "C" void __cdecl FUN_0051fef0(void) {}

// ---------------------------------------------------------------------------
// Constant-return accessors: 0x3fffffff.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00501670 _FUN_00501670 size=6
extern "C" int __cdecl FUN_00501670() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00501770 _FUN_00501770 size=6
extern "C" int __cdecl FUN_00501770() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x0050d000 _FUN_0050d000 size=6
extern "C" int __cdecl FUN_0050d000() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x0050d140 _FUN_0050d140 size=6
extern "C" int __cdecl FUN_0050d140() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x0050d340 _FUN_0050d340 size=6
extern "C" int __cdecl FUN_0050d340() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x0050d3d0 _FUN_0050d3d0 size=6
extern "C" int __cdecl FUN_0050d3d0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x0050d460 _FUN_0050d460 size=6
extern "C" int __cdecl FUN_0050d460() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x0050d8e0 _FUN_0050d8e0 size=6
extern "C" int __cdecl FUN_0050d8e0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x0050d900 _FUN_0050d900 size=6
extern "C" int __cdecl FUN_0050d900() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x0050d910 _FUN_0050d910 size=6
extern "C" int __cdecl FUN_0050d910() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x0050d920 _FUN_0050d920 size=6
extern "C" int __cdecl FUN_0050d920() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00510ee0 _FUN_00510ee0 size=6
extern "C" int __cdecl FUN_00510ee0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x005118a0 _FUN_005118a0 size=6
extern "C" int __cdecl FUN_005118a0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00513e30 _FUN_00513e30 size=6
extern "C" int __cdecl FUN_00513e30() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00515db0 _FUN_00515db0 size=6
extern "C" int __cdecl FUN_00515db0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00516080 _FUN_00516080 size=6
extern "C" int __cdecl FUN_00516080() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x005164e0 _FUN_005164e0 size=6
extern "C" int __cdecl FUN_005164e0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x005164f0 _FUN_005164f0 size=6
extern "C" int __cdecl FUN_005164f0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x005193e0 _FUN_005193e0 size=6
extern "C" int __cdecl FUN_005193e0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00519540 _FUN_00519540 size=6
extern "C" int __cdecl FUN_00519540() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00519b90 _FUN_00519b90 size=6
extern "C" int __cdecl FUN_00519b90() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00519c80 _FUN_00519c80 size=6
extern "C" int __cdecl FUN_00519c80() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00519f50 _FUN_00519f50 size=6
extern "C" int __cdecl FUN_00519f50() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x0051a0d0 _FUN_0051a0d0 size=6
extern "C" int __cdecl FUN_0051a0d0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x0051a0e0 _FUN_0051a0e0 size=6
extern "C" int __cdecl FUN_0051a0e0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x0051a0f0 _FUN_0051a0f0 size=6
extern "C" int __cdecl FUN_0051a0f0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x0051c960 _FUN_0051c960 size=6
extern "C" int __cdecl FUN_0051c960() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x0051cc60 _FUN_0051cc60 size=6
extern "C" int __cdecl FUN_0051cc60() { return 0x3fffffff; }

// ---------------------------------------------------------------------------
// Constant-return accessors: 0xfffffff.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00503200 _FUN_00503200 size=6
extern "C" int __cdecl FUN_00503200() { return 0xfffffff; }

// FUNCTION: SpinTires.exe 0x00503a60 _FUN_00503a60 size=6
extern "C" int __cdecl FUN_00503a60() { return 0xfffffff; }

// FUNCTION: SpinTires.exe 0x00508410 _FUN_00508410 size=6
extern "C" int __cdecl FUN_00508410() { return 0xfffffff; }

// FUNCTION: SpinTires.exe 0x00508700 _FUN_00508700 size=6
extern "C" int __cdecl FUN_00508700() { return 0xfffffff; }

// FUNCTION: SpinTires.exe 0x0050d240 _FUN_0050d240 size=6
extern "C" int __cdecl FUN_0050d240() { return 0xfffffff; }

// FUNCTION: SpinTires.exe 0x0050d8f0 _FUN_0050d8f0 size=6
extern "C" int __cdecl FUN_0050d8f0() { return 0xfffffff; }

// FUNCTION: SpinTires.exe 0x00513b00 _FUN_00513b00 size=6
extern "C" int __cdecl FUN_00513b00() { return 0xfffffff; }

// FUNCTION: SpinTires.exe 0x00514230 _FUN_00514230 size=6
extern "C" int __cdecl FUN_00514230() { return 0xfffffff; }

// ---------------------------------------------------------------------------
// Constant-return accessors: 0xaaaaaaa.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00508380 _FUN_00508380 size=6
extern "C" int __cdecl FUN_00508380() { return 0xaaaaaaa; }

// FUNCTION: SpinTires.exe 0x005086f0 _FUN_005086f0 size=6
extern "C" int __cdecl FUN_005086f0() { return 0xaaaaaaa; }

// FUNCTION: SpinTires.exe 0x0050d4f0 _FUN_0050d4f0 size=6
extern "C" int __cdecl FUN_0050d4f0() { return 0xaaaaaaa; }

// FUNCTION: SpinTires.exe 0x0050d930 _FUN_0050d930 size=6
extern "C" int __cdecl FUN_0050d930() { return 0xaaaaaaa; }

// FUNCTION: SpinTires.exe 0x005109d0 _FUN_005109d0 size=6
extern "C" int __cdecl FUN_005109d0() { return 0xaaaaaaa; }

// FUNCTION: SpinTires.exe 0x00511890 _FUN_00511890 size=6
extern "C" int __cdecl FUN_00511890() { return 0xaaaaaaa; }

// FUNCTION: SpinTires.exe 0x00517ad0 _FUN_00517ad0 size=6
extern "C" int __cdecl FUN_00517ad0() { return 0xaaaaaaa; }

// FUNCTION: SpinTires.exe 0x00517b90 _FUN_00517b90 size=6
extern "C" int __cdecl FUN_00517b90() { return 0xaaaaaaa; }

// ---------------------------------------------------------------------------
// Constant-return accessors: 0x1fffffff.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00503560 _FUN_00503560 size=6
extern "C" int __cdecl FUN_00503560() { return 0x1fffffff; }

// FUNCTION: SpinTires.exe 0x00503a70 _FUN_00503a70 size=6
extern "C" int __cdecl FUN_00503a70() { return 0x1fffffff; }

// FUNCTION: SpinTires.exe 0x0050c0c0 _FUN_0050c0c0 size=6
extern "C" int __cdecl FUN_0050c0c0() { return 0x1fffffff; }

// FUNCTION: SpinTires.exe 0x0050d130 _FUN_0050d130 size=6
extern "C" int __cdecl FUN_0050d130() { return 0x1fffffff; }

// ---------------------------------------------------------------------------
// Constant-return accessors: 0x2762762.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005072a0 _FUN_005072a0 size=6
extern "C" int __cdecl FUN_005072a0() { return 0x2762762; }

// FUNCTION: SpinTires.exe 0x00508310 _FUN_00508310 size=6
extern "C" int __cdecl FUN_00508310() { return 0x2762762; }

// ---------------------------------------------------------------------------
// Constant-return accessors: 0x15555555.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00507860 _FUN_00507860 size=6
extern "C" int __cdecl FUN_00507860() { return 0x15555555; }

// FUNCTION: SpinTires.exe 0x00508370 _FUN_00508370 size=6
extern "C" int __cdecl FUN_00508370() { return 0x15555555; }

// ---------------------------------------------------------------------------
// Constant-return accessors: 0xccccccc.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00511720 _FUN_00511720 size=6
extern "C" int __cdecl FUN_00511720() { return 0xccccccc; }

// ---------------------------------------------------------------------------
// Zero-return accessors (`xor eax,eax; ret`).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00505590 _FUN_00505590 size=3
extern "C" int __cdecl FUN_00505590() { return 0; }

// FUNCTION: SpinTires.exe 0x00506160 _FUN_00506160 size=3
extern "C" int __cdecl FUN_00506160() { return 0; }

// FUNCTION: SpinTires.exe 0x0050f850 _FUN_0050f850 size=3
extern "C" int __cdecl FUN_0050f850() { return 0; }

// FUNCTION: SpinTires.exe 0x0050f860 _FUN_0050f860 size=3
extern "C" int __cdecl FUN_0050f860() { return 0; }

// FUNCTION: SpinTires.exe 0x005174f0 _FUN_005174f0 size=3
extern "C" int __cdecl FUN_005174f0() { return 0; }

// FUNCTION: SpinTires.exe 0x00517500 _FUN_00517500 size=3
extern "C" int __cdecl FUN_00517500() { return 0; }

// ---------------------------------------------------------------------------
// Two-argument stdcall stubs returning zero (`xor eax,eax; ret 8`).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00509c80 _FUN_00509c80@8 size=5
extern "C" int __stdcall FUN_00509c80(int, int) { return 0; }

// FUNCTION: SpinTires.exe 0x00514e60 _FUN_00514e60@8 size=5
extern "C" int __stdcall FUN_00514e60(int, int) { return 0; }

// ---------------------------------------------------------------------------
// Identity accessors returning `this` (`mov eax,ecx; ret`).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0051e7c0 @FUN_0051e7c0@4 size=3
extern "C" void* __fastcall FUN_0051e7c0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0051e7d0 @FUN_0051e7d0@4 size=3
extern "C" void* __fastcall FUN_0051e7d0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0051e7e0 @FUN_0051e7e0@4 size=3
extern "C" void* __fastcall FUN_0051e7e0(void* self) { return self; }

// ---------------------------------------------------------------------------
// Boolean accessor returning true (`mov al,1; ret`).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0051e790 _FUN_0051e790 size=3
extern "C" bool __cdecl FUN_0051e790() { return true; }

// ---------------------------------------------------------------------------
// Single-float field accessor (`flds (ecx); ret`).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005048d0 @FUN_005048d0@4 size=3
extern "C" float __fastcall FUN_005048d0(const void* self) { return *(const float*)self; }

// ---------------------------------------------------------------------------
// Interior pointer accessors (`lea eax,[ecx+N]; ret`).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005048e0 @FUN_005048e0@4 size=4
extern "C" void* __fastcall FUN_005048e0(void* self) { return (char*)self + 0x10; }

// FUNCTION: SpinTires.exe 0x00504a00 @FUN_00504a00@4 size=4
extern "C" void* __fastcall FUN_00504a00(void* self) { return (char*)self + 0x40; }

// FUNCTION: SpinTires.exe 0x00504a10 @FUN_00504a10@4 size=7
extern "C" void* __fastcall FUN_00504a10(void* self) { return (char*)self + 0x120; }

// ---------------------------------------------------------------------------
// Address getters into the 48-byte global template at 0x00BED100.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005058e0 _FUN_005058e0 size=6
// RELOC: 0x1 DIR32 _g_Tpl48 addend=0x0
extern "C" void* __cdecl FUN_005058e0() { return &g_Tpl48.m_d[0]; }

// FUNCTION: SpinTires.exe 0x005058f0 _FUN_005058f0 size=6
// RELOC: 0x1 DIR32 _g_Tpl48 addend=0x10
extern "C" void* __cdecl FUN_005058f0() { return &g_Tpl48.m_d[4]; }

// FUNCTION: SpinTires.exe 0x00505900 _FUN_00505900 size=6
// RELOC: 0x1 DIR32 _g_Tpl48 addend=0x20
extern "C" void* __cdecl FUN_00505900() { return &g_Tpl48.m_d[8]; }

// FUNCTION: SpinTires.exe 0x00505b90 _FUN_00505b90 size=6
// RELOC: 0x1 DIR32 _g_EI_D00C52EF4
extern "C" void* __cdecl FUN_00505b90() { return &g_EI_D00C52EF4; }

// FUNCTION: SpinTires.exe 0x0050a320 _FUN_0050a320 size=6
// RELOC: 0x1 DIR32 _g_EI_D00C52EF4
extern "C" void* __cdecl FUN_0050a320() { return &g_EI_D00C52EF4; }

// FUNCTION: SpinTires.exe 0x00502530 _FUN_00502530 size=6
// RELOC: 0x1 DIR32 _g_EI_D00C52CFC
extern "C" void* __cdecl FUN_00502530() { return &g_EI_D00C52CFC; }

// FUNCTION: SpinTires.exe 0x00502620 _FUN_00502620 size=6
// RELOC: 0x1 DIR32 _g_EI_D00C52D10
extern "C" void* __cdecl FUN_00502620() { return &g_EI_D00C52D10; }

// ---------------------------------------------------------------------------
// Global loaders at 0x00ccc604.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00505580 _FUN_00505580 size=6
// RELOC: 0x1 DIR32 _g_EI_D00CCC604
extern "C" int __cdecl FUN_00505580() { return g_EI_D00CCC604; }

// FUNCTION: SpinTires.exe 0x00506150 _FUN_00506150 size=6
// RELOC: 0x1 DIR32 _g_EI_D00CCC604
extern "C" int __cdecl FUN_00506150() { return g_EI_D00CCC604; }

// FUNCTION: SpinTires.exe 0x0050a530 _FUN_0050a530 size=6
// RELOC: 0x1 DIR32 _g_EI_D00CCC604
extern "C" int __cdecl FUN_0050a530() { return g_EI_D00CCC604; }

// ---------------------------------------------------------------------------
// Global loaders at 0x00cced9c.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00518140 _FUN_00518140 size=6
// RELOC: 0x1 DIR32 _g_EI_D00CCED9C
extern "C" int __cdecl FUN_00518140() { return g_EI_D00CCED9C; }

// More globals referenced by the accessor families below.
extern "C" int g_EI_D00C52DA4;   // 0x00c52da4
extern "C" int g_EI_D00C52DBC;   // 0x00c52dbc
extern "C" int g_EI_D00C52DCC;   // 0x00c52dcc
extern "C" int g_EI_D00C52F38;   // 0x00c52f38
extern "C" int g_EI_D00C52F48;   // 0x00c52f48
extern "C" int g_EI_D00C530B8;   // 0x00c530b8
extern "C" int g_EI_D00C530D0;   // 0x00c530d0
extern "C" int g_EI_D00C53168;   // 0x00c53168
extern "C" int g_EI_D00C5317C;   // 0x00c5317c
extern "C" int g_EI_D00CCC60C;   // 0x00ccc60c

// ---------------------------------------------------------------------------
// Address getters (`mov eax, imm32; ret`) into .rdata objects.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005053b0 _FUN_005053b0 size=6
// RELOC: 0x1 DIR32 _g_EI_D00C52DA4
extern "C" void* __cdecl FUN_005053b0() { return &g_EI_D00C52DA4; }

// FUNCTION: SpinTires.exe 0x005054e0 _FUN_005054e0 size=6
// RELOC: 0x1 DIR32 _g_EI_D00C52DBC
extern "C" void* __cdecl FUN_005054e0() { return &g_EI_D00C52DBC; }

// FUNCTION: SpinTires.exe 0x005054f0 _FUN_005054f0 size=6
// RELOC: 0x1 DIR32 _g_EI_D00C52DCC
extern "C" void* __cdecl FUN_005054f0() { return &g_EI_D00C52DCC; }

// FUNCTION: SpinTires.exe 0x005060c0 _FUN_005060c0 size=6
// RELOC: 0x1 DIR32 _g_EI_D00C52F38
extern "C" void* __cdecl FUN_005060c0() { return &g_EI_D00C52F38; }

// FUNCTION: SpinTires.exe 0x005060d0 _FUN_005060d0 size=6
// RELOC: 0x1 DIR32 _g_EI_D00C52F48
extern "C" void* __cdecl FUN_005060d0() { return &g_EI_D00C52F48; }

// FUNCTION: SpinTires.exe 0x0050a450 _FUN_0050a450 size=6
// RELOC: 0x1 DIR32 _g_EI_D00C530B8
extern "C" void* __cdecl FUN_0050a450() { return &g_EI_D00C530B8; }

// FUNCTION: SpinTires.exe 0x0050a4a0 _FUN_0050a4a0 size=6
// RELOC: 0x1 DIR32 _g_EI_D00C530D0
extern "C" void* __cdecl FUN_0050a4a0() { return &g_EI_D00C530D0; }

// FUNCTION: SpinTires.exe 0x0050f7d0 _FUN_0050f7d0 size=6
// RELOC: 0x1 DIR32 _g_EI_D00C53168
extern "C" void* __cdecl FUN_0050f7d0() { return &g_EI_D00C53168; }

// FUNCTION: SpinTires.exe 0x0050f7e0 _FUN_0050f7e0 size=6
// RELOC: 0x1 DIR32 _g_EI_D00C5317C
extern "C" void* __cdecl FUN_0050f7e0() { return &g_EI_D00C5317C; }

// FUNCTION: SpinTires.exe 0x005053c0 _FUN_005053c0 size=6
extern "C" int __cdecl FUN_005053c0() { return 1; }

// ---------------------------------------------------------------------------
// Global loader at 0x00ccc60c.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0050a540 _FUN_0050a540 size=6
// RELOC: 0x1 DIR32 _g_EI_D00CCC60C
extern "C" int __cdecl FUN_0050a540() { return g_EI_D00CCC60C; }

// ---------------------------------------------------------------------------
// Tail-jump forwarders (`jmp target`).
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_0050d670(void);
// FUNCTION: SpinTires.exe 0x0050cf30 _FUN_0050cf30 size=5
extern "C" void __cdecl FUN_0050cf30(void) { FUN_0050d670(); }

extern "C" void __cdecl FUN_0050d750(void);
// FUNCTION: SpinTires.exe 0x0050cf70 _FUN_0050cf70 size=5
extern "C" void __cdecl FUN_0050cf70(void) { FUN_0050d750(); }

extern "C" void __cdecl FUN_0051b1f0(void);
// FUNCTION: SpinTires.exe 0x0051adf0 _FUN_0051adf0 size=5
extern "C" void __cdecl FUN_0051adf0(void) { FUN_0051b1f0(); }

extern "C" void __cdecl FUN_0051b3b0(void);
// FUNCTION: SpinTires.exe 0x0051aec0 _FUN_0051aec0 size=5
extern "C" void __cdecl FUN_0051aec0(void) { FUN_0051b3b0(); }

extern "C" void __cdecl FUN_0051b530(void);
// FUNCTION: SpinTires.exe 0x0051afc0 _FUN_0051afc0 size=5
extern "C" void __cdecl FUN_0051afc0(void) { FUN_0051b530(); }

extern "C" void __cdecl FUN_0051b620(void);
// FUNCTION: SpinTires.exe 0x0051b030 _FUN_0051b030 size=5
extern "C" void __cdecl FUN_0051b030(void) { FUN_0051b620(); }


// ---------------------------------------------------------------------------
// Vtable-restore destructors: store the class vtable, then tail-jump to the
// base destructor (modelled as a one-register fastcall, see PROJECT.md 5.8).
// ---------------------------------------------------------------------------
extern "C" int g_EI_Vt5323C;  // 0x00c5323c
extern "C" void __fastcall FUN_00767290(void* self);

struct VtDtor {
    void* m_vt;  // +0x00
    void DtorA();
    void DtorB();
    void DtorC();
    void DtorD();
};
DECOMP_OFFSET_ASSERT(VtDtor, m_vt, 0x00);

// FUNCTION: SpinTires.exe 0x00514e50 ?DtorA@VtDtor@@QAEXXZ size=11
// RELOC: 0x2 DIR32 _g_EI_Vt5323C
void VtDtor::DtorA() { m_vt = &g_EI_Vt5323C; FUN_00767290(this); }

// FUNCTION: SpinTires.exe 0x00514f40 ?DtorB@VtDtor@@QAEXXZ size=11
// RELOC: 0x2 DIR32 _g_EI_Vt5323C
void VtDtor::DtorB() { m_vt = &g_EI_Vt5323C; FUN_00767290(this); }

// FUNCTION: SpinTires.exe 0x00514fe0 ?DtorC@VtDtor@@QAEXXZ size=11
// RELOC: 0x2 DIR32 _g_EI_Vt5323C
void VtDtor::DtorC() { m_vt = &g_EI_Vt5323C; FUN_00767290(this); }

// FUNCTION: SpinTires.exe 0x005150a0 ?DtorD@VtDtor@@QAEXXZ size=11
// RELOC: 0x2 DIR32 _g_EI_Vt5323C
void VtDtor::DtorD() { m_vt = &g_EI_Vt5323C; FUN_00767290(this); }

// ---------------------------------------------------------------------------
// Self-referential global list-head initializers: allocate one 4-byte node
// with FUN_00404710 (fastcall count=1), link it to the global head and return
// the address of the global head. The stdcall stack argument is ignored.
// ---------------------------------------------------------------------------
extern "C" void* __fastcall FUN_00404710(unsigned count);

struct ExeIPoolHead { s32 m_next; };
static __forceinline void ExeISetHead(void* dst, ExeIPoolHead v) { *(ExeIPoolHead*)dst = v; }

#define EXE_I_INIT_HEAD_BODY(G)                   \
    s32* node = (s32*)FUN_00404710(1);            \
    if (node != 0) {                              \
        *node = (s32)&(G);                        \
        *(s32**)&(G) = node;                      \
        return &(G);                              \
    }                                             \
    ExeISetHead(&(G), ExeIPoolHead());            \
    return &(G);

// FUNCTION: SpinTires.exe 0x005015b0 _FUN_005015b0@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_EI_D00CCEB74
// RELOC: 0x15 DIR32 _g_EI_D00CCEB74
// RELOC: 0x1a DIR32 _g_EI_D00CCEB74
// RELOC: 0x24 DIR32 _g_EI_D00CCEB74
// RELOC: 0x29 DIR32 _g_EI_D00CCEB74
extern "C" void* __stdcall FUN_005015b0(unsigned) { EXE_I_INIT_HEAD_BODY(g_EI_D00CCEB74) }

// FUNCTION: SpinTires.exe 0x005016f0 _FUN_005016f0@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_EI_D00CCEB74
// RELOC: 0x15 DIR32 _g_EI_D00CCEB74
// RELOC: 0x1a DIR32 _g_EI_D00CCEB74
// RELOC: 0x24 DIR32 _g_EI_D00CCEB74
// RELOC: 0x29 DIR32 _g_EI_D00CCEB74
extern "C" void* __stdcall FUN_005016f0(unsigned) { EXE_I_INIT_HEAD_BODY(g_EI_D00CCEB74) }

// FUNCTION: SpinTires.exe 0x00506ad0 _FUN_00506ad0@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_EI_D00CCEC78
// RELOC: 0x15 DIR32 _g_EI_D00CCEC78
// RELOC: 0x1a DIR32 _g_EI_D00CCEC78
// RELOC: 0x24 DIR32 _g_EI_D00CCEC78
// RELOC: 0x29 DIR32 _g_EI_D00CCEC78
extern "C" void* __stdcall FUN_00506ad0(unsigned) { EXE_I_INIT_HEAD_BODY(g_EI_D00CCEC78) }

// FUNCTION: SpinTires.exe 0x00506e90 _FUN_00506e90@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_EI_D00CCEC90
// RELOC: 0x15 DIR32 _g_EI_D00CCEC90
// RELOC: 0x1a DIR32 _g_EI_D00CCEC90
// RELOC: 0x24 DIR32 _g_EI_D00CCEC90
// RELOC: 0x29 DIR32 _g_EI_D00CCEC90
extern "C" void* __stdcall FUN_00506e90(unsigned) { EXE_I_INIT_HEAD_BODY(g_EI_D00CCEC90) }

// FUNCTION: SpinTires.exe 0x005075d0 _FUN_005075d0@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_EI_D00CCEC78
// RELOC: 0x15 DIR32 _g_EI_D00CCEC78
// RELOC: 0x1a DIR32 _g_EI_D00CCEC78
// RELOC: 0x24 DIR32 _g_EI_D00CCEC78
// RELOC: 0x29 DIR32 _g_EI_D00CCEC78
extern "C" void* __stdcall FUN_005075d0(unsigned) { EXE_I_INIT_HEAD_BODY(g_EI_D00CCEC78) }

// FUNCTION: SpinTires.exe 0x00507b90 _FUN_00507b90@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_EI_D00CCEC90
// RELOC: 0x15 DIR32 _g_EI_D00CCEC90
// RELOC: 0x1a DIR32 _g_EI_D00CCEC90
// RELOC: 0x24 DIR32 _g_EI_D00CCEC90
// RELOC: 0x29 DIR32 _g_EI_D00CCEC90
extern "C" void* __stdcall FUN_00507b90(unsigned) { EXE_I_INIT_HEAD_BODY(g_EI_D00CCEC90) }

// FUNCTION: SpinTires.exe 0x00518dd0 _FUN_00518dd0@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_EI_D00CCF2B4
// RELOC: 0x15 DIR32 _g_EI_D00CCF2B4
// RELOC: 0x1a DIR32 _g_EI_D00CCF2B4
// RELOC: 0x24 DIR32 _g_EI_D00CCF2B4
// RELOC: 0x29 DIR32 _g_EI_D00CCF2B4
extern "C" void* __stdcall FUN_00518dd0(unsigned) { EXE_I_INIT_HEAD_BODY(g_EI_D00CCF2B4) }

// FUNCTION: SpinTires.exe 0x00518ea0 _FUN_00518ea0@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_EI_D00CCED68
// RELOC: 0x15 DIR32 _g_EI_D00CCED68
// RELOC: 0x1a DIR32 _g_EI_D00CCED68
// RELOC: 0x24 DIR32 _g_EI_D00CCED68
// RELOC: 0x29 DIR32 _g_EI_D00CCED68
extern "C" void* __stdcall FUN_00518ea0(unsigned) { EXE_I_INIT_HEAD_BODY(g_EI_D00CCED68) }

// FUNCTION: SpinTires.exe 0x00519c10 _FUN_00519c10@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_EI_D00CCF2B4
// RELOC: 0x15 DIR32 _g_EI_D00CCF2B4
// RELOC: 0x1a DIR32 _g_EI_D00CCF2B4
// RELOC: 0x24 DIR32 _g_EI_D00CCF2B4
// RELOC: 0x29 DIR32 _g_EI_D00CCF2B4
extern "C" void* __stdcall FUN_00519c10(unsigned) { EXE_I_INIT_HEAD_BODY(g_EI_D00CCF2B4) }

// FUNCTION: SpinTires.exe 0x00519d00 _FUN_00519d00@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_EI_D00CCED68
// RELOC: 0x15 DIR32 _g_EI_D00CCED68
// RELOC: 0x1a DIR32 _g_EI_D00CCED68
// RELOC: 0x24 DIR32 _g_EI_D00CCED68
// RELOC: 0x29 DIR32 _g_EI_D00CCED68
extern "C" void* __stdcall FUN_00519d00(unsigned) { EXE_I_INIT_HEAD_BODY(g_EI_D00CCED68) }

// FUNCTION: SpinTires.exe 0x0051feb0 _FUN_0051feb0@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_EI_D00CCEDDC
// RELOC: 0x15 DIR32 _g_EI_D00CCEDDC
// RELOC: 0x1a DIR32 _g_EI_D00CCEDDC
// RELOC: 0x24 DIR32 _g_EI_D00CCEDDC
// RELOC: 0x29 DIR32 _g_EI_D00CCEDDC
extern "C" void* __stdcall FUN_0051feb0(unsigned) { EXE_I_INIT_HEAD_BODY(g_EI_D00CCEDDC) }

// ---------------------------------------------------------------------------
// Purecall vtable installers: point a global slot at the purecall vtable and
// hand its address to FUN_00a759f0, then run the FUN_0053bd60 initializer.
// ---------------------------------------------------------------------------
extern "C" s32 g_EI_VtC535B0;  // 0x00c535b0
extern "C" s32 g_EI_CB5220;  // 0x00cb5220
extern "C" s32 g_EI_CB5278;  // 0x00cb5278
extern "C" s32 g_EI_CB5334;  // 0x00cb5334
extern "C" s32 g_EI_CB53DC;  // 0x00cb53dc
extern "C" void __cdecl FUN_00a759f0(s32** slot);
extern "C" void __cdecl FUN_0053bd60();

#define EXE_I_PURECALL_BODY(G)                    \
    s32* slot = 0;                                \
    (G) = (s32)&g_EI_VtC535B0;                    \
    slot = (s32*)&(G);                            \
    FUN_00a759f0(&slot);                          \
    FUN_0053bd60();

// FUNCTION: SpinTires.exe 0x005055e0 _FUN_005055e0 size=37
// RELOC: 0x7 DIR32 _g_EI_CB5220
// RELOC: 0xb DIR32 _g_EI_VtC535B0
// RELOC: 0x13 DIR32 _g_EI_CB5220
// RELOC: 0x18 REL32 _FUN_00a759f0
// RELOC: 0x1d REL32 _FUN_0053bd60
extern "C" void __cdecl FUN_005055e0() { EXE_I_PURECALL_BODY(g_EI_CB5220) }

// FUNCTION: SpinTires.exe 0x005061b0 _FUN_005061b0 size=37
// RELOC: 0x7 DIR32 _g_EI_CB5278
// RELOC: 0xb DIR32 _g_EI_VtC535B0
// RELOC: 0x13 DIR32 _g_EI_CB5278
// RELOC: 0x18 REL32 _FUN_00a759f0
// RELOC: 0x1d REL32 _FUN_0053bd60
extern "C" void __cdecl FUN_005061b0() { EXE_I_PURECALL_BODY(g_EI_CB5278) }

// FUNCTION: SpinTires.exe 0x0050a590 _FUN_0050a590 size=37
// RELOC: 0x7 DIR32 _g_EI_CB5334
// RELOC: 0xb DIR32 _g_EI_VtC535B0
// RELOC: 0x13 DIR32 _g_EI_CB5334
// RELOC: 0x18 REL32 _FUN_00a759f0
// RELOC: 0x1d REL32 _FUN_0053bd60
extern "C" void __cdecl FUN_0050a590() { EXE_I_PURECALL_BODY(g_EI_CB5334) }

// FUNCTION: SpinTires.exe 0x0050f8b0 _FUN_0050f8b0 size=37
// RELOC: 0x7 DIR32 _g_EI_CB53DC
// RELOC: 0xb DIR32 _g_EI_VtC535B0
// RELOC: 0x13 DIR32 _g_EI_CB53DC
// RELOC: 0x18 REL32 _FUN_00a759f0
// RELOC: 0x1d REL32 _FUN_0053bd60
extern "C" void __cdecl FUN_0050f8b0() { EXE_I_PURECALL_BODY(g_EI_CB53DC) }

// ---------------------------------------------------------------------------
// Thread-local interface dispatch through TlsGetValue(g_EI_TlsIndex).
// The vtable slots at +0x04 and +0x08 are __thiscall member-function pointers.
// ---------------------------------------------------------------------------
namespace ei_tls {
struct Vtable;
struct Obj {
    Vtable* m_vt;  // +0x00
    void* Set(short arg);
    void Notify(void* p, u16 w);
};
struct Vtable {
    u8 m_pad00[4];
    void* (__thiscall Obj::*m_set)(short);       // +0x04
    void (__thiscall Obj::*m_notify)(void*, u16); // +0x08
};
DECOMP_OFFSET_ASSERT(Vtable, m_set, 0x04);
DECOMP_OFFSET_ASSERT(Vtable, m_notify, 0x08);

struct Context {
    u8 m_pad00[0x2c];
    Obj* m_obj;  // +0x2c
};
DECOMP_OFFSET_ASSERT(Context, m_obj, 0x2c);
}

extern "C" s32 g_EI_TlsIndex;  // 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned index);

// FUNCTION: SpinTires.exe 0x00504960 _FUN_00504960 size=34
// RELOC: 0x1 DIR32 _g_EI_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00504960(short arg) {
    ei_tls::Context* ctx = (ei_tls::Context*)TlsGetValue(g_EI_TlsIndex);
    ei_tls::Obj* obj = ctx->m_obj;
    short* dst = (short*)(obj->*obj->m_vt->m_set)(arg);
    *(short*)((char*)dst + 4) = arg;
}

// FUNCTION: SpinTires.exe 0x00504a20 _FUN_00504a20 size=34
// RELOC: 0x1 DIR32 _g_EI_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00504a20(short arg) {
    ei_tls::Context* ctx = (ei_tls::Context*)TlsGetValue(g_EI_TlsIndex);
    ei_tls::Obj* obj = ctx->m_obj;
    short* dst = (short*)(obj->*obj->m_vt->m_set)(arg);
    *(short*)((char*)dst + 4) = arg;
}

// FUNCTION: SpinTires.exe 0x00504a80 _FUN_00504a80 size=34
// RELOC: 0x1 DIR32 _g_EI_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00504a80() {
    ei_tls::Context* ctx = (ei_tls::Context*)TlsGetValue(g_EI_TlsIndex);
    ei_tls::Obj* obj = ctx->m_obj;
    short* dst = (short*)(obj->*obj->m_vt->m_set)(0x7c);
    *(short*)((char*)dst + 4) = 0x7c;
}

// FUNCTION: SpinTires.exe 0x00504990 _FUN_00504990 size=35
// RELOC: 0x1 DIR32 _g_EI_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00504990(void* p) {
    ei_tls::Context* ctx = (ei_tls::Context*)TlsGetValue(g_EI_TlsIndex);
    ei_tls::Obj* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}

// FUNCTION: SpinTires.exe 0x00504a50 _FUN_00504a50 size=35
// RELOC: 0x1 DIR32 _g_EI_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00504a50(void* p) {
    ei_tls::Context* ctx = (ei_tls::Context*)TlsGetValue(g_EI_TlsIndex);
    ei_tls::Obj* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}

// FUNCTION: SpinTires.exe 0x00504ab0 _FUN_00504ab0 size=35
// RELOC: 0x1 DIR32 _g_EI_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00504ab0(void* p) {
    ei_tls::Context* ctx = (ei_tls::Context*)TlsGetValue(g_EI_TlsIndex);
    ei_tls::Obj* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}

// ---------------------------------------------------------------------------
// Coverage pass notes (unclaimed VAs in 0x00500000..0x0051ffff).
//   * The 11 _FUN_*@4 head initializers above are 100% MATCH (48 B each):
//     the failure tail `xor eax, eax; mov [_g], eax` comes from assigning a
//     zero-initialized 4-byte head struct by value (`ExeISetHead`).
//   * 65 x 7B `push ecx; movb 0x3(%esp),%al; pop ecx; retl` (e.g. 0x00500750):
//     LTCG spills a custom-register DWORD input to read byte 3; single-TU C++
//     emits `mov eax, ecx; shr eax, 24; ret` (LTCG-ABI/schedule wall).
//   * 26 x 20B `test ecx,ecx; ja ...; push 0; call 0x00593fa0; ret; jmp`
//     (e.g. 0x00501740): tail-merges into the shared allocator body at
//     0x00501840 outside the function slice (linker tail-merge wall).
//   * 18 x 76-80B `or eax,-1; xor edx,edx; div ecx; ... _CxxThrowException`
//     (e.g. 0x00500350): keeps the __fastcall count in ECX across calls
//     (`div ecx`, `lea (,%ecx,4)`), which single-TU __fastcall never does
//     (LTCG-ABI callee-saved ECX wall).
//   * 6 x 49-55B TLS release/init methods (e.g. 0x00505080, 0x00514e70):
//     the vtable call keeps the TLS object in ECX and the function pointer in
//     EDX; single-TU C++ colors the word into EDI and the slot into EAX
//     (register/schedule wall).
//   * Wave-28 exact-twin candidates skipped (LTCG-ABI / register-schedule):
//     0x00500010 (7B) `c7 00 00 00 00 00 c3`: EAX `this` store (base: ECX).
//     0x00500710 (31B): EDX input + two stack args, caller-clean `ret`.
//     0x00502680 (15B) `b9 ff ff 00 00; 8b d1; 66 89 08; 66 89 50 02`:
//       EAX-input u16-pair store, `mov [eax],...` vs single-TU `[ecx]`.
//     0x005089f0 (35B) `53 8b 5c 24 08 3b c2; ... f3 a5`: EAX/EDX custom-reg
//       loop with stack arg.
//     0x0050a5c0 (21B) `56 8b f0; e8 (0x0050b2c0); 8b 06; 50; e8`:
//       EAX-input `this`.
//     0x005121c0 (7B) `51 8a 44 24 03 59 c3`: documented high-byte spill wall.
//     0x00513170 (28B) `8b 46 10; 2b 46 0c; ... 3b f8`: ESI/EDI inputs.
//     0x0051ed10 (9B) `56; e8 (0x0051f870); 8b c6`: ESI-input ctor wrapper.
//     0x0051f0f0 (9B) `51; 50; e8 (0x0051ffa0); 59; c3`: EAX-input wrapper.
// ---------------------------------------------------------------------------

// === WAVE 30 BEGIN ===

extern "C" void __cdecl FUN_00597460(void* alloc, void* cont, int size);
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dst, unsigned dstSize, const void* src, unsigned srcSize);
// Wave 30 shared type/referent support (copied from the verified exe_a / exe_b strata).
extern "C" {
extern unsigned long g_TlsIdx_00CBA834;
extern u32 g_exe_00c9d034;
}
namespace w30_support {

struct TlsVtable28;
struct TlsObj28 {
    TlsVtable28* m_vt;
    void* Set(short arg);
    void Notify(void* p, u16 w);
};
struct TlsVtable28 {
    u8 m_pad00[4];
    void* (__thiscall TlsObj28::*m_set)(short);        // +0x04
    void (__thiscall TlsObj28::*m_notify)(void*, u16); // +0x08
};
DECOMP_OFFSET_ASSERT(TlsVtable28, m_set, 0x04);
DECOMP_OFFSET_ASSERT(TlsVtable28, m_notify, 0x08);
struct TlsContext28 {
    u8 m_pad00[0x2c];
    TlsObj28* m_obj; // +0x2c
};
DECOMP_OFFSET_ASSERT(TlsContext28, m_obj, 0x2c);
struct TlsVtbl4 {
    void* m_pad0;
    u8* (__stdcall *slot1)(u32 p);
};
DECOMP_OFFSET_ASSERT(TlsVtbl4, slot1, 4);
struct TlsHolder4 { TlsVtbl4* m_vt; };
struct TlsBlock4 { u8 m_pad00[0x2c]; TlsHolder4* m_holder; };
DECOMP_OFFSET_ASSERT(TlsBlock4, m_holder, 0x2c);

inline void NotifyTls28(void* p) {
    TlsContext28* ctx = (TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
inline void SetTls28(u32 p) {
    TlsBlock4* b = (TlsBlock4*)TlsGetValue(g_TlsIdx_00CBA834);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}
inline void FreeTlsFlag28(void* self) {
    TlsContext28* tb = (TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    TlsObj28* obj = tb->m_obj;
    (obj->*obj->m_vt->m_notify)(self, *(u16*)((char*)self + 4));
}

struct GlobalAlloc28 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p, u32 size);
};
struct GlobVec28 {
    u8* m_first; // +0x00
    int m_count; // +0x04
    u32 m_cap;   // +0x08
};
DECOMP_OFFSET_ASSERT(GlobVec28, m_count, 0x04);
DECOMP_OFFSET_ASSERT(GlobVec28, m_cap, 0x08);

template <u32 Scale>
inline void ReleaseGlob(GlobVec28* v) {
    v->m_count = 0;
    u32 cap = v->m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((GlobalAlloc28*)&g_exe_00c9d034)->Free(v->m_first, (cap & 0x3fffffffu) * Scale);
    }
    v->m_first = 0;
    v->m_cap = 0x80000000u;
}

} // namespace w30_support
using namespace w30_support;


// Wave 30 second-stratum allocator / table types.
extern "C" char g_w30_alloc_c9d034[];
extern "C" unsigned long g_w30_tls_cba834[];

struct W30_WAlloc2 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4(void* p, int bytes);
};
struct W30_WCont {
    void* m_data;    // +0x00
    int m_count;     // +0x04
    int m_flags;     // +0x08
};
DECOMP_OFFSET_ASSERT(W30_WCont, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_WCont, m_flags, 0x08);
inline void W30_ReleaseWCont(W30_WCont* self, u32 scale) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((W30_WAlloc2*)g_w30_alloc_c9d034)->m4(self->m_data, (self->m_flags & 0x3fffffff) * (int)scale);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}

struct W30_SBufAlloc {
    virtual void Pad0(); virtual void Pad1(); virtual void Pad2();
    virtual void* Alloc(int* bytes);         // +0x0c
    virtual void Free(void* ptr, u32 bytes); // +0x10
};
inline void W30_ReleaseSBuf(void* ptr, int unused, u32* size, u32 scale) {
    unused = 0;
    if ((*size & 0x80000000u) == 0) {
        ((W30_SBufAlloc*)g_w30_alloc_c9d034)->Free(ptr, (*size & 0x3fffffffu) * scale);
    }
    ptr = 0;
    *size = 0x80000000u;
}

struct W30_Alloc2 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* p, u32 size);
    virtual void Slot3();
    virtual void Deallocate(void* p, u32 size);
};
inline void W30_ReleaseRelVec(u32*& first, u32& count, u32& cap, u32 elem) {
    count = 0;
    u32 c = cap;
    if ((c & 0x80000000u) == 0) {
        ((W30_Alloc2*)g_w30_alloc_c9d034)->Deallocate(first, (c & 0x3fffffffu) * elem);
    }
    first = 0;
    cap = 0x80000000u;
}

struct W30_DeallocVtblThis {
    void* m_slot0; void* m_slot1; void* m_slot2; void* m_slot3;
    void (__thiscall* m_dealloc)(void* self, void* p, u32 bytes); // +0x10
};
inline void W30_ReleaseTaggedBuf(void*& data, int& size, u32& cap, void* alloc, u32 scale) {
    u32 c = cap;
    size = 0;
    if ((c & 0x80000000u) == 0) {
        W30_DeallocVtblThis* vt = *(W30_DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, data, (c & 0x3fffffffu) * scale);
    }
    data = 0;
    cap = 0x80000000u;
}

struct W30_ZeroArg { u32 x; };
struct W30_ReleaseTail { void Method(); };
namespace exe_q { struct TlsAllocHelper { void Alloc(void* p, u32 n); }; }
struct W30_ResAlloc {
    virtual void P0() {} virtual void P1() {} virtual void P2() {}
    virtual u32 Reserve(int* bytes) = 0; // +0x0c
};
struct W30_SResReq { u32 m_count; };
template<int Tag> struct W30_SReserve : W30_ResAlloc {
    u32 F(W30_SResReq* req) {
        int bytes = req->m_count * 4;
        u32 ret = Reserve(&bytes);
        req->m_count = bytes / 4;
        return ret;
    }
};

struct W30_VtFwd {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void slot(s32 a, s32 b);
};
template<int Scale>
struct W30_ScaleFwd {
    void Forward(s32 a, s32 b) { ((W30_VtFwd*)this)->slot(a, b * Scale); }
};

struct W30_DispInner;
struct W30_Dispatch28 {
    W30_DispInner* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
};
struct W30_DispInner {
    void* m_pad[4];
    void (__thiscall* m_fn)(void*, int, int);
};
DECOMP_OFFSET_ASSERT(W30_DispInner, m_fn, 0x10);

struct W30_Disp4506a0 {
    u8 m_pad00[0x0C];
    void* m_obj; // +0x0C
    void* m_fn;  // +0x10
    void invoke(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(W30_Disp4506a0, m_obj, 0x0C);
DECOMP_OFFSET_ASSERT(W30_Disp4506a0, m_fn, 0x10);

struct W30_AoSwap3 {
    s32 m_0, m_4, m_8;
    void Swap(W30_AoSwap3* other);
};
struct W30_Rec8 { int m_key; int m_value; };
struct W30_KeyList {
    W30_Rec8* m_data; // +0x00
    int m_pad04;
    int m_limit;      // +0x08
    int Next(int index) const;
};
DECOMP_OFFSET_ASSERT(W30_KeyList, m_limit, 0x08);

struct W30_TlsAlloc2 {
    u8 m_pad[8];
    u32 m_limit;  // +0x08
    u32 m_cur;    // +0x0C
    u8 m_pad2[4];
    u32 m_14;     // +0x14
};
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_cur, 0x0C);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_14, 0x14);


extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
template <u32 Unit>
inline int EnsureImpl(u32* cap, void* self, void* alloc, int n) {
    int c = (int)(*cap & 0x3fffffffu);
    if (c < n) {
        return FUN_005973d0(alloc, self, n, Unit);
    }
    return 0;
}
template <u32 Unit>
inline int EnsureDoubledImpl(u32* cap, void* self, void* alloc, int n) {
    int c = (int)(*cap & 0x3fffffffu);
    if (c < n) {
        int next = c * 2;
        if (n >= next) next = n;
        return FUN_005973d0(alloc, self, next, Unit);
    }
    return 0;
}


struct W30_AfAllocObj;
struct W30_AfAllocVtbl {
    u8 m_pad[0x10];
    void (W30_AfAllocObj::*m_dealloc)(void*, u32); // +0x10
};
DECOMP_OFFSET_ASSERT(W30_AfAllocVtbl, m_dealloc, 0x10);
struct W30_AfAllocObj {
    W30_AfAllocVtbl* m_vt;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Dealloc(void*, u32);
};
inline void W30_AfDealloc(void* p, u32 sz) {
    void (W30_AfAllocObj::*fn)(void*, u32) = ((W30_AfAllocVtbl*)*(void**)&g_exe_00c9d034)->m_dealloc;
    (((W30_AfAllocObj*)&g_exe_00c9d034)->*fn)(p, sz);
}
struct W30_AfTlsArena {
    u8 m_pad00[8];
    u32 m_limit; // +0x08
    u32 m_cur;   // +0x0c
    u32 m_end;   // +0x10
    u32 m_guard; // +0x14
};
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_limit, 8);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_guard, 0x14);

extern "C" char g_w30_alloc_c9d02c[];

// ---------------------------------------------------------------------------
// Wave 30 systematic twin harvest (verified 100% MATCH shape templates).
// ---------------------------------------------------------------------------
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00402e90(void) { return 0x00ccefb4u; }
extern "C" __declspec(noinline) unsigned int __cdecl FUN_004068e0(void) { return 0x00ccefc0u; }

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00501840(u32);
// FUNCTION: SpinTires.exe 0x00501740 @FUN_00501740@4 size=20
// RELOC: 0x10 REL32 @FUN_00501840@4
extern "C" void __fastcall FUN_00501740(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00501840(n);
}

extern "C" void __cdecl FUN_00501900(void*);
// FUNCTION: SpinTires.exe 0x00501780 @FUN_00501780@4 size=8
extern "C" void __fastcall FUN_00501780(void* self) {
    FUN_00501900(self);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00503dc0(u32);
// FUNCTION: SpinTires.exe 0x00503510 @FUN_00503510@4 size=20
// RELOC: 0x10 REL32 @FUN_00503dc0@4
extern "C" void __fastcall FUN_00503510(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00503dc0(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00503ed0(u32);
// FUNCTION: SpinTires.exe 0x00503830 @FUN_00503830@4 size=20
// RELOC: 0x10 REL32 @FUN_00503ed0@4
extern "C" void __fastcall FUN_00503830(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00503ed0(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00508a60(u32);
// FUNCTION: SpinTires.exe 0x00507620 @FUN_00507620@4 size=20
// RELOC: 0x10 REL32 @FUN_00508a60@4
extern "C" void __fastcall FUN_00507620(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00508a60(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00508be0(u32);
// FUNCTION: SpinTires.exe 0x00507be0 @FUN_00507be0@4 size=20
// RELOC: 0x10 REL32 @FUN_00508be0@4
extern "C" void __fastcall FUN_00507be0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00508be0(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00508d40(u32);
// FUNCTION: SpinTires.exe 0x005083f0 @FUN_005083f0@4 size=20
// RELOC: 0x10 REL32 @FUN_00508d40@4
extern "C" void __fastcall FUN_005083f0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00508d40(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00508dc0(u32);
// FUNCTION: SpinTires.exe 0x005084d0 @FUN_005084d0@4 size=20
// RELOC: 0x10 REL32 @FUN_00508dc0@4
extern "C" void __fastcall FUN_005084d0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00508dc0(n);
}

extern "C" void* __fastcall FUN_005087b0(void*);
// FUNCTION: SpinTires.exe 0x00508590 @FUN_00508590@4 size=12
// RELOC: 0x4 REL32 @FUN_005087b0@4
extern "C" void* __fastcall FUN_00508590(void* self) {
    FUN_005087b0(self);
    return self;
}

struct FlagCtor_00509c90 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
extern "C" void __fastcall W30Fast_00509cd0(void*);
// FUNCTION: SpinTires.exe 0x00509c90 ?Construct@FlagCtor_00509c90@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_00509cd0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* FlagCtor_00509c90::Construct(bool freeBlock) {
    W30Fast_00509cd0(this);
    if (freeBlock & 1) {
        FreeTlsFlag28(this);
    }
    return this;
}

extern "C" void __cdecl FUN_0050b1e0(void*);
// FUNCTION: SpinTires.exe 0x0050a7a0 @FUN_0050a7a0@4 size=8
extern "C" void __fastcall FUN_0050a7a0(void* self) {
    FUN_0050b1e0(self);
}

extern "C" void __cdecl FUN_0050b510(void*);
// FUNCTION: SpinTires.exe 0x0050a990 @FUN_0050a990@4 size=8
extern "C" void __fastcall FUN_0050a990(void* self) {
    FUN_0050b510(self);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0050dec0(u32);
// FUNCTION: SpinTires.exe 0x0050c450 @FUN_0050c450@4 size=20
// RELOC: 0x10 REL32 @FUN_0050dec0@4
extern "C" void __fastcall FUN_0050c450(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0050dec0(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0050e160(u32);
// FUNCTION: SpinTires.exe 0x0050d0a0 @FUN_0050d0a0@4 size=20
// RELOC: 0x10 REL32 @FUN_0050e160@4
extern "C" void __fastcall FUN_0050d0a0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0050e160(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0050e270(u32);
// FUNCTION: SpinTires.exe 0x0050d320 @FUN_0050d320@4 size=20
// RELOC: 0x10 REL32 @FUN_0050e270@4
extern "C" void __fastcall FUN_0050d320(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0050e270(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0050e2c0(u32);
// FUNCTION: SpinTires.exe 0x0050d3b0 @FUN_0050d3b0@4 size=20
// RELOC: 0x10 REL32 @FUN_0050e2c0@4
extern "C" void __fastcall FUN_0050d3b0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0050e2c0(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0050e310(u32);
// FUNCTION: SpinTires.exe 0x0050d440 @FUN_0050d440@4 size=20
// RELOC: 0x10 REL32 @FUN_0050e310@4
extern "C" void __fastcall FUN_0050d440(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0050e310(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0050e360(u32);
// FUNCTION: SpinTires.exe 0x0050d4d0 @FUN_0050d4d0@4 size=20
// RELOC: 0x10 REL32 @FUN_0050e360@4
extern "C" void __fastcall FUN_0050d4d0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0050e360(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0050e3b0(u32);
// FUNCTION: SpinTires.exe 0x0050d560 @FUN_0050d560@4 size=20
// RELOC: 0x10 REL32 @FUN_0050e3b0@4
extern "C" void __fastcall FUN_0050d560(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0050e3b0(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00511ed0(u32);
// FUNCTION: SpinTires.exe 0x00510e90 @FUN_00510e90@4 size=20
// RELOC: 0x10 REL32 @FUN_00511ed0@4
extern "C" void __fastcall FUN_00510e90(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00511ed0(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00511fd0(u32);
// FUNCTION: SpinTires.exe 0x005111b0 @FUN_005111b0@4 size=20
// RELOC: 0x10 REL32 @FUN_00511fd0@4
extern "C" void __fastcall FUN_005111b0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00511fd0(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00512110(u32);
// FUNCTION: SpinTires.exe 0x00511800 @FUN_00511800@4 size=20
// RELOC: 0x10 REL32 @FUN_00512110@4
extern "C" void __fastcall FUN_00511800(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00512110(n);
}

extern "C" void* __fastcall FUN_00511ac0(void*);
// FUNCTION: SpinTires.exe 0x005118b0 @FUN_005118b0@4 size=12
// RELOC: 0x4 REL32 @FUN_00511ac0@4
extern "C" void* __fastcall FUN_005118b0(void* self) {
    FUN_00511ac0(self);
    return self;
}

extern "C" void* __fastcall FUN_00511c00(void*);
// FUNCTION: SpinTires.exe 0x005119e0 @FUN_005119e0@4 size=12
// RELOC: 0x4 REL32 @FUN_00511c00@4
extern "C" void* __fastcall FUN_005119e0(void* self) {
    FUN_00511c00(self);
    return self;
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00514980(u32);
// FUNCTION: SpinTires.exe 0x00513de0 @FUN_00513de0@4 size=20
// RELOC: 0x10 REL32 @FUN_00514980@4
extern "C" void __fastcall FUN_00513de0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00514980(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00516970(u32);
// FUNCTION: SpinTires.exe 0x00516030 @FUN_00516030@4 size=20
// RELOC: 0x10 REL32 @FUN_00516970@4
extern "C" void __fastcall FUN_00516030(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00516970(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00516a60(u32);
// FUNCTION: SpinTires.exe 0x00516300 @FUN_00516300@4 size=20
// RELOC: 0x10 REL32 @FUN_00516a60@4
extern "C" void __fastcall FUN_00516300(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00516a60(n);
}

extern "C" void* __fastcall FUN_00516600(void*);
// FUNCTION: SpinTires.exe 0x005164d0 @FUN_005164d0@4 size=12
// RELOC: 0x4 REL32 @FUN_00516600@4
extern "C" void* __fastcall FUN_005164d0(void* self) {
    FUN_00516600(self);
    return self;
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00517bc0(u32);
// FUNCTION: SpinTires.exe 0x00517b70 @FUN_00517b70@4 size=20
// RELOC: 0x10 REL32 @FUN_00517bc0@4
extern "C" void __fastcall FUN_00517b70(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00517bc0(n);
}

// FUNCTION: SpinTires.exe 0x00518070 _FUN_00518070 size=15
extern "C" bool __cdecl FUN_00518070(void) {
    return *(void**)FUN_0042f840() != 0;
}

extern "C" unsigned int __cdecl FUN_00402e90();
// FUNCTION: SpinTires.exe 0x00518100 _FUN_00518100 size=22
extern "C" void __cdecl FUN_00518100(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_00402e90();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" unsigned int __cdecl FUN_004068e0();
// FUNCTION: SpinTires.exe 0x00518120 _FUN_00518120 size=22
extern "C" void __cdecl FUN_00518120(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_004068e0();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0051aa00(u32);
// FUNCTION: SpinTires.exe 0x00518f40 @FUN_00518f40@4 size=20
// RELOC: 0x10 REL32 @FUN_0051aa00@4
extern "C" void __fastcall FUN_00518f40(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0051aa00(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0051abe0(u32);
// FUNCTION: SpinTires.exe 0x005197e0 @FUN_005197e0@4 size=20
// RELOC: 0x10 REL32 @FUN_0051abe0@4
extern "C" void __fastcall FUN_005197e0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0051abe0(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0051acc0(u32);
// FUNCTION: SpinTires.exe 0x00519c60 @FUN_00519c60@4 size=20
// RELOC: 0x10 REL32 @FUN_0051acc0@4
extern "C" void __fastcall FUN_00519c60(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0051acc0(n);
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0051ad30(u32);
// FUNCTION: SpinTires.exe 0x00519d50 @FUN_00519d50@4 size=20
// RELOC: 0x10 REL32 @FUN_0051ad30@4
extern "C" void __fastcall FUN_00519d50(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0051ad30(n);
}

extern "C" void* __fastcall FUN_0051a400(void*);
// FUNCTION: SpinTires.exe 0x0051a250 @FUN_0051a250@4 size=12
// RELOC: 0x4 REL32 @FUN_0051a400@4
extern "C" void* __fastcall FUN_0051a250(void* self) {
    FUN_0051a400(self);
    return self;
}

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_0051d730(u32);
// FUNCTION: SpinTires.exe 0x0051c9f0 @FUN_0051c9f0@4 size=20
// RELOC: 0x10 REL32 @FUN_0051d730@4
extern "C" void __fastcall FUN_0051c9f0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_0051d730(n);
}

extern "C" void __cdecl FUN_0051ff50(void*);
// FUNCTION: SpinTires.exe 0x0051f0e0 @FUN_0051f0e0@4 size=8
extern "C" void __fastcall FUN_0051f0e0(void* self) {
    FUN_0051ff50(self);
}

extern "C" void __cdecl FUN_00520630(void*);
// FUNCTION: SpinTires.exe 0x0051f4f0 @FUN_0051f4f0@4 size=8
extern "C" void __fastcall FUN_0051f4f0(void* self) {
    FUN_00520630(self);
}

// === WAVE 30 END ===

// === WAVE 38 ===
// Blocked (Class-5 LTCG-ABI wall): 0x0050be90, 0x0050c4a0 (2x 372B, exact twins of 0x004557f0 in exe_c).
#include "exe/exe_w38_misc.h"

// FUNCTION: SpinTires.exe 0x00500350 ?Alloc@?$AllocChecked@$03$0A@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 0>;
// FUNCTION: SpinTires.exe 0x00500480 ?Alloc@?$AllocChecked@$0BA@$00@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 1>;
// FUNCTION: SpinTires.exe 0x005005a0 ?Alloc@?$AllocChecked@$0BE@$01@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<20, 2>;
// FUNCTION: SpinTires.exe 0x005006c0 ?Alloc@?$AllocChecked@$0DA@$02@exe_w38@@SIPAXI@Z size=79
template struct exe_w38::AllocChecked<48, 3>;
// FUNCTION: SpinTires.exe 0x00501840 ?Alloc@?$AllocChecked@$03$03@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 4>;
// FUNCTION: SpinTires.exe 0x00503dc0 ?Alloc@?$AllocChecked@$0BA@$04@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 5>;
// FUNCTION: SpinTires.exe 0x00503ed0 ?Alloc@?$AllocChecked@$07$05@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 6>;
// FUNCTION: SpinTires.exe 0x00508a60 ?Alloc@?$AllocChecked@$0GI@$06@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<104, 7>;
// FUNCTION: SpinTires.exe 0x00508be0 ?Alloc@?$AllocChecked@$0M@$07@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<12, 8>;
// FUNCTION: SpinTires.exe 0x00508d40 ?Alloc@?$AllocChecked@$0BI@$08@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 9>;
// FUNCTION: SpinTires.exe 0x00508dc0 ?Alloc@?$AllocChecked@$0BA@$09@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 10>;
// FUNCTION: SpinTires.exe 0x0050dd50 ?Alloc@?$AllocChecked@$03$0L@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 11>;
// FUNCTION: SpinTires.exe 0x0050dec0 ?Alloc@?$AllocChecked@$07$0M@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 12>;
// FUNCTION: SpinTires.exe 0x0050e160 ?Alloc@?$AllocChecked@$03$0N@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 13>;
// FUNCTION: SpinTires.exe 0x0050e1e0 ?Alloc@?$AllocChecked@$03$0O@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 14>;
// FUNCTION: SpinTires.exe 0x0050e270 ?Alloc@?$AllocChecked@$0BA@$0P@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 15>;
// FUNCTION: SpinTires.exe 0x0050e2c0 ?Alloc@?$AllocChecked@$03$0BA@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 16>;
// FUNCTION: SpinTires.exe 0x0050e310 ?Alloc@?$AllocChecked@$03$0BB@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 17>;
// FUNCTION: SpinTires.exe 0x0050e360 ?Alloc@?$AllocChecked@$03$0BC@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 18>;
// FUNCTION: SpinTires.exe 0x0050e3b0 ?Alloc@?$AllocChecked@$0BI@$0BD@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 19>;
// FUNCTION: SpinTires.exe 0x00511ed0 ?Alloc@?$AllocChecked@$0BI@$0BE@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 20>;
// FUNCTION: SpinTires.exe 0x00511fd0 ?Alloc@?$AllocChecked@$03$0BF@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 21>;
// FUNCTION: SpinTires.exe 0x00512110 ?Alloc@?$AllocChecked@$0BE@$0BG@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<20, 22>;
// FUNCTION: SpinTires.exe 0x00514980 ?Alloc@?$AllocChecked@$0BA@$0BH@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 23>;
// FUNCTION: SpinTires.exe 0x005149f0 ?Alloc@?$AllocChecked@$0BE@$0BI@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<20, 24>;
// FUNCTION: SpinTires.exe 0x00516970 ?Alloc@?$AllocChecked@$03$0BJ@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 25>;
// FUNCTION: SpinTires.exe 0x00516a60 ?Alloc@?$AllocChecked@$03$0BK@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 26>;
// FUNCTION: SpinTires.exe 0x00517bc0 ?Alloc@?$AllocChecked@$0BI@$0BL@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 27>;
// FUNCTION: SpinTires.exe 0x0051aa00 ?Alloc@?$AllocChecked@$03$0BM@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 28>;
// FUNCTION: SpinTires.exe 0x0051abe0 ?Alloc@?$AllocChecked@$03$0BN@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 29>;
// FUNCTION: SpinTires.exe 0x0051acc0 ?Alloc@?$AllocChecked@$03$0BO@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 30>;
// FUNCTION: SpinTires.exe 0x0051ad30 ?Alloc@?$AllocChecked@$03$0BP@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 31>;
// FUNCTION: SpinTires.exe 0x0051d730 ?Alloc@?$AllocChecked@$03$0CA@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 32>;

// FUNCTION: SpinTires.exe 0x00514770 ?Erase@?$TreeErase@$0BA@$0A@@exe_w38@@QAEXPAU?$RbNode@$0BA@@2@@Z size=53
template struct exe_w38::TreeErase<0x10, 0>;

// FUNCTION: SpinTires.exe 0x00514560 ?Buynode@?$TreeBuynode@$0BA@$1?Alloc@?$AllocChecked@$0BE@$0BI@@exe_w38@@SIPAXI@Z$0A@@exe_w38@@SAPAU?$RbNode@$0BA@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x10, &exe_w38::AllocChecked<20, 24>::Alloc, 0>;
