#include "decomp_macros.h"

// FUNCTION: SpinTires.exe 0x00576040 ?FUN_00576040@@YIIIPBI@Z size=67
unsigned int __fastcall FUN_00576040(unsigned int count, const unsigned int* codePoints)
{
    const unsigned int* end = codePoints + count;
    unsigned int length = 0;
    while (codePoints < end)
    {
        const unsigned int codePoint = *codePoints;
        if (codePoint < 0x10000u)
        {
            if (codePoint < 0x80u)
                ++length;
            else if (codePoint < 0x800u)
                length += 2;
            else
                length += 3;
        }
        else
        {
            length += 4;
        }
        ++codePoints;
    }
    return length;
}
