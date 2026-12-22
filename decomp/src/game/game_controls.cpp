#include "game/game_controls.h"

// External helper declarations matching Game.dll callees.
extern "C" bool __fastcall DXUTDialog_MsgProc(CDXUTDialog* pDialog, void* edx, void* hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam); // 0x100e0c00

// ---------------------------------------------------------------------------
// combine::PICTURE_CONTROL_WITH_TOOLTIP (vtable RVA 0xfe41c)
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x10071c20 ??_GPICTURE_CONTROL_WITH_TOOLTIP@combine@@UAEPAXI@Z size=30
// RELOC: 0x04 REL32 ?destroyBody@PICTURE_CONTROL_WITH_TOOLTIP@combine@@QAEXXZ
// RELOC: 0x11 REL32 _Game_Delete
combine::PICTURE_CONTROL_WITH_TOOLTIP::~PICTURE_CONTROL_WITH_TOOLTIP() {
    destroyBody();
}

// FUNCTION: Game.dll 0x10071d40 ?SetVisible@PICTURE_CONTROL_WITH_TOOLTIP@combine@@UAEX_N@Z size=22
void combine::PICTURE_CONTROL_WITH_TOOLTIP::SetVisible(bool bVisible) {
    m_bVisible = bVisible;
    m_pVisual->m_bVisible = bVisible;
    m_pOverlay->m_bVisible = bVisible;
}

// FUNCTION: Game.dll 0x10071d60 ?HandleMouse@PICTURE_CONTROL_WITH_TOOLTIP@combine@@UAE_NIUtagPOINT@@IJ@Z size=33
// RELOC: 0x17 REL32 ?onMouseMove@PICTURE_CONTROL_WITH_TOOLTIP@combine@@QAEXUtagPOINT@@@Z
bool combine::PICTURE_CONTROL_WITH_TOOLTIP::HandleMouse(UINT uMsg, POINT pt, WPARAM, LPARAM) {
    if (uMsg == 0x200) {
        onMouseMove(pt);
    }
    return false;
}

// FUNCTION: Game.dll 0x10071d90 ?Render@PICTURE_CONTROL_WITH_TOOLTIP@combine@@UAEXM@Z size=54
void combine::PICTURE_CONTROL_WITH_TOOLTIP::Render(float fElapsedTime) {
    if (GetVisible()) {
        GameDXUTDialogView* dlg = reinterpret_cast<GameDXUTDialogView*>(m_pDialog);
        dlg->m_pManager->m_pSprite->Flush();
        m_tooltip.Render(fElapsedTime);
    }
}

// FUNCTION: Game.dll 0x10071dd0 ?UpdateRects@PICTURE_CONTROL_WITH_TOOLTIP@combine@@UAEXXZ size=123
// RELOC: 0x1e DIR32 __imp__SetRect@20
void combine::PICTURE_CONTROL_WITH_TOOLTIP::UpdateRects() {
    SetRect(&m_rcBoundingBox, m_x, m_y, m_x + m_width, m_y + m_height);
    if (m_pVisual != 0) {
        m_pVisual->m_x = m_x;
        m_pVisual->m_y = m_y;
        GameDXUTDialogView* dlg = reinterpret_cast<GameDXUTDialogView*>(m_pDialog);
        if (dlg->m_bCaption) {
            m_pVisual->m_y += dlg->m_nCaptionHeight;
        }
        m_pVisual->m_width = m_width;
        m_pVisual->m_height = m_height;
    }
    if (m_pOverlay != 0) {
        m_pOverlay->m_rc = m_rcBoundingBox;
    }
}

// FUNCTION: Game.dll 0x10071e50 ?OnMouseEnter@PICTURE_CONTROL_WITH_TOOLTIP@combine@@UAEXXZ size=18
void combine::PICTURE_CONTROL_WITH_TOOLTIP::OnMouseEnter() {
    m_bMouseOver = true;
    m_tooltip.SetVisible(true);
}

// FUNCTION: Game.dll 0x10071e70 ?OnMouseLeave@PICTURE_CONTROL_WITH_TOOLTIP@combine@@UAEXXZ size=18
void combine::PICTURE_CONTROL_WITH_TOOLTIP::OnMouseLeave() {
    m_bMouseOver = false;
    m_tooltip.SetVisible(false);
}

// ---------------------------------------------------------------------------
// combine::VEHICLE_PREVIEW_ANIMATED (vtables RVA 0xff954 and 0xff9a8)
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x100859b0 ??_GVEHICLE_PREVIEW_ANIMATED@combine@@UAEPAXI@Z size=31
// FUNCTION: Game.dll 0x10086b30 ??_EVEHICLE_PREVIEW_ANIMATED@combine@@WFA@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EVEHICLE_PREVIEW_ANIMATED@combine@@UAEPAXI@Z
combine::VEHICLE_PREVIEW_ANIMATED::~VEHICLE_PREVIEW_ANIMATED() {
    destroyBody();
}

