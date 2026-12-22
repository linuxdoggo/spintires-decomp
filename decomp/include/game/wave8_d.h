#pragma once

#include "decomp_macros.h"

namespace wave8_d {

// ---------------------------------------------------------------------------
// 0x100f1310..0x100f1390: 8-byte global pair copies (2 dwords).
// Source at 0x10119a50; destinations at 0x1013c338 / 0x1013c368 / 0x1013c438 /
// 0x1013c398 / 0x1013c3e0.
// ---------------------------------------------------------------------------
struct Pair32 {
    u32 m_first;    // +0x00
    u32 m_second;   // +0x04
};
DECOMP_OFFSET_ASSERT(Pair32, m_first, 0x00);
DECOMP_OFFSET_ASSERT(Pair32, m_second, 0x04);
DECOMP_SIZE_ASSERT(Pair32, 0x08);

// ---------------------------------------------------------------------------
// 0x101435ec: packed 32-bit flags word cleared by 0x100f13b0.
// MSVC emits three accesses in source order: clear bits 20..23 (and dword,
// 0xff0fffff), clear bits 24..31 (byte store at +0x3), clear bits 0..19
// (and dword, 0xfff00000).
// ---------------------------------------------------------------------------
struct PackedFlags32 {
    u32 m_lo  : 20; // bits  0..19
    u32 m_mid : 4;  // bits 20..23
    u32 m_hi  : 8;  // bits 24..31 (byte at +0x03)
};
DECOMP_SIZE_ASSERT(PackedFlags32, 0x04);

// ---------------------------------------------------------------------------
// 0x100f13f0 / 0x100f1450: 32-byte (8-dword) copy from 0x100f978c.
// MSVC scalarizes the word-by-word source assignments with a 3-register
// rotation (eax/ecx/edx), matching the target byte-for-byte.
// ---------------------------------------------------------------------------
struct CopyBlock8 {
    u32 m_words[8]; // +0x00..+0x1F
};
DECOMP_OFFSET_ASSERT(CopyBlock8, m_words, 0x00);
DECOMP_SIZE_ASSERT(CopyBlock8, 0x20);

// ---------------------------------------------------------------------------
// 0x1013c4b0 (48 B; 0x100f1450 writes its first 8 dwords) is copied in full
// to 0x1013c440 by 0x100f14b0.
// ---------------------------------------------------------------------------
struct CopyBlock12 {
    u32 m_words[12]; // +0x00..+0x2F
};
DECOMP_OFFSET_ASSERT(CopyBlock12, m_words, 0x00);
DECOMP_SIZE_ASSERT(CopyBlock12, 0x30);

} // namespace wave8_d
