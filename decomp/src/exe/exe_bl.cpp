#include "exe/exe_bl.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00be0000..0x00bfffff (unit exe/exe_bl).
//
// Every global below is referenced by absolute address. The exe has no PE
// .reloc section, so each data reference is pinned by an explicit
// `// RELOC: <off> DIR32 <symbol>` line under its function annotation.
//
// The range consists almost entirely of tiny static-initializer fragments:
//   * global-to-global copies (one, two, three or four at a time),
//   * pushes of static objects onto a singly linked list,
//   * pointer stores of the address of another static object,
//   * two x87 loops that clear 96 blocks of 12 floats.
// ---------------------------------------------------------------------------

extern "C" u32 g_exe_00ca004c;
extern "C" u32 g_exe_00c9f9cc;
extern "C" u32 g_exe_00ca002c;
extern "C" u32 g_exe_00ca0198;
extern "C" u32 g_exe_00ca0038;
extern "C" u32 g_exe_00ca01e0;
extern "C" u32 g_exe_00ca003c;
extern "C" u32 g_exe_00ca01f8;
extern "C" u32 g_exe_00ca0228;
extern "C" u32 g_exe_00ca07a0;
extern "C" u32 g_exe_00ca0980;
extern "C" u32 g_exe_00ca0aa0;
extern "C" u32 g_exe_00ca0b10;
extern "C" u32 g_exe_00ca0bf8;
extern "C" u32 g_exe_00ca0ed8;
extern "C" u32 g_exe_00ca0ff8;
extern "C" u32 g_exe_00ca1cc0;
extern "C" u32 g_exe_00ca2178;
extern "C" u32 g_exe_00ca1cc8;
extern "C" u32 g_exe_00ca2100;
extern "C" u32 g_exe_00ca1ccc;
extern "C" u32 g_exe_00ca2088;
extern "C" u32 g_exe_00ca24d0;
extern "C" u32 g_exe_00ca2838;
extern "C" u32 g_exe_00ca24dc;
extern "C" u32 g_exe_00ca28e0;
extern "C" u32 g_exe_00ca24fc;
extern "C" u32 g_exe_00ca2928;
extern "C" u32 g_exe_00ca2500;
extern "C" u32 g_exe_00ca2988;
extern "C" u32 g_exe_00ca2520;
extern "C" u32 g_exe_00ca2ac0;
extern "C" u32 g_exe_00ca252c;
extern "C" u32 g_exe_00ca2c10;
extern "C" u32 g_exe_00ca3f34;
extern "C" u32 g_exe_00ca4768;
extern "C" u32 g_exe_00ca3f38;
extern "C" u32 g_exe_00ca4600;
extern "C" u32 g_exe_00ca3f40;
extern "C" u32 g_exe_00ca4708;
extern "C" u32 g_exe_00ca6904;
extern "C" u32 g_exe_00ca6a70;
extern "C" u32 g_exe_00ca6924;
extern "C" u32 g_exe_00ca6ad0;
extern "C" u32 g_exe_00ca6ba8;
extern "C" u32 g_exe_00caa4bc;
extern "C" u32 g_exe_00caa720;

// Two-global copies.
extern "C" u32 g_exe_00ca0518;
extern "C" u32 g_exe_00ca05e8;
extern "C" u32 g_exe_00ca0600;
extern "C" u32 g_exe_00ca07a8;
extern "C" u32 g_exe_00ca0818;
extern "C" u32 g_exe_00ca07a4;
extern "C" u32 g_exe_00ca0830;
extern "C" u32 g_exe_00ca0ce8;
extern "C" u32 g_exe_00ca0d70;
extern "C" u32 g_exe_00ca0cec;
extern "C" u32 g_exe_00ca0d88;
extern "C" u32 g_exe_00ca2508;
extern "C" u32 g_exe_00ca2a00;
extern "C" u32 g_exe_00ca2518;
extern "C" u32 g_exe_00ca2a30;
extern "C" u32 g_exe_00ca690c;
extern "C" u32 g_exe_00ca6b48;
extern "C" u32 g_exe_00ca6b60;
extern "C" u32 g_exe_00ca98c0;
extern "C" u32 g_exe_00ca9a78;
extern "C" u32 g_exe_00ca98bc;
extern "C" u32 g_exe_00ca9af0;
extern "C" u32 g_exe_00ca9b98;
extern "C" u32 g_exe_00ca9bc8;

// Three-global copies.
extern "C" u32 g_exe_00ca98c8;
extern "C" u32 g_exe_00ca9a00;
extern "C" u32 g_exe_00ca98cc;
extern "C" u32 g_exe_00ca9a30;
extern "C" u32 g_exe_00ca98d0;
extern "C" u32 g_exe_00ca9a48;
extern "C" u32 g_exe_00ca98d4;
extern "C" u32 g_exe_00ca9c28;
extern "C" u32 g_exe_00ca98d8;
extern "C" u32 g_exe_00ca9c58;
extern "C" u32 g_exe_00ca98dc;
extern "C" u32 g_exe_00ca9c88;

// Four-global copy.
extern "C" u32 g_exe_00ca255c;
extern "C" u32 g_exe_00ca2560;
extern "C" u32 g_exe_00ca2558;
extern "C" u32 g_exe_00ca2554;
extern "C" u32 g_exe_00ca2d00;
extern "C" u32 g_exe_00ca2d18;
extern "C" u32 g_exe_00ca2e38;
extern "C" u32 g_exe_00ca3138;

// One load, two stores.
extern "C" u32 g_exe_00caa4a0;
extern "C" u32 g_exe_00caa510;
extern "C" u32 g_exe_00caa528;

// Two loads, three stores.
extern "C" u32 g_exe_00caa4ac;
extern "C" u32 g_exe_00caa5d0;
extern "C" u32 g_exe_00caa5e8;
extern "C" u32 g_exe_00caa4b0;
extern "C" u32 g_exe_00caa618;

// Static registration list head + nodes.
extern "C" exe_bl::RegNode* g_exe_00cc0be8;
extern "C" exe_bl::RegNode g_exe_00ca3e10;
extern "C" exe_bl::RegNode g_exe_00ca5040;
extern "C" exe_bl::RegNode g_exe_00ca5540;
extern "C" exe_bl::RegNode g_exe_00ca55d0;
extern "C" exe_bl::RegNode g_exe_00ca6f80;
extern "C" exe_bl::RegNode g_exe_00ca6fec;
extern "C" exe_bl::RegNode g_exe_00ca73f8;
extern "C" exe_bl::RegNode g_exe_00ca76fc;
extern "C" exe_bl::RegNode g_exe_00ca77c0;
extern "C" exe_bl::RegNode g_exe_00caa440;
extern "C" exe_bl::RegNode g_exe_00caa450;

// Pointer stores: destination pointer slot, then the object it points at.
extern "C" void* g_exe_00cc1adc;
extern "C" void* g_exe_00c9f3e0;
extern "C" void* g_exe_00cc4410;
extern "C" void* g_exe_00ccabd4;
extern "C" void* g_exe_00ccac14;
extern "C" void* g_exe_00ccac30;
extern "C" void* g_exe_00ca78b8;
extern "C" u8 g_exe_00bf4bfc[];
extern "C" u8 g_exe_00bf4c44[];
extern "C" u8 g_exe_00bece58[];
extern "C" u8 g_exe_00c15d58[];

namespace exe_bl {

// ---------------------------------------------------------------------------
// Single global-to-global copies.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00be0030 ?Copy_0030@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca004c
// RELOC: 0x6 DIR32 _g_exe_00c9f9cc
void Copy_0030() { g_exe_00c9f9cc = g_exe_00ca004c; }

// FUNCTION: SpinTires.exe 0x00be0420 ?Copy_0420@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca002c
// RELOC: 0x6 DIR32 _g_exe_00ca0198
void Copy_0420() { g_exe_00ca0198 = g_exe_00ca002c; }

// FUNCTION: SpinTires.exe 0x00be0610 ?Copy_0610@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca0038
// RELOC: 0x6 DIR32 _g_exe_00ca01e0
void Copy_0610() { g_exe_00ca01e0 = g_exe_00ca0038; }

// FUNCTION: SpinTires.exe 0x00be0770 ?Copy_0770@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca003c
// RELOC: 0x6 DIR32 _g_exe_00ca01f8
void Copy_0770() { g_exe_00ca01f8 = g_exe_00ca003c; }

// FUNCTION: SpinTires.exe 0x00be0af0 ?Copy_0af0@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca004c
// RELOC: 0x6 DIR32 _g_exe_00ca0228
void Copy_0af0() { g_exe_00ca0228 = g_exe_00ca004c; }

// FUNCTION: SpinTires.exe 0x00be1310 ?Copy_1310@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca07a0
// RELOC: 0x6 DIR32 _g_exe_00ca0980
void Copy_1310() { g_exe_00ca0980 = g_exe_00ca07a0; }

// FUNCTION: SpinTires.exe 0x00be1390 ?Copy_1390@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca004c
// RELOC: 0x6 DIR32 _g_exe_00ca0aa0
void Copy_1390() { g_exe_00ca0aa0 = g_exe_00ca004c; }

// FUNCTION: SpinTires.exe 0x00be16d0 ?Copy_16d0@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca0b10
// RELOC: 0x6 DIR32 _g_exe_00ca0bf8
void Copy_16d0() { g_exe_00ca0bf8 = g_exe_00ca0b10; }

// FUNCTION: SpinTires.exe 0x00be1970 ?Copy_1970@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca004c
// RELOC: 0x6 DIR32 _g_exe_00ca0ed8
void Copy_1970() { g_exe_00ca0ed8 = g_exe_00ca004c; }

// FUNCTION: SpinTires.exe 0x00be1b10 ?Copy_1b10@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca004c
// RELOC: 0x6 DIR32 _g_exe_00ca0ff8
void Copy_1b10() { g_exe_00ca0ff8 = g_exe_00ca004c; }

// FUNCTION: SpinTires.exe 0x00be1c00 ?Copy_1c00@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca1cc0
// RELOC: 0x6 DIR32 _g_exe_00ca2178
void Copy_1c00() { g_exe_00ca2178 = g_exe_00ca1cc0; }

// FUNCTION: SpinTires.exe 0x00be1d10 ?Copy_1d10@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca1cc8
// RELOC: 0x6 DIR32 _g_exe_00ca2100
void Copy_1d10() { g_exe_00ca2100 = g_exe_00ca1cc8; }

// FUNCTION: SpinTires.exe 0x00be2000 ?Copy_2000@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca1ccc
// RELOC: 0x6 DIR32 _g_exe_00ca2088
void Copy_2000() { g_exe_00ca2088 = g_exe_00ca1ccc; }

// FUNCTION: SpinTires.exe 0x00be2530 ?Copy_2530@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca24d0
// RELOC: 0x6 DIR32 _g_exe_00ca2838
void Copy_2530() { g_exe_00ca2838 = g_exe_00ca24d0; }

// FUNCTION: SpinTires.exe 0x00be2950 ?Copy_2950@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca24dc
// RELOC: 0x6 DIR32 _g_exe_00ca28e0
void Copy_2950() { g_exe_00ca28e0 = g_exe_00ca24dc; }

// FUNCTION: SpinTires.exe 0x00be3450 ?Copy_3450@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca24fc
// RELOC: 0x6 DIR32 _g_exe_00ca2928
void Copy_3450() { g_exe_00ca2928 = g_exe_00ca24fc; }

// FUNCTION: SpinTires.exe 0x00be3630 ?Copy_3630@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca2500
// RELOC: 0x6 DIR32 _g_exe_00ca2988
void Copy_3630() { g_exe_00ca2988 = g_exe_00ca2500; }

// FUNCTION: SpinTires.exe 0x00be3d30 ?Copy_3d30@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca2520
// RELOC: 0x6 DIR32 _g_exe_00ca2ac0
void Copy_3d30() { g_exe_00ca2ac0 = g_exe_00ca2520; }

// FUNCTION: SpinTires.exe 0x00be4050 ?Copy_4050@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca252c
// RELOC: 0x6 DIR32 _g_exe_00ca2c10
void Copy_4050() { g_exe_00ca2c10 = g_exe_00ca252c; }

// FUNCTION: SpinTires.exe 0x00be4840 ?Copy_4840@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca3f34
// RELOC: 0x6 DIR32 _g_exe_00ca4768
void Copy_4840() { g_exe_00ca4768 = g_exe_00ca3f34; }

// FUNCTION: SpinTires.exe 0x00be4c00 ?Copy_4c00@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca3f38
// RELOC: 0x6 DIR32 _g_exe_00ca4600
void Copy_4c00() { g_exe_00ca4600 = g_exe_00ca3f38; }

// FUNCTION: SpinTires.exe 0x00be5050 ?Copy_5050@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca3f40
// RELOC: 0x6 DIR32 _g_exe_00ca4708
void Copy_5050() { g_exe_00ca4708 = g_exe_00ca3f40; }

// FUNCTION: SpinTires.exe 0x00be6f70 ?Copy_6f70@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca6904
// RELOC: 0x6 DIR32 _g_exe_00ca6a70
void Copy_6f70() { g_exe_00ca6a70 = g_exe_00ca6904; }

// FUNCTION: SpinTires.exe 0x00be7030 ?Copy_7030@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca6924
// RELOC: 0x6 DIR32 _g_exe_00ca6ad0
void Copy_7030() { g_exe_00ca6ad0 = g_exe_00ca6924; }

// FUNCTION: SpinTires.exe 0x00be75b0 ?Copy_75b0@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00ca6924
// RELOC: 0x6 DIR32 _g_exe_00ca6ba8
void Copy_75b0() { g_exe_00ca6ba8 = g_exe_00ca6924; }

// FUNCTION: SpinTires.exe 0x00be8250 ?Copy_8250@exe_bl@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_exe_00caa4bc
// RELOC: 0x6 DIR32 _g_exe_00caa720
void Copy_8250() { g_exe_00caa720 = g_exe_00caa4bc; }

// ---------------------------------------------------------------------------
// Two independent global-to-global copies.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00be1130 ?Copy2_1130@exe_bl@@YAXXZ size=23
// RELOC: 0x1 DIR32 _g_exe_00ca004c
// RELOC: 0x7 DIR32 _g_exe_00ca0518
// RELOC: 0xc DIR32 _g_exe_00ca05e8
// RELOC: 0x12 DIR32 _g_exe_00ca0600
void Copy2_1130() {
    g_exe_00ca05e8 = g_exe_00ca004c;
    g_exe_00ca0600 = g_exe_00ca0518;
}

// FUNCTION: SpinTires.exe 0x00be12c0 ?Copy2_12c0@exe_bl@@YAXXZ size=23
// RELOC: 0x1 DIR32 _g_exe_00ca07a8
// RELOC: 0x7 DIR32 _g_exe_00ca07a4
// RELOC: 0xc DIR32 _g_exe_00ca0818
// RELOC: 0x12 DIR32 _g_exe_00ca0830
void Copy2_12c0() {
    g_exe_00ca0818 = g_exe_00ca07a8;
    g_exe_00ca0830 = g_exe_00ca07a4;
}

// FUNCTION: SpinTires.exe 0x00be1920 ?Copy2_1920@exe_bl@@YAXXZ size=23
// RELOC: 0x1 DIR32 _g_exe_00ca0ce8
// RELOC: 0x7 DIR32 _g_exe_00ca0cec
// RELOC: 0xc DIR32 _g_exe_00ca0d70
// RELOC: 0x12 DIR32 _g_exe_00ca0d88
void Copy2_1920() {
    g_exe_00ca0d70 = g_exe_00ca0ce8;
    g_exe_00ca0d88 = g_exe_00ca0cec;
}

// FUNCTION: SpinTires.exe 0x00be37d0 ?Copy2_37d0@exe_bl@@YAXXZ size=23
// RELOC: 0x1 DIR32 _g_exe_00ca2508
// RELOC: 0x7 DIR32 _g_exe_00ca2518
// RELOC: 0xc DIR32 _g_exe_00ca2a00
// RELOC: 0x12 DIR32 _g_exe_00ca2a30
void Copy2_37d0() {
    g_exe_00ca2a00 = g_exe_00ca2508;
    g_exe_00ca2a30 = g_exe_00ca2518;
}

// FUNCTION: SpinTires.exe 0x00be7180 ?Copy2_7180@exe_bl@@YAXXZ size=23
// RELOC: 0x1 DIR32 _g_exe_00ca6924
// RELOC: 0x7 DIR32 _g_exe_00ca690c
// RELOC: 0xc DIR32 _g_exe_00ca6b48
// RELOC: 0x12 DIR32 _g_exe_00ca6b60
void Copy2_7180() {
    g_exe_00ca6b48 = g_exe_00ca6924;
    g_exe_00ca6b60 = g_exe_00ca690c;
}

// FUNCTION: SpinTires.exe 0x00be7ec0 ?Copy2_7ec0@exe_bl@@YAXXZ size=23
// RELOC: 0x1 DIR32 _g_exe_00ca98c0
// RELOC: 0x7 DIR32 _g_exe_00ca98bc
// RELOC: 0xc DIR32 _g_exe_00ca9a78
// RELOC: 0x12 DIR32 _g_exe_00ca9af0
void Copy2_7ec0() {
    g_exe_00ca9a78 = g_exe_00ca98c0;
    g_exe_00ca9af0 = g_exe_00ca98bc;
}

// FUNCTION: SpinTires.exe 0x00be7f10 ?Copy2_7f10@exe_bl@@YAXXZ size=23
// RELOC: 0x1 DIR32 _g_exe_00ca98c0
// RELOC: 0x7 DIR32 _g_exe_00ca98bc
// RELOC: 0xc DIR32 _g_exe_00ca9b98
// RELOC: 0x12 DIR32 _g_exe_00ca9bc8
void Copy2_7f10() {
    g_exe_00ca9b98 = g_exe_00ca98c0;
    g_exe_00ca9bc8 = g_exe_00ca98bc;
}

// ---------------------------------------------------------------------------
// Three independent global-to-global copies.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00be7c30 ?Copy3_7c30@exe_bl@@YAXXZ size=35
// RELOC: 0x1 DIR32 _g_exe_00ca98c8
// RELOC: 0x7 DIR32 _g_exe_00ca98cc
// RELOC: 0xd DIR32 _g_exe_00ca98d0
// RELOC: 0x12 DIR32 _g_exe_00ca9a00
// RELOC: 0x18 DIR32 _g_exe_00ca9a30
// RELOC: 0x1e DIR32 _g_exe_00ca9a48
void Copy3_7c30() {
    g_exe_00ca9a00 = g_exe_00ca98c8;
    g_exe_00ca9a30 = g_exe_00ca98cc;
    g_exe_00ca9a48 = g_exe_00ca98d0;
}

// FUNCTION: SpinTires.exe 0x00be7fc0 ?Copy3_7fc0@exe_bl@@YAXXZ size=35
// RELOC: 0x1 DIR32 _g_exe_00ca98d4
// RELOC: 0x7 DIR32 _g_exe_00ca98d8
// RELOC: 0xd DIR32 _g_exe_00ca98dc
// RELOC: 0x12 DIR32 _g_exe_00ca9c28
// RELOC: 0x18 DIR32 _g_exe_00ca9c58
// RELOC: 0x1e DIR32 _g_exe_00ca9c88
void Copy3_7fc0() {
    g_exe_00ca9c28 = g_exe_00ca98d4;
    g_exe_00ca9c58 = g_exe_00ca98d8;
    g_exe_00ca9c88 = g_exe_00ca98dc;
}

// ---------------------------------------------------------------------------
// Four independent global-to-global copies (loads hoisted, then stores).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00be41e0 ?Copy4_41e0@exe_bl@@YAXXZ size=45
// RELOC: 0x1 DIR32 _g_exe_00ca255c
// RELOC: 0x7 DIR32 _g_exe_00ca2560
// RELOC: 0xd DIR32 _g_exe_00ca2558
// RELOC: 0x12 DIR32 _g_exe_00ca2d00
// RELOC: 0x17 DIR32 _g_exe_00ca2554
// RELOC: 0x1d DIR32 _g_exe_00ca2d18
// RELOC: 0x23 DIR32 _g_exe_00ca2e38
// RELOC: 0x28 DIR32 _g_exe_00ca3138
void Copy4_41e0() {
    u32 a = g_exe_00ca255c;
    u32 b = g_exe_00ca2560;
    u32 c = g_exe_00ca2558;
    g_exe_00ca2d00 = a;
    u32 d = g_exe_00ca2554;
    g_exe_00ca2d18 = b;
    g_exe_00ca2e38 = c;
    g_exe_00ca3138 = d;
}

// ---------------------------------------------------------------------------
// One load broadcast to two destinations.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00be8160 ?Broadcast_8160@exe_bl@@YAXXZ size=16
// RELOC: 0x1 DIR32 _g_exe_00caa4a0
// RELOC: 0x6 DIR32 _g_exe_00caa510
// RELOC: 0xb DIR32 _g_exe_00caa528
void Broadcast_8160() {
    g_exe_00caa510 = g_exe_00caa4a0;
    g_exe_00caa528 = g_exe_00caa4a0;
}

// ---------------------------------------------------------------------------
// Two loads, three stores (first load goes to two destinations).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00be8200 ?Copy2x3_8200@exe_bl@@YAXXZ size=26
// RELOC: 0x1 DIR32 _g_exe_00caa4ac
// RELOC: 0x6 DIR32 _g_exe_00caa5d0
// RELOC: 0xb DIR32 _g_exe_00caa5e8
// RELOC: 0x10 DIR32 _g_exe_00caa4b0
// RELOC: 0x15 DIR32 _g_exe_00caa618
void Copy2x3_8200() {
    g_exe_00caa5d0 = g_exe_00caa4ac;
    g_exe_00caa5e8 = g_exe_00caa4ac;
    g_exe_00caa618 = g_exe_00caa4b0;
}

// ---------------------------------------------------------------------------
// Static registration: push a node onto the list at 0x00cc0be8.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00be43e0 ?Register_43e0@exe_bl@@YAXXZ size=21
// RELOC: 0x1 DIR32 _g_exe_00cc0be8
// RELOC: 0x6 DIR32 _g_exe_00ca3e10 addend=8
// RELOC: 0xc DIR32 _g_exe_00cc0be8
// RELOC: 0x10 DIR32 _g_exe_00ca3e10
void Register_43e0() {
    g_exe_00ca3e10.m_next = g_exe_00cc0be8;
    g_exe_00cc0be8 = &g_exe_00ca3e10;
}

// FUNCTION: SpinTires.exe 0x00be5340 ?Register_5340@exe_bl@@YAXXZ size=21
// RELOC: 0x1 DIR32 _g_exe_00cc0be8
// RELOC: 0x6 DIR32 _g_exe_00ca5040 addend=8
// RELOC: 0xc DIR32 _g_exe_00cc0be8
// RELOC: 0x10 DIR32 _g_exe_00ca5040
void Register_5340() {
    g_exe_00ca5040.m_next = g_exe_00cc0be8;
    g_exe_00cc0be8 = &g_exe_00ca5040;
}

// FUNCTION: SpinTires.exe 0x00be53b0 ?Register_53b0@exe_bl@@YAXXZ size=21
// RELOC: 0x1 DIR32 _g_exe_00cc0be8
// RELOC: 0x6 DIR32 _g_exe_00ca5540 addend=8
// RELOC: 0xc DIR32 _g_exe_00cc0be8
// RELOC: 0x10 DIR32 _g_exe_00ca5540
void Register_53b0() {
    g_exe_00ca5540.m_next = g_exe_00cc0be8;
    g_exe_00cc0be8 = &g_exe_00ca5540;
}

// FUNCTION: SpinTires.exe 0x00be53d0 ?Register_53d0@exe_bl@@YAXXZ size=21
// RELOC: 0x1 DIR32 _g_exe_00cc0be8
// RELOC: 0x6 DIR32 _g_exe_00ca55d0 addend=8
// RELOC: 0xc DIR32 _g_exe_00cc0be8
// RELOC: 0x10 DIR32 _g_exe_00ca55d0
void Register_53d0() {
    g_exe_00ca55d0.m_next = g_exe_00cc0be8;
    g_exe_00cc0be8 = &g_exe_00ca55d0;
}

// FUNCTION: SpinTires.exe 0x00be78f0 ?Register_78f0@exe_bl@@YAXXZ size=21
// RELOC: 0x1 DIR32 _g_exe_00cc0be8
// RELOC: 0x6 DIR32 _g_exe_00ca6f80 addend=8
// RELOC: 0xc DIR32 _g_exe_00cc0be8
// RELOC: 0x10 DIR32 _g_exe_00ca6f80
void Register_78f0() {
    g_exe_00ca6f80.m_next = g_exe_00cc0be8;
    g_exe_00cc0be8 = &g_exe_00ca6f80;
}

// FUNCTION: SpinTires.exe 0x00be7910 ?Register_7910@exe_bl@@YAXXZ size=21
// RELOC: 0x1 DIR32 _g_exe_00cc0be8
// RELOC: 0x6 DIR32 _g_exe_00ca6fec addend=8
// RELOC: 0xc DIR32 _g_exe_00cc0be8
// RELOC: 0x10 DIR32 _g_exe_00ca6fec
void Register_7910() {
    g_exe_00ca6fec.m_next = g_exe_00cc0be8;
    g_exe_00cc0be8 = &g_exe_00ca6fec;
}

// FUNCTION: SpinTires.exe 0x00be7990 ?Register_7990@exe_bl@@YAXXZ size=21
// RELOC: 0x1 DIR32 _g_exe_00cc0be8
// RELOC: 0x6 DIR32 _g_exe_00ca73f8 addend=8
// RELOC: 0xc DIR32 _g_exe_00cc0be8
// RELOC: 0x10 DIR32 _g_exe_00ca73f8
void Register_7990() {
    g_exe_00ca73f8.m_next = g_exe_00cc0be8;
    g_exe_00cc0be8 = &g_exe_00ca73f8;
}

// FUNCTION: SpinTires.exe 0x00be79c0 ?Register_79c0@exe_bl@@YAXXZ size=21
// RELOC: 0x1 DIR32 _g_exe_00cc0be8
// RELOC: 0x6 DIR32 _g_exe_00ca76fc addend=8
// RELOC: 0xc DIR32 _g_exe_00cc0be8
// RELOC: 0x10 DIR32 _g_exe_00ca76fc
void Register_79c0() {
    g_exe_00ca76fc.m_next = g_exe_00cc0be8;
    g_exe_00cc0be8 = &g_exe_00ca76fc;
}

// FUNCTION: SpinTires.exe 0x00be79e0 ?Register_79e0@exe_bl@@YAXXZ size=21
// RELOC: 0x1 DIR32 _g_exe_00cc0be8
// RELOC: 0x6 DIR32 _g_exe_00ca77c0 addend=8
// RELOC: 0xc DIR32 _g_exe_00cc0be8
// RELOC: 0x10 DIR32 _g_exe_00ca77c0
void Register_79e0() {
    g_exe_00ca77c0.m_next = g_exe_00cc0be8;
    g_exe_00cc0be8 = &g_exe_00ca77c0;
}

// FUNCTION: SpinTires.exe 0x00be80c0 ?Register_80c0@exe_bl@@YAXXZ size=21
// RELOC: 0x1 DIR32 _g_exe_00cc0be8
// RELOC: 0x6 DIR32 _g_exe_00caa440 addend=8
// RELOC: 0xc DIR32 _g_exe_00cc0be8
// RELOC: 0x10 DIR32 _g_exe_00caa440
void Register_80c0() {
    g_exe_00caa440.m_next = g_exe_00cc0be8;
    g_exe_00cc0be8 = &g_exe_00caa440;
}

// FUNCTION: SpinTires.exe 0x00be80e0 ?Register_80e0@exe_bl@@YAXXZ size=21
// RELOC: 0x1 DIR32 _g_exe_00cc0be8
// RELOC: 0x6 DIR32 _g_exe_00caa450 addend=8
// RELOC: 0xc DIR32 _g_exe_00cc0be8
// RELOC: 0x10 DIR32 _g_exe_00caa450
void Register_80e0() {
    g_exe_00caa450.m_next = g_exe_00cc0be8;
    g_exe_00cc0be8 = &g_exe_00caa450;
}

// ---------------------------------------------------------------------------
// Pointer stores: *slot = &object.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00bea080 ?SetPtr_a080@exe_bl@@YAXXZ size=11
// RELOC: 0x2 DIR32 _g_exe_00cc1adc
// RELOC: 0x6 DIR32 _g_exe_00bf4bfc
void SetPtr_a080() { g_exe_00cc1adc = g_exe_00bf4bfc; }

// FUNCTION: SpinTires.exe 0x00bea090 ?SetPtr_a090@exe_bl@@YAXXZ size=11
// RELOC: 0x2 DIR32 _g_exe_00c9f3e0
// RELOC: 0x6 DIR32 _g_exe_00bf4c44
void SetPtr_a090() { g_exe_00c9f3e0 = g_exe_00bf4c44; }

// FUNCTION: SpinTires.exe 0x00bea0a0 ?SetPtr_a0a0@exe_bl@@YAXXZ size=11
// RELOC: 0x2 DIR32 _g_exe_00cc4410
// RELOC: 0x6 DIR32 _g_exe_00bece58
void SetPtr_a0a0() { g_exe_00cc4410 = g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00bea0b0 ?SetPtr_a0b0@exe_bl@@YAXXZ size=11
// RELOC: 0x2 DIR32 _g_exe_00ccabd4
// RELOC: 0x6 DIR32 _g_exe_00c15d58
void SetPtr_a0b0() { g_exe_00ccabd4 = g_exe_00c15d58; }

// FUNCTION: SpinTires.exe 0x00bea0c0 ?SetPtr_a0c0@exe_bl@@YAXXZ size=11
// RELOC: 0x2 DIR32 _g_exe_00ccac14
// RELOC: 0x6 DIR32 _g_exe_00bece58
void SetPtr_a0c0() { g_exe_00ccac14 = g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00bea0d0 ?SetPtr_a0d0@exe_bl@@YAXXZ size=11
// RELOC: 0x2 DIR32 _g_exe_00ccac30
// RELOC: 0x6 DIR32 _g_exe_00bece58
void SetPtr_a0d0() { g_exe_00ccac30 = g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x00bea0e0 ?SetPtr_a0e0@exe_bl@@YAXXZ size=11
// RELOC: 0x2 DIR32 _g_exe_00ca78b8
// RELOC: 0x6 DIR32 _g_exe_00bece58
void SetPtr_a0e0() { g_exe_00ca78b8 = g_exe_00bece58; }

} // namespace exe_bl

namespace exe_bl {

// ---------------------------------------------------------------------------
// x87 zero-fill loops over 0x30-byte records (96 and 192 records). The three
// float pointers walk the three fields of each record; the retail build's
// optimizer keeps them as one induction group and splits the 12 stores 6/2/4.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00be1ba0 ?ClearRecords_1ba0@exe_bl@@YAXXZ size=59
void ClearRecords_1ba0() {
    Record30* rec = (Record30*)0x00cc2f00;
    float* a = rec->m_a;
    float* b = rec->m_b;
    float* c = rec->m_c;
    for (int i = 0x5f; i >= 0; i--) {
        a[0] = 0.0f; a[1] = 0.0f; a[2] = 0.0f; a[3] = 0.0f; a[4] = 0.0f; a[5] = 0.0f;
        b[0] = 0.0f; b[1] = 0.0f;
        c[0] = 0.0f; c[1] = 0.0f; c[2] = 0.0f; c[3] = 0.0f;
        a += 12; b += 12; c += 12;
    }
}

// FUNCTION: SpinTires.exe 0x00be78b0 ?ClearRecords_78b0@exe_bl@@YAXXZ size=59
void ClearRecords_78b0() {
    Record30* rec = (Record30*)0x00cc87b0;
    float* a = rec->m_a;
    float* b = rec->m_b;
    float* c = rec->m_c;
    for (int i = 0xbf; i >= 0; i--) {
        a[0] = 0.0f; a[1] = 0.0f; a[2] = 0.0f; a[3] = 0.0f; a[4] = 0.0f; a[5] = 0.0f;
        b[0] = 0.0f; b[1] = 0.0f;
        c[0] = 0.0f; c[1] = 0.0f; c[2] = 0.0f; c[3] = 0.0f;
        a += 12; b += 12; c += 12;
    }
}

} // namespace exe_bl

// ---------------------------------------------------------------------------
// 12-word matrix initialiser: three rows of (x, y, z, w) built from a
// 3x3 table and a shared w, written to consecutive global words.
// ---------------------------------------------------------------------------

extern "C" float g_exe_00becfa0;
extern "C" float g_exe_00bed100;
extern "C" float g_exe_00bed104;
extern "C" float g_exe_00bed108;
extern "C" float g_exe_00bed110;
extern "C" float g_exe_00bed114;
extern "C" float g_exe_00bed118;
extern "C" float g_exe_00bed120;
extern "C" float g_exe_00bed124;
extern "C" float g_exe_00bed128;
extern "C" u32 g_exe_00cc8770;
extern "C" u32 g_exe_00cc8774;
extern "C" u32 g_exe_00cc8778;
extern "C" u32 g_exe_00cc877c;
extern "C" u32 g_exe_00cc8780;
extern "C" u32 g_exe_00cc8784;
extern "C" u32 g_exe_00cc8788;
extern "C" u32 g_exe_00cc878c;
extern "C" u32 g_exe_00cc8790;
extern "C" u32 g_exe_00cc8794;
extern "C" u32 g_exe_00cc8798;
extern "C" u32 g_exe_00cc879c;

namespace exe_bl {

// FUNCTION: SpinTires.exe 0x00be77b0 ?InitMatrix_77b0@exe_bl@@YAXXZ size=245
// RELOC: 0xb DIR32 _g_exe_00becfa0
// RELOC: 0x15 DIR32 _g_exe_00bed100
// RELOC: 0x23 DIR32 _g_exe_00bed104
// RELOC: 0x28 DIR32 _g_exe_00cc8770
// RELOC: 0x36 DIR32 _g_exe_00bed108
// RELOC: 0x3c DIR32 _g_exe_00cc8774
// RELOC: 0x4e DIR32 _g_exe_00cc8778
// RELOC: 0x5c DIR32 _g_exe_00bed110
// RELOC: 0x61 DIR32 _g_exe_00cc877c
// RELOC: 0x6f DIR32 _g_exe_00bed114
// RELOC: 0x75 DIR32 _g_exe_00cc8780
// RELOC: 0x83 DIR32 _g_exe_00bed118
// RELOC: 0x89 DIR32 _g_exe_00cc8784
// RELOC: 0x96 DIR32 _g_exe_00cc8788
// RELOC: 0xa4 DIR32 _g_exe_00bed120
// RELOC: 0xaa DIR32 _g_exe_00cc878c
// RELOC: 0xb8 DIR32 _g_exe_00bed124
// RELOC: 0xbe DIR32 _g_exe_00cc8790
// RELOC: 0xcc DIR32 _g_exe_00bed128
// RELOC: 0xd1 DIR32 _g_exe_00cc8794
// RELOC: 0xdf DIR32 _g_exe_00cc8798
// RELOC: 0xed DIR32 _g_exe_00cc879c
void InitMatrix_77b0() {
    __declspec(align(16)) FloatBits12 tmp;
    float w = g_exe_00becfa0;
    tmp.m_f[0] = g_exe_00bed100;
    tmp.m_f[1] = g_exe_00bed104;
    u32* pu = tmp.m_u;
    g_exe_00cc8770 = pu[0];
    tmp.m_f[2] = g_exe_00bed108;
    g_exe_00cc8774 = pu[1];
    tmp.m_f[3] = w;
    g_exe_00cc8778 = pu[2];
    tmp.m_f[4] = g_exe_00bed110;
    g_exe_00cc877c = pu[3];
    tmp.m_f[5] = g_exe_00bed114;
    g_exe_00cc8780 = pu[4];
    tmp.m_f[6] = g_exe_00bed118;
    g_exe_00cc8784 = pu[5];
    tmp.m_f[7] = w;
    g_exe_00cc8788 = pu[6];
    tmp.m_f[8] = g_exe_00bed120;
    g_exe_00cc878c = pu[7];
    tmp.m_f[9] = g_exe_00bed124;
    g_exe_00cc8790 = pu[8];
    tmp.m_f[10] = g_exe_00bed128;
    g_exe_00cc8794 = pu[9];
    tmp.m_f[11] = w;
    g_exe_00cc8798 = pu[10];
    g_exe_00cc879c = pu[11];
}

} // namespace exe_bl

// ---------------------------------------------------------------------------
// Static-destruction thunks: atexit-registered teardown of global
// std::string / std::wstring objects. Each is `mov ecx, &object; jmp dtor`.
// ---------------------------------------------------------------------------

#include <string>

extern "C" std::string g_exe_00cccd9c;

// FUNCTION: SpinTires.exe 0x00be84e0 _FUN_00be84e0 size=11
// RELOC: 0x1 DIR32 _g_exe_00cccd9c
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void FUN_00be84e0() { g_exe_00cccd9c.~basic_string(); }

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
extern "C" u8 g_exe_00cceda0[];

// FUNCTION: SpinTires.exe 0x00be99e0 _FUN_00be99e0 size=12
// RELOC: 0x1 DIR32 _g_exe_00cceda0
// RELOC: 0x7 DIR32 __imp__DeleteCriticalSection@4
extern "C" void FUN_00be99e0() { DeleteCriticalSection(g_exe_00cceda0); }

// ---------------------------------------------------------------------------
// Remaining static-destruction thunks for global std::string / std::wstring.
// Shape: `mov ecx, &object; jmp [__imp_~basic_string]`.
// ---------------------------------------------------------------------------

extern "C" std::string g_exe_00ccd560;
extern "C" std::string g_exe_00ccf894;
extern "C" std::string g_exe_00ccded8;
extern "C" std::string g_exe_00ccdef4;
extern "C" std::string g_exe_00cce06c;
extern "C" std::wstring g_exe_00cce48c;
extern "C" std::wstring g_exe_00cce4a8;
extern "C" std::wstring g_exe_00cce4c4;
extern "C" std::string g_exe_00cce574;
extern "C" std::wstring g_exe_00cce590;
extern "C" std::string g_exe_00cce6a8;
extern "C" std::string g_exe_00cce5ec;
extern "C" std::string g_exe_00cceea8;
extern "C" std::wstring g_exe_00cceed0;
extern "C" std::wstring g_exe_00cceeec;
extern "C" std::wstring g_exe_00ccef08;
extern "C" std::wstring g_exe_00ccef24;

// FUNCTION: SpinTires.exe 0x00be8530 _FUN_00be8530 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccd560
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void FUN_00be8530() { g_exe_00ccd560.~basic_string(); }

// FUNCTION: SpinTires.exe 0x00be8860 _FUN_00be8860 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccf894
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void FUN_00be8860() { g_exe_00ccf894.~basic_string(); }

// FUNCTION: SpinTires.exe 0x00be8bd0 _FUN_00be8bd0 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccded8
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void FUN_00be8bd0() { g_exe_00ccded8.~basic_string(); }

// FUNCTION: SpinTires.exe 0x00be8be0 _FUN_00be8be0 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccdef4
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void FUN_00be8be0() { g_exe_00ccdef4.~basic_string(); }

// FUNCTION: SpinTires.exe 0x00be8d90 _FUN_00be8d90 size=11
// RELOC: 0x1 DIR32 _g_exe_00cce06c
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void FUN_00be8d90() { g_exe_00cce06c.~basic_string(); }

// FUNCTION: SpinTires.exe 0x00be9140 _FUN_00be9140 size=11
// RELOC: 0x1 DIR32 _g_exe_00cce48c
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
extern "C" void FUN_00be9140() { g_exe_00cce48c.~basic_string(); }

// FUNCTION: SpinTires.exe 0x00be9150 _FUN_00be9150 size=11
// RELOC: 0x1 DIR32 _g_exe_00cce4a8
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
extern "C" void FUN_00be9150() { g_exe_00cce4a8.~basic_string(); }

// FUNCTION: SpinTires.exe 0x00be9160 _FUN_00be9160 size=11
// RELOC: 0x1 DIR32 _g_exe_00cce4c4
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
extern "C" void FUN_00be9160() { g_exe_00cce4c4.~basic_string(); }

// FUNCTION: SpinTires.exe 0x00be9240 _FUN_00be9240 size=11
// RELOC: 0x1 DIR32 _g_exe_00cce574
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void FUN_00be9240() { g_exe_00cce574.~basic_string(); }

// FUNCTION: SpinTires.exe 0x00be9250 _FUN_00be9250 size=11
// RELOC: 0x1 DIR32 _g_exe_00cce590
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
extern "C" void FUN_00be9250() { g_exe_00cce590.~basic_string(); }

// FUNCTION: SpinTires.exe 0x00be9380 _FUN_00be9380 size=11
// RELOC: 0x1 DIR32 _g_exe_00cce6a8
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void FUN_00be9380() { g_exe_00cce6a8.~basic_string(); }

// FUNCTION: SpinTires.exe 0x00be93d0 _FUN_00be93d0 size=11
// RELOC: 0x1 DIR32 _g_exe_00cce5ec
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void FUN_00be93d0() { g_exe_00cce5ec.~basic_string(); }

// FUNCTION: SpinTires.exe 0x00be9e80 _FUN_00be9e80 size=11
// RELOC: 0x1 DIR32 _g_exe_00cceea8
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void FUN_00be9e80() { g_exe_00cceea8.~basic_string(); }

// FUNCTION: SpinTires.exe 0x00be9e90 _FUN_00be9e90 size=11
// RELOC: 0x1 DIR32 _g_exe_00cceed0
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
extern "C" void FUN_00be9e90() { g_exe_00cceed0.~basic_string(); }

// FUNCTION: SpinTires.exe 0x00be9ea0 _FUN_00be9ea0 size=11
// RELOC: 0x1 DIR32 _g_exe_00cceeec
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
extern "C" void FUN_00be9ea0() { g_exe_00cceeec.~basic_string(); }

// FUNCTION: SpinTires.exe 0x00be9eb0 _FUN_00be9eb0 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccef08
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
extern "C" void FUN_00be9eb0() { g_exe_00ccef08.~basic_string(); }

// FUNCTION: SpinTires.exe 0x00be9ec0 _FUN_00be9ec0 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccef24
// RELOC: 0x7 DIR32 __imp_??1?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
extern "C" void FUN_00be9ec0() { g_exe_00ccef24.~basic_string(); }

// ---------------------------------------------------------------------------
// Tiny teardown wrappers around imported / internal helpers.
// ---------------------------------------------------------------------------

extern "C" __declspec(dllimport) int __stdcall TlsFree(unsigned long);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
extern "C" void __stdcall FUN_00a94460(void*);
extern "C" void __stdcall FUN_00410fa0(void*);
extern "C" void __stdcall FUN_0048aaa0(void*);
extern "C" void __stdcall FUN_004a0430(void*);
extern "C" void __fastcall FUN_005a2170(void*);

extern "C" u8 g_exe_00ccd458[];
extern "C" u8 g_exe_00ccdf44[];
extern "C" u8 g_exe_00ccdf68[];
extern "C" u8 g_exe_00ccdf8c[];
extern "C" u8 g_exe_00ccdfb0[];
extern "C" u8 g_exe_00cce4f8[];
extern "C" u8 g_exe_00ccf6c4[];
extern "C" u8 g_exe_00cce790[];
extern "C" u8 g_exe_00cce910[];
extern "C" u8 g_exe_00cce9ac[];
extern "C" u8 g_exe_00cce9d0[];
extern "C" u8 g_exe_00ccea44[];
extern "C" u8 g_exe_00ccea68[];
extern "C" u8 g_exe_00cceab4[];
extern "C" u8 g_exe_00ccebb4[];
extern "C" u8 g_exe_00ccebd8[];
extern "C" u8 g_exe_00ccec2c[];
extern "C" u8 g_exe_00ccecd0[];
extern "C" u8 g_exe_00cced44[];
extern "C" u8 g_exe_00ccee04[];
extern "C" u8 g_exe_00ccee28[];
extern "C" u8 g_exe_00ccee4c[];
extern "C" u8 g_exe_00ccef4c[];
extern "C" u8 g_exe_00ccef7c[];
extern "C" u32 g_exe_00cba834;
extern "C" u32 g_exe_00cba83c;
extern "C" u32 g_exe_00cc02c8;
extern "C" u32 g_exe_00cc0bd8;
extern "C" u8 g_exe_00ccedc0[];
extern "C" u8 g_exe_00c9d02c[];
extern "C" u8 g_exe_00c9d030[];
extern "C" u8 g_exe_00c9d034[];
extern "C" u8 g_exe_00c9d9c4[];

// FUNCTION: SpinTires.exe 0x00be99f0 _FUN_00be99f0 size=12
// RELOC: 0x1 DIR32 _g_exe_00ccedc0
// RELOC: 0x7 DIR32 __imp__DeleteCriticalSection@4
extern "C" void FUN_00be99f0() { DeleteCriticalSection(g_exe_00ccedc0); }

// FUNCTION: SpinTires.exe 0x00bea000 _FUN_00bea000 size=13
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x8 DIR32 __imp__TlsFree@4
extern "C" void FUN_00bea000() { TlsFree(g_exe_00cba834); }

// FUNCTION: SpinTires.exe 0x00bea010 _FUN_00bea010 size=13
// RELOC: 0x1 DIR32 _g_exe_00cba83c
// RELOC: 0x8 DIR32 __imp__TlsFree@4
extern "C" void FUN_00bea010() { TlsFree(g_exe_00cba83c); }

// FUNCTION: SpinTires.exe 0x00bea050 _FUN_00bea050 size=13
// RELOC: 0x1 DIR32 _g_exe_00cc02c8
// RELOC: 0x8 DIR32 __imp__TlsFree@4
extern "C" void FUN_00bea050() { TlsFree(g_exe_00cc02c8); }

// FUNCTION: SpinTires.exe 0x00bea070 _FUN_00bea070 size=13
// RELOC: 0x1 DIR32 _g_exe_00cc0bd8
// RELOC: 0x8 DIR32 __imp__TlsFree@4
extern "C" void FUN_00bea070() { TlsFree(g_exe_00cc0bd8); }

// FUNCTION: SpinTires.exe 0x00be83e0 _FUN_00be83e0 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccd458
extern "C" void FUN_00be83e0() { FUN_00410fa0(g_exe_00ccd458); }

// FUNCTION: SpinTires.exe 0x00be91b0 _FUN_00be91b0 size=11
// RELOC: 0x1 DIR32 _g_exe_00cce4f8
extern "C" void FUN_00be91b0() { FUN_0048aaa0(g_exe_00cce4f8); }

// FUNCTION: SpinTires.exe 0x00be9330 _FUN_00be9330 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccf6c4
extern "C" void FUN_00be9330() { FUN_004a0430(g_exe_00ccf6c4); }

// FUNCTION: SpinTires.exe 0x00be8c30 _FUN_00be8c30 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccdf44
extern "C" void FUN_00be8c30() { FUN_00a94460(g_exe_00ccdf44); }

// FUNCTION: SpinTires.exe 0x00be8c40 _FUN_00be8c40 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccdf68
extern "C" void FUN_00be8c40() { FUN_00a94460(g_exe_00ccdf68); }

// FUNCTION: SpinTires.exe 0x00be8c50 _FUN_00be8c50 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccdf8c
extern "C" void FUN_00be8c50() { FUN_00a94460(g_exe_00ccdf8c); }

// FUNCTION: SpinTires.exe 0x00be8c60 _FUN_00be8c60 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccdfb0
extern "C" void FUN_00be8c60() { FUN_00a94460(g_exe_00ccdfb0); }

// FUNCTION: SpinTires.exe 0x00be95b0 _FUN_00be95b0 size=11
// RELOC: 0x1 DIR32 _g_exe_00cce790
extern "C" void FUN_00be95b0() { FUN_00a94460(g_exe_00cce790); }

// FUNCTION: SpinTires.exe 0x00be96b0 _FUN_00be96b0 size=11
// RELOC: 0x1 DIR32 _g_exe_00cce910
extern "C" void FUN_00be96b0() { FUN_00a94460(g_exe_00cce910); }

// FUNCTION: SpinTires.exe 0x00be9710 _FUN_00be9710 size=11
// RELOC: 0x1 DIR32 _g_exe_00cce9ac
extern "C" void FUN_00be9710() { FUN_00a94460(g_exe_00cce9ac); }

// FUNCTION: SpinTires.exe 0x00be9720 _FUN_00be9720 size=11
// RELOC: 0x1 DIR32 _g_exe_00cce9d0
extern "C" void FUN_00be9720() { FUN_00a94460(g_exe_00cce9d0); }

// FUNCTION: SpinTires.exe 0x00be97b0 _FUN_00be97b0 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccea44
extern "C" void FUN_00be97b0() { FUN_00a94460(g_exe_00ccea44); }

// FUNCTION: SpinTires.exe 0x00be97c0 _FUN_00be97c0 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccea68
extern "C" void FUN_00be97c0() { FUN_00a94460(g_exe_00ccea68); }

// FUNCTION: SpinTires.exe 0x00be97d0 _FUN_00be97d0 size=11
// RELOC: 0x1 DIR32 _g_exe_00cceab4
extern "C" void FUN_00be97d0() { FUN_00a94460(g_exe_00cceab4); }

// FUNCTION: SpinTires.exe 0x00be9850 _FUN_00be9850 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccebb4
extern "C" void FUN_00be9850() { FUN_00a94460(g_exe_00ccebb4); }

// FUNCTION: SpinTires.exe 0x00be9860 _FUN_00be9860 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccebd8
extern "C" void FUN_00be9860() { FUN_00a94460(g_exe_00ccebd8); }

// FUNCTION: SpinTires.exe 0x00be9870 _FUN_00be9870 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccec2c
extern "C" void FUN_00be9870() { FUN_00a94460(g_exe_00ccec2c); }

// FUNCTION: SpinTires.exe 0x00be9960 _FUN_00be9960 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccecd0
extern "C" void FUN_00be9960() { FUN_00a94460(g_exe_00ccecd0); }

// FUNCTION: SpinTires.exe 0x00be99d0 _FUN_00be99d0 size=11
// RELOC: 0x1 DIR32 _g_exe_00cced44
extern "C" void FUN_00be99d0() { FUN_00a94460(g_exe_00cced44); }

// FUNCTION: SpinTires.exe 0x00be9d90 _FUN_00be9d90 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccee04
extern "C" void FUN_00be9d90() { FUN_00a94460(g_exe_00ccee04); }

// FUNCTION: SpinTires.exe 0x00be9da0 _FUN_00be9da0 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccee28
extern "C" void FUN_00be9da0() { FUN_00a94460(g_exe_00ccee28); }

// FUNCTION: SpinTires.exe 0x00be9db0 _FUN_00be9db0 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccee4c
extern "C" void FUN_00be9db0() { FUN_00a94460(g_exe_00ccee4c); }

// FUNCTION: SpinTires.exe 0x00be9f00 _FUN_00be9f00 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccef4c
extern "C" void FUN_00be9f00() { FUN_00a94460(g_exe_00ccef4c); }

// FUNCTION: SpinTires.exe 0x00be9f40 _FUN_00be9f40 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccef7c
extern "C" void FUN_00be9f40() { FUN_00a94460(g_exe_00ccef7c); }

// RELOC: 0x6 REL32 @FUN_005a2170@4
// FUNCTION: SpinTires.exe 0x00bea020 _FUN_00bea020 size=10
// RELOC: 0x1 DIR32 _g_exe_00c9d02c
extern "C" void FUN_00bea020() { FUN_005a2170(g_exe_00c9d02c); }

// RELOC: 0x6 REL32 @FUN_005a2170@4
// FUNCTION: SpinTires.exe 0x00bea030 _FUN_00bea030 size=10
// RELOC: 0x1 DIR32 _g_exe_00c9d030
extern "C" void FUN_00bea030() { FUN_005a2170(g_exe_00c9d030); }

// RELOC: 0x6 REL32 @FUN_005a2170@4
// FUNCTION: SpinTires.exe 0x00bea040 _FUN_00bea040 size=10
// RELOC: 0x1 DIR32 _g_exe_00c9d034
extern "C" void FUN_00bea040() { FUN_005a2170(g_exe_00c9d034); }

// RELOC: 0x6 REL32 @FUN_005a2170@4
// FUNCTION: SpinTires.exe 0x00bea060 _FUN_00bea060 size=10
// RELOC: 0x1 DIR32 _g_exe_00c9d9c4
extern "C" void FUN_00bea060() { FUN_005a2170(g_exe_00c9d9c4); }

// ---------------------------------------------------------------------------
// Two-pointer teardown: delete the first pointer if set, zero three words,
// then delete the last pointer unconditionally.
// ---------------------------------------------------------------------------

extern "C" void* g_exe_00ccd41c;
extern "C" void* g_exe_00ccd420;
extern "C" void* g_exe_00ccd424;
extern "C" void* g_exe_00ccd410;

// FUNCTION: SpinTires.exe 0x00be8320 _FUN_00be8320 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd41c
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd410
// RELOC: 0x1a DIR32 _g_exe_00ccd41c
// RELOC: 0x24 DIR32 _g_exe_00ccd420
// RELOC: 0x2e DIR32 _g_exe_00ccd424
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8320() {
    if (g_exe_00ccd41c != 0) {
        operator delete(g_exe_00ccd41c);
    }
    g_exe_00ccd41c = 0;
    g_exe_00ccd420 = 0;
    g_exe_00ccd424 = 0;
    operator delete(g_exe_00ccd410);
}

extern "C" void* g_exe_00ccd434;
extern "C" void* g_exe_00ccd438;
extern "C" void* g_exe_00ccd43c;
extern "C" void* g_exe_00ccd428;
extern "C" void* g_exe_00ccd44c;
extern "C" void* g_exe_00ccd450;
extern "C" void* g_exe_00ccd454;
extern "C" void* g_exe_00ccd440;
extern "C" void* g_exe_00ccd514;
extern "C" void* g_exe_00ccd518;
extern "C" void* g_exe_00ccd51c;
extern "C" void* g_exe_00ccd508;
extern "C" void* g_exe_00ccd5a0;
extern "C" void* g_exe_00ccd5a4;
extern "C" void* g_exe_00ccd5a8;
extern "C" void* g_exe_00ccd594;
extern "C" void* g_exe_00ccd5b8;
extern "C" void* g_exe_00ccd5bc;
extern "C" void* g_exe_00ccd5c0;
extern "C" void* g_exe_00ccd5ac;
extern "C" void* g_exe_00ccd5d0;
extern "C" void* g_exe_00ccd5d4;
extern "C" void* g_exe_00ccd5d8;
extern "C" void* g_exe_00ccd5c4;
extern "C" void* g_exe_00ccd648;
extern "C" void* g_exe_00ccd64c;
extern "C" void* g_exe_00ccd650;
extern "C" void* g_exe_00ccd63c;
extern "C" void* g_exe_00ccd660;
extern "C" void* g_exe_00ccd664;
extern "C" void* g_exe_00ccd668;
extern "C" void* g_exe_00ccd654;
extern "C" void* g_exe_00ccd678;
extern "C" void* g_exe_00ccd67c;
extern "C" void* g_exe_00ccd680;
extern "C" void* g_exe_00ccd66c;
extern "C" void* g_exe_00ccd690;
extern "C" void* g_exe_00ccd694;
extern "C" void* g_exe_00ccd698;
extern "C" void* g_exe_00ccd684;
extern "C" void* g_exe_00ccd6a8;
extern "C" void* g_exe_00ccd6ac;
extern "C" void* g_exe_00ccd6b0;
extern "C" void* g_exe_00ccd69c;
extern "C" void* g_exe_00ccdd88;
extern "C" void* g_exe_00ccdd8c;
extern "C" void* g_exe_00ccdd90;
extern "C" void* g_exe_00ccdd7c;
extern "C" void* g_exe_00ccdda0;
extern "C" void* g_exe_00ccdda4;
extern "C" void* g_exe_00ccdda8;
extern "C" void* g_exe_00ccdd94;
extern "C" void* g_exe_00ccddb8;
extern "C" void* g_exe_00ccddbc;
extern "C" void* g_exe_00ccddc0;
extern "C" void* g_exe_00ccddac;
extern "C" void* g_exe_00ccddd0;
extern "C" void* g_exe_00ccddd4;
extern "C" void* g_exe_00ccddd8;
extern "C" void* g_exe_00ccddc4;
extern "C" void* g_exe_00ccdde8;
extern "C" void* g_exe_00ccddec;
extern "C" void* g_exe_00ccddf0;
extern "C" void* g_exe_00ccdddc;
extern "C" void* g_exe_00ccde00;
extern "C" void* g_exe_00ccde04;
extern "C" void* g_exe_00ccde08;
extern "C" void* g_exe_00ccddf4;
extern "C" void* g_exe_00ccde50;
extern "C" void* g_exe_00ccde54;
extern "C" void* g_exe_00ccde58;
extern "C" void* g_exe_00ccde44;
extern "C" void* g_exe_00ccde68;
extern "C" void* g_exe_00ccde6c;
extern "C" void* g_exe_00ccde70;
extern "C" void* g_exe_00ccde5c;
extern "C" void* g_exe_00ccde80;
extern "C" void* g_exe_00ccde84;
extern "C" void* g_exe_00ccde88;
extern "C" void* g_exe_00ccde74;
extern "C" void* g_exe_00ccf50c;
extern "C" void* g_exe_00ccf510;
extern "C" void* g_exe_00ccf514;
extern "C" void* g_exe_00ccf500;
extern "C" void* g_exe_00ccf094;
extern "C" void* g_exe_00ccf098;
extern "C" void* g_exe_00ccf09c;
extern "C" void* g_exe_00ccf088;
extern "C" void* g_exe_00cce014;
extern "C" void* g_exe_00cce018;
extern "C" void* g_exe_00cce01c;
extern "C" void* g_exe_00cce008;
extern "C" void* g_exe_00cce02c;
extern "C" void* g_exe_00cce030;
extern "C" void* g_exe_00cce034;
extern "C" void* g_exe_00cce020;
extern "C" void* g_exe_00cce2b0;
extern "C" void* g_exe_00cce2b4;
extern "C" void* g_exe_00cce2b8;
extern "C" void* g_exe_00cce2a4;
extern "C" void* g_exe_00cce2e8;
extern "C" void* g_exe_00cce2ec;
extern "C" void* g_exe_00cce2f0;
extern "C" void* g_exe_00cce2dc;
extern "C" void* g_exe_00cce3e4;
extern "C" void* g_exe_00cce3e8;
extern "C" void* g_exe_00cce3ec;
extern "C" void* g_exe_00cce3d8;
extern "C" void* g_exe_00ccf4f0;
extern "C" void* g_exe_00ccf4f4;
extern "C" void* g_exe_00ccf4f8;
extern "C" void* g_exe_00ccf4e4;
extern "C" void* g_exe_00cce5e0;
extern "C" void* g_exe_00cce5e4;
extern "C" void* g_exe_00cce5e8;
extern "C" void* g_exe_00cce5d4;
extern "C" void* g_exe_00cce650;
extern "C" void* g_exe_00cce654;
extern "C" void* g_exe_00cce658;
extern "C" void* g_exe_00cce644;
extern "C" void* g_exe_00cce69c;
extern "C" void* g_exe_00cce6a0;
extern "C" void* g_exe_00cce6a4;
extern "C" void* g_exe_00cce690;
extern "C" void* g_exe_00cce684;
extern "C" void* g_exe_00cce688;
extern "C" void* g_exe_00cce68c;
extern "C" void* g_exe_00cce678;
extern "C" void* g_exe_00cce638;
extern "C" void* g_exe_00cce63c;
extern "C" void* g_exe_00cce640;
extern "C" void* g_exe_00cce62c;
extern "C" void* g_exe_00ccf468;
extern "C" void* g_exe_00ccf46c;
extern "C" void* g_exe_00ccf470;
extern "C" void* g_exe_00ccf45c;
extern "C" void* g_exe_00cce76c;
extern "C" void* g_exe_00cce770;
extern "C" void* g_exe_00cce774;
extern "C" void* g_exe_00cce760;
extern "C" void* g_exe_00cce800;
extern "C" void* g_exe_00cce804;
extern "C" void* g_exe_00cce808;
extern "C" void* g_exe_00cce7f4;
extern "C" void* g_exe_00cce784;
extern "C" void* g_exe_00cce788;
extern "C" void* g_exe_00cce78c;
extern "C" void* g_exe_00cce778;
extern "C" void* g_exe_00cce7cc;
extern "C" void* g_exe_00cce7d0;
extern "C" void* g_exe_00cce7d4;
extern "C" void* g_exe_00cce7c0;
extern "C" void* g_exe_00cce84c;
extern "C" void* g_exe_00cce850;
extern "C" void* g_exe_00cce854;
extern "C" void* g_exe_00cce840;
extern "C" void* g_exe_00cce864;
extern "C" void* g_exe_00cce868;
extern "C" void* g_exe_00cce86c;
extern "C" void* g_exe_00cce858;
extern "C" void* g_exe_00ccf8d4;
extern "C" void* g_exe_00ccf8d8;
extern "C" void* g_exe_00ccf8dc;
extern "C" void* g_exe_00ccf8c8;
extern "C" void* g_exe_00ccf8bc;
extern "C" void* g_exe_00ccf8c0;
extern "C" void* g_exe_00ccf8c4;
extern "C" void* g_exe_00ccf8b0;
extern "C" void* g_exe_00cceb80;
extern "C" void* g_exe_00cceb84;
extern "C" void* g_exe_00cceb88;
extern "C" void* g_exe_00cceb74;
extern "C" void* g_exe_00ccec84;
extern "C" void* g_exe_00ccec88;
extern "C" void* g_exe_00ccec8c;
extern "C" void* g_exe_00ccec78;
extern "C" void* g_exe_00ccec9c;
extern "C" void* g_exe_00cceca0;
extern "C" void* g_exe_00cceca4;
extern "C" void* g_exe_00ccec90;
extern "C" void* g_exe_00ccf400;
extern "C" void* g_exe_00ccf404;
extern "C" void* g_exe_00ccf408;
extern "C" void* g_exe_00ccf3f4;
extern "C" void* g_exe_00ccf2c0;
extern "C" void* g_exe_00ccf2c4;
extern "C" void* g_exe_00ccf2c8;
extern "C" void* g_exe_00ccf2b4;
extern "C" void* g_exe_00cced74;
extern "C" void* g_exe_00cced78;
extern "C" void* g_exe_00cced7c;
extern "C" void* g_exe_00cced68;
extern "C" void* g_exe_00ccede8;
extern "C" void* g_exe_00ccedec;
extern "C" void* g_exe_00ccedf0;
extern "C" void* g_exe_00cceddc;
extern "C" void* g_exe_00ccf448;
extern "C" void* g_exe_00ccf44c;
extern "C" void* g_exe_00ccf450;
extern "C" void* g_exe_00ccf43c;
extern "C" void* g_exe_00ccf4a0;
extern "C" void* g_exe_00ccf4a4;
extern "C" void* g_exe_00ccf4a8;
extern "C" void* g_exe_00ccf494;
extern "C" void* g_exe_00ccf4b8;
extern "C" void* g_exe_00ccf4bc;
extern "C" void* g_exe_00ccf4c0;
extern "C" void* g_exe_00ccf4ac;
extern "C" void* g_exe_00ccf4d0;
extern "C" void* g_exe_00ccf4d4;
extern "C" void* g_exe_00ccf4d8;
extern "C" void* g_exe_00ccf4c4;
extern "C" void* g_exe_00ccf52c;
extern "C" void* g_exe_00ccf530;
extern "C" void* g_exe_00ccf534;
extern "C" void* g_exe_00ccf520;
extern "C" void* g_exe_00ccf544;
extern "C" void* g_exe_00ccf548;
extern "C" void* g_exe_00ccf54c;
extern "C" void* g_exe_00ccf538;
extern "C" void* g_exe_00ccf55c;
extern "C" void* g_exe_00ccf560;
extern "C" void* g_exe_00ccf564;
extern "C" void* g_exe_00ccf550;
extern "C" void* g_exe_00ccf2a8;
extern "C" void* g_exe_00ccf2ac;
extern "C" void* g_exe_00ccf2b0;
extern "C" void* g_exe_00ccf29c;
extern "C" void* g_exe_00ccee84;
extern "C" void* g_exe_00ccee88;
extern "C" void* g_exe_00ccee8c;
extern "C" void* g_exe_00ccee78;
extern "C" void* g_exe_00ccee9c;
extern "C" void* g_exe_00cceea0;
extern "C" void* g_exe_00cceea4;
extern "C" void* g_exe_00ccee90;

// FUNCTION: SpinTires.exe 0x00be8360 _FUN_00be8360 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd434
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd428
// RELOC: 0x1a DIR32 _g_exe_00ccd434
// RELOC: 0x24 DIR32 _g_exe_00ccd438
// RELOC: 0x2e DIR32 _g_exe_00ccd43c
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8360() {
    if (g_exe_00ccd434 != 0) {
        operator delete(g_exe_00ccd434);
    }
    g_exe_00ccd434 = 0;
    g_exe_00ccd438 = 0;
    g_exe_00ccd43c = 0;
    operator delete(g_exe_00ccd428);
}

// FUNCTION: SpinTires.exe 0x00be83a0 _FUN_00be83a0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd44c
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd440
// RELOC: 0x1a DIR32 _g_exe_00ccd44c
// RELOC: 0x24 DIR32 _g_exe_00ccd450
// RELOC: 0x2e DIR32 _g_exe_00ccd454
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be83a0() {
    if (g_exe_00ccd44c != 0) {
        operator delete(g_exe_00ccd44c);
    }
    g_exe_00ccd44c = 0;
    g_exe_00ccd450 = 0;
    g_exe_00ccd454 = 0;
    operator delete(g_exe_00ccd440);
}

// FUNCTION: SpinTires.exe 0x00be84f0 _FUN_00be84f0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd514
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd508
// RELOC: 0x1a DIR32 _g_exe_00ccd514
// RELOC: 0x24 DIR32 _g_exe_00ccd518
// RELOC: 0x2e DIR32 _g_exe_00ccd51c
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be84f0() {
    if (g_exe_00ccd514 != 0) {
        operator delete(g_exe_00ccd514);
    }
    g_exe_00ccd514 = 0;
    g_exe_00ccd518 = 0;
    g_exe_00ccd51c = 0;
    operator delete(g_exe_00ccd508);
}

// FUNCTION: SpinTires.exe 0x00be8540 _FUN_00be8540 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd5a0
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd594
// RELOC: 0x1a DIR32 _g_exe_00ccd5a0
// RELOC: 0x24 DIR32 _g_exe_00ccd5a4
// RELOC: 0x2e DIR32 _g_exe_00ccd5a8
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8540() {
    if (g_exe_00ccd5a0 != 0) {
        operator delete(g_exe_00ccd5a0);
    }
    g_exe_00ccd5a0 = 0;
    g_exe_00ccd5a4 = 0;
    g_exe_00ccd5a8 = 0;
    operator delete(g_exe_00ccd594);
}

// FUNCTION: SpinTires.exe 0x00be8580 _FUN_00be8580 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd5b8
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd5ac
// RELOC: 0x1a DIR32 _g_exe_00ccd5b8
// RELOC: 0x24 DIR32 _g_exe_00ccd5bc
// RELOC: 0x2e DIR32 _g_exe_00ccd5c0
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8580() {
    if (g_exe_00ccd5b8 != 0) {
        operator delete(g_exe_00ccd5b8);
    }
    g_exe_00ccd5b8 = 0;
    g_exe_00ccd5bc = 0;
    g_exe_00ccd5c0 = 0;
    operator delete(g_exe_00ccd5ac);
}

// FUNCTION: SpinTires.exe 0x00be85c0 _FUN_00be85c0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd5d0
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd5c4
// RELOC: 0x1a DIR32 _g_exe_00ccd5d0
// RELOC: 0x24 DIR32 _g_exe_00ccd5d4
// RELOC: 0x2e DIR32 _g_exe_00ccd5d8
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be85c0() {
    if (g_exe_00ccd5d0 != 0) {
        operator delete(g_exe_00ccd5d0);
    }
    g_exe_00ccd5d0 = 0;
    g_exe_00ccd5d4 = 0;
    g_exe_00ccd5d8 = 0;
    operator delete(g_exe_00ccd5c4);
}

// FUNCTION: SpinTires.exe 0x00be8700 _FUN_00be8700 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd648
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd63c
// RELOC: 0x1a DIR32 _g_exe_00ccd648
// RELOC: 0x24 DIR32 _g_exe_00ccd64c
// RELOC: 0x2e DIR32 _g_exe_00ccd650
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8700() {
    if (g_exe_00ccd648 != 0) {
        operator delete(g_exe_00ccd648);
    }
    g_exe_00ccd648 = 0;
    g_exe_00ccd64c = 0;
    g_exe_00ccd650 = 0;
    operator delete(g_exe_00ccd63c);
}

// FUNCTION: SpinTires.exe 0x00be8740 _FUN_00be8740 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd660
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd654
// RELOC: 0x1a DIR32 _g_exe_00ccd660
// RELOC: 0x24 DIR32 _g_exe_00ccd664
// RELOC: 0x2e DIR32 _g_exe_00ccd668
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8740() {
    if (g_exe_00ccd660 != 0) {
        operator delete(g_exe_00ccd660);
    }
    g_exe_00ccd660 = 0;
    g_exe_00ccd664 = 0;
    g_exe_00ccd668 = 0;
    operator delete(g_exe_00ccd654);
}

// FUNCTION: SpinTires.exe 0x00be8780 _FUN_00be8780 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd678
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd66c
// RELOC: 0x1a DIR32 _g_exe_00ccd678
// RELOC: 0x24 DIR32 _g_exe_00ccd67c
// RELOC: 0x2e DIR32 _g_exe_00ccd680
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8780() {
    if (g_exe_00ccd678 != 0) {
        operator delete(g_exe_00ccd678);
    }
    g_exe_00ccd678 = 0;
    g_exe_00ccd67c = 0;
    g_exe_00ccd680 = 0;
    operator delete(g_exe_00ccd66c);
}

// FUNCTION: SpinTires.exe 0x00be87c0 _FUN_00be87c0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd690
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd684
// RELOC: 0x1a DIR32 _g_exe_00ccd690
// RELOC: 0x24 DIR32 _g_exe_00ccd694
// RELOC: 0x2e DIR32 _g_exe_00ccd698
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be87c0() {
    if (g_exe_00ccd690 != 0) {
        operator delete(g_exe_00ccd690);
    }
    g_exe_00ccd690 = 0;
    g_exe_00ccd694 = 0;
    g_exe_00ccd698 = 0;
    operator delete(g_exe_00ccd684);
}

// FUNCTION: SpinTires.exe 0x00be8800 _FUN_00be8800 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd6a8
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd69c
// RELOC: 0x1a DIR32 _g_exe_00ccd6a8
// RELOC: 0x24 DIR32 _g_exe_00ccd6ac
// RELOC: 0x2e DIR32 _g_exe_00ccd6b0
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8800() {
    if (g_exe_00ccd6a8 != 0) {
        operator delete(g_exe_00ccd6a8);
    }
    g_exe_00ccd6a8 = 0;
    g_exe_00ccd6ac = 0;
    g_exe_00ccd6b0 = 0;
    operator delete(g_exe_00ccd69c);
}

// FUNCTION: SpinTires.exe 0x00be8870 _FUN_00be8870 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccdd88
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccdd7c
// RELOC: 0x1a DIR32 _g_exe_00ccdd88
// RELOC: 0x24 DIR32 _g_exe_00ccdd8c
// RELOC: 0x2e DIR32 _g_exe_00ccdd90
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8870() {
    if (g_exe_00ccdd88 != 0) {
        operator delete(g_exe_00ccdd88);
    }
    g_exe_00ccdd88 = 0;
    g_exe_00ccdd8c = 0;
    g_exe_00ccdd90 = 0;
    operator delete(g_exe_00ccdd7c);
}

// FUNCTION: SpinTires.exe 0x00be88b0 _FUN_00be88b0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccdda0
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccdd94
// RELOC: 0x1a DIR32 _g_exe_00ccdda0
// RELOC: 0x24 DIR32 _g_exe_00ccdda4
// RELOC: 0x2e DIR32 _g_exe_00ccdda8
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be88b0() {
    if (g_exe_00ccdda0 != 0) {
        operator delete(g_exe_00ccdda0);
    }
    g_exe_00ccdda0 = 0;
    g_exe_00ccdda4 = 0;
    g_exe_00ccdda8 = 0;
    operator delete(g_exe_00ccdd94);
}

// FUNCTION: SpinTires.exe 0x00be88f0 _FUN_00be88f0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccddb8
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccddac
// RELOC: 0x1a DIR32 _g_exe_00ccddb8
// RELOC: 0x24 DIR32 _g_exe_00ccddbc
// RELOC: 0x2e DIR32 _g_exe_00ccddc0
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be88f0() {
    if (g_exe_00ccddb8 != 0) {
        operator delete(g_exe_00ccddb8);
    }
    g_exe_00ccddb8 = 0;
    g_exe_00ccddbc = 0;
    g_exe_00ccddc0 = 0;
    operator delete(g_exe_00ccddac);
}

// FUNCTION: SpinTires.exe 0x00be8930 _FUN_00be8930 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccddd0
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccddc4
// RELOC: 0x1a DIR32 _g_exe_00ccddd0
// RELOC: 0x24 DIR32 _g_exe_00ccddd4
// RELOC: 0x2e DIR32 _g_exe_00ccddd8
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8930() {
    if (g_exe_00ccddd0 != 0) {
        operator delete(g_exe_00ccddd0);
    }
    g_exe_00ccddd0 = 0;
    g_exe_00ccddd4 = 0;
    g_exe_00ccddd8 = 0;
    operator delete(g_exe_00ccddc4);
}

// FUNCTION: SpinTires.exe 0x00be8970 _FUN_00be8970 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccdde8
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccdddc
// RELOC: 0x1a DIR32 _g_exe_00ccdde8
// RELOC: 0x24 DIR32 _g_exe_00ccddec
// RELOC: 0x2e DIR32 _g_exe_00ccddf0
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8970() {
    if (g_exe_00ccdde8 != 0) {
        operator delete(g_exe_00ccdde8);
    }
    g_exe_00ccdde8 = 0;
    g_exe_00ccddec = 0;
    g_exe_00ccddf0 = 0;
    operator delete(g_exe_00ccdddc);
}

// FUNCTION: SpinTires.exe 0x00be89b0 _FUN_00be89b0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccde00
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccddf4
// RELOC: 0x1a DIR32 _g_exe_00ccde00
// RELOC: 0x24 DIR32 _g_exe_00ccde04
// RELOC: 0x2e DIR32 _g_exe_00ccde08
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be89b0() {
    if (g_exe_00ccde00 != 0) {
        operator delete(g_exe_00ccde00);
    }
    g_exe_00ccde00 = 0;
    g_exe_00ccde04 = 0;
    g_exe_00ccde08 = 0;
    operator delete(g_exe_00ccddf4);
}

// FUNCTION: SpinTires.exe 0x00be8a80 _FUN_00be8a80 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccde50
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccde44
// RELOC: 0x1a DIR32 _g_exe_00ccde50
// RELOC: 0x24 DIR32 _g_exe_00ccde54
// RELOC: 0x2e DIR32 _g_exe_00ccde58
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8a80() {
    if (g_exe_00ccde50 != 0) {
        operator delete(g_exe_00ccde50);
    }
    g_exe_00ccde50 = 0;
    g_exe_00ccde54 = 0;
    g_exe_00ccde58 = 0;
    operator delete(g_exe_00ccde44);
}

// FUNCTION: SpinTires.exe 0x00be8ac0 _FUN_00be8ac0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccde68
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccde5c
// RELOC: 0x1a DIR32 _g_exe_00ccde68
// RELOC: 0x24 DIR32 _g_exe_00ccde6c
// RELOC: 0x2e DIR32 _g_exe_00ccde70
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8ac0() {
    if (g_exe_00ccde68 != 0) {
        operator delete(g_exe_00ccde68);
    }
    g_exe_00ccde68 = 0;
    g_exe_00ccde6c = 0;
    g_exe_00ccde70 = 0;
    operator delete(g_exe_00ccde5c);
}

// FUNCTION: SpinTires.exe 0x00be8b00 _FUN_00be8b00 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccde80
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccde74
// RELOC: 0x1a DIR32 _g_exe_00ccde80
// RELOC: 0x24 DIR32 _g_exe_00ccde84
// RELOC: 0x2e DIR32 _g_exe_00ccde88
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8b00() {
    if (g_exe_00ccde80 != 0) {
        operator delete(g_exe_00ccde80);
    }
    g_exe_00ccde80 = 0;
    g_exe_00ccde84 = 0;
    g_exe_00ccde88 = 0;
    operator delete(g_exe_00ccde74);
}

// FUNCTION: SpinTires.exe 0x00be8b90 _FUN_00be8b90 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf50c
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccf500
// RELOC: 0x1a DIR32 _g_exe_00ccf50c
// RELOC: 0x24 DIR32 _g_exe_00ccf510
// RELOC: 0x2e DIR32 _g_exe_00ccf514
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8b90() {
    if (g_exe_00ccf50c != 0) {
        operator delete(g_exe_00ccf50c);
    }
    g_exe_00ccf50c = 0;
    g_exe_00ccf510 = 0;
    g_exe_00ccf514 = 0;
    operator delete(g_exe_00ccf500);
}

// FUNCTION: SpinTires.exe 0x00be8bf0 _FUN_00be8bf0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf094
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccf088
// RELOC: 0x1a DIR32 _g_exe_00ccf094
// RELOC: 0x24 DIR32 _g_exe_00ccf098
// RELOC: 0x2e DIR32 _g_exe_00ccf09c
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8bf0() {
    if (g_exe_00ccf094 != 0) {
        operator delete(g_exe_00ccf094);
    }
    g_exe_00ccf094 = 0;
    g_exe_00ccf098 = 0;
    g_exe_00ccf09c = 0;
    operator delete(g_exe_00ccf088);
}

// FUNCTION: SpinTires.exe 0x00be8c70 _FUN_00be8c70 size=61
// RELOC: 0x1 DIR32 _g_exe_00cce014
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cce008
// RELOC: 0x1a DIR32 _g_exe_00cce014
// RELOC: 0x24 DIR32 _g_exe_00cce018
// RELOC: 0x2e DIR32 _g_exe_00cce01c
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8c70() {
    if (g_exe_00cce014 != 0) {
        operator delete(g_exe_00cce014);
    }
    g_exe_00cce014 = 0;
    g_exe_00cce018 = 0;
    g_exe_00cce01c = 0;
    operator delete(g_exe_00cce008);
}

// FUNCTION: SpinTires.exe 0x00be8cb0 _FUN_00be8cb0 size=61
// RELOC: 0x1 DIR32 _g_exe_00cce02c
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cce020
// RELOC: 0x1a DIR32 _g_exe_00cce02c
// RELOC: 0x24 DIR32 _g_exe_00cce030
// RELOC: 0x2e DIR32 _g_exe_00cce034
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8cb0() {
    if (g_exe_00cce02c != 0) {
        operator delete(g_exe_00cce02c);
    }
    g_exe_00cce02c = 0;
    g_exe_00cce030 = 0;
    g_exe_00cce034 = 0;
    operator delete(g_exe_00cce020);
}

// FUNCTION: SpinTires.exe 0x00be8da0 _FUN_00be8da0 size=61
// RELOC: 0x1 DIR32 _g_exe_00cce2b0
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cce2a4
// RELOC: 0x1a DIR32 _g_exe_00cce2b0
// RELOC: 0x24 DIR32 _g_exe_00cce2b4
// RELOC: 0x2e DIR32 _g_exe_00cce2b8
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8da0() {
    if (g_exe_00cce2b0 != 0) {
        operator delete(g_exe_00cce2b0);
    }
    g_exe_00cce2b0 = 0;
    g_exe_00cce2b4 = 0;
    g_exe_00cce2b8 = 0;
    operator delete(g_exe_00cce2a4);
}

// FUNCTION: SpinTires.exe 0x00be8e20 _FUN_00be8e20 size=61
// RELOC: 0x1 DIR32 _g_exe_00cce2e8
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cce2dc
// RELOC: 0x1a DIR32 _g_exe_00cce2e8
// RELOC: 0x24 DIR32 _g_exe_00cce2ec
// RELOC: 0x2e DIR32 _g_exe_00cce2f0
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be8e20() {
    if (g_exe_00cce2e8 != 0) {
        operator delete(g_exe_00cce2e8);
    }
    g_exe_00cce2e8 = 0;
    g_exe_00cce2ec = 0;
    g_exe_00cce2f0 = 0;
    operator delete(g_exe_00cce2dc);
}

// FUNCTION: SpinTires.exe 0x00be90c0 _FUN_00be90c0 size=61
// RELOC: 0x1 DIR32 _g_exe_00cce3e4
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cce3d8
// RELOC: 0x1a DIR32 _g_exe_00cce3e4
// RELOC: 0x24 DIR32 _g_exe_00cce3e8
// RELOC: 0x2e DIR32 _g_exe_00cce3ec
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be90c0() {
    if (g_exe_00cce3e4 != 0) {
        operator delete(g_exe_00cce3e4);
    }
    g_exe_00cce3e4 = 0;
    g_exe_00cce3e8 = 0;
    g_exe_00cce3ec = 0;
    operator delete(g_exe_00cce3d8);
}

// FUNCTION: SpinTires.exe 0x00be9100 _FUN_00be9100 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf4f0
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccf4e4
// RELOC: 0x1a DIR32 _g_exe_00ccf4f0
// RELOC: 0x24 DIR32 _g_exe_00ccf4f4
// RELOC: 0x2e DIR32 _g_exe_00ccf4f8
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9100() {
    if (g_exe_00ccf4f0 != 0) {
        operator delete(g_exe_00ccf4f0);
    }
    g_exe_00ccf4f0 = 0;
    g_exe_00ccf4f4 = 0;
    g_exe_00ccf4f8 = 0;
    operator delete(g_exe_00ccf4e4);
}

// FUNCTION: SpinTires.exe 0x00be92b0 _FUN_00be92b0 size=61
// RELOC: 0x1 DIR32 _g_exe_00cce5e0
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cce5d4
// RELOC: 0x1a DIR32 _g_exe_00cce5e0
// RELOC: 0x24 DIR32 _g_exe_00cce5e4
// RELOC: 0x2e DIR32 _g_exe_00cce5e8
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be92b0() {
    if (g_exe_00cce5e0 != 0) {
        operator delete(g_exe_00cce5e0);
    }
    g_exe_00cce5e0 = 0;
    g_exe_00cce5e4 = 0;
    g_exe_00cce5e8 = 0;
    operator delete(g_exe_00cce5d4);
}

// FUNCTION: SpinTires.exe 0x00be92f0 _FUN_00be92f0 size=61
// RELOC: 0x1 DIR32 _g_exe_00cce650
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cce644
// RELOC: 0x1a DIR32 _g_exe_00cce650
// RELOC: 0x24 DIR32 _g_exe_00cce654
// RELOC: 0x2e DIR32 _g_exe_00cce658
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be92f0() {
    if (g_exe_00cce650 != 0) {
        operator delete(g_exe_00cce650);
    }
    g_exe_00cce650 = 0;
    g_exe_00cce654 = 0;
    g_exe_00cce658 = 0;
    operator delete(g_exe_00cce644);
}

// FUNCTION: SpinTires.exe 0x00be9340 _FUN_00be9340 size=61
// RELOC: 0x1 DIR32 _g_exe_00cce69c
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cce690
// RELOC: 0x1a DIR32 _g_exe_00cce69c
// RELOC: 0x24 DIR32 _g_exe_00cce6a0
// RELOC: 0x2e DIR32 _g_exe_00cce6a4
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9340() {
    if (g_exe_00cce69c != 0) {
        operator delete(g_exe_00cce69c);
    }
    g_exe_00cce69c = 0;
    g_exe_00cce6a0 = 0;
    g_exe_00cce6a4 = 0;
    operator delete(g_exe_00cce690);
}

// FUNCTION: SpinTires.exe 0x00be93e0 _FUN_00be93e0 size=61
// RELOC: 0x1 DIR32 _g_exe_00cce684
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cce678
// RELOC: 0x1a DIR32 _g_exe_00cce684
// RELOC: 0x24 DIR32 _g_exe_00cce688
// RELOC: 0x2e DIR32 _g_exe_00cce68c
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be93e0() {
    if (g_exe_00cce684 != 0) {
        operator delete(g_exe_00cce684);
    }
    g_exe_00cce684 = 0;
    g_exe_00cce688 = 0;
    g_exe_00cce68c = 0;
    operator delete(g_exe_00cce678);
}

// FUNCTION: SpinTires.exe 0x00be9420 _FUN_00be9420 size=61
// RELOC: 0x1 DIR32 _g_exe_00cce638
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cce62c
// RELOC: 0x1a DIR32 _g_exe_00cce638
// RELOC: 0x24 DIR32 _g_exe_00cce63c
// RELOC: 0x2e DIR32 _g_exe_00cce640
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9420() {
    if (g_exe_00cce638 != 0) {
        operator delete(g_exe_00cce638);
    }
    g_exe_00cce638 = 0;
    g_exe_00cce63c = 0;
    g_exe_00cce640 = 0;
    operator delete(g_exe_00cce62c);
}

// FUNCTION: SpinTires.exe 0x00be94b0 _FUN_00be94b0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf468
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccf45c
// RELOC: 0x1a DIR32 _g_exe_00ccf468
// RELOC: 0x24 DIR32 _g_exe_00ccf46c
// RELOC: 0x2e DIR32 _g_exe_00ccf470
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be94b0() {
    if (g_exe_00ccf468 != 0) {
        operator delete(g_exe_00ccf468);
    }
    g_exe_00ccf468 = 0;
    g_exe_00ccf46c = 0;
    g_exe_00ccf470 = 0;
    operator delete(g_exe_00ccf45c);
}

// FUNCTION: SpinTires.exe 0x00be94f0 _FUN_00be94f0 size=61
// RELOC: 0x1 DIR32 _g_exe_00cce76c
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cce760
// RELOC: 0x1a DIR32 _g_exe_00cce76c
// RELOC: 0x24 DIR32 _g_exe_00cce770
// RELOC: 0x2e DIR32 _g_exe_00cce774
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be94f0() {
    if (g_exe_00cce76c != 0) {
        operator delete(g_exe_00cce76c);
    }
    g_exe_00cce76c = 0;
    g_exe_00cce770 = 0;
    g_exe_00cce774 = 0;
    operator delete(g_exe_00cce760);
}

// FUNCTION: SpinTires.exe 0x00be9530 _FUN_00be9530 size=61
// RELOC: 0x1 DIR32 _g_exe_00cce800
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cce7f4
// RELOC: 0x1a DIR32 _g_exe_00cce800
// RELOC: 0x24 DIR32 _g_exe_00cce804
// RELOC: 0x2e DIR32 _g_exe_00cce808
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9530() {
    if (g_exe_00cce800 != 0) {
        operator delete(g_exe_00cce800);
    }
    g_exe_00cce800 = 0;
    g_exe_00cce804 = 0;
    g_exe_00cce808 = 0;
    operator delete(g_exe_00cce7f4);
}

// FUNCTION: SpinTires.exe 0x00be9570 _FUN_00be9570 size=61
// RELOC: 0x1 DIR32 _g_exe_00cce784
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cce778
// RELOC: 0x1a DIR32 _g_exe_00cce784
// RELOC: 0x24 DIR32 _g_exe_00cce788
// RELOC: 0x2e DIR32 _g_exe_00cce78c
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9570() {
    if (g_exe_00cce784 != 0) {
        operator delete(g_exe_00cce784);
    }
    g_exe_00cce784 = 0;
    g_exe_00cce788 = 0;
    g_exe_00cce78c = 0;
    operator delete(g_exe_00cce778);
}

// FUNCTION: SpinTires.exe 0x00be95c0 _FUN_00be95c0 size=61
// RELOC: 0x1 DIR32 _g_exe_00cce7cc
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cce7c0
// RELOC: 0x1a DIR32 _g_exe_00cce7cc
// RELOC: 0x24 DIR32 _g_exe_00cce7d0
// RELOC: 0x2e DIR32 _g_exe_00cce7d4
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be95c0() {
    if (g_exe_00cce7cc != 0) {
        operator delete(g_exe_00cce7cc);
    }
    g_exe_00cce7cc = 0;
    g_exe_00cce7d0 = 0;
    g_exe_00cce7d4 = 0;
    operator delete(g_exe_00cce7c0);
}

// FUNCTION: SpinTires.exe 0x00be9600 _FUN_00be9600 size=61
// RELOC: 0x1 DIR32 _g_exe_00cce84c
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cce840
// RELOC: 0x1a DIR32 _g_exe_00cce84c
// RELOC: 0x24 DIR32 _g_exe_00cce850
// RELOC: 0x2e DIR32 _g_exe_00cce854
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9600() {
    if (g_exe_00cce84c != 0) {
        operator delete(g_exe_00cce84c);
    }
    g_exe_00cce84c = 0;
    g_exe_00cce850 = 0;
    g_exe_00cce854 = 0;
    operator delete(g_exe_00cce840);
}

// FUNCTION: SpinTires.exe 0x00be9640 _FUN_00be9640 size=61
// RELOC: 0x1 DIR32 _g_exe_00cce864
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cce858
// RELOC: 0x1a DIR32 _g_exe_00cce864
// RELOC: 0x24 DIR32 _g_exe_00cce868
// RELOC: 0x2e DIR32 _g_exe_00cce86c
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9640() {
    if (g_exe_00cce864 != 0) {
        operator delete(g_exe_00cce864);
    }
    g_exe_00cce864 = 0;
    g_exe_00cce868 = 0;
    g_exe_00cce86c = 0;
    operator delete(g_exe_00cce858);
}

// FUNCTION: SpinTires.exe 0x00be9730 _FUN_00be9730 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf8d4
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccf8c8
// RELOC: 0x1a DIR32 _g_exe_00ccf8d4
// RELOC: 0x24 DIR32 _g_exe_00ccf8d8
// RELOC: 0x2e DIR32 _g_exe_00ccf8dc
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9730() {
    if (g_exe_00ccf8d4 != 0) {
        operator delete(g_exe_00ccf8d4);
    }
    g_exe_00ccf8d4 = 0;
    g_exe_00ccf8d8 = 0;
    g_exe_00ccf8dc = 0;
    operator delete(g_exe_00ccf8c8);
}

// FUNCTION: SpinTires.exe 0x00be9770 _FUN_00be9770 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf8bc
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccf8b0
// RELOC: 0x1a DIR32 _g_exe_00ccf8bc
// RELOC: 0x24 DIR32 _g_exe_00ccf8c0
// RELOC: 0x2e DIR32 _g_exe_00ccf8c4
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9770() {
    if (g_exe_00ccf8bc != 0) {
        operator delete(g_exe_00ccf8bc);
    }
    g_exe_00ccf8bc = 0;
    g_exe_00ccf8c0 = 0;
    g_exe_00ccf8c4 = 0;
    operator delete(g_exe_00ccf8b0);
}

// FUNCTION: SpinTires.exe 0x00be9810 _FUN_00be9810 size=61
// RELOC: 0x1 DIR32 _g_exe_00cceb80
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cceb74
// RELOC: 0x1a DIR32 _g_exe_00cceb80
// RELOC: 0x24 DIR32 _g_exe_00cceb84
// RELOC: 0x2e DIR32 _g_exe_00cceb88
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9810() {
    if (g_exe_00cceb80 != 0) {
        operator delete(g_exe_00cceb80);
    }
    g_exe_00cceb80 = 0;
    g_exe_00cceb84 = 0;
    g_exe_00cceb88 = 0;
    operator delete(g_exe_00cceb74);
}

// FUNCTION: SpinTires.exe 0x00be98b0 _FUN_00be98b0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccec84
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccec78
// RELOC: 0x1a DIR32 _g_exe_00ccec84
// RELOC: 0x24 DIR32 _g_exe_00ccec88
// RELOC: 0x2e DIR32 _g_exe_00ccec8c
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be98b0() {
    if (g_exe_00ccec84 != 0) {
        operator delete(g_exe_00ccec84);
    }
    g_exe_00ccec84 = 0;
    g_exe_00ccec88 = 0;
    g_exe_00ccec8c = 0;
    operator delete(g_exe_00ccec78);
}

// FUNCTION: SpinTires.exe 0x00be98f0 _FUN_00be98f0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccec9c
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccec90
// RELOC: 0x1a DIR32 _g_exe_00ccec9c
// RELOC: 0x24 DIR32 _g_exe_00cceca0
// RELOC: 0x2e DIR32 _g_exe_00cceca4
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be98f0() {
    if (g_exe_00ccec9c != 0) {
        operator delete(g_exe_00ccec9c);
    }
    g_exe_00ccec9c = 0;
    g_exe_00cceca0 = 0;
    g_exe_00cceca4 = 0;
    operator delete(g_exe_00ccec90);
}

// FUNCTION: SpinTires.exe 0x00be9a50 _FUN_00be9a50 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf400
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccf3f4
// RELOC: 0x1a DIR32 _g_exe_00ccf400
// RELOC: 0x24 DIR32 _g_exe_00ccf404
// RELOC: 0x2e DIR32 _g_exe_00ccf408
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9a50() {
    if (g_exe_00ccf400 != 0) {
        operator delete(g_exe_00ccf400);
    }
    g_exe_00ccf400 = 0;
    g_exe_00ccf404 = 0;
    g_exe_00ccf408 = 0;
    operator delete(g_exe_00ccf3f4);
}

// FUNCTION: SpinTires.exe 0x00be9a90 _FUN_00be9a90 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf2c0
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccf2b4
// RELOC: 0x1a DIR32 _g_exe_00ccf2c0
// RELOC: 0x24 DIR32 _g_exe_00ccf2c4
// RELOC: 0x2e DIR32 _g_exe_00ccf2c8
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9a90() {
    if (g_exe_00ccf2c0 != 0) {
        operator delete(g_exe_00ccf2c0);
    }
    g_exe_00ccf2c0 = 0;
    g_exe_00ccf2c4 = 0;
    g_exe_00ccf2c8 = 0;
    operator delete(g_exe_00ccf2b4);
}

// FUNCTION: SpinTires.exe 0x00be9ad0 _FUN_00be9ad0 size=61
// RELOC: 0x1 DIR32 _g_exe_00cced74
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cced68
// RELOC: 0x1a DIR32 _g_exe_00cced74
// RELOC: 0x24 DIR32 _g_exe_00cced78
// RELOC: 0x2e DIR32 _g_exe_00cced7c
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9ad0() {
    if (g_exe_00cced74 != 0) {
        operator delete(g_exe_00cced74);
    }
    g_exe_00cced74 = 0;
    g_exe_00cced78 = 0;
    g_exe_00cced7c = 0;
    operator delete(g_exe_00cced68);
}

// FUNCTION: SpinTires.exe 0x00be9b10 _FUN_00be9b10 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccede8
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00cceddc
// RELOC: 0x1a DIR32 _g_exe_00ccede8
// RELOC: 0x24 DIR32 _g_exe_00ccedec
// RELOC: 0x2e DIR32 _g_exe_00ccedf0
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9b10() {
    if (g_exe_00ccede8 != 0) {
        operator delete(g_exe_00ccede8);
    }
    g_exe_00ccede8 = 0;
    g_exe_00ccedec = 0;
    g_exe_00ccedf0 = 0;
    operator delete(g_exe_00cceddc);
}

// FUNCTION: SpinTires.exe 0x00be9bd0 _FUN_00be9bd0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf448
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccf43c
// RELOC: 0x1a DIR32 _g_exe_00ccf448
// RELOC: 0x24 DIR32 _g_exe_00ccf44c
// RELOC: 0x2e DIR32 _g_exe_00ccf450
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9bd0() {
    if (g_exe_00ccf448 != 0) {
        operator delete(g_exe_00ccf448);
    }
    g_exe_00ccf448 = 0;
    g_exe_00ccf44c = 0;
    g_exe_00ccf450 = 0;
    operator delete(g_exe_00ccf43c);
}

// FUNCTION: SpinTires.exe 0x00be9c10 _FUN_00be9c10 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf4a0
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccf494
// RELOC: 0x1a DIR32 _g_exe_00ccf4a0
// RELOC: 0x24 DIR32 _g_exe_00ccf4a4
// RELOC: 0x2e DIR32 _g_exe_00ccf4a8
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9c10() {
    if (g_exe_00ccf4a0 != 0) {
        operator delete(g_exe_00ccf4a0);
    }
    g_exe_00ccf4a0 = 0;
    g_exe_00ccf4a4 = 0;
    g_exe_00ccf4a8 = 0;
    operator delete(g_exe_00ccf494);
}

// FUNCTION: SpinTires.exe 0x00be9c50 _FUN_00be9c50 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf4b8
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccf4ac
// RELOC: 0x1a DIR32 _g_exe_00ccf4b8
// RELOC: 0x24 DIR32 _g_exe_00ccf4bc
// RELOC: 0x2e DIR32 _g_exe_00ccf4c0
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9c50() {
    if (g_exe_00ccf4b8 != 0) {
        operator delete(g_exe_00ccf4b8);
    }
    g_exe_00ccf4b8 = 0;
    g_exe_00ccf4bc = 0;
    g_exe_00ccf4c0 = 0;
    operator delete(g_exe_00ccf4ac);
}

// FUNCTION: SpinTires.exe 0x00be9c90 _FUN_00be9c90 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf4d0
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccf4c4
// RELOC: 0x1a DIR32 _g_exe_00ccf4d0
// RELOC: 0x24 DIR32 _g_exe_00ccf4d4
// RELOC: 0x2e DIR32 _g_exe_00ccf4d8
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9c90() {
    if (g_exe_00ccf4d0 != 0) {
        operator delete(g_exe_00ccf4d0);
    }
    g_exe_00ccf4d0 = 0;
    g_exe_00ccf4d4 = 0;
    g_exe_00ccf4d8 = 0;
    operator delete(g_exe_00ccf4c4);
}

// FUNCTION: SpinTires.exe 0x00be9cd0 _FUN_00be9cd0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf52c
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccf520
// RELOC: 0x1a DIR32 _g_exe_00ccf52c
// RELOC: 0x24 DIR32 _g_exe_00ccf530
// RELOC: 0x2e DIR32 _g_exe_00ccf534
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9cd0() {
    if (g_exe_00ccf52c != 0) {
        operator delete(g_exe_00ccf52c);
    }
    g_exe_00ccf52c = 0;
    g_exe_00ccf530 = 0;
    g_exe_00ccf534 = 0;
    operator delete(g_exe_00ccf520);
}

// FUNCTION: SpinTires.exe 0x00be9d10 _FUN_00be9d10 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf544
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccf538
// RELOC: 0x1a DIR32 _g_exe_00ccf544
// RELOC: 0x24 DIR32 _g_exe_00ccf548
// RELOC: 0x2e DIR32 _g_exe_00ccf54c
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9d10() {
    if (g_exe_00ccf544 != 0) {
        operator delete(g_exe_00ccf544);
    }
    g_exe_00ccf544 = 0;
    g_exe_00ccf548 = 0;
    g_exe_00ccf54c = 0;
    operator delete(g_exe_00ccf538);
}

// FUNCTION: SpinTires.exe 0x00be9d50 _FUN_00be9d50 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf55c
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccf550
// RELOC: 0x1a DIR32 _g_exe_00ccf55c
// RELOC: 0x24 DIR32 _g_exe_00ccf560
// RELOC: 0x2e DIR32 _g_exe_00ccf564
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9d50() {
    if (g_exe_00ccf55c != 0) {
        operator delete(g_exe_00ccf55c);
    }
    g_exe_00ccf55c = 0;
    g_exe_00ccf560 = 0;
    g_exe_00ccf564 = 0;
    operator delete(g_exe_00ccf550);
}

// FUNCTION: SpinTires.exe 0x00be9dc0 _FUN_00be9dc0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf2a8
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccf29c
// RELOC: 0x1a DIR32 _g_exe_00ccf2a8
// RELOC: 0x24 DIR32 _g_exe_00ccf2ac
// RELOC: 0x2e DIR32 _g_exe_00ccf2b0
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9dc0() {
    if (g_exe_00ccf2a8 != 0) {
        operator delete(g_exe_00ccf2a8);
    }
    g_exe_00ccf2a8 = 0;
    g_exe_00ccf2ac = 0;
    g_exe_00ccf2b0 = 0;
    operator delete(g_exe_00ccf29c);
}

// FUNCTION: SpinTires.exe 0x00be9e00 _FUN_00be9e00 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccee84
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccee78
// RELOC: 0x1a DIR32 _g_exe_00ccee84
// RELOC: 0x24 DIR32 _g_exe_00ccee88
// RELOC: 0x2e DIR32 _g_exe_00ccee8c
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9e00() {
    if (g_exe_00ccee84 != 0) {
        operator delete(g_exe_00ccee84);
    }
    g_exe_00ccee84 = 0;
    g_exe_00ccee88 = 0;
    g_exe_00ccee8c = 0;
    operator delete(g_exe_00ccee78);
}

// FUNCTION: SpinTires.exe 0x00be9e40 _FUN_00be9e40 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccee9c
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccee90
// RELOC: 0x1a DIR32 _g_exe_00ccee9c
// RELOC: 0x24 DIR32 _g_exe_00cceea0
// RELOC: 0x2e DIR32 _g_exe_00cceea4
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00be9e40() {
    if (g_exe_00ccee9c != 0) {
        operator delete(g_exe_00ccee9c);
    }
    g_exe_00ccee9c = 0;
    g_exe_00cceea0 = 0;
    g_exe_00cceea4 = 0;
    operator delete(g_exe_00ccee90);
}

// ---------------------------------------------------------------------------
// Havok type registration: 13 stack arguments, `this` in ecx.
// ---------------------------------------------------------------------------

struct Registrar {
    void reg(int, int, int, int, int, int, int, int, int, int, int, int, int);
};

extern "C" Registrar g_exe_00cc1c5c;
extern "C" u8 g_exe_00bf8258[];
extern "C" u8 g_exe_00bf72e0[];

// FUNCTION: SpinTires.exe 0x00be00c0 _FUN_00be00c0 size=43
// RELOC: 0xb DIR32 _g_exe_00bf72e0
// RELOC: 0x1c DIR32 _g_exe_00bf8258
// RELOC: 0x21 DIR32 _g_exe_00cc1c5c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be00c0() {
    g_exe_00cc1c5c.reg((int)&g_exe_00bf8258, 0, 0x10, 0, 0, 0, 0, (int)&g_exe_00bf72e0, 4, 0, 0, 0, 1);
}

extern "C" u8 g_exe_00bf5f00[];
extern "C" u8 g_exe_00cc2094[];
extern "C" u8 g_exe_00c9f9ac[];
extern "C" u8 g_exe_00bf5ef4[];
extern "C" u8 g_exe_00cc1c10[];
extern "C" u8 g_exe_00bf8270[];
extern "C" u8 g_exe_00bf7388[];
extern "C" u8 g_exe_00cc1c8c[];
extern "C" u8 g_exe_00bf82b4[];
extern "C" u8 g_exe_00bf7360[];
extern "C" u8 g_exe_00bf7478[];
extern "C" u8 g_exe_00cc1cbc[];
extern "C" u8 g_exe_00bf82d4[];
extern "C" u8 g_exe_00bf7508[];
extern "C" u8 g_exe_00cc1cec[];
extern "C" u8 g_exe_00bf82fc[];
extern "C" u8 g_exe_00bf7580[];
extern "C" u8 g_exe_00cc1d1c[];
extern "C" u8 g_exe_00bf8328[];
extern "C" u8 g_exe_00bf7598[];
extern "C" u8 g_exe_00cc1d4c[];
extern "C" u8 g_exe_00bf8354[];
extern "C" u8 g_exe_00bf75b0[];
extern "C" u8 g_exe_00cc1d7c[];
extern "C" u8 g_exe_00bf838c[];
extern "C" u8 g_exe_00cc1f2c[];
extern "C" u8 g_exe_00cc1dac[];
extern "C" u8 g_exe_00bf83c4[];
extern "C" u8 g_exe_00cc1efc[];
extern "C" u8 g_exe_00bf7610[];
extern "C" u8 g_exe_00cc1df4[];
extern "C" u8 g_exe_00bf83e4[];
extern "C" u8 g_exe_00bf7658[];
extern "C" u8 g_exe_00cc1e3c[];
extern "C" u8 g_exe_00bf8414[];
extern "C" u8 g_exe_00cc1e84[];
extern "C" u8 g_exe_00bf8444[];
extern "C" u8 g_exe_00cc1ecc[];
extern "C" u8 g_exe_00bf846c[];
extern "C" u8 g_exe_00cc0a7c[];
extern "C" u8 g_exe_00bf7374[];
extern "C" u8 g_exe_00ca0178[];
extern "C" u8 g_exe_00bf8480[];
extern "C" u8 g_exe_00bf76c0[];
extern "C" u8 g_exe_00bf8494[];
extern "C" u8 g_exe_00cc1f5c[];
extern "C" u8 g_exe_00bf84ac[];
extern "C" u8 g_exe_00cc1f8c[];
extern "C" u8 g_exe_00bf84c8[];
extern "C" u8 g_exe_00bf76f8[];
extern "C" u8 g_exe_00cc1fbc[];
extern "C" u8 g_exe_00bf84fc[];
extern "C" u8 g_exe_00bf76e4[];
extern "C" u8 g_exe_00bf7758[];
extern "C" u8 g_exe_00cc1fec[];
extern "C" u8 g_exe_00bf851c[];
extern "C" u8 g_exe_00bf77e8[];
extern "C" u8 g_exe_00cc2034[];
extern "C" u8 g_exe_00bf8540[];
extern "C" u8 g_exe_00bf7800[];
extern "C" u8 g_exe_00cc2064[];
extern "C" u8 g_exe_00bf8570[];
extern "C" u8 g_exe_00cc267c[];
extern "C" u8 g_exe_00bf7860[];
extern "C" u8 g_exe_00ca01c0[];
extern "C" u8 g_exe_00bf7874[];
extern "C" u8 g_exe_00bf8584[];
extern "C" u8 g_exe_00bf7880[];
extern "C" u8 g_exe_00cc20c4[];
extern "C" u8 g_exe_00bf85c4[];
extern "C" u8 g_exe_00cc2184[];
extern "C" u8 g_exe_00bf78b0[];
extern "C" u8 g_exe_00cc210c[];
extern "C" u8 g_exe_00bf85dc[];
extern "C" u8 g_exe_00bf7910[];
extern "C" u8 g_exe_00cc213c[];
extern "C" u8 g_exe_00bf8604[];
extern "C" u8 g_exe_00bf7960[];
extern "C" u8 g_exe_00ca01f0[];
extern "C" u8 g_exe_00bf7974[];
extern "C" u8 g_exe_00bf8614[];
extern "C" u8 g_exe_00cc23f4[];
extern "C" u8 g_exe_00bf797c[];
extern "C" u8 g_exe_00cc21b4[];
extern "C" u8 g_exe_00bf8630[];
extern "C" u8 g_exe_00bf79ac[];
extern "C" u8 g_exe_00bf79c0[];
extern "C" u8 g_exe_00cc21fc[];
extern "C" u8 g_exe_00bf8654[];
extern "C" u8 g_exe_00cc2424[];
extern "C" u8 g_exe_00bf79f0[];
extern "C" u8 g_exe_00cc2244[];
extern "C" u8 g_exe_00bf8688[];
extern "C" u8 g_exe_00bf7a08[];
extern "C" u8 g_exe_00cc228c[];
extern "C" u8 g_exe_00bf86bc[];
extern "C" u8 g_exe_00bf7a20[];
extern "C" u8 g_exe_00cc22d4[];
extern "C" u8 g_exe_00bf86fc[];
extern "C" u8 g_exe_00bf7a78[];
extern "C" u8 g_exe_00bf7aa8[];
extern "C" u8 g_exe_00bf7a8c[];
extern "C" u8 g_exe_00cc231c[];
extern "C" u8 g_exe_00bf8724[];
extern "C" u8 g_exe_00bf7b38[];
extern "C" u8 g_exe_00cc2364[];
extern "C" u8 g_exe_00bf8764[];
extern "C" u8 g_exe_00ca0208[];
extern "C" u8 g_exe_00bf7b50[];
extern "C" u8 g_exe_00cc23ac[];
extern "C" u8 g_exe_00bf878c[];
extern "C" u8 g_exe_00cc24e4[];
extern "C" u8 g_exe_00bf7b88[];
extern "C" u8 g_exe_00bf7b9c[];
extern "C" u8 g_exe_00bf879c[];
extern "C" u8 g_exe_00bf7bb4[];
extern "C" u8 g_exe_00bf87b8[];
extern "C" u8 g_exe_00bf7bf8[];
extern "C" u8 g_exe_00bf7be4[];
extern "C" u8 g_exe_00cc2454[];
extern "C" u8 g_exe_00bf87e0[];
extern "C" u8 g_exe_00bf7c70[];
extern "C" u8 g_exe_00cc249c[];
extern "C" u8 g_exe_00bf880c[];
extern "C" u8 g_exe_00bf8820[];
extern "C" u8 g_exe_00bf7ca0[];
extern "C" u8 g_exe_00cc2514[];
extern "C" u8 g_exe_00bf8838[];
extern "C" u8 g_exe_00bf7cd0[];
extern "C" u8 g_exe_00cc255c[];
extern "C" u8 g_exe_00bf8864[];
extern "C" u8 g_exe_00bf7d00[];
extern "C" u8 g_exe_00cc258c[];
extern "C" u8 g_exe_00bf888c[];
extern "C" u8 g_exe_00cc25d4[];
extern "C" u8 g_exe_00bf88a4[];
extern "C" u8 g_exe_00bf7d30[];
extern "C" u8 g_exe_00cc2604[];
extern "C" u8 g_exe_00bf88cc[];
extern "C" u8 g_exe_00cc264c[];
extern "C" u8 g_exe_00bf88e8[];
extern "C" u8 g_exe_00bf7d90[];
extern "C" u8 g_exe_00bf88f4[];
extern "C" u8 g_exe_00cc26ac[];
extern "C" u8 g_exe_00bf8908[];
extern "C" u8 g_exe_00cc26dc[];
extern "C" u8 g_exe_00bf891c[];
extern "C" u8 g_exe_00bf7dc0[];
extern "C" u8 g_exe_00cc270c[];
extern "C" u8 g_exe_00bf8950[];
extern "C" u8 g_exe_00bf7dd8[];
extern "C" u8 g_exe_00cc2754[];
extern "C" u8 g_exe_00bf8970[];
extern "C" u8 g_exe_00bf7eb8[];
extern "C" u8 g_exe_00cc279c[];
extern "C" u8 g_exe_00bf8e38[];
extern "C" u8 g_exe_00bf8b68[];
extern "C" u8 g_exe_00cc27cc[];
extern "C" u8 g_exe_00bf8e74[];
extern "C" u8 g_exe_00bf8c28[];
extern "C" u8 g_exe_00bf8cb8[];
extern "C" u8 g_exe_00cc27fc[];
extern "C" u8 g_exe_00bf8ec0[];
extern "C" u8 g_exe_00bf8cd0[];
extern "C" u8 g_exe_00cc282c[];
extern "C" u8 g_exe_00bf8fe4[];
extern "C" u8 g_exe_00bf8b38[];
extern "C" u8 g_exe_00ca0568[];
extern "C" u8 g_exe_00bf8d30[];
extern "C" u8 g_exe_00cc285c[];
extern "C" u8 g_exe_00bf9014[];
extern "C" u8 g_exe_00bf8d90[];
extern "C" u8 g_exe_00bf8b4c[];
extern "C" u8 g_exe_00cc28a4[];
extern "C" u8 g_exe_00bf90ec[];
extern "C" u8 g_exe_00bf9050[];
extern "C" u8 g_exe_00cc28ec[];
extern "C" u8 g_exe_00bf9698[];
extern "C" u8 g_exe_00ca0810[];
extern "C" u8 g_exe_00bf93ec[];
extern "C" u8 g_exe_00cc2934[];
extern "C" u8 g_exe_00bf96ec[];
extern "C" u8 g_exe_00ca08d0[];
extern "C" u8 g_exe_00bf940c[];
extern "C" u8 g_exe_00cc2964[];
extern "C" u8 g_exe_00bf973c[];
extern "C" u8 g_exe_00bf9478[];
extern "C" u8 g_exe_00cc2994[];
extern "C" u8 g_exe_00bf97b0[];
extern "C" u8 g_exe_00bf93b0[];
extern "C" u8 g_exe_00ca09d8[];
extern "C" u8 g_exe_00bf943c[];
extern "C" u8 g_exe_00cc29c4[];
extern "C" u8 g_exe_00bf97e0[];
extern "C" u8 g_exe_00bf94c0[];
extern "C" u8 g_exe_00cc2a0c[];
extern "C" u8 g_exe_00bf982c[];
extern "C" u8 g_exe_00bf9508[];
extern "C" u8 g_exe_00cc2a3c[];
extern "C" u8 g_exe_00bf9890[];
extern "C" u8 g_exe_00bf95c8[];
extern "C" u8 g_exe_00cc2a84[];
extern "C" u8 g_exe_00bf98f4[];
extern "C" u8 g_exe_00bf9610[];
extern "C" u8 g_exe_00cc2acc[];
extern "C" u8 g_exe_00bf9db0[];
extern "C" u8 g_exe_00cc2bd4[];
extern "C" u8 g_exe_00bf9a90[];
extern "C" u8 g_exe_00cc2b14[];
extern "C" u8 g_exe_00bf9e00[];
extern "C" u8 g_exe_00cc2cdc[];
extern "C" u8 g_exe_00bf9af0[];
extern "C" u8 g_exe_00cc2b5c[];
extern "C" u8 g_exe_00bf9e20[];
extern "C" u8 g_exe_00bf9b70[];
extern "C" u8 g_exe_00cc2ba4[];
extern "C" u8 g_exe_00bf9ec4[];
extern "C" u8 g_exe_00bf9b58[];
extern "C" u8 g_exe_00ca0b30[];
extern "C" u8 g_exe_00bf9bb8[];
extern "C" u8 g_exe_00bf9ee0[];
extern "C" u8 g_exe_00bf9bf0[];
extern "C" u8 g_exe_00cc2c04[];
extern "C" u8 g_exe_00bf9f28[];
extern "C" u8 g_exe_00bf9c20[];
extern "C" u8 g_exe_00cc2c4c[];
extern "C" u8 g_exe_00bf9f74[];
extern "C" u8 g_exe_00bf9c80[];
extern "C" u8 g_exe_00cc2c94[];
extern "C" u8 g_exe_00bf9fbc[];
extern "C" u8 g_exe_00bfa1f0[];
extern "C" u8 g_exe_00cc2d84[];
extern "C" u8 g_exe_00cc2d0c[];
extern "C" u8 g_exe_00bfa228[];
extern "C" u8 g_exe_00ca0d08[];
extern "C" u8 g_exe_00bfa090[];
extern "C" u8 g_exe_00cc2d54[];
extern "C" u8 g_exe_00bfa254[];
extern "C" u8 g_exe_00bfa068[];
extern "C" u8 g_exe_00ca0e70[];
extern "C" u8 g_exe_00bfa0d0[];
extern "C" u8 g_exe_00bfa274[];
extern "C" u8 g_exe_00bfa0f0[];
extern "C" u8 g_exe_00cc2dcc[];
extern "C" u8 g_exe_00bfa2c0[];
extern "C" u8 g_exe_00bfa180[];
extern "C" u8 g_exe_00cc2e14[];
extern "C" u8 g_exe_00bfa3cc[];
extern "C" u8 g_exe_00bfa2f0[];
extern "C" u8 g_exe_00bfa350[];
extern "C" u8 g_exe_00cc2e5c[];
extern "C" u8 g_exe_00bfa408[];
extern "C" u8 g_exe_00ca0f90[];
extern "C" u8 g_exe_00bfa360[];
extern "C" u8 g_exe_00cc2e8c[];
extern "C" u8 g_exe_00bfd258[];
extern "C" u8 g_exe_00bfc810[];
extern "C" u8 g_exe_00ca2170[];
extern "C" u8 g_exe_00cc495c[];
extern "C" u8 g_exe_00bfd280[];
extern "C" u8 g_exe_00bfc868[];
extern "C" u8 g_exe_00bfc8b0[];
extern "C" u8 g_exe_00cc486c[];
extern "C" u8 g_exe_00bfd2b8[];
extern "C" u8 g_exe_00bfc8c0[];
extern "C" u8 g_exe_00cc447c[];
extern "C" u8 g_exe_00bfd2ec[];
extern "C" u8 g_exe_00bfc8f0[];
extern "C" u8 g_exe_00cc489c[];
extern "C" u8 g_exe_00bfd30c[];
extern "C" u8 g_exe_00bfc908[];
extern "C" u8 g_exe_00cc47ac[];
extern "C" u8 g_exe_00bfd394[];
extern "C" u8 g_exe_00ca20f8[];
extern "C" u8 g_exe_00ca1d48[];
extern "C" u8 g_exe_00cc45cc[];
extern "C" u8 g_exe_00bfd3d0[];
extern "C" u8 g_exe_00bfc9c8[];
extern "C" u8 g_exe_00cc4a7c[];
extern "C" u8 g_exe_00bfd410[];
extern "C" u8 g_exe_00bfc9e0[];
extern "C" u8 g_exe_00cc471c[];
extern "C" u8 g_exe_00bfd45c[];
extern "C" u8 g_exe_00bfca10[];
extern "C" u8 g_exe_00cc4a4c[];
extern "C" u8 g_exe_00bfd4ac[];
extern "C" u8 g_exe_00bfca40[];
extern "C" u8 g_exe_00cc44ac[];
extern "C" u8 g_exe_00bfd4f4[];
extern "C" u8 g_exe_00bfca70[];
extern "C" u8 g_exe_00cc498c[];
extern "C" u8 g_exe_00bfd538[];
extern "C" u8 g_exe_00bfca88[];
extern "C" u8 g_exe_00cc441c[];
extern "C" u8 g_exe_00bfd568[];
extern "C" u8 g_exe_00bfcaa0[];
extern "C" u8 g_exe_00cc48cc[];
extern "C" u8 g_exe_00bfd5a0[];
extern "C" u8 g_exe_00bfcae8[];
extern "C" u8 g_exe_00cc49ec[];
extern "C" u8 g_exe_00bfd5d8[];
extern "C" u8 g_exe_00bfcb30[];
extern "C" u8 g_exe_00cc47dc[];
extern "C" u8 g_exe_00bfd608[];
extern "C" u8 g_exe_00bfcb48[];
extern "C" u8 g_exe_00cc48fc[];
extern "C" u8 g_exe_00bfd638[];
extern "C" u8 g_exe_00bfcb78[];
extern "C" u8 g_exe_00bfcbf0[];
extern "C" u8 g_exe_00cc474c[];
extern "C" u8 g_exe_00bfd670[];
extern "C" u8 g_exe_00bfcc08[];
extern "C" u8 g_exe_00bfc84c[];
extern "C" u8 g_exe_00cc45fc[];
extern "C" u8 g_exe_00bfd6c4[];
extern "C" u8 g_exe_00bfcca8[];
extern "C" u8 g_exe_00ca2038[];
extern "C" u8 g_exe_00bfccbc[];
extern "C" u8 g_exe_00cc477c[];
extern "C" u8 g_exe_00bfd6fc[];
extern "C" u8 g_exe_00bfcce8[];
extern "C" u8 g_exe_00cc44dc[];
extern "C" u8 g_exe_00bfd73c[];
extern "C" u8 g_exe_00bfcd48[];
extern "C" u8 g_exe_00cc46bc[];
extern "C" u8 g_exe_00bfd774[];
extern "C" u8 g_exe_00bfcdf0[];
extern "C" u8 g_exe_00cc492c[];
extern "C" u8 g_exe_00bfd7b4[];
extern "C" u8 g_exe_00bfce68[];
extern "C" u8 g_exe_00cc459c[];
extern "C" u8 g_exe_00bfd7f4[];
extern "C" u8 g_exe_00bfceb0[];
extern "C" u8 g_exe_00cc468c[];
extern "C" u8 g_exe_00bfd82c[];
extern "C" u8 g_exe_00bfcf40[];
extern "C" u8 g_exe_00cc462c[];
extern "C" u8 g_exe_00bfd860[];
extern "C" u8 g_exe_00bfcfa0[];
extern "C" u8 g_exe_00cc4a1c[];
extern "C" u8 g_exe_00bfd8a0[];
extern "C" u8 g_exe_00bfd018[];
extern "C" u8 g_exe_00cc465c[];
extern "C" u8 g_exe_00bfd8d8[];
extern "C" u8 g_exe_00bfd0a8[];
extern "C" u8 g_exe_00cc444c[];
extern "C" u8 g_exe_00bfd910[];
extern "C" u8 g_exe_00bfd108[];
extern "C" u8 g_exe_00cc450c[];
extern "C" u8 g_exe_00bfd960[];
extern "C" u8 g_exe_00bfd138[];
extern "C" u8 g_exe_00cc49bc[];
extern "C" u8 g_exe_00bfd9b0[];
extern "C" u8 g_exe_00bfd168[];
extern "C" u8 g_exe_00cc456c[];
extern "C" u8 g_exe_00bfda10[];
extern "C" u8 g_exe_00cc483c[];
extern "C" u8 g_exe_00bfda64[];
extern "C" u8 g_exe_00bfd198[];
extern "C" u8 g_exe_00cc480c[];
extern "C" u8 g_exe_00bfdab4[];
extern "C" u8 g_exe_00cc453c[];
extern "C" u8 g_exe_00bfdaf8[];
extern "C" u8 g_exe_00bfd1b0[];
extern "C" u8 g_exe_00cc46ec[];
extern "C" u8 g_exe_00c034a4[];
extern "C" u8 g_exe_00c00558[];
extern "C" u8 g_exe_00c005b8[];
extern "C" u8 g_exe_00c00544[];
extern "C" u8 g_exe_00cc4ab0[];
extern "C" u8 g_exe_00c034b0[];
extern "C" u8 g_exe_00c005c8[];
extern "C" u8 g_exe_00cc4ae0[];
extern "C" u8 g_exe_00c034d8[];
extern "C" u8 g_exe_00c00620[];
extern "C" u8 g_exe_00cc4b10[];
extern "C" u8 g_exe_00c034e8[];
extern "C" u8 g_exe_00c00658[];
extern "C" u8 g_exe_00cc4b40[];
extern "C" u8 g_exe_00c034f8[];
extern "C" u8 g_exe_00cc4be8[];
extern "C" u8 g_exe_00cc4b70[];
extern "C" u8 g_exe_00c03538[];
extern "C" u8 g_exe_00c00670[];
extern "C" u8 g_exe_00cc4bb8[];
extern "C" u8 g_exe_00c035a4[];
extern "C" u8 g_exe_00c006b8[];
extern "C" u8 g_exe_00c035d4[];
extern "C" u8 g_exe_00c00710[];
extern "C" u8 g_exe_00ca2830[];
extern "C" u8 g_exe_00c00724[];
extern "C" u8 g_exe_00cc4c30[];
extern "C" u8 g_exe_00c035f0[];
extern "C" u8 g_exe_00c00734[];
extern "C" u8 g_exe_00cc4c60[];
extern "C" u8 g_exe_00c03618[];
extern "C" u8 g_exe_00c00760[];
extern "C" u8 g_exe_00cc4c90[];
extern "C" u8 g_exe_00c03634[];
extern "C" u8 g_exe_00c007a8[];
extern "C" u8 g_exe_00cc4cc0[];
extern "C" u8 g_exe_00c03680[];
extern "C" u8 g_exe_00cc5878[];
extern "C" u8 g_exe_00c007f0[];
extern "C" u8 g_exe_00cc4cf0[];
extern "C" u8 g_exe_00c036c0[];
extern "C" u8 g_exe_00c00808[];
extern "C" u8 g_exe_00cc4d38[];
extern "C" u8 g_exe_00c03704[];
extern "C" u8 g_exe_00c00838[];
extern "C" u8 g_exe_00cc4d68[];
extern "C" u8 g_exe_00c0373c[];
extern "C" u8 g_exe_00c0074c[];
extern "C" u8 g_exe_00c00858[];
extern "C" u8 g_exe_00cc4db0[];
extern "C" u8 g_exe_00c03778[];
extern "C" u8 g_exe_00c008b8[];
extern "C" u8 g_exe_00cc4de0[];
extern "C" u8 g_exe_00c037a8[];
extern "C" u8 g_exe_00c008e8[];
extern "C" u8 g_exe_00c00910[];
extern "C" u8 g_exe_00cc4e28[];
extern "C" u8 g_exe_00c037f4[];
extern "C" u8 g_exe_00c009b8[];
extern "C" u8 g_exe_00cc4e58[];
extern "C" u8 g_exe_00c03834[];
extern "C" u8 g_exe_00cc4ee8[];
extern "C" u8 g_exe_00c009d0[];
extern "C" u8 g_exe_00cc4ea0[];
extern "C" u8 g_exe_00c0386c[];
extern "C" u8 g_exe_00c03890[];
extern "C" u8 g_exe_00c008fc[];
extern "C" u8 g_exe_00ca2890[];
extern "C" u8 g_exe_00cc4f18[];
extern "C" u8 g_exe_00c038d0[];
extern "C" u8 g_exe_00c00a70[];
extern "C" u8 g_exe_00cc4f60[];
extern "C" u8 g_exe_00c0391c[];
extern "C" u8 g_exe_00c00aa0[];
extern "C" u8 g_exe_00cc4f90[];
extern "C" u8 g_exe_00c0395c[];
extern "C" u8 g_exe_00c00ac8[];
extern "C" u8 g_exe_00c00af0[];
extern "C" u8 g_exe_00cc4fd8[];
extern "C" u8 g_exe_00c039a0[];
extern "C" u8 g_exe_00c00b98[];
extern "C" u8 g_exe_00cc5008[];
extern "C" u8 g_exe_00c039d8[];
extern "C" u8 g_exe_00c00bc0[];
extern "C" u8 g_exe_00cc5050[];
extern "C" u8 g_exe_00c03a24[];
extern "C" u8 g_exe_00c00adc[];
extern "C" u8 g_exe_00c00bf0[];
extern "C" u8 g_exe_00cc5080[];
extern "C" u8 g_exe_00c03a64[];
extern "C" u8 g_exe_00c00c4c[];
extern "C" u8 g_exe_00c00c60[];
extern "C" u8 g_exe_00cc50c8[];
extern "C" u8 g_exe_00c03aa8[];
extern "C" u8 g_exe_00c00c20[];
extern "C" u8 g_exe_00c00d20[];
extern "C" u8 g_exe_00cc50f8[];
extern "C" u8 g_exe_00c03ae0[];
extern "C" u8 g_exe_00c00d38[];
extern "C" u8 g_exe_00cc5140[];
extern "C" u8 g_exe_00c03b2c[];
extern "C" u8 g_exe_00c00d68[];
extern "C" u8 g_exe_00cc5170[];
extern "C" u8 g_exe_00c03b6c[];
extern "C" u8 g_exe_00c00da0[];
extern "C" u8 g_exe_00c00dc8[];
extern "C" u8 g_exe_00cc51b8[];
extern "C" u8 g_exe_00c03ba8[];
extern "C" u8 g_exe_00c00e70[];
extern "C" u8 g_exe_00cc51e8[];
extern "C" u8 g_exe_00c03bd8[];
extern "C" u8 g_exe_00c00eb8[];
extern "C" u8 g_exe_00cc5230[];
extern "C" u8 g_exe_00c03c20[];
extern "C" u8 g_exe_00c00ee8[];
extern "C" u8 g_exe_00cc5260[];
extern "C" u8 g_exe_00c03c5c[];
extern "C" u8 g_exe_00c00f00[];
extern "C" u8 g_exe_00cc52a8[];
extern "C" u8 g_exe_00c03c94[];
extern "C" u8 g_exe_00c00fa8[];
extern "C" u8 g_exe_00cc52f0[];
extern "C" u8 g_exe_00c03ce4[];
extern "C" u8 g_exe_00cc54d0[];
extern "C" u8 g_exe_00c00fd8[];
extern "C" u8 g_exe_00cc5320[];
extern "C" u8 g_exe_00c03d14[];
extern "C" u8 g_exe_00c00db4[];
extern "C" u8 g_exe_00c01080[];
extern "C" u8 g_exe_00cc5368[];
extern "C" u8 g_exe_00c03d48[];
extern "C" u8 g_exe_00c010c8[];
extern "C" u8 g_exe_00cc5398[];
extern "C" u8 g_exe_00c03d70[];
extern "C" u8 g_exe_00c010f8[];
extern "C" u8 g_exe_00c01120[];
extern "C" u8 g_exe_00cc53e0[];
extern "C" u8 g_exe_00c03dac[];
extern "C" u8 g_exe_00c01180[];
extern "C" u8 g_exe_00cc5410[];
extern "C" u8 g_exe_00c03ddc[];
extern "C" u8 g_exe_00c01198[];
extern "C" u8 g_exe_00cc5458[];
extern "C" u8 g_exe_00c03e30[];
extern "C" u8 g_exe_00c011e0[];
extern "C" u8 g_exe_00cc5488[];
extern "C" u8 g_exe_00c03e64[];
extern "C" u8 g_exe_00c03e7c[];
extern "C" u8 g_exe_00cc58d8[];
extern "C" u8 g_exe_00c01258[];
extern "C" u8 g_exe_00cc5500[];
extern "C" u8 g_exe_00c03eb4[];
extern "C" u8 g_exe_00c01288[];
extern "C" u8 g_exe_00cc5548[];
extern "C" u8 g_exe_00c03efc[];
extern "C" u8 g_exe_00c012a0[];
extern "C" u8 g_exe_00cc5590[];
extern "C" u8 g_exe_00c03f34[];
extern "C" u8 g_exe_00c012d0[];
extern "C" u8 g_exe_00cc55d8[];
extern "C" u8 g_exe_00c03f94[];
extern "C" u8 g_exe_00c01330[];
extern "C" u8 g_exe_00cc5608[];
extern "C" u8 g_exe_00c03fd4[];
extern "C" u8 g_exe_00c013a8[];
extern "C" u8 g_exe_00cc5638[];
extern "C" u8 g_exe_00c04030[];
extern "C" u8 g_exe_00cc57d0[];
extern "C" u8 g_exe_00c0110c[];
extern "C" u8 g_exe_00ca2908[];
extern "C" u8 g_exe_00c01418[];
extern "C" u8 g_exe_00cc5680[];
extern "C" u8 g_exe_00c04068[];
extern "C" u8 g_exe_00c01440[];
extern "C" u8 g_exe_00cc56c8[];
extern "C" u8 g_exe_00c040a0[];
extern "C" u8 g_exe_00c014a0[];
extern "C" u8 g_exe_00cc5710[];
extern "C" u8 g_exe_00c040e0[];
extern "C" u8 g_exe_00c014d0[];
extern "C" u8 g_exe_00cc5758[];
extern "C" u8 g_exe_00c04118[];
extern "C" u8 g_exe_00c0142c[];
extern "C" u8 g_exe_00ca2980[];
extern "C" u8 g_exe_00cc57a0[];
extern "C" u8 g_exe_00c0412c[];
extern "C" u8 g_exe_00c01548[];
extern "C" u8 g_exe_00c0414c[];
extern "C" u8 g_exe_00c01578[];
extern "C" u8 g_exe_00cc5800[];
extern "C" u8 g_exe_00c0418c[];
extern "C" u8 g_exe_00c015a8[];
extern "C" u8 g_exe_00cc5830[];
extern "C" u8 g_exe_00c041c0[];
extern "C" u8 g_exe_00c01680[];
extern "C" u8 g_exe_00c01694[];
extern "C" u8 g_exe_00c016ac[];
extern "C" u8 g_exe_00c041d4[];
extern "C" u8 g_exe_00c017b0[];
extern "C" u8 g_exe_00cc58a8[];
extern "C" u8 g_exe_00c04280[];
extern "C" u8 g_exe_00c01738[];
extern "C" u8 g_exe_00ca2998[];
extern "C" u8 g_exe_00c017f8[];
extern "C" u8 g_exe_00c042b0[];
extern "C" u8 g_exe_00cc5920[];
extern "C" u8 g_exe_00c042c4[];
extern "C" u8 g_exe_00c01850[];
extern "C" u8 g_exe_00cc5950[];
extern "C" u8 g_exe_00c0431c[];
extern "C" u8 g_exe_00c01898[];
extern "C" u8 g_exe_00cc5980[];
extern "C" u8 g_exe_00c04360[];
extern "C" u8 g_exe_00c018f8[];
extern "C" u8 g_exe_00cc59b0[];
extern "C" u8 g_exe_00c0439c[];
extern "C" u8 g_exe_00cc5f98[];
extern "C" u8 g_exe_00c0179c[];
extern "C" u8 g_exe_00c01940[];
extern "C" u8 g_exe_00c01b50[];
extern "C" u8 g_exe_00cc59e0[];
extern "C" u8 g_exe_00c043b4[];
extern "C" u8 g_exe_00cc5a28[];
extern "C" u8 g_exe_00c043d4[];
extern "C" u8 g_exe_00cc5ab8[];
extern "C" u8 g_exe_00cc5a70[];
extern "C" u8 g_exe_00c043fc[];
extern "C" u8 g_exe_00cc5c68[];
extern "C" u8 g_exe_00c0441c[];
extern "C" u8 g_exe_00cc5b00[];
extern "C" u8 g_exe_00c04444[];
extern "C" u8 g_exe_00cc5b90[];
extern "C" u8 g_exe_00cc5b48[];
extern "C" u8 g_exe_00c04470[];
extern "C" u8 g_exe_00c044a4[];
extern "C" u8 g_exe_00cc5bd8[];
extern "C" u8 g_exe_00c044cc[];
extern "C" u8 g_exe_00cc5c20[];
extern "C" u8 g_exe_00bff770[];
extern "C" u8 g_exe_00c01bf8[];
extern "C" u8 g_exe_00ca2ab8[];
extern "C" u8 g_exe_00c045cc[];
extern "C" u8 g_exe_00cc5d28[];
extern "C" u8 g_exe_00c01c60[];
extern "C" u8 g_exe_00cc5c98[];
extern "C" u8 g_exe_00c045ec[];
extern "C" u8 g_exe_00cc5d58[];
extern "C" u8 g_exe_00c01ca8[];
extern "C" u8 g_exe_00cc5ce0[];
extern "C" u8 g_exe_00c0461c[];
extern "C" u8 g_exe_00c01cd8[];
extern "C" u8 g_exe_00c04628[];
extern "C" u8 g_exe_00c01d08[];
extern "C" u8 g_exe_00c04638[];
extern "C" u8 g_exe_00c01d20[];
extern "C" u8 g_exe_00cc5d88[];
extern "C" u8 g_exe_00c04688[];
extern "C" u8 g_exe_00c01d38[];
extern "C" u8 g_exe_00cc5db8[];
extern "C" u8 g_exe_00c046b8[];
extern "C" u8 g_exe_00cc5e48[];
extern "C" u8 g_exe_00c01d68[];
extern "C" u8 g_exe_00cc5e00[];
extern "C" u8 g_exe_00c046f8[];
extern "C" u8 g_exe_00c04784[];
extern "C" u8 g_exe_00c01c24[];
extern "C" u8 g_exe_00ca2bd8[];
extern "C" u8 g_exe_00cc5e78[];
extern "C" u8 g_exe_00c047a4[];
extern "C" u8 g_exe_00c01dc0[];
extern "C" u8 g_exe_00c01e68[];
extern "C" u8 g_exe_00cc5ec0[];
extern "C" u8 g_exe_00c047cc[];
extern "C" u8 g_exe_00c01f8c[];
extern "C" u8 g_exe_00c01fc8[];
extern "C" u8 g_exe_00cc5f08[];
extern "C" u8 g_exe_00c04a38[];
extern "C" u8 g_exe_00c028c0[];
extern "C" u8 g_exe_00ca2cb0[];
extern "C" u8 g_exe_00c02938[];
extern "C" u8 g_exe_00cc5f50[];
extern "C" u8 g_exe_00c04a58[];
extern "C" u8 g_exe_00c02ae4[];
extern "C" u8 g_exe_00c02b10[];
extern "C" u8 g_exe_00c02ba0[];
extern "C" u8 g_exe_00c052bc[];
extern "C" u8 g_exe_00c05120[];
extern "C" u8 g_exe_00cc5fd4[];
extern "C" u8 g_exe_00c05308[];
extern "C" u8 g_exe_00c051b0[];
extern "C" u8 g_exe_00c05288[];
extern "C" u8 g_exe_00cc6004[];
extern "C" u8 g_exe_00c05700[];
extern "C" u8 g_exe_00cc60f4[];
extern "C" u8 g_exe_00c05788[];
extern "C" u8 g_exe_00cc6124[];
extern "C" u8 g_exe_00c09538[];
extern "C" u8 g_exe_00c07c58[];
extern "C" u8 g_exe_00cc6580[];
extern "C" u8 g_exe_00c0956c[];
extern "C" u8 g_exe_00c07ca0[];
extern "C" u8 g_exe_00cc6850[];
extern "C" u8 g_exe_00c09594[];
extern "C" u8 g_exe_00c07d00[];
extern "C" u8 g_exe_00cc64c0[];
extern "C" u8 g_exe_00c095b4[];
extern "C" u8 g_exe_00c07d60[];
extern "C" u8 g_exe_00cc6658[];
extern "C" u8 g_exe_00c095e4[];
extern "C" u8 g_exe_00c07e20[];
extern "C" u8 g_exe_00cc68cc[];
extern "C" u8 g_exe_00c09644[];
extern "C" u8 g_exe_00c07f78[];
extern "C" u8 g_exe_00c08038[];
extern "C" u8 g_exe_00cc6538[];
extern "C" u8 g_exe_00c09668[];
extern "C" u8 g_exe_00cc6718[];
extern "C" u8 g_exe_00c082a8[];
extern "C" u8 g_exe_00c08470[];
extern "C" u8 g_exe_00cc63b8[];
extern "C" u8 g_exe_00c09698[];
extern "C" u8 g_exe_00c086c0[];
extern "C" u8 g_exe_00c08840[];
extern "C" u8 g_exe_00cc6944[];
extern "C" u8 g_exe_00c096d0[];
extern "C" u8 g_exe_00c0970c[];
extern "C" u8 g_exe_00ca4730[];
extern "C" u8 g_exe_00cc6790[];
extern "C" u8 g_exe_00c09748[];
extern "C" u8 g_exe_00c088e0[];
extern "C" u8 g_exe_00c08908[];
extern "C" u8 g_exe_00cc62b0[];
extern "C" u8 g_exe_00c09770[];
extern "C" u8 g_exe_00c08968[];
extern "C" u8 g_exe_00cc69ec[];
extern "C" u8 g_exe_00c097ac[];
extern "C" u8 g_exe_00c08998[];
extern "C" u8 g_exe_00cc6880[];
extern "C" u8 g_exe_00c097f0[];
extern "C" u8 g_exe_00c089e0[];
extern "C" u8 g_exe_00cc6238[];
extern "C" u8 g_exe_00c09820[];
extern "C" u8 g_exe_00c08a28[];
extern "C" u8 g_exe_00cc6628[];
extern "C" u8 g_exe_00c09858[];
extern "C" u8 g_exe_00c08a40[];
extern "C" u8 g_exe_00cc6748[];
extern "C" u8 g_exe_00c0989c[];
extern "C" u8 g_exe_00c08a58[];
extern "C" u8 g_exe_00cc6820[];
extern "C" u8 g_exe_00c098d0[];
extern "C" u8 g_exe_00c08a88[];
extern "C" u8 g_exe_00cc67f0[];
extern "C" u8 g_exe_00c09910[];
extern "C" u8 g_exe_00c08aa0[];
extern "C" u8 g_exe_00cc67c0[];
extern "C" u8 g_exe_00c09948[];
extern "C" u8 g_exe_00c08ad0[];
extern "C" u8 g_exe_00cc6388[];
extern "C" u8 g_exe_00c099ec[];
extern "C" u8 g_exe_00c086ac[];
extern "C" u8 g_exe_00ca4580[];
extern "C" u8 g_exe_00cc6a34[];
extern "C" u8 g_exe_00c09a24[];
extern "C" u8 g_exe_00c08b50[];
extern "C" u8 g_exe_00cc6358[];
extern "C" u8 g_exe_00c09a5c[];
extern "C" u8 g_exe_00c08b68[];
extern "C" u8 g_exe_00cc6974[];
extern "C" u8 g_exe_00c09a9c[];
extern "C" u8 g_exe_00c08b80[];
extern "C" u8 g_exe_00cc69bc[];
extern "C" u8 g_exe_00c09b0c[];
extern "C" u8 g_exe_00c08bb0[];
extern "C" u8 g_exe_00cc6268[];
extern "C" u8 g_exe_00c09b54[];
extern "C" u8 g_exe_00c08bc8[];
extern "C" u8 g_exe_00cc6310[];
extern "C" u8 g_exe_00c09b98[];
extern "C" u8 g_exe_00c08c10[];
extern "C" u8 g_exe_00cc6418[];
extern "C" u8 g_exe_00c09be4[];
extern "C" u8 g_exe_00c08c40[];
extern "C" u8 g_exe_00cc65e0[];
extern "C" u8 g_exe_00c09c14[];
extern "C" u8 g_exe_00c08c70[];
extern "C" u8 g_exe_00cc6448[];
extern "C" u8 g_exe_00c09c68[];
extern "C" u8 g_exe_00cc66d0[];
extern "C" u8 g_exe_00c08d78[];
extern "C" u8 g_exe_00c08e20[];
extern "C" u8 g_exe_00cc6478[];
extern "C" u8 g_exe_00c09c80[];
extern "C" u8 g_exe_00c08f18[];
extern "C" u8 g_exe_00ca46d0[];
extern "C" u8 g_exe_00c08f68[];
extern "C" u8 g_exe_00c09d3c[];
extern "C" u8 g_exe_00c090a8[];
extern "C" u8 g_exe_00c09168[];
extern "C" u8 g_exe_00cc64f0[];
extern "C" u8 g_exe_00c09d6c[];
extern "C" u8 g_exe_00c091c4[];
extern "C" u8 g_exe_00c091dc[];
extern "C" u8 g_exe_00cc6160[];
extern "C" u8 g_exe_00c09dc0[];
extern "C" u8 g_exe_00c09230[];
extern "C" u8 g_exe_00c092c0[];
extern "C" u8 g_exe_00cc65b0[];
extern "C" u8 g_exe_00c0dd00[];
extern "C" u8 g_exe_00cc6b2c[];
extern "C" u8 g_exe_00c0c938[];
extern "C" u8 g_exe_00cc6ae4[];
extern "C" u8 g_exe_00c0dd40[];
extern "C" u8 g_exe_00c0dd58[];
extern "C" u8 g_exe_00c0c9b0[];
extern "C" u8 g_exe_00cc6b5c[];
extern "C" u8 g_exe_00c0ddb8[];
extern "C" u8 g_exe_00cc6bd4[];
extern "C" u8 g_exe_00c0c9f8[];
extern "C" u8 g_exe_00cc6b8c[];
extern "C" u8 g_exe_00c0dde8[];
extern "C" u8 g_exe_00c0ddf8[];
extern "C" u8 g_exe_00cc6c94[];
extern "C" u8 g_exe_00c0ca28[];
extern "C" u8 g_exe_00cc6c04[];
extern "C" u8 g_exe_00c0de40[];
extern "C" u8 g_exe_00cc6cc4[];
extern "C" u8 g_exe_00c0ca88[];
extern "C" u8 g_exe_00cc6c4c[];
extern "C" u8 g_exe_00c0de88[];
extern "C" u8 g_exe_00c0dea4[];
extern "C" u8 g_exe_00c0debc[];
extern "C" u8 g_exe_00cc6d3c[];
extern "C" u8 g_exe_00c0cae8[];
extern "C" u8 g_exe_00cc6cf4[];
extern "C" u8 g_exe_00c0def0[];
extern "C" u8 g_exe_00c0df04[];
extern "C" u8 g_exe_00c0cbd8[];
extern "C" u8 g_exe_00cc6d6c[];
extern "C" u8 g_exe_00c0df64[];
extern "C" u8 g_exe_00c0ccc8[];
extern "C" u8 g_exe_00cc6d9c[];
extern "C" u8 g_exe_00c0dfa4[];
extern "C" u8 g_exe_00c0cd10[];
extern "C" u8 g_exe_00cc6dcc[];
extern "C" u8 g_exe_00c0dff0[];
extern "C" u8 g_exe_00c0cde8[];
extern "C" u8 g_exe_00cc6dfc[];
extern "C" u8 g_exe_00c0e028[];
extern "C" u8 g_exe_00cc6f04[];
extern "C" u8 g_exe_00cc6e2c[];
extern "C" u8 g_exe_00c0e074[];
extern "C" u8 g_exe_00cc6f34[];
extern "C" u8 g_exe_00cc6e74[];
extern "C" u8 g_exe_00c0e0b4[];
extern "C" u8 g_exe_00cc6ebc[];
extern "C" u8 g_exe_00c0e0fc[];
extern "C" u8 g_exe_00c0ce00[];
extern "C" u8 g_exe_00c0e11c[];
extern "C" u8 g_exe_00c0ce18[];
extern "C" u8 g_exe_00c0e144[];
extern "C" u8 g_exe_00cc6fc4[];
extern "C" u8 g_exe_00c0ce30[];
extern "C" u8 g_exe_00cc6f7c[];
extern "C" u8 g_exe_00c0e17c[];
extern "C" u8 g_exe_00c0e190[];
extern "C" u8 g_exe_00c0ce78[];
extern "C" u8 g_exe_00cc6ff4[];
extern "C" u8 g_exe_00c0e20c[];
extern "C" u8 g_exe_00cc709c[];
extern "C" u8 g_exe_00c0cec0[];
extern "C" u8 g_exe_00cc7024[];
extern "C" u8 g_exe_00c0e248[];
extern "C" u8 g_exe_00c0ced8[];
extern "C" u8 g_exe_00cc706c[];
extern "C" u8 g_exe_00c0e2ac[];
extern "C" u8 g_exe_00c0cf20[];
extern "C" u8 g_exe_00c0e2c4[];
extern "C" u8 g_exe_00cc7114[];
extern "C" u8 g_exe_00c0cf38[];
extern "C" u8 g_exe_00cc70cc[];
extern "C" u8 g_exe_00c0e304[];
extern "C" u8 g_exe_00c0e31c[];
extern "C" u8 g_exe_00c0cfe0[];
extern "C" u8 g_exe_00cc7144[];
extern "C" u8 g_exe_00c0e344[];
extern "C" u8 g_exe_00c0d010[];
extern "C" u8 g_exe_00cc7174[];
extern "C" u8 g_exe_00c0e36c[];
extern "C" u8 g_exe_00c0d058[];
extern "C" u8 g_exe_00cc71bc[];
extern "C" u8 g_exe_00c0e394[];
extern "C" u8 g_exe_00cc724c[];
extern "C" u8 g_exe_00c0d0a0[];
extern "C" u8 g_exe_00cc7204[];
extern "C" u8 g_exe_00c0e3d8[];
extern "C" u8 g_exe_00c0e3f4[];
extern "C" u8 g_exe_00c0d0e8[];
extern "C" u8 g_exe_00cc727c[];
extern "C" u8 g_exe_00c0e450[];
extern "C" u8 g_exe_00cc7384[];
extern "C" u8 g_exe_00c0d148[];
extern "C" u8 g_exe_00cc72ac[];
extern "C" u8 g_exe_00c0e498[];
extern "C" u8 g_exe_00c0d1c0[];
extern "C" u8 g_exe_00cc72f4[];
extern "C" u8 g_exe_00c0e4d8[];
extern "C" u8 g_exe_00c0d208[];
extern "C" u8 g_exe_00cc733c[];
extern "C" u8 g_exe_00c0e510[];
extern "C" u8 g_exe_00c0d260[];
extern "C" u8 g_exe_00c0d274[];
extern "C" u8 g_exe_00c0e528[];
extern "C" u8 g_exe_00c0d2a8[];
extern "C" u8 g_exe_00cc73b4[];
extern "C" u8 g_exe_00c0e574[];
extern "C" u8 g_exe_00c0d398[];
extern "C" u8 g_exe_00c0d560[];
extern "C" u8 g_exe_00cc73e4[];
extern "C" u8 g_exe_00c0e594[];
extern "C" u8 g_exe_00c0d5b0[];
extern "C" u8 g_exe_00cc742c[];
extern "C" u8 g_exe_00c0a724[];
extern "C" u8 g_exe_00c0d748[];
extern "C" u8 g_exe_00cc745c[];
extern "C" u8 g_exe_00c0e770[];
extern "C" u8 g_exe_00c0e750[];
extern "C" u8 g_exe_00cc74a4[];
extern "C" u8 g_exe_00c0ee70[];
extern "C" u8 g_exe_00c0e9ac[];
extern "C" u8 g_exe_00cc74ec[];
extern "C" u8 g_exe_00c0ef48[];
extern "C" u8 g_exe_00c0e9dc[];
extern "C" u8 g_exe_00cc751c[];
extern "C" u8 g_exe_00c0f028[];
extern "C" u8 g_exe_00c0ea0c[];
extern "C" u8 g_exe_00cc754c[];
extern "C" u8 g_exe_00c0f118[];
extern "C" u8 g_exe_00c0ea3c[];
extern "C" u8 g_exe_00cc757c[];
extern "C" u8 g_exe_00c0f200[];
extern "C" u8 g_exe_00c0ea6c[];
extern "C" u8 g_exe_00cc75ac[];
extern "C" u8 g_exe_00c0f2f8[];
extern "C" u8 g_exe_00c0ea9c[];
extern "C" u8 g_exe_00cc75dc[];
extern "C" u8 g_exe_00c0f410[];
extern "C" u8 g_exe_00c0eb68[];
extern "C" u8 g_exe_00c0eb90[];
extern "C" u8 g_exe_00cc760c[];
extern "C" u8 g_exe_00c0f444[];
extern "C" u8 g_exe_00c0eb7c[];
extern "C" u8 g_exe_00c0ecd8[];
extern "C" u8 g_exe_00cc763c[];
extern "C" u8 g_exe_00c0f480[];
extern "C" u8 g_exe_00cc766c[];
extern "C" u8 g_exe_00c0f4cc[];
extern "C" u8 g_exe_00cc769c[];
extern "C" u8 g_exe_00c0f510[];
extern "C" u8 g_exe_00cc76cc[];
extern "C" u8 g_exe_00c0f55c[];
extern "C" u8 g_exe_00cc76fc[];
extern "C" u8 g_exe_00c0f5a4[];
extern "C" u8 g_exe_00cc772c[];
extern "C" u8 g_exe_00c0f5f8[];
extern "C" u8 g_exe_00cc775c[];
extern "C" u8 g_exe_00c0f664[];
extern "C" u8 g_exe_00cc778c[];
extern "C" u8 g_exe_00c0f698[];
extern "C" u8 g_exe_00c0ed20[];
extern "C" u8 g_exe_00cc77bc[];
extern "C" u8 g_exe_00c0f6e4[];
extern "C" u8 g_exe_00c0ed50[];
extern "C" u8 g_exe_00cc77ec[];
extern "C" u8 g_exe_00c0f724[];
extern "C" u8 g_exe_00c0eb20[];
extern "C" u8 g_exe_00c0edb0[];
extern "C" u8 g_exe_00c0eda8[];
extern "C" u8 g_exe_00cc781c[];
extern "C" u8 g_exe_00c0fb4c[];
extern "C" u8 g_exe_00c0f768[];
extern "C" u8 g_exe_00cc7864[];
extern "C" u8 g_exe_00c0fb84[];
extern "C" u8 g_exe_00cc793c[];
extern "C" u8 g_exe_00cc78ac[];
extern "C" u8 g_exe_00c0fbd4[];
extern "C" u8 g_exe_00cc796c[];
extern "C" u8 g_exe_00cc78dc[];
extern "C" u8 g_exe_00c0fc20[];
extern "C" u8 g_exe_00cc799c[];
extern "C" u8 g_exe_00cc790c[];
extern "C" u8 g_exe_00c0fc6c[];
extern "C" u8 g_exe_00cc7b7c[];
extern "C" u8 g_exe_00c0f798[];
extern "C" u8 g_exe_00c0fce0[];
extern "C" u8 g_exe_00cc7bac[];
extern "C" u8 g_exe_00c0f7e0[];
extern "C" u8 g_exe_00c0fd54[];
extern "C" u8 g_exe_00cc7bdc[];
extern "C" u8 g_exe_00c0f828[];
extern "C" u8 g_exe_00c0fdc8[];
extern "C" u8 g_exe_00c0f870[];
extern "C" u8 g_exe_00cc79cc[];
extern "C" u8 g_exe_00c0fdfc[];
extern "C" u8 g_exe_00c0f888[];
extern "C" u8 g_exe_00cc79fc[];
extern "C" u8 g_exe_00c0fe30[];
extern "C" u8 g_exe_00cc7a8c[];
extern "C" u8 g_exe_00cc7a2c[];
extern "C" u8 g_exe_00c0fe70[];
extern "C" u8 g_exe_00cc7abc[];
extern "C" u8 g_exe_00cc7a5c[];
extern "C" u8 g_exe_00c0feac[];
extern "C" u8 g_exe_00c0fab0[];
extern "C" u8 g_exe_00c0ff00[];
extern "C" u8 g_exe_00c0faf8[];
extern "C" u8 g_exe_00c0ff54[];
extern "C" u8 g_exe_00cc7aec[];
extern "C" u8 g_exe_00c0ff98[];
extern "C" u8 g_exe_00cc7b1c[];
extern "C" u8 g_exe_00c0ffd8[];
extern "C" u8 g_exe_00cc7b4c[];
extern "C" u8 g_exe_00c10020[];
extern "C" u8 g_exe_00cc7c3c[];
extern "C" u8 g_exe_00c10068[];
extern "C" u8 g_exe_00cc7c9c[];
extern "C" u8 g_exe_00c100ac[];
extern "C" u8 g_exe_00cc7cfc[];
extern "C" u8 g_exe_00c100f0[];
extern "C" u8 g_exe_00c0f8b8[];
extern "C" u8 g_exe_00cc7c0c[];
extern "C" u8 g_exe_00c101b8[];
extern "C" u8 g_exe_00c10250[];
extern "C" u8 g_exe_00c0f8e8[];
extern "C" u8 g_exe_00cc7c6c[];
extern "C" u8 g_exe_00c10318[];
extern "C" u8 g_exe_00c103a8[];
extern "C" u8 g_exe_00c0f918[];
extern "C" u8 g_exe_00cc7ccc[];
extern "C" u8 g_exe_00c10460[];
extern "C" u8 g_exe_00c104e8[];
extern "C" u8 g_exe_00cc7dec[];
extern "C" u8 g_exe_00cc7d2c[];
extern "C" u8 g_exe_00c10534[];
extern "C" u8 g_exe_00cc7e1c[];
extern "C" u8 g_exe_00cc7d5c[];
extern "C" u8 g_exe_00c10580[];
extern "C" u8 g_exe_00cc7e4c[];
extern "C" u8 g_exe_00cc7d8c[];
extern "C" u8 g_exe_00c105cc[];
extern "C" u8 g_exe_00cc7e7c[];
extern "C" u8 g_exe_00cc7dbc[];
extern "C" u8 g_exe_00c10618[];
extern "C" u8 g_exe_00cc7f9c[];
extern "C" u8 g_exe_00c0f948[];
extern "C" u8 g_exe_00c10684[];
extern "C" u8 g_exe_00cc7fcc[];
extern "C" u8 g_exe_00c0f960[];
extern "C" u8 g_exe_00c106f0[];
extern "C" u8 g_exe_00cc7ffc[];
extern "C" u8 g_exe_00c0f978[];
extern "C" u8 g_exe_00c1075c[];
extern "C" u8 g_exe_00cc802c[];
extern "C" u8 g_exe_00c0f990[];
extern "C" u8 g_exe_00c107cc[];
extern "C" u8 g_exe_00c0f9a8[];
extern "C" u8 g_exe_00cc7eac[];
extern "C" u8 g_exe_00c10804[];
extern "C" u8 g_exe_00c0f9c0[];
extern "C" u8 g_exe_00cc7edc[];
extern "C" u8 g_exe_00c10840[];
extern "C" u8 g_exe_00c0f9d8[];
extern "C" u8 g_exe_00cc7f0c[];
extern "C" u8 g_exe_00c1087c[];
extern "C" u8 g_exe_00c0fa08[];
extern "C" u8 g_exe_00cc7f3c[];
extern "C" u8 g_exe_00c108b8[];
extern "C" u8 g_exe_00c0fa38[];
extern "C" u8 g_exe_00cc7f6c[];
extern "C" u8 g_exe_00c108ec[];
extern "C" u8 g_exe_00cc805c[];
extern "C" u8 g_exe_00c10930[];
extern "C" u8 g_exe_00cc808c[];
extern "C" u8 g_exe_00c10974[];
extern "C" u8 g_exe_00cc80bc[];
extern "C" u8 g_exe_00c109b8[];
extern "C" u8 g_exe_00cc80ec[];
extern "C" u8 g_exe_00c109fc[];
extern "C" u8 g_exe_00c0fa50[];
extern "C" u8 g_exe_00c10a78[];
extern "C" u8 g_exe_00c0fa68[];
extern "C" u8 g_exe_00c10af0[];
extern "C" u8 g_exe_00c0fa80[];
extern "C" u8 g_exe_00c10b68[];
extern "C" u8 g_exe_00c0fa98[];
extern "C" u8 g_exe_00c11cd4[];
extern "C" u8 g_exe_00cc83bc[];
extern "C" u8 g_exe_00c114a8[];
extern "C" u8 g_exe_00cc811c[];
extern "C" u8 g_exe_00c11d14[];
extern "C" u8 g_exe_00c11508[];
extern "C" u8 g_exe_00cc8164[];
extern "C" u8 g_exe_00c11d54[];
extern "C" u8 g_exe_00c11598[];
extern "C" u8 g_exe_00cc81ac[];
extern "C" u8 g_exe_00c11d80[];
extern "C" u8 g_exe_00ca69f0[];
extern "C" u8 g_exe_00cc81f4[];
extern "C" u8 g_exe_00c11dcc[];
extern "C" u8 g_exe_00c115f0[];
extern "C" u8 g_exe_00c11604[];
extern "C" u8 g_exe_00cc8224[];
extern "C" u8 g_exe_00c11e38[];
extern "C" u8 g_exe_00cc86ec[];
extern "C" u8 g_exe_00ca6ab0[];
extern "C" u8 g_exe_00cc826c[];
extern "C" u8 g_exe_00c11e60[];
extern "C" u8 g_exe_00c11670[];
extern "C" u8 g_exe_00cc82b4[];
extern "C" u8 g_exe_00c11ea4[];
extern "C" u8 g_exe_00c116b8[];
extern "C" u8 g_exe_00cc82e4[];
extern "C" u8 g_exe_00c11ee8[];
extern "C" u8 g_exe_00c116e8[];
extern "C" u8 g_exe_00cc8314[];
extern "C" u8 g_exe_00c11f28[];
extern "C" u8 g_exe_00ca6b28[];
extern "C" u8 g_exe_00cc835c[];
extern "C" u8 g_exe_00c11f64[];
extern "C" u8 g_exe_00c11768[];
extern "C" u8 g_exe_00cc838c[];
extern "C" u8 g_exe_00c11fb8[];
extern "C" u8 g_exe_00c11634[];
extern "C" u8 g_exe_00c11780[];
extern "C" u8 g_exe_00c11fe4[];
extern "C" u8 g_exe_00cc862c[];
extern "C" u8 g_exe_00c117e0[];
extern "C" u8 g_exe_00cc8404[];
extern "C" u8 g_exe_00c12004[];
extern "C" u8 g_exe_00c117f8[];
extern "C" u8 g_exe_00cc844c[];
extern "C" u8 g_exe_00c1202c[];
extern "C" u8 g_exe_00c11838[];
extern "C" u8 g_exe_00c11860[];
extern "C" u8 g_exe_00cc8494[];
extern "C" u8 g_exe_00c12074[];
extern "C" u8 g_exe_00c1184c[];
extern "C" u8 g_exe_00c11900[];
extern "C" u8 g_exe_00cc84dc[];
extern "C" u8 g_exe_00c120a8[];
extern "C" u8 g_exe_00c11978[];
extern "C" u8 g_exe_00cc8524[];
extern "C" u8 g_exe_00c120d0[];
extern "C" u8 g_exe_00cc856c[];
extern "C" u8 g_exe_00c120f4[];
extern "C" u8 g_exe_00c119c0[];
extern "C" u8 g_exe_00cc85b4[];
extern "C" u8 g_exe_00c1211c[];
extern "C" u8 g_exe_00ca6ba0[];
extern "C" u8 g_exe_00cc85fc[];
extern "C" u8 g_exe_00c12150[];
extern "C" u8 g_exe_00c11a20[];
extern "C" u8 g_exe_00c12174[];
extern "C" u8 g_exe_00c11a50[];
extern "C" u8 g_exe_00cc8674[];
extern "C" u8 g_exe_00c121a0[];
extern "C" u8 g_exe_00c11a80[];
extern "C" u8 g_exe_00cc86a4[];
extern "C" u8 g_exe_00c121c0[];
extern "C" u8 g_exe_00c11bb0[];
extern "C" u8 g_exe_00c11bec[];
extern "C" u8 g_exe_00c121d8[];
extern "C" u8 g_exe_00c11c3c[];
extern "C" u8 g_exe_00c11c50[];
extern "C" u8 g_exe_00cc8734[];
extern "C" u8 g_exe_00c15fe4[];
extern "C" u8 g_exe_00ccabe0[];
extern "C" u8 g_exe_00c1aefc[];
extern "C" u8 g_exe_00c1e2d0[];
extern "C" u8 g_exe_00ccac4c[];
extern "C" u8 g_exe_00c1ec3c[];
extern "C" u8 g_exe_00c1e330[];
extern "C" u8 g_exe_00ccac7c[];
extern "C" u8 g_exe_00c1ec6c[];
extern "C" u8 g_exe_00c1e348[];
extern "C" u8 g_exe_00ccacac[];
extern "C" u8 g_exe_00c1ec9c[];
extern "C" u8 g_exe_00ccaf34[];
extern "C" u8 g_exe_00c1e3d8[];
extern "C" u8 g_exe_00ccacf4[];
extern "C" u8 g_exe_00c1ecc4[];
extern "C" u8 g_exe_00ccaf64[];
extern "C" u8 g_exe_00c1e450[];
extern "C" u8 g_exe_00ccad3c[];
extern "C" u8 g_exe_00c1ecf4[];
extern "C" u8 g_exe_00ccaff4[];
extern "C" u8 g_exe_00c1e4e0[];
extern "C" u8 g_exe_00ccad84[];
extern "C" u8 g_exe_00c1ed48[];
extern "C" u8 g_exe_00ccb024[];
extern "C" u8 g_exe_00ca99c8[];
extern "C" u8 g_exe_00ccadcc[];
extern "C" u8 g_exe_00c1ed74[];
extern "C" u8 g_exe_00ccb0b4[];
extern "C" u8 g_exe_00c1e540[];
extern "C" u8 g_exe_00ccae14[];
extern "C" u8 g_exe_00c1edac[];
extern "C" u8 g_exe_00c1e600[];
extern "C" u8 g_exe_00ccae5c[];
extern "C" u8 g_exe_00c1ee00[];
extern "C" u8 g_exe_00c1e648[];
extern "C" u8 g_exe_00ccae8c[];
extern "C" u8 g_exe_00c1ee4c[];
extern "C" u8 g_exe_00c1e678[];
extern "C" u8 g_exe_00ccaebc[];
extern "C" u8 g_exe_00c1ee98[];
extern "C" u8 g_exe_00c1e720[];
extern "C" u8 g_exe_00ccaeec[];
extern "C" u8 g_exe_00c1eec8[];
extern "C" u8 g_exe_00c1e838[];
extern "C" u8 g_exe_00c1eed4[];
extern "C" u8 g_exe_00c1ef24[];
extern "C" u8 g_exe_00c1e88c[];
extern "C" u8 g_exe_00ca9a70[];
extern "C" u8 g_exe_00ccaf94[];
extern "C" u8 g_exe_00c1ef44[];
extern "C" u8 g_exe_00ca9b60[];
extern "C" u8 g_exe_00ccafc4[];
extern "C" u8 g_exe_00c1ef6c[];
extern "C" u8 g_exe_00c1e8c4[];
extern "C" u8 g_exe_00c1ef78[];
extern "C" u8 g_exe_00c1e980[];
extern "C" u8 g_exe_00c1efa0[];
extern "C" u8 g_exe_00ca9c20[];
extern "C" u8 g_exe_00ccb054[];
extern "C" u8 g_exe_00c1efd4[];
extern "C" u8 g_exe_00c1eac8[];
extern "C" u8 g_exe_00c1eb18[];
extern "C" u8 g_exe_00ccb084[];
extern "C" u8 g_exe_00c1eff4[];
extern "C" u8 g_exe_00c1eb88[];
extern "C" u8 g_exe_00c1f488[];
extern "C" u8 g_exe_00ccb0e8[];
extern "C" u8 g_exe_00bef5ec[];
extern "C" u8 g_exe_00c1fda8[];
extern "C" u8 g_exe_00ccb16c[];
extern "C" u8 g_exe_00c1fe50[];
extern "C" u8 g_exe_00ccb19c[];
extern "C" u8 g_exe_00bef600[];
extern "C" u8 g_exe_00c200a4[];
extern "C" u8 g_exe_00ccb1fc[];
extern "C" u8 g_exe_00bef624[];
extern "C" u8 g_exe_00c200d4[];
extern "C" u8 g_exe_00ccb22c[];
extern "C" u8 g_exe_00bef65c[];
extern "C" u8 g_exe_00c20104[];
extern "C" u8 g_exe_00caa580[];
extern "C" u8 g_exe_00ccb25c[];
extern "C" u8 g_exe_00c202c8[];
extern "C" u8 g_exe_00caa658[];
extern "C" u8 g_exe_00ccb28c[];

// FUNCTION: SpinTires.exe 0x00be0040 _FUN_00be0040 size=49
// RELOC: 0x7 DIR32 _g_exe_00bf5ef4
// RELOC: 0xe DIR32 _g_exe_00c9f9ac
// RELOC: 0x1d DIR32 _g_exe_00cc2094
// RELOC: 0x22 DIR32 _g_exe_00bf5f00
// RELOC: 0x27 DIR32 _g_exe_00cc1c10
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0040() {
    ((Registrar*)g_exe_00cc1c10)->reg((int)&g_exe_00bf5f00, (int)&g_exe_00cc2094, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c9f9ac, 0x2, (int)&g_exe_00bf5ef4, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be00f0 _FUN_00be00f0 size=43
// RELOC: 0xb DIR32 _g_exe_00bf7388
// RELOC: 0x1c DIR32 _g_exe_00bf8270
// RELOC: 0x21 DIR32 _g_exe_00cc1c8c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be00f0() {
    ((Registrar*)g_exe_00cc1c8c)->reg((int)&g_exe_00bf8270, 0x0, 0x2c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7388, 0xa, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0120 _FUN_00be0120 size=49
// RELOC: 0xb DIR32 _g_exe_00bf7478
// RELOC: 0x12 DIR32 _g_exe_00bf7360
// RELOC: 0x1d DIR32 _g_exe_00cc1c5c
// RELOC: 0x22 DIR32 _g_exe_00bf82b4
// RELOC: 0x27 DIR32 _g_exe_00cc1cbc
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0120() {
    ((Registrar*)g_exe_00cc1cbc)->reg((int)&g_exe_00bf82b4, (int)&g_exe_00cc1c5c, 0x50, 0x0, 0x0, (int)&g_exe_00bf7360, 0x1, (int)&g_exe_00bf7478, 0x6, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0160 _FUN_00be0160 size=46
// RELOC: 0xb DIR32 _g_exe_00bf7508
// RELOC: 0x1f DIR32 _g_exe_00bf82d4
// RELOC: 0x24 DIR32 _g_exe_00cc1cec
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0160() {
    ((Registrar*)g_exe_00cc1cec)->reg((int)&g_exe_00bf82d4, 0x0, 0x200, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7508, 0x5, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0190 _FUN_00be0190 size=46
// RELOC: 0xb DIR32 _g_exe_00bf7580
// RELOC: 0x1a DIR32 _g_exe_00cc1cbc
// RELOC: 0x1f DIR32 _g_exe_00bf82fc
// RELOC: 0x24 DIR32 _g_exe_00cc1d1c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0190() {
    ((Registrar*)g_exe_00cc1d1c)->reg((int)&g_exe_00bf82fc, (int)&g_exe_00cc1cbc, 0x5c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7580, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be01c0 _FUN_00be01c0 size=43
// RELOC: 0xb DIR32 _g_exe_00bf7598
// RELOC: 0x1c DIR32 _g_exe_00bf8328
// RELOC: 0x21 DIR32 _g_exe_00cc1d4c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be01c0() {
    ((Registrar*)g_exe_00cc1d4c)->reg((int)&g_exe_00bf8328, 0x0, 0x4, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7598, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be01f0 _FUN_00be01f0 size=46
// RELOC: 0xb DIR32 _g_exe_00bf75b0
// RELOC: 0x1a DIR32 _g_exe_00cc1d4c
// RELOC: 0x1f DIR32 _g_exe_00bf8354
// RELOC: 0x24 DIR32 _g_exe_00cc1d7c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be01f0() {
    ((Registrar*)g_exe_00cc1d7c)->reg((int)&g_exe_00bf8354, (int)&g_exe_00cc1d4c, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf75b0, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0220 _FUN_00be0220 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc1f2c
// RELOC: 0x1c DIR32 _g_exe_00bf838c
// RELOC: 0x21 DIR32 _g_exe_00cc1dac
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0220() {
    ((Registrar*)g_exe_00cc1dac)->reg((int)&g_exe_00bf838c, (int)&g_exe_00cc1f2c, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0290 _FUN_00be0290 size=49
// RELOC: 0xb DIR32 _g_exe_00bf7610
// RELOC: 0x1d DIR32 _g_exe_00cc1efc
// RELOC: 0x22 DIR32 _g_exe_00bf83c4
// RELOC: 0x27 DIR32 _g_exe_00cc1df4
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0290() {
    ((Registrar*)g_exe_00cc1df4)->reg((int)&g_exe_00bf83c4, (int)&g_exe_00cc1efc, 0x100, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7610, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0310 _FUN_00be0310 size=46
// RELOC: 0xb DIR32 _g_exe_00bf7658
// RELOC: 0x1a DIR32 _g_exe_00cc1efc
// RELOC: 0x1f DIR32 _g_exe_00bf83e4
// RELOC: 0x24 DIR32 _g_exe_00cc1e3c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0310() {
    ((Registrar*)g_exe_00cc1e3c)->reg((int)&g_exe_00bf83e4, (int)&g_exe_00cc1efc, 0x3c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7658, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0380 _FUN_00be0380 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc1efc
// RELOC: 0x1c DIR32 _g_exe_00bf8414
// RELOC: 0x21 DIR32 _g_exe_00cc1e84
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0380() {
    ((Registrar*)g_exe_00cc1e84)->reg((int)&g_exe_00bf8414, (int)&g_exe_00cc1efc, 0x30, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be03f0 _FUN_00be03f0 size=40
// RELOC: 0x19 DIR32 _g_exe_00bf8444
// RELOC: 0x1e DIR32 _g_exe_00cc1ecc
// RELOC: 0x23 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be03f0() {
    ((Registrar*)g_exe_00cc1ecc)->reg((int)&g_exe_00bf8444, 0x0, 0x4, 0x0, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0430 _FUN_00be0430 size=49
// RELOC: 0xb DIR32 _g_exe_00ca0178
// RELOC: 0x12 DIR32 _g_exe_00bf7374
// RELOC: 0x1d DIR32 _g_exe_00cc0a7c
// RELOC: 0x22 DIR32 _g_exe_00bf846c
// RELOC: 0x27 DIR32 _g_exe_00cc1efc
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0430() {
    ((Registrar*)g_exe_00cc1efc)->reg((int)&g_exe_00bf846c, (int)&g_exe_00cc0a7c, 0x30, 0x0, 0x4, (int)&g_exe_00bf7374, 0x1, (int)&g_exe_00ca0178, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0470 _FUN_00be0470 size=46
// RELOC: 0xf DIR32 _g_exe_00bf76c0
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00bf8480
// RELOC: 0x24 DIR32 _g_exe_00cc1f2c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0470() {
    ((Registrar*)g_exe_00cc1f2c)->reg((int)&g_exe_00bf8480, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, (int)&g_exe_00bf76c0, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be04a0 _FUN_00be04a0 size=40
// RELOC: 0x19 DIR32 _g_exe_00bf8494
// RELOC: 0x1e DIR32 _g_exe_00cc1f5c
// RELOC: 0x23 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be04a0() {
    ((Registrar*)g_exe_00cc1f5c)->reg((int)&g_exe_00bf8494, 0x0, 0x4, 0x0, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be04d0 _FUN_00be04d0 size=40
// RELOC: 0x19 DIR32 _g_exe_00bf84ac
// RELOC: 0x1e DIR32 _g_exe_00cc1f8c
// RELOC: 0x23 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be04d0() {
    ((Registrar*)g_exe_00cc1f8c)->reg((int)&g_exe_00bf84ac, 0x0, 0x4, 0x0, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0500 _FUN_00be0500 size=43
// RELOC: 0xb DIR32 _g_exe_00bf76f8
// RELOC: 0x1c DIR32 _g_exe_00bf84c8
// RELOC: 0x21 DIR32 _g_exe_00cc1fbc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0500() {
    ((Registrar*)g_exe_00cc1fbc)->reg((int)&g_exe_00bf84c8, 0x0, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf76f8, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0530 _FUN_00be0530 size=49
// RELOC: 0xb DIR32 _g_exe_00bf7758
// RELOC: 0x12 DIR32 _g_exe_00bf76e4
// RELOC: 0x1d DIR32 _g_exe_00cc2094
// RELOC: 0x22 DIR32 _g_exe_00bf84fc
// RELOC: 0x27 DIR32 _g_exe_00cc1fec
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0530() {
    ((Registrar*)g_exe_00cc1fec)->reg((int)&g_exe_00bf84fc, (int)&g_exe_00cc2094, 0x70, 0x0, 0x0, (int)&g_exe_00bf76e4, 0x1, (int)&g_exe_00bf7758, 0x6, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be05b0 _FUN_00be05b0 size=43
// RELOC: 0xb DIR32 _g_exe_00bf77e8
// RELOC: 0x1c DIR32 _g_exe_00bf851c
// RELOC: 0x21 DIR32 _g_exe_00cc2034
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be05b0() {
    ((Registrar*)g_exe_00cc2034)->reg((int)&g_exe_00bf851c, 0x0, 0x4, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf77e8, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be05e0 _FUN_00be05e0 size=46
// RELOC: 0xb DIR32 _g_exe_00bf7800
// RELOC: 0x1a DIR32 _g_exe_00cc2034
// RELOC: 0x1f DIR32 _g_exe_00bf8540
// RELOC: 0x24 DIR32 _g_exe_00cc2064
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be05e0() {
    ((Registrar*)g_exe_00cc2064)->reg((int)&g_exe_00bf8540, (int)&g_exe_00cc2034, 0x8, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7800, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0620 _FUN_00be0620 size=52
// RELOC: 0x7 DIR32 _g_exe_00bf7874
// RELOC: 0xe DIR32 _g_exe_00ca01c0
// RELOC: 0x15 DIR32 _g_exe_00bf7860
// RELOC: 0x20 DIR32 _g_exe_00cc267c
// RELOC: 0x25 DIR32 _g_exe_00bf8570
// RELOC: 0x2a DIR32 _g_exe_00cc2094
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0620() {
    ((Registrar*)g_exe_00cc2094)->reg((int)&g_exe_00bf8570, (int)&g_exe_00cc267c, 0x18, 0x0, 0x1, (int)&g_exe_00bf7860, 0x1, (int)&g_exe_00ca01c0, 0x2, (int)&g_exe_00bf7874, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0660 _FUN_00be0660 size=46
// RELOC: 0xb DIR32 _g_exe_00bf7880
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00bf8584
// RELOC: 0x24 DIR32 _g_exe_00cc20c4
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0660() {
    ((Registrar*)g_exe_00cc20c4)->reg((int)&g_exe_00bf8584, (int)&g_exe_00cc0a7c, 0x1c, 0x0, 0x1, 0x0, 0x0, (int)&g_exe_00bf7880, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be06d0 _FUN_00be06d0 size=46
// RELOC: 0xb DIR32 _g_exe_00bf78b0
// RELOC: 0x1a DIR32 _g_exe_00cc2184
// RELOC: 0x1f DIR32 _g_exe_00bf85c4
// RELOC: 0x24 DIR32 _g_exe_00cc210c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be06d0() {
    ((Registrar*)g_exe_00cc210c)->reg((int)&g_exe_00bf85c4, (int)&g_exe_00cc2184, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf78b0, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0700 _FUN_00be0700 size=46
// RELOC: 0xb DIR32 _g_exe_00bf7910
// RELOC: 0x1a DIR32 _g_exe_00cc210c
// RELOC: 0x1f DIR32 _g_exe_00bf85dc
// RELOC: 0x24 DIR32 _g_exe_00cc213c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0700() {
    ((Registrar*)g_exe_00cc213c)->reg((int)&g_exe_00bf85dc, (int)&g_exe_00cc210c, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7910, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0780 _FUN_00be0780 size=52
// RELOC: 0x7 DIR32 _g_exe_00bf7974
// RELOC: 0xe DIR32 _g_exe_00ca01f0
// RELOC: 0x15 DIR32 _g_exe_00bf7960
// RELOC: 0x20 DIR32 _g_exe_00cc267c
// RELOC: 0x25 DIR32 _g_exe_00bf8604
// RELOC: 0x2a DIR32 _g_exe_00cc2184
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0780() {
    ((Registrar*)g_exe_00cc2184)->reg((int)&g_exe_00bf8604, (int)&g_exe_00cc267c, 0x14, 0x0, 0x0, (int)&g_exe_00bf7960, 0x1, (int)&g_exe_00ca01f0, 0x1, (int)&g_exe_00bf7974, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be07c0 _FUN_00be07c0 size=46
// RELOC: 0xb DIR32 _g_exe_00bf797c
// RELOC: 0x1a DIR32 _g_exe_00cc23f4
// RELOC: 0x1f DIR32 _g_exe_00bf8614
// RELOC: 0x24 DIR32 _g_exe_00cc21b4
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be07c0() {
    ((Registrar*)g_exe_00cc21b4)->reg((int)&g_exe_00bf8614, (int)&g_exe_00cc23f4, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf797c, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0830 _FUN_00be0830 size=49
// RELOC: 0xb DIR32 _g_exe_00bf79c0
// RELOC: 0x12 DIR32 _g_exe_00bf79ac
// RELOC: 0x1d DIR32 _g_exe_00cc23f4
// RELOC: 0x22 DIR32 _g_exe_00bf8630
// RELOC: 0x27 DIR32 _g_exe_00cc21fc
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0830() {
    ((Registrar*)g_exe_00cc21fc)->reg((int)&g_exe_00bf8630, (int)&g_exe_00cc23f4, 0x40, 0x0, 0x0, (int)&g_exe_00bf79ac, 0x1, (int)&g_exe_00bf79c0, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be08b0 _FUN_00be08b0 size=46
// RELOC: 0xb DIR32 _g_exe_00bf79f0
// RELOC: 0x1a DIR32 _g_exe_00cc2424
// RELOC: 0x1f DIR32 _g_exe_00bf8654
// RELOC: 0x24 DIR32 _g_exe_00cc2244
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be08b0() {
    ((Registrar*)g_exe_00cc2244)->reg((int)&g_exe_00bf8654, (int)&g_exe_00cc2424, 0x60, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf79f0, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0920 _FUN_00be0920 size=46
// RELOC: 0xb DIR32 _g_exe_00bf7a08
// RELOC: 0x1a DIR32 _g_exe_00cc2424
// RELOC: 0x1f DIR32 _g_exe_00bf8688
// RELOC: 0x24 DIR32 _g_exe_00cc228c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0920() {
    ((Registrar*)g_exe_00cc228c)->reg((int)&g_exe_00bf8688, (int)&g_exe_00cc2424, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7a08, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0990 _FUN_00be0990 size=46
// RELOC: 0xb DIR32 _g_exe_00bf7a20
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00bf86bc
// RELOC: 0x24 DIR32 _g_exe_00cc22d4
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0990() {
    ((Registrar*)g_exe_00cc22d4)->reg((int)&g_exe_00bf86bc, (int)&g_exe_00cc0a7c, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7a20, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0a00 _FUN_00be0a00 size=52
// RELOC: 0x7 DIR32 _g_exe_00bf7a8c
// RELOC: 0xe DIR32 _g_exe_00bf7aa8
// RELOC: 0x15 DIR32 _g_exe_00bf7a78
// RELOC: 0x20 DIR32 _g_exe_00cc23f4
// RELOC: 0x25 DIR32 _g_exe_00bf86fc
// RELOC: 0x2a DIR32 _g_exe_00cc231c
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0a00() {
    ((Registrar*)g_exe_00cc231c)->reg((int)&g_exe_00bf86fc, (int)&g_exe_00cc23f4, 0x60, 0x0, 0x0, (int)&g_exe_00bf7a78, 0x1, (int)&g_exe_00bf7aa8, 0x6, (int)&g_exe_00bf7a8c, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0a80 _FUN_00be0a80 size=46
// RELOC: 0xb DIR32 _g_exe_00bf7b38
// RELOC: 0x1a DIR32 _g_exe_00cc23f4
// RELOC: 0x1f DIR32 _g_exe_00bf8724
// RELOC: 0x24 DIR32 _g_exe_00cc2364
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0a80() {
    ((Registrar*)g_exe_00cc2364)->reg((int)&g_exe_00bf8724, (int)&g_exe_00cc23f4, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7b38, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0b00 _FUN_00be0b00 size=49
// RELOC: 0x7 DIR32 _g_exe_00bf7b50
// RELOC: 0xe DIR32 _g_exe_00ca0208
// RELOC: 0x1d DIR32 _g_exe_00cc23f4
// RELOC: 0x22 DIR32 _g_exe_00bf8764
// RELOC: 0x27 DIR32 _g_exe_00cc23ac
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0b00() {
    ((Registrar*)g_exe_00cc23ac)->reg((int)&g_exe_00bf8764, (int)&g_exe_00cc23f4, 0x60, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00ca0208, 0x7, (int)&g_exe_00bf7b50, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0b80 _FUN_00be0b80 size=49
// RELOC: 0xb DIR32 _g_exe_00bf7b9c
// RELOC: 0x12 DIR32 _g_exe_00bf7b88
// RELOC: 0x1d DIR32 _g_exe_00cc24e4
// RELOC: 0x22 DIR32 _g_exe_00bf878c
// RELOC: 0x27 DIR32 _g_exe_00cc23f4
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0b80() {
    ((Registrar*)g_exe_00cc23f4)->reg((int)&g_exe_00bf878c, (int)&g_exe_00cc24e4, 0x14, 0x0, 0x0, (int)&g_exe_00bf7b88, 0x1, (int)&g_exe_00bf7b9c, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0bc0 _FUN_00be0bc0 size=46
// RELOC: 0xb DIR32 _g_exe_00bf7bb4
// RELOC: 0x1a DIR32 _g_exe_00cc23f4
// RELOC: 0x1f DIR32 _g_exe_00bf879c
// RELOC: 0x24 DIR32 _g_exe_00cc2424
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0bc0() {
    ((Registrar*)g_exe_00cc2424)->reg((int)&g_exe_00bf879c, (int)&g_exe_00cc23f4, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7bb4, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0bf0 _FUN_00be0bf0 size=49
// RELOC: 0x7 DIR32 _g_exe_00bf7be4
// RELOC: 0xe DIR32 _g_exe_00bf7bf8
// RELOC: 0x1d DIR32 _g_exe_00cc23f4
// RELOC: 0x22 DIR32 _g_exe_00bf87b8
// RELOC: 0x27 DIR32 _g_exe_00cc2454
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0bf0() {
    ((Registrar*)g_exe_00cc2454)->reg((int)&g_exe_00bf87b8, (int)&g_exe_00cc23f4, 0x50, 0x0, 0x1, 0x0, 0x0, (int)&g_exe_00bf7bf8, 0x5, (int)&g_exe_00bf7be4, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0c70 _FUN_00be0c70 size=49
// RELOC: 0xb DIR32 _g_exe_00bf7c70
// RELOC: 0x1d DIR32 _g_exe_00cc24e4
// RELOC: 0x22 DIR32 _g_exe_00bf87e0
// RELOC: 0x27 DIR32 _g_exe_00cc249c
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0c70() {
    ((Registrar*)g_exe_00cc249c)->reg((int)&g_exe_00bf87e0, (int)&g_exe_00cc24e4, 0xa0, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7c70, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0cf0 _FUN_00be0cf0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc267c
// RELOC: 0x1c DIR32 _g_exe_00bf880c
// RELOC: 0x21 DIR32 _g_exe_00cc24e4
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0cf0() {
    ((Registrar*)g_exe_00cc24e4)->reg((int)&g_exe_00bf880c, (int)&g_exe_00cc267c, 0x10, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0d20 _FUN_00be0d20 size=46
// RELOC: 0xb DIR32 _g_exe_00bf7ca0
// RELOC: 0x1a DIR32 _g_exe_00cc267c
// RELOC: 0x1f DIR32 _g_exe_00bf8820
// RELOC: 0x24 DIR32 _g_exe_00cc2514
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0d20() {
    ((Registrar*)g_exe_00cc2514)->reg((int)&g_exe_00bf8820, (int)&g_exe_00cc267c, 0x1c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7ca0, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0d90 _FUN_00be0d90 size=43
// RELOC: 0xb DIR32 _g_exe_00bf7cd0
// RELOC: 0x1c DIR32 _g_exe_00bf8838
// RELOC: 0x21 DIR32 _g_exe_00cc255c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0d90() {
    ((Registrar*)g_exe_00cc255c)->reg((int)&g_exe_00bf8838, 0x0, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7cd0, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0dc0 _FUN_00be0dc0 size=46
// RELOC: 0xb DIR32 _g_exe_00bf7d00
// RELOC: 0x1a DIR32 _g_exe_00cc267c
// RELOC: 0x1f DIR32 _g_exe_00bf8864
// RELOC: 0x24 DIR32 _g_exe_00cc258c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0dc0() {
    ((Registrar*)g_exe_00cc258c)->reg((int)&g_exe_00bf8864, (int)&g_exe_00cc267c, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7d00, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0e30 _FUN_00be0e30 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc267c
// RELOC: 0x1c DIR32 _g_exe_00bf888c
// RELOC: 0x21 DIR32 _g_exe_00cc25d4
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0e30() {
    ((Registrar*)g_exe_00cc25d4)->reg((int)&g_exe_00bf888c, (int)&g_exe_00cc267c, 0x10, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0e60 _FUN_00be0e60 size=46
// RELOC: 0xb DIR32 _g_exe_00bf7d30
// RELOC: 0x1a DIR32 _g_exe_00cc267c
// RELOC: 0x1f DIR32 _g_exe_00bf88a4
// RELOC: 0x24 DIR32 _g_exe_00cc2604
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0e60() {
    ((Registrar*)g_exe_00cc2604)->reg((int)&g_exe_00bf88a4, (int)&g_exe_00cc267c, 0x70, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7d30, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0ed0 _FUN_00be0ed0 size=40
// RELOC: 0x19 DIR32 _g_exe_00bf88cc
// RELOC: 0x1e DIR32 _g_exe_00cc264c
// RELOC: 0x23 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0ed0() {
    ((Registrar*)g_exe_00cc264c)->reg((int)&g_exe_00bf88cc, 0x0, 0x4, 0x0, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0f00 _FUN_00be0f00 size=46
// RELOC: 0xb DIR32 _g_exe_00bf7d90
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00bf88e8
// RELOC: 0x24 DIR32 _g_exe_00cc267c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0f00() {
    ((Registrar*)g_exe_00cc267c)->reg((int)&g_exe_00bf88e8, (int)&g_exe_00cc0a7c, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7d90, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0f30 _FUN_00be0f30 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc0a7c
// RELOC: 0x1c DIR32 _g_exe_00bf88f4
// RELOC: 0x21 DIR32 _g_exe_00cc26ac
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0f30() {
    ((Registrar*)g_exe_00cc26ac)->reg((int)&g_exe_00bf88f4, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0f60 _FUN_00be0f60 size=40
// RELOC: 0x19 DIR32 _g_exe_00bf8908
// RELOC: 0x1e DIR32 _g_exe_00cc26dc
// RELOC: 0x23 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0f60() {
    ((Registrar*)g_exe_00cc26dc)->reg((int)&g_exe_00bf8908, 0x0, 0x4, 0x0, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be0f90 _FUN_00be0f90 size=46
// RELOC: 0xb DIR32 _g_exe_00bf7dc0
// RELOC: 0x1a DIR32 _g_exe_00cc26dc
// RELOC: 0x1f DIR32 _g_exe_00bf891c
// RELOC: 0x24 DIR32 _g_exe_00cc270c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be0f90() {
    ((Registrar*)g_exe_00cc270c)->reg((int)&g_exe_00bf891c, (int)&g_exe_00cc26dc, 0x8, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7dc0, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1000 _FUN_00be1000 size=46
// RELOC: 0xb DIR32 _g_exe_00bf7dd8
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00bf8950
// RELOC: 0x24 DIR32 _g_exe_00cc2754
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1000() {
    ((Registrar*)g_exe_00cc2754)->reg((int)&g_exe_00bf8950, (int)&g_exe_00cc0a7c, 0x70, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf7dd8, 0x6, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1070 _FUN_00be1070 size=43
// RELOC: 0xf DIR32 _g_exe_00bf7eb8
// RELOC: 0x1c DIR32 _g_exe_00bf8970
// RELOC: 0x21 DIR32 _g_exe_00cc279c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1070() {
    ((Registrar*)g_exe_00cc279c)->reg((int)&g_exe_00bf8970, 0x0, 0x1, 0x0, 0x0, (int)&g_exe_00bf7eb8, 0x3, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be10a0 _FUN_00be10a0 size=43
// RELOC: 0xb DIR32 _g_exe_00bf8b68
// RELOC: 0x1c DIR32 _g_exe_00bf8e38
// RELOC: 0x21 DIR32 _g_exe_00cc27cc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be10a0() {
    ((Registrar*)g_exe_00cc27cc)->reg((int)&g_exe_00bf8e38, 0x0, 0x50, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf8b68, 0x8, 0x0, 0x0, 0x0, 0x4);
}

// FUNCTION: SpinTires.exe 0x00be10d0 _FUN_00be10d0 size=46
// RELOC: 0x7 DIR32 _g_exe_00bf8cb8
// RELOC: 0xe DIR32 _g_exe_00bf8c28
// RELOC: 0x1f DIR32 _g_exe_00bf8e74
// RELOC: 0x24 DIR32 _g_exe_00cc27fc
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be10d0() {
    ((Registrar*)g_exe_00cc27fc)->reg((int)&g_exe_00bf8e74, 0x0, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf8c28, 0x6, (int)&g_exe_00bf8cb8, 0x0, 0x0, 0x2);
}

// FUNCTION: SpinTires.exe 0x00be1100 _FUN_00be1100 size=43
// RELOC: 0xb DIR32 _g_exe_00bf8cd0
// RELOC: 0x1c DIR32 _g_exe_00bf8ec0
// RELOC: 0x21 DIR32 _g_exe_00cc282c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1100() {
    ((Registrar*)g_exe_00cc282c)->reg((int)&g_exe_00bf8ec0, 0x0, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf8cd0, 0x4, 0x0, 0x0, 0x0, 0x4);
}

// FUNCTION: SpinTires.exe 0x00be1150 _FUN_00be1150 size=55
// RELOC: 0x7 DIR32 _g_exe_00bf8d30
// RELOC: 0xe DIR32 _g_exe_00ca0568
// RELOC: 0x15 DIR32 _g_exe_00bf8b38
// RELOC: 0x23 DIR32 _g_exe_00cc2094
// RELOC: 0x28 DIR32 _g_exe_00bf8fe4
// RELOC: 0x2d DIR32 _g_exe_00cc285c
// RELOC: 0x32 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1150() {
    ((Registrar*)g_exe_00cc285c)->reg((int)&g_exe_00bf8fe4, (int)&g_exe_00cc2094, 0xe0, 0x0, 0x0, (int)&g_exe_00bf8b38, 0x1, (int)&g_exe_00ca0568, 0x16, (int)&g_exe_00bf8d30, 0x0, 0x0, 0xb);
}

// FUNCTION: SpinTires.exe 0x00be11d0 _FUN_00be11d0 size=49
// RELOC: 0x7 DIR32 _g_exe_00bf8b4c
// RELOC: 0xe DIR32 _g_exe_00bf8d90
// RELOC: 0x1d DIR32 _g_exe_00cc23f4
// RELOC: 0x22 DIR32 _g_exe_00bf9014
// RELOC: 0x27 DIR32 _g_exe_00cc28a4
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be11d0() {
    ((Registrar*)g_exe_00cc28a4)->reg((int)&g_exe_00bf9014, (int)&g_exe_00cc23f4, 0x70, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf8d90, 0x7, (int)&g_exe_00bf8b4c, 0x0, 0x0, 0x4);
}

// FUNCTION: SpinTires.exe 0x00be1250 _FUN_00be1250 size=46
// RELOC: 0xb DIR32 _g_exe_00bf9050
// RELOC: 0x1a DIR32 _g_exe_00cc2094
// RELOC: 0x1f DIR32 _g_exe_00bf90ec
// RELOC: 0x24 DIR32 _g_exe_00cc28ec
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1250() {
    ((Registrar*)g_exe_00cc28ec)->reg((int)&g_exe_00bf90ec, (int)&g_exe_00cc2094, 0x24, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf9050, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be12e0 _FUN_00be12e0 size=46
// RELOC: 0x7 DIR32 _g_exe_00bf93ec
// RELOC: 0xe DIR32 _g_exe_00ca0810
// RELOC: 0x1f DIR32 _g_exe_00bf9698
// RELOC: 0x24 DIR32 _g_exe_00cc2934
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be12e0() {
    ((Registrar*)g_exe_00cc2934)->reg((int)&g_exe_00bf9698, 0x0, 0x14, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00ca0810, 0x8, (int)&g_exe_00bf93ec, 0x0, 0x0, 0x2);
}

// FUNCTION: SpinTires.exe 0x00be1320 _FUN_00be1320 size=49
// RELOC: 0x7 DIR32 _g_exe_00bf940c
// RELOC: 0xe DIR32 _g_exe_00ca08d0
// RELOC: 0x1d DIR32 _g_exe_00cc2934
// RELOC: 0x22 DIR32 _g_exe_00bf96ec
// RELOC: 0x27 DIR32 _g_exe_00cc2964
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1320() {
    ((Registrar*)g_exe_00cc2964)->reg((int)&g_exe_00bf96ec, (int)&g_exe_00cc2934, 0x70, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00ca08d0, 0xb, (int)&g_exe_00bf940c, 0x0, 0x0, 0x3);
}

// FUNCTION: SpinTires.exe 0x00be1360 _FUN_00be1360 size=46
// RELOC: 0xb DIR32 _g_exe_00bf9478
// RELOC: 0x1a DIR32 _g_exe_00cc2934
// RELOC: 0x1f DIR32 _g_exe_00bf973c
// RELOC: 0x24 DIR32 _g_exe_00cc2994
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1360() {
    ((Registrar*)g_exe_00cc2994)->reg((int)&g_exe_00bf973c, (int)&g_exe_00cc2934, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf9478, 0x3, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be13a0 _FUN_00be13a0 size=55
// RELOC: 0x7 DIR32 _g_exe_00bf943c
// RELOC: 0xe DIR32 _g_exe_00ca09d8
// RELOC: 0x15 DIR32 _g_exe_00bf93b0
// RELOC: 0x23 DIR32 _g_exe_00cc2094
// RELOC: 0x28 DIR32 _g_exe_00bf97b0
// RELOC: 0x2d DIR32 _g_exe_00cc29c4
// RELOC: 0x32 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be13a0() {
    ((Registrar*)g_exe_00cc29c4)->reg((int)&g_exe_00bf97b0, (int)&g_exe_00cc2094, 0xf0, 0x0, 0x0, (int)&g_exe_00bf93b0, 0x3, (int)&g_exe_00ca09d8, 0xd, (int)&g_exe_00bf943c, 0x0, 0x0, 0x4);
}

// FUNCTION: SpinTires.exe 0x00be1420 _FUN_00be1420 size=46
// RELOC: 0xb DIR32 _g_exe_00bf94c0
// RELOC: 0x1a DIR32 _g_exe_00cc2034
// RELOC: 0x1f DIR32 _g_exe_00bf97e0
// RELOC: 0x24 DIR32 _g_exe_00cc2a0c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1420() {
    ((Registrar*)g_exe_00cc2a0c)->reg((int)&g_exe_00bf97e0, (int)&g_exe_00cc2034, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf94c0, 0x3, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be1450 _FUN_00be1450 size=46
// RELOC: 0xb DIR32 _g_exe_00bf9508
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00bf982c
// RELOC: 0x24 DIR32 _g_exe_00cc2a3c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1450() {
    ((Registrar*)g_exe_00cc2a3c)->reg((int)&g_exe_00bf982c, (int)&g_exe_00cc0a7c, 0x68, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf9508, 0x8, 0x0, 0x0, 0x0, 0x3);
}

// FUNCTION: SpinTires.exe 0x00be14c0 _FUN_00be14c0 size=46
// RELOC: 0xb DIR32 _g_exe_00bf95c8
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00bf9890
// RELOC: 0x24 DIR32 _g_exe_00cc2a84
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be14c0() {
    ((Registrar*)g_exe_00cc2a84)->reg((int)&g_exe_00bf9890, (int)&g_exe_00cc0a7c, 0x2c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf95c8, 0x3, 0x0, 0x0, 0x0, 0x2);
}

// FUNCTION: SpinTires.exe 0x00be1530 _FUN_00be1530 size=49
// RELOC: 0xb DIR32 _g_exe_00bf9610
// RELOC: 0x1d DIR32 _g_exe_00cc29c4
// RELOC: 0x22 DIR32 _g_exe_00bf98f4
// RELOC: 0x27 DIR32 _g_exe_00cc2acc
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1530() {
    ((Registrar*)g_exe_00cc2acc)->reg((int)&g_exe_00bf98f4, (int)&g_exe_00cc29c4, 0x110, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf9610, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be15b0 _FUN_00be15b0 size=49
// RELOC: 0xb DIR32 _g_exe_00bf9a90
// RELOC: 0x1d DIR32 _g_exe_00cc2bd4
// RELOC: 0x22 DIR32 _g_exe_00bf9db0
// RELOC: 0x27 DIR32 _g_exe_00cc2b14
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be15b0() {
    ((Registrar*)g_exe_00cc2b14)->reg((int)&g_exe_00bf9db0, (int)&g_exe_00cc2bd4, 0xa0, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf9a90, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1630 _FUN_00be1630 size=46
// RELOC: 0xb DIR32 _g_exe_00bf9af0
// RELOC: 0x1a DIR32 _g_exe_00cc2cdc
// RELOC: 0x1f DIR32 _g_exe_00bf9e00
// RELOC: 0x24 DIR32 _g_exe_00cc2b5c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1630() {
    ((Registrar*)g_exe_00cc2b5c)->reg((int)&g_exe_00bf9e00, (int)&g_exe_00cc2cdc, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf9af0, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be16a0 _FUN_00be16a0 size=43
// RELOC: 0xb DIR32 _g_exe_00bf9b70
// RELOC: 0x1c DIR32 _g_exe_00bf9e20
// RELOC: 0x21 DIR32 _g_exe_00cc2ba4
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be16a0() {
    ((Registrar*)g_exe_00cc2ba4)->reg((int)&g_exe_00bf9e20, 0x0, 0x14, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf9b70, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be16e0 _FUN_00be16e0 size=55
// RELOC: 0x7 DIR32 _g_exe_00bf9bb8
// RELOC: 0xe DIR32 _g_exe_00ca0b30
// RELOC: 0x15 DIR32 _g_exe_00bf9b58
// RELOC: 0x23 DIR32 _g_exe_00cc2cdc
// RELOC: 0x28 DIR32 _g_exe_00bf9ec4
// RELOC: 0x2d DIR32 _g_exe_00cc2bd4
// RELOC: 0x32 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be16e0() {
    ((Registrar*)g_exe_00cc2bd4)->reg((int)&g_exe_00bf9ec4, (int)&g_exe_00cc2cdc, 0x80, 0x0, 0x0, (int)&g_exe_00bf9b58, 0x1, (int)&g_exe_00ca0b30, 0xd, (int)&g_exe_00bf9bb8, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be1720 _FUN_00be1720 size=49
// RELOC: 0xb DIR32 _g_exe_00bf9bf0
// RELOC: 0x1d DIR32 _g_exe_00cc2bd4
// RELOC: 0x22 DIR32 _g_exe_00bf9ee0
// RELOC: 0x27 DIR32 _g_exe_00cc2c04
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1720() {
    ((Registrar*)g_exe_00cc2c04)->reg((int)&g_exe_00bf9ee0, (int)&g_exe_00cc2bd4, 0x90, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf9bf0, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be17a0 _FUN_00be17a0 size=46
// RELOC: 0xb DIR32 _g_exe_00bf9c20
// RELOC: 0x1a DIR32 _g_exe_00cc2184
// RELOC: 0x1f DIR32 _g_exe_00bf9f28
// RELOC: 0x24 DIR32 _g_exe_00cc2c4c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be17a0() {
    ((Registrar*)g_exe_00cc2c4c)->reg((int)&g_exe_00bf9f28, (int)&g_exe_00cc2184, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf9c20, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1810 _FUN_00be1810 size=46
// RELOC: 0xb DIR32 _g_exe_00bf9c80
// RELOC: 0x1a DIR32 _g_exe_00cc2094
// RELOC: 0x1f DIR32 _g_exe_00bf9f74
// RELOC: 0x24 DIR32 _g_exe_00cc2c94
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1810() {
    ((Registrar*)g_exe_00cc2c94)->reg((int)&g_exe_00bf9f74, (int)&g_exe_00cc2094, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bf9c80, 0x5, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1880 _FUN_00be1880 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc267c
// RELOC: 0x1c DIR32 _g_exe_00bf9fbc
// RELOC: 0x21 DIR32 _g_exe_00cc2cdc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1880() {
    ((Registrar*)g_exe_00cc2cdc)->reg((int)&g_exe_00bf9fbc, (int)&g_exe_00cc267c, 0x10, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be18b0 _FUN_00be18b0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc2d84
// RELOC: 0x1c DIR32 _g_exe_00bfa1f0
// RELOC: 0x21 DIR32 _g_exe_00cc2d0c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be18b0() {
    ((Registrar*)g_exe_00cc2d0c)->reg((int)&g_exe_00bfa1f0, (int)&g_exe_00cc2d84, 0x60, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1940 _FUN_00be1940 size=46
// RELOC: 0x7 DIR32 _g_exe_00bfa090
// RELOC: 0xe DIR32 _g_exe_00ca0d08
// RELOC: 0x1f DIR32 _g_exe_00bfa228
// RELOC: 0x24 DIR32 _g_exe_00cc2d54
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1940() {
    ((Registrar*)g_exe_00cc2d54)->reg((int)&g_exe_00bfa228, 0x0, 0x38, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00ca0d08, 0xf, (int)&g_exe_00bfa090, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1980 _FUN_00be1980 size=52
// RELOC: 0x7 DIR32 _g_exe_00bfa0d0
// RELOC: 0xe DIR32 _g_exe_00ca0e70
// RELOC: 0x15 DIR32 _g_exe_00bfa068
// RELOC: 0x20 DIR32 _g_exe_00cc2094
// RELOC: 0x25 DIR32 _g_exe_00bfa254
// RELOC: 0x2a DIR32 _g_exe_00cc2d84
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1980() {
    ((Registrar*)g_exe_00cc2d84)->reg((int)&g_exe_00bfa254, (int)&g_exe_00cc2094, 0x60, 0x0, 0x0, (int)&g_exe_00bfa068, 0x2, (int)&g_exe_00ca0e70, 0x7, (int)&g_exe_00bfa0d0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1a00 _FUN_00be1a00 size=46
// RELOC: 0xb DIR32 _g_exe_00bfa0f0
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00bfa274
// RELOC: 0x24 DIR32 _g_exe_00cc2dcc
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1a00() {
    ((Registrar*)g_exe_00cc2dcc)->reg((int)&g_exe_00bfa274, (int)&g_exe_00cc0a7c, 0x50, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfa0f0, 0x6, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1a70 _FUN_00be1a70 size=46
// RELOC: 0xb DIR32 _g_exe_00bfa180
// RELOC: 0x1a DIR32 _g_exe_00cc2d84
// RELOC: 0x1f DIR32 _g_exe_00bfa2c0
// RELOC: 0x24 DIR32 _g_exe_00cc2e14
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1a70() {
    ((Registrar*)g_exe_00cc2e14)->reg((int)&g_exe_00bfa2c0, (int)&g_exe_00cc2d84, 0x70, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfa180, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1ae0 _FUN_00be1ae0 size=46
// RELOC: 0x7 DIR32 _g_exe_00bfa350
// RELOC: 0xe DIR32 _g_exe_00bfa2f0
// RELOC: 0x1f DIR32 _g_exe_00bfa3cc
// RELOC: 0x24 DIR32 _g_exe_00cc2e5c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1ae0() {
    ((Registrar*)g_exe_00cc2e5c)->reg((int)&g_exe_00bfa3cc, 0x0, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfa2f0, 0x4, (int)&g_exe_00bfa350, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1b20 _FUN_00be1b20 size=49
// RELOC: 0x7 DIR32 _g_exe_00bfa360
// RELOC: 0xe DIR32 _g_exe_00ca0f90
// RELOC: 0x1d DIR32 _g_exe_00cc2094
// RELOC: 0x22 DIR32 _g_exe_00bfa408
// RELOC: 0x27 DIR32 _g_exe_00cc2e8c
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1b20() {
    ((Registrar*)g_exe_00cc2e8c)->reg((int)&g_exe_00bfa408, (int)&g_exe_00cc2094, 0x44, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00ca0f90, 0x5, (int)&g_exe_00bfa360, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1c10 _FUN_00be1c10 size=46
// RELOC: 0xb DIR32 _g_exe_00ca2170
// RELOC: 0x12 DIR32 _g_exe_00bfc810
// RELOC: 0x1f DIR32 _g_exe_00bfd258
// RELOC: 0x24 DIR32 _g_exe_00cc495c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1c10() {
    ((Registrar*)g_exe_00cc495c)->reg((int)&g_exe_00bfd258, 0x0, 0x2, 0x0, 0x0, (int)&g_exe_00bfc810, 0x3, (int)&g_exe_00ca2170, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1c40 _FUN_00be1c40 size=49
// RELOC: 0x7 DIR32 _g_exe_00bfc8b0
// RELOC: 0xe DIR32 _g_exe_00bfc868
// RELOC: 0x1d DIR32 _g_exe_00cc495c
// RELOC: 0x22 DIR32 _g_exe_00bfd280
// RELOC: 0x27 DIR32 _g_exe_00cc486c
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1c40() {
    ((Registrar*)g_exe_00cc486c)->reg((int)&g_exe_00bfd280, (int)&g_exe_00cc495c, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfc868, 0x3, (int)&g_exe_00bfc8b0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be1c80 _FUN_00be1c80 size=46
// RELOC: 0xb DIR32 _g_exe_00bfc8c0
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd2b8
// RELOC: 0x24 DIR32 _g_exe_00cc447c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1c80() {
    ((Registrar*)g_exe_00cc447c)->reg((int)&g_exe_00bfd2b8, (int)&g_exe_00cc495c, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfc8c0, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1cb0 _FUN_00be1cb0 size=43
// RELOC: 0xb DIR32 _g_exe_00bfc8f0
// RELOC: 0x1c DIR32 _g_exe_00bfd2ec
// RELOC: 0x21 DIR32 _g_exe_00cc489c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1cb0() {
    ((Registrar*)g_exe_00cc489c)->reg((int)&g_exe_00bfd2ec, 0x0, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfc8f0, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1ce0 _FUN_00be1ce0 size=46
// RELOC: 0xb DIR32 _g_exe_00bfc908
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd30c
// RELOC: 0x24 DIR32 _g_exe_00cc47ac
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1ce0() {
    ((Registrar*)g_exe_00cc47ac)->reg((int)&g_exe_00bfd30c, (int)&g_exe_00cc495c, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfc908, 0x8, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1d50 _FUN_00be1d50 size=49
// RELOC: 0x7 DIR32 _g_exe_00ca1d48
// RELOC: 0xe DIR32 _g_exe_00ca20f8
// RELOC: 0x1d DIR32 _g_exe_00cc495c
// RELOC: 0x22 DIR32 _g_exe_00bfd394
// RELOC: 0x27 DIR32 _g_exe_00cc45cc
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1d50() {
    ((Registrar*)g_exe_00cc45cc)->reg((int)&g_exe_00bfd394, (int)&g_exe_00cc495c, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00ca20f8, 0x5, (int)&g_exe_00ca1d48, 0x0, 0x0, 0x3);
}

// FUNCTION: SpinTires.exe 0x00be1d90 _FUN_00be1d90 size=46
// RELOC: 0xb DIR32 _g_exe_00bfc9c8
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd3d0
// RELOC: 0x24 DIR32 _g_exe_00cc4a7c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1d90() {
    ((Registrar*)g_exe_00cc4a7c)->reg((int)&g_exe_00bfd3d0, (int)&g_exe_00cc495c, 0x8, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfc9c8, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1dc0 _FUN_00be1dc0 size=49
// RELOC: 0xb DIR32 _g_exe_00bfc9e0
// RELOC: 0x1d DIR32 _g_exe_00cc495c
// RELOC: 0x22 DIR32 _g_exe_00bfd410
// RELOC: 0x27 DIR32 _g_exe_00cc471c
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1dc0() {
    ((Registrar*)g_exe_00cc471c)->reg((int)&g_exe_00bfd410, (int)&g_exe_00cc495c, 0x90, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfc9e0, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1e00 _FUN_00be1e00 size=46
// RELOC: 0xb DIR32 _g_exe_00bfca10
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd45c
// RELOC: 0x24 DIR32 _g_exe_00cc4a4c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1e00() {
    ((Registrar*)g_exe_00cc4a4c)->reg((int)&g_exe_00bfd45c, (int)&g_exe_00cc495c, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfca10, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1e30 _FUN_00be1e30 size=46
// RELOC: 0xb DIR32 _g_exe_00bfca40
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd4ac
// RELOC: 0x24 DIR32 _g_exe_00cc44ac
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1e30() {
    ((Registrar*)g_exe_00cc44ac)->reg((int)&g_exe_00bfd4ac, (int)&g_exe_00cc495c, 0x70, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfca40, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1e60 _FUN_00be1e60 size=46
// RELOC: 0xb DIR32 _g_exe_00bfca70
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd4f4
// RELOC: 0x24 DIR32 _g_exe_00cc498c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1e60() {
    ((Registrar*)g_exe_00cc498c)->reg((int)&g_exe_00bfd4f4, (int)&g_exe_00cc495c, 0x4, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfca70, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1e90 _FUN_00be1e90 size=46
// RELOC: 0xb DIR32 _g_exe_00bfca88
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd538
// RELOC: 0x24 DIR32 _g_exe_00cc441c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1e90() {
    ((Registrar*)g_exe_00cc441c)->reg((int)&g_exe_00bfd538, (int)&g_exe_00cc495c, 0x4, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfca88, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1ec0 _FUN_00be1ec0 size=46
// RELOC: 0xb DIR32 _g_exe_00bfcaa0
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd568
// RELOC: 0x24 DIR32 _g_exe_00cc48cc
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1ec0() {
    ((Registrar*)g_exe_00cc48cc)->reg((int)&g_exe_00bfd568, (int)&g_exe_00cc495c, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfcaa0, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1ef0 _FUN_00be1ef0 size=46
// RELOC: 0xb DIR32 _g_exe_00bfcae8
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd5a0
// RELOC: 0x24 DIR32 _g_exe_00cc49ec
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1ef0() {
    ((Registrar*)g_exe_00cc49ec)->reg((int)&g_exe_00bfd5a0, (int)&g_exe_00cc495c, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfcae8, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1f20 _FUN_00be1f20 size=46
// RELOC: 0xb DIR32 _g_exe_00bfcb30
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd5d8
// RELOC: 0x24 DIR32 _g_exe_00cc47dc
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1f20() {
    ((Registrar*)g_exe_00cc47dc)->reg((int)&g_exe_00bfd5d8, (int)&g_exe_00cc495c, 0x4, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfcb30, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1f50 _FUN_00be1f50 size=46
// RELOC: 0xb DIR32 _g_exe_00bfcb48
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd608
// RELOC: 0x24 DIR32 _g_exe_00cc48fc
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1f50() {
    ((Registrar*)g_exe_00cc48fc)->reg((int)&g_exe_00bfd608, (int)&g_exe_00cc495c, 0x4, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfcb48, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1f80 _FUN_00be1f80 size=49
// RELOC: 0x7 DIR32 _g_exe_00bfcbf0
// RELOC: 0xe DIR32 _g_exe_00bfcb78
// RELOC: 0x1d DIR32 _g_exe_00cc495c
// RELOC: 0x22 DIR32 _g_exe_00bfd638
// RELOC: 0x27 DIR32 _g_exe_00cc474c
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1f80() {
    ((Registrar*)g_exe_00cc474c)->reg((int)&g_exe_00bfd638, (int)&g_exe_00cc495c, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfcb78, 0x5, (int)&g_exe_00bfcbf0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be1fc0 _FUN_00be1fc0 size=49
// RELOC: 0x7 DIR32 _g_exe_00bfc84c
// RELOC: 0xe DIR32 _g_exe_00bfcc08
// RELOC: 0x1d DIR32 _g_exe_00cc495c
// RELOC: 0x22 DIR32 _g_exe_00bfd670
// RELOC: 0x27 DIR32 _g_exe_00cc45fc
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be1fc0() {
    ((Registrar*)g_exe_00cc45fc)->reg((int)&g_exe_00bfd670, (int)&g_exe_00cc495c, 0x14, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfcc08, 0x6, (int)&g_exe_00bfc84c, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2010 _FUN_00be2010 size=52
// RELOC: 0x7 DIR32 _g_exe_00bfccbc
// RELOC: 0xe DIR32 _g_exe_00ca2038
// RELOC: 0x15 DIR32 _g_exe_00bfcca8
// RELOC: 0x20 DIR32 _g_exe_00cc495c
// RELOC: 0x25 DIR32 _g_exe_00bfd6c4
// RELOC: 0x2a DIR32 _g_exe_00cc477c
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2010() {
    ((Registrar*)g_exe_00cc477c)->reg((int)&g_exe_00bfd6c4, (int)&g_exe_00cc495c, 0x14, 0x0, 0x0, (int)&g_exe_00bfcca8, 0x1, (int)&g_exe_00ca2038, 0x8, (int)&g_exe_00bfccbc, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2050 _FUN_00be2050 size=46
// RELOC: 0xb DIR32 _g_exe_00bfcce8
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd6fc
// RELOC: 0x24 DIR32 _g_exe_00cc44dc
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2050() {
    ((Registrar*)g_exe_00cc44dc)->reg((int)&g_exe_00bfd6fc, (int)&g_exe_00cc495c, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfcce8, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2080 _FUN_00be2080 size=46
// RELOC: 0xb DIR32 _g_exe_00bfcd48
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd73c
// RELOC: 0x24 DIR32 _g_exe_00cc46bc
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2080() {
    ((Registrar*)g_exe_00cc46bc)->reg((int)&g_exe_00bfd73c, (int)&g_exe_00cc495c, 0x14, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfcd48, 0x7, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be20b0 _FUN_00be20b0 size=46
// RELOC: 0xb DIR32 _g_exe_00bfcdf0
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd774
// RELOC: 0x24 DIR32 _g_exe_00cc492c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be20b0() {
    ((Registrar*)g_exe_00cc492c)->reg((int)&g_exe_00bfd774, (int)&g_exe_00cc495c, 0x50, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfcdf0, 0x5, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be20e0 _FUN_00be20e0 size=46
// RELOC: 0xb DIR32 _g_exe_00bfce68
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd7b4
// RELOC: 0x24 DIR32 _g_exe_00cc459c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be20e0() {
    ((Registrar*)g_exe_00cc459c)->reg((int)&g_exe_00bfd7b4, (int)&g_exe_00cc495c, 0x8, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfce68, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2110 _FUN_00be2110 size=46
// RELOC: 0xb DIR32 _g_exe_00bfceb0
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd7f4
// RELOC: 0x24 DIR32 _g_exe_00cc468c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2110() {
    ((Registrar*)g_exe_00cc468c)->reg((int)&g_exe_00bfd7f4, (int)&g_exe_00cc495c, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfceb0, 0x6, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2140 _FUN_00be2140 size=46
// RELOC: 0xb DIR32 _g_exe_00bfcf40
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd82c
// RELOC: 0x24 DIR32 _g_exe_00cc462c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2140() {
    ((Registrar*)g_exe_00cc462c)->reg((int)&g_exe_00bfd82c, (int)&g_exe_00cc495c, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfcf40, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2170 _FUN_00be2170 size=46
// RELOC: 0xb DIR32 _g_exe_00bfcfa0
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd860
// RELOC: 0x24 DIR32 _g_exe_00cc4a1c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2170() {
    ((Registrar*)g_exe_00cc4a1c)->reg((int)&g_exe_00bfd860, (int)&g_exe_00cc495c, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfcfa0, 0x5, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be21a0 _FUN_00be21a0 size=46
// RELOC: 0xb DIR32 _g_exe_00bfd018
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd8a0
// RELOC: 0x24 DIR32 _g_exe_00cc465c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be21a0() {
    ((Registrar*)g_exe_00cc465c)->reg((int)&g_exe_00bfd8a0, (int)&g_exe_00cc495c, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfd018, 0x6, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be21d0 _FUN_00be21d0 size=46
// RELOC: 0xb DIR32 _g_exe_00bfd0a8
// RELOC: 0x1a DIR32 _g_exe_00cc495c
// RELOC: 0x1f DIR32 _g_exe_00bfd8d8
// RELOC: 0x24 DIR32 _g_exe_00cc444c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be21d0() {
    ((Registrar*)g_exe_00cc444c)->reg((int)&g_exe_00bfd8d8, (int)&g_exe_00cc495c, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfd0a8, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2200 _FUN_00be2200 size=46
// RELOC: 0xb DIR32 _g_exe_00bfd108
// RELOC: 0x1a DIR32 _g_exe_00cc444c
// RELOC: 0x1f DIR32 _g_exe_00bfd910
// RELOC: 0x24 DIR32 _g_exe_00cc450c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2200() {
    ((Registrar*)g_exe_00cc450c)->reg((int)&g_exe_00bfd910, (int)&g_exe_00cc444c, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfd108, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2230 _FUN_00be2230 size=46
// RELOC: 0xb DIR32 _g_exe_00bfd138
// RELOC: 0x1a DIR32 _g_exe_00cc444c
// RELOC: 0x1f DIR32 _g_exe_00bfd960
// RELOC: 0x24 DIR32 _g_exe_00cc49bc
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2230() {
    ((Registrar*)g_exe_00cc49bc)->reg((int)&g_exe_00bfd960, (int)&g_exe_00cc444c, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfd138, 0x2, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be2260 _FUN_00be2260 size=46
// RELOC: 0xb DIR32 _g_exe_00bfd168
// RELOC: 0x1a DIR32 _g_exe_00cc444c
// RELOC: 0x1f DIR32 _g_exe_00bfd9b0
// RELOC: 0x24 DIR32 _g_exe_00cc456c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2260() {
    ((Registrar*)g_exe_00cc456c)->reg((int)&g_exe_00bfd9b0, (int)&g_exe_00cc444c, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfd168, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2290 _FUN_00be2290 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc444c
// RELOC: 0x1c DIR32 _g_exe_00bfda10
// RELOC: 0x21 DIR32 _g_exe_00cc483c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2290() {
    ((Registrar*)g_exe_00cc483c)->reg((int)&g_exe_00bfda10, (int)&g_exe_00cc444c, 0x20, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be22c0 _FUN_00be22c0 size=46
// RELOC: 0xb DIR32 _g_exe_00bfd198
// RELOC: 0x1a DIR32 _g_exe_00cc444c
// RELOC: 0x1f DIR32 _g_exe_00bfda64
// RELOC: 0x24 DIR32 _g_exe_00cc480c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be22c0() {
    ((Registrar*)g_exe_00cc480c)->reg((int)&g_exe_00bfda64, (int)&g_exe_00cc444c, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfd198, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be22f0 _FUN_00be22f0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc444c
// RELOC: 0x1c DIR32 _g_exe_00bfdab4
// RELOC: 0x21 DIR32 _g_exe_00cc453c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be22f0() {
    ((Registrar*)g_exe_00cc453c)->reg((int)&g_exe_00bfdab4, (int)&g_exe_00cc444c, 0x20, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2320 _FUN_00be2320 size=43
// RELOC: 0xb DIR32 _g_exe_00bfd1b0
// RELOC: 0x1c DIR32 _g_exe_00bfdaf8
// RELOC: 0x21 DIR32 _g_exe_00cc46ec
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2320() {
    ((Registrar*)g_exe_00cc46ec)->reg((int)&g_exe_00bfdaf8, 0x0, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00bfd1b0, 0x7, 0x0, 0x0, 0x0, 0x2);
}

// FUNCTION: SpinTires.exe 0x00be2350 _FUN_00be2350 size=52
// RELOC: 0x5 DIR32 _g_exe_00c00544
// RELOC: 0xa DIR32 _g_exe_00c005b8
// RELOC: 0x11 DIR32 _g_exe_00c00558
// RELOC: 0x20 DIR32 _g_exe_00cc0a7c
// RELOC: 0x25 DIR32 _g_exe_00c034a4
// RELOC: 0x2a DIR32 _g_exe_00cc4ab0
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2350() {
    ((Registrar*)g_exe_00cc4ab0)->reg((int)&g_exe_00c034a4, (int)&g_exe_00cc0a7c, 0x18, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00558, 0x4, (int)&g_exe_00c005b8, (int)&g_exe_00c00544, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2390 _FUN_00be2390 size=46
// RELOC: 0xb DIR32 _g_exe_00c005c8
// RELOC: 0x1a DIR32 _g_exe_00cc4ab0
// RELOC: 0x1f DIR32 _g_exe_00c034b0
// RELOC: 0x24 DIR32 _g_exe_00cc4ae0
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2390() {
    ((Registrar*)g_exe_00cc4ae0)->reg((int)&g_exe_00c034b0, (int)&g_exe_00cc4ab0, 0x24, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c005c8, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be23c0 _FUN_00be23c0 size=46
// RELOC: 0xb DIR32 _g_exe_00c00620
// RELOC: 0x1a DIR32 _g_exe_00cc4ab0
// RELOC: 0x1f DIR32 _g_exe_00c034d8
// RELOC: 0x24 DIR32 _g_exe_00cc4b10
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be23c0() {
    ((Registrar*)g_exe_00cc4b10)->reg((int)&g_exe_00c034d8, (int)&g_exe_00cc4ab0, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00620, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be23f0 _FUN_00be23f0 size=46
// RELOC: 0xb DIR32 _g_exe_00c00658
// RELOC: 0x1a DIR32 _g_exe_00cc4ab0
// RELOC: 0x1f DIR32 _g_exe_00c034e8
// RELOC: 0x24 DIR32 _g_exe_00cc4b40
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be23f0() {
    ((Registrar*)g_exe_00cc4b40)->reg((int)&g_exe_00c034e8, (int)&g_exe_00cc4ab0, 0x1c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00658, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2420 _FUN_00be2420 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc4be8
// RELOC: 0x1c DIR32 _g_exe_00c034f8
// RELOC: 0x21 DIR32 _g_exe_00cc4b70
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2420() {
    ((Registrar*)g_exe_00cc4b70)->reg((int)&g_exe_00c034f8, (int)&g_exe_00cc4be8, 0x44, 0x0, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2490 _FUN_00be2490 size=43
// RELOC: 0xb DIR32 _g_exe_00c00670
// RELOC: 0x1c DIR32 _g_exe_00c03538
// RELOC: 0x21 DIR32 _g_exe_00cc4bb8
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2490() {
    ((Registrar*)g_exe_00cc4bb8)->reg((int)&g_exe_00c03538, 0x0, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00670, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be24c0 _FUN_00be24c0 size=46
// RELOC: 0xb DIR32 _g_exe_00c006b8
// RELOC: 0x1a DIR32 _g_exe_00cc1efc
// RELOC: 0x1f DIR32 _g_exe_00c035a4
// RELOC: 0x24 DIR32 _g_exe_00cc4be8
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be24c0() {
    ((Registrar*)g_exe_00cc4be8)->reg((int)&g_exe_00c035a4, (int)&g_exe_00cc1efc, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c006b8, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2540 _FUN_00be2540 size=49
// RELOC: 0x7 DIR32 _g_exe_00c00724
// RELOC: 0xe DIR32 _g_exe_00ca2830
// RELOC: 0x15 DIR32 _g_exe_00c00710
// RELOC: 0x22 DIR32 _g_exe_00c035d4
// RELOC: 0x27 DIR32 _g_exe_00cc4c30
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2540() {
    ((Registrar*)g_exe_00cc4c30)->reg((int)&g_exe_00c035d4, 0x0, 0xc, 0x0, 0x0, (int)&g_exe_00c00710, 0x1, (int)&g_exe_00ca2830, 0x4, (int)&g_exe_00c00724, 0x0, 0x0, 0x2);
}

// FUNCTION: SpinTires.exe 0x00be2580 _FUN_00be2580 size=43
// RELOC: 0xb DIR32 _g_exe_00c00734
// RELOC: 0x1c DIR32 _g_exe_00c035f0
// RELOC: 0x21 DIR32 _g_exe_00cc4c60
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2580() {
    ((Registrar*)g_exe_00cc4c60)->reg((int)&g_exe_00c035f0, 0x0, 0x8, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00734, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be25b0 _FUN_00be25b0 size=43
// RELOC: 0xb DIR32 _g_exe_00c00760
// RELOC: 0x1c DIR32 _g_exe_00c03618
// RELOC: 0x21 DIR32 _g_exe_00cc4c90
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be25b0() {
    ((Registrar*)g_exe_00cc4c90)->reg((int)&g_exe_00c03618, 0x0, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00760, 0x3, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be25e0 _FUN_00be25e0 size=43
// RELOC: 0xb DIR32 _g_exe_00c007a8
// RELOC: 0x1c DIR32 _g_exe_00c03634
// RELOC: 0x21 DIR32 _g_exe_00cc4cc0
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be25e0() {
    ((Registrar*)g_exe_00cc4cc0)->reg((int)&g_exe_00c03634, 0x0, 0x50, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c007a8, 0x3, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be2610 _FUN_00be2610 size=46
// RELOC: 0xb DIR32 _g_exe_00c007f0
// RELOC: 0x1a DIR32 _g_exe_00cc5878
// RELOC: 0x1f DIR32 _g_exe_00c03680
// RELOC: 0x24 DIR32 _g_exe_00cc4cf0
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2610() {
    ((Registrar*)g_exe_00cc4cf0)->reg((int)&g_exe_00c03680, (int)&g_exe_00cc5878, 0x60, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c007f0, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2680 _FUN_00be2680 size=46
// RELOC: 0xb DIR32 _g_exe_00c00808
// RELOC: 0x1f DIR32 _g_exe_00c036c0
// RELOC: 0x24 DIR32 _g_exe_00cc4d38
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2680() {
    ((Registrar*)g_exe_00cc4d38)->reg((int)&g_exe_00c036c0, 0x0, 0xa0, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00808, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be26b0 _FUN_00be26b0 size=49
// RELOC: 0xb DIR32 _g_exe_00c00838
// RELOC: 0x1d DIR32 _g_exe_00cc5878
// RELOC: 0x22 DIR32 _g_exe_00c03704
// RELOC: 0x27 DIR32 _g_exe_00cc4d68
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be26b0() {
    ((Registrar*)g_exe_00cc4d68)->reg((int)&g_exe_00c03704, (int)&g_exe_00cc5878, 0xb0, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00838, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2730 _FUN_00be2730 size=49
// RELOC: 0xb DIR32 _g_exe_00c00858
// RELOC: 0x12 DIR32 _g_exe_00c0074c
// RELOC: 0x22 DIR32 _g_exe_00c0373c
// RELOC: 0x27 DIR32 _g_exe_00cc4db0
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2730() {
    ((Registrar*)g_exe_00cc4db0)->reg((int)&g_exe_00c0373c, 0x0, 0xc0, 0x0, 0x0, (int)&g_exe_00c0074c, 0x1, (int)&g_exe_00c00858, 0x4, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be2770 _FUN_00be2770 size=49
// RELOC: 0xb DIR32 _g_exe_00c008b8
// RELOC: 0x1d DIR32 _g_exe_00cc5878
// RELOC: 0x22 DIR32 _g_exe_00c03778
// RELOC: 0x27 DIR32 _g_exe_00cc4de0
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2770() {
    ((Registrar*)g_exe_00cc4de0)->reg((int)&g_exe_00c03778, (int)&g_exe_00cc5878, 0xd0, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c008b8, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be27f0 _FUN_00be27f0 size=49
// RELOC: 0xb DIR32 _g_exe_00c00910
// RELOC: 0x12 DIR32 _g_exe_00c008e8
// RELOC: 0x22 DIR32 _g_exe_00c037a8
// RELOC: 0x27 DIR32 _g_exe_00cc4e28
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be27f0() {
    ((Registrar*)g_exe_00cc4e28)->reg((int)&g_exe_00c037a8, 0x0, 0xf0, 0x0, 0x0, (int)&g_exe_00c008e8, 0x1, (int)&g_exe_00c00910, 0x7, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be2830 _FUN_00be2830 size=49
// RELOC: 0xb DIR32 _g_exe_00c009b8
// RELOC: 0x1d DIR32 _g_exe_00cc5878
// RELOC: 0x22 DIR32 _g_exe_00c037f4
// RELOC: 0x27 DIR32 _g_exe_00cc4e58
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2830() {
    ((Registrar*)g_exe_00cc4e58)->reg((int)&g_exe_00c037f4, (int)&g_exe_00cc5878, 0x100, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c009b8, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be28b0 _FUN_00be28b0 size=46
// RELOC: 0xb DIR32 _g_exe_00c009d0
// RELOC: 0x1a DIR32 _g_exe_00cc4ee8
// RELOC: 0x1f DIR32 _g_exe_00c03834
// RELOC: 0x24 DIR32 _g_exe_00cc4ea0
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be28b0() {
    ((Registrar*)g_exe_00cc4ea0)->reg((int)&g_exe_00c03834, (int)&g_exe_00cc4ee8, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c009d0, 0x5, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2920 _FUN_00be2920 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc0a7c
// RELOC: 0x1c DIR32 _g_exe_00c0386c
// RELOC: 0x21 DIR32 _g_exe_00cc4ee8
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2920() {
    ((Registrar*)g_exe_00cc4ee8)->reg((int)&g_exe_00c0386c, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2960 _FUN_00be2960 size=52
// RELOC: 0xb DIR32 _g_exe_00ca2890
// RELOC: 0x12 DIR32 _g_exe_00c008fc
// RELOC: 0x20 DIR32 _g_exe_00cc5878
// RELOC: 0x25 DIR32 _g_exe_00c03890
// RELOC: 0x2a DIR32 _g_exe_00cc4f18
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2960() {
    ((Registrar*)g_exe_00cc4f18)->reg((int)&g_exe_00c03890, (int)&g_exe_00cc5878, 0xb0, 0x0, 0x0, (int)&g_exe_00c008fc, 0x1, (int)&g_exe_00ca2890, 0x5, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be29e0 _FUN_00be29e0 size=46
// RELOC: 0xb DIR32 _g_exe_00c00a70
// RELOC: 0x1f DIR32 _g_exe_00c038d0
// RELOC: 0x24 DIR32 _g_exe_00cc4f60
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be29e0() {
    ((Registrar*)g_exe_00cc4f60)->reg((int)&g_exe_00c038d0, 0x0, 0xa0, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00a70, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2a10 _FUN_00be2a10 size=49
// RELOC: 0xb DIR32 _g_exe_00c00aa0
// RELOC: 0x1d DIR32 _g_exe_00cc5878
// RELOC: 0x22 DIR32 _g_exe_00c0391c
// RELOC: 0x27 DIR32 _g_exe_00cc4f90
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2a10() {
    ((Registrar*)g_exe_00cc4f90)->reg((int)&g_exe_00c0391c, (int)&g_exe_00cc5878, 0xb0, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00aa0, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2a90 _FUN_00be2a90 size=49
// RELOC: 0xb DIR32 _g_exe_00c00af0
// RELOC: 0x12 DIR32 _g_exe_00c00ac8
// RELOC: 0x22 DIR32 _g_exe_00c0395c
// RELOC: 0x27 DIR32 _g_exe_00cc4fd8
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2a90() {
    ((Registrar*)g_exe_00cc4fd8)->reg((int)&g_exe_00c0395c, 0x0, 0xc0, 0x0, 0x0, (int)&g_exe_00c00ac8, 0x1, (int)&g_exe_00c00af0, 0x7, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2ad0 _FUN_00be2ad0 size=49
// RELOC: 0xb DIR32 _g_exe_00c00b98
// RELOC: 0x1d DIR32 _g_exe_00cc5878
// RELOC: 0x22 DIR32 _g_exe_00c039a0
// RELOC: 0x27 DIR32 _g_exe_00cc5008
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2ad0() {
    ((Registrar*)g_exe_00cc5008)->reg((int)&g_exe_00c039a0, (int)&g_exe_00cc5878, 0xd0, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00b98, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2b50 _FUN_00be2b50 size=46
// RELOC: 0xb DIR32 _g_exe_00c00bc0
// RELOC: 0x1f DIR32 _g_exe_00c039d8
// RELOC: 0x24 DIR32 _g_exe_00cc5050
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2b50() {
    ((Registrar*)g_exe_00cc5050)->reg((int)&g_exe_00c039d8, 0x0, 0xa0, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00bc0, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2b80 _FUN_00be2b80 size=52
// RELOC: 0xb DIR32 _g_exe_00c00bf0
// RELOC: 0x12 DIR32 _g_exe_00c00adc
// RELOC: 0x20 DIR32 _g_exe_00cc5878
// RELOC: 0x25 DIR32 _g_exe_00c03a24
// RELOC: 0x2a DIR32 _g_exe_00cc5080
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2b80() {
    ((Registrar*)g_exe_00cc5080)->reg((int)&g_exe_00c03a24, (int)&g_exe_00cc5878, 0xb0, 0x0, 0x0, (int)&g_exe_00c00adc, 0x1, (int)&g_exe_00c00bf0, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2c00 _FUN_00be2c00 size=49
// RELOC: 0xb DIR32 _g_exe_00c00c60
// RELOC: 0x12 DIR32 _g_exe_00c00c4c
// RELOC: 0x22 DIR32 _g_exe_00c03a64
// RELOC: 0x27 DIR32 _g_exe_00cc50c8
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2c00() {
    ((Registrar*)g_exe_00cc50c8)->reg((int)&g_exe_00c03a64, 0x0, 0x150, 0x0, 0x0, (int)&g_exe_00c00c4c, 0x1, (int)&g_exe_00c00c60, 0x8, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be2c40 _FUN_00be2c40 size=52
// RELOC: 0xb DIR32 _g_exe_00c00d20
// RELOC: 0x12 DIR32 _g_exe_00c00c20
// RELOC: 0x20 DIR32 _g_exe_00cc5878
// RELOC: 0x25 DIR32 _g_exe_00c03aa8
// RELOC: 0x2a DIR32 _g_exe_00cc50f8
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2c40() {
    ((Registrar*)g_exe_00cc50f8)->reg((int)&g_exe_00c03aa8, (int)&g_exe_00cc5878, 0x160, 0x0, 0x0, (int)&g_exe_00c00c20, 0x1, (int)&g_exe_00c00d20, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2cc0 _FUN_00be2cc0 size=43
// RELOC: 0xb DIR32 _g_exe_00c00d38
// RELOC: 0x1c DIR32 _g_exe_00c03ae0
// RELOC: 0x21 DIR32 _g_exe_00cc5140
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2cc0() {
    ((Registrar*)g_exe_00cc5140)->reg((int)&g_exe_00c03ae0, 0x0, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00d38, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2cf0 _FUN_00be2cf0 size=46
// RELOC: 0xb DIR32 _g_exe_00c00d68
// RELOC: 0x1a DIR32 _g_exe_00cc5878
// RELOC: 0x1f DIR32 _g_exe_00c03b2c
// RELOC: 0x24 DIR32 _g_exe_00cc5170
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2cf0() {
    ((Registrar*)g_exe_00cc5170)->reg((int)&g_exe_00c03b2c, (int)&g_exe_00cc5878, 0x50, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00d68, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2d60 _FUN_00be2d60 size=49
// RELOC: 0xb DIR32 _g_exe_00c00dc8
// RELOC: 0x12 DIR32 _g_exe_00c00da0
// RELOC: 0x22 DIR32 _g_exe_00c03b6c
// RELOC: 0x27 DIR32 _g_exe_00cc51b8
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2d60() {
    ((Registrar*)g_exe_00cc51b8)->reg((int)&g_exe_00c03b6c, 0x0, 0x130, 0x0, 0x0, (int)&g_exe_00c00da0, 0x1, (int)&g_exe_00c00dc8, 0x7, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2da0 _FUN_00be2da0 size=49
// RELOC: 0xb DIR32 _g_exe_00c00e70
// RELOC: 0x1d DIR32 _g_exe_00cc5878
// RELOC: 0x22 DIR32 _g_exe_00c03ba8
// RELOC: 0x27 DIR32 _g_exe_00cc51e8
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2da0() {
    ((Registrar*)g_exe_00cc51e8)->reg((int)&g_exe_00c03ba8, (int)&g_exe_00cc5878, 0x160, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00e70, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2e20 _FUN_00be2e20 size=46
// RELOC: 0xb DIR32 _g_exe_00c00eb8
// RELOC: 0x1f DIR32 _g_exe_00c03bd8
// RELOC: 0x24 DIR32 _g_exe_00cc5230
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2e20() {
    ((Registrar*)g_exe_00cc5230)->reg((int)&g_exe_00c03bd8, 0x0, 0x80, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00eb8, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2e50 _FUN_00be2e50 size=49
// RELOC: 0xb DIR32 _g_exe_00c00ee8
// RELOC: 0x1d DIR32 _g_exe_00cc5878
// RELOC: 0x22 DIR32 _g_exe_00c03c20
// RELOC: 0x27 DIR32 _g_exe_00cc5260
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2e50() {
    ((Registrar*)g_exe_00cc5260)->reg((int)&g_exe_00c03c20, (int)&g_exe_00cc5878, 0x90, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00ee8, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2ed0 _FUN_00be2ed0 size=46
// RELOC: 0xb DIR32 _g_exe_00c00f00
// RELOC: 0x1a DIR32 _g_exe_00cc5878
// RELOC: 0x1f DIR32 _g_exe_00c03c5c
// RELOC: 0x24 DIR32 _g_exe_00cc52a8
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2ed0() {
    ((Registrar*)g_exe_00cc52a8)->reg((int)&g_exe_00c03c5c, (int)&g_exe_00cc5878, 0x28, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00f00, 0x7, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2f40 _FUN_00be2f40 size=43
// RELOC: 0xb DIR32 _g_exe_00c00fa8
// RELOC: 0x1c DIR32 _g_exe_00c03c94
// RELOC: 0x21 DIR32 _g_exe_00cc52f0
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2f40() {
    ((Registrar*)g_exe_00cc52f0)->reg((int)&g_exe_00c03c94, 0x0, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00fa8, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2f70 _FUN_00be2f70 size=46
// RELOC: 0xb DIR32 _g_exe_00c00fd8
// RELOC: 0x1a DIR32 _g_exe_00cc54d0
// RELOC: 0x1f DIR32 _g_exe_00c03ce4
// RELOC: 0x24 DIR32 _g_exe_00cc5320
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2f70() {
    ((Registrar*)g_exe_00cc5320)->reg((int)&g_exe_00c03ce4, (int)&g_exe_00cc54d0, 0x34, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c00fd8, 0x6, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be2fe0 _FUN_00be2fe0 size=49
// RELOC: 0xb DIR32 _g_exe_00c01080
// RELOC: 0x12 DIR32 _g_exe_00c00db4
// RELOC: 0x22 DIR32 _g_exe_00c03d14
// RELOC: 0x27 DIR32 _g_exe_00cc5368
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be2fe0() {
    ((Registrar*)g_exe_00cc5368)->reg((int)&g_exe_00c03d14, 0x0, 0x90, 0x0, 0x0, (int)&g_exe_00c00db4, 0x1, (int)&g_exe_00c01080, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3020 _FUN_00be3020 size=49
// RELOC: 0xb DIR32 _g_exe_00c010c8
// RELOC: 0x1d DIR32 _g_exe_00cc5878
// RELOC: 0x22 DIR32 _g_exe_00c03d48
// RELOC: 0x27 DIR32 _g_exe_00cc5398
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3020() {
    ((Registrar*)g_exe_00cc5398)->reg((int)&g_exe_00c03d48, (int)&g_exe_00cc5878, 0xa0, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c010c8, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be30a0 _FUN_00be30a0 size=49
// RELOC: 0xb DIR32 _g_exe_00c01120
// RELOC: 0x12 DIR32 _g_exe_00c010f8
// RELOC: 0x22 DIR32 _g_exe_00c03d70
// RELOC: 0x27 DIR32 _g_exe_00cc53e0
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be30a0() {
    ((Registrar*)g_exe_00cc53e0)->reg((int)&g_exe_00c03d70, 0x0, 0xb0, 0x0, 0x0, (int)&g_exe_00c010f8, 0x1, (int)&g_exe_00c01120, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be30e0 _FUN_00be30e0 size=49
// RELOC: 0xb DIR32 _g_exe_00c01180
// RELOC: 0x1d DIR32 _g_exe_00cc5878
// RELOC: 0x22 DIR32 _g_exe_00c03dac
// RELOC: 0x27 DIR32 _g_exe_00cc5410
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be30e0() {
    ((Registrar*)g_exe_00cc5410)->reg((int)&g_exe_00c03dac, (int)&g_exe_00cc5878, 0xc0, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01180, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3160 _FUN_00be3160 size=43
// RELOC: 0xb DIR32 _g_exe_00c01198
// RELOC: 0x1c DIR32 _g_exe_00c03ddc
// RELOC: 0x21 DIR32 _g_exe_00cc5458
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3160() {
    ((Registrar*)g_exe_00cc5458)->reg((int)&g_exe_00c03ddc, 0x0, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01198, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3190 _FUN_00be3190 size=46
// RELOC: 0xb DIR32 _g_exe_00c011e0
// RELOC: 0x1a DIR32 _g_exe_00cc54d0
// RELOC: 0x1f DIR32 _g_exe_00c03e30
// RELOC: 0x24 DIR32 _g_exe_00cc5488
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3190() {
    ((Registrar*)g_exe_00cc5488)->reg((int)&g_exe_00c03e30, (int)&g_exe_00cc54d0, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c011e0, 0x5, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3200 _FUN_00be3200 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc5878
// RELOC: 0x1c DIR32 _g_exe_00c03e64
// RELOC: 0x21 DIR32 _g_exe_00cc54d0
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3200() {
    ((Registrar*)g_exe_00cc54d0)->reg((int)&g_exe_00c03e64, (int)&g_exe_00cc5878, 0xc, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3230 _FUN_00be3230 size=46
// RELOC: 0xb DIR32 _g_exe_00c01258
// RELOC: 0x1a DIR32 _g_exe_00cc58d8
// RELOC: 0x1f DIR32 _g_exe_00c03e7c
// RELOC: 0x24 DIR32 _g_exe_00cc5500
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3230() {
    ((Registrar*)g_exe_00cc5500)->reg((int)&g_exe_00c03e7c, (int)&g_exe_00cc58d8, 0x48, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01258, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be32a0 _FUN_00be32a0 size=46
// RELOC: 0xb DIR32 _g_exe_00c01288
// RELOC: 0x1a DIR32 _g_exe_00cc4ab0
// RELOC: 0x1f DIR32 _g_exe_00c03eb4
// RELOC: 0x24 DIR32 _g_exe_00cc5548
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be32a0() {
    ((Registrar*)g_exe_00cc5548)->reg((int)&g_exe_00c03eb4, (int)&g_exe_00cc4ab0, 0x1c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01288, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3310 _FUN_00be3310 size=46
// RELOC: 0xb DIR32 _g_exe_00c012a0
// RELOC: 0x1a DIR32 _g_exe_00cc5878
// RELOC: 0x1f DIR32 _g_exe_00c03efc
// RELOC: 0x24 DIR32 _g_exe_00cc5590
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3310() {
    ((Registrar*)g_exe_00cc5590)->reg((int)&g_exe_00c03efc, (int)&g_exe_00cc5878, 0x58, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c012a0, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3380 _FUN_00be3380 size=43
// RELOC: 0xb DIR32 _g_exe_00c012d0
// RELOC: 0x1c DIR32 _g_exe_00c03f34
// RELOC: 0x21 DIR32 _g_exe_00cc55d8
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3380() {
    ((Registrar*)g_exe_00cc55d8)->reg((int)&g_exe_00c03f34, 0x0, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c012d0, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be33b0 _FUN_00be33b0 size=43
// RELOC: 0xb DIR32 _g_exe_00c01330
// RELOC: 0x1c DIR32 _g_exe_00c03f94
// RELOC: 0x21 DIR32 _g_exe_00cc5608
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be33b0() {
    ((Registrar*)g_exe_00cc5608)->reg((int)&g_exe_00c03f94, 0x0, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01330, 0x5, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be33e0 _FUN_00be33e0 size=46
// RELOC: 0xb DIR32 _g_exe_00c013a8
// RELOC: 0x1a DIR32 _g_exe_00cc5878
// RELOC: 0x1f DIR32 _g_exe_00c03fd4
// RELOC: 0x24 DIR32 _g_exe_00cc5638
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be33e0() {
    ((Registrar*)g_exe_00cc5638)->reg((int)&g_exe_00c03fd4, (int)&g_exe_00cc5878, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c013a8, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3460 _FUN_00be3460 size=52
// RELOC: 0x7 DIR32 _g_exe_00c01418
// RELOC: 0xe DIR32 _g_exe_00ca2908
// RELOC: 0x15 DIR32 _g_exe_00c0110c
// RELOC: 0x20 DIR32 _g_exe_00cc57d0
// RELOC: 0x25 DIR32 _g_exe_00c04030
// RELOC: 0x2a DIR32 _g_exe_00cc5680
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3460() {
    ((Registrar*)g_exe_00cc5680)->reg((int)&g_exe_00c04030, (int)&g_exe_00cc57d0, 0x28, 0x0, 0x0, (int)&g_exe_00c0110c, 0x1, (int)&g_exe_00ca2908, 0x5, (int)&g_exe_00c01418, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be34e0 _FUN_00be34e0 size=46
// RELOC: 0xb DIR32 _g_exe_00c01440
// RELOC: 0x1a DIR32 _g_exe_00cc57d0
// RELOC: 0x1f DIR32 _g_exe_00c04068
// RELOC: 0x24 DIR32 _g_exe_00cc56c8
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be34e0() {
    ((Registrar*)g_exe_00cc56c8)->reg((int)&g_exe_00c04068, (int)&g_exe_00cc57d0, 0x24, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01440, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3550 _FUN_00be3550 size=46
// RELOC: 0xb DIR32 _g_exe_00c014a0
// RELOC: 0x1a DIR32 _g_exe_00cc57d0
// RELOC: 0x1f DIR32 _g_exe_00c040a0
// RELOC: 0x24 DIR32 _g_exe_00cc5710
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3550() {
    ((Registrar*)g_exe_00cc5710)->reg((int)&g_exe_00c040a0, (int)&g_exe_00cc57d0, 0x1c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c014a0, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be35c0 _FUN_00be35c0 size=46
// RELOC: 0xb DIR32 _g_exe_00c014d0
// RELOC: 0x1a DIR32 _g_exe_00cc57d0
// RELOC: 0x1f DIR32 _g_exe_00c040e0
// RELOC: 0x24 DIR32 _g_exe_00cc5758
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be35c0() {
    ((Registrar*)g_exe_00cc5758)->reg((int)&g_exe_00c040e0, (int)&g_exe_00cc57d0, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c014d0, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3640 _FUN_00be3640 size=49
// RELOC: 0xb DIR32 _g_exe_00ca2980
// RELOC: 0x12 DIR32 _g_exe_00c0142c
// RELOC: 0x1d DIR32 _g_exe_00cc0a7c
// RELOC: 0x22 DIR32 _g_exe_00c04118
// RELOC: 0x27 DIR32 _g_exe_00cc57a0
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3640() {
    ((Registrar*)g_exe_00cc57a0)->reg((int)&g_exe_00c04118, (int)&g_exe_00cc0a7c, 0xc, 0x0, 0x0, (int)&g_exe_00c0142c, 0x1, (int)&g_exe_00ca2980, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3680 _FUN_00be3680 size=46
// RELOC: 0xb DIR32 _g_exe_00c01548
// RELOC: 0x1a DIR32 _g_exe_00cc57a0
// RELOC: 0x1f DIR32 _g_exe_00c0412c
// RELOC: 0x24 DIR32 _g_exe_00cc57d0
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3680() {
    ((Registrar*)g_exe_00cc57d0)->reg((int)&g_exe_00c0412c, (int)&g_exe_00cc57a0, 0x14, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01548, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be36b0 _FUN_00be36b0 size=43
// RELOC: 0xb DIR32 _g_exe_00c01578
// RELOC: 0x1c DIR32 _g_exe_00c0414c
// RELOC: 0x21 DIR32 _g_exe_00cc5800
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be36b0() {
    ((Registrar*)g_exe_00cc5800)->reg((int)&g_exe_00c0414c, 0x0, 0x70, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01578, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be36e0 _FUN_00be36e0 size=49
// RELOC: 0xb DIR32 _g_exe_00c015a8
// RELOC: 0x1d DIR32 _g_exe_00cc5878
// RELOC: 0x22 DIR32 _g_exe_00c0418c
// RELOC: 0x27 DIR32 _g_exe_00cc5830
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be36e0() {
    ((Registrar*)g_exe_00cc5830)->reg((int)&g_exe_00c0418c, (int)&g_exe_00cc5878, 0x80, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c015a8, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3760 _FUN_00be3760 size=52
// RELOC: 0x7 DIR32 _g_exe_00c016ac
// RELOC: 0xe DIR32 _g_exe_00c01694
// RELOC: 0x15 DIR32 _g_exe_00c01680
// RELOC: 0x20 DIR32 _g_exe_00cc0a7c
// RELOC: 0x25 DIR32 _g_exe_00c041c0
// RELOC: 0x2a DIR32 _g_exe_00cc5878
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3760() {
    ((Registrar*)g_exe_00cc5878)->reg((int)&g_exe_00c041c0, (int)&g_exe_00cc0a7c, 0xc, 0x0, 0x0, (int)&g_exe_00c01680, 0x1, (int)&g_exe_00c01694, 0x1, (int)&g_exe_00c016ac, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be37a0 _FUN_00be37a0 size=43
// RELOC: 0xb DIR32 _g_exe_00c017b0
// RELOC: 0x1c DIR32 _g_exe_00c041d4
// RELOC: 0x21 DIR32 _g_exe_00cc58a8
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be37a0() {
    ((Registrar*)g_exe_00cc58a8)->reg((int)&g_exe_00c041d4, 0x0, 0x8, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c017b0, 0x3, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be37f0 _FUN_00be37f0 size=52
// RELOC: 0x7 DIR32 _g_exe_00c017f8
// RELOC: 0xe DIR32 _g_exe_00ca2998
// RELOC: 0x15 DIR32 _g_exe_00c01738
// RELOC: 0x20 DIR32 _g_exe_00cc0a7c
// RELOC: 0x25 DIR32 _g_exe_00c04280
// RELOC: 0x2a DIR32 _g_exe_00cc58d8
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be37f0() {
    ((Registrar*)g_exe_00cc58d8)->reg((int)&g_exe_00c04280, (int)&g_exe_00cc0a7c, 0x38, 0x0, 0x0, (int)&g_exe_00c01738, 0x5, (int)&g_exe_00ca2998, 0xc, (int)&g_exe_00c017f8, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be3870 _FUN_00be3870 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc0a7c
// RELOC: 0x1c DIR32 _g_exe_00c042b0
// RELOC: 0x21 DIR32 _g_exe_00cc5920
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3870() {
    ((Registrar*)g_exe_00cc5920)->reg((int)&g_exe_00c042b0, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be38a0 _FUN_00be38a0 size=43
// RELOC: 0xb DIR32 _g_exe_00c01850
// RELOC: 0x1c DIR32 _g_exe_00c042c4
// RELOC: 0x21 DIR32 _g_exe_00cc5950
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be38a0() {
    ((Registrar*)g_exe_00cc5950)->reg((int)&g_exe_00c042c4, 0x0, 0x8, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01850, 0x3, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be38d0 _FUN_00be38d0 size=43
// RELOC: 0xb DIR32 _g_exe_00c01898
// RELOC: 0x1c DIR32 _g_exe_00c0431c
// RELOC: 0x21 DIR32 _g_exe_00cc5980
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be38d0() {
    ((Registrar*)g_exe_00cc5980)->reg((int)&g_exe_00c0431c, 0x0, 0x8, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01898, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3900 _FUN_00be3900 size=43
// RELOC: 0xb DIR32 _g_exe_00c018f8
// RELOC: 0x1c DIR32 _g_exe_00c04360
// RELOC: 0x21 DIR32 _g_exe_00cc59b0
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3900() {
    ((Registrar*)g_exe_00cc59b0)->reg((int)&g_exe_00c04360, 0x0, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c018f8, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3930 _FUN_00be3930 size=55
// RELOC: 0x7 DIR32 _g_exe_00c01b50
// RELOC: 0xe DIR32 _g_exe_00c01940
// RELOC: 0x15 DIR32 _g_exe_00c0179c
// RELOC: 0x23 DIR32 _g_exe_00cc5f98
// RELOC: 0x28 DIR32 _g_exe_00c0439c
// RELOC: 0x2d DIR32 _g_exe_00cc59e0
// RELOC: 0x32 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3930() {
    ((Registrar*)g_exe_00cc59e0)->reg((int)&g_exe_00c0439c, (int)&g_exe_00cc5f98, 0x220, 0x0, 0x0, (int)&g_exe_00c0179c, 0x1, (int)&g_exe_00c01940, 0x16, (int)&g_exe_00c01b50, 0x0, 0x0, 0x3);
}

// FUNCTION: SpinTires.exe 0x00be39b0 _FUN_00be39b0 size=46
// RELOC: 0x1a DIR32 _g_exe_00cc59e0
// RELOC: 0x1f DIR32 _g_exe_00c043b4
// RELOC: 0x24 DIR32 _g_exe_00cc5a28
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be39b0() {
    ((Registrar*)g_exe_00cc5a28)->reg((int)&g_exe_00c043b4, (int)&g_exe_00cc59e0, 0x220, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3a20 _FUN_00be3a20 size=46
// RELOC: 0x1a DIR32 _g_exe_00cc5ab8
// RELOC: 0x1f DIR32 _g_exe_00c043d4
// RELOC: 0x24 DIR32 _g_exe_00cc5a70
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3a20() {
    ((Registrar*)g_exe_00cc5a70)->reg((int)&g_exe_00c043d4, (int)&g_exe_00cc5ab8, 0x120, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3a90 _FUN_00be3a90 size=46
// RELOC: 0x1a DIR32 _g_exe_00cc5c68
// RELOC: 0x1f DIR32 _g_exe_00c043fc
// RELOC: 0x24 DIR32 _g_exe_00cc5ab8
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3a90() {
    ((Registrar*)g_exe_00cc5ab8)->reg((int)&g_exe_00c043fc, (int)&g_exe_00cc5c68, 0x120, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3b00 _FUN_00be3b00 size=46
// RELOC: 0x1a DIR32 _g_exe_00cc5c68
// RELOC: 0x1f DIR32 _g_exe_00c0441c
// RELOC: 0x24 DIR32 _g_exe_00cc5b00
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3b00() {
    ((Registrar*)g_exe_00cc5b00)->reg((int)&g_exe_00c0441c, (int)&g_exe_00cc5c68, 0x120, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3b70 _FUN_00be3b70 size=46
// RELOC: 0x1a DIR32 _g_exe_00cc5b90
// RELOC: 0x1f DIR32 _g_exe_00c04444
// RELOC: 0x24 DIR32 _g_exe_00cc5b48
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3b70() {
    ((Registrar*)g_exe_00cc5b48)->reg((int)&g_exe_00c04444, (int)&g_exe_00cc5b90, 0x120, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3be0 _FUN_00be3be0 size=46
// RELOC: 0x1a DIR32 _g_exe_00cc5c68
// RELOC: 0x1f DIR32 _g_exe_00c04470
// RELOC: 0x24 DIR32 _g_exe_00cc5b90
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3be0() {
    ((Registrar*)g_exe_00cc5b90)->reg((int)&g_exe_00c04470, (int)&g_exe_00cc5c68, 0x120, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3c50 _FUN_00be3c50 size=46
// RELOC: 0x1a DIR32 _g_exe_00cc5b90
// RELOC: 0x1f DIR32 _g_exe_00c044a4
// RELOC: 0x24 DIR32 _g_exe_00cc5bd8
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3c50() {
    ((Registrar*)g_exe_00cc5bd8)->reg((int)&g_exe_00c044a4, (int)&g_exe_00cc5b90, 0x120, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3cc0 _FUN_00be3cc0 size=46
// RELOC: 0x1a DIR32 _g_exe_00cc5c68
// RELOC: 0x1f DIR32 _g_exe_00c044cc
// RELOC: 0x24 DIR32 _g_exe_00cc5c20
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3cc0() {
    ((Registrar*)g_exe_00cc5c20)->reg((int)&g_exe_00c044cc, (int)&g_exe_00cc5c68, 0x120, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3d40 _FUN_00be3d40 size=52
// RELOC: 0xb DIR32 _g_exe_00ca2ab8
// RELOC: 0x12 DIR32 _g_exe_00c01bf8
// RELOC: 0x20 DIR32 _g_exe_00cc0a7c
// RELOC: 0x25 DIR32 _g_exe_00bff770
// RELOC: 0x2a DIR32 _g_exe_00cc5c68
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3d40() {
    ((Registrar*)g_exe_00cc5c68)->reg((int)&g_exe_00bff770, (int)&g_exe_00cc0a7c, 0x120, 0x0, 0x0, (int)&g_exe_00c01bf8, 0x1, (int)&g_exe_00ca2ab8, 0xc, 0x0, 0x0, 0x0, 0x3);
}

// FUNCTION: SpinTires.exe 0x00be3d80 _FUN_00be3d80 size=49
// RELOC: 0xb DIR32 _g_exe_00c01c60
// RELOC: 0x1d DIR32 _g_exe_00cc5d28
// RELOC: 0x22 DIR32 _g_exe_00c045cc
// RELOC: 0x27 DIR32 _g_exe_00cc5c98
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3d80() {
    ((Registrar*)g_exe_00cc5c98)->reg((int)&g_exe_00c045cc, (int)&g_exe_00cc5d28, 0xd0, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01c60, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3e00 _FUN_00be3e00 size=49
// RELOC: 0xb DIR32 _g_exe_00c01ca8
// RELOC: 0x1d DIR32 _g_exe_00cc5d58
// RELOC: 0x22 DIR32 _g_exe_00c045ec
// RELOC: 0x27 DIR32 _g_exe_00cc5ce0
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3e00() {
    ((Registrar*)g_exe_00cc5ce0)->reg((int)&g_exe_00c045ec, (int)&g_exe_00cc5d58, 0x160, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01ca8, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3e80 _FUN_00be3e80 size=49
// RELOC: 0xb DIR32 _g_exe_00c01cd8
// RELOC: 0x1d DIR32 _g_exe_00cc5f98
// RELOC: 0x22 DIR32 _g_exe_00c0461c
// RELOC: 0x27 DIR32 _g_exe_00cc5d28
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3e80() {
    ((Registrar*)g_exe_00cc5d28)->reg((int)&g_exe_00c0461c, (int)&g_exe_00cc5f98, 0xa0, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01cd8, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3ec0 _FUN_00be3ec0 size=49
// RELOC: 0xb DIR32 _g_exe_00c01d08
// RELOC: 0x1d DIR32 _g_exe_00cc5d28
// RELOC: 0x22 DIR32 _g_exe_00c04628
// RELOC: 0x27 DIR32 _g_exe_00cc5d58
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3ec0() {
    ((Registrar*)g_exe_00cc5d58)->reg((int)&g_exe_00c04628, (int)&g_exe_00cc5d28, 0x150, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01d08, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3f00 _FUN_00be3f00 size=43
// RELOC: 0xb DIR32 _g_exe_00c01d20
// RELOC: 0x1c DIR32 _g_exe_00c04638
// RELOC: 0x21 DIR32 _g_exe_00cc5d88
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3f00() {
    ((Registrar*)g_exe_00cc5d88)->reg((int)&g_exe_00c04638, 0x0, 0x4, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01d20, 0x1, 0x0, 0x0, 0x1, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3f30 _FUN_00be3f30 size=49
// RELOC: 0xb DIR32 _g_exe_00c01d38
// RELOC: 0x1d DIR32 _g_exe_00cc5d58
// RELOC: 0x22 DIR32 _g_exe_00c04688
// RELOC: 0x27 DIR32 _g_exe_00cc5db8
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3f30() {
    ((Registrar*)g_exe_00cc5db8)->reg((int)&g_exe_00c04688, (int)&g_exe_00cc5d58, 0x160, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01d38, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be3fb0 _FUN_00be3fb0 size=46
// RELOC: 0xb DIR32 _g_exe_00c01d68
// RELOC: 0x1a DIR32 _g_exe_00cc5e48
// RELOC: 0x1f DIR32 _g_exe_00c046b8
// RELOC: 0x24 DIR32 _g_exe_00cc5e00
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be3fb0() {
    ((Registrar*)g_exe_00cc5e00)->reg((int)&g_exe_00c046b8, (int)&g_exe_00cc5e48, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01d68, 0x1, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be4020 _FUN_00be4020 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc0a7c
// RELOC: 0x1c DIR32 _g_exe_00c046f8
// RELOC: 0x21 DIR32 _g_exe_00cc5e48
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4020() {
    ((Registrar*)g_exe_00cc5e48)->reg((int)&g_exe_00c046f8, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be4060 _FUN_00be4060 size=49
// RELOC: 0xb DIR32 _g_exe_00ca2bd8
// RELOC: 0x12 DIR32 _g_exe_00c01c24
// RELOC: 0x1d DIR32 _g_exe_00cc0a7c
// RELOC: 0x22 DIR32 _g_exe_00c04784
// RELOC: 0x27 DIR32 _g_exe_00cc5e78
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4060() {
    ((Registrar*)g_exe_00cc5e78)->reg((int)&g_exe_00c04784, (int)&g_exe_00cc0a7c, 0x2c, 0x0, 0x0, (int)&g_exe_00c01c24, 0x3, (int)&g_exe_00ca2bd8, 0x9, 0x0, 0x0, 0x1, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be40e0 _FUN_00be40e0 size=49
// RELOC: 0x7 DIR32 _g_exe_00c01e68
// RELOC: 0xe DIR32 _g_exe_00c01dc0
// RELOC: 0x1d DIR32 _g_exe_00cc0a7c
// RELOC: 0x22 DIR32 _g_exe_00c047a4
// RELOC: 0x27 DIR32 _g_exe_00cc5ec0
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be40e0() {
    ((Registrar*)g_exe_00cc5ec0)->reg((int)&g_exe_00c047a4, (int)&g_exe_00cc0a7c, 0x44, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c01dc0, 0x7, (int)&g_exe_00c01e68, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4160 _FUN_00be4160 size=52
// RELOC: 0xb DIR32 _g_exe_00c01fc8
// RELOC: 0x12 DIR32 _g_exe_00c01f8c
// RELOC: 0x20 DIR32 _g_exe_00cc0a7c
// RELOC: 0x25 DIR32 _g_exe_00c047cc
// RELOC: 0x2a DIR32 _g_exe_00cc5f08
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4160() {
    ((Registrar*)g_exe_00cc5f08)->reg((int)&g_exe_00c047cc, (int)&g_exe_00cc0a7c, 0x380, 0x0, 0x0, (int)&g_exe_00c01f8c, 0x3, (int)&g_exe_00c01fc8, 0x57, 0x0, 0x0, 0x1, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4210 _FUN_00be4210 size=55
// RELOC: 0x7 DIR32 _g_exe_00c02938
// RELOC: 0xe DIR32 _g_exe_00ca2cb0
// RELOC: 0x15 DIR32 _g_exe_00c028c0
// RELOC: 0x23 DIR32 _g_exe_00cc0a7c
// RELOC: 0x28 DIR32 _g_exe_00c04a38
// RELOC: 0x2d DIR32 _g_exe_00cc5f50
// RELOC: 0x32 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4210() {
    ((Registrar*)g_exe_00cc5f50)->reg((int)&g_exe_00c04a38, (int)&g_exe_00cc0a7c, 0xf0, 0x0, 0x0, (int)&g_exe_00c028c0, 0x5, (int)&g_exe_00ca2cb0, 0x37, (int)&g_exe_00c02938, 0x0, 0x0, 0xf);
}

// FUNCTION: SpinTires.exe 0x00be4290 _FUN_00be4290 size=55
// RELOC: 0x7 DIR32 _g_exe_00c02ba0
// RELOC: 0xe DIR32 _g_exe_00c02b10
// RELOC: 0x15 DIR32 _g_exe_00c02ae4
// RELOC: 0x23 DIR32 _g_exe_00cc0a7c
// RELOC: 0x28 DIR32 _g_exe_00c04a58
// RELOC: 0x2d DIR32 _g_exe_00cc5f98
// RELOC: 0x32 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4290() {
    ((Registrar*)g_exe_00cc5f98)->reg((int)&g_exe_00c04a58, (int)&g_exe_00cc0a7c, 0x88, 0x0, 0x0, (int)&g_exe_00c02ae4, 0x2, (int)&g_exe_00c02b10, 0x6, (int)&g_exe_00c02ba0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be42d0 _FUN_00be42d0 size=43
// RELOC: 0xb DIR32 _g_exe_00c05120
// RELOC: 0x1c DIR32 _g_exe_00c052bc
// RELOC: 0x21 DIR32 _g_exe_00cc5fd4
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be42d0() {
    ((Registrar*)g_exe_00cc5fd4)->reg((int)&g_exe_00c052bc, 0x0, 0x50, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c05120, 0x6, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4300 _FUN_00be4300 size=49
// RELOC: 0x7 DIR32 _g_exe_00c05288
// RELOC: 0xe DIR32 _g_exe_00c051b0
// RELOC: 0x1d DIR32 _g_exe_00cc54d0
// RELOC: 0x22 DIR32 _g_exe_00c05308
// RELOC: 0x27 DIR32 _g_exe_00cc6004
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4300() {
    ((Registrar*)g_exe_00cc6004)->reg((int)&g_exe_00c05308, (int)&g_exe_00cc54d0, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c051b0, 0x9, (int)&g_exe_00c05288, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4380 _FUN_00be4380 size=46
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c05700
// RELOC: 0x24 DIR32 _g_exe_00cc60f4
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4380() {
    ((Registrar*)g_exe_00cc60f4)->reg((int)&g_exe_00c05700, (int)&g_exe_00cc0a7c, 0x80, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be43b0 _FUN_00be43b0 size=46
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c05788
// RELOC: 0x24 DIR32 _g_exe_00cc6124
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be43b0() {
    ((Registrar*)g_exe_00cc6124)->reg((int)&g_exe_00c05788, (int)&g_exe_00cc0a7c, 0x84, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4420 _FUN_00be4420 size=46
// RELOC: 0xb DIR32 _g_exe_00c07c58
// RELOC: 0x1a DIR32 _g_exe_00cc4b10
// RELOC: 0x1f DIR32 _g_exe_00c09538
// RELOC: 0x24 DIR32 _g_exe_00cc6580
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4420() {
    ((Registrar*)g_exe_00cc6580)->reg((int)&g_exe_00c09538, (int)&g_exe_00cc4b10, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c07c58, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4490 _FUN_00be4490 size=46
// RELOC: 0xb DIR32 _g_exe_00c07ca0
// RELOC: 0x1a DIR32 _g_exe_00cc4b10
// RELOC: 0x1f DIR32 _g_exe_00c0956c
// RELOC: 0x24 DIR32 _g_exe_00cc6850
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4490() {
    ((Registrar*)g_exe_00cc6850)->reg((int)&g_exe_00c0956c, (int)&g_exe_00cc4b10, 0x60, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c07ca0, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4500 _FUN_00be4500 size=46
// RELOC: 0xb DIR32 _g_exe_00c07d00
// RELOC: 0x1a DIR32 _g_exe_00cc4b40
// RELOC: 0x1f DIR32 _g_exe_00c09594
// RELOC: 0x24 DIR32 _g_exe_00cc64c0
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4500() {
    ((Registrar*)g_exe_00cc64c0)->reg((int)&g_exe_00c09594, (int)&g_exe_00cc4b40, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c07d00, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4570 _FUN_00be4570 size=46
// RELOC: 0xb DIR32 _g_exe_00c07d60
// RELOC: 0x1a DIR32 _g_exe_00cc4b40
// RELOC: 0x1f DIR32 _g_exe_00c095b4
// RELOC: 0x24 DIR32 _g_exe_00cc6658
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4570() {
    ((Registrar*)g_exe_00cc6658)->reg((int)&g_exe_00c095b4, (int)&g_exe_00cc4b40, 0x60, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c07d60, 0x8, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be45e0 _FUN_00be45e0 size=46
// RELOC: 0xb DIR32 _g_exe_00c07e20
// RELOC: 0x1a DIR32 _g_exe_00cc4b40
// RELOC: 0x1f DIR32 _g_exe_00c095e4
// RELOC: 0x24 DIR32 _g_exe_00cc68cc
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be45e0() {
    ((Registrar*)g_exe_00cc68cc)->reg((int)&g_exe_00c095e4, (int)&g_exe_00cc4b40, 0x50, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c07e20, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4650 _FUN_00be4650 size=49
// RELOC: 0x7 DIR32 _g_exe_00c08038
// RELOC: 0xe DIR32 _g_exe_00c07f78
// RELOC: 0x1d DIR32 _g_exe_00cc4b10
// RELOC: 0x22 DIR32 _g_exe_00c09644
// RELOC: 0x27 DIR32 _g_exe_00cc6538
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4650() {
    ((Registrar*)g_exe_00cc6538)->reg((int)&g_exe_00c09644, (int)&g_exe_00cc4b10, 0x60, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c07f78, 0x8, (int)&g_exe_00c08038, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be46d0 _FUN_00be46d0 size=52
// RELOC: 0x7 DIR32 _g_exe_00c08470
// RELOC: 0xe DIR32 _g_exe_00c082a8
// RELOC: 0x20 DIR32 _g_exe_00cc6718
// RELOC: 0x25 DIR32 _g_exe_00c09668
// RELOC: 0x2a DIR32 _g_exe_00cc63b8
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be46d0() {
    ((Registrar*)g_exe_00cc63b8)->reg((int)&g_exe_00c09668, (int)&g_exe_00cc6718, 0x90, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c082a8, 0x13, (int)&g_exe_00c08470, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be4750 _FUN_00be4750 size=49
// RELOC: 0x7 DIR32 _g_exe_00c08840
// RELOC: 0xe DIR32 _g_exe_00c086c0
// RELOC: 0x1d DIR32 _g_exe_00cc6718
// RELOC: 0x22 DIR32 _g_exe_00c09698
// RELOC: 0x27 DIR32 _g_exe_00cc6944
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4750() {
    ((Registrar*)g_exe_00cc6944)->reg((int)&g_exe_00c09698, (int)&g_exe_00cc6718, 0x70, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c086c0, 0x10, (int)&g_exe_00c08840, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be47d0 _FUN_00be47d0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc0a7c
// RELOC: 0x1c DIR32 _g_exe_00c096d0
// RELOC: 0x21 DIR32 _g_exe_00cc6718
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be47d0() {
    ((Registrar*)g_exe_00cc6718)->reg((int)&g_exe_00c096d0, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4850 _FUN_00be4850 size=43
// RELOC: 0xb DIR32 _g_exe_00ca4730
// RELOC: 0x1c DIR32 _g_exe_00c0970c
// RELOC: 0x21 DIR32 _g_exe_00cc6790
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4850() {
    ((Registrar*)g_exe_00cc6790)->reg((int)&g_exe_00c0970c, 0x0, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00ca4730, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4880 _FUN_00be4880 size=49
// RELOC: 0xb DIR32 _g_exe_00c08908
// RELOC: 0x12 DIR32 _g_exe_00c088e0
// RELOC: 0x1d DIR32 _g_exe_00cc0a7c
// RELOC: 0x22 DIR32 _g_exe_00c09748
// RELOC: 0x27 DIR32 _g_exe_00cc62b0
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4880() {
    ((Registrar*)g_exe_00cc62b0)->reg((int)&g_exe_00c09748, (int)&g_exe_00cc0a7c, 0x34, 0x0, 0x3, (int)&g_exe_00c088e0, 0x2, (int)&g_exe_00c08908, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4900 _FUN_00be4900 size=43
// RELOC: 0xb DIR32 _g_exe_00c08968
// RELOC: 0x1c DIR32 _g_exe_00c09770
// RELOC: 0x21 DIR32 _g_exe_00cc69ec
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4900() {
    ((Registrar*)g_exe_00cc69ec)->reg((int)&g_exe_00c09770, 0x0, 0x8, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c08968, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4930 _FUN_00be4930 size=43
// RELOC: 0xb DIR32 _g_exe_00c08998
// RELOC: 0x1c DIR32 _g_exe_00c097ac
// RELOC: 0x21 DIR32 _g_exe_00cc6880
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4930() {
    ((Registrar*)g_exe_00cc6880)->reg((int)&g_exe_00c097ac, 0x0, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c08998, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4960 _FUN_00be4960 size=46
// RELOC: 0xb DIR32 _g_exe_00c089e0
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c097f0
// RELOC: 0x24 DIR32 _g_exe_00cc6238
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4960() {
    ((Registrar*)g_exe_00cc6238)->reg((int)&g_exe_00c097f0, (int)&g_exe_00cc0a7c, 0x2c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c089e0, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be49d0 _FUN_00be49d0 size=46
// RELOC: 0xb DIR32 _g_exe_00c08a28
// RELOC: 0x1a DIR32 _g_exe_00cc1efc
// RELOC: 0x1f DIR32 _g_exe_00c09820
// RELOC: 0x24 DIR32 _g_exe_00cc6628
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be49d0() {
    ((Registrar*)g_exe_00cc6628)->reg((int)&g_exe_00c09820, (int)&g_exe_00cc1efc, 0x38, 0x0, 0x1, 0x0, 0x0, (int)&g_exe_00c08a28, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4a40 _FUN_00be4a40 size=46
// RELOC: 0xb DIR32 _g_exe_00c08a40
// RELOC: 0x1a DIR32 _g_exe_00cc1efc
// RELOC: 0x1f DIR32 _g_exe_00c09858
// RELOC: 0x24 DIR32 _g_exe_00cc6748
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4a40() {
    ((Registrar*)g_exe_00cc6748)->reg((int)&g_exe_00c09858, (int)&g_exe_00cc1efc, 0x40, 0x0, 0x1, 0x0, 0x0, (int)&g_exe_00c08a40, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4ab0 _FUN_00be4ab0 size=49
// RELOC: 0xb DIR32 _g_exe_00c08a58
// RELOC: 0x1d DIR32 _g_exe_00cc1efc
// RELOC: 0x22 DIR32 _g_exe_00c0989c
// RELOC: 0x27 DIR32 _g_exe_00cc6820
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4ab0() {
    ((Registrar*)g_exe_00cc6820)->reg((int)&g_exe_00c0989c, (int)&g_exe_00cc1efc, 0xb4, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c08a58, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4b30 _FUN_00be4b30 size=46
// RELOC: 0xb DIR32 _g_exe_00c08a88
// RELOC: 0x1a DIR32 _g_exe_00cc5ec0
// RELOC: 0x1f DIR32 _g_exe_00c098d0
// RELOC: 0x24 DIR32 _g_exe_00cc67f0
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4b30() {
    ((Registrar*)g_exe_00cc67f0)->reg((int)&g_exe_00c098d0, (int)&g_exe_00cc5ec0, 0x50, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c08a88, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4ba0 _FUN_00be4ba0 size=43
// RELOC: 0xb DIR32 _g_exe_00c08aa0
// RELOC: 0x1c DIR32 _g_exe_00c09910
// RELOC: 0x21 DIR32 _g_exe_00cc67c0
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4ba0() {
    ((Registrar*)g_exe_00cc67c0)->reg((int)&g_exe_00c09910, 0x0, 0x18, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c08aa0, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4bd0 _FUN_00be4bd0 size=46
// RELOC: 0xb DIR32 _g_exe_00c08ad0
// RELOC: 0x1a DIR32 _g_exe_00cc67c0
// RELOC: 0x1f DIR32 _g_exe_00c09948
// RELOC: 0x24 DIR32 _g_exe_00cc6388
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4bd0() {
    ((Registrar*)g_exe_00cc6388)->reg((int)&g_exe_00c09948, (int)&g_exe_00cc67c0, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c08ad0, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4c10 _FUN_00be4c10 size=52
// RELOC: 0xb DIR32 _g_exe_00ca4580
// RELOC: 0x12 DIR32 _g_exe_00c086ac
// RELOC: 0x20 DIR32 _g_exe_00cc0a7c
// RELOC: 0x25 DIR32 _g_exe_00c099ec
// RELOC: 0x2a DIR32 _g_exe_00cc6a34
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4c10() {
    ((Registrar*)g_exe_00cc6a34)->reg((int)&g_exe_00c099ec, (int)&g_exe_00cc0a7c, 0x140, 0x0, 0x0, (int)&g_exe_00c086ac, 0x1, (int)&g_exe_00ca4580, 0xe, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4c90 _FUN_00be4c90 size=46
// RELOC: 0xb DIR32 _g_exe_00c08b50
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c09a24
// RELOC: 0x24 DIR32 _g_exe_00cc6358
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4c90() {
    ((Registrar*)g_exe_00cc6358)->reg((int)&g_exe_00c09a24, (int)&g_exe_00cc0a7c, 0x50, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c08b50, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4d00 _FUN_00be4d00 size=46
// RELOC: 0xb DIR32 _g_exe_00c08b68
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c09a5c
// RELOC: 0x24 DIR32 _g_exe_00cc6974
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4d00() {
    ((Registrar*)g_exe_00cc6974)->reg((int)&g_exe_00c09a5c, (int)&g_exe_00cc0a7c, 0x14, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c08b68, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4d70 _FUN_00be4d70 size=43
// RELOC: 0xb DIR32 _g_exe_00c08b80
// RELOC: 0x1c DIR32 _g_exe_00c09a9c
// RELOC: 0x21 DIR32 _g_exe_00cc69bc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4d70() {
    ((Registrar*)g_exe_00cc69bc)->reg((int)&g_exe_00c09a9c, 0x0, 0x50, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c08b80, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4da0 _FUN_00be4da0 size=46
// RELOC: 0xb DIR32 _g_exe_00c08bb0
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c09b0c
// RELOC: 0x24 DIR32 _g_exe_00cc6268
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4da0() {
    ((Registrar*)g_exe_00cc6268)->reg((int)&g_exe_00c09b0c, (int)&g_exe_00cc0a7c, 0x14, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c08bb0, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4e10 _FUN_00be4e10 size=46
// RELOC: 0xb DIR32 _g_exe_00c08bc8
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c09b54
// RELOC: 0x24 DIR32 _g_exe_00cc6310
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4e10() {
    ((Registrar*)g_exe_00cc6310)->reg((int)&g_exe_00c09b54, (int)&g_exe_00cc0a7c, 0x50, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c08bc8, 0x3, 0x0, 0x0, 0x0, 0x2);
}

// FUNCTION: SpinTires.exe 0x00be4e80 _FUN_00be4e80 size=46
// RELOC: 0xb DIR32 _g_exe_00c08c10
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c09b98
// RELOC: 0x24 DIR32 _g_exe_00cc6418
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4e80() {
    ((Registrar*)g_exe_00cc6418)->reg((int)&g_exe_00c09b98, (int)&g_exe_00cc0a7c, 0x18, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c08c10, 0x2, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be4ef0 _FUN_00be4ef0 size=46
// RELOC: 0xb DIR32 _g_exe_00c08c40
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c09be4
// RELOC: 0x24 DIR32 _g_exe_00cc65e0
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4ef0() {
    ((Registrar*)g_exe_00cc65e0)->reg((int)&g_exe_00c09be4, (int)&g_exe_00cc0a7c, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c08c40, 0x2, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be4f60 _FUN_00be4f60 size=46
// RELOC: 0xb DIR32 _g_exe_00c08c70
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c09c14
// RELOC: 0x24 DIR32 _g_exe_00cc6448
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4f60() {
    ((Registrar*)g_exe_00cc6448)->reg((int)&g_exe_00c09c14, (int)&g_exe_00cc0a7c, 0x18, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c08c70, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be4fd0 _FUN_00be4fd0 size=49
// RELOC: 0x7 DIR32 _g_exe_00c08e20
// RELOC: 0xe DIR32 _g_exe_00c08d78
// RELOC: 0x1d DIR32 _g_exe_00cc66d0
// RELOC: 0x22 DIR32 _g_exe_00c09c68
// RELOC: 0x27 DIR32 _g_exe_00cc6478
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be4fd0() {
    ((Registrar*)g_exe_00cc6478)->reg((int)&g_exe_00c09c68, (int)&g_exe_00cc66d0, 0x60, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c08d78, 0x7, (int)&g_exe_00c08e20, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5060 _FUN_00be5060 size=52
// RELOC: 0x7 DIR32 _g_exe_00c08f68
// RELOC: 0xe DIR32 _g_exe_00ca46d0
// RELOC: 0x15 DIR32 _g_exe_00c08f18
// RELOC: 0x20 DIR32 _g_exe_00cc0a7c
// RELOC: 0x25 DIR32 _g_exe_00c09c80
// RELOC: 0x2a DIR32 _g_exe_00cc66d0
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5060() {
    ((Registrar*)g_exe_00cc66d0)->reg((int)&g_exe_00c09c80, (int)&g_exe_00cc0a7c, 0x20, 0x0, 0x0, (int)&g_exe_00c08f18, 0x2, (int)&g_exe_00ca46d0, 0x4, (int)&g_exe_00c08f68, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be50e0 _FUN_00be50e0 size=49
// RELOC: 0x7 DIR32 _g_exe_00c09168
// RELOC: 0xe DIR32 _g_exe_00c090a8
// RELOC: 0x1d DIR32 _g_exe_00cc66d0
// RELOC: 0x22 DIR32 _g_exe_00c09d3c
// RELOC: 0x27 DIR32 _g_exe_00cc64f0
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be50e0() {
    ((Registrar*)g_exe_00cc64f0)->reg((int)&g_exe_00c09d3c, (int)&g_exe_00cc66d0, 0x60, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c090a8, 0x8, (int)&g_exe_00c09168, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5160 _FUN_00be5160 size=49
// RELOC: 0x7 DIR32 _g_exe_00c091dc
// RELOC: 0xe DIR32 _g_exe_00c091c4
// RELOC: 0x1d DIR32 _g_exe_00cc6478
// RELOC: 0x22 DIR32 _g_exe_00c09d6c
// RELOC: 0x27 DIR32 _g_exe_00cc6160
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5160() {
    ((Registrar*)g_exe_00cc6160)->reg((int)&g_exe_00c09d6c, (int)&g_exe_00cc6478, 0x70, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c091c4, 0x1, (int)&g_exe_00c091dc, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be51e0 _FUN_00be51e0 size=49
// RELOC: 0x7 DIR32 _g_exe_00c092c0
// RELOC: 0xe DIR32 _g_exe_00c09230
// RELOC: 0x1d DIR32 _g_exe_00cc66d0
// RELOC: 0x22 DIR32 _g_exe_00c09dc0
// RELOC: 0x27 DIR32 _g_exe_00cc65b0
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be51e0() {
    ((Registrar*)g_exe_00cc65b0)->reg((int)&g_exe_00c09dc0, (int)&g_exe_00cc66d0, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c09230, 0x6, (int)&g_exe_00c092c0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be53f0 _FUN_00be53f0 size=46
// RELOC: 0xb DIR32 _g_exe_00c0c938
// RELOC: 0x1a DIR32 _g_exe_00cc6b2c
// RELOC: 0x1f DIR32 _g_exe_00c0dd00
// RELOC: 0x24 DIR32 _g_exe_00cc6ae4
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be53f0() {
    ((Registrar*)g_exe_00cc6ae4)->reg((int)&g_exe_00c0dd00, (int)&g_exe_00cc6b2c, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0c938, 0x5, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5460 _FUN_00be5460 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc0a7c
// RELOC: 0x1c DIR32 _g_exe_00c0dd40
// RELOC: 0x21 DIR32 _g_exe_00cc6b2c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5460() {
    ((Registrar*)g_exe_00cc6b2c)->reg((int)&g_exe_00c0dd40, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5490 _FUN_00be5490 size=43
// RELOC: 0xb DIR32 _g_exe_00c0c9b0
// RELOC: 0x1c DIR32 _g_exe_00c0dd58
// RELOC: 0x21 DIR32 _g_exe_00cc6b5c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5490() {
    ((Registrar*)g_exe_00cc6b5c)->reg((int)&g_exe_00c0dd58, 0x0, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0c9b0, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be54c0 _FUN_00be54c0 size=46
// RELOC: 0xb DIR32 _g_exe_00c0c9f8
// RELOC: 0x1a DIR32 _g_exe_00cc6bd4
// RELOC: 0x1f DIR32 _g_exe_00c0ddb8
// RELOC: 0x24 DIR32 _g_exe_00cc6b8c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be54c0() {
    ((Registrar*)g_exe_00cc6b8c)->reg((int)&g_exe_00c0ddb8, (int)&g_exe_00cc6bd4, 0x18, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0c9f8, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5530 _FUN_00be5530 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc0a7c
// RELOC: 0x1c DIR32 _g_exe_00c0dde8
// RELOC: 0x21 DIR32 _g_exe_00cc6bd4
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5530() {
    ((Registrar*)g_exe_00cc6bd4)->reg((int)&g_exe_00c0dde8, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5560 _FUN_00be5560 size=46
// RELOC: 0xb DIR32 _g_exe_00c0ca28
// RELOC: 0x1a DIR32 _g_exe_00cc6c94
// RELOC: 0x1f DIR32 _g_exe_00c0ddf8
// RELOC: 0x24 DIR32 _g_exe_00cc6c04
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5560() {
    ((Registrar*)g_exe_00cc6c04)->reg((int)&g_exe_00c0ddf8, (int)&g_exe_00cc6c94, 0x14, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0ca28, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be55d0 _FUN_00be55d0 size=46
// RELOC: 0xb DIR32 _g_exe_00c0ca88
// RELOC: 0x1a DIR32 _g_exe_00cc6cc4
// RELOC: 0x1f DIR32 _g_exe_00c0de40
// RELOC: 0x24 DIR32 _g_exe_00cc6c4c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be55d0() {
    ((Registrar*)g_exe_00cc6c4c)->reg((int)&g_exe_00c0de40, (int)&g_exe_00cc6cc4, 0x18, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0ca88, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5640 _FUN_00be5640 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc0a7c
// RELOC: 0x1c DIR32 _g_exe_00c0de88
// RELOC: 0x21 DIR32 _g_exe_00cc6c94
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5640() {
    ((Registrar*)g_exe_00cc6c94)->reg((int)&g_exe_00c0de88, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5670 _FUN_00be5670 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc0a7c
// RELOC: 0x1c DIR32 _g_exe_00c0dea4
// RELOC: 0x21 DIR32 _g_exe_00cc6cc4
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5670() {
    ((Registrar*)g_exe_00cc6cc4)->reg((int)&g_exe_00c0dea4, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be56a0 _FUN_00be56a0 size=46
// RELOC: 0xb DIR32 _g_exe_00c0cae8
// RELOC: 0x1a DIR32 _g_exe_00cc6d3c
// RELOC: 0x1f DIR32 _g_exe_00c0debc
// RELOC: 0x24 DIR32 _g_exe_00cc6cf4
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be56a0() {
    ((Registrar*)g_exe_00cc6cf4)->reg((int)&g_exe_00c0debc, (int)&g_exe_00cc6d3c, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0cae8, 0xa, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5710 _FUN_00be5710 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc0a7c
// RELOC: 0x1c DIR32 _g_exe_00c0def0
// RELOC: 0x21 DIR32 _g_exe_00cc6d3c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5710() {
    ((Registrar*)g_exe_00cc6d3c)->reg((int)&g_exe_00c0def0, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5740 _FUN_00be5740 size=43
// RELOC: 0xb DIR32 _g_exe_00c0cbd8
// RELOC: 0x1c DIR32 _g_exe_00c0df04
// RELOC: 0x21 DIR32 _g_exe_00cc6d6c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5740() {
    ((Registrar*)g_exe_00cc6d6c)->reg((int)&g_exe_00c0df04, 0x0, 0x64, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0cbd8, 0xa, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5770 _FUN_00be5770 size=46
// RELOC: 0xb DIR32 _g_exe_00c0ccc8
// RELOC: 0x1f DIR32 _g_exe_00c0df64
// RELOC: 0x24 DIR32 _g_exe_00cc6d9c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5770() {
    ((Registrar*)g_exe_00cc6d9c)->reg((int)&g_exe_00c0df64, 0x0, 0xd0, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0ccc8, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be57a0 _FUN_00be57a0 size=43
// RELOC: 0xb DIR32 _g_exe_00c0cd10
// RELOC: 0x1c DIR32 _g_exe_00c0dfa4
// RELOC: 0x21 DIR32 _g_exe_00cc6dcc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be57a0() {
    ((Registrar*)g_exe_00cc6dcc)->reg((int)&g_exe_00c0dfa4, 0x0, 0x24, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0cd10, 0x9, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be57d0 _FUN_00be57d0 size=43
// RELOC: 0xb DIR32 _g_exe_00c0cde8
// RELOC: 0x1c DIR32 _g_exe_00c0dff0
// RELOC: 0x21 DIR32 _g_exe_00cc6dfc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be57d0() {
    ((Registrar*)g_exe_00cc6dfc)->reg((int)&g_exe_00c0dff0, 0x0, 0x48, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0cde8, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5800 _FUN_00be5800 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc6f04
// RELOC: 0x1c DIR32 _g_exe_00c0e028
// RELOC: 0x21 DIR32 _g_exe_00cc6e2c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5800() {
    ((Registrar*)g_exe_00cc6e2c)->reg((int)&g_exe_00c0e028, (int)&g_exe_00cc6f04, 0x18, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5870 _FUN_00be5870 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc6f34
// RELOC: 0x1c DIR32 _g_exe_00c0e074
// RELOC: 0x21 DIR32 _g_exe_00cc6e74
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5870() {
    ((Registrar*)g_exe_00cc6e74)->reg((int)&g_exe_00c0e074, (int)&g_exe_00cc6f34, 0x14, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be58e0 _FUN_00be58e0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc6f04
// RELOC: 0x1c DIR32 _g_exe_00c0e0b4
// RELOC: 0x21 DIR32 _g_exe_00cc6ebc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be58e0() {
    ((Registrar*)g_exe_00cc6ebc)->reg((int)&g_exe_00c0e0b4, (int)&g_exe_00cc6f04, 0x18, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5950 _FUN_00be5950 size=46
// RELOC: 0xb DIR32 _g_exe_00c0ce00
// RELOC: 0x1a DIR32 _g_exe_00cc6f34
// RELOC: 0x1f DIR32 _g_exe_00c0e0fc
// RELOC: 0x24 DIR32 _g_exe_00cc6f04
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5950() {
    ((Registrar*)g_exe_00cc6f04)->reg((int)&g_exe_00c0e0fc, (int)&g_exe_00cc6f34, 0x18, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0ce00, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5980 _FUN_00be5980 size=46
// RELOC: 0xb DIR32 _g_exe_00c0ce18
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c0e11c
// RELOC: 0x24 DIR32 _g_exe_00cc6f34
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5980() {
    ((Registrar*)g_exe_00cc6f34)->reg((int)&g_exe_00c0e11c, (int)&g_exe_00cc0a7c, 0x14, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0ce18, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be59f0 _FUN_00be59f0 size=46
// RELOC: 0xb DIR32 _g_exe_00c0ce30
// RELOC: 0x1a DIR32 _g_exe_00cc6fc4
// RELOC: 0x1f DIR32 _g_exe_00c0e144
// RELOC: 0x24 DIR32 _g_exe_00cc6f7c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be59f0() {
    ((Registrar*)g_exe_00cc6f7c)->reg((int)&g_exe_00c0e144, (int)&g_exe_00cc6fc4, 0x1c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0ce30, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5a60 _FUN_00be5a60 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc0a7c
// RELOC: 0x1c DIR32 _g_exe_00c0e17c
// RELOC: 0x21 DIR32 _g_exe_00cc6fc4
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5a60() {
    ((Registrar*)g_exe_00cc6fc4)->reg((int)&g_exe_00c0e17c, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5a90 _FUN_00be5a90 size=43
// RELOC: 0xb DIR32 _g_exe_00c0ce78
// RELOC: 0x1c DIR32 _g_exe_00c0e190
// RELOC: 0x21 DIR32 _g_exe_00cc6ff4
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5a90() {
    ((Registrar*)g_exe_00cc6ff4)->reg((int)&g_exe_00c0e190, 0x0, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0ce78, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5ac0 _FUN_00be5ac0 size=46
// RELOC: 0xb DIR32 _g_exe_00c0cec0
// RELOC: 0x1a DIR32 _g_exe_00cc709c
// RELOC: 0x1f DIR32 _g_exe_00c0e20c
// RELOC: 0x24 DIR32 _g_exe_00cc7024
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5ac0() {
    ((Registrar*)g_exe_00cc7024)->reg((int)&g_exe_00c0e20c, (int)&g_exe_00cc709c, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0cec0, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5b30 _FUN_00be5b30 size=43
// RELOC: 0xb DIR32 _g_exe_00c0ced8
// RELOC: 0x1c DIR32 _g_exe_00c0e248
// RELOC: 0x21 DIR32 _g_exe_00cc706c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5b30() {
    ((Registrar*)g_exe_00cc706c)->reg((int)&g_exe_00c0e248, 0x0, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0ced8, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5b60 _FUN_00be5b60 size=46
// RELOC: 0xb DIR32 _g_exe_00c0cf20
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c0e2ac
// RELOC: 0x24 DIR32 _g_exe_00cc709c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5b60() {
    ((Registrar*)g_exe_00cc709c)->reg((int)&g_exe_00c0e2ac, (int)&g_exe_00cc0a7c, 0x14, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0cf20, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5b90 _FUN_00be5b90 size=46
// RELOC: 0xb DIR32 _g_exe_00c0cf38
// RELOC: 0x1a DIR32 _g_exe_00cc7114
// RELOC: 0x1f DIR32 _g_exe_00c0e2c4
// RELOC: 0x24 DIR32 _g_exe_00cc70cc
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5b90() {
    ((Registrar*)g_exe_00cc70cc)->reg((int)&g_exe_00c0e2c4, (int)&g_exe_00cc7114, 0x34, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0cf38, 0x7, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5c00 _FUN_00be5c00 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc0a7c
// RELOC: 0x1c DIR32 _g_exe_00c0e304
// RELOC: 0x21 DIR32 _g_exe_00cc7114
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5c00() {
    ((Registrar*)g_exe_00cc7114)->reg((int)&g_exe_00c0e304, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5c30 _FUN_00be5c30 size=43
// RELOC: 0xb DIR32 _g_exe_00c0cfe0
// RELOC: 0x1c DIR32 _g_exe_00c0e31c
// RELOC: 0x21 DIR32 _g_exe_00cc7144
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5c30() {
    ((Registrar*)g_exe_00cc7144)->reg((int)&g_exe_00c0e31c, 0x0, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0cfe0, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5c60 _FUN_00be5c60 size=46
// RELOC: 0xb DIR32 _g_exe_00c0d010
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c0e344
// RELOC: 0x24 DIR32 _g_exe_00cc7174
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5c60() {
    ((Registrar*)g_exe_00cc7174)->reg((int)&g_exe_00c0e344, (int)&g_exe_00cc0a7c, 0x1c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0d010, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5cd0 _FUN_00be5cd0 size=46
// RELOC: 0xb DIR32 _g_exe_00c0d058
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c0e36c
// RELOC: 0x24 DIR32 _g_exe_00cc71bc
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5cd0() {
    ((Registrar*)g_exe_00cc71bc)->reg((int)&g_exe_00c0e36c, (int)&g_exe_00cc0a7c, 0x1c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0d058, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5d40 _FUN_00be5d40 size=46
// RELOC: 0xb DIR32 _g_exe_00c0d0a0
// RELOC: 0x1a DIR32 _g_exe_00cc724c
// RELOC: 0x1f DIR32 _g_exe_00c0e394
// RELOC: 0x24 DIR32 _g_exe_00cc7204
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5d40() {
    ((Registrar*)g_exe_00cc7204)->reg((int)&g_exe_00c0e394, (int)&g_exe_00cc724c, 0x14, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0d0a0, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5db0 _FUN_00be5db0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc0a7c
// RELOC: 0x1c DIR32 _g_exe_00c0e3d8
// RELOC: 0x21 DIR32 _g_exe_00cc724c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5db0() {
    ((Registrar*)g_exe_00cc724c)->reg((int)&g_exe_00c0e3d8, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5de0 _FUN_00be5de0 size=43
// RELOC: 0xb DIR32 _g_exe_00c0d0e8
// RELOC: 0x1c DIR32 _g_exe_00c0e3f4
// RELOC: 0x21 DIR32 _g_exe_00cc727c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5de0() {
    ((Registrar*)g_exe_00cc727c)->reg((int)&g_exe_00c0e3f4, 0x0, 0x60, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0d0e8, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5e10 _FUN_00be5e10 size=46
// RELOC: 0xb DIR32 _g_exe_00c0d148
// RELOC: 0x1a DIR32 _g_exe_00cc7384
// RELOC: 0x1f DIR32 _g_exe_00c0e450
// RELOC: 0x24 DIR32 _g_exe_00cc72ac
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5e10() {
    ((Registrar*)g_exe_00cc72ac)->reg((int)&g_exe_00c0e450, (int)&g_exe_00cc7384, 0x34, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0d148, 0x5, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5e80 _FUN_00be5e80 size=46
// RELOC: 0xb DIR32 _g_exe_00c0d1c0
// RELOC: 0x1a DIR32 _g_exe_00cc7384
// RELOC: 0x1f DIR32 _g_exe_00c0e498
// RELOC: 0x24 DIR32 _g_exe_00cc72f4
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5e80() {
    ((Registrar*)g_exe_00cc72f4)->reg((int)&g_exe_00c0e498, (int)&g_exe_00cc7384, 0x24, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0d1c0, 0x3, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be5ef0 _FUN_00be5ef0 size=46
// RELOC: 0xb DIR32 _g_exe_00c0d208
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c0e4d8
// RELOC: 0x24 DIR32 _g_exe_00cc733c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5ef0() {
    ((Registrar*)g_exe_00cc733c)->reg((int)&g_exe_00c0e4d8, (int)&g_exe_00cc0a7c, 0x10, 0x0, 0x1, 0x0, 0x0, (int)&g_exe_00c0d208, 0x1, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be5f60 _FUN_00be5f60 size=49
// RELOC: 0xb DIR32 _g_exe_00c0d274
// RELOC: 0x12 DIR32 _g_exe_00c0d260
// RELOC: 0x1d DIR32 _g_exe_00cc0a7c
// RELOC: 0x22 DIR32 _g_exe_00c0e510
// RELOC: 0x27 DIR32 _g_exe_00cc7384
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5f60() {
    ((Registrar*)g_exe_00cc7384)->reg((int)&g_exe_00c0e510, (int)&g_exe_00cc0a7c, 0xc, 0x0, 0x0, (int)&g_exe_00c0d260, 0x1, (int)&g_exe_00c0d274, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5fa0 _FUN_00be5fa0 size=43
// RELOC: 0xb DIR32 _g_exe_00c0d2a8
// RELOC: 0x1c DIR32 _g_exe_00c0e528
// RELOC: 0x21 DIR32 _g_exe_00cc73b4
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5fa0() {
    ((Registrar*)g_exe_00cc73b4)->reg((int)&g_exe_00c0e528, 0x0, 0x28, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0d2a8, 0xa, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be5fd0 _FUN_00be5fd0 size=52
// RELOC: 0x7 DIR32 _g_exe_00c0d560
// RELOC: 0xe DIR32 _g_exe_00c0d398
// RELOC: 0x20 DIR32 _g_exe_00cc0a7c
// RELOC: 0x25 DIR32 _g_exe_00c0e574
// RELOC: 0x2a DIR32 _g_exe_00cc73e4
// RELOC: 0x2f REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be5fd0() {
    ((Registrar*)g_exe_00cc73e4)->reg((int)&g_exe_00c0e574, (int)&g_exe_00cc0a7c, 0x1a0, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0d398, 0x13, (int)&g_exe_00c0d560, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be6050 _FUN_00be6050 size=46
// RELOC: 0xb DIR32 _g_exe_00c0d5b0
// RELOC: 0x1f DIR32 _g_exe_00c0e594
// RELOC: 0x24 DIR32 _g_exe_00cc742c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6050() {
    ((Registrar*)g_exe_00cc742c)->reg((int)&g_exe_00c0e594, 0x0, 0xe0, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0d5b0, 0x11, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be6080 _FUN_00be6080 size=49
// RELOC: 0xb DIR32 _g_exe_00c0d748
// RELOC: 0x1d DIR32 _g_exe_00cc4b40
// RELOC: 0x22 DIR32 _g_exe_00c0a724
// RELOC: 0x27 DIR32 _g_exe_00cc745c
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6080() {
    ((Registrar*)g_exe_00cc745c)->reg((int)&g_exe_00c0a724, (int)&g_exe_00cc4b40, 0xd4, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0d748, 0x19, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6100 _FUN_00be6100 size=46
// RELOC: 0xf DIR32 _g_exe_00c0e750
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c0e770
// RELOC: 0x24 DIR32 _g_exe_00cc74a4
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6100() {
    ((Registrar*)g_exe_00cc74a4)->reg((int)&g_exe_00c0e770, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, (int)&g_exe_00c0e750, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6170 _FUN_00be6170 size=43
// RELOC: 0xb DIR32 _g_exe_00c0e9ac
// RELOC: 0x1c DIR32 _g_exe_00c0ee70
// RELOC: 0x21 DIR32 _g_exe_00cc74ec
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6170() {
    ((Registrar*)g_exe_00cc74ec)->reg((int)&g_exe_00c0ee70, 0x0, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0e9ac, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be61a0 _FUN_00be61a0 size=43
// RELOC: 0xb DIR32 _g_exe_00c0e9dc
// RELOC: 0x1c DIR32 _g_exe_00c0ef48
// RELOC: 0x21 DIR32 _g_exe_00cc751c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be61a0() {
    ((Registrar*)g_exe_00cc751c)->reg((int)&g_exe_00c0ef48, 0x0, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0e9dc, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be61d0 _FUN_00be61d0 size=43
// RELOC: 0xb DIR32 _g_exe_00c0ea0c
// RELOC: 0x1c DIR32 _g_exe_00c0f028
// RELOC: 0x21 DIR32 _g_exe_00cc754c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be61d0() {
    ((Registrar*)g_exe_00cc754c)->reg((int)&g_exe_00c0f028, 0x0, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0ea0c, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6200 _FUN_00be6200 size=43
// RELOC: 0xb DIR32 _g_exe_00c0ea3c
// RELOC: 0x1c DIR32 _g_exe_00c0f118
// RELOC: 0x21 DIR32 _g_exe_00cc757c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6200() {
    ((Registrar*)g_exe_00cc757c)->reg((int)&g_exe_00c0f118, 0x0, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0ea3c, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6230 _FUN_00be6230 size=43
// RELOC: 0xb DIR32 _g_exe_00c0ea6c
// RELOC: 0x1c DIR32 _g_exe_00c0f200
// RELOC: 0x21 DIR32 _g_exe_00cc75ac
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6230() {
    ((Registrar*)g_exe_00cc75ac)->reg((int)&g_exe_00c0f200, 0x0, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0ea6c, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6260 _FUN_00be6260 size=43
// RELOC: 0xb DIR32 _g_exe_00c0ea9c
// RELOC: 0x1c DIR32 _g_exe_00c0f2f8
// RELOC: 0x21 DIR32 _g_exe_00cc75dc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6260() {
    ((Registrar*)g_exe_00cc75dc)->reg((int)&g_exe_00c0f2f8, 0x0, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0ea9c, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6290 _FUN_00be6290 size=46
// RELOC: 0xb DIR32 _g_exe_00c0eb90
// RELOC: 0x12 DIR32 _g_exe_00c0eb68
// RELOC: 0x1f DIR32 _g_exe_00c0f410
// RELOC: 0x24 DIR32 _g_exe_00cc760c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6290() {
    ((Registrar*)g_exe_00cc760c)->reg((int)&g_exe_00c0f410, 0x0, 0x40, 0x0, 0x0, (int)&g_exe_00c0eb68, 0x1, (int)&g_exe_00c0eb90, 0xd, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be62c0 _FUN_00be62c0 size=46
// RELOC: 0xb DIR32 _g_exe_00c0ecd8
// RELOC: 0x12 DIR32 _g_exe_00c0eb7c
// RELOC: 0x1f DIR32 _g_exe_00c0f444
// RELOC: 0x24 DIR32 _g_exe_00cc763c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be62c0() {
    ((Registrar*)g_exe_00cc763c)->reg((int)&g_exe_00c0f444, 0x0, 0x8, 0x0, 0x0, (int)&g_exe_00c0eb7c, 0x1, (int)&g_exe_00c0ecd8, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be62f0 _FUN_00be62f0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc74ec
// RELOC: 0x1c DIR32 _g_exe_00c0f480
// RELOC: 0x21 DIR32 _g_exe_00cc766c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be62f0() {
    ((Registrar*)g_exe_00cc766c)->reg((int)&g_exe_00c0f480, (int)&g_exe_00cc74ec, 0x10, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6320 _FUN_00be6320 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc751c
// RELOC: 0x1c DIR32 _g_exe_00c0f4cc
// RELOC: 0x21 DIR32 _g_exe_00cc769c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6320() {
    ((Registrar*)g_exe_00cc769c)->reg((int)&g_exe_00c0f4cc, (int)&g_exe_00cc751c, 0x10, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6350 _FUN_00be6350 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc754c
// RELOC: 0x1c DIR32 _g_exe_00c0f510
// RELOC: 0x21 DIR32 _g_exe_00cc76cc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6350() {
    ((Registrar*)g_exe_00cc76cc)->reg((int)&g_exe_00c0f510, (int)&g_exe_00cc754c, 0x10, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6380 _FUN_00be6380 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc757c
// RELOC: 0x1c DIR32 _g_exe_00c0f55c
// RELOC: 0x21 DIR32 _g_exe_00cc76fc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6380() {
    ((Registrar*)g_exe_00cc76fc)->reg((int)&g_exe_00c0f55c, (int)&g_exe_00cc757c, 0x10, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be63b0 _FUN_00be63b0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc75ac
// RELOC: 0x1c DIR32 _g_exe_00c0f5a4
// RELOC: 0x21 DIR32 _g_exe_00cc772c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be63b0() {
    ((Registrar*)g_exe_00cc772c)->reg((int)&g_exe_00c0f5a4, (int)&g_exe_00cc75ac, 0x10, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be63e0 _FUN_00be63e0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc75dc
// RELOC: 0x1c DIR32 _g_exe_00c0f5f8
// RELOC: 0x21 DIR32 _g_exe_00cc775c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be63e0() {
    ((Registrar*)g_exe_00cc775c)->reg((int)&g_exe_00c0f5f8, (int)&g_exe_00cc75dc, 0x10, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6410 _FUN_00be6410 size=40
// RELOC: 0x19 DIR32 _g_exe_00c0f664
// RELOC: 0x1e DIR32 _g_exe_00cc778c
// RELOC: 0x23 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6410() {
    ((Registrar*)g_exe_00cc778c)->reg((int)&g_exe_00c0f664, 0x0, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6440 _FUN_00be6440 size=46
// RELOC: 0xb DIR32 _g_exe_00c0ed20
// RELOC: 0x1a DIR32 _g_exe_00cc778c
// RELOC: 0x1f DIR32 _g_exe_00c0f698
// RELOC: 0x24 DIR32 _g_exe_00cc77bc
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6440() {
    ((Registrar*)g_exe_00cc77bc)->reg((int)&g_exe_00c0f698, (int)&g_exe_00cc778c, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0ed20, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6470 _FUN_00be6470 size=46
// RELOC: 0xb DIR32 _g_exe_00c0ed50
// RELOC: 0x1a DIR32 _g_exe_00cc77bc
// RELOC: 0x1f DIR32 _g_exe_00c0f6e4
// RELOC: 0x24 DIR32 _g_exe_00cc77ec
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6470() {
    ((Registrar*)g_exe_00cc77ec)->reg((int)&g_exe_00c0f6e4, (int)&g_exe_00cc77bc, 0x1c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0ed50, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be64a0 _FUN_00be64a0 size=55
// RELOC: 0x5 DIR32 _g_exe_00c0eda8
// RELOC: 0xe DIR32 _g_exe_00c0edb0
// RELOC: 0x15 DIR32 _g_exe_00c0eb20
// RELOC: 0x23 DIR32 _g_exe_00cc0a7c
// RELOC: 0x28 DIR32 _g_exe_00c0f724
// RELOC: 0x2d DIR32 _g_exe_00cc781c
// RELOC: 0x32 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be64a0() {
    ((Registrar*)g_exe_00cc781c)->reg((int)&g_exe_00c0f724, (int)&g_exe_00cc0a7c, 0x88, 0x0, 0x0, (int)&g_exe_00c0eb20, 0x2, (int)&g_exe_00c0edb0, 0x8, 0x0, (int)&g_exe_00c0eda8, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be6520 _FUN_00be6520 size=46
// RELOC: 0xb DIR32 _g_exe_00c0f768
// RELOC: 0x1a DIR32 _g_exe_00cc74a4
// RELOC: 0x1f DIR32 _g_exe_00c0fb4c
// RELOC: 0x24 DIR32 _g_exe_00cc7864
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6520() {
    ((Registrar*)g_exe_00cc7864)->reg((int)&g_exe_00c0fb4c, (int)&g_exe_00cc74a4, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0f768, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6590 _FUN_00be6590 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc793c
// RELOC: 0x1c DIR32 _g_exe_00c0fb84
// RELOC: 0x21 DIR32 _g_exe_00cc78ac
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6590() {
    ((Registrar*)g_exe_00cc78ac)->reg((int)&g_exe_00c0fb84, (int)&g_exe_00cc793c, 0x1c, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be65c0 _FUN_00be65c0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc796c
// RELOC: 0x1c DIR32 _g_exe_00c0fbd4
// RELOC: 0x21 DIR32 _g_exe_00cc78dc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be65c0() {
    ((Registrar*)g_exe_00cc78dc)->reg((int)&g_exe_00c0fbd4, (int)&g_exe_00cc796c, 0x1c, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be65f0 _FUN_00be65f0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc799c
// RELOC: 0x1c DIR32 _g_exe_00c0fc20
// RELOC: 0x21 DIR32 _g_exe_00cc790c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be65f0() {
    ((Registrar*)g_exe_00cc790c)->reg((int)&g_exe_00c0fc20, (int)&g_exe_00cc799c, 0x1c, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6620 _FUN_00be6620 size=46
// RELOC: 0xb DIR32 _g_exe_00c0f798
// RELOC: 0x1a DIR32 _g_exe_00cc7b7c
// RELOC: 0x1f DIR32 _g_exe_00c0fc6c
// RELOC: 0x24 DIR32 _g_exe_00cc793c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6620() {
    ((Registrar*)g_exe_00cc793c)->reg((int)&g_exe_00c0fc6c, (int)&g_exe_00cc7b7c, 0x1c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0f798, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6650 _FUN_00be6650 size=46
// RELOC: 0xb DIR32 _g_exe_00c0f7e0
// RELOC: 0x1a DIR32 _g_exe_00cc7bac
// RELOC: 0x1f DIR32 _g_exe_00c0fce0
// RELOC: 0x24 DIR32 _g_exe_00cc796c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6650() {
    ((Registrar*)g_exe_00cc796c)->reg((int)&g_exe_00c0fce0, (int)&g_exe_00cc7bac, 0x1c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0f7e0, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6680 _FUN_00be6680 size=46
// RELOC: 0xb DIR32 _g_exe_00c0f828
// RELOC: 0x1a DIR32 _g_exe_00cc7bdc
// RELOC: 0x1f DIR32 _g_exe_00c0fd54
// RELOC: 0x24 DIR32 _g_exe_00cc799c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6680() {
    ((Registrar*)g_exe_00cc799c)->reg((int)&g_exe_00c0fd54, (int)&g_exe_00cc7bdc, 0x1c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0f828, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be66b0 _FUN_00be66b0 size=43
// RELOC: 0xb DIR32 _g_exe_00c0f870
// RELOC: 0x1c DIR32 _g_exe_00c0fdc8
// RELOC: 0x21 DIR32 _g_exe_00cc79cc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be66b0() {
    ((Registrar*)g_exe_00cc79cc)->reg((int)&g_exe_00c0fdc8, 0x0, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0f870, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be66e0 _FUN_00be66e0 size=43
// RELOC: 0xb DIR32 _g_exe_00c0f888
// RELOC: 0x1c DIR32 _g_exe_00c0fdfc
// RELOC: 0x21 DIR32 _g_exe_00cc79fc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be66e0() {
    ((Registrar*)g_exe_00cc79fc)->reg((int)&g_exe_00c0fdfc, 0x0, 0x12, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0f888, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6710 _FUN_00be6710 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc7a8c
// RELOC: 0x1c DIR32 _g_exe_00c0fe30
// RELOC: 0x21 DIR32 _g_exe_00cc7a2c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6710() {
    ((Registrar*)g_exe_00cc7a2c)->reg((int)&g_exe_00c0fe30, (int)&g_exe_00cc7a8c, 0x30, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6740 _FUN_00be6740 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc7abc
// RELOC: 0x1c DIR32 _g_exe_00c0fe70
// RELOC: 0x21 DIR32 _g_exe_00cc7a5c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6740() {
    ((Registrar*)g_exe_00cc7a5c)->reg((int)&g_exe_00c0fe70, (int)&g_exe_00cc7abc, 0x30, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6770 _FUN_00be6770 size=43
// RELOC: 0xb DIR32 _g_exe_00c0fab0
// RELOC: 0x1c DIR32 _g_exe_00c0feac
// RELOC: 0x21 DIR32 _g_exe_00cc7a8c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6770() {
    ((Registrar*)g_exe_00cc7a8c)->reg((int)&g_exe_00c0feac, 0x0, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0fab0, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be67a0 _FUN_00be67a0 size=43
// RELOC: 0xb DIR32 _g_exe_00c0faf8
// RELOC: 0x1c DIR32 _g_exe_00c0ff00
// RELOC: 0x21 DIR32 _g_exe_00cc7abc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be67a0() {
    ((Registrar*)g_exe_00cc7abc)->reg((int)&g_exe_00c0ff00, 0x0, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0faf8, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be67d0 _FUN_00be67d0 size=40
// RELOC: 0x19 DIR32 _g_exe_00c0ff54
// RELOC: 0x1e DIR32 _g_exe_00cc7aec
// RELOC: 0x23 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be67d0() {
    ((Registrar*)g_exe_00cc7aec)->reg((int)&g_exe_00c0ff54, 0x0, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6800 _FUN_00be6800 size=40
// RELOC: 0x19 DIR32 _g_exe_00c0ff98
// RELOC: 0x1e DIR32 _g_exe_00cc7b1c
// RELOC: 0x23 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6800() {
    ((Registrar*)g_exe_00cc7b1c)->reg((int)&g_exe_00c0ff98, 0x0, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6830 _FUN_00be6830 size=40
// RELOC: 0x19 DIR32 _g_exe_00c0ffd8
// RELOC: 0x1e DIR32 _g_exe_00cc7b4c
// RELOC: 0x23 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6830() {
    ((Registrar*)g_exe_00cc7b4c)->reg((int)&g_exe_00c0ffd8, 0x0, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6860 _FUN_00be6860 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc7c3c
// RELOC: 0x1c DIR32 _g_exe_00c10020
// RELOC: 0x21 DIR32 _g_exe_00cc7b7c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6860() {
    ((Registrar*)g_exe_00cc7b7c)->reg((int)&g_exe_00c10020, (int)&g_exe_00cc7c3c, 0x10, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6890 _FUN_00be6890 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc7c9c
// RELOC: 0x1c DIR32 _g_exe_00c10068
// RELOC: 0x21 DIR32 _g_exe_00cc7bac
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6890() {
    ((Registrar*)g_exe_00cc7bac)->reg((int)&g_exe_00c10068, (int)&g_exe_00cc7c9c, 0x10, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be68c0 _FUN_00be68c0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc7cfc
// RELOC: 0x1c DIR32 _g_exe_00c100ac
// RELOC: 0x21 DIR32 _g_exe_00cc7bdc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be68c0() {
    ((Registrar*)g_exe_00cc7bdc)->reg((int)&g_exe_00c100ac, (int)&g_exe_00cc7cfc, 0x10, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be68f0 _FUN_00be68f0 size=46
// RELOC: 0xb DIR32 _g_exe_00c0f8b8
// RELOC: 0x1a DIR32 _g_exe_00cc7b4c
// RELOC: 0x1f DIR32 _g_exe_00c100f0
// RELOC: 0x24 DIR32 _g_exe_00cc7c0c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be68f0() {
    ((Registrar*)g_exe_00cc7c0c)->reg((int)&g_exe_00c100f0, (int)&g_exe_00cc7b4c, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0f8b8, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6920 _FUN_00be6920 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc7c0c
// RELOC: 0x1c DIR32 _g_exe_00c101b8
// RELOC: 0x21 DIR32 _g_exe_00cc7c3c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6920() {
    ((Registrar*)g_exe_00cc7c3c)->reg((int)&g_exe_00c101b8, (int)&g_exe_00cc7c0c, 0x10, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6950 _FUN_00be6950 size=46
// RELOC: 0xb DIR32 _g_exe_00c0f8e8
// RELOC: 0x1a DIR32 _g_exe_00cc7b4c
// RELOC: 0x1f DIR32 _g_exe_00c10250
// RELOC: 0x24 DIR32 _g_exe_00cc7c6c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6950() {
    ((Registrar*)g_exe_00cc7c6c)->reg((int)&g_exe_00c10250, (int)&g_exe_00cc7b4c, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0f8e8, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6980 _FUN_00be6980 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc7c6c
// RELOC: 0x1c DIR32 _g_exe_00c10318
// RELOC: 0x21 DIR32 _g_exe_00cc7c9c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6980() {
    ((Registrar*)g_exe_00cc7c9c)->reg((int)&g_exe_00c10318, (int)&g_exe_00cc7c6c, 0x10, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be69b0 _FUN_00be69b0 size=46
// RELOC: 0xb DIR32 _g_exe_00c0f918
// RELOC: 0x1a DIR32 _g_exe_00cc7b4c
// RELOC: 0x1f DIR32 _g_exe_00c103a8
// RELOC: 0x24 DIR32 _g_exe_00cc7ccc
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be69b0() {
    ((Registrar*)g_exe_00cc7ccc)->reg((int)&g_exe_00c103a8, (int)&g_exe_00cc7b4c, 0x10, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0f918, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be69e0 _FUN_00be69e0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc7ccc
// RELOC: 0x1c DIR32 _g_exe_00c10460
// RELOC: 0x21 DIR32 _g_exe_00cc7cfc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be69e0() {
    ((Registrar*)g_exe_00cc7cfc)->reg((int)&g_exe_00c10460, (int)&g_exe_00cc7ccc, 0x10, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6a10 _FUN_00be6a10 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc7dec
// RELOC: 0x1c DIR32 _g_exe_00c104e8
// RELOC: 0x21 DIR32 _g_exe_00cc7d2c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6a10() {
    ((Registrar*)g_exe_00cc7d2c)->reg((int)&g_exe_00c104e8, (int)&g_exe_00cc7dec, 0x30, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6a40 _FUN_00be6a40 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc7e1c
// RELOC: 0x1c DIR32 _g_exe_00c10534
// RELOC: 0x21 DIR32 _g_exe_00cc7d5c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6a40() {
    ((Registrar*)g_exe_00cc7d5c)->reg((int)&g_exe_00c10534, (int)&g_exe_00cc7e1c, 0x30, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6a70 _FUN_00be6a70 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc7e4c
// RELOC: 0x1c DIR32 _g_exe_00c10580
// RELOC: 0x21 DIR32 _g_exe_00cc7d8c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6a70() {
    ((Registrar*)g_exe_00cc7d8c)->reg((int)&g_exe_00c10580, (int)&g_exe_00cc7e4c, 0x30, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6aa0 _FUN_00be6aa0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc7e7c
// RELOC: 0x1c DIR32 _g_exe_00c105cc
// RELOC: 0x21 DIR32 _g_exe_00cc7dbc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6aa0() {
    ((Registrar*)g_exe_00cc7dbc)->reg((int)&g_exe_00c105cc, (int)&g_exe_00cc7e7c, 0x30, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6ad0 _FUN_00be6ad0 size=46
// RELOC: 0xb DIR32 _g_exe_00c0f948
// RELOC: 0x1a DIR32 _g_exe_00cc7f9c
// RELOC: 0x1f DIR32 _g_exe_00c10618
// RELOC: 0x24 DIR32 _g_exe_00cc7dec
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6ad0() {
    ((Registrar*)g_exe_00cc7dec)->reg((int)&g_exe_00c10618, (int)&g_exe_00cc7f9c, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0f948, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6b00 _FUN_00be6b00 size=46
// RELOC: 0xb DIR32 _g_exe_00c0f960
// RELOC: 0x1a DIR32 _g_exe_00cc7fcc
// RELOC: 0x1f DIR32 _g_exe_00c10684
// RELOC: 0x24 DIR32 _g_exe_00cc7e1c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6b00() {
    ((Registrar*)g_exe_00cc7e1c)->reg((int)&g_exe_00c10684, (int)&g_exe_00cc7fcc, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0f960, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6b30 _FUN_00be6b30 size=46
// RELOC: 0xb DIR32 _g_exe_00c0f978
// RELOC: 0x1a DIR32 _g_exe_00cc7ffc
// RELOC: 0x1f DIR32 _g_exe_00c106f0
// RELOC: 0x24 DIR32 _g_exe_00cc7e4c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6b30() {
    ((Registrar*)g_exe_00cc7e4c)->reg((int)&g_exe_00c106f0, (int)&g_exe_00cc7ffc, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0f978, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6b60 _FUN_00be6b60 size=46
// RELOC: 0xb DIR32 _g_exe_00c0f990
// RELOC: 0x1a DIR32 _g_exe_00cc802c
// RELOC: 0x1f DIR32 _g_exe_00c1075c
// RELOC: 0x24 DIR32 _g_exe_00cc7e7c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6b60() {
    ((Registrar*)g_exe_00cc7e7c)->reg((int)&g_exe_00c1075c, (int)&g_exe_00cc802c, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0f990, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6b90 _FUN_00be6b90 size=43
// RELOC: 0xb DIR32 _g_exe_00c0f9a8
// RELOC: 0x1c DIR32 _g_exe_00c107cc
// RELOC: 0x21 DIR32 _g_exe_00cc7eac
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6b90() {
    ((Registrar*)g_exe_00cc7eac)->reg((int)&g_exe_00c107cc, 0x0, 0x3, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0f9a8, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6bc0 _FUN_00be6bc0 size=46
// RELOC: 0xb DIR32 _g_exe_00c0f9c0
// RELOC: 0x1a DIR32 _g_exe_00cc7eac
// RELOC: 0x1f DIR32 _g_exe_00c10804
// RELOC: 0x24 DIR32 _g_exe_00cc7edc
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6bc0() {
    ((Registrar*)g_exe_00cc7edc)->reg((int)&g_exe_00c10804, (int)&g_exe_00cc7eac, 0x4, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0f9c0, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6bf0 _FUN_00be6bf0 size=46
// RELOC: 0xb DIR32 _g_exe_00c0f9d8
// RELOC: 0x1a DIR32 _g_exe_00cc7eac
// RELOC: 0x1f DIR32 _g_exe_00c10840
// RELOC: 0x24 DIR32 _g_exe_00cc7f0c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6bf0() {
    ((Registrar*)g_exe_00cc7f0c)->reg((int)&g_exe_00c10840, (int)&g_exe_00cc7eac, 0x5, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0f9d8, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6c20 _FUN_00be6c20 size=46
// RELOC: 0xb DIR32 _g_exe_00c0fa08
// RELOC: 0x1a DIR32 _g_exe_00cc7eac
// RELOC: 0x1f DIR32 _g_exe_00c1087c
// RELOC: 0x24 DIR32 _g_exe_00cc7f3c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6c20() {
    ((Registrar*)g_exe_00cc7f3c)->reg((int)&g_exe_00c1087c, (int)&g_exe_00cc7eac, 0x6, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0fa08, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6c50 _FUN_00be6c50 size=43
// RELOC: 0xb DIR32 _g_exe_00c0fa38
// RELOC: 0x1c DIR32 _g_exe_00c108b8
// RELOC: 0x21 DIR32 _g_exe_00cc7f6c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6c50() {
    ((Registrar*)g_exe_00cc7f6c)->reg((int)&g_exe_00c108b8, 0x0, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0fa38, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6c80 _FUN_00be6c80 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc805c
// RELOC: 0x1c DIR32 _g_exe_00c108ec
// RELOC: 0x21 DIR32 _g_exe_00cc7f9c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6c80() {
    ((Registrar*)g_exe_00cc7f9c)->reg((int)&g_exe_00c108ec, (int)&g_exe_00cc805c, 0xc, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6cb0 _FUN_00be6cb0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc808c
// RELOC: 0x1c DIR32 _g_exe_00c10930
// RELOC: 0x21 DIR32 _g_exe_00cc7fcc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6cb0() {
    ((Registrar*)g_exe_00cc7fcc)->reg((int)&g_exe_00c10930, (int)&g_exe_00cc808c, 0xc, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6ce0 _FUN_00be6ce0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc80bc
// RELOC: 0x1c DIR32 _g_exe_00c10974
// RELOC: 0x21 DIR32 _g_exe_00cc7ffc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6ce0() {
    ((Registrar*)g_exe_00cc7ffc)->reg((int)&g_exe_00c10974, (int)&g_exe_00cc80bc, 0xc, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6d10 _FUN_00be6d10 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc80ec
// RELOC: 0x1c DIR32 _g_exe_00c109b8
// RELOC: 0x21 DIR32 _g_exe_00cc802c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6d10() {
    ((Registrar*)g_exe_00cc802c)->reg((int)&g_exe_00c109b8, (int)&g_exe_00cc80ec, 0xc, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6d40 _FUN_00be6d40 size=43
// RELOC: 0xb DIR32 _g_exe_00c0fa50
// RELOC: 0x1c DIR32 _g_exe_00c109fc
// RELOC: 0x21 DIR32 _g_exe_00cc805c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6d40() {
    ((Registrar*)g_exe_00cc805c)->reg((int)&g_exe_00c109fc, 0x0, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0fa50, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6d70 _FUN_00be6d70 size=43
// RELOC: 0xb DIR32 _g_exe_00c0fa68
// RELOC: 0x1c DIR32 _g_exe_00c10a78
// RELOC: 0x21 DIR32 _g_exe_00cc808c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6d70() {
    ((Registrar*)g_exe_00cc808c)->reg((int)&g_exe_00c10a78, 0x0, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0fa68, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6da0 _FUN_00be6da0 size=43
// RELOC: 0xb DIR32 _g_exe_00c0fa80
// RELOC: 0x1c DIR32 _g_exe_00c10af0
// RELOC: 0x21 DIR32 _g_exe_00cc80bc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6da0() {
    ((Registrar*)g_exe_00cc80bc)->reg((int)&g_exe_00c10af0, 0x0, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0fa80, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6dd0 _FUN_00be6dd0 size=43
// RELOC: 0xb DIR32 _g_exe_00c0fa98
// RELOC: 0x1c DIR32 _g_exe_00c10b68
// RELOC: 0x21 DIR32 _g_exe_00cc80ec
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6dd0() {
    ((Registrar*)g_exe_00cc80ec)->reg((int)&g_exe_00c10b68, 0x0, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c0fa98, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6e00 _FUN_00be6e00 size=49
// RELOC: 0xb DIR32 _g_exe_00c114a8
// RELOC: 0x1d DIR32 _g_exe_00cc83bc
// RELOC: 0x22 DIR32 _g_exe_00c11cd4
// RELOC: 0x27 DIR32 _g_exe_00cc811c
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6e00() {
    ((Registrar*)g_exe_00cc811c)->reg((int)&g_exe_00c11cd4, (int)&g_exe_00cc83bc, 0x80, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c114a8, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6e80 _FUN_00be6e80 size=49
// RELOC: 0xb DIR32 _g_exe_00c11508
// RELOC: 0x1d DIR32 _g_exe_00cc83bc
// RELOC: 0x22 DIR32 _g_exe_00c11d14
// RELOC: 0x27 DIR32 _g_exe_00cc8164
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6e80() {
    ((Registrar*)g_exe_00cc8164)->reg((int)&g_exe_00c11d14, (int)&g_exe_00cc83bc, 0x90, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c11508, 0x6, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6f00 _FUN_00be6f00 size=46
// RELOC: 0xb DIR32 _g_exe_00c11598
// RELOC: 0x1a DIR32 _g_exe_00cc83bc
// RELOC: 0x1f DIR32 _g_exe_00c11d54
// RELOC: 0x24 DIR32 _g_exe_00cc81ac
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6f00() {
    ((Registrar*)g_exe_00cc81ac)->reg((int)&g_exe_00c11d54, (int)&g_exe_00cc83bc, 0x54, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c11598, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6f80 _FUN_00be6f80 size=43
// RELOC: 0xb DIR32 _g_exe_00ca69f0
// RELOC: 0x1c DIR32 _g_exe_00c11d80
// RELOC: 0x21 DIR32 _g_exe_00cc81f4
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6f80() {
    ((Registrar*)g_exe_00cc81f4)->reg((int)&g_exe_00c11d80, 0x0, 0x18, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00ca69f0, 0x8, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be6fb0 _FUN_00be6fb0 size=49
// RELOC: 0xb DIR32 _g_exe_00c11604
// RELOC: 0x12 DIR32 _g_exe_00c115f0
// RELOC: 0x1d DIR32 _g_exe_00cc83bc
// RELOC: 0x22 DIR32 _g_exe_00c11dcc
// RELOC: 0x27 DIR32 _g_exe_00cc8224
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be6fb0() {
    ((Registrar*)g_exe_00cc8224)->reg((int)&g_exe_00c11dcc, (int)&g_exe_00cc83bc, 0x68, 0x0, 0x0, (int)&g_exe_00c115f0, 0x1, (int)&g_exe_00c11604, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7040 _FUN_00be7040 size=46
// RELOC: 0xb DIR32 _g_exe_00ca6ab0
// RELOC: 0x1a DIR32 _g_exe_00cc86ec
// RELOC: 0x1f DIR32 _g_exe_00c11e38
// RELOC: 0x24 DIR32 _g_exe_00cc826c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7040() {
    ((Registrar*)g_exe_00cc826c)->reg((int)&g_exe_00c11e38, (int)&g_exe_00cc86ec, 0x34, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00ca6ab0, 0x5, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be70b0 _FUN_00be70b0 size=43
// RELOC: 0xb DIR32 _g_exe_00c11670
// RELOC: 0x1c DIR32 _g_exe_00c11e60
// RELOC: 0x21 DIR32 _g_exe_00cc82b4
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be70b0() {
    ((Registrar*)g_exe_00cc82b4)->reg((int)&g_exe_00c11e60, 0x0, 0x6, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c11670, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be70e0 _FUN_00be70e0 size=43
// RELOC: 0xb DIR32 _g_exe_00c116b8
// RELOC: 0x1c DIR32 _g_exe_00c11ea4
// RELOC: 0x21 DIR32 _g_exe_00cc82e4
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be70e0() {
    ((Registrar*)g_exe_00cc82e4)->reg((int)&g_exe_00c11ea4, 0x0, 0x18, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c116b8, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7110 _FUN_00be7110 size=46
// RELOC: 0xb DIR32 _g_exe_00c116e8
// RELOC: 0x1a DIR32 _g_exe_00cc83bc
// RELOC: 0x1f DIR32 _g_exe_00c11ee8
// RELOC: 0x24 DIR32 _g_exe_00cc8314
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7110() {
    ((Registrar*)g_exe_00cc8314)->reg((int)&g_exe_00c11ee8, (int)&g_exe_00cc83bc, 0x68, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c116e8, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be71a0 _FUN_00be71a0 size=43
// RELOC: 0xb DIR32 _g_exe_00ca6b28
// RELOC: 0x1c DIR32 _g_exe_00c11f28
// RELOC: 0x21 DIR32 _g_exe_00cc835c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be71a0() {
    ((Registrar*)g_exe_00cc835c)->reg((int)&g_exe_00c11f28, 0x0, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00ca6b28, 0x5, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be71d0 _FUN_00be71d0 size=43
// RELOC: 0xb DIR32 _g_exe_00c11768
// RELOC: 0x1c DIR32 _g_exe_00c11f64
// RELOC: 0x21 DIR32 _g_exe_00cc838c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be71d0() {
    ((Registrar*)g_exe_00cc838c)->reg((int)&g_exe_00c11f64, 0x0, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c11768, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7200 _FUN_00be7200 size=49
// RELOC: 0xb DIR32 _g_exe_00c11780
// RELOC: 0x12 DIR32 _g_exe_00c11634
// RELOC: 0x1d DIR32 _g_exe_00cc86ec
// RELOC: 0x22 DIR32 _g_exe_00c11fb8
// RELOC: 0x27 DIR32 _g_exe_00cc83bc
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7200() {
    ((Registrar*)g_exe_00cc83bc)->reg((int)&g_exe_00c11fb8, (int)&g_exe_00cc86ec, 0x44, 0x0, 0x0, (int)&g_exe_00c11634, 0x3, (int)&g_exe_00c11780, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7280 _FUN_00be7280 size=46
// RELOC: 0xb DIR32 _g_exe_00c117e0
// RELOC: 0x1a DIR32 _g_exe_00cc862c
// RELOC: 0x1f DIR32 _g_exe_00c11fe4
// RELOC: 0x24 DIR32 _g_exe_00cc8404
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7280() {
    ((Registrar*)g_exe_00cc8404)->reg((int)&g_exe_00c11fe4, (int)&g_exe_00cc862c, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c117e0, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be72f0 _FUN_00be72f0 size=46
// RELOC: 0xb DIR32 _g_exe_00c117f8
// RELOC: 0x1a DIR32 _g_exe_00cc862c
// RELOC: 0x1f DIR32 _g_exe_00c12004
// RELOC: 0x24 DIR32 _g_exe_00cc844c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be72f0() {
    ((Registrar*)g_exe_00cc844c)->reg((int)&g_exe_00c12004, (int)&g_exe_00cc862c, 0x40, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c117f8, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7360 _FUN_00be7360 size=49
// RELOC: 0xb DIR32 _g_exe_00c11860
// RELOC: 0x12 DIR32 _g_exe_00c11838
// RELOC: 0x1d DIR32 _g_exe_00cc862c
// RELOC: 0x22 DIR32 _g_exe_00c1202c
// RELOC: 0x27 DIR32 _g_exe_00cc8494
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7360() {
    ((Registrar*)g_exe_00cc8494)->reg((int)&g_exe_00c1202c, (int)&g_exe_00cc862c, 0x70, 0x0, 0x0, (int)&g_exe_00c11838, 0x1, (int)&g_exe_00c11860, 0x6, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be73e0 _FUN_00be73e0 size=49
// RELOC: 0xb DIR32 _g_exe_00c11900
// RELOC: 0x12 DIR32 _g_exe_00c1184c
// RELOC: 0x1d DIR32 _g_exe_00cc862c
// RELOC: 0x22 DIR32 _g_exe_00c12074
// RELOC: 0x27 DIR32 _g_exe_00cc84dc
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be73e0() {
    ((Registrar*)g_exe_00cc84dc)->reg((int)&g_exe_00c12074, (int)&g_exe_00cc862c, 0x60, 0x0, 0x0, (int)&g_exe_00c1184c, 0x1, (int)&g_exe_00c11900, 0x5, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7460 _FUN_00be7460 size=46
// RELOC: 0xb DIR32 _g_exe_00c11978
// RELOC: 0x1a DIR32 _g_exe_00cc862c
// RELOC: 0x1f DIR32 _g_exe_00c120a8
// RELOC: 0x24 DIR32 _g_exe_00cc8524
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7460() {
    ((Registrar*)g_exe_00cc8524)->reg((int)&g_exe_00c120a8, (int)&g_exe_00cc862c, 0x50, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c11978, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be74d0 _FUN_00be74d0 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc862c
// RELOC: 0x1c DIR32 _g_exe_00c120d0
// RELOC: 0x21 DIR32 _g_exe_00cc856c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be74d0() {
    ((Registrar*)g_exe_00cc856c)->reg((int)&g_exe_00c120d0, (int)&g_exe_00cc862c, 0x1c, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7540 _FUN_00be7540 size=46
// RELOC: 0xb DIR32 _g_exe_00c119c0
// RELOC: 0x1a DIR32 _g_exe_00cc862c
// RELOC: 0x1f DIR32 _g_exe_00c120f4
// RELOC: 0x24 DIR32 _g_exe_00cc85b4
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7540() {
    ((Registrar*)g_exe_00cc85b4)->reg((int)&g_exe_00c120f4, (int)&g_exe_00cc862c, 0x50, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c119c0, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be75c0 _FUN_00be75c0 size=43
// RELOC: 0xb DIR32 _g_exe_00ca6ba0
// RELOC: 0x1c DIR32 _g_exe_00c1211c
// RELOC: 0x21 DIR32 _g_exe_00cc85fc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be75c0() {
    ((Registrar*)g_exe_00cc85fc)->reg((int)&g_exe_00c1211c, 0x0, 0x8, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00ca6ba0, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be75f0 _FUN_00be75f0 size=46
// RELOC: 0xb DIR32 _g_exe_00c11a20
// RELOC: 0x1a DIR32 _g_exe_00cc86ec
// RELOC: 0x1f DIR32 _g_exe_00c12150
// RELOC: 0x24 DIR32 _g_exe_00cc862c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be75f0() {
    ((Registrar*)g_exe_00cc862c)->reg((int)&g_exe_00c12150, (int)&g_exe_00cc86ec, 0x1c, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c11a20, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7660 _FUN_00be7660 size=43
// RELOC: 0xb DIR32 _g_exe_00c11a50
// RELOC: 0x1c DIR32 _g_exe_00c12174
// RELOC: 0x21 DIR32 _g_exe_00cc8674
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7660() {
    ((Registrar*)g_exe_00cc8674)->reg((int)&g_exe_00c12174, 0x0, 0x50, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c11a50, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7690 _FUN_00be7690 size=46
// RELOC: 0xb DIR32 _g_exe_00c11a80
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c121a0
// RELOC: 0x24 DIR32 _g_exe_00cc86a4
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7690() {
    ((Registrar*)g_exe_00cc86a4)->reg((int)&g_exe_00c121a0, (int)&g_exe_00cc0a7c, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c11a80, 0x2, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be7700 _FUN_00be7700 size=49
// RELOC: 0xb DIR32 _g_exe_00c11bec
// RELOC: 0x12 DIR32 _g_exe_00c11bb0
// RELOC: 0x1d DIR32 _g_exe_00cc0a7c
// RELOC: 0x22 DIR32 _g_exe_00c121c0
// RELOC: 0x27 DIR32 _g_exe_00cc86ec
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7700() {
    ((Registrar*)g_exe_00cc86ec)->reg((int)&g_exe_00c121c0, (int)&g_exe_00cc0a7c, 0x10, 0x0, 0x0, (int)&g_exe_00c11bb0, 0x3, (int)&g_exe_00c11bec, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7780 _FUN_00be7780 size=46
// RELOC: 0xb DIR32 _g_exe_00c11c50
// RELOC: 0x12 DIR32 _g_exe_00c11c3c
// RELOC: 0x1f DIR32 _g_exe_00c121d8
// RELOC: 0x24 DIR32 _g_exe_00cc8734
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7780() {
    ((Registrar*)g_exe_00cc8734)->reg((int)&g_exe_00c121d8, 0x0, 0x40, 0x0, 0x0, (int)&g_exe_00c11c3c, 0x1, (int)&g_exe_00c11c50, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7930 _FUN_00be7930 size=46
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c15fe4
// RELOC: 0x24 DIR32 _g_exe_00ccabe0
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7930() {
    ((Registrar*)g_exe_00ccabe0)->reg((int)&g_exe_00c15fe4, (int)&g_exe_00cc0a7c, 0x90, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7a10 _FUN_00be7a10 size=43
// RELOC: 0xb DIR32 _g_exe_00c1e2d0
// RELOC: 0x1c DIR32 _g_exe_00c1aefc
// RELOC: 0x21 DIR32 _g_exe_00ccac4c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7a10() {
    ((Registrar*)g_exe_00ccac4c)->reg((int)&g_exe_00c1aefc, 0x0, 0x50, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c1e2d0, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7a40 _FUN_00be7a40 size=43
// RELOC: 0xb DIR32 _g_exe_00c1e330
// RELOC: 0x1c DIR32 _g_exe_00c1ec3c
// RELOC: 0x21 DIR32 _g_exe_00ccac7c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7a40() {
    ((Registrar*)g_exe_00ccac7c)->reg((int)&g_exe_00c1ec3c, 0x0, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c1e330, 0x1, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7a70 _FUN_00be7a70 size=46
// RELOC: 0xb DIR32 _g_exe_00c1e348
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c1ec6c
// RELOC: 0x24 DIR32 _g_exe_00ccacac
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7a70() {
    ((Registrar*)g_exe_00ccacac)->reg((int)&g_exe_00c1ec6c, (int)&g_exe_00cc0a7c, 0x48, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c1e348, 0x6, 0x0, 0x0, 0x0, 0x2);
}

// FUNCTION: SpinTires.exe 0x00be7ae0 _FUN_00be7ae0 size=46
// RELOC: 0xb DIR32 _g_exe_00c1e3d8
// RELOC: 0x1a DIR32 _g_exe_00ccaf34
// RELOC: 0x1f DIR32 _g_exe_00c1ec9c
// RELOC: 0x24 DIR32 _g_exe_00ccacf4
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7ae0() {
    ((Registrar*)g_exe_00ccacf4)->reg((int)&g_exe_00c1ec9c, (int)&g_exe_00ccaf34, 0x70, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c1e3d8, 0x5, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7b50 _FUN_00be7b50 size=46
// RELOC: 0xb DIR32 _g_exe_00c1e450
// RELOC: 0x1a DIR32 _g_exe_00ccaf64
// RELOC: 0x1f DIR32 _g_exe_00c1ecc4
// RELOC: 0x24 DIR32 _g_exe_00ccad3c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7b50() {
    ((Registrar*)g_exe_00ccad3c)->reg((int)&g_exe_00c1ecc4, (int)&g_exe_00ccaf64, 0x60, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c1e450, 0x6, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be7bc0 _FUN_00be7bc0 size=46
// RELOC: 0xb DIR32 _g_exe_00c1e4e0
// RELOC: 0x1a DIR32 _g_exe_00ccaff4
// RELOC: 0x1f DIR32 _g_exe_00c1ecf4
// RELOC: 0x24 DIR32 _g_exe_00ccad84
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7bc0() {
    ((Registrar*)g_exe_00ccad84)->reg((int)&g_exe_00c1ecf4, (int)&g_exe_00ccaff4, 0x30, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c1e4e0, 0x4, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7c60 _FUN_00be7c60 size=46
// RELOC: 0xb DIR32 _g_exe_00ca99c8
// RELOC: 0x1a DIR32 _g_exe_00ccb024
// RELOC: 0x1f DIR32 _g_exe_00c1ed48
// RELOC: 0x24 DIR32 _g_exe_00ccadcc
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7c60() {
    ((Registrar*)g_exe_00ccadcc)->reg((int)&g_exe_00c1ed48, (int)&g_exe_00ccb024, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00ca99c8, 0x7, 0x0, 0x0, 0x0, 0x2);
}

// FUNCTION: SpinTires.exe 0x00be7cd0 _FUN_00be7cd0 size=49
// RELOC: 0xb DIR32 _g_exe_00c1e540
// RELOC: 0x1d DIR32 _g_exe_00ccb0b4
// RELOC: 0x22 DIR32 _g_exe_00c1ed74
// RELOC: 0x27 DIR32 _g_exe_00ccae14
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7cd0() {
    ((Registrar*)g_exe_00ccae14)->reg((int)&g_exe_00c1ed74, (int)&g_exe_00ccb0b4, 0x1a8, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c1e540, 0x8, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be7d50 _FUN_00be7d50 size=43
// RELOC: 0xb DIR32 _g_exe_00c1e600
// RELOC: 0x1c DIR32 _g_exe_00c1edac
// RELOC: 0x21 DIR32 _g_exe_00ccae5c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7d50() {
    ((Registrar*)g_exe_00ccae5c)->reg((int)&g_exe_00c1edac, 0x0, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c1e600, 0x3, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7d80 _FUN_00be7d80 size=43
// RELOC: 0xb DIR32 _g_exe_00c1e648
// RELOC: 0x1c DIR32 _g_exe_00c1ee00
// RELOC: 0x21 DIR32 _g_exe_00ccae8c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7d80() {
    ((Registrar*)g_exe_00ccae8c)->reg((int)&g_exe_00c1ee00, 0x0, 0x2, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c1e648, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7db0 _FUN_00be7db0 size=43
// RELOC: 0xb DIR32 _g_exe_00c1e678
// RELOC: 0x1c DIR32 _g_exe_00c1ee4c
// RELOC: 0x21 DIR32 _g_exe_00ccaebc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7db0() {
    ((Registrar*)g_exe_00ccaebc)->reg((int)&g_exe_00c1ee4c, 0x0, 0x7, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c1e678, 0x7, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7de0 _FUN_00be7de0 size=49
// RELOC: 0xb DIR32 _g_exe_00c1e720
// RELOC: 0x1d DIR32 _g_exe_00ccb0b4
// RELOC: 0x22 DIR32 _g_exe_00c1ee98
// RELOC: 0x27 DIR32 _g_exe_00ccaeec
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7de0() {
    ((Registrar*)g_exe_00ccaeec)->reg((int)&g_exe_00c1ee98, (int)&g_exe_00ccb0b4, 0x144, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c1e720, 0xb, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7e60 _FUN_00be7e60 size=46
// RELOC: 0xf DIR32 _g_exe_00c1e838
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c1eec8
// RELOC: 0x24 DIR32 _g_exe_00ccaf34
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7e60() {
    ((Registrar*)g_exe_00ccaf34)->reg((int)&g_exe_00c1eec8, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, (int)&g_exe_00c1e838, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7e90 _FUN_00be7e90 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc0a7c
// RELOC: 0x1c DIR32 _g_exe_00c1eed4
// RELOC: 0x21 DIR32 _g_exe_00ccaf64
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7e90() {
    ((Registrar*)g_exe_00ccaf64)->reg((int)&g_exe_00c1eed4, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7ee0 _FUN_00be7ee0 size=46
// RELOC: 0xb DIR32 _g_exe_00ca9a70
// RELOC: 0x12 DIR32 _g_exe_00c1e88c
// RELOC: 0x1f DIR32 _g_exe_00c1ef24
// RELOC: 0x24 DIR32 _g_exe_00ccaf94
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7ee0() {
    ((Registrar*)g_exe_00ccaf94)->reg((int)&g_exe_00c1ef24, 0x0, 0x28, 0x0, 0x0, (int)&g_exe_00c1e88c, 0x2, (int)&g_exe_00ca9a70, 0xa, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be7f30 _FUN_00be7f30 size=43
// RELOC: 0xb DIR32 _g_exe_00ca9b60
// RELOC: 0x1c DIR32 _g_exe_00c1ef44
// RELOC: 0x21 DIR32 _g_exe_00ccafc4
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7f30() {
    ((Registrar*)g_exe_00ccafc4)->reg((int)&g_exe_00c1ef44, 0x0, 0x20, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00ca9b60, 0x8, 0x0, 0x0, 0x0, 0x1);
}

// FUNCTION: SpinTires.exe 0x00be7f60 _FUN_00be7f60 size=46
// RELOC: 0xf DIR32 _g_exe_00c1e8c4
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c1ef6c
// RELOC: 0x24 DIR32 _g_exe_00ccaff4
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7f60() {
    ((Registrar*)g_exe_00ccaff4)->reg((int)&g_exe_00c1ef6c, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, (int)&g_exe_00c1e8c4, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7f90 _FUN_00be7f90 size=46
// RELOC: 0xf DIR32 _g_exe_00c1e980
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c1ef78
// RELOC: 0x24 DIR32 _g_exe_00ccb024
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7f90() {
    ((Registrar*)g_exe_00ccb024)->reg((int)&g_exe_00c1ef78, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, (int)&g_exe_00c1e980, 0x3, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be7ff0 _FUN_00be7ff0 size=43
// RELOC: 0xb DIR32 _g_exe_00ca9c20
// RELOC: 0x1c DIR32 _g_exe_00c1efa0
// RELOC: 0x21 DIR32 _g_exe_00ccb054
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be7ff0() {
    ((Registrar*)g_exe_00ccb054)->reg((int)&g_exe_00c1efa0, 0x0, 0x8, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00ca9c20, 0x6, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be8020 _FUN_00be8020 size=49
// RELOC: 0xb DIR32 _g_exe_00c1eb18
// RELOC: 0x12 DIR32 _g_exe_00c1eac8
// RELOC: 0x22 DIR32 _g_exe_00c1efd4
// RELOC: 0x27 DIR32 _g_exe_00ccb084
// RELOC: 0x2c REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be8020() {
    ((Registrar*)g_exe_00ccb084)->reg((int)&g_exe_00c1efd4, 0x0, 0x104, 0x0, 0x0, (int)&g_exe_00c1eac8, 0x4, (int)&g_exe_00c1eb18, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be8060 _FUN_00be8060 size=46
// RELOC: 0xf DIR32 _g_exe_00c1eb88
// RELOC: 0x1a DIR32 _g_exe_00cc0a7c
// RELOC: 0x1f DIR32 _g_exe_00c1eff4
// RELOC: 0x24 DIR32 _g_exe_00ccb0b4
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be8060() {
    ((Registrar*)g_exe_00ccb0b4)->reg((int)&g_exe_00c1eff4, (int)&g_exe_00cc0a7c, 0x8, 0x0, 0x0, (int)&g_exe_00c1eb88, 0x2, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be8090 _FUN_00be8090 size=43
// RELOC: 0x17 DIR32 _g_exe_00cc0a7c
// RELOC: 0x1c DIR32 _g_exe_00c1f488
// RELOC: 0x21 DIR32 _g_exe_00ccb0e8
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be8090() {
    ((Registrar*)g_exe_00ccb0e8)->reg((int)&g_exe_00c1f488, (int)&g_exe_00cc0a7c, 0x10, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be8100 _FUN_00be8100 size=43
// RELOC: 0xb DIR32 _g_exe_00c1fda8
// RELOC: 0x1c DIR32 _g_exe_00bef5ec
// RELOC: 0x21 DIR32 _g_exe_00ccb16c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be8100() {
    ((Registrar*)g_exe_00ccb16c)->reg((int)&g_exe_00bef5ec, 0x0, 0x24, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c1fda8, 0x7, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be8130 _FUN_00be8130 size=43
// RELOC: 0xb DIR32 _g_exe_00c1fe50
// RELOC: 0x1c DIR32 _g_exe_00bef5ec
// RELOC: 0x21 DIR32 _g_exe_00ccb19c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be8130() {
    ((Registrar*)g_exe_00ccb19c)->reg((int)&g_exe_00bef5ec, 0x0, 0x24, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c1fe50, 0x7, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be81a0 _FUN_00be81a0 size=43
// RELOC: 0xb DIR32 _g_exe_00c200a4
// RELOC: 0x1c DIR32 _g_exe_00bef600
// RELOC: 0x21 DIR32 _g_exe_00ccb1fc
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be81a0() {
    ((Registrar*)g_exe_00ccb1fc)->reg((int)&g_exe_00bef600, 0x0, 0x8, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c200a4, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be81d0 _FUN_00be81d0 size=43
// RELOC: 0xb DIR32 _g_exe_00c200d4
// RELOC: 0x1c DIR32 _g_exe_00bef624
// RELOC: 0x21 DIR32 _g_exe_00ccb22c
// RELOC: 0x26 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be81d0() {
    ((Registrar*)g_exe_00ccb22c)->reg((int)&g_exe_00bef624, 0x0, 0xc, 0x0, 0x0, 0x0, 0x0, (int)&g_exe_00c200d4, 0x2, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be8220 _FUN_00be8220 size=46
// RELOC: 0xb DIR32 _g_exe_00caa580
// RELOC: 0x12 DIR32 _g_exe_00c20104
// RELOC: 0x1f DIR32 _g_exe_00bef65c
// RELOC: 0x24 DIR32 _g_exe_00ccb25c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be8220() {
    ((Registrar*)g_exe_00ccb25c)->reg((int)&g_exe_00bef65c, 0x0, 0x18, 0x0, 0x0, (int)&g_exe_00c20104, 0x3, (int)&g_exe_00caa580, 0x9, 0x0, 0x0, 0x0, 0x0);
}

// FUNCTION: SpinTires.exe 0x00be8260 _FUN_00be8260 size=46
// RELOC: 0xb DIR32 _g_exe_00caa658
// RELOC: 0x12 DIR32 _g_exe_00c202c8
// RELOC: 0x1f DIR32 _g_exe_00bef5ec
// RELOC: 0x24 DIR32 _g_exe_00ccb28c
// RELOC: 0x29 REL32 ?reg@Registrar@@QAEXHHHHHHHHHHHHH@Z
extern "C" void FUN_00be8260() {
    ((Registrar*)g_exe_00ccb28c)->reg((int)&g_exe_00bef5ec, 0x0, 0x30, 0x0, 0x0, (int)&g_exe_00c202c8, 0x2, (int)&g_exe_00caa658, 0xa, 0x0, 0x0, 0x0, 0x0);
}

extern "C" void* __cdecl FUN_008bc7a0(int, int, int, int);
extern "C" u32 g_exe_00cc68c8;
extern "C" u32 g_exe_00cc6a64;
extern "C" u32 g_exe_00cc6a88;
extern "C" u32 g_exe_00cc6a84;
extern "C" u32 g_exe_00cc6a94;
extern "C" u32 g_exe_00cc6a98;
extern "C" u32 g_exe_00cc6aa4;
extern "C" u32 g_exe_00cc6ac4;
extern "C" u32 g_exe_00cc6ac8;

// FUNCTION: SpinTires.exe 0x00be4400 _FUN_00be4400 size=31
// RELOC: 0x1a DIR32 _g_exe_00cc68c8
extern "C" void FUN_00be4400() { g_exe_00cc68c8 = (u32)FUN_008bc7a0(0xff, 0xff, 0xff, 0x70); }

// FUNCTION: SpinTires.exe 0x00be5260 _FUN_00be5260 size=31
// RELOC: 0x1a DIR32 _g_exe_00cc6a64
extern "C" void FUN_00be5260() { g_exe_00cc6a64 = (u32)FUN_008bc7a0(0xff, 0xff, 0xff, 0x70); }

// FUNCTION: SpinTires.exe 0x00be5280 _FUN_00be5280 size=31
// RELOC: 0x1a DIR32 _g_exe_00cc6a88
extern "C" void FUN_00be5280() { g_exe_00cc6a88 = (u32)FUN_008bc7a0(0xc8, 0xc8, 0xff, 0x50); }

// FUNCTION: SpinTires.exe 0x00be52a0 _FUN_00be52a0 size=34
// RELOC: 0x1d DIR32 _g_exe_00cc6a84
extern "C" void FUN_00be52a0() { g_exe_00cc6a84 = (u32)FUN_008bc7a0(0xc8, 0xff, 0xc8, 0x96); }

// FUNCTION: SpinTires.exe 0x00be52d0 _FUN_00be52d0 size=34
// RELOC: 0x1d DIR32 _g_exe_00cc6a94
extern "C" void FUN_00be52d0() { g_exe_00cc6a94 = (u32)FUN_008bc7a0(0xf0, 0xf0, 0xf0, 0xff); }

// FUNCTION: SpinTires.exe 0x00be5300 _FUN_00be5300 size=25
// RELOC: 0x14 DIR32 _g_exe_00cc6a98
extern "C" void FUN_00be5300() { g_exe_00cc6a98 = (u32)FUN_008bc7a0(0x78, 0x78, 0x78, 0xff); }

// FUNCTION: SpinTires.exe 0x00be5320 _FUN_00be5320 size=31
// RELOC: 0x1a DIR32 _g_exe_00cc6aa4
extern "C" void FUN_00be5320() { g_exe_00cc6aa4 = (u32)FUN_008bc7a0(0xf0, 0xc8, 0x0, 0xc8); }

// FUNCTION: SpinTires.exe 0x00be5360 _FUN_00be5360 size=34
// RELOC: 0x1d DIR32 _g_exe_00cc6ac4
extern "C" void FUN_00be5360() { g_exe_00cc6ac4 = (u32)FUN_008bc7a0(0x8c, 0xf0, 0x8c, 0x8c); }

// FUNCTION: SpinTires.exe 0x00be5390 _FUN_00be5390 size=28
// RELOC: 0x17 DIR32 _g_exe_00cc6ac8
extern "C" void FUN_00be5390() { g_exe_00cc6ac8 = (u32)FUN_008bc7a0(0x46, 0xc8, 0x46, 0x8c); }

extern "C" u32 FUN_0069c020();
extern "C" u32 FUN_006db800();
extern "C" u32 FUN_006db920();
extern "C" u32 FUN_006dbae0();
extern "C" u32 FUN_006dbd60();
extern "C" u32 FUN_006dbda0();
extern "C" u32 FUN_006dbe00();
extern "C" u32 FUN_006dbe50();
extern "C" u32 FUN_006dbe70();
extern "C" u32 FUN_006dbec0();
extern "C" u32 FUN_006dbf10();
extern "C" u32 FUN_006dbf50();
extern "C" u32 FUN_006dbfa0();
extern "C" u32 FUN_006dbff0();
extern "C" u32 FUN_006dc030();
extern "C" u32 FUN_006dc070();
extern "C" u32 FUN_006dc0b0();
extern "C" u32 FUN_006dc130();
extern "C" u32 FUN_006dc170();
extern "C" u32 FUN_006dc190();
extern "C" u32 FUN_006dc1e0();
extern "C" u32 FUN_006dc220();
extern "C" u32 FUN_006dc290();
extern "C" u32 FUN_006ddbd0();
extern "C" u32 FUN_006ddc30();
extern "C" u32 FUN_006ddf50();
extern "C" u32 FUN_006de160();
extern "C" u32 FUN_006de1e0();
extern "C" u32 FUN_006de240();
extern "C" u32 FUN_006de2a0();
extern "C" u32 FUN_006de4f0();
extern "C" u32 FUN_006de520();
extern "C" u32 FUN_006de570();
extern "C" u32 FUN_006de620();
extern "C" u32 FUN_006de680();
extern "C" u32 FUN_006dec40();
extern "C" u32 FUN_006deca0();
extern "C" u32 FUN_006ded00();
extern "C" u32 FUN_006ded70();
extern "C" u32 FUN_006df0b0();
extern "C" u32 FUN_00763ba0();
extern "C" u32 FUN_00763c20();
extern "C" u32 FUN_00763d20();
extern "C" u32 FUN_00763dd0();
extern "C" u32 FUN_00763e80();
extern "C" u32 FUN_00764090();
extern "C" u32 FUN_00764270();
extern "C" u32 FUN_00764310();
extern "C" u32 FUN_00764370();
extern "C" u32 FUN_007643f0();
extern "C" u32 FUN_00764430();
extern "C" u32 FUN_00764450();
extern "C" u32 FUN_00764470();
extern "C" u32 FUN_00764490();
extern "C" u32 FUN_007644d0();
extern "C" u32 FUN_00764500();
extern "C" u32 FUN_00764530();
extern "C" u32 FUN_00764570();
extern "C" u32 FUN_007645c0();
extern "C" u32 FUN_007645f0();
extern "C" u32 FUN_00764620();
extern "C" u32 FUN_00764650();
extern "C" u32 FUN_00764690();
extern "C" u32 FUN_007646c0();
extern "C" u32 FUN_007646f0();
extern "C" u32 FUN_00764720();
extern "C" u32 FUN_00764770();
extern "C" u32 FUN_007647a0();
extern "C" u32 FUN_007647d0();
extern "C" u32 FUN_00764800();
extern "C" u32 FUN_00764830();
extern "C" u32 FUN_00764880();
extern "C" u32 FUN_007648b0();
extern "C" u32 FUN_007648f0();
extern "C" u32 FUN_00764930();
extern "C" u32 FUN_00764970();
extern "C" u32 FUN_007649b0();
extern "C" u32 FUN_007649f0();
extern "C" u32 FUN_00764a30();
extern "C" u32 FUN_00764a70();
extern "C" u32 FUN_00764a90();
extern "C" u32 FUN_00764af0();
extern "C" u32 FUN_00764b70();
extern "C" u32 FUN_00764bd0();
extern "C" u32 FUN_00764c30();
extern "C" u32 FUN_00764c70();
extern "C" u32 FUN_00764cb0();
extern "C" u32 FUN_0077bb10();
extern "C" u32 FUN_007ca0d0();
extern "C" u32 FUN_007ca150();
extern "C" u32 FUN_007ca1d0();
extern "C" u32 FUN_007ca270();
extern "C" u32 FUN_007ca2f0();
extern "C" u32 FUN_007ca350();
extern "C" u32 FUN_007ca390();
extern "C" u32 FUN_007ca3d0();
extern "C" u32 FUN_007ca440();
extern "C" u32 FUN_007ca6c0();
extern "C" u32 FUN_007ca720();
extern "C" u32 FUN_007ca780();
extern "C" u32 FUN_007ca7e0();
extern "C" u32 FUN_007ca840();
extern "C" u32 FUN_007ca890();
extern "C" u32 FUN_007ca900();
extern "C" u32 FUN_007ca920();
extern "C" u32 FUN_007ca940();
extern "C" u32 FUN_007ca980();
extern "C" u32 FUN_007ca9d0();
extern "C" u32 FUN_007caa10();
extern "C" u32 FUN_007caa40();
extern "C" u32 FUN_007caa90();
extern "C" u32 FUN_007cab00();
extern "C" u32 FUN_007cab40();
extern "C" u32 FUN_007cab60();
extern "C" u32 FUN_007cab80();
extern "C" u32 FUN_007caba0();
extern "C" u32 FUN_007f8b70();
extern "C" u32 FUN_007f8b90();
extern "C" u32 FUN_007f8bb0();
extern "C" u32 FUN_007f8bd0();
extern "C" u32 FUN_007f8c10();
extern "C" u32 FUN_007f8c40();
extern "C" u32 FUN_007f8c90();
extern "C" u32 FUN_007f8cb0();
extern "C" u32 FUN_007f8cd0();
extern "C" u32 FUN_007f8cf0();
extern "C" u32 FUN_007f8d10();
extern "C" u32 FUN_007f8d30();
extern "C" u32 FUN_007f8d50();
extern "C" u32 FUN_007f8d70();
extern "C" u32 FUN_007f8dc0();
extern "C" u32 FUN_007f8de0();
extern "C" u32 FUN_007f8e00();
extern "C" u32 FUN_007f8e20();
extern "C" u32 FUN_007f8e40();
extern "C" u32 FUN_007f8e80();
extern "C" u32 FUN_008075e0();
extern "C" u32 FUN_00807860();
extern "C" u32 FUN_00809e50();
extern "C" u32 FUN_00891ec0();
extern "C" u32 FUN_00891f20();
extern "C" u32 FUN_00891f40();
extern "C" u32 FUN_00891f60();
extern "C" u32 FUN_00891f80();
extern "C" u32 FUN_00891fa0();
extern "C" u32 FUN_00891fd0();
extern "C" u32 FUN_00892010();
extern "C" u32 FUN_00892030();
extern "C" u32 FUN_00892050();
extern "C" u32 FUN_00892070();
extern "C" u32 FUN_00892090();
extern "C" u32 FUN_008920c0();
extern "C" u32 FUN_00892100();
extern "C" u32 FUN_00892120();
extern "C" u32 FUN_00892140();
extern "C" u32 FUN_008921f0();
extern "C" u32 FUN_00925df0();
extern "C" u32 FUN_00925e50();
extern "C" u32 FUN_00925eb0();
extern "C" u32 FUN_00925f10();
extern "C" u32 FUN_00925f90();
extern "C" u32 FUN_00926040();
extern "C" u32 FUN_009261c0();
extern "C" u32 g_exe_00cc1c40;
extern "C" u32 g_exe_00cc1c44;
extern "C" u8 g_exe_00bf5f14[];
extern "C" u32 g_exe_00cc1c48;
extern "C" void FUN_0069bff0();
extern "C" u32 g_exe_00cc1c4c;
extern "C" void FUN_0069c010();
extern "C" u32 g_exe_00cc1c50;
extern "C" u32 g_exe_00cc1c54;
extern "C" u32 g_exe_00cc1ddc;
extern "C" u32 g_exe_00cc1de0;
extern "C" u8 g_exe_00bf83a8[];
extern "C" u32 g_exe_00cc1de4;
extern "C" void FUN_006db7e0();
extern "C" u32 g_exe_00cc1de8;
extern "C" void FUN_006db7f0();
extern "C" u32 g_exe_00cc1dec;
extern "C" u32 g_exe_00cc1df0;
extern "C" u32 g_exe_00cc1e24;
extern "C" u32 g_exe_00cc1e28;
extern "C" u8 g_exe_00bf83d4[];
extern "C" u32 g_exe_00cc1e2c;
extern "C" void FUN_006dbd40();
extern "C" u32 g_exe_00cc1e30;
extern "C" void FUN_006db820();
extern "C" u32 g_exe_00cc1e34;
extern "C" u32 g_exe_00cc1e38;
extern "C" u32 g_exe_00cc1e6c;
extern "C" u32 g_exe_00cc1e70;
extern "C" u8 g_exe_00bf83fc[];
extern "C" u32 g_exe_00cc1e74;
extern "C" void FUN_006dc110();
extern "C" u32 g_exe_00cc1e78;
extern "C" void FUN_006db840();
extern "C" u32 g_exe_00cc1e7c;
extern "C" u32 g_exe_00cc1e80;
extern "C" u32 g_exe_00cc1eb4;
extern "C" u32 g_exe_00cc1eb8;
extern "C" u8 g_exe_00bf842c[];
extern "C" u32 g_exe_00cc1ebc;
extern "C" void FUN_006dbd80();
extern "C" u32 g_exe_00cc1ec0;
extern "C" void FUN_006db860();
extern "C" u32 g_exe_00cc1ec4;
extern "C" u32 g_exe_00cc1ec8;
extern "C" u32 g_exe_00cc201c;
extern "C" u32 g_exe_00cc2020;
extern "C" u8 g_exe_00bf850c[];
extern "C" u32 g_exe_00cc2024;
extern "C" void FUN_006db8f0();
extern "C" u32 g_exe_00cc2028;
extern "C" void FUN_006db910();
extern "C" u32 g_exe_00cc202c;
extern "C" u32 g_exe_00cc2030;
extern "C" u32 g_exe_00cc20f4;
extern "C" u32 g_exe_00cc20f8;
extern "C" u8 g_exe_00bf85a4[];
extern "C" u32 g_exe_00cc20fc;
extern "C" void FUN_006dc150();
extern "C" u32 g_exe_00cc2100;
extern "C" void FUN_006db9b0();
extern "C" u32 g_exe_00cc2104;
extern "C" u32 g_exe_00cc2108;
extern "C" u32 g_exe_00cc216c;
extern "C" u32 g_exe_00cc2170;
extern "C" u8 g_exe_00bf85f0[];
extern "C" u32 g_exe_00cc2174;
extern "C" void FUN_006dbea0();
extern "C" u32 g_exe_00cc2178;
extern "C" void FUN_006db9e0();
extern "C" u32 g_exe_00cc217c;
extern "C" u32 g_exe_00cc2180;
extern "C" u32 g_exe_00cc21e4;
extern "C" u32 g_exe_00cc21e8;
extern "C" u8 g_exe_00bf8620[];
extern "C" u32 g_exe_00cc21ec;
extern "C" void FUN_006dbee0();
extern "C" u32 g_exe_00cc21f0;
extern "C" void FUN_006dba10();
extern "C" u32 g_exe_00cc21f4;
extern "C" u32 g_exe_00cc21f8;
extern "C" u32 g_exe_00cc222c;
extern "C" u32 g_exe_00cc2230;
extern "C" u8 g_exe_00bf8640[];
extern "C" u32 g_exe_00cc2234;
extern "C" void FUN_006dbf20();
extern "C" u32 g_exe_00cc2238;
extern "C" void FUN_006dba30();
extern "C" u32 g_exe_00cc223c;
extern "C" u32 g_exe_00cc2240;
extern "C" u32 g_exe_00cc2274;
extern "C" u32 g_exe_00cc2278;
extern "C" u8 g_exe_00bf866c[];
extern "C" u32 g_exe_00cc227c;
extern "C" void FUN_006dbf60();
extern "C" u32 g_exe_00cc2280;
extern "C" void FUN_006dba50();
extern "C" u32 g_exe_00cc2284;
extern "C" u32 g_exe_00cc2288;
extern "C" u32 g_exe_00cc22bc;
extern "C" u32 g_exe_00cc22c0;
extern "C" u8 g_exe_00bf86a0[];
extern "C" u32 g_exe_00cc22c4;
extern "C" void FUN_006dbfb0();
extern "C" u32 g_exe_00cc22c8;
extern "C" void FUN_006dba70();
extern "C" u32 g_exe_00cc22cc;
extern "C" u32 g_exe_00cc22d0;
extern "C" u32 g_exe_00cc2304;
extern "C" u32 g_exe_00cc2308;
extern "C" u8 g_exe_00bf86dc[];
extern "C" u32 g_exe_00cc230c;
extern "C" void FUN_006dc180();
extern "C" u32 g_exe_00cc2310;
extern "C" void FUN_006dba90();
extern "C" u32 g_exe_00cc2314;
extern "C" u32 g_exe_00cc2318;
extern "C" u32 g_exe_00cc234c;
extern "C" u32 g_exe_00cc2350;
extern "C" u8 g_exe_00bf8710[];
extern "C" u32 g_exe_00cc2354;
extern "C" void FUN_006dbab0();
extern "C" u32 g_exe_00cc2358;
extern "C" void FUN_006dbad0();
extern "C" u32 g_exe_00cc235c;
extern "C" u32 g_exe_00cc2360;
extern "C" u32 g_exe_00cc2394;
extern "C" u32 g_exe_00cc2398;
extern "C" u8 g_exe_00bf8734[];
extern "C" u32 g_exe_00cc239c;
extern "C" void FUN_006dc000();
extern "C" u32 g_exe_00cc23a0;
extern "C" void FUN_006dbb10();
extern "C" u32 g_exe_00cc23a4;
extern "C" u32 g_exe_00cc23a8;
extern "C" u32 g_exe_00cc23dc;
extern "C" u32 g_exe_00cc23e0;
extern "C" u8 g_exe_00bf8778[];
extern "C" u32 g_exe_00cc23e4;
extern "C" void FUN_006dc040();
extern "C" u32 g_exe_00cc23e8;
extern "C" void FUN_006dbb30();
extern "C" u32 g_exe_00cc23ec;
extern "C" u32 g_exe_00cc23f0;
extern "C" u32 g_exe_00cc2484;
extern "C" u32 g_exe_00cc2488;
extern "C" u8 g_exe_00bf87cc[];
extern "C" u32 g_exe_00cc248c;
extern "C" void FUN_006dc1a0();
extern "C" u32 g_exe_00cc2490;
extern "C" void FUN_006dbb70();
extern "C" u32 g_exe_00cc2494;
extern "C" u32 g_exe_00cc2498;
extern "C" u32 g_exe_00cc24cc;
extern "C" u32 g_exe_00cc24d0;
extern "C" u8 g_exe_00bf87f4[];
extern "C" u32 g_exe_00cc24d4;
extern "C" void FUN_006dc080();
extern "C" u32 g_exe_00cc24d8;
extern "C" void FUN_006dbb90();
extern "C" u32 g_exe_00cc24dc;
extern "C" u32 g_exe_00cc24e0;
extern "C" u32 g_exe_00cc2544;
extern "C" u32 g_exe_00cc2548;
extern "C" u8 g_exe_00bf882c[];
extern "C" u32 g_exe_00cc254c;
extern "C" void FUN_006dbdc0();
extern "C" u32 g_exe_00cc2550;
extern "C" void FUN_006dbbc0();
extern "C" u32 g_exe_00cc2554;
extern "C" u32 g_exe_00cc2558;
extern "C" u32 g_exe_00cc25bc;
extern "C" u32 g_exe_00cc25c0;
extern "C" u8 g_exe_00bf8878[];
extern "C" u32 g_exe_00cc25c4;
extern "C" void FUN_006dc1f0();
extern "C" u32 g_exe_00cc25c8;
extern "C" void FUN_006dbc00();
extern "C" u32 g_exe_00cc25cc;
extern "C" u32 g_exe_00cc25d0;
extern "C" u32 g_exe_00cc2634;
extern "C" u32 g_exe_00cc2638;
extern "C" u8 g_exe_00bf88b8[];
extern "C" u32 g_exe_00cc263c;
extern "C" void FUN_006dbe10();
extern "C" u32 g_exe_00cc2640;
extern "C" void FUN_006dbc30();
extern "C" u32 g_exe_00cc2644;
extern "C" u32 g_exe_00cc2648;
extern "C" u32 g_exe_00cc273c;
extern "C" u32 g_exe_00cc2740;
extern "C" u8 g_exe_00bf8934[];
extern "C" u32 g_exe_00cc2744;
extern "C" void FUN_006dbe60();
extern "C" u32 g_exe_00cc2748;
extern "C" void FUN_006dbc90();
extern "C" u32 g_exe_00cc274c;
extern "C" u32 g_exe_00cc2750;
extern "C" u32 g_exe_00cc2784;
extern "C" u32 g_exe_00cc2788;
extern "C" u8 g_exe_00bf8960[];
extern "C" u32 g_exe_00cc278c;
extern "C" void FUN_006dc280();
extern "C" u32 g_exe_00cc2790;
extern "C" void FUN_006dbcb0();
extern "C" u32 g_exe_00cc2794;
extern "C" u32 g_exe_00cc2798;
extern "C" u32 g_exe_00cc288c;
extern "C" u32 g_exe_00cc2890;
extern "C" u8 g_exe_00bf8ffc[];
extern "C" u32 g_exe_00cc2894;
extern "C" void FUN_006ddba0();
extern "C" u32 g_exe_00cc2898;
extern "C" void FUN_006ddbc0();
extern "C" u32 g_exe_00cc289c;
extern "C" u32 g_exe_00cc28a0;
extern "C" u32 g_exe_00cc28d4;
extern "C" u32 g_exe_00cc28d8;
extern "C" u8 g_exe_00bf902c[];
extern "C" u32 g_exe_00cc28dc;
extern "C" void FUN_006ddc00();
extern "C" u32 g_exe_00cc28e0;
extern "C" void FUN_006ddc20();
extern "C" u32 g_exe_00cc28e4;
extern "C" u32 g_exe_00cc28e8;
extern "C" u32 g_exe_00cc291c;
extern "C" u32 g_exe_00cc2920;
extern "C" u8 g_exe_00bf9104[];
extern "C" u32 g_exe_00cc2924;
extern "C" void FUN_006ddf30();
extern "C" u32 g_exe_00cc2928;
extern "C" void FUN_006ddf10();
extern "C" u32 g_exe_00cc292c;
extern "C" u32 g_exe_00cc2930;
extern "C" u32 g_exe_00cc29f4;
extern "C" u32 g_exe_00cc29f8;
extern "C" u8 g_exe_00bf97c8[];
extern "C" u32 g_exe_00cc29fc;
extern "C" void FUN_006de130();
extern "C" u32 g_exe_00cc2a00;
extern "C" void FUN_006de150();
extern "C" u32 g_exe_00cc2a04;
extern "C" u32 g_exe_00cc2a08;
extern "C" u32 g_exe_00cc2a6c;
extern "C" u32 g_exe_00cc2a70;
extern "C" u8 g_exe_00bf985c[];
extern "C" u32 g_exe_00cc2a74;
extern "C" void FUN_006de1b0();
extern "C" u32 g_exe_00cc2a78;
extern "C" void FUN_006de1d0();
extern "C" u32 g_exe_00cc2a7c;
extern "C" u32 g_exe_00cc2a80;
extern "C" u32 g_exe_00cc2ab4;
extern "C" u32 g_exe_00cc2ab8;
extern "C" u8 g_exe_00bf98c0[];
extern "C" u32 g_exe_00cc2abc;
extern "C" void FUN_006de210();
extern "C" u32 g_exe_00cc2ac0;
extern "C" void FUN_006de230();
extern "C" u32 g_exe_00cc2ac4;
extern "C" u32 g_exe_00cc2ac8;
extern "C" u32 g_exe_00cc2afc;
extern "C" u32 g_exe_00cc2b00;
extern "C" u8 g_exe_00bf9910[];
extern "C" u32 g_exe_00cc2b04;
extern "C" void FUN_006de270();
extern "C" u32 g_exe_00cc2b08;
extern "C" void FUN_006de290();
extern "C" u32 g_exe_00cc2b0c;
extern "C" u32 g_exe_00cc2b10;
extern "C" u32 g_exe_00cc2b44;
extern "C" u32 g_exe_00cc2b48;
extern "C" u8 g_exe_00bf9dd8[];
extern "C" u32 g_exe_00cc2b4c;
extern "C" void FUN_006de5d0();
extern "C" u32 g_exe_00cc2b50;
extern "C" void FUN_006de3f0();
extern "C" u32 g_exe_00cc2b54;
extern "C" u32 g_exe_00cc2b58;
extern "C" u32 g_exe_00cc2b8c;
extern "C" u32 g_exe_00cc2b90;
extern "C" u8 g_exe_00bf9e10[];
extern "C" u32 g_exe_00cc2b94;
extern "C" void FUN_006de4c0();
extern "C" u32 g_exe_00cc2b98;
extern "C" void FUN_006de410();
extern "C" u32 g_exe_00cc2b9c;
extern "C" u32 g_exe_00cc2ba0;
extern "C" u32 g_exe_00cc2c34;
extern "C" u32 g_exe_00cc2c38;
extern "C" u8 g_exe_00bf9f04[];
extern "C" u32 g_exe_00cc2c3c;
extern "C" void FUN_006de630();
extern "C" u32 g_exe_00cc2c40;
extern "C" void FUN_006de450();
extern "C" u32 g_exe_00cc2c44;
extern "C" u32 g_exe_00cc2c48;
extern "C" u32 g_exe_00cc2c7c;
extern "C" u32 g_exe_00cc2c80;
extern "C" u8 g_exe_00bf9f4c[];
extern "C" u32 g_exe_00cc2c84;
extern "C" void FUN_006de500();
extern "C" u32 g_exe_00cc2c88;
extern "C" void FUN_006de470();
extern "C" u32 g_exe_00cc2c8c;
extern "C" u32 g_exe_00cc2c90;
extern "C" u32 g_exe_00cc2cc4;
extern "C" u32 g_exe_00cc2cc8;
extern "C" u8 g_exe_00bf9f98[];
extern "C" u32 g_exe_00cc2ccc;
extern "C" void FUN_006de550();
extern "C" u32 g_exe_00cc2cd0;
extern "C" void FUN_006de490();
extern "C" u32 g_exe_00cc2cd4;
extern "C" u32 g_exe_00cc2cd8;
extern "C" u32 g_exe_00cc2d3c;
extern "C" u32 g_exe_00cc2d40;
extern "C" u8 g_exe_00bfa204[];
extern "C" u32 g_exe_00cc2d44;
extern "C" void FUN_006ded30();
extern "C" u32 g_exe_00cc2d48;
extern "C" void FUN_006debd0();
extern "C" u32 g_exe_00cc2d4c;
extern "C" u32 g_exe_00cc2d50;
extern "C" u32 g_exe_00cc2db4;
extern "C" u32 g_exe_00cc2db8;
extern "C" u8 g_exe_00bfa264[];
extern "C" u32 g_exe_00cc2dbc;
extern "C" void FUN_006dec10();
extern "C" u32 g_exe_00cc2dc0;
extern "C" void FUN_006dec30();
extern "C" u32 g_exe_00cc2dc4;
extern "C" u32 g_exe_00cc2dc8;
extern "C" u32 g_exe_00cc2dfc;
extern "C" u32 g_exe_00cc2e00;
extern "C" u8 g_exe_00bfa298[];
extern "C" u32 g_exe_00cc2e04;
extern "C" void FUN_006dec70();
extern "C" u32 g_exe_00cc2e08;
extern "C" void FUN_006dec90();
extern "C" u32 g_exe_00cc2e0c;
extern "C" u32 g_exe_00cc2e10;
extern "C" u32 g_exe_00cc2e44;
extern "C" u32 g_exe_00cc2e48;
extern "C" u8 g_exe_00bfa2d4[];
extern "C" u32 g_exe_00cc2e4c;
extern "C" void FUN_006decd0();
extern "C" u32 g_exe_00cc2e50;
extern "C" void FUN_006decf0();
extern "C" u32 g_exe_00cc2e54;
extern "C" u32 g_exe_00cc2e58;
extern "C" u32 g_exe_00cc2ebc;
extern "C" u32 g_exe_00cc2ec0;
extern "C" u8 g_exe_00bfa41c[];
extern "C" u32 g_exe_00cc2ec4;
extern "C" void FUN_006df090();
extern "C" u32 g_exe_00cc2ec8;
extern "C" void FUN_006df070();
extern "C" u32 g_exe_00cc2ecc;
extern "C" u32 g_exe_00cc2ed0;
extern "C" u32 g_exe_00cc4ba0;
extern "C" u32 g_exe_00cc4ba4;
extern "C" u8 g_exe_00c03518[];
extern "C" u32 g_exe_00cc4ba8;
extern "C" void FUN_00764510();
extern "C" u32 g_exe_00cc4bac;
extern "C" void FUN_007637a0();
extern "C" u32 g_exe_00cc4bb0;
extern "C" u32 g_exe_00cc4bb4;
extern "C" u32 g_exe_00cc4c18;
extern "C" u32 g_exe_00cc4c1c;
extern "C" u8 g_exe_00c035bc[];
extern "C" u32 g_exe_00cc4c20;
extern "C" void FUN_00764550();
extern "C" u32 g_exe_00cc4c24;
extern "C" void FUN_007637e0();
extern "C" u32 g_exe_00cc4c28;
extern "C" u32 g_exe_00cc4c2c;
extern "C" u32 g_exe_00cc4d20;
extern "C" u32 g_exe_00cc4d24;
extern "C" u8 g_exe_00c036a0[];
extern "C" u32 g_exe_00cc4d28;
extern "C" void FUN_007645b0();
extern "C" u32 g_exe_00cc4d2c;
extern "C" void FUN_00763880();
extern "C" u32 g_exe_00cc4d30;
extern "C" u32 g_exe_00cc4d34;
extern "C" u32 g_exe_00cc4d98;
extern "C" u32 g_exe_00cc4d9c;
extern "C" u8 g_exe_00c03720[];
extern "C" u32 g_exe_00cc4da0;
extern "C" void FUN_007645e0();
extern "C" u32 g_exe_00cc4da4;
extern "C" void FUN_007638c0();
extern "C" u32 g_exe_00cc4da8;
extern "C" u32 g_exe_00cc4dac;
extern "C" u32 g_exe_00cc4e10;
extern "C" u32 g_exe_00cc4e14;
extern "C" u8 g_exe_00c03790[];
extern "C" u32 g_exe_00cc4e18;
extern "C" void FUN_00764610();
extern "C" u32 g_exe_00cc4e1c;
extern "C" void FUN_00763900();
extern "C" u32 g_exe_00cc4e20;
extern "C" u32 g_exe_00cc4e24;
extern "C" u32 g_exe_00cc4e88;
extern "C" u32 g_exe_00cc4e8c;
extern "C" u8 g_exe_00c03814[];
extern "C" u32 g_exe_00cc4e90;
extern "C" void FUN_00764640();
extern "C" u32 g_exe_00cc4e94;
extern "C" void FUN_00763940();
extern "C" u32 g_exe_00cc4e98;
extern "C" u32 g_exe_00cc4e9c;
extern "C" u32 g_exe_00cc4ed0;
extern "C" u32 g_exe_00cc4ed4;
extern "C" u8 g_exe_00c03850[];
extern "C" u32 g_exe_00cc4ed8;
extern "C" void FUN_00764a80();
extern "C" u32 g_exe_00cc4edc;
extern "C" void FUN_00763960();
extern "C" u32 g_exe_00cc4ee0;
extern "C" u32 g_exe_00cc4ee4;
extern "C" u32 g_exe_00cc4f48;
extern "C" u32 g_exe_00cc4f4c;
extern "C" u8 g_exe_00c038b0[];
extern "C" u32 g_exe_00cc4f50;
extern "C" void FUN_00764660();
extern "C" u32 g_exe_00cc4f54;
extern "C" void FUN_00763990();
extern "C" u32 g_exe_00cc4f58;
extern "C" u32 g_exe_00cc4f5c;
extern "C" u32 g_exe_00cc4fc0;
extern "C" u32 g_exe_00cc4fc4;
extern "C" u8 g_exe_00c0393c[];
extern "C" u32 g_exe_00cc4fc8;
extern "C" void FUN_007646b0();
extern "C" u32 g_exe_00cc4fcc;
extern "C" void FUN_007639d0();
extern "C" u32 g_exe_00cc4fd0;
extern "C" u32 g_exe_00cc4fd4;
extern "C" u32 g_exe_00cc5038;
extern "C" u32 g_exe_00cc503c;
extern "C" u8 g_exe_00c039bc[];
extern "C" u32 g_exe_00cc5040;
extern "C" void FUN_007646e0();
extern "C" u32 g_exe_00cc5044;
extern "C" void FUN_00763a10();
extern "C" u32 g_exe_00cc5048;
extern "C" u32 g_exe_00cc504c;
extern "C" u32 g_exe_00cc50b0;
extern "C" u32 g_exe_00cc50b4;
extern "C" u8 g_exe_00c03a44[];
extern "C" u32 g_exe_00cc50b8;
extern "C" void FUN_00764710();
extern "C" u32 g_exe_00cc50bc;
extern "C" void FUN_00763a50();
extern "C" u32 g_exe_00cc50c0;
extern "C" u32 g_exe_00cc50c4;
extern "C" u32 g_exe_00cc5128;
extern "C" u32 g_exe_00cc512c;
extern "C" u8 g_exe_00c03ac4[];
extern "C" u32 g_exe_00cc5130;
extern "C" void FUN_00764740();
extern "C" u32 g_exe_00cc5134;
extern "C" void FUN_00763a90();
extern "C" u32 g_exe_00cc5138;
extern "C" u32 g_exe_00cc513c;
extern "C" u32 g_exe_00cc51a0;
extern "C" u32 g_exe_00cc51a4;
extern "C" u8 g_exe_00c03b4c[];
extern "C" u32 g_exe_00cc51a8;
extern "C" void FUN_00764790();
extern "C" u32 g_exe_00cc51ac;
extern "C" void FUN_00763ad0();
extern "C" u32 g_exe_00cc51b0;
extern "C" u32 g_exe_00cc51b4;
extern "C" u32 g_exe_00cc5218;
extern "C" u32 g_exe_00cc521c;
extern "C" u8 g_exe_00c03bc0[];
extern "C" u32 g_exe_00cc5220;
extern "C" void FUN_007647c0();
extern "C" u32 g_exe_00cc5224;
extern "C" void FUN_00763b10();
extern "C" u32 g_exe_00cc5228;
extern "C" u32 g_exe_00cc522c;
extern "C" u32 g_exe_00cc5290;
extern "C" u32 g_exe_00cc5294;
extern "C" u8 g_exe_00c03c3c[];
extern "C" u32 g_exe_00cc5298;
extern "C" void FUN_007647f0();
extern "C" u32 g_exe_00cc529c;
extern "C" void FUN_00763b50();
extern "C" u32 g_exe_00cc52a0;
extern "C" u32 g_exe_00cc52a4;
extern "C" u32 g_exe_00cc52d8;
extern "C" u32 g_exe_00cc52dc;
extern "C" u8 g_exe_00c03c78[];
extern "C" u32 g_exe_00cc52e0;
extern "C" void FUN_00763b70();
extern "C" u32 g_exe_00cc52e4;
extern "C" void FUN_00763b90();
extern "C" u32 g_exe_00cc52e8;
extern "C" u32 g_exe_00cc52ec;
extern "C" u32 g_exe_00cc5350;
extern "C" u32 g_exe_00cc5354;
extern "C" u8 g_exe_00c03cfc[];
extern "C" u32 g_exe_00cc5358;
extern "C" void FUN_00763bf0();
extern "C" u32 g_exe_00cc535c;
extern "C" void FUN_00763c10();
extern "C" u32 g_exe_00cc5360;
extern "C" u32 g_exe_00cc5364;
extern "C" u32 g_exe_00cc53c8;
extern "C" u32 g_exe_00cc53cc;
extern "C" u8 g_exe_00c03d5c[];
extern "C" u32 g_exe_00cc53d0;
extern "C" void FUN_00764820();
extern "C" u32 g_exe_00cc53d4;
extern "C" void FUN_00763c70();
extern "C" u32 g_exe_00cc53d8;
extern "C" u32 g_exe_00cc53dc;
extern "C" u32 g_exe_00cc5440;
extern "C" u32 g_exe_00cc5444;
extern "C" u8 g_exe_00c03dc4[];
extern "C" u32 g_exe_00cc5448;
extern "C" void FUN_00764850();
extern "C" u32 g_exe_00cc544c;
extern "C" void FUN_00763cb0();
extern "C" u32 g_exe_00cc5450;
extern "C" u32 g_exe_00cc5454;
extern "C" u32 g_exe_00cc54b8;
extern "C" u32 g_exe_00cc54bc;
extern "C" u8 g_exe_00c03e48[];
extern "C" u32 g_exe_00cc54c0;
extern "C" void FUN_00763cf0();
extern "C" u32 g_exe_00cc54c4;
extern "C" void FUN_00763d10();
extern "C" u32 g_exe_00cc54c8;
extern "C" u32 g_exe_00cc54cc;
extern "C" u32 g_exe_00cc5530;
extern "C" u32 g_exe_00cc5534;
extern "C" u8 g_exe_00c03e98[];
extern "C" u32 g_exe_00cc5538;
extern "C" void FUN_00764aa0();
extern "C" u32 g_exe_00cc553c;
extern "C" void FUN_00763d60();
extern "C" u32 g_exe_00cc5540;
extern "C" u32 g_exe_00cc5544;
extern "C" u32 g_exe_00cc5578;
extern "C" u32 g_exe_00cc557c;
extern "C" u8 g_exe_00c03ed8[];
extern "C" u32 g_exe_00cc5580;
extern "C" void FUN_007643c0();
extern "C" u32 g_exe_00cc5584;
extern "C" void FUN_00763d80();
extern "C" u32 g_exe_00cc5588;
extern "C" u32 g_exe_00cc558c;
extern "C" u32 g_exe_00cc55c0;
extern "C" u32 g_exe_00cc55c4;
extern "C" u8 g_exe_00c03f18[];
extern "C" u32 g_exe_00cc55c8;
extern "C" void FUN_00763da0();
extern "C" u32 g_exe_00cc55cc;
extern "C" void FUN_00763dc0();
extern "C" u32 g_exe_00cc55d0;
extern "C" u32 g_exe_00cc55d4;
extern "C" u32 g_exe_00cc5668;
extern "C" u32 g_exe_00cc566c;
extern "C" u8 g_exe_00c03ff0[];
extern "C" u32 g_exe_00cc5670;
extern "C" void FUN_00763e50();
extern "C" u32 g_exe_00cc5674;
extern "C" void FUN_00763e70();
extern "C" u32 g_exe_00cc5678;
extern "C" u32 g_exe_00cc567c;
extern "C" u32 g_exe_00cc56b0;
extern "C" u32 g_exe_00cc56b4;
extern "C" u8 g_exe_00c0404c[];
extern "C" u32 g_exe_00cc56b8;
extern "C" void FUN_00764420();
extern "C" u32 g_exe_00cc56bc;
extern "C" void FUN_00763eb0();
extern "C" u32 g_exe_00cc56c0;
extern "C" u32 g_exe_00cc56c4;
extern "C" u32 g_exe_00cc56f8;
extern "C" u32 g_exe_00cc56fc;
extern "C" u8 g_exe_00c04084[];
extern "C" u32 g_exe_00cc5700;
extern "C" void FUN_00764440();
extern "C" u32 g_exe_00cc5704;
extern "C" void FUN_00763ed0();
extern "C" u32 g_exe_00cc5708;
extern "C" u32 g_exe_00cc570c;
extern "C" u32 g_exe_00cc5740;
extern "C" u32 g_exe_00cc5744;
extern "C" u8 g_exe_00c040c0[];
extern "C" u32 g_exe_00cc5748;
extern "C" void FUN_00764460();
extern "C" u32 g_exe_00cc574c;
extern "C" void FUN_00763ef0();
extern "C" u32 g_exe_00cc5750;
extern "C" u32 g_exe_00cc5754;
extern "C" u32 g_exe_00cc5788;
extern "C" u32 g_exe_00cc578c;
extern "C" u8 g_exe_00c040fc[];
extern "C" u32 g_exe_00cc5790;
extern "C" void FUN_00764480();
extern "C" u32 g_exe_00cc5794;
extern "C" void FUN_00763f10();
extern "C" u32 g_exe_00cc5798;
extern "C" u32 g_exe_00cc579c;
extern "C" u32 g_exe_00cc5860;
extern "C" u32 g_exe_00cc5864;
extern "C" u8 g_exe_00c041a4[];
extern "C" u32 g_exe_00cc5868;
extern "C" void FUN_007648a0();
extern "C" u32 g_exe_00cc586c;
extern "C" void FUN_00763f70();
extern "C" u32 g_exe_00cc5870;
extern "C" u32 g_exe_00cc5874;
extern "C" u32 g_exe_00cc5908;
extern "C" u32 g_exe_00cc590c;
extern "C" u8 g_exe_00c04298[];
extern "C" u32 g_exe_00cc5910;
extern "C" void FUN_00764b30();
extern "C" u32 g_exe_00cc5914;
extern "C" void FUN_00763fc0();
extern "C" u32 g_exe_00cc5918;
extern "C" u32 g_exe_00cc591c;
extern "C" u32 g_exe_00cc5a10;
extern "C" u32 g_exe_00cc5a14;
extern "C" u8 g_exe_00c043a8[];
extern "C" u32 g_exe_00cc5a18;
extern "C" void FUN_007644b0();
extern "C" u32 g_exe_00cc5a1c;
extern "C" void FUN_00764040();
extern "C" u32 g_exe_00cc5a20;
extern "C" u32 g_exe_00cc5a24;
extern "C" u32 g_exe_00cc5a58;
extern "C" u32 g_exe_00cc5a5c;
extern "C" u8 g_exe_00c043c4[];
extern "C" u32 g_exe_00cc5a60;
extern "C" void FUN_00764060();
extern "C" u32 g_exe_00cc5a64;
extern "C" void FUN_00764080();
extern "C" u32 g_exe_00cc5a68;
extern "C" u32 g_exe_00cc5a6c;
extern "C" u32 g_exe_00cc5aa0;
extern "C" u32 g_exe_00cc5aa4;
extern "C" u8 g_exe_00c043e8[];
extern "C" u32 g_exe_00cc5aa8;
extern "C" void FUN_007648c0();
extern "C" u32 g_exe_00cc5aac;
extern "C" void FUN_007640c0();
extern "C" u32 g_exe_00cc5ab0;
extern "C" u32 g_exe_00cc5ab4;
extern "C" u32 g_exe_00cc5ae8;
extern "C" u32 g_exe_00cc5aec;
extern "C" u8 g_exe_00c0440c[];
extern "C" u32 g_exe_00cc5af0;
extern "C" void FUN_00764900();
extern "C" u32 g_exe_00cc5af4;
extern "C" void FUN_007640e0();
extern "C" u32 g_exe_00cc5af8;
extern "C" u32 g_exe_00cc5afc;
extern "C" u32 g_exe_00cc5b30;
extern "C" u32 g_exe_00cc5b34;
extern "C" u8 g_exe_00c04430[];
extern "C" u32 g_exe_00cc5b38;
extern "C" void FUN_00764940();
extern "C" u32 g_exe_00cc5b3c;
extern "C" void FUN_00764100();
extern "C" u32 g_exe_00cc5b40;
extern "C" u32 g_exe_00cc5b44;
extern "C" u32 g_exe_00cc5b78;
extern "C" u32 g_exe_00cc5b7c;
extern "C" u8 g_exe_00c04458[];
extern "C" u32 g_exe_00cc5b80;
extern "C" void FUN_00764980();
extern "C" u32 g_exe_00cc5b84;
extern "C" void FUN_00764120();
extern "C" u32 g_exe_00cc5b88;
extern "C" u32 g_exe_00cc5b8c;
extern "C" u32 g_exe_00cc5bc0;
extern "C" u32 g_exe_00cc5bc4;
extern "C" u8 g_exe_00c04488[];
extern "C" u32 g_exe_00cc5bc8;
extern "C" void FUN_007649c0();
extern "C" u32 g_exe_00cc5bcc;
extern "C" void FUN_00764140();
extern "C" u32 g_exe_00cc5bd0;
extern "C" u32 g_exe_00cc5bd4;
extern "C" u32 g_exe_00cc5c08;
extern "C" u32 g_exe_00cc5c0c;
extern "C" u8 g_exe_00c044b8[];
extern "C" u32 g_exe_00cc5c10;
extern "C" void FUN_00764a00();
extern "C" u32 g_exe_00cc5c14;
extern "C" void FUN_00764160();
extern "C" u32 g_exe_00cc5c18;
extern "C" u32 g_exe_00cc5c1c;
extern "C" u32 g_exe_00cc5c50;
extern "C" u32 g_exe_00cc5c54;
extern "C" u8 g_exe_00c044dc[];
extern "C" u32 g_exe_00cc5c58;
extern "C" void FUN_00764a40();
extern "C" u32 g_exe_00cc5c5c;
extern "C" void FUN_00764180();
extern "C" u32 g_exe_00cc5c60;
extern "C" u32 g_exe_00cc5c64;
extern "C" u32 g_exe_00cc5cc8;
extern "C" u32 g_exe_00cc5ccc;
extern "C" u8 g_exe_00c045dc[];
extern "C" u32 g_exe_00cc5cd0;
extern "C" void FUN_00764c10();
extern "C" u32 g_exe_00cc5cd4;
extern "C" void FUN_007641b0();
extern "C" u32 g_exe_00cc5cd8;
extern "C" u32 g_exe_00cc5cdc;
extern "C" u32 g_exe_00cc5d10;
extern "C" u32 g_exe_00cc5d14;
extern "C" u8 g_exe_00c04604[];
extern "C" u32 g_exe_00cc5d18;
extern "C" void FUN_00764c50();
extern "C" u32 g_exe_00cc5d1c;
extern "C" void FUN_007641d0();
extern "C" u32 g_exe_00cc5d20;
extern "C" u32 g_exe_00cc5d24;
extern "C" u32 g_exe_00cc5de8;
extern "C" u32 g_exe_00cc5dec;
extern "C" u8 g_exe_00c046a0[];
extern "C" u32 g_exe_00cc5df0;
extern "C" void FUN_00764c90();
extern "C" u32 g_exe_00cc5df4;
extern "C" void FUN_00764230();
extern "C" u32 g_exe_00cc5df8;
extern "C" u32 g_exe_00cc5dfc;
extern "C" u32 g_exe_00cc5e30;
extern "C" u32 g_exe_00cc5e34;
extern "C" u8 g_exe_00c046d8[];
extern "C" u32 g_exe_00cc5e38;
extern "C" void FUN_00764250();
extern "C" u32 g_exe_00cc5e3c;
extern "C" void FUN_00764260();
extern "C" u32 g_exe_00cc5e40;
extern "C" u32 g_exe_00cc5e44;
extern "C" u32 g_exe_00cc5ea8;
extern "C" u32 g_exe_00cc5eac;
extern "C" u8 g_exe_00c04794[];
extern "C" u32 g_exe_00cc5eb0;
extern "C" void FUN_007644f0();
extern "C" u32 g_exe_00cc5eb4;
extern "C" void FUN_007642a0();
extern "C" u32 g_exe_00cc5eb8;
extern "C" u32 g_exe_00cc5ebc;
extern "C" u32 g_exe_00cc5ef0;
extern "C" u32 g_exe_00cc5ef4;
extern "C" u8 g_exe_00c047b8[];
extern "C" u32 g_exe_00cc5ef8;
extern "C" void FUN_00764bb0();
extern "C" u32 g_exe_00cc5efc;
extern "C" void FUN_007642c0();
extern "C" u32 g_exe_00cc5f00;
extern "C" u32 g_exe_00cc5f04;
extern "C" u32 g_exe_00cc5f38;
extern "C" u32 g_exe_00cc5f3c;
extern "C" u8 g_exe_00c047d8[];
extern "C" u32 g_exe_00cc5f40;
extern "C" void FUN_007642e0();
extern "C" u32 g_exe_00cc5f44;
extern "C" void FUN_00764300();
extern "C" u32 g_exe_00cc5f48;
extern "C" u32 g_exe_00cc5f4c;
extern "C" u32 g_exe_00cc5f80;
extern "C" u32 g_exe_00cc5f84;
extern "C" u8 g_exe_00c04a48[];
extern "C" u32 g_exe_00cc5f88;
extern "C" void FUN_00764340();
extern "C" u32 g_exe_00cc5f8c;
extern "C" void FUN_00764360();
extern "C" u32 g_exe_00cc5f90;
extern "C" u32 g_exe_00cc5f94;
extern "C" u32 g_exe_00cc6034;
extern "C" u32 g_exe_00cc6038;
extern "C" u8 g_exe_00c0531c[];
extern "C" u32 g_exe_00cc603c;
extern "C" void FUN_0077bae0();
extern "C" u32 g_exe_00cc6040;
extern "C" void FUN_0077bb00();
extern "C" u32 g_exe_00cc6044;
extern "C" u32 g_exe_00cc6048;
extern "C" u32 g_exe_00cc6298;
extern "C" u32 g_exe_00cc629c;
extern "C" u8 g_exe_00c09550[];
extern "C" u32 g_exe_00cc62a0;
extern "C" void FUN_007ca090();
extern "C" u32 g_exe_00cc62a4;
extern "C" void FUN_007ca0c0();
extern "C" u32 g_exe_00cc62a8;
extern "C" u32 g_exe_00cc62ac;
extern "C" u32 g_exe_00cc62e0;
extern "C" u32 g_exe_00cc62e4;
extern "C" u8 g_exe_00c09580[];
extern "C" u32 g_exe_00cc62e8;
extern "C" void FUN_007ca110();
extern "C" u32 g_exe_00cc62ec;
extern "C" void FUN_007ca140();
extern "C" u32 g_exe_00cc62f0;
extern "C" u32 g_exe_00cc62f4;
extern "C" u32 g_exe_00cc64a8;
extern "C" u32 g_exe_00cc64ac;
extern "C" u8 g_exe_00c095a4[];
extern "C" u32 g_exe_00cc64b0;
extern "C" void FUN_007ca190();
extern "C" u32 g_exe_00cc64b4;
extern "C" void FUN_007ca1c0();
extern "C" u32 g_exe_00cc64b8;
extern "C" u32 g_exe_00cc64bc;
extern "C" u32 g_exe_00cc66a0;
extern "C" u32 g_exe_00cc66a4;
extern "C" u8 g_exe_00c095cc[];
extern "C" u32 g_exe_00cc66a8;
extern "C" void FUN_007ca990();
extern "C" u32 g_exe_00cc66ac;
extern "C" void FUN_007ca210();
extern "C" u32 g_exe_00cc66b0;
extern "C" u32 g_exe_00cc66b4;
extern "C" u32 g_exe_00cc61c0;
extern "C" u32 g_exe_00cc61c4;
extern "C" u8 g_exe_00c095f8[];
extern "C" u32 g_exe_00cc61c8;
extern "C" void FUN_007ca230();
extern "C" u32 g_exe_00cc61cc;
extern "C" void FUN_007ca260();
extern "C" u32 g_exe_00cc61d0;
extern "C" u32 g_exe_00cc61d4;
extern "C" u32 g_exe_00cc63e8;
extern "C" u32 g_exe_00cc63ec;
extern "C" u8 g_exe_00c09654[];
extern "C" u32 g_exe_00cc63f0;
extern "C" void FUN_007ca2b0();
extern "C" u32 g_exe_00cc63f4;
extern "C" void FUN_007ca2e0();
extern "C" u32 g_exe_00cc63f8;
extern "C" u32 g_exe_00cc63fc;
extern "C" u32 g_exe_00cc6400;
extern "C" u32 g_exe_00cc6404;
extern "C" u8 g_exe_00c09680[];
extern "C" u32 g_exe_00cc6408;
extern "C" void FUN_007ca330();
extern "C" u32 g_exe_00cc640c;
extern "C" void FUN_007ca340();
extern "C" u32 g_exe_00cc6410;
extern "C" u32 g_exe_00cc6414;
extern "C" u32 g_exe_00cc6190;
extern "C" u32 g_exe_00cc6194;
extern "C" u8 g_exe_00c096b4[];
extern "C" u32 g_exe_00cc6198;
extern "C" void FUN_007ca370();
extern "C" u32 g_exe_00cc619c;
extern "C" void FUN_007ca380();
extern "C" u32 g_exe_00cc61a0;
extern "C" u32 g_exe_00cc61a4;
extern "C" u32 g_exe_00cc6340;
extern "C" u32 g_exe_00cc6344;
extern "C" u8 g_exe_00c096ec[];
extern "C" u32 g_exe_00cc6348;
extern "C" void FUN_007ca3b0();
extern "C" u32 g_exe_00cc634c;
extern "C" void FUN_007ca3c0();
extern "C" u32 g_exe_00cc6350;
extern "C" u32 g_exe_00cc6354;
extern "C" u32 g_exe_00cc61f0;
extern "C" u32 g_exe_00cc61f4;
extern "C" u8 g_exe_00c0975c[];
extern "C" u32 g_exe_00cc61f8;
extern "C" void FUN_007ca410();
extern "C" u32 g_exe_00cc61fc;
extern "C" void FUN_007ca430();
extern "C" u32 g_exe_00cc6200;
extern "C" u32 g_exe_00cc6204;
extern "C" u32 g_exe_00cc6700;
extern "C" u32 g_exe_00cc6704;
extern "C" u8 g_exe_00c09808[];
extern "C" u32 g_exe_00cc6708;
extern "C" void FUN_007caa00();
extern "C" u32 g_exe_00cc670c;
extern "C" void FUN_007ca4b0();
extern "C" u32 g_exe_00cc6710;
extern "C" u32 g_exe_00cc6714;
extern "C" u32 g_exe_00cc61a8;
extern "C" u32 g_exe_00cc61ac;
extern "C" u8 g_exe_00c0983c[];
extern "C" u32 g_exe_00cc61b0;
extern "C" void FUN_007ca870();
extern "C" u32 g_exe_00cc61b4;
extern "C" void FUN_007ca4d0();
extern "C" u32 g_exe_00cc61b8;
extern "C" u32 g_exe_00cc61bc;
extern "C" u32 g_exe_00cc61d8;
extern "C" u32 g_exe_00cc61dc;
extern "C" u8 g_exe_00c09878[];
extern "C" u32 g_exe_00cc61e0;
extern "C" void FUN_007caa20();
extern "C" u32 g_exe_00cc61e4;
extern "C" void FUN_007ca4f0();
extern "C" u32 g_exe_00cc61e8;
extern "C" u32 g_exe_00cc61ec;
extern "C" u32 g_exe_00cc6778;
extern "C" u32 g_exe_00cc677c;
extern "C" u8 g_exe_00c098b4[];
extern "C" u32 g_exe_00cc6780;
extern "C" void FUN_007ca8b0();
extern "C" u32 g_exe_00cc6784;
extern "C" void FUN_007ca510();
extern "C" u32 g_exe_00cc6788;
extern "C" u32 g_exe_00cc678c;
extern "C" u32 g_exe_00cc6688;
extern "C" u32 g_exe_00cc668c;
extern "C" u8 g_exe_00c098f0[];
extern "C" u32 g_exe_00cc6690;
extern "C" void FUN_007caa60();
extern "C" u32 g_exe_00cc6694;
extern "C" void FUN_007ca530();
extern "C" u32 g_exe_00cc6698;
extern "C" u32 g_exe_00cc669c;
extern "C" u32 g_exe_00cc6610;
extern "C" u32 g_exe_00cc6614;
extern "C" u8 g_exe_00c09a08[];
extern "C" u32 g_exe_00cc6618;
extern "C" void FUN_007caae0();
extern "C" u32 g_exe_00cc661c;
extern "C" void FUN_007ca570();
extern "C" u32 g_exe_00cc6620;
extern "C" u32 g_exe_00cc6624;
extern "C" u32 g_exe_00cc6220;
extern "C" u32 g_exe_00cc6224;
extern "C" u8 g_exe_00c09a40[];
extern "C" u32 g_exe_00cc6228;
extern "C" void FUN_007ca910();
extern "C" u32 g_exe_00cc622c;
extern "C" void FUN_007ca590();
extern "C" u32 g_exe_00cc6230;
extern "C" u32 g_exe_00cc6234;
extern "C" u32 g_exe_00cc692c;
extern "C" u32 g_exe_00cc6930;
extern "C" u8 g_exe_00c09a7c[];
extern "C" u32 g_exe_00cc6934;
extern "C" void FUN_007cab30();
extern "C" u32 g_exe_00cc6938;
extern "C" void FUN_007ca5b0();
extern "C" u32 g_exe_00cc693c;
extern "C" u32 g_exe_00cc6940;
extern "C" u32 g_exe_00cc6520;
extern "C" u32 g_exe_00cc6524;
extern "C" u8 g_exe_00c09b30[];
extern "C" u32 g_exe_00cc6528;
extern "C" void FUN_007cab50();
extern "C" u32 g_exe_00cc652c;
extern "C" void FUN_007ca5f0();
extern "C" u32 g_exe_00cc6530;
extern "C" u32 g_exe_00cc6534;
extern "C" u32 g_exe_00cc6568;
extern "C" u32 g_exe_00cc656c;
extern "C" u8 g_exe_00c09b74[];
extern "C" u32 g_exe_00cc6570;
extern "C" void FUN_007ca930();
extern "C" u32 g_exe_00cc6574;
extern "C" void FUN_007ca610();
extern "C" u32 g_exe_00cc6578;
extern "C" u32 g_exe_00cc657c;
extern "C" u32 g_exe_00cc68b0;
extern "C" u32 g_exe_00cc68b4;
extern "C" u8 g_exe_00c09bbc[];
extern "C" u32 g_exe_00cc68b8;
extern "C" void FUN_007cab70();
extern "C" u32 g_exe_00cc68bc;
extern "C" void FUN_007ca630();
extern "C" u32 g_exe_00cc68c0;
extern "C" u32 g_exe_00cc68c4;
extern "C" u32 g_exe_00cc6914;
extern "C" u32 g_exe_00cc6918;
extern "C" u8 g_exe_00c09bfc[];
extern "C" u32 g_exe_00cc691c;
extern "C" void FUN_007cab90();
extern "C" u32 g_exe_00cc6920;
extern "C" void FUN_007ca650();
extern "C" u32 g_exe_00cc6924;
extern "C" u32 g_exe_00cc6928;
extern "C" u32 g_exe_00cc62f8;
extern "C" u32 g_exe_00cc62fc;
extern "C" u8 g_exe_00c09c24[];
extern "C" u32 g_exe_00cc6300;
extern "C" void FUN_007ca970();
extern "C" u32 g_exe_00cc6304;
extern "C" void FUN_007ca670();
extern "C" u32 g_exe_00cc6308;
extern "C" u32 g_exe_00cc630c;
extern "C" u32 g_exe_00cc68fc;
extern "C" u32 g_exe_00cc6900;
extern "C" u8 g_exe_00c09c74[];
extern "C" u32 g_exe_00cc6904;
extern "C" void FUN_007ca690();
extern "C" u32 g_exe_00cc6908;
extern "C" void FUN_007ca6b0();
extern "C" u32 g_exe_00cc690c;
extern "C" u32 g_exe_00cc6910;
extern "C" u32 g_exe_00cc6a1c;
extern "C" u32 g_exe_00cc6a20;
extern "C" u8 g_exe_00c09c94[];
extern "C" u32 g_exe_00cc6a24;
extern "C" void FUN_007ca6f0();
extern "C" u32 g_exe_00cc6a28;
extern "C" void FUN_007ca710();
extern "C" u32 g_exe_00cc6a2c;
extern "C" u32 g_exe_00cc6a30;
extern "C" u32 g_exe_00cc66b8;
extern "C" u32 g_exe_00cc66bc;
extern "C" u8 g_exe_00c09d4c[];
extern "C" u32 g_exe_00cc66c0;
extern "C" void FUN_007ca750();
extern "C" u32 g_exe_00cc66c4;
extern "C" void FUN_007ca770();
extern "C" u32 g_exe_00cc66c8;
extern "C" u32 g_exe_00cc66cc;
extern "C" u32 g_exe_00cc6208;
extern "C" u32 g_exe_00cc620c;
extern "C" u8 g_exe_00c09d80[];
extern "C" u32 g_exe_00cc6210;
extern "C" void FUN_007ca7b0();
extern "C" u32 g_exe_00cc6214;
extern "C" void FUN_007ca7d0();
extern "C" u32 g_exe_00cc6218;
extern "C" u32 g_exe_00cc621c;
extern "C" u32 g_exe_00cc69a4;
extern "C" u32 g_exe_00cc69a8;
extern "C" u8 g_exe_00c09dd4[];
extern "C" u32 g_exe_00cc69ac;
extern "C" void FUN_007ca810();
extern "C" u32 g_exe_00cc69b0;
extern "C" void FUN_007ca830();
extern "C" u32 g_exe_00cc69b4;
extern "C" u32 g_exe_00cc69b8;
extern "C" u32 g_exe_00cc6b14;
extern "C" u32 g_exe_00cc6b18;
extern "C" u8 g_exe_00c0dd20[];
extern "C" u32 g_exe_00cc6b1c;
extern "C" void FUN_007f8b60();
extern "C" u32 g_exe_00cc6b20;
extern "C" void FUN_007f86d0();
extern "C" u32 g_exe_00cc6b24;
extern "C" u32 g_exe_00cc6b28;
extern "C" u32 g_exe_00cc6bbc;
extern "C" u32 g_exe_00cc6bc0;
extern "C" u8 g_exe_00c0ddd0[];
extern "C" u32 g_exe_00cc6bc4;
extern "C" void FUN_007f8ca0();
extern "C" u32 g_exe_00cc6bc8;
extern "C" void FUN_007f8720();
extern "C" u32 g_exe_00cc6bcc;
extern "C" u32 g_exe_00cc6bd0;
extern "C" u32 g_exe_00cc6c34;
extern "C" u32 g_exe_00cc6c38;
extern "C" u8 g_exe_00c0de1c[];
extern "C" u32 g_exe_00cc6c3c;
extern "C" void FUN_007f8b80();
extern "C" u32 g_exe_00cc6c40;
extern "C" void FUN_007f8750();
extern "C" u32 g_exe_00cc6c44;
extern "C" u32 g_exe_00cc6c48;
extern "C" u32 g_exe_00cc6c7c;
extern "C" u32 g_exe_00cc6c80;
extern "C" u8 g_exe_00c0de64[];
extern "C" u32 g_exe_00cc6c84;
extern "C" void FUN_007f8ba0();
extern "C" u32 g_exe_00cc6c88;
extern "C" void FUN_007f8770();
extern "C" u32 g_exe_00cc6c8c;
extern "C" u32 g_exe_00cc6c90;
extern "C" u32 g_exe_00cc6d24;
extern "C" u32 g_exe_00cc6d28;
extern "C" u8 g_exe_00c0ded4[];
extern "C" u32 g_exe_00cc6d2c;
extern "C" void FUN_007f8bc0();
extern "C" u32 g_exe_00cc6d30;
extern "C" void FUN_007f87b0();
extern "C" u32 g_exe_00cc6d34;
extern "C" u32 g_exe_00cc6d38;
extern "C" u32 g_exe_00cc6e5c;
extern "C" u32 g_exe_00cc6e60;
extern "C" u8 g_exe_00c0e04c[];
extern "C" u32 g_exe_00cc6e64;
extern "C" void FUN_007f8cc0();
extern "C" u32 g_exe_00cc6e68;
extern "C" void FUN_007f8860();
extern "C" u32 g_exe_00cc6e6c;
extern "C" u32 g_exe_00cc6e70;
extern "C" u32 g_exe_00cc6ea4;
extern "C" u32 g_exe_00cc6ea8;
extern "C" u8 g_exe_00c0e094[];
extern "C" u32 g_exe_00cc6eac;
extern "C" void FUN_007f8ce0();
extern "C" u32 g_exe_00cc6eb0;
extern "C" void FUN_007f8880();
extern "C" u32 g_exe_00cc6eb4;
extern "C" u32 g_exe_00cc6eb8;
extern "C" u32 g_exe_00cc6eec;
extern "C" u32 g_exe_00cc6ef0;
extern "C" u8 g_exe_00c0e0d8[];
extern "C" u32 g_exe_00cc6ef4;
extern "C" void FUN_007f8d00();
extern "C" u32 g_exe_00cc6ef8;
extern "C" void FUN_007f88a0();
extern "C" u32 g_exe_00cc6efc;
extern "C" u32 g_exe_00cc6f00;
extern "C" u32 g_exe_00cc6f64;
extern "C" u32 g_exe_00cc6f68;
extern "C" u8 g_exe_00c0e130[];
extern "C" u32 g_exe_00cc6f6c;
extern "C" void FUN_007f8d20();
extern "C" u32 g_exe_00cc6f70;
extern "C" void FUN_007f88d0();
extern "C" u32 g_exe_00cc6f74;
extern "C" u32 g_exe_00cc6f78;
extern "C" u32 g_exe_00cc6fac;
extern "C" u32 g_exe_00cc6fb0;
extern "C" u8 g_exe_00c0e160[];
extern "C" u32 g_exe_00cc6fb4;
extern "C" void FUN_007f8d40();
extern "C" u32 g_exe_00cc6fb8;
extern "C" void FUN_007f88f0();
extern "C" u32 g_exe_00cc6fbc;
extern "C" u32 g_exe_00cc6fc0;
extern "C" u32 g_exe_00cc7054;
extern "C" u32 g_exe_00cc7058;
extern "C" u8 g_exe_00c0e228[];
extern "C" u32 g_exe_00cc705c;
extern "C" void FUN_007f8dd0();
extern "C" u32 g_exe_00cc7060;
extern "C" void FUN_007f8940();
extern "C" u32 g_exe_00cc7064;
extern "C" u32 g_exe_00cc7068;
extern "C" u32 g_exe_00cc70fc;
extern "C" u32 g_exe_00cc7100;
extern "C" u8 g_exe_00c0e2e4[];
extern "C" u32 g_exe_00cc7104;
extern "C" void FUN_007f8d60();
extern "C" u32 g_exe_00cc7108;
extern "C" void FUN_007f8990();
extern "C" u32 g_exe_00cc710c;
extern "C" u32 g_exe_00cc7110;
extern "C" u32 g_exe_00cc71a4;
extern "C" u32 g_exe_00cc71a8;
extern "C" u8 g_exe_00c0e358[];
extern "C" u32 g_exe_00cc71ac;
extern "C" void FUN_007f8df0();
extern "C" u32 g_exe_00cc71b0;
extern "C" void FUN_007f89e0();
extern "C" u32 g_exe_00cc71b4;
extern "C" u32 g_exe_00cc71b8;
extern "C" u32 g_exe_00cc71ec;
extern "C" u32 g_exe_00cc71f0;
extern "C" u8 g_exe_00c0e380[];
extern "C" u32 g_exe_00cc71f4;
extern "C" void FUN_007f8e10();
extern "C" u32 g_exe_00cc71f8;
extern "C" void FUN_007f8a00();
extern "C" u32 g_exe_00cc71fc;
extern "C" u32 g_exe_00cc7200;
extern "C" u32 g_exe_00cc7234;
extern "C" u32 g_exe_00cc7238;
extern "C" u8 g_exe_00c0e3b4[];
extern "C" u32 g_exe_00cc723c;
extern "C" void FUN_007f8c00();
extern "C" u32 g_exe_00cc7240;
extern "C" void FUN_007f8a20();
extern "C" u32 g_exe_00cc7244;
extern "C" u32 g_exe_00cc7248;
extern "C" u32 g_exe_00cc72dc;
extern "C" u32 g_exe_00cc72e0;
extern "C" u8 g_exe_00c0e474[];
extern "C" u32 g_exe_00cc72e4;
extern "C" void FUN_007f8d80();
extern "C" u32 g_exe_00cc72e8;
extern "C" void FUN_007f8a70();
extern "C" u32 g_exe_00cc72ec;
extern "C" u32 g_exe_00cc72f0;
extern "C" u32 g_exe_00cc7324;
extern "C" u32 g_exe_00cc7328;
extern "C" u8 g_exe_00c0e4b8[];
extern "C" u32 g_exe_00cc732c;
extern "C" void FUN_007f8c50();
extern "C" u32 g_exe_00cc7330;
extern "C" void FUN_007f8a90();
extern "C" u32 g_exe_00cc7334;
extern "C" u32 g_exe_00cc7338;
extern "C" u32 g_exe_00cc736c;
extern "C" u32 g_exe_00cc7370;
extern "C" u8 g_exe_00c0e4f4[];
extern "C" u32 g_exe_00cc7374;
extern "C" void FUN_007f8c20();
extern "C" u32 g_exe_00cc7378;
extern "C" void FUN_007f8ab0();
extern "C" u32 g_exe_00cc737c;
extern "C" u32 g_exe_00cc7380;
extern "C" u32 g_exe_00cc7414;
extern "C" u32 g_exe_00cc7418;
extern "C" u8 g_exe_00c0e584[];
extern "C" u32 g_exe_00cc741c;
extern "C" void FUN_007f8e30();
extern "C" u32 g_exe_00cc7420;
extern "C" void FUN_007f8b00();
extern "C" u32 g_exe_00cc7424;
extern "C" u32 g_exe_00cc7428;
extern "C" u32 g_exe_00cc748c;
extern "C" u32 g_exe_00cc7490;
extern "C" u8 g_exe_00c0e5d0[];
extern "C" u32 g_exe_00cc7494;
extern "C" void FUN_007f8e50();
extern "C" u32 g_exe_00cc7498;
extern "C" void FUN_007f8b40();
extern "C" u32 g_exe_00cc749c;
extern "C" u32 g_exe_00cc74a0;
extern "C" u32 g_exe_00cc74d4;
extern "C" u32 g_exe_00cc74d8;
extern "C" u8 g_exe_00c0e784[];
extern "C" u32 g_exe_00cc74dc;
extern "C" void FUN_008075c0();
extern "C" u32 g_exe_00cc74e0;
extern "C" void FUN_008075d0();
extern "C" u32 g_exe_00cc74e4;
extern "C" u32 g_exe_00cc74e8;
extern "C" u32 g_exe_00cc784c;
extern "C" u32 g_exe_00cc7850;
extern "C" u8 g_exe_00c0f738[];
extern "C" u32 g_exe_00cc7854;
extern "C" void FUN_00807830();
extern "C" u32 g_exe_00cc7858;
extern "C" void FUN_00807850();
extern "C" u32 g_exe_00cc785c;
extern "C" u32 g_exe_00cc7860;
extern "C" u32 g_exe_00cc7894;
extern "C" u32 g_exe_00cc7898;
extern "C" u8 g_exe_00c0fb68[];
extern "C" u32 g_exe_00cc789c;
extern "C" void FUN_00809e40();
extern "C" u32 g_exe_00cc78a0;
extern "C" void FUN_00809790();
extern "C" u32 g_exe_00cc78a4;
extern "C" u32 g_exe_00cc78a8;
extern "C" u32 g_exe_00cc814c;
extern "C" u32 g_exe_00cc8150;
extern "C" u8 g_exe_00c11cf4[];
extern "C" u32 g_exe_00cc8154;
extern "C" void FUN_00892020();
extern "C" u32 g_exe_00cc8158;
extern "C" void FUN_00891c00();
extern "C" u32 g_exe_00cc815c;
extern "C" u32 g_exe_00cc8160;
extern "C" u32 g_exe_00cc8194;
extern "C" u32 g_exe_00cc8198;
extern "C" u8 g_exe_00c11d34[];
extern "C" u32 g_exe_00cc819c;
extern "C" void FUN_00892040();
extern "C" u32 g_exe_00cc81a0;
extern "C" void FUN_00891c20();
extern "C" u32 g_exe_00cc81a4;
extern "C" u32 g_exe_00cc81a8;
extern "C" u32 g_exe_00cc81dc;
extern "C" u32 g_exe_00cc81e0;
extern "C" u8 g_exe_00c11d68[];
extern "C" u32 g_exe_00cc81e4;
extern "C" void FUN_00892060();
extern "C" u32 g_exe_00cc81e8;
extern "C" void FUN_00891c40();
extern "C" u32 g_exe_00cc81ec;
extern "C" u32 g_exe_00cc81f0;
extern "C" u32 g_exe_00cc8254;
extern "C" u32 g_exe_00cc8258;
extern "C" u8 g_exe_00c11de8[];
extern "C" u32 g_exe_00cc825c;
extern "C" void FUN_00892080();
extern "C" u32 g_exe_00cc8260;
extern "C" void FUN_00891c80();
extern "C" u32 g_exe_00cc8264;
extern "C" u32 g_exe_00cc8268;
extern "C" u32 g_exe_00cc829c;
extern "C" u32 g_exe_00cc82a0;
extern "C" u8 g_exe_00c11e4c[];
extern "C" u32 g_exe_00cc82a4;
extern "C" void FUN_00892000();
extern "C" u32 g_exe_00cc82a8;
extern "C" void FUN_00891ca0();
extern "C" u32 g_exe_00cc82ac;
extern "C" u32 g_exe_00cc82b0;
extern "C" u32 g_exe_00cc8344;
extern "C" u32 g_exe_00cc8348;
extern "C" u8 g_exe_00c11f00[];
extern "C" u32 g_exe_00cc834c;
extern "C" void FUN_008920b0();
extern "C" u32 g_exe_00cc8350;
extern "C" void FUN_00891cf0();
extern "C" u32 g_exe_00cc8354;
extern "C" u32 g_exe_00cc8358;
extern "C" u32 g_exe_00cc83ec;
extern "C" u32 g_exe_00cc83f0;
extern "C" u8 g_exe_00c11fcc[];
extern "C" u32 g_exe_00cc83f4;
extern "C" void FUN_008920f0();
extern "C" u32 g_exe_00cc83f8;
extern "C" void FUN_00891d30();
extern "C" u32 g_exe_00cc83fc;
extern "C" u32 g_exe_00cc8400;
extern "C" u32 g_exe_00cc8434;
extern "C" u32 g_exe_00cc8438;
extern "C" u8 g_exe_00c11ff4[];
extern "C" u32 g_exe_00cc843c;
extern "C" void FUN_00891f10();
extern "C" u32 g_exe_00cc8440;
extern "C" void FUN_00891d50();
extern "C" u32 g_exe_00cc8444;
extern "C" u32 g_exe_00cc8448;
extern "C" u32 g_exe_00cc847c;
extern "C" u32 g_exe_00cc8480;
extern "C" u8 g_exe_00c12018[];
extern "C" u32 g_exe_00cc8484;
extern "C" void FUN_00891f30();
extern "C" u32 g_exe_00cc8488;
extern "C" void FUN_00891d70();
extern "C" u32 g_exe_00cc848c;
extern "C" u32 g_exe_00cc8490;
extern "C" u32 g_exe_00cc84c4;
extern "C" u32 g_exe_00cc84c8;
extern "C" u8 g_exe_00c12050[];
extern "C" u32 g_exe_00cc84cc;
extern "C" void FUN_00892110();
extern "C" u32 g_exe_00cc84d0;
extern "C" void FUN_00891d90();
extern "C" u32 g_exe_00cc84d4;
extern "C" u32 g_exe_00cc84d8;
extern "C" u32 g_exe_00cc850c;
extern "C" u32 g_exe_00cc8510;
extern "C" u8 g_exe_00c1208c[];
extern "C" u32 g_exe_00cc8514;
extern "C" void FUN_00892130();
extern "C" u32 g_exe_00cc8518;
extern "C" void FUN_00891db0();
extern "C" u32 g_exe_00cc851c;
extern "C" u32 g_exe_00cc8520;
extern "C" u32 g_exe_00cc8554;
extern "C" u32 g_exe_00cc8558;
extern "C" u8 g_exe_00c120bc[];
extern "C" u32 g_exe_00cc855c;
extern "C" void FUN_00891f50();
extern "C" u32 g_exe_00cc8560;
extern "C" void FUN_00891dd0();
extern "C" u32 g_exe_00cc8564;
extern "C" u32 g_exe_00cc8568;
extern "C" u32 g_exe_00cc859c;
extern "C" u32 g_exe_00cc85a0;
extern "C" u8 g_exe_00c120e0[];
extern "C" u32 g_exe_00cc85a4;
extern "C" void FUN_00891f70();
extern "C" u32 g_exe_00cc85a8;
extern "C" void FUN_00891df0();
extern "C" u32 g_exe_00cc85ac;
extern "C" u32 g_exe_00cc85b0;
extern "C" u32 g_exe_00cc85e4;
extern "C" u32 g_exe_00cc85e8;
extern "C" u8 g_exe_00c12108[];
extern "C" u32 g_exe_00cc85ec;
extern "C" void FUN_00891f90();
extern "C" u32 g_exe_00cc85f0;
extern "C" void FUN_00891e10();
extern "C" u32 g_exe_00cc85f4;
extern "C" u32 g_exe_00cc85f8;
extern "C" u32 g_exe_00cc865c;
extern "C" u32 g_exe_00cc8660;
extern "C" u8 g_exe_00c12160[];
extern "C" u32 g_exe_00cc8664;
extern "C" void FUN_00891fc0();
extern "C" u32 g_exe_00cc8668;
extern "C" void FUN_00891e50();
extern "C" u32 g_exe_00cc866c;
extern "C" u32 g_exe_00cc8670;
extern "C" u32 g_exe_00cc86d4;
extern "C" u32 g_exe_00cc86d8;
extern "C" u8 g_exe_00c121b0[];
extern "C" u32 g_exe_00cc86dc;
extern "C" void FUN_008921e0();
extern "C" u32 g_exe_00cc86e0;
extern "C" void FUN_00891e80();
extern "C" u32 g_exe_00cc86e4;
extern "C" u32 g_exe_00cc86e8;
extern "C" u32 g_exe_00cc871c;
extern "C" u32 g_exe_00cc8720;
extern "C" u8 g_exe_00c121cc[];
extern "C" u32 g_exe_00cc8724;
extern "C" void FUN_00891ea0();
extern "C" u32 g_exe_00cc8728;
extern "C" void FUN_00891eb0();
extern "C" u32 g_exe_00cc872c;
extern "C" u32 g_exe_00cc8730;
extern "C" u32 g_exe_00ccacdc;
extern "C" u32 g_exe_00ccace0;
extern "C" u8 g_exe_00c1ec84[];
extern "C" u32 g_exe_00ccace4;
extern "C" void FUN_00925dc0();
extern "C" u32 g_exe_00ccace8;
extern "C" void FUN_00925de0();
extern "C" u32 g_exe_00ccacec;
extern "C" u32 g_exe_00ccacf0;
extern "C" u32 g_exe_00ccad24;
extern "C" u32 g_exe_00ccad28;
extern "C" u8 g_exe_00c1ecb0[];
extern "C" u32 g_exe_00ccad2c;
extern "C" void FUN_00925e20();
extern "C" u32 g_exe_00ccad30;
extern "C" void FUN_00925e40();
extern "C" u32 g_exe_00ccad34;
extern "C" u32 g_exe_00ccad38;
extern "C" u32 g_exe_00ccad6c;
extern "C" u32 g_exe_00ccad70;
extern "C" u8 g_exe_00c1ecdc[];
extern "C" u32 g_exe_00ccad74;
extern "C" void FUN_00925e80();
extern "C" u32 g_exe_00ccad78;
extern "C" void FUN_00925ea0();
extern "C" u32 g_exe_00ccad7c;
extern "C" u32 g_exe_00ccad80;
extern "C" u32 g_exe_00ccadb4;
extern "C" u32 g_exe_00ccadb8;
extern "C" u8 g_exe_00c1ed08[];
extern "C" u32 g_exe_00ccadbc;
extern "C" void FUN_00925ee0();
extern "C" u32 g_exe_00ccadc0;
extern "C" void FUN_00925f00();
extern "C" u32 g_exe_00ccadc4;
extern "C" u32 g_exe_00ccadc8;
extern "C" u32 g_exe_00ccadfc;
extern "C" u32 g_exe_00ccae00;
extern "C" u8 g_exe_00c1ed5c[];
extern "C" u32 g_exe_00ccae04;
extern "C" void FUN_009261a0();
extern "C" u32 g_exe_00ccae08;
extern "C" void FUN_00925f40();
extern "C" u32 g_exe_00ccae0c;
extern "C" u32 g_exe_00ccae10;
extern "C" u32 g_exe_00ccae44;
extern "C" u32 g_exe_00ccae48;
extern "C" u8 g_exe_00c1ed90[];
extern "C" u32 g_exe_00ccae4c;
extern "C" void FUN_00925f60();
extern "C" u32 g_exe_00ccae50;
extern "C" void FUN_00925f80();
extern "C" u32 g_exe_00ccae54;
extern "C" u32 g_exe_00ccae58;
extern "C" u32 g_exe_00ccaf1c;
extern "C" u32 g_exe_00ccaf20;
extern "C" u8 g_exe_00c1eeb0[];
extern "C" u32 g_exe_00ccaf24;
extern "C" void FUN_00926010();
extern "C" u32 g_exe_00ccaf28;
extern "C" void FUN_00926030();
extern "C" u32 g_exe_00ccaf2c;
extern "C" u32 g_exe_00ccaf30;

// FUNCTION: SpinTires.exe 0x00be0080 _FUN_00be0080 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc1c40
// RELOC: 0xb DIR32 _g_exe_00bf5f00
// RELOC: 0x11 DIR32 _g_exe_00cc1c44
// RELOC: 0x15 DIR32 _g_exe_00bf5f14
// RELOC: 0x1b DIR32 _g_exe_00cc1c48
// RELOC: 0x1f DIR32 _g_exe_0069bff0
// RELOC: 0x25 DIR32 _g_exe_00cc1c4c
// RELOC: 0x29 DIR32 _g_exe_0069c010
// RELOC: 0x2e DIR32 _g_exe_00cc1c50
// RELOC: 0x34 DIR32 _g_exe_00cc1c54
extern "C" void FUN_00be0080() {
    u32 r = FUN_0069c020();
    g_exe_00cc1c40 = (u32)&g_exe_00bf5f00;
    g_exe_00cc1c44 = (u32)&g_exe_00bf5f14;
    g_exe_00cc1c48 = (u32)FUN_0069bff0;
    g_exe_00cc1c4c = (u32)FUN_0069c010;
    g_exe_00cc1c50 = r;
    g_exe_00cc1c54 = 0x20;
}

// FUNCTION: SpinTires.exe 0x00be0250 _FUN_00be0250 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc1ddc
// RELOC: 0xb DIR32 _g_exe_00bf838c
// RELOC: 0x11 DIR32 _g_exe_00cc1de0
// RELOC: 0x15 DIR32 _g_exe_00bf83a8
// RELOC: 0x1b DIR32 _g_exe_00cc1de4
// RELOC: 0x1f DIR32 _g_exe_006db7e0
// RELOC: 0x25 DIR32 _g_exe_00cc1de8
// RELOC: 0x29 DIR32 _g_exe_006db7f0
// RELOC: 0x2e DIR32 _g_exe_00cc1dec
// RELOC: 0x34 DIR32 _g_exe_00cc1df0
extern "C" void FUN_00be0250() {
    u32 r = FUN_006db800();
    g_exe_00cc1ddc = (u32)&g_exe_00bf838c;
    g_exe_00cc1de0 = (u32)&g_exe_00bf83a8;
    g_exe_00cc1de4 = (u32)FUN_006db7e0;
    g_exe_00cc1de8 = (u32)FUN_006db7f0;
    g_exe_00cc1dec = r;
    g_exe_00cc1df0 = 0x8;
}

// FUNCTION: SpinTires.exe 0x00be02d0 _FUN_00be02d0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc1e24
// RELOC: 0xb DIR32 _g_exe_00bf83c4
// RELOC: 0x11 DIR32 _g_exe_00cc1e28
// RELOC: 0x15 DIR32 _g_exe_00bf83d4
// RELOC: 0x1b DIR32 _g_exe_00cc1e2c
// RELOC: 0x1f DIR32 _g_exe_006dbd40
// RELOC: 0x25 DIR32 _g_exe_00cc1e30
// RELOC: 0x29 DIR32 _g_exe_006db820
// RELOC: 0x2e DIR32 _g_exe_00cc1e34
// RELOC: 0x34 DIR32 _g_exe_00cc1e38
extern "C" void FUN_00be02d0() {
    u32 r = FUN_006dbd60();
    g_exe_00cc1e24 = (u32)&g_exe_00bf83c4;
    g_exe_00cc1e28 = (u32)&g_exe_00bf83d4;
    g_exe_00cc1e2c = (u32)FUN_006dbd40;
    g_exe_00cc1e30 = (u32)FUN_006db820;
    g_exe_00cc1e34 = r;
    g_exe_00cc1e38 = 0x100;
}

// FUNCTION: SpinTires.exe 0x00be0340 _FUN_00be0340 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc1e6c
// RELOC: 0xb DIR32 _g_exe_00bf83e4
// RELOC: 0x11 DIR32 _g_exe_00cc1e70
// RELOC: 0x15 DIR32 _g_exe_00bf83fc
// RELOC: 0x1b DIR32 _g_exe_00cc1e74
// RELOC: 0x1f DIR32 _g_exe_006dc110
// RELOC: 0x25 DIR32 _g_exe_00cc1e78
// RELOC: 0x29 DIR32 _g_exe_006db840
// RELOC: 0x2e DIR32 _g_exe_00cc1e7c
// RELOC: 0x34 DIR32 _g_exe_00cc1e80
extern "C" void FUN_00be0340() {
    u32 r = FUN_006dc130();
    g_exe_00cc1e6c = (u32)&g_exe_00bf83e4;
    g_exe_00cc1e70 = (u32)&g_exe_00bf83fc;
    g_exe_00cc1e74 = (u32)FUN_006dc110;
    g_exe_00cc1e78 = (u32)FUN_006db840;
    g_exe_00cc1e7c = r;
    g_exe_00cc1e80 = 0x3c;
}

// FUNCTION: SpinTires.exe 0x00be03b0 _FUN_00be03b0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc1eb4
// RELOC: 0xb DIR32 _g_exe_00bf8414
// RELOC: 0x11 DIR32 _g_exe_00cc1eb8
// RELOC: 0x15 DIR32 _g_exe_00bf842c
// RELOC: 0x1b DIR32 _g_exe_00cc1ebc
// RELOC: 0x1f DIR32 _g_exe_006dbd80
// RELOC: 0x25 DIR32 _g_exe_00cc1ec0
// RELOC: 0x29 DIR32 _g_exe_006db860
// RELOC: 0x2e DIR32 _g_exe_00cc1ec4
// RELOC: 0x34 DIR32 _g_exe_00cc1ec8
extern "C" void FUN_00be03b0() {
    u32 r = FUN_006dbda0();
    g_exe_00cc1eb4 = (u32)&g_exe_00bf8414;
    g_exe_00cc1eb8 = (u32)&g_exe_00bf842c;
    g_exe_00cc1ebc = (u32)FUN_006dbd80;
    g_exe_00cc1ec0 = (u32)FUN_006db860;
    g_exe_00cc1ec4 = r;
    g_exe_00cc1ec8 = 0x30;
}

// FUNCTION: SpinTires.exe 0x00be0570 _FUN_00be0570 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc201c
// RELOC: 0xb DIR32 _g_exe_00bf84fc
// RELOC: 0x11 DIR32 _g_exe_00cc2020
// RELOC: 0x15 DIR32 _g_exe_00bf850c
// RELOC: 0x1b DIR32 _g_exe_00cc2024
// RELOC: 0x1f DIR32 _g_exe_006db8f0
// RELOC: 0x25 DIR32 _g_exe_00cc2028
// RELOC: 0x29 DIR32 _g_exe_006db910
// RELOC: 0x2e DIR32 _g_exe_00cc202c
// RELOC: 0x34 DIR32 _g_exe_00cc2030
extern "C" void FUN_00be0570() {
    u32 r = FUN_006db920();
    g_exe_00cc201c = (u32)&g_exe_00bf84fc;
    g_exe_00cc2020 = (u32)&g_exe_00bf850c;
    g_exe_00cc2024 = (u32)FUN_006db8f0;
    g_exe_00cc2028 = (u32)FUN_006db910;
    g_exe_00cc202c = r;
    g_exe_00cc2030 = 0x70;
}

// FUNCTION: SpinTires.exe 0x00be0690 _FUN_00be0690 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc20f4
// RELOC: 0xb DIR32 _g_exe_00bf8584
// RELOC: 0x11 DIR32 _g_exe_00cc20f8
// RELOC: 0x15 DIR32 _g_exe_00bf85a4
// RELOC: 0x1b DIR32 _g_exe_00cc20fc
// RELOC: 0x1f DIR32 _g_exe_006dc150
// RELOC: 0x25 DIR32 _g_exe_00cc2100
// RELOC: 0x29 DIR32 _g_exe_006db9b0
// RELOC: 0x2e DIR32 _g_exe_00cc2104
// RELOC: 0x34 DIR32 _g_exe_00cc2108
extern "C" void FUN_00be0690() {
    u32 r = FUN_006dc170();
    g_exe_00cc20f4 = (u32)&g_exe_00bf8584;
    g_exe_00cc20f8 = (u32)&g_exe_00bf85a4;
    g_exe_00cc20fc = (u32)FUN_006dc150;
    g_exe_00cc2100 = (u32)FUN_006db9b0;
    g_exe_00cc2104 = r;
    g_exe_00cc2108 = 0x1c;
}

// FUNCTION: SpinTires.exe 0x00be0730 _FUN_00be0730 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc216c
// RELOC: 0xb DIR32 _g_exe_00bf85dc
// RELOC: 0x11 DIR32 _g_exe_00cc2170
// RELOC: 0x15 DIR32 _g_exe_00bf85f0
// RELOC: 0x1b DIR32 _g_exe_00cc2174
// RELOC: 0x1f DIR32 _g_exe_006dbea0
// RELOC: 0x25 DIR32 _g_exe_00cc2178
// RELOC: 0x29 DIR32 _g_exe_006db9e0
// RELOC: 0x2e DIR32 _g_exe_00cc217c
// RELOC: 0x34 DIR32 _g_exe_00cc2180
extern "C" void FUN_00be0730() {
    u32 r = FUN_006dbec0();
    g_exe_00cc216c = (u32)&g_exe_00bf85dc;
    g_exe_00cc2170 = (u32)&g_exe_00bf85f0;
    g_exe_00cc2174 = (u32)FUN_006dbea0;
    g_exe_00cc2178 = (u32)FUN_006db9e0;
    g_exe_00cc217c = r;
    g_exe_00cc2180 = 0x40;
}

// FUNCTION: SpinTires.exe 0x00be07f0 _FUN_00be07f0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc21e4
// RELOC: 0xb DIR32 _g_exe_00bf8614
// RELOC: 0x11 DIR32 _g_exe_00cc21e8
// RELOC: 0x15 DIR32 _g_exe_00bf8620
// RELOC: 0x1b DIR32 _g_exe_00cc21ec
// RELOC: 0x1f DIR32 _g_exe_006dbee0
// RELOC: 0x25 DIR32 _g_exe_00cc21f0
// RELOC: 0x29 DIR32 _g_exe_006dba10
// RELOC: 0x2e DIR32 _g_exe_00cc21f4
// RELOC: 0x34 DIR32 _g_exe_00cc21f8
extern "C" void FUN_00be07f0() {
    u32 r = FUN_006dbf10();
    g_exe_00cc21e4 = (u32)&g_exe_00bf8614;
    g_exe_00cc21e8 = (u32)&g_exe_00bf8620;
    g_exe_00cc21ec = (u32)FUN_006dbee0;
    g_exe_00cc21f0 = (u32)FUN_006dba10;
    g_exe_00cc21f4 = r;
    g_exe_00cc21f8 = 0x30;
}

// FUNCTION: SpinTires.exe 0x00be0870 _FUN_00be0870 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc222c
// RELOC: 0xb DIR32 _g_exe_00bf8630
// RELOC: 0x11 DIR32 _g_exe_00cc2230
// RELOC: 0x15 DIR32 _g_exe_00bf8640
// RELOC: 0x1b DIR32 _g_exe_00cc2234
// RELOC: 0x1f DIR32 _g_exe_006dbf20
// RELOC: 0x25 DIR32 _g_exe_00cc2238
// RELOC: 0x29 DIR32 _g_exe_006dba30
// RELOC: 0x2e DIR32 _g_exe_00cc223c
// RELOC: 0x34 DIR32 _g_exe_00cc2240
extern "C" void FUN_00be0870() {
    u32 r = FUN_006dbf50();
    g_exe_00cc222c = (u32)&g_exe_00bf8630;
    g_exe_00cc2230 = (u32)&g_exe_00bf8640;
    g_exe_00cc2234 = (u32)FUN_006dbf20;
    g_exe_00cc2238 = (u32)FUN_006dba30;
    g_exe_00cc223c = r;
    g_exe_00cc2240 = 0x40;
}

// FUNCTION: SpinTires.exe 0x00be08e0 _FUN_00be08e0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2274
// RELOC: 0xb DIR32 _g_exe_00bf8654
// RELOC: 0x11 DIR32 _g_exe_00cc2278
// RELOC: 0x15 DIR32 _g_exe_00bf866c
// RELOC: 0x1b DIR32 _g_exe_00cc227c
// RELOC: 0x1f DIR32 _g_exe_006dbf60
// RELOC: 0x25 DIR32 _g_exe_00cc2280
// RELOC: 0x29 DIR32 _g_exe_006dba50
// RELOC: 0x2e DIR32 _g_exe_00cc2284
// RELOC: 0x34 DIR32 _g_exe_00cc2288
extern "C" void FUN_00be08e0() {
    u32 r = FUN_006dbfa0();
    g_exe_00cc2274 = (u32)&g_exe_00bf8654;
    g_exe_00cc2278 = (u32)&g_exe_00bf866c;
    g_exe_00cc227c = (u32)FUN_006dbf60;
    g_exe_00cc2280 = (u32)FUN_006dba50;
    g_exe_00cc2284 = r;
    g_exe_00cc2288 = 0x60;
}

// FUNCTION: SpinTires.exe 0x00be0950 _FUN_00be0950 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc22bc
// RELOC: 0xb DIR32 _g_exe_00bf8688
// RELOC: 0x11 DIR32 _g_exe_00cc22c0
// RELOC: 0x15 DIR32 _g_exe_00bf86a0
// RELOC: 0x1b DIR32 _g_exe_00cc22c4
// RELOC: 0x1f DIR32 _g_exe_006dbfb0
// RELOC: 0x25 DIR32 _g_exe_00cc22c8
// RELOC: 0x29 DIR32 _g_exe_006dba70
// RELOC: 0x2e DIR32 _g_exe_00cc22cc
// RELOC: 0x34 DIR32 _g_exe_00cc22d0
extern "C" void FUN_00be0950() {
    u32 r = FUN_006dbff0();
    g_exe_00cc22bc = (u32)&g_exe_00bf8688;
    g_exe_00cc22c0 = (u32)&g_exe_00bf86a0;
    g_exe_00cc22c4 = (u32)FUN_006dbfb0;
    g_exe_00cc22c8 = (u32)FUN_006dba70;
    g_exe_00cc22cc = r;
    g_exe_00cc22d0 = 0x30;
}

// FUNCTION: SpinTires.exe 0x00be09c0 _FUN_00be09c0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2304
// RELOC: 0xb DIR32 _g_exe_00bf86bc
// RELOC: 0x11 DIR32 _g_exe_00cc2308
// RELOC: 0x15 DIR32 _g_exe_00bf86dc
// RELOC: 0x1b DIR32 _g_exe_00cc230c
// RELOC: 0x1f DIR32 _g_exe_006dc180
// RELOC: 0x25 DIR32 _g_exe_00cc2310
// RELOC: 0x29 DIR32 _g_exe_006dba90
// RELOC: 0x2e DIR32 _g_exe_00cc2314
// RELOC: 0x34 DIR32 _g_exe_00cc2318
extern "C" void FUN_00be09c0() {
    u32 r = FUN_006dc190();
    g_exe_00cc2304 = (u32)&g_exe_00bf86bc;
    g_exe_00cc2308 = (u32)&g_exe_00bf86dc;
    g_exe_00cc230c = (u32)FUN_006dc180;
    g_exe_00cc2310 = (u32)FUN_006dba90;
    g_exe_00cc2314 = r;
    g_exe_00cc2318 = 0x20;
}

// FUNCTION: SpinTires.exe 0x00be0a40 _FUN_00be0a40 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc234c
// RELOC: 0xb DIR32 _g_exe_00bf86fc
// RELOC: 0x11 DIR32 _g_exe_00cc2350
// RELOC: 0x15 DIR32 _g_exe_00bf8710
// RELOC: 0x1b DIR32 _g_exe_00cc2354
// RELOC: 0x1f DIR32 _g_exe_006dbab0
// RELOC: 0x25 DIR32 _g_exe_00cc2358
// RELOC: 0x29 DIR32 _g_exe_006dbad0
// RELOC: 0x2e DIR32 _g_exe_00cc235c
// RELOC: 0x34 DIR32 _g_exe_00cc2360
extern "C" void FUN_00be0a40() {
    u32 r = FUN_006dbae0();
    g_exe_00cc234c = (u32)&g_exe_00bf86fc;
    g_exe_00cc2350 = (u32)&g_exe_00bf8710;
    g_exe_00cc2354 = (u32)FUN_006dbab0;
    g_exe_00cc2358 = (u32)FUN_006dbad0;
    g_exe_00cc235c = r;
    g_exe_00cc2360 = 0x60;
}

// FUNCTION: SpinTires.exe 0x00be0ab0 _FUN_00be0ab0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2394
// RELOC: 0xb DIR32 _g_exe_00bf8724
// RELOC: 0x11 DIR32 _g_exe_00cc2398
// RELOC: 0x15 DIR32 _g_exe_00bf8734
// RELOC: 0x1b DIR32 _g_exe_00cc239c
// RELOC: 0x1f DIR32 _g_exe_006dc000
// RELOC: 0x25 DIR32 _g_exe_00cc23a0
// RELOC: 0x29 DIR32 _g_exe_006dbb10
// RELOC: 0x2e DIR32 _g_exe_00cc23a4
// RELOC: 0x34 DIR32 _g_exe_00cc23a8
extern "C" void FUN_00be0ab0() {
    u32 r = FUN_006dc030();
    g_exe_00cc2394 = (u32)&g_exe_00bf8724;
    g_exe_00cc2398 = (u32)&g_exe_00bf8734;
    g_exe_00cc239c = (u32)FUN_006dc000;
    g_exe_00cc23a0 = (u32)FUN_006dbb10;
    g_exe_00cc23a4 = r;
    g_exe_00cc23a8 = 0x20;
}

// FUNCTION: SpinTires.exe 0x00be0b40 _FUN_00be0b40 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc23dc
// RELOC: 0xb DIR32 _g_exe_00bf8764
// RELOC: 0x11 DIR32 _g_exe_00cc23e0
// RELOC: 0x15 DIR32 _g_exe_00bf8778
// RELOC: 0x1b DIR32 _g_exe_00cc23e4
// RELOC: 0x1f DIR32 _g_exe_006dc040
// RELOC: 0x25 DIR32 _g_exe_00cc23e8
// RELOC: 0x29 DIR32 _g_exe_006dbb30
// RELOC: 0x2e DIR32 _g_exe_00cc23ec
// RELOC: 0x34 DIR32 _g_exe_00cc23f0
extern "C" void FUN_00be0b40() {
    u32 r = FUN_006dc070();
    g_exe_00cc23dc = (u32)&g_exe_00bf8764;
    g_exe_00cc23e0 = (u32)&g_exe_00bf8778;
    g_exe_00cc23e4 = (u32)FUN_006dc040;
    g_exe_00cc23e8 = (u32)FUN_006dbb30;
    g_exe_00cc23ec = r;
    g_exe_00cc23f0 = 0x60;
}

// FUNCTION: SpinTires.exe 0x00be0c30 _FUN_00be0c30 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2484
// RELOC: 0xb DIR32 _g_exe_00bf87b8
// RELOC: 0x11 DIR32 _g_exe_00cc2488
// RELOC: 0x15 DIR32 _g_exe_00bf87cc
// RELOC: 0x1b DIR32 _g_exe_00cc248c
// RELOC: 0x1f DIR32 _g_exe_006dc1a0
// RELOC: 0x25 DIR32 _g_exe_00cc2490
// RELOC: 0x29 DIR32 _g_exe_006dbb70
// RELOC: 0x2e DIR32 _g_exe_00cc2494
// RELOC: 0x34 DIR32 _g_exe_00cc2498
extern "C" void FUN_00be0c30() {
    u32 r = FUN_006dc1e0();
    g_exe_00cc2484 = (u32)&g_exe_00bf87b8;
    g_exe_00cc2488 = (u32)&g_exe_00bf87cc;
    g_exe_00cc248c = (u32)FUN_006dc1a0;
    g_exe_00cc2490 = (u32)FUN_006dbb70;
    g_exe_00cc2494 = r;
    g_exe_00cc2498 = 0x50;
}

// FUNCTION: SpinTires.exe 0x00be0cb0 _FUN_00be0cb0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc24cc
// RELOC: 0xb DIR32 _g_exe_00bf87e0
// RELOC: 0x11 DIR32 _g_exe_00cc24d0
// RELOC: 0x15 DIR32 _g_exe_00bf87f4
// RELOC: 0x1b DIR32 _g_exe_00cc24d4
// RELOC: 0x1f DIR32 _g_exe_006dc080
// RELOC: 0x25 DIR32 _g_exe_00cc24d8
// RELOC: 0x29 DIR32 _g_exe_006dbb90
// RELOC: 0x2e DIR32 _g_exe_00cc24dc
// RELOC: 0x34 DIR32 _g_exe_00cc24e0
extern "C" void FUN_00be0cb0() {
    u32 r = FUN_006dc0b0();
    g_exe_00cc24cc = (u32)&g_exe_00bf87e0;
    g_exe_00cc24d0 = (u32)&g_exe_00bf87f4;
    g_exe_00cc24d4 = (u32)FUN_006dc080;
    g_exe_00cc24d8 = (u32)FUN_006dbb90;
    g_exe_00cc24dc = r;
    g_exe_00cc24e0 = 0xa0;
}

// FUNCTION: SpinTires.exe 0x00be0d50 _FUN_00be0d50 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2544
// RELOC: 0xb DIR32 _g_exe_00bf8820
// RELOC: 0x11 DIR32 _g_exe_00cc2548
// RELOC: 0x15 DIR32 _g_exe_00bf882c
// RELOC: 0x1b DIR32 _g_exe_00cc254c
// RELOC: 0x1f DIR32 _g_exe_006dbdc0
// RELOC: 0x25 DIR32 _g_exe_00cc2550
// RELOC: 0x29 DIR32 _g_exe_006dbbc0
// RELOC: 0x2e DIR32 _g_exe_00cc2554
// RELOC: 0x34 DIR32 _g_exe_00cc2558
extern "C" void FUN_00be0d50() {
    u32 r = FUN_006dbe00();
    g_exe_00cc2544 = (u32)&g_exe_00bf8820;
    g_exe_00cc2548 = (u32)&g_exe_00bf882c;
    g_exe_00cc254c = (u32)FUN_006dbdc0;
    g_exe_00cc2550 = (u32)FUN_006dbbc0;
    g_exe_00cc2554 = r;
    g_exe_00cc2558 = 0x1c;
}

// FUNCTION: SpinTires.exe 0x00be0df0 _FUN_00be0df0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc25bc
// RELOC: 0xb DIR32 _g_exe_00bf8864
// RELOC: 0x11 DIR32 _g_exe_00cc25c0
// RELOC: 0x15 DIR32 _g_exe_00bf8878
// RELOC: 0x1b DIR32 _g_exe_00cc25c4
// RELOC: 0x1f DIR32 _g_exe_006dc1f0
// RELOC: 0x25 DIR32 _g_exe_00cc25c8
// RELOC: 0x29 DIR32 _g_exe_006dbc00
// RELOC: 0x2e DIR32 _g_exe_00cc25cc
// RELOC: 0x34 DIR32 _g_exe_00cc25d0
extern "C" void FUN_00be0df0() {
    u32 r = FUN_006dc220();
    g_exe_00cc25bc = (u32)&g_exe_00bf8864;
    g_exe_00cc25c0 = (u32)&g_exe_00bf8878;
    g_exe_00cc25c4 = (u32)FUN_006dc1f0;
    g_exe_00cc25c8 = (u32)FUN_006dbc00;
    g_exe_00cc25cc = r;
    g_exe_00cc25d0 = 0x20;
}

// FUNCTION: SpinTires.exe 0x00be0e90 _FUN_00be0e90 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2634
// RELOC: 0xb DIR32 _g_exe_00bf88a4
// RELOC: 0x11 DIR32 _g_exe_00cc2638
// RELOC: 0x15 DIR32 _g_exe_00bf88b8
// RELOC: 0x1b DIR32 _g_exe_00cc263c
// RELOC: 0x1f DIR32 _g_exe_006dbe10
// RELOC: 0x25 DIR32 _g_exe_00cc2640
// RELOC: 0x29 DIR32 _g_exe_006dbc30
// RELOC: 0x2e DIR32 _g_exe_00cc2644
// RELOC: 0x34 DIR32 _g_exe_00cc2648
extern "C" void FUN_00be0e90() {
    u32 r = FUN_006dbe50();
    g_exe_00cc2634 = (u32)&g_exe_00bf88a4;
    g_exe_00cc2638 = (u32)&g_exe_00bf88b8;
    g_exe_00cc263c = (u32)FUN_006dbe10;
    g_exe_00cc2640 = (u32)FUN_006dbc30;
    g_exe_00cc2644 = r;
    g_exe_00cc2648 = 0x70;
}

// FUNCTION: SpinTires.exe 0x00be0fc0 _FUN_00be0fc0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc273c
// RELOC: 0xb DIR32 _g_exe_00bf891c
// RELOC: 0x11 DIR32 _g_exe_00cc2740
// RELOC: 0x15 DIR32 _g_exe_00bf8934
// RELOC: 0x1b DIR32 _g_exe_00cc2744
// RELOC: 0x1f DIR32 _g_exe_006dbe60
// RELOC: 0x25 DIR32 _g_exe_00cc2748
// RELOC: 0x29 DIR32 _g_exe_006dbc90
// RELOC: 0x2e DIR32 _g_exe_00cc274c
// RELOC: 0x34 DIR32 _g_exe_00cc2750
extern "C" void FUN_00be0fc0() {
    u32 r = FUN_006dbe70();
    g_exe_00cc273c = (u32)&g_exe_00bf891c;
    g_exe_00cc2740 = (u32)&g_exe_00bf8934;
    g_exe_00cc2744 = (u32)FUN_006dbe60;
    g_exe_00cc2748 = (u32)FUN_006dbc90;
    g_exe_00cc274c = r;
    g_exe_00cc2750 = 0x8;
}

// FUNCTION: SpinTires.exe 0x00be1030 _FUN_00be1030 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2784
// RELOC: 0xb DIR32 _g_exe_00bf8950
// RELOC: 0x11 DIR32 _g_exe_00cc2788
// RELOC: 0x15 DIR32 _g_exe_00bf8960
// RELOC: 0x1b DIR32 _g_exe_00cc278c
// RELOC: 0x1f DIR32 _g_exe_006dc280
// RELOC: 0x25 DIR32 _g_exe_00cc2790
// RELOC: 0x29 DIR32 _g_exe_006dbcb0
// RELOC: 0x2e DIR32 _g_exe_00cc2794
// RELOC: 0x34 DIR32 _g_exe_00cc2798
extern "C" void FUN_00be1030() {
    u32 r = FUN_006dc290();
    g_exe_00cc2784 = (u32)&g_exe_00bf8950;
    g_exe_00cc2788 = (u32)&g_exe_00bf8960;
    g_exe_00cc278c = (u32)FUN_006dc280;
    g_exe_00cc2790 = (u32)FUN_006dbcb0;
    g_exe_00cc2794 = r;
    g_exe_00cc2798 = 0x70;
}

// FUNCTION: SpinTires.exe 0x00be1190 _FUN_00be1190 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc288c
// RELOC: 0xb DIR32 _g_exe_00bf8fe4
// RELOC: 0x11 DIR32 _g_exe_00cc2890
// RELOC: 0x15 DIR32 _g_exe_00bf8ffc
// RELOC: 0x1b DIR32 _g_exe_00cc2894
// RELOC: 0x1f DIR32 _g_exe_006ddba0
// RELOC: 0x25 DIR32 _g_exe_00cc2898
// RELOC: 0x29 DIR32 _g_exe_006ddbc0
// RELOC: 0x2e DIR32 _g_exe_00cc289c
// RELOC: 0x34 DIR32 _g_exe_00cc28a0
extern "C" void FUN_00be1190() {
    u32 r = FUN_006ddbd0();
    g_exe_00cc288c = (u32)&g_exe_00bf8fe4;
    g_exe_00cc2890 = (u32)&g_exe_00bf8ffc;
    g_exe_00cc2894 = (u32)FUN_006ddba0;
    g_exe_00cc2898 = (u32)FUN_006ddbc0;
    g_exe_00cc289c = r;
    g_exe_00cc28a0 = 0xe0;
}

// FUNCTION: SpinTires.exe 0x00be1210 _FUN_00be1210 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc28d4
// RELOC: 0xb DIR32 _g_exe_00bf9014
// RELOC: 0x11 DIR32 _g_exe_00cc28d8
// RELOC: 0x15 DIR32 _g_exe_00bf902c
// RELOC: 0x1b DIR32 _g_exe_00cc28dc
// RELOC: 0x1f DIR32 _g_exe_006ddc00
// RELOC: 0x25 DIR32 _g_exe_00cc28e0
// RELOC: 0x29 DIR32 _g_exe_006ddc20
// RELOC: 0x2e DIR32 _g_exe_00cc28e4
// RELOC: 0x34 DIR32 _g_exe_00cc28e8
extern "C" void FUN_00be1210() {
    u32 r = FUN_006ddc30();
    g_exe_00cc28d4 = (u32)&g_exe_00bf9014;
    g_exe_00cc28d8 = (u32)&g_exe_00bf902c;
    g_exe_00cc28dc = (u32)FUN_006ddc00;
    g_exe_00cc28e0 = (u32)FUN_006ddc20;
    g_exe_00cc28e4 = r;
    g_exe_00cc28e8 = 0x70;
}

// FUNCTION: SpinTires.exe 0x00be1280 _FUN_00be1280 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc291c
// RELOC: 0xb DIR32 _g_exe_00bf90ec
// RELOC: 0x11 DIR32 _g_exe_00cc2920
// RELOC: 0x15 DIR32 _g_exe_00bf9104
// RELOC: 0x1b DIR32 _g_exe_00cc2924
// RELOC: 0x1f DIR32 _g_exe_006ddf30
// RELOC: 0x25 DIR32 _g_exe_00cc2928
// RELOC: 0x29 DIR32 _g_exe_006ddf10
// RELOC: 0x2e DIR32 _g_exe_00cc292c
// RELOC: 0x34 DIR32 _g_exe_00cc2930
extern "C" void FUN_00be1280() {
    u32 r = FUN_006ddf50();
    g_exe_00cc291c = (u32)&g_exe_00bf90ec;
    g_exe_00cc2920 = (u32)&g_exe_00bf9104;
    g_exe_00cc2924 = (u32)FUN_006ddf30;
    g_exe_00cc2928 = (u32)FUN_006ddf10;
    g_exe_00cc292c = r;
    g_exe_00cc2930 = 0x24;
}

// FUNCTION: SpinTires.exe 0x00be13e0 _FUN_00be13e0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc29f4
// RELOC: 0xb DIR32 _g_exe_00bf97b0
// RELOC: 0x11 DIR32 _g_exe_00cc29f8
// RELOC: 0x15 DIR32 _g_exe_00bf97c8
// RELOC: 0x1b DIR32 _g_exe_00cc29fc
// RELOC: 0x1f DIR32 _g_exe_006de130
// RELOC: 0x25 DIR32 _g_exe_00cc2a00
// RELOC: 0x29 DIR32 _g_exe_006de150
// RELOC: 0x2e DIR32 _g_exe_00cc2a04
// RELOC: 0x34 DIR32 _g_exe_00cc2a08
extern "C" void FUN_00be13e0() {
    u32 r = FUN_006de160();
    g_exe_00cc29f4 = (u32)&g_exe_00bf97b0;
    g_exe_00cc29f8 = (u32)&g_exe_00bf97c8;
    g_exe_00cc29fc = (u32)FUN_006de130;
    g_exe_00cc2a00 = (u32)FUN_006de150;
    g_exe_00cc2a04 = r;
    g_exe_00cc2a08 = 0xf0;
}

// FUNCTION: SpinTires.exe 0x00be1480 _FUN_00be1480 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2a6c
// RELOC: 0xb DIR32 _g_exe_00bf982c
// RELOC: 0x11 DIR32 _g_exe_00cc2a70
// RELOC: 0x15 DIR32 _g_exe_00bf985c
// RELOC: 0x1b DIR32 _g_exe_00cc2a74
// RELOC: 0x1f DIR32 _g_exe_006de1b0
// RELOC: 0x25 DIR32 _g_exe_00cc2a78
// RELOC: 0x29 DIR32 _g_exe_006de1d0
// RELOC: 0x2e DIR32 _g_exe_00cc2a7c
// RELOC: 0x34 DIR32 _g_exe_00cc2a80
extern "C" void FUN_00be1480() {
    u32 r = FUN_006de1e0();
    g_exe_00cc2a6c = (u32)&g_exe_00bf982c;
    g_exe_00cc2a70 = (u32)&g_exe_00bf985c;
    g_exe_00cc2a74 = (u32)FUN_006de1b0;
    g_exe_00cc2a78 = (u32)FUN_006de1d0;
    g_exe_00cc2a7c = r;
    g_exe_00cc2a80 = 0x68;
}

// FUNCTION: SpinTires.exe 0x00be14f0 _FUN_00be14f0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2ab4
// RELOC: 0xb DIR32 _g_exe_00bf9890
// RELOC: 0x11 DIR32 _g_exe_00cc2ab8
// RELOC: 0x15 DIR32 _g_exe_00bf98c0
// RELOC: 0x1b DIR32 _g_exe_00cc2abc
// RELOC: 0x1f DIR32 _g_exe_006de210
// RELOC: 0x25 DIR32 _g_exe_00cc2ac0
// RELOC: 0x29 DIR32 _g_exe_006de230
// RELOC: 0x2e DIR32 _g_exe_00cc2ac4
// RELOC: 0x34 DIR32 _g_exe_00cc2ac8
extern "C" void FUN_00be14f0() {
    u32 r = FUN_006de240();
    g_exe_00cc2ab4 = (u32)&g_exe_00bf9890;
    g_exe_00cc2ab8 = (u32)&g_exe_00bf98c0;
    g_exe_00cc2abc = (u32)FUN_006de210;
    g_exe_00cc2ac0 = (u32)FUN_006de230;
    g_exe_00cc2ac4 = r;
    g_exe_00cc2ac8 = 0x2c;
}

// FUNCTION: SpinTires.exe 0x00be1570 _FUN_00be1570 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2afc
// RELOC: 0xb DIR32 _g_exe_00bf98f4
// RELOC: 0x11 DIR32 _g_exe_00cc2b00
// RELOC: 0x15 DIR32 _g_exe_00bf9910
// RELOC: 0x1b DIR32 _g_exe_00cc2b04
// RELOC: 0x1f DIR32 _g_exe_006de270
// RELOC: 0x25 DIR32 _g_exe_00cc2b08
// RELOC: 0x29 DIR32 _g_exe_006de290
// RELOC: 0x2e DIR32 _g_exe_00cc2b0c
// RELOC: 0x34 DIR32 _g_exe_00cc2b10
extern "C" void FUN_00be1570() {
    u32 r = FUN_006de2a0();
    g_exe_00cc2afc = (u32)&g_exe_00bf98f4;
    g_exe_00cc2b00 = (u32)&g_exe_00bf9910;
    g_exe_00cc2b04 = (u32)FUN_006de270;
    g_exe_00cc2b08 = (u32)FUN_006de290;
    g_exe_00cc2b0c = r;
    g_exe_00cc2b10 = 0x110;
}

// FUNCTION: SpinTires.exe 0x00be15f0 _FUN_00be15f0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2b44
// RELOC: 0xb DIR32 _g_exe_00bf9db0
// RELOC: 0x11 DIR32 _g_exe_00cc2b48
// RELOC: 0x15 DIR32 _g_exe_00bf9dd8
// RELOC: 0x1b DIR32 _g_exe_00cc2b4c
// RELOC: 0x1f DIR32 _g_exe_006de5d0
// RELOC: 0x25 DIR32 _g_exe_00cc2b50
// RELOC: 0x29 DIR32 _g_exe_006de3f0
// RELOC: 0x2e DIR32 _g_exe_00cc2b54
// RELOC: 0x34 DIR32 _g_exe_00cc2b58
extern "C" void FUN_00be15f0() {
    u32 r = FUN_006de620();
    g_exe_00cc2b44 = (u32)&g_exe_00bf9db0;
    g_exe_00cc2b48 = (u32)&g_exe_00bf9dd8;
    g_exe_00cc2b4c = (u32)FUN_006de5d0;
    g_exe_00cc2b50 = (u32)FUN_006de3f0;
    g_exe_00cc2b54 = r;
    g_exe_00cc2b58 = 0xa0;
}

// FUNCTION: SpinTires.exe 0x00be1660 _FUN_00be1660 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2b8c
// RELOC: 0xb DIR32 _g_exe_00bf9e00
// RELOC: 0x11 DIR32 _g_exe_00cc2b90
// RELOC: 0x15 DIR32 _g_exe_00bf9e10
// RELOC: 0x1b DIR32 _g_exe_00cc2b94
// RELOC: 0x1f DIR32 _g_exe_006de4c0
// RELOC: 0x25 DIR32 _g_exe_00cc2b98
// RELOC: 0x29 DIR32 _g_exe_006de410
// RELOC: 0x2e DIR32 _g_exe_00cc2b9c
// RELOC: 0x34 DIR32 _g_exe_00cc2ba0
extern "C" void FUN_00be1660() {
    u32 r = FUN_006de4f0();
    g_exe_00cc2b8c = (u32)&g_exe_00bf9e00;
    g_exe_00cc2b90 = (u32)&g_exe_00bf9e10;
    g_exe_00cc2b94 = (u32)FUN_006de4c0;
    g_exe_00cc2b98 = (u32)FUN_006de410;
    g_exe_00cc2b9c = r;
    g_exe_00cc2ba0 = 0x40;
}

// FUNCTION: SpinTires.exe 0x00be1760 _FUN_00be1760 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2c34
// RELOC: 0xb DIR32 _g_exe_00bf9ee0
// RELOC: 0x11 DIR32 _g_exe_00cc2c38
// RELOC: 0x15 DIR32 _g_exe_00bf9f04
// RELOC: 0x1b DIR32 _g_exe_00cc2c3c
// RELOC: 0x1f DIR32 _g_exe_006de630
// RELOC: 0x25 DIR32 _g_exe_00cc2c40
// RELOC: 0x29 DIR32 _g_exe_006de450
// RELOC: 0x2e DIR32 _g_exe_00cc2c44
// RELOC: 0x34 DIR32 _g_exe_00cc2c48
extern "C" void FUN_00be1760() {
    u32 r = FUN_006de680();
    g_exe_00cc2c34 = (u32)&g_exe_00bf9ee0;
    g_exe_00cc2c38 = (u32)&g_exe_00bf9f04;
    g_exe_00cc2c3c = (u32)FUN_006de630;
    g_exe_00cc2c40 = (u32)FUN_006de450;
    g_exe_00cc2c44 = r;
    g_exe_00cc2c48 = 0x90;
}

// FUNCTION: SpinTires.exe 0x00be17d0 _FUN_00be17d0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2c7c
// RELOC: 0xb DIR32 _g_exe_00bf9f28
// RELOC: 0x11 DIR32 _g_exe_00cc2c80
// RELOC: 0x15 DIR32 _g_exe_00bf9f4c
// RELOC: 0x1b DIR32 _g_exe_00cc2c84
// RELOC: 0x1f DIR32 _g_exe_006de500
// RELOC: 0x25 DIR32 _g_exe_00cc2c88
// RELOC: 0x29 DIR32 _g_exe_006de470
// RELOC: 0x2e DIR32 _g_exe_00cc2c8c
// RELOC: 0x34 DIR32 _g_exe_00cc2c90
extern "C" void FUN_00be17d0() {
    u32 r = FUN_006de520();
    g_exe_00cc2c7c = (u32)&g_exe_00bf9f28;
    g_exe_00cc2c80 = (u32)&g_exe_00bf9f4c;
    g_exe_00cc2c84 = (u32)FUN_006de500;
    g_exe_00cc2c88 = (u32)FUN_006de470;
    g_exe_00cc2c8c = r;
    g_exe_00cc2c90 = 0x30;
}

// FUNCTION: SpinTires.exe 0x00be1840 _FUN_00be1840 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2cc4
// RELOC: 0xb DIR32 _g_exe_00bf9f74
// RELOC: 0x11 DIR32 _g_exe_00cc2cc8
// RELOC: 0x15 DIR32 _g_exe_00bf9f98
// RELOC: 0x1b DIR32 _g_exe_00cc2ccc
// RELOC: 0x1f DIR32 _g_exe_006de550
// RELOC: 0x25 DIR32 _g_exe_00cc2cd0
// RELOC: 0x29 DIR32 _g_exe_006de490
// RELOC: 0x2e DIR32 _g_exe_00cc2cd4
// RELOC: 0x34 DIR32 _g_exe_00cc2cd8
extern "C" void FUN_00be1840() {
    u32 r = FUN_006de570();
    g_exe_00cc2cc4 = (u32)&g_exe_00bf9f74;
    g_exe_00cc2cc8 = (u32)&g_exe_00bf9f98;
    g_exe_00cc2ccc = (u32)FUN_006de550;
    g_exe_00cc2cd0 = (u32)FUN_006de490;
    g_exe_00cc2cd4 = r;
    g_exe_00cc2cd8 = 0x40;
}

// FUNCTION: SpinTires.exe 0x00be18e0 _FUN_00be18e0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2d3c
// RELOC: 0xb DIR32 _g_exe_00bfa1f0
// RELOC: 0x11 DIR32 _g_exe_00cc2d40
// RELOC: 0x15 DIR32 _g_exe_00bfa204
// RELOC: 0x1b DIR32 _g_exe_00cc2d44
// RELOC: 0x1f DIR32 _g_exe_006ded30
// RELOC: 0x25 DIR32 _g_exe_00cc2d48
// RELOC: 0x29 DIR32 _g_exe_006debd0
// RELOC: 0x2e DIR32 _g_exe_00cc2d4c
// RELOC: 0x34 DIR32 _g_exe_00cc2d50
extern "C" void FUN_00be18e0() {
    u32 r = FUN_006ded70();
    g_exe_00cc2d3c = (u32)&g_exe_00bfa1f0;
    g_exe_00cc2d40 = (u32)&g_exe_00bfa204;
    g_exe_00cc2d44 = (u32)FUN_006ded30;
    g_exe_00cc2d48 = (u32)FUN_006debd0;
    g_exe_00cc2d4c = r;
    g_exe_00cc2d50 = 0x60;
}

// FUNCTION: SpinTires.exe 0x00be19c0 _FUN_00be19c0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2db4
// RELOC: 0xb DIR32 _g_exe_00bfa254
// RELOC: 0x11 DIR32 _g_exe_00cc2db8
// RELOC: 0x15 DIR32 _g_exe_00bfa264
// RELOC: 0x1b DIR32 _g_exe_00cc2dbc
// RELOC: 0x1f DIR32 _g_exe_006dec10
// RELOC: 0x25 DIR32 _g_exe_00cc2dc0
// RELOC: 0x29 DIR32 _g_exe_006dec30
// RELOC: 0x2e DIR32 _g_exe_00cc2dc4
// RELOC: 0x34 DIR32 _g_exe_00cc2dc8
extern "C" void FUN_00be19c0() {
    u32 r = FUN_006dec40();
    g_exe_00cc2db4 = (u32)&g_exe_00bfa254;
    g_exe_00cc2db8 = (u32)&g_exe_00bfa264;
    g_exe_00cc2dbc = (u32)FUN_006dec10;
    g_exe_00cc2dc0 = (u32)FUN_006dec30;
    g_exe_00cc2dc4 = r;
    g_exe_00cc2dc8 = 0x60;
}

// FUNCTION: SpinTires.exe 0x00be1a30 _FUN_00be1a30 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2dfc
// RELOC: 0xb DIR32 _g_exe_00bfa274
// RELOC: 0x11 DIR32 _g_exe_00cc2e00
// RELOC: 0x15 DIR32 _g_exe_00bfa298
// RELOC: 0x1b DIR32 _g_exe_00cc2e04
// RELOC: 0x1f DIR32 _g_exe_006dec70
// RELOC: 0x25 DIR32 _g_exe_00cc2e08
// RELOC: 0x29 DIR32 _g_exe_006dec90
// RELOC: 0x2e DIR32 _g_exe_00cc2e0c
// RELOC: 0x34 DIR32 _g_exe_00cc2e10
extern "C" void FUN_00be1a30() {
    u32 r = FUN_006deca0();
    g_exe_00cc2dfc = (u32)&g_exe_00bfa274;
    g_exe_00cc2e00 = (u32)&g_exe_00bfa298;
    g_exe_00cc2e04 = (u32)FUN_006dec70;
    g_exe_00cc2e08 = (u32)FUN_006dec90;
    g_exe_00cc2e0c = r;
    g_exe_00cc2e10 = 0x50;
}

// FUNCTION: SpinTires.exe 0x00be1aa0 _FUN_00be1aa0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2e44
// RELOC: 0xb DIR32 _g_exe_00bfa2c0
// RELOC: 0x11 DIR32 _g_exe_00cc2e48
// RELOC: 0x15 DIR32 _g_exe_00bfa2d4
// RELOC: 0x1b DIR32 _g_exe_00cc2e4c
// RELOC: 0x1f DIR32 _g_exe_006decd0
// RELOC: 0x25 DIR32 _g_exe_00cc2e50
// RELOC: 0x29 DIR32 _g_exe_006decf0
// RELOC: 0x2e DIR32 _g_exe_00cc2e54
// RELOC: 0x34 DIR32 _g_exe_00cc2e58
extern "C" void FUN_00be1aa0() {
    u32 r = FUN_006ded00();
    g_exe_00cc2e44 = (u32)&g_exe_00bfa2c0;
    g_exe_00cc2e48 = (u32)&g_exe_00bfa2d4;
    g_exe_00cc2e4c = (u32)FUN_006decd0;
    g_exe_00cc2e50 = (u32)FUN_006decf0;
    g_exe_00cc2e54 = r;
    g_exe_00cc2e58 = 0x70;
}

// FUNCTION: SpinTires.exe 0x00be1b60 _FUN_00be1b60 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc2ebc
// RELOC: 0xb DIR32 _g_exe_00bfa408
// RELOC: 0x11 DIR32 _g_exe_00cc2ec0
// RELOC: 0x15 DIR32 _g_exe_00bfa41c
// RELOC: 0x1b DIR32 _g_exe_00cc2ec4
// RELOC: 0x1f DIR32 _g_exe_006df090
// RELOC: 0x25 DIR32 _g_exe_00cc2ec8
// RELOC: 0x29 DIR32 _g_exe_006df070
// RELOC: 0x2e DIR32 _g_exe_00cc2ecc
// RELOC: 0x34 DIR32 _g_exe_00cc2ed0
extern "C" void FUN_00be1b60() {
    u32 r = FUN_006df0b0();
    g_exe_00cc2ebc = (u32)&g_exe_00bfa408;
    g_exe_00cc2ec0 = (u32)&g_exe_00bfa41c;
    g_exe_00cc2ec4 = (u32)FUN_006df090;
    g_exe_00cc2ec8 = (u32)FUN_006df070;
    g_exe_00cc2ecc = r;
    g_exe_00cc2ed0 = 0x44;
}

// FUNCTION: SpinTires.exe 0x00be2450 _FUN_00be2450 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc4ba0
// RELOC: 0xb DIR32 _g_exe_00c034f8
// RELOC: 0x11 DIR32 _g_exe_00cc4ba4
// RELOC: 0x15 DIR32 _g_exe_00c03518
// RELOC: 0x1b DIR32 _g_exe_00cc4ba8
// RELOC: 0x1f DIR32 _g_exe_00764510
// RELOC: 0x25 DIR32 _g_exe_00cc4bac
// RELOC: 0x29 DIR32 _g_exe_007637a0
// RELOC: 0x2e DIR32 _g_exe_00cc4bb0
// RELOC: 0x34 DIR32 _g_exe_00cc4bb4
extern "C" void FUN_00be2450() {
    u32 r = FUN_00764530();
    g_exe_00cc4ba0 = (u32)&g_exe_00c034f8;
    g_exe_00cc4ba4 = (u32)&g_exe_00c03518;
    g_exe_00cc4ba8 = (u32)FUN_00764510;
    g_exe_00cc4bac = (u32)FUN_007637a0;
    g_exe_00cc4bb0 = r;
    g_exe_00cc4bb4 = 0x44;
}

// FUNCTION: SpinTires.exe 0x00be24f0 _FUN_00be24f0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc4c18
// RELOC: 0xb DIR32 _g_exe_00c035a4
// RELOC: 0x11 DIR32 _g_exe_00cc4c1c
// RELOC: 0x15 DIR32 _g_exe_00c035bc
// RELOC: 0x1b DIR32 _g_exe_00cc4c20
// RELOC: 0x1f DIR32 _g_exe_00764550
// RELOC: 0x25 DIR32 _g_exe_00cc4c24
// RELOC: 0x29 DIR32 _g_exe_007637e0
// RELOC: 0x2e DIR32 _g_exe_00cc4c28
// RELOC: 0x34 DIR32 _g_exe_00cc4c2c
extern "C" void FUN_00be24f0() {
    u32 r = FUN_00764570();
    g_exe_00cc4c18 = (u32)&g_exe_00c035a4;
    g_exe_00cc4c1c = (u32)&g_exe_00c035bc;
    g_exe_00cc4c20 = (u32)FUN_00764550;
    g_exe_00cc4c24 = (u32)FUN_007637e0;
    g_exe_00cc4c28 = r;
    g_exe_00cc4c2c = 0x40;
}

// FUNCTION: SpinTires.exe 0x00be2640 _FUN_00be2640 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc4d20
// RELOC: 0xb DIR32 _g_exe_00c03680
// RELOC: 0x11 DIR32 _g_exe_00cc4d24
// RELOC: 0x15 DIR32 _g_exe_00c036a0
// RELOC: 0x1b DIR32 _g_exe_00cc4d28
// RELOC: 0x1f DIR32 _g_exe_007645b0
// RELOC: 0x25 DIR32 _g_exe_00cc4d2c
// RELOC: 0x29 DIR32 _g_exe_00763880
// RELOC: 0x2e DIR32 _g_exe_00cc4d30
// RELOC: 0x34 DIR32 _g_exe_00cc4d34
extern "C" void FUN_00be2640() {
    u32 r = FUN_007645c0();
    g_exe_00cc4d20 = (u32)&g_exe_00c03680;
    g_exe_00cc4d24 = (u32)&g_exe_00c036a0;
    g_exe_00cc4d28 = (u32)FUN_007645b0;
    g_exe_00cc4d2c = (u32)FUN_00763880;
    g_exe_00cc4d30 = r;
    g_exe_00cc4d34 = 0x60;
}

// FUNCTION: SpinTires.exe 0x00be26f0 _FUN_00be26f0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc4d98
// RELOC: 0xb DIR32 _g_exe_00c03704
// RELOC: 0x11 DIR32 _g_exe_00cc4d9c
// RELOC: 0x15 DIR32 _g_exe_00c03720
// RELOC: 0x1b DIR32 _g_exe_00cc4da0
// RELOC: 0x1f DIR32 _g_exe_007645e0
// RELOC: 0x25 DIR32 _g_exe_00cc4da4
// RELOC: 0x29 DIR32 _g_exe_007638c0
// RELOC: 0x2e DIR32 _g_exe_00cc4da8
// RELOC: 0x34 DIR32 _g_exe_00cc4dac
extern "C" void FUN_00be26f0() {
    u32 r = FUN_007645f0();
    g_exe_00cc4d98 = (u32)&g_exe_00c03704;
    g_exe_00cc4d9c = (u32)&g_exe_00c03720;
    g_exe_00cc4da0 = (u32)FUN_007645e0;
    g_exe_00cc4da4 = (u32)FUN_007638c0;
    g_exe_00cc4da8 = r;
    g_exe_00cc4dac = 0xb0;
}

// FUNCTION: SpinTires.exe 0x00be27b0 _FUN_00be27b0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc4e10
// RELOC: 0xb DIR32 _g_exe_00c03778
// RELOC: 0x11 DIR32 _g_exe_00cc4e14
// RELOC: 0x15 DIR32 _g_exe_00c03790
// RELOC: 0x1b DIR32 _g_exe_00cc4e18
// RELOC: 0x1f DIR32 _g_exe_00764610
// RELOC: 0x25 DIR32 _g_exe_00cc4e1c
// RELOC: 0x29 DIR32 _g_exe_00763900
// RELOC: 0x2e DIR32 _g_exe_00cc4e20
// RELOC: 0x34 DIR32 _g_exe_00cc4e24
extern "C" void FUN_00be27b0() {
    u32 r = FUN_00764620();
    g_exe_00cc4e10 = (u32)&g_exe_00c03778;
    g_exe_00cc4e14 = (u32)&g_exe_00c03790;
    g_exe_00cc4e18 = (u32)FUN_00764610;
    g_exe_00cc4e1c = (u32)FUN_00763900;
    g_exe_00cc4e20 = r;
    g_exe_00cc4e24 = 0xd0;
}

// FUNCTION: SpinTires.exe 0x00be2870 _FUN_00be2870 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc4e88
// RELOC: 0xb DIR32 _g_exe_00c037f4
// RELOC: 0x11 DIR32 _g_exe_00cc4e8c
// RELOC: 0x15 DIR32 _g_exe_00c03814
// RELOC: 0x1b DIR32 _g_exe_00cc4e90
// RELOC: 0x1f DIR32 _g_exe_00764640
// RELOC: 0x25 DIR32 _g_exe_00cc4e94
// RELOC: 0x29 DIR32 _g_exe_00763940
// RELOC: 0x2e DIR32 _g_exe_00cc4e98
// RELOC: 0x34 DIR32 _g_exe_00cc4e9c
extern "C" void FUN_00be2870() {
    u32 r = FUN_00764650();
    g_exe_00cc4e88 = (u32)&g_exe_00c037f4;
    g_exe_00cc4e8c = (u32)&g_exe_00c03814;
    g_exe_00cc4e90 = (u32)FUN_00764640;
    g_exe_00cc4e94 = (u32)FUN_00763940;
    g_exe_00cc4e98 = r;
    g_exe_00cc4e9c = 0x100;
}

// FUNCTION: SpinTires.exe 0x00be28e0 _FUN_00be28e0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc4ed0
// RELOC: 0xb DIR32 _g_exe_00c03834
// RELOC: 0x11 DIR32 _g_exe_00cc4ed4
// RELOC: 0x15 DIR32 _g_exe_00c03850
// RELOC: 0x1b DIR32 _g_exe_00cc4ed8
// RELOC: 0x1f DIR32 _g_exe_00764a80
// RELOC: 0x25 DIR32 _g_exe_00cc4edc
// RELOC: 0x29 DIR32 _g_exe_00763960
// RELOC: 0x2e DIR32 _g_exe_00cc4ee0
// RELOC: 0x34 DIR32 _g_exe_00cc4ee4
extern "C" void FUN_00be28e0() {
    u32 r = FUN_00764a90();
    g_exe_00cc4ed0 = (u32)&g_exe_00c03834;
    g_exe_00cc4ed4 = (u32)&g_exe_00c03850;
    g_exe_00cc4ed8 = (u32)FUN_00764a80;
    g_exe_00cc4edc = (u32)FUN_00763960;
    g_exe_00cc4ee0 = r;
    g_exe_00cc4ee4 = 0x40;
}

// FUNCTION: SpinTires.exe 0x00be29a0 _FUN_00be29a0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc4f48
// RELOC: 0xb DIR32 _g_exe_00c03890
// RELOC: 0x11 DIR32 _g_exe_00cc4f4c
// RELOC: 0x15 DIR32 _g_exe_00c038b0
// RELOC: 0x1b DIR32 _g_exe_00cc4f50
// RELOC: 0x1f DIR32 _g_exe_00764660
// RELOC: 0x25 DIR32 _g_exe_00cc4f54
// RELOC: 0x29 DIR32 _g_exe_00763990
// RELOC: 0x2e DIR32 _g_exe_00cc4f58
// RELOC: 0x34 DIR32 _g_exe_00cc4f5c
extern "C" void FUN_00be29a0() {
    u32 r = FUN_00764690();
    g_exe_00cc4f48 = (u32)&g_exe_00c03890;
    g_exe_00cc4f4c = (u32)&g_exe_00c038b0;
    g_exe_00cc4f50 = (u32)FUN_00764660;
    g_exe_00cc4f54 = (u32)FUN_00763990;
    g_exe_00cc4f58 = r;
    g_exe_00cc4f5c = 0xb0;
}

// FUNCTION: SpinTires.exe 0x00be2a50 _FUN_00be2a50 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc4fc0
// RELOC: 0xb DIR32 _g_exe_00c0391c
// RELOC: 0x11 DIR32 _g_exe_00cc4fc4
// RELOC: 0x15 DIR32 _g_exe_00c0393c
// RELOC: 0x1b DIR32 _g_exe_00cc4fc8
// RELOC: 0x1f DIR32 _g_exe_007646b0
// RELOC: 0x25 DIR32 _g_exe_00cc4fcc
// RELOC: 0x29 DIR32 _g_exe_007639d0
// RELOC: 0x2e DIR32 _g_exe_00cc4fd0
// RELOC: 0x34 DIR32 _g_exe_00cc4fd4
extern "C" void FUN_00be2a50() {
    u32 r = FUN_007646c0();
    g_exe_00cc4fc0 = (u32)&g_exe_00c0391c;
    g_exe_00cc4fc4 = (u32)&g_exe_00c0393c;
    g_exe_00cc4fc8 = (u32)FUN_007646b0;
    g_exe_00cc4fcc = (u32)FUN_007639d0;
    g_exe_00cc4fd0 = r;
    g_exe_00cc4fd4 = 0xb0;
}

// FUNCTION: SpinTires.exe 0x00be2b10 _FUN_00be2b10 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5038
// RELOC: 0xb DIR32 _g_exe_00c039a0
// RELOC: 0x11 DIR32 _g_exe_00cc503c
// RELOC: 0x15 DIR32 _g_exe_00c039bc
// RELOC: 0x1b DIR32 _g_exe_00cc5040
// RELOC: 0x1f DIR32 _g_exe_007646e0
// RELOC: 0x25 DIR32 _g_exe_00cc5044
// RELOC: 0x29 DIR32 _g_exe_00763a10
// RELOC: 0x2e DIR32 _g_exe_00cc5048
// RELOC: 0x34 DIR32 _g_exe_00cc504c
extern "C" void FUN_00be2b10() {
    u32 r = FUN_007646f0();
    g_exe_00cc5038 = (u32)&g_exe_00c039a0;
    g_exe_00cc503c = (u32)&g_exe_00c039bc;
    g_exe_00cc5040 = (u32)FUN_007646e0;
    g_exe_00cc5044 = (u32)FUN_00763a10;
    g_exe_00cc5048 = r;
    g_exe_00cc504c = 0xd0;
}

// FUNCTION: SpinTires.exe 0x00be2bc0 _FUN_00be2bc0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc50b0
// RELOC: 0xb DIR32 _g_exe_00c03a24
// RELOC: 0x11 DIR32 _g_exe_00cc50b4
// RELOC: 0x15 DIR32 _g_exe_00c03a44
// RELOC: 0x1b DIR32 _g_exe_00cc50b8
// RELOC: 0x1f DIR32 _g_exe_00764710
// RELOC: 0x25 DIR32 _g_exe_00cc50bc
// RELOC: 0x29 DIR32 _g_exe_00763a50
// RELOC: 0x2e DIR32 _g_exe_00cc50c0
// RELOC: 0x34 DIR32 _g_exe_00cc50c4
extern "C" void FUN_00be2bc0() {
    u32 r = FUN_00764720();
    g_exe_00cc50b0 = (u32)&g_exe_00c03a24;
    g_exe_00cc50b4 = (u32)&g_exe_00c03a44;
    g_exe_00cc50b8 = (u32)FUN_00764710;
    g_exe_00cc50bc = (u32)FUN_00763a50;
    g_exe_00cc50c0 = r;
    g_exe_00cc50c4 = 0xb0;
}

// FUNCTION: SpinTires.exe 0x00be2c80 _FUN_00be2c80 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5128
// RELOC: 0xb DIR32 _g_exe_00c03aa8
// RELOC: 0x11 DIR32 _g_exe_00cc512c
// RELOC: 0x15 DIR32 _g_exe_00c03ac4
// RELOC: 0x1b DIR32 _g_exe_00cc5130
// RELOC: 0x1f DIR32 _g_exe_00764740
// RELOC: 0x25 DIR32 _g_exe_00cc5134
// RELOC: 0x29 DIR32 _g_exe_00763a90
// RELOC: 0x2e DIR32 _g_exe_00cc5138
// RELOC: 0x34 DIR32 _g_exe_00cc513c
extern "C" void FUN_00be2c80() {
    u32 r = FUN_00764770();
    g_exe_00cc5128 = (u32)&g_exe_00c03aa8;
    g_exe_00cc512c = (u32)&g_exe_00c03ac4;
    g_exe_00cc5130 = (u32)FUN_00764740;
    g_exe_00cc5134 = (u32)FUN_00763a90;
    g_exe_00cc5138 = r;
    g_exe_00cc513c = 0x160;
}

// FUNCTION: SpinTires.exe 0x00be2d20 _FUN_00be2d20 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc51a0
// RELOC: 0xb DIR32 _g_exe_00c03b2c
// RELOC: 0x11 DIR32 _g_exe_00cc51a4
// RELOC: 0x15 DIR32 _g_exe_00c03b4c
// RELOC: 0x1b DIR32 _g_exe_00cc51a8
// RELOC: 0x1f DIR32 _g_exe_00764790
// RELOC: 0x25 DIR32 _g_exe_00cc51ac
// RELOC: 0x29 DIR32 _g_exe_00763ad0
// RELOC: 0x2e DIR32 _g_exe_00cc51b0
// RELOC: 0x34 DIR32 _g_exe_00cc51b4
extern "C" void FUN_00be2d20() {
    u32 r = FUN_007647a0();
    g_exe_00cc51a0 = (u32)&g_exe_00c03b2c;
    g_exe_00cc51a4 = (u32)&g_exe_00c03b4c;
    g_exe_00cc51a8 = (u32)FUN_00764790;
    g_exe_00cc51ac = (u32)FUN_00763ad0;
    g_exe_00cc51b0 = r;
    g_exe_00cc51b4 = 0x50;
}

// FUNCTION: SpinTires.exe 0x00be2de0 _FUN_00be2de0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5218
// RELOC: 0xb DIR32 _g_exe_00c03ba8
// RELOC: 0x11 DIR32 _g_exe_00cc521c
// RELOC: 0x15 DIR32 _g_exe_00c03bc0
// RELOC: 0x1b DIR32 _g_exe_00cc5220
// RELOC: 0x1f DIR32 _g_exe_007647c0
// RELOC: 0x25 DIR32 _g_exe_00cc5224
// RELOC: 0x29 DIR32 _g_exe_00763b10
// RELOC: 0x2e DIR32 _g_exe_00cc5228
// RELOC: 0x34 DIR32 _g_exe_00cc522c
extern "C" void FUN_00be2de0() {
    u32 r = FUN_007647d0();
    g_exe_00cc5218 = (u32)&g_exe_00c03ba8;
    g_exe_00cc521c = (u32)&g_exe_00c03bc0;
    g_exe_00cc5220 = (u32)FUN_007647c0;
    g_exe_00cc5224 = (u32)FUN_00763b10;
    g_exe_00cc5228 = r;
    g_exe_00cc522c = 0x160;
}

// FUNCTION: SpinTires.exe 0x00be2e90 _FUN_00be2e90 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5290
// RELOC: 0xb DIR32 _g_exe_00c03c20
// RELOC: 0x11 DIR32 _g_exe_00cc5294
// RELOC: 0x15 DIR32 _g_exe_00c03c3c
// RELOC: 0x1b DIR32 _g_exe_00cc5298
// RELOC: 0x1f DIR32 _g_exe_007647f0
// RELOC: 0x25 DIR32 _g_exe_00cc529c
// RELOC: 0x29 DIR32 _g_exe_00763b50
// RELOC: 0x2e DIR32 _g_exe_00cc52a0
// RELOC: 0x34 DIR32 _g_exe_00cc52a4
extern "C" void FUN_00be2e90() {
    u32 r = FUN_00764800();
    g_exe_00cc5290 = (u32)&g_exe_00c03c20;
    g_exe_00cc5294 = (u32)&g_exe_00c03c3c;
    g_exe_00cc5298 = (u32)FUN_007647f0;
    g_exe_00cc529c = (u32)FUN_00763b50;
    g_exe_00cc52a0 = r;
    g_exe_00cc52a4 = 0x90;
}

// FUNCTION: SpinTires.exe 0x00be2f00 _FUN_00be2f00 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc52d8
// RELOC: 0xb DIR32 _g_exe_00c03c5c
// RELOC: 0x11 DIR32 _g_exe_00cc52dc
// RELOC: 0x15 DIR32 _g_exe_00c03c78
// RELOC: 0x1b DIR32 _g_exe_00cc52e0
// RELOC: 0x1f DIR32 _g_exe_00763b70
// RELOC: 0x25 DIR32 _g_exe_00cc52e4
// RELOC: 0x29 DIR32 _g_exe_00763b90
// RELOC: 0x2e DIR32 _g_exe_00cc52e8
// RELOC: 0x34 DIR32 _g_exe_00cc52ec
extern "C" void FUN_00be2f00() {
    u32 r = FUN_00763ba0();
    g_exe_00cc52d8 = (u32)&g_exe_00c03c5c;
    g_exe_00cc52dc = (u32)&g_exe_00c03c78;
    g_exe_00cc52e0 = (u32)FUN_00763b70;
    g_exe_00cc52e4 = (u32)FUN_00763b90;
    g_exe_00cc52e8 = r;
    g_exe_00cc52ec = 0x28;
}

// FUNCTION: SpinTires.exe 0x00be2fa0 _FUN_00be2fa0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5350
// RELOC: 0xb DIR32 _g_exe_00c03ce4
// RELOC: 0x11 DIR32 _g_exe_00cc5354
// RELOC: 0x15 DIR32 _g_exe_00c03cfc
// RELOC: 0x1b DIR32 _g_exe_00cc5358
// RELOC: 0x1f DIR32 _g_exe_00763bf0
// RELOC: 0x25 DIR32 _g_exe_00cc535c
// RELOC: 0x29 DIR32 _g_exe_00763c10
// RELOC: 0x2e DIR32 _g_exe_00cc5360
// RELOC: 0x34 DIR32 _g_exe_00cc5364
extern "C" void FUN_00be2fa0() {
    u32 r = FUN_00763c20();
    g_exe_00cc5350 = (u32)&g_exe_00c03ce4;
    g_exe_00cc5354 = (u32)&g_exe_00c03cfc;
    g_exe_00cc5358 = (u32)FUN_00763bf0;
    g_exe_00cc535c = (u32)FUN_00763c10;
    g_exe_00cc5360 = r;
    g_exe_00cc5364 = 0x34;
}

// FUNCTION: SpinTires.exe 0x00be3060 _FUN_00be3060 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc53c8
// RELOC: 0xb DIR32 _g_exe_00c03d48
// RELOC: 0x11 DIR32 _g_exe_00cc53cc
// RELOC: 0x15 DIR32 _g_exe_00c03d5c
// RELOC: 0x1b DIR32 _g_exe_00cc53d0
// RELOC: 0x1f DIR32 _g_exe_00764820
// RELOC: 0x25 DIR32 _g_exe_00cc53d4
// RELOC: 0x29 DIR32 _g_exe_00763c70
// RELOC: 0x2e DIR32 _g_exe_00cc53d8
// RELOC: 0x34 DIR32 _g_exe_00cc53dc
extern "C" void FUN_00be3060() {
    u32 r = FUN_00764830();
    g_exe_00cc53c8 = (u32)&g_exe_00c03d48;
    g_exe_00cc53cc = (u32)&g_exe_00c03d5c;
    g_exe_00cc53d0 = (u32)FUN_00764820;
    g_exe_00cc53d4 = (u32)FUN_00763c70;
    g_exe_00cc53d8 = r;
    g_exe_00cc53dc = 0xa0;
}

// FUNCTION: SpinTires.exe 0x00be3120 _FUN_00be3120 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5440
// RELOC: 0xb DIR32 _g_exe_00c03dac
// RELOC: 0x11 DIR32 _g_exe_00cc5444
// RELOC: 0x15 DIR32 _g_exe_00c03dc4
// RELOC: 0x1b DIR32 _g_exe_00cc5448
// RELOC: 0x1f DIR32 _g_exe_00764850
// RELOC: 0x25 DIR32 _g_exe_00cc544c
// RELOC: 0x29 DIR32 _g_exe_00763cb0
// RELOC: 0x2e DIR32 _g_exe_00cc5450
// RELOC: 0x34 DIR32 _g_exe_00cc5454
extern "C" void FUN_00be3120() {
    u32 r = FUN_00764880();
    g_exe_00cc5440 = (u32)&g_exe_00c03dac;
    g_exe_00cc5444 = (u32)&g_exe_00c03dc4;
    g_exe_00cc5448 = (u32)FUN_00764850;
    g_exe_00cc544c = (u32)FUN_00763cb0;
    g_exe_00cc5450 = r;
    g_exe_00cc5454 = 0xc0;
}

// FUNCTION: SpinTires.exe 0x00be31c0 _FUN_00be31c0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc54b8
// RELOC: 0xb DIR32 _g_exe_00c03e30
// RELOC: 0x11 DIR32 _g_exe_00cc54bc
// RELOC: 0x15 DIR32 _g_exe_00c03e48
// RELOC: 0x1b DIR32 _g_exe_00cc54c0
// RELOC: 0x1f DIR32 _g_exe_00763cf0
// RELOC: 0x25 DIR32 _g_exe_00cc54c4
// RELOC: 0x29 DIR32 _g_exe_00763d10
// RELOC: 0x2e DIR32 _g_exe_00cc54c8
// RELOC: 0x34 DIR32 _g_exe_00cc54cc
extern "C" void FUN_00be31c0() {
    u32 r = FUN_00763d20();
    g_exe_00cc54b8 = (u32)&g_exe_00c03e30;
    g_exe_00cc54bc = (u32)&g_exe_00c03e48;
    g_exe_00cc54c0 = (u32)FUN_00763cf0;
    g_exe_00cc54c4 = (u32)FUN_00763d10;
    g_exe_00cc54c8 = r;
    g_exe_00cc54cc = 0x30;
}

// FUNCTION: SpinTires.exe 0x00be3260 _FUN_00be3260 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5530
// RELOC: 0xb DIR32 _g_exe_00c03e7c
// RELOC: 0x11 DIR32 _g_exe_00cc5534
// RELOC: 0x15 DIR32 _g_exe_00c03e98
// RELOC: 0x1b DIR32 _g_exe_00cc5538
// RELOC: 0x1f DIR32 _g_exe_00764aa0
// RELOC: 0x25 DIR32 _g_exe_00cc553c
// RELOC: 0x29 DIR32 _g_exe_00763d60
// RELOC: 0x2e DIR32 _g_exe_00cc5540
// RELOC: 0x34 DIR32 _g_exe_00cc5544
extern "C" void FUN_00be3260() {
    u32 r = FUN_00764af0();
    g_exe_00cc5530 = (u32)&g_exe_00c03e7c;
    g_exe_00cc5534 = (u32)&g_exe_00c03e98;
    g_exe_00cc5538 = (u32)FUN_00764aa0;
    g_exe_00cc553c = (u32)FUN_00763d60;
    g_exe_00cc5540 = r;
    g_exe_00cc5544 = 0x48;
}

// FUNCTION: SpinTires.exe 0x00be32d0 _FUN_00be32d0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5578
// RELOC: 0xb DIR32 _g_exe_00c03eb4
// RELOC: 0x11 DIR32 _g_exe_00cc557c
// RELOC: 0x15 DIR32 _g_exe_00c03ed8
// RELOC: 0x1b DIR32 _g_exe_00cc5580
// RELOC: 0x1f DIR32 _g_exe_007643c0
// RELOC: 0x25 DIR32 _g_exe_00cc5584
// RELOC: 0x29 DIR32 _g_exe_00763d80
// RELOC: 0x2e DIR32 _g_exe_00cc5588
// RELOC: 0x34 DIR32 _g_exe_00cc558c
extern "C" void FUN_00be32d0() {
    u32 r = FUN_007643f0();
    g_exe_00cc5578 = (u32)&g_exe_00c03eb4;
    g_exe_00cc557c = (u32)&g_exe_00c03ed8;
    g_exe_00cc5580 = (u32)FUN_007643c0;
    g_exe_00cc5584 = (u32)FUN_00763d80;
    g_exe_00cc5588 = r;
    g_exe_00cc558c = 0x1c;
}

// FUNCTION: SpinTires.exe 0x00be3340 _FUN_00be3340 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc55c0
// RELOC: 0xb DIR32 _g_exe_00c03efc
// RELOC: 0x11 DIR32 _g_exe_00cc55c4
// RELOC: 0x15 DIR32 _g_exe_00c03f18
// RELOC: 0x1b DIR32 _g_exe_00cc55c8
// RELOC: 0x1f DIR32 _g_exe_00763da0
// RELOC: 0x25 DIR32 _g_exe_00cc55cc
// RELOC: 0x29 DIR32 _g_exe_00763dc0
// RELOC: 0x2e DIR32 _g_exe_00cc55d0
// RELOC: 0x34 DIR32 _g_exe_00cc55d4
extern "C" void FUN_00be3340() {
    u32 r = FUN_00763dd0();
    g_exe_00cc55c0 = (u32)&g_exe_00c03efc;
    g_exe_00cc55c4 = (u32)&g_exe_00c03f18;
    g_exe_00cc55c8 = (u32)FUN_00763da0;
    g_exe_00cc55cc = (u32)FUN_00763dc0;
    g_exe_00cc55d0 = r;
    g_exe_00cc55d4 = 0x58;
}

// FUNCTION: SpinTires.exe 0x00be3410 _FUN_00be3410 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5668
// RELOC: 0xb DIR32 _g_exe_00c03fd4
// RELOC: 0x11 DIR32 _g_exe_00cc566c
// RELOC: 0x15 DIR32 _g_exe_00c03ff0
// RELOC: 0x1b DIR32 _g_exe_00cc5670
// RELOC: 0x1f DIR32 _g_exe_00763e50
// RELOC: 0x25 DIR32 _g_exe_00cc5674
// RELOC: 0x29 DIR32 _g_exe_00763e70
// RELOC: 0x2e DIR32 _g_exe_00cc5678
// RELOC: 0x34 DIR32 _g_exe_00cc567c
extern "C" void FUN_00be3410() {
    u32 r = FUN_00763e80();
    g_exe_00cc5668 = (u32)&g_exe_00c03fd4;
    g_exe_00cc566c = (u32)&g_exe_00c03ff0;
    g_exe_00cc5670 = (u32)FUN_00763e50;
    g_exe_00cc5674 = (u32)FUN_00763e70;
    g_exe_00cc5678 = r;
    g_exe_00cc567c = 0x20;
}

// FUNCTION: SpinTires.exe 0x00be34a0 _FUN_00be34a0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc56b0
// RELOC: 0xb DIR32 _g_exe_00c04030
// RELOC: 0x11 DIR32 _g_exe_00cc56b4
// RELOC: 0x15 DIR32 _g_exe_00c0404c
// RELOC: 0x1b DIR32 _g_exe_00cc56b8
// RELOC: 0x1f DIR32 _g_exe_00764420
// RELOC: 0x25 DIR32 _g_exe_00cc56bc
// RELOC: 0x29 DIR32 _g_exe_00763eb0
// RELOC: 0x2e DIR32 _g_exe_00cc56c0
// RELOC: 0x34 DIR32 _g_exe_00cc56c4
extern "C" void FUN_00be34a0() {
    u32 r = FUN_00764430();
    g_exe_00cc56b0 = (u32)&g_exe_00c04030;
    g_exe_00cc56b4 = (u32)&g_exe_00c0404c;
    g_exe_00cc56b8 = (u32)FUN_00764420;
    g_exe_00cc56bc = (u32)FUN_00763eb0;
    g_exe_00cc56c0 = r;
    g_exe_00cc56c4 = 0x28;
}

// FUNCTION: SpinTires.exe 0x00be3510 _FUN_00be3510 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc56f8
// RELOC: 0xb DIR32 _g_exe_00c04068
// RELOC: 0x11 DIR32 _g_exe_00cc56fc
// RELOC: 0x15 DIR32 _g_exe_00c04084
// RELOC: 0x1b DIR32 _g_exe_00cc5700
// RELOC: 0x1f DIR32 _g_exe_00764440
// RELOC: 0x25 DIR32 _g_exe_00cc5704
// RELOC: 0x29 DIR32 _g_exe_00763ed0
// RELOC: 0x2e DIR32 _g_exe_00cc5708
// RELOC: 0x34 DIR32 _g_exe_00cc570c
extern "C" void FUN_00be3510() {
    u32 r = FUN_00764450();
    g_exe_00cc56f8 = (u32)&g_exe_00c04068;
    g_exe_00cc56fc = (u32)&g_exe_00c04084;
    g_exe_00cc5700 = (u32)FUN_00764440;
    g_exe_00cc5704 = (u32)FUN_00763ed0;
    g_exe_00cc5708 = r;
    g_exe_00cc570c = 0x24;
}

// FUNCTION: SpinTires.exe 0x00be3580 _FUN_00be3580 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5740
// RELOC: 0xb DIR32 _g_exe_00c040a0
// RELOC: 0x11 DIR32 _g_exe_00cc5744
// RELOC: 0x15 DIR32 _g_exe_00c040c0
// RELOC: 0x1b DIR32 _g_exe_00cc5748
// RELOC: 0x1f DIR32 _g_exe_00764460
// RELOC: 0x25 DIR32 _g_exe_00cc574c
// RELOC: 0x29 DIR32 _g_exe_00763ef0
// RELOC: 0x2e DIR32 _g_exe_00cc5750
// RELOC: 0x34 DIR32 _g_exe_00cc5754
extern "C" void FUN_00be3580() {
    u32 r = FUN_00764470();
    g_exe_00cc5740 = (u32)&g_exe_00c040a0;
    g_exe_00cc5744 = (u32)&g_exe_00c040c0;
    g_exe_00cc5748 = (u32)FUN_00764460;
    g_exe_00cc574c = (u32)FUN_00763ef0;
    g_exe_00cc5750 = r;
    g_exe_00cc5754 = 0x1c;
}

// FUNCTION: SpinTires.exe 0x00be35f0 _FUN_00be35f0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5788
// RELOC: 0xb DIR32 _g_exe_00c040e0
// RELOC: 0x11 DIR32 _g_exe_00cc578c
// RELOC: 0x15 DIR32 _g_exe_00c040fc
// RELOC: 0x1b DIR32 _g_exe_00cc5790
// RELOC: 0x1f DIR32 _g_exe_00764480
// RELOC: 0x25 DIR32 _g_exe_00cc5794
// RELOC: 0x29 DIR32 _g_exe_00763f10
// RELOC: 0x2e DIR32 _g_exe_00cc5798
// RELOC: 0x34 DIR32 _g_exe_00cc579c
extern "C" void FUN_00be35f0() {
    u32 r = FUN_00764490();
    g_exe_00cc5788 = (u32)&g_exe_00c040e0;
    g_exe_00cc578c = (u32)&g_exe_00c040fc;
    g_exe_00cc5790 = (u32)FUN_00764480;
    g_exe_00cc5794 = (u32)FUN_00763f10;
    g_exe_00cc5798 = r;
    g_exe_00cc579c = 0x20;
}

// FUNCTION: SpinTires.exe 0x00be3720 _FUN_00be3720 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5860
// RELOC: 0xb DIR32 _g_exe_00c0418c
// RELOC: 0x11 DIR32 _g_exe_00cc5864
// RELOC: 0x15 DIR32 _g_exe_00c041a4
// RELOC: 0x1b DIR32 _g_exe_00cc5868
// RELOC: 0x1f DIR32 _g_exe_007648a0
// RELOC: 0x25 DIR32 _g_exe_00cc586c
// RELOC: 0x29 DIR32 _g_exe_00763f70
// RELOC: 0x2e DIR32 _g_exe_00cc5870
// RELOC: 0x34 DIR32 _g_exe_00cc5874
extern "C" void FUN_00be3720() {
    u32 r = FUN_007648b0();
    g_exe_00cc5860 = (u32)&g_exe_00c0418c;
    g_exe_00cc5864 = (u32)&g_exe_00c041a4;
    g_exe_00cc5868 = (u32)FUN_007648a0;
    g_exe_00cc586c = (u32)FUN_00763f70;
    g_exe_00cc5870 = r;
    g_exe_00cc5874 = 0x80;
}

// FUNCTION: SpinTires.exe 0x00be3830 _FUN_00be3830 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5908
// RELOC: 0xb DIR32 _g_exe_00c04280
// RELOC: 0x11 DIR32 _g_exe_00cc590c
// RELOC: 0x15 DIR32 _g_exe_00c04298
// RELOC: 0x1b DIR32 _g_exe_00cc5910
// RELOC: 0x1f DIR32 _g_exe_00764b30
// RELOC: 0x25 DIR32 _g_exe_00cc5914
// RELOC: 0x29 DIR32 _g_exe_00763fc0
// RELOC: 0x2e DIR32 _g_exe_00cc5918
// RELOC: 0x34 DIR32 _g_exe_00cc591c
extern "C" void FUN_00be3830() {
    u32 r = FUN_00764b70();
    g_exe_00cc5908 = (u32)&g_exe_00c04280;
    g_exe_00cc590c = (u32)&g_exe_00c04298;
    g_exe_00cc5910 = (u32)FUN_00764b30;
    g_exe_00cc5914 = (u32)FUN_00763fc0;
    g_exe_00cc5918 = r;
    g_exe_00cc591c = 0x38;
}

// FUNCTION: SpinTires.exe 0x00be3970 _FUN_00be3970 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5a10
// RELOC: 0xb DIR32 _g_exe_00c0439c
// RELOC: 0x11 DIR32 _g_exe_00cc5a14
// RELOC: 0x15 DIR32 _g_exe_00c043a8
// RELOC: 0x1b DIR32 _g_exe_00cc5a18
// RELOC: 0x1f DIR32 _g_exe_007644b0
// RELOC: 0x25 DIR32 _g_exe_00cc5a1c
// RELOC: 0x29 DIR32 _g_exe_00764040
// RELOC: 0x2e DIR32 _g_exe_00cc5a20
// RELOC: 0x34 DIR32 _g_exe_00cc5a24
extern "C" void FUN_00be3970() {
    u32 r = FUN_007644d0();
    g_exe_00cc5a10 = (u32)&g_exe_00c0439c;
    g_exe_00cc5a14 = (u32)&g_exe_00c043a8;
    g_exe_00cc5a18 = (u32)FUN_007644b0;
    g_exe_00cc5a1c = (u32)FUN_00764040;
    g_exe_00cc5a20 = r;
    g_exe_00cc5a24 = 0x220;
}

// FUNCTION: SpinTires.exe 0x00be39e0 _FUN_00be39e0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5a58
// RELOC: 0xb DIR32 _g_exe_00c043b4
// RELOC: 0x11 DIR32 _g_exe_00cc5a5c
// RELOC: 0x15 DIR32 _g_exe_00c043c4
// RELOC: 0x1b DIR32 _g_exe_00cc5a60
// RELOC: 0x1f DIR32 _g_exe_00764060
// RELOC: 0x25 DIR32 _g_exe_00cc5a64
// RELOC: 0x29 DIR32 _g_exe_00764080
// RELOC: 0x2e DIR32 _g_exe_00cc5a68
// RELOC: 0x34 DIR32 _g_exe_00cc5a6c
extern "C" void FUN_00be39e0() {
    u32 r = FUN_00764090();
    g_exe_00cc5a58 = (u32)&g_exe_00c043b4;
    g_exe_00cc5a5c = (u32)&g_exe_00c043c4;
    g_exe_00cc5a60 = (u32)FUN_00764060;
    g_exe_00cc5a64 = (u32)FUN_00764080;
    g_exe_00cc5a68 = r;
    g_exe_00cc5a6c = 0x220;
}

// FUNCTION: SpinTires.exe 0x00be3a50 _FUN_00be3a50 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5aa0
// RELOC: 0xb DIR32 _g_exe_00c043d4
// RELOC: 0x11 DIR32 _g_exe_00cc5aa4
// RELOC: 0x15 DIR32 _g_exe_00c043e8
// RELOC: 0x1b DIR32 _g_exe_00cc5aa8
// RELOC: 0x1f DIR32 _g_exe_007648c0
// RELOC: 0x25 DIR32 _g_exe_00cc5aac
// RELOC: 0x29 DIR32 _g_exe_007640c0
// RELOC: 0x2e DIR32 _g_exe_00cc5ab0
// RELOC: 0x34 DIR32 _g_exe_00cc5ab4
extern "C" void FUN_00be3a50() {
    u32 r = FUN_007648f0();
    g_exe_00cc5aa0 = (u32)&g_exe_00c043d4;
    g_exe_00cc5aa4 = (u32)&g_exe_00c043e8;
    g_exe_00cc5aa8 = (u32)FUN_007648c0;
    g_exe_00cc5aac = (u32)FUN_007640c0;
    g_exe_00cc5ab0 = r;
    g_exe_00cc5ab4 = 0x120;
}

// FUNCTION: SpinTires.exe 0x00be3ac0 _FUN_00be3ac0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5ae8
// RELOC: 0xb DIR32 _g_exe_00c043fc
// RELOC: 0x11 DIR32 _g_exe_00cc5aec
// RELOC: 0x15 DIR32 _g_exe_00c0440c
// RELOC: 0x1b DIR32 _g_exe_00cc5af0
// RELOC: 0x1f DIR32 _g_exe_00764900
// RELOC: 0x25 DIR32 _g_exe_00cc5af4
// RELOC: 0x29 DIR32 _g_exe_007640e0
// RELOC: 0x2e DIR32 _g_exe_00cc5af8
// RELOC: 0x34 DIR32 _g_exe_00cc5afc
extern "C" void FUN_00be3ac0() {
    u32 r = FUN_00764930();
    g_exe_00cc5ae8 = (u32)&g_exe_00c043fc;
    g_exe_00cc5aec = (u32)&g_exe_00c0440c;
    g_exe_00cc5af0 = (u32)FUN_00764900;
    g_exe_00cc5af4 = (u32)FUN_007640e0;
    g_exe_00cc5af8 = r;
    g_exe_00cc5afc = 0x120;
}

// FUNCTION: SpinTires.exe 0x00be3b30 _FUN_00be3b30 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5b30
// RELOC: 0xb DIR32 _g_exe_00c0441c
// RELOC: 0x11 DIR32 _g_exe_00cc5b34
// RELOC: 0x15 DIR32 _g_exe_00c04430
// RELOC: 0x1b DIR32 _g_exe_00cc5b38
// RELOC: 0x1f DIR32 _g_exe_00764940
// RELOC: 0x25 DIR32 _g_exe_00cc5b3c
// RELOC: 0x29 DIR32 _g_exe_00764100
// RELOC: 0x2e DIR32 _g_exe_00cc5b40
// RELOC: 0x34 DIR32 _g_exe_00cc5b44
extern "C" void FUN_00be3b30() {
    u32 r = FUN_00764970();
    g_exe_00cc5b30 = (u32)&g_exe_00c0441c;
    g_exe_00cc5b34 = (u32)&g_exe_00c04430;
    g_exe_00cc5b38 = (u32)FUN_00764940;
    g_exe_00cc5b3c = (u32)FUN_00764100;
    g_exe_00cc5b40 = r;
    g_exe_00cc5b44 = 0x120;
}

// FUNCTION: SpinTires.exe 0x00be3ba0 _FUN_00be3ba0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5b78
// RELOC: 0xb DIR32 _g_exe_00c04444
// RELOC: 0x11 DIR32 _g_exe_00cc5b7c
// RELOC: 0x15 DIR32 _g_exe_00c04458
// RELOC: 0x1b DIR32 _g_exe_00cc5b80
// RELOC: 0x1f DIR32 _g_exe_00764980
// RELOC: 0x25 DIR32 _g_exe_00cc5b84
// RELOC: 0x29 DIR32 _g_exe_00764120
// RELOC: 0x2e DIR32 _g_exe_00cc5b88
// RELOC: 0x34 DIR32 _g_exe_00cc5b8c
extern "C" void FUN_00be3ba0() {
    u32 r = FUN_007649b0();
    g_exe_00cc5b78 = (u32)&g_exe_00c04444;
    g_exe_00cc5b7c = (u32)&g_exe_00c04458;
    g_exe_00cc5b80 = (u32)FUN_00764980;
    g_exe_00cc5b84 = (u32)FUN_00764120;
    g_exe_00cc5b88 = r;
    g_exe_00cc5b8c = 0x120;
}

// FUNCTION: SpinTires.exe 0x00be3c10 _FUN_00be3c10 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5bc0
// RELOC: 0xb DIR32 _g_exe_00c04470
// RELOC: 0x11 DIR32 _g_exe_00cc5bc4
// RELOC: 0x15 DIR32 _g_exe_00c04488
// RELOC: 0x1b DIR32 _g_exe_00cc5bc8
// RELOC: 0x1f DIR32 _g_exe_007649c0
// RELOC: 0x25 DIR32 _g_exe_00cc5bcc
// RELOC: 0x29 DIR32 _g_exe_00764140
// RELOC: 0x2e DIR32 _g_exe_00cc5bd0
// RELOC: 0x34 DIR32 _g_exe_00cc5bd4
extern "C" void FUN_00be3c10() {
    u32 r = FUN_007649f0();
    g_exe_00cc5bc0 = (u32)&g_exe_00c04470;
    g_exe_00cc5bc4 = (u32)&g_exe_00c04488;
    g_exe_00cc5bc8 = (u32)FUN_007649c0;
    g_exe_00cc5bcc = (u32)FUN_00764140;
    g_exe_00cc5bd0 = r;
    g_exe_00cc5bd4 = 0x120;
}

// FUNCTION: SpinTires.exe 0x00be3c80 _FUN_00be3c80 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5c08
// RELOC: 0xb DIR32 _g_exe_00c044a4
// RELOC: 0x11 DIR32 _g_exe_00cc5c0c
// RELOC: 0x15 DIR32 _g_exe_00c044b8
// RELOC: 0x1b DIR32 _g_exe_00cc5c10
// RELOC: 0x1f DIR32 _g_exe_00764a00
// RELOC: 0x25 DIR32 _g_exe_00cc5c14
// RELOC: 0x29 DIR32 _g_exe_00764160
// RELOC: 0x2e DIR32 _g_exe_00cc5c18
// RELOC: 0x34 DIR32 _g_exe_00cc5c1c
extern "C" void FUN_00be3c80() {
    u32 r = FUN_00764a30();
    g_exe_00cc5c08 = (u32)&g_exe_00c044a4;
    g_exe_00cc5c0c = (u32)&g_exe_00c044b8;
    g_exe_00cc5c10 = (u32)FUN_00764a00;
    g_exe_00cc5c14 = (u32)FUN_00764160;
    g_exe_00cc5c18 = r;
    g_exe_00cc5c1c = 0x120;
}

// FUNCTION: SpinTires.exe 0x00be3cf0 _FUN_00be3cf0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5c50
// RELOC: 0xb DIR32 _g_exe_00c044cc
// RELOC: 0x11 DIR32 _g_exe_00cc5c54
// RELOC: 0x15 DIR32 _g_exe_00c044dc
// RELOC: 0x1b DIR32 _g_exe_00cc5c58
// RELOC: 0x1f DIR32 _g_exe_00764a40
// RELOC: 0x25 DIR32 _g_exe_00cc5c5c
// RELOC: 0x29 DIR32 _g_exe_00764180
// RELOC: 0x2e DIR32 _g_exe_00cc5c60
// RELOC: 0x34 DIR32 _g_exe_00cc5c64
extern "C" void FUN_00be3cf0() {
    u32 r = FUN_00764a70();
    g_exe_00cc5c50 = (u32)&g_exe_00c044cc;
    g_exe_00cc5c54 = (u32)&g_exe_00c044dc;
    g_exe_00cc5c58 = (u32)FUN_00764a40;
    g_exe_00cc5c5c = (u32)FUN_00764180;
    g_exe_00cc5c60 = r;
    g_exe_00cc5c64 = 0x120;
}

// FUNCTION: SpinTires.exe 0x00be3dc0 _FUN_00be3dc0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5cc8
// RELOC: 0xb DIR32 _g_exe_00c045cc
// RELOC: 0x11 DIR32 _g_exe_00cc5ccc
// RELOC: 0x15 DIR32 _g_exe_00c045dc
// RELOC: 0x1b DIR32 _g_exe_00cc5cd0
// RELOC: 0x1f DIR32 _g_exe_00764c10
// RELOC: 0x25 DIR32 _g_exe_00cc5cd4
// RELOC: 0x29 DIR32 _g_exe_007641b0
// RELOC: 0x2e DIR32 _g_exe_00cc5cd8
// RELOC: 0x34 DIR32 _g_exe_00cc5cdc
extern "C" void FUN_00be3dc0() {
    u32 r = FUN_00764c30();
    g_exe_00cc5cc8 = (u32)&g_exe_00c045cc;
    g_exe_00cc5ccc = (u32)&g_exe_00c045dc;
    g_exe_00cc5cd0 = (u32)FUN_00764c10;
    g_exe_00cc5cd4 = (u32)FUN_007641b0;
    g_exe_00cc5cd8 = r;
    g_exe_00cc5cdc = 0xd0;
}

// FUNCTION: SpinTires.exe 0x00be3e40 _FUN_00be3e40 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5d10
// RELOC: 0xb DIR32 _g_exe_00c045ec
// RELOC: 0x11 DIR32 _g_exe_00cc5d14
// RELOC: 0x15 DIR32 _g_exe_00c04604
// RELOC: 0x1b DIR32 _g_exe_00cc5d18
// RELOC: 0x1f DIR32 _g_exe_00764c50
// RELOC: 0x25 DIR32 _g_exe_00cc5d1c
// RELOC: 0x29 DIR32 _g_exe_007641d0
// RELOC: 0x2e DIR32 _g_exe_00cc5d20
// RELOC: 0x34 DIR32 _g_exe_00cc5d24
extern "C" void FUN_00be3e40() {
    u32 r = FUN_00764c70();
    g_exe_00cc5d10 = (u32)&g_exe_00c045ec;
    g_exe_00cc5d14 = (u32)&g_exe_00c04604;
    g_exe_00cc5d18 = (u32)FUN_00764c50;
    g_exe_00cc5d1c = (u32)FUN_007641d0;
    g_exe_00cc5d20 = r;
    g_exe_00cc5d24 = 0x160;
}

// FUNCTION: SpinTires.exe 0x00be3f70 _FUN_00be3f70 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5de8
// RELOC: 0xb DIR32 _g_exe_00c04688
// RELOC: 0x11 DIR32 _g_exe_00cc5dec
// RELOC: 0x15 DIR32 _g_exe_00c046a0
// RELOC: 0x1b DIR32 _g_exe_00cc5df0
// RELOC: 0x1f DIR32 _g_exe_00764c90
// RELOC: 0x25 DIR32 _g_exe_00cc5df4
// RELOC: 0x29 DIR32 _g_exe_00764230
// RELOC: 0x2e DIR32 _g_exe_00cc5df8
// RELOC: 0x34 DIR32 _g_exe_00cc5dfc
extern "C" void FUN_00be3f70() {
    u32 r = FUN_00764cb0();
    g_exe_00cc5de8 = (u32)&g_exe_00c04688;
    g_exe_00cc5dec = (u32)&g_exe_00c046a0;
    g_exe_00cc5df0 = (u32)FUN_00764c90;
    g_exe_00cc5df4 = (u32)FUN_00764230;
    g_exe_00cc5df8 = r;
    g_exe_00cc5dfc = 0x160;
}

// FUNCTION: SpinTires.exe 0x00be3fe0 _FUN_00be3fe0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5e30
// RELOC: 0xb DIR32 _g_exe_00c046b8
// RELOC: 0x11 DIR32 _g_exe_00cc5e34
// RELOC: 0x15 DIR32 _g_exe_00c046d8
// RELOC: 0x1b DIR32 _g_exe_00cc5e38
// RELOC: 0x1f DIR32 _g_exe_00764250
// RELOC: 0x25 DIR32 _g_exe_00cc5e3c
// RELOC: 0x29 DIR32 _g_exe_00764260
// RELOC: 0x2e DIR32 _g_exe_00cc5e40
// RELOC: 0x34 DIR32 _g_exe_00cc5e44
extern "C" void FUN_00be3fe0() {
    u32 r = FUN_00764270();
    g_exe_00cc5e30 = (u32)&g_exe_00c046b8;
    g_exe_00cc5e34 = (u32)&g_exe_00c046d8;
    g_exe_00cc5e38 = (u32)FUN_00764250;
    g_exe_00cc5e3c = (u32)FUN_00764260;
    g_exe_00cc5e40 = r;
    g_exe_00cc5e44 = 0xc;
}

// FUNCTION: SpinTires.exe 0x00be40a0 _FUN_00be40a0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5ea8
// RELOC: 0xb DIR32 _g_exe_00c04784
// RELOC: 0x11 DIR32 _g_exe_00cc5eac
// RELOC: 0x15 DIR32 _g_exe_00c04794
// RELOC: 0x1b DIR32 _g_exe_00cc5eb0
// RELOC: 0x1f DIR32 _g_exe_007644f0
// RELOC: 0x25 DIR32 _g_exe_00cc5eb4
// RELOC: 0x29 DIR32 _g_exe_007642a0
// RELOC: 0x2e DIR32 _g_exe_00cc5eb8
// RELOC: 0x34 DIR32 _g_exe_00cc5ebc
extern "C" void FUN_00be40a0() {
    u32 r = FUN_00764500();
    g_exe_00cc5ea8 = (u32)&g_exe_00c04784;
    g_exe_00cc5eac = (u32)&g_exe_00c04794;
    g_exe_00cc5eb0 = (u32)FUN_007644f0;
    g_exe_00cc5eb4 = (u32)FUN_007642a0;
    g_exe_00cc5eb8 = r;
    g_exe_00cc5ebc = 0x2c;
}

// FUNCTION: SpinTires.exe 0x00be4120 _FUN_00be4120 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5ef0
// RELOC: 0xb DIR32 _g_exe_00c047a4
// RELOC: 0x11 DIR32 _g_exe_00cc5ef4
// RELOC: 0x15 DIR32 _g_exe_00c047b8
// RELOC: 0x1b DIR32 _g_exe_00cc5ef8
// RELOC: 0x1f DIR32 _g_exe_00764bb0
// RELOC: 0x25 DIR32 _g_exe_00cc5efc
// RELOC: 0x29 DIR32 _g_exe_007642c0
// RELOC: 0x2e DIR32 _g_exe_00cc5f00
// RELOC: 0x34 DIR32 _g_exe_00cc5f04
extern "C" void FUN_00be4120() {
    u32 r = FUN_00764bd0();
    g_exe_00cc5ef0 = (u32)&g_exe_00c047a4;
    g_exe_00cc5ef4 = (u32)&g_exe_00c047b8;
    g_exe_00cc5ef8 = (u32)FUN_00764bb0;
    g_exe_00cc5efc = (u32)FUN_007642c0;
    g_exe_00cc5f00 = r;
    g_exe_00cc5f04 = 0x44;
}

// FUNCTION: SpinTires.exe 0x00be41a0 _FUN_00be41a0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5f38
// RELOC: 0xb DIR32 _g_exe_00c047cc
// RELOC: 0x11 DIR32 _g_exe_00cc5f3c
// RELOC: 0x15 DIR32 _g_exe_00c047d8
// RELOC: 0x1b DIR32 _g_exe_00cc5f40
// RELOC: 0x1f DIR32 _g_exe_007642e0
// RELOC: 0x25 DIR32 _g_exe_00cc5f44
// RELOC: 0x29 DIR32 _g_exe_00764300
// RELOC: 0x2e DIR32 _g_exe_00cc5f48
// RELOC: 0x34 DIR32 _g_exe_00cc5f4c
extern "C" void FUN_00be41a0() {
    u32 r = FUN_00764310();
    g_exe_00cc5f38 = (u32)&g_exe_00c047cc;
    g_exe_00cc5f3c = (u32)&g_exe_00c047d8;
    g_exe_00cc5f40 = (u32)FUN_007642e0;
    g_exe_00cc5f44 = (u32)FUN_00764300;
    g_exe_00cc5f48 = r;
    g_exe_00cc5f4c = 0x380;
}

// FUNCTION: SpinTires.exe 0x00be4250 _FUN_00be4250 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc5f80
// RELOC: 0xb DIR32 _g_exe_00c04a38
// RELOC: 0x11 DIR32 _g_exe_00cc5f84
// RELOC: 0x15 DIR32 _g_exe_00c04a48
// RELOC: 0x1b DIR32 _g_exe_00cc5f88
// RELOC: 0x1f DIR32 _g_exe_00764340
// RELOC: 0x25 DIR32 _g_exe_00cc5f8c
// RELOC: 0x29 DIR32 _g_exe_00764360
// RELOC: 0x2e DIR32 _g_exe_00cc5f90
// RELOC: 0x34 DIR32 _g_exe_00cc5f94
extern "C" void FUN_00be4250() {
    u32 r = FUN_00764370();
    g_exe_00cc5f80 = (u32)&g_exe_00c04a38;
    g_exe_00cc5f84 = (u32)&g_exe_00c04a48;
    g_exe_00cc5f88 = (u32)FUN_00764340;
    g_exe_00cc5f8c = (u32)FUN_00764360;
    g_exe_00cc5f90 = r;
    g_exe_00cc5f94 = 0xf0;
}

// FUNCTION: SpinTires.exe 0x00be4340 _FUN_00be4340 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6034
// RELOC: 0xb DIR32 _g_exe_00c05308
// RELOC: 0x11 DIR32 _g_exe_00cc6038
// RELOC: 0x15 DIR32 _g_exe_00c0531c
// RELOC: 0x1b DIR32 _g_exe_00cc603c
// RELOC: 0x1f DIR32 _g_exe_0077bae0
// RELOC: 0x25 DIR32 _g_exe_00cc6040
// RELOC: 0x29 DIR32 _g_exe_0077bb00
// RELOC: 0x2e DIR32 _g_exe_00cc6044
// RELOC: 0x34 DIR32 _g_exe_00cc6048
extern "C" void FUN_00be4340() {
    u32 r = FUN_0077bb10();
    g_exe_00cc6034 = (u32)&g_exe_00c05308;
    g_exe_00cc6038 = (u32)&g_exe_00c0531c;
    g_exe_00cc603c = (u32)FUN_0077bae0;
    g_exe_00cc6040 = (u32)FUN_0077bb00;
    g_exe_00cc6044 = r;
    g_exe_00cc6048 = 0x40;
}

// FUNCTION: SpinTires.exe 0x00be4450 _FUN_00be4450 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6298
// RELOC: 0xb DIR32 _g_exe_00c09538
// RELOC: 0x11 DIR32 _g_exe_00cc629c
// RELOC: 0x15 DIR32 _g_exe_00c09550
// RELOC: 0x1b DIR32 _g_exe_00cc62a0
// RELOC: 0x1f DIR32 _g_exe_007ca090
// RELOC: 0x25 DIR32 _g_exe_00cc62a4
// RELOC: 0x29 DIR32 _g_exe_007ca0c0
// RELOC: 0x2e DIR32 _g_exe_00cc62a8
// RELOC: 0x34 DIR32 _g_exe_00cc62ac
extern "C" void FUN_00be4450() {
    u32 r = FUN_007ca0d0();
    g_exe_00cc6298 = (u32)&g_exe_00c09538;
    g_exe_00cc629c = (u32)&g_exe_00c09550;
    g_exe_00cc62a0 = (u32)FUN_007ca090;
    g_exe_00cc62a4 = (u32)FUN_007ca0c0;
    g_exe_00cc62a8 = r;
    g_exe_00cc62ac = 0x40;
}

// FUNCTION: SpinTires.exe 0x00be44c0 _FUN_00be44c0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc62e0
// RELOC: 0xb DIR32 _g_exe_00c0956c
// RELOC: 0x11 DIR32 _g_exe_00cc62e4
// RELOC: 0x15 DIR32 _g_exe_00c09580
// RELOC: 0x1b DIR32 _g_exe_00cc62e8
// RELOC: 0x1f DIR32 _g_exe_007ca110
// RELOC: 0x25 DIR32 _g_exe_00cc62ec
// RELOC: 0x29 DIR32 _g_exe_007ca140
// RELOC: 0x2e DIR32 _g_exe_00cc62f0
// RELOC: 0x34 DIR32 _g_exe_00cc62f4
extern "C" void FUN_00be44c0() {
    u32 r = FUN_007ca150();
    g_exe_00cc62e0 = (u32)&g_exe_00c0956c;
    g_exe_00cc62e4 = (u32)&g_exe_00c09580;
    g_exe_00cc62e8 = (u32)FUN_007ca110;
    g_exe_00cc62ec = (u32)FUN_007ca140;
    g_exe_00cc62f0 = r;
    g_exe_00cc62f4 = 0x60;
}

// FUNCTION: SpinTires.exe 0x00be4530 _FUN_00be4530 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc64a8
// RELOC: 0xb DIR32 _g_exe_00c09594
// RELOC: 0x11 DIR32 _g_exe_00cc64ac
// RELOC: 0x15 DIR32 _g_exe_00c095a4
// RELOC: 0x1b DIR32 _g_exe_00cc64b0
// RELOC: 0x1f DIR32 _g_exe_007ca190
// RELOC: 0x25 DIR32 _g_exe_00cc64b4
// RELOC: 0x29 DIR32 _g_exe_007ca1c0
// RELOC: 0x2e DIR32 _g_exe_00cc64b8
// RELOC: 0x34 DIR32 _g_exe_00cc64bc
extern "C" void FUN_00be4530() {
    u32 r = FUN_007ca1d0();
    g_exe_00cc64a8 = (u32)&g_exe_00c09594;
    g_exe_00cc64ac = (u32)&g_exe_00c095a4;
    g_exe_00cc64b0 = (u32)FUN_007ca190;
    g_exe_00cc64b4 = (u32)FUN_007ca1c0;
    g_exe_00cc64b8 = r;
    g_exe_00cc64bc = 0x40;
}

// FUNCTION: SpinTires.exe 0x00be45a0 _FUN_00be45a0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc66a0
// RELOC: 0xb DIR32 _g_exe_00c095b4
// RELOC: 0x11 DIR32 _g_exe_00cc66a4
// RELOC: 0x15 DIR32 _g_exe_00c095cc
// RELOC: 0x1b DIR32 _g_exe_00cc66a8
// RELOC: 0x1f DIR32 _g_exe_007ca990
// RELOC: 0x25 DIR32 _g_exe_00cc66ac
// RELOC: 0x29 DIR32 _g_exe_007ca210
// RELOC: 0x2e DIR32 _g_exe_00cc66b0
// RELOC: 0x34 DIR32 _g_exe_00cc66b4
extern "C" void FUN_00be45a0() {
    u32 r = FUN_007ca9d0();
    g_exe_00cc66a0 = (u32)&g_exe_00c095b4;
    g_exe_00cc66a4 = (u32)&g_exe_00c095cc;
    g_exe_00cc66a8 = (u32)FUN_007ca990;
    g_exe_00cc66ac = (u32)FUN_007ca210;
    g_exe_00cc66b0 = r;
    g_exe_00cc66b4 = 0x60;
}

// FUNCTION: SpinTires.exe 0x00be4610 _FUN_00be4610 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc61c0
// RELOC: 0xb DIR32 _g_exe_00c095e4
// RELOC: 0x11 DIR32 _g_exe_00cc61c4
// RELOC: 0x15 DIR32 _g_exe_00c095f8
// RELOC: 0x1b DIR32 _g_exe_00cc61c8
// RELOC: 0x1f DIR32 _g_exe_007ca230
// RELOC: 0x25 DIR32 _g_exe_00cc61cc
// RELOC: 0x29 DIR32 _g_exe_007ca260
// RELOC: 0x2e DIR32 _g_exe_00cc61d0
// RELOC: 0x34 DIR32 _g_exe_00cc61d4
extern "C" void FUN_00be4610() {
    u32 r = FUN_007ca270();
    g_exe_00cc61c0 = (u32)&g_exe_00c095e4;
    g_exe_00cc61c4 = (u32)&g_exe_00c095f8;
    g_exe_00cc61c8 = (u32)FUN_007ca230;
    g_exe_00cc61cc = (u32)FUN_007ca260;
    g_exe_00cc61d0 = r;
    g_exe_00cc61d4 = 0x50;
}

// FUNCTION: SpinTires.exe 0x00be4690 _FUN_00be4690 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc63e8
// RELOC: 0xb DIR32 _g_exe_00c09644
// RELOC: 0x11 DIR32 _g_exe_00cc63ec
// RELOC: 0x15 DIR32 _g_exe_00c09654
// RELOC: 0x1b DIR32 _g_exe_00cc63f0
// RELOC: 0x1f DIR32 _g_exe_007ca2b0
// RELOC: 0x25 DIR32 _g_exe_00cc63f4
// RELOC: 0x29 DIR32 _g_exe_007ca2e0
// RELOC: 0x2e DIR32 _g_exe_00cc63f8
// RELOC: 0x34 DIR32 _g_exe_00cc63fc
extern "C" void FUN_00be4690() {
    u32 r = FUN_007ca2f0();
    g_exe_00cc63e8 = (u32)&g_exe_00c09644;
    g_exe_00cc63ec = (u32)&g_exe_00c09654;
    g_exe_00cc63f0 = (u32)FUN_007ca2b0;
    g_exe_00cc63f4 = (u32)FUN_007ca2e0;
    g_exe_00cc63f8 = r;
    g_exe_00cc63fc = 0x60;
}

// FUNCTION: SpinTires.exe 0x00be4710 _FUN_00be4710 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6400
// RELOC: 0xb DIR32 _g_exe_00c09668
// RELOC: 0x11 DIR32 _g_exe_00cc6404
// RELOC: 0x15 DIR32 _g_exe_00c09680
// RELOC: 0x1b DIR32 _g_exe_00cc6408
// RELOC: 0x1f DIR32 _g_exe_007ca330
// RELOC: 0x25 DIR32 _g_exe_00cc640c
// RELOC: 0x29 DIR32 _g_exe_007ca340
// RELOC: 0x2e DIR32 _g_exe_00cc6410
// RELOC: 0x34 DIR32 _g_exe_00cc6414
extern "C" void FUN_00be4710() {
    u32 r = FUN_007ca350();
    g_exe_00cc6400 = (u32)&g_exe_00c09668;
    g_exe_00cc6404 = (u32)&g_exe_00c09680;
    g_exe_00cc6408 = (u32)FUN_007ca330;
    g_exe_00cc640c = (u32)FUN_007ca340;
    g_exe_00cc6410 = r;
    g_exe_00cc6414 = 0x90;
}

// FUNCTION: SpinTires.exe 0x00be4790 _FUN_00be4790 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6190
// RELOC: 0xb DIR32 _g_exe_00c09698
// RELOC: 0x11 DIR32 _g_exe_00cc6194
// RELOC: 0x15 DIR32 _g_exe_00c096b4
// RELOC: 0x1b DIR32 _g_exe_00cc6198
// RELOC: 0x1f DIR32 _g_exe_007ca370
// RELOC: 0x25 DIR32 _g_exe_00cc619c
// RELOC: 0x29 DIR32 _g_exe_007ca380
// RELOC: 0x2e DIR32 _g_exe_00cc61a0
// RELOC: 0x34 DIR32 _g_exe_00cc61a4
extern "C" void FUN_00be4790() {
    u32 r = FUN_007ca390();
    g_exe_00cc6190 = (u32)&g_exe_00c09698;
    g_exe_00cc6194 = (u32)&g_exe_00c096b4;
    g_exe_00cc6198 = (u32)FUN_007ca370;
    g_exe_00cc619c = (u32)FUN_007ca380;
    g_exe_00cc61a0 = r;
    g_exe_00cc61a4 = 0x70;
}

// FUNCTION: SpinTires.exe 0x00be4800 _FUN_00be4800 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6340
// RELOC: 0xb DIR32 _g_exe_00c096d0
// RELOC: 0x11 DIR32 _g_exe_00cc6344
// RELOC: 0x15 DIR32 _g_exe_00c096ec
// RELOC: 0x1b DIR32 _g_exe_00cc6348
// RELOC: 0x1f DIR32 _g_exe_007ca3b0
// RELOC: 0x25 DIR32 _g_exe_00cc634c
// RELOC: 0x29 DIR32 _g_exe_007ca3c0
// RELOC: 0x2e DIR32 _g_exe_00cc6350
// RELOC: 0x34 DIR32 _g_exe_00cc6354
extern "C" void FUN_00be4800() {
    u32 r = FUN_007ca3d0();
    g_exe_00cc6340 = (u32)&g_exe_00c096d0;
    g_exe_00cc6344 = (u32)&g_exe_00c096ec;
    g_exe_00cc6348 = (u32)FUN_007ca3b0;
    g_exe_00cc634c = (u32)FUN_007ca3c0;
    g_exe_00cc6350 = r;
    g_exe_00cc6354 = 0x8;
}

// FUNCTION: SpinTires.exe 0x00be48c0 _FUN_00be48c0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc61f0
// RELOC: 0xb DIR32 _g_exe_00c09748
// RELOC: 0x11 DIR32 _g_exe_00cc61f4
// RELOC: 0x15 DIR32 _g_exe_00c0975c
// RELOC: 0x1b DIR32 _g_exe_00cc61f8
// RELOC: 0x1f DIR32 _g_exe_007ca410
// RELOC: 0x25 DIR32 _g_exe_00cc61fc
// RELOC: 0x29 DIR32 _g_exe_007ca430
// RELOC: 0x2e DIR32 _g_exe_00cc6200
// RELOC: 0x34 DIR32 _g_exe_00cc6204
extern "C" void FUN_00be48c0() {
    u32 r = FUN_007ca440();
    g_exe_00cc61f0 = (u32)&g_exe_00c09748;
    g_exe_00cc61f4 = (u32)&g_exe_00c0975c;
    g_exe_00cc61f8 = (u32)FUN_007ca410;
    g_exe_00cc61fc = (u32)FUN_007ca430;
    g_exe_00cc6200 = r;
    g_exe_00cc6204 = 0x34;
}

// FUNCTION: SpinTires.exe 0x00be4990 _FUN_00be4990 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6700
// RELOC: 0xb DIR32 _g_exe_00c097f0
// RELOC: 0x11 DIR32 _g_exe_00cc6704
// RELOC: 0x15 DIR32 _g_exe_00c09808
// RELOC: 0x1b DIR32 _g_exe_00cc6708
// RELOC: 0x1f DIR32 _g_exe_007caa00
// RELOC: 0x25 DIR32 _g_exe_00cc670c
// RELOC: 0x29 DIR32 _g_exe_007ca4b0
// RELOC: 0x2e DIR32 _g_exe_00cc6710
// RELOC: 0x34 DIR32 _g_exe_00cc6714
extern "C" void FUN_00be4990() {
    u32 r = FUN_007caa10();
    g_exe_00cc6700 = (u32)&g_exe_00c097f0;
    g_exe_00cc6704 = (u32)&g_exe_00c09808;
    g_exe_00cc6708 = (u32)FUN_007caa00;
    g_exe_00cc670c = (u32)FUN_007ca4b0;
    g_exe_00cc6710 = r;
    g_exe_00cc6714 = 0x2c;
}

// FUNCTION: SpinTires.exe 0x00be4a00 _FUN_00be4a00 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc61a8
// RELOC: 0xb DIR32 _g_exe_00c09820
// RELOC: 0x11 DIR32 _g_exe_00cc61ac
// RELOC: 0x15 DIR32 _g_exe_00c0983c
// RELOC: 0x1b DIR32 _g_exe_00cc61b0
// RELOC: 0x1f DIR32 _g_exe_007ca870
// RELOC: 0x25 DIR32 _g_exe_00cc61b4
// RELOC: 0x29 DIR32 _g_exe_007ca4d0
// RELOC: 0x2e DIR32 _g_exe_00cc61b8
// RELOC: 0x34 DIR32 _g_exe_00cc61bc
extern "C" void FUN_00be4a00() {
    u32 r = FUN_007ca890();
    g_exe_00cc61a8 = (u32)&g_exe_00c09820;
    g_exe_00cc61ac = (u32)&g_exe_00c0983c;
    g_exe_00cc61b0 = (u32)FUN_007ca870;
    g_exe_00cc61b4 = (u32)FUN_007ca4d0;
    g_exe_00cc61b8 = r;
    g_exe_00cc61bc = 0x38;
}

// FUNCTION: SpinTires.exe 0x00be4a70 _FUN_00be4a70 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc61d8
// RELOC: 0xb DIR32 _g_exe_00c09858
// RELOC: 0x11 DIR32 _g_exe_00cc61dc
// RELOC: 0x15 DIR32 _g_exe_00c09878
// RELOC: 0x1b DIR32 _g_exe_00cc61e0
// RELOC: 0x1f DIR32 _g_exe_007caa20
// RELOC: 0x25 DIR32 _g_exe_00cc61e4
// RELOC: 0x29 DIR32 _g_exe_007ca4f0
// RELOC: 0x2e DIR32 _g_exe_00cc61e8
// RELOC: 0x34 DIR32 _g_exe_00cc61ec
extern "C" void FUN_00be4a70() {
    u32 r = FUN_007caa40();
    g_exe_00cc61d8 = (u32)&g_exe_00c09858;
    g_exe_00cc61dc = (u32)&g_exe_00c09878;
    g_exe_00cc61e0 = (u32)FUN_007caa20;
    g_exe_00cc61e4 = (u32)FUN_007ca4f0;
    g_exe_00cc61e8 = r;
    g_exe_00cc61ec = 0x40;
}

// FUNCTION: SpinTires.exe 0x00be4af0 _FUN_00be4af0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6778
// RELOC: 0xb DIR32 _g_exe_00c0989c
// RELOC: 0x11 DIR32 _g_exe_00cc677c
// RELOC: 0x15 DIR32 _g_exe_00c098b4
// RELOC: 0x1b DIR32 _g_exe_00cc6780
// RELOC: 0x1f DIR32 _g_exe_007ca8b0
// RELOC: 0x25 DIR32 _g_exe_00cc6784
// RELOC: 0x29 DIR32 _g_exe_007ca510
// RELOC: 0x2e DIR32 _g_exe_00cc6788
// RELOC: 0x34 DIR32 _g_exe_00cc678c
extern "C" void FUN_00be4af0() {
    u32 r = FUN_007ca900();
    g_exe_00cc6778 = (u32)&g_exe_00c0989c;
    g_exe_00cc677c = (u32)&g_exe_00c098b4;
    g_exe_00cc6780 = (u32)FUN_007ca8b0;
    g_exe_00cc6784 = (u32)FUN_007ca510;
    g_exe_00cc6788 = r;
    g_exe_00cc678c = 0xb4;
}

// FUNCTION: SpinTires.exe 0x00be4b60 _FUN_00be4b60 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6688
// RELOC: 0xb DIR32 _g_exe_00c098d0
// RELOC: 0x11 DIR32 _g_exe_00cc668c
// RELOC: 0x15 DIR32 _g_exe_00c098f0
// RELOC: 0x1b DIR32 _g_exe_00cc6690
// RELOC: 0x1f DIR32 _g_exe_007caa60
// RELOC: 0x25 DIR32 _g_exe_00cc6694
// RELOC: 0x29 DIR32 _g_exe_007ca530
// RELOC: 0x2e DIR32 _g_exe_00cc6698
// RELOC: 0x34 DIR32 _g_exe_00cc669c
extern "C" void FUN_00be4b60() {
    u32 r = FUN_007caa90();
    g_exe_00cc6688 = (u32)&g_exe_00c098d0;
    g_exe_00cc668c = (u32)&g_exe_00c098f0;
    g_exe_00cc6690 = (u32)FUN_007caa60;
    g_exe_00cc6694 = (u32)FUN_007ca530;
    g_exe_00cc6698 = r;
    g_exe_00cc669c = 0x50;
}

// FUNCTION: SpinTires.exe 0x00be4c50 _FUN_00be4c50 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6610
// RELOC: 0xb DIR32 _g_exe_00c099ec
// RELOC: 0x11 DIR32 _g_exe_00cc6614
// RELOC: 0x15 DIR32 _g_exe_00c09a08
// RELOC: 0x1b DIR32 _g_exe_00cc6618
// RELOC: 0x1f DIR32 _g_exe_007caae0
// RELOC: 0x25 DIR32 _g_exe_00cc661c
// RELOC: 0x29 DIR32 _g_exe_007ca570
// RELOC: 0x2e DIR32 _g_exe_00cc6620
// RELOC: 0x34 DIR32 _g_exe_00cc6624
extern "C" void FUN_00be4c50() {
    u32 r = FUN_007cab00();
    g_exe_00cc6610 = (u32)&g_exe_00c099ec;
    g_exe_00cc6614 = (u32)&g_exe_00c09a08;
    g_exe_00cc6618 = (u32)FUN_007caae0;
    g_exe_00cc661c = (u32)FUN_007ca570;
    g_exe_00cc6620 = r;
    g_exe_00cc6624 = 0x140;
}

// FUNCTION: SpinTires.exe 0x00be4cc0 _FUN_00be4cc0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6220
// RELOC: 0xb DIR32 _g_exe_00c09a24
// RELOC: 0x11 DIR32 _g_exe_00cc6224
// RELOC: 0x15 DIR32 _g_exe_00c09a40
// RELOC: 0x1b DIR32 _g_exe_00cc6228
// RELOC: 0x1f DIR32 _g_exe_007ca910
// RELOC: 0x25 DIR32 _g_exe_00cc622c
// RELOC: 0x29 DIR32 _g_exe_007ca590
// RELOC: 0x2e DIR32 _g_exe_00cc6230
// RELOC: 0x34 DIR32 _g_exe_00cc6234
extern "C" void FUN_00be4cc0() {
    u32 r = FUN_007ca920();
    g_exe_00cc6220 = (u32)&g_exe_00c09a24;
    g_exe_00cc6224 = (u32)&g_exe_00c09a40;
    g_exe_00cc6228 = (u32)FUN_007ca910;
    g_exe_00cc622c = (u32)FUN_007ca590;
    g_exe_00cc6230 = r;
    g_exe_00cc6234 = 0x50;
}

// FUNCTION: SpinTires.exe 0x00be4d30 _FUN_00be4d30 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc692c
// RELOC: 0xb DIR32 _g_exe_00c09a5c
// RELOC: 0x11 DIR32 _g_exe_00cc6930
// RELOC: 0x15 DIR32 _g_exe_00c09a7c
// RELOC: 0x1b DIR32 _g_exe_00cc6934
// RELOC: 0x1f DIR32 _g_exe_007cab30
// RELOC: 0x25 DIR32 _g_exe_00cc6938
// RELOC: 0x29 DIR32 _g_exe_007ca5b0
// RELOC: 0x2e DIR32 _g_exe_00cc693c
// RELOC: 0x34 DIR32 _g_exe_00cc6940
extern "C" void FUN_00be4d30() {
    u32 r = FUN_007cab40();
    g_exe_00cc692c = (u32)&g_exe_00c09a5c;
    g_exe_00cc6930 = (u32)&g_exe_00c09a7c;
    g_exe_00cc6934 = (u32)FUN_007cab30;
    g_exe_00cc6938 = (u32)FUN_007ca5b0;
    g_exe_00cc693c = r;
    g_exe_00cc6940 = 0x14;
}

// FUNCTION: SpinTires.exe 0x00be4dd0 _FUN_00be4dd0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6520
// RELOC: 0xb DIR32 _g_exe_00c09b0c
// RELOC: 0x11 DIR32 _g_exe_00cc6524
// RELOC: 0x15 DIR32 _g_exe_00c09b30
// RELOC: 0x1b DIR32 _g_exe_00cc6528
// RELOC: 0x1f DIR32 _g_exe_007cab50
// RELOC: 0x25 DIR32 _g_exe_00cc652c
// RELOC: 0x29 DIR32 _g_exe_007ca5f0
// RELOC: 0x2e DIR32 _g_exe_00cc6530
// RELOC: 0x34 DIR32 _g_exe_00cc6534
extern "C" void FUN_00be4dd0() {
    u32 r = FUN_007cab60();
    g_exe_00cc6520 = (u32)&g_exe_00c09b0c;
    g_exe_00cc6524 = (u32)&g_exe_00c09b30;
    g_exe_00cc6528 = (u32)FUN_007cab50;
    g_exe_00cc652c = (u32)FUN_007ca5f0;
    g_exe_00cc6530 = r;
    g_exe_00cc6534 = 0x14;
}

// FUNCTION: SpinTires.exe 0x00be4e40 _FUN_00be4e40 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6568
// RELOC: 0xb DIR32 _g_exe_00c09b54
// RELOC: 0x11 DIR32 _g_exe_00cc656c
// RELOC: 0x15 DIR32 _g_exe_00c09b74
// RELOC: 0x1b DIR32 _g_exe_00cc6570
// RELOC: 0x1f DIR32 _g_exe_007ca930
// RELOC: 0x25 DIR32 _g_exe_00cc6574
// RELOC: 0x29 DIR32 _g_exe_007ca610
// RELOC: 0x2e DIR32 _g_exe_00cc6578
// RELOC: 0x34 DIR32 _g_exe_00cc657c
extern "C" void FUN_00be4e40() {
    u32 r = FUN_007ca940();
    g_exe_00cc6568 = (u32)&g_exe_00c09b54;
    g_exe_00cc656c = (u32)&g_exe_00c09b74;
    g_exe_00cc6570 = (u32)FUN_007ca930;
    g_exe_00cc6574 = (u32)FUN_007ca610;
    g_exe_00cc6578 = r;
    g_exe_00cc657c = 0x50;
}

// FUNCTION: SpinTires.exe 0x00be4eb0 _FUN_00be4eb0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc68b0
// RELOC: 0xb DIR32 _g_exe_00c09b98
// RELOC: 0x11 DIR32 _g_exe_00cc68b4
// RELOC: 0x15 DIR32 _g_exe_00c09bbc
// RELOC: 0x1b DIR32 _g_exe_00cc68b8
// RELOC: 0x1f DIR32 _g_exe_007cab70
// RELOC: 0x25 DIR32 _g_exe_00cc68bc
// RELOC: 0x29 DIR32 _g_exe_007ca630
// RELOC: 0x2e DIR32 _g_exe_00cc68c0
// RELOC: 0x34 DIR32 _g_exe_00cc68c4
extern "C" void FUN_00be4eb0() {
    u32 r = FUN_007cab80();
    g_exe_00cc68b0 = (u32)&g_exe_00c09b98;
    g_exe_00cc68b4 = (u32)&g_exe_00c09bbc;
    g_exe_00cc68b8 = (u32)FUN_007cab70;
    g_exe_00cc68bc = (u32)FUN_007ca630;
    g_exe_00cc68c0 = r;
    g_exe_00cc68c4 = 0x18;
}

// FUNCTION: SpinTires.exe 0x00be4f20 _FUN_00be4f20 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6914
// RELOC: 0xb DIR32 _g_exe_00c09be4
// RELOC: 0x11 DIR32 _g_exe_00cc6918
// RELOC: 0x15 DIR32 _g_exe_00c09bfc
// RELOC: 0x1b DIR32 _g_exe_00cc691c
// RELOC: 0x1f DIR32 _g_exe_007cab90
// RELOC: 0x25 DIR32 _g_exe_00cc6920
// RELOC: 0x29 DIR32 _g_exe_007ca650
// RELOC: 0x2e DIR32 _g_exe_00cc6924
// RELOC: 0x34 DIR32 _g_exe_00cc6928
extern "C" void FUN_00be4f20() {
    u32 r = FUN_007caba0();
    g_exe_00cc6914 = (u32)&g_exe_00c09be4;
    g_exe_00cc6918 = (u32)&g_exe_00c09bfc;
    g_exe_00cc691c = (u32)FUN_007cab90;
    g_exe_00cc6920 = (u32)FUN_007ca650;
    g_exe_00cc6924 = r;
    g_exe_00cc6928 = 0x20;
}

// FUNCTION: SpinTires.exe 0x00be4f90 _FUN_00be4f90 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc62f8
// RELOC: 0xb DIR32 _g_exe_00c09c14
// RELOC: 0x11 DIR32 _g_exe_00cc62fc
// RELOC: 0x15 DIR32 _g_exe_00c09c24
// RELOC: 0x1b DIR32 _g_exe_00cc6300
// RELOC: 0x1f DIR32 _g_exe_007ca970
// RELOC: 0x25 DIR32 _g_exe_00cc6304
// RELOC: 0x29 DIR32 _g_exe_007ca670
// RELOC: 0x2e DIR32 _g_exe_00cc6308
// RELOC: 0x34 DIR32 _g_exe_00cc630c
extern "C" void FUN_00be4f90() {
    u32 r = FUN_007ca980();
    g_exe_00cc62f8 = (u32)&g_exe_00c09c14;
    g_exe_00cc62fc = (u32)&g_exe_00c09c24;
    g_exe_00cc6300 = (u32)FUN_007ca970;
    g_exe_00cc6304 = (u32)FUN_007ca670;
    g_exe_00cc6308 = r;
    g_exe_00cc630c = 0x18;
}

// FUNCTION: SpinTires.exe 0x00be5010 _FUN_00be5010 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc68fc
// RELOC: 0xb DIR32 _g_exe_00c09c68
// RELOC: 0x11 DIR32 _g_exe_00cc6900
// RELOC: 0x15 DIR32 _g_exe_00c09c74
// RELOC: 0x1b DIR32 _g_exe_00cc6904
// RELOC: 0x1f DIR32 _g_exe_007ca690
// RELOC: 0x25 DIR32 _g_exe_00cc6908
// RELOC: 0x29 DIR32 _g_exe_007ca6b0
// RELOC: 0x2e DIR32 _g_exe_00cc690c
// RELOC: 0x34 DIR32 _g_exe_00cc6910
extern "C" void FUN_00be5010() {
    u32 r = FUN_007ca6c0();
    g_exe_00cc68fc = (u32)&g_exe_00c09c68;
    g_exe_00cc6900 = (u32)&g_exe_00c09c74;
    g_exe_00cc6904 = (u32)FUN_007ca690;
    g_exe_00cc6908 = (u32)FUN_007ca6b0;
    g_exe_00cc690c = r;
    g_exe_00cc6910 = 0x60;
}

// FUNCTION: SpinTires.exe 0x00be50a0 _FUN_00be50a0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6a1c
// RELOC: 0xb DIR32 _g_exe_00c09c80
// RELOC: 0x11 DIR32 _g_exe_00cc6a20
// RELOC: 0x15 DIR32 _g_exe_00c09c94
// RELOC: 0x1b DIR32 _g_exe_00cc6a24
// RELOC: 0x1f DIR32 _g_exe_007ca6f0
// RELOC: 0x25 DIR32 _g_exe_00cc6a28
// RELOC: 0x29 DIR32 _g_exe_007ca710
// RELOC: 0x2e DIR32 _g_exe_00cc6a2c
// RELOC: 0x34 DIR32 _g_exe_00cc6a30
extern "C" void FUN_00be50a0() {
    u32 r = FUN_007ca720();
    g_exe_00cc6a1c = (u32)&g_exe_00c09c80;
    g_exe_00cc6a20 = (u32)&g_exe_00c09c94;
    g_exe_00cc6a24 = (u32)FUN_007ca6f0;
    g_exe_00cc6a28 = (u32)FUN_007ca710;
    g_exe_00cc6a2c = r;
    g_exe_00cc6a30 = 0x20;
}

// FUNCTION: SpinTires.exe 0x00be5120 _FUN_00be5120 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc66b8
// RELOC: 0xb DIR32 _g_exe_00c09d3c
// RELOC: 0x11 DIR32 _g_exe_00cc66bc
// RELOC: 0x15 DIR32 _g_exe_00c09d4c
// RELOC: 0x1b DIR32 _g_exe_00cc66c0
// RELOC: 0x1f DIR32 _g_exe_007ca750
// RELOC: 0x25 DIR32 _g_exe_00cc66c4
// RELOC: 0x29 DIR32 _g_exe_007ca770
// RELOC: 0x2e DIR32 _g_exe_00cc66c8
// RELOC: 0x34 DIR32 _g_exe_00cc66cc
extern "C" void FUN_00be5120() {
    u32 r = FUN_007ca780();
    g_exe_00cc66b8 = (u32)&g_exe_00c09d3c;
    g_exe_00cc66bc = (u32)&g_exe_00c09d4c;
    g_exe_00cc66c0 = (u32)FUN_007ca750;
    g_exe_00cc66c4 = (u32)FUN_007ca770;
    g_exe_00cc66c8 = r;
    g_exe_00cc66cc = 0x60;
}

// FUNCTION: SpinTires.exe 0x00be51a0 _FUN_00be51a0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6208
// RELOC: 0xb DIR32 _g_exe_00c09d6c
// RELOC: 0x11 DIR32 _g_exe_00cc620c
// RELOC: 0x15 DIR32 _g_exe_00c09d80
// RELOC: 0x1b DIR32 _g_exe_00cc6210
// RELOC: 0x1f DIR32 _g_exe_007ca7b0
// RELOC: 0x25 DIR32 _g_exe_00cc6214
// RELOC: 0x29 DIR32 _g_exe_007ca7d0
// RELOC: 0x2e DIR32 _g_exe_00cc6218
// RELOC: 0x34 DIR32 _g_exe_00cc621c
extern "C" void FUN_00be51a0() {
    u32 r = FUN_007ca7e0();
    g_exe_00cc6208 = (u32)&g_exe_00c09d6c;
    g_exe_00cc620c = (u32)&g_exe_00c09d80;
    g_exe_00cc6210 = (u32)FUN_007ca7b0;
    g_exe_00cc6214 = (u32)FUN_007ca7d0;
    g_exe_00cc6218 = r;
    g_exe_00cc621c = 0x70;
}

// FUNCTION: SpinTires.exe 0x00be5220 _FUN_00be5220 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc69a4
// RELOC: 0xb DIR32 _g_exe_00c09dc0
// RELOC: 0x11 DIR32 _g_exe_00cc69a8
// RELOC: 0x15 DIR32 _g_exe_00c09dd4
// RELOC: 0x1b DIR32 _g_exe_00cc69ac
// RELOC: 0x1f DIR32 _g_exe_007ca810
// RELOC: 0x25 DIR32 _g_exe_00cc69b0
// RELOC: 0x29 DIR32 _g_exe_007ca830
// RELOC: 0x2e DIR32 _g_exe_00cc69b4
// RELOC: 0x34 DIR32 _g_exe_00cc69b8
extern "C" void FUN_00be5220() {
    u32 r = FUN_007ca840();
    g_exe_00cc69a4 = (u32)&g_exe_00c09dc0;
    g_exe_00cc69a8 = (u32)&g_exe_00c09dd4;
    g_exe_00cc69ac = (u32)FUN_007ca810;
    g_exe_00cc69b0 = (u32)FUN_007ca830;
    g_exe_00cc69b4 = r;
    g_exe_00cc69b8 = 0x40;
}

// FUNCTION: SpinTires.exe 0x00be5420 _FUN_00be5420 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6b14
// RELOC: 0xb DIR32 _g_exe_00c0dd00
// RELOC: 0x11 DIR32 _g_exe_00cc6b18
// RELOC: 0x15 DIR32 _g_exe_00c0dd20
// RELOC: 0x1b DIR32 _g_exe_00cc6b1c
// RELOC: 0x1f DIR32 _g_exe_007f8b60
// RELOC: 0x25 DIR32 _g_exe_00cc6b20
// RELOC: 0x29 DIR32 _g_exe_007f86d0
// RELOC: 0x2e DIR32 _g_exe_00cc6b24
// RELOC: 0x34 DIR32 _g_exe_00cc6b28
extern "C" void FUN_00be5420() {
    u32 r = FUN_007f8b70();
    g_exe_00cc6b14 = (u32)&g_exe_00c0dd00;
    g_exe_00cc6b18 = (u32)&g_exe_00c0dd20;
    g_exe_00cc6b1c = (u32)FUN_007f8b60;
    g_exe_00cc6b20 = (u32)FUN_007f86d0;
    g_exe_00cc6b24 = r;
    g_exe_00cc6b28 = 0x30;
}

// FUNCTION: SpinTires.exe 0x00be54f0 _FUN_00be54f0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6bbc
// RELOC: 0xb DIR32 _g_exe_00c0ddb8
// RELOC: 0x11 DIR32 _g_exe_00cc6bc0
// RELOC: 0x15 DIR32 _g_exe_00c0ddd0
// RELOC: 0x1b DIR32 _g_exe_00cc6bc4
// RELOC: 0x1f DIR32 _g_exe_007f8ca0
// RELOC: 0x25 DIR32 _g_exe_00cc6bc8
// RELOC: 0x29 DIR32 _g_exe_007f8720
// RELOC: 0x2e DIR32 _g_exe_00cc6bcc
// RELOC: 0x34 DIR32 _g_exe_00cc6bd0
extern "C" void FUN_00be54f0() {
    u32 r = FUN_007f8cb0();
    g_exe_00cc6bbc = (u32)&g_exe_00c0ddb8;
    g_exe_00cc6bc0 = (u32)&g_exe_00c0ddd0;
    g_exe_00cc6bc4 = (u32)FUN_007f8ca0;
    g_exe_00cc6bc8 = (u32)FUN_007f8720;
    g_exe_00cc6bcc = r;
    g_exe_00cc6bd0 = 0x18;
}

// FUNCTION: SpinTires.exe 0x00be5590 _FUN_00be5590 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6c34
// RELOC: 0xb DIR32 _g_exe_00c0ddf8
// RELOC: 0x11 DIR32 _g_exe_00cc6c38
// RELOC: 0x15 DIR32 _g_exe_00c0de1c
// RELOC: 0x1b DIR32 _g_exe_00cc6c3c
// RELOC: 0x1f DIR32 _g_exe_007f8b80
// RELOC: 0x25 DIR32 _g_exe_00cc6c40
// RELOC: 0x29 DIR32 _g_exe_007f8750
// RELOC: 0x2e DIR32 _g_exe_00cc6c44
// RELOC: 0x34 DIR32 _g_exe_00cc6c48
extern "C" void FUN_00be5590() {
    u32 r = FUN_007f8b90();
    g_exe_00cc6c34 = (u32)&g_exe_00c0ddf8;
    g_exe_00cc6c38 = (u32)&g_exe_00c0de1c;
    g_exe_00cc6c3c = (u32)FUN_007f8b80;
    g_exe_00cc6c40 = (u32)FUN_007f8750;
    g_exe_00cc6c44 = r;
    g_exe_00cc6c48 = 0x14;
}

// FUNCTION: SpinTires.exe 0x00be5600 _FUN_00be5600 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6c7c
// RELOC: 0xb DIR32 _g_exe_00c0de40
// RELOC: 0x11 DIR32 _g_exe_00cc6c80
// RELOC: 0x15 DIR32 _g_exe_00c0de64
// RELOC: 0x1b DIR32 _g_exe_00cc6c84
// RELOC: 0x1f DIR32 _g_exe_007f8ba0
// RELOC: 0x25 DIR32 _g_exe_00cc6c88
// RELOC: 0x29 DIR32 _g_exe_007f8770
// RELOC: 0x2e DIR32 _g_exe_00cc6c8c
// RELOC: 0x34 DIR32 _g_exe_00cc6c90
extern "C" void FUN_00be5600() {
    u32 r = FUN_007f8bb0();
    g_exe_00cc6c7c = (u32)&g_exe_00c0de40;
    g_exe_00cc6c80 = (u32)&g_exe_00c0de64;
    g_exe_00cc6c84 = (u32)FUN_007f8ba0;
    g_exe_00cc6c88 = (u32)FUN_007f8770;
    g_exe_00cc6c8c = r;
    g_exe_00cc6c90 = 0x18;
}

// FUNCTION: SpinTires.exe 0x00be56d0 _FUN_00be56d0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6d24
// RELOC: 0xb DIR32 _g_exe_00c0debc
// RELOC: 0x11 DIR32 _g_exe_00cc6d28
// RELOC: 0x15 DIR32 _g_exe_00c0ded4
// RELOC: 0x1b DIR32 _g_exe_00cc6d2c
// RELOC: 0x1f DIR32 _g_exe_007f8bc0
// RELOC: 0x25 DIR32 _g_exe_00cc6d30
// RELOC: 0x29 DIR32 _g_exe_007f87b0
// RELOC: 0x2e DIR32 _g_exe_00cc6d34
// RELOC: 0x34 DIR32 _g_exe_00cc6d38
extern "C" void FUN_00be56d0() {
    u32 r = FUN_007f8bd0();
    g_exe_00cc6d24 = (u32)&g_exe_00c0debc;
    g_exe_00cc6d28 = (u32)&g_exe_00c0ded4;
    g_exe_00cc6d2c = (u32)FUN_007f8bc0;
    g_exe_00cc6d30 = (u32)FUN_007f87b0;
    g_exe_00cc6d34 = r;
    g_exe_00cc6d38 = 0x30;
}

// FUNCTION: SpinTires.exe 0x00be5830 _FUN_00be5830 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6e5c
// RELOC: 0xb DIR32 _g_exe_00c0e028
// RELOC: 0x11 DIR32 _g_exe_00cc6e60
// RELOC: 0x15 DIR32 _g_exe_00c0e04c
// RELOC: 0x1b DIR32 _g_exe_00cc6e64
// RELOC: 0x1f DIR32 _g_exe_007f8cc0
// RELOC: 0x25 DIR32 _g_exe_00cc6e68
// RELOC: 0x29 DIR32 _g_exe_007f8860
// RELOC: 0x2e DIR32 _g_exe_00cc6e6c
// RELOC: 0x34 DIR32 _g_exe_00cc6e70
extern "C" void FUN_00be5830() {
    u32 r = FUN_007f8cd0();
    g_exe_00cc6e5c = (u32)&g_exe_00c0e028;
    g_exe_00cc6e60 = (u32)&g_exe_00c0e04c;
    g_exe_00cc6e64 = (u32)FUN_007f8cc0;
    g_exe_00cc6e68 = (u32)FUN_007f8860;
    g_exe_00cc6e6c = r;
    g_exe_00cc6e70 = 0x18;
}

// FUNCTION: SpinTires.exe 0x00be58a0 _FUN_00be58a0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6ea4
// RELOC: 0xb DIR32 _g_exe_00c0e074
// RELOC: 0x11 DIR32 _g_exe_00cc6ea8
// RELOC: 0x15 DIR32 _g_exe_00c0e094
// RELOC: 0x1b DIR32 _g_exe_00cc6eac
// RELOC: 0x1f DIR32 _g_exe_007f8ce0
// RELOC: 0x25 DIR32 _g_exe_00cc6eb0
// RELOC: 0x29 DIR32 _g_exe_007f8880
// RELOC: 0x2e DIR32 _g_exe_00cc6eb4
// RELOC: 0x34 DIR32 _g_exe_00cc6eb8
extern "C" void FUN_00be58a0() {
    u32 r = FUN_007f8cf0();
    g_exe_00cc6ea4 = (u32)&g_exe_00c0e074;
    g_exe_00cc6ea8 = (u32)&g_exe_00c0e094;
    g_exe_00cc6eac = (u32)FUN_007f8ce0;
    g_exe_00cc6eb0 = (u32)FUN_007f8880;
    g_exe_00cc6eb4 = r;
    g_exe_00cc6eb8 = 0x14;
}

// FUNCTION: SpinTires.exe 0x00be5910 _FUN_00be5910 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6eec
// RELOC: 0xb DIR32 _g_exe_00c0e0b4
// RELOC: 0x11 DIR32 _g_exe_00cc6ef0
// RELOC: 0x15 DIR32 _g_exe_00c0e0d8
// RELOC: 0x1b DIR32 _g_exe_00cc6ef4
// RELOC: 0x1f DIR32 _g_exe_007f8d00
// RELOC: 0x25 DIR32 _g_exe_00cc6ef8
// RELOC: 0x29 DIR32 _g_exe_007f88a0
// RELOC: 0x2e DIR32 _g_exe_00cc6efc
// RELOC: 0x34 DIR32 _g_exe_00cc6f00
extern "C" void FUN_00be5910() {
    u32 r = FUN_007f8d10();
    g_exe_00cc6eec = (u32)&g_exe_00c0e0b4;
    g_exe_00cc6ef0 = (u32)&g_exe_00c0e0d8;
    g_exe_00cc6ef4 = (u32)FUN_007f8d00;
    g_exe_00cc6ef8 = (u32)FUN_007f88a0;
    g_exe_00cc6efc = r;
    g_exe_00cc6f00 = 0x18;
}

// FUNCTION: SpinTires.exe 0x00be59b0 _FUN_00be59b0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6f64
// RELOC: 0xb DIR32 _g_exe_00c0e11c
// RELOC: 0x11 DIR32 _g_exe_00cc6f68
// RELOC: 0x15 DIR32 _g_exe_00c0e130
// RELOC: 0x1b DIR32 _g_exe_00cc6f6c
// RELOC: 0x1f DIR32 _g_exe_007f8d20
// RELOC: 0x25 DIR32 _g_exe_00cc6f70
// RELOC: 0x29 DIR32 _g_exe_007f88d0
// RELOC: 0x2e DIR32 _g_exe_00cc6f74
// RELOC: 0x34 DIR32 _g_exe_00cc6f78
extern "C" void FUN_00be59b0() {
    u32 r = FUN_007f8d30();
    g_exe_00cc6f64 = (u32)&g_exe_00c0e11c;
    g_exe_00cc6f68 = (u32)&g_exe_00c0e130;
    g_exe_00cc6f6c = (u32)FUN_007f8d20;
    g_exe_00cc6f70 = (u32)FUN_007f88d0;
    g_exe_00cc6f74 = r;
    g_exe_00cc6f78 = 0x14;
}

// FUNCTION: SpinTires.exe 0x00be5a20 _FUN_00be5a20 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc6fac
// RELOC: 0xb DIR32 _g_exe_00c0e144
// RELOC: 0x11 DIR32 _g_exe_00cc6fb0
// RELOC: 0x15 DIR32 _g_exe_00c0e160
// RELOC: 0x1b DIR32 _g_exe_00cc6fb4
// RELOC: 0x1f DIR32 _g_exe_007f8d40
// RELOC: 0x25 DIR32 _g_exe_00cc6fb8
// RELOC: 0x29 DIR32 _g_exe_007f88f0
// RELOC: 0x2e DIR32 _g_exe_00cc6fbc
// RELOC: 0x34 DIR32 _g_exe_00cc6fc0
extern "C" void FUN_00be5a20() {
    u32 r = FUN_007f8d50();
    g_exe_00cc6fac = (u32)&g_exe_00c0e144;
    g_exe_00cc6fb0 = (u32)&g_exe_00c0e160;
    g_exe_00cc6fb4 = (u32)FUN_007f8d40;
    g_exe_00cc6fb8 = (u32)FUN_007f88f0;
    g_exe_00cc6fbc = r;
    g_exe_00cc6fc0 = 0x1c;
}

// FUNCTION: SpinTires.exe 0x00be5af0 _FUN_00be5af0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc7054
// RELOC: 0xb DIR32 _g_exe_00c0e20c
// RELOC: 0x11 DIR32 _g_exe_00cc7058
// RELOC: 0x15 DIR32 _g_exe_00c0e228
// RELOC: 0x1b DIR32 _g_exe_00cc705c
// RELOC: 0x1f DIR32 _g_exe_007f8dd0
// RELOC: 0x25 DIR32 _g_exe_00cc7060
// RELOC: 0x29 DIR32 _g_exe_007f8940
// RELOC: 0x2e DIR32 _g_exe_00cc7064
// RELOC: 0x34 DIR32 _g_exe_00cc7068
extern "C" void FUN_00be5af0() {
    u32 r = FUN_007f8de0();
    g_exe_00cc7054 = (u32)&g_exe_00c0e20c;
    g_exe_00cc7058 = (u32)&g_exe_00c0e228;
    g_exe_00cc705c = (u32)FUN_007f8dd0;
    g_exe_00cc7060 = (u32)FUN_007f8940;
    g_exe_00cc7064 = r;
    g_exe_00cc7068 = 0x20;
}

// FUNCTION: SpinTires.exe 0x00be5bc0 _FUN_00be5bc0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc70fc
// RELOC: 0xb DIR32 _g_exe_00c0e2c4
// RELOC: 0x11 DIR32 _g_exe_00cc7100
// RELOC: 0x15 DIR32 _g_exe_00c0e2e4
// RELOC: 0x1b DIR32 _g_exe_00cc7104
// RELOC: 0x1f DIR32 _g_exe_007f8d60
// RELOC: 0x25 DIR32 _g_exe_00cc7108
// RELOC: 0x29 DIR32 _g_exe_007f8990
// RELOC: 0x2e DIR32 _g_exe_00cc710c
// RELOC: 0x34 DIR32 _g_exe_00cc7110
extern "C" void FUN_00be5bc0() {
    u32 r = FUN_007f8d70();
    g_exe_00cc70fc = (u32)&g_exe_00c0e2c4;
    g_exe_00cc7100 = (u32)&g_exe_00c0e2e4;
    g_exe_00cc7104 = (u32)FUN_007f8d60;
    g_exe_00cc7108 = (u32)FUN_007f8990;
    g_exe_00cc710c = r;
    g_exe_00cc7110 = 0x34;
}

// FUNCTION: SpinTires.exe 0x00be5c90 _FUN_00be5c90 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc71a4
// RELOC: 0xb DIR32 _g_exe_00c0e344
// RELOC: 0x11 DIR32 _g_exe_00cc71a8
// RELOC: 0x15 DIR32 _g_exe_00c0e358
// RELOC: 0x1b DIR32 _g_exe_00cc71ac
// RELOC: 0x1f DIR32 _g_exe_007f8df0
// RELOC: 0x25 DIR32 _g_exe_00cc71b0
// RELOC: 0x29 DIR32 _g_exe_007f89e0
// RELOC: 0x2e DIR32 _g_exe_00cc71b4
// RELOC: 0x34 DIR32 _g_exe_00cc71b8
extern "C" void FUN_00be5c90() {
    u32 r = FUN_007f8e00();
    g_exe_00cc71a4 = (u32)&g_exe_00c0e344;
    g_exe_00cc71a8 = (u32)&g_exe_00c0e358;
    g_exe_00cc71ac = (u32)FUN_007f8df0;
    g_exe_00cc71b0 = (u32)FUN_007f89e0;
    g_exe_00cc71b4 = r;
    g_exe_00cc71b8 = 0x1c;
}

// FUNCTION: SpinTires.exe 0x00be5d00 _FUN_00be5d00 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc71ec
// RELOC: 0xb DIR32 _g_exe_00c0e36c
// RELOC: 0x11 DIR32 _g_exe_00cc71f0
// RELOC: 0x15 DIR32 _g_exe_00c0e380
// RELOC: 0x1b DIR32 _g_exe_00cc71f4
// RELOC: 0x1f DIR32 _g_exe_007f8e10
// RELOC: 0x25 DIR32 _g_exe_00cc71f8
// RELOC: 0x29 DIR32 _g_exe_007f8a00
// RELOC: 0x2e DIR32 _g_exe_00cc71fc
// RELOC: 0x34 DIR32 _g_exe_00cc7200
extern "C" void FUN_00be5d00() {
    u32 r = FUN_007f8e20();
    g_exe_00cc71ec = (u32)&g_exe_00c0e36c;
    g_exe_00cc71f0 = (u32)&g_exe_00c0e380;
    g_exe_00cc71f4 = (u32)FUN_007f8e10;
    g_exe_00cc71f8 = (u32)FUN_007f8a00;
    g_exe_00cc71fc = r;
    g_exe_00cc7200 = 0x1c;
}

// FUNCTION: SpinTires.exe 0x00be5d70 _FUN_00be5d70 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc7234
// RELOC: 0xb DIR32 _g_exe_00c0e394
// RELOC: 0x11 DIR32 _g_exe_00cc7238
// RELOC: 0x15 DIR32 _g_exe_00c0e3b4
// RELOC: 0x1b DIR32 _g_exe_00cc723c
// RELOC: 0x1f DIR32 _g_exe_007f8c00
// RELOC: 0x25 DIR32 _g_exe_00cc7240
// RELOC: 0x29 DIR32 _g_exe_007f8a20
// RELOC: 0x2e DIR32 _g_exe_00cc7244
// RELOC: 0x34 DIR32 _g_exe_00cc7248
extern "C" void FUN_00be5d70() {
    u32 r = FUN_007f8c10();
    g_exe_00cc7234 = (u32)&g_exe_00c0e394;
    g_exe_00cc7238 = (u32)&g_exe_00c0e3b4;
    g_exe_00cc723c = (u32)FUN_007f8c00;
    g_exe_00cc7240 = (u32)FUN_007f8a20;
    g_exe_00cc7244 = r;
    g_exe_00cc7248 = 0x14;
}

// FUNCTION: SpinTires.exe 0x00be5e40 _FUN_00be5e40 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc72dc
// RELOC: 0xb DIR32 _g_exe_00c0e450
// RELOC: 0x11 DIR32 _g_exe_00cc72e0
// RELOC: 0x15 DIR32 _g_exe_00c0e474
// RELOC: 0x1b DIR32 _g_exe_00cc72e4
// RELOC: 0x1f DIR32 _g_exe_007f8d80
// RELOC: 0x25 DIR32 _g_exe_00cc72e8
// RELOC: 0x29 DIR32 _g_exe_007f8a70
// RELOC: 0x2e DIR32 _g_exe_00cc72ec
// RELOC: 0x34 DIR32 _g_exe_00cc72f0
extern "C" void FUN_00be5e40() {
    u32 r = FUN_007f8dc0();
    g_exe_00cc72dc = (u32)&g_exe_00c0e450;
    g_exe_00cc72e0 = (u32)&g_exe_00c0e474;
    g_exe_00cc72e4 = (u32)FUN_007f8d80;
    g_exe_00cc72e8 = (u32)FUN_007f8a70;
    g_exe_00cc72ec = r;
    g_exe_00cc72f0 = 0x34;
}

// FUNCTION: SpinTires.exe 0x00be5eb0 _FUN_00be5eb0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc7324
// RELOC: 0xb DIR32 _g_exe_00c0e498
// RELOC: 0x11 DIR32 _g_exe_00cc7328
// RELOC: 0x15 DIR32 _g_exe_00c0e4b8
// RELOC: 0x1b DIR32 _g_exe_00cc732c
// RELOC: 0x1f DIR32 _g_exe_007f8c50
// RELOC: 0x25 DIR32 _g_exe_00cc7330
// RELOC: 0x29 DIR32 _g_exe_007f8a90
// RELOC: 0x2e DIR32 _g_exe_00cc7334
// RELOC: 0x34 DIR32 _g_exe_00cc7338
extern "C" void FUN_00be5eb0() {
    u32 r = FUN_007f8c90();
    g_exe_00cc7324 = (u32)&g_exe_00c0e498;
    g_exe_00cc7328 = (u32)&g_exe_00c0e4b8;
    g_exe_00cc732c = (u32)FUN_007f8c50;
    g_exe_00cc7330 = (u32)FUN_007f8a90;
    g_exe_00cc7334 = r;
    g_exe_00cc7338 = 0x24;
}

// FUNCTION: SpinTires.exe 0x00be5f20 _FUN_00be5f20 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc736c
// RELOC: 0xb DIR32 _g_exe_00c0e4d8
// RELOC: 0x11 DIR32 _g_exe_00cc7370
// RELOC: 0x15 DIR32 _g_exe_00c0e4f4
// RELOC: 0x1b DIR32 _g_exe_00cc7374
// RELOC: 0x1f DIR32 _g_exe_007f8c20
// RELOC: 0x25 DIR32 _g_exe_00cc7378
// RELOC: 0x29 DIR32 _g_exe_007f8ab0
// RELOC: 0x2e DIR32 _g_exe_00cc737c
// RELOC: 0x34 DIR32 _g_exe_00cc7380
extern "C" void FUN_00be5f20() {
    u32 r = FUN_007f8c40();
    g_exe_00cc736c = (u32)&g_exe_00c0e4d8;
    g_exe_00cc7370 = (u32)&g_exe_00c0e4f4;
    g_exe_00cc7374 = (u32)FUN_007f8c20;
    g_exe_00cc7378 = (u32)FUN_007f8ab0;
    g_exe_00cc737c = r;
    g_exe_00cc7380 = 0x10;
}

// FUNCTION: SpinTires.exe 0x00be6010 _FUN_00be6010 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc7414
// RELOC: 0xb DIR32 _g_exe_00c0e574
// RELOC: 0x11 DIR32 _g_exe_00cc7418
// RELOC: 0x15 DIR32 _g_exe_00c0e584
// RELOC: 0x1b DIR32 _g_exe_00cc741c
// RELOC: 0x1f DIR32 _g_exe_007f8e30
// RELOC: 0x25 DIR32 _g_exe_00cc7420
// RELOC: 0x29 DIR32 _g_exe_007f8b00
// RELOC: 0x2e DIR32 _g_exe_00cc7424
// RELOC: 0x34 DIR32 _g_exe_00cc7428
extern "C" void FUN_00be6010() {
    u32 r = FUN_007f8e40();
    g_exe_00cc7414 = (u32)&g_exe_00c0e574;
    g_exe_00cc7418 = (u32)&g_exe_00c0e584;
    g_exe_00cc741c = (u32)FUN_007f8e30;
    g_exe_00cc7420 = (u32)FUN_007f8b00;
    g_exe_00cc7424 = r;
    g_exe_00cc7428 = 0x1a0;
}

// FUNCTION: SpinTires.exe 0x00be60c0 _FUN_00be60c0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc748c
// RELOC: 0xb DIR32 _g_exe_00c0a724
// RELOC: 0x11 DIR32 _g_exe_00cc7490
// RELOC: 0x15 DIR32 _g_exe_00c0e5d0
// RELOC: 0x1b DIR32 _g_exe_00cc7494
// RELOC: 0x1f DIR32 _g_exe_007f8e50
// RELOC: 0x25 DIR32 _g_exe_00cc7498
// RELOC: 0x29 DIR32 _g_exe_007f8b40
// RELOC: 0x2e DIR32 _g_exe_00cc749c
// RELOC: 0x34 DIR32 _g_exe_00cc74a0
extern "C" void FUN_00be60c0() {
    u32 r = FUN_007f8e80();
    g_exe_00cc748c = (u32)&g_exe_00c0a724;
    g_exe_00cc7490 = (u32)&g_exe_00c0e5d0;
    g_exe_00cc7494 = (u32)FUN_007f8e50;
    g_exe_00cc7498 = (u32)FUN_007f8b40;
    g_exe_00cc749c = r;
    g_exe_00cc74a0 = 0xd4;
}

// FUNCTION: SpinTires.exe 0x00be6130 _FUN_00be6130 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc74d4
// RELOC: 0xb DIR32 _g_exe_00c0e770
// RELOC: 0x11 DIR32 _g_exe_00cc74d8
// RELOC: 0x15 DIR32 _g_exe_00c0e784
// RELOC: 0x1b DIR32 _g_exe_00cc74dc
// RELOC: 0x1f DIR32 _g_exe_008075c0
// RELOC: 0x25 DIR32 _g_exe_00cc74e0
// RELOC: 0x29 DIR32 _g_exe_008075d0
// RELOC: 0x2e DIR32 _g_exe_00cc74e4
// RELOC: 0x34 DIR32 _g_exe_00cc74e8
extern "C" void FUN_00be6130() {
    u32 r = FUN_008075e0();
    g_exe_00cc74d4 = (u32)&g_exe_00c0e770;
    g_exe_00cc74d8 = (u32)&g_exe_00c0e784;
    g_exe_00cc74dc = (u32)FUN_008075c0;
    g_exe_00cc74e0 = (u32)FUN_008075d0;
    g_exe_00cc74e4 = r;
    g_exe_00cc74e8 = 0x8;
}

// FUNCTION: SpinTires.exe 0x00be64e0 _FUN_00be64e0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc784c
// RELOC: 0xb DIR32 _g_exe_00c0f724
// RELOC: 0x11 DIR32 _g_exe_00cc7850
// RELOC: 0x15 DIR32 _g_exe_00c0f738
// RELOC: 0x1b DIR32 _g_exe_00cc7854
// RELOC: 0x1f DIR32 _g_exe_00807830
// RELOC: 0x25 DIR32 _g_exe_00cc7858
// RELOC: 0x29 DIR32 _g_exe_00807850
// RELOC: 0x2e DIR32 _g_exe_00cc785c
// RELOC: 0x34 DIR32 _g_exe_00cc7860
extern "C" void FUN_00be64e0() {
    u32 r = FUN_00807860();
    g_exe_00cc784c = (u32)&g_exe_00c0f724;
    g_exe_00cc7850 = (u32)&g_exe_00c0f738;
    g_exe_00cc7854 = (u32)FUN_00807830;
    g_exe_00cc7858 = (u32)FUN_00807850;
    g_exe_00cc785c = r;
    g_exe_00cc7860 = 0x88;
}

// FUNCTION: SpinTires.exe 0x00be6550 _FUN_00be6550 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc7894
// RELOC: 0xb DIR32 _g_exe_00c0fb4c
// RELOC: 0x11 DIR32 _g_exe_00cc7898
// RELOC: 0x15 DIR32 _g_exe_00c0fb68
// RELOC: 0x1b DIR32 _g_exe_00cc789c
// RELOC: 0x1f DIR32 _g_exe_00809e40
// RELOC: 0x25 DIR32 _g_exe_00cc78a0
// RELOC: 0x29 DIR32 _g_exe_00809790
// RELOC: 0x2e DIR32 _g_exe_00cc78a4
// RELOC: 0x34 DIR32 _g_exe_00cc78a8
extern "C" void FUN_00be6550() {
    u32 r = FUN_00809e50();
    g_exe_00cc7894 = (u32)&g_exe_00c0fb4c;
    g_exe_00cc7898 = (u32)&g_exe_00c0fb68;
    g_exe_00cc789c = (u32)FUN_00809e40;
    g_exe_00cc78a0 = (u32)FUN_00809790;
    g_exe_00cc78a4 = r;
    g_exe_00cc78a8 = 0x40;
}

// FUNCTION: SpinTires.exe 0x00be6e40 _FUN_00be6e40 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc814c
// RELOC: 0xb DIR32 _g_exe_00c11cd4
// RELOC: 0x11 DIR32 _g_exe_00cc8150
// RELOC: 0x15 DIR32 _g_exe_00c11cf4
// RELOC: 0x1b DIR32 _g_exe_00cc8154
// RELOC: 0x1f DIR32 _g_exe_00892020
// RELOC: 0x25 DIR32 _g_exe_00cc8158
// RELOC: 0x29 DIR32 _g_exe_00891c00
// RELOC: 0x2e DIR32 _g_exe_00cc815c
// RELOC: 0x34 DIR32 _g_exe_00cc8160
extern "C" void FUN_00be6e40() {
    u32 r = FUN_00892030();
    g_exe_00cc814c = (u32)&g_exe_00c11cd4;
    g_exe_00cc8150 = (u32)&g_exe_00c11cf4;
    g_exe_00cc8154 = (u32)FUN_00892020;
    g_exe_00cc8158 = (u32)FUN_00891c00;
    g_exe_00cc815c = r;
    g_exe_00cc8160 = 0x80;
}

// FUNCTION: SpinTires.exe 0x00be6ec0 _FUN_00be6ec0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc8194
// RELOC: 0xb DIR32 _g_exe_00c11d14
// RELOC: 0x11 DIR32 _g_exe_00cc8198
// RELOC: 0x15 DIR32 _g_exe_00c11d34
// RELOC: 0x1b DIR32 _g_exe_00cc819c
// RELOC: 0x1f DIR32 _g_exe_00892040
// RELOC: 0x25 DIR32 _g_exe_00cc81a0
// RELOC: 0x29 DIR32 _g_exe_00891c20
// RELOC: 0x2e DIR32 _g_exe_00cc81a4
// RELOC: 0x34 DIR32 _g_exe_00cc81a8
extern "C" void FUN_00be6ec0() {
    u32 r = FUN_00892050();
    g_exe_00cc8194 = (u32)&g_exe_00c11d14;
    g_exe_00cc8198 = (u32)&g_exe_00c11d34;
    g_exe_00cc819c = (u32)FUN_00892040;
    g_exe_00cc81a0 = (u32)FUN_00891c20;
    g_exe_00cc81a4 = r;
    g_exe_00cc81a8 = 0x90;
}

// FUNCTION: SpinTires.exe 0x00be6f30 _FUN_00be6f30 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc81dc
// RELOC: 0xb DIR32 _g_exe_00c11d54
// RELOC: 0x11 DIR32 _g_exe_00cc81e0
// RELOC: 0x15 DIR32 _g_exe_00c11d68
// RELOC: 0x1b DIR32 _g_exe_00cc81e4
// RELOC: 0x1f DIR32 _g_exe_00892060
// RELOC: 0x25 DIR32 _g_exe_00cc81e8
// RELOC: 0x29 DIR32 _g_exe_00891c40
// RELOC: 0x2e DIR32 _g_exe_00cc81ec
// RELOC: 0x34 DIR32 _g_exe_00cc81f0
extern "C" void FUN_00be6f30() {
    u32 r = FUN_00892070();
    g_exe_00cc81dc = (u32)&g_exe_00c11d54;
    g_exe_00cc81e0 = (u32)&g_exe_00c11d68;
    g_exe_00cc81e4 = (u32)FUN_00892060;
    g_exe_00cc81e8 = (u32)FUN_00891c40;
    g_exe_00cc81ec = r;
    g_exe_00cc81f0 = 0x54;
}

// FUNCTION: SpinTires.exe 0x00be6ff0 _FUN_00be6ff0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc8254
// RELOC: 0xb DIR32 _g_exe_00c11dcc
// RELOC: 0x11 DIR32 _g_exe_00cc8258
// RELOC: 0x15 DIR32 _g_exe_00c11de8
// RELOC: 0x1b DIR32 _g_exe_00cc825c
// RELOC: 0x1f DIR32 _g_exe_00892080
// RELOC: 0x25 DIR32 _g_exe_00cc8260
// RELOC: 0x29 DIR32 _g_exe_00891c80
// RELOC: 0x2e DIR32 _g_exe_00cc8264
// RELOC: 0x34 DIR32 _g_exe_00cc8268
extern "C" void FUN_00be6ff0() {
    u32 r = FUN_00892090();
    g_exe_00cc8254 = (u32)&g_exe_00c11dcc;
    g_exe_00cc8258 = (u32)&g_exe_00c11de8;
    g_exe_00cc825c = (u32)FUN_00892080;
    g_exe_00cc8260 = (u32)FUN_00891c80;
    g_exe_00cc8264 = r;
    g_exe_00cc8268 = 0x68;
}

// FUNCTION: SpinTires.exe 0x00be7070 _FUN_00be7070 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc829c
// RELOC: 0xb DIR32 _g_exe_00c11e38
// RELOC: 0x11 DIR32 _g_exe_00cc82a0
// RELOC: 0x15 DIR32 _g_exe_00c11e4c
// RELOC: 0x1b DIR32 _g_exe_00cc82a4
// RELOC: 0x1f DIR32 _g_exe_00892000
// RELOC: 0x25 DIR32 _g_exe_00cc82a8
// RELOC: 0x29 DIR32 _g_exe_00891ca0
// RELOC: 0x2e DIR32 _g_exe_00cc82ac
// RELOC: 0x34 DIR32 _g_exe_00cc82b0
extern "C" void FUN_00be7070() {
    u32 r = FUN_00892010();
    g_exe_00cc829c = (u32)&g_exe_00c11e38;
    g_exe_00cc82a0 = (u32)&g_exe_00c11e4c;
    g_exe_00cc82a4 = (u32)FUN_00892000;
    g_exe_00cc82a8 = (u32)FUN_00891ca0;
    g_exe_00cc82ac = r;
    g_exe_00cc82b0 = 0x34;
}

// FUNCTION: SpinTires.exe 0x00be7140 _FUN_00be7140 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc8344
// RELOC: 0xb DIR32 _g_exe_00c11ee8
// RELOC: 0x11 DIR32 _g_exe_00cc8348
// RELOC: 0x15 DIR32 _g_exe_00c11f00
// RELOC: 0x1b DIR32 _g_exe_00cc834c
// RELOC: 0x1f DIR32 _g_exe_008920b0
// RELOC: 0x25 DIR32 _g_exe_00cc8350
// RELOC: 0x29 DIR32 _g_exe_00891cf0
// RELOC: 0x2e DIR32 _g_exe_00cc8354
// RELOC: 0x34 DIR32 _g_exe_00cc8358
extern "C" void FUN_00be7140() {
    u32 r = FUN_008920c0();
    g_exe_00cc8344 = (u32)&g_exe_00c11ee8;
    g_exe_00cc8348 = (u32)&g_exe_00c11f00;
    g_exe_00cc834c = (u32)FUN_008920b0;
    g_exe_00cc8350 = (u32)FUN_00891cf0;
    g_exe_00cc8354 = r;
    g_exe_00cc8358 = 0x68;
}

// FUNCTION: SpinTires.exe 0x00be7240 _FUN_00be7240 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc83ec
// RELOC: 0xb DIR32 _g_exe_00c11fb8
// RELOC: 0x11 DIR32 _g_exe_00cc83f0
// RELOC: 0x15 DIR32 _g_exe_00c11fcc
// RELOC: 0x1b DIR32 _g_exe_00cc83f4
// RELOC: 0x1f DIR32 _g_exe_008920f0
// RELOC: 0x25 DIR32 _g_exe_00cc83f8
// RELOC: 0x29 DIR32 _g_exe_00891d30
// RELOC: 0x2e DIR32 _g_exe_00cc83fc
// RELOC: 0x34 DIR32 _g_exe_00cc8400
extern "C" void FUN_00be7240() {
    u32 r = FUN_00892100();
    g_exe_00cc83ec = (u32)&g_exe_00c11fb8;
    g_exe_00cc83f0 = (u32)&g_exe_00c11fcc;
    g_exe_00cc83f4 = (u32)FUN_008920f0;
    g_exe_00cc83f8 = (u32)FUN_00891d30;
    g_exe_00cc83fc = r;
    g_exe_00cc8400 = 0x44;
}

// FUNCTION: SpinTires.exe 0x00be72b0 _FUN_00be72b0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc8434
// RELOC: 0xb DIR32 _g_exe_00c11fe4
// RELOC: 0x11 DIR32 _g_exe_00cc8438
// RELOC: 0x15 DIR32 _g_exe_00c11ff4
// RELOC: 0x1b DIR32 _g_exe_00cc843c
// RELOC: 0x1f DIR32 _g_exe_00891f10
// RELOC: 0x25 DIR32 _g_exe_00cc8440
// RELOC: 0x29 DIR32 _g_exe_00891d50
// RELOC: 0x2e DIR32 _g_exe_00cc8444
// RELOC: 0x34 DIR32 _g_exe_00cc8448
extern "C" void FUN_00be72b0() {
    u32 r = FUN_00891f20();
    g_exe_00cc8434 = (u32)&g_exe_00c11fe4;
    g_exe_00cc8438 = (u32)&g_exe_00c11ff4;
    g_exe_00cc843c = (u32)FUN_00891f10;
    g_exe_00cc8440 = (u32)FUN_00891d50;
    g_exe_00cc8444 = r;
    g_exe_00cc8448 = 0x30;
}

// FUNCTION: SpinTires.exe 0x00be7320 _FUN_00be7320 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc847c
// RELOC: 0xb DIR32 _g_exe_00c12004
// RELOC: 0x11 DIR32 _g_exe_00cc8480
// RELOC: 0x15 DIR32 _g_exe_00c12018
// RELOC: 0x1b DIR32 _g_exe_00cc8484
// RELOC: 0x1f DIR32 _g_exe_00891f30
// RELOC: 0x25 DIR32 _g_exe_00cc8488
// RELOC: 0x29 DIR32 _g_exe_00891d70
// RELOC: 0x2e DIR32 _g_exe_00cc848c
// RELOC: 0x34 DIR32 _g_exe_00cc8490
extern "C" void FUN_00be7320() {
    u32 r = FUN_00891f40();
    g_exe_00cc847c = (u32)&g_exe_00c12004;
    g_exe_00cc8480 = (u32)&g_exe_00c12018;
    g_exe_00cc8484 = (u32)FUN_00891f30;
    g_exe_00cc8488 = (u32)FUN_00891d70;
    g_exe_00cc848c = r;
    g_exe_00cc8490 = 0x40;
}

// FUNCTION: SpinTires.exe 0x00be73a0 _FUN_00be73a0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc84c4
// RELOC: 0xb DIR32 _g_exe_00c1202c
// RELOC: 0x11 DIR32 _g_exe_00cc84c8
// RELOC: 0x15 DIR32 _g_exe_00c12050
// RELOC: 0x1b DIR32 _g_exe_00cc84cc
// RELOC: 0x1f DIR32 _g_exe_00892110
// RELOC: 0x25 DIR32 _g_exe_00cc84d0
// RELOC: 0x29 DIR32 _g_exe_00891d90
// RELOC: 0x2e DIR32 _g_exe_00cc84d4
// RELOC: 0x34 DIR32 _g_exe_00cc84d8
extern "C" void FUN_00be73a0() {
    u32 r = FUN_00892120();
    g_exe_00cc84c4 = (u32)&g_exe_00c1202c;
    g_exe_00cc84c8 = (u32)&g_exe_00c12050;
    g_exe_00cc84cc = (u32)FUN_00892110;
    g_exe_00cc84d0 = (u32)FUN_00891d90;
    g_exe_00cc84d4 = r;
    g_exe_00cc84d8 = 0x70;
}

// FUNCTION: SpinTires.exe 0x00be7420 _FUN_00be7420 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc850c
// RELOC: 0xb DIR32 _g_exe_00c12074
// RELOC: 0x11 DIR32 _g_exe_00cc8510
// RELOC: 0x15 DIR32 _g_exe_00c1208c
// RELOC: 0x1b DIR32 _g_exe_00cc8514
// RELOC: 0x1f DIR32 _g_exe_00892130
// RELOC: 0x25 DIR32 _g_exe_00cc8518
// RELOC: 0x29 DIR32 _g_exe_00891db0
// RELOC: 0x2e DIR32 _g_exe_00cc851c
// RELOC: 0x34 DIR32 _g_exe_00cc8520
extern "C" void FUN_00be7420() {
    u32 r = FUN_00892140();
    g_exe_00cc850c = (u32)&g_exe_00c12074;
    g_exe_00cc8510 = (u32)&g_exe_00c1208c;
    g_exe_00cc8514 = (u32)FUN_00892130;
    g_exe_00cc8518 = (u32)FUN_00891db0;
    g_exe_00cc851c = r;
    g_exe_00cc8520 = 0x60;
}

// FUNCTION: SpinTires.exe 0x00be7490 _FUN_00be7490 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc8554
// RELOC: 0xb DIR32 _g_exe_00c120a8
// RELOC: 0x11 DIR32 _g_exe_00cc8558
// RELOC: 0x15 DIR32 _g_exe_00c120bc
// RELOC: 0x1b DIR32 _g_exe_00cc855c
// RELOC: 0x1f DIR32 _g_exe_00891f50
// RELOC: 0x25 DIR32 _g_exe_00cc8560
// RELOC: 0x29 DIR32 _g_exe_00891dd0
// RELOC: 0x2e DIR32 _g_exe_00cc8564
// RELOC: 0x34 DIR32 _g_exe_00cc8568
extern "C" void FUN_00be7490() {
    u32 r = FUN_00891f60();
    g_exe_00cc8554 = (u32)&g_exe_00c120a8;
    g_exe_00cc8558 = (u32)&g_exe_00c120bc;
    g_exe_00cc855c = (u32)FUN_00891f50;
    g_exe_00cc8560 = (u32)FUN_00891dd0;
    g_exe_00cc8564 = r;
    g_exe_00cc8568 = 0x50;
}

// FUNCTION: SpinTires.exe 0x00be7500 _FUN_00be7500 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc859c
// RELOC: 0xb DIR32 _g_exe_00c120d0
// RELOC: 0x11 DIR32 _g_exe_00cc85a0
// RELOC: 0x15 DIR32 _g_exe_00c120e0
// RELOC: 0x1b DIR32 _g_exe_00cc85a4
// RELOC: 0x1f DIR32 _g_exe_00891f70
// RELOC: 0x25 DIR32 _g_exe_00cc85a8
// RELOC: 0x29 DIR32 _g_exe_00891df0
// RELOC: 0x2e DIR32 _g_exe_00cc85ac
// RELOC: 0x34 DIR32 _g_exe_00cc85b0
extern "C" void FUN_00be7500() {
    u32 r = FUN_00891f80();
    g_exe_00cc859c = (u32)&g_exe_00c120d0;
    g_exe_00cc85a0 = (u32)&g_exe_00c120e0;
    g_exe_00cc85a4 = (u32)FUN_00891f70;
    g_exe_00cc85a8 = (u32)FUN_00891df0;
    g_exe_00cc85ac = r;
    g_exe_00cc85b0 = 0x1c;
}

// FUNCTION: SpinTires.exe 0x00be7570 _FUN_00be7570 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc85e4
// RELOC: 0xb DIR32 _g_exe_00c120f4
// RELOC: 0x11 DIR32 _g_exe_00cc85e8
// RELOC: 0x15 DIR32 _g_exe_00c12108
// RELOC: 0x1b DIR32 _g_exe_00cc85ec
// RELOC: 0x1f DIR32 _g_exe_00891f90
// RELOC: 0x25 DIR32 _g_exe_00cc85f0
// RELOC: 0x29 DIR32 _g_exe_00891e10
// RELOC: 0x2e DIR32 _g_exe_00cc85f4
// RELOC: 0x34 DIR32 _g_exe_00cc85f8
extern "C" void FUN_00be7570() {
    u32 r = FUN_00891fa0();
    g_exe_00cc85e4 = (u32)&g_exe_00c120f4;
    g_exe_00cc85e8 = (u32)&g_exe_00c12108;
    g_exe_00cc85ec = (u32)FUN_00891f90;
    g_exe_00cc85f0 = (u32)FUN_00891e10;
    g_exe_00cc85f4 = r;
    g_exe_00cc85f8 = 0x50;
}

// FUNCTION: SpinTires.exe 0x00be7620 _FUN_00be7620 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc865c
// RELOC: 0xb DIR32 _g_exe_00c12150
// RELOC: 0x11 DIR32 _g_exe_00cc8660
// RELOC: 0x15 DIR32 _g_exe_00c12160
// RELOC: 0x1b DIR32 _g_exe_00cc8664
// RELOC: 0x1f DIR32 _g_exe_00891fc0
// RELOC: 0x25 DIR32 _g_exe_00cc8668
// RELOC: 0x29 DIR32 _g_exe_00891e50
// RELOC: 0x2e DIR32 _g_exe_00cc866c
// RELOC: 0x34 DIR32 _g_exe_00cc8670
extern "C" void FUN_00be7620() {
    u32 r = FUN_00891fd0();
    g_exe_00cc865c = (u32)&g_exe_00c12150;
    g_exe_00cc8660 = (u32)&g_exe_00c12160;
    g_exe_00cc8664 = (u32)FUN_00891fc0;
    g_exe_00cc8668 = (u32)FUN_00891e50;
    g_exe_00cc866c = r;
    g_exe_00cc8670 = 0x1c;
}

// FUNCTION: SpinTires.exe 0x00be76c0 _FUN_00be76c0 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc86d4
// RELOC: 0xb DIR32 _g_exe_00c121a0
// RELOC: 0x11 DIR32 _g_exe_00cc86d8
// RELOC: 0x15 DIR32 _g_exe_00c121b0
// RELOC: 0x1b DIR32 _g_exe_00cc86dc
// RELOC: 0x1f DIR32 _g_exe_008921e0
// RELOC: 0x25 DIR32 _g_exe_00cc86e0
// RELOC: 0x29 DIR32 _g_exe_00891e80
// RELOC: 0x2e DIR32 _g_exe_00cc86e4
// RELOC: 0x34 DIR32 _g_exe_00cc86e8
extern "C" void FUN_00be76c0() {
    u32 r = FUN_008921f0();
    g_exe_00cc86d4 = (u32)&g_exe_00c121a0;
    g_exe_00cc86d8 = (u32)&g_exe_00c121b0;
    g_exe_00cc86dc = (u32)FUN_008921e0;
    g_exe_00cc86e0 = (u32)FUN_00891e80;
    g_exe_00cc86e4 = r;
    g_exe_00cc86e8 = 0x20;
}

// FUNCTION: SpinTires.exe 0x00be7740 _FUN_00be7740 size=61
// RELOC: 0x7 DIR32 _g_exe_00cc871c
// RELOC: 0xb DIR32 _g_exe_00c121c0
// RELOC: 0x11 DIR32 _g_exe_00cc8720
// RELOC: 0x15 DIR32 _g_exe_00c121cc
// RELOC: 0x1b DIR32 _g_exe_00cc8724
// RELOC: 0x1f DIR32 _g_exe_00891ea0
// RELOC: 0x25 DIR32 _g_exe_00cc8728
// RELOC: 0x29 DIR32 _g_exe_00891eb0
// RELOC: 0x2e DIR32 _g_exe_00cc872c
// RELOC: 0x34 DIR32 _g_exe_00cc8730
extern "C" void FUN_00be7740() {
    u32 r = FUN_00891ec0();
    g_exe_00cc871c = (u32)&g_exe_00c121c0;
    g_exe_00cc8720 = (u32)&g_exe_00c121cc;
    g_exe_00cc8724 = (u32)FUN_00891ea0;
    g_exe_00cc8728 = (u32)FUN_00891eb0;
    g_exe_00cc872c = r;
    g_exe_00cc8730 = 0x10;
}

// FUNCTION: SpinTires.exe 0x00be7aa0 _FUN_00be7aa0 size=61
// RELOC: 0x7 DIR32 _g_exe_00ccacdc
// RELOC: 0xb DIR32 _g_exe_00c1ec6c
// RELOC: 0x11 DIR32 _g_exe_00ccace0
// RELOC: 0x15 DIR32 _g_exe_00c1ec84
// RELOC: 0x1b DIR32 _g_exe_00ccace4
// RELOC: 0x1f DIR32 _g_exe_00925dc0
// RELOC: 0x25 DIR32 _g_exe_00ccace8
// RELOC: 0x29 DIR32 _g_exe_00925de0
// RELOC: 0x2e DIR32 _g_exe_00ccacec
// RELOC: 0x34 DIR32 _g_exe_00ccacf0
extern "C" void FUN_00be7aa0() {
    u32 r = FUN_00925df0();
    g_exe_00ccacdc = (u32)&g_exe_00c1ec6c;
    g_exe_00ccace0 = (u32)&g_exe_00c1ec84;
    g_exe_00ccace4 = (u32)FUN_00925dc0;
    g_exe_00ccace8 = (u32)FUN_00925de0;
    g_exe_00ccacec = r;
    g_exe_00ccacf0 = 0x48;
}

// FUNCTION: SpinTires.exe 0x00be7b10 _FUN_00be7b10 size=61
// RELOC: 0x7 DIR32 _g_exe_00ccad24
// RELOC: 0xb DIR32 _g_exe_00c1ec9c
// RELOC: 0x11 DIR32 _g_exe_00ccad28
// RELOC: 0x15 DIR32 _g_exe_00c1ecb0
// RELOC: 0x1b DIR32 _g_exe_00ccad2c
// RELOC: 0x1f DIR32 _g_exe_00925e20
// RELOC: 0x25 DIR32 _g_exe_00ccad30
// RELOC: 0x29 DIR32 _g_exe_00925e40
// RELOC: 0x2e DIR32 _g_exe_00ccad34
// RELOC: 0x34 DIR32 _g_exe_00ccad38
extern "C" void FUN_00be7b10() {
    u32 r = FUN_00925e50();
    g_exe_00ccad24 = (u32)&g_exe_00c1ec9c;
    g_exe_00ccad28 = (u32)&g_exe_00c1ecb0;
    g_exe_00ccad2c = (u32)FUN_00925e20;
    g_exe_00ccad30 = (u32)FUN_00925e40;
    g_exe_00ccad34 = r;
    g_exe_00ccad38 = 0x70;
}

// FUNCTION: SpinTires.exe 0x00be7b80 _FUN_00be7b80 size=61
// RELOC: 0x7 DIR32 _g_exe_00ccad6c
// RELOC: 0xb DIR32 _g_exe_00c1ecc4
// RELOC: 0x11 DIR32 _g_exe_00ccad70
// RELOC: 0x15 DIR32 _g_exe_00c1ecdc
// RELOC: 0x1b DIR32 _g_exe_00ccad74
// RELOC: 0x1f DIR32 _g_exe_00925e80
// RELOC: 0x25 DIR32 _g_exe_00ccad78
// RELOC: 0x29 DIR32 _g_exe_00925ea0
// RELOC: 0x2e DIR32 _g_exe_00ccad7c
// RELOC: 0x34 DIR32 _g_exe_00ccad80
extern "C" void FUN_00be7b80() {
    u32 r = FUN_00925eb0();
    g_exe_00ccad6c = (u32)&g_exe_00c1ecc4;
    g_exe_00ccad70 = (u32)&g_exe_00c1ecdc;
    g_exe_00ccad74 = (u32)FUN_00925e80;
    g_exe_00ccad78 = (u32)FUN_00925ea0;
    g_exe_00ccad7c = r;
    g_exe_00ccad80 = 0x60;
}

// FUNCTION: SpinTires.exe 0x00be7bf0 _FUN_00be7bf0 size=61
// RELOC: 0x7 DIR32 _g_exe_00ccadb4
// RELOC: 0xb DIR32 _g_exe_00c1ecf4
// RELOC: 0x11 DIR32 _g_exe_00ccadb8
// RELOC: 0x15 DIR32 _g_exe_00c1ed08
// RELOC: 0x1b DIR32 _g_exe_00ccadbc
// RELOC: 0x1f DIR32 _g_exe_00925ee0
// RELOC: 0x25 DIR32 _g_exe_00ccadc0
// RELOC: 0x29 DIR32 _g_exe_00925f00
// RELOC: 0x2e DIR32 _g_exe_00ccadc4
// RELOC: 0x34 DIR32 _g_exe_00ccadc8
extern "C" void FUN_00be7bf0() {
    u32 r = FUN_00925f10();
    g_exe_00ccadb4 = (u32)&g_exe_00c1ecf4;
    g_exe_00ccadb8 = (u32)&g_exe_00c1ed08;
    g_exe_00ccadbc = (u32)FUN_00925ee0;
    g_exe_00ccadc0 = (u32)FUN_00925f00;
    g_exe_00ccadc4 = r;
    g_exe_00ccadc8 = 0x30;
}

// FUNCTION: SpinTires.exe 0x00be7c90 _FUN_00be7c90 size=61
// RELOC: 0x7 DIR32 _g_exe_00ccadfc
// RELOC: 0xb DIR32 _g_exe_00c1ed48
// RELOC: 0x11 DIR32 _g_exe_00ccae00
// RELOC: 0x15 DIR32 _g_exe_00c1ed5c
// RELOC: 0x1b DIR32 _g_exe_00ccae04
// RELOC: 0x1f DIR32 _g_exe_009261a0
// RELOC: 0x25 DIR32 _g_exe_00ccae08
// RELOC: 0x29 DIR32 _g_exe_00925f40
// RELOC: 0x2e DIR32 _g_exe_00ccae0c
// RELOC: 0x34 DIR32 _g_exe_00ccae10
extern "C" void FUN_00be7c90() {
    u32 r = FUN_009261c0();
    g_exe_00ccadfc = (u32)&g_exe_00c1ed48;
    g_exe_00ccae00 = (u32)&g_exe_00c1ed5c;
    g_exe_00ccae04 = (u32)FUN_009261a0;
    g_exe_00ccae08 = (u32)FUN_00925f40;
    g_exe_00ccae0c = r;
    g_exe_00ccae10 = 0x20;
}

// FUNCTION: SpinTires.exe 0x00be7d10 _FUN_00be7d10 size=61
// RELOC: 0x7 DIR32 _g_exe_00ccae44
// RELOC: 0xb DIR32 _g_exe_00c1ed74
// RELOC: 0x11 DIR32 _g_exe_00ccae48
// RELOC: 0x15 DIR32 _g_exe_00c1ed90
// RELOC: 0x1b DIR32 _g_exe_00ccae4c
// RELOC: 0x1f DIR32 _g_exe_00925f60
// RELOC: 0x25 DIR32 _g_exe_00ccae50
// RELOC: 0x29 DIR32 _g_exe_00925f80
// RELOC: 0x2e DIR32 _g_exe_00ccae54
// RELOC: 0x34 DIR32 _g_exe_00ccae58
extern "C" void FUN_00be7d10() {
    u32 r = FUN_00925f90();
    g_exe_00ccae44 = (u32)&g_exe_00c1ed74;
    g_exe_00ccae48 = (u32)&g_exe_00c1ed90;
    g_exe_00ccae4c = (u32)FUN_00925f60;
    g_exe_00ccae50 = (u32)FUN_00925f80;
    g_exe_00ccae54 = r;
    g_exe_00ccae58 = 0x1a8;
}

// FUNCTION: SpinTires.exe 0x00be7e20 _FUN_00be7e20 size=61
// RELOC: 0x7 DIR32 _g_exe_00ccaf1c
// RELOC: 0xb DIR32 _g_exe_00c1ee98
// RELOC: 0x11 DIR32 _g_exe_00ccaf20
// RELOC: 0x15 DIR32 _g_exe_00c1eeb0
// RELOC: 0x1b DIR32 _g_exe_00ccaf24
// RELOC: 0x1f DIR32 _g_exe_00926010
// RELOC: 0x25 DIR32 _g_exe_00ccaf28
// RELOC: 0x29 DIR32 _g_exe_00926030
// RELOC: 0x2e DIR32 _g_exe_00ccaf2c
// RELOC: 0x34 DIR32 _g_exe_00ccaf30
extern "C" void FUN_00be7e20() {
    u32 r = FUN_00926040();
    g_exe_00ccaf1c = (u32)&g_exe_00c1ee98;
    g_exe_00ccaf20 = (u32)&g_exe_00c1eeb0;
    g_exe_00ccaf24 = (u32)FUN_00926010;
    g_exe_00ccaf28 = (u32)FUN_00926030;
    g_exe_00ccaf2c = r;
    g_exe_00ccaf30 = 0x144;
}

extern "C" u32 g_exe_00c16404;
extern "C" u8 g_exe_00ca74dd;

// FUNCTION: SpinTires.exe 0x00be79b0 _FUN_00be79b0 size=16
// RELOC: 0x2 DIR32 _g_exe_00c16404
// RELOC: 0xb DIR32 _g_exe_00ca74dd
extern "C" void FUN_00be79b0() { g_exe_00ca74dd = (g_exe_00c16404 == 1); }

extern "C" void __stdcall _eh_vector_destructor_iterator(void*, unsigned, int, void (*)());
extern "C" u8 g_exe_00ccd4c8[];
extern "C" void FUN_0040e800();

// FUNCTION: SpinTires.exe 0x00be84c0 _FUN_00be84c0 size=20
// RELOC: 0x1 DIR32 _FUN_0040e800
// RELOC: 0xa DIR32 _g_exe_00ccd4c8
// RELOC: 0xf REL32 __eh_vector_destructor_iterator@16
extern "C" void FUN_00be84c0() { _eh_vector_destructor_iterator(g_exe_00ccd4c8, 0x20, 2, FUN_0040e800); }

extern "C" u8 g_exe_00cce088[];
extern "C" u8 g_exe_00cce0e8[];
extern "C" u8 g_exe_00cce148[];
extern "C" u8 g_exe_00cce1a8[];
extern "C" u8 g_exe_00cce208[];
extern "C" void FUN_00461a60();
extern "C" void FUN_00461a70();
extern "C" void FUN_00461a80();
extern "C" void FUN_00461a90();
extern "C" void FUN_00461aa0();

// FUNCTION: SpinTires.exe 0x00be8cf0 _FUN_00be8cf0 size=20
// RELOC: 0x1 DIR32 _FUN_00461a60
// RELOC: 0xa DIR32 _g_exe_00cce088
// RELOC: 0xf REL32 __eh_vector_destructor_iterator@16
extern "C" void FUN_00be8cf0() { _eh_vector_destructor_iterator(g_exe_00cce088, 0x20, 3, FUN_00461a60); }

// FUNCTION: SpinTires.exe 0x00be8d10 _FUN_00be8d10 size=20
// RELOC: 0x1 DIR32 _FUN_00461a70
// RELOC: 0xa DIR32 _g_exe_00cce0e8
// RELOC: 0xf REL32 __eh_vector_destructor_iterator@16
extern "C" void FUN_00be8d10() { _eh_vector_destructor_iterator(g_exe_00cce0e8, 0x20, 3, FUN_00461a70); }

// FUNCTION: SpinTires.exe 0x00be8d30 _FUN_00be8d30 size=20
// RELOC: 0x1 DIR32 _FUN_00461a80
// RELOC: 0xa DIR32 _g_exe_00cce148
// RELOC: 0xf REL32 __eh_vector_destructor_iterator@16
extern "C" void FUN_00be8d30() { _eh_vector_destructor_iterator(g_exe_00cce148, 0x20, 3, FUN_00461a80); }

// FUNCTION: SpinTires.exe 0x00be8d50 _FUN_00be8d50 size=20
// RELOC: 0x1 DIR32 _FUN_00461a90
// RELOC: 0xa DIR32 _g_exe_00cce1a8
// RELOC: 0xf REL32 __eh_vector_destructor_iterator@16
extern "C" void FUN_00be8d50() { _eh_vector_destructor_iterator(g_exe_00cce1a8, 0x20, 3, FUN_00461a90); }

// FUNCTION: SpinTires.exe 0x00be8d70 _FUN_00be8d70 size=20
// RELOC: 0x1 DIR32 _FUN_00461aa0
// RELOC: 0xa DIR32 _g_exe_00cce208
// RELOC: 0xf REL32 __eh_vector_destructor_iterator@16
extern "C" void FUN_00be8d70() { _eh_vector_destructor_iterator(g_exe_00cce208, 0x20, 3, FUN_00461aa0); }

// === WAVE 31 EXACT-TWIN HARVEST (exe_bl) ===
extern "C" s32 g_EI_CB5220;  // 0x00cb5220
extern "C" s32 g_EI_CB5278;  // 0x00cb5278
extern "C" s32 g_EI_CB5334;  // 0x00cb5334
extern "C" s32 g_EI_CB53DC;  // 0x00cb53dc
extern "C" s32 g_EI_VtC535B0; // 0x00c535b0
extern "C" void __cdecl FUN_00a759f0(s32** slot);
extern "C" void __cdecl FUN_0053bd60();

#define W31_PURECALL_BODY(G)                    \
    s32* slot = 0;                              \
    (G) = (s32)&g_EI_VtC535B0;                  \
    slot = (s32*)&(G);                          \
    FUN_00a759f0(&slot);                        \
    FUN_0053bd60();

// FUNCTION: SpinTires.exe 0x00be9880 _FUN_00be9880 size=37
// RELOC: 0x7 DIR32 _g_EI_CB5220
// RELOC: 0xb DIR32 _g_EI_VtC535B0
// RELOC: 0x13 DIR32 _g_EI_CB5220
// RELOC: 0x18 REL32 _FUN_00a759f0
// RELOC: 0x1d REL32 _FUN_0053bd60
extern "C" void __cdecl FUN_00be9880() { W31_PURECALL_BODY(g_EI_CB5220) }

// FUNCTION: SpinTires.exe 0x00be9930 _FUN_00be9930 size=37
// RELOC: 0x7 DIR32 _g_EI_CB5278
// RELOC: 0xb DIR32 _g_EI_VtC535B0
// RELOC: 0x13 DIR32 _g_EI_CB5278
// RELOC: 0x18 REL32 _FUN_00a759f0
// RELOC: 0x1d REL32 _FUN_0053bd60
extern "C" void __cdecl FUN_00be9930() { W31_PURECALL_BODY(g_EI_CB5278) }

// FUNCTION: SpinTires.exe 0x00be9970 _FUN_00be9970 size=37
// RELOC: 0x7 DIR32 _g_EI_CB5334
// RELOC: 0xb DIR32 _g_EI_VtC535B0
// RELOC: 0x13 DIR32 _g_EI_CB5334
// RELOC: 0x18 REL32 _FUN_00a759f0
// RELOC: 0x1d REL32 _FUN_0053bd60
extern "C" void __cdecl FUN_00be9970() { W31_PURECALL_BODY(g_EI_CB5334) }

// FUNCTION: SpinTires.exe 0x00be99a0 _FUN_00be99a0 size=37
// RELOC: 0x7 DIR32 _g_EI_CB53DC
// RELOC: 0xb DIR32 _g_EI_VtC535B0
// RELOC: 0x13 DIR32 _g_EI_CB53DC
// RELOC: 0x18 REL32 _FUN_00a759f0
// RELOC: 0x1d REL32 _FUN_0053bd60
extern "C" void __cdecl FUN_00be99a0() { W31_PURECALL_BODY(g_EI_CB53DC) }

// === WAVE 38: remaining purecall globals (5 x 37 B) ===
extern "C" s32 g_EI_CB4D0C;       // 0x00cb4d0c
extern "C" s32 g_EI_CB5084;       // 0x00cb5084
extern "C" s32 g_EI_CB5790;       // 0x00cb5790
extern "C" s32 g_EI_CB5A94;       // 0x00cb5a94
extern "C" s32 g_EI_CB5B04;       // 0x00cb5b04
extern "C" s32 g_EI_VtC532F4;     // 0x00c532f4
extern "C" void __cdecl FUN_00a92530(s32** slot);
extern "C" void __cdecl FUN_0051a590();

#define W38_PURECALL_BODY(G, VT, C1, C2)        \
    s32* slot = 0;                              \
    (G) = (s32)&(VT);                           \
    slot = (s32*)&(G);                          \
    C1(&slot);                                  \
    C2();

// FUNCTION: SpinTires.exe 0x00be9680 _FUN_00be9680 size=37
// RELOC: 0x7 DIR32 _g_EI_CB4D0C
// RELOC: 0xb DIR32 _g_EI_VtC535B0
// RELOC: 0x13 DIR32 _g_EI_CB4D0C
// RELOC: 0x18 REL32 _FUN_00a759f0
// RELOC: 0x1d REL32 _FUN_0053bd60
extern "C" void __cdecl FUN_00be9680() { W38_PURECALL_BODY(g_EI_CB4D0C, g_EI_VtC535B0, FUN_00a759f0, FUN_0053bd60) }

// FUNCTION: SpinTires.exe 0x00be97e0 _FUN_00be97e0 size=37
// RELOC: 0x7 DIR32 _g_EI_CB5084
// RELOC: 0xb DIR32 _g_EI_VtC535B0
// RELOC: 0x13 DIR32 _g_EI_CB5084
// RELOC: 0x18 REL32 _FUN_00a759f0
// RELOC: 0x1d REL32 _FUN_0053bd60
extern "C" void __cdecl FUN_00be97e0() { W38_PURECALL_BODY(g_EI_CB5084, g_EI_VtC535B0, FUN_00a759f0, FUN_0053bd60) }

// FUNCTION: SpinTires.exe 0x00be9ba0 _FUN_00be9ba0 size=37
// RELOC: 0x7 DIR32 _g_EI_CB5790
// RELOC: 0xb DIR32 _g_EI_VtC532F4
// RELOC: 0x13 DIR32 _g_EI_CB5790
// RELOC: 0x18 REL32 _FUN_00a92530
// RELOC: 0x1d REL32 _FUN_0051a590
extern "C" void __cdecl FUN_00be9ba0() { W38_PURECALL_BODY(g_EI_CB5790, g_EI_VtC532F4, FUN_00a92530, FUN_0051a590) }

// FUNCTION: SpinTires.exe 0x00be9ed0 _FUN_00be9ed0 size=37
// RELOC: 0x7 DIR32 _g_EI_CB5A94
// RELOC: 0xb DIR32 _g_EI_VtC532F4
// RELOC: 0x13 DIR32 _g_EI_CB5A94
// RELOC: 0x18 REL32 _FUN_00a92530
// RELOC: 0x1d REL32 _FUN_0051a590
extern "C" void __cdecl FUN_00be9ed0() { W38_PURECALL_BODY(g_EI_CB5A94, g_EI_VtC532F4, FUN_00a92530, FUN_0051a590) }

// FUNCTION: SpinTires.exe 0x00be9f10 _FUN_00be9f10 size=37
// RELOC: 0x7 DIR32 _g_EI_CB5B04
// RELOC: 0xb DIR32 _g_EI_VtC532F4
// RELOC: 0x13 DIR32 _g_EI_CB5B04
// RELOC: 0x18 REL32 _FUN_00a92530
// RELOC: 0x1d REL32 _FUN_0051a590
extern "C" void __cdecl FUN_00be9f10() { W38_PURECALL_BODY(g_EI_CB5B04, g_EI_VtC532F4, FUN_00a92530, FUN_0051a590) }
#undef W38_PURECALL_BODY
