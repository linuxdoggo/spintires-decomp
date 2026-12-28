// WAVE 46 twin bed (batch 1): byte-identical shape twins of Waves 40-45 templates.
// Every RELOC offset is pinned from the target instruction stream.

#include "../include/decomp_macros.h"

typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" __declspec(dllimport) u32 __stdcall TlsGetValue(u32 index);
extern "C" u32 g_W46_TlsIdx;
extern "C" void __stdcall FUN_005a25a0(u32 bytes);

// ---------------------------------------------------------------------------
// AkVecVec Clear twins of 0x005fccb0 (100% MATCH in exe_p).
// ---------------------------------------------------------------------------
struct W46_AkAllocVtbl { u8 m_pad[0x10]; void (__thiscall* m_free)(void*, void*, u32); };
DECOMP_OFFSET_ASSERT(W46_AkAllocVtbl, m_free, 0x10);
struct W46_AkAlloc { W46_AkAllocVtbl* m_vtbl; };
extern "C" W46_AkAlloc g_W46_Alloc0;
template <int ElemStride>
struct W46_AkSub { void* m_data; s32 m_count; u32 m_cap; u8 m_pad[ElemStride - 12]; };
DECOMP_OFFSET_ASSERT(W46_AkSub<12>, m_cap, 8);
DECOMP_SIZE_ASSERT(W46_AkSub<12>, 12);
DECOMP_SIZE_ASSERT(W46_AkSub<20>, 20);

#define W46_AK_CLEAR_BODY(ElemStride, InnerScale, OuterScale)                      W46_AkSub<ElemStride>* base = m_base;                                          s32 n = m_count - 1;                                                           s32 zero = 0;                                                                  for (s32 i = n; i >= zero; --i) {                                                  W46_AkSub<ElemStride>* s = &base[i];                                           s->m_count = zero;                                                             if (!(s->m_cap & 0x80000000u)) {                                                    u32 cap = s->m_cap & 0x3fffffffu;                                               g_W46_Alloc0.m_vtbl->m_free(&g_W46_Alloc0, s->m_data, cap * InnerScale);         }                                                                              s->m_data = (void*)zero;                                                       s->m_cap = 0x80000000u;                                                    }                                                                              m_count = zero;                                                                if (!(m_cap & 0x80000000u)) {                                                       u32 cap = m_cap & 0x3fffffffu;                                                  W46_AkAlloc* a = (W46_AkAlloc*)pool;                                            a->m_vtbl->m_free(a, m_base, OuterScale * cap);                             }                                                                              m_base = 0;                                                                    m_cap = 0x80000000u;


struct W46_Clear_0063ec20 {
    W46_AkSub<12>* m_base; s32 m_count; u32 m_cap;
    void Clear(void* pool);
};
// FUNCTION: SpinTires.exe 0x0063ec20 ?Clear@W46_Clear_0063ec20@@QAEXPAX@Z size=139
// RELOC: 0x36 DIR32 _g_W46_Alloc0
// RELOC: 0x3f DIR32 _g_W46_Alloc0
void W46_Clear_0063ec20::Clear(void* pool) {
    W46_AK_CLEAR_BODY(12, 16, 12)
}

struct W46_Clear_006be370 {
    W46_AkSub<20>* m_base; s32 m_count; u32 m_cap;
    void Clear(void* pool);
};
// FUNCTION: SpinTires.exe 0x006be370 ?Clear@W46_Clear_006be370@@QAEXPAX@Z size=139
// RELOC: 0x36 DIR32 _g_W46_Alloc0
// RELOC: 0x3f DIR32 _g_W46_Alloc0
void W46_Clear_006be370::Clear(void* pool) {
    W46_AK_CLEAR_BODY(20, 16, 20)
}

