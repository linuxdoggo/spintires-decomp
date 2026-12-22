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
