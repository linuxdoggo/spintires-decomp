#pragma once

#include "game/dxut_controls_ext.h"

// ---------------------------------------------------------------------------
// Wave 9 unit: CDXUTListBox methods in 0x100d..0x100e (no_sse2, /Oy- /GS-).
//
// CDXUTListBox is re-declared here (instead of including game/dxut_lists.h) so
// that the vtable methods owned by this unit - HandleKeyboard [5] and Render [3]
// - can be declared without editing another unit's header. Layout matches
// game/dxut_lists.h exactly (verified from CDXUTListBox ctor 0x100e5940,
// HandleKeyboard 0x100deda0, HandleMouse 0x100de860, Render 0x100de460).
// ---------------------------------------------------------------------------

struct CDXUTListBoxItem {
    u8 m_pad00[0x414];  // +0x00..+0x413
    u8 m_dwItemFlags;   // +0x414 (tested with & 2 / & 1 in 0x100deda0, 0x100de860)
};

DECOMP_OFFSET_ASSERT(CDXUTListBoxItem, m_dwItemFlags, 0x414);

class CDXUTListBox : public CDXUTControl {
public:
    virtual ~CDXUTListBox();                                                       // [ 0] 0x100c1970
    virtual HRESULT OnInit();                                                      // [ 1] 0x100e3ea0
    virtual void Render(float fElapsedTime);                                       // [ 3] 0x100de460
    virtual bool MsgProc(UINT uMsg, WPARAM wParam, LPARAM lParam);                  // [ 4] 0x100de830
    virtual bool HandleKeyboard(UINT uMsg, WPARAM wParam, LPARAM lParam);           // [ 5] 0x100deda0
    virtual bool HandleMouse(UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam);    // [ 6] 0x100de860
    virtual void UpdateRects();                                                    // [19] 0x100df0b0

    CDXUTScrollBar m_ScrollBar;     // +0x50..+0xF3 (size 0xA4)
    u8 m_padF4[0x14];              // +0xF4..+0x107
    RECT m_rcSelection;            // +0x108..+0x117
    RECT m_rcText;                 // +0x118..+0x127
    int m_nSBWidth;                // +0x128
    int m_nBorder;                 // +0x12C
    int m_nMargin;                 // +0x130 (bit 0 tested as multi-select in 0x100deda9)
    int m_nSelected;               // +0x134
    int m_nSelStart;               // +0x138
    bool m_bDrag;                  // +0x13C
    u8 m_pad13D[3];                // +0x13D..+0x13F
    CDXUTListBoxItem** m_Items;     // +0x140
    int m_ItemsCount;              // +0x144
    int m_ItemsMax;                // +0x148
};

DECOMP_OFFSET_ASSERT(CDXUTListBox, m_ScrollBar, 0x50);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_rcSelection, 0x108);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_rcText, 0x118);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_nSBWidth, 0x128);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_nBorder, 0x12C);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_nMargin, 0x130);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_nSelected, 0x134);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_nSelStart, 0x138);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_bDrag, 0x13C);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_Items, 0x140);
DECOMP_OFFSET_ASSERT(CDXUTListBox, m_ItemsCount, 0x144);
DECOMP_SIZE_ASSERT(CDXUTListBox, 0x14C);
