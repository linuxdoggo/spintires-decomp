#pragma once

#include "decomp_macros.h"

struct _RTL_CRITICAL_SECTION;
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
typedef CRITICAL_SECTION* LPCRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(LPCRITICAL_SECTION lpCriticalSection);

struct D3DXVECTOR3 {
    float x;
    float y;
    float z;

    D3DXVECTOR3() {}
    D3DXVECTOR3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};
DECOMP_SIZE_ASSERT(D3DXVECTOR3, 0x0C);

struct D3DXMATRIX {
    float m[4][4];
};
DECOMP_SIZE_ASSERT(D3DXMATRIX, 0x40);

// Minimal COM/D3D9 interfaces matching exact vtable offsets verified in Game.dll:
//   IUnknown::Release           -> +0x08
//   IDirect3DDevice9::CreateTexture -> +0x5C
//   IDirect3DDevice9::CreateQuery   -> +0x1D8
struct IUnknownLite {
    virtual long __stdcall QueryInterface(const void* riid, void** ppv) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct IDirect3DQuery9Lite : public IUnknownLite {};
struct IDirect3DTexture9Lite : public IUnknownLite {};

struct IDirect3DDevice9Lite {
    void* vtbl_00[0x5C / 4];
    long (__stdcall *CreateTexture)(
        IDirect3DDevice9Lite* self,
        unsigned int Width,
        unsigned int Height,
        unsigned int Levels,
        unsigned long Usage,
        unsigned int Format,
        unsigned int Pool,
        IDirect3DTexture9Lite** ppTexture,
        void** pSharedHandle
    );
    void* vtbl_60[(0x1D8 - 0x60) / 4];
    long (__stdcall *CreateQuery)(
        IDirect3DDevice9Lite* self,
        unsigned int Type,
        IDirect3DQuery9Lite** ppQuery
    );
};

// DirectX device interface with matching virtual slot offsets (+0x5C, +0x1D8).
struct IDirect3DDevice9Vtbl {
    void* slots[0x1DC / 4];
};
struct IDirect3DDevice9 {
    IDirect3DDevice9Vtbl* lpVtbl;

    long CreateTexture(
        unsigned int Width,
        unsigned int Height,
        unsigned int Levels,
        unsigned long Usage,
        unsigned int Format,
        unsigned int Pool,
        IDirect3DTexture9Lite** ppTexture,
        void** pSharedHandle
    ) {
        typedef long (__stdcall *Fn)(
            IDirect3DDevice9*,
            unsigned int, unsigned int, unsigned int,
            unsigned long, unsigned int, unsigned int,
            IDirect3DTexture9Lite**, void**
        );
        return reinterpret_cast<Fn>(lpVtbl->slots[0x5C / 4])(
            this, Width, Height, Levels, Usage, Format, Pool, ppTexture, pSharedHandle
        );
    }

    long CreateQuery(unsigned int Type, IDirect3DQuery9Lite** ppQuery) {
        typedef long (__stdcall *Fn)(IDirect3DDevice9*, unsigned int, IDirect3DQuery9Lite**);
        return reinterpret_cast<Fn>(lpVtbl->slots[0x1D8 / 4])(this, Type, ppQuery);
    }
};

struct DeviceManager {
    u32 m_pad00;
    IDirect3DDevice9* m_device; // +0x04
};
DECOMP_OFFSET_ASSERT(DeviceManager, m_device, 0x04);

// Base referenced object (RTTI: REFERENCED_OBJECT)
class REFERENCED_OBJECT {
public:
    virtual ~REFERENCED_OBJECT();
};
DECOMP_SIZE_ASSERT(REFERENCED_OBJECT, 0x04);

// Singleton base template (RTTI: SINGLETON_OBJECT<T>)
template <typename T>
class SINGLETON_OBJECT {
public:
    virtual ~SINGLETON_OBJECT() {
        *singletonPtr() = 0;
    }

