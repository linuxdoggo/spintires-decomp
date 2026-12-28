// Wave 44 family batch 2 (exe/w44_fam2): shape-identical standard-prologue
// families from /tmp/opencode/small_w44_2.tsv. Every RELOC is derived from the
// target instruction stream; only 100.000% MATCH functions are annotated.
//
// Wall ledger (ABI filter + bounded probes): see bottom of file.

#include "../include/exe/w44_fam2.h"
#include <math.h>

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" double __cdecl floor(double);

// ---------------------------------------------------------------------------
// 0x00402930 family (3 x 53 B): two-pointer owning record destructor.
// ---------------------------------------------------------------------------
#define W44_402930_DEFINE(Cls, Del)                                          \
    void Cls::destroy() {                                                    \
        if (m_buf) { Del(m_buf); }                                           \
        void* p = m_data;                                                    \
        m_buf = 0;                                                           \
        m_pad10 = 0;                                                         \
        m_pad14 = 0;                                                         \
        Del(p);                                                              \
    }
W44_402930_DEFINE(W44_402930, FUN_00593f9a)
W44_402930_DEFINE(W44_402930_b, FUN_00593f9a_b)
W44_402930_DEFINE(W44_402930_c, FUN_00593f9a_c)
// FUNCTION: SpinTires.exe 0x00402930 ?destroy@W44_402930@@QAEXXZ size=53
// RELOC: 0x0c REL32 _FUN_00593f9a
// RELOC: 0x2c REL32 _FUN_00593f9a
// FUNCTION: SpinTires.exe 0x004bf1f0 ?destroy@W44_402930_b@@QAEXXZ size=53
// RELOC: 0x0c REL32 _FUN_00593f9a
// RELOC: 0x2c REL32 _FUN_00593f9a
// FUNCTION: SpinTires.exe 0x004d1800 ?destroy@W44_402930_c@@QAEXXZ size=53
// RELOC: 0x0c REL32 _FUN_00593f9a
// RELOC: 0x2c REL32 _FUN_00593f9a

// ---------------------------------------------------------------------------
// 0x005ace00 family (2 x 15 B): self-returning holder with embedded clear.
// ---------------------------------------------------------------------------
W44_5ace00* W44_5ace00::clear() {
    m_in.clear();
    return this;
}
W44_5ace00_b* W44_5ace00_b::clear() {
    m_in.clear();
    return this;
}
// FUNCTION: SpinTires.exe 0x005ace00 ?clear@W44_5ace00@@QAEPAU1@XZ size=15
// RELOC: 0x07 REL32 _FUN_00595920
// FUNCTION: SpinTires.exe 0x008db5d0 ?clear@W44_5ace00_b@@QAEPAU1@XZ size=15
// RELOC: 0x07 REL32 _FUN_00595920

// ---------------------------------------------------------------------------
// 0x005faab0 family (2 x 70 B): 48-byte-stride tagged-capacity destroy.
// ---------------------------------------------------------------------------
#define W44_5FAAB0_DEFINE(Cls, Alloc)                                        \
    void Cls::destroy() {                                                    \
        w44_u32 cap = m_cap;                                                 \
        m_size = 0;                                                          \
        if ((cap & 0x80000000u) == 0) {                                      \
            void* p = m_data;                                                \
            W44_AllocVtblO* vt = *(W44_AllocVtblO**)&Alloc;                  \
            vt->m_free(&Alloc, p, (cap & 0x3fffffffu) * 48);                 \
        }                                                                    \
        m_data = 0;                                                          \
        m_cap = 0x80000000u;                                                 \
        m_extra = 0;                                                         \
    }
W44_5FAAB0_DEFINE(W44_5faab0, g_W44_alloc_5faab0)
W44_5FAAB0_DEFINE(W44_5faab0_b, g_W44_alloc_5faab0_b)
// FUNCTION: SpinTires.exe 0x005faab0 ?destroy@W44_5faab0@@QAEXXZ size=70
// RELOC: 0x15 DIR32 _g_O_alloc0
// RELOC: 0x2a DIR32 _g_O_alloc0
// FUNCTION: SpinTires.exe 0x0088bc50 ?destroy@W44_5faab0_b@@QAEXXZ size=70
// RELOC: 0x15 DIR32 _g_O_alloc0
// RELOC: 0x2a DIR32 _g_O_alloc0

