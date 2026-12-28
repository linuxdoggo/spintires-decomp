#include "game/ctrl_c.h"

// ===========================================================================
// game/ctrl_c - Wave 49 controller/UI dialog slots
// ---------------------------------------------------------------------------
// Targets surveyed (owner: this unit): 13 unowned DIALOG_* slot bodies,
// 0x10013db0 .. 0x10021390.  One MATCH (0x100c8184, 6 B).  The remaining
// twelve are documented below with their first differing instruction and the
// callee VA that makes them unexpressible in single-TU MSVC 9 (or, for
// 0x10013db0, the exact schedule residue).
// ===========================================================================

// ---------------------------------------------------------------------------
// 0x100c8184 (6 B) - purecall slot, DIALOG_CHOOSE_LEVEL vtable.
//
// The retail linker emitted an incremental-link thunk for the pure-virtual
// slot: `jmp dword ptr [__imp__purecall]`.  The source-level equivalent is a
// tail call through the imported purecall pointer.
//
// `extern "C"` prepends one underscore, so the identifier `_imp__purecall`
// yields the COFF symbol `__imp__purecall` that the MSVCR90 import library
// defines.
// ---------------------------------------------------------------------------

extern "C" int (*_imp__purecall)();

// FUNCTION: Game.dll 0x100c8184 _PureCallThunk size=6
extern "C" void PureCallThunk() {
    _imp__purecall();
}

// ---------------------------------------------------------------------------
// 0x10013db0 (52 B) - singleton dialog opener, __stdcall with one stack arg.
//
// Retail shape (tools/decomp_inspect.py --module Game.dll --func 0x10013db0):
//     call 0x10013e10                  ; &singleton slot
//     cmp  dword ptr [eax], 0
//     je   done
//     mov  eax, [eax]                  ; retail reloads (no CSE)
//     test eax, eax
//     je   null_path
//     mov  ecx, [esp+4]                ; owner is also the callee `this`
//     push 0
//     add  eax, -0x28                  ; sub-object -> complete object
//     push ecx
//     push eax
//     call 0x1002b5a0                  ; __thiscall, 3 stack args, callee-clean
//     ret  4
//   null_path:
//     mov  ecx, [esp+4]
//     xor  eax, eax
//     push eax
//     push ecx
//     push eax
//     call 0x1002b5a0
//   done:
//     ret  4
//
// BLOCKED (register/schedule, class 4): the callee model is exact (ECX = owner,
// three callee-clean stack args - the caller has no `add esp`), both call arms
// exist, and the two loads of the singleton slot reproduce with the documented
// non-CSE view idiom.  Residue: single-TU MSVC 9 hoists the block-common
// `mov ecx,[esp+4]; push 0; push ecx` above `test eax,eax`, while retail keeps
// it inside each arm.  First differing instruction at +0x0c: target
// `test %eax,%eax` (0x10013dbc) vs base `mov 0x4(%esp),%ecx`.
// Kept unannotated (no MATCH claim); see wave39_leaves.cpp for the same wall.
// ---------------------------------------------------------------------------

// Two aliases of the same slot keep the retail reload pair
// (`cmp [eax],0` then `mov eax,[eax]`); a single expression is CSE'd.
void __stdcall DialogOpen_10013db0(DialogOwner* owner) {
    void** slot = GetSlot_10013e10();
    void** const* slotView = &slot;
    if (**slotView == 0) {
        return;
    }
    void** const* slotView2 = &slot;
    void* obj = **slotView2;
    if (obj != 0) {
        owner->Send(reinterpret_cast<char*>(obj) - 0x28, owner, 0);
    } else {
        owner->Send(0, owner, 0);
    }
}

