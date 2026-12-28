#include "exe/exe_bf.h"

#include <math.h>

// ---------------------------------------------------------------------------
// Empty stdcall stub with one stack argument: only `ret 4`.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00b39d90 _FUN_00b39d90@4 size=3
extern "C" void __stdcall FUN_00b39d90(int unused) {}

// ---------------------------------------------------------------------------
// Tail-call thunk: forwards to 0x00b2f760 without touching the stack.
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_00b2f760();

// FUNCTION: SpinTires.exe 0x00b30e00 _FUN_00b30e00 size=5
// RELOC: 0x1 REL32 _FUN_00b2f760
extern "C" void __cdecl FUN_00b30e00() {
    FUN_00b2f760();
}

// ---------------------------------------------------------------------------
// Global teardown helper (0x00b33c80) and a one-argument wrapper around it.
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_00b33c80();

// FUNCTION: SpinTires.exe 0x00b33e30 _FUN_00b33e30@4 size=8
// RELOC: 0x1 REL32 _FUN_00b33c80
extern "C" void __stdcall FUN_00b33e30(int unused) {
    FUN_00b33c80();
}

// ---------------------------------------------------------------------------
// Accessor chain through the global pointer at 0x00ccc4ac.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00b39d20 _FUN_00b39d20 size=12
// RELOC: 0x1 DIR32 _g_BF_pCCC4AC
extern "C" int __cdecl FUN_00b39d20() {
    return g_BF_pCCC4AC->m_ptr04->m_value;
}

// ---------------------------------------------------------------------------
// Debug-print wrappers: one pushes a formatted value, the other picks one of
// two format strings depending on whether the argument string is empty.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00b3a800 _FUN_00b3a800@4 size=23
// RELOC: 0x8 DIR32 _g_BF_00c44634
// RELOC: 0xd REL32 _FUN_00a93890
extern "C" void __stdcall FUN_00b3a800(s32* value) {
    FUN_00a93890(reinterpret_cast<const char*>(&g_BF_00c44634), *value);
}

// FUNCTION: SpinTires.exe 0x00b3a820 _FUN_00b3a820@4 size=39
// RELOC: 0xa DIR32 _g_BF_00c445e4
// RELOC: 0xf REL32 _FUN_00a93890
// RELOC: 0x1a DIR32 _g_BF_00c4460c
// RELOC: 0x1f REL32 _FUN_00a93890
extern "C" void __stdcall FUN_00b3a820(const char* text) {
    if (*text != 0) {
        FUN_00a93890(reinterpret_cast<const char*>(&g_BF_00c445e4));
    } else {
        FUN_00a93890(reinterpret_cast<const char*>(&g_BF_00c4460c));
    }
}

// ---------------------------------------------------------------------------
// float sqrt wrapper: the CRT x87 sqrt helper fed from an 8-byte-aligned
// double temporary (hence the `and esp,-8` frame), result rounded back to
// float through [esp+4].
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00b33d90 _FUN_00b33d90 size=29
// RELOC: 0xd REL32 __CIsqrt
extern "C" float __cdecl FUN_00b33d90(float x) {
    __declspec(align(8)) double d = (double)x;
    return (float)sqrt(d);
}

// ---------------------------------------------------------------------------
// Steam init/teardown helpers around the object at 0x00ccc4ac and the
// pointer-of-interest at *0x00ccf03c (reached via the 0x0043e730 getter).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00b33db0 _FUN_00b33db0 size=52
// RELOC: 0x2 DIR32 _g_BF_pCCC4AC
// RELOC: 0xa REL32 _FUN_0043e730
// RELOC: 0x24 DIR32 _g_BF_00ccc477
extern "C" int __cdecl FUN_00b33db0() {
    if (g_BF_pCCC4AC == 0) {
        return 0;
    }
    exe_bf::BfObj* obj = *reinterpret_cast<exe_bf::BfObj**>(FUN_0043e730());
    if (obj->m_flag8b == 0 || obj->m_flag89 == 0 || g_BF_00ccc477 == 0) {
        return 0;
    }
    return 1;
}

// FUNCTION: SpinTires.exe 0x00b33df0 _FUN_00b33df0 size=54
// RELOC: 0x2 DIR32 _g_BF_pCCC4AC
// RELOC: 0xa REL32 _FUN_0043e730
// RELOC: 0x24 DIR32 __imp__SteamUserStats@0
extern "C" void __cdecl FUN_00b33df0() {
    if (g_BF_pCCC4AC == 0) {
        return;
    }
    exe_bf::BfObj* obj = *reinterpret_cast<exe_bf::BfObj**>(FUN_0043e730());
    if (obj->m_flag8b == 0 || obj->m_flag89 == 0) {
        return;
    }
    void* stats = SteamUserStats();
    if (stats == 0) {
        return;
    }
    void** vt = *reinterpret_cast<void***>(stats);
    reinterpret_cast<void(__thiscall*)(void*)>(vt[10])(stats);
}

// FUNCTION: SpinTires.exe 0x00b33fe0 _FUN_00b33fe0 size=51
// RELOC: 0x2 DIR32 _g_BF_pCCC4AC
// RELOC: 0xa REL32 _FUN_0043e730
// RELOC: 0x24 DIR32 _g_BF_00ccc477
// RELOC: 0x2d DIR32 _g_BF_00caab7b
extern "C" void __cdecl FUN_00b33fe0() {
    if (g_BF_pCCC4AC == 0) {
        return;
    }
    exe_bf::BfObj* obj = *reinterpret_cast<exe_bf::BfObj**>(FUN_0043e730());
    if (obj->m_flag8b == 0 || obj->m_flag89 == 0 || g_BF_00ccc477 == 0) {
        return;
    }
    g_BF_00caab7b = 1;
}

// ---------------------------------------------------------------------------
// Steam overlay init: prints a banner, creates the window and sends it
// WM_CLOSE once (guarded by a byte flag).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00b3a8b0 _FUN_00b3a8b0@4 size=50
// RELOC: 0x2 DIR32 _g_BF_00ccf0a9
// RELOC: 0xa DIR32 _g_BF_00c4455c
// RELOC: 0xf REL32 _FUN_00a93890
// RELOC: 0x1d REL32 _FUN_00a44860
// RELOC: 0x24 DIR32 __imp__SendMessageW@16
// RELOC: 0x2a DIR32 _g_BF_00ccf0a9
extern "C" void __stdcall FUN_00b3a8b0(int unused) {
    if (g_BF_00ccf0a9 != 0) {
        return;
    }
    FUN_00a93890(reinterpret_cast<const char*>(&g_BF_00c4455c));
    SendMessageW(reinterpret_cast<void*>(FUN_00a44860()), 0x10, 1, 0);
    g_BF_00ccf0a9 = 1;
}

