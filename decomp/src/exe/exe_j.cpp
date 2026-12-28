#include "exe/exe_j.h"

// ---------------------------------------------------------------------------
// Referenced .rdata globals (SpinTires.exe base 0x00400000, no PE .reloc; the
// raw immediates in the target are pinned by the // RELOC: annotations below).
// ---------------------------------------------------------------------------

extern "C" s32 g_EJ_00BED130;    // SpinTires.exe 0x00bed130 (identity quad {0,0,0,1.0f})
extern "C" s32 g_EJ_00BED134;    // SpinTires.exe 0x00bed134
extern "C" s32 g_EJ_00BED138;   // SpinTires.exe 0x00bed138
extern "C" s32 g_EJ_00BED13C;   // SpinTires.exe 0x00bed13c
extern "C" s32 g_EJ_00BF634C;   // SpinTires.exe 0x00bf634c (vtable)
extern "C" s32 g_EJ_00BFDBF0;   // SpinTires.exe 0x00bfdbf0 (vtable)
extern "C" s32 g_EJ_00C0A294;   // SpinTires.exe 0x00c0a294 (vtable, "GravityGun")
extern "C" double g_EJ_00C56D58; // SpinTires.exe 0x00c56d58 (0.0)

namespace exe_j {

// ---------------------------------------------------------------------------
// Guarded reference counters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00520020 ?Release@GuardA@exe_j@@QAEXXZ size=23
void GuardA::Release() {
    if (m_cnt != 0 && --m_cnt == 0) {
        m_ptr = 0;
    }
}

// FUNCTION: SpinTires.exe 0x005206f0 ?Release@GuardB@exe_j@@QAEXXZ size=23
void GuardB::Release() {
    if (m_cnt != 0 && --m_cnt == 0) {
        m_ptr = 0;
    }
}

// FUNCTION: SpinTires.exe 0x00527340 ?Release@GuardC@exe_j@@QAEXXZ size=23
void GuardC::Release() {
    if (m_cnt != 0 && --m_cnt == 0) {
        m_ptr = 0;
    }
}

// FUNCTION: SpinTires.exe 0x00527ae0 ?Release@GuardD@exe_j@@QAEXXZ size=23
void GuardD::Release() {
    if (m_cnt != 0 && --m_cnt == 0) {
        m_ptr = 0;
    }
}

// FUNCTION: SpinTires.exe 0x0052cc90 ?Release@GuardE@exe_j@@QAEXXZ size=23
void GuardE::Release() {
    if (m_cnt != 0 && --m_cnt == 0) {
        m_ptr = 0;
    }
}

// FUNCTION: SpinTires.exe 0x0052de90 ?Release@GuardF@exe_j@@QAEXXZ size=23
void GuardF::Release() {
    if (m_cnt != 0 && --m_cnt == 0) {
        m_ptr = 0;
    }
}

// FUNCTION: SpinTires.exe 0x0053f540 ?Release@GuardG@exe_j@@QAEXXZ size=23
void GuardG::Release() {
    if (m_cnt != 0 && --m_cnt == 0) {
        m_ptr = 0;
    }
}

// ---------------------------------------------------------------------------
// Zero checks on a count at +0x1c.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00520620 ?IsZero@ZeroA@exe_j@@QBEHXZ size=9
int ZeroA::IsZero() const {
    return m_cnt == 0;
}

// FUNCTION: SpinTires.exe 0x00527310 ?IsZero@ZeroB@exe_j@@QBEHXZ size=9
int ZeroB::IsZero() const {
    return m_cnt == 0;
}

// FUNCTION: SpinTires.exe 0x00527a10 ?IsZero@ZeroC@exe_j@@QBEHXZ size=9
int ZeroC::IsZero() const {
    return m_cnt == 0;
}

// FUNCTION: SpinTires.exe 0x0052fbc0 ?IsZero@ZeroD@exe_j@@QBEHXZ size=9
int ZeroD::IsZero() const {
    return m_cnt == 0;
}

// FUNCTION: SpinTires.exe 0x005353f0 ?IsZero@ZeroE@exe_j@@QBEHXZ size=9
int ZeroE::IsZero() const {
    return m_cnt == 0;
}

// ---------------------------------------------------------------------------
// Intrusive-list splice helpers (same shapes as exe_e Node11/Node29).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00521710 ?SpliceAlt@Node11a@exe_j@@QAEXPAUOwner11a@2@@Z size=76
void Node11a::SpliceAlt(Owner11a* owner) {
    Node11a* t = m_next;
    m_next = t->m_alt;
    if (t->m_alt->m_isnil == 0) {
        t->m_alt->m_prev = this;
    }
    t->m_prev = m_prev;
    Node11a* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_alt = this;
        m_prev = t;
        return;
    }
    Node11a* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x00521770 ?SpliceNext@Node11a@exe_j@@QAEXPAUOwner11a@2@@Z size=80
void Node11a::SpliceNext(Owner11a* owner) {
    Node11a* t = m_alt;
    m_alt = t->m_next;
    if (t->m_next->m_isnil == 0) {
        t->m_next->m_prev = this;
    }
    t->m_prev = m_prev;
    Node11a* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_next = this;
        m_prev = t;
        return;
    }
    Node11a* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x005223f0 ?SpliceAlt@Node49@exe_j@@QAEXPAUOwner49@2@@Z size=76
void Node49::SpliceAlt(Owner49* owner) {
    Node49* t = m_next;
    m_next = t->m_alt;
    if (t->m_alt->m_isnil == 0) {
        t->m_alt->m_prev = this;
    }
    t->m_prev = m_prev;
    Node49* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_alt = this;
        m_prev = t;
        return;
    }
    Node49* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x00522470 ?SpliceNext@Node49@exe_j@@QAEXPAUOwner49@2@@Z size=80
void Node49::SpliceNext(Owner49* owner) {
    Node49* t = m_alt;
    m_alt = t->m_next;
    if (t->m_next->m_isnil == 0) {
        t->m_next->m_prev = this;
    }
    t->m_prev = m_prev;
    Node49* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_next = this;
        m_prev = t;
        return;
    }
    Node49* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x0052e680 ?SpliceAlt@Node11b@exe_j@@QAEXPAUOwner11b@2@@Z size=76
void Node11b::SpliceAlt(Owner11b* owner) {
    Node11b* t = m_next;
    m_next = t->m_alt;
    if (t->m_alt->m_isnil == 0) {
        t->m_alt->m_prev = this;
    }
    t->m_prev = m_prev;
    Node11b* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_alt = this;
        m_prev = t;
        return;
    }
    Node11b* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x0052e6d0 ?SpliceNext@Node11b@exe_j@@QAEXPAUOwner11b@2@@Z size=80
void Node11b::SpliceNext(Owner11b* owner) {
    Node11b* t = m_alt;
    m_alt = t->m_next;
    if (t->m_next->m_isnil == 0) {
        t->m_next->m_prev = this;
    }
    t->m_prev = m_prev;
    Node11b* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_next = this;
        m_prev = t;
        return;
    }
    Node11b* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x005364a0 ?SpliceAlt@Node2d@exe_j@@QAEXPAUOwner2d@2@@Z size=76
void Node2d::SpliceAlt(Owner2d* owner) {
    Node2d* t = m_next;
    m_next = t->m_alt;
    if (t->m_alt->m_isnil == 0) {
        t->m_alt->m_prev = this;
    }
    t->m_prev = m_prev;
    Node2d* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_alt = this;
        m_prev = t;
        return;
    }
    Node2d* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x00536550 ?SpliceNext@Node2d@exe_j@@QAEXPAUOwner2d@2@@Z size=80
void Node2d::SpliceNext(Owner2d* owner) {
    Node2d* t = m_alt;
    m_alt = t->m_next;
    if (t->m_next->m_isnil == 0) {
        t->m_next->m_prev = this;
    }
    t->m_prev = m_prev;
    Node2d* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_next = this;
        m_prev = t;
        return;
    }
    Node2d* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x005369d0 ?SpliceAlt@Node35@exe_j@@QAEXPAUOwner35@2@@Z size=76
void Node35::SpliceAlt(Owner35* owner) {
    Node35* t = m_next;
    m_next = t->m_alt;
    if (t->m_alt->m_isnil == 0) {
        t->m_alt->m_prev = this;
    }
    t->m_prev = m_prev;
    Node35* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_alt = this;
        m_prev = t;
        return;
    }
    Node35* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x00536a80 ?SpliceNext@Node35@exe_j@@QAEXPAUOwner35@2@@Z size=80
void Node35::SpliceNext(Owner35* owner) {
    Node35* t = m_alt;
    m_alt = t->m_next;
    if (t->m_next->m_isnil == 0) {
        t->m_next->m_prev = this;
    }
    t->m_prev = m_prev;
    Node35* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_next = this;
        m_prev = t;
        return;
    }
    Node35* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x0053a9c0 ?SpliceAlt@Node31@exe_j@@QAEXPAUOwner31@2@@Z size=76
void Node31::SpliceAlt(Owner31* owner) {
    Node31* t = m_next;
    m_next = t->m_alt;
    if (t->m_alt->m_isnil == 0) {
        t->m_alt->m_prev = this;
    }
    t->m_prev = m_prev;
    Node31* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_alt = this;
        m_prev = t;
        return;
    }
    Node31* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x0053aa10 ?SpliceNext@Node31@exe_j@@QAEXPAUOwner31@2@@Z size=80
void Node31::SpliceNext(Owner31* owner) {
    Node31* t = m_alt;
    m_alt = t->m_next;
    if (t->m_next->m_isnil == 0) {
        t->m_next->m_prev = this;
    }
    t->m_prev = m_prev;
    Node31* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_next = this;
        m_prev = t;
        return;
    }
    Node31* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x0053afa0 ?SpliceAlt@Node5d@exe_j@@QAEXPAUOwner5d@2@@Z size=76
void Node5d::SpliceAlt(Owner5d* owner) {
    Node5d* t = m_next;
    m_next = t->m_alt;
    if (t->m_alt->m_isnil == 0) {
        t->m_alt->m_prev = this;
    }
    t->m_prev = m_prev;
    Node5d* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_alt = this;
        m_prev = t;
        return;
    }
    Node5d* p = m_prev;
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

// FUNCTION: SpinTires.exe 0x0053b020 ?SpliceNext@Node5d@exe_j@@QAEXPAUOwner5d@2@@Z size=80
void Node5d::SpliceNext(Owner5d* owner) {
    Node5d* t = m_alt;
    m_alt = t->m_next;
    if (t->m_next->m_isnil == 0) {
        t->m_next->m_prev = this;
    }
    t->m_prev = m_prev;
    Node5d* r = owner->m_root;
    if (this == r->m_prev) {
        r->m_prev = t;
        t->m_next = this;
        m_prev = t;
        return;
    }
    Node5d* p = m_prev;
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

} // namespace exe_j

// ---------------------------------------------------------------------------
// __fastcall bool-xor helper: *out = ((*p != 0) != v).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00524c30 @FUN_00524c30@16 size=26
extern "C" void __fastcall FUN_00524c30(const u8* p, int pad, u8* out, u8 v) {
    *out = ((*p != 0) != v);
}

namespace exe_j {

// ---------------------------------------------------------------------------
// 4-float vector subtract (x87).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00524c70 ?Sub@SubVecA@exe_j@@QAEXPBU12@@Z size=40
void SubVecA::Sub(const SubVecA* v) {
    m_x -= v->m_x;
    m_y -= v->m_y;
    m_z -= v->m_z;
    m_w -= v->m_w;
}

// FUNCTION: SpinTires.exe 0x00524ca0 ?Sub@SubVecB@exe_j@@QAEXPBU12@@Z size=40
void SubVecB::Sub(const SubVecB* v) {
    m_x -= v->m_x;
    m_y -= v->m_y;
    m_z -= v->m_z;
    m_w -= v->m_w;
}

// ---------------------------------------------------------------------------
// Memberwise copies.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00524ce0 ?CopyFrom@Copy16@exe_j@@QAEXPBU12@@Z size=29
void Copy16::CopyFrom(const Copy16* v) {
    m_00 = v->m_00;
    m_04 = v->m_04;
    m_08 = v->m_08;
    m_0c = v->m_0c;
}

// FUNCTION: SpinTires.exe 0x00524d50 ?CopyFrom@Copy48@exe_j@@QAEPAU12@PBU12@@Z size=81
Copy48* Copy48::CopyFrom(const Copy48* v) {
    for (int i = 0; i < 3; ++i) {
        m_e[i] = v->m_e[i];
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00525e90 ?CopyFrom@Copy68@exe_j@@QAEPAU12@PBU12@@Z size=109
Copy68* Copy68::CopyFrom(const Copy68* v) {
    m_00 = v->m_00;
    m_04 = v->m_04;
    m_08 = v->m_08;
    m_0c = v->m_0c;
    m_f10 = v->m_f10;
    m_14 = v->m_14;
    m_18 = v->m_18;
    m_1c = v->m_1c;
    m_20 = v->m_20;
    m_24 = v->m_24;
    m_28 = v->m_28;
    m_2c = v->m_2c;
    m_30 = v->m_30;
    m_34 = v->m_34;
    m_38 = v->m_38;
    m_3c = v->m_3c;
    m_40 = v->m_40;
    return this;
}

// FUNCTION: SpinTires.exe 0x00525f00 ?CopyFrom@Copy28@exe_j@@QAEPAU12@PBU12@@Z size=55
Copy28* Copy28::CopyFrom(const Copy28* v) {
    m_00 = v->m_00;
    m_04 = v->m_04;
    m_08 = v->m_08;
    m_0c = v->m_0c;
    m_f10 = v->m_f10;
    m_14 = v->m_14;
    m_18 = v->m_18;
    m_1c = v->m_1c;
    return this;
}

// ---------------------------------------------------------------------------
// Table/element accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00525240 ?GetTail@TailNode@exe_j@@QAEPAU12@XZ size=26
TailNode* TailNode::GetTail() {
    TailNode* n = this;
    while (n->m_next != 0) {
        n = n->m_next;
    }
    return n;
}

// FUNCTION: SpinTires.exe 0x005252f0 ?GetAt@Arr6c@exe_j@@QAEHH@Z size=13
int Arr6c::GetAt(int i) {
    return m_arr[i];
}

// FUNCTION: SpinTires.exe 0x00525620 ?GetAt@SlotsB8@exe_j@@QAEPAXH@Z size=16
void* SlotsB8::GetAt(int i) {
    return m_base + i * 0x70;
}

// FUNCTION: SpinTires.exe 0x00525730 ?GetFlag@Slots18@exe_j@@QAEHH@Z size=16
int Slots18::GetFlag(int i) {
    return m_slots[i].m_value;
}

// FUNCTION: SpinTires.exe 0x00526190 ?GetAt@Base16@exe_j@@QAEPAXH@Z size=12
void* Base16::GetAt(int i) {
    return m_base + i * 0x10;
}

// FUNCTION: SpinTires.exe 0x00526410 ?GetAt@PtrBase@exe_j@@QAEPAEH@Z size=9
u8* PtrBase::GetAt(int off) {
    return m_base + off;
}

// FUNCTION: SpinTires.exe 0x00526480 ?GetAt@Arr4b@exe_j@@QAEPAXH@Z size=12
void* Arr4b::GetAt(int i) {
    return m_base + i * 4;
}

// FUNCTION: SpinTires.exe 0x005264a0 ?GetAt@Arr2b@exe_j@@QAEPAXH@Z size=12
void* Arr2b::GetAt(int i) {
    return m_base + i * 2;
}

// FUNCTION: SpinTires.exe 0x005264b0 ?GetAt@Base70@exe_j@@QAEPAXH@Z size=12
void* Base70::GetAt(int i) {
    return m_base + i * 0x70;
}

// FUNCTION: SpinTires.exe 0x005264d0 ?GetAt@Base16b@exe_j@@QAEPAXH@Z size=12
void* Base16b::GetAt(int i) {
    return m_base + i * 0x10;
}

// ---------------------------------------------------------------------------
// Widget init/reset.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00525650 ?Init@Widget@exe_j@@QAEPAU12@E@Z size=42
Widget* Widget::Init(u8 v) {
    m_b0 = v;
    m_w8 = 0;
    m_b1 = 1;
    m_w2 = 0;
    m_wa = 1;
    m_dc = 0;
    m_d4 = 0;
    return this;
}

// Residue: target `xor edx, edx` vs base `xor ecx, ecx` (register/schedule: ecx/edx roles swapped).
// FUNCTION: SpinTires.exe 0x00525680 ?Reset@Widget@exe_j@@QAEPAU12@XZ size=118
// RELOC: 0x45 DIR32 _g_EJ_00BED130
// RELOC: 0x50 DIR32 _g_EJ_00BED134
// RELOC: 0x59 DIR32 _g_EJ_00BED138
// RELOC: 0x62 DIR32 _g_EJ_00BED13C
Widget* Widget::Reset() {
    m_b1 = 1;
    m_w8 = 0;
    m_w2 = 0;
    m_b0 = 0;
    m_dc = 0;
    m_d4 = 0;
    m_b2f = 0;
    m_wa = 1;
    float* f = &m_f30;
    for (int i = 0; i < 4; ++i) {
        f[i] = 0.0f;
    }
    m_d10 = 0;
    f = &m_f40;
    for (int i = 0; i < 4; ++i) {
        f[i] = 0.0f;
    }
    m_x50 = g_EJ_00BED130;
    m_x54 = g_EJ_00BED134;
    m_x58 = g_EJ_00BED138;
    m_x5c = g_EJ_00BED13C;
    f = &m_f60;
    for (int i = 0; i < 4; ++i) {
        f[i] = 1.0f;
    }
    return this;
}

// ---------------------------------------------------------------------------
// 3-field clear at +0x20..+0x28.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005257b0 ?Clear@Clear3@exe_j@@QAEPAU12@XZ size=14
Clear3* Clear3::Clear() {
    m_b = 0;
    m_d24 = 0;
    m_d28 = 0;
    return this;
}

// ---------------------------------------------------------------------------
// Vtable inits (raw .rdata address stores pinned via RELOC).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00525800 ?Init@VTInit1@exe_j@@QAEPAU12@XZ size=14
// RELOC: 0x9 DIR32 _g_EJ_00BF634C
VTInit1* VTInit1::Init() {
    m_f4 = 1.0f;
    m_p0 = (s32)&g_EJ_00BF634C;
    return this;
}

// Residue: target `mov dword ptr [eax], _g_EJ_00C0A294` vs base `<nop>` (register/schedule: store hoisted).
// FUNCTION: SpinTires.exe 0x005258a0 ?Init@GGInit@exe_j@@QAEPAU12@XZ size=40
// RELOC: 0x6 DIR32 _g_EJ_00C0A294
GGInit* GGInit::Init() {
    m_p0 = (s32)&g_EJ_00C0A294;
    float& f20 = m_f20;
    f20 = 1.0f;
    m_f20 = 1.0f;
    m_i60 = 0;
    m_i28 = -1;
    m_i24 = -1;
    m_i50 = 0;
    m_i30 = -1;
    float& f4 = m_f4;
    f4 = 1.0f;
    return this;
}

// ---------------------------------------------------------------------------
// Small getters/setters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00525920 ?Get@GetB2@exe_j@@QBEPAEPAE@Z size=15
u8* GetB2::Get(u8* out) const {
    *out = m_b;
    return out;
}

// FUNCTION: SpinTires.exe 0x00525930 ?Set@SetFbc@exe_j@@QAEXM@Z size=13
void SetFbc::Set(float v) {
    m_f = v;
}

// FUNCTION: SpinTires.exe 0x00525cb0 ?Init@VTInit2@exe_j@@QAEPAU12@XZ size=9
// RELOC: 0x4 DIR32 _g_EJ_00BFDBF0
VTInit2* VTInit2::Init() {
    m_p0 = (s32)&g_EJ_00BFDBF0;
    return this;
}

// ---------------------------------------------------------------------------
// {0, 0, 0x80000000} triple init.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00525f60 ?Init@Init3a@exe_j@@QAEPAU12@XZ size=23
Init3a* Init3a::Init() {
    m_a = 0;
    m_b = 0;
    m_c = (s32)0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00525fc0 ?Init@Init3b@exe_j@@QAEPAU12@XZ size=23
Init3b* Init3b::Init() {
    m_a = 0;
    m_b = 0;
    m_c = (s32)0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00526160 ?Init@Init3c@exe_j@@QAEPAU12@XZ size=23
Init3c* Init3c::Init() {
    m_a = 0;
    m_b = 0;
    m_c = (s32)0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x005262e0 ?Init@Init3d@exe_j@@QAEPAU12@XZ size=23
Init3d* Init3d::Init() {
    m_a = 0;
    m_b = 0;
    m_c = (s32)0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0052ac80 ?Init@Init3e@exe_j@@QAEPAU12@XZ size=23
Init3e* Init3e::Init() {
    m_a = 0;
    m_b = 0;
    m_c = (s32)0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0052b5a0 ?Init@Init3f@exe_j@@QAEPAU12@XZ size=23
Init3f* Init3f::Init() {
    m_a = 0;
    m_b = 0;
    m_c = (s32)0x80000000;
    return this;
}

// ---------------------------------------------------------------------------
// Byte setters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00526030 ?Set@SetB0a@exe_j@@QAEXE@Z size=9
void SetB0a::Set(u8 v) {
    m_b = v;
}

// FUNCTION: SpinTires.exe 0x00526040 ?Set@SetB0b@exe_j@@QAEXE@Z size=9
void SetB0b::Set(u8 v) {
    m_b = v;
}

// FUNCTION: SpinTires.exe 0x00526050 ?Set@SetB0c@exe_j@@QAEXE@Z size=9
void SetB0c::Set(u8 v) {
    m_b = v;
}

// FUNCTION: SpinTires.exe 0x00526060 ?Set@Set3a@exe_j@@QAEPAU12@HHH@Z size=31
Set3a* Set3a::Set(s32 a, s32 b, s32 c) {
    m_0 = a;
    m_4 = b;
    m_8 = c | (s32)0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x005260a0 ?Set@SetB0d@exe_j@@QAEXE@Z size=9
void SetB0d::Set(u8 v) {
    m_b = v;
}

// FUNCTION: SpinTires.exe 0x005260c0 ?Set@SetB0e@exe_j@@QAEXE@Z size=9
void SetB0e::Set(u8 v) {
    m_b = v;
}

// FUNCTION: SpinTires.exe 0x005260e0 ?Set@SetB0f@exe_j@@QAEXE@Z size=9
void SetB0f::Set(u8 v) {
    m_b = v;
}

// ---------------------------------------------------------------------------
// Dword clears at +4.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005261b0 ?Clear@ClearD4a@exe_j@@QAEXXZ size=8
void ClearD4a::Clear() {
    m_d = 0;
}

// FUNCTION: SpinTires.exe 0x005263e0 ?Set@Set3b@exe_j@@QAEPAU12@HHH@Z size=31
Set3b* Set3b::Set(s32 a, s32 b, s32 c) {
    m_0 = a;
    m_4 = b;
    m_8 = c | (s32)0x80000000;
    return this;
}

// ---------------------------------------------------------------------------
// Bitmask getters at +8.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005267a0 ?Get@MaskA@exe_j@@QBEHXZ size=9
int MaskA::Get() const {
    return m_v & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00526840 ?Get@MaskB@exe_j@@QBEHXZ size=9
int MaskB::Get() const {
    return m_v & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00526870 ?Get@MaskC@exe_j@@QBEHXZ size=9
int MaskC::Get() const {
    return m_v & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00526880 ?Clear@ClearD4b@exe_j@@QAEXXZ size=8
void ClearD4b::Clear() {
    m_d = 0;
}

// FUNCTION: SpinTires.exe 0x005268b0 ?Get@MaskD@exe_j@@QBEHXZ size=9
int MaskD::Get() const {
    return m_v & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00526950 ?Clear@ClearD4c@exe_j@@QAEXXZ size=8
void ClearD4c::Clear() {
    m_d = 0;
}

// FUNCTION: SpinTires.exe 0x00526980 ?Get@MaskE@exe_j@@QBEHXZ size=9
int MaskE::Get() const {
    return m_v & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x00526990 ?Clear@ClearD4d@exe_j@@QAEXXZ size=8
void ClearD4d::Clear() {
    m_d = 0;
}

// ---------------------------------------------------------------------------
// Array empty checks: ((last - first) & ~(size-1)) == 0.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00526fe0 ?IsEmpty@EmpA@exe_j@@QBEHXZ size=15
int EmpA::IsEmpty() const {
    return ((m_last - m_first) & 0xFFFFFFFC) == 0;
}

// FUNCTION: SpinTires.exe 0x005272a0 ?Size@SzA@exe_j@@QBEHXZ size=10
int SzA::Size() const {
    return (m_last - m_first) >> 3;
}

// ---------------------------------------------------------------------------
// Magic-division guarded counts.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00528ad0 ?GetCount@CntA@exe_j@@QBEHXZ size=33
int CntA::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 148;
}

// ---------------------------------------------------------------------------
// Misc setters/getters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0052a690 ?Set@SetD2c@exe_j@@QAEXH@Z size=10
void SetD2c::Set(s32 v) {
    m_d = v;
}

// FUNCTION: SpinTires.exe 0x0052a6b0 ?Get@GetBe8@exe_j@@QBEHXZ size=8
int GetBe8::Get() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x0052a980 ?Set@SetF12c@exe_j@@QAEXM@Z size=13
void SetF12c::Set(float v) {
    m_f = v;
}

// FUNCTION: SpinTires.exe 0x0052aac0 ?Set@SetB24@exe_j@@QAEXE@Z size=10
void SetB24::Set(u8 v) {
    m_b = v;
}

// FUNCTION: SpinTires.exe 0x0052aad0 ?Set@SetB25@exe_j@@QAEXE@Z size=10
void SetB25::Set(u8 v) {
    m_b = v;
}

// FUNCTION: SpinTires.exe 0x0052ab00 ?IsEmpty@EmpB@exe_j@@QBEHXZ size=15
int EmpB::IsEmpty() const {
    return ((m_last - m_first) & 0xFFFFFFFC) == 0;
}

// FUNCTION: SpinTires.exe 0x0052ac70 ?Set@SetB0g@exe_j@@QAEXE@Z size=9
void SetB0g::Set(u8 v) {
    m_b = v;
}

// FUNCTION: SpinTires.exe 0x0052aea0 ?Size@SzB@exe_j@@QBEHXZ size=10
int SzB::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x0052b430 ?GetCount@CntB@exe_j@@QBEHXZ size=31
int CntB::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 24;
}

// FUNCTION: SpinTires.exe 0x0052b830 ?Get@MaskF@exe_j@@QBEHXZ size=9
int MaskF::Get() const {
    return m_v & 0x3FFFFFFF;
}

// FUNCTION: SpinTires.exe 0x0052ba60 ?Clear@ClearD4e@exe_j@@QAEXXZ size=8
void ClearD4e::Clear() {
    m_d = 0;
}

// ---------------------------------------------------------------------------
// More array sizes/empty checks.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0052c100 ?IsEmpty@EmpC@exe_j@@QBEHXZ size=15
int EmpC::IsEmpty() const {
    return ((m_last - m_first) & 0xFFFFFFFC) == 0;
}

// FUNCTION: SpinTires.exe 0x0052c710 ?Size@SzC@exe_j@@QBEHXZ size=10
int SzC::Size() const {
    return (m_last - m_first) >> 5;
}

// FUNCTION: SpinTires.exe 0x0052c8b0 ?Size@SzD@exe_j@@QBEHXZ size=10
int SzD::Size() const {
    return (m_last - m_first) >> 3;
}

// FUNCTION: SpinTires.exe 0x0052c9f0 ?Size@SzE@exe_j@@QBEHXZ size=10
int SzE::Size() const {
    return (m_last - m_first) >> 3;
}

// FUNCTION: SpinTires.exe 0x0052cb10 ?Size@SzF@exe_j@@QBEHXZ size=10
int SzF::Size() const {
    return (m_last - m_first) >> 3;
}

// FUNCTION: SpinTires.exe 0x0052d440 ?GetCount@CntC@exe_j@@QBEHXZ size=33
int CntC::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 28;
}

// FUNCTION: SpinTires.exe 0x0053df30 ?Dot@DotV@exe_j@@QAEXPAMPBU12@@Z size=69
// RELOC: 0x10 DIR32 _g_EJ_00C56D58
void DotV::Dot(float* out, const DotV* v) {
    float t = v->m_y * m_y + (float)(v->m_x * m_x + g_EJ_00C56D58);
    t += v->m_z * m_z;
    t += v->m_w * m_w;
    *out = t;
}

// FUNCTION: SpinTires.exe 0x0053e000 ?Clear@ClearD4f@exe_j@@QAEPAU12@XZ size=10
ClearD4f* ClearD4f::Clear() {
    m_d = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0053e9f0 ?Size@SzJ@exe_j@@QBEHXZ size=10
int SzJ::Size() const {
    return (m_last - m_first) >> 4;
}

// FUNCTION: SpinTires.exe 0x0053ea00 ?IsEmpty@EmpF@exe_j@@QBEHXZ size=15
int EmpF::IsEmpty() const {
    return ((m_last - m_first) & 0xFFFFFFF0) == 0;
}

// FUNCTION: SpinTires.exe 0x0053ed20 ?Size@SzK@exe_j@@QBEHXZ size=10
int SzK::Size() const {
    return (m_last - m_first) >> 6;
}

// FUNCTION: SpinTires.exe 0x0053ed30 ?IsEmpty@EmpG@exe_j@@QBEHXZ size=15
int EmpG::IsEmpty() const {
    return ((m_last - m_first) & 0xFFFFFFC0) == 0;
}

// FUNCTION: SpinTires.exe 0x0053f390 ?IsEmpty@EmpD@exe_j@@QBEHXZ size=15
int EmpD::IsEmpty() const {
    return ((m_last - m_first) & 0xFFFFFFFC) == 0;
}

// FUNCTION: SpinTires.exe 0x0053f610 ?Size@SzL@exe_j@@QBEHXZ size=10
int SzL::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x0053f750 ?GetCount@CntE@exe_j@@QBEHXZ size=31
int CntE::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 20;
}

// FUNCTION: SpinTires.exe 0x0053fc50 ?GetCount@CntF@exe_j@@QBEHXZ size=31
int CntF::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 100;
}

// ---------------------------------------------------------------------------
// Remaining size/empty accessors for the 0x0052..0x0053 families.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00535940 ?Size@SzG@exe_j@@QBEHXZ size=10
int SzG::Size() const {
    return (m_last - m_first) >> 5;
}

// FUNCTION: SpinTires.exe 0x00535a60 ?Size@SzH@exe_j@@QBEHXZ size=10
int SzH::Size() const {
    return (m_last - m_first) >> 3;
}

// FUNCTION: SpinTires.exe 0x00535df0 ?Size@SzI@exe_j@@QBEHXZ size=10
int SzI::Size() const {
    return (m_last - m_first) >> 2;
}

// FUNCTION: SpinTires.exe 0x005360e0 ?IsEmpty@EmpE@exe_j@@QBEHXZ size=15
int EmpE::IsEmpty() const {
    return ((m_last - m_first) & 0xFFFFFFF8) == 0;
}

// FUNCTION: SpinTires.exe 0x00536ff0 ?GetCount@CntD@exe_j@@QBEHXZ size=31
int CntD::GetCount() const {
    if (m_first == 0) {
        return 0;
    }
    return (m_last - m_first) / 40;
}

} // namespace exe_j

// ---------------------------------------------------------------------------
// __cdecl fill: dst[i] = *src for i in [0, count).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0052b880 _FUN_0052b880 size=33
extern "C" void __cdecl FUN_0052b880(u32* dst, int count, const u32* src) {
    int i;
    for (i = 0; i < count; ++i) {
        dst[i] = *src;
    }
}

// ---------------------------------------------------------------------------
// Constant/zero returns and 4-byte byte clears.
// ---------------------------------------------------------------------------

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" unsigned long g_EJ_TlsIndex;   // SpinTires.exe 0x00cc0bd8
extern "C" void FUN_00527a20(void* p);
extern "C" void FUN_0052ddd0(void* p);
extern "C" void FUN_00540e90(void* p);

namespace exe_j {

// FUNCTION: SpinTires.exe 0x00524df0 ?Value@RetOneA@exe_j@@QBEHH@Z size=8
int RetOneA::Value(int) const {
    return 1;
}

// FUNCTION: SpinTires.exe 0x00524e00 ?Value@RetOneB@exe_j@@QBEHH@Z size=8
int RetOneB::Value(int) const {
    return 1;
}

// FUNCTION: SpinTires.exe 0x00524e30 ?Clear@ClearByte@exe_j@@QBEXPAE@Z size=10
void ClearByte::Clear(u8* p) const {
    *p = 0;
}

// FUNCTION: SpinTires.exe 0x00525f50 ?Get@TlsKey@exe_j@@QBEPAXXZ size=10
// RELOC: 0x5 DIR32 __imp__TlsGetValue@4
void* TlsKey::Get() const {
    return TlsGetValue(m_key);
}

// FUNCTION: SpinTires.exe 0x00527320 ?Invoke@WrapA@exe_j@@QAEXXZ size=8
// RELOC: 0x2 REL32 _FUN_00527a20
void WrapA::Invoke() {
    FUN_00527a20(this);
}

// FUNCTION: SpinTires.exe 0x0052cc70 ?Invoke@WrapB@exe_j@@QAEXXZ size=8
// RELOC: 0x2 REL32 _FUN_0052ddd0
void WrapB::Invoke() {
    FUN_0052ddd0(this);
}

// FUNCTION: SpinTires.exe 0x0053f520 ?Invoke@WrapC@exe_j@@QAEXXZ size=8
// RELOC: 0x2 REL32 _FUN_00540e90
void WrapC::Invoke() {
    FUN_00540e90(this);
}

} // namespace exe_j

// ---------------------------------------------------------------------------
// Global TLS index accessor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00524db0 _FUN_00524db0 size=13
// RELOC: 0x1 DIR32 _g_EJ_TlsIndex
extern "C" void* __cdecl FUN_00524db0() {
    return TlsGetValue(g_EJ_TlsIndex);
}

// ---------------------------------------------------------------------------
// LTCG custom-register blockers (NOT annotated; documented evidence only).
// All of these read at least one of eax/ecx/edx/esi before the first write to
// it, i.e. they take arguments in registers no standard C++ calling
// convention provides in single-TU .obj mode (/GL + /LTCG rewrite):
//   0x00523d00  ecx=end, edx=src, [esp+4]=dst 4-byte copy loop
//   0x00524480  ecx=end, edx=src, [esp+4]=dst 4-byte copy loop
//   0x00524730  edx=end, eax=dst, [esp+4]=src 4-byte copy loop
//   0x00524980  ecx=src(backward), edx=end, eax=dst 4-byte copy loop
//   0x00524ab0  edx=end, eax=dst, [esp+4]=src 4-byte copy loop (null-dst skip)
//   0x00524c00  ecx=src, eax=dst 3-float x87 copy (flds (%ecx)/fstps (%eax))
//   0x00525950  eax=this float store: fstps 0xa8(%eax)
//   0x00526b20  ecx=src, eax=dst 3-float x87 copy
//   0x00526bd0  eax=mask live-in: orw %ax / andw %ax on +0xb8 flags
//   0x00529980  edx=end, ecx=src, [esp+4]=dst 0x10-byte copy loop
//   0x00529b00  ecx=count, edx=src, [esp+4]=dst 0x10-byte fill (null-dst skip)
//   0x00529cf0  edx=end, eax=dst, [esp+4]=src 0x10-byte copy loop
//   0x0052a3c0  ecx=src(backward), eax=dst 0x10-byte copy loop
//   0x0052a530  edx=end, eax=dst, [esp+4]=src 0x10-byte copy (null-dst skip)
//   0x0052a7e0  eax=this float store: fstps 0xd8(%eax)
//   0x0052a7f0  eax=this float store: fstps 0xd4(%eax)
//   0x0052a8c0  eax=this float store: fstps 0xcc(%eax)
//   0x0052a8d0  eax=this float store: fstps 0xc8(%eax)
//   0x0052a940  eax=this float store: fstps 0x114(%eax)
//   0x0052a950  eax=this float store: fstps 0x118(%eax)
//   0x0052a960  eax=this float store: fstps 0x13c(%eax)
//   0x0052a970  eax=this float store: fstps 0x140(%eax)
//   0x0052aab0  eax=this float store: fstps 0x20(%eax)
//   0x0052b960  edx=end, ecx=src, [esp+4]=dst 0x18-byte copy loop
//   0x0052b9e0  ecx=count, edx=src, [esp+4]=dst 0x18-byte fill (null-dst skip)
//   0x0052baa0  edx=end, eax=dst, [esp+4]=src 0x18-byte copy loop
//   0x0052bbd0  ecx=src(backward), eax=dst 0x18-byte copy loop
//   0x0052bc10  edx=end, eax=dst, [esp+4]=src 0x18-byte copy (null-dst skip)
//   0x00531a20  edx=end, ecx=src, [esp+4]=dst 8-byte copy loop
//   0x00531b60  edx=end, ecx=src, [esp+4]=dst 8-byte copy loop
//   0x00531ca0  edx=end, ecx=src, [esp+4]=dst 8-byte copy loop
//   0x00532d80  edx=end, ecx=src, [esp+4]=dst 8-byte copy loop
//   0x00532e90  edx=end, ecx=src, [esp+4]=dst 8-byte copy loop
//   0x00532fa0  edx=end, ecx=src, [esp+4]=dst 8-byte copy loop
//   0x005330c0  ecx=count, edx=src, [esp+4]=dst 8-byte fill (null-dst skip)
//   0x005330f0  ecx=count, edx=src, [esp+4]=dst 8-byte fill (null-dst skip)
//   0x00533120  ecx=count, edx=src, [esp+4]=dst 8-byte fill (null-dst skip)
//   0x00533630  edx=end, eax=dst, [esp+4]=src 8-byte copy loop
//   0x005336d0  edx=end, eax=dst, [esp+4]=src 8-byte copy loop
//   0x00533770  edx=end, eax=dst, [esp+4]=src 8-byte copy loop
//   0x00533d50  ecx=src(backward), eax=dst 8-byte copy loop
//   0x00533da0  ecx=src(backward), eax=dst 8-byte copy loop
//   0x00533df0  ecx=src(backward), eax=dst 8-byte copy loop
//   0x00534190  edx=end, eax=dst, [esp+4]=src 8-byte copy (null-dst skip)
//   0x005341c0  edx=end, eax=dst, [esp+4]=src 8-byte copy (null-dst skip)
//   0x005341f0  edx=end, eax=dst, [esp+4]=src 8-byte copy (null-dst skip)
//   0x0053c140  edx=end, ecx=src, [esp+4]=dst 8-byte copy loop
//   0x0053ce90  ecx=count, edx=src, [esp+4]=dst 8-byte fill (null-dst skip)
//   0x0053d150  edx=end, ecx=src, [esp+4]=dst 8-byte copy loop
//   0x0053d9d0  ecx=src(backward), eax=dst 8-byte copy loop
//   0x0053dbc0  edx=end, eax=dst, [esp+4]=src 8-byte copy (null-dst skip)
// Every entry above is a whole-program-optimized block copy/fill helper or a
// register-passed `this` accessor; the first differing instruction is the
// very first load (e.g. 0x00524c00 starts `flds (%ecx); fstps (%eax)` with
// both ecx and eax live-in). 51 functions total.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Pool-allocation dispatchers: tail-call the pool allocator for a positive
// size, otherwise allocate through the operator new thunk (same shape as
// exe_l 0x005726c0).
// ---------------------------------------------------------------------------

extern "C" void* __cdecl FUN_00593fa0(u32 size);
extern "C" void* __fastcall FUN_00523e10(u32 n);
extern "C" void* __fastcall FUN_00523ff0(u32 n);
extern "C" void* __fastcall FUN_005240d0(u32 n);
extern "C" void* __fastcall FUN_00524190(u32 n);
extern "C" void* __fastcall FUN_00529310(u32 n);
extern "C" void* __fastcall FUN_00529450(u32 n);
extern "C" void* __fastcall FUN_005294d0(u32 n);
extern "C" void* __fastcall FUN_00529600(u32 n);
extern "C" void* __fastcall FUN_005296d0(u32 n);
extern "C" void* __fastcall FUN_0052a4a0(u32 n);
extern "C" void* __fastcall FUN_0052b770(u32 n);
extern "C" void* __fastcall FUN_00531650(u32 n);
extern "C" void* __fastcall FUN_00531700(u32 n);
extern "C" void* __fastcall FUN_00531800(u32 n);
extern "C" void* __fastcall FUN_00531960(u32 n);
extern "C" void* __fastcall FUN_00531aa0(u32 n);
extern "C" void* __fastcall FUN_00531be0(u32 n);
extern "C" void* __fastcall FUN_00531d20(u32 n);
extern "C" void* __fastcall FUN_00531ed0(u32 n);
extern "C" void* __fastcall FUN_0053c0b0(u32 n);
extern "C" void* __fastcall FUN_0053c1c0(u32 n);
extern "C" void* __fastcall FUN_0053c230(u32 n);
extern "C" void* __fastcall FUN_0053c2c0(u32 n);

// FUNCTION: SpinTires.exe 0x521320 @FUN_00521320@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00523e10@4
extern "C" void* __fastcall FUN_00521320(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00523e10(n);
}

// FUNCTION: SpinTires.exe 0x521b10 @FUN_00521b10@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00523ff0@4
extern "C" void* __fastcall FUN_00521b10(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00523ff0(n);
}

// FUNCTION: SpinTires.exe 0x522670 @FUN_00522670@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_005240d0@4
extern "C" void* __fastcall FUN_00522670(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_005240d0(n);
}

// FUNCTION: SpinTires.exe 0x522b50 @FUN_00522b50@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00524190@4
extern "C" void* __fastcall FUN_00522b50(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00524190(n);
}

// FUNCTION: SpinTires.exe 0x5280a0 @FUN_005280a0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00529310@4
extern "C" void* __fastcall FUN_005280a0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00529310(n);
}

// FUNCTION: SpinTires.exe 0x5284d0 @FUN_005284d0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00529450@4
extern "C" void* __fastcall FUN_005284d0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00529450(n);
}

// FUNCTION: SpinTires.exe 0x5285f0 @FUN_005285f0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_005294d0@4
extern "C" void* __fastcall FUN_005285f0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_005294d0(n);
}

// FUNCTION: SpinTires.exe 0x5288d0 @FUN_005288d0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00529600@4
extern "C" void* __fastcall FUN_005288d0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00529600(n);
}

// FUNCTION: SpinTires.exe 0x528cb0 @FUN_00528cb0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_005296d0@4
extern "C" void* __fastcall FUN_00528cb0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_005296d0(n);
}

// FUNCTION: SpinTires.exe 0x52a230 @FUN_0052a230@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0052a4a0@4
extern "C" void* __fastcall FUN_0052a230(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_0052a4a0(n);
}

// FUNCTION: SpinTires.exe 0x52b360 @FUN_0052b360@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0052b770@4
extern "C" void* __fastcall FUN_0052b360(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_0052b770(n);
}

// FUNCTION: SpinTires.exe 0x52e4b0 @FUN_0052e4b0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00531650@4
extern "C" void* __fastcall FUN_0052e4b0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00531650(n);
}

// FUNCTION: SpinTires.exe 0x52e890 @FUN_0052e890@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00531700@4
extern "C" void* __fastcall FUN_0052e890(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00531700(n);
}

// FUNCTION: SpinTires.exe 0x52ec30 @FUN_0052ec30@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00531800@4
extern "C" void* __fastcall FUN_0052ec30(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00531800(n);
}

// FUNCTION: SpinTires.exe 0x52f000 @FUN_0052f000@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00531960@4
extern "C" void* __fastcall FUN_0052f000(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00531960(n);
}

// FUNCTION: SpinTires.exe 0x52f3d0 @FUN_0052f3d0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00531aa0@4
extern "C" void* __fastcall FUN_0052f3d0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00531aa0(n);
}

// FUNCTION: SpinTires.exe 0x52f7a0 @FUN_0052f7a0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00531be0@4
extern "C" void* __fastcall FUN_0052f7a0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00531be0(n);
}

// FUNCTION: SpinTires.exe 0x52fb70 @FUN_0052fb70@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00531d20@4
extern "C" void* __fastcall FUN_0052fb70(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00531d20(n);
}

// FUNCTION: SpinTires.exe 0x5309f0 @FUN_005309f0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00531ed0@4
extern "C" void* __fastcall FUN_005309f0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_00531ed0(n);
}

// FUNCTION: SpinTires.exe 0x539af0 @FUN_00539af0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0053c0b0@4
extern "C" void* __fastcall FUN_00539af0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_0053c0b0(n);
}

