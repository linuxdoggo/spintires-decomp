#pragma once

#include "game/dxut_control.h"

// ---------------------------------------------------------------------------
// Shared layout slices for the DXUT controller/UI bodies in this unit.
// Every field below is verified against the disassembly noted next to it.
// ---------------------------------------------------------------------------

// CDXUTDialog geometry used by the control rendering bodies.
// m_x/m_y verified from the same offsets in MediumDialog (gameplay_medium.h).
struct CtrlDialogLayout {
    u8 m_pad00[0x2A];              // +0x00..+0x29
    bool m_bCaption;               // +0x2A (0x100db78f)
    u8 m_pad2B[0x38 - 0x2B];        // +0x2B..+0x37
    int m_x;                       // +0x38 (0x100db783)
    int m_y;                       // +0x3C (0x100db789)
    u8 m_pad40[0x48 - 0x40];        // +0x40..+0x47
    int m_nCaptionHeight;          // +0x48 (0x100db797)
    u8 m_pad4C[0x6C - 0x4C];        // +0x4C..+0x6B
    void* m_pManager;              // +0x6C (0x100db7f5)
};

DECOMP_OFFSET_ASSERT(CtrlDialogLayout, m_bCaption, 0x2A);
DECOMP_OFFSET_ASSERT(CtrlDialogLayout, m_x, 0x38);
DECOMP_OFFSET_ASSERT(CtrlDialogLayout, m_y, 0x3C);
DECOMP_OFFSET_ASSERT(CtrlDialogLayout, m_nCaptionHeight, 0x48);
DECOMP_OFFSET_ASSERT(CtrlDialogLayout, m_pManager, 0x6C);

// CDXUTDialogResourceManager slice: the D3D device pointer lives at +0x20.
struct CtrlDialogManager {
    u8 m_pad00[0x20];              // +0x00..+0x1F
    void* m_pDevice;               // +0x20 (0x100db7f8)
};

DECOMP_OFFSET_ASSERT(CtrlDialogManager, m_pDevice, 0x20);

// D3D9 device vtable slice.  The original code calls these interface methods
// with the interface pointer as an explicit first argument (callee-clean),
// i.e. the C-style COM shape, so they are modelled as __stdcall free pointers.
struct CtrlDeviceVtbl {
    void* m_pad000[0x100 / 4];
    void(__stdcall* m_GetTexture)(void* self, DWORD stage, void** ppTexture);            // +0x100
    void(__stdcall* m_SetTexture)(void* self, DWORD stage, void* pTexture);              // +0x104
    void* m_pad108[(0x14C - 0x108) / 4];
    void(__stdcall* m_DrawPrimitiveUP)(void* self, DWORD type, UINT count,
                                      const void* pVertexData, UINT stride);             // +0x14C
    void* m_pad150[(0x164 - 0x150) / 4];
    void(__stdcall* m_SetFVF)(void* self, DWORD fvf);                                    // +0x164
};

// Texture vtable slice: IUnknown::Release is slot 2.
struct CtrlTextureVtbl {
    void* m_pad0[2];
    void(__stdcall* m_Release)(void* self);                                              // +0x08
};

// XYZRHW | DIFFUSE vertex (FVF 0x44): 4 floats + diffuse.
struct CtrlVertex {
    float x;      // +0x00
    float y;      // +0x04
    float z;      // +0x08
    float w;      // +0x0C
    DWORD color;  // +0x10
};

DECOMP_SIZE_ASSERT(CtrlVertex, 0x14);

// CDXUTStatic slice: the two DWORD colours drawn by the shared slot-20 body.
class CDXUTStaticCtrl : public CDXUTControl {
public:
    void RenderBackground();

    DWORD m_dwColorFill;   // +0x50 (0x100db6fd)
    DWORD m_dwColorBorder; // +0x54 (0x100db84d)
};

DECOMP_OFFSET_ASSERT(CDXUTStaticCtrl, m_dwColorFill, 0x50);
DECOMP_OFFSET_ASSERT(CDXUTStaticCtrl, m_dwColorBorder, 0x54);
