// Game.dll Wave 39: unclaimed clean-ABI leaves and vtable slots.
//
// The singleton accessor leaves return a pointer to one fixed slot in the
// read-only data area; the sizeof leaves are virtual size-query methods.

#include "decomp_macros.h"
#include <xmmintrin.h>

extern "C" {
void* g_slot_10007870;
void* g_slot_10007880;
void* g_slot_10007890;
void* g_slot_10012770;
void* g_slot_10013c40;
void* g_slot_10013e10;
void* g_slot_10013e90;
void* g_slot_10018550;
void* g_slot_1001b080;
void* g_slot_1001b090;
void* g_slot_1001b0a0;
void* g_slot_1001b0b0;
void* g_slot_10022410;
void* g_slot_10034ac0;
void* g_slot_10049cc0;
void* g_slot_100538c0;
void* g_slot_100538d0;
void* g_slot_100538e0;
void* g_slot_100538f0;
void* g_slot_10053900;
void* g_slot_10053910;
void* g_slot_10053920;
void* g_slot_10053930;
void* g_slot_10053940;
void* g_slot_10053950;
}

// FUNCTION: Game.dll 0x10007870 ?Get_10007870@@YAPAPAXXZ size=6
// RELOC: 0x01 DIR32 _g_slot_10007870
void** __cdecl Get_10007870() { return &g_slot_10007870; }

extern "C" {

// FUNCTION: Game.dll 0x10007880 _GetSlot_10007880 size=6
// RELOC: 0x01 DIR32 _g_slot_10007880
void** __cdecl GetSlot_10007880() { return &g_slot_10007880; }

}

// FUNCTION: Game.dll 0x10007890 ?Get_10007890@@YAPAPAXXZ size=6
// RELOC: 0x01 DIR32 _g_slot_10007890
void** __cdecl Get_10007890() { return &g_slot_10007890; }

// FUNCTION: Game.dll 0x10012770 ?Get_10012770@@YAPAPAXXZ size=6
// RELOC: 0x01 DIR32 _g_slot_10012770
void** __cdecl Get_10012770() { return &g_slot_10012770; }

extern "C" {
// FUNCTION: Game.dll 0x10013c40 _DialogChooseLevel_GetSingleton size=6
// RELOC: 0x01 DIR32 _g_slot_10013c40
void** __cdecl DialogChooseLevel_GetSingleton() { return &g_slot_10013c40; }

}

extern "C" {
// FUNCTION: Game.dll 0x10013e10 _GetSlot_10013e10 size=6
// RELOC: 0x01 DIR32 _g_slot_10013e10
__declspec(noinline) void** __cdecl GetSlot_10013e10() { return &g_slot_10013e10; }

}

extern "C" {
// FUNCTION: Game.dll 0x10013e90 _GetSlot_10013e90 size=6
// RELOC: 0x01 DIR32 _g_slot_10013e90
void** __cdecl GetSlot_10013e90() { return &g_slot_10013e90; }

}

extern "C" {
// FUNCTION: Game.dll 0x10018550 _GetSlot_10018550 size=6
// RELOC: 0x01 DIR32 _g_slot_10018550
void** __cdecl GetSlot_10018550() { return &g_slot_10018550; }

}

extern "C" {
// FUNCTION: Game.dll 0x1001b080 _GetSlot_1001b080 size=6
// RELOC: 0x01 DIR32 _g_slot_1001b080
void** __cdecl GetSlot_1001b080() { return &g_slot_1001b080; }

}

// FUNCTION: Game.dll 0x1001b090 ?Get_1001b090@@YAPAPAXXZ size=6
// RELOC: 0x01 DIR32 _g_slot_1001b090
void** __cdecl Get_1001b090() { return &g_slot_1001b090; }

extern "C" {
// FUNCTION: Game.dll 0x1001b0a0 _GetSlot_1001b0a0 size=6
// RELOC: 0x01 DIR32 _g_slot_1001b0a0
void** __cdecl GetSlot_1001b0a0() { return &g_slot_1001b0a0; }

}

// FUNCTION: Game.dll 0x1001b0b0 ?Get_1001b0b0@@YAPAPAXXZ size=6
// RELOC: 0x01 DIR32 _g_slot_1001b0b0
void** __cdecl Get_1001b0b0() { return &g_slot_1001b0b0; }

