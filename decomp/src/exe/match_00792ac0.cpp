#include "decomp_macros.h"

// Partial layouts: only the mode and list fields read by this selector are known.
struct SelectionContext {
    unsigned char unknown0[0x0e];
    unsigned char mode;
};
DECOMP_OFFSET_ASSERT(SelectionContext, unknown0, 0x00);
DECOMP_OFFSET_ASSERT(SelectionContext, mode, 0x0e);

struct RangeList {
    unsigned int unknown0;
    const unsigned int* values;
    int count;
};
DECOMP_OFFSET_ASSERT(RangeList, unknown0, 0x00);
DECOMP_OFFSET_ASSERT(RangeList, values, 0x04);
DECOMP_OFFSET_ASSERT(RangeList, count, 0x08);

struct SelectableSet {
    unsigned char unknown0[0x5c];
    RangeList defaultList;
    unsigned char unknown1[0x08];
    RangeList wideList;
};
DECOMP_OFFSET_ASSERT(SelectableSet, unknown0, 0x00);
DECOMP_OFFSET_ASSERT(SelectableSet, defaultList, 0x5c);
DECOMP_OFFSET_ASSERT(SelectableSet, unknown1, 0x68);
DECOMP_OFFSET_ASSERT(SelectableSet, wideList, 0x70);

// The helper has no this pointer; the original owning scope is unknown.
struct RangeSelector {
    static SelectableSet* FUN_00792ac0(SelectionContext* context,
                                       SelectableSet* first,
                                       SelectableSet* second);
};

// FUNCTION: SpinTires.exe 0x00792ac0 ?FUN_00792ac0@RangeSelector@@SAPAUSelectableSet@@PAUSelectionContext@@PAU2@1@Z size=120
SelectableSet* RangeSelector::FUN_00792ac0(SelectionContext* context,
                                           SelectableSet* first,
                                           SelectableSet* second)
{
    enum { AlternateListMode = 2, RangeSpan = 0x200 };
    const RangeList* firstList;
    const RangeList* secondList;
    if (context->mode == AlternateListMode) {
        firstList = &first->wideList;
        secondList = &second->wideList;
    } else {
        firstList = &first->defaultList;
        secondList = &second->defaultList;
    }

    const unsigned char firstIsChosen = firstList->count <= secondList->count;
    const RangeList* chosenList = firstIsChosen ? firstList : secondList;

    const int count = chosenList->count;
    unsigned char found = 0;
    // The retail search compares 32-bit addresses, not data at those addresses.
    const unsigned int key = reinterpret_cast<unsigned int>(context);
    int i = 0;
    // A nonempty list references count readable range starts.
    if (count > 0) {
        const unsigned int* start = chosenList->values;
        do {
            const unsigned int rangeStart = *start;
            if (rangeStart <= key && key < rangeStart + RangeSpan) {
                found = 1;
                break;
            }
            ++i;
            ++start;
        } while (i < count);
    }

    // Search the shorter list (first on a tie); a hit keeps it and a miss selects the other one.
    const bool chooseSecond = static_cast<bool>((found != 0) ^ (firstIsChosen != 0));
    if (chooseSecond)
        return second;
    return first;
}
