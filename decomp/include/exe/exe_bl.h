#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00be0000..0x00bfffff leaf helpers (unit exe/exe_bl).
//
// This is the last unclaimed code range of the exe. The range is dominated by
// tiny static-initializer fragments that copy one global into another, push a
// static object onto a singly linked list, or clear float blocks. Every
// function here has a standard ABI; no LTCG custom-register entry was claimed.
// Globals are declared `extern "C"` in exe_bl.cpp and pinned per reference by
// explicit `// RELOC:` lines (this exe has no PE .reloc section).
// ---------------------------------------------------------------------------

namespace exe_bl {

// Static registration node: `next` lives at +0x08.
struct RegNode {
    void* m_vt;        // +0x00
    void* m_field4;    // +0x04
    RegNode* m_next;   // +0x08
};
DECOMP_OFFSET_ASSERT(RegNode, m_next, 0x08);

// 0x30-byte record of 12 floats zeroed by ClearRecords_*.
struct Record30 {
    float m_a[6];   // +0x00..+0x14
    float m_b[2];   // +0x18..+0x1c
    float m_c[4];   // +0x20..+0x2c
};
DECOMP_OFFSET_ASSERT(Record30, m_b, 0x18);
DECOMP_OFFSET_ASSERT(Record30, m_c, 0x20);
DECOMP_SIZE_ASSERT(Record30, 0x30);

// 12-float matrix temporary read back as 32-bit words.
union FloatBits12 {
    float m_f[12];
    u32 m_u[12];
};
DECOMP_SIZE_ASSERT(FloatBits12, 0x30);

} // namespace exe_bl
