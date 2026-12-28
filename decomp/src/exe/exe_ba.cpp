#include "exe/exe_ba.h"

#include <math.h>

// ---------------------------------------------------------------------------
// LTCG custom-register blockers (NOT annotated; documented evidence only).
//
// 0x00a83300  65 B  predicate that reads its `this` from edx
//                  (`mov 0x50(%edx), %eax`) before any write. Both call sites
//                  (0x00a841d0, 0x00a84e70) pass the object in edx only
//                  (`mov esi, edx; call`), so no standard C++ calling
//                  convention expresses the signature in single-TU .obj mode.
//                  First differing instruction: movl 0x50(%edx), %eax.
// ---------------------------------------------------------------------------

namespace exe_ba {

// Out-of-line copy of the inlined helper (not annotated; the only annotated
// use is inlined into Holder::Count below).
int Vec48::Count() const {
    return (m_last - m_first) / 0x30;
}

// FUNCTION: SpinTires.exe 0x00a9d120 ?Count@Holder@exe_ba@@QBEHXZ size=63
int Holder::Count() const {
    Sub28* p = m_p20;
    if (p != 0) {
        return (p->m_last - p->m_first) / 0x1c;
    }
    return m_p28->m_vec.Count();
}

// FUNCTION: SpinTires.exe 0x00a9d180 ?Span18@Holder@exe_ba@@QBEMXZ size=39
float Holder::Span18() const {
    Ranges4* p = m_p24;
    if (p != 0) {
        float d = p->m_high1c - p->m_low18;
        return d;
    }
    float d = m_p2c->m_high1c - m_p2c->m_low18;
    return d;
}

// FUNCTION: SpinTires.exe 0x00a9d1b0 ?Span20@Holder@exe_ba@@QBEMXZ size=39
float Holder::Span20() const {
    Ranges4* p = m_p24;
    if (p != 0) {
        float d = p->m_high24 - p->m_low20;
        return d;
    }
    float d = m_p2c->m_high24 - m_p2c->m_low20;
    return d;
}

} // namespace exe_ba

// ---------------------------------------------------------------------------
// Free __stdcall helpers over exe_ba::Node.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00a9e9b0 _FUN_00a9e9b0@12 size=42
extern "C" void __stdcall FUN_00a9e9b0(exe_ba::Node** items, unsigned count, s16 base) {
    for (unsigned i = 0; i < count; ++i) {
        items[i]->m_tag = (s16)(i + base);
    }
}

// FUNCTION: SpinTires.exe 0x00a9e9e0 _FUN_00a9e9e0@12 size=49
extern "C" void __stdcall FUN_00a9e9e0(exe_ba::Node* src, s32* dst, s16 tag) {
    dst[0] = src->m_values[0];
    dst[1] = src->m_values[1];
    dst[2] = src->m_values[2];
    dst[3] = src->m_values[3];
    dst[4] = src->m_values[4];
    src->m_tag = tag;
}

// ---------------------------------------------------------------------------
// Small contexts in the 0x00a8..0x00a9 tail.
// ---------------------------------------------------------------------------

extern "C" u32 g_BA_00cced80;
extern "C" u32 g_BA_00ccedc0;
extern "C" u32 g_BA_00cceda0;
extern "C" u32 g_BA_00c53300;

// FUNCTION: SpinTires.exe 0x00a919e0 _FUN_00a919e0 size=6
// RELOC: 0x1 DIR32 g_BA_00cced80
extern "C" void* __cdecl FUN_00a919e0() {
    return &g_BA_00cced80;
}

// FUNCTION: SpinTires.exe 0x00a919f0 _FUN_00a919f0 size=6
// RELOC: 0x1 DIR32 g_BA_00ccedc0
extern "C" void* __cdecl FUN_00a919f0() {
    return &g_BA_00ccedc0;
}

