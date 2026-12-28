#include "game/ctrl_d.h"

#include <math.h>

// ---------------------------------------------------------------------------
// Wave 49 controller-slot sweep -- 12 unowned DIALOG_* vtable bodies
//
// All twelve targets share the LTCG backend frame shape documented in
// docs/walls.md §6: `push ebp; mov ebp, esp; and esp, -8` (0x100105f0:
// `and esp, -0x40`), a large `sub esp, N` frame and a FS:[0] exception
// registration for the std::wstring / std::string temporaries.  That aligned
// frame is not reachable from a plain single-TU MSVC 9 build of the same
// source (verified empirically on 0x1002eb00 below); where a callee also
// takes inputs in EAX/EDI/ESI the function is additionally class 5
// (LTCG-ABI) and cannot be expressed with a standard C++ declaration at all.
//
//   VA          size  class / vtable slot (RTTI vtable RVA)
//   0x1001f570   683  DIALOG_LOCKED_GARAGE slot 9  UpdateStatus   (0xfb8c8)
//   0x1002eb00   677  DIALOG_RECEIVING_STATION slot 3  OnTick      (0xfc44c)
//                     (also in DIALOG_LOCKED_GARAGE 0xfb8c8 and
//                      DIALOG_OBJECTIVE 0xfbb60 -- not overridden)
//   0x100276a0   815  DIALOG_OBJECTIVE slot 9  UpdateStatus       (0xfbb60)
//   0x100105f0   850  DIALOG_ACHIEVEMENT_ENTRY slot 3            (0xfacfc)
//   0x100130a0   856  DIALOG_KIOSK slot 7  OnReceive              (0xfb660)
//   0x100179c0   909  DIALOG_CONTROLS slot 2  OnDialogEvent       (0xfb2f4)
//   0x1001e6f0  1185  DIALOG_LOAD_AREA slot 8  OnSelectionChanged (0xfb7d0)
//   0x100328d0  1182  DIALOG_SETTINGS slot 1  MsgProc             (0xfc968)
//   0x10021b10  1207  DIALOG_MAIN_MENU slot 6                    (0xfb9a0)
//   0x10017de0  1585  DIALOG_CONTROLS slot 3                     (0xfb2f4)
//   0x10016df0  1900  DIALOG_CONTROLS slot 1  MsgProc             (0xfb2f4)
//   0x1002d450  2216  DIALOG_PLAY slot 2  OnDialogEvent           (0xfc354)
//
// Verified custom-ABI call sites (callee reads a register before writing it):
//   0x100328d0  0x10032913 `mov esi,[ebx+4]` / `mov eax,esi` /
//               0x10032915 `call 0x100dbff0`  -- callee reads EAX
//               (0x100dbff8 `mov 0x98(%eax),%esi`) and EDI (0x100dc012
//               `cmp %edi,0x2c(%eax)`); frame `ret 4`, aligned frame.
//   0x100179c0  0x10017b81 `mov eax,[ebx+4]` / `push 0` /
//               0x10017b86 `call 0x100dbff0`  -- same callee/inputs.
//   0x1002d450  0x1002d578 `mov eax,[ebx+4]` / `push 2` /
//               0x1002d57d `call 0x100dbff0`  -- same callee (10 sites).
//   0x10017de0  0x10018070 `mov eax,edi` / `mov ecx,esi` /
//               0x10018074 `call 0x10018440`  -- callee reads ECX and EAX
//               (0x10018440 `mov 0x10(%ecx),%edx` ... `cmp %edx,%eax`).
//   0x10016df0  0x10017124 `mov eax,[esp+0x14]` / `lea ecx,[ebx+0x2c]` /
//               0x1001712b `call 0x10018440`  -- same callee.
//               0x10017540 `call 0x100e0c00`  with EAX = [ebx+4]; callee
//               reads EAX at 0x100e0c0c (`mov %eax,%edi`).
//   0x100130a0  0x100130e3 `mov 0xccefa8,%eax` / `mov $0xccefa4,%edi` /
//               0x100130ee `call 0x100119f0`  -- callee reads EAX
//               (0x100119f1 `mov %eax,%esi`), EDI is an input as well.
//   0x100105f0  0x100106bf `call 0x100dc550` with EAX set by the caller
//               (`mov 0x44(%esp),%eax`); callee reads EAX at 0x100dc55a
//               (`mov %eax,%esi`).  Also `mov $0x4068e0,%ecx/%edx/%eax;
//               call *reg` calls into the host exe with a single register
//               argument.  Ends `ret 4`.
//   0x1001e6f0  documented blocked in game/wave9_e.cpp (hidden std::wstring
//               ESI return, XMM/EDI custom inputs); aligned frame + FS:[0].
//   0x1001f570  no custom-register callee found: calls 0x1008fe00 (ECX=this),
//               0x10060bf0, 0x10060d90, 0x10089040, 0x10010ea0, 0x10010f60,
//               0x1000fda0, MSVCP90 basic_string ctor/assign/dtor and virtual
//               slot +0x38.  Wall is the LTCG aligned frame + EH state
//               numbering only.
//   0x100276a0  same helper family (0x10060bf0/0x10060d90/0x10089040,
//               MSVCP90 wstring, 0x10010ea0/0x10010f60/0x1000fda0) and the
//               same aligned frame + FS:[0] EH wall.
//   0x10021b10  aligned frame + FS:[0] EH + `mov %fs:0x2c,%edx` TLS accessor
//               (0x10021d87) and a large std::vector<std::string> walk;
//               not attempted before, no standard-ABI entry shape.
//
// Policy re-check (PROJECT.md §5.9): none of these is a caller-clean `ret`
// free function with a parameter-order hypothesis -- they are `__thiscall`
// vtable members ending in `ret`, `ret 4`, `ret 0xc` or `ret 0x10` -- so the
// /GL + /LTCG probe policy does not apply to them.
// ---------------------------------------------------------------------------

