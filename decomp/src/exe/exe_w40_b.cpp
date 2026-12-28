// Wave 40 mid-band (0x00680000..0x007fffff) large-body twin harvest.
// Every entry is a byte-exact shape twin of an already-100%-MATCH template;
// DIR32 relocations are pinned from the target instruction stream.
#include "decomp_macros.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long g_W40_TlsIdx;   // 0x00cba834
extern char g_W40_Alloc34[];         // 0x00c9d034
extern char g_W40_Alloc2C[];         // 0x00c9d02c
}

// ---------------------------------------------------------------------------
// 143 B: TLS-arena tail release + tagged global-array free (tpl 0x005fa4d0).
// ---------------------------------------------------------------------------
struct W40_AfDestruct143 {
    void* m_data;    // +0x00
    u32 m_count;     // +0x04
    u32 m_capacity;  // +0x08
    void* m_tail;    // +0x0c
    u32 m_n;         // +0x10
};
DECOMP_OFFSET_ASSERT(W40_AfDestruct143, m_n, 0x10);

struct W40_AfTlsArena {
    u8 m_pad00[8];
    u32 m_limit;  // +0x08
    u32 m_cur;    // +0x0c
    u32 m_end;    // +0x10
    u32 m_guard;  // +0x14
};
DECOMP_OFFSET_ASSERT(W40_AfTlsArena, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W40_AfTlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W40_AfTlsArena, m_guard, 0x14);

struct W40_TlsAllocHelper { void Alloc(void* p, u32 n); };
struct W40_Alloc2Vtbl {
    void* m_pad[4];
    void (__thiscall* m_dealloc)(void* self, void* p, u32 size);  // +0x10
};
DECOMP_OFFSET_ASSERT(W40_Alloc2Vtbl, m_dealloc, 0x10);
struct W40_Alloc2 { W40_Alloc2Vtbl* m_vt; };

#define W40_AF143(NAME, CALLEE)                                                \
extern "C" void __cdecl CALLEE(void*, u32);                                   \
extern "C" void __fastcall W40_Destroy_##NAME(W40_AfDestruct143* self) {      \
    void* p = self->m_tail;                                                   \
    if (p == self->m_data) { self->m_count = 0; }                             \
    u32 n = self->m_n;                                                        \
    W40_AfTlsArena* a = (W40_AfTlsArena*)TlsGetValue(g_W40_TlsIdx);           \
    u32 bytes = (n * 4 + 0x7f) & ~0x7fu;                                      \
    u32 aligned = (bytes + 0xf) & ~0xfu;                                      \
    if ((s32)bytes <= (s32)a->m_limit && (u32)p + aligned == a->m_cur &&      \
        a->m_guard != (u32)p) {                                               \
        a->m_cur = (u32)p;                                                    \
    } else {                                                                  \
        ((W40_TlsAllocHelper*)a)->Alloc(p, aligned);                          \
    }                                                                         \
    self->m_count = 0;                                                        \
    u32 cap = self->m_capacity;                                               \
    u32 own = 0x80000000u;                                                    \
    if (!(cap & own)) {                                                       \
        ((W40_Alloc2Vtbl*)*(void**)&g_W40_Alloc34)->m_dealloc(                \
            (void*)&g_W40_Alloc34, self->m_data, (cap & 0x3fffffffu) * 4u);   \
    }                                                                         \
    self->m_capacity = own;                                                   \
    self->m_data = 0;                                                         \
}

// FUNCTION: SpinTires.exe 0x00776100 @W40_Destroy_776100@4 size=143
// RELOC: 0x13 DIR32 _g_W40_TlsIdx
// RELOC: 0x68 DIR32 _g_W40_Alloc34
// RELOC: 0x7d DIR32 _g_W40_Alloc34
W40_AF143(776100, W40_Alloc_776100)

// FUNCTION: SpinTires.exe 0x00776200 @W40_Destroy_776200@4 size=143
// RELOC: 0x13 DIR32 _g_W40_TlsIdx
// RELOC: 0x68 DIR32 _g_W40_Alloc34
// RELOC: 0x7d DIR32 _g_W40_Alloc34
W40_AF143(776200, W40_Alloc_776200)

