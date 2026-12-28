// NVAPI dynamic entry-point wrappers (0x00582350..0x005917c0).
// Each dispatch entry owns a cached function pointer and cached entry id in
// the global NVAPI table; the 32-bit immediate is the entry's query token.

typedef int (__cdecl* NvFn)(void*);

extern "C" NvFn (*g_exe_00cb9b00_entry)(int);               // +0x00cb9b00 query interface
extern "C" void (*g_exe_00cb9b08_pre)(int, void**);         // +0x00cb9b08 pre-call hook
extern "C" void (*g_exe_00cb9b0c_post)(int, void*, void*, int); // +0x00cb9b0c post hook
extern "C" int g_exe_00cb9b34_refs[];                       // +0x00cb9b34 reference counts
extern "C" int g_exe_00cb9b44_ids[];                        // +0x00cb9b44 entry ids
extern "C" int __cdecl FUN_0057ba50(void** hmod);

#define NVAPI_ENTRY_DEF(IMM, CACHE, ID, NAME)                           \
    extern "C" NvFn CACHE;                                              \
    extern "C" int ID;                                                  \
    extern "C" int __cdecl NAME(void* arg0) {                           \
        NvFn handler;                                                   \
        void* base = 0;                                                 \
        void* hinst;                                                    \
        void* local;                                                    \
        int err;                                                        \
        int j = 0;                                                      \
        err = FUN_0057ba50(&base);                                      \
        if (err != 0 && err != -0xe) return err;                        \
        if (err == -0xe) CACHE = 0;                                     \
        if (CACHE != 0 && ID != g_exe_00cb9b44_ids[j]) CACHE = 0;       \
        if (CACHE == 0 && base != 0 && g_exe_00cb9b00_entry != 0) {     \
            CACHE = g_exe_00cb9b00_entry(IMM);                          \
            ID = g_exe_00cb9b44_ids[j];                                 \
        }                                                               \
        if (CACHE == 0) { g_exe_00cb9b34_refs[j]--; return -3; }        \
        handler = CACHE;                                                \
        local = 0;                                                      \
        hinst = 0;                                                      \
        if (g_exe_00cb9b08_pre != 0) g_exe_00cb9b08_pre(IMM, &local);   \
        err = handler(arg0);                                            \
        if (g_exe_00cb9b0c_post != 0)                                   \
            g_exe_00cb9b0c_post(IMM, local, hinst, err);                \
        g_exe_00cb9b34_refs[j]--;                                       \
        return err;                                                     \
    }

#pragma optimize("", off)

// FUNCTION: SpinTires.exe 0x00582350 _FUN_00582350 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_582350_entry
// RELOC: 0x49 DIR32 _g_nvapi_582350_entry
// RELOC: 0x55 DIR32 _g_nvapi_582350_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_582350_entry
// RELOC: 0x6e DIR32 _g_nvapi_582350_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_582350_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_582350_id
// RELOC: 0xa9 DIR32 _g_nvapi_582350_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_582350_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0xa629da31u, g_nvapi_582350_entry, g_nvapi_582350_id, FUN_00582350)

// FUNCTION: SpinTires.exe 0x005824a0 _FUN_005824A0 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_005824a0_entry
// RELOC: 0x49 DIR32 _g_nvapi_005824a0_entry
// RELOC: 0x55 DIR32 _g_nvapi_005824a0_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_005824a0_entry
// RELOC: 0x6e DIR32 _g_nvapi_005824a0_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_005824a0_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_005824a0_id
// RELOC: 0xa9 DIR32 _g_nvapi_005824a0_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_005824a0_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x9a1b9365u, g_nvapi_005824a0_entry, g_nvapi_005824a0_id, FUN_005824A0)

// FUNCTION: SpinTires.exe 0x005825f0 _FUN_005825F0 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_005825f0_entry
// RELOC: 0x49 DIR32 _g_nvapi_005825f0_entry
// RELOC: 0x55 DIR32 _g_nvapi_005825f0_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_005825f0_entry
// RELOC: 0x6e DIR32 _g_nvapi_005825f0_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_005825f0_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_005825f0_id
// RELOC: 0xa9 DIR32 _g_nvapi_005825f0_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_005825f0_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x0254a187u, g_nvapi_005825f0_entry, g_nvapi_005825f0_id, FUN_005825F0)

