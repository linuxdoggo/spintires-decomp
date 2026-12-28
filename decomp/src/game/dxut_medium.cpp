#include "game/dxut_medium.h"

// Notes on remaining Wave 4 DXUT targets omitted due to heavy LTCG custom-cc inlining:
// - 0x100e05a0 (443B) CDXUTButton::Render, 0x100db6f0 (434B) CDXUTStatic::slot 20 DrawBackground,
//   0x100dc5d0 (576B) CDXUTPictureButton::Render: multiple calls to custom-ABI helpers
//   (FUN_100daac0, FUN_100dd600, FUN_100dd200) and large x87 vertex-building blocks.
//
// Wave 7 verified blockers (all 8 functions below reach 100% except for LTCG custom-cc callees;
// their bodies in Game.dll use register arguments that single-TU /c MSVC 9 cannot reproduce):
// - 0x100da200 requestFocus: expects `this` in ESI (`mov eax,[esi]`), no ECX setup at call sites.
// - 0x100da110 clearFocus: expects `this` in ESI.
// - 0x100dcae0 setValueInternal: custom (EAX=nValue, ESI=this, bool at [ebp+8], ret 4).
// - 0x100db4d0 valueFromPos: custom (EAX=this, ECX=x).
// - 0x100daac0 dxut_blend_color: custom (ESI=pBlend, EAX=iState, 2 floats on stack, ret 8).
// - 0x100dd200 dxut_draw_text: custom (EDX=pElement, ECX=&rc, 4 args on stack, no cleanup).
// - 0x100dd600 dxut_draw_sprite: custom (EAX=pElement, ECX=&rc, EDX=pDialog, float on stack).
// - 0x100db6f0 vtable slot 20: called with no stack args in target (this in ECX).
// Near-matches caused by the same custom-ABI callees (exact first differing site):
// - 0x100e04f0 CDXUTCheckBox::HandleMouse (174B): MATCH. The target calls
//   requestFocus with `this` already in ESI (0x100e0592 has no `mov ecx,esi`); modelling
//   the callee as a no-argument extern (relocation pinned to ?requestFocus@...) removes
//   the standard __thiscall `mov ecx,esi` insertion.
// - 0x100e0760 CDXUTButton::HandleMouse (216B): MATCH via the same no-argument model
//   for clearFocus (0x100e07a6) and requestFocus (0x100e082c).
// - 0x100df780 CDXUTSlider::Render (274B, 60.59%): first differing instruction at
//   0x100df783 `and esp,-8` (8-byte aligned LTCG frame, base `push ecx`), followed by
//   custom-register calls to 0x100daac0 (ESI=pBlend, EAX=iState) and 0x100dd600
//   (EAX=pElement, ECX=&rc, EDX=pDialog) (LTCG-ABI / FP-frame wall).
// - 0x100e0380 CDXUTCheckBox::Render (353B, 59.75%): same first differing instruction
//   at 0x100e0383 `and esp,-8`, plus custom calls to 0x100daac0, 0x100dd600 and
//   0x100dd200 (EDX=pElement, ECX=&rc) (LTCG-ABI / FP-frame wall).
// - 0x100df8a0 CDXUTSlider::HandleMouse (466B, 75.84%): first code difference at
//   0x100df951 `call 0x100da200` (requestFocus) with no `mov ecx,esi` (ESI=this),
//   0x100df9d9 `mov eax,esi; call 0x100db4d0` (valueFromPos: EAX=this, ECX=x), and
//   `call 0x100dcae0` (setValueInternal: EAX=nValue, ESI=this, bool at [ebp+8], ret 4)
//   (LTCG-ABI wall).
// - 0x100dcb90 CDXUTSlider::HandleKeyboard (246B, 66.07%): first differing instruction
//   at 0x100dcb93 `push esi; mov esi,ecx` (target keeps `this` in ESI for six custom
//   `call 0x100dcae0` sites with EAX=nValue, ESI=this, bool at [ebp+8], ret 4)
//   (LTCG-ABI wall).

// ---- CDXUTCheckBox ----

// requestFocus is LTCG-rewritten to take `this` in ESI (the caller already holds it);
// the call site sets up no argument register, so model it as a no-argument callee and
// pin the relocation to the real symbol.
extern "C" void requestFocus_esi();