// FUNCTION: SpinTires.exe 0x007c1240 @W40_Destroy_7c1240@4 size=143
// RELOC: 0x13 DIR32 _g_W40_TlsIdx
// RELOC: 0x68 DIR32 _g_W40_Alloc34
// RELOC: 0x7d DIR32 _g_W40_Alloc34
W40_AF143(7c1240, W40_Alloc_7c1240)

// FUNCTION: SpinTires.exe 0x007d9ff0 @W40_Destroy_7d9ff0@4 size=143
// RELOC: 0x13 DIR32 _g_W40_TlsIdx
// RELOC: 0x68 DIR32 _g_W40_Alloc34
// RELOC: 0x7d DIR32 _g_W40_Alloc34
W40_AF143(7d9ff0, W40_Alloc_7d9ff0)

// ---------------------------------------------------------------------------
// 141 B: TLS-span release + global-array free (tpl 0x006ea0f0, scale 16/32).
// ---------------------------------------------------------------------------
struct W40_SpanHeap {
    u8 m_pad00[8];
    u32 m_limit;  // +0x08
    u32 m_bump;   // +0x0c
    u32 m_end;    // +0x10
    u32 m_last;   // +0x14
    void Shrink(void* p, u32 n);
};
DECOMP_OFFSET_ASSERT(W40_SpanHeap, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W40_SpanHeap, m_bump, 0x0c);
DECOMP_OFFSET_ASSERT(W40_SpanHeap, m_last, 0x14);

struct W40_FreeVtbl {
    void* m_pad[4];
    void (__thiscall* m_free)(void* self, void* p, u32 size);  // +0x10
};
DECOMP_OFFSET_ASSERT(W40_FreeVtbl, m_free, 0x10);

struct W40_Span {
    void* m_data;   // +0x00
    u32 m_04;       // +0x04
    u32 m_size;     // +0x08
    void* m_0C;     // +0x0c
    u32 m_cap;      // +0x10
};
DECOMP_OFFSET_ASSERT(W40_Span, m_0C, 0x0c);
DECOMP_OFFSET_ASSERT(W40_Span, m_cap, 0x10);

#define W40_SPAN_RELEASE(NAME, SCALE)                                         \
extern "C" void __fastcall W40_Release_##NAME(W40_Span* self) {               \
    void* p = self->m_0C;                                                     \
    if (self->m_0C == self->m_data) { self->m_04 = 0; }                       \
    u32 cap = self->m_cap;                                                    \
    W40_SpanHeap* h = (W40_SpanHeap*)TlsGetValue(g_W40_TlsIdx);               \
    u32 n = (cap * (SCALE) + 0x7f) & ~0x7f;                                   \
    u32 a = (n + 0xf) & ~0xf;                                                 \
    if ((s32)n > (s32)h->m_limit || (u32)p + a != h->m_bump ||                \
        h->m_last == (u32)p) {                                                \
        h->Shrink(p, a);                                                      \
    } else {                                                                  \
        h->m_bump = (u32)p;                                                   \
    }                                                                         \
    self->m_04 = 0;                                                           \
    if ((self->m_size & 0x80000000) == 0) {                                   \
        ((W40_FreeVtbl*)*(void**)&g_W40_Alloc34)->m_free(                     \
            (void*)&g_W40_Alloc34, self->m_data,                              \
            (self->m_size & 0x3fffffff) * (SCALE));                           \
    }                                                                         \
    self->m_size = 0x80000000;                                                \
    self->m_data = 0;                                                         \
}

// FUNCTION: SpinTires.exe 0x0075dd70 @W40_Release_75dd70@4 size=141
// RELOC: 0x14 DIR32 _g_W40_TlsIdx
// RELOC: 0x66 DIR32 _g_W40_Alloc34
// RELOC: 0x7a DIR32 _g_W40_Alloc34
W40_SPAN_RELEASE(75dd70, 32)

// FUNCTION: SpinTires.exe 0x007b87f0 @W40_Release_7b87f0@4 size=141
// RELOC: 0x14 DIR32 _g_W40_TlsIdx
// RELOC: 0x66 DIR32 _g_W40_Alloc34
// RELOC: 0x7a DIR32 _g_W40_Alloc34
W40_SPAN_RELEASE(7b87f0, 16)

// FUNCTION: SpinTires.exe 0x007c6290 @W40_Release_7c6290@4 size=141
// RELOC: 0x14 DIR32 _g_W40_TlsIdx
// RELOC: 0x66 DIR32 _g_W40_Alloc34
// RELOC: 0x7a DIR32 _g_W40_Alloc34
W40_SPAN_RELEASE(7c6290, 16)

