#pragma once

#include "game/game_controls.h"

// ---------------------------------------------------------------------------
// combine::DIALOG_CONTROLS (vtables RVA 0xfb2f4 primary / 0xfb314 secondary)
// combine::DIALOG_SETTINGS (vtables RVA 0xfc968 primary / 0xfc988 secondary)
//
// RTTI for both (analysis/Game.dll/rtti.json): GUI_DIALOG (+0x00) followed by
// SINGLETON_OBJECT<DIALOG_*> at mdisp 0x28. The secondary-vtable slots are the
// this-adjustor thunks `sub ecx, 0x28; jmp <deleting dtor>` (Game.dll
// 0x10018870 -> 0x10014f80 and 0x100337c0 -> 0x10032710), which pins the
// SINGLETON subobject at +0x28.
//
// Field offsets below are verified from the vtable methods (all of which are
// LTCG custom-ABI blocked, see wave9_a.cpp). The true allocation sizes are not
// known past the last verified field, so only offsets are asserted.
// ---------------------------------------------------------------------------
namespace combine {

class DIALOG_CONTROLS
    : public GUI_DIALOG
    , public ::SINGLETON_OBJECT<DIALOG_CONTROLS> {
public:
    DIALOG_CONTROLS();
    virtual ~DIALOG_CONTROLS();
    virtual bool MsgProc(void* hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    virtual bool OnDialogEvent(UINT nEvent, int nControlID, CDXUTControl* pControl);
    virtual void OnSlot3();

    static void operator delete(void* p) { Game_Delete(p); }

    u8 m_obj2C[0x18];        // +0x2C..+0x43 (subobject destroyed via 0x100ac6d0 in ??1 0x10014fa0)
    u8 m_obj44[0x20];        // +0x44..+0x63 (subobject destroyed via 0x100ac6d0 in ??1 0x10014fa0)
    CDXUTDialog* m_pDialog64;// +0x64 (stored in 0x10017ad6 / 0x10017b54)
    u8 m_pad68[0x28];        // +0x68..+0x8F
    void* m_pField90;        // +0x90 (read in ??1 0x10014fd2)
    int m_state94;          // +0x94 (written/compared in 0x10017a27 / 0x10017cb7)
};
DECOMP_OFFSET_ASSERT(DIALOG_CONTROLS, m_obj2C, 0x2C);
DECOMP_OFFSET_ASSERT(DIALOG_CONTROLS, m_obj44, 0x44);
DECOMP_OFFSET_ASSERT(DIALOG_CONTROLS, m_pDialog64, 0x64);
DECOMP_OFFSET_ASSERT(DIALOG_CONTROLS, m_pField90, 0x90);
DECOMP_OFFSET_ASSERT(DIALOG_CONTROLS, m_state94, 0x94);

class DIALOG_SETTINGS
    : public GUI_DIALOG
    , public ::SINGLETON_OBJECT<DIALOG_SETTINGS> {
public:
    DIALOG_SETTINGS();
    virtual ~DIALOG_SETTINGS();
    virtual bool MsgProc(void* hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    virtual bool OnDialogEvent(UINT nEvent, int nControlID, CDXUTControl* pControl);

    static void operator delete(void* p) { Game_Delete(p); }

    void* m_pCallback2C;     // +0x2C (indirect call in 0x1003303f)
    void* m_pCallbackCtx30;  // +0x30 (pushed as the callback argument, 0x10033038)
    void* m_pSubDialog34;    // +0x34 (released in ??1 0x10032768)
    u8 m_block38[0x30];      // +0x38..+0x67 (0x40-byte block copied at 0x1003301e)
    u8 m_flag68;            // +0x68 (read at 0x10032de5; inside the copied block)
    u8 m_pad69[0x0F];        // +0x69..+0x77
};
DECOMP_OFFSET_ASSERT(DIALOG_SETTINGS, m_pCallback2C, 0x2C);
DECOMP_OFFSET_ASSERT(DIALOG_SETTINGS, m_pCallbackCtx30, 0x30);
DECOMP_OFFSET_ASSERT(DIALOG_SETTINGS, m_pSubDialog34, 0x34);
DECOMP_OFFSET_ASSERT(DIALOG_SETTINGS, m_block38, 0x38);
DECOMP_OFFSET_ASSERT(DIALOG_SETTINGS, m_flag68, 0x68);

} // namespace combine
