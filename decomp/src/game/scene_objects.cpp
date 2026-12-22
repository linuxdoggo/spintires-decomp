#include "game/scene_objects.h"

// Global flag at Game.dll 0x1013eb3a controlling D3D device CS locking
extern unsigned char g_multiThreadedFlag;

namespace {

typedef DeviceManager* (__cdecl *GetDeviceManagerFn)();
typedef void (__cdecl *EnterVideoLockFn)();

const unsigned long kGetDeviceManagerAddr = 0x00A45100;
const unsigned long kEnterVideoLockAddr = 0x0042F840;
const unsigned long kDeviceCsAddr = 0x00CCEDA0;
const unsigned long kDriveNavSingletonAddr = 0x10143670;
const unsigned long kTruckStationSingletonAddr = 0x10143694;

const unsigned int D3DQUERYTYPE_OCCLUSION = 9;
const unsigned long D3DUSAGE_RENDERTARGET = 1;
const unsigned int D3DFMT_A8R8G8B8 = 21;
const unsigned int D3DPOOL_DEFAULT = 0;

inline IDirect3DDevice9* acquireD3DDevice() {
    DeviceManager* mgr = reinterpret_cast<GetDeviceManagerFn>(kGetDeviceManagerAddr)();
    if (g_multiThreadedFlag != 0) {
        EnterCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(kDeviceCsAddr));
    }
    IDirect3DDevice9* dev = mgr->m_device;
    if (g_multiThreadedFlag != 0) {
        LeaveCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(kDeviceCsAddr));
    }
    return dev;
}

} // namespace

// Extern non-deleting cleanup helpers implemented elsewhere in Game.dll
namespace combine {
void flare_dtor(FLARE* self);
void occlusion_query_dtor(OCCLUSION_QUERY* self);
void videomemory_unregister(VIDEOMEMORY_OBJECT* self);
} // namespace combine

// Route class-local operator delete through Game.dll's global free (0x100a5610)
void __cdecl operator delete(void* p) {
    game_free(p);
}

template <>
__declspec(noinline) combine::DRIVE_NAVIGATION** SINGLETON_OBJECT<combine::DRIVE_NAVIGATION>::singletonPtr() {
    return reinterpret_cast<combine::DRIVE_NAVIGATION**>(kDriveNavSingletonAddr);
}

template <>
__declspec(noinline) combine::TRUCK_STATION** SINGLETON_OBJECT<combine::TRUCK_STATION>::singletonPtr() {
    return reinterpret_cast<combine::TRUCK_STATION**>(kTruckStationSingletonAddr);
}

