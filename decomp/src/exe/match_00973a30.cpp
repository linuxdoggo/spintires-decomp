#include "decomp_macros.h"

struct SampleRecord
{
    unsigned char pad0[0x10];
    float sample0;
    unsigned char pad1[0x5c];
    float sample1;
    unsigned char pad2[0x5c];
    float sample2;
    unsigned char pad3[0x5c];
    float sample3;
};

DECOMP_OFFSET_ASSERT(SampleRecord, sample0, 0x10);
DECOMP_OFFSET_ASSERT(SampleRecord, sample1, 0x70);
DECOMP_OFFSET_ASSERT(SampleRecord, sample2, 0xd0);
DECOMP_OFFSET_ASSERT(SampleRecord, sample3, 0x130);

struct SampleOwner
{
    unsigned char pad0[0x10];
    SampleRecord* record;
    void getSamples(float* values) const;
};

DECOMP_OFFSET_ASSERT(SampleOwner, record, 0x10);

// FUNCTION: SpinTires.exe 0x00973a30 ?getSamples@SampleOwner@@QBEXPAM@Z size=39
void SampleOwner::getSamples(float* values) const
{
    values[0] = record->sample0;
    values[1] = record->sample1;
    values[2] = record->sample2;
    values[3] = record->sample3;
}
