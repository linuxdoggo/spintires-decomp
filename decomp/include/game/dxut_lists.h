#pragma once

#include "game/dxut_controls_ext.h"

#ifndef _WINDEF_
extern "C" __declspec(dllimport) BOOL __stdcall InflateRect(RECT* lprc, int dx, int dy);
#endif

// Game.dll global free (0x100a5610) and DXUT helpers used by scalar deleting dtors / MsgProc.
extern "C" void __cdecl game_free(void* p);
extern "C" void* __cdecl dxut_get_hwnd();

// Font node / resource manager slice used by CDXUTListBox::UpdateRects (0x100df16a..0x100df180).
struct DXUTFontNodeSlice {
    u8 m_pad00[0x208]; // +0x00..+0x207
    int m_nHeight;     // +0x208 (0x100df177)
};

DECOMP_OFFSET_ASSERT(DXUTFontNodeSlice, m_nHeight, 0x208);

struct DXUTDialogResourceManagerSlice {
    u8 m_pad00[0x14];             // +0x00..+0x13
    DXUTFontNodeSlice** m_pFonts; // +0x14 (0x100df16d)
};

DECOMP_OFFSET_ASSERT(DXUTDialogResourceManagerSlice, m_pFonts, 0x14);

// Minimal slice of CDXUTProgressBarWithText (vtable @ RVA 0x105204, 20 slots).
// Derived from CDXUTProgressBar (0x5C); adds string object at +0x5C (ctor 0x100e5740, dtor 0x100c19a0).
class CDXUTProgressBarWithText : public CDXUTProgressBar {
public:
    virtual ~CDXUTProgressBarWithText();     // [ 0] 0x100c19a0
    virtual void Render(float fElapsedTime); // [ 3] 0x100ddc10
    void strCleanup();
    void renderBase(float fElapsedTime);

    void* m_strText;   // +0x5C (0x100e574d, 0x100c19a7)
    u32 m_dwTextState; // +0x60 (0x100e5758)
};

DECOMP_OFFSET_ASSERT(CDXUTProgressBarWithText, m_strText, 0x5C);
DECOMP_SIZE_ASSERT(CDXUTProgressBarWithText, 0x64);

// Reconstructed from CDXUTListBox ctor (0x100e5940), dtor (0x100c1970), MsgProc (0x100de830),
// and UpdateRects (0x100df0b0). Vtable @ RVA 0x10503c (20 slots).
class CDXUTListBox : public CDXUTControl {
public:
    virtual ~CDXUTListBox();                                                     // [ 0] 0x100c1970
    virtual HRESULT OnInit();                                                    // [ 1] 0x100e3ea0
    virtual bool MsgProc(UINT uMsg, WPARAM wParam, LPARAM lParam);               // [ 4] 0x100de830
    virtual bool HandleMouse(UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam); // [ 6] 0x100de860
    virtual void UpdateRects();                                                  // [19] 0x100df0b0
    void cleanup();
    void initScrollBar(CDXUTDialog* pDialog);
    void showScrollItem(int nItem);

    CDXUTScrollBar m_ScrollBar; // +0x50..+0xF3 (size 0xA4; 0x100e5947, 0x100df12f)
    u8 m_padF4[0x14];           // +0xF4..+0x107
    RECT m_rcSelection;         // +0x108..+0x117 (0x100df10e..0x100df132)
    RECT m_rcText;              // +0x118..+0x127 (0x100df0db..0x100df0f6)
    int m_nSBWidth;             // +0x128 (init 20 at 0x100e5984; 0x100df0e9)
    int m_nBorder;              // +0x12C (init 0 at 0x100e5977; item height at 0x100e18bd)
    int m_nMargin;              // +0x130 (init 0 at 0x100e5965)
    int m_nSelected;            // +0x134 (init -1 at 0x100e598e; 0x100df19a)
    int m_nSelStart;            // +0x138 (init 0 at 0x100e596b)
    bool m_bDrag;               // +0x13C (init 0 at 0x100e5971; 0x100de849)
    u8 m_pad13D[3];             // +0x13D..+0x13F
    void* m_ItemsData;          // +0x140 (0x100e594f)
    int m_ItemsCount;           // +0x144 (0x100e5955, 0x100e18df)
    int m_ItemsMax;             // +0x148 (0x100e595b)
};

DECOMP_OFFSET_ASSERT(CDXUTListBox, m_ScrollBar, 0x50);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_rcSelection, 0x108);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_rcText, 0x118);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_nSBWidth, 0x128);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_nBorder, 0x12C);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_nSelected, 0x134);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_bDrag, 0x13C);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_ItemsCount, 0x144);
DECOMP_SIZE_ASSERT(CDXUTListBox, 0x14C);

