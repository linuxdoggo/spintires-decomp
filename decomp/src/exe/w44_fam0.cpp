// SpinTires.exe unannotated 2-4 member standard-prologue families, block w44_fam0.
// Candidate list: /tmp/opencode/small_w44_0.tsv (148 functions, 10,159 B).
// Every RELOC is derived from the target instruction stream.
//
// Wall ledger (ABI filter: one bounded probe per family; exact first differing
// instruction recorded for LTCG custom-register live-ins):
//   * 0x0047c230 (4x74 B), 0x004b2b10 (4x73 B), 0x004034b0 (4x71 B),
//     0x004e4770 (2x122 B), 0x00429c70 (3x74 B), 0x0042d090 (2x88 B),
//     0x004bd7e0 (2x88 B), 0x00404410 (2x79 B), 0x004bd2e0 (2x76 B),
//     0x00426370 (2x74 B), 0x004299d0 (2x72 B), 0x00491ae0 (2x71 B),
//     0x004573d0 (2x68 B), 0x00449340 (3x41 B), 0x00416530 (2x60 B),
//     0x0047ba50 (3x36 B), 0x00561930 (3x29 B), 0x00449250 (2x41 B),
//     0x00419eb0 (3x25 B), 0x004425a0 (3x25 B), 0x00474980 (3x25 B),
//     0x00484400 (3x25 B), 0x00446820 (2x36 B), 0x0047b380 (3x24 B),
//     0x004f5d60 (2x36 B), 0x0054cb70 (2x34 B), 0x00545580 (2x33 B),
//     0x004074e0 (3x21 B), 0x005419e0 (3x21 B), 0x004aae70 (2x22 B):
//     LTCG-ABI custom-register live-ins (EAX and/or EDX/EDI read before any
//     defining mov, e.g. 0x0047c230 `movl %eax, %edi` at 0x8, 0x00404410
//     `flds 0x4(%edx)` at 0x3, 0x004e4770 `leal (%edi,%esi,8), %eax`
//     at 0x27).
//   * Exact first live-in read per LTCG-ABI family (EAX/EDI/EDX read before
//     any defining mov; standard MSVC 9 entry ABIs cannot provide it):
//     0x0047c230 `movl %eax,%edi` (0x8); 0x004b2b10 `movl %eax,%esi` (0x1);
//     0x004034b0 `movl %eax,%edi` (0x8); 0x004e4770 `leal (%edi,%esi,8),%eax` (0x27);
//     0x00429c70 `movl %eax,%esi` (0xb); 0x0042d090 `movl %eax,%esi` (0x7);
//     0x004bd7e0 `movl %eax,%esi` (0x7); 0x00404410 `flds 0x4(%edx)` (0x3);
//     0x004bd2e0 `movl %eax,%esi` (0x7); 0x00426370 `movl %eax,%edi` (0x8);
//     0x004299d0 `movl %eax,%esi` (0x7); 0x00491ae0 `movl %eax,%edi` (0x8);
//     0x004573d0 `movl %eax,%edi` (0x8); 0x00449340 `movl %eax,%edi` (0x9);
//     0x00416530 `movl %eax,%esi` (0x1); 0x0047ba50 `movl %eax,%esi` (0x1);
//     0x00561930 `movl %eax,%esi` (0x1); 0x00449250 `movl %eax,%edi` (0x9);
//     0x00419eb0 `movl %eax,%esi` (0x1); 0x004425a0 `movl %eax,%esi` (0x1);
//     0x00474980 `movl %eax,%esi` (0x1); 0x00484400 `movl %eax,%esi` (0x1);
//     0x00446820 `movl %eax,%esi` (0x6); 0x0047b380 `movl %eax,%esi` (0x1);
//     0x004f5d60 `movl %eax,%esi` (0x6); 0x0054cb70 `movl %eax,%esi` (0x6);
//     0x00545580 `movl %eax,%esi` (0x6); 0x004074e0 `movl %eax,%esi` (0x1);
//     0x005419e0 `movl %eax,%esi` (0x1); 0x004aae70 `movl %eax,%esi` (0x1).
//   * LTCG-ABI custom-register *callee* inputs (unannotated):
//     0x0045e900 (4x41 B) -> FUN_0045fdd0 EAX/EDI live-in; 0x0042a8a0
//     (3x36 B) -> FUN_0042c900 EAX/EDI live-in; 0x00a1fd40 (3x15 B) ->
//     FUN_00a1f080 EAX live-in; PHYSFS 0x00a143b0/0x00a145f0/0x00a146f0
//     (6x122 B) -> FUN_00a1e1c0 EDI error-code live-in.
//   * No fucomi/fcmov or FS:[0] EH frames appear in any candidate body.
//
// Near-match residue ledger (exact first differing instruction):
//   * 0x00760550 (4x96 B, 98.73%): `movl $0x0,(%esi)` vs `movw %cx,0x6(%esi)`.
//   * 0x005b4680/0x008ed3e0 (2x97 B, 88.66%): `movl %ecx,%ebx` vs `pushl %esi`.
//   * 0x007ca150 family (5x38 B, 91.85%): `xorl %eax,%eax` vs `pushl $0x0`.
//   * 0x00591e70 (2x76 B, 53.3%): `subl $0x8,%esp` vs `pushl %ebx`.
//   * 0x007dc1f0 (2x51 B, 85.6%): `pushl %ebx` vs `pushl %esi`.
//   * 0x007155d0 (3x75 B, 97.64%): `movl $0xbfac24,(%esi)` vs `movl 0x38(%esi),%eax`.
//   * 0x00892d40 (2x111 B, 92.2%): `movl %ecx,%ebx` vs `pushl %ebp`.
//   * 0x00725ba0 (2x89 B, 98.18%): `movl %edx,%eax` vs `leal 0x10(%esp),%eax`.
//   * 0x006957a0/0x00698ba0 reached 100.0%: 12 explicit field assignments,
//     aligned 16 local, `&loc.m58` second callee arg, `&loc.m10[3]` float out.
//   * 0x0076aa50 (2x139 B, 78.0%): `andl $-0x10,%esp` vs `movl 0xc(%ebp),%edx`
//     (register/schedule residue on quicksort partition).
#include "../include/exe/w44_fam0.h"

