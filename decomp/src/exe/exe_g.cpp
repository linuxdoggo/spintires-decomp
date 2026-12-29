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
// __fastcall emits `flds (%ecx)` and `ret 4`. It is orphaned (see the note at
// the definition): no reference to it exists anywhere in the image.
// ---------------------------------------------------------------------------

#include "exe/exe_g.h"
#include "exe/hk_ray_w38.h"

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

// 0x004c31e0: orphaned custom-ABI leaf, LTCG-ABI wall (documented, best 90.0%).
//
// Target: flds (%edx); mov 0x4(%esp),%eax; fmuls (%ecx); fstps (%eax);
//         flds 0x4(%edx); fmuls 0x4(%ecx); fstps 0x4(%eax); ret
// ecx and edx are read before write (both dereferenced as 2-float vectors),
// [esp+4] is loaded into eax and written as the destination, and the epilogue
// is a plain caller-clean `ret` (c3).
//
// Orphan evidence: no 32-bit VA or RVA pointer to this address anywhere in the
// image, no e8/e9/0f 8x reference from any section (including .code2), no
// vtable/RTTI slot, and no caller in functions.tsv; FUN_004c2dd0 ends at
// 0x4c31d1 and the next accessor starts at 0x4c3200, so this is unreferenced
// COMDAT code that the link happened to keep.
//
// Convention: the register shape is exactly __fastcall's (ecx, edx, then the
// stack), so out is unambiguously the third parameter and a/b are ecx/edx.
// cl.exe emits that shape with a callee-clean `ret 4`, which is the sole
// residual instruction (`ret` vs `ret 4`). No standard ABI combines register
// arguments with a caller-clean epilogue: variadic functions (the only
// caller-clean form that has stack arguments) force every argument to the
// stack (verified: ecx/edx become [esp-4] loads and the epilogue is `ret 0`).
// The a/b order is unobservable (both are read-only), and the x87 order cannot
// discriminate it either: every free-function spelling canonicalizes to
// `flds (%ecx); fmuls (%edx)` (verified across expression order, temporaries,
// references and pointer views), so the target's `flds (%edx)` first is only
// reproducible from a member function (`this` in ecx) -- 92.5%, still `ret 4`,
// and it would require a fabricated class, so it is not adopted.
// LTCG probe: 87.5% (all three pointers promoted to registers) -- the whole
// program build cannot reproduce the target's stack-passed out pointer either.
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

// ===== constant-return accessors ==========================================

// FUNCTION: SpinTires.exe 0x004c6ec0 _FUN_004c6ec0@8 size=5
extern "C" int __stdcall FUN_004c6ec0(int, int) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x004c0720 _FUN_004c0720 size=6
extern "C" int __cdecl FUN_004c0720() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004c0940 _FUN_004c0940 size=6
extern "C" int __cdecl FUN_004c0940() { return 0x1c71c71; }

// FUNCTION: SpinTires.exe 0x004c0a20 _FUN_004c0a20 size=6
extern "C" int __cdecl FUN_004c0a20() { return 0x30c30c3; }

// FUNCTION: SpinTires.exe 0x004c0b00 _FUN_004c0b00 size=6
extern "C" int __cdecl FUN_004c0b00() { return 0x11a7b96; }

// FUNCTION: SpinTires.exe 0x004c0be0 _FUN_004c0be0 size=6
extern "C" int __cdecl FUN_004c0be0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004c0cc0 _FUN_004c0cc0 size=6
extern "C" int __cdecl FUN_004c0cc0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004c0da0 _FUN_004c0da0 size=6
extern "C" int __cdecl FUN_004c0da0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004c0e80 _FUN_004c0e80 size=6
extern "C" int __cdecl FUN_004c0e80() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004c0ff0 _FUN_004c0ff0 size=6
extern "C" int __cdecl FUN_004c0ff0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004c1300 _FUN_004c1300 size=6
extern "C" int __cdecl FUN_004c1300() { return 0x1c71c71; }

// FUNCTION: SpinTires.exe 0x004c1310 _FUN_004c1310 size=6
extern "C" int __cdecl FUN_004c1310() { return 0x30c30c3; }

// FUNCTION: SpinTires.exe 0x004c1320 _FUN_004c1320 size=6
extern "C" int __cdecl FUN_004c1320() { return 0x11a7b96; }

// FUNCTION: SpinTires.exe 0x004c1330 _FUN_004c1330 size=6
extern "C" int __cdecl FUN_004c1330() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004c1340 _FUN_004c1340 size=6
extern "C" int __cdecl FUN_004c1340() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004c1350 _FUN_004c1350 size=6
extern "C" int __cdecl FUN_004c1350() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004c1360 _FUN_004c1360 size=6
extern "C" int __cdecl FUN_004c1360() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004c52c0 _FUN_004c52c0 size=6
extern "C" int __cdecl FUN_004c52c0() { return 0x2aaaaaaa; }

// FUNCTION: SpinTires.exe 0x004c53a0 _FUN_004c53a0 size=6
extern "C" int __cdecl FUN_004c53a0() { return 0x2aaaaaaa; }

// FUNCTION: SpinTires.exe 0x004cabd0 _FUN_004cabd0 size=6
extern "C" int __cdecl FUN_004cabd0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004cc160 _FUN_004cc160 size=6
extern "C" int __cdecl FUN_004cc160() { return 0xfffffff; }

// FUNCTION: SpinTires.exe 0x004cc2b0 _FUN_004cc2b0 size=6
extern "C" int __cdecl FUN_004cc2b0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004cc2f0 _FUN_004cc2f0 size=6
extern "C" int __cdecl FUN_004cc2f0() { return 0x1fffffff; }

// FUNCTION: SpinTires.exe 0x004cc7f0 _FUN_004cc7f0 size=6
extern "C" int __cdecl FUN_004cc7f0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004cc8a0 _FUN_004cc8a0 size=6
extern "C" int __cdecl FUN_004cc8a0() { return 0xccccccc; }

// FUNCTION: SpinTires.exe 0x004cc930 _FUN_004cc930 size=6
extern "C" int __cdecl FUN_004cc930() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004cc9e0 _FUN_004cc9e0 size=6
extern "C" int __cdecl FUN_004cc9e0() { return 0x9249249; }

// FUNCTION: SpinTires.exe 0x004cd0c0 _FUN_004cd0c0 size=6
extern "C" int __cdecl FUN_004cd0c0() { return 0x1fffffff; }

// FUNCTION: SpinTires.exe 0x004cd100 _FUN_004cd100 size=6
extern "C" int __cdecl FUN_004cd100() { return 0xccccccc; }

// FUNCTION: SpinTires.exe 0x004cd110 _FUN_004cd110 size=6
extern "C" int __cdecl FUN_004cd110() { return 0x9249249; }

// FUNCTION: SpinTires.exe 0x004d35d0 _FUN_004d35d0 size=6
extern "C" int __cdecl FUN_004d35d0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004d38b0 _FUN_004d38b0 size=6
extern "C" int __cdecl FUN_004d38b0() { return 0x2e8ba2e; }

// FUNCTION: SpinTires.exe 0x004d3d40 _FUN_004d3d40 size=6
extern "C" int __cdecl FUN_004d3d40() { return 0x4924924; }

// FUNCTION: SpinTires.exe 0x004d45e0 _FUN_004d45e0 size=6
extern "C" int __cdecl FUN_004d45e0() { return 0xaaaaaaa; }

// FUNCTION: SpinTires.exe 0x004d45f0 _FUN_004d45f0 size=6
extern "C" int __cdecl FUN_004d45f0() { return 0x1fffffff; }

// FUNCTION: SpinTires.exe 0x004d4800 _FUN_004d4800 size=6
extern "C" int __cdecl FUN_004d4800() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004d4810 _FUN_004d4810 size=6
extern "C" int __cdecl FUN_004d4810() { return 0x2e8ba2e; }

// FUNCTION: SpinTires.exe 0x004d4820 _FUN_004d4820 size=6
extern "C" int __cdecl FUN_004d4820() { return 0x4924924; }

// FUNCTION: SpinTires.exe 0x004d4c50 _FUN_004d4c50 size=6
extern "C" int __cdecl FUN_004d4c50() { return 0x1fffffff; }

// FUNCTION: SpinTires.exe 0x004da350 _FUN_004da350 size=6
extern "C" int __cdecl FUN_004da350() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004da930 _FUN_004da930 size=6
extern "C" int __cdecl FUN_004da930() { return 0x4444444; }

// FUNCTION: SpinTires.exe 0x004dae90 _FUN_004dae90 size=6
extern "C" int __cdecl FUN_004dae90() { return 0x4444444; }

// FUNCTION: SpinTires.exe 0x004db3c0 _FUN_004db3c0 size=6
extern "C" int __cdecl FUN_004db3c0() { return 0x35e50d7; }

// FUNCTION: SpinTires.exe 0x004db8a0 _FUN_004db8a0 size=6
extern "C" int __cdecl FUN_004db8a0() { return 0x30c30c3; }

// FUNCTION: SpinTires.exe 0x004dbd80 _FUN_004dbd80 size=6
extern "C" int __cdecl FUN_004dbd80() { return 0x15555555; }

// FUNCTION: SpinTires.exe 0x004dc110 _FUN_004dc110 size=6
extern "C" int __cdecl FUN_004dc110() { return 0x35e50d7; }

// FUNCTION: SpinTires.exe 0x004dc520 _FUN_004dc520 size=6
extern "C" int __cdecl FUN_004dc520() { return 0x35e50d7; }

// FUNCTION: SpinTires.exe 0x004dc930 _FUN_004dc930 size=6
extern "C" int __cdecl FUN_004dc930() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004dcbf0 _FUN_004dcbf0 size=6
extern "C" int __cdecl FUN_004dcbf0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004dd150 _FUN_004dd150 size=6
extern "C" int __cdecl FUN_004dd150() { return 0x2e8ba2e; }

// FUNCTION: SpinTires.exe 0x004ddfc0 _FUN_004ddfc0 size=6
extern "C" int __cdecl FUN_004ddfc0() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004de090 _FUN_004de090 size=6
extern "C" int __cdecl FUN_004de090() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004de1d0 _FUN_004de1d0 size=6
extern "C" int __cdecl FUN_004de1d0() { return 0x6666666; }

