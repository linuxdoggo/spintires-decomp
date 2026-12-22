#include "game/dialogs_menu.h"

// External helpers matching Game.dll callees.
static void* getGuiManager() {
    typedef void* (__cdecl* GetGuiMgrFn)();
    GetGuiMgrFn fn = reinterpret_cast<GetGuiMgrFn>(0x0040fd90);
    return fn();
}
extern "C" void __fastcall Game_RemoveDialog(void* mgr, void* edx, combine::GUI_DIALOG** ppDialog); // 0x1005e8e0
extern "C" void __stdcall DialogAchievements_Reset(void* self); // 0x10011810
extern "C" void __stdcall DialogPlay_Reset(void* self);         // 0x1002b420

// ---------------------------------------------------------------------------
// combine::STAR_CONTROL (vtable RVA 0xfe684)
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x100735f0 ??_GSTAR_CONTROL@combine@@UAEPAXI@Z size=31
// RELOC: 0x05 REL32 ?destroyBody@STAR_CONTROL@combine@@QAEXXZ
// RELOC: 0x12 REL32 _Game_Delete
combine::STAR_CONTROL::~STAR_CONTROL() {
    destroyBody();
}

// ---------------------------------------------------------------------------
// combine::DIALOG_ACHIEVEMENT_ENTRY (vtable RVA 0xfacfc)
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x10010560 ??_GDIALOG_ACHIEVEMENT_ENTRY@combine@@UAEPAXI@Z size=31
// RELOC: 0x05 REL32 ?destroyBody@DIALOG_ACHIEVEMENT_ENTRY@combine@@QAEXXZ
// RELOC: 0x12 REL32 _Game_Delete
combine::DIALOG_ACHIEVEMENT_ENTRY::~DIALOG_ACHIEVEMENT_ENTRY() {
    destroyBody();
}

// FUNCTION: Game.dll 0x10010bb0 ?SetVisible@DIALOG_ACHIEVEMENT_ENTRY@combine@@UAEX_N@Z size=63
void combine::DIALOG_ACHIEVEMENT_ENTRY::SetVisible(bool bVisible) {
    int id = m_ID;
    m_bVisible = bVisible;
    MenuDialogView* dlg = reinterpret_cast<MenuDialogView*>(m_pDialog);
    u32 count = dlg->m_itemCount;
    for (u32 i = 0; i < count; ++i) {
        AchievementDialogItem* item = dlg->m_items[i];
        if (item->m_id == id) {
            item->m_bVisible = bVisible;
            return;
        }
    }
}

// FUNCTION: Game.dll 0x10010bf0 ?UpdateRects@DIALOG_ACHIEVEMENT_ENTRY@combine@@UAEXXZ size=116
// (Real end is 0x10010c63 retl before int3 padding at 0x10010c64; functions.tsv stops 3B early at 113.)
// RELOC: 0x1e DIR32 __imp__SetRect@20
void combine::DIALOG_ACHIEVEMENT_ENTRY::UpdateRects() {
    SetRect(&m_rcBoundingBox, m_x, m_y, m_x + m_width, m_y + m_height);
    MenuDialogView* dlg = reinterpret_cast<MenuDialogView*>(m_pDialog);
    u32 count = dlg->m_itemCount;
    int id = m_ID;
    for (u32 i = 0; i < count; ++i) {
        AchievementDialogItem* item = dlg->m_items[i];
        if (item->m_id == id) {
            item->m_rc.left = m_x;
            item->m_rc.top = m_y;
            item->m_rc.right = m_x + m_width;
            item->m_rc.bottom = m_y + 0x50;
            return;
        }
    }
}

// ---------------------------------------------------------------------------
// combine::DIALOG_ACHIEVEMENTS (vtables RVA 0xfadd8 / 0xfadf8 / 0xfae00)
// ---------------------------------------------------------------------------

combine::DIALOG_ACHIEVEMENTS::DIALOG_ACHIEVEMENTS() {
}