// FUNCTION: Game.dll 0x10086410 ?OnResetDevice@VEHICLE_PREVIEW_ANIMATED@combine@@UAEJXZ size=19
HRESULT combine::VEHICLE_PREVIEW_ANIMATED::OnResetDevice() {
    resetDeviceImpl1();
    resetDeviceImpl2();
    return 0;
}

// FUNCTION: Game.dll 0x10086430 ?OnLostDevice@VEHICLE_PREVIEW_ANIMATED@combine@@UAEXXZ size=11
void combine::VEHICLE_PREVIEW_ANIMATED::OnLostDevice() {
    lostDeviceImpl();
}

// ---------------------------------------------------------------------------
// combine::PreviewButtonBase / VEHICLE_PREVIEW_TINY / GAME_LEVEL_CONTROL
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x10086d30 ?ReleaseResources@PreviewButtonBase@combine@@UAEXXZ size=67
void combine::PreviewButtonBase::ReleaseResources() {
    IUnknownView* tex = m_pTexture;
    if (tex != 0) {
        tex->Release();
        m_pTexture = 0;
    }
    GameRefCountedObject* res = m_pResource;
    if (res != 0) {
        res->m_refCount -= 1;
        if (res->m_refCount == 0) {
            delete res;
        }
        m_pResource = 0;
    }
}

// FUNCTION: Game.dll 0x10087170 ?OnInit@VEHICLE_PREVIEW_TINY@combine@@UAEJXZ size=57
// RELOC: 0x09 REL32 _DXUT_InitDefaultElements@12
// RELOC: 0x31 REL32 @DXUT_BlendColorInit@12
HRESULT combine::VEHICLE_PREVIEW_TINY::OnInit() {
    DXUT_InitDefaultElements(this, 0, 0);
    CDXUTElement* elem = m_Elements.m_pData[0];
    elem->iFont = 4;
    elem->dwTextFormat = 5;
    DXUT_BlendColorInit(&elem->FontColor, 0xfff0eeeb, 0xffa0a0a0);
    return 0;
}

// FUNCTION: Game.dll 0x100871b0 ?OnMouseEnter@VEHICLE_PREVIEW_TINY@combine@@UAEXXZ size=69
// RELOC: 0x02 DIR32 _g_pSoundCallback
// RELOC: 0x1c DIR32 _g_pSoundCallbackContext
// RELOC: 0x25 DIR32 _g_pSoundCallback
void combine::VEHICLE_PREVIEW_TINY::OnMouseEnter() {
    if (g_pSoundCallback != 0) {
        m_bMouseOver = true;
        if (CanHaveFocus()) {
            g_pSoundCallback(1, g_pSoundCallbackContext);
        }
    } else {
        m_bMouseOver = true;
    }
    GameDXUTDialogView* dlg = reinterpret_cast<GameDXUTDialogView*>(m_pDialog);
    if (dlg->m_pCallbackEvent != 0) {
        dlg->m_pCallbackEvent(0x1000, m_ID, this, dlg->m_pCallbackEventUserContext);
    }
}

// FUNCTION: Game.dll 0x10086d80 ?RefreshPreview@VEHICLE_PREVIEW_TINY@combine@@UAEXXZ size=15
void combine::VEHICLE_PREVIEW_TINY::RefreshPreview() {
    refreshStep();
    refreshStep();
}

// FUNCTION: Game.dll 0x1005ae30 ?OnInit@GAME_LEVEL_CONTROL@combine@@UAEJXZ size=154
// RELOC: 0x09 REL32 _DXUT_InitDefaultElements@12
// RELOC: 0x39 REL32 @DXUT_BlendColorInit@12
// RELOC: 0x69 REL32 @DXUT_BlendColorInit@12
// RELOC: 0x92 REL32 @DXUT_BlendColorInit@12
HRESULT combine::GAME_LEVEL_CONTROL::OnInit() {
    DXUT_InitDefaultElements(this, 1, 0);
    CDXUTElement* elem;
    if (m_nState == 0) {
        elem = m_Elements.m_pData[0];
        elem->iFont = 8;
        elem->dwTextFormat = 1;
        DXUT_BlendColorInit(&elem->FontColor, 0xa0f0eeeb, 0xffa0a0a0);
        elem = m_Elements.m_pData[1];
        elem->iFont = 2;
    } else {
        elem = m_Elements.m_pData[0];
        elem->iFont = 4;
        elem->dwTextFormat = 5;
        DXUT_BlendColorInit(&elem->FontColor, 0xfff0eeeb, 0xffa0a0a0);
        elem = m_Elements.m_pData[1];
        elem->iFont = 1;
    }
    elem->dwTextFormat = 0;
    DXUT_BlendColorInit(&elem->FontColor, 0xfff0eeeb, 0xffa0a0a0);
    return 0;
}

