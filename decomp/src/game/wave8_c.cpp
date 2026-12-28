#include "game/wave8_c.h"

// ---------------------------------------------------------------------------
// Wave 8 range 0x100d0000..0x100effff: 4 non-stub leaves + 13 Unwind@ stubs.
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x100d4770 ?iscleared@Wave8CLuaValue@@QBEHH@Z size=54
// LTCG-blocked epilogue only (94.8%): target takes the TValue* in ECX and iskey
// at [ebp+8] but ends with caller-clean `ret` (c3) at 0x100d4786/0x100d47a5;
// MSVC 9 single-TU __thiscall emits `ret 4` (c2 04 00). Source body otherwise
// matches instruction-for-instruction.
// LTCG probe evidence (tools/ltcg_probe.py --target iscleared): exact 1-TU and
// LTCG both 94.8%; the cdecl variant `__cdecl iscleared(const Wave8CLuaValue*
// self, int iskey)` reaches MATCH under /GL+/LTCG (79.1% single-TU). This
// verifies the source, not a single-TU match: no standard single-TU ABI passes
// `this` in ECX plus a stack argument and still ends caller-clean, and the
// __thiscall declaration lives in wave8_c.h, so the epilogue is not reachable
// from this file's source. Declared symbol unchanged.
int Wave8CLuaValue::iscleared(int iskey) const {
    if (tt < LUA_TSTRING) {
        return 0;
    }
    if (tt == LUA_TSTRING) {
        value.gc->marked &= (u8)~0x03;
        return 0;
    }
    u8 m = value.gc->marked;
    if ((m & 0x03) != 0 || (tt == 7 && !iskey && (m & 0x08) != 0)) {
        return 1;
    }
    return 0;
}

// FUNCTION: Game.dll 0x100d6910 _FUN_100d6910 size=11
// RELOC: 0x2 DIR32 _g_wave8_c_10117a70
extern "C" void __cdecl FUN_100d6910(void) {
    g_wave8_c_10117a70 = 0x00C285A8u;
}

// LTCG-blocked (custom register ABI; not expressible as a standard C++ ABI):
//   0x100db1c0 (47B, ret 4): index in ECX, boolean flag in AL (read-before-write
//     at `add al, al` / `xor al, [ecx+0x414]` / `and al, 0x2` / `xor [ecx+0x414], al`),
//     CDXUTListBox* on stack at [ebp+8]; ECX is tested as a signed item index
//     against [arg+0x144], then used scaled by 4 on [arg+0x140].
//   0x100db1f0 (63B, ret): CDXUTListBox* in ECX, start index in EAX
//     (read-before-write at `inc eax` before any write to EAX); returns
//     [ecx+0x134] when [ecx+0x130]&1 == 0, else scans items from EAX+1 to
//     [ecx+0x144] for item flag bit 0 at item+0x414 and returns -1 if none.
// Probe policy (PROJECT.md §8.3): 0x100db1c0 is callee-clean (`ret 4`) and is
// never probed; 0x100db1f0 is caller-clean but its EAX input cannot be produced
// by any standard single-TU declaration, so there is no parameter-order
// hypothesis to test and no probe target key exists. Both remain LTCG-ABI
// blocked, verified above from the retail instruction stream.

// ---- Unwind@ guard bit-clear stubs (0x100eb3e5..0x100efa76) ----
// Shape: mov eax, [g]; and eax, -2; mov [g], eax; ret.

// FUNCTION: Game.dll 0x100eb3e5 _Unwind_100eb3e5 size=14
// RELOC: 0x1 DIR32 _g_wave8_c_10143ad4
// RELOC: 0x9 DIR32 _g_wave8_c_10143ad4
extern "C" u32 __cdecl Unwind_100eb3e5(void) {
    return g_wave8_c_10143ad4 &= 0xFFFFFFFEu;
}

// FUNCTION: Game.dll 0x100eb570 _Unwind_100eb570 size=14
// RELOC: 0x1 DIR32 _g_wave8_c_10143748
// RELOC: 0x9 DIR32 _g_wave8_c_10143748
extern "C" u32 __cdecl Unwind_100eb570(void) {
    return g_wave8_c_10143748 &= 0xFFFFFFFEu;
}

