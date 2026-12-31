#include "decomp_macros.h"

// Node layout is partially inferred from list traversal.
// Fields at offsets 0x0 and 0x8 are not accessed by this function.
struct SpinTiresListNode {
    unsigned char unknown_000[0x4];
    SpinTiresListNode* next; // 0x4
    unsigned char unknown_008[0x4];
    int value; // 0xC
};

// Partial owner layout; the embedded sentinel node starts at offset 0xBC,
// so sentinel.next is observed at owner offset 0xC0.
struct SpinTiresList {
    unsigned char unknown_000[0xBC];
    SpinTiresListNode sentinel; // 0xBC

    int sum_list_values();
};

DECOMP_OFFSET_ASSERT(SpinTiresListNode, next, 0x4);
DECOMP_OFFSET_ASSERT(SpinTiresListNode, value, 0xC);
DECOMP_OFFSET_ASSERT(SpinTiresList, sentinel, 0xBC);

// FUNCTION: SpinTires.exe 0x005ab660 ?sum_list_values@SpinTiresList@@QAEHXZ size=29
int SpinTiresList::sum_list_values() {
    int total = 0;
    SpinTiresListNode* node = this->sentinel.next;
    SpinTiresListNode* const end = &this->sentinel;

    while (node != end) {
        total += node->value;
        node = node->next;
    }

    return total;
}
