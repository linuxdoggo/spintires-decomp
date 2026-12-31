#include "decomp_macros.h"

class hkVector4 {
public:
    float x;
    float y;
    float z;
    float w;

    inline void set(float xValue, float yValue, float zValue, float wValue) {
        x = xValue;
        y = yValue;
        z = zValue;
        w = wValue;
    }
};
DECOMP_OFFSET_ASSERT(hkVector4, x, 0x0);
DECOMP_OFFSET_ASSERT(hkVector4, y, 0x4);
DECOMP_OFFSET_ASSERT(hkVector4, z, 0x8);
DECOMP_OFFSET_ASSERT(hkVector4, w, 0xc);
DECOMP_SIZE_ASSERT(hkVector4, 0x10);

class hkMatrix3 {
public:
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
};
DECOMP_OFFSET_ASSERT(hkMatrix3, m_col0, 0x00);
DECOMP_OFFSET_ASSERT(hkMatrix3, m_col1, 0x10);
DECOMP_OFFSET_ASSERT(hkMatrix3, m_col2, 0x20);
DECOMP_SIZE_ASSERT(hkMatrix3, 0x30);

// Partial layout: only the virtual member and inherited storage used here.
// The vptr and layout before m_inertiaAndMassInv are shared by the motion subclasses.
class hkpMotion {
public:
    virtual void setInertiaLocal(const hkMatrix3& inertia) = 0;

    unsigned char m_unmodeled[0xbc];
    hkVector4 m_inertiaAndMassInv;
};
DECOMP_OFFSET_ASSERT(hkpMotion, m_unmodeled, 0x04);
DECOMP_OFFSET_ASSERT(hkpMotion, m_inertiaAndMassInv, 0xc0);

class hkpBoxMotion : public hkpMotion {
public:
    virtual void setInertiaLocal(const hkMatrix3& inertia);
};
DECOMP_OFFSET_ASSERT(hkpBoxMotion, m_inertiaAndMassInv, 0xc0);

// FUNCTION: SpinTires.exe 0x0079b480 ?setInertiaLocal@hkpBoxMotion@@UAEXABVhkMatrix3@@@Z size=83
void hkpBoxMotion::setInertiaLocal(const hkMatrix3& inertia) {
    m_inertiaAndMassInv.set(1.0f / inertia.m_col0.x,
                         1.0f / inertia.m_col1.y,
                         1.0f / inertia.m_col2.z,
                         m_inertiaAndMassInv.w);
}
