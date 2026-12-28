#include "exe/exe_bk.h"
#include <string.h>
#include <windows.h>
#include <string>
extern "C" void __cdecl FUN_00be84e0();
extern "C" void __cdecl FUN_00be8530();
extern "C" void __cdecl FUN_00be8bd0();
extern "C" void __cdecl FUN_00be8be0();
extern "C" void __cdecl FUN_00be8d90();
extern "C" void __cdecl FUN_00be9140();
extern "C" void __cdecl FUN_00be9150();
extern "C" void __cdecl FUN_00be9160();
extern "C" void __cdecl FUN_00be9240();
extern "C" void __cdecl FUN_00be9250();
extern "C" void __cdecl FUN_00be9380();
extern "C" void __cdecl FUN_00be93d0();
extern "C" void __cdecl FUN_00be9e80();
extern "C" void __cdecl FUN_00be9e90();
extern "C" void __cdecl FUN_00be9ea0();
extern "C" void __cdecl FUN_00be9eb0();
extern "C" void __cdecl FUN_00be9ec0();
extern "C" void __cdecl FUN_00be99e0();
extern "C" void __cdecl FUN_00be99f0();
extern "C" void __cdecl FUN_00bea000();
extern "C" void __cdecl FUN_00bea010();
extern "C" void __cdecl FUN_00bea050();
extern "C" void __cdecl FUN_00bea070();
extern "C" u32 __cdecl FUN_00595200();
extern "C" u32 __cdecl FUN_0059f1c0();
extern "C" u32 __cdecl FUN_0059f330();
extern "C" u32 __cdecl FUN_0059fb90();
extern "C" u32 __cdecl FUN_0059fd20();
extern "C" u32 __cdecl FUN_005c4230();
extern "C" u32 __cdecl FUN_005c4290();
extern "C" u32 __cdecl FUN_005c7c50();
extern "C" u32 __cdecl FUN_005c84a0();
extern "C" u32 __cdecl FUN_005c84c0();
extern "C" u32 __cdecl FUN_005c84e0();
extern "C" u32 __cdecl FUN_005c8500();
extern "C" u32 __cdecl FUN_005c8930();
extern "C" u32 __cdecl FUN_005c8520();
extern "C" u32 __cdecl FUN_005c87c0();
extern "C" u32 __cdecl FUN_005c8540();
extern "C" u32 __cdecl FUN_005c8560();
extern "C" u32 __cdecl FUN_005c8850();
extern "C" u32 __cdecl FUN_005c7e50();
extern "C" u32 __cdecl FUN_005c7ee0();
extern "C" u32 __cdecl FUN_005c8970();
extern "C" u32 __cdecl FUN_005c83f0();
extern "C" u32 __cdecl FUN_005c89d0();
extern "C" u32 __cdecl FUN_005c8590();
extern "C" u32 __cdecl FUN_005c8600();
extern "C" u32 __cdecl FUN_005c8050();
extern "C" u32 __cdecl FUN_005c80d0();
extern "C" u32 __cdecl FUN_005c8680();
extern "C" u32 __cdecl FUN_005c86d0();
extern "C" u32 __cdecl FUN_005c86f0();
extern "C" u32 __cdecl FUN_005c8710();
extern "C" u32 __cdecl FUN_005c8730();
extern "C" u32 __cdecl FUN_005c8750();
extern "C" u32 __cdecl FUN_005c8770();
extern "C" u32 __cdecl FUN_005c8790();
extern "C" u32 __cdecl FUN_005c8a30();
extern "C" u32 __cdecl FUN_005c8270();
extern "C" u32 __cdecl FUN_005c8870();
extern "C" u32 __cdecl FUN_005c8300();
extern "C" u32 __cdecl FUN_005c88b0();
extern "C" u32 __cdecl FUN_005c8a90();
extern "C" u32 __cdecl FUN_005c8900();
extern "C" u32 __cdecl FUN_0069be70();
extern "C" u32 __cdecl FUN_0069be90();
#include <stdlib.h>
extern "C" void __cdecl FUN_00be9f50();
extern "C" void __cdecl FUN_00be9fe0();
extern "C" void __cdecl FUN_00bea020();
extern "C" void __cdecl FUN_00bea030();
extern "C" void __cdecl FUN_00bea040();
extern "C" void __cdecl FUN_00bea060();
extern "C" void __cdecl FUN_00bea090();
extern "C" void __cdecl FUN_00415440();
extern "C" void __cdecl FUN_00be82e0();
extern "C" void __cdecl FUN_00410c30();
extern "C" void __cdecl FUN_00be8360();
extern "C" void __cdecl FUN_00416160();
extern "C" void __cdecl FUN_00be83f0();
extern "C" void __cdecl FUN_004162c0();
extern "C" void __cdecl FUN_00be8430();
extern "C" void __stdcall FUN_00594020(int, int, int, int, int);
extern "C" void __cdecl FUN_00be84c0();
extern "C" void __cdecl FUN_00411570();
extern "C" void __cdecl FUN_00be84f0();
extern "C" void __cdecl FUN_00411890();
extern "C" void __cdecl FUN_00be8540();
extern "C" void __cdecl FUN_00411aa0();
extern "C" void __cdecl FUN_00be8580();
extern "C" void __cdecl FUN_00411cb0();
extern "C" void __cdecl FUN_00be85c0();
extern "C" void __cdecl FUN_00411ef0();
extern "C" void __cdecl FUN_00be8600();
extern "C" void __cdecl FUN_00412100();
extern "C" void __cdecl FUN_00be8640();
extern "C" void __cdecl FUN_00412310();
extern "C" void __cdecl FUN_00be8680();
extern "C" void __cdecl FUN_00412520();
extern "C" void __cdecl FUN_00be86c0();
extern "C" void __cdecl FUN_00412790();
extern "C" void __cdecl FUN_00be8780();
extern "C" void __cdecl FUN_00431fa0();
extern "C" void __cdecl FUN_00be8930();
extern "C" void __cdecl FUN_004321b0();
extern "C" void __cdecl FUN_00be8970();
extern "C" void __cdecl FUN_004323c0();
extern "C" void __cdecl FUN_00be89b0();
extern "C" void __cdecl FUN_00433f20();
extern "C" void __cdecl FUN_00be8a40();
extern "C" void __stdcall FUN_00a94a30(int, int, int, int, int);
extern "C" void __cdecl FUN_00be8c30();
extern "C" void __cdecl FUN_00be8c40();
extern "C" void __cdecl FUN_00be8c50();
extern "C" void __cdecl FUN_00be8c60();
extern "C" void __cdecl FUN_00450eb0();
extern "C" void __cdecl FUN_00be8cb0();
extern "C" void __cdecl FUN_00be8cf0();
extern "C" void __cdecl FUN_00be8d10();
extern "C" void __cdecl FUN_00be8d30();
extern "C" void __cdecl FUN_00be8d50();
extern "C" void __cdecl FUN_00be8d70();
extern "C" void __cdecl FUN_00468a80();
extern "C" void __cdecl FUN_00be8da0();
extern "C" void __cdecl FUN_004699c0();
extern "C" void __cdecl FUN_00be8de0();
extern "C" void __cdecl FUN_004743b0();
extern "C" void __cdecl FUN_00be9080();
extern "C" void __cdecl FUN_00480fe0();
extern "C" void __cdecl FUN_00be90c0();
extern "C" void __cdecl FUN_0048a740();
extern "C" void __cdecl FUN_00be9170();
extern "C" void __cdecl FUN_0048a950();
extern "C" void __cdecl FUN_00be91b0();
extern "C" void __cdecl FUN_0048ac90();
extern "C" void __cdecl FUN_00be91c0();
extern "C" void __cdecl FUN_0049b7a0();
extern "C" void __cdecl FUN_00be9200();
extern "C" void __cdecl FUN_004a6e60();
extern "C" void __cdecl FUN_00be92b0();
extern "C" void __cdecl FUN_004a7010();
extern "C" void __cdecl FUN_00be92f0();
extern "C" void __cdecl FUN_004a7310();
extern "C" void __cdecl FUN_00be9340();
extern "C" void __cdecl FUN_004a7850();
extern "C" void __cdecl FUN_00be9390();
extern "C" void __cdecl FUN_00be95b0();
extern "C" void __cdecl FUN_00be96c0();
extern "C" void __stdcall FUN_00416610(void*);
extern "C" void __cdecl FUN_00be96b0();
extern "C" void __cdecl FUN_00be9710();
extern "C" void __cdecl FUN_00be9720();
extern "C" void __cdecl FUN_00be97b0();
extern "C" void __cdecl FUN_00be97c0();
extern "C" void __cdecl FUN_00be97d0();
extern "C" void __cdecl FUN_00501360();
extern "C" void __cdecl FUN_00be9810();
extern "C" void __cdecl FUN_00be9850();
extern "C" void __cdecl FUN_00be9860();
extern "C" void __cdecl FUN_00be9870();
extern "C" void __cdecl FUN_005061e0();
extern "C" void __cdecl FUN_00be98b0();
extern "C" void __cdecl FUN_00506420();
extern "C" void __cdecl FUN_00be98f0();
extern "C" void __cdecl FUN_00be9960();
extern "C" void __cdecl FUN_00be99d0();
extern "C" void __cdecl FUN_00518460();
extern "C" void __cdecl FUN_00be9ad0();
extern "C" void __cdecl FUN_0051eee0();
extern "C" void __cdecl FUN_00be9b10();
extern "C" void __cdecl FUN_00be9d90();
extern "C" void __cdecl FUN_00be9da0();
extern "C" void __cdecl FUN_00be9db0();
extern "C" void __cdecl FUN_00548760();
extern "C" void __cdecl FUN_00be9e00();
extern "C" void __cdecl FUN_00548a00();
extern "C" void __cdecl FUN_00be9e40();
extern "C" void __cdecl FUN_00be9f00();
extern "C" void __cdecl FUN_00be9f40();