// FUNCTION: SpinTires.exe 0x00a91a00 _FUN_00a91a00 size=6
// RELOC: 0x1 DIR32 g_BA_00cceda0
extern "C" void* __cdecl FUN_00a91a00() {
    return &g_BA_00cceda0;
}

// FUNCTION: SpinTires.exe 0x00a9d110 _FUN_00a9d110@8 size=5
extern "C" bool __stdcall FUN_00a9d110(int, int) {
    return true;
}

namespace exe_ba {

// FUNCTION: SpinTires.exe 0x00a90f30 ?SetVtable@Ctx0f30@exe_ba@@QAEXXZ size=7
// RELOC: 0x2 DIR32 g_BA_00c53300
void Ctx0f30::SetVtable() {
    m_vtbl = &g_BA_00c53300;
}

// FUNCTION: SpinTires.exe 0x00a84070 ?Ensure@Obj4070@exe_ba@@QAEXXZ size=14
// RELOC: 0x9 REL32 ?Init@Obj4070@exe_ba@@QAEXH@Z
void Obj4070::Ensure() {
    if (m_04 == 0) {
        Init(0);
    }
}

} // namespace exe_ba

// ---------------------------------------------------------------------------
// CRT wrappers and process helpers.
// ---------------------------------------------------------------------------

extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned code);
extern "C" __declspec(dllimport) unsigned __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) unsigned __stdcall LeaveCriticalSection(void* cs);

// FUNCTION: SpinTires.exe 0x00a919d0 _FUN_00a919d0@0 size=9
extern "C" void __stdcall FUN_00a919d0() {
    ExitProcess((unsigned)-1);
}

// FUNCTION: SpinTires.exe 0x00a92060 _FUN_00a92060@4 size=27
// RELOC: 0x9 DIR32 _g_BA_00cceda0
// RELOC: 0x11 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x17 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00a92060(bool enter) {
    if (enter) {
        EnterCriticalSection(&g_BA_00cceda0);
    } else {
        LeaveCriticalSection(&g_BA_00cceda0);
    }
}

// Residue (register/schedule, 84.5%): the two limit constants are materialized
// into eax/edx up front and the first pair is stored through ecx/edi scratch;
// the base stores the first constant directly and materializes the second
// later. First differing instruction: target `mov edx,0x80000001` vs base
// `mov [esi+0x10],eax`.
// FUNCTION: SpinTires.exe 0x00a9b030 ?Reset@Ctxb030@exe_ba@@QAEXXZ size=55
void exe_ba::Ctxb030::Reset() {
    VB* p = m_08;
    if (p != 0) {
        p->V2();
        m_08 = 0;
    }
    struct Limits { s32 m_a; s32 m_b; s32 m_c; s32 m_d; };
    Limits lim = { 0x7fffffff, 0x80000001, 0x7fffffff, 0x80000001 };
    *(Limits*)&m_10 = lim;
}

// FUNCTION: SpinTires.exe 0x00a857e0 ?Sqrt_57e0@@YAMM@Z size=29
// RELOC: 0xd REL32 __CIsqrt
float __cdecl Sqrt_57e0(float x) {
    __declspec(align(8)) double d = (double)x;
    return (float)sqrt(d);
}

// ---------------------------------------------------------------------------
// Float wrap-around clamp.
// ---------------------------------------------------------------------------

extern "C" const double g_BA_00c56dd8;  // upper limit
extern "C" const double g_BA_00c56dc0;  // span
extern "C" const double g_BA_00c56dd0;  // lower limit

