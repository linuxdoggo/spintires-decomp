#include "game/wave8_a.h"

namespace wave8_a {

// FUNCTION: Game.dll 0x10081700 ?inc_iter_29@wave8_a@@YIXHPAURbIter29@1@@Z size=88
// (Real end is 0x10081758 retl before int3 padding; functions.tsv stopped at 87.)
void __fastcall inc_iter_29(int, RbIter29* it) {
    RbInc(it);
}

// FUNCTION: Game.dll 0x1008daf0 ?inc_iter_35@wave8_a@@YIXHPAURbIter35@1@@Z size=88
// (Real end is 0x1008db48 retl before int3 padding; functions.tsv stopped at 87.)
void __fastcall inc_iter_35(int, RbIter35* it) {
    RbInc(it);
}

// FUNCTION: Game.dll 0x1008db50 ?inc_iter_2D@wave8_a@@YIXHPAURbIter2D@1@@Z size=88
// (Real end is 0x1008dba8 retl before int3 padding; functions.tsv stopped at 87.)
void __fastcall inc_iter_2D(int, RbIter2D* it) {
    RbInc(it);
}

} // namespace wave8_a

// ---------------------------------------------------------------------------
// /Oy- range (0x1008d000..0x1009ffff): frame pointer required (ebp=yes).
// ---------------------------------------------------------------------------
#if defined(_MSC_VER)
#pragma optimize("y", off)
#endif

namespace wave8_a {

// FUNCTION: Game.dll 0x10090be0 _W8_10090be0 size=21
// RELOC: 0x0f REL32 ?invoke@W8Call_10090260@wave8_a@@QAEXHH@Z
extern "C" void __cdecl W8_10090be0(void* self, int a, int b) {
    static_cast<W8Call_10090260*>(self)->invoke(a, b);
}

// FUNCTION: Game.dll 0x1009e770 _W8_1009e770@4 size=18
// RELOC: 0x08 REL32 _FUN_1009e600@4
extern "C" int __stdcall W8_1009e770(void* obj) {
    FUN_1009e600(obj);
    return 0;
}

} // namespace wave8_a

#if defined(_MSC_VER)
#pragma optimize("y", on)
#endif

// ---------------------------------------------------------------------------
// Blocked clean-scanner leaves in 0x10070000..0x1009ffff (not emitted):
//
// 0x1007adc0 (25B): LTCG custom-reg inputs EAX (`imull $0x68,%eax,%eax`
//   at 0x1007adc2) and EDX (`movl (%edx),%ecx` at 0x1007adc0).
// 0x1007e3d0 (51B): ECX=this, EAX=hidden 12-byte output pointer written at
//   0x1007e3e5 (`movq %xmm0,(%eax)`); no stack arg/ret cleanup. Standard
//   MSVC9 thiscall return-by-value puts hidden pointer on stack + `ret 4`.
// 0x100915e0 (45B): EAX is object pointer input (`movss 0x3e0(%eax),%xmm0`
//   at 0x100915e9; `movl 0x3fc(%eax),%eax` at 0x10091600) with stack bool
//   arg + `ret 4`; standard __thiscall passes this in ECX.
// 0x100975c0 (66B): standard ECX+stack/`ret 4` shape, but SEH prolog/FuncInfo
//   0x1010a6bc + handler 0x100eb668 wrapping only 5 stores and no call or
//   potentially-throwing op (unwind action 0x100eb660 -> 0x1009dc70 resets
//   [ebp+8] vtable to 0x10100638). MSVC9 /EHsc single-TU equivalent
//   constructor/return-by-value/placement-new emits no EH frame (verified).
// 0x1009bd60 (58B): ECX=count (`testl %ecx,%ecx` at 0x1009bd66), EDX=src
//   (`movq (%edx),%xmm0` at 0x1009bd74), [ebp+8]=dst, plain `retl` at
//   0x1009bd99 (mixed custom regs + caller-clean stack arg).
// 0x1009bf90 (60B): EAX=dst pointer (`movq %xmm0,(%eax)` at 0x1009bfa8),
//   EDX=end (`cmpl %edx,%ecx` at 0x1009bf96), [ebp+8]=src, plain `retl` at
//   0x1009bfcb.
// 0x1009c800 (133B): EDX=container input (`movl 0x58(%edx),%eax` at
//   0x1009c800) and ESI=row/array input (`movq 0x30(%esi),%xmm0` at
//   0x1009c808; `movq (%esi),%xmm0` at 0x1009c82c; ESI never written).
// 0x1009e010 (234B): ECX=matrix this + EAX=Vec3 output pointer written at
//   0x1009e0cf (`movss %xmm4,(%eax)`), no stack arg/ret cleanup.
// ---------------------------------------------------------------------------

namespace wave8_a {

// FUNCTION: Game.dll 0x10084ca0 _W8_10084ca0@8 size=17
// RELOC: 0x0a REL32 ?invoke@W8Call_10085660@wave8_a@@QAEXH@Z
extern "C" void __stdcall W8_10084ca0(void* self, int arg) {
    static_cast<W8Call_10085660*>(self)->invoke(arg);
}

} // namespace wave8_a