extern "C" {
// FUNCTION: Game.dll 0x10022410 _GetSlot_10022410 size=6
// RELOC: 0x01 DIR32 _g_slot_10022410
void** __cdecl GetSlot_10022410() { return &g_slot_10022410; }

}

extern "C" {
// FUNCTION: Game.dll 0x10034ac0 _DialogChooseVehicle_GetSingleton size=6
// RELOC: 0x01 DIR32 _g_slot_10034ac0
void** __cdecl DialogChooseVehicle_GetSingleton() { return &g_slot_10034ac0; }

}

// FUNCTION: Game.dll 0x10049cc0 ?Get_10049cc0@@YAPAPAXXZ size=6
// RELOC: 0x01 DIR32 _g_slot_10049cc0
void** __cdecl Get_10049cc0() { return &g_slot_10049cc0; }

// FUNCTION: Game.dll 0x100538c0 ?Get_100538c0@@YAPAPAXXZ size=6
// RELOC: 0x01 DIR32 _g_slot_100538c0
void** __cdecl Get_100538c0() { return &g_slot_100538c0; }

// FUNCTION: Game.dll 0x100538d0 ?Get_100538d0@@YAPAPAXXZ size=6
// RELOC: 0x01 DIR32 _g_slot_100538d0
void** __cdecl Get_100538d0() { return &g_slot_100538d0; }

extern "C" {
// FUNCTION: Game.dll 0x100538e0 _GetSlot_100538e0 size=6
// RELOC: 0x01 DIR32 _g_slot_100538e0
void** __cdecl GetSlot_100538e0() { return &g_slot_100538e0; }

}

// FUNCTION: Game.dll 0x100538f0 ?Get_100538f0@@YAPAPAXXZ size=6
// RELOC: 0x01 DIR32 _g_slot_100538f0
void** __cdecl Get_100538f0() { return &g_slot_100538f0; }

// FUNCTION: Game.dll 0x10053900 ?Get_10053900@@YAPAPAXXZ size=6
// RELOC: 0x01 DIR32 _g_slot_10053900
void** __cdecl Get_10053900() { return &g_slot_10053900; }

// FUNCTION: Game.dll 0x10053910 ?Get_10053910@@YAPAPAXXZ size=6
// RELOC: 0x01 DIR32 _g_slot_10053910
void** __cdecl Get_10053910() { return &g_slot_10053910; }

// FUNCTION: Game.dll 0x10053920 ?Get_10053920@@YAPAPAXXZ size=6
// RELOC: 0x01 DIR32 _g_slot_10053920
void** __cdecl Get_10053920() { return &g_slot_10053920; }

// FUNCTION: Game.dll 0x10053930 ?Get_10053930@@YAPAPAXXZ size=6
// RELOC: 0x01 DIR32 _g_slot_10053930
void** __cdecl Get_10053930() { return &g_slot_10053930; }

// FUNCTION: Game.dll 0x10053940 ?Get_10053940@@YAPAPAXXZ size=6
// RELOC: 0x01 DIR32 _g_slot_10053940
void** __cdecl Get_10053940() { return &g_slot_10053940; }

// FUNCTION: Game.dll 0x10053950 ?Get_10053950@@YAPAPAXXZ size=6
// RELOC: 0x01 DIR32 _g_slot_10053950
void** __cdecl Get_10053950() { return &g_slot_10053950; }

// ---------------------------------------------------------------------------
// Virtual sizeof / fixed-size query methods (6 B each).
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x100221d0 ?SizeOf_100221d0@@YAHXZ size=6
int __cdecl SizeOf_100221d0() { return 0x10; }

struct CallbackMI {
    int __thiscall GetCallbackSizeBytes();
};
DECOMP_SIZE_ASSERT(CallbackMI, 0x01);

// FUNCTION: Game.dll 0x1002dfc0 ?GetCallbackSizeBytes@CallbackMI@@QAEHXZ size=6
int CallbackMI::GetCallbackSizeBytes() { return 0x18; }

struct CallResultMI {
    int __thiscall GetCallbackSizeBytes();
};
DECOMP_SIZE_ASSERT(CallResultMI, 0x01);

