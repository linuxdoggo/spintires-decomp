#include "exe/exe_bc.h"
#include <math.h>

namespace exe_bc {

// ---------------------------------------------------------------------------
// Referenced data and helpers. SpinTires.exe has no PE .reloc section, so
// every data/call reference is pinned with an explicit `// RELOC:` line on the
// owning function annotation.
// ---------------------------------------------------------------------------
extern "C" u8 g_exe_00ccf198;                    // SpinTires.exe 0x00ccf198
extern "C" s32 g_exe_00ccc528;                   // SpinTires.exe 0x00ccc528
extern "C" s32 g_exe_00ccc510;                   // SpinTires.exe 0x00ccc510
extern "C" u32 g_exe_00ccc504;                   // SpinTires.exe 0x00ccc504
extern "C" float __cdecl FUN_00404520(float x);  // SpinTires.exe 0x00404520 (sqrtf)
extern "C" void __cdecl FUN_00ae1390();          // SpinTires.exe 0x00ae1390

// Vtable-slot destroy callee: __stdcall, the object is passed on the stack and
// the callee cleans it.
typedef void(__stdcall* DestroyFn)(void*);

// ---------------------------------------------------------------------------
// Row/vector dot product with a global negation toggle.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00acc8b0 ?DotBasis@exe_bc@@YGMPBURow3@1@PBUVec4@1@@Z size=80
// RELOC: 0x5 DIR32 _g_exe_00ccf198
float __stdcall DotBasis(const Row3* row, const Vec4* vecs) {
    // The three source components are spilled to temporaries, so an array
    // models the original stack slots exactly.
    float t[3];
    t[0] = vecs[0].m_x;
    t[1] = vecs[1].m_x;
    t[2] = vecs[2].m_x;
    float r = row->m_x * t[0] + row->m_y * t[1] + row->m_z * t[2];
    if (g_exe_00ccf198) {
        return -r;
    }
    return r;
}

// ---------------------------------------------------------------------------
// Ordered float compare of one element.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00ad2300 ?Greater@exe_bc@@YA_NPBUNode2@1@0@Z size=32
bool __cdecl Greater(const Node2* lhs, const Node2* rhs) {
    return lhs->m_value > rhs->m_value;
}

// ---------------------------------------------------------------------------
// Tag scan over a self-relative table.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00ad28a0 ?SelectFlag@exe_bc@@YGPAEPAEPAUSubNode@1@PAUSelector@1@@Z size=86
u8* __stdcall SelectFlag(u8* out, SubNode* node, Selector* sel) {
    if (node->m_kind == 1) {
        EntryTable* table = reinterpret_cast<EntryTable*>(reinterpret_cast<u8*>(node) + node->m_baseOffset);
        if (table != 0) {
            s32 count = table->m_count;
            s32 i = 0;
            if (count > 0) {
                Entry* entry = table->m_entries;
                do {
                    if (entry->m_type == 0x72) {
                        u32 flags = sel->m_flags & 0x1F;
                        if (flags == 4 || flags == 5) {
                            *out = 0;
                            return out;
                        }
                        break;
                    }
                    ++i;
                    ++entry;
                } while (i < count);
            }
        }
    }
    *out = 1;
    return out;
}

// ---------------------------------------------------------------------------
// Tiny standalone helpers: empty bodies, constant return, global getters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00ac2600 ?Noop_2600@exe_bc@@YAXXZ size=1
void __cdecl Noop_2600() {}

// FUNCTION: SpinTires.exe 0x00ad71e0 ?Noop_71e0@exe_bc@@YAXXZ size=1
void __cdecl Noop_71e0() {}

// FUNCTION: SpinTires.exe 0x00ad1420 ?AlwaysTrue_1420@exe_bc@@YG_NHH@Z size=5
bool __stdcall AlwaysTrue_1420(int a, int b) {
    (void)a;
    (void)b;
    return true;
}

// FUNCTION: SpinTires.exe 0x00acb190 ?GetGlobal_c528@exe_bc@@YAHXZ size=6
// RELOC: 0x1 DIR32 _g_exe_00ccc528
s32 __cdecl GetGlobal_c528() {
    return g_exe_00ccc528;
}

// FUNCTION: SpinTires.exe 0x00ad71f0 ?GetGlobal_c510@exe_bc@@YAHXZ size=6
// RELOC: 0x1 DIR32 _g_exe_00ccc510
s32 __cdecl GetGlobal_c510() {
    return g_exe_00ccc510;
}

// ---------------------------------------------------------------------------
// Out-of-line square-root wrappers around the CRT's sqrtf at 0x00404520.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00acc590 ?SqrtCall_590@exe_bc@@YAMM@Z size=17
// RELOC: 0x9 REL32 _FUN_00404520
float __cdecl SqrtCall_590(float x) {
    return FUN_00404520(x);
}

// FUNCTION: SpinTires.exe 0x00acc5b0 ?InvSqrtCall_5b0@exe_bc@@YAMM@Z size=30
// RELOC: 0xa REL32 _FUN_00404520
float __cdecl InvSqrtCall_5b0(float x) {
    return 1.0f / FUN_00404520(x);
}

// ---------------------------------------------------------------------------
// Compiled copies of the CRT sqrtf: an 8-byte-aligned `double` temporary feeds
// the x87 sqrt helper, so the frame is realigned with `and esp,-8` and the
// float result round-trips through [esp+4].
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00ad2320 ?Sqrt_2320@exe_bc@@YAMM@Z size=29
// RELOC: 0xd REL32 __CIsqrt
float __cdecl Sqrt_2320(float x) {
    __declspec(align(8)) double d = (double)x;
    return (float)sqrt(d);
}

// FUNCTION: SpinTires.exe 0x00ad7400 ?Sqrt_7400@exe_bc@@YAMM@Z size=29
// RELOC: 0xd REL32 __CIsqrt
float __cdecl Sqrt_7400(float x) {
    __declspec(align(8)) double d = (double)x;
    return (float)sqrt(d);
}

// FUNCTION: SpinTires.exe 0x00add520 ?Sqrt_d520@exe_bc@@YAMM@Z size=29
// RELOC: 0xd REL32 __CIsqrt
float __cdecl Sqrt_d520(float x) {
    __declspec(align(8)) double d = (double)x;
    return (float)sqrt(d);
}

// FUNCTION: SpinTires.exe 0x00add540 ?InvSqrt_540@exe_bc@@YAMM@Z size=41
// RELOC: 0xd REL32 __CIsqrt
float __cdecl InvSqrt_540(float x) {
    __declspec(align(8)) double d = (double)x;
    return 1.0f / (float)sqrt(d);
}

// ---------------------------------------------------------------------------
// Destroy-on-exit helper for the singleton at 0x00ccc504.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00ad76c0 ?Destroy_76c0@exe_bc@@YAXXZ size=32
// RELOC: 0x1 DIR32 _g_exe_00ccc504
// RELOC: 0x13 DIR32 _g_exe_00ccc504
// RELOC: 0x1c REL32 _FUN_00ae1390
void __cdecl Destroy_76c0() {
    void* obj = reinterpret_cast<void*>(g_exe_00ccc504);
    if (obj != 0) {
        // Vtable slot +0x08; the callee is __stdcall and takes the object on
        // the stack (it cleans the pushed argument itself).
        DestroyFn fn = *reinterpret_cast<DestroyFn*>(*reinterpret_cast<u32*>(obj) + 8);
        fn(obj);
        g_exe_00ccc504 = 0;
    }
    return FUN_00ae1390();
}

// ---------------------------------------------------------------------------
// Holder reset: releases both owned objects through vtable slot +0x08 and
// reinitialises the int range.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00ac0980 ?Reset@Holder@exe_bc@@QAEXXZ size=71
void Holder::Reset() {
    if (m_p4 != 0) {
        DestroyFn fn = *reinterpret_cast<DestroyFn*>(*reinterpret_cast<u32*>(m_p4) + 8);
        fn(m_p4);
        m_p4 = 0;
    }
    if (m_p8 != 0) {
        DestroyFn fn = *reinterpret_cast<DestroyFn*>(*reinterpret_cast<u32*>(m_p8) + 8);
        fn(m_p8);
        m_p8 = 0;
    }
    m_14 = 0x7FFFFFFF;
    m_c = 0x7FFFFFFF;
    m_18 = 0x80000001;
    m_10 = 0x80000001;
}

// ---------------------------------------------------------------------------
// Float bit-manipulation helper: normalises a float into a 24-bit integer
// mantissa scaled by its exponent (sign-magnitude result).
//
// Best known: 84.5%. The residual is register/schedule only (wall class 4):
// every instruction and the 113-byte size agree, only the register assignment
// differs. The target saves esi before the float spill and keeps the exponent
// in esi / the mantissa in edx / the factor in eax:
//     flds [esp+4]; push esi; fstps [esp+8]; mov eax,[esp+8]
//     mov esi,eax; shr esi,0x17; ... ; imul eax,edx
// This build spills to [esp+4] first and keeps the exponent in edx / the
// mantissa in eax / the factor in esi:
//     flds [esp+4]; fstps [esp+4]; mov ecx,[esp+4]
//     mov edx,ecx; shr edx,0x17; ... ; imul eax,esi
// Roughly forty equivalent source shapes (union/pointer-cast bit reads,
// statement orders, ternary/multiply spellings, shift temporaries, local
// `#pragma optimize` toggles) all reproduce 84.5% or less, so this is the
// /GL+/LTCG backend's allocation, not a source-order effect. Documented, not
// forced.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00add300 ?FloatScale_d300@exe_bc@@YAHM@Z size=113
s32 __cdecl FloatScale_d300(float x) {
    float f = x;
    u32 bits = *reinterpret_cast<u32*>(&f);
    int exp = ((bits >> 0x17) & 0xFF) - 0x7F;
    if (exp < 0) {
        return 0;
    }
    int mant = (bits & 0x7FFFFF) | 0x800000;
    u32 sign = bits & 0x80000000;
    int factor = (sign == 0) * 2 - 1;
    int v;
    if (exp > 0x17) {
        v = factor * (mant << (exp - 0x17));
    } else {
        v = factor * (mant >> (0x17 - exp));
    }
    return (v & 0x7FFFFFFF) | sign;
}

// ---------------------------------------------------------------------------
// Grid teardown: release the tail objects, every cell in the 2D array, then the
// head object.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00ac2640 ?Clear@Grid@exe_bc@@QAEXXZ size=154
void Grid::Clear() {
    if (m_c8 != 0) {
        DestroyFn fn = *reinterpret_cast<DestroyFn*>(*reinterpret_cast<u32*>(m_c8) + 8);
        fn(m_c8);
        m_c8 = 0;
    }
    if (m_cc != 0) {
        DestroyFn fn = *reinterpret_cast<DestroyFn*>(*reinterpret_cast<u32*>(m_cc) + 8);
        fn(m_cc);
        m_cc = 0;
    }
    for (u32 row = 0; row < m_rows; ++row) {
        for (u32 col = 0; col < m_cols; ++col) {
            void** wrapper = m_cells[m_cols * row + col];
            if (wrapper != 0 && *wrapper != 0) {
                void* obj = *wrapper;
                DestroyFn fn = *reinterpret_cast<DestroyFn*>(*reinterpret_cast<u32*>(obj) + 8);
                fn(obj);
                *wrapper = 0;
            }
        }
    }
    if (m_c0 != 0) {
        DestroyFn fn = *reinterpret_cast<DestroyFn*>(*reinterpret_cast<u32*>(m_c0) + 8);
        fn(m_c0);
        m_c0 = 0;
    }
}

// ---------------------------------------------------------------------------
// Blocked in this range (documented, not forced):
//
//   0x00ad5150  97B  new-expression factory. The target calls the constructor
//                    at 0x00ad4f70 with `push ecx; push eax; call` (the
//                    object arrives as a stack argument, __cdecl-style);
//                    /GL+/LTCG rewrote that internal constructor ABI, and
//                    single-TU MSVC 9 emits the thiscall form
//                    `mov ecx, eax; push ecx; call`. LTCG-ABI wall.
//
//   0x00acb50e  30B  functions.tsv entry starts mid-function: the body pops
//                    edi/esi/ebx without pushing them and ends
//                    `mov esp, ebp; pop ebp; ret 4` with ebp never set - an
//                    LTCG custom-register fragment, not a C++ entry point.
//
// The rest of 0x00ac0000..0x00adffff is dominated by /GL+/LTCG
// custom-convention code (185 of the 203 functions read eax/esi/edi/ebx
// before any write), which PROJECT.md section 7 excludes from single-TU
// matching.
// ---------------------------------------------------------------------------

}  // namespace exe_bc
