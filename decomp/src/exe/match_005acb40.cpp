#include "decomp_macros.h"

struct Crc32Table
{
    static unsigned int computeEntry(unsigned int value);
};

// FUNCTION: SpinTires.exe 0x005acb40 ?computeEntry@Crc32Table@@SAII@Z size=124
// Type assumption: value is a 32-bit unsigned integer; no struct fields are accessed.
unsigned int Crc32Table::computeEntry(unsigned int value)
{
    for (int bit = 0; bit < 8; ++bit)
    {
        if ((value & 1u) != 0u)
        {
            value = (value >> 1) ^ 0xEDB88320u;
        }
        else
        {
            value >>= 1;
        }
    }

    return value;
}
