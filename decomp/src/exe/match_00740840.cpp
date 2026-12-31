#include "decomp_macros.h"

struct __declspec(align(16)) hkContactVector {
    float x;
    float y;
    float z;
    float w;
};

struct hkContactPoint {
    hkContactVector m_position;
    hkContactVector m_separatingNormal; // The w component stores the signed distance.

    float getDistance() const { return m_separatingNormal.w; }

    hkContactPoint& operator=(const hkContactPoint& other)
    {
        m_position = other.m_position;
        m_separatingNormal = other.m_separatingNormal;
        return *this;
    }
};

// Only the leading contact point is used here.
class hkpCdPoint {
public:
    hkContactPoint m_contact;
};

struct hkpCdPointCollector {
    virtual ~hkpCdPointCollector();
    virtual void addCdPoint(const hkpCdPoint& event) = 0;
    virtual void reset();

    float m_earlyOutDistance;
};

struct hkpSimpleClosestContactCollector : hkpCdPointCollector {
    virtual void addCdPoint(const hkpCdPoint& event);
    virtual void reset();

    bool m_hasHit;
    hkContactPoint m_contactPoint;
};

DECOMP_SIZE_ASSERT(hkContactVector, 0x10);
DECOMP_OFFSET_ASSERT(hkContactVector, x, 0x00);
DECOMP_OFFSET_ASSERT(hkContactVector, y, 0x04);
DECOMP_OFFSET_ASSERT(hkContactVector, z, 0x08);
DECOMP_OFFSET_ASSERT(hkContactVector, w, 0x0c);
DECOMP_SIZE_ASSERT(hkContactPoint, 0x20);
DECOMP_OFFSET_ASSERT(hkContactPoint, m_position, 0x00);
DECOMP_OFFSET_ASSERT(hkContactPoint, m_separatingNormal, 0x10);
DECOMP_OFFSET_ASSERT(hkpCdPoint, m_contact, 0x00);
DECOMP_OFFSET_ASSERT(hkpCdPointCollector, m_earlyOutDistance, 0x04);
DECOMP_OFFSET_ASSERT(hkpSimpleClosestContactCollector, m_hasHit, 0x08);
DECOMP_OFFSET_ASSERT(hkpSimpleClosestContactCollector, m_contactPoint, 0x10);

// FUNCTION: SpinTires.exe 0x00740840 ?addCdPoint@hkpSimpleClosestContactCollector@@UAEXABVhkpCdPoint@@@Z size=85
void hkpSimpleClosestContactCollector::addCdPoint(const hkpCdPoint& event)
{
    if (!m_hasHit || event.m_contact.getDistance() < m_contactPoint.getDistance()) {
        m_hasHit = true;
        m_contactPoint = event.m_contact;
        m_earlyOutDistance = event.m_contact.getDistance();
    }
}