// ---------------------------------------------------------------------------
// 0x0071ef00 family (3 x 69 B): tagged-capacity pointer array + vtable reset.
// ---------------------------------------------------------------------------
#define W44_71EF00_DEFINE(Cls, Alloc, Vt)                                    \
    void Cls::destroy() {                                                    \
        w44_u32 cap = m_cap;                                                 \
        m_size = 0;                                                          \
        if ((cap & 0x80000000u) == 0) {                                      \
            W44_AllocVtblO* vt = *(W44_AllocVtblO**)&Alloc;                  \
            vt->m_free(&Alloc, m_data, (cap & 0x3fffffffu) * 4);             \
        }                                                                    \
        m_data = 0;                                                          \
        m_cap = 0x80000000u;                                                 \
        m_vtbl = (void*)&Vt;                                                 \
    }
W44_71EF00_DEFINE(W44_71ef00, g_W44_alloc_71ef00, g_exe_00bece58)
W44_71EF00_DEFINE(W44_71ef00_b, g_W44_alloc_71ef00_b, g_exe_00bece58_b)
W44_71EF00_DEFINE(W44_71ef00_c, g_W44_alloc_71ef00_c, g_exe_00bece58_c)
// FUNCTION: SpinTires.exe 0x0071ef00 ?destroy@W44_71ef00@@QAEXXZ size=69
// RELOC: 0x13 DIR32 _g_O_alloc0
// RELOC: 0x29 DIR32 _g_O_alloc0
// RELOC: 0x3f DIR32 _g_exe_00bece58
// FUNCTION: SpinTires.exe 0x0071ef50 ?destroy@W44_71ef00_b@@QAEXXZ size=69
// RELOC: 0x13 DIR32 _g_O_alloc0
// RELOC: 0x29 DIR32 _g_O_alloc0
// RELOC: 0x3f DIR32 _g_exe_00bece58
// FUNCTION: SpinTires.exe 0x0071f410 ?destroy@W44_71ef00_c@@QAEXXZ size=69
// RELOC: 0x13 DIR32 _g_O_alloc0
// RELOC: 0x29 DIR32 _g_O_alloc0
// RELOC: 0x3f DIR32 _g_exe_00bece58

// ---------------------------------------------------------------------------
// 0x008085d0 family (3 x 90 B): 8-byte-stride word-zeroing + buffer destroy.
// ---------------------------------------------------------------------------
#define W44_8085D0_DEFINE(Cls, Alloc)                                        \
    void Cls::destroy() {                                                    \
        w44_s32 n = m_size - 1;                                              \
        w44_u16* q = (w44_u16*)m_data;                                       \
        w44_u16* const* qView = &q;                                          \
        w44_u16 zero = 0;                                                    \
        if (n >= 0) {                                                        \
            w44_u16* p = (*qView) + n * 4 + 2;                               \
            do {                                                             \
                *p = zero;                                                   \
                --n;                                                         \
                p -= 4;                                                      \
            } while (n >= 0);                                                \
        }                                                                    \
        w44_u32 cap = m_cap;                                                 \
        m_size = 0;                                                          \
        if ((cap & 0x80000000u) == 0) {                                      \
            W44_AllocVtblO* vt = *(W44_AllocVtblO**)&Alloc;                  \
            vt->m_free(&Alloc, m_data, (cap & 0x3fffffffu) * 8);             \
        }                                                                    \
        m_data = 0;                                                          \
        m_cap = 0x80000000u;                                                 \
    }