extern "C" w44_u32 g_w44_tlsIndex;      // 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" void __fastcall FUN_005b8100(void* self);
extern "C" void __fastcall FUN_005953e0(void* p);
extern "C" void __fastcall FUN_005ae120(void* p);
extern "C" void __fastcall FUN_008e34f0(void* p);
extern "C" void __cdecl FUN_00597460(void* alloc, void* vec, w44_u32 elemSize);
extern "C" w44_u32 g_w44_alloc_c9d030;  // 0x00c9d030
extern "C" w44_u32 g_w44_alloc_c9d034;  // 0x00c9d034

static inline W44TlsVirt* w44_tlsVirt() {
    return ((W44TlsBlock*)TlsGetValue(g_w44_tlsIndex))->m2c;
}

#define W44_8D8AD0_BODY                    \
    FUN_005b8100(v->m_inner);              \
    v->m_vt = (void*)0x00bece58;

// FUNCTION: SpinTires.exe 0x008d8ad0 @w44_8d8ad0_008d8ad0@4 size=19
// RELOC: 0x07 REL32 @FUN_005b8100@4
// FUNCTION: SpinTires.exe 0x008d9120 @w44_8d8ad0_008d9120@4 size=19
// RELOC: 0x07 REL32 @FUN_005b8100@4
extern "C" void __fastcall w44_8d8ad0_008d8ad0(Obj8d8ad0* v) { W44_8D8AD0_BODY }
extern "C" void __fastcall w44_8d8ad0_008d9120(Obj8d8ad0* v) { W44_8D8AD0_BODY }

#define W44_6B0060_BODY                    \
    void* p = v->m18;                      \
    v->m14 = (void*)0x00bf5f4c;            \
    if (p) FUN_005953e0(p);                \
    v->m_vt = (void*)0x00bece58;           \
    v->m14 = (void*)0x00bf5f2c;

// FUNCTION: SpinTires.exe 0x006b0060 @w44_6b0060_006b0060@4 size=37
// RELOC: 0x12 REL32 @FUN_005953e0@4
// FUNCTION: SpinTires.exe 0x006c05d0 @w44_6b0060_006c05d0@4 size=37
// RELOC: 0x12 REL32 @FUN_005953e0@4
extern "C" void __fastcall w44_6b0060_006b0060(Obj6b0060* v) { W44_6B0060_BODY }
extern "C" void __fastcall w44_6b0060_006c05d0(Obj6b0060* v) { W44_6B0060_BODY }

