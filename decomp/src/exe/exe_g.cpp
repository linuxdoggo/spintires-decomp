// ---------------------------------------------------------------------------
// SpinTires.exe 0x004c0000..0x004dffff leaf helpers (unit exe/exe_g).
//
// Blocked (documented LTCG custom-reg evidence, per PROJECT.md §5.8/§7.2 —
// these read input registers before writing them, which single-TU cl.exe
// never emits for standard C++ ABIs):
//   0x004c29a0 (29B) fill4: ecx=end, edx=value, dst=[esp+4]. The body is
//       byte-identical to a __fastcall fill(src,end,dst) compile except the
//       epilogue: target `ret`, cl.exe `ret 4` (caller-clean LTCG convention).
//   0x004c2aa0 (32B) copy4: eax=dst, ecx=src, edx=end, caller-clean `ret`.
//   0x004c2d70 (33B) copy_backward4: eax=dstEnd, ecx=srcEnd, edx=begin, `ret`.
//   0x004c2da0 (36B) copy4 null-dst skip: eax=dst, ecx=src, edx=end, `ret`.
//   0x004cd8f0/0x004ce540 (35B), 0x004ce710 (47B), 0x004ce8e0 (59B),
//   0x004cf380 (50B), 0x004cf3d0 (62B), 0x004d6370 (50B), 0x004dfae0 (41B):
//       fill (src fixed in ecx, end in edx, dst in eax, 8/16/24/12B elements).
//   0x004cf340 (38B), 0x004cf9c0 (54B), 0x004d00c0 (42B), 0x004d0190 (54B),
//   0x004d0260 (66B): copy8/16/24 (ecx=src advances, edx=end, eax=dst).
//   0x004cfd60 (39B), 0x004cfe20 (51B), 0x004cff00 (64B): copy_backward
//       (ecx=srcEnd, edx=begin, eax=dstEnd).
//   0x004ce1c0 (40B), 0x004ce250 (52B), 0x004ce300 (64B), 0x004cea10 (58B):
//       count fill: ecx=count, edx=src, eax=dst; `while (n--)` shape, the only
//       diff to a __fastcall compile is the caller-clean `ret`.
//   0x004d0440 (37B): x87 lerp over (this->cl & 0xff): %eax is a second input
//       pointer (reads [eax]/[eax+4]) besides this in %ecx.
//   0x004d6ca0 (135B), 0x004d6db0 (147B), 0x004d6e50 (142B): x87 vector ops
//       with %eax as an input/output pointer argument; 0x004d6d30 (114B)
//       stores 16 stack floats through %eax (ret 0x40).
//   0x004c53b0 (71B): x87 mix reading %eax and %ecx inputs plus stack floats.
//
// 0x004c31e0 (20B) below is annotated but not MATCH (90%): ecx/edx are inputs
// and the third arg is on the stack, yet the target's epilogue is a
// caller-clean `ret` and it evaluates (%edx) before (%ecx); cl.exe's
// __fastcall emits `flds (%ecx)` and `ret 4`.
// ---------------------------------------------------------------------------

#include "exe/exe_g.h"