// FUNCTION: SpinTires.exe 0x539e00 @FUN_00539e00@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0053c1c0@4
extern "C" void* __fastcall FUN_00539e00(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_0053c1c0(n);
}

// FUNCTION: SpinTires.exe 0x53a1c0 @FUN_0053a1c0@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0053c230@4
extern "C" void* __fastcall FUN_0053a1c0(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_0053c230(n);
}

// FUNCTION: SpinTires.exe 0x53ac50 @FUN_0053ac50@4 size=20
// RELOC: 0x7 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_0053c2c0@4
extern "C" void* __fastcall FUN_0053ac50(u32 n) {
    if (n <= 0) {
        return FUN_00593fa0(0);
    }
    return FUN_0053c2c0(n);
}

// ---------------------------------------------------------------------------
// Operator new/delete thunk wrappers.
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_00593f9a(void* p);
extern "C" void* g_EJ_00CCF29C;   // SpinTires.exe 0x00ccf29c

// FUNCTION: SpinTires.exe 0x005286d0 _FUN_005286d0 size=11
// RELOC: 0x3 REL32 _FUN_00593fa0
extern "C" void* __cdecl FUN_005286d0(void) {
    return FUN_00593fa0(0);
}

// FUNCTION: SpinTires.exe 0x00536010 _FUN_00536010 size=13
// RELOC: 0x1 DIR32 _g_EJ_00CCF29C
// RELOC: 0x7 REL32 _FUN_00593f9a
extern "C" void __cdecl FUN_00536010(void) {
    FUN_00593f9a(g_EJ_00CCF29C);
}

