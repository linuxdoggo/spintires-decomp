#include <string.h>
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

// FUNCTION: SpinTires.exe 0x0062a450 ?SameOwner@exe_r@@YG_NPAXPAUTabGetC@1@@Z size=44
bool __stdcall SameOwner(void* unused, TabGetC* tab) {
    u32 v = tab->m_table[tab->m_index + 5];
    return (v & ~3u) == 0 ||
           ((OwnerObj*)tab->m_table)->m_owner == ((OwnerObj*)(v & ~3u))->m_owner;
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
// FUNCTION: SpinTires.exe 0x00620590 ?Call@WrapA@exe_r@@QAEXII@Z size=23
// RELOC: 0xb DIR32 _g_exe_r_alloc
// RELOC: 0x10 REL32 ?Grow@WrapA@exe_r@@QAEXPAXII@Z
void WrapA::Call(u32 a, u32 b) {
    Grow(g_exe_r_alloc, a, b);
}

// FUNCTION: SpinTires.exe 0x006205b0 ?Call@WrapB@exe_r@@QAEXII@Z size=23
// RELOC: 0xb DIR32 _g_exe_r_alloc
// RELOC: 0x10 REL32 ?Grow@WrapB@exe_r@@QAEXPAXII@Z
void WrapB::Call(u32 a, u32 b) {
    Grow(g_exe_r_alloc, a, b);
}

// FUNCTION: SpinTires.exe 0x00620900 ?Call@WrapC@exe_r@@QAEXII@Z size=23
// RELOC: 0xb DIR32 _g_exe_r_alloc
// RELOC: 0x10 REL32 ?Grow@WrapC@exe_r@@QAEXPAXII@Z
void WrapC::Call(u32 a, u32 b) {
    Grow(g_exe_r_alloc, a, b);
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

// FUNCTION: SpinTires.exe 0x00621740 ??4PackedBits@exe_r@@QAEAAU01@ABU01@@Z size=65
PackedBits& PackedBits::operator=(const PackedBits& o) {
    m_d8 = o.m_d8;
    m_dC = o.m_dC;
    m_f0 = o.m_f0;
    m_f1 = o.m_f1;
    m_rest = o.m_rest;
    return *this;
}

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

// Residue: target `<nop>` vs base `lea edx, [eax+0x10]` (register/schedule).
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

// FUNCTION: SpinTires.exe 0x006205d0 ?Push@Vec4A@exe_r@@QAEXPBI@Z size=55
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4A::Push(const u32* v) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, 4);
    }
    s32* slot = (s32*)m_first + m_count;
    s32* const* slotView = &slot;
    **slotView = *(const s32*)v;
    ++m_count;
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

// FUNCTION: SpinTires.exe 0x006206e0 ?Push@Vec4B@exe_r@@QAEXPBI@Z size=55
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4B::Push(const u32* v) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, 4);
    }
    s32* slot = (s32*)m_first + m_count;
    s32* const* slotView = &slot;
    **slotView = *(const s32*)v;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x006207c0 ?Push@Vec4C@exe_r@@QAEXPBM@Z size=55
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4C::Push(const float* v) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, 4);
    }
    float* slot = (float*)m_first + m_count;
    float* const* slotView = &slot;
    **slotView = *v;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x00620840 ?Push@Vec4D@exe_r@@QAEXPBI@Z size=55
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4D::Push(const u32* v) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, 4);
    }
    s32* slot = (s32*)m_first + m_count;
    s32* const* slotView = &slot;
    **slotView = *(const s32*)v;
    ++m_count;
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

// FUNCTION: SpinTires.exe 0x006208c0 ?Push@Vec4E@exe_r@@QAEXPBI@Z size=55
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4E::Push(const u32* v) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, 4);
    }
    s32* slot = (s32*)m_first + m_count;
    s32* const* slotView = &slot;
    **slotView = *(const s32*)v;
    ++m_count;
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

// Global-allocator vector release family (one instantiation per element size
// and container tag). The process-global allocator object sits at 0x00c9d034.
template<int ELEM, int TAG>
void RelVec<ELEM, TAG>::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((Alloc2*)g_exe_r_alloc)->Deallocate(m_first, (cap & 0x3fffffffu) * ELEM);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00620e50 ?Release@?$RelVec@$07$0A@@exe_r@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
template struct RelVec<8, 0>;

// FUNCTION: SpinTires.exe 0x00620e90 ?Release@?$RelVec@$03$00@exe_r@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x28 DIR32 _g_exe_r_alloc
template struct RelVec<4, 1>;

// FUNCTION: SpinTires.exe 0x00620f10 ?Release@?$RelVec@$0EA@$01@exe_r@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
template struct RelVec<64, 2>;

// FUNCTION: SpinTires.exe 0x00620f50 ?Release@?$RelVec@$0HA@$02@exe_r@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
template struct RelVec<112, 3>;

// FUNCTION: SpinTires.exe 0x00620f90 ?Release@?$RelVec@$03$03@exe_r@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x28 DIR32 _g_exe_r_alloc
template struct RelVec<4, 4>;

// FUNCTION: SpinTires.exe 0x00620ff0 ?Release@?$RelVec@$03$04@exe_r@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x28 DIR32 _g_exe_r_alloc
template struct RelVec<4, 5>;

// FUNCTION: SpinTires.exe 0x00621030 ?Release@?$RelVec@$0CA@$05@exe_r@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
template struct RelVec<32, 6>;

// FUNCTION: SpinTires.exe 0x00621070 ?Release@?$RelVec@$03$06@exe_r@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x28 DIR32 _g_exe_r_alloc
template struct RelVec<4, 7>;

// FUNCTION: SpinTires.exe 0x006217a0 ?Release@?$RelVec@$07$07@exe_r@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
template struct RelVec<8, 8>;

// FUNCTION: SpinTires.exe 0x00621ac0 ?Release@?$RelVec@$07$08@exe_r@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
template struct RelVec<8, 9>;

// FUNCTION: SpinTires.exe 0x00621d60 ?Release@?$RelVec@$0BE@$09@exe_r@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_r_alloc
// RELOC: 0x2b DIR32 _g_exe_r_alloc
template struct RelVec<20, 10>;

// FUNCTION: SpinTires.exe 0x00621da0 ?Release@?$RelVec@$07$0L@@exe_r@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
template struct RelVec<8, 11>;

// FUNCTION: SpinTires.exe 0x006225f0 ?Release@?$RelVec@$0BA@$0M@@exe_r@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
template struct RelVec<16, 12>;

// FUNCTION: SpinTires.exe 0x00623490 ?Release@?$RelVec@$07$0N@@exe_r@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
template struct RelVec<8, 13>;

// FUNCTION: SpinTires.exe 0x006234f0 ?Release@?$RelVec@$03$0O@@exe_r@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x28 DIR32 _g_exe_r_alloc
template struct RelVec<4, 14>;

// FUNCTION: SpinTires.exe 0x00623530 ?Release@?$RelVec@$0EA@$0P@@exe_r@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
template struct RelVec<64, 15>;

// FUNCTION: SpinTires.exe 0x00623570 ?Release@?$RelVec@$0HA@$0BA@@exe_r@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
template struct RelVec<112, 16>;

// FUNCTION: SpinTires.exe 0x00623800 ?Release@?$RelVec@$03$0BB@@exe_r@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x28 DIR32 _g_exe_r_alloc
template struct RelVec<4, 17>;

// FUNCTION: SpinTires.exe 0x00623840 ?Release@?$RelVec@$03$0BC@@exe_r@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x28 DIR32 _g_exe_r_alloc
template struct RelVec<4, 18>;

// FUNCTION: SpinTires.exe 0x00623900 ?Release@?$RelVec@$0CA@$0BD@@exe_r@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
template struct RelVec<32, 19>;

// FUNCTION: SpinTires.exe 0x00623960 ?Release@?$RelVec@$03$0BE@@exe_r@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x28 DIR32 _g_exe_r_alloc
template struct RelVec<4, 20>;

// FUNCTION: SpinTires.exe 0x00623b00 ?Release@?$RelVec@$07$0BF@@exe_r@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
template struct RelVec<8, 21>;

// FUNCTION: SpinTires.exe 0x00623bc0 ?Release@?$RelVec@$03$0BG@@exe_r@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x28 DIR32 _g_exe_r_alloc
template struct RelVec<4, 22>;

// FUNCTION: SpinTires.exe 0x00623dd0 ?Release@?$RelVec@$07$0BH@@exe_r@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
template struct RelVec<8, 23>;

// FUNCTION: SpinTires.exe 0x00629980 ?Release@?$RelVec@$07$0BI@@exe_r@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
template struct RelVec<8, 24>;

// FUNCTION: SpinTires.exe 0x00629db0 ?Release@?$RelVec@$0BE@$0BJ@@exe_r@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_r_alloc
// RELOC: 0x2b DIR32 _g_exe_r_alloc
template struct RelVec<20, 25>;

// FUNCTION: SpinTires.exe 0x00629df0 ?Release@?$RelVec@$07$0BK@@exe_r@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
template struct RelVec<8, 26>;

// FUNCTION: SpinTires.exe 0x0062a410 ?Release@?$RelVec@$0BA@$0BL@@exe_r@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
template struct RelVec<16, 27>;

// FUNCTION: SpinTires.exe 0x0062a570 ?Release@?$RelVec@$0EA@$0BM@@exe_r@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
template struct RelVec<64, 28>;

// FUNCTION: SpinTires.exe 0x0062a6d0 ?Release@?$RelVec@$03$0BN@@exe_r@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x28 DIR32 _g_exe_r_alloc
template struct RelVec<4, 29>;

// FUNCTION: SpinTires.exe 0x0062a7f0 ?Release@?$RelVec@$07$0BO@@exe_r@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
template struct RelVec<8, 30>;

// FUNCTION: SpinTires.exe 0x0062a9f0 ?Release@?$RelVec@$0BA@$0BP@@exe_r@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
template struct RelVec<16, 31>;

// FUNCTION: SpinTires.exe 0x0062aa30 ?Release@?$RelVec@$03$0CA@@exe_r@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x28 DIR32 _g_exe_r_alloc
template struct RelVec<4, 32>;

// FUNCTION: SpinTires.exe 0x0062ac20 ?Release@?$RelVec@$07$0CB@@exe_r@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
template struct RelVec<8, 33>;

// FUNCTION: SpinTires.exe 0x00631550 ?Release@?$RelVec@$03$0CC@@exe_r@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x28 DIR32 _g_exe_r_alloc
template struct RelVec<4, 34>;

// FUNCTION: SpinTires.exe 0x00631590 ?Release@?$RelVec@$07$0CD@@exe_r@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
template struct RelVec<8, 35>;

// FUNCTION: SpinTires.exe 0x00638c10 ?Release@?$RelVec@$07$0CE@@exe_r@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
template struct RelVec<8, 36>;

// FUNCTION: SpinTires.exe 0x00638c90 ?Release@?$RelVec@$03$0CF@@exe_r@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x28 DIR32 _g_exe_r_alloc
template struct RelVec<4, 37>;


// Capacity-reservation / append family over the global allocator.
template<int ELEM, int TAG>
int ReserveExact<ELEM, TAG>::Reserve(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        return FUN_005973d0(g_exe_r_alloc, this, n, ELEM);
    }
    return 0;
}

template<int ELEM, int TAG>
int ReserveDouble<ELEM, TAG>::Reserve(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) {
            cap = n;
        }
        return FUN_005973d0(g_exe_r_alloc, this, cap, ELEM);
    }
    return 0;
}

