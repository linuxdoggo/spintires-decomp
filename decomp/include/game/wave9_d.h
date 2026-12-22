#pragma once

#include "game/game_controls.h"

namespace combine {

// ---------------------------------------------------------------------------
// ISteamMatchmakingServerListResponse (DIALOG_PLAY slice at +0x30, vtable RVA 0xfc38c)
// Layout verified from DIALOG_PLAY RTTI (rtti.json) and the +0x30 vptr slot.
// ---------------------------------------------------------------------------
class ISteamMatchmakingServerListResponse {
public:
    virtual void ServerResponded(void* hRequest, int iServer) = 0;      // +0x00
    virtual void ServerFailedToRespond(void* hRequest, int iServer) = 0; // +0x04
    virtual void RefreshComplete(void* hRequest, int response) = 0;      // +0x08
};
DECOMP_SIZE_ASSERT(ISteamMatchmakingServerListResponse, 0x04);

// ---------------------------------------------------------------------------
// combine::DIALOG_PLAY (vtables RVA 0xfc354 / 0xfc374 / 0xfc37c / 0xfc38c)
// RTTI: GUI_DIALOG (+0x00), SINGLETON_OBJECT (+0x28), VIDEOMEMORY_OBJECT (+0x2C),
//       ISteamMatchmakingServerListResponse (+0x30).
// Declared here only to reproduce the MSVC multiple-inheritance adjustor thunks
// at 0x1002eae0 (+0x28) and 0x1002eaf0 (+0x2C); the deleting destructor itself
// (0x100280a0) is owned by game/dialogs_menu.
// ---------------------------------------------------------------------------
class DIALOG_PLAY
    : public GUI_DIALOG
    , public ::SINGLETON_OBJECT<DIALOG_PLAY>
    , public VIDEOMEMORY_OBJECT
    , public ISteamMatchmakingServerListResponse {
public:
    DIALOG_PLAY();
    virtual ~DIALOG_PLAY();
    virtual HRESULT OnResetDevice();                                       // VIDEOMEMORY_OBJECT +0x04
    virtual void OnLostDevice();                                           // VIDEOMEMORY_OBJECT +0x08
    virtual void ServerResponded(void* hRequest, int iServer);             // ISteam... +0x00
    virtual void ServerFailedToRespond(void* hRequest, int iServer);       // ISteam... +0x04
    virtual void RefreshComplete(void* hRequest, int response);            // ISteam... +0x08

    void destroyBody();

    static void operator delete(void* p) { Game_Delete(p); }
};
// GUI_DIALOG 0x28 + SINGLETON_OBJECT 0x04 + VIDEOMEMORY_OBJECT 0x04 + ISteam... 0x04
DECOMP_SIZE_ASSERT(DIALOG_PLAY, 0x34);

// ---------------------------------------------------------------------------
// steam_api.dll interface slices used by DIALOG_PLAY::ServerResponded (0x100285f0).
// ---------------------------------------------------------------------------
struct ISteamMatchmakingServersView {
    virtual void slot0();                                       // +0x00
    virtual void slot1();                                       // +0x04
    virtual void slot2();                                       // +0x08
    virtual void slot3();                                       // +0x0C
    virtual void slot4();                                       // +0x10
    virtual void slot5();                                       // +0x14
    virtual void slot6();                                       // +0x18
    virtual void* GetServerDetails(void* hRequest, int iServer); // +0x1C (0x10028627)
};

struct ISteamUtilsView {
    virtual void slot0();   // +0x00
    virtual void slot1();   // +0x04
    virtual void slot2();   // +0x08
    virtual void slot3();   // +0x0C
    virtual void slot4();   // +0x10
    virtual void slot5();   // +0x14
    virtual void slot6();   // +0x18
    virtual void slot7();   // +0x1C
    virtual void slot8();   // +0x20
    virtual unsigned GetAppID(); // +0x24 (0x10028640)
};

// Match server detail record read by DIALOG_PLAY::ServerResponded (0x100285f0).
struct SteamServerItem {
    u8 m_pad00[0x08];           // +0x00..+0x07
    int m_field08;             // +0x08 (0x100286a3)
    u8 m_pad0C[0x22];           // +0x0C..+0x2D
    char m_szName[0x62];       // +0x2E..+0x8F (string ctor 0x10028681)
    u32 m_appID;               // +0x90 (0x10028642)
    u8 m_pad94[0x14];           // +0x94..+0xA7
    u32 m_fieldA8;             // +0xA8 (0x1002864e)
    u8 m_padAC[0x40];           // +0xAC..+0xEB
    char m_szRules[0x80];      // +0xEC..+0x16B (sscanf 0x1002865f)
    int m_field16C;            // +0x16C (0x1002869d)
    int m_field170;            // +0x170 (0x10028697)
};
DECOMP_OFFSET_ASSERT(SteamServerItem, m_field08, 0x08);
DECOMP_OFFSET_ASSERT(SteamServerItem, m_szName, 0x2E);
DECOMP_OFFSET_ASSERT(SteamServerItem, m_appID, 0x90);
DECOMP_OFFSET_ASSERT(SteamServerItem, m_fieldA8, 0xA8);
DECOMP_OFFSET_ASSERT(SteamServerItem, m_szRules, 0xEC);
DECOMP_OFFSET_ASSERT(SteamServerItem, m_field16C, 0x16C);
DECOMP_OFFSET_ASSERT(SteamServerItem, m_field170, 0x170);

// Receiver of FUN_1002bbd0 (callee `this` is null in 0x100285f0).
struct ServerListSink {
    void addServer(void* owner, int zero, int saveId, void* name, int arg4, int arg5, int arg6);
};

} // namespace combine
