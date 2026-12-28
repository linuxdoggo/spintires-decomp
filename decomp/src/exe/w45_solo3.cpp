// SpinTires.exe unannotated standalone standard-prologue functions, solo block w45_solo3.
// Candidate list: /tmp/opencode/solo_w45_3.tsv (355 functions, 38,445 B, VA 0xa00000..0xbfffff).
// Every RELOC is pinned from the target instruction stream.
#include <string.h>
#include "../include/exe/w45_solo3.h"

// 29 B `__thiscall` vtable swap + conditional callee dispatch.
// FUNCTION: SpinTires.exe 0x00a01190 ?m_a01190@W45_A01190@@QAEXXZ size=29
// RELOC: 0x08 DIR32 _g_c1fcdc
// RELOC: 0x17 DIR32 _g_bece58
// RELOC: 0x11 REL32 ?close@W45_H5953E0@@QAEXXZ
void W45_A01190::m_a01190() {
    W45_H5953E0* p = (W45_H5953E0*)m_8;
    m_vtbl = g_c1fcdc;
    if (p) p->close();
    m_vtbl = g_bece58;
}

// 29 B `/Oy-` 8-byte-aligned frame, two stack arguments forwarded to a stdcall callee.
extern "C" void __stdcall w45_a1b900(unsigned int a, unsigned int b);
// WALL FUNCTION: SpinTires.exe 0x00a18180 _w45_a18180 size=29
extern "C" void __cdecl w45_a18180(unsigned int a, unsigned int b, unsigned int c) {
    __declspec(align(8)) unsigned int pad;
    pad = 0;
    w45_a1b900(b, c);
}

// 41 B `__thiscall` string-literal branch + 4-argument forwarder.
extern "C" char* __cdecl w45_a93890(char* a, char* b, unsigned int c, char* d);
// WALL FUNCTION: SpinTires.exe 0x00afb6e0 ?m_afb6e0@W45_Afb6e0@@QAAPADPADI@Z size=41
// WALL RELOC: 0x06 DIR32 _g_c3fcf4
// WALL RELOC: 0x0f DIR32 _g_c28cf1
// WALL RELOC: 0x1b DIR32 _g_c3fcfc
// WALL RELOC: 0x20 REL32 _w45_a93890
char* __cdecl W45_Afb6e0::m_afb6e0(char* s, unsigned int a) {
    char* r = g_c3fcf4;
    if (s) r = w45_a93890(g_c3fcfc, g_c28cf1, a, s);
    return r;
}

// 69 B `__cdecl` four-field lexicographic comparator.
// FUNCTION: SpinTires.exe 0x00a409a0 _w45_a409a0 size=69
extern "C" int __cdecl w45_a409a0(const W45_Cmp4* a, const W45_Cmp4* b) {
    if (a->m_00 > b->m_00) return 1;
    if (a->m_00 < b->m_00) return -1;
    if (a->m_04 > b->m_04) return 1;
    if (a->m_04 < b->m_04) return -1;
    if ((w45_s32)a->m_0c > (w45_s32)b->m_0c) return 1;
    if ((w45_s32)a->m_0c < (w45_s32)b->m_0c) return -1;
    if (a->m_08 > b->m_08) return 1;
    return a->m_08 < b->m_08 ? -1 : 0;
}

// 70 B `__thiscall` refcount release + deleting destructor.
extern "C" void __stdcall FUN_00a56980(void* p);
extern "C" void __cdecl operator_delete(void* p);
// FUNCTION: SpinTires.exe 0x00a5a4b0 ?m_a5a4b0@W45_A01190@@QAEXXZ size=70
// RELOC: 0x09 DIR32 _g_c56404
// RELOC: 0x2f REL32 _FUN_00a56980@4
// RELOC: 0x35 REL32 _operator_delete
void W45_A01190::m_a5a4b0() {
    void* p = m_8;
    m_vtbl = g_c56404;
    if (p) {
        if (--*(w45_u32*)((char*)p + 4) == 0) {
            void (__thiscall* vt)(void*, int) = *(void (__thiscall**)(void*, int))(*(void**)p);
            vt(p, 1);
        }
        m_8 = 0;
    }
    void* q = (void*)m_4;
    if (q) {
        FUN_00a56980(q);
        operator_delete(q);
        m_4 = 0;
    }
}

