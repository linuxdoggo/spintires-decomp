#include "exe/exe_ay.h"

// ---------------------------------------------------------------------------
// Referenced globals (SpinTires.exe base 0x00400000; addresses pinned by the
// // RELOC: annotations below).
// ---------------------------------------------------------------------------
extern "C" s32 g_AY_Flag;            // SpinTires.exe 0x00ccc63c
extern "C" exe_ay::State* g_AY_State;  // SpinTires.exe 0x00ccc4d8
extern "C" const double g_AY_Scale;  // SpinTires.exe 0x00c56e78

namespace exe_ay {

// ---------------------------------------------------------------------------
// 0x00a4bd60: clear a global flag and a member.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a4bd60 ?Reset@ClassA@exe_ay@@QAEXHH@Z size=13
// RELOC: 0x3 DIR32 _g_AY_Flag
void ClassA::Reset(int a, int b) {
    g_AY_Flag = 0;
    m_field20 = 0;
}

// ---------------------------------------------------------------------------
// 0x00a4bae0 / 0x00a4bb00: guarded indexed lookups.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a4bae0 ?GetEntry@ClassB@exe_ay@@QBEPAUEntry@2@XZ size=20
Entry* ClassB::GetEntry() const {
    s32 index = m_count;
    if (index < 0) {
        return 0;
    }
    return m_array[index];
}

// FUNCTION: SpinTires.exe 0x00a4bb00 ?GetField@ClassB@exe_ay@@QBEHXZ size=23
int ClassB::GetField() const {
    s32 index = m_count;
    if (index < 0) {
        return 0;
    }
    return m_array[index]->m_value;
}

// ---------------------------------------------------------------------------
// 0x00a4f200: size validation (E_INVALIDARG on zero or overflow).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a4f200 ?CheckSize@exe_ay@@YIHI@Z size=20
s32 __fastcall CheckSize(unsigned int size) {
    s32 hr = 0;
    if (size == 0 || size > 0x7fffffff) {
        hr = 0x80070057;
    }
    return hr;
}

// ---------------------------------------------------------------------------
// 0x00a4d020: set a field on every element of an array.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a4d020 ?SetAllNodes@exe_ay@@YIXPAUListHolder@1@H@Z size=25
void __fastcall SetAllNodes(ListHolder* list, s32 value) {
    for (s32 i = 0; i < list->m_count; ++i) {
        list->m_items[i]->m_field4 = value;
    }
}

// ---------------------------------------------------------------------------
// 0x00a4ee50: flag every element of an array.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a4ee50 ?ClearNodeFlags@exe_ay@@YIXPAUListHolder2@1@@Z size=34
void __fastcall ClearNodeFlags(ListHolder2* list) {
    for (s32 i = 0; i < list->m_count; ++i) {
        list->m_items[i]->m_flag1 = 1;
    }
}

// ---------------------------------------------------------------------------
// 0x00a5a130: release a node slot and account its value.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a5a130 ?ReleaseNode@exe_ay@@YIXPAUOwner@1@PAPAUNode6@1@@Z size=28
void __fastcall ReleaseNode(Owner* owner, Node6** node) {
    Node6* n = *node;
    if (n != 0) {
        owner->m_counter->m_total += n->m_value;
        n->m_flag8 = 1;
        *node = 0;
    }
}

// ---------------------------------------------------------------------------
// 0x00a5c8f0: global state probe.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a5c8f0 ?IsReady@exe_ay@@YA_NXZ size=34
// RELOC: 0x1 DIR32 _g_AY_State
bool __cdecl IsReady() {
    if (g_AY_State->m_flag38 != 0 && g_AY_State->m_flag39 == 0) {
        return g_AY_State->m_p18->m_flag30 == 0;
    }
    return true;
}

// ---------------------------------------------------------------------------
// 0x00a5d140: ordering predicate on a key byte.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a5d140 ?KeyLess@exe_ay@@YA_NPAPAUKeyed@1@0@Z size=32
bool __cdecl KeyLess(Keyed** a, Keyed** b) {
    return (*a)->m_key129 < (*b)->m_key129;
}

// ---------------------------------------------------------------------------
// 0x00a4c1d0: scan a NUL-terminated wide string within a bounded count.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a4c1d0 ?ValidateWString@exe_ay@@YIHPB_WI@Z size=35
s32 __fastcall ValidateWString(const wchar_t* str, unsigned int count) {
    s32 result = 0;
    while (count != 0) {
        if (*str == 0) {
            break;
        }
        ++str;
        --count;
    }
    if (count == 0) {
        result = 0x80070057;
    }
    return result;
}

// ---------------------------------------------------------------------------
// 0x00a4c3b0: unpack a colour into a record: four integer fields, the raw
// colour, and four byte-derived floats.
// ---------------------------------------------------------------------------
// Residue: target `<nop>` vs base `mov [eax+0x8], ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x00a4c3b0 ?InitColorOut@exe_ay@@YIXIHPAUColorOut@1@H@Z size=146
// RELOC: 0x33 DIR32 _g_AY_Scale
void __fastcall InitColorOut(u32 color, s32 a2, ColorOut* out, s32 a4) {
    out->m00 = a2;
    out->m0c = a2;
    out->m10 = a2;
    out->m14 = a2;
    out->m04 = a4;
    out->m08 = (s32)color;

    const double& scale = g_AY_Scale;
    Vec4 v;
    v.x = (u8)(color >> 16) * scale;
    v.y = (u8)(color >> 8) * scale;
    v.z = (u8)color * scale;
    v.w = (u8)(color >> 24) * scale;
    out->m_color = v;
}

} // namespace exe_ay

// ---------------------------------------------------------------------------
// LTCG custom-register blockers in this range (not expressible with a
// standard C++ ABI in single-TU .obj mode; documented, not forced):
//
//   0x00a4c0d0 (92 B)  ecx=colour, eax=out (sret output pointer arrives in
//                      EAX; body does `fstps (%eax)`, `fstps 0x4(%eax)`, ...).
//                      First differing instruction: `fstps (%eax)` - the
//                      output pointer is a live-in EAX, no standard ABI (even
//                      __thiscall sret) places it there.
//   0x00a4cbc0 (63 B)  ecx=this, eax=index (live-in: `incl %eax` before any
//                      write to eax, then used as `[ecx+eax*4]` index).
//                      First differing instruction: `incl %eax`.
//   0x00a5d3c0 (118 B) ecx=src bytes, eax=out, [esp+4]=float scale
//                      (`fstps (%eax)` / `fstps 0x4(%eax)` / `fstps 0x8(%eax)`).
//                      First differing instruction: `fstps (%eax)`.
// ---------------------------------------------------------------------------
