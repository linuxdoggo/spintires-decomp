#include "decomp_macros.h"

// Partial layout reconstructed from observed accesses.
// The declaring class and earlier layout are not established.
struct MapTableProvider
{
    unsigned char unknown_00[0x20]; // Unobserved bytes before the table pointer.
    unsigned char* table;           // Byte map read and cleared through the pointer at +0x20.
};

// Partial layout reconstructed from observed accesses.
struct MappedEntryArray
{
    unsigned char unknown_00[0x0C]; // Unobserved bytes before the entry pointer.
    unsigned int* entries;          // Observed at offset 0x0C; array of packed 32-bit entries.
    int count;                      // Observed at offset 0x10; signed element count.

    void remapEntries(MapTableProvider* provider);
};

DECOMP_OFFSET_ASSERT(MapTableProvider, unknown_00, 0x00);
DECOMP_OFFSET_ASSERT(MapTableProvider, table, 0x20);
DECOMP_OFFSET_ASSERT(MappedEntryArray, unknown_00, 0x00);
DECOMP_OFFSET_ASSERT(MappedEntryArray, entries, 0x0C);
DECOMP_OFFSET_ASSERT(MappedEntryArray, count, 0x10);

// FUNCTION: SpinTires.exe 0x00704f60 ?remapEntries@MappedEntryArray@@QAEXPAUMapTableProvider@@@Z size=55
void MappedEntryArray::remapEntries(MapTableProvider* provider)
{
    // Live entries carry valid map indices in their upper 24 bits.
    for (int i = 0; i < count; ++i)
    {
        unsigned int& item = entries[i];
        unsigned char& mapping = provider->table[item >> 8];
        const unsigned char value = mapping;
        // Preserve the retail write order: replace the low byte, then clear
        // the map entry. This access aliases the packed word on x86.
        reinterpret_cast<unsigned char&>(item) = 0;
        item |= value;
        mapping = 0;
    }
}