// Wave 40 skip ledger (register/schedule walls inherited from templates):
// - 0x007f0370 (138 B, tpl 0x00839db0 [76.1%]) and 0x007fbc70 (147 B,
//   tpl 0x00839f10 [81.0%]): first differing instruction at +0x03,
//   target `pushl %edi; movl 0xc(%esi),%esi; cmpl %esi,(%edi)` vs base
//   `movl 0xc(%esi),%eax; pushl %edi; cmpl %eax,(%esi)`.
// - 0x00709b10 / 0x00709c10 (137 B, tpl 0x00695710 [91.0%]): first differing
//   instruction at +0x02, target `movl %ecx,%ebx; movl (%ebx),%eax;
//   pushl %edi` vs base `pushl %edi; movl %ecx,%ebx; movl 0x4(%ebx),%edi`.
// - 0x006be370 (139 B, candidate tpl 0x005fccb0): register/schedule +
//   referent wall (different element stride); first differing instruction at
//   +0x14, target `leal (%edi,%edi,4),%ecx` (stride 20) vs template
//   `movl %edi,%ecx; shll $0x6,%ecx` (stride 64).

// ---------------------------------------------------------------------------
// 37 B: byte-struct-guarded tail forwarder (tpl 0x0096cf60).
// ---------------------------------------------------------------------------
struct W39_Byte1_W40 { char b; };

#define W40_FWD37(NAME, CALLEE)                                               \
extern "C" void __cdecl CALLEE(void*, int, int, W39_Byte1_W40);               \
extern "C" void __cdecl W40_Fwd_##NAME(void* a, int n) {                      \
    W39_Byte1_W40 s;                                                          \
    s.b = 0;                                                                  \
    if (n > 1)                                                                \
        CALLEE(a, 0, n - 1, s);                                               \
}

// FUNCTION: SpinTires.exe 0x006d9520 _W40_Fwd_6d9520 size=37
W40_FWD37(6d9520, W40_F_6d9520)
// FUNCTION: SpinTires.exe 0x006da940 _W40_Fwd_6da940 size=37
W40_FWD37(6da940, W40_F_6da940)
// FUNCTION: SpinTires.exe 0x00798240 _W40_Fwd_798240 size=37
W40_FWD37(798240, W40_F_798240)
// FUNCTION: SpinTires.exe 0x007995f0 _W40_Fwd_7995f0 size=37
W40_FWD37(7995f0, W40_F_7995f0)

// ---------------------------------------------------------------------------
// 20 B: flag-bit guarded tail jump (tpl 0x0071b6c0).
// ---------------------------------------------------------------------------
extern "C" void __cdecl W40_F_71b700(int, void*);
// FUNCTION: SpinTires.exe 0x0071b700 _W40_Guard_71b700 size=20
extern "C" void __cdecl W40_Guard_71b700(int a, void* b) {
    if (((unsigned char*)b)[0x0B] & 0x20)
        W40_F_71b700(a, b);
}

// ---------------------------------------------------------------------------
// 72 B: TLS bump-arena shrink (tpl 0x0082a1c0 / 0x0082ac50).
// ---------------------------------------------------------------------------
struct W40_ShrinkBlock {
    u8 m_pad00[8];
    int m_limit;       // +0x08
    unsigned m_cursor; // +0x0c
    unsigned m_end;    // +0x10
    void ShrinkHook(void* p, int aligned);
};
DECOMP_OFFSET_ASSERT(W40_ShrinkBlock, m_cursor, 0x0c);

#define W40_SHRINK(NAME, SCALE)                                               \
extern "C" void __cdecl W40_Shrink_##NAME(void* p, int n) {                   \
    W40_ShrinkBlock* tb = (W40_ShrinkBlock*)TlsGetValue(g_W40_TlsIdx);        \
    int size = (n * (SCALE) + 0x7f) & 0xffffff80;                             \
    int aligned = (size + 0xf) & 0xfffffff0;                                  \
    if (size > tb->m_limit || (u8*)p + aligned != (u8*)tb->m_cursor           \
        || *(unsigned*)((u8*)tb + 0x14) == (unsigned)p) {                     \
        tb->ShrinkHook(p, aligned);                                           \
        return;                                                               \
    }                                                                         \
    tb->m_cursor = (unsigned)p;                                               \
}