    static __declspec(noinline) T** singletonPtr();
};

namespace combine {

// Base class vtable RVA 0x104ab4 (Game.dll 0x10104ab4)
class MODEL_ATTACHMENT {
public:
    virtual ~MODEL_ATTACHMENT();
    virtual D3DXMATRIX getMatrix() const = 0;
    virtual void updateTransform(const D3DXMATRIX& mat) = 0;
    virtual void onAttach(void* owner) = 0;
    virtual void onDetach(void* owner) = 0;
};
DECOMP_SIZE_ASSERT(MODEL_ATTACHMENT, 0x04);

// Vtable RVA 0xffbac (Game.dll 0x100ffbac)
class FLARE : public MODEL_ATTACHMENT {
public:
    virtual ~FLARE();
    virtual D3DXMATRIX getMatrix() const;
    virtual void updateTransform(const D3DXMATRIX& mat);
    virtual void onAttach(void* owner);
    virtual void onDetach(void* owner);

    u8 m_pad04[0x44];     // +0x04..0x47
    D3DXVECTOR3 m_pos;    // +0x48..0x53 (row 3 of transform)
    D3DXVECTOR3 m_dir;    // +0x54..0x5F (row 2 of transform)
};
DECOMP_OFFSET_ASSERT(FLARE, m_pos, 0x48);
DECOMP_OFFSET_ASSERT(FLARE, m_dir, 0x54);
DECOMP_SIZE_ASSERT(FLARE, 0x60);

// Vtable RVA 0x100640 (Game.dll 0x10100640)
class VIDEOMEMORY_OBJECT {
public:
    virtual ~VIDEOMEMORY_OBJECT();
    virtual long onCreateDevice() = 0;
    virtual void onDestroyDevice() = 0;
};
DECOMP_SIZE_ASSERT(VIDEOMEMORY_OBJECT, 0x04);

// Helper forwarding VIDEOMEMORY_OBJECT callbacks to an owner (vtable RVA 0xfcea4)
template <typename T>
class VIDEOMEMORY_OBJECT_NO_INHERITANCE_HELPER : public VIDEOMEMORY_OBJECT {
public:
    virtual ~VIDEOMEMORY_OBJECT_NO_INHERITANCE_HELPER() {}
    virtual long onCreateDevice() {
        return m_owner->onCreateDevice();
    }
    virtual void onDestroyDevice() {
        m_owner->onDestroyDevice();
    }

    T* m_owner; // +0x04
};

// Vtable RVA 0x104b18 (Game.dll 0x10104b18)
class OCCLUSION_QUERY : public VIDEOMEMORY_OBJECT {
public:
    virtual ~OCCLUSION_QUERY();
    virtual long onCreateDevice();
    virtual void onDestroyDevice();

    IDirect3DQuery9Lite* m_query; // +0x04
    u32 m_unk08;                  // +0x08
    bool m_issuePending;          // +0x0C
    u8 m_pad0D[3];                // +0x0D..0x0F
};
DECOMP_OFFSET_ASSERT(OCCLUSION_QUERY, m_query, 0x04);
DECOMP_OFFSET_ASSERT(OCCLUSION_QUERY, m_unk08, 0x08);
DECOMP_OFFSET_ASSERT(OCCLUSION_QUERY, m_issuePending, 0x0C);
DECOMP_SIZE_ASSERT(OCCLUSION_QUERY, 0x10);

// Note: original class name in Game.dll RTTI contains typo "ATTACMENT" (missing 'H').
// Vtable RVA 0x104b08 (Game.dll 0x10104b08)
class ROPE_ATTACMENT {
public:
    virtual ~ROPE_ATTACMENT();
};
DECOMP_SIZE_ASSERT(ROPE_ATTACMENT, 0x04);

// Checked/pooled std::vector-shaped member (0x18 bytes) observed in ROPE_HANDLER (0x100b5a20)
// Element size is 0x34 bytes (52).
struct RopeVector {
    ~RopeVector();