// 93 B `__cdecl` 32-bit nibble-order byte swap of two arguments.
// WALL FUNCTION: SpinTires.exe 0x00a13af0 _w45_a13af0 size=93
extern "C" w45_u32 __cdecl w45_a13af0(w45_u32 a, w45_u32 b) {
    w45_u32 x = ((a >> 16) | (a & 0x00ff0000u)) & 0xff00ff00u;
    // exact swap sequence reproduced by explicit shifts/masks
    w45_u32 ax = (a >> 16) | (a & 0x00ff0000u);
    w45_u32 ay = ((a & 0x0000ff00u) | (a << 16)) << 8;
    ax >>= 8;
    w45_u32 ra = ax | ay;
    w45_u32 bx = (b >> 16) | (b & 0x00ff0000u);
    w45_u32 by = ((b & 0x0000ff00u) | (b << 16)) << 8;
    bx >>= 8;
    w45_u32 rb = bx | by;
    return ra | rb;
}

// 113 B `/Oy-` TLS-context setup + per-element dispatch + cleanup.
extern "C" __declspec(dllimport) unsigned long __stdcall TlsGetValue(unsigned long index);
extern "C" void* __cdecl FUN_00595040(void* ctx, int n);
extern "C" void __cdecl FUN_005a3690(void* h, int i, int v, unsigned short w);
extern "C" void __cdecl FUN_00595090(void* ctx, void* h);
struct W45_Tls61 {
    char m_pad00[0x2c]; // +0x00
    void* m_2c;         // +0x2c
};
DECOMP_OFFSET_ASSERT(W45_Tls61, m_2c, 0x2c);
struct W45_Elem61 {
    char m_pad00[4];    // +0x00
    unsigned short m_04;// +0x04
    char m_pad06[2];    // +0x06
};
DECOMP_SIZE_ASSERT(W45_Elem61, 8);
struct W45_Obj61 {
    char m_pad00[4];    // +0x00
    W45_Elem61* m_04;   // +0x04
    int m_08;           // +0x08
};
DECOMP_OFFSET_ASSERT(W45_Obj61, m_08, 0x08);
// WALL FUNCTION: SpinTires.exe 0x00a06130 ?m_a06130@W45_Host61@@QAAXPAX@Z size=113
// WALL RELOC: 0x08 DIR32 _g_cba834
// WALL RELOC: 0x12 DIR32 __imp__TlsGetValue@4
// WALL RELOC: 0x20 REL32 _FUN_00595040
// WALL RELOC: 0x3e DIR32 _g_c0acd4
// WALL RELOC: 0x44 REL32 _FUN_005a3690
// WALL RELOC: 0x52 DIR32 _g_cba834
// WALL RELOC: 0x59 DIR32 __imp__TlsGetValue@4
// WALL RELOC: 0x63 REL32 _FUN_00595090
#pragma optimize("y", off)
void __cdecl W45_Host61::m_a06130(void* objPtr) {
    W45_Obj61* obj = (W45_Obj61*)objPtr;
    __declspec(align(16)) char alignedFrame[16];
    W45_Tls61* tls = (W45_Tls61*)TlsGetValue(g_cba834);
    void* ctx = tls->m_2c;
    void* h = FUN_00595040(ctx, 0x80);
    for (int i = 0; i < obj->m_08; ++i) {
        FUN_005a3690(h, (int)g_c0acd4, i, obj->m_04[i].m_04);
    }
    tls = (W45_Tls61*)TlsGetValue(g_cba834);
    FUN_00595090(tls->m_2c, h);
}
#pragma optimize("y", on)

