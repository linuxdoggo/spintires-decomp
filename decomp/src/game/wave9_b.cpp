#include "game/wave9_b.h"

// Wave 9 unit: CDXUTComboBox / CDXUTEditBox vtable methods in the DXUT range
// 0x100d..0x100e (x87, no SSE2, /Oy- /GS-).
//
// 0x100dcd50 is a full MATCH. Its `size=451` covers the function's COMDAT section:
// 326 B of code + 2 B `mov edi,edi` alignment + the switch pointer table (0x14) and
// byte table (0x67), exactly as cl.exe emits them into .text after the body. The
// jump-table entries are DIR32 relocations, so they are named in the RELOC lines
// with cl.exe's generated labels.
//
// Blocked methods (LTCG/WPO custom-register callees, single-TU .obj codegen cannot
// reproduce the register argument):
// - 0x100dfaa0 CDXUTComboBox::Render (1240B):
//     0x100dfb61 / 0x100dfb80: lea 0x1c(%edi),%esi ... call 0x100daac0 (this in ESI)
//     0x100dfb9d: lea 0x150(%ebx),%ecx ; 0x100dfba5: call 0x100dd600 (custom regs)
// - 0x100dff80 CDXUTComboBox::HandleMouse (775B):
//     0x100e0232: lea 0x70(%esi),%ecx ; 0x100e0235: call 0x100dca80
//     (FUN_100dca80 takes the scroll delta in EAX and `this` in ECX)
// - 0x100e35f0 CDXUTEditBox::HandleKeyboard (537B):
//     0x100e365c: mov %edi,%esi ; 0x100e365e: call 0x100dc890 (this in ESI)
// - 0x100e3850 CDXUTEditBox method (548B):
//     0x100e3960: call 0x100dc890 (this in ESI)
//     0x100e39b7: lea 0x50(%edi),%eax ; 0x100e39ba: call 0x100dace0 (this in EAX)
//     0x100e3a0e: lea 0x50(%edi),%eax ; 0x100e3a11: call 0x100dac10 (this in EAX)
// - 0x100de2c0 CDXUTEditBox::HandleMouse (396B):
//     0x100de349: mov %ebx,%eax ; 0x100de34b: call 0x100dae00 (this in EAX)
//     0x100de366: call 0x100dad70 (this in EAX)
// - 0x100dcf20 CDXUTComboBox::UpdateRects: near-match below, blocked by 0x100dca40.

#define VK_RETURN 0x0D
#define VK_LEFT   0x25
#define VK_UP     0x26
#define VK_RIGHT  0x27
#define VK_DOWN   0x28
#define VK_F4     0x73

// Game.dll helper 0x100da110: clears the global DXUT focus control and releases capture.
void __cdecl DXUT_ClearFocus();

// FUNCTION: Game.dll 0x100dcd50 ?HandleKeyboard@CDXUTComboBox@@UAE_NIIJ@Z size=451
// RELOC: 0x56 DIR32 $LN29
// RELOC: 0x5d DIR32 $LN33
// RELOC: 0xe1 REL32 ?DXUT_ClearFocus@@YAXXZ
// RELOC: 0x148 DIR32 $LN18
// RELOC: 0x14c DIR32 $LN8
// RELOC: 0x150 DIR32 $LN4
// RELOC: 0x154 DIR32 $LN13
// RELOC: 0x158 DIR32 $LN19
bool CDXUTComboBox::HandleKeyboard(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    const DWORD REPEAT_MASK = 0x40000000;

    if (!m_bEnabled || !m_bVisible) {
        return false;
    }

    // Let the scroll bar have a chance to handle it first.
    if (m_ScrollBar.HandleKeyboard(uMsg, wParam, lParam)) {
        return true;
    }

    switch (uMsg) {
    case WM_KEYDOWN: {
        switch (wParam) {
        case VK_RETURN:
            if (m_bOpened) {
                if (m_iSelected != m_iFocused) {
                    m_iSelected = m_iFocused;
                    if (m_pDialog->m_pCallbackEvent != 0) {
                        m_pDialog->m_pCallbackEvent(EVENT_COMBOBOX_SELECTION_CHANGED, m_ID, this,
                                                    m_pDialog->m_pCallbackEventUserContext);
                    }
                }
                m_bOpened = false;

                if (!m_pDialog->m_bKeyboardInput) {
                    DXUT_ClearFocus();
                }

                return true;
            }
            break;

        case VK_F4:
            // Filter out auto-repeats.
            if (lParam & REPEAT_MASK) {
                return true;
            }

            m_bOpened = !m_bOpened;

            if (!m_bOpened) {
                if (m_pDialog->m_pCallbackEvent != 0) {
                    m_pDialog->m_pCallbackEvent(EVENT_COMBOBOX_SELECTION_CHANGED, m_ID, this,
                                                m_pDialog->m_pCallbackEventUserContext);
                }

                if (!m_pDialog->m_bKeyboardInput) {
                    DXUT_ClearFocus();
                }
            }

            return true;

        case VK_LEFT:
        case VK_UP:
            if (m_iFocused > 0) {
                m_iFocused--;
                m_iSelected = m_iFocused;

                if (!m_bOpened) {
                    if (m_pDialog->m_pCallbackEvent != 0) {
                        m_pDialog->m_pCallbackEvent(EVENT_COMBOBOX_SELECTION_CHANGED, m_ID, this,
                                                    m_pDialog->m_pCallbackEventUserContext);
                    }
                }
            }

            return true;

        case VK_RIGHT:
        case VK_DOWN:
            if (m_iFocused + 1 < m_ItemsCount) {
                m_iFocused++;
                m_iSelected = m_iFocused;

                if (!m_bOpened) {
                    if (m_pDialog->m_pCallbackEvent != 0) {
                        m_pDialog->m_pCallbackEvent(EVENT_COMBOBOX_SELECTION_CHANGED, m_ID, this,
                                                    m_pDialog->m_pCallbackEventUserContext);
                    }
                }
            }

            return true;
        }
        break;
    }
    }

    return false;
}

