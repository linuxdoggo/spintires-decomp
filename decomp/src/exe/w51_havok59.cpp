#include "exe/w51_havok59.h"

namespace w51_havok59 {

// ---------------------------------------------------------------------------
// Inline FPU vector helpers matching Havok's hkVector4 / hkSimdReal FPU path.
// ---------------------------------------------------------------------------

static __forceinline float hkDot3(const HkVec4& a, const HkVec4& b) {
    float sum = 0.0f;
    sum += a.x * b.x;
    sum += a.y * b.y;
    sum += a.z * b.z;
    return sum;
}

static __forceinline float hkDot4(const HkVec4& a, const HkVec4& b) {
    float sum = 0.0f;
    sum += a.x * b.x;
    sum += a.y * b.y;
    sum += a.z * b.z;
    sum += a.w * b.w;
    return sum;
}

static __forceinline void hkSetCross(HkVec4& dst, const HkVec4& a, const HkVec4& b) {
    dst.x = a.y * b.z - a.z * b.y;
    dst.y = a.z * b.x - a.x * b.z;
    dst.z = a.x * b.y - a.y * b.x;
    dst.w = 0.0f;
}

static __forceinline void hkSetMul4(HkVec4& dst, float s, const HkVec4& v) {
    dst.x = v.x * s;
    dst.y = v.y * s;
    dst.z = v.z * s;
    dst.w = v.w * s;
}

static __forceinline void hkAddMul4(HkVec4& dst, const HkVec4& v, float s) {
    dst.x += v.x * s;
    dst.y += v.y * s;
    dst.z += v.z * s;
    dst.w += v.w * s;
}

// Wrapped helpers produce MSVC 9's Variant B (`fld st(1); fmuls [esp+..]`)
// on the final cross addMul4, whereas direct inline produces Variant A
// (`flds [esp+..]; fmul st(2), st`).
static __forceinline void hkRotateDirWrap(HkVec4& out, const HkVec4& q, const HkVec4& d) {
    float qreal = q.w;
    float q2 = qreal * qreal;
    float q2m1 = q2 - g_hkQuadRealHalf.x;
    HkVec4 v0;
    hkSetMul4(v0, q2m1, d);
    float dot = hkDot3(q, d);
    hkAddMul4(v0, q, dot);
    HkVec4 cross;
    hkSetCross(cross, q, d);
    hkAddMul4(v0, cross, qreal);
    out.x = v0.x + v0.x;
    out.y = v0.y + v0.y;
    out.z = v0.z + v0.z;
    out.w = v0.w + v0.w;
}

static __forceinline void hkRotateInverseDirWrap(HkVec4& out, const HkVec4& q, const HkVec4& d) {
    float qreal = q.w;
    float q2 = qreal * qreal;
    float q2m1 = q2 - g_hkQuadRealHalf.x;
    HkVec4 v0;
    hkSetMul4(v0, q2m1, d);
    float dot = hkDot3(q, d);
    hkAddMul4(v0, q, dot);
    HkVec4 cross;
    hkSetCross(cross, d, q);
    hkAddMul4(v0, cross, qreal);
    out.x = v0.x + v0.x;
    out.y = v0.y + v0.y;
    out.z = v0.z + v0.z;
    out.w = v0.w + v0.w;
}

// ---------------------------------------------------------------------------
// Family 1: 4 x 337 B quaternion vector rotation + 0x00760bf0 ctor (337 B).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00598ce0 ?setRotatedDirA@HkVec4@w51_havok59@@QAEXABU12@0@Z size=337
// RELOC: 0x28 DIR32 _g_hkQuadRealHalf
void HkVec4::setRotatedDirA(const HkVec4& q, const HkVec4& d) {
    float qreal = q.w;
    float q2 = qreal * qreal;
    float q2m1 = q2 - g_hkQuadRealHalf.x;
    HkVec4 v0;
    v0.x = d.x * q2m1;
    v0.y = d.y * q2m1;
    v0.z = q2m1 * d.z;
    v0.w = d.w * q2m1;
    float dot = 0.0f;
    dot += q.x * d.x;
    dot += d.y * q.y;
    dot += q.z * d.z;
    v0.x += q.x * dot;
    v0.y += q.y * dot;
    v0.z += q.z * dot;
    v0.w += q.w * dot;
    HkVec4 cross;
    cross.x = q.y * d.z - d.y * q.z;
    cross.y = q.z * d.x - q.x * d.z;
    cross.z = d.y * q.x - q.y * d.x;
    cross.w = 0.0f;
    v0.x += cross.x * qreal;
    v0.y += cross.y * qreal;
    v0.z += cross.z * qreal;
    v0.w += cross.w * qreal;
    x = v0.x + v0.x;
    y = v0.y + v0.y;
    z = v0.z + v0.z;
    w = v0.w + v0.w;
}

// FUNCTION: SpinTires.exe 0x0059acf0 ?setRotatedDirB@HkVec4@w51_havok59@@QAEXABU12@0@Z size=337
// RELOC: 0x28 DIR32 _g_hkQuadRealHalf
void HkVec4::setRotatedDirB(const HkVec4& q, const HkVec4& d) {
    hkRotateDirWrap(*this, q, d);
}

// FUNCTION: SpinTires.exe 0x0059ae50 ?setRotatedInverseDirB@HkVec4@w51_havok59@@QAEXABU12@0@Z size=337
// RELOC: 0x28 DIR32 _g_hkQuadRealHalf
void HkVec4::setRotatedInverseDirB(const HkVec4& q, const HkVec4& d) {
    hkRotateInverseDirWrap(*this, q, d);
}

// FUNCTION: SpinTires.exe 0x0059afb0 ?setRotatedInverseDirA@HkVec4@w51_havok59@@QAEXABU12@0@Z size=337
// RELOC: 0x28 DIR32 _g_hkQuadRealHalf
void HkVec4::setRotatedInverseDirA(const HkVec4& q, const HkVec4& d) {
    float qreal = q.w;
    float q2 = qreal * qreal;
    float q2m1 = q2 - g_hkQuadRealHalf.x;
    HkVec4 v0;
    v0.x = d.x * q2m1;
    v0.y = d.y * q2m1;
    v0.z = q2m1 * d.z;
    v0.w = d.w * q2m1;
    float dot = 0.0f;
    dot += q.x * d.x;
    dot += d.y * q.y;
    dot += q.z * d.z;
    v0.x += q.x * dot;
    v0.y += q.y * dot;
    v0.z += q.z * dot;
    v0.w += q.w * dot;
    HkVec4 cross;
    cross.x = d.y * q.z - q.y * d.z;
    cross.y = q.x * d.z - q.z * d.x;
    cross.z = q.y * d.x - d.y * q.x;
    cross.w = 0.0f;
    v0.x += cross.x * qreal;
    v0.y += cross.y * qreal;
    v0.z += cross.z * qreal;
    v0.w += cross.w * qreal;
    x = v0.x + v0.x;
    y = v0.y + v0.y;
    z = v0.z + v0.z;
    w = v0.w + v0.w;
}

// FUNCTION: SpinTires.exe 0x00760bf0 ??0HkRigidBodyCinfo@w51_havok59@@QAE@XZ size=337
// RELOC: 0x12 DIR32 _g_hkQuadReal0001
// RELOC: 0x1b DIR32 _g_hkQuadReal0001 addend=4
// RELOC: 0x24 DIR32 _g_hkQuadReal0001 addend=8
// RELOC: 0x2d DIR32 _g_hkQuadReal0001 addend=12
// RELOC: 0xb1 DIR32 __real@3d4ccccd
// RELOC: 0xc5 DIR32 __real@3f000000
// RELOC: 0xd9 DIR32 __real@3ecccccd
// RELOC: 0xe5 DIR32 __real@43480000
// RELOC: 0x10e DIR32 __real@bf800000
HkRigidBodyCinfo::HkRigidBodyCinfo() {
    m_position.x = 0.0f;
    m_position.y = 0.0f;
    m_position.z = 0.0f;
    m_position.w = 0.0f;
    m_rotation = g_hkQuadReal0001;
    m_linearVelocity.x = 0.0f;
    m_linearVelocity.y = 0.0f;
    m_linearVelocity.z = 0.0f;
    m_linearVelocity.w = 0.0f;
    m_angularVelocity.x = 0.0f;
    m_angularVelocity.y = 0.0f;
    m_angularVelocity.z = 0.0f;
    m_angularVelocity.w = 0.0f;
    HkMatrix3* pInertia = &m_inertiaTensor;
    HkMatrix3* const* inertiaView = &pInertia;
    (*inertiaView)->m_col0.x = 0.0f;
    (*inertiaView)->m_col0.y = 0.0f;
    (*inertiaView)->m_col0.z = 0.0f;
    (*inertiaView)->m_col0.w = 0.0f;
    (*inertiaView)->m_col1.x = 0.0f;
    (*inertiaView)->m_col1.y = 0.0f;
    (*inertiaView)->m_col1.z = 0.0f;
    (*inertiaView)->m_col1.w = 0.0f;
    (*inertiaView)->m_col2.x = 0.0f;
    (*inertiaView)->m_col2.y = 0.0f;
    (*inertiaView)->m_col2.z = 0.0f;
    (*inertiaView)->m_col2.w = 0.0f;
    m_inertiaTensor.m_col0.x = 1.0f;
    m_inertiaTensor.m_col1.y = 1.0f;
    m_inertiaTensor.m_col2.z = 1.0f;
    m_centerOfMass.x = 0.0f;
    m_centerOfMass.y = 0.0f;
    m_centerOfMass.z = 0.0f;
    m_centerOfMass.w = 0.0f;
    m_mass = 1.0f;
    m_linearDamping = 0.0f;
    m_angularDamping = 0.05f;
    m_timeFactor = 1.0f;
    m_friction = 0.5f;
    m_rollingFrictionMultiplier = 0.0f;
    m_restitution = 0.4f;
    m_maxLinearVelocity = 200.0f;
    m_maxAngularVelocity = 200.0f;
    m_enableDeactivation = 1;
    m_solverDeactivation = 1;
    m_autoRemoveLevel = 1;
    m_gravityFactor = 1.0f;
    m_motionType = 2;
    m_allowedPenetrationDepth = -1.0f;
    m_collisionFilterInfo = 0;
    m_shape = 0;
    m_localFrame = 0;
    m_qualityType = -1;
    m_numShapeKeysInContactPoint = 0;
    m_forceCollideOntoPpu = 0;
    m_isWeldingEnabled = 0;
    m_responseModifierFlags = 0xFFFF;
    m_enableVelocityLimits = 0;
}

// ---------------------------------------------------------------------------
// Family 2: 2 x 516 B setTransformedInversePos(hkQsTransform, hkVector4).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059a780 ?setTransformedInversePosQsA@HkVec4@w51_havok59@@QAEXABUHkQsTransform@2@ABU12@@Z size=516
// RELOC: 0x6e DIR32 _g_hkQuadRealHalf
void HkVec4::setTransformedInversePosQsA(const HkQsTransform& a, const HkVec4& b) {
    HkVec4 temp = b;
    temp.x -= a.m_translation.x;
    temp.y -= a.m_translation.y;
    temp.z -= a.m_translation.z;
    temp.w -= a.m_translation.w;
    float qreal = a.m_rotation.w;
    float q2 = qreal * qreal;
    float q2m1 = q2 - g_hkQuadRealHalf.x;
    HkVec4 v0;
    hkSetMul4(v0, q2m1, temp);
    float dot = hkDot3(a.m_rotation, temp);
    hkAddMul4(v0, a.m_rotation, dot);
    HkVec4 cross;
    hkSetCross(cross, temp, a.m_rotation);
    hkAddMul4(v0, cross, qreal);
    temp.x = v0.x + v0.x;
    temp.y = v0.y + v0.y;
    temp.z = v0.z + v0.z;
    temp.w = v0.w + v0.w;
    HkVec4 invScale;
    invScale.x = 1.0f / a.m_scale.x;
    invScale.y = 1.0f / a.m_scale.y;
    invScale.z = 1.0f / a.m_scale.z;
    invScale.w = 1.0f / a.m_scale.w;
    x = invScale.x * temp.x;
    y = invScale.y * temp.y;
    z = invScale.z * temp.z;
    w = invScale.w * temp.w;
}

// FUNCTION: SpinTires.exe 0x0059b2f0 ?setTransformedInversePosQsB@HkVec4@w51_havok59@@QAEXABUHkQsTransform@2@ABU12@@Z size=516
// RELOC: 0x6e DIR32 _g_hkQuadRealHalf
void HkVec4::setTransformedInversePosQsB(const HkQsTransform& a, const HkVec4& b) {
    HkVec4 temp = b;
    temp.x -= a.m_translation.x;
    temp.y -= a.m_translation.y;
    temp.z -= a.m_translation.z;
    temp.w -= a.m_translation.w;
    float qreal = a.m_rotation.w;
    float q2 = qreal * qreal;
    float q2m1 = q2 - g_hkQuadRealHalf.x;
    HkVec4 v0;
    hkSetMul4(v0, q2m1, temp);
    float dot = hkDot3(a.m_rotation, temp);
    hkAddMul4(v0, a.m_rotation, dot);
    HkVec4 cross;
    hkSetCross(cross, temp, a.m_rotation);
    hkAddMul4(v0, cross, qreal);
    temp.x = v0.x + v0.x;
    temp.y = v0.y + v0.y;
    temp.z = v0.z + v0.z;
    temp.w = v0.w + v0.w;
    HkVec4 invScale;
    invScale.x = 1.0f / a.m_scale.x;
    invScale.y = 1.0f / a.m_scale.y;
    invScale.z = 1.0f / a.m_scale.z;
    invScale.w = 1.0f / a.m_scale.w;
    x = invScale.x * temp.x;
    y = invScale.y * temp.y;
    z = invScale.z * temp.z;
    w = invScale.w * temp.w;
}

// ---------------------------------------------------------------------------
// Family 3: 2 x 472 B setTransformedPos(hkQsTransform, hkVector4).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059a5a0 ?setTransformedPosQsB@HkVec4@w51_havok59@@QAEXABUHkQsTransform@2@ABU12@@Z size=472
// RELOC: 0x6f DIR32 _g_hkQuadRealHalf
void HkVec4::setTransformedPosQsB(const HkQsTransform& a, const HkVec4& b) {
    HkVec4 temp = b;
    temp.x = a.m_scale.x * temp.x;
    temp.y = a.m_scale.y * temp.y;
    temp.z = a.m_scale.z * temp.z;
    temp.w = a.m_scale.w * temp.w;
    hkRotateDirWrap(temp, a.m_rotation, temp);
    x = a.m_translation.x + temp.x;
    y = a.m_translation.y + temp.y;
    z = a.m_translation.z + temp.z;
    w = a.m_translation.w + temp.w;
}

// FUNCTION: SpinTires.exe 0x0059b110 ?setTransformedPosQsA@HkVec4@w51_havok59@@QAEXABUHkQsTransform@2@ABU12@@Z size=472
// RELOC: 0x6f DIR32 _g_hkQuadRealHalf
void HkVec4::setTransformedPosQsA(const HkQsTransform& a, const HkVec4& b) {
    HkVec4 temp = b;
    temp.x = a.m_scale.x * temp.x;
    temp.y = a.m_scale.y * temp.y;
    temp.z = a.m_scale.z * temp.z;
    temp.w = a.m_scale.w * temp.w;
    float qreal = a.m_rotation.w;
    float q2 = qreal * qreal;
    float q2m1 = q2 - g_hkQuadRealHalf.x;
    HkVec4 v0;
    hkSetMul4(v0, q2m1, temp);
    float dot = hkDot3(a.m_rotation, temp);
    hkAddMul4(v0, a.m_rotation, dot);
    HkVec4 cross;
    hkSetCross(cross, a.m_rotation, temp);
    hkAddMul4(v0, cross, qreal);
    temp.x = v0.x + v0.x;
    temp.y = v0.y + v0.y;
    temp.z = v0.z + v0.z;
    temp.w = v0.w + v0.w;
    x = a.m_translation.x + temp.x;
    y = a.m_translation.y + temp.y;
    z = a.m_translation.z + temp.z;
    w = a.m_translation.w + temp.w;
}

// ---------------------------------------------------------------------------
// Family 4: 2 x 427 B setTransformedPos(hkQTransform, hkVector4).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059a990 ?setTransformedPosQB@HkVec4@w51_havok59@@QAEXABUHkQTransform@2@ABU12@@Z size=427
// RELOC: 0x43 DIR32 _g_hkQuadRealHalf
void HkVec4::setTransformedPosQB(const HkQTransform& a, const HkVec4& b) {
    HkVec4 temp = b;
    hkRotateDirWrap(temp, a.m_rotation, temp);
    x = a.m_translation.x + temp.x;
    y = a.m_translation.y + temp.y;
    z = a.m_translation.z + temp.z;
    w = a.m_translation.w + temp.w;
}

// FUNCTION: SpinTires.exe 0x0059b500 ?setTransformedPosQA@HkVec4@w51_havok59@@QAEXABUHkQTransform@2@ABU12@@Z size=427
// RELOC: 0x43 DIR32 _g_hkQuadRealHalf
void HkVec4::setTransformedPosQA(const HkQTransform& a, const HkVec4& b) {
    HkVec4 temp = b;
    float qreal = a.m_rotation.w;
    float q2 = qreal * qreal;
    float q2m1 = q2 - g_hkQuadRealHalf.x;
    HkVec4 v0;
    hkSetMul4(v0, q2m1, temp);
    float dot = hkDot3(a.m_rotation, temp);
    hkAddMul4(v0, a.m_rotation, dot);
    HkVec4 cross;
    hkSetCross(cross, a.m_rotation, temp);
    hkAddMul4(v0, cross, qreal);
    temp.x = v0.x + v0.x;
    temp.y = v0.y + v0.y;
    temp.z = v0.z + v0.z;
    temp.w = v0.w + v0.w;
    x = a.m_translation.x + temp.x;
    y = a.m_translation.y + temp.y;
    z = a.m_translation.z + temp.z;
    w = a.m_translation.w + temp.w;
}

// ---------------------------------------------------------------------------
// Family 5: 2 x 425 B setTransformedInversePos(hkQTransform, hkVector4).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059ab40 ?setTransformedInversePosQB@HkVec4@w51_havok59@@QAEXABUHkQTransform@2@ABU12@@Z size=425
// RELOC: 0x6f DIR32 _g_hkQuadRealHalf
void HkVec4::setTransformedInversePosQB(const HkQTransform& a, const HkVec4& b) {
    HkVec4 temp = b;
    temp.x -= a.m_translation.x;
    temp.y -= a.m_translation.y;
    temp.z -= a.m_translation.z;
    temp.w -= a.m_translation.w;
    hkRotateInverseDirWrap(*this, a.m_rotation, temp);
}

// FUNCTION: SpinTires.exe 0x0059b6b0 ?setTransformedInversePosQA@HkVec4@w51_havok59@@QAEXABUHkQTransform@2@ABU12@@Z size=425
// RELOC: 0x6f DIR32 _g_hkQuadRealHalf
void HkVec4::setTransformedInversePosQA(const HkQTransform& a, const HkVec4& b) {
    HkVec4 temp = b;
    temp.x -= a.m_translation.x;
    temp.y -= a.m_translation.y;
    temp.z -= a.m_translation.z;
    temp.w -= a.m_translation.w;
    float qreal = a.m_rotation.w;
    float q2 = qreal * qreal;
    float q2m1 = q2 - g_hkQuadRealHalf.x;
    HkVec4 v0;
    hkSetMul4(v0, q2m1, temp);
    float dot = hkDot3(a.m_rotation, temp);
    hkAddMul4(v0, a.m_rotation, dot);
    HkVec4 cross;
    hkSetCross(cross, temp, a.m_rotation);
    hkAddMul4(v0, cross, qreal);
    x = v0.x + v0.x;
    y = v0.y + v0.y;
    z = v0.z + v0.z;
    w = v0.w + v0.w;
}

// ---------------------------------------------------------------------------
// Family 6: 2 x 207 B hkTransform::setInverse.
// ---------------------------------------------------------------------------

static __forceinline void hkSetInverseImpl(HkTransform& dst, const HkTransform& t) {
    dst.m_rotation.m_col0.x = t.m_rotation.m_col0.x;
    dst.m_rotation.m_col1.y = t.m_rotation.m_col1.y;
    dst.m_rotation.m_col2.z = t.m_rotation.m_col2.z;
    dst.m_rotation.m_col0.w = 0.0f;
    dst.m_rotation.m_col1.w = 0.0f;
    dst.m_rotation.m_col2.w = 0.0f;
    dst.m_rotation.m_col0.y = t.m_rotation.m_col1.x;
    dst.m_rotation.m_col1.x = t.m_rotation.m_col0.y;
    dst.m_rotation.m_col0.z = t.m_rotation.m_col2.x;
    dst.m_rotation.m_col2.x = t.m_rotation.m_col0.z;
    dst.m_rotation.m_col1.z = t.m_rotation.m_col2.y;
    dst.m_rotation.m_col2.y = t.m_rotation.m_col1.z;

    HkVec4 negT;
    negT.x = -t.m_translation.x;
    negT.y = -t.m_translation.y;
    negT.z = -t.m_translation.z;

    const HkMatrix3* pRot = &dst.m_rotation;
    const HkMatrix3* const* rotView = &pRot;
    const HkMatrix3& r = **rotView;
    dst.m_translation.x = r.m_col0.x * negT.x + r.m_col1.x * negT.y + r.m_col2.x * negT.z;
    dst.m_translation.y = r.m_col0.y * negT.x + r.m_col1.y * negT.y + r.m_col2.y * negT.z;
    dst.m_translation.z = r.m_col0.z * negT.x + r.m_col1.z * negT.y + r.m_col2.z * negT.z;
    dst.m_translation.w = r.m_col0.w * negT.x + r.m_col1.w * negT.y + r.m_col2.w * negT.z;
}

// FUNCTION: SpinTires.exe 0x005960a0 ?setInverseA@HkTransform@w51_havok59@@QAEXABU12@@Z size=207
void HkTransform::setInverseA(const HkTransform& t) {
    hkSetInverseImpl(*this, t);
}

// FUNCTION: SpinTires.exe 0x00596ba0 ?setInverseB@HkTransform@w51_havok59@@QAEXABU12@@Z size=207
void HkTransform::setInverseB(const HkTransform& t) {
    hkSetInverseImpl(*this, t);
}

// ---------------------------------------------------------------------------
// Solo 1: 0x005989d0 (296 B) hkQuaternion::setMul.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005989d0 ?setQuatMul@HkVec4@w51_havok59@@QAEXABU12@0@Z size=296
void HkVec4::setQuatMul(const HkVec4& q0, const HkVec4& q1) {
    HkVec4 vec;
    hkSetCross(vec, q0, q1);
    float r0 = q0.w;
    hkAddMul4(vec, q1, r0);
    float r1 = q1.w;
    hkAddMul4(vec, q0, r1);
    float w0 = q0.w;
    float w1 = q1.w;
    float d = hkDot3(q0, q1);
    *this = vec;
    w = w0 * w1 - d;
}

// ---------------------------------------------------------------------------
// Solo 2: 0x00599fb0 (272 B) hkVector4Util::dot4_4vs4.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00599fb0 ?dot4_4vs4@w51_havok59@@YAXABUHkVec4@1@0000000AAU21@@Z size=272
void __cdecl dot4_4vs4(
    const HkVec4& a0, const HkVec4& b0,
    const HkVec4& a1, const HkVec4& b1,
    const HkVec4& a2, const HkVec4& b2,
    const HkVec4& a3, const HkVec4& b3,
    HkVec4& dotsOut) {
    float d3 = hkDot4(a3, b3);
    float d2 = hkDot4(a2, b2);
    float d1 = hkDot4(a1, b1);
    float d0 = hkDot4(a0, b0);
    dotsOut.x = d0;
    dotsOut.y = d1;
    dotsOut.z = d2;
    dotsOut.w = d3;
}

// ---------------------------------------------------------------------------
// Solo 3 & 4: 0x0059b8b0 (450 B) & 0x0059bd40 (447 B) quat -> HkMatrix3.
// ---------------------------------------------------------------------------

static __forceinline void hkQuatToRotationImpl(const HkVec4& qIn, HkMatrix3& r) {
    HkVec4 q = qIn;
    HkVec4 v2;
    v2.x = q.x + q.x;
    v2.y = q.y + q.y;
    v2.z = q.z + q.z;

    HkVec4 qx;
    qx.x = v2.x * q.x;
    qx.y = v2.y * q.x;
    qx.z = v2.z * q.x;

    HkVec4 qy;
    qy.y = v2.y * q.y;
    qy.z = v2.z * q.y;

    HkVec4 qz;
    qz.z = v2.z * q.z;

    HkVec4 qw;
    float w = q.w;
    qw.x = w * v2.x;
    qw.y = w * v2.y;
    qw.z = w * v2.z;

    float one = g_hkQuadReal1111.x;

    HkVec4 c0;
    float yy_zz = qz.z + qy.y;
    c0.x = one - yy_zz;
    c0.y = qw.z + qx.y;
    c0.z = qx.z - qw.y;
    c0.w = 0.0f;

    HkVec4 c1;
    c1.x = qx.y - qw.z;
    float xx_zz = qx.x + qz.z;
    c1.y = one - xx_zz;
    c1.z = qy.z + qw.x;
    c1.w = 0.0f;

    HkVec4 c2;
    c2.x = qw.y + qx.z;
    c2.y = qy.z - qw.x;
    float xx_yy = qx.x + qy.y;
    c2.z = one - xx_yy;
    c2.w = 0.0f;

    r.m_col0 = c0;
    r.m_col1 = c1;
    r.m_col2 = c2;
}

// FUNCTION: SpinTires.exe 0x0059b8b0 ?setFromQuat@HkMatrix3@w51_havok59@@QAEXABUHkVec4@2@@Z size=450
// RELOC: 0xb1 DIR32 _g_hkQuadReal1111
void HkMatrix3::setFromQuat(const HkVec4& q) {
    hkQuatToRotationImpl(q, *this);
}

// FUNCTION: SpinTires.exe 0x0059bd40 ?quatToRotation@w51_havok59@@YAXABUHkVec4@1@AAUHkMatrix3@1@@Z size=447
// RELOC: 0xad DIR32 _g_hkQuadReal1111
void __cdecl quatToRotation(const HkVec4& q, HkMatrix3& rotOut) {
    hkQuatToRotationImpl(q, rotOut);
}

} // namespace w51_havok59
