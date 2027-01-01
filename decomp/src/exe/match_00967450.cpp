#include "decomp_macros.h"

// Partial layout only. The meanings and exact types of the observed
// 32-bit fields are uncertain; they are named by their observed offsets.
struct RangeState
{
    unsigned char unknown_00[0x24];
    unsigned int field_24;
    unsigned char unknown_28[0x0C];
    unsigned int field_34;
    unsigned int field_38;

    static void __stdcall update_thresholds(RangeState* context,
                                            const RangeState* previous,
                                            RangeState* current);
};

DECOMP_OFFSET_ASSERT(RangeState, field_24, 0x24);
DECOMP_OFFSET_ASSERT(RangeState, field_34, 0x34);
DECOMP_OFFSET_ASSERT(RangeState, field_38, 0x38);

// FUNCTION: SpinTires.exe 0x00967450 ?update_thresholds@RangeState@@SGXPAU1@PBU1@0@Z size=103
void __stdcall RangeState::update_thresholds(RangeState* context,
                                             const RangeState* previous,
                                             RangeState* current)
{
    current->field_34 = previous->field_34;

    const unsigned int replacement = context->field_24;
    const unsigned int current_limit = current->field_38;
    const unsigned int span = current_limit - previous->field_34 + replacement;

    if (span < 0x20u)
        return;

    if (current_limit <= 2u && span < 0x100u)
        return;

    if (current_limit < 0x20u && previous->field_38 >= 0x20u)
    {
        current->field_34 = replacement;
        return;
    }

    if (current_limit < 0x100u && previous->field_38 >= 0x100u)
    {
        current->field_34 = replacement;
        return;
    }

    if (current_limit < 0x10000u && previous->field_38 >= 0x10000u)
        current->field_34 = replacement;
}
