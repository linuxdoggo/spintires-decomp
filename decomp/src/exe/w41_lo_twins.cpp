// Wave 41 low-band exact twins (VA 0x00400000..0x007fffff).
// Every RELOC offset and symbol is derived from the target instruction stream.

#include "decomp_macros.h"
#include <math.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

// --- 0x0059ed80 (19 B) twin of 0x0064b340 ---
struct W41_59ed80_Inner { void F(); };
struct W41_59ed80 {
    u32 m_vtbl;         // +0x00
    u32 m_pad;          // +0x04
    W41_59ed80_Inner m_in; // +0x08
    void F();
};
DECOMP_OFFSET_ASSERT(W41_59ed80, m_in, 8);
extern "C" u32 g_W41_59ed80_Vtbl[];
// FUNCTION: SpinTires.exe 0x0059ed80 ?F@W41_59ed80@@QAEXXZ size=19
// RELOC: 0x7 REL32 ?F@W41_59ed80_Inner@@QAEXXZ
// RELOC: 0xd DIR32 _g_W41_59ed80_Vtbl
void W41_59ed80::F() {
    m_in.F();
    m_vtbl = (u32)g_W41_59ed80_Vtbl;
}

// --- DynArrYJ destroy template (57 B), twin of 0x00526670 ---
struct FreeCtx40_Vt {
    u8 m_pad[0x10];
    void (__thiscall* m_free)(void*, void*, u32);
};
DECOMP_OFFSET_ASSERT(FreeCtx40_Vt, m_free, 0x10);
struct FreeCtx40 { FreeCtx40_Vt* m_vt; };

#define W41_DYNARR_DEFINE(Cls, Scale)                                        \
    struct Cls {                                                             \
        void* m_data;                                                        \
        s32 m_size;                                                          \
        u32 m_cap;                                                           \
        void destroy(FreeCtx40* ctx);                                        \
    };                                                                       \
    void Cls::destroy(FreeCtx40* ctx) {                                      \
        u32 cap = m_cap; m_size = 0;                                         \
        if ((cap & 0x80000000u) == 0) {                                      \
            ctx->m_vt->m_free(ctx, m_data, (cap & 0x3fffffffu) * (Scale));   \
        }                                                                    \
        m_data = 0;                                                          \
        m_cap = 0x80000000u;                                                 \
    }
// FUNCTION: SpinTires.exe 0x0059f690 ?destroy@W41_59f690@@QAEXPAUFreeCtx40@@@Z size=57
W41_DYNARR_DEFINE(W41_59f690, 16)
// FUNCTION: SpinTires.exe 0x00760450 ?destroy@W41_760450@@QAEXPAUFreeCtx40@@@Z size=57
W41_DYNARR_DEFINE(W41_760450, 16)

// --- EXEQ_VEC_PUSHPTR template (48 B), twin of 0x006154d0 ---
extern "C" void __cdecl FUN_00597460(void*, void*, int);
#define W41_PUSHPTR_DEFINE(Cls, Stride)                                      \
    struct Cls {                                                             \
        void* m_data;                                                        \
        s32 m_count;                                                         \
        u32 m_cap;                                                           \
        void* Push(void* pool);                                              \
    };                                                                       \
    void* Cls::Push(void* pool) {                                            \
        u32 cap = m_cap & 0x3fffffff;                                        \
        if (m_count == (int)cap) {                                           \
            FUN_00597460(pool, this, (Stride));                              \
        }                                                                    \
        char* slot = (char*)m_data + m_count * (Stride);                     \
        ++m_count;                                                           \
        return slot;                                                         \
    }
// FUNCTION: SpinTires.exe 0x005a1aa0 ?Push@W41_5a1aa0@@QAEPAXPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
W41_PUSHPTR_DEFINE(W41_5a1aa0, 8)

// --- 0x005a3800 (21 B) twin of 0x00a20640 ---
extern "C" int __cdecl PHYSFS_mount(const char*, int, int);
// FUNCTION: SpinTires.exe 0x005a3800 _PHYSFS_addToSearchPath size=21
// RELOC: 0xd REL32 __imp__strtoul
extern "C" int __cdecl PHYSFS_addToSearchPath(const char* dir, int append) {
    return PHYSFS_mount(dir, 0, append);
}

