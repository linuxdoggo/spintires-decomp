#include "decomp_macros.h"

// Partial x86 MSVC9 layouts. int and pointers are 4 bytes.
// Unobserved members are represented by reserved fields used only for offset placement.

struct Entry44e920 {
    int key;
    int reserved[3];
};
DECOMP_OFFSET_ASSERT(Entry44e920, key, 0x00);

struct Table44e920 {
    int reserved[31];
    Entry44e920* entries;
    int count;
    // The second parameter is not used by the observed instructions; its type is unknown.
    bool containsEntry(int key, int unusedArgument) const;
};
DECOMP_OFFSET_ASSERT(Table44e920, entries, 0x7c);
DECOMP_OFFSET_ASSERT(Table44e920, count, 0x80);

// FUNCTION: SpinTires.exe 0x0044e920 ?containsEntry@Table44e920@@QBE_NHH@Z size=44
bool Table44e920::containsEntry(int key, int unusedArgument) const
{
    (void)unusedArgument;

    for (int i = 0; i < count; ++i) {
        if (entries[i].key == key) {
            return true;
        }
    }
    return false;
}