// ---- CDXUTComboBox::UpdateRects (near-match; LTCG custom-reg callee) ----
// 0x100dd0ba: mov 0x64(%esi),%eax ; mov %ebx,%ecx ; call 0x100dca40
// FUN_100dca40 (0x100dca40) takes its item index in EAX and `this` in ECX
// (MSVC 9.0 LTCG/WPO custom calling convention), which single-TU .obj codegen
// cannot reproduce. Declared __fastcall here only to keep the surrounding
// code as close as possible.
void __fastcall showItem(CDXUTScrollBar* pScrollBar, int nItem); // 0x100dca40

// FUNCTION: Game.dll 0x100dcf20 ?UpdateRects@CDXUTComboBox@@UAEXXZ size=445
// RELOC: 0x23 DIR32 __imp__SetRect@20
// RELOC: 0xb2 DIR32 __real@3f666666
// RELOC: 0xb7 REL32 __ftol2_sse
// RELOC: 0xc1 DIR32 __imp__OffsetRect@12
// RELOC: 0x1a2 REL32 ?showItem@@YIXPAVCDXUTScrollBar@@H@Z
void CDXUTComboBox::UpdateRects() {
    SetRect(&m_rcBoundingBox, m_x, m_y, m_x + m_width, m_y + m_height);

    m_rcButton = m_rcBoundingBox;
    m_rcButton.left = m_rcButton.right - 16;

    m_rcText = m_rcBoundingBox;
    m_rcText.right = m_rcButton.left;

    m_rcSelection = m_rcText;
    OffsetRect(&m_rcSelection, 0, (int)(0.9f * (m_rcText.bottom - m_rcText.top)));
    m_rcSelection.bottom += m_nDropHeight;
    m_rcSelection.right -= m_nSBWidth;

    m_rcDropDown = m_rcSelection;
    m_rcDropDown.left += 5;
    m_rcDropDown.top += 5;
    m_rcDropDown.right -= 5;
    m_rcDropDown.bottom -= 5;

    m_ScrollBar.m_x = m_rcSelection.right + m_nSBWidth;
    m_ScrollBar.m_y = m_rcSelection.top + 2;
    m_ScrollBar.UpdateRects();
    m_ScrollBar.m_width = m_nSBWidth;
    m_ScrollBar.m_height = m_rcSelection.bottom - m_rcSelection.top - 2;
    m_ScrollBar.UpdateRects();

    Wave9ResourceManager* pManager = (Wave9ResourceManager*)m_pDialog->m_pManager;
    Wave9FontNode* pFontNode = pManager->m_pFonts[m_Elements.m_pData[2]->iFont];
    if (pFontNode != 0 && pFontNode->m_nHeight != 0) {
        m_ScrollBar.SetPageSize((m_rcDropDown.bottom - m_rcDropDown.top) / pFontNode->m_nHeight);
        showItem(&m_ScrollBar, m_iSelected);
    }

    if (!m_ScrollBar.m_bShowThumb) {
        m_rcSelection.right += 0x10;
    }
}
