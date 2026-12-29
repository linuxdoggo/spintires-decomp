#include "decomp_macros.h"

#include <string.h>
#include <new>
#include <stdexcept>
#include <string>

// Game.dll Wave 53: standard-ABI leaf/wrapper bodies outside the singleton set.
// Unit uses /GS- (target std library copy constructor has no security cookie).

// ---------------------------------------------------------------------------
// Extern declarations and shared views
// ---------------------------------------------------------------------------

extern "C" {
u8 g_w53_101435c8;                 // Game.dll 0x101435c8
u8 g_w53_100fd008;                 // Game.dll 0x100fd008
void (__cdecl *g_w53_fn_1013eaf4)(void*, int, int); // Game.dll 0x1013eaf4
void** __cdecl FUN_10049cc0();
void __cdecl FUN_1000ada0(const char* fmt, ...);
extern const char g_w53_str_100fec14[];
extern const char g_w53_str_100fec4c[];
}

extern "C" __declspec(dllimport) long __stdcall RegOpenKeyExW(void* hKey, const wchar_t* lpSubKey,
                                                              unsigned long ulOptions,
                                                              unsigned long samDesired,
                                                              void* phkResult);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const wchar_t* s1, const wchar_t* s2);

// ---------------------------------------------------------------------------
// std exception library functions (Wave 37 covers deleting dtors / what).
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x10001e00 ??1bad_alloc@std@@UAE@XZ size=12
// RELOC: 0x02 DIR32 ??_7bad_alloc@std@@6B@
// RELOC: 0x08 DIR32 __imp_??1exception@std@@UAE@XZ
// FUNCTION: Game.dll 0x10001ee0 ??1logic_error@std@@UAE@XZ size=27
// RELOC: 0x08 DIR32 ??_7logic_error@std@@6B@
// RELOC: 0x0e DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// RELOC: 0x17 DIR32 __imp_??1exception@std@@UAE@XZ
// FUNCTION: Game.dll 0x10001f00 ??0out_of_range@std@@QAE@ABV01@@Z size=25
// RELOC: 0x09 REL32 ??0logic_error@std@@QAE@ABV01@@Z
// RELOC: 0x0f DIR32 ??_7out_of_range@std@@6B@
// FUNCTION: Game.dll 0x100078a0 ??0length_error@std@@QAE@ABV01@@Z size=25
// RELOC: 0x09 REL32 ??0logic_error@std@@QAE@ABV01@@Z
// RELOC: 0x0f DIR32 ??_7length_error@std@@6B@
void w53_force_std_exceptions(std::bad_alloc* ba, std::logic_error* le, std::out_of_range* oor,
                              std::length_error* leng) {
    std::bad_alloc a;
    std::logic_error b("x");
    std::out_of_range c("y");
    std::out_of_range d(c);
    std::length_error e("z");
    std::length_error f(e);
    std::logic_error g(b);
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; (void)g;
    delete ba;
    delete le;
    delete oor;
    delete leng;
}

// ---------------------------------------------------------------------------
// std::string member destructor wrappers (add ecx,off; jmp string::~string)
// ---------------------------------------------------------------------------

namespace wave53 {

struct StrDtor4 { u8 pad[0x04]; std::string m; ~StrDtor4(); };
struct StrDtor8 { u8 pad[0x08]; std::string m; ~StrDtor8(); };
struct StrDtorC { u8 pad[0x0c]; std::string m; ~StrDtorC(); };
struct StrDtor14 { u8 pad[0x14]; std::string m; ~StrDtor14(); };
struct WStrDtor10 { u8 pad[0x10]; std::wstring m; ~WStrDtor10(); };
struct WStrDtor18 { u8 pad[0x18]; std::wstring m; ~WStrDtor18(); };


// FUNCTION: Game.dll 0x10021760 ??1StrDtor4@wave53@@QAE@XZ size=9
// RELOC: 0x05 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// FUNCTION: Game.dll 0x1002be90 ??1StrDtor8@wave53@@QAE@XZ size=9
// RELOC: 0x05 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// FUNCTION: Game.dll 0x100678b0 ??1StrDtorC@wave53@@QAE@XZ size=9
// RELOC: 0x05 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// FUNCTION: Game.dll 0x100678c0 ??1StrDtor14@wave53@@QAE@XZ size=9
// RELOC: 0x05 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// FUNCTION: Game.dll 0x1003b6d0 ??1WStrDtor10@wave53@@QAE@XZ size=9
// RELOC: 0x05 DIR32 __imp_??1?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
// FUNCTION: Game.dll 0x100549e0 ??1WStrDtor18@wave53@@QAE@XZ size=9
// RELOC: 0x05 DIR32 __imp_??1?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ
StrDtor4::~StrDtor4() {}
StrDtor8::~StrDtor8() {}
StrDtorC::~StrDtorC() {}
StrDtor14::~StrDtor14() {}
WStrDtor10::~WStrDtor10() {}
WStrDtor18::~WStrDtor18() {}

} // namespace wave53

