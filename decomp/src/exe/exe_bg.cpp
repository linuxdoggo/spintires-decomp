#include <string>
#include <time.h>

#include "exe/exe_bg.h"

// ---------------------------------------------------------------------------
// Referenced globals and callees (SpinTires.exe base 0x00400000; addresses
// pinned by the // RELOC: annotations below). No PE .reloc in the exe: data
// references are raw immediates, so each site names its symbol explicitly.
// ---------------------------------------------------------------------------
extern "C" void* g_EB_BF40; // SpinTires.exe 0x00ccc468
extern std::string g_EB_Str; // SpinTires.exe 0x00ccdef4

extern "C" void FUN_0058dfb0(void* self, int mode);
extern "C" void FUN_00a93890(const char* fmt, ...);
extern "C" void FUN_00b413f0(void* self);

namespace exe_bg {

// FUNCTION: SpinTires.exe 0x00b529d0 _FUN_00b529d0 size=12
extern "C" __time64_t __cdecl FUN_00b529d0() {
    return _time64(0);
}

// Residue: target `<nop>` vs base `push eax` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b529a0 _FUN_00b529a0 size=22
// RELOC: 0xc DIR32 _g_EB_Str
// LTCG tail-call wall (44.0%): the target overwrites its own incoming argument
// slot and ends in `jmp dword ptr [__imp_??4basic_string...]`, i.e. a tail call
// into std::string::operator=(char const*). Single-TU MSVC 9.0 SP1 always emits
// `push eax; ...; call ...; ret` here (verified for the plain assignment, the
// explicit operator= call, and the char* + 8 form); the argument-slot reuse
// only appears after /LTCG. Best-known source kept.
extern "C" void FUN_00b529a0(exe_bg::Named* p) {
    g_EB_Str = p->m_name;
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

// Residue: target `push ecx` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b41f20 ?Enable@Config@exe_bg@@QAEXH@Z size=35
// LTCG-ABI wall (43.6%): the target reserves a 4-byte local (`push ecx` at
// entry, `pop ecx` at exit) that is never written, and calls 0x00b413f0 with
// its input in esi (`push esi` is a save, the callee reads esi). A custom-reg
// callee input cannot be expressed in single-TU standard C++; the dead local
// slot is an LTCG frame artifact.
void Config::Enable(int unused) {
    FUN_00a93890((const char*)0x00c456ac);
    m_state = 1;
    FUN_00b413f0(this);
}

// Residue: target `mov edx, eax` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00b423a0 ?Merge@Record@exe_bg@@QAEXPAUKeySource@2@@Z size=56
// Register/schedule wall (94.5%): identical instruction stream except the
// allocator's register choice around the log call. Target keeps the logged
// key in edx (`mov edx,eax; push edx`) and reloads the stored value into eax
// (`mov eax,[edi+8]`); the base object pushes eax directly and uses edx for
// the store. Exhausted levers: key temporary, explicit operator call, casts,
// char* + 8 form. Semantics are fully recovered.
void Record::Merge(KeySource* other) {
    if (m_keyA == other->m_keyA && m_keyB == other->m_keyB) {
        u32 key = m_keyA;
        FUN_00a93890((const char*)0x00c44f74, key);
        m_dirty = 1;
        m_value = other->m_x;
    }
}

} // namespace exe_bg