template<int ELEM, int TAG>
void ResizeDouble<ELEM, TAG>::Resize(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) {
            cap = n;
        }
        FUN_005973d0(g_exe_r_alloc, this, cap, ELEM);
    }
    m_count = n;
}

template<int ELEM, int TAG>
void ResizeDoubleAlloc<ELEM, TAG>::Resize(void* alloc, int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) {
            cap = n;
        }
        FUN_005973d0(alloc, this, cap, ELEM);
    }
    m_count = n;
}

template<int ELEM, int TAG>
u32* AppendUninit<ELEM, TAG>::Append(void* alloc, int n) {
    int old = m_count;
    int need = old + n;
    int cap = m_cap & 0x3fffffff;
    if (cap < need) {
        cap += cap;
        if (need >= cap) {
            cap = need;
        }
        FUN_005973d0(alloc, this, cap, ELEM);
    }
    m_count += n;
    return m_first + old * (ELEM / 4);
}

// FUNCTION: SpinTires.exe 0x00620610 ?Reserve@?$ReserveExact@$03$0A@@exe_r@@QAEHH@Z size=42
// RELOC: 0x16 DIR32 _g_exe_r_alloc
// RELOC: 0x1b REL32 _FUN_005973d0
template struct ReserveExact<4, 0>;

// FUNCTION: SpinTires.exe 0x00620ed0 ?Reserve@?$ReserveDouble@$07$0A@@exe_r@@QAEHH@Z size=49
// RELOC: 0x1d DIR32 _g_exe_r_alloc
// RELOC: 0x22 REL32 _FUN_005973d0
template struct ReserveDouble<8, 0>;

// FUNCTION: SpinTires.exe 0x00620720 ?Resize@?$ResizeDouble@$03$0A@@exe_r@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_exe_r_alloc
// RELOC: 0x26 REL32 _FUN_005973d0
template struct ResizeDouble<4, 0>;

// FUNCTION: SpinTires.exe 0x00622d40 ?Resize@?$ResizeDouble@$03$00@exe_r@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_exe_r_alloc
// RELOC: 0x26 REL32 _FUN_005973d0
template struct ResizeDouble<4, 1>;

// FUNCTION: SpinTires.exe 0x00620be0 ?Resize@?$ResizeDoubleAlloc@$03$0A@@exe_r@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template struct ResizeDoubleAlloc<4, 0>;

// FUNCTION: SpinTires.exe 0x00620b90 ?Append@?$AppendUninit@$03$0A@@exe_r@@QAEPAIPAXH@Z size=66
// RELOC: 0x2d REL32 _FUN_005973d0
template struct AppendUninit<4, 0>;


template<int ELEM, int TAG>
u32* AppendUninitGlobal<ELEM, TAG>::Append(int n) {
    int old = m_count;
    int need = old + n;
    int cap = m_cap & 0x3fffffff;
    if (cap < need) {
        cap += cap;
        if (need >= cap) {
            cap = need;
        }
        FUN_005973d0(g_exe_r_alloc, this, cap, ELEM);
    }
    m_count += n;
    return m_first + old * (ELEM / 4);
}

template<int ELEM, int TAG>
void ResizeFill<ELEM, TAG>::Resize(int n, const u32* value) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) {
            cap = n;
        }
        FUN_005973d0(g_exe_r_alloc, this, cap, ELEM);
    }
    int old = m_count;
    int add = n - old;
    u32* dst = m_first + old * (ELEM / 4);
    for (int i = 0; i < add; ++i) {
        dst[i] = *value;
    }
    m_count = n;
}

template<int ELEM, int TAG>
void ResizeFillAlloc<ELEM, TAG>::Resize(void* alloc, int n, const u32* value) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) {
            cap = n;
        }
        FUN_005973d0(alloc, this, cap, ELEM);
    }
    int old = m_count;
    int add = n - old;
    u32* dst = m_first + old * (ELEM / 4);
    for (int i = 0; i < add; ++i) {
        dst[i] = *value;
    }
    m_count = n;
}

// FUNCTION: SpinTires.exe 0x00622cf0 ?Append@?$AppendUninitGlobal@$03$0A@@exe_r@@QAEPAIH@Z size=66
// RELOC: 0x28 DIR32 _g_exe_r_alloc
// RELOC: 0x2d REL32 _FUN_005973d0
template struct AppendUninitGlobal<4, 0>;

// FUNCTION: SpinTires.exe 0x00620760 ?Resize@?$ResizeFill@$03$0A@@exe_r@@QAEXHPBI@Z size=89
// RELOC: 0x21 DIR32 _g_exe_r_alloc
// RELOC: 0x26 REL32 _FUN_005973d0
template struct ResizeFill<4, 0>;

// FUNCTION: SpinTires.exe 0x00622b50 ?Resize@?$ResizeFill@$03$00@exe_r@@QAEXHPBI@Z size=89
// RELOC: 0x21 DIR32 _g_exe_r_alloc
// RELOC: 0x26 REL32 _FUN_005973d0
template struct ResizeFill<4, 1>;

// FUNCTION: SpinTires.exe 0x00620940 ?Resize@?$ResizeFillAlloc@$03$0A@@exe_r@@QAEXPAXHPBI@Z size=89
// RELOC: 0x26 REL32 _FUN_005973d0
template struct ResizeFillAlloc<4, 0>;


template<int OFF, int TAG>
void SpliceLoop<OFF, TAG>::Drain() {
    while (m_head != 0) {
        SpliceNode<OFF, TAG>* n = (SpliceNode<OFF, TAG>*)m_head;
        if (n->m_prev != 0) {
            ((SpliceNode<OFF, TAG>*)n->m_prev)->m_next = n->m_next;
        } else {
            m_head = (u32*)n->m_next;
        }
        if (n->m_next != 0) {
            ((SpliceNode<OFF, TAG>*)n->m_next)->m_prev = n->m_prev;
        }
        ((Alloc2*)g_exe_r_alloc)->Slot2(n, OFF + 0xC);
    }
}

template<int OFF, int TAG>
void SpliceLoopClear<OFF, TAG>::Drain() {
    while (m_head != 0) {
        SpliceNode<OFF, TAG>* n = (SpliceNode<OFF, TAG>*)m_head;
        if (n->m_prev != 0) {
            ((SpliceNode<OFF, TAG>*)n->m_prev)->m_next = n->m_next;
        } else {
            m_head = (u32*)n->m_next;
        }
        if (n->m_next != 0) {
            ((SpliceNode<OFF, TAG>*)n->m_next)->m_prev = n->m_prev;
        }
        ((Alloc2*)g_exe_r_alloc)->Slot2(n, OFF + 0xC);
    }
    m_d4 = 0;
    m_d8 = 0;
}

// FUNCTION: SpinTires.exe 0x006209a0 ?Drain@?$SpliceLoop@$0OAE@$0A@@exe_r@@QAEXXZ size=100
// RELOC: 0x4f DIR32 _g_exe_r_alloc
// RELOC: 0x57 DIR32 _g_exe_r_alloc
template struct SpliceLoop<0xe04, 0>;

// FUNCTION: SpinTires.exe 0x00620a10 ?Drain@?$SpliceLoop@$0MAE@$00@exe_r@@QAEXXZ size=100
// RELOC: 0x4f DIR32 _g_exe_r_alloc
// RELOC: 0x57 DIR32 _g_exe_r_alloc
template struct SpliceLoop<0xc04, 1>;

// FUNCTION: SpinTires.exe 0x00621550 ?Drain@?$SpliceLoop@$0GAE@$01@exe_r@@QAEXXZ size=100
// RELOC: 0x4f DIR32 _g_exe_r_alloc
// RELOC: 0x57 DIR32 _g_exe_r_alloc
template struct SpliceLoop<0x604, 2>;

// FUNCTION: SpinTires.exe 0x00621660 ?Drain@?$SpliceLoop@$0GAE@$02@exe_r@@QAEXXZ size=100
// RELOC: 0x4f DIR32 _g_exe_r_alloc
// RELOC: 0x57 DIR32 _g_exe_r_alloc
template struct SpliceLoop<0x604, 3>;

// FUNCTION: SpinTires.exe 0x006216d0 ?Drain@?$SpliceLoop@$0IAE@$03@exe_r@@QAEXXZ size=100
// RELOC: 0x4f DIR32 _g_exe_r_alloc
// RELOC: 0x57 DIR32 _g_exe_r_alloc
template struct SpliceLoop<0x804, 4>;

// FUNCTION: SpinTires.exe 0x006212b0 ?Drain@?$SpliceLoopClear@$0OAE@$04@exe_r@@QAEXXZ size=106
// RELOC: 0x4f DIR32 _g_exe_r_alloc
// RELOC: 0x57 DIR32 _g_exe_r_alloc
template struct SpliceLoopClear<0xe04, 5>;

// FUNCTION: SpinTires.exe 0x00621320 ?Drain@?$SpliceLoopClear@$0MAE@$05@exe_r@@QAEXXZ size=106
// RELOC: 0x4f DIR32 _g_exe_r_alloc
// RELOC: 0x57 DIR32 _g_exe_r_alloc
template struct SpliceLoopClear<0xc04, 6>;

// FUNCTION: SpinTires.exe 0x00623c50 ?Drain@?$SpliceLoopClear@$0GAE@$06@exe_r@@QAEXXZ size=106
// RELOC: 0x4f DIR32 _g_exe_r_alloc
// RELOC: 0x57 DIR32 _g_exe_r_alloc
template struct SpliceLoopClear<0x604, 7>;

// FUNCTION: SpinTires.exe 0x00623cc0 ?Drain@?$SpliceLoopClear@$0IAE@$07@exe_r@@QAEXXZ size=106
// RELOC: 0x4f DIR32 _g_exe_r_alloc
// RELOC: 0x57 DIR32 _g_exe_r_alloc
template struct SpliceLoopClear<0x804, 8>;


