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
