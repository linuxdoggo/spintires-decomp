#include "exe/exe_ai.h"
#include "exe/exe_aj.h"

#include <math.h>
#include <algorithm>

namespace exe_ai {

extern "C" Vec4F g_View;  // SpinTires.exe 0x00bed140

// FUNCTION: SpinTires.exe 0x00846ee0 ?Init@ViewInit@exe_ai@@QAEPAU12@XZ size=91
// RELOC: 0x18 DIR32 _g_View
// RELOC: 0x21 DIR32 _g_View
// RELOC: 0x2a DIR32 _g_View
// RELOC: 0x33 DIR32 _g_View
ViewInit* ViewInit::Init() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000;
    m_v = g_View;
    m_neg.m_x = -m_v.m_x;
    m_neg.m_y = -m_v.m_y;
    m_neg.m_z = -m_v.m_z;
    m_neg.m_w = -m_v.m_w;
    return this;
}

// ---------------------------------------------------------------------------
// Count accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00853290 ?GetBytes@Count6A@exe_ai@@QBEHXZ size=12
int Count6A::GetBytes() const {
    return (m_count + 8) * 6;
}

// FUNCTION: SpinTires.exe 0x00853b40 ?GetBytes@Count6B@exe_ai@@QBEHXZ size=12
int Count6B::GetBytes() const {
    return (m_count + 8) * 6;
}

// FUNCTION: SpinTires.exe 0x00853850 ?GetOffset@Index6@exe_ai@@QBEHH@Z size=16
int Index6::GetOffset(int index) const {
    return index + m_count * 6;
}

// ---------------------------------------------------------------------------
// Scalar getters / setters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008537a0 ?Get@Field40A@exe_ai@@QBEHH@Z size=6
int Field40A::Get(int) const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00853430 ?Set@PairA@exe_ai@@QAEAAU12@H@Z size=11
PairA& PairA::Set(s32 value) {
    m_value = value;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00853440 ?Set@PairB@exe_ai@@QAEAAU12@H@Z size=11
PairB& PairB::Set(s32 value) {
    m_value = value;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00853860 ?Init@InitA@exe_ai@@QAEAAU12@H@Z size=18
InitA& InitA::Init(s32 value) {
    m_value = value;
    m_flag = 1;
    return *this;
}

// FUNCTION: SpinTires.exe 0x00853880 ?Init@InitB@exe_ai@@QAEAAU12@H@Z size=18
InitB& InitB::Init(s32 value) {
    m_value = value;
    m_flag = -1;
    return *this;
}

// ---------------------------------------------------------------------------
// 16-byte value copy.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0085cb10 ?CopyFrom@Vec4I@exe_ai@@QAEXPBU12@@Z size=29
void Vec4I::CopyFrom(const Vec4I* src) {
    m_x = src->m_x;
    m_y = src->m_y;
    m_z = src->m_z;
    m_w = src->m_w;
}

// ---------------------------------------------------------------------------
// Bit-packed flag word.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0085cb40 ?GetLo@Flags8@exe_ai@@QBEHXZ size=8
int Flags8::GetLo() const {
    return m_lo;
}

// FUNCTION: SpinTires.exe 0x0085cb30 ?GetHi@Flags8@exe_ai@@QBEHXZ size=8
int Flags8::GetHi() const {
    return m_hi;
}

// FUNCTION: SpinTires.exe 0x0085cb60 ?GetTagged@Flags8@exe_ai@@QBEPAEXZ size=10
u8* Flags8::GetTagged() const {
    return (u8*)this + m_hi;
}

// FUNCTION: SpinTires.exe 0x0085cb50 ?Self@Flags8@exe_ai@@QAEPAU12@XZ size=3
Flags8* Flags8::Self() {
    return this;
}

// ---------------------------------------------------------------------------
// 32-byte gather copies.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00853810 ?CopyTo@Copy32A@exe_ai@@QBEXPAUVec4I@2@@Z size=59
void Copy32A::CopyTo(Vec4I* out) const {
    out[0] = m_lo;
    out[1] = m_hi;
}

// FUNCTION: SpinTires.exe 0x00853150 ?CopyTo@Copy32B@exe_ai@@QBEXPAUVec4I@2@@Z size=59
void Copy32B::CopyTo(Vec4I* out) const {
    out[0] = m_lo;
    out[1] = m_hi;
}

// ---------------------------------------------------------------------------
// 12-byte record initializers (each calls its class's secondary initializer).
// ---------------------------------------------------------------------------

extern "C" void FUN_00847360();
extern "C" void FUN_008473e0();

// FUNCTION: SpinTires.exe 0x00849990 ?Init@Obj10@exe_ai@@QAEPAU12@XZ size=32
// RELOC: 0x18 REL32 _FUN_00847360
Obj10* Obj10::Init() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000;
    FUN_00847360();
    return this;
}

// FUNCTION: SpinTires.exe 0x008499b0 ?Init@Obj10B@exe_ai@@QAEPAU12@XZ size=32
// RELOC: 0x18 REL32 _FUN_008473e0
Obj10B* Obj10B::Init() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000;
    FUN_008473e0();
    return this;
}