template<int TAG>
void VecOfVec<TAG>::Destroy() {
    Elem12Vec* elems = m_elems;
    Elem12Vec* const* elemsView = &elems;
    int n = (int)m_count - 1;
    if (n >= 0) {
        u32* e = (u32*)((u8*)(*elemsView) + 8 + n * 12);
        do {
            u32 cap = e[0];
            e[-1] = 0;
            if ((cap & 0x80000000u) == 0) {
                ((Alloc2*)g_exe_r_alloc)->Deallocate((void*)e[-2], (cap & 0x3fffffffu) * 8);
            }
            e[-2] = 0;
            e[0] = 0x80000000u;
            --n;
            e -= 3;
        } while (n >= 0);
    }
    u32 cap = m_cap;
    m_count = 0;
    if ((cap & 0x80000000u) == 0) {
        ((Alloc2*)g_exe_r_alloc)->Deallocate(m_elems, (cap & 0x3fffffffu) * 12);
    }
    m_elems = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0063b510 ?Destroy@?$VecOfVec@$0A@@exe_r@@QAEXXZ size=145
// RELOC: 0x39 DIR32 _g_exe_r_alloc
// RELOC: 0x42 DIR32 _g_exe_r_alloc
// RELOC: 0x68 DIR32 _g_exe_r_alloc
// RELOC: 0x7e DIR32 _g_exe_r_alloc
template struct VecOfVec<0>;

// FUNCTION: SpinTires.exe 0x0063d910 ?Destroy@?$VecOfVec@$00@exe_r@@QAEXXZ size=145
// RELOC: 0x39 DIR32 _g_exe_r_alloc
// RELOC: 0x42 DIR32 _g_exe_r_alloc
// RELOC: 0x68 DIR32 _g_exe_r_alloc
// RELOC: 0x7e DIR32 _g_exe_r_alloc
template struct VecOfVec<1>;

// FUNCTION: SpinTires.exe 0x0063dc00 ?Destroy@?$VecOfVec@$01@exe_r@@QAEXXZ size=145
// RELOC: 0x39 DIR32 _g_exe_r_alloc
// RELOC: 0x42 DIR32 _g_exe_r_alloc
// RELOC: 0x68 DIR32 _g_exe_r_alloc
// RELOC: 0x7e DIR32 _g_exe_r_alloc
template struct VecOfVec<2>;

// FUNCTION: SpinTires.exe 0x0063f6f0 ?Destroy@?$VecOfVec@$02@exe_r@@QAEXXZ size=145
// RELOC: 0x39 DIR32 _g_exe_r_alloc
// RELOC: 0x42 DIR32 _g_exe_r_alloc
// RELOC: 0x68 DIR32 _g_exe_r_alloc
// RELOC: 0x7e DIR32 _g_exe_r_alloc
template struct VecOfVec<3>;


template<int OFF, int WHICH, int TAG>
u32* PoolGet<OFF, WHICH, TAG>::Get() {
    u32* holder = m_ptr;
    if (holder == 0 || ((u32*)((u8*)holder + OFF))[0] == 0) {
        holder = (u32*)PoolSource<WHICH>::Get();
    }
    if (holder != 0) {
        u32** link = (u32**)((u8*)holder + OFF);
        u32* node = *link;
        *link = (u32*)node[0];
        ((u32**)node)[(0x20 + (OFF - 0x600) / 0x20) / 4] = holder;
        ++*((s32*)((u8*)holder + OFF + 0xC));
        return node;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00621230 ?Get@?$PoolGet@$0OAA@$0A@$0A@@exe_r@@QAEPAIXZ size=53
// RELOC: 0x10 REL32 _FUN_00617300
template struct PoolGet<0xe00, 0, 0>;

// FUNCTION: SpinTires.exe 0x00621270 ?Get@?$PoolGet@$0MAA@$00$00@exe_r@@QAEPAIXZ size=53
// RELOC: 0x10 REL32 _FUN_00617370
template struct PoolGet<0xc00, 1, 1>;

// FUNCTION: SpinTires.exe 0x00622360 ?Get@?$PoolGet@$0IAA@$03$01@exe_r@@QAEPAIXZ size=53
// RELOC: 0x10 REL32 _FUN_00618910
template struct PoolGet<0x800, 4, 2>;

// FUNCTION: SpinTires.exe 0x00623a20 ?Get@?$PoolGet@$0MAA@$00$02@exe_r@@QAEPAIXZ size=53
// RELOC: 0x10 REL32 _FUN_00617370
template struct PoolGet<0xc00, 1, 3>;

// FUNCTION: SpinTires.exe 0x0062a0d0 ?Get@?$PoolGet@$0IAA@$03$03@exe_r@@QAEPAIXZ size=53
// RELOC: 0x10 REL32 _FUN_00618910
template struct PoolGet<0x800, 4, 4>;

// FUNCTION: SpinTires.exe 0x00621de0 ?Get@?$PoolGet@$0GAA@$01$04@exe_r@@QAEPAIXZ size=53
// RELOC: 0x10 REL32 _FUN_006183a0
template struct PoolGet<0x600, 2, 5>;

// FUNCTION: SpinTires.exe 0x00622320 ?Get@?$PoolGet@$0GAA@$02$05@exe_r@@QAEPAIXZ size=53
// RELOC: 0x10 REL32 _FUN_006188a0
template struct PoolGet<0x600, 3, 6>;

// FUNCTION: SpinTires.exe 0x00629ee0 ?Get@?$PoolGet@$0GAA@$01$06@exe_r@@QAEPAIXZ size=53
// RELOC: 0x10 REL32 _FUN_006183a0
template struct PoolGet<0x600, 2, 7>;


template<int ELEM, int TAG>
u32* MakeRoomGlobal<ELEM, TAG>::MakeRoom() {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, ELEM);
    }
    u32& n = m_count;
    u32* p = m_first + n * (ELEM / 4);
    ++n;
    return p;
}

template<int ELEM, int TAG>
u32* MakeRoomAlloc<ELEM, TAG>::MakeRoom(void* alloc) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(alloc, this, ELEM);
    }
    u32& n = m_count;
    u32* p = m_first + n * (ELEM / 4);
    ++n;
    return p;
}

template<int ELEM, int TAG>
void Push2Alloc<ELEM, TAG>::Push(void* alloc, const u32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(alloc, this, ELEM);
    }
    u32* dst = m_first + m_count * (ELEM / 4);
    if (dst != 0) {
        dst[0] = src[0];
        dst[1] = src[1];
    }
    ++m_count;
}

template<int ELEM, int TAG>
void Push2Global<ELEM, TAG>::Push(const u32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, ELEM);
    }
    u32* dst = m_first + m_count * (ELEM / 4);
    if (dst != 0) {
        dst[0] = src[0];
        dst[1] = src[1];
    }
    ++m_count;
}

template<int ELEM, int TAG>
void PushCopyAlloc<ELEM, TAG>::Push(void* alloc, const u32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(alloc, this, ELEM);
    }
    u32* dst = m_first + m_count * (ELEM / 4);
    if (dst != 0) {
        memcpy(dst, src, ELEM);
    }
    ++m_count;
}

template<int ELEM, int TAG>
void PushCopyGlobal<ELEM, TAG>::Push(const u32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, ELEM);
    }
    u32* dst = m_first + m_count * (ELEM / 4);
    if (dst != 0) {
        memcpy(dst, src, ELEM);
    }
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x006210d0 ?MakeRoom@?$MakeRoomGlobal@$07$0A@@exe_r@@QAEPAIXZ size=46
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct MakeRoomGlobal<8, 0>;

// FUNCTION: SpinTires.exe 0x006299c0 ?MakeRoom@?$MakeRoomGlobal@$07$00@exe_r@@QAEPAIXZ size=46
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct MakeRoomGlobal<8, 1>;

// FUNCTION: SpinTires.exe 0x00632650 ?MakeRoom@?$MakeRoomGlobal@$07$01@exe_r@@QAEPAIXZ size=46
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct MakeRoomGlobal<8, 2>;

// FUNCTION: SpinTires.exe 0x00621b50 ?MakeRoom@?$MakeRoomAlloc@$07$02@exe_r@@QAEPAIPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
template struct MakeRoomAlloc<8, 3>;

// FUNCTION: SpinTires.exe 0x00620b00 ?Push@?$Push2Alloc@$07$03@exe_r@@QAEXPAXPBI@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
template struct Push2Alloc<8, 4>;

// FUNCTION: SpinTires.exe 0x00621500 ?Push@?$Push2Alloc@$07$04@exe_r@@QAEXPAXPBI@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
template struct Push2Alloc<8, 5>;

// FUNCTION: SpinTires.exe 0x00622c60 ?Push@?$Push2Global@$07$05@exe_r@@QAEXPBI@Z size=65
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct Push2Global<8, 6>;

// FUNCTION: SpinTires.exe 0x00623b70 ?Push@?$Push2Global@$07$06@exe_r@@QAEXPBI@Z size=65
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct Push2Global<8, 7>;

// FUNCTION: SpinTires.exe 0x00620e10 ?Push@?$PushCopyAlloc@$0CA@$07@exe_r@@QAEXPAXPBI@Z size=64
// RELOC: 0x1a REL32 _FUN_00597460
template struct PushCopyAlloc<0x20, 8>;

// FUNCTION: SpinTires.exe 0x00620b50 ?Push@?$PushCopyAlloc@$0HA@$08@exe_r@@QAEXPAXPBI@Z size=64
// RELOC: 0x1a REL32 _FUN_00597460
template struct PushCopyAlloc<0x70, 9>;

// FUNCTION: SpinTires.exe 0x00622ea0 ?Push@?$PushCopyGlobal@$0CA@$09@exe_r@@QAEXPBI@Z size=64
// RELOC: 0x15 DIR32 _g_exe_r_alloc
// RELOC: 0x1a REL32 _FUN_00597460
template struct PushCopyGlobal<0x20, 10>;

// FUNCTION: SpinTires.exe 0x00622cb0 ?Push@?$PushCopyGlobal@$0HA@$0L@@exe_r@@QAEXPBI@Z size=64
// RELOC: 0x15 DIR32 _g_exe_r_alloc
// RELOC: 0x1a REL32 _FUN_00597460
template struct PushCopyGlobal<0x70, 11>;


// FUNCTION: SpinTires.exe 0x00623050 ?DrainPairA@exe_r@@YIXPAX@Z size=16
// RELOC: 0x4 REL32 @FUN_006212b0@4
// RELOC: 0xc REL32 @FUN_006209a0@4
void __fastcall DrainPairA(void* self) {
    FUN_006212b0(self);
    FUN_006209a0(self);
}


// FUNCTION: SpinTires.exe 0x00623060 ?DrainPairB@exe_r@@YIXPAX@Z size=16
// RELOC: 0x4 REL32 @FUN_00621320@4
// RELOC: 0xc REL32 @FUN_00620a10@4
void __fastcall DrainPairB(void* self) {
    FUN_00621320(self);
    FUN_00620a10(self);
}

// FUNCTION: SpinTires.exe 0x006230e0 ?DrainSplitA@exe_r@@YIXPAX@Z size=20
// RELOC: 0x7 REL32 @FUN_006212b0@4
// RELOC: 0x10 REL32 @FUN_00621320@4
void __fastcall DrainSplitA(void* self) {
    FUN_006212b0((u8*)self + 0x8);
    FUN_00621320((u8*)self + 0x18);
}

// FUNCTION: SpinTires.exe 0x00631660 ?DrainPairC@exe_r@@YIXPAX@Z size=16
// RELOC: 0x4 REL32 @FUN_00623c50@4
// RELOC: 0xc REL32 @FUN_00621660@4
void __fastcall DrainPairC(void* self) {
    FUN_00623c50(self);
    FUN_00621660(self);
}

// FUNCTION: SpinTires.exe 0x00631670 ?DrainPairD@exe_r@@YIXPAX@Z size=16
// RELOC: 0x4 REL32 @FUN_00623cc0@4
// RELOC: 0xc REL32 @FUN_006216d0@4
void __fastcall DrainPairD(void* self) {
    FUN_00623cc0(self);
    FUN_006216d0(self);
}

// FUNCTION: SpinTires.exe 0x00638e40 ?DrainSplitB@exe_r@@YIXPAX@Z size=20
// RELOC: 0x7 REL32 @FUN_00623c50@4
// RELOC: 0x10 REL32 @FUN_00623cc0@4
void __fastcall DrainSplitB(void* self) {
    FUN_00623c50((u8*)self + 0x8);
    FUN_00623cc0((u8*)self + 0x18);
}

// FUNCTION: SpinTires.exe 0x00623070 ?Destroy@VtDrainA@exe_r@@QAEXXZ size=53
// RELOC: 0x10 REL32 @FUN_00621320@4
// RELOC: 0x17 REL32 @FUN_00620a10@4
// RELOC: 0x21 REL32 @FUN_006212b0@4
// RELOC: 0x28 REL32 @FUN_006209a0@4
void VtDrainA::Destroy() {
    m_vptr = (void*)0x00bf4d6c;
    FUN_00621320((u8*)this + 0x18);
    FUN_00620a10((u8*)this + 0x18);
    FUN_006212b0((u8*)this + 0x8);
    FUN_006209a0((u8*)this + 0x8);
    m_vptr = (void*)0x00bece58;
}

