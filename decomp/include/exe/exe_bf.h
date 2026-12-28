#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00b20000..0x00b3ffff helpers (unit exe/exe_bf).
//
// This range is deep inside the game's own code and is dominated by
// whole-program-optimized (/GL + /LTCG) functions that take arguments in
// custom registers (eax/esi/edi/ebx read before write) or clean their own
// stack in a non-standard way. Only functions with a standard C++ ABI are
// annotated here; the rest are documented with their exact evidence in
// exe_bf.cpp.
// ---------------------------------------------------------------------------

namespace exe_bf {

// ---------------------------------------------------------------------------
// Accessor chain reached through a global pointer at 0x00ccc4ac:
// global -> +0x04 -> +0x04 (one 32-bit value).
// ---------------------------------------------------------------------------
struct BfInner {
    s32 m_pad00;   // +0x00
    s32 m_value;   // +0x04
};
DECOMP_OFFSET_ASSERT(BfInner, m_value, 0x04);

// ---------------------------------------------------------------------------
// The big application object reached through 0x00ccc4ac. Several unrelated
// methods in this range touch different corners of it, so only the fields
// proven by those methods are named.
// ---------------------------------------------------------------------------
// COM-style object with a vtable pointer at +0x00.
struct BfVt {
    void* m_slots[8];
};
struct BfVtObj {
    BfVt* m_vt;  // +0x00
};

struct BfObj {
    s32* m_data;       // +0x00
    BfInner* m_ptr04;  // +0x04
    s32 m_state;       // +0x08
    u8 m_pad0c[0x28];
    s32 m_state34;     // +0x34
    u8 m_pad38[0x04];
    void* m_ptr3c;     // +0x3c
    u8 m_flag40;       // +0x40
    u8 m_flag41;       // +0x41
    u8 m_pad42[0x47];
    u8 m_flag89;       // +0x89
    u8 m_pad8a;
    u8 m_flag8b;       // +0x8b
    u8 m_pad8c[0x54];
    s32 m_e0;          // +0xe0
    s32 m_e4;          // +0xe4
};
DECOMP_OFFSET_ASSERT(BfObj, m_data, 0x00);
DECOMP_OFFSET_ASSERT(BfObj, m_ptr04, 0x04);
DECOMP_OFFSET_ASSERT(BfObj, m_state, 0x08);
DECOMP_OFFSET_ASSERT(BfObj, m_state34, 0x34);
DECOMP_OFFSET_ASSERT(BfObj, m_ptr3c, 0x3c);
DECOMP_OFFSET_ASSERT(BfObj, m_flag40, 0x40);
DECOMP_OFFSET_ASSERT(BfObj, m_flag41, 0x41);
DECOMP_OFFSET_ASSERT(BfObj, m_flag89, 0x89);
DECOMP_OFFSET_ASSERT(BfObj, m_flag8b, 0x8b);
DECOMP_OFFSET_ASSERT(BfObj, m_e0, 0xe0);
DECOMP_OFFSET_ASSERT(BfObj, m_e4, 0xe4);

}

extern "C" exe_bf::BfObj* g_BF_pCCC4AC;  // SpinTires.exe 0x00ccc4ac
extern "C" exe_bf::BfVtObj* g_BF_pCCC4B8;  // SpinTires.exe 0x00ccc4b8
extern "C" exe_bf::BfVtObj* g_BF_pCCC4BC;  // SpinTires.exe 0x00ccc4bc
extern "C" void* g_BF_pCCC510;             // SpinTires.exe 0x00ccc510

// Format strings used by the debug-print wrappers below.
extern "C" s32 g_BF_00c44634;  // SpinTires.exe 0x00c44634
extern "C" s32 g_BF_00c445e4;  // SpinTires.exe 0x00c445e4
extern "C" s32 g_BF_00c4460c;  // SpinTires.exe 0x00c4460c
extern "C" s32 g_BF_00c445bc;  // SpinTires.exe 0x00c445bc
extern "C" s32 g_BF_00c4455c;  // SpinTires.exe 0x00c4455c
extern "C" s32 g_BF_00c44590;  // SpinTires.exe 0x00c44590
extern "C" s32 g_BF_00c43920;  // SpinTires.exe 0x00c43920
extern "C" s32 g_BF_00c43948;  // SpinTires.exe 0x00c43948
extern "C" s32 g_BF_00c438c8;  // SpinTires.exe 0x00c438c8
extern "C" s32 g_BF_00c438fc;  // SpinTires.exe 0x00c438fc
extern "C" double g_BF_00c571a0;  // SpinTires.exe 0x00c571a0