// FUNCTION: SpinTires.exe 0x0084dba0 ?Init@Obj10C@exe_ai@@QAEPAU12@XZ size=32
// RELOC: 0x18 REL32 _FUN_00847360
Obj10C* Obj10C::Init() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000;
    FUN_00847360();
    return this;
}

// FUNCTION: SpinTires.exe 0x0084dbc0 ?Init@Obj10D@exe_ai@@QAEPAU12@XZ size=32
// RELOC: 0x18 REL32 _FUN_008473e0
Obj10D* Obj10D::Init() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000;
    FUN_008473e0();
    return this;
}

// ---------------------------------------------------------------------------
// Wrappers around BigType::Method (0x00840870): the second stack argument is
// the wrapper itself advanced by 0x10 bytes.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00847120 ?Call@Fwd1@exe_ai@@QAEXPAH@Z size=19
// RELOC: 0xc REL32 ?Method@BigType@exe_ai@@QAEXHPAX@Z
void Fwd1::Call(int* arg) {
    m_obj->Method((int)arg, (u8*)this + 0x10);
}

// FUNCTION: SpinTires.exe 0x00847460 _FUN_00847460@8 size=23
// RELOC: 0x10 REL32 ?Method@BigType@exe_ai@@QAEXHPAX@Z
extern "C" void __stdcall FUN_00847460(Fwd2* self, int b) {
    self->m_obj->Method(b, (u8*)self + 0x10);
}

// FUNCTION: SpinTires.exe 0x00847740 _FUN_00847740 size=21
// RELOC: 0x10 REL32 ?Method@BigType@exe_ai@@QAEXHPAX@Z
extern "C" void __cdecl FUN_00847740(void*, void*, Fwd2* self, int b) {
    self->m_obj->Method(b, (u8*)self + 0x10);
}

// ---------------------------------------------------------------------------
// Virtual-call forwarders: the 24-bit id built from arg->m_tag is handed to
// virtual slot 1 of the interface held (directly or through a pointer) by the
// holder's first field.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008537b0 ?Fwd@HolderA@exe_ai@@QAEXPAUArg30@2@H@Z size=40
void HolderA::Fwd(Arg30* arg, int extra) {
    m_iface->v1((arg->m_tag->m_hi << 16) | arg->m_tag->m_lo, extra);
}

// FUNCTION: SpinTires.exe 0x008537e0 ?Fwd@HolderB@exe_ai@@QAEHPAUArg30@2@@Z size=33
int HolderB::Fwd(Arg30* arg) {
    int id = (arg->m_tag->m_hi << 16) | arg->m_tag->m_lo;
    return m_iface->v1(id);
}

// FUNCTION: SpinTires.exe 0x00853ae0 ?Fwd@HolderC@exe_ai@@QAEXPAUArg30@2@@Z size=42
void HolderC::Fwd(Arg30* arg) {
    int id = (arg->m_tag->m_hi << 16) | arg->m_tag->m_lo;
    m_result = (*m_iface)->v1(id);
}

