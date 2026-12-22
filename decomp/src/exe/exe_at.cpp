#include "exe/exe_at.h"

#include <math.h>

namespace exe_at {

// FUNCTION: SpinTires.exe 0x009a1e30 ?setType@Record@exe_at@@QAEXHE@Z size=21
// RELOC: 0x8 DIR32 _g_AT_Eps
void Record::setType(int unused, u8 type) {
    m_score = (float)(m_score + g_AT_Eps);
    m_type = type + 0x11;
}

// FUNCTION: SpinTires.exe 0x009a1e50 ?setFloat@Record@exe_at@@QAEXHME@Z size=28
// RELOC: 0x11 DIR32 _g_AT_Eps
void Record::setFloat(int unused, float value, u8 type) {
    m_f60 = value;
    m_score = (float)(m_score + g_AT_Eps);
    m_type = type + 0x15;
}

// FUNCTION: SpinTires.exe 0x009a1e70 ?setThree@Record@exe_at@@QAEXHMMH@Z size=37
// RELOC: 0x19 DIR32 _g_AT_Eps
void Record::setThree(int unused, float a, float b, int c) {
    m_f60 = b;
    m_i68 = c;
    m_f64 = a;
    m_score = (float)(m_score + g_AT_Eps);
    m_type = 0x17;
}

// FUNCTION: SpinTires.exe 0x009a1ea0 ?setFour@Record@exe_at@@QAEXHMMMH@Z size=56
// RELOC: 0x2c DIR32 _g_AT_Eps
void Record::setFour(int unused, float a, float b, float c, int d) {
    m_f80 = b;
    m_i8c = d;
    m_f84 = a;
    m_f88 = c;
    m_score = (float)(m_score + g_AT_Eps);
    m_type = 0x18;
}

// FUNCTION: SpinTires.exe 0x009a1ee0 ?setMixed@Record@exe_at@@QAEXHMHF@Z size=39
// RELOC: 0x17 DIR32 _g_AT_Eps
void Record::setMixed(int unused, float a, int b, s16 c) {
    m_f40 = a;
    m_i44 = b;
    m_score = (float)(m_score + g_AT_Eps);
    m_s48 = c;
    m_type = 0x19;
}

} // namespace exe_at

// ---------------------------------------------------------------------------
// Free arithmetic helpers (__cdecl) and simple accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x009a1be0 ?Get@FloatHolder@exe_at@@QBEMXZ size=4
float exe_at::FloatHolder::Get() const {
    return m_value;
}

// Empty functions (1-byte `ret`).

// FUNCTION: SpinTires.exe 0x009a1bf0 _FUN_009a1bf0 size=1
extern "C" void __cdecl FUN_009a1bf0() {}

// FUNCTION: SpinTires.exe 0x009a1c10 _FUN_009a1c10 size=1
extern "C" void __cdecl FUN_009a1c10() {}

// FUNCTION: SpinTires.exe 0x009a2460 _FUN_009a2460 size=1
extern "C" void __cdecl FUN_009a2460() {}

// FUNCTION: SpinTires.exe 0x009a2470 _FUN_009a2470 size=1
extern "C" void __cdecl FUN_009a2470() {}

// FUNCTION: SpinTires.exe 0x009a1c00 _FUN_009a1c00 size=15
extern "C" void __cdecl FUN_009a1c00(exe_at::Vec4* v, float s) {
    v->v[3] = s * v->v[3];
}

// FUNCTION: SpinTires.exe 0x009a1c20 _FUN_009a1c20 size=83
extern "C" void __cdecl FUN_009a1c20(exe_at::Vec4* a, exe_at::Vec4* b, exe_at::Vec4* c, exe_at::Vec4* d) {
    for (int i = 0; i < 4; ++i) {
        c->v[i] += a->v[i];
    }
    for (int i = 0; i < 4; ++i) {
        d->v[i] += b->v[i];
    }
}

// Square root and reciprocal square root wrappers around the CRT
// _CIsqrt entry (the call target at 0x008bab04 is the import thunk).

// FUNCTION: SpinTires.exe 0x009a2410 _FUN_009a2410 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_009a2410(float x) {
    x = sqrtf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x009a2430 _FUN_009a2430 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_009a2430(float x) {
    x = 1.0f / sqrtf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x009a2450 _FUN_009a2450 size=15
extern "C" float __cdecl FUN_009a2450(float x) {
    x = (float)fabs(x);
    return x;
}

// ---------------------------------------------------------------------------
// LTCG FCMOV-select blockers (NOT annotated; documented evidence only).
// The retail code is the LTCG backend's if-converted float select:
//   0x009a23d0 (23B): push ecx; flds [esp+8]; flds [esp+0xc];
//                     fucomi st,st(1); fcmovnb st(1),st; fstps [esp];
//                     fstp st(0); flds [esp]; pop ecx; ret
//                     (min: b < a ? b : a)
//   0x009a23f0 (23B): same with fcmovb (max: b < a ? a : b)
// The first differing instruction is `fucomi st,st(1)`; in single-TU
// cl.exe /c mode every equivalent ternary (and __min/__max/std::min/std::max,
// /O1, /Os, /fp:fast) lowers to `fcom st(1); fnstsw ax; test ah,...; jne`,
// never to fucomi+fcmov. This is an LTCG codegen artifact, not expressible
// with the standard compiler.
// ---------------------------------------------------------------------------
