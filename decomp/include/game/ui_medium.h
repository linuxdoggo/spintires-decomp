#pragma once

#include "game/game_controls.h"

namespace combine {

// Entry in CDXUTDialog control-rect list (+0x7C data, +0x80 size)
// Verified from VEHICLE_PREVIEW_ANIMATED::UpdateRects (0x10086440).
struct PreviewLayoutItem {
    int m_id;         // +0x00
    u8 m_pad04[0x10]; // +0x04..+0x13
    int m_x;          // +0x14
    int m_y;          // +0x18
    int m_width;      // +0x1C
    int m_height;     // +0x20
    int m_unk24;      // +0x24 (set to 1)
    int m_unk28;      // +0x28 (set to 5)
    int m_unk2C;      // +0x2C (set to 6)
};
DECOMP_OFFSET_ASSERT(PreviewLayoutItem, m_id, 0x00);
DECOMP_OFFSET_ASSERT(PreviewLayoutItem, m_x, 0x14);
DECOMP_OFFSET_ASSERT(PreviewLayoutItem, m_y, 0x18);
DECOMP_OFFSET_ASSERT(PreviewLayoutItem, m_width, 0x1C);
DECOMP_OFFSET_ASSERT(PreviewLayoutItem, m_height, 0x20);
DECOMP_OFFSET_ASSERT(PreviewLayoutItem, m_unk24, 0x24);
DECOMP_OFFSET_ASSERT(PreviewLayoutItem, m_unk28, 0x28);
DECOMP_OFFSET_ASSERT(PreviewLayoutItem, m_unk2C, 0x2C);

struct UiMediumDialogView {
    u8 m_pad00[0x7C];             // +0x00..+0x7B
    PreviewLayoutItem** m_items;  // +0x7C (0x10086486)
    u32 m_itemCount;              // +0x80 (0x1008647a)
    u8 m_pad84[0x10];             // +0x84..+0x93
    CDXUTControl** m_controls;    // +0x94 (0x10024c10)
    int m_controlCount;           // +0x98 (0x10024c03)
};
DECOMP_OFFSET_ASSERT(UiMediumDialogView, m_items, 0x7C);
DECOMP_OFFSET_ASSERT(UiMediumDialogView, m_itemCount, 0x80);
DECOMP_OFFSET_ASSERT(UiMediumDialogView, m_controls, 0x94);
DECOMP_OFFSET_ASSERT(UiMediumDialogView, m_controlCount, 0x98);

// Minimal SSO string view matching MSVC 9.0 std::string / std::wstring (size 0x1C).
struct UiMsvcStringView {
    u32 m_proxy;        // +0x00
    union {
        char m_buf[16]; // +0x04..+0x13
        char* m_ptr;    // +0x04
    } m_bx;
    u32 m_size;         // +0x14
    u32 m_res;          // +0x18 (0x1001d084: cmp [eax+0x18], 0x10)
};
DECOMP_OFFSET_ASSERT(UiMsvcStringView, m_bx, 0x04);
DECOMP_OFFSET_ASSERT(UiMsvcStringView, m_size, 0x14);
DECOMP_OFFSET_ASSERT(UiMsvcStringView, m_res, 0x18);
DECOMP_SIZE_ASSERT(UiMsvcStringView, 0x1C);

// Minimal view of the preview orbit camera/controller owned by DIALOG_CHOOSE_VEHICLE (+0x6C).
// Verified from 0x100346d0 (WM_RBUTTONDOWN / WM_MOUSEMOVE / WM_RBUTTONUP).
struct VehiclePreviewOrbit {
    u8 m_pad00[0xCC];    // +0x00..+0xCB
    u32 m_dragStartX;    // +0xCC (0x10034781)
    u32 m_dragStartY;    // +0xD0 (0x10034787)
    bool m_bDragging;    // +0xD4 (0x10034762, 0x1003477a, 0x100347bd)
    bool m_bUnkD5;       // +0xD5 (0x10034769)
};
DECOMP_OFFSET_ASSERT(VehiclePreviewOrbit, m_dragStartX, 0xCC);
DECOMP_OFFSET_ASSERT(VehiclePreviewOrbit, m_dragStartY, 0xD0);
DECOMP_OFFSET_ASSERT(VehiclePreviewOrbit, m_bDragging, 0xD4);
DECOMP_OFFSET_ASSERT(VehiclePreviewOrbit, m_bUnkD5, 0xD5);

// Minimal mod manager global layout referenced by DIALOG_MOD_PICKER::updateButtons (0x10024c00).
struct ModListView {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    char* m_pFirst;     // +0x0C -> 0xB0
    char* m_pLast;      // +0x10 -> 0xB4
    int size() const { return static_cast<int>((m_pLast - m_pFirst) / 0x28); }
};
DECOMP_OFFSET_ASSERT(ModListView, m_pFirst, 0x0C);
DECOMP_OFFSET_ASSERT(ModListView, m_pLast, 0x10);
struct ModManagerView {
    u8 m_pad00[0xA4];       // +0x00..+0xA3
    ModListView m_modList;  // +0xA4
};
DECOMP_OFFSET_ASSERT(ModManagerView, m_modList, 0xA4);

// Minimal Steam matchmaking state view referenced by DIALOG_PLAY::update (0x1002b2d0).
struct SteamMatchStateView {
    u8 m_pad00[0x08];   // +0x00..+0x07
    int m_status;       // +0x08 (3 == joined, 4 == failed)
};
DECOMP_OFFSET_ASSERT(SteamMatchStateView, m_status, 0x08);

// Minimal sub-object at +0x64 of list box item in DIALOG_LANGUAGE::OnDialogEvent (0x1001d050).
struct LanguageComboBoxView {
    u8 m_pad00[0x64];   // +0x00..+0x63
    int m_selectedIdx;  // +0x64 (0x1001d074)
};
DECOMP_OFFSET_ASSERT(LanguageComboBoxView, m_selectedIdx, 0x64);

// ---------------------------------------------------------------------------
// Wave 4 medium UI classes (distinct names to avoid colliding with Wave 2/3 headers).
// ---------------------------------------------------------------------------
class DialogAchievementsMsg : public GUI_DIALOG {
public:
    virtual bool MsgProc(void* hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam); // 0x10011930

