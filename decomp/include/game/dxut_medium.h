#pragma once

#include "game/dxut_lists.h"

#ifndef _WINDEF_
extern "C" __declspec(dllimport) void* __stdcall SetCapture(void* hWnd);
extern "C" __declspec(dllimport) BOOL __stdcall ReleaseCapture(void);
#endif

// Window messages / DXUT event IDs / virtual keys used in Wave 4 DXUT controls.
#define WM_KEYDOWN       0x0100
#define WM_MOUSEMOVE     0x0200
#define WM_LBUTTONDOWN   0x0201
#define WM_LBUTTONUP     0x0202
#define WM_LBUTTONDBLCLK 0x0203
#define WM_MOUSEWHEEL    0x020A

#define VK_PRIOR 0x21
#define VK_NEXT  0x22
#define VK_END   0x23
#define VK_HOME  0x24
#define VK_LEFT  0x25
#define VK_UP    0x26
#define VK_RIGHT 0x27
#define VK_DOWN  0x28

#define EVENT_SLIDER_VALUE_CHANGED 0x0501

// DXUT_CONTROL_STATE enum values matching Game.dll.
enum DXUT_CONTROL_STATE {
    DXUT_STATE_NORMAL    = 0,
    DXUT_STATE_DISABLED  = 1,
    DXUT_STATE_HIDDEN    = 2,
    DXUT_STATE_FOCUS     = 3,
    DXUT_STATE_MOUSEOVER = 4,
    DXUT_STATE_PRESSED   = 5,
};

// Verified sprite field (+0x20) inside CDXUTDialogResourceManager (0x100e08a0, 0x100df7d6).
struct DXUTResourceManagerRenderSlice {
    u8 m_pad00[0x20]; // +0x00..+0x1F
    void* m_pSprite;  // +0x20
};

DECOMP_OFFSET_ASSERT(DXUTResourceManagerRenderSlice, m_pSprite, 0x20);
DECOMP_SIZE_ASSERT(DXUTResourceManagerRenderSlice, 0x24);

// External DXUT helper declarations (implemented in Game.dll; some use LTCG custom ABI).
void dxut_blend_color(DXUTBlendColor* pBlend, int iState, float fElapsedTime, float fRate);
void dxut_draw_text(CDXUTDialog* pDialog, const wchar_t* strText, CDXUTElement* pElement,
                    const RECT* prcDest, bool bShadow, int nCount);
void dxut_draw_sprite(CDXUTDialog* pDialog, CDXUTElement* pElement, const RECT* prcDest, float fDepth);
