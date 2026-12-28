#include "exe/exe_e.h"

// ---------------------------------------------------------------------------
// Referenced globals (SpinTires.exe base 0x00400000; addresses pinned by the
// // RELOC: annotations below). These look like std::vector-like
// (first, last, end) pointer triples in .data.
// ---------------------------------------------------------------------------
extern "C" s32 g_EE_VecA_First;  // SpinTires.exe 0x00cce3e4
extern "C" s32 g_EE_VecA_Last;   // SpinTires.exe 0x00cce3e8
extern "C" s32 g_EE_VecA_End;    // SpinTires.exe 0x00cce3ec
extern "C" s32 g_EE_VecB_First;  // SpinTires.exe 0x00cce4ec
extern "C" s32 g_EE_VecB_Last;   // SpinTires.exe 0x00cce4f0
extern "C" s32 g_EE_VecB_End;    // SpinTires.exe 0x00cce4f4
extern "C" s32 g_EE_VecC_First;  // SpinTires.exe 0x00cce504
extern "C" s32 g_EE_VecC_End;    // SpinTires.exe 0x00cce50c
extern "C" s32 g_EE_VecD_First;  // SpinTires.exe 0x00cce51c
extern "C" s32 g_EE_VecD_Last;   // SpinTires.exe 0x00cce520
extern "C" s32 g_EE_VecD_End;    // SpinTires.exe 0x00cce524
extern "C" s32 g_EE_VecE_First;  // SpinTires.exe 0x00cce568
extern "C" s32 g_EE_VecE_Last;   // SpinTires.exe 0x00cce56c
extern "C" s32 g_EE_VecE_End;    // SpinTires.exe 0x00cce570

// ---------------------------------------------------------------------------
// 4-byte-element array size accessors: (last - first) >> 2.
// ---------------------------------------------------------------------------

namespace exe_e {

// FUNCTION: SpinTires.exe 0x00482260 ?Size@Arr4A@exe_e@@QBEHXZ size=10
int Arr4A::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x00482d90 ?Size@Arr4B@exe_e@@QBEHXZ size=10
int Arr4B::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x00482e40 ?Size@Arr4C@exe_e@@QBEHXZ size=10
int Arr4C::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x0048d2f0 ?Size@Arr4D@exe_e@@QBEHXZ size=10
int Arr4D::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x0048b920 ?Size@Arr4E@exe_e@@QBEHXZ size=10
int Arr4E::Size() const {
    return (m_last - m_first) >> 2;
}

// ---------------------------------------------------------------------------
// ((last - first) & ~3) != 0 on the same layout.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0048bcc0 ?IsEmpty@Arr4F@exe_e@@QBEHXZ size=15
int Arr4F::IsEmpty() const {
    return ((m_last - m_first) & 0xfffffffc) == 0;
}

// FUNCTION: SpinTires.exe 0x0049b9b0 ?IsEmpty@Arr4G@exe_e@@QBEHXZ size=15
int Arr4G::IsEmpty() const {
    return ((m_last - m_first) & 0xfffffffc) == 0;
}

// ---------------------------------------------------------------------------
// Array at +0x88: (last - first) >> 2.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00482430 ?Size@WideArr4@exe_e@@QBEHXZ size=16
int WideArr4::Size() const {
    return (m_last - m_first) >> 2;
}

// ---------------------------------------------------------------------------
// 16-byte-stride table element accessor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00487370 ?GetAt@Slot16@exe_e@@QAEPAEH@Z size=12
u8* Slot16::GetAt(int index) {
    return reinterpret_cast<u8*>(this) + (index << 4);
}

// ---------------------------------------------------------------------------
// Element-count helpers: 0 when the first pointer is null, otherwise
// (last - first) / <element size>.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00483780 ?GetCount@Elems12@exe_e@@QBEHXZ size=30
int Elems12::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 12;
}

// FUNCTION: SpinTires.exe 0x00483210 ?GetCount@Elems20@exe_e@@QBEHXZ size=31
int Elems20::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 20;
}

// FUNCTION: SpinTires.exe 0x0048c620 ?GetCount@Elems24@exe_e@@QBEHXZ size=31
int Elems24::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 24;
}

// FUNCTION: SpinTires.exe 0x0048bab0 ?GetCount@Elems28@exe_e@@QBEHXZ size=33
int Elems28::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 28;
}

// FUNCTION: SpinTires.exe 0x00482f40 ?GetCount@Elems48@exe_e@@QBEHXZ size=31
int Elems48::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 48;
}

// FUNCTION: SpinTires.exe 0x00483490 ?GetCount@Elems56A@exe_e@@QBEHXZ size=33
int Elems56A::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 56;
}

// FUNCTION: SpinTires.exe 0x0048cdf0 ?GetCount@Elems56B@exe_e@@QBEHXZ size=33
int Elems56B::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 56;
}

// FUNCTION: SpinTires.exe 0x0048c950 ?GetCount@Elems92@exe_e@@QBEHXZ size=33
int Elems92::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 92;
}

// FUNCTION: SpinTires.exe 0x0049c520 ?GetCount@Elems120@exe_e@@QBEHXZ size=33
int Elems120::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 120;
}

// FUNCTION: SpinTires.exe 0x0048cf10 ?GetCount@Elems196@exe_e@@QBEHXZ size=31
int Elems196::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 196;
}

// ---------------------------------------------------------------------------
// Intrusive-list splice helpers. The node `t` is detached from a secondary
// ring and re-linked immediately before `this` in the primary ring that
// hangs off owner->m_root; the sentinel flag (m_isnil) suppresses the
// back-link update on the head node.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0049da70 ?SpliceAlt@Node11@exe_e@@QAEXPAUOwner11@2@@Z size=76
void Node11::SpliceAlt(Owner11* owner) {
    Node11* t = m_next;
    m_next = t->m_alt;
    if (t->m_alt->m_isnil == 0) {
        t->m_alt->m_prev = this;
    }
    t->m_prev = m_prev;
    Node11* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_alt = this;
        m_prev = t;
        return;
    }
    Node11* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x0049dad0 ?SpliceNext@Node11@exe_e@@QAEXPAUOwner11@2@@Z size=80
void Node11::SpliceNext(Owner11* owner) {
    Node11* t = m_alt;
    m_alt = t->m_next;
    if (t->m_next->m_isnil == 0) {
        t->m_next->m_prev = this;
    }
    t->m_prev = m_prev;
    Node11* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_next = this;
        m_prev = t;
        return;
    }
    Node11* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x0048f620 ?SpliceAlt@Node29@exe_e@@QAEXPAUOwner29@2@@Z size=76
void Node29::SpliceAlt(Owner29* owner) {
    Node29* t = m_next;
    m_next = t->m_alt;
    if (t->m_alt->m_isnil == 0) {
        t->m_alt->m_prev = this;
    }
    t->m_prev = m_prev;
    Node29* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_alt = this;
        m_prev = t;
        return;
    }
    Node29* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x0048f680 ?SpliceNext@Node29@exe_e@@QAEXPAUOwner29@2@@Z size=80
void Node29::SpliceNext(Owner29* owner) {
    Node29* t = m_alt;
    m_alt = t->m_next;
    if (t->m_next->m_isnil == 0) {
        t->m_next->m_prev = this;
    }
    t->m_prev = m_prev;
    Node29* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_next = this;
        m_prev = t;
        return;
    }
    Node29* p = m_prev;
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

} // namespace exe_e

// ---------------------------------------------------------------------------
// Global std::vector-like size helpers over .data pointer triples.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x004810a0 _FUN_004810a0 size=15
// RELOC: 0x1 DIR32 _g_EE_VecA_Last
// RELOC: 0x7 DIR32 _g_EE_VecA_First
extern "C" int __cdecl FUN_004810a0() {
    return (g_EE_VecA_Last - g_EE_VecA_First) >> 3;
}

// FUNCTION: SpinTires.exe 0x004810b0 _FUN_004810b0 size=20
// RELOC: 0x1 DIR32 _g_EE_VecA_Last
// RELOC: 0x7 DIR32 _g_EE_VecA_First
extern "C" int __cdecl FUN_004810b0() {
    return ((g_EE_VecA_Last - g_EE_VecA_First) & 0xfffffff8) == 0;
}

// FUNCTION: SpinTires.exe 0x00481890 _FUN_00481890 size=24
// RELOC: 0x2 DIR32 _g_EE_VecA_First
// RELOC: 0xe DIR32 _g_EE_VecA_End
extern "C" int __cdecl FUN_00481890() {
    if (g_EE_VecA_First == 0) {
        return 0;
    }
    return (g_EE_VecA_End - g_EE_VecA_First) >> 3;
}

