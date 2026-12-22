#include "exe/exe_r.h"

// ---------------------------------------------------------------------------
// Referenced globals (SpinTires.exe base 0x00400000; addresses pinned by the
// // RELOC: annotations). The exe has no PE .reloc section, so every data
// reference is a raw immediate in the target and must be pinned explicitly.
// ---------------------------------------------------------------------------
extern "C" u32 g_exe_r_TlsIndex;     // SpinTires.exe 0x00cba834 (TLS slot index)
extern "C" u32 g_exe_r_alloc[];      // SpinTires.exe 0x00c9d034 (global allocator)
extern "C" void* g_VtblR_A[];        // SpinTires.exe 0x00bf4d6c (vtable)
extern "C" void* g_VtblR_B[];        // SpinTires.exe 0x00bf4eb4 (vtable)
extern "C" void* g_VtblR_C[];        // SpinTires.exe 0x00bf4c54 (vtable)

namespace exe_r {

// FUNCTION: SpinTires.exe 0x006204e0 ?Get@IdentA@exe_r@@QAEPAXXZ size=3
void* IdentA::Get() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00621180 ?Get@IdentB@exe_r@@QAEPAXXZ size=3
void* IdentB::Get() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00621790 ?Get@IdentC@exe_r@@QAEPAXXZ size=3
void* IdentC::Get() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00622310 ?Get@IdentD@exe_r@@QAEPAXXZ size=3
void* IdentD::Get() {
    return this;
}

// FUNCTION: SpinTires.exe 0x00631830 ?DoNothing@EmptyT@exe_r@@QAEXXZ size=1
void EmptyT::DoNothing() {
}

// FUNCTION: SpinTires.exe 0x00621d50 ?GetField24@exe_r@@YAIPAUObj24@1@@Z size=8
u32 __cdecl GetField24(Obj24* obj) {
    return obj->m_value;
}

// FUNCTION: SpinTires.exe 0x00620530 ??0BitsA@exe_r@@QAE@PBI@Z size=24
BitsA::BitsA(const u32* packed) {
    u32 v = *packed;
    m_flags = v & 3;
    m_value = v & ~3u;
}

// FUNCTION: SpinTires.exe 0x00620920 ??0BitsB@exe_r@@QAE@PBI@Z size=24
BitsB::BitsB(const u32* packed) {
    u32 v = *packed;
    m_flags = v & 3;
    m_value = v & ~3u;
}

// FUNCTION: SpinTires.exe 0x006226e0 ??0BitsC@exe_r@@QAE@I@Z size=22
BitsC::BitsC(u32 packed) {
    m_flags = packed & 3;
    m_value = packed & ~3u;
}

// FUNCTION: SpinTires.exe 0x00622ee0 ??0BitsD@exe_r@@QAE@I@Z size=22
BitsD::BitsD(u32 packed) {
    m_flags = packed & 3;
    m_value = packed & ~3u;
}

// FUNCTION: SpinTires.exe 0x00622c00 ?IsEmpty@TabIdxA@exe_r@@QBE_NXZ size=18
bool TabIdxA::IsEmpty() const {
    return (m_table[m_index + 5] & ~3u) == 0;
}

// FUNCTION: SpinTires.exe 0x00622c20 ?IsNotEmpty@TabIdxB@exe_r@@QBE_NXZ size=19
bool TabIdxB::IsNotEmpty() const {
    return (m_table[m_index + 5] & ~3u) != 0;
}

// FUNCTION: SpinTires.exe 0x006315d0 ?IsEmpty@TabIdxC@exe_r@@QBE_NXZ size=18
bool TabIdxC::IsEmpty() const {
    return (m_table[m_index + 5] & ~3u) == 0;
}

// FUNCTION: SpinTires.exe 0x006315f0 ?IsNotEmpty@TabIdxD@exe_r@@QBE_NXZ size=19
bool TabIdxD::IsNotEmpty() const {
    return (m_table[m_index + 5] & ~3u) != 0;
}

// FUNCTION: SpinTires.exe 0x00622c40 ??0TriA@exe_r@@QAE@XZ size=13
TriA::TriA() {
    m_first = 0;
    m_count = 0;
    m_cap = 0;
}

// FUNCTION: SpinTires.exe 0x00622c50 ??0TriB@exe_r@@QAE@XZ size=13
TriB::TriB() {
    m_first = 0;
    m_count = 0;
    m_cap = 0;
}

// FUNCTION: SpinTires.exe 0x00623b50 ??0TriC@exe_r@@QAE@XZ size=13
TriC::TriC() {
    m_first = 0;
    m_count = 0;
    m_cap = 0;
}

// FUNCTION: SpinTires.exe 0x00623b60 ??0TriD@exe_r@@QAE@XZ size=13
TriD::TriD() {
    m_first = 0;
    m_count = 0;
    m_cap = 0;
}

// FUNCTION: SpinTires.exe 0x006206a0 ??0VecN1@exe_r@@QAE@XZ size=23
VecN1::VecN1() {
    m_first = 0;
    m_count = 0;
    m_cap = 0xffffffff;
}

// FUNCTION: SpinTires.exe 0x006206c0 ??0VecN2@exe_r@@QAE@XZ size=23
VecN2::VecN2() {
    m_first = 0;
    m_count = 0;
    m_cap = 0xffffffff;
}

// FUNCTION: SpinTires.exe 0x0062a550 ??0VecN3@exe_r@@QAE@XZ size=23
VecN3::VecN3() {
    m_first = 0;
    m_count = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0062a6b0 ??0VecN4@exe_r@@QAE@XZ size=23
VecN4::VecN4() {
    m_first = 0;
    m_count = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00623b40 ??0PairA@exe_r@@QAE@XZ size=16
PairA::PairA() {
    m_first = 0;
    m_last = 0;
}

// FUNCTION: SpinTires.exe 0x00621ab0 ?PopBack@Vec8@exe_r@@QAEPAIXZ size=14
u32* Vec8::PopBack() {
    u32* p = &m_first[(m_count - 1) * 2];
    --m_count;
    return p;
}

// FUNCTION: SpinTires.exe 0x006234d0 ??0SmallVec16A@exe_r@@QAE@I@Z size=24
SmallVec16A::SmallVec16A(u32 count) {
    m_first = m_inline;
    m_count = count;
    m_cap = 0x80000010;
}

// FUNCTION: SpinTires.exe 0x00623940 ??0SmallVec16B@exe_r@@QAE@I@Z size=24
SmallVec16B::SmallVec16B(u32 count) {
    m_first = m_inline;
    m_count = count;
    m_cap = 0x80000002;
}

// FUNCTION: SpinTires.exe 0x006238e0 ??0SmallVec32A@exe_r@@QAE@I@Z size=24
SmallVec32A::SmallVec32A(u32 count) {
    m_first = m_inline;
    m_count = count;
    m_cap = 0x80000020;
}

// FUNCTION: SpinTires.exe 0x00631760 ??0SmallVec64A@exe_r@@QAE@I@Z size=24
SmallVec64A::SmallVec64A(u32 count) {
    m_first = m_inline;
    m_count = count;
    m_cap = 0x80000040;
}

// FUNCTION: SpinTires.exe 0x00632680 ??0SmallVec16C@exe_r@@QAE@XZ size=22
SmallVec16C::SmallVec16C() {
    m_first = m_inline;
    m_count = 0;
    m_cap = 0x80000002;
}

// FUNCTION: SpinTires.exe 0x00638bf0 ??0SmallVec16D@exe_r@@QAE@XZ size=22
SmallVec16D::SmallVec16D() {
    m_first = m_inline;
    m_count = 0;
    m_cap = 0x80000010;
}

// FUNCTION: SpinTires.exe 0x00638cf0 ??0SmallVec2A@exe_r@@QAE@I@Z size=33
SmallVec2A::SmallVec2A(u32 value) {
    m_count = 0;
    m_first = m_inline;
    m_cap = 0x80000002;
    m_first[m_count++] = value;
}

// FUNCTION: SpinTires.exe 0x00638d20 ??0SmallVec2B@exe_r@@QAE@I@Z size=33
SmallVec2B::SmallVec2B(u32 value) {
    m_count = 0;
    m_first = m_inline;
    m_cap = 0x80000002;
    m_first[m_count++] = value;
}

// Residue: target `mov byte ptr [eax], 0x0` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x0063ac50 ??0SmallVec2C@exe_r@@QAE@XZ size=26
SmallVec2C::SmallVec2C() {
    m_flag = 0;
    m_first = m_inline;
    m_count = 0;
    m_cap = 0x80000002;
}

// FUNCTION: SpinTires.exe 0x00622bb0 ?Get@TabGetA@exe_r@@QBE?AUBitPair@2@XZ size=29
BitPair TabGetA::Get() const {
    u32 v = m_table[m_index + 5];
    BitPair r;
    r.m_flags = v & 3;
    r.m_value = v & ~3u;
    return r;
}

// FUNCTION: SpinTires.exe 0x0062a830 ?Get@TabGetB@exe_r@@QBE?AUBitPair@2@XZ size=29
BitPair TabGetB::Get() const {
    u32 v = m_table[m_index + 5];
    BitPair r;
    r.m_flags = v & 3;
    r.m_value = v & ~3u;
    return r;
}

// Residue: target `and edx, 0x3` vs base `and edx, 0xfffffffc` (referent).
// FUNCTION: SpinTires.exe 0x00622bd0 ?Get@TabGetC@exe_r@@QBEXPAUBitPair@2@@Z size=42
void TabGetC::Get(BitPair* out) const {
    u32 v = m_table[m_index + 5];
    out->m_value = v & ~3u;
    out->m_flags = (9 >> ((v & 3) * 2)) & 3;
}

// Residue: target `and edx, 0x3` vs base `and edx, 0xfffffffc` (referent).
// FUNCTION: SpinTires.exe 0x00623aa0 ?Get@TabGetD@exe_r@@QBEXPAUBitPair@2@@Z size=42
void TabGetD::Get(BitPair* out) const {
    u32 v = m_table[m_index + 5];
    out->m_value = v & ~3u;
    out->m_flags = (9 >> ((v & 3) * 2)) & 3;
}

// Residue: target `and edx, 0x3` vs base `and edx, 0xfffffffc` (referent).
// FUNCTION: SpinTires.exe 0x00632590 ?Get@TabGetE@exe_r@@QBEXPAUBitPair@2@@Z size=42
void TabGetE::Get(BitPair* out) const {
    u32 v = m_table[m_index + 5];
    out->m_value = v & ~3u;
    out->m_flags = (0x12 >> ((v & 3) * 2)) & 3;
}

// Residue: target `and edx, 0x3` vs base `and edx, 0xfffffffc` (referent).
// FUNCTION: SpinTires.exe 0x006325c0 ?Get@TabGetF@exe_r@@QBEXPAUBitPair@2@@Z size=42
void TabGetF::Get(BitPair* out) const {
    u32 v = m_table[m_index + 5];
    out->m_value = v & ~3u;
    out->m_flags = (9 >> ((v & 3) * 2)) & 3;
}

// Residue: target `mov edx, [ecx]` vs base `mov eax, ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x00623ad0 ?Get@TabGetG@exe_r@@QBE?AUBitPair@2@XZ size=43
BitPair TabGetG::Get() const {
    u32 v = m_table[((0x12 >> (m_index * 2)) & 3) + 5];
    BitPair r;
    r.m_value = v & ~3u;
    r.m_flags = v & 3;
    return r;
}

// Residue: target `mov edx, [ecx]` vs base `mov eax, ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x006325f0 ?Get@TabGetH@exe_r@@QBE?AUBitPair@2@XZ size=43
BitPair TabGetH::Get() const {
    u32 v = m_table[((0x12 >> (m_index * 2)) & 3) + 5];
    BitPair r;
    r.m_value = v & ~3u;
    r.m_flags = v & 3;
    return r;
}

// Residue: target `mov edx, [ecx]` vs base `mov eax, ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x00632620 ?Get@TabGetI@exe_r@@QBE?AUBitPair@2@XZ size=43
BitPair TabGetI::Get() const {
    u32 v = m_table[((9 >> (m_index * 2)) & 3) + 5];
    BitPair r;
    r.m_value = v & ~3u;
    r.m_flags = v & 3;
    return r;
}

// FUNCTION: SpinTires.exe 0x00621a50 ?Normalize@Packed30A@exe_r@@QAEXXZ size=37
void Packed30A::Normalize() {
    u32 v = m_table[m_index + 5];
    m_table = (u32*)(v & ~3u);
    m_index = (9 >> ((v & 3) * 2)) & 3;
}

// FUNCTION: SpinTires.exe 0x00621a80 ?Next@Packed30B@exe_r@@QAEXXZ size=40
void Packed30B::Next() {
    m_index = (0x12 >> (m_index * 2)) & 3;
    u32 v = m_table[m_index + 5];
    m_index = v & 3;
    m_table = (u32*)(v & ~3u);
}

// Residue: target `mov eax, [ecx+0x4]` vs base `mov edx, [ecx]` (referent).
// FUNCTION: SpinTires.exe 0x00623020 ?Release@FreeListA@exe_r@@QAEXXZ size=46
void FreeListA::Release() {
    u32 v = m_table[m_index + 5];
    if ((v & ~3u) != 0) {
        FreeNode* node = (FreeNode*)(v & ~3u);
        node->m_links[v & 3] = 0;
    }
    m_table[m_index + 5] = 0;
}

// Residue: target `je short 0x24` vs base `jne short 0x19` (control-flow).
// FUNCTION: SpinTires.exe 0x0062a450 ?SameOwner@exe_r@@YG_NPAXPAUTabGetC@1@@Z size=44
bool __stdcall SameOwner(void* unused, TabGetC* tab) {
    u32 v = tab->m_table[tab->m_index + 5];
    if ((v & ~3u) == 0) {
        return true;
    }
    if (((OwnerObj*)(v & ~3u))->m_owner == ((OwnerObj*)tab->m_table)->m_owner) {
        return true;
    }
    return false;
}

// Residue: target `push edi` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x006217e0 ?Clear@LoopClearA@exe_r@@QAEXXZ size=38
void LoopClearA::Clear() {
    for (s32 i = 0; i < m_count; ++i) {
        m_first[i].m_count = 0;
    }
    m_tail = 0;
}

// FUNCTION: SpinTires.exe 0x006219f0 ?ClearTriA@exe_r@@YAXPAUElem12@1@H@Z size=46
void __cdecl ClearTriA(Elem12* p, int n) {
    if (n <= 0) {
        return;
    }
    do {
        if (p != 0) {
            p->m_first = 0;
            p->m_count = 0;
            p->m_cap = 0x80000000;
        }
        ++p;
    } while (--n);
}

// FUNCTION: SpinTires.exe 0x00621a20 ?ClearTriB@exe_r@@YAXPAUElem12@1@H@Z size=46
void __cdecl ClearTriB(Elem12* p, int n) {
    if (n <= 0) {
        return;
    }
    do {
        if (p != 0) {
            p->m_first = 0;
            p->m_count = 0;
            p->m_cap = 0x80000000;
        }
        ++p;
    } while (--n);
}

// FUNCTION: SpinTires.exe 0x00622630 ?ClearTriC@exe_r@@YAXPAUElem12@1@H@Z size=46
void __cdecl ClearTriC(Elem12* p, int n) {
    if (n <= 0) {
        return;
    }
    do {
        if (p != 0) {
            p->m_first = 0;
            p->m_count = 0;
            p->m_cap = 0x80000000;
        }
        ++p;
    } while (--n);
}

// Residue: target `<nop>` vs base `lea edx, [eax+0x10]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0063caa0 ??0Pair2@exe_r@@QAE@XZ size=41
// Residue: target `mov edx, [esp+0x4]` vs base `mov ecx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00620590 ?Call@WrapA@exe_r@@QAEXII@Z size=23
// RELOC: 0xb DIR32 _g_exe_r_alloc
// RELOC: 0x10 REL32 _FUN_006153c0@12
void WrapA::Call(u32 a, u32 b) {
    FUN_006153c0(g_exe_r_alloc, a, b);
}

// Residue: target `mov edx, [esp+0x4]` vs base `mov ecx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006205b0 ?Call@WrapB@exe_r@@QAEXII@Z size=23
// RELOC: 0xb DIR32 _g_exe_r_alloc
// RELOC: 0x10 REL32 _FUN_00615250@12
void WrapB::Call(u32 a, u32 b) {
    FUN_00615250(g_exe_r_alloc, a, b);
}

// Residue: target `mov edx, [esp+0x4]` vs base `mov ecx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00620900 ?Call@WrapC@exe_r@@QAEXII@Z size=23
// RELOC: 0xb DIR32 _g_exe_r_alloc
// RELOC: 0x10 REL32 _FUN_00616370@12
void WrapC::Call(u32 a, u32 b) {
    FUN_00616370(g_exe_r_alloc, a, b);
}

// FUNCTION: SpinTires.exe 0x00620c20 ?ForwardA@exe_r@@YAXPAXH0@Z size=32
// RELOC: 0x18 REL32 _FUN_00616b80
void __cdecl ForwardA(void* a, int n, void* p) {
    if (n > 1) {
        FUN_00616b80(a, 0, n - 1, p);
    }
}

// FUNCTION: SpinTires.exe 0x00620da0 ?ForwardB@exe_r@@YAXPAXH0@Z size=32
// RELOC: 0x18 REL32 _FUN_00616ca0
void __cdecl ForwardB(void* a, int n, void* p) {
    if (n > 1) {
        FUN_00616ca0(a, 0, n - 1, p);
    }
}

// FUNCTION: SpinTires.exe 0x00620550 ?Reserve@Vec8B@exe_r@@QAEHH@Z size=49
// RELOC: 0x1d DIR32 _g_exe_r_alloc
// RELOC: 0x22 REL32 _FUN_005973d0
int Vec8B::Reserve(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) {
            cap = n;
        }
        return FUN_005973d0(g_exe_r_alloc, this, cap, 8);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00620800 ?Reserve@Vec4F@exe_r@@QAEHH@Z size=49
// RELOC: 0x1d DIR32 _g_exe_r_alloc
// RELOC: 0x22 REL32 _FUN_005973d0
int Vec4F::Reserve(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) {
            cap = n;
        }
        return FUN_005973d0(g_exe_r_alloc, this, cap, 4);
    }
    return 0;
}

// Residue: target `mov esi, [eax+0x10]` vs base `mov ecx, [edx+0x10]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00621740 ??4PackedBits@exe_r@@QAEAAU01@ABU01@@Z size=65
PackedBits& PackedBits::operator=(const PackedBits& o) {
    m_d8 = o.m_d8;
    m_dC = o.m_dC;
    m_f0 = o.m_f0;
    m_f1 = o.m_f1;
    m_f2 = o.m_f2;
    return *this;
}

// Residue: target `<nop>` vs base `mov esi, [edx+eax*0x4+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00621b00 ?Cross@exe_r@@YAHPAUOrient@1@PAUVec2i@1@@Z size=75
s32 __cdecl Cross(Orient* o, Vec2i* p) {
    Vec2i* a = o->m_table[o->m_index + 2];
    Vec2i* b = o->m_table[((9 >> (o->m_index * 2)) & 3) + 2];
    return (b->m_x - a->m_x) * (p->m_y - a->m_y) -
           (b->m_y - a->m_y) * (p->m_x - a->m_x);
}

// FUNCTION: SpinTires.exe 0x00620a80 ?Pop@OwnerA@exe_r@@QAEXPAUNodeA@2@@Z size=58
// RELOC: 0x33 REL32 _FUN_00611360@4
void OwnerA::Pop(NodeA* n) {
    NodeA* next = n->m_next;
    NodeA* prev = n->m_prev;
    if (next != 0) {
        next->m_prev = prev;
    }
    if (prev != 0) {
        prev->m_next = next;
    } else {
        m_head = next;
    }
    m_count += -1;
    InnerA* owner = n->m_owner;
    if ((owner->m_refs += -1) == 0) {
        FUN_00611360(owner);
    }
}

// FUNCTION: SpinTires.exe 0x00620ac0 ?Pop@OwnerB@exe_r@@QAEXPAUNodeB@2@@Z size=58
// RELOC: 0x33 REL32 _FUN_006113c0@4
void OwnerB::Pop(NodeB* n) {
    NodeB* next = n->m_next;
    NodeB* prev = n->m_prev;
    if (next != 0) {
        next->m_prev = prev;
    }
    if (prev != 0) {
        prev->m_next = next;
    } else {
        m_head = next;
    }
    m_count += -1;
    InnerB* owner = n->m_owner;
    if ((owner->m_refs += -1) == 0) {
        FUN_006113c0(owner);
    }
}

// FUNCTION: SpinTires.exe 0x00621810 ?Pop@OwnerC@exe_r@@QAEXPAUNodeC@2@@Z size=58
// RELOC: 0x33 REL32 _FUN_00611a40@4
void OwnerC::Pop(NodeC* n) {
    NodeC* next = n->m_next;
    NodeC* prev = n->m_prev;
    if (next != 0) {
        next->m_prev = prev;
    }
    if (prev != 0) {
        prev->m_next = next;
    } else {
        m_head = next;
    }
    m_count += -1;
    InnerC* owner = n->m_owner;
    if ((owner->m_refs += -1) == 0) {
        FUN_00611a40(owner);
    }
}

// FUNCTION: SpinTires.exe 0x00621850 ?Pop@OwnerD@exe_r@@QAEXPAUNodeD@2@@Z size=58
// RELOC: 0x33 REL32 _FUN_00611aa0@4
void OwnerD::Pop(NodeD* n) {
    NodeD* next = n->m_next;
    NodeD* prev = n->m_prev;
    if (next != 0) {
        next->m_prev = prev;
    }
    if (prev != 0) {
        prev->m_next = next;
    } else {
        m_head = next;
    }
    m_count += -1;
    InnerD* owner = n->m_owner;
    if ((owner->m_refs += -1) == 0) {
        FUN_00611aa0(owner);
    }
}

// FUNCTION: SpinTires.exe 0x00621200 ?Destroy@DelA@exe_r@@QAEPAU12@I@Z size=47
// RELOC: 0xa DIR32 _g_VtblR_C
// RELOC: 0x11 DIR32 _g_exe_r_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DelA* DelA::Destroy(u32 flags) {
    m_vptr = g_VtblR_C;
    if (flags & 1) {
        Heap* heap = (Heap*)TlsGetValue(g_exe_r_TlsIndex);
        heap->m_alloc->Release(this, 8);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00621390 ?Release@RelA@exe_r@@QAEXPAUAlloc2@2@@Z size=60
void RelA::Release(Alloc2* a) {
    u32 cap = m_cap;
    m_count = 0;
    if ((cap & 0x80000000u) == 0) {
        a->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00621620 ?Release@RelB@exe_r@@QAEXPAUAlloc2@2@@Z size=58
void RelB::Release(Alloc2* a) {
    u32 cap = m_cap;
    m_count = 0;
    if ((cap & 0x80000000u) == 0) {
        a->Deallocate(m_first, (cap & 0x3fffffffu) * 4);
    }
    m_first = 0;
    m_cap = 0x80000000;
}

Pair2::Pair2() {
    m_flagA = 0;
    m_firstA = m_inlineA;
    m_countA = 0;
    m_capA = 0x80000002;
    m_flagB = 0;
    m_firstB = m_inlineB;
    m_countB = 0;
    m_capB = 0x80000002;
}

// Residue: target `mov edx, [esi]` vs base `mov eax, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006205d0 ?Push@Vec4A@exe_r@@QAEXPBI@Z size=55
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4A::Push(const u32* v) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, 4);
    }
    m_first[m_count++] = *v;
}

// FUNCTION: SpinTires.exe 0x00620640 ?MakeRoom@Vec8A@exe_r@@QAEPAUElem8@2@XZ size=46
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
Elem8* Vec8A::MakeRoom() {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, 8);
    }
    return &m_first[m_count++];
}

