#pragma once

#include "decomp_macros.h"

namespace combine {

class GameplayTruck;

// Dialog vtable layout shared by the receiving-station family
// (vtable RVA 0xfc44c for DIALOG_RECEIVING_STATION):
//   0 dtor  1 MsgProc  2 OnDialogEvent  3 OnTick  4 OnShow  5 OnHide  6 OnRender
//   7 OnReceive  8 CanReceive  9 UpdateStatus
// GUI_DIALOG stores its CDXUTDialog pointer at +0x04.
class DIALOG_RECEIVING_STATION {
public:
    virtual ~DIALOG_RECEIVING_STATION();
    virtual bool MsgProc(void* hWnd, u32 uMsg, u32 wParam, long lParam);
    virtual bool OnDialogEvent(u32 nEvent, int nControlID, void* pControl);
    virtual void OnTick(float elapsedTime);
    virtual void OnShow();
    virtual void OnHide();
    virtual void OnRender(float elapsedTime);
    virtual void OnReceive(GameplayTruck* truck) = 0;
    virtual bool CanReceive(GameplayTruck* truck) = 0;
    virtual void UpdateStatus(GameplayTruck* truck) = 0;

    void* m_pDialog;                // +0x04
};
DECOMP_OFFSET_ASSERT(DIALOG_RECEIVING_STATION, m_pDialog, 0x04);

// Checked dynamic array: the operator[] bounds check lowers to `jb; int3`
// in 0x1002eb00 and FUN_1009d710.
template <typename T>
struct CheckedArray {
    T* m_first;                     // +0x00
    T* m_last;                      // +0x04

    u32 size() const { return (u32)(m_last - m_first); }
    T& operator[](u32 index) {
        if (index >= size()) {
            __debugbreak();
        }
        return m_first[index];
    }
};
DECOMP_OFFSET_ASSERT(CheckedArray<int>, m_last, 0x04);

struct CargoEntry {
    u8 m_pad00[0x0C];
    CheckedArray<void*> m_list;     // +0x0C
    u8 m_pad14[0x18 - 0x14];         // element size 24
};
DECOMP_OFFSET_ASSERT(CargoEntry, m_list, 0x0C);
DECOMP_SIZE_ASSERT(CargoEntry, 0x18);

// Cargo container embedded at truck+0xBC; the array itself starts at +0x0C.
struct CargoList {
    u8 m_pad00[0x0C];
    CargoEntry* m_first;            // +0x0C
    CargoEntry* m_last;             // +0x10

    int size() const { return (int)(m_last - m_first); }
};
DECOMP_OFFSET_ASSERT(CargoList, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(CargoList, m_last, 0x10);

// Truck view covering every offset 0x1002eb00 reads.
struct TruckEx {
    u8 m_pad00[0x50];
    void* m_cargoMgr;               // +0x50
    u8 m_pad54[0xBC - 0x54];
    CargoList m_cargo;              // +0xBC
    u8 m_padD0[0x12C - 0xD0];
    CheckedArray<GameplayTruck*> m_train; // +0x12C
    u8 m_pad134[0x458 - 0x134];
    TruckEx* m_trailer;             // +0x458
};
DECOMP_OFFSET_ASSERT(TruckEx, m_cargoMgr, 0x50);
DECOMP_OFFSET_ASSERT(TruckEx, m_cargo, 0xBC);
DECOMP_OFFSET_ASSERT(TruckEx, m_train, 0x12C);
DECOMP_OFFSET_ASSERT(TruckEx, m_trailer, 0x458);

struct GameplayWorldInner {
    u32 m_pad00;
    TruckEx* m_activeTruck;         // +0x04
};

struct GameplayWorldHolder {
    GameplayWorldInner* m_world;    // +0x00
};

struct Vec4 {
    float x, y, z, w;
};
DECOMP_SIZE_ASSERT(Vec4, 0x10);

} // namespace combine