// FUNCTION: SpinTires.exe 0x0048a7e0 _FUN_0048a7e0 size=30
// RELOC: 0x2 DIR32 _g_EE_VecB_Last
// RELOC: 0x8 DIR32 _g_EE_VecB_First
extern "C" int __cdecl FUN_0048a7e0() {
    return (g_EE_VecB_Last - g_EE_VecB_First) / 80;
}

// FUNCTION: SpinTires.exe 0x0048ad30 _FUN_0048ad30 size=30
// RELOC: 0x2 DIR32 _g_EE_VecD_Last
// RELOC: 0x8 DIR32 _g_EE_VecD_First
extern "C" int __cdecl FUN_0048ad30() {
    return (g_EE_VecD_Last - g_EE_VecD_First) / 68;
}

// FUNCTION: SpinTires.exe 0x0048bcd0 _FUN_0048bcd0 size=36
// RELOC: 0x1 DIR32 _g_EE_VecB_First
// RELOC: 0xc DIR32 _g_EE_VecB_End
extern "C" int __cdecl FUN_0048bcd0() {
    if (g_EE_VecB_First == 0) {
        return 0;
    }
    return (g_EE_VecB_End - g_EE_VecB_First) / 80;
}

// FUNCTION: SpinTires.exe 0x0048bfd0 _FUN_0048bfd0 size=36
// RELOC: 0x1 DIR32 _g_EE_VecC_First
// RELOC: 0xc DIR32 _g_EE_VecC_End
extern "C" int __cdecl FUN_0048bfd0() {
    if (g_EE_VecC_First == 0) {
        return 0;
    }
    return (g_EE_VecC_End - g_EE_VecC_First) / 76;
}

// FUNCTION: SpinTires.exe 0x0048c300 _FUN_0048c300 size=36
// RELOC: 0x1 DIR32 _g_EE_VecD_First
// RELOC: 0xc DIR32 _g_EE_VecD_End
extern "C" int __cdecl FUN_0048c300() {
    if (g_EE_VecD_First == 0) {
        return 0;
    }
    return (g_EE_VecD_End - g_EE_VecD_First) / 68;
}

// FUNCTION: SpinTires.exe 0x0049b840 _FUN_0049b840 size=30
// RELOC: 0x2 DIR32 _g_EE_VecE_Last
// RELOC: 0x8 DIR32 _g_EE_VecE_First
extern "C" int __cdecl FUN_0049b840() {
    return (g_EE_VecE_Last - g_EE_VecE_First) / 40;
}

// FUNCTION: SpinTires.exe 0x0049bfb0 _FUN_0049bfb0 size=36
// RELOC: 0x1 DIR32 _g_EE_VecE_First
// RELOC: 0xc DIR32 _g_EE_VecE_End
extern "C" int __cdecl FUN_0049bfb0() {
    if (g_EE_VecE_First == 0) {
        return 0;
    }
    return (g_EE_VecE_End - g_EE_VecE_First) / 40;
}

// ---------------------------------------------------------------------------
// Empty out-of-line stubs. The target body is a lone `ret` followed by int3
// alignment padding; 94 identical bodies were folded by /OPT:ICF at link time.
// Recovered as empty functions.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x004801e0 _FUN_004801e0 size=1
extern "C" void FUN_004801e0() {}

// FUNCTION: SpinTires.exe 0x00480410 _FUN_00480410 size=1
extern "C" void FUN_00480410() {}

// FUNCTION: SpinTires.exe 0x004809f0 _FUN_004809f0 size=1
extern "C" void FUN_004809f0() {}

// FUNCTION: SpinTires.exe 0x00480a80 _FUN_00480a80 size=1
extern "C" void FUN_00480a80() {}

// FUNCTION: SpinTires.exe 0x00480af0 _FUN_00480af0 size=1
extern "C" void FUN_00480af0() {}

// FUNCTION: SpinTires.exe 0x00480b90 _FUN_00480b90 size=1
extern "C" void FUN_00480b90() {}

// FUNCTION: SpinTires.exe 0x00480c40 _FUN_00480c40 size=1
extern "C" void FUN_00480c40() {}

// FUNCTION: SpinTires.exe 0x00480d10 _FUN_00480d10 size=1
extern "C" void FUN_00480d10() {}

// FUNCTION: SpinTires.exe 0x00481350 _FUN_00481350 size=1
extern "C" void FUN_00481350() {}

// FUNCTION: SpinTires.exe 0x004814b0 _FUN_004814b0 size=1
extern "C" void FUN_004814b0() {}

// FUNCTION: SpinTires.exe 0x00481a40 _FUN_00481a40 size=1
extern "C" void FUN_00481a40() {}

// FUNCTION: SpinTires.exe 0x00481af0 _FUN_00481af0 size=1
extern "C" void FUN_00481af0() {}

// FUNCTION: SpinTires.exe 0x00481b80 _FUN_00481b80 size=1
extern "C" void FUN_00481b80() {}

// FUNCTION: SpinTires.exe 0x00481bd0 _FUN_00481bd0 size=1
extern "C" void FUN_00481bd0() {}

// FUNCTION: SpinTires.exe 0x00481cc0 _FUN_00481cc0 size=1
extern "C" void FUN_00481cc0() {}

// FUNCTION: SpinTires.exe 0x00481d80 _FUN_00481d80 size=1
extern "C" void FUN_00481d80() {}

// FUNCTION: SpinTires.exe 0x004824a0 _FUN_004824a0 size=1
extern "C" void FUN_004824a0() {}

// FUNCTION: SpinTires.exe 0x00483200 _FUN_00483200 size=1
extern "C" void FUN_00483200() {}

// FUNCTION: SpinTires.exe 0x00483480 _FUN_00483480 size=1
extern "C" void FUN_00483480() {}

// FUNCTION: SpinTires.exe 0x00483770 _FUN_00483770 size=1
extern "C" void FUN_00483770() {}

// FUNCTION: SpinTires.exe 0x00483a00 _FUN_00483a00 size=1
extern "C" void FUN_00483a00() {}

// FUNCTION: SpinTires.exe 0x00483bc0 _FUN_00483bc0 size=1
extern "C" void FUN_00483bc0() {}

// FUNCTION: SpinTires.exe 0x00484040 _FUN_00484040 size=1
extern "C" void FUN_00484040() {}

// FUNCTION: SpinTires.exe 0x00484870 _FUN_00484870 size=1
extern "C" void FUN_00484870() {}

// FUNCTION: SpinTires.exe 0x00484c00 _FUN_00484c00 size=1
extern "C" void FUN_00484c00() {}

// FUNCTION: SpinTires.exe 0x00485a40 _FUN_00485a40 size=1
extern "C" void FUN_00485a40() {}

// FUNCTION: SpinTires.exe 0x00485aa0 _FUN_00485aa0 size=1
extern "C" void FUN_00485aa0() {}

// FUNCTION: SpinTires.exe 0x00485b20 _FUN_00485b20 size=1
extern "C" void FUN_00485b20() {}

// FUNCTION: SpinTires.exe 0x00485c10 _FUN_00485c10 size=1
extern "C" void FUN_00485c10() {}

// FUNCTION: SpinTires.exe 0x00485c80 _FUN_00485c80 size=1
extern "C" void FUN_00485c80() {}

// FUNCTION: SpinTires.exe 0x00485d20 _FUN_00485d20 size=1
extern "C" void FUN_00485d20() {}

// FUNCTION: SpinTires.exe 0x00486040 _FUN_00486040 size=1
extern "C" void FUN_00486040() {}

// FUNCTION: SpinTires.exe 0x00486170 _FUN_00486170 size=1
extern "C" void FUN_00486170() {}

// FUNCTION: SpinTires.exe 0x00486230 _FUN_00486230 size=1
extern "C" void FUN_00486230() {}

// FUNCTION: SpinTires.exe 0x00486340 _FUN_00486340 size=1
extern "C" void FUN_00486340() {}

// FUNCTION: SpinTires.exe 0x00486500 _FUN_00486500 size=1
extern "C" void FUN_00486500() {}

// FUNCTION: SpinTires.exe 0x00486690 _FUN_00486690 size=1
extern "C" void FUN_00486690() {}

// FUNCTION: SpinTires.exe 0x00486730 _FUN_00486730 size=1
extern "C" void FUN_00486730() {}

// FUNCTION: SpinTires.exe 0x00486790 _FUN_00486790 size=1
extern "C" void FUN_00486790() {}

// FUNCTION: SpinTires.exe 0x004868a0 _FUN_004868a0 size=1
extern "C" void FUN_004868a0() {}

// FUNCTION: SpinTires.exe 0x004868f0 _FUN_004868f0 size=1
extern "C" void FUN_004868f0() {}

// FUNCTION: SpinTires.exe 0x00486910 _FUN_00486910 size=1
extern "C" void FUN_00486910() {}

