#include "exe/exe_bh.h"

#include <math.h>
#include <string.h>
#include <string>
#include <windows.h>

// ---------------------------------------------------------------------------
// Opaque globals addressed by the tiny getters 0x00b79850 / 0x00b6ac30.
// The exe has no .reloc section, so each reference is pinned explicitly.
// ---------------------------------------------------------------------------
extern "C" u32 g_BH_CCD63C;  // SpinTires.exe 0x00ccd63c
extern "C" u32 g_BH_CCDDAC;  // SpinTires.exe 0x00ccddac
extern "C" float g_BH_CCC454;   // SpinTires.exe 0x00ccc454
extern "C" double g_BH_C57000;  // SpinTires.exe 0x00c57000
extern "C" const char g_BH_C4DF88[];  // SpinTires.exe 0x00c4df88: "\r\n"
extern "C" exe_bh::Node54* g_BH_CCC458;  // SpinTires.exe 0x00ccc458

// ---------------------------------------------------------------------------
// Singleton accessors implemented elsewhere in the exe: each returns the
// address of a global pointer slot.
// ---------------------------------------------------------------------------
extern "C" exe_bh::Node54** __cdecl FUN_00414690();   // SpinTires.exe 0x00414690
extern "C" exe_bh::Node154** __cdecl FUN_004136d0();  // SpinTires.exe 0x004136d0

// FUNCTION: SpinTires.exe 0x00b79850 _FUN_00b79850 size=6
// RELOC: 0x1 DIR32 _g_BH_CCD63C
extern "C" u32* __cdecl FUN_00b79850() {
    return &g_BH_CCD63C;
}

// FUNCTION: SpinTires.exe 0x00b6ac30 _FUN_00b6ac30 size=6
// RELOC: 0x1 DIR32 _g_BH_CCDDAC
extern "C" u32* __cdecl FUN_00b6ac30() {
    return &g_BH_CCDDAC;
}

// FUNCTION: SpinTires.exe 0x00b79950 @FUN_00b79950@4 size=20
extern "C" int __fastcall FUN_00b79950(unsigned int size) {
    int hr = 0;
    if (size == 0 || size > 0x7fffffff) {
        hr = 0x80070057;
    }
    return hr;
}

// FUNCTION: SpinTires.exe 0x00b79710 _FUN_00b79710 size=30
extern "C" bool __cdecl FUN_00b79710(const float* a, const float* b) {
    return *a > *b;
}

// FUNCTION: SpinTires.exe 0x00b79900 @FUN_00b79900@8 size=35
extern "C" int __fastcall FUN_00b79900(const wchar_t* p, unsigned int count) {
    int hr = 0;
    while (count != 0 && *p != 0) {
        ++p;
        --count;
    }
    if (count == 0) {
        hr = 0x80070057;
    }
    return hr;
}

// FUNCTION: SpinTires.exe 0x00b79930 _FUN_00b79930 size=29
// RELOC: 0xd REL32 __CIsqrt
extern "C" float __cdecl FUN_00b79930(float x) {
    __declspec(align(8)) double d = (double)x;
    return (float)sqrt(d);
}

// Residue: target `cmp dword ptr [eax], 0x0` vs base `mov eax, [eax]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b6ad70 _FUN_00b6ad70@8 size=24
// RELOC: 0x1 REL32 _FUN_00414690
extern "C" bool __stdcall FUN_00b6ad70(void* a, void* b) {
    if (exe_bh::Node54* p = *FUN_00414690()) {
        p->m_field54 = 0;
    }
    return false;
}

// Residue: target `cmp dword ptr [eax], 0x0` vs base `mov eax, [eax]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b796f0 _FUN_00b796f0@8 size=27
// RELOC: 0x1 REL32 _FUN_004136d0
extern "C" bool __stdcall FUN_00b796f0(void* a, void* b) {
    exe_bh::Node154** pp = FUN_004136d0();
    if (*pp != 0) {
        (*pp)->m_field154 = 0;
    }
    return false;
}

// Residue: target `mov ebx, [esp+0xc]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b6ac40 @FUN_00b6ac40@20 size=85
// Same wide bounded copy as the WideCopier template in unit exe/exe_be
// (0x00b1ec90 is an /OPT:ICF byte-identical twin of this VA). NEAR MISS:
// target hoists the src/max loads into the prologue, this build sinks them
// below the first `test ecx, ecx` (same residue documented at 0x00af3880 in
// unit exe/exe_bd).
extern "C" int __fastcall FUN_00b6ac40(unsigned int count, wchar_t* dst,
                                       unsigned int* out,
                                       const wchar_t* src, unsigned int max) {
    int hr = 0;
    unsigned int copied = 0;
    while (count && max && *src != 0) {
        *dst++ = *src++;
        --count;
        --max;
        ++copied;
    }
    if (count == 0) {
        --dst;
        --copied;
        hr = 0x8007007a;
    }
    *dst = 0;
    if (out) {
        *out = copied;
    }
    return hr;
}

// Residue: target `mov ebx, [esp+0x8]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b798a0 @FUN_00b798a0@12 size=85
extern "C" int __fastcall FUN_00b798a0(unsigned int count, wchar_t* dst,
                                       const wchar_t* src) {
    int hr = 0;
    unsigned int max = 0x7ffffffe;
    while (count && max && *src != 0) {
        *dst++ = *src++;
        --count;
        --max;
    }
    if (count == 0) {
        --dst;
        hr = 0x8007007a;
    }
    *dst = 0;
    return hr;
}

