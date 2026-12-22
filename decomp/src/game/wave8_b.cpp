#include "game/wave8_b.h"

// ---------------------------------------------------------------------------
// Wave 8_b: VA range 0x100b0000..0x100cffff
// Entire range was compiled with /Oy- (frame pointer present).
// ---------------------------------------------------------------------------

namespace wave8_b {

// ---------------------------------------------------------------------------
// Real standard-ABI leaves
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x100c17b0 _W8_100c17b0@12 size=8
// COM-style unimplemented method (E_NOTIMPL); stdcall cleans 0xc stack bytes.
extern "C" int __stdcall W8_100c17b0(int, int, int) {
    return 0x80004001;
}

// FUNCTION: Game.dll 0x100c17c0 _W8_100c17c0@52 size=8
// COM-style unimplemented method (E_NOTIMPL); stdcall cleans 0x34 stack bytes.
extern "C" int __stdcall W8_100c17c0(int, int, int, int, int, int, int,
                                      int, int, int, int, int, int) {
    return 0x80004001;
}

// FUNCTION: Game.dll 0x100c17d0 _W8_100c17d0@16 size=8
// COM-style unimplemented method (E_NOTIMPL); stdcall cleans 0x10 stack bytes.
extern "C" int __stdcall W8_100c17d0(int, int, int, int) {
    return 0x80004001;
}

// FUNCTION: Game.dll 0x100c17e0 _W8_100c17e0@4 size=8
// COM-style unimplemented method (E_NOTIMPL); stdcall cleans 4 stack bytes.
extern "C" int __stdcall W8_100c17e0(int) {
    return 0x80004001;
}

// FUNCTION: Game.dll 0x100c17f0 _W8_100c17f0@4 size=5
// COM-style unimplemented method returning S_OK (0); stdcall cleans 4 bytes.
extern "C" int __stdcall W8_100c17f0(int) {
    return 0;
}

// FUNCTION: Game.dll 0x100c8990 ?commit@Wave8State@wave8_b@@QAEXXZ size=7
void Wave8State::commit() {
    m_field1C = m_field18;
}

// FUNCTION: Game.dll 0x100c8950 @W8_100c8950@4 size=21
// RELOC: 0x0b DIR32 _W8_Table_100f292c
// Returns the block header (p - 4) if the byte at p[-4] masked to 6 bits
// marks bit 0x80 in the table, otherwise returns p unchanged.
extern "C" void* __fastcall W8_100c8950(void* p) {
    s32 tag = *reinterpret_cast<const s32*>(static_cast<const u8*>(p) - 4);
    if ((W8_Table_100f292c[static_cast<u32>(tag) & 0x3F] & 0x80) == 0) {
        return p;
    }
    return static_cast<u8*>(p) - 4;
}

// ---------------------------------------------------------------------------
// Small standard-ABI non-leaf helpers (zlib wrappers)
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x100c6270 _W8_100c6270 size=21
// RELOC: 0x0c REL32 _W8_malloc_thunk
extern "C" void* __cdecl W8_100c6270(void* opaque, unsigned int items, unsigned int size) {
    (void)opaque;
    return W8_malloc_thunk(items * size);
}

// FUNCTION: Game.dll 0x100c6290 _W8_100c6290 size=17
// RELOC: 0x08 REL32 _W8_free_thunk
extern "C" void __cdecl W8_100c6290(void* opaque, void* ptr) {
    (void)opaque;
    W8_free_thunk(ptr);
}

// FUNCTION: Game.dll 0x100c6690 @W8_100c6690@8 size=86
// RELOC: 0x26 DIR32 _W8_Table_100f2c0c
// RELOC: 0x30 DIR32 _W8_Table_100f2ce4
// RELOC: 0x40 DIR32 _W8_Table_100f3564
// RELOC: 0x52 REL32 @W8_zlib_init_block@8
extern "C" void __fastcall W8_100c6690(int, Wave8ZlibState* s) {
    s->m_field0B18 = s->m_ltree;
    s->m_field0B24 = s->m_pad988;
    s->m_field0B20 = W8_Table_100f2c0c;
    s->m_field0B2C = W8_Table_100f2ce4;
    s->m_field0B30 = s->m_bltree;
    s->m_field0B38 = W8_Table_100f3564;
    s->m_field16B8 = 0;
    s->m_field16BC = 0;
    W8_zlib_init_block(0, s);
}

// ---------------------------------------------------------------------------
// Blocked leaves (not annotated): LTCG custom-register ABIs
// ---------------------------------------------------------------------------
//
// 0x100b2550 (56B) - Elem24 forward copy. Destination arrives in eax
//   (custom register), end in edx, source on stack; standard __fastcall
//   would put destination in ecx and source/end differently. Prologue:
//   mov ecx,[ebp+8]; cmp ecx,edx; ... movq [eax],xmm0.
// 0x100b2590 (86B) - Elem48 forward copy, same eax/edx/stack custom split.
// 0x100b25f0 (88B) - Elem48 backward copy. ecx=this (last), edx=first,
//   destination in eax (custom); __thiscall provides no eax parameter.
// 0x100b2650 (90B) - Elem48 uninitialized fill with null check; eax
//   destination pointer (custom), edx end, stack source.
// 0x100b4670 (57B) - Elem24 backward copy. ecx=last, edx=first, eax
//   destination pointer (custom).
// 0x100b7120 (96B) - thiscall(0) spline/blend helper; this=ecx, three float
//   stack args ([ebp+8..0x10]), output struct pointer in eax (custom), return
//   bool in al, retl (caller-clean) rather than __thiscall ret 12.
// 0x100b7cf0 (214B) - stdcall(4) bilinear grid sampler; stack arg grid at
//   [ebp+8], plus custom inputs ecx, edx, xmm2, xmm4, returning float in xmm0
//   and cleaning 4 stack bytes. Uses 0xD8/0xDC grid fields (asserted above).
// 0x100be710 (71B) - cdecl string-length/classify helper; reads original eax
//   (return preserves upper 24 bits via xorb al,al) and edi (unaff_EDI)
//   as LTCG custom registers; also reads edx and stack args.
// 0x100bf980 (45B) - thiscall(0) getter writing through an output pointer
//   passed in eax (custom); ecx holds the container/slot pointer; retl.
//
// 0x100c8599 (20B) - __SEH_epilog4. Compiler/CRT x86 SEH epilogue helper
//   (pop callee-saved regs, restore fs:[0] from [ebp-0x10], ret); emitted by
//   MSVC's CRT startup/SEH support, not expressible as clean standard C++
//   without an fs-segment write / inline asm. Left unannotated.

} // namespace wave8_b
