#include "exe/exe_c.h"

// ---------------------------------------------------------------------------
// exe/exe_c unit — SpinTires.exe 0x00440000..0x0045ffff standard-ABI leaves.
// Skipped (LTCG custom-register ABIs, read-before-write ECX/EDX/EAX/ESI
// inputs, caller-clean `ret` despite stack args — not expressible as a
// standard C++ ABI in single-TU .obj mode; see the block comment at the
// bottom of this file for the full per-function evidence list):
//   0x00446290, 0x004469f0, 0x00447090, 0x00447e10, 0x00448280, 0x004488b0,
//   0x00448ae0, 0x00449110, 0x00449520, 0x0044a140, 0x0044a300, 0x0044a620,
//   0x0044a720, 0x0044a960, 0x0044a990, 0x0044ab50, 0x0044abc0, 0x0044ca10,
//   0x0044cbe0, 0x0044cce0, 0x0044d010, 0x0044d090, 0x0044d540, 0x0044df60,
//   0x0044e060, 0x0044e100, 0x0045e110, 0x0045e6e0, 0x0045e990, 0x0045edb0,
//   0x0045f630, 0x0045f670, 0x0045f920.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Referenced globals (exe address pinned by the // RELOC: annotations below;
// SpinTires.exe has no .reloc section so data references need explicit
// DIR32 relocation lines).
// ---------------------------------------------------------------------------
extern "C" u32 g_ExeVtbl1;    // SpinTires.exe 0x00BF661C
extern "C" u32 g_ExeVtbl2;    // SpinTires.exe 0x00C05D50
extern "C" void** g_ExeCce02c; // SpinTires.exe 0x00CCE02C (vector begin)
extern "C" void** g_ExeCce034; // SpinTires.exe 0x00CCE034 (vector end)
extern "C" double g_ExeC56e38; // SpinTires.exe 0x00C56E38 (65535.0)
extern "C" double g_ExeC56d68; // SpinTires.exe 0x00C56D68 (0.5)
extern "C" double g_ExeC56e40; // SpinTires.exe 0x00C56E40 (16.0)
extern "C" double g_ExeC56da0; // SpinTires.exe 0x00C56DA0 (2.0)

// ===========================================================================
// RB-tree rotate helpers
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00443090 ?Lrotate@Node11@exe_c@@QAEXPAUTree11@2@@Z size=76
void exe_c::Node11::Lrotate(exe_c::Tree11* tree) {
    exe_c::Node11* n2 = m_right;
    m_right = n2->m_left;
    if (!n2->m_left->m_isNil) {
        n2->m_left->m_parent = this;
    }
    n2->m_parent = m_parent;
    exe_c::Node11* head = tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = n2;
        n2->m_left = this;
        m_parent = n2;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = n2;
        n2->m_left = this;
        m_parent = n2;
    } else {
        m_parent->m_right = n2;
        n2->m_left = this;
        m_parent = n2;
    }
}

// FUNCTION: SpinTires.exe 0x004430f0 ?Rrotate@Node11@exe_c@@QAEXPAUTree11@2@@Z size=80
void exe_c::Node11::Rrotate(exe_c::Tree11* tree) {
    exe_c::Node11* n2 = m_left;
    m_left = n2->m_right;
    if (!n2->m_right->m_isNil) {
        n2->m_right->m_parent = this;
    }
    n2->m_parent = m_parent;
    exe_c::Node11* head = tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = n2;
        n2->m_right = this;
        m_parent = n2;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = n2;
        n2->m_right = this;
        m_parent = n2;
    } else {
        m_parent->m_left = n2;
        n2->m_right = this;
        m_parent = n2;
    }
}

// FUNCTION: SpinTires.exe 0x00444ac0 ?Lrotate@Node29@exe_c@@QAEXPAUTree29@2@@Z size=76
void exe_c::Node29::Lrotate(exe_c::Tree29* tree) {
    exe_c::Node29* n2 = m_right;
    m_right = n2->m_left;
    if (!n2->m_left->m_isNil) {
        n2->m_left->m_parent = this;
    }
    n2->m_parent = m_parent;
    exe_c::Node29* head = tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = n2;
        n2->m_left = this;
        m_parent = n2;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = n2;
        n2->m_left = this;
        m_parent = n2;
    } else {
        m_parent->m_right = n2;
        n2->m_left = this;
        m_parent = n2;
    }
}

// FUNCTION: SpinTires.exe 0x00444b30 ?Rrotate@Node29@exe_c@@QAEXPAUTree29@2@@Z size=80
void exe_c::Node29::Rrotate(exe_c::Tree29* tree) {
    exe_c::Node29* n2 = m_left;
    m_left = n2->m_right;
    if (!n2->m_right->m_isNil) {
        n2->m_right->m_parent = this;
    }
    n2->m_parent = m_parent;
    exe_c::Node29* head = tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = n2;
        n2->m_right = this;
        m_parent = n2;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = n2;
        n2->m_right = this;
        m_parent = n2;
    } else {
        m_parent->m_left = n2;
        n2->m_right = this;
        m_parent = n2;
    }
}

// FUNCTION: SpinTires.exe 0x00457040 ?Lrotate@Node21@exe_c@@QAEXPAUTree21@2@@Z size=76
void exe_c::Node21::Lrotate(exe_c::Tree21* tree) {
    exe_c::Node21* n2 = m_right;
    m_right = n2->m_left;
    if (!n2->m_left->m_isNil) {
        n2->m_left->m_parent = this;
    }
    n2->m_parent = m_parent;
    exe_c::Node21* head = tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = n2;
        n2->m_left = this;
        m_parent = n2;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = n2;
        n2->m_left = this;
        m_parent = n2;
    } else {
        m_parent->m_right = n2;
        n2->m_left = this;
        m_parent = n2;
    }
}

// FUNCTION: SpinTires.exe 0x004570a0 ?Rrotate@Node21@exe_c@@QAEXPAUTree21@2@@Z size=80
void exe_c::Node21::Rrotate(exe_c::Tree21* tree) {
    exe_c::Node21* n2 = m_left;
    m_left = n2->m_right;
    if (!n2->m_right->m_isNil) {
        n2->m_right->m_parent = this;
    }
    n2->m_parent = m_parent;
    exe_c::Node21* head = tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = n2;
        n2->m_right = this;
        m_parent = n2;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = n2;
        n2->m_right = this;
        m_parent = n2;
    } else {
        m_parent->m_left = n2;
        n2->m_right = this;
        m_parent = n2;
    }
}

// FUNCTION: SpinTires.exe 0x0045cb90 ?Lrotate@Node459@exe_c@@QAEXPAUTree459@2@@Z size=79
void exe_c::Node459::Lrotate(exe_c::Tree459* tree) {
    exe_c::Node459* n2 = m_right;
    m_right = n2->m_left;
    if (!n2->m_left->m_isNil) {
        n2->m_left->m_parent = this;
    }
    n2->m_parent = m_parent;
    exe_c::Node459* head = tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = n2;
        n2->m_left = this;
        m_parent = n2;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = n2;
        n2->m_left = this;
        m_parent = n2;
    } else {
        m_parent->m_right = n2;
        n2->m_left = this;
        m_parent = n2;
    }
}

// FUNCTION: SpinTires.exe 0x0045cbf0 ?Rrotate@Node459@exe_c@@QAEXPAUTree459@2@@Z size=83
void exe_c::Node459::Rrotate(exe_c::Tree459* tree) {
    exe_c::Node459* n2 = m_left;
    m_left = n2->m_right;
    if (!n2->m_right->m_isNil) {
        n2->m_right->m_parent = this;
    }
    n2->m_parent = m_parent;
    exe_c::Node459* head = tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = n2;
        n2->m_right = this;
        m_parent = n2;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = n2;
        n2->m_right = this;
        m_parent = n2;
    } else {
        m_parent->m_left = n2;
        n2->m_right = this;
        m_parent = n2;
    }
}

// FUNCTION: SpinTires.exe 0x0045ccf0 ?Lrotate@Node471@exe_c@@QAEXPAUTree471@2@@Z size=79
void exe_c::Node471::Lrotate(exe_c::Tree471* tree) {
    exe_c::Node471* n2 = m_right;
    m_right = n2->m_left;
    if (!n2->m_left->m_isNil) {
        n2->m_left->m_parent = this;
    }
    n2->m_parent = m_parent;
    exe_c::Node471* head = tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = n2;
        n2->m_left = this;
        m_parent = n2;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = n2;
        n2->m_left = this;
        m_parent = n2;
    } else {
        m_parent->m_right = n2;
        n2->m_left = this;
        m_parent = n2;
    }
}

// FUNCTION: SpinTires.exe 0x0045cd50 ?Rrotate@Node471@exe_c@@QAEXPAUTree471@2@@Z size=83
void exe_c::Node471::Rrotate(exe_c::Tree471* tree) {
    exe_c::Node471* n2 = m_left;
    m_left = n2->m_right;
    if (!n2->m_right->m_isNil) {
        n2->m_right->m_parent = this;
    }
    n2->m_parent = m_parent;
    exe_c::Node471* head = tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = n2;
        n2->m_right = this;
        m_parent = n2;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = n2;
        n2->m_right = this;
        m_parent = n2;
    } else {
        m_parent->m_left = n2;
        n2->m_right = this;
        m_parent = n2;
    }
}

// FUNCTION: SpinTires.exe 0x0045ce50 ?Lrotate@Node491@exe_c@@QAEXPAUTree491@2@@Z size=79
void exe_c::Node491::Lrotate(exe_c::Tree491* tree) {
    exe_c::Node491* n2 = m_right;
    m_right = n2->m_left;
    if (!n2->m_left->m_isNil) {
        n2->m_left->m_parent = this;
    }
    n2->m_parent = m_parent;
    exe_c::Node491* head = tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = n2;
        n2->m_left = this;
        m_parent = n2;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = n2;
        n2->m_left = this;
        m_parent = n2;
    } else {
        m_parent->m_right = n2;
        n2->m_left = this;
        m_parent = n2;
    }
}

// FUNCTION: SpinTires.exe 0x0045ceb0 ?Rrotate@Node491@exe_c@@QAEXPAUTree491@2@@Z size=83
void exe_c::Node491::Rrotate(exe_c::Tree491* tree) {
    exe_c::Node491* n2 = m_left;
    m_left = n2->m_right;
    if (!n2->m_right->m_isNil) {
        n2->m_right->m_parent = this;
    }
    n2->m_parent = m_parent;
    exe_c::Node491* head = tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = n2;
        n2->m_right = this;
        m_parent = n2;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = n2;
        n2->m_right = this;
        m_parent = n2;
    } else {
        m_parent->m_left = n2;
        n2->m_right = this;
        m_parent = n2;
    }
}

// FUNCTION: SpinTires.exe 0x0045cfb0 ?Lrotate@Node479@exe_c@@QAEXPAUTree479@2@@Z size=79
void exe_c::Node479::Lrotate(exe_c::Tree479* tree) {
    exe_c::Node479* n2 = m_right;
    m_right = n2->m_left;
    if (!n2->m_left->m_isNil) {
        n2->m_left->m_parent = this;
    }
    n2->m_parent = m_parent;
    exe_c::Node479* head = tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = n2;
        n2->m_left = this;
        m_parent = n2;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = n2;
        n2->m_left = this;
        m_parent = n2;
    } else {
        m_parent->m_right = n2;
        n2->m_left = this;
        m_parent = n2;
    }
}

// FUNCTION: SpinTires.exe 0x0045d010 ?Rrotate@Node479@exe_c@@QAEXPAUTree479@2@@Z size=83
void exe_c::Node479::Rrotate(exe_c::Tree479* tree) {
    exe_c::Node479* n2 = m_left;
    m_left = n2->m_right;
    if (!n2->m_right->m_isNil) {
        n2->m_right->m_parent = this;
    }
    n2->m_parent = m_parent;
    exe_c::Node479* head = tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = n2;
        n2->m_right = this;
        m_parent = n2;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = n2;
        n2->m_right = this;
        m_parent = n2;
    } else {
        m_parent->m_left = n2;
        n2->m_right = this;
        m_parent = n2;
    }
}

// FUNCTION: SpinTires.exe 0x0045d110 ?Lrotate@Node439@exe_c@@QAEXPAUTree439@2@@Z size=79
void exe_c::Node439::Lrotate(exe_c::Tree439* tree) {
    exe_c::Node439* n2 = m_right;
    m_right = n2->m_left;
    if (!n2->m_left->m_isNil) {
        n2->m_left->m_parent = this;
    }
    n2->m_parent = m_parent;
    exe_c::Node439* head = tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = n2;
        n2->m_left = this;
        m_parent = n2;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = n2;
        n2->m_left = this;
        m_parent = n2;
    } else {
        m_parent->m_right = n2;
        n2->m_left = this;
        m_parent = n2;
    }
}

// FUNCTION: SpinTires.exe 0x0045d170 ?Rrotate@Node439@exe_c@@QAEXPAUTree439@2@@Z size=83
void exe_c::Node439::Rrotate(exe_c::Tree439* tree) {
    exe_c::Node439* n2 = m_left;
    m_left = n2->m_right;
    if (!n2->m_right->m_isNil) {
        n2->m_right->m_parent = this;
    }
    n2->m_parent = m_parent;
    exe_c::Node439* head = tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = n2;
        n2->m_right = this;
        m_parent = n2;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = n2;
        n2->m_right = this;
        m_parent = n2;
    } else {
        m_parent->m_left = n2;
        n2->m_right = this;
        m_parent = n2;
    }
}

// ===========================================================================
// Guarded container-element counters
// ===========================================================================

// FUNCTION: SpinTires.exe 0x004448e0 ?count@Cnt28@exe_c@@QAEHXZ size=33
int exe_c::Cnt28::count() {
    s32 b = m_begin;
    if (b == 0) {
        return 0;
    }
    return (m_end - b) / 28;
}

// FUNCTION: SpinTires.exe 0x00444d40 ?count@Cnt52@exe_c@@QAEHXZ size=31
int exe_c::Cnt52::count() {
    s32 b = m_begin;
    if (b == 0) {
        return 0;
    }
    return (m_end - b) / 52;
}

// FUNCTION: SpinTires.exe 0x00451630 ?count@Cnt92@exe_c@@QAEHXZ size=33
int exe_c::Cnt92::count() {
    s32 b = m_begin;
    if (b == 0) {
        return 0;
    }
    return (m_end - b) / 92;
}

// FUNCTION: SpinTires.exe 0x00456b50 ?count@Cnt20@exe_c@@QAEHXZ size=31
int exe_c::Cnt20::count() {
    s32 b = m_begin;
    if (b == 0) {
        return 0;
    }
    return (m_end - b) / 20;
}

