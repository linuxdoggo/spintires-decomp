#include "game/dxut_lists.h"

#define WM_MOUSEMOVE                  0x0200
#define WM_CAPTURECHANGED             0x0215
#define EVENT_COMBOBOX_SELECTION_CHANGED 0x0201

// Route operator delete through Game.dll's global free (0x100a5610).
void __cdecl operator delete(void* p) {
    game_free(p);
}

// Notes on remaining Wave 3 DXUT methods blocked by LTCG custom-ABI callees or large bodies:
// - 0x100db8b0 (55B) Refresh: calls FUN_100da9f0 (eax=this).
// - 0x100dc500 (70B) CDXUTProgressBar::Render: calls FUN_100dbb50 (edi/eax).
// - 0x100e0840 (127B) CDXUTStatic::Render, 0x100ddc10 (125B) CDXUTProgressBarWithText::Render:
//   call FUN_100daac0 / FUN_100dd200 (custom cc).
// - 0x100db6f0 (434B), 0x100de460 (964B), 0x100deda0 (588B), 0x100de860 (1273B), 0x100ddc90 (1572B):
//   large rendering/input bodies calling custom-cc LTCG helpers.

// ---- CDXUTStatic scalar deleting dtor ----

// FUNCTION: Game.dll 0x100c1810 ??_GCDXUTStatic@@UAEPAXI@Z size=45
// RELOC: 0x0b REL32 ?strCleanup@CDXUTStatic@@QAEXXZ
// RELOC: 0x12 REL32 ?baseDtorBody@CDXUTStatic@@QAEXXZ
// RELOC: 0x1e REL32 _game_free
CDXUTStatic::~CDXUTStatic() {
    strCleanup();
    baseDtorBody();
}

// ---- CDXUTProgressBar scalar deleting dtor ----

// FUNCTION: Game.dll 0x100c1930 ??_GCDXUTProgressBar@@UAEPAXI@Z size=33
// RELOC: 0x07 REL32 ?dtorBody@CDXUTProgressBar@@QAEXXZ
// RELOC: 0x13 REL32 _game_free
CDXUTProgressBar::~CDXUTProgressBar() {
    dtorBody();
}

// ---- CDXUTProgressBarWithText scalar deleting dtor ----

// FUNCTION: Game.dll 0x100c19a0 ??_GCDXUTProgressBarWithText@@UAEPAXI@Z size=45
// RELOC: 0x0b REL32 ?strCleanup@CDXUTProgressBarWithText@@QAEXXZ
// RELOC: 0x12 REL32 ?dtorBody@CDXUTProgressBar@@QAEXXZ
// RELOC: 0x1e REL32 _game_free
CDXUTProgressBarWithText::~CDXUTProgressBarWithText() {
    strCleanup();
    dtorBody();
}

// ---- CDXUTListBox ----

// FUNCTION: Game.dll 0x100c1970 ??_GCDXUTListBox@@UAEPAXI@Z size=33
// RELOC: 0x07 REL32 ?cleanup@CDXUTListBox@@QAEXXZ
// RELOC: 0x13 REL32 _game_free
CDXUTListBox::~CDXUTListBox() {
    cleanup();
}

// FUNCTION: Game.dll 0x100e3ea0 ?OnInit@CDXUTListBox@@UAEJXZ size=49
// RELOC: 0x2b REL32 ?initScrollBar@CDXUTListBox@@QAEXPAVCDXUTDialog@@@Z
HRESULT CDXUTListBox::OnInit() {
    if (m_pDialog != 0) {
        UINT nDefaultFont = m_pDialog->m_nDefaultFont;
        for (u32 i = 0; i < m_Elements.m_nSize; ++i) {
            m_Elements.m_pData[i]->iFont = nDefaultFont;
        }
    }
    initScrollBar(m_pDialog);
    return 0;
}

// FUNCTION: Game.dll 0x100de830 ?MsgProc@CDXUTListBox@@UAE_NIIJ@Z size=39
// RELOC: 0x10 REL32 _dxut_get_hwnd
bool CDXUTListBox::MsgProc(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    (void)wParam;
    if (uMsg == WM_CAPTURECHANGED) {
        if ((void*)lParam != dxut_get_hwnd()) {
            m_bDrag = false;
        }
    }
    return false;
}