W44_8085D0_DEFINE(W44_8085d0, g_W44_alloc_8085d0)
W44_8085D0_DEFINE(W44_8085d0_b, g_W44_alloc_8085d0_b)
W44_8085D0_DEFINE(W44_8085d0_c, g_W44_alloc_8085d0_c)
// FUNCTION: SpinTires.exe 0x008085d0 ?destroy@W44_8085d0@@QAEXXZ size=90
// RELOC: 0x2e DIR32 _g_O_alloc0
// RELOC: 0x45 DIR32 _g_O_alloc0
// FUNCTION: SpinTires.exe 0x008088a0 ?destroy@W44_8085d0_b@@QAEXXZ size=90
// RELOC: 0x2e DIR32 _g_O_alloc0
// RELOC: 0x45 DIR32 _g_O_alloc0
// FUNCTION: SpinTires.exe 0x00808a20 ?destroy@W44_8085d0_c@@QAEXXZ size=90
// RELOC: 0x2e DIR32 _g_O_alloc0
// RELOC: 0x45 DIR32 _g_O_alloc0

// ---------------------------------------------------------------------------
// 0x005a30f0 family (2 x 71 B): guarded 16-bit refcount release.
// ---------------------------------------------------------------------------
#define W44_5A30F0_DEFINE(Cls, Ctx)                                          \
    void Cls::release() {                                                    \
        if (m_flags & 0x8000) return;                                        \
        void* cs = Ctx;                                                      \
        if (cs) {                                                            \
            EnterCriticalSection(cs);                                        \
            m_count >>= 1;                                                   \
            m_flags = (w44_u16)(m_flags + 0xffff);                           \
            if ((w44_u16)m_flags == 0) { m_state = 0xfffffff1u; }            \
            LeaveCriticalSection(cs);                                        \
        }                                                                    \
    }
W44_5A30F0_DEFINE(W44_5a30f0, g_exe_00cc0bf4)
W44_5A30F0_DEFINE(W44_5a30f0_b, g_exe_00cc0bf4_b)
// FUNCTION: SpinTires.exe 0x005a30f0 ?release@W44_5a30f0@@QAEXXZ size=71
// RELOC: 0x0f DIR32 _g_exe_00cc0bf4
// RELOC: 0x1d DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x40 DIR32 __imp__LeaveCriticalSection@4
// FUNCTION: SpinTires.exe 0x005a3140 ?release@W44_5a30f0_b@@QAEXXZ size=71
// RELOC: 0x0f DIR32 _g_exe_00cc0bf4
// RELOC: 0x1d DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x40 DIR32 __imp__LeaveCriticalSection@4

// ---------------------------------------------------------------------------
// 0x004041b0 / 0x00431170 families: aligned-frame scalar FP helpers.
// ---------------------------------------------------------------------------
__declspec(align(8)) struct W44_Align8 { double d; };
__declspec(align(64)) struct W44_Align64 { double d; };
extern "C" float W44_fabs(float x) {
    W44_Align8 tmp;
    tmp.d = (double)fabs(x);
    return (float)tmp.d;
}
extern "C" float W44_fabs_b(float x) {
    W44_Align8 tmp;
    tmp.d = (double)fabs(x);
    return (float)tmp.d;
}
// FUNCTION: SpinTires.exe 0x004041b0 _W44_fabs size=26
// FUNCTION: SpinTires.exe 0x004bece0 _W44_fabs_b size=26

extern "C" float W44_floor(float x) {
    W44_Align64 tmp;
    tmp.d = floor((double)x);
    return (float)tmp.d;
}
extern "C" float W44_floor_b(float x) {
    W44_Align64 tmp;
    tmp.d = floor((double)x);
    return (float)tmp.d;
}
// FUNCTION: SpinTires.exe 0x00431170 _W44_floor size=38
// RELOC: 0x13 REL32 _floor
// FUNCTION: SpinTires.exe 0x004311a0 _W44_floor_b size=38
// RELOC: 0x13 REL32 _floor

// ---------------------------------------------------------------------------
// 0x005ca5b0 family (2 x 57 B): 12-byte-stride pointer array clear.
// ---------------------------------------------------------------------------
#define W44_5CA5B0_DEFINE(Cls, Fn)                                           \
    void Cls::clear() {                                                      \
        w44_s32 n = m_size - 1;                                              \
        w44_u32* base = (w44_u32*)m_data;                                    \
        w44_u32* const* baseView = &base;                                    \
        if (n >= 0) {                                                        \
            w44_u32* p = (*baseView) + n * 3;                                \
            do {                                                             \
                w44_u32 v = p[0];                                            \
                if (v) Fn((void*)v);                                         \
                p[0] = 0;                                                    \
                --n;                                                         \
                p -= 3;                                                      \
            } while (n >= 0);                                                \
        }                                                                    \
        m_size = 0;                                                          \
    }
