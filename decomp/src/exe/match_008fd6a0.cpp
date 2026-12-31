#include "decomp_macros.h"

// Partial result structure written by fillDescriptor.
// Field meanings and exact semantic types are uncertain; all observed fields are 32-bit.
struct StateDescriptor {
    int typeCode;
    int entryCount;
    int firstValue;
    int secondValue;
    int recordSize;
};

DECOMP_OFFSET_ASSERT(StateDescriptor, typeCode, 0x00);
DECOMP_OFFSET_ASSERT(StateDescriptor, entryCount, 0x04);
DECOMP_OFFSET_ASSERT(StateDescriptor, firstValue, 0x08);
DECOMP_OFFSET_ASSERT(StateDescriptor, secondValue, 0x0C);
DECOMP_OFFSET_ASSERT(StateDescriptor, recordSize, 0x10);

// Partial source object containing the fields observed by the function.
// The first 0x10 bytes and the field at 0x1C are not accessed here.
// All observed fields are 32-bit; their semantic meanings are uncertain.
struct StateSource {
    unsigned char unknown_00[0x10];
    int mode;
    int valueA;
    int valueB;
    unsigned char unknown_1C[0x04];
    int valueC;
    int valueD;

    int fillDescriptor(StateDescriptor* out);
};

DECOMP_OFFSET_ASSERT(StateSource, mode, 0x10);
DECOMP_OFFSET_ASSERT(StateSource, valueA, 0x14);
DECOMP_OFFSET_ASSERT(StateSource, valueB, 0x18);
DECOMP_OFFSET_ASSERT(StateSource, valueC, 0x20);
DECOMP_OFFSET_ASSERT(StateSource, valueD, 0x24);

// FUNCTION: SpinTires.exe 0x008fd6a0 ?fillDescriptor@StateSource@@QAEHPAUStateDescriptor@@@Z size=84
int StateSource::fillDescriptor(StateDescriptor* out)
{
    if (this->mode == 0) {
        out->typeCode = 7;
        out->secondValue = this->valueB;
        out->firstValue = this->valueA;
        out->recordSize = 4;
        out->entryCount = 1;
    } else {
        out->typeCode = 9;
        out->secondValue = this->valueD;
        out->firstValue = this->valueC;
        out->recordSize = 8;
        out->entryCount = 1;
    }

    return 0;
}