// 98.2% (Wave 50). The store order and register colouring come from naming the
// bounding-box edges and the scrollbar extents as temporaries before storing
// them through a `pSB` local: the target stores x before y (0x100df13a/0x100df13d)
// and width before height (0x100df152/0x100df155) while loading them in the
// opposite order.
// Remaining residue is the LTCG call to ShowItem (0x100dca40): the target loads
// the item index into EAX and `this` into ECX and tail-jumps
// (`mov eax,[esi+0x134]; mov ecx,edi; jmp 0x100dca40`). Modelled as a no-argument
// member so `this` lands in ECX and MSVC tail-jumps; the EAX argument is not
// expressible in single-TU codegen, so the 6-byte load is the only difference.
// FUNCTION: Game.dll 0x100df0b0 ?UpdateRects@CDXUTListBox@@UAEXXZ size=254
// RELOC: 0x1f DIR32 __imp__SetRect@20
// RELOC: 0x52 DIR32 __imp__InflateRect@12
// RELOC: 0xf6 REL32 ?ShowItem@CDXUTScrollBar@@QAEXXZ
void CDXUTListBox::UpdateRects() {
    SetRect(&m_rcBoundingBox, m_x, m_y, m_x + m_width, m_y + m_height);
    m_rcText = m_rcBoundingBox;
    m_rcText.right -= m_nSBWidth;
    InflateRect(&m_rcText, -1, -1);
    m_rcSelection = m_rcText;
    CDXUTScrollBar* pSB = &m_ScrollBar;
    int nTop = m_rcBoundingBox.top;
    int nLeft = m_rcBoundingBox.right - m_nSBWidth;
    pSB->m_x = nLeft;
    pSB->m_y = nTop;
    pSB->UpdateRects();
    int nHeight = m_height;
    int nWidth = m_nSBWidth;
    pSB->m_width = nWidth;
    pSB->m_height = nHeight;
    pSB->UpdateRects();
    DXUTDialogResourceManagerSlice* pMgr =
        reinterpret_cast<DXUTDialogResourceManagerSlice*>(m_pDialog->m_pManager);
    DXUTFontNodeSlice* pFontNode = pMgr->m_pFonts[m_Elements.m_pData[0]->iFont];
    if (pFontNode != 0 && pFontNode->m_nHeight != 0) {
        pSB->SetPageSize((m_rcSelection.bottom - m_rcSelection.top) / pFontNode->m_nHeight);
        return pSB->ShowItem();
    }
}

// ---- CDXUTListBoxEx ----

// 90.0% (Wave 50). The whole body matches; the only residue is the 8-byte
// aligned zero-size frame: target `push ebp; mov ebp,esp; and esp,-8; push esi;
// push edi` plus two `mov esp,ebp` epilogue restores, which single-TU MSVC 9.0
// does not emit (docs/walls.md §6, LTCG backend artifact). A used 8-byte local
// was tried and refuted: `__int64` scratch turns the division into __alldiv,
// and `__declspec(align(8)) int` switches the frame to the ebx/`push ecx` form.
// FUNCTION: Game.dll 0x100e1890 ?HandleMouse@CDXUTListBoxEx@@UAE_NIUtagPOINT@@IJ@Z size=135
// RELOC: 0x21 REL32 ?HandleMouse@CDXUTListBox@@UAE_NIUtagPOINT@@IJ@Z
bool CDXUTListBoxEx::HandleMouse(UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam) {
    CDXUTListBox::HandleMouse(uMsg, pt, wParam, lParam);
    if (uMsg == WM_MOUSEMOVE) {
        int nItemHeight = m_nBorder;
        if (nItemHeight != 0) {
            int nTrackPos = m_ScrollBar.m_nPosition;
            int nHovered = (pt.y - m_rcSelection.top) / nItemHeight + nTrackPos;
            if (nHovered >= nTrackPos && nHovered < m_ItemsCount && nHovered < nTrackPos + m_ScrollBar.m_nPageSize) {
                m_nHoveredItem = nHovered;
                return false;
            }
        }
        m_nHoveredItem = -1;
    }
    return false;
}

// ---- CDXUTComboBox ----

// FUNCTION: Game.dll 0x100c1840 ??_GCDXUTComboBox@@UAEPAXI@Z size=33
// RELOC: 0x07 REL32 ?cleanup@CDXUTComboBox@@QAEXXZ
// RELOC: 0x13 REL32 _game_free
CDXUTComboBox::~CDXUTComboBox() {
    cleanup();
}

// FUNCTION: Game.dll 0x100e41a0 ?OnInit@CDXUTComboBox@@UAEJXZ size=49
// RELOC: 0x2b REL32 ?initScrollBar@CDXUTComboBox@@QAEXPAVCDXUTDialog@@@Z
HRESULT CDXUTComboBox::OnInit() {
    if (m_pDialog != 0) {
        UINT nDefaultFont = m_pDialog->m_nDefaultFont;
        for (u32 i = 0; i < m_Elements.m_nSize; ++i) {
            m_Elements.m_pData[i]->iFont = nDefaultFont;
        }
    }
    initScrollBar(m_pDialog);
    return 0;
}

