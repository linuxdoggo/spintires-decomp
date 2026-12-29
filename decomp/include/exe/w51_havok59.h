#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x0059xxxx Havok FPU math leaf bed + 0x00760bf0
// hkpRigidBodyCinfo ctor (unit exe/w51_havok59).
// ---------------------------------------------------------------------------

namespace w51_havok59 {

struct __declspec(align(16)) HkVec4 {
    union {
        struct {
            float x;   // +0x00
            float y;   // +0x04
            float z;   // +0x08
            float w;   // +0x0C
        };
        float m_quad[4];
    };

    void setRotatedDirA(const HkVec4& q, const HkVec4& d);
    void setRotatedDirB(const HkVec4& q, const HkVec4& d);
    void setRotatedInverseDirA(const HkVec4& q, const HkVec4& d);
    void setRotatedInverseDirB(const HkVec4& q, const HkVec4& d);

    void setTransformedPosQsA(const struct HkQsTransform& a, const HkVec4& b);
    void setTransformedPosQsB(const struct HkQsTransform& a, const HkVec4& b);
    void setTransformedInversePosQsA(const struct HkQsTransform& a, const HkVec4& b);
    void setTransformedInversePosQsB(const struct HkQsTransform& a, const HkVec4& b);

    void setTransformedPosQA(const struct HkQTransform& a, const HkVec4& b);
    void setTransformedPosQB(const struct HkQTransform& a, const HkVec4& b);
    void setTransformedInversePosQA(const struct HkQTransform& a, const HkVec4& b);
    void setTransformedInversePosQB(const struct HkQTransform& a, const HkVec4& b);

    void setQuatMul(const HkVec4& q0, const HkVec4& q1);

    __forceinline float dot3Quad(const HkVec4& a) const {
        float sum = 0.0f;
        for (int i = 0; i < 3; ++i) {
            sum += m_quad[i] * a.m_quad[i];
        }
        return sum;
    }
    __forceinline void setMul4Quad(float s, const HkVec4& a) {
        for (int i = 0; i < 4; ++i) {
            m_quad[i] = a.m_quad[i] * s;
        }
    }
    __forceinline void addMul4Quad(float s, const HkVec4& a) {
        for (int i = 0; i < 4; ++i) {
            m_quad[i] += a.m_quad[i] * s;
        }
    }
    __forceinline void setCrossQuad(const HkVec4& a, const HkVec4& b) {
        m_quad[0] = a.m_quad[1] * b.m_quad[2] - a.m_quad[2] * b.m_quad[1];
        m_quad[1] = a.m_quad[2] * b.m_quad[0] - a.m_quad[0] * b.m_quad[2];
        m_quad[2] = a.m_quad[0] * b.m_quad[1] - a.m_quad[1] * b.m_quad[0];
        m_quad[3] = 0.0f;
    }
    __forceinline void setAdd4Quad(const HkVec4& a, const HkVec4& b) {
        for (int i = 0; i < 4; ++i) {
            m_quad[i] = a.m_quad[i] + b.m_quad[i];
        }
    }
    __forceinline void _setRotatedInverseDirQuad(const HkVec4& q, const HkVec4& d);
};
DECOMP_SIZE_ASSERT(HkVec4, 0x10);
DECOMP_OFFSET_ASSERT(HkVec4, x, 0x00);
DECOMP_OFFSET_ASSERT(HkVec4, y, 0x04);
DECOMP_OFFSET_ASSERT(HkVec4, z, 0x08);
DECOMP_OFFSET_ASSERT(HkVec4, w, 0x0C);

struct __declspec(align(16)) HkMatrix3 {
    union {
        struct {
            HkVec4 m_col0;   // +0x00
            HkVec4 m_col1;   // +0x10
            HkVec4 m_col2;   // +0x20
        };
        HkVec4 m_cols[3];
    };

    void setFromQuat(const HkVec4& q);
};
DECOMP_SIZE_ASSERT(HkMatrix3, 0x30);
DECOMP_OFFSET_ASSERT(HkMatrix3, m_col0, 0x00);
DECOMP_OFFSET_ASSERT(HkMatrix3, m_col1, 0x10);
DECOMP_OFFSET_ASSERT(HkMatrix3, m_col2, 0x20);

struct __declspec(align(16)) HkTransform {
    HkMatrix3 m_rotation;   // +0x00
    HkVec4 m_translation;   // +0x30