// --- EXEQ_VEC_RELEASE template, twin of 0x006168c0 / 0x00618310 / 0x00616a50 / 0x00616a10 ---
struct VecAllocPool {
    virtual void Slot0();
    virtual void Slot1(void*);
    virtual void Slot2(void*, int);
    virtual void Slot3(void*, int);
    virtual void Free(void*, int);
};
#define W41_VEC_RELEASE_DEFINE(Cls, ElemSize)                                \
    struct Cls {                                                             \
        void* m_data;                                                        \
        s32 m_count;                                                         \
        u32 m_cap;                                                           \
        void Release(void* pool);                                            \
    };                                                                       \
    void Cls::Release(void* pool) {                                          \
        u32 cap = m_cap;                                                     \
        m_count = 0;                                                         \
        if (cap & 0x80000000u) {                                             \
            m_data = 0;                                                      \
            m_cap = 0x80000000u;                                             \
            return;                                                          \
        }                                                                    \
        ((VecAllocPool*)pool)->Free(m_data, (cap & 0x3fffffffu) * (ElemSize)); \
        m_data = 0;                                                          \
        m_cap = 0x80000000u;                                                 \
    }
// FUNCTION: SpinTires.exe 0x005b3b90 ?Release@W41_5b3b90@@QAEXPAX@Z size=60
W41_VEC_RELEASE_DEFINE(W41_5b3b90, 8)
// FUNCTION: SpinTires.exe 0x005b6810 ?Release@W41_5b6810@@QAEXPAX@Z size=61
W41_VEC_RELEASE_DEFINE(W41_5b6810, 20)
// FUNCTION: SpinTires.exe 0x007756d0 ?Release@W41_7756d0@@QAEXPAX@Z size=57
W41_VEC_RELEASE_DEFINE(W41_7756d0, 112)
// FUNCTION: SpinTires.exe 0x007bb5b0 ?Release@W41_7bb5b0@@QAEXPAX@Z size=57
W41_VEC_RELEASE_DEFINE(W41_7bb5b0, 64)

// --- 0x005b64d0 (22 B) twin of 0x00526380 ---
extern "C" void __fastcall FUN_005953e0(void*);
struct W41_5b64d0 { void* m_p; void Clear(); };
// FUNCTION: SpinTires.exe 0x005b64d0 ?Clear@W41_5b64d0@@QAEXXZ size=22
// RELOC: 0xa REL32 FUN_005953e0
void W41_5b64d0::Clear() {
    void* p = m_p;
    if (p) FUN_005953e0(p);
    m_p = 0;
}

// --- 0x00779f10 (72 B) twin of 0x00982c70 ---
extern "C" u32 g_AS_TlsIndex;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
struct W41_779f10_Block {
    u8 m_pad00[8];
    int m_limit;
    unsigned m_cursor;
    unsigned m_end;
    void ShrinkHook(void*, int);
};
DECOMP_OFFSET_ASSERT(W41_779f10_Block, m_limit, 8);
// FUNCTION: SpinTires.exe 0x00779f10 ?Shrink80@@YAXPAXH@Z size=72
// RELOC: 0x1 DIR32 _g_AS_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x43 REL32 ?ShrinkHook@W41_779f10_Block@@QAEXPAXH@Z
void Shrink80(void* p, int n) {
    W41_779f10_Block* tb = (W41_779f10_Block*)TlsGetValue(g_AS_TlsIndex);
    int size = (n * 80 + 0x7f) & 0xffffff80;
    int aligned = (size + 0xf) & 0xfffffff0;
    if (size > tb->m_limit || (u8*)p + aligned != (u8*)tb->m_cursor
        || *(unsigned*)((u8*)tb + 0x14) == (unsigned)p) {
        tb->ShrinkHook(p, aligned);
        return;
    }
    tb->m_cursor = (unsigned)p;
}