// FUNCTION: SpinTires.exe 0x005830e0 _FUN_005830E0 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_005830e0_entry
// RELOC: 0x49 DIR32 _g_nvapi_005830e0_entry
// RELOC: 0x55 DIR32 _g_nvapi_005830e0_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_005830e0_entry
// RELOC: 0x6e DIR32 _g_nvapi_005830e0_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_005830e0_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_005830e0_id
// RELOC: 0xa9 DIR32 _g_nvapi_005830e0_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_005830e0_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x2863148du, g_nvapi_005830e0_entry, g_nvapi_005830e0_id, FUN_005830E0)

// FUNCTION: SpinTires.exe 0x00583230 _FUN_00583230 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_00583230_entry
// RELOC: 0x49 DIR32 _g_nvapi_00583230_entry
// RELOC: 0x55 DIR32 _g_nvapi_00583230_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_00583230_entry
// RELOC: 0x6e DIR32 _g_nvapi_00583230_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_00583230_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_00583230_id
// RELOC: 0xa9 DIR32 _g_nvapi_00583230_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_00583230_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0xab163097u, g_nvapi_00583230_entry, g_nvapi_00583230_id, FUN_00583230)

// FUNCTION: SpinTires.exe 0x00584f00 _FUN_00584F00 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_00584f00_entry
// RELOC: 0x49 DIR32 _g_nvapi_00584f00_entry
// RELOC: 0x55 DIR32 _g_nvapi_00584f00_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_00584f00_entry
// RELOC: 0x6e DIR32 _g_nvapi_00584f00_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_00584f00_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_00584f00_id
// RELOC: 0xa9 DIR32 _g_nvapi_00584f00_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_00584f00_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x1e9d8a31u, g_nvapi_00584f00_entry, g_nvapi_00584f00_id, FUN_00584F00)

// FUNCTION: SpinTires.exe 0x00585a10 _FUN_00585A10 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_00585a10_entry
// RELOC: 0x49 DIR32 _g_nvapi_00585a10_entry
// RELOC: 0x55 DIR32 _g_nvapi_00585a10_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_00585a10_entry
// RELOC: 0x6e DIR32 _g_nvapi_00585a10_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_00585a10_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_00585a10_id
// RELOC: 0xa9 DIR32 _g_nvapi_00585a10_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_00585a10_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x5f1aa66cu, g_nvapi_00585a10_entry, g_nvapi_00585a10_id, FUN_00585A10)

// FUNCTION: SpinTires.exe 0x00586250 _FUN_00586250 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_00586250_entry
// RELOC: 0x49 DIR32 _g_nvapi_00586250_entry
// RELOC: 0x55 DIR32 _g_nvapi_00586250_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_00586250_entry
// RELOC: 0x6e DIR32 _g_nvapi_00586250_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_00586250_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_00586250_id
// RELOC: 0xa9 DIR32 _g_nvapi_00586250_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_00586250_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x410b5c25u, g_nvapi_00586250_entry, g_nvapi_00586250_id, FUN_00586250)

// FUNCTION: SpinTires.exe 0x00586500 _FUN_00586500 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_00586500_entry
// RELOC: 0x49 DIR32 _g_nvapi_00586500_entry
// RELOC: 0x55 DIR32 _g_nvapi_00586500_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_00586500_entry
// RELOC: 0x6e DIR32 _g_nvapi_00586500_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_00586500_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_00586500_id
// RELOC: 0xa9 DIR32 _g_nvapi_00586500_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_00586500_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0xd54b8989u, g_nvapi_00586500_entry, g_nvapi_00586500_id, FUN_00586500)

// FUNCTION: SpinTires.exe 0x00586650 _FUN_00586650 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_00586650_entry
// RELOC: 0x49 DIR32 _g_nvapi_00586650_entry
// RELOC: 0x55 DIR32 _g_nvapi_00586650_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_00586650_entry
// RELOC: 0x6e DIR32 _g_nvapi_00586650_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_00586650_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_00586650_id
// RELOC: 0xa9 DIR32 _g_nvapi_00586650_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_00586650_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x74073cc9u, g_nvapi_00586650_entry, g_nvapi_00586650_id, FUN_00586650)

// FUNCTION: SpinTires.exe 0x00587570 _FUN_00587570 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_00587570_entry
// RELOC: 0x49 DIR32 _g_nvapi_00587570_entry
// RELOC: 0x55 DIR32 _g_nvapi_00587570_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_00587570_entry
// RELOC: 0x6e DIR32 _g_nvapi_00587570_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_00587570_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_00587570_id
// RELOC: 0xa9 DIR32 _g_nvapi_00587570_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_00587570_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0xa064bdfcu, g_nvapi_00587570_entry, g_nvapi_00587570_id, FUN_00587570)