namespace exe_ba {

// Residue (register/schedule, 81.9%): the three limits are locals so x87 keeps
// them live, but MSVC hoists all three loads to the top of the clamp block
// while the target loads each at first use and keeps span on the x87 stack
// across all four branches. First differing instruction: target
// `fld qword ptr [_g_BA_00c56dd8]` at first compare vs base loading
// `_g_BA_00c56dd0`/`_g_BA_00c56dc0`/`_g_BA_00c56dd8` together before it.
// FUNCTION: SpinTires.exe 0x00a8d620 ?Update@Vec2@exe_ba@@QAEXMM@Z size=138
// RELOC: 0x24 DIR32 _g_BA_00c56dd8
// RELOC: 0x2e DIR32 _g_BA_00c56dc0
// RELOC: 0x45 DIR32 _g_BA_00c56dd0
void Vec2::Update(float dx, float dy) {
    m_x += dx;
    m_y += dy;
    double lower = g_BA_00c56dd0;
    double upper = g_BA_00c56dd8;
    double span = g_BA_00c56dc0;
    if (upper < m_x) { m_x = m_x - span; }
    if (lower > m_x) { m_x = m_x + span; }
    if (upper < m_y) { m_y = m_y - span; }
    if (lower > m_y) { m_y = m_y + span; }
}

} // namespace exe_ba

// ---------------------------------------------------------------------------
// Empty virtual stubs and ICF-duplicated CRT wrappers (each pair is one
// source function compiled twice at different addresses).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00a888b0 _FUN_00a888b0 size=1
extern "C" void __cdecl FUN_00a888b0() {}

// FUNCTION: SpinTires.exe 0x00a889e0 _FUN_00a889e0 size=1
extern "C" void __cdecl FUN_00a889e0() {}

// FUNCTION: SpinTires.exe 0x00a8a0e0 _FUN_00a8a0e0 size=1
extern "C" void __cdecl FUN_00a8a0e0() {}

// FUNCTION: SpinTires.exe 0x00a95d10 ?Sqrt_5d10@@YAMM@Z size=29
// RELOC: 0xd REL32 __CIsqrt
float __cdecl Sqrt_5d10(float x) {
    __declspec(align(8)) double d = (double)x;
    return (float)sqrt(d);
}

// FUNCTION: SpinTires.exe 0x00a85bf0 ?InvSqrt_5bf0@@YAMM@Z size=41
// RELOC: 0xd REL32 __CIsqrt
float __cdecl InvSqrt_5bf0(float x) {
    __declspec(align(8)) double d = (double)x;
    float s = sqrt(d);
    return 1.0f / s;
}

// FUNCTION: SpinTires.exe 0x00a95d30 ?InvSqrt_5d30@@YAMM@Z size=41
// RELOC: 0xd REL32 __CIsqrt
float __cdecl InvSqrt_5d30(float x) {
    __declspec(align(8)) double d = (double)x;
    float s = sqrt(d);
    return 1.0f / s;
}

// ---------------------------------------------------------------------------
// Global object cleanup: for each global pointer, call its virtual slot 2 and
// null it.
// ---------------------------------------------------------------------------

extern "C" exe_ba::GObj* g_BA_00ccc56c;
extern "C" exe_ba::GObj* g_BA_00ccc5f0;
extern "C" exe_ba::GObj* g_BA_00ccc5f4;
extern "C" exe_ba::GObj* g_BA_00ccc5f8;
extern "C" exe_ba::GObj* g_BA_00ccc5fc;
extern "C" exe_ba::GObj* g_BA_00ccc600;
extern "C" exe_ba::GObj* g_BA_00ccc604;
extern "C" exe_ba::GObj* g_BA_00ccc608;
extern "C" exe_ba::GObj* g_BA_00ccc60c;

