// ---------------------------------------------------------------------------
// SpinTires.exe 0x004a0000..0x004bffff (unit exe/exe_f).
//
// Blocked (documented LTCG custom-reg evidence, per PROJECT.md §5.5/§7.2 —
// these read input registers before writing them, which single-TU cl.exe
// never emits for standard C++ ABIs):
//   0x004a6400 (13B) `fstps 0x1c0(%eax)` — %eax is an input (this).
//   0x004a64a0 (12B) `subb %cl, %al` — %cl is a byte input argument.
//   0x004b04c0/0x004b0960/0x004b0980/0x004b0990 (10B) `fstps off(%eax)` —
//       %eax is an input (this).
//   0x004af080/0x004af870 (35B), 0x004afe20 (38B), 0x004af730 (40B),
//   0x004b02d0 (39B), 0x004b0320 (42B), 0x004ba800/0x004bbfe0 (21B),
//   0x004bb4c0 (52B), 0x004bb6a0 (59B), 0x004bc070 (47B), 0x004bc340 (64B),
//   0x004bcd80 (41B, sret in %eax), 0x004bcef0 (62B), 0x004bd960 (66B),
//   0x004be100 (64B), 0x004be4a0 (51B), 0x004be830 (66B), 0x004beb10 (54B):
//       copy/copy_backward helpers with %eax (dst), %ecx (src or count) and
//       %edx (end) all read before write.
//   0x004a0050 (67B): a/b passed in ECX/EDX plus out/t on the stack, but the
//       epilogue is a caller-clean `ret` (cl.exe emits `ret 0x8` for the
//       __fastcall shape) — LTCG-rewritten convention.
//   0x004bece0 (26B, float fabsf): target prologue `push ebp; mov ebp,esp;
//       and esp,-0x8; sub esp,0x8` with the float temp at [esp+0x4]. The
//       round-trip (fld/fabs/fstp/fld) is reproduced under /fp:precise, but
//       the and-aligned frame with an esp-relative temp is an LTCG-backend
//       artifact: 15+ source shapes and flag combos tested (/O1 /O2 /Ox /Od,
//       /fp:precise /fp:strict, /Oy±, /arch:SSE /arch:SSE2, /G5 /G6 /GB /GA,
//       /GL+/LTCG probe) never emit it for a fabsf-shaped cdecl leaf.
// Second-pass survey of remaining unclaimed standard-ABI-prefix entries:
//   61 x 7B `push ecx; mov al,3(%esp); pop ecx; ret` high-byte extractors
//       (e.g. 0x004a4e70): LTCG merged parameter home store, documented in
//       exe_h.cpp:1019.
//   10 x 22B guarded virtual-call wrappers (e.g. 0x004a0630): target keeps
//       `mov eax,[eax]; test eax,eax; je; mov edx,[eax]; mov ecx,eax;
//       mov eax,[edx]; push 1; call eax`, while cl.exe 15.00 coalesces the
//       object pointer into ECX for a 19B body (`mov ecx,[eax]; ... call edx`)
//       - class 4 register/schedule residue, no clean source emits 22B.
//   4 x 35B TLS slot2 dispatchers (0x004a67f0, 0x004b0500, 0x004b0870,
//       0x004b0900): target allocates ESI for `movzx esi,word [eax+4]` and
//       calls `[edx+8]` via EAX, cl uses ECX/EDX (33B) - register/schedule.
//   EH static initialisers (0x004a5260, 0x004af240, 0x004bc7e0, 0x004bc9f0,
//       59-61B, plus the 85-91B ctor family): `push -1; push 0xbd86xx;
//       mov eax,fs:0` bakes the compiler-generated scope-table address in as
//       a raw immediate (same EH wall as exe_bk.cpp:6904).
//   ~150 LTCG shims (`push ecx; movb $imm,(%esp); ... call`) pass stack
//       arguments to custom-ABI helpers taking EAX/EDX inputs (0x004b01f0,
//       0x004a5f80, 0x004af660, 0x004a6190, 0x004ae970, 0x004af6e0, ...).
// ---------------------------------------------------------------------------

#include "exe/exe_f.h"
#include <math.h>

// ===== simple __fastcall leaves (this-ptr style) ==========================

// FUNCTION: SpinTires.exe 0x004a1680 @FUN_004a1680@4 size=9
extern "C" s32 __fastcall FUN_004a1680(exe_f::Flag1C* self) {
    return self->m_1c == 0;
}

// FUNCTION: SpinTires.exe 0x004a26e0 @FUN_004a26e0@4 size=9
extern "C" s32 __fastcall FUN_004a26e0(exe_f::Flag1C* self) {
    return self->m_1c == 0;
}

// FUNCTION: SpinTires.exe 0x004a6410 @FUN_004a6410@4 size=9
extern "C" s32 __fastcall FUN_004a6410(exe_f::Flag68* self) {
    return self->m_68 != 0;
}

// FUNCTION: SpinTires.exe 0x004bf010 @FUN_004bf010@4 size=9
extern "C" s32 __fastcall FUN_004bf010(exe_f::Flag64* self) {
    return self->m_64 != 0;
}

// FUNCTION: SpinTires.exe 0x004a6490 @FUN_004a6490@4 size=9
extern "C" void* __fastcall FUN_004a6490(exe_f::S_004a6490* self) {
    self->m_0 = 0;
    return self;
}

