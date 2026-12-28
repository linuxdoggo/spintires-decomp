#ifndef DECOMP_EXE_W50_TWINS_B_H
#define DECOMP_EXE_W50_TWINS_B_H

#include "decomp_macros.h"

// TLS dispatch context shared by the w46/w50 twin units: the TLS index lives at
// 0x00cba834 and the per-thread block holds its vtable pointer at +0x2c.
extern "C" u32 g_W46_TlsIdx; // SpinTires.exe 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct W50_Call8Vt {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2(void* p, int n);
};

struct W50_Call8Block {
    u8 m_pad[0x2c];
    W50_Call8Vt* m_vt;
};
DECOMP_OFFSET_ASSERT(W50_Call8Block, m_vt, 0x2c);

#endif