// ---------------------------------------------------------------------------
// Simple global/import wrappers
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x10053990 _FUN_10053990 size=21
// RELOC: 0x05 DIR32 _g_w53_100fd008
// RELOC: 0x0b DIR32 _g_w53_fn_1013eaf4
extern "C" bool __cdecl FUN_10053990() {
    g_w53_fn_1013eaf4(&g_w53_100fd008, 0, 0);
    return false;
}

// FUNCTION: Game.dll 0x10053f40 _FUN_10053f40@20 size=20
// RELOC: 0x02 DIR32 _g_w53_101435c8
// RELOC: 0x10 DIR32 __imp__RegOpenKeyExW@20
extern "C" long __stdcall FUN_10053f40(void* hKey, const wchar_t* lpSubKey,
                                       unsigned long ulOptions, unsigned long samDesired,
                                       void* phkResult) {
    if ((g_w53_101435c8 & 8) == 0) {
        return 0;
    }
    return RegOpenKeyExW(hKey, lpSubKey, ulOptions, samDesired, phkResult);
}

// ---------------------------------------------------------------------------
// Map increment helpers sharing map::operator[] at 0x1003c700.
// ---------------------------------------------------------------------------

namespace wave53 {

struct Map {
    u8 m_pad[0x20];
    int* __thiscall at(const u32& key);
};

struct MapHolder {
    u8 m_pad00[0x3c];
    Map m_map1;              // +0x3c
    Map m_map2;              // +0x5c
    int addLow(u32 key, int delta);
    int addHigh(u32 key, int delta);
};

// FUNCTION: Game.dll 0x1003b180 ?addLow@MapHolder@wave53@@QAEHIH@Z size=24
// RELOC: 0x09 REL32 ?at@Map@wave53@@QAEPAHABI@Z
int MapHolder::addLow(u32 key, int delta) {
    int* p = m_map1.at(key);
    *p += delta;
    return *p;
}

// FUNCTION: Game.dll 0x1003b200 ?addHigh@MapHolder@wave53@@QAEHIH@Z size=24
// RELOC: 0x09 REL32 ?at@Map@wave53@@QAEPAHABI@Z
int MapHolder::addHigh(u32 key, int delta) {
    int* p = m_map2.at(key);
    *p += delta;
    return *p;
}

} // namespace wave53

// ---------------------------------------------------------------------------
// wcsicmp wrappers
// ---------------------------------------------------------------------------

struct WStr400 {
    u8 m_pad[0x400];
    u32 m_valid;
};
DECOMP_OFFSET_ASSERT(WStr400, m_valid, 0x400);

struct WHolder {
    WStr400* p;
};

// FUNCTION: Game.dll 0x1001b1a0 _FUN_1001b1a0 size=54
// RELOC: 0x32 DIR32 __imp___wcsicmp
extern "C" int __cdecl FUN_1001b1a0(const WHolder* a, const WHolder* b) {
    if (a->p->m_valid == 0) {
        return -1;
    }
    if (b->p->m_valid == 0) {
        return 1;
    }
    return _wcsicmp(reinterpret_cast<const wchar_t*>(a->p),
                    reinterpret_cast<const wchar_t*>(b->p));
}

