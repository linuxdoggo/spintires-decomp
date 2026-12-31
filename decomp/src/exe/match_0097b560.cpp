#include "decomp_macros.h"

// Havok hkArray-style dynamic array header: data pointer, element count, and a
// capacity word whose bit 31 marks storage the array does not own. The
// element types of the four arrays below are not recovered yet.
struct ArrayHeader
{
    void* m_data;                   // +0x00
    int m_size;                     // +0x04
    unsigned int m_capacityAndFlags; // +0x08

    inline ArrayHeader();
};

DECOMP_OFFSET_ASSERT(ArrayHeader, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayHeader, m_size, 0x04);
DECOMP_OFFSET_ASSERT(ArrayHeader, m_capacityAndFlags, 0x08);

inline ArrayHeader::ArrayHeader()
{
    m_capacityAndFlags = 0x80000000u;
    m_data = 0;
    m_size = 0;
}

// Output record of FUN_00979560. FUN_00979b80 constructs it on the stack
// (this constructor) and passes it by pointer; names are inferred from use.
struct MeshBuildResult
{
    float m_vector[4];              // +0x00 copied from a 16-byte source vector
    ArrayHeader m_quantizedVerts;   // +0x10 u16 triples written by FUN_009760e0
    ArrayHeader m_array1C;          // +0x1C
    ArrayHeader m_array28;          // +0x28
    ArrayHeader m_array34;          // +0x34
    int m_sourceId;                   // +0x40 overwritten by FUN_00979560 (-1 if kind unknown)
    unsigned short m_index44;       // +0x44 0xFFFF sentinel
    unsigned short m_index46;       // +0x46 0xFFFF sentinel

    MeshBuildResult();
};

DECOMP_OFFSET_ASSERT(MeshBuildResult, m_vector, 0x00);
DECOMP_OFFSET_ASSERT(MeshBuildResult, m_quantizedVerts, 0x10);
DECOMP_OFFSET_ASSERT(MeshBuildResult, m_array1C, 0x1C);
DECOMP_OFFSET_ASSERT(MeshBuildResult, m_array28, 0x28);
DECOMP_OFFSET_ASSERT(MeshBuildResult, m_array34, 0x34);
DECOMP_OFFSET_ASSERT(MeshBuildResult, m_sourceId, 0x40);
DECOMP_OFFSET_ASSERT(MeshBuildResult, m_index44, 0x44);
DECOMP_OFFSET_ASSERT(MeshBuildResult, m_index46, 0x46);
DECOMP_SIZE_ASSERT(MeshBuildResult, 0x48);

// FUNCTION: SpinTires.exe 0x0097b560 ??0MeshBuildResult@@QAE@XZ size=75
MeshBuildResult::MeshBuildResult()
{
    m_vector[0] = 0.0f;
    m_vector[1] = 0.0f;
    m_vector[2] = 0.0f;
    m_vector[3] = 0.0f;
    m_index44 = 0xFFFFu;
    m_index46 = 0xFFFFu;
    m_sourceId = 0;
}
