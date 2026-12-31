#include "decomp_macros.h"

// The dwords at +0x18 and +0x24 are inferred to be counts; their exact
// original signedness is not observable from these functions alone.
struct IndexedValueTable {
    unsigned int pad_0000;
    unsigned int pad_0004;
    unsigned int pad_0008;
    unsigned int pad_000c;
    int storageType;      // +0x10
    int* values32;        // +0x14
    int count32;          // +0x18
    unsigned int pad_001c;
    __int64* values64;    // +0x20
    int count64;          // +0x24

    int FUN_008fd700() const;
    int FUN_008fd720(int index) const;
    __int64 FUN_008fd750(int index) const;
};

DECOMP_OFFSET_ASSERT(IndexedValueTable, storageType, 0x10);
DECOMP_OFFSET_ASSERT(IndexedValueTable, values32, 0x14);
DECOMP_OFFSET_ASSERT(IndexedValueTable, count32, 0x18);
DECOMP_OFFSET_ASSERT(IndexedValueTable, values64, 0x20);
DECOMP_OFFSET_ASSERT(IndexedValueTable, count64, 0x24);

// FUNCTION: SpinTires.exe 0x008fd700 ?FUN_008fd700@IndexedValueTable@@QBEHXZ size=24
int IndexedValueTable::FUN_008fd700() const {
    switch (storageType) {
    case 0:
        return count32;
    case 1:
        return count64;
    default:
        return 0;
    }
}

// FUNCTION: SpinTires.exe 0x008fd720 ?FUN_008fd720@IndexedValueTable@@QBEHH@Z size=44
int IndexedValueTable::FUN_008fd720(int index) const {
    switch (storageType) {
    case 0:
        return values32[index];
    case 1:
        return static_cast<int>(values64[index]);
    default:
        return 0;
    }
}

// FUNCTION: SpinTires.exe 0x008fd750 ?FUN_008fd750@IndexedValueTable@@QBE_JH@Z size=51
__int64 IndexedValueTable::FUN_008fd750(int index) const {
    switch (storageType) {
    case 0:
        return static_cast<__int64>(values32[index]);
    case 1:
        return values64[index];
    default:
        return 0;
    }
}