// ---------------------------------------------------------------------------
// Cross product twin of 0x006f5ac0 (100% MATCH in w43_leaf2).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x006f5b70 _FUN_006f5b70 size=80
extern "C" void __cdecl FUN_006f5b70(float* out, const float* a, const float* b) {
    float t2 = b[0] * a[2] - a[0] * b[2];
    float t3 = b[1] * a[0] - a[1] * b[0];
    out[0] = a[1] * b[2] - b[1] * a[2];
    out[1] = t2;
    out[2] = t3;
    out[3] = 0.0f;
}

// ---------------------------------------------------------------------------
// Tls alloc + init + forward twin of 0x008236b0 (100% MATCH in exe_ah).
// ---------------------------------------------------------------------------
struct W46_InitVtbl { u8 m_pad[4]; void* (__thiscall* m_alloc)(void*, int); };
DECOMP_OFFSET_ASSERT(W46_InitVtbl, m_alloc, 4);
struct W46_InitAlloc { W46_InitVtbl* m_vtbl; };
struct W46_InitTlsBlock { u8 m_pad[0x2c]; W46_InitAlloc* m_alloc; };
DECOMP_OFFSET_ASSERT(W46_InitTlsBlock, m_alloc, 0x2c);
extern "C" void* __fastcall FUN_0065d790(void* p, void** out);
// FUNCTION: SpinTires.exe 0x0065ed00 _FUN_0065ed00 size=49
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x2c REL32 @FUN_0065d790@8
extern "C" void* __cdecl FUN_0065ed00(void** out) {
    W46_InitAlloc* a = ((W46_InitTlsBlock*)TlsGetValue(g_W46_TlsIdx))->m_alloc;
    u32* p = (u32*)a->m_vtbl->m_alloc(a, 0x140);
    *(u16*)(p + 1) = 0x140;
    void* r = FUN_0065d790(p, out);
    return r;
}

// ---------------------------------------------------------------------------
// Prefix twin of 0x0090c0c0 (100% MATCH in exe_ao): 8-byte record push.
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_00597460(void* pool, void* self, u32 bytes);
struct W46_StoreSlot { void __thiscall Store(const u32* src); };
struct W46_Push8 {
    u8* m_data; s32 m_count; u32 m_cap;
    void Push(void* pool, const u32* src);
};
DECOMP_OFFSET_ASSERT(W46_Push8, m_cap, 8);
void W46_Push8::Push(void* pool, const u32* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff))
        FUN_00597460(pool, this, 8);
    u32* slot = (u32*)(m_data + m_count * 8);
    if (slot) {
        ((W46_StoreSlot*)slot)->Store(src);
        ((W46_StoreSlot*)((char*)slot + 4))->Store(src + 1);
    }
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x005ce7d0 ?Push@W46_Push8_005ce7d0@@QAEXPAXPBI@Z size=79
// RELOC: 0x1a REL32 _FUN_00597460
// RELOC: 0x36 REL32 ?Store@W46_StoreSlot@@QAEXPBH@Z
// RELOC: 0x42 REL32 ?Store@W46_StoreSlot@@QAEXPBH@Z
struct W46_Push8_005ce7d0 : W46_Push8 { void Push(void* pool, const u32* src); };
void W46_Push8_005ce7d0::Push(void* pool, const u32* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff))
        FUN_00597460(pool, this, 8);
    u32* slot = (u32*)(m_data + m_count * 8);
    if (slot) {
        ((W46_StoreSlot*)slot)->Store(src);
        ((W46_StoreSlot*)((char*)slot + 4))->Store(src + 1);
    }
    ++m_count;
}

