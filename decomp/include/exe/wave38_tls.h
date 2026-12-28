#pragma once

#include "exe/exe_m.h"

// Parameterized TLS dispatch shapes shared by the W38 exact-twin harvest.
namespace w38 {

template <int Imm, int Disp>
__forceinline void __cdecl tlsCallQ(exe_m::SomeObj* p) {
    struct Block {
        u8 m_pad[Disp];
        exe_m::DispatchVtbl2* m_dispatch;
    };
    if (p != 0) {
        Block* obj = (Block*)TlsGetValue(exe_m::g_EM_TlsIndex);
        obj->m_dispatch->slot2(p, Imm);
    }
}

template <int Shift>
__forceinline void __cdecl tlsShiftA(exe_m::SomeObj* obj, int flags) {
    exe_m::TlsDispatch2* tls = (exe_m::TlsDispatch2*)TlsGetValue(exe_m::g_EM_TlsIndex);
    tls->m_dispatch->slot2(obj, flags << Shift);
}

} // namespace w38
