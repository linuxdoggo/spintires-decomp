#include "game/ui_medium.h"

// Wave 18 polish notes (remaining functions are LTCG custom-ABI blocked; walls.md §5):
// Callee models: 0x100e0c00 is declared __fastcall(pDialog, hWnd, dummy, uMsg, wParam,
// lParam) so the four stack args keep the target order (target still passes pDialog in
// EAX, not ECX); 0x10027b30 is __fastcall(langData, idx) (target uses ESI/EDI).
// - 0x10011930 DialogAchievementsMsg::MsgProc (92B, 96.7%): both callees are modeled as
//   __thiscall members (ScrollBarView / MsgProcUIMView below) so the target's stack shapes
//   and callee cleanup match. Remaining: 0x100dca80 (CDXUTScrollBar::Scroll) wants EAX=delta
//   and 0x100e0c00 (CDXUTDialog::MsgProc, 1000B, not reconstructed, no unit owns it) wants
//   EAX=this - both LTCG custom-register inputs (probe best variant: 94.5%).
// - 0x1001d050 DialogLanguageEvent::OnDialogEvent (96B, 80.3%): target calls
//   0x100dbff0 with EAX=dialog, EDI=1, stack arg 4 (ret 4), and 0x10027b30 with
//   ESI=&m_langData, EDI=index, no stack args; target also keeps EDI across the calls.
// - 0x10013a80 DialogChooseLevelMsg::MsgProc (177B, 72.5%): target calls 0x100da160
//   with ESI=dialog, stack x/y, 0x100dca80 and 0x100e0c00 as above; also has an
//   unmodeled 8-byte-aligned frame (`push ebp; mov ebp,esp; and esp,-8; push ecx`,
//   LTCG backend artifact documented as a wall in walls.md §6).
// - 0x100346d0 DialogChooseVehicleMsg::MsgProc (293B, 75.9%): same custom calls plus
//   0x10085fd0 with ECX=y, EDX=x, stack orbit (no ret cleanup); same aligned frame.
// - 0x1002b2d0 DialogPlayUpdate::update (329B, 58.2%): target uses EAX=dialog for
//   0x100dbff0, EDI=ctrl for 0x100e2170, ECX/EDX colors + 2 stack args (ret 8) for
//   0x100dab80, EAX=this+0x48 for 0x1002de10, and EAX=-1/ESI=ctrl for 0x100df030;
//   same aligned frame (this lives in EBX there, ESI here).
// - 0x10086440 UpdateRects (194B): MATCH after hoisting `int id = m_ID;` out of the
//   item-search loop; that live local flips C2's symmetric ECX<->EDX register coloring.

// ---------------------------------------------------------------------------
// combine::DIALOG_ACHIEVEMENTS::MsgProc (0x10011930, 92B)
// ---------------------------------------------------------------------------