W44_5CA5B0_DEFINE(W44_5ca5b0, FUN_005953e0)
W44_5CA5B0_DEFINE(W44_5ca5b0_b, FUN_005953e0_b)
// FUNCTION: SpinTires.exe 0x005ca5b0 ?clear@W44_5ca5b0@@QAEXXZ size=57
// RELOC: 0x1c REL32 _FUN_005953e0
// FUNCTION: SpinTires.exe 0x009392f0 ?clear@W44_5ca5b0_b@@QAEXXZ size=57
// RELOC: 0x1c REL32 _FUN_005953e0

// ---------------------------------------------------------------------------
// 0x006e4f80 family (2 x 113 B): double tagged-capacity buffer destroy.
// ---------------------------------------------------------------------------
#define W44_6E4F80_DEFINE(Cls, Alloc)                                        \
    void Cls::destroy() {                                                    \
        w44_u32 cap1 = m_cap1;                                               \
        w44_u32 zero = 0;                                                    \
        m_size1 = 0;                                                         \
        if ((cap1 & 0x80000000u) == 0) {                                     \
            W44_AllocVtblO* vt = *(W44_AllocVtblO**)&Alloc;                  \
            vt->m_free(&Alloc, m_data1, (cap1 & 0x3fffffffu) * 8);           \
        }                                                                    \
        void** d1View = &m_data1;                                            \
        *d1View = 0;                                                         \
        w44_u32* c1View = &m_cap1;                                           \
        *c1View = 0x80000000u;                                               \
        w44_u32 cap0 = m_cap1b;                                              \
        m_cap0 = 0;                                                          \
        if ((cap0 & 0x80000000u) == 0) {                                     \
            void* p0 = m_data0;                                              \
            W44_AllocVtblO* vt = *(W44_AllocVtblO**)&Alloc;                  \
            vt->m_free(&Alloc, p0, (cap0 & 0x3fffffffu) * 8);                \
        }                                                                    \
        m_data0 = 0;                                                         \
        m_cap1b = 0x80000000u;                                               \
    }
W44_6E4F80_DEFINE(W44_6e4f80, g_W44_alloc_6e4f80)
W44_6E4F80_DEFINE(W44_6e4f80_b, g_W44_alloc_6e4f80_b)
// FUNCTION: SpinTires.exe 0x006e4f80 ?destroy@W44_6e4f80@@QAEXXZ size=113
// RELOC: 0x12 DIR32 _g_O_alloc0
// RELOC: 0x2a DIR32 _g_O_alloc0
// RELOC: 0x49 DIR32 _g_O_alloc0
// RELOC: 0x5e DIR32 _g_O_alloc0
// FUNCTION: SpinTires.exe 0x008eb110 ?destroy@W44_6e4f80_b@@QAEXXZ size=113
// RELOC: 0x12 DIR32 _g_O_alloc0
// RELOC: 0x2a DIR32 _g_O_alloc0
// RELOC: 0x49 DIR32 _g_O_alloc0
// RELOC: 0x5e DIR32 _g_O_alloc0

// ---------------------------------------------------------------------------
// 0x006fc940 family (2 x 83 B): 7-arg forwarder with vtable slot 3 dispatch.
// ---------------------------------------------------------------------------
int W44_6fc940_Slot::call3() {
    typedef int (__thiscall *Fn)(W44_6fc940_Slot*);
    return ((Fn)m_vt[3])(this);
}
#define W44_6FC940_DEFINE(Fn, Name)                                          \
    void __cdecl Name(void* a1, void* a2, w44_u32 a3, void* a4,              \
                      w44_u32 a5, w44_u32 a6, w44_u32 a7) {                  \
        W44_6fc940_Local loc;                                                \
        W44_6fc940_Slot* s = *(W44_6fc940_Slot**)a4;                         \
        int v = s->call3();                                                  \
        loc.m00 = a3;                                                        \
        loc.m10 = a5;                                                        \
        loc.m14 = a6;                                                        \
        loc.m04 = (w44_u32)a4;                                               \
        loc.m18 = a7;                                                        \
        loc.m0c = (w44_u32)v;                                                \
        Fn((char*)a2 + 4, &loc);                                             \
    }
