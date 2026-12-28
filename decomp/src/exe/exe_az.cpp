#include "exe/exe_az.h"

#include <math.h>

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

// ---------------------------------------------------------------------------
// 0x00a62380: `push ecx; call helper; ret` - forwards this in the first
// fastcall slot to a cdecl helper taking it as its only argument.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a62380 @fwd_a62380@4 size=7
// RELOC: 0x2 REL32 _FUN_00a61f80@4
extern "C" void __fastcall fwd_a62380(void* self) {
    FUN_00a61f80(self);
}

// ---------------------------------------------------------------------------
// 0x00a69100: initialise the global at 0x00c2e224 and report success (0).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a69100 _init_a69100 size=16
// RELOC: 0x1 DIR32 _g_exe_az_00C2E224
// RELOC: 0x6 REL32 _FUN_00a93890
extern "C" int init_a69100() {
    FUN_00a93890(&g_exe_az_00C2E224);
    return 0;
}

// ---------------------------------------------------------------------------
// 0x00a7a210 / 0x00a7a220: call slot +0xc with this and a float 0.0 argument.
// The float argument is materialised by pushing this (reserving the slot)
// and overwriting that slot with fstps.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a7a210 ?CallC1@FloatCallObj@exe_az@@QAEXXZ size=14
void FloatCallObj::CallC1() {
    m_vtbl->m_fnC(this, 0.0f);
}

// FUNCTION: SpinTires.exe 0x00a7a220 ?CallC2@FloatCallObj@exe_az@@QAEXXZ size=14
void FloatCallObj::CallC2() {
    m_vtbl->m_fnC(this, 0.0f);
}

// ---------------------------------------------------------------------------
// 0x00a7b200: if the stored pointer equals the argument report true, else
// defer to the helper (which returns a bool that is re-normalised).
// Residue (81.4%): target normalises in place (`test al,al; setne al`);
// base picks a second byte register (`xor ecx,ecx; setne cl; mov al,cl`).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a7b200 ?Find@KeyedHolder@exe_az@@QAE_NPAUKeyed@2@@Z size=30
// RELOC: 0x12 REL32 ?Contains@Keyed@exe_az@@QAE_NPAX@Z
bool KeyedHolder::Find(Keyed* p) {
    if (m_keyed == p) {
        return true;
    }
    return m_keyed->Contains(p) != 0;
}

// ---------------------------------------------------------------------------
// 0x00a7ea20 / 0x00a7ec90: the CRT sqrtf / reciprocal-sqrtf copies. The
// 8-byte-aligned double temporary forces the `and esp,-8` frame.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a7ea20 ?sqrt_a7ea20@exe_az@@YAMM@Z size=29
// RELOC: 0xd REL32 __CIsqrt
float __cdecl sqrt_a7ea20(float x) {
    __declspec(align(8)) double d = (double)x;
    return (float)sqrt(d);
}

// FUNCTION: SpinTires.exe 0x00a7ec90 ?rsqrt_a7ec90@exe_az@@YAMM@Z size=41
// RELOC: 0xd REL32 __CIsqrt
float __cdecl rsqrt_a7ec90(float x) {
    __declspec(align(8)) double d = (double)x;
    return 1.0f / (float)sqrt(d);
}

// ---------------------------------------------------------------------------
// 0x00a7a740: transform the direction at +0x44 by the matrix at +0x3c/+0x40.
// Residue (96.7%): target `lea eax,[esp+8]` vs base `lea ecx,[esp+8]`, and
// the last two copy loads/stores are scheduled the other way round.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a7a740 ?TransformNormal@Transformer@exe_az@@QAEPAUVec3@2@PAU32@H@Z size=52
// RELOC: 0x14 REL32 _D3DXVec3TransformNormal@12
Vec3* Transformer::TransformNormal(Vec3* out, int) {
    Vec3 tmp;
    Vec3* r = D3DXVec3TransformNormal(&tmp, &m_dir, &m_holder->m_matrix);
    out[0] = r[0];
    return out;
}

// ---------------------------------------------------------------------------
// 0x00a7b590: largest absolute value in a float span.
// The target realigns the frame (`and esp,-8`); an 8-byte-aligned local whose
// value does not survive reproduces it (same technique as exe_bf's frames).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a7b590 ?maxabs_a7b590@exe_az@@YIMPBMI@Z size=72
float __fastcall maxabs_a7b590(const float* values, unsigned count) {
    __declspec(align(8)) float unused = 0.0f;
    float result = unused;
    while (count > 0) {
        float v = fabsf(*values);
        if (v > result) {
            result = v;
        }
        ++values;
        --count;
    }
    return result;
}

// ---------------------------------------------------------------------------
// 0x00a69fb0: dispatch on `mode`: 1 and 2 invoke the stored callback with
// a flag and context, anything else reports true.
// Residue (0.8%): target tests `sub edx,1; je; sub edx,1; jne <final ret>`
// with `al=1` hoisted and the mode-2 block first; base keeps the default
// `mov al,1; ret` inline between the dispatch and the case blocks.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a69fb0 ?Dispatch@CallbackOwner@exe_az@@QAE_NHHH@Z size=56
bool CallbackOwner::Dispatch(int, int mode, int) {
    switch (mode) {
    case 2:
        if (!m_fn28) {
            return false;
        }
        return m_fn28(0, m_ctx2c);
    case 1:
        if (!m_fn28) {
            return false;
        }
        return m_fn28(1, m_ctx2c);
    default:
        return true;
    }
}

// ---------------------------------------------------------------------------
// 0x00a69ff0: v->slot2(a, b, c); when that reports false, v->slot0(1).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a69ff0 ?process_a69ff0@exe_az@@YGXHHHPAUAzVirtual@1@@Z size=47
void __stdcall process_a69ff0(int a, int b, int c, AzVirtual* v) {
    if (!v->Slot2(a, b, c)) {
        v->Slot0(1);
    }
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