// FUNCTION: SpinTires.exe 0x00486d90 _FUN_00486d90 size=1
extern "C" void FUN_00486d90() {}

// FUNCTION: SpinTires.exe 0x00486e40 _FUN_00486e40 size=1
extern "C" void FUN_00486e40() {}

// FUNCTION: SpinTires.exe 0x00486e60 _FUN_00486e60 size=1
extern "C" void FUN_00486e60() {}

// FUNCTION: SpinTires.exe 0x00487500 _FUN_00487500 size=1
extern "C" void FUN_00487500() {}

// FUNCTION: SpinTires.exe 0x0048bcb0 _FUN_0048bcb0 size=1
extern "C" void FUN_0048bcb0() {}

// FUNCTION: SpinTires.exe 0x0048bfc0 _FUN_0048bfc0 size=1
extern "C" void FUN_0048bfc0() {}

// FUNCTION: SpinTires.exe 0x0048c2e0 _FUN_0048c2e0 size=1
extern "C" void FUN_0048c2e0() {}

// FUNCTION: SpinTires.exe 0x0048c2f0 _FUN_0048c2f0 size=1
extern "C" void FUN_0048c2f0() {}

// FUNCTION: SpinTires.exe 0x0048c610 _FUN_0048c610 size=1
extern "C" void FUN_0048c610() {}

// FUNCTION: SpinTires.exe 0x0048c800 _FUN_0048c800 size=1
extern "C" void FUN_0048c800() {}

// FUNCTION: SpinTires.exe 0x0048cab0 _FUN_0048cab0 size=1
extern "C" void FUN_0048cab0() {}

// FUNCTION: SpinTires.exe 0x0048cd70 _FUN_0048cd70 size=1
extern "C" void FUN_0048cd70() {}

// FUNCTION: SpinTires.exe 0x0048d480 _FUN_0048d480 size=1
extern "C" void FUN_0048d480() {}

// FUNCTION: SpinTires.exe 0x0048d650 _FUN_0048d650 size=1
extern "C" void FUN_0048d650() {}

// FUNCTION: SpinTires.exe 0x0048f790 _FUN_0048f790 size=1
extern "C" void FUN_0048f790() {}

// FUNCTION: SpinTires.exe 0x00490120 _FUN_00490120 size=1
extern "C" void FUN_00490120() {}

// FUNCTION: SpinTires.exe 0x004901b0 _FUN_004901b0 size=1
extern "C" void FUN_004901b0() {}

// FUNCTION: SpinTires.exe 0x00490450 _FUN_00490450 size=1
extern "C" void FUN_00490450() {}

// FUNCTION: SpinTires.exe 0x004923d0 _FUN_004923d0 size=1
extern "C" void FUN_004923d0() {}

// FUNCTION: SpinTires.exe 0x004924c0 _FUN_004924c0 size=1
extern "C" void FUN_004924c0() {}

// FUNCTION: SpinTires.exe 0x004925a0 _FUN_004925a0 size=1
extern "C" void FUN_004925a0() {}

// FUNCTION: SpinTires.exe 0x00492680 _FUN_00492680 size=1
extern "C" void FUN_00492680() {}

// FUNCTION: SpinTires.exe 0x00492790 _FUN_00492790 size=1
extern "C" void FUN_00492790() {}

// FUNCTION: SpinTires.exe 0x004928f0 _FUN_004928f0 size=1
extern "C" void FUN_004928f0() {}

// FUNCTION: SpinTires.exe 0x00492a20 _FUN_00492a20 size=1
extern "C" void FUN_00492a20() {}

// FUNCTION: SpinTires.exe 0x00492ab0 _FUN_00492ab0 size=1
extern "C" void FUN_00492ab0() {}

// FUNCTION: SpinTires.exe 0x00492ba0 _FUN_00492ba0 size=1
extern "C" void FUN_00492ba0() {}

// FUNCTION: SpinTires.exe 0x00492c60 _FUN_00492c60 size=1
extern "C" void FUN_00492c60() {}

// FUNCTION: SpinTires.exe 0x00492f30 _FUN_00492f30 size=1
extern "C" void FUN_00492f30() {}

// FUNCTION: SpinTires.exe 0x004933a0 _FUN_004933a0 size=1
extern "C" void FUN_004933a0() {}

// FUNCTION: SpinTires.exe 0x004934c0 _FUN_004934c0 size=1
extern "C" void FUN_004934c0() {}

// FUNCTION: SpinTires.exe 0x004935d0 _FUN_004935d0 size=1
extern "C" void FUN_004935d0() {}

// FUNCTION: SpinTires.exe 0x00493a40 _FUN_00493a40 size=1
extern "C" void FUN_00493a40() {}

// FUNCTION: SpinTires.exe 0x00493ee0 _FUN_00493ee0 size=1
extern "C" void FUN_00493ee0() {}

// FUNCTION: SpinTires.exe 0x00493fa0 _FUN_00493fa0 size=1
extern "C" void FUN_00493fa0() {}

// FUNCTION: SpinTires.exe 0x004940a0 _FUN_004940a0 size=1
extern "C" void FUN_004940a0() {}

// FUNCTION: SpinTires.exe 0x00494220 _FUN_00494220 size=1
extern "C" void FUN_00494220() {}

// FUNCTION: SpinTires.exe 0x00494290 _FUN_00494290 size=1
extern "C" void FUN_00494290() {}

// FUNCTION: SpinTires.exe 0x004942e0 _FUN_004942e0 size=1
extern "C" void FUN_004942e0() {}

// FUNCTION: SpinTires.exe 0x00494350 _FUN_00494350 size=1
extern "C" void FUN_00494350() {}

// FUNCTION: SpinTires.exe 0x00495f40 _FUN_00495f40 size=1
extern "C" void FUN_00495f40() {}

// FUNCTION: SpinTires.exe 0x00495f70 _FUN_00495f70 size=1
extern "C" void FUN_00495f70() {}

// FUNCTION: SpinTires.exe 0x0049c2b0 _FUN_0049c2b0 size=1
extern "C" void FUN_0049c2b0() {}

// FUNCTION: SpinTires.exe 0x0049c660 _FUN_0049c660 size=1
extern "C" void FUN_0049c660() {}

// FUNCTION: SpinTires.exe 0x0049c930 _FUN_0049c930 size=1
extern "C" void FUN_0049c930() {}

// FUNCTION: SpinTires.exe 0x0049d400 _FUN_0049d400 size=1
extern "C" void FUN_0049d400() {}

// FUNCTION: SpinTires.exe 0x0049db90 _FUN_0049db90 size=1
extern "C" void FUN_0049db90() {}

// FUNCTION: SpinTires.exe 0x0049e9d0 _FUN_0049e9d0 size=1
extern "C" void FUN_0049e9d0() {}

// FUNCTION: SpinTires.exe 0x0049eaf0 _FUN_0049eaf0 size=1
extern "C" void FUN_0049eaf0() {}

// FUNCTION: SpinTires.exe 0x0049eb00 _FUN_0049eb00 size=1
extern "C" void FUN_0049eb00() {}

// FUNCTION: SpinTires.exe 0x0049eb70 _FUN_0049eb70 size=1
extern "C" void FUN_0049eb70() {}

// FUNCTION: SpinTires.exe 0x0049ee10 _FUN_0049ee10 size=1
extern "C" void FUN_0049ee10() {}

// ---------------------------------------------------------------------------
// Constant getters: `mov eax, imm32; ret`. The values are container
// MaxSize()-style ceilings (~0u / element size); the divisor is noted where it
// is exact.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x004803c0 _FUN_004803c0 size=6
extern "C" int FUN_004803c0() { return 0x00ccf0e0; }

// ~0u / 80
// FUNCTION: SpinTires.exe 0x0048dba0 _FUN_0048dba0 size=6
extern "C" int FUN_0048dba0() { return 0x03333333; }

// ~0u / 80
// FUNCTION: SpinTires.exe 0x00490ff0 _FUN_00490ff0 size=6
extern "C" int FUN_00490ff0() { return 0x03333333; }

// ~0u / 76
// FUNCTION: SpinTires.exe 0x0048e030 _FUN_0048e030 size=6
extern "C" int FUN_0048e030() { return 0x035e50d7; }

// ~0u / 76
// FUNCTION: SpinTires.exe 0x00491000 _FUN_00491000 size=6
extern "C" int FUN_00491000() { return 0x035e50d7; }

// ~0u / 68
// FUNCTION: SpinTires.exe 0x0048e4b0 _FUN_0048e4b0 size=6
extern "C" int FUN_0048e4b0() { return 0x03c3c3c3; }

// ~0u / 68
// FUNCTION: SpinTires.exe 0x00491010 _FUN_00491010 size=6
extern "C" int FUN_00491010() { return 0x03c3c3c3; }