// ---------------------------------------------------------------------------
// TLS arena reserve twins (templates 0x006163f0, 0x006176c0).
// ---------------------------------------------------------------------------
struct W46_TlsArena { u8 m_pad[8]; u32 m_limit; u32 m_cur; u32 m_end; };
DECOMP_OFFSET_ASSERT(W46_TlsArena, m_limit, 8);
DECOMP_OFFSET_ASSERT(W46_TlsArena, m_cur, 0xc);
DECOMP_OFFSET_ASSERT(W46_TlsArena, m_end, 0x10);
template <u32 Mul>
void __cdecl W46_TlsReserve(u32 n) {
    W46_TlsArena* b = (W46_TlsArena*)TlsGetValue(g_W46_TlsIdx);
    u32 sz = (n * Mul + 0x7f) & 0xffffff80u;
    u32 cur = b->m_cur;
    u32 next = cur + sz;
    if ((int)sz > (int)b->m_limit || next > b->m_end) {
        FUN_005a25a0(sz);
        return;
    }
    b->m_cur = next;
}
// FUNCTION: SpinTires.exe 0x006624b0 _FUN_006624b0 size=58
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
// RELOC: 0x34 REL32 _FUN_005a25a0@4
extern "C" void __cdecl FUN_006624b0(u32 n) { W46_TlsReserve<4>(n); }
// FUNCTION: SpinTires.exe 0x00775540 _FUN_00775540 size=58
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
// RELOC: 0x34 REL32 _FUN_005a25a0@4
extern "C" void __cdecl FUN_00775540(u32 n) { W46_TlsReserve<4>(n); }
// FUNCTION: SpinTires.exe 0x0078efe0 _FUN_0078efe0 size=58
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
// RELOC: 0x34 REL32 _FUN_005a25a0@4
extern "C" void __cdecl FUN_0078efe0(u32 n) { W46_TlsReserve<4>(n); }
// FUNCTION: SpinTires.exe 0x007e2350 _FUN_007e2350 size=58
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
// RELOC: 0x34 REL32 _FUN_005a25a0@4
extern "C" void __cdecl FUN_007e2350(u32 n) { W46_TlsReserve<4>(n); }
// FUNCTION: SpinTires.exe 0x008fec50 _FUN_008fec50 size=58
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
// RELOC: 0x34 REL32 _FUN_005a25a0@4
extern "C" void __cdecl FUN_008fec50(u32 n) { W46_TlsReserve<4>(n); }
// FUNCTION: SpinTires.exe 0x00912250 _FUN_00912250 size=58
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
// RELOC: 0x34 REL32 _FUN_005a25a0@4
extern "C" void __cdecl FUN_00912250(u32 n) { W46_TlsReserve<4>(n); }
// FUNCTION: SpinTires.exe 0x006c7d60 _FUN_006c7d60 size=58
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
// RELOC: 0x34 REL32 _FUN_005a25a0@4
extern "C" void __cdecl FUN_006c7d60(u32 n) { W46_TlsReserve<8>(n); }
// FUNCTION: SpinTires.exe 0x0075c2e0 _FUN_0075c2e0 size=58
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
// RELOC: 0x34 REL32 _FUN_005a25a0@4
extern "C" void __cdecl FUN_0075c2e0(u32 n) { W46_TlsReserve<8>(n); }
// FUNCTION: SpinTires.exe 0x00797ae0 _FUN_00797ae0 size=58
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
// RELOC: 0x34 REL32 _FUN_005a25a0@4
extern "C" void __cdecl FUN_00797ae0(u32 n) { W46_TlsReserve<8>(n); }
// FUNCTION: SpinTires.exe 0x007b8210 _FUN_007b8210 size=58
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
// RELOC: 0x34 REL32 _FUN_005a25a0@4
extern "C" void __cdecl FUN_007b8210(u32 n) { W46_TlsReserve<8>(n); }

