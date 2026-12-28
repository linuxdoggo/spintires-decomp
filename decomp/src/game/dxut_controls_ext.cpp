#include "game/dxut_controls_ext.h"

// Notes on unique methods of CDXUTStatic / CDXUTProgressBar / CDXUTProgressBarWithText /
// CDXUTPictureButton / CDXUTScrollBar waiting on LTCG custom-cc helpers or large bodies:
// - 0x100c1810 (45B), 0x100c1900 (33B), 0x100c19a0 (45B), 0x100c1870 (39B): scalar deleting
//   dtors calling SEH-wrapped dtor bodies + custom operator delete (FUN_100a5610).
// - 0x100dc500 (70B) CDXUTProgressBar::Render: calls FUN_100dbb50 (custom edi/eax cc).
// - 0x100e0840 (127B) CDXUTStatic::Render: calls FUN_100daac0 / FUN_100dd200 (custom cc).
// - 0x100ddc10 (125B) CDXUTProgressBarWithText::Render: calls FUN_100dc500 / FUN_100daac0 / FUN_100dd200.
// - 0x100dc5d0 (576B) CDXUTPictureButton::Render, 0x100db6f0 (434B) CDXUTStatic::slot 20,
//   0x100df1e0 (679B) CDXUTScrollBar::Render, 0x100df4c0 (686B) CDXUTScrollBar::HandleMouse.
// - 0x100df490 (36B) CDXUTScrollBar::MsgProc: calls FUN_100e7030 (GetCapture/DXUTGetHWND).

// FUNCTION: Game.dll 0x100da9d0 ?SetEnabled@CDXUTPictureButton@@UAEX_N@Z size=24
void CDXUTPictureButton::SetEnabled(bool bEnabled) {
    m_bEnabled = bEnabled;
    m_pPicture->m_bDisabled = !bEnabled;
}

// FUNCTION: Game.dll 0x100da9b0 ?SetVisible@CDXUTPictureButton@@UAEX_N@Z size=25
void CDXUTPictureButton::SetVisible(bool bVisible) {
    m_bVisible = bVisible;
    m_pPicture->m_bVisible = bVisible;
    m_pOverlay->m_bVisible = bVisible;
}

// FUNCTION: Game.dll 0x100da930 ?UpdateRects@CDXUTPictureButton@@UAEXXZ size=127
// RELOC: 0x1e DIR32 __imp__SetRect@20
void CDXUTPictureButton::UpdateRects() {
    SetRect(&m_rcBoundingBox, m_x, m_y, m_x + m_width, m_y + m_height);
    if (m_pPicture != 0) {
        m_pPicture->m_x = m_x;
        m_pPicture->m_y = m_y;
        if (m_pDialog->m_bCaption) {
            m_pPicture->m_y += m_pDialog->m_nCaptionHeight;
        }
        m_pPicture->m_width = m_width;
        m_pPicture->m_height = m_height;
    }
    if (m_pOverlay != 0) {
        m_pOverlay->m_rc = m_rcBoundingBox;
    }
}

// FUNCTION: Game.dll 0x100d9da0 ?Render@CDXUT3StatePictureButton@@UAEXM@Z size=10
void CDXUT3StatePictureButton::Render(float fElapsedTime) {
    (void)fElapsedTime;
    UpdateState();
}

// 90.2% (Wave 50). Residue is callee-saved register placement only: the target
// saves ebx and edi in the prologue (`push ebx; push esi; ... push edi`), while
// single-TU MSVC 9.0 saves ebx at the texture branch and edi at the divide. The
// body, frame (sub esp,0x24) and instruction set otherwise agree. Declaring
// `nThird` before the texture branch, hoisting `desc`, and a `pPicture` local
// were tried and change nothing.
// FUNCTION: Game.dll 0x100da890 ?UpdateState@CDXUT3StatePictureButton@@UAEXXZ size=148
void CDXUT3StatePictureButton::UpdateState() {
    if (m_pPicture == 0) {
        return;
    }
    int nExtent;
    if (m_pPicture->m_pTexture != 0) {
        DXUTSurfaceDesc desc;
        m_pPicture->m_pTexture->GetLevelDesc(0, &desc);
        nExtent = desc.m_nExtent;
    }
    int nThird = nExtent / 3;
    m_pPicture->m_rcSrcTop = 0;
    m_pPicture->m_rcSrcBottom = nThird;
    if (CanHaveFocus()) {
        if (m_bPressed) {
            m_pPicture->m_rcSrcTop = nThird * 2;
            m_pPicture->m_rcSrcBottom = nExtent;
        } else if (m_bMouseOver) {
            m_pPicture->m_rcSrcTop = nThird;
            m_pPicture->m_rcSrcBottom = nThird * 2;
        }
    }
}

#pragma optimize("y", on)
// FUNCTION: Game.dll 0x100db3b0 ?UpdateThumbRect@CDXUTScrollBar@@QAEXXZ size=132
void CDXUTScrollBar::UpdateThumbRect() {
    if (m_nEnd > m_nPageSize) {
        int nH = m_rcTrack.bottom - m_rcTrack.top;
        int nThumbHeight = (nH * m_nPageSize / m_nEnd > 8) ? (nH * m_nPageSize / m_nEnd) : 8;
        int nMaxPosition = m_nEnd - m_nPageSize;
        m_rcThumb.top = m_rcTrack.top + (nH - nThumbHeight) * m_nPosition / nMaxPosition;
        m_rcThumb.bottom = m_rcThumb.top + nThumbHeight;
        m_bShowThumb = true;
    } else {
        m_rcThumb.bottom = m_rcThumb.top;
        m_bShowThumb = false;
    }
}
#pragma optimize("y", off)

// FUNCTION: Game.dll 0x100db440 ?UpdateRects@CDXUTScrollBar@@UAEXXZ size=137
// RELOC: 0x03 DIR32 __imp__SetRect@20
void CDXUTScrollBar::UpdateRects() {
    SetRect(&m_rcBoundingBox, m_x, m_y, m_x + m_width, m_y + m_height);
    SetRect(&m_rcUpButton, m_rcBoundingBox.left, m_rcBoundingBox.top, m_rcBoundingBox.right,
            m_rcBoundingBox.top + (m_rcBoundingBox.right - m_rcBoundingBox.left));
    SetRect(&m_rcDownButton, m_rcBoundingBox.left,
            m_rcBoundingBox.bottom - (m_rcBoundingBox.right - m_rcBoundingBox.left),
            m_rcBoundingBox.right, m_rcBoundingBox.bottom);
    SetRect(&m_rcTrack, m_rcUpButton.left, m_rcUpButton.bottom, m_rcDownButton.right, m_rcDownButton.top);
    m_rcThumb.left = m_rcUpButton.left;
    m_rcThumb.right = m_rcUpButton.right;
    UpdateThumbRect();
}

// FUNCTION: Game.dll 0x100dc9f0 ?SetPageSize@CDXUTScrollBar@@UAEXH@Z size=77
void CDXUTScrollBar::SetPageSize(int nPageSize) {
    m_nPageSize = nPageSize;
    if (m_nPosition < 0 || m_nEnd <= m_nPageSize) {
        m_nPosition = 0;
    } else if (m_nPosition + m_nPageSize > m_nEnd) {
        m_nPosition = m_nEnd - m_nPageSize;
    }
    UpdateThumbRect();
}
