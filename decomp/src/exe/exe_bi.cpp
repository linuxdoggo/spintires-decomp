#include "exe/exe_bi.h"

using namespace exe_bi;

// ---------------------------------------------------------------------------
// Referenced globals (SpinTires.exe base 0x00400000; addresses pinned by the
// // RELOC: annotations below).
// ---------------------------------------------------------------------------
extern "C" char g_BI_CannotCloseStandardFile[];  // SpinTires.exe 0x00cac8a8

// ---------------------------------------------------------------------------
// Runtime helpers defined elsewhere in the image (standard-ABI ones only).
// ---------------------------------------------------------------------------
extern "C" void FUN_00a31f20(LState* L);                             // 0x00a31f20
extern "C" void* FUN_00a2db90(LState* L, const char* s, unsigned n);  // 0x00a2db90
extern "C" float FUN_00404520(float x);                               // 0x00404520

// ---------------------------------------------------------------------------
// Float pass-through thunk: forwards its single float argument to the CRT
// sqrtf helper and returns the result in ST0.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00b9a610 _FUN_00b9a610 size=17
extern "C" float FUN_00b9a610(float x) {
    return FUN_00404520(x);
}

// ---------------------------------------------------------------------------
// lua_pushnil + lua_pushlstring("cannot close standard file") + return 2,
// with luaC_checkGC inlined between the two pushes.  The GC check is
// `totalbytes >= GCthreshold` on global_State (+0x40 / +0x44).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00b9f3b0 _FUN_00b9f3b0 size=80
// RELOC: 0x2e DIR32 _g_BI_CannotCloseStandardFile
extern "C" int FUN_00b9f3b0(LState* L) {
    L->m_top->m_tt = 0;
    L->m_top++;
    if (L->m_g->m_gcThreshold >= L->m_g->m_totalBytes) {
        FUN_00a31f20(L);
    }
    TValue* top = L->m_top;
    top->m_value.m_ptr = FUN_00a2db90(L, g_BI_CannotCloseStandardFile, 26);
    top->m_tt = 4;
    L->m_top++;
    return 2;
}

// ---------------------------------------------------------------------------
// 0x00b83df0: __stdcall(int, int) audio-channel slot setup.  Callees are
// ordinary stack-argument functions (0x00b3bc20 ret 0x20, 0x00b83360 ret 0x10).
// The target realigns its frame (`and esp,-8; push ecx`) for a 4-byte local;
// an 8-aligned local reproduces the `and esp,-8` but reserves 12 bytes
// (`sub esp,0xc`), so every [esp+N] operand and branch displacement sits 8
// bytes off.  Residue (62.5%): target `push ecx` vs base `sub esp,0xc`.
// Remaining non-frame differences are register/schedule (setcc materialisation,
// push order around the two calls).
// ---------------------------------------------------------------------------

extern "C" int g_BI_00CCC4AC;   // SpinTires.exe 0x00ccc4ac
extern "C" u16 g_BI_00CB36EC;   // SpinTires.exe 0x00cb36ec
extern "C" u16 g_BI_00CB36F0;   // SpinTires.exe 0x00cb36f0
extern "C" u32 g_BI_00CB36F4;   // SpinTires.exe 0x00cb36f4
extern "C" int g_BI_00CB36E4;   // SpinTires.exe 0x00cb36e4
extern "C" int g_BI_00CB36E8;   // SpinTires.exe 0x00cb36e8
extern "C" int g_BI_00CCC444;   // SpinTires.exe 0x00ccc444

extern "C" int** FUN_004136d0();                                        // 0x004136d0
extern "C" void __stdcall FUN_00b3bc20(int, u16, u16, int, int, int, int, int);  // 0x00b3bc20
extern "C" void __stdcall FUN_00b83360(int*, int, u16, u16);             // 0x00b83360

// FUNCTION: SpinTires.exe 0x00b83df0 _FUN_00b83df0@8 size=266
// RELOC: 0x26 DIR32 g_BI_00CCC4AC
// RELOC: 0x7f DIR32 g_BI_00CB36EC
// RELOC: 0x85 DIR32 g_BI_00CB36F0
// RELOC: 0x8f DIR32 g_BI_00CB36F4
// RELOC: 0xb7 DIR32 g_BI_00CB36E4
// RELOC: 0xe3 DIR32 g_BI_00CB36E4
// RELOC: 0xed DIR32 g_BI_00CB36E8
// RELOC: 0xf7 DIR32 g_BI_00CCC444
extern "C" bool __stdcall FUN_00b83df0(int mode, int index) {
    __declspec(align(8)) int** slot = FUN_004136d0();
    if (*slot == 0) {
        return false;
    }
    u16* entry = (u16*) (g_BI_00CCC4AC + (index * 3 + 3) * 4);
    ((int*) ((char*) *slot + 0x15c))[index] = 0;
    bool isOne = mode == 1;
    bool isZero = mode == 0;
    FUN_00b3bc20(index, entry[0], entry[1], isOne, isZero,
                 0xffff, 0xffff, 0xffff);
    if (mode == 1) {
        g_BI_00CB36EC = entry[0];
        g_BI_00CB36F0 = entry[0];
        g_BI_00CB36F4 = entry[1];
        FUN_00b83360(*slot, index, entry[4], entry[5]);
    }
    u16 ff = 0xffff;
    entry[1] = 0;
    ((char*) entry)[4] = 0;
    ((char*) entry)[5] = 0;
    entry[5] = 0;
    entry[0] = ff;
    entry[3] = ff;
    entry[4] = ff;
    int prev = g_BI_00CB36E4;
    if (prev != -1) {
        if (prev != index) {
            FUN_00b3bc20(prev, 0xffff, 0, 0, 0, 0xffff, 0xffff, 0xffff);
        }
        g_BI_00CB36E4 = -1;
        g_BI_00CB36E8 = 0xffff;
        g_BI_00CCC444 = 0;
    }
    return false;
}

