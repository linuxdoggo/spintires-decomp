#pragma once

#include <new>
#include <intrin.h>
#include "decomp_macros.h"

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* s1, const char* s2, size_t n);

// Minimal Havok allocator / router interfaces matching Game.dll TLS slot 0x00cba834
struct HkMediumAllocator {
    virtual ~HkMediumAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct HkMediumRouter {
    u8 m_pad00[0x2C];
    HkMediumAllocator* m_heap; // +0x2C
};
DECOMP_OFFSET_ASSERT(HkMediumRouter, m_heap, 0x2C);

inline HkMediumRouter* getMediumMemoryRouter() {
    return static_cast<HkMediumRouter*>(
        TlsGetValue(*reinterpret_cast<unsigned long*>(0x00CBA834))
    );
}

template <typename T>
inline void* allocMotorMemory() {
    void* p = getMediumMemoryRouter()->m_heap->blockAlloc(static_cast<int>(sizeof(T)));
#if defined(_MSC_VER)
    __assume(p != 0);
#endif
    static_cast<u16*>(p)[2] = static_cast<u16>(sizeof(T));
    return p;
}

// Havok constraint motor hierarchy (RTTI-verified, exact sizes from Game.dll 0x1009bff0..0x100ba2c3)
class hkMotorReferencedObject {
public:
    virtual ~hkMotorReferencedObject();
    virtual const void* getClassType() const;

    static void* operator new(size_t size) {
        return getMediumMemoryRouter()->m_heap->blockAlloc(static_cast<int>(size));
    }

    static void* operator new(size_t, void* p) {
        return p;
    }

    static void operator delete(void*, void*) {}

    static void operator delete(void* p) {
        if (p != 0) {
            hkMotorReferencedObject* obj = static_cast<hkMotorReferencedObject*>(p);
            getMediumMemoryRouter()->m_heap->blockFree(p, obj->m_memSizeAndFlags);
        }
    }

    u16 m_memSizeAndFlags; // +0x04
    s16 m_referenceCount;  // +0x06
};
DECOMP_OFFSET_ASSERT(hkMotorReferencedObject, m_memSizeAndFlags, 0x04);
DECOMP_OFFSET_ASSERT(hkMotorReferencedObject, m_referenceCount, 0x06);
DECOMP_SIZE_ASSERT(hkMotorReferencedObject, 0x08);

class hkpConstraintMotor : public hkMotorReferencedObject {
public:
    enum MotorType {
        TYPE_INVALID = 0,
        TYPE_POSITION = 1,
        TYPE_VELOCITY = 2,
        TYPE_SPRING_DAMPER = 3,
        TYPE_CALLBACK = 4
    };

    hkpConstraintMotor() {
        m_referenceCount = 1;
        m_type = TYPE_INVALID;
    }

    virtual hkpConstraintMotor* clone() const = 0;

    u8 m_type;      // +0x08
    u8 m_pad09[3];  // +0x09..0x0B
};
DECOMP_OFFSET_ASSERT(hkpConstraintMotor, m_type, 0x08);
DECOMP_SIZE_ASSERT(hkpConstraintMotor, 0x0C);

class hkpLimitedForceConstraintMotor : public hkpConstraintMotor {
public:
    hkpLimitedForceConstraintMotor()
        : m_minForce(-1e6f)
        , m_maxForce(1e6f) {}

    void setMinMaxForces(float minForce, float maxForce) {
        m_minForce = minForce;
        m_maxForce = maxForce;
    }

    float m_minForce; // +0x0C
    float m_maxForce; // +0x10
};
DECOMP_OFFSET_ASSERT(hkpLimitedForceConstraintMotor, m_minForce, 0x0C);
DECOMP_OFFSET_ASSERT(hkpLimitedForceConstraintMotor, m_maxForce, 0x10);
DECOMP_SIZE_ASSERT(hkpLimitedForceConstraintMotor, 0x14);

// Vtable RVA 0x10060c (Game.dll 0x1010060c), size 0x1C
class hkpSpringDamperConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    hkpSpringDamperConstraintMotor(float springConstant, float springDamping, float maxForce) {
        m_type = TYPE_INVALID;
        m_springConstant = springConstant;
        m_springDamping = springDamping;
        m_type = TYPE_SPRING_DAMPER;
        m_minForce = -maxForce;
        m_maxForce = maxForce;
    }

    virtual hkpConstraintMotor* clone() const;

    float m_springConstant; // +0x14
    float m_springDamping;  // +0x18
};
DECOMP_OFFSET_ASSERT(hkpSpringDamperConstraintMotor, m_springConstant, 0x14);
DECOMP_OFFSET_ASSERT(hkpSpringDamperConstraintMotor, m_springDamping, 0x18);
DECOMP_SIZE_ASSERT(hkpSpringDamperConstraintMotor, 0x1C);