// FUNCTION: Game.dll 0x100e04f0 ?HandleMouse@CDXUTCheckBox@@UAE_NIUtagPOINT@@IJ@Z size=174
// RELOC: 0x39 DIR32 __imp__ReleaseCapture@0
// RELOC: 0x89 REL32 _dxut_get_hwnd
// RELOC: 0x90 DIR32 __imp__SetCapture@4
// RELOC: 0x9c DIR32 ?g_pDXUTControlFocus@@3PAVCDXUTControl@@A
// RELOC: 0xa3 REL32 ?requestFocus@CDXUTCheckBox@@QAEXXZ
bool CDXUTCheckBox::HandleMouse(UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam) {
    (void)wParam;
    (void)lParam;
    if (!m_bEnabled || !m_bVisible) {
        return false;
    }
    switch (uMsg) {
    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
        if (ContainsPoint(pt)) {
            m_bPressed = true;
            SetCapture(dxut_get_hwnd());
            if (!m_bHasFocus && g_pDXUTControlFocus != this) {
                requestFocus_esi();
            }
            return true;
        }
        break;
    case WM_LBUTTONUP:
        if (m_bPressed) {
            m_bPressed = false;
            ReleaseCapture();
            if (ContainsPoint(pt)) {
                SetCheckedInternal(!m_bChecked, true);
            }
            return true;
        }
        break;
    }
    return false;
}

// ---- CDXUTButton ----

// clearFocus is likewise LTCG-rewritten to take `this` in ESI (no argument register set
// up at the call site); model it as a no-argument callee and pin the relocation.
extern "C" void clearFocus_esi();

// FUNCTION: Game.dll 0x100e0760 ?HandleMouse@CDXUTButton@@UAE_NIUtagPOINT@@IJ@Z size=216
// RELOC: 0x39 DIR32 __imp__ReleaseCapture@0
// RELOC: 0x47 REL32 ?clearFocus@CDXUTButton@@QAEXXZ
// RELOC: 0x7b DIR32 ?g_pDXUTSoundCallback@@3P6GXHPAX@ZA
// RELOC: 0x85 DIR32 ?g_pDXUTSoundUserContext@@3PAXA
// RELOC: 0xb3 REL32 _dxut_get_hwnd
// RELOC: 0xba DIR32 __imp__SetCapture@4
// RELOC: 0xc6 DIR32 ?g_pDXUTControlFocus@@3PAVCDXUTControl@@A
// RELOC: 0xcd REL32 ?requestFocus@CDXUTButton@@QAEXXZ
bool CDXUTButton::HandleMouse(UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam) {
    (void)wParam;
    (void)lParam;
    if (!m_bEnabled || !m_bVisible) {
        return false;
    }
    switch (uMsg) {
    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
        if (ContainsPoint(pt)) {
            m_bPressed = true;
            SetCapture(dxut_get_hwnd());
            if (!m_bHasFocus && g_pDXUTControlFocus != this) {
                requestFocus_esi();
            }
            return true;
        }
        break;
    case WM_LBUTTONUP:
        if (m_bPressed) {
            m_bPressed = false;
            ReleaseCapture();
            if (!m_pDialog->m_bKeyboardInput) {
                clearFocus_esi();
            }
            if (ContainsPoint(pt)) {
                CDXUTDialog* pDialog = m_pDialog;
                PCALLBACKDXUTGUIEVENT pCallback = pDialog->m_pCallbackEvent;
                if (pCallback != 0) {
                    pCallback(EVENT_BUTTON_CLICKED, m_ID, this, pDialog->m_pCallbackEventUserContext);
                }
                if (g_pDXUTSoundCallback != 0) {
                    g_pDXUTSoundCallback(2, g_pDXUTSoundUserContext);
                }
            }
            return true;
        }
        break;
    }
    return false;
}

// ---- CDXUTSlider ----

// FUNCTION: Game.dll 0x100dcb90 ?HandleKeyboard@CDXUTSlider@@UAE_NIIJ@Z size=246
// RELOC: 0x43 REL32 ?setValueInternal@CDXUTSlider@@QAEXH_N@Z
// RELOC: 0x54 REL32 ?setValueInternal@CDXUTSlider@@QAEXH_N@Z
// RELOC: 0x66 REL32 ?setValueInternal@CDXUTSlider@@QAEXH_N@Z
// RELOC: 0x78 REL32 ?setValueInternal@CDXUTSlider@@QAEXH_N@Z
// RELOC: 0xae REL32 ?setValueInternal@CDXUTSlider@@QAEXH_N@Z
// RELOC: 0xe4 REL32 ?setValueInternal@CDXUTSlider@@QAEXH_N@Z
bool CDXUTSlider::HandleKeyboard(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    (void)lParam;
    if (!m_bEnabled || !m_bVisible) {
        return false;
    }
    if (uMsg == WM_KEYDOWN) {
        switch (wParam) {
        case VK_HOME:
            setValueInternal(m_nMin, true);
            return true;
        case VK_END:
            setValueInternal(m_nMax, true);
            return true;
        case VK_LEFT:
        case VK_DOWN:
            setValueInternal(m_nValue - 1, true);
            return true;
        case VK_RIGHT:
        case VK_UP:
            setValueInternal(m_nValue + 1, true);
            return true;
        case VK_NEXT: {
            int nDelta = (m_nMax - m_nMin) / 10;
            if (nDelta < 10) {
                nDelta = 10;
            }
            setValueInternal(m_nValue - nDelta, true);
            return true;
        }
        case VK_PRIOR: {
            int nDelta = (m_nMax - m_nMin) / 10;
            if (nDelta < 10) {
                nDelta = 10;
            }
            setValueInternal(m_nValue + nDelta, true);
            return true;
        }
        }
    }
    return false;
}