// FUNCTION: Game.dll 0x1005ab00 ?RefreshLevel@GAME_LEVEL_CONTROL@combine@@UAEXXZ size=10
void combine::GAME_LEVEL_CONTROL::RefreshLevel() {
    refreshLevelImpl();
}

// ---------------------------------------------------------------------------
// Dialog hierarchy: GUI_DIALOG / DIALOG_LANGUAGE / DIALOG_ADS / DIALOG_MESSAGEBOX
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x1005e2e0 ?MsgProc@GUI_DIALOG@combine@@UAE_NPAXIIJ@Z size=19
// RELOC: 0x0f REL32 _DXUTDialog_MsgProc
bool combine::GUI_DIALOG::MsgProc(void* hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (m_bDisabled) {
        return false;
    }
    return DXUTDialog_MsgProc(m_pDialog, 0, hWnd, uMsg, wParam, lParam);
}

combine::DIALOG_LANGUAGE::DIALOG_LANGUAGE() {
}

// FUNCTION: Game.dll 0x1001cfc0 ??_GDIALOG_LANGUAGE@combine@@UAEPAXI@Z size=31
// FUNCTION: Game.dll 0x1001d920 ??_EDIALOG_LANGUAGE@combine@@WCI@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EDIALOG_LANGUAGE@combine@@UAEPAXI@Z
combine::DIALOG_LANGUAGE::~DIALOG_LANGUAGE() {
}

// FUNCTION: Game.dll 0x1001d2c0 ??_G?$SINGLETON_OBJECT@VDIALOG_LANGUAGE@combine@@@@UAEPAXI@Z size=42
// Note: emitted automatically via SINGLETON_OBJECT<DIALOG_LANGUAGE> vtable.

combine::DIALOG_ADS::DIALOG_ADS() {
}

// FUNCTION: Game.dll 0x10011c00 ??_GDIALOG_ADS@combine@@UAEPAXI@Z size=31
// FUNCTION: Game.dll 0x10012fe0 ??_EDIALOG_ADS@combine@@WCI@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EDIALOG_ADS@combine@@UAEPAXI@Z
combine::DIALOG_ADS::~DIALOG_ADS() {
}

// FUNCTION: Game.dll 0x10011ae0 ?OnDialogEvent@DIALOG_ADS@combine@@UAE_NIHPAVCDXUTControl@@@Z size=31
// RELOC: 0x15 REL32 ?onConfirm@DIALOG_ADS@combine@@QAEXXZ
bool combine::DIALOG_ADS::OnDialogEvent(UINT nEvent, int nControlID, CDXUTControl*) {
    if (nEvent == 0x101 && nControlID == 1) {
        onConfirm();
    }
    return true;
}

// FUNCTION: Game.dll 0x10012740 ??_G?$SINGLETON_OBJECT@VDIALOG_ADS@combine@@@@UAEPAXI@Z size=42

extern "C" void __stdcall GUI_DIALOG_Unregister1(combine::GUI_DIALOG** self); // 0x1005e8e0
extern "C" void __stdcall GUI_DIALOG_Unregister2(combine::GUI_DIALOG** self); // 0x1006d000
extern "C" void __stdcall DXUTDialog_Destroy(CDXUTDialog* pDialog);             // 0x100e2ea0

// FUNCTION: Game.dll 0x100235d0 ??_GGUI_DIALOG@combine@@UAEPAXI@Z size=30
// RELOC: 0x04 REL32 ??1GUI_DIALOG@combine@@UAE@XZ
// RELOC: 0x11 REL32 _Game_Delete
#pragma auto_inline(off)
combine::GUI_DIALOG::~GUI_DIALOG() {
    combine::GUI_DIALOG* self = this;
    GUI_DIALOG_Unregister1(&self);
    self = this;
    GUI_DIALOG_Unregister2(&self);
    if (m_pDialog != 0) {
        DXUTDialog_Destroy(m_pDialog);
        Game_Delete(m_pDialog);
        m_pDialog = 0;
    }
}
#pragma auto_inline(on)

// FUNCTION: Game.dll 0x10023610 ?OnDialogEvent@DIALOG_MESSAGEBOX@combine@@UAE_NIHPAVCDXUTControl@@@Z size=56
bool combine::DIALOG_MESSAGEBOX::OnDialogEvent(UINT, int nControlID, CDXUTControl*) {
    bool ret = true;
    switch (nControlID) {
    case 1:
        if (m_pCallback != 0) {
            return m_pCallback(1, m_pCallbackUserContext);
        }
        return false;
    case 2:
        if (m_pCallback != 0) {
            return m_pCallback(0, m_pCallbackUserContext);
        }
        return false;
    }
    return ret;
}

// FUNCTION: Game.dll 0x10012730 ?GetCallbackSizeBytes@CCallback_GameOverlayActivated@combine@@UAEHXZ size=6
int combine::CCallback_GameOverlayActivated::GetCallbackSizeBytes() {
    return 1;
}
