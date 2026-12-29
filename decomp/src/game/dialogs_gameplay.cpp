#include "game/dialogs_gameplay.h"

extern u32 g_selectedCargoSlot;      // Game.dll 0x1013eb3c
extern void* g_focusedControl;       // Game.dll 0x1013ebe4
extern const float g_buttonClickVol; // Game.dll 0x10105ecc (12.0f)
extern const char g_buttonClickSfx[]; // Game.dll 0x100fb6c0 ("game/button_click")
extern const char g_provingLevelPrefix[]; // Game.dll 0x100fb950 ("level_proving")
extern const float g_maxVec3[];      // Game.dll 0x10124e38

extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* s1, const char* s2, size_t n);

namespace {

typedef GameplayWorldHolder* (__cdecl *GetWorldHolderFn)();
typedef CargoDescHolder* (__cdecl *GetCargoDescHolderFn)();
typedef void (__cdecl *PlaySoundFn)(const char* name, const float* pos, float vol, int flags);
typedef void* (__cdecl *FindCargoDescFn)(void* mgr, const char* name, int flags);
typedef void (__cdecl *CloseDialogFn)(void* pDialog);
typedef void (__cdecl *ShowControlFn)(void* pDialog, int controlId);

const unsigned long kGetWorldHolderAddr = 0x004136D0;
const unsigned long kGetCargoDescHolderAddr = 0x004068E0;
const unsigned long kPlaySoundAddr = 0x00AF7CB0;

} // namespace

extern "C" {
void __fastcall show_dxut_control_fast(void* unused, int id, void* pDialog);
}

namespace combine {

void __stdcall fuel_station_dtor(DIALOG_FUEL_STATION* self);
void __stdcall kiosk_dtor(DIALOG_KIOSK* self);
void __stdcall load_area_dtor(DIALOG_LOAD_AREA* self);
void __stdcall close_dxut_dialog(void* pDialog);
void __stdcall update_focus_control(CDXUTControl* control);
u32 __stdcall kiosk_cancel_check(DIALOG_KIOSK* self);
void* __stdcall find_cargo_desc(CargoDescProvider* provider, const char* name, int flags);
CargoVector* __stdcall get_cargo_list(DIALOG_CARGO_SOURCE_BASE* self);
void __stdcall kiosk_cancel_impl(DIALOG_KIOSK* self);
u32 __stdcall load_area_get_selected(DIALOG_LOAD_AREA* self);
void __stdcall load_area_cancel_impl(DIALOG_LOAD_AREA* self);

} // namespace combine

void __cdecl operator delete(void* p) {
    gameplay_free(p);
}