// FUNCTION: SpinTires.exe 0x00638dd0 ?Destroy@VtDrainB@exe_r@@QAEXXZ size=53
// RELOC: 0x10 REL32 @FUN_00623cc0@4
// RELOC: 0x17 REL32 @FUN_006216d0@4
// RELOC: 0x21 REL32 @FUN_00623c50@4
// RELOC: 0x28 REL32 @FUN_00621660@4
void VtDrainB::Destroy() {
    m_vptr = (void*)0x00bf4eb4;
    FUN_00623cc0((u8*)this + 0x18);
    FUN_006216d0((u8*)this + 0x18);
    FUN_00623c50((u8*)this + 0x8);
    FUN_00621660((u8*)this + 0x8);
    m_vptr = (void*)0x00bece58;
}


// LTCG-ABI register-coloring wall (99.09%, 0x620fd0, 0x6210b0): first differing
// instruction `mov eax, [esp+0x8]` (T) vs `mov edx, [esp+0x8]` (B) reloading
// the out pointer after the call; verified invariant across 10 source spellings
// (direct/temp assignment, operand reversal, bool branch form) in single-TU
// MSVC 9.0 SP1.
template<int TAG>
struct FitCheckT {
    u32 m_pad00[2];
    u32 m_cap;
    void Check(bool* out, void* key);
};
typedef FitCheckT<0> FitCheckT0;
DECOMP_OFFSET_ASSERT(FitCheckT0, m_cap, 0x08);

template<int TAG>
void FitCheckT<TAG>::Check(bool* out, void* key) {
    int v = FUN_005bf0f0(key);
    *out = v <= (int)m_cap;
}

// FUNCTION: SpinTires.exe 0x00620fd0 ?Check@?$FitCheckT@$0A@@exe_r@@QAEXPA_NPAX@Z size=29
// RELOC: 0x9 REL32 _FUN_005bf0f0@4
template struct FitCheckT<0>;

// FUNCTION: SpinTires.exe 0x006210b0 ?Check@?$FitCheckT@$00@exe_r@@QAEXPA_NPAX@Z size=29
// RELOC: 0x9 REL32 _FUN_005bf0f0@4
template struct FitCheckT<1>;

// FUNCTION: SpinTires.exe 0x0063b110 ?MakeRoom@?$MakeRoomGlobal@$0EA@$0M@@exe_r@@QAEPAIXZ size=48
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct MakeRoomGlobal<0x40, 12>;

// FUNCTION: SpinTires.exe 0x00638e70 ?MakeRoom@?$MakeRoomAlloc@$0EA@$0N@@exe_r@@QAEPAIPAX@Z size=50
// RELOC: 0x19 REL32 _FUN_00597460
template struct MakeRoomAlloc<0x40, 13>;


struct ResizeAllocVtbl {
    void* m_pad[4];
    void (__thiscall* m_free)(void*, void*, u32);
};
DECOMP_OFFSET_ASSERT(ResizeAllocVtbl, m_free, 0x10);

template<int ELEM, int TAG>
void ResizeDestroyAlloc<ELEM, TAG>::Resize(void* alloc, int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) {
            cap = n;
        }
        FUN_005973d0(alloc, this, cap, 12);
    }
    Elem12Vec* start = m_elems + n;
    Elem12Vec* const* startView = &start;
    int k = m_count - n - 1;
    if (k >= 0) {
        u32* e = (u32*)((u8*)(*startView) + 8 + k * 12);
        do {
            u32 c = e[0];
            e[-1] = 0;
            if ((c & 0x80000000u) == 0) {
                ResizeAllocVtbl* vt = *(ResizeAllocVtbl**)&g_exe_r_alloc;
                vt->m_free(&g_exe_r_alloc, (void*)e[-2], (c & 0x3fffffffu) * ELEM);
            }
            e[-2] = 0;
            e[0] = 0x80000000u;
            --k;
            e -= 3;
        } while (k >= 0);
    }
    int add = n - m_count;
    Elem12Vec* p = m_elems + m_count;
    if (add > 0) {
        do {
            if (p != 0) {
                p->m_first = 0;
                p->m_count = 0;
                p->m_cap = 0x80000000u;
            }
            ++p;
            --add;
        } while (add != 0);
    }
    m_count = n;
}

template<int ELEM, int TAG>
void ResizeDestroyGlobal<ELEM, TAG>::Resize(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) {
            cap = n;
        }
        FUN_005973d0(g_exe_r_alloc, this, cap, 12);
    }
    Elem12Vec* start = m_elems + n;
    Elem12Vec* const* startView = &start;
    int k = m_count - n - 1;
    if (k >= 0) {
        u32* e = (u32*)((u8*)(*startView) + 8 + k * 12);
        do {
            u32 c = e[0];
            e[-1] = 0;
            if ((c & 0x80000000u) == 0) {
                ResizeAllocVtbl* vt = *(ResizeAllocVtbl**)&g_exe_r_alloc;
                vt->m_free(&g_exe_r_alloc, (void*)e[-2], (c & 0x3fffffffu) * ELEM);
            }
            e[-2] = 0;
            e[0] = 0x80000000u;
            --k;
            e -= 3;
        } while (k >= 0);
    }
    int add = n - m_count;
    Elem12Vec* p = m_elems + m_count;
    if (add > 0) {
        do {
            if (p != 0) {
                p->m_first = 0;
                p->m_count = 0;
                p->m_cap = 0x80000000u;
            }
            ++p;
            --add;
        } while (add != 0);
    }
    m_count = n;
}

// FUNCTION: SpinTires.exe 0x00638f40 ?Resize@?$ResizeDestroyAlloc@$07$0A@@exe_r@@QAEXPAXH@Z size=199
// RELOC: 0x60 DIR32 _g_exe_r_alloc
// RELOC: 0x75 DIR32 _g_exe_r_alloc
// RELOC: 0x26 REL32 _FUN_005973d0
template struct ResizeDestroyAlloc<8, 0>;

// FUNCTION: SpinTires.exe 0x0063aff0 ?Resize@?$ResizeDestroyAlloc@$0BA@$00@exe_r@@QAEXPAXH@Z size=196
// RELOC: 0x60 DIR32 _g_exe_r_alloc
// RELOC: 0x72 DIR32 _g_exe_r_alloc
// RELOC: 0x26 REL32 _FUN_005973d0
template struct ResizeDestroyAlloc<0x10, 1>;

// FUNCTION: SpinTires.exe 0x0063bc30 ?Resize@?$ResizeDestroyAlloc@$07$01@exe_r@@QAEXPAXH@Z size=199
// RELOC: 0x60 DIR32 _g_exe_r_alloc
// RELOC: 0x75 DIR32 _g_exe_r_alloc
// RELOC: 0x26 REL32 _FUN_005973d0
template struct ResizeDestroyAlloc<8, 2>;

// FUNCTION: SpinTires.exe 0x0063b140 ?Resize@?$ResizeDestroyGlobal@$07$02@exe_r@@QAEXH@Z size=199
// RELOC: 0x21 DIR32 _g_exe_r_alloc
// RELOC: 0x5d DIR32 _g_exe_r_alloc
// RELOC: 0x75 DIR32 _g_exe_r_alloc
// RELOC: 0x26 REL32 _FUN_005973d0
template struct ResizeDestroyGlobal<8, 3>;

// FUNCTION: SpinTires.exe 0x0063cc60 ?Resize@?$ResizeDestroyGlobal@$0BA@$03@exe_r@@QAEXH@Z size=196
// RELOC: 0x21 DIR32 _g_exe_r_alloc
// RELOC: 0x5d DIR32 _g_exe_r_alloc
// RELOC: 0x72 DIR32 _g_exe_r_alloc
// RELOC: 0x26 REL32 _FUN_005973d0
template struct ResizeDestroyGlobal<0x10, 4>;

// FUNCTION: SpinTires.exe 0x0063dca0 ?Resize@?$ResizeDestroyGlobal@$07$04@exe_r@@QAEXH@Z size=199
// RELOC: 0x21 DIR32 _g_exe_r_alloc
// RELOC: 0x5d DIR32 _g_exe_r_alloc
// RELOC: 0x75 DIR32 _g_exe_r_alloc
// RELOC: 0x26 REL32 _FUN_005973d0
template struct ResizeDestroyGlobal<8, 5>;


// FUNCTION: SpinTires.exe 0x00638e10 ?ReleaseSized@exe_r@@YAXPAX@Z size=35
// RELOC: 0x1 DIR32 _g_exe_r_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void __cdecl ReleaseSized(void* p) {
    Heap* heap = (Heap*)TlsGetValue(g_exe_r_TlsIndex);
    heap->m_alloc->Release(p, *(u16*)((u8*)p + 4));
}