// 63 B `__cdecl` subobject tag write + per-element 3-argument dispatch.
struct W45_Sub31 {
    void* m_00;         // +0x00
    char m_pad04[4];    // +0x04
    w45_s32 m_08;       // +0x08  (count)
    char m_pad0c[8];    // +0x0c
    unsigned char m_14; // +0x14
};
DECOMP_OFFSET_ASSERT(W45_Sub31, m_08, 0x08);
DECOMP_OFFSET_ASSERT(W45_Sub31, m_14, 0x14);
struct W45_Root31 {
    char m_pad00[0x10]; // +0x00
    W45_Sub31* m_10;    // +0x10
};
DECOMP_OFFSET_ASSERT(W45_Root31, m_10, 0x10);
extern "C" void __cdecl FUN_00a31ce0(void* a, void* b, int c);
// FUNCTION: SpinTires.exe 0x00a31e70 _w45_a31e70 size=63
// RELOC: 0x16 REL32 _FUN_00a31ce0
// RELOC: 0x2e REL32 _FUN_00a31ce0
extern "C" void __cdecl w45_a31e70(W45_Root31* a) {
    W45_Sub31* s = a->m_10;
    s->m_14 = 'C';
    FUN_00a31ce0(a, (char*)s + 0x1c, -3);
    for (int i = 0; i < s->m_08; ++i) {
        char* p = (char*)s->m_00 + i * 4;
        FUN_00a31ce0(a, p, -3);
    }
}

// 92 B `__cdecl` file-info query + flag out-store.
struct W45_Info198 {
    w45_u32 m_00;       // +0x00
    w45_u32 m_04;       // +0x04
    w45_u32 m_08;       // +0x08
};
DECOMP_OFFSET_ASSERT(W45_Info198, m_08, 0x08);
extern "C" W45_Info198* __cdecl FUN_00a19690(unsigned int a, unsigned int* out);
// WALL FUNCTION: SpinTires.exe 0x00a19810 _w45_a19810 size=92
#pragma optimize("y", off)
extern "C" int __cdecl w45_a19810(unsigned int a, unsigned int b, int* flag) {
    unsigned int out = 0;
    W45_Info198* p = FUN_00a19690(b, &out);
    int ok = (out != 0 || p != 0);
    *flag = ok;
    if (!p) return 0;
    unsigned int t = p->m_08;
    if (t == 1 || t == 5) return 1;
    if (p->m_04 != 0) return 1;
    return 0;
}
#pragma optimize("y", on)

// 66 B `__cdecl` temp-name acquisition with error reporting fallback.
extern "C" char* __cdecl tmpnam(char*);
extern "C" int __cdecl FUN_00a35930(char*);
extern "C" int __cdecl FUN_00a37680(char*);
// WALL FUNCTION: SpinTires.exe 0x00a29690 _w45_a29690 size=66
// WALL RELOC: 0x0a DIR32 __imp__tmpnam
// WALL RELOC: 0x1a DIR32 _g_cac6e4
// WALL RELOC: 0x1f REL32 _FUN_00a35930
// WALL RELOC: 0x31 REL32 _FUN_00a37680
extern "C" int __cdecl w45_a29690(int unused) {
    char buf[0x10];
    char* p = tmpnam(buf);
    if (!p) return FUN_00a35930(g_cac6e4);
    FUN_00a37680(buf);
    return 1;
}

// 76 B `__cdecl` allocating string-copy helper with NUL terminator.
// WALL FUNCTION: SpinTires.exe 0x00a388e0 _w45_a388e0 size=76
// WALL RELOC: 0x12 DIR32 _g_cb9a5c
// WALL RELOC: 0x2e REL32 _memcpy
extern "C" int __cdecl w45_a388e0(char** outBuf, int* outLen, const char* src, unsigned int size) {
    char* p = g_cb9a5c(size + 1);
    if (!p) return 0;
    if (src) memcpy(p, src, size);
    *outLen = (int)size;
    p[size] = 0;
    *outBuf = p;
    return 1;
}