// FUNCTION: Game.dll 0x1002e020 ?GetCallbackSizeBytes@CallResultMI@@QAEHXZ size=6
int CallResultMI::GetCallbackSizeBytes() { return 0x20; }

// FUNCTION: Game.dll 0x10072250 ?SizeOf_10072250@@YAHXZ size=6
int __cdecl SizeOf_10072250() { return 0x14; }

struct CallbackSimple {
    int __thiscall GetCallbackSizeBytes();
};
DECOMP_SIZE_ASSERT(CallbackSimple, 0x01);

// FUNCTION: Game.dll 0x10077570 ?GetCallbackSizeBytes@CallbackSimple@@QAEHXZ size=6
int CallbackSimple::GetCallbackSizeBytes() { return 0x08; }

// FUNCTION: Game.dll 0x10077590 ?SizeOf_10077590@@YAHXZ size=6
int __cdecl SizeOf_10077590() { return 0x09; }

// FUNCTION: Game.dll 0x100776d0 ?SizeOf_100776d0@@YAHXZ size=6
int __cdecl SizeOf_100776d0() { return 0x04; }

// FUNCTION: Game.dll 0x1007c060 ?SizeOf_1007c060@@YAHXZ size=6
int __cdecl SizeOf_1007c060() { return 0x98; }

// FUNCTION: Game.dll 0x1005dfc0 ?AlwaysTrue@@YG_NHHH@Z size=5
bool __stdcall AlwaysTrue(int, int, int) { return true; }

// ---------------------------------------------------------------------------
// Scalar deleting destructors (/Oy, 31 B each): virtual dtor + operator delete.
// ---------------------------------------------------------------------------

namespace wave39 {

class Dtor_1005a6f0 { public: Dtor_1005a6f0() {} virtual ~Dtor_1005a6f0(); };
class Dtor_1005f680 { public: Dtor_1005f680() {} virtual ~Dtor_1005f680(); };
class Dtor_10063470 { public: Dtor_10063470() {} virtual ~Dtor_10063470(); };
class Dtor_10086c00 { public: Dtor_10086c00() {} virtual ~Dtor_10086c00(); };

// BLOCKED (LTCG custom-ABI, 91.7% each): 0x1005a6f0, 0x1005f680,
// 0x10063470, 0x10086c00 (31 B each). First differing instruction at +0x04:
// target `push esi; call <dtor>` (stack-passed this) vs single-TU
// `mov ecx, esi; call <dtor>`. PROJECT.md section 5.5.
void force_dtors(Dtor_1005a6f0* a, Dtor_1005f680* b, Dtor_10063470* c, Dtor_10086c00* d) {
    Dtor_1005a6f0 ra; (void)ra;
    Dtor_1005f680 rb; (void)rb;
    Dtor_10063470 rc; (void)rc;
    Dtor_10086c00 rd; (void)rd;
    delete a;
    delete b;
    delete c;
    delete d;
}

// ---------------------------------------------------------------------------
// 0x100e1920 (50 B): /Oy- thiscall setter calling two thiscall methods.
// ---------------------------------------------------------------------------
#pragma optimize("y", off)

struct Setter_100e1920 {
    u32 m_pad[0x25];   // 0x00..0x93
    u32 m_94;          // 0x94
    u32 m_pad98[0x0a]; // 0x98..0xbf
    u32 m_c0;          // 0xc0
    void Sync();
    void Apply(float f);
    void Set(float f);
};
DECOMP_OFFSET_ASSERT(Setter_100e1920, m_94, 0x94);
DECOMP_OFFSET_ASSERT(Setter_100e1920, m_c0, 0xc0);
DECOMP_SIZE_ASSERT(Setter_100e1920, 0xc4);

// BLOCKED (register-coloring, 97.9%): 0x100e1920 (50 B). First differing
// instruction at +0x03: target `push edi` / `mov edi, ecx` vs single-TU
// `push esi` / `mov esi, ecx`.
void Setter_100e1920::Set(float f) {
    if (m_94 != m_c0) {
        m_c0 = m_94;
        Sync();
    }
    Apply(f);
}

#pragma optimize("y", on)

} // namespace wave39

// ---------------------------------------------------------------------------
// /Oy- scalar SSE helper.
// ---------------------------------------------------------------------------
#pragma optimize("y", off)

