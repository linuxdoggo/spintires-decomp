#include "decomp_macros.h"

// Havok-style array header: data pointer, element count, capacity with flag bits.
// Retail 0x8a2f90 (the destructor body) frees the buffer as capacity * 32 bytes.
template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// One 16-byte vector (four 32-bit lanes).
struct ConvexListVector {
    float v[4];
};

// 32-byte list element, assigned as two 16-byte vectors.
// Its exact semantics (planes / bounds / vertices) are not established.
struct ConvexListEntry {
    ConvexListVector first;
    ConvexListVector second;

    ConvexListEntry& operator=(const ConvexListEntry& other)
    {
        first = other.first;
        second = other.second;
        return *this;
    }
};

DECOMP_SIZE_ASSERT(ConvexListVector, 0x10);
DECOMP_OFFSET_ASSERT(ConvexListVector, v, 0x00);
DECOMP_SIZE_ASSERT(ConvexListEntry, 0x20);
DECOMP_OFFSET_ASSERT(ConvexListEntry, first, 0x00);
DECOMP_OFFSET_ASSERT(ConvexListEntry, second, 0x10);
DECOMP_SIZE_ASSERT(hkArray<ConvexListEntry>, 0x0c);
DECOMP_OFFSET_ASSERT(hkArray<ConvexListEntry>, m_data, 0x00);
DECOMP_OFFSET_ASSERT(hkArray<ConvexListEntry>, m_size, 0x04);
DECOMP_OFFSET_ASSERT(hkArray<ConvexListEntry>, m_capacityAndFlags, 0x08);

// Concrete hkcdGeometryChunkifier::Source (RTTI base) used while building a convex
// list. Vtable 0x00c12224: slot 0 = scalar deleting destructor (0x008a3320),
// slot 1 = get_count (0x008a32c0, returns entries.m_size), slot 2 = get_entry.
// The retail destructor body (0x008a2f90) shows the object is 0xac bytes.
// Retail places this class in an anonymous namespace; declared at file scope
// here so MSVC9 symbol mangling stays path-independent across build directories.
struct ConvexListBuilderImpl {
    unsigned char unknown_004[0x88];
    hkArray<ConvexListEntry> entries;
    unsigned char unknown_098[0x14];

    virtual ~ConvexListBuilderImpl();
    virtual int get_count() const;
    virtual void get_entry(int index, ConvexListEntry* out) const;
};

DECOMP_OFFSET_ASSERT(ConvexListBuilderImpl, entries, 0x8c);
DECOMP_SIZE_ASSERT(ConvexListBuilderImpl, 0xac);

// FUNCTION: SpinTires.exe 0x008a32d0 ?get_entry@ConvexListBuilderImpl@@UBEXHPAUConvexListEntry@@@Z size=71
void ConvexListBuilderImpl::get_entry(int index, ConvexListEntry* out) const
{
    // The caller supplies an index in [0, get_count()); retail does not range-check it.
    *out = entries.m_data[index];
}
