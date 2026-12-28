#include "game/ctrl_e.h"

#pragma auto_inline(off)
// The complete-object destructors below are the target functions 0x1005a710 and
// 0x10086c20, which are not in this unit's VA set.  Only their presence is
// needed here: it makes the vtables (and therefore the scalar deleting
// destructors) belong to this TU.  `auto_inline(off)` keeps ??_G from inlining
// them, which is the shape the target has.
combine::GAME_LEVEL_CONTROL::~GAME_LEVEL_CONTROL() {
    destroyBody();
}

combine::VEHICLE_PREVIEW_TINY::~VEHICLE_PREVIEW_TINY() {
    destroyBody();
}
#pragma auto_inline(on)

// FUNCTION: Game.dll 0x1005a6f0 ??_GGAME_LEVEL_CONTROL@combine@@UAEPAXI@Z size=31
// RELOC: 0x05 REL32 ??1GAME_LEVEL_CONTROL@combine@@UAE@XZ
// RELOC: 0x12 REL32 _Game_Delete
// FUNCTION: Game.dll 0x10086c00 ??_GVEHICLE_PREVIEW_TINY@combine@@UAEPAXI@Z size=31
// RELOC: 0x05 REL32 ??1VEHICLE_PREVIEW_TINY@combine@@UAE@XZ
// RELOC: 0x12 REL32 _Game_Delete
void forceDestructors(combine::GAME_LEVEL_CONTROL* a, combine::VEHICLE_PREVIEW_TINY* b) {
    delete a;
    delete b;
}