// BLOCKED (FP return convention, 0.0%): 0x10001df0 (15 B). Target
// `sqrtss xmm0, [ebp+0x8]` returns XMM0; MSVC9 single-TU float return emits
// `flds [ebp+0x8]; fsqrt` in ST(0).
float SqrtF(float x) {
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x)));
}

#pragma optimize("y", on)

// ---------------------------------------------------------------------------
// Vtable method calling two thiscall methods in sequence.
// ---------------------------------------------------------------------------

struct HavokLike_100dc9a0 {
    void A();
    void B();
    void M();
};
DECOMP_SIZE_ASSERT(HavokLike_100dc9a0, 0x01);

// BLOCKED (register/schedule + tail-merge, 77.5%): 0x100dc9a0 (15 B).
// First differing instruction at +0x00: target `push edi; mov edi, ecx`
// vs single-TU `push esi; mov esi, ecx`, and tail `call B; pop edi; ret`
// vs `mov ecx, esi; pop esi; jmp B`.
void HavokLike_100dc9a0::M() {
    HavokLike_100dc9a0* p = this;
    p->A();
    p->B();
}

// ---------------------------------------------------------------------------
// 0x10013db0 (52 B): singleton dialog opener, __stdcall with one stack arg.
// ---------------------------------------------------------------------------

extern "C" void** GetSlot_10013e10();

namespace wave39 {

struct StringHolder {
    void* m_data;
};
DECOMP_SIZE_ASSERT(StringHolder, 0x04);

struct DialogObj {
    void* m_pad[0x0a]; // 0x00..0x27
    StringHolder m_text; // 0x28
};
DECOMP_OFFSET_ASSERT(DialogObj, m_text, 0x28);
DECOMP_SIZE_ASSERT(DialogObj, 0x2c);

struct Singleton_13e10 {
    void* m0; // 0x00
};
DECOMP_OFFSET_ASSERT(Singleton_13e10, m0, 0x00);
DECOMP_SIZE_ASSERT(Singleton_13e10, 0x04);

struct DialogSender {
    void __thiscall Send(void* obj, DialogSender* self, int flags);
};
DECOMP_SIZE_ASSERT(DialogSender, 0x01);

// BLOCKED (schedule/CSE, 41.2%): 0x10013db0 (52 B). First differing
// instruction at +0x05: target `cmp dword ptr [eax], 0x0` vs single-TU
// `mov eax, [eax]; test eax, eax`, with two separate Send call sites.
void __stdcall OpenDialog(DialogSender* sender) {
    void** slot = GetSlot_10013e10();
    Singleton_13e10* s = *(Singleton_13e10**)slot;
    if (s != 0) {
        void* obj = s->m0;
        if (obj != 0) {
            sender->Send(reinterpret_cast<char*>(obj) - 0x28, sender, 0);
        } else {
            sender->Send(0, sender, 0);
        }
    }
}

} // namespace wave39