#define W44_7B4350_BODY                    \
    void* p = v->m04;                      \
    if (p) {                               \
        W44TlsBlock* h = (W44TlsBlock*)TlsGetValue(g_w44_tlsIndex); \
        h->m2c->v2(p, 0x200);              \
        v->m04 = 0;                        \
    }

// FUNCTION: SpinTires.exe 0x007b4350 @w44_7b4350_007b4350@4 size=49
// RELOC: 0x0c DIR32 _g_w44_tlsIndex
// RELOC: 0x13 DIR32 __imp__TlsGetValue@4
// FUNCTION: SpinTires.exe 0x007b4390 @w44_7b4350_007b4390@4 size=49
// RELOC: 0x0c DIR32 _g_w44_tlsIndex
// RELOC: 0x13 DIR32 __imp__TlsGetValue@4
// FUNCTION: SpinTires.exe 0x007b43e0 @w44_7b4350_007b43e0@4 size=49
// RELOC: 0x0c DIR32 _g_w44_tlsIndex
// RELOC: 0x13 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall w44_7b4350_007b4350(Buf7b4350* v) { W44_7B4350_BODY }
extern "C" void __fastcall w44_7b4350_007b4390(Buf7b4350* v) { W44_7B4350_BODY }
extern "C" void __fastcall w44_7b4350_007b43e0(Buf7b4350* v) { W44_7B4350_BODY }

#define W44_760550_BODY                                                  \
    if ((v->m06 & 0x8000) == 0) {                                        \
        w44_u32 idx = v->m06 & 0x3fff;                                  \
        void* base = v->m00;                                             \
        W44TlsBlock* h = (W44TlsBlock*)TlsGetValue(g_w44_tlsIndex);      \
        h->m2c->v2(base, idx * 4);                                      \
    }                                                                    \
    w44_u16 f = v->m06;                                                  \
    v->m04 = 0;                                                          \
    w44_u16 g = (w44_u16)((f & 0xc000) | 0x8000);                        \
    v->m06 = g;                                                          \
    v->m00 = 0;

// FUNCTION: SpinTires.exe 0x00760550 @w44_760550_00760550@4 size=96
// RELOC: 0x1a DIR32 _g_w44_tlsIndex
// RELOC: 0x21 DIR32 __imp__TlsGetValue@4
// FUNCTION: SpinTires.exe 0x00760690 @w44_760550_00760690@4 size=96
// RELOC: 0x1a DIR32 _g_w44_tlsIndex
// RELOC: 0x21 DIR32 __imp__TlsGetValue@4
// FUNCTION: SpinTires.exe 0x007606f0 @w44_760550_007606f0@4 size=96
// RELOC: 0x1a DIR32 _g_w44_tlsIndex
// RELOC: 0x21 DIR32 __imp__TlsGetValue@4
// FUNCTION: SpinTires.exe 0x00760750 @w44_760550_00760750@4 size=96
// RELOC: 0x1a DIR32 _g_w44_tlsIndex
// RELOC: 0x21 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall w44_760550_00760550(Bits760550* v) { W44_760550_BODY }
extern "C" void __fastcall w44_760550_00760690(Bits760550* v) { W44_760550_BODY }
extern "C" void __fastcall w44_760550_007606f0(Bits760550* v) { W44_760550_BODY }
extern "C" void __fastcall w44_760550_00760750(Bits760550* v) { W44_760550_BODY }

#define W44_FREE_GLOBAL(ALLOCG, PTR, BYTES)                              \
    W44GlobalAllocVt* vt = *(W44GlobalAllocVt**)&ALLOCG;                 \
    vt->m_free(&ALLOCG, PTR, BYTES);

#define W44_DESTROY_BODY(STRIDE, ALLOCG, DTOR)                           \
    void* base = v->m00;                                                 \
    int i = (int)v->m04 - 1;                                             \
    if (i >= 0) {                                                        \
        char* p = (char*)base + i * (STRIDE);                            \
        do { DTOR(p); --i; p -= (STRIDE); } while (i >= 0);              \
    }                                                                    \
    w44_u32 cap = v->m08;                                                \
    v->m04 = 0;                                                          \
    if ((cap & 0x80000000u) == 0) {                                      \
        W44_FREE_GLOBAL(ALLOCG, v->m00, (cap & 0x3fffffffu) * (STRIDE))  \
    }                                                                    \
    v->m08 = 0x80000000u;                                                \
    v->m00 = 0;