// Global flags touched by the Steam init helpers.
extern "C" u8 g_BF_00ccc477;  // SpinTires.exe 0x00ccc477
extern "C" u8 g_BF_00caab7b;  // SpinTires.exe 0x00caab7b
extern "C" u8 g_BF_00ccf0a9;   // SpinTires.exe 0x00ccf0a9
extern "C" u8 g_BF_00ccf0a8;   // SpinTires.exe 0x00ccf0a8
extern "C" s32 g_BF_00c444f0;  // SpinTires.exe 0x00c444f0
extern "C" s32 g_BF_00c44520;  // SpinTires.exe 0x00c44520
extern "C" s32 g_BF_00c44538;  // SpinTires.exe 0x00c44538
extern "C" u8 g_BF_00cb2540;   // SpinTires.exe 0x00cb2540
extern "C" u8 g_BF_00caab82;   // SpinTires.exe 0x00caab82
extern "C" u8 g_BF_00cb18c0;   // SpinTires.exe 0x00cb18c0
extern "C" float g_BF_00cb36b0;  // SpinTires.exe 0x00cb36b0

// Variadic debug-print helper (0x00a93890): cdecl, format + varargs.
extern "C" int __cdecl FUN_00a93890(const char* fmt, ...);

// Fixed-address getters: each returns the address of a global.
extern "C" void* __cdecl FUN_0043e730();
extern "C" void* __cdecl FUN_00414c10();

// Window creation helper used by the Steam overlay init.
extern "C" int __cdecl FUN_00a44860();

// Steam API accessors (IAT thunks).
extern "C" __declspec(dllimport) void* __stdcall SteamNetworking();
extern "C" __declspec(dllimport) void* __stdcall SteamUtils();
extern "C" __declspec(dllimport) void* __stdcall SteamUser();
extern "C" __declspec(dllimport) void* __stdcall SteamUserStats();
extern "C" __declspec(dllimport) long __stdcall SendMessageW(void* hwnd, unsigned msg, unsigned wparam, long lparam);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(void* hwnd, const char* text, const char* caption, unsigned type);