// FUNCTION: SpinTires.exe 0x00456bb0 ?count@Cnt96@exe_c@@QAEHXZ size=31
int exe_c::Cnt96::count() {
    s32 b = m_begin;
    if (b == 0) {
        return 0;
    }
    return (m_end - b) / 96;
}

// ===========================================================================
// Typed-pointer size getters
// ===========================================================================

// FUNCTION: SpinTires.exe 0x0044baa0 ?size@Vec8@exe_c@@QAEHXZ size=10
int exe_c::Vec8::size() {
    return m_last - m_first;
}

// FUNCTION: SpinTires.exe 0x0044bc70 ?size@Vec4a@exe_c@@QAEHXZ size=10
int exe_c::Vec4a::size() {
    return m_last - m_first;
}

// FUNCTION: SpinTires.exe 0x0044fbf0 ?size@Vec16@exe_c@@QAEHXZ size=10
int exe_c::Vec16::size() {
    return m_last - m_first;
}

// FUNCTION: SpinTires.exe 0x00451030 ?size@Vec4b@exe_c@@QAEHXZ size=10
int exe_c::Vec4b::size() {
    return m_last - m_first;
}

// ===========================================================================
// Byte-range emptiness probes
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00450dd0 ?empty4@RawA@exe_c@@QAE_NXZ size=15
bool exe_c::RawA::empty4() {
    return !((m_last - m_first) & -4);
}

// FUNCTION: SpinTires.exe 0x004524f0 ?empty4@RawB@exe_c@@QAE_NXZ size=15
bool exe_c::RawB::empty4() {
    return !((m_last - m_first) & -4);
}

// FUNCTION: SpinTires.exe 0x00451e10 ?empty256@RawC@exe_c@@QAE_NXZ size=17
bool exe_c::RawC::empty256() {
    return !((m_last - m_first) & -256);
}

// ===========================================================================
// Saturating decrement / masked getter
// ===========================================================================

// FUNCTION: SpinTires.exe 0x0044ab20 ?step@Decay@exe_c@@QAEHXZ size=24
s32 exe_c::Decay::step() {
    s32 v = m_v - 1;
    v = v > 0 ? v : 0;
    m_v = v;
    return v;
}

// FUNCTION: SpinTires.exe 0x0045f450 ?get@Masked@exe_c@@QAEIXZ size=9
u32 exe_c::Masked::get() {
    return m_flags & 0x3FFFFFFFu;
}

// ===========================================================================
// Refcount pair
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00451130 ?isZero@RefA@exe_c@@QAE_NXZ size=9
bool exe_c::RefA::isZero() {
    return m_refs == 0;
}

// FUNCTION: SpinTires.exe 0x00451160 ?release@RefA@exe_c@@QAEXXZ size=23
// LTCG isel residue (92.5%): target uses `add eax, 0xffffffff` for the
// decrement where every single-TU cl spelling (x-1, --x, x-=1, x+-1, ...;
// /O1 /O2 /Ox /Os /Ot /Og /Ob2 /GF, with/without /GS-) emits
// `sub eax, 1` or `dec eax`. The exe .text contains 136 `add reg,-1`
// sites vs zero in Game.dll, so this is a whole-program-backend isel
// trait, not a source spelling. Same length, same flags, same semantics.
void exe_c::RefA::release() {
    u32 n = m_refs;
    if (n == 0) {
        return;
    }
    n = n - 1;
    m_refs = n;
    if (n == 0) {
        m_ptr = 0;
    }
}

// FUNCTION: SpinTires.exe 0x00453150 ?isZero@RefB@exe_c@@QAE_NXZ size=9
bool exe_c::RefB::isZero() {
    return m_refs == 0;
}

// Residue: target `add eax, 0xffffffff` vs base `sub eax, 0x1` (register/schedule: instruction selection).
// FUNCTION: SpinTires.exe 0x00453220 ?release@RefB@exe_c@@QAEXXZ size=23
// (Same LTCG `add eax,-1` vs `sub eax,1` residue as RefA::release above.)
void exe_c::RefB::release() {
    u32 n = m_refs;
    if (n == 0) {
        return;
    }
    n = n - 1;
    m_refs = n;
    if (n == 0) {
        m_ptr = 0;
    }
}

// ===========================================================================
// 64-bit slot setters
// ===========================================================================

// FUNCTION: SpinTires.exe 0x0044e850 ?setA@QW@exe_c@@QAEXH@Z size=13
void exe_c::QW::setA(s32 v) {
    *reinterpret_cast<__int64*>(this) = v;
}

// FUNCTION: SpinTires.exe 0x0044e860 ?setB@QW@exe_c@@QAEXI@Z size=16
void exe_c::QW::setB(u32 v) {
    m_lo = v;
    m_hi = 0;
}

// FUNCTION: SpinTires.exe 0x0044e870 ?setC@QW@exe_c@@QAEPAU12@H@Z size=15
exe_c::QW* exe_c::QW::setC(s32 v) {
    *reinterpret_cast<__int64*>(this) = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x0044e880 ?setD@QW@exe_c@@QAEPAU12@I@Z size=18
exe_c::QW* exe_c::QW::setD(u32 v) {
    exe_c::QW* p = this;
    p->m_lo = v;
    p->m_hi = 0;
    return p;
}

// ===========================================================================
// Field setter
// ===========================================================================

// FUNCTION: SpinTires.exe 0x0044e950 ?set@FieldC@exe_c@@QAEXI@Z size=10
void exe_c::FieldC::set(u32 v) {
    m_v = v;
}

// ===========================================================================
// Pointer-plus-offset probes (cdecl)
// ===========================================================================

// FUNCTION: SpinTires.exe 0x0044e8b0 _FUN_0044e8b0 size=11
extern "C" void* __cdecl FUN_0044e8b0(void* p) {
    u8* c = reinterpret_cast<u8*>(p);
    return c + *reinterpret_cast<s8*>(c + 0x10);
}

// FUNCTION: SpinTires.exe 0x0044e990 _FUN_0044e990 size=20
extern "C" void* __cdecl FUN_0044e990(void* p) {
    u8* c = reinterpret_cast<u8*>(p);
    if (*(c + 0x18) == 1) {
        return c + *reinterpret_cast<s8*>(c + 0x10);
    }
    return 0;
}

// ===========================================================================
// Vtable store objects
// ===========================================================================

// FUNCTION: SpinTires.exe 0x0044ea70 ?init@VtA@exe_c@@QAEPAU12@XZ size=13
// RELOC: 0x04 DIR32 _g_ExeVtbl1
exe_c::VtA* exe_c::VtA::init() {
    exe_c::VtA* p = this;
    p->m_vtbl = &g_ExeVtbl1;
    p->m_flag = 0;
    return p;
}

// FUNCTION: SpinTires.exe 0x0044ed70 ?init@VtB@exe_c@@QAEPAU12@XZ size=9
// RELOC: 0x04 DIR32 _g_ExeVtbl2
exe_c::VtB* exe_c::VtB::init() {
    exe_c::VtB* p = this;
    p->m_vtbl = &g_ExeVtbl2;
    return p;
}

// ===========================================================================
// Bitfield clear
// ===========================================================================

// FUNCTION: SpinTires.exe 0x0044f4e0 ?clear@Packed@exe_c@@QAEPAU12@XZ size=27
exe_c::Packed* exe_c::Packed::clear() {
    exe_c::Packed* p = this;
    p->m_b = 0;
    p->m_c = 0;
    p->m_a = 0;
    p->m_word = 0;
    return p;
}

// ===========================================================================
// Guarded 14-byte-slot addressing
// ===========================================================================

// FUNCTION: SpinTires.exe 0x0044dec0 ?getAt@Slot14@exe_c@@QAEPAXI@Z size=33
void* exe_c::Slot14::getAt(u32 i) {
    if (m_flag == 0) {
        return 0;
    }
    return reinterpret_cast<u8*>(this) + (i + 3) * 14;
}

// FUNCTION: SpinTires.exe 0x0044df80 ?getAt@Slot14b@exe_c@@QAEPAXI@Z size=39
void* exe_c::Slot14b::getAt(u32 a) {
    if (m_flag == 0) {
        return 0;
    }
    return reinterpret_cast<u8*>(this) + 0x48 + a + m_n * 14;
}

// ===========================================================================
// 16-byte element array
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00457f90 ?at@Arr16@exe_c@@QAEPAXI@Z size=12
void* exe_c::Arr16::at(u32 i) {
    return &m_base[i];
}

// ===========================================================================
// Register-pair difference (fastcall)
// ===========================================================================

// FUNCTION: SpinTires.exe 0x00455fd0 @FUN_00455fd0@8 size=19
extern "C" int __fastcall FUN_00455fd0(exe_c::DiffSrc* e, exe_c::DiffSrc* d) {
    return ((d->m_a - e->m_a) >> 2) * 32 - e->m_b + d->m_b;
}

// FUNCTION: SpinTires.exe 0x004573b0 @FUN_004573b0@8 size=19
extern "C" int __fastcall FUN_004573b0(exe_c::DiffSrc* e, exe_c::DiffSrc* d) {
    return ((d->m_a - e->m_a) >> 2) * 32 - e->m_b + d->m_b;
}

// ===========================================================================
// Static vector count (cdecl; globals pinned by DIR32 relocs)
// ===========================================================================

// FUNCTION: SpinTires.exe 0x0045ab60 _FUN_0045ab60 size=24
// RELOC: 0x02 DIR32 _g_ExeCce02c
// RELOC: 0x0e DIR32 _g_ExeCce034
extern "C" int __cdecl FUN_0045ab60(void) {
    void** b = g_ExeCce02c;
    if (b == 0) {
        return 0;
    }
    return g_ExeCce034 - b;
}

// ===========================================================================
// x87 u16 triple conversion
// ===========================================================================

// Residue: target `<nop>` vs base `mov eax, edx` (register/schedule: redundant move elided).
// FUNCTION: SpinTires.exe 0x0044f740 ?convert@Converter@exe_c@@QAI?AUOut3@2@XZ size=92
// RELOC: 0x10 DIR32 _g_ExeC56e38
// RELOC: 0x1f DIR32 _g_ExeC56d68
// RELOC: 0x27 DIR32 _g_ExeC56e40
// RELOC: 0x2f DIR32 _g_ExeC56da0
exe_c::Out3 exe_c::Converter::convert() {
    exe_c::Out3 r;
    r.x = (float)((m_w0 / g_ExeC56e38 - g_ExeC56d68) * g_ExeC56e40 * g_ExeC56da0);
    r.y = (float)((m_w1 / g_ExeC56e38 - g_ExeC56d68) * g_ExeC56e40 * g_ExeC56da0);
    r.z = (float)((m_w2 / g_ExeC56e38 - g_ExeC56d68) * g_ExeC56e40 * g_ExeC56da0);
    return r;
}

// ---------------------------------------------------------------------------
// Pool-allocation dispatchers (25 instantiations of one template): the
// element count arrives in ECX; a non-positive count allocates through the
// operator-new thunk, otherwise it tail-calls the range's large allocator.
// ---------------------------------------------------------------------------

extern "C" void* __cdecl FUN_00593fa0(u32 size);
extern "C" void* __fastcall FUN_00446790(u32 n);
extern "C" void* __fastcall FUN_00446910(u32 n);
extern "C" void* __fastcall FUN_00446b80(u32 n);
extern "C" void* __fastcall FUN_00446c00(u32 n);
extern "C" void* __fastcall FUN_00446e00(u32 n);
extern "C" void* __fastcall FUN_00446fa0(u32 n);
extern "C" void* __fastcall FUN_00447010(u32 n);
extern "C" void* __fastcall FUN_00447110(u32 n);
extern "C" void* __fastcall FUN_00447200(u32 n);
extern "C" void* __fastcall FUN_00447280(u32 n);
extern "C" void* __fastcall FUN_00447340(u32 n);
extern "C" void* __fastcall FUN_004473c0(u32 n);
extern "C" void* __fastcall FUN_00447430(u32 n);
extern "C" void* __fastcall FUN_004474f0(u32 n);
extern "C" void* __fastcall FUN_0044aea0(u32 n);
extern "C" void* __fastcall FUN_0044ca90(u32 n);
extern "C" void* __fastcall FUN_0044cb80(u32 n);
extern "C" void* __fastcall FUN_00458e00(u32 n);
extern "C" void* __fastcall FUN_00458ee0(u32 n);
extern "C" void* __fastcall FUN_00459070(u32 n);
extern "C" void* __fastcall FUN_00459100(u32 n);
extern "C" void* __fastcall FUN_004591e0(u32 n);
extern "C" void* __fastcall FUN_004592c0(u32 n);
extern "C" void* __fastcall FUN_004593b0(u32 n);
extern "C" void* __fastcall FUN_004594a0(u32 n);

// FUNCTION: SpinTires.exe 0x00441110 @FUN_00441110@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_00446790
extern "C" void* __fastcall FUN_00441110(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00446790(n);
}

// FUNCTION: SpinTires.exe 0x00441a20 @FUN_00441a20@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_00446910
extern "C" void* __fastcall FUN_00441a20(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00446910(n);
}

// FUNCTION: SpinTires.exe 0x00442570 @FUN_00442570@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_00446b80
extern "C" void* __fastcall FUN_00442570(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00446b80(n);
}

// FUNCTION: SpinTires.exe 0x00442660 @FUN_00442660@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_00446c00
extern "C" void* __fastcall FUN_00442660(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00446c00(n);
}

// FUNCTION: SpinTires.exe 0x00442e20 @FUN_00442e20@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_00446e00
extern "C" void* __fastcall FUN_00442e20(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00446e00(n);
}

// FUNCTION: SpinTires.exe 0x00443770 @FUN_00443770@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_00446fa0
extern "C" void* __fastcall FUN_00443770(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00446fa0(n);
}

// FUNCTION: SpinTires.exe 0x00443850 @FUN_00443850@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_00447010
extern "C" void* __fastcall FUN_00443850(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00447010(n);
}

// FUNCTION: SpinTires.exe 0x00443b30 @FUN_00443b30@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_00447110
extern "C" void* __fastcall FUN_00443b30(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00447110(n);
}

// FUNCTION: SpinTires.exe 0x00443e90 @FUN_00443e90@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_00447200
extern "C" void* __fastcall FUN_00443e90(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00447200(n);
}

// FUNCTION: SpinTires.exe 0x00443f80 @FUN_00443f80@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_00447280
extern "C" void* __fastcall FUN_00443f80(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00447280(n);
}

// FUNCTION: SpinTires.exe 0x00444d00 @FUN_00444d00@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_00447340
extern "C" void* __fastcall FUN_00444d00(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00447340(n);
}

// FUNCTION: SpinTires.exe 0x00444e50 @FUN_00444e50@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_004473c0
extern "C" void* __fastcall FUN_00444e50(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_004473c0(n);
}

// FUNCTION: SpinTires.exe 0x00444f90 @FUN_00444f90@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_00447430
extern "C" void* __fastcall FUN_00444f90(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00447430(n);
}

// FUNCTION: SpinTires.exe 0x00445510 @FUN_00445510@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_004474f0
extern "C" void* __fastcall FUN_00445510(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_004474f0(n);
}

// FUNCTION: SpinTires.exe 0x0044af00 @FUN_0044af00@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_0044aea0
extern "C" void* __fastcall FUN_0044af00(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_0044aea0(n);
}

// FUNCTION: SpinTires.exe 0x0044c1e0 @FUN_0044c1e0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_0044ca90
extern "C" void* __fastcall FUN_0044c1e0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_0044ca90(n);
}