// ---------------------------------------------------------------------------
// game/ctrl_e - eight unowned combine:: controller/UI vtable slots.
//
// Per-VA ledger (wall class in the docs/walls.md order,
// referent -> inline/call-set -> control flow -> register/schedule -> LTCG-ABI):
//
//   0x1000ff30   42B  DEFAULT_VEHICLE_CONTROL::`scalar deleting dtor'   BLOCKED (LTCG-ABI)
//   0x1005a6f0   31B  GAME_LEVEL_CONTROL::`scalar deleting dtor'        BLOCKED (LTCG-ABI) 91.7%
//   0x1005ab10  794B  GAME_LEVEL_CONTROL::Render                        BLOCKED (LTCG-ABI)
//   0x10073680 3133B  STAR_CONTROL::Render                              not reconstructed
//   0x10086060  940B  VEHICLE_PREVIEW_ANIMATED::Render                  BLOCKED (LTCG-ABI)
//   0x10086c00   31B  VEHICLE_PREVIEW_TINY::`scalar deleting dtor'      BLOCKED (LTCG-ABI) 91.7%
//   0x10086d90  989B  VEHICLE_PREVIEW_TINY::Render                      BLOCKED (LTCG-ABI)
//   0x100b8a80 1892B  combineWheelListener::contactPointCallback        BLOCKED (LTCG-ABI)
//
// All vtable/slot facts below come from analysis/Game.dll/rtti.json.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x1005a6f0 (31 B) combine::GAME_LEVEL_CONTROL::`scalar deleting destructor'
// and 0x10086c00 (31 B) combine::VEHICLE_PREVIEW_TINY::`scalar deleting
// destructor' - vtable 0xfd8dc slot 0 and 0xff9cc slot 0.
//
// BLOCKED, LTCG-ABI (docs/walls.md section 5).  Target vs base, first
// differing instruction at +0x03:
//
//   target: push esi ; call 0x1005a710
//   base:            call ??1GAME_LEVEL_CONTROL@combine@@UAE@XZ
//
// (both after `push esi; mov esi, ecx`; the base needs no `mov ecx, esi`
// because ECX still holds `this`).  The complete-object destructors
// 0x1005a710 (174 B, vtable store 0x100fd8dc, EH frame, `ret 4`) and
// 0x10086c20 (157 B, vtable store 0x100ff9cc, `ret 4`) were rewritten by
// /GL + /LTCG to take `this` as a stack argument (`mov 0x18(%esp), %edi` after
// the EH prologue).  No standard C++ declaration produces that call shape: a
// member destructor is always __thiscall and the deleting destructor is
// compiler generated.  Same wall and same score as the STAR_CONTROL deleting
// destructor (91.7%, dialogs_menu.cpp).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x1000ff30 (42 B) combine::DEFAULT_VEHICLE_CONTROL::`scalar deleting
// destructor' - vtable 0xfac8c slot 0.
//
// BLOCKED, LTCG-ABI.  The target inlines the complete destructor and calls
//   0x1000fda0 with its argument in ESI:
//     0x1000ff34  lea esi, [edi+0x58]
//     0x1000ff37  call 0x1000fda0
//   0x1000fda0 (208 B) removes the pointer from a global registry and reads
//   ESI before writing it (`cmp (%edx,%eax,4), %esi`); no standard convention
//   places an argument in ESI (__fastcall uses ECX/EDX).
// First differing instruction: target `lea esi,[edi+0x58]` + `call` (9 B) vs
// base `lea eax,[edi+0x58]; push eax; call` (10 B) for the same member.
// The rest of the body is standard: `mov ecx, edi; call 0x100e2920` (base
// subobject destructor, __thiscall) and the delete-flag tail.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x1005ab10 (794 B) combine::GAME_LEVEL_CONTROL::Render(float)
//   - vtable 0xfd8dc slot 3; `ret 4`, float argument at [ebp+8].
//
// BLOCKED, LTCG-ABI.  The frame is an LTCG artifact (`and esp,-0x10; sub
// esp,0x104`, docs/walls.md section 6).  Every direct callee is a
// custom-register entry:
//   0x1005ab9f  call 0x100dbe00   EAX=&rect, ECX=color, EDI=this+0x18
//                                (callee: `mov 0x4(%eax),%edx`, `mov 0x3c(%edi),%eax`)
//   0x1005abeb  call 0x100dbe00   same shape
//   0x1005ac23  call 0x100dc550   EAX=&dest (sret in EAX; callee: `mov %eax,%esi`)
//   0x1005acb9  call 0x100dc550   same shape
//   0x1005ad08  call 0x100e0b40   EAX=this (callee: `mov %eax,%edi`)
//   0x1005ad3e  call 0x100daac0   ESI/EAX inputs (callee: `mov (%esi,%eax,4),%eax`)
//   0x1005ad65  call 0x100dd5c0   EAX=wstring (callee: `test %eax,%eax`)
//   0x1005ad8d  call 0x100daac0   same shape
//   0x1005ae1c  call 0x100dd200   ECX=&rect, EDX=object (callee: `mov %edx,%esi`)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x10086060 (940 B) combine::VEHICLE_PREVIEW_ANIMATED::Render(float)
//   - vtable 0xff954 slot 3.
//
// BLOCKED, LTCG-ABI.  Aligned EH frame (`and esp,-8`, fs:[0] chain, 0x1f8
// bytes of locals).  D3DX entry points are called with standard ABIs, but the
// internal callees are custom-register entries:
//   0x10086245  call 0x100920f0  EAX=&dest (lea 0xe8(%esp))
//   0x10086275  call 0x10092220  ESI=&dest (lea 0xf4(%esp)) + 3 float stack args
//   0x10086287  call 0x100921b0  ECX=&out (lea 0x30(%esp)), EAX=&in (lea 0x18(%esp))
//   0x10086291  call 0x10084370  ECX=&rect (lea 0x48(%esp)), pushed 0x1012cf48
//   0x100862b6  call 0x10086960  EAX=&rect (lea 0x48(%esp)), EDI=&pt (lea 0x10(%esp))
//   0x10086315  call 0x10085af0  ESI=&vertex (lea 0x60(%esp)), EDI=this
//   0x100863e4  call 0x10085870
//   0x100863f0  call 0x10091790
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x10086d90 (989 B) combine::VEHICLE_PREVIEW_TINY::Render(float)
//   - vtable 0xff9cc slot 3; `ret 4`.
//
// BLOCKED, LTCG-ABI.  Aligned frame (`and esp,-8; sub esp,0xf4`).  Custom
// callees:
//   0x10086dcd  call 0x100dc550   EAX=&dest (sret in EAX)
//   0x10086e3b  call 0x100dbe00   EAX=&rect, ECX=color, EDI=object
//   0x10086e5c  call 0x100e0b40   EAX=this (callee: `mov %eax,%edi`)
//   0x10087113  call 0x100daac0   ESI/EAX inputs
//   0x1008715f  call 0x100dd200   ECX=&rect, EDX=object
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x100b8a80 (1892 B) combine::combineWheelListener::contactPointCallback
//   - vtable 0x104c08 slot 0.
//
// BLOCKED, LTCG-ABI.  Eleven custom-register callees; verified examples:
//   0x100b8bbf  call 0x100b8910  XMM1 + EDI inputs (callee starts
//                               `comiss 0x10105e8c,%xmm1`, `movb $-1,0x4(%edi)`)
//   0x100b8c1a  call 0x100b9510  EAX input (callee: `cmp $0x1,%eax`)
//   0x100b8dfe  call 0x100923d0  EDI input
//   0x100b8e0e  call 0x10092380  EDI input
//   0x100b8e1a  call 0x100b9e60  EDX input
//   0x100b8e5d  call 0x100b9fe0  EDX + EAX inputs
//   0x100b8ed1  call 0x10097350  ECX + EAX inputs
//   0x100b8eef  call 0x100973c0  EDX/ECX/ESI inputs
//   0x100b905a  call 0x10097ca0  EAX/ECX inputs
//   0x100b9174  call 0x100bdec0  ECX/EDX/ESI inputs
//   0x100b919a  call 0x100b96d0  EDI input
// (Also listed in game/wave9_e.cpp, which owns the neighbouring
// DIALOG_LOAD_AREA slot.)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x10073680 (3133 B) combine::STAR_CONTROL::Render(float)
//   - vtable 0xfe684 slot 3.
//
// NOT RECONSTRUCTED.  The blocker recorded in game/wave9_c.cpp ("no_sse2 unit:
// the target uses SSE2 scalar FP") does not apply here: this unit keeps the
// default /arch:SSE2 and the target indeed mixes SSE2 scalar compares
// (`comiss %xmm0,%xmm7`) with x87 float->int conversions (`fnstcw` / `fistpll`).
// Re-examination also shows no LTCG-ABI callee wall: the body has no direct
// calls at all, only virtual dispatch (`call *%edx` at 0x10074210, 0x10074224,
// 0x10074238, 0x10074248, 0x10074259, 0x1007427b, 0x1007428d, 0x100742a1,
// 0x100742b1).
//
// What remains is size: 3133 B with ~20 inlined colour-conversion sites of the
// form
//   x >= 1.0f ? 0xff : x <= 0.0f ? 0 : (int)(x * 255.0f + 0.5f)
//   -> comiss / mov $0xff / comiss / xor / fnstcw+fldcw+fistpll
// whose x87 stack depth (`fld %st(3)`, `fld %st(4)`, ...) is coupled across the
// whole body: the values loaded at entry (0x1012b9d4..e0 = four 1.0f, the white
// colour; 0x10105e64 = 255.0f; 0x100fb758 = 0.5f; 0x100fcb74 = 1.0f) stay live
// on the x87 stack for the entire function.  A full-body reconstruction is out
// of scope for this unit; nothing here is claimed to be blocked by the
// compiler.
// ---------------------------------------------------------------------------