// FUNCTION: SpinTires.exe 0x00b6ad20 _FUN_00b6ad20@4 size=72
// RELOC: 0x2 DIR32 _g_BH_CCC454
// RELOC: 0xc DIR32 _g_BH_C57000
// RELOC: 0x36 DIR32 _g_BH_CCC454
// RELOC: 0x41 DIR32 _g_BH_CCC454
extern "C" void __stdcall FUN_00b6ad20(int n) {
    float r = (float)(g_BH_CCC454 - (double)n * g_BH_C57000);
    if (r < 0.0f) {
        g_BH_CCC454 = 0.0f;
    } else if (r > 1.0f) {
        g_BH_CCC454 = 1.0f;
    } else {
        g_BH_CCC454 = r;
    }
}

// Appends the tail of a '|'-separated path (or the whole string when there is
// no '|') plus a CRLF to a std::string. Two stack arguments, callee-clean.
// FUNCTION: SpinTires.exe 0x00b79860 _FUN_00b79860@8 size=56
// RELOC: 0x28 DIR32 _g_BH_C4DF88
extern "C" void __stdcall FUN_00b79860(const char* s, std::string* out) {
    const char* p = strchr(s, '|');
    if (p != 0) {
        ++p;
    } else {
        p = s;
    }
    *out += p;
    *out += g_BH_C4DF88;
}

// ---------------------------------------------------------------------------
// 0x00b7b9f0: dispatch to one of two update helpers once the global count
// drops to zero.
// ---------------------------------------------------------------------------
extern "C" exe_bh::State** __cdecl FUN_0043e730();  // SpinTires.exe 0x0043e730
extern "C" void** __cdecl FUN_00402c30();           // SpinTires.exe 0x00402c30

// Residue: target `mov ecx, [esp+0x18]` vs base `mov eax, [esp+0x18]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b7b9f0 _FUN_00b7b9f0@36 size=61
// RELOC: 0x1 REL32 _FUN_0043e730
// RELOC: 0xe REL32 _FUN_00414690
// RELOC: 0x1d REL32 _FUN_00b6ad20@4
// RELOC: 0x25 REL32 _FUN_00402c30
// RELOC: 0x36 REL32 ?Update@Obj16@exe_bh@@QAEXH@Z
extern "C" void __stdcall FUN_00b7b9f0(int a1, int a2, int a3, int a4, int a5,
                                       int arg6, int a7, int a8, int a9) {
    exe_bh::State* s = *FUN_0043e730();
    if (s->m_38 > 0) {
        return;
    }
    if (*FUN_00414690() != 0) {
        FUN_00b6ad20(arg6);
        return;
    }
    exe_bh::Obj16** pp = (exe_bh::Obj16**)FUN_00402c30();
    if (*pp != 0) {
        (*pp)->Update(arg6);
    }
}

// ---------------------------------------------------------------------------
// 0x00b7ece0: scale a 4-float vector by a scalar and forward it.
// ---------------------------------------------------------------------------
extern "C" void __fastcall FUN_0040be70(exe_bh::BHV* self, const float* v);  // SpinTires.exe 0x0040be70

// Residue: target `mov eax, [ebp+0x10]` vs base `mov edx, [ecx+0x48]` (register/schedule).
// The x87 stream already agrees exactly (s loaded once, reloaded, duplicated;
// fmulp/fxch/fstp order identical); only the placement of the integer movs
// differs. ~30 variants (declaration order, aggregate vs member copy, memcpy,
// pointer view, 4-way loop, operand order, compound assignment, call-argument
// spelling) leave the best at 75.7%.
// FUNCTION: SpinTires.exe 0x00b7ece0 _FUN_00b7ece0@12 size=112
// RELOC: 0x66 REL32 @FUN_0040be70@8
extern "C" void __stdcall FUN_00b7ece0(int unused, exe_bh::BHV** objPtr, const float* scale) {
    float s = *scale;
    exe_bh::BHV* o = *objPtr;
    __declspec(align(8)) exe_bh::BHVec4 v;
    v = o->m_vec;
    v.x = v.x * s;
    v.y = v.y * s;
    v.z = v.z * s;
    v.w = v.w * s;
    FUN_0040be70(o, &v.x);
}

// ---------------------------------------------------------------------------
// 0x00b74dc0: clear the singleton's +0x54 field, then tear down the global
// object at 0x00ccc458 when the caller asks for mode 1.
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_00b741f0(void* p, int mode);  // SpinTires.exe 0x00b741f0

// Residue: target `<nop>` vs base `mov eax, [eax]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b74dc0 _FUN_00b74dc0@8 size=56
// RELOC: 0x2 REL32 _FUN_00414690
// RELOC: 0x12 DIR32 _g_BH_CCC458
// RELOC: 0x25 REL32 _FUN_00b741f0
// RELOC: 0x2e DIR32 _g_BH_CCC458
extern "C" bool __stdcall FUN_00b74dc0(int mode, void* a) {
    exe_bh::Node54** pp = FUN_00414690();
    if (*pp != 0) {
        (*pp)->m_field54 = 0;
        if (g_BH_CCC458 != 0 && mode == 1) {
            FUN_00b741f0(g_BH_CCC458, 1);
        }
    }
    g_BH_CCC458 = 0;
    return false;
}

// ---------------------------------------------------------------------------
// 0x00b7ee50: reset the singleton field and tear down the global handle.
// ---------------------------------------------------------------------------
extern "C" u32 g_BH_CB36E4;  // SpinTires.exe 0x00cb36e4
extern "C" u32 g_BH_CB36E8;  // SpinTires.exe 0x00cb36e8
extern "C" u32 g_BH_CCC444;  // SpinTires.exe 0x00ccc444
extern "C" void __stdcall FUN_00b3bc20(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h);