// FUNCTION: Game.dll 0x10011260 ??_GDIALOG_ACHIEVEMENTS@combine@@UAEPAXI@Z size=31
// FUNCTION: Game.dll 0x10011ac0 ??_EDIALOG_ACHIEVEMENTS@combine@@WCI@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EDIALOG_ACHIEVEMENTS@combine@@UAEPAXI@Z
// FUNCTION: Game.dll 0x10011ad0 ??_EDIALOG_ACHIEVEMENTS@combine@@WCM@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EDIALOG_ACHIEVEMENTS@combine@@UAEPAXI@Z
combine::DIALOG_ACHIEVEMENTS::~DIALOG_ACHIEVEMENTS() {
    destroyBody();
}

// FUNCTION: Game.dll 0x100118e0 ?OnDialogEvent@DIALOG_ACHIEVEMENTS@combine@@UAE_NIHPAVCDXUTControl@@@Z size=74
// RELOC: 0x39 REL32 @Game_RemoveDialog@12
bool combine::DIALOG_ACHIEVEMENTS::OnDialogEvent(UINT nEvent, int, CDXUTControl* pControl) {
    if (nEvent == 0x101 && pControl == 0) {
        m_pCloseCallback(m_pCloseContext);
        MenuDialogView* dlg = reinterpret_cast<MenuDialogView*>(m_pDialog);
        if (dlg->m_bVisible) {
            char* mgr = static_cast<char*>(getGuiManager());
            combine::GUI_DIALOG* self = this;
            Game_RemoveDialog(mgr + 0x28, 0, &self);
            dlg->m_bVisible = false;
        }
    }
    return true;
}

// FUNCTION: Game.dll 0x10011990 ?OnResetDevice@DIALOG_ACHIEVEMENTS@combine@@UAEJXZ size=12
// RELOC: 0x05 REL32 _DialogAchievements_Reset@4
HRESULT combine::DIALOG_ACHIEVEMENTS::OnResetDevice() {
    DialogAchievements_Reset(this);
    return 0;
}

// ---------------------------------------------------------------------------
// combine::DIALOG_CHOOSE_LEVEL (vtables RVA 0xfafc4 / 0xfafe8)
// ---------------------------------------------------------------------------

combine::DIALOG_CHOOSE_LEVEL::DIALOG_CHOOSE_LEVEL() {
}

// FUNCTION: Game.dll 0x10013e40 ??_GDIALOG_CHOOSE_LEVEL@combine@@UAEPAXI@Z size=30
// RELOC: 0x04 REL32 ?destroyBody@DIALOG_CHOOSE_LEVEL@combine@@QAEXXZ
// RELOC: 0x11 REL32 _Game_Delete
// FUNCTION: Game.dll 0x10013ea0 ??_EDIALOG_CHOOSE_LEVEL@combine@@WCI@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EDIALOG_CHOOSE_LEVEL@combine@@UAEPAXI@Z
combine::DIALOG_CHOOSE_LEVEL::~DIALOG_CHOOSE_LEVEL() {
    destroyBody();
}

// FUNCTION: Game.dll 0x10013a00 ?OnDialogEvent@DIALOG_CHOOSE_LEVEL@combine@@UAE_NIHPAVCDXUTControl@@@Z size=120
// RELOC: 0x5d REL32 @Game_RemoveDialog@12
bool combine::DIALOG_CHOOSE_LEVEL::OnDialogEvent(UINT nEvent, int nControlID, CDXUTControl* pControl) {
    if (nEvent == 0x101 && nControlID >= 10 && nControlID < 10 + (int)(m_pLast - m_pFirst)) {
        onLevelSelected(reinterpret_cast<const char*>(pControl) + 0x64);
        char* mgr = static_cast<char*>(getGuiManager());
        combine::GUI_DIALOG* self = this;
        Game_RemoveDialog(mgr + 0x28, 0, &self);
        return false;
    }
    return true;
}