namespace exe_g {

// ===== begin/end spans =====================================================

// FUNCTION: SpinTires.exe 0x004c3200 ?Size2@Span@exe_g@@QBEHXZ size=10
int Span::Size2() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x004d20c0 ?Size2b@Span@exe_g@@QBEHXZ size=10
int Span::Size2b() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x004d8190 ?Size2c@Span@exe_g@@QBEHXZ size=10
int Span::Size2c() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x004d8430 ?Size2d@Span@exe_g@@QBEHXZ size=10
int Span::Size2d() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x004c7330 ?Size3@Span@exe_g@@QBEHXZ size=10
int Span::Size3() const {
    return (m_last - m_first) >> 3;
}

// FUNCTION: SpinTires.exe 0x004c74d0 ?Size4@Span@exe_g@@QBEHXZ size=10
int Span::Size4() const {
    return (m_last - m_first) >> 4;
}

// FUNCTION: SpinTires.exe 0x004d2580 ?Size4b@Span@exe_g@@QBEHXZ size=10
int Span::Size4b() const {
    return (m_last - m_first) >> 4;
}

// FUNCTION: SpinTires.exe 0x004c74e0 ?Empty16@Span@exe_g@@QBEHXZ size=15
int Span::Empty16() const {
    return ((m_last - m_first) & 0xFFFFFFF0) == 0;
}

// FUNCTION: SpinTires.exe 0x004d1160 ?Empty16b@Span@exe_g@@QBEHXZ size=15
int Span::Empty16b() const {
    return ((m_last - m_first) & 0xFFFFFFF0) == 0;
}

// FUNCTION: SpinTires.exe 0x004d0c60 ?Empty4@Span@exe_g@@QBEHXZ size=15
int Span::Empty4() const {
    return ((m_last - m_first) & 0xFFFFFFFC) == 0;
}

// ===== N-byte element counts ==============================================

// FUNCTION: SpinTires.exe 0x004d93b0 ?Count12@CountArr@exe_g@@QBEHXZ size=30
int CountArr::Count12() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 12;
}

// FUNCTION: SpinTires.exe 0x004c8770 ?Count24a@CountArr@exe_g@@QBEHXZ size=31
int CountArr::Count24a() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 24;
}

// FUNCTION: SpinTires.exe 0x004d4570 ?Count24b@CountArr@exe_g@@QBEHXZ size=31
int CountArr::Count24b() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 24;
}

// FUNCTION: SpinTires.exe 0x004c7f20 ?Count48@CountArr@exe_g@@QBEHXZ size=31
int CountArr::Count48() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 48;
}

// FUNCTION: SpinTires.exe 0x004cc000 ?Count56a@CountArr@exe_g@@QBEHXZ size=33
int CountArr::Count56a() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 56;
}

// FUNCTION: SpinTires.exe 0x004d2590 ?Count56b@CountArr@exe_g@@QBEHXZ size=33
int CountArr::Count56b() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 56;
}

// FUNCTION: SpinTires.exe 0x004cc220 ?Count60a@CountArr@exe_g@@QBEHXZ size=33
int CountArr::Count60a() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 60;
}

// FUNCTION: SpinTires.exe 0x004de2f0 ?Count60b@CountArr@exe_g@@QBEHXZ size=33
int CountArr::Count60b() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 60;
}

// FUNCTION: SpinTires.exe 0x004de390 ?Count60c@CountArr@exe_g@@QBEHXZ size=33
int CountArr::Count60c() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 60;
}

// FUNCTION: SpinTires.exe 0x004de430 ?Count76a@CountArr@exe_g@@QBEHXZ size=31
int CountArr::Count76a() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 76;
}

// FUNCTION: SpinTires.exe 0x004de560 ?Count76b@CountArr@exe_g@@QBEHXZ size=31
int CountArr::Count76b() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 76;
}

// FUNCTION: SpinTires.exe 0x004de5f0 ?Count76c@CountArr@exe_g@@QBEHXZ size=31
int CountArr::Count76c() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 76;
}

// FUNCTION: SpinTires.exe 0x004de4c0 ?Count84@CountArr@exe_g@@QBEHXZ size=31
int CountArr::Count84() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 84;
}

// FUNCTION: SpinTires.exe 0x004d9d70 ?Count88a@CountArr@exe_g@@QBEHXZ size=31
int CountArr::Count88a() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 88;
}

// FUNCTION: SpinTires.exe 0x004d2210 ?Count88b@CountArr@exe_g@@QBEHXZ size=31
int CountArr::Count88b() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 88;
}

// FUNCTION: SpinTires.exe 0x004cbea0 ?Count104@CountArr@exe_g@@QBEHXZ size=31
int CountArr::Count104() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 104;
}

// ===== inclusive ranges ===================================================