// FUNCTION: Game.dll 0x100df8a0 ?HandleMouse@CDXUTSlider@@UAE_NIUtagPOINT@@IJ@Z size=466
// RELOC: 0x42 DIR32 __imp__PtInRect@12
// RELOC: 0x57 REL32 _dxut_get_hwnd
// RELOC: 0x5e DIR32 __imp__SetCapture@4
// RELOC: 0x70 DIR32 ?g_pDXUTControlFocus@@3PAVCDXUTControl@@A
// RELOC: 0x77 REL32 ?requestFocus@CDXUTSlider@@QAEXXZ
// RELOC: 0xab DIR32 ?g_pDXUTControlFocus@@3PAVCDXUTControl@@A
// RELOC: 0xb2 REL32 ?requestFocus@CDXUTSlider@@QAEXXZ
// RELOC: 0xce REL32 ?setValueInternal@CDXUTSlider@@QAEXH_N@Z
// RELOC: 0xe9 REL32 ?setValueInternal@CDXUTSlider@@QAEXH_N@Z
// RELOC: 0x105 DIR32 __imp__ReleaseCapture@0
// RELOC: 0x13c REL32 ?valueFromPos@CDXUTSlider@@QAEHH@Z
// RELOC: 0x185 REL32 ?setValueInternal@CDXUTSlider@@QAEXH_N@Z
// RELOC: 0x1b7 REL32 ?setValueInternal@CDXUTSlider@@QAEXH_N@Z
bool CDXUTSlider::HandleMouse(UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam) {
    (void)lParam;
    if (!m_bEnabled || !m_bVisible) {
        return false;
    }
    switch (uMsg) {
    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
        if (PtInRect(&m_rcButton, pt)) {
            m_bPressed = true;
            SetCapture(dxut_get_hwnd());
            m_nDragX = pt.x;
            if (!m_bHasFocus && g_pDXUTControlFocus != this) {
                requestFocus();
            }
            return true;
        }
        if (PtInRect(&m_rcBoundingBox, pt)) {
            m_nDragX = pt.x;
            m_bPressed = true;
            if (!m_bHasFocus && g_pDXUTControlFocus != this) {
                requestFocus();
            }
            if (pt.x > m_nButtonX + m_x) {
                setValueInternal(m_nValue + 5, true);
                return true;
            }
            if (pt.x < m_nButtonX + m_x) {
                setValueInternal(m_nValue - 5, true);
                return true;
            }
        }
        break;
    case WM_LBUTTONUP:
        if (m_bPressed) {
            m_bPressed = false;
            ReleaseCapture();
            CDXUTDialog* pDialog = m_pDialog;
            PCALLBACKDXUTGUIEVENT pCallback = pDialog->m_pCallbackEvent;
            if (pCallback != 0) {
                pCallback(EVENT_SLIDER_VALUE_CHANGED, m_ID, this, pDialog->m_pCallbackEventUserContext);
            }
            return true;
        }
        break;
    case WM_MOUSEMOVE:
        if (m_bPressed) {
            int nVal = valueFromPos(pt.x);
            int nMid = (m_nMin + m_nMax) / 2;
            int nDiff = nVal - nMid;
            if (nDiff < 0) {
                nDiff = -nDiff;
            }
            if (nDiff < (m_nMax - m_nMin) / 30) {
                nVal = nMid;
            }
            setValueInternal(nVal, true);
            return true;
        }
        break;
    case WM_MOUSEWHEEL: {
        int nScrollAmount = (short)((wParam >> 16) & 0xFFFF) / 120;
        setValueInternal(m_nValue - nScrollAmount, true);
        return true;
    }
    }
    return false;
}

// ---- CDXUTStatic::Render ----