// Vtable RVA 0x104380 (Game.dll 0x10104380), size 0x28
class hkpCallbackConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    hkpCallbackConstraintMotor(u32 callbackType, void* callbackFunc) {
        m_userData0 = 0;
        m_userData1 = 0;
        m_userData2 = 0;
        m_callbackFunc = callbackFunc;
        m_callbackType = callbackType;
        m_type = TYPE_CALLBACK;
    }

    virtual hkpConstraintMotor* clone() const;

    void* m_callbackFunc; // +0x14
    u32 m_callbackType;   // +0x18
    u32 m_userData0;      // +0x1C
    u32 m_userData1;      // +0x20
    u32 m_userData2;      // +0x24
};
DECOMP_OFFSET_ASSERT(hkpCallbackConstraintMotor, m_callbackFunc, 0x14);
DECOMP_OFFSET_ASSERT(hkpCallbackConstraintMotor, m_callbackType, 0x18);
DECOMP_OFFSET_ASSERT(hkpCallbackConstraintMotor, m_userData0, 0x1C);
DECOMP_SIZE_ASSERT(hkpCallbackConstraintMotor, 0x28);

// Vtable RVA 0x104c5c (Game.dll 0x10104c5c), size 0x20
class hkpVelocityConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    hkpVelocityConstraintMotor() {
        m_minForce = -1e6f;
        m_maxForce = 1e6f;
        m_velocityTarget = 1.0f;
        m_type = TYPE_VELOCITY;
        m_tau = 0.8f;
    }

    virtual hkpConstraintMotor* clone() const;

    float m_tau;                                   // +0x14
    float m_velocityTarget;                        // +0x18
    bool m_useVelocityTargetFromConstraintTargets; // +0x1C
    u8 m_pad1D[3];                                 // +0x1D..0x1F
};
DECOMP_OFFSET_ASSERT(hkpVelocityConstraintMotor, m_tau, 0x14);
DECOMP_OFFSET_ASSERT(hkpVelocityConstraintMotor, m_velocityTarget, 0x18);
DECOMP_OFFSET_ASSERT(hkpVelocityConstraintMotor, m_useVelocityTargetFromConstraintTargets, 0x1C);
DECOMP_SIZE_ASSERT(hkpVelocityConstraintMotor, 0x20);

// Vtable RVA 0x1005fc (Game.dll 0x101005fc), size 0x24
class hkpPositionConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    hkpPositionConstraintMotor()
        : m_tau(0.8f)
        , m_damping(1.0f)
        , m_constantRecoveryVelocity(1.0f)
        , m_proportionalRecoveryVelocity(2.0f) {
        m_type = TYPE_POSITION;
    }

    virtual hkpConstraintMotor* clone() const;

    float m_tau;                          // +0x14
    float m_damping;                      // +0x18
    float m_proportionalRecoveryVelocity; // +0x1C
    float m_constantRecoveryVelocity;     // +0x20
};
DECOMP_OFFSET_ASSERT(hkpPositionConstraintMotor, m_tau, 0x14);
DECOMP_OFFSET_ASSERT(hkpPositionConstraintMotor, m_damping, 0x18);
DECOMP_OFFSET_ASSERT(hkpPositionConstraintMotor, m_proportionalRecoveryVelocity, 0x1C);
DECOMP_OFFSET_ASSERT(hkpPositionConstraintMotor, m_constantRecoveryVelocity, 0x20);
DECOMP_SIZE_ASSERT(hkpPositionConstraintMotor, 0x24);

// Minimal structs for DEFAULT_VEHICLE_CONTROL (0x1000ff80)
// 8-byte alignment verified from drawPreview stack frame (`and esp, -8; sub esp, 0x10`).
struct __declspec(align(8)) MediumPoint {
    int x;
    int y;
};
DECOMP_SIZE_ASSERT(MediumPoint, 0x08);

