// SpinTires.exe standalone unannotated standard-prologue functions, block w45_solo1.
// Candidate list: /tmp/opencode/solo_w45_1.tsv (423 functions, 80,452 B).
// Every RELOC is pinned from the target instruction stream.
#include "../include/exe/w45_solo1.h"

extern "C" __declspec(dllimport) unsigned long __stdcall SetLastError(unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void*);
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned long, unsigned long);
extern "C" __declspec(dllimport) void* __stdcall LoadLibraryExW(const wchar_t*, void*, unsigned long);
extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleW(const wchar_t*);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void*, const char*);
extern "C" __declspec(dllimport) void* __stdcall CreateFileW(const wchar_t*, unsigned long, unsigned long, void*, unsigned long, unsigned long, void*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) int __stdcall CreateProcessW(const wchar_t*, wchar_t*, void*, void*, int, unsigned long, void*, const wchar_t*, void*, void*);
extern "C" __declspec(dllimport) int __stdcall CreateProcessA(const char*, char*, void*, void*, int, unsigned long, void*, const char*, void*, void*);

extern "C" unsigned int __cdecl FUN_00594866(const wchar_t*);   // wcslen import thunk
extern "C" int __cdecl FUN_005947a4(int);                       // isalpha import thunk
extern "C" void* __cdecl FUN_005927e0(const char*);
extern "C" void* __cdecl FUN_00592710(const char*);
extern "C" int __cdecl FUN_00592ef0(void*, void*);
extern "C" void* __cdecl FUN_00591f80(void*, void*, void*);
extern "C" void* __cdecl FUN_005920a0(void*, void*, void*);
extern "C" int __cdecl FUN_00592260(void*, void*, void*);
extern "C" int __cdecl FUN_005929a0(const wchar_t*);
extern "C" int __cdecl FUN_005937c0(const char*, unsigned long);

#pragma optimize("", off)

// FUNCTION: SpinTires.exe 0x00592970 _FUN_00592970 size=34
extern "C" int __cdecl FUN_00592970(const unsigned short* p, unsigned short c) {
    if (p && *p == c) return 1;
    return 0;
}