// 52 B `__thiscall` global allocator callback + state commit.
struct W45_A57590 {
    char m_pad00[4];    // +0x00
    w45_u32 m_4;        // +0x04
    w45_u32 m_8;        // +0x08
    unsigned char m_c;  // +0x0c
    int m_a57590();
};
DECOMP_OFFSET_ASSERT(W45_A57590, m_4, 0x04);
DECOMP_OFFSET_ASSERT(W45_A57590, m_c, 0x0c);
struct W45_GlobalCtx76 {
    char m_pad00[0x1d8];
    void* (__thiscall* m_1d8)(void*, void*, int, void*); // +0x1d8
};
DECOMP_OFFSET_ASSERT(W45_GlobalCtx76, m_1d8, 0x1d8);
// WALL FUNCTION: SpinTires.exe 0x00a57590 ?m_a57590@W45_A57590@@QAEHXZ size=52
// WALL RELOC: 0x0e DIR32 _g_ccc55c
// WALL RELOC: 0x21 DIR32 _g_cadc48
int W45_A57590::m_a57590() {
    if (m_4 != 0) return 0;
    W45_GlobalCtx76* ctx = *(W45_GlobalCtx76**)g_ccc55c;
    void* r = ctx->m_1d8(ctx, ctx, 9, &m_4);
    g_cadc48 = (unsigned int)r;
    m_8 = 0;
    m_c = 1;
    return 0;
}

// 144..145 B `__cdecl` recursive matrix-node lookup with 64-byte matrix copy.
struct W45_Mat4 { float m[16]; };
struct W45_NodeA8DB40 {
    char m_pad00[4];    // +0x00
    char m_pad04[0x44]; // +0x04
    W45_NodeA8DB40* m_48; // +0x48
    W45_NodeA8DB40* m_4c; // +0x4c
    w45_u16 m_50;       // +0x50
};
DECOMP_OFFSET_ASSERT(W45_NodeA8DB40, m_48, 0x48);
DECOMP_OFFSET_ASSERT(W45_NodeA8DB40, m_50, 0x50);
struct W45_NodeA8DBE0 {
    char m_pad00[4];    // +0x00
    char m_pad04[0x40]; // +0x04
    int m_44;           // +0x44
    W45_NodeA8DBE0* m_48; // +0x48
    W45_NodeA8DBE0* m_4c; // +0x4c
};
DECOMP_OFFSET_ASSERT(W45_NodeA8DBE0, m_44, 0x44);
DECOMP_SIZE_ASSERT(W45_Mat4, 0x40);
extern "C" void __stdcall D3DXMatrixMultiply(void* out, const void* a, const void* b);

// WALL FUNCTION: SpinTires.exe 0x00a8db40 _w45_a8db40 size=145
// WALL RELOC: 0x3c REL32 _w45_a8db40
// WALL RELOC: 0x52 REL32 _w45_a8db40
// WALL RELOC: 0x6e REL32 _D3DXMatrixMultiply@12
extern "C" W45_NodeA8DB40* __cdecl w45_a8db40(W45_NodeA8DB40* node, unsigned short key, W45_Mat4* out) {
    if (node->m_50 == key) {
        if (out) memcpy(out, (W45_Mat4*)((char*)node + 4), 0x40);
        return node;
    }
    W45_NodeA8DB40* n = node->m_48;
    if (!n) return 0;
    W45_NodeA8DB40* r = w45_a8db40(n, key, out);
    if (r) return r;
    n = node->m_4c;
    if (!n) return 0;
    W45_NodeA8DB40* r2 = w45_a8db40(n, key, out);
    if (!r2) return 0;
    if (out) {
        W45_Mat4 tmp;
        D3DXMatrixMultiply(&tmp, out, (W45_Mat4*)((char*)r2 + 4));
        memcpy(out, &tmp, 0x40);
    }
    return r2;
}

