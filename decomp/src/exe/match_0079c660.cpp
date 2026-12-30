#include "decomp_macros.h"

struct BufferSpan
{
    unsigned int byteSize_0;
    unsigned int elementCount_4;
};

DECOMP_OFFSET_ASSERT(BufferSpan, byteSize_0, 0x0);
DECOMP_OFFSET_ASSERT(BufferSpan, elementCount_4, 0x4);

struct AllocationDesc
{
    unsigned int field_0;      // exact meaning is uncertain
    unsigned int size_4;       // allocation/alignment size
    unsigned int count_8;
    unsigned int capacity_c;
    void* data_10;            // points into the owning MeshBuffer
    unsigned int field_14;    // observed value 12; exact meaning is uncertain
};

DECOMP_OFFSET_ASSERT(AllocationDesc, field_0, 0x0);
DECOMP_OFFSET_ASSERT(AllocationDesc, size_4, 0x4);
DECOMP_OFFSET_ASSERT(AllocationDesc, count_8, 0x8);
DECOMP_OFFSET_ASSERT(AllocationDesc, capacity_c, 0xc);
DECOMP_OFFSET_ASSERT(AllocationDesc, data_10, 0x10);
DECOMP_OFFSET_ASSERT(AllocationDesc, field_14, 0x14);

struct MeshBuffer
{
    unsigned char unknown_00[0x0c];
    unsigned char embedded_0c;       // only its address is observed; actual type is uncertain
    unsigned char unknown_0d[0x0f];
    unsigned int count_1c;

    void getTripledSpan(bool enabled, BufferSpan* out);
    void fillAllocationDesc(AllocationDesc* out);
    void getRawSpan(bool enabled, BufferSpan* out);
};

DECOMP_OFFSET_ASSERT(MeshBuffer, embedded_0c, 0x0c);
DECOMP_OFFSET_ASSERT(MeshBuffer, count_1c, 0x1c);

// FUNCTION: SpinTires.exe 0x0079c660 ?getTripledSpan@MeshBuffer@@QAEX_NPAUBufferSpan@@@Z size=51
void MeshBuffer::getTripledSpan(bool enabled, BufferSpan* out)
{
    if (enabled)
    {
        unsigned int elementCount = this->count_1c * 3u;
        out->elementCount_4 = elementCount;
        out->byteSize_0 = elementCount * 8u;
    }
    else
    {
        out->elementCount_4 = 0;
        out->byteSize_0 = 0;
    }
}

// FUNCTION: SpinTires.exe 0x0079d250 ?fillAllocationDesc@MeshBuffer@@QAEXPAUAllocationDesc@@@Z size=64
void MeshBuffer::fillAllocationDesc(AllocationDesc* out)
{
    out->data_10 = &this->embedded_0c;
    out->count_8 = 0;
    out->capacity_c = 0;
    out->field_0 = 0;
    out->size_4 = 0x10u;
    out->field_14 = 0x0cu;

    unsigned int count = this->count_1c;
    out->size_4 = (((count * 5u * 16u) + 0x43u) & ~0x0fu) + 0x10u;
    out->count_8 = count;
    out->capacity_c = count;
}

// FUNCTION: SpinTires.exe 0x0079d290 ?getRawSpan@MeshBuffer@@QAEX_NPAUBufferSpan@@@Z size=48
void MeshBuffer::getRawSpan(bool enabled, BufferSpan* out)
{
    if (enabled)
    {
        unsigned int count = this->count_1c;
        out->elementCount_4 = count;
        out->byteSize_0 = count * 8u;
    }
    else
    {
        out->elementCount_4 = 0;
        out->byteSize_0 = 0;
    }
}