    void* m_aux;    // +0x00 (handler +0x04)
    u32 m_pad04;    // +0x04 (handler +0x08)
    u32 m_pad08;    // +0x08 (handler +0x0C)
    void* m_first;  // +0x0C (handler +0x10)
    void* m_last;   // +0x10 (handler +0x14)
    void* m_end;    // +0x14 (handler +0x18)
};
DECOMP_OFFSET_ASSERT(RopeVector, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(RopeVector, m_last, 0x10);
DECOMP_OFFSET_ASSERT(RopeVector, m_end, 0x14);
DECOMP_SIZE_ASSERT(RopeVector, 0x18);

// Vtable RVA 0x104b10 (Game.dll 0x10104b10)
class ROPE_HANDLER {
public:
    virtual ~ROPE_HANDLER();

    void cleanup();

    RopeVector m_ropes; // +0x04..0x1B
};
DECOMP_OFFSET_ASSERT(ROPE_HANDLER, m_ropes, 0x04);
DECOMP_SIZE_ASSERT(ROPE_HANDLER, 0x1C);

// Vtable RVA 0x100528 (Game.dll 0x10100528)
class RESOURCE_TEXTURE : public REFERENCED_OBJECT {
public:
    virtual ~RESOURCE_TEXTURE();

    void cleanup();
};
DECOMP_SIZE_ASSERT(RESOURCE_TEXTURE, 0x04);

// Vtable RVA 0xfce8c (Game.dll 0x100fce8c), base SINGLETON_OBJECT vtable RVA 0xfce9c
class DRIVE_NAVIGATION : public SINGLETON_OBJECT<DRIVE_NAVIGATION> {
public:
    virtual ~DRIVE_NAVIGATION();
    virtual long onCreateDevice();
    virtual void onDestroyDevice();

    void cleanup();

    u8 m_pad04[0x60];                // +0x04..0x63
    IDirect3DTexture9Lite* m_tex;    // +0x64
};
DECOMP_OFFSET_ASSERT(DRIVE_NAVIGATION, m_tex, 0x64);
DECOMP_SIZE_ASSERT(DRIVE_NAVIGATION, 0x68);

DECOMP_OFFSET_ASSERT(VIDEOMEMORY_OBJECT_NO_INHERITANCE_HELPER<DRIVE_NAVIGATION>, m_owner, 0x04);
DECOMP_SIZE_ASSERT(VIDEOMEMORY_OBJECT_NO_INHERITANCE_HELPER<DRIVE_NAVIGATION>, 0x08);

// Primary vtable RVA 0xff91c (VIDEOMEMORY_OBJECT @ +0x00)
// Secondary vtable RVA 0xff92c (SINGLETON_OBJECT @ +0x04)
// Base SINGLETON_OBJECT vtable RVA 0xff934
class TRUCK_STATION : public VIDEOMEMORY_OBJECT, public SINGLETON_OBJECT<TRUCK_STATION> {
public:
    virtual ~TRUCK_STATION();
    virtual long onCreateDevice();
    virtual void onDestroyDevice();

    void cleanup();

    u8 m_pad08[0x58];                   // +0x08..0x5F
    IDirect3DTexture9Lite* m_texCopy;   // +0x60
    IDirect3DTexture9Lite* m_texture;   // +0x64
};
DECOMP_OFFSET_ASSERT(TRUCK_STATION, m_texCopy, 0x60);
DECOMP_OFFSET_ASSERT(TRUCK_STATION, m_texture, 0x64);
DECOMP_SIZE_ASSERT(TRUCK_STATION, 0x68);

} // namespace combine

// Game.dll global allocator (0x100a5610, TBB scalable_free wrapper)
void __cdecl game_free(void* p);

inline void* operator new(size_t size);
void __cdecl operator delete(void* p);
