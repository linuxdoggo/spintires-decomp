#pragma once

#include "decomp_macros.h"

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Reconstructed Havok + Spintires Game.dll collision detector hierarchy
// (MSVC 9.0 SP1, x86). All offsets verified against Game.dll disassembly.

struct hkpCdBody {
    const void* m_shape;        // +0x00
    u32 m_shapeKey;             // +0x04
    const void* m_motion;       // +0x08
    const hkpCdBody* m_parent;  // +0x0C
};

DECOMP_OFFSET_ASSERT(hkpCdBody, m_shape, 0x00);
DECOMP_OFFSET_ASSERT(hkpCdBody, m_shapeKey, 0x04);
DECOMP_OFFSET_ASSERT(hkpCdBody, m_motion, 0x08);
DECOMP_OFFSET_ASSERT(hkpCdBody, m_parent, 0x0C);
DECOMP_SIZE_ASSERT(hkpCdBody, 0x10);

struct hkpTypedBroadPhaseHandle {
    u32 m_id;                   // +0x00 (collidable +0x14)
    s8 m_type;                  // +0x04 (collidable +0x18)
    s8 m_ownerOffset;           // +0x05 (collidable +0x19)
    s8 m_objectQualityType;     // +0x06 (collidable +0x1A)
    u8 m_pad07;                 // +0x07 (collidable +0x1B)
    u32 m_collisionFilterInfo;  // +0x08 (collidable +0x1C)
};

DECOMP_OFFSET_ASSERT(hkpTypedBroadPhaseHandle, m_collisionFilterInfo, 0x08);
DECOMP_SIZE_ASSERT(hkpTypedBroadPhaseHandle, 0x0C);

struct hkpCollidable : public hkpCdBody {
    s8 m_ownerOffset;                            // +0x10
    u8 m_forceCollideOntoPpu;                    // +0x11
    u16 m_shapeSizeOnSpu;                        // +0x12
    hkpTypedBroadPhaseHandle m_broadPhaseHandle; // +0x14
};

DECOMP_OFFSET_ASSERT(hkpCollidable, m_ownerOffset, 0x10);
DECOMP_OFFSET_ASSERT(hkpCollidable, m_broadPhaseHandle, 0x14);
DECOMP_SIZE_ASSERT(hkpCollidable, 0x20);

struct hkpWorld {
    u8 m_pad00[0x78];              // +0x00..0x77
    const void* m_collisionInput;  // +0x78
};

DECOMP_OFFSET_ASSERT(hkpWorld, m_collisionInput, 0x78);

// Minimal Havok memory allocator / router interfaces matching TlsGetValue(0x00cba834)
// sequence observed in Game.dll 0x1000cf80 and 0x1000ced0.
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    u8 m_pad00[0x2C];          // +0x00..0x2B
    hkMemoryAllocator* m_heap; // +0x2C
};

DECOMP_OFFSET_ASSERT(hkMemoryRouter, m_heap, 0x2C);

// Base class vtable RVA 0x000fac4c (Game.dll 0x100fac4c)
class hkpCdBodyPairCollector {
public:
    hkpCdBodyPairCollector();
    virtual ~hkpCdBodyPairCollector();
    virtual void addCdBodyPair(const hkpCdBody& bodyA, const hkpCdBody& bodyB) = 0;
    virtual void reset();

    static void operator delete(void* p);

    bool m_earlyOut; // +0x04
    u8 m_pad05[3];   // +0x05..0x07
};

DECOMP_OFFSET_ASSERT(hkpCdBodyPairCollector, m_earlyOut, 0x04);
DECOMP_SIZE_ASSERT(hkpCdBodyPairCollector, 0x08);

// Vector layout matching Game.dll's checked/pooled std::vector<u32> (0x18 bytes)
// observed in 0x10084370, 0x100ac6d0, 0x1000c880, and 0x1009d130.
struct SystemIdVector {
    void* m_aux;    // +0x00 (container proxy/aux pointer, collector +0x08)
    u32 m_pad04;    // +0x04 (collector +0x0C)
    u32 m_pad08;    // +0x08 (collector +0x10)
    u32* m_first;   // +0x0C (collector +0x14)
    u32* m_last;    // +0x10 (collector +0x18)
    u32* m_end;     // +0x14 (collector +0x1C)

    bool contains(const u32& systemId) const;
    void destroy();
};

DECOMP_OFFSET_ASSERT(SystemIdVector, m_aux, 0x00);
DECOMP_OFFSET_ASSERT(SystemIdVector, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(SystemIdVector, m_last, 0x10);
DECOMP_OFFSET_ASSERT(SystemIdVector, m_end, 0x14);
DECOMP_SIZE_ASSERT(SystemIdVector, 0x18);

namespace combine {

// Note: original class name in Game.dll RTTI contains single 'L' ("COLISION").
// Vtable RVA 0x000fac5c (Game.dll 0x100fac5c)
class SINGLE_COLISION_DETECTOR : public hkpCdBodyPairCollector {
public:
    virtual void addCdBodyPair(const hkpCdBody& bodyA, const hkpCdBody& bodyB);
    virtual bool checkCollision(const hkpCollidable* collidable, hkpWorld* world);
};

DECOMP_SIZE_ASSERT(SINGLE_COLISION_DETECTOR, 0x08);

// Vtable RVA 0x000fac70 (Game.dll 0x100fac70)
// Allocated with size 0x24 in Game.dll 0x1000c880; scalar deleting dtor calls
// inherited hkpCdBodyPairCollector::operator delete (blockFree size 8).
class COLLISION_DETECTOR_WITH_SYSTEM_ID_WHITELIST : public SINGLE_COLISION_DETECTOR {
public:
    virtual ~COLLISION_DETECTOR_WITH_SYSTEM_ID_WHITELIST();
    virtual void addCdBodyPair(const hkpCdBody& bodyA, const hkpCdBody& bodyB);
    virtual bool checkCollision(const hkpCollidable* collidable, hkpWorld* world);

    SystemIdVector m_systemIdWhitelist; // +0x08..0x1F
    const hkpCdBody* m_queryBody;       // +0x20
};

DECOMP_OFFSET_ASSERT(COLLISION_DETECTOR_WITH_SYSTEM_ID_WHITELIST, m_systemIdWhitelist, 0x08);
DECOMP_OFFSET_ASSERT(COLLISION_DETECTOR_WITH_SYSTEM_ID_WHITELIST, m_queryBody, 0x20);
DECOMP_SIZE_ASSERT(COLLISION_DETECTOR_WITH_SYSTEM_ID_WHITELIST, 0x24);

} // namespace combine