// ===========================================================================
// Documented walls - no MATCH claim, no reconstruction kept.
//
// LTCG custom-register callees (argument in EAX/EDX or `this` in EAX, never
// expressible with __cdecl/__stdcall/__thiscall/__fastcall in single-TU):
//
//   0x10013e60 (45 B) DIALOG_CHOOSE_PROVING_GROUND slot.
//     First differing instruction 0x10013e73 `mov 0x4(%esp),%eax` feeding
//     `call 0x10021310` (119 B) with ECX = this-0x2c; the callee reads its
//     argument from EAX.
//   0x100218c0 (53 B) DIALOG_MAIN_MENU::OnResetDevice.
//     Entry `mov -0x24(%ecx),%eax` (0x100218c0) then `call 0x100dbff0` (60 B)
//     with this in EAX and EDI/ESI live-ins (`mov $0x8,%edi`, `mov 0xccc620,%esi`
//     before the call).  First differing instruction: the EAX-this setup.
//   0x10024ab0 (329 B) DIALOG_MOD_PICKER::OnDialogEvent.
//     0x10024bd0 `call 0x10024c70` (159 B) with ECX = this and the std::string
//     address in EAX (`lea 0x10(%esp),%eax` at 0x10024bc2).  Confirmed in the
//     callee prologue: `mov 0x8(%ebp),%ebx` (stack arg) and `mov %eax,%edi`
//     (EAX arg).  All other calls are standard.
//   0x1002d250 (499 B) DIALOG_PLAY::MsgProc.
//     0x1002d284 `call 0x100dbff0` (60 B) with this in EAX.
//   0x10032d70 (782 B) DIALOG_SETTINGS::OnDialogEvent.
//     0x10032e25 / 0x10032e5b `call 0x100dbff0` (60 B) with `mov %esi,%eax`
//     (this in EAX).
//   0x10021390 (939 B) DIALOG_MAIN_MENU::OnDialogEvent.
//     Switch table `jmp *0x1002173c(,%eax,4)`; 0x10021510 `call 0x100dbff0`
//     (60 B) with this in EAX; also `mov $0x42f840,%eax; call *%eax`.
//
// Absolute-address calls with the address loaded into the this/arg register
// (cross-module targets 0x4136d0 / 0xaf7cb0 / 0x42f840 - the callee reads the
// register, not a this pointer):
//
//   0x100273b0 (475 B) DIALOG_OBJECTIVE slot.
//     0x100274c5 `mov $0x4136d0,%ecx; call *%ecx`; 0x10027572
//     `mov $0xaf7cb0,%ecx; call *%ecx`.
//   0x1001ad30 (521 B) DIALOG_GAME_MENU slot.
//     Switch table `jmp *0x1001af3c(,%esi,4)`; 0x1001addf
//     `mov $0x4136d0,%ecx; call *%ecx`; 0x1001ae1c `mov $0x42f840,%edx; call *%edx`.
//   0x10018a10 (549 B) DIALOG_FUEL_STATION slot.
//     0x10018bb6 `mov $0x4136d0,%eax; call *%eax`; 0x10018c0c / 0x10018c1a
//     `mov $0xaf7cb0,%ecx/%edx; call *%ecx/%edx`.
//
// FP convention wall:
//
//   0x10018880 (396 B) DIALOG_FUEL_STATION update.
//     Mixed x87/SSE2: `call 0x100e6e90` (75 B) returns float10, then three
//     `call 0x100eaca4` (__libm_sse2_pow, xmm argument registers) at
//     0x10018912 / 0x10018931 / 0x10018950 interleaved with `fmulp`/`fstps`.
//     First differing instruction: the float10 return handoff into xmm0.
//
// Still open (no LTCG call site in the call survey; not reconstructed):
//
//   0x1001c4c0 (449 B) DIALOG_KIOSK slot.  Call set is standard (MSVCP90
//     wstring ctor/dtor/assign, 0x10010ea0, 0x10010f60, 0x1000fda0,
//     0x1001bd30, 0x1001bcc0, 0x10060bf0, 0x10060d90, 0x10089040, 0x10013450,
//     two vtable dispatches) but the body is a 449 B /GS- FS:[0] EH function
//     with five wstring temporaries and an `and esp,-8` aligned frame; it is
//     the best remaining Game.dll controller candidate.
// ===========================================================================
