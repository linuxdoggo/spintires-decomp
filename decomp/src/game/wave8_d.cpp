#include "game/wave8_d.h"

// ---------------------------------------------------------------------------
// Referenced globals (game address pinned by // RELOC: annotations below).
// ---------------------------------------------------------------------------
extern "C" u32 g_W8_Guard10143ac8;                   // Game.dll 0x10143ac8
extern "C" u32 g_W8_Guard10143900;                   // Game.dll 0x10143900
extern "C" u32 g_W8_Guard10143adc;                   // Game.dll 0x10143adc
extern "C" wave8_d::Pair32 g_W8_PairSrc10119a50;     // Game.dll 0x10119a50
extern "C" wave8_d::Pair32 g_W8_PairDst1013c338;     // Game.dll 0x1013c338
extern "C" wave8_d::Pair32 g_W8_PairDst1013c368;     // Game.dll 0x1013c368
extern "C" wave8_d::Pair32 g_W8_PairDst1013c438;     // Game.dll 0x1013c438
extern "C" wave8_d::Pair32 g_W8_PairDst1013c398;     // Game.dll 0x1013c398
extern "C" wave8_d::Pair32 g_W8_PairDst1013c3e0;     // Game.dll 0x1013c3e0
extern "C" wave8_d::PackedFlags32 g_W8_Flags101435ec; // Game.dll 0x101435ec
extern "C" wave8_d::CopyBlock8 g_W8_Const100f978c;   // Game.dll 0x100f978c
extern "C" wave8_d::CopyBlock8 g_W8_Block1013c480;   // Game.dll 0x1013c480
extern "C" wave8_d::CopyBlock12 g_W8_Block1013c4b0;  // Game.dll 0x1013c4b0 (first 0x20 B initialized by 0x100f1450)
extern "C" wave8_d::CopyBlock12 g_W8_Block1013c440;  // Game.dll 0x1013c440
extern "C" u8 g_W8_Vtbl10104390;                     // Game.dll 0x10104390
extern "C" void* g_W8_VtblSlot10143728;              // Game.dll 0x10143728

// ---------------------------------------------------------------------------
// Static-init guard cleanup funclets (Unwind@ in functions.tsv).
// Target: mov eax,[guard]; and eax,-2; mov [guard],eax; ret
// (returning the cleared value keeps the result in eax instead of the
// memory-operand and form).
// ---------------------------------------------------------------------------
// FUNCTION: Game.dll 0x100f0237 _Unwind_100f0237 size=14
// RELOC: 0x1 DIR32 _g_W8_Guard10143ac8
// RELOC: 0x9 DIR32 _g_W8_Guard10143ac8
extern "C" u32 __cdecl Unwind_100f0237() {
    return g_W8_Guard10143ac8 &= ~1u;
}

// FUNCTION: Game.dll 0x100f0314 _Unwind_100f0314 size=14
// RELOC: 0x1 DIR32 _g_W8_Guard10143900
// RELOC: 0x9 DIR32 _g_W8_Guard10143900
extern "C" u32 __cdecl Unwind_100f0314() {
    return g_W8_Guard10143900 &= ~1u;
}

// FUNCTION: Game.dll 0x100f040a _Unwind_100f040a size=14
// RELOC: 0x1 DIR32 _g_W8_Guard10143900
// RELOC: 0x9 DIR32 _g_W8_Guard10143900
extern "C" u32 __cdecl Unwind_100f040a() {
    return g_W8_Guard10143900 &= ~1u;
}

// FUNCTION: Game.dll 0x100f0c1e _Unwind_100f0c1e size=14
// RELOC: 0x1 DIR32 _g_W8_Guard10143900
// RELOC: 0x9 DIR32 _g_W8_Guard10143900
extern "C" u32 __cdecl Unwind_100f0c1e() {
    return g_W8_Guard10143900 &= ~1u;
}

// FUNCTION: Game.dll 0x100f0c4d _Unwind_100f0c4d size=14
// RELOC: 0x1 DIR32 _g_W8_Guard10143900
// RELOC: 0x9 DIR32 _g_W8_Guard10143900
extern "C" u32 __cdecl Unwind_100f0c4d() {
    return g_W8_Guard10143900 &= ~1u;
}

// FUNCTION: Game.dll 0x100f0ef8 _Unwind_100f0ef8 size=14
// RELOC: 0x1 DIR32 _g_W8_Guard10143900
// RELOC: 0x9 DIR32 _g_W8_Guard10143900
extern "C" u32 __cdecl Unwind_100f0ef8() {
    return g_W8_Guard10143900 &= ~1u;
}