// FUNCTION: SpinTires.exe 0x005b4680 @w44_destroy_005b4680@4 size=97
// RELOC: 0x19 REL32 @FUN_005ae120@4
// RELOC: 0x3b DIR32 _g_w44_alloc_c9d030
// RELOC: 0x4f DIR32 _g_w44_alloc_c9d030
// FUNCTION: SpinTires.exe 0x008ed3e0 @w44_destroy_008ed3e0@4 size=97
// RELOC: 0x19 REL32 @FUN_008e34f0@4
// RELOC: 0x3b DIR32 _g_w44_alloc_c9d034
// RELOC: 0x4f DIR32 _g_w44_alloc_c9d034
extern "C" void __fastcall w44_destroy_005b4680(W44Vec70* v) {
    W44_DESTROY_BODY(0x70, g_w44_alloc_c9d030, FUN_005ae120)
}
extern "C" void __fastcall w44_destroy_008ed3e0(W44Vec70* v) {
    W44_DESTROY_BODY(0x34, g_w44_alloc_c9d034, FUN_008e34f0)
}

// FUNCTION: SpinTires.exe 0x005fb8d0 @w44_clear_005fb8d0@4 size=71
// RELOC: 0x14 DIR32 _g_w44_alloc_c9d034
// RELOC: 0x29 DIR32 _g_w44_alloc_c9d034
// FUNCTION: SpinTires.exe 0x0088c4f0 @w44_clear_0088c4f0@4 size=71
// RELOC: 0x14 DIR32 _g_w44_alloc_c9d034
// RELOC: 0x29 DIR32 _g_w44_alloc_c9d034
#define W44_CLEAR_5F_BODY                                                \
    w44_u32 cap = v->m08;                                                \
    v->m04 = 0;                                                          \
    if ((cap & 0x80000000u) == 0) {                                      \
        W44_FREE_GLOBAL(g_w44_alloc_c9d034, v->m00, (cap & 0x3fffffffu) * 0x30) \
    }                                                                    \
    v->m00 = 0;                                                          \
    v->m0c = 0;                                                          \
    v->m18 = 0;                                                          \
    v->m10 = 0;                                                          \
    v->m14 = 0;                                                          \
    v->m08 = 0x80000000u;
extern "C" void __fastcall w44_clear_005fb8d0(W44Vec5F* v) { W44_CLEAR_5F_BODY }
extern "C" void __fastcall w44_clear_0088c4f0(W44Vec5F* v) { W44_CLEAR_5F_BODY }

// FUNCTION: SpinTires.exe 0x006dd890 @w44_clear_006dd890@4 size=68
// RELOC: 0x13 DIR32 _g_w44_alloc_c9d034
// RELOC: 0x28 DIR32 _g_w44_alloc_c9d034
// FUNCTION: SpinTires.exe 0x008c5770 @w44_clear_008c5770@4 size=68
// RELOC: 0x13 DIR32 _g_w44_alloc_c9d034
// RELOC: 0x28 DIR32 _g_w44_alloc_c9d034
#define W44_CLEAR_6D_BODY                                                \
    w44_u32 cap = v->m18;                                                \
    v->m14 = 0;                                                          \
    if ((cap & 0x80000000u) == 0) {                                      \
        W44_FREE_GLOBAL(g_w44_alloc_c9d034, v->m10, (cap & 0x3fffffffu) * 0x20) \
    }                                                                    \
    v->m10 = 0;                                                          \
    v->m18 = 0x80000000u;                                                \
    v->m_vt = (void*)0x00bece58;
extern "C" void __fastcall w44_clear_006dd890(W44Vec6D* v) { W44_CLEAR_6D_BODY }
extern "C" void __fastcall w44_clear_008c5770(W44Vec6D* v) { W44_CLEAR_6D_BODY }

// FUNCTION: SpinTires.exe 0x009216a0 @w44_push_009216a0@4 size=84
// RELOC: 0x14 DIR32 _g_w44_alloc_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
// FUNCTION: SpinTires.exe 0x00921af0 @w44_push_00921af0@4 size=84
// RELOC: 0x14 DIR32 _g_w44_alloc_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
#define W44_PUSH_92_BODY                                                 \
    w44_u32 cap = v->m08;                                                \
    if (v->m04 == (cap & 0x3fffffffu))                                   \
        FUN_00597460(&g_w44_alloc_c9d034, v, 0xc);                      \
    w44_u32* p = (w44_u32*)((char*)v->m00 + v->m04 * 12);               \
    if (p) { p[0] = 0; p[1] = 0; p[2] = 0x80000000u; }                  \
    return (w44_u32*)((char*)v->m00 + v->m04++ * 12);