// FUNCTION: SpinTires.exe 0x0044c4b0 @FUN_0044c4b0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_0044cb80
extern "C" void* __fastcall FUN_0044c4b0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_0044cb80(n);
}

// FUNCTION: SpinTires.exe 0x00453d80 @FUN_00453d80@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_00458e00
extern "C" void* __fastcall FUN_00453d80(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00458e00(n);
}

// FUNCTION: SpinTires.exe 0x00454130 @FUN_00454130@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_00458ee0
extern "C" void* __fastcall FUN_00454130(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00458ee0(n);
}

// FUNCTION: SpinTires.exe 0x00454760 @FUN_00454760@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_00459070
extern "C" void* __fastcall FUN_00454760(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00459070(n);
}

// FUNCTION: SpinTires.exe 0x004548c0 @FUN_004548c0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_00459100
extern "C" void* __fastcall FUN_004548c0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00459100(n);
}

// FUNCTION: SpinTires.exe 0x00454ca0 @FUN_00454ca0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_004591e0
extern "C" void* __fastcall FUN_00454ca0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_004591e0(n);
}

// FUNCTION: SpinTires.exe 0x00454f90 @FUN_00454f90@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_004592c0
extern "C" void* __fastcall FUN_00454f90(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_004592c0(n);
}

// FUNCTION: SpinTires.exe 0x00455420 @FUN_00455420@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_004593b0
extern "C" void* __fastcall FUN_00455420(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_004593b0(n);
}

// FUNCTION: SpinTires.exe 0x004557a0 @FUN_004557a0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 _FUN_004594a0
extern "C" void* __fastcall FUN_004557a0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_004594a0(n);
}

// ---------------------------------------------------------------------------
// Global-pointer release helpers (2 instantiations of one template).
// ---------------------------------------------------------------------------
extern "C" void* g_ExeCcf088;  // SpinTires.exe 0x00CCF088
extern "C" void __cdecl FUN_00593f9a(void* p);

// FUNCTION: SpinTires.exe 0x0044b990 _FUN_0044b990 size=13
// RELOC: 0x1 DIR32 _g_ExeCcf088
// RELOC: 0x7 REL32 _FUN_00593f9a
extern "C" void FUN_0044b990() {
    FUN_00593f9a(g_ExeCcf088);
}

// FUNCTION: SpinTires.exe 0x0044be00 _FUN_0044be00 size=13
// RELOC: 0x1 DIR32 _g_ExeCcf088
// RELOC: 0x7 REL32 _FUN_00593f9a
extern "C" void FUN_0044be00() {
    FUN_00593f9a(g_ExeCcf088);
}

// ---------------------------------------------------------------------------
// Guarded release of a global object.
// ---------------------------------------------------------------------------
extern "C" void* g_ExeCcc468;  // SpinTires.exe 0x00CCC468
extern "C" void __cdecl FUN_0058dfb0(void* p, int n);

// FUNCTION: SpinTires.exe 0x0044d300 _FUN_0044d300 size=21
// RELOC: 0x1 DIR32 _g_ExeCcc468
// RELOC: 0xd REL32 _FUN_0058dfb0
extern "C" void FUN_0044d300() {
    if (g_ExeCcc468) {
        FUN_0058dfb0(g_ExeCcc468, 2);
    }
}

// ---------------------------------------------------------------------------
// Constant-count allocator forwarders (8 instantiations): the count 1 is
// materialised in ECX and the allocator is tail-called.
// ---------------------------------------------------------------------------
extern "C" void __fastcall FUN_004474a0(int n);
extern "C" void __fastcall FUN_00447540(int n);
extern "C" void __fastcall FUN_00459700(int n);
extern "C" void __fastcall FUN_0045eff0(int n);
extern "C" void __fastcall FUN_0045f050(int n);
extern "C" void __fastcall FUN_0045f0b0(int n);
extern "C" void __fastcall FUN_0045f110(int n);
extern "C" void __fastcall FUN_0045f170(int n);

// FUNCTION: SpinTires.exe 0x00445340 _FUN_00445340 size=10
// RELOC: 0x6 REL32 FUN_004474a0
extern "C" void FUN_00445340() {
    FUN_004474a0(1);
}

// FUNCTION: SpinTires.exe 0x00445bc0 _FUN_00445bc0 size=10
// RELOC: 0x6 REL32 FUN_00447540
extern "C" void FUN_00445bc0() {
    FUN_00447540(1);
}

// FUNCTION: SpinTires.exe 0x00457a90 _FUN_00457a90 size=10
// RELOC: 0x6 REL32 FUN_00459700
extern "C" void FUN_00457a90() {
    FUN_00459700(1);
}

// FUNCTION: SpinTires.exe 0x0045d9d0 _FUN_0045d9d0 size=10
// RELOC: 0x6 REL32 FUN_0045eff0
extern "C" void FUN_0045d9d0() {
    FUN_0045eff0(1);
}

// FUNCTION: SpinTires.exe 0x0045da40 _FUN_0045da40 size=10
// RELOC: 0x6 REL32 FUN_0045f050
extern "C" void FUN_0045da40() {
    FUN_0045f050(1);
}

// FUNCTION: SpinTires.exe 0x0045dab0 _FUN_0045dab0 size=10
// RELOC: 0x6 REL32 FUN_0045f0b0
extern "C" void FUN_0045dab0() {
    FUN_0045f0b0(1);
}

// FUNCTION: SpinTires.exe 0x0045db20 _FUN_0045db20 size=10
// RELOC: 0x6 REL32 FUN_0045f110
extern "C" void FUN_0045db20() {
    FUN_0045f110(1);
}

// FUNCTION: SpinTires.exe 0x0045db90 _FUN_0045db90 size=10
// RELOC: 0x6 REL32 FUN_0045f170
extern "C" void FUN_0045db90() {
    FUN_0045f170(1);
}

// ---------------------------------------------------------------------------
// this-adjusting forwarders (3 instantiations): shift ECX by the base
// subobject offset and tail-call the base implementation.
// Residue (70%, register/schedule: instruction selection): target emits
// `sub ecx, 0x28` while every single-TU cl spelling (pointer arithmetic,
// integer cast, scaled index, u8* local) emits the exe's `add ecx, -0x28`
// form (same length, same flags, same semantics).
// ---------------------------------------------------------------------------
struct Big28 { u8 pad[0x28]; };
struct Small4 { u32 w; };
extern "C" void __fastcall FUN_0043bf00(void* self);
extern "C" void __fastcall FUN_0043bf20(void* self);
extern "C" void __fastcall FUN_0044b380(void* self);

// FUNCTION: SpinTires.exe 0x0044a940 @FUN_0044a940@4 size=8
// RELOC: 0x4 REL32 _FUN_0043bf00
extern "C" void __fastcall FUN_0044a940(void* self) {
    FUN_0043bf00((Big28*)self - 1);
}

// FUNCTION: SpinTires.exe 0x0044a950 @FUN_0044a950@4 size=8
// RELOC: 0x4 REL32 _FUN_0043bf20
extern "C" void __fastcall FUN_0044a950(void* self) {
    FUN_0043bf20((Small4*)self - 1);
}

// FUNCTION: SpinTires.exe 0x0044d0e0 @FUN_0044d0e0@4 size=8
// RELOC: 0x4 REL32 _FUN_0044b380
extern "C" void __fastcall FUN_0044d0e0(void* self) {
    FUN_0044b380((Big28*)self - 1);
}

// ---------------------------------------------------------------------------
// Function-pointer callback holders (8 instantiations): load the bound
// context and callback, then tail-jump with the context in ECX.
// Residue (97.5%, register/schedule): target loads the callback into EDX
// (`mov edx, [eax+0x10]; jmp edx`); every source spelling tried (direct call,
// named locals, PMF, thiscall/fastcall pointer types) allocates EAX.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00450690 ?invoke@Disp450690@exe_c@@QAEXXZ size=10
void exe_c::Disp450690::invoke() {
    ((void(__fastcall*)(void*))m_fn)(m_ctx);
}

// FUNCTION: SpinTires.exe 0x00450730 ?invoke@Disp450730@exe_c@@QAEXXZ size=10
void exe_c::Disp450730::invoke() {
    ((void(__fastcall*)(void*))m_fn)(m_ctx);
}

// FUNCTION: SpinTires.exe 0x004507d0 ?invoke@Disp4507d0@exe_c@@QAEXXZ size=10
void exe_c::Disp4507d0::invoke() {
    ((void(__fastcall*)(void*))m_fn)(m_ctx);
}

// FUNCTION: SpinTires.exe 0x00450870 ?invoke@Disp450870@exe_c@@QAEXXZ size=10
void exe_c::Disp450870::invoke() {
    ((void(__fastcall*)(void*))m_fn)(m_ctx);
}

// FUNCTION: SpinTires.exe 0x00450910 ?invoke@Disp450910@exe_c@@QAEXXZ size=10
void exe_c::Disp450910::invoke() {
    ((void(__fastcall*)(void*))m_fn)(m_ctx);
}

// FUNCTION: SpinTires.exe 0x004509b0 ?invoke@Disp4509b0@exe_c@@QAEXXZ size=10
void exe_c::Disp4509b0::invoke() {
    ((void(__fastcall*)(void*))m_fn)(m_ctx);
}

// FUNCTION: SpinTires.exe 0x00450a50 ?invoke@Disp450a50@exe_c@@QAEXXZ size=10
void exe_c::Disp450a50::invoke() {
    ((void(__fastcall*)(void*))m_fn)(m_ctx);
}

// FUNCTION: SpinTires.exe 0x00450af0 ?invoke@Disp450af0@exe_c@@QAEXXZ size=10
void exe_c::Disp450af0::invoke() {
    ((void(__fastcall*)(void*))m_fn)(m_ctx);
}

// ---------------------------------------------------------------------------
// Null-pointer predicates over a helper-returned slot (3 instantiations).
// ---------------------------------------------------------------------------
extern "C" int* __cdecl FUN_00414770();
extern "C" int* __cdecl FUN_0044be20();
extern "C" int* __cdecl FUN_00433120();

// FUNCTION: SpinTires.exe 0x0044b670 _FUN_0044b670 size=15
// RELOC: 0x1 REL32 _FUN_00414770
extern "C" bool __cdecl FUN_0044b670() {
    return *FUN_00414770() != 0;
}

// FUNCTION: SpinTires.exe 0x0044b8f0 _FUN_0044b8f0 size=15
// RELOC: 0x1 REL32 _FUN_0044be20
extern "C" bool __cdecl FUN_0044b8f0() {
    return *FUN_0044be20() != 0;
}

// FUNCTION: SpinTires.exe 0x00450bc0 _FUN_00450bc0 size=15
// RELOC: 0x1 REL32 _FUN_00433120
extern "C" bool __cdecl FUN_00450bc0() {
    return *FUN_00433120() != 0;
}

// ---------------------------------------------------------------------------
// Global buffer teardown: release the payload(s) and null the three-word
// global record.
// ---------------------------------------------------------------------------
extern "C" void* g_ExeCcf094;  // SpinTires.exe 0x00CCF094
extern "C" void* g_ExeCcf098;  // SpinTires.exe 0x00CCF098
extern "C" void* g_ExeCcf09c;  // SpinTires.exe 0x00CCF09C

// FUNCTION: SpinTires.exe 0x0044bd60 _FUN_0044bd60 size=49
// RELOC: 0x1 DIR32 _g_ExeCcf094
// RELOC: 0xb REL32 _FUN_00593f9a
// RELOC: 0x14 DIR32 _g_ExeCcf094
// RELOC: 0x1e DIR32 _g_ExeCcf098
// RELOC: 0x28 DIR32 _g_ExeCcf09c
extern "C" void FUN_0044bd60() {
    if (g_ExeCcf094) {
        FUN_00593f9a(g_ExeCcf094);
    }
    g_ExeCcf094 = 0;
    g_ExeCcf098 = 0;
    g_ExeCcf09c = 0;
}

// FUNCTION: SpinTires.exe 0x0044b840 _FUN_0044b840 size=61
// RELOC: 0x1 DIR32 _g_ExeCcf094
// RELOC: 0xb REL32 _FUN_00593f9a
// RELOC: 0x13 DIR32 _g_ExeCcf088
// RELOC: 0x1a DIR32 _g_ExeCcf094
// RELOC: 0x24 DIR32 _g_ExeCcf098
// RELOC: 0x2e DIR32 _g_ExeCcf09c
// RELOC: 0x37 REL32 _FUN_00593f9a
extern "C" void FUN_0044b840() {
    if (g_ExeCcf094) {
        FUN_00593f9a(g_ExeCcf094);
    }
    void* p = g_ExeCcf088;
    g_ExeCcf094 = 0;
    g_ExeCcf098 = 0;
    g_ExeCcf09c = 0;
    FUN_00593f9a(p);
}

// ---------------------------------------------------------------------------
// this-forwarding wrappers (2 instantiations): pass the object pointer on the
// stack to a cdecl helper, then discard it.
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_00453160(void* self);
extern "C" void __cdecl FUN_00459e60(void* self);

// FUNCTION: SpinTires.exe 0x00451140 @FUN_00451140@4 size=8
// RELOC: 0x2 REL32 _FUN_00453160
extern "C" void __fastcall FUN_00451140(void* self) {
    FUN_00453160(self);
}

// FUNCTION: SpinTires.exe 0x004580b0 @FUN_004580b0@4 size=8
// RELOC: 0x2 REL32 _FUN_00459e60
extern "C" void __fastcall FUN_004580b0(void* self) {
    FUN_00459e60(self);
}

// ---------------------------------------------------------------------------
// Initialise-and-return-this wrappers (2 instantiations).
// ---------------------------------------------------------------------------
extern "C" void __fastcall FUN_00457ba0(void* self);
extern "C" void __fastcall FUN_00457c40(void* self);