// FUNCTION: SpinTires.exe 0x00a8d6b0 _FUN_00a8d6b0 size=212
// RELOC: 0x1 DIR32 _g_BA_00ccc56c
// RELOC: 0x16 DIR32 _g_BA_00ccc56c
// RELOC: 0x1b DIR32 _g_BA_00ccc5f0
// RELOC: 0x2d DIR32 _g_BA_00ccc5f0
// RELOC: 0x32 DIR32 _g_BA_00ccc5f4
// RELOC: 0x44 DIR32 _g_BA_00ccc5f4
// RELOC: 0x49 DIR32 _g_BA_00ccc5f8
// RELOC: 0x5b DIR32 _g_BA_00ccc5f8
// RELOC: 0x60 DIR32 _g_BA_00ccc5fc
// RELOC: 0x72 DIR32 _g_BA_00ccc5fc
// RELOC: 0x77 DIR32 _g_BA_00ccc600
// RELOC: 0x89 DIR32 _g_BA_00ccc600
// RELOC: 0x8e DIR32 _g_BA_00ccc604
// RELOC: 0xa0 DIR32 _g_BA_00ccc604
// RELOC: 0xa5 DIR32 _g_BA_00ccc608
// RELOC: 0xb7 DIR32 _g_BA_00ccc608
// RELOC: 0xbc DIR32 _g_BA_00ccc60c
// RELOC: 0xce DIR32 _g_BA_00ccc60c
extern "C" void __cdecl FUN_00a8d6b0() {
    if (g_BA_00ccc56c != 0) {
        g_BA_00ccc56c->V2();
        g_BA_00ccc56c = 0;
    }
    if (g_BA_00ccc5f0 != 0) {
        g_BA_00ccc5f0->V2();
        g_BA_00ccc5f0 = 0;
    }
    if (g_BA_00ccc5f4 != 0) {
        g_BA_00ccc5f4->V2();
        g_BA_00ccc5f4 = 0;
    }
    if (g_BA_00ccc5f8 != 0) {
        g_BA_00ccc5f8->V2();
        g_BA_00ccc5f8 = 0;
    }
    if (g_BA_00ccc5fc != 0) {
        g_BA_00ccc5fc->V2();
        g_BA_00ccc5fc = 0;
    }
    if (g_BA_00ccc600 != 0) {
        g_BA_00ccc600->V2();
        g_BA_00ccc600 = 0;
    }
    if (g_BA_00ccc604 != 0) {
        g_BA_00ccc604->V2();
        g_BA_00ccc604 = 0;
    }
    if (g_BA_00ccc608 != 0) {
        g_BA_00ccc608->V2();
        g_BA_00ccc608 = 0;
    }
    if (g_BA_00ccc60c != 0) {
        g_BA_00ccc60c->V2();
        g_BA_00ccc60c = 0;
    }
}

// ---------------------------------------------------------------------------
// Interface registration: for each object slot, call the interface's
// registration entry (vtable +0x158) with a name string and the slot address,
// storing the result in the shared status global.
// ---------------------------------------------------------------------------

extern "C" exe_ba::Iface* g_BA_00ccc55c;
extern "C" s32 g_BA_00cadc48;
extern "C" exe_ba::GObj* g_BA_00ccc56c;
extern "C" exe_ba::GObj* g_BA_00ccc5f0;
extern "C" exe_ba::GObj* g_BA_00ccc5f4;
extern "C" exe_ba::GObj* g_BA_00ccc5f8;
extern "C" exe_ba::GObj* g_BA_00ccc5fc;
extern "C" exe_ba::GObj* g_BA_00ccc600;
extern "C" exe_ba::GObj* g_BA_00ccc604;
extern "C" exe_ba::GObj* g_BA_00ccc608;
extern "C" exe_ba::GObj* g_BA_00ccc60c;
extern "C" char g_BA_c32c04[];
extern "C" char g_BA_c32c14[];
extern "C" char g_BA_c32c2c[];
extern "C" char g_BA_c32c44[];
extern "C" char g_BA_c32c54[];
extern "C" char g_BA_c32c6c[];
extern "C" char g_BA_cb5d58[];
extern "C" char g_BA_cb5d88[];
extern "C" char g_BA_cb5dc0[];