struct WStrSSO {
    u8 m_pad[0x20];
    union {
        wchar_t m_buf[10];
        wchar_t* m_ptr;
    };
    u32 m_size; // +0x34
};
DECOMP_OFFSET_ASSERT(WStrSSO, m_size, 0x34);

static __forceinline const wchar_t* wstr_cstr(const WStrSSO* s) {
    if (s->m_size >= 8) {
        return s->m_ptr;
    }
    return s->m_buf;
}

// FUNCTION: Game.dll 0x100337d0 _FUN_100337d0 size=53
// RELOC: 0x31 DIR32 __imp___wcsicmp
extern "C" int __cdecl FUN_100337d0(const WStrSSO* a, const WStrSSO* b) {
    return _wcsicmp(wstr_cstr(a), wstr_cstr(b));
}

// ---------------------------------------------------------------------------
// Steam logout/connect byte setter + debug_output wrappers
// ---------------------------------------------------------------------------

struct SteamLogoutObj {
    u8 m_pad[0x1d0];
    u8 m_flag;
    void FUN_10076fc0(int unused);
    void FUN_10076fe0(int unused);
};
DECOMP_OFFSET_ASSERT(SteamLogoutObj, m_flag, 0x1d0);

// FUNCTION: Game.dll 0x10076fc0 ?FUN_10076fc0@SteamLogoutObj@@QAEXH@Z size=21
// RELOC: 0x01 DIR32 _g_w53_str_100fec14
// RELOC: 0x0d REL32 _FUN_1000ada0
void SteamLogoutObj::FUN_10076fc0(int unused) {
    m_flag = 0;
    FUN_1000ada0(g_w53_str_100fec14);
}

// FUNCTION: Game.dll 0x10076fe0 ?FUN_10076fe0@SteamLogoutObj@@QAEXH@Z size=21
// RELOC: 0x01 DIR32 _g_w53_str_100fec4c
// RELOC: 0x0d REL32 _FUN_1000ada0
void SteamLogoutObj::FUN_10076fe0(int unused) {
    m_flag = 0;
    FUN_1000ada0(g_w53_str_100fec4c);
}

// ---------------------------------------------------------------------------
// Global-object float forwarder and conditionally forwarded call
// ---------------------------------------------------------------------------

struct GlobalObj;

extern "C" GlobalObj** g_w53_global_10119854; // Game.dll 0x10119854

struct GlobalObj {
    u8 m_pad[8];
    int m_state;
    u8 m_pad0C[0xa4 - 0x0c];
    int m_fieldA4;
    void __thiscall Eat(float x);
};
DECOMP_OFFSET_ASSERT(GlobalObj, m_state, 0x08);
DECOMP_OFFSET_ASSERT(GlobalObj, m_fieldA4, 0xa4);

// FUNCTION: Game.dll 0x1007ade0 _FUN_1007ade0@4 size=23
// RELOC: 0x01 DIR32 _g_w53_global_10119854
// RELOC: 0x10 REL32 ?Eat@GlobalObj@wave53@@QAEXM@Z
extern "C" void __stdcall FUN_1007ade0(float x) {
    (*g_w53_global_10119854)->Eat(x);
}

// ---------------------------------------------------------------------------
// 0x1003daa0: clear field +0x54 of object from singleton getter.
// ---------------------------------------------------------------------------

struct SlotObj {
    u8 m_pad[0x54];
    int m_field54;
};

// FUNCTION: Game.dll 0x1003daa0 _FUN_1003daa0@8 size=24
// RELOC: 0x01 REL32 _FUN_10049cc0
extern "C" bool __stdcall FUN_1003daa0(int, int) {
    void** slot = FUN_10049cc0();
    void** const* slotView = &slot;
    if (**slotView == 0) {
        return false;
    }
    void** const* slotView2 = &slot;
    SlotObj* obj = reinterpret_cast<SlotObj*>(**slotView2);
    obj->m_field54 = 0;
    return false;
}

