#include "exe/exe_bb.h"

#include <math.h>

using namespace exe_bb;

// ---------------------------------------------------------------------------
// Referenced globals (SpinTires.exe base 0x00400000). Data references are raw
// immediates because the exe has no PE .reloc section; each is pinned by an
// explicit // RELOC: annotation on its function.
// ---------------------------------------------------------------------------
extern "C" float g_BB_FloatZero;  // SpinTires.exe 0x00cb527c
extern "C" float g_BB_FloatArg;   // SpinTires.exe 0x00ccc558
extern "C" Object* g_BB_Object;   // SpinTires.exe 0x00ccc534
extern "C" Factory* g_BB_Factory; // SpinTires.exe 0x00ccc55c
extern "C" s32 g_BB_Result;       // SpinTires.exe 0x00cadc48
extern "C" double g_BB_K63;       // SpinTires.exe 0x00c56f78 (63.0)
extern "C" double g_BB_K64;       // SpinTires.exe 0x00c56f68 (64.0)
extern "C" double g_BB_Inv64;     // SpinTires.exe 0x00c56f70 (1/64)

// ---------------------------------------------------------------------------
// Trivial empty bodies / constant returns.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00aac6b0 _FUN_00aac6b0 size=1
extern "C" void __cdecl FUN_00aac6b0() {
}

// FUNCTION: SpinTires.exe 0x00aac6c0 _FUN_00aac6c0 size=1
extern "C" void __cdecl FUN_00aac6c0() {
}

// FUNCTION: SpinTires.exe 0x00aa44c0 _FUN_00aa44c0@4 size=3
extern "C" void __stdcall FUN_00aa44c0(int) {
}

// FUNCTION: SpinTires.exe 0x00ab8780 _FUN_00ab8780@8 size=5
extern "C" char __stdcall FUN_00ab8780(int, int) {
    return 1;
}

// ---------------------------------------------------------------------------
// 8-byte POD pair copy: *dst = *src.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00abd590 _FUN_00abd590@8 size=21
extern "C" void __stdcall FUN_00abd590(Pair8* dst, const Pair8* src) {
    *dst = *src;
}

// ---------------------------------------------------------------------------
// Resets two x87 float globals: one to zero, one to the incoming argument.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00aa6410 _FUN_00aa6410 size=19
// RELOC: 0x4 DIR32 _g_BB_FloatZero
// RELOC: 0xe DIR32 _g_BB_FloatArg
extern "C" void __cdecl FUN_00aa6410(float value) {
    g_BB_FloatZero = 0.0f;
    g_BB_FloatArg = value;
}

// ---------------------------------------------------------------------------
// Release-and-clear of the polymorphic singleton at 0x00ccc534.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00ab63f0 _FUN_00ab63f0 size=28
// RELOC: 0x1 DIR32 _g_BB_Object
// RELOC: 0x13 DIR32 _g_BB_Object
extern "C" void __cdecl FUN_00ab63f0() {
    if (g_BB_Object != 0) {
        g_BB_Object->Slot2();
        g_BB_Object = 0;
    }
}

