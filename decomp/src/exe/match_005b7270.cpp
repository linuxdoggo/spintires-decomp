#include "decomp_macros.h"

// Partial reconstruction based on observed 32-bit field accesses.
// Signedness of the integer fields and the exact meaning of the track state
// are uncertain from the disassembly alone.

struct MemoryTrackBlock {
    unsigned int m_blockSize;       // 0x00, observed via [ecx]
    unsigned int m_baseOffset;      // 0x04, observed via [ecx+0x04]
    unsigned int m_unknown_0x08;    // 0x08, not accessed by this function
    unsigned int m_blockCount;      // 0x0c, observed via [ecx+0x0c]
    unsigned int m_unknown_0x10;    // 0x10, not accessed by this function
    unsigned int m_currentBlock;    // 0x14, observed via [ecx+0x14]
};

struct hkMemoryTrackStreamWriter {
    unsigned char m_unknown_0x00[0x08];
    MemoryTrackBlock* m_track;      // 0x08, observed via [this+0x08]

    unsigned int getTrackedEnd() const;
};

DECOMP_OFFSET_ASSERT(MemoryTrackBlock, m_blockSize, 0x00);
DECOMP_OFFSET_ASSERT(MemoryTrackBlock, m_baseOffset, 0x04);
DECOMP_OFFSET_ASSERT(MemoryTrackBlock, m_blockCount, 0x0c);
DECOMP_OFFSET_ASSERT(MemoryTrackBlock, m_currentBlock, 0x14);
DECOMP_OFFSET_ASSERT(hkMemoryTrackStreamWriter, m_track, 0x08);

// FUNCTION: SpinTires.exe 0x005b7270 ?getTrackedEnd@hkMemoryTrackStreamWriter@@QBEIXZ size=20
unsigned int hkMemoryTrackStreamWriter::getTrackedEnd() const
{
    const MemoryTrackBlock* track = m_track;
    return (track->m_currentBlock + track->m_blockCount - 1U)
           * track->m_blockSize
           + track->m_baseOffset;
}
