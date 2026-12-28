#include "game/wave7_c.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// /Oy range (0x10060000..0x1006ffff)
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x10061670 @W7_10061670@8 size=88
extern "C" void __fastcall W7_10061670(void* unused, W7Iter45* it) {
    (void)unused;
    if (it->m_cont == 0) {
        __debugbreak();
    }
    W7Node45* node = it->m_ptr;
    if (node->m_isNil) {
        __debugbreak();
        return;
    }
    W7Node45* right = node->m_right;
    if (!right->m_isNil) {
        W7Node45* n = right;
        while (!n->m_left->m_isNil) {
            n = n->m_left;
        }
        it->m_ptr = n;
        return;
    }
    W7Node45* parent = node->m_parent;
    while (!parent->m_isNil && it->m_ptr == parent->m_right) {
        it->m_ptr = parent;
        parent = parent->m_parent;
    }
    it->m_ptr = parent;
}

// FUNCTION: Game.dll 0x100622c0 ?lrotate@W7Node45@@QAEXPAUW7Tree45@@@Z size=76
void W7Node45::lrotate(W7Tree45* tree) {
    W7Node45* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    if (this == tree->m_myhead->m_parent) {
        tree->m_myhead->m_parent = right;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = right;
    } else {
        m_parent->m_right = right;
    }
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: Game.dll 0x10062310 ?rrotate@W7Node45@@QAEXPAUW7Tree45@@@Z size=80
void W7Node45::rrotate(W7Tree45* tree) {
    W7Node45* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    if (this == tree->m_myhead->m_parent) {
        tree->m_myhead->m_parent = left;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = left;
    } else {
        m_parent->m_left = left;
    }
    left->m_right = this;
    m_parent = left;
}

// FUNCTION: Game.dll 0x100624d0 ?dec@W7Iter45@@QAEXXZ size=106
void W7Iter45::dec() {
    if (m_cont == 0) {
        __debugbreak();
    }
    W7Node45* p = m_ptr;
    if (p->m_isNil) {
        m_ptr = p->m_right;
        if (m_ptr->m_isNil) {
            __debugbreak();
        }
    } else if (!p->m_left->m_isNil) {
        W7Node45* n = p->m_left;
        while (!n->m_right->m_isNil) {
            n = n->m_right;
        }
        m_ptr = n;
    } else {
        W7Node45* parent = p->m_parent;
        while (!parent->m_isNil && m_ptr == parent->m_left) {
            m_ptr = parent;
            parent = parent->m_parent;
        }
        if (m_ptr->m_isNil) {
            __debugbreak();
            // Keep this trap block from being tail-merged into the earlier
            // debugbreak block (emits no code; matches the opaque trap).
            _ReadWriteBarrier();
            return;
        }
        m_ptr = parent;
    }
}

// FUNCTION: Game.dll 0x100650d0 @W7_100650d0@8 size=88
extern "C" void __fastcall W7_100650d0(void* unused, W7Iter15* it) {
    (void)unused;
    if (it->m_cont == 0) {
        __debugbreak();
    }
    W7Node15* node = it->m_ptr;
    if (node->m_isNil) {
        __debugbreak();
        return;
    }
    W7Node15* right = node->m_right;
    if (!right->m_isNil) {
        W7Node15* n = right;
        while (!n->m_left->m_isNil) {
            n = n->m_left;
        }
        it->m_ptr = n;
        return;
    }
    W7Node15* parent = node->m_parent;
    while (!parent->m_isNil && it->m_ptr == parent->m_right) {
        it->m_ptr = parent;
        parent = parent->m_parent;
    }
    it->m_ptr = parent;
}

// FUNCTION: Game.dll 0x10069ab0 @W7_10069ab0@8 size=71
// RELOC: 0x0b DIR32 __real@3a83126f
extern "C" void __fastcall W7_10069ab0(void* unused, W7TimerOwner* owner) {
    if (owner->m_timer > 0.001f) {
        return;
    }
    W7FlagState* state = owner->m_link->m_state;
    if ((state->m_flags & 1) == 0) {
        state->m_3E0 = state->m_3DC;
        state->m_flags = state->m_flags | 1;
    }
    owner->m_timer = state->m_3DC;
}

// FUNCTION: Game.dll 0x1006b740 @W7_1006b740@4 size=61
extern "C" int __fastcall W7_1006b740(const W7IntArray* arr) {
    u32 count = (u32)(arr->m_end - arr->m_begin);
    if (arr->m_pos < count) {
        u32 index = count - arr->m_pos - 1;
        // Two distinct tail views prevent the field loads from being CSE'd
        // into registers; the target reloads m_end/m_begin from memory.
        const int* const* pa = &arr->m_begin;
        if (index >= (u32)(pa[1] - pa[0])) {
            __debugbreak();
        }
        const int* const* pb = &arr->m_begin;
        return (*pb)[index];
    }
    return 0;
}

// 0x1006d900 (56B): reads destination pointer from eax before writing (LTCG custom reg).

// LTCG probe MATCH: the target is caller-clean __cdecl in
// uninitialized_fill_n's natural order -- uninit_fill_n_20(dest, count, val) --
// with dest at [esp+4], count in ECX and val in EDX. The single-TU __fastcall
// declaration below reproduces the body (96.8%) but must end `ret 4` (the
// target is a bare `ret`); documented rather than forced.
// FUNCTION: Game.dll 0x1006d360 @W7_1006d360@12 size=54
extern "C" void __fastcall W7_1006d360(u32 count, const W7Elem20* val, W7Elem20* dest) {
    W7Elem20* d = dest;
    for (; count > 0; --count, ++d) {
        if (d != 0) {
            *d = *val;
        }
    }
}

// LTCG probe MATCH: caller-clean __cdecl uninit_fill_n_12(dest, count, val)
// (dest at [esp+4], count ECX, val EDX). Single-TU __fastcall is 96.5%, only
// `ret 4` vs the target's `ret`.
// FUNCTION: Game.dll 0x1006d4c0 @W7_1006d4c0@12 size=44
extern "C" void __fastcall W7_1006d4c0(u32 count, const W7Elem12* val, W7Elem12* dest) {
    W7Elem12* d = dest;
    for (; count > 0; --count, ++d) {
        if (d != 0) {
            *d = *val;
        }
    }
}

// FUNCTION: Game.dll 0x1006dea0 @W7_1006dea0@4 size=13
extern "C" W7Zero3* __fastcall W7_1006dea0(W7Zero3* v) {
    v->m_a = 0;
    v->m_b = 0;
    v->m_c = 0;
    return v;
}

// FUNCTION: Game.dll 0x1006e540 @W7_1006e540@8 size=25
extern "C" bool __fastcall W7_1006e540(const W7KeyPair* b, const W7KeyPair* a) {
    if (a->m_id == 0 || a->m_id != b->m_id) {
        __debugbreak();
    }
    return a->m_val == b->m_val;
}

// ---------------------------------------------------------------------------
// /Oy- range (0x100a0000..0x100affff)
// ---------------------------------------------------------------------------
#pragma optimize("y", off)

// FUNCTION: Game.dll 0x100a7380 @W7_100a7380@4 size=16
extern "C" int __fastcall W7_100a7380(const W7RangeA* r) {
    if (r->m_end >= r->m_begin) {
        return (r->m_end - r->m_begin) + 1;
    }
    return 0;
}

// FUNCTION: Game.dll 0x100a7390 @W7_100a7390@4 size=17
extern "C" int __fastcall W7_100a7390(const W7RangeB* r) {
    if (r->m_end >= r->m_begin) {
        return (r->m_end - r->m_begin) + 1;
    }
    return 0;
}

// FUNCTION: Game.dll 0x100a9c90 @W7_100a9c90@12 size=195
// RELOC: 0x0a DIR32 __real@3f800000
extern "C" void __fastcall W7_100a9c90(const W7Vec3f* delta, const W7Vec3f* dir, W7MoveObj* obj) {
    obj->m_9C = 1.0f;
    W7TrackBody* body = obj->m_body;
    body->m_54 = body->m_54 + 1;
    W7Vec3f* p = &body->m_38;
    p->x = p->x + delta->x;
    p->y = p->y + delta->y;
    p->z = p->z + delta->z;
    W7QData* q = body->m_58;
    W7QData* q2 = body->m_58;
    // m_D4..m_DC are contiguous (offsets 0xD4/0xD8/0xDC); view as a W7Vec3f.
    const W7Vec3f* qv = (const W7Vec3f*)&q2->m_D4;
    if ((q->m_DC * dir->z + q->m_D8 * dir->y) + body->m_58->m_D4 * dir->x >
        body->m_44.x * qv->x + body->m_44.y * qv->y + body->m_44.z * qv->z) {
        body->m_44 = *dir;
    }
}

// FUNCTION: Game.dll 0x100a9d60 @W7_100a9d60@4 size=65
// RELOC: 0x18 DIR32 __real@3a83126f
// RELOC: 0x20 DIR32 __real@3e800000
extern "C" float __fastcall W7_100a9d60(const W7TopA* top) {
    W7InnerB* inner = top->m_0C->m_10;
    float v = (inner->m_14 + inner->m_10) - 0.001f;
    return (v > 0.25f) ? v : 0.25f;
}

// LTCG probe MATCH: caller-clean __cdecl fill_16(first, last, val) -- first at
// [ebp+8], last in EDX, val in ECX. Single-TU __fastcall is 96.0%, only
// `ret 4` vs the target's `ret`.
// FUNCTION: Game.dll 0x100ad250 @W7_100ad250@12 size=43
extern "C" void __fastcall W7_100ad250(const W7Elem16* val, W7Elem16* last, W7Elem16* first) {
    for (; first != last; ++first) {
        *first = *val;
    }
}

// LTCG probe MATCH: caller-clean __cdecl uninit_fill_n_16(dest, count, val)
// (dest at [ebp+8], count ECX, val EDX). Single-TU __fastcall is 96.7%, only
// `ret 4` vs the target's `ret`.
// FUNCTION: Game.dll 0x100ad280 @W7_100ad280@12 size=48
extern "C" void __fastcall W7_100ad280(u32 count, const W7Elem16* val, W7Elem16* dest) {
    W7Elem16* d = dest;
    for (; count > 0; --count, ++d) {
        if (d != 0) {
            *d = *val;
        }
    }
}

// 0x100ad2b0 (50B): reads destination pointer from eax before writing (LTCG custom reg).

// Non-leaf standard-ABI helpers in the /Oy- range.
extern "C" __declspec(dllimport) void* __stdcall CreateEventW(void* attributes, int manualReset, int initialState, const wchar_t* name);
extern "C" const wchar_t W7_EventName[];
extern "C" void __cdecl FUN_10088a10(int a, int b, int c, int d);

// FUNCTION: Game.dll 0x100a73b0 @W7_100a73b0@4 size=28
// RELOC: 0x02 DIR32 _W7_EventName
// RELOC: 0x10 DIR32 __imp__CreateEventW@16
extern "C" void __fastcall W7_100a73b0(W7EventOwner* self) {
    self->m_handle = CreateEventW(0, 0, 0, W7_EventName);
}

// FUNCTION: Game.dll 0x100a5660 _W7_100a5660@24 size=31
// RELOC: 0x14 REL32 _FUN_10088a10
extern "C" void __stdcall W7_100a5660(int a1, int a2, int a3, int a4, int a5, int a6) {
    (void)a1;
    (void)a2;
    FUN_10088a10(a3, a4, a5, a6);
}

#pragma optimize("y", on)
