// Wave 50 twin bed B (SpinTires.exe, VA band 0x00700000..0x009fffff).
// Every RELOC offset is pinned from the target instruction stream.
//
// Claimed (2 / 69 B), both 100.000% MATCH:
//   0x008d8110 (37 B): byte-identical twin of the 100%-MATCH templates
//     0x007659a0 / 0x00785e70 (`?TlsCall8_*@@YAXPAXH@Z`, w46_twin1.cpp):
//     TLS context, vtable slot 2, scaled count `(n + n) * 2`.
//   0x00966f50 (32 B): TLS context tail-forwarder into FUN_00595040.
//     The target reuses the incoming argument slot for the reshuffled call
//     (`mov [esp+8],ecx; mov [esp+4],eax; jmp FUN_00595040`), which is only
//     produced when the caller has two 4-byte stack parameters, so the
//     second parameter exists purely as stack-slot occupancy.
//     Naming the `m_vt` read as a local (`W50_Call8Vt* h = blk->m_vt;`) is
//     what keeps the load ahead of the size store; without it the C2
//     scheduler sinks it after the store (91.5%).
// Both VAs carried earlier wall notes (w46_twin0.cpp for 0x008d8110,
// w46_twin1.cpp for 0x00966f50); those notes are superseded here.

#include "exe/w50_twins_b.h"

// FUNCTION: SpinTires.exe 0x008d8110 _FUN_008d8110 size=37
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_008d8110(void* p, int n) {
    W50_Call8Block* blk = (W50_Call8Block*)TlsGetValue(g_W46_TlsIdx);
    blk->m_vt->slot2(p, (n + n) * 2);
}

extern "C" int __cdecl FUN_00595040(void* ctx, int size);
// FUNCTION: SpinTires.exe 0x00966f50 _FUN_00966f50 size=32
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x1c REL32 _FUN_00595040
extern "C" int __cdecl FUN_00966f50(int size, int) {
    W50_Call8Block* blk = (W50_Call8Block*)TlsGetValue(g_W46_TlsIdx);
    W50_Call8Vt* h = blk->m_vt;
    return FUN_00595040(h, size);
}
