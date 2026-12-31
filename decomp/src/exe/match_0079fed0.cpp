#include "decomp_macros.h"

struct DescriptorData {
    int field_0x00;
    int field_0x04;
    int field_0x08;
    int field_0x0C;
    void* field_0x10; // Type uncertain; observed as pointer-sized.
    int field_0x14;
};

DECOMP_OFFSET_ASSERT(DescriptorData, field_0x00, 0x00);
DECOMP_OFFSET_ASSERT(DescriptorData, field_0x04, 0x04);
DECOMP_OFFSET_ASSERT(DescriptorData, field_0x08, 0x08);
DECOMP_OFFSET_ASSERT(DescriptorData, field_0x0C, 0x0C);
DECOMP_OFFSET_ASSERT(DescriptorData, field_0x10, 0x10);
DECOMP_OFFSET_ASSERT(DescriptorData, field_0x14, 0x14);

// Partial object view. The actual class identity and full layout are uncertain.
struct DescriptorSource {
    unsigned char padding_0x00[0x0C];
    int field_0x0C; // Type uncertain; only its address is observed.
    void fillDescriptor(DescriptorData* data);
};

DECOMP_OFFSET_ASSERT(DescriptorSource, field_0x0C, 0x0C);

// FUNCTION: SpinTires.exe 0x0079FED0 ?fillDescriptor@DescriptorSource@@QAEXPAUDescriptorData@@@Z size=47
void DescriptorSource::fillDescriptor(DescriptorData* data)
{
    data->field_0x10 = &this->field_0x0C;
    data->field_0x14 = 0x0C;
    data->field_0x00 = 0x00;
    data->field_0x04 = 0x180;
    data->field_0x08 = 0x07;
    data->field_0x0C = 0x08;
}