// FUNCTION: SpinTires.exe 0x005876c0 _FUN_005876C0 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_005876c0_entry
// RELOC: 0x49 DIR32 _g_nvapi_005876c0_entry
// RELOC: 0x55 DIR32 _g_nvapi_005876c0_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_005876c0_entry
// RELOC: 0x6e DIR32 _g_nvapi_005876c0_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_005876c0_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_005876c0_id
// RELOC: 0xa9 DIR32 _g_nvapi_005876c0_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_005876c0_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0xbb2b17aau, g_nvapi_005876c0_entry, g_nvapi_005876c0_id, FUN_005876C0)

// FUNCTION: SpinTires.exe 0x00588bd0 _FUN_00588BD0 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_00588bd0_entry
// RELOC: 0x49 DIR32 _g_nvapi_00588bd0_entry
// RELOC: 0x55 DIR32 _g_nvapi_00588bd0_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_00588bd0_entry
// RELOC: 0x6e DIR32 _g_nvapi_00588bd0_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_00588bd0_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_00588bd0_id
// RELOC: 0xa9 DIR32 _g_nvapi_00588bd0_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_00588bd0_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x65b93ca8u, g_nvapi_00588bd0_entry, g_nvapi_00588bd0_id, FUN_00588BD0)

// FUNCTION: SpinTires.exe 0x00588d20 _FUN_00588D20 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_00588d20_entry
// RELOC: 0x49 DIR32 _g_nvapi_00588d20_entry
// RELOC: 0x55 DIR32 _g_nvapi_00588d20_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_00588d20_entry
// RELOC: 0x6e DIR32 _g_nvapi_00588d20_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_00588d20_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_00588d20_id
// RELOC: 0xa9 DIR32 _g_nvapi_00588d20_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_00588d20_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x2216a357u, g_nvapi_00588d20_entry, g_nvapi_00588d20_id, FUN_00588D20)

// FUNCTION: SpinTires.exe 0x005893f0 _FUN_005893F0 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_005893f0_entry
// RELOC: 0x49 DIR32 _g_nvapi_005893f0_entry
// RELOC: 0x55 DIR32 _g_nvapi_005893f0_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_005893f0_entry
// RELOC: 0x6e DIR32 _g_nvapi_005893f0_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_005893f0_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_005893f0_id
// RELOC: 0xa9 DIR32 _g_nvapi_005893f0_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_005893f0_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0xd0cbca7du, g_nvapi_005893f0_entry, g_nvapi_005893f0_id, FUN_005893F0)

// FUNCTION: SpinTires.exe 0x0058a880 _FUN_0058A880 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058a880_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058a880_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058a880_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058a880_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058a880_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058a880_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058a880_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058a880_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058a880_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x96bd040eu, g_nvapi_0058a880_entry, g_nvapi_0058a880_id, FUN_0058A880)

// FUNCTION: SpinTires.exe 0x0058a9d0 _FUN_0058A9D0 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058a9d0_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058a9d0_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058a9d0_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058a9d0_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058a9d0_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058a9d0_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058a9d0_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058a9d0_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058a9d0_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0xcde8e1a3u, g_nvapi_0058a9d0_entry, g_nvapi_0058a9d0_id, FUN_0058A9D0)

// FUNCTION: SpinTires.exe 0x0058ab20 _FUN_0058AB20 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058ab20_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058ab20_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058ab20_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058ab20_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058ab20_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058ab20_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058ab20_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058ab20_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058ab20_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x6ba2a5d6u, g_nvapi_0058ab20_entry, g_nvapi_0058ab20_id, FUN_0058AB20)

// FUNCTION: SpinTires.exe 0x0058af30 _FUN_0058AF30 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058af30_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058af30_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058af30_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058af30_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058af30_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058af30_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058af30_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058af30_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058af30_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x869534e2u, g_nvapi_0058af30_entry, g_nvapi_0058af30_id, FUN_0058AF30)

// FUNCTION: SpinTires.exe 0x0058b340 _FUN_0058B340 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058b340_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058b340_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058b340_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058b340_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058b340_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058b340_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058b340_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058b340_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058b340_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0xbe7692ecu, g_nvapi_0058b340_entry, g_nvapi_0058b340_id, FUN_0058B340)

// FUNCTION: SpinTires.exe 0x0058b490 _FUN_0058B490 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058b490_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058b490_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058b490_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058b490_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058b490_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058b490_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058b490_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058b490_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058b490_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0xf117b834u, g_nvapi_0058b490_entry, g_nvapi_0058b490_id, FUN_0058B490)

// FUNCTION: SpinTires.exe 0x0058bb40 _FUN_0058BB40 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058bb40_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058bb40_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058bb40_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058bb40_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058bb40_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058bb40_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058bb40_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058bb40_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058bb40_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x348ff8e1u, g_nvapi_0058bb40_entry, g_nvapi_0058bb40_id, FUN_0058BB40)