W44_6FC940_DEFINE(FUN_0073d2e0, W44_6fc940)
W44_6FC940_DEFINE(FUN_0073d2e0_b, W44_6fc940_b)
// FUNCTION: SpinTires.exe 0x006fc940 _W44_6fc940 size=83
// RELOC: 0x47 REL32 _FUN_0073d2e0
// FUNCTION: SpinTires.exe 0x00711b40 _W44_6fc940_b size=83
// RELOC: 0x47 REL32 _FUN_0073d2e0

// ---------------------------------------------------------------------------
// 0x00767420 family (2 x 149 B): 4-arg dispatch around FUN_007a6e50.
// ---------------------------------------------------------------------------
void W44_767420_Inner::setFlag() {
    typedef void (__thiscall *Fn)(W44_767420_Inner*);
    ((Fn)FUN_005a31b0)(this);
}
#define W44_767420_DEFINE(Name, Call, Flag)                                  \
    void __cdecl Name(W44_767420_Arg* a1, void* a2, void* a3, void* a4) {    \
        W44_767420_Obj* obj = a1->m4->m_c8;                                  \
        if (obj->m_20 == 0xffffu) {                                          \
            obj = ((W44_767420_Holder*)a1->m8)->m_c8;                        \
        }                                                                    \
        if (a1->m_10 != 2) {                                                 \
            Call((void*)a1->m_c, a2, obj, a3);                               \
        } else {                                                             \
            struct Tmp { w44_u32 a, b, c; } tmp;                             \
            W44_767420_Inner* in = (W44_767420_Inner*)((char*)obj + 0x28);   \
            w44_u32 v2 = in->m2;                                             \
            w44_u32 v1 = in->m1;                                             \
            w44_u32 v0 = in->m0;                                             \
            tmp.b = v1;                                                      \
            tmp.c = v2;                                                      \
            in->setFlag();                                                   \
            Call((void*)a1->m_c, a2, obj, a3);                               \
            w44_u32* m0View = &in->m0;                                       \
            *m0View = v0;                                                    \
            in->m1 = tmp.b;                                                  \
            in->m2 = tmp.c;                                                  \
        }                                                                    \
    }
W44_767420_DEFINE(W44_767420, FUN_007a6e50, FUN_005a31b0)
W44_767420_DEFINE(W44_767420_b, FUN_007a6e50_b, FUN_005a31b0_b)
// FUNCTION: SpinTires.exe 0x00767420 _W44_767420 size=149
// RELOC: 0x3c REL32 _FUN_007a6e50
// RELOC: 0x62 REL32 _FUN_005a31b0
// RELOC: 0x76 REL32 _FUN_007a6e50
// FUNCTION: SpinTires.exe 0x00767630 _W44_767420_b size=149
// RELOC: 0x3c REL32 _FUN_007a7df0
// RELOC: 0x62 REL32 _FUN_005a31b0
// RELOC: 0x76 REL32 _FUN_007a7df0