// FUNCTION: Game.dll 0x100db5b0 ?OnFocusOut@CDXUTComboBox@@UAEXXZ size=12
void CDXUTComboBox::OnFocusOut() {
    m_bHasFocus = false;
    m_bOpened = false;
}

// FUNCTION: Game.dll 0x100dccf0 ?OnHotkey@CDXUTComboBox@@UAEXXZ size=95
// RELOC: 0x1d DIR32 ?g_pDXUTControlFocus@@3PAVCDXUTControl@@A
// RELOC: 0x24 REL32 ?requestFocus@CDXUTComboBox@@QAEXXZ
void CDXUTComboBox::OnHotkey() {
    if (!m_bOpened && m_iSelected != -1) {
        if (m_pDialog->m_bKeyboardInput && g_pDXUTControlFocus != this) {
            requestFocus();
        }
        ++m_iSelected;
        if (m_iSelected >= m_ItemsCount) {
            m_iSelected = 0;
        }
        m_iFocused = m_iSelected;
        CDXUTDialog* pDialog = m_pDialog;
        PCALLBACKDXUTGUIEVENT pCallback = pDialog->m_pCallbackEvent;
        if (pCallback != 0) {
            pCallback(EVENT_COMBOBOX_SELECTION_CHANGED, m_ID, this, pDialog->m_pCallbackEventUserContext);
        }
    }
}

// FUNCTION: Game.dll 0x100db5c0 ?SetTextColor@CDXUTComboBox@@UAEXK@Z size=35
void CDXUTComboBox::SetTextColor(DWORD Color) {
    CDXUTElement* pElement = m_Elements.m_pData[0];
    if (pElement != 0) {
        pElement->FontColor.States[0] = Color;
    }
    pElement = m_Elements.m_pData[2];
    if (pElement != 0) {
        pElement->FontColor.States[0] = Color;
    }
}

// ---- CDXUTEditBox ----

// FUNCTION: Game.dll 0x100c18d0 ??_GCDXUTEditBox@@UAEPAXI@Z size=33
// RELOC: 0x07 REL32 ?cleanup@CDXUTEditBox@@QAEXXZ
// RELOC: 0x13 REL32 _game_free
CDXUTEditBox::~CDXUTEditBox() {
    cleanup();
}

// FUNCTION: Game.dll 0x100dae40 ?OnFocusIn@CDXUTEditBox@@UAEXXZ size=14
// RELOC: 0x08 REL32 ?resetCaretBlink@CDXUTEditBox@@QAEXXZ
void CDXUTEditBox::OnFocusIn() {
    m_bHasFocus = true;
    resetCaretBlink();
}

// FUNCTION: Game.dll 0x100c1800 ?SetTextColor@CDXUTEditBox@@UAEXK@Z size=16
void CDXUTEditBox::SetTextColor(DWORD Color) {
    m_TextColor = Color;
}

// FUNCTION: Game.dll 0x100daf20 ?UpdateRects@CDXUTEditBox@@UAEXXZ size=342
void CDXUTEditBox::UpdateRects() {
    SetRect(&m_rcBoundingBox, m_x, m_y, m_x + m_width, m_y + m_height);
    m_rcText = m_rcBoundingBox;
    InflateRect(&m_rcText, -m_nBorder, -m_nBorder);
    m_rcRender[0] = m_rcText;
    SetRect(&m_rcRender[1], m_rcBoundingBox.left, m_rcBoundingBox.top, m_rcText.left, m_rcText.top);
    SetRect(&m_rcRender[2], m_rcText.left, m_rcBoundingBox.top, m_rcText.right, m_rcText.top);
    SetRect(&m_rcRender[3], m_rcText.right, m_rcBoundingBox.top, m_rcBoundingBox.right, m_rcText.top);
    SetRect(&m_rcRender[4], m_rcBoundingBox.left, m_rcText.top, m_rcText.left, m_rcText.bottom);
    SetRect(&m_rcRender[5], m_rcText.right, m_rcText.top, m_rcBoundingBox.right, m_rcText.bottom);
    SetRect(&m_rcRender[6], m_rcBoundingBox.left, m_rcText.bottom, m_rcText.left, m_rcBoundingBox.bottom);
    SetRect(&m_rcRender[7], m_rcText.left, m_rcText.bottom, m_rcText.right, m_rcBoundingBox.bottom);
    SetRect(&m_rcRender[8], m_rcText.right, m_rcText.bottom, m_rcBoundingBox.right, m_rcBoundingBox.bottom);
    InflateRect(&m_rcText, -m_nSpacing, -m_nSpacing);
}