// FUNCTION: SpinTires.exe 0x00620670 ?MakeRoom@Vec70A@exe_r@@QAEPAUElem70@2@XZ size=48
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
Elem70* Vec70A::MakeRoom() {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, 0x70);
    }
    return &m_first[m_count++];
}

// Residue: target `mov edx, [esi]` vs base `mov eax, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006206e0 ?Push@Vec4B@exe_r@@QAEXPBI@Z size=55
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4B::Push(const u32* v) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, 4);
    }
    m_first[m_count++] = *v;
}

// Residue: target `mov edx, [esi]` vs base `mov eax, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006207c0 ?Push@Vec4C@exe_r@@QAEXPBM@Z size=55
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4C::Push(const float* v) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, 4);
    }
    m_first[m_count++] = *(const u32*)v;
}

// Residue: target `mov edx, [esi]` vs base `mov eax, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00620840 ?Push@Vec4D@exe_r@@QAEXPBI@Z size=55
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4D::Push(const u32* v) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, 4);
    }
    m_first[m_count++] = *v;
}

// FUNCTION: SpinTires.exe 0x00620880 ?MakeRoom@Vec32A@exe_r@@QAEPAUElem32@2@XZ size=48
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
Elem32* Vec32A::MakeRoom() {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, 0x20);
    }
    return &m_first[m_count++];
}