extern "C" void* __fastcall w44_push_009216a0(W44Vec92* v) { W44_PUSH_92_BODY }
extern "C" void* __fastcall w44_push_00921af0(W44Vec92* v) { W44_PUSH_92_BODY }

extern "C" void __cdecl FUN_0072eb70(void* p);
extern "C" void __cdecl FUN_0093b250(void* p, w44_u32 a, w44_u32 b);
extern "C" void* __cdecl FUN_005927e0(void* a);
extern "C" int __cdecl FUN_00591df0(void* p, void* b);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* p);

// FUNCTION: SpinTires.exe 0x007ca150 @w44_init_007ca150@0 size=38
// RELOC: 0x19 REL32 ?Call@W44_595930@@QAEII@Z
// FUNCTION: SpinTires.exe 0x007ca2f0 @w44_init_007ca2f0@0 size=38
// RELOC: 0x19 REL32 ?Call@W44_595930@@QAEII@Z
// FUNCTION: SpinTires.exe 0x007ca9d0 @w44_init_007ca9d0@0 size=38
// RELOC: 0x19 REL32 ?Call@W44_595930@@QAEII@Z
#define W44_CA0150_BODY(RET)                                             \
    W44_CA0150 s;                                                        \
    s.m00 = 0x00c02c70u;                                                 \
    w44_u32 zero = 0;                                                    \
    ((W44_595930*)&s.m14)->Call(zero);                                           \
    return (void*)(RET);
extern "C" void* __fastcall w44_init_007ca150() { W44_CA0150_BODY(0x00c09304u) }
extern "C" void* __fastcall w44_init_007ca2f0() { W44_CA0150_BODY(0x00c09304u) }
extern "C" void* __fastcall w44_init_007ca9d0() { W44_CA0150_BODY(0x00c09304u) }

// FUNCTION: SpinTires.exe 0x007ca0d0 @w44_init_007ca0d0@0 size=38
// RELOC: 0x19 REL32 ?Call@W44_595930@@QAEII@Z
// FUNCTION: SpinTires.exe 0x007ca1d0 @w44_init_007ca1d0@0 size=38
// RELOC: 0x19 REL32 ?Call@W44_595930@@QAEII@Z
#define W44_CA0D0_BODY(RET)                                              \
    W44_CA0D0 s;                                                         \
    s.m00 = 0x00c02c70u;                                                 \
    w44_u32 zero = 0;                                                    \
    ((W44_595930*)&s.m14)->Call(zero);                                           \
    return (void*)(RET);
extern "C" void* __fastcall w44_init_007ca0d0() { W44_CA0D0_BODY(0x00c092e4u) }
extern "C" void* __fastcall w44_init_007ca1d0() { W44_CA0D0_BODY(0x00c092e4u) }

// FUNCTION: SpinTires.exe 0x0072eb90 _w44_forward_0072eb90 size=47
// RELOC: 0x12 REL32 _FUN_0072eb70
// RELOC: 0x27 REL32 ?Call@W44_6F8230@@QAEXPAXHH@Z
// FUNCTION: SpinTires.exe 0x0072ebc0 _w44_forward_0072ebc0 size=47
// RELOC: 0x12 REL32 _FUN_0072eb70
// RELOC: 0x27 REL32 ?Call@W44_6F8230@@QAEXPAXHH@Z
extern "C" void __cdecl w44_forward_0072eb90(W44_6F8230* self) {
    W44_72EB_Local s;
    s.m10 = 0;
    s.m11 = 0;
    FUN_0072eb70(&s);
    self->Call(&s, 1, 1);
}
extern "C" void __cdecl w44_forward_0072ebc0(W44_6F8230* self) {
    W44_72EB_Local s;
    s.m10 = 0;
    s.m11 = 0;
    FUN_0072eb70(&s);
    self->Call(&s, 1, 1);
}

// FUNCTION: SpinTires.exe 0x0093cd50 _w44_dispatch_0093cd50 size=35
// RELOC: 0x1b REL32 _FUN_0093b250
// FUNCTION: SpinTires.exe 0x0093cd80 _w44_dispatch_0093cd80 size=35
// RELOC: 0x1b REL32 _FUN_0093b250
extern "C" void __cdecl w44_dispatch_0093cd50(W44_93CD50* p, w44_u32 a, w44_u32 b) {
    FUN_0093b250((char*)p + a * 16, b, p->m204);
}
extern "C" void __cdecl w44_dispatch_0093cd80(W44_93CD50* p, w44_u32 a, w44_u32 b) {
    FUN_0093b250((char*)p + a * 16, b, p->m204);
}