// ---------------------------------------------------------------------------
// Second batch: standard-ABI wrappers, containers and atomics.
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x10013e20 _FUN_10013e20@4 size=18
// RELOC: 0x08 REL32 _FUN_1009ff10
extern "C" void __cdecl FUN_1009ff10(void*, int);
extern "C" void __stdcall FUN_10013e20(void* p) {
    FUN_1009ff10(p, 2);
}

// ---------------------------------------------------------------------------
// 0x1005dfd0: virtual interface call wrapper.
// ---------------------------------------------------------------------------

struct I5DFD0 {
    virtual void v0(int);
    virtual void v1();
    virtual bool v2(int a, int b, int c);
};

// FUNCTION: Game.dll 0x1005dfd0 _FUN_1005dfd0@16 size=47
extern "C" void __stdcall FUN_1005dfd0(int a, int b, int c, I5DFD0* obj) {
    if (!obj->v2(a, b, c)) {
        obj->v0(1);
    }
}

// ---------------------------------------------------------------------------
// 0x10087550 / 0x10087e50: Interlocked lock-free object release helpers.
// ---------------------------------------------------------------------------

extern "C" u32 g_w53_1013e4b8; // Game.dll 0x1013e4b8
extern "C" u32 g_w53_1013e4c0; // Game.dll 0x1013e4c0
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedCompareExchange(long*, long, long);
extern "C" __declspec(dllimport) long __stdcall InterlockedExchangeAdd(long*, long);

// FUNCTION: Game.dll 0x10087550 _FUN_10087550 size=85
// RELOC: 0x08 DIR32 __imp__InterlockedIncrement@4
// RELOC: 0x2f DIR32 __imp__InterlockedCompareExchange@12
// RELOC: 0x43 DIR32 __imp__InterlockedExchangeAdd@8
extern "C" u32* __cdecl FUN_10087550(u32* param_1) {
    u32 comparand;
    u32 obj;
    u32 v;
    do {
        comparand = *param_1;
        obj = comparand & 0xffff0000u;
        if (obj == 0) {
            return 0;
        }
        v = static_cast<u32>(InterlockedIncrement(reinterpret_cast<long*>(param_1 + 2)));
        v = static_cast<u32>(InterlockedCompareExchange(
            reinterpret_cast<long*>(param_1),
            static_cast<long>((v & 0xffffu) | *reinterpret_cast<u32*>(obj + 0x40)),
            static_cast<long>(comparand)));
    } while (v != comparand);
    InterlockedExchangeAdd(reinterpret_cast<long*>(param_1 + 1),
                           -*reinterpret_cast<int*>(obj + 0x18));
    return reinterpret_cast<u32*>(obj);
}

// FUNCTION: Game.dll 0x10087e50 _FUN_10087e50 size=76
// RELOC: 0x04 DIR32 __imp__InterlockedIncrement@4
// RELOC: 0x11 DIR32 _g_w53_1013e4b8
// RELOC: 0x27 DIR32 _g_w53_1013e4c0
// RELOC: 0x37 DIR32 _g_w53_1013e4b8
// RELOC: 0x3d DIR32 __imp__InterlockedCompareExchange@12
extern "C" u32 __cdecl FUN_10087e50() {
    u32 comparand;
    u32 base;
    u32 v;
    do {
        comparand = g_w53_1013e4b8;
        base = g_w53_1013e4b8 & 0xfffffe00u;
        if (base == 0) {
            break;
        }
        u32 val = *reinterpret_cast<u32*>(base + 0x484);
        v = static_cast<u32>(InterlockedIncrement(reinterpret_cast<long*>(&g_w53_1013e4c0)));
        v = static_cast<u32>(InterlockedCompareExchange(
            reinterpret_cast<long*>(&g_w53_1013e4b8),
            static_cast<long>((v & 0x1ffu) | val), static_cast<long>(comparand)));
    } while (v != comparand);
    return base;
}


// ---------------------------------------------------------------------------
// 0x1007bed0: SendMessageW(WM_CLOSE) wrapper; 0x10088880: VirtualFree wrapper.
// ---------------------------------------------------------------------------