// FUNCTION: Game.dll 0x100ecbf0 _Unwind_100ecbf0 size=14
// RELOC: 0x1 DIR32 _g_wave8_c_101438f8
// RELOC: 0x9 DIR32 _g_wave8_c_101438f8
extern "C" u32 __cdecl Unwind_100ecbf0(void) {
    return g_wave8_c_101438f8 &= 0xFFFFFFFEu;
}

// FUNCTION: Game.dll 0x100ed010 _Unwind_100ed010 size=14
// RELOC: 0x1 DIR32 _g_wave8_c_101438fc
// RELOC: 0x9 DIR32 _g_wave8_c_101438fc
extern "C" u32 __cdecl Unwind_100ed010(void) {
    return g_wave8_c_101438fc &= 0xFFFFFFFEu;
}

// FUNCTION: Game.dll 0x100ed070 _Unwind_100ed070 size=14
// RELOC: 0x1 DIR32 _g_wave8_c_10143900
// RELOC: 0x9 DIR32 _g_wave8_c_10143900
extern "C" u32 __cdecl Unwind_100ed070(void) {
    return g_wave8_c_10143900 &= 0xFFFFFFFEu;
}

// FUNCTION: Game.dll 0x100eda7a _Unwind_100eda7a size=14
// RELOC: 0x1 DIR32 _g_wave8_c_101438f8
// RELOC: 0x9 DIR32 _g_wave8_c_101438f8
extern "C" u32 __cdecl Unwind_100eda7a(void) {
    return g_wave8_c_101438f8 &= 0xFFFFFFFEu;
}

// FUNCTION: Game.dll 0x100ee6a0 _Unwind_100ee6a0 size=14
// RELOC: 0x1 DIR32 _g_wave8_c_10143acc
// RELOC: 0x9 DIR32 _g_wave8_c_10143acc
extern "C" u32 __cdecl Unwind_100ee6a0(void) {
    return g_wave8_c_10143acc &= 0xFFFFFFFEu;
}

// FUNCTION: Game.dll 0x100eea50 _Unwind_100eea50 size=14
// RELOC: 0x1 DIR32 _g_wave8_c_10143ad0
// RELOC: 0x9 DIR32 _g_wave8_c_10143ad0
extern "C" u32 __cdecl Unwind_100eea50(void) {
    return g_wave8_c_10143ad0 &= 0xFFFFFFFEu;
}

// FUNCTION: Game.dll 0x100eea90 _Unwind_100eea90 size=14
// RELOC: 0x1 DIR32 _g_wave8_c_10143ac8
// RELOC: 0x9 DIR32 _g_wave8_c_10143ac8
extern "C" u32 __cdecl Unwind_100eea90(void) {
    return g_wave8_c_10143ac8 &= 0xFFFFFFFEu;
}

// FUNCTION: Game.dll 0x100eec0e _Unwind_100eec0e size=14
// RELOC: 0x1 DIR32 _g_wave8_c_101438f8
// RELOC: 0x9 DIR32 _g_wave8_c_101438f8
extern "C" u32 __cdecl Unwind_100eec0e(void) {
    return g_wave8_c_101438f8 &= 0xFFFFFFFEu;
}

// FUNCTION: Game.dll 0x100ef910 _Unwind_100ef910 size=14
// RELOC: 0x1 DIR32 _g_wave8_c_101438fc
// RELOC: 0x9 DIR32 _g_wave8_c_101438fc
extern "C" u32 __cdecl Unwind_100ef910(void) {
    return g_wave8_c_101438fc &= 0xFFFFFFFEu;
}

// FUNCTION: Game.dll 0x100ef9b9 _Unwind_100ef9b9 size=14
// RELOC: 0x1 DIR32 _g_wave8_c_101438fc
// RELOC: 0x9 DIR32 _g_wave8_c_101438fc
extern "C" u32 __cdecl Unwind_100ef9b9(void) {
    return g_wave8_c_101438fc &= 0xFFFFFFFEu;
}

// FUNCTION: Game.dll 0x100efa69 _Unwind_100efa69 size=14
// RELOC: 0x1 DIR32 _g_wave8_c_10143900
// RELOC: 0x9 DIR32 _g_wave8_c_10143900
extern "C" u32 __cdecl Unwind_100efa69(void) {
    return g_wave8_c_10143900 &= 0xFFFFFFFEu;
}
