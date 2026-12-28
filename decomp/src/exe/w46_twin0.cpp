// Wave 46 twin bed 0 (SpinTires.exe): shape twins of verified 100%-MATCH
// templates cracked in Waves 40-45. Every relocation is pinned from the
// target instruction stream.
//
// WALL LEDGER for the rest of /tmp/opencode/twin_w46_0.tsv (not annotated):
//   * 70 x 32 B (0x00405e40..0x0055fe00, tpl 0x00402c60): LTCG-ABI live-in
//     EDI/ESI, first differing instruction target `mov ebx,[edi+0x10]` vs
//     base `mov ecx,[esi+0x10]` (documented in w42_grp2.cpp).
//   * 5 x 113 B (0x006b37b0..0x009701a0, tpl 0x00add300): register/schedule,
//     first differing instruction target `push esi; fstps [esp+8]` vs base
//     `fstps [esp+4]; mov ecx,[esp+4]` (documented in exe_bc.cpp).
//   * 6 x 58 B (0x006c7380..0x007d9eb0, tpl 0x006163f0): LTCG-ABI/register
//     coloring, first diff target `mov edx,[esp+8]` vs base `mov ecx,[esp+4]`.
//   * 4 x 57 B (0x0064d150..0x00918970, tpl 0x006c51b0): identical residue.
//   * 254 B 0x0063e740 (tpl 0x005fc560): class-4 register/schedule residue,
//     first diff target `lea esi,[edx+0xf]` vs base `lea ecx,[edx+0xf]`
//     (documented in w42_grp3.cpp).
//   * 37 B 0x007d3330-family 2-arg TLS forwarders (0x008d8110, 0x007b4870,
//     0x007b81b0): class-4 push-order/coloring wall, first diff target
//     `add eax,eax` (scaled arg computed before raw push) vs compiled
//     `push eax` (raw arg pushed first); invariant across arg order and
//     named-local permutations (78.6% best).
//   * 108 B 0x006149a0: class-4 register/schedule residue, first diff target
//     `mov ecx,[_g_W46_bed104]` vs compiled `mov edx,[_g_W46_bed100]`
//     (97.5% best across 1,320 source-order permutations).
#include "decomp_macros.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

