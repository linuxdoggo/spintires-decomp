#include "decomp_macros.h"

// Both halfwords are accessed separately by the caller at 0x006ce040.
struct IndexedRecord
{
    unsigned short key;
    unsigned short index;
};

DECOMP_OFFSET_ASSERT(IndexedRecord, key, 0);
DECOMP_OFFSET_ASSERT(IndexedRecord, index, 2);
DECOMP_SIZE_ASSERT(IndexedRecord, 4);

struct SpinVector
{
    IndexedRecord* m_pElements;
    int m_nCount;
    unsigned int m_capacityAndFlags;
    void RemoveTwoAt(int first, int second);
};

DECOMP_OFFSET_ASSERT(SpinVector, m_pElements, 0);
DECOMP_OFFSET_ASSERT(SpinVector, m_nCount, 4);
DECOMP_OFFSET_ASSERT(SpinVector, m_capacityAndFlags, 8);
DECOMP_SIZE_ASSERT(SpinVector, 12);

// FUNCTION: SpinTires.exe 0x006ca540 ?RemoveTwoAt@SpinVector@@QAEXHH@Z size=83
void SpinVector::RemoveTwoAt(int first, int second)
{
    // The sweep supplies two ordered endpoint positions (0x006ce040).
    // As with an unchecked array erase, require 0 <= first < second < m_nCount.
    IndexedRecord* current = m_pElements + first;
    IndexedRecord* middle = m_pElements + second - 1;
    for (; current < middle; ++current)
        *current = current[1];

    IndexedRecord* end = m_pElements + m_nCount - 2;
    m_nCount -= 2;
    for (; current < end; ++current)
        *current = current[2];
}