// ---------------------------------------------------------------------------
// Walks the two parallel 0x68-byte record arrays of the application object
// (three records each) and finalizes every record.
// ---------------------------------------------------------------------------

extern "C" void __stdcall FUN_00b41870(void* record);

// Wave 34 wall (register/schedule, 75B, 99.6%): first differing byte is the
// SIB at 0x14, target `8d 8c 06` (`lea ecx,[esi+eax+0x274]`, base=i/index=ptr)
// vs base `8d 8c 30` (`lea ecx,[eax+esi+0x274]`, base=ptr/index=i). 20+ legal
// pointer/integer spellings (including pointer-typed loop counters) all emit
// SIB 0x30; C2 always puts the loaded pointer in the base slot. LTCG lea
// operand-swap residue, not forced.
// FUNCTION: SpinTires.exe 0x00b3a3e0 _FUN_00b3a3e0 size=75
// RELOC: 0x4 DIR32 _g_BF_pCCC4AC
// RELOC: 0x1b REL32 _FUN_00b41870@4
// RELOC: 0x39 REL32 _FUN_00b41870@4
extern "C" void __cdecl FUN_00b3a3e0() {
    exe_bf::BfObj* obj = g_BF_pCCC4AC;
    if (obj->m_data != 0) {
        for (u32 i = 0; i < 0x138; i += 0x68) {
            FUN_00b41870(i + (reinterpret_cast<u8*>(obj->m_data) + 0x274));
        }
    } else {
        for (u32 i = 0; i < 0x138; i += 0x68) {
            FUN_00b41870(reinterpret_cast<u8*>(obj->m_ptr04) + 8 + i);
        }
    }
}

// ---------------------------------------------------------------------------
// Queries the Steam networking interface and forwards a two-int record to
// its virtual method at vtable slot 3.
// ---------------------------------------------------------------------------

struct SteamNetVt {
    void* m_pad00[3];
    void(__thiscall* m_method)(void*, __int64);  // +0x0c
};
struct SteamNet {
    SteamNetVt* m_vt;  // +0x00
};
struct Int64Holder {
    __int64 m_value;  // +0x00
};

// FUNCTION: SpinTires.exe 0x00b39da0 _FUN_00b39da0@4 size=40
// RELOC: 0xa DIR32 __imp__SteamNetworking@0
extern "C" void __stdcall FUN_00b39da0(Int64Holder* holder) {
    __declspec(align(8)) int unused = 0;
    SteamNet* net = reinterpret_cast<SteamNet*>(SteamNetworking());
    net->m_vt->m_method(net, holder->m_value + unused);
}

// ---------------------------------------------------------------------------
// Steam user-info dump: compares the Steam user id against a record and
// prints either the display name or the id fields.
// ---------------------------------------------------------------------------

// Residue: target `push ecx` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b34690 _FUN_00b34690@4 size=110
// RELOC: 0x4 DIR32 __imp__SteamUtils@0
// RELOC: 0x21 REL32 _FUN_0043e730
// RELOC: 0x3f DIR32 _g_BF_00c43920
// RELOC: 0x44 REL32 _FUN_00a93890
// RELOC: 0x5d DIR32 _g_BF_00c43948
// RELOC: 0x62 REL32 _FUN_00a93890
extern "C" void __stdcall FUN_00b34690(exe_bf::BfInfo* info) {
    int zero = 0;
    void* utils = SteamUtils();
    void** vt = *reinterpret_cast<void***>(utils);
    int id = reinterpret_cast<int(__thiscall*)(void*)>(vt[9])(utils);
    if (id != info->m_id) {
        return;
    }
    if (info->m_zero != zero) {
        return;
    }
    exe_bf::BfObj* obj = *reinterpret_cast<exe_bf::BfObj**>(FUN_0043e730());
    if (obj->m_flag89 == 0) {
        return;
    }
    if (info->m_field90 == 0) {
        FUN_00a93890(reinterpret_cast<const char*>(&g_BF_00c43920), info->m_name);
    } else {
        FUN_00a93890(reinterpret_cast<const char*>(&g_BF_00c43948), info->m_name, info->m_field8c, info->m_field90);
    }
}

// ---------------------------------------------------------------------------
// Closes the window / releases the interface guarded by the object reached
// through the 0x00414c10 getter.
// ---------------------------------------------------------------------------

// Residue (register/schedule, 87.0%): the explicit `if (sub != 0)` guard keeps
// the derived BfSub pointer and reproduces `add ecx,-0x28` / `[ecx+0x38]`;
// first differing instruction is target `cmp dword ptr [eax], 0x0 / je` vs base
// `<nop>` (redundant outer null test eliminated in single-TU), followed by
// target `jmp; xor ecx,ecx` vs base `je` after the downcast.
// FUNCTION: SpinTires.exe 0x00b2c3e0 _FUN_00b2c3e0@8 size=79
// RELOC: 0x1 REL32 _FUN_00414c10
// RELOC: 0x3f REL32 _FUN_00a44860
// RELOC: 0x46 DIR32 __imp__SendMessageW@16
extern "C" u8 __stdcall FUN_00b2c3e0(int mode, int unused) {
    exe_bf::BfBase** pp = reinterpret_cast<exe_bf::BfBase**>(FUN_00414c10());
    if (*pp != 0) {
        exe_bf::BfSub* sub = static_cast<exe_bf::BfSub*>(*pp);
        if (sub != 0) {
            sub->m_field38 = 0;
            if (mode == 1) {
                exe_bf::BfSub* sub2 = static_cast<exe_bf::BfSub*>(*pp);
                sub2->m_flag30 = 1;
                SendMessageW(reinterpret_cast<void*>(FUN_00a44860()), 0x10, 1, 0);
            }
        }
    }
    return 0;
}

