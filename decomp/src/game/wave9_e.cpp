// Wave 9 unit E -- see include/game/wave9_e.h for verified layouts.
//
// ---------------------------------------------------------------------------
// LTCG custom-calling-convention call sites
// ---------------------------------------------------------------------------
// Game.dll was built with /GL + link.exe /LTCG (PROJECT.md section 5.5), which
// rewrote several internal helpers to take/return values in fixed registers.
// A single-TU /c build of MSVC 9 cannot reproduce those, so the three assigned
// functions can never reach 100% here:
//
// 0x1001e0e0  combine::DIALOG_LOAD_AREA::OnConfirm (1004 B, vtable slot 7)
//   Current: 58.6% (was 52.4%). The reconstruction now uses the real
//   return-by-value std::wstring callees and the ret-4 ABI of 0x1001dd40, so
//   the three temporary wstrings are constructed in place instead of being
//   default-constructed first.
//   Remaining blockers (all LTCG):
//   0x1001e0e0  push %ebp; mov %esp,%ebp; and $0xfffffff8,%esp
//     The target forces a frame pointer for an 8-byte aligned frame; single-TU
//     MSVC 9 with /Oy and no aligned local emits no frame pointer.
//   0x1001e20d  call 0x10089040
//     0x1001e209  lea  0x38(%esp),%esi
//     0x10089074  callee: mov %esi,%ecx        (ESI = hidden std::wstring result)
//   Standard MSVC 9 return-by-value passes the hidden wstring pointer on the
//   stack, not in ESI (the call site is 4 bytes wider).
//   Additional:
//   0x1001e269  call 0x1000fda0  (ESI = object; 0x1000fdc6 cmpl (%edx,%eax,4),%esi)
//     LTCG outlined the wstring deallocation here; the single-TU build calls
//     the imported MSVCP90 destructor instead.
//
// 0x1001e6f0  combine::DIALOG_LOAD_AREA::OnSelectionChanged (1185 B, slot 8)
//   0x1001e782  call 0x10013450   (0x1001e780 mov %ebp,%esi;
//                                 0x10013486 callee: mov 0x2c(%esi),%eax)
//   0x1001e7e2  call 0x10010e50   (0x1001e7d5 mov $0x100fb75c,%eax;
//                                 0x1001e7da lea 0x10(%esp),%esi;
//                                 0x10010e52 callee: mov %eax,(%esi))
//   0x1001e839  call 0x10089040   (0x1001e832 lea 0x94(%esp),%esi;
//                                 0x10089074 callee: mov %esi,%ecx)
//
// 0x100b8a80  combine::combineWheelListener::contactPointCallback (1892 B)
//   0x100b8bbf  call 0x100b8910   (XMM1 = float input; 0x100b8910 comiss ..,%xmm1;
//                                 EDI input; 0x100b8919 movb $-1,0x4(%edi))
//   0x100b8c1a  call 0x100b9510   (0x100b8c0d and $0x1f,%eax; EAX arg;
//                                 0x100b951a callee: cmpl $0x1,%eax; ECX=this)
//   0x100b8dfe  call 0x100923d0   (EDI input; 0x100923d7 mov %edi,%ecx)
//   0x100b8e0e  call 0x10092380   (EDI input; 0x1009238b mov %edi,%ecx)
//   0x100b8e1a  call 0x100b9e60   (EDX input; 0x100b9e79 mov 0xc(%edx),%eax)
//   0x100b8e5d  call 0x100b9fe0   (EDX + EAX object/vec inputs)
//   0x100b8ed1  call 0x10097350   (ECX + EAX output inputs)
//   0x100b8eef  call 0x100973c0   (EDX/ECX/ESI inputs)
//   0x100b905a  call 0x10097ca0   (EAX/ECX inputs; tail jmp 0x4c3770)
//   0x100b9174  call 0x100bdec0   (ECX/EDX/ESI inputs)
//   0x100b919a  call 0x100b96d0   (EDI input; 0x100b96d7 mov 0xc(%edi),%ebx)
//
// Everything below is the faithful reconstruction of 0x1001e0e0 that the
// framework allows; the remaining bytes are the custom-ABI call sites above.
// ---------------------------------------------------------------------------

#include "game/wave9_e.h"

using namespace combine;
using namespace wave9_e;

// ---------------------------------------------------------------------------
// Callees reached by 0x1001e0e0. Names/signatures follow the ABI actually used
// at the call site (see notes above for the ones that are custom).
// ---------------------------------------------------------------------------

extern "C" u8 dat_1013eb39; // Game.dll 0x1013eb39

// stdcall, `this` passed on the stack (callee-clean, ret 4).
extern "C" void __stdcall FUN_1001dd40(void* self);

// cdecl, returns the constructed std::wstring by value.
extern std::wstring __cdecl FUN_10060bf0(const char* name, const char* prefix);

// stdcall, 1 arg (ret 4), returns a wide format string.
extern "C" const wchar_t* __stdcall FUN_10060d90(const char* key);

// cdecl variadic, returns the formatted std::wstring by value. NOTE: the real
// function receives its result in ESI (custom LTCG ABI), which this declaration
// cannot express; the standard hidden return pointer is passed on the stack.
extern std::wstring __cdecl FUN_10089040(const wchar_t* fmt, ...);

// stdcall, hidden std::wstring result + source (ret 8): wide-string construct.
extern std::wstring __stdcall FUN_10010ea0(const wchar_t* src);

