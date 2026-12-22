#pragma once

#include "decomp_macros.h"

// Minimal Win32 declarations so this unit compiles cleanly under both MSVC 9.0
// (VCForPython27 minimal SDK) and clang --target=i386-pc-windows-msvc.
typedef void* HANDLE;
typedef unsigned long DWORD;
typedef long LONG;
typedef unsigned long ULONG_PTR;
struct LIST_ENTRY {
    LIST_ENTRY* Flink;
    LIST_ENTRY* Blink;
};
struct CRITICAL_SECTION_DEBUG {
    u16 Type;
    u16 CreatorBackTraceIndex;
    struct CRITICAL_SECTION* CriticalSection;
    LIST_ENTRY ProcessLocksList;
    DWORD EntryCount;
    DWORD ContentionCount;
    DWORD Flags;
    u16 CreatorBackTraceIndexHigh;
    u16 SpareWORD;
};
struct CRITICAL_SECTION {
    CRITICAL_SECTION_DEBUG* DebugInfo;
    LONG LockCount;
    LONG RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    ULONG_PTR SpinCount;
};
extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(DWORD dwTlsIndex);
__declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);
}

DECOMP_SIZE_ASSERT(CRITICAL_SECTION, 0x18);

// Wrapper matching Havok/engine RAII critical section (accounts for EH state 4 in ~combineWheelListener).
struct hkCriticalSection {
    CRITICAL_SECTION m_section;

    ~hkCriticalSection() {
        DeleteCriticalSection(&m_section);
    }
};
DECOMP_SIZE_ASSERT(hkCriticalSection, 0x18);

// Forward declarations for Havok & engine types referenced by wheel listener / params.
class hkClass;
class hkpEntity;
struct hkpCollisionEvent;
struct hkpContactPointEvent;
struct hkpContactPointAddedEvent;
struct hkpContactPointConfirmedEvent;
struct hkpContactPointRemovedEvent;

// ---------------------------------------------------------------------------
// Minimal Havok memory router interface used by hkReferencedObject::operator delete
// Verified from Game.dll 0x100b9370 (combineWheelListener scalar deleting dtor).
// ---------------------------------------------------------------------------
struct hkMemoryAllocator {
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkMemoryRouter {
    u8 m_pad00[0x2c];           // +0x00..+0x2b
    hkMemoryAllocator* m_heap;  // +0x2c
};
DECOMP_OFFSET_ASSERT(hkMemoryRouter, m_heap, 0x2c);

// External helper: returns current simulation time (double in x87 ST0).
// Game.dll 0x100e6e90 (FUN_100e6e90).
extern "C" double Game_GetSimTime();

// External TLS index for hkMemoryRouter (SpinTires.exe 0x00cba834).
extern "C" DWORD g_hkMemoryRouterTlsIndex;

// ---------------------------------------------------------------------------
// Havok base classes matching Game.dll RTTI hierarchy (0x108c90)
// ---------------------------------------------------------------------------
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};
DECOMP_SIZE_ASSERT(hkBaseObject, 0x04);

class hkReferencedObject : public hkBaseObject {
public:
    virtual const hkClass* getClassType() const;

    void removeReference() const;

    static void operator delete(void* p);

    u16 m_memSizeAndFlags;  // +0x04 (set to 0x7c in Game.dll 0x100b9440)
    s16 m_referenceCount;   // +0x06 (set to 1 in Game.dll 0x100b9270)
};
DECOMP_OFFSET_ASSERT(hkReferencedObject, m_memSizeAndFlags, 0x04);
DECOMP_OFFSET_ASSERT(hkReferencedObject, m_referenceCount, 0x06);
DECOMP_SIZE_ASSERT(hkReferencedObject, 0x08);

// hkpContactListener vtable @ RVA 0x104bb0 (7 slots)
class hkpContactListener {
public:
    virtual void contactPointCallback(const hkpContactPointEvent& event);
    virtual void collisionAddedCallback(const hkpCollisionEvent& event);
    virtual void collisionRemovedCallback(const hkpCollisionEvent& event);
    virtual ~hkpContactListener() {}
    virtual void contactPointAddedCallback(hkpContactPointAddedEvent& event);
    virtual void contactPointConfirmedCallback(hkpContactPointConfirmedEvent& event);
    virtual void contactPointRemovedCallback(hkpContactPointRemovedEvent& event);
};
DECOMP_SIZE_ASSERT(hkpContactListener, 0x04);