    u8 m_pad28[0x10];    // +0x28..+0x37
    void* m_pScrollBar;  // +0x38 (0x10011945)
};
DECOMP_OFFSET_ASSERT(DialogAchievementsMsg, m_pScrollBar, 0x38);
DECOMP_SIZE_ASSERT(DialogAchievementsMsg, 0x3C);

class DialogLanguageEvent : public GUI_DIALOG {
public:
    virtual bool OnDialogEvent(UINT nEvent, int nControlID, CDXUTControl* pControl); // 0x1001d050

    u8 m_pad28[0x04];    // +0x28..+0x2B
    u8 m_langData;       // +0x2C (passed to 0x10027b30)
};
DECOMP_OFFSET_ASSERT(DialogLanguageEvent, m_langData, 0x2C);

class DialogChooseLevelMsg : public GUI_DIALOG {
public:
    virtual bool MsgProc(void* hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam); // 0x10013a80

    u8 m_pad28[0x1C];    // +0x28..+0x43
    void* m_pScrollBar;  // +0x44 (0x10013ad8)
};
DECOMP_OFFSET_ASSERT(DialogChooseLevelMsg, m_pScrollBar, 0x44);
DECOMP_SIZE_ASSERT(DialogChooseLevelMsg, 0x48);

class DialogChooseVehicleMsg : public GUI_DIALOG {
public:
    virtual bool MsgProc(void* hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam); // 0x100346d0

    u8 m_pad28[0x3C];              // +0x28..+0x63
    void* m_pScrollBar;            // +0x64 (0x1003472c)
    u8 m_pad68[0x04];              // +0x68..+0x6B
    VehiclePreviewOrbit* m_pOrbit; // +0x6C (0x1003475b, 0x10034797, 0x100347b6)
};
DECOMP_OFFSET_ASSERT(DialogChooseVehicleMsg, m_pScrollBar, 0x64);
DECOMP_OFFSET_ASSERT(DialogChooseVehicleMsg, m_pOrbit, 0x6C);
DECOMP_SIZE_ASSERT(DialogChooseVehicleMsg, 0x70);

class DialogModPickerUpdate : public GUI_DIALOG {
public:
    void updateButtons(void* arg); // 0x10024c00
};
DECOMP_SIZE_ASSERT(DialogModPickerUpdate, 0x28);

class VehiclePreviewAnimatedLayout : public CDXUTControl {
public:
    virtual void UpdateRects(); // 0x10086440
};
DECOMP_SIZE_ASSERT(VehiclePreviewAnimatedLayout, 0x50);

typedef void (__stdcall* DialogPlayJoinCallbackFn)(void* ctx);

class DialogPlayUpdate : public GUI_DIALOG {
public:
    void update(); // 0x1002b2d0