// FUNCTION: Game.dll 0x100f0f06 _Unwind_100f0f06 size=14
// RELOC: 0x1 DIR32 _g_W8_Guard10143900
// RELOC: 0x9 DIR32 _g_W8_Guard10143900
extern "C" u32 __cdecl Unwind_100f0f06() {
    return g_W8_Guard10143900 &= ~1u;
}

// FUNCTION: Game.dll 0x100f1220 _Unwind_100f1220 size=14
// RELOC: 0x1 DIR32 _g_W8_Guard10143adc
// RELOC: 0x9 DIR32 _g_W8_Guard10143adc
extern "C" u32 __cdecl Unwind_100f1220() {
    return g_W8_Guard10143adc &= ~1u;
}

// ---------------------------------------------------------------------------
// 8-byte global pair copies.
// ---------------------------------------------------------------------------
// FUNCTION: Game.dll 0x100f1310 _FUN_100f1310 size=23
// RELOC: 0x1 DIR32 _g_W8_PairSrc10119a50
// RELOC: 0x7 DIR32 _g_W8_PairSrc10119a50 addend=4
// RELOC: 0xc DIR32 _g_W8_PairDst1013c338
// RELOC: 0x12 DIR32 _g_W8_PairDst1013c338 addend=4
extern "C" void __cdecl FUN_100f1310() {
    g_W8_PairDst1013c338 = g_W8_PairSrc10119a50;
}

// FUNCTION: Game.dll 0x100f1330 _FUN_100f1330 size=23
// RELOC: 0x1 DIR32 _g_W8_PairSrc10119a50
// RELOC: 0x7 DIR32 _g_W8_PairSrc10119a50 addend=4
// RELOC: 0xc DIR32 _g_W8_PairDst1013c368
// RELOC: 0x12 DIR32 _g_W8_PairDst1013c368 addend=4
extern "C" void __cdecl FUN_100f1330() {
    g_W8_PairDst1013c368 = g_W8_PairSrc10119a50;
}

// FUNCTION: Game.dll 0x100f1350 _FUN_100f1350 size=23
// RELOC: 0x1 DIR32 _g_W8_PairSrc10119a50
// RELOC: 0x7 DIR32 _g_W8_PairSrc10119a50 addend=4
// RELOC: 0xc DIR32 _g_W8_PairDst1013c438
// RELOC: 0x12 DIR32 _g_W8_PairDst1013c438 addend=4
extern "C" void __cdecl FUN_100f1350() {
    g_W8_PairDst1013c438 = g_W8_PairSrc10119a50;
}

// FUNCTION: Game.dll 0x100f1370 _FUN_100f1370 size=23
// RELOC: 0x1 DIR32 _g_W8_PairSrc10119a50
// RELOC: 0x7 DIR32 _g_W8_PairSrc10119a50 addend=4
// RELOC: 0xc DIR32 _g_W8_PairDst1013c398
// RELOC: 0x12 DIR32 _g_W8_PairDst1013c398 addend=4
extern "C" void __cdecl FUN_100f1370() {
    g_W8_PairDst1013c398 = g_W8_PairSrc10119a50;
}

// FUNCTION: Game.dll 0x100f1390 _FUN_100f1390 size=23
// RELOC: 0x1 DIR32 _g_W8_PairSrc10119a50
// RELOC: 0x7 DIR32 _g_W8_PairSrc10119a50 addend=4
// RELOC: 0xc DIR32 _g_W8_PairDst1013c3e0
// RELOC: 0x12 DIR32 _g_W8_PairDst1013c3e0 addend=4
extern "C" void __cdecl FUN_100f1390() {
    g_W8_PairDst1013c3e0 = g_W8_PairSrc10119a50;
}

// ---------------------------------------------------------------------------
// Packed flags clear (bits 23..20, byte at +3, bits 19..0).
// ---------------------------------------------------------------------------
// FUNCTION: Game.dll 0x100f13b0 _FUN_100f13b0 size=28
// RELOC: 0x2 DIR32 _g_W8_Flags101435ec
// RELOC: 0xc DIR32 _g_W8_Flags101435ec addend=3
// RELOC: 0x13 DIR32 _g_W8_Flags101435ec
extern "C" void __cdecl FUN_100f13b0() {
    g_W8_Flags101435ec.m_mid = 0;
    g_W8_Flags101435ec.m_hi = 0;
    g_W8_Flags101435ec.m_lo = 0;
}

