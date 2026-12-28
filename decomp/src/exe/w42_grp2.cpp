// exe/w42_grp2 — stratum report: 25 shape-identical unclaimed families in
// SpinTires.exe (/tmp/opencode/std_grp2.tsv: 666 functions, 28,422 B).
//
// ZERO functions are annotated here.  Every one of the 25 families is an
// LTCG-ABI wall under single-TU MSVC 9.0 SP1 (cl.exe 15.00.30729.01):
// the entry reads EAX/EDX/ESI/EDI as live-in custom registers (no standard
// __cdecl/__stdcall/__thiscall/__fastcall ABI defines them), or the body has
// a standard entry but calls an LTCG-outlined internal helper that consumes
// EAX/ECX/ESI/EDI register arguments.  PROJECT.md §5.5, §7 rule 2 and §10
// ("Proven walls") classify these as unclaimable in /c COFF mode.
//
// Bounded probe (representative 0x00402c60, 236 x 32 B = 7,552 B):
//   struct GuardObj { u32 m0,m1,m2,m_limit /*+0xc*/, m_ptr /*+0x10*/; };
//   __fastcall void Probe(GuardObj* obj, GuardOut* out) {
//       u32 p = obj->m_ptr; out->a = 0;
//       if (obj->m_limit > p) W42_Registrar_Call();
//       out->a = obj->m_ptr; out->b = p;
//   }
// with `// RELOC: 0x10 DIR32 __imp___invalid_parameter_noinfo` compiled to
// 20.0% (NOT a MATCH; probe evidence only).
// Wall class: LTCG-ABI (live-in EDI/ESI).  First differing instruction at
// 0x00402c60+0x1: target `8b 5f 10 mov ebx,dword ptr [edi+0x10]` vs cl's
// `56 push esi; 57 push edi; 8b f9 mov edi,ecx; 8b 5f 10 mov ebx,[edi+0x10]`.
// Standard __fastcall must spill and copy ECX/EDX into EDI/ESI (3 extra
// bytes); the target has EDI (receiver) and ESI (out pointer) live-in with no
// entry mov defining them.  Tail `mov [esi+4],ebx; mov eax,esi` confirms ESI.
//
// Wall ledger (VA | count x size = bytes | wall class | exact first differing
// instruction at the representative):
//
// 0x00402c60 | 236 x 32 = 7552 | LTCG-ABI (live-in EDI,ESI) |
//   +0x01 8b 5f 10 mov ebx,[edi+0x10]  (cl emits push esi; push edi;
//   mov edi,ecx; mov ebx,[edi+0x10] for __fastcall: EDI/ESI are live-in).
// 0x00403a30 |  99 x 32 = 3168 | LTCG-ABI (live-in EDX) |
//   +0x12 52 push edx  (EDX read before any definition; callee gets it on stack
//   by LTCG register protocol, not by __cdecl/__stdcall argument order).
// 0x00563dc0 |  14 x 183 = 2562 | LTCG-ABI (live-in EAX) |
//   +0x02 8b f0 mov esi,eax  (EAX receiver with no entry definition).
// 0x00419270 |  47 x 48 = 2256 | LTCG-ABI (live-in EAX) |
//   +0x03 8b 08 mov ecx,[eax]  (EAX `this` with no entry definition).
// 0x004931c0 |   7 x 241 = 1687 | LTCG-ABI (callee custom regs;
//   std::_Sort<int*,int*,int,Pr> with calls to _Unguarded_partition,
//   _Insertion_sort, make_heap, sort_heap) |
//   +0xd0 8b c7 / 8b cb mov eax,edi; mov ecx,ebx; e8 (call 0x00495e00)
//   (make_heap takes EAX=end, ECX=first, 1 stack arg comparator; single-TU
//   cl emits push ebx; push edi; push comparator; call; add esp,0xc).
//   Note: the entry itself is clean __cdecl and calls at +0x33, +0x6d, +0x7e,
//   +0xa6 are reproducible from plain C++; only the two heap-sort tail calls
//   at +0xd0/+0xe1 are unwallable.
// 0x00411540 |  34 x 43 = 1462 | LTCG-ABI (live-in EAX) |
//   +0x02 8b f0 mov esi,eax  (EAX receiver, no entry definition).
// 0x004397c0 |  21 x 54 = 1134 | LTCG-ABI (live-in EAX,EDX) |
//   +0x01 3b ca cmp ecx,edx  (EDX end pointer live-in), followed by
//   +0x0c 85 c0 test eax,eax  (EAX source pointer live-in); 3 register inputs
//   vs __fastcall's ECX/EDX only (cf. w42_grp3's clean 2-register fill loops).
// 0x0042ad60 |  29 x 36 = 1044 | LTCG-ABI (callee custom regs EDI,EAX) |
//   +0x17 8b 44 24 1c mov eax,[esp+0x1c]; e8 (call 0x0042cbf0) with EDI
//   live-in (callee 0x0042cbf0+0x23 `8b c7 mov eax,edi` without defining EDI).
// 0x0040a600 |  21 x 42 = 882 | LTCG-ABI (live-in EAX,EDX) |
//   +0x01 3b ca cmp ecx,edx  (EDX live-in), +0x0c 85 c0 test eax,eax.
// 0x0040f870 |  10 x 75 = 750 | LTCG-ABI (live-in EAX) |
//   +0x0a 8b f0 mov esi,eax  (EAX receiver after standard frame).
// 0x00bc1c20 |  13 x 54 = 702 | LTCG-ABI (callee custom reg ESI) |
//   +0x0c be 01 00 00 00 mov esi,1; e8 (call 0x00a35fe0) where callee
//   0x00a35fe0+0x09 `8b c6 mov esi,eax` uses ESI as index input.  Already
//   documented in decomp/src/exe/exe_bk.cpp (0x00bc1ba0 family, line 6982).
// 0x00438e90 |  13 x 50 = 650 | LTCG-ABI (live-in EAX,EDX) |
//   +0x01 3b ca cmp ecx,edx  (EDX live-in), +0x0c 85 c0 test eax,eax.
// 0x00419580 |  13 x 49 = 637 | LTCG-ABI (live-in EAX) |
//   +0x03 8b 08 mov ecx,[eax]  (EAX receiver, no entry definition).
// 0x00448690 |   8 x 63 = 504 | LTCG-ABI (live-in EAX) |
//   +0x05 8b f0 mov esi,eax  (EAX receiver after push ebx; mov ebx,[esp+8]).
// 0x0044f400 |  24 x 21 = 504 | LTCG-ABI (live-in EAX) |
//   +0x02 8b f0 mov esi,eax  (EAX `this` passed to outlined helper).
// 0x0045eac0 |  14 x 34 = 476 | LTCG-ABI (live-in EDX; callee custom regs) |
//   +0x16 52 push edx  (EDX read before definition), and callee 0x00460c00
//   consumes additional custom registers.
// 0x0042c110 |   6 x 66 = 396 | LTCG-ABI (live-in EAX,EDX) |
//   +0x01 3b ca cmp ecx,edx  (EDX live-in), +0x0c 85 c0 test eax,eax.
// 0x004387a0 |   7 x 53 = 371 | LTCG-ABI (live-in EAX,EDX) |
//   +0x01 3b c2 cmp eax,edx  (EDX live-in), +0x0c 85 c0 test eax,eax.
// 0x00492730 |  10 x 33 = 330 | LTCG-ABI (live-in EAX) |
//   +0x05 8b f0 mov esi,eax  (EAX receiver).
// 0x0049edc0 |   5 x 64 = 320 | LTCG-ABI (live-in EAX,ECX) |
//   +0x04 85 c9 test ecx,ecx  (ECX live-in), +0x07 76 37 jbe ...,
//   +0x0c 85 c0 test eax,eax  (EAX live-in).
// 0x0042a980 |   8 x 35 = 280 | LTCG-ABI (callee custom reg ESI) |
//   +0x1a e8 (call 0x0042c970) with ESI live-in: callee 0x0042c970+0x16
//   `2b d6 sub edx,esi` uses ESI before any definition in caller or callee.
// 0x0040eb00 |  11 x 21 = 231 | LTCG-ABI (live-in EAX) |
//   +0x02 8b f0 mov esi,eax  (EAX receiver).
// 0x0042ae20 |   5 x 40 = 200 | LTCG-ABI (callee custom regs EAX,ECX,ESI) |
//   +0x1f e8 (call 0x0042cc70): callee 0x0042cc70+0x0a `8b f8 mov edi,eax`
//   and +0x0c `8b f1 mov esi,ecx`, with ESI otherwise undefined.
// 0x00467230 |   5 x 36 = 180 | LTCG-ABI (live-in EAX,ECX) |
//   +0x04 85 c9 test ecx,ecx  (ECX live-in), +0x07 76 1b jbe ...,
//   +0x0c 85 c0 test eax,eax  (EAX live-in).
// 0x004314f0 |   6 x 24 = 144 | LTCG-ABI (live-in EAX) |
//   +0x02 8b f0 mov esi,eax  (EAX receiver).
//
// Total ledger: 25 families, 666 functions, 28,422 B; 100% LTCG-ABI walls.
// Only the single bounded probe below is annotated (20.0%, NOT claimed) so
// this translation unit parses cleanly; zero exact bytes and zero regressions.

#include "decomp_macros.h"

namespace w42_grp2 {

typedef unsigned int u32;

struct GuardObj {
    u32 m0, m1, m2;
    u32 m_limit;   // +0x0c
    u32 m_ptr;     // +0x10
};
DECOMP_OFFSET_ASSERT(GuardObj, m_limit, 0x0c);
DECOMP_OFFSET_ASSERT(GuardObj, m_ptr, 0x10);
DECOMP_SIZE_ASSERT(GuardObj, 0x14);

struct GuardOut {
    u32 a, b;
};
DECOMP_SIZE_ASSERT(GuardOut, 8);

} // namespace w42_grp2

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// FUNCTION: SpinTires.exe 0x00402c60 @W42_Probe_402c60@8 size=32
// RELOC: 0x10 DIR32 __imp___invalid_parameter_noinfo
extern "C" void __fastcall W42_Probe_402c60(w42_grp2::GuardObj* obj, w42_grp2::GuardOut* out) {
    u32 p = obj->m_ptr;
    out->a = 0;
    if (obj->m_limit > p)
        _invalid_parameter_noinfo();
    out->a = obj->m_ptr;
    out->b = p;
}