// stdcall factories (verified ret 0x1c / 0x14 / 0x20).
extern "C" void* __stdcall FUN_100e54f0(void* dlg, int a, void* str, int b, int c, int d, int e);
extern "C" void* __stdcall FUN_100e2b00(void* dlg, int a, int b, int c, int d);
extern "C" void* __stdcall FUN_100e5c40(void* dlg, int a, void* str, int b, int c, int d, int e, int f);

namespace helpers {

struct ElemColor {
    u8 m_pad00[0x44];
};

// __fastcall, 4 args: ECX, EDX, then two stack args (Game.dll 0x100dab80).
void __fastcall elemColorInit(u32 a, u32 b, ElemColor* out, u32 c);

} // namespace helpers

using helpers::elemColorInit;
using helpers::ElemColor;

namespace {

// Thin thiscall wrapper so the call site stays `mov ecx,<this>; call`.
struct CargoSource {
    int refresh(int a, int b, int* out);
};

} // namespace

// ---------------------------------------------------------------------------
// 0x1001e0e0  combine::DIALOG_LOAD_AREA::OnConfirm
// ---------------------------------------------------------------------------
// FUNCTION: Game.dll 0x1001e0e0 ?OnConfirm@DIALOG_LOAD_AREA@combine@@UAEXXZ size=1004
void DIALOG_LOAD_AREA::OnConfirm() {
    FUN_1001dd40(this);

    TruckView* truck = m_truck;
    int sel = 0;
    if (truck != 0) {
        void* v = truck->m_unk0c;
        if (v == 0 || ((*(int*)((char*)v + 0x4c) - *(int*)((char*)v + 0x48)) & 0xfffffffc) == 0) {
            sel = truck->m_field454;
        } else if (truck->m_field458 != 0) {
            sel = (int)truck->m_field458;
        }
    }

    int out = 0;
    if (truck != 0) {
        int r = ((CargoSource*)truck)->refresh(0, 0, &out);
        void* v = m_truck->m_unk0c;
        dat_1013eb39 = (v == 0 || ((*(int*)((char*)v + 0x4c) - *(int*)((char*)v + 0x48)) & 0xfffffffc) == 0);
        if (r != 0) {
            OnClose();
            m_text48.clear();

            TruckView* tv = (TruckView*)out;
            {
                std::wstring text = FUN_10089040(
                    FUN_10060d90("game_receiving_load_load"), r,
                    FUN_10060bf0(tv->m_name.c_str(), "assets_").c_str());
                std::wstring caption = FUN_10010ea0(text.c_str());

                void* ctrl = FUN_100e54f0(m_pDialog, 0, &caption, 0x58, 5, 0xa7, 0x32);

                int* vec = *(int**)((int)ctrl + 0x20);
                int* elem = (int*)*vec;
                elem[1] = 0;
                elem[2] = 0x10;
                elemColorInit(0, 0xffffffffu, (ElemColor*)(elem + 0x11), 0xffa0a0a0u);

                void* desc = GetCargoDescRaw((void*)tv->m_levelId);
                void* ctrl2 = FUN_100e2b00(m_pDialog, 0xf, *(int*)((int)desc + 8), 0,
                                           ((DialogView*)m_pDialog)->m_field48);
                *(int*)((int)ctrl2 + 0x1c) = 0x30;
                *(int*)((int)ctrl2 + 0x20) = 0x30;
                *((char*)ctrl2 + 0x3a) = 1;
            }

            if (sel == 0) {
                m_unk44 = 0;
                ((DialogView*)m_pDialog)->m_field40 = 0xff;
                ((DialogView*)m_pDialog)->m_field44 = 0x32 + ((DialogView*)m_pDialog)->m_field48;
                return;
            }

            {
                void* v2 = *(void**)(sel + 8);
                std::wstring name =
                    FUN_10060bf0(((std::string*)((char*)v2 + 0x2e0))->c_str(), "assets_");
                std::wstring caption = FUN_10010ea0(name.c_str());
                m_unk44 = FUN_100e5c40(m_pDialog, 0xe, &caption, 4, 0x32, 0xf7, 0x18, 0);
            }
            ((DialogView*)m_pDialog)->m_field40 = 0xff;
            ((DialogView*)m_pDialog)->m_field44 =
                *(int*)((int)m_unk44 + 0x14) + 0x34 + ((DialogView*)m_pDialog)->m_field48;
            return;
        }
    }

    updateBase();

    if (sel == 0) {
        m_unk44 = 0;
    } else {
        void* v = *(void**)(sel + 8);
        {
            std::wstring name =
                FUN_10060bf0(((std::string*)((char*)v + 0x2e0))->c_str(), "assets_");
            std::wstring caption = FUN_10010ea0(name.c_str());
            m_unk44 = FUN_100e5c40(m_pDialog, 0xe, &caption, 4, 0,
                                   ((DialogView*)m_pDialog)->m_field40 - 8, 0x18, 0);
        }
    }

    ControlList* list = (ControlList*)m_btnB;
    if (list != 0 && list->m_count != 0) {
        u32 i = 0;
        do {
            int* item = (int*)list->m_items[i];
            i++;
            item[2] = 0x11;
        } while (i < list->m_count);
    }

    layout();
}

// ---------------------------------------------------------------------------
// 0x1001e6f0  combine::DIALOG_LOAD_AREA::OnSelectionChanged
// 0x100b8a80  combine::combineWheelListener::contactPointCallback
//
// Not emitted: both are LTCG custom-register blocked at the call sites listed
// at the top of this file. See game/wheel_listener.h for the listener layout.
// ---------------------------------------------------------------------------