// FUNCTION: SpinTires.exe 0x00457510 @FUN_00457510@4 size=12
// RELOC: 0x4 REL32 _FUN_00457ba0
extern "C" void* __fastcall FUN_00457510(void* self) {
    FUN_00457ba0(self);
    return self;
}

// FUNCTION: SpinTires.exe 0x004575f0 @FUN_004575f0@4 size=12
// RELOC: 0x4 REL32 _FUN_00457c40
extern "C" void* __fastcall FUN_004575f0(void* self) {
    FUN_00457c40(self);
    return self;
}

// ---------------------------------------------------------------------------
// Callback dispatchers (8 instantiations): forward the first of four stack
// arguments to the bound callback with the bound object as `this`.
// ---------------------------------------------------------------------------
typedef void (__thiscall *DispFn)(void*, int);

// FUNCTION: SpinTires.exe 0x004506a0 ?invoke@Disp4506a0@exe_c@@QAEXHHHH@Z size=18
void exe_c::Disp4506a0::invoke(int a, int b, int c, int d) {
    ((DispFn)m_fn)(m_obj, a);
}

// FUNCTION: SpinTires.exe 0x00450740 ?invoke@Disp450740@exe_c@@QAEXHHHH@Z size=18
void exe_c::Disp450740::invoke(int a, int b, int c, int d) {
    ((DispFn)m_fn)(m_obj, a);
}

// FUNCTION: SpinTires.exe 0x004507e0 ?invoke@Disp4507e0@exe_c@@QAEXHHHH@Z size=18
void exe_c::Disp4507e0::invoke(int a, int b, int c, int d) {
    ((DispFn)m_fn)(m_obj, a);
}

// FUNCTION: SpinTires.exe 0x00450880 ?invoke@Disp450880@exe_c@@QAEXHHHH@Z size=18
void exe_c::Disp450880::invoke(int a, int b, int c, int d) {
    ((DispFn)m_fn)(m_obj, a);
}

// FUNCTION: SpinTires.exe 0x00450920 ?invoke@Disp450920@exe_c@@QAEXHHHH@Z size=18
void exe_c::Disp450920::invoke(int a, int b, int c, int d) {
    ((DispFn)m_fn)(m_obj, a);
}

// FUNCTION: SpinTires.exe 0x004509c0 ?invoke@Disp4509c0@exe_c@@QAEXHHHH@Z size=18
void exe_c::Disp4509c0::invoke(int a, int b, int c, int d) {
    ((DispFn)m_fn)(m_obj, a);
}

// FUNCTION: SpinTires.exe 0x00450a60 ?invoke@Disp450a60@exe_c@@QAEXHHHH@Z size=18
void exe_c::Disp450a60::invoke(int a, int b, int c, int d) {
    ((DispFn)m_fn)(m_obj, a);
}

// FUNCTION: SpinTires.exe 0x00450b00 ?invoke@Disp450b00@exe_c@@QAEXHHHH@Z size=18
void exe_c::Disp450b00::invoke(int a, int b, int c, int d) {
    ((DispFn)m_fn)(m_obj, a);
}
// ---------------------------------------------------------------------------
// Tiny field accessors (16 instantiations across 6 shapes).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0044e7e0 ?get@Acc44e7e0@exe_c@@QAEIXZ size=4
u32 exe_c::Acc44e7e0::get() { return m_v; }

// FUNCTION: SpinTires.exe 0x0044e830 ?get@Acc44e830@exe_c@@QAEIXZ size=4
u32 exe_c::Acc44e830::get() { return m_v; }

// FUNCTION: SpinTires.exe 0x0044e960 ?get@Acc44e960@exe_c@@QAEIXZ size=4
u32 exe_c::Acc44e960::get() { return m_v; }

// FUNCTION: SpinTires.exe 0x0044ea20 ?get@Acc44ea20@exe_c@@QAEIXZ size=4
u32 exe_c::Acc44ea20::get() { return m_v; }

// FUNCTION: SpinTires.exe 0x00457fa0 ?get@Acc457fa0@exe_c@@QAEIXZ size=4
u32 exe_c::Acc457fa0::get() { return m_v; }

// FUNCTION: SpinTires.exe 0x0044e970 ?get@Acc44e970@exe_c@@QAEPAXXZ size=4
void* exe_c::Acc44e970::get() { return &m_field; }

// FUNCTION: SpinTires.exe 0x0044e980 ?get@Acc44e980@exe_c@@QAEPAXXZ size=7
void* exe_c::Acc44e980::get() { return &m_field; }

// FUNCTION: SpinTires.exe 0x0044e9b0 ?get@Acc44e9b0@exe_c@@QAEPAXXZ size=7
void* exe_c::Acc44e9b0::get() { return &m_field; }

// FUNCTION: SpinTires.exe 0x0044b560 ?get@Acc44b560@exe_c@@QAEPAU12@XZ size=3
exe_c::Acc44b560* exe_c::Acc44b560::get() { return this; }

// FUNCTION: SpinTires.exe 0x0044e840 ?get@Acc44e840@exe_c@@QAEPAU12@XZ size=3
exe_c::Acc44e840* exe_c::Acc44e840::get() { return this; }

// FUNCTION: SpinTires.exe 0x0044e150 ?get@Acc44e150@exe_c@@QAE_JXZ size=7
__int64 exe_c::Acc44e150::get() { return m_q; }

// FUNCTION: SpinTires.exe 0x0044e1b0 ?get@Acc44e1b0@exe_c@@QAE_JXZ size=7
__int64 exe_c::Acc44e1b0::get() { return m_q; }

// FUNCTION: SpinTires.exe 0x0044e7f0 ?get@Acc44e7f0@exe_c@@QAEHXZ size=5
int exe_c::Acc44e7f0::get() { return m_b; }

// FUNCTION: SpinTires.exe 0x0044e820 ?get@Acc44e820@exe_c@@QAEHXZ size=5
int exe_c::Acc44e820::get() { return m_b; }

// FUNCTION: SpinTires.exe 0x0044e810 ?get@Acc44e810@exe_c@@QAEPAXXZ size=3
void* exe_c::Acc44e810::get() { return m_p; }

// FUNCTION: SpinTires.exe 0x0044e8a0 ?get@Acc44e8a0@exe_c@@QAEPAXXZ size=3
void* exe_c::Acc44e8a0::get() { return m_p; }

// ---------------------------------------------------------------------------
// LTCG custom-register ABI functions in 0x00440000..0x0045ffff (documented
// blockers, not reconstructed). Each reads one or more of ESI/EDI/EDX/ECX/EAX
// before writing it, and/or cleans no stack args despite `ret`, which no
// standard __cdecl/__stdcall/__thiscall/__fastcall signature can express in
// single-TU cl /c output:
//   0x00446290 (150B): x87 mat4 mul-add, inputs ESI/ECX/EDX (+EAX out buf).
//   0x004469f0, 0x00447090, 0x00448280, 0x004488b0, 0x0044ca10, 0x0044cce0
//     (35B): copy loop, src in ECX, end in EDX, dest at [esp+4], `ret` (no
//     cleanup) — caller-clean with register inputs.
//   0x00447e10, 0x00448ae0, 0x0044cbe0 (40B): counted fill, count in ECX,
//     src in EDX, dest in EAX, extra arg at [esp+4], `ret`.
//   0x00449110, 0x00449520 (38B): copy loop, src at [esp+4], end in EDX,
//     dest in EAX (read-before-write), `ret`.
//   0x0044a140, 0x0044a300, 0x0044d010 (39B): backward copy loop, end at
//     [esp+4], src in ECX, dest in EAX, `ret`.
//   0x0044a620, 0x0044a720, 0x0044d090 (42B): copy loop with null dest check,
//     src at [esp+4], end in EDX, dest in EAX, `ret`.
//   0x0044a960 (39B): x87 vec4*scale, vec in ECX, scalar at [esp+4], out in
//     EAX, `ret 4`.
//   0x0044a990 (40B): x87 vec4 add, lhs in ECX, rhs at [esp+4], out in EAX,
//     `ret 4`.
//   0x0044ab50 (26B): x87 vec3+w copy, src in ECX, out in EAX, `ret 4`.
//   0x0044abc0 (39B): x87 dot(rgb, 0.299/0.587/0.114) — vec in EAX,
//     returns ST(0).
//   0x0044d540 (28B): writes through ESI (input), this in ECX, index in EAX.
//   0x0044df60 (28B): EAX index input, this in ECX.
//   0x0044e060 (28B): EAX index input, this in ECX.
//   0x0044e100 (24B): EAX index input, this in ECX.
//   0x0045e110 (52B): counted 16B fill, count ECX, src EDX, dest EAX, `ret`.
//   0x0045e6e0 (47B): 16B copy loop, src ECX, end EDX, dest at [esp+4], `ret`.
//   0x0045e990 (53B): 20B copy loop, src ECX, end EDX, dest at [esp+4], `ret`.
//   0x0045edb0 (58B): counted 20B fill, count ECX, src EDX, dest EAX, `ret`.
//   0x0045f630 (50B): 16B copy loop, src at [esp+4], end EDX, dest EAX, `ret`.
//   0x0045f670 (54B): copy loop with null check, src at [esp+4], end EDX,
//     dest EAX, `ret`.
//   0x0045f920 (56B): 20B copy loop, src at [esp+4], end EDX, dest EAX, `ret`.
// ---------------------------------------------------------------------------

// ===========================================================================
// Second-pass coverage: empty returns, constant getters and stdcall stubs.
// Each shape is a distinct compiler-generated leaf, verified byte-for-byte
// against the retail image.  (No LTCG custom-register inputs.)
// ===========================================================================

