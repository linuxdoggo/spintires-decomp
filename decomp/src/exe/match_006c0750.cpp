#include "decomp_macros.h"

// MSVC9 passes this one-byte class result through the caller’s return buffer.
struct hkBool {
    char value;
    hkBool(bool b) : value(static_cast<char>(b)) {}
};
DECOMP_SIZE_ASSERT(hkBool, 1);
DECOMP_OFFSET_ASSERT(hkBool, value, 0x00);

struct hkpGroupFilter {
    unsigned char baseFields[0x34]; // Earlier members are not used here.
    unsigned int collisionLookupTable[32];

    hkBool isCollisionEnabled(unsigned int a, unsigned int b) const;
};
DECOMP_OFFSET_ASSERT(hkpGroupFilter, baseFields, 0x00);
DECOMP_OFFSET_ASSERT(hkpGroupFilter, collisionLookupTable, 0x34);

// FUNCTION: SpinTires.exe 0x006c0750 ?isCollisionEnabled@hkpGroupFilter@@QBE?AUhkBool@@II@Z size=109
hkBool hkpGroupFilter::isCollisionEnabled(unsigned int a, unsigned int b) const
{
    const unsigned int systemGroupMask = 0xffff0000u;
    const unsigned int subsystemMask = 0x3e0u;
    const unsigned int layerMask = 0x1fu;
    const unsigned int subsystemShift = 5;

    // Within a shared nonzero system group, either entry can exclude the other.
    if (((a ^ b) & systemGroupMask) == 0 && (a & systemGroupMask) != 0) {
        if ((((b >> subsystemShift) ^ a) & subsystemMask) == 0)
            return false;
        if ((((a >> subsystemShift) ^ b) & subsystemMask) == 0)
            return false;
        return true;
    }
    // The constructor at 0x006c08d0 initializes all 32 layer masks.
    return (collisionLookupTable[a & layerMask] & (1u << (b & layerMask))) != 0u;
}