// Residue: target `cmp dword ptr [eax], 0x0` vs base `mov eax, [eax]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b7ee50 _FUN_00b7ee50@8 size=99
// RELOC: 0x1 REL32 _FUN_004136d0
// RELOC: 0x17 DIR32 _g_BH_CB36E4
// RELOC: 0x3c REL32 _FUN_00b3bc20@32
// RELOC: 0x42 DIR32 _g_BH_CB36E4
// RELOC: 0x4c DIR32 _g_BH_CB36E8
// RELOC: 0x56 DIR32 _g_BH_CCC444
extern "C" bool __stdcall FUN_00b7ee50(int a, int b) {
    exe_bh::Node154** pp = FUN_004136d0();
    if (*pp == 0) {
        return false;
    }
    (*pp)->m_field158 = 0;
    u32 h = g_BH_CB36E4;
    if (h == 0xffffffff) {
        return false;
    }
    FUN_00b3bc20(h, 0xffff, 0, 0, 0, 0xffff, 0xffff, 0xffff);
    g_BH_CB36E4 = 0xffffffff;
    g_BH_CB36E8 = 0xffff;
    g_BH_CCC444 = 0;
    return false;
}

// ---------------------------------------------------------------------------
// 0x00b7ede0: reset another singleton field, then release the global input
// context (handle, a 64-byte copied block and a std::string).
// ---------------------------------------------------------------------------
extern "C" u32 g_BH_CB36DC;  // SpinTires.exe 0x00cb36dc
extern "C" u16 g_BH_CB36E0;  // SpinTires.exe 0x00cb36e0
extern "C" exe_bh::Block64 g_BH_CB38B0;  // SpinTires.exe 0x00cb38b0
extern "C" exe_bh::Block64 g_BH_CCD520;  // SpinTires.exe 0x00ccd520
extern "C" std::string g_BH_CCD560;      // SpinTires.exe 0x00ccd560
extern "C" void __stdcall FUN_00b3bb10(u32 a, u32 b, u32 c, u32 d);

// Residue: target `push esi` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b7ede0 _FUN_00b7ede0@8 size=106
// RELOC: 0x3 REL32 _FUN_004136d0
// RELOC: 0x19 DIR32 _g_BH_CB36DC
// RELOC: 0x2d REL32 _FUN_00b3bb10@16
// RELOC: 0x39 DIR32 _g_BH_CB36E0
// RELOC: 0x43 DIR32 _g_BH_CB38B0
// RELOC: 0x48 DIR32 _g_BH_CCD520
// RELOC: 0x4f DIR32 _g_BH_CCD560
// RELOC: 0x55 DIR32 _g_BH_CB36DC
extern "C" bool __stdcall FUN_00b7ede0(int a, int b) {
    exe_bh::Node154** pp = FUN_004136d0();
    if (*pp == 0) {
        return false;
    }
    (*pp)->m_field168 = 0;
    u32 h = g_BH_CB36DC;
    if (h == 0xffffffff) {
        return false;
    }
    FUN_00b3bb10(h, 0xffff, 0, 0);
    g_BH_CB36E0 = 0xffff;
    g_BH_CCD520 = g_BH_CB38B0;
    g_BH_CB36DC = 0xffffffff;
    g_BH_CCD560.clear();
    return false;
}

// ---------------------------------------------------------------------------
// 0x00b65af0: STG level loader (hard frontier).
//
// Callee signatures recovered from their epilogues:
//   0x00b64f70  ret 4   __stdcall void(LoaderState*)            EH-framed init
//   0x00af90c0  ret     __cdecl   WString*()                    singleton +0xccf6c4
//   0x0043cc90  ret 4   __stdcall void(StgPoolString*)          new[4] header
//   0x00b65830  ret 8   __stdcall bool(LoaderState*, StgPoolString*)
//   0x0043f180  ret 4   __stdcall void(StgPoolString*)          block-chain dtor
//   0x00593f9a  jmp     __cdecl   operator_delete(void*)
//   0x00462080  ret     LTCG: `this` in EAX (0x462086 mov esi,eax)
//   0x00b39dd0  ret     LTCG: `this` in EDI (0xb39dd7 lea esi,[edi+0xe0])
//   0x00bcdf3d  FuncInfo 0xc7bdb4, maxState=45, nTryBlocks=0:
//               unwind state machine for automatic local destructors only.
// ---------------------------------------------------------------------------
extern "C" void __stdcall FUN_00b64f70(exe_bh::LoaderState* p);
extern "C" exe_bh::WString* __cdecl FUN_00af90c0();
extern "C" void __stdcall FUN_0043cc90(exe_bh::StgPoolString* s);
extern "C" bool __stdcall FUN_00b65830(exe_bh::LoaderState* p, exe_bh::StgPoolString* s);
extern "C" void __stdcall FUN_0043f180(exe_bh::StgPoolString* s);
extern "C" void __cdecl FUN_00593f9a(void* p);
extern "C" void __fastcall FUN_00462080(exe_bh::WString* s);       // LTCG: this in EAX
extern "C" void __cdecl FUN_00b39dd0(exe_bh::LoaderGlobal* g);     // LTCG: this in EDI
extern "C" void __fastcall WString_clear(void* s);

extern "C" exe_bh::LoaderGlobal* g_BH_CCC4AC;  // SpinTires.exe 0x00ccc4ac
extern "C" u32 g_BH_C2CA54;                    // SpinTires.exe 0x00c2ca54