    void setInverseA(const HkTransform& t);
    void setInverseB(const HkTransform& t);
};
DECOMP_SIZE_ASSERT(HkTransform, 0x40);
DECOMP_OFFSET_ASSERT(HkTransform, m_rotation, 0x00);
DECOMP_OFFSET_ASSERT(HkTransform, m_translation, 0x30);

struct __declspec(align(16)) HkQTransform {
    HkVec4 m_rotation;      // +0x00
    HkVec4 m_translation;   // +0x10
};
DECOMP_SIZE_ASSERT(HkQTransform, 0x20);
DECOMP_OFFSET_ASSERT(HkQTransform, m_rotation, 0x00);
DECOMP_OFFSET_ASSERT(HkQTransform, m_translation, 0x10);

struct __declspec(align(16)) HkQsTransform {
    HkVec4 m_translation;   // +0x00
    HkVec4 m_rotation;      // +0x10
    HkVec4 m_scale;         // +0x20
};
DECOMP_SIZE_ASSERT(HkQsTransform, 0x30);
DECOMP_OFFSET_ASSERT(HkQsTransform, m_translation, 0x00);
DECOMP_OFFSET_ASSERT(HkQsTransform, m_rotation, 0x10);
DECOMP_OFFSET_ASSERT(HkQsTransform, m_scale, 0x20);

struct __declspec(align(16)) HkRigidBodyCinfo {
    u32 m_collisionFilterInfo;        // +0x00
    void* m_shape;                    // +0x04
    u32 m_pad08;                      // +0x08
    u32 m_pad0c;                      // +0x0C
    HkVec4 m_position;                // +0x10
    HkVec4 m_rotation;                // +0x20
    HkVec4 m_linearVelocity;          // +0x30
    HkVec4 m_angularVelocity;         // +0x40
    HkMatrix3 m_inertiaTensor;        // +0x50
    HkVec4 m_centerOfMass;            // +0x80
    float m_mass;                     // +0x90
    float m_linearDamping;            // +0x94
    float m_angularDamping;           // +0x98
    float m_timeFactor;               // +0x9C
    float m_friction;                 // +0xA0
    float m_rollingFrictionMultiplier;// +0xA4
    float m_restitution;              // +0xA8
    float m_maxLinearVelocity;        // +0xAC
    float m_maxAngularVelocity;       // +0xB0
    u8 m_enableDeactivation;          // +0xB4
    u8 m_solverDeactivation;          // +0xB5
    u8 m_motionType;                  // +0xB6
    u8 m_padB7;                       // +0xB7
    float m_allowedPenetrationDepth;  // +0xB8
    float m_gravityFactor;            // +0xBC
    void* m_localFrame;               // +0xC0
    u8 m_autoRemoveLevel;             // +0xC4
    u8 m_padC5;                       // +0xC5
    u16 m_responseModifierFlags;      // +0xC6
    s8 m_qualityType;                 // +0xC8
    u8 m_numShapeKeysInContactPoint;  // +0xC9
    u8 m_forceCollideOntoPpu;         // +0xCA
    u8 m_isWeldingEnabled;            // +0xCB
    u8 m_enableVelocityLimits;        // +0xCC
    u8 m_padCD[3];                    // +0xCD

    HkRigidBodyCinfo();
};
DECOMP_SIZE_ASSERT(HkRigidBodyCinfo, 0xD0);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_collisionFilterInfo, 0x00);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_shape, 0x04);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_position, 0x10);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_rotation, 0x20);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_linearVelocity, 0x30);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_angularVelocity, 0x40);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_inertiaTensor, 0x50);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_centerOfMass, 0x80);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_mass, 0x90);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_linearDamping, 0x94);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_angularDamping, 0x98);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_timeFactor, 0x9C);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_friction, 0xA0);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_rollingFrictionMultiplier, 0xA4);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_restitution, 0xA8);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_maxLinearVelocity, 0xAC);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_maxAngularVelocity, 0xB0);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_enableDeactivation, 0xB4);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_solverDeactivation, 0xB5);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_motionType, 0xB6);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_allowedPenetrationDepth, 0xB8);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_gravityFactor, 0xBC);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_localFrame, 0xC0);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_autoRemoveLevel, 0xC4);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_responseModifierFlags, 0xC6);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_qualityType, 0xC8);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_numShapeKeysInContactPoint, 0xC9);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_forceCollideOntoPpu, 0xCA);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_isWeldingEnabled, 0xCB);
DECOMP_OFFSET_ASSERT(HkRigidBodyCinfo, m_enableVelocityLimits, 0xCC);

void __cdecl dot4_4vs4(
    const HkVec4& a0, const HkVec4& b0,
    const HkVec4& a1, const HkVec4& b1,
    const HkVec4& a2, const HkVec4& b2,
    const HkVec4& a3, const HkVec4& b3,
    HkVec4& dotsOut);

void __cdecl quatToRotation(const HkVec4& q, HkMatrix3& rotOut);

extern "C" const HkVec4 g_hkQuadRealHalf;   // 0x00bed080 (0.5, 0.5, 0.5, 0.5)
extern "C" const HkVec4 g_hkQuadReal1111;   // 0x00becfa0 (1.0, 1.0, 1.0, 1.0)
extern "C" const HkVec4 g_hkQuadReal0001;   // 0x00bed130 (0.0, 0.0, 0.0, 1.0)

} // namespace w51_havok59
