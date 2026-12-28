#include "exe/exe_u.h"
#include <math.h>
#include <new>

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00680000..0x0069ffff helpers (unit exe/exe_u).
//
// Address literals are used for vtable / static-object references because the
// exe has no .reloc section: the target's operands are raw immediates.
// ---------------------------------------------------------------------------

namespace exe_u {

// FUNCTION: SpinTires.exe 0x00698820 ?DoNothing@EmptyA@exe_u@@QAEXXZ size=1
void EmptyA::DoNothing() {}

// FUNCTION: SpinTires.exe 0x0069be00 ?DoNothing@EmptyB@exe_u@@QAEXXZ size=1
void EmptyB::DoNothing() {}

// FUNCTION: SpinTires.exe 0x0069be20 ?DoNothing@EmptyC@exe_u@@QAEXXZ size=1
void EmptyC::DoNothing() {}

// FUNCTION: SpinTires.exe 0x00698830 ?Get@Ret2A@exe_u@@QAEHXZ size=6
int Ret2A::Get() {
    return 2;
}

// FUNCTION: SpinTires.exe 0x0069bdc0 ?PickSecondA@exe_u@@YAHHH@Z size=5
int __cdecl PickSecondA(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0069bdd0 ?PickSecondB@exe_u@@YAHHH@Z size=5
int __cdecl PickSecondB(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0069bfe0 ?PickSecondC@exe_u@@YAHHH@Z size=5
int __cdecl PickSecondC(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0069bdf0 ?GetVtblA@exe_u@@YAPAXXZ size=6
void* __cdecl GetVtblA() {
    return (void*)0x00cc1b20;
}

// FUNCTION: SpinTires.exe 0x0069be10 ?GetVtblB@exe_u@@YAPAXXZ size=6
void* __cdecl GetVtblB() {
    return (void*)0x00cc1b68;
}

// FUNCTION: SpinTires.exe 0x0069be30 ?GetVtblC@exe_u@@YAPAXXZ size=6
void* __cdecl GetVtblC() {
    return (void*)0x00cc1b98;
}

// FUNCTION: SpinTires.exe 0x0069be50 ?GetVtblD@exe_u@@YAPAXXZ size=6
void* __cdecl GetVtblD() {
    return (void*)0x00cc1bc8;
}

// FUNCTION: SpinTires.exe 0x0069c040 ?GetVtblE@exe_u@@YAPAXXZ size=6
void* __cdecl GetVtblE() {
    return (void*)0x00cc1c10;
}

// FUNCTION: SpinTires.exe 0x0069be70 ?GetVtblF@exe_u@@YAPAXXZ size=6
void* __cdecl GetVtblF() {
    return (void*)0x00bf5e00;
}

// FUNCTION: SpinTires.exe 0x0069be90 ?GetVtblG@exe_u@@YAPAXXZ size=6
void* __cdecl GetVtblG() {
    return (void*)0x00bf5e0c;
}

// FUNCTION: SpinTires.exe 0x0069be60 ?ResetVtblA@exe_u@@YAXPAX@Z size=15
void __cdecl ResetVtblA(void* p) {
    if (p != 0) {
        *(void**)p = (void*)0x00bf5e00;
    }
}

// FUNCTION: SpinTires.exe 0x0069be80 ?ResetVtblB@exe_u@@YAXPAX@Z size=15
void __cdecl ResetVtblB(void* p) {
    if (p != 0) {
        *(void**)p = (void*)0x00bf5e0c;
    }
}

// FUNCTION: SpinTires.exe 0x0069c080 ??1VtA@exe_u@@QAE@XZ size=7
VtA::~VtA() {
    m_vptr = (void*)0x00bf5f6c;
}

// FUNCTION: SpinTires.exe 0x0069c090 ??1VtB@exe_u@@QAE@XZ size=7
VtB::~VtB() {
    m_vptr = (void*)0x00bf5f78;
}

// FUNCTION: SpinTires.exe 0x0069c0a0 ?SetVptr@VtC@exe_u@@QAEXXZ size=7
void VtC::SetVptr() {
    m_vptr = (void*)0x00bf5f6c;
}

// FUNCTION: SpinTires.exe 0x0069c0c0 ?SetVptr@VtD@exe_u@@QAEXXZ size=7
void VtD::SetVptr() {
    m_vptr = (void*)0x00bf5f6c;
}

// FUNCTION: SpinTires.exe 0x0069c0e0 ?SetVptr@VtE@exe_u@@QAEXXZ size=7
void VtE::SetVptr() {
    m_vptr = (void*)0x00bf5f78;
}

// FUNCTION: SpinTires.exe 0x0069c050 ?Init@VtF@exe_u@@QAEPAU12@XZ size=9
VtF* VtF::Init() {
    m_vptr = (void*)0x00bf5f2c;
    return this;
}

// FUNCTION: SpinTires.exe 0x0069c0d0 ?Init@VtG@exe_u@@QAEPAU12@XZ size=9
VtG* VtG::Init() {
    m_vptr = (void*)0x00bf5f6c;
    return this;
}

// FUNCTION: SpinTires.exe 0x0069bea0 ?Init@VtH@exe_u@@QAEPAU12@H@Z size=11
VtH* VtH::Init(int flag) {
    m_vptr = (void*)0x00bf5e00;
    return this;
}

// FUNCTION: SpinTires.exe 0x0069bf90 ?Init@VtI@exe_u@@QAEPAU12@H@Z size=11
VtI* VtI::Init(int flag) {
    m_vptr = (void*)0x00bf5e0c;
    return this;
}

// FUNCTION: SpinTires.exe 0x0069c0b0 ?IsSet@Flag54A@exe_u@@QBE_NXZ size=10
bool Flag54A::IsSet() const {
    return m_value != -1;
}

// FUNCTION: SpinTires.exe 0x0069c060 ?Set@BitsA@exe_u@@QAEPAU12@I@Z size=28
BitsA* BitsA::Set(u32 packed) {
    m_value = (packed >> 2) & 0x3ff;
    m_flags = packed & 3;
    return this;
}

// ---------------------------------------------------------------------------
// Vector destroy helpers: release the buffer through the global allocator
// when the capacity word is not flagged empty, then reset to empty.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00682890 ?Destroy@Vec32A@exe_u@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_u_alloc
// RELOC: 0x27 DIR32 _g_exe_u_alloc
void Vec32A::Destroy() {
    u32 cap = m_cap;
    m_count = 0;
    if ((cap & 0x80000000u) == 0) {
        AllocVtbl* vt = *(AllocVtbl**)&g_exe_u_alloc;
        vt->m_deallocate(&g_exe_u_alloc, m_first, (cap & 0x3fffffffu) * 32);
    }
    m_first = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x006828d0 ?Destroy@Vec32B@exe_u@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_u_alloc
// RELOC: 0x27 DIR32 _g_exe_u_alloc
void Vec32B::Destroy() {
    u32 cap = m_cap;
    m_count = 0;
    if ((cap & 0x80000000u) == 0) {
        AllocVtbl* vt = *(AllocVtbl**)&g_exe_u_alloc;
        vt->m_deallocate(&g_exe_u_alloc, m_first, (cap & 0x3fffffffu) * 32);
    }
    m_first = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00690550 ?Destroy@Vec32C@exe_u@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_u_alloc
// RELOC: 0x27 DIR32 _g_exe_u_alloc
void Vec32C::Destroy() {
    u32 cap = m_cap;
    m_count = 0;
    if ((cap & 0x80000000u) == 0) {
        AllocVtbl* vt = *(AllocVtbl**)&g_exe_u_alloc;
        vt->m_deallocate(&g_exe_u_alloc, m_first, (cap & 0x3fffffffu) * 32);
    }
    m_first = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00690e90 ?Destroy@Vec32D@exe_u@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_u_alloc
// RELOC: 0x27 DIR32 _g_exe_u_alloc
void Vec32D::Destroy() {
    u32 cap = m_cap;
    m_count = 0;
    if ((cap & 0x80000000u) == 0) {
        AllocVtbl* vt = *(AllocVtbl**)&g_exe_u_alloc;
        vt->m_deallocate(&g_exe_u_alloc, m_first, (cap & 0x3fffffffu) * 32);
    }
    m_first = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00682930 ?Destroy@Vec16A@exe_u@@QAEXXZ size=62
// RELOC: 0x13 DIR32 _g_exe_u_alloc
// RELOC: 0x28 DIR32 _g_exe_u_alloc
void Vec16A::Destroy() {
    u32 cap = m_cap;
    m_count = 0;
    if ((cap & 0x80000000u) == 0) {
        AllocVtbl* vt = *(AllocVtbl**)&g_exe_u_alloc;
        vt->m_deallocate(&g_exe_u_alloc, m_first, (cap & 0x3fffffffu) * 16);
    }
    m_first = 0;
    m_cap = 0x80000000;
}

// ---------------------------------------------------------------------------
// Empty-state constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00682970 ??0EmptyVecA@exe_u@@QAE@XZ size=29
EmptyVecA::EmptyVecA() {
    m_count = 0;
    m_first = 0;
    m_cap = 0x80000000;
    m_wC = 0;
}

// FUNCTION: SpinTires.exe 0x00690ed0 ??0EmptyVecB@exe_u@@QAE@XZ size=29
EmptyVecB::EmptyVecB() {
    m_count = 0;
    m_first = 0;
    m_cap = 0x80000000;
    m_wC = 0;
}

// FUNCTION: SpinTires.exe 0x00694b90 ??0EmptyVecC@exe_u@@QAE@XZ size=29
EmptyVecC::EmptyVecC() {
    m_count = 0;
    m_first = 0;
    m_cap = 0x80000000;
    m_wC = 0;
}

// ---------------------------------------------------------------------------
// Pair-of-inline-vectors constructors and destroy helper.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00694c20 ??0PairVecA@exe_u@@QAE@XZ size=33
PairVecA::PairVecA() {
    m_count = 0;
    m_first = 0;
    m_cap = 0x80000000;
    m_wC = 0;
    m_w18 = 0;
    m_d10 = 0;
    m_d14 = 0;
}

// FUNCTION: SpinTires.exe 0x006987f0 ??0PairVecB@exe_u@@QAE@XZ size=36
PairVecB::PairVecB() {
    m_count = 0;
    m_first = 0;
    m_cap = 0x80000000;
    m_wC = 0;
    m_w18 = 0;
    m_d10 = 0;
    m_d14 = 0;
    m_d1C = 0;
}

// FUNCTION: SpinTires.exe 0x00682990 ?Destroy@PairVecA@exe_u@@QAEXXZ size=78
// RELOC: 0x13 DIR32 _g_exe_u_alloc
// RELOC: 0x27 DIR32 _g_exe_u_alloc
void PairVecA::Destroy() {
    u32 cap = m_cap;
    m_count = 0;
    if ((cap & 0x80000000u) == 0) {
        AllocVtbl* vt = *(AllocVtbl**)&g_exe_u_alloc;
        vt->m_deallocate(&g_exe_u_alloc, m_first, (cap & 0x3fffffffu) * 32);
    }
    m_first = 0;
    m_cap = 0x80000000;
    m_wC = 0;
    m_w18 = 0;
    m_d10 = 0;
    m_d14 = 0;
}

// ---------------------------------------------------------------------------
// Two inline vectors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00682910 ??0TwoVecA@exe_u@@QAE@XZ size=20
TwoVecA::TwoVecA() {
    m_first = 0;
    m_cap = 0;
    m_first2 = 0;
    m_cap2 = 0x80000000;
}

// ---------------------------------------------------------------------------
// Interface forwarders: call slot 0 with a zero argument.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0069bde0 ?CallMethodA@exe_u@@YAXPAUIfaceA@1@@Z size=13
void __cdecl CallMethodA(IfaceA* p) {
    p->Method(0);
}

// FUNCTION: SpinTires.exe 0x0069be40 ?CallMethodB@exe_u@@YAXPAUIfaceB@1@@Z size=13
void __cdecl CallMethodB(IfaceB* p) {
    p->Method(0);
}

// FUNCTION: SpinTires.exe 0x0069c010 ?CallMethodC@exe_u@@YAXPAUIfaceC@1@@Z size=13
void __cdecl CallMethodC(IfaceC* p) {
    p->Method(0);
}

// ---------------------------------------------------------------------------
// Guarded dispatch.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00698840 ?Method@DispA@exe_u@@QAEPAU12@I@Z size=31
DispA* DispA::Method(u32 flag) {
    if ((m_dC & flag) == 0) {
        return (DispA*)m_obj130->Dispatch(flag);
    }
    return this;
}

// ---------------------------------------------------------------------------
// Per-thread heap block release.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00698860 ?ReleaseBlockA@exe_u@@YAXPAUBlockObj@1@@Z size=35
// RELOC: 0x1 DIR32 _g_exe_u_tls_index
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void __cdecl ReleaseBlockA(BlockObj* p) {
    HeapObj* heap = (HeapObj*)TlsGetValue(g_exe_u_tls_index);
    heap->m_alloc->Release(p, p->m_size);
}

// FUNCTION: SpinTires.exe 0x0069beb0 ?ReleaseBlockB@exe_u@@YAXPAUBlockObj@1@@Z size=35
// RELOC: 0x1 DIR32 _g_exe_u_tls_index
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void __cdecl ReleaseBlockB(BlockObj* p) {
    HeapObj* heap = (HeapObj*)TlsGetValue(g_exe_u_tls_index);
    heap->m_alloc->Release(p, p->m_size);
}

// ---------------------------------------------------------------------------
// fabs wrapper.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0069c130 ?AbsA@exe_u@@YAMM@Z size=15
float __cdecl AbsA(float x) {
    x = fabsf(x);
    return x;
}

// ---------------------------------------------------------------------------
// Three-vector destroy: release each 4-byte-element buffer, reset it to the
// empty state, then reset the vptr.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0069bee0 ?Destroy@Destroy3@exe_u@@QAEXXZ size=165
// RELOC: 0x12 DIR32 _g_exe_u_alloc
// RELOC: 0x28 DIR32 _g_exe_u_alloc
// RELOC: 0x47 DIR32 _g_exe_u_alloc
// RELOC: 0x5a DIR32 _g_exe_u_alloc
// RELOC: 0x79 DIR32 _g_exe_u_alloc
// RELOC: 0x8c DIR32 _g_exe_u_alloc
static __forceinline void ReleaseVec4(u32*& first, u32& count, u32& cap) {
    u32 c = cap;
    count = 0;
    if ((c & 0x80000000u) == 0) {
        AllocVtbl* vt = *(AllocVtbl**)&g_exe_u_alloc;
        vt->m_deallocate(&g_exe_u_alloc, first, (c & 0x3fffffffu) * 4);
    }
    first = 0;
    cap = 0x80000000;
}

void Destroy3::Destroy() {
    ReleaseVec4(m_c, m_c_count, m_c_cap);
    ReleaseVec4(m_b, m_b_count, m_b_cap);
    ReleaseVec4(m_a, m_a_count, m_a_cap);
    m_vptr = (void*)0x00bece58;
}

// ---------------------------------------------------------------------------
// Scalar deleting destructor wrapper.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0069bfa0 ?ScalarDelete@DelObj@exe_u@@QAEPAU12@I@Z size=49
// RELOC: 0x4 REL32 ?Destroy@Destroy3@exe_u@@QAEXXZ
// RELOC: 0x10 DIR32 _g_exe_u_tls_index
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
DelObj* DelObj::ScalarDelete(u32 flags) {
    ((Destroy3*)this)->Destroy();
    if (flags & 1) {
        HeapObj* heap = (HeapObj*)TlsGetValue(g_exe_u_tls_index);
        heap->m_alloc->Release(this, m_w4);
    }
    return this;
}

// ---------------------------------------------------------------------------
// Callee forwarders.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00691030 ?WrapperA@exe_u@@YAXHH@Z size=50
// RELOC: 0x27 REL32 _FUN_006843c0
void __cdecl WrapperA(int a, int b) {
    LocalA local;
    local.m_d80 = 0;
    FUN_006843c0(a, &local, b);
}

// FUNCTION: SpinTires.exe 0x00691070 ?WrapperC@exe_u@@YAXHH@Z size=50
// RELOC: 0x27 REL32 _FUN_00684980
void __cdecl WrapperC(int a, int b) {
    LocalA local;
    local.m_d80 = 0;
    FUN_00684980(a, &local, b);
}

// FUNCTION: SpinTires.exe 0x006910b0 ?WrapperD@exe_u@@YAXHH@Z size=50
// RELOC: 0x27 REL32 _FUN_00685130
void __cdecl WrapperD(int a, int b) {
    LocalA local;
    local.m_d80 = 0;
    FUN_00685130(a, &local, b);
}

// FUNCTION: SpinTires.exe 0x006910f0 ?WrapperE@exe_u@@YAXHH@Z size=50
// RELOC: 0x27 REL32 _FUN_00685ba0
void __cdecl WrapperE(int a, int b) {
    LocalA local;
    local.m_d80 = 0;
    FUN_00685ba0(a, &local, b);
}

// FUNCTION: SpinTires.exe 0x00691130 ?WrapperF@exe_u@@YAXHH@Z size=50
// RELOC: 0x27 REL32 _FUN_00687b60
void __cdecl WrapperF(int a, int b) {
    LocalA local;
    local.m_d80 = 0;
    FUN_00687b60(a, &local, b);
}

// FUNCTION: SpinTires.exe 0x00691200 ?WrapperG@exe_u@@YAXHH@Z size=50
// RELOC: 0x27 REL32 _FUN_006881a0
void __cdecl WrapperG(int a, int b) {
    LocalA local;
    local.m_d80 = 0;
    FUN_006881a0(a, &local, b);
}

// FUNCTION: SpinTires.exe 0x00698c40 ?WrapperL@exe_u@@YAXHH@Z size=50
// RELOC: 0x27 REL32 _FUN_00695840
void __cdecl WrapperL(int a, int b) {
    LocalA local;
    local.m_d80 = 0;
    FUN_00695840(a, &local, b);
}

// FUNCTION: SpinTires.exe 0x00698c80 ?WrapperM@exe_u@@YAXHH@Z size=50
// RELOC: 0x27 REL32 _FUN_00696760
void __cdecl WrapperM(int a, int b) {
    LocalA local;
    local.m_d80 = 0;
    FUN_00696760(a, &local, b);
}

// FUNCTION: SpinTires.exe 0x00693180 ?WrapperH@exe_u@@YAXHH@Z size=50
// RELOC: 0x27 REL32 _FUN_0068cbd0
void __cdecl WrapperH(int a, int b) {
    LocalA local;
    local.m_d80 = 0;
    FUN_0068cbd0(a, &local, b);
}

// FUNCTION: SpinTires.exe 0x00690fb0 ?WrapperB@exe_u@@YAXHHH@Z size=58
// RELOC: 0x2f REL32 _FUN_00683150
void __cdecl WrapperB(int a, int b, int c) {
    LocalB local;
    local.m_d200 = 0;
    FUN_00683150(a, b, &local, c);
}

// FUNCTION: SpinTires.exe 0x00690ff0 ?WrapperI@exe_u@@YAXHHH@Z size=58
// RELOC: 0x2f REL32 _FUN_00683b20
void __cdecl WrapperI(int a, int b, int c) {
    LocalB local;
    local.m_d200 = 0;
    FUN_00683b20(a, b, &local, c);
}

// ---------------------------------------------------------------------------
// Scratch-object wrappers with a seeded method call.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00694cf0 ?WrapperJ@exe_u@@YAXHH@Z size=66
// RELOC: 0x37 REL32 _FUN_00683150
void __cdecl WrapperJ(int a, int b) {
    LocalC local;
    local.m_d0 = b;
    local.m_d4 = 1;
    local.m_d208 = 0;
    FUN_00683150(a, a, &local.m_d8, &local);
}

// FUNCTION: SpinTires.exe 0x00694d40 ?WrapperK@exe_u@@YAXHHH@Z size=73
// RELOC: 0x3e REL32 _FUN_00683b20
void __cdecl WrapperK(int a, int b, int c) {
    LocalC local;
    local.m_d0 = c;
    local.m_d4 = 1;
    local.m_d208 = 0;
    FUN_00683b20(a, b, &local.m_d8, &local);
}

// ---------------------------------------------------------------------------
// Two-vptr constructor chain.
// ---------------------------------------------------------------------------

// The 0x0069c260 constructor is a three-level polymorphic construction
// chain: A1 (first vptr + payload), B1 (second vptr), C1 (own vptr pair +
// payload), C2 (final vptr pair + payload).
A1::A1(int flag) {
    if (flag) {
        m_dC = 0;
    }
}

B1::B1() {
}

C1::C1(int flag) : A1(flag), B1() {
    if (flag) {
        m_dC = 7;
        m_b15 = 3;
    }
}

// FUNCTION: SpinTires.exe 0x0069c260 ??0C2@exe_u@@QAE@H@Z size=89
C2::C2(int flag) : C1(flag) {
    if (flag) {
        m_dC = 0x11;
        m_b15 = 7;
    }
}

// Residue: target `xor eax, eax` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x0069c020 ?MakeCtorA@exe_u@@YAIXZ size=28
u32 __cdecl MakeCtorA() {
    __declspec(align(16)) C2 local(0);
    return *(u32*)&local;
}

// ---------------------------------------------------------------------------
// Placement construction.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0069bff0 ?ConstructA@exe_u@@YAXPAUC2@1@H@Z size=19
void __cdecl ConstructA(C2* p, int flag) {
    if (p != 0) {
        new (p) C2(flag);
    }
}

// ---------------------------------------------------------------------------
// Vector deleting destructor over a 2-byte-element buffer.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00682cf0 ?ScalarDelete@DelVec@exe_u@@QAEPAU12@I@Z size=96
// RELOC: 0x13 DIR32 _g_exe_u_alloc
// RELOC: 0x26 DIR32 _g_exe_u_alloc
// RELOC: 0x42 DIR32 _g_exe_u_tls_index
// RELOC: 0x49 DIR32 __imp__TlsGetValue@4
DelVec* DelVec::ScalarDelete(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if ((cap & 0x80000000u) == 0) {
        AllocVtbl* vt = *(AllocVtbl**)&g_exe_u_alloc;
        vt->m_deallocate(&g_exe_u_alloc, m_first, (cap & 0x3fffffffu) * 2);
    }
    m_first = 0;
    m_cap = 0x80000000;
    if (flags & 1) {
        HeapObj* heap = (HeapObj*)TlsGetValue(g_exe_u_tls_index);
        heap->m_alloc->Release(this, 0x14);
    }
    return this;
}

// ---------------------------------------------------------------------------
// Square-root helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0069c6d0 ?SqrtA@exe_u@@YAMM@Z size=18
float __cdecl SqrtA(float x) {
    x = sqrtf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x0069c6f0 ?RecipSqrtA@exe_u@@YAMM@Z size=30
float __cdecl RecipSqrtA(float x) {
    x = 1.0f / sqrtf(x);
    return x;
}

// ---------------------------------------------------------------------------
// Small dispatch objects.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0069c170 ?Method@C170@exe_u@@QAEXPAX@Z size=18
// RELOC: 0xb REL32 ?Some@I170@exe_u@@QAEXPAXH@Z
void C170::Method(void* p) {
    m_obj8->Some(p, 0);
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov eax, [esp+0x10]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0069c190 ?F190@exe_u@@YAXPAUC190@1@HHH@Z size=28
// RELOC: 0x17 REL32 ?Some@I190@exe_u@@QAEXHHH@Z
void __cdecl F190(C190* a, int b, int c, int d) {
    I190* obj = a->m_p18;
    obj->Some(b, c, d);
}

// ---------------------------------------------------------------------------
// Object initialised through a base constructor call and a held-object call.
// ---------------------------------------------------------------------------

// Residue: target `mov eax, [esp+0x8]` vs base `mov ecx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0069c1f0 ?Init@C1F0@exe_u@@QAEPAU12@PAUC230Obj@2@@Z size=50
// RELOC: 0x8 REL32 ?BaseCtor@Base1F0@exe_u@@QAEXHH@Z
// RELOC: 0x28 REL32 ?Some@C230Obj@exe_u@@QAEXXZ
C1F0* C1F0::Init(C230Obj* p) {
    ((Base1F0*)this)->BaseCtor(0x11, 7);
    m_p18 = p;
    m_vptr0 = (void*)0x00bf6028;
    m_vptr10 = (void*)0x00bf6008;
    m_b1c = 6;
    m_p18->Some();
    return this;
}

// FUNCTION: SpinTires.exe 0x0069c230 ??1C230@exe_u@@UAE@XZ size=39
// RELOC: 0x14 REL32 ?Some@C230Obj@exe_u@@QAEXXZ
C230::~C230() throw() {
    m_p18->Some();
}

// ---------------------------------------------------------------------------
// Vector-of-records destroy.
// ---------------------------------------------------------------------------

// Residue: target `<nop>` vs base `push edi` (register/schedule).
// FUNCTION: SpinTires.exe 0x00691170 ?Destroy@Vec64A@exe_u@@QAEXPAUAlloc2@2@@Z size=134
// RELOC: 0x35 DIR32 _g_exe_u_alloc
// RELOC: 0x3e DIR32 _g_exe_u_alloc
void Vec64A::Destroy(Alloc2* a) {
    Elem64* base = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        u32* cap = &base[i].m_cap;
        do {
            u32 c = *cap;
            cap[-1] = 0;
            if ((c & 0x80000000u) == 0) {
                AllocVtbl* vt = *(AllocVtbl**)&g_exe_u_alloc;
                vt->m_deallocate(&g_exe_u_alloc, (void*)cap[-2], (c & 0x3fffffffu) * 2);
            }
            cap[-2] = 0;
            *cap = 0x80000000;
            --i;
            cap -= 0x10;
        } while (i >= 0);
    }
    u32 cap2 = m_cap;
    m_count = 0;
    if ((cap2 & 0x80000000u) == 0) {
        AllocVtbl* vt = *(AllocVtbl**)a;
        vt->m_deallocate(a, m_first, (cap2 & 0x3fffffffu) * 0x40);
    }
    m_first = 0;
    m_cap = 0x80000000;
}

// Residue (register/schedule): loop prologue allocation. The target loads
// m_first into eax *before* `push edi` and shifts `i` in ecx
// (`mov ecx, edi; shl ecx, 6; lea esi, [ecx+eax+8]`); single-TU MSVC 9 loads
// m_first into ecx after the initial `js` and shifts `i` in eax
// (`mov ecx, [ebx]; mov eax, edi; shl eax, 6; lea esi, [eax+ecx+8]`).
// Five source spellings (do-while with &m_first[i].m_cap, base local, scaled
// pointer arithmetic, element reference; for/while with cap in the body) all
// canonicalise to the same base allocation; for/while restructure to 147 B.
// The /GL+/LTCG probe gives 84.6% (worse) and keeps the base allocation, so it
// is not an LTCG convention rewrite.
// FUNCTION: SpinTires.exe 0x00695710 ?Destroy@Vec64A@exe_u@@QAEXXZ size=137
// RELOC: 0x35 DIR32 _g_exe_u_alloc
// RELOC: 0x3e DIR32 _g_exe_u_alloc
// RELOC: 0x62 DIR32 _g_exe_u_alloc
// RELOC: 0x76 DIR32 _g_exe_u_alloc
//
// Byte-identical to 0x00698b10 `Vec64C::Destroy` (same global allocator, same
// loop); the earlier "ICF duplicate of 0x00691170" note was wrong - 0x00691170
// takes its allocator as a stack argument (`ret 4`) and loads a vtable through
// it, while this body calls through the global allocator and is caller-clean.
// The ecx `this` + `ret` epilogue is plain `__thiscall` with no stack arguments.
void Vec64A::Destroy() {
    int i = m_count - 1;
    if (i >= 0) {
        u32* cap = &m_first[i].m_cap;
        do {
            u32 c = *cap;
            cap[-1] = 0;
            if ((c & 0x80000000u) == 0) {
                AllocVtbl* vt = *(AllocVtbl**)&g_exe_u_alloc;
                vt->m_deallocate(&g_exe_u_alloc, (void*)cap[-2], (c & 0x3fffffffu) * 2);
            }
            cap[-2] = 0;
            *cap = 0x80000000;
            --i;
            cap -= 0x10;
        } while (i >= 0);
    }
    u32 c2 = m_cap;
    m_count = 0;
    if ((c2 & 0x80000000u) == 0) {
        AllocVtbl* vt = *(AllocVtbl**)&g_exe_u_alloc;
        vt->m_deallocate(&g_exe_u_alloc, m_first, (c2 & 0x3fffffffu) * 0x40);
    }
    m_first = 0;
    m_cap = 0x80000000;
}


// Residue: target `mov ecx, [ecx+0x18]` vs base `mov eax, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0069c140 ?Method@C140@exe_u@@QAEXHMH@Z size=46
// RELOC: 0xa REL32 ?First@I140@exe_u@@QAEXH@Z
// RELOC: 0x23 REL32 ?Second@X140@exe_u@@QAEXHHPAMH@Z
void C140::Method(int a, float f, int b) {
    m_p18->First(b);
    *(float*)&b = f;
    ((X140*)a)->Second(a, b, (float*)&b, b);
}

// FUNCTION: SpinTires.exe 0x00698cc0 ?ScalarDelete@DelObj2@exe_u@@QAEPAU12@I@Z size=49
// RELOC: 0x4 REL32 @FUN_0065d8c0@4
// RELOC: 0x10 DIR32 _g_exe_u_tls_index
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
DelObj2* DelObj2::ScalarDelete(u32 flags) {
    FUN_0065d8c0(this);
    if (flags & 1) {
        HeapObj* heap = (HeapObj*)TlsGetValue(g_exe_u_tls_index);
        heap->m_alloc->Release(this, m_w4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x006830f0 ?EraseRangeA@exe_u@@YAXPAUElem64@1@H@Z size=89
// RELOC: 0x35 DIR32 _g_exe_u_alloc
// RELOC: 0x3e DIR32 _g_exe_u_alloc
void __cdecl EraseRangeA(Elem64* elems, int last) {
    int i = last - 1;
    if (i >= 0) {
        u32* cap = &elems[i].m_cap;
        do {
            u32 c = *cap;
            cap[-1] = 0;
            if ((c & 0x80000000u) == 0) {
                AllocVtbl* vt = *(AllocVtbl**)&g_exe_u_alloc;
                vt->m_deallocate(&g_exe_u_alloc, (void*)cap[-2], (c & 0x3fffffffu) * 2);
            }
            cap[-2] = 0;
            *cap = 0x80000000;
            --i;
            cap -= 0x10;
        } while (i >= 0);
    }
}

// Residue: target `<nop>` vs base `push edi` (register/schedule).
// FUNCTION: SpinTires.exe 0x00698b10 ?Destroy@Vec64C@exe_u@@QAEXXZ size=137
// RELOC: 0x35 DIR32 _g_exe_u_alloc
// RELOC: 0x3e DIR32 _g_exe_u_alloc
// RELOC: 0x62 DIR32 _g_exe_u_alloc
// RELOC: 0x76 DIR32 _g_exe_u_alloc
void Vec64C::Destroy() {
    int i = m_count - 1;
    if (i >= 0) {
        u32* cap = &m_first[i].m_cap;
        do {
            u32 c = *cap;
            cap[-1] = 0;
            if ((c & 0x80000000u) == 0) {
                AllocVtbl* vt = *(AllocVtbl**)&g_exe_u_alloc;
                vt->m_deallocate(&g_exe_u_alloc, (void*)cap[-2], (c & 0x3fffffffu) * 2);
            }
            cap[-2] = 0;
            *cap = 0x80000000;
            --i;
            cap -= 0x10;
        } while (i >= 0);
    }
    u32 c2 = m_cap;
    m_count = 0;
    if ((c2 & 0x80000000u) == 0) {
        AllocVtbl* vt = *(AllocVtbl**)&g_exe_u_alloc;
        vt->m_deallocate(&g_exe_u_alloc, m_first, (c2 & 0x3fffffffu) * 0x40);
    }
    m_first = 0;
    m_cap = 0x80000000;
}

// Residue: target `<nop>` vs base `push edi` (register/schedule).
// FUNCTION: SpinTires.exe 0x00688130 ?Clear@Vec64D@exe_u@@QAEXXZ size=103
// RELOC: 0x35 DIR32 _g_exe_u_alloc
// RELOC: 0x3e DIR32 _g_exe_u_alloc
void Vec64D::Clear() {
    u8* base = (u8*)m_first + 0x8;
    int i = m_count - 1;
    if (i >= 0) {
        u32* cap = (u32*)(base + i * 0x40);
        do {
            u32 c = *cap;
            cap[-1] = 0;
            if ((c & 0x80000000u) == 0) {
                AllocVtbl* vt = *(AllocVtbl**)&g_exe_u_alloc;
                vt->m_deallocate(&g_exe_u_alloc, (void*)cap[-2], (c & 0x3fffffffu) * 2);
            }
            cap[-2] = 0;
            *cap = 0x80000000;
            --i;
            cap -= 0x10;
        } while (i >= 0);
    }
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x00694bb0 ?ScalarDelete@DelObj3@exe_u@@QAEPAU12@I@Z size=97
// RELOC: 0x13 DIR32 _g_exe_u_alloc
// RELOC: 0x27 DIR32 _g_exe_u_alloc
// RELOC: 0x43 DIR32 _g_exe_u_tls_index
// RELOC: 0x4a DIR32 __imp__TlsGetValue@4
DelObj3* DelObj3::ScalarDelete(u32 flags) {
    u32 cap = m_cap;
    m_count = 0;
    if ((cap & 0x80000000u) == 0) {
        AllocVtbl* vt = *(AllocVtbl**)&g_exe_u_alloc;
        vt->m_deallocate(&g_exe_u_alloc, m_first, (cap & 0x3fffffffu) * 32);
    }
    m_first = 0;
    m_cap = 0x80000000;
    if (flags & 1) {
        HeapObj* heap = (HeapObj*)TlsGetValue(g_exe_u_tls_index);
        heap->m_alloc->Release(this, 0x20);
    }
    return this;
}

// Residue: target `<nop>` vs base `mov edx, [edi]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00682a80 ?Push@Vec32P@exe_u@@QAEXIPAUElem32V@2@@Z size=80
// RELOC: 0x10 REL32 ?Grow@Vec32P@exe_u@@QAEIIPAUElem32V@2@@Z
// RELOC: 0x46 REL32 ?Commit@Vec32P@exe_u@@QAEXIG@Z
void Vec32P::Push(u32 index, Elem32V* src) {
    u16 slot = (u16)Grow(index, src);
    Elem32V* e = &m_first[index];
    e->m_x = src->m_x;
    e->m_y = src->m_y;
    e->m_z = src->m_z;
    e->m_w = src->m_w;
    e->m_u = src->m_u;
    e->m_v = src->m_v;
    Commit(index, slot);
}

// Residue: target `mov ecx, [ecx+0x18]` vs base `mov edx, [ecx+0x18]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0069c1b0 ?F1B0@exe_u@@YAXPAUObj1B0@1@HHHH@Z size=60
// RELOC: 0x24 REL32 _FUN_00820df0
void __cdecl F1B0(Obj1B0* a, int b, int c, int d, int e) {
    Local1B0 local;
    local.m_4 = a->m_p4->m_p18;
    local.m_0 = a->m_p0->m_p18;
    FUN_00820df0(&local, b, c, d, e);
}

// ---------------------------------------------------------------------------
// Range notes (0x00680000..0x0069ffff):
//
// Blocked - no standard ABI can express the target:
//   0x0069c0f0  float min/max select written with FUCOMI + FCMOVNB; MSVC 9.0
//               SP1 never emits FCMOV from C++ (CRT asm helper).
//   0x0069c110  same, FCMOVB.
//
// Standard ABI but register/schedule residue (annotated, partial):
//   0x00695710  Vec64A::Destroy()     91.0%  byte-identical to 0x00698b10;
//                                            loop-prologue registers only.
//   0x00682a80  Vec32P::Push            85.5%  address computation scheduled
//                                              after the argument pushes.
//   0x0069c020  MakeCtorA              91.2%  `push 0` vs `xor eax,eax; push eax`.
//   0x0069c190  F190                  76.5%  load order of the three arguments.
//   0x0069c1f0  C1F0::Init            92.7%  p kept in ecx and not reloaded.
//   0x0069c140  C140::Method          61.8%  b not kept in a callee-saved reg.
//   0x0069c1b0  F1B0                  48.9%  register/schedule of the gathered words.
//   0x00691170  Vec64A::Destroy       91.0%  loop pointer/prologue registers.
//   0x00698b10  Vec64C::Destroy       91.0%  same loop shape.
//   0x00688130  Vec64D::Clear         60.1%  this kept on the stack vs ebp.
// ---------------------------------------------------------------------------

} // namespace exe_u
