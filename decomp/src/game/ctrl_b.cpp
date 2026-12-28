#include "game/ctrl_b.h"

// ===========================================================================
// Wave 49 reassessment of the 13 unowned CDXUT widget vtable slots.
//
// Every one of these bodies was re-examined against the Wave 21-48 idiom
// catalog (shape-twin scan, non-CSE slot views, RELOC aliases, /GS-, align,
// /fp:precise).  None has a byte-identical twin among the 429 already-MATCHed
// Game.dll functions, so no family propagation applies.
//
// Twelve of the thirteen are LTCG-ABI walls: Game.dll was built with /GL +
// /LTCG, which rewrote internal calling conventions, and MSVC 9.0 in single-TU
// /c mode has no standard C++ ABI that can place an argument in EAX/ESI/EDI/EBX
// or omit the ECX receiver setup.  Each is recorded below with the first
// inexpressible instruction and the callee VA (callee convention in parens).
//
//   0x100de2c0 CDXUTEditBox::HandleMouse [6] 396B
//     0x100de308 `call 0x100da200`  (requestFocus: this in ESI, EAX live-in)
//   0x100e05a0 CDXUTButton::Render [3] 443B
//     0x100e0611 `call 0x100daac0`  (dxut_blend_color: ESI=pBlend, EAX=iState, ret 8)
//   0x100e35f0 CDXUTEditBox::HandleKeyboard [4] 537B
//     0x100e365e `mov edi,esi; call 0x100dc890`  (this in ESI)
//   0x100e3850 CDXUTEditBox::MsgProc [5] 548B
//     0x100e389b `push edi; xor eax,eax; call 0x100db080`  (this on stack + EAX in)
//   0x100dc5d0 CDXUTPictureButton::Render [3] 576B
//     0x100dc61d `call 0x100daac0`  (dxut_blend_color: ESI=pBlend, EAX=iState, ret 8)
//   0x100df1e0 CDXUTScrollBar::Render [3] 679B
//     0x100df37f `call 0x100daac0`  (dxut_blend_color: ESI=pBlend, EAX=iState, ret 8)
//   0x100df4c0 CDXUTScrollBar::HandleMouse [6] 686B
//     0x100df671 `mov eax,1; sub eax,[esi+0x98]; mov ecx,esi; call 0x100dca80`
//                                  (scroll delta in EAX, this in ECX, caller-clean ret)
//   0x100dff80 CDXUTComboBox::HandleMouse [6] 775B
//     0x100e00b5 `call 0x100da110`  (clearFocus: this in ESI)
//   0x100de460 CDXUTListBox::Render [3] 964B
//     0x100de499 `call 0x100daac0`  (dxut_blend_color: ESI=pBlend, EAX=iState, ret 8)
//   0x100dfaa0 CDXUTComboBox::Render [3] 1240B
//     0x100dfb61 `call 0x100daac0`  (dxut_blend_color: ESI=pBlend, EAX=iState, ret 8)
//   0x100de860 CDXUTListBox::HandleMouse [6] 1273B
//     0x100de897 `call 0x100da200`  (requestFocus: this in ESI, EAX live-in)
//   0x100ddc90 CDXUTEditBox::Render [3] 1572B
//     0x100ddcd4 `push ebx; call 0x100db080`  (this on stack + EAX in)
//
// The thirteenth, 0x100db6f0 (CDXUTStatic shared slot 20, 434B), has no direct
// calls at all, so it is not ABI-blocked; it is reconstructible source whose
// residue is pure register/schedule (x87 stack rotation):
//   target +0x03 `sub esp,0x6c; push esi; push edi; mov edi,ecx`
//   base   +0x03 `sub esp,0x70; push ebx; push esi; mov esi,ecx`
// The reconstruction below reproduces the target's exact value DAG:
//   v[0]=(x, y)  v[1]=(x+w+dx, y+dy)  v[2]=(x+w+dx, y+h+dy)
//   v[3]=((x+dy)+dx, y+h+dy)  v[4]=((x+dx)+dy, y+dy)
// where dx/dy are the dialog origin ([dialog+0x38]/[dialog+0x3c], plus
// m_nCaptionHeight on y when m_bCaption), and the control's rect is
// (m_x, m_y, m_width, m_height).  It draws a TRIANGLEFAN fill with
// m_dwColorFill and a LINESTRIP border with m_dwColorBorder (FVF 0x44,
// stride 0x14, texture 0 saved/restored around the draws).
// ===========================================================================