// FUNCTION: SpinTires.exe 0x004a6cb0 @FUN_004a6cb0@4 size=10
extern "C" s32 __fastcall FUN_004a6cb0(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004a7ae0 @FUN_004a7ae0@4 size=10
extern "C" s32 __fastcall FUN_004a7ae0(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 3;
}

// FUNCTION: SpinTires.exe 0x004b1a50 @FUN_004b1a50@4 size=10
extern "C" s32 __fastcall FUN_004b1a50(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 5;
}

// FUNCTION: SpinTires.exe 0x004b1cc0 @FUN_004b1cc0@4 size=10
extern "C" s32 __fastcall FUN_004b1cc0(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004b1ed0 @FUN_004b1ed0@4 size=10
extern "C" s32 __fastcall FUN_004b1ed0(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004b3f20 @FUN_004b3f20@4 size=10
extern "C" s32 __fastcall FUN_004b3f20(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 4;
}

// FUNCTION: SpinTires.exe 0x004bf970 @FUN_004bf970@4 size=10
extern "C" s32 __fastcall FUN_004bf970(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004bfae0 @FUN_004bfae0@4 size=10
extern "C" s32 __fastcall FUN_004bfae0(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004bfbb0 @FUN_004bfbb0@4 size=10
extern "C" s32 __fastcall FUN_004bfbb0(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004b1ee0 @FUN_004b1ee0@4 size=15
extern "C" s32 __fastcall FUN_004b1ee0(exe_f::Span* self) {
    return ((self->m_end - self->m_beg) & 0xfffffffc) == 0;
}

// ===== pool element-count leaves (thiscall-0 shape) =======================

// FUNCTION: SpinTires.exe 0x004a1e90 @FUN_004a1e90@4 size=31
extern "C" s32 __fastcall FUN_004a1e90(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 80;
}

// FUNCTION: SpinTires.exe 0x004a8ba0 @FUN_004a8ba0@4 size=31
extern "C" s32 __fastcall FUN_004a8ba0(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 88;
}

// FUNCTION: SpinTires.exe 0x004adad0 @FUN_004adad0@4 size=33
extern "C" s32 __fastcall FUN_004adad0(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 56;
}

// FUNCTION: SpinTires.exe 0x004b2be0 @FUN_004b2be0@4 size=31
extern "C" s32 __fastcall FUN_004b2be0(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 96;
}

// FUNCTION: SpinTires.exe 0x004b2db0 @FUN_004b2db0@4 size=31
extern "C" s32 __fastcall FUN_004b2db0(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 84;
}

// FUNCTION: SpinTires.exe 0x004b3170 @FUN_004b3170@4 size=31
extern "C" s32 __fastcall FUN_004b3170(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 144;
}

// FUNCTION: SpinTires.exe 0x004b3340 @FUN_004b3340@4 size=31
extern "C" s32 __fastcall FUN_004b3340(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 100;
}

// FUNCTION: SpinTires.exe 0x004b3530 @FUN_004b3530@4 size=31
extern "C" s32 __fastcall FUN_004b3530(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 52;
}

// FUNCTION: SpinTires.exe 0x004b3fe0 @FUN_004b3fe0@4 size=33
extern "C" s32 __fastcall FUN_004b3fe0(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 28;
}

// FUNCTION: SpinTires.exe 0x004b8620 @FUN_004b8620@4 size=31
extern "C" s32 __fastcall FUN_004b8620(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 52;
}

// FUNCTION: SpinTires.exe 0x004b8870 @FUN_004b8870@4 size=31
extern "C" s32 __fastcall FUN_004b8870(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 24;
}

// FUNCTION: SpinTires.exe 0x004b8980 @FUN_004b8980@4 size=31
extern "C" s32 __fastcall FUN_004b8980(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 52;
}

// FUNCTION: SpinTires.exe 0x004b8a80 @FUN_004b8a80@4 size=31
extern "C" s32 __fastcall FUN_004b8a80(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 100;
}

// FUNCTION: SpinTires.exe 0x004bcbc0 @FUN_004bcbc0@4 size=31
extern "C" s32 __fastcall FUN_004bcbc0(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 96;
}

// ===== __cdecl leaves =====================================================

// FUNCTION: SpinTires.exe 0x004a6340 _FUN_004a6340 size=9
extern "C" s32 __cdecl FUN_004a6340(s32 a, s32 b) {
    return b - a;
}

// FUNCTION: SpinTires.exe 0x004a6350 _FUN_004a6350 size=9
extern "C" s32 __cdecl FUN_004a6350(s32 a, s32 b) {
    return b - a;
}

// FUNCTION: SpinTires.exe 0x004a0170 _FUN_004a0170 size=9
// RELOC: 0x1 DIR32 _g_exe_f_00CCC4D8
extern "C" u8 __cdecl FUN_004a0170(void) {
    return *(u8*)((u8*)g_exe_f_00CCC4D8 + 0x39);
}

// FUNCTION: SpinTires.exe 0x004a6db0 _FUN_004a6db0 size=26
// RELOC: 0x1 DIR32 _g_exe_f_00CCE63C
// RELOC: 0x7 DIR32 _g_exe_f_00CCE638
// RELOC: 0x14 DIR32 _g_exe_f_00CCE63C
extern "C" void __cdecl FUN_004a6db0(void) {
    if (((g_exe_f_00CCE63C - g_exe_f_00CCE638) & 0xfffffffc) != 0) {
        g_exe_f_00CCE63C -= 4;
    }
}

// FUNCTION: SpinTires.exe 0x004a6f00 _FUN_004a6f00 size=15
// RELOC: 0x1 DIR32 _g_exe_f_00CCE5E4
// RELOC: 0x7 DIR32 _g_exe_f_00CCE5E0
extern "C" s32 __cdecl FUN_004a6f00(void) {
    return (g_exe_f_00CCE5E4 - g_exe_f_00CCE5E0) >> 2;
}

// FUNCTION: SpinTires.exe 0x004a7180 _FUN_004a7180 size=15
// RELOC: 0x1 DIR32 _g_exe_f_00CCE654
// RELOC: 0x7 DIR32 _g_exe_f_00CCE650
extern "C" s32 __cdecl FUN_004a7180(void) {
    return (g_exe_f_00CCE654 - g_exe_f_00CCE650) >> 2;
}

// FUNCTION: SpinTires.exe 0x004a73b0 _FUN_004a73b0 size=15
// RELOC: 0x1 DIR32 _g_exe_f_00CCE6A0
// RELOC: 0x7 DIR32 _g_exe_f_00CCE69C
extern "C" s32 __cdecl FUN_004a73b0(void) {
    return (g_exe_f_00CCE6A0 - g_exe_f_00CCE69C) >> 2;
}

// FUNCTION: SpinTires.exe 0x004a73c0 _FUN_004a73c0 size=20
// RELOC: 0x1 DIR32 _g_exe_f_00CCE6A0
// RELOC: 0x7 DIR32 _g_exe_f_00CCE69C
extern "C" s32 __cdecl FUN_004a73c0(void) {
    return ((g_exe_f_00CCE6A0 - g_exe_f_00CCE69C) & 0xfffffffc) == 0;
}

// FUNCTION: SpinTires.exe 0x004a78f0 _FUN_004a78f0 size=30
// RELOC: 0x2 DIR32 _g_exe_f_00CCE624
// RELOC: 0x8 DIR32 _g_exe_f_00CCE620
extern "C" s32 __cdecl FUN_004a78f0(void) {
    return (g_exe_f_00CCE624 - g_exe_f_00CCE620) / 88;
}

// FUNCTION: SpinTires.exe 0x004a8150 _FUN_004a8150 size=24
// RELOC: 0x2 DIR32 _g_exe_f_00CCE5E0
// RELOC: 0xe DIR32 _g_exe_f_00CCE5E8
extern "C" s32 __cdecl FUN_004a8150(void) {
    s32 beg = g_exe_f_00CCE5E0;
    if (beg == 0) {
        return 0;
    }
    return (g_exe_f_00CCE5E8 - beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004a88d0 _FUN_004a88d0 size=24
// RELOC: 0x2 DIR32 _g_exe_f_00CCE69C
// RELOC: 0xe DIR32 _g_exe_f_00CCE6A4
extern "C" s32 __cdecl FUN_004a88d0(void) {
    s32 beg = g_exe_f_00CCE69C;
    if (beg == 0) {
        return 0;
    }
    return (g_exe_f_00CCE6A4 - beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004a9f30 _FUN_004a9f30 size=24
// RELOC: 0x2 DIR32 _g_exe_f_00CCE650
// RELOC: 0xe DIR32 _g_exe_f_00CCE658
extern "C" s32 __cdecl FUN_004a9f30(void) {
    s32 beg = g_exe_f_00CCE650;
    if (beg == 0) {
        return 0;
    }
    return (g_exe_f_00CCE658 - beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004a90f0 _FUN_004a90f0 size=36
// RELOC: 0x1 DIR32 _g_exe_f_00CCE620
// RELOC: 0xc DIR32 _g_exe_f_00CCE628
extern "C" s32 __cdecl FUN_004a90f0(void) {
    s32 beg = g_exe_f_00CCE620;
    if (beg == 0) {
        return 0;
    }
    return (g_exe_f_00CCE628 - beg) / 88;
}

// ===== __fastcall multi-arg ===============================================

// (0x004a0050, 67B, is blocked: it passes a/b in ECX/EDX plus two stack args
// but ends in a caller-clean `ret` — an LTCG-rewritten convention; cl.exe
// emits `ret 0x8` for the __fastcall shape and plain stack args for cdecl.)

// ===== empty stubs (ret) =================================================
// One-byte `ret` bodies: no-op virtuals/handlers.
// FUNCTION: SpinTires.exe 0x004a19b0 _FUN_004a19b0 size=1
extern "C" void __cdecl FUN_004a19b0(void) {}
// FUNCTION: SpinTires.exe 0x004a19c0 _FUN_004a19c0 size=1
extern "C" void __cdecl FUN_004a19c0(void) {}
// FUNCTION: SpinTires.exe 0x004a1e50 _FUN_004a1e50 size=1
extern "C" void __cdecl FUN_004a1e50(void) {}
// FUNCTION: SpinTires.exe 0x004a2090 _FUN_004a2090 size=1
extern "C" void __cdecl FUN_004a2090(void) {}
// FUNCTION: SpinTires.exe 0x004a22d0 _FUN_004a22d0 size=1
extern "C" void __cdecl FUN_004a22d0(void) {}
// FUNCTION: SpinTires.exe 0x004a2390 _FUN_004a2390 size=1
extern "C" void __cdecl FUN_004a2390(void) {}
// FUNCTION: SpinTires.exe 0x004a2450 _FUN_004a2450 size=1
extern "C" void __cdecl FUN_004a2450(void) {}
// FUNCTION: SpinTires.exe 0x004a2510 _FUN_004a2510 size=1
extern "C" void __cdecl FUN_004a2510(void) {}
// FUNCTION: SpinTires.exe 0x004a25d0 _FUN_004a25d0 size=1
extern "C" void __cdecl FUN_004a25d0(void) {}
// FUNCTION: SpinTires.exe 0x004a2a00 _FUN_004a2a00 size=1
extern "C" void __cdecl FUN_004a2a00(void) {}
// FUNCTION: SpinTires.exe 0x004a3220 _FUN_004a3220 size=1
extern "C" void __cdecl FUN_004a3220(void) {}
// FUNCTION: SpinTires.exe 0x004a3240 _FUN_004a3240 size=1
extern "C" void __cdecl FUN_004a3240(void) {}
// FUNCTION: SpinTires.exe 0x004a3790 _FUN_004a3790 size=1
extern "C" void __cdecl FUN_004a3790(void) {}
// FUNCTION: SpinTires.exe 0x004a3a50 _FUN_004a3a50 size=1
extern "C" void __cdecl FUN_004a3a50(void) {}
// FUNCTION: SpinTires.exe 0x004a3d70 _FUN_004a3d70 size=1
extern "C" void __cdecl FUN_004a3d70(void) {}
// FUNCTION: SpinTires.exe 0x004a4800 _FUN_004a4800 size=1
extern "C" void __cdecl FUN_004a4800(void) {}
// FUNCTION: SpinTires.exe 0x004a48a0 _FUN_004a48a0 size=1
extern "C" void __cdecl FUN_004a48a0(void) {}
// FUNCTION: SpinTires.exe 0x004a4920 _FUN_004a4920 size=1
extern "C" void __cdecl FUN_004a4920(void) {}
// FUNCTION: SpinTires.exe 0x004a4980 _FUN_004a4980 size=1
extern "C" void __cdecl FUN_004a4980(void) {}
// FUNCTION: SpinTires.exe 0x004a4990 _FUN_004a4990 size=1
extern "C" void __cdecl FUN_004a4990(void) {}
// FUNCTION: SpinTires.exe 0x004a4a10 _FUN_004a4a10 size=1
extern "C" void __cdecl FUN_004a4a10(void) {}
// FUNCTION: SpinTires.exe 0x004a4aa0 _FUN_004a4aa0 size=1
extern "C" void __cdecl FUN_004a4aa0(void) {}
// FUNCTION: SpinTires.exe 0x004a4b10 _FUN_004a4b10 size=1
extern "C" void __cdecl FUN_004a4b10(void) {}
// FUNCTION: SpinTires.exe 0x004a4b20 _FUN_004a4b20 size=1
extern "C" void __cdecl FUN_004a4b20(void) {}
// FUNCTION: SpinTires.exe 0x004a4be0 _FUN_004a4be0 size=1
extern "C" void __cdecl FUN_004a4be0(void) {}
// FUNCTION: SpinTires.exe 0x004a4bf0 _FUN_004a4bf0 size=1
extern "C" void __cdecl FUN_004a4bf0(void) {}
// FUNCTION: SpinTires.exe 0x004a4c00 _FUN_004a4c00 size=1
extern "C" void __cdecl FUN_004a4c00(void) {}
// FUNCTION: SpinTires.exe 0x004a4c90 _FUN_004a4c90 size=1
extern "C" void __cdecl FUN_004a4c90(void) {}
// FUNCTION: SpinTires.exe 0x004a5010 _FUN_004a5010 size=1
extern "C" void __cdecl FUN_004a5010(void) {}
// FUNCTION: SpinTires.exe 0x004a5100 _FUN_004a5100 size=1
extern "C" void __cdecl FUN_004a5100(void) {}
// FUNCTION: SpinTires.exe 0x004a51e0 _FUN_004a51e0 size=1
extern "C" void __cdecl FUN_004a51e0(void) {}
// FUNCTION: SpinTires.exe 0x004a5250 _FUN_004a5250 size=1
extern "C" void __cdecl FUN_004a5250(void) {}
// FUNCTION: SpinTires.exe 0x004a52c0 _FUN_004a52c0 size=1
extern "C" void __cdecl FUN_004a52c0(void) {}
// FUNCTION: SpinTires.exe 0x004a5350 _FUN_004a5350 size=1
extern "C" void __cdecl FUN_004a5350(void) {}
// FUNCTION: SpinTires.exe 0x004a56a0 _FUN_004a56a0 size=1
extern "C" void __cdecl FUN_004a56a0(void) {}
// FUNCTION: SpinTires.exe 0x004a5730 _FUN_004a5730 size=1
extern "C" void __cdecl FUN_004a5730(void) {}
// FUNCTION: SpinTires.exe 0x004a59d0 _FUN_004a59d0 size=1
extern "C" void __cdecl FUN_004a59d0(void) {}
// FUNCTION: SpinTires.exe 0x004a59f0 _FUN_004a59f0 size=1
extern "C" void __cdecl FUN_004a59f0(void) {}
// FUNCTION: SpinTires.exe 0x004a5d60 _FUN_004a5d60 size=1
extern "C" void __cdecl FUN_004a5d60(void) {}
// FUNCTION: SpinTires.exe 0x004a5d90 _FUN_004a5d90 size=1
extern "C" void __cdecl FUN_004a5d90(void) {}
// FUNCTION: SpinTires.exe 0x004a5da0 _FUN_004a5da0 size=1
extern "C" void __cdecl FUN_004a5da0(void) {}
// FUNCTION: SpinTires.exe 0x004a6040 _FUN_004a6040 size=1
extern "C" void __cdecl FUN_004a6040(void) {}
// FUNCTION: SpinTires.exe 0x004a6060 _FUN_004a6060 size=1
extern "C" void __cdecl FUN_004a6060(void) {}
// FUNCTION: SpinTires.exe 0x004a6070 _FUN_004a6070 size=1
extern "C" void __cdecl FUN_004a6070(void) {}
// FUNCTION: SpinTires.exe 0x004a6080 _FUN_004a6080 size=1
extern "C" void __cdecl FUN_004a6080(void) {}
// FUNCTION: SpinTires.exe 0x004a61e0 _FUN_004a61e0 size=1
extern "C" void __cdecl FUN_004a61e0(void) {}
// FUNCTION: SpinTires.exe 0x004a61f0 _FUN_004a61f0 size=1
extern "C" void __cdecl FUN_004a61f0(void) {}
// FUNCTION: SpinTires.exe 0x004a65a0 _FUN_004a65a0 size=1
extern "C" void __cdecl FUN_004a65a0(void) {}
// FUNCTION: SpinTires.exe 0x004a8120 _FUN_004a8120 size=1
extern "C" void __cdecl FUN_004a8120(void) {}
// FUNCTION: SpinTires.exe 0x004a8410 _FUN_004a8410 size=1
extern "C" void __cdecl FUN_004a8410(void) {}
// FUNCTION: SpinTires.exe 0x004a87e0 _FUN_004a87e0 size=1
extern "C" void __cdecl FUN_004a87e0(void) {}
// FUNCTION: SpinTires.exe 0x004a8b90 _FUN_004a8b90 size=1
extern "C" void __cdecl FUN_004a8b90(void) {}
// FUNCTION: SpinTires.exe 0x004a8d80 _FUN_004a8d80 size=1
extern "C" void __cdecl FUN_004a8d80(void) {}
// FUNCTION: SpinTires.exe 0x004a90e0 _FUN_004a90e0 size=1
extern "C" void __cdecl FUN_004a90e0(void) {}
// FUNCTION: SpinTires.exe 0x004a9400 _FUN_004a9400 size=1
extern "C" void __cdecl FUN_004a9400(void) {}
// FUNCTION: SpinTires.exe 0x004a94b0 _FUN_004a94b0 size=1
extern "C" void __cdecl FUN_004a94b0(void) {}
// FUNCTION: SpinTires.exe 0x004a9c60 _FUN_004a9c60 size=1
extern "C" void __cdecl FUN_004a9c60(void) {}
// FUNCTION: SpinTires.exe 0x004a9fa0 _FUN_004a9fa0 size=1
extern "C" void __cdecl FUN_004a9fa0(void) {}
// FUNCTION: SpinTires.exe 0x004aa2e0 _FUN_004aa2e0 size=1
extern "C" void __cdecl FUN_004aa2e0(void) {}
// FUNCTION: SpinTires.exe 0x004aa5e0 _FUN_004aa5e0 size=1
extern "C" void __cdecl FUN_004aa5e0(void) {}
// FUNCTION: SpinTires.exe 0x004aa920 _FUN_004aa920 size=1
extern "C" void __cdecl FUN_004aa920(void) {}
// FUNCTION: SpinTires.exe 0x004aadf0 _FUN_004aadf0 size=1
extern "C" void __cdecl FUN_004aadf0(void) {}
// FUNCTION: SpinTires.exe 0x004aae10 _FUN_004aae10 size=1
extern "C" void __cdecl FUN_004aae10(void) {}
// FUNCTION: SpinTires.exe 0x004ab2c0 _FUN_004ab2c0 size=1
extern "C" void __cdecl FUN_004ab2c0(void) {}
// FUNCTION: SpinTires.exe 0x004ac4f0 _FUN_004ac4f0 size=1
extern "C" void __cdecl FUN_004ac4f0(void) {}
// FUNCTION: SpinTires.exe 0x004ac500 _FUN_004ac500 size=1
extern "C" void __cdecl FUN_004ac500(void) {}
// FUNCTION: SpinTires.exe 0x004acd10 _FUN_004acd10 size=1
extern "C" void __cdecl FUN_004acd10(void) {}
// FUNCTION: SpinTires.exe 0x004ad020 _FUN_004ad020 size=1
extern "C" void __cdecl FUN_004ad020(void) {}
// FUNCTION: SpinTires.exe 0x004ad110 _FUN_004ad110 size=1
extern "C" void __cdecl FUN_004ad110(void) {}
// FUNCTION: SpinTires.exe 0x004ad1a0 _FUN_004ad1a0 size=1
extern "C" void __cdecl FUN_004ad1a0(void) {}
// FUNCTION: SpinTires.exe 0x004ad280 _FUN_004ad280 size=1
extern "C" void __cdecl FUN_004ad280(void) {}
// FUNCTION: SpinTires.exe 0x004ad310 _FUN_004ad310 size=1
extern "C" void __cdecl FUN_004ad310(void) {}
// FUNCTION: SpinTires.exe 0x004ad410 _FUN_004ad410 size=1
extern "C" void __cdecl FUN_004ad410(void) {}
// FUNCTION: SpinTires.exe 0x004ad470 _FUN_004ad470 size=1
extern "C" void __cdecl FUN_004ad470(void) {}
// FUNCTION: SpinTires.exe 0x004ad510 _FUN_004ad510 size=1
extern "C" void __cdecl FUN_004ad510(void) {}
// FUNCTION: SpinTires.exe 0x004ad570 _FUN_004ad570 size=1
extern "C" void __cdecl FUN_004ad570(void) {}
// FUNCTION: SpinTires.exe 0x004ad580 _FUN_004ad580 size=1
extern "C" void __cdecl FUN_004ad580(void) {}
// FUNCTION: SpinTires.exe 0x004ad5f0 _FUN_004ad5f0 size=1
extern "C" void __cdecl FUN_004ad5f0(void) {}
// FUNCTION: SpinTires.exe 0x004ad680 _FUN_004ad680 size=1
extern "C" void __cdecl FUN_004ad680(void) {}
// FUNCTION: SpinTires.exe 0x004ae730 _FUN_004ae730 size=1
extern "C" void __cdecl FUN_004ae730(void) {}
// FUNCTION: SpinTires.exe 0x004ae770 _FUN_004ae770 size=1
extern "C" void __cdecl FUN_004ae770(void) {}
// FUNCTION: SpinTires.exe 0x004ae7b0 _FUN_004ae7b0 size=1
extern "C" void __cdecl FUN_004ae7b0(void) {}
// FUNCTION: SpinTires.exe 0x004ae820 _FUN_004ae820 size=1
extern "C" void __cdecl FUN_004ae820(void) {}
// FUNCTION: SpinTires.exe 0x004ae900 _FUN_004ae900 size=1
extern "C" void __cdecl FUN_004ae900(void) {}
// FUNCTION: SpinTires.exe 0x004ae9b0 _FUN_004ae9b0 size=1
extern "C" void __cdecl FUN_004ae9b0(void) {}
// FUNCTION: SpinTires.exe 0x004aeb10 _FUN_004aeb10 size=1
extern "C" void __cdecl FUN_004aeb10(void) {}
// FUNCTION: SpinTires.exe 0x004aebf0 _FUN_004aebf0 size=1
extern "C" void __cdecl FUN_004aebf0(void) {}
// FUNCTION: SpinTires.exe 0x004aec90 _FUN_004aec90 size=1
extern "C" void __cdecl FUN_004aec90(void) {}
// FUNCTION: SpinTires.exe 0x004aed10 _FUN_004aed10 size=1
extern "C" void __cdecl FUN_004aed10(void) {}
// FUNCTION: SpinTires.exe 0x004aed60 _FUN_004aed60 size=1
extern "C" void __cdecl FUN_004aed60(void) {}
// FUNCTION: SpinTires.exe 0x004aee00 _FUN_004aee00 size=1
extern "C" void __cdecl FUN_004aee00(void) {}
// FUNCTION: SpinTires.exe 0x004aee70 _FUN_004aee70 size=1
extern "C" void __cdecl FUN_004aee70(void) {}
// FUNCTION: SpinTires.exe 0x004aefd0 _FUN_004aefd0 size=1
extern "C" void __cdecl FUN_004aefd0(void) {}
// FUNCTION: SpinTires.exe 0x004af200 _FUN_004af200 size=1
extern "C" void __cdecl FUN_004af200(void) {}
// FUNCTION: SpinTires.exe 0x004af290 _FUN_004af290 size=1
extern "C" void __cdecl FUN_004af290(void) {}
// FUNCTION: SpinTires.exe 0x004af810 _FUN_004af810 size=1
extern "C" void __cdecl FUN_004af810(void) {}
// FUNCTION: SpinTires.exe 0x004af970 _FUN_004af970 size=1
extern "C" void __cdecl FUN_004af970(void) {}
// FUNCTION: SpinTires.exe 0x004afa10 _FUN_004afa10 size=1
extern "C" void __cdecl FUN_004afa10(void) {}
// FUNCTION: SpinTires.exe 0x004afa70 _FUN_004afa70 size=1
extern "C" void __cdecl FUN_004afa70(void) {}
// FUNCTION: SpinTires.exe 0x004afb00 _FUN_004afb00 size=1
extern "C" void __cdecl FUN_004afb00(void) {}
// FUNCTION: SpinTires.exe 0x004afb30 _FUN_004afb30 size=1
extern "C" void __cdecl FUN_004afb30(void) {}
// FUNCTION: SpinTires.exe 0x004afb60 _FUN_004afb60 size=1
extern "C" void __cdecl FUN_004afb60(void) {}
// FUNCTION: SpinTires.exe 0x004afbc0 _FUN_004afbc0 size=1
extern "C" void __cdecl FUN_004afbc0(void) {}
// FUNCTION: SpinTires.exe 0x004afc80 _FUN_004afc80 size=1
extern "C" void __cdecl FUN_004afc80(void) {}
// FUNCTION: SpinTires.exe 0x004b06e0 _FUN_004b06e0 size=1
extern "C" void __cdecl FUN_004b06e0(void) {}
// FUNCTION: SpinTires.exe 0x004b0b50 _FUN_004b0b50 size=1
extern "C" void __cdecl FUN_004b0b50(void) {}
// FUNCTION: SpinTires.exe 0x004b0b60 _FUN_004b0b60 size=1
extern "C" void __cdecl FUN_004b0b60(void) {}
// FUNCTION: SpinTires.exe 0x004b0b70 _FUN_004b0b70 size=1
extern "C" void __cdecl FUN_004b0b70(void) {}
// FUNCTION: SpinTires.exe 0x004b0b80 _FUN_004b0b80 size=1
extern "C" void __cdecl FUN_004b0b80(void) {}
// FUNCTION: SpinTires.exe 0x004b0b90 _FUN_004b0b90 size=1
extern "C" void __cdecl FUN_004b0b90(void) {}
// FUNCTION: SpinTires.exe 0x004b0ba0 _FUN_004b0ba0 size=1
extern "C" void __cdecl FUN_004b0ba0(void) {}
// FUNCTION: SpinTires.exe 0x004b0bc0 _FUN_004b0bc0 size=1
extern "C" void __cdecl FUN_004b0bc0(void) {}
// FUNCTION: SpinTires.exe 0x004b0bd0 _FUN_004b0bd0 size=1
extern "C" void __cdecl FUN_004b0bd0(void) {}
// FUNCTION: SpinTires.exe 0x004b0be0 _FUN_004b0be0 size=1
extern "C" void __cdecl FUN_004b0be0(void) {}
// FUNCTION: SpinTires.exe 0x004b2260 _FUN_004b2260 size=1
extern "C" void __cdecl FUN_004b2260(void) {}
// FUNCTION: SpinTires.exe 0x004b2bd0 _FUN_004b2bd0 size=1
extern "C" void __cdecl FUN_004b2bd0(void) {}
// FUNCTION: SpinTires.exe 0x004b2da0 _FUN_004b2da0 size=1
extern "C" void __cdecl FUN_004b2da0(void) {}
// FUNCTION: SpinTires.exe 0x004b2f90 _FUN_004b2f90 size=1
extern "C" void __cdecl FUN_004b2f90(void) {}
// FUNCTION: SpinTires.exe 0x004b3160 _FUN_004b3160 size=1
extern "C" void __cdecl FUN_004b3160(void) {}
// FUNCTION: SpinTires.exe 0x004b3330 _FUN_004b3330 size=1
extern "C" void __cdecl FUN_004b3330(void) {}
// FUNCTION: SpinTires.exe 0x004b3520 _FUN_004b3520 size=1
extern "C" void __cdecl FUN_004b3520(void) {}
// FUNCTION: SpinTires.exe 0x004b3710 _FUN_004b3710 size=1
extern "C" void __cdecl FUN_004b3710(void) {}
// FUNCTION: SpinTires.exe 0x004b38f0 _FUN_004b38f0 size=1
extern "C" void __cdecl FUN_004b38f0(void) {}
// FUNCTION: SpinTires.exe 0x004b3bb0 _FUN_004b3bb0 size=1
extern "C" void __cdecl FUN_004b3bb0(void) {}
// FUNCTION: SpinTires.exe 0x004b3c70 _FUN_004b3c70 size=1
extern "C" void __cdecl FUN_004b3c70(void) {}
// FUNCTION: SpinTires.exe 0x004b3ed0 _FUN_004b3ed0 size=1
extern "C" void __cdecl FUN_004b3ed0(void) {}
// FUNCTION: SpinTires.exe 0x004b41c0 _FUN_004b41c0 size=1
extern "C" void __cdecl FUN_004b41c0(void) {}
// FUNCTION: SpinTires.exe 0x004b4a10 _FUN_004b4a10 size=1
extern "C" void __cdecl FUN_004b4a10(void) {}
// FUNCTION: SpinTires.exe 0x004b4aa0 _FUN_004b4aa0 size=1
extern "C" void __cdecl FUN_004b4aa0(void) {}
// FUNCTION: SpinTires.exe 0x004b4df0 _FUN_004b4df0 size=1
extern "C" void __cdecl FUN_004b4df0(void) {}
// FUNCTION: SpinTires.exe 0x004b5320 _FUN_004b5320 size=1
extern "C" void __cdecl FUN_004b5320(void) {}
// FUNCTION: SpinTires.exe 0x004b5690 _FUN_004b5690 size=1
extern "C" void __cdecl FUN_004b5690(void) {}
// FUNCTION: SpinTires.exe 0x004b59f0 _FUN_004b59f0 size=1
extern "C" void __cdecl FUN_004b59f0(void) {}
// FUNCTION: SpinTires.exe 0x004b5cb0 _FUN_004b5cb0 size=1
extern "C" void __cdecl FUN_004b5cb0(void) {}
// FUNCTION: SpinTires.exe 0x004b6040 _FUN_004b6040 size=1
extern "C" void __cdecl FUN_004b6040(void) {}
// FUNCTION: SpinTires.exe 0x004b63a0 _FUN_004b63a0 size=1
extern "C" void __cdecl FUN_004b63a0(void) {}
// FUNCTION: SpinTires.exe 0x004b6f10 _FUN_004b6f10 size=1
extern "C" void __cdecl FUN_004b6f10(void) {}
// FUNCTION: SpinTires.exe 0x004b70a0 _FUN_004b70a0 size=1
extern "C" void __cdecl FUN_004b70a0(void) {}
// FUNCTION: SpinTires.exe 0x004b7600 _FUN_004b7600 size=1
extern "C" void __cdecl FUN_004b7600(void) {}
// FUNCTION: SpinTires.exe 0x004b8b40 _FUN_004b8b40 size=1
extern "C" void __cdecl FUN_004b8b40(void) {}
// FUNCTION: SpinTires.exe 0x004b9c40 _FUN_004b9c40 size=1
extern "C" void __cdecl FUN_004b9c40(void) {}
// FUNCTION: SpinTires.exe 0x004b9d60 _FUN_004b9d60 size=1
extern "C" void __cdecl FUN_004b9d60(void) {}
// FUNCTION: SpinTires.exe 0x004b9eb0 _FUN_004b9eb0 size=1
extern "C" void __cdecl FUN_004b9eb0(void) {}
// FUNCTION: SpinTires.exe 0x004b9f10 _FUN_004b9f10 size=1
extern "C" void __cdecl FUN_004b9f10(void) {}
// FUNCTION: SpinTires.exe 0x004b9fb0 _FUN_004b9fb0 size=1
extern "C" void __cdecl FUN_004b9fb0(void) {}
// FUNCTION: SpinTires.exe 0x004ba010 _FUN_004ba010 size=1
extern "C" void __cdecl FUN_004ba010(void) {}
// FUNCTION: SpinTires.exe 0x004ba0b0 _FUN_004ba0b0 size=1
extern "C" void __cdecl FUN_004ba0b0(void) {}
// FUNCTION: SpinTires.exe 0x004ba110 _FUN_004ba110 size=1
extern "C" void __cdecl FUN_004ba110(void) {}
// FUNCTION: SpinTires.exe 0x004ba1a0 _FUN_004ba1a0 size=1
extern "C" void __cdecl FUN_004ba1a0(void) {}
// FUNCTION: SpinTires.exe 0x004ba2a0 _FUN_004ba2a0 size=1
extern "C" void __cdecl FUN_004ba2a0(void) {}
// FUNCTION: SpinTires.exe 0x004ba310 _FUN_004ba310 size=1
extern "C" void __cdecl FUN_004ba310(void) {}
// FUNCTION: SpinTires.exe 0x004ba3b0 _FUN_004ba3b0 size=1
extern "C" void __cdecl FUN_004ba3b0(void) {}
// FUNCTION: SpinTires.exe 0x004ba410 _FUN_004ba410 size=1
extern "C" void __cdecl FUN_004ba410(void) {}
// FUNCTION: SpinTires.exe 0x004ba4b0 _FUN_004ba4b0 size=1
extern "C" void __cdecl FUN_004ba4b0(void) {}
// FUNCTION: SpinTires.exe 0x004ba5d0 _FUN_004ba5d0 size=1
extern "C" void __cdecl FUN_004ba5d0(void) {}
// FUNCTION: SpinTires.exe 0x004ba6c0 _FUN_004ba6c0 size=1
extern "C" void __cdecl FUN_004ba6c0(void) {}
// FUNCTION: SpinTires.exe 0x004ba720 _FUN_004ba720 size=1
extern "C" void __cdecl FUN_004ba720(void) {}
// FUNCTION: SpinTires.exe 0x004ba730 _FUN_004ba730 size=1
extern "C" void __cdecl FUN_004ba730(void) {}
// FUNCTION: SpinTires.exe 0x004ba7c0 _FUN_004ba7c0 size=1
extern "C" void __cdecl FUN_004ba7c0(void) {}
// FUNCTION: SpinTires.exe 0x004ba850 _FUN_004ba850 size=1
extern "C" void __cdecl FUN_004ba850(void) {}
// FUNCTION: SpinTires.exe 0x004ba930 _FUN_004ba930 size=1
extern "C" void __cdecl FUN_004ba930(void) {}
// FUNCTION: SpinTires.exe 0x004ba9d0 _FUN_004ba9d0 size=1
extern "C" void __cdecl FUN_004ba9d0(void) {}
// FUNCTION: SpinTires.exe 0x004baba0 _FUN_004baba0 size=1
extern "C" void __cdecl FUN_004baba0(void) {}
// FUNCTION: SpinTires.exe 0x004baec0 _FUN_004baec0 size=1
extern "C" void __cdecl FUN_004baec0(void) {}
// FUNCTION: SpinTires.exe 0x004bb0f0 _FUN_004bb0f0 size=1
extern "C" void __cdecl FUN_004bb0f0(void) {}
// FUNCTION: SpinTires.exe 0x004bb180 _FUN_004bb180 size=1
extern "C" void __cdecl FUN_004bb180(void) {}
// FUNCTION: SpinTires.exe 0x004bb410 _FUN_004bb410 size=1
extern "C" void __cdecl FUN_004bb410(void) {}
// FUNCTION: SpinTires.exe 0x004bb550 _FUN_004bb550 size=1
extern "C" void __cdecl FUN_004bb550(void) {}
// FUNCTION: SpinTires.exe 0x004bb670 _FUN_004bb670 size=1
extern "C" void __cdecl FUN_004bb670(void) {}
// FUNCTION: SpinTires.exe 0x004bb730 _FUN_004bb730 size=1
extern "C" void __cdecl FUN_004bb730(void) {}
// FUNCTION: SpinTires.exe 0x004bb8b0 _FUN_004bb8b0 size=1
extern "C" void __cdecl FUN_004bb8b0(void) {}
// FUNCTION: SpinTires.exe 0x004bb920 _FUN_004bb920 size=1
extern "C" void __cdecl FUN_004bb920(void) {}
// FUNCTION: SpinTires.exe 0x004bb970 _FUN_004bb970 size=1
extern "C" void __cdecl FUN_004bb970(void) {}
// FUNCTION: SpinTires.exe 0x004bb9e0 _FUN_004bb9e0 size=1
extern "C" void __cdecl FUN_004bb9e0(void) {}
// FUNCTION: SpinTires.exe 0x004bba30 _FUN_004bba30 size=1
extern "C" void __cdecl FUN_004bba30(void) {}
// FUNCTION: SpinTires.exe 0x004bbaa0 _FUN_004bbaa0 size=1
extern "C" void __cdecl FUN_004bbaa0(void) {}
// FUNCTION: SpinTires.exe 0x004bbaf0 _FUN_004bbaf0 size=1
extern "C" void __cdecl FUN_004bbaf0(void) {}
// FUNCTION: SpinTires.exe 0x004bbb60 _FUN_004bbb60 size=1
extern "C" void __cdecl FUN_004bbb60(void) {}
// FUNCTION: SpinTires.exe 0x004bbbb0 _FUN_004bbbb0 size=1
extern "C" void __cdecl FUN_004bbbb0(void) {}
// FUNCTION: SpinTires.exe 0x004bbc20 _FUN_004bbc20 size=1
extern "C" void __cdecl FUN_004bbc20(void) {}
// FUNCTION: SpinTires.exe 0x004bbc70 _FUN_004bbc70 size=1
extern "C" void __cdecl FUN_004bbc70(void) {}
// FUNCTION: SpinTires.exe 0x004bbce0 _FUN_004bbce0 size=1
extern "C" void __cdecl FUN_004bbce0(void) {}
// FUNCTION: SpinTires.exe 0x004bbdc0 _FUN_004bbdc0 size=1
extern "C" void __cdecl FUN_004bbdc0(void) {}
// FUNCTION: SpinTires.exe 0x004bbf50 _FUN_004bbf50 size=1
extern "C" void __cdecl FUN_004bbf50(void) {}
// FUNCTION: SpinTires.exe 0x004bbf70 _FUN_004bbf70 size=1
extern "C" void __cdecl FUN_004bbf70(void) {}
// FUNCTION: SpinTires.exe 0x004bbfa0 _FUN_004bbfa0 size=1
extern "C" void __cdecl FUN_004bbfa0(void) {}
// FUNCTION: SpinTires.exe 0x004bc0a0 _FUN_004bc0a0 size=1
extern "C" void __cdecl FUN_004bc0a0(void) {}
// FUNCTION: SpinTires.exe 0x004bc100 _FUN_004bc100 size=1
extern "C" void __cdecl FUN_004bc100(void) {}
// FUNCTION: SpinTires.exe 0x004bc170 _FUN_004bc170 size=1
extern "C" void __cdecl FUN_004bc170(void) {}
// FUNCTION: SpinTires.exe 0x004bc4a0 _FUN_004bc4a0 size=1
extern "C" void __cdecl FUN_004bc4a0(void) {}
// FUNCTION: SpinTires.exe 0x004bc9e0 _FUN_004bc9e0 size=1
extern "C" void __cdecl FUN_004bc9e0(void) {}
// FUNCTION: SpinTires.exe 0x004bca60 _FUN_004bca60 size=1
extern "C" void __cdecl FUN_004bca60(void) {}
// FUNCTION: SpinTires.exe 0x004bca90 _FUN_004bca90 size=1
extern "C" void __cdecl FUN_004bca90(void) {}
// FUNCTION: SpinTires.exe 0x004bcac0 _FUN_004bcac0 size=1
extern "C" void __cdecl FUN_004bcac0(void) {}
// FUNCTION: SpinTires.exe 0x004bcaf0 _FUN_004bcaf0 size=1
extern "C" void __cdecl FUN_004bcaf0(void) {}
// FUNCTION: SpinTires.exe 0x004bcb20 _FUN_004bcb20 size=1
extern "C" void __cdecl FUN_004bcb20(void) {}
// FUNCTION: SpinTires.exe 0x004bcc30 _FUN_004bcc30 size=1
extern "C" void __cdecl FUN_004bcc30(void) {}
// FUNCTION: SpinTires.exe 0x004bcc60 _FUN_004bcc60 size=1
extern "C" void __cdecl FUN_004bcc60(void) {}
// FUNCTION: SpinTires.exe 0x004bcc90 _FUN_004bcc90 size=1
extern "C" void __cdecl FUN_004bcc90(void) {}
// FUNCTION: SpinTires.exe 0x004bdb10 _FUN_004bdb10 size=1
extern "C" void __cdecl FUN_004bdb10(void) {}
// FUNCTION: SpinTires.exe 0x004bdb90 _FUN_004bdb90 size=1
extern "C" void __cdecl FUN_004bdb90(void) {}
// FUNCTION: SpinTires.exe 0x004bdbc0 _FUN_004bdbc0 size=1
extern "C" void __cdecl FUN_004bdbc0(void) {}
// FUNCTION: SpinTires.exe 0x004bdbf0 _FUN_004bdbf0 size=1
extern "C" void __cdecl FUN_004bdbf0(void) {}
// FUNCTION: SpinTires.exe 0x004bdc20 _FUN_004bdc20 size=1
extern "C" void __cdecl FUN_004bdc20(void) {}
// FUNCTION: SpinTires.exe 0x004bdc50 _FUN_004bdc50 size=1
extern "C" void __cdecl FUN_004bdc50(void) {}
// FUNCTION: SpinTires.exe 0x004bdd90 _FUN_004bdd90 size=1
extern "C" void __cdecl FUN_004bdd90(void) {}
// FUNCTION: SpinTires.exe 0x004bddc0 _FUN_004bddc0 size=1
extern "C" void __cdecl FUN_004bddc0(void) {}
// FUNCTION: SpinTires.exe 0x004bddf0 _FUN_004bddf0 size=1
extern "C" void __cdecl FUN_004bddf0(void) {}
// FUNCTION: SpinTires.exe 0x004be010 _FUN_004be010 size=1
extern "C" void __cdecl FUN_004be010(void) {}
// FUNCTION: SpinTires.exe 0x004be040 _FUN_004be040 size=1
extern "C" void __cdecl FUN_004be040(void) {}
// FUNCTION: SpinTires.exe 0x004bfed0 _FUN_004bfed0 size=1
extern "C" void __cdecl FUN_004bfed0(void) {}
// FUNCTION: SpinTires.exe 0x004bff80 _FUN_004bff80 size=1
extern "C" void __cdecl FUN_004bff80(void) {}

// ===== constant getters ==================================================
// `mov eax, imm32; ret` magic-constant accessors (unsigned-division family).
// FUNCTION: SpinTires.exe 0x004a5ad0 _FUN_004a5ad0 size=3
extern "C" s32 __cdecl FUN_004a5ad0(void) { return 0; }
// FUNCTION: SpinTires.exe 0x004a5ae0 _FUN_004a5ae0 size=3
extern "C" s32 __cdecl FUN_004a5ae0(void) { return 0; }
// FUNCTION: SpinTires.exe 0x004b5ca0 _FUN_004b5ca0 size=6
extern "C" u32 __cdecl FUN_004b5ca0(void) { return 0x01c71c71u; }
// FUNCTION: SpinTires.exe 0x004b8a40 _FUN_004b8a40 size=6
extern "C" u32 __cdecl FUN_004b8a40(void) { return 0x01c71c71u; }
// FUNCTION: SpinTires.exe 0x004a3690 _FUN_004a3690 size=6
extern "C" u32 __cdecl FUN_004a3690(void) { return 0x02762762u; }
// FUNCTION: SpinTires.exe 0x004a41f0 _FUN_004a41f0 size=6
extern "C" u32 __cdecl FUN_004a41f0(void) { return 0x02762762u; }
// FUNCTION: SpinTires.exe 0x004b6030 _FUN_004b6030 size=6
extern "C" u32 __cdecl FUN_004b6030(void) { return 0x028f5c28u; }
// FUNCTION: SpinTires.exe 0x004b6ae0 _FUN_004b6ae0 size=6
extern "C" u32 __cdecl FUN_004b6ae0(void) { return 0x028f5c28u; }
// FUNCTION: SpinTires.exe 0x004b8a50 _FUN_004b8a50 size=6
extern "C" u32 __cdecl FUN_004b8a50(void) { return 0x028f5c28u; }
// FUNCTION: SpinTires.exe 0x004b8ad0 _FUN_004b8ad0 size=6
extern "C" u32 __cdecl FUN_004b8ad0(void) { return 0x028f5c28u; }
// FUNCTION: SpinTires.exe 0x004b5310 _FUN_004b5310 size=6
extern "C" u32 __cdecl FUN_004b5310(void) { return 0x02aaaaaau; }
// FUNCTION: SpinTires.exe 0x004b6f00 _FUN_004b6f00 size=6
extern "C" u32 __cdecl FUN_004b6f00(void) { return 0x02aaaaaau; }
// FUNCTION: SpinTires.exe 0x004b8a10 _FUN_004b8a10 size=6
extern "C" u32 __cdecl FUN_004b8a10(void) { return 0x02aaaaaau; }
// FUNCTION: SpinTires.exe 0x004b8ae0 _FUN_004b8ae0 size=6
extern "C" u32 __cdecl FUN_004b8ae0(void) { return 0x02aaaaaau; }
// FUNCTION: SpinTires.exe 0x004aa5d0 _FUN_004aa5d0 size=6
extern "C" u32 __cdecl FUN_004aa5d0(void) { return 0x02e8ba2eu; }
// FUNCTION: SpinTires.exe 0x004aae60 _FUN_004aae60 size=6
extern "C" u32 __cdecl FUN_004aae60(void) { return 0x02e8ba2eu; }
// FUNCTION: SpinTires.exe 0x004aba40 _FUN_004aba40 size=6
extern "C" u32 __cdecl FUN_004aba40(void) { return 0x02e8ba2eu; }
// FUNCTION: SpinTires.exe 0x004abff0 _FUN_004abff0 size=6
extern "C" u32 __cdecl FUN_004abff0(void) { return 0x02e8ba2eu; }
// FUNCTION: SpinTires.exe 0x004b5680 _FUN_004b5680 size=6
extern "C" u32 __cdecl FUN_004b5680(void) { return 0x030c30c3u; }
// FUNCTION: SpinTires.exe 0x004b8a20 _FUN_004b8a20 size=6
extern "C" u32 __cdecl FUN_004b8a20(void) { return 0x030c30c3u; }
// FUNCTION: SpinTires.exe 0x004a3270 _FUN_004a3270 size=6
extern "C" u32 __cdecl FUN_004a3270(void) { return 0x03333333u; }
// FUNCTION: SpinTires.exe 0x004a41e0 _FUN_004a41e0 size=6
extern "C" u32 __cdecl FUN_004a41e0(void) { return 0x03333333u; }
// FUNCTION: SpinTires.exe 0x004a3950 _FUN_004a3950 size=6
extern "C" u32 __cdecl FUN_004a3950(void) { return 0x04444444u; }
// FUNCTION: SpinTires.exe 0x004a4220 _FUN_004a4220 size=6
extern "C" u32 __cdecl FUN_004a4220(void) { return 0x04444444u; }
// FUNCTION: SpinTires.exe 0x004a3860 _FUN_004a3860 size=6
extern "C" u32 __cdecl FUN_004a3860(void) { return 0x04924924u; }
// FUNCTION: SpinTires.exe 0x004a3fc0 _FUN_004a3fc0 size=6
extern "C" u32 __cdecl FUN_004a3fc0(void) { return 0x04924924u; }
// FUNCTION: SpinTires.exe 0x004a4210 _FUN_004a4210 size=6
extern "C" u32 __cdecl FUN_004a4210(void) { return 0x04924924u; }
// FUNCTION: SpinTires.exe 0x004a4570 _FUN_004a4570 size=6
extern "C" u32 __cdecl FUN_004a4570(void) { return 0x04924924u; }
// FUNCTION: SpinTires.exe 0x004abb20 _FUN_004abb20 size=6
extern "C" u32 __cdecl FUN_004abb20(void) { return 0x04924924u; }
// FUNCTION: SpinTires.exe 0x004ac670 _FUN_004ac670 size=6
extern "C" u32 __cdecl FUN_004ac670(void) { return 0x04924924u; }
// FUNCTION: SpinTires.exe 0x004b4e20 _FUN_004b4e20 size=6
extern "C" u32 __cdecl FUN_004b4e20(void) { return 0x04ec4ec4u; }
// FUNCTION: SpinTires.exe 0x004b6390 _FUN_004b6390 size=6
extern "C" u32 __cdecl FUN_004b6390(void) { return 0x04ec4ec4u; }
// FUNCTION: SpinTires.exe 0x004b8670 _FUN_004b8670 size=6
extern "C" u32 __cdecl FUN_004b8670(void) { return 0x04ec4ec4u; }
// FUNCTION: SpinTires.exe 0x004b8a00 _FUN_004b8a00 size=6
extern "C" u32 __cdecl FUN_004b8a00(void) { return 0x04ec4ec4u; }
// FUNCTION: SpinTires.exe 0x004b8a60 _FUN_004b8a60 size=6
extern "C" u32 __cdecl FUN_004b8a60(void) { return 0x04ec4ec4u; }
// FUNCTION: SpinTires.exe 0x004b4480 _FUN_004b4480 size=6
extern "C" u32 __cdecl FUN_004b4480(void) { return 0x05555555u; }
// FUNCTION: SpinTires.exe 0x004b8530 _FUN_004b8530 size=6
extern "C" u32 __cdecl FUN_004b8530(void) { return 0x05555555u; }
// FUNCTION: SpinTires.exe 0x004b66f0 _FUN_004b66f0 size=6
extern "C" u32 __cdecl FUN_004b66f0(void) { return 0x07ffffffu; }
// FUNCTION: SpinTires.exe 0x004b8a70 _FUN_004b8a70 size=6
extern "C" u32 __cdecl FUN_004b8a70(void) { return 0x07ffffffu; }
// FUNCTION: SpinTires.exe 0x004a4340 _FUN_004a4340 size=6
extern "C" u32 __cdecl FUN_004a4340(void) { return 0x09249249u; }
// FUNCTION: SpinTires.exe 0x004b75f0 _FUN_004b75f0 size=6
extern "C" u32 __cdecl FUN_004b75f0(void) { return 0x09249249u; }
// FUNCTION: SpinTires.exe 0x004b8be0 _FUN_004b8be0 size=6
extern "C" u32 __cdecl FUN_004b8be0(void) { return 0x09249249u; }
// FUNCTION: SpinTires.exe 0x004a3a40 _FUN_004a3a40 size=6
extern "C" u32 __cdecl FUN_004a3a40(void) { return 0x0aaaaaaau; }
// FUNCTION: SpinTires.exe 0x004a4230 _FUN_004a4230 size=6
extern "C" u32 __cdecl FUN_004a4230(void) { return 0x0aaaaaaau; }
// FUNCTION: SpinTires.exe 0x004b8890 _FUN_004b8890 size=6
extern "C" u32 __cdecl FUN_004b8890(void) { return 0x0aaaaaaau; }
// FUNCTION: SpinTires.exe 0x004b8b30 _FUN_004b8b30 size=6
extern "C" u32 __cdecl FUN_004b8b30(void) { return 0x0fffffffu; }
// FUNCTION: SpinTires.exe 0x004b93c0 _FUN_004b93c0 size=6
extern "C" u32 __cdecl FUN_004b93c0(void) { return 0x0fffffffu; }
// FUNCTION: SpinTires.exe 0x004a3780 _FUN_004a3780 size=6
extern "C" u32 __cdecl FUN_004a3780(void) { return 0x1fffffffu; }
// FUNCTION: SpinTires.exe 0x004a4200 _FUN_004a4200 size=6
extern "C" u32 __cdecl FUN_004a4200(void) { return 0x1fffffffu; }
// FUNCTION: SpinTires.exe 0x004ab2b0 _FUN_004ab2b0 size=6
extern "C" u32 __cdecl FUN_004ab2b0(void) { return 0x1fffffffu; }
// FUNCTION: SpinTires.exe 0x004ac000 _FUN_004ac000 size=6
extern "C" u32 __cdecl FUN_004ac000(void) { return 0x1fffffffu; }
// FUNCTION: SpinTires.exe 0x004a9960 _FUN_004a9960 size=6
extern "C" u32 __cdecl FUN_004a9960(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x004a9c50 _FUN_004a9c50 size=6
extern "C" u32 __cdecl FUN_004a9c50(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x004a9f90 _FUN_004a9f90 size=6
extern "C" u32 __cdecl FUN_004a9f90(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x004aa2d0 _FUN_004aa2d0 size=6
extern "C" u32 __cdecl FUN_004aa2d0(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x004aba00 _FUN_004aba00 size=6
extern "C" u32 __cdecl FUN_004aba00(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x004aba10 _FUN_004aba10 size=6
extern "C" u32 __cdecl FUN_004aba10(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x004aba20 _FUN_004aba20 size=6
extern "C" u32 __cdecl FUN_004aba20(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x004aba30 _FUN_004aba30 size=6
extern "C" u32 __cdecl FUN_004aba30(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x004b59e0 _FUN_004b59e0 size=6
extern "C" u32 __cdecl FUN_004b59e0(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x004b7000 _FUN_004b7000 size=6
extern "C" u32 __cdecl FUN_004b7000(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x004b8a30 _FUN_004b8a30 size=6
extern "C" u32 __cdecl FUN_004b8a30(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x004b8b20 _FUN_004b8b20 size=6
extern "C" u32 __cdecl FUN_004b8b20(void) { return 0x3fffffffu; }

// ===== global getters ====================================================
// FUNCTION: SpinTires.exe 0x004a6e40 _FUN_004a6e40 size=6
// RELOC: 0x1 DIR32 _g_exe_f_00CCEFA8
extern "C" s32 __cdecl FUN_004a6e40(void) { return g_exe_f_00CCEFA8; }

// ===== boolean getters ====================================================
// FUNCTION: SpinTires.exe 0x004a6610 _FUN_004a6610 size=3
extern "C" bool __cdecl FUN_004a6610(void) { return true; }
// FUNCTION: SpinTires.exe 0x004a6740 _FUN_004a6740 size=3
extern "C" bool __cdecl FUN_004a6740(void) { return true; }

// ===== element-size constant getters =====================================
// FUNCTION: SpinTires.exe 0x004a09c0 _FUN_004a09c0 size=6
extern "C" u32 __cdecl FUN_004a09c0(void) { return 0x18u; }
// FUNCTION: SpinTires.exe 0x004a1100 _FUN_004a1100 size=6
extern "C" u32 __cdecl FUN_004a1100(void) { return 0x18u; }
// FUNCTION: SpinTires.exe 0x004a0e10 _FUN_004a0e10 size=6
extern "C" u32 __cdecl FUN_004a0e10(void) { return 0x10u; }
// FUNCTION: SpinTires.exe 0x004a0f20 _FUN_004a0f20 size=6
extern "C" u32 __cdecl FUN_004a0f20(void) { return 0x10u; }
// FUNCTION: SpinTires.exe 0x004a1060 _FUN_004a1060 size=6
extern "C" u32 __cdecl FUN_004a1060(void) { return 0x10u; }
// FUNCTION: SpinTires.exe 0x004a0fc0 _FUN_004a0fc0 size=6
extern "C" u32 __cdecl FUN_004a0fc0(void) { return 0x1u; }
// FUNCTION: SpinTires.exe 0x004a66d0 _FUN_004a66d0 size=6
extern "C" u32 __cdecl FUN_004a66d0(void) { return 0x1u; }
// FUNCTION: SpinTires.exe 0x004b08a0 _FUN_004b08a0 size=6
extern "C" u32 __cdecl FUN_004b08a0(void) { return 0xcc4b10u; }

// ===== vtable-store initialisers =========================================
// FUNCTION: SpinTires.exe 0x004a6450 @FUN_004a6450@4 size=7
// RELOC: 0x2 DIR32 _g_exe_f_00BECE58
extern "C" void __fastcall FUN_004a6450(exe_f::S_set0* self) {
    self->m_0 = (u32)&g_exe_f_00BECE58;
}
// FUNCTION: SpinTires.exe 0x004a65c0 @FUN_004a65c0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_f_00BECE58
extern "C" void __fastcall FUN_004a65c0(exe_f::S_set0* self) {
    self->m_0 = (u32)&g_exe_f_00BECE58;
}
// FUNCTION: SpinTires.exe 0x004a6750 @FUN_004a6750@4 size=7
// RELOC: 0x2 DIR32 _g_exe_f_00BECE58
extern "C" void __fastcall FUN_004a6750(exe_f::S_set0* self) {
    self->m_0 = (u32)&g_exe_f_00BECE58;
}
// FUNCTION: SpinTires.exe 0x004a6600 @FUN_004a6600@4 size=7
// RELOC: 0x2 DIR32 _g_exe_f_00BF5F2C
extern "C" void __fastcall FUN_004a6600(exe_f::S_set0* self) {
    self->m_0 = (u32)&g_exe_f_00BF5F2C;
}

// ===== pointer getter ====================================================
// FUNCTION: SpinTires.exe 0x004b06f0 @FUN_004b06f0@4 size=7
extern "C" u8* __fastcall FUN_004b06f0(exe_f::S_004b06f0* self) {
    return &self->m_140;
}

// ===== global-pool cleanup wrappers ======================================
extern "C" void __cdecl FUN_00593f9a(void* p);
// FUNCTION: SpinTires.exe 0x004a7bb0 _FUN_004a7bb0 size=13
// RELOC: 0x1 DIR32 _g_exe_f_00CCE5D4
// RELOC: 0x7 REL32 _FUN_00593f9a
extern "C" void __cdecl FUN_004a7bb0(void) {
    FUN_00593f9a(g_exe_f_00CCE5D4);
}
// FUNCTION: SpinTires.exe 0x004a8400 _FUN_004a8400 size=13
// RELOC: 0x1 DIR32 _g_exe_f_00CCE5D4
// RELOC: 0x7 REL32 _FUN_00593f9a
extern "C" void __cdecl FUN_004a8400(void) {
    FUN_00593f9a(g_exe_f_00CCE5D4);
}
// FUNCTION: SpinTires.exe 0x004a7bc0 _FUN_004a7bc0 size=13
// RELOC: 0x1 DIR32 _g_exe_f_00CCE644
// RELOC: 0x7 REL32 _FUN_00593f9a
extern "C" void __cdecl FUN_004a7bc0(void) {
    FUN_00593f9a(g_exe_f_00CCE644);
}
// FUNCTION: SpinTires.exe 0x004a87d0 _FUN_004a87d0 size=13
// RELOC: 0x1 DIR32 _g_exe_f_00CCE644
// RELOC: 0x7 REL32 _FUN_00593f9a
extern "C" void __cdecl FUN_004a87d0(void) {
    FUN_00593f9a(g_exe_f_00CCE644);
}
// FUNCTION: SpinTires.exe 0x004a7bd0 _FUN_004a7bd0 size=13
// RELOC: 0x1 DIR32 _g_exe_f_00CCE690
// RELOC: 0x7 REL32 _FUN_00593f9a
extern "C" void __cdecl FUN_004a7bd0(void) {
    FUN_00593f9a(g_exe_f_00CCE690);
}
// FUNCTION: SpinTires.exe 0x004a8b80 _FUN_004a8b80 size=13
// RELOC: 0x1 DIR32 _g_exe_f_00CCE690
// RELOC: 0x7 REL32 _FUN_00593f9a
extern "C" void __cdecl FUN_004a8b80(void) {
    FUN_00593f9a(g_exe_f_00CCE690);
}
// FUNCTION: SpinTires.exe 0x004a7c50 _FUN_004a7c50 size=13
// RELOC: 0x1 DIR32 _g_exe_f_00CCE614
// RELOC: 0x7 REL32 _FUN_00593f9a
extern "C" void __cdecl FUN_004a7c50(void) {
    FUN_00593f9a(g_exe_f_00CCE614);
}
// FUNCTION: SpinTires.exe 0x004a93f0 _FUN_004a93f0 size=13
// RELOC: 0x1 DIR32 _g_exe_f_00CCE614
// RELOC: 0x7 REL32 _FUN_00593f9a
extern "C" void __cdecl FUN_004a93f0(void) {
    FUN_00593f9a(g_exe_f_00CCE614);
}

// ===== pool-array teardown (49B / 61B template family) ====================

// FUNCTION: SpinTires.exe 0x004a8360 _FUN_004a8360 size=49
// RELOC: 0x1 DIR32 _g_exe_f_00CCE5E0
// RELOC: 0xb REL32 _FUN_00593f9a
// RELOC: 0x14 DIR32 _g_exe_f_00CCE5E0
// RELOC: 0x1e DIR32 _g_exe_f_00CCE5E4
// RELOC: 0x28 DIR32 _g_exe_f_00CCE5E8
extern "C" void __cdecl FUN_004a8360(void) {
    if (g_exe_f_00CCE5E0) FUN_00593f9a((void*)g_exe_f_00CCE5E0);
    g_exe_f_00CCE5E0 = 0;
    g_exe_f_00CCE5E4 = 0;
    g_exe_f_00CCE5E8 = 0;
}
// FUNCTION: SpinTires.exe 0x004a8560 _FUN_004a8560 size=49
// RELOC: 0x1 DIR32 _g_exe_f_00CCE650
// RELOC: 0xb REL32 _FUN_00593f9a
// RELOC: 0x14 DIR32 _g_exe_f_00CCE650
// RELOC: 0x1e DIR32 _g_exe_f_00CCE654
// RELOC: 0x28 DIR32 _g_exe_f_00CCE658
extern "C" void __cdecl FUN_004a8560(void) {
    if (g_exe_f_00CCE650) FUN_00593f9a((void*)g_exe_f_00CCE650);
    g_exe_f_00CCE650 = 0;
    g_exe_f_00CCE654 = 0;
    g_exe_f_00CCE658 = 0;
}
// FUNCTION: SpinTires.exe 0x004a8ae0 _FUN_004a8ae0 size=49
// RELOC: 0x1 DIR32 _g_exe_f_00CCE69C
// RELOC: 0xb REL32 _FUN_00593f9a
// RELOC: 0x14 DIR32 _g_exe_f_00CCE69C
// RELOC: 0x1e DIR32 _g_exe_f_00CCE6A0
// RELOC: 0x28 DIR32 _g_exe_f_00CCE6A4
extern "C" void __cdecl FUN_004a8ae0(void) {
    if (g_exe_f_00CCE69C) FUN_00593f9a((void*)g_exe_f_00CCE69C);
    g_exe_f_00CCE69C = 0;
    g_exe_f_00CCE6A0 = 0;
    g_exe_f_00CCE6A4 = 0;
}

// FUNCTION: SpinTires.exe 0x004a6ec0 _FUN_004a6ec0 size=61
// RELOC: 0x1 DIR32 _g_exe_f_00CCE5E0
// RELOC: 0xb REL32 _FUN_00593f9a
// RELOC: 0x13 DIR32 _g_exe_f_00CCE5D4
// RELOC: 0x1a DIR32 _g_exe_f_00CCE5E0
// RELOC: 0x24 DIR32 _g_exe_f_00CCE5E4
// RELOC: 0x2e DIR32 _g_exe_f_00CCE5E8
// RELOC: 0x37 REL32 _FUN_00593f9a
extern "C" void __cdecl FUN_004a6ec0(void) {
    if (g_exe_f_00CCE5E0) FUN_00593f9a((void*)g_exe_f_00CCE5E0);
    g_exe_f_00CCE5E0 = 0;
    g_exe_f_00CCE5E4 = 0;
    g_exe_f_00CCE5E8 = 0;
    FUN_00593f9a(g_exe_f_00CCE5D4);
}
// FUNCTION: SpinTires.exe 0x004a7070 _FUN_004a7070 size=61
// RELOC: 0x1 DIR32 _g_exe_f_00CCE650
// RELOC: 0xb REL32 _FUN_00593f9a
// RELOC: 0x13 DIR32 _g_exe_f_00CCE644
// RELOC: 0x1a DIR32 _g_exe_f_00CCE650
// RELOC: 0x24 DIR32 _g_exe_f_00CCE654
// RELOC: 0x2e DIR32 _g_exe_f_00CCE658
// RELOC: 0x37 REL32 _FUN_00593f9a
extern "C" void __cdecl FUN_004a7070(void) {
    if (g_exe_f_00CCE650) FUN_00593f9a((void*)g_exe_f_00CCE650);
    g_exe_f_00CCE650 = 0;
    g_exe_f_00CCE654 = 0;
    g_exe_f_00CCE658 = 0;
    FUN_00593f9a(g_exe_f_00CCE644);
}
// FUNCTION: SpinTires.exe 0x004a7370 _FUN_004a7370 size=61
// RELOC: 0x1 DIR32 _g_exe_f_00CCE69C
// RELOC: 0xb REL32 _FUN_00593f9a
// RELOC: 0x13 DIR32 _g_exe_f_00CCE690
// RELOC: 0x1a DIR32 _g_exe_f_00CCE69C
// RELOC: 0x24 DIR32 _g_exe_f_00CCE6A0
// RELOC: 0x2e DIR32 _g_exe_f_00CCE6A4
// RELOC: 0x37 REL32 _FUN_00593f9a
extern "C" void __cdecl FUN_004a7370(void) {
    if (g_exe_f_00CCE69C) FUN_00593f9a((void*)g_exe_f_00CCE69C);
    g_exe_f_00CCE69C = 0;
    g_exe_f_00CCE6A0 = 0;
    g_exe_f_00CCE6A4 = 0;
    FUN_00593f9a(g_exe_f_00CCE690);
}

// ===== TLS-backed pool dispatch (0x00cba834 TLS slot at +0x2c) ============

extern "C" unsigned long g_ExeF_TlsIndex; // 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

namespace exe_f {
struct TlsVtbl {
    void* m_pad0;                             // +0x00
    u8* (__stdcall *slot1)(u32 p);            // +0x04
    void (__stdcall *slot2)(u32 p, u16 v);    // +0x08
};
struct TlsHolder {
    TlsVtbl* m_vt;                            // +0x00
};
struct TlsBlock {
    u8 m_pad00[0x2c];                         // +0x00..+0x2b
    TlsHolder* m_holder;                      // +0x2c
};
DECOMP_OFFSET_ASSERT(TlsVtbl, slot1, 4);
DECOMP_OFFSET_ASSERT(TlsVtbl, slot2, 8);
DECOMP_OFFSET_ASSERT(TlsBlock, m_holder, 0x2c);
} // namespace exe_f

// FUNCTION: SpinTires.exe 0x004a64f0 _FUN_004a64f0 size=25
// RELOC: 0x1 DIR32 _g_ExeF_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004a64f0(void) {
    exe_f::TlsBlock* b = (exe_f::TlsBlock*)TlsGetValue(g_ExeF_TlsIndex);
    b->m_holder->m_vt->slot1(0x50);
}
// FUNCTION: SpinTires.exe 0x004a67c0 _FUN_004a67c0 size=34
// RELOC: 0x1 DIR32 _g_ExeF_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004a67c0(u32 p) {
    exe_f::TlsBlock* b = (exe_f::TlsBlock*)TlsGetValue(g_ExeF_TlsIndex);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}
// FUNCTION: SpinTires.exe 0x004b04d0 _FUN_004b04d0 size=34
// RELOC: 0x1 DIR32 _g_ExeF_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004b04d0(u32 p) {
    exe_f::TlsBlock* b = (exe_f::TlsBlock*)TlsGetValue(g_ExeF_TlsIndex);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}
// FUNCTION: SpinTires.exe 0x004b0840 _FUN_004b0840 size=34
// RELOC: 0x1 DIR32 _g_ExeF_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004b0840(u32 p) {
    exe_f::TlsBlock* b = (exe_f::TlsBlock*)TlsGetValue(g_ExeF_TlsIndex);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}
// FUNCTION: SpinTires.exe 0x004b08d0 _FUN_004b08d0 size=34
// RELOC: 0x1 DIR32 _g_ExeF_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004b08d0(u32 p) {
    exe_f::TlsBlock* b = (exe_f::TlsBlock*)TlsGetValue(g_ExeF_TlsIndex);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// ===== small standard-ABI wrappers =======================================

// FUNCTION: SpinTires.exe 0x004a63b0 @FUN_004a63b0@4 size=18
// RELOC: 0x7 REL32 _FUN_00403b20
extern "C" s32* __cdecl FUN_00403b20(void);
extern "C" void __fastcall FUN_004a63b0(u32* self) {
    *self = 0x00c52320u;
    *FUN_00403b20() = 0;
}

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
// FUNCTION: SpinTires.exe 0x004a00a0 @FUN_004a00a0@4 size=8
// RELOC: 0x3 DIR32 __imp__DeleteCriticalSection@4
extern "C" void __fastcall FUN_004a00a0(void* self) {
    DeleteCriticalSection(self);
}

// ===== MSVCP90 std::basic_string destructor thunks ========================
extern "C" __declspec(dllimport) void __fastcall ExeF_StdStringDtor(void* self);
// FUNCTION: SpinTires.exe 0x004b0bb0 @FUN_004b0bb0@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_004b0bb0(void* self) { ExeF_StdStringDtor(self); }
// FUNCTION: SpinTires.exe 0x004bcb70 @FUN_004bcb70@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_004bcb70(void* self) { ExeF_StdStringDtor(self); }
// FUNCTION: SpinTires.exe 0x004bdca0 @FUN_004bdca0@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_004bdca0(void* self) { ExeF_StdStringDtor(self); }

// ===== pooled-singleton initialisers (8 x 48B MATCH) ========================
// 0x00404710 is an LTCG-outlined array-new helper taking its element count in
// ECX; the standard `__fastcall(u32)` prototype reproduces the call exactly.
// The zero branch resets the head by value (`ExeFSetHead(&g, ExeFPoolHead())`),
// materialising the 4-byte zero struct in eax (`xor eax,eax; mov [g],eax`).
extern "C" void* __fastcall FUN_00404710(u32);

struct ExeFPoolHead { void* m_next; };
static __forceinline void ExeFSetHead(void* dst, ExeFPoolHead v) { *(ExeFPoolHead*)dst = v; }

// FUNCTION: SpinTires.exe 0x004a83d0 _FUN_004a83d0@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_exe_f_00CCE5D4
// RELOC: 0x15 DIR32 _g_exe_f_00CCE5D4
// RELOC: 0x1a DIR32 _g_exe_f_00CCE5D4
// RELOC: 0x24 DIR32 _g_exe_f_00CCE5D4
// RELOC: 0x29 DIR32 _g_exe_f_00CCE5D4
extern "C" void** __stdcall FUN_004a83d0(void*) {
    void* p = FUN_00404710(1);
    if (p) { *(void**)p = &g_exe_f_00CCE5D4; g_exe_f_00CCE5D4 = p; }
    else { ExeFSetHead(&g_exe_f_00CCE5D4, ExeFPoolHead()); }
    return &g_exe_f_00CCE5D4;
}
// FUNCTION: SpinTires.exe 0x004a9ec0 _FUN_004a9ec0@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_exe_f_00CCE5D4
// RELOC: 0x15 DIR32 _g_exe_f_00CCE5D4
// RELOC: 0x1a DIR32 _g_exe_f_00CCE5D4
// RELOC: 0x24 DIR32 _g_exe_f_00CCE5D4
// RELOC: 0x29 DIR32 _g_exe_f_00CCE5D4
extern "C" void** __stdcall FUN_004a9ec0(void*) {
    void* p = FUN_00404710(1);
    if (p) { *(void**)p = &g_exe_f_00CCE5D4; g_exe_f_00CCE5D4 = p; }
    else { ExeFSetHead(&g_exe_f_00CCE5D4, ExeFPoolHead()); }
    return &g_exe_f_00CCE5D4;
}
// FUNCTION: SpinTires.exe 0x004a87a0 _FUN_004a87a0@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_exe_f_00CCE644
// RELOC: 0x15 DIR32 _g_exe_f_00CCE644
// RELOC: 0x1a DIR32 _g_exe_f_00CCE644
// RELOC: 0x24 DIR32 _g_exe_f_00CCE644
// RELOC: 0x29 DIR32 _g_exe_f_00CCE644
extern "C" void** __stdcall FUN_004a87a0(void*) {
    void* p = FUN_00404710(1);
    if (p) { *(void**)p = &g_exe_f_00CCE644; g_exe_f_00CCE644 = p; }
    else { ExeFSetHead(&g_exe_f_00CCE644, ExeFPoolHead()); }
    return &g_exe_f_00CCE644;
}
// FUNCTION: SpinTires.exe 0x004aa040 _FUN_004aa040@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_exe_f_00CCE644
// RELOC: 0x15 DIR32 _g_exe_f_00CCE644
// RELOC: 0x1a DIR32 _g_exe_f_00CCE644
// RELOC: 0x24 DIR32 _g_exe_f_00CCE644
// RELOC: 0x29 DIR32 _g_exe_f_00CCE644
extern "C" void** __stdcall FUN_004aa040(void*) {
    void* p = FUN_00404710(1);
    if (p) { *(void**)p = &g_exe_f_00CCE644; g_exe_f_00CCE644 = p; }
    else { ExeFSetHead(&g_exe_f_00CCE644, ExeFPoolHead()); }
    return &g_exe_f_00CCE644;
}
// FUNCTION: SpinTires.exe 0x004a8b50 _FUN_004a8b50@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_exe_f_00CCE690
// RELOC: 0x15 DIR32 _g_exe_f_00CCE690
// RELOC: 0x1a DIR32 _g_exe_f_00CCE690
// RELOC: 0x24 DIR32 _g_exe_f_00CCE690
// RELOC: 0x29 DIR32 _g_exe_f_00CCE690
extern "C" void** __stdcall FUN_004a8b50(void*) {
    void* p = FUN_00404710(1);
    if (p) { *(void**)p = &g_exe_f_00CCE690; g_exe_f_00CCE690 = p; }
    else { ExeFSetHead(&g_exe_f_00CCE690, ExeFPoolHead()); }
    return &g_exe_f_00CCE690;
}
// FUNCTION: SpinTires.exe 0x004aa540 _FUN_004aa540@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_exe_f_00CCE690
// RELOC: 0x15 DIR32 _g_exe_f_00CCE690
// RELOC: 0x1a DIR32 _g_exe_f_00CCE690
// RELOC: 0x24 DIR32 _g_exe_f_00CCE690
// RELOC: 0x29 DIR32 _g_exe_f_00CCE690
extern "C" void** __stdcall FUN_004aa540(void*) {
    void* p = FUN_00404710(1);
    if (p) { *(void**)p = &g_exe_f_00CCE690; g_exe_f_00CCE690 = p; }
    else { ExeFSetHead(&g_exe_f_00CCE690, ExeFPoolHead()); }
    return &g_exe_f_00CCE690;
}
// FUNCTION: SpinTires.exe 0x004a93c0 _FUN_004a93c0@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_exe_f_00CCE614
// RELOC: 0x15 DIR32 _g_exe_f_00CCE614
// RELOC: 0x1a DIR32 _g_exe_f_00CCE614
// RELOC: 0x24 DIR32 _g_exe_f_00CCE614
// RELOC: 0x29 DIR32 _g_exe_f_00CCE614
extern "C" void** __stdcall FUN_004a93c0(void*) {
    void* p = FUN_00404710(1);
    if (p) { *(void**)p = &g_exe_f_00CCE614; g_exe_f_00CCE614 = p; }
    else { ExeFSetHead(&g_exe_f_00CCE614, ExeFPoolHead()); }
    return &g_exe_f_00CCE614;
}
// FUNCTION: SpinTires.exe 0x004ab240 _FUN_004ab240@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_exe_f_00CCE614
// RELOC: 0x15 DIR32 _g_exe_f_00CCE614
// RELOC: 0x1a DIR32 _g_exe_f_00CCE614
// RELOC: 0x24 DIR32 _g_exe_f_00CCE614
// RELOC: 0x29 DIR32 _g_exe_f_00CCE614
extern "C" void** __stdcall FUN_004ab240(void*) {
    void* p = FUN_00404710(1);
    if (p) { *(void**)p = &g_exe_f_00CCE614; g_exe_f_00CCE614 = p; }
    else { ExeFSetHead(&g_exe_f_00CCE614, ExeFPoolHead()); }
    return &g_exe_f_00CCE614;
}

// ===== tail-jump thunks ===================================================
extern "C" void __cdecl FUN_004a44b0(void);
extern "C" void __cdecl FUN_004a57e0(void);
extern "C" void __cdecl FUN_004a5b60(void);
extern "C" void __cdecl FUN_004a6760(void);
extern "C" void __cdecl FUN_00769080(void);
// FUNCTION: SpinTires.exe 0x004a3ef0 _FUN_004a3ef0 size=5
extern "C" void __cdecl FUN_004a3ef0(void) { FUN_004a44b0(); }
// FUNCTION: SpinTires.exe 0x004a52b0 _FUN_004a52b0 size=5
extern "C" void __cdecl FUN_004a52b0(void) { FUN_004a57e0(); }
// FUNCTION: SpinTires.exe 0x004a5550 _FUN_004a5550 size=5
extern "C" void __cdecl FUN_004a5550(void) { FUN_004a5b60(); }
// FUNCTION: SpinTires.exe 0x004a5690 _FUN_004a5690 size=5
extern "C" void __cdecl FUN_004a5690(void) { FUN_004a57e0(); }
// FUNCTION: SpinTires.exe 0x004a6860 _FUN_004a6860 size=5
extern "C" void __cdecl FUN_004a6860(void) { FUN_004a6760(); }
// FUNCTION: SpinTires.exe 0x004b0930 _FUN_004b0930 size=5
extern "C" void __cdecl FUN_004b0930(void) { FUN_00769080(); }
// FUNCTION: SpinTires.exe 0x004b0b20 _FUN_004b0b20 size=5
extern "C" void __cdecl FUN_004b0b20(void) { FUN_00769080(); }

// ===== pointer-flag getters ==============================================
extern "C" s32* __cdecl FUN_00403b20(void);
// FUNCTION: SpinTires.exe 0x004a0620 _FUN_004a0620 size=15
extern "C" bool __cdecl FUN_004a0620(void) { return *FUN_00403b20() != 0; }
extern "C" s32* __cdecl FUN_00414c00(void);
// FUNCTION: SpinTires.exe 0x004a1580 _FUN_004a1580 size=15
extern "C" bool __cdecl FUN_004a1580(void) { return *FUN_00414c00() != 0; }
extern "C" s32* __cdecl FUN_0043f320(void);
// FUNCTION: SpinTires.exe 0x004a15f0 _FUN_004a15f0 size=15
extern "C" bool __cdecl FUN_004a15f0(void) { return *FUN_0043f320() != 0; }

// ===== checked-size allocation guards =====================================
// `if (n <= 0) { operator_new(0); return; } allocate(n);` -- the tail call is
// kept as a jmp, the zero-size path falls through to the cdecl call.
extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_004a48b0(u32 n);
extern "C" void __fastcall FUN_004a4930(u32 n);
extern "C" void __fastcall FUN_004a49a0(u32 n);
extern "C" void __fastcall FUN_004a4a20(u32 n);
extern "C" void __fastcall FUN_004a4ab0(u32 n);
extern "C" void __fastcall FUN_004a4b30(u32 n);
extern "C" void __fastcall FUN_004ad030(u32 n);
extern "C" void __fastcall FUN_004ad120(u32 n);
extern "C" void __fastcall FUN_004ad1b0(u32 n);
extern "C" void __fastcall FUN_004ad320(u32 n);
extern "C" void __fastcall FUN_004ad420(u32 n);
extern "C" void __fastcall FUN_004ad520(u32 n);
extern "C" void __fastcall FUN_004ad590(u32 n);
extern "C" void __fastcall FUN_004b9c50(u32 n);
extern "C" void __fastcall FUN_004b9ec0(u32 n);
extern "C" void __fastcall FUN_004b9fc0(u32 n);
extern "C" void __fastcall FUN_004ba0c0(u32 n);
extern "C" void __fastcall FUN_004ba1b0(u32 n);
extern "C" void __fastcall FUN_004ba2b0(u32 n);
extern "C" void __fastcall FUN_004ba3c0(u32 n);
extern "C" void __fastcall FUN_004ba4c0(u32 n);
extern "C" void __fastcall FUN_004ba5e0(u32 n);
extern "C" void __fastcall FUN_004ba6d0(u32 n);
extern "C" void __fastcall FUN_004ba740(u32 n);
extern "C" void __fastcall FUN_004ba860(u32 n);
extern "C" void __fastcall FUN_004ba9e0(u32 n);
extern "C" void __fastcall FUN_004bab00(u32 n);
extern "C" void __fastcall FUN_004babb0(u32 n);
extern "C" void __fastcall FUN_004bac60(u32 n);

// FUNCTION: SpinTires.exe 0x004a3670 @FUN_004a3670@4 size=20
extern "C" void __fastcall FUN_004a3670(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004a48b0(n);
}

// FUNCTION: SpinTires.exe 0x004a3760 @FUN_004a3760@4 size=20
extern "C" void __fastcall FUN_004a3760(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004a4930(n);
}

// FUNCTION: SpinTires.exe 0x004a3840 @FUN_004a3840@4 size=20
extern "C" void __fastcall FUN_004a3840(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004a49a0(n);
}

// FUNCTION: SpinTires.exe 0x004a3930 @FUN_004a3930@4 size=20
extern "C" void __fastcall FUN_004a3930(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004a4a20(n);
}

// FUNCTION: SpinTires.exe 0x004a3a20 @FUN_004a3a20@4 size=20
extern "C" void __fastcall FUN_004a3a20(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004a4ab0(n);
}

// FUNCTION: SpinTires.exe 0x004a3b00 @FUN_004a3b00@4 size=20
extern "C" void __fastcall FUN_004a3b00(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004a4b30(n);
}

// FUNCTION: SpinTires.exe 0x004a9bf0 @FUN_004a9bf0@4 size=20
extern "C" void __fastcall FUN_004a9bf0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ad030(n);
}

// FUNCTION: SpinTires.exe 0x004a9f10 @FUN_004a9f10@4 size=20
extern "C" void __fastcall FUN_004a9f10(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ad120(n);
}

// FUNCTION: SpinTires.exe 0x004aa090 @FUN_004aa090@4 size=20
extern "C" void __fastcall FUN_004aa090(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ad1b0(n);
}

// FUNCTION: SpinTires.exe 0x004aa590 @FUN_004aa590@4 size=20
extern "C" void __fastcall FUN_004aa590(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ad320(n);
}

// FUNCTION: SpinTires.exe 0x004aa8f0 @FUN_004aa8f0@4 size=20
extern "C" void __fastcall FUN_004aa8f0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ad420(n);
}

// FUNCTION: SpinTires.exe 0x004ab290 @FUN_004ab290@4 size=20
extern "C" void __fastcall FUN_004ab290(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ad520(n);
}

// FUNCTION: SpinTires.exe 0x004ab370 @FUN_004ab370@4 size=20
extern "C" void __fastcall FUN_004ab370(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ad590(n);
}

// FUNCTION: SpinTires.exe 0x004b4520 @FUN_004b4520@4 size=20
extern "C" void __fastcall FUN_004b4520(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004b9c50(n);
}

// FUNCTION: SpinTires.exe 0x004b52d0 @FUN_004b52d0@4 size=20
extern "C" void __fastcall FUN_004b52d0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004b9ec0(n);
}

// FUNCTION: SpinTires.exe 0x004b5640 @FUN_004b5640@4 size=20
extern "C" void __fastcall FUN_004b5640(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004b9fc0(n);
}

// FUNCTION: SpinTires.exe 0x004b59a0 @FUN_004b59a0@4 size=20
extern "C" void __fastcall FUN_004b59a0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ba0c0(n);
}

// FUNCTION: SpinTires.exe 0x004b5c60 @FUN_004b5c60@4 size=20
extern "C" void __fastcall FUN_004b5c60(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ba1b0(n);
}

// FUNCTION: SpinTires.exe 0x004b5ff0 @FUN_004b5ff0@4 size=20
extern "C" void __fastcall FUN_004b5ff0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ba2b0(n);
}

// FUNCTION: SpinTires.exe 0x004b6350 @FUN_004b6350@4 size=20
extern "C" void __fastcall FUN_004b6350(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ba3c0(n);
}

// FUNCTION: SpinTires.exe 0x004b66b0 @FUN_004b66b0@4 size=20
extern "C" void __fastcall FUN_004b66b0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ba4c0(n);
}

// FUNCTION: SpinTires.exe 0x004b6a90 @FUN_004b6a90@4 size=20
extern "C" void __fastcall FUN_004b6a90(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ba5e0(n);
}

// FUNCTION: SpinTires.exe 0x004b6ee0 @FUN_004b6ee0@4 size=20
extern "C" void __fastcall FUN_004b6ee0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ba6d0(n);
}

// FUNCTION: SpinTires.exe 0x004b6fc0 @FUN_004b6fc0@4 size=20
extern "C" void __fastcall FUN_004b6fc0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ba740(n);
}

// FUNCTION: SpinTires.exe 0x004b7350 @FUN_004b7350@4 size=20
extern "C" void __fastcall FUN_004b7350(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ba860(n);
}

// FUNCTION: SpinTires.exe 0x004b7940 @FUN_004b7940@4 size=20
extern "C" void __fastcall FUN_004b7940(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004ba9e0(n);
}

// FUNCTION: SpinTires.exe 0x004b8770 @FUN_004b8770@4 size=20
extern "C" void __fastcall FUN_004b8770(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004bab00(n);
}

// FUNCTION: SpinTires.exe 0x004b8960 @FUN_004b8960@4 size=20
extern "C" void __fastcall FUN_004b8960(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004babb0(n);
}

// FUNCTION: SpinTires.exe 0x004b8bc0 @FUN_004b8bc0@4 size=20
extern "C" void __fastcall FUN_004b8bc0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004bac60(n);
}

// ===== __thiscall methods =================================================

namespace exe_f {

// FUNCTION: SpinTires.exe 0x004a4060 ?lrot@S_004a4060@exe_f@@QAEXPAUTree45@2@@Z size=76
void S_004a4060::lrot(Tree45* tree) {
    S_004a4060* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    S_004a4060* head = (S_004a4060*)tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = right;
        right->m_left = this;
        m_parent = right;
        return;
    }
    S_004a4060* parent = m_parent;
    if (this == parent->m_left) {
        parent->m_left = right;
        right->m_left = this;
        m_parent = right;
        return;
    }
    parent->m_right = right;
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x004a40b0 ?rrot@S_004a40b0@exe_f@@QAEXPAUTree45@2@@Z size=80
void S_004a40b0::rrot(Tree45* tree) {
    S_004a40b0* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    S_004a40b0* head = (S_004a40b0*)tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = left;
        left->m_right = this;
        m_parent = left;
        return;
    }
    S_004a40b0* parent = m_parent;
    if (this == parent->m_right) {
        parent->m_right = left;
        left->m_right = this;
        m_parent = left;
        return;
    }
    parent->m_left = left;
    left->m_right = this;
    m_parent = left;
}

// FUNCTION: SpinTires.exe 0x004abe50 ?lrot@S_004abe50@exe_f@@QAEXPAUTree45@2@@Z size=76
void S_004abe50::lrot(Tree45* tree) {
    S_004abe50* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    S_004abe50* head = (S_004abe50*)tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = right;
        right->m_left = this;
        m_parent = right;
        return;
    }
    S_004abe50* parent = m_parent;
    if (this == parent->m_left) {
        parent->m_left = right;
        right->m_left = this;
        m_parent = right;
        return;
    }
    parent->m_right = right;
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x004abeb0 ?rrot@S_004abeb0@exe_f@@QAEXPAUTree45@2@@Z size=80
void S_004abeb0::rrot(Tree45* tree) {
    S_004abeb0* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    S_004abeb0* head = (S_004abeb0*)tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = left;
        left->m_right = this;
        m_parent = left;
        return;
    }
    S_004abeb0* parent = m_parent;
    if (this == parent->m_right) {
        parent->m_right = left;
        left->m_right = this;
        m_parent = left;
        return;
    }
    parent->m_left = left;
    left->m_right = this;
    m_parent = left;
}

// FUNCTION: SpinTires.exe 0x004a6360 ?set3@S_004a6360@exe_f@@QAEXPBUVecF3@2@@Z size=23
void S_004a6360::set3(const VecF3* src) {
    m_x = src->m_x;
    m_y = src->m_y;
    m_z = src->m_z;
}

// FUNCTION: SpinTires.exe 0x004a6380 ?set3@S_004a6380@exe_f@@QAEXPBUVecF3@2@@Z size=28
void S_004a6380::set3(const VecF3* src) {
    m_x = src->m_x;
    m_y = src->m_y;
    m_z = src->m_z;
    m_w = 0.0f;
}

// FUNCTION: SpinTires.exe 0x004a6460 ?set@S_004a6460@exe_f@@QAEXI@Z size=10
void S_004a6460::set(u32 v) {
    m_8 = v;
}

// FUNCTION: SpinTires.exe 0x004a64e0 ?set@S_004a64e0@exe_f@@QAEXI@Z size=10
void S_004a64e0::set(u32 v) {
    m_8 = v;
}

// FUNCTION: SpinTires.exe 0x004a65b0 ?set@S_004a65b0@exe_f@@QAEXI@Z size=10
void S_004a65b0::set(u32 v) {
    m_1c = v;
}

// FUNCTION: SpinTires.exe 0x004a6470 ?init@S_004a6470@exe_f@@QAEPAU12@II@Z size=32
S_004a6470* S_004a6470::init(u32 a, u32 b) {
    m_f0 = a;
    m_f8 = b;
    m_fc = 0;
    m_f4 = 0xffffffffu;
    return this;
}

// FUNCTION: SpinTires.exe 0x004a64b0 ?init@S_004a64b0@exe_f@@QAEPAU12@E@Z size=33
S_004a64b0* S_004a64b0::init(u8 v) {
    m_f0 = 0;
    m_f4 = v;
    m_f8 = 0;
    m_f6 = 0xff;
    m_f5 = 0x7f;
    return this;
}

// FUNCTION: SpinTires.exe 0x004bed30 ?copy4@S_004bed30@exe_f@@QAEXPBUQuad32@2@@Z size=30
void S_004bed30::copy4(const Quad32* src) {
    m_v[0] = src->m_a[0];
    m_v[1] = src->m_a[1];
    m_v[2] = src->m_a[2];
    m_v[3] = src->m_a[3];
}

// FUNCTION: SpinTires.exe 0x004bf5a0 ?at@S_004bf5a0@exe_f@@QAEPAXHH@Z size=20
void* S_004bf5a0::at(int x, int y) {
    return m_base + (m_w * y + x) * 0x68;
}

// FUNCTION: SpinTires.exe 0x004bf5c0 ?at@S_004bf5c0@exe_f@@QAEPAXHH@Z size=20
void* S_004bf5c0::at(int x, int y) {
    return m_base + (m_w * y + x) * 0x68;
}

// FUNCTION: SpinTires.exe 0x004beca0 ?scale@S_004beca0@exe_f@@QAEXPBM0@Z size=53
void S_004beca0::scale(const float* s, const float* v) {
    float t = *s;
    m_x = t * v[0];
    m_y = v[1] * t;
    m_z = v[2] * t;
    m_w = t * v[3];
}

// FUNCTION: SpinTires.exe 0x004bee20 ?clear@S_004bee20@exe_f@@QAEPAU12@XZ size=20
S_004bee20* S_004bee20::clear() {
    for (u32 i = 0; i < 16; i++) {
        m_a[i] = 0;
        m_a[i + 16] = 0;
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x004b0560 ?project@S_004b0560@exe_f@@QAEXPBMPAM@Z size=202
// RELOC: 0xbd DIR32 _g_exe_f_00C56D58
void S_004b0560::project(const float* p, float* out) {
    __declspec(align(16)) float tmp[4];
    tmp[0] = p[0] - m_pos[0];
    tmp[1] = p[1] - m_pos[1];
    tmp[2] = p[2] - m_pos[2];
    float cy = tmp[0] * m_axis[2] - tmp[2] * m_axis[0];
    float cz = tmp[1] * m_axis[0] - m_axis[1] * tmp[0];
    out[0] = m_axis[1] * tmp[2] - tmp[1] * m_axis[2];
    out[1] = cy;
    out[2] = cz;
    out[3] = 0.0f;
    out[0] = m_origin[0] + out[0];
    out[1] = m_origin[1] + cy;
    out[2] = cz + m_origin[2];
    out[3] = m_origin[3] + g_exe_f_00C56D58;
}

// Residue (FP/register schedule, 98.1%): target `fld [eax]; fadd [ecx+0x1b0]`
// vs base `fld [ecx+0x1b0]; fadd [eax]` on the first origin addition; all other
// 210 bytes (including the aligned 16-byte frame) match.
// FUNCTION: SpinTires.exe 0x004b0700 ?project@S_004b0700@exe_f@@QAEXPBMPAM@Z size=211
// RELOC: 0xc6 DIR32 _g_exe_f_00C56D58
void S_004b0700::project(const float* p, float* out) {
    __declspec(align(16)) float tmp[4];
    tmp[0] = p[0] - m_pos[0];
    tmp[1] = p[1] - m_pos[1];
    tmp[2] = p[2] - m_pos[2];
    float cy = tmp[0] * m_axis[2] - tmp[2] * m_axis[0];
    float cz = tmp[1] * m_axis[0] - m_axis[1] * tmp[0];
    out[0] = m_axis[1] * tmp[2] - tmp[1] * m_axis[2];
    out[1] = cy;
    out[2] = cz;
    out[3] = 0.0f;
    out[0] = out[0] + m_origin[0];
    out[1] = m_origin[1] + cy;
    out[2] = cz + m_origin[2];
    out[3] = m_origin[3] + g_exe_f_00C56D58;
}

// ===== thiscall field getters =============================================

// FUNCTION: SpinTires.exe 0x004a67b0 ?get@S_004a67b0@exe_f@@QAEMXZ size=4
float S_004a67b0::get() {
    return m_10;
}

// FUNCTION: SpinTires.exe 0x004b0530 ?get@S_004b0530@exe_f@@QAEHXZ size=4
s32 S_004b0530::get() {
    return m_c;
}

// FUNCTION: SpinTires.exe 0x004b0550 ?at60@S_004b0550@exe_f@@QAEPAEXZ size=4
u8* S_004b0550::at60() {
    return &m_60;
}

// ---------------------------------------------------------------------------
// Wave-28 exact-twin candidates skipped as LTCG-ABI / register-schedule walls:
//   0x004a29e0 (7B) `c7 00 00 00 00 00 c3`: vtable/field store through EAX
//     (`this` in EAX); single-TU `__fastcall` emits `c7 01 ...` via ECX.
//   0x004a51d0, 0x004aebb0, 0x004aefc0 (7B each) `51 8a 44 24 03 59 c3`:
//     high byte of ECX via stack spill; base emits `mov eax,ecx; shr eax,24`
//     or `push ecx; mov [esp],ecx; mov al,[esp+3]` (register/schedule wall).
//   0x004aefe0 (31B) `51 c6 04 24 00; ... 52; 8b 54 24 18; e8 (0x004af730)`:
//     EDX input with two stack args and caller-clean `ret` (LTCG-ABI).
//   0x004b6310 (32B) `b9 01 00 00 00; e8 (0x00404710); 89 30`: ESI-input
//     `this` with `ret 4` (LTCG-ABI).
//   0x004bdc30 (20B) `57 8b f8 85 ff; ... 8b f2 f3 a5`: EAX/EDX custom-reg
//     copy loop (LTCG-ABI).
//   0x004bea10 (42B) `53 8b 5c 24 08 3b d3; ... f3 a5`: EAX/EDX custom-reg
//     inputs plus stack arg (LTCG-ABI).
// ---------------------------------------------------------------------------

} // namespace exe_f

// === WAVE 30 BEGIN ===

extern "C" void __cdecl FUN_00597460(void* alloc, void* cont, int size);
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dst, unsigned dstSize, const void* src, unsigned srcSize);
// Wave 30 shared type/referent support (copied from the verified exe_a / exe_b strata).
extern "C" {
extern unsigned long g_TlsIdx_00CBA834;
extern u32 g_exe_00c9d034;
}
namespace w30_support {

struct TlsVtable28;
struct TlsObj28 {
    TlsVtable28* m_vt;
    void* Set(short arg);
    void Notify(void* p, u16 w);
};
struct TlsVtable28 {
    u8 m_pad00[4];
    void* (__thiscall TlsObj28::*m_set)(short);        // +0x04
    void (__thiscall TlsObj28::*m_notify)(void*, u16); // +0x08
};
DECOMP_OFFSET_ASSERT(TlsVtable28, m_set, 0x04);
DECOMP_OFFSET_ASSERT(TlsVtable28, m_notify, 0x08);
struct TlsContext28 {
    u8 m_pad00[0x2c];
    TlsObj28* m_obj; // +0x2c
};
DECOMP_OFFSET_ASSERT(TlsContext28, m_obj, 0x2c);
struct TlsVtbl4 {
    void* m_pad0;
    u8* (__stdcall *slot1)(u32 p);
};
DECOMP_OFFSET_ASSERT(TlsVtbl4, slot1, 4);
struct TlsHolder4 { TlsVtbl4* m_vt; };
struct TlsBlock4 { u8 m_pad00[0x2c]; TlsHolder4* m_holder; };
DECOMP_OFFSET_ASSERT(TlsBlock4, m_holder, 0x2c);

inline void NotifyTls28(void* p) {
    TlsContext28* ctx = (TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
inline void SetTls28(u32 p) {
    TlsBlock4* b = (TlsBlock4*)TlsGetValue(g_TlsIdx_00CBA834);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}
inline void FreeTlsFlag28(void* self) {
    TlsContext28* tb = (TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    TlsObj28* obj = tb->m_obj;
    (obj->*obj->m_vt->m_notify)(self, *(u16*)((char*)self + 4));
}

struct GlobalAlloc28 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p, u32 size);
};
struct GlobVec28 {
    u8* m_first; // +0x00
    int m_count; // +0x04
    u32 m_cap;   // +0x08
};
DECOMP_OFFSET_ASSERT(GlobVec28, m_count, 0x04);
DECOMP_OFFSET_ASSERT(GlobVec28, m_cap, 0x08);

template <u32 Scale>
inline void ReleaseGlob(GlobVec28* v) {
    v->m_count = 0;
    u32 cap = v->m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((GlobalAlloc28*)&g_exe_00c9d034)->Free(v->m_first, (cap & 0x3fffffffu) * Scale);
    }
    v->m_first = 0;
    v->m_cap = 0x80000000u;
}

} // namespace w30_support
using namespace w30_support;


// Wave 30 second-stratum allocator / table types.
extern "C" char g_w30_alloc_c9d034[];
extern "C" unsigned long g_w30_tls_cba834[];

struct W30_WAlloc2 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4(void* p, int bytes);
};
struct W30_WCont {
    void* m_data;    // +0x00
    int m_count;     // +0x04
    int m_flags;     // +0x08
};
DECOMP_OFFSET_ASSERT(W30_WCont, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_WCont, m_flags, 0x08);
inline void W30_ReleaseWCont(W30_WCont* self, u32 scale) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((W30_WAlloc2*)g_w30_alloc_c9d034)->m4(self->m_data, (self->m_flags & 0x3fffffff) * (int)scale);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}

struct W30_SBufAlloc {
    virtual void Pad0(); virtual void Pad1(); virtual void Pad2();
    virtual void* Alloc(int* bytes);         // +0x0c
    virtual void Free(void* ptr, u32 bytes); // +0x10
};
inline void W30_ReleaseSBuf(void* ptr, int unused, u32* size, u32 scale) {
    unused = 0;
    if ((*size & 0x80000000u) == 0) {
        ((W30_SBufAlloc*)g_w30_alloc_c9d034)->Free(ptr, (*size & 0x3fffffffu) * scale);
    }
    ptr = 0;
    *size = 0x80000000u;
}

struct W30_Alloc2 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* p, u32 size);
    virtual void Slot3();
    virtual void Deallocate(void* p, u32 size);
};
inline void W30_ReleaseRelVec(u32*& first, u32& count, u32& cap, u32 elem) {
    count = 0;
    u32 c = cap;
    if ((c & 0x80000000u) == 0) {
        ((W30_Alloc2*)g_w30_alloc_c9d034)->Deallocate(first, (c & 0x3fffffffu) * elem);
    }
    first = 0;
    cap = 0x80000000u;
}

struct W30_DeallocVtblThis {
    void* m_slot0; void* m_slot1; void* m_slot2; void* m_slot3;
    void (__thiscall* m_dealloc)(void* self, void* p, u32 bytes); // +0x10
};
inline void W30_ReleaseTaggedBuf(void*& data, int& size, u32& cap, void* alloc, u32 scale) {
    u32 c = cap;
    size = 0;
    if ((c & 0x80000000u) == 0) {
        W30_DeallocVtblThis* vt = *(W30_DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, data, (c & 0x3fffffffu) * scale);
    }
    data = 0;
    cap = 0x80000000u;
}

struct W30_ZeroArg { u32 x; };
struct W30_ReleaseTail { void Method(); };
namespace exe_q { struct TlsAllocHelper { void Alloc(void* p, u32 n); }; }
struct W30_ResAlloc {
    virtual void P0() {} virtual void P1() {} virtual void P2() {}
    virtual u32 Reserve(int* bytes) = 0; // +0x0c
};
struct W30_SResReq { u32 m_count; };
template<int Tag> struct W30_SReserve : W30_ResAlloc {
    u32 F(W30_SResReq* req) {
        int bytes = req->m_count * 4;
        u32 ret = Reserve(&bytes);
        req->m_count = bytes / 4;
        return ret;
    }
};

struct W30_VtFwd {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void slot(s32 a, s32 b);
};
template<int Scale>
struct W30_ScaleFwd {
    void Forward(s32 a, s32 b) { ((W30_VtFwd*)this)->slot(a, b * Scale); }
};

struct W30_DispInner;
struct W30_Dispatch28 {
    W30_DispInner* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
};
struct W30_DispInner {
    void* m_pad[4];
    void (__thiscall* m_fn)(void*, int, int);
};
DECOMP_OFFSET_ASSERT(W30_DispInner, m_fn, 0x10);

struct W30_Disp4506a0 {
    u8 m_pad00[0x0C];
    void* m_obj; // +0x0C
    void* m_fn;  // +0x10
    void invoke(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(W30_Disp4506a0, m_obj, 0x0C);
DECOMP_OFFSET_ASSERT(W30_Disp4506a0, m_fn, 0x10);

struct W30_AoSwap3 {
    s32 m_0, m_4, m_8;
    void Swap(W30_AoSwap3* other);
};
struct W30_Rec8 { int m_key; int m_value; };
struct W30_KeyList {
    W30_Rec8* m_data; // +0x00
    int m_pad04;
    int m_limit;      // +0x08
    int Next(int index) const;
};
DECOMP_OFFSET_ASSERT(W30_KeyList, m_limit, 0x08);

struct W30_TlsAlloc2 {
    u8 m_pad[8];
    u32 m_limit;  // +0x08
    u32 m_cur;    // +0x0C
    u8 m_pad2[4];
    u32 m_14;     // +0x14
};
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_cur, 0x0C);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_14, 0x14);


extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
template <u32 Unit>
inline int EnsureImpl(u32* cap, void* self, void* alloc, int n) {
    int c = (int)(*cap & 0x3fffffffu);
    if (c < n) {
        return FUN_005973d0(alloc, self, n, Unit);
    }
    return 0;
}
template <u32 Unit>
inline int EnsureDoubledImpl(u32* cap, void* self, void* alloc, int n) {
    int c = (int)(*cap & 0x3fffffffu);
    if (c < n) {
        int next = c * 2;
        if (n >= next) next = n;
        return FUN_005973d0(alloc, self, next, Unit);
    }
    return 0;
}


struct W30_AfAllocObj;
struct W30_AfAllocVtbl {
    u8 m_pad[0x10];
    void (W30_AfAllocObj::*m_dealloc)(void*, u32); // +0x10
};
DECOMP_OFFSET_ASSERT(W30_AfAllocVtbl, m_dealloc, 0x10);
struct W30_AfAllocObj {
    W30_AfAllocVtbl* m_vt;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Dealloc(void*, u32);
};
inline void W30_AfDealloc(void* p, u32 sz) {
    void (W30_AfAllocObj::*fn)(void*, u32) = ((W30_AfAllocVtbl*)*(void**)&g_exe_00c9d034)->m_dealloc;
    (((W30_AfAllocObj*)&g_exe_00c9d034)->*fn)(p, sz);
}
struct W30_AfTlsArena {
    u8 m_pad00[8];
    u32 m_limit; // +0x08
    u32 m_cur;   // +0x0c
    u32 m_end;   // +0x10
    u32 m_guard; // +0x14
};
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_limit, 8);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_guard, 0x14);

extern "C" char g_w30_alloc_c9d02c[];

// ---------------------------------------------------------------------------
// Wave 30 systematic twin harvest (verified 100% MATCH shape templates).
// ---------------------------------------------------------------------------
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043ea30(void) { return 0x00ccf040u; }
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043ea40(void) { return 0x00ccf044u; }
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043ea50(void) { return 0x00ccf048u; }
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043f220(void) { return 0x00ccf050u; }
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00433120(void) { return 0x00ccf028u; }
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00414bf0(void) { return 0x00ccf000u; }
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00414770(void) { return 0x00cceffcu; }

struct CtorStd_004a0120 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00ad79a0(void*);
// FUNCTION: SpinTires.exe 0x004a0120 ?Init@CtorStd_004a0120@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00ad79a0@4
void* __thiscall CtorStd_004a0120::Init(u32 flags) {
    FUN_00ad79a0(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_004a04b0 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00afc040(void*);
// FUNCTION: SpinTires.exe 0x004a04b0 ?Init@CtorStd_004a04b0@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00afc040@4
void* __thiscall CtorStd_004a04b0::Init(u32 flags) {
    FUN_00afc040(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_004a05b0 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00ad7a00(void*);
// FUNCTION: SpinTires.exe 0x004a05b0 ?Init@CtorStd_004a05b0@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00ad7a00@4
void* __thiscall CtorStd_004a05b0::Init(u32 flags) {
    FUN_00ad7a00(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_004a05d0 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00ad7420(void*);
// FUNCTION: SpinTires.exe 0x004a05d0 ?Init@CtorStd_004a05d0@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00ad7420@4
void* __thiscall CtorStd_004a05d0::Init(u32 flags) {
    FUN_00ad7420(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

extern "C" __declspec(noinline) static unsigned int W30_Getter_00403b20(void) { return 0x00ccefb8u; }
extern "C" unsigned int __cdecl W30_Getter_00403b20();
// FUNCTION: SpinTires.exe 0x004a0630 _FUN_004a0630 size=22
// RELOC: 0x1 REL32 _FUN_00403b20
extern "C" void __cdecl FUN_004a0630(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)W30_Getter_00403b20();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

struct Disp4506a0_004a0fa0 { u8 m_pad00[0x0C]; void* m_obj; void* m_fn; void invoke(int a,int b,int c,int d); };
// FUNCTION: SpinTires.exe 0x004a0fa0 ?invoke@Disp4506a0_004a0fa0@@QAEXHHHH@Z size=18
void Disp4506a0_004a0fa0::invoke(int a, int b, int c, int d) {
    ((void (__thiscall*)(void*, int))m_fn)(m_obj, a);
}

struct Disp4506a0_004a1040 { u8 m_pad00[0x0C]; void* m_obj; void* m_fn; void invoke(int a,int b,int c,int d); };
// FUNCTION: SpinTires.exe 0x004a1040 ?invoke@Disp4506a0_004a1040@@QAEXHHHH@Z size=18
void Disp4506a0_004a1040::invoke(int a, int b, int c, int d) {
    ((void (__thiscall*)(void*, int))m_fn)(m_obj, a);
}

struct Disp4506a0_004a10e0 { u8 m_pad00[0x0C]; void* m_obj; void* m_fn; void invoke(int a,int b,int c,int d); };
// FUNCTION: SpinTires.exe 0x004a10e0 ?invoke@Disp4506a0_004a10e0@@QAEXHHHH@Z size=18
void Disp4506a0_004a10e0::invoke(int a, int b, int c, int d) {
    ((void (__thiscall*)(void*, int))m_fn)(m_obj, a);
}

extern "C" unsigned int __cdecl FUN_0043ea30();
// FUNCTION: SpinTires.exe 0x004a1140 _FUN_004a1140 size=22
extern "C" void __cdecl FUN_004a1140(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_0043ea30();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" unsigned int __cdecl FUN_0043ea40();
// FUNCTION: SpinTires.exe 0x004a12d0 _FUN_004a12d0 size=22
extern "C" void __cdecl FUN_004a12d0(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_0043ea40();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" unsigned int __cdecl FUN_0043ea50();
// FUNCTION: SpinTires.exe 0x004a13e0 _FUN_004a13e0 size=22
extern "C" void __cdecl FUN_004a13e0(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_0043ea50();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" unsigned int __cdecl FUN_0043f220();
// FUNCTION: SpinTires.exe 0x004a1540 _FUN_004a1540 size=22
extern "C" void __cdecl FUN_004a1540(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_0043f220();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" unsigned int __cdecl FUN_00433120();
// FUNCTION: SpinTires.exe 0x004a1560 _FUN_004a1560 size=22
extern "C" void __cdecl FUN_004a1560(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_00433120();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" __declspec(noinline) static unsigned int W30_Getter_00414c00(void) { return 0x00ccf004u; }
extern "C" unsigned int __cdecl W30_Getter_00414c00();
// FUNCTION: SpinTires.exe 0x004a1590 _FUN_004a1590 size=22
// RELOC: 0x1 REL32 _FUN_00414c00
extern "C" void __cdecl FUN_004a1590(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)W30_Getter_00414c00();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" unsigned int __cdecl FUN_00414bf0();
// FUNCTION: SpinTires.exe 0x004a15b0 _FUN_004a15b0 size=22
extern "C" void __cdecl FUN_004a15b0(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_00414bf0();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" unsigned int __cdecl FUN_00414770();
// FUNCTION: SpinTires.exe 0x004a15d0 _FUN_004a15d0 size=22
extern "C" void __cdecl FUN_004a15d0(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_00414770();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" __declspec(noinline) static unsigned int W30_Getter_0043f320(void) { return 0x00ccf054u; }
extern "C" unsigned int __cdecl W30_Getter_0043f320();
// FUNCTION: SpinTires.exe 0x004a1600 _FUN_004a1600 size=22
// RELOC: 0x1 REL32 _FUN_0043f320
extern "C" void __cdecl FUN_004a1600(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)W30_Getter_0043f320();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" void __cdecl FUN_004a26f0(void*);
// FUNCTION: SpinTires.exe 0x004a1690 @FUN_004a1690@4 size=8
extern "C" void __fastcall FUN_004a1690(void* self) {
    FUN_004a26f0(self);
}

extern "C" void* __fastcall FUN_004a4580(void*);
// FUNCTION: SpinTires.exe 0x004a4400 @FUN_004a4400@4 size=12
// RELOC: 0x4 REL32 @FUN_004a4580@4
extern "C" void* __fastcall FUN_004a4400(void* self) {
    FUN_004a4580(self);
    return self;
}

// FUNCTION: SpinTires.exe 0x004a66e0 _FUN_004a66e0 size=3
extern "C" s32 __cdecl FUN_004a66e0(void) { return 0; }

// FUNCTION: SpinTires.exe 0x004a67f0 _FUN_004a67f0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004a67f0(void* p) { NotifyTls28(p); }

struct CtorStd_004a68f0 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00af4280(void*);
// FUNCTION: SpinTires.exe 0x004a68f0 ?Init@CtorStd_004a68f0@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00af4280@4
void* __thiscall CtorStd_004a68f0::Init(u32 flags) {
    FUN_00af4280(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

extern "C" int __fastcall FUN_004ad600(int);
// FUNCTION: SpinTires.exe 0x004ac680 _FUN_004ac680 size=10
// RELOC: 0x6 REL32 @FUN_004ad600@4
extern "C" int __cdecl FUN_004ac680() { return FUN_004ad600(1); }

// FUNCTION: SpinTires.exe 0x004b0500 _FUN_004b0500 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004b0500(void* p) { NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x004b0870 _FUN_004b0870 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004b0870(void* p) { NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x004b0900 _FUN_004b0900 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004b0900(void* p) { NotifyTls28(p); }

struct FlagCtor_004b0ae0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
extern "C" void __fastcall W30Fast_00769080(void*);
// FUNCTION: SpinTires.exe 0x004b0ae0 ?Construct@FlagCtor_004b0ae0@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_00769080@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* FlagCtor_004b0ae0::Construct(bool freeBlock) {
    W30Fast_00769080(this);
    if (freeBlock & 1) {
        FreeTlsFlag28(this);
    }
    return this;
}

struct CtorStd_004b0b30 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00aef450(void*);
// FUNCTION: SpinTires.exe 0x004b0b30 ?Init@CtorStd_004b0b30@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00aef450@4
void* __thiscall CtorStd_004b0b30::Init(u32 flags) {
    FUN_00aef450(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

extern "C" void* __fastcall FUN_004b9440(void*);
// FUNCTION: SpinTires.exe 0x004b8cc0 @FUN_004b8cc0@4 size=12
// RELOC: 0x4 REL32 @FUN_004b9440@4
extern "C" void* __fastcall FUN_004b8cc0(void* self) {
    FUN_004b9440(self);
    return self;
}

extern "C" void* __fastcall FUN_004b9500(void*);
// FUNCTION: SpinTires.exe 0x004b8d80 @FUN_004b8d80@4 size=12
// RELOC: 0x4 REL32 @FUN_004b9500@4
extern "C" void* __fastcall FUN_004b8d80(void* self) {
    FUN_004b9500(self);
    return self;
}

extern "C" void* __fastcall FUN_004b95f0(void*);
// FUNCTION: SpinTires.exe 0x004b8e40 @FUN_004b8e40@4 size=12
// RELOC: 0x4 REL32 @FUN_004b95f0@4
extern "C" void* __fastcall FUN_004b8e40(void* self) {
    FUN_004b95f0(self);
    return self;
}

// FUNCTION: SpinTires.exe 0x004baa40 @FUN_004baa40@24 size=49
extern "C" void* __fastcall FUN_004baa40(void*, void* dst, int, void* src, int, int end) {
    int n = (end - (int)src) >> 2;
    unsigned size = n * 4;
    void* r = (char*)dst + size;
    if ((unsigned)n > 0) {
        memmove_s(dst, size, src, size);
    }
    return r;
}

// === WAVE 30 END ===

// === WAVE 31 EXACT-TWIN HARVEST (exe_f) ===
extern "C" unsigned long g_w31_f_tls; // SpinTires.exe 0x00cba834
extern "C" unsigned long g_exe_u_tls_index; // SpinTires.exe 0x00cba834

namespace w31_f {
struct DispatchVtbl {
    u8 m_pad[8];
    void (__stdcall *m_notify)(void*, u32);
};
DECOMP_OFFSET_ASSERT(DispatchVtbl, m_notify, 0x08);
struct DispatchHolder { DispatchVtbl* m_vt; };
struct DispatchHeap { u8 m_pad[0x2c]; DispatchHolder* m_holder; };
DECOMP_OFFSET_ASSERT(DispatchHeap, m_holder, 0x2c);
template <u32 Size>
inline void TlsDispatch(void* p) {
    if (p) {
        DispatchHeap* heap = (DispatchHeap*)TlsGetValue(g_w31_f_tls);
        heap->m_holder->m_vt->m_notify(p, Size);
    }
}
struct UAllocVtbl {
    u8 m_pad[8];
    void (__thiscall *m_release)(void*, void*, u32);
};
DECOMP_OFFSET_ASSERT(UAllocVtbl, m_release, 0x08);
struct UAllocObj { UAllocVtbl* m_vt; };
struct UHeapObj { u8 m_pad[0x2c]; UAllocObj* m_alloc; };
DECOMP_OFFSET_ASSERT(UHeapObj, m_alloc, 0x2c);
struct Destroy3_004a6820 { void Destroy(); };
struct DelObj_004a6820 {
    u8 m_pad[4];
    u16 m_w4;
    DelObj_004a6820* ScalarDelete(u32 flags);
};
DECOMP_OFFSET_ASSERT(DelObj_004a6820, m_w4, 0x04);
} // namespace w31_f

// FUNCTION: SpinTires.exe 0x004a6510 _FUN_004a6510 size=36
// RELOC: 0xa DIR32 _g_w31_f_tls
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004a6510(void* p) { w31_f::TlsDispatch<0x50>(p); }

// FUNCTION: SpinTires.exe 0x004a65d0 _FUN_004a65d0 size=36
// RELOC: 0xa DIR32 _g_w31_f_tls
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004a65d0(void* p) { w31_f::TlsDispatch<4>(p); }

// FUNCTION: SpinTires.exe 0x004a6650 _FUN_004a6650 size=36
// RELOC: 0xa DIR32 _g_w31_f_tls
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004a6650(void* p) { w31_f::TlsDispatch<8>(p); }

// FUNCTION: SpinTires.exe 0x004a6820 ?ScalarDelete@DelObj_004a6820@w31_f@@QAEPAU12@I@Z size=49
// RELOC: 0x4 REL32 ?Destroy@Destroy3_004a6820@w31_f@@QAEXXZ
// RELOC: 0x10 DIR32 _g_exe_u_tls_index
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
w31_f::DelObj_004a6820* w31_f::DelObj_004a6820::ScalarDelete(u32 flags) {
    ((Destroy3_004a6820*)this)->Destroy();
    if (flags & 1) {
        w31_f::UHeapObj* heap = (w31_f::UHeapObj*)TlsGetValue(g_exe_u_tls_index);
        heap->m_alloc->m_vt->m_release(heap->m_alloc, this, m_w4);
    }
    return this;
}

// ===========================================================================
// Wave 39 exact-twin harvest: overflow-checked vector allocators
// (exe_w38::AllocChecked<Stride, Tag>::Alloc from exe/exe_w38_misc.h).
// ===========================================================================
#include "exe/exe_w38_misc.h"

// FUNCTION: SpinTires.exe 0x004a48b0 ?Alloc@?$AllocChecked@$0FA@$0EDB@@exe_w38@@SIPAXI@Z size=79
template struct exe_w38::AllocChecked<80, 1073>;
// FUNCTION: SpinTires.exe 0x004a4930 ?Alloc@?$AllocChecked@$0GI@$0EDC@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<104, 1074>;
// FUNCTION: SpinTires.exe 0x004a49a0 ?Alloc@?$AllocChecked@$07$0EDD@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 1075>;
// FUNCTION: SpinTires.exe 0x004a4a20 ?Alloc@?$AllocChecked@$0DI@$0EDE@@exe_w38@@SIPAXI@Z size=88
template struct exe_w38::AllocChecked<56, 1076>;
// FUNCTION: SpinTires.exe 0x004a4ab0 ?Alloc@?$AllocChecked@$0DM@$0EDF@@exe_w38@@SIPAXI@Z size=84
template struct exe_w38::AllocChecked<60, 1077>;
// FUNCTION: SpinTires.exe 0x004a4b30 ?Alloc@?$AllocChecked@$0BI@$0EDG@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 1078>;
// FUNCTION: SpinTires.exe 0x004a4c10 ?Alloc@?$AllocChecked@$0EI@$0EDH@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<72, 1079>;
// FUNCTION: SpinTires.exe 0x004a4ca0 ?Alloc@?$AllocChecked@$03$0EDI@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1080>;
// FUNCTION: SpinTires.exe 0x004ad030 ?Alloc@?$AllocChecked@$03$0EDJ@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1081>;
// FUNCTION: SpinTires.exe 0x004ad120 ?Alloc@?$AllocChecked@$03$0EDK@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1082>;
// FUNCTION: SpinTires.exe 0x004ad1b0 ?Alloc@?$AllocChecked@$03$0EDL@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1083>;
// FUNCTION: SpinTires.exe 0x004ad320 ?Alloc@?$AllocChecked@$03$0EDM@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1084>;
// FUNCTION: SpinTires.exe 0x004ad420 ?Alloc@?$AllocChecked@$0FI@$0EDN@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<88, 1085>;
// FUNCTION: SpinTires.exe 0x004ad520 ?Alloc@?$AllocChecked@$0FI@$0EDO@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<88, 1086>;
// FUNCTION: SpinTires.exe 0x004ad590 ?Alloc@?$AllocChecked@$07$0EDP@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 1087>;
// FUNCTION: SpinTires.exe 0x004ad600 ?Alloc@?$AllocChecked@$0EI@$0EEA@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<72, 1088>;
// FUNCTION: SpinTires.exe 0x004b9c50 ?Alloc@?$AllocChecked@$0DA@$0EEB@@exe_w38@@SIPAXI@Z size=79
template struct exe_w38::AllocChecked<48, 1089>;
// FUNCTION: SpinTires.exe 0x004b9ec0 ?Alloc@?$AllocChecked@$0DE@$0EEC@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<52, 1090>;
// FUNCTION: SpinTires.exe 0x004b9fc0 ?Alloc@?$AllocChecked@$0GA@$0EED@@exe_w38@@SIPAXI@Z size=79
template struct exe_w38::AllocChecked<96, 1091>;
// FUNCTION: SpinTires.exe 0x004ba0c0 ?Alloc@?$AllocChecked@$0FE@$0EEE@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<84, 1092>;
// FUNCTION: SpinTires.exe 0x004ba1b0 ?Alloc@?$AllocChecked@$03$0EEF@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1093>;
// FUNCTION: SpinTires.exe 0x004ba2b0 ?Alloc@?$AllocChecked@$0JA@$0EEG@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<144, 1094>;
// FUNCTION: SpinTires.exe 0x004ba3c0 ?Alloc@?$AllocChecked@$0GE@$0EEH@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<100, 1095>;
// FUNCTION: SpinTires.exe 0x004ba4c0 ?Alloc@?$AllocChecked@$0DE@$0EEI@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<52, 1096>;
// FUNCTION: SpinTires.exe 0x004ba5e0 ?Alloc@?$AllocChecked@$0CA@$0EEJ@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<32, 1097>;
// FUNCTION: SpinTires.exe 0x004ba6d0 ?Alloc@?$AllocChecked@$0GE@$0EEK@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<100, 1098>;
// FUNCTION: SpinTires.exe 0x004ba740 ?Alloc@?$AllocChecked@$0GA@$0EEL@@exe_w38@@SIPAXI@Z size=79
template struct exe_w38::AllocChecked<96, 1099>;
// FUNCTION: SpinTires.exe 0x004ba860 ?Alloc@?$AllocChecked@$03$0EEM@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1100>;
// FUNCTION: SpinTires.exe 0x004ba9e0 ?Alloc@?$AllocChecked@$0BM@$0EEN@@exe_w38@@SIPAXI@Z size=86
template struct exe_w38::AllocChecked<28, 1101>;
// FUNCTION: SpinTires.exe 0x004bab00 ?Alloc@?$AllocChecked@$0DE@$0EEO@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<52, 1102>;
// FUNCTION: SpinTires.exe 0x004babb0 ?Alloc@?$AllocChecked@$0BI@$0EEP@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 1103>;
// FUNCTION: SpinTires.exe 0x004bac60 ?Alloc@?$AllocChecked@$0BA@$0EFA@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 1104>;
