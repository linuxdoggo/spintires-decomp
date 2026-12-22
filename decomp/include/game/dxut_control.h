#pragma once

#include "decomp_macros.h"

// Minimal Win32 forward/POD definitions matching the Windows SDK x86 ABI.
// Avoids pulling in <windows.h> so headers stay self-contained under MSVC 9.0 and clang.
#ifndef _WINDEF_
typedef int BOOL;
typedef unsigned int UINT;
typedef unsigned long DWORD;
typedef unsigned int WPARAM;
typedef long LPARAM;
typedef long HRESULT;
typedef struct tagPOINT {
    long x;
    long y;
} POINT;
typedef struct tagRECT {
    long left;
    long top;
    long right;
    long bottom;
} RECT;
extern "C" __declspec(dllimport) BOOL __stdcall PtInRect(const RECT* lprc, POINT pt);
extern "C" __declspec(dllimport) BOOL __stdcall SetRect(RECT* lprc, int xLeft, int yTop, int xRight, int yBottom);
extern "C" __declspec(dllimport) BOOL __stdcall OffsetRect(RECT* lprc, int dx, int dy);
#endif

class CDXUTControl;

typedef void (__stdcall* PCALLBACKDXUTGUIEVENT)(UINT nEvent, int nControlID, CDXUTControl* pControl, void* pUserContext);

struct D3DXCOLOR {
    float r;
    float g;
    float b;
    float a;
};

// Reconstructed from CDXUTElement::Refresh (0x100da9f0) and CDXUTControl::SetTextColor (0x100db910).
// Stride between TextureColor.States[2] (+0x24) and FontColor.States[2] (+0x4C) is 0x28 bytes.
struct DXUTBlendColor {
    DWORD States[6];   // +0x00..+0x17
    D3DXCOLOR Current; // +0x18..+0x27
};

DECOMP_SIZE_ASSERT(DXUTBlendColor, 0x28);
DECOMP_OFFSET_ASSERT(DXUTBlendColor, Current, 0x18);

class CDXUTElement {
public:
    UINT iTexture;               // +0x00
    UINT iFont;                  // +0x04 (written in CDXUTControl::OnInit at 0x100dd1e9)
    DWORD dwTextFormat;          // +0x08
    RECT rcTexture;              // +0x0C..+0x1B
    DXUTBlendColor TextureColor; // +0x1C..+0x43
    DXUTBlendColor FontColor;    // +0x44..+0x6B (written in SetTextColor at 0x100db91f)
};

DECOMP_OFFSET_ASSERT(CDXUTElement, iFont, 0x04);
DECOMP_OFFSET_ASSERT(CDXUTElement, TextureColor, 0x1C);
DECOMP_OFFSET_ASSERT(CDXUTElement, FontColor, 0x44);
DECOMP_SIZE_ASSERT(CDXUTElement, 0x6C);

template <typename T>
class CGrowableArray {
public:
    T* m_pData;     // +0x00
    u32 m_nSize;    // +0x04
    u32 m_nMaxSize; // +0x08
};

DECOMP_SIZE_ASSERT(CGrowableArray<CDXUTElement*>, 0x0C);

// Minimal verified subset of CDXUTDialog fields used by CDXUTControl / widgets.
class CDXUTDialog {
public:
    bool m_bNonUserEvents;                    // +0x00 (0x100dd159)
    bool m_bKeyboardInput;                    // +0x01 (0x1005a5b6, 0x100c1726)
    u8 m_pad02[0x22];                         // +0x02..+0x23
    UINT m_nDefaultFont;                      // +0x24 (0x100dd1d7)
    u8 m_pad28[0x02];                         // +0x28..+0x29
    bool m_bCaption;                          // +0x2A (0x100da96d)
    u8 m_pad2B[0x1D];                         // +0x2B..+0x47
    int m_nCaptionHeight;                     // +0x48 (0x100da976)
    u8 m_pad4C[0x20];                         // +0x4C..+0x6B
    void* m_pManager;                         // +0x6C (0x100e089d)
    PCALLBACKDXUTGUIEVENT m_pCallbackEvent;   // +0x70 (0x1005a5f2, 0x100dd14c)
    void* m_pCallbackEventUserContext;        // +0x74 (0x1005a5f9, 0x100dd15e)
};

DECOMP_OFFSET_ASSERT(CDXUTDialog, m_bNonUserEvents, 0x00);
DECOMP_OFFSET_ASSERT(CDXUTDialog, m_bKeyboardInput, 0x01);
DECOMP_OFFSET_ASSERT(CDXUTDialog, m_nDefaultFont, 0x24);
DECOMP_OFFSET_ASSERT(CDXUTDialog, m_bCaption, 0x2A);
DECOMP_OFFSET_ASSERT(CDXUTDialog, m_nCaptionHeight, 0x48);
DECOMP_OFFSET_ASSERT(CDXUTDialog, m_pManager, 0x6C);
DECOMP_OFFSET_ASSERT(CDXUTDialog, m_pCallbackEvent, 0x70);
DECOMP_OFFSET_ASSERT(CDXUTDialog, m_pCallbackEventUserContext, 0x74);