// ---- CDXUTStatic shared slot-20 body (background + border quad) ----

// FUNCTION: Game.dll 0x100db6f0 ?RenderBackground@CDXUTStaticCtrl@@QAEXXZ size=434
void CDXUTStaticCtrl::RenderBackground() {
    CtrlDialogLayout* pDialog = reinterpret_cast<CtrlDialogLayout*>(m_pDialog);

    int nOffsetX = pDialog->m_x;
    int nOffsetY = pDialog->m_y;
    if (pDialog->m_bCaption) {
        nOffsetY += pDialog->m_nCaptionHeight;
    }

    CtrlVertex v[5];
    DWORD color = m_dwColorFill;
    v[0].color = color;
    v[1].color = color;
    v[2].color = color;
    v[3].color = color;
    v[4].color = color;

    float x = (float)m_x;
    float y = (float)m_y;
    float w = (float)m_width;
    float h = (float)m_height;
    float dx = (float)nOffsetX;
    float dy = (float)nOffsetY;

    v[0].x = x;
    v[0].y = y;
    v[0].z = 0.5f;
    v[0].w = 1.0f;
    v[1].x = x + w;
    v[1].y = y;
    v[1].z = 0.5f;
    v[1].w = 1.0f;
    v[2].x = x + w;
    v[2].y = y + h;
    v[2].z = 0.5f;
    v[2].w = 1.0f;
    v[3].x = x;
    v[3].y = y + h;
    v[3].z = 0.5f;
    v[3].w = 1.0f;
    v[4].x = x;
    v[4].y = y;
    v[4].z = 0.5f;
    v[4].w = 1.0f;
    // Dialog origin offset.  The target applies it to the four corners (not to
    // v[0]) and its x updates are parenthesised ((x+dy)+dx) for v[3] but
    // ((x+dx)+dy) for v[4], which is reproduced by the statement order below.
    v[1].x += dx;
    v[1].y += dy;
    v[2].x += dx;
    v[2].y += dy;
    v[3].x += dy;
    v[3].x += dx;
    v[3].y += dy;
    v[4].x += dx;
    v[4].x += dy;
    v[4].y += dy;

    void* pDevice = reinterpret_cast<CtrlDialogManager*>(pDialog->m_pManager)->m_pDevice;
    CtrlDeviceVtbl* pVtbl = *reinterpret_cast<CtrlDeviceVtbl**>(pDevice);

    void* pTexture = 0;
    pVtbl->m_GetTexture(pDevice, 0, &pTexture);
    pVtbl->m_SetTexture(pDevice, 0, 0);
    pVtbl->m_SetFVF(pDevice, 0x44);
    if ((m_dwColorFill & 0xFF000000) != 0) {
        pVtbl->m_DrawPrimitiveUP(pDevice, 6, 2, v, sizeof(CtrlVertex));
    }
    if ((m_dwColorBorder & 0xFF000000) != 0) {
        color = m_dwColorBorder;
        v[0].color = color;
        v[1].color = color;
        v[2].color = color;
        v[3].color = color;
        v[4].color = color;
        pVtbl->m_DrawPrimitiveUP(pDevice, 3, 4, v, sizeof(CtrlVertex));
    }
    pVtbl->m_SetTexture(pDevice, 0, pTexture);
    if (pTexture != 0) {
        reinterpret_cast<CtrlTextureVtbl*>(*(void**)pTexture)->m_Release(pTexture);
    }
}
