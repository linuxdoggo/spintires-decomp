#include "game/wave9_c.h"

// ---------------------------------------------------------------------------
// Wave 9, CDXUTListBox methods (0x100d..0x100e, no_sse2, /Oy- /GS-).
//
// LTCG custom-register helpers (whole-program ABI, not expressible as a
// standard MSVC 9.0 C++ calling convention in single-TU .obj mode):
//   CDXUTElement::Refresh   0x100da9f0  `this` in EAX  (called from 0x100db8d6)
//   CDXUTScrollBar::ShowItem 0x100dca40 item index in EAX, `this` in ECX
//                                       (called from 0x100defbd)
// ---------------------------------------------------------------------------

extern "C" void __fastcall CDXUTElement_Refresh(CDXUTElement* pElement);
extern "C" void __fastcall CDXUTScrollBar_ShowItem(CDXUTScrollBar* pScrollBar, int nItem);

#ifndef _WINDEF_
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey);
#endif

#define WM_KEYDOWN 0x0100
#define VK_SHIFT 0x10
#define VK_PRIOR 0x21
#define VK_NEXT 0x22
#define VK_END 0x23
#define VK_HOME 0x24
#define VK_UP 0x26
#define VK_DOWN 0x28

// FUNCTION: Game.dll 0x100db8b0 ?Refresh@CDXUTControl@@UAEXXZ size=55
// Near-match (74.2%), LTCG/frame wall: the target prologue is
// `push ebp; mov ebp,esp; and esp,-8` and it calls CDXUTElement::Refresh
// (0x100da9f0) with `this` in EAX (`mov eax,[eax+edi*4]; call 0x100da9f0`).
// The 8-byte-aligned frame has no stack slot (no `sub esp`), so it is not a
// source local; single-TU MSVC 9.0 emits no frame alignment here and passes the
// argument in ECX (standard `__fastcall`). Not expressible with a real ABI.
// RELOC: 0x27 REL32 @CDXUTElement_Refresh@4
void CDXUTControl::Refresh() {
    m_bMouseOver = false;
    m_bHasFocus = false;
    for (u32 i = 0; i < m_Elements.m_nSize; ++i) {
        CDXUTElement_Refresh(m_Elements.m_pData[i]);
    }
}

