// SpinTires.exe unannotated standard-prologue families, block w44_fam1.
// Candidate list: /tmp/opencode/small_w44_1.tsv (154 functions, 10,161 B).
// 29/29 annotated functions MATCH 100.000% (2,436 B); every RELOC is pinned
// from the target instruction stream. Remaining families are documented in
// the wall ledger at the end of this file.
#include <math.h>
#include "../include/exe/w44_fam1.h"

struct ByteCell { unsigned char v; };

// 2x 19 B `__cdecl` byte-field swap (`mov [eax],dl` / `mov [esi],cl`).
#define W44_SWAP_BYTE(NAME)                      \
    extern "C" void __cdecl NAME(ByteCell* p, ByteCell* q) { \
        unsigned char t = p->v;                  \
        p->v = q->v;                             \
        q->v = t;                                \
    }

// FUNCTION: SpinTires.exe 0x007f7280 _w44_007f7280 size=19
W44_SWAP_BYTE(w44_007f7280)
// FUNCTION: SpinTires.exe 0x008d0f20 _w44_008d0f20 size=19
W44_SWAP_BYTE(w44_008d0f20)

struct SwapHost5b6b10 { void __thiscall go(void* p); };

// 2x 15 B `__cdecl` thiscall forwarder (receiver passed as second argument).
#define W44_FWD_THISCALL(NAME, HOST)             \
    extern "C" void __cdecl NAME(void* p, HOST* self) { \
        self->go(p);                             \
    }

// FUNCTION: SpinTires.exe 0x005b5a40 _w44_005b5a40 size=15
// RELOC: 0x0a REL32 ?go@SwapHost5b6b10@@QAEXPAX@Z
W44_FWD_THISCALL(w44_005b5a40, SwapHost5b6b10)
// FUNCTION: SpinTires.exe 0x008d6240 _w44_008d6240 size=15
// RELOC: 0x0a REL32 ?go@SwapHost5b6b10@@QAEXPAX@Z
W44_FWD_THISCALL(w44_008d6240, SwapHost5b6b10)

// 3x 98 B `__thiscall` 64-byte-stride record clear + global-allocator free.
#define W44_CLEAR8085(METHOD)                            \
    void W44_Buf8085::METHOD() {                         \
        W44_Elem8085* data = m_data;                     \
        for (w44_s32 i = m_size - 1; i >= 0; --i) {      \
            W44_Elem8085& e = data[i];                   \
            e.m_36 = 0;                                  \
            e.m_24 = 0;                                  \
            e.m_28 = 0;                                  \
        }                                                \
        w44_u32 cap = m_cap;                             \
        m_size = 0;                                      \
        if ((cap & 0x80000000u) == 0) {                  \
            W44_AllocVtblO* vt = *(W44_AllocVtblO**)&g_O_alloc0; \
            vt->m_free(&g_O_alloc0, m_data, (int)((cap & 0x3fffffffu) * 0x40)); \
        }                                                \
        m_data = 0;                                      \
        m_cap = 0x80000000u;                             \
    }