// FUNCTION: SpinTires.exe 0x00537c30 _FUN_00537c30 size=13
// RELOC: 0x1 DIR32 _g_EJ_00CCF29C
// RELOC: 0x7 REL32 _FUN_00593f9a
extern "C" void __cdecl FUN_00537c30(void) {
    FUN_00593f9a(g_EJ_00CCF29C);
}

// ---------------------------------------------------------------------------
// Global accessors returning whether a dword of a singleton is non-zero.
// ---------------------------------------------------------------------------

extern "C" s32* FUN_004068e0(void);
extern "C" s32* FUN_00402e90(void);

// FUNCTION: SpinTires.exe 0x0053f2d0 _FUN_0053f2d0 size=15
// RELOC: 0x1 REL32 _FUN_004068e0
extern "C" bool __cdecl FUN_0053f2d0(void) {
    return *FUN_004068e0() != 0;
}

// FUNCTION: SpinTires.exe 0x0053f330 _FUN_0053f330 size=15
// RELOC: 0x1 REL32 _FUN_00402e90
extern "C" bool __cdecl FUN_0053f330(void) {
    return *FUN_00402e90() != 0;
}

// ---------------------------------------------------------------------------
// Compact leaf helpers (constant returns, field/address getters, small
// setters, empty bodies). Every entry is a standard-ABI leaf from the
// 0x00520000..0x0053ffff range that was previously unclaimed.
// ---------------------------------------------------------------------------

extern "C" u8 g_EJ_00BED100;    // SpinTires.exe 0x00bed100

