#include "decomp_macros.h"

struct CSequenceState
{
    unsigned char unknown_0x00[0x0c];
    int currentValue_0x0c;
    int baseValue_0x10;
    int candidateValue_0x14;

    int commitCandidateValue();
    void checkNotConsecutive(bool* out);
};
DECOMP_OFFSET_ASSERT(CSequenceState, currentValue_0x0c, 0x0c);
DECOMP_OFFSET_ASSERT(CSequenceState, baseValue_0x10, 0x10);
DECOMP_OFFSET_ASSERT(CSequenceState, candidateValue_0x14, 0x14);

// FUNCTION: SpinTires.exe 0x008cb5e0 ?commitCandidateValue@CSequenceState@@QAEHXZ size=19
int CSequenceState::commitCandidateValue()
{
    int value = candidateValue_0x14;
    if (value >= 0) {
        currentValue_0x0c = value;
        return 0;
    }
    return 1;
}
