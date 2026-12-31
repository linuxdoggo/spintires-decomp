#include "decomp_macros.h"

// Unobserved fields use unsigned char storage because their original types are uncertain.
struct ValueSink
{
    // Observed field at offset 0x0; assumed to be a 32-bit integer.
    int value_00;

    // Unobserved field at offset 0x4; its original type is uncertain.
    unsigned char unknown_04[4];

    // Observed field at offset 0x8; assumed to be a 32-bit integer.
    int value_08;
};

// Unobserved fields use unsigned char storage because their original types are uncertain.
struct ValueSource
{
    // Unobserved bytes at offsets 0x0 through 0x7; their original types are uncertain.
    unsigned char unknown_00[8];

    // Observed field at offset 0x8; assumed to be a 32-bit integer.
    int value_08;

    // Observed field at offset 0xc; assumed to be a 32-bit integer.
    int value_0c;

    void FUN_005a06c0(ValueSink* sink);
};

DECOMP_OFFSET_ASSERT(ValueSink, value_00, 0x0);
DECOMP_OFFSET_ASSERT(ValueSink, value_08, 0x8);
DECOMP_OFFSET_ASSERT(ValueSource, value_08, 0x8);
DECOMP_OFFSET_ASSERT(ValueSource, value_0c, 0xc);

// FUNCTION: SpinTires.exe 0x005a06c0 ?FUN_005a06c0@ValueSource@@QAEXPAUValueSink@@@Z size=18
void ValueSource::FUN_005a06c0(ValueSink* sink)
{
    sink->value_00 = value_08;
    sink->value_08 = value_0c;
}
