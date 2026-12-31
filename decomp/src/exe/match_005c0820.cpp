#include "decomp_macros.h"

// Partial reconstruction of hkBufferedStreamReader.
// The implicit vtable pointer occupies offset 0x000; intervening storage is unknown.
struct hkBufferedStreamReader {
    unsigned char pad_004[0x0c];
    int field_10; // 32-bit field written by slot 7; exact type/semantics uncertain.
    unsigned char pad_014[0x08];
    int field_1c; // Signed 32-bit field read by slot 7; exact type/semantics uncertain.

    virtual int FUN_005c0820();
};

DECOMP_OFFSET_ASSERT(hkBufferedStreamReader, field_10, 0x10);
DECOMP_OFFSET_ASSERT(hkBufferedStreamReader, field_1c, 0x1c);

// FUNCTION: SpinTires.exe 0x005c0820 ?FUN_005c0820@hkBufferedStreamReader@@UAEHXZ size=19
int hkBufferedStreamReader::FUN_005c0820()
{
    int value = field_1c;
    if (value >= 0) {
        field_10 = value;
        return 0;
    }
    return 1;
}