// FUNCTION: SpinTires.exe 0x0063cf10 ?Destroy@DelB@exe_r@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 @FUN_00604f80@4
// RELOC: 0x10 DIR32 _g_exe_r_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
DelB* DelB::Destroy(u8 flags) {
    FUN_00604f80(this);
    if (flags & 1) {
        Heap* heap = (Heap*)TlsGetValue(g_exe_r_TlsIndex);
        heap->m_alloc->Release(this, m_size);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00638c50 ?Destroy@DelC@exe_r@@QAEPAU12@E@Z size=50
// RELOC: 0x4 REL32 @FUN_0062a640@4
// RELOC: 0x14 DIR32 _g_exe_r_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
DelC* DelC::Destroy(u8 flags) {
    FUN_0062a640(this);
    if ((flags & 1) && this != 0) {
        Heap* heap = (Heap*)TlsGetValue(g_exe_r_TlsIndex);
        heap->m_alloc->Release(this, 0x1c);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x006204f0 ?Destroy@DelD@exe_r@@QAEPAU12@E@Z size=62
// RELOC: 0x2 DIR32 _g_exe_r_alloc
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x10 REL32 _FUN_005bed80
// RELOC: 0x20 DIR32 _g_exe_r_TlsIndex
// RELOC: 0x27 DIR32 __imp__TlsGetValue@4
DelD* DelD::Destroy(u8 flags) {
    FUN_005bf2e0(g_exe_r_alloc);
    FUN_005bed80(this);
    if ((flags & 1) && this != 0) {
        Heap* heap = (Heap*)TlsGetValue(g_exe_r_TlsIndex);
        heap->m_alloc->Release(this, 0xc);
    }
    return this;
}


u32 PushFieldThis::Push(Src30* src) {
    u32* field = src->m_field28;
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, 4);
    }
    u32* slot = m_first + m_count;
    u32* const* slotView = &slot;
    **slotView = *(u32*)((u8*)field + 0x28);
    u32 one = 1;
    m_count += one;
    return one;
}

void PushFieldHolder::Push(Src30* src) {
    u32* field = src->m_field28;
    PushFieldThis* v = m_vec;
    if (v->m_count == (v->m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, v, 4);
    }
    u32* slot = v->m_first + v->m_count;
    u32* const* slotView = &slot;
    **slotView = *(u32*)((u8*)field + 0x28);
    v->m_count += 1;
    m_flag = 1;
}

u32 __stdcall PushFieldHolderCdecl(PushFieldHolder* holder, Src30* src) {
    u32* field = src->m_field28;
    u32* const* fieldView = &field;
    PushFieldThis* v = holder->m_vec;
    if (v->m_count == (v->m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, v, 4);
    }
    u32* slot = v->m_first + v->m_count;
    u32* const* slotView = &slot;
    **slotView = *(u32*)((u8*)(*fieldView) + 0x28);
    u32 one = 1;
    v->m_count += one;
    holder->m_flag = one;
    return one;
}

u32 __cdecl PushFieldHolderCdecl4(u32 a, u32 b, PushFieldHolder* holder, Src30* src) {
    u32* field = src->m_field28;
    u32* const* fieldView = &field;
    PushFieldThis* v = holder->m_vec;
    if (v->m_count == (v->m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, v, 4);
    }
    u32* slot = v->m_first + v->m_count;
    u32* const* slotView = &slot;
    **slotView = *(u32*)((u8*)(*fieldView) + 0x28);
    u32 one = 1;
    v->m_count += one;
    holder->m_flag = one;
    return one;
}

// FUNCTION: SpinTires.exe 0x00622b00 ?Push@PushFieldThis@exe_r@@QAEIPAUSrc30@2@@Z size=67
// RELOC: 0x1d DIR32 _g_exe_r_alloc
// RELOC: 0x22 REL32 _FUN_00597460

// FUNCTION: SpinTires.exe 0x0062a2c0 ?Push@PushFieldHolder@exe_r@@QAEXPAUSrc30@2@@Z size=74
// RELOC: 0x20 DIR32 _g_exe_r_alloc
// RELOC: 0x25 REL32 _FUN_00597460

// FUNCTION: SpinTires.exe 0x00632f50 ?PushFieldHolderCdecl@exe_r@@YGIPAUPushFieldHolder@1@PAUSrc30@1@@Z size=76
// RELOC: 0x22 DIR32 _g_exe_r_alloc
// RELOC: 0x27 REL32 _FUN_00597460

// FUNCTION: SpinTires.exe 0x0063ae40 ?PushFieldHolderCdecl4@exe_r@@YAIIIPAUPushFieldHolder@1@PAUSrc30@1@@Z size=74
// RELOC: 0x22 DIR32 _g_exe_r_alloc
// RELOC: 0x27 REL32 _FUN_00597460



CopyDst18* CopyDst18::CopyFrom(const CopyDst18& src) {
    CopyDst18* d = this;
    const CopyDst18* s = &src;
    d->m_f0 = s->m_f0;
    d->m_f1 = s->m_f1;
    d->m_f2 = s->m_f2;
    d->m_f3 = s->m_f3;
    d->m_f4 = s->m_f4;
    d->m_f5 = s->m_f5;
    d->m_f6 = s->m_f6;
    d->m_f7 = s->m_f7;
    d->m_f8 = s->m_f8;
    d->m_f9 = s->m_f9;
    d->m_f10 = s->m_f10;
    d->m_f11 = s->m_f11;
    d->m_f12 = s->m_f12;
    d->m_f13 = s->m_f13;
    d->m_f14 = s->m_f14;
    d->m_f15 = s->m_f15;
    d->m_f16 = s->m_f16;
    d->m_f17 = s->m_f17;
    return this;
}

CopyDst15* CopyDst15::CopyFrom(const CopyDst15& src) {
    m_f0 = src.m_f0;
    m_f1 = src.m_f1;
    m_f2 = src.m_f2;
    m_f3 = src.m_f3;
    m_f4 = src.m_f4;
    m_f5 = src.m_f5;
    m_f6 = src.m_f6;
    m_f7 = src.m_f7;
    m_f8 = src.m_f8;
    m_f9 = src.m_f9;
    m_f10 = src.m_f10;
    m_f11 = src.m_f11;
    m_f12 = src.m_f12;
    m_f13 = src.m_f13;
    m_f14 = src.m_f14;
    return this;
}

template<int OFF, int WHICH, int POST, int TAG>
u32* PoolGetInit<OFF, WHICH, POST, TAG>::Fast() {
    u32* holder = m_ptr;
    if (holder == 0 || ((u32*)((u8*)holder + OFF))[0] == 0) {
        holder = (u32*)PoolSource<WHICH>::Get();
    }
    if (holder != 0) {
        u32** link = (u32**)((u8*)holder + OFF);
        u32* node = *link;
        *link = (u32*)node[0];
        ((u32**)node)[(0x20 + (OFF - 0x600) / 0x20) / 4] = holder;
        ++*((s32*)((u8*)holder + OFF + 0xC));
        if (POST == 1) {
            node[0x14] = 0xffffffffu;
            node[0x15] = 0xffffffffu;
        } else if (POST == 4) {
            node[0] = (u32)(node + 3);
            node[1] = 0;
            node[2] = 0x80000002u;
        }
        return node;
    }
    return 0;
}

template<int OFF, int WHICH, int POST, int TAG>
u32* PoolGetInit<OFF, WHICH, POST, TAG>::WithSrc(const u32* src) {
    u32* holder = m_ptr;
    if (holder == 0 || ((u32*)((u8*)holder + OFF))[0] == 0) {
        holder = (u32*)PoolSource<WHICH>::Get();
    }
    if (holder != 0) {
        u32** link = (u32**)((u8*)holder + OFF);
        u32* node = *link;
        *link = (u32*)node[0];
        ((u32**)node)[(0x20 + (OFF - 0x600) / 0x20) / 4] = holder;
        ++*((s32*)((u8*)holder + OFF + 0xC));
        if (POST == 2) {
            return (u32*)((CopyDst18*)node)->CopyFrom(*(const CopyDst18*)src);
        }
        if (POST == 3) {
            return (u32*)((CopyDst15*)node)->CopyFrom(*(const CopyDst15*)src);
        }
        return node;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x006239a0 ?Fast@?$PoolGetInit@$0OAA@$0A@$00$0A@@exe_r@@QAEPAIXZ size=62
// RELOC: 0x10 REL32 _FUN_00617300
template u32* PoolGetInit<0xe00, 0, 1, 0>::Fast();

// FUNCTION: SpinTires.exe 0x006239e0 ?WithSrc@?$PoolGetInit@$0OAA@$0A@$01$00@exe_r@@QAEPAIPBI@Z size=57
// RELOC: 0x10 REL32 _FUN_00617300
// RELOC: 0x30 REL32 ?CopyFrom@CopyDst18@exe_r@@QAEPAU12@ABU12@@Z
template u32* PoolGetInit<0xe00, 0, 2, 1>::WithSrc(const u32*);

// FUNCTION: SpinTires.exe 0x00623a60 ?WithSrc@?$PoolGetInit@$0MAA@$00$02$01@exe_r@@QAEPAIPBI@Z size=57
// RELOC: 0x10 REL32 _FUN_00617370
// RELOC: 0x30 REL32 ?CopyFrom@CopyDst15@exe_r@@QAEPAU12@ABU12@@Z
template u32* PoolGetInit<0xc00, 1, 3, 2>::WithSrc(const u32*);

// FUNCTION: SpinTires.exe 0x00632fa0 ?Fast@?$PoolGetInit@$0GAA@$02$03$02@exe_r@@QAEPAIXZ size=72
// RELOC: 0x10 REL32 _FUN_006188a0
template u32* PoolGetInit<0x600, 3, 4, 3>::Fast();

// FUNCTION: SpinTires.exe 0x00621100 ?CopyFrom@CopyDst18@exe_r@@QAEPAU12@ABU12@@Z size=117

// FUNCTION: SpinTires.exe 0x00621190 ?CopyFrom@CopyDst15@exe_r@@QAEPAU12@ABU12@@Z size=99

} // namespace exe_r

// ---------------------------------------------------------------------------
// Second-pass coverage field report (195 of 343 functions in 0x00620000..
// 0x0063ffff annotated; 160 MATCH, 7799/10851 B exact, +95 MATCH / +5870 B
// exact over the first-pass baseline).
//
// New template families that reached MATCH: RelVec<ELEM,TAG> (38 global-
// allocator vector releases), ReserveExact/ReserveDouble/ResizeDouble/
// ResizeDoubleAlloc/AppendUninit/AppendUninitGlobal/ResizeFill/
// ResizeFillAlloc (13 capacity/fill helpers), SpliceLoop/SpliceLoopClear (9
// intrusive-list drains; functions.tsv size 94 truncated to 100 B), PoolGet
// and PoolGetInit/PoolSource (12 pool-node getters, including the CopyDst18/
// CopyDst15 tail-called struct-assignment copies), MakeRoomGlobal/
// MakeRoomAlloc/Push2Alloc/Push2Global/PushCopyAlloc/PushCopyGlobal (14
// vector push/make-room helpers), DrainPair/DrainSplit/VtDrain (8 drain
// forwarders), ReleaseSized/DelB/DelC/DelD (4 TLS release wrappers).
//
// New annotated near-matches (all register/schedule class-4 residue; the
// structure, call set and control flow agree):
//   0x00620fd0, 0x006210b0  99.1%  `mov edx,[esp+8]` vs target `mov eax,[esp+8]`.
//   0x0062a2c0              94.3%  `m_flag=1` store register/schedule.
//   0x00632fa0              86.9%  holder/node colouring (ecx/eax swapped).
//   0x00622b00              81.7%  `inc dword ptr [esi+4]` vs target
//                                  `mov eax,1; add [esi+4],eax`.
//   0x00632f50, 0x0063ae40  70.1%, 72.3%  same push-field loop colouring.
//   0x0063b510, 0x0063d910, 0x0063dc00, 0x0063f6f0  79.1%  VecOfVec<TAG>
//                          hoists ebp=0x80000000; target keeps ebp=0 and
//                          immediate `mov dword ptr [esi],0x80000000`.
//   0x00638f40, 0x0063aff0, 0x0063bc30  67.0%, 64.8%, 67.0% and
//   0x0063b140, 0x0063cc60, 0x0063dca0  71.3%, 69.2%, 71.3%  ResizeDestroy*
//                          `mov esi,0x80000000` vs target immediate
//                          `mov dword ptr [eax+8],0x80000000`, and
//                          pushes esi/edi before the grow call.
//
// First-pass residue retained unchanged (no regressions): 0x0063ac50,
// 0x00622bd0, 0x00623aa0, 0x00632590, 0x006325c0, 0x00623ad0, 0x006325f0,
// 0x00632620, 0x00623020, 0x006217e0, 0x0063caa0, 0x00621b00,
// 0x006205d0, 0x006206e0, 0x006207c0, 0x00620840, 0x006208c0.
//
// Still unclaimed: 0x00621980 (103 B, hash bucket lookup, chained entries,
// layout unpinned), 0x00622460/0x0062a040/0x00632ba0 (136 B, capacity derived
// from the return address in pseudocode - non-standard ABI), the 0x00623e10
// 23 KB dispatch body, and large allocator/destructor bodies with LTCG
// custom-register or unverifiable layouts.
// ---------------------------------------------------------------------------

namespace exe_r {

template<int TAG>
bool __thiscall Bounds4<TAG>::Overlaps(const Bounds4& o) const {
    if (m_active != 0) {
        u32 left = 0;
        if (o.m_max[0] <= m_min[0]) left |= 1;
        if (o.m_max[1] <= m_min[1]) left |= 2;
        if (o.m_max[2] <= m_min[2]) left |= 4;
        if (o.m_max[3] <= m_min[3]) left |= 8;
        u32 right = 0;
        if (m_max[0] <= o.m_min[0]) right |= 1;
        if (m_max[1] <= o.m_min[1]) right |= 2;
        if (m_max[2] <= o.m_min[2]) right |= 4;
        if (m_max[3] <= o.m_min[3]) right |= 8;
        return ((left & right) & 7) == 7;
    }
    return false;
}

// FUNCTION: SpinTires.exe 0x00611f00 ?Overlaps@?$Bounds4@$0A@@exe_r@@QBE_NABU12@@Z size=250
template bool __thiscall Bounds4<0>::Overlaps(const Bounds4<0>&) const;

// FUNCTION: SpinTires.exe 0x00612010 ?Overlaps@?$Bounds4@$00@exe_r@@QBE_NABU12@@Z size=250
template bool __thiscall Bounds4<1>::Overlaps(const Bounds4<1>&) const;

// FUNCTION: SpinTires.exe 0x00612110 ?Overlaps@?$Bounds4@$01@exe_r@@QBE_NABU12@@Z size=250
template bool __thiscall Bounds4<2>::Overlaps(const Bounds4<2>&) const;

// FUNCTION: SpinTires.exe 0x00617300 ?Refill@?$PoolRefill@$0OBA@$0HA@$0OAA@$0A@@exe_r@@SIXPAPAX@Z size=110
// RELOC: 0x1 DIR32 _g_exe_r_alloc
// RELOC: 0x12 DIR32 _g_exe_r_alloc
template void __fastcall PoolRefill<0xe10, 0x70, 0xe00, 0>::Refill(void**);

// FUNCTION: SpinTires.exe 0x00617370 ?Refill@?$PoolRefill@$0MBA@$0GA@$0MAA@$00@exe_r@@SIXPAPAX@Z size=110
// RELOC: 0x1 DIR32 _g_exe_r_alloc
// RELOC: 0x12 DIR32 _g_exe_r_alloc
template void __fastcall PoolRefill<0xc10, 0x60, 0xc00, 1>::Refill(void**);

// FUNCTION: SpinTires.exe 0x005dd7e0 ?Refill@?$PoolRefill@$0MBA@$0GA@$0MAA@$09@exe_r@@SIXPAPAX@Z size=110
// RELOC: 0x1 DIR32 _g_exe_r_alloc
// RELOC: 0x12 DIR32 _g_exe_r_alloc
template void __fastcall PoolRefill<0xc10, 0x60, 0xc00, 10>::Refill(void**);

// FUNCTION: SpinTires.exe 0x006188a0 ?Refill@?$PoolRefill@$0GBA@$0DA@$0GAA@$01@exe_r@@SIXPAPAX@Z size=110
// RELOC: 0x1 DIR32 _g_exe_r_alloc
// RELOC: 0x12 DIR32 _g_exe_r_alloc
template void __fastcall PoolRefill<0x610, 0x30, 0x600, 2>::Refill(void**);

// FUNCTION: SpinTires.exe 0x00618910 ?Refill@?$PoolRefill@$0IBA@$0EA@$0IAA@$02@exe_r@@SIXPAPAX@Z size=110
// RELOC: 0x1 DIR32 _g_exe_r_alloc
// RELOC: 0x12 DIR32 _g_exe_r_alloc
template void __fastcall PoolRefill<0x810, 0x40, 0x800, 3>::Refill(void**);

// FUNCTION: SpinTires.exe 0x0063ac10 ?Release@RelCapVec@exe_r@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x29 DIR32 _g_exe_r_alloc
void RelCapVec::Release() {
    u32 cap = m_cap;
    m_count = 0;
    if ((cap & 0x80000000u) == 0) {
        ((Alloc2*)g_exe_r_alloc)->Deallocate(m_first, (cap & 0x3fffffffu) * 4);
    }
    u32* pCap = &m_cap;
    *pCap = 0x80000000u;
    m_first = 0;
}

// FUNCTION: SpinTires.exe 0x0063cad0 ?ReleaseTwo@RelCapVec@exe_r@@QAEXXZ size=77
// RELOC: 0x1f DIR32 _g_exe_r_alloc
// RELOC: 0x35 DIR32 _g_exe_r_alloc
void RelCapVec::ReleaseTwo() {
    int i = 1;
    u32* p = (u32*)((u8*)this + 0x3c);
    u32 zero = 0;
    do {
        u32 cap = p[-6];
        p -= 6;
        p[-1] = zero;
        if ((cap & 0x80000000u) == 0) {
            ((Alloc2*)g_exe_r_alloc)->Deallocate((void*)p[-2], (cap & 0x3fffffffu) * 4);
        }
        --i;
        p[-2] = zero;
        p[0] = 0x80000000u;
    } while (i >= 0);
}

// FUNCTION: SpinTires.exe 0x0062a480 ?Push@PushPair8Vec@exe_r@@QAEIPBI@Z size=70
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
u32 PushPair8Vec::Push(const u32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, 8);
    }
    u32* dst = m_first + m_count * 2;
    if (dst != 0) {
        dst[0] = src[0];
        dst[1] = src[1];
    }
    u32 one = 1;
    m_count += one;
    return one;
}

// FUNCTION: SpinTires.exe 0x006225a0 ?Push@PushZero16Vec@exe_r@@QAEPAIPAX@Z size=70
// RELOC: 0x19 REL32 _FUN_00597460
u32* PushZero16Vec::Push(void* alloc) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(alloc, this, 0x10);
    }
    u32* dst = m_first + m_count * 4;
    if (dst != 0) {
        dst[3] = 0;
        dst[1] = 0;
        dst[0] = 0;
    }
    u32 n = m_count;
    u32* ret = m_first + n * 4;
    ++m_count;
    return ret;
}

