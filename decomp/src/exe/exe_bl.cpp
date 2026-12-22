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