// --- 0x007bb700 (60 B) twin of 0x00827500 ---
struct W41_AllocatorVt {
    u8 m_pad[0x10];
    void (__thiscall* m_free)(void*, void*, u32);
};
DECOMP_OFFSET_ASSERT(W41_AllocatorVt, m_free, 0x10);
struct W41_Allocator { W41_AllocatorVt* m_vptr; };
struct W41_7bb700 {
    void* m_data;
    u32 m_count;
    u32 m8;
    void Rel(W41_Allocator* a);
};
DECOMP_OFFSET_ASSERT(W41_7bb700, m8, 8);
// FUNCTION: SpinTires.exe 0x007bb700 ?Rel@W41_7bb700@@QAEXPAUW41_Allocator@@@Z size=60
void W41_7bb700::Rel(W41_Allocator* a) {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        u32 size = (m8 & 0x3fffffff) * 0x50;
        a->m_vptr->m_free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// --- 0x007bf3c0 (18 B) twin of 0x005a3da0 ---
// FUNCTION: SpinTires.exe 0x007bf3c0 ?Sqrt@@YAMM@Z size=18
// RELOC: 0x5 REL32 _CIsqrt
float Sqrt(float x) { x = sqrtf(x); return x; }

// --- 0x007c63c0 (71 B) twin of 0x007ef890 ---
extern "C" u32 g_ExeAf_00C9D034;
struct AfAllocObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Dealloc(void*, u32);
};
struct AfAllocVtbl {
    u8 m_pad[0x10];
    void (AfAllocObj::*m_dealloc)(void*, u32);
};
DECOMP_OFFSET_ASSERT(AfAllocVtbl, m_dealloc, 0x10);
#define W41_AF_DEALLOC(p, sz) \
    do { \
        void (AfAllocObj::*fn)(void*, u32) = ((AfAllocVtbl*)*(void**)&g_ExeAf_00C9D034)->m_dealloc; \
        (((AfAllocObj*)&g_ExeAf_00C9D034)->*fn)(p, sz); \
    } while (0)
struct W41_7c63c0 {
    void* m_vt;
    u8 m_pad04[4];
    void* m_data;
    u32 m_count;
    u32 m_capacity;
    void Release();
};
DECOMP_OFFSET_ASSERT(W41_7c63c0, m_capacity, 0x10);
// FUNCTION: SpinTires.exe 0x007c63c0 ?Release@W41_7c63c0@@QAEXXZ size=71
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2b DIR32 _g_ExeAf_00C9D034
void W41_7c63c0::Release() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        W41_AF_DEALLOC(m_data, (cap & 0x3fffffffu) * 8u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
    m_vt = (void*)0xbece58;
}

// --- 0x00631840 / 0x0063abb0 (93 B each) twin of 0x0088dcc0 ---
struct AkAllocVtbl {
    u8 m_pad[0x10];
    void (__thiscall* m_free)(void*, void*, unsigned);
};
DECOMP_OFFSET_ASSERT(AkAllocVtbl, m_free, 0x10);
struct AkAlloc { AkAllocVtbl* m_vtbl; };
extern "C" AkAlloc g_AK_Alloc_00c9d034;
struct AkSub {
    void* m_data;   // +0x00
    s32 m_count;    // +0x04
    u32 m_cap;      // +0x08
};
DECOMP_OFFSET_ASSERT(AkSub, m_cap, 0x08);
template <unsigned ElemBytes> __forceinline void W41_AkClearSubs8(AkSub* base, s32 count) {
    s32 zero = 0;
    for (s32 i = count - 1; i >= zero; --i) {
        AkSub* s = &base[i];
        s->m_count = zero;
        if (!(s->m_cap & 0x80000000u)) {
            g_AK_Alloc_00c9d034.m_vtbl->m_free(&g_AK_Alloc_00c9d034, s->m_data,
                (s->m_cap & 0x3fffffffu) * ElemBytes);
        }
        s->m_data = (void*)zero;
        s->m_cap = 0x80000000u;
    }
}
// FUNCTION: SpinTires.exe 0x00631840 _W41_AkClearSubs_631840 size=93
// RELOC: 0x39 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x42 DIR32 _g_AK_Alloc_00c9d034
extern "C" void __cdecl W41_AkClearSubs_631840(AkSub* base, s32 count) { W41_AkClearSubs8<8>(base, count); }
// FUNCTION: SpinTires.exe 0x0063abb0 _W41_AkClearSubs_63abb0 size=93
// RELOC: 0x39 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x42 DIR32 _g_AK_Alloc_00c9d034
extern "C" void __cdecl W41_AkClearSubs_63abb0(AkSub* base, s32 count) { W41_AkClearSubs8<8>(base, count); }

