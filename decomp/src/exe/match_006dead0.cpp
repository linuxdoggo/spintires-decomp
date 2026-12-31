#include "decomp_macros.h"

struct hkpStorageSampledHeightFieldShape
{
    unsigned char pad_0x00[0x28];
    int heightStride; // 0x28: row stride used to flatten sampled heights (type uncertain; observed 32-bit load)
    unsigned char pad_0x2c[0x80 - 0x2c];
    float* sampledHeights; // 0x80: pointer to flattened height samples (constness uncertain)

    float FUN_006dead0(int x, int z);
};

DECOMP_OFFSET_ASSERT(hkpStorageSampledHeightFieldShape, heightStride, 0x28);
DECOMP_OFFSET_ASSERT(hkpStorageSampledHeightFieldShape, sampledHeights, 0x80);

// FUNCTION: SpinTires.exe 0x006dead0 ?FUN_006dead0@hkpStorageSampledHeightFieldShape@@QAEMHH@Z size=24
float hkpStorageSampledHeightFieldShape::FUN_006dead0(int x, int z)
{
    return sampledHeights[x + z * heightStride];
}
