#pragma once

#include "game/dxut_control.h"

// Minimal COM interface views for Game.dll virtual calls (x86 __stdcall).
struct IUnknownView {
    virtual long __stdcall QueryInterface(const void* riid, void** ppv) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct ID3DXSpriteView {
    virtual long __stdcall slot0() = 0;
    virtual long __stdcall slot1() = 0;
    virtual long __stdcall slot2() = 0;
    virtual long __stdcall slot3() = 0;
    virtual long __stdcall slot4() = 0;
    virtual long __stdcall slot5() = 0;
    virtual long __stdcall slot6() = 0;
    virtual long __stdcall slot7() = 0;
    virtual long __stdcall slot8() = 0;
    virtual long __stdcall slot9() = 0;
    virtual long __stdcall Flush() = 0; // +0x28
};

struct DXUTDialogResourceManagerView {
    u8 m_pad00[0x04];           // +0x00..+0x03
    ID3DXSpriteView* m_pSprite; // +0x04 (used in PICTURE_CONTROL_WITH_TOOLTIP::Render 0x10071d90)
};
DECOMP_OFFSET_ASSERT(DXUTDialogResourceManagerView, m_pSprite, 0x04);

// Additional verified CDXUTDialog fields beyond dxut_control.h (kept separate so dxut_control.h is untouched).
struct GameDXUTDialogView {
    bool m_bNonUserEvents;                  // +0x00
    bool m_bKeyboardInput;                  // +0x01
    u8 m_pad02[0x28];                       // +0x02..+0x29
    bool m_bCaption;                        // +0x2A (0x10071e0d, 0x1000ff8f)
    u8 m_pad2B[0x1D];                       // +0x2B..+0x47
    int m_nCaptionHeight;                   // +0x48 (0x10071e16, 0x1000ff9c)
    u8 m_pad4C[0x20];                       // +0x4C..+0x6B
    DXUTDialogResourceManagerView* m_pManager; // +0x6C
    PCALLBACKDXUTGUIEVENT m_pCallbackEvent; // +0x70
    void* m_pCallbackEventUserContext;      // +0x74
};
DECOMP_OFFSET_ASSERT(GameDXUTDialogView, m_bCaption, 0x2A);
DECOMP_OFFSET_ASSERT(GameDXUTDialogView, m_nCaptionHeight, 0x48);
DECOMP_OFFSET_ASSERT(GameDXUTDialogView, m_pManager, 0x6C);
DECOMP_OFFSET_ASSERT(GameDXUTDialogView, m_pCallbackEvent, 0x70);
DECOMP_OFFSET_ASSERT(GameDXUTDialogView, m_pCallbackEventUserContext, 0x74);

// Generic ref-counted engine object (matches 0x10086d30 release/delete pattern).
class GameRefCountedObject {
public:
    virtual ~GameRefCountedObject();
    s32 m_refCount; // +0x04
};
DECOMP_OFFSET_ASSERT(GameRefCountedObject, m_refCount, 0x04);

// Sound hook globals used by VEHICLE_PREVIEW_TINY::OnMouseEnter (0x100871b0).
typedef void (__stdcall* GameSoundCallbackFn)(int soundId, void* ctx);
extern "C" GameSoundCallbackFn g_pSoundCallback;   // Game.dll 0x1013ebf8
extern "C" void* g_pSoundCallbackContext;          // Game.dll 0x1013ebfc

// Shared operator delete helper in Game.dll (0x100a5610).
extern "C" void __cdecl Game_Delete(void* p);

// Shared base destructor helpers in Game.dll.
extern "C" void __cdecl Game_ReleaseRefObj(void* p);

// Shared DXUT element init helpers referenced by OnInit (0x1005ae30, 0x10087170).
extern "C" void __stdcall DXUT_InitDefaultElements(CDXUTControl* ctrl, int a, void* b); // 0x100e27b0
extern "C" void __fastcall DXUT_BlendColorInit(DXUTBlendColor* color, DWORD defaultColor, DWORD disabledColor); // 0x100dab80

// SINGLETON_OBJECT<T> is in global namespace per Game.dll RTTI (0xfb6bc, 0xfaf68).
template <typename T>
class SINGLETON_OBJECT {
public:
    virtual ~SINGLETON_OBJECT() {
        *getInstancePtr() = 0;
    }