template<int TAG>
void PairEntryVec<TAG>::Set54(u32 v) {
    for (s32 i = 0; i < m_count; ++i) {
        PairEntry* e = m_entries + i;
        PairPick(e->m_holder, e->m_index)->m_val54 = v;
    }
}

template<int TAG>
void PairEntryVec<TAG>::Add54(u32 v) {
    for (s32 i = 0; i < m_count; ++i) {
        PairEntry* e = m_entries + i;
        PairPick(e->m_holder, e->m_index)->m_val54 += v;
    }
}

template<int TAG>
s32 PairEntryVec<TAG>::Count54(u32 v) const {
    s32 n = 0;
    s32 c = m_count;
    if (c > 0) {
        const PairEntry* e = m_entries;
        do {
            if (PairPick(e->m_holder, e->m_index)->m_val54 == v) {
                ++n;
            }
            e += 1;
            --c;
        } while (c != 0);
    }
    return n;
}

// FUNCTION: SpinTires.exe 0x00618de0 ?Set54@?$PairEntryVec@$0A@@exe_r@@QAEXI@Z size=57
template void PairEntryVec<0>::Set54(u32);

// FUNCTION: SpinTires.exe 0x00618e20 ?Add54@?$PairEntryVec@$00@exe_r@@QAEXI@Z size=57
template void PairEntryVec<1>::Add54(u32);

// FUNCTION: SpinTires.exe 0x00618e60 ?Count54@?$PairEntryVec@$01@exe_r@@QBEHI@Z size=59
template s32 PairEntryVec<2>::Count54(u32) const;

// FUNCTION: SpinTires.exe 0x00617920 ?CrossXY@exe_r@@YAHPAUOrient@1@HH@Z size=71
s32 __cdecl CrossXY(Orient* o, s32 py, s32 px) {
    Vec2i* a = o->m_table[(9 >> (o->m_index * 2)) & 3];
    Vec2i* b = o->m_table[o->m_index];
    return (b->m_y - a->m_y) * (px - a->m_x) -
           (b->m_x - a->m_x) * (py - a->m_y);
}

// FUNCTION: SpinTires.exe 0x00631610 ?PairOrdered@exe_r@@YI_NPAUTaggedHolder@1@@Z size=76
bool __fastcall PairOrdered(TaggedHolder* h) {
    s32 idx = *(s32*)((u8*)h + 4);
    PairObj* b = h->m_slots[(9 >> (idx * 2)) & 3];
    PairObj* a = *(PairObj**)((u8*)h + 8 + idx * 4);
    if ((a->m_x < b->m_x) ||
        ((a->m_x <= b->m_x && a->m_y <= b->m_y) ||
         (h->m_flags[idx] & ~3u) == 0)) {
        return true;
    }
    return false;
}

// FUNCTION: SpinTires.exe 0x0062a4d0 ?PairHasFree@exe_r@@YI_NPAUTaggedHolder@1@@Z size=72
bool __fastcall PairHasFree(TaggedHolder* h) {
    s32 i = 0;
    s32 n = *(s32*)((u8*)h + 4);
    if (n > 0) {
        TaggedEntry* e = (TaggedEntry*)h;
        do {
            s32 idx = e->m_index;
            if ((e->m_holder->m_flags[idx] & ~3u) == 0) {
                return true;
            }
            idx = (9 >> (idx * 2)) & 3;
            if ((e->m_holder->m_flags[idx] & ~3u) == 0) {
                return true;
            }
            ++i;
            e += 1;
        } while (i < n);
    }
    return false;
}

