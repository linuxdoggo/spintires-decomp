#include "decomp_macros.h"

struct RangeEntry12 {
    unsigned int key;      // +0x0
    unsigned int length;   // +0x4
    unsigned int unknown8; // +0x8; type and semantics not observed
};

struct RangeArray12 {
    RangeEntry12* entries; // +0x0
    int count;             // +0x4

    static RangeEntry12* findEntry(RangeArray12* table, unsigned int key);
};

DECOMP_OFFSET_ASSERT(RangeEntry12, key, 0x0);
DECOMP_OFFSET_ASSERT(RangeEntry12, length, 0x4);
DECOMP_OFFSET_ASSERT(RangeEntry12, unknown8, 0x8);

DECOMP_OFFSET_ASSERT(RangeArray12, entries, 0x0);
DECOMP_OFFSET_ASSERT(RangeArray12, count, 0x4);

// FUNCTION: SpinTires.exe 0x008d00c0 ?findEntry@RangeArray12@@SAPAURangeEntry12@@PAU1@I@Z size=79
RangeEntry12* RangeArray12::findEntry(RangeArray12* table, unsigned int key)
{
    RangeEntry12* base = table->entries;
    int count = table->count;

    while (count > 0) {
        int mid = count / 2;
        RangeEntry12* entry = base + mid;
        unsigned int start = entry->key;

        if (key < start) {
            count = mid;
        } else {
            unsigned int end = start + entry->length;
            if (key < end) {
                return entry;
            }

            count = count - mid - 1;
            base = entry + 1;
        }
    }

    return 0;
}