// --- Empty void functions (ret) ---
// FUNCTION: SpinTires.exe 0x00440140 _FUN_00440140 size=1
extern "C" void FUN_00440140() {}
// FUNCTION: SpinTires.exe 0x00440200 _FUN_00440200 size=1
extern "C" void FUN_00440200() {}
// FUNCTION: SpinTires.exe 0x00440380 _FUN_00440380 size=1
extern "C" void FUN_00440380() {}
// FUNCTION: SpinTires.exe 0x00440410 _FUN_00440410 size=1
extern "C" void FUN_00440410() {}
// FUNCTION: SpinTires.exe 0x00440610 _FUN_00440610 size=1
extern "C" void FUN_00440610() {}
// FUNCTION: SpinTires.exe 0x004406f0 _FUN_004406f0 size=1
extern "C" void FUN_004406f0() {}
// FUNCTION: SpinTires.exe 0x00440dd0 _FUN_00440dd0 size=1
extern "C" void FUN_00440dd0() {}
// FUNCTION: SpinTires.exe 0x004417c0 _FUN_004417c0 size=1
extern "C" void FUN_004417c0() {}
// FUNCTION: SpinTires.exe 0x00441a50 _FUN_00441a50 size=1
extern "C" void FUN_00441a50() {}
// FUNCTION: SpinTires.exe 0x00441d60 _FUN_00441d60 size=1
extern "C" void FUN_00441d60() {}
// FUNCTION: SpinTires.exe 0x004422e0 _FUN_004422e0 size=1
extern "C" void FUN_004422e0() {}
// FUNCTION: SpinTires.exe 0x004431c0 _FUN_004431c0 size=1
extern "C" void FUN_004431c0() {}
// FUNCTION: SpinTires.exe 0x00443580 _FUN_00443580 size=1
extern "C" void FUN_00443580() {}
// FUNCTION: SpinTires.exe 0x00443690 _FUN_00443690 size=1
extern "C" void FUN_00443690() {}
// FUNCTION: SpinTires.exe 0x004437a0 _FUN_004437a0 size=1
extern "C" void FUN_004437a0() {}
// FUNCTION: SpinTires.exe 0x00443c20 _FUN_00443c20 size=1
extern "C" void FUN_00443c20() {}
// FUNCTION: SpinTires.exe 0x00444da0 _FUN_00444da0 size=1
extern "C" void FUN_00444da0() {}
// FUNCTION: SpinTires.exe 0x004464a0 _FUN_004464a0 size=1
extern "C" void FUN_004464a0() {}
// FUNCTION: SpinTires.exe 0x004464f0 _FUN_004464f0 size=1
extern "C" void FUN_004464f0() {}
// FUNCTION: SpinTires.exe 0x004466e0 _FUN_004466e0 size=1
extern "C" void FUN_004466e0() {}
// FUNCTION: SpinTires.exe 0x00446780 _FUN_00446780 size=1
extern "C" void FUN_00446780() {}
// FUNCTION: SpinTires.exe 0x00446880 _FUN_00446880 size=1
extern "C" void FUN_00446880() {}
// FUNCTION: SpinTires.exe 0x00446ae0 _FUN_00446ae0 size=1
extern "C" void FUN_00446ae0() {}
// FUNCTION: SpinTires.exe 0x00446b70 _FUN_00446b70 size=1
extern "C" void FUN_00446b70() {}
// FUNCTION: SpinTires.exe 0x00446bf0 _FUN_00446bf0 size=1
extern "C" void FUN_00446bf0() {}
// FUNCTION: SpinTires.exe 0x00446df0 _FUN_00446df0 size=1
extern "C" void FUN_00446df0() {}
// FUNCTION: SpinTires.exe 0x00446ea0 _FUN_00446ea0 size=1
extern "C" void FUN_00446ea0() {}
// FUNCTION: SpinTires.exe 0x00446f30 _FUN_00446f30 size=1
extern "C" void FUN_00446f30() {}
// FUNCTION: SpinTires.exe 0x00446f60 _FUN_00446f60 size=1
extern "C" void FUN_00446f60() {}
// FUNCTION: SpinTires.exe 0x00446f70 _FUN_00446f70 size=1
extern "C" void FUN_00446f70() {}
// FUNCTION: SpinTires.exe 0x00446f90 _FUN_00446f90 size=1
extern "C" void FUN_00446f90() {}
// FUNCTION: SpinTires.exe 0x00446ff0 _FUN_00446ff0 size=1
extern "C" void FUN_00446ff0() {}
// FUNCTION: SpinTires.exe 0x00447000 _FUN_00447000 size=1
extern "C" void FUN_00447000() {}
// FUNCTION: SpinTires.exe 0x00447100 _FUN_00447100 size=1
extern "C" void FUN_00447100() {}
// FUNCTION: SpinTires.exe 0x004471f0 _FUN_004471f0 size=1
extern "C" void FUN_004471f0() {}
// FUNCTION: SpinTires.exe 0x00447270 _FUN_00447270 size=1
extern "C" void FUN_00447270() {}
// FUNCTION: SpinTires.exe 0x00447490 _FUN_00447490 size=1
extern "C" void FUN_00447490() {}
// FUNCTION: SpinTires.exe 0x00447590 _FUN_00447590 size=1
extern "C" void FUN_00447590() {}
// FUNCTION: SpinTires.exe 0x004475a0 _FUN_004475a0 size=1
extern "C" void FUN_004475a0() {}
// FUNCTION: SpinTires.exe 0x004475c0 _FUN_004475c0 size=1
extern "C" void FUN_004475c0() {}
// FUNCTION: SpinTires.exe 0x00447a80 _FUN_00447a80 size=1
extern "C" void FUN_00447a80() {}
// FUNCTION: SpinTires.exe 0x00447b10 _FUN_00447b10 size=1
extern "C" void FUN_00447b10() {}
// FUNCTION: SpinTires.exe 0x00447c40 _FUN_00447c40 size=1
extern "C" void FUN_00447c40() {}
// FUNCTION: SpinTires.exe 0x00447cb0 _FUN_00447cb0 size=1
extern "C" void FUN_00447cb0() {}
// FUNCTION: SpinTires.exe 0x00447d10 _FUN_00447d10 size=1
extern "C" void FUN_00447d10() {}
// FUNCTION: SpinTires.exe 0x00447d50 _FUN_00447d50 size=1
extern "C" void FUN_00447d50() {}
// FUNCTION: SpinTires.exe 0x00447e80 _FUN_00447e80 size=1
extern "C" void FUN_00447e80() {}
// FUNCTION: SpinTires.exe 0x00447fb0 _FUN_00447fb0 size=1
extern "C" void FUN_00447fb0() {}
// FUNCTION: SpinTires.exe 0x00448010 _FUN_00448010 size=1
extern "C" void FUN_00448010() {}
// FUNCTION: SpinTires.exe 0x00448120 _FUN_00448120 size=1
extern "C" void FUN_00448120() {}
// FUNCTION: SpinTires.exe 0x00448170 _FUN_00448170 size=1
extern "C" void FUN_00448170() {}
// FUNCTION: SpinTires.exe 0x00448220 _FUN_00448220 size=1
extern "C" void FUN_00448220() {}
// FUNCTION: SpinTires.exe 0x00448360 _FUN_00448360 size=1
extern "C" void FUN_00448360() {}
// FUNCTION: SpinTires.exe 0x004483b0 _FUN_004483b0 size=1
extern "C" void FUN_004483b0() {}
// FUNCTION: SpinTires.exe 0x00448420 _FUN_00448420 size=1
extern "C" void FUN_00448420() {}
// FUNCTION: SpinTires.exe 0x004484b0 _FUN_004484b0 size=1
extern "C" void FUN_004484b0() {}
// FUNCTION: SpinTires.exe 0x004487c0 _FUN_004487c0 size=1
extern "C" void FUN_004487c0() {}
// FUNCTION: SpinTires.exe 0x00448820 _FUN_00448820 size=1
extern "C" void FUN_00448820() {}
// FUNCTION: SpinTires.exe 0x00448850 _FUN_00448850 size=1
extern "C" void FUN_00448850() {}
// FUNCTION: SpinTires.exe 0x00448880 _FUN_00448880 size=1
extern "C" void FUN_00448880() {}
// FUNCTION: SpinTires.exe 0x00448930 _FUN_00448930 size=1
extern "C" void FUN_00448930() {}
// FUNCTION: SpinTires.exe 0x004489a0 _FUN_004489a0 size=1
extern "C" void FUN_004489a0() {}
// FUNCTION: SpinTires.exe 0x00448b10 _FUN_00448b10 size=1
extern "C" void FUN_00448b10() {}
// FUNCTION: SpinTires.exe 0x00448e70 _FUN_00448e70 size=1
extern "C" void FUN_00448e70() {}
// FUNCTION: SpinTires.exe 0x00448ed0 _FUN_00448ed0 size=1
extern "C" void FUN_00448ed0() {}
// FUNCTION: SpinTires.exe 0x00448f10 _FUN_00448f10 size=1
extern "C" void FUN_00448f10() {}
// FUNCTION: SpinTires.exe 0x00448f40 _FUN_00448f40 size=1
extern "C" void FUN_00448f40() {}
// FUNCTION: SpinTires.exe 0x00448fc0 _FUN_00448fc0 size=1
extern "C" void FUN_00448fc0() {}
// FUNCTION: SpinTires.exe 0x00448fe0 _FUN_00448fe0 size=1
extern "C" void FUN_00448fe0() {}
// FUNCTION: SpinTires.exe 0x00449b10 _FUN_00449b10 size=1
extern "C" void FUN_00449b10() {}
// FUNCTION: SpinTires.exe 0x00449b70 _FUN_00449b70 size=1
extern "C" void FUN_00449b70() {}
// FUNCTION: SpinTires.exe 0x00449bb0 _FUN_00449bb0 size=1
extern "C" void FUN_00449bb0() {}
// FUNCTION: SpinTires.exe 0x00449be0 _FUN_00449be0 size=1
extern "C" void FUN_00449be0() {}
// FUNCTION: SpinTires.exe 0x00449c60 _FUN_00449c60 size=1
extern "C" void FUN_00449c60() {}
// FUNCTION: SpinTires.exe 0x00449c80 _FUN_00449c80 size=1
extern "C" void FUN_00449c80() {}
// FUNCTION: SpinTires.exe 0x00449ee0 _FUN_00449ee0 size=1
extern "C" void FUN_00449ee0() {}
// FUNCTION: SpinTires.exe 0x00449f10 _FUN_00449f10 size=1
extern "C" void FUN_00449f10() {}
// FUNCTION: SpinTires.exe 0x00449f40 _FUN_00449f40 size=1
extern "C" void FUN_00449f40() {}
// FUNCTION: SpinTires.exe 0x00449f70 _FUN_00449f70 size=1
extern "C" void FUN_00449f70() {}
// FUNCTION: SpinTires.exe 0x00449fc0 _FUN_00449fc0 size=1
extern "C" void FUN_00449fc0() {}
// FUNCTION: SpinTires.exe 0x0044a290 _FUN_0044a290 size=1
extern "C" void FUN_0044a290() {}
// FUNCTION: SpinTires.exe 0x0044a2c0 _FUN_0044a2c0 size=1
extern "C" void FUN_0044a2c0() {}
// FUNCTION: SpinTires.exe 0x0044a770 _FUN_0044a770 size=1
extern "C" void FUN_0044a770() {}
// FUNCTION: SpinTires.exe 0x0044a9d0 _FUN_0044a9d0 size=1
extern "C" void FUN_0044a9d0() {}
// FUNCTION: SpinTires.exe 0x0044a9e0 _FUN_0044a9e0 size=1
extern "C" void FUN_0044a9e0() {}
// FUNCTION: SpinTires.exe 0x0044adb0 _FUN_0044adb0 size=1
extern "C" void FUN_0044adb0() {}
// FUNCTION: SpinTires.exe 0x0044bc20 _FUN_0044bc20 size=1
extern "C" void FUN_0044bc20() {}
// FUNCTION: SpinTires.exe 0x0044be10 _FUN_0044be10 size=1
extern "C" void FUN_0044be10() {}
// FUNCTION: SpinTires.exe 0x0044beb0 _FUN_0044beb0 size=1
extern "C" void FUN_0044beb0() {}
// FUNCTION: SpinTires.exe 0x0044bed0 _FUN_0044bed0 size=1
extern "C" void FUN_0044bed0() {}
// FUNCTION: SpinTires.exe 0x0044bf20 _FUN_0044bf20 size=1
extern "C" void FUN_0044bf20() {}
// FUNCTION: SpinTires.exe 0x0044c230 _FUN_0044c230 size=1
extern "C" void FUN_0044c230() {}
// FUNCTION: SpinTires.exe 0x0044c9a0 _FUN_0044c9a0 size=1
extern "C" void FUN_0044c9a0() {}
// FUNCTION: SpinTires.exe 0x0044c9b0 _FUN_0044c9b0 size=1
extern "C" void FUN_0044c9b0() {}
// FUNCTION: SpinTires.exe 0x0044c9c0 _FUN_0044c9c0 size=1
extern "C" void FUN_0044c9c0() {}
// FUNCTION: SpinTires.exe 0x0044c9d0 _FUN_0044c9d0 size=1
extern "C" void FUN_0044c9d0() {}
// FUNCTION: SpinTires.exe 0x0044ca80 _FUN_0044ca80 size=1
extern "C" void FUN_0044ca80() {}
// FUNCTION: SpinTires.exe 0x0044cb70 _FUN_0044cb70 size=1
extern "C" void FUN_0044cb70() {}
// FUNCTION: SpinTires.exe 0x0044cc50 _FUN_0044cc50 size=1
extern "C" void FUN_0044cc50() {}
// FUNCTION: SpinTires.exe 0x0044cc70 _FUN_0044cc70 size=1
extern "C" void FUN_0044cc70() {}
// FUNCTION: SpinTires.exe 0x0044cc90 _FUN_0044cc90 size=1
extern "C" void FUN_0044cc90() {}
// FUNCTION: SpinTires.exe 0x0044cca0 _FUN_0044cca0 size=1
extern "C" void FUN_0044cca0() {}
// FUNCTION: SpinTires.exe 0x0044cd10 _FUN_0044cd10 size=1
extern "C" void FUN_0044cd10() {}
// FUNCTION: SpinTires.exe 0x0044cd70 _FUN_0044cd70 size=1
extern "C" void FUN_0044cd70() {}
// FUNCTION: SpinTires.exe 0x0044cde0 _FUN_0044cde0 size=1
extern "C" void FUN_0044cde0() {}
// FUNCTION: SpinTires.exe 0x0044ce30 _FUN_0044ce30 size=1
extern "C" void FUN_0044ce30() {}
// FUNCTION: SpinTires.exe 0x0044ce40 _FUN_0044ce40 size=1
extern "C" void FUN_0044ce40() {}
// FUNCTION: SpinTires.exe 0x0044ce50 _FUN_0044ce50 size=1
extern "C" void FUN_0044ce50() {}
// FUNCTION: SpinTires.exe 0x0044ce70 _FUN_0044ce70 size=1
extern "C" void FUN_0044ce70() {}
// FUNCTION: SpinTires.exe 0x0044cf70 _FUN_0044cf70 size=1
extern "C" void FUN_0044cf70() {}
// FUNCTION: SpinTires.exe 0x0044cf80 _FUN_0044cf80 size=1
extern "C" void FUN_0044cf80() {}
// FUNCTION: SpinTires.exe 0x0044cf90 _FUN_0044cf90 size=1
extern "C" void FUN_0044cf90() {}
// FUNCTION: SpinTires.exe 0x0044cfb0 _FUN_0044cfb0 size=1
extern "C" void FUN_0044cfb0() {}
// FUNCTION: SpinTires.exe 0x0044cfc0 _FUN_0044cfc0 size=1
extern "C" void FUN_0044cfc0() {}
// FUNCTION: SpinTires.exe 0x0044d340 _FUN_0044d340 size=1
extern "C" void FUN_0044d340() {}
// FUNCTION: SpinTires.exe 0x0044de40 _FUN_0044de40 size=1
extern "C" void FUN_0044de40() {}
// FUNCTION: SpinTires.exe 0x0044e080 _FUN_0044e080 size=1
extern "C" void FUN_0044e080() {}
// FUNCTION: SpinTires.exe 0x0044e1c0 _FUN_0044e1c0 size=1
extern "C" void FUN_0044e1c0() {}
// FUNCTION: SpinTires.exe 0x0044f2b0 _FUN_0044f2b0 size=1
extern "C" void FUN_0044f2b0() {}
// FUNCTION: SpinTires.exe 0x00451580 _FUN_00451580 size=1
extern "C" void FUN_00451580() {}
// FUNCTION: SpinTires.exe 0x00451590 _FUN_00451590 size=1
extern "C" void FUN_00451590() {}
// FUNCTION: SpinTires.exe 0x004517c0 _FUN_004517c0 size=1
extern "C" void FUN_004517c0() {}
// FUNCTION: SpinTires.exe 0x00451830 _FUN_00451830 size=1
extern "C" void FUN_00451830() {}
// FUNCTION: SpinTires.exe 0x004519b0 _FUN_004519b0 size=1
extern "C" void FUN_004519b0() {}
// FUNCTION: SpinTires.exe 0x00451a40 _FUN_00451a40 size=1
extern "C" void FUN_00451a40() {}
// FUNCTION: SpinTires.exe 0x00451f20 _FUN_00451f20 size=1
extern "C" void FUN_00451f20() {}
// FUNCTION: SpinTires.exe 0x004522a0 _FUN_004522a0 size=1
extern "C" void FUN_004522a0() {}
// FUNCTION: SpinTires.exe 0x004524e0 _FUN_004524e0 size=1
extern "C" void FUN_004524e0() {}
// FUNCTION: SpinTires.exe 0x00452810 _FUN_00452810 size=1
extern "C" void FUN_00452810() {}
// FUNCTION: SpinTires.exe 0x00452ad0 _FUN_00452ad0 size=1
extern "C" void FUN_00452ad0() {}
// FUNCTION: SpinTires.exe 0x004530f0 _FUN_004530f0 size=1
extern "C" void FUN_004530f0() {}
// FUNCTION: SpinTires.exe 0x00453100 _FUN_00453100 size=1
extern "C" void FUN_00453100() {}
// FUNCTION: SpinTires.exe 0x004535f0 _FUN_004535f0 size=1
extern "C" void FUN_004535f0() {}
// FUNCTION: SpinTires.exe 0x004547e0 _FUN_004547e0 size=1
extern "C" void FUN_004547e0() {}
// FUNCTION: SpinTires.exe 0x00454920 _FUN_00454920 size=1
extern "C" void FUN_00454920() {}
// FUNCTION: SpinTires.exe 0x00455700 _FUN_00455700 size=1
extern "C" void FUN_00455700() {}
// FUNCTION: SpinTires.exe 0x004559a0 _FUN_004559a0 size=1
extern "C" void FUN_004559a0() {}
// FUNCTION: SpinTires.exe 0x004559c0 _FUN_004559c0 size=1
extern "C" void FUN_004559c0() {}
// FUNCTION: SpinTires.exe 0x004559e0 _FUN_004559e0 size=1
extern "C" void FUN_004559e0() {}
// FUNCTION: SpinTires.exe 0x00455e80 _FUN_00455e80 size=1
extern "C" void FUN_00455e80() {}
// FUNCTION: SpinTires.exe 0x00455ea0 _FUN_00455ea0 size=1
extern "C" void FUN_00455ea0() {}
// FUNCTION: SpinTires.exe 0x00457aa0 _FUN_00457aa0 size=1
extern "C" void FUN_00457aa0() {}
// FUNCTION: SpinTires.exe 0x00458a20 _FUN_00458a20 size=1
extern "C" void FUN_00458a20() {}
// FUNCTION: SpinTires.exe 0x00458a30 _FUN_00458a30 size=1
extern "C" void FUN_00458a30() {}
// FUNCTION: SpinTires.exe 0x00458c90 _FUN_00458c90 size=1
extern "C" void FUN_00458c90() {}
// FUNCTION: SpinTires.exe 0x00458df0 _FUN_00458df0 size=1
extern "C" void FUN_00458df0() {}
// FUNCTION: SpinTires.exe 0x00458ed0 _FUN_00458ed0 size=1
extern "C" void FUN_00458ed0() {}
// FUNCTION: SpinTires.exe 0x00459060 _FUN_00459060 size=1
extern "C" void FUN_00459060() {}
// FUNCTION: SpinTires.exe 0x004590c0 _FUN_004590c0 size=1
extern "C" void FUN_004590c0() {}
// FUNCTION: SpinTires.exe 0x004590f0 _FUN_004590f0 size=1
extern "C" void FUN_004590f0() {}
// FUNCTION: SpinTires.exe 0x004591d0 _FUN_004591d0 size=1
extern "C" void FUN_004591d0() {}
// FUNCTION: SpinTires.exe 0x004592b0 _FUN_004592b0 size=1
extern "C" void FUN_004592b0() {}
// FUNCTION: SpinTires.exe 0x004593a0 _FUN_004593a0 size=1
extern "C" void FUN_004593a0() {}
// FUNCTION: SpinTires.exe 0x00459480 _FUN_00459480 size=1
extern "C" void FUN_00459480() {}
// FUNCTION: SpinTires.exe 0x00459490 _FUN_00459490 size=1
extern "C" void FUN_00459490() {}
// FUNCTION: SpinTires.exe 0x00459540 _FUN_00459540 size=1
extern "C" void FUN_00459540() {}
// FUNCTION: SpinTires.exe 0x00459560 _FUN_00459560 size=1
extern "C" void FUN_00459560() {}
// FUNCTION: SpinTires.exe 0x00459570 _FUN_00459570 size=1
extern "C" void FUN_00459570() {}
// FUNCTION: SpinTires.exe 0x00459580 _FUN_00459580 size=1
extern "C" void FUN_00459580() {}
// FUNCTION: SpinTires.exe 0x00459680 _FUN_00459680 size=1
extern "C" void FUN_00459680() {}
// FUNCTION: SpinTires.exe 0x004596f0 _FUN_004596f0 size=1
extern "C" void FUN_004596f0() {}
// FUNCTION: SpinTires.exe 0x00459760 _FUN_00459760 size=1
extern "C" void FUN_00459760() {}
// FUNCTION: SpinTires.exe 0x00459780 _FUN_00459780 size=1
extern "C" void FUN_00459780() {}
// FUNCTION: SpinTires.exe 0x0045b550 _FUN_0045b550 size=1
extern "C" void FUN_0045b550() {}
// FUNCTION: SpinTires.exe 0x0045b930 _FUN_0045b930 size=1
extern "C" void FUN_0045b930() {}
// FUNCTION: SpinTires.exe 0x0045bd10 _FUN_0045bd10 size=1
extern "C" void FUN_0045bd10() {}
// FUNCTION: SpinTires.exe 0x0045c0f0 _FUN_0045c0f0 size=1
extern "C" void FUN_0045c0f0() {}
// FUNCTION: SpinTires.exe 0x0045c470 _FUN_0045c470 size=1
extern "C" void FUN_0045c470() {}
// FUNCTION: SpinTires.exe 0x0045cb50 _FUN_0045cb50 size=1
extern "C" void FUN_0045cb50() {}
// FUNCTION: SpinTires.exe 0x0045ccb0 _FUN_0045ccb0 size=1
extern "C" void FUN_0045ccb0() {}
// FUNCTION: SpinTires.exe 0x0045ce10 _FUN_0045ce10 size=1
extern "C" void FUN_0045ce10() {}
// FUNCTION: SpinTires.exe 0x0045cf70 _FUN_0045cf70 size=1
extern "C" void FUN_0045cf70() {}
// FUNCTION: SpinTires.exe 0x0045d0d0 _FUN_0045d0d0 size=1
extern "C" void FUN_0045d0d0() {}
// FUNCTION: SpinTires.exe 0x0045dd70 _FUN_0045dd70 size=1
extern "C" void FUN_0045dd70() {}
// FUNCTION: SpinTires.exe 0x0045ddb0 _FUN_0045ddb0 size=1
extern "C" void FUN_0045ddb0() {}
// FUNCTION: SpinTires.exe 0x0045de70 _FUN_0045de70 size=1
extern "C" void FUN_0045de70() {}
// FUNCTION: SpinTires.exe 0x0045df00 _FUN_0045df00 size=1
extern "C" void FUN_0045df00() {}
// FUNCTION: SpinTires.exe 0x0045dfa0 _FUN_0045dfa0 size=1
extern "C" void FUN_0045dfa0() {}
// FUNCTION: SpinTires.exe 0x0045e060 _FUN_0045e060 size=1
extern "C" void FUN_0045e060() {}
// FUNCTION: SpinTires.exe 0x0045e0f0 _FUN_0045e0f0 size=1
extern "C" void FUN_0045e0f0() {}
// FUNCTION: SpinTires.exe 0x0045e100 _FUN_0045e100 size=1
extern "C" void FUN_0045e100() {}
// FUNCTION: SpinTires.exe 0x0045e170 _FUN_0045e170 size=1
extern "C" void FUN_0045e170() {}
// FUNCTION: SpinTires.exe 0x0045e330 _FUN_0045e330 size=1
extern "C" void FUN_0045e330() {}
// FUNCTION: SpinTires.exe 0x0045e410 _FUN_0045e410 size=1
extern "C" void FUN_0045e410() {}
// FUNCTION: SpinTires.exe 0x0045e4b0 _FUN_0045e4b0 size=1
extern "C" void FUN_0045e4b0() {}
// FUNCTION: SpinTires.exe 0x0045e4f0 _FUN_0045e4f0 size=1
extern "C" void FUN_0045e4f0() {}
// FUNCTION: SpinTires.exe 0x0045e530 _FUN_0045e530 size=1
extern "C" void FUN_0045e530() {}
// FUNCTION: SpinTires.exe 0x0045e5b0 _FUN_0045e5b0 size=1
extern "C" void FUN_0045e5b0() {}
// FUNCTION: SpinTires.exe 0x0045e840 _FUN_0045e840 size=1
extern "C" void FUN_0045e840() {}
// FUNCTION: SpinTires.exe 0x0045e930 _FUN_0045e930 size=1
extern "C" void FUN_0045e930() {}
// FUNCTION: SpinTires.exe 0x0045e960 _FUN_0045e960 size=1
extern "C" void FUN_0045e960() {}
// FUNCTION: SpinTires.exe 0x0045ec10 _FUN_0045ec10 size=1
extern "C" void FUN_0045ec10() {}
// FUNCTION: SpinTires.exe 0x0045ec80 _FUN_0045ec80 size=1
extern "C" void FUN_0045ec80() {}
// FUNCTION: SpinTires.exe 0x0045f230 _FUN_0045f230 size=1
extern "C" void FUN_0045f230() {}
// FUNCTION: SpinTires.exe 0x0045f260 _FUN_0045f260 size=1
extern "C" void FUN_0045f260() {}
// FUNCTION: SpinTires.exe 0x0045f2f0 _FUN_0045f2f0 size=1
extern "C" void FUN_0045f2f0() {}

