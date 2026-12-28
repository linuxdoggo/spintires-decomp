// SpinTires.exe 0x00a00000..0x00bfa200 shape-twin candidates, block w50_twins_c.
// Scanner: python3 tools/twin_scan.py 0x00a00000 0x00bfa200 /tmp/opencode/w50_c.tsv
//
// Candidates screened (9 from the scanner, plus a widened no-end-filter rescan):
//   0x00a03e20 / 0x00a03e40 / 0x00a05740 / 0x00a05760 / 0x00a0fd50 (23 B, x87
//     Min/Max twins of 0x005d4630 / 0x005d4650, 98.57%): proven FP/isel wall
//     (PROJECT.md "Proven walls"); the target uses `fucomi` + `fcmovnb` with a
//     `push ecx` scratch slot, which MSVC 9 never selects for float min/max.
//   0x00a38a90 (6 B): `jmp [__imp_malloc]` linker import thunk (neighbour of the
//     free thunk at 0x00a38a80) - excluded as an IAT/jmp thunk, not source.
//   0x00be9f90 (28 B, twin of 0x00567b20): documented LTCG-ABI wall already in
//     w46_twin3.cpp; callee 0x00567aa0 takes its `this` in EAX.
//   0x00a6a020 / 0x00af3880 / 0x00b529e0 (85 B, WideCopier<1> family): the
//     known WideCopier/CopyWide x12 wall (90.0%); 0x00af3880 is already in
//     exe_bd.cpp's near-miss ledger.
//
// No function in this band reaches 100.000% MATCH, so nothing is claimed. The
// two entries below are PROBES: exact REL32-masked byte twins of the 73.3%
// template 0x00567e50, kept to document the wall with the exact first
// differing instruction.
//
// Wall (class 5, LTCG-ABI), both probes:
//   target: mov eax,[0x00ccc700]; test eax,eax; je end; push esi; mov esi,eax;
//           call 0x00a41b00; push esi; call operator delete; add esp,4;
//           mov [0x00ccc700],0; pop esi; end: ret
//   base:   push esi; mov esi,[0x00ccc700]; test esi,esi; je end; ...
//   first differing instruction: target `mov eax,[0x00ccc700]` vs base
//   `push esi`. The callee 0x00a41b00 reads EAX before writing it
//   (`mov edi,eax` at entry), i.e. it receives `this` in EAX - an LTCG
//   custom-register convention that no standard MSVC 9 ABI expresses. Every
//   source spelling tried (local before/inside the if, declaration in the
//   condition, u32 intermediate, reference, inlined accessor, inlined helper)
//   yields the same `push esi; mov esi,[g]` base. Flag sweep (/O1, /Ox, /Oy-,
//   /GS-, /Ob1, /Os, /Ot, /Gz, /Gr, /G6, /G7, /fp:fast) never moves it.

#include "exe/w50_twins_c.h"

// PROBE (73.3%, wall class 5 - not a claim): twin of 0x00567e50.
// FUNCTION: SpinTires.exe 0x00a41ba0 _FUN_00a41ba0 size=38
// RELOC: 0x1 DIR32 _g_exe_00ccc700
// RELOC: 0xd REL32 _FUN_00a41b00
// RELOC: 0x13 REL32 _FUN_00593f9a
// RELOC: 0x1c DIR32 _g_exe_00ccc700
extern "C" void __cdecl FUN_00a41ba0(void) {
    if (g_exe_00ccc700) {
        u8* p = g_exe_00ccc700;
        FUN_00a41b00();
        FUN_00593f9a(p);
        g_exe_00ccc700 = 0;
    }
}

// PROBE (73.3%, wall class 5 - not a claim): twin of 0x00567e50.
// FUNCTION: SpinTires.exe 0x00be9fb0 _FUN_00be9fb0 size=38
// RELOC: 0x1 DIR32 _g_exe_00ccc700
// RELOC: 0xd REL32 _FUN_00a41b00
// RELOC: 0x13 REL32 _FUN_00593f9a
// RELOC: 0x1c DIR32 _g_exe_00ccc700
extern "C" void __cdecl FUN_00be9fb0(void) {
    if (g_exe_00ccc700) {
        u8* p = g_exe_00ccc700;
        FUN_00a41b00();
        FUN_00593f9a(p);
        g_exe_00ccc700 = 0;
    }
}
