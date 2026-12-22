#pragma once

#include "game/dxut_control.h"

#define EVENT_BUTTON_CLICKED   0x0101
#define EVENT_CHECKBOX_CHANGED 0x0401

typedef void (__stdcall* PCALLBACKDXUTSOUND)(int nSoundID, void* pUserContext);
extern PCALLBACKDXUTSOUND g_pDXUTSoundCallback;
extern void* g_pDXUTSoundUserContext;
extern CDXUTControl* g_pDXUTControlFocus;

// Reconstructed from CDXUTProgressBar ctor (0x100e35b0) and Render (0x100dc500).
// Vtable @ RVA 0x10514c (20 slots).
class CDXUTProgressBar : public CDXUTControl {
public:
    virtual ~CDXUTProgressBar(); // [ 0] 0x100c1930
    void dtorBody();

    float m_fValue;      // +0x50
    DWORD m_dwColorBack; // +0x54 (init 0xFF3C3C3C)
    DWORD m_dwColorFill; // +0x58 (init 0xFF3C3C3C)
};

DECOMP_OFFSET_ASSERT(CDXUTProgressBar, m_fValue, 0x50);
DECOMP_OFFSET_ASSERT(CDXUTProgressBar, m_dwColorBack, 0x54);
DECOMP_OFFSET_ASSERT(CDXUTProgressBar, m_dwColorFill, 0x58);
DECOMP_SIZE_ASSERT(CDXUTProgressBar, 0x5C);

// Reconstructed from CDXUTSlider ctor (0x100e3fc0), CanHaveFocus (0x100c1790),
// ContainsPoint (0x100da040), and UpdateRects (0x100db510).
// Vtable @ RVA 0x104f8c (20 slots).
class CDXUTSlider : public CDXUTControl {
public:
    virtual void Render(float fElapsedTime);                                     // [ 3] 0x100df780
    virtual bool HandleKeyboard(UINT uMsg, WPARAM wParam, LPARAM lParam);        // [ 5] 0x100dcb90
    virtual bool HandleMouse(UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam); // [ 6] 0x100df8a0
    virtual bool CanHaveFocus();                                                 // [ 7] 0x100c1790
    virtual BOOL ContainsPoint(POINT pt);                                        // [13] 0x100da040
    virtual void UpdateRects();                                                  // [19] 0x100db510
    void requestFocus();
    void setValueInternal(int nValue, bool bFromInput);
    int valueFromPos(int x);

    int m_nValue;    // +0x50 (init 50)
    int m_nMin;      // +0x54 (init 0)
    int m_nMax;      // +0x58 (init 100)
    int m_nDragX;    // +0x5C
    int m_nButtonX;  // +0x60 (written at 0x100db59e)
    bool m_bPressed; // +0x64 (init false)
    u8 m_pad65[3];   // +0x65..+0x67
    RECT m_rcButton; // +0x68..+0x77 (0x100da067, 0x100db53f)
};

DECOMP_OFFSET_ASSERT(CDXUTSlider, m_nValue, 0x50);
DECOMP_OFFSET_ASSERT(CDXUTSlider, m_nMin, 0x54);
DECOMP_OFFSET_ASSERT(CDXUTSlider, m_nMax, 0x58);
DECOMP_OFFSET_ASSERT(CDXUTSlider, m_nButtonX, 0x60);
DECOMP_OFFSET_ASSERT(CDXUTSlider, m_bPressed, 0x64);
DECOMP_OFFSET_ASSERT(CDXUTSlider, m_rcButton, 0x68);
DECOMP_SIZE_ASSERT(CDXUTSlider, 0x78);

// Reconstructed from CDXUTStatic ctor (0x100e4220), dtor (0x100c1810), and Render (0x100e0840).
// Vtable @ RVA 0x104e7c (21 slots).
class CDXUTStatic : public CDXUTControl {
public:
    virtual ~CDXUTStatic();                       // [ 0] 0x100c1810
    virtual void Render(float fElapsedTime);      // [ 3] 0x100e0840
    virtual void SetText(const wchar_t* strText); // [20] 0x100db6f0
    void strCleanup();
    void baseDtorBody();

    u8 m_pad50[0x08];       // +0x50..+0x57
    void* m_strHeader;      // +0x58 (string object destroyed at 0x100c1817)
    const wchar_t* m_pText; // +0x5C (tested at 0x100e088d)
};

DECOMP_OFFSET_ASSERT(CDXUTStatic, m_strHeader, 0x58);
DECOMP_OFFSET_ASSERT(CDXUTStatic, m_pText, 0x5C);
DECOMP_SIZE_ASSERT(CDXUTStatic, 0x60);

// Reconstructed from CDXUTButton ctor (0x100e5b20), OnMouseEnter (0x100db6a0),
// and OnHotkey (0x1005a5b0).
// Vtable @ RVA 0x104d6c (21 slots).
class CDXUTButton : public CDXUTStatic {
public:
    virtual bool HandleMouse(UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam); // [ 6] 0x100e0760
    virtual void OnMouseEnter();                                                 // [10] 0x100db6a0
    virtual void OnHotkey();                                                     // [12] 0x1005a5b0
    void clearFocus();
    void requestFocus();

    bool m_bPressed; // +0x60 (init false)
    u8 m_pad61[3];   // +0x61..+0x63
};

DECOMP_OFFSET_ASSERT(CDXUTButton, m_bPressed, 0x60);
DECOMP_SIZE_ASSERT(CDXUTButton, 0x64);

// Reconstructed from CDXUTCheckBox ctor (0x100e5eb0), ContainsPoint (0x100da090),
// UpdateRects (0x100db5f0), and SetCheckedInternal (0x100dd140).
// Vtable @ RVA 0x104ed4 (22 slots).
class CDXUTCheckBox : public CDXUTButton {
public:
    virtual void Render(float fElapsedTime);                                     // [ 3] 0x100e0380
    virtual bool HandleMouse(UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam); // [ 6] 0x100e04f0
    virtual void OnHotkey();                                                     // [12] 0x100c1720
    virtual BOOL ContainsPoint(POINT pt);                                        // [13] 0x100da090
    virtual void UpdateRects();                                                  // [19] 0x100db5f0
    virtual void SetCheckedInternal(bool bChecked, bool bFromInput);             // [21] 0x100dd140
    void requestFocus();

    bool m_bChecked; // +0x64 (init false)
    u8 m_pad65[3];   // +0x65..+0x67
    RECT m_rcButton; // +0x68..+0x77 (0x100da0b7, 0x100db61f)
    RECT m_rcText;   // +0x78..+0x87 (0x100db658)
};

DECOMP_OFFSET_ASSERT(CDXUTCheckBox, m_bChecked, 0x64);
DECOMP_OFFSET_ASSERT(CDXUTCheckBox, m_rcButton, 0x68);
DECOMP_OFFSET_ASSERT(CDXUTCheckBox, m_rcText, 0x78);
DECOMP_SIZE_ASSERT(CDXUTCheckBox, 0x88);

// Minimal slice of CDXUTControlScroller (vtable @ RVA 0x1051a4, 22 slots).
class CDXUTControlScroller : public CDXUTControl {
public:
    virtual bool HandleKeyboard(UINT uMsg, WPARAM wParam, LPARAM lParam); // [ 5] 0x100da020
    virtual bool IsScrollbarVisible();                                    // [20] 0x100c1780

    bool m_bShowScrollbar; // +0x50 (0x100c1780)
    u8 m_pad51[3];         // +0x51..+0x53
};

DECOMP_OFFSET_ASSERT(CDXUTControlScroller, m_bShowScrollbar, 0x50);
