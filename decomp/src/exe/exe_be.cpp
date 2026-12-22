#include "exe/exe_be.h"

namespace exe_be {

// FUNCTION: SpinTires.exe 0x00b00140 ?DblLess@exe_be@@YAHPAUDblHolder@1@0@Z size=30
int DblLess(DblHolder* lhs, DblHolder* rhs) {
    if (lhs->m_value < rhs->m_value) {
        return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00b04730 ?FloatLess@exe_be@@YAHPAM0@Z size=30
int FloatLess(float* lhs, float* rhs) {
    if (*lhs > *rhs) {
        return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00b1ec70 ?Empty2@exe_be@@YGXHH@Z size=3
void __stdcall Empty2(int a, int b) {}

// The five VAs below are byte-identical (/OPT:ICF fold of one template): the
// bounded wide copy body is instantiated for five different element types in
// the original build. Modelled as one template with five instantiations.
//
// Residue: target `mov ebx, [esp+0xc]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b00160 ?Copy@?$WideCopier@$00@exe_be@@SIHIPA_WPAIPB_WI@Z size=85
// Residue: target `mov ebx, [esp+0xc]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b04750 ?Copy@?$WideCopier@$01@exe_be@@SIHIPA_WPAIPB_WI@Z size=85
// Residue: target `mov ebx, [esp+0xc]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b0db50 ?Copy@?$WideCopier@$02@exe_be@@SIHIPA_WPAIPB_WI@Z size=85
// Residue: target `mov ebx, [esp+0xc]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b1ad20 ?Copy@?$WideCopier@$03@exe_be@@SIHIPA_WPAIPB_WI@Z size=85
// Residue: target `mov ebx, [esp+0xc]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b1ec90 ?Copy@?$WideCopier@$0A@@exe_be@@SIHIPA_WPAIPB_WI@Z size=85
template <int Tag>
s32 __fastcall WideCopier<Tag>::Copy(u32 count, wchar_t* dst, u32* out, const wchar_t* src, u32 max) {
    s32 hr = 0;
    u32 copied = 0;
    while (count && max && *src != 0) {
        *dst++ = *src++;
        --count;
        --max;
        ++copied;
    }
    if (count == 0) {
        --dst;
        --copied;
        hr = 0x8007007a;
    }
    *dst = 0;
    if (out) {
        *out = copied;
    }
    return hr;
}

// FUNCTION: SpinTires.exe 0x00b000d0 ?Release@HolderA@exe_be@@QAEXXZ size=34
void HolderA::Release() {
    VtObj* p = m_64;
    m_60 = 0;
    if (p) {
        p->Slot2();
        m_64 = 0;
    }
}

// FUNCTION: SpinTires.exe 0x00b046b0 ?Release@HolderB@exe_be@@QAEXXZ size=42
void HolderB::Release() {
    VtObj* p = m_08;
    m_64 = 0;
    m_bc = 0;
    m_114 = 0;
    if (p) {
        p->Slot2();
        m_08 = 0;
    }
}

// FUNCTION: SpinTires.exe 0x00b00100 ?Create@HolderC@exe_be@@QAEHXZ size=60
// RELOC: 0x1 DIR32 _g_BE_Dev
// RELOC: 0x2a DIR32 _g_BE_Hr
s32 HolderC::Create() {
    s32 hr = g_BE_Dev->m_vtbl->m_create(g_BE_Dev, 0x100, 0x100, 1, 1, 0x15, 0, &m_64, 0);
    g_BE_Hr = hr;
    if (hr >= 0) {
        m_60 = m_64;
        return 0;
    }
    return hr;
}

// FUNCTION: SpinTires.exe 0x00b046e0 ?Create@HolderD@exe_be@@QAEHXZ size=72
// RELOC: 0x1 DIR32 _g_BE_Dev
// RELOC: 0x2a DIR32 _g_BE_Hr
s32 HolderD::Create() {
    s32 hr = g_BE_Dev->m_vtbl->m_create(g_BE_Dev, 0x100, 0x200, 1, 1, 0x15, 0, &m_08, 0);
    g_BE_Hr = hr;
    if (hr >= 0) {
        m_64 = m_08;
        m_bc = m_08;
        m_114 = m_08;
        return 0;
    }
    return hr;
}

// FUNCTION: SpinTires.exe 0x00b0dd00 ?Update@HolderE@exe_be@@QAEXXZ size=56
// RELOC: 0x8 DIR32 _g_BE_Thresh
void HolderE::Update() {
    if (!(m_2c0 > g_BE_Thresh)) {
        SubFlag* p = m_120->m_04;
        if ((p->m_3fc & 1) == 0) {
            p->m_3cc = 1;
        }
        m_2c0 = 1.0f;
    }
}

// FUNCTION: SpinTires.exe 0x00b0fb20 ?Dtor@DtorObj@exe_be@@QAEXXZ size=11
// RELOC: 0x2 DIR32 _g_BE_Vtbl_0bb0
// RELOC: 0x7 REL32 _FUN_00a84440
void DtorObj::Dtor() {
    m_vtbl = &g_BE_Vtbl_0bb0;
    FUN_00a84440(this);
}

// FUNCTION: SpinTires.exe 0x00b1ac70 ?Different@exe_be@@YI_NPAURecBE@1@0@Z size=176
bool __fastcall Different(RecBE* p, RecBE* q) {
    if (q->m_f00 != p->m_f00) {
        return true;
    }
    if (q->m_b0c == 0 || p->m_b0c == 0) {
        if (q->m_u08 != p->m_u08) {
            return true;
        }
        if (q->m_u04 != p->m_u04) {
            return true;
        }
    }
    if (q->m_b0c != p->m_b0c) {
        return true;
    }
    if (q->m_f10 != p->m_f10) {
        return true;
    }
    if (q->m_f14 != p->m_f14) {
        return true;
    }
    if (q->m_b18 != p->m_b18) {
        return true;
    }
    if (q->m_b19 != p->m_b19) {
        return true;
    }
    if (q->m_b1a != p->m_b1a) {
        return true;
    }
    if (q->m_b1b != p->m_b1b) {
        return true;
    }
    if (q->m_b1c != p->m_b1c) {
        return true;
    }
    if (q->m_u20 != p->m_u20) {
        return true;
    }
    if (q->m_u24 != p->m_u24) {
        return true;
    }
    if (q->m_u28 != p->m_u28) {
        return true;
    }
    if (q->m_u2c != p->m_u2c) {
        return true;
    }
    if (q->m_b30 != p->m_b30) {
        return true;
    }
    if (q->m_u34 != p->m_u34) {
        return true;
    }
    return false;
}

// Residue: prologue ordering only. The target materialises the callee-saved
// pushes and `mov ebp, [esp+0xc]` (the container) before `test eax, eax` on
// `out`; this single-TU build shrink-wraps them below that test. Same
// /LTCG prologue-hoist wall as the WideCopier family.
// FUNCTION: SpinTires.exe 0x00b04aa0 ?Find@exe_be@@YA_NPAUContainerBE@1@AAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAH_N@Z size=234
bool __cdecl Find(ContainerBE* c, std::string& name, int* out, bool alt) {
    if (out) {
        *out = -1;
    }
    for (u32 i = 0; i < c->m_items.size(); ++i) {
        ElemBE* e = c->m_items[i];
        bool hit;
        if (alt) {
            const char* nm = name.c_str();
            hit = e->m_nameA == nm || e->m_nameB == nm;
        } else {
            hit = e->m_nameA.c_str() == name;
        }
        if (hit) {
            if (out) {
                *out = i;
            }
            return true;
        }
    }
    return false;
}

template s32 __fastcall WideCopier<0>::Copy(u32, wchar_t*, u32*, const wchar_t*, u32);
template s32 __fastcall WideCopier<1>::Copy(u32, wchar_t*, u32*, const wchar_t*, u32);
template s32 __fastcall WideCopier<2>::Copy(u32, wchar_t*, u32*, const wchar_t*, u32);
template s32 __fastcall WideCopier<3>::Copy(u32, wchar_t*, u32*, const wchar_t*, u32);
template s32 __fastcall WideCopier<4>::Copy(u32, wchar_t*, u32*, const wchar_t*, u32);

} // namespace exe_be

// ---------------------------------------------------------------------------
// Near-matches and blockers (0x00b00000..0x00b1ffff, 145 indexed functions).
//
// Near-match:
//   0x00b04aa0 (Find, 234 B, 91.8%)  Base size now equals the target (234 B)
//     and the loop body, register allocation (i=ebx, element=esi, name c_str
//     in edi, container=ebp, no spill) and both compare paths are exact. The
//     only residue is prologue ordering: the target materialises the
//     callee-saved pushes and `mov ebp,[esp+0xc]` before `test eax,eax` on
//     `out`, while single-TU MSVC 9 shrink-wraps the prologue below that test
//     (`test eax,eax; je; mov [eax],-1; push ebx; push ebp; ...`). First
//     differing instruction: `push ebx` (target) vs `test eax,eax` (base) at
//     offset 4. The three `call [__imp_...]` lines the differ also flags are
//     byte-identical `ff 15` + DIR32 relocations to the same imports.
//   WideCopier family (5x, 85 B, 90.0%): same prologue-hoist wall - the
//     target hoists the src/max loads between the pushes, this build sinks
//     them below the first `test ecx, ecx`. Source shapes tried: break-form,
//     for-loop, guarded do/while, hoisted locals - all regress (66-88%).
//
// LTCG custom-register blockers (inputs read before any write; no standard
// C++ ABI can express them in single-TU .obj mode - see docs/walls.md #5):
//   0x00b001c0 0x00b047b0 0x00b0dbb0 0x00b1ad80 0x00b1ecf0 (62 B, identical)
//       ecx=count, edx=src, edi=out.  First differing instruction: `mov
//       [edi],esi` (out pointer is a live-in EDI).
//   0x00b00200 0x00b1adc0 0x00b1ed30 (49 B, identical): __fastcall wrapper
//       that passes the out pointer to the helper above in EDI.
//   0x00b16e80 0x00b1ec80 (11 B, identical): `push eax; call [__imp__time64]`
//       - the time_t* argument arrives in EAX.
//   0x00b0db40: eax=this (`mov ecx,[eax+0x1a4]`).
//   0x00b16e60 0x00b16e90: eax=this.
//   0x00b16eb0: eax=this, ecx=source vector.
//   0x00b16ee0: eax=sret output pointer (`mov [eax]` before any write).
//   0x00b05fe0 0x00b06050: eax input.
//   0x00b0dd00 is MATCH; the rest of the range is dominated by large
//   /GL + /LTCG class destructors whose callees take their `this` in
//   eax/esi/edi (e.g. 0x00b1df20 eax=this, 0x00b1ef30 esi=this, 0x00a4e090
//   eax+edi), so they are not annotated.
// ---------------------------------------------------------------------------