// hkpEntityListener vtable @ RVA 0x104bd0 (6 slots)
class hkpEntityListener {
public:
    virtual ~hkpEntityListener() {}
    virtual void entityAddedCallback(hkpEntity* entity);
    virtual void entityRemovedCallback(hkpEntity* entity);
    virtual void entityShapeSetCallback(hkpEntity* entity);
    virtual void entitySetMotionTypeCallback(hkpEntity* entity);
    virtual void entityDeletedCallback(hkpEntity* entity);
};
DECOMP_SIZE_ASSERT(hkpEntityListener, 0x04);

// hkpEntityActivationListener vtable @ RVA 0x104bec (3 slots)
class hkpEntityActivationListener {
public:
    virtual ~hkpEntityActivationListener() {}
    virtual void entityDeactivatedCallback(hkpEntity* entity);
    virtual void entityActivatedCallback(hkpEntity* entity);
};
DECOMP_SIZE_ASSERT(hkpEntityActivationListener, 0x04);

// Minimal hkpEntity layout verified from:
//   - Game.dll 0x100b8a10: m_world at +0x08
//   - Game.dll 0x1009c620: m_listeners (+0x214) -> entityListeners (+0x08 ptr, +0x0c u16 count)
//   - Game.dll 0x1009c710: m_listeners (+0x214) -> entityActivationListeners (+0x00 ptr, +0x04 u16 count)
//   - Game.dll 0x1009c7b0: m_contactListeners (+0x200 ptr, +0x204 u16 count)
//   - Game.dll 0x100b8a80: m_collidable.m_broadPhaseHandle flags (+0x2c), m_properties (+0x7c ptr, +0x80 count),
//                          m_material (+0x8c), m_userData/mass (+0x1ac)
struct hkpEntityListenerLists {
    hkpEntityActivationListener** m_activationListeners;  // +0x00
    u16 m_activationListenerCount;                        // +0x04
    u16 m_pad06;                                          // +0x06
    hkpEntityListener** m_entityListeners;                // +0x08
    u16 m_entityListenerCount;                            // +0x0c
};
DECOMP_OFFSET_ASSERT(hkpEntityListenerLists, m_activationListeners, 0x00);
DECOMP_OFFSET_ASSERT(hkpEntityListenerLists, m_activationListenerCount, 0x04);
DECOMP_OFFSET_ASSERT(hkpEntityListenerLists, m_entityListeners, 0x08);
DECOMP_OFFSET_ASSERT(hkpEntityListenerLists, m_entityListenerCount, 0x0c);

class hkpEntity {
public:
    u8 m_pad00[0x08];                          // +0x00..+0x07
    void* m_world;                             // +0x08
    u8 m_pad0c[0x1f4];                         // +0x0c..+0x1ff
    hkpContactListener** m_contactListeners;   // +0x200
    u16 m_contactListenerCount;                // +0x204
    u8 m_pad206[0x0e];                         // +0x206..+0x213
    hkpEntityListenerLists* m_listeners;       // +0x214

    void removeEntityListener(hkpEntityListener* listener);
    void removeEntityActivationListener(hkpEntityActivationListener* listener);
    void removeContactListener(hkpContactListener* listener);
};
DECOMP_OFFSET_ASSERT(hkpEntity, m_world, 0x08);
DECOMP_OFFSET_ASSERT(hkpEntity, m_contactListeners, 0x200);
DECOMP_OFFSET_ASSERT(hkpEntity, m_contactListenerCount, 0x204);
DECOMP_OFFSET_ASSERT(hkpEntity, m_listeners, 0x214);

struct Vec3 {
    float x;
    float y;
    float z;
};
DECOMP_SIZE_ASSERT(Vec3, 0x0c);