// ---------------------------------------------------------------------------
// TLS vtable slot-1 virtual forwarders (template 0x007d3330).
// ---------------------------------------------------------------------------
struct W46_Call4Vt {
    virtual void slot0();
    virtual int slot1(int v);
};
struct W46_Call4Block { u8 m_pad[0x2c]; W46_Call4Vt* m_vt; };
DECOMP_OFFSET_ASSERT(W46_Call4Block, m_vt, 0x2c);
struct W46_Call4Block_006b3180 { u8 m_pad[44]; W46_Call4Vt* m_vt; };
DECOMP_OFFSET_ASSERT(W46_Call4Block_006b3180, m_vt, 44);
// FUNCTION: SpinTires.exe 0x006b3180 ?TlsCall4_006b3180@@YAHH@Z size=32
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
int __cdecl TlsCall4_006b3180(int x) {
    W46_Call4Block_006b3180* blk = (W46_Call4Block_006b3180*)TlsGetValue(g_W46_TlsIdx);
    W46_Call4Vt* h = blk->m_vt;
    return h->slot1((x + x) * 2);
}
struct W46_Call4Block_00785de0 { u8 m_pad[44]; W46_Call4Vt* m_vt; };
DECOMP_OFFSET_ASSERT(W46_Call4Block_00785de0, m_vt, 44);
// FUNCTION: SpinTires.exe 0x00785de0 ?TlsCall4_00785de0@@YAHH@Z size=32
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
int __cdecl TlsCall4_00785de0(int x) {
    W46_Call4Block_00785de0* blk = (W46_Call4Block_00785de0*)TlsGetValue(g_W46_TlsIdx);
    W46_Call4Vt* h = blk->m_vt;
    return h->slot1((x + x) * 2);
}
struct W46_Call4Block_007b8190 { u8 m_pad[40]; W46_Call4Vt* m_vt; };
DECOMP_OFFSET_ASSERT(W46_Call4Block_007b8190, m_vt, 40);
// FUNCTION: SpinTires.exe 0x007b8190 ?TlsCall4_007b8190@@YAHH@Z size=32
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
int __cdecl TlsCall4_007b8190(int x) {
    W46_Call4Block_007b8190* blk = (W46_Call4Block_007b8190*)TlsGetValue(g_W46_TlsIdx);
    W46_Call4Vt* h = blk->m_vt;
    return h->slot1((x + x) * 2);
}

// ---------------------------------------------------------------------------
// TLS vtable slot-2 virtual forwarders (template 0x0075fb40).
// ---------------------------------------------------------------------------
struct W46_Call8Vt {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2(void* p, int n);
};
struct W46_Call8Block { u8 m_pad[0x2c]; W46_Call8Vt* m_vt; };
DECOMP_OFFSET_ASSERT(W46_Call8Block, m_vt, 0x2c);
// FUNCTION: SpinTires.exe 0x007659a0 ?TlsCall8_007659a0@@YAXPAXH@Z size=37
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void __cdecl TlsCall8_007659a0(void* p, int n) {
    W46_Call8Block* blk = (W46_Call8Block*)TlsGetValue(g_W46_TlsIdx);
    blk->m_vt->slot2(p, (n + n) * 2);
}
// FUNCTION: SpinTires.exe 0x00785e70 ?TlsCall8_00785e70@@YAXPAXH@Z size=37
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void __cdecl TlsCall8_00785e70(void* p, int n) {
    W46_Call8Block* blk = (W46_Call8Block*)TlsGetValue(g_W46_TlsIdx);
    blk->m_vt->slot2(p, (n + n) * 2);
}

// ---------------------------------------------------------------------------
// TLS heap in-out scale round-trip family (exe_ao).
// ---------------------------------------------------------------------------
struct W46_ScaleVtbl { u8 m_pad[0xc]; int (__thiscall* m_s3)(void*, int*); };
DECOMP_OFFSET_ASSERT(W46_ScaleVtbl, m_s3, 0xc);
struct W46_ScaleAlloc { W46_ScaleVtbl* m_vtbl; };
struct W46_ScaleTls { u8 m_pad[0x2c]; W46_ScaleAlloc* m_alloc; };
DECOMP_OFFSET_ASSERT(W46_ScaleTls, m_alloc, 0x2c);
template <int N>
int __cdecl W46_ScaleRoundTrip(int* io) {
    W46_ScaleTls* t = (W46_ScaleTls*)TlsGetValue(g_W46_TlsIdx);
    W46_ScaleAlloc* alloc = t->m_alloc;
    int v = *io * N;
    int r = alloc->m_vtbl->m_s3(alloc, &v);
    *io = v / N;
    return r;
}