namespace {

// Scalar-only padding (no stack arrays), so /GS inserts only the single frame
// cookie rather than additional array-guard slots.
template <int N> struct ScalarPad : ScalarPad<N - 1> { u32 m_word; };
template <> struct ScalarPad<0> {};

// Frame of 0x00b74e00: locals anchored at the exact ESP offsets observed in
// the target body after `and esp,-8` + 12-byte FS:[0] EH node + sub 0x2f0 +
// push ebx/esi/edi. Scalar-only padding keeps /GS to a single frame cookie.
struct __declspec(align(8)) MapFrame {
    ScalarPad<0x15> m_pad000;      // +0x000..+0x053
    float m_index;                 // +0x054: loop index
    u32 m_pad058;                  // +0x058
    exe_bh::MapRecordSet* m_map;   // +0x05c
    float* m_selected;             // +0x060: veh->m_selected
    ScalarPad<0x0f> m_pad064;      // +0x064..+0x09f
    exe_bh::Node154* m_veh;        // +0x0a0
    u32 m_pad0a4[3];               // +0x0a4..+0x0af
    exe_bh::ScreenPoint m_point;   // +0x0b0: GetCursorPos / ScreenToClient
    ScalarPad<0x08> m_pad0b8;      // +0x0b8..+0x0d7
    int m_ctx[3];                  // +0x0d8: FUN_00432b90 context
    ScalarPad<0x03> m_pad0e4;      // +0x0e4..+0x0ef
    exe_bh::ScreenPoint m_mouse;   // +0x0f0: mouse-hook copy
    u32 m_pad0f8[2];               // +0x0f8..+0x0ff
    int m_args[2];                 // +0x100: FUN_0040eea0 inputs
    u32 m_pair[2];                 // +0x108: FUN_00432d60 input
    exe_bh::ScreenBox m_box;       // +0x110: FUN_004324a0 input
    float m_p0[3];                 // +0x120
    float m_p1[3];                 // +0x12c
    float m_p2[3];                 // +0x138
    float m_p3[3];                 // +0x144
    float m_q[3];                  // +0x150
    float m_out[3];                // +0x15c
    ScalarPad<0x06> m_pad168;      // +0x168..+0x17f
    u32 m_pad180[2];               // +0x180..+0x187
    float m_proj[18];              // +0x188..+0x1cb: projected 6-point box
    ScalarPad<0x4c> m_pad1d0;      // +0x1d0..+0x2ff
};
DECOMP_OFFSET_ASSERT(MapFrame, m_index, 0x54);
DECOMP_OFFSET_ASSERT(MapFrame, m_map, 0x5c);
DECOMP_OFFSET_ASSERT(MapFrame, m_selected, 0x60);
DECOMP_OFFSET_ASSERT(MapFrame, m_veh, 0xa0);
DECOMP_OFFSET_ASSERT(MapFrame, m_point, 0xb0);
DECOMP_OFFSET_ASSERT(MapFrame, m_ctx, 0xd8);
DECOMP_OFFSET_ASSERT(MapFrame, m_mouse, 0xf0);
DECOMP_SIZE_ASSERT(MapFrame, 0x300);

struct StgPoolLocal : exe_bh::StgPoolString {
    ~StgPoolLocal() {
        FUN_0043f180(this);
        FUN_00593f9a(m_pHeader);
    }
};

// Frame of 0x00b65af0: 0x2e8 bytes of stack locals below the 12-byte EH
// registration node. m_stg lands at EBP-0x250 = [esp+0xb8] in the target.
struct __declspec(align(8)) LoaderFrame {
    ScalarPad<0x2a> m_pad000;  // +0x000..+0x0a7
    StgPoolLocal m_stg;        // +0x0a8 (target [esp+0xb8])
    ScalarPad<0x8a> m_pad0c0;  // +0x0c0..+0x2e7
};
DECOMP_OFFSET_ASSERT(LoaderFrame, m_stg, 0xa8);
DECOMP_SIZE_ASSERT(LoaderFrame, 0x2e8);
}  // namespace

