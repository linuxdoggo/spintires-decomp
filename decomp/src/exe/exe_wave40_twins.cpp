// Mid-band shape twins of already-verified template families (0x00580000..0x0067ffff).
// Every RELOC symbol and immediate is derived from the target's own instruction stream.

#include "decomp_macros.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

extern "C" unsigned long g_W_cba834;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern "C" u32 g_exe_00c9d034[];
extern "C" void __cdecl FUN_00597460(void*, void*, int);
extern "C" void __cdecl FUN_00595090(void*, void*);
extern "C" void __cdecl FUN_00595010(void*, void*);
extern "C" void __stdcall FUN_005b80c0(u32);
extern "C" u32* __cdecl FUN_005dd7e0();

struct W30_Elem12 { u8 m_a[12]; };
struct W30_Vec12_B { W30_Elem12* m_data; int m_size; u32 m_cap; W30_Elem12* Push(); };
DECOMP_OFFSET_ASSERT(W30_Vec12_B, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_Vec12_B, m_cap, 0x08);
W30_Elem12* W30_Vec12_B::Push() {
    if (m_size == (int)(m_cap & 0x3fffffff)) {
        FUN_00597460(&g_exe_00c9d034, this, 12);
    }
    W30_Elem12* result = &m_data[m_size];
    ++m_size;
    return result;
}

struct W30_PushSlot_B { u8* m_first; int m_count; u32 m_cap; u8* F(); };
DECOMP_OFFSET_ASSERT(W30_PushSlot_B, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushSlot_B, m_cap, 0x08);
u8* W30_PushSlot_B::F() {
    if (m_count == (int)(m_cap & 0x3fffffff)) {
        FUN_00597460(&g_exe_00c9d034, this, 16);
    }
    u8* p = m_first + m_count * 16;
    ++m_count;
    return p;
}

struct SecondSlot_B { void* Method(int); };
struct W39_Byte1 { char b; };
struct W39_ShrinkBlock { u8 m_pad00[8]; int m_limit; unsigned m_cursor; unsigned m_end; void ShrinkHook(void*, int); };
DECOMP_OFFSET_ASSERT(W39_ShrinkBlock, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W39_ShrinkBlock, m_cursor, 0x0c);
DECOMP_OFFSET_ASSERT(W39_ShrinkBlock, m_end, 0x10);
extern "C" unsigned long g_AH_Tls;
extern "C" unsigned long g_AW_TlsIndex;
extern "C" unsigned long __g_AS_TlsIndex;
extern "C" u32 g_AG_00C9D034[];

struct W30_AfTlsArena_B { u8 m_pad00[8]; u32 m_limit; u32 m_cur; u32 m_end; u32 m_guard; };
DECOMP_OFFSET_ASSERT(W30_AfTlsArena_B, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena_B, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena_B, m_guard, 0x14);
struct W30_Alloc2_B {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, u32);
    virtual void Slot3();
    virtual void Deallocate(void* p, u32 size);
};
namespace exe_q_b { struct TlsAllocHelper { void Alloc(void* p, u32 n); }; }
struct AfDestruct143_B { void* m_data; u32 m_count; u32 m_capacity; void* m_tail; u32 m_n; void Destroy(); };
DECOMP_OFFSET_ASSERT(AfDestruct143_B, m_n, 0x10);

struct TlsHeap_B { u8 m_pad00[8]; s32 m_limit; u32 m_bump; u32 m_end; u32 m_last; void Shrink(void*, u32); };
DECOMP_OFFSET_ASSERT(TlsHeap_B, m_bump, 0x0c);
DECOMP_OFFSET_ASSERT(TlsHeap_B, m_last, 0x14);

struct AsAllocVtbl_B { u8 m_pad00[0x08]; void (__thiscall* m_release)(void*, void*, u32); };
DECOMP_OFFSET_ASSERT(AsAllocVtbl_B, m_release, 0x08);
struct AsAllocObj_B { AsAllocVtbl_B* m_vtable; };
struct AsHeapHeader_B { u8 m_pad00[0x2c]; AsAllocObj_B* m_alloc; };
DECOMP_OFFSET_ASSERT(AsHeapHeader_B, m_alloc, 0x2c);

