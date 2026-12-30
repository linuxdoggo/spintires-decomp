#include "decomp_macros.h"

// A 16-byte value copied as four 32-bit words. The original scalar type
// could be int or float; integer storage is used because only integer copies occur.
struct IntQuad {
    int field0;
    int field1;
    int field2;
    int field3;
};

DECOMP_OFFSET_ASSERT(IntQuad, field0, 0x00);
DECOMP_OFFSET_ASSERT(IntQuad, field1, 0x04);
DECOMP_OFFSET_ASSERT(IntQuad, field2, 0x08);
DECOMP_OFFSET_ASSERT(IntQuad, field3, 0x0c);

// Partial object exposing only the 16-byte destination block at 0xe0.
// The preceding storage is represented as 32-bit placeholders for layout.
struct QuadTarget {
    int unknown00[56];
    int value0;
    int value1;
    int value2;
    int value3;

    void SetQuad(const IntQuad& value);
};

DECOMP_OFFSET_ASSERT(QuadTarget, value0, 0xe0);
DECOMP_OFFSET_ASSERT(QuadTarget, value1, 0xe4);
DECOMP_OFFSET_ASSERT(QuadTarget, value2, 0xe8);
DECOMP_OFFSET_ASSERT(QuadTarget, value3, 0xec);

// FUNCTION: SpinTires.exe 0x00762d50 ?SetQuad@QuadTarget@@QAEXABUIntQuad@@@Z size=42
void QuadTarget::SetQuad(const IntQuad& value)
{
    value0 = value.field0;
    value1 = value.field1;
    value2 = value.field2;
    value3 = value.field3;
}