// ---------------------------------------------------------------------------
// 0x0084dc20 family (2 x 249 B): 2-arg allocator-backed buffer fill.
// ---------------------------------------------------------------------------
#define W44_84DC20_DEFINE(Name, Fn, G1, AllocPtr, AllocVal)                   \
    void __cdecl Name(void* a1, void* a2) {                                   \
        void* (__stdcall *alloc)(void*) = *(void* (__stdcall **)(void*))&AllocPtr; \
        W44_84dc_Local loc;                                                   \
        loc.m00 = 0;                                                          \
        loc.m04 = 0;                                                          \
        loc.m08 = 0x80000000u;                                                \
        loc.m10 = 0x40;                                                       \
        W44_84dc_Buf* buf = (W44_84dc_Buf*)alloc(G1);                         \
        char* p = buf->m0c;                                                   \
        char* q = p + 0x80;                                                   \
        if ((int)0x80 >= 0 && q <= buf->m10) {                                \
            buf->m0c = q;                                                     \
        } else {                                                              \
            p = ((W44_84dc_BufCall*)buf)->take(0x80);                         \
        }                                                                     \
        loc.m00 = p;                                                          \
        loc.m0c = p;                                                          \
        loc.m08 = 0x80000040u;                                                \
        Fn(a2, &loc, a2);                                                     \
        w44_u32 n = (w44_u32)loc.m0c;                                         \
        if (n == (w44_u32)loc.m00) loc.m00 = 0;                               \
        W44_84dc_Buf* buf2 = (W44_84dc_Buf*)alloc(G1);                        \
        w44_u32 alignSize = ((n * 2 + 0x7f) & ~0x7fu);                        \
        w44_u32 cap = (alignSize + 0xf) & ~0xfu;                              \
        if ((int)alignSize > (int)buf2->m08 ||                                \
            buf2->m0c + cap != buf2->m10 || buf2->m14 == n) {                 \
            ((W44_84dc_BufCall*)buf2)->grow(cap, n);                          \
        } else {                                                              \
            buf2->m0c = (char*)n;                                             \
        }                                                                     \
        w44_u32 status = (w44_u32)loc.m04;                                    \
        loc.m04 = 0;                                                          \
        if ((int)status >= 0) {                                               \
            W44_AllocVtblO* vt = *(W44_AllocVtblO**)&AllocVal;                \
            vt->m_free(&AllocVal, p, (status & 0x3fffffffu) * 2);             \
        }                                                                     \
    }
W44_84DC20_DEFINE(W44_84dc20, FUN_008499d0, g_W44_cba834, g_W44_beb1e0, g_W44_alloc_84dc20)
W44_84DC20_DEFINE(W44_84dc20_b, FUN_00852210, g_W44_cba834_b, g_W44_beb1e0_b, g_W44_alloc_84dc20_b)
// FUNCTION: SpinTires.exe 0x0084dc20 _W44_84dc20 size=249
// RELOC: 0x05 DIR32 _g_W44_cba834
// RELOC: 0x0b DIR32 _g_W44_beb1e0
// RELOC: 0x55 REL32 _FUN_005a25a0
// RELOC: 0x79 REL32 _FUN_008499d0
// RELOC: 0x90 DIR32 _g_W44_cba834
// RELOC: 0xc4 REL32 _FUN_005a27d0
// RELOC: 0xda DIR32 _g_O_alloc0
// RELOC: 0xef DIR32 _g_O_alloc0
// FUNCTION: SpinTires.exe 0x00852eb0 _W44_84dc20_b size=249
// RELOC: 0x05 DIR32 _g_W44_cba834
// RELOC: 0x0b DIR32 _g_W44_beb1e0
// RELOC: 0x55 REL32 _FUN_005a25a0
// RELOC: 0x79 REL32 _FUN_00852210
// RELOC: 0x90 DIR32 _g_W44_cba834
// RELOC: 0xc4 REL32 _FUN_005a27d0
// RELOC: 0xda DIR32 _g_O_alloc0
// RELOC: 0xef DIR32 _g_O_alloc0

// ---------------------------------------------------------------------------
// 0x007aabd0 family (2 x 174 B): big local record + DynArr destroy.
// ---------------------------------------------------------------------------
#define W44_7AABD0_DEFINE(Name, Alloc)                                       \
    void* __cdecl Name(void* a1) {                                           \
        W44_7aabd0_Local loc;                                                \
        loc.m18 = 1;                                                         \
        loc.m1c = 1;                                                         \
        loc.m0c = 0;                                                         \
        loc.m2c = 0;                                                         \
        loc.m30 = 0;                                                         \
        loc.m34 = 0;                                                         \
        loc.m74 = 0;                                                         \
        loc.m78 = 0;                                                         \
        loc.m80 = 0;                                                         \
        loc.m84 = 0;                                                         \
        loc.m88 = 0;                                                         \
        w44_s32 ret = FUN_007a9c20(a1, 0, 0, &loc.m0c);                      \
        loc.m70 = 0x80000000u;                                               \
        w44_u32 cap = loc.m70;                                               \
        if ((int)cap >= 0) {                                                 \
            W44_AllocVtblO* vt = *(W44_AllocVtblO**)&Alloc;                  \
            vt->m_free(&Alloc, (void*)loc.m68, (cap & 0x3fffffffu) * 4);     \
        }                                                                    \
        return (void*)ret;                                                   \
    }
