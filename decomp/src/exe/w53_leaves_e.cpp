#include "decomp_macros.h"

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
extern u32 g_W53_C9D034;
extern void __fastcall addref_595340(void* p);
extern void __fastcall release_5953e0(void* p);
}

namespace w53_leaves {

struct RT_00753430 { void __thiscall Accept(void* p); };
struct HR_007db170 { void Run(void* other); };
// FUNCTION: SpinTires.exe 0x007db170 ?Run@HR_007db170@w53_leaves@@QAEXPAX@Z size=38
// RELOC: 0x10 REL32 ?Accept@RT_00753430@w53_leaves@@QAEXPAX@Z
// RELOC: 0x1f REL32 ?Accept@RT_00753430@w53_leaves@@QAEXPAX@Z
void __thiscall HR_007db170::Run(void* other) {
    void* p = ((char*)this - 0x20) ? ((char*)this + 8) : 0;
    ((RT_00753430*)other)->Accept(p);
}

struct RT_00751af0 { void __thiscall Accept(void* p); };
struct HR_007db1a0 { void Run(void* other); };
// FUNCTION: SpinTires.exe 0x007db1a0 ?Run@HR_007db1a0@w53_leaves@@QAEXPAX@Z size=38
// RELOC: 0x10 REL32 ?Accept@RT_00751af0@w53_leaves@@QAEXPAX@Z
// RELOC: 0x1f REL32 ?Accept@RT_00751af0@w53_leaves@@QAEXPAX@Z
void __thiscall HR_007db1a0::Run(void* other) {
    void* p = ((char*)this - 0x20) ? ((char*)this + 8) : 0;
    ((RT_00751af0*)other)->Accept(p);
}

struct HR_007dedb0 { void Run(void* other); };
// FUNCTION: SpinTires.exe 0x007dedb0 ?Run@HR_007dedb0@w53_leaves@@QAEXPAX@Z size=38
// RELOC: 0x10 REL32 ?Accept@RT_00753430@w53_leaves@@QAEXPAX@Z
// RELOC: 0x1f REL32 ?Accept@RT_00753430@w53_leaves@@QAEXPAX@Z
void __thiscall HR_007dedb0::Run(void* other) {
    void* p = ((char*)this - 0x20) ? ((char*)this + 8) : 0;
    ((RT_00753430*)other)->Accept(p);
}

struct HR_007dede0 { void Run(void* other); };
// FUNCTION: SpinTires.exe 0x007dede0 ?Run@HR_007dede0@w53_leaves@@QAEXPAX@Z size=38
// RELOC: 0x10 REL32 ?Accept@RT_00751af0@w53_leaves@@QAEXPAX@Z
// RELOC: 0x1f REL32 ?Accept@RT_00751af0@w53_leaves@@QAEXPAX@Z
void __thiscall HR_007dede0::Run(void* other) {
    void* p = ((char*)this - 0x20) ? ((char*)this + 8) : 0;
    ((RT_00751af0*)other)->Accept(p);
}

struct WC_005b92a0 { u8 m_pad[8]; u32 m_cap; void Grow(void* alloc, u32 a, u32 b); void Call(u32 a, u32 b); };
// FUNCTION: SpinTires.exe 0x005b92a0 ?Call@WC_005b92a0@w53_leaves@@QAEXII@Z size=20
// RELOC: 0xd REL32 ?Grow@WC_005b92a0@w53_leaves@@QAEXPAXII@Z
void __thiscall WC_005b92a0::Call(u32 a, u32 b) { Grow((void*)0, a, b); }

struct WC_005dc9a0 { u8 m_pad[8]; u32 m_cap; void Grow(void* alloc, u32 a, u32 b); void Call(u32 a, u32 b); };
// FUNCTION: SpinTires.exe 0x005dc9a0 ?Call@WC_005dc9a0@w53_leaves@@QAEXII@Z size=23
// RELOC: 0xb DIR32 _g_W53_C9D034
// RELOC: 0x10 REL32 ?Grow@WC_005dc9a0@w53_leaves@@QAEXPAXII@Z
void __thiscall WC_005dc9a0::Call(u32 a, u32 b) { Grow(&::g_W53_C9D034, a, b); }

struct WC_005dc9e0 { u8 m_pad[8]; u32 m_cap; void Grow(void* alloc, u32 a, u32 b); void Call(u32 a, u32 b); };
// FUNCTION: SpinTires.exe 0x005dc9e0 ?Call@WC_005dc9e0@w53_leaves@@QAEXII@Z size=23
// RELOC: 0xb DIR32 _g_W53_C9D034
// RELOC: 0x10 REL32 ?Grow@WC_005dc9e0@w53_leaves@@QAEXPAXII@Z
void __thiscall WC_005dc9e0::Call(u32 a, u32 b) { Grow(&::g_W53_C9D034, a, b); }

struct WC_0097b060 { u8 m_pad[8]; u32 m_cap; void Grow(void* alloc, u32 a, u32 b); void Call(u32 a, u32 b); };
// FUNCTION: SpinTires.exe 0x0097b060 ?Call@WC_0097b060@w53_leaves@@QAEXII@Z size=23
// RELOC: 0xb DIR32 _g_W53_C9D034
// RELOC: 0x10 REL32 ?Grow@WC_0097b060@w53_leaves@@QAEXPAXII@Z
void __thiscall WC_0097b060::Call(u32 a, u32 b) { Grow(&::g_W53_C9D034, a, b); }

struct WC_0097b0f0 { u8 m_pad[8]; u32 m_cap; void Grow(void* alloc, u32 a, u32 b); void Call(u32 a, u32 b); };
// FUNCTION: SpinTires.exe 0x0097b0f0 ?Call@WC_0097b0f0@w53_leaves@@QAEXII@Z size=23
// RELOC: 0xb DIR32 _g_W53_C9D034
// RELOC: 0x10 REL32 ?Grow@WC_0097b0f0@w53_leaves@@QAEXPAXII@Z
void __thiscall WC_0097b0f0::Call(u32 a, u32 b) { Grow(&::g_W53_C9D034, a, b); }

struct RA3_005d2930 { void* m0; void* m4; void* m8; RA3_005d2930* Assign(RA3_005d2930* src); };
// FUNCTION: SpinTires.exe 0x005d2930 ?Assign@RA3_005d2930@w53_leaves@@QAEPAU12@PAU12@@Z size=42
// RELOC: 0xf REL32 @addref_595340@4
RA3_005d2930* __thiscall RA3_005d2930::Assign(RA3_005d2930* src) {
    void* p = src->m0;
    if (p) { ::addref_595340(p); }
    m0 = src->m0;
    m4 = src->m4;
    m8 = src->m8;
    return this;
}

struct RA_00894e70 { void* m0; RA_00894e70* Assign(RA_00894e70* src); };
// FUNCTION: SpinTires.exe 0x00894e70 ?Assign@RA_00894e70@w53_leaves@@QAEPAU12@PAU12@@Z size=30
// RELOC: 0xf REL32 @addref_595340@4
RA_00894e70* __thiscall RA_00894e70::Assign(RA_00894e70* src) {
    void* p = src->m0;
    if (p) { ::addref_595340(p); }
    m0 = src->m0;
    return this;
}

struct RA_008fc850 { void* m0; RA_008fc850* Assign(RA_008fc850* src); };
// FUNCTION: SpinTires.exe 0x008fc850 ?Assign@RA_008fc850@w53_leaves@@QAEPAU12@PAU12@@Z size=30
// RELOC: 0xf REL32 @addref_595340@4
RA_008fc850* __thiscall RA_008fc850::Assign(RA_008fc850* src) {
    void* p = src->m0;
    if (p) { ::addref_595340(p); }
    m0 = src->m0;
    return this;
}

struct RA_008fe090 { void* m0; RA_008fe090* Assign(RA_008fe090* src); };
// FUNCTION: SpinTires.exe 0x008fe090 ?Assign@RA_008fe090@w53_leaves@@QAEPAU12@PAU12@@Z size=30
// RELOC: 0xf REL32 @addref_595340@4
RA_008fe090* __thiscall RA_008fe090::Assign(RA_008fe090* src) {
    void* p = src->m0;
    if (p) { ::addref_595340(p); }
    m0 = src->m0;
    return this;
}

struct RA_00935fc0 { void* m0; RA_00935fc0* Assign(RA_00935fc0* src); };
// FUNCTION: SpinTires.exe 0x00935fc0 ?Assign@RA_00935fc0@w53_leaves@@QAEPAU12@PAU12@@Z size=30
// RELOC: 0xf REL32 @addref_595340@4
RA_00935fc0* __thiscall RA_00935fc0::Assign(RA_00935fc0* src) {
    void* p = src->m0;
    if (p) { ::addref_595340(p); }
    m0 = src->m0;
    return this;
}

struct RA_009389c0 { void* m0; RA_009389c0* Assign(RA_009389c0* src); };
// FUNCTION: SpinTires.exe 0x009389c0 ?Assign@RA_009389c0@w53_leaves@@QAEPAU12@PAU12@@Z size=30
// RELOC: 0xf REL32 @addref_595340@4
RA_009389c0* __thiscall RA_009389c0::Assign(RA_009389c0* src) {
    void* p = src->m0;
    if (p) { ::addref_595340(p); }
    m0 = src->m0;
    return this;
}

struct RB_00938ca0 { void* m0; void* m4; u8 m8; RB_00938ca0* Assign(RB_00938ca0* src); };
// FUNCTION: SpinTires.exe 0x00938ca0 ?Assign@RB_00938ca0@w53_leaves@@QAEPAU12@PAU12@@Z size=53
// RELOC: 0xf REL32 @addref_595340@4
// RELOC: 0x1a REL32 @release_5953e0@4
RB_00938ca0* __thiscall RB_00938ca0::Assign(RB_00938ca0* src) {
    void* p = src->m0;
    if (p) { ::addref_595340(p); }
    void* old = m0;
    if (old) { ::release_5953e0(old); }
    m0 = src->m0;
    m4 = src->m4;
    m8 = src->m8;
    return this;
}

struct RA3_00938ce0 { void* m0; void* m4; u8 m8; RA3_00938ce0* Assign(RA3_00938ce0* src); };
// FUNCTION: SpinTires.exe 0x00938ce0 ?Assign@RA3_00938ce0@w53_leaves@@QAEPAU12@PAU12@@Z size=42
// RELOC: 0xf REL32 @addref_595340@4
RA3_00938ce0* __thiscall RA3_00938ce0::Assign(RA3_00938ce0* src) {
    void* p = src->m0;
    if (p) { ::addref_595340(p); }
    m0 = src->m0;
    m4 = src->m4;
    m8 = src->m8;
    return this;
}

} // namespace w53_leaves