// --- 0x0063ab50 (95 B) parameter twin of 0x0090c060 ---
struct AoVtR4 {
    u8 m_pad[0x10];
    void (__thiscall* m_r4)(void*, void*, unsigned);
};
DECOMP_OFFSET_ASSERT(AoVtR4, m_r4, 0x10);
struct AoAlloc00C9D034 { AoVtR4* m_vt; };
extern "C" AoAlloc00C9D034 g_Ao_00C9D034;
// FUNCTION: SpinTires.exe 0x0063ab50 _FUN_0063ab50 size=95
// RELOC: 0x3b DIR32 _g_Ao_00C9D034
// RELOC: 0x44 DIR32 _g_Ao_00C9D034
extern "C" void __cdecl FUN_0063ab50(u8* base, s32 count) {
    s32 i = count - 1;
    s32 zero = 0;
    if (i >= zero) {
        u32* p = (u32*)(base + i * 12 + 8);
        do {
            u32 len = *p;
            *(p - 1) = zero;
            if (!(len & 0x80000000u)) {
                g_Ao_00C9D034.m_vt->m_r4(&g_Ao_00C9D034, *(void**)(p - 2), (len & 0x3fffffff) * 20u);
            }
            *(void**)(p - 2) = (void*)zero;
            *p = 0x80000000u;
            --i;
            p -= 3;
        } while (i >= zero);
    }
}

// --- 0x005b3b20 (39 B) stride twin of 0x0064a7d0 ---
extern "C" void __fastcall FUN_00595ad0(void*);
// FUNCTION: SpinTires.exe 0x005b3b20 _FUN_005b3b20 size=39
// RELOC: 0x18 REL32 @FUN_00595ad0@4
extern "C" void __cdecl FUN_005b3b20(void* base, int count) {
    for (int i = count - 1; i >= 0; --i)
        FUN_00595ad0((char*)base + i * 36);
}

extern "C" s32 g_EG_TlsIndex;  // 0x00cba834

// --- 0x007fd950 (26 B) byte-field vtable init ---
struct W41_7fd950 {
    void* m_vtbl;        // +0x00
    u16 m_w04;           // +0x04
    u16 m_w06;           // +0x06
    u8 m_b08;            // +0x08
    u8 m_b09;            // +0x09
    W41_7fd950();
};
DECOMP_OFFSET_ASSERT(W41_7fd950, m_w06, 0x06);
DECOMP_OFFSET_ASSERT(W41_7fd950, m_b09, 0x09);
// FUNCTION: SpinTires.exe 0x007fd950 ??0W41_7fd950@@QAE@XZ size=26
W41_7fd950::W41_7fd950() {
    m_w06 = 1;
    m_vtbl = (void*)0x00c0daa8;
    m_b08 = 0;
    m_b09 = 0;
}

// --- 0x005b2c20 (28 B) +0x30 TLS dispatch twin of 0x0059d880 ---
struct W41_DispatchVt {
    virtual void slot0();
    virtual void slot1(int arg);
};
struct W41_TlsDispatch30 { u8 m_pad[0x30]; W41_DispatchVt* m_dispatch; };
DECOMP_OFFSET_ASSERT(W41_TlsDispatch30, m_dispatch, 0x30);
// FUNCTION: SpinTires.exe 0x005b2c20 _tlsCall30 size=28
// RELOC: 0x1 DIR32 _g_EG_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl tlsCall30(int arg) {
    W41_TlsDispatch30* obj = (W41_TlsDispatch30*)TlsGetValue(g_EG_TlsIndex);
    obj->m_dispatch->slot1(arg);
}