// FUNCTION: Game.dll 0x100deda0 ?HandleKeyboard@CDXUTListBox@@UAE_NIIJ@Z size=597
// (functions.tsv says 588; the real end is the extra epilogue at 0x100defee
//  `xor al,al; pop esi; pop ebp; ret 0xc`, followed by `lea ecx,[ecx]` padding.)
// Near-match (83.1%, was 48.9%): reconstructed the real switch structure -
// outer key switch with LEFT/RIGHT falling to `return false`, `if (m_ItemsCount)`
// (unsigned non-zero test), inner switch whose case order is UP, NEXT, PRIOR,
// DOWN, HOME, END, bUp computed by a grouped switch, min/max clamp as
// assigning ternaries, and the multi-select branch as `if (m_nMargin & 1)`.
// Remaining residue (register/schedule + one LTCG site):
//   - `or eax,-1; nop` alignment and block layout of the skip-disabled loop;
//   - m_nSelected is CSE'd across GetKeyState in base (target reloads it);
//   - `mov edx,[sel]` vs target `mov eax,[sel]` before ShowItem.
// The only LTCG custom-register site is the ShowItem call
//   `mov eax,[esi+0x134]; lea ecx,[esi+0x50]; call 0x100dca40` (0x100defb4).
// RELOC: 0x16c REL32 __imp__GetKeyState@4
// RELOC: 0x21e REL32 @CDXUTScrollBar_ShowItem@8
bool CDXUTListBox::HandleKeyboard(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (!m_bEnabled || !m_bVisible) {
        return false;
    }
    if (m_ScrollBar.HandleKeyboard(uMsg, wParam, lParam)) {
        return true;
    }
    if (uMsg == WM_KEYDOWN) {
        switch (wParam) {
        case VK_PRIOR:
        case VK_NEXT:
        case VK_END:
        case VK_HOME:
        case VK_UP:
        case VK_DOWN:
            if (m_ItemsCount) {
                int nOldSelected = m_nSelected;
                switch (wParam) {
                case VK_UP:
                    m_nSelected = m_nSelected - 1;
                    break;
                case VK_NEXT:
                    m_nSelected = m_nSelected + m_ScrollBar.m_nPageSize - 1;
                    break;
                case VK_PRIOR:
                    m_nSelected = m_nSelected - m_ScrollBar.m_nPageSize + 1;
                    break;
                case VK_DOWN:
                    m_nSelected = m_nSelected + 1;
                    break;
                case VK_HOME:
                    m_nSelected = 0;
                    break;
                case VK_END:
                    m_nSelected = m_ItemsCount - 1;
                    break;
                }
                bool bUp;
                switch (wParam) {
                case VK_PRIOR:
                case VK_HOME:
                case VK_UP:
                    bUp = true;
                    break;
                default:
                    bUp = false;
                    break;
                }
                m_nSelected = (m_nSelected < 0) ? 0 : m_nSelected;
                m_nSelected = (m_ItemsCount - 1 < m_nSelected) ? m_ItemsCount - 1 : m_nSelected;
                while (m_Items[m_nSelected]->m_dwItemFlags & 2) {
                    if (bUp) {
                        if (--m_nSelected < 0) {
                            m_nSelected = -1;
                            break;
                        }
                    } else {
                        if (++m_nSelected >= m_ItemsCount) {
                            m_nSelected = -1;
                            break;
                        }
                    }
                }
                if (nOldSelected != m_nSelected) {
                    if (m_nMargin & 1) {
                        for (int i = 0; i < m_ItemsCount; ++i) {
                            m_Items[i]->m_dwItemFlags &= ~1;
                        }
                        if (GetKeyState(VK_SHIFT) < 0) {
                            int nFirst = m_nSelStart;
                            int nLast = m_nSelected;
                            if (nFirst > nLast) {
                                int nTmp = nFirst;
                                nFirst = nLast;
                                nLast = nTmp;
                            }
                            for (int i = nFirst; i <= nLast; ++i) {
                                m_Items[i]->m_dwItemFlags |= 1;
                            }
                        } else {
                            m_Items[m_nSelected]->m_dwItemFlags |= 1;
                            m_nSelStart = m_nSelected;
                        }
                    } else {
                        m_nSelStart = m_nSelected;
                    }
                    CDXUTScrollBar_ShowItem(&m_ScrollBar, m_nSelected);
                    if (m_pDialog->m_pCallbackEvent != 0) {
                        m_pDialog->m_pCallbackEvent(0x702, m_ID, this, m_pDialog->m_pCallbackEventUserContext);
                    }
                }
            }
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------
// Not reconstructed in this unit (recorded with exact evidence).
//
// 0x100de460 (964B) CDXUTListBox::Render            [vtable 0x10503c slot 3]
//   LTCG custom-register callees (single-TU MSVC cannot reproduce the call
//   setup; the target never `mov ecx, arg` before these direct calls):
//     0x100de499/0x100de4b6/0x100de4dd/0x100de4fa/0x100de521/0x100de53e
//         call 0x100daac0  - first insn `mov (%esi,%eax,4),%eax` (EAX+ESI read)
//     0x100de585/0x100de75d  call 0x100dd600
//     0x100de773  call 0x100dd5c0  - first insn `test %eax,%eax` (EAX input)
//     0x100de796/0x100de7d8  call 0x100dd200
//
// 0x100de860 (1273B) CDXUTListBox::HandleMouse       [vtable 0x10503c slot 6]
//   LTCG custom-register callees:
//     0x100de897  call 0x100da200  - first insn `mov (%esi),%eax` (ESI = this)
//     0x100de971  call 0x100e7030
//     0x100decca/0x100ded13  call 0x100dca80 - first insn `add %eax,0x94(%ecx)`
//                                              (EAX + ECX inputs)
//
// 0x10073680 (3133B) combine::STAR_CONTROL::Render   [vtable 0xfe684 slot 3]
//   Cannot be matched in this no_sse2 unit: the target uses SSE2 scalar FP
//   (`movss 0x1012b9e0,%xmm4` at 0x100736aa, `xorps %xmm1,%xmm1` 0x100736e4,
//   `comiss %xmm0,%xmm7` 0x1007370d ...). MSVC 9.0 under `no_sse2` emits x87
//   for the same float expressions, so the whole 3.1KB body would diverge.
//   The STAR_CONTROL vtable slots that ARE reconstructible/owned elsewhere:
//     [0] 0x100735f0 (game/dialogs_menu), [2] 0x100db8b0 (this unit),
//     [7] 0x10053d70, [18] 0x100db910, [19] 0x100da0e0 (game/dxut_control).
// ---------------------------------------------------------------------------