// ~0u / 56
// FUNCTION: SpinTires.exe 0x004843f0 _FUN_004843f0 size=6
extern "C" int FUN_004843f0() { return 0x04924924; }

// ~0u / 56
// FUNCTION: SpinTires.exe 0x00485320 _FUN_00485320 size=6
extern "C" int FUN_00485320() { return 0x04924924; }

// ~0u / 48
// FUNCTION: SpinTires.exe 0x00483c00 _FUN_00483c00 size=6
extern "C" int FUN_00483c00() { return 0x05555555; }

// ~0u / 48
// FUNCTION: SpinTires.exe 0x00485300 _FUN_00485300 size=6
extern "C" int FUN_00485300() { return 0x05555555; }

// ~0u / 40
// FUNCTION: SpinTires.exe 0x0049cca0 _FUN_0049cca0 size=6
extern "C" int FUN_0049cca0() { return 0x06666666; }

// ~0u / 40
// FUNCTION: SpinTires.exe 0x0049ddb0 _FUN_0049ddb0 size=6
extern "C" int FUN_0049ddb0() { return 0x06666666; }

// ~0u / 36
// FUNCTION: SpinTires.exe 0x004914a0 _FUN_004914a0 size=6
extern "C" int FUN_004914a0() { return 0x071c71c7; }

// ~0u / 36
// FUNCTION: SpinTires.exe 0x00491a70 _FUN_00491a70 size=6
extern "C" int FUN_00491a70() { return 0x071c71c7; }

// ~0u / 28
// FUNCTION: SpinTires.exe 0x0048f4a0 _FUN_0048f4a0 size=6
extern "C" int FUN_0048f4a0() { return 0x09249249; }

// ~0u / 28
// FUNCTION: SpinTires.exe 0x00490fe0 _FUN_00490fe0 size=6
extern "C" int FUN_00490fe0() { return 0x09249249; }

// ~0u / 28
// FUNCTION: SpinTires.exe 0x0049ddc0 _FUN_0049ddc0 size=6
extern "C" int FUN_0049ddc0() { return 0x09249249; }

// ~0u / 28
// FUNCTION: SpinTires.exe 0x0049e450 _FUN_0049e450 size=6
extern "C" int FUN_0049e450() { return 0x09249249; }

// ~0u / 24
// FUNCTION: SpinTires.exe 0x0048e930 _FUN_0048e930 size=6
extern "C" int FUN_0048e930() { return 0x0aaaaaaa; }

// ~0u / 24
// FUNCTION: SpinTires.exe 0x00491020 _FUN_00491020 size=6
extern "C" int FUN_00491020() { return 0x0aaaaaaa; }

// ~0u / 20
// FUNCTION: SpinTires.exe 0x00484030 _FUN_00484030 size=6
extern "C" int FUN_00484030() { return 0x0ccccccc; }

// ~0u / 20
// FUNCTION: SpinTires.exe 0x00485310 _FUN_00485310 size=6
extern "C" int FUN_00485310() { return 0x0ccccccc; }

// ~0u / 12
// FUNCTION: SpinTires.exe 0x00484860 _FUN_00484860 size=6
extern "C" int FUN_00484860() { return 0x15555555; }

// ~0u / 12
// FUNCTION: SpinTires.exe 0x00485330 _FUN_00485330 size=6
extern "C" int FUN_00485330() { return 0x15555555; }

// ~0u / 9
// FUNCTION: SpinTires.exe 0x00480400 _FUN_00480400 size=6
extern "C" int FUN_00480400() { return 0x1c71c71c; }

// ~0u / 9
// FUNCTION: SpinTires.exe 0x00480800 _FUN_00480800 size=6
extern "C" int FUN_00480800() { return 0x1c71c71c; }

// ~0u / 8
// FUNCTION: SpinTires.exe 0x004813f0 _FUN_004813f0 size=6
extern "C" int FUN_004813f0() { return 0x1fffffff; }

// ~0u / 8
// FUNCTION: SpinTires.exe 0x00481910 _FUN_00481910 size=6
extern "C" int FUN_00481910() { return 0x1fffffff; }

// ~0u / 4
// FUNCTION: SpinTires.exe 0x00484bf0 _FUN_00484bf0 size=6
extern "C" int FUN_00484bf0() { return 0x3fffffff; }

// ~0u / 4
// FUNCTION: SpinTires.exe 0x00485340 _FUN_00485340 size=6
extern "C" int FUN_00485340() { return 0x3fffffff; }

// ~0u / 4
// FUNCTION: SpinTires.exe 0x004901a0 _FUN_004901a0 size=6
extern "C" int FUN_004901a0() { return 0x3fffffff; }

// ~0u / 4
// FUNCTION: SpinTires.exe 0x00490440 _FUN_00490440 size=6
extern "C" int FUN_00490440() { return 0x3fffffff; }

// ~0u / 4
// FUNCTION: SpinTires.exe 0x004915f0 _FUN_004915f0 size=6
extern "C" int FUN_004915f0() { return 0x3fffffff; }

// ~0u / 4
// FUNCTION: SpinTires.exe 0x00491600 _FUN_00491600 size=6
extern "C" int FUN_00491600() { return 0x3fffffff; }

// ~0u / 4
// FUNCTION: SpinTires.exe 0x0049d910 _FUN_0049d910 size=6
extern "C" int FUN_0049d910() { return 0x3fffffff; }

// ---------------------------------------------------------------------------
// Zero getters: `xor eax, eax; ret` (null pointer / false / 0 count).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00495950 _FUN_00495950 size=3
extern "C" int FUN_00495950() { return 0; }

// FUNCTION: SpinTires.exe 0x00495960 _FUN_00495960 size=3
extern "C" int FUN_00495960() { return 0; }

// FUNCTION: SpinTires.exe 0x00495de0 _FUN_00495de0 size=3
extern "C" int FUN_00495de0() { return 0; }

// FUNCTION: SpinTires.exe 0x00495df0 _FUN_00495df0 size=3
extern "C" int FUN_00495df0() { return 0; }

// FUNCTION: SpinTires.exe 0x0049f980 _FUN_0049f980 size=3
extern "C" int FUN_0049f980() { return 0; }

// FUNCTION: SpinTires.exe 0x0049f990 _FUN_0049f990 size=3
extern "C" int FUN_0049f990() { return 0; }

// ---------------------------------------------------------------------------
// Tail forwarders: the whole body is `jmp <callee>` (a direct rel32 or an
// indirect jump through a function-pointer global). Recovered as a call in
// tail position, which MSVC emits as a jump.
// ---------------------------------------------------------------------------

extern "C" void FUN_00486cf0();  // 0x00486cf0
extern "C" void FUN_00486da0();  // 0x00486da0
extern "C" void FUN_00495550();  // 0x00495550
extern "C" void FUN_004955c0();  // 0x004955c0
extern "C" void FUN_00496410();  // 0x00496410
extern "C" void FUN_00496ce0();  // 0x00496ce0
extern "C" void FUN_00a6a850();  // 0x00a6a850
extern "C" void FUN_0049f800();  // 0x0049f800

// FUNCTION: SpinTires.exe 0x00486850 _FUN_00486850 size=5
extern "C" void FUN_00486850() { FUN_00486cf0(); }

// FUNCTION: SpinTires.exe 0x004868b0 _FUN_004868b0 size=5
extern "C" void FUN_004868b0() { FUN_00486da0(); }

// FUNCTION: SpinTires.exe 0x00494510 _FUN_00494510 size=5
extern "C" void FUN_00494510() { FUN_00495550(); }

// FUNCTION: SpinTires.exe 0x00494530 _FUN_00494530 size=5
extern "C" void FUN_00494530() { FUN_004955c0(); }

// FUNCTION: SpinTires.exe 0x00495940 _FUN_00495940 size=5
extern "C" void FUN_00495940() { FUN_00496410(); }

// FUNCTION: SpinTires.exe 0x004961b0 _FUN_004961b0 size=5
extern "C" void FUN_004961b0() { FUN_00496ce0(); }

// FUNCTION: SpinTires.exe 0x00496b40 _FUN_00496b40 size=5
extern "C" void FUN_00496b40() { FUN_00496ce0(); }

// FUNCTION: SpinTires.exe 0x00499220 _FUN_00499220 size=5
extern "C" void FUN_00499220() { FUN_00a6a850(); }

// FUNCTION: SpinTires.exe 0x0049f200 _FUN_0049f200 size=5
extern "C" void FUN_0049f200() { FUN_0049f800(); }

// ---------------------------------------------------------------------------
// Function-pointer globals used by the indirect forwarders above.
// ---------------------------------------------------------------------------

extern "C" void (*g_EE_pfn00BEB248)();  // 0x00beb248
extern "C" void (*g_EE_pfn00BEB34C)();  // 0x00beb34c

