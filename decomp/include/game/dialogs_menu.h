#pragma once

#include "game/game_controls.h"

namespace combine {

// Entry in DIALOG_ACHIEVEMENT_ENTRY's parent dialog list (+0x88 data, +0x8C size).
// Verified from 0x10010bb0 (SetVisible) and 0x10010bf0 (UpdateRects).
struct AchievementDialogItem {
    int m_id;            // +0x00
    u8 m_pad04[0x0C];    // +0x04..+0x0F
    RECT m_rc;           // +0x10..+0x1F (written in 0x10010bf0)
    bool m_bVisible;     // +0x20 (written in 0x10010bb0)
};
DECOMP_OFFSET_ASSERT(AchievementDialogItem, m_id, 0x00);
DECOMP_OFFSET_ASSERT(AchievementDialogItem, m_rc, 0x10);
DECOMP_OFFSET_ASSERT(AchievementDialogItem, m_bVisible, 0x20);

struct MenuDialogView {
    u8 m_pad00[0x28];                 // +0x00..+0x27
    bool m_bVisible;                  // +0x28 (0x10011900)
    u8 m_pad29[0x5F];                 // +0x29..+0x87
    AchievementDialogItem** m_items;  // +0x88 (0x10010bcb, 0x10010c25)
    u32 m_itemCount;                  // +0x8C (0x10010bbf, 0x10010c15)
};
DECOMP_OFFSET_ASSERT(MenuDialogView, m_bVisible, 0x28);
DECOMP_OFFSET_ASSERT(MenuDialogView, m_items, 0x88);
DECOMP_OFFSET_ASSERT(MenuDialogView, m_itemCount, 0x8C);

// ---------------------------------------------------------------------------
// combine::STAR_CONTROL (vtable RVA 0xfe684)
// ---------------------------------------------------------------------------
class STAR_CONTROL : public CDXUTControl {
public:
    virtual ~STAR_CONTROL();

    void destroyBody();

    static void operator delete(void* p) { Game_Delete(p); }
};
DECOMP_SIZE_ASSERT(STAR_CONTROL, 0x50);

// ---------------------------------------------------------------------------
// combine::DIALOG_ACHIEVEMENT_ENTRY (vtable RVA 0xfacfc)
// ---------------------------------------------------------------------------
class DIALOG_ACHIEVEMENT_ENTRY : public CDXUTControl {
public:
    virtual ~DIALOG_ACHIEVEMENT_ENTRY();
    virtual void SetVisible(bool bVisible);
    virtual void UpdateRects();

    void destroyBody();