// --- Constant-return getters (mov eax, imm32; ret) ---
// FUNCTION: SpinTires.exe 0x00440210 _FUN_00440210 size=6
extern "C" u32 FUN_00440210() { return 0x00ccf080u; }
// FUNCTION: SpinTires.exe 0x00440d30 _FUN_00440d30 size=6
extern "C" u32 FUN_00440d30() { return 0x014e5e0au; }
// FUNCTION: SpinTires.exe 0x004417b0 _FUN_004417b0 size=6
extern "C" u32 FUN_004417b0() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x004422d0 _FUN_004422d0 size=6
extern "C" u32 FUN_004422d0() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00442590 _FUN_00442590 size=6
extern "C" u32 FUN_00442590() { return 0x01999999u; }
// FUNCTION: SpinTires.exe 0x00442f40 _FUN_00442f40 size=6
extern "C" u32 FUN_00442f40() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00443790 _FUN_00443790 size=6
extern "C" u32 FUN_00443790() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00443870 _FUN_00443870 size=6
extern "C" u32 FUN_00443870() { return 0x1fffffffu; }
// FUNCTION: SpinTires.exe 0x00443c10 _FUN_00443c10 size=6
extern "C" u32 FUN_00443c10() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00443eb0 _FUN_00443eb0 size=6
extern "C" u32 FUN_00443eb0() { return 0x02c8590bu; }
// FUNCTION: SpinTires.exe 0x004449a0 _FUN_004449a0 size=6
extern "C" u32 FUN_004449a0() { return 0x014e5e0au; }
// FUNCTION: SpinTires.exe 0x004449b0 _FUN_004449b0 size=6
extern "C" u32 FUN_004449b0() { return 0x1fffffffu; }
// FUNCTION: SpinTires.exe 0x00444a90 _FUN_00444a90 size=6
extern "C" u32 FUN_00444a90() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00444ab0 _FUN_00444ab0 size=6
extern "C" u32 FUN_00444ab0() { return 0x09249249u; }
// FUNCTION: SpinTires.exe 0x00444c70 _FUN_00444c70 size=6
extern "C" u32 FUN_00444c70() { return 0x1fffffffu; }
// FUNCTION: SpinTires.exe 0x00444d20 _FUN_00444d20 size=6
extern "C" u32 FUN_00444d20() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00444d30 _FUN_00444d30 size=6
extern "C" u32 FUN_00444d30() { return 0x01999999u; }
// FUNCTION: SpinTires.exe 0x00444d90 _FUN_00444d90 size=6
extern "C" u32 FUN_00444d90() { return 0x04ec4ec4u; }
// FUNCTION: SpinTires.exe 0x00444f10 _FUN_00444f10 size=6
extern "C" u32 FUN_00444f10() { return 0x03ffffffu; }
// FUNCTION: SpinTires.exe 0x00444f20 _FUN_00444f20 size=6
extern "C" u32 FUN_00444f20() { return 0x0aaaaaaau; }
// FUNCTION: SpinTires.exe 0x00445330 _FUN_00445330 size=6
extern "C" u32 FUN_00445330() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x004454a0 _FUN_004454a0 size=6
extern "C" u32 FUN_004454a0() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00445540 _FUN_00445540 size=6
extern "C" u32 FUN_00445540() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00445550 _FUN_00445550 size=6
extern "C" u32 FUN_00445550() { return 0x1fffffffu; }
// FUNCTION: SpinTires.exe 0x00445560 _FUN_00445560 size=6
extern "C" u32 FUN_00445560() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00445570 _FUN_00445570 size=6
extern "C" u32 FUN_00445570() { return 0x02c8590bu; }
// FUNCTION: SpinTires.exe 0x00445bb0 _FUN_00445bb0 size=6
extern "C" u32 FUN_00445bb0() { return 0x09249249u; }
// FUNCTION: SpinTires.exe 0x00445bd0 _FUN_00445bd0 size=6
extern "C" u32 FUN_00445bd0() { return 0x1fffffffu; }
// FUNCTION: SpinTires.exe 0x00445be0 _FUN_00445be0 size=6
extern "C" u32 FUN_00445be0() { return 0x04ec4ec4u; }
// FUNCTION: SpinTires.exe 0x00445bf0 _FUN_00445bf0 size=6
extern "C" u32 FUN_00445bf0() { return 0x0aaaaaaau; }
// FUNCTION: SpinTires.exe 0x00445ca0 _FUN_00445ca0 size=6
extern "C" u32 FUN_00445ca0() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0044ae20 _FUN_0044ae20 size=6
extern "C" u32 FUN_0044ae20() { return 0x09249249u; }
// FUNCTION: SpinTires.exe 0x0044ae30 _FUN_0044ae30 size=6
extern "C" u32 FUN_0044ae30() { return 0x09249249u; }
// FUNCTION: SpinTires.exe 0x0044b210 _FUN_0044b210 size=6
extern "C" u32 FUN_0044b210() { return 0x00c4fd90u; }
// FUNCTION: SpinTires.exe 0x0044b280 _FUN_0044b280 size=6
extern "C" u32 FUN_0044b280() { return 0x00c4fda4u; }
// FUNCTION: SpinTires.exe 0x0044b2d0 _FUN_0044b2d0 size=6
extern "C" u32 FUN_0044b2d0() { return 0x00c4fdb0u; }
// FUNCTION: SpinTires.exe 0x0044b320 _FUN_0044b320 size=6
extern "C" u32 FUN_0044b320() { return 0x00c4fdc4u; }
// FUNCTION: SpinTires.exe 0x0044b370 _FUN_0044b370 size=6
extern "C" u32 FUN_0044b370() { return 0x00c4fdd0u; }
// FUNCTION: SpinTires.exe 0x0044bf10 _FUN_0044bf10 size=6
extern "C" u32 FUN_0044bf10() { return 0x1fffffffu; }
// FUNCTION: SpinTires.exe 0x0044c220 _FUN_0044c220 size=6
extern "C" u32 FUN_0044c220() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0044c630 _FUN_0044c630 size=6
extern "C" u32 FUN_0044c630() { return 0x1fffffffu; }
// FUNCTION: SpinTires.exe 0x0044c640 _FUN_0044c640 size=6
extern "C" u32 FUN_0044c640() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0044ea10 _FUN_0044ea10 size=6
extern "C" u32 FUN_0044ea10() { return 0x00cc4b40u; }
// FUNCTION: SpinTires.exe 0x004506c0 _FUN_004506c0 size=6
extern "C" u32 FUN_004506c0() { return 0x00000014u; }
// FUNCTION: SpinTires.exe 0x00450760 _FUN_00450760 size=6
extern "C" u32 FUN_00450760() { return 0x00000001u; }
// FUNCTION: SpinTires.exe 0x00450800 _FUN_00450800 size=6
extern "C" u32 FUN_00450800() { return 0x00000004u; }
// FUNCTION: SpinTires.exe 0x004508a0 _FUN_004508a0 size=6
extern "C" u32 FUN_004508a0() { return 0x00000004u; }
// FUNCTION: SpinTires.exe 0x00450940 _FUN_00450940 size=6
extern "C" u32 FUN_00450940() { return 0x00000001u; }
// FUNCTION: SpinTires.exe 0x004509e0 _FUN_004509e0 size=6
extern "C" u32 FUN_004509e0() { return 0x00000014u; }
// FUNCTION: SpinTires.exe 0x00450a80 _FUN_00450a80 size=6
extern "C" u32 FUN_00450a80() { return 0x00000008u; }
// FUNCTION: SpinTires.exe 0x00450b20 _FUN_00450b20 size=6
extern "C" u32 FUN_00450b20() { return 0x00000009u; }
// FUNCTION: SpinTires.exe 0x00453dc0 _FUN_00453dc0 size=6
extern "C" u32 FUN_00453dc0() { return 0x0fffffffu; }
// FUNCTION: SpinTires.exe 0x004542f0 _FUN_004542f0 size=6
extern "C" u32 FUN_004542f0() { return 0x00ffffffu; }
// FUNCTION: SpinTires.exe 0x004547d0 _FUN_004547d0 size=6
extern "C" u32 FUN_004547d0() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00454910 _FUN_00454910 size=6
extern "C" u32 FUN_00454910() { return 0x0cccccccu; }
// FUNCTION: SpinTires.exe 0x00454d20 _FUN_00454d20 size=6
extern "C" u32 FUN_00454d20() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00454fe0 _FUN_00454fe0 size=6
extern "C" u32 FUN_00454fe0() { return 0x02aaaaaau; }
// FUNCTION: SpinTires.exe 0x004556f0 _FUN_004556f0 size=6
extern "C" u32 FUN_004556f0() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x004568e0 _FUN_004568e0 size=6
extern "C" u32 FUN_004568e0() { return 0x02c8590bu; }
// FUNCTION: SpinTires.exe 0x004569f0 _FUN_004569f0 size=6
extern "C" u32 FUN_004569f0() { return 0x0fffffffu; }
// FUNCTION: SpinTires.exe 0x00456b30 _FUN_00456b30 size=6
extern "C" u32 FUN_00456b30() { return 0x00ffffffu; }
// FUNCTION: SpinTires.exe 0x00456b40 _FUN_00456b40 size=6
extern "C" u32 FUN_00456b40() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00456b90 _FUN_00456b90 size=6
extern "C" u32 FUN_00456b90() { return 0x0cccccccu; }
// FUNCTION: SpinTires.exe 0x00456ba0 _FUN_00456ba0 size=6
extern "C" u32 FUN_00456ba0() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00456c00 _FUN_00456c00 size=6
extern "C" u32 FUN_00456c00() { return 0x02aaaaaau; }
// FUNCTION: SpinTires.exe 0x00456c50 _FUN_00456c50 size=6
extern "C" u32 FUN_00456c50() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00456c60 _FUN_00456c60 size=6
extern "C" u32 FUN_00456c60() { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00456d40 _FUN_00456d40 size=6
extern "C" u32 FUN_00456d40() { return 0x0fffffffu; }
// FUNCTION: SpinTires.exe 0x00457a80 _FUN_00457a80 size=6
extern "C" u32 FUN_00457a80() { return 0x0fffffffu; }
// FUNCTION: SpinTires.exe 0x0045cb70 _FUN_0045cb70 size=6
extern "C" u32 FUN_0045cb70() { return 0x003bcbadu; }
// FUNCTION: SpinTires.exe 0x0045ccd0 _FUN_0045ccd0 size=6
extern "C" u32 FUN_0045ccd0() { return 0x003a83a8u; }
// FUNCTION: SpinTires.exe 0x0045ce30 _FUN_0045ce30 size=6
extern "C" u32 FUN_0045ce30() { return 0x0038e38eu; }
// FUNCTION: SpinTires.exe 0x0045cf90 _FUN_0045cf90 size=6
extern "C" u32 FUN_0045cf90() { return 0x003a196bu; }
// FUNCTION: SpinTires.exe 0x0045d0f0 _FUN_0045d0f0 size=6
extern "C" u32 FUN_0045d0f0() { return 0x003d980fu; }
// FUNCTION: SpinTires.exe 0x0045d9b0 _FUN_0045d9b0 size=6
extern "C" u32 FUN_0045d9b0() { return 0x003bcbadu; }
// FUNCTION: SpinTires.exe 0x0045da20 _FUN_0045da20 size=6
extern "C" u32 FUN_0045da20() { return 0x003a83a8u; }
// FUNCTION: SpinTires.exe 0x0045da90 _FUN_0045da90 size=6
extern "C" u32 FUN_0045da90() { return 0x0038e38eu; }
// FUNCTION: SpinTires.exe 0x0045db00 _FUN_0045db00 size=6
extern "C" u32 FUN_0045db00() { return 0x003a196bu; }
// FUNCTION: SpinTires.exe 0x0045db70 _FUN_0045db70 size=6
extern "C" u32 FUN_0045db70() { return 0x003d980fu; }

// --- Empty stdcall stubs (ret 4) ---
// FUNCTION: SpinTires.exe 0x0044ebf0 _FUN_0044ebf0@4 size=3
extern "C" void __stdcall FUN_0044ebf0(u32) {}
// FUNCTION: SpinTires.exe 0x0044ec00 _FUN_0044ec00@4 size=3
extern "C" void __stdcall FUN_0044ec00(u32) {}
// FUNCTION: SpinTires.exe 0x0044ec10 _FUN_0044ec10@4 size=3
extern "C" void __stdcall FUN_0044ec10(u32) {}
// FUNCTION: SpinTires.exe 0x0044ec30 _FUN_0044ec30@4 size=3
extern "C" void __stdcall FUN_0044ec30(u32) {}
// FUNCTION: SpinTires.exe 0x0044ec40 _FUN_0044ec40@4 size=3
extern "C" void __stdcall FUN_0044ec40(u32) {}
// FUNCTION: SpinTires.exe 0x0044ec50 _FUN_0044ec50@4 size=3
extern "C" void __stdcall FUN_0044ec50(u32) {}

// ---------------------------------------------------------------------------
// Import thunk pair: tail-jump to MSVCP90's std::basic_string destructor.
// The DIR32 operand is pinned to the IAT slot (SpinTires.exe has no .reloc).
// ---------------------------------------------------------------------------
extern "C" __declspec(dllimport) void __fastcall ExeC_StdStringDtor(void* self);

// FUNCTION: SpinTires.exe 0x004514a0 @FUN_004514a0@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_004514a0(void* self) {
    ExeC_StdStringDtor(self);
}