struct AgRelVec16_B { void* m_data; u32 m_count; u32 m_cap; };
struct AgRelVec4_B { void* m_data; u32 m_count; u32 m_cap; };

struct AoPoolAlloc_B { virtual void* Slot0(u32); virtual void* Slot1(u32); };
extern "C" u32 g_Ao_PoolAlloc_c9d034[];
template<int SIZE, int STRIDE, int OFF, int TAG>
struct AoPoolRefill_B { static void __fastcall Refill(void** holder); };
template<int SIZE, int STRIDE, int OFF, int TAG>
__forceinline void __fastcall AoPoolRefill_B<SIZE, STRIDE, OFF, TAG>::Refill(void** holder) {
    u32* prev = 0;
    u8* chunk = (u8*)((AoPoolAlloc_B*)g_Ao_PoolAlloc_c9d034)->Slot1(SIZE);
    if (chunk != 0) {
        u32* tail = 0;
        int k = 31;
        u32* cur = (u32*)(chunk + OFF - STRIDE);
        do {
            *cur = (u32)prev;
            tail = cur;
            prev = cur;
            --k;
            cur -= STRIDE / 4;
        } while (k >= 0);
        *(u32**)(chunk + OFF) = tail;
        *(u32*)(chunk + OFF + 0xC) = 0;
        *(u32*)(chunk + OFF + 4) = 0;
        *(u32**)(chunk + OFF + 8) = (u32*)*holder;
        *holder = chunk;
        void* old = *(void**)(chunk + OFF + 8);
        if (old != 0) *(u32**)((u8*)old + OFF + 4) = (u32*)chunk;
    }
}

struct SpliceNode_B { u8 m_pad[0xc04]; SpliceNode_B* m_prev; SpliceNode_B* m_next; };
DECOMP_OFFSET_ASSERT(SpliceNode_B, m_prev, 0xc04);
DECOMP_OFFSET_ASSERT(SpliceNode_B, m_next, 0xc08);
struct SpliceLoopClear_B { SpliceNode_B* m_head; u32 m_d4; u32 m_d8; void Drain(); };
void SpliceLoopClear_B::Drain() {
    while (m_head != 0) {
        SpliceNode_B* n = m_head;
        if (n->m_prev != 0) n->m_prev->m_next = n->m_next;
        else m_head = n->m_next;
        if (n->m_next != 0) n->m_next->m_prev = n->m_prev;
        ((W30_Alloc2_B*)g_exe_00c9d034)->Slot2(n, 0xc10);
    }
    m_d4 = 0;
    m_d8 = 0;
}

struct W31_SpliceNode_B { u8 m_pad[0xa04]; W31_SpliceNode_B* m_prev; W31_SpliceNode_B* m_next; };
DECOMP_OFFSET_ASSERT(W31_SpliceNode_B, m_prev, 0xa04);
DECOMP_OFFSET_ASSERT(W31_SpliceNode_B, m_next, 0xa08);
struct W31_SpliceLoopClear_B { W31_SpliceNode_B* m_head; u32 m_d4; u32 m_d8; void Drain(); };
void W31_SpliceLoopClear_B::Drain() {
    while (m_head != 0) {
        W31_SpliceNode_B* n = m_head;
        if (n->m_prev != 0) n->m_prev->m_next = n->m_next;
        else m_head = n->m_next;
        if (n->m_next != 0) n->m_next->m_prev = n->m_prev;
        ((W30_Alloc2_B*)g_exe_00c9d034)->Slot2(n, 0xa10);
    }
    m_d4 = 0;
    m_d8 = 0;
}
// FUNCTION: SpinTires.exe 0x00595d80 _FUN_00595D80 size=30
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x16 REL32 _FUN_00595090
extern "C" void __cdecl FUN_00595D80(void* arg) {
    char* heap = static_cast<char*>(TlsGetValue(g_W_cba834));
    FUN_00595090(*reinterpret_cast<void**>(heap + 0x2c), arg);
}

// FUNCTION: SpinTires.exe 0x005b32b0 _FUN_005B32B0 size=30
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x16 REL32 _FUN_00595090
extern "C" void __cdecl FUN_005B32B0(void* arg) {
    char* heap = static_cast<char*>(TlsGetValue(g_W_cba834));
    FUN_00595090(*reinterpret_cast<void**>(heap + 0x2c), arg);
}