// FUNCTION: SpinTires.exe 0x004c3230 ?CountIncl@Range04@exe_g@@QBEHXZ size=16
int Range04::CountIncl() const {
    if (m_hi >= m_lo) {
        return m_hi - m_lo + 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x004c3210 ?CountIncl@Range8C@exe_g@@QBEHXZ size=17
int Range8C::CountIncl() const {
    if (m_hi >= m_lo) {
        return m_hi - m_lo + 1;
    }
    return 0;
}

// ===== 2D grid accessors ===================================================

// FUNCTION: SpinTires.exe 0x004c3d90 ?GetAt@Grid3@exe_g@@QAEHHH@Z size=20
int Grid3::GetAt(int row, int col) {
    return (m_stride * col + row) * 3 + m_base;
}

// FUNCTION: SpinTires.exe 0x004c3db0 ?GetAtB@Grid3@exe_g@@QAEHHH@Z size=20
int Grid3::GetAtB(int row, int col) {
    return (m_stride * col + row) * 3 + m_base;
}

// FUNCTION: SpinTires.exe 0x004c3ea0 ?GetAt@Grid1@exe_g@@QAEHHH@Z size=17
int Grid1::GetAt(int row, int col) {
    return m_stride * col + m_base + row;
}

// FUNCTION: SpinTires.exe 0x004c3ec0 ?GetAtB@Grid1@exe_g@@QAEHHH@Z size=17
int Grid1::GetAtB(int row, int col) {
    return m_stride * col + m_base + row;
}

// ===== 4-float vector math ================================================

// FUNCTION: SpinTires.exe 0x004c5fc0 ?Sub@Vec4@exe_g@@QAEXABU12@0@Z size=44
void Vec4::Sub(const Vec4& a, const Vec4& b) {
    m_x = a.m_x - b.m_x;
    m_y = a.m_y - b.m_y;
    m_z = a.m_z - b.m_z;
    m_w = a.m_w - b.m_w;
}

// FUNCTION: SpinTires.exe 0x004c6180 ?MulEqA@Vec4@exe_g@@QAEXABU12@@Z size=40
void Vec4::MulEqA(const Vec4& a) {
    m_x *= a.m_x;
    m_y *= a.m_y;
    m_z *= a.m_z;
    m_w *= a.m_w;
}

// FUNCTION: SpinTires.exe 0x004c6650 ?MulEqB@Vec4@exe_g@@QAEXABU12@@Z size=40
void Vec4::MulEqB(const Vec4& a) {
    m_x = a.m_x * m_x;
    m_y = a.m_y * m_y;
    m_z = a.m_z * m_z;
    m_w = a.m_w * m_w;
}

// FUNCTION: SpinTires.exe 0x004c65f0 ?MulAB@Vec4@exe_g@@QAEXABU12@0@Z size=44
void Vec4::MulAB(const Vec4& a, const Vec4& b) {
    m_x = a.m_x * b.m_x;
    m_y = a.m_y * b.m_y;
    m_z = a.m_z * b.m_z;
    m_w = a.m_w * b.m_w;
}

// FUNCTION: SpinTires.exe 0x004c6620 ?MulBA@Vec4@exe_g@@QAEXABU12@0@Z size=44
void Vec4::MulBA(const Vec4& a, const Vec4& b) {
    m_x = b.m_x * a.m_x;
    m_y = b.m_y * a.m_y;
    m_z = b.m_z * a.m_z;
    m_w = b.m_w * a.m_w;
}

// ===== intrusive tree splices ============================================

// FUNCTION: SpinTires.exe 0x004cc5e0 ?SpliceAlt@Node15@exe_g@@QAEXPAUOwner15@2@@Z size=76
void Node15::SpliceAlt(Owner15* owner) {
    Node15* t = m_next;
    m_next = t->m_alt;
    if (t->m_alt->m_isnil == 0) {
        t->m_alt->m_prev = this;
    }
    t->m_prev = m_prev;
    Node15* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_alt = this;
        m_prev = t;
        return;
    }
    Node15* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x004cc640 ?SpliceNext@Node15@exe_g@@QAEXPAUOwner15@2@@Z size=80
void Node15::SpliceNext(Owner15* owner) {
    Node15* t = m_alt;
    m_alt = t->m_next;
    if (t->m_next->m_isnil == 0) {
        t->m_next->m_prev = this;
    }
    t->m_prev = m_prev;
    Node15* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_next = this;
        m_prev = t;
        return;
    }
    Node15* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x004d1da0 ?SpliceAltB@Node15@exe_g@@QAEXPAUOwner15@2@@Z size=76
void Node15::SpliceAltB(Owner15* owner) {
    Node15* t = m_next;
    m_next = t->m_alt;
    if (t->m_alt->m_isnil == 0) {
        t->m_alt->m_prev = this;
    }
    t->m_prev = m_prev;
    Node15* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_alt = this;
        m_prev = t;
        return;
    }
    Node15* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x004d1e50 ?SpliceNextB@Node15@exe_g@@QAEXPAUOwner15@2@@Z size=80
void Node15::SpliceNextB(Owner15* owner) {
    Node15* t = m_alt;
    m_alt = t->m_next;
    if (t->m_next->m_isnil == 0) {
        t->m_next->m_prev = this;
    }
    t->m_prev = m_prev;
    Node15* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_next = this;
        m_prev = t;
        return;
    }
    Node15* p = m_prev;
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

// ===== reference-counted holder =========================================

// FUNCTION: SpinTires.exe 0x004c7a40 ?IsEmpty@RefObj@exe_g@@QBEHXZ size=9
int RefObj::IsEmpty() const {
    return m_count == 0;
}

// FUNCTION: SpinTires.exe 0x004c7bb0 ?IsEmptyB@RefObj@exe_g@@QBEHXZ size=9
int RefObj::IsEmptyB() const {
    return m_count == 0;
}

// FUNCTION: SpinTires.exe 0x004c8e70 ?IsEmptyC@RefObj@exe_g@@QBEHXZ size=9
int RefObj::IsEmptyC() const {
    return m_count == 0;
}

// FUNCTION: SpinTires.exe 0x004c9120 ?IsEmptyD@RefObj@exe_g@@QBEHXZ size=9
int RefObj::IsEmptyD() const {
    return m_count == 0;
}

// FUNCTION: SpinTires.exe 0x004c7a70 ?Release@RefObj@exe_g@@QAEXXZ size=23
void RefObj::Release() {
    if (m_count != 0) {
        if (--m_count == 0) {
            m_obj = 0;
        }
    }
}

// FUNCTION: SpinTires.exe 0x004c7be0 ?ReleaseB@RefObj@exe_g@@QAEXXZ size=23
void RefObj::ReleaseB() {
    if (m_count != 0) {
        if (--m_count == 0) {
            m_obj = 0;
        }
    }
}

// FUNCTION: SpinTires.exe 0x004c8f40 ?ReleaseC@RefObj@exe_g@@QAEXXZ size=23
void RefObj::ReleaseC() {
    if (m_count != 0) {
        if (--m_count == 0) {
            m_obj = 0;
        }
    }
}

// FUNCTION: SpinTires.exe 0x004c91f0 ?ReleaseD@RefObj@exe_g@@QAEXXZ size=23
void RefObj::ReleaseD() {
    if (m_count != 0) {
        if (--m_count == 0) {
            m_obj = 0;
        }
    }
}

// ===== dword setter =====================================================

// FUNCTION: SpinTires.exe 0x004c6e30 ?Set@Set2C@exe_g@@QAEXH@Z size=10
void Set2C::Set(int v) {
    m_value = v;
}

} // namespace exe_g

// ===== plain free functions ==============================================

// FUNCTION: SpinTires.exe 0x004d6f80 _FUN_004d6f80 size=11
extern "C" int __cdecl FUN_004d6f80(unsigned x) {
    return (x >> 5) & 0x1f;
}

// FUNCTION: SpinTires.exe 0x004c3290 _FUN_004c3290@4 size=107
// RELOC: 0x8 DIR32 _g_exe_g_00CCF150
// RELOC: 0x12 DIR32 _g_exe_g_00CCF150
// RELOC: 0x18 DIR32 __real@3fe0000000000000
// RELOC: 0x24 DIR32 _g_exe_g_00CCF130
// RELOC: 0x2A DIR32 _g_exe_g_00CCF134
// RELOC: 0x30 DIR32 _g_exe_g_00C532C0
// RELOC: 0x36 DIR32 _g_exe_g_00CCF138
// RELOC: 0x3C DIR32 _g_exe_g_00CCF144
// RELOC: 0x42 DIR32 _g_exe_g_00CCF148
// RELOC: 0x48 DIR32 _g_exe_g_00CCF14C
// RELOC: 0x4E DIR32 _g_exe_g_00CCF13C
// RELOC: 0x54 DIR32 _g_exe_g_00CCF140
// RELOC: 0x63 DIR32 _g_exe_g_00CCF130
extern "C" float* __stdcall FUN_004c3290(exe_g::Obj3290* o) {
    if ((g_exe_g_00CCF150 & 1) == 0) {
        g_exe_g_00CCF150 |= 1;
        float a = 0.0;
        a *= 0.5;
        g_exe_g_00CCF130 = a;
        g_exe_g_00CCF134 = a;
        g_exe_g_00CCF138 = g_exe_g_00C532C0;
        g_exe_g_00CCF144 = g_exe_g_00C532C0;
        g_exe_g_00CCF148 = g_exe_g_00C532C0;
        g_exe_g_00CCF14C = g_exe_g_00C532C0;
        g_exe_g_00CCF13C = a;
        g_exe_g_00CCF140 = a;
    }
    return &g_exe_g_00CCF130 + o->m_index * 2;
}

// Residue: target `fld st, dword ptr [edx]` vs base `fld st, dword ptr [ecx]` (register/schedule: x87 operand order); target `ret` vs base `ret 0x4` (LTCG-ABI).
// FUNCTION: SpinTires.exe 0x004c31e0 @FUN_004c31e0@12 size=20
extern "C" void __fastcall FUN_004c31e0(exe_g::Vec2* a, exe_g::Vec2* b, exe_g::Vec2* out) {
    out->m_x = b->m_x * a->m_x;
    out->m_y = b->m_y * a->m_y;
}

// FUNCTION: SpinTires.exe 0x004c3ca0 @FUN_004c3ca0@4 size=9
// RELOC: 0x4 DIR32 _g_exe_g_00C04F70
extern "C" void* __fastcall FUN_004c3ca0(void** self) {
    *self = &g_exe_g_00C04F70;
    return self;
}

// FUNCTION: SpinTires.exe 0x004c6cd0 _FUN_004c6cd0 size=20
// RELOC: 0x2 DIR32 _g_exe_g_00CCEEC0
// RELOC: 0x8 DIR32 _g_exe_g_00CCEAC
// RELOC: 0xF DIR32 _g_exe_g_00CCEAC
extern "C" char* __cdecl FUN_004c6cd0() {
    return g_exe_g_00CCEEC0 >= 16 ? (char*)g_exe_g_00CCEAC : (char*)&g_exe_g_00CCEAC;
}

// FUNCTION: SpinTires.exe 0x004d26f0 _FUN_004d26f0 size=37
// RELOC: 0x2 DIR32 _g_exe_g_00CCE850
// RELOC: 0x8 DIR32 _g_exe_g_00CCE84C
extern "C" int __cdecl FUN_004d26f0() {
    return ((g_exe_g_00CCE850 - g_exe_g_00CCE84C) / 56) == 0;
}

// FUNCTION: SpinTires.exe 0x004d1430 _FUN_004d1430 size=41
// RELOC: 0x2 DIR32 _g_exe_g_00CCE850
// RELOC: 0x8 DIR32 _g_exe_g_00CCE84C
// RELOC: 0x23 DIR32 _g_exe_g_00CCE850
extern "C" void __cdecl FUN_004d1430() {
    if ((g_exe_g_00CCE850 - g_exe_g_00CCE84C) / 56 != 0) {
        g_exe_g_00CCE850 -= 0x38;
    }
}
