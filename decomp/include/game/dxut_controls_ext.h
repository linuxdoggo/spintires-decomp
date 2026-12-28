#pragma once

#include "game/dxut_widgets.h"

// Minimal slice of IDirect3DTexture9 used by CDXUT3StatePictureButton::UpdateState (0x100da890).
// Surface descriptor layout verified from [ebp-0x24] read at [ebp-0x0c] (offset +0x18).
struct DXUTSurfaceDesc {
    u8 m_pad00[0x18]; // +0x00..+0x17
    int m_nExtent;    // +0x18 (D3DSURFACE_DESC::Width; read at 0x100da8b9)
    int m_nHeight;    // +0x1C (D3DSURFACE_DESC::Height)
};

DECOMP_OFFSET_ASSERT(DXUTSurfaceDesc, m_nExtent, 0x18);
DECOMP_SIZE_ASSERT(DXUTSurfaceDesc, 0x20);

class IDirect3DTexture9Slice {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual HRESULT __stdcall GetLevelDesc(UINT Level, DXUTSurfaceDesc* pDesc); // +0x44 (0x100da8b4)
};

// Child picture object owned by CDXUTPictureButton (+0x64).
// Field offsets verified from 0x100da890, 0x100da930, 0x100da9b0, 0x100da9d0.
struct DXUTPictureSlice {
    u8 m_pad00[0x04];                  // +0x00..+0x03
    int m_rcSrcTop;                    // +0x04 (0x100da8cd, 0x100da8f8, 0x100da911)
    u8 m_pad08[0x04];                  // +0x08..+0x0B
    int m_rcSrcBottom;                 // +0x0C (0x100da8dc, 0x100da8fe, 0x100da91a)
    u8 m_pad10[0x04];                  // +0x10..+0x13
    int m_x;                           // +0x14 (0x100da95e)
    int m_y;                           // +0x18 (0x100da967, 0x100da979)
    int m_width;                       // +0x1C (0x100da982)
    int m_height;                      // +0x20 (0x100da98b)
    u8 m_pad24[0x14];                  // +0x24..+0x37
    bool m_bVisible;                   // +0x38 (0x100da9bc)
    u8 m_pad39[0x02];                  // +0x39..+0x3A
    bool m_bDisabled;                  // +0x3B (0x100da9e1)
    u8 m_pad3C[0x28];                  // +0x3C..+0x63
    IDirect3DTexture9Slice* m_pTexture;// +0x64 (0x100da8a2, 0x100da8a8)
};

DECOMP_OFFSET_ASSERT(DXUTPictureSlice, m_rcSrcTop, 0x04);
DECOMP_OFFSET_ASSERT(DXUTPictureSlice, m_rcSrcBottom, 0x0C);
DECOMP_OFFSET_ASSERT(DXUTPictureSlice, m_x, 0x14);
DECOMP_OFFSET_ASSERT(DXUTPictureSlice, m_y, 0x18);
DECOMP_OFFSET_ASSERT(DXUTPictureSlice, m_width, 0x1C);
DECOMP_OFFSET_ASSERT(DXUTPictureSlice, m_height, 0x20);
DECOMP_OFFSET_ASSERT(DXUTPictureSlice, m_bVisible, 0x38);
DECOMP_OFFSET_ASSERT(DXUTPictureSlice, m_bDisabled, 0x3B);
DECOMP_OFFSET_ASSERT(DXUTPictureSlice, m_pTexture, 0x64);

// Child overlay object owned by CDXUTPictureButton (+0x68).
// Field offsets verified from 0x100da930 and 0x100da9b0.
struct DXUTPictureOverlaySlice {
    u8 m_pad00[0x10]; // +0x00..+0x0F
    RECT m_rc;        // +0x10..+0x1F (0x100da997..0x100da9a9)
    bool m_bVisible;  // +0x20 (0x100da9c2)
    u8 m_pad21[3];    // +0x21..+0x23
};

DECOMP_OFFSET_ASSERT(DXUTPictureOverlaySlice, m_rc, 0x10);
DECOMP_OFFSET_ASSERT(DXUTPictureOverlaySlice, m_bVisible, 0x20);