    static T** getInstancePtr();
    static void operator delete(void* p) { Game_Delete(p); }
};

namespace combine {

// ---------------------------------------------------------------------------
// combine::VIDEOMEMORY_OBJECT (vtable RVA 0x100640, 3 slots)
// Used as secondary base (+0x50) of combine::VEHICLE_PREVIEW_ANIMATED.
// ---------------------------------------------------------------------------
class VIDEOMEMORY_OBJECT {
public:
    virtual ~VIDEOMEMORY_OBJECT() {}
    virtual HRESULT OnResetDevice() = 0; // +0x04
    virtual void OnLostDevice() = 0;     // +0x08
};
DECOMP_SIZE_ASSERT(VIDEOMEMORY_OBJECT, 0x04);

// ---------------------------------------------------------------------------
// Sub-objects owned by combine::PICTURE_CONTROL_WITH_TOOLTIP (vtable RVA 0xfe41c)
// Verified from SetVisible (0x10071d40) and UpdateRects (0x10071dd0).
// ---------------------------------------------------------------------------
struct PictureControlVisual {
    u8 m_pad00[0x14];   // +0x00..+0x13
    int m_x;            // +0x14
    int m_y;            // +0x18
    int m_width;        // +0x1C
    int m_height;       // +0x20
    u8 m_pad24[0x14];   // +0x24..+0x37
    bool m_bVisible;    // +0x38
};
DECOMP_OFFSET_ASSERT(PictureControlVisual, m_x, 0x14);
DECOMP_OFFSET_ASSERT(PictureControlVisual, m_y, 0x18);
DECOMP_OFFSET_ASSERT(PictureControlVisual, m_width, 0x1C);
DECOMP_OFFSET_ASSERT(PictureControlVisual, m_height, 0x20);
DECOMP_OFFSET_ASSERT(PictureControlVisual, m_bVisible, 0x38);

struct PictureControlOverlay {
    u8 m_pad00[0x10];   // +0x00..+0x0F
    RECT m_rc;          // +0x10..+0x1F
    bool m_bVisible;    // +0x20
};
DECOMP_OFFSET_ASSERT(PictureControlOverlay, m_rc, 0x10);
DECOMP_OFFSET_ASSERT(PictureControlOverlay, m_bVisible, 0x20);

class PICTURE_CONTROL_WITH_TOOLTIP : public CDXUTControl {
public:
    virtual ~PICTURE_CONTROL_WITH_TOOLTIP();
    virtual void Render(float fElapsedTime);
    virtual bool HandleMouse(UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam);
    virtual void OnMouseEnter();
    virtual void OnMouseLeave();
    virtual void SetVisible(bool bVisible);
    virtual void UpdateRects();

    void onMouseMove(POINT pt);
    void destroyBody();

    static void operator delete(void* p) { Game_Delete(p); }

    PictureControlVisual* m_pVisual;   // +0x50
    PictureControlOverlay* m_pOverlay; // +0x54
    CDXUTControl m_tooltip;            // +0x58..+0xA7
};
DECOMP_OFFSET_ASSERT(PICTURE_CONTROL_WITH_TOOLTIP, m_pVisual, 0x50);
DECOMP_OFFSET_ASSERT(PICTURE_CONTROL_WITH_TOOLTIP, m_pOverlay, 0x54);
DECOMP_OFFSET_ASSERT(PICTURE_CONTROL_WITH_TOOLTIP, m_tooltip, 0x58);
DECOMP_SIZE_ASSERT(PICTURE_CONTROL_WITH_TOOLTIP, 0xA8);

// ---------------------------------------------------------------------------
// combine::VEHICLE_PREVIEW_ANIMATED (vtables RVA 0xff954 and 0xff9a8)
// RTTI: CDXUTControl (+0x00), combine::VIDEOMEMORY_OBJECT (+0x50).
// ---------------------------------------------------------------------------
class VEHICLE_PREVIEW_ANIMATED
    : public CDXUTControl
    , public VIDEOMEMORY_OBJECT {
public:
    virtual ~VEHICLE_PREVIEW_ANIMATED();
    virtual HRESULT OnResetDevice();
    virtual void OnLostDevice();

    void destroyBody();
    void resetDeviceImpl1();
    void resetDeviceImpl2();
    void lostDeviceImpl();

    static void operator delete(void* p) { Game_Delete(p); }
};
DECOMP_SIZE_ASSERT(VEHICLE_PREVIEW_ANIMATED, 0x54);

// ---------------------------------------------------------------------------
// Minimal preview button base shared by VEHICLE_PREVIEW_TINY (0xff9cc)
// and GAME_LEVEL_CONTROL (0xfd8dc).
// ---------------------------------------------------------------------------
class PreviewButtonBase : public CDXUTControl {
public:
    virtual ~PreviewButtonBase() {}
    virtual void UpdatePreview() = 0;     // [20] +0x50
    virtual void ReleaseResources();      // [21] +0x54: 0x10086d30 (shared)

    u8 m_pad50[0x30];                     // +0x50..+0x7F
    IUnknownView* m_pTexture;             // +0x80 (released in 0x10086d30)
    GameRefCountedObject* m_pResource;    // +0x84 (ref-decremented & deleted in 0x10086d30)
};
DECOMP_OFFSET_ASSERT(PreviewButtonBase, m_pTexture, 0x80);
DECOMP_OFFSET_ASSERT(PreviewButtonBase, m_pResource, 0x84);
DECOMP_SIZE_ASSERT(PreviewButtonBase, 0x88);

class VEHICLE_PREVIEW_TINY : public PreviewButtonBase {
public:
    virtual ~VEHICLE_PREVIEW_TINY();
    virtual HRESULT OnInit();
    virtual void OnMouseEnter();
    virtual void RefreshPreview();        // [22] +0x58: 0x10086d80

