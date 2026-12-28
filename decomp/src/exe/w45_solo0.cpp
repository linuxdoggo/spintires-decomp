// SpinTires.exe unannotated standalone standard-prologue functions, block w45_solo0.
// Candidate list: /tmp/opencode/solo_w45_0.tsv (341 functions, 26,141 B).
#include <math.h>
#include <string.h>
#include "../include/decomp_macros.h"

namespace std {
template<class E> struct char_traits { typedef E char_type; };
template<class E> class allocator { };
template<class E, class T, class A> class basic_string {
public:
    char m_data[0x1c];
    __declspec(dllimport) basic_string& __thiscall operator=(const basic_string& rhs);
};
}

struct W45_Rec60 {
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_str;
    char m_tail[0x40];
    char m_flag;
    char m_pad[3];
};
DECOMP_SIZE_ASSERT(W45_Rec60, 0x60);
DECOMP_OFFSET_ASSERT(W45_Rec60, m_tail, 0x1c);
DECOMP_OFFSET_ASSERT(W45_Rec60, m_flag, 0x5c);

// FUNCTION: SpinTires.exe 0x00404150 __w45_00404150 size=32
// RELOC: 0x10 REL32 __CIpow
extern "C" float __cdecl _w45_00404150(float x, float y) {
    __declspec(align(8)) double d = pow((double)x, (double)y);
    return (float)d;
}

// 0x00415770 family (6x 67 B): aligned scratch + 5-arg stdcall cleanup + operator delete.
extern "C" void* g_415770_ptr;
extern "C" void* g_415770_alloc;
extern "C" void* g_415770_end;
extern "C" void __cdecl FUN_00593f9a(void*);

struct __declspec(align(8)) W45_Scratch8 { double d; };
struct W45_Obj415770 { void* m_vtbl; };
struct W45_Alloc415770 {
    void __thiscall run(void*, void*, void*, void*, void*);
};

// FUNCTION: SpinTires.exe 0x00415770 __w45_00415770 size=67
// RELOC: 0x07 DIR32 _g_415770_ptr
// RELOC: 0x0d DIR32 _g_415770_alloc
// RELOC: 0x20 REL32 _FUN_0041b6a0@20
// RELOC: 0x36 DIR32 _g_415770_ptr
// RELOC: 0x3b DIR32 _g_415770_end
extern "C" void __cdecl _w45_00415770() {
    W45_Alloc415770* a;
    W45_Obj415770* p = (W45_Obj415770*)g_415770_ptr;
    a = (W45_Alloc415770*)g_415770_alloc;
    void* vt = p->m_vtbl;
    W45_Scratch8 s;
    a->run(&s, a, vt, a, p);
    FUN_00593f9a(g_415770_ptr);
    g_415770_ptr = 0;
    g_415770_end = 0;
}

// 0x0045eaf0: fill-assign 0x60-byte records (std::string + 0x44 POD) in stride.
// FUNCTION: SpinTires.exe 0x0045eaf0 __w45_0045eaf0 size=60
// RELOC: 0x17 DIR32 __imp_??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
extern "C" void __cdecl _w45_0045eaf0(W45_Rec60* dst, W45_Rec60* end, const W45_Rec60* src) {
    const W45_Rec60* s = src;
    if (dst == end) return;
    do {
        dst->m_str = s->m_str;
        memcpy(dst->m_tail, s->m_tail, 0x40);
        dst->m_flag = s->m_flag;
        dst = (W45_Rec60*)((char*)dst + 0x60);
    } while (dst != end);
}

// 5x 176 B ID/range validator against a global context and u16 table.
extern "C" void __cdecl FUN_00a93890(const char* msg1, const char* msg2);
extern "C" void* g_ccc4ac;
extern "C" char g_c44a38[], g_c4fed0[], g_c4feac[];

struct W45_Pair { int m_a, m_b; };
struct W45_Ctx458 { void* m_0; char* m_4; };

#define W45_VALIDATE(NAME, ERR, TABLE)                                        \
    extern "C" bool __cdecl NAME(const W45_Pair* pair, unsigned short* out) { \
        W45_Ctx458* ctx = (W45_Ctx458*)g_ccc4ac;                              \
        int off = 0, i = 0;                                                   \
        if (ctx) {                                                            \
            do {                                                              \
                int va, vb;                                                   \
                char* p = (char*)ctx->m_0;                                    \
                if (p) {                                                      \
                    va = *(int*)(p + off + 0x1d8);                            \
                    vb = *(int*)(p + off + 0x1dc);                            \
                } else {                                                      \
                    char* q = ctx->m_4;                                       \
                    va = *(int*)(q + i * 8 + 0x141);                          \
                    vb = *(int*)(q + i * 8 + 0x145);                          \
                }                                                             \
                if (va == pair->m_a && vb == pair->m_b) {                     \
                    unsigned short x = *out;                                  \
                    unsigned short t = TABLE[i];                              \
                    if (x > t || (int)x < (int)t + 0x100) {                   \
                        FUN_00a93890(g_c4feac, ERR);                          \
                        return false;                                         \
                    }                                                         \
                    TABLE[i] = x;                                             \
                    return true;                                              \
                }                                                             \
                off += 0x18;                                                  \
                ++i;                                                          \
            } while (off < 0x48);                                             \
        }                                                                     \
        FUN_00a93890(g_c4fed0, ERR);                                          \
        return false;                                                         \
    }