// WALL FUNCTION: SpinTires.exe 0x00a8dbe0 _w45_a8dbe0 size=144
// WALL RELOC: 0x3b REL32 _w45_a8dbe0
// WALL RELOC: 0x51 REL32 _w45_a8dbe0
// WALL RELOC: 0x6d REL32 _D3DXMatrixMultiply@12
extern "C" W45_NodeA8DBE0* __cdecl w45_a8dbe0(W45_NodeA8DBE0* node, int key, W45_Mat4* out) {
    if (node->m_44 == key) {
        if (out) memcpy(out, (W45_Mat4*)((char*)node + 4), 0x40);
        return node;
    }
    W45_NodeA8DBE0* n = node->m_48;
    if (!n) return 0;
    W45_NodeA8DBE0* r = w45_a8dbe0(n, key, out);
    if (r) return r;
    n = node->m_4c;
    if (!n) return 0;
    W45_NodeA8DBE0* r2 = w45_a8dbe0(n, key, out);
    if (!r2) return 0;
    if (out) {
        W45_Mat4 tmp;
        D3DXMatrixMultiply(&tmp, out, (W45_Mat4*)((char*)r2 + 4));
        memcpy(out, &tmp, 0x40);
    }
    return r2;
}

// 124 B `__cdecl` UTF-8 to UCS-2 conversion loop using a fastcall codepoint decoder.
extern "C" int __fastcall FUN_00a18920(char** src);
// WALL FUNCTION: SpinTires.exe 0x00a18cb0 _w45_a18cb0 size=124
// WALL RELOC: 0x25 REL32 @FUN_00a18920@4
extern "C" void __cdecl w45_a18cb0(char** src, w45_u16* dst, unsigned __int64 len) {
    len += (unsigned __int64)-2;
    if ((unsigned int)len >= 2 || (unsigned int)(len >> 32) != 0) {
        do {
            int cp = FUN_00a18920(src);
            if (cp == 0) {
                *dst = 0;
                return;
            }
            if (cp == -1 || (unsigned int)cp > 0xffffu) cp = 0x3f;
            *dst++ = (w45_u16)cp;
            len += (unsigned __int64)-2;
        } while ((unsigned int)len >= 2 || (unsigned int)(len >> 32) != 0);
    }
    *dst = 0;
}

// 100 B `__cdecl` UTF-8 to UCS-4 conversion loop using the same codepoint decoder.
// WALL FUNCTION: SpinTires.exe 0x00a18d30 _w45_a18d30 size=100
// WALL RELOC: 0x25 REL32 @FUN_00a18920@4
extern "C" int __cdecl w45_a18d30(char** src, w45_u32* dst, unsigned __int64 len) {
    len += (unsigned __int64)-4;
    if ((unsigned int)(len >> 32) != 0 || (unsigned int)len >= 4) {
        do {
            int cp = FUN_00a18920(src);
            if (cp == 0) {
                *dst = 0;
                return 0;
            }
            if (cp == -1) cp = 0x3f;
            *dst++ = (w45_u32)cp;
            len += (unsigned __int64)-4;
        } while ((unsigned int)(len >> 32) != 0 || (unsigned int)len >= 4);
        *dst = 0;
        return 0;
    }
    *dst = 0;
    return 0;
}

// 71 B `/Oy-` indirect call + 4-byte cursor adjustment.
extern "C" void __stdcall FUN_00a2e9c0(void* h, int n);
struct W45_SubBC16 {
    char m_pad00[0x0c]; // +0x00
    void* (__thiscall* m_fn)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int); // +0x0c
    unsigned int m_10;  // +0x10
    char m_pad14[0x30]; // +0x14
    unsigned int m_44;  // +0x44
};
DECOMP_OFFSET_ASSERT(W45_SubBC16, m_fn, 0x0c);
DECOMP_OFFSET_ASSERT(W45_SubBC16, m_44, 0x44);
struct W45_RootBC16 {
    char m_pad00[0x10]; // +0x00
    W45_SubBC16* m_10;  // +0x10
};
// WALL FUNCTION: SpinTires.exe 0x00bc1660 _w45_bc1660 size=71
// WALL RELOC: 0x37 REL32 _FUN_00a2e9c0@8
#pragma optimize("y", off)
extern "C" void __cdecl w45_bc1660(W45_RootBC16* h, unsigned int b, unsigned int c, unsigned int d) {
    __declspec(align(8)) char alignedScratch[8];
    alignedScratch[0] = 0;
    W45_SubBC16* sub = h->m_10;
    unsigned int edx = sub->m_10;
    if (sub->m_fn(b, edx, b, c, d) == 0 && d > 0) {
        FUN_00a2e9c0(h, 4);
        sub->m_44 += d - c;
    }
}
#pragma optimize("y", on)


