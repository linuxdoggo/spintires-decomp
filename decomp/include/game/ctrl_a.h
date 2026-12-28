#pragma once

#include "game/dxut_widgets.h"

// Minimal reconstructed slices for the unowned CDXUT widget slots owned by
// decomp/src/game/ctrl_a.cpp. Only fields verified from the target
// disassembly are declared here.

// Shared layout of the scroll-area control whose methods live at
// 0x100db2c0 / 0x100db3b0 / 0x100db440 / 0x100dc9f0 and the unowned slots
// 0x100dc9a0 / 0x100df1b0 / 0x100e1920.
struct ScrollView : CDXUTControl {
    void SyncLayout();                   // 0x100db440
    void SyncChildren();                 // 0x100db2c0
    void RefreshElement(void* pElement);  // 0x100dc9f0
    void ApplyValue(float fValue);        // 0x100df1e0

    void Update();                  // 0x100dc9a0
    void SetElement(void* pElement); // 0x100df1b0
    void SetValue(float fValue);     // 0x100e1920

    u8 m_pad50[0x44];    // +0x50..+0x93
    int m_nValue;        // +0x94 (0x100dc9f7, 0x100e1926)
    void* m_pElement;    // +0x98 (0x100df1b6, 0x100dc9fd)
    u8 m_pad9c[0x24];     // +0x9c..+0xbf
    int m_nCachedValue;  // +0xc0 (0x100e192c)
};

DECOMP_OFFSET_ASSERT(ScrollView, m_nValue, 0x94);
DECOMP_OFFSET_ASSERT(ScrollView, m_pElement, 0x98);
DECOMP_OFFSET_ASSERT(ScrollView, m_nCachedValue, 0xc0);
DECOMP_SIZE_ASSERT(ScrollView, 0xc4);

// The progress-bar slice in game/dxut_widgets.h declares only its destructor;
// this sibling slice re-declares the inherited virtual Render so the unowned
// slot 0x100dc500 can be reconstructed with the same layout.
struct CDXUTProgressBarRender : CDXUTProgressBar {
    virtual void Render(float fElapsedTime); // [3] 0x100dc500
};
