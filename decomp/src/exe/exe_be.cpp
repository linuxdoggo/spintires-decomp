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
// Wave 34 wall (LTCG register-coloring, 5x85B, 90.0%): first differing insn
// target `mov ebx,[esp+0xc]` (src) vs base `<nop>`; target `mov ebp,[esp+0x14]`
// (max) vs base `mov ebp,[esp+0x1c]` (copied). 70+ source shapes, /Os and
// #pragma optimize("s"/"t"/"g", off) cannot rotate C2's colors to
// ebx=src, ebp=max, esi=char, edi=copied.
// FUNCTION: SpinTires.exe 0x00b00160 ?Copy@?$WideCopier@$00@exe_be@@SIHIPA_WPAIPB_WI@Z size=85
// Wave 34 wall (LTCG register-coloring, 5x85B, 90.0%): first differing insn
// target `mov ebx,[esp+0xc]` (src) vs base `<nop>`; target `mov ebp,[esp+0x14]`
// (max) vs base `mov ebp,[esp+0x1c]` (copied). 70+ source shapes, /Os and
// #pragma optimize("s"/"t"/"g", off) cannot rotate C2's colors to
// ebx=src, ebp=max, esi=char, edi=copied.
// FUNCTION: SpinTires.exe 0x00b04750 ?Copy@?$WideCopier@$01@exe_be@@SIHIPA_WPAIPB_WI@Z size=85
// Wave 34 wall (LTCG register-coloring, 5x85B, 90.0%): first differing insn
// target `mov ebx,[esp+0xc]` (src) vs base `<nop>`; target `mov ebp,[esp+0x14]`
// (max) vs base `mov ebp,[esp+0x1c]` (copied). 70+ source shapes, /Os and
// #pragma optimize("s"/"t"/"g", off) cannot rotate C2's colors to
// ebx=src, ebp=max, esi=char, edi=copied.
// FUNCTION: SpinTires.exe 0x00b0db50 ?Copy@?$WideCopier@$02@exe_be@@SIHIPA_WPAIPB_WI@Z size=85
// Wave 34 wall (LTCG register-coloring, 5x85B, 90.0%): first differing insn
// target `mov ebx,[esp+0xc]` (src) vs base `<nop>`; target `mov ebp,[esp+0x14]`
// (max) vs base `mov ebp,[esp+0x1c]` (copied). 70+ source shapes, /Os and
// #pragma optimize("s"/"t"/"g", off) cannot rotate C2's colors to
// ebx=src, ebp=max, esi=char, edi=copied.
// FUNCTION: SpinTires.exe 0x00b1ad20 ?Copy@?$WideCopier@$03@exe_be@@SIHIPA_WPAIPB_WI@Z size=85
// Wave 34 wall (LTCG register-coloring, 5x85B, 90.0%): first differing insn
// target `mov ebx,[esp+0xc]` (src) vs base `<nop>`; target `mov ebp,[esp+0x14]`
// (max) vs base `mov ebp,[esp+0x1c]` (copied). 70+ source shapes, /Os and
// #pragma optimize("s"/"t"/"g", off) cannot rotate C2's colors to
// ebx=src, ebp=max, esi=char, edi=copied.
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