// FUNCTION: SpinTires.exe 0x00a8d790 _FUN_00a8d790 size=280
// RELOC: 0x1 DIR32 _g_BA_00ccc55c
// RELOC: 0x1 DIR32 _g_BA_00ccc55c
// RELOC: 0xe DIR32 _g_BA_00ccc56c
// RELOC: 0x13 DIR32 _g_BA_c32c04
// RELOC: 0x1b DIR32 _g_BA_00cadc48
// RELOC: 0x20 DIR32 _g_BA_00ccc55c
// RELOC: 0x2d DIR32 _g_BA_00ccc5f0
// RELOC: 0x32 DIR32 _g_BA_c32c14
// RELOC: 0x3a DIR32 _g_BA_00cadc48
// RELOC: 0x3f DIR32 _g_BA_00ccc55c
// RELOC: 0x4c DIR32 _g_BA_00ccc5f4
// RELOC: 0x51 DIR32 _g_BA_c32c2c
// RELOC: 0x59 DIR32 _g_BA_00cadc48
// RELOC: 0x5e DIR32 _g_BA_00ccc55c
// RELOC: 0x6b DIR32 _g_BA_00ccc5f8
// RELOC: 0x70 DIR32 _g_BA_c32c44
// RELOC: 0x78 DIR32 _g_BA_00cadc48
// RELOC: 0x7d DIR32 _g_BA_00ccc55c
// RELOC: 0x8a DIR32 _g_BA_00ccc5fc
// RELOC: 0x8f DIR32 _g_BA_c32c54
// RELOC: 0x97 DIR32 _g_BA_00cadc48
// RELOC: 0x9c DIR32 _g_BA_00ccc55c
// RELOC: 0xa9 DIR32 _g_BA_00ccc600
// RELOC: 0xae DIR32 _g_BA_c32c6c
// RELOC: 0xb6 DIR32 _g_BA_00cadc48
// RELOC: 0xbb DIR32 _g_BA_00ccc55c
// RELOC: 0xc8 DIR32 _g_BA_00ccc604
// RELOC: 0xcd DIR32 _g_BA_cb5d58
// RELOC: 0xd5 DIR32 _g_BA_00cadc48
// RELOC: 0xda DIR32 _g_BA_00ccc55c
// RELOC: 0xe7 DIR32 _g_BA_00ccc608
// RELOC: 0xec DIR32 _g_BA_cb5d88
// RELOC: 0xf4 DIR32 _g_BA_00cadc48
// RELOC: 0xf9 DIR32 _g_BA_00ccc55c
// RELOC: 0x106 DIR32 _g_BA_00ccc60c
// RELOC: 0x10b DIR32 _g_BA_cb5dc0
// RELOC: 0x113 DIR32 _g_BA_00cadc48
extern "C" void __cdecl FUN_00a8d790() {
    g_BA_00cadc48 = g_BA_00ccc55c->m_vtbl->m_reg(g_BA_00ccc55c, g_BA_c32c04, (void**)&g_BA_00ccc56c);
    g_BA_00cadc48 = g_BA_00ccc55c->m_vtbl->m_reg(g_BA_00ccc55c, g_BA_c32c14, (void**)&g_BA_00ccc5f0);
    g_BA_00cadc48 = g_BA_00ccc55c->m_vtbl->m_reg(g_BA_00ccc55c, g_BA_c32c2c, (void**)&g_BA_00ccc5f4);
    g_BA_00cadc48 = g_BA_00ccc55c->m_vtbl->m_reg(g_BA_00ccc55c, g_BA_c32c44, (void**)&g_BA_00ccc5f8);
    g_BA_00cadc48 = g_BA_00ccc55c->m_vtbl->m_reg(g_BA_00ccc55c, g_BA_c32c54, (void**)&g_BA_00ccc5fc);
    g_BA_00cadc48 = g_BA_00ccc55c->m_vtbl->m_reg(g_BA_00ccc55c, g_BA_c32c6c, (void**)&g_BA_00ccc600);
    g_BA_00cadc48 = g_BA_00ccc55c->m_vtbl->m_reg(g_BA_00ccc55c, g_BA_cb5d58, (void**)&g_BA_00ccc604);
    g_BA_00cadc48 = g_BA_00ccc55c->m_vtbl->m_reg(g_BA_00ccc55c, g_BA_cb5d88, (void**)&g_BA_00ccc608);
    g_BA_00cadc48 = g_BA_00ccc55c->m_vtbl->m_reg(g_BA_00ccc55c, g_BA_cb5dc0, (void**)&g_BA_00ccc60c);
}