// WALLS (partial reconstruction of the entry / early-exit phase only; the
// remaining ~8,043 B success path of the STG loader is not reconstructed):
//
// 1. FP/frame/EH convention, FIRST DIFFERING INSTRUCTION at 0x00b65af0+0x06:
//    target: `push -1; push 0xbcdf3d; mov eax,fs:[0]; push eax;
//             mov fs:[0],esp; sub esp,0x2e8` (FuncInfo 0xc7bdb4, maxState=45,
//             nTryBlocks=0, no /GS cookie);
//    base:   `sub esp,0x2f4; mov eax,[___security_cookie]; xor eax,esp;
//             mov [esp+0x2f0],eax`.
//    This unit compiles with /GS (default; __declspec(safebuffers) and a /GS
//    pragma do not exist in MSVC 9.0) and the annotation requires extern "C"
//    linkage, which /EHsc treats as non-throwing (no EH registration node).
//    Both are compile-flag/linkage walls, not expressible in C++ source.
// 2. LTCG-ABI inside the failure branch at 0x00b65b9c:
//    `lea eax,[edi+0x70]; call FUN_00462080` passes `this` in EAX, and
//    0x00b65bbb `call FUN_00b39dd0` passes `this` in EDI; no standard ABI.
// FUNCTION: SpinTires.exe 0x00b65af0 _FUN_00b65af0@8 size=8243
// RELOC: 0x29 REL32 _FUN_00b64f70@4
// RELOC: 0x2e REL32 _FUN_00af90c0
// RELOC: 0x41 REL32 _FUN_0043cc90@4
// RELOC: 0x6c REL32 _FUN_00b65830@8
// RELOC: 0x79 DIR32 _g_BH_CCC4AC
// RELOC: 0x98 DIR32 __imp_?clear@?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAEXXZ
// RELOC: 0xa0 REL32 @FUN_00462080@4
// RELOC: 0xbc REL32 _FUN_00b39dd0
// RELOC: 0xd4 REL32 _FUN_0043f180@4
// RELOC: 0xe1 REL32 _FUN_00593f9a
extern "C" int __stdcall FUN_00b65af0(exe_bh::LoaderState* p1, void* p2) {
    LoaderFrame loc;
    FUN_00b64f70(p1);
    exe_bh::WString* lvl = FUN_00af90c0();
    FUN_0043cc90(&loc.m_stg);
    if (FUN_00b65830(p1, &loc.m_stg)) {
        return 0;
    }
    exe_bh::LoaderGlobal* g = g_BH_CCC4AC;
    if (g != 0) {
        u32 state = g->m_state;
        if (state != 4 && state != 2) {
            WString_clear(&g->m_88);
            FUN_00462080(&g->m_70);
            *(u8*)&g->m_b40 = 1;
            g->m_60 = g->m_48;
            g->m_64 = g->m_4c;
            *(u32*)&g->m_state = 2;
            FUN_00b39dd0(g);
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// LTCG custom-register blockers in this range (NOT annotated; evidence only).
// These take at least one live-in in a register no standard C++ ABI assigns:
//   0x00b6aca0  EDI = out-pointer           (written by the bounded copy)
//   0x00b6ace0  ESI = owning object         (`mov ecx,[esi+0x50]` first use)
//   0x00b6ad90  calls 0x00b6aca0, so it must hand the out-pointer over in EDI
//   0x00b7b8c0  ESI = float vector         (`flds 0xc(%esi)` first use) + SEH
//   0x00b7ed50  calls 0x00412870, which reads its argument from EDI
//   0x00b64ce0  calls 0x00a69660 / 0x00a68bc0 / 0x00a69560 / 0x00a351c0 with
//               arguments arranged in EAX by the caller
// The rest of the range is dominated by multi-KB methods (0x00b61250,
// 0x00b65af0, 0x00b67c80, 0x00b74e00, 0x00b7efb0, ...) whose bodies are built
// from the same custom-convention callees.
//
// Second coverage pass: every remaining unclaimed VA was opened; each one is
// either EH-framed multi-KB or blocked by one of these custom call sites:
//   0x00b64d50  FUN_00a69700 takes the string in EAX and its context in EDI
//   0x00b6add0  FUN_00431090 takes EAX+ECX+ESI (forwards them to
//   0x00b6afa0  D3DXVec3TransformCoord and writes the float through ESI)
//   0x00b6b560  FUN_00b16f20 takes its object in ESI (`mov 0x24(%esi)` first)
//   0x00b6b840  FUN_00410f00 is called with `this` in EAX (`mov $0xccdd7c,%eax`)
//   0x00b6efb0  FUN_00410f00 / FUN_00431f60 called with `this` in EAX
//   0x00b71830  FUN_00ad2470 takes its object in ESI (`flds 0x31c(%esi)` first)
//   0x00b79730  EAX input (`mov %eax,%edi` before any write)
//   0x00b7b4e0  FUN_00a902e0 takes an implicit ECX argument plus four
//               caller-cleaned stack arguments (`add $0x10,%esp` after call)
//   0x00b7eec0  FUN_00ba6120 takes its object in EAX (`mov %esi,%eax`)
// 0x00b7eec0 is otherwise a clean standard-ABI ctor/try-finally shape.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Re-tested walls (this pass, no source variant moved any of them):
//
// Load-fold wall (0x00b6ad70, 0x00b796f0, 0x00b74dc0, 0x00b7ee50, 0x00b7b9f0):
//   target: cmp dword ptr [eax],0 / je / mov eax,[eax] / store
//   base:   mov eax,[eax] / test eax,eax / je / store
//   The value is live across the branch only in the target, yet the target
//   folds the compare and reloads. Tried: reference to the slot, `T*& p =
//   *slot()`, `pp[0]` vs `*pp`, two typed views, union view, const views,
//   `&&` / ternary / goto / do-while / early-return forms, `0 != *pp`, and
//   member-wise field reads, `void*` reassignment, and inline accessors that
//   return `T*&` (free, member, template). All compile to the base form. The
//   folded compare appears only with `#pragma optimize("g", off)` (which also
//   spills the slot to the frame: 0xb6ad70 becomes 38 B / 0.0%) or with an
//   alias-obfuscated double view (`S* s = (S*)&pp; if (*pp) (*s->p)->f = 0;`),
//   which matches exactly but is a source trick (address-taken local defeats
//   alias analysis) and is rejected under the quality rules. This is the
//   documented LTCG backend load-fold, not a faithful source shape.
//
// Prologue-hoist wall (0x00b798a0 94.6%, 0x00b6ac40 90.0%): the target loads
//   src/max into EBX/EBP interleaved with the callee-saved pushes, while the
//   single-TU build shrink-wraps those loads below `test ecx, ecx`. Same wall
//   as the WideCopier family (exe_be 0x00b1ec90, exe_bd 0x00af3880). Tried:
//   `p = src` local, pointer-to-src parameter, explicit `!= 0`, for(;;) /
//   do-while / break forms, operation-operand order, char local, condition
//   assignment, `__restrict` and int `max` - no variant hoists. Pragma sweep on
//   0x00b798a0: t off 40.0%, s on 40.0%, y off 87.3%, g off 24.2% (baseline 94.6%).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x00b74e00: map-screen vehicle records / list / lock-trailer tooltips /
// click-to-switch.  Reconstructed faithfully through the map-record collection
// loop (target 0x00b74e00..0x00b75817, 2,583 B).
//
// Callee ABIs recovered from their epilogues and caller stack cleanup:
//   0x00a44860  ret        __cdecl   HWND()
//   0x00433120  ret        __cdecl   GameRootSlot*()
//   0x004136d0  ret        __cdecl   Node154**()
//   0x0043e730  ret        __cdecl   State**()
//   0x00432150  ret        __cdecl   void()        (same for 0x432360/0x432520)
//   0x004326d0  ret        __cdecl   void()        LTCG: EAX = &g_BH_CCDE0C
//   0x00432b90  ret 4      __stdcall void(void*)
//   0x0040eea0  ret 8      __stdcall int*(int*, int*)  LTCG: EDI = veh+0x7c
//   0x0040bae0  ret 4      __stdcall u32(MapRecord*)
//   0x0040bb50  ret 4      __stdcall u32(MapRecord*)
//   0x00431630  ret 4      __stdcall double(float*)    LTCG: ESI = veh
//   0x004324a0  ret        __cdecl   void()            LTCG: EAX = &rect
//   0x004320a0  ret 4      __stdcall void(float*)      (same for 0x4322b0)
//   0x00432d60  ret 4      __stdcall void(void*)       LTCG: EDI = &pair
//   0x00af3b90  ret        __cdecl   const char*()
// ---------------------------------------------------------------------------
extern "C" void* g_BH_CCC614;          // 0x00ccc614: mouse-hook callback
extern "C" void* g_BH_CCC618;          // 0x00ccc618: mouse-hook context
extern "C" int g_BH_CB36C0;            // 0x00cb36c0: selected vehicle index
extern "C" float g_BH_CCDD6C;          // 0x00ccdd6c: camera X
extern "C" float g_BH_CCDD70;          // 0x00ccdd70: camera Y
extern "C" float g_BH_CB39D0;          // 0x00cb39d0
extern "C" float g_BH_CB39D4;          // 0x00cb39d4
extern "C" float g_BH_CCC7A8;          // 0x00ccc7a8
extern "C" float g_BH_CCC7AC;          // 0x00ccc7ac
extern "C" u8 g_BH_CCDE0C[0x40];       // 0x00ccde0c: reset by FUN_004326d0
extern "C" const double g_BH_C571D0;   // 0x00c571d0: map-projection gain
extern "C" const double g_BH_C56D68;   // 0x00c56d68
extern "C" const double g_BH_C56EE8;   // 0x00c56ee8
extern "C" const double g_BH_C56DE0;   // 0x00c56de0
extern "C" const char g_BH_C4DA98[];   // 0x00c4da98: "level_proving"

extern "C" HWND __cdecl FUN_00a44860();
extern "C" exe_bh::GameRoot** __cdecl FUN_00433120();
extern "C" void __cdecl FUN_00432150();
extern "C" void __cdecl FUN_00432360();
extern "C" void __cdecl FUN_00432520();
extern "C" void __cdecl FUN_004326d0();
extern "C" void __stdcall FUN_00432b90(void* out);
extern "C" int* __stdcall FUN_0040eea0(int* a, int* b);
extern "C" double __stdcall FUN_00431630(const float* p);
extern "C" u32 __stdcall FUN_0040bae0(exe_bh::MapRecord* r);
extern "C" u32 __stdcall FUN_0040bb50(exe_bh::MapRecord* r);
extern "C" void __cdecl FUN_004324a0();
extern "C" void __stdcall FUN_004320a0(float* pts);
extern "C" void __stdcall FUN_004322b0(float* pts);
extern "C" void __stdcall FUN_00432d60(void* pair);
extern "C" const char* __cdecl FUN_00af3b90();

// WALL (class 6, FP/frame/EH), first differing instruction 0x00b74e00+0x06:
//   target: `pushl $-0x1; pushl $0xbcdb37; movl %fs:0x0,%eax; pushl %eax;
//            movl %esp,%fs:0x0; subl $0x2f0,%esp` (cookie-free FS:[0] EH
//           frame, FuncInfo 0xc7bbb8, maxState=25, preceded by `and esp,-8`)
//   base:   `subl $...,%esp; movl ___security_cookie,%eax; xorl %esp,%eax;
//            movl %eax,[esp+...]` (/GS frame; extern "C" + /EHsc emits no
//           FS:[0] EH registration node).  Same compile-flag/linkage wall as
//           the sibling 0x00b65af0 in this unit.
//
// WALL (class 5, LTCG-ABI), first differing instruction 0x00b74e00+0xbe:
//   target: `movl $0xccde0c,%eax; calll 0x4326d0` (0x4326db mov %eax,%esi)
//   base:   no EAX argument; the vector address is a static global inside
//           FUN_004326d0 under single-TU /c.  Further class-5 sites in this
//           section: +0x13a (0x40eea0 EDI), +0x1e9 (0x431630 ESI),
//           +0x2a2 (0x4324a0 EAX), +0x8ab (0x432d60 EDI).
//
// Only 0x00b74e00..0x00b75817 (2,583 B of 18,661 B) is reconstructed;
// the remaining 16,078 B (record building, tooltip/lock-trailer list,
// camera/click-to-switch, distance tooltip and teardown) is not annotated.
// FUNCTION: SpinTires.exe 0x00b74e00 _FUN_00b74e00@8 size=18661
// RELOC: 0x3b REL32 _FUN_00a44860
// RELOC: 0x5c DIR32 _g_BH_CCC614
// RELOC: 0x6f DIR32 _g_BH_CCC618
// RELOC: 0x7f REL32 _FUN_00433120
// RELOC: 0x91 REL32 _FUN_004136d0
// RELOC: 0xa7 DIR32 _g_BH_CB36C0
// RELOC: 0xb0 REL32 _FUN_00432150
// RELOC: 0xb5 REL32 _FUN_00432360
// RELOC: 0xba REL32 _FUN_00432520
// RELOC: 0xc4 REL32 _FUN_004326d0
// RELOC: 0xca DIR32 _g_BH_CCDD6C
// RELOC: 0xd0 DIR32 _g_BH_CB39D0
// RELOC: 0xdf DIR32 _g_BH_CCDD70
// RELOC: 0xe5 DIR32 _g_BH_CB39D4
// RELOC: 0xf4 DIR32 _g_BH_CCC7A8
// RELOC: 0xfa DIR32 _g_BH_CCC7AC
// RELOC: 0x100 DIR32 _g_BH_CCDD6C
// RELOC: 0x106 DIR32 _g_BH_CCDD70
// RELOC: 0x10b REL32 _FUN_0043e730
// RELOC: 0x128 REL32 _FUN_00432b90@4
// RELOC: 0x1ad REL32 _FUN_0040eea0@8
// RELOC: 0x1ea REL32 _FUN_00431630@4
// RELOC: 0x239 DIR32 _g_BH_C571D0
// RELOC: 0x2a3 REL32 _FUN_004324a0
// RELOC: 0x2bd REL32 _FUN_0040bae0@4
// RELOC: 0x2df REL32 _FUN_00431630@4
// RELOC: 0x327 DIR32 _g_BH_C571D0
// RELOC: 0x3a5 DIR32 _g_BH_C56D68
// RELOC: 0x3ad DIR32 _g_BH_C56EE8
// RELOC: 0x5b6 REL32 _FUN_00431630@4
// RELOC: 0x5bc DIR32 _g_BH_C56DE0
// RELOC: 0x5fd DIR32 _g_BH_C571D0
// RELOC: 0x66f REL32 _FUN_00431630@4
// RELOC: 0x675 DIR32 _g_BH_C56DE0
// RELOC: 0x6b6 DIR32 _g_BH_C571D0
// RELOC: 0x728 REL32 _FUN_00431630@4
// RELOC: 0x72e DIR32 _g_BH_C56DE0
// RELOC: 0x76f DIR32 _g_BH_C571D0
// RELOC: 0x7e1 REL32 _FUN_00431630@4
// RELOC: 0x7e7 DIR32 _g_BH_C56DE0
// RELOC: 0x830 DIR32 _g_BH_C571D0
// RELOC: 0x8a2 REL32 _FUN_004322b0@4
// RELOC: 0x8b9 REL32 _FUN_0040bb50@4
// RELOC: 0x8db REL32 _FUN_00432d60@4
// RELOC: 0x8ee DIR32 _g_BH_C4DA98
// RELOC: 0x8f3 REL32 _FUN_00af3b90
// RELOC: 0x93b REL32 _FUN_00431630@4
// RELOC: 0x98f DIR32 _g_BH_C571D0
// RELOC: 0x9ef REL32 _FUN_004320a0@4
extern "C" void __stdcall FUN_00b74e00(int /*param_1*/, float /*param_2*/) {
    MapFrame loc;

    GetCursorPos(reinterpret_cast<POINT*>(&loc.m_point));
    HWND hwnd = FUN_00a44860();
    ScreenToClient(hwnd, reinterpret_cast<POINT*>(&loc.m_point));
    loc.m_mouse = loc.m_point;
    void (*hook)(exe_bh::ScreenPoint*, void*) =
        (void (*)(exe_bh::ScreenPoint*, void*))g_BH_CCC614;
    if (hook != 0) {
        hook(&loc.m_mouse, g_BH_CCC618);
    }

    loc.m_map = (*FUN_00433120())->m_map;
    loc.m_veh = *FUN_004136d0();
    loc.m_selected = (float*)loc.m_veh->m_selected;
    g_BH_CB36C0 = -1;
    FUN_00432150();
    FUN_00432360();
    FUN_00432520();
    FUN_004326d0();

    if (*(float*)&g_BH_CB39D0 == *(float*)&g_BH_CCDD6C &&
        *(float*)&g_BH_CB39D4 == *(float*)&g_BH_CCDD70) {
        *(u32*)&g_BH_CCDD6C = *(u32*)&g_BH_CCC7A8;
        *(u32*)&g_BH_CCDD70 = *(u32*)&g_BH_CCC7AC;
    }

    exe_bh::State* st = *FUN_0043e730();
    FUN_00432b90(loc.m_ctx);

    loc.m_index = 0.0f;
    int count = (int)(loc.m_map->m_end - loc.m_map->m_begin);
    if (count > 0) {
        do {
            int i = (int)loc.m_index;
            if ((unsigned)count <= (unsigned)i) {
                _invalid_parameter_noinfo();
            }
            exe_bh::MapRecord* rec = loc.m_map->m_begin[i];
            float* r = (float*)rec;
            int tag = rec->m_tag;
            float inv = 1.0f / loc.m_map->m_scale;
            float gain = (float)g_BH_C571D0;

            if (tag == 4) {
                int expected = (int)loc.m_veh->m_tag7c;
                int* args = loc.m_args; args[0] = (int)(loc.m_veh + 1); args[1] = (int)rec;
                int* found = FUN_0040eea0(&args[0], &args[1]);
                if (found[0] == 0 || found[0] != expected) {
                    _invalid_parameter_noinfo();
                }
                if ((float)found[1] == *(float*)&loc.m_veh->m_tag94) {
                    exe_bh::ScreenBox& box = loc.m_box;
                    double len = FUN_00431630(r + 1);
                    box.left = (LONG)rec;
                    box.top = (LONG)(inv * r[1] * gain);
                    box.right = (LONG)(inv * (float)len * gain);
                    box.bottom = (LONG)(gain * inv * r[2]);
                    FUN_004324a0();
                }
            } else if (tag == 0) {
                FUN_0040bae0(rec);
                double len = FUN_00431630(r + 1);
                float s0 = inv * r[1] * gain;
                float s1 = inv * (float)len * gain;
                float s2 = gain * inv * r[2];
                float v4 = r[4];
                float v3 = -r[3];
                float m = r[5] * (float)g_BH_C56D68 + (float)g_BH_C56EE8;
                float n = r[6] * (float)g_BH_C56D68 + (float)g_BH_C56EE8;
                float a0 = r[1] - n * r[3];
                float a1 = r[2] - n * r[4];
                float a2 = m * r[3] + r[1];
                float p0x = a0 - m * v4;
                float p0y = a1 - v3 * m;
                float p0z = a2 - m * v4;
                float p1x = (r[2] + n * r[4]) - m * v3;
                float p1y = a0 + m * v4;
                float p1z = a2 + m * v4;
                float p2x = m * v3;
                float p2y = a2;
                float p2z = p2y + m * v4;
                float p3x = r[2] + n * r[4] + p2x;

                // Six 3D corners projected through FUN_00431630 (ESI = veh)
                // and scaled to screen space (18 floats = 0x48-byte block).
                float* proj = loc.m_proj;
                double d;
                float* p0 = loc.m_p0; p0[0] = p0x; p0[1] = p0y; p0[2] = p0z;
                d = FUN_00431630(p0) + g_BH_C56DE0;
                proj[0] = inv * p0x * gain;
                proj[1] = inv * (float)d * gain;
                proj[2] = gain * inv * p0y;
                float* p1 = loc.m_p1; p1[0] = p0z; p1[1] = p1x; p1[2] = p1y;
                d = FUN_00431630(p1) + g_BH_C56DE0;
                proj[3] = inv * p0z * gain;
                proj[4] = inv * (float)d * gain;
                proj[5] = gain * inv * p1x;
                float* p2 = loc.m_p2; p2[0] = p1y; p2[1] = p1z; p2[2] = s0;
                d = FUN_00431630(p2) + g_BH_C56DE0;
                proj[6] = inv * p1y * gain;
                proj[7] = inv * (float)d * gain;
                proj[8] = gain * inv * p1z;
                float* p3 = loc.m_p3; p3[0] = s1; p3[1] = s2; p3[2] = p2z;
                d = FUN_00431630(p3) + g_BH_C56DE0;
                proj[9] = inv * p2z * gain;
                proj[10] = inv * (float)d * gain;
                proj[11] = gain * inv * p3x;
                proj[12] = inv * p0x * gain;
                proj[13] = inv * (float)d * gain;
                proj[14] = gain * inv * p0y;
                proj[15] = inv * p0z * gain;
                proj[16] = inv * (float)d * gain;
                proj[17] = gain * inv * p1x;
                FUN_004322b0(proj);
            } else if (tag == 3) {
                FUN_0040bb50(rec);
                u32* pair = loc.m_pair; pair[0] = (u32)rec; pair[1] = (u32)loc.m_veh->m_tag7c;
                FUN_00432d60(pair);
            } else if (tag == 5) {
                const char* s = FUN_00af3b90();
                const char* t = g_BH_C4DA98;
                int cmp = 0;
                for (;;) {
                    unsigned char c = (unsigned char)*s;
                    unsigned char d = (unsigned char)*t;
                    if (c != d) {
                        cmp = (c < d) ? -1 : 1;
                        break;
                    }
                    if (c == 0) break;
                    ++s;
                    ++t;
                }
                if (cmp == 0) {
                    float* q = loc.m_q; q[0] = r[1]; q[1] = r[2]; q[2] = r[3];
                    double d = FUN_00431630(q);
                    float* out = loc.m_out; out[0] = inv * r[1] * gain;
out[1] = inv * (float)d * gain; out[2] = gain * inv * r[2];
                    FUN_004320a0(out);
                }
            }
            loc.m_index += 1.0f;
        } while ((unsigned)loc.m_index < (unsigned)count);
    }
    (void)st;
    (void)loc.m_ctx;
}

// ---------------------------------------------------------------------------
// 0x00b74e00 wall summary and callee ABI ledger (bounded reconstruction).
//
// Class 5 (LTCG-ABI), first differing instruction at 0x00b74e00+0xbe:
//   target `movl $0xccde0c,%eax; calll 0x4326d0` (0x4326db `movl %eax,%esi`);
//   base has no EAX argument.  Same class at +0x13a (0x0040eea0 EDI),
//   +0x1ea (0x00431630 ESI), +0x2a3 (0x004324a0 EAX), +0x8db (0x00432d60 EDI),
//   +0x42c5 (0x00410f00 EAX = 0x00ccdd7c), +0x4880 (0x00b79730 EAX + 2 stack
//   args, `mov %eax,%edi` at 0xb7973b before any write).
// Class 4 (register/schedule): /GS cookie + extra 0x108 B of scalar spill slots
//   in the base frame shift `lea eax,[esp+0xb0]` (target) to
//   `lea eax,[esp+0x108]` (base), keeping the remaining frame-relative
//   instructions in Section A from aligning byte-for-byte.
// Class 6 (FP/frame/EH), first differing instruction at 0x00b74e00+0x06:
//   target `pushl $-0x1; pushl $0xbcdb37; movl %fs:0x0,%eax; pushl %eax;
//   movl %esp,%fs:0x0; subl $0x2f0,%esp` (FuncInfo 0xc7bbb8, maxState=25);
//   base `subl $0x34c,%esp; movl ___security_cookie,%eax; xorl %esp,%eax;
//   movl %eax,[esp+...]`.  Cookie-free FS:[0] EH frame + extern "C" no-EH-node
//   under /GS, identical to the 0x00b65af0 wall above.
//
// Key callee ABIs verified from epilogues / caller stack cleanup:
//   0x00410f00 ret       __cdecl void(void* self_in_EAX)   (LTCG custom)
//   0x00b741f0 ret       __cdecl void(void* p, int mode)   (caller adds 8)
//   0x00b79730 ret       LTCG: EAX = vehicle record, __stdcall(bool, float*)
//   0x00b8d9a0 ret 0xc   __stdcall void(void*, void*, int)
//   0x0040eea0 ret 0x8   __stdcall int*(int*, int*)        (LTCG: EDI)
//   0x00431630 ret 0x4   __stdcall double(float*)         (LTCG: ESI)
//   0x004324a0 ret       __cdecl void()                   (LTCG: EAX)
//   0x00432b90 ret 0x4   __stdcall void(void*)
//   0x004322b0 ret 0x4   __stdcall void(float[18])
//
// Unreconstructed remainder: 0x00b75817..0x00b796cc (16,078 B) — the
// 0x34-byte record builder with x87 color packing, lock-trailer/tooltip list
// (including 0x00b79730), camera/click-to-switch math, distance tooltip and
// teardown.  It carries 25EH states and ~60 further LTCG custom-register
// call sites, so full byte-exactness is unreachable in single-TU MSVC 9.