namespace exe_bf {

// The getter at 0x00414c10 yields a pointer to a BfBase subobject that lives
// at +0x28 inside a larger BfSub object.
struct BfPrimary {
    s32 m_pad00[10];
};
DECOMP_SIZE_ASSERT(BfPrimary, 0x28);

struct BfBase {
    u8 m_pad00[8];
    u8 m_flag30;     // +0x08 (from the BfBase subobject)
    u8 m_pad09[3];
    s32 m_state0c;   // +0x0c (from the BfBase subobject)
    s32 m_field38;   // +0x10 (from the BfBase subobject)
};
DECOMP_OFFSET_ASSERT(BfBase, m_flag30, 0x08);
DECOMP_OFFSET_ASSERT(BfBase, m_state0c, 0x0c);
DECOMP_OFFSET_ASSERT(BfBase, m_field38, 0x10);

struct BfSub : BfPrimary, BfBase {};
DECOMP_OFFSET_ASSERT(BfSub, m_flag30, 0x30);
DECOMP_OFFSET_ASSERT(BfSub, m_field38, 0x38);

// Bounded wide copy (six identical instantiations in the binary).
struct CopyTag0 {};
struct CopyTag1 {};
struct CopyTag2 {};
struct CopyTag3 {};
struct CopyTag4 {};
struct CopyTag5 {};

template <class Tag>
struct WideCopy {
    static int __fastcall CopyWide(u32 count, wchar_t* dst, int* out, const wchar_t* src, u32 max);
};

// Steam id record (two 32-bit halves).
struct SteamId {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
};
DECOMP_OFFSET_ASSERT(SteamId, m_b, 0x04);

// One 4-byte slot of the target array filled by 0x00b3aa00.
struct BfSlot {
    u16 m_word;    // +0x0
    u8 m_flag1;    // +0x2
    u8 m_flag2;    // +0x3
};
DECOMP_SIZE_ASSERT(BfSlot, 4);

// Source record passed to 0x00b3aa00.
struct BfSteamInfo {
    s32 m_pad00[2];
    s32 m_state;     // +0x08
    s32 m_c;         // +0x0c
    s32 m_10;        // +0x10
    s32 m_14;        // +0x14
    u8 m_pad18[0x1c];
    BfSlot m_slots[3];  // +0x34
    u8 m_pad40[0x10];
    u16 m_word50;    // +0x50
    u8 m_flags52;    // +0x52
};
DECOMP_OFFSET_ASSERT(BfSteamInfo, m_state, 0x08);
DECOMP_OFFSET_ASSERT(BfSteamInfo, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(BfSteamInfo, m_10, 0x10);
DECOMP_OFFSET_ASSERT(BfSteamInfo, m_14, 0x14);
DECOMP_OFFSET_ASSERT(BfSteamInfo, m_slots, 0x34);
DECOMP_OFFSET_ASSERT(BfSteamInfo, m_word50, 0x50);
DECOMP_OFFSET_ASSERT(BfSteamInfo, m_flags52, 0x52);

// Record inspected by the Steam user-info dump (0x00b34690).
struct BfInfo {
    s32 m_id;        // +0x00
    s32 m_zero;      // +0x04
    u8 m_pad08;
    char m_name[0x80];  // +0x09
    u8 m_pad89[3];
    s32 m_field8c;   // +0x8c
    s32 m_field90;   // +0x90
};
DECOMP_OFFSET_ASSERT(BfInfo, m_name, 0x09);
DECOMP_OFFSET_ASSERT(BfInfo, m_field8c, 0x8c);
DECOMP_OFFSET_ASSERT(BfInfo, m_field90, 0x90);

// One entry of the 57-element achievement-description table at 0x00cadd6c,
// walked by 0x00b35b50 (BfOverlay::Process). Stride is 0x190 bytes:
//   +0x00  achievement API name
//   +0x04  display title (strcpy_s, 0x80)
//   +0x84  display description (strcpy_s, 0x100)
//   +0x184 attribute key ("name")
//   +0x188 terminator word
struct BfAchievementEntry {
    const char* m_name;     // +0x000
    char m_title[0x80];     // +0x004
    char m_desc[0x100];     // +0x084
    const char* m_key;      // +0x184
    s32 m_zero;             // +0x188
    u8 m_pad18c[4];         // +0x18c
};
DECOMP_OFFSET_ASSERT(BfAchievementEntry, m_name, 0x000);
DECOMP_OFFSET_ASSERT(BfAchievementEntry, m_title, 0x004);
DECOMP_OFFSET_ASSERT(BfAchievementEntry, m_desc, 0x084);
DECOMP_OFFSET_ASSERT(BfAchievementEntry, m_key, 0x184);
DECOMP_OFFSET_ASSERT(BfAchievementEntry, m_zero, 0x188);
DECOMP_SIZE_ASSERT(BfAchievementEntry, 0x190);

// Steam interfaces consumed by 0x00b35b50. The slot numbers are fixed by the
// disassembly: ISteamUtils::GetAppID (+0x24), ISteamUserStats::SetStat(float)
// (+0x04), SetStat(int) (+0x08), ClearAchievement (+0x18), and
// GetAchievementDisplayAttribute (+0x30).
struct BfSteamUtilsVt {
    void* m_pad00[9];
    unsigned (__thiscall* m_getAppId)(void* self);  // +0x24
};
DECOMP_OFFSET_ASSERT(BfSteamUtilsVt, m_getAppId, 0x24);

struct BfSteamUtilsObj {
    BfSteamUtilsVt* m_vt;  // +0x00
};

struct BfSteamStatsVt {
    void* m_pad00[1];
    void (__thiscall* m_setStatFloat)(void*, const char*, void*);  // +0x04
    void (__thiscall* m_setStatInt)(void*, const char*, void*);    // +0x08
    void* m_pad0c[3];
    void (__thiscall* m_clearAchievement)(void*, const char*, const char*);  // +0x18
    void* m_pad1c[5];
    const char* (__thiscall* m_getDisplayAttribute)(void*, const char*, const char*);  // +0x30
};
DECOMP_OFFSET_ASSERT(BfSteamStatsVt, m_setStatFloat, 0x04);
DECOMP_OFFSET_ASSERT(BfSteamStatsVt, m_setStatInt, 0x08);
DECOMP_OFFSET_ASSERT(BfSteamStatsVt, m_clearAchievement, 0x18);
DECOMP_OFFSET_ASSERT(BfSteamStatsVt, m_getDisplayAttribute, 0x30);

struct BfSteamStatsObj {
    BfSteamStatsVt* m_vt;  // +0x00
};

}
