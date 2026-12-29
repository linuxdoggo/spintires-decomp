#include "exe/w52_leaves.h"
#include "exe/hk_bvh_w38.h"

#include <math.h>

extern "C" {
u32 g_W52_TlsIndex; // SpinTires.exe 0x00cba834
u32 g_W52_Alloc;    // SpinTires.exe 0x00c9d034

void __cdecl FUN_00597460(void* alloc, void* vec, int elemSize);
void* __cdecl FUN_00595040(void* tlsAlloc, unsigned int size);
void* __cdecl FUN_00594fd0(void* tlsAlloc, unsigned int alignment, unsigned int size);
void __cdecl FUN_00845400(void* arg1, w52_leaves::LocalSpan20* s, void* arg2);
void __cdecl FUN_00846190(void* arg1, w52_leaves::LocalSpan20* s, void* arg2);
void __cdecl FUN_008584c0(void* arg1, w52_leaves::LocalSpan20* s, void* arg2);
void __cdecl FUN_0084dd20(void* arg1, void* arg2, w52_leaves::LocalSpan20* s, void* arg3);

w52_leaves::HkRot3 g_W52_IdentityRot; // SpinTires.exe 0x00bed100
float g_W52_Half;                     // SpinTires.exe 0x00bed080
double g_W52_ZeroD;                   // SpinTires.exe 0x00c56d58
w52_leaves::Vec4Unaligned g_W52_LerpBase[4]; // SpinTires.exe 0x00cc60b0
u32 g_W52_Vtbl_00c02fa4;
u32 g_W52_Vtbl_00c03044;
u32 g_W52_Vtbl_00c03184;
u32 g_W52_Vtbl_00c031d4;
}

namespace w52_leaves {

// ---------------------------------------------------------------------------
// Part A.1: TLS bump-allocated LocalSpan20 wrappers (twins of 0x0085ab30).
// ---------------------------------------------------------------------------
template<int BUMP, int STRIDE>
struct LocalArrayW52 {
    void* m_data;
    u32 m_size;
    s32 m_capacity;
    void* m_localBuf;
    u32 m_localCap;

    __forceinline LocalArrayW52() {
        m_data = 0;
        m_size = 0;
        m_capacity = 0x80000000;
        m_localCap = 0x40;
        TlsHeap* h = (TlsHeap*) TlsGetValue(g_W52_TlsIndex);
        const int n = (BUMP + 0x7f) & ~0x7f;
        u32 old = h->m_bump;
        u32 end = old + n;
        void* p;
        if ((s32) n <= h->m_limit && end <= h->m_end) {
            h->m_bump = end;
            p = (void*) old;
        } else {
            p = h->Allocate(n);
        }
        m_data = p;
        m_localBuf = p;
        m_capacity = 0x80000040;
    }

    static __forceinline void deallocateLocal(void* buf, int cap) {
        TlsHeap* h2 = (TlsHeap*) TlsGetValue(g_W52_TlsIndex);
        int n2 = (cap * STRIDE + 0x7f) & ~0x7f;
        int a = (n2 + 0xf) & ~0xf;
        if (n2 <= h2->m_limit) {
            if ((u8*) buf + a == (u8*) h2->m_bump && (void*) h2->m_last != buf) {
                h2->m_bump = (u32) buf;
                return;
            }
        }
        h2->Shrink(buf, a);
    }

    __forceinline ~LocalArrayW52() {
        if (m_localBuf == m_data) {
            m_size = 0;
        }
        deallocateLocal(m_localBuf, (int) m_localCap);
        m_size = 0;
        if ((m_capacity & 0x80000000) == 0) {
            AllocVtbl* vt = *(AllocVtbl**)&g_W52_Alloc;
            vt->m_free(&g_W52_Alloc, m_data, (m_capacity & 0x3fffffff) * STRIDE);
        }
    }
};

template<int BUMP, int STRIDE, void (__cdecl* FN)(void*, LocalSpan20*, void*)>
static __forceinline void __cdecl TlsSpanWrap2(void* arg1, void* arg2) {
    LocalArrayW52<BUMP, STRIDE> s;
    FN(arg1, (LocalSpan20*)&s, arg2);
}

template<int BUMP, int STRIDE, void (__cdecl* FN)(void*, void*, LocalSpan20*, void*)>
static __forceinline void __cdecl TlsSpanWrap3(void* arg1, void* arg2, void* arg3) {
    LocalArrayW52<BUMP, STRIDE> s;
    FN(arg1, arg2, (LocalSpan20*)&s, arg3);
}

} // namespace w52_leaves

// FUNCTION: SpinTires.exe 0x00847140 _FUN_00847140 size=257
// RELOC: 0x04 DIR32 _g_W52_TlsIndex
// RELOC: 0x0b DIR32 __imp__TlsGetValue@4
// RELOC: 0x55 REL32 ?Allocate@TlsHeap@w52_leaves@@QAEPAXI@Z
// RELOC: 0x79 REL32 _FUN_00845400
// RELOC: 0x90 DIR32 _g_W52_TlsIndex
// RELOC: 0xc9 REL32 ?Shrink@TlsHeap@w52_leaves@@QAEXPAXI@Z
// RELOC: 0xe2 DIR32 _g_W52_Alloc
// RELOC: 0xf7 DIR32 _g_W52_Alloc
extern "C" void __cdecl FUN_00847140(void* arg1, void* arg2) {
    w52_leaves::TlsSpanWrap2<0xc00, 48, FUN_00845400>(arg1, arg2);
}

// FUNCTION: SpinTires.exe 0x00847250 _FUN_00847250 size=257
// RELOC: 0x04 DIR32 _g_W52_TlsIndex
// RELOC: 0x0b DIR32 __imp__TlsGetValue@4
// RELOC: 0x55 REL32 ?Allocate@TlsHeap@w52_leaves@@QAEPAXI@Z
// RELOC: 0x79 REL32 _FUN_00846190
// RELOC: 0x90 DIR32 _g_W52_TlsIndex
// RELOC: 0xc9 REL32 ?Shrink@TlsHeap@w52_leaves@@QAEXPAXI@Z
// RELOC: 0xe2 DIR32 _g_W52_Alloc
// RELOC: 0xf7 DIR32 _g_W52_Alloc
extern "C" void __cdecl FUN_00847250(void* arg1, void* arg2) {
    w52_leaves::TlsSpanWrap2<0xc00, 48, FUN_00846190>(arg1, arg2);
}

// FUNCTION: SpinTires.exe 0x00851a60 _FUN_00851a60 size=257
// RELOC: 0x04 DIR32 _g_W52_TlsIndex
// RELOC: 0x0b DIR32 __imp__TlsGetValue@4
// RELOC: 0x55 REL32 ?Allocate@TlsHeap@w52_leaves@@QAEPAXI@Z
// RELOC: 0x7e REL32 _FUN_0084dd20
// RELOC: 0x95 DIR32 _g_W52_TlsIndex
// RELOC: 0xcc REL32 ?Shrink@TlsHeap@w52_leaves@@QAEXPAXI@Z
// RELOC: 0xee DIR32 _g_W52_Alloc
// RELOC: 0xf7 DIR32 _g_W52_Alloc
extern "C" void __cdecl FUN_00851a60(void* arg1, void* arg2, void* arg3) {
    w52_leaves::TlsSpanWrap3<0x100, 4, FUN_0084dd20>(arg1, arg2, arg3);
}

// FUNCTION: SpinTires.exe 0x0085ac40 _FUN_0085ac40 size=257
// RELOC: 0x04 DIR32 _g_W52_TlsIndex
// RELOC: 0x0b DIR32 __imp__TlsGetValue@4
// RELOC: 0x55 REL32 ?Allocate@TlsHeap@w52_leaves@@QAEPAXI@Z
// RELOC: 0x79 REL32 _FUN_008584c0
// RELOC: 0x90 DIR32 _g_W52_TlsIndex
// RELOC: 0xc9 REL32 ?Shrink@TlsHeap@w52_leaves@@QAEXPAXI@Z
// RELOC: 0xe2 DIR32 _g_W52_Alloc
// RELOC: 0xf7 DIR32 _g_W52_Alloc
extern "C" void __cdecl FUN_0085ac40(void* arg1, void* arg2) {
    w52_leaves::TlsSpanWrap2<0xc00, 48, FUN_008584c0>(arg1, arg2);
}