// FUNCTION: SpinTires.exe 0x004de380 _FUN_004de380 size=6
extern "C" int __cdecl FUN_004de380() { return 0x4444444; }

// FUNCTION: SpinTires.exe 0x004de420 _FUN_004de420 size=6
extern "C" int __cdecl FUN_004de420() { return 0x4444444; }

// FUNCTION: SpinTires.exe 0x004de4b0 _FUN_004de4b0 size=6
extern "C" int __cdecl FUN_004de4b0() { return 0x35e50d7; }

// FUNCTION: SpinTires.exe 0x004de540 _FUN_004de540 size=6
extern "C" int __cdecl FUN_004de540() { return 0x30c30c3; }

// FUNCTION: SpinTires.exe 0x004de550 _FUN_004de550 size=6
extern "C" int __cdecl FUN_004de550() { return 0x15555555; }

// FUNCTION: SpinTires.exe 0x004de5e0 _FUN_004de5e0 size=6
extern "C" int __cdecl FUN_004de5e0() { return 0x35e50d7; }

// FUNCTION: SpinTires.exe 0x004de670 _FUN_004de670 size=6
extern "C" int __cdecl FUN_004de670() { return 0x35e50d7; }

// FUNCTION: SpinTires.exe 0x004de680 _FUN_004de680 size=6
extern "C" int __cdecl FUN_004de680() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004de690 _FUN_004de690 size=6
extern "C" int __cdecl FUN_004de690() { return 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x004de6a0 _FUN_004de6a0 size=6
extern "C" int __cdecl FUN_004de6a0() { return 0x2e8ba2e; }

// ===== single-field accessors (thiscall-style, self in ecx) ===============

// FUNCTION: SpinTires.exe 0x004c6370 @FUN_004c6370@4 size=4
extern "C" int __fastcall FUN_004c6370(void* self) { return *(int*)((char*)self + 4); }

// FUNCTION: SpinTires.exe 0x004c6380 @FUN_004c6380@4 size=4
extern "C" int __fastcall FUN_004c6380(void* self) { return *(int*)((char*)self + 4); }

// FUNCTION: SpinTires.exe 0x004c6390 @FUN_004c6390@4 size=4
extern "C" int __fastcall FUN_004c6390(void* self) { return *(int*)((char*)self + 8); }

// FUNCTION: SpinTires.exe 0x004c63a0 @FUN_004c63a0@4 size=4
extern "C" int __fastcall FUN_004c63a0(void* self) { return *(int*)((char*)self + 8); }

// FUNCTION: SpinTires.exe 0x004c63b0 @FUN_004c63b0@4 size=4
extern "C" int __fastcall FUN_004c63b0(void* self) { return *(int*)((char*)self + 0xc); }

// FUNCTION: SpinTires.exe 0x004c63c0 @FUN_004c63c0@4 size=4
extern "C" int __fastcall FUN_004c63c0(void* self) { return *(int*)((char*)self + 0xc); }

// FUNCTION: SpinTires.exe 0x004c6cb0 @FUN_004c6cb0@4 size=4
extern "C" int* __fastcall FUN_004c6cb0(void* self) { return (int*)((char*)self + 0x10); }

// FUNCTION: SpinTires.exe 0x004c6da0 @FUN_004c6da0@4 size=4
extern "C" int* __fastcall FUN_004c6da0(void* self) { return (int*)((char*)self + 0x14); }

// FUNCTION: SpinTires.exe 0x004c6e20 @FUN_004c6e20@4 size=4
extern "C" int* __fastcall FUN_004c6e20(void* self) { return (int*)((char*)self + 0x10); }

// FUNCTION: SpinTires.exe 0x004c6e40 @FUN_004c6e40@4 size=4
extern "C" int __fastcall FUN_004c6e40(void* self) { return *(int*)((char*)self + 0x18); }

// FUNCTION: SpinTires.exe 0x004c6e10 @FUN_004c6e10@4 size=6
extern "C" long long __fastcall FUN_004c6e10(void* self) { return *(long long*)self; }

// FUNCTION: SpinTires.exe 0x004df190 @FUN_004df190@4 size=5
extern "C" int __fastcall FUN_004df190(void* self) { return *(unsigned short*)((char*)self + 4); }

// FUNCTION: SpinTires.exe 0x004c3540 @FUN_004c3540@4 size=4
extern "C" float __fastcall FUN_004c3540(void* self) { return *(float*)((char*)self + 0xc); }

// ===== trivial stores =====================================================

// FUNCTION: SpinTires.exe 0x004c4110 _FUN_004c4110@4 size=10
extern "C" void __stdcall FUN_004c4110(unsigned char* p) { *p = 0; }

// FUNCTION: SpinTires.exe 0x004c36d0 @FUN_004c36d0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_g_00C04F70
extern "C" void __fastcall FUN_004c36d0(void** self) { *self = &g_exe_g_00C04F70; }

// FUNCTION: SpinTires.exe 0x004c4a90 _FUN_004c4a90@4 size=10
extern "C" void __stdcall FUN_004c4a90(unsigned char* p) { *p = 0; }

// 2D grid accessors with 0x20-byte elements (thiscall, two stack args).
struct Grid32 {
    s32 m_base;     // +0x00
    s32 m_stride;   // +0x04
    int GetAt(int row, int col);
    int GetAtB(int row, int col);
};

// FUNCTION: SpinTires.exe 0x004d1680 ?GetAt@Grid32@@QAEHHH@Z size=20
int Grid32::GetAt(int row, int col) {
    return (m_stride * col + row) * 0x20 + m_base;
}

// FUNCTION: SpinTires.exe 0x004d2ab0 ?GetAtB@Grid32@@QAEHHH@Z size=20
int Grid32::GetAtB(int row, int col) {
    return (m_stride * col + row) * 0x20 + m_base;
}

// ===== memmove_s wrappers =================================================

extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dst, unsigned dstSize,
                                                       const void* src, unsigned srcSize);

