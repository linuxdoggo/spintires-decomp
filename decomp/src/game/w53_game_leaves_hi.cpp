#include "decomp_macros.h"

#include <string>

// Game.dll Wave 53: high-range (/Oy-) standard-ABI helpers.

extern "C" {
void (__cdecl *g_w53_fn_1013eaec)(void*, const char*, int, int);
extern const char g_w53_str_10105aa8[];
extern const float g_w53_f_10105e68;
void __stdcall FUN_100ca820(void*, const char*, int);
}

// ---------------------------------------------------------------------------
// 0x100a1e20: string resize wrapper.
// ---------------------------------------------------------------------------

struct StringAt5C {
    u8 m_pad[0x5c];
    std::string m_str;
};

// FUNCTION: Game.dll 0x100a1e20 _FUN_100a1e20 size=70
// RELOC: 0x1f DIR32 __imp__?resize@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEXID@Z
// RELOC: 0x3a DIR32 _g_w53_fn_1013eaec
extern "C" void __cdecl FUN_100a1e20(void* p1, StringAt5C* p2, int p3, int p4) {
    p2->m_str.resize(p3 * p4 - 1, '\0');
    g_w53_fn_1013eaec(p1, p2->m_str.c_str(), p3, p4);
}

// ---------------------------------------------------------------------------
// 0x100cc100: syntax depth bump with overflow error.
// ---------------------------------------------------------------------------

struct DepthState {
    u8 m_pad[0x34];
    u16 m_depth;
};

struct ParseState {
    u8 m_pad[0x34];
    DepthState* m_depth;
};

// FUNCTION: Game.dll 0x100cc100 @FUN_100cc100@4 size=35
// RELOC: 0x18 DIR32 _g_w53_str_10105aa8
// RELOC: 0x1e REL32 _FUN_100ca820@12
extern "C" void __fastcall FUN_100cc100(ParseState* self) {
    DepthState* p = self->m_depth;
    ++p->m_depth;
    if (self->m_depth->m_depth > 200) {
        FUN_100ca820(self, g_w53_str_10105aa8, 0);
    }
}

// ---------------------------------------------------------------------------
// 0x100ac1c0: float threshold predicate.
// ---------------------------------------------------------------------------

struct FloatCondState {
    u8 m_pad0[0x20];
    float m_value;
    u8 m_pad24[0x2b - 0x24];
    u8 m_flag2b;
    u8 m_pad2c[0x54 - 0x2c];
    int m_mode54;
};
DECOMP_OFFSET_ASSERT(FloatCondState, m_value, 0x20);
DECOMP_OFFSET_ASSERT(FloatCondState, m_flag2b, 0x2b);
DECOMP_OFFSET_ASSERT(FloatCondState, m_mode54, 0x54);

// FUNCTION: Game.dll 0x100ac1c0 @FUN_100ac1c0@4 size=53
// RELOC: 0x26 DIR32 _g_w53_f_10105e68
extern "C" bool __fastcall FUN_100ac1c0(FloatCondState* self) {
    if (self->m_mode54 == 0) {
        return true;
    }
    if (self->m_mode54 == -1 && self->m_flag2b != 0) {
        return self->m_value < 0.0f;
    }
    return self->m_value > g_w53_f_10105e68;
}
