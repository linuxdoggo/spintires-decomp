#include "game/ctrl_a.h"

// Unowned small CDXUT widget slots 0x100dc9a0 / 0x100df1b0 / 0x100e1920 /
// 0x100dc500. All four call helpers whose `this`/arguments were rewritten by
// whole-program /GL + /LTCG, so the exact retail instruction stream is not
// expressible in single-TU MSVC 9 C++ (wall class 5, LTCG-ABI). Each entry
// keeps the best-known source shape and its exact first differing
// instruction; see the notes above every function.

// Progress-bar render helper (0x100dbb50, `ret 0x18`): dialog pointer plus a
// 20-byte {RECT, float} payload on the stack, and the fill/back colours in
// EAX/EDI under LTCG.
struct ProgressRenderArgs {
    RECT rc;
    float fValue;
};

void FUN_100dbb50(CDXUTDialog* pDialog, ProgressRenderArgs args, DWORD colorFill, DWORD colorBack);

// FUNCTION: Game.dll 0x100dc9a0 ?Update@ScrollView@@QAEXXZ size=15
// BLOCKED (LTCG-ABI, 77.5%): FUN_100db2c0 takes `this` in EDI (its first read is
// `mov 0xbc(%edi), %eax` at 0x100db2c6), so the target never reloads ECX before
// the second call and ends `call; pop edi; ret`. Single-TU emits `push esi;
// mov esi, ecx`, a mandatory `mov ecx, esi` reload and tail-merges into
// `pop esi; jmp`. First differing instruction at +0x00: target `push edi`
// vs base `push esi`.
void ScrollView::Update() {
    SyncLayout();
    SyncChildren();
}

// FUNCTION: Game.dll 0x100df1b0 ?SetElement@ScrollView@@QAEXPAX@Z size=33
// BLOCKED (LTCG-ABI, 74.6%): EDI is a register-resident live-in. The callee
// FUN_100dc9f0 (0x100dc9f0) never writes EDI, yet the target does
// `mov ecx, edi; call FUN_100db2c0` at +0x15 because EDI already holds the
// receiver of FUN_100db2c0. Single-TU must save `this` in ESI before the
// branch. First differing instruction at +0x04: target
// `cmp dword ptr [ecx+0x98], eax` vs base `push esi`.
void ScrollView::SetElement(void* pElement) {
    if (m_pElement != pElement) {
        RefreshElement(pElement);
        SyncChildren();
    }
}

// FUNCTION: Game.dll 0x100e1920 ?SetValue@ScrollView@@QAEXM@Z size=50
// RELOC: 0x1b REL32 ?SyncChildren@ScrollView@@QAEXXZ
// RELOC: 0x29 REL32 ?ApplyValue@ScrollView@@QAEXM@Z
// BLOCKED (LTCG-ABI, 97.9%): same EDI-receiver helper. Target keeps `this` in
// EDI (`push edi; mov edi, ecx`) and calls FUN_100db2c0 with no ECX reload;
// single-TU keeps it in ESI and emits `mov ecx, esi`. First differing
// instruction at +0x03: target `push edi` vs base `push esi` (the only other
// difference is the `mov ecx, edi` / `mov ecx, esi` before the first call).
void ScrollView::SetValue(float fValue) {
    if (m_nValue != m_nCachedValue) {
        m_nCachedValue = m_nValue;
        SyncChildren();
    }
    ApplyValue(fValue);
}

// FUNCTION: Game.dll 0x100dc500 ?Render@CDXUTProgressBarRender@@UAEXM@Z size=70
// BLOCKED (LTCG-ABI, 31.9%): FUN_100dbb50 is __stdcall with `ret 0x18`
// (dialog + 20-byte {RECT,float}) while the two colours travel in EAX
// (`mov eax, [esi+0x58]`, m_dwColorFill) and EDI (`mov edi, [esi+0x54]`,
// m_dwColorBack); no standard convention puts arguments there. Single-TU
// pushes both colours (`add esp, 0x20` after the call) and spills the
// by-value aggregate temp before the pushes. `#pragma optimize("y", on)`
// keeps the frame pointer out, as the target has none.
#pragma optimize("y", on)
void CDXUTProgressBarRender::Render(float fElapsedTime) {
    if (!GetVisible()) {
        return;
    }
    ProgressRenderArgs args;
    args.rc = m_rcBoundingBox;
    args.fValue = m_fValue;
    FUN_100dbb50(m_pDialog, args, m_dwColorFill, m_dwColorBack);
}
#pragma optimize("y", off)
