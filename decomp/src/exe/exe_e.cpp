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
// Every entry reads at least one of ecx/edx/esi before the first write to it
// (e.g. 0x00482470 starts `flds (%ecx)` / `fstps (%eax)` with both ecx and
// eax live-in), the signature of /GL+/LTCG custom calling conventions.
// ---------------------------------------------------------------------------
