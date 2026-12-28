#include "game/wave9_d.h"

#include <string>

extern "C" __declspec(dllimport) void* __cdecl SteamMatchmakingServers(); // Game.dll 0x100f2514 (IAT)
extern "C" __declspec(dllimport) void* __cdecl SteamUtils();              // Game.dll 0x100f2538 (IAT)
extern "C" __declspec(dllimport) int __cdecl sscanf(const char* buffer, const char* format, ...); // Game.dll 0x100f21c0 (IAT)

// ---------------------------------------------------------------------------
// Blocked DIALOG_PLAY / DIALOG_MAIN_MENU targets (LTCG custom-register callee)
//
// FUN_100dbff0 (0x100dbff0, 60 B) is an LTCG-rewritten helper: its `this` is
// passed in EAX (movl 0x98(%eax),%esi) and it takes an extra value in EDI
// (cmpl %edi,0x2c(%eax)); it also uses `ret 4`. A standard single-TU
// __thiscall/__cdecl call can never place inputs in EAX/EDI, so these targets
// cannot match without whole-program /GL + /LTCG:
//   0x1002d250  ?MsgProc@DIALOG_PLAY@combine@@...   blocked at 0x1002d284:
//               1002d278 movl 0x4(%ebp),%eax ; 1002d27f movl $0xc,%edi ;
//               1002d284 calll 0x100dbff0
//   0x10021390  ?OnDialogEvent@DIALOG_MAIN_MENU@combine@@...  blocked at 0x10021510:
//               10021506 movl 0x4(%esi),%eax ; 1002150b movl $0x4,%edi ;
//               10021510 calll 0x100dbff0
//   0x100218c0  ?OnResetDevice@DIALOG_MAIN_MENU@combine@@...  blocked at 0x100218d2:
//               100218c0 movl -0x24(%ecx),%eax ; 100218cd movl $0x8,%edi ;
//               100218d2 calll 0x100dbff0
//   0x1002d450  ?OnDialogEvent@DIALOG_PLAY@combine@@...  10 call sites, first:
//               1002d578 movl 0x4(%ebx),%eax ; 1002d575 leal 0xe(%eax),%edi ;
//               1002d57d calll 0x100dbff0
// Not attempted (large, no blocker verified): 0x10021b10 (1207 B,
// ?OnEvent6@DIALOG_MAIN_MENU@combine@@, STL vector/TLS heavy).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// combine::DIALOG_PLAY this-adjustor thunks (owned here; the +0x28 / +0x2C bases)
// The scalar deleting destructor they forward to (0x100280a0) is owned by
// game/dialogs_menu.
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x1002eae0 ??_EDIALOG_PLAY@combine@@WCI@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EDIALOG_PLAY@combine@@UAEPAXI@Z
// FUNCTION: Game.dll 0x1002eaf0 ??_EDIALOG_PLAY@combine@@WCM@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EDIALOG_PLAY@combine@@UAEPAXI@Z
combine::DIALOG_PLAY::~DIALOG_PLAY() {
    destroyBody();
}

// FUNCTION: Game.dll 0x100285f0 ?ServerResponded@DIALOG_PLAY@combine@@UAEXPAXH@Z size=245
// 97.3% residual (245B): register/schedule wall in the EH-cleanup tail only.
// Every other instruction is identical (same prologue/frame 0x24, same offsets).
// Target 0x100286c0:
//   lea ecx,[esp+0xc] ; mov dword ptr [esp+0x34],-1 ; call ??1basic_string
// Single-TU /EHa emits the state store before the lea:
//   mov dword ptr [esp+0x34],-1 ; lea ecx,[esp+0xc] ; call ??1basic_string
// Not source-controllable under /EHa: 30+ defensible shapes (string/aligned
// local in nested scopes or reordered, early return, do/for wrappers,
// copy-init/assign, pointer/reference aliases, aggregate holder, std::pair,
// throw()/nothrow, /Os /Ot /Oa /Ob1 /Oz /Oy variants) all keep store-first at
// 245 B. /EHs and /EHsc do flip the tail to lea-first, but they replace the
// post-ctor `mov [esp+0x34],0` with `mov [esp+0x50],0` before the call, so they
// lose more than they gain. Keep /EHa and this source; residual is scheduler-only.
// RELOC: 0x0f DIR32 __ehhandler$?ServerResponded@DIALOG_PLAY@combine@@UAEXPAXH@Z
// RELOC: 0x24 DIR32 __imp__SteamMatchmakingServers
// RELOC: 0x45 DIR32 __imp__SteamUtils
// RELOC: 0x76 DIR32 ??_C@_07HHOFMOJB@save?$DN?$CFu?$AA@
// RELOC: 0x7d DIR32 __imp__sscanf
// RELOC: 0x9b DIR32 __imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
// RELOC: 0xcc REL32 ?addServer@ServerListSink@combine@@QAEXPAXHH0HHH@Z
// RELOC: 0xde DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
void combine::DIALOG_PLAY::ServerResponded(void* hRequest, int iServer) {
    ISteamMatchmakingServersView* servers = reinterpret_cast<ISteamMatchmakingServersView*>(SteamMatchmakingServers());
    SteamServerItem* item = reinterpret_cast<SteamServerItem*>(servers->GetServerDetails(hRequest, iServer));
    if (item == 0) {
        return;
    }
    ISteamUtilsView* utils = reinterpret_cast<ISteamUtilsView*>(SteamUtils());
    if (item->m_appID != utils->GetAppID() || item->m_fieldA8 != 0x1343d01) {
        return;
    }
    int saveId;
    if (sscanf(item->m_szRules, "save=%u", &saveId) != 1) {
        saveId = 0;
    }
    std::string name(item->m_szName);
    // The target frame has a 4-byte 8-aligned slot at +0x20 that is never read;
    // keeping an aligned live local reproduces its /Oy- prologue
    // (push ebp; mov ebp,esp; and esp,-8) and the exact 0x24 frame size.
    __declspec(align(8)) int alignedSaveId = saveId;
    // MSVC folds the +0x30 secondary-base adjustor into this body, so `this`
    // here is the ISteam slice; subtracting 0x30 yields the DIALOG_PLAY pointer.
    reinterpret_cast<ServerListSink*>(0)->addServer(
        reinterpret_cast<char*>(this), 0, alignedSaveId, &name, item->m_field08, item->m_field16C, item->m_field170);
}
