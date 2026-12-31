#include "decomp_macros.h"

struct IndexedUIntArray {
    // Types are inferred from instruction use: the array hold unsigned 32-bit
    // values (unsigned compare), while indices/count are signed 32-bit values
    // (signed compare). The fields belong to a partial view of the object.
    const unsigned int* values;
    int count;

    int smallerChildIndex(int index) const;
};

DECOMP_OFFSET_ASSERT(IndexedUIntArray, values, 0x0);
DECOMP_OFFSET_ASSERT(IndexedUIntArray, count, 0x4);

// FUNCTION: SpinTires.exe 0x005aa0d0 ?smallerChildIndex@IndexedUIntArray@@QBEHH@Z size=34
int IndexedUIntArray::smallerChildIndex(int index) const
{
    int left = index * 2 + 1;
    int right = index * 2 + 2;

    if (right < count)
    {
        if (values[left] < values[right])
            return left;
        return right;
    }

    return left;
}