// FUNCTION: SpinTires.exe 0x00779fa0 _W40_Shrink_779fa0 size=72
// RELOC: 0x1 DIR32 _g_W40_TlsIdx
W40_SHRINK(779fa0, 48)

// FUNCTION: SpinTires.exe 0x007fb930 _W40_Shrink_7fb930 size=72
// RELOC: 0x1 DIR32 _g_W40_TlsIdx
W40_SHRINK(7fb930, 96)

// ---------------------------------------------------------------------------
// 34 B: TLS slot-28 setter (tpl 0x0073fa40).
// ---------------------------------------------------------------------------
struct W40_Tls28Vtbl { void* m_pad0; u8* (__stdcall* slot1)(u32 p); };
DECOMP_OFFSET_ASSERT(W40_Tls28Vtbl, slot1, 0x04);
struct W40_Tls28Holder { W40_Tls28Vtbl* m_vt; };
struct W40_Tls28Block { u8 m_pad[0x2c]; W40_Tls28Holder* m_holder; };
DECOMP_OFFSET_ASSERT(W40_Tls28Block, m_holder, 0x2c);

// FUNCTION: SpinTires.exe 0x007a5250 _W40_SetTls28_7a5250 size=34
// RELOC: 0x1 DIR32 _g_W40_TlsIdx
extern "C" void __cdecl W40_SetTls28_7a5250(u32 p) {
    W40_Tls28Block* b = (W40_Tls28Block*)TlsGetValue(g_W40_TlsIdx);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// ---------------------------------------------------------------------------
// 63 B: global (0x00c9d02c) array release (tpl 0x008c5370).
// ---------------------------------------------------------------------------
struct W40_Range3 {
    s32* m_begin;  // +0x00
    s32 m_size;    // +0x04
    u32 m_limit;   // +0x08
};
DECOMP_OFFSET_ASSERT(W40_Range3, m_limit, 0x08);
#define W40_FREE8(NAME)                                                       \
extern "C" void __fastcall W40_Free8_##NAME(W40_Range3* self) {               \
    u32 cap = self->m_limit;                                                  \
    self->m_size = 0;                                                         \
    if (!(cap & 0x80000000u)) {                                               \
        ((W40_FreeVtbl*)*(void**)&g_W40_Alloc2C)->m_free(                    \
            (void*)&g_W40_Alloc2C, self->m_begin,                             \
            (cap & 0x3fffffffu) * 8);                                         \
    }                                                                         \
    self->m_begin = 0;                                                        \
    self->m_limit = 0x80000000;                                               \
}

// FUNCTION: SpinTires.exe 0x007b8570 @W40_Free8_7b8570@4 size=63
// RELOC: 0x13 DIR32 _g_W40_Alloc2C
// RELOC: 0x2a DIR32 _g_W40_Alloc2C
W40_FREE8(7b8570)

// FUNCTION: SpinTires.exe 0x007b8630 @W40_Free8_7b8630@4 size=63
// RELOC: 0x13 DIR32 _g_W40_Alloc2C
// RELOC: 0x2a DIR32 _g_W40_Alloc2C
W40_FREE8(7b8630)

// ---------------------------------------------------------------------------
// 48 B: 16-byte-stride element push (tpl 0x008de560).
// ---------------------------------------------------------------------------
extern "C" void __cdecl W40_GrowVector(void* alloc, void* vec, int elemSize);
// FUNCTION: SpinTires.exe 0x007c5ee0 @W40_PushRet16_7c5ee0@4 size=48
// RELOC: 0x14 DIR32 _g_W40_Alloc2C
extern "C" s32* __fastcall W40_PushRet16_7c5ee0(W40_Range3* self) {
    if (self->m_size == (s32)(self->m_limit & 0x3fffffff)) {
        W40_GrowVector((void*)&g_W40_Alloc2C, self, 0x10);
    }
    s32* p = (s32*)((char*)self->m_begin + self->m_size * 0x10);
    ++self->m_size;
    return p;
}