// 73 B TLS alloc + tagged ctor + vtable-install twins (template 0x0090f520).
struct W46_CtorVtbl { u8 m_pad[4]; void* (__thiscall* m_alloc)(void*, int); };
DECOMP_OFFSET_ASSERT(W46_CtorVtbl, m_alloc, 4);
struct W46_CtorAlloc { W46_CtorVtbl* m_vtbl; };
struct W46_CtorTls { u8 m_pad[0x2c]; W46_CtorAlloc* m_alloc; };
DECOMP_OFFSET_ASSERT(W46_CtorTls, m_alloc, 0x2c);
struct W46_CtorObj { u32 m_vt; u16 m_size; u16 m_kind; };
DECOMP_OFFSET_ASSERT(W46_CtorObj, m_kind, 6);
struct W46_CtorSink { void __thiscall Call(void* a, void* b, void* c, void* d); };
// FUNCTION: SpinTires.exe 0x00714370 ?Ctor_00714370@@YAPAXPAX00@Z size=73
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
// RELOC: 0x3b REL32 ?Call@W46_CtorSink@@QAEXPAX000@Z
void* __cdecl Ctor_00714370(void* a, void* b, void* c) {
    W46_CtorAlloc* al = ((W46_CtorTls*)TlsGetValue(g_W46_TlsIdx))->m_alloc;
    W46_CtorObj* p = (W46_CtorObj*)al->m_vtbl->m_alloc(al, 64);
    p->m_size = 64;
    ((W46_CtorSink*)p)->Call(b, a, b, c);
    p->m_vt = 12561612u;
    return p;
}
// FUNCTION: SpinTires.exe 0x00720560 ?Ctor_00720560@@YAPAXPAX00@Z size=73
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
// RELOC: 0x3b REL32 ?Call@W46_CtorSink@@QAEXPAX000@Z
void* __cdecl Ctor_00720560(void* a, void* b, void* c) {
    W46_CtorAlloc* al = ((W46_CtorTls*)TlsGetValue(g_W46_TlsIdx))->m_alloc;
    W46_CtorObj* p = (W46_CtorObj*)al->m_vtbl->m_alloc(al, 32);
    p->m_size = 32;
    ((W46_CtorSink*)p)->Call(b, a, b, c);
    p->m_vt = 12562880u;
    return p;
}

// ---------------------------------------------------------------------------
// Tls alloc + size/tag/vtable init twin of 0x007e1d60.
// ---------------------------------------------------------------------------
struct W46_Make64Vtbl { u8 m_pad[4]; void* (__thiscall* m_alloc)(void*, int); };
DECOMP_OFFSET_ASSERT(W46_Make64Vtbl, m_alloc, 4);
struct W46_Make64Alloc { W46_Make64Vtbl* m_vtbl; };
struct W46_Make64Tls { u8 m_pad[0x2c]; W46_Make64Alloc* m_alloc; };
DECOMP_OFFSET_ASSERT(W46_Make64Tls, m_alloc, 0x2c);
struct W46_Make64Obj {
    u32 m_vt; u16 m_size; u16 m_kind; u32 m_8; u32 m_c; u32 m_10;
};
DECOMP_OFFSET_ASSERT(W46_Make64Obj, m_kind, 6);
DECOMP_OFFSET_ASSERT(W46_Make64Obj, m_10, 0x10);
// FUNCTION: SpinTires.exe 0x007c54f0 ?Make64_007c54f0@@YAPAXXZ size=64
// RELOC: 0x1 DIR32 _g_W46_TlsIdx
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void* __cdecl Make64_007c54f0() {
    W46_Make64Alloc* a = ((W46_Make64Tls*)TlsGetValue(g_W46_TlsIdx))->m_alloc;
    void* (__thiscall* alloc)(void*, int) = a->m_vtbl->m_alloc;
    W46_Make64Obj* p = (W46_Make64Obj*)alloc(a, 0x14);
    p->m_size = 0x14;
    u16* pk = &p->m_kind;
    *pk = 1;
    u32* pvt = &p->m_vt;
    u32* const* pvtView = &pvt;
    **pvtView = 0x00c05e68u;
    u32 z = 0;
    u32* p8 = &p->m_8;
    *p8 = z;
    p->m_c = z;
    p->m_10 = 0x80000000u;
    return p;
}

