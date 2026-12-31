#include "decomp_macros.h"

struct HashMapEntry64
{
    unsigned __int64 key;
    unsigned __int64 value;
};

struct HashMap64
{
    HashMapEntry64* entries;
    // Low 31 bits count live entries (insert path at 0x005bf490). Clear
    // retains bit 31; the storage-release path at 0x005bf7d0 tests that bit.
    unsigned int sizeAndFlags;
    int hashMask; // Capacity minus one (0x005bf810), also used by the find probe.

    void Clear();
};

DECOMP_OFFSET_ASSERT(HashMapEntry64, key, 0x00);
DECOMP_OFFSET_ASSERT(HashMapEntry64, value, 0x08);
DECOMP_SIZE_ASSERT(HashMapEntry64, 0x10);
DECOMP_OFFSET_ASSERT(HashMap64, entries, 0x00);
DECOMP_OFFSET_ASSERT(HashMap64, sizeAndFlags, 0x04);
DECOMP_OFFSET_ASSERT(HashMap64, hashMask, 0x08);
DECOMP_SIZE_ASSERT(HashMap64, 0x0c);

// FUNCTION: SpinTires.exe 0x005bf790 ?Clear@HashMap64@@QAEXXZ size=50
void HashMap64::Clear()
{
    // Increment modulo 2^32, then use MSVC x86's signed interpretation
    // for the loop bound, as the retail signed branch does.
    const int slotCount = static_cast<int>(static_cast<unsigned int>(hashMask) + 1u);
    for (int i = 0; i < slotCount; ++i)
    {
        entries[i].key = ~0ui64;
    }
    sizeAndFlags &= 0x80000000u;
}
