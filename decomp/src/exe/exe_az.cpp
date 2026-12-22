#include "exe/exe_az.h"

namespace exe_az {

// ---------------------------------------------------------------------------
// 0x00a61800: release the three handlers at +0x120/+0x124/+0x128.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a61800 ?Cleanup@Owner2@exe_az@@QAEXXZ size=89
void Owner2::Cleanup() {
    ReleaseHandler(m_handler120);
    ReleaseHandler(m_handler124);
    ReleaseHandler(m_handler128);
}

// ---------------------------------------------------------------------------
// 0x00a626b0: release the handler at +0x4 and clear +0x8.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a626b0 ?Release@Owner@exe_az@@QAEXXZ size=34
void Owner::Release() {
    if (m_handler4) {
        m_handler4->m_vtbl->m_fn8(m_handler4);
        m_handler4 = 0;
    }
    m_field8 = 0;
}

// ---------------------------------------------------------------------------
// 0x00a626e0 / 0x00a62700: vtable-slot stubs returning 0.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a626e0 _zero_a626e0 size=3
int zero_a626e0() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a626f0 _empty_a626f0 size=1
void empty_a626f0() {
}

// FUNCTION: SpinTires.exe 0x00a62700 _zero_a62700 size=3
int zero_a62700() {
    return 0;
}

// ---------------------------------------------------------------------------
// 0x00a62710: order two objects by their +0xc4 key.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a62710 ?KeyLess@exe_az@@YA_NPAUKeyedObject@1@0@Z size=25
bool __cdecl KeyLess(KeyedObject* a, KeyedObject* b) {
    return a->m_key > b->m_key;
}

// ---------------------------------------------------------------------------
// 0x00a62730: copy [src+0x30..0x38] to +0x48 and [src+0x20..0x28] to +0x54.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a62730 ?CopyFrom@FloatTarget@exe_az@@QAEXPAUFloatSource@2@@Z size=93
void FloatTarget::CopyFrom(FloatSource* src) {
    IntVec3 t;
    t.x = FloatBits(src->m30);
    t.y = FloatBits(src->m34);
    t.z = FloatBits(src->m38);
    m48 = t;
    t.x = FloatBits(src->m20);
    t.y = FloatBits(src->m24);
    t.z = FloatBits(src->m28);
    m54 = t;
}

// ---------------------------------------------------------------------------
// 0x00a7a230: float getter at +0x2c.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a7a230 ?GetValue@FloatHolder@exe_az@@QBEMXZ size=4
float FloatHolder::GetValue() const {
    return m_value;
}

// ---------------------------------------------------------------------------
// 0x00a7a780: registry membership test, register ABI.
// Empty range ((end - begin) & ~3) == 0 short-circuits, then walk the list
// rooted at the second argument's +0x84 head looking for the first argument.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a7a780 ?IsIn@exe_az@@YI_NPAUTrackedBuffer@1@0@Z size=53
bool __fastcall IsIn(TrackedBuffer* item, TrackedBuffer* list) {
    if (!item) {
        return false;
    }
    if (((item->m_end - item->m_begin) & 0xfffffffc) == 0) {
        return false;
    }
    for (TrackedBuffer* n = list->m_next; n != 0; n = n->m_next) {
        if (n == item) {
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------
// 0x00a7a920: the same membership test with the arguments swapped and passed
// on the stack (stack ABI).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a7a920 ?Contains@exe_az@@YA_NPAUTrackedBuffer@1@0@Z size=68
bool __cdecl Contains(TrackedBuffer* list, TrackedBuffer* item) {
    if (!item) {
        return false;
    }
    if (((item->m_end - item->m_begin) & 0xfffffffc) == 0) {
        return false;
    }
    for (TrackedBuffer* n = list->m_next; n != 0; n = n->m_next) {
        if (n == item) {
            return true;
        }
    }
    return false;
}

}  // namespace exe_az

// ---------------------------------------------------------------------------
// LTCG custom-ABI blocker (NOT annotated; documented evidence only).
//
// SpinTires.exe was built with /GL + /LTCG, which rewrote the calling
// convention of many internal template instantiations. In single-TU cl.exe
// mode no standard C++ ABI (__cdecl/__stdcall/__thiscall/__fastcall) can
// express these: a register is read before any write, so it is a live-in
// argument the convention would not place there.
//
//   0x00a7a2f0  eax=matrix base, edx=row count (both live-ins), ecx=first
//               stack arg = output float column. x87 accumulation over
//               edx rows: for each row, out = 0 then for k < n (n=[esp+0x20]
//               at entry, i.e. the third stack argument) out += a[k]*b[k],
//               with a 4-wide unrolled main loop. The first instructions
//               already read eax/edx (`test edx,edx`; `lea 8(eax),esi`), so
//               the ABI is the LTCG custom-register one. Blocked.
//
//   0x00a7a3e0  ecx=row count (live-in this-like), edi=row stride (live-in);
//               matrix * matrix x87 kernel. `leal (,%edi,4),eax` reads edi
//               before any write, so the stride arrives in a register no
//               standard ABI places there. Blocked.
// ---------------------------------------------------------------------------
