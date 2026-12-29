#include "decomp_macros.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern "C" {
extern u32 g_W53_TlsIndex;
__declspec(dllimport) void* __stdcall TlsGetValue(u32);
}

namespace w53_leaves {

struct AllocVtbl2 {
    u8 m_pad[4];
    void* (__stdcall* m_alloc)(u32);
    void (__stdcall* m_free)(void*, u32);
};
struct AllocCtx2 { AllocVtbl2* m_vtbl; };
struct TlsCtx2 { u8 m_pad[0x2c]; AllocCtx2* m_alloc; };
DECOMP_OFFSET_ASSERT(TlsCtx2, m_alloc, 0x2c);

template <int Size>
static inline void TlsFree2(void* p) {
    TlsCtx2* tls = (TlsCtx2*)TlsGetValue(g_W53_TlsIndex);
    tls->m_alloc->m_vtbl->m_free(p, Size);
}

struct ThreadAlloc2 {
    virtual void T0();
    virtual void T1();
    virtual void T2(void* p, u16 tag);
};
struct ThreadHeap2 { u8 m_pad[0x2c]; ThreadAlloc2* m_alloc; };
DECOMP_OFFSET_ASSERT(ThreadHeap2, m_alloc, 0x2c);

} // namespace w53_leaves

// FUNCTION: SpinTires.exe 0x004a6620 ?ctor@TC_004a6620@w53_leaves@@QAEPAU12@_N@Z size=47
// RELOC: 0x11 DIR32 _g_W53_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TC_004a6620 { void* m_vfptr; TC_004a6620* ctor(bool b); }; }
w53_leaves::TC_004a6620* __thiscall w53_leaves::TC_004a6620::ctor(bool b) {
    m_vfptr = (void*)0x00bf5f2cu;
    if (b & 1) { w53_leaves::TlsFree2<0x4>(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x005c6200 ?ctor@TC_005c6200@w53_leaves@@QAEPAU12@_N@Z size=47
// RELOC: 0x11 DIR32 _g_W53_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TC_005c6200 { void* m_vfptr; TC_005c6200* ctor(bool b); }; }
w53_leaves::TC_005c6200* __thiscall w53_leaves::TC_005c6200::ctor(bool b) {
    m_vfptr = (void*)0x00bf2084u;
    if (b & 1) { w53_leaves::TlsFree2<0x4>(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x006c5280 ?ctor@TC_006c5280@w53_leaves@@QAEPAU12@_N@Z size=47
// RELOC: 0x11 DIR32 _g_W53_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TC_006c5280 { void* m_vfptr; TC_006c5280* ctor(bool b); }; }
w53_leaves::TC_006c5280* __thiscall w53_leaves::TC_006c5280::ctor(bool b) {
    m_vfptr = (void*)0x00bf65d4u;
    if (b & 1) { w53_leaves::TlsFree2<0x8>(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x006c5350 ?ctor@TC_006c5350@w53_leaves@@QAEPAU12@_N@Z size=47
// RELOC: 0x11 DIR32 _g_W53_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TC_006c5350 { void* m_vfptr; TC_006c5350* ctor(bool b); }; }
w53_leaves::TC_006c5350* __thiscall w53_leaves::TC_006c5350::ctor(bool b) {
    m_vfptr = (void*)0x00bf65d4u;
    if (b & 1) { w53_leaves::TlsFree2<0x8>(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x006c5410 ?ctor@TC_006c5410@w53_leaves@@QAEPAU12@_N@Z size=47
// RELOC: 0x11 DIR32 _g_W53_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TC_006c5410 { void* m_vfptr; TC_006c5410* ctor(bool b); }; }
w53_leaves::TC_006c5410* __thiscall w53_leaves::TC_006c5410::ctor(bool b) {
    m_vfptr = (void*)0x00bf661cu;
    if (b & 1) { w53_leaves::TlsFree2<0xc>(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x0075aae0 ?ctor@TC_0075aae0@w53_leaves@@QAEPAU12@_N@Z size=47
// RELOC: 0x11 DIR32 _g_W53_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TC_0075aae0 { void* m_vfptr; TC_0075aae0* ctor(bool b); }; }
w53_leaves::TC_0075aae0* __thiscall w53_leaves::TC_0075aae0::ctor(bool b) {
    m_vfptr = (void*)0x00bfdb90u;
    if (b & 1) { w53_leaves::TlsFree2<0x40>(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x0075ab40 ?ctor@TC_0075ab40@w53_leaves@@QAEPAU12@_N@Z size=47
// RELOC: 0x11 DIR32 _g_W53_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TC_0075ab40 { void* m_vfptr; TC_0075ab40* ctor(bool b); }; }
w53_leaves::TC_0075ab40* __thiscall w53_leaves::TC_0075ab40::ctor(bool b) {
    m_vfptr = (void*)0x00bfdb90u;
    if (b & 1) { w53_leaves::TlsFree2<0x50>(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x0079a610 ?ctor@TC_0079a610@w53_leaves@@QAEPAU12@_N@Z size=47
// RELOC: 0x11 DIR32 _g_W53_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TC_0079a610 { void* m_vfptr; TC_0079a610* ctor(bool b); }; }
w53_leaves::TC_0079a610* __thiscall w53_leaves::TC_0079a610::ctor(bool b) {
    m_vfptr = (void*)0x00c0585cu;
    if (b & 1) { w53_leaves::TlsFree2<0x4>(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x007ede40 ?ctor@TC_007ede40@w53_leaves@@QAEPAU12@_N@Z size=47
// RELOC: 0x11 DIR32 _g_W53_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TC_007ede40 { void* m_vfptr; TC_007ede40* ctor(bool b); }; }
w53_leaves::TC_007ede40* __thiscall w53_leaves::TC_007ede40::ctor(bool b) {
    m_vfptr = (void*)0x00c0b3dcu;
    if (b & 1) { w53_leaves::TlsFree2<0x4>(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x008a28d0 ?ctor@TC_008a28d0@w53_leaves@@QAEPAU12@_N@Z size=47
// RELOC: 0x11 DIR32 _g_W53_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TC_008a28d0 { void* m_vfptr; TC_008a28d0* ctor(bool b); }; }
w53_leaves::TC_008a28d0* __thiscall w53_leaves::TC_008a28d0::ctor(bool b) {
    m_vfptr = (void*)0x00c12214u;
    if (b & 1) { w53_leaves::TlsFree2<0x4>(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x008ad030 ?ctor@TC_008ad030@w53_leaves@@QAEPAU12@_N@Z size=47
// RELOC: 0x11 DIR32 _g_W53_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TC_008ad030 { void* m_vfptr; TC_008ad030* ctor(bool b); }; }
w53_leaves::TC_008ad030* __thiscall w53_leaves::TC_008ad030::ctor(bool b) {
    m_vfptr = (void*)0x00c1251cu;
    if (b & 1) { w53_leaves::TlsFree2<0x4>(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x008ad0d0 ?ctor@TC_008ad0d0@w53_leaves@@QAEPAU12@_N@Z size=47
// RELOC: 0x11 DIR32 _g_W53_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TC_008ad0d0 { void* m_vfptr; TC_008ad0d0* ctor(bool b); }; }
w53_leaves::TC_008ad0d0* __thiscall w53_leaves::TC_008ad0d0::ctor(bool b) {
    m_vfptr = (void*)0x00c12214u;
    if (b & 1) { w53_leaves::TlsFree2<0x8>(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x00974430 ?ctor@TC_00974430@w53_leaves@@QAEPAU12@_N@Z size=47
// RELOC: 0x11 DIR32 _g_W53_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TC_00974430 { void* m_vfptr; TC_00974430* ctor(bool b); }; }
w53_leaves::TC_00974430* __thiscall w53_leaves::TC_00974430::ctor(bool b) {
    m_vfptr = (void*)0x00c1f674u;
    if (b & 1) { w53_leaves::TlsFree2<0x14>(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x004a6910 ?Tidy@TD_004a6910@w53_leaves@@QAEPAXE@Z size=45
// RELOC: 0xf DIR32 _g_W53_TlsIndex
// RELOC: 0x16 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TD_004a6910 { void* Tidy(u8 flag); }; }
void* __thiscall w53_leaves::TD_004a6910::Tidy(u8 flag) {
    void* p = (void*)this;
    if ((flag & 1) && p) {
        w53_leaves::ThreadHeap2* heap = (w53_leaves::ThreadHeap2*)::TlsGetValue(::g_W53_TlsIndex);
        heap->m_alloc->T2(p, 0x50);
    }
    return p;
}

// FUNCTION: SpinTires.exe 0x005bd880 ?Tidy@TD_005bd880@w53_leaves@@QAEPAXE@Z size=45
// RELOC: 0xf DIR32 _g_W53_TlsIndex
// RELOC: 0x16 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TD_005bd880 { void* Tidy(u8 flag); }; }
void* __thiscall w53_leaves::TD_005bd880::Tidy(u8 flag) {
    void* p = (void*)this;
    if ((flag & 1) && p) {
        w53_leaves::ThreadHeap2* heap = (w53_leaves::ThreadHeap2*)::TlsGetValue(::g_W53_TlsIndex);
        heap->m_alloc->T2(p, 0x3c);
    }
    return p;
}

// FUNCTION: SpinTires.exe 0x008f0280 ?Tidy@TD_008f0280@w53_leaves@@QAEPAXE@Z size=45
// RELOC: 0xf DIR32 _g_W53_TlsIndex
// RELOC: 0x16 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TD_008f0280 { void* Tidy(u8 flag); }; }
void* __thiscall w53_leaves::TD_008f0280::Tidy(u8 flag) {
    void* p = (void*)this;
    if ((flag & 1) && p) {
        w53_leaves::ThreadHeap2* heap = (w53_leaves::ThreadHeap2*)::TlsGetValue(::g_W53_TlsIndex);
        heap->m_alloc->T2(p, 0x4);
    }
    return p;
}

// FUNCTION: SpinTires.exe 0x008ff0b0 ?Tidy@TD_008ff0b0@w53_leaves@@QAEPAXE@Z size=45
// RELOC: 0xf DIR32 _g_W53_TlsIndex
// RELOC: 0x16 DIR32 __imp__TlsGetValue@4
namespace w53_leaves { struct TD_008ff0b0 { void* Tidy(u8 flag); }; }
void* __thiscall w53_leaves::TD_008ff0b0::Tidy(u8 flag) {
    void* p = (void*)this;
    if ((flag & 1) && p) {
        w53_leaves::ThreadHeap2* heap = (w53_leaves::ThreadHeap2*)::TlsGetValue(::g_W53_TlsIndex);
        heap->m_alloc->T2(p, 0x10);
    }
    return p;
}

// FUNCTION: SpinTires.exe 0x0044ec60 ?Destroy@TT_0044ec60@w53_leaves@@QAEPAXH@Z size=31
namespace w53_leaves { struct TT_0044ec60 { void* m0; void* Destroy(int flags); }; }
void* __thiscall w53_leaves::TT_0044ec60::Destroy(int flags) {
    m0 = (void*)0x00c05d50u;
    if (flags & 1) { operator delete(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x004e4ed0 ?Destroy@TT_004e4ed0@w53_leaves@@QAEPAXH@Z size=31
namespace w53_leaves { struct TT_004e4ed0 { void* m0; void* Destroy(int flags); }; }
void* __thiscall w53_leaves::TT_004e4ed0::Destroy(int flags) {
    m0 = (void*)0x00c52778u;
    if (flags & 1) { operator delete(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x004eb350 ?Destroy@TT_004eb350@w53_leaves@@QAEPAXH@Z size=31
namespace w53_leaves { struct TT_004eb350 { void* m0; void* Destroy(int flags); }; }
void* __thiscall w53_leaves::TT_004eb350::Destroy(int flags) {
    m0 = (void*)0x00c529ccu;
    if (flags & 1) { operator delete(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x005a8c20 ?Destroy@TT_005a8c20@w53_leaves@@QAEPAXH@Z size=31
namespace w53_leaves { struct TT_005a8c20 { void* m0; void* Destroy(int flags); }; }
void* __thiscall w53_leaves::TT_005a8c20::Destroy(int flags) {
    m0 = (void*)0x00bf023cu;
    if (flags & 1) { operator delete(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x0077a780 ?Destroy@TT_0077a780@w53_leaves@@QAEPAXH@Z size=31
namespace w53_leaves { struct TT_0077a780 { void* m0; void* Destroy(int flags); }; }
void* __thiscall w53_leaves::TT_0077a780::Destroy(int flags) {
    m0 = (void*)0x00c04f8cu;
    if (flags & 1) { operator delete(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x0077a7c0 ?Destroy@TT_0077a7c0@w53_leaves@@QAEPAXH@Z size=31
namespace w53_leaves { struct TT_0077a7c0 { void* m0; void* Destroy(int flags); }; }
void* __thiscall w53_leaves::TT_0077a7c0::Destroy(int flags) {
    m0 = (void*)0x00c04fa4u;
    if (flags & 1) { operator delete(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x00799e20 ?Destroy@TT_00799e20@w53_leaves@@QAEPAXH@Z size=31
namespace w53_leaves { struct TT_00799e20 { void* m0; void* Destroy(int flags); }; }
void* __thiscall w53_leaves::TT_00799e20::Destroy(int flags) {
    m0 = (void*)0x00c0586cu;
    if (flags & 1) { operator delete(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cced0 ?Destroy@TT_007cced0@w53_leaves@@QAEPAXH@Z size=31
namespace w53_leaves { struct TT_007cced0 { void* m0; void* Destroy(int flags); }; }
void* __thiscall w53_leaves::TT_007cced0::Destroy(int flags) {
    m0 = (void*)0x00c09decu;
    if (flags & 1) { operator delete(this); }
    return this;
}

// FUNCTION: SpinTires.exe 0x009739c0 ?Destroy@TT_009739c0@w53_leaves@@QAEPAXH@Z size=31
namespace w53_leaves { struct TT_009739c0 { void* m0; void* Destroy(int flags); }; }
void* __thiscall w53_leaves::TT_009739c0::Destroy(int flags) {
    m0 = (void*)0x00c1f674u;
    if (flags & 1) { operator delete(this); }
    return this;
}