template<int STRIDE>
s32 FindVec<STRIDE>::Find(const u32* key, s32 start, s32 end) const {
    if (end < 0) {
        end = m_count;
    }
    if (start < end) {
        const u32* p = m_first + start * STRIDE;
        do {
            if (p[0] == key[0] && (STRIDE == 1 || p[1] == key[1])) {
                return start;
            }
            ++start;
            p += STRIDE;
        } while (start < end);
        return -1;
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00610630 ?Find@?$FindVec@$00@exe_r@@QBEHPBIHH@Z size=51
template s32 FindVec<1>::Find(const u32*, s32, s32) const;

// FUNCTION: SpinTires.exe 0x00617a60 ?Find@?$FindVec@$03@exe_r@@QBEHPBIHH@Z size=64
template s32 FindVec<4>::Find(const u32*, s32, s32) const;

// FUNCTION: SpinTires.exe 0x00611c30 ?SwapBits22@exe_r@@YAXPAUWordPair22@1@0@Z size=58
void __cdecl SwapBits22(WordPair22* dst, WordPair22* src) {
    dst->m_flags ^= (src->m_flags ^ dst->m_flags) & 0x10;
    u16 t = (dst->m_flags ^ src->m_flags) & 0x1f;
    src->m_flags = dst->m_flags ^ t;
    src->m_word24 = dst->m_word24;
}

struct VirtCmpAlloc {
    virtual float Slot0(u32 a, u32 b, u32 one);
    virtual float Slot1(u32 a, u32 b, u32 one);
};

// FUNCTION: SpinTires.exe 0x00613b40 ?Leq@VirtCmp@exe_r@@QAE_NIII@Z size=45
bool __thiscall VirtCmp::Leq(u32 a, u32 b, u32 c) {
    float r = ((VirtCmpAlloc*)m_vptr)->Slot1(b, c, 1);
    return r <= *(float*)&c;
}

// FUNCTION: SpinTires.exe 0x0063b0f0 ?Forward@FwdTo1C@exe_r@@QAEII@Z size=25
// RELOC: 0xf REL32 ?Call@FwdTarget@exe_r@@QAEXII@Z
u32 __thiscall FwdTo1C::Forward(u32 arg) {
    ((FwdTarget*)arg)->Call(m_ptr1C, 0);
    return arg;
}

// FUNCTION: SpinTires.exe 0x0063ac70 ?Init@InitReturnedObj@exe_r@@QAEXIII@Z size=48
// RELOC: 0x4 REL32 @FUN_00632d40@4
void __thiscall InitReturnedObj::Init(u32 a, u32 b, u32 c) {
    NodeInit3* n = (NodeInit3*)FUN_00632d40((u8*)this + 0x20);
    if (n != 0) {
        n->a = a;
        n->b = b;
        n->c = c;
        n->d = 0;
        n->e = 0;
    }
}

struct Div4Alloc {
    virtual u32 Slot0();
    virtual u32 Slot1();
    virtual u32 Slot2();
    virtual u32 Slot3(u32* p);
};

// FUNCTION: SpinTires.exe 0x00612be0 ?CallDiv4@Div4Virt@exe_r@@QAEIPAI@Z size=50
u32 __thiscall Div4Virt::CallDiv4(u32* value) {
    u32 v = *value * 4;
    u32 r = ((Div4Alloc*)m_vptr)->Slot3(&v);
    s32 sv = (s32)v;
    *value = (u32)((sv + ((sv >> 31) & 3)) >> 2);
    return r;
}

template<int OFF, int WHICH, int TAG>
void* __fastcall PoolPop<OFF, WHICH, TAG>::Pop() {
    u32* holder = m_holder[0];
    if (holder == 0 || *(u32**)((u8*)holder + OFF) == 0) {
        holder = (u32*)PoolSource<WHICH>::Get();
    }
    if (holder == 0) {
        return 0;
    }
    u32* node = *(u32**)((u8*)holder + OFF);
    *(u32**)((u8*)holder + OFF) = *(u32**)node;
    ((u32**)node)[(0x20 + (OFF - 0x600) / 0x20) / 4] = holder;
    ++*((s32*)((u8*)holder + OFF + 0xC));
    node[1] = 0;
    node[0] = (u32)m_holder[1];
    if (m_holder[1] != 0) {
        *(u32**)((u8*)m_holder[1] + 4) = node;
    }
    ++m_count;
    m_holder[1] = node;
    return node;
}

// FUNCTION: SpinTires.exe 0x00632d40 ?Pop@?$PoolPop@$0IAA@$03$0A@@exe_r@@QAIPAXXZ size=93
// RELOC: 0x15 REL32 _FUN_00618910
template void* __fastcall PoolPop<0x800, 4, 0>::Pop();

// FUNCTION: SpinTires.exe 0x0062a5e0 ?DestroyRelease@VtDrainA@exe_r@@QAEPAU12@E@Z size=92
// RELOC: 0x10 REL32 @FUN_00621320@4
// RELOC: 0x17 REL32 @FUN_00620a10@4
// RELOC: 0x21 REL32 @FUN_006212b0@4
// RELOC: 0x28 REL32 @FUN_006209a0@4
// RELOC: 0x3a DIR32 _g_exe_r_TlsIndex
// RELOC: 0x41 DIR32 __imp__TlsGetValue@4
VtDrainA* VtDrainA::DestroyRelease(u8 flags) {
    m_vptr = (void*)0x00bf4d6c;
    FUN_00621320((u8*)this + 0x18);
    FUN_00620a10((u8*)this + 0x18);
    FUN_006212b0((u8*)this + 0x8);
    FUN_006209a0((u8*)this + 0x8);
    m_vptr = (void*)0x00bece58;
    if (flags & 1) {
        Heap* heap = (Heap*)TlsGetValue(g_exe_r_TlsIndex);
        heap->m_alloc->Release(this, m_size04);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00639010 ?DestroyRelease@VtDrainB@exe_r@@QAEPAU12@E@Z size=92
// RELOC: 0x10 REL32 @FUN_00623cc0@4
// RELOC: 0x17 REL32 @FUN_006216d0@4
// RELOC: 0x21 REL32 @FUN_00623c50@4
// RELOC: 0x28 REL32 @FUN_00621660@4
// RELOC: 0x3a DIR32 _g_exe_r_TlsIndex
// RELOC: 0x41 DIR32 __imp__TlsGetValue@4
VtDrainB* VtDrainB::DestroyRelease(u8 flags) {
    m_vptr = (void*)0x00bf4eb4;
    FUN_00623cc0((u8*)this + 0x18);
    FUN_006216d0((u8*)this + 0x18);
    FUN_00623c50((u8*)this + 0x8);
    FUN_00621660((u8*)this + 0x8);
    m_vptr = (void*)0x00bece58;
    if (flags & 1) {
        Heap* heap = (Heap*)TlsGetValue(g_exe_r_TlsIndex);
        heap->m_alloc->Release(this, m_size04);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00638d50 ?Compare@FlaggedCmp@exe_r@@QAEPAU12@PAIH@Z size=128
// RELOC: 0x73 REL32 @FUN_006313f0@4
FlaggedCmp* __thiscall FlaggedCmp::Compare(u32* objA, s32 idx) {
    m_holder = objA;
    m_index = idx;
    if (objA != 0) {
        u32* b = *(u32**)((u8*)objA + 8 + ((9 >> (idx * 2)) & 3) * 4);
        u32* a = *(u32**)((u8*)objA + 8 + idx * 4);
        int off = (int)a - (int)b;
        float* p = (float*)((u8*)b + 0x20);
        int i = 0;
        do {
            if (*(float*)((u8*)p + off) < *p) {
                break;
            }
            if (*(float*)((u8*)p + off) > *p) {
                if ((*(u32*)((u8*)objA + 0x14 + idx * 4) & ~3u) != 0) {
                    FUN_006313f0(this);
                }
                break;
            }
            ++i;
            ++p;
        } while (i < 3);
    }
    return this;
}

template<int SHIFT, int TLS_SIZE, int TAG>
DestroyVec<SHIFT, TLS_SIZE, TAG>* DestroyVec<SHIFT, TLS_SIZE, TAG>::Destroy(u8 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if ((cap & 0x80000000u) == 0) {
        ((Alloc2*)g_exe_r_alloc)->Deallocate(m_first, (cap & 0x3fffffffu) * (1u << SHIFT));
    }
    m_first = 0;
    m_cap = 0x80000000u;
    if (flags & 1) {
        Heap* heap = (Heap*)TlsGetValue(g_exe_r_TlsIndex);
        heap->m_alloc->Release(this, TLS_SIZE);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00633070 ?Destroy@?$DestroyVec@$03$0M@$0A@@exe_r@@QAEPAU12@E@Z size=97
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
// RELOC: 0x43 DIR32 _g_exe_r_TlsIndex
// RELOC: 0x4a DIR32 __imp__TlsGetValue@4
template DestroyVec<4, 0xC, 0>* DestroyVec<4, 0xC, 0>::Destroy(u8);

// FUNCTION: SpinTires.exe 0x006330e0 ?Destroy@?$DestroyVec@$05$0M@$00@exe_r@@QAEPAU12@E@Z size=97
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
// RELOC: 0x43 DIR32 _g_exe_r_TlsIndex
// RELOC: 0x4a DIR32 __imp__TlsGetValue@4
template DestroyVec<6, 0xC, 1>* DestroyVec<6, 0xC, 1>::Destroy(u8);

// FUNCTION: SpinTires.exe 0x0063af80 ?Destroy@?$DestroyVec@$01$0BE@$01@exe_r@@QAEPAU12@E@Z size=98
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x28 DIR32 _g_exe_r_alloc
// RELOC: 0x44 DIR32 _g_exe_r_TlsIndex
// RELOC: 0x4b DIR32 __imp__TlsGetValue@4
template DestroyVec<2, 0x14, 2>* DestroyVec<2, 0x14, 2>::Destroy(u8);

// FUNCTION: SpinTires.exe 0x0062a710 ?Destroy@?$DestroyVec@$02$0M@$02@exe_r@@QAEPAU12@E@Z size=100
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
// RELOC: 0x46 DIR32 _g_exe_r_TlsIndex
// RELOC: 0x4d DIR32 __imp__TlsGetValue@4
template DestroyVec<3, 0xC, 3>* DestroyVec<3, 0xC, 3>::Destroy(u8);

// FUNCTION: SpinTires.exe 0x00632520 ?Destroy@?$DestroyVec@$02$0M@$03@exe_r@@QAEPAU12@E@Z size=100
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
// RELOC: 0x46 DIR32 _g_exe_r_TlsIndex
// RELOC: 0x4d DIR32 __imp__TlsGetValue@4
template DestroyVec<3, 0xC, 4>* DestroyVec<3, 0xC, 4>::Destroy(u8);

// FUNCTION: SpinTires.exe 0x006398a0 ?Init@InitFromPop@exe_r@@QAEXIII@Z size=55
// RELOC: 0x4 REL32 @FUN_006326a0@4
void __thiscall InitFromPop::Init(u32 a, u32 b, u32 flags) {
    u32* n = FUN_006326a0((u8*)this + 0x10);
    if (n != 0) {
        n[2] = a;
        u32 f = flags;
        n[3] = b;
        n[4] = (f & 1) | (~(f >> 2) << 2);
    }
}

// FUNCTION: SpinTires.exe 0x0063cb90 ?Release@VecWithOwner@exe_r@@QAEXPAU12@@Z size=93
// RELOC: 0x1c DIR32 _g_exe_r_alloc
// RELOC: 0x31 DIR32 _g_exe_r_alloc
// RELOC: 0x54 REL32 ?Release@OwnerReleaser@exe_r@@QAEXPAX@Z
void __thiscall VecWithOwner::Release(VecWithOwner* v) {
    if (v != 0) {
        u32 cap = v->m_cap;
        v->m_count = 0;
        if ((cap & 0x80000000u) == 0) {
            ((Alloc2*)g_exe_r_alloc)->Deallocate(v->m_first, (cap & 0x3fffffffu) * 4);
        }
        v->m_first = 0;
        v->m_cap = 0x80000000u;
        u32* owner = v->m_owner;
        if ((owner[0x60C / 4] += -1) == 0) {
            ((OwnerReleaser*)this)->Release(owner);
        }
    }
}

template<int ELEM, int TAG>
u32* PushZeroRet<ELEM, TAG>::Push() {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, ELEM);
    }
    u32* dst = m_first + m_count * (ELEM / 4);
    if (dst != 0) {
        if (ELEM == 0x10) {
            dst[3] = 0;
            dst[1] = 0;
            dst[0] = 0;
        } else {
            dst[0] = 0;
            dst[1] = 0;
            dst[2] = 0;
            dst[3] = 0;
            dst[4] = 0;
        }
    }
    u32 n = m_count;
    u32* ret = m_first + n * (ELEM / 4);
    ++m_count;
    return ret;
}

// FUNCTION: SpinTires.exe 0x0062a3c0 ?Push@?$PushZeroRet@$0BA@$0A@@exe_r@@QAEPAIXZ size=68
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
template u32* PushZeroRet<0x10, 0>::Push();

// FUNCTION: SpinTires.exe 0x00623c00 ?Push@?$PushZeroRet@$0BE@$00@exe_r@@QAEPAIXZ size=80
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
template u32* PushZeroRet<0x14, 1>::Push();

// FUNCTION: SpinTires.exe 0x00622700 ?Push@PairFromFields@exe_r@@QAEIPBUSrc28@2@0@Z size=78
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
u32 __thiscall PairFromFields::Push(const Src28* a, const Src28* b) {
    PairFromFieldsVec* v = m_vec;
    if (v->m_count == (v->m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, v, 8);
    }
    u32* dst = v->m_first + v->m_count * 2;
    u32 n = v->m_count;
    ++v->m_count;
    dst[0] = ((u32*)a->m_field30)[0x28 / 4];
    dst[1] = ((u32*)b->m_field30)[0x28 / 4];
    return 1;
}

// FUNCTION: SpinTires.exe 0x0063af20 ??$ClearVecRange@$03$0A@@exe_r@@YAXPAIH@Z size=90
// RELOC: 0x36 DIR32 _g_exe_r_alloc
// RELOC: 0x3f DIR32 _g_exe_r_alloc
template void __cdecl ClearVecRange<4, 0>(u32*, int);

template<int STRIDE, int SWAPPED, int TAG>
u32* HashTable<STRIDE, SWAPPED, TAG>::Find(u32 hash, const u32* key) {
    HashBucket& b = m_buckets[hash % m_bucketCount];
    u32 n = b.m_count;
    u32* e = b.m_entries;
    if (n > 0) {
        u32* p = e;
        for (u32 i = 0; i < n; ++i) {
            if ((p[0] == key[0] && p[1] == key[1]) ||
                (SWAPPED != 0 && p[1] == key[0] && p[0] == key[1])) {
                return p;
            }
            p += STRIDE;
        }
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00620c40 ?Find@?$HashTable@$03$0A@$00@exe_r@@QAEPAIIPBI@Z size=117
template u32* HashTable<5, 1, 0>::Find(u32, const u32*);

// FUNCTION: SpinTires.exe 0x00621980 ?Find@?$HashTable@$04$00$0A@@exe_r@@QAEPAIIPBI@Z size=103
template u32* HashTable<4, 0, 1>::Find(u32, const u32*);

template<int INNER_SIZE, int TAG>
void __fastcall DestroyNested<INNER_SIZE, TAG>::Destroy() {
    RelCapVec12* elems = m_elems;
    RelCapVec12* const* elemsView = &elems;
    int n = (int)m_count - 1;
    if (n >= 0) {
        u32* e = (u32*)((u8*)(*elemsView) + 8 + n * 12);
        do {
            u32 cap = e[0];
            e[-1] = 0;
            if ((cap & 0x80000000u) == 0) {
                ((Alloc2*)g_exe_r_alloc)->Deallocate((void*)e[-2],
                    (cap & 0x3fffffffu) * INNER_SIZE);
            }
            e[-2] = 0;
            e[0] = 0x80000000u;
            --n;
            e -= 3;
        } while (n >= 0);
    }
    u32 cap = m_cap;
    m_count = 0;
    if ((cap & 0x80000000u) == 0) {
        ((Alloc2*)g_exe_r_alloc)->Deallocate(m_elems, (cap & 0x3fffffffu) * 12);
    }
    m_elems = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0063f510 ?Destroy@?$DestroyNested@$0BE@$0A@@exe_r@@QAIXXZ size=146
// RELOC: 0x3b DIR32 _g_exe_r_alloc
// RELOC: 0x44 DIR32 _g_exe_r_alloc
// RELOC: 0x71 DIR32 _g_exe_r_alloc
// RELOC: 0x7f DIR32 _g_exe_r_alloc
template void __fastcall DestroyNested<20, 0>::Destroy();

// FUNCTION: SpinTires.exe 0x00611080 ?Find@Vec12Vec@exe_r@@QBEHPBMHH@Z size=186
s32 Vec12Vec::Find(const float* key, s32 start, s32 end) const {
    if (end < 0) {
        end = m_count;
    }
    if (start < end) {
        float** p = m_items + start;
        do {
            const float* v = *p;
            u32 m0 = 0;
            if (v[0] == key[0]) m0 |= 1;
            u32 m1 = 0;
            if (v[1] == key[1]) m1 |= 2;
            u32 m2 = 0;
            if (v[2] == key[2]) m2 |= 4;
            u32 m3 = 0;
            if (v[3] == key[3]) m3 |= 8;
            if (((m3 | m2 | m1 | m0) & 7) == 7) {
                return start;
            }
            ++start;
            ++p;
        } while (start < end);
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00610ff0 ?Find@FindPair20Vec@exe_r@@QBEHPBIHH@Z size=79
s32 FindPair20Vec::Find(const u32* key, s32 start, s32 end) const {
    if (end < 0) {
        end = m_count;
    }
    if (start < end) {
        u32 k0 = key[0];
        u32* p = m_first + start * 5;
        do {
            if ((k0 == p[0] && key[1] == p[1]) ||
                (k0 == p[1] && key[1] == p[0])) {
                return start;
            }
            ++start;
            p += 5;
        } while (start < end);
    }
    return -1;
}

template<int INNER_SIZE, int TAG>
void __fastcall ClearInner<INNER_SIZE, TAG>::Clear() {
    RelCapVec12* elems = m_elems;
    RelCapVec12* const* elemsView = &elems;
    int n = (int)m_count - 1;
    if (n >= 0) {
        u32* e = (u32*)((u8*)(*elemsView) + 8 + n * 12);
        do {
            u32 cap = e[0];
            e[-1] = 0;
            if ((cap & 0x80000000u) == 0) {
                ((Alloc2*)g_exe_r_alloc)->Deallocate((void*)e[-2],
                    (cap & 0x3fffffffu) * INNER_SIZE);
            }
            e[-2] = 0;
            e[0] = 0x80000000u;
            --n;
            e -= 3;
        } while (n >= 0);
        m_count = 0;
        return;
    }
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x0063b960 ?Clear@?$ClearInner@$0BE@$0A@@exe_r@@QAIXXZ size=109
// RELOC: 0x3b DIR32 _g_exe_r_alloc
// RELOC: 0x44 DIR32 _g_exe_r_alloc
template void __fastcall ClearInner<20, 0>::Clear();

} // namespace exe_r

// ---------------------------------------------------------------------------
// Third-pass field report (largest-first reconstruction). Baseline 7799/10851 B
// -> 8579/15155 B exact (+780 B, +11 functions MATCH, zero regressions).
//
// New exact MATCHes (bytes): Bounds4<0..2>::Overlaps are near-match only;
// Set54/Add54/Count54 (57+57+59), InitReturnedObj::Init (48),
// VtDrainA/B::DestroyRelease (92+92), PairFromFields::Push (78),
// PushZeroRet<0x10/0x14>::Push (68+80), PushZero16Vec::Push (70),
// FindPair20Vec::Find (79).
//
// Walls documented and stopped on:
//  * 0x0062ad90 (23164 B), 0x00633150 (23036 B), 0x00623e10 (23002 B),
//    0x0061bad0 (18842 B): 18-23 KB unrolled x87 physics/solver bodies with
//    3 KB aligned frames (0x62ad90: `and esp,-16; sub esp,0xd14`) and
//    indirect virtual calls (0x613b20, 0x8135d0, 0x8bab04). Wall class 2/3
//    (inline/call-set + control flow); no standard-ABI leaf structure to pin.
//  * 0x00632d40 (93 B), 0x0062abc0 (93 B), 0x006326a0 (93 B), 0x0062aae0
//    (102 B), 0x0062aa70/0x0062ab50 (102 B): LTCG-ABI (class 5). First
//    differing instruction `movl (%esi),%ecx` (target) vs
//    `movl (%esi),%eax` (base); callee FUN_00618910/0x617300/0x617370/
//    0x6183a0 takes `this` in ECX (custom register).
//  * 0x0063f510/0x0063da20/0x0063b9d0/0x0063fe50/0x0063bba0/0x0063ec20,
//    0x0063b960/0x0063d9b0/0x0063cb20/0x00631e10/0x0063bb30, 0x0063af20/
//    0x00631840/0x0063abb0/0x0063ab50: register/schedule (class 4). First
//    differing instruction `testl %eax,%eax; js` (target) vs
//    `cmpl %ebx,%eax; jl` (base) — target keeps a zero register live for
//    both the sign test and field zeroing.
//  * 0x00633070/0x006330e0/0x0063af80/0x0062a710/0x00632520 (94.8%):
//    register/schedule (class 4). First differing instruction
//    `andl $0x3fffffff,%eax` (target) vs `shll $SHIFT,%eax` (base), plus
//    `js` vs `jl`; non-CSE reload of the capacity word.
//  * 0x00611f00/0x00612010/0x00612110 (58.2%, 250 B): FP operand order
//    (class 4/6). First differing `flds 0x10(%ecx)` (target) vs
//    `flds 0x20(%edx)` (base); `/fp:precise` keeps the unordered test for
//    `>=` while the target uses `test $1,%ah; jne` with this-first loads.
//  * 0x00620c40/0x00621980, 0x00611080, 0x0063a1d0/0x006398e0 (2 KB+):
//    control-flow / register-schedule residue; first differing instructions
//    `movl (%ecx),%ecx` vs `movl (%ecx),%eax` (0x620c40) and
//    `pushl %ecx` extra prologue (0x11080).
// ---------------------------------------------------------------------------

// === WAVE 31 EXACT-TWIN HARVEST (exe_r) ===
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" unsigned long g_TlsIdx_00CBA834; // SpinTires.exe 0x00cba834
extern "C" char g_exe_00c9d034[];

struct W30_AfTlsArena {
    u8 m_pad00[8];
    u32 m_limit;
    u32 m_cur;
    u32 m_end;
    u32 m_guard;
};
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_limit, 8);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_guard, 0x14);
struct W30_Arena105Method { void* Alloc(u32 sz); };
namespace exe_q { struct TlsAllocHelper { void Alloc(void* p, u32 bytes); }; }
struct W30_Alloc2 {
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Deallocate(void* p, u32 bytes);
};
struct Reserve105_0062a850 {
    void* m_data;
    u32 m_count;
    u32 m_cap;
    void* m_tail;
    u32 m_n;
    void* Init(u32 n);
};
DECOMP_OFFSET_ASSERT(Reserve105_0062a850, m_tail, 0x0c);
DECOMP_OFFSET_ASSERT(Reserve105_0062a850, m_n, 0x10);
struct AfDestruct143_0062a8c0 {
    void* m_data;
    u32 m_count;
    u32 m_capacity;
    void* m_tail;
    u32 m_n;
    void Destroy();
};
DECOMP_OFFSET_ASSERT(AfDestruct143_0062a8c0, m_n, 0x10);

// FUNCTION: SpinTires.exe 0x0062a850 ?Init@Reserve105_0062a850@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 @FUN_005a25a0@4
void* Reserve105_0062a850::Init(u32 n) {
    m_data = 0; m_count = 0; m_cap = 0x80000000u; m_n = n;
    void* p = 0;
    if (n != 0) {
        W30_AfTlsArena* a = (W30_AfTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
        u32 sz = (n * 4 + 0x7f) & ~0x7fu;
        u32 cur = a->m_cur;
        u32 next = cur + sz;
        if ((s32)sz <= (s32)a->m_limit && next <= a->m_end) {
            a->m_cur = next;
            p = (void*)cur;
        } else {
            p = ((W30_Arena105Method*)a)->Alloc(sz);
        }
    }
    m_cap = n | 0x80000000u;
    m_data = p;
    m_tail = p;
    return this;
}

// FUNCTION: SpinTires.exe 0x0062a8c0 ?Destroy@AfDestruct143_0062a8c0@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@TlsAllocHelper@exe_q@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_exe_00c9d034
// RELOC: 0x7d DIR32 _g_exe_00c9d034
void AfDestruct143_0062a8c0::Destroy() {
    void* p = m_tail;
    if (p == m_data) { m_count = 0; }
    u32 n = m_n;
    W30_AfTlsArena* a = (W30_AfTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 bytes = (n * 4 + 0x7f) & ~0x7fu;
    u32 aligned = (bytes + 0xf) & ~0xfu;
    if ((s32)bytes <= (s32)a->m_limit && (u32)p + aligned == a->m_cur && a->m_guard != (u32)p) {
        a->m_cur = (u32)p;
    } else {
        ((exe_q::TlsAllocHelper*)a)->Alloc(p, aligned);
    }
    m_count = 0;
    u32 cap = m_capacity;
    u32 own = 0x80000000u;
    if (!(cap & own)) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_capacity = own;
    m_data = 0;
}
