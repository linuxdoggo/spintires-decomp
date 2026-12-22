#pragma once

#include "game/dxut_controls_ext.h"

// Wave 9 matching decompilation: CDXUTComboBox / CDXUTEditBox vtable methods.
// Class layouts are reconstructed from the ctors and the methods implemented here.

#ifndef WM_KEYDOWN
#define WM_KEYDOWN 0x0100
#endif
#ifndef WM_CHAR
#define WM_CHAR 0x0102
#endif
#ifndef EVENT_COMBOBOX_SELECTION_CHANGED
#define EVENT_COMBOBOX_SELECTION_CHANGED 0x0201
#endif

// Font / resource-manager slices used by CDXUTComboBox::UpdateRects (0x100dd080..0x100dd095).
struct Wave9FontNode {
    u8 m_pad00[0x208]; // +0x00..+0x207
    int m_nHeight;     // +0x208
};

DECOMP_OFFSET_ASSERT(Wave9FontNode, m_nHeight, 0x208);

struct Wave9ResourceManager {
    u8 m_pad00[0x14];     // +0x00..+0x13
    Wave9FontNode** m_pFonts; // +0x14
};

DECOMP_OFFSET_ASSERT(Wave9ResourceManager, m_pFonts, 0x14);

// One entry of CDXUTComboBox's item array (accessed at 0x100e0106..0x100e011b).
struct DXUTComboBoxItem {
    u8 m_pad00[0x0C]; // +0x00..+0x0B
    RECT m_rcActive;  // +0x0C..+0x1B
    bool m_bVisible;  // +0x1C
};

DECOMP_OFFSET_ASSERT(DXUTComboBoxItem, m_rcActive, 0x0C);
DECOMP_OFFSET_ASSERT(DXUTComboBoxItem, m_bVisible, 0x1C);

// Reconstructed from CDXUTComboBox ctor (0x100e5e40), UpdateRects (0x100dcf20),
// HandleKeyboard (0x100dcd50) and HandleMouse (0x100dff80). Vtable @ RVA 0x104f34 (21 slots).
class CDXUTComboBox : public CDXUTButton {
public:
    virtual bool HandleKeyboard(UINT uMsg, WPARAM wParam, LPARAM lParam);         // [ 5] 0x100dcd50
    virtual bool HandleMouse(UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam);  // [ 6] 0x100dff80
    virtual void UpdateRects();                                                  // [19] 0x100dcf20

    int m_iSelected;           // +0x64 (init -1 at 0x100e5e7e)
    int m_iFocused;            // +0x68 (init -1 at 0x100e5e81)
    int m_nDropHeight;         // +0x6C (init 100 at 0x100e5e8b)
    CDXUTScrollBar m_ScrollBar; // +0x70..+0x113
    u8 m_pad114[0x10];          // +0x114..+0x123
    int m_nCaret;              // +0x124
    int m_nSBWidth;            // +0x128 (init 16 at 0x100e5e92)
    bool m_bOpened;            // +0x12C (init 0 at 0x100e5e78; 0x100dcdb1, 0x100dcddc)
    u8 m_pad12D[0x03];          // +0x12D..+0x12F
    RECT m_rcText;             // +0x130..+0x13F
    RECT m_rcButton;           // +0x140..+0x14F
    RECT m_rcSelection;        // +0x150..+0x15F
    RECT m_rcDropDown;         // +0x160..+0x16F
    DXUTComboBoxItem** m_ItemsData; // +0x170 (init 0 at 0x100e5e5f)
    int m_ItemsCount;          // +0x174 (init 0 at 0x100e5e65)
    int m_ItemsMax;            // +0x178 (init 0 at 0x100e5e6b)
};

DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_iSelected, 0x64);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_iFocused, 0x68);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_nDropHeight, 0x6C);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_ScrollBar, 0x70);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_nCaret, 0x124);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_nSBWidth, 0x128);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_bOpened, 0x12C);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_rcText, 0x130);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_rcButton, 0x140);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_rcSelection, 0x150);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_rcDropDown, 0x160);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_ItemsData, 0x170);
DECOMP_OFFSET_ASSERT(CDXUTComboBox, m_ItemsCount, 0x174);
DECOMP_SIZE_ASSERT(CDXUTComboBox, 0x17C);

// Reconstructed from CDXUTEditBox ctor (0x100e3b80) and the methods implemented here.
// Vtable @ RVA 0x104fe4 (20 slots).
class CDXUTEditBox : public CDXUTControl {
public:
    virtual void UpdateRects(); // [19] 0x100daf20 (owned by dxut_lists)

    wchar_t* m_strText; // +0x50
    u8 m_pad54[0x08];   // +0x54..+0x5B
    bool m_bCaretVisible; // +0x5C
    u8 m_pad5D[0x07];   // +0x5D..+0x63
    int m_nBorder;     // +0x64
    int m_nSpacing;    // +0x68
    u8 m_pad6C[0xB8];  // +0x6C..+0x123
    int m_nCaret;      // +0x124
    bool m_bInsertMode; // +0x128
    u8 m_pad129[0x03]; // +0x129..+0x12B
    int m_nSelStart;   // +0x12C
    RECT m_rcText;     // +0x130..+0x13F
    int m_nXOffset;    // +0x140
    bool m_bMouseCaptured; // +0x144
    u8 m_pad145[0x0B]; // +0x145..+0x14F
    RECT m_rcSelection;    // +0x150..+0x15F
};

DECOMP_OFFSET_ASSERT(CDXUTEditBox, m_strText, 0x50);
DECOMP_OFFSET_ASSERT(CDXUTEditBox, m_bCaretVisible, 0x5C);
DECOMP_OFFSET_ASSERT(CDXUTEditBox, m_nBorder, 0x64);
DECOMP_OFFSET_ASSERT(CDXUTEditBox, m_nSpacing, 0x68);
DECOMP_OFFSET_ASSERT(CDXUTEditBox, m_nCaret, 0x124);
DECOMP_OFFSET_ASSERT(CDXUTEditBox, m_bInsertMode, 0x128);
DECOMP_OFFSET_ASSERT(CDXUTEditBox, m_nSelStart, 0x12C);
DECOMP_OFFSET_ASSERT(CDXUTEditBox, m_rcText, 0x130);
DECOMP_OFFSET_ASSERT(CDXUTEditBox, m_nXOffset, 0x140);
DECOMP_OFFSET_ASSERT(CDXUTEditBox, m_bMouseCaptured, 0x144);
DECOMP_OFFSET_ASSERT(CDXUTEditBox, m_rcSelection, 0x150);
