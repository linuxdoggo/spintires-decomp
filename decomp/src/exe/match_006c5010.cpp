#include "decomp_macros.h"

struct CollisionObject;

// The callers use the first three values in a dot product and adjust the fourth.
struct ContactPlane {
    float x;
    float y;
    float z;
    float offset;
};

// The leading four words are copied without interpretation here.
struct ContactGeometry {
    u32 leading[4];
    ContactPlane plane;
};

struct ContactRecord {
    ContactGeometry geometry;
    ContactPlane plane;
    CollisionObject* first;
    CollisionObject* second;

    ContactRecord(CollisionObject* first, CollisionObject* second, const ContactGeometry& geometry);
};

DECOMP_OFFSET_ASSERT(ContactPlane, x, 0x0);
DECOMP_OFFSET_ASSERT(ContactPlane, y, 0x4);
DECOMP_OFFSET_ASSERT(ContactPlane, z, 0x8);
DECOMP_OFFSET_ASSERT(ContactPlane, offset, 0xc);
DECOMP_SIZE_ASSERT(ContactPlane, 0x10);
DECOMP_OFFSET_ASSERT(ContactGeometry, leading, 0x0);
DECOMP_OFFSET_ASSERT(ContactGeometry, plane, 0x10);
DECOMP_SIZE_ASSERT(ContactGeometry, 0x20);
DECOMP_OFFSET_ASSERT(ContactRecord, geometry, 0x0);
DECOMP_OFFSET_ASSERT(ContactRecord, plane, 0x20);
DECOMP_OFFSET_ASSERT(ContactRecord, first, 0x30);
DECOMP_OFFSET_ASSERT(ContactRecord, second, 0x34);
DECOMP_SIZE_ASSERT(ContactRecord, 0x38);

// FUNCTION: SpinTires.exe 0x006c5010 ??0ContactRecord@@QAE@PAUCollisionObject@@0ABUContactGeometry@@@Z size=64
ContactRecord::ContactRecord(CollisionObject* first, CollisionObject* second, const ContactGeometry& source)
    : geometry(source), first(first), second(second)
{
    plane = source.plane;
}