// ---------------------------------------------------------------------------
// combine::DIALOG_CHOOSE_VEHICLE (vtables RVA 0xfc9d4 / 0xfc9f4)
// ---------------------------------------------------------------------------

combine::DIALOG_CHOOSE_VEHICLE::DIALOG_CHOOSE_VEHICLE() {
}

// FUNCTION: Game.dll 0x10033b10 ??_GDIALOG_CHOOSE_VEHICLE@combine@@UAEPAXI@Z size=30
// RELOC: 0x04 REL32 ?destroyBody@DIALOG_CHOOSE_VEHICLE@combine@@QAEXXZ
// RELOC: 0x11 REL32 _Game_Delete
// FUNCTION: Game.dll 0x100352c0 ??_EDIALOG_CHOOSE_VEHICLE@combine@@WCI@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EDIALOG_CHOOSE_VEHICLE@combine@@UAEPAXI@Z
combine::DIALOG_CHOOSE_VEHICLE::~DIALOG_CHOOSE_VEHICLE() {
    destroyBody();
}

// External helpers for DIALOG_CHOOSE_VEHICLE::OnDialogEvent (0x10034120, 0x10034660).
extern "C" void __stdcall DialogChooseVehicle_OnCategoryChanged(combine::DIALOG_CHOOSE_VEHICLE* self, int category); // 0x10034120
extern "C" void __stdcall DialogChooseVehicle_OnVehicleHovered(combine::DIALOG_CHOOSE_VEHICLE* self, const void* name); // 0x10034660

// FUNCTION: Game.dll 0x10033c00 ?OnDialogEvent@DIALOG_CHOOSE_VEHICLE@combine@@UAE_NIHPAVCDXUTControl@@@Z size=124
// RELOC: 0x16 REL32 ?onFilterChanged@DIALOG_CHOOSE_VEHICLE@combine@@QAEXXZ
// RELOC: 0x2a REL32 _DialogChooseVehicle_OnCategoryChanged@8
// RELOC: 0x70 REL32 _DialogChooseVehicle_OnVehicleHovered@8
bool combine::DIALOG_CHOOSE_VEHICLE::OnDialogEvent(UINT nEvent, int nControlID, CDXUTControl* pControl) {
    if (nEvent == 0x801) {
        onFilterChanged();
    } else if (nEvent == 0x602) {
        DialogChooseVehicle_OnCategoryChanged(this, *reinterpret_cast<const int*>(reinterpret_cast<const char*>(pControl) + 0x50));
    }
    if (nControlID >= 3 && nControlID < 3 + m_nVehicleCount) {
        if (nEvent == 0x101) {
            m_pCallback(m_pOwner, reinterpret_cast<const char*>(pControl) + 0x64, m_pCallbackContext);
            return false;
        }
        if (nEvent == 0x1000) {
            DialogChooseVehicle_OnVehicleHovered(this, reinterpret_cast<const char*>(pControl) + 0x64);
        }
    }
    return true;
}

// ---------------------------------------------------------------------------
// combine::DIALOG_GAME_MENU (vtables RVA 0xfb564 / 0xfb584 / 0xfb58c)
// ---------------------------------------------------------------------------

combine::DIALOG_GAME_MENU::DIALOG_GAME_MENU() {
}

// FUNCTION: Game.dll 0x1001a960 ??_GDIALOG_GAME_MENU@combine@@UAEPAXI@Z size=31
// FUNCTION: Game.dll 0x1001b0c0 ??_EDIALOG_GAME_MENU@combine@@WCI@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EDIALOG_GAME_MENU@combine@@UAEPAXI@Z
// FUNCTION: Game.dll 0x1001b0d0 ??_EDIALOG_GAME_MENU@combine@@WCM@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EDIALOG_GAME_MENU@combine@@UAEPAXI@Z
combine::DIALOG_GAME_MENU::~DIALOG_GAME_MENU() {
    destroyBody();
}