// FUNCTION: SpinTires.exe 0x004cde00 @FUN_004cde00@24 size=49
extern "C" void* __fastcall FUN_004cde00(void*, void* dst, int, void* src, int, int end) {
    int n = (end - (int)src) >> 2;
    unsigned size = n * 4;
    void* r = (char*)dst + size;
    if ((unsigned)n > 0) {
        memmove_s(dst, size, src, size);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x004d55a0 @FUN_004d55a0@24 size=49
extern "C" void* __fastcall FUN_004d55a0(void*, void* dst, int, void* src, int, int end) {
    int n = (end - (int)src) >> 2;
    unsigned size = n * 4;
    void* r = (char*)dst + size;
    if ((unsigned)n > 0) {
        memmove_s(dst, size, src, size);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x004d5600 @FUN_004d5600@24 size=49
extern "C" void* __fastcall FUN_004d5600(void*, void* dst, int, void* src, int, int end) {
    int n = (end - (int)src) >> 2;
    unsigned size = n * 4;
    void* r = (char*)dst + size;
    if ((unsigned)n > 0) {
        memmove_s(dst, size, src, size);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x004df380 @FUN_004df380@24 size=49
extern "C" void* __fastcall FUN_004df380(void*, void* dst, int, void* src, int, int end) {
    int n = (end - (int)src) >> 2;
    unsigned size = n * 4;
    void* r = (char*)dst + size;
    if ((unsigned)n > 0) {
        memmove_s(dst, size, src, size);
    }
    return r;
}

// ===== float ceil ========================================================

extern "C" __declspec(dllimport) double __cdecl ceil(double);

// FUNCTION: SpinTires.exe 0x004d6ee0 _FUN_004d6ee0 size=28
extern "C" float __cdecl FUN_004d6ee0(float x) {
    return (float)ceil((double)x);
}

// ===== scalar deleting destructors =======================================

extern "C" void* g_exe_g_00C50C14;   // 0x00c50c14 (vtable)

// FUNCTION: SpinTires.exe 0x004c3750 @FUN_004c3750@12 size=31
// RELOC: 0xa DIR32 _g_exe_g_00C04F70
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
extern "C" void* __fastcall FUN_004c3750(void** self, int, unsigned flags) {
    *self = &g_exe_g_00C04F70;
    if (flags & 1) {
        operator delete(self);
    }
    return self;
}

// FUNCTION: SpinTires.exe 0x004d6f00 @FUN_004d6f00@12 size=31
// RELOC: 0xa DIR32 _g_exe_g_00C50C14
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
extern "C" void* __fastcall FUN_004d6f00(void** self, int, unsigned flags) {
    *self = &g_exe_g_00C50C14;
    if (flags & 1) {
        operator delete(self);
    }
    return self;
}

// ===== imported std::string destructor thunks =============================

#include <string>

// FUNCTION: SpinTires.exe 0x004c2cd0 @FUN_004c2cd0@4 size=6
extern "C" void __fastcall FUN_004c2cd0(std::string* self) {
    self->~basic_string();
}

// FUNCTION: SpinTires.exe 0x004d8490 @FUN_004d8490@4 size=6
extern "C" void __fastcall FUN_004d8490(std::string* self) {
    self->~basic_string();
}



// FUNCTION: SpinTires.exe 0x004d6f20 @FUN_004d6f20@4 size=7
// RELOC: 0x2 DIR32 _g_exe_g_00C50C14
extern "C" void __fastcall FUN_004d6f20(void** self) { *self = &g_exe_g_00C50C14; }
extern "C" void* __cdecl FUN_00593fa0(u32 size);
extern "C" void* __fastcall FUN_4c1820(u32 n);
extern "C" void* __fastcall FUN_4c18c0(u32 n);
extern "C" void* __fastcall FUN_4c1940(u32 n);
extern "C" void* __fastcall FUN_4c19b0(u32 n);
extern "C" void* __fastcall FUN_4c1a30(u32 n);
extern "C" void* __fastcall FUN_4c1aa0(u32 n);
extern "C" void* __fastcall FUN_4c1b10(u32 n);
extern "C" void* __fastcall FUN_4c1b80(u32 n);
extern "C" void* __fastcall FUN_4c5f10(u32 n);
extern "C" void* __fastcall FUN_4cdbd0(u32 n);
extern "C" void* __fastcall FUN_4cdea0(u32 n);
extern "C" void* __fastcall FUN_4cdf80(u32 n);
extern "C" void* __fastcall FUN_4d51f0(u32 n);
extern "C" void* __fastcall FUN_4d5300(u32 n);
extern "C" void* __fastcall FUN_4d5410(u32 n);
extern "C" void* __fastcall FUN_4d5510(u32 n);
extern "C" void* __fastcall FUN_4df4e0(u32 n);
extern "C" void* __fastcall FUN_4df6c0(u32 n);
extern "C" void* __fastcall FUN_4df7e0(u32 n);
extern "C" void* __fastcall FUN_4df920(u32 n);
extern "C" void* __fastcall FUN_4dfa50(u32 n);
extern "C" void* __fastcall FUN_4dfb50(u32 n);
extern "C" void* __fastcall FUN_4dfc70(u32 n);
extern "C" void* __fastcall FUN_4dfd90(u32 n);
extern "C" void* __fastcall FUN_4dfe80(u32 n);
extern "C" void* __fastcall FUN_4dff70(u32 n);
extern "C" void* __fastcall FUN_4e00d0(u32 n);
extern "C" void* __fastcall FUN_4e0170(u32 n);
extern "C" void* __fastcall FUN_4e0240(u32 n);

#define EXE_G_POOL_DISPATCH(name, alloc)                                    \
    extern "C" void* __fastcall FUN_##name(u32 n) {                        \
        if (n <= 0) {                                                      \
            return FUN_00593fa0(0);                                        \
        }                                                                  \
        return FUN_##alloc(n);                                             \
    }

// FUNCTION: SpinTires.exe 0x004c07d0 @FUN_4c07d0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4c1820@4
EXE_G_POOL_DISPATCH(4c07d0, 4c1820)

// FUNCTION: SpinTires.exe 0x004c0a00 @FUN_4c0a00@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4c18c0@4
EXE_G_POOL_DISPATCH(4c0a00, 4c18c0)

// FUNCTION: SpinTires.exe 0x004c0ae0 @FUN_4c0ae0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4c1940@4
EXE_G_POOL_DISPATCH(4c0ae0, 4c1940)

// FUNCTION: SpinTires.exe 0x004c0bc0 @FUN_4c0bc0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4c19b0@4
EXE_G_POOL_DISPATCH(4c0bc0, 4c19b0)

// FUNCTION: SpinTires.exe 0x004c0ca0 @FUN_4c0ca0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4c1a30@4
EXE_G_POOL_DISPATCH(4c0ca0, 4c1a30)

// FUNCTION: SpinTires.exe 0x004c0d80 @FUN_4c0d80@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4c1aa0@4
EXE_G_POOL_DISPATCH(4c0d80, 4c1aa0)

// FUNCTION: SpinTires.exe 0x004c0e60 @FUN_4c0e60@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4c1b10@4
EXE_G_POOL_DISPATCH(4c0e60, 4c1b10)

// FUNCTION: SpinTires.exe 0x004c0f40 @FUN_4c0f40@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4c1b80@4
EXE_G_POOL_DISPATCH(4c0f40, 4c1b80)

// FUNCTION: SpinTires.exe 0x004c5380 @FUN_4c5380@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4c5f10@4
EXE_G_POOL_DISPATCH(4c5380, 4c5f10)

// FUNCTION: SpinTires.exe 0x004cac90 @FUN_4cac90@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4cdbd0@4
EXE_G_POOL_DISPATCH(4cac90, 4cdbd0)

// FUNCTION: SpinTires.exe 0x004cc200 @FUN_4cc200@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4cdea0@4
EXE_G_POOL_DISPATCH(4cc200, 4cdea0)

// FUNCTION: SpinTires.exe 0x004cc910 @FUN_4cc910@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4cdf80@4
EXE_G_POOL_DISPATCH(4cc910, 4cdf80)

// FUNCTION: SpinTires.exe 0x004d3120 @FUN_4d3120@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4d51f0@4
EXE_G_POOL_DISPATCH(4d3120, 4d51f0)

// FUNCTION: SpinTires.exe 0x004d3870 @FUN_4d3870@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4d5300@4
EXE_G_POOL_DISPATCH(4d3870, 4d5300)

// FUNCTION: SpinTires.exe 0x004d3c90 @FUN_4d3c90@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4d5410@4
EXE_G_POOL_DISPATCH(4d3c90, 4d5410)

// FUNCTION: SpinTires.exe 0x004d40d0 @FUN_4d40d0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4d5510@4
EXE_G_POOL_DISPATCH(4d40d0, 4d5510)

// FUNCTION: SpinTires.exe 0x004da400 @FUN_4da400@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4df4e0@4
EXE_G_POOL_DISPATCH(4da400, 4df4e0)

// FUNCTION: SpinTires.exe 0x004dae50 @FUN_4dae50@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4df6c0@4
EXE_G_POOL_DISPATCH(4dae50, 4df6c0)

// FUNCTION: SpinTires.exe 0x004db380 @FUN_4db380@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4df7e0@4
EXE_G_POOL_DISPATCH(4db380, 4df7e0)

// FUNCTION: SpinTires.exe 0x004db860 @FUN_4db860@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4df920@4
EXE_G_POOL_DISPATCH(4db860, 4df920)

// FUNCTION: SpinTires.exe 0x004dbd40 @FUN_4dbd40@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4dfa50@4
EXE_G_POOL_DISPATCH(4dbd40, 4dfa50)

// FUNCTION: SpinTires.exe 0x004dc0d0 @FUN_4dc0d0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4dfb50@4
EXE_G_POOL_DISPATCH(4dc0d0, 4dfb50)

// FUNCTION: SpinTires.exe 0x004dc4e0 @FUN_4dc4e0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4dfc70@4
EXE_G_POOL_DISPATCH(4dc4e0, 4dfc70)

// FUNCTION: SpinTires.exe 0x004dc8f0 @FUN_4dc8f0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4dfd90@4
EXE_G_POOL_DISPATCH(4dc8f0, 4dfd90)

// FUNCTION: SpinTires.exe 0x004dcbb0 @FUN_4dcbb0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4dfe80@4
EXE_G_POOL_DISPATCH(4dcbb0, 4dfe80)

// FUNCTION: SpinTires.exe 0x004dce70 @FUN_4dce70@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4dff70@4
EXE_G_POOL_DISPATCH(4dce70, 4dff70)

// FUNCTION: SpinTires.exe 0x004dd480 @FUN_4dd480@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4e00d0@4
EXE_G_POOL_DISPATCH(4dd480, 4e00d0)

// FUNCTION: SpinTires.exe 0x004de070 @FUN_4de070@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4e0170@4
EXE_G_POOL_DISPATCH(4de070, 4e0170)

// FUNCTION: SpinTires.exe 0x004de2d0 @FUN_4de2d0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_4e0240@4
EXE_G_POOL_DISPATCH(4de2d0, 4e0240)

// ===== compact single-register accessors and no-op stubs ===================

// ===== compact single-register accessors and no-op stubs ===================

// FUNCTION: SpinTires.exe 0x004c34e0 @FUN_004c34e0@4 size=3
extern "C" void* __fastcall FUN_004c34e0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x004c3550 @FUN_004c3550@4 size=3
extern "C" void* __fastcall FUN_004c3550(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x004d1850 @FUN_004d1850@4 size=3
extern "C" void* __fastcall FUN_004d1850(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x004c6350 @FUN_004c6350@4 size=3
extern "C" int __fastcall FUN_004c6350(void* self) { return *(int*)self; }

// FUNCTION: SpinTires.exe 0x004c6360 @FUN_004c6360@4 size=3
extern "C" int __fastcall FUN_004c6360(void* self) { return *(int*)self; }

// FUNCTION: SpinTires.exe 0x004c34f0 _FUN_004c34f0 size=3
extern "C" int __cdecl FUN_004c34f0() { return 0; }

// FUNCTION: SpinTires.exe 0x004c3500 _FUN_004c3500 size=3
extern "C" unsigned char __cdecl FUN_004c3500() { return 0; }

// FUNCTION: SpinTires.exe 0x004c36e0 _FUN_004c36e0@4 size=3
extern "C" void __stdcall FUN_004c36e0(int) {}

// FUNCTION: SpinTires.exe 0x004c36f0 _FUN_004c36f0@4 size=3
extern "C" void __stdcall FUN_004c36f0(int) {}

// FUNCTION: SpinTires.exe 0x004c3730 _FUN_004c3730@4 size=3
extern "C" void __stdcall FUN_004c3730(int) {}

// FUNCTION: SpinTires.exe 0x004c3740 _FUN_004c3740@4 size=3
extern "C" void __stdcall FUN_004c3740(int) {}

extern "C" void __stdcall FUN_0047c320(int);

// FUNCTION: SpinTires.exe 0x004cbb50 _FUN_004cbb50 size=8
// RELOC: 0x03 REL32 FUN_0047c320
extern "C" void __cdecl FUN_004cbb50() { FUN_0047c320(-1); }

extern "C" {
void empty_4c0090();
void empty_4c01a0();
void empty_4c0270();
void empty_4c0330();
void empty_4c03f0();
void empty_4c04b0();
void empty_4c0570();
void empty_4c0630();
void empty_4c0900();
void empty_4c0bf0();
void empty_4c0cd0();
void empty_4c0db0();
void empty_4c0e90();
void empty_4c1800();
void empty_4c1810();
void empty_4c1880();
void empty_4c1890();
void empty_4c1930();
void empty_4c19a0();
void empty_4c1a10();
void empty_4c1a20();
void empty_4c1a90();
void empty_4c1b00();
void empty_4c1b70();
void empty_4c26e0();
void empty_4c2730();
void empty_4c28e0();
void empty_4c2900();
void empty_4c2920();
void empty_4c2940();
void empty_4c2a50();
void empty_4c2bb0();
void empty_4c5270();
void empty_4c52d0();
void empty_4c5ef0();
void empty_4c5f00();
void empty_4c5f70();
void empty_4c5f80();
void empty_4c5f90();
void empty_4c6aa0();
void empty_4c6bb0();
void empty_4c6bd0();
void empty_4c6c40();
void empty_4c6c50();
void empty_4c6ca0();
void empty_4c70f0();
void empty_4c7100();
void empty_4c7ec0();
void empty_4c89d0();
void empty_4c8ce0();
void empty_4c90d0();
void empty_4c93a0();
void empty_4c9d80();
void empty_4cabe0();
void empty_4cacc0();
void empty_4cb160();
void empty_4cb180();
void empty_4cb3b0();
void empty_4cb410();
void empty_4cb660();
void empty_4cb680();
void empty_4cb6c0();
void empty_4cd0e0();
void empty_4cd970();
void empty_4cdbb0();
void empty_4cdbc0();
void empty_4cdc80();
void empty_4cdc90();
void empty_4cdca0();
void empty_4cdcd0();
void empty_4cdd30();
void empty_4cdd50();
void empty_4cdd60();
void empty_4cdd70();
void empty_4cdda0();
void empty_4cde90();
void empty_4cdf20();
void empty_4ce090();
void empty_4ce100();
void empty_4ce120();
void empty_4ce180();
void empty_4ce200();
void empty_4ce2a0();
void empty_4ce3e0();
void empty_4ce5d0();
void empty_4ce7a0();
void empty_4ce970();
void empty_4ce9e0();
void empty_4cea00();
void empty_4ceab0();
void empty_4cead0();
void empty_4cf2f0();
void empty_4cf320();
void empty_4cfc00();
void empty_4cfc30();
void empty_4cff70();
void empty_4d17b0();
void empty_4d1a70();
void empty_4d1ab0();
void empty_4d1ef0();
void empty_4d1f20();
void empty_4d2200();
void empty_4d2400();
void empty_4d2570();
void empty_4d28c0();
void empty_4d2960();
void empty_4d3580();
void empty_4d3590();
void empty_4d35e0();
void empty_4d5040();
void empty_4d50d0();
void empty_4d51e0();
void empty_4d5250();
void empty_4d5260();
void empty_4d52f0();
void empty_4d5400();
void empty_4d5460();
void empty_4d5500();
void empty_4d5640();
void empty_4d56c0();
void empty_4d5830();
void empty_4d5920();
void empty_4d59a0();
void empty_4d59f0();
void empty_4d5b60();
void empty_4d5cc0();
void empty_4d6120();
void empty_4d6870();
void empty_4d6a60();
void empty_4d6f30();
void empty_4d7270();
void empty_4d7280();
void empty_4d7290();
void empty_4d87c0();
void empty_4d87e0();
void empty_4d8a50();
void empty_4d8a60();
void empty_4d8e00();
void empty_4d8fe0();
void empty_4d91c0();
void empty_4d93a0();
void empty_4d9580();
void empty_4d96d0();
void empty_4d9740();
void empty_4d9890();
void empty_4d9900();
void empty_4d9ac0();
void empty_4d9c80();
void empty_4d9f50();
void empty_4da340();
void empty_4da360();
void empty_4da900();
void empty_4dbd90();
void empty_4dc940();
void empty_4dcc00();
void empty_4dd160();
void empty_4df410();
void empty_4df420();
void empty_4df4b0();
void empty_4df4c0();
void empty_4df4d0();
void empty_4df6b0();
void empty_4df7d0();
void empty_4df910();
void empty_4dfa40();
void empty_4dfaa0();
void empty_4dfb40();
void empty_4dfc60();
void empty_4dfd80();
void empty_4dfde0();
void empty_4dfe70();
void empty_4dff60();
}

// FUNCTION: SpinTires.exe 0x004c0090 _empty_4c0090 size=1
void empty_4c0090() {}

// FUNCTION: SpinTires.exe 0x004c01a0 _empty_4c01a0 size=1
void empty_4c01a0() {}

// FUNCTION: SpinTires.exe 0x004c0270 _empty_4c0270 size=1
void empty_4c0270() {}

// FUNCTION: SpinTires.exe 0x004c0330 _empty_4c0330 size=1
void empty_4c0330() {}

// FUNCTION: SpinTires.exe 0x004c03f0 _empty_4c03f0 size=1
void empty_4c03f0() {}

// FUNCTION: SpinTires.exe 0x004c04b0 _empty_4c04b0 size=1
void empty_4c04b0() {}

// FUNCTION: SpinTires.exe 0x004c0570 _empty_4c0570 size=1
void empty_4c0570() {}

// FUNCTION: SpinTires.exe 0x004c0630 _empty_4c0630 size=1
void empty_4c0630() {}

// FUNCTION: SpinTires.exe 0x004c0900 _empty_4c0900 size=1
void empty_4c0900() {}

// FUNCTION: SpinTires.exe 0x004c0bf0 _empty_4c0bf0 size=1
void empty_4c0bf0() {}

// FUNCTION: SpinTires.exe 0x004c0cd0 _empty_4c0cd0 size=1
void empty_4c0cd0() {}

// FUNCTION: SpinTires.exe 0x004c0db0 _empty_4c0db0 size=1
void empty_4c0db0() {}

// FUNCTION: SpinTires.exe 0x004c0e90 _empty_4c0e90 size=1
void empty_4c0e90() {}

// FUNCTION: SpinTires.exe 0x004c1800 _empty_4c1800 size=1
void empty_4c1800() {}

// FUNCTION: SpinTires.exe 0x004c1810 _empty_4c1810 size=1
void empty_4c1810() {}

// FUNCTION: SpinTires.exe 0x004c1880 _empty_4c1880 size=1
void empty_4c1880() {}

// FUNCTION: SpinTires.exe 0x004c1890 _empty_4c1890 size=1
void empty_4c1890() {}

// FUNCTION: SpinTires.exe 0x004c1930 _empty_4c1930 size=1
void empty_4c1930() {}

// FUNCTION: SpinTires.exe 0x004c19a0 _empty_4c19a0 size=1
void empty_4c19a0() {}

// FUNCTION: SpinTires.exe 0x004c1a10 _empty_4c1a10 size=1
void empty_4c1a10() {}

// FUNCTION: SpinTires.exe 0x004c1a20 _empty_4c1a20 size=1
void empty_4c1a20() {}

// FUNCTION: SpinTires.exe 0x004c1a90 _empty_4c1a90 size=1
void empty_4c1a90() {}

// FUNCTION: SpinTires.exe 0x004c1b00 _empty_4c1b00 size=1
void empty_4c1b00() {}

// FUNCTION: SpinTires.exe 0x004c1b70 _empty_4c1b70 size=1
void empty_4c1b70() {}

// FUNCTION: SpinTires.exe 0x004c26e0 _empty_4c26e0 size=1
void empty_4c26e0() {}

// FUNCTION: SpinTires.exe 0x004c2730 _empty_4c2730 size=1
void empty_4c2730() {}

// FUNCTION: SpinTires.exe 0x004c28e0 _empty_4c28e0 size=1
void empty_4c28e0() {}

// FUNCTION: SpinTires.exe 0x004c2900 _empty_4c2900 size=1
void empty_4c2900() {}

// FUNCTION: SpinTires.exe 0x004c2920 _empty_4c2920 size=1
void empty_4c2920() {}

// FUNCTION: SpinTires.exe 0x004c2940 _empty_4c2940 size=1
void empty_4c2940() {}

// FUNCTION: SpinTires.exe 0x004c2a50 _empty_4c2a50 size=1
void empty_4c2a50() {}

// FUNCTION: SpinTires.exe 0x004c2bb0 _empty_4c2bb0 size=1
void empty_4c2bb0() {}

// FUNCTION: SpinTires.exe 0x004c5270 _empty_4c5270 size=1
void empty_4c5270() {}

// FUNCTION: SpinTires.exe 0x004c52d0 _empty_4c52d0 size=1
void empty_4c52d0() {}

// FUNCTION: SpinTires.exe 0x004c5ef0 _empty_4c5ef0 size=1
void empty_4c5ef0() {}

// FUNCTION: SpinTires.exe 0x004c5f00 _empty_4c5f00 size=1
void empty_4c5f00() {}

// FUNCTION: SpinTires.exe 0x004c5f70 _empty_4c5f70 size=1
void empty_4c5f70() {}

// FUNCTION: SpinTires.exe 0x004c5f80 _empty_4c5f80 size=1
void empty_4c5f80() {}

// FUNCTION: SpinTires.exe 0x004c5f90 _empty_4c5f90 size=1
void empty_4c5f90() {}

// FUNCTION: SpinTires.exe 0x004c6aa0 _empty_4c6aa0 size=1
void empty_4c6aa0() {}

// FUNCTION: SpinTires.exe 0x004c6bb0 _empty_4c6bb0 size=1
void empty_4c6bb0() {}

// FUNCTION: SpinTires.exe 0x004c6bd0 _empty_4c6bd0 size=1
void empty_4c6bd0() {}

// FUNCTION: SpinTires.exe 0x004c6c40 _empty_4c6c40 size=1
void empty_4c6c40() {}

// FUNCTION: SpinTires.exe 0x004c6c50 _empty_4c6c50 size=1
void empty_4c6c50() {}

// FUNCTION: SpinTires.exe 0x004c6ca0 _empty_4c6ca0 size=1
void empty_4c6ca0() {}

// FUNCTION: SpinTires.exe 0x004c70f0 _empty_4c70f0 size=1
void empty_4c70f0() {}

// FUNCTION: SpinTires.exe 0x004c7100 _empty_4c7100 size=1
void empty_4c7100() {}

// FUNCTION: SpinTires.exe 0x004c7ec0 _empty_4c7ec0 size=1
void empty_4c7ec0() {}

// FUNCTION: SpinTires.exe 0x004c89d0 _empty_4c89d0 size=1
void empty_4c89d0() {}

// FUNCTION: SpinTires.exe 0x004c8ce0 _empty_4c8ce0 size=1
void empty_4c8ce0() {}

// FUNCTION: SpinTires.exe 0x004c90d0 _empty_4c90d0 size=1
void empty_4c90d0() {}

// FUNCTION: SpinTires.exe 0x004c93a0 _empty_4c93a0 size=1
void empty_4c93a0() {}

// FUNCTION: SpinTires.exe 0x004c9d80 _empty_4c9d80 size=1
void empty_4c9d80() {}

// FUNCTION: SpinTires.exe 0x004cabe0 _empty_4cabe0 size=1
void empty_4cabe0() {}

// FUNCTION: SpinTires.exe 0x004cacc0 _empty_4cacc0 size=1
void empty_4cacc0() {}

// FUNCTION: SpinTires.exe 0x004cb160 _empty_4cb160 size=1
void empty_4cb160() {}

// FUNCTION: SpinTires.exe 0x004cb180 _empty_4cb180 size=1
void empty_4cb180() {}

// FUNCTION: SpinTires.exe 0x004cb3b0 _empty_4cb3b0 size=1
void empty_4cb3b0() {}

// FUNCTION: SpinTires.exe 0x004cb410 _empty_4cb410 size=1
void empty_4cb410() {}

// FUNCTION: SpinTires.exe 0x004cb660 _empty_4cb660 size=1
void empty_4cb660() {}

// FUNCTION: SpinTires.exe 0x004cb680 _empty_4cb680 size=1
void empty_4cb680() {}

// FUNCTION: SpinTires.exe 0x004cb6c0 _empty_4cb6c0 size=1
void empty_4cb6c0() {}

// FUNCTION: SpinTires.exe 0x004cd0e0 _empty_4cd0e0 size=1
void empty_4cd0e0() {}

// FUNCTION: SpinTires.exe 0x004cd970 _empty_4cd970 size=1
void empty_4cd970() {}

// FUNCTION: SpinTires.exe 0x004cdbb0 _empty_4cdbb0 size=1
void empty_4cdbb0() {}

// FUNCTION: SpinTires.exe 0x004cdbc0 _empty_4cdbc0 size=1
void empty_4cdbc0() {}

// FUNCTION: SpinTires.exe 0x004cdc80 _empty_4cdc80 size=1
void empty_4cdc80() {}

// FUNCTION: SpinTires.exe 0x004cdc90 _empty_4cdc90 size=1
void empty_4cdc90() {}

// FUNCTION: SpinTires.exe 0x004cdca0 _empty_4cdca0 size=1
void empty_4cdca0() {}

// FUNCTION: SpinTires.exe 0x004cdcd0 _empty_4cdcd0 size=1
void empty_4cdcd0() {}

// FUNCTION: SpinTires.exe 0x004cdd30 _empty_4cdd30 size=1
void empty_4cdd30() {}

// FUNCTION: SpinTires.exe 0x004cdd50 _empty_4cdd50 size=1
void empty_4cdd50() {}

// FUNCTION: SpinTires.exe 0x004cdd60 _empty_4cdd60 size=1
void empty_4cdd60() {}

// FUNCTION: SpinTires.exe 0x004cdd70 _empty_4cdd70 size=1
void empty_4cdd70() {}

// FUNCTION: SpinTires.exe 0x004cdda0 _empty_4cdda0 size=1
void empty_4cdda0() {}

// FUNCTION: SpinTires.exe 0x004cde90 _empty_4cde90 size=1
void empty_4cde90() {}

// FUNCTION: SpinTires.exe 0x004cdf20 _empty_4cdf20 size=1
void empty_4cdf20() {}

// FUNCTION: SpinTires.exe 0x004ce090 _empty_4ce090 size=1
void empty_4ce090() {}

// FUNCTION: SpinTires.exe 0x004ce100 _empty_4ce100 size=1
void empty_4ce100() {}

// FUNCTION: SpinTires.exe 0x004ce120 _empty_4ce120 size=1
void empty_4ce120() {}

// FUNCTION: SpinTires.exe 0x004ce180 _empty_4ce180 size=1
void empty_4ce180() {}

// FUNCTION: SpinTires.exe 0x004ce200 _empty_4ce200 size=1
void empty_4ce200() {}

// FUNCTION: SpinTires.exe 0x004ce2a0 _empty_4ce2a0 size=1
void empty_4ce2a0() {}

// FUNCTION: SpinTires.exe 0x004ce3e0 _empty_4ce3e0 size=1
void empty_4ce3e0() {}

// FUNCTION: SpinTires.exe 0x004ce5d0 _empty_4ce5d0 size=1
void empty_4ce5d0() {}

// FUNCTION: SpinTires.exe 0x004ce7a0 _empty_4ce7a0 size=1
void empty_4ce7a0() {}

// FUNCTION: SpinTires.exe 0x004ce970 _empty_4ce970 size=1
void empty_4ce970() {}

// FUNCTION: SpinTires.exe 0x004ce9e0 _empty_4ce9e0 size=1
void empty_4ce9e0() {}

// FUNCTION: SpinTires.exe 0x004cea00 _empty_4cea00 size=1
void empty_4cea00() {}

// FUNCTION: SpinTires.exe 0x004ceab0 _empty_4ceab0 size=1
void empty_4ceab0() {}

// FUNCTION: SpinTires.exe 0x004cead0 _empty_4cead0 size=1
void empty_4cead0() {}

// FUNCTION: SpinTires.exe 0x004cf2f0 _empty_4cf2f0 size=1
void empty_4cf2f0() {}

// FUNCTION: SpinTires.exe 0x004cf320 _empty_4cf320 size=1
void empty_4cf320() {}

// FUNCTION: SpinTires.exe 0x004cfc00 _empty_4cfc00 size=1
void empty_4cfc00() {}

// FUNCTION: SpinTires.exe 0x004cfc30 _empty_4cfc30 size=1
void empty_4cfc30() {}

// FUNCTION: SpinTires.exe 0x004cff70 _empty_4cff70 size=1
void empty_4cff70() {}

// FUNCTION: SpinTires.exe 0x004d17b0 _empty_4d17b0 size=1
void empty_4d17b0() {}

// FUNCTION: SpinTires.exe 0x004d1a70 _empty_4d1a70 size=1
void empty_4d1a70() {}

// FUNCTION: SpinTires.exe 0x004d1ab0 _empty_4d1ab0 size=1
void empty_4d1ab0() {}

// FUNCTION: SpinTires.exe 0x004d1ef0 _empty_4d1ef0 size=1
void empty_4d1ef0() {}

// FUNCTION: SpinTires.exe 0x004d1f20 _empty_4d1f20 size=1
void empty_4d1f20() {}

// FUNCTION: SpinTires.exe 0x004d2200 _empty_4d2200 size=1
void empty_4d2200() {}

// FUNCTION: SpinTires.exe 0x004d2400 _empty_4d2400 size=1
void empty_4d2400() {}

// FUNCTION: SpinTires.exe 0x004d2570 _empty_4d2570 size=1
void empty_4d2570() {}

// FUNCTION: SpinTires.exe 0x004d28c0 _empty_4d28c0 size=1
void empty_4d28c0() {}

// FUNCTION: SpinTires.exe 0x004d2960 _empty_4d2960 size=1
void empty_4d2960() {}

// FUNCTION: SpinTires.exe 0x004d3580 _empty_4d3580 size=1
void empty_4d3580() {}

// FUNCTION: SpinTires.exe 0x004d3590 _empty_4d3590 size=1
void empty_4d3590() {}

// FUNCTION: SpinTires.exe 0x004d35e0 _empty_4d35e0 size=1
void empty_4d35e0() {}

// FUNCTION: SpinTires.exe 0x004d5040 _empty_4d5040 size=1
void empty_4d5040() {}

// FUNCTION: SpinTires.exe 0x004d50d0 _empty_4d50d0 size=1
void empty_4d50d0() {}

// FUNCTION: SpinTires.exe 0x004d51e0 _empty_4d51e0 size=1
void empty_4d51e0() {}

// FUNCTION: SpinTires.exe 0x004d5250 _empty_4d5250 size=1
void empty_4d5250() {}

// FUNCTION: SpinTires.exe 0x004d5260 _empty_4d5260 size=1
void empty_4d5260() {}

// FUNCTION: SpinTires.exe 0x004d52f0 _empty_4d52f0 size=1
void empty_4d52f0() {}

// FUNCTION: SpinTires.exe 0x004d5400 _empty_4d5400 size=1
void empty_4d5400() {}

// FUNCTION: SpinTires.exe 0x004d5460 _empty_4d5460 size=1
void empty_4d5460() {}

// FUNCTION: SpinTires.exe 0x004d5500 _empty_4d5500 size=1
void empty_4d5500() {}

// FUNCTION: SpinTires.exe 0x004d5640 _empty_4d5640 size=1
void empty_4d5640() {}

// FUNCTION: SpinTires.exe 0x004d56c0 _empty_4d56c0 size=1
void empty_4d56c0() {}

// FUNCTION: SpinTires.exe 0x004d5830 _empty_4d5830 size=1
void empty_4d5830() {}

// FUNCTION: SpinTires.exe 0x004d5920 _empty_4d5920 size=1
void empty_4d5920() {}

// FUNCTION: SpinTires.exe 0x004d59a0 _empty_4d59a0 size=1
void empty_4d59a0() {}

// FUNCTION: SpinTires.exe 0x004d59f0 _empty_4d59f0 size=1
void empty_4d59f0() {}

// FUNCTION: SpinTires.exe 0x004d5b60 _empty_4d5b60 size=1
void empty_4d5b60() {}

// FUNCTION: SpinTires.exe 0x004d5cc0 _empty_4d5cc0 size=1
void empty_4d5cc0() {}

// FUNCTION: SpinTires.exe 0x004d6120 _empty_4d6120 size=1
void empty_4d6120() {}

// FUNCTION: SpinTires.exe 0x004d6870 _empty_4d6870 size=1
void empty_4d6870() {}

// FUNCTION: SpinTires.exe 0x004d6a60 _empty_4d6a60 size=1
void empty_4d6a60() {}

// FUNCTION: SpinTires.exe 0x004d6f30 _empty_4d6f30 size=1
void empty_4d6f30() {}

// FUNCTION: SpinTires.exe 0x004d7270 _empty_4d7270 size=1
void empty_4d7270() {}

// FUNCTION: SpinTires.exe 0x004d7280 _empty_4d7280 size=1
void empty_4d7280() {}

// FUNCTION: SpinTires.exe 0x004d7290 _empty_4d7290 size=1
void empty_4d7290() {}

// FUNCTION: SpinTires.exe 0x004d87c0 _empty_4d87c0 size=1
void empty_4d87c0() {}

// FUNCTION: SpinTires.exe 0x004d87e0 _empty_4d87e0 size=1
void empty_4d87e0() {}

// FUNCTION: SpinTires.exe 0x004d8a50 _empty_4d8a50 size=1
void empty_4d8a50() {}

// FUNCTION: SpinTires.exe 0x004d8a60 _empty_4d8a60 size=1
void empty_4d8a60() {}

// FUNCTION: SpinTires.exe 0x004d8e00 _empty_4d8e00 size=1
void empty_4d8e00() {}

// FUNCTION: SpinTires.exe 0x004d8fe0 _empty_4d8fe0 size=1
void empty_4d8fe0() {}

// FUNCTION: SpinTires.exe 0x004d91c0 _empty_4d91c0 size=1
void empty_4d91c0() {}

// FUNCTION: SpinTires.exe 0x004d93a0 _empty_4d93a0 size=1
void empty_4d93a0() {}

// FUNCTION: SpinTires.exe 0x004d9580 _empty_4d9580 size=1
void empty_4d9580() {}

// FUNCTION: SpinTires.exe 0x004d96d0 _empty_4d96d0 size=1
void empty_4d96d0() {}

// FUNCTION: SpinTires.exe 0x004d9740 _empty_4d9740 size=1
void empty_4d9740() {}

// FUNCTION: SpinTires.exe 0x004d9890 _empty_4d9890 size=1
void empty_4d9890() {}

// FUNCTION: SpinTires.exe 0x004d9900 _empty_4d9900 size=1
void empty_4d9900() {}

// FUNCTION: SpinTires.exe 0x004d9ac0 _empty_4d9ac0 size=1
void empty_4d9ac0() {}

// FUNCTION: SpinTires.exe 0x004d9c80 _empty_4d9c80 size=1
void empty_4d9c80() {}

// FUNCTION: SpinTires.exe 0x004d9f50 _empty_4d9f50 size=1
void empty_4d9f50() {}

// FUNCTION: SpinTires.exe 0x004da340 _empty_4da340 size=1
void empty_4da340() {}

// FUNCTION: SpinTires.exe 0x004da360 _empty_4da360 size=1
void empty_4da360() {}

// FUNCTION: SpinTires.exe 0x004da900 _empty_4da900 size=1
void empty_4da900() {}

// FUNCTION: SpinTires.exe 0x004dbd90 _empty_4dbd90 size=1
void empty_4dbd90() {}

// FUNCTION: SpinTires.exe 0x004dc940 _empty_4dc940 size=1
void empty_4dc940() {}

// FUNCTION: SpinTires.exe 0x004dcc00 _empty_4dcc00 size=1
void empty_4dcc00() {}

// FUNCTION: SpinTires.exe 0x004dd160 _empty_4dd160 size=1
void empty_4dd160() {}

// FUNCTION: SpinTires.exe 0x004df410 _empty_4df410 size=1
void empty_4df410() {}

// FUNCTION: SpinTires.exe 0x004df420 _empty_4df420 size=1
void empty_4df420() {}

// FUNCTION: SpinTires.exe 0x004df4b0 _empty_4df4b0 size=1
void empty_4df4b0() {}

// FUNCTION: SpinTires.exe 0x004df4c0 _empty_4df4c0 size=1
void empty_4df4c0() {}

// FUNCTION: SpinTires.exe 0x004df4d0 _empty_4df4d0 size=1
void empty_4df4d0() {}

// FUNCTION: SpinTires.exe 0x004df6b0 _empty_4df6b0 size=1
void empty_4df6b0() {}

// FUNCTION: SpinTires.exe 0x004df7d0 _empty_4df7d0 size=1
void empty_4df7d0() {}

// FUNCTION: SpinTires.exe 0x004df910 _empty_4df910 size=1
void empty_4df910() {}

// FUNCTION: SpinTires.exe 0x004dfa40 _empty_4dfa40 size=1
void empty_4dfa40() {}

// FUNCTION: SpinTires.exe 0x004dfaa0 _empty_4dfaa0 size=1
void empty_4dfaa0() {}

// FUNCTION: SpinTires.exe 0x004dfb40 _empty_4dfb40 size=1
void empty_4dfb40() {}

// FUNCTION: SpinTires.exe 0x004dfc60 _empty_4dfc60 size=1
void empty_4dfc60() {}

// FUNCTION: SpinTires.exe 0x004dfd80 _empty_4dfd80 size=1
void empty_4dfd80() {}

// FUNCTION: SpinTires.exe 0x004dfde0 _empty_4dfde0 size=1
void empty_4dfde0() {}

// FUNCTION: SpinTires.exe 0x004dfe70 _empty_4dfe70 size=1
void empty_4dfe70() {}

// FUNCTION: SpinTires.exe 0x004dff60 _empty_4dff60 size=1
void empty_4dff60() {}

// ---------------------------------------------------------------------------
// Second-pass wall inventory (remaining unclaimed VAs in 0x004c..0x004d).
//
//   * 36 x 7B `push ecx; mov al,[esp+3]; pop ecx; ret` (0x004c26f0,
//     0x004c2740, ... 0x004d6710): store-less-spill backend artifact,
//     documented in decomp/src/exe/exe_b.cpp (71 x 7B family); not re-litigated.
//   * 14 x 80B + 7 x 76B `operator new[]` overflow guards (e.g. 0x004c1820,
//     0x004c18c0, 0x004d5410): __fastcall ECX input, but the throw arm
//     constructs std::exception via IAT 0xbeb5b4 and calls _CxxThrowException
//     (0x00bc21ea) with pinned throw-info 0x00c6eb98 and vtable 0x00c4f728;
//     FP/frame/EH convention + unverifiable exception-layout wall.
//   * ~85 x 85B EH4 throw helpers (`call 0x00bc21ea`) and 29 x 61B/59B
//     `mov %fs:0, %eax` scope prologues: FP/frame/EH convention wall,
//     documented in exe_c.cpp / exe_k.cpp.
//   * 0x004c6690 (263B, __fastcall float4 -> packed RGBA byte word):
//     LTCG-inlined __ftol2 FP convention wall. Target converts each channel
//     with inline `fnstcw [esp]; movzx eax,word [esp]; or eax,0xc00;
//     mov [esp+4],eax; fldcw [esp+4]; fistpll [esp+4]; mov edx,[esp+4];
//     fldcw [esp]`, and keeps only 12B of stack with no callee-saved pushes;
//     single-TU cl.exe emits `call __ftol2` (first differing instruction at
//     offset 0x2a) plus `push ecx; push esi; push edi` prologue.
//   * Remaining clusters (54 x 7B `mov [eax],0; ret`, 50 x 44B, 50 x 30B,
//     30 x 46B, 30 x 3B `mov [eax],eax; ret`, 30 x 32B, 29 x 32B,
//     23 x 46B, 19 x 4B, 17 x 30B/53B, 16 x 37B, 15..13 x 31..37B shims,
//     10 x 26B, 9 x 9B, 8 x 26B): EAX/ESI/EDI-input LTCG conventions and
//     thunks into LTCG custom-register callees (0x004c2da0, 0x004c2750,
//     0x004c1f40, ...), out of scope for single-TU standard C++ ABIs.
//
// Wave 28 exact-twin harvest (size-bucket candidates, all rejected):
//   * LTCG custom-reg EAX `this`/ptr live-in (first instruction reads EAX,
//     which no standard C++ ABI supplies): 0x004c0190 (9B `mov [eax],%ecx`),
//     0x004c5370 (8B `push eax; call operator_delete`),
//     0x004d87d0 (7B `mov [eax],%ecx`), 0x004ccf20 / 0x004ccf40 /
//     0x004ccf60 (7B `mov [eax],0; ret`), 0x004cd450 (12B `mov eax,esi;
//     call 0x004cd560`), 0x004dd6f0 (9B `mov edi,eax; push -1; call
//     0x004dedc0`).
//   * LTCG custom-reg EDI/ESI live-in: 0x004ccab0, 0x004ccb10, 0x004d2b30
//     (23B `mov eax,[edi]; ... cmp [esi]` + `_invalid_parameter_noinfo`).
//   * Not standalone functions in analysis/SpinTires.exe/functions.tsv
//     (ICF jump thunk / mid-function split fragments): 0x004c1c50 (5B
//     `jmp 0x004c1e90`), 0x004cf300 (20B EAX/EDX copy loop).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// === WAVE 31 TWIN HARVEST (exe_g) ===
// Standalone SpinTires.exe functions in 0x004c..0x004d whose instruction
// streams are twins of already-MATCHed templates elsewhere in the image.
// Every DIR32/REL32 is pinned from the target instruction stream.
// ---------------------------------------------------------------------------

extern "C" unsigned long g_TlsIdx_00CBA834; // SpinTires.exe 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

namespace w31g {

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

struct TlsVtbl4 { void* m_pad0; u8* (__stdcall *slot1)(u32 p); };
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

} // namespace w31g


// FUNCTION: SpinTires.exe 0x004c3590 _FUN_004c3590 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004c3590(void* p) { w31g::NotifyTls28(p); }


// FUNCTION: SpinTires.exe 0x004c3620 _FUN_004c3620 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004c3620(void* p) { w31g::NotifyTls28(p); }


// FUNCTION: SpinTires.exe 0x004c36a0 _FUN_004c36a0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004c36a0(void* p) { w31g::NotifyTls28(p); }


// FUNCTION: SpinTires.exe 0x004c6d70 _FUN_004c6d70 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004c6d70(void* p) { w31g::NotifyTls28(p); }


// FUNCTION: SpinTires.exe 0x004c6e80 _FUN_004c6e80 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004c6e80(void* p) { w31g::NotifyTls28(p); }


// FUNCTION: SpinTires.exe 0x004c6d40 _FUN_004c6d40 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004c6d40(u32 p) { w31g::SetTls28(p); }


namespace w31g {
struct InitTgt_00ad7ac0 { void Call(void* p); };
struct InitTgt_00bb3800 { void Call(void* p); };
struct InitTgt_00bb5470 { void Call(void* p); };
struct InitTgt_00ad48d0 { void Call(void* p); };
}
// FUNCTION: SpinTires.exe 0x004c6850 ?Init@CtorStdG_004c6850@w31g@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 ?Call@InitTgt_00ad7ac0@w31g@@QAEXPAX@Z
// RELOC: 0x12 REL32 _FUN_00593f9a
namespace w31g { struct CtorStdG_004c6850 { void* Init(u32 flags); };
void* CtorStdG_004c6850::Init(u32 flags) {
    ((InitTgt_00ad7ac0*)this)->Call(this);
    if (flags & 1) { ::operator delete(this); }
    return this;
} }


extern "C" void __cdecl FUN_00bb3800(void* p);
// FUNCTION: SpinTires.exe 0x004d0490 ?Init@CtorStdG_004d0490@w31g@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 ?Call@InitTgt_00bb3800@w31g@@QAEXPAX@Z
// RELOC: 0x12 REL32 _FUN_00593f9a
namespace w31g { struct CtorStdG_004d0490 { void* Init(u32 flags); };
void* CtorStdG_004d0490::Init(u32 flags) {
    ((InitTgt_00bb3800*)this)->Call(this);
    if (flags & 1) { ::operator delete(this); }
    return this;
} }


extern "C" void __cdecl FUN_00bb5470(void* p);
// FUNCTION: SpinTires.exe 0x004d0500 ?Init@CtorStdG_004d0500@w31g@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 ?Call@InitTgt_00bb5470@w31g@@QAEXPAX@Z
// RELOC: 0x12 REL32 _FUN_00593f9a
namespace w31g { struct CtorStdG_004d0500 { void* Init(u32 flags); };
void* CtorStdG_004d0500::Init(u32 flags) {
    ((InitTgt_00bb5470*)this)->Call(this);
    if (flags & 1) { ::operator delete(this); }
    return this;
} }


extern "C" void __cdecl FUN_00ad48d0(void* p);
// FUNCTION: SpinTires.exe 0x004d7250 ?Init@CtorStdG_004d7250@w31g@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 ?Call@InitTgt_00ad48d0@w31g@@QAEXPAX@Z
// RELOC: 0x12 REL32 _FUN_00593f9a
namespace w31g { struct CtorStdG_004d7250 { void* Init(u32 flags); };
void* CtorStdG_004d7250::Init(u32 flags) {
    ((InitTgt_00ad48d0*)this)->Call(this);
    if (flags & 1) { ::operator delete(this); }
    return this;
} }


extern "C" void __fastcall FUN_004d05f0(void*);
// FUNCTION: SpinTires.exe 0x004d05d0 ?Init@CtorFastG_004d05d0@w31g@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_004d05f0@4
// RELOC: 0x11 REL32 _FUN_00593f9a
namespace w31g { struct CtorFastG_004d05d0 { void* Init(u32 flags); };
void* CtorFastG_004d05d0::Init(u32 flags) {
    FUN_004d05f0(this);
    if (flags & 1) { ::operator delete(this); }
    return this;
} }


namespace w31g { struct Callee_00767290 { void Call(); }; }
// FUNCTION: SpinTires.exe 0x004c70a0 ?Construct@FlagCtorG_004c70a0@w31g@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 ?Call@Callee_00767290@w31g@@QAEXXZ
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
namespace w31g { struct FlagCtorG_004c70a0 { void* Construct(bool freeBlock); };
void* FlagCtorG_004c70a0::Construct(bool freeBlock) {
    ((Callee_00767290*)this)->Call();
    if (freeBlock & 1) { FreeTlsFlag28(this); }
    return this;
} }







extern "C" void __cdecl FUN_004c1f40(void* self);
// FUNCTION: SpinTires.exe 0x004c1cc0 @FUN_004c1cc0@4 size=8
// RELOC: 0x2 REL32 _FUN_004c1f40
extern "C" void __fastcall FUN_004c1cc0(void* self) { FUN_004c1f40(self); }


extern "C" void __cdecl FUN_004c8e80(void* self);
// FUNCTION: SpinTires.exe 0x004c7a50 @FUN_004c7a50@4 size=8
// RELOC: 0x2 REL32 _FUN_004c8e80
extern "C" void __fastcall FUN_004c7a50(void* self) { FUN_004c8e80(self); }


extern "C" void __cdecl FUN_004c9130(void* self);
// FUNCTION: SpinTires.exe 0x004c7bc0 @FUN_004c7bc0@4 size=8
// RELOC: 0x2 REL32 _FUN_004c9130
extern "C" void __fastcall FUN_004c7bc0(void* self) { FUN_004c9130(self); }


extern "C" void __cdecl FUN_004d2010(void* self);
// FUNCTION: SpinTires.exe 0x004d0db0 @FUN_004d0db0@4 size=8
// RELOC: 0x2 REL32 _FUN_004d2010
extern "C" void __fastcall FUN_004d0db0(void* self) { FUN_004d2010(self); }


extern "C" void __cdecl FUN_004500c0(void* self);
// FUNCTION: SpinTires.exe 0x004d56d0 @FUN_004d56d0@4 size=8
// RELOC: 0x2 REL32 _FUN_004500c0
extern "C" void __fastcall FUN_004d56d0(void* self) { FUN_004500c0(self); }


extern "C" void* __cdecl FUN_0043ea30();
// FUNCTION: SpinTires.exe 0x004c7150 _FUN_004c7150 size=15
// RELOC: 0x1 REL32 _FUN_0043ea30
extern "C" bool __cdecl FUN_004c7150() { return *(void**)FUN_0043ea30() != 0; }


extern "C" void* __cdecl FUN_0043ea40();
// FUNCTION: SpinTires.exe 0x004c7420 _FUN_004c7420 size=15
// RELOC: 0x1 REL32 _FUN_0043ea40
extern "C" bool __cdecl FUN_004c7420() { return *(void**)FUN_0043ea40() != 0; }


extern "C" void* __cdecl FUN_0043ea50();
// FUNCTION: SpinTires.exe 0x004c74c0 _FUN_004c74c0 size=15
// RELOC: 0x1 REL32 _FUN_0043ea50
extern "C" bool __cdecl FUN_004c74c0() { return *(void**)FUN_0043ea50() != 0; }


extern "C" void* __fastcall FUN_004cd120(void* self);
// FUNCTION: SpinTires.exe 0x004cca60 @FUN_004cca60@4 size=12
// RELOC: 0x4 REL32 @FUN_004cd120@4
extern "C" void* __fastcall FUN_004cca60(void* self) { FUN_004cd120(self); return self; }


extern "C" void* __fastcall FUN_004cd300(void* self);
// FUNCTION: SpinTires.exe 0x004ccc30 @FUN_004ccc30@4 size=12
// RELOC: 0x4 REL32 @FUN_004cd300@4
extern "C" void* __fastcall FUN_004ccc30(void* self) { FUN_004cd300(self); return self; }


extern "C" void* __fastcall FUN_004d4d00(void* self);
// FUNCTION: SpinTires.exe 0x004d49d0 @FUN_004d49d0@4 size=12
// RELOC: 0x4 REL32 @FUN_004d4d00@4
extern "C" void* __fastcall FUN_004d49d0(void* self) { FUN_004d4d00(self); return self; }


extern "C" void* __fastcall FUN_004def20(void* self);
// FUNCTION: SpinTires.exe 0x004de8e0 @FUN_004de8e0@4 size=12
// RELOC: 0x4 REL32 @FUN_004def20@4
extern "C" void* __fastcall FUN_004de8e0(void* self) { FUN_004def20(self); return self; }


namespace w31g { struct Callee_004df0f0 { void Call(); }; }
// FUNCTION: SpinTires.exe 0x004dea60 @FUN_004dea60@4 size=12
// RELOC: 0x4 REL32 ?Call@Callee_004df0f0@w31g@@QAEXXZ
extern "C" void* __fastcall FUN_004dea60(void* self) {
    ((w31g::Callee_004df0f0*)self)->Call();
    return self;
}


extern "C" void* __fastcall FUN_004decd0(void* self);
// FUNCTION: SpinTires.exe 0x004de700 @FUN_004de700@4 size=12
// RELOC: 0x4 REL32 @FUN_004decd0@4
extern "C" void* __fastcall FUN_004de700(void* self) { FUN_004decd0(self); return self; }


extern "C" int __fastcall FUN_004ce0a0(int);
// FUNCTION: SpinTires.exe 0x004cd0d0 _FUN_004cd0d0 size=10
// RELOC: 0x6 REL32 @FUN_004ce0a0@4
extern "C" int __cdecl FUN_004cd0d0() { return FUN_004ce0a0(1); }


extern "C" int __fastcall FUN_004d5650(int);
// FUNCTION: SpinTires.exe 0x004d4c60 _FUN_004d4c60 size=10
// RELOC: 0x6 REL32 @FUN_004d5650@4
extern "C" int __cdecl FUN_004d4c60() { return FUN_004d5650(1); }

// Wave 31 twin-harvest skips (0x004c..0x004d):
//   0x004c1c50 (5B, thunk_FUN_004c1e90), 0x004c1d30 (5B, thunk_FUN_004c1ff0),
//   0x004c70e0 (5B, thunk_FUN_00767290), 0x004cbba0 (5B, thunk_FUN_004ccd60),
//   0x004cbbe0 (5B, thunk_FUN_004cce40): inline/call-set wall (/OPT:ICF jump
//   thunks, no standalone body; 0x004c1c50 already noted in Wave 28). First
//   differing instruction against template 0x0042bda0 (`jmp _FUN_0042d520`):
//   `jmp rel32` to the sibling callee at 0x00.

namespace exe_g_hf {
struct CombineHF0 {};
struct CombineHF1 {};
} // namespace exe_g_hf

// FUNCTION: SpinTires.exe 0x004c4120 ?collideSpheres@?$HkHeightFieldCollideSpheres@UCombineHF0@exe_g_hf@@USqrtCallPolicy@hk_hf@@@hk_hf@@QBEXABUHkCollideSpheresInput@2@PAUHkVec4@2@@Z size=1428
// RELOC: 0x37 DIR32 __real@7f7fffee
// RELOC: 0x345 DIR32 __real@3ff0000000000000
// RELOC: 0x395 DIR32 __real@3ff0000000000000
// RELOC: 0x431 DIR32 __real@0000000000000000
// RELOC: 0x466 DIR32 _g_HkZero_becf90
// RELOC: 0x471 REL32 _FUN_00404520
// RELOC: 0x537 DIR32 __real@0000000000000000
template void hk_hf::HkHeightFieldCollideSpheres<exe_g_hf::CombineHF0, hk_hf::SqrtCallPolicy>::collideSpheres(const hk_hf::HkCollideSpheresInput&, hk_hf::HkVec4*) const;

// Wave 40 big-twin survey: 0x004c4aa0 (1428 B, standalone, callee 0x00404520)
// is byte-identical to 0x004c4120 except the REL32 call displacement (0x471
// -> _FUN_00404520), but the owning template 0x0070e2d0 currently reaches only
// 94.9% MATCH (and 0x004c4120 93.8%), so 0x004c4aa0 is left unannotated rather
// than left worse than found. Wall class: FP/frame convention; first differing
// instruction at 0x06 compiled `subl $0x94,%esp` vs target `subl $0xc4,%esp`
// (0x30-byte scratch-frame deficit, shifting every [esp+...] operand by 0x20).

// ===========================================================================
// Wave 39 exact-twin harvest: overflow-checked vector allocators
// (exe_w38::AllocChecked<Stride, Tag>::Alloc from exe/exe_w38_misc.h).
// ===========================================================================
#include "exe/exe_w38_misc.h"

// FUNCTION: SpinTires.exe 0x004c1820 ?Alloc@?$AllocChecked@$03$0EFB@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1105>;
// FUNCTION: SpinTires.exe 0x004c18c0 ?Alloc@?$AllocChecked@$0JA@$0EFC@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<144, 1106>;
// FUNCTION: SpinTires.exe 0x004c1940 ?Alloc@?$AllocChecked@$0FE@$0EFD@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<84, 1107>;
// FUNCTION: SpinTires.exe 0x004c19b0 ?Alloc@?$AllocChecked@$0OI@$0EFE@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<232, 1108>;
// FUNCTION: SpinTires.exe 0x004c1a30 ?Alloc@?$AllocChecked@$03$0EFF@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1109>;
// FUNCTION: SpinTires.exe 0x004c1aa0 ?Alloc@?$AllocChecked@$03$0EFG@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1110>;
// FUNCTION: SpinTires.exe 0x004c1b10 ?Alloc@?$AllocChecked@$03$0EFH@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1111>;
// FUNCTION: SpinTires.exe 0x004c1b80 ?Alloc@?$AllocChecked@$03$0EFI@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1112>;
// FUNCTION: SpinTires.exe 0x004c5f10 ?Alloc@?$AllocChecked@$05$0EFJ@@exe_w38@@SIPAXI@Z size=78
template struct exe_w38::AllocChecked<6, 1113>;
// FUNCTION: SpinTires.exe 0x004cdbd0 ?Alloc@?$AllocChecked@$03$0EFK@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1114>;
// FUNCTION: SpinTires.exe 0x004cdea0 ?Alloc@?$AllocChecked@$0BA@$0EFL@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 1115>;
// FUNCTION: SpinTires.exe 0x004cdf30 ?Alloc@?$AllocChecked@$03$0EFM@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1116>;
// FUNCTION: SpinTires.exe 0x004cdf80 ?Alloc@?$AllocChecked@$0BE@$0EFN@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<20, 1117>;
// FUNCTION: SpinTires.exe 0x004cdfe0 ?Alloc@?$AllocChecked@$03$0EFO@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1118>;
// FUNCTION: SpinTires.exe 0x004ce030 ?Alloc@?$AllocChecked@$0BM@$0EFP@@exe_w38@@SIPAXI@Z size=86
template struct exe_w38::AllocChecked<28, 1119>;
// FUNCTION: SpinTires.exe 0x004ce0a0 ?Alloc@?$AllocChecked@$0BI@$0EGA@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 1120>;
// FUNCTION: SpinTires.exe 0x004d51f0 ?Alloc@?$AllocChecked@$0BI@$0EGB@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 1121>;
// FUNCTION: SpinTires.exe 0x004d5300 ?Alloc@?$AllocChecked@$03$0EGC@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1122>;
// FUNCTION: SpinTires.exe 0x004d5410 ?Alloc@?$AllocChecked@$0FI@$0EGD@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<88, 1123>;
// FUNCTION: SpinTires.exe 0x004d5510 ?Alloc@?$AllocChecked@$0DI@$0EGE@@exe_w38@@SIPAXI@Z size=88
template struct exe_w38::AllocChecked<56, 1124>;
// FUNCTION: SpinTires.exe 0x004d5650 ?Alloc@?$AllocChecked@$0BI@$0EGF@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 1125>;
// FUNCTION: SpinTires.exe 0x004df4e0 ?Alloc@?$AllocChecked@$03$0EGG@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1126>;
// FUNCTION: SpinTires.exe 0x004df6c0 ?Alloc@?$AllocChecked@$0DM@$0EGH@@exe_w38@@SIPAXI@Z size=84
template struct exe_w38::AllocChecked<60, 1127>;
// FUNCTION: SpinTires.exe 0x004df7e0 ?Alloc@?$AllocChecked@$0DM@$0EGI@@exe_w38@@SIPAXI@Z size=84
template struct exe_w38::AllocChecked<60, 1128>;
// FUNCTION: SpinTires.exe 0x004df920 ?Alloc@?$AllocChecked@$0EM@$0EGJ@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<76, 1129>;
// FUNCTION: SpinTires.exe 0x004dfa50 ?Alloc@?$AllocChecked@$0FE@$0EGK@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<84, 1130>;
// FUNCTION: SpinTires.exe 0x004dfb50 ?Alloc@?$AllocChecked@$0M@$0EGL@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<12, 1131>;
// FUNCTION: SpinTires.exe 0x004dfc70 ?Alloc@?$AllocChecked@$0EM@$0EGM@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<76, 1132>;
// FUNCTION: SpinTires.exe 0x004dfd90 ?Alloc@?$AllocChecked@$0EM@$0EGN@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<76, 1133>;
// FUNCTION: SpinTires.exe 0x004dfe80 ?Alloc@?$AllocChecked@$03$0EGO@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1134>;
// FUNCTION: SpinTires.exe 0x004dff70 ?Alloc@?$AllocChecked@$03$0EGP@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1135>;

// Wave 39 exact-twin harvest: std::_Tree::_Buynode() instantiations
// (exe_w38::TreeBuynode from exe/exe_w38_misc.h).
// FUNCTION: SpinTires.exe 0x004cc690 ?Buynode@?$TreeBuynode@$0BE@$1?Alloc@?$AllocChecked@$0BI@$0EGA@@exe_w38@@SIPAXI@Z$0GM@@exe_w38@@SAPAU?$RbNode@$0BE@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x14, &exe_w38::AllocChecked<24, 1120>::Alloc, 108>;
// FUNCTION: SpinTires.exe 0x004d4630 ?Buynode@?$TreeBuynode@$0BE@$1?Alloc@?$AllocChecked@$0BI@$0EGF@@exe_w38@@SIPAXI@Z$0GN@@exe_w38@@SAPAU?$RbNode@$0BE@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x14, &exe_w38::AllocChecked<24, 1125>::Alloc, 109>;

// Wave 39 exact-twin harvest: TLS allocator size-stamp wrappers (34 B).
namespace eg_tls {
struct Vtable;
struct Obj {
    Vtable* m_vt;  // +0x00
    void* Set(short arg);
};
struct Vtable {
    u8 m_pad00[4];
    void* (__thiscall Obj::*m_set)(short);  // +0x04
};
DECOMP_OFFSET_ASSERT(Vtable, m_set, 0x04);
struct Context {
    u8 m_pad00[0x2c];
    Obj* m_obj;  // +0x2c
};
DECOMP_OFFSET_ASSERT(Context, m_obj, 0x2c);
}
extern "C" s32 g_EG_TlsIndex;  // 0x00cba834

// FUNCTION: SpinTires.exe 0x004c35f0 _FUN_004c35f0 size=34
// RELOC: 0x1 DIR32 _g_EG_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004c35f0() {
    eg_tls::Context* ctx = (eg_tls::Context*)TlsGetValue(g_EG_TlsIndex);
    eg_tls::Obj* obj = ctx->m_obj;
    short* dst = (short*)(obj->*obj->m_vt->m_set)(0x40);
    *(short*)((char*)dst + 4) = 0x40;
}

// FUNCTION: SpinTires.exe 0x004c3670 _FUN_004c3670 size=34
// RELOC: 0x1 DIR32 _g_EG_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004c3670() {
    eg_tls::Context* ctx = (eg_tls::Context*)TlsGetValue(g_EG_TlsIndex);
    eg_tls::Obj* obj = ctx->m_obj;
    short* dst = (short*)(obj->*obj->m_vt->m_set)(0x30);
    *(short*)((char*)dst + 4) = 0x30;
}

// FUNCTION: SpinTires.exe 0x004c6e50 _FUN_004c6e50 size=34
// RELOC: 0x1 DIR32 _g_EG_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004c6e50() {
    eg_tls::Context* ctx = (eg_tls::Context*)TlsGetValue(g_EG_TlsIndex);
    eg_tls::Obj* obj = ctx->m_obj;
    short* dst = (short*)(obj->*obj->m_vt->m_set)(0x38);
    *(short*)((char*)dst + 4) = 0x38;
}

// ===========================================================================
// Wave 40: TLS allocator sizeof-tagged allocation twin (near-match residue of
// the 0x00524f80 C2 ECX/EDX coloring wall, improved to 98.2% by hoisting
// `v` and `fn` locals; first diff at 0x0f `mov eax,[ecx]` vs target
// `mov edx,[ecx]`).
// ===========================================================================
struct EG_AllocVtbl40 {
    u8 m_pad[4];
    void* (__stdcall* m_alloc)(u32 size);
};
struct EG_AllocCtx40 { EG_AllocVtbl40* m_vtbl; };
struct EG_Tls40 { u8 m_pad[0x2c]; EG_AllocCtx40* m_alloc; };
struct EG_Block40 { u32 m_0; u16 m_size; };
DECOMP_OFFSET_ASSERT(EG_Tls40, m_alloc, 0x2c);
DECOMP_OFFSET_ASSERT(EG_AllocVtbl40, m_alloc, 0x04);
DECOMP_OFFSET_ASSERT(EG_Block40, m_size, 0x04);

// FUNCTION: SpinTires.exe 0x004c3560 _FUN_004c3560 size=37
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004c3560() {
    EG_AllocVtbl40* v = ((EG_Tls40*)TlsGetValue(g_TlsIdx_00CBA834))->m_alloc->m_vtbl;
    void* (__stdcall* fn)(u32) = v->m_alloc;
    EG_Block40* p = (EG_Block40*)fn(0x90);
    p->m_size = 0x90;
}

// 0x004c1820 / 0x004c18c0 / 0x004d5410 were documented as W28/W39-solvable
// and are now claimed.