// ---------------------------------------------------------------------------
// 32-byte const-block copies from 0x100f978c.
// ---------------------------------------------------------------------------
// FUNCTION: Game.dll 0x100f13f0 _FUN_100f13f0 size=91
// RELOC: 0x1 DIR32 _g_W8_Const100f978c
// RELOC: 0x7 DIR32 _g_W8_Const100f978c addend=4
// RELOC: 0xd DIR32 _g_W8_Const100f978c addend=8
// RELOC: 0x12 DIR32 _g_W8_Block1013c480
// RELOC: 0x17 DIR32 _g_W8_Const100f978c addend=12
// RELOC: 0x1d DIR32 _g_W8_Block1013c480 addend=4
// RELOC: 0x23 DIR32 _g_W8_Const100f978c addend=16
// RELOC: 0x29 DIR32 _g_W8_Block1013c480 addend=8
// RELOC: 0x2f DIR32 _g_W8_Const100f978c addend=20
// RELOC: 0x34 DIR32 _g_W8_Block1013c480 addend=12
// RELOC: 0x39 DIR32 _g_W8_Const100f978c addend=24
// RELOC: 0x3f DIR32 _g_W8_Block1013c480 addend=16
// RELOC: 0x45 DIR32 _g_W8_Const100f978c addend=28
// RELOC: 0x4b DIR32 _g_W8_Block1013c480 addend=20
// RELOC: 0x50 DIR32 _g_W8_Block1013c480 addend=24
// RELOC: 0x56 DIR32 _g_W8_Block1013c480 addend=28
extern "C" void __cdecl FUN_100f13f0() {
    g_W8_Block1013c480.m_words[0] = g_W8_Const100f978c.m_words[0];
    g_W8_Block1013c480.m_words[1] = g_W8_Const100f978c.m_words[1];
    g_W8_Block1013c480.m_words[2] = g_W8_Const100f978c.m_words[2];
    g_W8_Block1013c480.m_words[3] = g_W8_Const100f978c.m_words[3];
    g_W8_Block1013c480.m_words[4] = g_W8_Const100f978c.m_words[4];
    g_W8_Block1013c480.m_words[5] = g_W8_Const100f978c.m_words[5];
    g_W8_Block1013c480.m_words[6] = g_W8_Const100f978c.m_words[6];
    g_W8_Block1013c480.m_words[7] = g_W8_Const100f978c.m_words[7];
}

// FUNCTION: Game.dll 0x100f1450 _FUN_100f1450 size=91
// RELOC: 0x1 DIR32 _g_W8_Const100f978c
// RELOC: 0x7 DIR32 _g_W8_Const100f978c addend=4
// RELOC: 0xd DIR32 _g_W8_Const100f978c addend=8
// RELOC: 0x12 DIR32 _g_W8_Block1013c4b0
// RELOC: 0x17 DIR32 _g_W8_Const100f978c addend=12
// RELOC: 0x1d DIR32 _g_W8_Block1013c4b0 addend=4
// RELOC: 0x23 DIR32 _g_W8_Const100f978c addend=16
// RELOC: 0x29 DIR32 _g_W8_Block1013c4b0 addend=8
// RELOC: 0x2f DIR32 _g_W8_Const100f978c addend=20
// RELOC: 0x34 DIR32 _g_W8_Block1013c4b0 addend=12
// RELOC: 0x39 DIR32 _g_W8_Const100f978c addend=24
// RELOC: 0x3f DIR32 _g_W8_Block1013c4b0 addend=16
// RELOC: 0x45 DIR32 _g_W8_Const100f978c addend=28
// RELOC: 0x4b DIR32 _g_W8_Block1013c4b0 addend=20
// RELOC: 0x50 DIR32 _g_W8_Block1013c4b0 addend=24
// RELOC: 0x56 DIR32 _g_W8_Block1013c4b0 addend=28
extern "C" void __cdecl FUN_100f1450() {
    g_W8_Block1013c4b0.m_words[0] = g_W8_Const100f978c.m_words[0];
    g_W8_Block1013c4b0.m_words[1] = g_W8_Const100f978c.m_words[1];
    g_W8_Block1013c4b0.m_words[2] = g_W8_Const100f978c.m_words[2];
    g_W8_Block1013c4b0.m_words[3] = g_W8_Const100f978c.m_words[3];
    g_W8_Block1013c4b0.m_words[4] = g_W8_Const100f978c.m_words[4];
    g_W8_Block1013c4b0.m_words[5] = g_W8_Const100f978c.m_words[5];
    g_W8_Block1013c4b0.m_words[6] = g_W8_Const100f978c.m_words[6];
    g_W8_Block1013c4b0.m_words[7] = g_W8_Const100f978c.m_words[7];
}