namespace combine {

// All methods in 0x1001xxxx..0x1002xxxx are compiled with /Oy (no frame pointer)
#if defined(_MSC_VER)
#pragma optimize("y", on)
#endif

// FUNCTION: Game.dll 0x1002edc0 ?OnDialogEvent@DIALOG_RECEIVING_STATION@combine@@UAE_NIHPAVCDXUTControl@@@Z size=79
bool DIALOG_RECEIVING_STATION::OnDialogEvent(u32 nEvent, int nControlID, CDXUTControl*) {
    if (nEvent == 0x101) {
        GameplayTruck* target = 0;
        if (nControlID == 2) {
            GameplayWorldInner* wi = reinterpret_cast<GetWorldHolderFn>(kGetWorldHolderAddr)()->m_world;
            target = wi->m_activeTruck;
        } else if (nControlID == 3) {
            GameplayWorldInner* wi = reinterpret_cast<GetWorldHolderFn>(kGetWorldHolderAddr)()->m_world;
            target = wi->m_activeTruck->m_trailer;
        }
        if (target != 0) {
            OnReceive(target);
        }
    }
    return true;
}

// FUNCTION: Game.dll 0x1001f460 ?CanReceive@DIALOG_LOCKED_GARAGE@combine@@UAE_NPAUGameplayTruck@@@Z size=19
bool DIALOG_LOCKED_GARAGE::CanReceive(GameplayTruck* truck) {
    return truck->m_lockedGarageFlag > 0;
}

// FUNCTION: Game.dll 0x10019070 ??_GDIALOG_FUEL_STATION@combine@@UAEPAXI@Z size=31
// RELOC: 0x05 REL32 ??1DIALOG_FUEL_STATION@combine@@UAE@XZ
// RELOC: 0x12 REL32 ?gameplay_free@@YAXPAX@Z
DIALOG_FUEL_STATION::~DIALOG_FUEL_STATION() {
    fuel_station_dtor(this);
}

// FUNCTION: Game.dll 0x1001c390 ??_GDIALOG_KIOSK@combine@@UAEPAXI@Z size=31
// RELOC: 0x05 REL32 ??1DIALOG_KIOSK@combine@@UAE@XZ
// RELOC: 0x12 REL32 ?gameplay_free@@YAXPAX@Z
DIALOG_KIOSK::~DIALOG_KIOSK() {
    kiosk_dtor(this);
}

// FUNCTION: Game.dll 0x10012ff0 ?OnDialogEvent@DIALOG_CARGO_SOURCE_BASE@combine@@UAE_NIHPAVCDXUTControl@@@Z size=151
// RELOC: 0x3c DIR32 ?g_focusedControl@@3PAXA
// RELOC: 0x43 REL32 ?update_focus_control@combine@@YGXPAVCDXUTControl@@@Z
// RELOC: 0x49 REL32 ?get_cargo_list@combine@@YGPAUCargoVector@@PAVDIALOG_CARGO_SOURCE_BASE@1@@Z
// RELOC: 0x68 DIR32 ?g_selectedCargoSlot@@3IA
// Retail focus takes the control in ESI (0x100da200); the checked index
// helper at 0x100199c0 takes the vector in EAX and the index in ECX.
bool DIALOG_CARGO_SOURCE_BASE::OnDialogEvent(u32 nEvent, int nControlID, CDXUTControl* pControl) {
    if (nEvent == 0x101) {
        if (nControlID == 2) {
            OnCancel();
            return true;
        }
        if (nControlID >= 4 && nControlID <= 13) {
            m_selectedIndex = nControlID - 4;
            if (g_focusedControl != pControl) {
                update_focus_control(pControl);
            }
            CargoVector* list = get_cargo_list(this);
            u32 count = static_cast<u32>(list->m_last - list->m_first);
            if (static_cast<u32>(m_selectedIndex) < count) {
                g_selectedCargoSlot = list->m_first[m_selectedIndex];
                OnSelectionChanged();
                return true;
            }
            m_btnA->setEnabled(false);
            m_btnB->setEnabled(false);
        }
    }
    return true;
}

// FUNCTION: Game.dll 0x1001c4a0 ?OnCancel@DIALOG_KIOSK@combine@@UAEXXZ size=20
// RELOC: 0x04 REL32 ?kiosk_cancel_check@combine@@YGIPAVDIALOG_KIOSK@1@@Z
// RELOC: 0x0e REL32 ?kiosk_cancel_impl@combine@@YGXPAVDIALOG_KIOSK@1@@Z
// 0x10013450 reads the kiosk from ESI after the string comparison.
void DIALOG_KIOSK::OnCancel() {
    if (kiosk_cancel_check(this) != 0) {
        kiosk_cancel_impl(this);
    }
}

// FUNCTION: Game.dll 0x1001c450 ?GetCargoDescRaw@DIALOG_KIOSK@combine@@UAEPAXPBX@Z size=67
// RELOC: 0x28 REL32 ?find_cargo_desc@combine@@YGPAXPAUCargoDescProvider@@PBDH@Z
void* DIALOG_KIOSK::GetCargoDescRaw(const void* rawItem) {
    const KioskItem* item = static_cast<const KioskItem*>(rawItem);
    if (item != 0) {
        const char* name = item->m_name.c_str();
        CargoDescProvider* provider = reinterpret_cast<GetCargoDescHolderFn>(kGetCargoDescHolderAddr)()->m_provider;
        void* desc = find_cargo_desc(provider, name, 0);
        if (desc != 0) {
            return desc;
        }
    }
    CargoDescProvider* fallback = reinterpret_cast<GetCargoDescHolderFn>(kGetCargoDescHolderAddr)()->m_provider;
    return fallback->m_defaultDesc;
}

// FUNCTION: Game.dll 0x100134b0 ?OnClose@DIALOG_CARGO_SOURCE_BASE@combine@@UAEXXZ size=26
// RELOC: 0x14 REL32 ?close_dxut_dialog@combine@@YGXPAX@Z
void DIALOG_CARGO_SOURCE_BASE::OnClose() {
    m_selectedIndex = -1;
    m_btnA = 0;
    m_btnB = 0;
    close_dxut_dialog(m_pDialog);
}

// FUNCTION: Game.dll 0x1001dac0 ??_GDIALOG_LOAD_AREA@combine@@UAEPAXI@Z size=31
// RELOC: 0x05 REL32 ??1DIALOG_LOAD_AREA@combine@@UAE@XZ
// RELOC: 0x12 REL32 ?gameplay_free@@YAXPAX@Z
DIALOG_LOAD_AREA::~DIALOG_LOAD_AREA() {
    load_area_dtor(this);
}

// 97.78% (66/68 B) LTCG custom-ABI wall: first differing instruction at 0x1001d947
// is `mov eax,esi; call 0x1001e4d0` (target; callee reads 0x40(%eax), bare `ret`)
// vs `push esi; call ?load_area_get_selected@...` (base; __stdcall, `ret 4`).
// FUNCTION: Game.dll 0x1001d930 ?OnDialogEvent@DIALOG_LOAD_AREA@combine@@UAE_NIHPAVCDXUTControl@@@Z size=68
// RELOC: 0x1a REL32 ?load_area_get_selected@combine@@YGIPAVDIALOG_LOAD_AREA@1@@Z
// RELOC: 0x3a REL32 ?OnDialogEvent@DIALOG_CARGO_SOURCE_BASE@combine@@UAE_NIHPAVCDXUTControl@@@Z
bool DIALOG_LOAD_AREA::OnDialogEvent(u32 nEvent, int nControlID, CDXUTControl* pControl) {
    if (nEvent == 0x101 && nControlID == 14) {
        m_selectedCargo = load_area_get_selected(this);
        OnConfirm();
        return true;
    }
    DIALOG_CARGO_SOURCE_BASE::OnDialogEvent(nEvent, nControlID, pControl);
    return true;
}

// FUNCTION: Game.dll 0x1001d9c0 ?OnCancel@DIALOG_LOAD_AREA@combine@@UAEXXZ size=43
// RELOC: 0x02 DIR32 ?g_buttonClickVol@@3MB
// RELOC: 0x0e DIR32 ?g_maxVec3@@3QBMB
// RELOC: 0x13 DIR32 ?g_buttonClickSfx@@3QBDB
// RELOC: 0x25 REL32 ?load_area_cancel_impl@combine@@YGXPAVDIALOG_LOAD_AREA@1@@Z
void DIALOG_LOAD_AREA::OnCancel() {
    reinterpret_cast<PlaySoundFn>(kPlaySoundAddr)(g_buttonClickSfx, g_maxVec3, g_buttonClickVol, 0);
    load_area_cancel_impl(this);
}

// FUNCTION: Game.dll 0x1001d980 ?GetCargoDescRaw@DIALOG_LOAD_AREA@combine@@UAEPAXPBX@Z size=64
// RELOC: 0x25 REL32 ?find_cargo_desc@combine@@YGPAXPAUCargoDescProvider@@PBDH@Z
void* DIALOG_LOAD_AREA::GetCargoDescRaw(const void* rawItem) {
    const LoadAreaItem* item = static_cast<const LoadAreaItem*>(rawItem);
    if (item != 0) {
        const char* name = item->m_name.c_str();
        CargoDescProvider* provider = reinterpret_cast<GetCargoDescHolderFn>(kGetCargoDescHolderAddr)()->m_provider;
        void* desc = find_cargo_desc(provider, name, 0);
        if (desc != 0) {
            return desc;
        }
    }
    CargoDescProvider* fallback = reinterpret_cast<GetCargoDescHolderFn>(kGetCargoDescHolderAddr)()->m_provider;
    return fallback->m_defaultDesc;
}

// FUNCTION: Game.dll 0x1001eba0 ?OnClose@DIALOG_LOAD_AREA@combine@@UAEXXZ size=45
// RELOC: 0x0d REL32 @show_dxut_control_fast@12
// RELOC: 0x27 REL32 ?close_dxut_dialog@combine@@YGXPAX@Z
void DIALOG_LOAD_AREA::OnClose() {
    show_dxut_control_fast(this, 15, m_pDialog);
    m_unk44 = 0;
    m_selectedIndex = -1;
    m_btnA = 0;
    m_btnB = 0;
    close_dxut_dialog(m_pDialog);
}

} // namespace combine