// 0x100e0c00 is CDXUTDialog::MsgProc (1000 B, not reconstructed; no unit owns it).
// The target call site is EAX=dialog, then push hWnd, uMsg, wParam, lParam, with
// callee-clean ret 0x10. Modeled as a __thiscall member (this in ECX, four stack
// args, callee cleanup) so only the LTCG custom register input differs (EAX vs ECX).
struct MsgProcUIMView {
    bool MsgProc(void* hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
};

// 0x100dca80 CDXUTScrollBar::Scroll: target call site has ECX=scrollbar and the
// delta already in EAX (LTCG custom register input). Modeled as a __thiscall
// member so the stack shape/cleanup match; single-TU still pushes the delta.
struct ScrollBarView {
    void Scroll(int nDelta);
};

// FUNCTION: Game.dll 0x10011930 ?MsgProc@DialogAchievementsMsg@combine@@UAE_NPAXIIJ@Z size=92
// RELOC: 0x30 REL32 ?Scroll@ScrollBarView@@QAEXH@Z
// RELOC: 0x52 REL32 ?MsgProc@MsgProcUIMView@@QAE_NPAXIIJ@Z
bool combine::DialogAchievementsMsg::MsgProc(void* hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == 0x20a && m_pScrollBar != 0) {
        reinterpret_cast<ScrollBarView*>(m_pScrollBar)->Scroll(-static_cast<int>(wParam) / (120 * 65536));
    }
    if (m_bDisabled) {
        return false;
    }
    return reinterpret_cast<MsgProcUIMView*>(m_pDialog)->MsgProc(hWnd, uMsg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// combine::DIALOG_LANGUAGE::OnDialogEvent (0x1001d050, 96B)
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x1001d050 ?OnDialogEvent@DialogLanguageEvent@combine@@UAE_NIHPAVCDXUTControl@@@Z size=96
// RELOC: 0x20 REL32 _DXUTDialog_GetControl@8
// RELOC: 0x30 REL32 @Language_GetCode@12
// RELOC: 0x3f REL32 _Language_Apply@4
// RELOC: 0x4f REL32 _Language_Apply@4
bool combine::DialogLanguageEvent::OnDialogEvent(UINT nEvent, int nControlID, CDXUTControl*) {
    if (nEvent != 0x201 || nControlID != 1) {
        return true;
    }
    LanguageComboBoxView* combo = reinterpret_cast<LanguageComboBoxView*>(DXUTDialog_GetControl(m_pDialog, 4));
    if (combo->m_selectedIdx != -1) {
        UiMsvcStringView* code = Language_GetCode(&m_langData, combo->m_selectedIdx);
        if (code->m_res >= 0x10) {
            Language_Apply(code->m_bx.m_ptr);
        } else {
            Language_Apply(code->m_bx.m_buf);
        }
    }
    return true;
}

// ---------------------------------------------------------------------------
// combine::DIALOG_CHOOSE_LEVEL::MsgProc (0x10013a80, 177B)
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x10013a80 ?MsgProc@DialogChooseLevelMsg@combine@@UAE_NPAXIIJ@Z size=177
// RELOC: 0x28 REL32 _DXUTDialog_PtInRect@12
// RELOC: 0x31 REL32 _DialogChooseLevel_GetSingleton
// RELOC: 0x7c REL32 @DXUTScrollBar_Scroll@12
// RELOC: 0xa4 REL32 @DXUTDialog_MsgProc_UIM@24
bool combine::DialogChooseLevelMsg::MsgProc(void* hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == 0x202) {
        int x = static_cast<unsigned short>(lParam);
        int y = static_cast<unsigned int>(lParam) >> 16;
        if (!DXUTDialog_PtInRect(m_pDialog, x, y)) {
            GUI_DIALOG* inst = *DialogChooseLevel_GetSingleton();
            if (inst != 0) {
                delete inst;
            }
            return true;
        }
    } else if (uMsg == 0x20a && m_pScrollBar != 0) {
        int delta = (-static_cast<int>(wParam) / (120 * 65536)) * 12;
        DXUTScrollBar_Scroll(m_pScrollBar, 0, delta);
    }
    if (m_bDisabled) {
        return false;
    }
    return DXUTDialog_MsgProc_UIM(m_pDialog, hWnd, 0, uMsg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// combine::DIALOG_CHOOSE_VEHICLE::MsgProc (0x100346d0, 293B)
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x100346d0 ?MsgProc@DialogChooseVehicleMsg@combine@@UAE_NPAXIIJ@Z size=293
// RELOC: 0x28 REL32 _DXUTDialog_PtInRect@12
// RELOC: 0x35 REL32 _DialogChooseVehicle_GetSingleton
// RELOC: 0x7d REL32 @DXUTScrollBar_Scroll@12
// RELOC: 0xd8 REL32 _VehiclePreviewOrbit_OnMouseMove@12
// RELOC: 0x118 REL32 @DXUTDialog_MsgProc_UIM@24
bool combine::DialogChooseVehicleMsg::MsgProc(void* hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == 0x202) {
        int x = static_cast<unsigned short>(lParam);
        int y = static_cast<unsigned int>(lParam) >> 16;
        if (!DXUTDialog_PtInRect(m_pDialog, x, y)) {
            GUI_DIALOG* inst = *DialogChooseVehicle_GetSingleton();
            if (inst != 0) {
                delete inst;
            }
            return true;
        }
    } else if (uMsg == 0x20a) {
        if (m_pScrollBar != 0) {
            DXUTScrollBar_Scroll(m_pScrollBar, 0, -static_cast<int>(wParam) / (120 * 65536));
        }
    } else if (uMsg == 0x204) {
        VehiclePreviewOrbit* orbit = m_pOrbit;
        if (orbit != 0) {
            orbit->m_bUnkD5 = false;
            if (!orbit->m_bDragging) {
                orbit->m_bDragging = true;
                orbit->m_dragStartX = static_cast<unsigned short>(lParam);
                orbit->m_dragStartY = static_cast<unsigned int>(lParam) >> 16;
            }
        }
    } else if (uMsg == 0x200) {
        if (m_pOrbit != 0) {
            int x = static_cast<unsigned short>(lParam);
            int y = static_cast<unsigned int>(lParam) >> 16;
            VehiclePreviewOrbit_OnMouseMove(m_pOrbit, y, x);
        }
    } else if (uMsg == 0x205) {
        if (m_pOrbit != 0) {
            m_pOrbit->m_bDragging = false;
        }
    }
    if (m_bDisabled) {
        return false;
    }
    return DXUTDialog_MsgProc_UIM(m_pDialog, hWnd, 0, uMsg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// combine::DIALOG_MOD_PICKER::updateButtons (0x10024c00, 101B)
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x10024c00 ?updateButtons@DialogModPickerUpdate@combine@@QAEXPAX@Z size=101
void combine::DialogModPickerUpdate::updateButtons(void* arg) {
    (void)arg;
    UiMediumDialogView* dlg = reinterpret_cast<UiMediumDialogView*>(m_pDialog);
    CDXUTControl* found;
    int count = dlg->m_controlCount;
    for (int i = 0; i < count; ++i) {
        CDXUTControl* c = dlg->m_controls[i];
        if (c->m_ID == 4) {
            found = c;
            goto have_found;
        }
    }
    found = 0;
have_found:
    ModManagerView* mgr = *reinterpret_cast<ModManagerView**>(0x00ccf03c);
    int modCount = mgr->m_modList.size();
    found->SetEnabled(modCount == 0);
}
// ---------------------------------------------------------------------------
// combine::VEHICLE_PREVIEW_ANIMATED::UpdateRects (0x10086440, 194B)
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x10086440 ?UpdateRects@VehiclePreviewAnimatedLayout@combine@@UAEXXZ size=194
// RELOC: 0x33 DIR32 __imp__SetRect@20
// RELOC: 0xa9 REL32 _VehiclePreviewAnimated_Rebuild@4
// Hoisting `int id = m_ID;` before the search loop reproduces the target's
// ECX=count / EDX=cursor / EBP=cand coloring (194B MATCH).
void combine::VehiclePreviewAnimatedLayout::UpdateRects() {
    int oldW = m_rcBoundingBox.right - m_rcBoundingBox.left;
    int oldH = m_rcBoundingBox.bottom - m_rcBoundingBox.top;
    SetRect(&m_rcBoundingBox, m_x, m_y, m_x + m_width, m_y + m_height);
    UiMediumDialogView* dlg = reinterpret_cast<UiMediumDialogView*>(m_pDialog);
    int id = m_ID;
    PreviewLayoutItem* item;
    for (u32 i = 0; i < dlg->m_itemCount; ++i) {
        if (dlg->m_items[i]->m_id == id) {
            item = dlg->m_items[i];
            goto have_item;
        }
    }
    item = 0;
have_item:
    item->m_x = m_rcBoundingBox.left;
    item->m_y = m_rcBoundingBox.top;
    item->m_width = m_width;
    item->m_height = m_height;
    item->m_unk24 = 1;
    item->m_unk28 = 5;
    item->m_unk2C = 6;
    if (m_width != oldW || m_height != oldH) {
        VehiclePreviewAnimated_Rebuild(this);
    }
}

// ---------------------------------------------------------------------------
// combine::DIALOG_PLAY::update (0x1002b2d0, 329B)
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x1002b2d0 ?update@DialogPlayUpdate@combine@@QAEXXZ size=329
// RELOC: 0x21 REL32 _DXUTDialog_GetControl@8
// RELOC: 0x28 DIR32 _g_ppSteamMatchState
// RELOC: 0x40 REL32 _DXUTStatic_Clear@4
// RELOC: 0x66 REL32 @DXUT_BlendColorInit@12
// RELOC: 0x6b DIR32 ??_C@_0BN@FKPHDKFF@ui_steam_connection_required?$AA@
// RELOC: 0x70 REL32 _Game_Localize@4
// RELOC: 0x77 REL32 _DXUTStatic_SetText@8
// RELOC: 0xa7 REL32 _DialogPlay_HasGames
// RELOC: 0xc4 REL32 _DXUTStatic_Clear@4
// RELOC: 0xce REL32 _DXUTListBox_Clear@4
// RELOC: 0xd3 DIR32 ??_C@_0BC@GIKBKBBI@ui_no_games_found?$AA@
// RELOC: 0xd8 REL32 _Game_Localize@4
// RELOC: 0xdf REL32 _DXUTListBox_AddItem@8
// RELOC: 0xf8 DIR32 _g_ppSteamMatchState
// RELOC: 0x12a REL32 _DialogPlay_Finish@4
// RELOC: 0x13e REL32 _DialogPlay_SetState@8
void combine::DialogPlayUpdate::update() {
    if (m_state == 2) {
        CDXUTControl* ctrl = DXUTDialog_GetControl(m_pDialog, 8);
        if (*g_ppSteamMatchState == 0) {
            if (m_statusBannerState != 1) {
                DXUTStatic_Clear(ctrl);
                CDXUTElement* elem = ctrl->m_Elements.m_pData[0];
                elem->iFont = 0;
                elem->dwTextFormat = 0x10;
                DXUT_BlendColorInit(&elem->FontColor, 0xffffffff, 0xffa0a0a0);
                DXUTStatic_SetText(ctrl, Game_Localize("ui_steam_connection_required"));
                m_statusBannerState = 1;
            }
        } else if (!m_bBusy60 && !m_bRefreshingLan && !m_bRefreshingNet) {
            if (!DialogPlay_HasGames()) {
                m_statusBannerState = 4;
                return;
            }
            if (m_statusBannerState != 3) {
                DXUTStatic_Clear(ctrl);
                DXUTListBox_Clear(ctrl);
                DXUTListBox_AddItem(ctrl, Game_Localize("ui_no_games_found"));
                m_statusBannerState = 3;
            }
        }
    } else if (m_state == 3) {
        SteamMatchStateView* state = *g_ppSteamMatchState;
        if (state->m_status == 3) {
            if (m_pConnectingDialog != 0) {
                delete m_pConnectingDialog;
                m_pConnectingDialog = 0;
            }
            m_pOnJoined(m_pOnJoinedContext);
            DialogPlay_Finish(0);
        } else if (state->m_status == 4) {
            DialogPlay_SetState(this, 2);
        }
    }
}