// ---------------------------------------------------------------------------
// Guarded wide-element init loop twin of 0x0090bf60.
// ---------------------------------------------------------------------------
struct W46_WideElem { u8 m_pad[0x48]; u32 m_c; u32 m_10; u32 m_14; };
DECOMP_SIZE_ASSERT(W46_WideElem, 0x54);
DECOMP_OFFSET_ASSERT(W46_WideElem, m_c, 0x48);
DECOMP_OFFSET_ASSERT(W46_WideElem, m_14, 0x50);
// FUNCTION: SpinTires.exe 0x005b4320 ?InitWide_005b4320@@YAXPAUW46_WideElem@@H@Z size=47
void __cdecl InitWide_005b4320(W46_WideElem* p, int n) {
    if (n > 0) {
        W46_WideElem* q = p;
        do {
            q = (W46_WideElem*)((char*)q + 0x54);
            W46_WideElem* cur = (W46_WideElem*)((char*)q - 0x54);
            if (cur) {
                cur->m_c = 0;
                cur->m_10 = 0;
                cur->m_14 = 0x80000000u;
            }
        } while (--n);
    }
}

// ---------------------------------------------------------------------------
// Wall ledger (see end of file).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Local-init + 2-call pair twin of 0x00725ba0.
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_0072b580(void* p);
extern "C" void __cdecl FUN_0072b550(void* p);
struct W46_PairObj { void __thiscall Call(void* p, int a, int b); };
struct W46_PairLocal {
    u8 m_pad[0x10];
    u8 m10; u8 m11; u8 m_pad2[6];
};
DECOMP_OFFSET_ASSERT(W46_PairLocal, m10, 0x10);
DECOMP_SIZE_ASSERT(W46_PairLocal, 0x18);
// FUNCTION: SpinTires.exe 0x0072b610 _w46_pair_0072b610 size=89
// RELOC: 0x15 REL32 _FUN_0072b580
// RELOC: 0x2c REL32 ?Call@W46_PairObj@@QAEXPAXHH@Z
// RELOC: 0x3e REL32 _FUN_0072b550
// RELOC: 0x4f REL32 ?Call@W46_PairObj@@QAEXPAXHH@Z
extern "C" void __cdecl w46_pair_0072b610(W46_PairObj* self) {
    W46_PairLocal s;
    s.m10 = 0;
    s.m11 = 0;
    W46_PairLocal* p = &s;
    W46_PairLocal** pp = &p;
    FUN_0072b580(*pp);
    self->Call(*pp, 1, 3);
    s.m10 = 0;
    s.m11 = 0;
    FUN_0072b550(*pp);
    self->Call(*pp, 3, 1);
}