// FUNCTION: SpinTires.exe 0x005928a0 _FUN_005928a0 size=90
// RELOC: 0x21 REL32 _FUN_00594866
extern "C" int __cdecl FUN_005928a0(const wchar_t* s) {
    if (s) {
        unsigned int i = 0;
        for (; i < FUN_00594866(s); ++i)
            if (s[i] == L'\\' || s[i] == L'/') return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00592900 _FUN_00592900 size=108
// RELOC: 0x32 REL32 _FUN_005947a4
extern "C" int __cdecl FUN_00592900(const wchar_t* s) {
    if (!s) return 0;
    if (s[0] == L'\\' || s[0] == L'/') return 1;
    if (FUN_005947a4(s[0]) && s[1] == L':' && (s[2] == L'\\' || s[2] == L'/'))
        return 1;
    return 0;
}

// FUNCTION: SpinTires.exe 0x005932a0 _FUN_005932a0 size=72
// RELOC: 0x1e DIR32 __imp__CreateFileW@28
// RELOC: 0x3d DIR32 __imp__CloseHandle@4
extern "C" int __cdecl FUN_005932a0(const wchar_t* path) {
    void* h = CreateFileW(path, 0x80000000u, 0, 0, 3, 0x80u, 0);
    int ok = h != (void*)-1;
    if (ok) CloseHandle(h);
    return ok;
}

#pragma optimize("", off)

// FUNCTION: SpinTires.exe 0x00591d30 _FUN_00591d30 size=107
// RELOC: 0x11 DIR32 __imp__SetLastError@4
// RELOC: 0x1a REL32 _FUN_005928a0
// RELOC: 0x2c DIR32 __imp__SetLastError@4
// RELOC: 0x37 REL32 _FUN_00592710
// RELOC: 0x53 DIR32 __imp__GetModuleHandleW@4
// RELOC: 0x60 DIR32 __imp__LocalFree@4
extern "C" void* __cdecl FUN_00591d30(void* path) {
    void* result = 0;
    SetLastError(0);
    if (FUN_005928a0((const wchar_t*)path)) {
        SetLastError(0xa0u);
    } else {
        void* p = FUN_00592710((const char*)path);
        if (!path || p)
            result = GetModuleHandleW((const wchar_t*)p);
        LocalFree(p);
    }
    return result;
}

// FUNCTION: SpinTires.exe 0x00591da0 _FUN_00591da0 size=72
// RELOC: 0x12 REL32 _FUN_005927e0
// RELOC: 0x2d REL32 _FUN_00591d30
// RELOC: 0x3d DIR32 __imp__LocalFree@4
extern "C" void* __cdecl FUN_00591da0(void* path) {
    void* result = 0;
    void* wide = FUN_005927e0((const char*)path);
    if (!path || wide) result = FUN_00591d30(wide);
    LocalFree(wide);
    return result;
}

// FUNCTION: SpinTires.exe 0x00591df0 _FUN_00591df0 size=119
// RELOC: 0x11 DIR32 __imp__SetLastError@4
// RELOC: 0x1a REL32 _FUN_005928a0
// RELOC: 0x2c DIR32 __imp__SetLastError@4
// RELOC: 0x37 REL32 _FUN_00592710
// RELOC: 0x5f DIR32 __imp__LoadLibraryExW@12
// RELOC: 0x6c DIR32 __imp__LocalFree@4
extern "C" void* __cdecl FUN_00591df0(void* path, unsigned long flags) {
    void* result = 0;
    SetLastError(0);
    if (FUN_005928a0((const wchar_t*)path)) {
        SetLastError(0xa0u);
    } else {
        void* p = FUN_00592710((const char*)path);
        if (!path || p)
            result = LoadLibraryExW((const wchar_t*)p, 0, flags & 0xffffe0f7u);
        LocalFree(p);
    }
    return result;
}

// FUNCTION: SpinTires.exe 0x00591ec0 _FUN_00591ec0 size=97
// RELOC: 0x07 DIR32 __imp__SetLastError@4
// RELOC: 0x10 REL32 _FUN_00592900
// RELOC: 0x22 DIR32 __imp__SetLastError@4
// RELOC: 0x2f REL32 _FUN_005929a0
// RELOC: 0x41 DIR32 __imp__SetLastError@4
// RELOC: 0x5b DIR32 __imp__LoadLibraryExW@12
extern "C" void* __cdecl FUN_00591ec0(const wchar_t* path, unsigned long flags) {
    SetLastError(0);
    if (!FUN_00592900(path)) {
        SetLastError(0xa0u);
        return 0;
    }
    if (!FUN_005929a0(path)) {
        SetLastError(0xa1u);
        return 0;
    }
    return LoadLibraryExW(path, 0, flags & 0xffffe0f7u);
}

// FUNCTION: SpinTires.exe 0x00592050 _FUN_00592050 size=80
// RELOC: 0x12 REL32 _FUN_005927e0
// RELOC: 0x35 REL32 _FUN_00591f80
// RELOC: 0x45 DIR32 __imp__LocalFree@4
extern "C" void* __cdecl FUN_00592050(void* a, void* b, void* c) {
    void* result = 0;
    void* wide = FUN_005927e0((const char*)a);
    if (!a || wide) result = FUN_00591f80(wide, b, c);
    LocalFree(wide);
    return result;
}

// FUNCTION: SpinTires.exe 0x00592190 _FUN_00592190 size=99
// RELOC: 0x1e DIR32 __imp__SetLastError@4
// RELOC: 0x2b REL32 _FUN_005927e0
// RELOC: 0x48 REL32 _FUN_005920a0
// RELOC: 0x58 DIR32 __imp__LocalFree@4
extern "C" void* __cdecl FUN_00592190(void* a, void* b, void* c) {
    void* result = 0;
    void* wide = 0;
    if (!a) {
        SetLastError(0x57u);
        return 0;
    }
    wide = FUN_005927e0((const char*)a);
    if (wide) result = FUN_005920a0(wide, b, c);
    LocalFree(wide);
    return result;
}

// FUNCTION: SpinTires.exe 0x00592200 _FUN_00592200 size=87
// RELOC: 0x07 DIR32 __imp__SetLastError@4
// RELOC: 0x18 REL32 _FUN_00592260
// RELOC: 0x51 DIR32 __imp__CreateProcessW@40
extern "C" int __cdecl FUN_00592200(void* a1, void* a2, void* a3, void* a4,
                                     void* a5, void* a6, void* a7, void* a8,
                                     void* a9, void* a10, void* a11) {
    SetLastError(0);
    if (!FUN_00592260(a1, a2, a10)) return 0;
    return CreateProcessW((const wchar_t*)a1, (wchar_t*)a2, a3, a4, (int)a5,
                          (unsigned long)a6, a7, (const wchar_t*)a8, a9, a11);
}

// FUNCTION: SpinTires.exe 0x005923f0 _FUN_005923f0 size=126
// RELOC: 0x26 REL32 _FUN_00592ef0
// RELOC: 0x49 DIR32 __imp__SetLastError@4
// RELOC: 0x5c DIR32 __imp__GetLastError@0
// RELOC: 0x66 REL32 _FUN_005937c0
extern "C" int __cdecl FUN_005923f0(const char* path, int flags) {
    int out = 0;
    int result = 0;
    result = FUN_00592ef0((void*)path, flags ? (void*)&out : 0);
    if (result && flags && out == 0) {
        SetLastError(0x80092009u);
        result = 0;
    }
    if (result == 0) {
        if (!FUN_005937c0(path, GetLastError()))
            return 0;
    }
    return 1;
}

// FUNCTION: SpinTires.exe 0x00592470 _FUN_00592470 size=188
// RELOC: 0x18 DIR32 __imp__SetLastError@4
// RELOC: 0x27 REL32 _FUN_005927e0
// RELOC: 0x3c REL32 _FUN_005927e0
// RELOC: 0x53 REL32 _FUN_00592260
// RELOC: 0x64 DIR32 __imp__LocalFree@4
// RELOC: 0x6e DIR32 __imp__LocalFree@4
// RELOC: 0x7c DIR32 __imp__LocalFree@4
// RELOC: 0x86 DIR32 __imp__LocalFree@4
// RELOC: 0xb4 DIR32 __imp__CreateProcessA@40
extern "C" int __cdecl FUN_00592470(void* a1, void* a2, void* a3, void* a4,
                                     void* a5, void* a6, void* a7, void* a8,
                                     void* a9, void* a10, void* a11) {
    void* buf = 0;
    void* wide = 0;
    SetLastError(0);
    if (a1) buf = FUN_005927e0((const char*)a1);
    if (a2) wide = FUN_005927e0((const char*)a2);
    if (!FUN_00592260(buf, wide, a10)) {
        LocalFree(buf);
        LocalFree(wide);
        return 0;
    }
    LocalFree(buf);
    LocalFree(wide);
    return CreateProcessA((const char*)a1, (char*)a2, a3, a4, (int)a5,
                          (unsigned long)a6, a7, (const char*)a8, a9, a11);
}

#pragma optimize("", on)

extern "C" void __fastcall FUN_005953e0(void* self);
extern "C" int __fastcall FUN_005ac2e0(void* self);
extern "C" void* __cdecl FUN_005bd8c0(int kind);
extern "C" int __cdecl FUN_005c2260(int kind, void* out);
extern "C" void __fastcall FUN_00595ae0(void* dst, int v);
extern "C" int __cdecl FUN_005c2ec0(int a, int b, void* c, void* d);

// FUNCTION: SpinTires.exe 0x006dc940 ?m6dc940@W45_VtblObj@@QAEXXZ size=25
// RELOC: 0x08 DIR32 _g_bf7fb8
// RELOC: 0x0d REL32 @FUN_005953e0@4
// RELOC: 0x13 DIR32 _g_bece58
void W45_VtblObj::m6dc940() {
    void* p = m_14;
    m_vptr = (void*)g_bf7fb8;
    FUN_005953e0(p);
    m_vptr = (void*)g_bece58;
}

// FUNCTION: SpinTires.exe 0x006dcae0 ?m6dcae0@W45_VtblObj@@QAEXXZ size=37
// RELOC: 0x09 DIR32 _g_bf5f4c
// RELOC: 0x12 REL32 @FUN_005953e0@4
// RELOC: 0x19 DIR32 _g_bf5f2c
// RELOC: 0x1f DIR32 _g_bece58
void W45_VtblObj::m6dcae0() {
    void* p = m_14;
    m_10 = (void*)g_bf5f4c;
    if (p) FUN_005953e0(p);
    *(void**)this = (void*)g_bece58;
    m_10 = (void*)g_bf5f2c;
}

// FUNCTION: SpinTires.exe 0x006dd4c0 ?release@W45_Buf6dd4c0@@QAEXXZ size=65
// RELOC: 0x13 DIR32 _g_c9d034
// RELOC: 0x2b DIR32 _g_c9d034
void W45_Buf6dd4c0::release() {
    w45_u32 cap = m_58;
    m_54 = 0;
    if (!(cap & 0x80000000u)) {
        W45_AllocVtblO* vt = *(W45_AllocVtblO**)&g_c9d034;
        vt->m_free(&g_c9d034, m_50, (int)((cap & 0x3fffffffu) * 8u));
    }
    m_50 = 0;
    m_58 = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x006dd700 ?release@W45_Obj6dd700@@QAEXXZ size=109
// RELOC: 0x12 DIR32 _g_c9d034
// RELOC: 0x24 DIR32 _g_c9d034
// RELOC: 0x43 DIR32 _g_c9d034
// RELOC: 0x54 DIR32 _g_c9d034
// RELOC: 0x67 DIR32 _g_bece58
void W45_Obj6dd700::release() {
    w45_u32 cap = m_1c;
    w45_s32 zero = 0;
    m_18 = zero;
    if (!(cap & 0x80000000u)) {
        W45_AllocVtblO* vt = *(W45_AllocVtblO**)&g_c9d034;
        vt->m_free(&g_c9d034, m_14, (int)(cap & 0x3fffffffu));
    }
    m_14 = 0;
    m_1c = 0x80000000u;
    w45_u32* capSlot = &m_10;
    w45_u32** capView = &capSlot;
    cap = **capView;
    m_c = zero;
    if (!(cap & 0x80000000u)) {
        W45_AllocVtblO* vt = *(W45_AllocVtblO**)&g_c9d034;
        vt->m_free(&g_c9d034, m_08, (int)((cap & 0x3fffffffu) * 2u));
    }
    m_08 = 0;
    m_10 = 0x80000000u;
    *(void**)this = (void*)g_bece58;
    (void)zero;
}

// FUNCTION: SpinTires.exe 0x006deef0 ?release@W45_Obj6deef0@@QAEXXZ size=130
// RELOC: 0x12 DIR32 _g_c9d034
// RELOC: 0x26 DIR32 _g_c9d034
// RELOC: 0x52 DIR32 _g_c9d034
// RELOC: 0x62 DIR32 _g_c9d034
// RELOC: 0x76 DIR32 _g_bf5f2c
// RELOC: 0x7c DIR32 _g_bece58
void W45_Obj6deef0::release() {
    w45_u32 cap = m_48;
    w45_s32 zero = 0;
    m_44 = zero;
    if (!(cap & 0x80000000u)) {
        W45_AllocVtblO* vt = *(W45_AllocVtblO**)&g_c9d034;
        vt->m_free(&g_c9d034, m_40, (int)((cap & 0x3fffffffu) * 2u));
    }
    m_40 = 0;
    m_48 = 0x80000000u;
    w45_u32* capSlot = &m_3c;
    w45_u32** capView = &capSlot;
    cap = **capView;
    m_38 = zero;
    if (!(cap & 0x80000000u)) {
        void* p = m_34;
        w45_u32 n = (cap & 0x3fffffffu) * 56u;
        W45_AllocVtblO* vt = *(W45_AllocVtblO**)&g_c9d034;
        vt->m_free(&g_c9d034, p, (int)n);
    }
    m_34 = 0;
    m_3c = 0x80000000u;
    m_10 = (void*)g_bf5f2c;
    *(void**)this = (void*)g_bece58;
    (void)zero;
}

// FUNCTION: SpinTires.exe 0x005c21b0 _FUN_005c21b0 size=32
// RELOC: 0x0e REL32 @FUN_005ac2e0@4
// RELOC: 0x14 REL32 _FUN_005bd8c0
extern "C" int __cdecl FUN_005c21b0(int kind, void* p) {
    if (kind == 0x19) return FUN_005ac2e0(p);
    return *(short*)((char*)FUN_005bd8c0(kind) + 8);
}

// FUNCTION: SpinTires.exe 0x005c2230 _FUN_005c2230 size=42
extern "C" void __cdecl FUN_005c2230(int kind, void* out, short v) {
    switch (kind) {
    case 0x20: *(short*)out = v; break;
    case 0x0b: *(int*)out = (int)v << 16; break;
    }
}

// FUNCTION: SpinTires.exe 0x005c2310 _FUN_005c2310 size=48
// RELOC: 0x15 REL32 _FUN_005c2260
// RELOC: 0x28 REL32 _FUN_005c2260
extern "C" int __cdecl FUN_005c2310(int kind, void* a, void* b) {
    switch (kind) {
    default: return FUN_005c2260(kind, b);
    case 0x18:
    case 0x1f: return FUN_005c2260((int)a, b);
    }
}

// FUNCTION: SpinTires.exe 0x005c2480 _FUN_005c2480 size=40
// RELOC: 0x18 REL32 @FUN_00595ae0@8
extern "C" void __cdecl FUN_005c2480(int kind, void* dst, int v) {
    switch (kind) {
    case 0x21: FUN_00595ae0(dst, v); break;
    case 0x1d: *(int*)dst = v; break;
    }
}

// FUNCTION: SpinTires.exe 0x005c2cf0 _FUN_005c2cf0 size=34
extern "C" int __cdecl FUN_005c2cf0(int kind, void* p) {
    switch (kind) {
    case 0x1d: return *(int*)p & ~1;
    case 0x21: { int* q = (int*)p; return *q; }
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x005c2fd0 _FUN_005c2fd0 size=94
// RELOC: 0x37 REL32 _FUN_005c2ec0
// RELOC: 0x56 REL32 _FUN_005c2ec0
extern "C" int __cdecl FUN_005c2fd0(int kind, int a, void* b, void* c, void* d) {
    switch (kind) {
    case 0x14: return FUN_005c2ec0(a, *(int*)d, b, c);
    case 0x19: return FUN_005c2ec0(a, *(int*)c, b, d);
    case 0x1c: return FUN_005c2ec0(*(int*)d, *(int*)c, b, (void*)a);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x007643f0 _FUN_007643f0 size=38
// RELOC: 0x14 DIR32 _g_c02c70
// RELOC: 0x19 REL32 ?init@W45_Ctor7643@@QAEHUW45_Zero4@@@Z
// RELOC: 0x1e DIR32 _g_c02c90
extern "C" void* __cdecl FUN_007643f0() {
    W45_Buf20 s;
    W45_Zero4 zero = { 0 };
    *(void**)&s.b[0] = (void*)g_c02c70;
    ((W45_Ctor7643*)&s.b[0x14])->init(zero);
    return (void*)g_c02c90;
}

// FUNCTION: SpinTires.exe 0x00764bd0 _FUN_00764bd0 size=36
// RELOC: 0x14 DIR32 _g_c03330
// RELOC: 0x19 REL32 ?init@W45_Ctor7643@@QAEHUW45_Zero4@@@Z
extern "C" void* __cdecl FUN_00764bd0() {
    W45_Buf50 s;
    W45_Zero4 zero = { 0 };
    *(void**)&s.b[0] = (void*)g_c03330;
    ((W45_Ctor7643*)&s.b[0x38])->init(zero);
    return *(void**)&s.b[0];
}

// FUNCTION: SpinTires.exe 0x00764af0 _FUN_00764af0 size=59
// RELOC: 0x20 DIR32 _g_c032c0
// RELOC: 0x2e REL32 ?init@W45_Ctor7643@@QAEHUW45_Zero4@@@Z
// RELOC: 0x33 DIR32 _g_c03314
extern "C" void* __cdecl FUN_00764af0() {
    W45_Buf50 s;
    W45_Zero4 zero = { 0 };
    *(short*)&s.b[0x24] = 0;
    *(void**)&s.b[0] = (void*)g_c032c0;
    *(int*)&s.b[0x20] = 0;
    *(unsigned short*)&s.b[0x26] = 0x8000u;
    ((W45_Ctor7643*)&s.b[0x28])->init(zero);
    return (void*)g_c03314;
}

// FUNCTION: SpinTires.exe 0x00764b70 _FUN_00764b70 size=57
// RELOC: 0x20 DIR32 _g_c032c0
// RELOC: 0x2e REL32 ?init@W45_Ctor7643@@QAEHUW45_Zero4@@@Z
extern "C" void* __cdecl FUN_00764b70() {
    W45_Buf40 s;
    W45_Zero4 zero = { 0 };
    *(short*)&s.b[0x24] = 0;
    *(void**)&s.b[0] = (void*)g_c032c0;
    *(int*)&s.b[0x20] = 0;
    *(unsigned short*)&s.b[0x26] = 0x8000u;
    ((W45_Ctor7643*)&s.b[0x28])->init(zero);
    return *(void**)&s.b[0];
}

#define W45_SCRATCH_CTOR(NAME, BUF, CTOR)                    \
    extern "C" void* __cdecl NAME() {                        \
        BUF s;                                               \
        W45_Zero4 zero = { 0 };                              \
        ((CTOR*)&s.b[0])->init(zero);                        \
        return *(void**)&s.b[0];                             \
    }

// FUNCTION: SpinTires.exe 0x006dbd60 _FUN_006dbd60 size=31
// RELOC: 0x14 REL32 ?init@W45_Ctor6dc740@@QAEHUW45_Zero4@@@Z
W45_SCRATCH_CTOR(FUN_006dbd60, W45_Buf100, W45_Ctor6dc740)

// FUNCTION: SpinTires.exe 0x006ddbd0 _FUN_006ddbd0 size=31
// RELOC: 0x14 REL32 ?init@W45_Ctor709020@@QAEHUW45_Zero4@@@Z
W45_SCRATCH_CTOR(FUN_006ddbd0, W45_BufE0, W45_Ctor709020)

// FUNCTION: SpinTires.exe 0x006de2a0 _FUN_006de2a0 size=31
// RELOC: 0x14 REL32 ?init@W45_Ctor70a730@@QAEHUW45_Zero4@@@Z
W45_SCRATCH_CTOR(FUN_006de2a0, W45_Buf110, W45_Ctor70a730)

// FUNCTION: SpinTires.exe 0x006ded70 _FUN_006ded70 size=30
// RELOC: 0x11 REL32 ?init@W45_Ctor7102e0@@QAEHUW45_Zero4@@@Z
// RELOC: 0x16 DIR32 _g_bfa1bc
extern "C" void* __cdecl FUN_006ded70() {
    W45_Buf60 s;
    W45_Zero4 zero = { 0 };
    ((W45_Ctor7102e0*)&s.b[0])->init(zero);
    return (void*)g_bfa1bc;
}

extern "C" void __cdecl FUN_006c7180(void*);
extern "C" void __cdecl FUN_006c7c90(void*);
extern "C" void __cdecl FUN_006fce60(void*);
extern "C" void __cdecl FUN_00712c50(void*);
extern "C" void __cdecl FUN_0071e8d0(void*);
extern "C" void __cdecl FUN_0072f280(void*);

#define W45_FAM_BODY(INIT, A, B, FLAG)                       \
    W45_Buf40Init s;                                         \
    w45_u32 zero = 0;                                        \
    *(unsigned char*)&s.b[0x34] = 0;                         \
    *(unsigned char*)&s.b[0x35] = 0;                         \
    *(unsigned char*)&s.b[0x36] = 0;                         \
    *(w45_u32*)&s.b[0x18] = zero;                            \
    *(w45_u32*)&s.b[0x1c] = zero;                            \
    *(w45_u32*)&s.b[0x20] = zero;                            \
    *(w45_u32*)&s.b[0x24] = zero;                            \
    *(w45_u32*)&s.b[0x2c] = zero;                            \
    *(w45_u32*)&s.b[0x30] = zero;                            \
    INIT(s.b);                                               \
    ((W45_FamHost*)self)->call(s.b, (A), (B));               \
    FLAG;

#define W45_FAM_DEF(NAME, INIT, A, B, FLAG)                  \
    extern "C" void __cdecl NAME(void* self) { W45_FAM_BODY(INIT, A, B, FLAG) }

// FUNCTION: SpinTires.exe 0x006c71e0 _FUN_006c71e0 size=87
// RELOC: 0x34 REL32 _FUN_006c7180
// RELOC: 0x48 REL32 ?call@W45_FamHost@@QAEXPAXHH@Z
// RELOC: 0x4e DIR32 _g_cc1c58
W45_FAM_DEF(FUN_006c71e0, FUN_006c7180, 0x13, 0x11, g_cc1c58 = 1)

// FUNCTION: SpinTires.exe 0x006c7cf0 _FUN_006c7cf0 size=87
// RELOC: 0x34 REL32 _FUN_006c7c90
// RELOC: 0x48 REL32 ?call@W45_FamHost@@QAEXPAXHH@Z
// RELOC: 0x4e DIR32 _g_cc1c59
W45_FAM_DEF(FUN_006c7cf0, FUN_006c7c90, 0x11, 0x11, g_cc1c59 = 1)

// FUNCTION: SpinTires.exe 0x006fcec0 _FUN_006fcec0 size=80
// RELOC: 0x34 REL32 _FUN_006fce60
// RELOC: 0x48 REL32 ?call@W45_FamHost@@QAEXPAXHH@Z
W45_FAM_DEF(FUN_006fcec0, FUN_006fce60, -1, 9, ((void)0))

// FUNCTION: SpinTires.exe 0x00712cb0 _FUN_00712cb0 size=80
// RELOC: 0x34 REL32 _FUN_00712c50
// RELOC: 0x48 REL32 ?call@W45_FamHost@@QAEXPAXHH@Z
W45_FAM_DEF(FUN_00712cb0, FUN_00712c50, -1, 8, ((void)0))

// FUNCTION: SpinTires.exe 0x0071e900 _FUN_0071e900 size=80
// RELOC: 0x34 REL32 _FUN_0071e8d0
// RELOC: 0x48 REL32 ?call@W45_FamHost@@QAEXPAXHH@Z
W45_FAM_DEF(FUN_0071e900, FUN_0071e8d0, 0x13, 7, ((void)0))

// FUNCTION: SpinTires.exe 0x0072f2c0 _FUN_0072f2c0 size=80
// RELOC: 0x34 REL32 _FUN_0072f280
// RELOC: 0x48 REL32 ?call@W45_FamHost@@QAEXPAXHH@Z
W45_FAM_DEF(FUN_0072f2c0, FUN_0072f280, 4, 4, ((void)0))

extern "C" int __stdcall FUN_006af7e0(void*, void*, int);
extern "C" void __cdecl FUN_00730150(void*);
extern "C" void __cdecl FUN_0073f750(void*);
extern "C" void __stdcall FUN_00783ad0(void*);
extern "C" void __stdcall FUN_00780d10(W45_Byte1, W45_Obj7647*);
extern "C" void __stdcall FUN_007a2fa0(W45_Byte1, W45_Obj7647*);
extern "C" void __cdecl FUN_0078c6d0(void*, W45_Obj7861*, W45_Obj7861*);

// FUNCTION: SpinTires.exe 0x006a4240 _FUN_006a4240 size=31
// RELOC: 0x17 REL32 _FUN_006af7e0@12
extern "C" int __cdecl FUN_006a4240(W45_Obj7646* p, void* a, void* b) {
    if (p && p->m_vptr) return FUN_006af7e0(a, b, 1);
    return 0;
}

// FUNCTION: SpinTires.exe 0x00730180 _FUN_00730180 size=47
// RELOC: 0x12 REL32 _FUN_00730150
// RELOC: 0x27 REL32 ?call@W45_HostF8230@@QAEXPAXHH@Z
extern "C" void __cdecl FUN_00730180(void* self) {
    W45_St14 s;
    s.m_10 = 0;
    s.m_11 = 0;
    FUN_00730150(&s);
    ((W45_HostF8230*)self)->call(&s, 4, 4);
}

// FUNCTION: SpinTires.exe 0x0073f780 _FUN_0073f780 size=47
// RELOC: 0x12 REL32 _FUN_0073f750
// RELOC: 0x27 REL32 ?call@W45_HostF8230@@QAEXPAXHH@Z
extern "C" void __cdecl FUN_0073f780(void* self) {
    W45_St14 s;
    s.m_10 = 0;
    s.m_11 = 0;
    FUN_0073f750(&s);
    ((W45_HostF8230*)self)->call(&s, 0x13, 0x13);
}

// FUNCTION: SpinTires.exe 0x00764660 _FUN_00764660 size=34
// RELOC: 0x0f DIR32 _g_c02f54
// RELOC: 0x1d REL32 _FUN_00783ad0@4
extern "C" void __cdecl FUN_00764660(W45_Obj7646* p, int flag) {
    if (!p) return;
    p->m_vptr = (void*)g_c02f54;
    W45_Sub7646* q = (W45_Sub7646*)((char*)p + 0xc);
    if (flag) FUN_00783ad0(q->m_14);
}

// FUNCTION: SpinTires.exe 0x00764740 _FUN_00764740 size=42
// RELOC: 0x0f DIR32 _g_c03094
// RELOC: 0x25 REL32 _FUN_00780d10@8
extern "C" void __cdecl FUN_00764740(W45_Obj7647* p, int flag) {
    if (!p) return;
    p->m_vptr = (void*)g_c03094;
    if (!flag) return;
    if (!p->m_126) return;
    W45_Byte1 one;
    one.v = 1;
    FUN_00780d10(one, p);
}

// FUNCTION: SpinTires.exe 0x00764850 _FUN_00764850 size=42
// RELOC: 0x0f DIR32 _g_c03224
// RELOC: 0x25 REL32 _FUN_007a2fa0@8
extern "C" void __cdecl FUN_00764850(W45_Obj7647* p, int flag) {
    if (!p) return;
    p->m_vptr = (void*)g_c03224;
    if (!flag) return;
    if (!p->m_126) return;
    W45_Byte1 one;
    one.v = 1;
    FUN_007a2fa0(one, p);
}

// FUNCTION: SpinTires.exe 0x00786110 _FUN_00786110 size=55
// RELOC: 0x2f REL32 _FUN_0078c6d0
extern "C" void __cdecl FUN_00786110(W45_Obj7861* a, W45_Obj7861* b) {
    if (a->m_e8 == 5 || b->m_e8 == 5 || a->m_c8 == b->m_c8) return;
    FUN_0078c6d0(a->m_08, a, b);
}

// Wall ledger (one bounded probe per distinct shape; exact first differing
// instruction; all below left unclaimed as near-matches/impressions):
//   * 0x005927e0 (181 B, /Od wide-string conversion helper): 51.5%; first
//     difference at +0x06 `movl $0x0, -0x8(%ebp)` vs
//     `movl $0x0, -0x14(%ebp)` (Od local slot numbering), plus target's
//     `incl -0xc(%ebp)` / `cmpb $0x0, -0x11(%ebp)` loop body not emitted by
//     MSVC 9 /Od or /O1 across char/int/bool spellings. Not annotated.
//   * 0x006dd700 (94.59%) / 0x006deef0 (95.35%): C2 epilogue restore
//     schedule; first differing instruction `pop edi` immediately after
//     `mov [esi+0x8], edi` (target) vs one instruction later (base).
//   * 0x005c2480 (79.64%): C2 tail-call choice; first difference
//     `call @FUN_00595ae0@8; ret` (target) vs `jmp @FUN_00595ae0@8`.
//   * 0x005c2cf0 (56.79%) / 0x005c2fd0 (65.03%): C2 ECX/EDX register
//     coloring in switch arms; first difference at `cmp eax, 0x1d;
//     je 0x1b` vs `je 0x18` (0x5c2cf0) and `je 0x3f` vs `jne 0x28`
//     (0x5c2fd0, switch arm order).
//   * 0x006a4240 (74.62%): C2 branch/register coloring; first difference
//     `mov ecx, [eax]; test ecx, ecx` vs `test eax, eax`.
//   * 0x00764660 (90.36%): C2 dead-LEA elimination; first difference
//     `lea ecx, [eax+0xc]; je 0x21; mov eax, [ecx+0x8]` vs
//     `je 0x1e; mov eax, [eax+0x14]`.
//   * 0x00764740 (83.38%) / 0x00764850 (83.31%): C2 1-byte struct
//     pass-by-value stack slot; first difference `push ecx; mov eax, esp;
//     mov byte ptr [eax], 0x1` vs `mov byte ptr [esp+0x8], 0x1;
//     mov eax, [esp+0x8]; push eax`.

#pragma optimize("", off)

// FUNCTION: SpinTires.exe 0x005932f0 _FUN_005932f0 size=76
// RELOC: 0x12 REL32 _FUN_005927e0
// RELOC: 0x31 REL32 _FUN_00592ef0
// RELOC: 0x41 DIR32 __imp__LocalFree@4
extern "C" int __cdecl FUN_005932f0(const char* s, void* b) {
    int r = 0;
    void* p = FUN_005927e0(s);
    if (!s || p) r = FUN_00592ef0(p, b);
    LocalFree(p);
    return r;
}

#pragma optimize("", on)

