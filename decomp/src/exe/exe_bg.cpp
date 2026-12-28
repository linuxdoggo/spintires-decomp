#include <string>
#include <time.h>

#include "exe/exe_bg.h"

// ---------------------------------------------------------------------------
// Referenced globals and callees (SpinTires.exe base 0x00400000; addresses
// pinned by the // RELOC: annotations below). No PE .reloc in the exe: data
// references are raw immediates, so each site names its symbol explicitly.
// ---------------------------------------------------------------------------
extern "C" void* g_EB_BF40; // SpinTires.exe 0x00ccc468
extern "C" std::string g_EB_Str; // SpinTires.exe 0x00ccdef4

extern "C" void FUN_0058dfb0(void* self, int mode);
extern "C" void FUN_00a93890(const char* fmt, ...);
extern "C" void __stdcall FUN_00b413f0(void* self);
extern "C" void** FUN_00440210();
extern "C" void __stdcall FUN_0043bb80(void* obj, int a, int b, int c);
extern "C" __declspec(dllimport) void* __stdcall SteamGameServerNetworking();
extern "C" __declspec(dllimport) void* __stdcall SteamGameServer();

namespace exe_bg {

// FUNCTION: SpinTires.exe 0x00b529d0 _FUN_00b529d0 size=12
extern "C" __time64_t __cdecl FUN_00b529d0() {
    return _time64(0);
}

// FUNCTION: SpinTires.exe 0x00b529a0 _FUN_00b529a0@4 size=22
// RELOC: 0xc DIR32 _g_EB_Str
// Tail-call thunk into std::string::operator=(char const*): the target
// overwrites its own incoming argument slot (`mov [esp+4], eax`) and ends in
// `jmp dword ptr [__imp_??4basic_string...]`. A tail call from a __cdecl body
// into a callee-clean (__thiscall, `ret 4`) operator= would unbalance the
// stack, so the function must be callee-clean itself: with __stdcall MSVC 9.0
// SP1 emits exactly the target's 22 bytes (the pointer argument at [esp+4],
// no `push`/`call`/`ret`). The global is C-linkage so its COFF name is
// `_g_EB_Str`, as the RELOC line names it.
extern "C" void __stdcall FUN_00b529a0(exe_bg::Named* p) {
    g_EB_Str = p->m_name;
}

// FUNCTION: SpinTires.exe 0x00b414b0 _FUN_00b414b0@4 size=40
// RELOC: 0xa DIR32 __imp__SteamGameServerNetworking@0
extern "C" void __stdcall FUN_00b414b0(exe_bg::Int64Holder* holder) {
    __declspec(align(8)) int unused = 0;
    exe_bg::SteamNet* net = reinterpret_cast<exe_bg::SteamNet*>(SteamGameServerNetworking());
    net->m_vt->m_method(net, holder->m_value + unused);
}

// FUNCTION: SpinTires.exe 0x00b41ec0 _FUN_00b41ec0@4 size=94
// RELOC: 0xc DIR32 __imp__SteamGameServer@0
// RELOC: 0x2c REL32 _FUN_00a93890
// RELOC: 0x50 REL32 _FUN_00a93890
extern "C" void __stdcall FUN_00b41ec0(int unused) {
    // The 8-aligned SteamID plus a dead int reproduce the target's realigned
    // 12-byte frame (`and esp,-8`, out-pointer at [esp+8]); `pad` is folded
    // into the logged sum so the slot survives.
    __declspec(align(8)) exe_bg::SteamID id;
    int pad = 0;
    exe_bg::SteamGameServerObj* gs = reinterpret_cast<exe_bg::SteamGameServerObj*>(SteamGameServer());
    if (gs->m_vt->m_isSecure(gs)) {
        FUN_00a93890((const char*)0xc45734);
    } else {
        FUN_00a93890((const char*)0xc45758);
    }
    exe_bg::SteamGameServerObj* gs2 = reinterpret_cast<exe_bg::SteamGameServerObj*>(SteamGameServer());
    exe_bg::SteamID* p = gs2->m_vt->m_getId(gs2, &id);
    FUN_00a93890((const char*)0xc45780, p->m_value + pad);
}

// FUNCTION: SpinTires.exe 0x00b4bf40 _FUN_00b4bf40 size=30
// RELOC: 0x1 DIR32 _g_EB_BF40
extern "C" void __cdecl FUN_00b4bf40(bool flag) {
    if (g_EB_BF40 != 0) {
        FUN_0058dfb0(g_EB_BF40, flag ? 1 : 2);
    }
}

// FUNCTION: SpinTires.exe 0x00b41e80 ?ResetA@Config@exe_bg@@QAEXH@Z size=21
void Config::ResetA(int unused) {
    m_state = 0;
    FUN_00a93890((const char*)0x00c457d4);
}

// FUNCTION: SpinTires.exe 0x00b41ea0 ?ResetB@Config@exe_bg@@QAEXH@Z size=21
void Config::ResetB(int unused) {
    m_state = 0;
    FUN_00a93890((const char*)0x00c457a8);
}

// Residue: target `push ecx` / `pop ecx` scratch slot vs base `<nop>`
// (register/schedule).
// FUNCTION: SpinTires.exe 0x00b41f20 ?Enable@Config@exe_bg@@QAEXH@Z size=35
// LTCG frame wall: the target reserves a 4-byte scratch (`push ecx` at entry,
// `pop ecx` at exit) that is never written. No C++ local of any shape keeps a
// dead 4-byte slot in this function (plain int, address-taken int, aligned
// int), so the slot is an LTCG frame artifact. The callee 0x00b413f0 is
// __stdcall (it reads its one stack argument, never ecx), reproduced here.
void Config::Enable(int unused) {
    FUN_00a93890((const char*)0x00c456ac);
    m_state = 1;
    FUN_00b413f0(this);
}

// FUNCTION: SpinTires.exe 0x00b423a0 ?Merge@Record@exe_bg@@QAEXPAUKeySource@2@@Z size=56
void Record::Merge(KeySource* other) {
    if (m_keyA.m_id == other->m_keyA && m_keyB == other->m_keyB) {
        FUN_00a93890((const char*)0x00c44f74, m_keyA);
        m_dirty = 1;
        m_value = other->m_x;
    }
}

extern "C" void** FUN_0043f520();
extern "C" int FUN_0043d0b0();
extern "C" void __fastcall FUN_00ac4100(int a, int b, int c);

// BLOCKED (register/schedule, 99.58%, 110B): first differing instruction at
// +0x50 target `mov ecx, edi` vs base `mov edx, esi` (the two __fastcall
// argument-register stores are swapped).  Invariant across hoisted locals and
// direct/inlined third-argument evaluation orders.
// FUNCTION: SpinTires.exe 0x00b52c20 _FUN_00b52c20@4 size=110
// RELOC: 0x41 REL32 _FUN_0043f520
// RELOC: 0x4b REL32 _FUN_0043d0b0
// RELOC: 0x55 REL32 @FUN_00ac4100@12
extern "C" void __stdcall FUN_00b52c20(exe_bg::GridOwner* owner) {
    __declspec(align(8)) int unused = 0;
    exe_bg::GridContainer* c = owner->m_container;
    if (c == 0) {
        return;
    }
    for (int y = 0; (u32)y < c->m_countY; y++) {
        for (int x = 0; (u32)x < c->m_countX; x++) {
            exe_bg::GridContainer* r = owner->m_container;
            exe_bg::Rect4* rect = &r->m_rect;
            if (x < rect->m_minX || x > rect->m_maxX) {
                continue;
            }
            if (y < rect->m_minY || y > rect->m_maxY) {
                continue;
            }
            if (*FUN_0043f520() == 0) {
                continue;
            }
            // `unused` (align 8) is the target's realigned frame slot; the
            // `+ unused` sum folds away but keeps the slot allocated.
            FUN_00ac4100(y, x, FUN_0043d0b0() + unused);
        }
    }
}

// 0x00b560a0 (47 B, __stdcall 3 args, standard ABI) is LTCG-isel blocked: the
// target keeps a redundant `cmp dword ptr [eax],0` before reloading `mov eax,[eax]`
// (single-TU CSE merges the two reads) and adjusts the base subobject with
// `add eax,0xffffffd8` where single-TU isel always emits `sub eax,0x28`.

} // namespace exe_bg