// ---------------------------------------------------------------------------
// 48-byte block copy 0x1013c4b0 -> 0x1013c440.
// ---------------------------------------------------------------------------
// FUNCTION: Game.dll 0x100f14b0 _FUN_100f14b0 size=137
// RELOC: 0x1 DIR32 _g_W8_Block1013c4b0
// RELOC: 0x7 DIR32 _g_W8_Block1013c4b0 addend=4
// RELOC: 0xd DIR32 _g_W8_Block1013c4b0 addend=8
// RELOC: 0x12 DIR32 _g_W8_Block1013c440
// RELOC: 0x17 DIR32 _g_W8_Block1013c4b0 addend=12
// RELOC: 0x1d DIR32 _g_W8_Block1013c440 addend=4
// RELOC: 0x23 DIR32 _g_W8_Block1013c4b0 addend=16
// RELOC: 0x29 DIR32 _g_W8_Block1013c440 addend=8
// RELOC: 0x2f DIR32 _g_W8_Block1013c4b0 addend=20
// RELOC: 0x34 DIR32 _g_W8_Block1013c440 addend=12
// RELOC: 0x39 DIR32 _g_W8_Block1013c4b0 addend=24
// RELOC: 0x3f DIR32 _g_W8_Block1013c440 addend=16
// RELOC: 0x45 DIR32 _g_W8_Block1013c4b0 addend=28
// RELOC: 0x4b DIR32 _g_W8_Block1013c440 addend=20
// RELOC: 0x51 DIR32 _g_W8_Block1013c4b0 addend=32
// RELOC: 0x56 DIR32 _g_W8_Block1013c440 addend=24
// RELOC: 0x5b DIR32 _g_W8_Block1013c4b0 addend=36
// RELOC: 0x61 DIR32 _g_W8_Block1013c440 addend=28
// RELOC: 0x67 DIR32 _g_W8_Block1013c4b0 addend=40
// RELOC: 0x6d DIR32 _g_W8_Block1013c440 addend=32
// RELOC: 0x73 DIR32 _g_W8_Block1013c4b0 addend=44
// RELOC: 0x78 DIR32 _g_W8_Block1013c440 addend=36
// RELOC: 0x7e DIR32 _g_W8_Block1013c440 addend=40
// RELOC: 0x84 DIR32 _g_W8_Block1013c440 addend=44
extern "C" void __cdecl FUN_100f14b0() {
    g_W8_Block1013c440.m_words[0] = g_W8_Block1013c4b0.m_words[0];
    g_W8_Block1013c440.m_words[1] = g_W8_Block1013c4b0.m_words[1];
    g_W8_Block1013c440.m_words[2] = g_W8_Block1013c4b0.m_words[2];
    g_W8_Block1013c440.m_words[3] = g_W8_Block1013c4b0.m_words[3];
    g_W8_Block1013c440.m_words[4] = g_W8_Block1013c4b0.m_words[4];
    g_W8_Block1013c440.m_words[5] = g_W8_Block1013c4b0.m_words[5];
    g_W8_Block1013c440.m_words[6] = g_W8_Block1013c4b0.m_words[6];
    g_W8_Block1013c440.m_words[7] = g_W8_Block1013c4b0.m_words[7];
    g_W8_Block1013c440.m_words[8] = g_W8_Block1013c4b0.m_words[8];
    g_W8_Block1013c440.m_words[9] = g_W8_Block1013c4b0.m_words[9];
    g_W8_Block1013c440.m_words[10] = g_W8_Block1013c4b0.m_words[10];
    g_W8_Block1013c440.m_words[11] = g_W8_Block1013c4b0.m_words[11];
}

// ---------------------------------------------------------------------------
// Store vtable/global pointer 0x10104390 into 0x10143728.
// ---------------------------------------------------------------------------
// FUNCTION: Game.dll 0x100f15e0 _FUN_100f15e0 size=11
// RELOC: 0x2 DIR32 _g_W8_VtblSlot10143728
// RELOC: 0x6 DIR32 _g_W8_Vtbl10104390
extern "C" void __cdecl FUN_100f15e0() {
    g_W8_VtblSlot10143728 = &g_W8_Vtbl10104390;
}
