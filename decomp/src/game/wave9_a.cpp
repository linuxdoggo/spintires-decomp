#include "game/wave9_a.h"

// ---------------------------------------------------------------------------
// Wave 9 notes: large DIALOG_CONTROLS / DIALOG_SETTINGS vtable methods
//
// All five remaining target methods are LTCG custom-ABI blocked. In each one
// the target passes `this` (or another argument) in EAX/ESI/EDI, which no
// standard C++ declaration can express (__fastcall only covers ECX/EDX):
//
//  - 0x10032d70 DIALOG_SETTINGS::OnDialogEvent (782B):
//      0x10032e23  mov eax, esi ; push 4 ; call 0x100dbff0 (ret 4)
//                  -> CDXUTDialog* in EAX, control id on the stack
//      0x1003302c  mov esi, [ebx+0x34] ; call 0x1005e1a0
//                  -> `this` in ESI (callee epilogue `add esp,8; ret`)
//  - 0x100328d0 DIALOG_SETTINGS::MsgProc (1182B):
//      0x10032913  mov eax, esi ; call 0x100dbff0 (ret 4)   -> dialog in EAX
//  - 0x100179c0 DIALOG_CONTROLS::OnDialogEvent (909B):
//      0x10017b81  mov eax, [ebx+4] ; push 0 ; call 0x100dbff0 (ret 4)
//      plus a 0x65-entry `jmpl *0x10017d50(,%edx,4)` switch table.
//  - 0x10017de0 DIALOG_CONTROLS vtable[3] (1585B):
//      0x10018070  mov eax, edi ; mov ecx, esi ; call 0x10018440
//      0x100181c6  mov esi, [edi+0x64] ; call 0x1005e1a0
//  - 0x10016df0 DIALOG_CONTROLS::MsgProc (1900B):
//      0x1001712b  mov eax, [esp+0x14] ; call 0x10018440
//      0x1001753c  mov eax, [ebx+4] ; call 0x100e0c00 (4 stack args)
//
// The two deleting destructors (0x10014f80, 0x10032710, 31B) are also LTCG
// artifacts: the complete-object destructor (e.g. ??1DIALOG_CONTROLS at
// 0x10014fa0) was rewritten to take `this` on the stack (ends `ret 4`), so the
// target emits `push esi; call ??1` where single-TU MSVC emits just
// `call ??1` (ECX already holds `this`). They are kept at 91.7% (one
// instruction) as the best achievable form.
//
// The 8-byte secondary-vtable this-adjustor thunks (0x10018870, 0x100337c0)
// are compiler-generated and match exactly.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// combine::DIALOG_CONTROLS (vtable RVA 0xfb2f4, second vtable 0xfb314)
// ---------------------------------------------------------------------------

combine::DIALOG_CONTROLS::DIALOG_CONTROLS() {
}

// FUNCTION: Game.dll 0x10014f80 ??_GDIALOG_CONTROLS@combine@@UAEPAXI@Z size=31
#pragma auto_inline(off)
combine::DIALOG_CONTROLS::~DIALOG_CONTROLS() {
}
#pragma auto_inline(on)

// FUNCTION: Game.dll 0x10018870 ??_EDIALOG_CONTROLS@combine@@WCI@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EDIALOG_CONTROLS@combine@@UAEPAXI@Z

// ---------------------------------------------------------------------------
// combine::DIALOG_SETTINGS (vtable RVA 0xfc968, second vtable 0xfc988)
// ---------------------------------------------------------------------------

combine::DIALOG_SETTINGS::DIALOG_SETTINGS() {
}

// FUNCTION: Game.dll 0x10032710 ??_GDIALOG_SETTINGS@combine@@UAEPAXI@Z size=31
#pragma auto_inline(off)
combine::DIALOG_SETTINGS::~DIALOG_SETTINGS() {
}
#pragma auto_inline(on)

// FUNCTION: Game.dll 0x100337c0 ??_EDIALOG_SETTINGS@combine@@WCI@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EDIALOG_SETTINGS@combine@@UAEPAXI@Z