// FUNCTION: SpinTires.exe 0x0058bf50 _FUN_0058BF50 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058bf50_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058bf50_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058bf50_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058bf50_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058bf50_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058bf50_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058bf50_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058bf50_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058bf50_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x3a153134u, g_nvapi_0058bf50_entry, g_nvapi_0058bf50_id, FUN_0058BF50)

// FUNCTION: SpinTires.exe 0x0058c0a0 _FUN_0058C0A0 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058c0a0_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058c0a0_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058c0a0_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058c0a0_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058c0a0_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058c0a0_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058c0a0_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058c0a0_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058c0a0_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0xf6a1ad68u, g_nvapi_0058c0a0_entry, g_nvapi_0058c0a0_id, FUN_0058C0A0)

// FUNCTION: SpinTires.exe 0x0058c1f0 _FUN_0058C1F0 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058c1f0_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058c1f0_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058c1f0_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058c1f0_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058c1f0_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058c1f0_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058c1f0_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058c1f0_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058c1f0_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x2d68de96u, g_nvapi_0058c1f0_entry, g_nvapi_0058c1f0_id, FUN_0058C1F0)

// FUNCTION: SpinTires.exe 0x0058c760 _FUN_0058C760 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058c760_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058c760_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058c760_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058c760_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058c760_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058c760_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058c760_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058c760_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058c760_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0xda044458u, g_nvapi_0058c760_entry, g_nvapi_0058c760_id, FUN_0058C760)

// FUNCTION: SpinTires.exe 0x0058c8b0 _FUN_0058C8B0 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058c8b0_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058c8b0_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058c8b0_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058c8b0_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058c8b0_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058c8b0_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058c8b0_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058c8b0_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058c8b0_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0xc9a8ececu, g_nvapi_0058c8b0_entry, g_nvapi_0058c8b0_id, FUN_0058C8B0)

// FUNCTION: SpinTires.exe 0x0058ccc0 _FUN_0058CCC0 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058ccc0_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058ccc0_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058ccc0_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058ccc0_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058ccc0_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058ccc0_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058ccc0_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058ccc0_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058ccc0_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x4c87e317u, g_nvapi_0058ccc0_entry, g_nvapi_0058ccc0_id, FUN_0058CCC0)

// FUNCTION: SpinTires.exe 0x0058ce10 _FUN_0058CE10 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058ce10_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058ce10_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058ce10_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058ce10_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058ce10_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058ce10_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058ce10_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058ce10_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058ce10_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0xa17daabeu, g_nvapi_0058ce10_entry, g_nvapi_0058ce10_id, FUN_0058CE10)

// FUNCTION: SpinTires.exe 0x0058d4e0 _FUN_0058D4E0 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058d4e0_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058d4e0_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058d4e0_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058d4e0_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058d4e0_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058d4e0_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058d4e0_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058d4e0_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058d4e0_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x0d6c6cd2u, g_nvapi_0058d4e0_entry, g_nvapi_0058d4e0_id, FUN_0058D4E0)

// FUNCTION: SpinTires.exe 0x0058d630 _FUN_0058D630 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058d630_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058d630_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058d630_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058d630_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058d630_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058d630_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058d630_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058d630_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058d630_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x8b7e99b5u, g_nvapi_0058d630_entry, g_nvapi_0058d630_id, FUN_0058D630)

// FUNCTION: SpinTires.exe 0x0058dbb0 _FUN_0058DBB0 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058dbb0_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058dbb0_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058dbb0_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058dbb0_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058dbb0_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058dbb0_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058dbb0_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058dbb0_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058dbb0_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x5e8f0becu, g_nvapi_0058dbb0_entry, g_nvapi_0058dbb0_id, FUN_0058DBB0)

// FUNCTION: SpinTires.exe 0x0058de60 _FUN_0058DE60 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058de60_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058de60_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058de60_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058de60_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058de60_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058de60_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058de60_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058de60_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058de60_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x40c8ed5eu, g_nvapi_0058de60_entry, g_nvapi_0058de60_id, FUN_0058DE60)

// FUNCTION: SpinTires.exe 0x0058e3d0 _FUN_0058E3D0 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058e3d0_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058e3d0_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058e3d0_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058e3d0_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058e3d0_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058e3d0_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058e3d0_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058e3d0_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058e3d0_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x44f0ecd1u, g_nvapi_0058e3d0_entry, g_nvapi_0058e3d0_id, FUN_0058E3D0)