// FUNCTION: SpinTires.exe 0x00458150 __w45_00458150 size=176
// RELOC: 0x09 DIR32 _g_ccc4ac
// RELOC: 0x4f DIR32 _g_c44a38
// RELOC: 0x54 DIR32 _g_c4fed0
// RELOC: 0x71 DIR32 _g_table_ccc494
// RELOC: 0x8b DIR32 _g_c44a38
// RELOC: 0x90 DIR32 _g_c4feac
// RELOC: 0xa8 DIR32 _g_table_ccc494
extern "C" unsigned short g_table_ccc494[24];
W45_VALIDATE(_w45_00458150, g_c44a38, g_table_ccc494)

// 0x004f2ab0: checked-vector search for a 12-byte key in 24-byte records.
extern "C" void __cdecl _invalid_parameter_noinfo(void);
struct W45_Key3 { int m_a, m_b, m_c; };
struct W45_ContF2 { int m_0, m_1, m_2; char* m_begin; char* m_end; };
DECOMP_OFFSET_ASSERT(W45_ContF2, m_begin, 0x0c);
DECOMP_OFFSET_ASSERT(W45_ContF2, m_end, 0x10);

// FUNCTION: SpinTires.exe 0x004f2ab0 __w45_004f2ab0 size=122
// RELOC: 0x2e DIR32 __imp___invalid_parameter_noinfo
extern "C" bool __cdecl _w45_004f2ab0(const W45_ContF2* v, const W45_Key3* key) {
    const W45_Key3* k = key;
    unsigned int i = 0;
    int n = (int)((v->m_end - v->m_begin) / 12);
    if (n != 0) {
        unsigned int off = 0;
        for (;;) {
            if (i >= (unsigned int)n) _invalid_parameter_noinfo();
            const W45_Key3* e = (const W45_Key3*)(v->m_begin + off);
            if (e->m_a == k->m_a && e->m_b == k->m_b && e->m_c == k->m_c)
                return true;
            n = (int)((v->m_end - v->m_begin) / 12);
            ++i;
            off += 12;
            if (i >= (unsigned int)n) break;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------
// Wall ledger (ABI-filtered from /tmp/opencode/solo_w45_0.tsv, 341 functions).
// ---------------------------------------------------------------------------
// Class 5 (LTCG custom-register live-ins / callees), excluded by the standard
// ABI filter (~291 of 341 functions):
//   * ~20x 67..80 B `push ebx; mov ebx,[esp+8]; push ebp; ...; mov esi,eax`
//     (e.g. 0x004037f0, 0x00429d20): EAX=begin live-in; first differing insn
//     `mov esi, eax` vs standard-ABI `mov esi, [esp+4]`.
//   * 5x 42..49 B constructor-like `mov [eax], ecx` (0x0049e700, 0x004acac0,
//     0x004b99c0, 0x004ed550, 0x004d1290, 0x00506280): EAX=sret/out live-in.
//   * 9x 31..51 B zero-initialized 1-byte struct forwarders (0x0042f2e0,
//     0x00438dd0, 0x0047e180, 0x004809a0, 0x00480a50, 0x00480bf0, 0x00480d20,
//     0x00458fa0, 0x0045f480): callees take custom-register arguments.
//   * 12x 89..95 B aligned-frame wrappers with `call *[0xbeb5ac]` (0x004128f0,
//     0x004745b0, 0x0048a8f0, ..., 0x004a7a00): callee reads EDI live-in.
//   * 0x0056adb0 / 0x0056afe0 call FUN_0056ad50 with EAX=size, EDI=allocator.
//   * 0x004f02b0 / 0x004f04e0 / 0x004f0620 call FUN_004f0400 (ESI/EDI live-ins).
//   * 0x00467150 / 0x004a4710 pass EDX live-in to vsprintf_s wrapper.
//   * 0x00409ca0 / 0x0042e8d0 / 0x0045e260 / 0x004bbea0 call LTCG-ABI helpers.
//   * 0x00458150..0x00458410 (5x 176 B): clean entry ABI and 57.2% probe;
//     first differing instruction `mov ebx, [esp+8]` (target) vs
//     `mov ebx, [_g_ccc4ac]` (base, C2 hoisted the context load and paired
//     loads into EBP, swapping i/EDX and off/ECX). Register/schedule wall.
//   * 0x004e2750 / 0x004ea4b0 / 0x004bcdf0 (62..70 B): dead double store
//     `mov [esp+0xc], eax; mov [esp+0xc], ecx` to one home slot; DSE removes it.
//   * 0x0045eaf0 / 0x0045f9a0 / 0x00460830 (60..65 B): 83.6% probe; first
//     differing instruction `push ebp; mov ebp, [esp+0x14]` hoisted into the
//     entry block before `cmp ebx, [esp+0x10]` (target) vs after the `je`
//     (base). LTCG prologue-hoisting residue.
//   * 0x00415770 / 0x00416250 / 0x004163b0 / 0x004342d0 / 0x00469cb0 /
//     0x0046aba0 (6x 67 B): 90.6% probe; first differing instruction
//     `mov edx, [eax]` hoisted before `sub esp, 8` (target) vs
//     `mov eax, [eax]` after `push eax` (base), plus `lea eax,[esp+0x10]`
//     vs `lea edx,[esp+0x10]` and `mov ecx,[g]` vs `mov eax,[g]` for
//     operator_delete. Register/schedule wall.
//   * 0x004f2ab0 (122 B): 89.6% probe; first differing instruction
//     `mov ebp, [esp+0x10]` hoisted into the entry block (target) vs
//     `mov ebp, [esp+0x18]` inside the loop block (base), plus loop-tail
//     `inc esi; add eax, edx; add edi, 0xc` scheduling. Same LTCG
//     prologue-hoisting residue.
