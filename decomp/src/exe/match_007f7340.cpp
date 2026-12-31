#include "decomp_macros.h"

inline void swapByte(unsigned char& a, unsigned char& b)
{
    unsigned char tmp = a;
    a = b;
    b = tmp;
}

// In-place endian swap of four consecutive 32-bit words (16 bytes total).
// Pinned callers 0x007f7380 and 0x007f73b0 tail-call this on 16-byte trailing
// subobjects after byte-swapping preceding 32-bit fields with the same byte
// pair order.
// FUNCTION: SpinTires.exe 0x007f7340 ?byteswap4x4@@YAXPAE@Z size=50
void __cdecl byteswap4x4(unsigned char* data)
{
    // Caller must supply at least 16 writable bytes (4 x 32-bit words).
    unsigned char* p = data + 3;
    for (int n = 4; n != 0; --n) {
        swapByte(p[-3], p[0]);
        swapByte(p[-2], p[-1]);
        p += 4;
    }
}
