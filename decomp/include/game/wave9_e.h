#pragma once

#include "decomp_macros.h"

#include <string>

// Wave 9 unit E.
//
// Targets (Game.dll):
//   combine::DIALOG_LOAD_AREA vtable slot 7  -> 0x1001e0e0 (?OnConfirm)
//   combine::DIALOG_LOAD_AREA vtable slot 8  -> 0x1001e6f0 (?OnSelectionChanged)
//   combine::combineWheelListener::contactPointCallback -> 0x100b8a80
//
// The layouts below were read directly out of those functions. The
// combineWheelListener layout already lives in game/wheel_listener.h and is
// not duplicated here.
//
// See src/game/wave9_e.cpp for the LTCG custom-register call sites that block
// byte-exact matching in single-TU (/c) mode.

namespace wave9_e {

// ---------------------------------------------------------------------------
// Truck / gameplay object reachable through DIALOG_LOAD_AREA::m_truck (+0x40).
// Verified from 0x1001e0e0 (OnConfirm) and 0x1001e6f0 (OnSelectionChanged):
//   +0x0c   pointer tested for null
//   +0x2e0  std::string (buffer/ptr +0x2e4, size +0x2f4, res +0x2f8)
//   +0x3b0  level/cargo id passed to DIALOG_LOAD_AREA::GetCargoDescRaw
//   +0x454  candidate selection value
//   +0x458  trailer pointer (also used as a candidate selection value)
// ---------------------------------------------------------------------------
struct TruckView {
    u8 m_pad00[0x0c];       // +0x00..+0x0b
    void* m_unk0c;         // +0x0c
    u8 m_pad10[0x2d0];     // +0x10..+0x2df
    std::string m_name;    // +0x2e0
    u8 m_pad2fc[0xb4];     // +0x2fc..+0x3af
    int m_levelId;         // +0x3b0
    u8 m_pad3b4[0xa0];     // +0x3b4..+0x453
    int m_field454;        // +0x454
    TruckView* m_field458; // +0x458
};
DECOMP_OFFSET_ASSERT(TruckView, m_unk0c, 0x0c);
DECOMP_OFFSET_ASSERT(TruckView, m_name, 0x2e0);
DECOMP_OFFSET_ASSERT(TruckView, m_levelId, 0x3b0);
DECOMP_OFFSET_ASSERT(TruckView, m_field454, 0x454);
DECOMP_OFFSET_ASSERT(TruckView, m_field458, 0x458);

// ---------------------------------------------------------------------------
// Pointer vector owned by the object at DIALOG_LOAD_AREA::m_btnB (+0x38).
// Verified from 0x1001e0e0: `mov 0x24(%ecx),%...` / `mov 0x20(%ecx),%...`,
// then `[items + i*4]` is dereferenced and its +0x08 field is written.
// ---------------------------------------------------------------------------
struct ControlList {
    u8 m_pad00[0x20]; // +0x00..+0x1f
    void** m_items;  // +0x20
    u32 m_count;     // +0x24
};
DECOMP_OFFSET_ASSERT(ControlList, m_items, 0x20);
DECOMP_OFFSET_ASSERT(ControlList, m_count, 0x24);

// ---------------------------------------------------------------------------
// Slice of the DXUT dialog object held in DIALOG_LOAD_AREA::m_pDialog (+0x04).
// Verified from 0x1001e0e0: fields at +0x40, +0x44 and +0x48 are written or
// read while laying out the created controls.
// ---------------------------------------------------------------------------
struct DialogView {
    u8 m_pad00[0x40]; // +0x00..+0x3f
    int m_field40;   // +0x40
    int m_field44;   // +0x44
    int m_field48;   // +0x48
};
DECOMP_OFFSET_ASSERT(DialogView, m_field40, 0x40);
DECOMP_OFFSET_ASSERT(DialogView, m_field44, 0x44);
DECOMP_OFFSET_ASSERT(DialogView, m_field48, 0x48);

} // namespace wave9_e

namespace combine {

// ---------------------------------------------------------------------------
// combine::DIALOG_LOAD_AREA : combine::DIALOG_CARGO_SOURCE_BASE : GUI_DIALOG
// (RTTI vtable RVA 0xfb7d0, 12 slots)
//
// Slot order verified from the vtable:
//   0  ~DIALOG_LOAD_AREA         (0x1001dac0)
//   1  MsgProc                   (0x1005e2e0)
//   2  OnDialogEvent             (0x1001d930)
//   3  OnTick                    (0x1000bf850)
//   4  OnShow                    (0x1000bf850)
//   5  OnHide                    (0x1000bf850)
//   6  hkpContactListener::collisionAddedCallback (0x100b8a40, ICF fold)
//   7  OnConfirm                 (0x1001e0e0)
//   8  OnSelectionChanged        (0x1001e6f0)
//   9  OnCancel                  (0x1001d9c0)
//   10 GetCargoDescRaw           (0x1001d980)
//   11 OnClose                   (0x1001eba0)
// ---------------------------------------------------------------------------
class DIALOG_LOAD_AREA {
public:
    virtual ~DIALOG_LOAD_AREA();
    virtual bool MsgProc(void* hWnd, u32 msg, u32 wParam, long lParam);
    virtual bool OnDialogEvent(u32 nEvent, int nControlID, void* pControl);
    virtual void OnTick(float fElapsedTime);
    virtual void OnShow();
    virtual void OnHide();
    virtual void OnRender(float fElapsedTime);
    virtual void OnConfirm();          // slot 7  @ vtable+0x1c
    virtual void OnSelectionChanged(); // slot 8  @ vtable+0x20
    virtual void OnCancel();           // slot 9  @ vtable+0x24
    virtual void* GetCargoDescRaw(const void* item); // slot 10 @ vtable+0x28
    virtual void OnClose();            // slot 11 @ vtable+0x2c

    // Direct (non-virtual) callees reached with ECX = this.
    void updateBase(); // Game.dll 0x100130a0
    void layout();     // Game.dll 0x1001de80

    void* m_pDialog;                     // +0x04 (wave9_e::DialogView*)
    u8 m_pad08[0x2c];                    // +0x08..+0x33
    void* m_btnA;                       // +0x34
    void* m_btnB;                       // +0x38 (wave9_e::ControlList*)
    u32 m_pad3c;                        // +0x3c
    wave9_e::TruckView* m_truck;         // +0x40
    void* m_unk44;                      // +0x44
    std::string m_text48;               // +0x48..+0x63
    bool m_flag64;                      // +0x64
};
DECOMP_OFFSET_ASSERT(DIALOG_LOAD_AREA, m_pDialog, 0x04);
DECOMP_OFFSET_ASSERT(DIALOG_LOAD_AREA, m_btnA, 0x34);
DECOMP_OFFSET_ASSERT(DIALOG_LOAD_AREA, m_btnB, 0x38);
DECOMP_OFFSET_ASSERT(DIALOG_LOAD_AREA, m_truck, 0x40);
DECOMP_OFFSET_ASSERT(DIALOG_LOAD_AREA, m_unk44, 0x44);
DECOMP_OFFSET_ASSERT(DIALOG_LOAD_AREA, m_text48, 0x48);
DECOMP_OFFSET_ASSERT(DIALOG_LOAD_AREA, m_flag64, 0x64);

} // namespace combine