namespace w52_leaves {

// ---------------------------------------------------------------------------
// Part A.2: Nested vector destructors (twins of 0x0063f510).
// ---------------------------------------------------------------------------
template<int INNER_SIZE, int TAG>
void __fastcall DestroyNested12<INNER_SIZE, TAG>::Destroy() {
    CapVec12* elems = m_elems;
    CapVec12* const* elemsView = &elems;
    int n = (int)m_count - 1;
    if (n >= 0) {
        u32* e = (u32*)((u8*)(*elemsView) + 8 + n * 12);
        do {
            u32 cap = e[0];
            e[-1] = 0;
            if ((cap & 0x80000000u) == 0) {
                ((AllocObj*)&g_W52_Alloc)->Deallocate((void*)e[-2],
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
        ((AllocObj*)&g_W52_Alloc)->Deallocate(m_elems, (cap & 0x3fffffffu) * 12);
    }
    m_elems = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0063da20 ?Destroy@?$DestroyNested12@$0BE@$0A@@w52_leaves@@QAIXXZ size=146
// RELOC: 0x3b DIR32 _g_W52_Alloc
// RELOC: 0x44 DIR32 _g_W52_Alloc
// RELOC: 0x71 DIR32 _g_W52_Alloc
// RELOC: 0x7f DIR32 _g_W52_Alloc
template void __fastcall DestroyNested12<20, 0>::Destroy();

// FUNCTION: SpinTires.exe 0x00640590 ?Destroy@?$DestroyNested12@$0BE@$00@w52_leaves@@QAIXXZ size=146
// RELOC: 0x3b DIR32 _g_W52_Alloc
// RELOC: 0x44 DIR32 _g_W52_Alloc
// RELOC: 0x71 DIR32 _g_W52_Alloc
// RELOC: 0x7f DIR32 _g_W52_Alloc
template void __fastcall DestroyNested12<20, 1>::Destroy();

// FUNCTION: SpinTires.exe 0x0090c180 ?Destroy@DestroyNested24@w52_leaves@@QAEXPAUAllocObj@2@@Z size=146
// RELOC: 0x3b DIR32 _g_W52_Alloc
// RELOC: 0x44 DIR32 _g_W52_Alloc
void DestroyNested24::Destroy(AllocObj* alloc) {
    OuterEntry24* elems = m_elems;
    OuterEntry24* const* elemsView = &elems;
    int n = (int)m_count - 1;
    if (n >= 0) {
        u32* e = (u32*)((u8*)(*elemsView) + 0x14 + n * 24);
        do {
            u32 cap = e[0];
            e[-1] = 0;
            if ((cap & 0x80000000u) == 0) {
                ((AllocObj*)&g_W52_Alloc)->Deallocate((void*)e[-2],
                    (cap & 0x3fffffffu) * 12);
            }
            e[-2] = 0;
            e[0] = 0x80000000u;
            --n;
            e -= 6;
        } while (n >= 0);
    }
    u32 cap = m_cap;
    m_count = 0;
    if ((cap & 0x80000000u) == 0) {
        alloc->Deallocate(m_elems, (cap & 0x3fffffffu) * 24);
    }
    m_elems = 0;
    m_cap = 0x80000000u;
}

// ---------------------------------------------------------------------------
// Part A.3: Push-and-zero 16-byte record (twin of 0x0090c0c0).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005d09e0 ?Push@Push16Vec@w52_leaves@@QAEPAURec16Init@2@XZ size=79
// RELOC: 0x14 DIR32 _g_W52_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
Rec16Init* Push16Vec::Push() {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460(&g_W52_Alloc, this, 16);
    }
    Rec16Init* slot = (Rec16Init*)(m_data + m_count * 16);
    if (slot) {
        slot->m_00 = 0;
        slot->m_04 = 0;
        slot->m_06 = 0;
        slot->m_08 = 0;
    }
    return (Rec16Init*)(m_data + m_count++ * 16);
}

// ---------------------------------------------------------------------------
// Part A.4: TLS allocator tail-call forwarders (twins of 0x006b3180 family).
// ---------------------------------------------------------------------------
} // namespace w52_leaves

// FUNCTION: SpinTires.exe 0x00595d60 _FUN_00595d60 size=32
// RELOC: 0x01 DIR32 _g_W52_TlsIndex
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
// RELOC: 0x1c REL32 _FUN_00595040
extern "C" void* __cdecl FUN_00595d60(unsigned int size, unsigned int /*unused*/) {
    void* alloc = ((w52_leaves::TlsBlock*)TlsGetValue(g_W52_TlsIndex))->m_alloc;
    return FUN_00595040(alloc, size);
}

// FUNCTION: SpinTires.exe 0x005b7960 _FUN_005b7960 size=32
// RELOC: 0x01 DIR32 _g_W52_TlsIndex
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
// RELOC: 0x1c REL32 _FUN_00594fd0
extern "C" void* __cdecl FUN_005b7960(unsigned int size, unsigned int alignment, unsigned int /*unused*/) {
    void* alloc = ((w52_leaves::TlsBlock*)TlsGetValue(g_W52_TlsIndex))->m_alloc;
    return FUN_00594fd0(alloc, alignment, size);
}

namespace w52_leaves {

// ---------------------------------------------------------------------------
// Part A.5: TLS bump grow (twin of 0x00a009c0).
// ---------------------------------------------------------------------------
template<int Scale, int Tag>
void* TlsBumpGrow<Scale, Tag>::Grow(int n) {
    TlsHeap* tb = (TlsHeap*) TlsGetValue(g_W52_TlsIndex);
    int size = (n * Scale + 0x7f) & 0xffffff80;
    u32 old = tb->m_bump;
    u32 end = old + size;
    if (size > tb->m_limit || end > tb->m_end) {
        return tb->Allocate(size);
    }
    tb->m_bump = end;
    return (void*) old;
}

// FUNCTION: SpinTires.exe 0x00662f30 ?Grow@?$TlsBumpGrow@$01$0A@@w52_leaves@@SAPAXH@Z size=55
// RELOC: 0x01 DIR32 _g_W52_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x31 REL32 ?Allocate@TlsHeap@w52_leaves@@QAEPAXI@Z
template void* TlsBumpGrow<2, 0>::Grow(int);

} // namespace w52_leaves

// ---------------------------------------------------------------------------
// Part A.6: Zero-fill 16-byte struct array (twin of 0x00618ac0).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005a3ca0 _FUN_005a3ca0 size=37
extern "C" void __cdecl FUN_005a3ca0(w52_leaves::Elem16Zero* p, int n) {
    for (int i = 0; i < n; ++i) {
        p[i].m_00 = 0;
        p[i].m_04 = 0;
        p[i].m_08 = 0;
        p[i].m_0C = 0;
    }
}

// ---------------------------------------------------------------------------
// Part B.1: Havok constraint data constructors (0x007a0cc0..0x007a27b0).
// ---------------------------------------------------------------------------
namespace w52_leaves {

static __forceinline void copyIdentityRot(HkRot3& dst) {
    dst.m_col0 = g_W52_IdentityRot.m_col0;
    dst.m_col1 = g_W52_IdentityRot.m_col1;
    dst.m_col2 = g_W52_IdentityRot.m_col2;
}

static __forceinline void setZeroVec4(HkVec4& v) {
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
}

// FUNCTION: SpinTires.exe 0x007a0cc0 ??0HkpConstraintDataA@w52_leaves@@QAE@XZ size=316
// RELOC: 0x06 DIR32 _g_W52_Vtbl_00c02fa4
// RELOC: 0x2f DIR32 _g_W52_IdentityRot
// RELOC: 0x38 DIR32 _g_W52_IdentityRot addend=0x4
// RELOC: 0x41 DIR32 _g_W52_IdentityRot addend=0x8
// RELOC: 0x4a DIR32 _g_W52_IdentityRot addend=0xc
// RELOC: 0x53 DIR32 _g_W52_IdentityRot addend=0x10
// RELOC: 0x5c DIR32 _g_W52_IdentityRot addend=0x14
// RELOC: 0x65 DIR32 _g_W52_IdentityRot addend=0x18
// RELOC: 0x6e DIR32 _g_W52_IdentityRot addend=0x1c
// RELOC: 0x77 DIR32 _g_W52_IdentityRot addend=0x20
// RELOC: 0x80 DIR32 _g_W52_IdentityRot addend=0x24
// RELOC: 0x89 DIR32 _g_W52_IdentityRot addend=0x28
// RELOC: 0x92 DIR32 _g_W52_IdentityRot addend=0x2c
// RELOC: 0xa7 DIR32 _g_W52_IdentityRot
// RELOC: 0xb0 DIR32 _g_W52_IdentityRot addend=0x4
// RELOC: 0xb9 DIR32 _g_W52_IdentityRot addend=0x8
// RELOC: 0xc2 DIR32 _g_W52_IdentityRot addend=0xc
// RELOC: 0xcb DIR32 _g_W52_IdentityRot addend=0x10
// RELOC: 0xd4 DIR32 _g_W52_IdentityRot addend=0x14
// RELOC: 0xdd DIR32 _g_W52_IdentityRot addend=0x18
// RELOC: 0xe6 DIR32 _g_W52_IdentityRot addend=0x1c
// RELOC: 0xef DIR32 _g_W52_IdentityRot addend=0x20
// RELOC: 0xfb DIR32 _g_W52_IdentityRot addend=0x24
// RELOC: 0x107 DIR32 _g_W52_IdentityRot addend=0x28
// RELOC: 0x113 DIR32 _g_W52_IdentityRot addend=0x2c
HkpConstraintDataA::HkpConstraintDataA() {
    m_vtbl = &g_W52_Vtbl_00c02fa4;
    m_referenceCount = 1;
    m_userData = 0;
    m_atomsType = 2;
    m_a0 = 7;
    copyIdentityRot(m_tA.m_rot);
    setZeroVec4(m_tA.m_trans);
    copyIdentityRot(m_tB.m_rot);
    setZeroVec4(m_tB.m_trans);
    m_a2 = 0;
}

// FUNCTION: SpinTires.exe 0x007a1480 ??0HkpConstraintDataB@w52_leaves@@QAE@XZ size=345
// RELOC: 0x06 DIR32 _g_W52_Vtbl_00c03044
// RELOC: 0x2f DIR32 _g_W52_IdentityRot
// RELOC: 0x38 DIR32 _g_W52_IdentityRot addend=0x4
// RELOC: 0x41 DIR32 _g_W52_IdentityRot addend=0x8
// RELOC: 0x4a DIR32 _g_W52_IdentityRot addend=0xc
// RELOC: 0x53 DIR32 _g_W52_IdentityRot addend=0x10
// RELOC: 0x5c DIR32 _g_W52_IdentityRot addend=0x14
// RELOC: 0x65 DIR32 _g_W52_IdentityRot addend=0x18
// RELOC: 0x6e DIR32 _g_W52_IdentityRot addend=0x1c
// RELOC: 0x77 DIR32 _g_W52_IdentityRot addend=0x20
// RELOC: 0x80 DIR32 _g_W52_IdentityRot addend=0x24
// RELOC: 0x89 DIR32 _g_W52_IdentityRot addend=0x28
// RELOC: 0x92 DIR32 _g_W52_IdentityRot addend=0x2c
// RELOC: 0xa7 DIR32 _g_W52_IdentityRot
// RELOC: 0xb0 DIR32 _g_W52_IdentityRot addend=0x4
// RELOC: 0xb9 DIR32 _g_W52_IdentityRot addend=0x8
// RELOC: 0xc2 DIR32 _g_W52_IdentityRot addend=0xc
// RELOC: 0xcb DIR32 _g_W52_IdentityRot addend=0x10
// RELOC: 0xd4 DIR32 _g_W52_IdentityRot addend=0x14
// RELOC: 0xdd DIR32 _g_W52_IdentityRot addend=0x18
// RELOC: 0xe6 DIR32 _g_W52_IdentityRot addend=0x1c
// RELOC: 0xef DIR32 _g_W52_IdentityRot addend=0x20
// RELOC: 0xfb DIR32 _g_W52_IdentityRot addend=0x24
// RELOC: 0x107 DIR32 _g_W52_IdentityRot addend=0x28
// RELOC: 0x113 DIR32 _g_W52_IdentityRot addend=0x2c
HkpConstraintDataB::HkpConstraintDataB() {
    m_referenceCount = 1;
    m_userData = 0;
    m_vtbl = &g_W52_Vtbl_00c03044;
    m_atomsType = 2;
    m_a0 = 0x15;
    copyIdentityRot(m_tA.m_rot);
    setZeroVec4(m_tA.m_trans);
    copyIdentityRot(m_tB.m_rot);
    setZeroVec4(m_tB.m_trans);
    m_a4 = 1.0f;
    m_a8 = 0;
    m_a9 = 8;
    m_aa = 12;
    m_ab = 16;
}

// FUNCTION: SpinTires.exe 0x007a24f0 ??0HkpConstraintDataC@w52_leaves@@QAE@XZ size=273
// RELOC: 0x04 DIR32 _g_W52_Vtbl_00c03184
// RELOC: 0x2d DIR32 _g_W52_IdentityRot
// RELOC: 0x36 DIR32 _g_W52_IdentityRot addend=0x4
// RELOC: 0x3f DIR32 _g_W52_IdentityRot addend=0x8
// RELOC: 0x48 DIR32 _g_W52_IdentityRot addend=0xc
// RELOC: 0x51 DIR32 _g_W52_IdentityRot addend=0x10
// RELOC: 0x5a DIR32 _g_W52_IdentityRot addend=0x14
// RELOC: 0x63 DIR32 _g_W52_IdentityRot addend=0x18
// RELOC: 0x6c DIR32 _g_W52_IdentityRot addend=0x1c
// RELOC: 0x75 DIR32 _g_W52_IdentityRot addend=0x20
// RELOC: 0x7e DIR32 _g_W52_IdentityRot addend=0x24
// RELOC: 0x87 DIR32 _g_W52_IdentityRot addend=0x28
// RELOC: 0x90 DIR32 _g_W52_IdentityRot addend=0x2c
// RELOC: 0x99 DIR32 _g_W52_IdentityRot
// RELOC: 0xa2 DIR32 _g_W52_IdentityRot addend=0x4
// RELOC: 0xab DIR32 _g_W52_IdentityRot addend=0x8
// RELOC: 0xb4 DIR32 _g_W52_IdentityRot addend=0xc
// RELOC: 0xbd DIR32 _g_W52_IdentityRot addend=0x10
// RELOC: 0xc6 DIR32 _g_W52_IdentityRot addend=0x14
// RELOC: 0xcf DIR32 _g_W52_IdentityRot addend=0x18
// RELOC: 0xd8 DIR32 _g_W52_IdentityRot addend=0x1c
// RELOC: 0xe1 DIR32 _g_W52_IdentityRot addend=0x20
// RELOC: 0xea DIR32 _g_W52_IdentityRot addend=0x24
// RELOC: 0xf3 DIR32 _g_W52_IdentityRot addend=0x28
// RELOC: 0xfc DIR32 _g_W52_IdentityRot addend=0x2c
HkpConstraintDataC::HkpConstraintDataC() {
    m_referenceCount = 1;
    m_userData = 0;
    m_vtbl = &g_W52_Vtbl_00c03184;
    m_atomsType = 4;
    m_80 = 0x0D;
    copyIdentityRot(m_rotA);
    copyIdentityRot(m_rotB);
    m_82 = 0;
    m_83 = 3;
}

// FUNCTION: SpinTires.exe 0x007a27b0 ??0HkpConstraintDataD@w52_leaves@@QAE@XZ size=323
// RELOC: 0x04 DIR32 __real@c0490fdb
// RELOC: 0x0a DIR32 _g_W52_Vtbl_00c031d4
// RELOC: 0x46 DIR32 _g_W52_IdentityRot
// RELOC: 0x4f DIR32 _g_W52_IdentityRot addend=0x4
// RELOC: 0x58 DIR32 _g_W52_IdentityRot addend=0x8
// RELOC: 0x61 DIR32 _g_W52_IdentityRot addend=0xc
// RELOC: 0x6a DIR32 _g_W52_IdentityRot addend=0x10
// RELOC: 0x73 DIR32 _g_W52_IdentityRot addend=0x14
// RELOC: 0x7c DIR32 _g_W52_IdentityRot addend=0x18
// RELOC: 0x85 DIR32 _g_W52_IdentityRot addend=0x1c
// RELOC: 0x8e DIR32 _g_W52_IdentityRot addend=0x20
// RELOC: 0x97 DIR32 _g_W52_IdentityRot addend=0x24
// RELOC: 0xa0 DIR32 _g_W52_IdentityRot addend=0x28
// RELOC: 0xa9 DIR32 _g_W52_IdentityRot addend=0x2c
// RELOC: 0xb2 DIR32 _g_W52_IdentityRot
// RELOC: 0xbb DIR32 _g_W52_IdentityRot addend=0x4
// RELOC: 0xc4 DIR32 _g_W52_IdentityRot addend=0x8
// RELOC: 0xcd DIR32 _g_W52_IdentityRot addend=0xc
// RELOC: 0xd6 DIR32 _g_W52_IdentityRot addend=0x10
// RELOC: 0xdf DIR32 _g_W52_IdentityRot addend=0x14
// RELOC: 0xe8 DIR32 _g_W52_IdentityRot addend=0x18
// RELOC: 0xf1 DIR32 _g_W52_IdentityRot addend=0x1c
// RELOC: 0xfa DIR32 _g_W52_IdentityRot addend=0x20
// RELOC: 0x103 DIR32 _g_W52_IdentityRot addend=0x24
// RELOC: 0x10c DIR32 _g_W52_IdentityRot addend=0x28
// RELOC: 0x115 DIR32 _g_W52_IdentityRot addend=0x2c
// RELOC: 0x124 DIR32 __real@40490fdb
HkpConstraintDataD::HkpConstraintDataD() {
    m_referenceCount = 1;
    m_userData = 0;
    m_vtbl = &g_W52_Vtbl_00c031d4;
    m_atomsType = 4;
    m_82 = 1;
    m_80 = 0x0E;
    m_90 = 0x0C;
    copyIdentityRot(m_rotA);
    copyIdentityRot(m_rotB);
    m_84 = -3.1415927410125732f;
    m_88 = 3.1415927410125732f;
    m_92 = 0;
    m_83 = 0;
    m_8C = 1.0f;
}

// ---------------------------------------------------------------------------
// Part B.2: Havok hkAabbUtil::calcAabb (0x006b1f90, 0x006bb380).
// ---------------------------------------------------------------------------
static __forceinline void setAbs4(HkVec4& v) {
    v.x = (float)fabs(v.x);
    v.y = (float)fabs(v.y);
    v.z = (float)fabs(v.z);
    v.w = (float)fabs(v.w);
}

static __forceinline void setRotatedDir(HkVec4& out, const HkRot3& r, const HkVec4& v) {
    float vy = v.y;
    float vx = v.x;
    float vz = v.z;
    out.x = r.m_col1.x * vy + r.m_col0.x * vx + r.m_col2.x * vz;
    out.y = r.m_col1.y * vy + r.m_col0.y * vx + r.m_col2.y * vz;
    out.z = r.m_col1.z * vy + r.m_col0.z * vx + r.m_col2.z * vz;
    out.w = r.m_col1.w * vy + r.m_col0.w * vx + r.m_col2.w * vz;
}

static __forceinline float add_fv(float a, float b) {
    return a + b;
}

static __forceinline float add_f(const float& a, const float& b) {
    return a + b;
}

static __forceinline float mul_f(const float& a, const float& b) {
    return a * b;
}

static __forceinline void vec4_add4_t1(HkVec4& dst, const HkVec4& b) {
    float* d = &dst.x;
    const float* s = &b.x;
    d[0] = d[0] + s[0];
    d[1] = add_fv(s[1], d[1]);
    d[2] = d[2] + s[2];
    d[3] = add_fv(s[3], d[3]);
}

static __forceinline void vec4_set_mul4_free(HkVec4& dst, const HkVec4& v, float s) {
    dst.x = v.x * s;
    dst.y = v.y * s;
    dst.z = v.z * s;
    dst.w = v.w * s;
}

// FUNCTION: SpinTires.exe 0x006b1f90 ?calcAabb@w52_leaves@@YAXABUHkTransform@1@ABUHkVec4@1@ABMAAUHkAabb@1@@Z size=709
void __cdecl calcAabb(const HkTransform& t, const HkVec4& halfExtents, const float& extraRadius, HkAabb& aabbOut) {
    float hx = halfExtents.x;
    float hy = halfExtents.y;
    float hz = halfExtents.z;

    HkVec4 tx;
    vec4_set_mul4_free(tx, t.m_rot.m_col0, hx);
    HkVec4 ty;
    ty.setMul4(hy, t.m_rot.m_col1);
    HkVec4 tz;
    tz.setMul4(hz, t.m_rot.m_col2);

    setAbs4(tx);
    setAbs4(ty);
    setAbs4(tz);

    float r = extraRadius;
    tz.x = add_fv(r, tz.x);
    tz.y = tz.y + r;
    tz.z = tz.z + r;
    tz.w = tz.w + r;

    HkVec4 maxv;
    maxv.setAdd4(ty, tx);
    maxv.add4(tz);

    HkVec4 minv;
    minv.setNeg4(maxv);

    maxv.add4(t.m_trans);
    minv.add4(t.m_trans);

    aabbOut.m_max = maxv;
    aabbOut.m_min = minv;
}

// FUNCTION: SpinTires.exe 0x006bb380 ?calcAabbCenter@w52_leaves@@YAXABUHkTransform@1@ABUHkVec4@1@1ABMAAUHkAabb@1@@Z size=905
void __cdecl calcAabbCenter(const HkTransform& t, const HkVec4& halfExtents, const HkVec4& center, const float& extraRadius, HkAabb& aabbOut) {
    float hx = halfExtents.x;
    float hy = halfExtents.y;
    float hz = halfExtents.z;

    HkVec4 tx;
    tx.setMul4(hx, t.m_rot.m_col0);
    HkVec4 ty;
    ty.setMul4(hy, t.m_rot.m_col1);
    HkVec4 tz;
    vec4_set_mul4_free(tz, t.m_rot.m_col2, hz);

    setAbs4(tx);
    setAbs4(ty);
    setAbs4(tz);

    float r = extraRadius;
    tz.addScalarR(r);

    HkVec4 maxv;
    maxv.setAdd4(ty, tx);
    maxv.add4(tz);

    HkVec4 minv;
    minv.setNeg4(maxv);

    HkVec4 rotCenter;
    setRotatedDir(rotCenter, t.m_rot, center);
    HkVec4 worldCenter;
    worldCenter.setAdd4(t.m_trans, rotCenter);

    maxv.add4(worldCenter);
    minv.add4(worldCenter);

    aabbOut.m_max = maxv;
    aabbOut.m_min = minv;
}

// ---------------------------------------------------------------------------
// Part B.3: Havok 1D bilateral Jacobian solvers (0x009c9450, 0x009ca510).
// ---------------------------------------------------------------------------
static __forceinline float horizAdd3(const HkVec4& v) {
    float s = (float)(v.x + 0.0);
    s += v.y;
    s += v.z;
    return s;
}

// FUNCTION: SpinTires.exe 0x009c9450 ?solveBilateral1@w52_leaves@@YAXPAX0PBUJacBilateral1@1@PAUSolverBody@1@2PAM@Z size=621
// RELOC: 0xda DIR32 __real@0000000000000000
void __cdecl solveBilateral1(void* /*p0*/, void* /*p1*/, const JacBilateral1* jac, SolverBody* bodyA, SolverBody* bodyB, float* accumImpulse) {
    HkVec4 relLin;
    relLin.x = bodyA->m_linVel.x - bodyB->m_linVel.x;
    relLin.y = bodyA->m_linVel.y - bodyB->m_linVel.y;
    relLin.z = bodyA->m_linVel.z - bodyB->m_linVel.z;

    HkVec4 angA;
    angA.x = bodyA->m_angVel.x * jac->m_angA.x;
    angA.y = bodyA->m_angVel.y * jac->m_angA.y;
    angA.z = bodyA->m_angVel.z * jac->m_angA.z;

    HkVec4 angB;
    angB.x = bodyB->m_angVel.x * jac->m_angB.x;
    angB.y = bodyB->m_angVel.y * jac->m_angB.y;
    angB.z = bodyB->m_angVel.z * jac->m_angB.z;

    relLin.x = jac->m_lin.x * relLin.x;
    relLin.y = jac->m_lin.y * relLin.y;
    relLin.z = jac->m_lin.z * relLin.z;

    angA.x = angB.x + angA.x;
    angA.y = angB.y + angA.y;
    angA.z = angB.z + angA.z;

    angA.x += relLin.x;
    angA.y += relLin.y;
    angA.z += relLin.z;

    float sum = horizAdd3(angA);
    float deltaVel = jac->m_lin.w - sum;
    float impulse = deltaVel * jac->m_angA.w;

    HkVec4 invA;
    invA.setMul4(impulse, bodyA->m_invInertia);
    HkVec4 invB;
    invB.setMul4(impulse, bodyB->m_invInertia);

    HkVec4 dLinA;
    dLinA.x = jac->m_lin.x * invA.w;
    dLinA.y = jac->m_lin.y * invA.w;
    dLinA.z = jac->m_lin.z * invA.w;

    HkVec4 dLinB;
    dLinB.x = jac->m_lin.x * invB.w;
    dLinB.y = jac->m_lin.y * invB.w;
    dLinB.z = jac->m_lin.z * invB.w;

    bodyA->m_linVel.x = dLinA.x + bodyA->m_linVel.x;
    bodyA->m_linVel.y = dLinA.y + bodyA->m_linVel.y;
    bodyA->m_linVel.z = bodyA->m_linVel.z + dLinA.z;

    bodyB->m_linVel.x = bodyB->m_linVel.x - dLinB.x;
    bodyB->m_linVel.y = bodyB->m_linVel.y - dLinB.y;
    bodyB->m_linVel.z = bodyB->m_linVel.z - dLinB.z;

    invA.x = invA.x * jac->m_angA.x;
    invA.y = jac->m_angA.y * invA.y;
    invA.z = jac->m_angA.z * invA.z;

    invB.x = jac->m_angB.x * invB.x;
    invB.y = jac->m_angB.y * invB.y;
    invB.z = jac->m_angB.z * invB.z;

    float prevImp = *accumImpulse;
    bodyA->m_angVel.x = bodyA->m_angVel.x + invA.x;
    bodyA->m_angVel.y = invA.y + bodyA->m_angVel.y;
    bodyA->m_angVel.z = bodyA->m_angVel.z + invA.z;

    bodyB->m_angVel.x = invB.x + bodyB->m_angVel.x;
    bodyB->m_angVel.y = bodyB->m_angVel.y + invB.y;
    bodyB->m_angVel.z = bodyB->m_angVel.z + invB.z;

    *accumImpulse = impulse + prevImp;
}

// FUNCTION: SpinTires.exe 0x009ca510 ?solveBilateral2@w52_leaves@@YAXPAXPBUJacBilateral2@1@PAUSolverBody@1@2PAM@Z size=655
// RELOC: 0xfb DIR32 __real@0000000000000000
void __cdecl solveBilateral2(void* /*p0*/, const JacBilateral2* jac, SolverBody* bodyA, SolverBody* bodyB, float* accumImpulse) {
    HkVec4 linA;
    linA.x = jac->m_linA.x * bodyA->m_linVel.x;
    linA.y = mul_f(bodyA->m_linVel.y, jac->m_linA.y);
    linA.z = mul_f(bodyA->m_linVel.z, jac->m_linA.z);

    HkVec4 linB;
    linB.x = jac->m_linB.x * bodyB->m_linVel.x;
    linB.y = mul_f(bodyB->m_linVel.y, jac->m_linB.y);
    linB.z = mul_f(bodyB->m_linVel.z, jac->m_linB.z);

    HkVec4 angA;
    angA.x = mul_f(bodyA->m_angVel.x, jac->m_angA.x);
    angA.y = mul_f(bodyA->m_angVel.y, jac->m_angA.y);
    angA.z = mul_f(bodyA->m_angVel.z, jac->m_angA.z);

    HkVec4 angB;
    angB.x = mul_f(bodyB->m_angVel.x, jac->m_angB.x);
    angB.y = mul_f(bodyB->m_angVel.y, jac->m_angB.y);
    angB.z = mul_f(bodyB->m_angVel.z, jac->m_angB.z);

    HkVec4 diffLin;
    diffLin.x = linA.x - linB.x;
    diffLin.y = linA.y - linB.y;
    diffLin.z = linA.z - linB.z;

    angA.x = angB.x + angA.x;
    angA.y = angB.y + angA.y;
    angA.z = angB.z + angA.z;

    angA.x = diffLin.x + angA.x;
    angA.y = diffLin.y + angA.y;
    angA.z = diffLin.z + angA.z;

    float sum = horizAdd3(angA);
    float deltaVel = jac->m_linA.w - sum;
    float impulse = deltaVel * jac->m_angA.w;

    HkVec4 invA;
    invA.setMul4(impulse, bodyA->m_invInertia);
    HkVec4 invB;
    invB.setMul4(impulse, bodyB->m_invInertia);

    HkVec4 dLinA;
    dLinA.x = jac->m_linA.x * invA.w;
    dLinA.y = jac->m_linA.y * invA.w;
    dLinA.z = jac->m_linA.z * invA.w;

    HkVec4 dLinB;
    dLinB.x = jac->m_linB.x * invB.w;
    dLinB.y = jac->m_linB.y * invB.w;
    dLinB.z = jac->m_linB.z * invB.w;

    bodyA->m_linVel.x = add_f(dLinA.x, bodyA->m_linVel.x);
    bodyA->m_linVel.y = add_f(dLinA.y, bodyA->m_linVel.y);
    bodyA->m_linVel.z = bodyA->m_linVel.z + dLinA.z;

    bodyB->m_linVel.x = bodyB->m_linVel.x - dLinB.x;
    bodyB->m_linVel.y = bodyB->m_linVel.y - dLinB.y;
    bodyB->m_linVel.z = bodyB->m_linVel.z - dLinB.z;

    invA.x = jac->m_angA.x * invA.x;
    invA.y = jac->m_angA.y * invA.y;
    invA.z = jac->m_angA.z * invA.z;

    invB.x = mul_f(invB.x, jac->m_angB.x);
    invB.y = jac->m_angB.y * invB.y;
    invB.z = jac->m_angB.z * invB.z;

    float prevImp = *accumImpulse;
    bodyA->m_angVel.x = bodyA->m_angVel.x + invA.x;
    bodyA->m_angVel.y = bodyA->m_angVel.y + invA.y;
    bodyA->m_angVel.z = bodyA->m_angVel.z + invA.z;

    bodyB->m_angVel.x = add_f(invB.x, bodyB->m_angVel.x);
    bodyB->m_angVel.y = bodyB->m_angVel.y + invB.y;
    bodyB->m_angVel.z = add_f(invB.z, bodyB->m_angVel.z);

    *accumImpulse = impulse + prevImp;
}

// ---------------------------------------------------------------------------
// Part B.4: 2x2 block matrix-vector multiply (0x009c6a40) & quat-rot3 (0x009ccc10).
// ---------------------------------------------------------------------------
static __forceinline void setRotatedDirU(Vec4Unaligned& out, const HkRot3& r, const Vec4Unaligned& v) {
    float vx = v.x;
    float vy = v.y;
    float vz = v.z;
    out.x = r.m_col1.x * vy + r.m_col0.x * vx + r.m_col2.x * vz;
    out.y = r.m_col1.y * vy + r.m_col0.y * vx + r.m_col2.y * vz;
    out.z = r.m_col1.z * vy + r.m_col0.z * vx + r.m_col2.z * vz;
    out.w = r.m_col1.w * vy + r.m_col0.w * vx + r.m_col2.w * vz;
}

static __forceinline void vec4u_add4(Vec4Unaligned& dst, const Vec4Unaligned& b) {
    dst.x += b.x;
    dst.y += b.y;
    dst.z += b.z;
    dst.w += b.w;
}

static __forceinline void vec4u_add4_rev(const Vec4Unaligned& b, Vec4Unaligned& dst) {
    float* d = &dst.x;
    const float* s = &b.x;
    for (int i = 0; i < 4; ++i) {
        float t = s[i];
        d[i] = t + d[i];
    }
}

// FUNCTION: SpinTires.exe 0x009c6a40 ?setMul@HkVec4Pair@w52_leaves@@QAEXABUHkBlockMat2x2@2@ABU12@@Z size=669
void HkVec4Pair::setMul(const HkBlockMat2x2& a, const HkVec4Pair& b) {
    HkVec4 t0;
    setRotatedDirU(*(Vec4Unaligned*)&t0, a.m_00, b.m_v0);
    setRotatedDirU(m_v0, a.m_01, b.m_v1);
    HkVec4 t1;
    setRotatedDirU(*(Vec4Unaligned*)&t1, a.m_10, b.m_v0);
    setRotatedDirU(m_v1, a.m_11, b.m_v1);
    vec4u_add4(m_v0, *(const Vec4Unaligned*)&t0);
    vec4u_add4_rev(*(const Vec4Unaligned*)&t1, m_v1);
}

// ---------------------------------------------------------------------------
// Part B.5: 0x00783eb0 (459 B) and 0x00784120 (488 B).
// ---------------------------------------------------------------------------
static __forceinline void setRotatedDir3(HkVec4& out, const HkRot3& r, const Vec4Unaligned& v) {
    float vx = v.x;
    float vy = v.y;
    float vz = v.z;
    out.x = r.m_col1.x * vy + r.m_col0.x * vx + r.m_col2.x * vz;
    out.y = r.m_col1.y * vy + r.m_col0.y * vx + r.m_col2.y * vz;
    out.z = r.m_col1.z * vy + r.m_col0.z * vx + r.m_col2.z * vz;
}

static __forceinline void setCrossBA(HkVec4& dst, const Vec4Unaligned& b, const HkVec4& a) {
    dst.x = b.z * a.y - b.y * a.z;
    dst.y = b.x * a.z - b.z * a.x;
    dst.z = b.y * a.x - b.x * a.y;
    dst.w = 0.0f;
}

static __forceinline void setCrossAB(HkVec4& dst, const HkVec4& a, const Vec4Unaligned& b) {
    dst.x = a.y * b.z - b.y * a.z;
    dst.y = a.z * b.x - a.x * b.z;
    dst.z = a.x * b.y - b.x * a.y;
    dst.w = 0.0f;
}

// FUNCTION: SpinTires.exe 0x00783eb0 ?Apply@HkCrossVel@w52_leaves@@QBEXIIPBUHkBodyRotPtr@2@PAUHkVelPair@2@01@Z size=459
void HkCrossVel::Apply(u32 p0, u32 p1, const HkBodyRotPtr* bodyA, HkVelPair* outA, const HkBodyRotPtr* bodyB, HkVelPair* outB) const {
    (void)p0;
    (void)p1;
    HkVec4 rA;
    setRotatedDir3(rA, *bodyA->m_rot, m_vA);
    HkVec4 rB;
    setRotatedDir3(rB, *bodyB->m_rot, m_vB);

    HkVec4 cA;
    setCrossBA(cA, outA->m_ang, rA);

    HkVec4 cB;
    setCrossAB(cB, rB, outB->m_ang);

    vec4u_add4(outA->m_lin, *(const Vec4Unaligned*)&cA);
    vec4u_add4(outB->m_lin, *(const Vec4Unaligned*)&cB);
}

static __forceinline void lerpVec4(Vec4Unaligned& dst, const Vec4Unaligned& base, float t) {
    HkVec4 diff;
    diff.x = dst.x - base.x;
    diff.y = dst.y - base.y;
    diff.z = dst.z - base.z;
    diff.w = dst.w - base.w;
    dst.x = diff.x * t + base.x;
    dst.y = diff.y * t + base.y;
    dst.z = diff.z * t + base.z;
    dst.w = diff.w * t + base.w;
}

// FUNCTION: SpinTires.exe 0x00784120 ?Apply@HkLerp4@w52_leaves@@QBEXIIIPAUHkVelPair@2@I0@Z size=488
// RELOC: 0x17 DIR32 _g_W52_LerpBase
// RELOC: 0x2a DIR32 _g_W52_LerpBase addend=0x4
// RELOC: 0x37 DIR32 _g_W52_LerpBase addend=0x8
// RELOC: 0x44 DIR32 _g_W52_LerpBase addend=0xc
// RELOC: 0x68 DIR32 _g_W52_LerpBase addend=0x4
// RELOC: 0x77 DIR32 _g_W52_LerpBase addend=0x8
// RELOC: 0x86 DIR32 _g_W52_LerpBase addend=0xc
// RELOC: 0x92 DIR32 _g_W52_LerpBase addend=0x10
// RELOC: 0xa5 DIR32 _g_W52_LerpBase addend=0x14
// RELOC: 0xb2 DIR32 _g_W52_LerpBase addend=0x18
// RELOC: 0xbf DIR32 _g_W52_LerpBase addend=0x1c
// RELOC: 0xda DIR32 _g_W52_LerpBase addend=0x14
// RELOC: 0xe9 DIR32 _g_W52_LerpBase addend=0x18
// RELOC: 0xf8 DIR32 _g_W52_LerpBase addend=0x1c
// RELOC: 0x106 DIR32 _g_W52_LerpBase addend=0x20
// RELOC: 0x119 DIR32 _g_W52_LerpBase addend=0x24
// RELOC: 0x126 DIR32 _g_W52_LerpBase addend=0x28
// RELOC: 0x133 DIR32 _g_W52_LerpBase addend=0x2c
// RELOC: 0x14d DIR32 _g_W52_LerpBase addend=0x24
// RELOC: 0x15c DIR32 _g_W52_LerpBase addend=0x28
// RELOC: 0x16b DIR32 _g_W52_LerpBase addend=0x2c
// RELOC: 0x177 DIR32 _g_W52_LerpBase addend=0x30
// RELOC: 0x18a DIR32 _g_W52_LerpBase addend=0x34
// RELOC: 0x197 DIR32 _g_W52_LerpBase addend=0x38
// RELOC: 0x1a4 DIR32 _g_W52_LerpBase addend=0x3c
// RELOC: 0x1bf DIR32 _g_W52_LerpBase addend=0x34
// RELOC: 0x1ce DIR32 _g_W52_LerpBase addend=0x38
// RELOC: 0x1db DIR32 _g_W52_LerpBase addend=0x3c
void HkLerp4::Apply(u32 p0, u32 p1, u32 p2, HkVelPair* a, u32 p4, HkVelPair* b) const {
    (void)p0;
    (void)p1;
    (void)p2;
    (void)p4;
    float t = m_t;
    lerpVec4(a->m_lin, g_W52_LerpBase[0], t);
    lerpVec4(a->m_ang, g_W52_LerpBase[1], t);
    lerpVec4(b->m_lin, g_W52_LerpBase[2], t);
    lerpVec4(b->m_ang, g_W52_LerpBase[3], t);
}

static __forceinline void setQuatRotatedDir(HkVec4& dst, const HkVec4& q, const HkVec4& v) {
    float qreal = q.w;
    float q2 = qreal * qreal;
    float q2m1 = q2 - g_W52_Half;
    HkVec4 out;
    out.setMul4(q2m1, v);

    float dot = 0.0f;
    const float* qp = &q.x;
    const float* vp = &v.x;
    for (int i = 0; i < 3; ++i)
        dot += qp[i] * vp[i];
    out.x += q.x * dot;
    out.y += q.y * dot;
    out.z += q.z * dot;
    out.w += q.w * dot;

    HkVec4 cross;
    cross.x = q.y * v.z - v.y * q.z;
    cross.y = q.z * v.x - q.x * v.z;
    cross.z = v.y * q.x - q.y * v.x;
    cross.w = 0.0f;

    {
        float* d = &out.x;
        const float* c = &cross.x;
        for (int i = 0; i < 4; ++i, ++d, ++c)
            *d = *d + *c * qreal;
    }

    {
        float* d = &dst.x;
        const float* o = &out.x;
        for (int i = 0; i < 4; ++i, ++d, ++o)
            *d = *o + *o;
    }
}

// FUNCTION: SpinTires.exe 0x009ccc10 ?setRotated@HkRot3@w52_leaves@@QAEXABUHkVec4@2@ABU12@@Z size=975
// RELOC: 0x28 DIR32 _g_W52_Half
// RELOC: 0x168 DIR32 _g_W52_Half
// RELOC: 0x2a5 DIR32 _g_W52_Half
void HkRot3::setRotated(const HkVec4& q, const HkRot3& m) {
    setQuatRotatedDir(m_col0, q, m.m_col0);
    setQuatRotatedDir(m_col1, q, m.m_col1);
    setQuatRotatedDir(m_col2, q, m.m_col2);
}

// ---------------------------------------------------------------------------
// Part B.6: HkpMotion impulse & projected-velocity leaves (0x0079aa70..0x0079c330).
// ---------------------------------------------------------------------------
struct HkRealBoxW52 {
    float m_v;
    __forceinline HkRealBoxW52() {}
    __forceinline HkRealBoxW52(float v) : m_v(v) {}
};

static __forceinline HkRealBoxW52 dot3Box(const Vec4Unaligned& a, const Vec4Unaligned& b) {
    float s = 0.0f;
    for (int i = 0; i < 3; ++i) {
        s += (&a.x)[i] * (&b.x)[i];
    }
    return HkRealBoxW52(s);
}

static __forceinline HkRealBoxW52 dot3BoxHV(const Vec4Unaligned& a, const HkVec4& b) {
    float s = 0.0f;
    for (int i = 0; i < 3; ++i) {
        s += (&a.x)[i] * b(i);
    }
    return HkRealBoxW52(s);
}

static __forceinline HkRealBoxW52 dot3BoxHH(const HkVec4& a, const HkVec4& b) {
    float s = 0.0f;
    for (int i = 0; i < 3; ++i) {
        s += a(i) * b(i);
    }
    return HkRealBoxW52(s);
}

static __forceinline void setRotatedInvDir3(HkVec4& out, const HkRot3& r, const HkVec4& v) {
    float vy = v.y;
    float vx = v.x;
    float vz = v.z;
    out.x = r.m_col0.y * vy + r.m_col0.x * vx + r.m_col0.z * vz;
    out.y = r.m_col1.y * vy + r.m_col1.x * vx + r.m_col1.z * vz;
    out.z = r.m_col2.y * vy + r.m_col2.x * vx + r.m_col2.z * vz;
}

static __forceinline void setRotatedInvDir3Grouped(HkVec4& out, const HkRot3& r, const HkVec4& v) {
    float vy = v.y;
    float vx = v.x;
    float vz = v.z;
    out.x = r.m_col0.y * vy + (r.m_col0.x * vx + r.m_col0.z * vz);
    out.y = r.m_col1.y * vy + (r.m_col1.x * vx + r.m_col1.z * vz);
    out.z = r.m_col2.y * vy + (r.m_col2.x * vx + r.m_col2.z * vz);
}

static __forceinline void setRotatedInvDir3R(HkVec4& out, const HkRot3& r, const Vec4Unaligned& v) {
    float vx = v.x;
    float vy = v.y;
    float vz = v.z;
    out.x = r.m_col0.y * vy + mul_f(vx, r.m_col0.x) + r.m_col0.z * vz;
    out.y = r.m_col1.y * vy + r.m_col1.x * vx + r.m_col1.z * vz;
    out.z = r.m_col2.y * vy + r.m_col2.x * vx + r.m_col2.z * vz;
}

static __forceinline void applyPointImpulseSphereImpl(HkpMotion& self, const Vec4Unaligned& imp, const Vec4Unaligned& p) {
    float invM = self.m_invInertia.w;
    self.m_linVel.x += imp.x * invM;
    self.m_linVel.y += imp.y * invM;
    self.m_linVel.z += imp.z * invM;
    self.m_linVel.w += imp.w * invM;

    HkVec4 r;
    r.x = p.x - self.m_centerOfMass.x;
    r.y = p.y - self.m_centerOfMass.y;
    r.z = p.z - self.m_centerOfMass.z;

    HkVec4 torque;
    setCrossBA(torque, imp, r);

    self.m_angVel.x = self.m_invInertia.x * torque.x + self.m_angVel.x;
    self.m_angVel.y = self.m_invInertia.y * torque.y + self.m_angVel.y;
    self.m_angVel.z = self.m_invInertia.z * torque.z + self.m_angVel.z;
    self.m_angVel.w = (float)(self.m_invInertia.w * g_W52_ZeroD + self.m_angVel.w);
}

// FUNCTION: SpinTires.exe 0x0079af20 ?applyPointImpulseSphereA@HkpMotion@w52_leaves@@QAEXABUVec4Unaligned@2@0@Z size=291
// RELOC: 0x10d DIR32 _g_W52_ZeroD
void HkpMotion::applyPointImpulseSphereA(const Vec4Unaligned& imp, const Vec4Unaligned& p) {
    applyPointImpulseSphereImpl(*this, imp, p);
}

// FUNCTION: SpinTires.exe 0x0079c0d0 ?applyPointImpulseSphereB@HkpMotion@w52_leaves@@QAEXABUVec4Unaligned@2@0@Z size=291
// RELOC: 0x10d DIR32 _g_W52_ZeroD
void HkpMotion::applyPointImpulseSphereB(const Vec4Unaligned& imp, const Vec4Unaligned& p) {
    applyPointImpulseSphereImpl(*this, imp, p);
}

// FUNCTION: SpinTires.exe 0x0079aa70 ?getProjPointVelFixed@HkpMotion@w52_leaves@@QBEXABUVec4Unaligned@2@0AAM1@Z size=250
void HkpMotion::getProjPointVelFixed(const Vec4Unaligned& p, const Vec4Unaligned& normal, float& velOut, float& invVirtMassOut) const {
    HkVec4 r;
    r.x = p.x - m_centerOfMass.x;
    r.y = p.y - m_centerOfMass.y;
    r.z = p.z - m_centerOfMass.z;

    HkVec4 c;
    c.x = normal.y * r.z - normal.z * r.y;
    c.y = normal.z * r.x - normal.x * r.z;
    c.z = normal.x * r.y - normal.y * r.x;

    HkRealBoxW52 linDot = dot3Box(m_linVel, normal);
    HkRealBoxW52 angDot = dot3BoxHV(m_angVel, c);
    velOut = angDot.m_v + linDot.m_v;
    invVirtMassOut = 0.0f;
}

// FUNCTION: SpinTires.exe 0x0079c330 ?getProjPointVelSphere@HkpMotion@w52_leaves@@QBEXABUVec4Unaligned@2@0AAM1@Z size=254
void HkpMotion::getProjPointVelSphere(const Vec4Unaligned& p, const Vec4Unaligned& normal, float& velOut, float& invVirtMassOut) const {
    HkVec4 r;
    r.x = p.x - m_centerOfMass.x;
    r.y = p.y - m_centerOfMass.y;
    r.z = p.z - m_centerOfMass.z;

    HkVec4 c;
    c.x = normal.y * r.z - normal.z * r.y;
    c.y = normal.z * r.x - normal.x * r.z;
    c.z = normal.x * r.y - normal.y * r.x;

    HkRealBoxW52 linDot = dot3Box(m_linVel, normal);
    HkRealBoxW52 angDot = dot3BoxHV(m_angVel, c);
    velOut = angDot.m_v + linDot.m_v;
    invVirtMassOut = m_invInertia.w;
}

// FUNCTION: SpinTires.exe 0x0079b180 ?getProjPointVelSphereInertia@HkpMotion@w52_leaves@@QBEXABUVec4Unaligned@2@0AAM1@Z size=320
void HkpMotion::getProjPointVelSphereInertia(const Vec4Unaligned& p, const Vec4Unaligned& normal, float& velOut, float& invVirtMassOut) const {
    HkVec4 r;
    r.x = p.x - m_centerOfMass.x;
    r.y = p.y - m_centerOfMass.y;
    r.z = p.z - m_centerOfMass.z;

    HkVec4 c;
    c.x = normal.y * r.z - normal.z * r.y;
    c.y = normal.z * r.x - normal.x * r.z;
    c.z = normal.x * r.y - normal.y * r.x;

    HkRealBoxW52 linDot = dot3Box(m_linVel, normal);
    HkRealBoxW52 angDot = dot3BoxHV(m_angVel, c);
    velOut = angDot.m_v + linDot.m_v;
    HkRealBoxW52 cLenSq = dot3BoxHH(c, c);
    invVirtMassOut = m_invInertia.x * cLenSq.m_v + m_invInertia.w;
}

// FUNCTION: SpinTires.exe 0x0079b960 ?applyAngularImpulseBox@HkpMotion@w52_leaves@@QAEXABUVec4Unaligned@2@@Z size=343
void HkpMotion::applyAngularImpulseBox(const Vec4Unaligned& imp) {
    HkVec4 localImp;
    setRotatedInvDir3R(localImp, m_rot, imp);

    HkVec4 scaled;
    scaled.x = m_invInertia.x * localImp.x;
    scaled.y = m_invInertia.y * localImp.y;
    scaled.z = m_invInertia.z * localImp.z;

    HkVec4 worldDelta;
    setRotatedDirU(*(Vec4Unaligned*)&worldDelta, m_rot, *(const Vec4Unaligned*)&scaled);
    vec4u_add4(m_angVel, *(const Vec4Unaligned*)&worldDelta);
}

// FUNCTION: SpinTires.exe 0x0079b760 ?applyPointImpulseBox@HkpMotion@w52_leaves@@QAEXABUVec4Unaligned@2@0@Z size=512
void HkpMotion::applyPointImpulseBox(const Vec4Unaligned& imp, const Vec4Unaligned& p) {
    float invM = m_invInertia.w;
    m_linVel.x += imp.x * invM;
    m_linVel.y += imp.y * invM;
    m_linVel.z += imp.z * invM;
    m_linVel.w += imp.w * invM;

    HkVec4 r;
    r.x = p.x - m_centerOfMass.x;
    r.y = p.y - m_centerOfMass.y;
    r.z = p.z - m_centerOfMass.z;

    HkVec4 torque;
    setCrossBA(torque, imp, r);

    HkVec4 localTorque;
    setRotatedInvDir3Grouped(localTorque, m_rot, torque);

    HkVec4 scaled;
    float l = localTorque.x;
    scaled.x = l * m_invInertia.x;
    scaled.y = m_invInertia.y * localTorque.y;
    scaled.z = m_invInertia.z * localTorque.z;

    HkVec4 worldDelta;
    setRotatedDirU(*(Vec4Unaligned*)&worldDelta, m_rot, *(const Vec4Unaligned*)&scaled);
    vec4u_add4(m_angVel, *(const Vec4Unaligned*)&worldDelta);
}

// FUNCTION: SpinTires.exe 0x0079bbf0 ?getProjPointVelBox@HkpMotion@w52_leaves@@QBEXABUVec4Unaligned@2@0AAM1@Z size=459
void HkpMotion::getProjPointVelBox(const Vec4Unaligned& p, const Vec4Unaligned& normal, float& velOut, float& invVirtMassOut) const {
    HkVec4 r;
    r.x = p.x - m_centerOfMass.x;
    r.y = p.y - m_centerOfMass.y;
    r.z = p.z - m_centerOfMass.z;

    HkVec4 c;
    setCrossBA(c, normal, r);

    HkRealBoxW52 linDot = dot3Box(m_linVel, normal);
    HkRealBoxW52 angDot = dot3BoxHV(m_angVel, c);
    HkRealBoxW52 vel(angDot.m_v + linDot.m_v);

    HkVec4 localC;
    setRotatedInvDir3(localC, m_rot, c);

    HkVec4 scaled;
    scaled.x = mul_f(localC.x, m_invInertia.x);
    scaled.y = m_invInertia.y * localC.y;
    scaled.z = m_invInertia.z * localC.z;

    HkRealBoxW52 angMass = dot3BoxHH(scaled, localC);
    HkRealBoxW52 invMass(m_invInertia.w + angMass.m_v);
    velOut = vel.m_v;
    invVirtMassOut = invMass.m_v;
}

} // namespace w52_leaves

// ---------------------------------------------------------------------------
// Part B.7: hk_bvh_w38 comparator twins (0x0088a0a0 505B, 0x0088a2a0 409B).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x0088a0a0 ?eval@?$CompareAabbMetricOut@$00@hk_bvh_w38@@QBEIHH@Z size=505
template u32 hk_bvh_w38::CompareAabbMetricOut<1>::eval(int, int) const;

// FUNCTION: SpinTires.exe 0x0088a2a0 ?eval@?$CompareAabbCenterAxisOut@$00@hk_bvh_w38@@QBEIHH@Z size=409
// RELOC: 0xac DIR32 _g_hkHalf_00bed080
// RELOC: 0xd9 DIR32 _g_hkHalf_00bed080 addend=0x4
// RELOC: 0xed DIR32 _g_hkHalf_00bed080 addend=0x8
// RELOC: 0x101 DIR32 _g_hkHalf_00bed080 addend=0xc
template u32 hk_bvh_w38::CompareAabbCenterAxisOut<1>::eval(int, int) const;

// FUNCTION: SpinTires.exe 0x00662be0 ?chooseBestChild710@w52_leaves@@YGHPBUHkAabb@hk_bvh_w38@@00@Z size=710
namespace w52_leaves {
struct HkVec3In4 {
    float x, y, z, w;
    __forceinline HkVec3In4() {}
    __forceinline HkVec3In4(const hk_bvh_w38::HkVec4& o) : x(o.x), y(o.y), z(o.z) {}
};
struct HkAabbPod {
    hk_bvh_w38::HkVec4 m_min;
    HkVec3In4 m_max;
    __forceinline HkAabbPod() {}
    __forceinline HkAabbPod(const hk_bvh_w38::HkAabb& o) : m_min(o.m_min), m_max(o.m_max) {}
};
int __stdcall chooseBestChild710(const hk_bvh_w38::HkAabb* query, const hk_bvh_w38::HkAabb* a, const hk_bvh_w38::HkAabb* b) {
    HkAabbPod vols[2] = { *a, *b };
    hk_bvh_w38::HkVec4 aCenter, bCenter, aExtent, bExtent;
    aCenter.x = vols[0].m_min.x + vols[0].m_max.x;
    aCenter.y = vols[0].m_min.y + vols[0].m_max.y;
    aCenter.z = vols[0].m_min.z + vols[0].m_max.z;
    bCenter.x = vols[1].m_max.x + vols[1].m_min.x;
    bCenter.y = vols[1].m_max.y + vols[1].m_min.y;
    bCenter.z = vols[1].m_max.z + vols[1].m_min.z;
    aExtent.x = vols[0].m_max.x - vols[0].m_min.x;
    aExtent.y = vols[0].m_max.y - vols[0].m_min.y;
    aExtent.z = vols[0].m_max.z - vols[0].m_min.z;
    bExtent.x = vols[1].m_max.x - vols[1].m_min.x;
    bExtent.y = vols[1].m_max.y - vols[1].m_min.y;
    bExtent.z = vols[1].m_max.z - vols[1].m_min.z;
    aCenter.setSub4(aCenter, query->m_min);
    bCenter.setSub4(bCenter, query->m_min);
    aExtent.setAdd4(aExtent, query->m_max);
    bExtent.setAdd4(bExtent, query->m_max);
    hk_bvh_w38::HkRealBox bVol = hk_bvh_w38::hkSum3Box(bExtent);
    hk_bvh_w38::HkRealBox bDist = hk_bvh_w38::hkDot3Box(bCenter, bCenter);
    hk_bvh_w38::HkRealBox bScore(bDist.m_v * bVol.m_v);
    hk_bvh_w38::HkRealBox aVol = hk_bvh_w38::hkSum3Box(aExtent);
    hk_bvh_w38::HkRealBox aDist = hk_bvh_w38::hkDot3Box(aCenter, aCenter);
    hk_bvh_w38::HkRealBox aScore(aDist.m_v * aVol.m_v);
    int gt = (aScore.m_v > bScore.m_v) ? 1 : 0;
    return (gt != 0) ? 1 : 0;
}

// ---------------------------------------------------------------------------
// Part B.8: HkQTransform::setInverse (0x008c8ee0, 399 B) and
//           HkMat3U::setMulInverse (0x008c1ee0 649 B, 0x008c24b0 631 B).
// ---------------------------------------------------------------------------
static __forceinline void qt_set_mul4u(HkVec4& dst, float s, const Vec4Unaligned& v) {
    float* d = &dst.x;
    const float* p = &v.x;
    for (int i = 0; i < 4; ++i)
        d[i] = p[i] * s;
}

static __forceinline void qt_add_mul4u(HkVec4& dst, const Vec4Unaligned& v, float s) {
    float* d = &dst.x;
    const float* p = &v.x;
    for (int i = 0; i < 4; ++i, ++d, ++p)
        *d = s * *p + *d;
}

static __forceinline void qt_add_mul4u_r(HkVec4& dst, float s, const Vec4Unaligned& v) {
    float* d = &dst.x;
    const float* p = &v.x;
    for (int i = 0; i < 4; ++i)
        d[i] = s * p[i] + d[i];
}

static __forceinline float qt_dot3_inv(const Vec4Unaligned& b, const Vec4Unaligned& a) {
    float sum = 0.0f;
    const float* pb = &b.x;
    const float* pa = &a.x;
    for (int i = 0; i < 3; ++i)
        sum += pa[i] * pb[i];
    return sum;
}

static __forceinline void qt_cross_inv(HkVec4& dst, const Vec4Unaligned& q, const Vec4Unaligned& p) {
    dst.x = q.y * p.z - q.z * p.y;
    dst.y = q.z * p.x - p.z * q.x;
    dst.z = q.x * p.y - q.y * p.x;
    dst.w = 0.0f;
}

// FUNCTION: SpinTires.exe 0x008c8ee0 ?setInverse@HkQTransform@w52_leaves@@QAEXABU12@@Z size=399
// RELOC: 0x41 DIR32 _g_W52_Half
void HkQTransform::setInverse(const HkQTransform& t) {
    m_rot.x = -t.m_rot.x;
    m_rot.y = -t.m_rot.y;
    m_rot.z = -t.m_rot.z;
    m_rot.w = t.m_rot.w;

    float& qw = m_rot.w;
    float qreal = qw;
    float q2 = qreal * qreal;
    float q2m1 = q2 - g_W52_Half;
    HkVec4 v0;
    qt_set_mul4u(v0, q2m1, t.m_pos);
    float dot = qt_dot3_inv(t.m_pos, m_rot);
    qt_add_mul4u(v0, m_rot, dot);
    HkVec4 cross;
    qt_cross_inv(cross, m_rot, t.m_pos);
    qt_add_mul4u(v0, *(const Vec4Unaligned*)&cross, qreal);
    HkVec4 rotPos;
    rotPos.x = v0.x + v0.x;
    rotPos.y = v0.y + v0.y;
    rotPos.z = v0.z + v0.z;
    rotPos.w = v0.w + v0.w;
    m_pos.x = -rotPos.x;
    m_pos.y = -rotPos.y;
    m_pos.z = -rotPos.z;
    m_pos.w = -rotPos.w;
}

// FUNCTION: SpinTires.exe 0x008c1ee0 ?setMulInvA@HkMat3U@w52_leaves@@QAEXABU12@0@Z size=649
void HkMat3U::setMulInvA(const HkMat3U& a, const HkMat3U& b) {
    HkVec4 c0, c1, c2;
    qt_set_mul4u(c0, a.m_col0.x, b.m_col0);
    qt_set_mul4u(c1, a.m_col0.y, b.m_col0);
    qt_set_mul4u(c2, a.m_col0.z, b.m_col0);

    qt_add_mul4u(c0, b.m_col1, a.m_col1.x);
    qt_add_mul4u(c1, b.m_col1, a.m_col1.y);
    qt_add_mul4u(c2, b.m_col1, a.m_col1.z);

    qt_add_mul4u(c0, b.m_col2, a.m_col2.x);
    qt_add_mul4u(c1, b.m_col2, a.m_col2.y);
    qt_add_mul4u(c2, b.m_col2, a.m_col2.z);

    m_col0 = *(const Vec4Unaligned*)&c0;
    m_col1 = *(const Vec4Unaligned*)&c1;
    m_col2 = *(const Vec4Unaligned*)&c2;
}

// FUNCTION: SpinTires.exe 0x008c24b0 ?setMulInvB@HkMat3U@w52_leaves@@QAEXABU12@0@Z size=631
void HkMat3U::setMulInvB(const HkMat3U& a, const HkMat3U& b) {
    HkVec4 c0, c1, c2;
    float s;
    s = a.m_col0.x; qt_set_mul4u(c0, s, b.m_col0);
    s = a.m_col0.y; qt_set_mul4u(c1, s, b.m_col0);
    s = a.m_col0.z; qt_set_mul4u(c2, s, b.m_col0);

    s = a.m_col1.x; qt_add_mul4u_r(c0, s, b.m_col1);
    s = a.m_col1.y; qt_add_mul4u_r(c1, s, b.m_col1);
    s = a.m_col1.z; qt_add_mul4u_r(c2, s, b.m_col1);

    s = a.m_col2.x; qt_add_mul4u_r(c0, s, b.m_col2);
    s = a.m_col2.y; qt_add_mul4u_r(c1, s, b.m_col2);
    s = a.m_col2.z; qt_add_mul4u_r(c2, s, b.m_col2);

    m_col0 = *(const Vec4Unaligned*)&c0;
    m_col1 = *(const Vec4Unaligned*)&c1;
    m_col2 = *(const Vec4Unaligned*)&c2;
}

// ---------------------------------------------------------------------------
// Part B.9: 0x005a42f0 (443 B) and 0x008c5b50 (309 B).
// ---------------------------------------------------------------------------
static __forceinline HkRealBoxW52 dot3BoxU(const Vec4Unaligned& a, const Vec4Unaligned& b) {
    float s = 0.0f;
    s += a.x * b.x;
    s += a.y * b.y;
    s += a.z * b.z;
    return HkRealBoxW52(s);
}

static __forceinline float dot3Raw(const Vec4Unaligned& a, const Vec4Unaligned& b) {
    float s = 0.0f;
    s += a.x * b.x;
    s += a.y * b.y;
    return s + a.z * b.z;
}

// FUNCTION: SpinTires.exe 0x005a42f0 ?setMulInvDot@HkMat3U@w52_leaves@@QAEXABU12@0@Z size=443
void HkMat3U::setMulInvDot(const HkMat3U& a, const HkMat3U& b) {
    m_col0.x = dot3Raw(a.m_col0, b.m_col0);
    m_col0.y = dot3BoxU(a.m_col1, b.m_col0).m_v;
    m_col0.z = dot3BoxU(b.m_col0, a.m_col2).m_v;

    m_col1.x = dot3Raw(a.m_col0, b.m_col1);
    m_col1.y = dot3BoxU(a.m_col1, b.m_col1).m_v;
    m_col1.z = dot3BoxU(b.m_col1, a.m_col2).m_v;

    m_col2.x = dot3Raw(a.m_col0, b.m_col2);
    m_col2.y = dot3BoxU(a.m_col1, b.m_col2).m_v;
    m_col2.z = dot3BoxU(b.m_col2, a.m_col2).m_v;
}

static __forceinline void setRotatedDirMat3U(Vec4Unaligned& out, const HkMat3U& r, const Vec4Unaligned& v) {
    float vx = v.x;
    float vy = v.y;
    float vz = v.z;
    out.x = r.m_col1.x * vy + r.m_col0.x * vx + r.m_col2.x * vz;
    out.y = r.m_col1.y * vy + r.m_col0.y * vx + r.m_col2.y * vz;
    out.z = r.m_col1.z * vy + r.m_col0.z * vx + r.m_col2.z * vz;
    out.w = r.m_col1.w * vy + r.m_col0.w * vx + r.m_col2.w * vz;
}

// FUNCTION: SpinTires.exe 0x008c5b50 ?initMotionStatePos@w52_leaves@@YAXABUVec4Unaligned@1@AAUHkMotionState@1@@Z size=309
void __cdecl initMotionStatePos(const Vec4Unaligned& pos, HkMotionState& ms) {
    ms.m_90.x = 0.0f;
    ms.m_90.y = 0.0f;
    ms.m_90.z = 0.0f;
    ms.m_90.w = 0.0f;
    ms.m_30 = pos;
    HkVec4 rotLocalCom;
    setRotatedDirMat3U(*(Vec4Unaligned*)&rotLocalCom, ms.m_rot, ms.m_80);
    float savedW = ms.m_40.w;
    ms.m_40.x = pos.x + rotLocalCom.x;
    ms.m_40.y = pos.y + rotLocalCom.y;
    ms.m_40.z = pos.z + rotLocalCom.z;
    ms.m_40.w = pos.w + rotLocalCom.w;
    ms.m_50 = ms.m_40;
    ms.m_60 = ms.m_70;
    ms.m_40.w = savedW;
    ms.m_50.w = 0.0f;
}

} // namespace w52_leaves