// ---------------------------------------------------------------------------
// BLOCKED FUNCTIONS in 0x00b80000..0x00b9ffff
//
// This slice of .text is /GL+/LTCG output whose register conventions were
// rewritten whole-program: 25% of all image functions (and the vast majority
// of this range) read argument registers other than __thiscall's ECX or
// __fastcall's ECX/EDX on entry, and call callees that do the same.  Such
// functions cannot be expressed with a real ABI (PROJECT.md section 7), so
// they are skipped and documented here instead of being forced.
//
// Largest targets in this unit (not reconstructed; LTCG-ABI wall, class 5):
//   0x00b86070 (20,107 B): entry `b86091: pushl %ebx` saves a live-in EBX
//       argument, and at `b860ce: movl $0x16,%eax; b860d3: leal 0x288(%esp),
//       %esi; b860da: calll 0x42fba0` the callee 0x0042fba0 reads ESI and EAX
//       live-in (`42fba7: leal 0x4(%esi),%edi`, `42fbab: movl %eax,(%esi)`).
//       Another custom-register callee: `b86c2a: calll 0x431090` (EAX/ECX).
//   0x00b923e0 (11,534 B): same LTCG custom-register family (listed in Group 1
//       below). 0x00b930a0 is NOT a function start: it is mid-instruction
//       garbage (`24 b4 / 00 00 / ...`) inside 0x00b923e0.
//
// Group 1 - the function itself takes arguments in a custom register
// (register read before any write at entry):
//   0x00b81130 ebx          0x00b81370 eax,esi    0x00b813c0 ebx
//   0x00b823a0 ebx,edi      0x00b82950 ebx        0x00b83130 eax,ebx
//   0x00b83360 ebx          0x00b83880 ebx        0x00b83c10 eax,ebx
//   0x00b83f00 esi          0x00b84410 ebx        0x00b84ca0 ebx
//   0x00b85a70 eax,ebx      0x00b86070 ebx        0x00b8c660 esi
//   0x00b8d9a0 ebx          0x00b91f80 edi        0x00b92000 eax
//   0x00b923e0 ebx,esi      0x00b95110 ebx        0x00b973e0 edi
//   0x00b9a4d0 esi (this; ret 4)                  0x00b9a510 eax
//   0x00b9a590 eax          0x00b9a6c0 eax,edi    0x00b9a7d0 esi
//   0x00b9a810 eax,edi      0x00b9a920 edi        0x00b9b970 eax
//   0x00b9c8e0 eax,ebx      0x00b9cc20 eax        0x00b9f230 esi
//   0x00b9f270 eax,edi      0x00b9f300 eax,esi    0x00b9f360 eax
//   0x00b9f5c0 edi          0x00b9fb40 eax        0x00b9fb80 ebx
//   0x00b9fc70 eax          0x00b9fd10 eax        0x00b9fd60 eax
//   0x00b9ff60 ebx
//   Example (0x00b9a4d0): `cmpb %bl,0x8(%esi)` uses ESI as `this` before any
//   write; 0x00b81370 begins `movb %al,0x1c(%esi)`.
//
// Group 2 - standard entry, but every call path reaches a callee that takes
// arguments in custom registers (callee evidence: e.g. 0x00a35490 reads EDI
// at entry, 0x00a37360 reads ESI, 0x00a376e0 reads EAX):
//   0x00b83df0 (callee 0x00b83360 ebx)
//   0x00b852d0, 0x00b85c60, 0x00b8af10, 0x00b8d1f0, 0x00b8dd30, 0x00b8dfb0
//   0x00b9bd60, 0x00b9c840 (0x00ad7bd0 eax), 0x00b9d1f0, 0x00b9eda0
//   0x00b9f400, 0x00b9f4d0, 0x00b9f640, 0x00b9f6d0, 0x00b9f730
//   0x00b9f7c0, 0x00b9f8c0, 0x00b9faf0, 0x00b9fd80, 0x00b9fe20
//   0x00b9fe90, 0x00b9fec0
//
// Group 3 - keeps a register live across a call, which only LTCG's
// interprocedural knowledge of the callee permits:
//   0x00b9a630  `__fastcall`-shaped leaf that also reads ECX as a pointer
//               (4th argument) and returns caller-clean; the sole caller at
//               0x00402310 passes (float* stack, float stack, float* ECX).
//   0x00b9a740  `call 0x00bea184` then `mov 0x13c(%ecx),%eax`; a single-TU
//               build must spill/reload ECX around the call.  (The function
//               is also split into fragments 0xb9a740..0xb9a763 and
//               0xb9a77b..0xb9a7cb around an orphan cold block at 0xb9a763.)
// ---------------------------------------------------------------------------
