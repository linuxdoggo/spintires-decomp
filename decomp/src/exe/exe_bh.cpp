#include "exe/exe_bh.h"

#include <math.h>
#include <string.h>
#include <string>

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
//   member-wise field reads. All compile to the base form. The only way found
//   to emit the folded compare is `#pragma optimize("g", off)`, which also
//   spills the slot to the frame and scores far worse (24.2% on 0x00b798a0).
//   This is the documented LTCG backend load-fold, not a source shape.
//
// Prologue-hoist wall (0x00b798a0 94.6%, 0x00b6ac40 90.0%): the target loads
//   src/max into EBX/EBP interleaved with the callee-saved pushes, while the
//   single-TU build shrink-wraps those loads below `test ecx, ecx`. Same wall
//   as the WideCopier family (exe_be 0x00b1ec90, exe_bd 0x00af3880). Tried:
//   `p = src` local, pointer-to-src parameter, explicit `!= 0`, for(;;) /
//   do-while / break forms, and operation-operand order - no variant hoists.
// ---------------------------------------------------------------------------
