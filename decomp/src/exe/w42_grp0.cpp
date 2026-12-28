// SpinTires.exe 0x0040..0x0073 unclaimed shape families (group 0).
//
// Wall ledger — 22 of 23 candidate shape families are LTCG-ABI walls
// (EAX/EDI/ESI/EDX live-in custom-register inputs, caller-clean `ret`),
// unreachable from clean standard MSVC 9 C++ in single-TU /Gy mode:
//
//   0x00409000 444x30 B  EAX=count, EDX=src, [esp+4]=dst; bounded __cdecl probe
//                        first differs at 0x00: target `mov ecx,[esp+4];
//                        test eax,eax` vs base `mov ecx,[esp+8]; test ecx,ecx`.
//                        Same EAX/EDX live-in copy family: 0x004090f0 38x35 B,
//                        0x0046ef40 5x34 B, 0x004384d0 15x52 B,
//                        0x00429aa0 7x46 B.
//   0x00407f00 140x13 B  ECX=this, EAX=forwarded arg; first difference
//                        `push eax` (EAX read before write) vs standard entry.
//   0x00403630 30x42 B   EAX=[esp+4] loaded dead at 0x1c (`mov eax,[esp+18]`)
//                        solely to feed EAX live-in of callee 0x004037f0;
//                        same adapter shape 0x00426f00 6x36 B,
//                        0x00427da0 8x36 B.
//   0x00427d70 14x41 B   ECX=src, EDX=end, `[esp+4]`=dst; first difference
//                        `cmp edx,eax` (EDX read before write), `ret` caller-clean.
//   0x0042c0d0 5x62 B    EAX=dst, EDX=end, `[esp+4]`=src; first difference
//                        `cmp ecx,edx` (EDX read before write).
//   0x004053e0 13x165 B  EDI=this, EAX=count; first difference
//                        `mov ecx,[edi+0xc]` (EDI live-in) + `mov esi,eax`.
//   0x00453160 12x75 B   EAX=this; first difference `mov edi,eax` at 0x05.
//   0x004967c0 9x102 B   EDI=data base; first difference `mov eax,[edi+esi*4-4]`.
//   0x00496eb0 9x80 B    EAX=count; first difference `mov edi,eax` at 0x0c.
//   0x00425130 10x68 B   EAX=index, ESI=this; first difference `mov edi,eax`.
//   0x00437470 7x72 B    EAX=index, ESI=this; first difference `mov edi,eax`.
//   0x0045b150 9x48 B    EAX=this, EDI=out; first difference `mov ecx,[eax]`.
//   0x004565b0 12x46 B   EAX=this, EDI=out; first difference `mov ecx,[eax]`.
//   0x0047e570 6x36 B    EAX=begin, EDI=end; first difference `mov esi,eax;
//                        cmp edi,esi`.
//   0x0049ccb0 6x24 B    EAX=begin, EDI=end; first difference `mov esi,eax;
//                        cmp esi,edi`.
//
// Only the `00715720` family (6x71 B = 426 B) has a genuine `__thiscall`
// ECX-only ABI and is claimed below as 6/6 MATCH.
#include <stddef.h>
#include "decomp_macros.h"

typedef unsigned int u32;

extern "C" u32 g_exe_00c9d034;

namespace w42 {

struct GlobalAlloc28 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p, u32 size);
};

struct GlobVec28 {
    void* m_vt;      // +0x00
    u8 m_pad04[8];
    u8* m_first;     // +0x0c
    int m_count;     // +0x10
    u32 m_cap;       // +0x14
};
DECOMP_OFFSET_ASSERT(GlobVec28, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(GlobVec28, m_first, 0x0c);
DECOMP_OFFSET_ASSERT(GlobVec28, m_count, 0x10);
DECOMP_OFFSET_ASSERT(GlobVec28, m_cap, 0x14);
DECOMP_SIZE_ASSERT(GlobVec28, 0x18);

} // namespace w42

#define W42_RELEASE_BODY                                                       \
    v->m_count = 0;                                                            \
    u32 cap = v->m_cap;                                                        \
    if ((cap & 0x80000000u) == 0) {                                            \
        ((w42::GlobalAlloc28*)&g_exe_00c9d034)->Free(v->m_first,               \
                                                   (cap & 0x3fffffffu) * 8);   \
    }                                                                          \
    v->m_first = 0;                                                            \
    v->m_cap = 0x80000000u;                                                    \
    v->m_vt = (void*)0x00bece58;

// FUNCTION: SpinTires.exe 0x00715720 @w42_Release_00715720@4
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
extern "C" void __fastcall w42_Release_00715720(w42::GlobVec28* v) { W42_RELEASE_BODY }

// FUNCTION: SpinTires.exe 0x00715e90 @w42_Release_00715e90@4
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
extern "C" void __fastcall w42_Release_00715e90(w42::GlobVec28* v) { W42_RELEASE_BODY }

// FUNCTION: SpinTires.exe 0x00716070 @w42_Release_00716070@4
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
extern "C" void __fastcall w42_Release_00716070(w42::GlobVec28* v) { W42_RELEASE_BODY }

// FUNCTION: SpinTires.exe 0x007366e0 @w42_Release_007366e0@4
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
extern "C" void __fastcall w42_Release_007366e0(w42::GlobVec28* v) { W42_RELEASE_BODY }

// FUNCTION: SpinTires.exe 0x00736730 @w42_Release_00736730@4
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
extern "C" void __fastcall w42_Release_00736730(w42::GlobVec28* v) { W42_RELEASE_BODY }

// FUNCTION: SpinTires.exe 0x00736bb0 @w42_Release_00736bb0@4
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
extern "C" void __fastcall w42_Release_00736bb0(w42::GlobVec28* v) { W42_RELEASE_BODY }