// ---------------------------------------------------------------------------
// 56 B: TLS get + thiscall helper + 8-byte advance.
//   (tpl 0x007e6ae0 / 0x007e1da0 / 0x007e4430 / 0x007e3990 / 0x007db2a0)
// ---------------------------------------------------------------------------
struct W40_Tls34Vtbl { void* m_pad00; u8* (__stdcall* m_slot1)(u32 p); };
DECOMP_OFFSET_ASSERT(W40_Tls34Vtbl, m_slot1, 4);
struct W40_Tls34Holder { W40_Tls34Vtbl* m_vt; };
struct W40_Tls34Block { u8 m_pad[0x2c]; W40_Tls34Holder* m_holder; };
DECOMP_OFFSET_ASSERT(W40_Tls34Block, m_holder, 0x2c);

struct W40_AfCtor56 { void* M0(void* arg); };

#define W40_MAKE56(NAME, CODE, CALLEE)                                        \
struct CALLEE { void* M0(void* arg); };                                       \
extern "C" void* __cdecl W40_Make56_##NAME(void* arg) {                       \
    W40_Tls34Block* b = (W40_Tls34Block*)TlsGetValue(g_W40_TlsIdx);            \
    u8* p = b->m_holder->m_vt->m_slot1((u32)(CODE));                          \
    *(u16*)(p + 4) = (u16)(CODE);                                             \
    u8* q = (u8*)((CALLEE*)p)->M0(arg);                                       \
    return q ? q + 8 : 0;                                                     \
}

// FUNCTION: SpinTires.exe 0x007d9ba0 _W40_Make56_7d9ba0 size=56
// RELOC: 0x1 DIR32 _g_W40_TlsIdx
W40_MAKE56(7d9ba0, 0x38, W40_F_7d9ba0)
// FUNCTION: SpinTires.exe 0x007dcf30 _W40_Make56_7dcf30 size=56
// RELOC: 0x1 DIR32 _g_W40_TlsIdx
W40_MAKE56(7dcf30, 0x3c, W40_F_7dcf30)
// FUNCTION: SpinTires.exe 0x007de6a0 _W40_Make56_7de6a0 size=56
// RELOC: 0x1 DIR32 _g_W40_TlsIdx
W40_MAKE56(7de6a0, 0x40, W40_F_7de6a0)
// FUNCTION: SpinTires.exe 0x007df890 _W40_Make56_7df890 size=56
// RELOC: 0x1 DIR32 _g_W40_TlsIdx
W40_MAKE56(7df890, 0x48, W40_F_7df890)
// FUNCTION: SpinTires.exe 0x007e4cb0 _W40_Make56_7e4cb0 size=56
// RELOC: 0x1 DIR32 _g_W40_TlsIdx
W40_MAKE56(7e4cb0, 0x2c, W40_F_7e4cb0)
// FUNCTION: SpinTires.exe 0x007e7580 _W40_Make56_7e7580 size=56
// RELOC: 0x1 DIR32 _g_W40_TlsIdx
W40_MAKE56(7e7580, 0x3c, W40_F_7e7580)
// FUNCTION: SpinTires.exe 0x007e7ce0 _W40_Make56_7e7ce0 size=56
// RELOC: 0x1 DIR32 _g_W40_TlsIdx
W40_MAKE56(7e7ce0, 0x38, W40_F_7e7ce0)
// FUNCTION: SpinTires.exe 0x007e85c0 _W40_Make56_7e85c0 size=56
// RELOC: 0x1 DIR32 _g_W40_TlsIdx
W40_MAKE56(7e85c0, 0x38, W40_F_7e85c0)

// ---------------------------------------------------------------------------
// 63 B: tagged 4-byte-stride array release (tpl 0x008073a0).
// ---------------------------------------------------------------------------
struct W40_AgRel4At4 {
    u32 m_pad00;    // +0x00
    void* m_data;   // +0x04
    u32 m_count;    // +0x08
    u32 m_cap;      // +0x0c
};
DECOMP_OFFSET_ASSERT(W40_AgRel4At4, m_cap, 0x0c);

// FUNCTION: SpinTires.exe 0x007dec80 @W40_AgRel_7dec80@4 size=63
// RELOC: 0x13 DIR32 _g_W40_Alloc34
// RELOC: 0x29 DIR32 _g_W40_Alloc34
extern "C" void __fastcall W40_AgRel_7dec80(W40_AgRel4At4* self) {
    u32 cap = self->m_cap;
    self->m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((W40_FreeVtbl*)*(void**)&g_W40_Alloc34)->m_free(                 \
            (void*)&g_W40_Alloc34, self->m_data, (cap & 0x3fffffffu) * 4);
    }
    self->m_data = 0;
    self->m_cap = 0x80000000u;
}