namespace combine {

// ---- /Oy- (frame pointer enabled) region: 0x1008xxxx..0x100bxxxx ----
#if defined(_MSC_VER)
#pragma optimize("y", off)
#endif

// FUNCTION: Game.dll 0x100b5150 ??_GMODEL_ATTACHMENT@combine@@UAEPAXI@Z size=34
// RELOC: 0x0c DIR32 ??_7MODEL_ATTACHMENT@combine@@6B@
// RELOC: 0x14 REL32 ?game_free@@YAXPAX@Z
MODEL_ATTACHMENT::~MODEL_ATTACHMENT() {
}

// FUNCTION: Game.dll 0x1008ac80 ??_GFLARE@combine@@UAEPAXI@Z size=34
// RELOC: 0x08 REL32 ?flare_dtor@combine@@YAXPAVFLARE@1@@Z
// RELOC: 0x14 REL32 ?game_free@@YAXPAX@Z
FLARE::~FLARE() {
    flare_dtor(this);
}

// FUNCTION: Game.dll 0x1008b310 ?updateTransform@FLARE@combine@@UAEXABUD3DXMATRIX@@@Z size=107
void FLARE::updateTransform(const D3DXMATRIX& mat) {
    m_pos = D3DXVECTOR3(mat.m[3][0], mat.m[3][1], mat.m[3][2]);
    m_dir = D3DXVECTOR3(mat.m[2][0], mat.m[2][1], mat.m[2][2]);
}

// FUNCTION: Game.dll 0x100b6590 ??_GOCCLUSION_QUERY@combine@@UAEPAXI@Z size=34
// RELOC: 0x08 REL32 ?occlusion_query_dtor@combine@@YAXPAVOCCLUSION_QUERY@1@@Z
// RELOC: 0x14 REL32 ?game_free@@YAXPAX@Z
OCCLUSION_QUERY::~OCCLUSION_QUERY() {
    occlusion_query_dtor(this);
}

// FUNCTION: Game.dll 0x100b6190 ??_GROPE_ATTACMENT@combine@@UAEPAXI@Z size=34
// RELOC: 0x0c DIR32 ??_7ROPE_ATTACMENT@combine@@6B@
// RELOC: 0x14 REL32 ?game_free@@YAXPAX@Z
ROPE_ATTACMENT::~ROPE_ATTACMENT() {
}

// FUNCTION: Game.dll 0x100b57f0 ??_GROPE_HANDLER@combine@@UAEPAXI@Z size=33
// RELOC: 0x07 REL32 ??1ROPE_HANDLER@combine@@UAE@XZ
// RELOC: 0x13 REL32 ?game_free@@YAXPAX@Z
ROPE_HANDLER::~ROPE_HANDLER() {
    cleanup();
}

// FUNCTION: Game.dll 0x10097610 ??_GRESOURCE_TEXTURE@combine@@UAEPAXI@Z size=33
// RELOC: 0x07 REL32 ??1RESOURCE_TEXTURE@combine@@UAE@XZ
// RELOC: 0x13 REL32 ?game_free@@YAXPAX@Z
RESOURCE_TEXTURE::~RESOURCE_TEXTURE() {
    cleanup();
}

// FUNCTION: Game.dll 0x1009e100 ??_GVIDEOMEMORY_OBJECT@combine@@UAEPAXI@Z size=62
// RELOC: 0x0f DIR32 ??_7VIDEOMEMORY_OBJECT@combine@@6B@
// RELOC: 0x21 REL32 ?videomemory_unregister@combine@@YAXPAVVIDEOMEMORY_OBJECT@1@@Z
// RELOC: 0x2d REL32 ?game_free@@YAXPAX@Z
VIDEOMEMORY_OBJECT::~VIDEOMEMORY_OBJECT() {
    reinterpret_cast<EnterVideoLockFn>(kEnterVideoLockAddr)();
    videomemory_unregister(this);
}

// ---- /Oy (frame pointer omitted) region: 0x1003xxxx..0x1008xxxx, 0x100b6640..0x100b66b0 ----
#if defined(_MSC_VER)
#pragma optimize("y", on)
#endif

// FUNCTION: Game.dll 0x100b6640 ?onCreateDevice@OCCLUSION_QUERY@combine@@UAEJXZ size=97
// RELOC: 0x17 DIR32 ?g_multiThreadedFlag@@3EA
// RELOC: 0x27 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x2d DIR32 ?g_multiThreadedFlag@@3EA
// RELOC: 0x3e DIR32 __imp__LeaveCriticalSection@4
long OCCLUSION_QUERY::onCreateDevice() {
    if (m_query == 0) {
        IDirect3DDevice9* dev = acquireD3DDevice();
        dev->CreateQuery(D3DQUERYTYPE_OCCLUSION, &m_query);
        m_unk08 = 0;
        m_issuePending = true;
    }
    return 0;
}

// FUNCTION: Game.dll 0x100b66b0 ?onDestroyDevice@OCCLUSION_QUERY@combine@@UAEXXZ size=27
void OCCLUSION_QUERY::onDestroyDevice() {
    if (m_query != 0) {
        m_query->Release();
        m_query = 0;
    }
}

// FUNCTION: Game.dll 0x10049c10 ??_G?$SINGLETON_OBJECT@VDRIVE_NAVIGATION@combine@@@@UAEPAXI@Z size=42
// RELOC: 0x05 DIR32 ??_7?$SINGLETON_OBJECT@VDRIVE_NAVIGATION@combine@@@@6B@
// RELOC: 0x0a REL32 ?singletonPtr@?$SINGLETON_OBJECT@VDRIVE_NAVIGATION@combine@@@@SAPAPAVDRIVE_NAVIGATION@combine@@XZ
// RELOC: 0x1d REL32 ?game_free@@YAXPAX@Z
// Explicit instantiation anchor for SINGLETON_OBJECT<DRIVE_NAVIGATION>

// FUNCTION: Game.dll 0x1003f370 ??_GDRIVE_NAVIGATION@combine@@UAEPAXI@Z size=30
// RELOC: 0x04 REL32 ?cleanup@DRIVE_NAVIGATION@combine@@QAEXXZ
// RELOC: 0x11 REL32 ?game_free@@YAXPAX@Z
DRIVE_NAVIGATION::~DRIVE_NAVIGATION() {
    cleanup();
}

// FUNCTION: Game.dll 0x100450b0 ?onDestroyDevice@DRIVE_NAVIGATION@combine@@UAEXXZ size=27
void DRIVE_NAVIGATION::onDestroyDevice() {
    if (m_tex != 0) {
        m_tex->Release();
        m_tex = 0;
    }
}

// FUNCTION: Game.dll 0x10048ea0 ?onCreateDevice@?$VIDEOMEMORY_OBJECT_NO_INHERITANCE_HELPER@VDRIVE_NAVIGATION@combine@@@combine@@UAEJXZ size=10
// FUNCTION: Game.dll 0x10048eb0 ?onDestroyDevice@?$VIDEOMEMORY_OBJECT_NO_INHERITANCE_HELPER@VDRIVE_NAVIGATION@combine@@@combine@@UAEXXZ size=10
// FUNCTION: Game.dll 0x10049c40 ??_G?$VIDEOMEMORY_OBJECT_NO_INHERITANCE_HELPER@VDRIVE_NAVIGATION@combine@@@combine@@UAEPAXI@Z size=60
// RELOC: 0x0c DIR32 ??_7VIDEOMEMORY_OBJECT@combine@@6B@
// RELOC: 0x20 REL32 ?videomemory_unregister@combine@@YAXPAVVIDEOMEMORY_OBJECT@1@@Z
// RELOC: 0x2d REL32 ?game_free@@YAXPAX@Z

template class VIDEOMEMORY_OBJECT_NO_INHERITANCE_HELPER<DRIVE_NAVIGATION>;

// FUNCTION: Game.dll 0x100857c0 ??_G?$SINGLETON_OBJECT@VTRUCK_STATION@combine@@@@UAEPAXI@Z size=42
// RELOC: 0x05 DIR32 ??_7?$SINGLETON_OBJECT@VTRUCK_STATION@combine@@@@6B@
// RELOC: 0x0a REL32 ?singletonPtr@?$SINGLETON_OBJECT@VTRUCK_STATION@combine@@@@SAPAPAVTRUCK_STATION@combine@@XZ
// RELOC: 0x1d REL32 ?game_free@@YAXPAX@Z

// FUNCTION: Game.dll 0x10084a20 ??_GTRUCK_STATION@combine@@UAEPAXI@Z size=30
// RELOC: 0x04 REL32 ?cleanup@TRUCK_STATION@combine@@QAEXXZ
// RELOC: 0x11 REL32 ?game_free@@YAXPAX@Z
// FUNCTION: Game.dll 0x100857f0 ??_ETRUCK_STATION@combine@@W3AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_GTRUCK_STATION@combine@@UAEPAXI@Z
TRUCK_STATION::~TRUCK_STATION() {
    cleanup();
}

// FUNCTION: Game.dll 0x10084750 ?onCreateDevice@TRUCK_STATION@combine@@UAEJXZ size=100
// RELOC: 0x0e DIR32 ?g_multiThreadedFlag@@3EA
// RELOC: 0x1e DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x24 DIR32 ?g_multiThreadedFlag@@3EA
// RELOC: 0x35 DIR32 __imp__LeaveCriticalSection@4
long TRUCK_STATION::onCreateDevice() {
    IDirect3DDevice9* dev = acquireD3DDevice();
    dev->CreateTexture(256, 256, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &m_texture, 0);
    m_texCopy = m_texture;
    return 0;
}

// FUNCTION: Game.dll 0x100847c0 ?onDestroyDevice@TRUCK_STATION@combine@@UAEXXZ size=34
void TRUCK_STATION::onDestroyDevice() {
    m_texCopy = 0;
    if (m_texture != 0) {
        m_texture->Release();
        m_texture = 0;
    }
}

} // namespace combine