// ---------------------------------------------------------------------------
// Static-initialization guard stubs: clear bits of a guard word
// (`mov eax,[g]; and eax,~mask; mov [g],eax; ret`).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00bc26ba _FUN_00bc26ba size=14
// RELOC: 0x1 DIR32 _g_00ccf3ec
// RELOC: 0x9 DIR32 _g_00ccf3ec
extern "C" u32 __cdecl FUN_00bc26ba() {
    return g_00ccf3ec &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc2746 _FUN_00bc2746 size=14
// RELOC: 0x1 DIR32 _g_00ccf3f0
// RELOC: 0x9 DIR32 _g_00ccf3f0
extern "C" u32 __cdecl FUN_00bc2746() {
    return g_00ccf3f0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc27ac _FUN_00bc27ac size=14
// RELOC: 0x1 DIR32 _g_00ccf40c
// RELOC: 0x9 DIR32 _g_00ccf40c
extern "C" u32 __cdecl FUN_00bc27ac() {
    return g_00ccf40c &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc2def _FUN_00bc2def size=14
// RELOC: 0x1 DIR32 _g_00ccf454
// RELOC: 0x9 DIR32 _g_00ccf454
extern "C" u32 __cdecl FUN_00bc2def() {
    return g_00ccf454 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc2e4a _FUN_00bc2e4a size=14
// RELOC: 0x1 DIR32 _g_00ccf3f0
// RELOC: 0x9 DIR32 _g_00ccf3f0
extern "C" u32 __cdecl FUN_00bc2e4a() {
    return g_00ccf3f0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc33d9 _FUN_00bc33d9 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bc33d9() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc39d0 _FUN_00bc39d0 size=14
// RELOC: 0x1 DIR32 _g_00ccf4dc
// RELOC: 0x9 DIR32 _g_00ccf4dc
extern "C" u32 __cdecl FUN_00bc39d0() {
    return g_00ccf4dc &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc39de _FUN_00bc39de size=14
// RELOC: 0x1 DIR32 _g_00ccf4dc
// RELOC: 0x9 DIR32 _g_00ccf4dc
extern "C" u32 __cdecl FUN_00bc39de() {
    return g_00ccf4dc &= 0xfffffffdu;
}

// FUNCTION: SpinTires.exe 0x00bc39ec _FUN_00bc39ec size=14
// RELOC: 0x1 DIR32 _g_00ccf4dc
// RELOC: 0x9 DIR32 _g_00ccf4dc
extern "C" u32 __cdecl FUN_00bc39ec() {
    return g_00ccf4dc &= 0xfffffffbu;
}

// FUNCTION: SpinTires.exe 0x00bc3f16 _FUN_00bc3f16 size=14
// RELOC: 0x1 DIR32 _g_00ccf4fc
// RELOC: 0x9 DIR32 _g_00ccf4fc
extern "C" u32 __cdecl FUN_00bc3f16() {
    return g_00ccf4fc &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc45be _FUN_00bc45be size=14
// RELOC: 0x1 DIR32 _g_00ccf51c
// RELOC: 0x9 DIR32 _g_00ccf51c
extern "C" u32 __cdecl FUN_00bc45be() {
    return g_00ccf51c &= 0xfffffffdu;
}

// FUNCTION: SpinTires.exe 0x00bc4974 _FUN_00bc4974 size=14
// RELOC: 0x1 DIR32 _g_00ccf3ec
// RELOC: 0x9 DIR32 _g_00ccf3ec
extern "C" u32 __cdecl FUN_00bc4974() {
    return g_00ccf3ec &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc52f0 _FUN_00bc52f0 size=14
// RELOC: 0x1 DIR32 _g_00ccf568
// RELOC: 0x9 DIR32 _g_00ccf568
extern "C" u32 __cdecl FUN_00bc52f0() {
    return g_00ccf568 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc52fe _FUN_00bc52fe size=14
// RELOC: 0x1 DIR32 _g_00ccf568
// RELOC: 0x9 DIR32 _g_00ccf568
extern "C" u32 __cdecl FUN_00bc52fe() {
    return g_00ccf568 &= 0xfffffffdu;
}

// FUNCTION: SpinTires.exe 0x00bc530c _FUN_00bc530c size=14
// RELOC: 0x1 DIR32 _g_00ccf568
// RELOC: 0x9 DIR32 _g_00ccf568
extern "C" u32 __cdecl FUN_00bc530c() {
    return g_00ccf568 &= 0xfffffffbu;
}

// FUNCTION: SpinTires.exe 0x00bc5651 _FUN_00bc5651 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bc5651() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc64f9 _FUN_00bc64f9 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bc64f9() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc6889 _FUN_00bc6889 size=14
// RELOC: 0x1 DIR32 _g_00ccf5a0
// RELOC: 0x9 DIR32 _g_00ccf5a0
extern "C" u32 __cdecl FUN_00bc6889() {
    return g_00ccf5a0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc713b _FUN_00bc713b size=14
// RELOC: 0x1 DIR32 _g_00ccf5a0
// RELOC: 0x9 DIR32 _g_00ccf5a0
extern "C" u32 __cdecl FUN_00bc713b() {
    return g_00ccf5a0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc7180 _FUN_00bc7180 size=14
// RELOC: 0x1 DIR32 _g_00ccf5a0
// RELOC: 0x9 DIR32 _g_00ccf5a0
extern "C" u32 __cdecl FUN_00bc7180() {
    return g_00ccf5a0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc71ad _FUN_00bc71ad size=14
// RELOC: 0x1 DIR32 _g_00ccf5a0
// RELOC: 0x9 DIR32 _g_00ccf5a0
extern "C" u32 __cdecl FUN_00bc71ad() {
    return g_00ccf5a0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc763e _FUN_00bc763e size=14
// RELOC: 0x1 DIR32 _g_00ccf5a0
// RELOC: 0x9 DIR32 _g_00ccf5a0
extern "C" u32 __cdecl FUN_00bc763e() {
    return g_00ccf5a0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc7b5b _FUN_00bc7b5b size=14
// RELOC: 0x1 DIR32 _g_00ccf5a0
// RELOC: 0x9 DIR32 _g_00ccf5a0
extern "C" u32 __cdecl FUN_00bc7b5b() {
    return g_00ccf5a0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc7b69 _FUN_00bc7b69 size=14
// RELOC: 0x1 DIR32 _g_00ccf5a0
// RELOC: 0x9 DIR32 _g_00ccf5a0
extern "C" u32 __cdecl FUN_00bc7b69() {
    return g_00ccf5a0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc7ded _FUN_00bc7ded size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bc7ded() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc7e0f _FUN_00bc7e0f size=14
// RELOC: 0x1 DIR32 _g_00ccf658
// RELOC: 0x9 DIR32 _g_00ccf658
extern "C" u32 __cdecl FUN_00bc7e0f() {
    return g_00ccf658 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc7e27 _FUN_00bc7e27 size=14
// RELOC: 0x1 DIR32 _g_00ccf6bc
// RELOC: 0x9 DIR32 _g_00ccf6bc
extern "C" u32 __cdecl FUN_00bc7e27() {
    return g_00ccf6bc &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc7e35 _FUN_00bc7e35 size=14
// RELOC: 0x1 DIR32 _g_00ccf6bc
// RELOC: 0x9 DIR32 _g_00ccf6bc
extern "C" u32 __cdecl FUN_00bc7e35() {
    return g_00ccf6bc &= 0xfffffffdu;
}

// FUNCTION: SpinTires.exe 0x00bc7e43 _FUN_00bc7e43 size=14
// RELOC: 0x1 DIR32 _g_00ccf6bc
// RELOC: 0x9 DIR32 _g_00ccf6bc
extern "C" u32 __cdecl FUN_00bc7e43() {
    return g_00ccf6bc &= 0xfffffffbu;
}

// FUNCTION: SpinTires.exe 0x00bc7e5b _FUN_00bc7e5b size=14
// RELOC: 0x1 DIR32 _g_00ccf5a0
// RELOC: 0x9 DIR32 _g_00ccf5a0
extern "C" u32 __cdecl FUN_00bc7e5b() {
    return g_00ccf5a0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc7e73 _FUN_00bc7e73 size=14
// RELOC: 0x1 DIR32 _g_00ccf5a0
// RELOC: 0x9 DIR32 _g_00ccf5a0
extern "C" u32 __cdecl FUN_00bc7e73() {
    return g_00ccf5a0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc7e8b _FUN_00bc7e8b size=14
// RELOC: 0x1 DIR32 _g_00ccf5a0
// RELOC: 0x9 DIR32 _g_00ccf5a0
extern "C" u32 __cdecl FUN_00bc7e8b() {
    return g_00ccf5a0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc7ea3 _FUN_00bc7ea3 size=14
// RELOC: 0x1 DIR32 _g_00ccf5a0
// RELOC: 0x9 DIR32 _g_00ccf5a0
extern "C" u32 __cdecl FUN_00bc7ea3() {
    return g_00ccf5a0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc7ebb _FUN_00bc7ebb size=14
// RELOC: 0x1 DIR32 _g_00ccf5a0
// RELOC: 0x9 DIR32 _g_00ccf5a0
extern "C" u32 __cdecl FUN_00bc7ebb() {
    return g_00ccf5a0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc81c1 _FUN_00bc81c1 size=14
// RELOC: 0x1 DIR32 _g_00ccf6c0
// RELOC: 0x9 DIR32 _g_00ccf6c0
extern "C" u32 __cdecl FUN_00bc81c1() {
    return g_00ccf6c0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc84a2 _FUN_00bc84a2 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bc84a2() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc8702 _FUN_00bc8702 size=14
// RELOC: 0x1 DIR32 _g_00ccf6fc
// RELOC: 0x9 DIR32 _g_00ccf6fc
extern "C" u32 __cdecl FUN_00bc8702() {
    return g_00ccf6fc &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc9169 _FUN_00bc9169 size=14
// RELOC: 0x1 DIR32 _g_00ccf720
// RELOC: 0x9 DIR32 _g_00ccf720
extern "C" u32 __cdecl FUN_00bc9169() {
    return g_00ccf720 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc9598 _FUN_00bc9598 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bc9598() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bc95b0 _FUN_00bc95b0 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bc95b0() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcac87 _FUN_00bcac87 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bcac87() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcada4 _FUN_00bcada4 size=14
// RELOC: 0x1 DIR32 _g_00ccf5a0
// RELOC: 0x9 DIR32 _g_00ccf5a0
extern "C" u32 __cdecl FUN_00bcada4() {
    return g_00ccf5a0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcb7ff _FUN_00bcb7ff size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bcb7ff() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcd257 _FUN_00bcd257 size=14
// RELOC: 0x1 DIR32 _g_00ccf7f4
// RELOC: 0x9 DIR32 _g_00ccf7f4
extern "C" u32 __cdecl FUN_00bcd257() {
    return g_00ccf7f4 &= 0xffffffdfu;
}

// FUNCTION: SpinTires.exe 0x00bcd265 _FUN_00bcd265 size=14
// RELOC: 0x1 DIR32 _g_00ccf7f4
// RELOC: 0x9 DIR32 _g_00ccf7f4
extern "C" u32 __cdecl FUN_00bcd265() {
    return g_00ccf7f4 &= 0xffffffbfu;
}

// FUNCTION: SpinTires.exe 0x00bcd273 _FUN_00bcd273 size=16
// RELOC: 0x1 DIR32 _g_00ccf7f4
// RELOC: 0xb DIR32 _g_00ccf7f4
extern "C" u32 __cdecl FUN_00bcd273() {
    return g_00ccf7f4 &= 0xffffff7fu;
}

// FUNCTION: SpinTires.exe 0x00bcd299 _FUN_00bcd299 size=16
// RELOC: 0x1 DIR32 _g_00ccf7f4
// RELOC: 0xb DIR32 _g_00ccf7f4
extern "C" u32 __cdecl FUN_00bcd299() {
    return g_00ccf7f4 &= 0xfffffeffu;
}

// FUNCTION: SpinTires.exe 0x00bcd2a9 _FUN_00bcd2a9 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bcd2a9() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcd2c1 _FUN_00bcd2c1 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bcd2c1() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcd55d _FUN_00bcd55d size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bcd55d() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcd69c _FUN_00bcd69c size=14
// RELOC: 0x1 DIR32 _g_00ccf5a0
// RELOC: 0x9 DIR32 _g_00ccf5a0
extern "C" u32 __cdecl FUN_00bcd69c() {
    return g_00ccf5a0 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcd7d4 _FUN_00bcd7d4 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bcd7d4() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcd7ec _FUN_00bcd7ec size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bcd7ec() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcd97f _FUN_00bcd97f size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bcd97f() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcd997 _FUN_00bcd997 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bcd997() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcda29 _FUN_00bcda29 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bcda29() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcda41 _FUN_00bcda41 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bcda41() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcdb62 _FUN_00bcdb62 size=14
// RELOC: 0x1 DIR32 _g_00ccf7f8
// RELOC: 0x9 DIR32 _g_00ccf7f8
extern "C" u32 __cdecl FUN_00bcdb62() {
    return g_00ccf7f8 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcdb70 _FUN_00bcdb70 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bcdb70() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcdb88 _FUN_00bcdb88 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bcdb88() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcde98 _FUN_00bcde98 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bcde98() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bcdeb0 _FUN_00bcdeb0 size=14
// RELOC: 0x1 DIR32 _g_00ccf474
// RELOC: 0x9 DIR32 _g_00ccf474
extern "C" u32 __cdecl FUN_00bcdeb0() {
    return g_00ccf474 &= 0xfffffffeu;
}

// FUNCTION: SpinTires.exe 0x00bd3eb0 _FUN_00bd3eb0 size=14
// RELOC: 0x1 DIR32 _g_00ccf084
// RELOC: 0x9 DIR32 _g_00ccf084
extern "C" u32 __cdecl FUN_00bd3eb0() {
    return g_00ccf084 &= 0xfffffffeu;
}

// ---------------------------------------------------------------------------
// Dense table copies emitted by static initialization: each source word is
// loaded once and then stored to every destination that reuses it.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00bda8b0 _FUN_00bda8b0 size=45
extern "C" void __cdecl FUN_00bda8b0() {
    u32 t0_eax = g_00ccc794;
    u32 t1_ecx = g_00ccc798;
    g_00ccd57c = t0_eax;
    g_00ccd580 = t1_ecx;
    g_00ccd584 = t0_eax;
    g_00ccd588 = t1_ecx;
    g_00ccd58c = t0_eax;
    g_00ccd590 = t1_ecx;
}

// FUNCTION: SpinTires.exe 0x00bdab60 _FUN_00bdab60 size=35
extern "C" void __cdecl FUN_00bdab60() {
    u32 t0_eax = g_00cb3918;
    u32 t1_ecx = g_00cb391c;
    u32 t2_edx = g_00cb3920;
    g_00ccd6b4 = t0_eax;
    g_00ccd6b8 = t1_ecx;
    g_00ccd6bc = t2_edx;
}

// FUNCTION: SpinTires.exe 0x00bdab90 _FUN_00bdab90 size=35
extern "C" void __cdecl FUN_00bdab90() {
    u32 t0_eax = g_00cb3918;
    u32 t1_ecx = g_00cb391c;
    u32 t2_edx = g_00cb3920;
    g_00ccdce0 = t0_eax;
    g_00ccdce4 = t1_ecx;
    g_00ccdce8 = t2_edx;
}

// FUNCTION: SpinTires.exe 0x00bdabc0 _FUN_00bdabc0 size=35
extern "C" void __cdecl FUN_00bdabc0() {
    u32 t0_eax = g_00cb3918;
    u32 t1_ecx = g_00cb391c;
    u32 t2_edx = g_00cb3920;
    g_00ccdcec = t0_eax;
    g_00ccdcf0 = t1_ecx;
    g_00ccdcf4 = t2_edx;
}

// FUNCTION: SpinTires.exe 0x00bdacc0 _FUN_00bdacc0 size=23
extern "C" void __cdecl FUN_00bdacc0() {
    u32 t0_eax = g_00cb39d0;
    u32 t1_ecx = g_00cb39d4;
    g_00ccdd6c = t0_eax;
    g_00ccdd70 = t1_ecx;
}

// FUNCTION: SpinTires.exe 0x00bdace0 _FUN_00bdace0 size=23
extern "C" void __cdecl FUN_00bdace0() {
    u32 t0_eax = g_00cb39d0;
    u32 t1_ecx = g_00cb39d4;
    g_00ccdd74 = t0_eax;
    g_00ccdd78 = t1_ecx;
}

// FUNCTION: SpinTires.exe 0x00bdc030 _FUN_00bdc030 size=23
extern "C" void __cdecl FUN_00bdc030() {
    u32 t0_eax = g_00cadcf0;
    u32 t1_ecx = g_00cadcf4;
    g_00cb5ce8 = t0_eax;
    g_00cb5cec = t1_ecx;
}

// FUNCTION: SpinTires.exe 0x00bdc050 _FUN_00bdc050 size=23
extern "C" void __cdecl FUN_00bdc050() {
    u32 t0_eax = g_00cadcf0;
    u32 t1_ecx = g_00cadcf4;
    g_00cb5d08 = t0_eax;
    g_00cb5d0c = t1_ecx;
}

// FUNCTION: SpinTires.exe 0x00bdc070 _FUN_00bdc070 size=23
extern "C" void __cdecl FUN_00bdc070() {
    u32 t0_eax = g_00cadcf0;
    u32 t1_ecx = g_00cadcf4;
    g_00cb5c84 = t0_eax;
    g_00cb5c88 = t1_ecx;
}

// FUNCTION: SpinTires.exe 0x00bdc090 _FUN_00bdc090 size=23
extern "C" void __cdecl FUN_00bdc090() {
    u32 t0_eax = g_00cadcf0;
    u32 t1_ecx = g_00cadcf4;
    g_00cb5d50 = t0_eax;
    g_00cb5d54 = t1_ecx;
}

// FUNCTION: SpinTires.exe 0x00bdcaa0 _FUN_00bdcaa0 size=23
extern "C" void __cdecl FUN_00bdcaa0() {
    u32 t0_eax = g_00cce94c;
    u32 t1_ecx = g_00cce934;
    g_00cce958 = t0_eax;
    g_00cce954 = t1_ecx;
}

// FUNCTION: SpinTires.exe 0x00bdd290 _FUN_00bdd290 size=23
extern "C" void __cdecl FUN_00bdd290() {
    u32 t0_eax = g_00cccb38;
    u32 t1_ecx = g_00cccb3c;
    g_00ccebfc = t0_eax;
    g_00ccec00 = t1_ecx;
}

// FUNCTION: SpinTires.exe 0x00bdd850 _FUN_00bdd850 size=23
extern "C" void __cdecl FUN_00bdd850() {
    u32 t0_eax = g_00cccc08;
    u32 t1_ecx = g_00cccc0c;
    g_00ccedb8 = t0_eax;
    g_00ccedbc = t1_ecx;
}

// FUNCTION: SpinTires.exe 0x00bdd890 _FUN_00bdd890 size=91
extern "C" void __cdecl FUN_00bdd890() {
    u32 t0_eax = g_00c32c6c;
    u32 t1_ecx = g_00c32c70;
    u32 t2_edx = g_00c32c74;
    g_00cb5d58 = t0_eax;
    u32 t3_eax = g_00c32c78;
    g_00cb5d5c = t1_ecx;
    u32 t4_ecx = g_00c32c7c;
    g_00cb5d60 = t2_edx;
    u32 t5_edx = g_00c32c80;
    g_00cb5d64 = t3_eax;
    u32 t6_eax = g_00c32c84;
    g_00cb5d68 = t4_ecx;
    u32 t7_ecx = g_00c32c88;
    g_00cb5d6c = t5_edx;
    g_00cb5d70 = t6_eax;
    g_00cb5d74 = t7_ecx;
}

// FUNCTION: SpinTires.exe 0x00bdd8f0 _FUN_00bdd8f0 size=91
extern "C" void __cdecl FUN_00bdd8f0() {
    u32 t0_eax = g_00c32c6c;
    u32 t1_ecx = g_00c32c70;
    u32 t2_edx = g_00c32c74;
    g_00cb5d88 = t0_eax;
    u32 t3_eax = g_00c32c78;
    g_00cb5d8c = t1_ecx;
    u32 t4_ecx = g_00c32c7c;
    g_00cb5d90 = t2_edx;
    u32 t5_edx = g_00c32c80;
    g_00cb5d94 = t3_eax;
    u32 t6_eax = g_00c32c84;
    g_00cb5d98 = t4_ecx;
    u32 t7_ecx = g_00c32c88;
    g_00cb5d9c = t5_edx;
    g_00cb5da0 = t6_eax;
    g_00cb5da4 = t7_ecx;
}

// FUNCTION: SpinTires.exe 0x00bdd950 _FUN_00bdd950 size=137
extern "C" void __cdecl FUN_00bdd950() {
    u32 t0_eax = g_00cb5d88;
    u32 t1_ecx = g_00cb5d8c;
    u32 t2_edx = g_00cb5d90;
    g_00cb5dc0 = t0_eax;
    u32 t3_eax = g_00cb5d94;
    g_00cb5dc4 = t1_ecx;
    u32 t4_ecx = g_00cb5d98;
    g_00cb5dc8 = t2_edx;
    u32 t5_edx = g_00cb5d9c;
    g_00cb5dcc = t3_eax;
    u32 t6_eax = g_00cb5da0;
    g_00cb5dd0 = t4_ecx;
    u32 t7_ecx = g_00cb5da4;
    g_00cb5dd4 = t5_edx;
    u32 t8_edx = g_00cb5da8;
    g_00cb5dd8 = t6_eax;
    u32 t9_eax = g_00cb5dac;
    g_00cb5ddc = t7_ecx;
    u32 t10_ecx = g_00cb5db0;
    g_00cb5de0 = t8_edx;
    u32 t11_edx = g_00cb5db4;
    g_00cb5de4 = t9_eax;
    g_00cb5de8 = t10_ecx;
    g_00cb5dec = t11_edx;
}

// FUNCTION: SpinTires.exe 0x00bddb60 _FUN_00bddb60 size=23
extern "C" void __cdecl FUN_00bddb60() {
    u32 t0_eax = g_00cccc90;
    u32 t1_ecx = g_00cccc94;
    g_00cceec8 = t0_eax;
    g_00cceecc = t1_ecx;
}

// FUNCTION: SpinTires.exe 0x00bdddb0 _FUN_00bdddb0 size=21
// RELOC: 0xc DIR32 _g_00cc0be8
// RELOC: 0x10 DIR32 _g_00c9cf60
extern "C" void __cdecl FUN_00bdddb0() {
    u32 t0_eax = g_00cc0be8;
    g_00c9cf68 = t0_eax;
    g_00cc0be8 = (u32)&g_00c9cf60;
}

// FUNCTION: SpinTires.exe 0x00bde000 _FUN_00bde000 size=11
extern "C" void __cdecl FUN_00bde000() {
    u32 t0_eax = g_00c9d07c;
    g_00c9d438 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bde040 _FUN_00bde040 size=11
extern "C" void __cdecl FUN_00bde040() {
    u32 t0_eax = g_00c9d080;
    g_00c9d510 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bde080 _FUN_00bde080 size=11
extern "C" void __cdecl FUN_00bde080() {
    u32 t0_eax = g_00c9d084;
    g_00c9d528 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bde0c0 _FUN_00bde0c0 size=11
extern "C" void __cdecl FUN_00bde0c0() {
    u32 t0_eax = g_00c9d088;
    g_00c9d540 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bde100 _FUN_00bde100 size=11
extern "C" void __cdecl FUN_00bde100() {
    u32 t0_eax = g_00c9d08c;
    g_00c9d558 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bde170 _FUN_00bde170 size=11
extern "C" void __cdecl FUN_00bde170() {
    u32 t0_eax = g_00c9d090;
    g_00c9d570 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bde240 _FUN_00bde240 size=11
extern "C" void __cdecl FUN_00bde240() {
    u32 t0_eax = g_00c9d098;
    g_00c9d648 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bde2b0 _FUN_00bde2b0 size=11
extern "C" void __cdecl FUN_00bde2b0() {
    u32 t0_eax = g_00c9d09c;
    g_00c9d6c0 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bde2f0 _FUN_00bde2f0 size=26
extern "C" void __cdecl FUN_00bde2f0() {
    u32 t0_eax = g_00c9d0a0;
    g_00c9d720 = t0_eax;
    g_00c9d738 = t0_eax;
    u32 t1_eax = g_00c9d0a4;
    g_00c9d768 = t1_eax;
}

// FUNCTION: SpinTires.exe 0x00bde7a0 _FUN_00bde7a0 size=11
extern "C" void __cdecl FUN_00bde7a0() {
    u32 t0_eax = g_00c9d808;
    g_00c9d8c0 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bde7e0 _FUN_00bde7e0 size=11
extern "C" void __cdecl FUN_00bde7e0() {
    u32 t0_eax = g_00c9d0ac;
    g_00c9d968 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bde8a0 _FUN_00bde8a0 size=21
// RELOC: 0xc DIR32 _g_00cc0be8
// RELOC: 0x10 DIR32 _g_00c9dab0
extern "C" void __cdecl FUN_00bde8a0() {
    u32 t0_eax = g_00cc0be8;
    g_00c9dab8 = t0_eax;
    g_00cc0be8 = (u32)&g_00c9dab0;
}

// FUNCTION: SpinTires.exe 0x00bde8e0 _FUN_00bde8e0 size=21
// RELOC: 0xc DIR32 _g_00cc0be8
// RELOC: 0x10 DIR32 _g_00c9db38
extern "C" void __cdecl FUN_00bde8e0() {
    u32 t0_eax = g_00cc0be8;
    g_00c9db40 = t0_eax;
    g_00cc0be8 = (u32)&g_00c9db38;
}

// FUNCTION: SpinTires.exe 0x00bde900 _FUN_00bde900 size=21
// RELOC: 0xc DIR32 _g_00cc0be8
// RELOC: 0x10 DIR32 _g_00c9de50
extern "C" void __cdecl FUN_00bde900() {
    u32 t0_eax = g_00cc0be8;
    g_00c9de58 = t0_eax;
    g_00cc0be8 = (u32)&g_00c9de50;
}

// FUNCTION: SpinTires.exe 0x00bde920 _FUN_00bde920 size=21
// RELOC: 0xc DIR32 _g_00cc0be8
// RELOC: 0x10 DIR32 _g_00c9df68
extern "C" void __cdecl FUN_00bde920() {
    u32 t0_eax = g_00cc0be8;
    g_00c9df70 = t0_eax;
    g_00cc0be8 = (u32)&g_00c9df68;
}

// FUNCTION: SpinTires.exe 0x00bdeca0 _FUN_00bdeca0 size=11
extern "C" void __cdecl FUN_00bdeca0() {
    u32 t0_eax = g_00c9e498;
    g_00c9e5d0 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bded20 _FUN_00bded20 size=11
extern "C" void __cdecl FUN_00bded20() {
    u32 t0_eax = g_00c9e498;
    g_00c9e600 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bdee10 _FUN_00bdee10 size=11
extern "C" void __cdecl FUN_00bdee10() {
    u32 t0_eax = g_00c9e498;
    g_00c9e630 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bdf370 _FUN_00bdf370 size=11
extern "C" void __cdecl FUN_00bdf370() {
    u32 t0_eax = g_00c9e49c;
    g_00c9e648 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bdf400 _FUN_00bdf400 size=11
extern "C" void __cdecl FUN_00bdf400() {
    u32 t0_eax = g_00c9e4a0;
    g_00c9e6d8 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bdf4f0 _FUN_00bdf4f0 size=11
extern "C" void __cdecl FUN_00bdf4f0() {
    u32 t0_eax = g_00c9e4a8;
    g_00c9e720 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bdf580 _FUN_00bdf580 size=11
extern "C" void __cdecl FUN_00bdf580() {
    u32 t0_eax = g_00c9e4ac;
    g_00c9e768 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bdf840 _FUN_00bdf840 size=11
extern "C" void __cdecl FUN_00bdf840() {
    u32 t0_eax = g_00c9e4b0;
    g_00c9e7f8 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bdfa20 _FUN_00bdfa20 size=11
extern "C" void __cdecl FUN_00bdfa20() {
    u32 t0_eax = g_00c9e4b4;
    g_00c9e810 = t0_eax;
}

// FUNCTION: SpinTires.exe 0x00bdfca0 _FUN_00bdfca0 size=23
extern "C" void __cdecl FUN_00bdfca0() {
    u32 t0_eax = g_00c9e4b8;
    u32 t1_ecx = g_00c9e4bc;
    g_00c9e8a0 = t0_eax;
    g_00c9e8b8 = t1_ecx;
}

// FUNCTION: SpinTires.exe 0x00bdfe90 _FUN_00bdfe90 size=21
// RELOC: 0xc DIR32 _g_00cc0be8
// RELOC: 0x10 DIR32 _g_00c9f454
extern "C" void __cdecl FUN_00bdfe90() {
    u32 t0_eax = g_00cc0be8;
    g_00c9f45c = t0_eax;
    g_00cc0be8 = (u32)&g_00c9f454;
}

// FUNCTION: SpinTires.exe 0x00bdfeb0 _FUN_00bdfeb0 size=21
// RELOC: 0xc DIR32 _g_00cc0be8
// RELOC: 0x10 DIR32 _g_00c9f4b4
extern "C" void __cdecl FUN_00bdfeb0() {
    u32 t0_eax = g_00cc0be8;
    g_00c9f4bc = t0_eax;
    g_00cc0be8 = (u32)&g_00c9f4b4;
}

// FUNCTION: SpinTires.exe 0x00bdffa0 _FUN_00bdffa0 size=11
extern "C" void __cdecl FUN_00bdffa0() {
    u32 t0_eax = g_00c9f900;
    g_00c9f970 = t0_eax;
}

// ---------------------------------------------------------------------------
// Static-initializer constructor calls: push the argument list, load the
// address of the object into ecx, then call its Init<N> method.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00bdde20 _FUN_00bdde20 size=43
// RELOC: 0xb DIR32 _g_00bee270
// RELOC: 0x1c DIR32 _g_00bef24c
// RELOC: 0x21 DIR32 _g_00cc02cc
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdde20() {
    ((CtorObj*)&g_00cc02cc)->Init13((int)&g_00bef24c, 0, 16, 0, 0, 0, 0, (int)&g_00bee270, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdde50 _FUN_00bdde50 size=46
// RELOC: 0xb DIR32 _g_00bee2f0
// RELOC: 0x12 DIR32 _g_00bee2c8
// RELOC: 0x1f DIR32 _g_00bef264
// RELOC: 0x24 DIR32 _g_00cc02fc
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdde50() {
    ((CtorObj*)&g_00cc02fc)->Init13((int)&g_00bef264, 0, 12, 0, 0, (int)&g_00bee2c8, 2, (int)&g_00bee2f0, 4, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdde80 _FUN_00bdde80 size=43
// RELOC: 0xb DIR32 _g_00bee350
// RELOC: 0x1c DIR32 _g_00bef28c
// RELOC: 0x21 DIR32 _g_00cc032c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdde80() {
    ((CtorObj*)&g_00cc032c)->Init13((int)&g_00bef28c, 0, 32, 0, 0, 0, 0, (int)&g_00bee350, 1, 0, 0, 1, 0);
}

// FUNCTION: SpinTires.exe 0x00bddeb0 _FUN_00bddeb0 size=43
// RELOC: 0xb DIR32 _g_00bee368
// RELOC: 0x1c DIR32 _g_00bef2b8
// RELOC: 0x21 DIR32 _g_00cc035c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bddeb0() {
    ((CtorObj*)&g_00cc035c)->Init13((int)&g_00bef2b8, 0, 32, 0, 0, 0, 0, (int)&g_00bee368, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bddee0 _FUN_00bddee0 size=43
// RELOC: 0xb DIR32 _g_00bee398
// RELOC: 0x1c DIR32 _g_00bef2d8
// RELOC: 0x21 DIR32 _g_00cc038c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bddee0() {
    ((CtorObj*)&g_00cc038c)->Init13((int)&g_00bef2d8, 0, 80, 0, 0, 0, 0, (int)&g_00bee398, 5, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bddf10 _FUN_00bddf10 size=43
// RELOC: 0xb DIR32 _g_00bee410
// RELOC: 0x1c DIR32 _g_00bef300
// RELOC: 0x21 DIR32 _g_00cc03bc
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bddf10() {
    ((CtorObj*)&g_00cc03bc)->Init13((int)&g_00bef300, 0, 48, 0, 0, 0, 0, (int)&g_00bee410, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bddf40 _FUN_00bddf40 size=43
// RELOC: 0xb DIR32 _g_00bee428
// RELOC: 0x1c DIR32 _g_00bef330
// RELOC: 0x21 DIR32 _g_00cc03ec
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bddf40() {
    ((CtorObj*)&g_00cc03ec)->Init13((int)&g_00bef330, 0, 16, 0, 0, 0, 0, (int)&g_00bee428, 1, 0, 0, 0, 2);
}

// FUNCTION: SpinTires.exe 0x00bddf70 _FUN_00bddf70 size=43
// RELOC: 0xb DIR32 _g_00bee440
// RELOC: 0x1c DIR32 _g_00bef344
// RELOC: 0x21 DIR32 _g_00cc041c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bddf70() {
    ((CtorObj*)&g_00cc041c)->Init13((int)&g_00bef344, 0, 8, 0, 0, 0, 0, (int)&g_00bee440, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bddfa0 _FUN_00bddfa0 size=43
// RELOC: 0xb DIR32 _g_00bee458
// RELOC: 0x1c DIR32 _g_00bef368
// RELOC: 0x21 DIR32 _g_00cc044c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bddfa0() {
    ((CtorObj*)&g_00cc044c)->Init13((int)&g_00bef368, 0, 16, 0, 0, 0, 0, (int)&g_00bee458, 4, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bddfd0 _FUN_00bddfd0 size=43
// RELOC: 0xb DIR32 _g_00bee4b8
// RELOC: 0x1c DIR32 _g_00bef398
// RELOC: 0x21 DIR32 _g_00cc047c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bddfd0() {
    ((CtorObj*)&g_00cc047c)->Init13((int)&g_00bef398, 0, 16, 0, 0, 0, 0, (int)&g_00bee4b8, 4, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde010 _FUN_00bde010 size=46
// RELOC: 0xb DIR32 _g_00c9d418
// RELOC: 0x12 DIR32 _g_00bee530
// RELOC: 0x1f DIR32 _g_00bef404
// RELOC: 0x24 DIR32 _g_00cc04ac
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde010() {
    ((CtorObj*)&g_00cc04ac)->Init13((int)&g_00bef404, 0, 20, 0, 0, (int)&g_00bee530, 1, (int)&g_00c9d418, 8, 0, 0, 0, 2);
}

// FUNCTION: SpinTires.exe 0x00bde050 _FUN_00bde050 size=46
// RELOC: 0xb DIR32 _g_00c9d4d8
// RELOC: 0x12 DIR32 _g_00bee564
// RELOC: 0x1f DIR32 _g_00bef424
// RELOC: 0x24 DIR32 _g_00cc04dc
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde050() {
    ((CtorObj*)&g_00cc04dc)->Init13((int)&g_00bef424, 0, 12, 0, 0, (int)&g_00bee564, 1, (int)&g_00c9d4d8, 3, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde090 _FUN_00bde090 size=46
// RELOC: 0xb DIR32 _g_00c9d520
// RELOC: 0x12 DIR32 _g_00bee588
// RELOC: 0x1f DIR32 _g_00bef44c
// RELOC: 0x24 DIR32 _g_00cc050c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde090() {
    ((CtorObj*)&g_00cc050c)->Init13((int)&g_00bef44c, 0, 1, 0, 0, (int)&g_00bee588, 1, (int)&g_00c9d520, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde0d0 _FUN_00bde0d0 size=46
// RELOC: 0xb DIR32 _g_00c9d538
// RELOC: 0x12 DIR32 _g_00bee5c4
// RELOC: 0x1f DIR32 _g_00bef484
// RELOC: 0x24 DIR32 _g_00cc053c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde0d0() {
    ((CtorObj*)&g_00cc053c)->Init13((int)&g_00bef484, 0, 1, 0, 0, (int)&g_00bee5c4, 1, (int)&g_00c9d538, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde110 _FUN_00bde110 size=46
// RELOC: 0xb DIR32 _g_00c9d550
// RELOC: 0x12 DIR32 _g_00bee608
// RELOC: 0x1f DIR32 _g_00bef4a8
// RELOC: 0x24 DIR32 _g_00cc056c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde110() {
    ((CtorObj*)&g_00cc056c)->Init13((int)&g_00bef4a8, 0, 1, 0, 0, (int)&g_00bee608, 1, (int)&g_00c9d550, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde140 _FUN_00bde140 size=43
// RELOC: 0xb DIR32 _g_00bee61c
// RELOC: 0x1c DIR32 _g_00bef4d8
// RELOC: 0x21 DIR32 _g_00cc059c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde140() {
    ((CtorObj*)&g_00cc059c)->Init13((int)&g_00bef4d8, 0, 4, 0, 0, 0, 0, (int)&g_00bee61c, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde180 _FUN_00bde180 size=46
// RELOC: 0xb DIR32 _g_00c9d568
// RELOC: 0x12 DIR32 _g_00bee64c
// RELOC: 0x1f DIR32 _g_00bef508
// RELOC: 0x24 DIR32 _g_00cc05cc
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde180() {
    ((CtorObj*)&g_00cc05cc)->Init13((int)&g_00bef508, 0, 1, 0, 0, (int)&g_00bee64c, 1, (int)&g_00c9d568, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde1b0 _FUN_00bde1b0 size=43
// RELOC: 0xb DIR32 _g_00bee660
// RELOC: 0x1c DIR32 _g_00bef538
// RELOC: 0x21 DIR32 _g_00cc05fc
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde1b0() {
    ((CtorObj*)&g_00cc05fc)->Init13((int)&g_00bef538, 0, 4, 0, 0, 0, 0, (int)&g_00bee660, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde1e0 _FUN_00bde1e0 size=43
// RELOC: 0xb DIR32 _g_00bee678
// RELOC: 0x1c DIR32 _g_00bef570
// RELOC: 0x21 DIR32 _g_00cc062c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde1e0() {
    ((CtorObj*)&g_00cc062c)->Init13((int)&g_00bef570, 0, 4, 0, 0, 0, 0, (int)&g_00bee678, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde210 _FUN_00bde210 size=43
// RELOC: 0xb DIR32 _g_00bee690
// RELOC: 0x1c DIR32 _g_00bef5a8
// RELOC: 0x21 DIR32 _g_00cc065c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde210() {
    ((CtorObj*)&g_00cc065c)->Init13((int)&g_00bef5a8, 0, 4, 0, 0, 0, 0, (int)&g_00bee690, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde250 _FUN_00bde250 size=46
// RELOC: 0xb DIR32 _g_00c9d580
// RELOC: 0x12 DIR32 _g_00bee6c0
// RELOC: 0x1f DIR32 _g_00bef5ec
// RELOC: 0x24 DIR32 _g_00cc068c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde250() {
    ((CtorObj*)&g_00cc068c)->Init13((int)&g_00bef5ec, 0, 48, 0, 0, (int)&g_00bee6c0, 2, (int)&g_00c9d580, 10, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bde280 _FUN_00bde280 size=43
// RELOC: 0xb DIR32 _g_00bee704
// RELOC: 0x1c DIR32 _g_00bef600
// RELOC: 0x21 DIR32 _g_00cc06bc
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde280() {
    ((CtorObj*)&g_00cc06bc)->Init13((int)&g_00bef600, 0, 8, 0, 0, 0, 0, (int)&g_00bee704, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde2c0 _FUN_00bde2c0 size=46
// RELOC: 0xb DIR32 _g_00c9d670
// RELOC: 0x12 DIR32 _g_00bee6f0
// RELOC: 0x1f DIR32 _g_00bef624
// RELOC: 0x24 DIR32 _g_00cc06ec
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde2c0() {
    ((CtorObj*)&g_00cc06ec)->Init13((int)&g_00bef624, 0, 20, 0, 0, (int)&g_00bee6f0, 1, (int)&g_00c9d670, 4, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde310 _FUN_00bde310 size=46
// RELOC: 0xb DIR32 _g_00c9d6d0
// RELOC: 0x12 DIR32 _g_00bee734
// RELOC: 0x1f DIR32 _g_00bef65c
// RELOC: 0x24 DIR32 _g_00cc071c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde310() {
    ((CtorObj*)&g_00cc071c)->Init13((int)&g_00bef65c, 0, 24, 0, 0, (int)&g_00bee734, 3, (int)&g_00c9d6d0, 9, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde340 _FUN_00bde340 size=43
// RELOC: 0xb DIR32 _g_00bee8e8
// RELOC: 0x1c DIR32 _g_00bef67c
// RELOC: 0x21 DIR32 _g_00cc074c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde340() {
    ((CtorObj*)&g_00cc074c)->Init13((int)&g_00bef67c, 0, 12, 0, 0, 0, 0, (int)&g_00bee8e8, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde370 _FUN_00bde370 size=43
// RELOC: 0xb DIR32 _g_00bee918
// RELOC: 0x1c DIR32 _g_00bef6b8
// RELOC: 0x21 DIR32 _g_00cc077c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde370() {
    ((CtorObj*)&g_00cc077c)->Init13((int)&g_00bef6b8, 0, 8, 0, 0, 0, 0, (int)&g_00bee918, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde3a0 _FUN_00bde3a0 size=43
// RELOC: 0xf DIR32 _g_00beeda8
// RELOC: 0x1c DIR32 _g_00bef6e0
// RELOC: 0x21 DIR32 _g_00cc07ac
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde3a0() {
    ((CtorObj*)&g_00cc07ac)->Init13((int)&g_00bef6e0, 0, 1, 0, 0, (int)&g_00beeda8, 1, 0, 0, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde3d0 _FUN_00bde3d0 size=43
// RELOC: 0xb DIR32 _g_00beedbc
// RELOC: 0x1c DIR32 _g_00bef6f4
// RELOC: 0x21 DIR32 _g_00cc07dc
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde3d0() {
    ((CtorObj*)&g_00cc07dc)->Init13((int)&g_00bef6f4, 0, 32, 0, 0, 0, 0, (int)&g_00beedbc, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde400 _FUN_00bde400 size=43
// RELOC: 0xb DIR32 _g_00beee00
// RELOC: 0x1c DIR32 _g_00bef704
// RELOC: 0x21 DIR32 _g_00cc080c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde400() {
    ((CtorObj*)&g_00cc080c)->Init13((int)&g_00bef704, 0, 32, 0, 0, 0, 0, (int)&g_00beee00, 6, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde430 _FUN_00bde430 size=43
// RELOC: 0xb DIR32 _g_00beee90
// RELOC: 0x1c DIR32 _g_00bef724
// RELOC: 0x21 DIR32 _g_00cc083c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde430() {
    ((CtorObj*)&g_00cc083c)->Init13((int)&g_00bef724, 0, 16, 0, 0, 0, 0, (int)&g_00beee90, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde460 _FUN_00bde460 size=43
// RELOC: 0x17 DIR32 _g_00cc0a7c
// RELOC: 0x1c DIR32 _g_00bef73c
// RELOC: 0x21 DIR32 _g_00cc086c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde460() {
    ((CtorObj*)&g_00cc086c)->Init13((int)&g_00bef73c, (int)&g_00cc0a7c, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde490 _FUN_00bde490 size=46
// RELOC: 0xb DIR32 _g_00beeec0
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bef74c
// RELOC: 0x24 DIR32 _g_00cc089c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde490() {
    ((CtorObj*)&g_00cc089c)->Init13((int)&g_00bef74c, (int)&g_00cc0a7c, 12, 0, 0, 0, 0, (int)&g_00beeec0, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde500 _FUN_00bde500 size=46
// RELOC: 0xb DIR32 _g_00beeed8
// RELOC: 0x1a DIR32 _g_00cc086c
// RELOC: 0x1f DIR32 _g_00bef774
// RELOC: 0x24 DIR32 _g_00cc08e4
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde500() {
    ((CtorObj*)&g_00cc08e4)->Init13((int)&g_00bef774, (int)&g_00cc086c, 112, 0, 0, 0, 0, (int)&g_00beeed8, 5, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bde570 _FUN_00bde570 size=43
// RELOC: 0xb DIR32 _g_00beef50
// RELOC: 0x1c DIR32 _g_00bef79c
// RELOC: 0x21 DIR32 _g_00cc092c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde570() {
    ((CtorObj*)&g_00cc092c)->Init13((int)&g_00bef79c, 0, 16, 0, 0, 0, 0, (int)&g_00beef50, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde5a0 _FUN_00bde5a0 size=43
// RELOC: 0xb DIR32 _g_00beef68
// RELOC: 0x1c DIR32 _g_00bef7b4
// RELOC: 0x21 DIR32 _g_00cc095c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde5a0() {
    ((CtorObj*)&g_00cc095c)->Init13((int)&g_00bef7b4, 0, 16, 0, 0, 0, 0, (int)&g_00beef68, 4, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde5d0 _FUN_00bde5d0 size=43
// RELOC: 0xb DIR32 _g_00beefc8
// RELOC: 0x1c DIR32 _g_00bef7e0
// RELOC: 0x21 DIR32 _g_00cc098c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde5d0() {
    ((CtorObj*)&g_00cc098c)->Init13((int)&g_00bef7e0, 0, 24, 0, 0, 0, 0, (int)&g_00beefc8, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde600 _FUN_00bde600 size=43
// RELOC: 0xb DIR32 _g_00beeff8
// RELOC: 0x1c DIR32 _g_00bef7f8
// RELOC: 0x21 DIR32 _g_00cc09bc
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde600() {
    ((CtorObj*)&g_00cc09bc)->Init13((int)&g_00bef7f8, 0, 32, 0, 0, 0, 0, (int)&g_00beeff8, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde630 _FUN_00bde630 size=49
// RELOC: 0x7 DIR32 _g_00bef0c0
// RELOC: 0xe DIR32 _g_00bef048
// RELOC: 0x15 DIR32 _g_00beedec
// RELOC: 0x22 DIR32 _g_00bef818
// RELOC: 0x27 DIR32 _g_00cc09ec
// RELOC: 0x2c REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde630() {
    ((CtorObj*)&g_00cc09ec)->Init13((int)&g_00bef818, 0, 8, 0, 0, (int)&g_00beedec, 1, (int)&g_00bef048, 5, (int)&g_00bef0c0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde670 _FUN_00bde670 size=46
// RELOC: 0xb DIR32 _g_00bef0d8
// RELOC: 0x1f DIR32 _g_00bef848
// RELOC: 0x24 DIR32 _g_00cc0a1c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde670() {
    ((CtorObj*)&g_00cc0a1c)->Init13((int)&g_00bef848, 0, 176, 0, 0, 0, 0, (int)&g_00bef0d8, 10, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bde6a0 _FUN_00bde6a0 size=40
// RELOC: 0x19 DIR32 _g_00bece74
// RELOC: 0x1e DIR32 _g_00cc0a4c
// RELOC: 0x23 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde6a0() {
    ((CtorObj*)&g_00cc0a4c)->Init13((int)&g_00bece74, 0, 4, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde6d0 _FUN_00bde6d0 size=46
// RELOC: 0xb DIR32 _g_00bef888
// RELOC: 0x1a DIR32 _g_00cc0a4c
// RELOC: 0x1f DIR32 _g_00bef8b8
// RELOC: 0x24 DIR32 _g_00cc0a7c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde6d0() {
    ((CtorObj*)&g_00cc0a7c)->Init13((int)&g_00bef8b8, (int)&g_00cc0a4c, 8, 0, 0, 0, 0, (int)&g_00bef888, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde740 _FUN_00bde740 size=43
// RELOC: 0xb DIR32 _g_00bef9ac
// RELOC: 0x1c DIR32 _g_00befa5c
// RELOC: 0x21 DIR32 _g_00cc0ac4
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde740() {
    ((CtorObj*)&g_00cc0ac4)->Init13((int)&g_00befa5c, 0, 16, 0, 0, 0, 0, (int)&g_00bef9ac, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde770 _FUN_00bde770 size=43
// RELOC: 0xb DIR32 _g_00bef9dc
// RELOC: 0x1c DIR32 _g_00befaa8
// RELOC: 0x21 DIR32 _g_00cc0af4
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde770() {
    ((CtorObj*)&g_00cc0af4)->Init13((int)&g_00befaa8, 0, 12, 0, 0, 0, 0, (int)&g_00bef9dc, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde7b0 _FUN_00bde7b0 size=46
// RELOC: 0xb DIR32 _g_00c9d870
// RELOC: 0x12 DIR32 _g_00befa0c
// RELOC: 0x1f DIR32 _g_00befb24
// RELOC: 0x24 DIR32 _g_00cc0b24
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde7b0() {
    ((CtorObj*)&g_00cc0b24)->Init13((int)&g_00befb24, 0, 36, 0, 0, (int)&g_00befa0c, 1, (int)&g_00c9d870, 9, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde7f0 _FUN_00bde7f0 size=43
// RELOC: 0xb DIR32 _g_00c9d948
// RELOC: 0x1c DIR32 _g_00befb5c
// RELOC: 0x21 DIR32 _g_00cc0b54
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde7f0() {
    ((CtorObj*)&g_00cc0b54)->Init13((int)&g_00befb5c, 0, 8, 0, 0, 0, 0, (int)&g_00c9d948, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde820 _FUN_00bde820 size=46
// RELOC: 0xb DIR32 _g_00befa20
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00befba8
// RELOC: 0x24 DIR32 _g_00cc0b84
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde820() {
    ((CtorObj*)&g_00cc0b84)->Init13((int)&g_00befba8, (int)&g_00cc0a7c, 24, 0, 0, 0, 0, (int)&g_00befa20, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde940 _FUN_00bde940 size=40
// RELOC: 0x19 DIR32 _g_00bf1428
// RELOC: 0x1e DIR32 _g_00cc0c68
// RELOC: 0x23 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde940() {
    ((CtorObj*)&g_00cc0c68)->Init13((int)&g_00bf1428, 0, 12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde970 _FUN_00bde970 size=40
// RELOC: 0x19 DIR32 _g_00bf1458
// RELOC: 0x1e DIR32 _g_00cc0c98
// RELOC: 0x23 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde970() {
    ((CtorObj*)&g_00cc0c98)->Init13((int)&g_00bf1458, 0, 28, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde9a0 _FUN_00bde9a0 size=40
// RELOC: 0x19 DIR32 _g_00bf18fc
// RELOC: 0x1e DIR32 _g_00cc0cd4
// RELOC: 0x23 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde9a0() {
    ((CtorObj*)&g_00cc0cd4)->Init13((int)&g_00bf18fc, 0, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bde9d0 _FUN_00bde9d0 size=43
// RELOC: 0xb DIR32 _g_00bf1b68
// RELOC: 0x1c DIR32 _g_00bf1ec0
// RELOC: 0x21 DIR32 _g_00cc0d04
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bde9d0() {
    ((CtorObj*)&g_00cc0d04)->Init13((int)&g_00bf1ec0, 0, 64, 0, 0, 0, 0, (int)&g_00bf1b68, 12, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdea00 _FUN_00bdea00 size=43
// RELOC: 0xb DIR32 _g_00bf1c88
// RELOC: 0x1c DIR32 _g_00bf1ee8
// RELOC: 0x21 DIR32 _g_00cc0d34
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdea00() {
    ((CtorObj*)&g_00cc0d34)->Init13((int)&g_00bf1ee8, 0, 48, 0, 0, 0, 0, (int)&g_00bf1c88, 9, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdea30 _FUN_00bdea30 size=46
// RELOC: 0xf DIR32 _g_00bf1d70
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf1f1c
// RELOC: 0x24 DIR32 _g_00cc0d64
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdea30() {
    ((CtorObj*)&g_00cc0d64)->Init13((int)&g_00bf1f1c, (int)&g_00cc0a7c, 8, 0, 0, (int)&g_00bf1d70, 1, 0, 0, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdea60 _FUN_00bdea60 size=43
// RELOC: 0x17 DIR32 _g_00cc0d64
// RELOC: 0x1c DIR32 _g_00bf1f2c
// RELOC: 0x21 DIR32 _g_00cc0d94
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdea60() {
    ((CtorObj*)&g_00cc0d94)->Init13((int)&g_00bf1f2c, (int)&g_00cc0d64, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdea90 _FUN_00bdea90 size=43
// RELOC: 0x17 DIR32 _g_00cc0d64
// RELOC: 0x1c DIR32 _g_00bf1f40
// RELOC: 0x21 DIR32 _g_00cc0dc4
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdea90() {
    ((CtorObj*)&g_00cc0dc4)->Init13((int)&g_00bf1f40, (int)&g_00cc0d64, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdeac0 _FUN_00bdeac0 size=43
// RELOC: 0xb DIR32 _g_00bf1d84
// RELOC: 0x1c DIR32 _g_00bf1f54
// RELOC: 0x21 DIR32 _g_00cc0df4
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdeac0() {
    ((CtorObj*)&g_00cc0df4)->Init13((int)&g_00bf1f54, 0, 8, 0, 0, 0, 0, (int)&g_00bf1d84, 2, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdeaf0 _FUN_00bdeaf0 size=46
// RELOC: 0xb DIR32 _g_00bf1db8
// RELOC: 0x1a DIR32 _g_00cc0d94
// RELOC: 0x1f DIR32 _g_00bf1fa0
// RELOC: 0x24 DIR32 _g_00cc0e24
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdeaf0() {
    ((CtorObj*)&g_00cc0e24)->Init13((int)&g_00bf1fa0, (int)&g_00cc0d94, 28, 0, 0, 0, 0, (int)&g_00bf1db8, 3, 0, 0, 0, 3);
}

// FUNCTION: SpinTires.exe 0x00bdeb60 _FUN_00bdeb60 size=46
// RELOC: 0xb DIR32 _g_00bf1e00
// RELOC: 0x1a DIR32 _g_00cc0dc4
// RELOC: 0x1f DIR32 _g_00bf1fd0
// RELOC: 0x24 DIR32 _g_00cc0e6c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdeb60() {
    ((CtorObj*)&g_00cc0e6c)->Init13((int)&g_00bf1fd0, (int)&g_00cc0dc4, 40, 0, 0, 0, 0, (int)&g_00bf1e00, 4, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdebd0 _FUN_00bdebd0 size=43
// RELOC: 0xb DIR32 _g_00bf1e60
// RELOC: 0x1c DIR32 _g_00bf2008
// RELOC: 0x21 DIR32 _g_00cc0eb4
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdebd0() {
    ((CtorObj*)&g_00cc0eb4)->Init13((int)&g_00bf2008, 0, 12, 0, 0, 0, 0, (int)&g_00bf1e60, 3, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdec00 _FUN_00bdec00 size=43
// RELOC: 0xb DIR32 _g_00bf1ea8
// RELOC: 0x1c DIR32 _g_00bf2050
// RELOC: 0x21 DIR32 _g_00cc0ee4
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdec00() {
    ((CtorObj*)&g_00cc0ee4)->Init13((int)&g_00bf2050, 0, 12, 0, 0, 0, 0, (int)&g_00bf1ea8, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdec30 _FUN_00bdec30 size=46
// RELOC: 0xb DIR32 _g_00bf2d60
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf3ca8
// RELOC: 0x24 DIR32 _g_00cc0f14
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdec30() {
    ((CtorObj*)&g_00cc0f14)->Init13((int)&g_00bf3ca8, (int)&g_00cc0a7c, 24, 0, 0, 0, 0, (int)&g_00bf2d60, 9, 0, 0, 0, 2);
}

// FUNCTION: SpinTires.exe 0x00bdecb0 _FUN_00bdecb0 size=46
// RELOC: 0xb DIR32 _g_00c9e5b0
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf3ce0
// RELOC: 0x24 DIR32 _g_00cc0f5c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdecb0() {
    ((CtorObj*)&g_00cc0f5c)->Init13((int)&g_00bf3ce0, (int)&g_00cc0a7c, 24, 0, 0, 0, 0, (int)&g_00c9e5b0, 2, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bded30 _FUN_00bded30 size=46
// RELOC: 0xb DIR32 _g_00c9e5e0
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf3d08
// RELOC: 0x24 DIR32 _g_00cc0fa4
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bded30() {
    ((CtorObj*)&g_00cc0fa4)->Init13((int)&g_00bf3d08, (int)&g_00cc0a7c, 24, 0, 0, 0, 0, (int)&g_00c9e5e0, 2, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdeda0 _FUN_00bdeda0 size=46
// RELOC: 0xb DIR32 _g_00bf2e38
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf3d30
// RELOC: 0x24 DIR32 _g_00cc0fec
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdeda0() {
    ((CtorObj*)&g_00cc0fec)->Init13((int)&g_00bf3d30, (int)&g_00cc0a7c, 20, 0, 0, 0, 0, (int)&g_00bf2e38, 1, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdee20 _FUN_00bdee20 size=46
// RELOC: 0xb DIR32 _g_00c9e610
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf3d60
// RELOC: 0x24 DIR32 _g_00cc1034
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdee20() {
    ((CtorObj*)&g_00cc1034)->Init13((int)&g_00bf3d60, (int)&g_00cc0a7c, 24, 0, 0, 0, 0, (int)&g_00c9e610, 2, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdee90 _FUN_00bdee90 size=46
// RELOC: 0xb DIR32 _g_00bf2e94
// RELOC: 0x12 DIR32 _g_00bf2e80
// RELOC: 0x1f DIR32 _g_00bf3d88
// RELOC: 0x24 DIR32 _g_00cc107c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdee90() {
    ((CtorObj*)&g_00cc107c)->Init13((int)&g_00bf3d88, 0, 8, 0, 0, (int)&g_00bf2e80, 1, (int)&g_00bf2e94, 2, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdeec0 _FUN_00bdeec0 size=43
// RELOC: 0xb DIR32 _g_00bf2ec4
// RELOC: 0x1c DIR32 _g_00bf3da8
// RELOC: 0x21 DIR32 _g_00cc10ac
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdeec0() {
    ((CtorObj*)&g_00cc10ac)->Init13((int)&g_00bf3da8, 0, 16, 0, 0, 0, 0, (int)&g_00bf2ec4, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdeef0 _FUN_00bdeef0 size=46
// RELOC: 0xb DIR32 _g_00bf2ef4
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf3dd0
// RELOC: 0x24 DIR32 _g_00cc10dc
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdeef0() {
    ((CtorObj*)&g_00cc10dc)->Init13((int)&g_00bf3dd0, (int)&g_00cc0a7c, 20, 0, 0, 0, 0, (int)&g_00bf2ef4, 1, 0, 0, 0, 2);
}

// FUNCTION: SpinTires.exe 0x00bdef60 _FUN_00bdef60 size=46
// RELOC: 0xb DIR32 _g_00bf2f0c
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf3df8
// RELOC: 0x24 DIR32 _g_00cc1124
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdef60() {
    ((CtorObj*)&g_00cc1124)->Init13((int)&g_00bf3df8, (int)&g_00cc0a7c, 32, 0, 0, 0, 0, (int)&g_00bf2f0c, 2, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdefd0 _FUN_00bdefd0 size=43
// RELOC: 0xb DIR32 _g_00bf2f3c
// RELOC: 0x1c DIR32 _g_00bf3e2c
// RELOC: 0x21 DIR32 _g_00cc116c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdefd0() {
    ((CtorObj*)&g_00cc116c)->Init13((int)&g_00bf3e2c, 0, 8, 0, 0, 0, 0, (int)&g_00bf2f3c, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdf000 _FUN_00bdf000 size=46
// RELOC: 0xb DIR32 _g_00bf2f6c
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf3e48
// RELOC: 0x24 DIR32 _g_00cc119c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf000() {
    ((CtorObj*)&g_00cc119c)->Init13((int)&g_00bf3e48, (int)&g_00cc0a7c, 20, 0, 0, 0, 0, (int)&g_00bf2f6c, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdf070 _FUN_00bdf070 size=46
// RELOC: 0xb DIR32 _g_00bf2f84
// RELOC: 0x1a DIR32 _g_00cc122c
// RELOC: 0x1f DIR32 _g_00bf3e5c
// RELOC: 0x24 DIR32 _g_00cc11e4
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf070() {
    ((CtorObj*)&g_00cc11e4)->Init13((int)&g_00bf3e5c, (int)&g_00cc122c, 36, 0, 0, 0, 0, (int)&g_00bf2f84, 1, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdf0e0 _FUN_00bdf0e0 size=46
// RELOC: 0xb DIR32 _g_00bf2f9c
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf3e90
// RELOC: 0x24 DIR32 _g_00cc122c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf0e0() {
    ((CtorObj*)&g_00cc122c)->Init13((int)&g_00bf3e90, (int)&g_00cc0a7c, 32, 0, 0, 0, 0, (int)&g_00bf2f9c, 2, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdf150 _FUN_00bdf150 size=46
// RELOC: 0xb DIR32 _g_00bf2fcc
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf3ec0
// RELOC: 0x24 DIR32 _g_00cc1274
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf150() {
    ((CtorObj*)&g_00cc1274)->Init13((int)&g_00bf3ec0, (int)&g_00cc0a7c, 32, 0, 0, 0, 0, (int)&g_00bf2fcc, 2, 0, 0, 0, 2);
}

// FUNCTION: SpinTires.exe 0x00bdf1c0 _FUN_00bdf1c0 size=46
// RELOC: 0xb DIR32 _g_00bf3010
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf3ef8
// RELOC: 0x24 DIR32 _g_00cc12bc
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf1c0() {
    ((CtorObj*)&g_00cc12bc)->Init13((int)&g_00bf3ef8, (int)&g_00cc0a7c, 80, 0, 0, 0, 0, (int)&g_00bf3010, 7, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdf230 _FUN_00bdf230 size=43
// RELOC: 0xb DIR32 _g_00bf30b8
// RELOC: 0x1c DIR32 _g_00bf3f10
// RELOC: 0x21 DIR32 _g_00cc1304
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf230() {
    ((CtorObj*)&g_00cc1304)->Init13((int)&g_00bf3f10, 0, 8, 0, 0, 0, 0, (int)&g_00bf30b8, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdf260 _FUN_00bdf260 size=46
// RELOC: 0xb DIR32 _g_00bf30e8
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf3f44
// RELOC: 0x24 DIR32 _g_00cc1334
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf260() {
    ((CtorObj*)&g_00cc1334)->Init13((int)&g_00bf3f44, (int)&g_00cc0a7c, 20, 0, 0, 0, 0, (int)&g_00bf30e8, 1, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdf2d0 _FUN_00bdf2d0 size=43
// RELOC: 0xb DIR32 _g_00bf3100
// RELOC: 0x1c DIR32 _g_00bf3f64
// RELOC: 0x21 DIR32 _g_00cc137c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf2d0() {
    ((CtorObj*)&g_00cc137c)->Init13((int)&g_00bf3f64, 0, 8, 0, 0, 0, 0, (int)&g_00bf3100, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdf300 _FUN_00bdf300 size=46
// RELOC: 0xb DIR32 _g_00bf3130
// RELOC: 0x1a DIR32 _g_00cc10dc
// RELOC: 0x1f DIR32 _g_00bf3f98
// RELOC: 0x24 DIR32 _g_00cc13ac
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf300() {
    ((CtorObj*)&g_00cc13ac)->Init13((int)&g_00bf3f98, (int)&g_00cc10dc, 72, 0, 0, 0, 0, (int)&g_00bf3130, 7, 0, 0, 0, 2);
}

// FUNCTION: SpinTires.exe 0x00bdf380 _FUN_00bdf380 size=49
// RELOC: 0xb DIR32 _g_00c9e640
// RELOC: 0x12 DIR32 _g_00bf2ffc
// RELOC: 0x1d DIR32 _g_00cc0a7c
// RELOC: 0x22 DIR32 _g_00bf3fc0
// RELOC: 0x27 DIR32 _g_00cc13f4
// RELOC: 0x2c REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf380() {
    ((CtorObj*)&g_00cc13f4)->Init13((int)&g_00bf3fc0, (int)&g_00cc0a7c, 64, 0, 0, (int)&g_00bf2ffc, 1, (int)&g_00c9e640, 5, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdf410 _FUN_00bdf410 size=46
// RELOC: 0x7 DIR32 _g_00bf3310
// RELOC: 0xe DIR32 _g_00c9e6b8
// RELOC: 0x1f DIR32 _g_00bf3fe8
// RELOC: 0x24 DIR32 _g_00cc143c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf410() {
    ((CtorObj*)&g_00cc143c)->Init13((int)&g_00bf3fe8, 0, 12, 0, 0, 0, 0, (int)&g_00c9e6b8, 3, (int)&g_00bf3310, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdf440 _FUN_00bdf440 size=43
// RELOC: 0xb DIR32 _g_00bf3320
// RELOC: 0x1c DIR32 _g_00bf401c
// RELOC: 0x21 DIR32 _g_00cc146c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf440() {
    ((CtorObj*)&g_00cc146c)->Init13((int)&g_00bf401c, 0, 8, 0, 0, 0, 0, (int)&g_00bf3320, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdf470 _FUN_00bdf470 size=52
// RELOC: 0xb DIR32 _g_00bf3350
// RELOC: 0x12 DIR32 _g_00bf32e8
// RELOC: 0x20 DIR32 _g_00cc10dc
// RELOC: 0x25 DIR32 _g_00bf4048
// RELOC: 0x2a DIR32 _g_00cc149c
// RELOC: 0x2f REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf470() {
    ((CtorObj*)&g_00cc149c)->Init13((int)&g_00bf4048, (int)&g_00cc10dc, 144, 0, 0, (int)&g_00bf32e8, 2, (int)&g_00bf3350, 9, 0, 0, 0, 2);
}

// FUNCTION: SpinTires.exe 0x00bdf500 _FUN_00bdf500 size=49
// RELOC: 0xb DIR32 _g_00c9e700
// RELOC: 0x12 DIR32 _g_00bf3460
// RELOC: 0x1d DIR32 _g_00cc0a7c
// RELOC: 0x22 DIR32 _g_00bf4064
// RELOC: 0x27 DIR32 _g_00cc14e4
// RELOC: 0x2c REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf500() {
    ((CtorObj*)&g_00cc14e4)->Init13((int)&g_00bf4064, (int)&g_00cc0a7c, 28, 0, 0, (int)&g_00bf3460, 1, (int)&g_00c9e700, 3, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdf590 _FUN_00bdf590 size=49
// RELOC: 0xb DIR32 _g_00c9e748
// RELOC: 0x12 DIR32 _g_00bf34ac
// RELOC: 0x1d DIR32 _g_00cc0a7c
// RELOC: 0x22 DIR32 _g_00bf40bc
// RELOC: 0x27 DIR32 _g_00cc152c
// RELOC: 0x2c REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf590() {
    ((CtorObj*)&g_00cc152c)->Init13((int)&g_00bf40bc, (int)&g_00cc0a7c, 40, 0, 0, (int)&g_00bf34ac, 1, (int)&g_00c9e748, 6, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdf610 _FUN_00bdf610 size=46
// RELOC: 0xb DIR32 _g_00bf34c0
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf40e4
// RELOC: 0x24 DIR32 _g_00cc1574
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf610() {
    ((CtorObj*)&g_00cc1574)->Init13((int)&g_00bf40e4, (int)&g_00cc0a7c, 20, 0, 0, 0, 0, (int)&g_00bf34c0, 1, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdf680 _FUN_00bdf680 size=46
// RELOC: 0xb DIR32 _g_00bf34d8
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf4114
// RELOC: 0x24 DIR32 _g_00cc15bc
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf680() {
    ((CtorObj*)&g_00cc15bc)->Init13((int)&g_00bf4114, (int)&g_00cc0a7c, 20, 0, 0, 0, 0, (int)&g_00bf34d8, 3, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdf6f0 _FUN_00bdf6f0 size=46
// RELOC: 0xb DIR32 _g_00bf3520
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf4134
// RELOC: 0x24 DIR32 _g_00cc1604
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf6f0() {
    ((CtorObj*)&g_00cc1604)->Init13((int)&g_00bf4134, (int)&g_00cc0a7c, 32, 0, 0, 0, 0, (int)&g_00bf3520, 4, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdf760 _FUN_00bdf760 size=46
// RELOC: 0xb DIR32 _g_00bf3580
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf415c
// RELOC: 0x24 DIR32 _g_00cc164c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf760() {
    ((CtorObj*)&g_00cc164c)->Init13((int)&g_00bf415c, (int)&g_00cc0a7c, 20, 0, 0, 0, 0, (int)&g_00bf3580, 1, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdf7d0 _FUN_00bdf7d0 size=46
// RELOC: 0xb DIR32 _g_00bf3598
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf4190
// RELOC: 0x24 DIR32 _g_00cc1694
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf7d0() {
    ((CtorObj*)&g_00cc1694)->Init13((int)&g_00bf4190, (int)&g_00cc0a7c, 20, 0, 0, 0, 0, (int)&g_00bf3598, 1, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdf850 _FUN_00bdf850 size=49
// RELOC: 0xb DIR32 _g_00c9e7d8
// RELOC: 0x12 DIR32 _g_00bf35c8
// RELOC: 0x1d DIR32 _g_00cc0a7c
// RELOC: 0x22 DIR32 _g_00bf41cc
// RELOC: 0x27 DIR32 _g_00cc16dc
// RELOC: 0x2c REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf850() {
    ((CtorObj*)&g_00cc16dc)->Init13((int)&g_00bf41cc, (int)&g_00cc0a7c, 24, 0, 0, (int)&g_00bf35c8, 1, (int)&g_00c9e7d8, 2, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdf8d0 _FUN_00bdf8d0 size=46
// RELOC: 0xb DIR32 _g_00bf35dc
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf4204
// RELOC: 0x24 DIR32 _g_00cc1724
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf8d0() {
    ((CtorObj*)&g_00cc1724)->Init13((int)&g_00bf4204, (int)&g_00cc0a7c, 20, 0, 0, 0, 0, (int)&g_00bf35dc, 1, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdf940 _FUN_00bdf940 size=46
// RELOC: 0xb DIR32 _g_00bf35f4
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf4238
// RELOC: 0x24 DIR32 _g_00cc176c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf940() {
    ((CtorObj*)&g_00cc176c)->Init13((int)&g_00bf4238, (int)&g_00cc0a7c, 20, 0, 0, 0, 0, (int)&g_00bf35f4, 1, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdf9b0 _FUN_00bdf9b0 size=46
// RELOC: 0xb DIR32 _g_00bf360c
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf4270
// RELOC: 0x24 DIR32 _g_00cc17b4
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdf9b0() {
    ((CtorObj*)&g_00cc17b4)->Init13((int)&g_00bf4270, (int)&g_00cc0a7c, 20, 0, 0, 0, 0, (int)&g_00bf360c, 1, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdfa30 _FUN_00bdfa30 size=49
// RELOC: 0xb DIR32 _g_00c9e808
// RELOC: 0x12 DIR32 _g_00bf364c
// RELOC: 0x1d DIR32 _g_00cc0a7c
// RELOC: 0x22 DIR32 _g_00bf42dc
// RELOC: 0x27 DIR32 _g_00cc17fc
// RELOC: 0x2c REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdfa30() {
    ((CtorObj*)&g_00cc17fc)->Init13((int)&g_00bf42dc, (int)&g_00cc0a7c, 44, 0, 0, (int)&g_00bf364c, 1, (int)&g_00c9e808, 5, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdfab0 _FUN_00bdfab0 size=46
// RELOC: 0xb DIR32 _g_00bf3660
// RELOC: 0x1a DIR32 _g_00cc10dc
// RELOC: 0x1f DIR32 _g_00bf42fc
// RELOC: 0x24 DIR32 _g_00cc1844
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdfab0() {
    ((CtorObj*)&g_00cc1844)->Init13((int)&g_00bf42fc, (int)&g_00cc10dc, 28, 0, 0, 0, 0, (int)&g_00bf3660, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdfb20 _FUN_00bdfb20 size=46
// RELOC: 0xb DIR32 _g_00bf3690
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf4330
// RELOC: 0x24 DIR32 _g_00cc188c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdfb20() {
    ((CtorObj*)&g_00cc188c)->Init13((int)&g_00bf4330, (int)&g_00cc0a7c, 32, 0, 0, 0, 0, (int)&g_00bf3690, 2, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdfb90 _FUN_00bdfb90 size=46
// RELOC: 0xb DIR32 _g_00bf36c0
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf4344
// RELOC: 0x24 DIR32 _g_00cc18d4
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdfb90() {
    ((CtorObj*)&g_00cc18d4)->Init13((int)&g_00bf4344, (int)&g_00cc0a7c, 40, 0, 0, 0, 0, (int)&g_00bf36c0, 4, 0, 0, 0, 2);
}

// FUNCTION: SpinTires.exe 0x00bdfc00 _FUN_00bdfc00 size=43
// RELOC: 0xb DIR32 _g_00bf3720
// RELOC: 0x1c DIR32 _g_00bf4364
// RELOC: 0x21 DIR32 _g_00cc191c
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdfc00() {
    ((CtorObj*)&g_00cc191c)->Init13((int)&g_00bf4364, 0, 84, 0, 0, 0, 0, (int)&g_00bf3720, 11, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdfc30 _FUN_00bdfc30 size=46
// RELOC: 0xb DIR32 _g_00bf3828
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf43a0
// RELOC: 0x24 DIR32 _g_00cc194c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdfc30() {
    ((CtorObj*)&g_00cc194c)->Init13((int)&g_00bf43a0, (int)&g_00cc0a7c, 104, 0, 0, 0, 0, (int)&g_00bf3828, 2, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdfcc0 _FUN_00bdfcc0 size=43
// RELOC: 0xb DIR32 _g_00c9e880
// RELOC: 0x1c DIR32 _g_00bf43e4
// RELOC: 0x21 DIR32 _g_00cc1994
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdfcc0() {
    ((CtorObj*)&g_00cc1994)->Init13((int)&g_00bf43e4, 0, 16, 0, 0, 0, 0, (int)&g_00c9e880, 5, 0, 0, 0, 2);
}

// FUNCTION: SpinTires.exe 0x00bdfcf0 _FUN_00bdfcf0 size=46
// RELOC: 0xb DIR32 _g_00bf38f8
// RELOC: 0x12 DIR32 _g_00bf38d0
// RELOC: 0x1f DIR32 _g_00bf4428
// RELOC: 0x24 DIR32 _g_00cc19c4
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdfcf0() {
    ((CtorObj*)&g_00cc19c4)->Init13((int)&g_00bf4428, 0, 12, 0, 0, (int)&g_00bf38d0, 2, (int)&g_00bf38f8, 1, 0, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdfd20 _FUN_00bdfd20 size=52
// RELOC: 0x7 DIR32 _g_00bf3a48
// RELOC: 0xe DIR32 _g_00bf3910
// RELOC: 0x20 DIR32 _g_00cc0a7c
// RELOC: 0x25 DIR32 _g_00bf4458
// RELOC: 0x2a DIR32 _g_00cc19f4
// RELOC: 0x2f REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdfd20() {
    ((CtorObj*)&g_00cc19f4)->Init13((int)&g_00bf4458, (int)&g_00cc0a7c, 176, 0, 0, 0, 0, (int)&g_00bf3910, 13, (int)&g_00bf3a48, 0, 0, 1);
}

// FUNCTION: SpinTires.exe 0x00bdfda0 _FUN_00bdfda0 size=46
// RELOC: 0xb DIR32 _g_00bf3aac
// RELOC: 0x1a DIR32 _g_00cc10dc
// RELOC: 0x1f DIR32 _g_00bf4470
// RELOC: 0x24 DIR32 _g_00cc1a3c
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdfda0() {
    ((CtorObj*)&g_00cc1a3c)->Init13((int)&g_00bf4470, (int)&g_00cc10dc, 36, 0, 0, 0, 0, (int)&g_00bf3aac, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdfe10 _FUN_00bdfe10 size=46
// RELOC: 0xb DIR32 _g_00bf3ae0
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf449c
// RELOC: 0x24 DIR32 _g_00cc1a84
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdfe10() {
    ((CtorObj*)&g_00cc1a84)->Init13((int)&g_00bf449c, (int)&g_00cc0a7c, 112, 0, 0, 0, 0, (int)&g_00bf3ae0, 4, 0, 0, 0, 2);
}

// FUNCTION: SpinTires.exe 0x00bdfed0 _FUN_00bdfed0 size=46
// RELOC: 0xb DIR32 _g_00bf5d30
// RELOC: 0x1a DIR32 _g_00cc0a7c
// RELOC: 0x1f DIR32 _g_00bf5e14
// RELOC: 0x24 DIR32 _g_00cc1b20
// RELOC: 0x29 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdfed0() {
    ((CtorObj*)&g_00cc1b20)->Init13((int)&g_00bf5e14, (int)&g_00cc0a7c, 44, 0, 0, 0, 0, (int)&g_00bf5d30, 3, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdff40 _FUN_00bdff40 size=43
// RELOC: 0xb DIR32 _g_00bf5d78
// RELOC: 0x1c DIR32 _g_00bf5e4c
// RELOC: 0x21 DIR32 _g_00cc1b68
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdff40() {
    ((CtorObj*)&g_00cc1b68)->Init13((int)&g_00bf5e4c, 0, 8, 0, 0, 0, 0, (int)&g_00bf5d78, 2, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdff70 _FUN_00bdff70 size=43
// RELOC: 0xb DIR32 _g_00bf5dd4
// RELOC: 0x1c DIR32 _g_00bf5e8c
// RELOC: 0x21 DIR32 _g_00cc1b98
// RELOC: 0x26 REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdff70() {
    ((CtorObj*)&g_00cc1b98)->Init13((int)&g_00bf5e8c, 0, 16, 0, 0, 0, 0, (int)&g_00bf5dd4, 1, 0, 0, 0, 0);
}

// FUNCTION: SpinTires.exe 0x00bdffb0 _FUN_00bdffb0 size=52
// RELOC: 0x7 DIR32 _g_00bf5dec
// RELOC: 0xe DIR32 _g_00c9f938
// RELOC: 0x15 DIR32 _g_00bf5dc0
// RELOC: 0x20 DIR32 _g_00cc0a7c
// RELOC: 0x25 DIR32 _g_00bf5eb8
// RELOC: 0x2a DIR32 _g_00cc1bc8
// RELOC: 0x2f REL32 ?Init13@CtorObj@@QAEXHHHHHHHHHHHHH@Z
extern "C" void __cdecl FUN_00bdffb0() {
    ((CtorObj*)&g_00cc1bc8)->Init13((int)&g_00bf5eb8, (int)&g_00cc0a7c, 48, 0, 0, (int)&g_00bf5dc0, 1, (int)&g_00c9f938, 3, (int)&g_00bf5dec, 0, 0, 0);
}

// ---------------------------------------------------------------------------
// Whole-block dword copies (`rep movsl` over a fixed element count).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00bda870 _FUN_00bda870 size=22
// RELOC: 0x8 DIR32 _g_00cb38b0
// RELOC: 0xd DIR32 _g_00ccd520
extern "C" void __cdecl FUN_00bda870() {
    memcpy(&g_00ccd520, &g_00cb38b0, 64);
}

// FUNCTION: SpinTires.exe 0x00bdabf0 _FUN_00bdabf0 size=22
// RELOC: 0x8 DIR32 _g_00cb38b0
// RELOC: 0xd DIR32 _g_00ccdcf8
extern "C" void __cdecl FUN_00bdabf0() {
    memcpy(&g_00ccdcf8, &g_00cb38b0, 64);
}

// ---------------------------------------------------------------------------
// Normalize a stack-built direction vector into a global Vec3.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00bda390 _FUN_00bda390 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cccd00
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bda390() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cccd00, &v);
}

// FUNCTION: SpinTires.exe 0x00bda440 _FUN_00bda440 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cccd34
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bda440() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cccd34, &v);
}

// FUNCTION: SpinTires.exe 0x00bda4f0 _FUN_00bda4f0 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cccd68
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bda4f0() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cccd68, &v);
}

// FUNCTION: SpinTires.exe 0x00bdac10 _FUN_00bdac10 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00ccdd38
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdac10() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00ccdd38, &v);
}

// FUNCTION: SpinTires.exe 0x00bdb080 _FUN_00bdb080 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00ccdea4
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdb080() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00ccdea4, &v);
}

// FUNCTION: SpinTires.exe 0x00bdb170 _FUN_00bdb170 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00ccdf10
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdb170() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00ccdf10, &v);
}

// FUNCTION: SpinTires.exe 0x00bdb3d0 _FUN_00bdb3d0 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00ccdfd4
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdb3d0() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00ccdfd4, &v);
}

// FUNCTION: SpinTires.exe 0x00bdb500 _FUN_00bdb500 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cce038
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdb500() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cce038, &v);
}

// FUNCTION: SpinTires.exe 0x00bdb6e0 _FUN_00bdb6e0 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cce270
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdb6e0() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cce270, &v);
}

// FUNCTION: SpinTires.exe 0x00bdb830 _FUN_00bdb830 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cce2f4
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdb830() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cce2f4, &v);
}

// FUNCTION: SpinTires.exe 0x00bdb8e0 _FUN_00bdb8e0 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cce32c
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdb8e0() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cce32c, &v);
}

// FUNCTION: SpinTires.exe 0x00bdb910 _FUN_00bdb910 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cce338
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdb910() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cce338, &v);
}

// FUNCTION: SpinTires.exe 0x00bdb960 _FUN_00bdb960 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cce360
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdb960() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cce360, &v);
}

// FUNCTION: SpinTires.exe 0x00bdba10 _FUN_00bdba10 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cce398
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdba10() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cce398, &v);
}

// FUNCTION: SpinTires.exe 0x00bdba40 _FUN_00bdba40 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cce3a4
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdba40() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cce3a4, &v);
}

// FUNCTION: SpinTires.exe 0x00bdbb10 _FUN_00bdbb10 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cce3f0
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdbb10() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cce3f0, &v);
}

// FUNCTION: SpinTires.exe 0x00bdbbc0 _FUN_00bdbbc0 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cce424
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdbbc0() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cce424, &v);
}

// FUNCTION: SpinTires.exe 0x00bdbc70 _FUN_00bdbc70 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cce458
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdbc70() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cce458, &v);
}

// FUNCTION: SpinTires.exe 0x00bdbde0 _FUN_00bdbde0 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cce528
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdbde0() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cce528, &v);
}

// FUNCTION: SpinTires.exe 0x00bdbef0 _FUN_00bdbef0 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cce5ac
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdbef0() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cce5ac, &v);
}

// FUNCTION: SpinTires.exe 0x00bdbf80 _FUN_00bdbf80 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cce608
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdbf80() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cce608, &v);
}

// FUNCTION: SpinTires.exe 0x00bdc410 _FUN_00bdc410 size=42
// RELOC: 0xe DIR32 _g_00c56e28
// RELOC: 0x13 DIR32 _g_00cce7b4
// RELOC: 0x22 REL32 _D3DXVec3Normalize@8
extern "C" void __cdecl FUN_00bdc410() {
    Vec3 v;
    v.x = 1.0f;
    v.y = g_00c56e28;
    v.z = 0.0f;
    D3DXVec3Normalize(&g_00cce7b4, &v);
}

// ---------------------------------------------------------------------------
// Construct a named sub-object, then register its teardown routine.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00bdd7c0 _FUN_00bdd7c0 size=24
// RELOC: 0x3 DIR32 _g_00cceda0
// RELOC: 0x8 REL32 ?Call1@CallObj@@QAEXH@Z
// RELOC: 0xd DIR32 _FUN_00be99e0
extern "C" void __cdecl FUN_00bdd7c0() {
    ((CallObj*)&g_00cceda0)->Call1(0);
    atexit(FUN_00be99e0);
}

// FUNCTION: SpinTires.exe 0x00bdd7e0 _FUN_00bdd7e0 size=24
// RELOC: 0x3 DIR32 _g_00ccedc0
// RELOC: 0x8 REL32 ?Call1@CallObj@@QAEXH@Z
// RELOC: 0xd DIR32 _FUN_00be99f0
extern "C" void __cdecl FUN_00bdd7e0() {
    ((CallObj*)&g_00ccedc0)->Call1(0);
    atexit(FUN_00be99f0);
}

// FUNCTION: SpinTires.exe 0x00bdca80 _FUN_00bdca80 size=22
// RELOC: 0x1 DIR32 _g_00cce934
// RELOC: 0xb DIR32 _FUN_00be96c0
extern "C" void __cdecl FUN_00bdca80() {
    FUN_00416610(&g_00cce934);
    atexit(FUN_00be96c0);
}

// ---------------------------------------------------------------------------
// Allocate a TLS slot once, remember it, and register the release routine.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00bddd60 _FUN_00bddd60 size=23
// RELOC: 0x2 DIR32 __imp__TlsAlloc@0
// RELOC: 0x7 DIR32 _FUN_00bea000
// RELOC: 0xc DIR32 _g_00cba834
extern "C" void __cdecl FUN_00bddd60() {
    g_00cba834 = TlsAlloc();
    atexit(FUN_00bea000);
}

// FUNCTION: SpinTires.exe 0x00bddd90 _FUN_00bddd90 size=23
// RELOC: 0x2 DIR32 __imp__TlsAlloc@0
// RELOC: 0x7 DIR32 _FUN_00bea010
// RELOC: 0xc DIR32 _g_00cba83c
extern "C" void __cdecl FUN_00bddd90() {
    g_00cba83c = TlsAlloc();
    atexit(FUN_00bea010);
}

// FUNCTION: SpinTires.exe 0x00bdde00 _FUN_00bdde00 size=23
// RELOC: 0x2 DIR32 __imp__TlsAlloc@0
// RELOC: 0x7 DIR32 _FUN_00bea050
// RELOC: 0xc DIR32 _g_00cc02c8
extern "C" void __cdecl FUN_00bdde00() {
    g_00cc02c8 = TlsAlloc();
    atexit(FUN_00bea050);
}

// FUNCTION: SpinTires.exe 0x00bde8c0 _FUN_00bde8c0 size=23
// RELOC: 0x2 DIR32 __imp__TlsAlloc@0
// RELOC: 0x7 DIR32 _FUN_00bea070
// RELOC: 0xc DIR32 _g_00cc0bd8
extern "C" void __cdecl FUN_00bde8c0() {
    g_00cc0bd8 = TlsAlloc();
    atexit(FUN_00bea070);
}

// ---------------------------------------------------------------------------
// Run one initializer, then fill a table of pointers and counts.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00bddd80 _FUN_00bddd80 size=11
// RELOC: 0x1 REL32 _FUN_00595200
// RELOC: 0x6 DIR32 _g_00c9cf58
extern "C" void __cdecl FUN_00bddd80() {
    u32 r = FUN_00595200();
    g_00c9cf58 = r;
}

// FUNCTION: SpinTires.exe 0x00bde4c0 _FUN_00bde4c0 size=61
// RELOC: 0x1 REL32 _FUN_0059f1c0
// RELOC: 0x7 DIR32 _g_00cc08cc
// RELOC: 0xb DIR32 _g_00bef74c
// RELOC: 0x11 DIR32 _g_00cc08d0
// RELOC: 0x15 DIR32 _g_00bef760
// RELOC: 0x1b DIR32 _g_00cc08d4
// RELOC: 0x1f DIR32 _g_0059f190
// RELOC: 0x25 DIR32 _g_00cc08d8
// RELOC: 0x29 DIR32 _g_0059f1b0
// RELOC: 0x2e DIR32 _g_00cc08dc
// RELOC: 0x34 DIR32 _g_00cc08e0
extern "C" void __cdecl FUN_00bde4c0() {
    u32 r = FUN_0059f1c0();
    g_00cc08cc = (u32)&g_00bef74c;
    g_00cc08d0 = (u32)&g_00bef760;
    g_00cc08d4 = (u32)&g_0059f190;
    g_00cc08d8 = (u32)&g_0059f1b0;
    g_00cc08dc = r;
    g_00cc08e0 = 0xcu;
}

// FUNCTION: SpinTires.exe 0x00bde530 _FUN_00bde530 size=61
// RELOC: 0x1 REL32 _FUN_0059f330
// RELOC: 0x7 DIR32 _g_00cc0914
// RELOC: 0xb DIR32 _g_00bef774
// RELOC: 0x11 DIR32 _g_00cc0918
// RELOC: 0x15 DIR32 _g_00bef788
// RELOC: 0x1b DIR32 _g_00cc091c
// RELOC: 0x1f DIR32 _g_0059f310
// RELOC: 0x25 DIR32 _g_00cc0920
// RELOC: 0x29 DIR32 _g_0059f200
// RELOC: 0x2e DIR32 _g_00cc0924
// RELOC: 0x34 DIR32 _g_00cc0928
extern "C" void __cdecl FUN_00bde530() {
    u32 r = FUN_0059f330();
    g_00cc0914 = (u32)&g_00bef774;
    g_00cc0918 = (u32)&g_00bef788;
    g_00cc091c = (u32)&g_0059f310;
    g_00cc0920 = (u32)&g_0059f200;
    g_00cc0924 = r;
    g_00cc0928 = 0x70u;
}

// FUNCTION: SpinTires.exe 0x00bde700 _FUN_00bde700 size=61
// RELOC: 0x1 REL32 _FUN_0059fb90
// RELOC: 0x7 DIR32 _g_00cc0aac
// RELOC: 0xb DIR32 _g_00bef8b8
// RELOC: 0x11 DIR32 _g_00cc0ab0
// RELOC: 0x15 DIR32 _g_00bef8cc
// RELOC: 0x1b DIR32 _g_00cc0ab4
// RELOC: 0x1f DIR32 _g_0059fb70
// RELOC: 0x25 DIR32 _g_00cc0ab8
// RELOC: 0x29 DIR32 _g_0059fb80
// RELOC: 0x2e DIR32 _g_00cc0abc
// RELOC: 0x34 DIR32 _g_00cc0ac0
extern "C" void __cdecl FUN_00bde700() {
    u32 r = FUN_0059fb90();
    g_00cc0aac = (u32)&g_00bef8b8;
    g_00cc0ab0 = (u32)&g_00bef8cc;
    g_00cc0ab4 = (u32)&g_0059fb70;
    g_00cc0ab8 = (u32)&g_0059fb80;
    g_00cc0abc = r;
    g_00cc0ac0 = 0x8u;
}

// FUNCTION: SpinTires.exe 0x00bde850 _FUN_00bde850 size=61
// RELOC: 0x1 REL32 _FUN_0059fd20
// RELOC: 0x7 DIR32 _g_00cc0bb4
// RELOC: 0xb DIR32 _g_00befba8
// RELOC: 0x11 DIR32 _g_00cc0bb8
// RELOC: 0x15 DIR32 _g_00befbc4
// RELOC: 0x1b DIR32 _g_00cc0bbc
// RELOC: 0x1f DIR32 _g_0059fd10
// RELOC: 0x25 DIR32 _g_00cc0bc0
// RELOC: 0x29 DIR32 _g_0059fc80
// RELOC: 0x2e DIR32 _g_00cc0bc4
// RELOC: 0x34 DIR32 _g_00cc0bc8
extern "C" void __cdecl FUN_00bde850() {
    u32 r = FUN_0059fd20();
    g_00cc0bb4 = (u32)&g_00befba8;
    g_00cc0bb8 = (u32)&g_00befbc4;
    g_00cc0bbc = (u32)&g_0059fd10;
    g_00cc0bc0 = (u32)&g_0059fc80;
    g_00cc0bc4 = r;
    g_00cc0bc8 = 0x18u;
}

// FUNCTION: SpinTires.exe 0x00bdeb20 _FUN_00bdeb20 size=61
// RELOC: 0x1 REL32 _FUN_005c4230
// RELOC: 0x7 DIR32 _g_00cc0e54
// RELOC: 0xb DIR32 _g_00bf1fa0
// RELOC: 0x11 DIR32 _g_00cc0e58
// RELOC: 0x15 DIR32 _g_00bf1fb8
// RELOC: 0x1b DIR32 _g_00cc0e5c
// RELOC: 0x1f DIR32 _g_005c4200
// RELOC: 0x25 DIR32 _g_00cc0e60
// RELOC: 0x29 DIR32 _g_005c4220
// RELOC: 0x2e DIR32 _g_00cc0e64
// RELOC: 0x34 DIR32 _g_00cc0e68
extern "C" void __cdecl FUN_00bdeb20() {
    u32 r = FUN_005c4230();
    g_00cc0e54 = (u32)&g_00bf1fa0;
    g_00cc0e58 = (u32)&g_00bf1fb8;
    g_00cc0e5c = (u32)&g_005c4200;
    g_00cc0e60 = (u32)&g_005c4220;
    g_00cc0e64 = r;
    g_00cc0e68 = 0x1cu;
}

// FUNCTION: SpinTires.exe 0x00bdeb90 _FUN_00bdeb90 size=61
// RELOC: 0x1 REL32 _FUN_005c4290
// RELOC: 0x7 DIR32 _g_00cc0e9c
// RELOC: 0xb DIR32 _g_00bf1fd0
// RELOC: 0x11 DIR32 _g_00cc0ea0
// RELOC: 0x15 DIR32 _g_00bf1fec
// RELOC: 0x1b DIR32 _g_00cc0ea4
// RELOC: 0x1f DIR32 _g_005c4260
// RELOC: 0x25 DIR32 _g_00cc0ea8
// RELOC: 0x29 DIR32 _g_005c4280
// RELOC: 0x2e DIR32 _g_00cc0eac
// RELOC: 0x34 DIR32 _g_00cc0eb0
extern "C" void __cdecl FUN_00bdeb90() {
    u32 r = FUN_005c4290();
    g_00cc0e9c = (u32)&g_00bf1fd0;
    g_00cc0ea0 = (u32)&g_00bf1fec;
    g_00cc0ea4 = (u32)&g_005c4260;
    g_00cc0ea8 = (u32)&g_005c4280;
    g_00cc0eac = r;
    g_00cc0eb0 = 0x28u;
}

// FUNCTION: SpinTires.exe 0x00bdec60 _FUN_00bdec60 size=61
// RELOC: 0x1 REL32 _FUN_005c7c50
// RELOC: 0x7 DIR32 _g_00cc0f44
// RELOC: 0xb DIR32 _g_00bf3ca8
// RELOC: 0x11 DIR32 _g_00cc0f48
// RELOC: 0x15 DIR32 _g_00bf3cc4
// RELOC: 0x1b DIR32 _g_00cc0f4c
// RELOC: 0x1f DIR32 _g_005c7c20
// RELOC: 0x25 DIR32 _g_00cc0f50
// RELOC: 0x29 DIR32 _g_005c7c40
// RELOC: 0x2e DIR32 _g_00cc0f54
// RELOC: 0x34 DIR32 _g_00cc0f58
extern "C" void __cdecl FUN_00bdec60() {
    u32 r = FUN_005c7c50();
    g_00cc0f44 = (u32)&g_00bf3ca8;
    g_00cc0f48 = (u32)&g_00bf3cc4;
    g_00cc0f4c = (u32)&g_005c7c20;
    g_00cc0f50 = (u32)&g_005c7c40;
    g_00cc0f54 = r;
    g_00cc0f58 = 0x18u;
}

// FUNCTION: SpinTires.exe 0x00bdece0 _FUN_00bdece0 size=61
// RELOC: 0x1 REL32 _FUN_005c84a0
// RELOC: 0x7 DIR32 _g_00cc0f8c
// RELOC: 0xb DIR32 _g_00bf3ce0
// RELOC: 0x11 DIR32 _g_00cc0f90
// RELOC: 0x15 DIR32 _g_00bf3cf4
// RELOC: 0x1b DIR32 _g_00cc0f94
// RELOC: 0x1f DIR32 _g_005c8490
// RELOC: 0x25 DIR32 _g_00cc0f98
// RELOC: 0x29 DIR32 _g_005c7c80
// RELOC: 0x2e DIR32 _g_00cc0f9c
// RELOC: 0x34 DIR32 _g_00cc0fa0
extern "C" void __cdecl FUN_00bdece0() {
    u32 r = FUN_005c84a0();
    g_00cc0f8c = (u32)&g_00bf3ce0;
    g_00cc0f90 = (u32)&g_00bf3cf4;
    g_00cc0f94 = (u32)&g_005c8490;
    g_00cc0f98 = (u32)&g_005c7c80;
    g_00cc0f9c = r;
    g_00cc0fa0 = 0x18u;
}

// FUNCTION: SpinTires.exe 0x00bded60 _FUN_00bded60 size=61
// RELOC: 0x1 REL32 _FUN_005c84c0
// RELOC: 0x7 DIR32 _g_00cc0fd4
// RELOC: 0xb DIR32 _g_00bf3d08
// RELOC: 0x11 DIR32 _g_00cc0fd8
// RELOC: 0x15 DIR32 _g_00bf3d1c
// RELOC: 0x1b DIR32 _g_00cc0fdc
// RELOC: 0x1f DIR32 _g_005c84b0
// RELOC: 0x25 DIR32 _g_00cc0fe0
// RELOC: 0x29 DIR32 _g_005c7ca0
// RELOC: 0x2e DIR32 _g_00cc0fe4
// RELOC: 0x34 DIR32 _g_00cc0fe8
extern "C" void __cdecl FUN_00bded60() {
    u32 r = FUN_005c84c0();
    g_00cc0fd4 = (u32)&g_00bf3d08;
    g_00cc0fd8 = (u32)&g_00bf3d1c;
    g_00cc0fdc = (u32)&g_005c84b0;
    g_00cc0fe0 = (u32)&g_005c7ca0;
    g_00cc0fe4 = r;
    g_00cc0fe8 = 0x18u;
}

// FUNCTION: SpinTires.exe 0x00bdedd0 _FUN_00bdedd0 size=61
// RELOC: 0x1 REL32 _FUN_005c84e0
// RELOC: 0x7 DIR32 _g_00cc101c
// RELOC: 0xb DIR32 _g_00bf3d30
// RELOC: 0x11 DIR32 _g_00cc1020
// RELOC: 0x15 DIR32 _g_00bf3d48
// RELOC: 0x1b DIR32 _g_00cc1024
// RELOC: 0x1f DIR32 _g_005c84d0
// RELOC: 0x25 DIR32 _g_00cc1028
// RELOC: 0x29 DIR32 _g_005c7cc0
// RELOC: 0x2e DIR32 _g_00cc102c
// RELOC: 0x34 DIR32 _g_00cc1030
extern "C" void __cdecl FUN_00bdedd0() {
    u32 r = FUN_005c84e0();
    g_00cc101c = (u32)&g_00bf3d30;
    g_00cc1020 = (u32)&g_00bf3d48;
    g_00cc1024 = (u32)&g_005c84d0;
    g_00cc1028 = (u32)&g_005c7cc0;
    g_00cc102c = r;
    g_00cc1030 = 0x14u;
}

// FUNCTION: SpinTires.exe 0x00bdee50 _FUN_00bdee50 size=61
// RELOC: 0x1 REL32 _FUN_005c8500
// RELOC: 0x7 DIR32 _g_00cc1064
// RELOC: 0xb DIR32 _g_00bf3d60
// RELOC: 0x11 DIR32 _g_00cc1068
// RELOC: 0x15 DIR32 _g_00bf3d74
// RELOC: 0x1b DIR32 _g_00cc106c
// RELOC: 0x1f DIR32 _g_005c84f0
// RELOC: 0x25 DIR32 _g_00cc1070
// RELOC: 0x29 DIR32 _g_005c7ce0
// RELOC: 0x2e DIR32 _g_00cc1074
// RELOC: 0x34 DIR32 _g_00cc1078
extern "C" void __cdecl FUN_00bdee50() {
    u32 r = FUN_005c8500();
    g_00cc1064 = (u32)&g_00bf3d60;
    g_00cc1068 = (u32)&g_00bf3d74;
    g_00cc106c = (u32)&g_005c84f0;
    g_00cc1070 = (u32)&g_005c7ce0;
    g_00cc1074 = r;
    g_00cc1078 = 0x18u;
}

// FUNCTION: SpinTires.exe 0x00bdef20 _FUN_00bdef20 size=61
// RELOC: 0x1 REL32 _FUN_005c8930
// RELOC: 0x7 DIR32 _g_00cc110c
// RELOC: 0xb DIR32 _g_00bf3dd0
// RELOC: 0x11 DIR32 _g_00cc1110
// RELOC: 0x15 DIR32 _g_00bf3de4
// RELOC: 0x1b DIR32 _g_00cc1114
// RELOC: 0x1f DIR32 _g_005c8920
// RELOC: 0x25 DIR32 _g_00cc1118
// RELOC: 0x29 DIR32 _g_005c7d40
// RELOC: 0x2e DIR32 _g_00cc111c
// RELOC: 0x34 DIR32 _g_00cc1120
extern "C" void __cdecl FUN_00bdef20() {
    u32 r = FUN_005c8930();
    g_00cc110c = (u32)&g_00bf3dd0;
    g_00cc1110 = (u32)&g_00bf3de4;
    g_00cc1114 = (u32)&g_005c8920;
    g_00cc1118 = (u32)&g_005c7d40;
    g_00cc111c = r;
    g_00cc1120 = 0x14u;
}

// FUNCTION: SpinTires.exe 0x00bdef90 _FUN_00bdef90 size=61
// RELOC: 0x1 REL32 _FUN_005c8520
// RELOC: 0x7 DIR32 _g_00cc1154
// RELOC: 0xb DIR32 _g_00bf3df8
// RELOC: 0x11 DIR32 _g_00cc1158
// RELOC: 0x15 DIR32 _g_00bf3e10
// RELOC: 0x1b DIR32 _g_00cc115c
// RELOC: 0x1f DIR32 _g_005c8510
// RELOC: 0x25 DIR32 _g_00cc1160
// RELOC: 0x29 DIR32 _g_005c7d60
// RELOC: 0x2e DIR32 _g_00cc1164
// RELOC: 0x34 DIR32 _g_00cc1168
extern "C" void __cdecl FUN_00bdef90() {
    u32 r = FUN_005c8520();
    g_00cc1154 = (u32)&g_00bf3df8;
    g_00cc1158 = (u32)&g_00bf3e10;
    g_00cc115c = (u32)&g_005c8510;
    g_00cc1160 = (u32)&g_005c7d60;
    g_00cc1164 = r;
    g_00cc1168 = 0x20u;
}

// FUNCTION: SpinTires.exe 0x00bdf030 _FUN_00bdf030 size=61
// RELOC: 0x1 REL32 _FUN_005c87c0
// RELOC: 0x7 DIR32 _g_00cc11cc
// RELOC: 0xb DIR32 _g_00bf3e48
// RELOC: 0x11 DIR32 _g_00cc11d0
// RELOC: 0x15 DIR32 _g_00bf3e50
// RELOC: 0x1b DIR32 _g_00cc11d4
// RELOC: 0x1f DIR32 _g_005c87b0
// RELOC: 0x25 DIR32 _g_00cc11d8
// RELOC: 0x29 DIR32 _g_005c7db0
// RELOC: 0x2e DIR32 _g_00cc11dc
// RELOC: 0x34 DIR32 _g_00cc11e0
extern "C" void __cdecl FUN_00bdf030() {
    u32 r = FUN_005c87c0();
    g_00cc11cc = (u32)&g_00bf3e48;
    g_00cc11d0 = (u32)&g_00bf3e50;
    g_00cc11d4 = (u32)&g_005c87b0;
    g_00cc11d8 = (u32)&g_005c7db0;
    g_00cc11dc = r;
    g_00cc11e0 = 0x14u;
}

// FUNCTION: SpinTires.exe 0x00bdf0a0 _FUN_00bdf0a0 size=61
// RELOC: 0x1 REL32 _FUN_005c8540
// RELOC: 0x7 DIR32 _g_00cc1214
// RELOC: 0xb DIR32 _g_00bf3e5c
// RELOC: 0x11 DIR32 _g_00cc1218
// RELOC: 0x15 DIR32 _g_00bf3e74
// RELOC: 0x1b DIR32 _g_00cc121c
// RELOC: 0x1f DIR32 _g_005c8530
// RELOC: 0x25 DIR32 _g_00cc1220
// RELOC: 0x29 DIR32 _g_005c7dd0
// RELOC: 0x2e DIR32 _g_00cc1224
// RELOC: 0x34 DIR32 _g_00cc1228
extern "C" void __cdecl FUN_00bdf0a0() {
    u32 r = FUN_005c8540();
    g_00cc1214 = (u32)&g_00bf3e5c;
    g_00cc1218 = (u32)&g_00bf3e74;
    g_00cc121c = (u32)&g_005c8530;
    g_00cc1220 = (u32)&g_005c7dd0;
    g_00cc1224 = r;
    g_00cc1228 = 0x24u;
}

// FUNCTION: SpinTires.exe 0x00bdf110 _FUN_00bdf110 size=61
// RELOC: 0x1 REL32 _FUN_005c8560
// RELOC: 0x7 DIR32 _g_00cc125c
// RELOC: 0xb DIR32 _g_00bf3e90
// RELOC: 0x11 DIR32 _g_00cc1260
// RELOC: 0x15 DIR32 _g_00bf3ea8
// RELOC: 0x1b DIR32 _g_00cc1264
// RELOC: 0x1f DIR32 _g_005c8550
// RELOC: 0x25 DIR32 _g_00cc1268
// RELOC: 0x29 DIR32 _g_005c7df0
// RELOC: 0x2e DIR32 _g_00cc126c
// RELOC: 0x34 DIR32 _g_00cc1270
extern "C" void __cdecl FUN_00bdf110() {
    u32 r = FUN_005c8560();
    g_00cc125c = (u32)&g_00bf3e90;
    g_00cc1260 = (u32)&g_00bf3ea8;
    g_00cc1264 = (u32)&g_005c8550;
    g_00cc1268 = (u32)&g_005c7df0;
    g_00cc126c = r;
    g_00cc1270 = 0x20u;
}

// FUNCTION: SpinTires.exe 0x00bdf180 _FUN_00bdf180 size=61
// RELOC: 0x1 REL32 _FUN_005c8850
// RELOC: 0x7 DIR32 _g_00cc12a4
// RELOC: 0xb DIR32 _g_00bf3ec0
// RELOC: 0x11 DIR32 _g_00cc12a8
// RELOC: 0x15 DIR32 _g_00bf3edc
// RELOC: 0x1b DIR32 _g_00cc12ac
// RELOC: 0x1f DIR32 _g_005c8840
// RELOC: 0x25 DIR32 _g_00cc12b0
// RELOC: 0x29 DIR32 _g_005c7e10
// RELOC: 0x2e DIR32 _g_00cc12b4
// RELOC: 0x34 DIR32 _g_00cc12b8
extern "C" void __cdecl FUN_00bdf180() {
    u32 r = FUN_005c8850();
    g_00cc12a4 = (u32)&g_00bf3ec0;
    g_00cc12a8 = (u32)&g_00bf3edc;
    g_00cc12ac = (u32)&g_005c8840;
    g_00cc12b0 = (u32)&g_005c7e10;
    g_00cc12b4 = r;
    g_00cc12b8 = 0x20u;
}

// FUNCTION: SpinTires.exe 0x00bdf1f0 _FUN_00bdf1f0 size=61
// RELOC: 0x1 REL32 _FUN_005c7e50
// RELOC: 0x7 DIR32 _g_00cc12ec
// RELOC: 0xb DIR32 _g_00bf3ef8
// RELOC: 0x11 DIR32 _g_00cc12f0
// RELOC: 0x15 DIR32 _g_00bf3f04
// RELOC: 0x1b DIR32 _g_00cc12f4
// RELOC: 0x1f DIR32 _g_005c7e30
// RELOC: 0x25 DIR32 _g_00cc12f8
// RELOC: 0x29 DIR32 _g_005c7e40
// RELOC: 0x2e DIR32 _g_00cc12fc
// RELOC: 0x34 DIR32 _g_00cc1300
extern "C" void __cdecl FUN_00bdf1f0() {
    u32 r = FUN_005c7e50();
    g_00cc12ec = (u32)&g_00bf3ef8;
    g_00cc12f0 = (u32)&g_00bf3f04;
    g_00cc12f4 = (u32)&g_005c7e30;
    g_00cc12f8 = (u32)&g_005c7e40;
    g_00cc12fc = r;
    g_00cc1300 = 0x50u;
}

// FUNCTION: SpinTires.exe 0x00bdf290 _FUN_00bdf290 size=61
// RELOC: 0x1 REL32 _FUN_005c7ee0
// RELOC: 0x7 DIR32 _g_00cc1364
// RELOC: 0xb DIR32 _g_00bf3f44
// RELOC: 0x11 DIR32 _g_00cc1368
// RELOC: 0x15 DIR32 _g_00bf3f54
// RELOC: 0x1b DIR32 _g_00cc136c
// RELOC: 0x1f DIR32 _g_005c7eb0
// RELOC: 0x25 DIR32 _g_00cc1370
// RELOC: 0x29 DIR32 _g_005c7ed0
// RELOC: 0x2e DIR32 _g_00cc1374
// RELOC: 0x34 DIR32 _g_00cc1378
extern "C" void __cdecl FUN_00bdf290() {
    u32 r = FUN_005c7ee0();
    g_00cc1364 = (u32)&g_00bf3f44;
    g_00cc1368 = (u32)&g_00bf3f54;
    g_00cc136c = (u32)&g_005c7eb0;
    g_00cc1370 = (u32)&g_005c7ed0;
    g_00cc1374 = r;
    g_00cc1378 = 0x14u;
}

// FUNCTION: SpinTires.exe 0x00bdf330 _FUN_00bdf330 size=61
// RELOC: 0x1 REL32 _FUN_005c8970
// RELOC: 0x7 DIR32 _g_00cc13dc
// RELOC: 0xb DIR32 _g_00bf3f98
// RELOC: 0x11 DIR32 _g_00cc13e0
// RELOC: 0x15 DIR32 _g_00bf3fa0
// RELOC: 0x1b DIR32 _g_00cc13e4
// RELOC: 0x1f DIR32 _g_005c8940
// RELOC: 0x25 DIR32 _g_00cc13e8
// RELOC: 0x29 DIR32 _g_005c7f40
// RELOC: 0x2e DIR32 _g_00cc13ec
// RELOC: 0x34 DIR32 _g_00cc13f0
extern "C" void __cdecl FUN_00bdf330() {
    u32 r = FUN_005c8970();
    g_00cc13dc = (u32)&g_00bf3f98;
    g_00cc13e0 = (u32)&g_00bf3fa0;
    g_00cc13e4 = (u32)&g_005c8940;
    g_00cc13e8 = (u32)&g_005c7f40;
    g_00cc13ec = r;
    g_00cc13f0 = 0x48u;
}

// FUNCTION: SpinTires.exe 0x00bdf3c0 _FUN_00bdf3c0 size=61
// RELOC: 0x1 REL32 _FUN_005c83f0
// RELOC: 0x7 DIR32 _g_00cc1424
// RELOC: 0xb DIR32 _g_00bf3fc0
// RELOC: 0x11 DIR32 _g_00cc1428
// RELOC: 0x15 DIR32 _g_00bf3fcc
// RELOC: 0x1b DIR32 _g_00cc142c
// RELOC: 0x1f DIR32 _g_005c83e0
// RELOC: 0x25 DIR32 _g_00cc1430
// RELOC: 0x29 DIR32 _g_005c7f60
// RELOC: 0x2e DIR32 _g_00cc1434
// RELOC: 0x34 DIR32 _g_00cc1438
extern "C" void __cdecl FUN_00bdf3c0() {
    u32 r = FUN_005c83f0();
    g_00cc1424 = (u32)&g_00bf3fc0;
    g_00cc1428 = (u32)&g_00bf3fcc;
    g_00cc142c = (u32)&g_005c83e0;
    g_00cc1430 = (u32)&g_005c7f60;
    g_00cc1434 = r;
    g_00cc1438 = 0x40u;
}

// FUNCTION: SpinTires.exe 0x00bdf4b0 _FUN_00bdf4b0 size=61
// RELOC: 0x1 REL32 _FUN_005c89d0
// RELOC: 0x7 DIR32 _g_00cc14cc
// RELOC: 0xb DIR32 _g_00bf4048
// RELOC: 0x11 DIR32 _g_00cc14d0
// RELOC: 0x15 DIR32 _g_00bf4054
// RELOC: 0x1b DIR32 _g_00cc14d4
// RELOC: 0x1f DIR32 _g_005c89b0
// RELOC: 0x25 DIR32 _g_00cc14d8
// RELOC: 0x29 DIR32 _g_005c7fc0
// RELOC: 0x2e DIR32 _g_00cc14dc
// RELOC: 0x34 DIR32 _g_00cc14e0
extern "C" void __cdecl FUN_00bdf4b0() {
    u32 r = FUN_005c89d0();
    g_00cc14cc = (u32)&g_00bf4048;
    g_00cc14d0 = (u32)&g_00bf4054;
    g_00cc14d4 = (u32)&g_005c89b0;
    g_00cc14d8 = (u32)&g_005c7fc0;
    g_00cc14dc = r;
    g_00cc14e0 = 0x90u;
}

// FUNCTION: SpinTires.exe 0x00bdf540 _FUN_00bdf540 size=61
// RELOC: 0x1 REL32 _FUN_005c8590
// RELOC: 0x7 DIR32 _g_00cc1514
// RELOC: 0xb DIR32 _g_00bf4064
// RELOC: 0x11 DIR32 _g_00cc1518
// RELOC: 0x15 DIR32 _g_00bf4078
// RELOC: 0x1b DIR32 _g_00cc151c
// RELOC: 0x1f DIR32 _g_005c8570
// RELOC: 0x25 DIR32 _g_00cc1520
// RELOC: 0x29 DIR32 _g_005c7fe0
// RELOC: 0x2e DIR32 _g_00cc1524
// RELOC: 0x34 DIR32 _g_00cc1528
extern "C" void __cdecl FUN_00bdf540() {
    u32 r = FUN_005c8590();
    g_00cc1514 = (u32)&g_00bf4064;
    g_00cc1518 = (u32)&g_00bf4078;
    g_00cc151c = (u32)&g_005c8570;
    g_00cc1520 = (u32)&g_005c7fe0;
    g_00cc1524 = r;
    g_00cc1528 = 0x1cu;
}

// FUNCTION: SpinTires.exe 0x00bdf5d0 _FUN_00bdf5d0 size=61
// RELOC: 0x1 REL32 _FUN_005c8600
// RELOC: 0x7 DIR32 _g_00cc155c
// RELOC: 0xb DIR32 _g_00bf40bc
// RELOC: 0x11 DIR32 _g_00cc1560
// RELOC: 0x15 DIR32 _g_00bf40d0
// RELOC: 0x1b DIR32 _g_00cc1564
// RELOC: 0x1f DIR32 _g_005c85c0
// RELOC: 0x25 DIR32 _g_00cc1568
// RELOC: 0x29 DIR32 _g_005c8000
// RELOC: 0x2e DIR32 _g_00cc156c
// RELOC: 0x34 DIR32 _g_00cc1570
extern "C" void __cdecl FUN_00bdf5d0() {
    u32 r = FUN_005c8600();
    g_00cc155c = (u32)&g_00bf40bc;
    g_00cc1560 = (u32)&g_00bf40d0;
    g_00cc1564 = (u32)&g_005c85c0;
    g_00cc1568 = (u32)&g_005c8000;
    g_00cc156c = r;
    g_00cc1570 = 0x28u;
}

// FUNCTION: SpinTires.exe 0x00bdf640 _FUN_00bdf640 size=61
// RELOC: 0x1 REL32 _FUN_005c8050
// RELOC: 0x7 DIR32 _g_00cc15a4
// RELOC: 0xb DIR32 _g_00bf40e4
// RELOC: 0x11 DIR32 _g_00cc15a8
// RELOC: 0x15 DIR32 _g_00bf40fc
// RELOC: 0x1b DIR32 _g_00cc15ac
// RELOC: 0x1f DIR32 _g_005c8020
// RELOC: 0x25 DIR32 _g_00cc15b0
// RELOC: 0x29 DIR32 _g_005c8040
// RELOC: 0x2e DIR32 _g_00cc15b4
// RELOC: 0x34 DIR32 _g_00cc15b8
extern "C" void __cdecl FUN_00bdf640() {
    u32 r = FUN_005c8050();
    g_00cc15a4 = (u32)&g_00bf40e4;
    g_00cc15a8 = (u32)&g_00bf40fc;
    g_00cc15ac = (u32)&g_005c8020;
    g_00cc15b0 = (u32)&g_005c8040;
    g_00cc15b4 = r;
    g_00cc15b8 = 0x14u;
}

// FUNCTION: SpinTires.exe 0x00bdf6b0 _FUN_00bdf6b0 size=61
// RELOC: 0x1 REL32 _FUN_005c80d0
// RELOC: 0x7 DIR32 _g_00cc15ec
// RELOC: 0xb DIR32 _g_00bf4114
// RELOC: 0x11 DIR32 _g_00cc15f0
// RELOC: 0x15 DIR32 _g_00bf4124
// RELOC: 0x1b DIR32 _g_00cc15f4
// RELOC: 0x1f DIR32 _g_005c8080
// RELOC: 0x25 DIR32 _g_00cc15f8
// RELOC: 0x29 DIR32 _g_005c80c0
// RELOC: 0x2e DIR32 _g_00cc15fc
// RELOC: 0x34 DIR32 _g_00cc1600
extern "C" void __cdecl FUN_00bdf6b0() {
    u32 r = FUN_005c80d0();
    g_00cc15ec = (u32)&g_00bf4114;
    g_00cc15f0 = (u32)&g_00bf4124;
    g_00cc15f4 = (u32)&g_005c8080;
    g_00cc15f8 = (u32)&g_005c80c0;
    g_00cc15fc = r;
    g_00cc1600 = 0x14u;
}

// FUNCTION: SpinTires.exe 0x00bdf720 _FUN_00bdf720 size=61
// RELOC: 0x1 REL32 _FUN_005c8680
// RELOC: 0x7 DIR32 _g_00cc1634
// RELOC: 0xb DIR32 _g_00bf4134
// RELOC: 0x11 DIR32 _g_00cc1638
// RELOC: 0x15 DIR32 _g_00bf4148
// RELOC: 0x1b DIR32 _g_00cc163c
// RELOC: 0x1f DIR32 _g_005c8650
// RELOC: 0x25 DIR32 _g_00cc1640
// RELOC: 0x29 DIR32 _g_005c8120
// RELOC: 0x2e DIR32 _g_00cc1644
// RELOC: 0x34 DIR32 _g_00cc1648
extern "C" void __cdecl FUN_00bdf720() {
    u32 r = FUN_005c8680();
    g_00cc1634 = (u32)&g_00bf4134;
    g_00cc1638 = (u32)&g_00bf4148;
    g_00cc163c = (u32)&g_005c8650;
    g_00cc1640 = (u32)&g_005c8120;
    g_00cc1644 = r;
    g_00cc1648 = 0x20u;
}

// FUNCTION: SpinTires.exe 0x00bdf790 _FUN_00bdf790 size=61
// RELOC: 0x1 REL32 _FUN_005c86d0
// RELOC: 0x7 DIR32 _g_00cc167c
// RELOC: 0xb DIR32 _g_00bf415c
// RELOC: 0x11 DIR32 _g_00cc1680
// RELOC: 0x15 DIR32 _g_00bf4174
// RELOC: 0x1b DIR32 _g_00cc1684
// RELOC: 0x1f DIR32 _g_005c86c0
// RELOC: 0x25 DIR32 _g_00cc1688
// RELOC: 0x29 DIR32 _g_005c8140
// RELOC: 0x2e DIR32 _g_00cc168c
// RELOC: 0x34 DIR32 _g_00cc1690
extern "C" void __cdecl FUN_00bdf790() {
    u32 r = FUN_005c86d0();
    g_00cc167c = (u32)&g_00bf415c;
    g_00cc1680 = (u32)&g_00bf4174;
    g_00cc1684 = (u32)&g_005c86c0;
    g_00cc1688 = (u32)&g_005c8140;
    g_00cc168c = r;
    g_00cc1690 = 0x14u;
}

// FUNCTION: SpinTires.exe 0x00bdf800 _FUN_00bdf800 size=61
// RELOC: 0x1 REL32 _FUN_005c86f0
// RELOC: 0x7 DIR32 _g_00cc16c4
// RELOC: 0xb DIR32 _g_00bf4190
// RELOC: 0x11 DIR32 _g_00cc16c8
// RELOC: 0x15 DIR32 _g_00bf41ac
// RELOC: 0x1b DIR32 _g_00cc16cc
// RELOC: 0x1f DIR32 _g_005c86e0
// RELOC: 0x25 DIR32 _g_00cc16d0
// RELOC: 0x29 DIR32 _g_005c8160
// RELOC: 0x2e DIR32 _g_00cc16d4
// RELOC: 0x34 DIR32 _g_00cc16d8
extern "C" void __cdecl FUN_00bdf800() {
    u32 r = FUN_005c86f0();
    g_00cc16c4 = (u32)&g_00bf4190;
    g_00cc16c8 = (u32)&g_00bf41ac;
    g_00cc16cc = (u32)&g_005c86e0;
    g_00cc16d0 = (u32)&g_005c8160;
    g_00cc16d4 = r;
    g_00cc16d8 = 0x14u;
}

// FUNCTION: SpinTires.exe 0x00bdf890 _FUN_00bdf890 size=61
// RELOC: 0x1 REL32 _FUN_005c8710
// RELOC: 0x7 DIR32 _g_00cc170c
// RELOC: 0xb DIR32 _g_00bf41cc
// RELOC: 0x11 DIR32 _g_00cc1710
// RELOC: 0x15 DIR32 _g_00bf41e8
// RELOC: 0x1b DIR32 _g_00cc1714
// RELOC: 0x1f DIR32 _g_005c8700
// RELOC: 0x25 DIR32 _g_00cc1718
// RELOC: 0x29 DIR32 _g_005c8180
// RELOC: 0x2e DIR32 _g_00cc171c
// RELOC: 0x34 DIR32 _g_00cc1720
extern "C" void __cdecl FUN_00bdf890() {
    u32 r = FUN_005c8710();
    g_00cc170c = (u32)&g_00bf41cc;
    g_00cc1710 = (u32)&g_00bf41e8;
    g_00cc1714 = (u32)&g_005c8700;
    g_00cc1718 = (u32)&g_005c8180;
    g_00cc171c = r;
    g_00cc1720 = 0x18u;
}

// FUNCTION: SpinTires.exe 0x00bdf900 _FUN_00bdf900 size=61
// RELOC: 0x1 REL32 _FUN_005c8730
// RELOC: 0x7 DIR32 _g_00cc1754
// RELOC: 0xb DIR32 _g_00bf4204
// RELOC: 0x11 DIR32 _g_00cc1758
// RELOC: 0x15 DIR32 _g_00bf421c
// RELOC: 0x1b DIR32 _g_00cc175c
// RELOC: 0x1f DIR32 _g_005c8720
// RELOC: 0x25 DIR32 _g_00cc1760
// RELOC: 0x29 DIR32 _g_005c81a0
// RELOC: 0x2e DIR32 _g_00cc1764
// RELOC: 0x34 DIR32 _g_00cc1768
extern "C" void __cdecl FUN_00bdf900() {
    u32 r = FUN_005c8730();
    g_00cc1754 = (u32)&g_00bf4204;
    g_00cc1758 = (u32)&g_00bf421c;
    g_00cc175c = (u32)&g_005c8720;
    g_00cc1760 = (u32)&g_005c81a0;
    g_00cc1764 = r;
    g_00cc1768 = 0x14u;
}

// FUNCTION: SpinTires.exe 0x00bdf970 _FUN_00bdf970 size=61
// RELOC: 0x1 REL32 _FUN_005c8750
// RELOC: 0x7 DIR32 _g_00cc179c
// RELOC: 0xb DIR32 _g_00bf4238
// RELOC: 0x11 DIR32 _g_00cc17a0
// RELOC: 0x15 DIR32 _g_00bf4254
// RELOC: 0x1b DIR32 _g_00cc17a4
// RELOC: 0x1f DIR32 _g_005c8740
// RELOC: 0x25 DIR32 _g_00cc17a8
// RELOC: 0x29 DIR32 _g_005c81c0
// RELOC: 0x2e DIR32 _g_00cc17ac
// RELOC: 0x34 DIR32 _g_00cc17b0
extern "C" void __cdecl FUN_00bdf970() {
    u32 r = FUN_005c8750();
    g_00cc179c = (u32)&g_00bf4238;
    g_00cc17a0 = (u32)&g_00bf4254;
    g_00cc17a4 = (u32)&g_005c8740;
    g_00cc17a8 = (u32)&g_005c81c0;
    g_00cc17ac = r;
    g_00cc17b0 = 0x14u;
}

// FUNCTION: SpinTires.exe 0x00bdf9e0 _FUN_00bdf9e0 size=61
// RELOC: 0x1 REL32 _FUN_005c8770
// RELOC: 0x7 DIR32 _g_00cc17e4
// RELOC: 0xb DIR32 _g_00bf4270
// RELOC: 0x11 DIR32 _g_00cc17e8
// RELOC: 0x15 DIR32 _g_00bf428c
// RELOC: 0x1b DIR32 _g_00cc17ec
// RELOC: 0x1f DIR32 _g_005c8760
// RELOC: 0x25 DIR32 _g_00cc17f0
// RELOC: 0x29 DIR32 _g_005c81e0
// RELOC: 0x2e DIR32 _g_00cc17f4
// RELOC: 0x34 DIR32 _g_00cc17f8
extern "C" void __cdecl FUN_00bdf9e0() {
    u32 r = FUN_005c8770();
    g_00cc17e4 = (u32)&g_00bf4270;
    g_00cc17e8 = (u32)&g_00bf428c;
    g_00cc17ec = (u32)&g_005c8760;
    g_00cc17f0 = (u32)&g_005c81e0;
    g_00cc17f4 = r;
    g_00cc17f8 = 0x14u;
}

// FUNCTION: SpinTires.exe 0x00bdfa70 _FUN_00bdfa70 size=61
// RELOC: 0x1 REL32 _FUN_005c8790
// RELOC: 0x7 DIR32 _g_00cc182c
// RELOC: 0xb DIR32 _g_00bf42dc
// RELOC: 0x11 DIR32 _g_00cc1830
// RELOC: 0x15 DIR32 _g_00bf42ec
// RELOC: 0x1b DIR32 _g_00cc1834
// RELOC: 0x1f DIR32 _g_005c8780
// RELOC: 0x25 DIR32 _g_00cc1838
// RELOC: 0x29 DIR32 _g_005c8200
// RELOC: 0x2e DIR32 _g_00cc183c
// RELOC: 0x34 DIR32 _g_00cc1840
extern "C" void __cdecl FUN_00bdfa70() {
    u32 r = FUN_005c8790();
    g_00cc182c = (u32)&g_00bf42dc;
    g_00cc1830 = (u32)&g_00bf42ec;
    g_00cc1834 = (u32)&g_005c8780;
    g_00cc1838 = (u32)&g_005c8200;
    g_00cc183c = r;
    g_00cc1840 = 0x2cu;
}

// FUNCTION: SpinTires.exe 0x00bdfae0 _FUN_00bdfae0 size=61
// RELOC: 0x1 REL32 _FUN_005c8a30
// RELOC: 0x7 DIR32 _g_00cc1874
// RELOC: 0xb DIR32 _g_00bf42fc
// RELOC: 0x11 DIR32 _g_00cc1878
// RELOC: 0x15 DIR32 _g_00bf4314
// RELOC: 0x1b DIR32 _g_00cc187c
// RELOC: 0x1f DIR32 _g_005c8a00
// RELOC: 0x25 DIR32 _g_00cc1880
// RELOC: 0x29 DIR32 _g_005c8220
// RELOC: 0x2e DIR32 _g_00cc1884
// RELOC: 0x34 DIR32 _g_00cc1888
extern "C" void __cdecl FUN_00bdfae0() {
    u32 r = FUN_005c8a30();
    g_00cc1874 = (u32)&g_00bf42fc;
    g_00cc1878 = (u32)&g_00bf4314;
    g_00cc187c = (u32)&g_005c8a00;
    g_00cc1880 = (u32)&g_005c8220;
    g_00cc1884 = r;
    g_00cc1888 = 0x1cu;
}

// FUNCTION: SpinTires.exe 0x00bdfb50 _FUN_00bdfb50 size=61
// RELOC: 0x1 REL32 _FUN_005c8270
// RELOC: 0x7 DIR32 _g_00cc18bc
// RELOC: 0xb DIR32 _g_00bf4330
// RELOC: 0x11 DIR32 _g_00cc18c0
// RELOC: 0x15 DIR32 _g_00bf4338
// RELOC: 0x1b DIR32 _g_00cc18c4
// RELOC: 0x1f DIR32 _g_005c8240
// RELOC: 0x25 DIR32 _g_00cc18c8
// RELOC: 0x29 DIR32 _g_005c8260
// RELOC: 0x2e DIR32 _g_00cc18cc
// RELOC: 0x34 DIR32 _g_00cc18d0
extern "C" void __cdecl FUN_00bdfb50() {
    u32 r = FUN_005c8270();
    g_00cc18bc = (u32)&g_00bf4330;
    g_00cc18c0 = (u32)&g_00bf4338;
    g_00cc18c4 = (u32)&g_005c8240;
    g_00cc18c8 = (u32)&g_005c8260;
    g_00cc18cc = r;
    g_00cc18d0 = 0x20u;
}

// FUNCTION: SpinTires.exe 0x00bdfbc0 _FUN_00bdfbc0 size=61
// RELOC: 0x1 REL32 _FUN_005c8870
// RELOC: 0x7 DIR32 _g_00cc1904
// RELOC: 0xb DIR32 _g_00bf4344
// RELOC: 0x11 DIR32 _g_00cc1908
// RELOC: 0x15 DIR32 _g_00bf4354
// RELOC: 0x1b DIR32 _g_00cc190c
// RELOC: 0x1f DIR32 _g_005c8860
// RELOC: 0x25 DIR32 _g_00cc1910
// RELOC: 0x29 DIR32 _g_005c82a0
// RELOC: 0x2e DIR32 _g_00cc1914
// RELOC: 0x34 DIR32 _g_00cc1918
extern "C" void __cdecl FUN_00bdfbc0() {
    u32 r = FUN_005c8870();
    g_00cc1904 = (u32)&g_00bf4344;
    g_00cc1908 = (u32)&g_00bf4354;
    g_00cc190c = (u32)&g_005c8860;
    g_00cc1910 = (u32)&g_005c82a0;
    g_00cc1914 = r;
    g_00cc1918 = 0x28u;
}

// FUNCTION: SpinTires.exe 0x00bdfc60 _FUN_00bdfc60 size=61
// RELOC: 0x1 REL32 _FUN_005c8300
// RELOC: 0x7 DIR32 _g_00cc197c
// RELOC: 0xb DIR32 _g_00bf43a0
// RELOC: 0x11 DIR32 _g_00cc1980
// RELOC: 0x15 DIR32 _g_00bf43b0
// RELOC: 0x1b DIR32 _g_00cc1984
// RELOC: 0x1f DIR32 _g_005c82d0
// RELOC: 0x25 DIR32 _g_00cc1988
// RELOC: 0x29 DIR32 _g_005c82f0
// RELOC: 0x2e DIR32 _g_00cc198c
// RELOC: 0x34 DIR32 _g_00cc1990
extern "C" void __cdecl FUN_00bdfc60() {
    u32 r = FUN_005c8300();
    g_00cc197c = (u32)&g_00bf43a0;
    g_00cc1980 = (u32)&g_00bf43b0;
    g_00cc1984 = (u32)&g_005c82d0;
    g_00cc1988 = (u32)&g_005c82f0;
    g_00cc198c = r;
    g_00cc1990 = 0x68u;
}

// FUNCTION: SpinTires.exe 0x00bdfd60 _FUN_00bdfd60 size=61
// RELOC: 0x1 REL32 _FUN_005c88b0
// RELOC: 0x7 DIR32 _g_00cc1a24
// RELOC: 0xb DIR32 _g_00bf4458
// RELOC: 0x11 DIR32 _g_00cc1a28
// RELOC: 0x15 DIR32 _g_00bf4464
// RELOC: 0x1b DIR32 _g_00cc1a2c
// RELOC: 0x1f DIR32 _g_005c8880
// RELOC: 0x25 DIR32 _g_00cc1a30
// RELOC: 0x29 DIR32 _g_005c8380
// RELOC: 0x2e DIR32 _g_00cc1a34
// RELOC: 0x34 DIR32 _g_00cc1a38
extern "C" void __cdecl FUN_00bdfd60() {
    u32 r = FUN_005c88b0();
    g_00cc1a24 = (u32)&g_00bf4458;
    g_00cc1a28 = (u32)&g_00bf4464;
    g_00cc1a2c = (u32)&g_005c8880;
    g_00cc1a30 = (u32)&g_005c8380;
    g_00cc1a34 = r;
    g_00cc1a38 = 0xb0u;
}

// FUNCTION: SpinTires.exe 0x00bdfdd0 _FUN_00bdfdd0 size=61
// RELOC: 0x1 REL32 _FUN_005c8a90
// RELOC: 0x7 DIR32 _g_00cc1a6c
// RELOC: 0xb DIR32 _g_00bf4470
// RELOC: 0x11 DIR32 _g_00cc1a70
// RELOC: 0x15 DIR32 _g_00bf4484
// RELOC: 0x1b DIR32 _g_00cc1a74
// RELOC: 0x1f DIR32 _g_005c8a70
// RELOC: 0x25 DIR32 _g_00cc1a78
// RELOC: 0x29 DIR32 _g_005c83a0
// RELOC: 0x2e DIR32 _g_00cc1a7c
// RELOC: 0x34 DIR32 _g_00cc1a80
extern "C" void __cdecl FUN_00bdfdd0() {
    u32 r = FUN_005c8a90();
    g_00cc1a6c = (u32)&g_00bf4470;
    g_00cc1a70 = (u32)&g_00bf4484;
    g_00cc1a74 = (u32)&g_005c8a70;
    g_00cc1a78 = (u32)&g_005c83a0;
    g_00cc1a7c = r;
    g_00cc1a80 = 0x24u;
}

// FUNCTION: SpinTires.exe 0x00bdfe40 _FUN_00bdfe40 size=61
// RELOC: 0x1 REL32 _FUN_005c8900
// RELOC: 0x7 DIR32 _g_00cc1ab4
// RELOC: 0xb DIR32 _g_00bf449c
// RELOC: 0x11 DIR32 _g_00cc1ab8
// RELOC: 0x15 DIR32 _g_00bf44ac
// RELOC: 0x1b DIR32 _g_00cc1abc
// RELOC: 0x1f DIR32 _g_005c88f0
// RELOC: 0x25 DIR32 _g_00cc1ac0
// RELOC: 0x29 DIR32 _g_005c83c0
// RELOC: 0x2e DIR32 _g_00cc1ac4
// RELOC: 0x34 DIR32 _g_00cc1ac8
extern "C" void __cdecl FUN_00bdfe40() {
    u32 r = FUN_005c8900();
    g_00cc1ab4 = (u32)&g_00bf449c;
    g_00cc1ab8 = (u32)&g_00bf44ac;
    g_00cc1abc = (u32)&g_005c88f0;
    g_00cc1ac0 = (u32)&g_005c83c0;
    g_00cc1ac4 = r;
    g_00cc1ac8 = 0x70u;
}

// FUNCTION: SpinTires.exe 0x00bdff00 _FUN_00bdff00 size=61
// RELOC: 0x1 REL32 _FUN_0069be70
// RELOC: 0x7 DIR32 _g_00cc1b50
// RELOC: 0xb DIR32 _g_00bf5e14
// RELOC: 0x11 DIR32 _g_00cc1b54
// RELOC: 0x15 DIR32 _g_00bf5e30
// RELOC: 0x1b DIR32 _g_00cc1b58
// RELOC: 0x1f DIR32 _g_0069be60
// RELOC: 0x25 DIR32 _g_00cc1b5c
// RELOC: 0x29 DIR32 _g_0069bde0
// RELOC: 0x2e DIR32 _g_00cc1b60
// RELOC: 0x34 DIR32 _g_00cc1b64
extern "C" void __cdecl FUN_00bdff00() {
    u32 r = FUN_0069be70();
    g_00cc1b50 = (u32)&g_00bf5e14;
    g_00cc1b54 = (u32)&g_00bf5e30;
    g_00cc1b58 = (u32)&g_0069be60;
    g_00cc1b5c = (u32)&g_0069bde0;
    g_00cc1b60 = r;
    g_00cc1b64 = 0x2cu;
}

// FUNCTION: SpinTires.exe 0x00bdfff0 _FUN_00bdfff0 size=61
// RELOC: 0x1 REL32 _FUN_0069be90
// RELOC: 0x7 DIR32 _g_00cc1bf8
// RELOC: 0xb DIR32 _g_00bf5eb8
// RELOC: 0x11 DIR32 _g_00cc1bfc
// RELOC: 0x15 DIR32 _g_00bf5ec4
// RELOC: 0x1b DIR32 _g_00cc1c00
// RELOC: 0x1f DIR32 _g_0069be80
// RELOC: 0x25 DIR32 _g_00cc1c04
// RELOC: 0x29 DIR32 _g_0069be40
// RELOC: 0x2e DIR32 _g_00cc1c08
// RELOC: 0x34 DIR32 _g_00cc1c0c
extern "C" void __cdecl FUN_00bdfff0() {
    u32 r = FUN_0069be90();
    g_00cc1bf8 = (u32)&g_00bf5eb8;
    g_00cc1bfc = (u32)&g_00bf5ec4;
    g_00cc1c00 = (u32)&g_0069be80;
    g_00cc1c04 = (u32)&g_0069be40;
    g_00cc1c08 = r;
    g_00cc1c0c = 0x30u;
}

// ---------------------------------------------------------------------------
// Dynamic initialization of a global std::string / std::wstring: run its
// default constructor in place, then register the destructor with atexit.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00bda830 _FUN_00bda830 size=23
// RELOC: 0x1 DIR32 _g_00cccd9c
// RELOC: 0x7 DIR32 __imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// RELOC: 0xc DIR32 _FUN_00be84e0
extern "C" void __cdecl FUN_00bda830() {
    new (&g_00cccd9c) std::string;
    atexit(FUN_00be84e0);
}

// FUNCTION: SpinTires.exe 0x00bda890 _FUN_00bda890 size=23
// RELOC: 0x1 DIR32 _g_00ccd560
// RELOC: 0x7 DIR32 __imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// RELOC: 0xc DIR32 _FUN_00be8530
extern "C" void __cdecl FUN_00bda890() {
    new (&g_00ccd560) std::string;
    atexit(FUN_00be8530);
}

// FUNCTION: SpinTires.exe 0x00bdb130 _FUN_00bdb130 size=23
// RELOC: 0x1 DIR32 _g_00ccded8
// RELOC: 0x7 DIR32 __imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// RELOC: 0xc DIR32 _FUN_00be8bd0
extern "C" void __cdecl FUN_00bdb130() {
    new (&g_00ccded8) std::string;
    atexit(FUN_00be8bd0);
}

// FUNCTION: SpinTires.exe 0x00bdb150 _FUN_00bdb150 size=23
// RELOC: 0x1 DIR32 _g_00ccdef4
// RELOC: 0x7 DIR32 __imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// RELOC: 0xc DIR32 _FUN_00be8be0
extern "C" void __cdecl FUN_00bdb150() {
    new (&g_00ccdef4) std::string;
    atexit(FUN_00be8be0);
}

// FUNCTION: SpinTires.exe 0x00bdb6c0 _FUN_00bdb6c0 size=23
// RELOC: 0x1 DIR32 _g_00cce06c
// RELOC: 0x7 DIR32 __imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// RELOC: 0xc DIR32 _FUN_00be8d90
extern "C" void __cdecl FUN_00bdb6c0() {
    new (&g_00cce06c) std::string;
    atexit(FUN_00be8d90);
}

// FUNCTION: SpinTires.exe 0x00bdbd20 _FUN_00bdbd20 size=23
// RELOC: 0x1 DIR32 _g_00cce48c
// RELOC: 0x7 DIR32 __imp_??0?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
// RELOC: 0xc DIR32 _FUN_00be9140
extern "C" void __cdecl FUN_00bdbd20() {
    new (&g_00cce48c) std::wstring;
    atexit(FUN_00be9140);
}

// FUNCTION: SpinTires.exe 0x00bdbd40 _FUN_00bdbd40 size=23
// RELOC: 0x1 DIR32 _g_00cce4a8
// RELOC: 0x7 DIR32 __imp_??0?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
// RELOC: 0xc DIR32 _FUN_00be9150
extern "C" void __cdecl FUN_00bdbd40() {
    new (&g_00cce4a8) std::wstring;
    atexit(FUN_00be9150);
}

// FUNCTION: SpinTires.exe 0x00bdbd60 _FUN_00bdbd60 size=23
// RELOC: 0x1 DIR32 _g_00cce4c4
// RELOC: 0x7 DIR32 __imp_??0?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
// RELOC: 0xc DIR32 _FUN_00be9160
extern "C" void __cdecl FUN_00bdbd60() {
    new (&g_00cce4c4) std::wstring;
    atexit(FUN_00be9160);
}

// FUNCTION: SpinTires.exe 0x00bdbeb0 _FUN_00bdbeb0 size=23
// RELOC: 0x1 DIR32 _g_00cce574
// RELOC: 0x7 DIR32 __imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// RELOC: 0xc DIR32 _FUN_00be9240
extern "C" void __cdecl FUN_00bdbeb0() {
    new (&g_00cce574) std::string;
    atexit(FUN_00be9240);
}

// FUNCTION: SpinTires.exe 0x00bdbed0 _FUN_00bdbed0 size=23
// RELOC: 0x1 DIR32 _g_00cce590
// RELOC: 0x7 DIR32 __imp_??0?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
// RELOC: 0xc DIR32 _FUN_00be9250
extern "C" void __cdecl FUN_00bdbed0() {
    new (&g_00cce590) std::wstring;
    atexit(FUN_00be9250);
}

// FUNCTION: SpinTires.exe 0x00bdc110 _FUN_00bdc110 size=23
// RELOC: 0x1 DIR32 _g_00cce6a8
// RELOC: 0x7 DIR32 __imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// RELOC: 0xc DIR32 _FUN_00be9380
extern "C" void __cdecl FUN_00bdc110() {
    new (&g_00cce6a8) std::string;
    atexit(FUN_00be9380);
}

// FUNCTION: SpinTires.exe 0x00bdc150 _FUN_00bdc150 size=23
// RELOC: 0x1 DIR32 _g_00cce5ec
// RELOC: 0x7 DIR32 __imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// RELOC: 0xc DIR32 _FUN_00be93d0
extern "C" void __cdecl FUN_00bdc150() {
    new (&g_00cce5ec) std::string;
    atexit(FUN_00be93d0);
}

// FUNCTION: SpinTires.exe 0x00bddb10 _FUN_00bddb10 size=28
// RELOC: 0x1 DIR32 _g_00c2e54c
// RELOC: 0x6 DIR32 _g_00cceea8
// RELOC: 0xc DIR32 __imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
// RELOC: 0x11 DIR32 _FUN_00be9e80
extern "C" void __cdecl FUN_00bddb10() {
    new (&g_00cceea8) std::string((const char*)&g_00c2e54c);
    atexit(FUN_00be9e80);
}

// FUNCTION: SpinTires.exe 0x00bddb80 _FUN_00bddb80 size=23
// RELOC: 0x1 DIR32 _g_00cceed0
// RELOC: 0x7 DIR32 __imp_??0?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
// RELOC: 0xc DIR32 _FUN_00be9e90
extern "C" void __cdecl FUN_00bddb80() {
    new (&g_00cceed0) std::wstring;
    atexit(FUN_00be9e90);
}

// FUNCTION: SpinTires.exe 0x00bddba0 _FUN_00bddba0 size=23
// RELOC: 0x1 DIR32 _g_00cceeec
// RELOC: 0x7 DIR32 __imp_??0?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
// RELOC: 0xc DIR32 _FUN_00be9ea0
extern "C" void __cdecl FUN_00bddba0() {
    new (&g_00cceeec) std::wstring;
    atexit(FUN_00be9ea0);
}

// FUNCTION: SpinTires.exe 0x00bddbc0 _FUN_00bddbc0 size=23
// RELOC: 0x1 DIR32 _g_00ccef08
// RELOC: 0x7 DIR32 __imp_??0?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
// RELOC: 0xc DIR32 _FUN_00be9eb0
extern "C" void __cdecl FUN_00bddbc0() {
    new (&g_00ccef08) std::wstring;
    atexit(FUN_00be9eb0);
}

// FUNCTION: SpinTires.exe 0x00bddbe0 _FUN_00bddbe0 size=23
// RELOC: 0x1 DIR32 _g_00ccef24
// RELOC: 0x7 DIR32 __imp_??0?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
// RELOC: 0xc DIR32 _FUN_00be9ec0
extern "C" void __cdecl FUN_00bddbe0() {
    new (&g_00ccef24) std::wstring;
    atexit(FUN_00be9ec0);
}

// ---------------------------------------------------------------------------
// Register a teardown routine with atexit.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00bddd40 _FUN_00bddd40 size=12
// RELOC: 0x1 DIR32 _FUN_00be9f50
extern "C" void __cdecl FUN_00bddd40() {
    atexit(FUN_00be9f50);
}

// FUNCTION: SpinTires.exe 0x00bddd50 _FUN_00bddd50 size=12
// RELOC: 0x1 DIR32 _FUN_00be9fe0
extern "C" void __cdecl FUN_00bddd50() {
    atexit(FUN_00be9fe0);
}

// FUNCTION: SpinTires.exe 0x00bdddd0 _FUN_00bdddd0 size=12
// RELOC: 0x1 DIR32 _FUN_00bea020
extern "C" void __cdecl FUN_00bdddd0() {
    atexit(FUN_00bea020);
}

// FUNCTION: SpinTires.exe 0x00bddde0 _FUN_00bddde0 size=12
// RELOC: 0x1 DIR32 _FUN_00bea030
extern "C" void __cdecl FUN_00bddde0() {
    atexit(FUN_00bea030);
}

// FUNCTION: SpinTires.exe 0x00bdddf0 _FUN_00bdddf0 size=12
// RELOC: 0x1 DIR32 _FUN_00bea040
extern "C" void __cdecl FUN_00bdddf0() {
    atexit(FUN_00bea040);
}

// FUNCTION: SpinTires.exe 0x00bde890 _FUN_00bde890 size=12
// RELOC: 0x1 DIR32 _FUN_00bea060
extern "C" void __cdecl FUN_00bde890() {
    atexit(FUN_00bea060);
}

// FUNCTION: SpinTires.exe 0x00bdfe80 _FUN_00bdfe80 size=12
// RELOC: 0x1 DIR32 _FUN_00bea090
extern "C" void __cdecl FUN_00bdfe80() {
    atexit(FUN_00bea090);
}

// ---------------------------------------------------------------------------
// Static destructor registration: run an initializer, then hand a
// teardown routine to atexit.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00bda600 _FUN_00bda600 size=17
// RELOC: 0x1 REL32 _FUN_00415440
// RELOC: 0x6 DIR32 _FUN_00be82e0
extern "C" void __cdecl FUN_00bda600() {
    FUN_00415440();
    atexit(FUN_00be82e0);
}

// FUNCTION: SpinTires.exe 0x00bda680 _FUN_00bda680 size=17
// RELOC: 0x1 REL32 _FUN_00410c30
// RELOC: 0x6 DIR32 _FUN_00be8360
extern "C" void __cdecl FUN_00bda680() {
    FUN_00410c30();
    atexit(FUN_00be8360);
}

// FUNCTION: SpinTires.exe 0x00bda760 _FUN_00bda760 size=17
// RELOC: 0x1 REL32 _FUN_00416160
// RELOC: 0x6 DIR32 _FUN_00be83f0
extern "C" void __cdecl FUN_00bda760() {
    FUN_00416160();
    atexit(FUN_00be83f0);
}

// FUNCTION: SpinTires.exe 0x00bda780 _FUN_00bda780 size=17
// RELOC: 0x1 REL32 _FUN_004162c0
// RELOC: 0x6 DIR32 _FUN_00be8430
extern "C" void __cdecl FUN_00bda780() {
    FUN_004162c0();
    atexit(FUN_00be8430);
}

// FUNCTION: SpinTires.exe 0x00bda800 _FUN_00bda800 size=36
// RELOC: 0x1 DIR32 _g_0040e800
// RELOC: 0x6 DIR32 _g_00411410
// RELOC: 0xf DIR32 _g_00ccd4c8
// RELOC: 0x14 REL32 _FUN_00594020@20
// RELOC: 0x19 DIR32 _FUN_00be84c0
extern "C" void __cdecl FUN_00bda800() {
    FUN_00594020((int)&g_00ccd4c8, 32, 2, (int)&g_00411410, (int)&g_0040e800);
    atexit(FUN_00be84c0);
}

// FUNCTION: SpinTires.exe 0x00bda850 _FUN_00bda850 size=17
// RELOC: 0x1 REL32 _FUN_00411570
// RELOC: 0x6 DIR32 _FUN_00be84f0
extern "C" void __cdecl FUN_00bda850() {
    FUN_00411570();
    atexit(FUN_00be84f0);
}

// FUNCTION: SpinTires.exe 0x00bda8e0 _FUN_00bda8e0 size=17
// RELOC: 0x1 REL32 _FUN_00411890
// RELOC: 0x6 DIR32 _FUN_00be8540
extern "C" void __cdecl FUN_00bda8e0() {
    FUN_00411890();
    atexit(FUN_00be8540);
}

// FUNCTION: SpinTires.exe 0x00bda900 _FUN_00bda900 size=17
// RELOC: 0x1 REL32 _FUN_00411aa0
// RELOC: 0x6 DIR32 _FUN_00be8580
extern "C" void __cdecl FUN_00bda900() {
    FUN_00411aa0();
    atexit(FUN_00be8580);
}

// FUNCTION: SpinTires.exe 0x00bda920 _FUN_00bda920 size=17
// RELOC: 0x1 REL32 _FUN_00411cb0
// RELOC: 0x6 DIR32 _FUN_00be85c0
extern "C" void __cdecl FUN_00bda920() {
    FUN_00411cb0();
    atexit(FUN_00be85c0);
}

// FUNCTION: SpinTires.exe 0x00bda940 _FUN_00bda940 size=17
// RELOC: 0x1 REL32 _FUN_00411ef0
// RELOC: 0x6 DIR32 _FUN_00be8600
extern "C" void __cdecl FUN_00bda940() {
    FUN_00411ef0();
    atexit(FUN_00be8600);
}

// FUNCTION: SpinTires.exe 0x00bda960 _FUN_00bda960 size=17
// RELOC: 0x1 REL32 _FUN_00412100
// RELOC: 0x6 DIR32 _FUN_00be8640
extern "C" void __cdecl FUN_00bda960() {
    FUN_00412100();
    atexit(FUN_00be8640);
}

// FUNCTION: SpinTires.exe 0x00bda980 _FUN_00bda980 size=17
// RELOC: 0x1 REL32 _FUN_00412310
// RELOC: 0x6 DIR32 _FUN_00be8680
extern "C" void __cdecl FUN_00bda980() {
    FUN_00412310();
    atexit(FUN_00be8680);
}

// FUNCTION: SpinTires.exe 0x00bda9a0 _FUN_00bda9a0 size=17
// RELOC: 0x1 REL32 _FUN_00412520
// RELOC: 0x6 DIR32 _FUN_00be86c0
extern "C" void __cdecl FUN_00bda9a0() {
    FUN_00412520();
    atexit(FUN_00be86c0);
}

// FUNCTION: SpinTires.exe 0x00bdaa80 _FUN_00bdaa80 size=17
// RELOC: 0x1 REL32 _FUN_00412790
// RELOC: 0x6 DIR32 _FUN_00be8780
extern "C" void __cdecl FUN_00bdaa80() {
    FUN_00412790();
    atexit(FUN_00be8780);
}

// FUNCTION: SpinTires.exe 0x00bdae20 _FUN_00bdae20 size=17
// RELOC: 0x1 REL32 _FUN_00431fa0
// RELOC: 0x6 DIR32 _FUN_00be8930
extern "C" void __cdecl FUN_00bdae20() {
    FUN_00431fa0();
    atexit(FUN_00be8930);
}

// FUNCTION: SpinTires.exe 0x00bdae40 _FUN_00bdae40 size=17
// RELOC: 0x1 REL32 _FUN_004321b0
// RELOC: 0x6 DIR32 _FUN_00be8970
extern "C" void __cdecl FUN_00bdae40() {
    FUN_004321b0();
    atexit(FUN_00be8970);
}

// FUNCTION: SpinTires.exe 0x00bdae60 _FUN_00bdae60 size=17
// RELOC: 0x1 REL32 _FUN_004323c0
// RELOC: 0x6 DIR32 _FUN_00be89b0
extern "C" void __cdecl FUN_00bdae60() {
    FUN_004323c0();
    atexit(FUN_00be89b0);
}

// FUNCTION: SpinTires.exe 0x00bdaee0 _FUN_00bdaee0 size=17
// RELOC: 0x1 REL32 _FUN_00433f20
// RELOC: 0x6 DIR32 _FUN_00be8a40
extern "C" void __cdecl FUN_00bdaee0() {
    FUN_00433f20();
    atexit(FUN_00be8a40);
}

// FUNCTION: SpinTires.exe 0x00bdb220 _FUN_00bdb220 size=36
// RELOC: 0x1 DIR32 _g_00c45950
// RELOC: 0xa DIR32 _g_00c45934
// RELOC: 0xf DIR32 _g_00ccdf44
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be8c30
extern "C" void __cdecl FUN_00bdb220() {
    FUN_00a94a30((int)&g_00ccdf44, (int)&g_00c45934, 25, 36, (int)&g_00c45950);
    atexit(FUN_00be8c30);
}

// FUNCTION: SpinTires.exe 0x00bdb340 _FUN_00bdb340 size=36
// RELOC: 0x1 DIR32 _g_00c45a18
// RELOC: 0xa DIR32 _g_00c45a60
// RELOC: 0xf DIR32 _g_00ccdf68
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be8c40
extern "C" void __cdecl FUN_00bdb340() {
    FUN_00a94a30((int)&g_00ccdf68, (int)&g_00c45a60, 25, 31, (int)&g_00c45a18);
    atexit(FUN_00be8c40);
}

// FUNCTION: SpinTires.exe 0x00bdb370 _FUN_00bdb370 size=36
// RELOC: 0x1 DIR32 _g_00c45a68
// RELOC: 0xa DIR32 _g_00c45aac
// RELOC: 0xf DIR32 _g_00ccdf8c
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be8c50
extern "C" void __cdecl FUN_00bdb370() {
    FUN_00a94a30((int)&g_00ccdf8c, (int)&g_00c45aac, 25, 31, (int)&g_00c45a68);
    atexit(FUN_00be8c50);
}

// FUNCTION: SpinTires.exe 0x00bdb3a0 _FUN_00bdb3a0 size=36
// RELOC: 0x1 DIR32 _g_00c45ac0
// RELOC: 0xa DIR32 _g_00c45b00
// RELOC: 0xf DIR32 _g_00ccdfb0
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be8c60
extern "C" void __cdecl FUN_00bdb3a0() {
    FUN_00a94a30((int)&g_00ccdfb0, (int)&g_00c45b00, 25, 30, (int)&g_00c45ac0);
    atexit(FUN_00be8c60);
}

// FUNCTION: SpinTires.exe 0x00bdb4e0 _FUN_00bdb4e0 size=17
// RELOC: 0x1 REL32 _FUN_00450eb0
// RELOC: 0x6 DIR32 _FUN_00be8cb0
extern "C" void __cdecl FUN_00bdb4e0() {
    FUN_00450eb0();
    atexit(FUN_00be8cb0);
}

// FUNCTION: SpinTires.exe 0x00bdb5b0 _FUN_00bdb5b0 size=36
// RELOC: 0x1 DIR32 _g_00461a60
// RELOC: 0x6 DIR32 _g_00461b80
// RELOC: 0xf DIR32 _g_00cce088
// RELOC: 0x14 REL32 _FUN_00594020@20
// RELOC: 0x19 DIR32 _FUN_00be8cf0
extern "C" void __cdecl FUN_00bdb5b0() {
    FUN_00594020((int)&g_00cce088, 32, 3, (int)&g_00461b80, (int)&g_00461a60);
    atexit(FUN_00be8cf0);
}

// FUNCTION: SpinTires.exe 0x00bdb5e0 _FUN_00bdb5e0 size=36
// RELOC: 0x1 DIR32 _g_00461a70
// RELOC: 0x6 DIR32 _g_00461c10
// RELOC: 0xf DIR32 _g_00cce0e8
// RELOC: 0x14 REL32 _FUN_00594020@20
// RELOC: 0x19 DIR32 _FUN_00be8d10
extern "C" void __cdecl FUN_00bdb5e0() {
    FUN_00594020((int)&g_00cce0e8, 32, 3, (int)&g_00461c10, (int)&g_00461a70);
    atexit(FUN_00be8d10);
}

// FUNCTION: SpinTires.exe 0x00bdb610 _FUN_00bdb610 size=36
// RELOC: 0x1 DIR32 _g_00461a80
// RELOC: 0x6 DIR32 _g_00461ca0
// RELOC: 0xf DIR32 _g_00cce148
// RELOC: 0x14 REL32 _FUN_00594020@20
// RELOC: 0x19 DIR32 _FUN_00be8d30
extern "C" void __cdecl FUN_00bdb610() {
    FUN_00594020((int)&g_00cce148, 32, 3, (int)&g_00461ca0, (int)&g_00461a80);
    atexit(FUN_00be8d30);
}

// FUNCTION: SpinTires.exe 0x00bdb640 _FUN_00bdb640 size=36
// RELOC: 0x1 DIR32 _g_00461a90
// RELOC: 0x6 DIR32 _g_00461dc0
// RELOC: 0xf DIR32 _g_00cce1a8
// RELOC: 0x14 REL32 _FUN_00594020@20
// RELOC: 0x19 DIR32 _FUN_00be8d50
extern "C" void __cdecl FUN_00bdb640() {
    FUN_00594020((int)&g_00cce1a8, 32, 3, (int)&g_00461dc0, (int)&g_00461a90);
    atexit(FUN_00be8d50);
}

// FUNCTION: SpinTires.exe 0x00bdb670 _FUN_00bdb670 size=36
// RELOC: 0x1 DIR32 _g_00461aa0
// RELOC: 0x6 DIR32 _g_00461d30
// RELOC: 0xf DIR32 _g_00cce208
// RELOC: 0x14 REL32 _FUN_00594020@20
// RELOC: 0x19 DIR32 _FUN_00be8d70
extern "C" void __cdecl FUN_00bdb670() {
    FUN_00594020((int)&g_00cce208, 32, 3, (int)&g_00461d30, (int)&g_00461aa0);
    atexit(FUN_00be8d70);
}

// FUNCTION: SpinTires.exe 0x00bdb790 _FUN_00bdb790 size=17
// RELOC: 0x1 REL32 _FUN_00468a80
// RELOC: 0x6 DIR32 _FUN_00be8da0
extern "C" void __cdecl FUN_00bdb790() {
    FUN_00468a80();
    atexit(FUN_00be8da0);
}

// FUNCTION: SpinTires.exe 0x00bdb7b0 _FUN_00bdb7b0 size=17
// RELOC: 0x1 REL32 _FUN_004699c0
// RELOC: 0x6 DIR32 _FUN_00be8de0
extern "C" void __cdecl FUN_00bdb7b0() {
    FUN_004699c0();
    atexit(FUN_00be8de0);
}

// FUNCTION: SpinTires.exe 0x00bdb940 _FUN_00bdb940 size=17
// RELOC: 0x1 REL32 _FUN_004743b0
// RELOC: 0x6 DIR32 _FUN_00be9080
extern "C" void __cdecl FUN_00bdb940() {
    FUN_004743b0();
    atexit(FUN_00be9080);
}

// FUNCTION: SpinTires.exe 0x00bdbaf0 _FUN_00bdbaf0 size=17
// RELOC: 0x1 REL32 _FUN_00480fe0
// RELOC: 0x6 DIR32 _FUN_00be90c0
extern "C" void __cdecl FUN_00bdbaf0() {
    FUN_00480fe0();
    atexit(FUN_00be90c0);
}

// FUNCTION: SpinTires.exe 0x00bdbd80 _FUN_00bdbd80 size=17
// RELOC: 0x1 REL32 _FUN_0048a740
// RELOC: 0x6 DIR32 _FUN_00be9170
extern "C" void __cdecl FUN_00bdbd80() {
    FUN_0048a740();
    atexit(FUN_00be9170);
}

// FUNCTION: SpinTires.exe 0x00bdbda0 _FUN_00bdbda0 size=17
// RELOC: 0x1 REL32 _FUN_0048a950
// RELOC: 0x6 DIR32 _FUN_00be91b0
extern "C" void __cdecl FUN_00bdbda0() {
    FUN_0048a950();
    atexit(FUN_00be91b0);
}

// FUNCTION: SpinTires.exe 0x00bdbdc0 _FUN_00bdbdc0 size=17
// RELOC: 0x1 REL32 _FUN_0048ac90
// RELOC: 0x6 DIR32 _FUN_00be91c0
extern "C" void __cdecl FUN_00bdbdc0() {
    FUN_0048ac90();
    atexit(FUN_00be91c0);
}

// FUNCTION: SpinTires.exe 0x00bdbe90 _FUN_00bdbe90 size=17
// RELOC: 0x1 REL32 _FUN_0049b7a0
// RELOC: 0x6 DIR32 _FUN_00be9200
extern "C" void __cdecl FUN_00bdbe90() {
    FUN_0049b7a0();
    atexit(FUN_00be9200);
}

// FUNCTION: SpinTires.exe 0x00bdc0b0 _FUN_00bdc0b0 size=17
// RELOC: 0x1 REL32 _FUN_004a6e60
// RELOC: 0x6 DIR32 _FUN_00be92b0
extern "C" void __cdecl FUN_00bdc0b0() {
    FUN_004a6e60();
    atexit(FUN_00be92b0);
}

// FUNCTION: SpinTires.exe 0x00bdc0d0 _FUN_00bdc0d0 size=17
// RELOC: 0x1 REL32 _FUN_004a7010
// RELOC: 0x6 DIR32 _FUN_00be92f0
extern "C" void __cdecl FUN_00bdc0d0() {
    FUN_004a7010();
    atexit(FUN_00be92f0);
}

// FUNCTION: SpinTires.exe 0x00bdc0f0 _FUN_00bdc0f0 size=17
// RELOC: 0x1 REL32 _FUN_004a7310
// RELOC: 0x6 DIR32 _FUN_00be9340
extern "C" void __cdecl FUN_00bdc0f0() {
    FUN_004a7310();
    atexit(FUN_00be9340);
}

// FUNCTION: SpinTires.exe 0x00bdc130 _FUN_00bdc130 size=17
// RELOC: 0x1 REL32 _FUN_004a7850
// RELOC: 0x6 DIR32 _FUN_00be9390
extern "C" void __cdecl FUN_00bdc130() {
    FUN_004a7850();
    atexit(FUN_00be9390);
}

// FUNCTION: SpinTires.exe 0x00bdc5e0 _FUN_00bdc5e0 size=36
// RELOC: 0x1 DIR32 _g_00c3c740
// RELOC: 0xa DIR32 _g_00c3c8cc
// RELOC: 0xf DIR32 _g_00cce790
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be95b0
extern "C" void __cdecl FUN_00bdc5e0() {
    FUN_00a94a30((int)&g_00cce790, (int)&g_00c3c8cc, 25, 46, (int)&g_00c3c740);
    atexit(FUN_00be95b0);
}

// FUNCTION: SpinTires.exe 0x00bdca20 _FUN_00bdca20 size=36
// RELOC: 0x1 DIR32 _g_00c3b918
// RELOC: 0xa DIR32 _g_00c3b9a4
// RELOC: 0xf DIR32 _g_00cce910
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be96b0
extern "C" void __cdecl FUN_00bdca20() {
    FUN_00a94a30((int)&g_00cce910, (int)&g_00c3b9a4, 46, 56, (int)&g_00c3b918);
    atexit(FUN_00be96b0);
}

// FUNCTION: SpinTires.exe 0x00bdcbc0 _FUN_00bdcbc0 size=36
// RELOC: 0x1 DIR32 _g_00c38078
// RELOC: 0xa DIR32 _g_00c380b4
// RELOC: 0xf DIR32 _g_00cce9ac
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be9710
extern "C" void __cdecl FUN_00bdcbc0() {
    FUN_00a94a30((int)&g_00cce9ac, (int)&g_00c380b4, 46, 51, (int)&g_00c38078);
    atexit(FUN_00be9710);
}

// FUNCTION: SpinTires.exe 0x00bdcbf0 _FUN_00bdcbf0 size=36
// RELOC: 0x1 DIR32 _g_00c380e0
// RELOC: 0xa DIR32 _g_00c380cc
// RELOC: 0xf DIR32 _g_00cce9d0
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be9720
extern "C" void __cdecl FUN_00bdcbf0() {
    FUN_00a94a30((int)&g_00cce9d0, (int)&g_00c380cc, 46, 62, (int)&g_00c380e0);
    atexit(FUN_00be9720);
}

// FUNCTION: SpinTires.exe 0x00bdcd50 _FUN_00bdcd50 size=36
// RELOC: 0x1 DIR32 _g_00c35258
// RELOC: 0xa DIR32 _g_00c35318
// RELOC: 0xf DIR32 _g_00ccea44
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be97b0
extern "C" void __cdecl FUN_00bdcd50() {
    FUN_00a94a30((int)&g_00ccea44, (int)&g_00c35318, 46, 58, (int)&g_00c35258);
    atexit(FUN_00be97b0);
}

// FUNCTION: SpinTires.exe 0x00bdcd80 _FUN_00bdcd80 size=36
// RELOC: 0x1 DIR32 _g_00c35330
// RELOC: 0xa DIR32 _g_00c3538c
// RELOC: 0xf DIR32 _g_00ccea68
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be97c0
extern "C" void __cdecl FUN_00bdcd80() {
    FUN_00a94a30((int)&g_00ccea68, (int)&g_00c3538c, 46, 53, (int)&g_00c35330);
    atexit(FUN_00be97c0);
}

// FUNCTION: SpinTires.exe 0x00bdce60 _FUN_00bdce60 size=36
// RELOC: 0x1 DIR32 _g_00c350b0
// RELOC: 0xa DIR32 _g_00c35134
// RELOC: 0xf DIR32 _g_00cceab4
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be97d0
extern "C" void __cdecl FUN_00bdce60() {
    FUN_00a94a30((int)&g_00cceab4, (int)&g_00c35134, 46, 56, (int)&g_00c350b0);
    atexit(FUN_00be97d0);
}

// FUNCTION: SpinTires.exe 0x00bdd130 _FUN_00bdd130 size=17
// RELOC: 0x1 REL32 _FUN_00501360
// RELOC: 0x6 DIR32 _FUN_00be9810
extern "C" void __cdecl FUN_00bdd130() {
    FUN_00501360();
    atexit(FUN_00be9810);
}

// FUNCTION: SpinTires.exe 0x00bdd1d0 _FUN_00bdd1d0 size=36
// RELOC: 0x1 DIR32 _g_00c34970
// RELOC: 0xa DIR32 _g_00c3495c
// RELOC: 0xf DIR32 _g_00ccebb4
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be9850
extern "C" void __cdecl FUN_00bdd1d0() {
    FUN_00a94a30((int)&g_00ccebb4, (int)&g_00c3495c, 46, 67, (int)&g_00c34970);
    atexit(FUN_00be9850);
}

// FUNCTION: SpinTires.exe 0x00bdd200 _FUN_00bdd200 size=36
// RELOC: 0x1 DIR32 _g_00c34a98
// RELOC: 0xa DIR32 _g_00c34b64
// RELOC: 0xf DIR32 _g_00ccebd8
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be9860
extern "C" void __cdecl FUN_00bdd200() {
    FUN_00a94a30((int)&g_00ccebd8, (int)&g_00c34b64, 46, 61, (int)&g_00c34a98);
    atexit(FUN_00be9860);
}

// FUNCTION: SpinTires.exe 0x00bdd330 _FUN_00bdd330 size=36
// RELOC: 0x1 DIR32 _g_00c3438c
// RELOC: 0xa DIR32 _g_00c343c0
// RELOC: 0xf DIR32 _g_00ccec2c
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be9870
extern "C" void __cdecl FUN_00bdd330() {
    FUN_00a94a30((int)&g_00ccec2c, (int)&g_00c343c0, 46, 50, (int)&g_00c3438c);
    atexit(FUN_00be9870);
}

// FUNCTION: SpinTires.exe 0x00bdd450 _FUN_00bdd450 size=17
// RELOC: 0x1 REL32 _FUN_005061e0
// RELOC: 0x6 DIR32 _FUN_00be98b0
extern "C" void __cdecl FUN_00bdd450() {
    FUN_005061e0();
    atexit(FUN_00be98b0);
}

// FUNCTION: SpinTires.exe 0x00bdd470 _FUN_00bdd470 size=17
// RELOC: 0x1 REL32 _FUN_00506420
// RELOC: 0x6 DIR32 _FUN_00be98f0
extern "C" void __cdecl FUN_00bdd470() {
    FUN_00506420();
    atexit(FUN_00be98f0);
}

// FUNCTION: SpinTires.exe 0x00bdd580 _FUN_00bdd580 size=36
// RELOC: 0x1 DIR32 _g_00c33d18
// RELOC: 0xa DIR32 _g_00c33dbc
// RELOC: 0xf DIR32 _g_00ccecd0
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be9960
extern "C" void __cdecl FUN_00bdd580() {
    FUN_00a94a30((int)&g_00ccecd0, (int)&g_00c33dbc, 46, 55, (int)&g_00c33d18);
    atexit(FUN_00be9960);
}

// FUNCTION: SpinTires.exe 0x00bdd790 _FUN_00bdd790 size=36
// RELOC: 0x1 DIR32 _g_00c339a8
// RELOC: 0xa DIR32 _g_00c33a94
// RELOC: 0xf DIR32 _g_00cced44
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be99d0
extern "C" void __cdecl FUN_00bdd790() {
    FUN_00a94a30((int)&g_00cced44, (int)&g_00c33a94, 46, 60, (int)&g_00c339a8);
    atexit(FUN_00be99d0);
}

// FUNCTION: SpinTires.exe 0x00bdd870 _FUN_00bdd870 size=17
// RELOC: 0x1 REL32 _FUN_00518460
// RELOC: 0x6 DIR32 _FUN_00be9ad0
extern "C" void __cdecl FUN_00bdd870() {
    FUN_00518460();
    atexit(FUN_00be9ad0);
}

// FUNCTION: SpinTires.exe 0x00bdd9e0 _FUN_00bdd9e0 size=17
// RELOC: 0x1 REL32 _FUN_0051eee0
// RELOC: 0x6 DIR32 _FUN_00be9b10
extern "C" void __cdecl FUN_00bdd9e0() {
    FUN_0051eee0();
    atexit(FUN_00be9b10);
}

// FUNCTION: SpinTires.exe 0x00bdda40 _FUN_00bdda40 size=36
// RELOC: 0x1 DIR32 _g_00c2f0e0
// RELOC: 0xa DIR32 _g_00c2f244
// RELOC: 0xf DIR32 _g_00ccee04
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be9d90
extern "C" void __cdecl FUN_00bdda40() {
    FUN_00a94a30((int)&g_00ccee04, (int)&g_00c2f244, 0, 25, (int)&g_00c2f0e0);
    atexit(FUN_00be9d90);
}

// FUNCTION: SpinTires.exe 0x00bdda70 _FUN_00bdda70 size=36
// RELOC: 0x1 DIR32 _g_00c2f250
// RELOC: 0xa DIR32 _g_00c2f294
// RELOC: 0xf DIR32 _g_00ccee28
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be9da0
extern "C" void __cdecl FUN_00bdda70() {
    FUN_00a94a30((int)&g_00ccee28, (int)&g_00c2f294, 25, 31, (int)&g_00c2f250);
    atexit(FUN_00be9da0);
}

// FUNCTION: SpinTires.exe 0x00bddaa0 _FUN_00bddaa0 size=36
// RELOC: 0x1 DIR32 _g_00c2f2a8
// RELOC: 0xa DIR32 _g_00c2f2b0
// RELOC: 0xf DIR32 _g_00ccee4c
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be9db0
extern "C" void __cdecl FUN_00bddaa0() {
    FUN_00a94a30((int)&g_00ccee4c, (int)&g_00c2f2b0, 25, 26, (int)&g_00c2f2a8);
    atexit(FUN_00be9db0);
}

// FUNCTION: SpinTires.exe 0x00bddad0 _FUN_00bddad0 size=17
// RELOC: 0x1 REL32 _FUN_00548760
// RELOC: 0x6 DIR32 _FUN_00be9e00
extern "C" void __cdecl FUN_00bddad0() {
    FUN_00548760();
    atexit(FUN_00be9e00);
}

// FUNCTION: SpinTires.exe 0x00bddaf0 _FUN_00bddaf0 size=17
// RELOC: 0x1 REL32 _FUN_00548a00
// RELOC: 0x6 DIR32 _FUN_00be9e40
extern "C" void __cdecl FUN_00bddaf0() {
    FUN_00548a00();
    atexit(FUN_00be9e40);
}

// FUNCTION: SpinTires.exe 0x00bddc40 _FUN_00bddc40 size=36
// RELOC: 0x1 DIR32 _g_00c2dbfc
// RELOC: 0xa DIR32 _g_00c2dc18
// RELOC: 0xf DIR32 _g_00ccef4c
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be9f00
extern "C" void __cdecl FUN_00bddc40() {
    FUN_00a94a30((int)&g_00ccef4c, (int)&g_00c2dc18, 25, 27, (int)&g_00c2dbfc);
    atexit(FUN_00be9f00);
}

// FUNCTION: SpinTires.exe 0x00bddce0 _FUN_00bddce0 size=36
// RELOC: 0x1 DIR32 _g_00c2ca58
// RELOC: 0xa DIR32 _g_00c2ca68
// RELOC: 0xf DIR32 _g_00ccef7c
// RELOC: 0x14 REL32 _FUN_00a94a30@20
// RELOC: 0x19 DIR32 _FUN_00be9f40
extern "C" void __cdecl FUN_00bddce0() {
    FUN_00a94a30((int)&g_00ccef7c, (int)&g_00c2ca68, 47, 48, (int)&g_00c2ca58);
    atexit(FUN_00be9f40);
}

// ---------------------------------------------------------------------------
// Field clear across a word and its high byte.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00bdb6a0 _FUN_00bdb6a0 size=28
// RELOC: 0x2 DIR32 _g_00cce26c
// RELOC: 0xc DIR32 _g_00cce26c addend=3
// RELOC: 0x13 DIR32 _g_00cce26c
extern "C" void __cdecl FUN_00bdb6a0() {
    g_00cce26c.m_mid = 0;
    g_00cce26c.m_hi = 0;
    g_00cce26c.m_lo = 0;
}

// ---------------------------------------------------------------------------
// Three-float constant block: two component copies then a zero-product.
//
// FP/frame convention wall (class 6), 41 identical 39 B functions at 92.5%:
// target `0x18: fldz; 0x1a: fmull [_g_00c56e78]` vs compiled
// `0x18: fldl [__real@0000000000000000]; 0x1e: fmull [_g_00c56e78]` (43 B).
// MSVC 9.0 SP1 emits `fldz` for a literal 0.0 in a double product only with
// optimizations disabled (/Od or `#pragma optimize("", off)`), which forces
// `push ebp; mov ebp, esp` / `pop ebp` and still disagrees on the frame.
// Under /O2 + /fp:precise (and /GL + /LTCG) every clean spelling of zero
// (`0`, `0.0`, `0.0f`, `-0.0`, `double(0)`, temporaries) emits `fldl` of the
// zero double constant. Documented, not forced.
// ---------------------------------------------------------------------------

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bda3c0 _FUN_00bda3c0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cccd0c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cccd10
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cccd14
extern "C" void __cdecl FUN_00bda3c0() {
    g_00cccd0c = g_00c579c4;
    g_00cccd10 = g_00c579c0;
    g_00cccd14 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bda470 _FUN_00bda470 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cccd40
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cccd44
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cccd48
extern "C" void __cdecl FUN_00bda470() {
    g_00cccd40 = g_00c579c4;
    g_00cccd44 = g_00c579c0;
    g_00cccd48 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bda520 _FUN_00bda520 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cccd74
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cccd78
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cccd7c
extern "C" void __cdecl FUN_00bda520() {
    g_00cccd74 = g_00c579c4;
    g_00cccd78 = g_00c579c0;
    g_00cccd7c = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdac40 _FUN_00bdac40 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00ccdd44
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccdd48
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00ccdd4c
extern "C" void __cdecl FUN_00bdac40() {
    g_00ccdd44 = g_00c579c4;
    g_00ccdd48 = g_00c579c0;
    g_00ccdd4c = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdb0b0 _FUN_00bdb0b0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00ccdeb0
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccdeb4
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00ccdeb8
extern "C" void __cdecl FUN_00bdb0b0() {
    g_00ccdeb0 = g_00c579c4;
    g_00ccdeb4 = g_00c579c0;
    g_00ccdeb8 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdb1a0 _FUN_00bdb1a0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00ccdf1c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccdf20
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00ccdf24
extern "C" void __cdecl FUN_00bdb1a0() {
    g_00ccdf1c = g_00c579c4;
    g_00ccdf20 = g_00c579c0;
    g_00ccdf24 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdb400 _FUN_00bdb400 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00ccdfe0
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccdfe4
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00ccdfe8
extern "C" void __cdecl FUN_00bdb400() {
    g_00ccdfe0 = g_00c579c4;
    g_00ccdfe4 = g_00c579c0;
    g_00ccdfe8 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdb530 _FUN_00bdb530 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce044
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce048
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce04c
extern "C" void __cdecl FUN_00bdb530() {
    g_00cce044 = g_00c579c4;
    g_00cce048 = g_00c579c0;
    g_00cce04c = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdb710 _FUN_00bdb710 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce280
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce284
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce288
extern "C" void __cdecl FUN_00bdb710() {
    g_00cce280 = g_00c579c4;
    g_00cce284 = g_00c579c0;
    g_00cce288 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdb860 _FUN_00bdb860 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce300
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce304
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce308
extern "C" void __cdecl FUN_00bdb860() {
    g_00cce300 = g_00c579c4;
    g_00cce304 = g_00c579c0;
    g_00cce308 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdb990 _FUN_00bdb990 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce36c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce370
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce374
extern "C" void __cdecl FUN_00bdb990() {
    g_00cce36c = g_00c579c4;
    g_00cce370 = g_00c579c0;
    g_00cce374 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdba70 _FUN_00bdba70 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce3b4
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce3b8
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce3bc
extern "C" void __cdecl FUN_00bdba70() {
    g_00cce3b4 = g_00c579c4;
    g_00cce3b8 = g_00c579c0;
    g_00cce3bc = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdbb40 _FUN_00bdbb40 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce400
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce404
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce408
extern "C" void __cdecl FUN_00bdbb40() {
    g_00cce400 = g_00c579c4;
    g_00cce404 = g_00c579c0;
    g_00cce408 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdbbf0 _FUN_00bdbbf0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce434
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce438
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce43c
extern "C" void __cdecl FUN_00bdbbf0() {
    g_00cce434 = g_00c579c4;
    g_00cce438 = g_00c579c0;
    g_00cce43c = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdbca0 _FUN_00bdbca0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce464
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce468
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce46c
extern "C" void __cdecl FUN_00bdbca0() {
    g_00cce464 = g_00c579c4;
    g_00cce468 = g_00c579c0;
    g_00cce46c = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdbe10 _FUN_00bdbe10 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce534
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce538
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce53c
extern "C" void __cdecl FUN_00bdbe10() {
    g_00cce534 = g_00c579c4;
    g_00cce538 = g_00c579c0;
    g_00cce53c = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdbfb0 _FUN_00bdbfb0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce6dc
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce6e0
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce6e4
extern "C" void __cdecl FUN_00bdbfb0() {
    g_00cce6dc = g_00c579c4;
    g_00cce6e0 = g_00c579c0;
    g_00cce6e4 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdc290 _FUN_00bdc290 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce6ec
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce6f0
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce6f4
extern "C" void __cdecl FUN_00bdc290() {
    g_00cce6ec = g_00c579c4;
    g_00cce6f0 = g_00c579c0;
    g_00cce6f4 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdc310 _FUN_00bdc310 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce710
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce714
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce718
extern "C" void __cdecl FUN_00bdc310() {
    g_00cce710 = g_00c579c4;
    g_00cce714 = g_00c579c0;
    g_00cce718 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdc390 _FUN_00bdc390 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce738
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce73c
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce740
extern "C" void __cdecl FUN_00bdc390() {
    g_00cce738 = g_00c579c4;
    g_00cce73c = g_00c579c0;
    g_00cce740 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdc440 _FUN_00bdc440 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce80c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce810
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce814
extern "C" void __cdecl FUN_00bdc440() {
    g_00cce80c = g_00c579c4;
    g_00cce810 = g_00c579c0;
    g_00cce814 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdc670 _FUN_00bdc670 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce81c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce820
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce824
extern "C" void __cdecl FUN_00bdc670() {
    g_00cce81c = g_00c579c4;
    g_00cce820 = g_00c579c0;
    g_00cce824 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdc7b0 _FUN_00bdc7b0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce870
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce874
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce878
extern "C" void __cdecl FUN_00bdc7b0() {
    g_00cce870 = g_00c579c4;
    g_00cce874 = g_00c579c0;
    g_00cce878 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdc830 _FUN_00bdc830 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce898
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce89c
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce8a0
extern "C" void __cdecl FUN_00bdc830() {
    g_00cce898 = g_00c579c4;
    g_00cce89c = g_00c579c0;
    g_00cce8a0 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdc8b0 _FUN_00bdc8b0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce8c4
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce8c8
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce8cc
extern "C" void __cdecl FUN_00bdc8b0() {
    g_00cce8c4 = g_00c579c4;
    g_00cce8c8 = g_00c579c0;
    g_00cce8cc = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdc9a0 _FUN_00bdc9a0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce8e8
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce8ec
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce8f0
extern "C" void __cdecl FUN_00bdc9a0() {
    g_00cce8e8 = g_00c579c4;
    g_00cce8ec = g_00c579c0;
    g_00cce8f0 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdcac0 _FUN_00bdcac0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce95c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce960
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce964
extern "C" void __cdecl FUN_00bdcac0() {
    g_00cce95c = g_00c579c4;
    g_00cce960 = g_00c579c0;
    g_00cce964 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdcb40 _FUN_00bdcb40 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce984
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce988
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce98c
extern "C" void __cdecl FUN_00bdcb40() {
    g_00cce984 = g_00c579c4;
    g_00cce988 = g_00c579c0;
    g_00cce98c = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdcc50 _FUN_00bdcc50 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cce9f4
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce9f8
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cce9fc
extern "C" void __cdecl FUN_00bdcc50() {
    g_00cce9f4 = g_00c579c4;
    g_00cce9f8 = g_00c579c0;
    g_00cce9fc = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdccd0 _FUN_00bdccd0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00ccea1c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccea20
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00ccea24
extern "C" void __cdecl FUN_00bdccd0() {
    g_00ccea1c = g_00c579c4;
    g_00ccea20 = g_00c579c0;
    g_00ccea24 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdcde0 _FUN_00bdcde0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00ccea8c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccea90
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00ccea94
extern "C" void __cdecl FUN_00bdcde0() {
    g_00ccea8c = g_00c579c4;
    g_00ccea90 = g_00c579c0;
    g_00ccea94 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdcec0 _FUN_00bdcec0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00ccead8
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cceadc
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cceae0
extern "C" void __cdecl FUN_00bdcec0() {
    g_00ccead8 = g_00c579c4;
    g_00cceadc = g_00c579c0;
    g_00cceae0 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdcf40 _FUN_00bdcf40 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cceb00
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cceb04
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cceb08
extern "C" void __cdecl FUN_00bdcf40() {
    g_00cceb00 = g_00c579c4;
    g_00cceb04 = g_00c579c0;
    g_00cceb08 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdcfc0 _FUN_00bdcfc0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cceb24
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cceb28
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cceb2c
extern "C" void __cdecl FUN_00bdcfc0() {
    g_00cceb24 = g_00c579c4;
    g_00cceb28 = g_00c579c0;
    g_00cceb2c = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdd0b0 _FUN_00bdd0b0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cceb50
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cceb54
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cceb58
extern "C" void __cdecl FUN_00bdd0b0() {
    g_00cceb50 = g_00c579c4;
    g_00cceb54 = g_00c579c0;
    g_00cceb58 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdd150 _FUN_00bdd150 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cceb8c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cceb90
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cceb94
extern "C" void __cdecl FUN_00bdd150() {
    g_00cceb8c = g_00c579c4;
    g_00cceb90 = g_00c579c0;
    g_00cceb94 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdd2b0 _FUN_00bdd2b0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00ccec04
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccec08
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00ccec0c
extern "C" void __cdecl FUN_00bdd2b0() {
    g_00ccec04 = g_00c579c4;
    g_00ccec08 = g_00c579c0;
    g_00ccec0c = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdd3d0 _FUN_00bdd3d0 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00ccec50
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccec54
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00ccec58
extern "C" void __cdecl FUN_00bdd3d0() {
    g_00ccec50 = g_00c579c4;
    g_00ccec54 = g_00c579c0;
    g_00ccec58 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdd500 _FUN_00bdd500 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cceca8
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccecac
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00ccecb0
extern "C" void __cdecl FUN_00bdd500() {
    g_00cceca8 = g_00c579c4;
    g_00ccecac = g_00c579c0;
    g_00ccecb0 = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdd620 _FUN_00bdd620 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00ccecf4
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccecf8
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00ccecfc
extern "C" void __cdecl FUN_00bdd620() {
    g_00ccecf4 = g_00c579c4;
    g_00ccecf8 = g_00c579c0;
    g_00ccecfc = 0.0 * g_00c56e78;
}

// Residue: target `fldz` vs base `fld st, qword ptr [_g_00c56e78]` (referent).
// FUNCTION: SpinTires.exe 0x00bdd710 _FUN_00bdd710 size=39
// RELOC: 0x2 DIR32 _g_00c579c4
// RELOC: 0x8 DIR32 _g_00cced1c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cced20
// RELOC: 0x1c DIR32 _g_00c56e78
// RELOC: 0x22 DIR32 _g_00cced24
extern "C" void __cdecl FUN_00bdd710() {
    g_00cced1c = g_00c579c4;
    g_00cced20 = g_00c579c0;
    g_00cced24 = 0.0 * g_00c56e78;
}

// ---------------------------------------------------------------------------
// Three independent float copies.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00bda410 _FUN_00bda410 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cccd24
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cccd28
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cccd2c
extern "C" void __cdecl FUN_00bda410() {
    g_00cccd24 = g_00c579d0;
    g_00cccd28 = g_00c579c0;
    g_00cccd2c = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bda4c0 _FUN_00bda4c0 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cccd58
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cccd5c
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cccd60
extern "C" void __cdecl FUN_00bda4c0() {
    g_00cccd58 = g_00c579d0;
    g_00cccd5c = g_00c579c0;
    g_00cccd60 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bda570 _FUN_00bda570 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cccd8c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cccd90
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cccd94
extern "C" void __cdecl FUN_00bda570() {
    g_00cccd8c = g_00c579d0;
    g_00cccd90 = g_00c579c0;
    g_00cccd94 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdac90 _FUN_00bdac90 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00ccdd5c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccdd60
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00ccdd64
extern "C" void __cdecl FUN_00bdac90() {
    g_00ccdd5c = g_00c579d0;
    g_00ccdd60 = g_00c579c0;
    g_00ccdd64 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdb100 _FUN_00bdb100 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00ccdec8
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccdecc
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00ccded0
extern "C" void __cdecl FUN_00bdb100() {
    g_00ccdec8 = g_00c579d0;
    g_00ccdecc = g_00c579c0;
    g_00ccded0 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdb1f0 _FUN_00bdb1f0 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00ccdf34
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccdf38
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00ccdf3c
extern "C" void __cdecl FUN_00bdb1f0() {
    g_00ccdf34 = g_00c579d0;
    g_00ccdf38 = g_00c579c0;
    g_00ccdf3c = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdb450 _FUN_00bdb450 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00ccdff8
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccdffc
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce000
extern "C" void __cdecl FUN_00bdb450() {
    g_00ccdff8 = g_00c579d0;
    g_00ccdffc = g_00c579c0;
    g_00cce000 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdb580 _FUN_00bdb580 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce05c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce060
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce064
extern "C" void __cdecl FUN_00bdb580() {
    g_00cce05c = g_00c579d0;
    g_00cce060 = g_00c579c0;
    g_00cce064 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdb760 _FUN_00bdb760 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce298
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce29c
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce2a0
extern "C" void __cdecl FUN_00bdb760() {
    g_00cce298 = g_00c579d0;
    g_00cce29c = g_00c579c0;
    g_00cce2a0 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdb8b0 _FUN_00bdb8b0 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce318
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce31c
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce320
extern "C" void __cdecl FUN_00bdb8b0() {
    g_00cce318 = g_00c579d0;
    g_00cce31c = g_00c579c0;
    g_00cce320 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdb9e0 _FUN_00bdb9e0 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce384
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce388
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce38c
extern "C" void __cdecl FUN_00bdb9e0() {
    g_00cce384 = g_00c579d0;
    g_00cce388 = g_00c579c0;
    g_00cce38c = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdbac0 _FUN_00bdbac0 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce3cc
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce3d0
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce3d4
extern "C" void __cdecl FUN_00bdbac0() {
    g_00cce3cc = g_00c579d0;
    g_00cce3d0 = g_00c579c0;
    g_00cce3d4 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdbb90 _FUN_00bdbb90 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce418
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce41c
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce420
extern "C" void __cdecl FUN_00bdbb90() {
    g_00cce418 = g_00c579d0;
    g_00cce41c = g_00c579c0;
    g_00cce420 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdbc40 _FUN_00bdbc40 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce44c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce450
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce454
extern "C" void __cdecl FUN_00bdbc40() {
    g_00cce44c = g_00c579d0;
    g_00cce450 = g_00c579c0;
    g_00cce454 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdbcf0 _FUN_00bdbcf0 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce47c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce480
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce484
extern "C" void __cdecl FUN_00bdbcf0() {
    g_00cce47c = g_00c579d0;
    g_00cce480 = g_00c579c0;
    g_00cce484 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdbe60 _FUN_00bdbe60 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce54c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce550
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce554
extern "C" void __cdecl FUN_00bdbe60() {
    g_00cce54c = g_00c579d0;
    g_00cce550 = g_00c579c0;
    g_00cce554 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdc000 _FUN_00bdc000 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce660
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce664
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce668
extern "C" void __cdecl FUN_00bdc000() {
    g_00cce660 = g_00c579d0;
    g_00cce664 = g_00c579c0;
    g_00cce668 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdc2e0 _FUN_00bdc2e0 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce704
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce708
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce70c
extern "C" void __cdecl FUN_00bdc2e0() {
    g_00cce704 = g_00c579d0;
    g_00cce708 = g_00c579c0;
    g_00cce70c = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdc360 _FUN_00bdc360 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce728
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce72c
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce730
extern "C" void __cdecl FUN_00bdc360() {
    g_00cce728 = g_00c579d0;
    g_00cce72c = g_00c579c0;
    g_00cce730 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdc3e0 _FUN_00bdc3e0 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce750
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce754
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce758
extern "C" void __cdecl FUN_00bdc3e0() {
    g_00cce750 = g_00c579d0;
    g_00cce754 = g_00c579c0;
    g_00cce758 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdc490 _FUN_00bdc490 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce7dc
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce7e0
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce7e4
extern "C" void __cdecl FUN_00bdc490() {
    g_00cce7dc = g_00c579d0;
    g_00cce7e0 = g_00c579c0;
    g_00cce7e4 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdc6c0 _FUN_00bdc6c0 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce834
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce838
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce83c
extern "C" void __cdecl FUN_00bdc6c0() {
    g_00cce834 = g_00c579d0;
    g_00cce838 = g_00c579c0;
    g_00cce83c = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdc800 _FUN_00bdc800 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce888
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce88c
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce890
extern "C" void __cdecl FUN_00bdc800() {
    g_00cce888 = g_00c579d0;
    g_00cce88c = g_00c579c0;
    g_00cce890 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdc880 _FUN_00bdc880 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce8b0
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce8b4
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce8b8
extern "C" void __cdecl FUN_00bdc880() {
    g_00cce8b0 = g_00c579d0;
    g_00cce8b4 = g_00c579c0;
    g_00cce8b8 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdc900 _FUN_00bdc900 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce8dc
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce8e0
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce8e4
extern "C" void __cdecl FUN_00bdc900() {
    g_00cce8dc = g_00c579d0;
    g_00cce8e0 = g_00c579c0;
    g_00cce8e4 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdc9f0 _FUN_00bdc9f0 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce900
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce904
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce908
extern "C" void __cdecl FUN_00bdc9f0() {
    g_00cce900 = g_00c579d0;
    g_00cce904 = g_00c579c0;
    g_00cce908 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdcb10 _FUN_00bdcb10 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce974
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce978
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce97c
extern "C" void __cdecl FUN_00bdcb10() {
    g_00cce974 = g_00c579d0;
    g_00cce978 = g_00c579c0;
    g_00cce97c = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdcb90 _FUN_00bdcb90 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cce99c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cce9a0
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cce9a4
extern "C" void __cdecl FUN_00bdcb90() {
    g_00cce99c = g_00c579d0;
    g_00cce9a0 = g_00c579c0;
    g_00cce9a4 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdcca0 _FUN_00bdcca0 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00ccea0c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccea10
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00ccea14
extern "C" void __cdecl FUN_00bdcca0() {
    g_00ccea0c = g_00c579d0;
    g_00ccea10 = g_00c579c0;
    g_00ccea14 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdcd20 _FUN_00bdcd20 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00ccea34
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccea38
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00ccea3c
extern "C" void __cdecl FUN_00bdcd20() {
    g_00ccea34 = g_00c579d0;
    g_00ccea38 = g_00c579c0;
    g_00ccea3c = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdce30 _FUN_00bdce30 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cceaa4
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cceaa8
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cceaac
extern "C" void __cdecl FUN_00bdce30() {
    g_00cceaa4 = g_00c579d0;
    g_00cceaa8 = g_00c579c0;
    g_00cceaac = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdcf10 _FUN_00bdcf10 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cceaf0
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cceaf4
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cceaf8
extern "C" void __cdecl FUN_00bdcf10() {
    g_00cceaf0 = g_00c579d0;
    g_00cceaf4 = g_00c579c0;
    g_00cceaf8 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdcf90 _FUN_00bdcf90 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cceb18
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cceb1c
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cceb20
extern "C" void __cdecl FUN_00bdcf90() {
    g_00cceb18 = g_00c579d0;
    g_00cceb1c = g_00c579c0;
    g_00cceb20 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdd010 _FUN_00bdd010 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cceb3c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cceb40
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cceb44
extern "C" void __cdecl FUN_00bdd010() {
    g_00cceb3c = g_00c579d0;
    g_00cceb40 = g_00c579c0;
    g_00cceb44 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdd100 _FUN_00bdd100 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cceb68
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cceb6c
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cceb70
extern "C" void __cdecl FUN_00bdd100() {
    g_00cceb68 = g_00c579d0;
    g_00cceb6c = g_00c579c0;
    g_00cceb70 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdd1a0 _FUN_00bdd1a0 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cceba4
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cceba8
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00ccebac
extern "C" void __cdecl FUN_00bdd1a0() {
    g_00cceba4 = g_00c579d0;
    g_00cceba8 = g_00c579c0;
    g_00ccebac = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdd300 _FUN_00bdd300 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00ccec1c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccec20
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00ccec24
extern "C" void __cdecl FUN_00bdd300() {
    g_00ccec1c = g_00c579d0;
    g_00ccec20 = g_00c579c0;
    g_00ccec24 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdd420 _FUN_00bdd420 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00ccec68
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccec6c
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00ccec70
extern "C" void __cdecl FUN_00bdd420() {
    g_00ccec68 = g_00c579d0;
    g_00ccec6c = g_00c579c0;
    g_00ccec70 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdd550 _FUN_00bdd550 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00ccecc0
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00ccecc4
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00ccecc8
extern "C" void __cdecl FUN_00bdd550() {
    g_00ccecc0 = g_00c579d0;
    g_00ccecc4 = g_00c579c0;
    g_00ccecc8 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdd670 _FUN_00bdd670 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cced0c
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cced10
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cced14
extern "C" void __cdecl FUN_00bdd670() {
    g_00cced0c = g_00c579d0;
    g_00cced10 = g_00c579c0;
    g_00cced14 = g_00c579cc;
}

// FUNCTION: SpinTires.exe 0x00bdd760 _FUN_00bdd760 size=37
// RELOC: 0x2 DIR32 _g_00c579d0
// RELOC: 0x8 DIR32 _g_00cced34
// RELOC: 0xe DIR32 _g_00c579c0
// RELOC: 0x14 DIR32 _g_00cced38
// RELOC: 0x1a DIR32 _g_00c579cc
// RELOC: 0x20 DIR32 _g_00cced3c
extern "C" void __cdecl FUN_00bdd760() {
    g_00cced34 = g_00c579d0;
    g_00cced38 = g_00c579c0;
    g_00cced3c = g_00c579cc;
}

// ---------------------------------------------------------------------------
// Broadcast one float into three consecutive slots.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00bda3f0 _FUN_00bda3f0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cccd18
// RELOC: 0xe DIR32 _g_00cccd1c
// RELOC: 0x14 DIR32 _g_00cccd20
extern "C" void __cdecl FUN_00bda3f0() {
    g_00cccd18 = g_00c579c8;
    g_00cccd1c = g_00c579c8;
    g_00cccd20 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bda4a0 _FUN_00bda4a0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cccd4c
// RELOC: 0xe DIR32 _g_00cccd50
// RELOC: 0x14 DIR32 _g_00cccd54
extern "C" void __cdecl FUN_00bda4a0() {
    g_00cccd4c = g_00c579c8;
    g_00cccd50 = g_00c579c8;
    g_00cccd54 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bda550 _FUN_00bda550 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cccd80
// RELOC: 0xe DIR32 _g_00cccd84
// RELOC: 0x14 DIR32 _g_00cccd88
extern "C" void __cdecl FUN_00bda550() {
    g_00cccd80 = g_00c579c8;
    g_00cccd84 = g_00c579c8;
    g_00cccd88 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdac70 _FUN_00bdac70 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00ccdd50
// RELOC: 0xe DIR32 _g_00ccdd54
// RELOC: 0x14 DIR32 _g_00ccdd58
extern "C" void __cdecl FUN_00bdac70() {
    g_00ccdd50 = g_00c579c8;
    g_00ccdd54 = g_00c579c8;
    g_00ccdd58 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdb0e0 _FUN_00bdb0e0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00ccdebc
// RELOC: 0xe DIR32 _g_00ccdec0
// RELOC: 0x14 DIR32 _g_00ccdec4
extern "C" void __cdecl FUN_00bdb0e0() {
    g_00ccdebc = g_00c579c8;
    g_00ccdec0 = g_00c579c8;
    g_00ccdec4 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdb1d0 _FUN_00bdb1d0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00ccdf28
// RELOC: 0xe DIR32 _g_00ccdf2c
// RELOC: 0x14 DIR32 _g_00ccdf30
extern "C" void __cdecl FUN_00bdb1d0() {
    g_00ccdf28 = g_00c579c8;
    g_00ccdf2c = g_00c579c8;
    g_00ccdf30 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdb430 _FUN_00bdb430 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00ccdfec
// RELOC: 0xe DIR32 _g_00ccdff0
// RELOC: 0x14 DIR32 _g_00ccdff4
extern "C" void __cdecl FUN_00bdb430() {
    g_00ccdfec = g_00c579c8;
    g_00ccdff0 = g_00c579c8;
    g_00ccdff4 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdb560 _FUN_00bdb560 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce050
// RELOC: 0xe DIR32 _g_00cce054
// RELOC: 0x14 DIR32 _g_00cce058
extern "C" void __cdecl FUN_00bdb560() {
    g_00cce050 = g_00c579c8;
    g_00cce054 = g_00c579c8;
    g_00cce058 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdb740 _FUN_00bdb740 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce28c
// RELOC: 0xe DIR32 _g_00cce290
// RELOC: 0x14 DIR32 _g_00cce294
extern "C" void __cdecl FUN_00bdb740() {
    g_00cce28c = g_00c579c8;
    g_00cce290 = g_00c579c8;
    g_00cce294 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdb890 _FUN_00bdb890 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce30c
// RELOC: 0xe DIR32 _g_00cce310
// RELOC: 0x14 DIR32 _g_00cce314
extern "C" void __cdecl FUN_00bdb890() {
    g_00cce30c = g_00c579c8;
    g_00cce310 = g_00c579c8;
    g_00cce314 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdb9c0 _FUN_00bdb9c0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce378
// RELOC: 0xe DIR32 _g_00cce37c
// RELOC: 0x14 DIR32 _g_00cce380
extern "C" void __cdecl FUN_00bdb9c0() {
    g_00cce378 = g_00c579c8;
    g_00cce37c = g_00c579c8;
    g_00cce380 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdbaa0 _FUN_00bdbaa0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce3c0
// RELOC: 0xe DIR32 _g_00cce3c4
// RELOC: 0x14 DIR32 _g_00cce3c8
extern "C" void __cdecl FUN_00bdbaa0() {
    g_00cce3c0 = g_00c579c8;
    g_00cce3c4 = g_00c579c8;
    g_00cce3c8 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdbb70 _FUN_00bdbb70 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce40c
// RELOC: 0xe DIR32 _g_00cce410
// RELOC: 0x14 DIR32 _g_00cce414
extern "C" void __cdecl FUN_00bdbb70() {
    g_00cce40c = g_00c579c8;
    g_00cce410 = g_00c579c8;
    g_00cce414 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdbc20 _FUN_00bdbc20 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce440
// RELOC: 0xe DIR32 _g_00cce444
// RELOC: 0x14 DIR32 _g_00cce448
extern "C" void __cdecl FUN_00bdbc20() {
    g_00cce440 = g_00c579c8;
    g_00cce444 = g_00c579c8;
    g_00cce448 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdbcd0 _FUN_00bdbcd0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce470
// RELOC: 0xe DIR32 _g_00cce474
// RELOC: 0x14 DIR32 _g_00cce478
extern "C" void __cdecl FUN_00bdbcd0() {
    g_00cce470 = g_00c579c8;
    g_00cce474 = g_00c579c8;
    g_00cce478 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdbe40 _FUN_00bdbe40 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce540
// RELOC: 0xe DIR32 _g_00cce544
// RELOC: 0x14 DIR32 _g_00cce548
extern "C" void __cdecl FUN_00bdbe40() {
    g_00cce540 = g_00c579c8;
    g_00cce544 = g_00c579c8;
    g_00cce548 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdbfe0 _FUN_00bdbfe0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce66c
// RELOC: 0xe DIR32 _g_00cce670
// RELOC: 0x14 DIR32 _g_00cce674
extern "C" void __cdecl FUN_00bdbfe0() {
    g_00cce66c = g_00c579c8;
    g_00cce670 = g_00c579c8;
    g_00cce674 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdc2c0 _FUN_00bdc2c0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce6f8
// RELOC: 0xe DIR32 _g_00cce6fc
// RELOC: 0x14 DIR32 _g_00cce700
extern "C" void __cdecl FUN_00bdc2c0() {
    g_00cce6f8 = g_00c579c8;
    g_00cce6fc = g_00c579c8;
    g_00cce700 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdc340 _FUN_00bdc340 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce71c
// RELOC: 0xe DIR32 _g_00cce720
// RELOC: 0x14 DIR32 _g_00cce724
extern "C" void __cdecl FUN_00bdc340() {
    g_00cce71c = g_00c579c8;
    g_00cce720 = g_00c579c8;
    g_00cce724 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdc3c0 _FUN_00bdc3c0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce744
// RELOC: 0xe DIR32 _g_00cce748
// RELOC: 0x14 DIR32 _g_00cce74c
extern "C" void __cdecl FUN_00bdc3c0() {
    g_00cce744 = g_00c579c8;
    g_00cce748 = g_00c579c8;
    g_00cce74c = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdc470 _FUN_00bdc470 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce7e8
// RELOC: 0xe DIR32 _g_00cce7ec
// RELOC: 0x14 DIR32 _g_00cce7f0
extern "C" void __cdecl FUN_00bdc470() {
    g_00cce7e8 = g_00c579c8;
    g_00cce7ec = g_00c579c8;
    g_00cce7f0 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdc6a0 _FUN_00bdc6a0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce828
// RELOC: 0xe DIR32 _g_00cce82c
// RELOC: 0x14 DIR32 _g_00cce830
extern "C" void __cdecl FUN_00bdc6a0() {
    g_00cce828 = g_00c579c8;
    g_00cce82c = g_00c579c8;
    g_00cce830 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdc7e0 _FUN_00bdc7e0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce87c
// RELOC: 0xe DIR32 _g_00cce880
// RELOC: 0x14 DIR32 _g_00cce884
extern "C" void __cdecl FUN_00bdc7e0() {
    g_00cce87c = g_00c579c8;
    g_00cce880 = g_00c579c8;
    g_00cce884 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdc860 _FUN_00bdc860 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce8a4
// RELOC: 0xe DIR32 _g_00cce8a8
// RELOC: 0x14 DIR32 _g_00cce8ac
extern "C" void __cdecl FUN_00bdc860() {
    g_00cce8a4 = g_00c579c8;
    g_00cce8a8 = g_00c579c8;
    g_00cce8ac = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdc8e0 _FUN_00bdc8e0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce8d0
// RELOC: 0xe DIR32 _g_00cce8d4
// RELOC: 0x14 DIR32 _g_00cce8d8
extern "C" void __cdecl FUN_00bdc8e0() {
    g_00cce8d0 = g_00c579c8;
    g_00cce8d4 = g_00c579c8;
    g_00cce8d8 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdc9d0 _FUN_00bdc9d0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce8f4
// RELOC: 0xe DIR32 _g_00cce8f8
// RELOC: 0x14 DIR32 _g_00cce8fc
extern "C" void __cdecl FUN_00bdc9d0() {
    g_00cce8f4 = g_00c579c8;
    g_00cce8f8 = g_00c579c8;
    g_00cce8fc = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdcaf0 _FUN_00bdcaf0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce968
// RELOC: 0xe DIR32 _g_00cce96c
// RELOC: 0x14 DIR32 _g_00cce970
extern "C" void __cdecl FUN_00bdcaf0() {
    g_00cce968 = g_00c579c8;
    g_00cce96c = g_00c579c8;
    g_00cce970 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdcb70 _FUN_00bdcb70 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cce990
// RELOC: 0xe DIR32 _g_00cce994
// RELOC: 0x14 DIR32 _g_00cce998
extern "C" void __cdecl FUN_00bdcb70() {
    g_00cce990 = g_00c579c8;
    g_00cce994 = g_00c579c8;
    g_00cce998 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdcc80 _FUN_00bdcc80 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00ccea00
// RELOC: 0xe DIR32 _g_00ccea04
// RELOC: 0x14 DIR32 _g_00ccea08
extern "C" void __cdecl FUN_00bdcc80() {
    g_00ccea00 = g_00c579c8;
    g_00ccea04 = g_00c579c8;
    g_00ccea08 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdcd00 _FUN_00bdcd00 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00ccea28
// RELOC: 0xe DIR32 _g_00ccea2c
// RELOC: 0x14 DIR32 _g_00ccea30
extern "C" void __cdecl FUN_00bdcd00() {
    g_00ccea28 = g_00c579c8;
    g_00ccea2c = g_00c579c8;
    g_00ccea30 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdce10 _FUN_00bdce10 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00ccea98
// RELOC: 0xe DIR32 _g_00ccea9c
// RELOC: 0x14 DIR32 _g_00cceaa0
extern "C" void __cdecl FUN_00bdce10() {
    g_00ccea98 = g_00c579c8;
    g_00ccea9c = g_00c579c8;
    g_00cceaa0 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdcef0 _FUN_00bdcef0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cceae4
// RELOC: 0xe DIR32 _g_00cceae8
// RELOC: 0x14 DIR32 _g_00cceaec
extern "C" void __cdecl FUN_00bdcef0() {
    g_00cceae4 = g_00c579c8;
    g_00cceae8 = g_00c579c8;
    g_00cceaec = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdcf70 _FUN_00bdcf70 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cceb0c
// RELOC: 0xe DIR32 _g_00cceb10
// RELOC: 0x14 DIR32 _g_00cceb14
extern "C" void __cdecl FUN_00bdcf70() {
    g_00cceb0c = g_00c579c8;
    g_00cceb10 = g_00c579c8;
    g_00cceb14 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdcff0 _FUN_00bdcff0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cceb30
// RELOC: 0xe DIR32 _g_00cceb34
// RELOC: 0x14 DIR32 _g_00cceb38
extern "C" void __cdecl FUN_00bdcff0() {
    g_00cceb30 = g_00c579c8;
    g_00cceb34 = g_00c579c8;
    g_00cceb38 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdd0e0 _FUN_00bdd0e0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cceb5c
// RELOC: 0xe DIR32 _g_00cceb60
// RELOC: 0x14 DIR32 _g_00cceb64
extern "C" void __cdecl FUN_00bdd0e0() {
    g_00cceb5c = g_00c579c8;
    g_00cceb60 = g_00c579c8;
    g_00cceb64 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdd180 _FUN_00bdd180 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cceb98
// RELOC: 0xe DIR32 _g_00cceb9c
// RELOC: 0x14 DIR32 _g_00cceba0
extern "C" void __cdecl FUN_00bdd180() {
    g_00cceb98 = g_00c579c8;
    g_00cceb9c = g_00c579c8;
    g_00cceba0 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdd2e0 _FUN_00bdd2e0 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00ccec10
// RELOC: 0xe DIR32 _g_00ccec14
// RELOC: 0x14 DIR32 _g_00ccec18
extern "C" void __cdecl FUN_00bdd2e0() {
    g_00ccec10 = g_00c579c8;
    g_00ccec14 = g_00c579c8;
    g_00ccec18 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdd400 _FUN_00bdd400 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00ccec5c
// RELOC: 0xe DIR32 _g_00ccec60
// RELOC: 0x14 DIR32 _g_00ccec64
extern "C" void __cdecl FUN_00bdd400() {
    g_00ccec5c = g_00c579c8;
    g_00ccec60 = g_00c579c8;
    g_00ccec64 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdd530 _FUN_00bdd530 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00ccecb4
// RELOC: 0xe DIR32 _g_00ccecb8
// RELOC: 0x14 DIR32 _g_00ccecbc
extern "C" void __cdecl FUN_00bdd530() {
    g_00ccecb4 = g_00c579c8;
    g_00ccecb8 = g_00c579c8;
    g_00ccecbc = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdd650 _FUN_00bdd650 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cced00
// RELOC: 0xe DIR32 _g_00cced04
// RELOC: 0x14 DIR32 _g_00cced08
extern "C" void __cdecl FUN_00bdd650() {
    g_00cced00 = g_00c579c8;
    g_00cced04 = g_00c579c8;
    g_00cced08 = g_00c579c8;
}

// FUNCTION: SpinTires.exe 0x00bdd740 _FUN_00bdd740 size=25
// RELOC: 0x2 DIR32 _g_00c579c8
// RELOC: 0x8 DIR32 _g_00cced28
// RELOC: 0xe DIR32 _g_00cced2c
// RELOC: 0x14 DIR32 _g_00cced30
extern "C" void __cdecl FUN_00bdd740() {
    g_00cced28 = g_00c579c8;
    g_00cced2c = g_00c579c8;
    g_00cced30 = g_00c579c8;
}


// ---------------------------------------------------------------------------
// Tail-call thunks (5 B `jmp rel32`), grouped by target.
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_00404770();

// FUNCTION: SpinTires.exe 0x00bce8f0 _thunk_00bce8f0 size=5
extern "C" void __cdecl thunk_00bce8f0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bce900 _thunk_00bce900 size=5
extern "C" void __cdecl thunk_00bce900() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bce910 _thunk_00bce910 size=5
extern "C" void __cdecl thunk_00bce910() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bce920 _thunk_00bce920 size=5
extern "C" void __cdecl thunk_00bce920() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bce950 _thunk_00bce950 size=5
extern "C" void __cdecl thunk_00bce950() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bce960 _thunk_00bce960 size=5
extern "C" void __cdecl thunk_00bce960() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bce970 _thunk_00bce970 size=5
extern "C" void __cdecl thunk_00bce970() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bce980 _thunk_00bce980 size=5
extern "C" void __cdecl thunk_00bce980() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bce990 _thunk_00bce990 size=5
extern "C" void __cdecl thunk_00bce990() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcea50 _thunk_00bcea50 size=5
extern "C" void __cdecl thunk_00bcea50() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcea60 _thunk_00bcea60 size=5
extern "C" void __cdecl thunk_00bcea60() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bceb60 _thunk_00bceb60 size=5
extern "C" void __cdecl thunk_00bceb60() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bceb70 _thunk_00bceb70 size=5
extern "C" void __cdecl thunk_00bceb70() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bceb80 _thunk_00bceb80 size=5
extern "C" void __cdecl thunk_00bceb80() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bceb90 _thunk_00bceb90 size=5
extern "C" void __cdecl thunk_00bceb90() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bced90 _thunk_00bced90 size=5
extern "C" void __cdecl thunk_00bced90() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bceda0 _thunk_00bceda0 size=5
extern "C" void __cdecl thunk_00bceda0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcedb0 _thunk_00bcedb0 size=5
extern "C" void __cdecl thunk_00bcedb0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcede0 _thunk_00bcede0 size=5
extern "C" void __cdecl thunk_00bcede0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcedf0 _thunk_00bcedf0 size=5
extern "C" void __cdecl thunk_00bcedf0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcee00 _thunk_00bcee00 size=5
extern "C" void __cdecl thunk_00bcee00() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcee80 _thunk_00bcee80 size=5
extern "C" void __cdecl thunk_00bcee80() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bceef0 _thunk_00bceef0 size=5
extern "C" void __cdecl thunk_00bceef0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcef50 _thunk_00bcef50 size=5
extern "C" void __cdecl thunk_00bcef50() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcef60 _thunk_00bcef60 size=5
extern "C" void __cdecl thunk_00bcef60() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcef70 _thunk_00bcef70 size=5
extern "C" void __cdecl thunk_00bcef70() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcef80 _thunk_00bcef80 size=5
extern "C" void __cdecl thunk_00bcef80() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcef90 _thunk_00bcef90 size=5
extern "C" void __cdecl thunk_00bcef90() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf020 _thunk_00bcf020 size=5
extern "C" void __cdecl thunk_00bcf020() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf030 _thunk_00bcf030 size=5
extern "C" void __cdecl thunk_00bcf030() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf040 _thunk_00bcf040 size=5
extern "C" void __cdecl thunk_00bcf040() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf050 _thunk_00bcf050 size=5
extern "C" void __cdecl thunk_00bcf050() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf060 _thunk_00bcf060 size=5
extern "C" void __cdecl thunk_00bcf060() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf070 _thunk_00bcf070 size=5
extern "C" void __cdecl thunk_00bcf070() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf080 _thunk_00bcf080 size=5
extern "C" void __cdecl thunk_00bcf080() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf090 _thunk_00bcf090 size=5
extern "C" void __cdecl thunk_00bcf090() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf100 _thunk_00bcf100 size=5
extern "C" void __cdecl thunk_00bcf100() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf110 _thunk_00bcf110 size=5
extern "C" void __cdecl thunk_00bcf110() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf120 _thunk_00bcf120 size=5
extern "C" void __cdecl thunk_00bcf120() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf130 _thunk_00bcf130 size=5
extern "C" void __cdecl thunk_00bcf130() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf180 _thunk_00bcf180 size=5
extern "C" void __cdecl thunk_00bcf180() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf1f0 _thunk_00bcf1f0 size=5
extern "C" void __cdecl thunk_00bcf1f0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf200 _thunk_00bcf200 size=5
extern "C" void __cdecl thunk_00bcf200() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf220 _thunk_00bcf220 size=5
extern "C" void __cdecl thunk_00bcf220() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf290 _thunk_00bcf290 size=5
extern "C" void __cdecl thunk_00bcf290() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf2a0 _thunk_00bcf2a0 size=5
extern "C" void __cdecl thunk_00bcf2a0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf2b0 _thunk_00bcf2b0 size=5
extern "C" void __cdecl thunk_00bcf2b0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf2c0 _thunk_00bcf2c0 size=5
extern "C" void __cdecl thunk_00bcf2c0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf2d0 _thunk_00bcf2d0 size=5
extern "C" void __cdecl thunk_00bcf2d0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf430 _thunk_00bcf430 size=5
extern "C" void __cdecl thunk_00bcf430() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf440 _thunk_00bcf440 size=5
extern "C" void __cdecl thunk_00bcf440() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf4c0 _thunk_00bcf4c0 size=5
extern "C" void __cdecl thunk_00bcf4c0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf4d0 _thunk_00bcf4d0 size=5
extern "C" void __cdecl thunk_00bcf4d0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf4e0 _thunk_00bcf4e0 size=5
extern "C" void __cdecl thunk_00bcf4e0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf530 _thunk_00bcf530 size=5
extern "C" void __cdecl thunk_00bcf530() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf540 _thunk_00bcf540 size=5
extern "C" void __cdecl thunk_00bcf540() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf550 _thunk_00bcf550 size=5
extern "C" void __cdecl thunk_00bcf550() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf560 _thunk_00bcf560 size=5
extern "C" void __cdecl thunk_00bcf560() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf570 _thunk_00bcf570 size=5
extern "C" void __cdecl thunk_00bcf570() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf5a0 _thunk_00bcf5a0 size=5
extern "C" void __cdecl thunk_00bcf5a0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf5b0 _thunk_00bcf5b0 size=5
extern "C" void __cdecl thunk_00bcf5b0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf5c0 _thunk_00bcf5c0 size=5
extern "C" void __cdecl thunk_00bcf5c0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf5d0 _thunk_00bcf5d0 size=5
extern "C" void __cdecl thunk_00bcf5d0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf5e0 _thunk_00bcf5e0 size=5
extern "C" void __cdecl thunk_00bcf5e0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf5f0 _thunk_00bcf5f0 size=5
extern "C" void __cdecl thunk_00bcf5f0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf600 _thunk_00bcf600 size=5
extern "C" void __cdecl thunk_00bcf600() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf610 _thunk_00bcf610 size=5
extern "C" void __cdecl thunk_00bcf610() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf670 _thunk_00bcf670 size=5
extern "C" void __cdecl thunk_00bcf670() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf690 _thunk_00bcf690 size=5
extern "C" void __cdecl thunk_00bcf690() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf6a0 _thunk_00bcf6a0 size=5
extern "C" void __cdecl thunk_00bcf6a0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcf6b0 _thunk_00bcf6b0 size=5
extern "C" void __cdecl thunk_00bcf6b0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bcfff0 _thunk_00bcfff0 size=5
extern "C" void __cdecl thunk_00bcfff0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd0310 _thunk_00bd0310 size=5
extern "C" void __cdecl thunk_00bd0310() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd0340 _thunk_00bd0340 size=5
extern "C" void __cdecl thunk_00bd0340() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd09d0 _thunk_00bd09d0 size=5
extern "C" void __cdecl thunk_00bd09d0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd0aba _thunk_00bd0aba size=5
extern "C" void __cdecl thunk_00bd0aba() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd0ae0 _thunk_00bd0ae0 size=5
extern "C" void __cdecl thunk_00bd0ae0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd1460 _thunk_00bd1460 size=5
extern "C" void __cdecl thunk_00bd1460() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd1470 _thunk_00bd1470 size=5
extern "C" void __cdecl thunk_00bd1470() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd1480 _thunk_00bd1480 size=5
extern "C" void __cdecl thunk_00bd1480() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd1490 _thunk_00bd1490 size=5
extern "C" void __cdecl thunk_00bd1490() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd14a0 _thunk_00bd14a0 size=5
extern "C" void __cdecl thunk_00bd14a0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd1580 _thunk_00bd1580 size=5
extern "C" void __cdecl thunk_00bd1580() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd1590 _thunk_00bd1590 size=5
extern "C" void __cdecl thunk_00bd1590() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd15a0 _thunk_00bd15a0 size=5
extern "C" void __cdecl thunk_00bd15a0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd1810 _thunk_00bd1810 size=5
extern "C" void __cdecl thunk_00bd1810() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd22d8 _thunk_00bd22d8 size=5
extern "C" void __cdecl thunk_00bd22d8() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd277a _thunk_00bd277a size=5
extern "C" void __cdecl thunk_00bd277a() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd2c40 _thunk_00bd2c40 size=5
extern "C" void __cdecl thunk_00bd2c40() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd2c50 _thunk_00bd2c50 size=5
extern "C" void __cdecl thunk_00bd2c50() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd2c60 _thunk_00bd2c60 size=5
extern "C" void __cdecl thunk_00bd2c60() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd2ce0 _thunk_00bd2ce0 size=5
extern "C" void __cdecl thunk_00bd2ce0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd2cf0 _thunk_00bd2cf0 size=5
extern "C" void __cdecl thunk_00bd2cf0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd2da0 _thunk_00bd2da0 size=5
extern "C" void __cdecl thunk_00bd2da0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd2db0 _thunk_00bd2db0 size=5
extern "C" void __cdecl thunk_00bd2db0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd2dc8 _thunk_00bd2dc8 size=5
extern "C" void __cdecl thunk_00bd2dc8() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd2de9 _thunk_00bd2de9 size=5
extern "C" void __cdecl thunk_00bd2de9() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd2e00 _thunk_00bd2e00 size=5
extern "C" void __cdecl thunk_00bd2e00() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd2e10 _thunk_00bd2e10 size=5
extern "C" void __cdecl thunk_00bd2e10() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd2e20 _thunk_00bd2e20 size=5
extern "C" void __cdecl thunk_00bd2e20() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd3070 _thunk_00bd3070 size=5
extern "C" void __cdecl thunk_00bd3070() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd32c0 _thunk_00bd32c0 size=5
extern "C" void __cdecl thunk_00bd32c0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd32d0 _thunk_00bd32d0 size=5
extern "C" void __cdecl thunk_00bd32d0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd32e8 _thunk_00bd32e8 size=5
extern "C" void __cdecl thunk_00bd32e8() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd3300 _thunk_00bd3300 size=5
extern "C" void __cdecl thunk_00bd3300() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd3330 _thunk_00bd3330 size=5
extern "C" void __cdecl thunk_00bd3330() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd3570 _thunk_00bd3570 size=5
extern "C" void __cdecl thunk_00bd3570() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd3a20 _thunk_00bd3a20 size=5
extern "C" void __cdecl thunk_00bd3a20() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd42b0 _thunk_00bd42b0 size=5
extern "C" void __cdecl thunk_00bd42b0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd4510 _thunk_00bd4510 size=5
extern "C" void __cdecl thunk_00bd4510() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd4530 _thunk_00bd4530 size=5
extern "C" void __cdecl thunk_00bd4530() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd4540 _thunk_00bd4540 size=5
extern "C" void __cdecl thunk_00bd4540() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd4550 _thunk_00bd4550 size=5
extern "C" void __cdecl thunk_00bd4550() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd4560 _thunk_00bd4560 size=5
extern "C" void __cdecl thunk_00bd4560() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd4570 _thunk_00bd4570 size=5
extern "C" void __cdecl thunk_00bd4570() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd51b0 _thunk_00bd51b0 size=5
extern "C" void __cdecl thunk_00bd51b0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd57b0 _thunk_00bd57b0 size=5
extern "C" void __cdecl thunk_00bd57b0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd57c0 _thunk_00bd57c0 size=5
extern "C" void __cdecl thunk_00bd57c0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd57d0 _thunk_00bd57d0 size=5
extern "C" void __cdecl thunk_00bd57d0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd5850 _thunk_00bd5850 size=5
extern "C" void __cdecl thunk_00bd5850() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd5860 _thunk_00bd5860 size=5
extern "C" void __cdecl thunk_00bd5860() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd5870 _thunk_00bd5870 size=5
extern "C" void __cdecl thunk_00bd5870() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd58b0 _thunk_00bd58b0 size=5
extern "C" void __cdecl thunk_00bd58b0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd58c0 _thunk_00bd58c0 size=5
extern "C" void __cdecl thunk_00bd58c0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd5a10 _thunk_00bd5a10 size=5
extern "C" void __cdecl thunk_00bd5a10() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd5ff0 _thunk_00bd5ff0 size=5
extern "C" void __cdecl thunk_00bd5ff0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6100 _thunk_00bd6100 size=5
extern "C" void __cdecl thunk_00bd6100() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6110 _thunk_00bd6110 size=5
extern "C" void __cdecl thunk_00bd6110() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6120 _thunk_00bd6120 size=5
extern "C" void __cdecl thunk_00bd6120() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd628a _thunk_00bd628a size=5
extern "C" void __cdecl thunk_00bd628a() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd64e0 _thunk_00bd64e0 size=5
extern "C" void __cdecl thunk_00bd64e0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6600 _thunk_00bd6600 size=5
extern "C" void __cdecl thunk_00bd6600() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6630 _thunk_00bd6630 size=5
extern "C" void __cdecl thunk_00bd6630() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6640 _thunk_00bd6640 size=5
extern "C" void __cdecl thunk_00bd6640() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6659 _thunk_00bd6659 size=5
extern "C" void __cdecl thunk_00bd6659() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6670 _thunk_00bd6670 size=5
extern "C" void __cdecl thunk_00bd6670() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6680 _thunk_00bd6680 size=5
extern "C" void __cdecl thunk_00bd6680() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6690 _thunk_00bd6690 size=5
extern "C" void __cdecl thunk_00bd6690() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd67d8 _thunk_00bd67d8 size=5
extern "C" void __cdecl thunk_00bd67d8() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd69c0 _thunk_00bd69c0 size=5
extern "C" void __cdecl thunk_00bd69c0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd69d0 _thunk_00bd69d0 size=5
extern "C" void __cdecl thunk_00bd69d0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6a70 _thunk_00bd6a70 size=5
extern "C" void __cdecl thunk_00bd6a70() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6a80 _thunk_00bd6a80 size=5
extern "C" void __cdecl thunk_00bd6a80() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6a90 _thunk_00bd6a90 size=5
extern "C" void __cdecl thunk_00bd6a90() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6ab0 _thunk_00bd6ab0 size=5
extern "C" void __cdecl thunk_00bd6ab0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6ac0 _thunk_00bd6ac0 size=5
extern "C" void __cdecl thunk_00bd6ac0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6ad0 _thunk_00bd6ad0 size=5
extern "C" void __cdecl thunk_00bd6ad0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6ae0 _thunk_00bd6ae0 size=5
extern "C" void __cdecl thunk_00bd6ae0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6af0 _thunk_00bd6af0 size=5
extern "C" void __cdecl thunk_00bd6af0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6b00 _thunk_00bd6b00 size=5
extern "C" void __cdecl thunk_00bd6b00() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6c20 _thunk_00bd6c20 size=5
extern "C" void __cdecl thunk_00bd6c20() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6c30 _thunk_00bd6c30 size=5
extern "C" void __cdecl thunk_00bd6c30() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6c40 _thunk_00bd6c40 size=5
extern "C" void __cdecl thunk_00bd6c40() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6c50 _thunk_00bd6c50 size=5
extern "C" void __cdecl thunk_00bd6c50() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6c60 _thunk_00bd6c60 size=5
extern "C" void __cdecl thunk_00bd6c60() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6c70 _thunk_00bd6c70 size=5
extern "C" void __cdecl thunk_00bd6c70() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6d80 _thunk_00bd6d80 size=5
extern "C" void __cdecl thunk_00bd6d80() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6d90 _thunk_00bd6d90 size=5
extern "C" void __cdecl thunk_00bd6d90() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6da0 _thunk_00bd6da0 size=5
extern "C" void __cdecl thunk_00bd6da0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6df0 _thunk_00bd6df0 size=5
extern "C" void __cdecl thunk_00bd6df0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6e00 _thunk_00bd6e00 size=5
extern "C" void __cdecl thunk_00bd6e00() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6e10 _thunk_00bd6e10 size=5
extern "C" void __cdecl thunk_00bd6e10() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6e20 _thunk_00bd6e20 size=5
extern "C" void __cdecl thunk_00bd6e20() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6e30 _thunk_00bd6e30 size=5
extern "C" void __cdecl thunk_00bd6e30() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6e40 _thunk_00bd6e40 size=5
extern "C" void __cdecl thunk_00bd6e40() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6e60 _thunk_00bd6e60 size=5
extern "C" void __cdecl thunk_00bd6e60() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6e70 _thunk_00bd6e70 size=5
extern "C" void __cdecl thunk_00bd6e70() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6e80 _thunk_00bd6e80 size=5
extern "C" void __cdecl thunk_00bd6e80() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6e90 _thunk_00bd6e90 size=5
extern "C" void __cdecl thunk_00bd6e90() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6ea0 _thunk_00bd6ea0 size=5
extern "C" void __cdecl thunk_00bd6ea0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6eb0 _thunk_00bd6eb0 size=5
extern "C" void __cdecl thunk_00bd6eb0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6ee0 _thunk_00bd6ee0 size=5
extern "C" void __cdecl thunk_00bd6ee0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6ef0 _thunk_00bd6ef0 size=5
extern "C" void __cdecl thunk_00bd6ef0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6f00 _thunk_00bd6f00 size=5
extern "C" void __cdecl thunk_00bd6f00() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6f10 _thunk_00bd6f10 size=5
extern "C" void __cdecl thunk_00bd6f10() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6f20 _thunk_00bd6f20 size=5
extern "C" void __cdecl thunk_00bd6f20() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd6f30 _thunk_00bd6f30 size=5
extern "C" void __cdecl thunk_00bd6f30() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7020 _thunk_00bd7020 size=5
extern "C" void __cdecl thunk_00bd7020() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7030 _thunk_00bd7030 size=5
extern "C" void __cdecl thunk_00bd7030() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7040 _thunk_00bd7040 size=5
extern "C" void __cdecl thunk_00bd7040() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7060 _thunk_00bd7060 size=5
extern "C" void __cdecl thunk_00bd7060() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd71e0 _thunk_00bd71e0 size=5
extern "C" void __cdecl thunk_00bd71e0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd73d8 _thunk_00bd73d8 size=5
extern "C" void __cdecl thunk_00bd73d8() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd73f0 _thunk_00bd73f0 size=5
extern "C" void __cdecl thunk_00bd73f0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7560 _thunk_00bd7560 size=5
extern "C" void __cdecl thunk_00bd7560() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7570 _thunk_00bd7570 size=5
extern "C" void __cdecl thunk_00bd7570() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7580 _thunk_00bd7580 size=5
extern "C" void __cdecl thunk_00bd7580() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd76f0 _thunk_00bd76f0 size=5
extern "C" void __cdecl thunk_00bd76f0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd77a0 _thunk_00bd77a0 size=5
extern "C" void __cdecl thunk_00bd77a0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd77b0 _thunk_00bd77b0 size=5
extern "C" void __cdecl thunk_00bd77b0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7800 _thunk_00bd7800 size=5
extern "C" void __cdecl thunk_00bd7800() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7a10 _thunk_00bd7a10 size=5
extern "C" void __cdecl thunk_00bd7a10() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7a20 _thunk_00bd7a20 size=5
extern "C" void __cdecl thunk_00bd7a20() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7a30 _thunk_00bd7a30 size=5
extern "C" void __cdecl thunk_00bd7a30() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7a40 _thunk_00bd7a40 size=5
extern "C" void __cdecl thunk_00bd7a40() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7a50 _thunk_00bd7a50 size=5
extern "C" void __cdecl thunk_00bd7a50() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7a60 _thunk_00bd7a60 size=5
extern "C" void __cdecl thunk_00bd7a60() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7a70 _thunk_00bd7a70 size=5
extern "C" void __cdecl thunk_00bd7a70() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7ad8 _thunk_00bd7ad8 size=5
extern "C" void __cdecl thunk_00bd7ad8() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7b10 _thunk_00bd7b10 size=5
extern "C" void __cdecl thunk_00bd7b10() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7b20 _thunk_00bd7b20 size=5
extern "C" void __cdecl thunk_00bd7b20() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7b30 _thunk_00bd7b30 size=5
extern "C" void __cdecl thunk_00bd7b30() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7b48 _thunk_00bd7b48 size=5
extern "C" void __cdecl thunk_00bd7b48() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7c28 _thunk_00bd7c28 size=5
extern "C" void __cdecl thunk_00bd7c28() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7c80 _thunk_00bd7c80 size=5
extern "C" void __cdecl thunk_00bd7c80() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7da0 _thunk_00bd7da0 size=5
extern "C" void __cdecl thunk_00bd7da0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7db0 _thunk_00bd7db0 size=5
extern "C" void __cdecl thunk_00bd7db0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7e60 _thunk_00bd7e60 size=5
extern "C" void __cdecl thunk_00bd7e60() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7e78 _thunk_00bd7e78 size=5
extern "C" void __cdecl thunk_00bd7e78() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7ef0 _thunk_00bd7ef0 size=5
extern "C" void __cdecl thunk_00bd7ef0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7f00 _thunk_00bd7f00 size=5
extern "C" void __cdecl thunk_00bd7f00() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7f20 _thunk_00bd7f20 size=5
extern "C" void __cdecl thunk_00bd7f20() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7f30 _thunk_00bd7f30 size=5
extern "C" void __cdecl thunk_00bd7f30() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7f40 _thunk_00bd7f40 size=5
extern "C" void __cdecl thunk_00bd7f40() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd7fe0 _thunk_00bd7fe0 size=5
extern "C" void __cdecl thunk_00bd7fe0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8000 _thunk_00bd8000 size=5
extern "C" void __cdecl thunk_00bd8000() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd80e0 _thunk_00bd80e0 size=5
extern "C" void __cdecl thunk_00bd80e0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd80f0 _thunk_00bd80f0 size=5
extern "C" void __cdecl thunk_00bd80f0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8100 _thunk_00bd8100 size=5
extern "C" void __cdecl thunk_00bd8100() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd81d0 _thunk_00bd81d0 size=5
extern "C" void __cdecl thunk_00bd81d0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8238 _thunk_00bd8238 size=5
extern "C" void __cdecl thunk_00bd8238() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8300 _thunk_00bd8300 size=5
extern "C" void __cdecl thunk_00bd8300() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8350 _thunk_00bd8350 size=5
extern "C" void __cdecl thunk_00bd8350() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd83d0 _thunk_00bd83d0 size=5
extern "C" void __cdecl thunk_00bd83d0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd83e0 _thunk_00bd83e0 size=5
extern "C" void __cdecl thunk_00bd83e0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd83f0 _thunk_00bd83f0 size=5
extern "C" void __cdecl thunk_00bd83f0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8410 _thunk_00bd8410 size=5
extern "C" void __cdecl thunk_00bd8410() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8420 _thunk_00bd8420 size=5
extern "C" void __cdecl thunk_00bd8420() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8430 _thunk_00bd8430 size=5
extern "C" void __cdecl thunk_00bd8430() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd85b0 _thunk_00bd85b0 size=5
extern "C" void __cdecl thunk_00bd85b0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8600 _thunk_00bd8600 size=5
extern "C" void __cdecl thunk_00bd8600() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8610 _thunk_00bd8610 size=5
extern "C" void __cdecl thunk_00bd8610() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8620 _thunk_00bd8620 size=5
extern "C" void __cdecl thunk_00bd8620() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8640 _thunk_00bd8640 size=5
extern "C" void __cdecl thunk_00bd8640() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8680 _thunk_00bd8680 size=5
extern "C" void __cdecl thunk_00bd8680() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8690 _thunk_00bd8690 size=5
extern "C" void __cdecl thunk_00bd8690() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd86a0 _thunk_00bd86a0 size=5
extern "C" void __cdecl thunk_00bd86a0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8820 _thunk_00bd8820 size=5
extern "C" void __cdecl thunk_00bd8820() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8870 _thunk_00bd8870 size=5
extern "C" void __cdecl thunk_00bd8870() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8880 _thunk_00bd8880 size=5
extern "C" void __cdecl thunk_00bd8880() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8920 _thunk_00bd8920 size=5
extern "C" void __cdecl thunk_00bd8920() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd8990 _thunk_00bd8990 size=5
extern "C" void __cdecl thunk_00bd8990() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd90a0 _thunk_00bd90a0 size=5
extern "C" void __cdecl thunk_00bd90a0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd9170 _thunk_00bd9170 size=5
extern "C" void __cdecl thunk_00bd9170() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd9180 _thunk_00bd9180 size=5
extern "C" void __cdecl thunk_00bd9180() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd9190 _thunk_00bd9190 size=5
extern "C" void __cdecl thunk_00bd9190() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd91a0 _thunk_00bd91a0 size=5
extern "C" void __cdecl thunk_00bd91a0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd91b0 _thunk_00bd91b0 size=5
extern "C" void __cdecl thunk_00bd91b0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd91c0 _thunk_00bd91c0 size=5
extern "C" void __cdecl thunk_00bd91c0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd92d0 _thunk_00bd92d0 size=5
extern "C" void __cdecl thunk_00bd92d0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd92e0 _thunk_00bd92e0 size=5
extern "C" void __cdecl thunk_00bd92e0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd92f0 _thunk_00bd92f0 size=5
extern "C" void __cdecl thunk_00bd92f0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd9300 _thunk_00bd9300 size=5
extern "C" void __cdecl thunk_00bd9300() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd9330 _thunk_00bd9330 size=5
extern "C" void __cdecl thunk_00bd9330() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd9340 _thunk_00bd9340 size=5
extern "C" void __cdecl thunk_00bd9340() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd93c0 _thunk_00bd93c0 size=5
extern "C" void __cdecl thunk_00bd93c0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd93d0 _thunk_00bd93d0 size=5
extern "C" void __cdecl thunk_00bd93d0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd93e0 _thunk_00bd93e0 size=5
extern "C" void __cdecl thunk_00bd93e0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd9430 _thunk_00bd9430 size=5
extern "C" void __cdecl thunk_00bd9430() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd9470 _thunk_00bd9470 size=5
extern "C" void __cdecl thunk_00bd9470() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd94f0 _thunk_00bd94f0 size=5
extern "C" void __cdecl thunk_00bd94f0() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd9500 _thunk_00bd9500 size=5
extern "C" void __cdecl thunk_00bd9500() { FUN_00404770(); }

// FUNCTION: SpinTires.exe 0x00bd95f0 _thunk_00bd95f0 size=5
extern "C" void __cdecl thunk_00bd95f0() { FUN_00404770(); }
extern "C" void __cdecl FUN_00413300();

// FUNCTION: SpinTires.exe 0x00bd4b60 _thunk_00bd4b60 size=5
extern "C" void __cdecl thunk_00bd4b60() { FUN_00413300(); }

// FUNCTION: SpinTires.exe 0x00bd78d0 _thunk_00bd78d0 size=5
extern "C" void __cdecl thunk_00bd78d0() { FUN_00413300(); }

// FUNCTION: SpinTires.exe 0x00bd7940 _thunk_00bd7940 size=5
extern "C" void __cdecl thunk_00bd7940() { FUN_00413300(); }

// FUNCTION: SpinTires.exe 0x00bda2d0 _thunk_00bda2d0 size=5
extern "C" void __cdecl thunk_00bda2d0() { FUN_00413300(); }
extern "C" void __cdecl FUN_00413330();

// FUNCTION: SpinTires.exe 0x00bd4da0 _thunk_00bd4da0 size=5
extern "C" void __cdecl thunk_00bd4da0() { FUN_00413330(); }
extern "C" void __cdecl FUN_00413360();

// FUNCTION: SpinTires.exe 0x00bd4b50 _thunk_00bd4b50 size=5
extern "C" void __cdecl thunk_00bd4b50() { FUN_00413360(); }

// FUNCTION: SpinTires.exe 0x00bd6910 _thunk_00bd6910 size=5
extern "C" void __cdecl thunk_00bd6910() { FUN_00413360(); }

// FUNCTION: SpinTires.exe 0x00bd6960 _thunk_00bd6960 size=5
extern "C" void __cdecl thunk_00bd6960() { FUN_00413360(); }

// FUNCTION: SpinTires.exe 0x00bda240 _thunk_00bda240 size=5
extern "C" void __cdecl thunk_00bda240() { FUN_00413360(); }
extern "C" void __cdecl FUN_00413370();

// FUNCTION: SpinTires.exe 0x00bd4b40 _thunk_00bd4b40 size=5
extern "C" void __cdecl thunk_00bd4b40() { FUN_00413370(); }

// FUNCTION: SpinTires.exe 0x00bd4d50 _thunk_00bd4d50 size=5
extern "C" void __cdecl thunk_00bd4d50() { FUN_00413370(); }

// FUNCTION: SpinTires.exe 0x00bd4f70 _thunk_00bd4f70 size=5
extern "C" void __cdecl thunk_00bd4f70() { FUN_00413370(); }

// FUNCTION: SpinTires.exe 0x00bda1c0 _thunk_00bda1c0 size=5
extern "C" void __cdecl thunk_00bda1c0() { FUN_00413370(); }
extern "C" void __cdecl FUN_004133b0();

// FUNCTION: SpinTires.exe 0x00bd4d20 _thunk_00bd4d20 size=5
extern "C" void __cdecl thunk_00bd4d20() { FUN_004133b0(); }
extern "C" void __cdecl FUN_004133d0();

// FUNCTION: SpinTires.exe 0x00bd4d10 _thunk_00bd4d10 size=5
extern "C" void __cdecl thunk_00bd4d10() { FUN_004133d0(); }
extern "C" void __cdecl FUN_004133e0();

// FUNCTION: SpinTires.exe 0x00bd4d00 _thunk_00bd4d00 size=5
extern "C" void __cdecl thunk_00bd4d00() { FUN_004133e0(); }
extern "C" void __cdecl FUN_004133f0();

// FUNCTION: SpinTires.exe 0x00bd4cf0 _thunk_00bd4cf0 size=5
extern "C" void __cdecl thunk_00bd4cf0() { FUN_004133f0(); }
extern "C" void __cdecl FUN_00413400();

// FUNCTION: SpinTires.exe 0x00bcf700 _thunk_00bcf700 size=5
extern "C" void __cdecl thunk_00bcf700() { FUN_00413400(); }

// FUNCTION: SpinTires.exe 0x00bd4ce0 _thunk_00bd4ce0 size=5
extern "C" void __cdecl thunk_00bd4ce0() { FUN_00413400(); }

// FUNCTION: SpinTires.exe 0x00bda150 _thunk_00bda150 size=5
extern "C" void __cdecl thunk_00bda150() { FUN_00413400(); }
extern "C" void __cdecl FUN_00413410();

// FUNCTION: SpinTires.exe 0x00bcf6f0 _thunk_00bcf6f0 size=5
extern "C" void __cdecl thunk_00bcf6f0() { FUN_00413410(); }

// FUNCTION: SpinTires.exe 0x00bd4cd0 _thunk_00bd4cd0 size=5
extern "C" void __cdecl thunk_00bd4cd0() { FUN_00413410(); }

// FUNCTION: SpinTires.exe 0x00bda140 _thunk_00bda140 size=5
extern "C" void __cdecl thunk_00bda140() { FUN_00413410(); }
extern "C" void __cdecl FUN_00413420();

// FUNCTION: SpinTires.exe 0x00bcf6e0 _thunk_00bcf6e0 size=5
extern "C" void __cdecl thunk_00bcf6e0() { FUN_00413420(); }

// FUNCTION: SpinTires.exe 0x00bd4cc0 _thunk_00bd4cc0 size=5
extern "C" void __cdecl thunk_00bd4cc0() { FUN_00413420(); }

// FUNCTION: SpinTires.exe 0x00bda130 _thunk_00bda130 size=5
extern "C" void __cdecl thunk_00bda130() { FUN_00413420(); }
extern "C" void __cdecl FUN_00413430();

// FUNCTION: SpinTires.exe 0x00bd4ca0 _thunk_00bd4ca0 size=5
extern "C" void __cdecl thunk_00bd4ca0() { FUN_00413430(); }

// FUNCTION: SpinTires.exe 0x00bd4cb0 _thunk_00bd4cb0 size=5
extern "C" void __cdecl thunk_00bd4cb0() { FUN_00413430(); }

// FUNCTION: SpinTires.exe 0x00bda1b0 _thunk_00bda1b0 size=5
extern "C" void __cdecl thunk_00bda1b0() { FUN_00413430(); }
extern "C" void __cdecl FUN_00413440();

// FUNCTION: SpinTires.exe 0x00bd4c90 _thunk_00bd4c90 size=5
extern "C" void __cdecl thunk_00bd4c90() { FUN_00413440(); }
extern "C" void __cdecl FUN_00433080();

// FUNCTION: SpinTires.exe 0x00bd44b0 _thunk_00bd44b0 size=5
extern "C" void __cdecl thunk_00bd44b0() { FUN_00433080(); }
extern "C" void __cdecl FUN_00433090();

// FUNCTION: SpinTires.exe 0x00bd44a0 _thunk_00bd44a0 size=5
extern "C" void __cdecl thunk_00bd44a0() { FUN_00433090(); }
extern "C" void __cdecl FUN_004330a0();

// FUNCTION: SpinTires.exe 0x00bd4490 _thunk_00bd4490 size=5
extern "C" void __cdecl thunk_00bd4490() { FUN_004330a0(); }
extern "C" void __cdecl FUN_004330c0();

// FUNCTION: SpinTires.exe 0x00bd4400 _thunk_00bd4400 size=5
extern "C" void __cdecl thunk_00bd4400() { FUN_004330c0(); }

// FUNCTION: SpinTires.exe 0x00bd67b0 _thunk_00bd67b0 size=5
extern "C" void __cdecl thunk_00bd67b0() { FUN_004330c0(); }

// FUNCTION: SpinTires.exe 0x00bd67c0 _thunk_00bd67c0 size=5
extern "C" void __cdecl thunk_00bd67c0() { FUN_004330c0(); }

// FUNCTION: SpinTires.exe 0x00bda230 _thunk_00bda230 size=5
extern "C" void __cdecl thunk_00bda230() { FUN_004330c0(); }
extern "C" void __cdecl FUN_0044b990();

// FUNCTION: SpinTires.exe 0x00bd3e80 _thunk_00bd3e80 size=5
extern "C" void __cdecl thunk_00bd3e80() { FUN_0044b990(); }
extern "C" void __cdecl FUN_0044d300();

// FUNCTION: SpinTires.exe 0x00bc28ab _thunk_00bc28ab size=5
extern "C" void __cdecl thunk_00bc28ab() { FUN_0044d300(); }

// FUNCTION: SpinTires.exe 0x00bc2925 _thunk_00bc2925 size=5
extern "C" void __cdecl thunk_00bc2925() { FUN_0044d300(); }

// FUNCTION: SpinTires.exe 0x00bc7153 _thunk_00bc7153 size=5
extern "C" void __cdecl thunk_00bc7153() { FUN_0044d300(); }

// FUNCTION: SpinTires.exe 0x00bc8051 _thunk_00bc8051 size=5
extern "C" void __cdecl thunk_00bc8051() { FUN_0044d300(); }

// FUNCTION: SpinTires.exe 0x00bcd73b _thunk_00bcd73b size=5
extern "C" void __cdecl thunk_00bcd73b() { FUN_0044d300(); }
extern "C" void __cdecl FUN_00469560();

// FUNCTION: SpinTires.exe 0x00bd38b0 _thunk_00bd38b0 size=5
extern "C" void __cdecl thunk_00bd38b0() { FUN_00469560(); }
extern "C" void __cdecl FUN_00469570();

// FUNCTION: SpinTires.exe 0x00bd6430 _thunk_00bd6430 size=5
extern "C" void __cdecl thunk_00bd6430() { FUN_00469570(); }

// FUNCTION: SpinTires.exe 0x00bd6470 _thunk_00bd6470 size=5
extern "C" void __cdecl thunk_00bd6470() { FUN_00469570(); }

// FUNCTION: SpinTires.exe 0x00bd6490 _thunk_00bd6490 size=5
extern "C" void __cdecl thunk_00bd6490() { FUN_00469570(); }

// FUNCTION: SpinTires.exe 0x00bda220 _thunk_00bda220 size=5
extern "C" void __cdecl thunk_00bda220() { FUN_00469570(); }
extern "C" void __cdecl FUN_004695b0();

// FUNCTION: SpinTires.exe 0x00bd3820 _thunk_00bd3820 size=5
extern "C" void __cdecl thunk_00bd3820() { FUN_004695b0(); }

// FUNCTION: SpinTires.exe 0x00bd6440 _thunk_00bd6440 size=5
extern "C" void __cdecl thunk_00bd6440() { FUN_004695b0(); }

// FUNCTION: SpinTires.exe 0x00bd6480 _thunk_00bd6480 size=5
extern "C" void __cdecl thunk_00bd6480() { FUN_004695b0(); }

// FUNCTION: SpinTires.exe 0x00bda210 _thunk_00bda210 size=5
extern "C" void __cdecl thunk_00bda210() { FUN_004695b0(); }
extern "C" void __cdecl FUN_00474640();

// FUNCTION: SpinTires.exe 0x00bd35e0 _thunk_00bd35e0 size=5
extern "C" void __cdecl thunk_00bd35e0() { FUN_00474640(); }

// FUNCTION: SpinTires.exe 0x00bd35f0 _thunk_00bd35f0 size=5
extern "C" void __cdecl thunk_00bd35f0() { FUN_00474640(); }

// FUNCTION: SpinTires.exe 0x00bda1a0 _thunk_00bda1a0 size=5
extern "C" void __cdecl thunk_00bda1a0() { FUN_00474640(); }
extern "C" void __cdecl FUN_00481190();

// FUNCTION: SpinTires.exe 0x00bd3260 _thunk_00bd3260 size=5
extern "C" void __cdecl thunk_00bd3260() { FUN_00481190(); }
extern "C" void __cdecl FUN_0048ba10();

// FUNCTION: SpinTires.exe 0x00bcf1c0 _thunk_00bcf1c0 size=5
extern "C" void __cdecl thunk_00bcf1c0() { FUN_0048ba10(); }

// FUNCTION: SpinTires.exe 0x00bd3030 _thunk_00bd3030 size=5
extern "C" void __cdecl thunk_00bd3030() { FUN_0048ba10(); }

// FUNCTION: SpinTires.exe 0x00bda0e0 _thunk_00bda0e0 size=5
extern "C" void __cdecl thunk_00bda0e0() { FUN_0048ba10(); }
extern "C" void __cdecl FUN_0048ba30();

// FUNCTION: SpinTires.exe 0x00bcf190 _thunk_00bcf190 size=5
extern "C" void __cdecl thunk_00bcf190() { FUN_0048ba30(); }

// FUNCTION: SpinTires.exe 0x00bd3000 _thunk_00bd3000 size=5
extern "C" void __cdecl thunk_00bd3000() { FUN_0048ba30(); }

// FUNCTION: SpinTires.exe 0x00bda0d0 _thunk_00bda0d0 size=5
extern "C" void __cdecl thunk_00bda0d0() { FUN_0048ba30(); }
extern "C" void __cdecl FUN_0049be70();

// FUNCTION: SpinTires.exe 0x00bcefa0 _thunk_00bcefa0 size=5
extern "C" void __cdecl thunk_00bcefa0() { FUN_0049be70(); }

// FUNCTION: SpinTires.exe 0x00bd2cd0 _thunk_00bd2cd0 size=5
extern "C" void __cdecl thunk_00bd2cd0() { FUN_0049be70(); }

// FUNCTION: SpinTires.exe 0x00bda0c0 _thunk_00bda0c0 size=5
extern "C" void __cdecl thunk_00bda0c0() { FUN_0049be70(); }
extern "C" void __cdecl FUN_004a7bb0();

// FUNCTION: SpinTires.exe 0x00bd2970 _thunk_00bd2970 size=5
extern "C" void __cdecl thunk_00bd2970() { FUN_004a7bb0(); }
extern "C" void __cdecl FUN_004a7bc0();

// FUNCTION: SpinTires.exe 0x00bd2960 _thunk_00bd2960 size=5
extern "C" void __cdecl thunk_00bd2960() { FUN_004a7bc0(); }
extern "C" void __cdecl FUN_004a7bd0();

// FUNCTION: SpinTires.exe 0x00bd2950 _thunk_00bd2950 size=5
extern "C" void __cdecl thunk_00bd2950() { FUN_004a7bd0(); }
extern "C" void __cdecl FUN_004a7c50();

// FUNCTION: SpinTires.exe 0x00bd2900 _thunk_00bd2900 size=5
extern "C" void __cdecl thunk_00bd2900() { FUN_004a7c50(); }

// FUNCTION: SpinTires.exe 0x00bd8110 _thunk_00bd8110 size=5
extern "C" void __cdecl thunk_00bd8110() { FUN_004a7c50(); }

// FUNCTION: SpinTires.exe 0x00bda320 _thunk_00bda320 size=5
extern "C" void __cdecl thunk_00bda320() { FUN_004a7c50(); }
extern "C" void __cdecl FUN_00501520();

// FUNCTION: SpinTires.exe 0x00bd1160 _thunk_00bd1160 size=5
extern "C" void __cdecl thunk_00bd1160() { FUN_00501520(); }
extern "C" void __cdecl FUN_00506820();

// FUNCTION: SpinTires.exe 0x00bd1090 _thunk_00bd1090 size=5
extern "C" void __cdecl thunk_00bd1090() { FUN_00506820(); }
extern "C" void __cdecl FUN_00506840();

// FUNCTION: SpinTires.exe 0x00bd1080 _thunk_00bd1080 size=5
extern "C" void __cdecl thunk_00bd1080() { FUN_00506840(); }
extern "C" void __cdecl FUN_00518560();

// FUNCTION: SpinTires.exe 0x00bd0bd0 _thunk_00bd0bd0 size=5
extern "C" void __cdecl thunk_00bd0bd0() { FUN_00518560(); }
extern "C" void __cdecl FUN_00518570();

// FUNCTION: SpinTires.exe 0x00bd0bc0 _thunk_00bd0bc0 size=5
extern "C" void __cdecl thunk_00bd0bc0() { FUN_00518570(); }
extern "C" void __cdecl FUN_0051f5e0();

// FUNCTION: SpinTires.exe 0x00bd0aa0 _thunk_00bd0aa0 size=5
extern "C" void __cdecl thunk_00bd0aa0() { FUN_0051f5e0(); }
extern "C" void __cdecl FUN_00536010();

// FUNCTION: SpinTires.exe 0x00bd04c0 _thunk_00bd04c0 size=5
extern "C" void __cdecl thunk_00bd04c0() { FUN_00536010(); }
extern "C" void __cdecl FUN_00548ba0();

// FUNCTION: SpinTires.exe 0x00bcffc0 _thunk_00bcffc0 size=5
extern "C" void __cdecl thunk_00bcffc0() { FUN_00548ba0(); }
extern "C" void __cdecl FUN_00548bb0();

// FUNCTION: SpinTires.exe 0x00bcffb0 _thunk_00bcffb0 size=5
extern "C" void __cdecl thunk_00bcffb0() { FUN_00548bb0(); }

// ---------------------------------------------------------------------------
// Import thunks (6 B `jmp *[IAT]`).
// ---------------------------------------------------------------------------
extern "C" __declspec(dllimport) void setjmp3();
extern "C" __declspec(dllimport) void _CIfmod();
extern "C" __declspec(dllimport) void _CItan();
extern "C" __declspec(dllimport) void _CIatan();
extern "C" __declspec(dllimport) void _CIatan2();
extern "C" __declspec(dllimport) void _CIexp();
extern "C" __declspec(dllimport) void _CIlog10();
extern "C" __declspec(dllimport) void _CIlog();
extern "C" __declspec(dllimport) void _CItanh();
extern "C" __declspec(dllimport) void _CIcosh();
extern "C" __declspec(dllimport) void _CIsinh();
// The compiler reserves C++-linkage declarations for _CxxThrowException and
// __RTDynamicCast, so the IAT thunks use dllimport aliases pinned by RELOC.
extern "C" __declspec(dllimport) void _CxxThrowException_thunk();
extern "C" __declspec(dllimport) void _RTDynamicCast_thunk();

// FUNCTION: SpinTires.exe 0x00bc21ea _FUN_00bc21ea size=6
// RELOC: 0x2 DIR32 __imp___CxxThrowException
extern "C" void __cdecl FUN_00bc21ea() { _CxxThrowException_thunk(); }

// FUNCTION: SpinTires.exe 0x00bc21f6 _FUN_00bc21f6 size=6
// RELOC: 0x2 DIR32 __imp____RTDynamicCast
extern "C" void __cdecl FUN_00bc21f6() { _RTDynamicCast_thunk(); }

// FUNCTION: SpinTires.exe 0x00bc21cc _FUN_00bc21cc size=6
extern "C" void __cdecl FUN_00bc21cc() { setjmp3(); }

// FUNCTION: SpinTires.exe 0x00bc21d8 _FUN_00bc21d8 size=6
extern "C" void __cdecl FUN_00bc21d8() { _CIfmod(); }

// FUNCTION: SpinTires.exe 0x00bc21de _FUN_00bc21de size=6
extern "C" void __cdecl FUN_00bc21de() { _CItan(); }

// FUNCTION: SpinTires.exe 0x00bc21e4 _FUN_00bc21e4 size=6
extern "C" void __cdecl FUN_00bc21e4() { _CIatan(); }

// FUNCTION: SpinTires.exe 0x00bc21f0 _FUN_00bc21f0 size=6
extern "C" void __cdecl FUN_00bc21f0() { _CIatan2(); }

// FUNCTION: SpinTires.exe 0x00bc2348 _FUN_00bc2348 size=6
extern "C" void __cdecl FUN_00bc2348() { _CIexp(); }

// FUNCTION: SpinTires.exe 0x00bc234e _FUN_00bc234e size=6
extern "C" void __cdecl FUN_00bc234e() { _CIlog10(); }

// FUNCTION: SpinTires.exe 0x00bc2354 _FUN_00bc2354 size=6
extern "C" void __cdecl FUN_00bc2354() { _CIlog(); }

// FUNCTION: SpinTires.exe 0x00bc235a _FUN_00bc235a size=6
extern "C" void __cdecl FUN_00bc235a() { _CItanh(); }

// FUNCTION: SpinTires.exe 0x00bc2360 _FUN_00bc2360 size=6
extern "C" void __cdecl FUN_00bc2360() { _CIcosh(); }

// FUNCTION: SpinTires.exe 0x00bc2366 _FUN_00bc2366 size=6
extern "C" void __cdecl FUN_00bc2366() { _CIsinh(); }

// ---------------------------------------------------------------------------
// Blocked families (evidence only; not annotated above).
//
// LTCG custom-register tail thunks (the bulk of this range):
//   `mov $imm,%eax; jmp <target>`              eax is an argument register
//   `lea -N(%ebp),%ecx; jmp *[vtable]`         ebp is an argument register
//   `mov N(%ebp),%eax; add $k,%eax; push %eax; call f; ret`
//   `mov $g,%ecx; call *[IAT]; ...` variants with an edi `this`
// In single-TU cl.exe /c mode no standard C++ ABI places an argument in
// eax/ebp/esi/edi, so these cannot be expressed (PROJECT.md §5.5).
//
// 0x00bda3c0 family (41 x 39B, 92.5%):
//   flds A; fstps B; flds C; fstps D; fldz; fmull E; fstps F; ret
// The target materializes the zero multiplicand with `fldz` (extended
// precision), while cl 15.00.30729.01 at /O2 always rematerializes it as
// `fld dword ptr [0.0]` first. No source spelling tried (float/double/int
// zero, long double, compound assignment, /Od, /O1, /Ox, /fp variants)
// reproduces `fldz`; /Od does emit `fldz` but also forces a frame pointer the
// target lacks. Likely an older compiler build of this static library.
//
// 0x00bda5a0 family (29 x 95B, 0%): static-initializer with an SEH frame:
//   fs:0 chain; `mov $1,%ecx; call FUN_00404710` (LTCG-outlined array-new
//   helper for 4-byte elements: overflow check then operator_new); a `new`
//   cleanup funclet; vtable store; atexit registration.
// The EH handler stubs (e.g. 0x00bd9d2a `mov $FuncInfo,%eax; jmp
// __CxxFrameHandler3`, cleanup 0x00413320) are compiler-generated. A
// single-TU `new` inlines the allocation instead of calling the outlined
// helper, so the frame cannot be reproduced.
//
// Second-pass coverage audit (all remaining unclaimed 0x00bc0000..0x00bdffff
// VAs in functions.tsv, 7,792 functions / 92,498 B):
//   * HARD FRONTIER — 2,335 x 10B `movl $FuncInfo,%eax; jmp 0x00bc21d2`
//     (23,350 B; the single most numerous repeated family in the range).
//     0x00bc21d2 is `jmp *[__imp___CxxFrameHandler3]` (MSVCR90.dll). Every
//     imm32 is unique (2,336 distinct values in the raw PE, incl. one VA not
//     indexed in functions.tsv) and points at a compiler-generated _s_FuncInfo
//     whose first dword is the MSVC 9 EH magic 0x19930522, e.g. 0x00c6ec28
//     (22 05 93 19 | 01 00 00 00 | 20 ec c6 00). These are the FS:[0]
//     exception-handler thunks emitted by link.exe from /EHsc .xdata$x
//     metadata: EAX carries FuncInfo* as an internal EH protocol register,
//     not as a C++ parameter, and EBP is never established (no prologue).
//     Proof by exhaustive legal-declaration probe (cl 15.00.30729.01,
//     /O2 /Oi /Gy /GR /EHsc /MD /fp:precise, also /O1 /Od /Oy- /EHa /GS-):
//       - __cdecl / __stdcall / __thiscall / virtual / static member tail
//         call with constant: `pushl $imm; call|jmp <target>` (stack arg);
//       - __fastcall tail call (direct, IAT, static member, fn ptr):
//         `movl $imm,%ecx; jmp|jmpl *[IAT]` (10B, but ECX, never EAX);
//       - EAX as return value (`movl $imm,%eax`) is always followed by
//         `ret`, never `jmp`: a dead EAX across a tail call is removed by
//         /O2, and /Od emits call+ret.
//     Zero `b8 imm32 e9|ff25` sequences across all five legal flag sets.
//     __CxxFrameHandler3 is an imported DLL symbol, so /GL + /LTCG cannot
//     rewrite its ABI either; single-TU cl /c emits only .xdata$x metadata
//     for /EHsc and no such handler thunk in the .obj. Only __asm/naked
//     (banned by PROJECT.md §7) could emit `mov eax,imm; jmp`. Verdict:
//     impossible as pure clean C++; claim nothing.
//   * 66 x `movl $vtable|imm,%eax; jmp <dtor>` EH/cleanup handler stubs:
//     same EAX-input EH protocol, likewise unclaimable.
//   * ~1,620 + 1,508 + 562 x `lea -N(%ebp),%ecx|eax; jmp *[IAT]|<target>`
//     and `mov 0x4(%ebp),%eax; add $k,%eax; jmp <target>`: ebp is the
//     LTCG stack-passed `this`; first differing instruction is the very
//     first `lea`/`mov` reading %ebp with no frame prologue.
//   * ~342 + 180 + 73 x `mov|lea ...(%ebp),%eax; push %eax; call <fn>;
//     [pop %ecx;] ret`: caller-clean LTCG wrapper with stack-passed `this`.
//   * 41 x `mov -N(%ebp),%eax; and $1,%eax; je ...; and $-2,-N(%ebp);
//     mov 0x4(%ebp),%ecx; jmp *[IAT]` (tagged-pointer release thunks).
//   * ~20 x 54/55/61/62/77/82/88B `0x00bc1ba0` family: standard `push ebp;
//     mov ebp,esp; and esp,-8` frame, but `mov $1,%esi` passes an index in
//     esi to 0x00a35fe0 (`mov %esi,%eax` at callee entry) - LTCG callee ABI.
//   * 33 large standard-frame functions (0x00bc0830, 0x00bc1050,
//     0x00bc1660, 0x00bc16b0, 0x00bc17d0, 0x00bc1890, 0x00bc19f0,
//     0x00bc1a70, 0x00bc1af0, 0x00bc1b40, 0x00bc1d80, 0x00bc1e40,
//     0x00bc1e80, ...): all call LTCG-outlined helpers with esi/eax/ecx
//     input registers (e.g. `mov $1,%esi; call 0x00a35f60`).
//   * 20 x 39B `0x00bdb250` family (`push %ecx; lea (%esp),%eax;
//     push %edi; ...`) and 11 x 53B `0x00bdc960` family (`push %ecx;
//     push %edi; mov $...,0x4(%esp); call 0x00a759f0`): ecx/edi inputs.
//   * CRT helpers with non-standard register ABIs: 0x00bc21a0
//     (__alloca_probe_16), 0x00bc21b6 (__alloca_probe_8), 0x00bc2200
//     (__allrem), 0x00bc22c0 (__aullshr), 0x00bc22e0 (__aulldiv).
//   * 0x00bc1740 (7B in functions.tsv): mid-function split; the real
//     body starts `cmpl $0,0xc286dc; push %ebx; ... mov %eax,%esi` (135B,
//     eax input), not a standalone leaf.
//
// 0x00bc0d40 (28B) / 0x00bcef20 (16B): LTCG custom-register forms
// (ecx/eax inputs) and a tail thunk followed by int3 padding.
// ---------------------------------------------------------------------------