// FUNCTION: SpinTires.exe 0x0045f310 @FUN_0045f310@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_0045f310(void* self) {
    ExeC_StdStringDtor(self);
}

// ---------------------------------------------------------------------------
namespace exe_c {
// Flag-bit dispatch on a two-pointer context (0x0044ec80).
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_00767420(void* a, void* b, u32* c);
extern "C" u32 g_EcBecf90; // SpinTires.exe 0x00BECF90

struct EcFlagObj {
    u8 m_pad00[0xce];
    u8 m_flag;
};
DECOMP_OFFSET_ASSERT(EcFlagObj, m_flag, 0xce);

struct EcCtx {
    u8 m_pad00[0x04];
    EcFlagObj* m_p4;
    EcFlagObj* m_p8;
    u8 m_pad0c[0x0c];
    u8* m_p18;
};
DECOMP_OFFSET_ASSERT(EcCtx, m_p4, 0x04);
DECOMP_OFFSET_ASSERT(EcCtx, m_p8, 0x08);
DECOMP_OFFSET_ASSERT(EcCtx, m_p18, 0x18);

struct EcThis {
    u8 m_pad00[0x04];
    u8 m_flag4;

    void apply(EcCtx* ctx);
};
DECOMP_OFFSET_ASSERT(EcThis, m_flag4, 0x04);

// FUNCTION: SpinTires.exe 0x0044ec80 ?apply@EcThis@exe_c@@QAEXPAUEcCtx@2@@Z size=102
// RELOC: 0x2c DIR32 _g_EcBecf90
// RELOC: 0x33 REL32 FUN_00767420
// RELOC: 0x44 DIR32 _g_EcBecf90
// RELOC: 0x4b REL32 FUN_00767420
void EcThis::apply(EcCtx* ctx) {
    if (m_flag4) {
        ctx->m_p18[0x0f] &= 0xf7u;
        EcFlagObj* a = ctx->m_p4;
        EcFlagObj* b = ctx->m_p8;
        if (a && b) {
            if (a->m_flag & 1) {
                FUN_00767420(ctx, b, &g_EcBecf90);
            }
            if (b->m_flag & 1) {
                FUN_00767420(ctx, a, &g_EcBecf90);
            }
        }
    } else {
        ctx->m_p18[0x0f] |= 0x08u;
    }
}

} // namespace exe_c

// ---------------------------------------------------------------------------
// Second-pass wall inventory (remaining unclaimed VAs in 0x0044..0x0045).
//   * 59 x 7B `push ecx; mov al,[esp+3]; pop ecx; ret` (e.g. 0x00447a90,
//     0x00447b20, 0x00447c50): fastcall ECX input spilled by PUSH with no
//     following store. Same store-less-spill backend artifact documented in
//     decomp/src/exe/exe_b.cpp (71 x 7B family); not re-litigated.
//   * 68 x 7B `mov [eax],0; ret` (0x00444740..0x004447b0 etc.) and
//     52 x 3B `mov [eax],eax; ret` (0x00447a70 etc.): EAX-input LTCG
//     conventions, out of scope for standard single-TU C++ ABIs.
//   * EH4 `_CxxThrowException` / `__SEH_prolog4` families (85 x 85B at
//     0x00441070, 91 x 91B at 0x004419b0, 79 x 79B at 0x0044af60, ...):
//     FP/frame/EH convention wall — raw fs:[0] scope-table immediates and
//     compiler-generated unwind state cannot be expressed in clean C++.
//   * Copy/fill loops with register inputs (ECX src, EDX end/count, EAX dest,
//     caller-clean `ret`): LTCG-ABI wall, detailed in the block comment above.
//   * Wave 28 exact-twin lead 0x0045b940 (6B, `add eax,0x491; ret`): EAX is
//     read before any write (LTCG sret/register-input ABI), not expressible in
//     a standard single-TU C++ signature.
// ---------------------------------------------------------------------------

// ===========================================================================
// Wave 31 twin harvest (exe_c): exact-twin bodies of verified 100% MATCH
// templates in exe_a/exe_b/exe_m/exe_y/exe_w, with every RELOC pinned from
// the target instruction stream.
// ===========================================================================
#include <math.h>

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dst, unsigned dstSize,
                                                      const void* src, unsigned srcSize);
extern "C" unsigned long g_W31_C_TlsIdx; // SpinTires.exe 0x00cba834
extern "C" void FUN_004577d0();

// FUNCTION: SpinTires.exe 0x00443640 _FUN_00443640 size=4
extern "C" int FUN_00443640(void) { return -1; }

// FUNCTION: SpinTires.exe 0x00445530 _FUN_00445530 size=4
extern "C" int FUN_00445530(void) { return -1; }

// FUNCTION: SpinTires.exe 0x00446330 @FUN_00446330@24 size=49
// RELOC: 0x23 DIR32 __imp__memmove_s
extern "C" void* __fastcall FUN_00446330(void*, void* dst, int, void* src, int, int end) {
    int n = (end - (int)src) >> 2;
    unsigned size = n * 4;
    void* r = (char*)dst + size;
    if ((unsigned)n > 0) {
        memmove_s(dst, size, src, size);
    }
    return r;
}

