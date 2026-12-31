#include "decomp_macros.h"

// Partial layout inferred from the disassembly. The leading and trailing
// padding fields stand in for unreconstructed members.
struct ContactMgrLimits {
    unsigned int unknown_00;
    unsigned short field_04; // Uncertain meaning; read as a 16-bit count.
    unsigned short field_06;
    unsigned int unknown_08;
    unsigned short field_0c; // Uncertain meaning; read as a 16-bit limit.
    unsigned short field_0e;
};

struct hkpSimpleConstraintContactMgr {
    unsigned int unknown_00[4];
    unsigned short currentCount; // Stored as 16 bits, updated from its low byte.
    unsigned short unknown_12;
    unsigned int unknown_14[10];
    ContactMgrLimits* limits; // Unknown concrete type; observed at offset 0x3c.
    int tryReserveContacts(int count);
};

DECOMP_OFFSET_ASSERT(ContactMgrLimits, field_04, 0x04);
DECOMP_OFFSET_ASSERT(ContactMgrLimits, field_06, 0x06);
DECOMP_OFFSET_ASSERT(ContactMgrLimits, field_0c, 0x0C);
DECOMP_OFFSET_ASSERT(ContactMgrLimits, field_0e, 0x0E);
DECOMP_OFFSET_ASSERT(hkpSimpleConstraintContactMgr, currentCount, 0x10);
DECOMP_OFFSET_ASSERT(hkpSimpleConstraintContactMgr, limits, 0x3C);

// FUNCTION: SpinTires.exe 0x00788930 ?tryReserveContacts@hkpSimpleConstraintContactMgr@@QAEHH@Z size=60
int hkpSimpleConstraintContactMgr::tryReserveContacts(int count)
{
    ContactMgrLimits* const limitData = this->limits;
    const unsigned int projectedBits = static_cast<unsigned int>(this->currentCount) +
                                       static_cast<unsigned int>(limitData->field_04) +
                                       static_cast<unsigned int>(count);
    // MSVC interprets the wrapped 32-bit result as signed for the comparison.
    const int projected = static_cast<int>(projectedBits);

    if (projected > static_cast<int>(limitData->field_0c) - 2) {
        return 1;
    }

    this->currentCount = static_cast<unsigned short>(
        static_cast<unsigned char>(
            static_cast<unsigned char>(this->currentCount) +
            static_cast<unsigned char>(count)));
    return 0;
}
