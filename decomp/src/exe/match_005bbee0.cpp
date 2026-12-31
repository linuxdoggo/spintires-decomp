#include "decomp_macros.h"

// SpinTires.exe allocator interface, kept distinct from the partial Game.dll
// declarations. Slot 8 takes a caller-initialized six-word record (0x005a83b9).
class SolverMemoryAllocatorInterface {
public:
    struct MemoryStatistics {
        int m_allocated;
        int m_inUse;
        int m_peakInUse;
        int m_available;
        int m_totalAvailable;
        int m_largestBlock;
    };

    virtual ~SolverMemoryAllocatorInterface();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* block, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* block, int numBytes);
    virtual void* bufRealloc(void* oldBlock, int oldNumBytes, int& reqNumBytes);
    virtual void blockAllocBatch(void** blocks, int numBlocks, int blockSize);
    virtual void blockFreeBatch(void** blocks, int numBlocks, int blockSize);
    virtual void getMemoryStatistics(MemoryStatistics& stats) = 0;
    virtual int getAllocatedSize(const void* block, int numBytes) = 0;
    virtual void resetPeakMemoryStatistics();
};

DECOMP_SIZE_ASSERT(SolverMemoryAllocatorInterface, 0x4);
DECOMP_SIZE_ASSERT(SolverMemoryAllocatorInterface::MemoryStatistics, 0x18);
DECOMP_OFFSET_ASSERT(SolverMemoryAllocatorInterface::MemoryStatistics, m_allocated, 0x0);
DECOMP_OFFSET_ASSERT(SolverMemoryAllocatorInterface::MemoryStatistics, m_inUse, 0x4);
DECOMP_OFFSET_ASSERT(SolverMemoryAllocatorInterface::MemoryStatistics, m_peakInUse, 0x8);
DECOMP_OFFSET_ASSERT(SolverMemoryAllocatorInterface::MemoryStatistics, m_available, 0xC);
DECOMP_OFFSET_ASSERT(SolverMemoryAllocatorInterface::MemoryStatistics, m_totalAvailable, 0x10);
DECOMP_OFFSET_ASSERT(SolverMemoryAllocatorInterface::MemoryStatistics, m_largestBlock, 0x14);

// Primary SolverMemoryAllocatorInterface base at +0; buffer fields initialized at 0x005bc2f3.
class hkSolverAllocator : public SolverMemoryAllocatorInterface {
public:
    virtual ~hkSolverAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* block, int numBytes);
    virtual void getMemoryStatistics(MemoryStatistics& stats);
    virtual int getAllocatedSize(const void* block, int numBytes);
    virtual void resetPeakMemoryStatistics();

    u8* m_bufferStart;
    u8* m_bufferEnd;
    u8* m_current;
    int m_numAllocations;
    u32 m_peakBytesInUse;

    // Free-block array and critical section are not reconstructed here.
    u8 m_unreconstructed18[0x224];
};

DECOMP_SIZE_ASSERT(hkSolverAllocator, 0x23C);
DECOMP_OFFSET_ASSERT(hkSolverAllocator, m_bufferStart, 0x4);
DECOMP_OFFSET_ASSERT(hkSolverAllocator, m_bufferEnd, 0x8);
DECOMP_OFFSET_ASSERT(hkSolverAllocator, m_current, 0xC);
DECOMP_OFFSET_ASSERT(hkSolverAllocator, m_numAllocations, 0x10);
DECOMP_OFFSET_ASSERT(hkSolverAllocator, m_peakBytesInUse, 0x14);
DECOMP_OFFSET_ASSERT(hkSolverAllocator, m_unreconstructed18, 0x18);

// FUNCTION: SpinTires.exe 0x005bbee0 ?getMemoryStatistics@hkSolverAllocator@@UAEXAAUMemoryStatistics@SolverMemoryAllocatorInterface@@@Z size=39
void hkSolverAllocator::getMemoryStatistics(MemoryStatistics& stats)
{
    stats.m_allocated = m_bufferEnd - m_bufferStart;
    stats.m_available = m_bufferEnd - m_current;
    stats.m_inUse = m_current - m_bufferStart;
    stats.m_peakInUse = m_peakBytesInUse;
}