// ---------------------------------------------------------------------------
// Interface setup: register a handful of named ranges, then configure 16
// entries with three settings each.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00a90de0 _FUN_00a90de0 size=198
// RELOC: 0x1 DIR32 _g_BA_00ccc55c
// RELOC: 0x19 DIR32 _g_BA_00cadc48
// RELOC: 0x1e DIR32 _g_BA_00ccc55c
// RELOC: 0x32 DIR32 _g_BA_00cadc48
// RELOC: 0x37 DIR32 _g_BA_00ccc55c
// RELOC: 0x4b DIR32 _g_BA_00cadc48
// RELOC: 0x50 DIR32 _g_BA_00ccc55c
// RELOC: 0x64 DIR32 _g_BA_00cadc48
// RELOC: 0x71 DIR32 _g_BA_00ccc55c
// RELOC: 0x88 DIR32 _g_BA_00cadc48
// RELOC: 0x8d DIR32 _g_BA_00ccc55c
// RELOC: 0xa2 DIR32 _g_BA_00cadc48
// RELOC: 0xa7 DIR32 _g_BA_00ccc55c
// RELOC: 0xbb DIR32 _g_BA_00cadc48
extern "C" void __cdecl FUN_00a90de0() {
    g_BA_00cadc48 = g_BA_00ccc55c->m_vtbl->m_57(g_BA_00ccc55c, 0x89, 0);
    g_BA_00cadc48 = g_BA_00ccc55c->m_vtbl->m_57(g_BA_00ccc55c, 0x10, 0);
    g_BA_00cadc48 = g_BA_00ccc55c->m_vtbl->m_57(g_BA_00ccc55c, 0x13, 5);
    g_BA_00cadc48 = g_BA_00ccc55c->m_vtbl->m_57(g_BA_00ccc55c, 0x14, 6);
    for (unsigned i = 0; i < 0x10; ++i) {
        g_BA_00cadc48 = g_BA_00ccc55c->m_vtbl->m_69(g_BA_00ccc55c, i, 6, 2);
        g_BA_00cadc48 = g_BA_00ccc55c->m_vtbl->m_69(g_BA_00ccc55c, i, 5, 2);
        g_BA_00cadc48 = g_BA_00ccc55c->m_vtbl->m_69(g_BA_00ccc55c, i, 7, 2);
    }
}

// ---------------------------------------------------------------------------
// 0x00a85790 (77 B): startup/teardown sequence: nine void initializers, a
// guarded stdcall diagnostic call, one finalizer and a tail jump.
// ---------------------------------------------------------------------------

extern "C" u32 g_BA_00cc615c;      // SpinTires.exe 0x00cc615c
extern "C" char g_BA_007c96c0[];   // SpinTires.exe 0x007c96c0

extern "C" void __cdecl FUN_006c4fd0();
extern "C" void __cdecl FUN_0076c3e0();
extern "C" void __cdecl FUN_00770eb0();
extern "C" void __cdecl FUN_00778620();
extern "C" void __cdecl FUN_0077a920();
extern "C" void __cdecl FUN_007c15a0();
extern "C" void __cdecl FUN_006c7240();
extern "C" void __cdecl FUN_006c7d50();
extern "C" void __cdecl FUN_006c8f30();
extern "C" void __stdcall FUN_007c27f0(const char*, int);
extern "C" void __cdecl FUN_006d2d50();
extern "C" void __cdecl FUN_0065f6b0();

