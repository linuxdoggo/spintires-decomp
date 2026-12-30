#include "decomp_macros.h"

// Element type is uncertain: 32-bit moves and unsigned comparisons suggest
// unsigned int, though a pointer-sized element type is also possible.
// FUNCTION: SpinTires.exe 0x0082d6f0 ?FUN_0082d6f0@@YAXPAIH@Z size=62
void FUN_0082d6f0(unsigned int* values, int count)
{
    for (int i = 0; i < count; ++i)
    {
        unsigned int value = values[i];
        int j = i;

        while (j > 0 && value < values[j - 1])
        {
            values[j] = values[j - 1];
            --j;
        }

        values[j] = value;
    }
}
