#pragma once

#include "decomp_macros.h"

class CDXUTControl;

// Exact MSVC 9.0 Game.dll std::string layout (0x1C bytes) verified from
// 0x1001c450 (+0x70), 0x1001d980 (+0x54), and 0x100279e0 (+0x00).
struct Msvc9String {
    u32 m_aux;                  // +0x00
    union {
        char buf[16];
        char* ptr;
    } m_bx;                     // +0x04
    u32 m_size;                 // +0x14
    u32 m_res;                  // +0x18

    const char* c_str() const {
        return (m_res >= 16) ? m_bx.ptr : m_bx.buf;
    }
};
DECOMP_OFFSET_ASSERT(Msvc9String, m_bx, 0x04);
DECOMP_OFFSET_ASSERT(Msvc9String, m_size, 0x14);
DECOMP_OFFSET_ASSERT(Msvc9String, m_res, 0x18);
DECOMP_SIZE_ASSERT(Msvc9String, 0x1C);

// Minimal cargo vector layout verified from 0x10012ff0 (m_first +0x0C, m_last +0x10).
struct CargoVector {
    u8 m_pad00[0x0C];
    u32* m_first;               // +0x0C
    u32* m_last;                // +0x10
};
DECOMP_OFFSET_ASSERT(CargoVector, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(CargoVector, m_last, 0x10);

// Minimal control interface for virtual SetEnabled(bool) at vtable +0x40 (0x10012ff0).
struct GameplayControlLite {
    u8 m_pad00[0x04];

    void setEnabled(bool enabled) {
        typedef void (__thiscall *Fn)(GameplayControlLite*, bool);
        void** vtbl = *reinterpret_cast<void***>(this);
        reinterpret_cast<Fn>(vtbl[0x40 / 4])(this, enabled);
    }
};

// Minimal truck / trailer layouts verified from 0x1002edc0, 0x1001f460, 0x100279e0.
struct GameplayTruck {
    u8 m_pad00[0x3A8];
    u32 m_lockedGarageFlag;     // +0x3A8
    u32 m_pad3AC;               // +0x3AC
    u32 m_levelId;              // +0x3B0
    u8 m_pad3B4[0x458 - 0x3B4];
    GameplayTruck* m_trailer;   // +0x458
};
DECOMP_OFFSET_ASSERT(GameplayTruck, m_lockedGarageFlag, 0x3A8);
DECOMP_OFFSET_ASSERT(GameplayTruck, m_levelId, 0x3B0);
DECOMP_OFFSET_ASSERT(GameplayTruck, m_trailer, 0x458);

struct GameplayWorldInner {
    u32 m_pad00;
    GameplayTruck* m_activeTruck; // +0x04
};
DECOMP_OFFSET_ASSERT(GameplayWorldInner, m_activeTruck, 0x04);

struct GameplayWorldHolder {
    GameplayWorldInner* m_world;  // +0x00
};

struct CargoDescProvider {
    u8 m_pad00[0xD0];
    void* m_defaultDesc;          // +0xD0
};
DECOMP_OFFSET_ASSERT(CargoDescProvider, m_defaultDesc, 0xD0);

struct CargoDescHolder {
    CargoDescProvider* m_provider; // +0x00
};

struct KioskItem {
    u8 m_pad00[0x70];
    Msvc9String m_name;           // +0x70 (+0x74 buf/ptr, +0x88 res)
};
DECOMP_OFFSET_ASSERT(KioskItem, m_name, 0x70);

struct LoadAreaItem {
    u8 m_pad00[0x54];
    Msvc9String m_name;           // +0x54 (+0x58 buf/ptr, +0x6C res)
};
DECOMP_OFFSET_ASSERT(LoadAreaItem, m_name, 0x54);

// Minimal base dialog layout matching GUI_DIALOG (0x28 bytes).
namespace combine {

class GameplayDialogBase {
public:
    virtual ~GameplayDialogBase();
    virtual bool MsgProc(void* hWnd, u32 uMsg, u32 wParam, long lParam) = 0;
    virtual bool OnDialogEvent(u32 nEvent, int nControlID, CDXUTControl* pControl) = 0;
    virtual void OnTick(float fElapsedTime) = 0;
    virtual void OnShow() = 0;
    virtual void OnHide() = 0;
    virtual void OnRender(float fElapsedTime) = 0;

    void* m_pDialog;              // +0x04
    u8 m_pad08[0x20];             // +0x08..0x27
};
DECOMP_OFFSET_ASSERT(GameplayDialogBase, m_pDialog, 0x04);
DECOMP_SIZE_ASSERT(GameplayDialogBase, 0x28);

// RTTI: combine::DIALOG_RECEIVING_STATION : combine::GUI_DIALOG (vtable RVA 0xfc44c)
class DIALOG_RECEIVING_STATION : public GameplayDialogBase {
public:
    virtual bool OnDialogEvent(u32 nEvent, int nControlID, CDXUTControl* pControl);
    virtual void OnReceive(GameplayTruck* truck) = 0;
    virtual bool CanReceive(GameplayTruck* truck) = 0;
    virtual void UpdateStatus(GameplayTruck* truck) = 0;
};
DECOMP_SIZE_ASSERT(DIALOG_RECEIVING_STATION, 0x28);

// RTTI: combine::DIALOG_LOCKED_GARAGE : combine::DIALOG_RECEIVING_STATION (vtable RVA 0xfb8c8)
class DIALOG_LOCKED_GARAGE : public DIALOG_RECEIVING_STATION {
public:
    virtual bool CanReceive(GameplayTruck* truck);
};
DECOMP_SIZE_ASSERT(DIALOG_LOCKED_GARAGE, 0x28);

// RTTI: combine::DIALOG_OBJECTIVE : combine::DIALOG_RECEIVING_STATION (vtable RVA 0xfbb60)
class DIALOG_OBJECTIVE : public DIALOG_RECEIVING_STATION {
public:
    virtual bool CanReceive(GameplayTruck* truck);
};
DECOMP_SIZE_ASSERT(DIALOG_OBJECTIVE, 0x28);

// RTTI: combine::DIALOG_FUEL_STATION : combine::GUI_DIALOG (vtable RVA 0xfb3fc)
class DIALOG_FUEL_STATION : public GameplayDialogBase {
public:
    virtual ~DIALOG_FUEL_STATION();
};
DECOMP_SIZE_ASSERT(DIALOG_FUEL_STATION, 0x28);

// RTTI: combine::DIALOG_CARGO_SOURCE_BASE : combine::GUI_DIALOG
class DIALOG_CARGO_SOURCE_BASE : public GameplayDialogBase {
public:
    virtual ~DIALOG_CARGO_SOURCE_BASE();
    virtual bool OnDialogEvent(u32 nEvent, int nControlID, CDXUTControl* pControl);
    virtual void OnConfirm() = 0;          // slot 7 (+0x1C)
    virtual void OnSelectionChanged() = 0; // slot 8 (+0x20)
    virtual void OnCancel() = 0;           // slot 9 (+0x24)
    virtual void* GetCargoDescRaw(const void* item) = 0; // slot 10 (+0x28)
    virtual void OnClose();                // slot 11 (+0x2C)

    u8 m_pad28[0x08];               // +0x28..0x2F
    int m_selectedIndex;            // +0x30
    GameplayControlLite* m_btnA;    // +0x34
    GameplayControlLite* m_btnB;    // +0x38
    u32 m_pad3C;                    // +0x3C
};
DECOMP_OFFSET_ASSERT(DIALOG_CARGO_SOURCE_BASE, m_selectedIndex, 0x30);
DECOMP_OFFSET_ASSERT(DIALOG_CARGO_SOURCE_BASE, m_btnA, 0x34);
DECOMP_OFFSET_ASSERT(DIALOG_CARGO_SOURCE_BASE, m_btnB, 0x38);
DECOMP_SIZE_ASSERT(DIALOG_CARGO_SOURCE_BASE, 0x40);

// RTTI: combine::DIALOG_KIOSK : combine::DIALOG_CARGO_SOURCE_BASE (vtable RVA 0xfb660)
class DIALOG_KIOSK : public DIALOG_CARGO_SOURCE_BASE {
public:
    virtual ~DIALOG_KIOSK();
    virtual void OnCancel();
    virtual void* GetCargoDescRaw(const void* item);
};
DECOMP_SIZE_ASSERT(DIALOG_KIOSK, 0x40);

// RTTI: combine::DIALOG_LOAD_AREA : combine::DIALOG_CARGO_SOURCE_BASE (vtable RVA 0xfb7d0)
class DIALOG_LOAD_AREA : public DIALOG_CARGO_SOURCE_BASE {
public:
    virtual ~DIALOG_LOAD_AREA();
    virtual bool OnDialogEvent(u32 nEvent, int nControlID, CDXUTControl* pControl);
    virtual void OnCancel();
    virtual void* GetCargoDescRaw(const void* item);
    virtual void OnClose();

    u32 m_selectedCargo;            // +0x40
    u32 m_unk44;                    // +0x44
};
DECOMP_OFFSET_ASSERT(DIALOG_LOAD_AREA, m_selectedCargo, 0x40);
DECOMP_OFFSET_ASSERT(DIALOG_LOAD_AREA, m_unk44, 0x44);
DECOMP_SIZE_ASSERT(DIALOG_LOAD_AREA, 0x48);

} // namespace combine

void __cdecl gameplay_free(void* p);
void __cdecl operator delete(void* p);