// --- 0x005a3b50 (30 B) TLS context forwarder ---
extern "C" void __cdecl FUN_005a38a0(void*, void*);
// FUNCTION: SpinTires.exe 0x005a3b50 _FUN_005a3b50 size=30
// RELOC: 0x1 DIR32 _g_EG_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x16 REL32 _FUN_005a38a0
extern "C" void __cdecl FUN_005a3b50(void* arg) {
    char* heap = (char*)TlsGetValue(g_EG_TlsIndex);
    FUN_005a38a0(arg, *reinterpret_cast<void**>(heap + 0x2c));
}

// --- 0x007e3a50 / 0x007e3ac0 (41 B / 51 B) 112-byte-element twins of 0x007df950 / 0x007df9d0 ---
struct Elem112 {
    virtual void Destroy(int flag);
    char m_pad[0x6c];
};
DECOMP_SIZE_ASSERT(Elem112, 0x70);
// FUNCTION: SpinTires.exe 0x007e3a50 _DestroyRange112 size=41
extern "C" void __cdecl DestroyRange112(Elem112* data, int count) {
    for (int i = count - 1; i >= 0; --i) {
        data[i].Destroy(0);
    }
}
struct Array112Clear {
    Elem112* m_data;
    int m_count;
    void Clear();
};
DECOMP_OFFSET_ASSERT(Array112Clear, m_count, 0x04);
// FUNCTION: SpinTires.exe 0x007e3ac0 ?Clear@Array112Clear@@QAEXXZ size=51
void Array112Clear::Clear() {
    DestroyRange112(m_data, m_count);
    m_count = 0;
}

// --- 0x007d34d0 (24 B) twin of 0x0059def0 ---
struct W41_7d34d0 { int m_pad; int m_value; int get() const; };
DECOMP_OFFSET_ASSERT(W41_7d34d0, m_value, 4);
extern "C" int __stdcall FUN_007d33e0(int);
// FUNCTION: SpinTires.exe 0x007d34d0 ?get@W41_7d34d0@@QBEHXZ size=24
// RELOC: 0xa REL32 _FUN_007d33e0@4
// RELOC: 0x13 REL32 _FUN_007d33e0@4
int W41_7d34d0::get() const {
    int value = m_value;
    if (value == 0) return FUN_007d33e0(8);
    return FUN_007d33e0(value * 2);
}

// Wave 41 low-band wall ledger (probed, not annotated):
// - 58 B TLS bump reserve (22 twins, tpl 0x006163f0 65.5% / 0x006176c0 65.4%),
//   57 B TLS bump reserve (12 twins, tpl 0x006c51b0 62.3%), 60 B TLS bump
//   (5 twins, tpl 0x0082ac10 65.2%): LTCG-ABI register/schedule; first diff
//   +0x03 `push esi` (callee-saved live range spanning TlsGetValue) vs base
//   with no ESI; ECX/EDX arena-pointer coloring differs afterwards.
// - 113 B FloatScale (12 twins, tpl 0x00add300 84.5%): LTCG-ABI frame
//   schedule; first diff +0x04 target `push esi; fstps [esp+8]` vs base
//   `fstps [esp+4]`.
// - 73 B TLS record allocator (7 twins incl. 0x006c4ef0): register/schedule;
//   first diff +0x0d target `mov ecx,[eax+0x2c]` vs base `mov eax,[eax+0x2c]`.
// - 0x005a3ca0 (37 B): register coloring; target `mov ecx,[esp+8]; xor edx,edx`
//   vs base `mov edx,[esp+8]; xor ecx,ecx` (96.4%).
// - 0x005a3b70 (30 B): register coloring; target `mov eax,[eax+0x2c];
//   mov ecx,[esp+4]` vs base `mov ecx,[eax+0x2c]; mov edx,[esp+4]` (98.0%).
// - 0x007b81e0 (34 B) / 0x005ce7d0, 0x005ce820 (79 B): control-flow tail-call
//   and /GS register-coloring walls; first diff `jmp ecx` tail-merge vs
//   target `call edx; ret`.
// - 0x00709b10/0x00709c10 (137 B, 91.0%), 0x0063da20/0x00640590 (146 B,
//   65.9%), 0x006eced0 (43 B), 0x005a08a0/0x0065ed00/0x007785e0 (49 B):
//   previously documented register/schedule and tail-call walls in
//   exe_u.cpp, exe_r.cpp, exe_y.cpp and exe_ah.cpp.