// FUNCTION: SpinTires.exe 0x00494500 _FUN_00494500 size=6
// RELOC: 0x2 DIR32 _g_EE_pfn00BEB248
extern "C" void FUN_00494500() { g_EE_pfn00BEB248(); }

// FUNCTION: SpinTires.exe 0x00495540 _FUN_00495540 size=6
// RELOC: 0x2 DIR32 _g_EE_pfn00BEB248
extern "C" void FUN_00495540() { g_EE_pfn00BEB248(); }

// FUNCTION: SpinTires.exe 0x00497360 _FUN_00497360 size=6
// RELOC: 0x2 DIR32 _g_EE_pfn00BEB34C
extern "C" void FUN_00497360() { g_EE_pfn00BEB34C(); }

// FUNCTION: SpinTires.exe 0x0049f210 _FUN_0049f210 size=6
// RELOC: 0x2 DIR32 _g_EE_pfn00BEB34C
extern "C" void FUN_0049f210() { g_EE_pfn00BEB34C(); }

// FUNCTION: SpinTires.exe 0x0049f850 _FUN_0049f850 size=6
// RELOC: 0x2 DIR32 _g_EE_pfn00BEB34C
extern "C" void FUN_0049f850() { g_EE_pfn00BEB34C(); }

// ---------------------------------------------------------------------------
// Global value getters: `mov eax, ds:<addr>; ret` over .data scalars.
// ---------------------------------------------------------------------------

extern "C" s32 g_EE_00CCD4AC;  // 0x00ccd4ac
extern "C" s32 g_EE_00CCD48C;  // 0x00ccd48c

// FUNCTION: SpinTires.exe 0x0048fde0 _FUN_0048fde0 size=6
// RELOC: 0x1 DIR32 _g_EE_00CCD4AC
extern "C" int FUN_0048fde0() { return g_EE_00CCD4AC; }

// FUNCTION: SpinTires.exe 0x0049d0f0 _FUN_0049d0f0 size=6
// RELOC: 0x1 DIR32 _g_EE_00CCD48C
extern "C" int FUN_0049d0f0() { return g_EE_00CCD48C; }

namespace exe_e {

// ---------------------------------------------------------------------------
// Small thiscall accessors over the offsets listed in exe_e.h.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00481e90 ?MaskedFlags@Flagged28@exe_e@@QBEIXZ size=7
u32 Flagged28::MaskedFlags() const {
    return m_flags & ~1u;
}

// FUNCTION: SpinTires.exe 0x00482350 ?Data@Member80@exe_e@@QAEPAEXZ size=7
u8* Member80::Data() {
    return &m_data;
}

// FUNCTION: SpinTires.exe 0x00482490 ?Data@Member160@exe_e@@QAEPAEXZ size=7
u8* Member160::Data() {
    return &m_data;
}

// FUNCTION: SpinTires.exe 0x00487470 ?SetVtbl@VtblHolder@exe_e@@QAEXXZ size=7
void VtblHolder::SetVtbl() {
    m_vtbl = (void*)0x00c50c14;
}

} // namespace exe_e


extern "C" void* g_EE_CCE3D8;           // 0x00cce3d8
extern "C" void __stdcall FUN_00a4e090(int);
extern "C" void* __fastcall FUN_00480a90(void* self);

// FUNCTION: SpinTires.exe 0x00481190 _FUN_00481190 size=13
// RELOC: 0x1 DIR32 _g_EE_CCE3D8
extern "C" void __cdecl FUN_00481190() {
    operator delete(g_EE_CCE3D8);
}

// FUNCTION: SpinTires.exe 0x00481340 _FUN_00481340 size=13
// RELOC: 0x1 DIR32 _g_EE_CCE3D8
extern "C" void __cdecl FUN_00481340() {
    operator delete(g_EE_CCE3D8);
}

// FUNCTION: SpinTires.exe 0x00480e00 _FUN_00480e00 size=8
extern "C" void __cdecl FUN_00480e00() {
    FUN_00a4e090(5);
}

// FUNCTION: SpinTires.exe 0x00480710 @FUN_00480710@4 size=20
extern "C" void* __fastcall FUN_00480710(void* self) {
    if ((u32)self <= 0) {
        return operator new(0);
    }
    return FUN_00480a90(self);
}


// FUNCTION: SpinTires.exe 0x004812d0 _FUN_004812d0 size=49
// RELOC: 0x1 DIR32 _g_EE_VecA_First
// RELOC: 0x14 DIR32 _g_EE_VecA_First
// RELOC: 0x1e DIR32 _g_EE_VecA_Last
// RELOC: 0x28 DIR32 _g_EE_VecA_End
extern "C" void __cdecl FUN_004812d0() {
    if (g_EE_VecA_First != 0) {
        operator delete((void*)g_EE_VecA_First);
    }
    g_EE_VecA_First = 0;
    g_EE_VecA_Last = 0;
    g_EE_VecA_End = 0;
}

// FUNCTION: SpinTires.exe 0x00481040 _FUN_00481040 size=61
// RELOC: 0x1 DIR32 _g_EE_VecA_First
// RELOC: 0x13 DIR32 _g_EE_CCE3D8
// RELOC: 0x1a DIR32 _g_EE_VecA_First
// RELOC: 0x24 DIR32 _g_EE_VecA_Last
// RELOC: 0x2e DIR32 _g_EE_VecA_End
extern "C" void __cdecl FUN_00481040() {
    if (g_EE_VecA_First != 0) {
        operator delete((void*)g_EE_VecA_First);
    }
    void* p = (void*)g_EE_CCE3D8;
    g_EE_VecA_First = 0;
    g_EE_VecA_Last = 0;
    g_EE_VecA_End = 0;
    operator delete(p);
}

// ---------------------------------------------------------------------------
// Global pointer releases: `operator delete(g)` on three .data globals.
// ---------------------------------------------------------------------------

extern "C" void* g_EE_00CCE4E0;   // 0x00cce4e0
extern "C" void* g_EE_00CCE510;   // 0x00cce510
extern "C" void* g_EE_00CCE55C;   // 0x00cce55c

// FUNCTION: SpinTires.exe 0x0048ba10 _FUN_0048ba10 size=13
// RELOC: 0x1 DIR32 _g_EE_00CCE4E0
extern "C" void FUN_0048ba10() { operator delete(g_EE_00CCE4E0); }

// FUNCTION: SpinTires.exe 0x0048ba30 _FUN_0048ba30 size=13
// RELOC: 0x1 DIR32 _g_EE_00CCE510
extern "C" void FUN_0048ba30() { operator delete(g_EE_00CCE510); }

// FUNCTION: SpinTires.exe 0x0048bfb0 _FUN_0048bfb0 size=13
// RELOC: 0x1 DIR32 _g_EE_00CCE4E0
extern "C" void FUN_0048bfb0() { operator delete(g_EE_00CCE4E0); }

// FUNCTION: SpinTires.exe 0x0048c600 _FUN_0048c600 size=13
// RELOC: 0x1 DIR32 _g_EE_00CCE510
extern "C" void FUN_0048c600() { operator delete(g_EE_00CCE510); }

// FUNCTION: SpinTires.exe 0x0049be70 _FUN_0049be70 size=13
// RELOC: 0x1 DIR32 _g_EE_00CCE55C
extern "C" void FUN_0049be70() { operator delete(g_EE_00CCE55C); }

// ---------------------------------------------------------------------------
// Fastcall factories: preserve the incoming `this`/pointer in ESI across a
// __fastcall callee and return it in EAX (7 identical instantiations).
// ---------------------------------------------------------------------------

extern "C" void __fastcall FUN_004855b0(void*);
extern "C" void __fastcall FUN_00485600(void*);
extern "C" void __fastcall FUN_004856b0(void*);
extern "C" void __fastcall FUN_00491ae0(void*);
extern "C" void __fastcall FUN_00491b90(void*);
extern "C" void __fastcall FUN_0049e530(void*);
extern "C" void __fastcall FUN_0049e580(void*);

// FUNCTION: SpinTires.exe 0x00485350 @FUN_00485350@4 size=12
extern "C" void* __fastcall FUN_00485350(void* p) { FUN_004855b0(p); return p; }

// FUNCTION: SpinTires.exe 0x004853b0 @FUN_004853b0@4 size=12
extern "C" void* __fastcall FUN_004853b0(void* p) { FUN_00485600(p); return p; }

// FUNCTION: SpinTires.exe 0x00485470 @FUN_00485470@4 size=12
extern "C" void* __fastcall FUN_00485470(void* p) { FUN_004856b0(p); return p; }

// FUNCTION: SpinTires.exe 0x00491650 @FUN_00491650@4 size=12
extern "C" void* __fastcall FUN_00491650(void* p) { FUN_00491ae0(p); return p; }