    u8 m_pad28[0x0C];                     // +0x28..+0x33
    int m_state;                          // +0x34 (2 == browsing, 3 == connecting)
    DialogPlayJoinCallbackFn m_pOnJoined; // +0x38 (0x1002b3f1)
    void* m_pOnJoinedContext;             // +0x3C (0x1002b3ee)
    GUI_DIALOG* m_pConnectingDialog;      // +0x40 (0x1002b3d8)
    int m_statusBannerState;              // +0x44 (1 == steam required, 3 == no games, 4 == has games)
    u8 m_pad48[0x18];                     // +0x48..+0x5F
    bool m_bBusy60;                       // +0x60
    bool m_bRefreshingLan;                // +0x61
    bool m_bRefreshingNet;                // +0x62
    u8 m_pad63[0x01];                     // +0x63
};
DECOMP_OFFSET_ASSERT(DialogPlayUpdate, m_state, 0x34);
DECOMP_OFFSET_ASSERT(DialogPlayUpdate, m_pOnJoined, 0x38);
DECOMP_OFFSET_ASSERT(DialogPlayUpdate, m_pOnJoinedContext, 0x3C);
DECOMP_OFFSET_ASSERT(DialogPlayUpdate, m_pConnectingDialog, 0x40);
DECOMP_OFFSET_ASSERT(DialogPlayUpdate, m_statusBannerState, 0x44);
DECOMP_OFFSET_ASSERT(DialogPlayUpdate, m_bBusy60, 0x60);
DECOMP_OFFSET_ASSERT(DialogPlayUpdate, m_bRefreshingLan, 0x61);
DECOMP_OFFSET_ASSERT(DialogPlayUpdate, m_bRefreshingNet, 0x62);
DECOMP_SIZE_ASSERT(DialogPlayUpdate, 0x64);

} // namespace combine

// External globals / helpers referenced by Wave 4 ui_medium functions.
extern "C" combine::ModManagerView* g_pModManager;              // 0x00ccf03c
extern "C" combine::SteamMatchStateView** g_ppSteamMatchState;  // Game.dll 0x10119854

// LTCG-rewritten callees: modeled with the closest standard ABI (see ui_medium.cpp notes).
extern "C" bool __fastcall DXUTDialog_MsgProc_UIM(CDXUTDialog* pDialog, void* hWnd, void* edx, UINT uMsg, WPARAM wParam, LPARAM lParam); // 0x100e0c00
extern "C" void __fastcall DXUTScrollBar_Scroll(void* pScrollBar, void* edx, int nDelta); // 0x100dca80
extern "C" bool __stdcall DXUTDialog_PtInRect(CDXUTDialog* pDialog, int x, int y); // 0x100da160
extern "C" CDXUTControl* __stdcall DXUTDialog_GetControl(CDXUTDialog* pDialog, int id); // 0x100dbff0
extern "C" combine::UiMsvcStringView* __fastcall Language_GetCode(void* langData, int idx); // 0x10027b30
extern "C" void __stdcall Language_Apply(const char* code); // 0x100601e0
extern "C" combine::GUI_DIALOG** __cdecl DialogChooseLevel_GetSingleton(); // 0x10013c40
extern "C" combine::GUI_DIALOG** __cdecl DialogChooseVehicle_GetSingleton(); // 0x10034ac0
extern "C" void __stdcall VehiclePreviewOrbit_OnMouseMove(combine::VehiclePreviewOrbit* orbit, int y, int x); // 0x10085fd0
extern "C" void __stdcall VehiclePreviewAnimated_Rebuild(CDXUTControl* ctrl); // 0x10086600
extern "C" void __stdcall DXUTStatic_Clear(CDXUTControl* ctrl); // 0x100e2170
extern "C" void __stdcall DXUTListBox_Clear(CDXUTControl* ctrl); // 0x100df030
extern "C" const wchar_t* __stdcall Game_Localize(const char* key); // 0x10060d90
extern "C" void __stdcall DXUTStatic_SetText(CDXUTControl* ctrl, const wchar_t* text); // 0x100e3ce0
extern "C" void __stdcall DXUTListBox_AddItem(CDXUTControl* ctrl, const wchar_t* text); // 0x100e22d0
extern "C" bool __cdecl DialogPlay_HasGames(); // 0x1002de10
extern "C" void __stdcall DialogPlay_SetState(combine::DialogPlayUpdate* self, int state); // 0x1002bf10
extern "C" void __stdcall DialogPlay_Finish(int flag); // 0x10029c60