// FUNCTION: SpinTires.exe 0x0058e940 _FUN_0058E940 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058e940_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058e940_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058e940_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058e940_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058e940_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058e940_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058e940_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058e940_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058e940_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x0694d52eu, g_nvapi_0058e940_entry, g_nvapi_0058e940_id, FUN_0058E940)

// FUNCTION: SpinTires.exe 0x0058ea90 _FUN_0058EA90 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058ea90_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058ea90_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058ea90_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058ea90_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058ea90_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058ea90_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058ea90_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058ea90_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058ea90_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0xdad9cff8u, g_nvapi_0058ea90_entry, g_nvapi_0058ea90_id, FUN_0058EA90)

// FUNCTION: SpinTires.exe 0x0058ebe0 _FUN_0058EBE0 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058ebe0_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058ebe0_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058ebe0_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058ebe0_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058ebe0_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058ebe0_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058ebe0_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058ebe0_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058ebe0_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x375dbd6bu, g_nvapi_0058ebe0_entry, g_nvapi_0058ebe0_id, FUN_0058EBE0)

// FUNCTION: SpinTires.exe 0x0058ed30 _FUN_0058ED30 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_0058ed30_entry
// RELOC: 0x49 DIR32 _g_nvapi_0058ed30_entry
// RELOC: 0x55 DIR32 _g_nvapi_0058ed30_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_0058ed30_entry
// RELOC: 0x6e DIR32 _g_nvapi_0058ed30_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_0058ed30_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_0058ed30_id
// RELOC: 0xa9 DIR32 _g_nvapi_0058ed30_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_0058ed30_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0xfcbc7e14u, g_nvapi_0058ed30_entry, g_nvapi_0058ed30_id, FUN_0058ED30)

// FUNCTION: SpinTires.exe 0x00591100 _FUN_00591100 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_00591100_entry
// RELOC: 0x49 DIR32 _g_nvapi_00591100_entry
// RELOC: 0x55 DIR32 _g_nvapi_00591100_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_00591100_entry
// RELOC: 0x6e DIR32 _g_nvapi_00591100_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_00591100_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_00591100_id
// RELOC: 0xa9 DIR32 _g_nvapi_00591100_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_00591100_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x5927b094u, g_nvapi_00591100_entry, g_nvapi_00591100_id, FUN_00591100)

// FUNCTION: SpinTires.exe 0x00591670 _FUN_00591670 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_00591670_entry
// RELOC: 0x49 DIR32 _g_nvapi_00591670_entry
// RELOC: 0x55 DIR32 _g_nvapi_00591670_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_00591670_entry
// RELOC: 0x6e DIR32 _g_nvapi_00591670_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_00591670_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_00591670_id
// RELOC: 0xa9 DIR32 _g_nvapi_00591670_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_00591670_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0x53dabbcau, g_nvapi_00591670_entry, g_nvapi_00591670_id, FUN_00591670)

// FUNCTION: SpinTires.exe 0x005917c0 _FUN_005917C0 size=334
// RELOC: 0x19 REL32 _FUN_0057ba50
// RELOC: 0x3f DIR32 _g_nvapi_005917c0_entry
// RELOC: 0x49 DIR32 _g_nvapi_005917c0_entry
// RELOC: 0x55 DIR32 _g_nvapi_005917c0_id
// RELOC: 0x5c DIR32 _g_exe_00cb9b44_ids
// RELOC: 0x64 DIR32 _g_nvapi_005917c0_entry
// RELOC: 0x6e DIR32 _g_nvapi_005917c0_entry
// RELOC: 0x7d DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x8b DIR32 _g_exe_00cb9b00_entry
// RELOC: 0x93 DIR32 _g_nvapi_005917c0_entry
// RELOC: 0x9d DIR32 _g_exe_00cb9b44_ids
// RELOC: 0xa3 DIR32 _g_nvapi_005917c0_id
// RELOC: 0xa9 DIR32 _g_nvapi_005917c0_entry
// RELOC: 0xb6 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xc3 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0xd0 DIR32 _g_nvapi_005917c0_entry
// RELOC: 0xe7 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0xf9 DIR32 _g_exe_00cb9b08_pre
// RELOC: 0x10f DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x129 DIR32 _g_exe_00cb9b0c_post
// RELOC: 0x136 DIR32 _g_exe_00cb9b34_refs
// RELOC: 0x143 DIR32 _g_exe_00cb9b34_refs
NVAPI_ENTRY_DEF(0xcda14d8au, g_nvapi_005917c0_entry, g_nvapi_005917c0_id, FUN_005917C0)


#pragma optimize("", on)