// FUNCTION: SpinTires.exe 0x00853b10 ?Fwd@HolderD@exe_ai@@QAEXPAUArg30@2@@Z size=43
void HolderD::Fwd(Arg30* arg) {
    (*m_iface)->v1((arg->m_tag->m_hi << 16) | arg->m_tag->m_lo, (u8*)this + 0x10);
}

// ---------------------------------------------------------------------------
// The same forwarder shapes as free functions: the holder arrives on the
// stack (__stdcall with two arguments, or the 3rd/4th slots of a __cdecl
// one), and the id still goes to virtual slot 1.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008543c0 _FUN_008543c0@8 size=44
extern "C" void __stdcall FUN_008543c0(HolderC* holder, Arg30* arg) {
    int id = (arg->m_tag->m_hi << 16) | arg->m_tag->m_lo;
    holder->m_result = (*holder->m_iface)->v1(id);
}

// FUNCTION: SpinTires.exe 0x008543f0 _FUN_008543f0@8 size=45
extern "C" void __stdcall FUN_008543f0(HolderD* holder, Arg30* arg) {
    int id = (arg->m_tag->m_hi << 16) | arg->m_tag->m_lo;
    (*holder->m_iface)->v1(id, (u8*)holder + 0x10);
}

// FUNCTION: SpinTires.exe 0x008555a0 _FUN_008555a0 size=42
extern "C" void __cdecl FUN_008555a0(void*, void*, HolderC* holder, Arg30* arg) {
    int id = (arg->m_tag->m_hi << 16) | arg->m_tag->m_lo;
    holder->m_result = (*holder->m_iface)->v1(id);
}

// FUNCTION: SpinTires.exe 0x008555d0 _FUN_008555d0 size=43
extern "C" void __cdecl FUN_008555d0(void*, void*, HolderD* holder, Arg30* arg) {
    int id = (arg->m_tag->m_hi << 16) | arg->m_tag->m_lo;
    (*holder->m_iface)->v1(id, (u8*)holder + 0x10);
}

// ---------------------------------------------------------------------------
// Linear scan of the 6-byte records for the first one whose tag bit 7 is
// clear; returns its 24-bit id or -1.
// ---------------------------------------------------------------------------

// Residue (86.0%, register/schedule): target loads `m_data` only after the
// loop-entry test (`jle`) and zeroes `eax` with `xor` before re-testing `edx`;
// ours hoists `mov esi, [ecx+0x10]` above `dec edx; and edx, eax` and reuses
// the `and` flags for `jle` (so `eax` is zeroed with a flag-preserving `mov`).
// FUNCTION: SpinTires.exe 0x00853190 ?FindFirst@Find6@exe_ai@@QBEHXZ size=71
int Find6::FindFirst() const {
    const Rec6* base = m_data;
    int n = m_count - 3;
    n = n < 0 ? 0 : n;
    for (int i = 0; i < n; ++i) {
        if ((base[i].m_tag & 0x80) == 0) {
            return (base[i].m_tag << 16) | base[i].m_id;
        }
    }
    return -1;
}