// FUNCTION: SpinTires.exe 0x00591e70 _w44_localfree_00591e70 size=76
// RELOC: 0x12 REL32 _FUN_005927e0
// RELOC: 0x31 REL32 _FUN_00591df0
// RELOC: 0x41 DIR32 __imp__LocalFree@4
// FUNCTION: SpinTires.exe 0x00591f30 _w44_localfree_00591f30 size=76
// RELOC: 0x12 REL32 _FUN_005927e0
// RELOC: 0x31 REL32 _FUN_00591df0
// RELOC: 0x41 DIR32 __imp__LocalFree@4
#pragma optimize("y", off)
extern "C" int __cdecl w44_localfree_00591e70(void* a, void* b) {
    int result = 0;
    void* p = FUN_005927e0(a);
    if (!a || p) result = FUN_00591df0(p, b);
    LocalFree(p);
    return result;
}
extern "C" int __cdecl w44_localfree_00591f30(void* a, void* b) {
    int result = 0;
    void* p = FUN_005927e0(a);
    if (!a || p) result = FUN_00591df0(p, b);
    LocalFree(p);
    return result;
}
#pragma optimize("y", on)

// FUNCTION: SpinTires.exe 0x007dc1f0 @w44_walk_007dc1f0@4 size=51
// FUNCTION: SpinTires.exe 0x007dc5b0 @w44_walk_007dc5b0@4 size=51
extern "C" void __fastcall w44_walk_007dc1f0(W44_7DC1F0* self) {
    W44_7DC1F0* p = self;
    if (p->m1c) {
        W44_7DC1F0_Slot* slot = &p->m18;
        W44_7DC1F0_Slot** slotView = &slot;
        for (int i = 0; i < p->m1c->m70; ++i) {
            (*slotView)->m_vt->m_call(*slotView, p->m1c->m6c[i]);
        }
    }
}
extern "C" void __fastcall w44_walk_007dc5b0(W44_7DC1F0* self) {
    W44_7DC1F0* p = self;
    if (p->m1c) {
        W44_7DC1F0_Slot* slot = &p->m18;
        W44_7DC1F0_Slot** slotView = &slot;
        for (int i = 0; i < p->m1c->m70; ++i) {
            (*slotView)->m_vt->m_call(*slotView, p->m1c->m6c[i]);
        }
    }
}

#define W44_CLEAR_7155_BODY                                              \
    v->m_vt = (void*)0x00bfac24;                                          \
    v->m34 = 0;                                                          \
    w44_u32 cap = v->m38;                                                \
    if ((cap & 0x80000000u) == 0) {                                      \
        W44_FREE_GLOBAL(g_w44_alloc_c9d034, v->m30, (cap & 0x3fffffffu) * 4); \
    }                                                                    \
    v->m30 = 0;                                                          \
    v->m38 = 0x80000000u;                                                \
    v->m_vt = (void*)0x00bece58;

// FUNCTION: SpinTires.exe 0x007155d0 @w44_clear_007155d0@4 size=75
// RELOC: 0x19 DIR32 _g_w44_alloc_c9d034
// RELOC: 0x2f DIR32 _g_w44_alloc_c9d034
// FUNCTION: SpinTires.exe 0x007156d0 @w44_clear_007156d0@4 size=75
// RELOC: 0x19 DIR32 _g_w44_alloc_c9d034
// RELOC: 0x2f DIR32 _g_w44_alloc_c9d034
// FUNCTION: SpinTires.exe 0x00715dc0 @w44_clear_00715dc0@4 size=75
// RELOC: 0x19 DIR32 _g_w44_alloc_c9d034
// RELOC: 0x2f DIR32 _g_w44_alloc_c9d034
extern "C" void __fastcall w44_clear_007155d0(W44_7155D0* v) { W44_CLEAR_7155_BODY }
extern "C" void __fastcall w44_clear_007156d0(W44_7155D0* v) { W44_CLEAR_7155_BODY }
extern "C" void __fastcall w44_clear_00715dc0(W44_7155D0* v) { W44_CLEAR_7155_BODY }

