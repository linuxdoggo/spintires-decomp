#include "decomp_macros.h"

// Partial struct reconstructed from the observed member accesses.
// The original struct name and the semantic meaning of the three floats are unknown.
struct FloatTriple
{
    float value0;
    float value1;
    float value2;

    int indexOfLargest() const;
};

DECOMP_OFFSET_ASSERT(FloatTriple, value0, 0x0);
DECOMP_OFFSET_ASSERT(FloatTriple, value1, 0x4);
DECOMP_OFFSET_ASSERT(FloatTriple, value2, 0x8);

// FUNCTION: SpinTires.exe 0x008a9760 ?indexOfLargest@FloatTriple@@QBEHXZ size=71
int FloatTriple::indexOfLargest() const
{
    float largest = this->value0;
    int index = 0;

    const float second = this->value1;
    if (second >= largest)
    {
        largest = second;
        index = 1;
    }

    if (this->value2 >= largest)
    {
        return 2;
    }

    return index;
}