    void destroyBody();
    void refreshStep();

    static void operator delete(void* p) { Game_Delete(p); }
};
DECOMP_SIZE_ASSERT(VEHICLE_PREVIEW_TINY, 0x88);

class GAME_LEVEL_CONTROL : public PreviewButtonBase {
public:
    virtual ~GAME_LEVEL_CONTROL();
    virtual HRESULT OnInit();
    virtual void RefreshLevel();          // [22] +0x58: 0x1005ab00

    void destroyBody();
    void refreshLevelImpl();

    static void operator delete(void* p) { Game_Delete(p); }

    u8 m_pad88[0x20];                     // +0x88..+0xA7
    int m_nState;                         // +0xA8 (tested in OnInit 0x1005ae44)
};
DECOMP_OFFSET_ASSERT(GAME_LEVEL_CONTROL, m_nState, 0xA8);
DECOMP_SIZE_ASSERT(GAME_LEVEL_CONTROL, 0xAC);

// ---------------------------------------------------------------------------
// Dialog hierarchy: combine::GUI_DIALOG (size 0x28), SINGLETON_OBJECT<T>,
// DIALOG_LANGUAGE (0xfb694 / 0xfb6b4 / 0xfb6bc),
// DIALOG_ADS (0xfaf40 / 0xfaf60 / 0xfaf68 / 0xfaf70),
// DIALOG_MESSAGEBOX (0xfba18).
// ---------------------------------------------------------------------------
class GUI_DIALOG {
public:
    virtual ~GUI_DIALOG();                                                            // [0] +0x00
    virtual bool MsgProc(void* hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);        // [1] +0x04: 0x1005e2e0
    virtual bool OnDialogEvent(UINT nEvent, int nControlID, CDXUTControl* pControl);  // [2] +0x08
    virtual void OnEvent3();                                                          // [3] +0x0C
    virtual void OnEvent4();                                                          // [4] +0x10
    virtual void OnEvent5();                                                          // [5] +0x14
    virtual void OnEvent6(void* arg);                                                 // [6] +0x18

    static void operator delete(void* p) { Game_Delete(p); }

    CDXUTDialog* m_pDialog;   // +0x04 (0x1005e2eb)
    u8 m_pad08[0x1D];         // +0x08..+0x24
    bool m_bDisabled;         // +0x25 (0x1005e2e0)
    u8 m_pad26[0x02];         // +0x26..+0x27
};
DECOMP_OFFSET_ASSERT(GUI_DIALOG, m_pDialog, 0x04);
DECOMP_OFFSET_ASSERT(GUI_DIALOG, m_bDisabled, 0x25);
DECOMP_SIZE_ASSERT(GUI_DIALOG, 0x28);

class DIALOG_LANGUAGE
    : public GUI_DIALOG
    , public ::SINGLETON_OBJECT<DIALOG_LANGUAGE> {
public:
    DIALOG_LANGUAGE();
    virtual ~DIALOG_LANGUAGE();

    static void operator delete(void* p) { Game_Delete(p); }
};
DECOMP_SIZE_ASSERT(DIALOG_LANGUAGE, 0x2C);

class DIALOG_ADS
    : public GUI_DIALOG
    , public ::SINGLETON_OBJECT<DIALOG_ADS> {
public:
    DIALOG_ADS();
    virtual ~DIALOG_ADS();
    virtual bool OnDialogEvent(UINT nEvent, int nControlID, CDXUTControl* pControl);

    void onConfirm();

    static void operator delete(void* p) { Game_Delete(p); }
};
DECOMP_SIZE_ASSERT(DIALOG_ADS, 0x2C);

typedef bool (__stdcall* MessageBoxCallbackFn)(int result, void* userContext);

class DIALOG_MESSAGEBOX : public GUI_DIALOG {
public:
    virtual bool OnDialogEvent(UINT nEvent, int nControlID, CDXUTControl* pControl);

    static void operator delete(void* p) { Game_Delete(p); }

    MessageBoxCallbackFn m_pCallback; // +0x28 (0x10023620, 0x10023631)
    void* m_pCallbackUserContext;     // +0x2C (0x10023627, 0x10023638)
};
DECOMP_OFFSET_ASSERT(DIALOG_MESSAGEBOX, m_pCallback, 0x28);
DECOMP_OFFSET_ASSERT(DIALOG_MESSAGEBOX, m_pCallbackUserContext, 0x2C);
DECOMP_SIZE_ASSERT(DIALOG_MESSAGEBOX, 0x30);

// Minimal Steam CCallbackBase view for CCallback<DIALOG_ADS, GameOverlayActivated_t, 0> (vtable 0xfaf70).
class CCallback_GameOverlayActivated {
public:
    virtual void Run(void* pvParam) = 0;
    virtual void Run(void* pvParam, bool bIOFailure, unsigned long long hSteamAPICall) = 0;
    virtual int GetCallbackSizeBytes();
};
DECOMP_SIZE_ASSERT(CCallback_GameOverlayActivated, 0x04);

} // namespace combine
