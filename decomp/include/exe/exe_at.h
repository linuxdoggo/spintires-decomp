#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x009a0000..0x009bffff leaf helpers (unit exe/exe_at).
// ---------------------------------------------------------------------------

// Double constant at SpinTires.exe 0x00bf4bf0 (2^-23, the float epsilon).
// The tagged-record writers below nudge a float score by it before stamping a
// byte type tag over the same four bytes.
extern "C" double g_AT_Eps;

namespace exe_at {

// 4-component float vector used by the arithmetic helpers.
struct Vec4 {
    float v[4];
};

// ---------------------------------------------------------------------------
// Tagged record. The first four bytes are reused as either a float score or a
// byte type tag: a writer bumps the score by g_AT_Eps, then stamps its tag over
// the low byte. Payload fields are grouped at +0x40, +0x60 and +0x80.
// ---------------------------------------------------------------------------
struct Record {
    union {
        float m_score;   // +0x00
        u8 m_type;       // +0x00
    };
    u8 m_pad04[0x3c];    // +0x04..+0x3f

    float m_f40;         // +0x40
    s32 m_i44;           // +0x44
    s16 m_s48;           // +0x48
    u8 m_pad4a[0x16];    // +0x4a..+0x5f

    float m_f60;         // +0x60
    float m_f64;         // +0x64
    s32 m_i68;           // +0x68
    u8 m_pad6c[0x14];    // +0x6c..+0x7f

    float m_f80;         // +0x80
    float m_f84;         // +0x84
    float m_f88;         // +0x88
    s32 m_i8c;           // +0x8c

    void setType(int unused, u8 type);
    void setFloat(int unused, float value, u8 type);
    void setThree(int unused, float a, float b, int c);
    void setFour(int unused, float a, float b, float c, int d);
    void setMixed(int unused, float a, int b, s16 c);
};
DECOMP_OFFSET_ASSERT(Record, m_f40, 0x40);
DECOMP_OFFSET_ASSERT(Record, m_i44, 0x44);
DECOMP_OFFSET_ASSERT(Record, m_s48, 0x48);
DECOMP_OFFSET_ASSERT(Record, m_f60, 0x60);
DECOMP_OFFSET_ASSERT(Record, m_f64, 0x64);
DECOMP_OFFSET_ASSERT(Record, m_i68, 0x68);
DECOMP_OFFSET_ASSERT(Record, m_f80, 0x80);
DECOMP_OFFSET_ASSERT(Record, m_f84, 0x84);
DECOMP_OFFSET_ASSERT(Record, m_f88, 0x88);
DECOMP_OFFSET_ASSERT(Record, m_i8c, 0x8c);

// Single-float accessor object (+0x2c).
struct FloatHolder {
    u8 m_pad00[0x2c];    // +0x00..+0x2b
    float m_value;       // +0x2c
    float Get() const;
};
DECOMP_OFFSET_ASSERT(FloatHolder, m_value, 0x2c);

} // namespace exe_at