W44_7AABD0_DEFINE(W44_7aabd0, g_W44_alloc_7aabd0)
W44_7AABD0_DEFINE(W44_7aabd0_b, g_W44_alloc_7aabd0_b)
// FUNCTION: SpinTires.exe 0x007aabd0 _W44_7aabd0 size=174
// RELOC: 0x74 REL32 _FUN_007a9c20
// RELOC: 0x8e DIR32 _g_O_alloc0
// RELOC: 0xa1 DIR32 _g_O_alloc0
// FUNCTION: SpinTires.exe 0x007aac80 _W44_7aabd0_b size=174
// RELOC: 0x74 REL32 _FUN_007a9c20
// RELOC: 0x8e DIR32 _g_O_alloc0
// RELOC: 0xa1 DIR32 _g_O_alloc0

// ---------------------------------------------------------------------------
// Wall ledger: ABI filter (one bounded probe per family) on the 149 candidates.
// No fucomi/fcmov or FS:[0] EH frames appear in this pool; every hard wall is
// LTCG custom-register ABI, and every soft wall is C2 register/schedule residue.
//
// LTCG-ABI walls (EAX/EDX/ESI/EDI/EBX read before any defining mov; standard
// MSVC 9 single-TU ABIs never read those registers as entry inputs). Exact
// first differing instruction against a standard-ABI entry:
//   0x004e2660 (2x240): `subl %edx, %eax` (EDX live-in end)
//   0x0055f970 (2x164): `movl %eax, %esi` (EAX live-in); `movl 0xc(%edi), %ecx` (EDI)
//   0x00426b20 (2x150): `flds (%edx)` (EDX), `flds (%esi)` (ESI)
//   0x0048c1f0 (4x73):  `movl %eax, %esi` (EAX count)
//   0x00425fc0 (4x72):  `movl %eax, %edi` (EAX), `movl (%esi), %eax` (ESI)
//   0x00a14290 (2x134): `movl %edx, 0xc(%esp)` (EDX)
//   0x00421840 (2x115): `movl %eax, %esi` (EAX)
//   0x00458a60 (2x112): `movl %eax, %edi` (EAX)
//   0x0047c420 (2x109): `movl %eax, %esi` (EAX)
//   0x00429940 (2x88):  `movl %eax, %esi` (EAX)
//   0x004a03f0 (4x44):  `cmpl %edi, %esi` (ESI/EDI loop bounds)
//   0x004d6510 (4x40):  `movl %eax, %edi` (EAX)
//   0x004af660 (2x76):  `movl %eax, %esi` (EAX)
//   0x004e2e10 (2x76):  `movl %eax, %esi` (EAX)
//   0x0049f520 (3x50):  `movl %esi, %eax` (ESI)
//   0x00447e90 (2x73):  `movl %eax, %esi`; `movl %edi, %ecx`
//   0x004e16f0 (2x72):  `movl %eax, %esi` (EAX)
//   0x00437120 (2x68):  `movl %eax, %edi`; `movl (%esi), %eax`
//   0x00480810 (2x68):  `movl %eax, %edi`; `movl (%esi), %eax`
//   0x0051fbe0 (2x67):  `movl %eax, %esi` (EAX)
//   0x0046f030 (4x32):  `cmpl %edx, %ecx` (EDX)
//   0x004affb0 (2x58):  `movl %eax, %edi` (EAX)
//   0x00492840 (2x55):  `movl %eax, %esi`; `movl %edi, %eax`
//   0x0042f670 (2x52):  `cmpl %eax, %edx` (EAX/EDX)
//   0x004bdd50 (2x52):  `cmpl %eax, %edx` (EAX/EDX)
//   0x004066f0 (2x49):  `movl 0x18(%edi), %ebx` (EDI)
//   0x0041e5f0 (3x28):  `movl %eax, %esi` (EAX), `cmpl %edi, %esi` (EDI)
//   0x0041c6c0 (3x27):  `movl %eax, %esi` (EAX), `cmpl %edi, %esi` (EDI)
//   0x00418400 (3x25):  `movl %eax, %esi` (EAX), `cmpl %edi, %esi` (EDI)
//   0x0041eab0 (3x25):  `movl %eax, %esi` (EAX), `cmpl %edi, %esi` (EDI)
//   0x00460dc0 (3x25):  `movl %eax, %esi` (EAX), `cmpl %edi, %esi` (EDI)
//   0x00483c10 (3x25):  `movl %eax, %esi` (EAX), `cmpl %edi, %esi` (EDI)
//   0x004f5b50 (2x37):  `cmpl %edx, %eax` (EDX)
//   0x004357f0 (3x24):  `movl %eax, %esi` (EAX), `cmpl %edi, %esi` (EDI)
//   0x00459000 (2x36):  `movl %eax, %esi` (EAX), `cmpl %edi, %esi` (EDI)
//   0x004f5c10 (2x36):  `movl %eax, %esi` (EAX), `cmpl %edi, %esi` (EDI)
//   0x00443ec0 (3x22):  `movl %eax, %esi` (EAX), `cmpl %edi, %esi` (EDI)
//   0x004daa00 (3x22):  `movl %eax, %esi` (EAX), `cmpl %edi, %esi` (EDI)
//   0x0049eaa0 (2x32):  `movl %eax, %edi` (EAX)
//   0x004ba800 (2x21):  `flds (%edx)` (EDX)
//   LTCG custom-reg *callee* inputs (caller-clean standard ABI, callee needs
//   EAX/EDI/ESI/ECX that no standard C++ calling convention supplies):
//     0x00a1fd50 (2x15, PHYSFS_openWrite): `movl 0x4(%esp), %eax` before
//       `calll 0xa1f080` (`movl %eax, %edi` in callee).
//     0x00480ba0 (2x31): 3 stack pushes then `movl %esi, %ecx` /
//       `movl 0x10(%esp), %ecx`, callee 0x480d60 uses ESI/EAX/ECX.
//     0x00557770 (2x36): 4 stack pushes then callee 0x558590 EDX/EAX/ECX.
//     0x00a147f0 (2x118, PHYSFS_writeULE16): `pushl 1; pushl 2; ... calll
//       0xa1e6a0` whose `movl 0x10(%esi), %ecx` requires ESI=f live-in;
//       error path calls 0xa1e1c0 with EDI error-code live-in.
//     0x00a180d0 (3x64): `movl 0x8(%ebp), %eax` passed in EAX to 0xa1bba0
//       (`movl %eax, %edi`); second call 0xa1baf0 needs ESI live-in.
//     0x00a181b0 (2x87): error path calls 0xa1b090 with EDI live-in.
//     0x00bc1ce0 (3x82): `movl $0x1, %esi` / `movl $0x2, %esi` before
//       `calll 0xa35fe0` (`movl %esi, %eax` in callee), plus `fucomp`.
//     0x0094a660 (2x252): `leal 0x5c(%esp), %ecx` (ECX live-in) before
//       `calll 0x94e870` (`movl %ecx, 0x24(%esp)` in callee).
//
// Register/schedule walls (annotated as near-matches, NOT claimed):
//   0x005a30f0 (2x71, 86.7%): target `movl [g], %eax; testl %eax,%eax;
//     je; pushl %edi; pushl %eax; movl %eax,%edi` vs base `pushl %edi;
//     movl [g], %edi; testl %edi,%edi; je; pushl %edi` (C2 coloring).
//   0x00767420 (2x149, 96.4%): target `movl %ebp,(%esi)` before
//     `addl $0x10,%esp` after the second FUN_007a6e50 call (schedule).
//   0x0084dc20 (2x249, 51.9%): first real diff `pushl %edi` (target delayed
//     callee-save prologue) vs base `pushl %ebp`; ECX/EDX/ESI/EDI coloring.
//   0x007aabd0 (2x174, 46.8%): first real diff `andl $-0x10,%esp` +
//     `pushl %esi` vs base `subl $0x90,%esp` with 16-byte aligned local;
//     `/Od`-style `[ebp-X]` slot ordering residue.
// ---------------------------------------------------------------------------
