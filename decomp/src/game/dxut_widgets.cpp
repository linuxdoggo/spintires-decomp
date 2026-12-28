#include "game/dxut_widgets.h"

// Notes on widget methods waiting on custom-cc helper calls:
// - 0x100dc500 (70B) CDXUTProgressBar::Render calls internal helper FUN_100dbb50 with
//   custom MSVC LTCG calling convention (edi, eax, stack).
// - 0x100e0840 (127B) CDXUTStatic::Render calls FUN_100daac0 and FUN_100dd200 with
//   custom calling conventions.

// FUNCTION: Game.dll 0x100c1790 ?CanHaveFocus@CDXUTSlider@@UAE_NXZ size=21
bool CDXUTSlider::CanHaveFocus() {
    return (m_bVisible && m_bEnabled);
}

// FUNCTION: Game.dll 0x100da040 ?ContainsPoint@CDXUTSlider@@UAEHUtagPOINT@@@Z size=66
// RELOC: 0x0a DIR32 __imp__PtInRect@12
BOOL CDXUTSlider::ContainsPoint(POINT pt) {
    return (PtInRect(&m_rcBoundingBox, pt) || PtInRect(&m_rcButton, pt));
}

// Wave 50 MATCH. `pBox` is declared before SetRect so the width in the
// m_nButtonX expression is addressed through the live bounding-box pointer
// (`mov ecx,[ebx+8]`). The right edge is stored through `m_rcButton` but
// re-read through the separate `pBtn` view, so MSVC cannot forward the stored
// value and reloads it (`mov eax,[edi+8]; sub eax,[edi]`).
// FUNCTION: Game.dll 0x100db510 ?UpdateRects@CDXUTSlider@@UAEXXZ size=158
// RELOC: 0x23 DIR32 __imp__SetRect@20
// RELOC: 0x5d DIR32 __imp__OffsetRect@12
// RELOC: 0x93 DIR32 __imp__OffsetRect@12
// RELOC: 0x86 REL32 __ftol2_sse
void CDXUTSlider::UpdateRects() {
    RECT* pBox = &m_rcBoundingBox;
    SetRect(&m_rcBoundingBox, m_x, m_y, m_x + m_width, m_y + m_height);
    m_rcButton = m_rcBoundingBox;
    RECT* pBtn = &m_rcButton;
    m_rcButton.right = pBtn->left + (pBtn->bottom - pBtn->top);
    OffsetRect(&m_rcButton, -(pBtn->right - pBtn->left) / 2, 0);
    m_nButtonX = (int)((m_nValue - m_nMin) * (float)(pBox->right - pBox->left) / (m_nMax - m_nMin));
    OffsetRect(&m_rcButton, m_nButtonX, 0);
}

// FUNCTION: Game.dll 0x100db6a0 ?OnMouseEnter@CDXUTButton@@UAEXXZ size=39
// RELOC: 0x02 DIR32 ?g_pDXUTSoundCallback@@3P6GXHPAX@ZA
// RELOC: 0x19 DIR32 ?g_pDXUTSoundUserContext@@3PAXA
// RELOC: 0x22 DIR32 ?g_pDXUTSoundCallback@@3P6GXHPAX@ZA
void CDXUTButton::OnMouseEnter() {
    if (g_pDXUTSoundCallback != 0) {
        m_bMouseOver = true;
        if (CanHaveFocus()) {
            g_pDXUTSoundCallback(1, g_pDXUTSoundUserContext);
        }
    } else {
        m_bMouseOver = true;
    }
}

// FUNCTION: Game.dll 0x1005a5b0 ?OnHotkey@CDXUTButton@@UAEXXZ size=91
// RELOC: 0x0e DIR32 ?g_pDXUTControlFocus@@3PAVCDXUTControl@@A
// RELOC: 0x21 DIR32 ?g_pDXUTControlFocus@@3PAVCDXUTControl@@A
// RELOC: 0x3b DIR32 ?g_pDXUTControlFocus@@3PAVCDXUTControl@@A
void CDXUTButton::OnHotkey() {
    if (m_pDialog->m_bKeyboardInput && g_pDXUTControlFocus != this && CanHaveFocus()) {
        if (g_pDXUTControlFocus != 0) {
            g_pDXUTControlFocus->OnFocusOut();
        }
        OnFocusIn();
        g_pDXUTControlFocus = this;
    }
    CDXUTDialog* pDialog = m_pDialog;
    PCALLBACKDXUTGUIEVENT pCallback = pDialog->m_pCallbackEvent;
    if (pCallback != 0) {
        pCallback(EVENT_BUTTON_CLICKED, m_ID, this, pDialog->m_pCallbackEventUserContext);
    }
}

