#include "decomp_macros.h"

// Partial reconstruction; field meanings and array capacities are inferred
// only where required to reproduce the observed offsets and behavior.

struct StateLookupEntry
{
    unsigned int firstValue;   // 0x0
    unsigned int secondValue;  // 0x4
};

DECOMP_OFFSET_ASSERT(StateLookupEntry, firstValue, 0x0);
DECOMP_OFFSET_ASSERT(StateLookupEntry, secondValue, 0x4);

struct StateLookupResult
{
    unsigned int combinedOffset;   // 0x0
    unsigned int currentValue;     // 0x4
    unsigned int entryFirstValue;  // 0x8
    unsigned int entrySecondValue; // 0xc
};

DECOMP_OFFSET_ASSERT(StateLookupResult, combinedOffset, 0x0);
DECOMP_OFFSET_ASSERT(StateLookupResult, currentValue, 0x4);
DECOMP_OFFSET_ASSERT(StateLookupResult, entryFirstValue, 0x8);
DECOMP_OFFSET_ASSERT(StateLookupResult, entrySecondValue, 0xc);

struct StateLookupTable
{
    // The exact purpose of the padding and the true array capacities are not
    // observable in this function. The capacities below align the observed
    // fields with their actual offsets.
    unsigned char padding_000[0x8];
    StateLookupEntry entries[32];        // 0x8
    unsigned char padding_108[0x4];
    unsigned int indexOffsets[32];       // 0x10c
    unsigned int baseOffset;             // 0x18c
    unsigned char padding_190[0x8];
    unsigned int currentValue;           // 0x198

    void fillState(unsigned int index, StateLookupResult* out) const;
};

DECOMP_OFFSET_ASSERT(StateLookupTable, entries, 0x8);
DECOMP_OFFSET_ASSERT(StateLookupTable, indexOffsets, 0x10c);
DECOMP_OFFSET_ASSERT(StateLookupTable, baseOffset, 0x18c);
DECOMP_OFFSET_ASSERT(StateLookupTable, currentValue, 0x198);

// FUNCTION: SpinTires.exe 0x009371f0 ?fillState@StateLookupTable@@QBEXIPAUStateLookupResult@@@Z size=51
void StateLookupTable::fillState(unsigned int index, StateLookupResult* out) const
{
    out->combinedOffset = baseOffset + indexOffsets[index];
    out->currentValue = currentValue;
    out->entryFirstValue = entries[index].firstValue;
    out->entrySecondValue = entries[index].secondValue;
}
