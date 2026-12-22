#include "game/dxut_control.h"

// Note:
// - 0x100c1930 (33B) scalar deleting destructor calls FUN_100e2920 (~CDXUTControl body,
//   using SEH + Spintires custom pool allocator) and FUN_100a5610 (custom operator delete).
// - 0x100db8b0 (55B) CDXUTControl::Refresh calls FUN_100da9f0 (CDXUTElement::Refresh with
//   custom eax-this calling convention emitted by MSVC 9.0 LTCG/WPO).

// FUNCTION: Game.dll 0x100dd1d0 ?OnInit@CDXUTControl@@UAEJXZ size=37
HRESULT CDXUTControl::OnInit() {
    if (m_pDialog != 0) {
        UINT nDefaultFont = m_pDialog->m_nDefaultFont;
        for (u32 i = 0; i < m_Elements.m_nSize; ++i) {
            m_Elements.m_pData[i]->iFont = nDefaultFont;
        }
    }
    return 0;
}

// FUNCTION: Game.dll 0x100b8a40 ?Render@CDXUTControl@@UAEXM@Z size=3
void CDXUTControl::Render(float fElapsedTime) {
    (void)fElapsedTime;
}

// FUNCTION: Game.dll 0x1000fe70 ?MsgProc@CDXUTControl@@UAE_NIIJ@Z size=5
bool CDXUTControl::MsgProc(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    (void)uMsg;
    (void)wParam;
    (void)lParam;
    return false;
}

// FUNCTION: Game.dll 0x1000fe80 ?HandleMouse@CDXUTControl@@UAE_NIUtagPOINT@@IJ@Z size=5
bool CDXUTControl::HandleMouse(UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam) {
    (void)uMsg;
    (void)pt;
    (void)wParam;
    (void)lParam;
    return false;
}

// FUNCTION: Game.dll 0x10053d70 ?CanHaveFocus@CDXUTControl@@UAE_NXZ size=3
bool CDXUTControl::CanHaveFocus() {
    return false;
}

// FUNCTION: Game.dll 0x1000fe90 ?OnFocusIn@CDXUTControl@@UAEXXZ size=5
void CDXUTControl::OnFocusIn() {
    m_bHasFocus = true;
}

// FUNCTION: Game.dll 0x1000fea0 ?OnFocusOut@CDXUTControl@@UAEXXZ size=5
void CDXUTControl::OnFocusOut() {
    m_bHasFocus = false;
}

// FUNCTION: Game.dll 0x1000feb0 ?OnMouseEnter@CDXUTControl@@UAEXXZ size=5
void CDXUTControl::OnMouseEnter() {
    m_bMouseOver = true;
}

// FUNCTION: Game.dll 0x1000fec0 ?OnMouseLeave@CDXUTControl@@UAEXXZ size=5
void CDXUTControl::OnMouseLeave() {
    m_bMouseOver = false;
}

// FUNCTION: Game.dll 0x100bf850 ?OnHotkey@CDXUTControl@@UAEXXZ size=1
void CDXUTControl::OnHotkey() {
}

// FUNCTION: Game.dll 0x1000fed0 ?ContainsPoint@CDXUTControl@@UAEHUtagPOINT@@@Z size=23
// RELOC: 0x10 DIR32 __imp__PtInRect@12
BOOL CDXUTControl::ContainsPoint(POINT pt) {
    return PtInRect(&m_rcBoundingBox, pt);
}

// FUNCTION: Game.dll 0x1000fef0 ?SetEnabled@CDXUTControl@@UAEX_N@Z size=10
void CDXUTControl::SetEnabled(bool bEnabled) {
    m_bEnabled = bEnabled;
}

// FUNCTION: Game.dll 0x1000ff00 ?GetEnabled@CDXUTControl@@UAE_NXZ size=4
bool CDXUTControl::GetEnabled() {
    return m_bEnabled;
}

// FUNCTION: Game.dll 0x1000ff10 ?SetVisible@CDXUTControl@@UAEX_N@Z size=10
void CDXUTControl::SetVisible(bool bVisible) {
    m_bVisible = bVisible;
}

// FUNCTION: Game.dll 0x1000ff20 ?GetVisible@CDXUTControl@@UAE_NXZ size=4
bool CDXUTControl::GetVisible() {
    return m_bVisible;
}

// 0x100db910 lives in the DXUTgui.cpp TU compiled with /Oy- (frame pointer preserved),
// unlike the header-inlined 0x1000xxxx methods compiled with /Oy.
#pragma optimize("y", off)
// FUNCTION: Game.dll 0x100db910 ?SetTextColor@CDXUTControl@@UAEXK@Z size=22
void CDXUTControl::SetTextColor(DWORD Color) {
    CDXUTElement* pElement = m_Elements.m_pData[0];
    if (pElement != 0) {
        pElement->FontColor.States[0] = Color;
    }
}
#pragma optimize("y", on)

// FUNCTION: Game.dll 0x100da0e0 ?UpdateRects@CDXUTControl@@UAEXXZ size=33
// RELOC: 0x1b DIR32 __imp__SetRect@20
void CDXUTControl::UpdateRects() {
    SetRect(&m_rcBoundingBox, m_x, m_y, m_x + m_width, m_y + m_height);
}