// FUNCTION: Game.dll 0x100c1720 ?OnHotkey@CDXUTCheckBox@@UAEXXZ size=87
// RELOC: 0x0e DIR32 ?g_pDXUTControlFocus@@3PAVCDXUTControl@@A
// RELOC: 0x21 DIR32 ?g_pDXUTControlFocus@@3PAVCDXUTControl@@A
// RELOC: 0x3b DIR32 ?g_pDXUTControlFocus@@3PAVCDXUTControl@@A
void CDXUTCheckBox::OnHotkey() {
    if (m_pDialog->m_bKeyboardInput && g_pDXUTControlFocus != this && CanHaveFocus()) {
        if (g_pDXUTControlFocus != 0) {
            g_pDXUTControlFocus->OnFocusOut();
        }
        OnFocusIn();
        g_pDXUTControlFocus = this;
    }
    SetCheckedInternal(!m_bChecked, true);
}

// FUNCTION: Game.dll 0x100da090 ?ContainsPoint@CDXUTCheckBox@@UAEHUtagPOINT@@@Z size=66
// RELOC: 0x0a DIR32 __imp__PtInRect@12
BOOL CDXUTCheckBox::ContainsPoint(POINT pt) {
    return (PtInRect(&m_rcBoundingBox, pt) || PtInRect(&m_rcButton, pt));
}

// FUNCTION: Game.dll 0x100db5f0 ?UpdateRects@CDXUTCheckBox@@UAEXXZ size=173
// RELOC: 0x23 DIR32 __imp__SetRect@20
// RELOC: 0x4f DIR32 __real@3dcccccd
// RELOC: 0x54 REL32 __ftol2_sse
// RELOC: 0x9a DIR32 __real@3fa00000
// RELOC: 0x9f REL32 __ftol2_sse
void CDXUTCheckBox::UpdateRects() {
    SetRect(&m_rcBoundingBox, m_x, m_y, m_x + m_width, m_y + m_height);
    m_rcButton = m_rcBoundingBox;
    int nMargin = (int)((m_rcButton.bottom - m_rcButton.top) * 0.1f);
    int nTop = m_rcButton.top + nMargin;
    int nBottom = m_rcButton.bottom - nMargin;
    m_rcButton.top = nTop;
    m_rcButton.bottom = nBottom;
    m_rcButton.right = m_rcButton.left + (nBottom - nTop);
    m_rcText = m_rcBoundingBox;
    m_rcText.left += (int)((m_rcButton.right - m_rcButton.left) * 1.25f);
}

// FUNCTION: Game.dll 0x100dd140 ?SetCheckedInternal@CDXUTCheckBox@@UAEX_N0@Z size=50
void CDXUTCheckBox::SetCheckedInternal(bool bChecked, bool bFromInput) {
    m_bChecked = bChecked;
    CDXUTDialog* pDialog = m_pDialog;
    if (pDialog->m_pCallbackEvent != 0 && (bFromInput || pDialog->m_bNonUserEvents)) {
        pDialog->m_pCallbackEvent(EVENT_CHECKBOX_CHANGED, m_ID, this, pDialog->m_pCallbackEventUserContext);
    }
}

// FUNCTION: Game.dll 0x100da020 ?HandleKeyboard@CDXUTControlScroller@@UAE_NIIJ@Z size=5
bool CDXUTControlScroller::HandleKeyboard(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    (void)uMsg;
    (void)wParam;
    (void)lParam;
    return false;
}

// FUNCTION: Game.dll 0x100c1780 ?IsScrollbarVisible@CDXUTControlScroller@@UAE_NXZ size=4
bool CDXUTControlScroller::IsScrollbarVisible() {
    return m_bShowScrollbar;
}