    static void operator delete(void* p) { Game_Delete(p); }
};
DECOMP_SIZE_ASSERT(DIALOG_ACHIEVEMENT_ENTRY, 0x50);

// ---------------------------------------------------------------------------
// combine::DIALOG_ACHIEVEMENTS (vtables RVA 0xfadd8 / 0xfadf8 / 0xfae00)
// RTTI: GUI_DIALOG (+0x00), SINGLETON_OBJECT (+0x28), VIDEOMEMORY_OBJECT (+0x2C).
// ---------------------------------------------------------------------------
typedef void (__stdcall* DialogCloseCallbackFn)(void* ctx);

class DIALOG_ACHIEVEMENTS
    : public GUI_DIALOG
    , public ::SINGLETON_OBJECT<DIALOG_ACHIEVEMENTS>
    , public VIDEOMEMORY_OBJECT {
public:
    DIALOG_ACHIEVEMENTS();
    virtual ~DIALOG_ACHIEVEMENTS();
    virtual bool OnDialogEvent(UINT nEvent, int nControlID, CDXUTControl* pControl);
    virtual HRESULT OnResetDevice();
    virtual void OnLostDevice();

    void destroyBody();
    void resetDeviceImpl();

    static void operator delete(void* p) { Game_Delete(p); }

    DialogCloseCallbackFn m_pCloseCallback; // +0x30 (0x100118f7)
    void* m_pCloseContext;                  // +0x34 (0x100118f4)
    void* m_pScrollBar;                     // +0x38 (0x10011945)
};
DECOMP_OFFSET_ASSERT(DIALOG_ACHIEVEMENTS, m_pCloseCallback, 0x30);
DECOMP_OFFSET_ASSERT(DIALOG_ACHIEVEMENTS, m_pCloseContext, 0x34);
DECOMP_OFFSET_ASSERT(DIALOG_ACHIEVEMENTS, m_pScrollBar, 0x38);
DECOMP_SIZE_ASSERT(DIALOG_ACHIEVEMENTS, 0x3C);

// ---------------------------------------------------------------------------
// combine::DIALOG_CHOOSE_LEVEL (vtables RVA 0xfafc4 / 0xfafe8)
// RTTI: GUI_DIALOG (+0x00), SINGLETON_OBJECT (+0x28).
// ---------------------------------------------------------------------------
struct ChooseLevelEntry {
    u8 m_data[0x1C]; // stride 0x1C (magic 0x92492493 >> 4 == /28 in 0x10013a20)
};
DECOMP_SIZE_ASSERT(ChooseLevelEntry, 0x1C);

class DIALOG_CHOOSE_LEVEL
    : public GUI_DIALOG
    , public ::SINGLETON_OBJECT<DIALOG_CHOOSE_LEVEL> {
public:
    DIALOG_CHOOSE_LEVEL();
    virtual ~DIALOG_CHOOSE_LEVEL();
    virtual bool OnDialogEvent(UINT nEvent, int nControlID, CDXUTControl* pControl);
    virtual void onLevelSelected(const void* pName) = 0; // slot [7] +0x1C (0x10013a3f)

    void destroyBody();

    static void operator delete(void* p) { Game_Delete(p); }

    u8 m_pad2C[0x0C];            // +0x2C..+0x37
    ChooseLevelEntry* m_pFirst;  // +0x38 (0x10013a1d)
    ChooseLevelEntry* m_pLast;   // +0x3C (0x10013a1a)
};
DECOMP_OFFSET_ASSERT(DIALOG_CHOOSE_LEVEL, m_pFirst, 0x38);
DECOMP_OFFSET_ASSERT(DIALOG_CHOOSE_LEVEL, m_pLast, 0x3C);
DECOMP_SIZE_ASSERT(DIALOG_CHOOSE_LEVEL, 0x40);

// ---------------------------------------------------------------------------
// combine::DIALOG_CHOOSE_VEHICLE (vtables RVA 0xfc9d4 / 0xfc9f4)
// RTTI: GUI_DIALOG (+0x00), SINGLETON_OBJECT (+0x28).
// ---------------------------------------------------------------------------
typedef void (__stdcall* ChooseVehicleCallbackFn)(void* owner, const void* name, void* ctx);

class DIALOG_CHOOSE_VEHICLE
    : public GUI_DIALOG
    , public ::SINGLETON_OBJECT<DIALOG_CHOOSE_VEHICLE> {
public:
    DIALOG_CHOOSE_VEHICLE();
    virtual ~DIALOG_CHOOSE_VEHICLE();
    virtual bool OnDialogEvent(UINT nEvent, int nControlID, CDXUTControl* pControl);

    void destroyBody();
    void onFilterChanged();
    void onCategoryChanged(int category);
    void onVehicleHovered(const void* name);

    static void operator delete(void* p) { Game_Delete(p); }

    u8 m_pad2C[0x30];                      // +0x2C..+0x5B
    void* m_pOwner;                        // +0x5C (0x10033c4c)
    int m_nVehicleCount;                   // +0x60 (0x10033c37)
    u8 m_pad64[0x04];                      // +0x64..+0x67
    ChooseVehicleCallbackFn m_pCallback;   // +0x68 (0x10033c4f)
    u8 m_pad6C[0x04];                      // +0x6C..+0x6F
    void* m_pCallbackContext;              // +0x70 (0x10033c49)
};
DECOMP_OFFSET_ASSERT(DIALOG_CHOOSE_VEHICLE, m_pOwner, 0x5C);
DECOMP_OFFSET_ASSERT(DIALOG_CHOOSE_VEHICLE, m_nVehicleCount, 0x60);
DECOMP_OFFSET_ASSERT(DIALOG_CHOOSE_VEHICLE, m_pCallback, 0x68);
DECOMP_OFFSET_ASSERT(DIALOG_CHOOSE_VEHICLE, m_pCallbackContext, 0x70);
DECOMP_SIZE_ASSERT(DIALOG_CHOOSE_VEHICLE, 0x74);

// ---------------------------------------------------------------------------
// combine::DIALOG_GAME_MENU (vtables RVA 0xfb564 / 0xfb584 / 0xfb58c)
// RTTI: GUI_DIALOG (+0x00), SINGLETON_OBJECT (+0x28), VIDEOMEMORY_OBJECT (+0x2C).
// ---------------------------------------------------------------------------
class DIALOG_GAME_MENU
    : public GUI_DIALOG
    , public ::SINGLETON_OBJECT<DIALOG_GAME_MENU>
    , public VIDEOMEMORY_OBJECT {
public:
    DIALOG_GAME_MENU();
    virtual ~DIALOG_GAME_MENU();
    virtual HRESULT OnResetDevice();
    virtual void OnLostDevice();

    void destroyBody();
    void resetDeviceImpl();

    static void operator delete(void* p) { Game_Delete(p); }
};
DECOMP_SIZE_ASSERT(DIALOG_GAME_MENU, 0x30);

// ---------------------------------------------------------------------------
// combine::DIALOG_MOD_PICKER (vtables RVA 0xfbb14 / 0xfbb34)
// RTTI: GUI_DIALOG (+0x00), SINGLETON_OBJECT (+0x28).
// ---------------------------------------------------------------------------
class DIALOG_MOD_PICKER
    : public GUI_DIALOG
    , public ::SINGLETON_OBJECT<DIALOG_MOD_PICKER> {
public:
    DIALOG_MOD_PICKER();
    virtual ~DIALOG_MOD_PICKER();

    void destroyBody();

    static void operator delete(void* p) { Game_Delete(p); }
};
DECOMP_SIZE_ASSERT(DIALOG_MOD_PICKER, 0x2C);

// ---------------------------------------------------------------------------
// combine::DIALOG_MAIN_MENU (vtables RVA 0xfb9a0 / 0xfb9c0 / 0xfb9d0)
// RTTI: GUI_DIALOG (+0x00), VIDEOMEMORY_OBJECT (+0x28), SINGLETON_OBJECT (+0x2C).
// (Note: base order is intentionally swapped vs DIALOG_ACHIEVEMENTS/DIALOG_GAME_MENU.)
// ---------------------------------------------------------------------------
class DIALOG_MAIN_MENU
    : public GUI_DIALOG
    , public VIDEOMEMORY_OBJECT
    , public ::SINGLETON_OBJECT<DIALOG_MAIN_MENU> {
public:
    DIALOG_MAIN_MENU();
    virtual ~DIALOG_MAIN_MENU();
    virtual HRESULT OnResetDevice();
    virtual void OnLostDevice();

    void destroyBody();

    static void operator delete(void* p) { Game_Delete(p); }
};
DECOMP_SIZE_ASSERT(DIALOG_MAIN_MENU, 0x30);

// ---------------------------------------------------------------------------
// ISteamMatchmakingServerListResponse (vtable RVA 0xfc38c at +0x30 of DIALOG_PLAY)
// ---------------------------------------------------------------------------
class ISteamMatchmakingServerListResponse {
public:
    virtual void ServerResponded(void* hRequest, int iServer) = 0;
    virtual void ServerFailedToRespond(void* hRequest, int iServer) = 0;
    virtual void RefreshComplete(void* hRequest, int response) = 0;
};
DECOMP_SIZE_ASSERT(ISteamMatchmakingServerListResponse, 0x04);

// ---------------------------------------------------------------------------
// combine::DIALOG_PLAY (vtables RVA 0xfc354 / 0xfc374 / 0xfc37c / 0xfc38c)
// RTTI: GUI_DIALOG (+0x00), SINGLETON_OBJECT (+0x28), VIDEOMEMORY_OBJECT (+0x2C),
//       ISteamMatchmakingServerListResponse (+0x30).
// ---------------------------------------------------------------------------
class DIALOG_PLAY
    : public GUI_DIALOG
    , public ::SINGLETON_OBJECT<DIALOG_PLAY>
    , public VIDEOMEMORY_OBJECT
    , public ISteamMatchmakingServerListResponse {
public:
    DIALOG_PLAY();
    virtual ~DIALOG_PLAY();
    virtual HRESULT OnResetDevice();
    virtual void OnLostDevice();
    virtual void ServerResponded(void* hRequest, int iServer);
    virtual void ServerFailedToRespond(void* hRequest, int iServer);
    virtual void RefreshComplete(void* hRequest, int response);

    void destroyBody();
    void resetDeviceImpl();

    static void operator delete(void* p) { Game_Delete(p); }

    u8 m_pad34[0x2D];         // +0x34..+0x60
    bool m_bRefreshingLan;    // +0x61 (0x30 + 0x31 in 0x1002870c)
    bool m_bRefreshingNet;    // +0x62 (0x30 + 0x32 in 0x10028713)
    u8 m_pad63[0x95];         // +0x63..+0xF7
    void* m_hLanRequest;      // +0xF8 (0x30 + 0xC8 in 0x10028704)
};
DECOMP_OFFSET_ASSERT(DIALOG_PLAY, m_bRefreshingLan, 0x61);
DECOMP_OFFSET_ASSERT(DIALOG_PLAY, m_bRefreshingNet, 0x62);
DECOMP_OFFSET_ASSERT(DIALOG_PLAY, m_hLanRequest, 0xF8);
DECOMP_SIZE_ASSERT(DIALOG_PLAY, 0xFC);

} // namespace combine