// 118 B `__cdecl` wide-string prefix check with ':'/NUL boundary.
extern "C" __declspec(dllimport) int __cdecl w45_wcsnicmp(const w45_u16* a, const w45_u16* b, unsigned int n);
__forceinline static int w45_wlen(const w45_u16* s) {
    const w45_u16* p = s + 1;
    do { ++s; } while (*(s - 1));
    return (int)(s - p);
}
// WALL FUNCTION: SpinTires.exe 0x00a44670 _w45_a44670 size=118
// WALL RELOC: 0x49 DIR32 __imp__w45_wcsnicmp
extern "C" unsigned char __cdecl w45_a44670(w45_u16** pSrc, const w45_u16* key) {
    w45_u16* s = *pSrc;
    int n = w45_wlen(key);
    int m = w45_wlen(s);
    if (m < n) return 0;
    if (w45_wcsnicmp(s, key, (unsigned int)n) != 0) return 0;
    w45_u16* q = s + n;
    w45_u16 c = *q;
    if (c != 0 && c != ':') return 0;
    *pSrc = q;
    return 1;
}

// 0x00a44670 (118B, 58.3%): register/schedule - target EBP key / ESI len / EDI scratch
//   vs. single-TU EDX/EDI/ESI coloring; `cmp word [eax-2],0` vs `test cx,cx`.
// Wall ledger (exact first differing instruction vs. target):
// 0x00a18180 (29B, 84.6%): register/schedule - extra dead `mov eax,[ebp+8]` and `add esp,8`
//   from __cdecl stack-arg cleanup vs. target __stdcall cleanup.
// 0x00afb6e0 (41B, 75.0%): LTCG-ABI - target `push ecx` / `pop ecx` receiver save with
//   caller-clean `ret`; single-TU __cdecl/__thiscall member emits `ret 8` or omits save.
// 0x00a13af0 (93B, 33.1%): register/schedule - single-TU CSE merges the two identical
//   byte-swap expansions into 44B vs. target 93B unrolled pair.
// 0x00a06130 (113B, 91.1%): FP/frame - target `and esp,-0x10; push ecx` plus `mov esp,ebp`
//   aligned frame cannot be emitted without an extra store or double frame.
// 0x00a19810 (92B, 70.3%): register/schedule - dead `mov edx,[ebp+8]` and `setne cl`
//   tail vs. target `cmp dword [eax+4],0; je`.
// 0x00a29690 (66B, 60.0%): register/schedule - dead `mov esi,[esp+0x1c]` and buffer slot.
// 0x00a388e0 (76B, 66.7%): register/schedule - EBP/EBX parameter coloring and `xor al,al`.
// 0x00a57590 (52B, 88.3%): register/schedule - `mov edx,[ecx]`/`call eax` vs.
//   `mov ecx,[ecx]`/`call edx`.
// 0x00a8db40 (145B) / 0x00a8dbe0 (144B) (0.0%): LTCG-ABI/register - target EBP node,
//   EBX recursion result; single-TU picks EBX node.
// 0x00a18cb0 (124B, 57.3%) / 0x00a18d30 (100B, 55.4%): register/schedule - reversed
//   lo/hi 64-bit counter allocation and split cold blocks.
// 0x00bc1660 (71B, 77.2%): FP/frame - missing `and esp,-0x10; push ecx; mov esp,ebp`;
//   register swap `mov eax,[ebp+8]` vs `mov ecx,[ebp+0x10]`.
// 230 further candidates: LTCG custom-register live-ins (EAX/EDX/ESI/EDI/EBX read
//   before defining mov) or custom-register callee arguments (e.g. EAX to
//   FUN_00a187b0 / FUN_00a35d20, EDI to FUN_00a1e1c0), or FS:[0] EH frames.