extern "C" __declspec(dllimport) long __stdcall SendMessageW(void* hWnd, unsigned int msg,
                                                            unsigned int wParam, long lParam);
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* p, unsigned int size,
                                                          unsigned int type);
extern "C" void* __cdecl FUN_100e7030();

// FUNCTION: Game.dll 0x1007bed0 _FUN_1007bed0@8 size=40
// RELOC: 0x07 REL32 _FUN_100e7030
// RELOC: 0x0e DIR32 __imp__SendMessageW@16
// RELOC: 0x13 DIR32 _g_w53_global_10119854
extern "C" bool __stdcall FUN_1007bed0(int, int) {
    SendMessageW(FUN_100e7030(), 0x10, 0, 0);
    (*g_w53_global_10119854)->m_fieldA4 = 0;
    return false;
}

// FUNCTION: Game.dll 0x10088880 _FUN_10088880 size=68
// RELOC: 0x3f DIR32 __imp__VirtualFree@12
extern "C" void __cdecl FUN_10088880(void* p, u32 size, int n, int flag) {
    if (flag != 0 && n != 0) {
        p = reinterpret_cast<void*>(reinterpret_cast<char*>(p) - (n << 3));
    }
    VirtualFree(p, flag != 0 ? 0 : size, flag != 0 ? 0x8000u : 0x4000u);
}

// ---------------------------------------------------------------------------
// 0x1004f920: global hook/vtable state initializer.
// ---------------------------------------------------------------------------

extern "C" {
u32 g_w53_10143728;
u8 g_w53_10104390;
u8 g_w53_100fd004;
u32 g_w53_10117a70;
void (*g_w53_1013ebf8)();
void (*g_w53_fn_1013eac4)(int);
void __cdecl FUN_100b4720();
void __cdecl FUN_1004f990();
void __cdecl FUN_1005e850();
}

// FUNCTION: Game.dll 0x1004f920 _FUN_1004f920 size=67
// RELOC: 0x02 DIR32 _g_w53_10143728
// RELOC: 0x06 DIR32 _g_w53_10104390
// RELOC: 0x0b REL32 _FUN_100b4720
// RELOC: 0x13 DIR32 _g_w53_fn_1013eac4
// RELOC: 0x1c DIR32 _g_w53_10143728
// RELOC: 0x20 DIR32 _g_w53_100fd004
// RELOC: 0x26 DIR32 _g_w53_10117a70
// RELOC: 0x30 DIR32 _g_w53_1013ebf8
// RELOC: 0x34 DIR32 _FUN_1005e850
// RELOC: 0x39 REL32 _FUN_1004f990
// RELOC: 0x3e DIR32 _g_w53_10143728
extern "C" u32* __cdecl FUN_1004f920() {
    g_w53_10143728 = reinterpret_cast<u32>(&g_w53_10104390);
    FUN_100b4720();
    g_w53_fn_1013eac4(1);
    g_w53_10143728 = reinterpret_cast<u32>(&g_w53_100fd004);
    g_w53_10117a70 = 0x00c285a8u;
    g_w53_1013ebf8 = FUN_1005e850;
    FUN_1004f990();
    return &g_w53_10143728;
}

// ---------------------------------------------------------------------------
// 0x1000f200: thiscall field copy + vector init.
// ---------------------------------------------------------------------------

struct C12 {
    u32 a;
    u32 b;
    u32 c;
};

extern "C" const C12 g_w53_const_1013eed0; // Game.dll 0x1013eed0

struct F200Blob {
    u8 m_pad00[0x1c];
    float m_1c;
    float m_20;
    u32 m_copyDst[0x10]; // +0x24
    u32 m_copySrc[0x10]; // +0x64
    u8 m_padA4[0xe4 - 0xa4];
    C12 m_tail;          // +0xe4
    void FUN_1000f200(const float* src);
};
DECOMP_OFFSET_ASSERT(F200Blob, m_1c, 0x1c);
DECOMP_OFFSET_ASSERT(F200Blob, m_copyDst, 0x24);
DECOMP_OFFSET_ASSERT(F200Blob, m_copySrc, 0x64);
DECOMP_OFFSET_ASSERT(F200Blob, m_tail, 0xe4);