// Reconstructed from CDXUTListBoxEx vtable @ RVA 0x105094 and HandleMouse (0x100e1890).
class CDXUTListBoxEx : public CDXUTListBox {
public:
    virtual bool HandleMouse(UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam); // [ 6] 0x100e1890

    u8 m_pad14C[4];     // +0x14C..+0x14F
    int m_nHoveredItem; // +0x150 (0x100e18f3, 0x100e1903)
};

DECOMP_OFFSET_ASSERT(CDXUTListBoxEx, m_nHoveredItem, 0x150);
DECOMP_SIZE_ASSERT(CDXUTListBoxEx, 0x154);

// Reconstructed from CDXUTComboBox ctor (0x100e5e40), dtor (0x100c1840), OnFocusOut (0x100db5b0),
// SetTextColor (0x100db5c0), and OnHotkey (0x100dccf0). Vtable @ RVA 0x104f34 (21 slots).
class CDXUTComboBox : public CDXUTButton {
public:
    virtual ~CDXUTComboBox();                // [ 0] 0x100c1840
    virtual HRESULT OnInit();                // [ 1] 0x100e41a0
    virtual void OnFocusOut();               // [ 9] 0x100db5b0
    virtual void OnHotkey();                 // [12] 0x100dccf0
    virtual void SetTextColor(DWORD Color);  // [18] 0x100db5c0
    void cleanup();
    void requestFocus();
    void initScrollBar(CDXUTDialog* pDialog);

    int m_iSelected;            // +0x64 (init -1 at 0x100e5e7e; 0x100dccfc)
    int m_iFocused;             // +0x68 (init -1 at 0x100e5e81; 0x100dcd33)
    int m_nDropHeight;          // +0x6C (init 100 at 0x100e5e8b)
    CDXUTScrollBar m_ScrollBar; // +0x70..+0x113 (0x100e5e43, 0x100e5e57)
    u8 m_pad114[0x18];          // +0x114..+0x12B
    bool m_bOpened;             // +0x12C (init 0 at 0x100e5e78; 0x100db5b5, 0x100dccf3)
    u8 m_pad12D[0x43];          // +0x12D..+0x16F
    void* m_ItemsData;          // +0x170 (0x100e5e5f)
    int m_ItemsCount;           // +0x174 (0x100e5e65, 0x100dcd1e)
    int m_ItemsMax;             // +0x178 (0x100e5e6b)
};

DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_iSelected, 0x64);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_iFocused, 0x68);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_nDropHeight, 0x6C);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_ScrollBar, 0x70);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_bOpened, 0x12C);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_ItemsCount, 0x174);
DECOMP_SIZE_ASSERT(CDXUTComboBox, 0x17C);

// Reconstructed from CDXUTEditBox ctor (0x100e3b80), dtor (0x100c18d0), SetTextColor (0x100c1800),
// and UpdateRects (0x100daf20). Vtable @ RVA 0x104fe4 (20 slots).
class CDXUTEditBox : public CDXUTControl {
public:
    virtual ~CDXUTEditBox();                // [ 0] 0x100c18d0
    virtual void OnFocusIn();               // [ 8] 0x100dae40
    virtual void SetTextColor(DWORD Color); // [18] 0x100c1800
    virtual void UpdateRects();             // [19] 0x100daf20
    void cleanup();
    void resetCaretBlink();

    u8 m_pad50[0x14];    // +0x50..+0x63
    int m_nBorder;       // +0x64 (0x100daf5c)
    int m_nSpacing;      // +0x68 (0x100db064)
    RECT m_rcText;       // +0x6C..+0x7B (0x100daf4b)
    RECT m_rcRender[9];  // +0x7C..+0x10B (0x100daf72..0x100db062)
    u8 m_pad10C[0x28];   // +0x10C..+0x133
    DWORD m_TextColor;   // +0x134 (0x100c1806)
};

DECOMP_OFFSET_ASSERT(CDXUTEditBox, m_nBorder, 0x64);
DECOMP_OFFSET_ASSERT(CDXUTEditBox, m_nSpacing, 0x68);
DECOMP_OFFSET_ASSERT(CDXUTEditBox, m_rcText, 0x6C);
DECOMP_OFFSET_ASSERT(CDXUTEditBox, m_rcRender, 0x7C);
DECOMP_OFFSET_ASSERT(CDXUTEditBox, m_TextColor, 0x134);
DECOMP_SIZE_ASSERT(CDXUTEditBox, 0x138);