// FUNCTION: SpinTires.exe 0x00491710 @FUN_00491710@4 size=12
extern "C" void* __fastcall FUN_00491710(void* p) { FUN_00491b90(p); return p; }

// FUNCTION: SpinTires.exe 0x0049e370 @FUN_0049e370@4 size=12
extern "C" void* __fastcall FUN_0049e370(void* p) { FUN_0049e530(p); return p; }

// FUNCTION: SpinTires.exe 0x0049e380 @FUN_0049e380@4 size=12
extern "C" void* __fastcall FUN_0049e380(void* p) { FUN_0049e580(p); return p; }

// ---------------------------------------------------------------------------
// __thiscall constructors with an optional deleting flag (flags & 1).
// ---------------------------------------------------------------------------

namespace exe_e {

struct VtblInitC14 {
    void* m_vtbl;        // +0x00
    void* __thiscall Init(u32 flags);
};
DECOMP_OFFSET_ASSERT(VtblInitC14, m_vtbl, 0x00);

// FUNCTION: SpinTires.exe 0x00487450 ?Init@VtblInitC14@exe_e@@QAEPAXI@Z size=31
void* __thiscall VtblInitC14::Init(u32 flags) {
    m_vtbl = (void*)0x00c50c14;
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct VtblInitC14Base {
    __declspec(noinline) void BaseCtor();
    void* m_vtbl;        // +0x00
};
struct VtblInitC14B : VtblInitC14Base {
    void* __thiscall Init(u32 flags);
};
DECOMP_OFFSET_ASSERT(VtblInitC14B, m_vtbl, 0x00);

extern "C" void __fastcall FUN_00a84440(void* self);

// FUNCTION: SpinTires.exe 0x004824e0 ?Init@VtblInitC14B@exe_e@@QAEPAXI@Z size=36
// RELOC: 0xa REL32 @FUN_00a84440@4
void* __thiscall VtblInitC14B::Init(u32 flags) {
    m_vtbl = (void*)0x00c50bb0;
    FUN_00a84440(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

} // namespace exe_e

// ---------------------------------------------------------------------------
// __thiscall constructor wrappers with a deleting flag (`flags & 1`): invoke
// a base constructor, conditionally `operator delete(this)`, then return
// `this` (15 instantiations across 4 verified shapes).
// ---------------------------------------------------------------------------

namespace exe_e {

struct CtorStd0 {
    void* __thiscall Init(u32 flags);
};

extern "C" void __stdcall FUN_00b1de90(void*);

// FUNCTION: SpinTires.exe 0x00480f50 ?Init@CtorStd0@exe_e@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b1de90@4
void* __thiscall CtorStd0::Init(u32 flags) {
    FUN_00b1de90(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd1 {
    void* __thiscall Init(u32 flags);
};

extern "C" void __stdcall FUN_00b1abc0(void*);

// FUNCTION: SpinTires.exe 0x004820a0 ?Init@CtorStd1@exe_e@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b1abc0@4
void* __thiscall CtorStd1::Init(u32 flags) {
    FUN_00b1abc0(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd2 {
    void* __thiscall Init(u32 flags);
};

extern "C" void __stdcall FUN_00b0f7d0(void*);

// FUNCTION: SpinTires.exe 0x00482510 ?Init@CtorStd2@exe_e@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b0f7d0@4
void* __thiscall CtorStd2::Init(u32 flags) {
    FUN_00b0f7d0(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd3 {
    void* __thiscall Init(u32 flags);
};

extern "C" void __stdcall FUN_00b13470(void*);

// FUNCTION: SpinTires.exe 0x00482530 ?Init@CtorStd3@exe_e@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b13470@4
void* __thiscall CtorStd3::Init(u32 flags) {
    FUN_00b13470(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd4 {
    void* __thiscall Init(u32 flags);
};

extern "C" void __stdcall FUN_00b04eb0(void*);

// FUNCTION: SpinTires.exe 0x0048a4d0 ?Init@CtorStd4@exe_e@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b04eb0@4
void* __thiscall CtorStd4::Init(u32 flags) {
    FUN_00b04eb0(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd5 {
    void* __thiscall Init(u32 flags);
};

extern "C" void __stdcall FUN_00b00350(void*);

// FUNCTION: SpinTires.exe 0x0049b690 ?Init@CtorStd5@exe_e@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b00350@4
void* __thiscall CtorStd5::Init(u32 flags) {
    FUN_00b00350(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd6 {
    void* __thiscall Init(u32 flags);
};

extern "C" void __stdcall FUN_004872a0(void*);

// FUNCTION: SpinTires.exe 0x00487280 ?Init@CtorStd6@exe_e@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_004872a0@4
void* __thiscall CtorStd6::Init(u32 flags) {
    FUN_004872a0(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd7 {
    void* __thiscall Init(u32 flags);
};

extern "C" void __stdcall FUN_00488690(void*);

// FUNCTION: SpinTires.exe 0x0048a4b0 ?Init@CtorStd7@exe_e@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00488690@4
void* __thiscall CtorStd7::Init(u32 flags) {
    FUN_00488690(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorVtB0 {
    void* m_vtbl;        // +0x00
    void* __thiscall Init(u32 flags);
};
DECOMP_OFFSET_ASSERT(CtorVtB0, m_vtbl, 0x00);

extern "C" void* __fastcall FUN_0043f5b0(void* self);

// FUNCTION: SpinTires.exe 0x00481160 ?Init@CtorVtB0@exe_e@@QAEPAXI@Z size=42
// RELOC: 0xa REL32 @FUN_0043f5b0@4
void* __thiscall CtorVtB0::Init(u32 flags) {
    bool del = (flags & 1) != 0;
    m_vtbl = (void*)0x00c50b00;
    void* p = FUN_0043f5b0(this);
    *(u32*)p = 0;
    if (del) {
        operator delete(this);
    }
    return this;
}

struct CtorVtB1 {
    void* m_vtbl;        // +0x00
    void* __thiscall Init(u32 flags);
};
DECOMP_OFFSET_ASSERT(CtorVtB1, m_vtbl, 0x00);

extern "C" void* __fastcall FUN_00414680(void* self);

// FUNCTION: SpinTires.exe 0x00482230 ?Init@CtorVtB1@exe_e@@QAEPAXI@Z size=42
// RELOC: 0xa REL32 @FUN_00414680@4
void* __thiscall CtorVtB1::Init(u32 flags) {
    bool del = (flags & 1) != 0;
    m_vtbl = (void*)0x00c50b68;
    void* p = FUN_00414680(this);
    *(u32*)p = 0;
    if (del) {
        operator delete(this);
    }
    return this;
}

struct CtorVtB2 {
    void* m_vtbl;        // +0x00
    void* __thiscall Init(u32 flags);
};
DECOMP_OFFSET_ASSERT(CtorVtB2, m_vtbl, 0x00);

extern "C" void* __fastcall FUN_004146a0(void* self);

// FUNCTION: SpinTires.exe 0x0048b9e0 ?Init@CtorVtB2@exe_e@@QAEPAXI@Z size=42
// RELOC: 0xa REL32 @FUN_004146a0@4
void* __thiscall CtorVtB2::Init(u32 flags) {
    bool del = (flags & 1) != 0;
    m_vtbl = (void*)0x00c50d80;
    void* p = FUN_004146a0(this);
    *(u32*)p = 0;
    if (del) {
        operator delete(this);
    }
    return this;
}

struct CtorVtB3 {
    void* m_vtbl;        // +0x00
    void* __thiscall Init(u32 flags);
};
DECOMP_OFFSET_ASSERT(CtorVtB3, m_vtbl, 0x00);

extern "C" void* __fastcall FUN_004146b0(void* self);

// FUNCTION: SpinTires.exe 0x0049be40 ?Init@CtorVtB3@exe_e@@QAEPAXI@Z size=42
// RELOC: 0xa REL32 @FUN_004146b0@4
void* __thiscall CtorVtB3::Init(u32 flags) {
    bool del = (flags & 1) != 0;
    m_vtbl = (void*)0x00c511d8;
    void* p = FUN_004146b0(this);
    *(u32*)p = 0;
    if (del) {
        operator delete(this);
    }
    return this;
}

struct CtorFast0 {
    void* __thiscall Init(u32 flags);
};

extern "C" void __fastcall FUN_00a84440(void* self);

// FUNCTION: SpinTires.exe 0x004824b0 ?Init@CtorFast0@exe_e@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_00a84440@4
void* __thiscall CtorFast0::Init(u32 flags) {
    FUN_00a84440(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorFast1 {
    void* __thiscall Init(u32 flags);
};

extern "C" void __fastcall FUN_00a6a850_Ctor(void* self);

// FUNCTION: SpinTires.exe 0x00499200 ?Init@CtorFast1@exe_e@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_00a6a850@4
void* __thiscall CtorFast1::Init(u32 flags) {
    FUN_00a6a850_Ctor(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorVtD {
    void* m_vtbl;        // +0x00
    void* __thiscall Init(u32 flags);
};
DECOMP_OFFSET_ASSERT(CtorVtD, m_vtbl, 0x00);

// FUNCTION: SpinTires.exe 0x0049b660 ?Init@CtorVtD@exe_e@@QAEPAXI@Z size=36
// RELOC: 0xa REL32 @FUN_00a84440@4
void* __thiscall CtorVtD::Init(u32 flags) {
    m_vtbl = (void*)0x00c51220;
    FUN_00a84440(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorClean82 {
    u8 pad00[0x38];      // +0x00..+0x37
    void* m_38;          // +0x38
    u8 pad3c[0x08];      // +0x3c..+0x43
    void* m_44;          // +0x44
    void* m_48;          // +0x48
    void* m_4c;          // +0x4c
    void* __thiscall Init(u32 flags);
};
DECOMP_OFFSET_ASSERT(CtorClean82, m_38, 0x38);
DECOMP_OFFSET_ASSERT(CtorClean82, m_44, 0x44);
DECOMP_OFFSET_ASSERT(CtorClean82, m_48, 0x48);
DECOMP_OFFSET_ASSERT(CtorClean82, m_4c, 0x4c);

// FUNCTION: SpinTires.exe 0x0049a570 ?Init@CtorClean82@exe_e@@QAEPAXI@Z size=81
// RELOC: 0x37 REL32 @FUN_00a6a850@4
void* __thiscall CtorClean82::Init(u32 flags) {
    if (m_44) {
        operator delete(m_44);
    }
    void* p = m_38;
    m_44 = 0;
    m_48 = 0;
    m_4c = 0;
    operator delete(p);
    FUN_00a6a850_Ctor(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

} // namespace exe_e

// ---------------------------------------------------------------------------
// LTCG custom-register blockers (NOT annotated; documented evidence only).
// All of these are whole-program-optimized block copy/compare helpers that
// take their inputs in registers before any write, which no standard C++
// calling convention can express in single-TU .obj mode:
//   0x00480b60  ecx=count, eax=dst, esi=src (9-byte element loop)
//   0x00480f10  eax=src, ecx=dst pair (x87 fild/fistp)
//   0x00480f30  eax=dst float pair store from stack (x87)
//   0x00482470  ecx=src, eax=dst 4-float copy (x87)
//   0x00481a80  ecx=src, edx=end, eax=dst 8-byte loop
//   0x00481c00  ecx=src, edx=end, eax=dst 8-byte loop
//   0x00481c80  ecx=count, edx=src, eax=dst 8-byte loop (null dst skip)
//   0x00481ce0  ecx=src, edx=end, eax=dst 8-byte loop
//   0x00481db0  ecx=src(backward), edx=end, eax=dst 8-byte loop
//   0x00481de0  ecx=src, edx=end, eax=dst 8-byte loop (null dst skip)
//   0x00485cc0  ecx=src, edx=end, eax=dst 12-byte loop
//   0x00485dc0  ecx=src, edx=end, eax=dst 4-byte loop
//   0x004861e0  ecx=count, edx=src, eax=dst 20-byte loop
//   0x004863b0  ecx=count, edx=src, eax=dst 12-byte loop
//   0x00486530  ecx=src, edx=end, eax=dst 20-byte loop
//   0x004866c0  ecx=src, edx=end, eax=dst 12-byte loop
//   0x00486770  ecx=src, edx=end, eax=dst 4-byte loop
//   0x00486990  ecx=src, edx=end, eax=dst 20-byte loop
//   0x00486a50  ecx=src, edx=end, eax=dst 12-byte loop
//   0x00486f30  ecx=src(backward), edx=end, eax=dst 20-byte loop
//   0x00487020  ecx=src(backward), edx=end, eax=dst 12-byte loop
//   0x00487070  ecx=src(backward), edx=end, eax=dst 4-byte loop
//   0x00487150  ecx=src, edx=end, eax=dst 20-byte loop (null dst skip)
//   0x00487210  ecx=src, edx=end, eax=dst 12-byte loop (null dst skip)
//   0x00487240  ecx=src, edx=end, eax=dst 4-byte loop (null dst skip)
//   0x00487380  ecx=lhs, [esp+8]=rhs vector dot +0xc56d58 const (x87)
//   0x00487410  ecx=src, eax=dst 3-float copy (x87)
//   0x0049edc0  ecx=count, edx=src, eax=dst 24-byte loop
//   0x0049efd0  ecx=src, edx=end, eax=dst 24-byte loop
//   0x0049f4f0  eax=out pair, [esp+8]=begin, [esp+10]=end, [esp+18]=key ptr
//   0x0049fb90  ecx=src(backward), edx=end, eax=dst 24-byte loop
//   0x00480ae0  29x eax=this 4-byte load getter      `mov eax,[eax]; ret`
//   0x004808b0  38x eax=this constant store           `mov dword ptr [eax],imm; ret`
//   0x00480e60  32x eax=this field getter             `mov eax,[eax+N]; ret`
//   0x00482070  22x eax=this add-constant             `add eax,imm; ret`
//   0x004801d0  28x eax=src; `mov ecx,[eax]; push ecx; call operator_delete; pop ecx; ret`
//   0x00480700  17x eax=size; `push eax; call __alloca_probe; pop ecx; ret`
//   0x004875a0   8x eax; `push eax; call 0x487630; ret`
// Every entry reads at least one of eax/ecx/edx/esi before the first write to
// it (e.g. 0x00482470 starts `flds (%ecx)` / `fstps (%eax)` with both ecx and
// eax live-in), the signature of /GL+/LTCG custom calling conventions.
//
// Other unmatched families in this range:
//   0x00480b00  39x 7B identical stubs `push ecx; mov al,[esp+3]; pop ecx; ret`
//               (high byte of the ecx argument read through a stack spill; no
//               /O2 C++ spelling reproduces the spill - tried shift, byte of
//               the parameter, union, bitfield and array-copy forms, all fold
//               to `mov eax,ecx; shr eax,24; ret`).
//   0x00482560   6x 9B adjustor thunks `add ecx,N; jmp [__imp_~basic_string]`
//               (N = 0xC or 0x14; virtual-base layout is not verifiable).
//   * Wave 28 exact-twin leads (all LTCG-ABI wall):
//       0x00481e70 (6B)  `add eax,0x1d4; ret` (EAX live-in)
//       0x00492440 (11B) `push ecx; mov eax,[esp]; push eax; push ecx; call
//                         0x00493ab0; add esp,0xc` (callee reads EDI bound)
//       0x004929f0 (35B) stack-slot zero arg + `call 0x004953f0` (callee
//                         reads EAX/EDI custom inputs)
//       0x00492a80 (35B) `sub eax,edi; sar eax,2; ...; call memmove_s`
//                         (EAX/EDI/ECX live-in)
//       0x00494da0 (23B) `mov ecx,[esp+4]; test eax,eax; ...` copy loop with
//                         EAX count and EDX src live-in
// ---------------------------------------------------------------------------

// === WAVE 31 HARVEST BEGIN ===
// Standard-ABI fastcall guard twins of 0x004032c0 (MSVCR90.DLL::operator_new).
extern "C" void __cdecl FUN_00593fa0(void*);
// FUNCTION: SpinTires.exe 0x004817c0 @FUN_004817c0@4 size=20
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
// RELOC: 0x10 REL32 @FUN_00481b00@4
extern "C" void __fastcall FUN_00481b00(u32);
extern "C" void __fastcall FUN_004817c0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00481b00(n);
}
// FUNCTION: SpinTires.exe 0x00483fe0 @FUN_00483fe0@4 size=20
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
// RELOC: 0x10 REL32 @FUN_00485a50@4
extern "C" void __fastcall FUN_00485a50(u32);
extern "C" void __fastcall FUN_00483fe0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00485a50(n);
}
// FUNCTION: SpinTires.exe 0x004843a0 @FUN_004843a0@4 size=20
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
// RELOC: 0x10 REL32 @FUN_00485b30@4
extern "C" void __fastcall FUN_00485b30(u32);
extern "C" void __fastcall FUN_004843a0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00485b30(n);
}
// FUNCTION: SpinTires.exe 0x00484810 @FUN_00484810@4 size=20
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
// RELOC: 0x10 REL32 @FUN_00485c20@4
extern "C" void __fastcall FUN_00485c20(u32);
extern "C" void __fastcall FUN_00484810(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00485c20(n);
}
// FUNCTION: SpinTires.exe 0x00484bb0 @FUN_00484bb0@4 size=20
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
// RELOC: 0x10 REL32 @FUN_00485d30@4
extern "C" void __fastcall FUN_00485d30(u32);
extern "C" void __fastcall FUN_00484bb0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00485d30(n);
}
// FUNCTION: SpinTires.exe 0x00484ec0 @FUN_00484ec0@4 size=20
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
// RELOC: 0x10 REL32 @FUN_00485e20@4
extern "C" void __fastcall FUN_00485e20(u32);
extern "C" void __fastcall FUN_00484ec0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00485e20(n);
}
// FUNCTION: SpinTires.exe 0x0048db40 @FUN_0048db40@4 size=20
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
// RELOC: 0x10 REL32 @FUN_004923e0@4
extern "C" void __fastcall FUN_004923e0(u32);
extern "C" void __fastcall FUN_0048db40(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_004923e0(n);
}
// FUNCTION: SpinTires.exe 0x0048dfd0 @FUN_0048dfd0@4 size=20
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
// RELOC: 0x10 REL32 @FUN_004924d0@4
extern "C" void __fastcall FUN_004924d0(u32);
extern "C" void __fastcall FUN_0048dfd0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_004924d0(n);
}
// FUNCTION: SpinTires.exe 0x0048e450 @FUN_0048e450@4 size=20
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
// RELOC: 0x10 REL32 @FUN_004925b0@4
extern "C" void __fastcall FUN_004925b0(u32);
extern "C" void __fastcall FUN_0048e450(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_004925b0(n);
}
// FUNCTION: SpinTires.exe 0x0048e8f0 @FUN_0048e8f0@4 size=20
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
// RELOC: 0x10 REL32 @FUN_00492690@4
extern "C" void __fastcall FUN_00492690(u32);
extern "C" void __fastcall FUN_0048e8f0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00492690(n);
}
// FUNCTION: SpinTires.exe 0x0048ed30 @FUN_0048ed30@4 size=20
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
// RELOC: 0x10 REL32 @FUN_004927a0@4
extern "C" void __fastcall FUN_004927a0(u32);
extern "C" void __fastcall FUN_0048ed30(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_004927a0(n);
}
// FUNCTION: SpinTires.exe 0x00490420 @FUN_00490420@4 size=20
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
// RELOC: 0x10 REL32 @FUN_00492ac0@4
extern "C" void __fastcall FUN_00492ac0(u32);
extern "C" void __fastcall FUN_00490420(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00492ac0(n);
}
// FUNCTION: SpinTires.exe 0x004906c0 @FUN_004906c0@4 size=20
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
// RELOC: 0x10 REL32 @FUN_00492bb0@4
extern "C" void __fastcall FUN_00492bb0(u32);
extern "C" void __fastcall FUN_004906c0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00492bb0(n);
}
// FUNCTION: SpinTires.exe 0x0049d0c0 @FUN_0049d0c0@4 size=20
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
// RELOC: 0x10 REL32 @FUN_0049e9e0@4
extern "C" void __fastcall FUN_0049e9e0(u32);
extern "C" void __fastcall FUN_0049d0c0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_0049e9e0(n);
}

// 0x004824d0: this-forwarding wrapper twin of 0x00451140.
extern "C" void __cdecl FUN_00a84440(void* self);
// FUNCTION: SpinTires.exe 0x004824d0 @FUN_004824d0@4 size=8
// RELOC: 0x2 REL32 _FUN_00a84440
extern "C" void __fastcall FUN_004824d0(void* self) {
    FUN_00a84440(self);
}

// 0x00487380: three-component x87 dot product twin of exe_a::Svec3::Dot.
extern double g_exe_00c56d58;
namespace exe_e {
struct W31_EVec3 { float m_x; float m_y; float m_z; void Dot(float* out, const W31_EVec3* a) const; };
}
// FUNCTION: SpinTires.exe 0x00487380 ?Dot@W31_EVec3@exe_e@@QBEXPAMPBU12@@Z size=53
// RELOC: 0x10 DIR32 _g_exe_00c56d58
void exe_e::W31_EVec3::Dot(float* out, const W31_EVec3* a) const {
    float s = m_x * a->m_x + g_exe_00c56d58;
    s = s + m_y * a->m_y;
    *out = s + m_z * a->m_z;
}
// === WAVE 31 HARVEST END ===

// Wave 31 skipped candidates (3; IAT/jmp thunk runs, identical raw bytes to
// template 0x0041cc80 so no differing instruction): 0x00482560, 0x00486860,
// 0x00486d50 — each is `add ecx,0xC; jmp dword ptr
// [__imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ]`;
// virtual-base adjustor tail-jumps through the MSVCP90 IAT rather than
// standalone function bodies.


// ===========================================================================
// Wave 39 exact-twin harvest: overflow-checked vector allocators
// (exe_w38::AllocChecked<Stride, Tag>::Alloc from exe/exe_w38_misc.h).
// ===========================================================================
#include "exe/exe_w38_misc.h"

// FUNCTION: SpinTires.exe 0x00480a90 ?Alloc@?$AllocChecked@$08$0ECA@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<9, 1056>;
// FUNCTION: SpinTires.exe 0x00481b00 ?Alloc@?$AllocChecked@$07$0ECB@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 1057>;
// FUNCTION: SpinTires.exe 0x00485a50 ?Alloc@?$AllocChecked@$0DA@$0ECC@@exe_w38@@SIPAXI@Z size=79
template struct exe_w38::AllocChecked<48, 1058>;
// FUNCTION: SpinTires.exe 0x00485b30 ?Alloc@?$AllocChecked@$0BE@$0ECD@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<20, 1059>;
// FUNCTION: SpinTires.exe 0x00485c20 ?Alloc@?$AllocChecked@$0DI@$0ECE@@exe_w38@@SIPAXI@Z size=88
template struct exe_w38::AllocChecked<56, 1060>;
// FUNCTION: SpinTires.exe 0x00485d30 ?Alloc@?$AllocChecked@$0M@$0ECF@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<12, 1061>;
// FUNCTION: SpinTires.exe 0x00485e20 ?Alloc@?$AllocChecked@$03$0ECG@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1062>;
// FUNCTION: SpinTires.exe 0x004923e0 ?Alloc@?$AllocChecked@$0BM@$0ECH@@exe_w38@@SIPAXI@Z size=86
template struct exe_w38::AllocChecked<28, 1063>;
// FUNCTION: SpinTires.exe 0x004924d0 ?Alloc@?$AllocChecked@$0FA@$0ECI@@exe_w38@@SIPAXI@Z size=79
template struct exe_w38::AllocChecked<80, 1064>;
// FUNCTION: SpinTires.exe 0x004925b0 ?Alloc@?$AllocChecked@$0EM@$0ECJ@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<76, 1065>;
// FUNCTION: SpinTires.exe 0x00492690 ?Alloc@?$AllocChecked@$0EE@$0ECK@@exe_w38@@SIPAXI@Z size=84
template struct exe_w38::AllocChecked<68, 1066>;
// FUNCTION: SpinTires.exe 0x004927a0 ?Alloc@?$AllocChecked@$0BI@$0ECL@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 1067>;
// FUNCTION: SpinTires.exe 0x00492ac0 ?Alloc@?$AllocChecked@$03$0ECM@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1068>;
// FUNCTION: SpinTires.exe 0x00492bb0 ?Alloc@?$AllocChecked@$03$0ECN@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1069>;
// FUNCTION: SpinTires.exe 0x00492c10 ?Alloc@?$AllocChecked@$0CM@$0ECO@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<44, 1070>;
// FUNCTION: SpinTires.exe 0x0049e9e0 ?Alloc@?$AllocChecked@$0CI@$0ECP@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<40, 1071>;
// FUNCTION: SpinTires.exe 0x0049eb10 ?Alloc@?$AllocChecked@$0BE@$0EDA@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<20, 1072>;

// Wave 39 exact-twin harvest: std::_Tree::_Buynode() instantiations
// (exe_w38::TreeBuynode from exe/exe_w38_misc.h).
// FUNCTION: SpinTires.exe 0x00491360 ?Buynode@?$TreeBuynode@$0CI@$1?Alloc@?$AllocChecked@$0CM@$0ECO@@exe_w38@@SIPAXI@Z$0GK@@exe_w38@@SAPAU?$RbNode@$0CI@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x28, &exe_w38::AllocChecked<44, 1070>::Alloc, 106>;
// FUNCTION: SpinTires.exe 0x0049e250 ?Buynode@?$TreeBuynode@$0BA@$1?Alloc@?$AllocChecked@$0BE@$0EDA@@exe_w38@@SIPAXI@Z$0GL@@exe_w38@@SAPAU?$RbNode@$0BA@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x10, &exe_w38::AllocChecked<20, 1072>::Alloc, 107>;