// FUNCTION: SpinTires.exe 0x00a85790 _FUN_00a85790 size=77
// RELOC: 0x1 REL32 _FUN_006c4fd0
// RELOC: 0x6 REL32 _FUN_0076c3e0
// RELOC: 0xb REL32 _FUN_00770eb0
// RELOC: 0x10 REL32 _FUN_00778620
// RELOC: 0x15 REL32 _FUN_0077a920
// RELOC: 0x1a REL32 _FUN_007c15a0
// RELOC: 0x1f REL32 _FUN_006c7240
// RELOC: 0x24 REL32 _FUN_006c7d50
// RELOC: 0x29 REL32 _FUN_006c8f30
// RELOC: 0x2f DIR32 _g_BA_00cc615c
// RELOC: 0x3a DIR32 _g_BA_007c96c0
// RELOC: 0x3f REL32 _FUN_007c27f0@8
// RELOC: 0x44 REL32 _FUN_006d2d50
// RELOC: 0x49 REL32 _FUN_0065f6b0
extern "C" void __cdecl FUN_00a85790() {
    FUN_006c4fd0();
    FUN_0076c3e0();
    FUN_00770eb0();
    FUN_00778620();
    FUN_0077a920();
    FUN_007c15a0();
    FUN_006c7240();
    FUN_006c7d50();
    FUN_006c8f30();
    if (g_BA_00cc615c != 0) {
        FUN_007c27f0(g_BA_007c96c0, 0x11);
    }
    FUN_006d2d50();
    FUN_0065f6b0();
}


// ---------------------------------------------------------------------------
// 0x00a9afb0 (61 B) - register/schedule residue (documented, not forced):
//   guarded virtual creation through g_BA_00ccc55c slot +0x5c. Target keeps
//   `this+8` in EDX (loaded from 0xc(%esp)) and loads the factory after the
//   `imull`; cl.exe keeps `this+8` in ESI and hoists the global load. First
//   differing instruction at offset 0x04: target `leal 0x8(%ecx),%edx` vs
//   base `pushl %esi`.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// LTCG custom-register blockers (NOT annotated; documented evidence only).
// Every entry reads an argument register before its first write, which no
// standard C++ calling convention can express in single-TU .obj mode:
//   0x00a83300  65 B  this in edx (`mov 0x50(%edx),%eax`); both call sites
//                     (0x00a841d0, 0x00a84e70) set only edx before `call`.
//   0x00a85660   4 B  `mov 0x18(%eax),%eax` - this in eax.
//   0x00a91040   3 B  `mov (%eax),%eax` - this in eax.
//   0x00a90f40  14 B  `movl $0xc53300,(%eax)` - this in eax.
//   0x00a9d160  11 B  `push %esi; mov 0x28(%eax),%esi` - this in eax.
//   0x00a9d170  11 B  `push %esi; mov 0x20(%eax),%esi` - this in eax.
//   0x00a85670  11 B  `push %eax; call [__imp___time64]` - argument in eax.
//   0x00a9b020  11 B  same shape as 0x00a85670 (ICF twin).
//   0x00a919b0  21 B  `cmp $0x20,%al` - char argument in al.
//   0x00a91950  93 B  `mov %edi,%ecx` - this in edi.
//   0x00a91ac0  62 B  ecx=this, edx=key pointer, edi=out pointer.
//   0x00a92080  51 B  forwards edx to 0x00a91ac0 unchanged.
//   0x00a8ab10 103 B  callees take arguments in eax (`push %eax` before call).
//   0x00a9d670  23 B  callee takes eax/ecx (`push %eax ... push %ecx`).
//   0x00a83790  39 B  callee takes its argument in eax (`mov $0xfffe,%eax`).
// ---------------------------------------------------------------------------