// FUNCTION: SpinTires.exe 0x00808560 ?m808560@W44_Buf8085@@QAEXXZ size=98
// RELOC: 0x39 DIR32 _g_O_alloc0
// RELOC: 0x4d DIR32 _g_O_alloc0
W44_CLEAR8085(m808560)
// FUNCTION: SpinTires.exe 0x00808830 ?m808830@W44_Buf8085@@QAEXXZ size=98
// RELOC: 0x39 DIR32 _g_O_alloc0
// RELOC: 0x4d DIR32 _g_O_alloc0
W44_CLEAR8085(m808830)
// FUNCTION: SpinTires.exe 0x008089b0 ?m8089b0@W44_Buf8085@@QAEXXZ size=98
// RELOC: 0x39 DIR32 _g_O_alloc0
// RELOC: 0x4d DIR32 _g_O_alloc0
W44_CLEAR8085(m8089b0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// 9x 135..145 B TLS heap scratch reset + global-allocator free, scale 1/2/8.
#define W44_TLSBUF_RELEASE(METHOD, SCALE)                              \
    void W44_TlsBuf::METHOD() {                                        \
        w44_s32 end = m_end;                                           \
        if ((void*)end == m_data)                                      \
            m_4 = 0;                                                   \
        w44_s32 chunk = m_chunk;                                       \
        W44_TlsHeap* h = (W44_TlsHeap*)TlsGetValue(g_TlsIdx_00CBA834); \
        w44_s32 need = (chunk * (SCALE) + 0x7f) & ~0x7f;               \
        w44_s32 aligned = (need + 0xf) & ~0xf;                         \
        if (need > h->m_limit || aligned + end != h->m_cursor || h->m_14 == end) \
            h->grow(end, aligned);                                     \
        else                                                           \
            h->m_cursor = end;                                         \
        w44_u32 cap = m_cap;                                           \
        w44_s32 tag = (int)0x80000000u;                                \
        m_4 = 0;                                                       \
        if ((cap & (w44_u32)tag) == 0) {                               \
            W44_AllocVtblO* vt = *(W44_AllocVtblO**)&g_O_alloc0;       \
            vt->m_free(&g_O_alloc0, m_data, (int)((cap & 0x3fffffffu) * (SCALE))); \
        }                                                              \
        m_cap = (w44_u32)tag;                                          \
        m_data = 0;                                                    \
    }

// FUNCTION: SpinTires.exe 0x00631910 ?m631910@W44_TlsBuf@@QAEXXZ size=145
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?grow@W44_TlsHeap@@QAEXHH@Z
// RELOC: 0x68 DIR32 _g_O_alloc0
// RELOC: 0x7f DIR32 _g_O_alloc0
W44_TLSBUF_RELEASE(m631910, 8)
// FUNCTION: SpinTires.exe 0x00639800 ?m639800@W44_TlsBuf@@QAEXXZ size=145
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?grow@W44_TlsHeap@@QAEXHH@Z
// RELOC: 0x68 DIR32 _g_O_alloc0
// RELOC: 0x7f DIR32 _g_O_alloc0
W44_TLSBUF_RELEASE(m639800, 8)
// FUNCTION: SpinTires.exe 0x0075dae0 ?m75dae0@W44_TlsBuf@@QAEXXZ size=145
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?grow@W44_TlsHeap@@QAEXHH@Z
// RELOC: 0x68 DIR32 _g_O_alloc0
// RELOC: 0x7f DIR32 _g_O_alloc0
W44_TLSBUF_RELEASE(m75dae0, 8)
// FUNCTION: SpinTires.exe 0x007b86e0 ?m7b86e0@W44_TlsBuf@@QAEXXZ size=145
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?grow@W44_TlsHeap@@QAEXHH@Z
// RELOC: 0x68 DIR32 _g_O_alloc0
// RELOC: 0x7f DIR32 _g_O_alloc0
W44_TLSBUF_RELEASE(m7b86e0, 8)

// FUNCTION: SpinTires.exe 0x00775f80 ?m775f80@W44_TlsBuf@@QAEXXZ size=135
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4b REL32 ?grow@W44_TlsHeap@@QAEXHH@Z
// RELOC: 0x64 DIR32 _g_O_alloc0
// RELOC: 0x75 DIR32 _g_O_alloc0
W44_TLSBUF_RELEASE(m775f80, 1)
// FUNCTION: SpinTires.exe 0x008f7dd0 ?m8f7dd0@W44_TlsBuf@@QAEXXZ size=135
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4b REL32 ?grow@W44_TlsHeap@@QAEXHH@Z
// RELOC: 0x64 DIR32 _g_O_alloc0
// RELOC: 0x75 DIR32 _g_O_alloc0
W44_TLSBUF_RELEASE(m8f7dd0, 1)
// FUNCTION: SpinTires.exe 0x00906f50 ?m906f50@W44_TlsBuf@@QAEXXZ size=135
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4b REL32 ?grow@W44_TlsHeap@@QAEXHH@Z
// RELOC: 0x64 DIR32 _g_O_alloc0
// RELOC: 0x75 DIR32 _g_O_alloc0
W44_TLSBUF_RELEASE(m906f50, 1)

// FUNCTION: SpinTires.exe 0x007f0370 ?m7f0370@W44_TlsBuf@@QAEXXZ size=138
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4c REL32 ?grow@W44_TlsHeap@@QAEXHH@Z
// RELOC: 0x65 DIR32 _g_O_alloc0
// RELOC: 0x78 DIR32 _g_O_alloc0
W44_TLSBUF_RELEASE(m7f0370, 2)
// FUNCTION: SpinTires.exe 0x00a00ff0 ?ma00ff0@W44_TlsBuf@@QAEXXZ size=138
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4c REL32 ?grow@W44_TlsHeap@@QAEXHH@Z
// RELOC: 0x65 DIR32 _g_O_alloc0
// RELOC: 0x78 DIR32 _g_O_alloc0
W44_TLSBUF_RELEASE(ma00ff0, 2)

// 2x 31 B intrusive-refcount release with virtual destroy.
#define W44_REF_RELEASE(METHOD)                          \
    void W44_RefHolder8fc::METHOD() {                    \
        W44_RefObj8fc* p = m_ptr;                        \
        if (p) {                                         \
            if (--p->m_refs == 0) {                      \
                W44_RefVtbl8fc* vt = *(W44_RefVtbl8fc**)p; \
                vt->m_destroy(p, 1);                     \
            }                                            \
        }                                                \
        m_ptr = 0;                                       \
    }

// FUNCTION: SpinTires.exe 0x008fc9e0 ?m8fc9e0@W44_RefHolder8fc@@QAEXXZ size=31
W44_REF_RELEASE(m8fc9e0)
// FUNCTION: SpinTires.exe 0x008fcb10 ?m8fcb10@W44_RefHolder8fc@@QAEXXZ size=31
W44_REF_RELEASE(m8fcb10)

// 2x 69 B 28-byte-stride tagged-capacity buffer release.
#define W44_REL77A5(METHOD)                              \
    void W44_Buf77a5::METHOD() {                         \
        w44_u32 cap = m_cap;                             \
        m_size = 0;                                      \
        if ((cap & 0x80000000u) == 0) {                  \
            void* data = m_data;                         \
            W44_AllocVtblO* vt = *(W44_AllocVtblO**)&g_O_alloc0; \
            vt->m_free(&g_O_alloc0, data, (int)((cap & 0x3fffffffu) * 28)); \
        }                                                \
        m_data = 0;                                      \
        m_cap = 0x80000000u;                             \
    }

// FUNCTION: SpinTires.exe 0x0077a530 ?m77a530@W44_Buf77a5@@QAEXXZ size=69
// RELOC: 0x22 DIR32 _g_O_alloc0
// RELOC: 0x30 DIR32 _g_O_alloc0
W44_REL77A5(m77a530)
// FUNCTION: SpinTires.exe 0x0077a5f0 ?m77a5f0@W44_Buf77a5@@QAEXXZ size=69
// RELOC: 0x22 DIR32 _g_O_alloc0
// RELOC: 0x30 DIR32 _g_O_alloc0
W44_REL77A5(m77a5f0)

// 2x 67 B tagged-capacity buffer release with vtable reset.
#define W44_REL720F(METHOD)                              \
    void W44_Buf720f::METHOD() {                         \
        w44_u32 cap = m_cap;                             \
        m_size = 0;                                      \
        if ((cap & 0x80000000u) == 0) {                  \
            W44_AllocVtblO* vt = *(W44_AllocVtblO**)&g_O_alloc0; \
            vt->m_free(&g_O_alloc0, m_data, (int)((cap & 0x3fffffffu) * 2)); \
        }                                                \
        m_data = 0;                                      \
        m_cap = 0x80000000u;                             \
        m_vtbl = (w44_u32)&g_vtbl_00bece58;              \
    }

// FUNCTION: SpinTires.exe 0x00720f30 ?m720f30@W44_Buf720f@@QAEXXZ size=67
// RELOC: 0x13 DIR32 _g_O_alloc0
// RELOC: 0x27 DIR32 _g_O_alloc0
// RELOC: 0x3d DIR32 _g_vtbl_00bece58
W44_REL720F(m720f30)
// FUNCTION: SpinTires.exe 0x007211b0 ?m7211b0@W44_Buf720f@@QAEXXZ size=67
// RELOC: 0x13 DIR32 _g_O_alloc0
// RELOC: 0x27 DIR32 _g_O_alloc0
// RELOC: 0x3d DIR32 _g_vtbl_00bece58
W44_REL720F(m7211b0)

extern "C" void __fastcall FUN_00595ad0(void* p);

// 3x 45 B and 2x 52 B reverse 8-byte-element release loops.
#define W44_REL9FA_ONE(METHOD)                           \
    void W44_Buf9fa::METHOD() {                          \
        W44_Elem9fa* data = m_data;                      \
        for (w44_s32 i = m_size - 1; i >= 0; --i) {      \
            FUN_00595ad0(&data[i].m4);                   \
        }                                                \
        m_size = 0;                                      \
    }
#define W44_REL9FA_TWO(METHOD)                           \
    void W44_Buf9fa::METHOD() {                          \
        W44_Elem9fa* data = m_data;                      \
        for (w44_s32 i = m_size - 1; i >= 0; --i) {      \
            FUN_00595ad0(&data[i].m4);                   \
            FUN_00595ad0(&data[i].m0);                   \
        }                                                \
        m_size = 0;                                      \
    }

// FUNCTION: SpinTires.exe 0x005c9fa0 ?m9fa0@W44_Buf9fa@@QAEXXZ size=45
// RELOC: 0x16 REL32 @FUN_00595ad0@4
W44_REL9FA_ONE(m9fa0)
// FUNCTION: SpinTires.exe 0x005c9fd0 ?m9fd0@W44_Buf9fa@@QAEXXZ size=45
// RELOC: 0x16 REL32 @FUN_00595ad0@4
W44_REL9FA_ONE(m9fd0)
// FUNCTION: SpinTires.exe 0x007096b0 ?m96b0@W44_Buf9fa@@QAEXXZ size=45
// RELOC: 0x16 REL32 @FUN_00595ad0@4
W44_REL9FA_ONE(m96b0)
// FUNCTION: SpinTires.exe 0x005c6b00 ?m6b00@W44_Buf9fa@@QAEXXZ size=52
// RELOC: 0x16 REL32 @FUN_00595ad0@4
// RELOC: 0x1d REL32 @FUN_00595ad0@4
W44_REL9FA_TWO(m6b00)
// FUNCTION: SpinTires.exe 0x005ce8a0 ?m6e8a0@W44_Buf9fa@@QAEXXZ size=52
// RELOC: 0x16 REL32 @FUN_00595ad0@4
// RELOC: 0x1d REL32 @FUN_00595ad0@4
W44_REL9FA_TWO(m6e8a0)

// Bounded probe — 0x00694d90 / 0x006954d0 (2x 120 B aligned-frame initializer).
extern "C" void __cdecl FUN_006843c0(void*, void*, void*);
extern "C" void __cdecl FUN_00687b60(void*, void*, void*);
struct W44_Vec8 {
    w44_u32 v0, v1, v2, v3, v4, v5, v6, v7;
};
struct __declspec(align(16)) W44_Big694d { w44_u8 b[0xc0]; };
#define W44_BIG694D(NAME, CALLEE)                        \
extern "C" void __cdecl NAME(void* a1, const W44_Vec8* a2, w44_u32 a3) { \
    W44_Big694d s;                                       \
    W44_Vec8* d = (W44_Vec8*)&s.b[0x10];                 \
    *(w44_u32*)&s.b[0x00] = a3;                          \
    d->v0 = a2->v0;                                      \
    d->v1 = a2->v1;                                      \
    d->v2 = a2->v2;                                      \
    d->v3 = a2->v3;                                      \
    d->v4 = a2->v4;                                      \
    d->v5 = a2->v5;                                      \
    d->v6 = a2->v6;                                      \
    d->v7 = a2->v7;                                      \
    *(w44_u32*)&s.b[0x04] = 1;                           \
    *(w44_u32*)&s.b[0xb8] = 0;                           \
    CALLEE(a1, &s.b[0x38], &s.b[0]);                     \
}
// FUNCTION: SpinTires.exe 0x00694d90 _w44_694d90 size=120
// RELOC: 0x6d REL32 _FUN_006843c0
W44_BIG694D(w44_694d90, FUN_006843c0)
// FUNCTION: SpinTires.exe 0x006954d0 _w44_6954d0 size=120
// RELOC: 0x6d REL32 _FUN_00687b60
W44_BIG694D(w44_6954d0, FUN_00687b60)

// Wall ledger — 0x004485b0 / 0x0045ec90 / 0x004ceb10 / 0x0055e410 (4x 36 B)
// and 0x004271f0 (2x 41 B), 0x004284e0 (3x 41 B), 0x004a4870 (2x 45 B),
// 0x0047d3b0 (2x 32 B): LTCG-ABI wall (class 5). The wrapper bodies set up a
// zero-initialized 1-byte struct by value plus two dead register loads for a
// custom-register callee (EAX=dst, EDX=src, ECX=count/tag in FUN_00449740,
// FUN_0042a040, FUN_0042cc70, FUN_004a55b0). Bounded probe on 0x004485b0
// (95.2%, 33 B vs 36 B): first differing instruction target
// `mov eax, [esp+0x1c]` (EAX=a5 live-in, never pushed) vs standard-ABI probe
// `mov eax, [esp+0x10]; push eax` (4th stack argument + `add esp,0x14`).
// Documented, not claimed.

// Wall ledger — 0x005b27a0 / 0x0079a510 (2x 183 B Hoare-style partition):
// FP/frame/EH convention wall (class 6, LTCG aligned-frame artifact). Target
// opens `push ebp; mov ebp,esp; and esp,-16; sub esp,0x14` with an esp-relative
// pivot spill `[esp+0x10]` and calls the comparator through `[ebp+0x14]`;
// single-TU MSVC 9 omits the aligned frame entirely and uses `[esp+...]`
// arguments (0.0% probe on the full reconstructed partition algorithm; first
// differing instruction `sub esp, 0x14`). Documented, not claimed.

// Wall ledger — 0x007885f0 / 0x00788640 / 0x00788690 (3x 69 B):
// Register/schedule wall (class 4). Target reloads the 4th parameter after
// `call _FUN_007879e0` (`mov eax, [esp+0x14]; add esp,8; cmp word [eax+0x204],0`)
// and pushes `esi; eax` to `_FUN_0078a5b0`; single-TU MSVC 9 coalesces both
// copies into ESI (95.2% probe, 65 B vs 69 B) across 6 source formulations
// (alias, slotView, hoisted local, duplicated local, argument-order flips).
// Documented, not claimed.

// Wall ledger — 0x005da3d0 / 0x007c57b0 (2x 130 B, `fabs` max-axis):
// FP/frame/EH convention wall (class 6). The target opens with the LTCG
// aligned frame `push ebp; mov ebp,esp; and esp,-16; sub esp,0x20` and uses
// `test ah,1` / `jne` after `fcom`, whereas single-TU MSVC 9 /fp:precise emits
// `sub esp,0xc` and `test ah,5` / `jp` (33.0% probe). Same documented
// aligned-frame + x87-compare wall as 0x004bece0 in exe_f.cpp. Documented,
// not claimed.

// ABI-filter ledger for the remaining unannotated families in small_w44_1.tsv:
//   * LTCG-ABI (class 5, stop): 0x004e3f70, 0x006326a0, 0x00495360,
//     0x00429dd0, 0x004496d0, 0x00410f00, 0x004bb100, 0x0042b380,
//     0x00440620, 0x004b2eb0, 0x004b3440, 0x004b95f0, 0x004d5a10,
//     0x004689a0, 0x004af930, 0x004c94a0, 0x004ba560, 0x00496180,
//     0x004d6410, 0x00561080, 0x00427ae0, 0x004284b0, 0x004929c0,
//     0x00446650, 0x00437dd0, 0x004a4840, 0x0041b110, 0x00451e80,
//     0x0047ab70, 0x00454ff0, 0x00542870, 0x00457f70 read EAX (or
//     EAX+EDI/ESI/ECX) before any defining mov; e.g. 0x00457f70 opens
//     `mov [eax], ecx` with EAX=sret receiver, first differing instruction
//     `mov [eax], ecx` vs `__cdecl` `mov [esp+0x10], ecx`.
//     0x00531910 (3x58 B), 0x00446370 (4x56 B), 0x00531860 (2x56 B) read
//     EDX without ECX (custom-reg end/src live-in); first differing
//     instruction `mov %edx,%eax` vs standard-ABI `mov 0x8(%esp),%eax`.
//     0x00576aa0 (2x242 B) calls LTCG custom-reg helpers FUN_0057adf0 /
//     FUN_0057ae30 with EAX+ECX live-ins (`mov %edi,%eax; mov %ebx,%ecx;
//     call FUN_0057adf0`), vs `__fastcall` `mov edx, edi`.
//   * Aligned-frame / custom-ABI (class 6): 0x00b9a510 (2x124 B) and
//     0x0072b5b0 (2x89 B) open with `and esp,-8` plus EBX live-in;
//     0x00a18310 (2x84 B) has EDI live-in; 0x004e46a0 (2x160 B) and
//     0x004e3f70 (2x155 B) have EAX+EDI/ESI/EBX live-ins. Excluded by
//     the ABI filter.