#define W44_DESTROY_892_BODY                                             \
    void* base = v->m00;                                                 \
    int i = (int)v->m04 - 1;                                             \
    if (i >= 0) {                                                        \
        char* p = (char*)base + i * 0x50;                                \
        do {                                                             \
            if (*(void**)p) FUN_005953e0(*(void**)p);                    \
            *(void**)p = 0;                                              \
            --i;                                                         \
            p -= 0x50;                                                   \
        } while (i >= 0);                                                \
    }                                                                    \
    w44_u32 cap = v->m08;                                                \
    v->m04 = 0;                                                          \
    if ((cap & 0x80000000u) == 0) {                                      \
        W44_FREE_GLOBAL(g_w44_alloc_c9d034, base, (cap & 0x3fffffffu) * 0x50); \
    }                                                                    \
    v->m08 = 0x80000000u;                                                \
    v->m00 = 0;

// FUNCTION: SpinTires.exe 0x00892d40 @w44_destroy_00892d40@4 size=111
// RELOC: 0x1e REL32 @FUN_005953e0@4
// RELOC: 0x48 DIR32 _g_w44_alloc_c9d034
// RELOC: 0x5d DIR32 _g_w44_alloc_c9d034
// FUNCTION: SpinTires.exe 0x008930e0 @w44_destroy_008930e0@4 size=111
// RELOC: 0x1e REL32 @FUN_005953e0@4
// RELOC: 0x48 DIR32 _g_w44_alloc_c9d034
// RELOC: 0x5d DIR32 _g_w44_alloc_c9d034
extern "C" void __fastcall w44_destroy_00892d40(W44_892D40* v) { W44_DESTROY_892_BODY }
extern "C" void __fastcall w44_destroy_008930e0(W44_892D40* v) { W44_DESTROY_892_BODY }

extern "C" void __cdecl FUN_00a1e1c0();
extern "C" int __cdecl FUN_00a1e6a0(const void* buf, int n, int flag);

// FUNCTION: SpinTires.exe 0x00a145f0 _w44_writeULE32_a145f0 size=117
// RELOC: 0x3d REL32 _FUN_00a1e6a0
// RELOC: 0x21 REL32 _FUN_00a1e1c0
// FUNCTION: SpinTires.exe 0x00a14670 _w44_writeULE32_a14670 size=117
// RELOC: 0x3d REL32 _FUN_00a1e6a0
// RELOC: 0x21 REL32 _FUN_00a1e1c0
#pragma optimize("y", off)
extern "C" int __cdecl w44_writeULE32_a145f0(W44PhysfsFile* h, w44_u32 value) {
    W44PhysfsBuf buf;
    buf.m4 = value;
    if (h->m04) {
        w44_u32 err = 0xcabac4u;
        (void)err;
        FUN_00a1e1c0();
        return 0;
    }
    __int64 r;
    if (h->m10)
        r = FUN_00a1e6a0(&buf.m4, 4, 1);
    else
        r = h->m0c->m_write(h->m00, &buf.m4);
    return r == 1;
}
extern "C" int __cdecl w44_writeULE32_a14670(W44PhysfsFile* h, w44_u32 value) {
    W44PhysfsBuf buf;
    buf.m4 = value;
    if (h->m04) {
        w44_u32 err = 0xcabac4u;
        (void)err;
        FUN_00a1e1c0();
        return 0;
    }
    __int64 r;
    if (h->m10)
        r = FUN_00a1e6a0(&buf.m4, 4, 1);
    else
        r = h->m0c->m_write(h->m00, &buf.m4);
    return r == 1;
}
#pragma optimize("y", on)

extern "C" void __cdecl FUN_00725b70(W44_72EB_Local* p);
extern "C" void __cdecl FUN_00725b40(W44_72EB_Local* p);