// ---------------------------------------------------------------------------
// Component-wise extent test. Each half builds a 4-bit mask of the
// components that are <= the other record's, and the result is true when the
// two masks agree on the low three bits.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00853460 ?Test@Bounds@exe_ai@@QBEHPBUExtent@2@@Z size=249
int Bounds::Test(const Extent* other) const {
    if (m_flag != 0) {
        const Vec4F& omax = other->m_max;
        const Vec4F& omin = other->m_min;
        u32 lo = (m_lo.m_x <= omax.m_x ? 1 : 0)
               | (m_lo.m_y <= omax.m_y ? 2 : 0)
               | (m_lo.m_z <= omax.m_z ? 4 : 0)
               | (m_lo.m_w <= omax.m_w ? 8 : 0);
        u32 hi = (omin.m_x <= m_hi.m_x ? 1 : 0)
               | (omin.m_y <= m_hi.m_y ? 2 : 0)
               | (omin.m_z <= m_hi.m_z ? 4 : 0)
               | (omin.m_w <= m_hi.m_w ? 8 : 0);
        if (((lo & hi) & 7) == 7) {
            return 1;
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Two-pass eight-component extent test. Each pass builds two 4-bit component
// masks of `>=` comparisons and succeeds when their low three bits agree.
// The two halves live at different offsets in the other extent; a zeroed flag
// in the first record disables both passes. Identical bodies at two VAs.
//
// WALL (97.4%, register/schedule): the prologue, dead-argument-slot spill of
// `first`, all 16 float comparisons, both 4-bit mask OR chains and the final
// `neg; sbb; and 2` agree. Residual is register colouring and branch vs setcc
// materialisation: first differing instruction is target `movl $0x1, %ebp`
// vs base `movl $0x1, %ebx` (the lo1 bit-0 register), followed by target
// `movl $1, 0x14(%esp)` / `je` vs base `sete (%esp)` / `jmp` for `first`.
// ---------------------------------------------------------------------------

struct Fit8A {
    u8 m_pad00[4];      // +0x00..+0x03
    s32 m_flag;         // +0x04
    u8 m_pad08[8];      // +0x08..+0x0f
    float m_10, m_14, m_18, m_1c;   // +0x10..+0x1f
    float m_20, m_24, m_28, m_2c;   // +0x20..+0x2f
};
DECOMP_OFFSET_ASSERT(Fit8A, m_flag, 0x04);
DECOMP_OFFSET_ASSERT(Fit8A, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Fit8A, m_20, 0x20);
DECOMP_SIZE_ASSERT(Fit8A, 0x30);

struct Fit8B {
    float m_00, m_04, m_08, m_0c;   // +0x00..+0x0f
    float m_10, m_14, m_18, m_1c;   // +0x10..+0x1f
    u8 m_pad20[0x20];   // +0x20..+0x3f
    float m_40, m_44, m_48, m_4c;   // +0x40..+0x4f
    float m_50, m_54, m_58, m_5c;   // +0x50..+0x5f
};
DECOMP_OFFSET_ASSERT(Fit8B, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Fit8B, m_40, 0x40);
DECOMP_OFFSET_ASSERT(Fit8B, m_50, 0x50);
DECOMP_SIZE_ASSERT(Fit8B, 0x60);

static __forceinline int TestFit8(Fit8A* a, Fit8B* b) {
    bool first;
    if (a->m_flag != 0) {
        u32 lo = (a->m_10 <= b->m_10 ? 1 : 0) | (a->m_14 <= b->m_14 ? 2 : 0) | (a->m_18 <= b->m_18 ? 4 : 0) | (a->m_1c <= b->m_1c ? 8 : 0);
        u32 hi = (b->m_00 <= a->m_20 ? 1 : 0) | (b->m_04 <= a->m_24 ? 2 : 0) | (b->m_08 <= a->m_28 ? 4 : 0) | (b->m_0c <= a->m_2c ? 8 : 0);
        first = ((lo & hi) & 7) == 7;
    } else {
        first = 0;
    }
    int second;
    if (a->m_flag != 0) {
        u32 lo = (a->m_10 <= b->m_50 ? 1 : 0) | (a->m_14 <= b->m_54 ? 2 : 0) | (a->m_18 <= b->m_58 ? 4 : 0) | (a->m_1c <= b->m_5c ? 8 : 0);
        u32 hi = (b->m_40 <= a->m_20 ? 1 : 0) | (b->m_44 <= a->m_24 ? 2 : 0) | (b->m_48 <= a->m_28 ? 4 : 0) | (b->m_4c <= a->m_2c ? 8 : 0);
        second = ((lo & hi) & 7) == 7 ? 1 : 0;
    } else {
        second = 0;
    }
    return (first != 0) | (second ? 2 : 0);
}


// FUNCTION: SpinTires.exe 0x00853570 _FUN_00853570 size=510
extern "C" int __cdecl FUN_00853570(Fit8A* a, Fit8B* b) {
    return TestFit8(a, b);
}

// FUNCTION: SpinTires.exe 0x008538a0 _FUN_008538a0 size=510
extern "C" int __cdecl FUN_008538a0(Fit8A* a, Fit8B* b) {
    return TestFit8(a, b);
}

// ---------------------------------------------------------------------------
// Container teardown: release every live element through the global memory
// manager and reset the element array.
// ---------------------------------------------------------------------------

extern "C" u32 g_Alloc;      // SpinTires.exe 0x00c9d034 (allocator object)
extern "C" u32 g_TlsIndex;   // SpinTires.exe 0x00cba834 (TLS slot index)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// WALL (90.5%, register/schedule): body from `mov (%esi),%eax` onwards matches
// byte-for-byte, including the duplicated empty-case tail. Only the first eight
// prologue instructions differ; first differing instruction is target
// `movl (%ebp), %eax` at +3 vs base `pushl %edi` at +1. Target hoists the
// `m_data` load before `push edi` into eax and shifts the index in ecx
// (`mov %edi,%ecx; shll $5,%ecx`), while this build loads `m_data` into ecx
// after the `js` and shifts the index in eax.
// FUNCTION: SpinTires.exe 0x00847360 ?Clear@Container32@exe_ai@@QAEXXZ size=115
// RELOC: 0x33 DIR32 _g_Alloc
// RELOC: 0x3c DIR32 _g_Alloc
void Container32::Clear() {
    Container32* self = this;
    const u32 zero = 0;
    int i = self->m_count - 1;
    if (i >= 0) {
        u32* p = &self->m_data[i].m_flags;
        do {
            p[-1] = zero;
            u32 flags = *p;
            if ((flags & 0x80000000u) == 0) {
                AllocVtbl* vt = *(AllocVtbl**)&g_Alloc;
                vt->m_deallocate(&g_Alloc, (void*)p[-2], flags & 0x3fffffff);
            }
            p[-2] = zero;
            *p = 0x80000000;
            --i;
            p -= 8;
        } while (i >= 0);
    }
    self->m_count = zero;
    self->m_last = -1;
}

// 12-byte element variant of the same container teardown.
struct Elem12 {
    void* m_ptr;         // +0x00
    u32 m_field04;       // +0x04
    u32 m_flags;         // +0x08
};
DECOMP_SIZE_ASSERT(Elem12, 0x0c);

struct Container12 {
    Elem12* m_data;      // +0x00
    s32 m_count;         // +0x04
    u32 m_field08;       // +0x08
    s32 m_last;          // +0x0c
    void Clear();
};
DECOMP_OFFSET_ASSERT(Container12, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Container12, m_last, 0x0c);

// WALL (90.8%, register/schedule): identical loop body (including the double
// `addl %eax,%eax` deallocation size and the duplicated empty-case tail).
// First differing instruction: target `movl %ecx, %ebp` at +1 vs base `pushl %edi`;
// target loads `m_data` into eax before the count test and shifts the index in ecx,
// while this build loads `m_data` into ecx after the `js` and shifts in eax.
// FUNCTION: SpinTires.exe 0x008473e0 ?Clear@Container12@exe_ai@@QAEXXZ size=119
// RELOC: 0x37 DIR32 _g_Alloc
// RELOC: 0x40 DIR32 _g_Alloc
void Container12::Clear() {
    Container12* self = this;
    const u32 zero = 0;
    int i = self->m_count - 1;
    if (i >= 0) {
        u32* p = &self->m_data[i].m_flags;
        do {
            p[-1] = zero;
            u32 flags = *p;
            if ((flags & 0x80000000u) == 0) {
                AllocVtbl* vt = *(AllocVtbl**)&g_Alloc;
                vt->m_deallocate(&g_Alloc, (void*)p[-2], (flags & 0x3fffffff) * 4);
            }
            p[-2] = zero;
            *p = 0x80000000;
            --i;
            p -= 3;
        } while (i >= 0);
    }
    self->m_count = zero;
    self->m_last = -1;
}

// ---------------------------------------------------------------------------
// Release one block through the per-thread heap.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00849960 _FUN_00849960 size=35
// RELOC: 0x1 DIR32 _g_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00849960(Block2* block) {
    Heap2* heap = (Heap2*)TlsGetValue(g_TlsIndex);
    heap->m_alloc->Release(block, block->m_size);
}

// ---------------------------------------------------------------------------
// Destroy helper: run the destructor and, when the low flag bit is set,
// hand the storage back to the per-thread allocator.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0084dbe0 ?Destroy@ObjA@exe_ai@@QAEPAU12@I@Z size=49
// RELOC: 0x4 REL32 ?Dtor@ObjA@exe_ai@@QAEXXZ
// RELOC: 0x10 DIR32 _g_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
ObjA* ObjA::Destroy(u32 flags) {
    Dtor();
    if (flags & 1) {
        Heap2* heap = (Heap2*)TlsGetValue(g_TlsIndex);
        heap->m_alloc->Release(this, m_size);
    }
    return this;
}

// ---------------------------------------------------------------------------
// TLS bump-allocated span wrapper family (0x0084..0x0085). A fixed-size bump
// from the per-thread heap seeds a span, a class-specific filler builds its
// elements, the unused tail is handed back to the TLS heap, and any tagged
// span data is released through the global allocator.
// ---------------------------------------------------------------------------

extern "C" u32 g_TlsIndexAI;      // SpinTires.exe 0x00cba834
extern "C" u32 g_AJ_AllocAI;      // SpinTires.exe 0x00c9d034

struct Span20 {
    void* m_data;       // +0x00
    u32 m_04;           // +0x04
    s32 m_size;         // +0x08
    void* m_0C;         // +0x0C
    u32 m_cap;          // +0x10
};
DECOMP_SIZE_ASSERT(Span20, 0x14);

struct AllocVtblAI {
    u8 m_pad00[0x10];   // +0x00..+0x0f
    void (__thiscall* m_free)(void* self, void* p, u32 size);         // +0x10
};
DECOMP_OFFSET_ASSERT(AllocVtblAI, m_free, 0x10);

extern "C" void __cdecl FUN_00856780(void* arg1, Span20* s, void* arg2);

template<int BUMP, int STRIDE>
struct LocalArrayAI {
    void* m_data;       // +0x00
    u32 m_04;           // +0x04
    s32 m_size;         // +0x08
    void* m_0C;         // +0x0C
    u32 m_cap;          // +0x10

    __forceinline LocalArrayAI() {
        m_data = 0;
        m_04 = 0;
        m_size = 0x80000000;
        m_cap = 0x40;
        exe_aj::TlsHeap* h = (exe_aj::TlsHeap*) TlsGetValue(g_TlsIndexAI);
        const int n = (BUMP + 0x7f) & ~0x7f;
        u32 old = h->m_bump;
        u32 end = old + n;
        void* p;
        if ((s32) n <= h->m_limit && end <= h->m_end) {
            h->m_bump = end;
            p = (void*) old;
        } else {
            p = h->Allocate(n);
        }
        m_data = p;
        m_0C = p;
        m_size = 0x80000040;
    }

    static __forceinline void deallocateLocal(void* buf, int cap) {
        exe_aj::TlsHeap* h2 = (exe_aj::TlsHeap*) TlsGetValue(g_TlsIndexAI);
        int n2 = (cap * STRIDE + 0x7f) & ~0x7f;
        int a = (n2 + 0xf) & ~0xf;
        if (n2 <= h2->m_limit) {
            if ((u8*) buf + a == (u8*) h2->m_bump && (void*) h2->m_last != buf) {
                h2->m_bump = (u32) buf;
                return;
            }
        }
        h2->Shrink(buf, a);
    }

    __forceinline ~LocalArrayAI() {
        if (m_0C == m_data) {
            m_04 = 0;
        }
        deallocateLocal(m_0C, (int) m_cap);
        m_04 = 0;
        if ((m_size & 0x80000000) == 0) {
            AllocVtblAI* vt = *(AllocVtblAI**)&g_AJ_AllocAI;
            vt->m_free(&g_AJ_AllocAI, m_data, (m_size & 0x3fffffff) * STRIDE);
        }
    }
};

template<int BUMP, int STRIDE, void (__cdecl* FN)(void*, Span20*, void*)>
static __forceinline void __cdecl TlsSpanWrap(void* arg1, void* arg2) {
    LocalArrayAI<BUMP, STRIDE> s;
    FN(arg1, (Span20*)&s, arg2);
}

// FUNCTION: SpinTires.exe 0x0085ab30 _FUN_0085ab30 size=257
// RELOC: 0x4 DIR32 _g_TlsIndexAI
// RELOC: 0xb DIR32 __imp__TlsGetValue@4
// RELOC: 0x55 REL32 ?Allocate@TlsHeap@exe_aj@@QAEPAXI@Z
// RELOC: 0x79 REL32 _FUN_00856780
// RELOC: 0x90 DIR32 _g_TlsIndexAI
// RELOC: 0xc9 REL32 ?Shrink@TlsHeap@exe_aj@@QAEXPAXI@Z
// RELOC: 0xe2 DIR32 _g_AJ_AllocAI
// RELOC: 0xf7 DIR32 _g_AJ_AllocAI
extern "C" void __cdecl FUN_0085ab30(void* arg1, void* arg2) {
    TlsSpanWrap<0xc00, 48, FUN_00856780>(arg1, arg2);
}

// ---------------------------------------------------------------------------
// Keyed lookup: the low two bits select the direct path (key-1), otherwise the
// key's bits 2..11 index a record and the next free record's id is returned.
// ---------------------------------------------------------------------------

// Residue (67.6%, register/schedule): target spills `key & 3` to a stack slot
// (`sub esp, 8`) and holds the record id in ebp; ours keeps it in ebx with no
// frame. The loop bodies otherwise agree instruction for instruction.
// FUNCTION: SpinTires.exe 0x008531e0 ?Lookup@Find6@exe_ai@@QBEHH@Z size=171
int Find6::Lookup(int key) const {
    int idx = (key >> 2) & 0x3ff;
    int mod = key & 3;
    if (mod != 0) {
        return key - 1;
    }
    int n = m_count - 3;
    n = n < 0 ? 0 : n;
    for (int i = 0; i < n; ++i) {
        if ((m_data[i].m_tag & 0x80) != 0) {
            continue;
        }
        int id = (m_data[i].m_tag << 16) | m_data[i].m_id;
        if ((id >> 2) != idx) {
            continue;
        }
        for (++i; i < n; ++i) {
            if ((m_data[i].m_tag & 0x80) == 0) {
                return (m_data[i].m_tag << 16) | m_data[i].m_id;
            }
        }
    }
    return -1;
}

} // namespace exe_ai

// ---------------------------------------------------------------------------
// Bodies whose ABI is not recoverable (empty functions, constant returns).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00853450 _FUN_00853450 size=1
extern "C" void FUN_00853450() {
}

// FUNCTION: SpinTires.exe 0x00853560 _FUN_00853560 size=1
extern "C" void FUN_00853560() {
}

// FUNCTION: SpinTires.exe 0x00853770 _FUN_00853770 size=3
extern "C" int FUN_00853770() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00853780 _FUN_00853780 size=1
extern "C" void FUN_00853780() {
}

// FUNCTION: SpinTires.exe 0x00853790 _FUN_00853790 size=1
extern "C" void FUN_00853790() {
}

// FUNCTION: SpinTires.exe 0x00853aa0 _FUN_00853aa0 size=3
extern "C" int FUN_00853aa0() {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00853ab0 _FUN_00853ab0 size=1
extern "C" void FUN_00853ab0() {
}

// FUNCTION: SpinTires.exe 0x00853ac0 _FUN_00853ac0 size=1
extern "C" void FUN_00853ac0() {
}

// ---------------------------------------------------------------------------
// Shared float math helpers (duplicated at 0x0085b1xx and 0x0085cbxx).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0085b1b0 _FUN_0085b1b0 size=18
extern "C" float FUN_0085b1b0(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x0085b1d0 _FUN_0085b1d0 size=30
extern "C" float FUN_0085b1d0(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x0085b450 _FUN_0085b450 size=15
extern "C" float FUN_0085b450(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x0085cb90 _FUN_0085cb90 size=18
extern "C" float FUN_0085cb90(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x0085cbb0 _FUN_0085cbb0 size=30
extern "C" float FUN_0085cbb0(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x0085cbd0 _FUN_0085cbd0 size=15
extern "C" float FUN_0085cbd0(float x) {
    return fabsf(x);
}

// ---------------------------------------------------------------------------
// Field getters: first argument is a pointer to a record, result is the
// dword at +0x40.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00853ad0 _FUN_00853ad0 size=8
extern "C" int FUN_00853ad0(const int* record) {
    return record[0x10];
}

// FUNCTION: SpinTires.exe 0x008543b0 _FUN_008543b0 size=8
extern "C" int FUN_008543b0(const int* record) {
    return record[0x10];
}

// ---------------------------------------------------------------------------
// Not annotated (documented evidence only).
//
// LTCG custom-register ABI (inputs live in registers no standard C++ ABI can
// express in single-TU .obj mode - eax/ebx/esi/edi read before write):
//   0x00853140  7B   max/min of eax and ecx: `cmpl %eax,%ecx; jle; mov %ecx,%eax`
//   0x0085cbf0  7B   min of eax and ecx: `cmpl %eax,%ecx; jge; mov %ecx,%eax`
//   0x0085cbe0  8B   reads eax as the record pointer, returns bit 31 of [eax]
//   0x0085b460 53B   dot product with lhs in eax, rhs in ecx (`fmuls (%eax)`)
//   0x00853400 47B   callee takes its object in ecx but is caller-clean:
//                    `add $0x10,%esp` after `call 0x0085b030` - a mixed
//                    convention that __thiscall (callee-clean) cannot express.
//
// FUCOMI + FCMOV select (never emitted by MSVC 9.0 SP1 from C++ source):
//   0x00853100 23B   `fucomi %st(1),%st; fcmovnb %st(1),%st`
//   0x00853120 23B   `fucomi %st(1),%st; fcmovb %st(1),%st`
//   0x0085b430 23B   `fucomi %st(1),%st; fcmovb %st(1),%st`
//   0x0085cb70 23B   `fucomi %st(1),%st; fcmovb %st(1),%st`
//
// Register/schedule residue (same instructions, different allocation):
//   0x00853190  71B  ?FindFirst@Find6 - 86.0%: target loads `m_data` after the
//                    loop-entry test; ours hoists it above `dec/and`.
//   0x008531e0 171B  ?Lookup@Find6 - 67.6%: target spills `key & 3` and uses
//                    ebp for the record id; ours keeps it in ebx frameless.
//   0x00847360 115B  ?Clear@Container32 - 90.5%: target loads `m_data` into
//                    eax before `push edi` and shifts `i` in ecx; ours loads
//                    it into ecx after `js` and shifts in eax. Body identical.
//
// x87 spill schedule with no recoverable source shape (see the diffs):
//   0x0085b3b0 56B, 0x0085b3f0 58B  (each leaves 6 x87 loads / 4 stores over a
//   2-float source; no natural source spelling reproduces the three spills).
//
// Large whole-program blobs (containers, TLS heap traffic, 1.2-34 KB each)
// left unannotated: 0x00840870, 0x00845400, 0x00846190, 0x00846f40,
// 0x00847010, 0x00847140, 0x00847250, 0x00847480, 0x008475e0,
// 0x00847760, 0x008492c0, 0x008499d0, 0x0084b980, 0x0084d4d0, 0x0084dc20,
// 0x0084dd20, 0x00851240, 0x008518f0, 0x00851a60, 0x00851b70, 0x00852210,
// 0x00852eb0, 0x00852fb0, 0x008532a0, 0x00853b50,
// 0x00854420, 0x00855600, 0x00856780, 0x00857340, 0x008584c0,
// 0x0085ac40, 0x0085ad50, 0x0085aeb0, 0x0085b030, 0x0085b1f0, 0x0085b4a0,
// 0x0085b940, 0x0085bc40, 0x0085c4f0, 0x0085cc00, 0x0085cc70, 0x0085ccb0,
// 0x0085cdb0. All ~20 TLS span wrappers in 0x0084..0x0085 share the skeleton
// reconstructed at 0x0085ab30 (60.2%, LTCG register-allocation wall); they
// differ only in bump size, stride and filler callee.
// Big-body twins of 0x0085ab30 (257 B, same LTCG-ABI wall): 0x00847140,
// 0x00847250, 0x00851a60, 0x0085ac40. First differing instruction at +0:
// target `push ebx; mov [0xbeb1e0], ebx` vs base `push esi; push eax`.
// ---------------------------------------------------------------------------