// FUNCTION: Game.dll 0x1001ad20 ?OnResetDevice@DIALOG_GAME_MENU@combine@@UAEJXZ size=11
HRESULT combine::DIALOG_GAME_MENU::OnResetDevice() {
    resetDeviceImpl();
    return 0;
}

// ---------------------------------------------------------------------------
// combine::DIALOG_MOD_PICKER (vtables RVA 0xfbb14 / 0xfbb34)
// ---------------------------------------------------------------------------

combine::DIALOG_MOD_PICKER::DIALOG_MOD_PICKER() {
}

// FUNCTION: Game.dll 0x10023c70 ??_GDIALOG_MOD_PICKER@combine@@UAEPAXI@Z size=30
// RELOC: 0x04 REL32 ?destroyBody@DIALOG_MOD_PICKER@combine@@QAEXXZ
// RELOC: 0x11 REL32 _Game_Delete
// FUNCTION: Game.dll 0x10026dd0 ??_EDIALOG_MOD_PICKER@combine@@WCI@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EDIALOG_MOD_PICKER@combine@@UAEPAXI@Z
combine::DIALOG_MOD_PICKER::~DIALOG_MOD_PICKER() {
    destroyBody();
}

// ---------------------------------------------------------------------------
// combine::DIALOG_MAIN_MENU (vtables RVA 0xfb9a0 / 0xfb9c0 / 0xfb9d0)
// ---------------------------------------------------------------------------

combine::DIALOG_MAIN_MENU::DIALOG_MAIN_MENU() {
}

// FUNCTION: Game.dll 0x10020c60 ??_GDIALOG_MAIN_MENU@combine@@UAEPAXI@Z size=30
// RELOC: 0x04 REL32 ?destroyBody@DIALOG_MAIN_MENU@combine@@QAEXXZ
// RELOC: 0x11 REL32 _Game_Delete
// FUNCTION: Game.dll 0x10023320 ??_EDIALOG_MAIN_MENU@combine@@WCI@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EDIALOG_MAIN_MENU@combine@@UAEPAXI@Z
// FUNCTION: Game.dll 0x10023330 ??_EDIALOG_MAIN_MENU@combine@@WCM@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EDIALOG_MAIN_MENU@combine@@UAEPAXI@Z
combine::DIALOG_MAIN_MENU::~DIALOG_MAIN_MENU() {
    destroyBody();
}

// ---------------------------------------------------------------------------
// combine::DIALOG_PLAY (vtables RVA 0xfc354 / 0xfc374 / 0xfc37c / 0xfc38c)
// ---------------------------------------------------------------------------

combine::DIALOG_PLAY::DIALOG_PLAY() {
}

// FUNCTION: Game.dll 0x100280a0 ??_GDIALOG_PLAY@combine@@UAEPAXI@Z size=30
// RELOC: 0x04 REL32 ?destroyBody@DIALOG_PLAY@combine@@QAEXXZ
// RELOC: 0x11 REL32 _Game_Delete
combine::DIALOG_PLAY::~DIALOG_PLAY() {
    destroyBody();
}

// FUNCTION: Game.dll 0x10027b20 ?OnResetDevice@DIALOG_PLAY@combine@@UAEJXZ size=12
// RELOC: 0x05 REL32 _DialogPlay_Reset@4
HRESULT combine::DIALOG_PLAY::OnResetDevice() {
    DialogPlay_Reset(this);
    return 0;
}

// FUNCTION: Game.dll 0x100286f0 ?ServerFailedToRespond@DIALOG_PLAY@combine@@UAEXPAXH@Z size=3
void combine::DIALOG_PLAY::ServerFailedToRespond(void*, int) {
}

// FUNCTION: Game.dll 0x10028700 ?RefreshComplete@DIALOG_PLAY@combine@@UAEXPAXH@Z size=26
void combine::DIALOG_PLAY::RefreshComplete(void* hRequest, int) {
    if (hRequest == m_hLanRequest) {
        m_bRefreshingLan = false;
    } else {
        m_bRefreshingNet = false;
    }
}
