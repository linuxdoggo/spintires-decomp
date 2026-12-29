#include "decomp_macros.h"

extern "C" {
u32 g_W53_TlsIndex; // SpinTires.exe 0x00cba834
__declspec(dllimport) void* __stdcall TlsGetValue(u32 dwTlsIndex);
}

namespace w53_leaves {

struct TlsBumpBlock {
    u8 m_pad00[8];
    int m_limit;
    u32 m_cursor;
    u32 m_end;
    void* GrowHook(int size);
};
DECOMP_OFFSET_ASSERT(TlsBumpBlock, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(TlsBumpBlock, m_cursor, 0x0c);
DECOMP_OFFSET_ASSERT(TlsBumpBlock, m_end, 0x10);

template<int Scale>
static __forceinline void* GrowCore(int n) {
    TlsBumpBlock* tb = (TlsBumpBlock*) TlsGetValue(g_W53_TlsIndex);
    int size = (n * Scale + 0x7f) & 0xffffff80;
    unsigned old = tb->m_cursor;
    unsigned end = old + size;
    if (size > tb->m_limit || end > tb->m_end) {
        return tb->GrowHook(size);
    }
    tb->m_cursor = end;
    return (void*) old;
}

} // namespace w53_leaves

// FUNCTION: SpinTires.exe 0x0064d150 _FUN_0064d150 size=57
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x33 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_0064d150(int n) { return w53_leaves::GrowCore<64>(n); }

// FUNCTION: SpinTires.exe 0x0064d1e0 _FUN_0064d1e0 size=60
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x36 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_0064d1e0(int n) { return w53_leaves::GrowCore<48>(n); }

// FUNCTION: SpinTires.exe 0x006623a0 _FUN_006623a0 size=57
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x33 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_006623a0(int n) { return w53_leaves::GrowCore<32>(n); }

// FUNCTION: SpinTires.exe 0x00662470 _FUN_00662470 size=57
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x33 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_00662470(int n) { return w53_leaves::GrowCore<16>(n); }

// FUNCTION: SpinTires.exe 0x00662a70 _FUN_00662a70 size=60
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x36 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_00662a70(int n) { return w53_leaves::GrowCore<48>(n); }

// FUNCTION: SpinTires.exe 0x00702370 _FUN_00702370 size=57
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x33 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_00702370(int n) { return w53_leaves::GrowCore<32>(n); }

// FUNCTION: SpinTires.exe 0x0076f3b0 _FUN_0076f3b0 size=57
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x33 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_0076f3b0(int n) { return w53_leaves::GrowCore<32>(n); }

// FUNCTION: SpinTires.exe 0x00779ed0 _FUN_00779ed0 size=60
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x36 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_00779ed0(int n) { return w53_leaves::GrowCore<80>(n); }

// FUNCTION: SpinTires.exe 0x00779f60 _FUN_00779f60 size=60
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x36 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_00779f60(int n) { return w53_leaves::GrowCore<48>(n); }

// FUNCTION: SpinTires.exe 0x007b48c0 _FUN_007b48c0 size=57
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x33 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_007b48c0(int n) { return w53_leaves::GrowCore<16>(n); }

// FUNCTION: SpinTires.exe 0x007b82a0 _FUN_007b82a0 size=57
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x33 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_007b82a0(int n) { return w53_leaves::GrowCore<16>(n); }

// FUNCTION: SpinTires.exe 0x007e22c0 _FUN_007e22c0 size=57
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x33 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_007e22c0(int n) { return w53_leaves::GrowCore<128>(n); }

// FUNCTION: SpinTires.exe 0x007fb8f0 _FUN_007fb8f0 size=60
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x36 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_007fb8f0(int n) { return w53_leaves::GrowCore<96>(n); }

// FUNCTION: SpinTires.exe 0x008f7270 _FUN_008f7270 size=57
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x33 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_008f7270(int n) { return w53_leaves::GrowCore<16>(n); }

// FUNCTION: SpinTires.exe 0x009188e0 _FUN_009188e0 size=57
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x33 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_009188e0(int n) { return w53_leaves::GrowCore<16>(n); }

// FUNCTION: SpinTires.exe 0x00918970 _FUN_00918970 size=57
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x33 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_00918970(int n) { return w53_leaves::GrowCore<64>(n); }

// FUNCTION: SpinTires.exe 0x0093f190 _FUN_0093f190 size=57
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x33 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_0093f190(int n) { return w53_leaves::GrowCore<16>(n); }

// FUNCTION: SpinTires.exe 0x00966250 _FUN_00966250 size=60
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x36 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_00966250(int n) { return w53_leaves::GrowCore<12288>(n); }

// FUNCTION: SpinTires.exe 0x00982c30 _FUN_00982c30 size=60
// RELOC: 0x01 DIR32 _g_W53_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x36 REL32 ?GrowHook@TlsBumpBlock@w53_leaves@@QAEPAXH@Z
extern "C" void* __cdecl FUN_00982c30(int n) { return w53_leaves::GrowCore<80>(n); }
