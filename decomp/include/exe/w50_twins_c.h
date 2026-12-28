// SpinTires.exe 0x00a00000..0x00bfa200 shape-twin candidates, block w50_twins_c.
#ifndef EXE_W50_TWINS_C_H
#define EXE_W50_TWINS_C_H

typedef unsigned char u8;

// Global pointer whose first byte is read by 0x00567de0 (exe_l, MATCH).
extern "C" u8* g_exe_00ccc700;   // SpinTires.exe 0x00ccc700

// No-argument cleanup helper; LTCG custom-register ABI: `this` arrives in EAX
// (see the probe notes in w50_twins_c.cpp).
extern "C" void __cdecl FUN_00a41b00();
extern "C" void __cdecl FUN_00593f9a(void* p);

// Probes (documented walls, not claims):
extern "C" void __cdecl FUN_00a41ba0(void);
extern "C" void __cdecl FUN_00be9fb0(void);

#endif
