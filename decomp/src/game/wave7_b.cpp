#include "game/wave7_b.h"
#include <intrin.h>

extern "C" wave7_b::Node11* g_Wave7Head11; // Game.dll 0x101435b8
extern "C" void* g_Wave7Vtbl10104390;      // Game.dll 0x10104390
extern "C" void __cdecl FUN_100a5610(void* ptr); // Game.dll 0x100a5610 custom pool delete

// FUNCTION: Game.dll 0x10038ac0 @FUN_10038ac0@4 size=86
extern "C" u8* __fastcall FUN_10038ac0(wave7_b::Wave7Selector* self) {
    u8* result = reinterpret_cast<u8*>(self->m_link) + 0x2e8;
    if (self->m_state == 1) {
        wave7_b::Wave7Link* alt = self->m_link->m_alt;
        if (alt == 0) {
            self->m_dst.m_first = self->m_src.m_first;
            self->m_dst.m_second = self->m_src.m_second;
            self->m_extra = 0.0f;
            self->m_state = 0;
            return result;
        }
        result = reinterpret_cast<u8*>(alt) + 0x2e8;
    }
    return result;
}

// FUNCTION: Game.dll 0x1003ce70 ?rrotate@Node11@wave7_b@@QAEXPAUTree11@2@@Z size=80
void wave7_b::Node11::rrotate(wave7_b::Tree11* tree) {
    wave7_b::Node11* left = m_left;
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

// FUNCTION: Game.dll 0x1003d230 ?lrotate@Node15@wave7_b@@QAEXPAUTree15@2@@Z size=76
void wave7_b::Node15::lrotate(wave7_b::Tree15* tree) {
    wave7_b::Node15* right = m_right;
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

// FUNCTION: Game.dll 0x1003d5c0 @FUN_1003d5c0@12 size=92
extern "C" void __fastcall FUN_1003d5c0(const wave7_b::Int2* a, const wave7_b::Float2* b, wave7_b::QuadOut* out) {
    wave7_b::Float4 tmp;
    tmp.x = b->x;
    tmp.y = b->y;
    tmp.z = 0.5f;
    tmp.w = 1.0f;
    out->m_vec = tmp;
    out->m_a = a->a;
    out->m_b = a->b;
}

// FUNCTION: Game.dll 0x1004a480 @FUN_1004a480@4 size=69
extern "C" void __fastcall FUN_1004a480(wave7_b::Node11* node) {
    wave7_b::Node11* right = node->m_right;
    node->m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = node;
    }
    right->m_parent = node->m_parent;
    wave7_b::Node11* head = g_Wave7Head11;
    if (node == head->m_parent) {
        head->m_parent = right;
        right->m_left = node;
        node->m_parent = right;
        return;
    }
    wave7_b::Node11* parent = node->m_parent;
    if (node == parent->m_left) {
        parent->m_left = right;
    } else {
        parent->m_right = right;
    }
    right->m_left = node;
    node->m_parent = right;
}

// FUNCTION: Game.dll 0x1004a4f0 @FUN_1004a4f0@4 size=73
extern "C" void __fastcall FUN_1004a4f0(wave7_b::Node11* node) {
    wave7_b::Node11* left = node->m_left;
    node->m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = node;
    }
    left->m_parent = node->m_parent;
    wave7_b::Node11* head = g_Wave7Head11;
    if (node == head->m_parent) {
        head->m_parent = left;
        left->m_right = node;
        node->m_parent = left;
        return;
    }
    wave7_b::Node11* parent = node->m_parent;
    if (node == parent->m_right) {
        parent->m_right = left;
    } else {
        parent->m_left = left;
    }
    left->m_right = node;
    node->m_parent = left;
}

// FUNCTION: Game.dll 0x1004b9c0 @FUN_1004b9c0@8 size=88
// (Real end is 0x1004ba17 retl before int3 padding at 0x1004ba18; functions.tsv stopped at 87.)
extern "C" void __fastcall FUN_1004b9c0(int, wave7_b::Iter11* it) {
    if (it->m_cont == 0) {
        __debugbreak();
    }
    wave7_b::Node11* p = it->m_ptr;
    if (p->m_isNil) {
        __debugbreak();
        return;
    }
    if (!p->m_right->m_isNil) {
        wave7_b::Node11* n = p->m_right;
        while (!n->m_left->m_isNil) {
            n = n->m_left;
        }
        it->m_ptr = n;
    } else {
        wave7_b::Node11* parent = p->m_parent;
        while (!parent->m_isNil && it->m_ptr == parent->m_right) {
            it->m_ptr = parent;
            parent = parent->m_parent;
        }
        it->m_ptr = parent;
    }
}

// FUNCTION: Game.dll 0x1004be10 @FUN_1004be10@4 size=106
// (Real end is 0x1004be79 retl before int3 padding at 0x1004be7a; functions.tsv stopped at 104 mid-instruction.)
extern "C" void __fastcall FUN_1004be10(wave7_b::Iter11* it) {
    if (it->m_cont == 0) {
        __debugbreak();
    }
    wave7_b::Node11* p = it->m_ptr;
    if (p->m_isNil) {
        it->m_ptr = p->m_right;
        if (it->m_ptr->m_isNil) {
            __debugbreak();
        }
        return;
    }
    if (!p->m_left->m_isNil) {
        wave7_b::Node11* n = p->m_left;
        while (!n->m_right->m_isNil) {
            n = n->m_right;
        }
        it->m_ptr = n;
    } else {
        wave7_b::Node11* parent = p->m_parent;
        while (!parent->m_isNil && it->m_ptr == parent->m_left) {
            it->m_ptr = parent;
            parent = parent->m_parent;
        }
        if (it->m_ptr->m_isNil) {
            __debugbreak();
            // Keep this trap block from being tail-merged into the earlier
            // debugbreak block (emits no code; matches the opaque trap).
            _ReadWriteBarrier();
            return;
        }
        it->m_ptr = parent;
        return;
    }
}

// FUNCTION: Game.dll 0x10053a70 _FUN_10053a70@4 size=53
extern "C" float __stdcall FUN_10053a70(float x) {
    float r;
    if (!(x > 0.0f)) {
        r = 0.0f;
    } else if (x > 0.05f) {
        r = 0.05f;
    } else {
        r = x;
    }
    return r;
}

// FUNCTION: Game.dll 0x10053d80 _FUN_10053d80@4 size=35
extern "C" bool __stdcall FUN_10053d80(wave7_b::RangeOuter* outer) {
    wave7_b::RangeInner* inner = outer->m_obj;
    if (inner == 0) {
        goto false_;
    }
    if (((inner->m_end - inner->m_begin) & 0xfffffffc) == 0) {
        goto false_;
    }
    return true;
false_:
    return false;
}

// FUNCTION: Game.dll 0x1005e300 _FUN_1005e300 size=20
extern "C" bool __cdecl FUN_1005e300(const wave7_b::KeyPair* a, const wave7_b::KeyPair* b) {
    return a->m_key > b->m_key;
}

// FUNCTION: Game.dll 0x1004f970 ?DeletingDtor@Wave7Obj@wave7_b@@QAEPAXI@Z size=31
void* wave7_b::Wave7Obj::DeletingDtor(unsigned int flags) {
    m_vtbl = &g_Wave7Vtbl10104390;
    if (flags & 1) {
        FUN_100a5610(this);
    }
    return this;
}