// Reconstructed from CDXUTPictureButton ctor (0x100e5d90), SetEnabled (0x100da9d0),
// SetVisible (0x100da9b0), and UpdateRects (0x100da930).
// Vtable @ RVA 0x104dc4 (21 slots).
class CDXUTPictureButton : public CDXUTButton {
public:
    virtual void SetEnabled(bool bEnabled); // [14] 0x100da9d0
    virtual void SetVisible(bool bVisible); // [16] 0x100da9b0
    virtual void UpdateRects();             // [19] 0x100da930

    DXUTPictureSlice* m_pPicture;        // +0x64 (0x100e5dd0)
    DXUTPictureOverlaySlice* m_pOverlay; // +0x68 (0x100e580f, 0x100da98e)
};

DECOMP_OFFSET_ASSERT(CDXUTPictureButton, m_pPicture, 0x64);
DECOMP_OFFSET_ASSERT(CDXUTPictureButton, m_pOverlay, 0x68);
DECOMP_SIZE_ASSERT(CDXUTPictureButton, 0x6C);

// Reconstructed from CDXUT3StatePictureButton ctor (0x100e6300), Render (0x100d9da0),
// and UpdateState (0x100da890).
// Vtable @ RVA 0x104e1c (22 slots).
class CDXUT3StatePictureButton : public CDXUTPictureButton {
public:
    virtual void Render(float fElapsedTime); // [ 3] 0x100d9da0
    virtual void UpdateState();              // [21] 0x100da890
};

DECOMP_SIZE_ASSERT(CDXUT3StatePictureButton, 0x6C);

// Reconstructed from CDXUTScrollBar dtor (0x100c1870), MsgProc (0x100df490),
// UpdateThumbRect (0x100db3b0), UpdateRects (0x100db440), and SetPageSize (0x100dc9f0).
// Vtable @ RVA 0x1050ec (22 slots).
class CDXUTScrollBar : public CDXUTControl {
public:
    virtual bool MsgProc(UINT uMsg, WPARAM wParam, LPARAM lParam); // [ 4] 0x100df490
    virtual void UpdateRects();                                    // [19] 0x100db440
    virtual bool IsScrollbarVisible();                             // [20] 0x100c1780 (shared)
    virtual void SetPageSize(int nPageSize);                       // [21] 0x100dc9f0

    void UpdateThumbRect();                                        // 0x100db3b0
    void cap();                                                    // 0x100db370
    // 0x100dca40: item index arrives in EAX (LTCG custom convention), `this` in ECX.
    // Declared without arguments so the call site sets up no argument register.
    void ShowItem();

    bool m_bVisibleFlag;  // +0x50 (0x100c1780)
    bool m_bShowThumb;    // +0x51 (0x100db409, 0x100db428)
    bool m_bDrag;         // +0x52 (0x100df4a9)
    u8 m_pad53;           // +0x53
    RECT m_rcUpButton;    // +0x54..+0x63 (0x100db46d)
    RECT m_rcDownButton;  // +0x64..+0x73 (0x100db491)
    RECT m_rcTrack;       // +0x74..+0x83 (0x100db4a7)
    RECT m_rcThumb;       // +0x84..+0x93 (0x100db4b3)
    int m_nPosition;      // +0x94 (0x100db3fc, 0x100dc9f7)
    int m_nPageSize;      // +0x98 (0x100db3b8, 0x100dc9fd)
    int m_nStart;         // +0x9C
    int m_nEnd;           // +0xA0 (0x100db3b1, 0x100dca07)
};

DECOMP_OFFSET_ASSERT(CDXUTScrollBar, m_bShowThumb, 0x51);
DECOMP_OFFSET_ASSERT(CDXUTScrollBar, m_bDrag, 0x52);
DECOMP_OFFSET_ASSERT(CDXUTScrollBar, m_rcUpButton, 0x54);
DECOMP_OFFSET_ASSERT(CDXUTScrollBar, m_rcDownButton, 0x64);
DECOMP_OFFSET_ASSERT(CDXUTScrollBar, m_rcTrack, 0x74);
DECOMP_OFFSET_ASSERT(CDXUTScrollBar, m_rcThumb, 0x84);
DECOMP_OFFSET_ASSERT(CDXUTScrollBar, m_nPosition, 0x94);
DECOMP_OFFSET_ASSERT(CDXUTScrollBar, m_nPageSize, 0x98);
DECOMP_OFFSET_ASSERT(CDXUTScrollBar, m_nEnd, 0xA0);
DECOMP_SIZE_ASSERT(CDXUTScrollBar, 0xA4);
