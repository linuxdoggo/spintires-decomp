#include "decomp_macros.h"

struct BroadPhaseHandle
{
    // 0x00; read as a 32-bit slot index and also as a 16-bit value.
    unsigned int slot;
};

struct BroadPhaseEntry
{
    BroadPhaseHandle* object; // 0x00
    unsigned int metadata;        // 0x04
};

struct BroadPhaseCell
{
    unsigned char reserved[0x1E];
    unsigned short handleSlot; // 0x1E
};

struct BroadPhaseBucket
{
    BroadPhaseCell* cells; // 0x00; points to an array of 0x20-byte allocation cells
    unsigned char reserved[0x1C];
};

struct hkpTreeBroadPhase
{
    unsigned char baseFields[0x20]; // Base-class layout not reconstructed here.
    BroadPhaseBucket buckets[5]; // Constructor 0x0065d790: five records at +0x20, stride 0x20.
    BroadPhaseEntry* entries;      // 0xC0; array of 8-byte entries
    int entry_count;                  // 0xC4

    void releaseEntries(int count);
};

DECOMP_OFFSET_ASSERT(BroadPhaseHandle, slot, 0x00);
DECOMP_OFFSET_ASSERT(BroadPhaseEntry, object, 0x00);
DECOMP_OFFSET_ASSERT(BroadPhaseEntry, metadata, 0x04);
DECOMP_OFFSET_ASSERT(BroadPhaseCell, handleSlot, 0x1E);
DECOMP_SIZE_ASSERT(BroadPhaseCell, 0x20);
DECOMP_SIZE_ASSERT(BroadPhaseBucket, 0x20);
DECOMP_SIZE_ASSERT(BroadPhaseEntry, 0x08);
DECOMP_OFFSET_ASSERT(BroadPhaseBucket, cells, 0x00);
DECOMP_OFFSET_ASSERT(hkpTreeBroadPhase, baseFields, 0x00);
DECOMP_OFFSET_ASSERT(hkpTreeBroadPhase, buckets, 0x20);
DECOMP_OFFSET_ASSERT(hkpTreeBroadPhase, entries, 0xC0);
DECOMP_OFFSET_ASSERT(hkpTreeBroadPhase, entry_count, 0xC4);

// FUNCTION: SpinTires.exe 0x0065bd90 ?releaseEntries@hkpTreeBroadPhase@@QAEXH@Z size=113
void hkpTreeBroadPhase::releaseEntries(int count)
{
    // The single and batch removal paths (0x0065e9f0 and 0x0065ea50)
    // pass the number to remove from the live tail: 0 <= count <= entry_count.
    // For live records, the packed bucket selector is in 0..4 and its cell
    // index is within that bucket. The five buckets are initialized at
    // 0x0065d790; the removal preparation at 0x0065cfe0 uses the same fields.
    enum { BucketShift = 21, BucketMask = 0x0F };
    BroadPhaseEntry* entry = entries + (entry_count - count);

    if (count > 0)
    {
        int remaining = count;
        do
        {
            if (entry->object != 0)
            {
                BroadPhaseEntry* destination = entries + entry->object->slot;
                *destination = *entry;

                unsigned int metadata = destination->metadata;
                BroadPhaseHandle* object = destination->object;
                unsigned int cell_index = static_cast<unsigned short>(destination->metadata);
                unsigned short slot = static_cast<unsigned short>(object->slot);
                unsigned int bucket = (metadata >> BucketShift) & BucketMask;
                BroadPhaseCell* cells = buckets[bucket].cells;

                cells[cell_index].handleSlot = slot;
            }

            ++entry;
            --remaining;
        }
        while (remaining != 0);
    }

    entry_count -= count;
}
