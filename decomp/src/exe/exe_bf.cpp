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

// Residue: target `lea ecx, [esi+eax+0x274]` vs base `lea ecx, [eax+esi+0x274]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b3a3e0 _FUN_00b3a3e0 size=75
// RELOC: 0x4 DIR32 _g_BF_pCCC4AC
// RELOC: 0x1b REL32 _FUN_00b41870@4
// RELOC: 0x39 REL32 _FUN_00b41870@4
extern "C" void __cdecl FUN_00b3a3e0() {
    exe_bf::BfObj* obj = g_BF_pCCC4AC;
    if (obj->m_data != 0) {
        for (u32 i = 0; i < 0x138; i += 0x68) {
            FUN_00b41870(reinterpret_cast<u8*>(obj->m_data) + 0x274 + i);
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
// RELOC: 0x5c DIR32 _g_BF_00c43948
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

// Residue: target `cmp dword ptr [eax], 0x0` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b2c3e0 _FUN_00b2c3e0@8 size=79
// RELOC: 0x1 REL32 _FUN_00414c10
// RELOC: 0x3f REL32 _FUN_00a44860
// RELOC: 0x46 DIR32 __imp__SendMessageW@16
extern "C" u8 __stdcall FUN_00b2c3e0(int mode, int unused) {
    exe_bf::BfBase** pp = reinterpret_cast<exe_bf::BfBase**>(FUN_00414c10());
    if (*pp != 0) {
        exe_bf::BfSub* sub = static_cast<exe_bf::BfSub*>(*pp);
        sub->m_field38 = 0;
        if (mode == 1) {
            exe_bf::BfSub* sub2 = static_cast<exe_bf::BfSub*>(*pp);
            sub2->m_flag30 = 1;
            SendMessageW(reinterpret_cast<void*>(FUN_00a44860()), 0x10, 1, 0);
        }
    }
    return 0;
}

// Residue: target `cmp dword ptr [eax], 0x0` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b2c370 _FUN_00b2c370@8 size=103
// RELOC: 0x1 REL32 _FUN_00414c10
// RELOC: 0x38 REL32 _FUN_0043e730
extern "C" u8 __stdcall FUN_00b2c370(int mode, int unused) {
    exe_bf::BfBase** pp = reinterpret_cast<exe_bf::BfBase**>(FUN_00414c10());
    if (*pp != 0) {
        exe_bf::BfSub* sub = static_cast<exe_bf::BfSub*>(*pp);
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

// Residue: target `mov ebx, [esp+0xc]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b29010 ?CopyWide@?$WideCopy@UCopyTag0@exe_bf@@@exe_bf@@SIHIPA_WPAHPB_WI@Z size=85
// Residue: target `mov ebx, [esp+0xc]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b2b930 ?CopyWide@?$WideCopy@UCopyTag1@exe_bf@@@exe_bf@@SIHIPA_WPAHPB_WI@Z size=85
// Residue: target `mov ebx, [esp+0xc]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b2c130 ?CopyWide@?$WideCopy@UCopyTag2@exe_bf@@@exe_bf@@SIHIPA_WPAHPB_WI@Z size=85
// Residue: target `mov ebx, [esp+0xc]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b2ddc0 ?CopyWide@?$WideCopy@UCopyTag3@exe_bf@@@exe_bf@@SIHIPA_WPAHPB_WI@Z size=85
// Residue: target `mov ebx, [esp+0xc]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b32120 ?CopyWide@?$WideCopy@UCopyTag4@exe_bf@@@exe_bf@@SIHIPA_WPAHPB_WI@Z size=85
// Residue: target `mov ebx, [esp+0xc]` vs base `<nop>` (register/schedule).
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

// Residue: target `sub esp, 0x14` vs base `sub esp, 0x8` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x00b3aa00 _FUN_00b3aa00@8 size=193
// RELOC: 0xd DIR32 __imp__SteamUser@0
// RELOC: 0x41 DIR32 _g_BF_pCCC4AC
extern "C" u8 __stdcall FUN_00b3aa00(exe_bf::BfSteamInfo* info, void* unused) {
    SteamUserObj* user = reinterpret_cast<SteamUserObj*>(SteamUser());
    exe_bf::SteamId local;
    exe_bf::SteamId* id = user->m_vt->m_getId(user, &local);
    if (id->m_a != info->m_10 || id->m_b != info->m_14) {
        return 0;
    }
    if (info->m_state != 1) {
        return 0;
    }
    exe_bf::BfObj* obj = g_BF_pCCC4AC;
    int* data = obj->m_data;
    int state = info->m_state;
    int index = 0;
    u8* rec = reinterpret_cast<u8*>(data) + 0x1d8;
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
        if (a == state && b == info->m_c) {
            info->m_slots[index].m_word = info->m_word50;
            if (info->m_flags52 & 1) {
                info->m_slots[index].m_flag1 = 1;
            }
            if (info->m_flags52 & 2) {
                info->m_slots[index].m_flag2 = 1;
            }
            return 1;
        }
        ++index;
        rec += 0x18;
    } while (index < 3);
    return 0;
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
// Alignment frames (`push ebp; mov ebp,esp; and esp,-8`) come from an
// 8-byte-aligned local (a double or an `align(8)` scalar); the two functions
// above reproduce that with an `align(8)` local whose value does not survive.
//
// Near matches kept as reconstructions: 0x00b3a3e0 99.6% (one `lea` operand
// order: target `[esi+eax+0x274]` vs base `[eax+esi+0x274]`), 0x00b34690 69%,
// 0x00b2c370 86.3%, 0x00b2c3e0 81.9%, 0x00b3aa00 61.8%, and the six 85 B
// copies at 90% (target loads src/max into ebx/ebp before the prologue pushes).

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