struct MediumSurface {
    virtual long __stdcall QueryInterface(const void* riid, void** ppv) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct MediumD3DDevice {
    void** vtbl;

    long getRenderTarget(unsigned int index, MediumSurface** ppSurface) {
        typedef long (__stdcall *Fn)(MediumD3DDevice*, unsigned int, MediumSurface**);
        return reinterpret_cast<Fn>(vtbl[0x100 / 4])(this, index, ppSurface);
    }

    long setRenderTarget(unsigned int index, MediumSurface* pSurface) {
        typedef long (__stdcall *Fn)(MediumD3DDevice*, unsigned int, MediumSurface*);
        return reinterpret_cast<Fn>(vtbl[0x104 / 4])(this, index, pSurface);
    }
};

struct MediumDialogManager {
    u8 m_pad00[0x20];
    MediumD3DDevice* m_device; // +0x20
};
DECOMP_OFFSET_ASSERT(MediumDialogManager, m_device, 0x20);

struct MediumDialog {
    u8 m_pad00[0x2A];
    bool m_caption;                  // +0x2A
    u8 m_pad2B[0x38 - 0x2B];
    int m_x;                         // +0x38
    int m_y;                         // +0x3C
    u8 m_pad40[0x48 - 0x40];
    int m_captionHeight;             // +0x48
    u8 m_pad4C[0x6C - 0x4C];
    MediumDialogManager* m_manager;  // +0x6C
};
DECOMP_OFFSET_ASSERT(MediumDialog, m_caption, 0x2A);
DECOMP_OFFSET_ASSERT(MediumDialog, m_x, 0x38);
DECOMP_OFFSET_ASSERT(MediumDialog, m_y, 0x3C);
DECOMP_OFFSET_ASSERT(MediumDialog, m_captionHeight, 0x48);
DECOMP_OFFSET_ASSERT(MediumDialog, m_manager, 0x6C);

// Minimal structs for DIALOG_LOCKED_GARAGE (0x1001f480) and DIALOG_OBJECTIVE (0x100279e0)
struct MediumCargoItem {
    u8 m_pad00[0x3A8];
    u32 m_garagePoints; // +0x3A8
};
DECOMP_OFFSET_ASSERT(MediumCargoItem, m_garagePoints, 0x3A8);

struct MediumRackInfo {
    u8 m_pad00[0x48];
    u32* m_first; // +0x48
    u32* m_last;  // +0x4C
};
DECOMP_OFFSET_ASSERT(MediumRackInfo, m_first, 0x48);
DECOMP_OFFSET_ASSERT(MediumRackInfo, m_last, 0x4C);

struct MediumTruckBody {
    u8 m_pad00[0x3A8];
    u32 m_garagePoints; // +0x3A8
};

struct MediumTruckParent {
    u8 m_pad00[0x458];
    void* m_trailer; // +0x458
};

struct MediumTruck {
    virtual ~MediumTruck();
    virtual void vfunc1();
    virtual void destroySelf(int flags);

    void remove_cargo_item(u32 index); // 0x10090ce0 (custom LTCG ECX=this, stack index)

    u8 m_pad04[0x04];
    MediumTruckBody* m_body;        // +0x08
    MediumRackInfo* m_rack;         // +0x0C
    u8 m_pad10[0x12C - 0x10];
    MediumCargoItem** m_cargoFirst; // +0x12C
    MediumCargoItem** m_cargoLast;  // +0x130
    u8 m_pad134[0x3B0 - 0x134];
    u32 m_levelId;                  // +0x3B0
    u8 m_pad3B4[0x454 - 0x3B4];
    MediumTruckParent* m_parent;    // +0x454
};
DECOMP_OFFSET_ASSERT(MediumTruck, m_body, 0x08);
DECOMP_OFFSET_ASSERT(MediumTruck, m_rack, 0x0C);
DECOMP_OFFSET_ASSERT(MediumTruck, m_cargoFirst, 0x12C);
DECOMP_OFFSET_ASSERT(MediumTruck, m_cargoLast, 0x130);
DECOMP_OFFSET_ASSERT(MediumTruck, m_levelId, 0x3B0);
DECOMP_OFFSET_ASSERT(MediumTruck, m_parent, 0x454);

struct MediumString {
    u32 m_aux;
    union {
        char buf[16];
        char* ptr;
    } m_bx;
    u32 m_size;
    u32 m_res;

    const char* c_str() const {
        return (m_res >= 16) ? m_bx.ptr : m_bx.buf;
    }
};
DECOMP_SIZE_ASSERT(MediumString, 0x1C);

namespace combine {

class DEFAULT_VEHICLE_CONTROL {
public:
    virtual void drawPreview();

    u8 m_pad04[0x04];
    int m_x;                 // +0x08
    int m_y;                 // +0x0C
    u8 m_pad10[0x08];
    MediumDialog* m_pDialog; // +0x18
    u8 m_pad1C[0x60 - 0x1C];
    int m_mode;              // +0x60
};
DECOMP_OFFSET_ASSERT(DEFAULT_VEHICLE_CONTROL, m_x, 0x08);
DECOMP_OFFSET_ASSERT(DEFAULT_VEHICLE_CONTROL, m_y, 0x0C);
DECOMP_OFFSET_ASSERT(DEFAULT_VEHICLE_CONTROL, m_pDialog, 0x18);
DECOMP_OFFSET_ASSERT(DEFAULT_VEHICLE_CONTROL, m_mode, 0x60);

class LockedGarageDialog {
public:
    virtual void OnReceive(MediumTruck* truck);

    u8 m_pad04[0x24];
    void* m_station; // +0x28
};
DECOMP_OFFSET_ASSERT(LockedGarageDialog, m_station, 0x28);

class ObjectiveDialog {
public:
    virtual bool CanReceive(MediumTruck* truck);

    u8 m_pad04[0x24];
    u8* m_station; // +0x28
};
DECOMP_OFFSET_ASSERT(ObjectiveDialog, m_station, 0x28);

} // namespace combine