// ===========================================================================
// Wall ledger — skipped families (class + exact first differing instruction)
// ===========================================================================
// 70 x 32 B twins of 0x00402c60 (0x004061b0..0x00571b80): LTCG-ABI wall.
//   Target `8b 5f 10 mov ebx,[edi+0x10]` uses ESI/EDI across
//   `ff 15 call [__imp__invalid_parameter_noinfo]` with only `push ebx`;
//   MSVC 9 __fastcall emits `56 push esi; 57 push edi; 89 cf mov edi,ecx`.
// 0x004582b0 (176 B, twin of 0x00458150): LTCG-ABI register wall.
//   Target `8b 5c 24 08 mov ebx,[esp+0x8]` vs base `8b 7c 24 0c mov edi,[esp+0xc]`.
// 0x00639610 (254 B, twin of 0x005fc560 99.7%): register/schedule residue.
//   Target `8d 72 0f lea esi,[edx+0xf]` vs base `8d 4a 0f lea ecx,[edx+0xf]`.
// 0x0062abc0, 0x009217e0 (93 B, twin of 0x00632d40): LTCG-ABI coloring.
//   Target `8b 0e mov ecx,[esi]` vs base `8b 06 mov eax,[esi]`.
// 0x007b48c0, 0x0093f190 (57 B, twin of 0x006c51b0): LTCG-ABI coloring.
//   Target `8b 54 24 08 mov edx,[esp+0x8]` vs base `8b 74 24 08 mov esi,[esp+0x8]`.
// 0x005db430 (139 B, twin of 0x0076aa50): FP/frame convention wall.
//   Target `83 e4 f0 and esp,0xfffffff0` vs base `8b 45 10 mov eax,[ebp+0x10]`.
// 0x007fbc70, 0x00983890 (147 B, twin of 0x00839f10): register/schedule.
//   Target `8b 5e 0c mov ebx,[esi+0xc]` vs base `8b 5e 10 mov ebx,[esi+0x10]`.
// 0x00847140, 0x0085ac40 (257 B, twin of 0x0085ab30): LTCG TLS register hoist.
//   Target `a1 34 a8 cb 00 mov eax,[_g_TlsIndex]` vs base `8b 03 mov eax,[ebx]`.
// 0x0070d8f0, 0x008c03d0, 0x0096d890 (113 B, twin of 0x00add300 84.45%):
//   FP exponent/sign register-schedule wall; first difference target
//   `8b 44 24 08 mov eax,[esp+0x8]` vs base `8b 44 24 0c mov eax,[esp+0xc]`.
// 0x00966f50 (32 B): tail-forwarder `e9 d0 e0 c2 ff jmp FUN_00595040` (ICF skip).

// Skipped / annotated near-matches and their exact residue:
// 0x0065ed00 (71.3%): LTCG custom-register ABI; target
//   `52 push edx; 8b c8 mov ecx,eax; call FUN_0065d790; c3 ret` vs base
//   `8b c8 mov ecx,eax; jmp @FUN_0065d790@8`.
// 10 x 58 B TlsReserve twins (65.5%): register/schedule; target
//   `8d 34 10 lea esi,[eax+edx]` vs base `03 d1 add edx,ecx`.
// 5 ScaleRoundTrip + 2 in-place twins (73.8-76.2%, skipped): LTCG home reuse; target
//   `8b 74 24 08 mov esi,[esp+0x8]` with no frame vs base `51 push ecx;`
//   `8b 74 24 0c mov esi,[esp+0xc]`.
// 0x007c54f0 (91.7%): register/schedule; target `8b 4c 24 ... mov ecx,[eax+0x2c]`
//   vs base `8b 40 2c mov eax,[eax+0x2c]`.
// 0x005b4320 (66.2%): register/schedule; target `83 c0 14 add eax,0x14`
//   vs base `56 push esi`.
// 0x00714370 / 0x00720560 (89.3%): LTCG custom-register allocation call;
//   target `8b 4c 24 ... mov ecx,[eax+0x2c]` vs base
//   `8b 40 2c mov eax,[eax+0x2c]`, plus caller-clean alloc stack depth.
// 0x0072b610 (98.0%): LTCG callee-saved EDX preservation; target
//   `8b c2 mov eax,edx` vs base `8d 44 24 10 lea eax,[esp+0x10]`.