// Wave 34 wall (LTCG DSE, 90.1%): same derived-pointer shape as 0x00b2c3e0;
// first differing instruction target `cmp dword ptr [eax], 0x0 / je` vs base
// `<nop>` (LTCG-retained outer null test). Seven non-CSE view spellings,
// union type-punning and memcpy loads all fold to one load under C2 /O2.
// FUNCTION: SpinTires.exe 0x00b2c370 _FUN_00b2c370@8 size=103
// RELOC: 0x1 REL32 _FUN_00414c10
// RELOC: 0x38 REL32 _FUN_0043e730
extern "C" u8 __stdcall FUN_00b2c370(int mode, int unused) {
    exe_bf::BfBase** pp = reinterpret_cast<exe_bf::BfBase**>(FUN_00414c10());
    if (*pp != 0) {
        exe_bf::BfSub* sub = static_cast<exe_bf::BfSub*>(*pp);
        if (sub != 0) {
            sub->m_field38 = 0;
            if (mode == 1) {
                exe_bf::BfSub* sub2 = static_cast<exe_bf::BfSub*>(*pp);
                sub2->m_flag30 = 1;
                exe_bf::BfObj* obj = *reinterpret_cast<exe_bf::BfObj**>(FUN_0043e730());
                obj->m_flag40 = 1;
                obj->m_flag41 = 0;
                if (obj->m_ptr3c != 0) {
                    void** vt = *reinterpret_cast<void***>(obj->m_ptr3c);
                    reinterpret_cast<void(__thiscall*)(void*, int)>(vt[0])(obj->m_ptr3c, 1);
                    obj->m_ptr3c = 0;
                }
            }
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Finalizes the global object reached through 0x004746c0 when its state is 3.
// ---------------------------------------------------------------------------

// The object is registered with a global registry; 0x00b23db0 (__stdcall,
// takes the record on the stack) does the teardown.
extern "C" void** __cdecl FUN_004746c0();
extern "C" void __stdcall FUN_00b23db0(void* record);

// Residue: target keeps the outer `cmp dword ptr [eax], 0x0 / je` and the
// downcast's own null-check merge (`test eax,eax / je / add eax,-0x28 / jmp /
// xor eax,eax`); base forwards the outer compare into the cast and drops the
// merge (optimizer/register-schedule class).
// FUNCTION: SpinTires.exe 0x00b29f80 _FUN_00b29f80 size=38
// RELOC: 0x1 REL32 _FUN_004746c0
// RELOC: 0x21 REL32 _FUN_00b23db0@4
extern "C" void __cdecl FUN_00b29f80() {
    exe_bf::BfBase** pp = reinterpret_cast<exe_bf::BfBase**>(FUN_004746c0());
    if (*pp != 0) {
        exe_bf::BfSub* sub = static_cast<exe_bf::BfSub*>(*pp);
        if (sub->m_state0c == 3) {
            FUN_00b23db0(sub);
        }
    }
}

// ---------------------------------------------------------------------------
// Distance test: |a - b| <= (c - 1) * scale.
// ---------------------------------------------------------------------------

extern "C" float __cdecl FUN_004041b0(float x);

// FUNCTION: SpinTires.exe 0x00b3a390 _FUN_00b3a390 size=68
// RELOC: 0x15 REL32 _FUN_004041b0
// RELOC: 0x26 DIR32 _g_BF_00c571a0
extern "C" int __cdecl FUN_00b3a390(float a, float b, float c) {
    float d = a - b;
    if (FUN_004041b0(d) <= (float)((1.0f - c) * g_BF_00c571a0)) {
        return 1;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Two more guarded global flags in the same family as 0x00b33fe0.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00b33f60 _FUN_00b33f60 size=60
// RELOC: 0x2 DIR32 _g_BF_pCCC4AC
// RELOC: 0xa REL32 _FUN_0043e730
// RELOC: 0x24 DIR32 _g_BF_00ccc477
// RELOC: 0x2d DIR32 _g_BF_00cb2540
// RELOC: 0x36 DIR32 _g_BF_00caab82
extern "C" void __cdecl FUN_00b33f60() {
    if (g_BF_pCCC4AC == 0) {
        return;
    }
    exe_bf::BfObj* obj = *reinterpret_cast<exe_bf::BfObj**>(FUN_0043e730());
    if (obj->m_flag8b == 0 || obj->m_flag89 == 0 || g_BF_00ccc477 == 0 || g_BF_00cb2540 != 0) {
        return;
    }
    g_BF_00caab82 = 1;
}

// FUNCTION: SpinTires.exe 0x00b33fa0 _FUN_00b33fa0 size=61
// RELOC: 0x2 DIR32 _g_BF_pCCC4AC
// RELOC: 0xa REL32 _FUN_0043e730
// RELOC: 0x24 DIR32 _g_BF_00ccc477
// RELOC: 0x2d DIR32 _g_BF_00cb18c0
// RELOC: 0x38 DIR32 _g_BF_00cb36b0
extern "C" void __cdecl FUN_00b33fa0() {
    if (g_BF_pCCC4AC == 0) {
        return;
    }
    exe_bf::BfObj* obj = *reinterpret_cast<exe_bf::BfObj**>(FUN_0043e730());
    if (obj->m_flag8b == 0 || obj->m_flag89 == 0 || g_BF_00ccc477 == 0 || g_BF_00cb18c0 != 0) {
        return;
    }
    g_BF_00cb36b0 = 0.0f;
}

// ---------------------------------------------------------------------------
// Bounded wide-character copy with truncation report. Six byte-identical
// copies exist (/OPT:ICF fold of one template): modelled as one template with
// six explicit instantiations.
// ---------------------------------------------------------------------------

// Wave 34 wall (LTCG register-coloring, 6x85B, 90.0%): first differing insn
// target `mov ebx,[esp+0xc]` (src) vs base `<nop>`; target `mov ebp,[esp+0x14]`
// (max) vs base `mov ebp,[esp+0x1c]` (copied). 70+ source shapes, /Os and
// #pragma optimize("s"/"t"/"g", off) cannot rotate C2's colors to
// ebx=src, ebp=max, esi=char, edi=copied.
// FUNCTION: SpinTires.exe 0x00b29010 ?CopyWide@?$WideCopy@UCopyTag0@exe_bf@@@exe_bf@@SIHIPA_WPAHPB_WI@Z size=85
// Wave 34 wall (LTCG register-coloring, 6x85B, 90.0%): first differing insn
// target `mov ebx,[esp+0xc]` (src) vs base `<nop>`; target `mov ebp,[esp+0x14]`
// (max) vs base `mov ebp,[esp+0x1c]` (copied). 70+ source shapes, /Os and
// #pragma optimize("s"/"t"/"g", off) cannot rotate C2's colors to
// ebx=src, ebp=max, esi=char, edi=copied.
// FUNCTION: SpinTires.exe 0x00b2b930 ?CopyWide@?$WideCopy@UCopyTag1@exe_bf@@@exe_bf@@SIHIPA_WPAHPB_WI@Z size=85
// Wave 34 wall (LTCG register-coloring, 6x85B, 90.0%): first differing insn
// target `mov ebx,[esp+0xc]` (src) vs base `<nop>`; target `mov ebp,[esp+0x14]`
// (max) vs base `mov ebp,[esp+0x1c]` (copied). 70+ source shapes, /Os and
// #pragma optimize("s"/"t"/"g", off) cannot rotate C2's colors to
// ebx=src, ebp=max, esi=char, edi=copied.
// FUNCTION: SpinTires.exe 0x00b2c130 ?CopyWide@?$WideCopy@UCopyTag2@exe_bf@@@exe_bf@@SIHIPA_WPAHPB_WI@Z size=85
// Wave 34 wall (LTCG register-coloring, 6x85B, 90.0%): first differing insn
// target `mov ebx,[esp+0xc]` (src) vs base `<nop>`; target `mov ebp,[esp+0x14]`
// (max) vs base `mov ebp,[esp+0x1c]` (copied). 70+ source shapes, /Os and
// #pragma optimize("s"/"t"/"g", off) cannot rotate C2's colors to
// ebx=src, ebp=max, esi=char, edi=copied.
// FUNCTION: SpinTires.exe 0x00b2ddc0 ?CopyWide@?$WideCopy@UCopyTag3@exe_bf@@@exe_bf@@SIHIPA_WPAHPB_WI@Z size=85
// Wave 34 wall (LTCG register-coloring, 6x85B, 90.0%): first differing insn
// target `mov ebx,[esp+0xc]` (src) vs base `<nop>`; target `mov ebp,[esp+0x14]`
// (max) vs base `mov ebp,[esp+0x1c]` (copied). 70+ source shapes, /Os and
// #pragma optimize("s"/"t"/"g", off) cannot rotate C2's colors to
// ebx=src, ebp=max, esi=char, edi=copied.
// FUNCTION: SpinTires.exe 0x00b32120 ?CopyWide@?$WideCopy@UCopyTag4@exe_bf@@@exe_bf@@SIHIPA_WPAHPB_WI@Z size=85
// Wave 34 wall (LTCG register-coloring, 6x85B, 90.0%): first differing insn
// target `mov ebx,[esp+0xc]` (src) vs base `<nop>`; target `mov ebp,[esp+0x14]`
// (max) vs base `mov ebp,[esp+0x1c]` (copied). 70+ source shapes, /Os and
// #pragma optimize("s"/"t"/"g", off) cannot rotate C2's colors to
// ebx=src, ebp=max, esi=char, edi=copied.
// FUNCTION: SpinTires.exe 0x00b33cf0 ?CopyWide@?$WideCopy@UCopyTag5@exe_bf@@@exe_bf@@SIHIPA_WPAHPB_WI@Z size=85
template <class Tag>
int __fastcall exe_bf::WideCopy<Tag>::CopyWide(u32 count, wchar_t* dst, int* out, const wchar_t* src, u32 max) {
    int hr = 0;
    int copied = 0;
    while (count != 0) {
        if (max == 0 || *src == 0) {
            break;
        }
        *dst = *src;
        ++dst;
        ++src;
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
    if (out != 0) {
        *out = copied;
    }
    return hr;
}

template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag0>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag1>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag2>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag3>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag4>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag5>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag0>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag1>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag2>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag3>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag4>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag5>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag0>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag1>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag2>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag3>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag4>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag5>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag0>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag1>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag2>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag3>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag4>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag5>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag0>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag1>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag2>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag3>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag4>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag5>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag0>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag1>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag2>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag3>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag4>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);
template int __fastcall exe_bf::WideCopy<exe_bf::CopyTag5>::CopyWide(u32, wchar_t*, int*, const wchar_t*, u32);

// ---------------------------------------------------------------------------
// Steam overlay init variant that also shows a message box first.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00b3a8f0 _FUN_00b3a8f0@4 size=70
// RELOC: 0x2 DIR32 _g_BF_00ccf0a8
// RELOC: 0xa DIR32 _g_BF_00c444f0
// RELOC: 0xf REL32 _FUN_00a93890
// RELOC: 0x19 DIR32 _g_BF_00c44520
// RELOC: 0x1e DIR32 _g_BF_00c44538
// RELOC: 0x26 DIR32 __imp__MessageBoxA@16
// RELOC: 0x31 REL32 _FUN_00a44860
// RELOC: 0x38 DIR32 __imp__SendMessageW@16
// RELOC: 0x3e DIR32 _g_BF_00ccf0a8
extern "C" void __stdcall FUN_00b3a8f0(int unused) {
    if (g_BF_00ccf0a8 != 0) {
        return;
    }
    FUN_00a93890(reinterpret_cast<const char*>(&g_BF_00c444f0));
    MessageBoxA(0, reinterpret_cast<const char*>(&g_BF_00c44538), reinterpret_cast<const char*>(&g_BF_00c44520), 0);
    SendMessageW(reinterpret_cast<void*>(FUN_00a44860()), 0x10, 1, 0);
    g_BF_00ccf0a8 = 1;
}

// ---------------------------------------------------------------------------
// Validates the Steam user id of a record against the local user and, on
// success, fills the matching slot of a 3-entry destination table.
// ---------------------------------------------------------------------------

struct SteamUserVt {
    void* m_pad00[2];
    exe_bf::SteamId* (__thiscall* m_getId)(void* self, exe_bf::SteamId* out);  // +0x08
};
struct SteamUserObj {
    SteamUserVt* m_vt;  // +0x00
};

// The two parameters have distinct roles, proved by the disassembly:
// arg1 (entry [esp+4]) is the destination (its +0x08 state is compared with 1
// and its +0x34 slot table is written); arg2 (entry [esp+8]) is the source
// record (its +0x08/+0x0c key pair, +0x10/+0x14 SteamID, +0x50 word and +0x52
// flags are read). Both are modelled as BfSteamInfo*, which carries every
// field.
//
// Residue (register/schedule + frame):
//  - target `sub esp, 0x14` vs base `sub esp, 0x8`: in the target the SteamID
//    local sits at frame+0x08 (key at frame+0x00); the base frame holds only
//    the SteamID.
//  - target holds `src` in ebx and the global's first field in ebp; base uses
//    ebp for `src` and pushes ebx later for the loop.
//  - target `mov ecx, [eax] / cmp ecx, esi` vs base `cmp [eax], esi` (the id
//    halves are materialised in the target).
// FUNCTION: SpinTires.exe 0x00b3aa00 _FUN_00b3aa00@8 size=193
// RELOC: 0xd DIR32 __imp__SteamUser@0
// RELOC: 0x41 DIR32 _g_BF_pCCC4AC
extern "C" bool __stdcall FUN_00b3aa00(exe_bf::BfSteamInfo* dst, exe_bf::BfSteamInfo* src) {
    SteamUserObj* user = reinterpret_cast<SteamUserObj*>(SteamUser());
    int idA = src->m_10;
    int idB = src->m_14;
    exe_bf::SteamId local;
    exe_bf::SteamId* id = user->m_vt->m_getId(user, &local);
    bool result = true;
    if (id->m_a == idA && id->m_b == idB) {
        if (dst->m_state == 1) {
            exe_bf::BfObj* obj = g_BF_pCCC4AC;
            int* data = obj->m_data;
            int key = src->m_state;
            u32 index = 0;
            u8* rec = reinterpret_cast<u8*>(data) + 0x1d8;
            result = false;
            do {
                int a;
                int b;
                if (data != 0) {
                    a = *reinterpret_cast<int*>(rec);
                    b = *reinterpret_cast<int*>(rec + 4);
                } else {
                    a = *reinterpret_cast<int*>(reinterpret_cast<u8*>(obj->m_ptr04) + 0x141 + index * 8);
                    b = *reinterpret_cast<int*>(reinterpret_cast<u8*>(obj->m_ptr04) + 0x145 + index * 8);
                }
                if (a == key && b == src->m_c) {
                    dst->m_slots[index].m_word = src->m_word50;
                    if (src->m_flags52 & 1) {
                        dst->m_slots[index].m_flag1 = 1;
                    }
                    if (src->m_flags52 & 2) {
                        dst->m_slots[index].m_flag2 = 1;
                    }
                    result = true;
                    break;
                }
                ++index;
                rec += 0x18;
            } while (index < 3);
        }
    }
    return result;
}

// ---------------------------------------------------------------------------
// Forwards a 64-bit value from a record to a worker. The aligned local is
// what forces the `and esp,-8` frame seen in the target (the original kept an
// 8-byte-aligned temporary here; its value does not survive optimization).
// ---------------------------------------------------------------------------

extern "C" void __stdcall FUN_00b2a4f0(int self, __int64 value);

struct BfCaller {
    void Forward(__int64* value);
};

// FUNCTION: SpinTires.exe 0x00b2a6e0 ?Forward@BfCaller@@QAEXPA_J@Z size=32
// RELOC: 0x16 REL32 _FUN_00b2a4f0
void BfCaller::Forward(__int64* value) {
    __declspec(align(8)) int aligned = 0;
    if (value != 0) {
        FUN_00b2a4f0(reinterpret_cast<int>(this) + aligned, *value);
    }
}

// ---------------------------------------------------------------------------
// Steam overlay-state handler (0x00b35db0). It compares the current Steam
// app id against a record, validates the application object and then either
// prints the record state or packs an overlay request and hands it to the
// worker at 0x00b35b50.
// ---------------------------------------------------------------------------

struct __declspec(align(8)) BfOverlayInfo {
    int m_idA;   // +0x00
    int m_idB;   // +0x04
    int m_state; // +0x08
    int m_mode;  // +0x0c
    union {
        struct {
            unsigned m_a : 20;  // +0x10 bits 0..19
            unsigned m_b : 4;   // +0x10 bits 20..23
            unsigned m_c : 8;   // +0x10 bits 24..31
        };
        unsigned char m_bytes[4];
    };
    union {
        struct {
            unsigned m_d : 12;  // +0x14 bits 0..11
            unsigned m_e : 8;   // +0x14 bits 12..19
            unsigned m_f : 4;   // +0x14 bits 20..23
            unsigned m_g : 8;   // +0x14 bits 24..31
        };
        unsigned m_raw;
    };
};
DECOMP_OFFSET_ASSERT(BfOverlayInfo, m_state, 0x08);
DECOMP_OFFSET_ASSERT(BfOverlayInfo, m_mode, 0x0c);
DECOMP_SIZE_ASSERT(BfOverlayInfo, 0x18);

struct BfOverlay {
    void Handle(BfOverlayInfo* info);   // 0x00b35db0
    void Process(BfOverlayInfo* info);  // 0x00b35b50
};

// Referent resolved: 0x00b35b50 is `BfOverlay::Process` (__thiscall, `this`
// in ECX at the call site, 4 stack args, `ret 4`), so both Handle and Process
// now carry the same mangled symbol and the call matches byte for byte.
// Wave 34: RELOC 0x36/0x3b pin `_FUN_0043e730` so the target reloc symbol
// matches the `__cdecl` declaration (was undecorated `FUN_0043e730`).
// Residue (register/schedule, 77.9%): first differing instruction target
// `sub esp,0x1c; push ebx` vs base `sub esp,0x18` (no ebx); target
// `mov ebx,[__imp__SteamUtils@0]; mov edi,ecx; call ebx` vs base
// `mov edi,[__imp__SteamUtils@0]; mov esi,ecx; call edi` (the ebx/esi/edi homes
// of pUtils/this/info rotate); target `mov esi,[ebp+8]; xor ecx,ecx;
// cmp eax,[esi]; jne; cmp ecx,[esi+4]; jne` vs base `mov ecx,[ebp+8];
// cmp eax,[ecx]; jne; cmp [ecx+4],0; jne`. Wave 34 tried a named
// `void* (__stdcall*)()` local for SteamUtils to force `call ebx`; C2 still
// emits `mov edi,[__imp__SteamUtils@0]; call edi` (LTCG-ABI wall).
// FUNCTION: SpinTires.exe 0x00b35db0 ?Handle@BfOverlay@@QAEXPAUBfOverlayInfo@@@Z size=193
// RELOC: 0xc DIR32 __imp__SteamUtils@0
// RELOC: 0x36 REL32 _FUN_0043e730
// RELOC: 0x53 DIR32 _g_BF_00c438c8
// RELOC: 0xac DIR32 _g_BF_00c438fc
void BfOverlay::Handle(BfOverlayInfo* info) {
    void* utils = SteamUtils();
    void** vt = *reinterpret_cast<void***>(utils);
    unsigned appId = reinterpret_cast<unsigned(__thiscall*)(void*)>(vt[9])(utils);
    int zero = 0;
    if (appId != static_cast<unsigned>(info->m_idA)) {
        return;
    }
    if (info->m_idB != zero) {
        return;
    }
    exe_bf::BfObj* obj = *reinterpret_cast<exe_bf::BfObj**>(FUN_0043e730());
    if (obj->m_flag89 == 0) {
        return;
    }
    int state = info->m_state;
    if (state == 1) {
        return;
    }
    if (state == 8) {
        FUN_00a93890(reinterpret_cast<const char*>(&g_BF_00c438c8));
        BfOverlayInfo local;
        local.m_f = 0;
        local.m_bytes[3] = 0;
        local.m_a = 0;
        local.m_mode = zero;
        local.m_state = 1;
        utils = SteamUtils();
        vt = *reinterpret_cast<void***>(utils);
        local.m_idA = reinterpret_cast<unsigned(__thiscall*)(void*)>(vt[9])(utils);
        local.m_idB = zero;
        Process(&local);
    } else {
        FUN_00a93890(reinterpret_cast<const char*>(&g_BF_00c438fc), state);
    }
}

// ---------------------------------------------------------------------------
// Steam stats/achievements refresh (0x00b35b50), the worker called by
// BfOverlay::Handle. Recovered from the call site (`mov ecx,this` / `ret 4`
// with one stack argument -> `__thiscall BfOverlay::Process(BfOverlayInfo*)`)
// and from the SteamUserStats vtable
// slots (+0x04 SetStat float, +0x08 SetStat int, +0x18 clear, +0x30 attribute)
// plus ISteamUtils::GetAppID (+0x24). The callee at 0x004696b0 is a 6-byte
// getter returning `&g_BF_00ccf0c4`, and 0x00b34700 ends `ret 4`, so it is
// `__stdcall(void*)`. The achievement table is 57 x 0x190 bytes with asserted
// field offsets (see exe_bf.h).
//
// Near-match 81.7% (450/551 B); wall = register/schedule with an LTCG-ABI
// residue, first differing instruction at offset 0:
//   target `push ebx` (all four callee-saved regs pushed in the entry block)
//   vs base `push esi` (ebx/ebp pushed lazily at the `state == 1` branch).
// Same class in the loop: target keeps `edi` at the record base with
// `lea ebp,[edi+4]` / `mov ecx,[edi]` reloads and `mov eax,[esi]` vtable
// reads, while base folds `+4` into `_g_BF_00cadd6c+4` and CSEs the name and
// vtable pointer into ebp/edx. The remaining size delta is the LTCG-duplicated
// `p == 0` branch (`test eax,eax / je / xor eax,eax / push eax /
// call FUN_00b34700`) plus a second copy of the `g_BF_00ccc477 = 1; ret 4`
// epilogue, and the `mov edi,edi` alignment nop at the loop head; single-TU
// MSVC 9.0 DSE/tail-merge removes them. Call-set, control flow and all 35
// DIR32 data/import referents are exact.
// ---------------------------------------------------------------------------

extern "C" u8 g_BF_00ccc476;
extern "C" s32 g_BF_00c437a4;
extern "C" s32 g_BF_00c437dc;
extern "C" s32 g_BF_00c437e4;
extern "C" s32 g_BF_00c437ec;
extern "C" s32 g_BF_00c43800;
extern "C" s32 g_BF_00c43810;
extern "C" s32 g_BF_00c43824;
extern "C" s32 g_BF_00c43838;
extern "C" s32 g_BF_00c43844;
extern "C" s32 g_BF_00c43854;
extern "C" s32 g_BF_00c43864;
extern "C" s32 g_BF_00c43874;
extern "C" s32 g_BF_00c43880;
extern "C" s32 g_BF_00c43890;
extern "C" s32 g_BF_00c438a0;
extern "C" s32 g_BF_00cb3678;
extern "C" s32 g_BF_00cb367c;
extern "C" s32 g_BF_00cb3680;
extern "C" s32 g_BF_00cb3684;
extern "C" s32 g_BF_00cb3688;
extern "C" s32 g_BF_00cb368c;
extern "C" s32 g_BF_00cb3690;
extern "C" s32 g_BF_00cb3694;
extern "C" s32 g_BF_00cb3698;
extern "C" s32 g_BF_00cb369c;
extern "C" s32 g_BF_00cb36a0;
extern "C" exe_bf::BfAchievementEntry g_BF_00cadd6c[57];
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* dst, unsigned int size, const char* src);
extern "C" void** __cdecl FUN_004696b0();
extern "C" void __stdcall FUN_00b34700(void* record);

// FUNCTION: SpinTires.exe 0x00b35b50 ?Process@BfOverlay@@QAEXPAUBfOverlayInfo@@@Z size=551
// RELOC: 0x006 DIR32 __imp__SteamUserStats@0
// RELOC: 0x016 DIR32 __imp__SteamUtils@0
// RELOC: 0x03b REL32 _FUN_0043e730
// RELOC: 0x050 DIR32 _g_BF_00ccc477
// RELOC: 0x068 DIR32 _g_BF_00c437a4
// RELOC: 0x073 DIR32 __imp__strcpy_s
// RELOC: 0x07c DIR32 _g_BF_00ccc476
// RELOC: 0x082 DIR32 _g_BF_00cadd6c
// RELOC: 0x0ae DIR32 _g_BF_00c437dc
// RELOC: 0x0cb DIR32 _g_BF_00c437e4
// RELOC: 0x103 DIR32 _g_BF_00cb3678
// RELOC: 0x108 DIR32 _g_BF_00c437ec
// RELOC: 0x116 DIR32 _g_BF_00cb367c
// RELOC: 0x11b DIR32 _g_BF_00c43800
// RELOC: 0x129 DIR32 _g_BF_00cb3680
// RELOC: 0x12e DIR32 _g_BF_00c43810
// RELOC: 0x13c DIR32 _g_BF_00cb3684
// RELOC: 0x141 DIR32 _g_BF_00c43824
// RELOC: 0x14f DIR32 _g_BF_00cb3688
// RELOC: 0x154 DIR32 _g_BF_00c43838
// RELOC: 0x162 DIR32 _g_BF_00cb368c
// RELOC: 0x167 DIR32 _g_BF_00c43844
// RELOC: 0x175 DIR32 _g_BF_00cb3690
// RELOC: 0x17a DIR32 _g_BF_00c43854
// RELOC: 0x188 DIR32 _g_BF_00cb3694
// RELOC: 0x18d DIR32 _g_BF_00c43864
// RELOC: 0x19b DIR32 _g_BF_00cb3698
// RELOC: 0x1a0 DIR32 _g_BF_00c43874
// RELOC: 0x1ae DIR32 _g_BF_00cb369c
// RELOC: 0x1b3 DIR32 _g_BF_00c43880
// RELOC: 0x1c1 DIR32 _g_BF_00cb36a0
// RELOC: 0x1c6 DIR32 _g_BF_00c43890
// RELOC: 0x1e9 DIR32 _g_BF_00ccc477
// RELOC: 0x1ff DIR32 _g_BF_00ccc477
// RELOC: 0x20d DIR32 _g_BF_00c438a0
// RELOC: 0x21b DIR32 _g_BF_00ccc477
void BfOverlay::Process(BfOverlayInfo* info) {
    exe_bf::BfSteamStatsObj* stats = reinterpret_cast<exe_bf::BfSteamStatsObj*>(SteamUserStats());
    if (stats == 0) {
        return;
    }
    exe_bf::BfSteamUtilsObj* utils = reinterpret_cast<exe_bf::BfSteamUtilsObj*>(SteamUtils());
    unsigned appId = utils->m_vt->m_getAppId(utils);
    int zero = 0;
    if (appId != static_cast<unsigned>(info->m_idA) || info->m_idB != zero) {
        return;
    }
    exe_bf::BfObj* obj = *reinterpret_cast<exe_bf::BfObj**>(FUN_0043e730());
    if (obj->m_flag89 == 0 || g_BF_00ccc477 != 0) {
        return;
    }
    if (info->m_state == 1) {
        FUN_00a93890(reinterpret_cast<const char*>(&g_BF_00c437a4));
        g_BF_00ccc476 = 1;
        exe_bf::BfAchievementEntry* entry = &g_BF_00cadd6c[0];
        for (int i = 0; i < 57; ++i) {
            const char* name = entry->m_name;
            stats->m_vt->m_clearAchievement(stats, name, entry->m_key);
            const char* title = stats->m_vt->m_getDisplayAttribute(stats, name, reinterpret_cast<const char*>(&g_BF_00c437dc));
            strcpy_s(entry->m_title, 0x80, title);
            const char* desc = stats->m_vt->m_getDisplayAttribute(stats, name, reinterpret_cast<const char*>(&g_BF_00c437e4));
            strcpy_s(entry->m_desc, 0x100, desc);
            entry->m_zero = 0;
            ++entry;
        }
        stats->m_vt->m_setStatInt(stats, reinterpret_cast<const char*>(&g_BF_00c437ec), &g_BF_00cb3678);
        stats->m_vt->m_setStatInt(stats, reinterpret_cast<const char*>(&g_BF_00c43800), &g_BF_00cb367c);
        stats->m_vt->m_setStatInt(stats, reinterpret_cast<const char*>(&g_BF_00c43810), &g_BF_00cb3680);
        stats->m_vt->m_setStatFloat(stats, reinterpret_cast<const char*>(&g_BF_00c43824), &g_BF_00cb3684);
        stats->m_vt->m_setStatFloat(stats, reinterpret_cast<const char*>(&g_BF_00c43838), &g_BF_00cb3688);
        stats->m_vt->m_setStatInt(stats, reinterpret_cast<const char*>(&g_BF_00c43844), &g_BF_00cb368c);
        stats->m_vt->m_setStatFloat(stats, reinterpret_cast<const char*>(&g_BF_00c43854), &g_BF_00cb3690);
        stats->m_vt->m_setStatFloat(stats, reinterpret_cast<const char*>(&g_BF_00c43864), &g_BF_00cb3694);
        stats->m_vt->m_setStatFloat(stats, reinterpret_cast<const char*>(&g_BF_00c43874), &g_BF_00cb3698);
        stats->m_vt->m_setStatFloat(stats, reinterpret_cast<const char*>(&g_BF_00c43880), &g_BF_00cb369c);
        stats->m_vt->m_setStatFloat(stats, reinterpret_cast<const char*>(&g_BF_00c43890), &g_BF_00cb36a0);
        void** pp = FUN_004696b0();
        if (*pp != 0) {
            void* p = *pp;
            if (p == 0) {
                FUN_00b34700(0);
                g_BF_00ccc477 = 1;
                return;
            }
            FUN_00b34700(reinterpret_cast<u8*>(p) - 0x28);
            g_BF_00ccc477 = 1;
            return;
        }
        g_BF_00ccc477 = 1;
        return;
    }
    FUN_00a93890(reinterpret_cast<const char*>(&g_BF_00c438a0), info->m_state);
    g_BF_00ccc477 = 1;
}

// ---------------------------------------------------------------------------
// LTCG custom-register blockers in 0x00b20000..0x00b3ffff
// ---------------------------------------------------------------------------
// Most of this range was rewritten by /GL + /LTCG into internal calling
// conventions that no standard C++ ABI can express in single-TU cl.exe mode.
// Representative evidence (register read before any write in the entry
// block, so the value is an input that no standard convention places there):
//
//   six 85 B copies  0x00b29010 0x00b2b930 0x00b2c130 0x00b2ddc0 0x00b32120
//                    0x00b33cf0: `test ecx,ecx / movzwl (%edx) / ... (%edi)`
//                    -> inputs count=ecx, src=edx, out=edi (matched above as
//                    the fastcall-expressible subset of the same shape).
//   seven 49 B copies 0x00b26000 0x00b290b0 0x00b2b9d0 0x00b2c1d0 0x00b2de60
//                    0x00b321c0 0x00b33e40: `test ecx,ecx ... movl (%edi)`
//                    -> out in edi.
//   seven 62 B copies 0x00b25fc0 0x00b29070 0x00b2b990 0x00b2c190 0x00b2de20
//                    0x00b32180 0x00b33d50: `movl %ecx,%esi / movzwl (%edx) /
//                    ... (%edi)` -> count=ecx, src=edx, out=edi.
//   0x00b24ec0 0x00b24f00 0x00b24f40: call 0x00b23db0, which ends
//                    `ret 4` with its object pointer passed on the stack
//                    (LTCG stack-`this`), e.g. `pushl %ecx; calll 0x00b23db0`.
//                    (0x00b29f80 does the same but is claimed above as
//                    `__stdcall(void*)`, the standard-ABI subset of it.)
//   0x00b2c770 0x00b2c900: call 0x0054bdb0 with the object address in eax
//                    (`leal 0x10(%esp),%eax ... calll`).
//   0x00b29240: call 0x00a4e090 with the object in eax (`movl %esi,%eax`).
//   0x00b3c840 0x00b33e80: call 0x0042fe50 with the argument block address in
//                    esi (`leal 0x10(%esp),%esi ... calll 0x0042fe50`).
//   0x00b35d80: `pushl %edi; movl %ecx,%edi ... pushl $0x0; calll 0x00a6ae20`
//                    (callee reads edi as its object).
//   0x00b39d30: inputs in eax and edx, none in ecx.
//   0x00b39e80: input in eax plus the 0x00ccc4ac global.
//   0x00b29000: `pushl %eax; calll *__imp___time64` (argument in eax).
//   0x00b2c430: `(%esi)` this-pointer, tail `jmp 0x00a6a850`.
//   0x00b39d50: inputs in ecx and eax (out pointer).
//   0x00b39ec0: inputs in eax and esi.
//   0x00b3c4c0: this in esi.
//   0x00b3ebe0: this in eax (`movl %eax,%edi`).
//   0x00b28f90: this in esi.
//   0x00b3a940 0x00b3a5e0: inputs in eax/ecx/edx/esi/edi.
//   0x00b3cfe0: this in edi.
//   0x00b32200: this in esi.
//
// Second coverage pass (every remaining unclaimed VA in 0x00b2..0x00b3 was
// opened and classified). New evidence, all LTCG-ABI blocked because a callee
// reads a register the caller has to preload:
//   0x00b345d0 (192 B, ret): sets edi = arg before calling 0x0046e9c0 and
//                    0x00447640; both read edi as their object at entry.
//   0x00b2c210 (338 B, ret): calls 0x00a6a0c0, which starts `mov 0x4(%edi)`.
//   0x00b35e80 (149 B, ret): `lea edi,[ebp+8]` before 0x00468b80, which reads
//                    edi (`mov %edi,%edx` / `push %edi`).
//   0x00b3a130 (116 B, ret 8): calls 0x00b39dd0, which reads edi (= the
//                    0x00ccc4ac global) as its object.
//   0x00b3e210 (140 B, ret 4): calls 0x00b39ec0 with esi = 4 preloaded.
//   0x00b3c5c0 (235 B, ret 8): callees 0x00a836d0/0x0044acd0/0x0042f980/
//                    0x0044d930 read esi or eax before writing them.
//   0x00b26310 0x00b27760 0x00b27810 0x00b29d60: read esi at entry (this in
//                    esi for a vector-like container).
//   0x00b3aad0 0x00b3ab80: read eax at entry (`mov %eax,%esi`).
//   0x00b24f40 0x00b24ec0 0x00b24f00: stack-this calls to 0x00b23db0.
//
// Alignment frames (`push ebp; mov ebp,esp; and esp,-8`) come from an
// 8-byte-aligned local (a double or an `align(8)` scalar); the two functions
// above reproduce that with an `align(8)` local whose value does not survive.
//
// Third coverage pass (large standard-ABI entry points inspected and stopped
// at the earliest wall):
//   0x00b3c890 (758 B, `ret 0x10` -> `__stdcall` with four stack args) has a
//     clean standard-ABI prologue (`sub esp,0x10c / push ebx,ebp,esi,edi /
//     mov ebp,[esp+0x118]`) and x87/D3DX math, but it calls 0x0044d930 whose
//     entry bytes are `sub esp,0x14 / flds 0x30(%eax)` and which ends
//     `add esp,0x14 / retl`: it reads both `eax` and `esi` as object inputs
//     that no standard convention places there. LTCG-ABI wall (class 5),
//     first differing instruction would be the `call 0x0044d930` site
//     (0x00b3cb2f, `lea eax,[esp+0x58]; call 0x0044d930`), so the body is
//     left unclaimed rather than forced.
//   0x00b3afc0 (603 B, `ret 0xc`) and 0x00b3ae70 (323 B, `ret 8`) likewise
//     call 0x00b3a430, whose entry `mov ecx,edi / mov eax,esi` takes its two
//     record pointers in ecx/eax; LTCG-ABI wall (class 5).
//   0x00b3cb90 (669 B, `ret 4`) calls 0x00ad23c0 (`mov 0x1b4(%esi),%ecx` at
//     entry): LTCG-ABI wall (class 5).
//
// Near matches kept as reconstructions: 0x00b3a3e0 99.6% (one `lea` operand
// order: target `[esi+eax+0x274]` vs base `[eax+esi+0x274]`), 0x00b34690 69%,
// 0x00b2c370 90.1%, 0x00b2c3e0 87.0%, 0x00b3aa00 61.9% (parameter roles
// recovered; frame/register residue), 0x00b35db0 77.9% (see its own note), and
// the six 85 B copies at 90% (target loads src/max into ebx/ebp before the
// prologue pushes).

// ---------------------------------------------------------------------------
// Releases the two COM-style globals at 0x00ccc4b8 / 0x00ccc4bc.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00b33c80 _FUN_00b33c80 size=104
// RELOC: 0x2 DIR32 _g_BF_pCCC4B8
// RELOC: 0xe DIR32 _g_BF_pCCC510
// RELOC: 0x1a DIR32 _g_BF_pCCC4B8
// RELOC: 0x2c DIR32 _g_BF_pCCC4B8
// RELOC: 0x36 DIR32 _g_BF_pCCC4BC
// RELOC: 0x41 DIR32 _g_BF_pCCC510
// RELOC: 0x4d DIR32 _g_BF_pCCC4BC
// RELOC: 0x5f DIR32 _g_BF_pCCC4BC
extern "C" void __cdecl FUN_00b33c80() {
    if (g_BF_pCCC4B8 != 0) {
        reinterpret_cast<void(__thiscall*)(void*, void*)>(g_BF_pCCC4B8->m_vt->m_slots[4])(g_BF_pCCC4B8, g_BF_pCCC510);
        if (g_BF_pCCC4B8 != 0) {
            reinterpret_cast<void(__thiscall*)(void*, int)>(g_BF_pCCC4B8->m_vt->m_slots[0])(g_BF_pCCC4B8, 1);
            g_BF_pCCC4B8 = 0;
        }
    }
    if (g_BF_pCCC4BC != 0) {
        reinterpret_cast<void(__thiscall*)(void*, void*)>(g_BF_pCCC4BC->m_vt->m_slots[4])(g_BF_pCCC4BC, g_BF_pCCC510);
        if (g_BF_pCCC4BC != 0) {
            reinterpret_cast<void(__thiscall*)(void*, int)>(g_BF_pCCC4BC->m_vt->m_slots[0])(g_BF_pCCC4BC, 1);
            g_BF_pCCC4BC = 0;
        }
    }
}
