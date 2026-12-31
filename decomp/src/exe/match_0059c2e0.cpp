#include "decomp_macros.h"

// Uncertain: the exact semantic type of the two input bytes is unknown.
// The disassembly only shows two byte-sized zero-extended/byte comparisons.
struct PairLookupEntry
{
    unsigned char second_key;   // compared with input byte 1
    unsigned char unknown_01;
    unsigned char unknown_02;
    unsigned char unknown_03;
    unsigned char first_key;    // compared with input byte 0
    unsigned char result;
    unsigned char unknown_06;
    unsigned char unknown_07;
};

// Partial reconstruction; unobserved fields are represented as padding.
// Uncertain: fallback_base may be signed or unsigned; the observed uses are
// compatible with a 32-bit int.
struct PairLookupTable
{
    unsigned int unknown_00[12]; // 0x00..0x2F
    int fallback_base;            // 0x30
    unsigned int unknown_34;      // 0x34
    PairLookupEntry entries[2];   // 0x38..0x47
    int entry_count;              // 0x48

    int lookup_value(const unsigned char* pair);
};

DECOMP_OFFSET_ASSERT(PairLookupEntry, second_key, 0x00);
DECOMP_OFFSET_ASSERT(PairLookupEntry, first_key, 0x04);
DECOMP_OFFSET_ASSERT(PairLookupEntry, result, 0x05);
DECOMP_OFFSET_ASSERT(PairLookupTable, fallback_base, 0x30);
DECOMP_OFFSET_ASSERT(PairLookupTable, entries, 0x38);
DECOMP_OFFSET_ASSERT(PairLookupTable, entry_count, 0x48);

// FUNCTION: SpinTires.exe 0x0059c2e0 ?lookup_value@PairLookupTable@@QAEHPBE@Z size=78
int PairLookupTable::lookup_value(const unsigned char* pair)
{
    const int count = this->entry_count;

    for (int i = 0; i < count; ++i)
    {
        if (pair[1] == this->entries[i].second_key &&
            pair[0] == this->entries[i].first_key)
        {
            return this->entries[i].result;
        }
    }

    return this->fallback_base + pair[1];
}
