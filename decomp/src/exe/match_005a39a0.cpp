#include "decomp_macros.h"

extern "C" void* __cdecl memcpy(void* dst, const void* src, size_t count);

struct ByteRangeComparer
{
    static int compareBytes(const unsigned char* left,
                            const unsigned char* right,
                            unsigned int count);
};

// FUNCTION: SpinTires.exe 0x005a39a0 ?compareBytes@ByteRangeComparer@@SAHPBE0I@Z size=116
int ByteRangeComparer::compareBytes(const unsigned char* left,
                                   const unsigned char* right,
                                   unsigned int count)
{
    while (count >= 4) {
        unsigned int leftWord;
        unsigned int rightWord;
        // Copy the word without imposing alignment or aliasing requirements.
        memcpy(&leftWord, left, sizeof(leftWord));
        memcpy(&rightWord, right, sizeof(rightWord));
        if (leftWord != rightWord)
            goto compareTail;

        count -= 4;
        right += 4;
        left += 4;
    }

    if (count != 0) {
compareTail:
        // If a word differed, at least four bytes remain. Otherwise this
        // is the final short tail. Check each byte in address order.
        int difference = left[0] - right[0];
        if (difference == 0) {
            if (count <= 1)
                goto equal;
            difference = left[1] - right[1];
            if (difference == 0) {
                if (count <= 2)
                    goto equal;
                difference = left[2] - right[2];
                if (difference == 0) {
                    if (count <= 3)
                        goto equal;
                    difference = left[3] - right[3];
                }
            }
        }
        // The signed shift is arithmetic on MSVC x86.
        return (difference >> 31) | 1;
    }
equal:
    return 0;
}