// ---------------------------------------------------------------------------
// combine::combineWheelListener
// Multiple-inheritance RTTI (Game.dll 0x108c90):
//   +0x00: hkReferencedObject (vtable RVA 0x104bfc, 2 slots)
//   +0x08: hkpContactListener (vtable RVA 0x104c08, 7 slots)
//   +0x0c: hkpEntityListener (vtable RVA 0x104c28, 6 slots)
//   +0x10: hkpEntityActivationListener (vtable RVA 0x104c44, 3 slots)
// Allocated size: 0x7c (124 bytes), verified from Game.dll 0x100b9440.
//
// Field offsets cross-verified across:
//   - ctor  0x100b9270 (this = +0x00)
//   - dtor  0x100b93b0 (this = +0x00)
//   - reset 0x100b94b0 (this = +0x00)
//   - entityAddedCallback     0x100b91f0 (this = +0x0c -> fstps [esi+0x10] == +0x1c)
//   - entityActivatedCallback 0x100b9260 (this = +0x10 -> fstps [esi+0x0c] == +0x1c)
//   - contactPointCallback    0x100b8a80 (this = +0x08, so obj offset = esi offset + 0x08):
//       [esi+0x14] -> +0x1c  m_lastWakeTime
//       [esi+0x18] -> +0x20  m_criticalSection (CRITICAL_SECTION, 0x18 bytes)
//       [esi+0x30] -> +0x38  m_contactPointSum (Vec3: +0x38, +0x3c, +0x40)
//       [esi+0x3c] -> +0x44  m_deepestNormal   (Vec3: +0x44, +0x48, +0x4c)
//       [esi+0x48] -> +0x50  m_contactCount
//       [esi+0x4c] -> +0x54  m_terrainContactCount
//       [esi+0x50] -> +0x58  m_wheel
//       [esi+0x54] -> +0x5c  m_contactEntity (ref-counted, released in 0x100b93b0 & 0x100b94b0)
//       [esi+0x58] -> +0x60  m_penetrationSum
//       [esi+0x5c] -> +0x64  m_impactSoundHandler
//       [esi+0x60] -> +0x68  m_impactSoundCs
//       [esi+0x64] -> +0x6c  m_lastTerrainImpactTime
//       [esi+0x68] -> +0x70  m_lastObjectImpactTime
//       [esi+0x6c] -> +0x74  m_lastTerrainImpactImpulse
//       [esi+0x70] -> +0x78  m_lastObjectImpactImpulse
// ---------------------------------------------------------------------------
namespace combine {

class combineWheelListener
    : public hkReferencedObject
    , public hkpContactListener
    , public hkpEntityListener
    , public hkpEntityActivationListener {
public:
    virtual ~combineWheelListener();

    // hkpContactListener
    virtual void contactPointCallback(const hkpContactPointEvent& event);

    // hkpEntityListener
    virtual void entityAddedCallback(hkpEntity* entity);
    virtual void entityDeletedCallback(hkpEntity* entity);

    // hkpEntityActivationListener
    virtual void entityActivatedCallback(hkpEntity* entity);

    void cleanup();

    u32 m_unk14;                       // +0x14 (zeroed in ctor 0x100b9270)
    u32 m_unk18;                       // +0x18 (zeroed in ctor 0x100b9270)
    float m_lastWakeTime;              // +0x1c
    hkCriticalSection m_criticalSection;// +0x20..+0x37
    Vec3 m_contactPointSum;            // +0x38..+0x43
    Vec3 m_deepestNormal;              // +0x44..+0x4f
    s32 m_contactCount;                // +0x50
    s32 m_terrainContactCount;         // +0x54
    void* m_wheel;                     // +0x58
    hkReferencedObject* m_contactEntity;// +0x5c
    float m_penetrationSum;            // +0x60
    void* m_impactSoundHandler;        // +0x64
    CRITICAL_SECTION* m_impactSoundCs; // +0x68
    float m_lastTerrainImpactTime;     // +0x6c
    float m_lastObjectImpactTime;      // +0x70
    float m_lastTerrainImpactImpulse;  // +0x74
    float m_lastObjectImpactImpulse;   // +0x78
};

DECOMP_OFFSET_ASSERT(combineWheelListener, m_unk14, 0x14);
DECOMP_OFFSET_ASSERT(combineWheelListener, m_unk18, 0x18);
DECOMP_OFFSET_ASSERT(combineWheelListener, m_lastWakeTime, 0x1c);
DECOMP_OFFSET_ASSERT(combineWheelListener, m_criticalSection, 0x20);
DECOMP_OFFSET_ASSERT(combineWheelListener, m_contactPointSum, 0x38);
DECOMP_OFFSET_ASSERT(combineWheelListener, m_deepestNormal, 0x44);
DECOMP_OFFSET_ASSERT(combineWheelListener, m_contactCount, 0x50);
DECOMP_OFFSET_ASSERT(combineWheelListener, m_terrainContactCount, 0x54);
DECOMP_OFFSET_ASSERT(combineWheelListener, m_wheel, 0x58);
DECOMP_OFFSET_ASSERT(combineWheelListener, m_contactEntity, 0x5c);
DECOMP_OFFSET_ASSERT(combineWheelListener, m_penetrationSum, 0x60);
DECOMP_OFFSET_ASSERT(combineWheelListener, m_impactSoundHandler, 0x64);
DECOMP_OFFSET_ASSERT(combineWheelListener, m_impactSoundCs, 0x68);
DECOMP_OFFSET_ASSERT(combineWheelListener, m_lastTerrainImpactTime, 0x6c);
DECOMP_OFFSET_ASSERT(combineWheelListener, m_lastObjectImpactTime, 0x70);
DECOMP_OFFSET_ASSERT(combineWheelListener, m_lastTerrainImpactImpulse, 0x74);
DECOMP_OFFSET_ASSERT(combineWheelListener, m_lastObjectImpactImpulse, 0x78);
DECOMP_SIZE_ASSERT(combineWheelListener, 0x7c);

} // namespace combine