// ---- referenced data (Game.dll) -------------------------------------------
extern "C" const float dat_1012629c;   // 6.2831855f  (2*pi)
extern "C" const float dat_10105f64;   // 0.25f
extern "C" const double dat_10105fc0;  // 2.2
extern "C" const float dat_100fcb74;   // 1.0f
extern "C" const float dat_100fb758;   // 0.5f
extern "C" const float dat_100fce00;   // 4.0f
extern "C" const combine::Vec4 dat_101261d4; // {1,1,1,1}
extern "C" const u8 dat_1009d260[];    // cargo-view descriptor

// ---- referenced helpers (Game.dll) ----------------------------------------
extern "C" double __cdecl FUN_100e6e90();                                   // 0x100e6e90
extern "C" void __cdecl FUN_1009d710(combine::TruckEx*, const void*, void*); // 0x1009d710

namespace {

typedef combine::GameplayWorldHolder* (__cdecl *GetWorldHolderFn)();
typedef void (__cdecl *InitCargoFn)(void*, void*);

const unsigned long kGetWorldHolderAddr = 0x004136D0;
const unsigned long kInitCargoAddr = 0x00A6F320;

} // namespace

namespace combine {

static inline float lerp(float a, float b, float t) { return a + (b - a) * t; }

// FUNCTION: Game.dll 0x1002eb00 ?OnTick@DIALOG_RECEIVING_STATION@combine@@UAEXM@Z size=677
// Near-match (67.3%, 675/677 B), NOT a claim of MATCH.
// First differing instruction: the prologue.
//   target 0x1002eb00: 55 8b ec 83 e4 f8 83 ec 28  (push ebp; mov ebp,esp;
//                      and esp,-8; sub esp,0x28; push ebx/ebp/esi/edi)
//   base:              83 ec 28 ...                 (sub esp,0x28; push edi)
// The `and esp,-8` frame is the LTCG backend artifact of docs/walls.md §6;
// an align(8) local can force the `and` but then the local area grows to
// 0x2c and the pushed-register set stays smaller.  The FP block is also
// LTCG-scheduled (target keeps the three pow results in two stack slots and
// one xmm register and folds `*4.0f` into the lerp; single-TU sinks `*4.0f`
// immediately after each pow).  No callee here has a custom ABI:
//   0x100e6e90 (get time), __libm_sse2_cos / __libm_sse2_pow (CRT),
//   0x4136d0 (GetWorldHolder, host exe), 0xa6f320 (host exe),
//   virtual slot +0x20 (CanReceive), 0x1009d710 (cargo view update).
void DIALOG_RECEIVING_STATION::OnTick(float) {
    float t = (float)FUN_100e6e90();
    float f = (cosf(t * dat_1012629c * dat_10105f64) + dat_100fcb74) * dat_100fb758;

    float p0 = (float)pow((double)dat_101261d4.x, dat_10105fc0);
    float p1 = (float)pow((double)dat_101261d4.y, dat_10105fc0);
    float p2 = (float)pow((double)dat_101261d4.z, dat_10105fc0);

    Vec4 hi;
    hi.x = p0 * dat_100fce00;
    hi.y = p1 * dat_100fce00;
    hi.z = p2 * dat_100fce00;
    hi.w = dat_101261d4.w * dat_100fce00;

    Vec4 color;
    color.x = lerp(hi.x, dat_101261d4.x, f);
    color.y = lerp(hi.y, dat_101261d4.y, f);
    color.z = lerp(hi.z, dat_101261d4.z, f);
    color.w = lerp(hi.w, dat_101261d4.w, f);

    GameplayWorldHolder* holder = reinterpret_cast<GetWorldHolderFn>(kGetWorldHolderAddr)();
    TruckEx* truck = reinterpret_cast<TruckEx*>(holder->m_world->m_activeTruck);
    if (truck != 0) {
        u32 count = truck->m_train.size();
        for (u32 i = 0; i < count; ++i) {
            GameplayTruck* item = truck->m_train[i];
            if (CanReceive(item)) {
                TruckEx* te = reinterpret_cast<TruckEx*>(item);
                if (te->m_cargo.size() == 0) {
                    reinterpret_cast<InitCargoFn>(kInitCargoAddr)(te->m_cargoMgr, &te->m_cargo);
                }
                FUN_1009d710(te, dat_1009d260, &color);
            }
        }
        truck = truck->m_trailer;
        if (truck != 0) {
            count = truck->m_train.size();
            for (u32 i = 0; i < count; ++i) {
                GameplayTruck* item = truck->m_train[i];
                if (CanReceive(item)) {
                    TruckEx* te = reinterpret_cast<TruckEx*>(item);
                    if (te->m_cargo.size() == 0) {
                        reinterpret_cast<InitCargoFn>(kInitCargoAddr)(te->m_cargoMgr, &te->m_cargo);
                    }
                    FUN_1009d710(te, dat_1009d260, &color);
                }
            }
        }
    }
}

} // namespace combine