// FUNCTION: Game.dll 0x100e0840 ?Render@CDXUTStatic@@UAEXM@Z size=127
// RELOC: 0x2c DIR32 __real@3f333333
// RELOC: 0x49 REL32 ?dxut_blend_color@@YAXPAUDXUTBlendColor@@HMM@Z
// RELOC: 0x72 REL32 ?dxut_draw_text@@YAXPAVCDXUTDialog@@PB_WPAVCDXUTElement@@PBUtagRECT@@_NH@Z
void CDXUTStatic::Render(float fElapsedTime) {
    if (!m_bVisible) {
        return;
    }
    int iState = DXUT_STATE_NORMAL;
    if (!m_bEnabled) {
        iState = DXUT_STATE_DISABLED;
    }
    SetText(0);
    CDXUTElement* pElement = m_Elements.m_pData[0];
    dxut_blend_color(&pElement->FontColor, iState, fElapsedTime, 0.7f);
    CDXUTDialog* pDialog = m_pDialog;
    if (m_pText != 0 && m_pText[0] != 0) {
        DXUTResourceManagerRenderSlice* pMgr =
            reinterpret_cast<DXUTResourceManagerRenderSlice*>(pDialog->m_pManager);
        if (pMgr->m_pSprite != 0) {
            dxut_draw_text(pDialog, m_pText, pElement, &m_rcBoundingBox, false, -1);
        }
    }
}

// ---- CDXUTProgressBarWithText::Render ----

// FUNCTION: Game.dll 0x100ddc10 ?Render@CDXUTProgressBarWithText@@UAEXM@Z size=125
// RELOC: 0x1c REL32 ?renderBase@CDXUTProgressBarWithText@@QAEXM@Z
// RELOC: 0x33 DIR32 __real@3f333333
// RELOC: 0x49 REL32 ?dxut_blend_color@@YAXPAUDXUTBlendColor@@HMM@Z
// RELOC: 0x73 REL32 ?dxut_draw_text@@YAXPAVCDXUTDialog@@PB_WPAVCDXUTElement@@PBUtagRECT@@_NH@Z
void CDXUTProgressBarWithText::Render(float fElapsedTime) {
    if (!GetVisible()) {
        return;
    }
    renderBase(fElapsedTime);
    CDXUTElement* pElement = m_Elements.m_pData[0];
    int iState = DXUT_STATE_NORMAL;
    if (!m_bEnabled) {
        iState = DXUT_STATE_DISABLED;
    }
    dxut_blend_color(&pElement->FontColor, iState, fElapsedTime, 0.7f);
    const wchar_t* pText = reinterpret_cast<const wchar_t*>(m_dwTextState);
    CDXUTDialog* pDialog = m_pDialog;
    if (pText != 0 && pText[0] != 0) {
        DXUTResourceManagerRenderSlice* pMgr =
            reinterpret_cast<DXUTResourceManagerRenderSlice*>(pDialog->m_pManager);
        if (pMgr->m_pSprite != 0) {
            dxut_draw_text(pDialog, pText, pElement, &m_rcBoundingBox, false, -1);
        }
    }
}

// ---- CDXUTSlider::Render ----

// FUNCTION: Game.dll 0x100df780 ?Render@CDXUTSlider@@UAEXM@Z size=274
// RELOC: 0x2a DIR32 __real@3f4ccccd
// RELOC: 0x4c REL32 ?dxut_blend_color@@YAXPAUDXUTBlendColor@@HMM@Z
// RELOC: 0x5e DIR32 __real@3f000000
// RELOC: 0x6e REL32 ?dxut_draw_sprite@@YAXPAVCDXUTDialog@@PAVCDXUTElement@@PBUtagRECT@@M@Z
// RELOC: 0x91 REL32 ?dxut_blend_color@@YAXPAUDXUTBlendColor@@HMM@Z
// RELOC: 0xa3 DIR32 __real@3f19999a
// RELOC: 0xb3 REL32 ?dxut_draw_sprite@@YAXPAVCDXUTDialog@@PAVCDXUTElement@@PBUtagRECT@@M@Z
void CDXUTSlider::Render(float fElapsedTime) {
    int iState = DXUT_STATE_NORMAL;
    if (!m_bVisible) {
        iState = DXUT_STATE_HIDDEN;
    } else if (!m_bEnabled) {
        iState = DXUT_STATE_DISABLED;
    } else if (m_bPressed) {
        iState = DXUT_STATE_PRESSED;
    } else if (m_bMouseOver) {
        iState = DXUT_STATE_MOUSEOVER;
    } else if (m_bHasFocus) {
        iState = DXUT_STATE_FOCUS;
    }
    float fBlendRate = (iState == DXUT_STATE_PRESSED) ? 0.0f : 0.8f;
    CDXUTElement* pElement = m_Elements.m_pData[0];
    dxut_blend_color(&pElement->TextureColor, iState, fElapsedTime, fBlendRate);
    CDXUTDialog* pDialog = m_pDialog;
    DXUTResourceManagerRenderSlice* pMgr =
        reinterpret_cast<DXUTResourceManagerRenderSlice*>(pDialog->m_pManager);
    if (pMgr->m_pSprite != 0) {
        dxut_draw_sprite(pDialog, pElement, &m_rcBoundingBox, 0.5f);
    }
    pElement = m_Elements.m_pData[1];
    dxut_blend_color(&pElement->TextureColor, iState, fElapsedTime, fBlendRate);
    pDialog = m_pDialog;
    pMgr = reinterpret_cast<DXUTResourceManagerRenderSlice*>(pDialog->m_pManager);
    if (pMgr->m_pSprite != 0) {
        dxut_draw_sprite(pDialog, pElement, &m_rcButton, 0.6f);
    }
}