// ---------------------------------------------------------------------------
// REFERENCED_OBJECT / EXE_VEHICLE_WHEEL_PARAMS / VEHICLE_WHEEL_PARAMS
// RTTI hierarchy (Game.dll 0x108958):
//   combine::VEHICLE_WHEEL_PARAMS
//     : combine::TERRAIN_WHEEL
//     : combine::INFLATABLE_WHEEL
//     : combine::EXE_VEHICLE_WHEEL_PARAMS (vtable RVA 0x104c54)
//     : REFERENCED_OBJECT                 (vtable RVA 0x100638)
// ---------------------------------------------------------------------------
class REFERENCED_OBJECT {
public:
    virtual ~REFERENCED_OBJECT();

    static void operator delete(void* p);

    s32 m_refCount;  // +0x04 (set to 1 in Game.dll 0x100b9b50)
};
DECOMP_OFFSET_ASSERT(REFERENCED_OBJECT, m_refCount, 0x04);
DECOMP_SIZE_ASSERT(REFERENCED_OBJECT, 0x08);

namespace combine {

// Verified from Game.dll 0x100b9b50 (ctor) and 0x100b9da0 (dtor).
struct EXE_VEHICLE_WHEEL_PARAMS : public REFERENCED_OBJECT {
    virtual ~EXE_VEHICLE_WHEEL_PARAMS();