// Wave 34 CRACK (97.5% -> 100.0% direct diff): `FUN_00a84440` is an LTCG
// custom-ABI helper taking `this` in ECX with no stack args, so calling it as
// a parameterless `__cdecl` function (`extern "C" void __cdecl FUN_00a84440();`)
// emits `jmp _FUN_00a84440` with the exact target reloc symbol (was
// `@FUN_00a84440@4` from the `__fastcall(void*)` declaration).
// FUNCTION: SpinTires.exe 0x00b0fb20 ?Dtor@DtorObj@exe_be@@QAEXXZ size=11
// RELOC: 0x2 DIR32 _g_BE_Vtbl_0bb0
// RELOC: 0x7 REL32 _FUN_00a84440
void DtorObj::Dtor() {
    m_vtbl = &g_BE_Vtbl_0bb0;
    FUN_00a84440();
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
// RELOC: 0x75 DIR32 __imp_??$?8DU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA_NABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@PBD@Z
// RELOC: 0x8a DIR32 __imp_??$?8DU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA_NABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@PBD@Z
// RELOC: 0xaf DIR32 __imp_??$?8DU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA_NPBDABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@@Z
bool __cdecl Find(ContainerBE* c, std::string& name, int* out, bool alt) {
    if (out) {
        *out = -1;
    }
    u32 i = 0;
    if (c->m_items.size() != 0) {
        do {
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
            ++i;
        } while (i < c->m_items.size());
    }
    return false;
}

// FUNCTION: SpinTires.exe 0x00b170c0 ?UpdateBE@exe_be@@YGXPAUPosBE@1@@Z size=219
// RELOC: 0x6 REL32 _FUN_0043e730
// RELOC: 0x15 DIR32 _g_BE_DefPos
// RELOC: 0x2d DIR32 _g_BE_DefPos addend=4
// RELOC: 0x3f DIR32 _g_BE_DefPos addend=8
// RELOC: 0x59 DIR32 _g_BE_CmpX
// RELOC: 0x5f DIR32 _g_BE_Scale
// RELOC: 0x73 DIR32 _g_BE_CmpY
// RELOC: 0x7f DIR32 _g_BE_CmpZ
// RELOC: 0xb0 REL32 _D3DXMatrixMultiply@12
// RELOC: 0xb6 DIR32 _g_BE_Cmd
// RELOC: 0xcc REL32 ?Apply@UpdBE@exe_be@@QAEXPAUMat44BE@2@PAUVec3BE@2@HM@Z
void __stdcall UpdateBE(PosBE* p) {
    SubBE* s = (*FUN_0043e730())->m_28;
    Vec3BE* pos = &p->m_48;
    if (pos->x != g_BE_DefPos.x || pos->y != g_BE_DefPos.y || pos->z != g_BE_DefPos.z) {
        Vec3BE scale;
        scale.x = g_BE_CmpX * g_BE_Scale;
        scale.y = g_BE_Scale * g_BE_CmpY;
        scale.z = g_BE_Scale * g_BE_CmpZ;
        Vec3BE d;
        d.x = pos->x - scale.x;
        d.y = pos->y - scale.y;
        d.z = pos->z - scale.z;
        if (s->m_c0.m_state == -1) {
            D3DXMatrixMultiply(&s->m_c0.m_mat, &s->m_00, &s->m_40);
        }
        reinterpret_cast<UpdBE*>(pos)->Apply(&s->m_c0.m_mat, &d, 0x10ffffff, g_BE_Cmd);
    }
}

// Frontier body 0x00b0b070 (1192 B, 32.9% near-match): genuine reconstruction
// with recovered callees and asserted MSVC 9.0 STL layouts; residue is
// LTCG-ABI (outlined __stdcall vector ctor at 0x0043dee0) + EH-cleanup
// inlining (target inlines vector::_Tidy with byte EH states, single-TU
// cl.exe emits __unwindfunclet calls to the outlined vector destructor).
// See the frontier note at the bottom of this file.
// FUNCTION: SpinTires.exe 0x00b0b070 ?LookupBE@exe_be@@YAHPAUCtxBE@1@PAV?$vector@URec5C@exe_be@@V?$allocator@URec5C@exe_be@@@std@@@std@@HH@Z size=1192
// RELOC: 0x3 DIR32 __ehhandler$?LookupBE@exe_be@@YAHPAUCtxBE@1@PAV?$vector@URec5C@exe_be@@V?$allocator@URec5C@exe_be@@@std@@@std@@HH@Z
// RELOC: 0x25a DIR32 _g_BE_DeltaInit
// RELOC: 0x56 REL32 _FUN_00b082d0
// RELOC: 0x39a REL32 _FUN_00aeb7c0@20
// RELOC: 0xd9 DIR32 __imp_??$?8DU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA_NABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@0@Z
int __cdecl LookupBE(CtxBE* ctx, std::vector<Rec5C>* candidates, int arg3, int arg4) {
    std::vector<Rec5C> found;
    FUN_00b082d0(&found, ctx->m_08->m_2e0.c_str());
    for (size_t i = 0; i < candidates->size(); ++i) {
        Rec5C& cand = (*candidates)[i];
        for (size_t j = 0; j < found.size(); ++j) {
            Rec5C& item = found[j];
            if (item.m_name == cand.m_name) {
                float block[16];
                memcpy(block, g_BE_DeltaInit, sizeof(block));
                const char* extra = 0;
                if (!item.m_extra.empty()) {
                    extra = item.m_extra.c_str();
                }
                block[12] = item.m_x - cand.m_x;
                block[13] = item.m_y - cand.m_y;
                block[14] = item.m_z - cand.m_z;
                return FUN_00aeb7c0(ctx, arg4, &block[2], extra, &item.m_tags);
            }
        }
    }
    ctx->m_e4 = 0.0f;
    return 0;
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
// Frontier large body (recovered from callee epilogues + pseudocode):
//   0x00b0b070 (LookupBE, real 1192 B, functions.tsv truncates at 1171,
//   32.9% near-match). Control-model name lookup over two MSVC 9.0
//   std::vector<Rec5C> instances (0x5C-byte record: two std::string at
//   +0x00/+0x1C, float triple +0x38..+0x40, std::vector<std::string>
//   m_tags at +0x44; std::vector keeps _Myfirst/_Mylast/_Myend at
//   +0x0C/+0x10/+0x14 and its secure-iterator proxy at +0x00, sizeof 0x18;
//   std::string is 0x1C with _Bx at +0x04 and _Myres at +0x18).
//   Recovered callee signatures (all standard ABI, epilogue-verified):
//     - 0x0043dee0 `void __stdcall(void*)` (ret 4): LTCG-outlined
//       std::vector<Rec5C> default ctor / _Buy(0) (allocates proxy via
//       operator new(4), zeroes _Myfirst/_Mylast/_Myend).
//     - 0x00b082d0 `void __cdecl(void*, const char*)` (ret): populates the
//       local vector from the name string at ctx->m_08->m_2e0.
//     - 0x00aeb7c0 `int __stdcall(CtxBE*, int, const float*, const char*,
//       std::vector<std::string>*)` (ret 0x14): dispatch on a name hit.
//     - 0x00593f9a `void __cdecl(void*)`: direct thunk to MSVCR90
//       operator delete; _invalid_parameter_noinfo comes from MSVC 9.0's
//       checked std::vector::operator[]; std::operator== and
//       std::basic_string::~basic_string come straight from MSVCP90 imports.
//   Unit flags: /EHa /GS- (the /EHa EH-frame prologue matches target
//   byte-for-byte; /GS would add a security cookie absent in the target).
//   Six RELOC pins: EH handler immediate, g_BE_DeltaInit (0x00cb4360),
//   _FUN_00b082d0, _FUN_00aeb7c0@20 and the __imp_??$?8 operator== import.
//   Wall classification (class 5 LTCG-ABI + class 6 FP/frame/EH convention,
//   followed by class 2 inline/call-set and class 4 register/schedule residue):
//     - First differing instruction at offset 0x09: target `sub esp,0x6c`
//       vs base `sub esp,0x60` (LTCG-inlined `_Tidy()` widens the frame by
//       12 bytes and shifts every [esp+...] reference by 8).
//     - Next at offset 0x21: target `lea eax,[esp+0x1c]; push eax;
//       call FUN_0043dee0` (__stdcall out-of-line vector ctor) vs base
//       `lea ecx,[esp+0x18]; call ??0?$vector@URec5C...` (__thiscall inline
//       ctor). MSVC 9.0 cannot declare a real __stdcall constructor (an
//       extern `__stdcall S()` compiles the caller to `push eax; call` but
//       the generated ctor body still reads `this` from ECX), so no clean
//       C++ expression exists for this LTCG-ABI rewrite.
//     - Bulk of the 694-byte size gap: target inlines `vector::_Tidy()`
//       twice with byte EH states (`mov byte ptr [esp+0x84],0x8/0x6/0x5`
//       and `0x4/0x2/0x1`) and calls the `operator_delete` thunk directly
//       (`e8 FUN_00593f9a`); single-TU cl.exe emits `__unwindfunclet`
//       calls to outlined `??1?$vector...` and indirect IAT
//       `call [__imp_??3@YAXPAX@Z]`. Tried explicit inline ~RecVec() with
//       raw vector fields (7.2%), /EHsc (9.0%), /GS- + /EHa (32.9% with
//       RELOC pins); no single-TU source reaches the target's EH shape.
//
// Near-match:
//   0x00b170c0 (UpdateBE, 219 B, 94.5%)  Every arithmetic block is exact: the
//     three position compares against the -1 sentinel vector, the
//     scale/delta x87 sequence, the D3DXMatrixMultiply guard and the
//     renderer call. Residue is LTCG-ABI + push sinking:
//       - target `add esp,0x10` after `call FUN_00a90c20` vs base `<nop>`:
//         the source models the callee as a __thiscall member (callee-clean),
//         while /LTCG rewrote it caller-clean (see docs/walls.md #5).
//       - target `push edi` in the entry prologue vs base pushing it inside
//         the guarded block (so `mov esi,[esp+0x24]` vs `[esp+0x20]` and the
//         `jnp` displacement differ by 2).
//   0x00b04aa0 (Find, 234 B, 92.2%)  Loop as `i = 0; if (size != 0) do { ...
//     ++i; } while (i < size);` (the shape the Hex-Rays pseudocode shows).
//     The loop body, register allocation (i=ebx, element=esi, name c_str in
//     edi, container=ebp, no spill), both compare paths and the bottom
//     condition are exact. The only residue is prologue ordering: the target
//     materialises the callee-saved pushes and `mov ebp,[esp+0xc]` before
//     `test eax,eax` on `out`, while single-TU MSVC 9 shrink-wraps the
//     prologue below that test (`test eax,eax; je; mov [eax],-1; push ebx;
//     push ebp; ...`). First differing instruction: `push ebx` (target) vs
//     `test eax,eax` (base) at offset 4. The three std::operator== IAT calls
//     get explicit RELOC pins because decomp_extract's auto symbol is
//     `__imp_` + name while the COFF import symbol is `__imp_` + mangled
//     name (an extra `_` for `??$` mangled names only).
//   Find (wave 34 re-test): `u32 count = c->m_items.size() / 4; if (count != 0)`
//     regressed to 84.5% (250 B) by keeping count in a stack slot; restored.
//   WideCopier family (5x, 85 B, 90.0%): same prologue-hoist wall - the
//     target hoists the src/max loads between the pushes (`push ebx; mov
//     ebx,[esp+0xc]; push ebp; mov ebp,[esp+0x14]`), this build sinks them
//     below the first `test ecx, ecx`. Source shapes tried: break-form,
//     for-loop, guarded do/while, hoisted locals, /Os pragma - all regress
//     or stay at 90%.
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
