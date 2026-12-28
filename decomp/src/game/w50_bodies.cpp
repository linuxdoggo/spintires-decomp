#include "game/w50_bodies.h"

#include <string.h>

// ---------------------------------------------------------------------------
// 0x1008xxxx block: frame-pointer code (arguments read at [ebp+8]).
// ---------------------------------------------------------------------------
#if defined(_MSC_VER)
#pragma optimize("y", off)
#endif

namespace combine {

// FUNCTION: Game.dll 0x1008e830 ?walk@CTruckNode@combine@@QAE_N_N@Z size=81
bool CTruckNode::walk(bool deep) {
    bool active = (m_flags & 0x200) != 0;
    if (!active
        && (m_childA == 0 || !m_childA->walk(true))
        && (!deep || m_childC == 0 || !m_childC->walk(false))) {
        return false;
    }
    return true;
}

// FUNCTION: Game.dll 0x1008e5e0 ?canAttach@CTruckNode@combine@@QAE_N_N@Z size=91
bool CTruckNode::canAttach(bool deep) {
    if (m_manager->m_150->m_08 == 0) {
        return false;
    }
    if ((m_link4D8 != 0 || m_childC != 0) && m_link4DC != 0 && m_link4DC->m_08 != 0) {
        return true;
    }
    if (deep && m_childB != 0 && m_childB->canAttach(false)) {
        return true;
    }
    return false;
}

// FUNCTION: Game.dll 0x1008fe00 ?trainMass@CTruckNode@combine@@QAEH_N@Z size=104
// Near-match (72.6%), NOT a claim of MATCH.
// First differing instruction (loop body):
//   target 0x1008fe20: 8b 91 30 01 00 00  mov edx, [ecx+0x130]
//                      2b 91 2c 01 00 00  sub edx, [ecx+0x12c]
//                      ...
//                      8b 91 2c 01 00 00  mov edx, [ecx+0x12c]
//                      8b 14 82           mov edx, [edx+eax*4]
//   base:              the first element pointer is hoisted into EDI before
//                      the loop, so the index load reuses EDI instead of
//                      reloading [ecx+0x12c].
// The checked-array access itself (jb; int3 bounds trap) is reproduced; the
// residue is register allocation only.
int CTruckNode::trainMass(bool deep) {
    int total = m_manager->m_3a8;
    for (u32 i = m_train.size(); i-- > 0;) {
        total += m_train[i]->m_mass;
    }
    if (deep && m_childB != 0) {
        total += m_childB->trainMass(true);
    }
    return total;
}

// FUNCTION: Game.dll 0x10091450 ?find@CTruckNode@combine@@QAEPAV12@_N0@Z size=89
// Near-match (92.5%), NOT a claim of MATCH.
// First differing instruction (loop tail):
//   target 0x10091496: 8b 48 54   mov ecx, [eax+0x454]
//                      85 c9      test ecx, ecx
//                      74 04      je   0x100914a4 (return)
//                      8b c1      mov eax, ecx
//                      eb 8d      jmp  0x10091481 (loop body)
//   base:              8b 40 54   mov eax, [eax+0x454]
//                      85 c0      test eax, eax
//                      75 e5      jne  0x10091481
//                      33 c0      xor  eax, eax
// The target keeps the new link in ECX and re-seats the cursor only on the
// continue edge, so the exit edge returns the previous node; every spelling
// tried (for(;;) with break/return, do-while, explicit next temporary) either
// reproduces the base rotation or makes the optimizer invert the earlier
// `je` exits.  Register/schedule residue, no callee involved.
CTruckNode* CTruckNode::find(bool a, bool b) {
    CTruckNode* p = m_childC;
    if (p == 0) {
        p = m_childB;
        if (p == 0) {
            return 0;
        }
        if (!a) {
            return 0;
        }
        p = p->find(true, b);
        if (p == 0) {
            return 0;
        }
    }
    if (!b) {
        return p;
    }
    for (;;) {
        NodeSub* sub = p->m_sub;
        if (sub != 0 && (sub->m_4c - sub->m_48) & ~3) {
            return 0;
        }
        p = p->m_childA;
        if (p == 0) {
            return 0;
        }
    }
}

} // namespace combine

#if defined(_MSC_VER)
#pragma optimize("y", on)
#endif

namespace combine {

__forceinline float clamp01(float v) {
    if (v > 0.0f) {
        if (v > 1.0f) {
            return 1.0f;
        }
    } else {
        return 0.0f;
    }
    return v;
}

// FUNCTION: Game.dll 0x1003a460 ?update@Throttle@combine@@QAEXH@Z size=170
void Throttle::update(int amount) {
    float step = (m_140->m_flags & 1) ? 0.001f : 0.00075f;
    m_value -= step * (float)amount;
    m_value = clamp01(m_value);
    Vec3f v = m_13c->m_v;
    m_v = v;
}

// FUNCTION: Game.dll 0x10075ab0 ?findEntry@EntryOwner@combine@@QAEHHH@Z size=74
// Near-match (71.5%), NOT a claim of MATCH.
// First differing instruction:
//   target 0x10075ac2: 8b 79 f0   mov edi, [ecx-0x10]
//                      3b fe      cmp edi, esi
//   base:              cmp [ecx-0x4], esi
// The target materialises every compared field in EDI (six sites) while
// single-TU keeps the field as a memory operand; the loop counter is unsigned
// in the target (`jb`) which is already reproduced.  Register/schedule
// residue, no callee involved.
int EntryOwner::findEntry(int x, int y) {
    for (u32 i = 0; i < 3; ++i) {
        const Entry& a = m_a[i];
        if (a.m_x == x && a.m_y == y && a.m_flag) {
            return i;
        }
        const Entry& b = m_b[i];
        if (b.m_x == x && b.m_y == y && b.m_flag) {
            return i;
        }
    }
    return -1;
}

} // namespace combine

// Target 0x100540d0 takes both pointers in ECX/EDX (__fastcall) and has no
// frame pointer: the body is MSVC's /Oi intrinsic expansion of a constant-size
// memcmp followed by `== 0`.
// FUNCTION: Game.dll 0x100540d0 @eq16@8 size=100
extern "C" int __fastcall eq16(const void* a, const void* b) {
    return memcmp(b, a, 16) == 0;
}

namespace combine {

// ---------------------------------------------------------------------------
// No frame pointer in this block (0x10084480 uses [esp+8] for its argument).
// ---------------------------------------------------------------------------
extern "C" void __stdcall FUN_1000d4a0(void* p);

// FUNCTION: Game.dll 0x10084480 ?releaseLast@combine@@YGXPAUElemVec@1@@Z size=61
// RELOC: 0x22 REL32 _FUN_1000d4a0@4
void __stdcall releaseLast(ElemVec* v) {
    Elem100* end = v->m_end;
    if (end - v->m_begin != 0) {
        for (Elem100* p = end - 1; p != end; ++p) {
            FUN_1000d4a0(p);
        }
        --v->m_end;
    }
}

} // namespace combine