// FUNCTION: SpinTires.exe 0x00521060 _FUN_00521060 size=6
extern "C" int __cdecl FUN_00521060(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00524cd0 _FUN_00524cd0 size=6
// RELOC: 0x1 DIR32 _g_EJ_00BED100
extern "C" void* __cdecl FUN_00524cd0(void) {
    return &g_EJ_00BED100;
}

// FUNCTION: SpinTires.exe 0x00525040 @FUN_00525040@4 size=4
extern "C" int __fastcall FUN_00525040(void* self) {
    return *(int*)((char*)self + 0x0C);
}

// FUNCTION: SpinTires.exe 0x00524d20 @FUN_00524d20@4 size=4
extern "C" void* __fastcall FUN_00524d20(void* self) {
    return (char*)self + 0x20;
}

// FUNCTION: SpinTires.exe 0x00526020 @FUN_00526020@4 size=3
extern "C" int __fastcall FUN_00526020(void* self) {
    return *(int*)self;
}

// FUNCTION: SpinTires.exe 0x005251a0 @FUN_005251a0@4 size=7
// RELOC: 0x2 DIR32 _g_EJ_00BFDBF0
extern "C" void __fastcall FUN_005251a0(void* self) {
    *(void**)self = &g_EJ_00BFDBF0;
}

// FUNCTION: SpinTires.exe 0x005259e0 @FUN_005259e0@4 size=3
extern "C" int __fastcall FUN_005259e0(void* self) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x005200d0 _FUN_005200d0 size=1
extern "C" void __cdecl FUN_005200d0(void) {
}
extern "C" u8 g_EJ_00C52880;

// FUNCTION: SpinTires.exe 0x005203a0 _FUN_005203a0 size=1
extern "C" void __cdecl FUN_005203a0(void) {
}

// FUNCTION: SpinTires.exe 0x005205d0 _FUN_005205d0 size=1
extern "C" void __cdecl FUN_005205d0(void) {
}

// FUNCTION: SpinTires.exe 0x00520b00 _FUN_00520b00 size=1
extern "C" void __cdecl FUN_00520b00(void) {
}

// FUNCTION: SpinTires.exe 0x00520ff0 _FUN_00520ff0 size=1
extern "C" void __cdecl FUN_00520ff0(void) {
}

// FUNCTION: SpinTires.exe 0x00521010 _FUN_00521010 size=1
extern "C" void __cdecl FUN_00521010(void) {
}

// FUNCTION: SpinTires.exe 0x00521070 _FUN_00521070 size=1
extern "C" void __cdecl FUN_00521070(void) {
}

// FUNCTION: SpinTires.exe 0x00521550 _FUN_00521550 size=1
extern "C" void __cdecl FUN_00521550(void) {
}

// FUNCTION: SpinTires.exe 0x00521570 _FUN_00521570 size=1
extern "C" void __cdecl FUN_00521570(void) {
}

// FUNCTION: SpinTires.exe 0x005215b0 _FUN_005215b0 size=6
extern "C" int __cdecl FUN_005215b0(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00521830 _FUN_00521830 size=1
extern "C" void __cdecl FUN_00521830(void) {
}

// FUNCTION: SpinTires.exe 0x00521890 _FUN_00521890 size=6
extern "C" int __cdecl FUN_00521890(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005218a0 _FUN_005218a0 size=1
extern "C" void __cdecl FUN_005218a0(void) {
}

// FUNCTION: SpinTires.exe 0x00521d10 _FUN_00521d10 size=1
extern "C" void __cdecl FUN_00521d10(void) {
}

// FUNCTION: SpinTires.exe 0x005220c0 _FUN_005220c0 size=6
extern "C" int __cdecl FUN_005220c0(void) {
    return 0x04444444;
}

// FUNCTION: SpinTires.exe 0x005225c0 _FUN_005225c0 size=6
extern "C" int __cdecl FUN_005225c0(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005225d0 _FUN_005225d0 size=6
extern "C" int __cdecl FUN_005225d0(void) {
    return 0x1fffffff;
}

// FUNCTION: SpinTires.exe 0x00522ab0 _FUN_00522ab0 size=6
extern "C" int __cdecl FUN_00522ab0(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00522ac0 _FUN_00522ac0 size=6
extern "C" int __cdecl FUN_00522ac0(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00523050 _FUN_00523050 size=6
extern "C" int __cdecl FUN_00523050(void) {
    return 0x04444444;
}

// FUNCTION: SpinTires.exe 0x005230b0 _FUN_005230b0 size=6
extern "C" int __cdecl FUN_005230b0(void) {
    return 0x1fffffff;
}

// FUNCTION: SpinTires.exe 0x00523d60 _FUN_00523d60 size=1
extern "C" void __cdecl FUN_00523d60(void) {
}

// FUNCTION: SpinTires.exe 0x00523d70 _FUN_00523d70 size=1
extern "C" void __cdecl FUN_00523d70(void) {
}

// FUNCTION: SpinTires.exe 0x00523e00 _FUN_00523e00 size=1
extern "C" void __cdecl FUN_00523e00(void) {
}

// FUNCTION: SpinTires.exe 0x00523eb0 _FUN_00523eb0 size=1
extern "C" void __cdecl FUN_00523eb0(void) {
}

// FUNCTION: SpinTires.exe 0x00523f20 _FUN_00523f20 size=1
extern "C" void __cdecl FUN_00523f20(void) {
}

// FUNCTION: SpinTires.exe 0x00523f30 _FUN_00523f30 size=1
extern "C" void __cdecl FUN_00523f30(void) {
}

// FUNCTION: SpinTires.exe 0x00523f40 _FUN_00523f40 size=1
extern "C" void __cdecl FUN_00523f40(void) {
}

// FUNCTION: SpinTires.exe 0x00523f50 _FUN_00523f50 size=1
extern "C" void __cdecl FUN_00523f50(void) {
}

// FUNCTION: SpinTires.exe 0x00523fe0 _FUN_00523fe0 size=1
extern "C" void __cdecl FUN_00523fe0(void) {
}

// FUNCTION: SpinTires.exe 0x00524090 _FUN_00524090 size=1
extern "C" void __cdecl FUN_00524090(void) {
}

// FUNCTION: SpinTires.exe 0x005240a0 _FUN_005240a0 size=1
extern "C" void __cdecl FUN_005240a0(void) {
}

// FUNCTION: SpinTires.exe 0x005240b0 _FUN_005240b0 size=1
extern "C" void __cdecl FUN_005240b0(void) {
}

// FUNCTION: SpinTires.exe 0x005240c0 _FUN_005240c0 size=1
extern "C" void __cdecl FUN_005240c0(void) {
}

// FUNCTION: SpinTires.exe 0x00524260 _FUN_00524260 size=1
extern "C" void __cdecl FUN_00524260(void) {
}

// FUNCTION: SpinTires.exe 0x00524270 _FUN_00524270 size=1
extern "C" void __cdecl FUN_00524270(void) {
}

// FUNCTION: SpinTires.exe 0x00524280 _FUN_00524280 size=1
extern "C" void __cdecl FUN_00524280(void) {
}

// FUNCTION: SpinTires.exe 0x005242a0 _FUN_005242a0 size=1
extern "C" void __cdecl FUN_005242a0(void) {
}

// FUNCTION: SpinTires.exe 0x00524350 _FUN_00524350 size=1
extern "C" void __cdecl FUN_00524350(void) {
}

// FUNCTION: SpinTires.exe 0x005243d0 _FUN_005243d0 size=1
extern "C" void __cdecl FUN_005243d0(void) {
}

// FUNCTION: SpinTires.exe 0x005245e0 _FUN_005245e0 size=1
extern "C" void __cdecl FUN_005245e0(void) {
}

// FUNCTION: SpinTires.exe 0x005245f0 _FUN_005245f0 size=1
extern "C" void __cdecl FUN_005245f0(void) {
}

// FUNCTION: SpinTires.exe 0x00524660 _FUN_00524660 size=1
extern "C" void __cdecl FUN_00524660(void) {
}

// FUNCTION: SpinTires.exe 0x00524710 _FUN_00524710 size=1
extern "C" void __cdecl FUN_00524710(void) {
}

// FUNCTION: SpinTires.exe 0x00524900 _FUN_00524900 size=1
extern "C" void __cdecl FUN_00524900(void) {
}

// FUNCTION: SpinTires.exe 0x00524930 _FUN_00524930 size=1
extern "C" void __cdecl FUN_00524930(void) {
}

// FUNCTION: SpinTires.exe 0x005249e0 _FUN_005249e0 size=1
extern "C" void __cdecl FUN_005249e0(void) {
}

// FUNCTION: SpinTires.exe 0x00524a40 _FUN_00524a40 size=1
extern "C" void __cdecl FUN_00524a40(void) {
}

// FUNCTION: SpinTires.exe 0x00524d00 _FUN_00524d00 size=6
// RELOC: 0x1 DIR32 _g_EJ_00BED130
extern "C" void* __cdecl FUN_00524d00(void) {
    return (void*)&g_EJ_00BED130;
}

// FUNCTION: SpinTires.exe 0x00525260 @FUN_00525260@4 size=4
extern "C" int __fastcall FUN_00525260(void* self) {
    return *(int*)((char*)self + 0x0C);
}

// FUNCTION: SpinTires.exe 0x005252e0 @FUN_005252e0@4 size=4
extern "C" int __fastcall FUN_005252e0(void* self) {
    return *(int*)((char*)self + 0x70);
}

// FUNCTION: SpinTires.exe 0x00525370 @FUN_00525370@4 size=4
extern "C" int __fastcall FUN_00525370(void* self) {
    return *(int*)((char*)self + 0x04);
}

// FUNCTION: SpinTires.exe 0x00525590 @FUN_00525590@4 size=4
extern "C" int __fastcall FUN_00525590(void* self) {
    return *(int*)((char*)self + 0x34);
}

// FUNCTION: SpinTires.exe 0x005255a0 @FUN_005255a0@4 size=4
extern "C" int __fastcall FUN_005255a0(void* self) {
    return *(int*)((char*)self + 0x14);
}

// FUNCTION: SpinTires.exe 0x00525740 @FUN_00525740@4 size=4
extern "C" int __fastcall FUN_00525740(void* self) {
    return *(int*)((char*)self + 0x18);
}

// FUNCTION: SpinTires.exe 0x00525750 @FUN_00525750@4 size=4
extern "C" void* __fastcall FUN_00525750(void* self) {
    return (char*)self + 0x20;
}

// FUNCTION: SpinTires.exe 0x00525760 @FUN_00525760@4 size=4
extern "C" int __fastcall FUN_00525760(void* self) {
    return *(int*)((char*)self + 0x18);
}

// FUNCTION: SpinTires.exe 0x00525770 @FUN_00525770@4 size=4
extern "C" void* __fastcall FUN_00525770(void* self) {
    return (char*)self + 0x20;
}

// FUNCTION: SpinTires.exe 0x00525780 @FUN_00525780@4 size=4
extern "C" int __fastcall FUN_00525780(void* self) {
    return *(int*)((char*)self + 0x60);
}

// FUNCTION: SpinTires.exe 0x00525790 @FUN_00525790@4 size=4
extern "C" int __fastcall FUN_00525790(void* self) {
    return *(int*)((char*)self + 0x18);
}

// FUNCTION: SpinTires.exe 0x005257a0 @FUN_005257a0@4 size=4
extern "C" void* __fastcall FUN_005257a0(void* self) {
    return (char*)self + 0x20;
}

// FUNCTION: SpinTires.exe 0x005257c0 @FUN_005257c0@4 size=7
// RELOC: 0x2 DIR32 _g_EJ_00BF634C
extern "C" void __fastcall FUN_005257c0(void* self) {
    *(void**)self = &g_EJ_00BF634C;
}

// FUNCTION: SpinTires.exe 0x00525900 @FUN_00525900@4 size=7
// RELOC: 0x2 DIR32 _g_EJ_00BF634C
extern "C" void __fastcall FUN_00525900(void* self) {
    *(void**)self = &g_EJ_00BF634C;
}

// FUNCTION: SpinTires.exe 0x00525910 @FUN_00525910@4 size=4
extern "C" void* __fastcall FUN_00525910(void* self) {
    return (char*)self + 0x10;
}

// FUNCTION: SpinTires.exe 0x00525970 @FUN_00525970@4 size=4
extern "C" int __fastcall FUN_00525970(void* self) {
    return *(int*)((char*)self + 0x18);
}

// FUNCTION: SpinTires.exe 0x00525af0 _FUN_00525af0 size=1
extern "C" void __cdecl FUN_00525af0(void) {
}

// FUNCTION: SpinTires.exe 0x00526180 _FUN_00526180 size=1
extern "C" void __cdecl FUN_00526180(void) {
}

// FUNCTION: SpinTires.exe 0x005261a0 @FUN_005261a0@4 size=4
extern "C" int __fastcall FUN_005261a0(void* self) {
    return *(int*)((char*)self + 0x04);
}

// FUNCTION: SpinTires.exe 0x00526200 _FUN_00526200 size=1
extern "C" void __cdecl FUN_00526200(void) {
}

// FUNCTION: SpinTires.exe 0x00526300 _FUN_00526300 size=1
extern "C" void __cdecl FUN_00526300(void) {
}

// FUNCTION: SpinTires.exe 0x00526400 _FUN_00526400 size=1
extern "C" void __cdecl FUN_00526400(void) {
}

// FUNCTION: SpinTires.exe 0x00526420 @FUN_00526420@4 size=4
extern "C" int __fastcall FUN_00526420(void* self) {
    return *(int*)((char*)self + 0x04);
}

// FUNCTION: SpinTires.exe 0x00526430 @FUN_00526430@4 size=3
extern "C" int __fastcall FUN_00526430(void* self) {
    return *(int*)self;
}

// FUNCTION: SpinTires.exe 0x00526490 @FUN_00526490@4 size=4
extern "C" int __fastcall FUN_00526490(void* self) {
    return *(int*)((char*)self + 0x04);
}

// FUNCTION: SpinTires.exe 0x005264c0 @FUN_005264c0@4 size=4
extern "C" int __fastcall FUN_005264c0(void* self) {
    return *(int*)((char*)self + 0x04);
}

// FUNCTION: SpinTires.exe 0x005266b0 _FUN_005266b0 size=1
extern "C" void __cdecl FUN_005266b0(void) {
}

// FUNCTION: SpinTires.exe 0x00526700 _FUN_00526700 size=1
extern "C" void __cdecl FUN_00526700(void) {
}

// FUNCTION: SpinTires.exe 0x005269b0 _FUN_005269b0 size=1
extern "C" void __cdecl FUN_005269b0(void) {
}

// FUNCTION: SpinTires.exe 0x00526a20 _FUN_00526a20 size=1
extern "C" void __cdecl FUN_00526a20(void) {
}

// FUNCTION: SpinTires.exe 0x00526a30 _FUN_00526a30 size=1
extern "C" void __cdecl FUN_00526a30(void) {
}

// FUNCTION: SpinTires.exe 0x00526c90 _FUN_00526c90 size=6
// RELOC: 0x1 DIR32 _g_EJ_00C52880
extern "C" void* __cdecl FUN_00526c90(void) {
    return (void*)&g_EJ_00C52880;
}

// FUNCTION: SpinTires.exe 0x005275c0 _FUN_005275c0 size=1
extern "C" void __cdecl FUN_005275c0(void) {
}

// FUNCTION: SpinTires.exe 0x00527730 _FUN_00527730 size=1
extern "C" void __cdecl FUN_00527730(void) {
}

// FUNCTION: SpinTires.exe 0x005278e0 _FUN_005278e0 size=1
extern "C" void __cdecl FUN_005278e0(void) {
}

// FUNCTION: SpinTires.exe 0x005279c0 _FUN_005279c0 size=1
extern "C" void __cdecl FUN_005279c0(void) {
}

// FUNCTION: SpinTires.exe 0x00527c90 _FUN_00527c90 size=6
extern "C" int __cdecl FUN_00527c90(void) {
    return 0x01bacf91;
}

// FUNCTION: SpinTires.exe 0x00527d30 _FUN_00527d30 size=1
extern "C" void __cdecl FUN_00527d30(void) {
}

// FUNCTION: SpinTires.exe 0x005281c0 _FUN_005281c0 size=1
extern "C" void __cdecl FUN_005281c0(void) {
}

// FUNCTION: SpinTires.exe 0x00528520 _FUN_00528520 size=6
extern "C" int __cdecl FUN_00528520(void) {
    return 0x0aaaaaaa;
}

// FUNCTION: SpinTires.exe 0x00528610 _FUN_00528610 size=6
extern "C" int __cdecl FUN_00528610(void) {
    return 0x1fffffff;
}

// FUNCTION: SpinTires.exe 0x00528620 _FUN_00528620 size=1
extern "C" void __cdecl FUN_00528620(void) {
}

// FUNCTION: SpinTires.exe 0x00528900 _FUN_00528900 size=1
extern "C" void __cdecl FUN_00528900(void) {
}

// FUNCTION: SpinTires.exe 0x00528920 _FUN_00528920 size=1
extern "C" void __cdecl FUN_00528920(void) {
}

// FUNCTION: SpinTires.exe 0x00528b60 _FUN_00528b60 size=6
extern "C" int __cdecl FUN_00528b60(void) {
    return 0x01bacf91;
}

// FUNCTION: SpinTires.exe 0x00528be0 _FUN_00528be0 size=6
extern "C" int __cdecl FUN_00528be0(void) {
    return 0x0fffffff;
}

// FUNCTION: SpinTires.exe 0x00528bf0 _FUN_00528bf0 size=6
extern "C" int __cdecl FUN_00528bf0(void) {
    return 0x0aaaaaaa;
}

// FUNCTION: SpinTires.exe 0x00528c00 _FUN_00528c00 size=6
extern "C" int __cdecl FUN_00528c00(void) {
    return 0x1fffffff;
}

// FUNCTION: SpinTires.exe 0x00528c10 _FUN_00528c10 size=6
extern "C" int __cdecl FUN_00528c10(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00528f10 _FUN_00528f10 size=6
extern "C" int __cdecl FUN_00528f10(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00529260 _FUN_00529260 size=1
extern "C" void __cdecl FUN_00529260(void) {
}

// FUNCTION: SpinTires.exe 0x00529300 _FUN_00529300 size=1
extern "C" void __cdecl FUN_00529300(void) {
}

// FUNCTION: SpinTires.exe 0x005293b0 _FUN_005293b0 size=1
extern "C" void __cdecl FUN_005293b0(void) {
}

// FUNCTION: SpinTires.exe 0x00529440 _FUN_00529440 size=1
extern "C" void __cdecl FUN_00529440(void) {
}

// FUNCTION: SpinTires.exe 0x005294c0 _FUN_005294c0 size=1
extern "C" void __cdecl FUN_005294c0(void) {
}

// FUNCTION: SpinTires.exe 0x00529530 _FUN_00529530 size=1
extern "C" void __cdecl FUN_00529530(void) {
}

// FUNCTION: SpinTires.exe 0x00529540 _FUN_00529540 size=1
extern "C" void __cdecl FUN_00529540(void) {
}

// FUNCTION: SpinTires.exe 0x005295f0 _FUN_005295f0 size=1
extern "C" void __cdecl FUN_005295f0(void) {
}

// FUNCTION: SpinTires.exe 0x00529660 _FUN_00529660 size=1
extern "C" void __cdecl FUN_00529660(void) {
}

// FUNCTION: SpinTires.exe 0x00529670 _FUN_00529670 size=1
extern "C" void __cdecl FUN_00529670(void) {
}

// FUNCTION: SpinTires.exe 0x005296c0 _FUN_005296c0 size=1
extern "C" void __cdecl FUN_005296c0(void) {
}

// FUNCTION: SpinTires.exe 0x00529750 _FUN_00529750 size=1
extern "C" void __cdecl FUN_00529750(void) {
}

// FUNCTION: SpinTires.exe 0x005297d0 _FUN_005297d0 size=1
extern "C" void __cdecl FUN_005297d0(void) {
}

// FUNCTION: SpinTires.exe 0x005298f0 _FUN_005298f0 size=1
extern "C" void __cdecl FUN_005298f0(void) {
}

// FUNCTION: SpinTires.exe 0x00529950 _FUN_00529950 size=1
extern "C" void __cdecl FUN_00529950(void) {
}

// FUNCTION: SpinTires.exe 0x00529a50 _FUN_00529a50 size=1
extern "C" void __cdecl FUN_00529a50(void) {
}

// FUNCTION: SpinTires.exe 0x00529ac0 _FUN_00529ac0 size=1
extern "C" void __cdecl FUN_00529ac0(void) {
}

// FUNCTION: SpinTires.exe 0x00529b60 _FUN_00529b60 size=1
extern "C" void __cdecl FUN_00529b60(void) {
}

// FUNCTION: SpinTires.exe 0x00529b90 _FUN_00529b90 size=1
extern "C" void __cdecl FUN_00529b90(void) {
}

// FUNCTION: SpinTires.exe 0x00529bd0 _FUN_00529bd0 size=1
extern "C" void __cdecl FUN_00529bd0(void) {
}

// FUNCTION: SpinTires.exe 0x00529de0 _FUN_00529de0 size=1
extern "C" void __cdecl FUN_00529de0(void) {
}

// FUNCTION: SpinTires.exe 0x00529e10 _FUN_00529e10 size=1
extern "C" void __cdecl FUN_00529e10(void) {
}

// FUNCTION: SpinTires.exe 0x00529e50 _FUN_00529e50 size=1
extern "C" void __cdecl FUN_00529e50(void) {
}

// FUNCTION: SpinTires.exe 0x0052a090 _FUN_0052a090 size=1
extern "C" void __cdecl FUN_0052a090(void) {
}

// FUNCTION: SpinTires.exe 0x0052a280 _FUN_0052a280 size=6
extern "C" int __cdecl FUN_0052a280(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0052a400 _FUN_0052a400 size=1
extern "C" void __cdecl FUN_0052a400(void) {
}

// FUNCTION: SpinTires.exe 0x0052a490 _FUN_0052a490 size=1
extern "C" void __cdecl FUN_0052a490(void) {
}

// FUNCTION: SpinTires.exe 0x0052a5a0 _FUN_0052a5a0 size=1
extern "C" void __cdecl FUN_0052a5a0(void) {
}

// FUNCTION: SpinTires.exe 0x0052a610 _FUN_0052a610 size=1
extern "C" void __cdecl FUN_0052a610(void) {
}

// FUNCTION: SpinTires.exe 0x0052acf0 _FUN_0052acf0 size=1
extern "C" void __cdecl FUN_0052acf0(void) {
}

// FUNCTION: SpinTires.exe 0x0052ae90 _FUN_0052ae90 size=1
extern "C" void __cdecl FUN_0052ae90(void) {
}

// FUNCTION: SpinTires.exe 0x0052af40 _FUN_0052af40 size=6
extern "C" int __cdecl FUN_0052af40(void) {
    return 0x0aaaaaaa;
}

// FUNCTION: SpinTires.exe 0x0052afd0 _FUN_0052afd0 size=1
extern "C" void __cdecl FUN_0052afd0(void) {
}

// FUNCTION: SpinTires.exe 0x0052b4a0 _FUN_0052b4a0 size=6
extern "C" int __cdecl FUN_0052b4a0(void) {
    return 0x0aaaaaaa;
}

// FUNCTION: SpinTires.exe 0x0052b5c0 _FUN_0052b5c0 size=1
extern "C" void __cdecl FUN_0052b5c0(void) {
}

// FUNCTION: SpinTires.exe 0x0052b5e0 @FUN_0052b5e0@4 size=4
extern "C" int __fastcall FUN_0052b5e0(void* self) {
    return *(int*)((char*)self + 0x04);
}

// FUNCTION: SpinTires.exe 0x0052b640 @FUN_0052b640@4 size=3
extern "C" int __fastcall FUN_0052b640(void* self) {
    return *(int*)self;
}

// FUNCTION: SpinTires.exe 0x0052b6e0 _FUN_0052b6e0 size=1
extern "C" void __cdecl FUN_0052b6e0(void) {
}

// FUNCTION: SpinTires.exe 0x0052b760 _FUN_0052b760 size=1
extern "C" void __cdecl FUN_0052b760(void) {
}

// FUNCTION: SpinTires.exe 0x0052b8c0 _FUN_0052b8c0 size=1
extern "C" void __cdecl FUN_0052b8c0(void) {
}

// FUNCTION: SpinTires.exe 0x0052b930 _FUN_0052b930 size=1
extern "C" void __cdecl FUN_0052b930(void) {
}

// FUNCTION: SpinTires.exe 0x0052ba50 _FUN_0052ba50 size=1
extern "C" void __cdecl FUN_0052ba50(void) {
}

// FUNCTION: SpinTires.exe 0x0052bb90 _FUN_0052bb90 size=1
extern "C" void __cdecl FUN_0052bb90(void) {
}

// FUNCTION: SpinTires.exe 0x0052bba0 _FUN_0052bba0 size=1
extern "C" void __cdecl FUN_0052bba0(void) {
}

// FUNCTION: SpinTires.exe 0x0052bc80 _FUN_0052bc80 size=1
extern "C" void __cdecl FUN_0052bc80(void) {
}

// FUNCTION: SpinTires.exe 0x0052cd20 _FUN_0052cd20 size=1
extern "C" void __cdecl FUN_0052cd20(void) {
}

// FUNCTION: SpinTires.exe 0x0052cf90 _FUN_0052cf90 size=1
extern "C" void __cdecl FUN_0052cf90(void) {
}

// FUNCTION: SpinTires.exe 0x0052cfc0 _FUN_0052cfc0 size=1
extern "C" void __cdecl FUN_0052cfc0(void) {
}

// FUNCTION: SpinTires.exe 0x0052d2f0 _FUN_0052d2f0 size=1
extern "C" void __cdecl FUN_0052d2f0(void) {
}

// FUNCTION: SpinTires.exe 0x0052d310 _FUN_0052d310 size=1
extern "C" void __cdecl FUN_0052d310(void) {
}

// FUNCTION: SpinTires.exe 0x0052d430 _FUN_0052d430 size=1
extern "C" void __cdecl FUN_0052d430(void) {
}

// FUNCTION: SpinTires.exe 0x0052d6d0 _FUN_0052d6d0 size=1
extern "C" void __cdecl FUN_0052d6d0(void) {
}

// FUNCTION: SpinTires.exe 0x0052d880 _FUN_0052d880 size=1
extern "C" void __cdecl FUN_0052d880(void) {
}

// FUNCTION: SpinTires.exe 0x0052da10 _FUN_0052da10 size=1
extern "C" void __cdecl FUN_0052da10(void) {
}

// FUNCTION: SpinTires.exe 0x0052dba0 _FUN_0052dba0 size=1
extern "C" void __cdecl FUN_0052dba0(void) {
}

// FUNCTION: SpinTires.exe 0x0052dd30 _FUN_0052dd30 size=1
extern "C" void __cdecl FUN_0052dd30(void) {
}

// FUNCTION: SpinTires.exe 0x0052e210 _FUN_0052e210 size=6
extern "C" int __cdecl FUN_0052e210(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0052e220 _FUN_0052e220 size=1
extern "C" void __cdecl FUN_0052e220(void) {
}

// FUNCTION: SpinTires.exe 0x0052e4e0 _FUN_0052e4e0 size=1
extern "C" void __cdecl FUN_0052e4e0(void) {
}

// FUNCTION: SpinTires.exe 0x0052e530 _FUN_0052e530 size=6
extern "C" int __cdecl FUN_0052e530(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0052e7a0 _FUN_0052e7a0 size=1
extern "C" void __cdecl FUN_0052e7a0(void) {
}

// FUNCTION: SpinTires.exe 0x0052e7b0 _FUN_0052e7b0 size=1
extern "C" void __cdecl FUN_0052e7b0(void) {
}

// FUNCTION: SpinTires.exe 0x0052e7d0 _FUN_0052e7d0 size=6
extern "C" int __cdecl FUN_0052e7d0(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0052e7e0 _FUN_0052e7e0 size=1
extern "C" void __cdecl FUN_0052e7e0(void) {
}

// FUNCTION: SpinTires.exe 0x0052e8e0 _FUN_0052e8e0 size=6
extern "C" int __cdecl FUN_0052e8e0(void) {
    return 0x09249249;
}

// FUNCTION: SpinTires.exe 0x0052e8f0 _FUN_0052e8f0 size=1
extern "C" void __cdecl FUN_0052e8f0(void) {
}

// FUNCTION: SpinTires.exe 0x0052ec70 _FUN_0052ec70 size=6
extern "C" int __cdecl FUN_0052ec70(void) {
    return 0x07ffffff;
}

// FUNCTION: SpinTires.exe 0x0052ed00 _FUN_0052ed00 size=1
extern "C" void __cdecl FUN_0052ed00(void) {
}

// FUNCTION: SpinTires.exe 0x0052f040 _FUN_0052f040 size=6
extern "C" int __cdecl FUN_0052f040(void) {
    return 0x1fffffff;
}

// FUNCTION: SpinTires.exe 0x0052f0e0 _FUN_0052f0e0 size=1
extern "C" void __cdecl FUN_0052f0e0(void) {
}

// FUNCTION: SpinTires.exe 0x0052f410 _FUN_0052f410 size=6
extern "C" int __cdecl FUN_0052f410(void) {
    return 0x1fffffff;
}

// FUNCTION: SpinTires.exe 0x0052f4b0 _FUN_0052f4b0 size=1
extern "C" void __cdecl FUN_0052f4b0(void) {
}

// FUNCTION: SpinTires.exe 0x0052f7e0 _FUN_0052f7e0 size=6
extern "C" int __cdecl FUN_0052f7e0(void) {
    return 0x1fffffff;
}

// FUNCTION: SpinTires.exe 0x0052f880 _FUN_0052f880 size=1
extern "C" void __cdecl FUN_0052f880(void) {
}

// FUNCTION: SpinTires.exe 0x0052fd80 _FUN_0052fd80 size=1
extern "C" void __cdecl FUN_0052fd80(void) {
}

// FUNCTION: SpinTires.exe 0x00530320 _FUN_00530320 size=6
extern "C" int __cdecl FUN_00530320(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00530660 _FUN_00530660 size=6
extern "C" int __cdecl FUN_00530660(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00530730 _FUN_00530730 size=6
extern "C" int __cdecl FUN_00530730(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00530740 _FUN_00530740 size=6
extern "C" int __cdecl FUN_00530740(void) {
    return 0x09249249;
}

// FUNCTION: SpinTires.exe 0x005307d0 _FUN_005307d0 size=6
extern "C" int __cdecl FUN_005307d0(void) {
    return 0x07ffffff;
}

// FUNCTION: SpinTires.exe 0x00530850 _FUN_00530850 size=6
extern "C" int __cdecl FUN_00530850(void) {
    return 0x1fffffff;
}

// FUNCTION: SpinTires.exe 0x005308d0 _FUN_005308d0 size=6
extern "C" int __cdecl FUN_005308d0(void) {
    return 0x1fffffff;
}

// FUNCTION: SpinTires.exe 0x00530950 _FUN_00530950 size=6
extern "C" int __cdecl FUN_00530950(void) {
    return 0x1fffffff;
}

// FUNCTION: SpinTires.exe 0x00530960 _FUN_00530960 size=6
extern "C" int __cdecl FUN_00530960(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005315b0 _FUN_005315b0 size=1
extern "C" void __cdecl FUN_005315b0(void) {
}

// FUNCTION: SpinTires.exe 0x00531640 _FUN_00531640 size=1
extern "C" void __cdecl FUN_00531640(void) {
}

// FUNCTION: SpinTires.exe 0x005316b0 _FUN_005316b0 size=1
extern "C" void __cdecl FUN_005316b0(void) {
}

// FUNCTION: SpinTires.exe 0x005316c0 _FUN_005316c0 size=1
extern "C" void __cdecl FUN_005316c0(void) {
}

// FUNCTION: SpinTires.exe 0x005316d0 _FUN_005316d0 size=1
extern "C" void __cdecl FUN_005316d0(void) {
}

// FUNCTION: SpinTires.exe 0x005316e0 _FUN_005316e0 size=1
extern "C" void __cdecl FUN_005316e0(void) {
}

// FUNCTION: SpinTires.exe 0x005316f0 _FUN_005316f0 size=1
extern "C" void __cdecl FUN_005316f0(void) {
}

// FUNCTION: SpinTires.exe 0x005317f0 _FUN_005317f0 size=1
extern "C" void __cdecl FUN_005317f0(void) {
}

// FUNCTION: SpinTires.exe 0x005318a0 _FUN_005318a0 size=1
extern "C" void __cdecl FUN_005318a0(void) {
}

// FUNCTION: SpinTires.exe 0x00531950 _FUN_00531950 size=1
extern "C" void __cdecl FUN_00531950(void) {
}

// FUNCTION: SpinTires.exe 0x005319e0 _FUN_005319e0 size=1
extern "C" void __cdecl FUN_005319e0(void) {
}

// FUNCTION: SpinTires.exe 0x00531a90 _FUN_00531a90 size=1
extern "C" void __cdecl FUN_00531a90(void) {
}

// FUNCTION: SpinTires.exe 0x00531b20 _FUN_00531b20 size=1
extern "C" void __cdecl FUN_00531b20(void) {
}

// FUNCTION: SpinTires.exe 0x00531bd0 _FUN_00531bd0 size=1
extern "C" void __cdecl FUN_00531bd0(void) {
}

// FUNCTION: SpinTires.exe 0x00531c60 _FUN_00531c60 size=1
extern "C" void __cdecl FUN_00531c60(void) {
}

// FUNCTION: SpinTires.exe 0x00531d10 _FUN_00531d10 size=1
extern "C" void __cdecl FUN_00531d10(void) {
}

// FUNCTION: SpinTires.exe 0x00531dc0 _FUN_00531dc0 size=1
extern "C" void __cdecl FUN_00531dc0(void) {
}

// FUNCTION: SpinTires.exe 0x00531dd0 _FUN_00531dd0 size=1
extern "C" void __cdecl FUN_00531dd0(void) {
}

// FUNCTION: SpinTires.exe 0x00531de0 _FUN_00531de0 size=1
extern "C" void __cdecl FUN_00531de0(void) {
}

// FUNCTION: SpinTires.exe 0x00531ec0 _FUN_00531ec0 size=1
extern "C" void __cdecl FUN_00531ec0(void) {
}

// FUNCTION: SpinTires.exe 0x00531f40 _FUN_00531f40 size=1
extern "C" void __cdecl FUN_00531f40(void) {
}

// FUNCTION: SpinTires.exe 0x005329a0 _FUN_005329a0 size=1
extern "C" void __cdecl FUN_005329a0(void) {
}

// FUNCTION: SpinTires.exe 0x00532a50 _FUN_00532a50 size=1
extern "C" void __cdecl FUN_00532a50(void) {
}

// FUNCTION: SpinTires.exe 0x00532ac0 _FUN_00532ac0 size=1
extern "C" void __cdecl FUN_00532ac0(void) {
}

// FUNCTION: SpinTires.exe 0x00532b20 _FUN_00532b20 size=1
extern "C" void __cdecl FUN_00532b20(void) {
}

// FUNCTION: SpinTires.exe 0x00532b30 _FUN_00532b30 size=1
extern "C" void __cdecl FUN_00532b30(void) {
}

// FUNCTION: SpinTires.exe 0x00532be0 _FUN_00532be0 size=1
extern "C" void __cdecl FUN_00532be0(void) {
}

// FUNCTION: SpinTires.exe 0x00532c40 _FUN_00532c40 size=1
extern "C" void __cdecl FUN_00532c40(void) {
}

// FUNCTION: SpinTires.exe 0x00532d00 _FUN_00532d00 size=1
extern "C" void __cdecl FUN_00532d00(void) {
}

// FUNCTION: SpinTires.exe 0x00532d50 _FUN_00532d50 size=1
extern "C" void __cdecl FUN_00532d50(void) {
}

// FUNCTION: SpinTires.exe 0x00532e10 _FUN_00532e10 size=1
extern "C" void __cdecl FUN_00532e10(void) {
}

// FUNCTION: SpinTires.exe 0x00532e60 _FUN_00532e60 size=1
extern "C" void __cdecl FUN_00532e60(void) {
}

// FUNCTION: SpinTires.exe 0x00532f20 _FUN_00532f20 size=1
extern "C" void __cdecl FUN_00532f20(void) {
}

// FUNCTION: SpinTires.exe 0x00532f70 _FUN_00532f70 size=1
extern "C" void __cdecl FUN_00532f70(void) {
}

// FUNCTION: SpinTires.exe 0x00533080 _FUN_00533080 size=1
extern "C" void __cdecl FUN_00533080(void) {
}

// FUNCTION: SpinTires.exe 0x00533270 _FUN_00533270 size=1
extern "C" void __cdecl FUN_00533270(void) {
}

// FUNCTION: SpinTires.exe 0x005332a0 _FUN_005332a0 size=1
extern "C" void __cdecl FUN_005332a0(void) {
}

// FUNCTION: SpinTires.exe 0x005332c0 _FUN_005332c0 size=1
extern "C" void __cdecl FUN_005332c0(void) {
}

// FUNCTION: SpinTires.exe 0x005332e0 _FUN_005332e0 size=1
extern "C" void __cdecl FUN_005332e0(void) {
}

// FUNCTION: SpinTires.exe 0x00533300 _FUN_00533300 size=1
extern "C" void __cdecl FUN_00533300(void) {
}

// FUNCTION: SpinTires.exe 0x00533880 _FUN_00533880 size=1
extern "C" void __cdecl FUN_00533880(void) {
}

// FUNCTION: SpinTires.exe 0x00533960 _FUN_00533960 size=1
extern "C" void __cdecl FUN_00533960(void) {
}

// FUNCTION: SpinTires.exe 0x00533990 _FUN_00533990 size=1
extern "C" void __cdecl FUN_00533990(void) {
}

// FUNCTION: SpinTires.exe 0x005339b0 _FUN_005339b0 size=1
extern "C" void __cdecl FUN_005339b0(void) {
}

// FUNCTION: SpinTires.exe 0x005339d0 _FUN_005339d0 size=1
extern "C" void __cdecl FUN_005339d0(void) {
}

// FUNCTION: SpinTires.exe 0x005339f0 _FUN_005339f0 size=1
extern "C" void __cdecl FUN_005339f0(void) {
}

// FUNCTION: SpinTires.exe 0x00533c30 _FUN_00533c30 size=1
extern "C" void __cdecl FUN_00533c30(void) {
}

// FUNCTION: SpinTires.exe 0x00533e20 _FUN_00533e20 size=1
extern "C" void __cdecl FUN_00533e20(void) {
}

// FUNCTION: SpinTires.exe 0x00533fa0 @FUN_00533fa0@4 size=3
extern "C" int __fastcall FUN_00533fa0(void* self) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00533fb0 @FUN_00533fb0@4 size=3
extern "C" int __fastcall FUN_00533fb0(void* self) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00534240 _FUN_00534240 size=1
extern "C" void __cdecl FUN_00534240(void) {
}

// FUNCTION: SpinTires.exe 0x00536120 _FUN_00536120 size=1
extern "C" void __cdecl FUN_00536120(void) {
}

// FUNCTION: SpinTires.exe 0x005365f0 _FUN_005365f0 size=1
extern "C" void __cdecl FUN_005365f0(void) {
}

// FUNCTION: SpinTires.exe 0x00536650 _FUN_00536650 size=1
extern "C" void __cdecl FUN_00536650(void) {
}

// FUNCTION: SpinTires.exe 0x00536b20 _FUN_00536b20 size=1
extern "C" void __cdecl FUN_00536b20(void) {
}

// FUNCTION: SpinTires.exe 0x00536f00 _FUN_00536f00 size=1
extern "C" void __cdecl FUN_00536f00(void) {
}

// FUNCTION: SpinTires.exe 0x005374c0 _FUN_005374c0 size=1
extern "C" void __cdecl FUN_005374c0(void) {
}

// FUNCTION: SpinTires.exe 0x005376a0 _FUN_005376a0 size=1
extern "C" void __cdecl FUN_005376a0(void) {
}

// FUNCTION: SpinTires.exe 0x00537860 _FUN_00537860 size=1
extern "C" void __cdecl FUN_00537860(void) {
}

// FUNCTION: SpinTires.exe 0x00537c40 _FUN_00537c40 size=1
extern "C" void __cdecl FUN_00537c40(void) {
}

// FUNCTION: SpinTires.exe 0x00538250 _FUN_00538250 size=1
extern "C" void __cdecl FUN_00538250(void) {
}

// FUNCTION: SpinTires.exe 0x00538260 _FUN_00538260 size=1
extern "C" void __cdecl FUN_00538260(void) {
}

// FUNCTION: SpinTires.exe 0x005386e0 _FUN_005386e0 size=1
extern "C" void __cdecl FUN_005386e0(void) {
}

// FUNCTION: SpinTires.exe 0x005386f0 _FUN_005386f0 size=1
extern "C" void __cdecl FUN_005386f0(void) {
}

// FUNCTION: SpinTires.exe 0x00538710 _FUN_00538710 size=1
extern "C" void __cdecl FUN_00538710(void) {
}

// FUNCTION: SpinTires.exe 0x00538be0 _FUN_00538be0 size=1
extern "C" void __cdecl FUN_00538be0(void) {
}

// FUNCTION: SpinTires.exe 0x00538c10 _FUN_00538c10 size=1
extern "C" void __cdecl FUN_00538c10(void) {
}

// FUNCTION: SpinTires.exe 0x00539140 _FUN_00539140 size=1
extern "C" void __cdecl FUN_00539140(void) {
}

// FUNCTION: SpinTires.exe 0x00539160 _FUN_00539160 size=1
extern "C" void __cdecl FUN_00539160(void) {
}

// FUNCTION: SpinTires.exe 0x00539610 _FUN_00539610 size=1
extern "C" void __cdecl FUN_00539610(void) {
}

// FUNCTION: SpinTires.exe 0x00539630 _FUN_00539630 size=1
extern "C" void __cdecl FUN_00539630(void) {
}

// FUNCTION: SpinTires.exe 0x00539660 _FUN_00539660 size=6
extern "C" int __cdecl FUN_00539660(void) {
    return 0x07ffffff;
}

// FUNCTION: SpinTires.exe 0x00539b30 _FUN_00539b30 size=6
extern "C" int __cdecl FUN_00539b30(void) {
    return 0x1fffffff;
}

// FUNCTION: SpinTires.exe 0x00539b40 _FUN_00539b40 size=1
extern "C" void __cdecl FUN_00539b40(void) {
}

// FUNCTION: SpinTires.exe 0x0053a0f0 _FUN_0053a0f0 size=6
extern "C" int __cdecl FUN_0053a0f0(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0053a100 _FUN_0053a100 size=1
extern "C" void __cdecl FUN_0053a100(void) {
}

// FUNCTION: SpinTires.exe 0x0053a4c0 _FUN_0053a4c0 size=6
extern "C" int __cdecl FUN_0053a4c0(void) {
    return 0x07ffffff;
}

// FUNCTION: SpinTires.exe 0x0053a5d0 _FUN_0053a5d0 size=6
extern "C" int __cdecl FUN_0053a5d0(void) {
    return 0x06666666;
}

// FUNCTION: SpinTires.exe 0x0053a6f0 _FUN_0053a6f0 size=6
extern "C" int __cdecl FUN_0053a6f0(void) {
    return 0x071c71c7;
}

// FUNCTION: SpinTires.exe 0x0053aca0 _FUN_0053aca0 size=6
extern "C" int __cdecl FUN_0053aca0(void) {
    return 0x03333333;
}

// FUNCTION: SpinTires.exe 0x0053b1e0 _FUN_0053b1e0 size=6
extern "C" int __cdecl FUN_0053b1e0(void) {
    return 0x07ffffff;
}

// FUNCTION: SpinTires.exe 0x0053b1f0 _FUN_0053b1f0 size=6
extern "C" int __cdecl FUN_0053b1f0(void) {
    return 0x1fffffff;
}

// FUNCTION: SpinTires.exe 0x0053b570 _FUN_0053b570 size=6
extern "C" int __cdecl FUN_0053b570(void) {
    return 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0053b7a0 _FUN_0053b7a0 size=6
extern "C" int __cdecl FUN_0053b7a0(void) {
    return 0x07ffffff;
}

// FUNCTION: SpinTires.exe 0x0053b7f0 _FUN_0053b7f0 size=6
extern "C" int __cdecl FUN_0053b7f0(void) {
    return 0x06666666;
}

// FUNCTION: SpinTires.exe 0x0053b880 _FUN_0053b880 size=6
extern "C" int __cdecl FUN_0053b880(void) {
    return 0x071c71c7;
}

// FUNCTION: SpinTires.exe 0x0053b8b0 _FUN_0053b8b0 size=6
extern "C" int __cdecl FUN_0053b8b0(void) {
    return 0x06666666;
}

// FUNCTION: SpinTires.exe 0x0053b940 _FUN_0053b940 size=6
extern "C" int __cdecl FUN_0053b940(void) {
    return 0x03333333;
}

// FUNCTION: SpinTires.exe 0x0053beb0 _FUN_0053beb0 size=1
extern "C" void __cdecl FUN_0053beb0(void) {
}

// FUNCTION: SpinTires.exe 0x0053bec0 _FUN_0053bec0 size=1
extern "C" void __cdecl FUN_0053bec0(void) {
}

// FUNCTION: SpinTires.exe 0x0053bee0 _FUN_0053bee0 size=1
extern "C" void __cdecl FUN_0053bee0(void) {
}

// FUNCTION: SpinTires.exe 0x0053bf90 _FUN_0053bf90 size=1
extern "C" void __cdecl FUN_0053bf90(void) {
}

// FUNCTION: SpinTires.exe 0x0053c0a0 _FUN_0053c0a0 size=1
extern "C" void __cdecl FUN_0053c0a0(void) {
}

// FUNCTION: SpinTires.exe 0x0053c100 _FUN_0053c100 size=1
extern "C" void __cdecl FUN_0053c100(void) {
}

// FUNCTION: SpinTires.exe 0x0053c1b0 _FUN_0053c1b0 size=1
extern "C" void __cdecl FUN_0053c1b0(void) {
}

// FUNCTION: SpinTires.exe 0x0053c220 _FUN_0053c220 size=1
extern "C" void __cdecl FUN_0053c220(void) {
}

// FUNCTION: SpinTires.exe 0x0053c290 _FUN_0053c290 size=1
extern "C" void __cdecl FUN_0053c290(void) {
}

// FUNCTION: SpinTires.exe 0x0053c2a0 _FUN_0053c2a0 size=1
extern "C" void __cdecl FUN_0053c2a0(void) {
}

// FUNCTION: SpinTires.exe 0x0053c2b0 _FUN_0053c2b0 size=1
extern "C" void __cdecl FUN_0053c2b0(void) {
}

// FUNCTION: SpinTires.exe 0x0053c320 _FUN_0053c320 size=1
extern "C" void __cdecl FUN_0053c320(void) {
}

// FUNCTION: SpinTires.exe 0x0053c3c0 _FUN_0053c3c0 size=1
extern "C" void __cdecl FUN_0053c3c0(void) {
}

// FUNCTION: SpinTires.exe 0x0053c440 _FUN_0053c440 size=1
extern "C" void __cdecl FUN_0053c440(void) {
}

// FUNCTION: SpinTires.exe 0x0053c4b0 _FUN_0053c4b0 size=1
extern "C" void __cdecl FUN_0053c4b0(void) {
}

// FUNCTION: SpinTires.exe 0x0053c530 _FUN_0053c530 size=1
extern "C" void __cdecl FUN_0053c530(void) {
}

// FUNCTION: SpinTires.exe 0x0053c540 _FUN_0053c540 size=1
extern "C" void __cdecl FUN_0053c540(void) {
}

// FUNCTION: SpinTires.exe 0x0053c550 _FUN_0053c550 size=1
extern "C" void __cdecl FUN_0053c550(void) {
}

// FUNCTION: SpinTires.exe 0x0053c560 _FUN_0053c560 size=1
extern "C" void __cdecl FUN_0053c560(void) {
}

// FUNCTION: SpinTires.exe 0x0053cf80 _FUN_0053cf80 size=1
extern "C" void __cdecl FUN_0053cf80(void) {
}

// FUNCTION: SpinTires.exe 0x0053cfe0 _FUN_0053cfe0 size=1
extern "C" void __cdecl FUN_0053cfe0(void) {
}

// FUNCTION: SpinTires.exe 0x0053d110 _FUN_0053d110 size=1
extern "C" void __cdecl FUN_0053d110(void) {
}

// FUNCTION: SpinTires.exe 0x0053d180 _FUN_0053d180 size=1
extern "C" void __cdecl FUN_0053d180(void) {
}

// FUNCTION: SpinTires.exe 0x0053d1f0 _FUN_0053d1f0 size=1
extern "C" void __cdecl FUN_0053d1f0(void) {
}

// FUNCTION: SpinTires.exe 0x0053d440 _FUN_0053d440 size=1
extern "C" void __cdecl FUN_0053d440(void) {
}

// FUNCTION: SpinTires.exe 0x0053d700 _FUN_0053d700 size=1
extern "C" void __cdecl FUN_0053d700(void) {
}

// FUNCTION: SpinTires.exe 0x0053d880 _FUN_0053d880 size=1
extern "C" void __cdecl FUN_0053d880(void) {
}

// FUNCTION: SpinTires.exe 0x0053dbf0 _FUN_0053dbf0 size=1
extern "C" void __cdecl FUN_0053dbf0(void) {
}

// FUNCTION: SpinTires.exe 0x0053dca0 _FUN_0053dca0 size=1
extern "C" void __cdecl FUN_0053dca0(void) {
}

// FUNCTION: SpinTires.exe 0x0053df80 _FUN_0053df80 size=1
extern "C" void __cdecl FUN_0053df80(void) {
}

// FUNCTION: SpinTires.exe 0x0053df90 @FUN_0053df90@4 size=4
extern "C" int __fastcall FUN_0053df90(void* self) {
    return *(int*)((char*)self + 0x24);
}

// FUNCTION: SpinTires.exe 0x0053e510 _FUN_0053e510 size=1
extern "C" void __cdecl FUN_0053e510(void) {
}

// FUNCTION: SpinTires.exe 0x0053e6d0 _FUN_0053e6d0 size=1
extern "C" void __cdecl FUN_0053e6d0(void) {
}

// FUNCTION: SpinTires.exe 0x0053e6e0 _FUN_0053e6e0 size=1
extern "C" void __cdecl FUN_0053e6e0(void) {
}

// FUNCTION: SpinTires.exe 0x0053f9e0 _FUN_0053f9e0 size=1
extern "C" void __cdecl FUN_0053f9e0(void) {
}

// FUNCTION: SpinTires.exe 0x0053fc40 _FUN_0053fc40 size=1
extern "C" void __cdecl FUN_0053fc40(void) {
}

// FUNCTION: SpinTires.exe 0x0053fe50 _FUN_0053fe50 size=1
extern "C" void __cdecl FUN_0053fe50(void) {
}

// FUNCTION: SpinTires.exe 0x00526080 @FUN_00526080@4 size=3
extern "C" void* __fastcall FUN_00526080(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x005260b0 @FUN_005260b0@4 size=3
extern "C" void* __fastcall FUN_005260b0(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x005260d0 @FUN_005260d0@4 size=3
extern "C" void* __fastcall FUN_005260d0(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x005260f0 @FUN_005260f0@4 size=3
extern "C" void* __fastcall FUN_005260f0(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x00525360 @FUN_00525360@4 size=7
extern "C" int __fastcall FUN_00525360(void* self) {
    return *(int*)((char*)self + 0x80);
}

// FUNCTION: SpinTires.exe 0x00525610 @FUN_00525610@4 size=7
extern "C" int __fastcall FUN_00525610(void* self) {
    return *(int*)((char*)self + 0xBC);
}

// FUNCTION: SpinTires.exe 0x0052a6a0 @FUN_0052a6a0@4 size=5
extern "C" unsigned int __fastcall FUN_0052a6a0(void* self) {
    return *(unsigned char*)((char*)self + 0x08);
}

// ---------------------------------------------------------------------------
// Second-pass coverage: standard-ABI template/ICF families.
// ---------------------------------------------------------------------------

#include <string>

// FUNCTION: SpinTires.exe 0x005243e0 @FUN_005243e0@4 size=7
extern "C" unsigned char __fastcall FUN_005243e0(unsigned int v) {
    return static_cast<unsigned char>(v >> 24);
}

// FUNCTION: SpinTires.exe 0x00524dc0 _FUN_00524dc0@4 size=3
extern "C" void __stdcall FUN_00524dc0(int) {
}

struct ExeJStrTag0 {};
template <class T>
struct ExeJStrT {
    std::string m_s;
    ~ExeJStrT();
};
template <class T>
ExeJStrT<T>::~ExeJStrT() {}
template struct ExeJStrT<ExeJStrTag0>;
DECOMP_SIZE_ASSERT(ExeJStrT<ExeJStrTag0>, 0x1c);

// FUNCTION: SpinTires.exe 0x005347c0 ??1?$ExeJStrT@UExeJStrTag0@@@@QAE@XZ size=6

struct ExeJStrDerived {
    u8 m_pad[0x0C];
    ExeJStrT<ExeJStrTag0> m_base;
    ~ExeJStrDerived();
};
ExeJStrDerived::~ExeJStrDerived() {}
DECOMP_OFFSET_ASSERT(ExeJStrDerived, m_base, 0x0C);

// FUNCTION: SpinTires.exe 0x00536610 ??1ExeJStrDerived@@QAE@XZ size=9

struct ExeJDispatchInner;
struct ExeJDispatch {
    ExeJDispatchInner* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
};
struct ExeJDispatchInner {
    void* m_pad[4];
    void (__thiscall* m_fn)(ExeJDispatch*, int, int);
};
DECOMP_OFFSET_ASSERT(ExeJDispatchInner, m_fn, 0x10);

void ExeJDispatch::Dispatch(int a, int b) {
    void (__thiscall* fn)(ExeJDispatch*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}
DECOMP_SIZE_ASSERT(ExeJDispatch, 0x0C);

// FUNCTION: SpinTires.exe 0x00526890 ?Dispatch@ExeJDispatch@@QAEXHH@Z size=19

// ---------------------------------------------------------------------------
// TLS-allocator wrapper family (0x00524f30..0x00525b10).
// ---------------------------------------------------------------------------

extern "C" unsigned long g_EJ_00CBA834;   // SpinTires.exe 0x00cba834 (TLS index)

struct ExeJBlock { u32 m_0; u16 m_size; };
DECOMP_OFFSET_ASSERT(ExeJBlock, m_size, 0x04);

struct ExeJAllocVtbl {
    u8 m_pad[4];
    void* (__stdcall* m_alloc)(u32 size);
    void (__stdcall* m_free)(void* p, u32 size);
};
struct ExeJAllocCtx { ExeJAllocVtbl* m_vtbl; };
struct ExeJTls { u8 m_pad[0x2C]; ExeJAllocCtx* m_alloc; };
DECOMP_OFFSET_ASSERT(ExeJTls, m_alloc, 0x2C);
DECOMP_OFFSET_ASSERT(ExeJAllocVtbl, m_alloc, 0x04);
DECOMP_OFFSET_ASSERT(ExeJAllocVtbl, m_free, 0x08);

static inline void* ExeJAllocCall(ExeJAllocCtx* ctx, u32 size) {
    ExeJAllocVtbl* v = ctx->m_vtbl;
    return v->m_alloc(size);
}

static inline ExeJAllocVtbl* ExeJAlloc() {
    ExeJTls* tls = (ExeJTls*)TlsGetValue(g_EJ_00CBA834);
    return tls->m_alloc->m_vtbl;
}

// FUNCTION: SpinTires.exe 0x00524f30 _FUN_00524f30 size=28
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00524f30() {
    ExeJAlloc()->m_alloc(0x290);
}

// FUNCTION: SpinTires.exe 0x00524f80 _FUN_00524f80 size=37
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00524f80() {
    ExeJBlock* p = (ExeJBlock*)ExeJAllocCall(((ExeJTls*)TlsGetValue(g_EJ_00CBA834))->m_alloc, 0x268);
    p->m_size = 0x268;
}

// FUNCTION: SpinTires.exe 0x00525170 _FUN_00525170 size=36
// RELOC: 0xa DIR32 _g_EJ_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00525170(void* p) {
    if (p) {
        ExeJAlloc()->m_free(p, 4);
    }
}

// FUNCTION: SpinTires.exe 0x00524fb0 _FUN_00524fb0 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00524fb0(ExeJBlock* p) {
    ExeJAllocVtbl* v = ExeJAlloc();
    u16 sz = p->m_size;
    v->m_free(p, sz);
}

// FUNCTION: SpinTires.exe 0x00525300 _FUN_00525300 size=34
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00525300(u32 sz) {
    ExeJBlock* q = (ExeJBlock*)ExeJAllocCall(((ExeJTls*)TlsGetValue(g_EJ_00CBA834))->m_alloc, sz);
    q->m_size = (u16)sz;
}

// ICF copies of the std::string destructor tail-jump family.
struct ExeJStrTag1 {};
struct ExeJStrTag2 {};
struct ExeJStrTag3 {};
struct ExeJStrTag4 {};
struct ExeJStrTag5 {};
struct ExeJStrTag6 {};
struct ExeJStrTag7 {};
template struct ExeJStrT<ExeJStrTag1>;
template struct ExeJStrT<ExeJStrTag2>;
template struct ExeJStrT<ExeJStrTag3>;
template struct ExeJStrT<ExeJStrTag4>;
template struct ExeJStrT<ExeJStrTag5>;
template struct ExeJStrT<ExeJStrTag6>;
template struct ExeJStrT<ExeJStrTag7>;

// FUNCTION: SpinTires.exe 0x00535e50 ??1?$ExeJStrT@UExeJStrTag1@@@@QAE@XZ size=6
// FUNCTION: SpinTires.exe 0x00535e70 ??1?$ExeJStrT@UExeJStrTag2@@@@QAE@XZ size=6
// FUNCTION: SpinTires.exe 0x00535e90 ??1?$ExeJStrT@UExeJStrTag3@@@@QAE@XZ size=6
// FUNCTION: SpinTires.exe 0x00535ff0 ??1?$ExeJStrT@UExeJStrTag4@@@@QAE@XZ size=6
// FUNCTION: SpinTires.exe 0x0053d420 ??1?$ExeJStrT@UExeJStrTag5@@@@QAE@XZ size=6
// FUNCTION: SpinTires.exe 0x0053d860 ??1?$ExeJStrT@UExeJStrTag6@@@@QAE@XZ size=6
// FUNCTION: SpinTires.exe 0x0053e700 ??1?$ExeJStrT@UExeJStrTag7@@@@QAE@XZ size=6

template <class T>
struct ExeJStrDerivedT {
    u8 m_pad[0x0C];
    ExeJStrT<T> m_base;
    ~ExeJStrDerivedT();
};
template <class T>
ExeJStrDerivedT<T>::~ExeJStrDerivedT() {}
DECOMP_OFFSET_ASSERT(ExeJStrDerivedT<ExeJStrTag1>, m_base, 0x0C);

template struct ExeJStrDerivedT<ExeJStrTag1>;
template struct ExeJStrDerivedT<ExeJStrTag2>;
template struct ExeJStrDerivedT<ExeJStrTag3>;
template struct ExeJStrDerivedT<ExeJStrTag4>;
template struct ExeJStrDerivedT<ExeJStrTag5>;
template struct ExeJStrDerivedT<ExeJStrTag6>;
template struct ExeJStrDerivedT<ExeJStrTag7>;

// FUNCTION: SpinTires.exe 0x00536b40 ??1?$ExeJStrDerivedT@UExeJStrTag1@@@@QAE@XZ size=9
// FUNCTION: SpinTires.exe 0x00538c00 ??1?$ExeJStrDerivedT@UExeJStrTag2@@@@QAE@XZ size=9
// FUNCTION: SpinTires.exe 0x0053be50 ??1?$ExeJStrDerivedT@UExeJStrTag3@@@@QAE@XZ size=9
// FUNCTION: SpinTires.exe 0x0053bed0 ??1?$ExeJStrDerivedT@UExeJStrTag4@@@@QAE@XZ size=9
// FUNCTION: SpinTires.exe 0x0053c5b0 ??1?$ExeJStrDerivedT@UExeJStrTag5@@@@QAE@XZ size=9
// FUNCTION: SpinTires.exe 0x0053c5c0 ??1?$ExeJStrDerivedT@UExeJStrTag6@@@@QAE@XZ size=9
// FUNCTION: SpinTires.exe 0x0053c5d0 ??1?$ExeJStrDerivedT@UExeJStrTag7@@@@QAE@XZ size=9

struct ExeJStrDerived8 {
    u8 m_pad[8];
    ExeJStrT<ExeJStrTag0> m_base;
    ~ExeJStrDerived8();
};
ExeJStrDerived8::~ExeJStrDerived8() {}
DECOMP_OFFSET_ASSERT(ExeJStrDerived8, m_base, 8);

// FUNCTION: SpinTires.exe 0x005347b0 ??1ExeJStrDerived8@@QAE@XZ size=9

// ICF copies of the stdcall no-op (ret 4).
// FUNCTION: SpinTires.exe 0x00524de0 _FUN_00524de0@4 size=3
extern "C" void __stdcall FUN_00524de0(int) {
}

// FUNCTION: SpinTires.exe 0x00524e10 _FUN_00524e10@4 size=3
extern "C" void __stdcall FUN_00524e10(int) {
}

// FUNCTION: SpinTires.exe 0x00524e40 _FUN_00524e40@4 size=3
extern "C" void __stdcall FUN_00524e40(int) {
}

// FUNCTION: SpinTires.exe 0x00525050 _FUN_00525050@4 size=3
extern "C" void __stdcall FUN_00525050(int) {
}

// FUNCTION: SpinTires.exe 0x005251b0 _FUN_005251b0@4 size=3
extern "C" void __stdcall FUN_005251b0(int) {
}

// FUNCTION: SpinTires.exe 0x005251c0 _FUN_005251c0@4 size=3
extern "C" void __stdcall FUN_005251c0(int) {
}

// FUNCTION: SpinTires.exe 0x005251d0 _FUN_005251d0@4 size=3
extern "C" void __stdcall FUN_005251d0(int) {
}

// FUNCTION: SpinTires.exe 0x005251e0 _FUN_005251e0@4 size=3
extern "C" void __stdcall FUN_005251e0(int) {
}

// FUNCTION: SpinTires.exe 0x005251f0 _FUN_005251f0@4 size=3
extern "C" void __stdcall FUN_005251f0(int) {
}

// FUNCTION: SpinTires.exe 0x00525200 _FUN_00525200@4 size=3
extern "C" void __stdcall FUN_00525200(int) {
}


// ICF copies of the tail-call dispatcher.
template <class T> struct ExeJDispatchT;
template <class T>
struct ExeJDispatchInnerT {
    void* m_pad[4];
    void (__thiscall* m_fn)(ExeJDispatchT<T>*, int, int);
};
template <class T>
struct ExeJDispatchT {
    ExeJDispatchInnerT<T>* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
};
template <class T>
void ExeJDispatchT<T>::Dispatch(int a, int b) {
    void (__thiscall* fn)(ExeJDispatchT<T>*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}
template struct ExeJDispatchT<ExeJStrTag1>;
template struct ExeJDispatchT<ExeJStrTag2>;
DECOMP_OFFSET_ASSERT(ExeJDispatchInnerT<ExeJStrTag1>, m_fn, 0x10);
DECOMP_SIZE_ASSERT(ExeJDispatchT<ExeJStrTag1>, 0x0C);

// FUNCTION: SpinTires.exe 0x00526960 ?Dispatch@?$ExeJDispatchT@UExeJStrTag1@@@@QAEXHH@Z size=19
// FUNCTION: SpinTires.exe 0x0052ba70 ?Dispatch@?$ExeJDispatchT@UExeJStrTag2@@@@QAEXHH@Z size=19

// ICF copies of the guarded TLS allocator free.
template <int N>
static inline void ExeJFreeIf(void* p) {
    if (p) {
        ExeJAlloc()->m_free(p, N);
    }
}

// FUNCTION: SpinTires.exe 0x00525850 _FUN_00525850 size=36
// RELOC: 0xa DIR32 _g_EJ_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00525850(void* p) {
    ExeJFreeIf<0x70>(p);
}

// FUNCTION: SpinTires.exe 0x00526ab0 _FUN_00526ab0 size=36
// RELOC: 0xa DIR32 _g_EJ_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00526ab0(void* p) {
    ExeJFreeIf<0x0C>(p);
}

// ---------------------------------------------------------------------------
// stdcall(4) / thiscall(4) constructors installing a vtable and optionally
// registering with the TLS allocator.
// ---------------------------------------------------------------------------

extern "C" s32 g_EJ_00BFDBF0;
extern "C" s32 g_EJ_00BF634C;

struct ExeJObjF {
    s32 m_vtbl;
    ExeJObjF(bool b);
};
DECOMP_OFFSET_ASSERT(ExeJObjF, m_vtbl, 0);

// FUNCTION: SpinTires.exe 0x00525210 ??0ExeJObjF@@QAE@_N@Z size=47
// RELOC: 0xa DIR32 _g_EJ_00BFDBF0
// RELOC: 0x11 DIR32 _g_EJ_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
ExeJObjF::ExeJObjF(bool b) {
    m_vtbl = (s32)&g_EJ_00BFDBF0;
    if (b & 1) {
        ExeJAlloc()->m_free(this, 4);
    }
}

template <class Tag, int Size>
struct ExeJObjF1 {
    s32 m_vtbl;
    ExeJObjF1(bool b);
};
template <class Tag, int Size>
ExeJObjF1<Tag, Size>::ExeJObjF1(bool b) {
    m_vtbl = (s32)&g_EJ_00BFDBF0;
    if (b & 1) {
        ExeJAlloc()->m_free(this, Size);
    }
}
typedef ExeJObjF1<ExeJStrTag1, 4> ExeJObjF1Check;
DECOMP_OFFSET_ASSERT(ExeJObjF1Check, m_vtbl, 0);

template <class Tag, int Size>
struct ExeJObjF2 {
    s32 m_vtbl;
    ExeJObjF2(bool b);
};
template <class Tag, int Size>
ExeJObjF2<Tag, Size>::ExeJObjF2(bool b) {
    m_vtbl = (s32)&g_EJ_00BF634C;
    if (b & 1) {
        ExeJAlloc()->m_free(this, Size);
    }
}
typedef ExeJObjF2<ExeJStrTag1, 0x70> ExeJObjF2Check;
DECOMP_OFFSET_ASSERT(ExeJObjF2Check, m_vtbl, 0);

template struct ExeJObjF1<ExeJStrTag1, 4>;
template struct ExeJObjF1<ExeJStrTag2, 4>;
template struct ExeJObjF2<ExeJStrTag1, 0x70>;
template struct ExeJObjF2<ExeJStrTag2, 0x70>;

// FUNCTION: SpinTires.exe 0x00525c80 ??0?$ExeJObjF1@UExeJStrTag1@@$03@@QAE@_N@Z size=47
// RELOC: 0xa DIR32 _g_EJ_00BFDBF0
// RELOC: 0x11 DIR32 _g_EJ_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4

// FUNCTION: SpinTires.exe 0x005258d0 ??0?$ExeJObjF2@UExeJStrTag1@@$0HA@@@QAE@_N@Z size=47
// RELOC: 0xa DIR32 _g_EJ_00BF634C
// RELOC: 0x11 DIR32 _g_EJ_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4

// FUNCTION: SpinTires.exe 0x00525e30 ??0?$ExeJObjF2@UExeJStrTag2@@$0HA@@@QAE@_N@Z size=47
// RELOC: 0xa DIR32 _g_EJ_00BF634C
// RELOC: 0x11 DIR32 _g_EJ_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4

// ---------------------------------------------------------------------------
// Derived constructors: call a base constructor with `this`, then optionally
// register the object (its u16 size lives at +4) with the TLS allocator.
// ---------------------------------------------------------------------------

extern "C" void __fastcall FUN_00525090(void* self);
extern "C" void __fastcall FUN_005253e0(void* self);
extern "C" void __fastcall FUN_0077c740(void* self);
extern "C" void __fastcall FUN_006c09a0(void* self);

template <class Tag, int BaseId>
struct ExeJGObj {
    u8 m_pad[4];
    u16 m_size;
    ExeJGObj(bool b);
};

// Explicit __thiscall vtable view of the TLS allocator's free slot: the
// allocator context is passed in ECX as the hidden `this` argument.
struct ExeJFreeVtbl {
    u8 m_pad[8];
    void (__thiscall *m_free)(void*, u32, u32); // +0x08
};
DECOMP_OFFSET_ASSERT(ExeJFreeVtbl, m_free, 0x08);
struct ExeJFreeCtx { ExeJFreeVtbl* m_vt; };
DECOMP_OFFSET_ASSERT(ExeJFreeCtx, m_vt, 0x00);

template <int HolderOff>
static inline ExeJFreeCtx* ExeJFreeAt() {
    ExeJTls* ctx = (ExeJTls*)TlsGetValue(g_EJ_00CBA834);
    return *(ExeJFreeCtx**)((u8*)ctx + HolderOff);
}

template <class Tag, int BaseId>
ExeJGObj<Tag, BaseId>::ExeJGObj(bool b) {
    if (BaseId == 0) FUN_00525090(this);
    else if (BaseId == 1) FUN_005253e0(this);
    else if (BaseId == 2) FUN_0077c740(this);
    else FUN_006c09a0(this);
    if (b & 1) {
        ExeJFreeCtx* h = ExeJFreeAt<0x2c>();
        h->m_vt->m_free(h, (u32)this, *(u16*)((u8*)this + 4));
    }
}
typedef ExeJGObj<ExeJStrTag0, 0> ExeJGObjCheck;
DECOMP_OFFSET_ASSERT(ExeJGObjCheck, m_size, 0x04);

template struct ExeJGObj<ExeJStrTag1, 0>;
template struct ExeJGObj<ExeJStrTag2, 1>;
template struct ExeJGObj<ExeJStrTag3, 2>;
template struct ExeJGObj<ExeJStrTag4, 3>;
template struct ExeJGObj<ExeJStrTag5, 3>;

// FUNCTION: SpinTires.exe 0x00525110 ??0?$ExeJGObj@UExeJStrTag1@@$0A@@@QAE@_N@Z size=49
// RELOC: 0x4 REL32 @FUN_00525090@4
// RELOC: 0x10 DIR32 _g_EJ_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4

// FUNCTION: SpinTires.exe 0x00525460 ??0?$ExeJGObj@UExeJStrTag2@@$00@@QAE@_N@Z size=49
// RELOC: 0x4 REL32 @FUN_005253e0@4
// RELOC: 0x10 DIR32 _g_EJ_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4

// FUNCTION: SpinTires.exe 0x00525ab0 ??0?$ExeJGObj@UExeJStrTag3@@$01@@QAE@_N@Z size=49
// RELOC: 0x4 REL32 @FUN_0077c740@4
// RELOC: 0x10 DIR32 _g_EJ_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4

// FUNCTION: SpinTires.exe 0x00525b10 ??0?$ExeJGObj@UExeJStrTag4@@$02@@QAE@_N@Z size=49
// RELOC: 0x4 REL32 @FUN_0077c740@4
// RELOC: 0x10 DIR32 _g_EJ_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4

// FUNCTION: SpinTires.exe 0x00525c40 ??0?$ExeJGObj@UExeJStrTag5@@$02@@QAE@_N@Z size=49
// RELOC: 0x4 REL32 @FUN_006c09a0@4
// RELOC: 0x10 DIR32 _g_EJ_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4

// ---------------------------------------------------------------------------
// Pure tail-call forwarders (cdecl / fastcall).
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_00522d80();
// FUNCTION: SpinTires.exe 0x00521ff0 _FUN_00521ff0 size=5
// RELOC: 0x1 REL32 _FUN_00522d80
extern "C" void __cdecl FUN_00521ff0() {
    FUN_00522d80();
}

extern "C" void __cdecl FUN_00522e90();
// FUNCTION: SpinTires.exe 0x00522030 _FUN_00522030 size=5
// RELOC: 0x1 REL32 _FUN_00522e90
extern "C" void __cdecl FUN_00522030() {
    FUN_00522e90();
}

extern "C" void __cdecl FUN_0059b8b0();
// FUNCTION: SpinTires.exe 0x00524d10 _FUN_00524d10 size=5
// RELOC: 0x1 REL32 _FUN_0059b8b0
extern "C" void __cdecl FUN_00524d10() {
    FUN_0059b8b0();
}

extern "C" void __cdecl FUN_C_0077c740();
// FUNCTION: SpinTires.exe 0x00525b00 _FUN_00525b00 size=5
// RELOC: 0x1 REL32 _FUN_C_0077c740
extern "C" void __cdecl FUN_00525b00() {
    FUN_C_0077c740();
}

extern "C" void __cdecl FUN_C_0077c740();
// FUNCTION: SpinTires.exe 0x00525b50 _FUN_00525b50 size=5
// RELOC: 0x1 REL32 _FUN_C_0077c740
extern "C" void __cdecl FUN_00525b50() {
    FUN_C_0077c740();
}

extern "C" void __cdecl FUN_00524e90();
// FUNCTION: SpinTires.exe 0x00525bc0 _FUN_00525bc0 size=5
// RELOC: 0x1 REL32 _FUN_00524e90
extern "C" void __cdecl FUN_00525bc0() {
    FUN_00524e90();
}

extern "C" void __cdecl FUN_C_006c09a0();
// FUNCTION: SpinTires.exe 0x00525cc0 _FUN_00525cc0 size=5
// RELOC: 0x1 REL32 _FUN_C_006c09a0
extern "C" void __cdecl FUN_00525cc0() {
    FUN_C_006c09a0();
}

extern "C" void __cdecl FUN_00528e40();
// FUNCTION: SpinTires.exe 0x00528a70 _FUN_00528a70 size=5
// RELOC: 0x1 REL32 _FUN_00528e40
extern "C" void __cdecl FUN_00528a70() {
    FUN_00528e40();
}

extern "C" void __cdecl FUN_0044ff90();
// FUNCTION: SpinTires.exe 0x00529730 _FUN_00529730 size=5
// RELOC: 0x1 REL32 _FUN_0044ff90
extern "C" void __cdecl FUN_00529730() {
    FUN_0044ff90();
}

extern "C" void __cdecl FUN_00530d10();
// FUNCTION: SpinTires.exe 0x005302c0 _FUN_005302c0 size=5
// RELOC: 0x1 REL32 _FUN_00530d10
extern "C" void __cdecl FUN_005302c0() {
    FUN_00530d10();
}

extern "C" void __cdecl FUN_00532090();
// FUNCTION: SpinTires.exe 0x00531f50 _FUN_00531f50 size=5
// RELOC: 0x1 REL32 _FUN_00532090
extern "C" void __cdecl FUN_00531f50() {
    FUN_00532090();
}

extern "C" void __cdecl FUN_00532180();
// FUNCTION: SpinTires.exe 0x00531fc0 _FUN_00531fc0 size=5
// RELOC: 0x1 REL32 _FUN_00532180
extern "C" void __cdecl FUN_00531fc0() {
    FUN_00532180();
}

extern "C" void __cdecl FUN_0053c710();
// FUNCTION: SpinTires.exe 0x0053c5f0 _FUN_0053c5f0 size=5
// RELOC: 0x1 REL32 _FUN_0053c710
extern "C" void __cdecl FUN_0053c5f0() {
    FUN_0053c710();
}

// `sub ecx, N; jmp ...` this-adjusting thunks (0x00526ae0, 0x00526af0,
// 0x00526b00, 0x00526b10, 0x0053dc90) are register/schedule-blocked: MSVC 9
// emits `add ecx, -N` (83 c1 -N) while the target keeps `sub ecx, N` (83 e9 N).

// FUNCTION: SpinTires.exe 0x00525150 _FUN_00525150 size=25
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00525150() {
    ExeJAlloc()->m_alloc(4);
}

// ---------------------------------------------------------------------------
// Vtable-installing thiscall destructor with optional operator-delete.
// ---------------------------------------------------------------------------

extern "C" s32 g_EJ_00C533D0;          // SpinTires.exe 0x00c533d0 (vtable)
extern "C" s32* FUN_00402e90(void);
extern "C" void __cdecl FUN_00593f9a(void* p);

struct ExeJDtorC533D0 {
    s32 m_vtbl;
    ExeJDtorC533D0(bool b);
};
DECOMP_OFFSET_ASSERT(ExeJDtorC533D0, m_vtbl, 0);

// FUNCTION: SpinTires.exe 0x00526130 ??0ExeJDtorC533D0@@QAE@_N@Z size=42
// RELOC: 0x05 DIR32 _g_EJ_00C533D0
// RELOC: 0x0a REL32 _FUN_00402e90
// RELOC: 0x1d REL32 _FUN_00593f9a
ExeJDtorC533D0::ExeJDtorC533D0(bool b) {
    m_vtbl = (s32)&g_EJ_00C533D0;
    *FUN_00402e90() = 0;
    if (b & 1) {
        FUN_00593f9a(this);
    }
}

// ---------------------------------------------------------------------------
// Wave-28 exact-twin candidates skipped as LTCG-ABI / register-schedule walls:
//   0x00525cd0 (7B) `c7 00 f0 db bf 00 c3`: vtable store through EAX (`this`
//     in EAX); single-TU `__fastcall` emits `c7 01 ...` via ECX.
//   0x00526310 (47B) `8b 46 08`, 0x0053f010 (26B) `8b 46 10; ...; 3b f8`:
//     ESI/EDI inputs before any write (LTCG custom registers).
//   0x0052b5d0 (6B) `8b 08; 8d 04 91`, 0x0052bc90 (19B) `8b f8; ...; 8b f2;
//     f3 a5`: EAX/EDX custom-register inputs / copy loop.
//   0x0052cd50, 0x00536040, 0x00536b10 (10B each) `8b 08; 51; e8`:
//     EAX-input `operator_delete` wrappers.
//   0x00534840 (9B) `56; e8 (0x536150); 8b c6`: ESI-input ctor wrapper.
//   0x00532fd0 (7B) `51 8a 44 24 03 59 c3`: high byte of ECX via stack spill;
//     same register/schedule wall as 0x005243e0 [45.0%, 7B] (40 ICF copies).
// ---------------------------------------------------------------------------
// Second-pass near-match blockers (register/schedule, LTCG-ABI).
//   0x005243e0 [45.0%, 7B] + 40 ICF copies: target `push ecx; mov al,[esp+3];
//     pop ecx; ret` (high byte of ecx via stack) vs single-TU `mov eax,ecx;
//     shr eax,24; ret`.
//   0x00524f80 [96.4%, 37B] + 4 ICF copies, 0x00525300 [97.7%, 34B] + 12:
//     target `mov edx,[ecx]; mov eax,[edx+4]; call eax` vs base
//     `mov eax,[ecx]; mov edx,[eax+4]; call edx` (vtbl/fn register swap).
//   0x00524fb0 [65.6%, 35B] + 18 ICF copies: target saves esi (`push esi`)
//     and uses `movzx esi,[eax+4]; mov eax,[edx+8]; call eax`; base uses
//     ecx/edx without the callee-saved save (LTCG register allocation).
//   0x00525110/0x00525460/0x00525ab0/0x00525b10/0x00525c40 [99.4%, 49B]:
//     target `mov edx,[edx+8]; call edx` vs base `mov ecx,[edx+8]; call ecx`.
// ---------------------------------------------------------------------------



// ---------------------------------------------------------------------------
// Wave 30: TLS-backed dispatch twins, constructor init families, fastcall
// tail-jumps and global-allocator releases.
// ---------------------------------------------------------------------------

extern "C" u32 _g_EJ_Alloc_c9d034;  // SpinTires.exe 0x00c9d034
extern "C" void __fastcall FUN_005953e0(void*);
extern "C" void __fastcall FUN_005241f0(int);
extern "C" void __fastcall FUN_00531df0(int);
extern "C" void __fastcall FUN_0053c360(int);
extern "C" void __fastcall FUN_0053c3d0(int);
extern "C" void __fastcall FUN_0053c450(int);
extern "C" void __fastcall FUN_0053c4c0(int);
extern "C" void __fastcall FUN_00a84440(void*);
extern "C" void __fastcall FUN_00a7f860(void*);
namespace exe_j {

struct TlsVtable30;
struct TlsObj30 {
    TlsVtable30* m_vt;
    void* Set(short arg);
    void Notify(void* p, u16 w);
};
struct TlsVtable30 {
    u8 m_pad00[4];
    void* (__thiscall TlsObj30::*m_set)(short);        // +0x04
    void (__thiscall TlsObj30::*m_notify)(void*, u16); // +0x08
};
DECOMP_OFFSET_ASSERT(TlsVtable30, m_set, 0x04);
DECOMP_OFFSET_ASSERT(TlsVtable30, m_notify, 0x08);
struct TlsContext30 {
    u8 m_pad00[0x2c];
    TlsObj30* m_obj; // +0x2c
};
DECOMP_OFFSET_ASSERT(TlsContext30, m_obj, 0x2c);
struct TlsVtbl4_30 { void* m_pad0; u8* (__stdcall *slot1)(u32 p); };
DECOMP_OFFSET_ASSERT(TlsVtbl4_30, slot1, 4);
struct TlsHolder4_30 { TlsVtbl4_30* m_vt; };
struct TlsBlock4_30 { u8 m_pad00[0x2c]; TlsHolder4_30* m_holder; };
DECOMP_OFFSET_ASSERT(TlsBlock4_30, m_holder, 0x2c);

inline void NotifyTls30(void* p) {
    TlsContext30* ctx = (TlsContext30*)TlsGetValue(g_EJ_00CBA834);
    TlsObj30* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
inline void SetTls30(u32 p) {
    TlsBlock4_30* b = (TlsBlock4_30*)TlsGetValue(g_EJ_00CBA834);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

struct DeallocVtblJ {
    u8 m_pad00[0x10];
    void (__thiscall *m_dealloc)(void*, void*, u32);
};
DECOMP_OFFSET_ASSERT(DeallocVtblJ, m_dealloc, 0x10);

struct AllocatorJ {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* p, u32 size);
    virtual void Slot3();
    virtual void Deallocate(void* p, u32 size); // vtable +0x10
};
struct GlobVecJ {
    u8* m_first; // +0x00
    int m_count; // +0x04
    u32 m_cap;   // +0x08
};
DECOMP_OFFSET_ASSERT(GlobVecJ, m_count, 0x04);
DECOMP_OFFSET_ASSERT(GlobVecJ, m_cap, 0x08);
inline void ReleaseGlob4J(GlobVecJ* v) {
    v->m_count = 0;
    if ((v->m_cap & 0x80000000u) == 0) {
        AllocatorJ* alloc = (AllocatorJ*)&_g_EJ_Alloc_c9d034;
        alloc->Deallocate(v->m_first, (v->m_cap & 0x3fffffffu) * 4);
    }
    v->m_first = 0;
    v->m_cap = 0x80000000u;
}

struct BufVecJ4 {
    u8* m_data;
    u32 m_size;
    u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
void BufVecJ4::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtblJ* vt = *(DeallocVtblJ**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

struct PtrHolderJ {
    void* m_p;
    void Clear();
};
void PtrHolderJ::Clear() {
    void* p = m_p;
    if (p) {
        FUN_005953e0(p);
    }
    m_p = 0;
}

struct RelVecJ {
    u32* m_first;
    u32 m_count;
    u32 m_cap;
    void Release();
};
void RelVecJ::Release() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        AllocatorJ* alloc = (AllocatorJ*)&_g_EJ_Alloc_c9d034;
        alloc->Deallocate(m_first, (cap & 0x3fffffffu) * 16);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

struct DynArrYJ {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    void destroy();
};
void DynArrYJ::destroy() {
    int capacity = m_capacityAndFlags;
    m_size = 0;
    if ((capacity & 0x80000000) == 0) {
        AllocatorJ* alloc = (AllocatorJ*)&_g_EJ_Alloc_c9d034;
        alloc->Deallocate(m_data, capacity & 0x3fffffff);
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

#define DEFINE_CTOR_STD_J(Cls, InitTgt)                                            \
    namespace exe_j {                                                               \
    struct Cls { void* Init(u32 flags); };                                          \
    void* Cls::Init(u32 flags) {                                                    \
        ((InitTgt*)this)->Call(this);                                              \
        if (flags & 1) {                                                           \
            ::operator delete(this);                                               \
        }                                                                          \
        return this;                                                               \
    }                                                                              \
    }

#define DEFINE_CTOR_FAST_J(Cls, InitFn)                                            \
    namespace exe_j {                                                               \
    struct Cls { void* Init(u32 flags); };                                          \
    void* Cls::Init(u32 flags) {                                                    \
        InitFn(this);                                                              \
        if (flags & 1) {                                                           \
            ::operator delete(this);                                               \
        }                                                                          \
        return this;                                                               \
    }                                                                              \
    }

#define DEFINE_SELF_FAST_J(Fn, Inner)                                              \
    extern "C" void* __fastcall Fn(void* self);                                     \
    extern "C" void __fastcall Inner(void* self);                                   \
    extern "C" void* __fastcall Fn(void* self) { Inner(self); return self; }

} // namespace exe_j

struct InitTgt_00a877b0 { void Call(void* p); };
struct InitTgt_00a7c3d0 { void Call(void* p); };
struct InitTgt_00a7d000 { void Call(void* p); };
struct InitTgt_00a78cf0 { void Call(void* p); };
struct InitTgt_00a6d5a0 { void Call(void* p); };

// FUNCTION: SpinTires.exe 0x00525010 _FUN_00525010 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00525010(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x00525060 _FUN_00525060 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00525060(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x005252b0 _FUN_005252b0 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005252b0(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x00525330 _FUN_00525330 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00525330(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x005253b0 _FUN_005253b0 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005253b0(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x00525560 _FUN_00525560 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00525560(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x005255e0 _FUN_005255e0 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005255e0(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x005259b0 _FUN_005259b0 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005259b0(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x0052a6f0 _FUN_0052a6f0 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052a6f0(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x0052a750 _FUN_0052a750 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052a750(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x0052a7b0 _FUN_0052a7b0 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052a7b0(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x0052a830 _FUN_0052a830 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052a830(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x0052a890 _FUN_0052a890 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052a890(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x0052a910 _FUN_0052a910 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052a910(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x0052a9c0 _FUN_0052a9c0 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052a9c0(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x0052aa20 _FUN_0052aa20 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052aa20(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x0052aa80 _FUN_0052aa80 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052aa80(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x0053dfd0 _FUN_0053dfd0 size=35
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0053dfd0(void* p) { exe_j::NotifyTls30(p); }

// FUNCTION: SpinTires.exe 0x00525380 _FUN_00525380 size=34
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00525380(u32 p) { exe_j::SetTls30(p); }

// FUNCTION: SpinTires.exe 0x00525530 _FUN_00525530 size=34
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00525530(u32 p) { exe_j::SetTls30(p); }

// FUNCTION: SpinTires.exe 0x0052a6c0 _FUN_0052a6c0 size=34
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052a6c0(u32 p) { exe_j::SetTls30(p); }

// FUNCTION: SpinTires.exe 0x0052a720 _FUN_0052a720 size=34
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052a720(u32 p) { exe_j::SetTls30(p); }

// FUNCTION: SpinTires.exe 0x0052a780 _FUN_0052a780 size=34
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052a780(u32 p) { exe_j::SetTls30(p); }

// FUNCTION: SpinTires.exe 0x0052a800 _FUN_0052a800 size=34
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052a800(u32 p) { exe_j::SetTls30(p); }

// FUNCTION: SpinTires.exe 0x0052a860 _FUN_0052a860 size=34
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052a860(u32 p) { exe_j::SetTls30(p); }

// FUNCTION: SpinTires.exe 0x0052a8e0 _FUN_0052a8e0 size=34
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052a8e0(u32 p) { exe_j::SetTls30(p); }

// FUNCTION: SpinTires.exe 0x0052a990 _FUN_0052a990 size=34
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052a990(u32 p) { exe_j::SetTls30(p); }

// FUNCTION: SpinTires.exe 0x0052a9f0 _FUN_0052a9f0 size=34
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052a9f0(u32 p) { exe_j::SetTls30(p); }

// FUNCTION: SpinTires.exe 0x0052aa50 _FUN_0052aa50 size=34
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0052aa50(u32 p) { exe_j::SetTls30(p); }

// FUNCTION: SpinTires.exe 0x0053dfa0 _FUN_0053dfa0 size=34
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0053dfa0(u32 p) { exe_j::SetTls30(p); }

// FUNCTION: SpinTires.exe 0x00525b60 ?Init@CtorStdJ_00525b60@exe_j@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 @FUN_00a877b0@4
// RELOC: 0x12 REL32 _FUN_00593f9a
DEFINE_CTOR_STD_J(CtorStdJ_00525b60, ::InitTgt_00a877b0)

// FUNCTION: SpinTires.exe 0x0052bfa0 ?Init@CtorStdJ_0052bfa0@exe_j@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 @FUN_00a7c3d0@4
// RELOC: 0x12 REL32 _FUN_00593f9a
DEFINE_CTOR_STD_J(CtorStdJ_0052bfa0, ::InitTgt_00a7c3d0)

// FUNCTION: SpinTires.exe 0x0052bfc0 ?Init@CtorStdJ_0052bfc0@exe_j@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 @FUN_00a7c3d0@4
// RELOC: 0x12 REL32 _FUN_00593f9a
DEFINE_CTOR_STD_J(CtorStdJ_0052bfc0, ::InitTgt_00a7c3d0)

// FUNCTION: SpinTires.exe 0x0052bff0 ?Init@CtorStdJ_0052bff0@exe_j@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 @FUN_00a7c3d0@4
// RELOC: 0x12 REL32 _FUN_00593f9a
DEFINE_CTOR_STD_J(CtorStdJ_0052bff0, ::InitTgt_00a7c3d0)

// FUNCTION: SpinTires.exe 0x0052c020 ?Init@CtorStdJ_0052c020@exe_j@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 @FUN_00a7d000@4
// RELOC: 0x12 REL32 _FUN_00593f9a
DEFINE_CTOR_STD_J(CtorStdJ_0052c020, ::InitTgt_00a7d000)

// FUNCTION: SpinTires.exe 0x005346c0 ?Init@CtorStdJ_005346c0@exe_j@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 @FUN_00a78cf0@4
// RELOC: 0x12 REL32 _FUN_00593f9a
DEFINE_CTOR_STD_J(CtorStdJ_005346c0, ::InitTgt_00a78cf0)

// FUNCTION: SpinTires.exe 0x0053e520 ?Init@CtorStdJ_0053e520@exe_j@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00a6d5a0
// RELOC: 0x12 REL32 _FUN_00593f9a
DEFINE_CTOR_STD_J(CtorStdJ_0053e520, ::InitTgt_00a6d5a0)

// FUNCTION: SpinTires.exe 0x00526d20 ?Init@CtorStdJ_00526d20@exe_j@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_00a84440@4
// RELOC: 0x11 REL32 _FUN_00593f9a
DEFINE_CTOR_FAST_J(CtorStdJ_00526d20, FUN_00a84440)

// FUNCTION: SpinTires.exe 0x0052aae0 ?Init@CtorStdJ_0052aae0@exe_j@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_00a7f860@4
// RELOC: 0x11 REL32 _FUN_00593f9a
DEFINE_CTOR_FAST_J(CtorStdJ_0052aae0, FUN_00a7f860)

// FUNCTION: SpinTires.exe 0x00523060 @FUN_00523060@4 size=10
// RELOC: 0x6 REL32 @FUN_005241f0@4
extern "C" void __fastcall FUN_005241f0(int);
extern "C" void __fastcall FUN_00523060(int) { FUN_005241f0(1); }

// FUNCTION: SpinTires.exe 0x00530670 @FUN_00530670@4 size=10
// RELOC: 0x6 REL32 @FUN_00531df0@4
extern "C" void __fastcall FUN_00531df0(int);
extern "C" void __fastcall FUN_00530670(int) { FUN_00531df0(1); }

// FUNCTION: SpinTires.exe 0x0053b7b0 @FUN_0053b7b0@4 size=10
// RELOC: 0x6 REL32 @FUN_0053c360@4
extern "C" void __fastcall FUN_0053c360(int);
extern "C" void __fastcall FUN_0053b7b0(int) { FUN_0053c360(1); }

// FUNCTION: SpinTires.exe 0x0053b800 @FUN_0053b800@4 size=10
// RELOC: 0x6 REL32 @FUN_0053c3d0@4
extern "C" void __fastcall FUN_0053c3d0(int);
extern "C" void __fastcall FUN_0053b800(int) { FUN_0053c3d0(1); }

// FUNCTION: SpinTires.exe 0x0053b890 @FUN_0053b890@4 size=10
// RELOC: 0x6 REL32 @FUN_0053c450@4
extern "C" void __fastcall FUN_0053c450(int);
extern "C" void __fastcall FUN_0053b890(int) { FUN_0053c450(1); }

// FUNCTION: SpinTires.exe 0x0053b950 @FUN_0053b950@4 size=10
// RELOC: 0x6 REL32 @FUN_0053c4c0@4
extern "C" void __fastcall FUN_0053c4c0(int);
extern "C" void __fastcall FUN_0053b950(int) { FUN_0053c4c0(1); }

// FUNCTION: SpinTires.exe 0x00526210 @FUN_00526210@4 size=61
// RELOC: 0x13 DIR32 _g_EJ_Alloc_c9d034
// RELOC: 0x28 DIR32 _g_EJ_Alloc_c9d034
extern "C" void __fastcall FUN_00526210(exe_j::GlobVecJ* self) { exe_j::ReleaseGlob4J(self); }

// FUNCTION: SpinTires.exe 0x00526340 @FUN_00526340@4 size=61
// RELOC: 0x13 DIR32 _g_EJ_Alloc_c9d034
// RELOC: 0x28 DIR32 _g_EJ_Alloc_c9d034
extern "C" void __fastcall FUN_00526340(exe_j::GlobVecJ* self) { exe_j::ReleaseGlob4J(self); }

// FUNCTION: SpinTires.exe 0x00526520 @FUN_00526520@4 size=61
// RELOC: 0x13 DIR32 _g_EJ_Alloc_c9d034
// RELOC: 0x28 DIR32 _g_EJ_Alloc_c9d034
extern "C" void __fastcall FUN_00526520(exe_j::GlobVecJ* self) { exe_j::ReleaseGlob4J(self); }

// FUNCTION: SpinTires.exe 0x005265f0 @FUN_005265f0@4 size=61
// RELOC: 0x13 DIR32 _g_EJ_Alloc_c9d034
// RELOC: 0x28 DIR32 _g_EJ_Alloc_c9d034
extern "C" void __fastcall FUN_005265f0(exe_j::GlobVecJ* self) { exe_j::ReleaseGlob4J(self); }

// FUNCTION: SpinTires.exe 0x0052b650 @FUN_0052b650@4 size=61
// RELOC: 0x13 DIR32 _g_EJ_Alloc_c9d034
// RELOC: 0x28 DIR32 _g_EJ_Alloc_c9d034
extern "C" void __fastcall FUN_0052b650(exe_j::GlobVecJ* self) { exe_j::ReleaseGlob4J(self); }

// FUNCTION: SpinTires.exe 0x0052b7f0 @FUN_0052b7f0@4 size=61
// RELOC: 0x13 DIR32 _g_EJ_Alloc_c9d034
// RELOC: 0x28 DIR32 _g_EJ_Alloc_c9d034
extern "C" void __fastcall FUN_0052b7f0(exe_j::GlobVecJ* self) { exe_j::ReleaseGlob4J(self); }

// FUNCTION: SpinTires.exe 0x00526380 ?Clear@PtrHolderJ_00526380@exe_j@@QAEXXZ size=22
// RELOC: 0xa REL32 FUN_005953e0
namespace exe_j { struct PtrHolderJ_00526380 { void* m_p; void Clear(); };
void PtrHolderJ_00526380::Clear() { void* p = m_p; if (p) FUN_005953e0(p); m_p = 0; } }

// FUNCTION: SpinTires.exe 0x005263a0 ?Clear@PtrHolderJ_005263a0@exe_j@@QAEXXZ size=22
// RELOC: 0xa REL32 FUN_005953e0
namespace exe_j { struct PtrHolderJ_005263a0 { void* m_p; void Clear(); };
void PtrHolderJ_005263a0::Clear() { void* p = m_p; if (p) FUN_005953e0(p); m_p = 0; } }

// FUNCTION: SpinTires.exe 0x005263c0 ?Clear@PtrHolderJ_005263c0@exe_j@@QAEXXZ size=22
// RELOC: 0xa REL32 FUN_005953e0
namespace exe_j { struct PtrHolderJ_005263c0 { void* m_p; void Clear(); };
void PtrHolderJ_005263c0::Clear() { void* p = m_p; if (p) FUN_005953e0(p); m_p = 0; } }

// FUNCTION: SpinTires.exe 0x005266c0 ?ReleaseWithAlloc@BufVecJ4_005266c0@exe_j@@QAEXPAX@Z size=58
namespace exe_j { struct BufVecJ4_005266c0 { u8* m_data; u32 m_size; u32 m_cap; void ReleaseWithAlloc(void*); };
void BufVecJ4_005266c0::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap; m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtblJ* vt = *(DeallocVtblJ**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0; m_cap = 0x80000000u;
} }

// FUNCTION: SpinTires.exe 0x005267b0 ?ReleaseWithAlloc@BufVecJ4_005267b0@exe_j@@QAEXPAX@Z size=58
namespace exe_j { struct BufVecJ4_005267b0 { u8* m_data; u32 m_size; u32 m_cap; void ReleaseWithAlloc(void*); };
void BufVecJ4_005267b0::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap; m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtblJ* vt = *(DeallocVtblJ**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0; m_cap = 0x80000000u;
} }

// FUNCTION: SpinTires.exe 0x0052b840 ?ReleaseWithAlloc@BufVecJ4_0052b840@exe_j@@QAEXPAX@Z size=58
namespace exe_j { struct BufVecJ4_0052b840 { u8* m_data; u32 m_size; u32 m_cap; void ReleaseWithAlloc(void*); };
void BufVecJ4_0052b840::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap; m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtblJ* vt = *(DeallocVtblJ**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0; m_cap = 0x80000000u;
} }

// FUNCTION: SpinTires.exe 0x005261c0 ?Release@RelVecJ_005261c0@exe_j@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_EJ_Alloc_c9d034
// RELOC: 0x27 DIR32 _g_EJ_Alloc_c9d034
namespace exe_j { struct RelVecJ_005261c0 { u32* m_first; u32 m_count; u32 m_cap; void Release(); };
void RelVecJ_005261c0::Release() {
    u32 cap = m_cap; m_count = 0;
    if (!(cap & 0x80000000u)) {
        AllocatorJ* alloc = (AllocatorJ*)&_g_EJ_Alloc_c9d034;
        alloc->Deallocate(m_first, (cap & 0x3fffffffu) * 16);
    }
    m_first = 0; m_cap = 0x80000000u;
} }

// FUNCTION: SpinTires.exe 0x005264e0 ?Release@RelVecJ_005264e0@exe_j@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_EJ_Alloc_c9d034
// RELOC: 0x27 DIR32 _g_EJ_Alloc_c9d034
namespace exe_j { struct RelVecJ_005264e0 { u32* m_first; u32 m_count; u32 m_cap; void Release(); };
void RelVecJ_005264e0::Release() {
    u32 cap = m_cap; m_count = 0;
    if (!(cap & 0x80000000u)) {
        AllocatorJ* alloc = (AllocatorJ*)&_g_EJ_Alloc_c9d034;
        alloc->Deallocate(m_first, (cap & 0x3fffffffu) * 16);
    }
    m_first = 0; m_cap = 0x80000000u;
} }

// FUNCTION: SpinTires.exe 0x00526440 ?destroy@DynArrYJ_00526440@exe_j@@QAEXXZ size=57
// RELOC: 0x13 DIR32 _g_EJ_Alloc_c9d034
// RELOC: 0x24 DIR32 _g_EJ_Alloc_c9d034
namespace exe_j { struct DynArrYJ_00526440 { void* m_data; int m_size; int m_capacityAndFlags; void destroy(); };
void DynArrYJ_00526440::destroy() {
    int capacity = m_capacityAndFlags; m_size = 0;
    if ((capacity & 0x80000000) == 0) {
        AllocatorJ* alloc = (AllocatorJ*)&_g_EJ_Alloc_c9d034;
        alloc->Deallocate(m_data, capacity & 0x3fffffff);
    }
    m_data = 0; m_capacityAndFlags = 0x80000000;
} }

// FUNCTION: SpinTires.exe 0x00526630 ?destroy@DynArrYJ_00526630@exe_j@@QAEXXZ size=57
// RELOC: 0x13 DIR32 _g_EJ_Alloc_c9d034
// RELOC: 0x24 DIR32 _g_EJ_Alloc_c9d034
namespace exe_j { struct DynArrYJ_00526630 { void* m_data; int m_size; int m_capacityAndFlags; void destroy(); };
void DynArrYJ_00526630::destroy() {
    int capacity = m_capacityAndFlags; m_size = 0;
    if ((capacity & 0x80000000) == 0) {
        AllocatorJ* alloc = (AllocatorJ*)&_g_EJ_Alloc_c9d034;
        alloc->Deallocate(m_data, capacity & 0x3fffffff);
    }
    m_data = 0; m_capacityAndFlags = 0x80000000;
} }

// FUNCTION: SpinTires.exe 0x0052b4b0 @FUN_0052b4b0@4 size=12
// RELOC: 0x4 REL32 @FUN_0052b530@4
extern "C" void* __fastcall FUN_0052b4b0(void* self);
extern "C" void __fastcall FUN_0052b530(void* self);
extern "C" void* __fastcall FUN_0052b4b0(void* self) { FUN_0052b530(self); return self; }

// FUNCTION: SpinTires.exe 0x0053b580 @FUN_0053b580@4 size=12
// RELOC: 0x4 REL32 @FUN_0053b980@4
extern "C" void* __fastcall FUN_0053b580(void* self);
extern "C" void __fastcall FUN_0053b980(void* self);
extern "C" void* __fastcall FUN_0053b580(void* self) { FUN_0053b980(self); return self; }

// Wave 30 skipped candidates (15): not attempted in this wave (clean ABI bodies
// with larger helper-struct requirements): 0x005257d0, 0x00526250, 0x00526560,
// 0x00526670, 0x00526800, 0x00526850, 0x00526930, 0x005269c0, 0x00526a40,
// 0x0052ac60, 0x0052aca0, 0x0052b600, 0x005344f0, 0x00535db0, 0x0053f2e0.

// Wave 33 resolved (??0?$ExeJGObj... 5x49B): the wave-32 AllocVtbl shape
// (`void (__thiscall *m_free)(void*, u32, u32)` at +0x08, allocator context
// held in ECX) plus an inline `ExeJFreeAt<0x2c>()` helper reproducing the
// target's `mov ecx,[eax+0x2c]; movzx eax,[esi+4]` schedule yields 100.0%.

// === WAVE 38 ===
// Blocked (Class-5 LTCG-ABI wall): 0x00521b60, 0x00528710, 0x0052fbd0 (3x 372B, exact twins of 0x004557f0 in exe_c).
#include "exe/exe_w38_misc.h"

// FUNCTION: SpinTires.exe 0x00523e10 ?Alloc@?$AllocChecked@$03$0A@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 0>;
// FUNCTION: SpinTires.exe 0x00523ec0 ?Alloc@?$AllocChecked@$07$00@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 1>;
// FUNCTION: SpinTires.exe 0x00523ff0 ?Alloc@?$AllocChecked@$03$01@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 2>;
// FUNCTION: SpinTires.exe 0x005240d0 ?Alloc@?$AllocChecked@$03$02@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 3>;
// FUNCTION: SpinTires.exe 0x00524130 ?Alloc@?$AllocChecked@$0BE@$03@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<20, 4>;
// FUNCTION: SpinTires.exe 0x00524190 ?Alloc@?$AllocChecked@$03$04@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 5>;
// FUNCTION: SpinTires.exe 0x005241f0 ?Alloc@?$AllocChecked@$0EM@$05@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<76, 6>;
// FUNCTION: SpinTires.exe 0x00529310 ?Alloc@?$AllocChecked@$0JE@$06@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<148, 7>;
// FUNCTION: SpinTires.exe 0x00529450 ?Alloc@?$AllocChecked@$0BA@$07@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 8>;
// FUNCTION: SpinTires.exe 0x005294d0 ?Alloc@?$AllocChecked@$0BI@$08@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 9>;
// FUNCTION: SpinTires.exe 0x00529550 ?Alloc@?$AllocChecked@$07$09@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 10>;
// FUNCTION: SpinTires.exe 0x00529600 ?Alloc@?$AllocChecked@$03$0L@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 11>;
// FUNCTION: SpinTires.exe 0x005296d0 ?Alloc@?$AllocChecked@$03$0M@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 12>;
// FUNCTION: SpinTires.exe 0x0052a4a0 ?Alloc@?$AllocChecked@$03$0N@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 13>;
// FUNCTION: SpinTires.exe 0x0052b770 ?Alloc@?$AllocChecked@$0BI@$0O@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 14>;
// FUNCTION: SpinTires.exe 0x00531650 ?Alloc@?$AllocChecked@$03$0P@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 15>;
// FUNCTION: SpinTires.exe 0x00531700 ?Alloc@?$AllocChecked@$03$0BA@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 16>;
// FUNCTION: SpinTires.exe 0x00531800 ?Alloc@?$AllocChecked@$0BM@$0BB@@exe_w38@@SIPAXI@Z size=86
template struct exe_w38::AllocChecked<28, 17>;
// FUNCTION: SpinTires.exe 0x00531960 ?Alloc@?$AllocChecked@$0CA@$0BC@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<32, 18>;
// FUNCTION: SpinTires.exe 0x00531aa0 ?Alloc@?$AllocChecked@$07$0BD@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 19>;
// FUNCTION: SpinTires.exe 0x00531be0 ?Alloc@?$AllocChecked@$07$0BE@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 20>;
// FUNCTION: SpinTires.exe 0x00531d20 ?Alloc@?$AllocChecked@$07$0BF@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 21>;
// FUNCTION: SpinTires.exe 0x00531df0 ?Alloc@?$AllocChecked@$0BE@$0BG@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<20, 22>;
// FUNCTION: SpinTires.exe 0x00531ed0 ?Alloc@?$AllocChecked@$03$0BH@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 23>;
// FUNCTION: SpinTires.exe 0x0053c0b0 ?Alloc@?$AllocChecked@$0CA@$0BI@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<32, 24>;
// FUNCTION: SpinTires.exe 0x0053c1c0 ?Alloc@?$AllocChecked@$07$0BJ@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 25>;
// FUNCTION: SpinTires.exe 0x0053c230 ?Alloc@?$AllocChecked@$03$0BK@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 26>;
// FUNCTION: SpinTires.exe 0x0053c2c0 ?Alloc@?$AllocChecked@$0CI@$0BL@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<40, 27>;
// FUNCTION: SpinTires.exe 0x0053c360 ?Alloc@?$AllocChecked@$0DA@$0BM@@exe_w38@@SIPAXI@Z size=79
template struct exe_w38::AllocChecked<48, 28>;
// FUNCTION: SpinTires.exe 0x0053c3d0 ?Alloc@?$AllocChecked@$0DI@$0BN@@exe_w38@@SIPAXI@Z size=88
template struct exe_w38::AllocChecked<56, 29>;
// FUNCTION: SpinTires.exe 0x0053c450 ?Alloc@?$AllocChecked@$0DE@$0BO@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<52, 30>;
// FUNCTION: SpinTires.exe 0x0053c4c0 ?Alloc@?$AllocChecked@$0GA@$0BP@@exe_w38@@SIPAXI@Z size=79
template struct exe_w38::AllocChecked<96, 31>;

// Wave 39 exact-twin harvest: std::_Tree::_Buynode() instantiations
// (exe_w38::TreeBuynode from exe/exe_w38_misc.h).
// FUNCTION: SpinTires.exe 0x00522990 ?Buynode@?$TreeBuynode@$0BA@$1?Alloc@?$AllocChecked@$0BE@$03@exe_w38@@SIPAXI@Z$0GP@@exe_w38@@SAPAU?$RbNode@$0BA@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x10, &exe_w38::AllocChecked<20, 4>::Alloc, 111>;
// FUNCTION: SpinTires.exe 0x00530600 ?Buynode@?$TreeBuynode@$0BA@$1?Alloc@?$AllocChecked@$0BE@$0BG@@exe_w38@@SIPAXI@Z$0HA@@exe_w38@@SAPAU?$RbNode@$0BA@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x10, &exe_w38::AllocChecked<20, 22>::Alloc, 112>;

// Wave 39 exact-twin harvest: global vector double teardown (61 B).
extern "C" s32 g_EJ_Ccf2a8, g_EJ_Ccf2ac, g_EJ_Ccf2b0, g_EJ_Ccf29c;
extern "C" void FUN_00593f9a(void*);

// FUNCTION: SpinTires.exe 0x00535db0 _FUN_00535db0 size=61
// RELOC: 0x1 DIR32 _g_EJ_Ccf2a8
// RELOC: 0x13 DIR32 _g_EJ_Ccf29c
// RELOC: 0x1a DIR32 _g_EJ_Ccf2a8
// RELOC: 0x24 DIR32 _g_EJ_Ccf2ac
// RELOC: 0x2e DIR32 _g_EJ_Ccf2b0
extern "C" void __cdecl FUN_00535db0() {
    if (g_EJ_Ccf2a8 != 0) {
        FUN_00593f9a((void*)g_EJ_Ccf2a8);
    }
    void* p = (void*)g_EJ_Ccf29c;
    g_EJ_Ccf2a8 = 0;
    g_EJ_Ccf2ac = 0;
    g_EJ_Ccf2b0 = 0;
    FUN_00593f9a(p);
}

// ===========================================================================
// Wave 40: TLS allocator sizeof-tagged allocation twins, dynamic-array
// destroyer, and AgRelVec array-clear twins.
// ===========================================================================
// FUNCTION: SpinTires.exe 0x00524fe0 _FUN_00524fe0 size=37
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00524fe0() {
    ExeJAllocVtbl* v = ((ExeJTls*)TlsGetValue(g_EJ_00CBA834))->m_alloc->m_vtbl;
    void* (__stdcall* fn)(u32) = v->m_alloc;
    ExeJBlock* p = (ExeJBlock*)fn(0x98);
    p->m_size = 0x98;
}

// FUNCTION: SpinTires.exe 0x00525280 _FUN_00525280 size=37
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00525280() {
    ExeJAllocVtbl* v = ((ExeJTls*)TlsGetValue(g_EJ_00CBA834))->m_alloc->m_vtbl;
    void* (__stdcall* fn)(u32) = v->m_alloc;
    ExeJBlock* p = (ExeJBlock*)fn(0x90);
    p->m_size = 0x90;
}

// FUNCTION: SpinTires.exe 0x005255b0 _FUN_005255b0 size=37
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005255b0() {
    ExeJAllocVtbl* v = ((ExeJTls*)TlsGetValue(g_EJ_00CBA834))->m_alloc->m_vtbl;
    void* (__stdcall* fn)(u32) = v->m_alloc;
    ExeJBlock* p = (ExeJBlock*)fn(0xf0);
    p->m_size = 0xf0;
}

// FUNCTION: SpinTires.exe 0x00525980 _FUN_00525980 size=37
// RELOC: 0x1 DIR32 _g_EJ_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00525980() {
    ExeJAllocVtbl* v = ((ExeJTls*)TlsGetValue(g_EJ_00CBA834))->m_alloc->m_vtbl;
    void* (__stdcall* fn)(u32) = v->m_alloc;
    ExeJBlock* p = (ExeJBlock*)fn(0x100);
    p->m_size = 0x100;
}

struct EJ_FreeVtbl40;
struct EJ_FreeCtx40 { EJ_FreeVtbl40* m_vtbl; };
struct EJ_FreeVtbl40 {
    u8 m_pad[0x10];
    void (__thiscall* m_free)(EJ_FreeCtx40* self, void* ptr, u32 size);
};
DECOMP_OFFSET_ASSERT(EJ_FreeCtx40, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(EJ_FreeVtbl40, m_free, 0x10);

// FUNCTION: SpinTires.exe 0x00526670 ?destroy@DynArrYJ_00526670@exe_j@@QAEXPAUEJ_FreeCtx40@@@Z size=57
namespace exe_j {
struct DynArrYJ_00526670 {
    void* m_data;   // +0x00
    int m_size;     // +0x04
    u32 m_cap;      // +0x08
    void destroy(EJ_FreeCtx40* ctx);
};
DECOMP_OFFSET_ASSERT(DynArrYJ_00526670, m_cap, 0x08);
void DynArrYJ_00526670::destroy(EJ_FreeCtx40* ctx) {
    u32 cap = m_cap; m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        ctx->m_vtbl->m_free(ctx, m_data, (cap & 0x3fffffffu) * 16u);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}
}

struct EJ_AgAlloc40 {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void* Realloc(u32* inout);
    virtual void Free(void* ptr, u32 size);
};
extern "C" u32 g_EJ_Ag_00C9D034;

struct EJ_AgRelVec40 {
    void* m_data;   // +0x00
    u32 m_count;    // +0x04
    u32 m_cap;      // +0x08
    void Release();
};
DECOMP_OFFSET_ASSERT(EJ_AgRelVec40, m_count, 0x04);
DECOMP_OFFSET_ASSERT(EJ_AgRelVec40, m_cap, 0x08);

void EJ_AgRelVec40::Release() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((EJ_AgAlloc40*)&g_EJ_Ag_00C9D034)->Free(m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

extern "C" s32 g_EJ_CB5790;       // 0x00cb5790
extern "C" s32 g_EJ_VtC532F4;     // 0x00c532f4
extern "C" void __cdecl FUN_00a92530(s32** slot);
extern "C" void __cdecl FUN_0051a590();

#define W40J_PURECALL_BODY(G, VT) \
    s32* slot = 0;                \
    (G) = (s32)&(VT);             \
    slot = (s32*)&(G);            \
    FUN_00a92530(&slot);          \
    FUN_0051a590();

// FUNCTION: SpinTires.exe 0x00526cf0 _FUN_00526cf0 size=37
// RELOC: 0x7 DIR32 _g_EJ_CB5790
// RELOC: 0xb DIR32 _g_EJ_VtC532F4
// RELOC: 0x13 DIR32 _g_EJ_CB5790
// RELOC: 0x18 REL32 _FUN_00a92530
// RELOC: 0x1d REL32 _FUN_0051a590
extern "C" void __cdecl FUN_00526cf0() { W40J_PURECALL_BODY(g_EJ_CB5790, g_EJ_VtC532F4) }
#undef W40J_PURECALL_BODY

// FUNCTION: SpinTires.exe 0x005269c0 _FUN_005269c0 size=91
// RELOC: 0x37 DIR32 _g_EJ_Ag_00C9D034
// RELOC: 0x40 DIR32 _g_EJ_Ag_00C9D034
extern "C" void __cdecl FUN_005269c0(void* base, int count) {
    for (int i = count - 1; i >= 0; --i) {
        ((EJ_AgRelVec40*)((u8*)base + i * 0xc))->Release();
    }
}

struct EJ_AgArrayClear40 {
    void* m_data;   // +0x00
    int m_count;    // +0x04
    void Clear();
};
DECOMP_OFFSET_ASSERT(EJ_AgArrayClear40, m_count, 0x04);

// FUNCTION: SpinTires.exe 0x005268c0 ?Clear@EJ_AgArrayClear40@@QAEXXZ size=105
// RELOC: 0x37 DIR32 _g_EJ_Ag_00C9D034
// RELOC: 0x40 DIR32 _g_EJ_Ag_00C9D034
void EJ_AgArrayClear40::Clear() {
    int i = m_count - 1;
    if (i >= 0) {
        EJ_AgRelVec40* e = (EJ_AgRelVec40*)((u8*)m_data + i * 0xc);
        do {
            e->Release();
            --i;
            e = (EJ_AgRelVec40*)((u8*)e - 0xc);
        } while (i >= 0);
    }
    m_count = 0;
}

// Wave 40 blocked near-matches: 0x00524fe0 / 0x00525280 / 0x005255b0 /
//   0x00525980 (37 B each) reach 98.2% MATCH via hoisted `v`/`fn` locals;
//   first diff at 0x0f `mov eax,[ecx]` vs target `mov edx,[ecx]` (C2 ECX/EDX
//   coloring wall, invariant under 6 hoisting/ABI spellings).
//   0x005268c0 (105 B, 65.7% MATCH) is a W30-era LTCG-ABI/register-coloring
//   wall; first diff at 0x00 target `push ebp; mov ebp,ecx` (EBP as `this`,
//   LTCG zero constant held in EBX across the loop) vs single-TU
//   `push ecx; mov edi,[ecx+4]`; invariant under zero-local/parameter shapes.
//   The 540 x 7 B `push ecx; mov al,[esp+3]; pop ecx; ret` bodies across
//   exe_a..exe_l are /OPT:ICF copies of 0x005243e0 [45.0%, 7 B] (register/
//   schedule wall: high byte of ECX via stack spill), already documented
//   above in the W28/W30 notes.

namespace exe_j {

struct EJ_AgTag3 {};
struct EJ_AgTag4 {};

// Nested vector clear (143 B): exact twin of 0x00891720
// (AkVecVec<4, true, AkTag3> in exe_ak.cpp).
template <unsigned InnerScale, bool RevInner, typename Tag>
struct EJ_AgVecVec {
    EJ_AgRelVec40* m_base;      // +0x00
    s32 m_count;                // +0x04
    u32 m_cap;                  // +0x08
    void Clear();
};
typedef EJ_AgVecVec<4, true, EJ_AgTag3> EJ_AgVecVecCheck;
DECOMP_OFFSET_ASSERT(EJ_AgVecVecCheck, m_cap, 0x08);

template <unsigned InnerScale, bool RevInner, typename Tag>
void EJ_AgVecVec<InnerScale, RevInner, Tag>::Clear() {
    EJ_AgRelVec40* base = m_base;
    s32 n = m_count - 1;
    s32 zero = 0;
    for (s32 i = n; i >= zero; --i) {
        EJ_AgRelVec40* s = &base[i];
        s->m_count = zero;
        if (!(s->m_cap & 0x80000000u)) {
            u32 cap = s->m_cap & 0x3fffffffu;
            ((EJ_AgAlloc40*)&g_EJ_Ag_00C9D034)->Free(s->m_data, RevInner ? InnerScale * cap : cap * InnerScale);
        }
        s->m_data = (void*)zero;
        s->m_cap = 0x80000000u;
    }
    m_count = zero;
    if (!(m_cap & 0x80000000u)) {
        ((EJ_AgAlloc40*)&g_EJ_Ag_00C9D034)->Free(m_base, (m_cap & 0x3fffffffu) * 12);
    }
    m_base = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00526250 ?Clear@?$EJ_AgVecVec@$03$00UEJ_AgTag3@exe_j@@@exe_j@@QAEXXZ size=143
// RELOC: 0x37 DIR32 _g_EJ_Ag_00C9D034
// RELOC: 0x40 DIR32 _g_EJ_Ag_00C9D034
// RELOC: 0x66 DIR32 _g_EJ_Ag_00C9D034
// RELOC: 0x7c DIR32 _g_EJ_Ag_00C9D034
template void EJ_AgVecVec<4, true, EJ_AgTag3>::Clear();
// FUNCTION: SpinTires.exe 0x00526560 ?Clear@?$EJ_AgVecVec@$03$00UEJ_AgTag4@exe_j@@@exe_j@@QAEXXZ size=143
// RELOC: 0x37 DIR32 _g_EJ_Ag_00C9D034
// RELOC: 0x40 DIR32 _g_EJ_Ag_00C9D034
// RELOC: 0x66 DIR32 _g_EJ_Ag_00C9D034
// RELOC: 0x7c DIR32 _g_EJ_Ag_00C9D034
template void EJ_AgVecVec<4, true, EJ_AgTag4>::Clear();

} // namespace exe_j