    void* m_refObj08;        // +0x08 (released in dtor 0x100b9da0)
    void* m_refObj0c;        // +0x0c (released in dtor 0x100b9da0)
    void* m_refObj10;        // +0x10 (released in dtor 0x100b9da0)
    void* m_refObj14;        // +0x14 (released in dtor 0x100b9da0)
    u8 m_pad18[0x08];        // +0x18..+0x1f
    float m_transform[16];   // +0x20..+0x5f (identity 3x3 + zero row/col in ctor)
    float m_scale60;         // +0x60
    void* m_refObj64;        // +0x64 (released in dtor 0x100b9da0)
    float m_unk68;           // +0x68
    float m_unk6c;           // +0x6c
    u8 m_flag70;             // +0x70
    u8 m_pad71[0x03];        // +0x71..+0x73
    float m_unk74;           // +0x74
    float m_unk78;           // +0x78
    u32 m_unk7c;             // +0x7c
    void* m_refObj80;        // +0x80 (released in dtor 0x100b9da0)
    float m_unk84;           // +0x84
    void* m_refObj88;        // +0x88 (released in dtor 0x100b9da0)
    float m_unk8c;           // +0x8c
    float m_unk90;           // +0x90
    float m_unk94;           // +0x94
    void* m_refObj98;        // +0x98 (released in dtor 0x100b9da0)
    float m_unk9c;           // +0x9c
    u8 m_unkA0[0x90];        // +0xa0..+0x12f
    s32 m_unk130;            // +0x130 (set to -1 in ctor 0x100b9b50)
};
DECOMP_OFFSET_ASSERT(EXE_VEHICLE_WHEEL_PARAMS, m_refObj08, 0x08);
DECOMP_OFFSET_ASSERT(EXE_VEHICLE_WHEEL_PARAMS, m_refObj0c, 0x0c);
DECOMP_OFFSET_ASSERT(EXE_VEHICLE_WHEEL_PARAMS, m_refObj10, 0x10);
DECOMP_OFFSET_ASSERT(EXE_VEHICLE_WHEEL_PARAMS, m_refObj14, 0x14);
DECOMP_OFFSET_ASSERT(EXE_VEHICLE_WHEEL_PARAMS, m_transform, 0x20);
DECOMP_OFFSET_ASSERT(EXE_VEHICLE_WHEEL_PARAMS, m_refObj64, 0x64);
DECOMP_OFFSET_ASSERT(EXE_VEHICLE_WHEEL_PARAMS, m_refObj80, 0x80);
DECOMP_OFFSET_ASSERT(EXE_VEHICLE_WHEEL_PARAMS, m_refObj88, 0x88);
DECOMP_OFFSET_ASSERT(EXE_VEHICLE_WHEEL_PARAMS, m_refObj98, 0x98);
DECOMP_OFFSET_ASSERT(EXE_VEHICLE_WHEEL_PARAMS, m_unk130, 0x130);
DECOMP_SIZE_ASSERT(EXE_VEHICLE_WHEEL_PARAMS, 0x134);

// Intermediate bases in RTTI hierarchy (no additional vtables).
class INFLATABLE_WHEEL : public EXE_VEHICLE_WHEEL_PARAMS {
public:
    u8 m_inflatableData[0x0c];  // +0x134..+0x13f
};
DECOMP_SIZE_ASSERT(INFLATABLE_WHEEL, 0x140);

class TERRAIN_WHEEL : public INFLATABLE_WHEEL {
public:
    float m_terrain140;         // +0x140 (set to 1.0f in ctor 0x100a9880)
    u8 m_pad144[0x0c];          // +0x144..+0x14f
    float m_terrain150[6];      // +0x150..+0x167 (zeroed in ctor 0x100a9880)
    u8 m_terrainFlags168;       // +0x168 (masked &= ~7 in ctor 0x100a9880)
    u8 m_pad169[0x03];          // +0x169..+0x16b
};
DECOMP_OFFSET_ASSERT(TERRAIN_WHEEL, m_terrain140, 0x140);
DECOMP_OFFSET_ASSERT(TERRAIN_WHEEL, m_terrain150, 0x150);
DECOMP_OFFSET_ASSERT(TERRAIN_WHEEL, m_terrainFlags168, 0x168);
DECOMP_SIZE_ASSERT(TERRAIN_WHEEL, 0x16c);

// Verified from Game.dll 0x100a9880 (ctor) and 0x100a9910 (scalar deleting dtor).
class VEHICLE_WHEEL_PARAMS : public TERRAIN_WHEEL {
public:
    virtual ~VEHICLE_WHEEL_PARAMS();

    u32 m_pad16c;               // +0x16c
    float m_unk170;             // +0x170 (zeroed in ctor)
    Vec3 m_unk174;              // +0x174..+0x17f
    float m_unk180;             // +0x180 (zeroed in ctor)
    u8 m_unk184;                // +0x184 (zeroed in ctor)
    u8 m_flags185;              // +0x185 (masked &= ~0xf in ctor)
    u8 m_pad186[0x02];          // +0x186..+0x187
};
DECOMP_OFFSET_ASSERT(VEHICLE_WHEEL_PARAMS, m_unk170, 0x170);
DECOMP_OFFSET_ASSERT(VEHICLE_WHEEL_PARAMS, m_unk174, 0x174);
DECOMP_OFFSET_ASSERT(VEHICLE_WHEEL_PARAMS, m_unk180, 0x180);
DECOMP_OFFSET_ASSERT(VEHICLE_WHEEL_PARAMS, m_unk184, 0x184);
DECOMP_OFFSET_ASSERT(VEHICLE_WHEEL_PARAMS, m_flags185, 0x185);
DECOMP_SIZE_ASSERT(VEHICLE_WHEEL_PARAMS, 0x188);

} // namespace combine