// ---- CDXUTCheckBox::Render ----

// FUNCTION: Game.dll 0x100e0380 ?Render@CDXUTCheckBox@@UAEXM@Z size=353
// RELOC: 0x7c DIR32 __real@3f4ccccd
// RELOC: 0x95 REL32 ?dxut_blend_color@@YAXPAUDXUTBlendColor@@HMM@Z
// RELOC: 0xb2 REL32 ?dxut_blend_color@@YAXPAUDXUTBlendColor@@HMM@Z
// RELOC: 0xc4 DIR32 __real@3f19999a
// RELOC: 0xd4 REL32 ?dxut_draw_sprite@@YAXPAVCDXUTDialog@@PAVCDXUTElement@@PBUtagRECT@@M@Z
// RELOC: 0x101 REL32 ?dxut_draw_text@@YAXPAVCDXUTDialog@@PB_WPAVCDXUTElement@@PBUtagRECT@@_NH@Z
// RELOC: 0x132 REL32 ?dxut_blend_color@@YAXPAUDXUTBlendColor@@HMM@Z
// RELOC: 0x144 DIR32 __real@3f000000
// RELOC: 0x154 REL32 ?dxut_draw_sprite@@YAXPAVCDXUTDialog@@PAVCDXUTElement@@PBUtagRECT@@M@Z
void CDXUTCheckBox::Render(float fElapsedTime) {
    int iState = DXUT_STATE_NORMAL;
    if (!m_bVisible) {
        iState = DXUT_STATE_HIDDEN;
    } else if (!m_bEnabled) {
        iState = DXUT_STATE_DISABLED;
    } else if (m_bPressed) {
        iState = DXUT_STATE_PRESSED;
    } else if (m_bMouseOver) {
        iState = DXUT_STATE_MOUSEOVER;
    } else if (m_bHasFocus) {
        iState = DXUT_STATE_FOCUS;
    }
    CDXUTElement* pElement = m_Elements.m_pData[0];
    float fBlendRate = (iState == DXUT_STATE_PRESSED) ? 0.0f : 0.8f;
    dxut_blend_color(&pElement->TextureColor, iState, fElapsedTime, fBlendRate);
    dxut_blend_color(&pElement->FontColor, iState, fElapsedTime, fBlendRate);
    CDXUTDialog* pDialog = m_pDialog;
    DXUTResourceManagerRenderSlice* pMgr =
        reinterpret_cast<DXUTResourceManagerRenderSlice*>(pDialog->m_pManager);
    if (pMgr->m_pSprite != 0) {
        dxut_draw_sprite(pDialog, pElement, &m_rcButton, 0.6f);
    }
    if (m_pText != 0 && m_pText[0] != 0) {
        pDialog = m_pDialog;
        pMgr = reinterpret_cast<DXUTResourceManagerRenderSlice*>(pDialog->m_pManager);
        if (pMgr->m_pSprite != 0) {
            dxut_draw_text(pDialog, m_pText, pElement, &m_rcText, false, -1);
        }
    }
    if (!m_bChecked) {
        iState = DXUT_STATE_HIDDEN;
    }
    pElement = m_Elements.m_pData[1];
    dxut_blend_color(&pElement->TextureColor, iState, fElapsedTime, fBlendRate);
    pDialog = m_pDialog;
    pMgr = reinterpret_cast<DXUTResourceManagerRenderSlice*>(pDialog->m_pManager);
    if (pMgr->m_pSprite != 0) {
        dxut_draw_sprite(pDialog, pElement, &m_rcButton, 0.5f);
    }
}