namespace w46 {

// ---------------------------------------------------------------------------
// 49 B 8-byte TLS tag/vtable initializer (tpl 0x008236b0, exe_ah.cpp).
// ---------------------------------------------------------------------------
extern "C" u32 g_W46_AH_Tls;   // SpinTires.exe 0x00cba834

struct W46_PoolVtbl {
    u8 m_pad[4];
    void* (__thiscall* m_alloc)(void* self, u32 size);  // +0x04
};
DECOMP_OFFSET_ASSERT(W46_PoolVtbl, m_alloc, 0x04);
struct W46_PoolAlloc { W46_PoolVtbl* m_vptr; };
struct W46_TlsPool { u8 m_pad[0x2c]; W46_PoolAlloc* m_alloc; };
DECOMP_OFFSET_ASSERT(W46_TlsPool, m_alloc, 0x2c);

// FUNCTION: SpinTires.exe 0x005a08a0 ?Init5a08a0@w46@@YAPAXXZ size=49
// RELOC: 0x1 DIR32 _g_W46_AH_Tls
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x2c DIR32 _g_W46_vtbl_befcd4
extern "C" char g_W46_vtbl_befcd4[];  // 0x00befcd4
void* Init5a08a0() {
    W46_TlsPool* t = (W46_TlsPool*)TlsGetValue(g_W46_AH_Tls);
    W46_PoolAlloc* a = t->m_alloc;
    u8* p = (u8*)a->m_vptr->m_alloc(a, 8);
    u16 tag8 = 8;
    u16 tag1 = 1;
    *(u16*)(p + 4) = tag8;
    *(u16*)(p + 6) = tag1;
    *(u32*)p = (u32)(unsigned long)g_W46_vtbl_befcd4;
    return p;
}

// ---------------------------------------------------------------------------
// 49 B 0x180-byte TLS tag + init-forwarder (tpl 0x008236b0, exe_ah.cpp).
// ---------------------------------------------------------------------------
struct W46_InitTarget7783 {
    void __thiscall Init(void* arg);   // 0x007783f0
};

// FUNCTION: SpinTires.exe 0x007785e0 ?Init7785e0@w46@@YAXPAX@Z size=49
// RELOC: 0x1 DIR32 _g_W46_AH_Tls
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x2c REL32 ?Init@W46_InitTarget7783@@QAEXPAX@Z
void Init7785e0(void* arg) {
    W46_TlsPool* t = (W46_TlsPool*)TlsGetValue(g_W46_AH_Tls);
    W46_PoolAlloc* a = t->m_alloc;
    u8* p = (u8*)a->m_vptr->m_alloc(a, 0x180);
    u16 tag = 0x180;
    *(u16*)(p + 4) = tag;
    ((W46_InitTarget7783*)p)->Init(arg);
}

// ---------------------------------------------------------------------------
// 69 B 28-byte-stride tagged buffer release with external allocator
// (tpl 0x0077a530, w44_fam1.cpp).
// ---------------------------------------------------------------------------
struct W46_Buf77 {
    void* m_data;   // +0x00
    u32 m_size;     // +0x04
    u32 m_cap;      // +0x08
};
DECOMP_OFFSET_ASSERT(W46_Buf77, m_cap, 0x08);

struct W46_FreeVt {
    u8 m_pad[0x10];
    void (__thiscall* m_free)(void* self, void* p, int bytes);  // +0x10
};
DECOMP_OFFSET_ASSERT(W46_FreeVt, m_free, 0x10);
struct W46_AllocRef { W46_FreeVt* m_vt; };

struct W46_Buf77Obj {
    W46_Buf77 m_buf;
    void Release(W46_AllocRef* alloc);
};

// FUNCTION: SpinTires.exe 0x0077a360 ?Release@W46_Buf77Obj@w46@@QAEXPAUW46_AllocRef@2@@Z size=69
void W46_Buf77Obj::Release(W46_AllocRef* alloc) {
    u32 cap = m_buf.m_cap;
    m_buf.m_size = 0;
    if (!(cap & 0x80000000u)) {
        W46_FreeVt* vt = alloc->m_vt;
        vt->m_free(alloc, m_buf.m_data, (int)((cap & 0x3fffffffu) * 28));
    }
    m_buf.m_data = 0;
    m_buf.m_cap = 0x80000000u;
}

// ---------------------------------------------------------------------------
// 44 B 0x40-stride float/-1 filler (tpl 0x008a9310, exe_al.cpp).
// ---------------------------------------------------------------------------
struct W46_E8C {
    float m_f;       // +0x00 (unused by this filler)
    u8 m_pad[0x28];
    float m_2c;      // +0x2c
    u8 m_pad30[4];
    s32 m_34;        // +0x34
    u8 m_tail[8];
};
DECOMP_SIZE_ASSERT(W46_E8C, 0x40);
DECOMP_OFFSET_ASSERT(W46_E8C, m_2c, 0x2c);
DECOMP_OFFSET_ASSERT(W46_E8C, m_34, 0x34);

// FUNCTION: SpinTires.exe 0x005df340 ?Fill5df340@w46@@YAXPAUW46_E8C@1@H@Z size=44
void Fill5df340(W46_E8C* dst, int n) {
    if (n <= 0) return;
    float z = 0.0f;
    W46_E8C* p = dst;
    do {
        if (p) {
            p->m_2c = z;
            p->m_34 = -1;
        }
        p = (W46_E8C*)((char*)p + 0x40);
        --n;
    } while (n);
}

// ---------------------------------------------------------------------------
// 32/37 B TLS vtable forwarding calls (w46_twin2 0x00785e00 idiom).
// ---------------------------------------------------------------------------
struct W46Vt4 {
    virtual void slot0();
    virtual void slot1(int v);
    virtual void slot2(int scaled, int raw);
    virtual void slot3();
    virtual void slot4(int scaled, int raw);
};
struct W46Ctx28 { u8 m_pad[0x28]; W46Vt4* m_vt; };
struct W46Ctx2c { u8 m_pad[0x2c]; W46Vt4* m_vt; };
DECOMP_OFFSET_ASSERT(W46Ctx28, m_vt, 0x28);
DECOMP_OFFSET_ASSERT(W46Ctx2c, m_vt, 0x2c);

// FUNCTION: SpinTires.exe 0x007b8140 ?TlsCall4_7b8140@w46@@YAXH@Z size=32
// RELOC: 0x1 DIR32 _g_W46_AH_Tls
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void TlsCall4_7b8140(int v) {
    W46Ctx28* h = (W46Ctx28*)TlsGetValue(g_W46_AH_Tls);
    h->m_vt->slot1((v + v) * 2);
}

// ---------------------------------------------------------------------------
// 44 B 8-byte reverse clear loop (tpl 0x005c6970, exe_o.cpp).
// ---------------------------------------------------------------------------
extern "C" void __fastcall W46_Clear8(void* p);   // 0x00595ad0

// FUNCTION: SpinTires.exe 0x005ce870 ?Clear8_W46@w46@@YAXPAXH@Z size=44
// RELOC: 0x16 REL32 @W46_Clear8@4
// RELOC: 0x1d REL32 @W46_Clear8@4
void Clear8_W46(void* arr, int count) {
    for (int i = count - 1; i >= 0; --i) {
        void* p = (u8*)arr + i * 8;
        W46_Clear8((u8*)p + 4);
        W46_Clear8(p);
    }
}

// ---------------------------------------------------------------------------
// 108 B aligned 16-byte global snapshot + two virtual dispatches
// (tpl 0x005efa30, exe_p.cpp).
// ---------------------------------------------------------------------------
extern "C" u32 g_W46_bed100, g_W46_bed104, g_W46_bed108, g_W46_bed10c;

struct W46_VtObj {
    void* m_vt;
};
struct W46_Vtable {
    u8 m_pad[8];
    void (__thiscall* m_fn)(W46_VtObj* self, void* snap, int arg);  // +0x08
};
DECOMP_OFFSET_ASSERT(W46_Vtable, m_fn, 0x08);

struct W46_Aligned16 {
    __declspec(align(16)) u32 m[4];
};
DECOMP_SIZE_ASSERT(W46_Aligned16, 16);

// Near-match 97.5% (108 B, class-4 register/schedule): first diff at target
// 0x09 `mov ecx,[_g_W46_bed104]` vs base `mov edx,[_g_W46_bed100]`.
// FUNCTION: SpinTires.exe 0x006149a0 ?Dispatch6149a0@w46@@YGXHPAUW46_VtObj@1@0PAHH1H@Z size=108
// RELOC: 0xb DIR32 _g_W46_bed104
// RELOC: 0x10 DIR32 _g_W46_bed100
// RELOC: 0x16 DIR32 _g_W46_bed108
// RELOC: 0x1e DIR32 _g_W46_bed10c
void __stdcall Dispatch6149a0(
    int a0, W46_VtObj* o1, W46_VtObj* o2, int* flag1, int a4, int* flag2, int a6) {
    W46_Aligned16 snap;
    u32 v0 = g_W46_bed100, v1 = g_W46_bed104, v3 = g_W46_bed10c, v2 = g_W46_bed108;
    snap.m[0] = v0;
    snap.m[1] = v1;
    *flag1 = 1;
    *flag2 = 1;
    snap.m[2] = v2;
    snap.m[3] = v3;
    ((W46_Vtable*)o1->m_vt)->m_fn(o1, &snap, a4);
    ((W46_Vtable*)o2->m_vt)->m_fn(o2, &snap, a6);
}

} // namespace w46