// FUNCTION: Game.dll 0x1000f200 ?FUN_1000f200@F200Blob@@QAEXPBM@Z size=65
// RELOC: 0x26 DIR32 _g_w53_const_1013eed0
// RELOC: 0x34 DIR32 _g_w53_const_1013eed0
void F200Blob::FUN_1000f200(const float* src) {
    memcpy(m_copyDst, m_copySrc, sizeof(m_copyDst));
    m_1c = src[0];
    m_20 = src[1];
    m_tail = g_w53_const_1013eed0;
}

// ---------------------------------------------------------------------------
// 0x10019a90: dialog reset helper.
// ---------------------------------------------------------------------------

struct Dialog19A90 {
    u8 m_pad00[0x30];
    u8 m_30;
    u8 m_pad31[0x38 - 0x31];
    u32 m_38;
};

extern "C" {
void** __cdecl FUN_1001b080();
u8* g_w53_ptr_00ccf03c; // Game.dll 0x00ccf03c
}

// FUNCTION: Game.dll 0x10019a90 _FUN_10019a90@8 size=84
// RELOC: 0x01 REL32 _FUN_1001b080
// RELOC: 0x36 DIR32 _g_w53_ptr_00ccf03c
// RELOC: 0x48 DIR32 _g_w53_ptr_00ccf03c
extern "C" bool __stdcall FUN_10019a90(int mode, int) {
    void** slot = FUN_1001b080();
    if (*slot != 0) {
        void** const* slotView = &slot;
        void* raw = **slotView;
        Dialog19A90* d = raw ? reinterpret_cast<Dialog19A90*>(reinterpret_cast<char*>(raw) - 0x28) : 0;
        d->m_38 = 0;
        if (mode == 1) {
            void* raw2 = *slot;
            Dialog19A90* d2 = raw2 ? reinterpret_cast<Dialog19A90*>(reinterpret_cast<char*>(raw2) + (-0x28)) : 0;
            d2->m_30 = 1;
            g_w53_ptr_00ccf03c[0x40] = 1;
        }
    }
    return false;
}

// FUNCTION: Game.dll 0x10019a40 _FUN_10019a40@8 size=79
// RELOC: 0x01 REL32 _FUN_1001b080
// RELOC: 0x3f REL32 _FUN_100e7030
// RELOC: 0x46 DIR32 __imp__SendMessageW@16
extern "C" bool __stdcall FUN_10019a40(int mode, int) {
    void** slot = FUN_1001b080();
    if (*slot != 0) {
        void** const* slotView = &slot;
        void* raw = **slotView;
        Dialog19A90* d = raw ? reinterpret_cast<Dialog19A90*>(reinterpret_cast<char*>(raw) - 0x28) : 0;
        d->m_38 = 0;
        if (mode == 1) {
            void* raw2 = *slot;
            Dialog19A90* d2 = raw2 ? reinterpret_cast<Dialog19A90*>(reinterpret_cast<char*>(raw2) + (-0x28)) : 0;
            d2->m_30 = 1;
            SendMessageW(FUN_100e7030(), 0x10, 1, 0);
        }
    }
    return false;
}

// ---------------------------------------------------------------------------
// 0x1002aaa0: virtual save_id lookup + atoi wrapper.
// ---------------------------------------------------------------------------

extern "C" __declspec(dllimport) int __cdecl atoi(const char*);
extern "C" const char g_w53_str_100fbe10[];

struct SaveReader2AAA0 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual char* getValue(int a, int b, const char* key);
    int readSaveId(int a, int b);
};

// FUNCTION: Game.dll 0x1002aaa0 ?readSaveId@SaveReader2AAA0@@QAEHHH@Z size=49
// RELOC: 0x0a DIR32 _g_w53_str_100fbe10
// RELOC: 0x22 DIR32 __imp__atoi
int SaveReader2AAA0::readSaveId(int a, int b) {
    char* s = getValue(a, b, g_w53_str_100fbe10);
    if (s == 0 || *s == '\0') {
        return 0;
    }
    return atoi(s);
}