struct W31C_InitTgt_00b4c200 { void Call(void* p); };
struct W31C_CtorStd_0044b380 { void* Init(u32 flags); };
// FUNCTION: SpinTires.exe 0x0044b380 ?Init@W31C_CtorStd_0044b380@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b4c200
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
void* W31C_CtorStd_0044b380::Init(u32 flags) {
    ((W31C_InitTgt_00b4c200*)this)->Call(this);
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0044d3e0 _FUN_0044d3e0 size=3
extern "C" bool __cdecl FUN_0044d3e0(void) { return false; }

// FUNCTION: SpinTires.exe 0x0044d500 ?tan_0044d500@@YAMM@Z size=18
// RELOC: 0x5 REL32 _CItan
float __cdecl tan_0044d500(float x) { return tan(x); }

struct W31C_TlsVtable28;
struct W31C_TlsObj28 {
    W31C_TlsVtable28* m_vt;
    void* Set(short arg);
    void Notify(void* p, u16 w);
};
struct W31C_TlsVtable28 {
    u8 m_pad00[4];
    void* (__thiscall W31C_TlsObj28::*m_set)(short);        // +0x04
    void (__thiscall W31C_TlsObj28::*m_notify)(void*, u16); // +0x08
};
DECOMP_OFFSET_ASSERT(W31C_TlsVtable28, m_set, 0x04);
DECOMP_OFFSET_ASSERT(W31C_TlsVtable28, m_notify, 0x08);
struct W31C_TlsContext28 {
    u8 m_pad00[0x2c];
    W31C_TlsObj28* m_obj; // +0x2c
};
DECOMP_OFFSET_ASSERT(W31C_TlsContext28, m_obj, 0x2c);
inline void W31C_NotifyTls28(void* p) {
    W31C_TlsContext28* ctx = (W31C_TlsContext28*)TlsGetValue(g_W31_C_TlsIdx);
    W31C_TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}

// FUNCTION: SpinTires.exe 0x0044e700 _FUN_0044e700 size=35
// RELOC: 0x1 DIR32 _g_W31_C_TlsIdx
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0044e700(void* p) { W31C_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x0044e9e0 _FUN_0044e9e0 size=35
// RELOC: 0x1 DIR32 _g_W31_C_TlsIdx
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0044e9e0(void* p) { W31C_NotifyTls28(p); }

struct W31C_DispatchVtbl2 {
    virtual void slot0();
    virtual void* slot1(int);
    virtual void slot2(void* obj, int flag);
};
struct W31C_TlsDispatch2 {
    u8 m_pad[0x2c];
    W31C_DispatchVtbl2* m_dispatch; // +0x2c
};
DECOMP_OFFSET_ASSERT(W31C_TlsDispatch2, m_dispatch, 0x2c);

// FUNCTION: SpinTires.exe 0x0044ea30 _FUN_0044ea30 size=36
// RELOC: 0xa DIR32 _g_W31_C_TlsIdx
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0044ea30(void* p) {
    if (p != 0) {
        W31C_TlsDispatch2* obj = (W31C_TlsDispatch2*)TlsGetValue(g_W31_C_TlsIdx);
        obj->m_dispatch->slot2(p, 0x8);
    }
}

struct W31C_TlsObjConst {
    virtual void m_00();
    virtual void m_04();
    virtual void m_08(void* ptr, int size);
};
struct W31C_TlsBlock {
    u8 m_pad00[0x2c];
    W31C_TlsObjConst* m_obj; // +0x2c
};
DECOMP_OFFSET_ASSERT(W31C_TlsBlock, m_obj, 0x2c);
struct W31C_ConstDelDtor {
    void* m_vtbl;
    void* Delete(unsigned flags);
};
// FUNCTION: SpinTires.exe 0x0044ea80 ?Delete@W31C_ConstDelDtor@@QAEPAXI@Z size=47
// RELOC: 0xa DIR32 _g_ExeVtbl1
// RELOC: 0x11 DIR32 _g_W31_C_TlsIdx
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* W31C_ConstDelDtor::Delete(unsigned flags) {
    bool doFree = (flags & 1) != 0;
    m_vtbl = &g_ExeVtbl1;
    if (doFree) {
        W31C_TlsBlock* blk = (W31C_TlsBlock*)TlsGetValue(g_W31_C_TlsIdx);
        ((W31C_TlsObjConst*)blk->m_obj)->m_08(this, 0x08);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0044eab0 @FUN_0044eab0@4 size=7
// RELOC: 0x2 DIR32 _g_ExeVtbl1
extern "C" void __fastcall FUN_0044eab0(void** self) { *self = &g_ExeVtbl1; }

// FUNCTION: SpinTires.exe 0x0044ed80 _FUN_0044ed80@8 size=5
extern "C" int __stdcall FUN_0044ed80(int, int) { return 0; }

// FUNCTION: SpinTires.exe 0x004565a0 _FUN_004565a0 size=5
// RELOC: 0x1 REL32 _FUN_004577d0
extern "C" void FUN_004565a0(void) { FUN_004577d0(); }

// FUNCTION: SpinTires.exe 0x00458940 @FUN_00458940@24 size=49
// RELOC: 0x23 DIR32 __imp__memmove_s
extern "C" void* __fastcall FUN_00458940(void*, void* dst, int, void* src, int, int end) {
    int n = (end - (int)src) >> 2;
    unsigned size = n * 4;
    void* r = (char*)dst + size;
    if ((unsigned)n > 0) {
        memmove_s(dst, size, src, size);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x004589e0 @FUN_004589e0@24 size=49
// RELOC: 0x23 DIR32 __imp__memmove_s
extern "C" void* __fastcall FUN_004589e0(void*, void* dst, int, void* src, int, int end) {
    int n = (end - (int)src) >> 2;
    unsigned size = n * 4;
    void* r = (char*)dst + size;
    if ((unsigned)n > 0) {
        memmove_s(dst, size, src, size);
    }
    return r;
}

// === WAVE 38 ===
// Blocked (Class-5 LTCG-ABI wall):
//   0x004557f0 (372B, std::deque<T>::_Growmap(1) for sizeof(T)==4; exact twins:
//     0x00467b20 in exe_d, 0x0050be90/0x0050c4a0 in exe_i,
//     0x00521b60/0x00528710/0x0052fbd0 in exe_j, 0x004cb200/0x004cb4b0 in exe_g):
//     LTCG IPA records empty return-clobber set `{}` for non-noreturn _Xlen
//     (0x00456c70), so retail preserves ECX/EDX across `call 0x456c70` while
//     keeping prologue `push ebp; push esi; push edi` before the call. In
//     single-TU cl.exe /c, marking _Xlen noreturn matches 369/372B (exact 372B
//     size) but shrink-wraps `push ebp; push esi; push edi` past `call _Xlen`
//     (first diff at +0x0b: retail `push ebp` vs base `mov eax, 0xfffffff`).
#include "exe/exe_w38_misc.h"

// FUNCTION: SpinTires.exe 0x00446790 ?Alloc@?$AllocChecked@$0ME@$0A@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<196, 0>;
// FUNCTION: SpinTires.exe 0x00446910 ?Alloc@?$AllocChecked@$03$00@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1>;
// FUNCTION: SpinTires.exe 0x00446b80 ?Alloc@?$AllocChecked@$03$01@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 2>;
// FUNCTION: SpinTires.exe 0x00446c00 ?Alloc@?$AllocChecked@$0KA@$02@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<160, 3>;
// FUNCTION: SpinTires.exe 0x00446e00 ?Alloc@?$AllocChecked@$0EA@$03@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<64, 4>;
// FUNCTION: SpinTires.exe 0x00446fa0 ?Alloc@?$AllocChecked@$00$04@exe_w38@@SIPAXI@Z size=73
template struct exe_w38::AllocChecked<1, 5>;
// FUNCTION: SpinTires.exe 0x00447010 ?Alloc@?$AllocChecked@$03$05@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 6>;
// FUNCTION: SpinTires.exe 0x00447110 ?Alloc@?$AllocChecked@$07$06@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 7>;
// FUNCTION: SpinTires.exe 0x00447200 ?Alloc@?$AllocChecked@$03$07@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 8>;
// FUNCTION: SpinTires.exe 0x00447280 ?Alloc@?$AllocChecked@$0FM@$08@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<92, 9>;
// FUNCTION: SpinTires.exe 0x00447340 ?Alloc@?$AllocChecked@$07$09@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 10>;
// FUNCTION: SpinTires.exe 0x004473c0 ?Alloc@?$AllocChecked@$0DE@$0L@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<52, 11>;
// FUNCTION: SpinTires.exe 0x00447430 ?Alloc@?$AllocChecked@$0BI@$0M@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 12>;
// FUNCTION: SpinTires.exe 0x004474a0 ?Alloc@?$AllocChecked@$0BE@$0N@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<20, 13>;
// FUNCTION: SpinTires.exe 0x004474f0 ?Alloc@?$AllocChecked@$03$0O@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 14>;
// FUNCTION: SpinTires.exe 0x00447540 ?Alloc@?$AllocChecked@$0CM@$0P@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<44, 15>;
// FUNCTION: SpinTires.exe 0x0044aea0 ?Alloc@?$AllocChecked@$0BM@$0BA@@exe_w38@@SIPAXI@Z size=86
template struct exe_w38::AllocChecked<28, 16>;
// FUNCTION: SpinTires.exe 0x0044ca90 ?Alloc@?$AllocChecked@$07$0BB@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 17>;
// FUNCTION: SpinTires.exe 0x0044cb80 ?Alloc@?$AllocChecked@$03$0BC@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 18>;
// FUNCTION: SpinTires.exe 0x00458e00 ?Alloc@?$AllocChecked@$0FM@$0BD@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<92, 19>;
// FUNCTION: SpinTires.exe 0x00458ee0 ?Alloc@?$AllocChecked@$0BA@$0BE@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 20>;
// FUNCTION: SpinTires.exe 0x00459070 ?Alloc@?$AllocChecked@$0BAA@$0BF@@exe_w38@@SIPAXI@Z size=78
template struct exe_w38::AllocChecked<256, 21>;
// FUNCTION: SpinTires.exe 0x00459100 ?Alloc@?$AllocChecked@$03$0BG@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 22>;
// FUNCTION: SpinTires.exe 0x004591e0 ?Alloc@?$AllocChecked@$0BE@$0BH@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<20, 23>;
// FUNCTION: SpinTires.exe 0x004592c0 ?Alloc@?$AllocChecked@$03$0BI@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 24>;
// FUNCTION: SpinTires.exe 0x004593b0 ?Alloc@?$AllocChecked@$0GA@$0BJ@@exe_w38@@SIPAXI@Z size=79
template struct exe_w38::AllocChecked<96, 25>;
// FUNCTION: SpinTires.exe 0x004594a0 ?Alloc@?$AllocChecked@$03$0BK@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 26>;
// FUNCTION: SpinTires.exe 0x00459690 ?Alloc@?$AllocChecked@$03$0BL@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 27>;
// FUNCTION: SpinTires.exe 0x00459700 ?Alloc@?$AllocChecked@$0CI@$0BM@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<40, 28>;
// FUNCTION: SpinTires.exe 0x0045eff0 ?Alloc@?$AllocChecked@$0EGA@$0BN@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<1120, 29>;
// FUNCTION: SpinTires.exe 0x0045f050 ?Alloc@?$AllocChecked@$0EHI@$0BO@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<1144, 30>;
// FUNCTION: SpinTires.exe 0x0045f0b0 ?Alloc@?$AllocChecked@$0EJI@$0BP@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<1176, 31>;
// FUNCTION: SpinTires.exe 0x0045f110 ?Alloc@?$AllocChecked@$0EIA@$0CA@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<1152, 32>;
// FUNCTION: SpinTires.exe 0x0045f170 ?Alloc@?$AllocChecked@$0EEA@$0CB@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<1088, 33>;

// FUNCTION: SpinTires.exe 0x00445c00 ?Erase@?$TreeErase@$0BA@$0A@@exe_w38@@QAEXPAU?$RbNode@$0BA@@2@@Z size=53
template struct exe_w38::TreeErase<0x10, 0>;
// FUNCTION: SpinTires.exe 0x004579e0 ?Erase@?$TreeErase@$0CA@$00@exe_w38@@QAEXPAU?$RbNode@$0CA@@2@@Z size=53
template struct exe_w38::TreeErase<0x20, 1>;

// FUNCTION: SpinTires.exe 0x004452d0 ?Buynode@?$TreeBuynode@$0BA@$1?Alloc@?$AllocChecked@$0BE@$0N@@exe_w38@@SIPAXI@Z$0A@@exe_w38@@SAPAU?$RbNode@$0BA@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x10, &exe_w38::AllocChecked<20, 13>::Alloc, 0>;
// FUNCTION: SpinTires.exe 0x004570f0 ?Buynode@?$TreeBuynode@$0CA@$1?Alloc@?$AllocChecked@$0CI@$0BM@@exe_w38@@SIPAXI@Z$00@exe_w38@@SAPAU?$RbNode@$0CA@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x20, &exe_w38::AllocChecked<40, 28>::Alloc, 1>;

extern "C" u32 g_W38_exe_c_Vtbl_00c4fe08;
extern "C" void** __cdecl W38_exe_c_Slot_00414c00(void);
// FUNCTION: SpinTires.exe 0x0044b950 ?Delete@?$DelDtorSlot@$1?g_W38_exe_c_Vtbl_00c4fe08@@3IA$1?W38_exe_c_Slot_00414c00@@YAPAPAXXZ$0A@@exe_w38@@QAEPAXI@Z size=42
// RELOC: 0x5 DIR32 _g_W38_exe_c_Vtbl_00c4fe08
// RELOC: 0xa REL32 _W38_exe_c_Slot_00414c00
template struct exe_w38::DelDtorSlot<&g_W38_exe_c_Vtbl_00c4fe08, W38_exe_c_Slot_00414c00, 0>;

extern "C" void* __fastcall W38_exe_c_AuxAlloc_00404710(u32);
extern "C" void* g_W38_exe_c_Aux_00ccf088;
// FUNCTION: SpinTires.exe 0x0044bdd0 ?Init@?$AuxGlobalInit@$1?g_W38_exe_c_Aux_00ccf088@@3PAXA$1?W38_exe_c_AuxAlloc_00404710@@YIPAXI@Z$0A@@exe_w38@@SGPAXH@Z size=48
// RELOC: 0x6 REL32 @W38_exe_c_AuxAlloc_00404710@4
// RELOC: 0x10 DIR32 _g_W38_exe_c_Aux_00ccf088
// RELOC: 0x15 DIR32 _g_W38_exe_c_Aux_00ccf088
// RELOC: 0x1a DIR32 _g_W38_exe_c_Aux_00ccf088
// RELOC: 0x24 DIR32 _g_W38_exe_c_Aux_00ccf088
// RELOC: 0x29 DIR32 _g_W38_exe_c_Aux_00ccf088
template struct exe_w38::AuxGlobalInit<&g_W38_exe_c_Aux_00ccf088, W38_exe_c_AuxAlloc_00404710, 0>;
// FUNCTION: SpinTires.exe 0x0044c460 ?Init@?$AuxGlobalInit@$1?g_W38_exe_c_Aux_00ccf088@@3PAXA$1?W38_exe_c_AuxAlloc_00404710@@YIPAXI@Z$00@exe_w38@@SGPAXH@Z size=48
// RELOC: 0x6 REL32 @W38_exe_c_AuxAlloc_00404710@4
// RELOC: 0x10 DIR32 _g_W38_exe_c_Aux_00ccf088
// RELOC: 0x15 DIR32 _g_W38_exe_c_Aux_00ccf088
// RELOC: 0x1a DIR32 _g_W38_exe_c_Aux_00ccf088
// RELOC: 0x24 DIR32 _g_W38_exe_c_Aux_00ccf088
// RELOC: 0x29 DIR32 _g_W38_exe_c_Aux_00ccf088
template struct exe_w38::AuxGlobalInit<&g_W38_exe_c_Aux_00ccf088, W38_exe_c_AuxAlloc_00404710, 1>;



// ===========================================================================
// Wave 40: constant return + TLS allocator allocation twins.
// ===========================================================================
// FUNCTION: SpinTires.exe 0x0044be20 _FUN_0044be20 size=6
extern "C" __declspec(noinline) int* __cdecl FUN_0044be20(void) { return (int*)0x00ccf0a4; }

struct W40C_AllocVtbl {
    u8 m_pad[4];
    void* (__stdcall* m_alloc)(u32 size);
    void (__stdcall* m_free)(void* p, u32 size);
};
struct W40C_AllocCtx { W40C_AllocVtbl* m_vtbl; };
struct W40C_Tls { u8 m_pad[0x2c]; W40C_AllocCtx* m_alloc; };
DECOMP_OFFSET_ASSERT(W40C_Tls, m_alloc, 0x2c);
DECOMP_OFFSET_ASSERT(W40C_AllocVtbl, m_alloc, 0x04);
DECOMP_OFFSET_ASSERT(W40C_AllocVtbl, m_free, 0x08);

// FUNCTION: SpinTires.exe 0x0044e6e0 _FUN_0044e6e0 size=28
// RELOC: 0x1 DIR32 _g_W31_C_TlsIdx
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0044e6e0() {
    ((W40C_Tls*)TlsGetValue(g_W31_C_TlsIdx))->m_alloc->m_vtbl->m_alloc(0x290);
}

// FUNCTION: SpinTires.exe 0x0044e9c0 _FUN_0044e9c0 size=28
// RELOC: 0x1 DIR32 _g_W31_C_TlsIdx
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0044e9c0() {
    ((W40C_Tls*)TlsGetValue(g_W31_C_TlsIdx))->m_alloc->m_vtbl->m_alloc(0x290);
}