// FUNCTION: SpinTires.exe 0x005b7980 _FUN_005B7980 size=30
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x16 REL32 _FUN_00595010
extern "C" void __cdecl FUN_005B7980(void* arg) {
    char* heap = static_cast<char*>(TlsGetValue(g_W_cba834));
    FUN_00595010(*reinterpret_cast<void**>(heap + 0x2c), arg);
}

// FUNCTION: SpinTires.exe 0x0059db90 ?Push@W30_Vec12_B@@QAEPAUW30_Elem12@@XZ size=49
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _FUN_00597460

// FUNCTION: SpinTires.exe 0x005de5f0 ?F@W30_PushSlot_B@@QAEPAEXZ size=48
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _FUN_00597460

// FUNCTION: SpinTires.exe 0x005b41d0 ?Destroy@AfDestruct143_B@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_W_cba834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@TlsAllocHelper@exe_q_b@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_exe_00c9d034
// RELOC: 0x7d DIR32 _g_exe_00c9d034
void AfDestruct143_B::Destroy() {
    void* p = m_tail;
    if (p == m_data) { m_count = 0; }
    u32 n = m_n;
    W30_AfTlsArena_B* a = (W30_AfTlsArena_B*)TlsGetValue(g_W_cba834);
    u32 bytes = (n * 4 + 0x7f) & ~0x7fu;
    u32 aligned = (bytes + 0xf) & ~0xfu;
    if ((s32)bytes <= (s32)a->m_limit && (u32)p + aligned == a->m_cur && a->m_guard != (u32)p) {
        a->m_cur = (u32)p;
    } else {
        ((exe_q_b::TlsAllocHelper*)a)->Alloc(p, aligned);
    }
    m_count = 0;
    u32 cap = m_capacity;
    u32 own = 0x80000000u;
    if (!(cap & own)) {
        ((W30_Alloc2_B*)g_exe_00c9d034)->Deallocate(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_capacity = own;
    m_data = 0;
}

// FUNCTION: SpinTires.exe 0x005c5b40 @FUN_005C5B40@4 size=24
// RELOC: 0xf REL32 _FUN_005b80c0
extern "C" u32 __fastcall FUN_005C5B40(u32 x) {
    union { u32 v; u8 b; } u;
    u.b = 0;
    FUN_005b80c0(u.v);
    return x;
}

// FUNCTION: SpinTires.exe 0x005c7e70 _FUN_005C7E70 size=34
// RELOC: 0x12 REL32 _FUN_00595930
// RELOC: 0x1b REL32 _FUN_00595930
extern "C" void __cdecl FUN_005C7E70(void* p, int a) {
    if (p) {
        ((SecondSlot_B*)p)->Method(a);
        ((SecondSlot_B*)((u8*)p + 4))->Method(a);
    }
}

// FUNCTION: SpinTires.exe 0x005df220 ?Get@PoolGet_B@@QAEPAIXZ size=53
// RELOC: 0x10 REL32 _FUN_005dd7e0
struct PoolGet_B { u32* m_ptr; u32* Get(); };
u32* PoolGet_B::Get() {
    u32* holder = m_ptr;
    if (holder == 0 || ((u32*)((u8*)holder + 0xc00))[0] == 0) {
        holder = FUN_005dd7e0();
    }
    if (holder != 0) {
        u32** link = (u32**)((u8*)holder + 0xc00);
        u32* node = *link;
        *link = (u32*)node[0];
        ((u32**)node)[0x14] = holder;
        ++*((s32*)((u8*)holder + 0xc0c));
        return node;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x005e4990 _FUN_005E4990 size=37
// RELOC: 0x1c REL32 _FUN_005dfad0
extern "C" void __cdecl FUN_005dfad0(void*, int, int, W39_Byte1);
extern "C" void __cdecl FUN_005E4990(void* a, int n) {
    W39_Byte1 s;
    s.b = 0;
    if (n > 1) FUN_005dfad0(a, 0, n - 1, s);
}

// FUNCTION: SpinTires.exe 0x005e50f0 _FUN_005E50F0 size=37
// RELOC: 0x1c REL32 _FUN_005dfd70
extern "C" void __cdecl FUN_005dfd70(void*, int, int, W39_Byte1);
extern "C" void __cdecl FUN_005E50F0(void* a, int n) {
    W39_Byte1 s;
    s.b = 0;
    if (n > 1) FUN_005dfd70(a, 0, n - 1, s);
}

// FUNCTION: SpinTires.exe 0x005e5800 _FUN_005E5800 size=37
// RELOC: 0x1c REL32 _FUN_005dfe80
extern "C" void __cdecl FUN_005dfe80(void*, int, int, W39_Byte1);
extern "C" void __cdecl FUN_005E5800(void* a, int n) {
    W39_Byte1 s;
    s.b = 0;
    if (n > 1) FUN_005dfe80(a, 0, n - 1, s);
}

// FUNCTION: SpinTires.exe 0x0064d220 _FUN_0064D220 size=72
// RELOC: 0x1 DIR32 _g_AH_Tls
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x43 REL32 ?ShrinkHook@W39_ShrinkBlock@@QAEXPAXH@Z
extern "C" void __cdecl FUN_0064D220(void* p, int n) {
    W39_ShrinkBlock* tb = (W39_ShrinkBlock*)TlsGetValue(g_AH_Tls);
    int size = (n * 48 + 0x7f) & 0xffffff80;
    int aligned = (size + 0xf) & 0xfffffff0;
    if (size > tb->m_limit || (u8*)p + aligned != (u8*)tb->m_cursor
        || *(unsigned*)((u8*)tb + 0x14) == (unsigned)p) {
        tb->ShrinkHook(p, aligned);
        return;
    }
    tb->m_cursor = (unsigned)p;
}

// FUNCTION: SpinTires.exe 0x00662ab0 _FUN_00662AB0 size=72
// RELOC: 0x1 DIR32 _g_AH_Tls
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x43 REL32 ?ShrinkHook@W39_ShrinkBlock@@QAEXPAXH@Z
extern "C" void __cdecl FUN_00662AB0(void* p, int n) {
    W39_ShrinkBlock* tb = (W39_ShrinkBlock*)TlsGetValue(g_AH_Tls);
    int size = (n * 48 + 0x7f) & 0xffffff80;
    int aligned = (size + 0xf) & 0xfffffff0;
    if (size > tb->m_limit || (u8*)p + aligned != (u8*)tb->m_cursor
        || *(unsigned*)((u8*)tb + 0x14) == (unsigned)p) {
        tb->ShrinkHook(p, aligned);
        return;
    }
    tb->m_cursor = (unsigned)p;
}

// FUNCTION: SpinTires.exe 0x00662540 _FUN_00662540 size=69
// RELOC: 0x1 DIR32 _g_AH_Tls
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x40 REL32 ?Shrink@TlsHeap_B@@QAEXPAXI@Z
extern "C" void __cdecl FUN_00662540(void* p, int count) {
    TlsHeap_B* h = (TlsHeap_B*)TlsGetValue(g_AH_Tls);
    u32 n = (count * 16 + 0x7f) & ~0x7f;
    u32 a = (n + 0xf) & ~0xf;
    if ((s32)n > h->m_limit || (u32)p + a != h->m_bump || h->m_last == (u32)p) {
        h->Shrink(p, a);
        return;
    }
    h->m_bump = (u32)p;
}

// FUNCTION: SpinTires.exe 0x00662f70 _FUN_00662F70 size=67
// RELOC: 0x1 DIR32 _g_AW_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x3e REL32 ?ShrinkHook@W39_ShrinkBlock@@QAEXPAXH@Z
extern "C" void __cdecl FUN_00662F70(void* p, int n) {
    W39_ShrinkBlock* tb = (W39_ShrinkBlock*)TlsGetValue(g_AW_TlsIndex);
    int size = (n * 2 + 0x7f) & 0xffffff80;
    int aligned = (size + 0xf) & 0xfffffff0;
    if (size > tb->m_limit || (u8*)p + aligned != (u8*)tb->m_cursor
        || *(unsigned*)((u8*)tb + 0x14) == (unsigned)p) {
        tb->ShrinkHook(p, aligned);
        return;
    }
    tb->m_cursor = (unsigned)p;
}

// FUNCTION: SpinTires.exe 0x0059f360 _FUN_0059F360 size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
extern "C" void __cdecl FUN_0059F360(AgRelVec4_B* self) {
    self->m_count = 0;
    u32 cap = self->m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_Alloc2_B*)g_exe_00c9d034)->Deallocate(self->m_data, (cap & 0x3fffffffu) * 4);
    }
    self->m_data = 0; self->m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005b71c0 _FUN_005B71C0 size=36
// RELOC: 0xa DIR32 __g_AS_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005B71C0(void* p) {
    if (p) {
        AsHeapHeader_B* heap = (AsHeapHeader_B*)TlsGetValue(__g_AS_TlsIndex);
        AsAllocObj_B* alloc = heap->m_alloc;
        alloc->m_vtable->m_release(alloc, p, 0x1c);
    }
}

// FUNCTION: SpinTires.exe 0x005c87e0 _FUN_005C87E0 size=62
// RELOC: 0x15 DIR32 _g_AG_00C9D034
// RELOC: 0x29 DIR32 _g_AG_00C9D034
extern "C" void __cdecl FUN_005C87E0(AgRelVec16_B* v) {
    u32 cap = v->m_cap;
    v->m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((W30_Alloc2_B*)g_AG_00C9D034)->Deallocate(v->m_data, (cap & 0x3fffffffu) * 16);
    }
    v->m_data = 0;
    v->m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005dd770 @FUN_005DD770@4 size=110
// RELOC: 0x1 DIR32 _g_Ao_PoolAlloc_c9d034
// RELOC: 0x12 DIR32 _g_Ao_PoolAlloc_c9d034
extern "C" void __fastcall FUN_005DD770(void** holder) {
    AoPoolRefill_B<0xa10, 0x50, 0xa00, 0>::Refill(holder);
}

// FUNCTION: SpinTires.exe 0x005df260 ?Drain@W31_SpliceLoopClear_B@@QAEXXZ size=106
// RELOC: 0x4f DIR32 _g_exe_00c9d034
// RELOC: 0x57 DIR32 _g_exe_00c9d034

// FUNCTION: SpinTires.exe 0x005df2d0 ?Drain@SpliceLoopClear_B@@QAEXXZ size=106
// RELOC: 0x4f DIR32 _g_exe_00c9d034
// RELOC: 0x57 DIR32 _g_exe_00c9d034

// FUNCTION: SpinTires.exe 0x005bb570 _FUN_005BB570 size=203
#include <intrin.h>
extern "C" s32 __cdecl FUN_005BB570(s32 n) {
    if (n <= 0x10) return 0x1;
    if (n <= 0x20) return 0x2;
    if (n <= 0x30) return 0x3;
    if (n <= 0x40) return 0x4;
    if (n <= 0x60) return 0x5;
    if (n <= 0x80) return 0x6;
    if (n <= 0xa0) return 0x7;
    if (n <= 0xc0) return 0x8;
    if (n <= 0x100) return 0x9;
    if (n <= 0x140) return 0xa;
    if (n <= 0x200) return 0xb;
    if (n <= 0x280) return 0xc;
    if (n <= 0x400) return 0xd;
    if (n <= 0x800) return 0xe;
    if (n <= 0x1000) return 0xf;
    if (n <= 0x2000) return 0x10;
    __debugbreak();
    __assume(0);
}

// FUNCTION: SpinTires.exe 0x005db710 _FUN_005DB710 size=152
struct __declspec(align(16)) Vec3Align_B { float m_x; float m_y; float m_z; };
DECOMP_OFFSET_ASSERT(Vec3Align_B, m_z, 0x08);
extern "C" void __cdecl FUN_005DB710(float* out, const Vec3Align_B* a, const Vec3Align_B* b, const Vec3Align_B* c) {
    Vec3Align_B u;
    u.m_x = b->m_x - a->m_x;
    u.m_y = b->m_y - a->m_y;
    u.m_z = b->m_z - a->m_z;
    Vec3Align_B v;
    v.m_x = c->m_x - a->m_x;
    v.m_y = c->m_y - a->m_y;
    v.m_z = c->m_z - a->m_z;
    out[0] = u.m_y * v.m_z - u.m_z * v.m_y;
    out[1] = u.m_z * v.m_x - u.m_x * v.m_z;
    out[2] = u.m_x * v.m_y - u.m_y * v.m_x;
    out[3] = 0.0f;
}