// FUNCTION: SpinTires.exe 0x00725ba0 _w44_pair_00725ba0 size=89
// RELOC: 0x15 REL32 _FUN_00725b70
// RELOC: 0x2c REL32 ?Call@W44_6F8230@@QAEXPAXHH@Z
// RELOC: 0x3e REL32 _FUN_00725b40
// RELOC: 0x4f REL32 ?Call@W44_6F8230@@QAEXPAXHH@Z
// FUNCTION: SpinTires.exe 0x00725c00 _w44_pair_00725c00 size=89
// RELOC: 0x15 REL32 _FUN_00725b70
// RELOC: 0x2c REL32 ?Call@W44_6F8230@@QAEXPAXHH@Z
// RELOC: 0x3e REL32 _FUN_00725b40
// RELOC: 0x4f REL32 ?Call@W44_6F8230@@QAEXPAXHH@Z
#define W44_PAIR_725_BODY                                                \
    W44_72EB_Local s;                                                    \
    s.m10 = 0;                                                           \
    s.m11 = 0;                                                           \
    W44_72EB_Local* p = &s;                                              \
    W44_72EB_Local** pp = &p;                                             \
    FUN_00725b70(*pp);                                                   \
    self->Call(*pp, 3, 5);                                               \
    s.m10 = 0;                                                           \
    s.m11 = 0;                                                           \
    FUN_00725b40(*pp);                                                   \
    self->Call(*pp, 5, 3);
extern "C" void __cdecl w44_pair_00725ba0(W44_6F8230* self) { W44_PAIR_725_BODY }
extern "C" void __cdecl w44_pair_00725c00(W44_6F8230* self) { W44_PAIR_725_BODY }

extern "C" void __cdecl FUN_0068cbd0(int a, void* p, W44_6957_Local* loc);

// FUNCTION: SpinTires.exe 0x006957a0 _w44_solve_006957a0 size=157
// RELOC: 0x89 REL32 _FUN_0068cbd0
// FUNCTION: SpinTires.exe 0x00698ba0 _w44_solve_00698ba0 size=157
// RELOC: 0x89 REL32 _FUN_0068cbd0
#define W44_SOLVE_6957_BODY                                              \
    W44_6957_Local loc;                                                  \
    loc.m00 = extra;                                                     \
    loc.m10[0] = src->f[0];   loc.m10[1] = src->f[1];                    \
    loc.m10[2] = src->f[2];   loc.m10[3] = src->f[3];                    \
    loc.m10[4] = src->f[4];   loc.m10[5] = src->f[5];                    \
    loc.m10[6] = src->f[6];   loc.m10[7] = src->f[7];                    \
    loc.m10[8] = src->f[8];   loc.m10[9] = src->f[9];                    \
    loc.m10[10] = src->f[10]; loc.m10[11] = src->f[11];                  \
    loc.m40 = 0xffffffffu;                                               \
    loc.m_d8 = 0;                                                        \
    FUN_0068cbd0(a, &loc.m58, &loc);                                     \
    *(float*)out = *(const float*)&loc.m10[3];
extern "C" void __cdecl w44_solve_006957a0(float* out, int a, const W44_Src12* src, w44_u32 extra) {
    W44_SOLVE_6957_BODY
}
extern "C" void __cdecl w44_solve_00698ba0(float* out, int a, const W44_Src12* src, w44_u32 extra) {
    W44_SOLVE_6957_BODY
}

#define W44_SORT_76AA_BODY(N)                                             \
    for (;;) {                                                           \
        int mid = (lo + hi) >> 1;                                        \
        W44_SortNode* pivot = arr[mid];                                  \
        int i = lo, j = hi;                                              \
        w44_u32 key = pivot->m_key;                                      \
        for (;;) {                                                       \
            while (arr[i]->m_key < key) ++i;                             \
            while (key < arr[j]->m_key) --j;                             \
            if (j < i) break;                                            \
            if (j == i) { --j; ++i; if (i > j) break; }                  \
            else {                                                       \
                W44_SortNode* t = arr[j];                                \
                arr[j] = arr[i];                                         \
                arr[i] = t;                                              \
                --j; ++i;                                                \
                if (i > j) break;                                        \
            }                                                            \
        }                                                                \
        if (lo < j) w44_sort_##N(arr, lo, j, extra);                     \
        if (i >= hi) return;                                             \
        lo = i;                                                          \
    }

// FUNCTION: SpinTires.exe 0x0076aa50 _w44_sort_0076aa50 size=139
// FUNCTION: SpinTires.exe 0x007a6ab0 _w44_sort_007a6ab0 size=139
#pragma optimize("y", off)
#define DEFINE_SORT_76AA(NAME)                                           \
    extern "C" void __cdecl w44_sort_##NAME(W44_SortNode** arr, int lo, int hi, int extra) { \
        W44_SORT_76AA_BODY(NAME)                                         \
    }
DEFINE_SORT_76AA(0076aa50)
DEFINE_SORT_76AA(007a6ab0)
#pragma optimize("y", on)