// ---------------------------------------------------------------------------
// Proven walls among the remaining clean-ABI leaves (not annotated; no MATCH
// claim). Each entry names the wall class and the exact first differing
// instruction against single-TU MSVC 9 /O2 /Oi /Gy /GR /EHsc /MD /arch:SSE2
// /fp:fast.
//
// LTCG custom-register ABI (EAX / EDX / ESI live-in or hidden output pointer,
// never expressible in single-TU C++):
//   0x10001f80 (134B) EAX=Vec3 out written at 0x10001fce `movss %xmm1,(%eax)`;
//     first differing instruction `movss 0x4(%ecx),%xmm3` (0x10001f86) needs
//     ECX=this + EAX=out.
//   0x10009750 (29B) EAX=dst at 0x10009750 `movl 0x4(%esp),%eax`, ECX=end,
//     EDX=src; plain `retl` with a stack-passed dst.
//   0x100097c0 (36B) EAX=dst tested at 0x100097d0 `testl %eax,%eax`,
//     ECX=src stack arg, EDX=end.
//   0x1000eec0 (41B) EAX=dst at 0x1000eec8 `testl %eax,%eax`, ECX=src
//     stack arg, EDX=end.
//   0x1001cd20 (40B) EAX=dst, ECX=count, EDX=src; `decl %ecx` at 0x1001cd3e.
//   0x1001cd50 (42B) EAX=dst at 0x1001cd60, ECX=src stack arg, EDX=end.
//   0x1001f180 (49B) EAX=dst, ECX=count, EDX=src; 24-byte SSE copy loop.
//   0x1001f2f0 (51B) EAX=dst at 0x1001f2f8, ECX=src stack arg, EDX=end.
//   0x10035340 (101B) EAX=Vec2 out written at 0x10035383 `movss %xmm1,(%eax)`;
//     ECX=this.
//   0x1004c2d0 (39B) EAX=dst, ECX=src, EDX=end; 12-byte copy loop.
//   0x1004c370 (35B) EAX=dst, ECX=src, EDX=end; 8-byte copy loop.
//   0x1004c720 (39B) EAX=dst, ECX=count, EDX=src; 16-byte copy loop.
//   0x1004d110 (46B) EAX=dst at 0x1004d120, ECX=src stack arg, EDX=end.
//   0x10053960 (34B) EDX=container (`movl 0x80(%edx),%ecx` at 0x10053960)
//     and ESI=key (`cmpl %esi,(%edx)` at 0x10053970), never written.
//
// Proven walls in unclaimed vtable slots:
//   0x1000ff30 (42B) LTCG deleting dtor: `pushl $0x1; call 0x100a5610` after
//     stack-passed `this`; 91.7%-class push-esi wall.
//   0x10013e60 (45B) LTCG callee EAX arg: `movl 0x4(%esp),%eax` at 0x10013e73
//     feeding `call 0x10021310` with ECX=this-0x2c.
//   0x100218c0 (53B) LTCG callee 0x100dbff0 (EAX-this, EDI/ESI live-ins).
//   0x1003d780 (75B) LTCG callee 0x100494b0 with EAX argument.
//   0x10045080 (46B) LTCG callee 0x100450d0 with EAX=this, EDX=string.
//   0x1008b440 (33B) LTCG callee 0x1008b4a0 with EDX=&local, ESI=obj+0x1c.
//   0x1008b470 (34B) LTCG callee 0x1000f040 with EAX=0x1012dd08, EDI=this+0x48.
//   0x100dc500 (70B) LTCG callee 0x100dbb50 with EAX=stack-struct pointer.
//   0x100df1b0 (33B) LTCG callee 0x100dc9f0 returning `this` in EDI
//     (`movl %ecx,%edi` at 0x100df1c5), then `call 0x100db2c0`.
//   0x100c8070, 0x100c8184 (6B each) linker IAT jmp thunks
//     (`jmpl *0x100f21f4` / `*0x100f21d4`), no clean C++ emission.
//
// Overflow-check / EH throw helpers (checked against exe_w38::AllocChecked's
// `throw std::bad_alloc((const char*)0)` shape in exe/exe_w38_misc.h):
//   * 36 x 98..112 B Game.dll alloc-check helpers (e.g. 0x1000e720 102 B,
//     0x1000ac00 112 B, 0x100bb4f0 109 B) do use the same
//     `std::exception((const char*)0)` ctor (IAT __imp__??0exception@std@@QAE@
//     ABQBD@Z), throw-info 0x10109c04 and vtable 0x100fab04, but their count
//     input arrives in **EAX** (`movl %eax,%esi` at +0x04 / +0x09), not ECX as
//     in the exe's `__fastcall` AllocChecked. First differing instruction:
//     target `movl %eax,%esi` vs standard `__fastcall` `movl %ecx,%eax` /
//     `divl %ecx`. LTCG custom-register ABI wall; no standard C++ entry ABI.
//   * 5 x 82..91 B custom-exception throw helpers (0x100a4a00, 0x1004b170,
//     0x10070b60, 0x10070c70, 0x10033680) construct std::basic_string via
//     0x100f2120 then call game ctor 0x10001e40, write vtable 0x100fab1c and
//     throw-info 0x10109bcc. First differing instruction vs clean
//     `throw std::logic_error(std::string(g_str))` under /Oy- /GS-: target
//     `leal -0x28(%ebp),%eax` at +0x29 vs `pushl %eax` (ctor return value),
//     plus the explicit vtable store `movl $0x100fab1c,-0x50(%ebp)`.
//     EH/custom-exception convention wall, not std::bad_alloc.
// ---------------------------------------------------------------------------