// Residue: target `mov edx, [esi]` vs base `mov eax, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006208c0 ?Push@Vec4E@exe_r@@QAEXPBI@Z size=55
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4E::Push(const u32* v) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, 4);
    }
    m_first[m_count++] = *v;
}

// FUNCTION: SpinTires.exe 0x0062a520 ??0MultiVecA@exe_r@@QAE@PAI@Z size=36
MultiVecA::MultiVecA(u32* value) {
    m_f0 = value;
    m_c4 = 0;
    m_cap8 = 0;
    m_capC = 0x80000000;
    m_c10 = 0;
    m_c14 = 0;
    m_cap18 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0062a5b0 ??0VtObjA@exe_r@@QAE@XZ size=38
// RELOC: 0xf DIR32 _g_VtblR_A
VtObjA::VtObjA() {
    m_w6 = 1;
    m_vptr = g_VtblR_A;
    m_d8 = 0;
    m_dC = 0;
    m_d10 = 0;
    m_d18 = 0;
    m_d1C = 0;
    m_d20 = 0;
}

// FUNCTION: SpinTires.exe 0x00639070 ??0VtObjB@exe_r@@QAE@XZ size=38
// RELOC: 0xf DIR32 _g_VtblR_B
VtObjB::VtObjB() {
    m_w6 = 1;
    m_vptr = g_VtblR_B;
    m_d8 = 0;
    m_dC = 0;
    m_d10 = 0;
    m_d18 = 0;
    m_d1C = 0;
    m_d20 = 0;
}

// FUNCTION: SpinTires.exe 0x00638cd0 ?Destroy@GuardA@exe_r@@QAEPAU12@XZ size=17
// RELOC: 0x9 REL32 @FUN_006313f0@4
GuardA* GuardA::Destroy() {
    if (m_ptr != 0) {
        FUN_006313f0(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00638e60 ?Method@SubObjA@exe_r@@QAEXXZ size=11
// RELOC: 0x7 REL32 @FUN_00631780@4
void SubObjA::Method() {
    FUN_00631780((u8*)this + 0x23C);
}

// FUNCTION: SpinTires.exe 0x006230b0 ?ReleaseBlockA@exe_r@@YAXPAUBlock@1@@Z size=35
// RELOC: 0x1 DIR32 _g_exe_r_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void __cdecl ReleaseBlockA(Block* block) {
    Heap* heap = (Heap*)TlsGetValue(g_exe_r_TlsIndex);
    heap->m_alloc->Release(block, block->m_size);
}

// FUNCTION: SpinTires.exe 0x0063b0c0 ?ReleaseBlockB@exe_r@@YAXPAUBlock@1@@Z size=35
// RELOC: 0x1 DIR32 _g_exe_r_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void __cdecl ReleaseBlockB(Block* block) {
    Heap* heap = (Heap*)TlsGetValue(g_exe_r_TlsIndex);
    heap->m_alloc->Release(block, block->m_size);
}

} // namespace exe_r

// ---------------------------------------------------------------------------
// Not reconstructed (documented residue).
//
// This unit covers 82 of the 343 functions in 0x00620000..0x0063ffff. The
// remaining functions are mostly allocator/vector instantiations of the same
// templates seen above, either with LTCG custom-register conventions or with
// callees outside the unit. The annotated functions below are near misses;
// each differs only in register assignment or scheduling, not in structure:
//
//   0x0063ac50  SmallVec2C ctor   59.6%  `lea ecx,[eax+0x10]` is scheduled
//                                       before the flag-byte store
//                                       `mov byte ptr [eax],0` (target keeps
//                                       source order).
//   0x00622bd0  TabGetC::Get     81.3%  target computes the flag mask in edx
//   0x00623aa0  TabGetD::Get     81.3%  before the value mask (ecx); this
//   0x00632590  TabGetE::Get     81.3%  source lets MSVC pick the opposite
//   0x006325c0  TabGetF::Get     81.3%  colouring.
//   0x00623ad0  TabGetG::Get     51.3%  `this` is copied to eax before the two
//   0x006325f0  TabGetH::Get     51.3%  field loads in this build; the target
//   0x00632620  TabGetI::Get     51.3%  consumes ecx directly.
//   0x00623020  FreeListA::Release 57.7%  target stores immediates; this
//                                       build materialises a zero register
//                                       (xor edx,edx) and saves esi.
//   0x0062a450  SameOwner        50.7%
//   0x006217e0  LoopClearA::Clear 77.4%  loop register roles (edi/esi/edx)
//                                       are permuted against the target.
//   0x0063caa0  Pair2 ctor       46.4%  stores are reordered by the
//                                       scheduler (target keeps source order).
//   0x00621740  PackedBits::operator= 95.8%  third bitfield copies mask 3 in
//                                       the target (an overlapping 2-bit view)
//                                       where this source copies mask 0xC.
//   0x00621b00  Cross           68.1%  register colouring of a/b/p.
//   0x00620590  WrapA::Call     98.6%  argument register is ecx here, edx in
//   0x006205b0  WrapB::Call     98.6%  the target.
//   0x00620900  WrapC::Call     98.6%
//   0x006205d0  Vec4A::Push     85.5%  target materialises the slot address
//   0x006206e0  Vec4B::Push     85.5%  in eax because the value load takes
//   0x006207c0  Vec4C::Push     83.0%  edx; this source folds the index into
//   0x00620840  Vec4D::Push     85.5%  the store addressing mode.
//   0x006208c0  Vec4E::Push     85.5%
//
// 0x00621980 (103 B, hash bucket lookup) was examined and left out: the
// entries are chained through their first word and the returned pointer mixes
// the key pointer with the entry index, so the container layout is not yet
// pinned down.
// ---------------------------------------------------------------------------