// ---------------------------------------------------------------------------
// Lazily creates the singleton through vtable slot +0x68 of the factory.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00ab6410 _FUN_00ab6410 size=51
// RELOC: 0x2 DIR32 _g_BB_Object
// RELOC: 0xa DIR32 _g_BB_Factory
// RELOC: 0x16 DIR32 _g_BB_Object
// RELOC: 0x2c DIR32 _g_BB_Result
extern "C" s32 __cdecl FUN_00ab6410() {
    if (g_BB_Object == 0) {
        g_BB_Result = g_BB_Factory->Create(0x440, 0x208, 0, 0, (void**)&g_BB_Object, 0);
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Packs four 6-bit quantized values into one float: each argument is scaled
// by 63, floored, and weighted by 2^-6 / 2^0 / 2^6 / 2^12. The scaling
// constants are global doubles, so cl.exe cannot fold them.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00abd5b0 _FUN_00abd5b0 size=205
// RELOC: 0x11 DIR32 _g_BB_K63
// RELOC: 0x2f DIR32 _g_BB_Inv64
// RELOC: 0x3c DIR32 _g_BB_K63
// RELOC: 0x65 DIR32 _g_BB_K63
// RELOC: 0x83 DIR32 _g_BB_K64
// RELOC: 0x94 DIR32 _g_BB_K63
// RELOC: 0xb5 DIR32 _g_BB_K64
extern "C" float __cdecl FUN_00abd5b0(float a, float b, float c, float d) {
    __declspec(align(64)) double acc;
    acc = floor((float)(d * g_BB_K63)) * g_BB_Inv64;
    acc += floor((float)(a * g_BB_K63));
    acc += floor((float)(b * g_BB_K63)) * g_BB_K64;
    acc += floor((float)(c * g_BB_K63)) * g_BB_K64 * g_BB_K64;
    return (float)acc;
}

// ---------------------------------------------------------------------------
// Releases and clears every interface pointer held by the object.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00aac760 ?ReleaseAll@Chain@exe_bb@@QAEXXZ size=267
void Chain::ReleaseAll() {
    if (m_p14) {
        m_p14->Release();
        m_p14 = 0;
    }
    if (m_p1c) {
        m_p1c->Release();
        m_p1c = 0;
    }
    if (m_pcc) {
        m_pcc->Release();
        m_pcc = 0;
    }
    if (m_pd0) {
        m_pd0->Release();
        m_pd0 = 0;
    }
    if (m_pd4) {
        m_pd4->Release();
        m_pd4 = 0;
    }
    if (m_pd8) {
        m_pd8->Release();
        m_pd8 = 0;
    }
    if (m_pdc) {
        m_pdc->Release();
        m_pdc = 0;
    }
    if (m_pe0) {
        m_pe0->Release();
        m_pe0 = 0;
    }
    for (int i = 0; i < 2; ++i) {
        if (m_arr[i]) {
            m_arr[i]->Release();
            m_arr[i] = 0;
        }
    }
    if (m_p78) {
        m_p78->Release();
        m_p78 = 0;
    }
    if (m_p100) {
        m_p100->Release();
        m_p100 = 0;
    }
}

// ---------------------------------------------------------------------------
// Blocked: 0x00aa6450 (118 B), object teardown with an MSVC EH state around an
// implicit std::string destructor. The `this` pointer arrives on the stack
// (`mov esi,[esp+0x14]`, `ret 4`), which no C++ destructor can produce:
// cl.exe always emits destructors as __thiscall (`?1Big@@QAE@XZ`, verified by
// compiling the reconstructed class with /Gz as well). Layout recovered from
// the body: std::string at +0x00 (28 B in VS2008), COM pointer at +0x24
// (released through vtable slot +0x08), refcounted pointer at +0x20
// (`add dword ptr [ecx+4],-1`; on zero calls vtable slot +0x00 with flag 1).
// Closest base attempt was 68 B / 64.6% because cl.exe elides the EH frame
// for an explicit destructor call in a free function.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Blocked: LTCG custom calling conventions (a register is live-in, i.e. read
// before any write, so the function's inputs are not expressible with a real
// ABI in single-TU .obj mode):
//   0x00aa8520/30/40/70  `movl 0x98(%eax),%ecx`  (this in eax)
//   0x00aa8550          `movl 0x98(%ecx),%ecx` then `movl %edx,0x64(%eax)`
//                       (eax = output, edx = value, live-in)
//   0x00aa8580          `movl 0x138(%eax),%ecx` / `movl %edx,0x64(%eax)`
//   0x00aa85a0          `fstps (%eax)` (eax = float output)
//   0x00aa8490          `movl 0x98(%esi),%eax`  (this in esi)
//   0x00aa6430          `movl %esi,%ecx`        (this in esi)
//   0x00aac870          `pushl %eax` before `call [__imp___time64]` (arg in eax)
//   0x00aac880          `flds (%eax)`           (src in eax)
//   0x00aac6d0          `shrl %eax`             (count in eax, object in esi)
//   0x00abd680          fourth output pointer in esi (`fstps (%esi)`)
//   0x00abdae0          `cmpb $0x0,0x5d(%eax)`  (this in eax)
//   0x00abd8e0          calls 0x004f8b90 with `this` in eax
//                       (`addl $0x2c,%eax` then `call`), a custom-register
//                       callee; the pushed `&arg` slot is also reused as its
//                       second stack argument (`movl %ecx,0x8(%esp)`).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Not reconstructed in this wave: the remaining functions in the range are
// large subsystem code (water/wheel/render). Representative sizes:
//   0x00aa1790 771 B   0x00aa1aa0 184 B   0x00aa5de0 361 B
//   0x00aa64d0 572 B   0x00aa85e0 172 B   0x00aa8ba0 279 B
//   0x00aa9880 106 B   0x00aac8b0 524 B   0x00aacac0 16565 B
//   0x00ab2ee0 693 B   0x00ab3e30 177 B   0x00ab2d60/2e20 183 B each
//   0x00abe000 131 B   0x00abe090 2514 B
//
// 0x00aacac0 (16,565 B) - LTCG-ABI wall (class 5). Standard __stdcall entry
//   (`aacae3: movl 0x8(%ebp),%esi`, epilogue `ab0b73: retl $0x4`) and EH frame,
//   but at `ab0a66: leal 0x110(%esp),%ecx; ab0a6d: leal 0x25c(%esp),%eax;
//   ab0a74: calll 0x5045a0` the callee 0x005045a0 reads two pointer inputs in
//   ECX and EAX live-in (`5045a3: flds (%ecx)`, `5045bc: movl %ecx,(%eax)`),
//   which no standard C++ ABI expresses in single-TU .obj mode. Documented,
//   not forced.
// Several are constructors/destructors of classes with multiple inheritance
// (e.g. 0x00aa85e0 stores vtable 0x00c52e48 = combine::TRUCK_WHEEL_PARAMS and
// finally 0x00c50c14 = combine::REFERENCED_OBJECT) whose subobjects and
// vtordisp layout would have to be rebuilt from RTTI first.
// ---------------------------------------------------------------------------