// Reconstructed layout of DXUT's CDXUTControl in Spintires Game.dll (MSVC 9.0, x86).
// Vtable @ RVA 0x104d14 (20 slots). Every field offset verified against ctor 0x100e2990,
// dtor 0x100e2920, and virtual methods 0x1000fe70..0x100dd1d0.
class CDXUTControl {
public:
    virtual ~CDXUTControl();                                              // [ 0] +0x00: 0x100c1930
    virtual HRESULT OnInit();                                             // [ 1] +0x04: 0x100dd1d0
    virtual void Refresh();                                               // [ 2] +0x08: 0x100db8b0
    virtual void Render(float fElapsedTime);                              // [ 3] +0x0C: 0x100b8a40
    virtual bool MsgProc(UINT uMsg, WPARAM wParam, LPARAM lParam);        // [ 4] +0x10: 0x1000fe70
    virtual bool HandleKeyboard(UINT uMsg, WPARAM wParam, LPARAM lParam); // [ 5] +0x14: 0x1000fe70
    virtual bool HandleMouse(UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam); // [ 6] +0x18: 0x1000fe80
    virtual bool CanHaveFocus();                                          // [ 7] +0x1C: 0x10053d70
    virtual void OnFocusIn();                                             // [ 8] +0x20: 0x1000fe90
    virtual void OnFocusOut();                                            // [ 9] +0x24: 0x1000fea0
    virtual void OnMouseEnter();                                          // [10] +0x28: 0x1000feb0
    virtual void OnMouseLeave();                                          // [11] +0x2C: 0x1000fec0
    virtual void OnHotkey();                                              // [12] +0x30: 0x100bf850
    virtual BOOL ContainsPoint(POINT pt);                                 // [13] +0x34: 0x1000fed0
    virtual void SetEnabled(bool bEnabled);                               // [14] +0x38: 0x1000fef0
    virtual bool GetEnabled();                                            // [15] +0x3C: 0x1000ff00
    virtual void SetVisible(bool bVisible);                               // [16] +0x40: 0x1000ff10
    virtual bool GetVisible();                                            // [17] +0x44: 0x1000ff20
    virtual void SetTextColor(DWORD Color);                               // [18] +0x48: 0x100db910
    virtual void UpdateRects();                                           // [19] +0x4C: 0x100da0e0

    bool m_bVisible;                          // +0x04
    bool m_bMouseOver;                        // +0x05
    bool m_bHasFocus;                         // +0x06
    bool m_bIsDefault;                        // +0x07
    int m_x;                                  // +0x08
    int m_y;                                  // +0x0C
    int m_width;                              // +0x10
    int m_height;                             // +0x14
    CDXUTDialog* m_pDialog;                   // +0x18
    UINT m_Index;                             // +0x1C
    CGrowableArray<CDXUTElement*> m_Elements; // +0x20..+0x2B
    int m_ID;                                 // +0x2C
    int m_Type;                               // +0x30
    UINT m_nHotkey;                           // +0x34
    void* m_pUserData;                        // +0x38
    bool m_bEnabled;                          // +0x3C
    u8 m_pad3D[3];                            // +0x3D..+0x3F
    RECT m_rcBoundingBox;                     // +0x40..+0x4F
};

DECOMP_OFFSET_ASSERT(CDXUTControl, m_bVisible, 0x04);
DECOMP_OFFSET_ASSERT(CDXUTControl, m_bMouseOver, 0x05);
DECOMP_OFFSET_ASSERT(CDXUTControl, m_bHasFocus, 0x06);
DECOMP_OFFSET_ASSERT(CDXUTControl, m_bIsDefault, 0x07);
DECOMP_OFFSET_ASSERT(CDXUTControl, m_x, 0x08);
DECOMP_OFFSET_ASSERT(CDXUTControl, m_y, 0x0C);
DECOMP_OFFSET_ASSERT(CDXUTControl, m_width, 0x10);
DECOMP_OFFSET_ASSERT(CDXUTControl, m_height, 0x14);
DECOMP_OFFSET_ASSERT(CDXUTControl, m_pDialog, 0x18);
DECOMP_OFFSET_ASSERT(CDXUTControl, m_Index, 0x1C);
DECOMP_OFFSET_ASSERT(CDXUTControl, m_Elements, 0x20);
DECOMP_OFFSET_ASSERT(CDXUTControl, m_ID, 0x2C);
DECOMP_OFFSET_ASSERT(CDXUTControl, m_Type, 0x30);
DECOMP_OFFSET_ASSERT(CDXUTControl, m_nHotkey, 0x34);
DECOMP_OFFSET_ASSERT(CDXUTControl, m_pUserData, 0x38);
DECOMP_OFFSET_ASSERT(CDXUTControl, m_bEnabled, 0x3C);
DECOMP_OFFSET_ASSERT(CDXUTControl, m_rcBoundingBox, 0x40);
DECOMP_SIZE_ASSERT(CDXUTControl, 0x50);
