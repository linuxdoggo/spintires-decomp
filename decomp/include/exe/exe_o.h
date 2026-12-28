#pragma once

#include "decomp_macros.h"
#include <math.h>

// ---------------------------------------------------------------------------
// SpinTires.exe 0x005c0000..0x005dffff leaf helpers (unit exe/exe_o).
//
// This range is a dense run of tiny compiler-generated accessors,
// initializers and copy loops. The original class that owned each one is not
// recoverable from the stripped binary, so every distinct body shape is
// modelled once as a template family and each site is a separate
// instantiation. The // FUNCTION: annotations in exe_o.cpp tie every
// instantiation to its VA and size; identical shapes are interchangeable by
// construction.
// ---------------------------------------------------------------------------

namespace exe_o {

// ---------------------------------------------------------------------------
// {first, last, end} triple initialized to {0, 0, 0x80000000}.
// ---------------------------------------------------------------------------
template <int Tag> struct Range {
    u32 m_first;   // +0x00
    u32 m_last;    // +0x04
    u32 m_end;     // +0x08
    Range() : m_first(0), m_last(0), m_end(0x80000000u) {}
};

// Same layout with an all-ones sentinel word.
template <int Tag> struct RangeSentinel {
    u32 m_first;   // +0x00
    u32 m_last;    // +0x04
    u32 m_end;     // +0x08
    RangeSentinel() : m_first(0), m_last(0), m_end(0xffffffffu) {}
};

// ---------------------------------------------------------------------------
// Bitfield accessor: a 32-bit flags word at +0x08 masked down to 30 bits.
// ---------------------------------------------------------------------------
template <int Tag> struct MaskedFlags {
    u32 m_pad0;    // +0x00
    u32 m_pad4;    // +0x04
    u32 m_flags;   // +0x08
    u32 Get() const { return m_flags & 0x3fffffffu; }
};
DECOMP_OFFSET_ASSERT(MaskedFlags<0>, m_flags, 0x08);
DECOMP_SIZE_ASSERT(MaskedFlags<0>, 0x0C);

// Same accessor on a word at +0x04 with only the sign bit cleared.
template <int Tag> struct MaskedFlagsAt4 {
    u32 m_pad0;    // +0x00
    u32 m_flags;   // +0x04
    u32 Get() const { return m_flags & 0x7fffffffu; }
};
DECOMP_OFFSET_ASSERT(MaskedFlagsAt4<0>, m_flags, 0x04);

// Same accessor on a flags word at +0x0C, keeping bits 0-23 and 30-31.
template <int Tag> struct MaskedFlagsAtC {
    u32 m_pad0;    // +0x00
    u32 m_pad4;    // +0x04
    u32 m_pad8;    // +0x08
    u32 m_flags;   // +0x0C
    u32 Get() const { return m_flags & 0xc0ffffffu; }
};
DECOMP_OFFSET_ASSERT(MaskedFlagsAtC<0>, m_flags, 0x0C);
DECOMP_SIZE_ASSERT(MaskedFlagsAtC<0>, 0x10);

// ---------------------------------------------------------------------------
// Sum of two ints (free __cdecl helper).
// ---------------------------------------------------------------------------
template <int Tag> int Add(int a, int b) {
    return a + b;
}

// ---------------------------------------------------------------------------
// Zero the word at +0x04.
// ---------------------------------------------------------------------------
template <int Tag> struct ZeroAt4 {
    u32 m_pad0;    // +0x00
    u32 m_value;   // +0x04
    void Reset() { m_value = 0; }
};
DECOMP_OFFSET_ASSERT(ZeroAt4<0>, m_value, 0x04);

// ---------------------------------------------------------------------------
// Element pointer into a byte array: base at +0x00, index scaled by Stride
// (the element size class of the container).
// ---------------------------------------------------------------------------
template <int Tag, int Stride> struct ElemPtr {
    u8* m_base;    // +0x00
    u8* Get(int index) const { return m_base + index * Stride; }
};
typedef ElemPtr<0, 4> ElemPtrStride4;
DECOMP_OFFSET_ASSERT(ElemPtrStride4, m_base, 0x00);

// ---------------------------------------------------------------------------
// Object whose first word is cleared by the constructor.
// ---------------------------------------------------------------------------
template <int Tag> struct ZeroHolder {
    u32 m_value;   // +0x00
    ZeroHolder() : m_value(0) {}
};
DECOMP_OFFSET_ASSERT(ZeroHolder<0>, m_value, 0x00);

// ---------------------------------------------------------------------------
// Two-word object copied out through a pointer argument.
// ---------------------------------------------------------------------------
template <int Tag> struct PairOut {
    s32 m_a;   // +0x00
    s32 m_b;   // +0x04
};
DECOMP_OFFSET_ASSERT(PairOut<0>, m_b, 0x04);

template <int Tag> struct PairCopy {
    s32 m_a;   // +0x00
    s32 m_b;   // +0x04
    PairOut<Tag> GetPair() const {
        PairOut<Tag> p;
        p.m_a = m_a;
        p.m_b = m_b;
        return p;
    }
};
DECOMP_OFFSET_ASSERT(PairCopy<0>, m_b, 0x04);

// Two-word object set through two scalar arguments (returns this).
template <int Tag> struct TwoWordSet {
    u32 m_a;   // +0x00
    u32 m_b;   // +0x04
    TwoWordSet* Set(u32 a, u32 b) {
        m_a = a;
        m_b = b;
        return this;
    }
};
DECOMP_OFFSET_ASSERT(TwoWordSet<0>, m_b, 0x04);

// ---------------------------------------------------------------------------
// Intrusive singly-linked list (node link first, head pointer at +0x00).
// ---------------------------------------------------------------------------
struct LinkNode {
    LinkNode* m_next;   // +0x00
};

template <int Tag> struct LinkHead {
    LinkNode* m_head;   // +0x00
    LinkHead* Pop() {
        if (m_head != 0) {
            m_head = m_head->m_next;
        }
        return this;
    }
};
DECOMP_OFFSET_ASSERT(LinkHead<0>, m_head, 0x00);

// ---------------------------------------------------------------------------
// Word at +0x00 combined with an argument.
// ---------------------------------------------------------------------------
template <int Tag> struct MaskArg {
    u32 m_value;   // +0x00
    u32 Mask(u32 mask) const { return m_value & mask; }
};
DECOMP_OFFSET_ASSERT(MaskArg<0>, m_value, 0x00);

// ---------------------------------------------------------------------------
// Accessors over a pointer / word at +0x04.
// ---------------------------------------------------------------------------
template <int Tag> struct PtrAt4 {
    u32 m_pad0;    // +0x00
    s32* m_ptr;    // +0x04
    s32 Get() const { return *m_ptr; }
};
DECOMP_OFFSET_ASSERT(PtrAt4<0>, m_ptr, 0x04);

template <int Tag> struct SetAt4 {
    u32 m_pad0;    // +0x00
    s32 m_value;   // +0x04
    void Set(s32 v) { m_value = v; }
};
DECOMP_OFFSET_ASSERT(SetAt4<0>, m_value, 0x04);

template <int Tag> struct SubAt4 {
    u32 m_pad0;    // +0x00
    s32 m_count;   // +0x04
    void Sub(s32 n) { m_count -= n; }
};
DECOMP_OFFSET_ASSERT(SubAt4<0>, m_count, 0x04);

// ---------------------------------------------------------------------------
// Miscellaneous scalar helpers.
// ---------------------------------------------------------------------------
template <int Tag> long long MulTwo(int a, int b) {
    return (long long)a * b;
}

// Only the second argument is used: it is biased by 0x10.
template <int Tag> int BiasSecond(int unused, int value) {
    return value + 0x10;
}

template <int Tag> struct HasValue {
    u32 m_value;   // +0x00
    int Test() const { return m_value != 0; }
};

template <int Tag> struct PtrPlusD0 {
    u32 m_pad0;    // +0x00
    u32 m_pad4;    // +0x04
    u8* m_ptr;     // +0x08
    u8* GetExtra() const { return m_ptr + 0xd0; }
};

// ---------------------------------------------------------------------------
// Short-word containers.
// ---------------------------------------------------------------------------
template <int Tag> struct ShortSet {
    s16 m_value;   // +0x00
    ShortSet* Set(s16 v) {
        m_value = v;
        return this;
    }
};
DECOMP_OFFSET_ASSERT(ShortSet<0>, m_value, 0x00);

template <int Tag> struct ShortEq {
    s16 m_value;   // +0x00
    bool* IsEqual(bool* out, s16 v) const {
        *out = m_value == v;
        return out;
    }
};
DECOMP_OFFSET_ASSERT(ShortEq<0>, m_value, 0x00);

template <int Tag> struct ShortNe {
    s16 m_value;   // +0x00
    bool* IsNotEqual(bool* out, s16 v) const {
        *out = m_value != v;
        return out;
    }
};
DECOMP_OFFSET_ASSERT(ShortNe<0>, m_value, 0x00);

// ---------------------------------------------------------------------------
// Vector-like container with the element array at +0x00 and the element
// count at +0x04.
// ---------------------------------------------------------------------------
template <int Tag> struct DynArray {
    s32* m_data;    // +0x00
    s32 m_count;    // +0x04
    void PushBack(const s32& value) {
        s32* slot = &m_data[m_count];
        *slot = value;
        m_count++;
    }
    void EraseAt(s32 index) {
        m_count--;
        if (m_count != index) {
            m_data[index] = m_data[m_count];
        }
    }
};
DECOMP_OFFSET_ASSERT(DynArray<0>, m_count, 0x04);

// Split a value into its low bits and its two-bit tag.
template <int Tag> void SplitBits(u32 value, u32* outLo, u32* outHi) {
    *outHi = value & 3;
    *outLo = value & ~3u;
}

// ---------------------------------------------------------------------------
// Fill loops: write *value into count consecutive elements.
// ---------------------------------------------------------------------------
template <int Tag> void FillWords(s32* dst, int count, const s32* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

template <int Tag> void FillBytes(u8* dst, int count, const u8* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

template <int Tag> void FillShorts(s16* dst, int count, const s16* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

// ---------------------------------------------------------------------------
// Linear search over a DynArray-like container.
// ---------------------------------------------------------------------------
template <int Tag> struct IntArray {
    s32* m_data;    // +0x00
    s32 m_count;    // +0x04
    s32 IndexOf(const s32* value, s32 start, s32 end) const {
        if (end < 0) {
            end = m_count;
        }
        for (s32 i = start; i < end; ++i) {
            if (m_data[i] == *value) {
                return i;
            }
        }
        return -1;
    }
};
DECOMP_OFFSET_ASSERT(IntArray<0>, m_count, 0x04);

// ---------------------------------------------------------------------------
// Three-word object set from three scalars, the third with the sentinel bit
// forced on.
// ---------------------------------------------------------------------------
template <int Tag> struct TripleOr {
    u32 m_a;   // +0x00
    u32 m_b;   // +0x04
    u32 m_c;   // +0x08
    TripleOr* Set(u32 a, u32 b, u32 c) {
        m_a = a;
        m_b = b;
        m_c = c | 0x80000000u;
        return this;
    }
};
DECOMP_OFFSET_ASSERT(TripleOr<0>, m_c, 0x08);

// ---------------------------------------------------------------------------
// Objects that install one table address in their first word. Each site has
// its own table, so each is its own class; the table is a .data array named
// after the address it lives at.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Self-pointer accessors: return this when the first word is non-zero, else
// null (branchless select).
// ---------------------------------------------------------------------------
template <int Tag> struct SelfOrNull {
    u32 m_value;   // +0x00
    SelfOrNull* Get() { return m_value ? this : 0; }
};
DECOMP_OFFSET_ASSERT(SelfOrNull<0>, m_value, 0x00);

// Dereference the single argument (__stdcall).
template <int Tag> s32 __stdcall DerefArg(s32* p) {
    return *p;
}

// Store a pointer in the first word and return this.
template <int Tag> struct PtrAssign {
    void* m_ptr;   // +0x00
    void* Assign(void* p) {
        m_ptr = p;
        return this;
    }
};
DECOMP_OFFSET_ASSERT(PtrAssign<0>, m_ptr, 0x00);

// Second word of an object reached through a pointer argument (__cdecl).
template <int Tag> s32 GetSecond(s32* p) {
    return p[1];
}

// Bias a pointer argument by 0x10 bytes (__stdcall).
template <int Tag> u8* __stdcall OffsetArg(u8* p) {
    return p + 0x10;
}

// Reset a word at +0x18 to -1 and return this.
template <int Tag> struct ResetIndex {
    u32 m_pad[6];   // +0x00..+0x17
    s32 m_index;    // +0x18
    ResetIndex* Reset() {
        m_index = -1;
        return this;
    }
};
DECOMP_OFFSET_ASSERT(ResetIndex<0>, m_index, 0x18);

// End of a vector-like container: base + bias + count * stride.
template <int Tag> struct EndPtr4 {
    u8* m_base;    // +0x00
    s32 m_count;   // +0x04
    u8* End() const { return m_base + 8 + m_count * 4; }
};
DECOMP_OFFSET_ASSERT(EndPtr4<0>, m_count, 0x04);

template <int Tag> struct EndPtr8 {
    u8* m_base;    // +0x00
    s32 m_count;   // +0x04
    u8* End() const { return m_base - 8 + m_count * 8; }
};
DECOMP_OFFSET_ASSERT(EndPtr8<0>, m_count, 0x04);

// Read a word out of a fixed offset into a caller-provided slot.
template <int Tag> struct FieldOut {
    u32 m_pad0[3];   // +0x00..+0x0B
    s32 m_fieldC;    // +0x0C
    u32 m_pad10[3];  // +0x10..+0x1B
    s32 m_field1C;   // +0x1C
    s32* GetC(s32* out) const { *out = m_fieldC; return out; }
    s32* Get1C(s32* out) const { *out = m_field1C; return out; }
};
DECOMP_OFFSET_ASSERT(FieldOut<0>, m_fieldC, 0x0C);
DECOMP_OFFSET_ASSERT(FieldOut<0>, m_field1C, 0x1C);

// Store -1 in two words and return this.
template <int Tag> struct SetPairFF {
    u32 m_pad00[0x0E];   // +0x00..+0x37
    s32 m_a;             // +0x38
    u32 m_pad3C[2];      // +0x3C..+0x43
    s32 m_b;             // +0x44
    SetPairFF* Init() {
        m_a = -1;
        m_b = -1;
        return this;
    }
};
DECOMP_OFFSET_ASSERT(SetPairFF<0>, m_a, 0x38);
DECOMP_OFFSET_ASSERT(SetPairFF<0>, m_b, 0x44);

// Widening short -> float through an int bit pattern.
template <int Tag> struct ShortToFloat {
    s16 m_value;   // +0x00
    float Get() const {
        int v = m_value << 16;
        return *(float*)&v;
    }
};
DECOMP_OFFSET_ASSERT(ShortToFloat<0>, m_value, 0x00);

// Compare a word with an argument, writing a bool (==).
template <int Tag> struct IntEqOut {
    s32 m_value;   // +0x00
    bool* IsEqual(bool* out, s32 v) const { *out = m_value == v; return out; }
};
DECOMP_OFFSET_ASSERT(IntEqOut<0>, m_value, 0x00);

// Byte getters through the pointer at +0x08.
template <int Tag> struct ByteOut {
    u32 m_pad0;   // +0x00
    u32 m_pad4;   // +0x04
    u8* m_ptr;    // +0x08
    u8* GetA6(u8* out) const { *out = m_ptr[0x1a6]; return out; }
    u8* GetA4(u8* out) const { *out = m_ptr[0x1a4]; return out; }
};
DECOMP_OFFSET_ASSERT(ByteOut<0>, m_ptr, 0x08);

// Element accessors over an array pointer at +0x08 with an 8-byte stride.
template <int Tag> struct ElemFlags8 {
    u32 m_pad0;    // +0x00
    u32 m_pad4;    // +0x04
    u32* m_array;  // +0x08
    u32 GetFlags(int i) const { return m_array[i * 2] & ~1u; }
    u32 GetFlags2(int i) const { return m_array[i * 2 + 1] & ~1u; }
};
DECOMP_OFFSET_ASSERT(ElemFlags8<0>, m_array, 0x08);

// Walk a singly-linked list to its last node.
template <int Tag> struct FindLast {
    u32 m_pad0;       // +0x00
    LinkNode* m_head; // +0x04
    LinkNode* Get() const {
        LinkNode* p = m_head;
        if (p != 0) {
            LinkNode* n = p->m_next;
            if (n != 0) {
                do {
                    p = n;
                    n = p->m_next;
                } while (n != 0);
            }
        }
        return p;
    }
};
DECOMP_OFFSET_ASSERT(FindLast<0>, m_head, 0x04);

// Store a word at +0x1a0 of the object behind the pointer at +0x08.
template <int Tag> struct SetInner1A0 {
    u32 m_pad0;   // +0x00
    u32 m_pad4;   // +0x04
    u8* m_ptr;    // +0x08
    void Set(s32 v) { *(s32*)(m_ptr + 0x1a0) = v; }
};

extern "C" void* VT_bf3b44[];
extern "C" void* VT_bf3b5c[];
extern "C" void* VT_bf3b68[];
extern "C" void* VT_bf3b74[];
extern "C" void* VT_bf3b80[];
extern "C" void* VT_bf3b8c[];
extern "C" void* VT_bf3b98[];
extern "C" void* VT_bf3ba4[];
extern "C" void* VT_bf3bb0[];
extern "C" void* VT_bf3be0[];
extern "C" void* VT_bf3bec[];
extern "C" void* VT_bf3bf8[];
extern "C" void* VT_bf3c04[];
extern "C" void* VT_bf3c10[];
extern "C" void* VT_bf3c1c[];
extern "C" void* VT_bf3c28[];
extern "C" void* VT_bf3c34[];
extern "C" void* VT_bf3c40[];
extern "C" void* VT_bf3c4c[];
extern "C" void* VT_bf3c58[];
extern "C" void* VT_bf3c70[];
extern "C" void* VT_bf478c[];
extern "C" void* VT_bf2090[];
extern "C" void* VT_bf20a4[];
extern "C" void* VT_bf20dc[];
extern "C" void* VT_bf2084[];
extern "C" void* VT_bf17ac[];
extern "C" void* VT_bf18d0[];
extern "C" void* VT_bf4774[];
extern "C" void* VT_bf4780[];
extern "C" void* VT_bece60[];

// Objects whose constructor installs one table address in their first word.
// Each table is a separate .data array, so each gets its own class; the class
// name carries the table address.
struct Vt_bf3b44 {
    void* m_vtbl;   // +0x00
    Vt_bf3b44(int);
};
struct Vt_bf3b5c {
    void* m_vtbl;   // +0x00
    Vt_bf3b5c(int);
};
struct Vt_bf3b68 {
    void* m_vtbl;   // +0x00
    Vt_bf3b68(int);
};
struct Vt_bf3b74 {
    void* m_vtbl;   // +0x00
    Vt_bf3b74(int);
};
struct Vt_bf3b80 {
    void* m_vtbl;   // +0x00
    Vt_bf3b80(int);
};
struct Vt_bf3b8c {
    void* m_vtbl;   // +0x00
    Vt_bf3b8c(int);
};
struct Vt_bf3b98 {
    void* m_vtbl;   // +0x00
    Vt_bf3b98(int);
};
struct Vt_bf3ba4 {
    void* m_vtbl;   // +0x00
    Vt_bf3ba4(int);
};
struct Vt_bf3bb0 {
    void* m_vtbl;   // +0x00
    Vt_bf3bb0(int);
};
struct Vt_bf3be0 {
    void* m_vtbl;   // +0x00
    Vt_bf3be0(int);
};
struct Vt_bf3bec {
    void* m_vtbl;   // +0x00
    Vt_bf3bec(int);
};
struct Vt_bf3bf8 {
    void* m_vtbl;   // +0x00
    Vt_bf3bf8(int);
};
struct Vt_bf3c04 {
    void* m_vtbl;   // +0x00
    Vt_bf3c04(int);
};
struct Vt_bf3c10 {
    void* m_vtbl;   // +0x00
    Vt_bf3c10(int);
};
struct Vt_bf3c1c {
    void* m_vtbl;   // +0x00
    Vt_bf3c1c(int);
};
struct Vt_bf3c28 {
    void* m_vtbl;   // +0x00
    Vt_bf3c28(int);
};
struct Vt_bf3c34 {
    void* m_vtbl;   // +0x00
    Vt_bf3c34(int);
};
struct Vt_bf3c40 {
    void* m_vtbl;   // +0x00
    Vt_bf3c40(int);
};
struct Vt_bf3c4c {
    void* m_vtbl;   // +0x00
    Vt_bf3c4c(int);
};
struct Vt_bf3c58 {
    void* m_vtbl;   // +0x00
    Vt_bf3c58(int);
};
struct Vt_bf3c70 {
    void* m_vtbl;   // +0x00
    Vt_bf3c70(int);
};
struct Vt_bf478c {
    void* m_vtbl;   // +0x00
    Vt_bf478c(int);
};
void SetVtIfNotNull_bf3b44(Vt_bf3b44* p);
void SetVtIfNotNull_bf3b5c(Vt_bf3b5c* p);
void SetVtIfNotNull_bf3b68(Vt_bf3b68* p);
void SetVtIfNotNull_bf3b74(Vt_bf3b74* p);
void SetVtIfNotNull_bf3b80(Vt_bf3b80* p);
void SetVtIfNotNull_bf3b8c(Vt_bf3b8c* p);
void SetVtIfNotNull_bf3b98(Vt_bf3b98* p);
void SetVtIfNotNull_bf3bb0(Vt_bf3bb0* p);
void SetVtIfNotNull_bf3ba4(Vt_bf3ba4* p);
void SetVtIfNotNull_bf3be0(Vt_bf3be0* p);
void SetVtIfNotNull_bf3bec(Vt_bf3bec* p);
void SetVtIfNotNull_bf3bf8(Vt_bf3bf8* p);
void SetVtIfNotNull_bf3c04(Vt_bf3c04* p);
void SetVtIfNotNull_bf3c10(Vt_bf3c10* p);
void SetVtIfNotNull_bf3c1c(Vt_bf3c1c* p);
void SetVtIfNotNull_bf3c28(Vt_bf3c28* p);
void SetVtIfNotNull_bf3c34(Vt_bf3c34* p);
void SetVtIfNotNull_bf3c40(Vt_bf3c40* p);
void SetVtIfNotNull_bf3c4c(Vt_bf3c4c* p);
void SetVtIfNotNull_bf3c58(Vt_bf3c58* p);
void SetVtIfNotNull_bf3c70(Vt_bf3c70* p);
struct Vt_bf2090 {
    void* m_vtbl;   // +0x00
    u16 m_pad4;     // +0x04
    u16 m_flags;    // +0x06
    Vt_bf2090();
    Vt_bf2090(int);
};
struct Vt_bf20a4 {
    void* m_vtbl;   // +0x00
    u16 m_pad4;     // +0x04
    u16 m_flags;    // +0x06
    Vt_bf20a4();
    Vt_bf20a4(int);
};
struct Vt_bf20dc {
    void* m_vtbl;   // +0x00
    u16 m_pad4;     // +0x04
    u16 m_flags;    // +0x06
    Vt_bf20dc();
    Vt_bf20dc(int);
};
struct Vt_bf2084 {
    void* m_vtbl;   // +0x00
    Vt_bf2084();
};
struct Vt_bf17ac {
    void* m_vtbl;   // +0x00
    u16 m_pad4;     // +0x04
    u16 m_flags;    // +0x06
    s32 m_index;    // +0x08
    Vt_bf17ac();
};
struct Vt_bf18d0 {
    void* m_vtbl;   // +0x00
    u16 m_pad4;     // +0x04
    u16 m_flags;    // +0x06
    s32 m_a;        // +0x08
    s32 m_b;        // +0x0C
    s32 m_c;        // +0x10
    u8 m_d;         // +0x14
    Vt_bf18d0(int a, int b, u8 d);
};
struct Vt_bf4774 {
    void* m_vtbl;   // +0x00
    u16 m_pad4;     // +0x04
    u16 m_flags;    // +0x06
    s32 m_a;        // +0x08
    s32 m_b;        // +0x0C
    u32 m_c;        // +0x10
    Vt_bf4774();
    Vt_bf4774(int);
};
struct Vt_bf4780 {
    void* m_vtbl;   // +0x00
    u16 m_pad4;     // +0x04
    u16 m_flags;    // +0x06
    s32 m_a;        // +0x08
    s32 m_b;        // +0x0C
    u32 m_c;        // +0x10
    Vt_bf4780();
    Vt_bf4780(int);
};
struct Vt_bece60 {
    void* m_vtbl;   // +0x00
    u16 m_pad4;     // +0x04
    u16 m_flags;    // +0x06
    Vt_bece60(int);
};


// ---------------------------------------------------------------------------
// More anonymous helpers. Same convention as above: one template family per
// body shape, one tag per site.
// ---------------------------------------------------------------------------

// Words at fixed offsets of the object behind the pointer at +0x08.
template <int Tag> struct InnerAt8 {
    u32 m_pad0;   // +0x00
    u32 m_pad4;   // +0x04
    u8* m_ptr;    // +0x08
    u32 Get1A0() const { return *(u32*)(m_ptr + 0x1a0); }
    u32 Get198() const { return *(u32*)(m_ptr + 0x198); }
};
DECOMP_OFFSET_ASSERT(InnerAt8<0>, m_ptr, 0x08);

// Copy a float in through a pointer argument.
template <int Tag> struct FloatStore {
    float m_value;   // +0x00
    void Set(const float* v) { m_value = *v; }
};

// Clear a global word.
extern "C" u32 g_cc1acc;
template <int Tag> void ResetGlobal() { g_cc1acc = 0; }

// Element accessors over an array pointer at +0x08.
template <int Tag> struct ArrayAt8 {
    u32 m_pad0;    // +0x00
    u32 m_pad4;    // +0x04
    s32* m_array;  // +0x08
    s32 Get(int i) const { return *(s32*)((u8*)this + 8 + i * 4); }
    s32* At(int i) { return (s32*)((u8*)this + 8 + i * 4); }
};
DECOMP_OFFSET_ASSERT(ArrayAt8<0>, m_array, 0x08);

// Element address over an array pointer at +0x14.
template <int Tag> struct ArrayAt14 {
    u32 m_pad[5];  // +0x00..+0x13
    s32* m_array;  // +0x14
    s32* At(int i) { return (s32*)((u8*)this + 0x14 + i * 4); }
};
DECOMP_OFFSET_ASSERT(ArrayAt14<0>, m_array, 0x14);

// Float fields at +0x14 / +0x28 / +0x3C.
template <int Tag> struct FloatFields {
    u32 m_pad00[5];   // +0x00..+0x13
    float m_f14;      // +0x14
    u32 m_pad18[4];   // +0x18..+0x27
    float m_f28;      // +0x28
    u32 m_pad2C[4];   // +0x2C..+0x3B
    float m_f3C;      // +0x3C
    void SetA(const float* v) { m_f14 = *v; }
    void SetB(const float* v) { m_f28 = *v; }
    void SetC(const float* v) { m_f3C = *v; }
};
DECOMP_OFFSET_ASSERT(FloatFields<0>, m_f14, 0x14);
DECOMP_OFFSET_ASSERT(FloatFields<0>, m_f28, 0x28);
DECOMP_OFFSET_ASSERT(FloatFields<0>, m_f3C, 0x3C);

// Copy a global float out through a pointer.
extern "C" float g_f_bed140;
template <int Tag> void GetGlobalFloat(float* out) { *out = g_f_bed140; }

// Absolute value.
template <int Tag> float Abs(float x) { return fabsf(x); }

// Element of an int array at +8 of the first argument (__stdcall).
template <int Tag> s32 __stdcall AtPlus2(s32* p, int i) { return p[i + 2]; }

// Element of a masked int array at +0x14 of the first argument.
template <int Tag> u32 __stdcall MaskedAt14(s32* p, int i) { return p[i + 5] & ~3u; }

// Set the word at +0x0C with a bit-or.
template <int Tag> struct OrFieldC {
    u32 m_pad0[3];   // +0x00..+0x0B
    u32 m_fieldC;    // +0x0C
    void Set(u32 v) { m_fieldC = v | 0x3f000000u; }
};
DECOMP_OFFSET_ASSERT(OrFieldC<0>, m_fieldC, 0x0C);

// Clear a float and an int, return this.
template <int Tag> struct FloatIntInit {
    u32 m_pad00[11];  // +0x00..+0x2B
    float m_f2C;      // +0x2C
    u32 m_pad30[1];   // +0x30..+0x33
    s32 m_i34;        // +0x34
    FloatIntInit* Init() {
        m_f2C = 0.0f;
        m_i34 = -1;
        return this;
    }
};
DECOMP_OFFSET_ASSERT(FloatIntInit<0>, m_f2C, 0x2C);
DECOMP_OFFSET_ASSERT(FloatIntInit<0>, m_i34, 0x34);

// Copy a short from +0x02 of the argument to +0x00, return this.
template <int Tag> struct ShortCopy {
    s16 m_value;   // +0x00
    ShortCopy* Copy(const ShortCopy* src) {
        m_value = *(s16*)((u8*)src + 2);
        return this;
    }
};

// Write "field != 0" as a bool.
template <int Tag> struct CmpZeroOut {
    u32 m_pad0;    // +0x00
    u32 m_pad4;    // +0x04
    u32 m_value8;  // +0x08
    bool* IsNotNull8(bool* out) const { *out = m_value8 != 0; return out; }
};
DECOMP_OFFSET_ASSERT(CmpZeroOut<0>, m_value8, 0x08);

template <int Tag> struct CmpZeroOutC {
    u32 m_pad0[3];  // +0x00..+0x0B
    u32 m_valueC;   // +0x0C
    bool* IsNotNullC(bool* out) const { *out = m_valueC != 0; return out; }
};
DECOMP_OFFSET_ASSERT(CmpZeroOutC<0>, m_valueC, 0x0C);

// Initialize a pointer and a float.
template <int Tag> struct PtrFloatInit {
    void* m_ptr;   // +0x00
    float m_f;     // +0x04
    PtrFloatInit* Init(void* p) {
        m_f = 0.0f;
        m_ptr = p;
        return this;
    }
};
DECOMP_OFFSET_ASSERT(PtrFloatInit<0>, m_f, 0x04);

// Four-float division into an out vector (__stdcall).
template <int Tag> struct Vec4Div {
    float m_v[4];   // +0x00..+0x0F
    void Div(float* out, const float* d) const {
        float d0 = d[0];
        *out = m_v[0] / d0;
    }
};

// Two-bit fields packed in a constant, selected by an index.
template <int Tag> int Lookup9(int i) { return (9 >> (i * 2)) & 3; }
template <int Tag> int Lookup12(int i) { return (0x12 >> (i * 2)) & 3; }

// Initialize an int and a global float.
extern "C" float g_f_beff60;
template <int Tag> struct IntFloatInit {
    s32 m_i0;    // +0x00
    float m_f4;  // +0x04
    IntFloatInit* Init() {
        m_f4 = g_f_beff60;
        m_i0 = 1;
        return this;
    }
};

// Computed element index and its comparison.
template <int Tag> struct ComputedIndex {
    s32 m_stride;  // +0x00
    s32 m_base;    // +0x04
    s32 m_off;     // +0x08
    s32 m_col;     // +0x0C
    s32 m_pad10;   // +0x10
    s32 m_last;    // +0x14
    int Get() const { return (m_last + m_col - 1) * m_stride - m_off + m_base; }
    bool Test() const { return m_off == (m_last + m_col - 1) * m_stride + m_base; }
};
DECOMP_OFFSET_ASSERT(ComputedIndex<0>, m_last, 0x14);

// Grow a vector-like container and return the new element slot.
template <int Tag> struct AddElem16 {
    u8* m_base;    // +0x00
    s32 m_count;   // +0x04
    u8* Add(int n) {
        int i = m_count;
        m_count = n + i;
        return m_base + i * 16;
    }
};
DECOMP_OFFSET_ASSERT(AddElem16<0>, m_count, 0x04);

template <int Tag> struct AddElem8 {
    u8* m_base;    // +0x00
    s32 m_count;   // +0x04
    u8* Add(int n) {
        int i = m_count;
        m_count = n + i;
        return m_base + i * 8;
    }
};
DECOMP_OFFSET_ASSERT(AddElem8<0>, m_count, 0x04);

// Float table lookup.
extern "C" float g_table_becf80[];
template <int Tag> void GetTable(int i, float* out) { *out = g_table_becf80[i * 4]; }

// Store the absolute value of an argument.
template <int Tag> struct AbsStore {
    float m_value;   // +0x00
    void Set(const float* v) { m_value = fabsf(*v); }
};

// Compare a word at +0x38 of two objects (__stdcall).
template <int Tag> bool __stdcall Less38(u8* a, u8* b) {
    return *(s32*)(a + 0x38) < *(s32*)(b + 0x38);
}

// Float min / max.
template <int Tag> float Min(float a, float b) { return b < a ? b : a; }
template <int Tag> float Max(float a, float b) { return a < b ? b : a; }

// Span setter.
template <int Tag> struct SpanSet {
    void* m_ptr;    // +0x00
    s32 m_count;    // +0x04
    s32 m_stride;   // +0x08
    void Set(void* p, int n) {
        m_ptr = p;
        m_count = n;
        m_stride = 0x10;
    }
};
DECOMP_OFFSET_ASSERT(SpanSet<0>, m_stride, 0x08);

// Mixed word/short/word initializer.
template <int Tag> struct MixedInit {
    u32 m_a;   // +0x00
    u16 m_b;   // +0x04
    u16 m_c;   // +0x06
    u32 m_d;   // +0x08
    MixedInit* Init() {
        m_a = 0;
        m_b = 0;
        m_c = 0;
        m_d = 0;
        return this;
    }
};
DECOMP_OFFSET_ASSERT(MixedInit<0>, m_d, 0x08);

// Self-referential span initializer.
template <int Tag> struct SelfPtrInit {
    u8* m_ptr;    // +0x00
    void* m_arg;  // +0x04
    u32 m_cap;    // +0x08
    SelfPtrInit* Init(void* p) {
        m_ptr = (u8*)this + 0xc;
        m_arg = p;
        m_cap = 0x80000020u;
        return this;
    }
};
DECOMP_OFFSET_ASSERT(SelfPtrInit<0>, m_cap, 0x08);

// Split a value into a payload and a two-bit tag.
template <int Tag> struct TagSplit {
    s32 m_a;     // +0x00
    s32 m_tag;   // +0x04
    TagSplit* Split(u32 v) {
        m_tag = v & 3;
        m_a = v & ~3u;
        return this;
    }
};
DECOMP_OFFSET_ASSERT(TagSplit<0>, m_tag, 0x04);

// Pair inequality on the sum of the two words.
template <int Tag> struct PairSum {
    s32 m_a;   // +0x00
    s32 m_b;   // +0x04
    bool operator!=(const PairSum& o) const { return m_a + m_b != o.m_a + o.m_b; }
};

// Set two words and a stride, return this.
template <int Tag> struct SetPairRet {
    u32 m_a;       // +0x00
    u32 m_b;       // +0x04
    u32 m_stride;  // +0x08
    SetPairRet* Set(const u32* p) {
        *(u32*)&m_a = p[0];
        *(u32*)&m_b = p[1];
        m_stride = 0x10;
        return this;
    }
};

// Two range triples initialized in one constructor.
template <int Tag> struct TwoRanges {
    s32 m_a0; s32 m_b0; s32 m_c0;   // +0x00
    s32 m_a1; s32 m_b1; s32 m_c1;   // +0x0C
    TwoRanges() {
        m_a0 = 0;
        m_b0 = 0;
        m_c0 = 0x80000000;
        m_a1 = 0;
        m_b1 = 0;
        m_c1 = 0x80000000;
    }
};

// Mixed float/int initializer.
template <int Tag> struct FloatMixInit {
    s32 m_i0;      // +0x00
    u8 m_b4;       // +0x04
    u8 m_pad5[3];  // +0x05
    float m_f8;    // +0x08
    float m_fC;    // +0x0C
    u8 m_b10;      // +0x10
    u8 m_b11;      // +0x11
    FloatMixInit* Init() {
        m_i0 = -1;
        m_b4 = 1;
        m_f8 = 0.0f;
        m_fC = 0.0f;
        m_b10 = 0;
        m_b11 = 0;
        return this;
    }
};
DECOMP_OFFSET_ASSERT(FloatMixInit<0>, m_f8, 0x08);
DECOMP_OFFSET_ASSERT(FloatMixInit<0>, m_fC, 0x0C);

// Pair copy with a tagged second word.
template <int Tag> struct PairTagOut {
    s32 m_a;    // +0x00
    s32 m_tag;  // +0x04
    void Get12(PairTagOut* out) const {
        out->m_a = m_a;
        out->m_tag = (9 >> (m_tag * 2)) & 3;
    }
    void Get9(PairTagOut* out) const {
        out->m_a = m_a;
        out->m_tag = (0x12 >> (m_tag * 2)) & 3;
    }
};

// Four floats copied from two sources.
template <int Tag> struct Vec4Copy2 {
    float m_v[4];   // +0x00..+0x0F
    void Set(const float* a, const float* b) {
        m_v[0] = a[0];
        m_v[1] = a[1];
        m_v[2] = a[2];
        m_v[3] = b[0];
    }
};

// Field-wise equality of two objects at +0x20 / +0x24.
template <int Tag> bool Equals20(const u8* a, const u8* b) {
    return *(u32*)(a + 0x20) == *(u32*)(b + 0x20) && *(u32*)(a + 0x24) == *(u32*)(b + 0x24);
}

// Round a value up to the next power of two.
template <int Tag> u32 RoundUpPow2(u32 v) {
    v--;
    v |= v >> 16;
    v |= v >> 8;
    v |= v >> 4;
    v |= v >> 2;
    v |= v >> 1;
    return v + 1;
}

// Four-float divide in place (__stdcall).
template <int Tag> struct Vec4DivInPlace {
    float m_v[4];   // +0x00..+0x0F
    void DivInPlace(const float* d) {
        m_v[0] /= d[0];
        m_v[1] /= d[1];
        m_v[2] /= d[2];
        m_v[3] /= d[3];
    }
};

// Four-float divide of two argument vectors into this (__stdcall).
template <int Tag> struct Vec4DivInto {
    float m_v[4];   // +0x00..+0x0F
    void DivInto(const float* a, const float* b) {
        m_v[0] = a[0] / b[0];
        m_v[1] = a[1] / b[1];
        m_v[2] = a[2] / b[2];
        m_v[3] = a[3] / b[3];
    }
};

// ---------------------------------------------------------------------------
// Small leaf shapes.
// ---------------------------------------------------------------------------

// Empty function body (compiler-generated no-op slot).
template <int Tag> void Empty() {}

// Return this from a member function (no arguments).
template <int Tag> struct RetThis0 {
    RetThis0* Get() { return this; }
};

// Return this from a one-argument member function.
template <int Tag> struct RetThis4 {
    RetThis4* Get(int) { return this; }
};

// Return the second argument (__cdecl identity).
template <int Tag> int FirstArg(int, int v) { return v; }

// Accessor for the first word.
template <int Tag> struct Word0 {
    u32 m_value;   // +0x00
    u32 Get() const { return m_value; }
};
DECOMP_OFFSET_ASSERT(Word0<0>, m_value, 0x00);

// Word accessors at fixed offsets.
template <int Tag> struct WordAt4 {
    u32 m_pad0;    // +0x00
    u32 m_value;   // +0x04
    u32 Get() const { return m_value; }
};
DECOMP_OFFSET_ASSERT(WordAt4<0>, m_value, 0x04);

template <int Tag> struct WordAt8 {
    u32 m_pad[2];  // +0x00..+0x07
    u32 m_value;   // +0x08
    u32 Get() const { return m_value; }
};
DECOMP_OFFSET_ASSERT(WordAt8<0>, m_value, 0x08);

template <int Tag> struct WordAtC {
    u32 m_pad[3];  // +0x00..+0x0B
    u32 m_value;   // +0x0C
    u32 Get() const { return m_value; }
};
DECOMP_OFFSET_ASSERT(WordAtC<0>, m_value, 0x0C);

template <int Tag> struct WordAt14 {
    u32 m_pad[5];  // +0x00..+0x13
    u32 m_value;   // +0x14
    u32 Get() const { return m_value; }
};
DECOMP_OFFSET_ASSERT(WordAt14<0>, m_value, 0x14);

template <int Tag> struct WordAt20 {
    u32 m_pad[8];  // +0x00..+0x1F
    u32 m_value;   // +0x20
    u32 Get() const { return m_value; }
};
DECOMP_OFFSET_ASSERT(WordAt20<0>, m_value, 0x20);

template <int Tag> struct WordAt44 {
    u32 m_pad[0x11];  // +0x00..+0x43
    u32 m_value;      // +0x44
    u32 Get() const { return m_value; }
};
DECOMP_OFFSET_ASSERT(WordAt44<0>, m_value, 0x44);

// Address of a byte at a fixed offset from this.
template <int Tag, int Offset> struct AddrAt {
    u8* Get() { return (u8*)this + Offset; }
};

// Word at a fixed offset behind the pointer at +0x08.
template <int Tag, int Offset> struct PtrAt8 {
    u32 m_pad0;   // +0x00
    u32 m_pad4;   // +0x04
    u8* m_ptr;    // +0x08
    u32 Get() const { return *(u32*)(m_ptr + Offset); }
};
typedef PtrAt8<0, 0> PtrAt8Probe;
DECOMP_OFFSET_ASSERT(PtrAt8Probe, m_ptr, 0x08);

// Constant 1 with one / two stack arguments.
template <int Tag> struct One0 {
    int Get() { return 1; }
};
template <int Tag> struct One4 {
    int Get(int) { return 1; }
};
template <int Tag> struct One8 {
    int Get(int, int) { return 1; }
};

// Store a constant bool through a pointer argument (__stdcall).
template <int Tag, int V> void __stdcall SetBool(bool* out) { *out = V != 0; }

// Address of a global, returned as an int.
template <int Tag, void** P> struct AddrGet {
    int Get() const { return (int)P; }
};

// Install a table in the first word.
template <int Tag, void** P> struct VtStore {
    void* m_vtbl;   // +0x00
    void Install() { m_vtbl = P; }
};
typedef VtStore<0, 0> VtStoreProbe;
DECOMP_OFFSET_ASSERT(VtStoreProbe, m_vtbl, 0x00);

// Zero-extend the first halfword.
template <int Tag> struct HalfWord0 {
    u16 m_value;   // +0x00
    u32 Get() const { return m_value; }
};
DECOMP_OFFSET_ASSERT(HalfWord0<0>, m_value, 0x00);

// Write "word at +0x18 != 0" as a bool.
template <int Tag> struct CmpZeroOut18 {
    u32 m_pad[6];  // +0x00..+0x17
    u32 m_value;   // +0x18
    bool* IsNotNull(bool* out) const { *out = m_value != 0; return out; }
};
DECOMP_OFFSET_ASSERT(CmpZeroOut18<0>, m_value, 0x18);

// Tail-call thunks: adjust this and jump to a no-argument callee.
struct Callee {
    void Method();
};
void FreeCall();

template <int Tag, int Offset> struct TailLoad {
    void Go() { ((Callee*)*(void**)((u8*)this + Offset))->Method(); }
};

template <int Tag, int Offset> struct TailAdjust {
    void Go() { ((Callee*)((u8*)this + Offset))->Method(); }
};

template <int Tag> struct TailCall {
    void Go() { FreeCall(); }
};

// ---------------------------------------------------------------------------
// Second-pass coverage families: indirect slot thunk and TLS heap releases.
// ---------------------------------------------------------------------------

struct Slot0Iface {
    virtual void Method(int) = 0;
};

template <int Tag> void __cdecl CallSlot0(Slot0Iface* p) { p->Method(0); }

extern "C" unsigned long g_O_TlsIndex;   // 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct TlsAllocVtbl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* p, unsigned int size);   // slot +0x08
};

struct TlsBlockHeader {
    u8 m_pad00[0x2C];   // +0x00..+0x2B
    TlsAllocVtbl* m_heap;   // +0x2C
};
DECOMP_OFFSET_ASSERT(TlsBlockHeader, m_heap, 0x2C);

struct TlsBlock {
    u32 m_word0;   // +0x00
    u16 m_size;    // +0x04
};
DECOMP_OFFSET_ASSERT(TlsBlock, m_size, 0x04);

template <int Tag> void __cdecl TlsFreeBlock(TlsBlock* p) {
    TlsBlockHeader* tb = (TlsBlockHeader*)TlsGetValue(*(unsigned long*)0x00cba834);
    tb->m_heap->Free(p, p->m_size);
}

template <int Tag, int Bytes> void __cdecl TlsFreeConst(void* p) {
    if (!p) {
        return;
    }
    TlsBlockHeader* tb = (TlsBlockHeader*)TlsGetValue(*(unsigned long*)0x00cba834);
    tb->m_heap->Free(p, Bytes);
}

extern "C" void __fastcall FUN_005953e0(void* p);

template <int Tag> struct PtrHolderT {
    void* m_p;   // +0x00
    void Clear() {
        void* p = m_p;
        if (p) {
            FUN_005953e0(p);
        }
        m_p = 0;
    }
};
typedef PtrHolderT<0> PtrHolderProbe;
DECOMP_OFFSET_ASSERT(PtrHolderProbe, m_p, 0x00);

// Release the intrusive pointer, optionally freeing the 4-byte TLS block and
// returning `this` (__thiscall with one bool stack argument).
template <int Tag> struct PtrHolderFlag {
    void* m_p;   // +0x00
    void* Release(bool freeBlock);
};
typedef PtrHolderFlag<0> PtrHolderFlagProbe;
DECOMP_OFFSET_ASSERT(PtrHolderFlagProbe, m_p, 0x00);

// Pointer arrays destroyed backwards with the intrusive release helper.
template <int Tag> struct PtrVecT {
    void** m_data;   // +0x00
    s32 m_size;      // +0x04
    u32 m_cap;       // +0x08
    void Clear();
};
typedef PtrVecT<0> PtrVecProbe;
DECOMP_OFFSET_ASSERT(PtrVecProbe, m_data, 0x00);
DECOMP_OFFSET_ASSERT(PtrVecProbe, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PtrVecProbe, m_cap, 0x08);

template <int Tag> void __cdecl ClearPtrArray(void** data, int size);

// Polymorphic global allocator at 0x00c9d034: slot +0x10 is Dealloc.
struct GlobalAllocObj {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* p, u32 bytes);   // slot +0x08
    virtual void Slot3();
    virtual void Dealloc(void* p, u32 bytes);   // slot +0x10
};

// Deallocator slots of the global allocator at 0x00c9d034.
struct DeallocVtblThis {
    void* m_slot0;   // +0x00
    void* m_slot1;   // +0x04
    void* m_slot2;   // +0x08
    void* m_slot3;   // +0x0C
    void (__thiscall* m_dealloc)(void* self, void* p, u32 bytes);   // +0x10
};
DECOMP_OFFSET_ASSERT(DeallocVtblThis, m_dealloc, 0x10);

struct DeallocVtblStd {
    void* m_slot0;   // +0x00
    void* m_slot1;   // +0x04
    void* m_slot2;   // +0x08
    void* m_slot3;   // +0x0C
    void (__stdcall* m_dealloc)(void* p, u32 bytes);   // +0x10
};
DECOMP_OFFSET_ASSERT(DeallocVtblStd, m_dealloc, 0x10);

// Explicit vtable view of the process-global allocator object at 0x00c9d034.
struct AllocVtblO {
    u8 m_pad00[0x10];
    void (__thiscall *m_free)(void*, void*, int);   // +0x10
};
DECOMP_OFFSET_ASSERT(AllocVtblO, m_free, 0x10);
extern "C" u32 g_O_alloc0;   // SpinTires.exe 0x00c9d034

// Tagged-capacity pointer array: high bit marks the empty sentinel capacity.
template <int Tag> struct TaggedPtrVec {
    void** m_data;   // +0x00
    s32 m_size;      // +0x04
    u32 m_cap;       // +0x08
    void DestroyGlobal();
    void DestroyWithAlloc(void* alloc);
};
typedef TaggedPtrVec<0> TaggedPtrVecProbe;
DECOMP_OFFSET_ASSERT(TaggedPtrVecProbe, m_data, 0x00);
DECOMP_OFFSET_ASSERT(TaggedPtrVecProbe, m_size, 0x04);
DECOMP_OFFSET_ASSERT(TaggedPtrVecProbe, m_cap, 0x08);

// ---------------------------------------------------------------------------
// Third-pass coverage families: flag-guarded TLS constructors, tagged buffer
// destructors and vtable tail-call thunks.
// ---------------------------------------------------------------------------

// Install the derived vtable through the per-type Init helper, then optionally
// return the 4-byte TLS block described by the u16 size at +0x04.
template <int Tag> struct FlagCtor {
    u8 m_pad00[4];   // +0x00
    u16 m_size;      // +0x04
    u8 m_pad06[2];   // +0x06
    void* Construct(bool freeBlock);
    void* ConstructVt(bool freeBlock);
};
typedef FlagCtor<0> FlagCtorProbe;
DECOMP_OFFSET_ASSERT(FlagCtorProbe, m_size, 0x04);

// Tagged-capacity element buffer: the high bit of the capacity word marks the
// empty sentinel; otherwise the data buffer is returned to the global allocator.
template <int Tag> struct TaggedBufVec {
    void* m_data;   // +0x00
    u32 m_size;     // +0x04
    u32 m_cap;      // +0x08
    void Release();
    void ReleaseWithAlloc(void* alloc);
};
typedef TaggedBufVec<0> TaggedBufVecProbe;
DECOMP_OFFSET_ASSERT(TaggedBufVecProbe, m_data, 0x00);
DECOMP_OFFSET_ASSERT(TaggedBufVecProbe, m_size, 0x04);
DECOMP_OFFSET_ASSERT(TaggedBufVecProbe, m_cap, 0x08);

template <int Tag> struct TaggedBufVecVt {
    void* m_vt;      // +0x00
    u8 m_pad04[4];   // +0x04
    void* m_data;    // +0x08
    u32 m_size;      // +0x0C
    u32 m_cap;       // +0x10
    void Release();
};
typedef TaggedBufVecVt<0> TaggedBufVecVtProbe;
DECOMP_OFFSET_ASSERT(TaggedBufVecVtProbe, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(TaggedBufVecVtProbe, m_data, 0x08);
DECOMP_OFFSET_ASSERT(TaggedBufVecVtProbe, m_size, 0x0C);
DECOMP_OFFSET_ASSERT(TaggedBufVecVtProbe, m_cap, 0x10);

struct TailSlotVt {
    void* m_slot0;   // +0x00
    void* m_slot1;   // +0x04
    void* m_slot2;   // +0x08
    void* m_slot3;   // +0x0C
    void (__thiscall* m_dealloc)(void* self, void* p, u32 bytes);   // +0x10
};
DECOMP_OFFSET_ASSERT(TailSlotVt, m_dealloc, 0x10);

template <int Tag, int Scale> struct TailSlot {
    TailSlotVt* m_vt;   // +0x00
    void Go(void* p, u32 count);
};
typedef TailSlot<0, 4> TailSlotProbe;
DECOMP_OFFSET_ASSERT(TailSlotProbe, m_vt, 0x00);

// Tagged-capacity vector growth: returns 1 after growing to min(desired,
// 2 * current capacity), or 0 when no growth is needed.
template <int Tag> struct GrowVec {
    void* m_data;   // +0x00
    u32 m_size;     // +0x04
    u32 m_cap;      // +0x08
    int Grow(void* alloc, int desired);
    int GrowGlobal(int desired);
};
typedef GrowVec<0> GrowVecProbe;
DECOMP_OFFSET_ASSERT(GrowVecProbe, m_cap, 0x08);

// Polymorphic tagged buffer with a flag-guarded 4-byte TLS block release.
template <int Tag> struct TaggedBufVtFlag {
    void* m_vt;       // +0x00
    u16 m_size;       // +0x04
    u8 m_pad06[2];    // +0x06
    void* m_data;     // +0x08
    u32 m_count;      // +0x0C
    u32 m_cap;        // +0x10
    void* Release(bool freeBlock);
};
typedef TaggedBufVtFlag<0> TaggedBufVtFlagProbe;
DECOMP_OFFSET_ASSERT(TaggedBufVtFlagProbe, m_size, 0x04);
DECOMP_OFFSET_ASSERT(TaggedBufVtFlagProbe, m_data, 0x08);
DECOMP_OFFSET_ASSERT(TaggedBufVtFlagProbe, m_count, 0x0C);
DECOMP_OFFSET_ASSERT(TaggedBufVtFlagProbe, m_cap, 0x10);

struct TailSlotVt1 {
    void* m_slot0;   // +0x00
    void* m_slot1;   // +0x04
    void* m_slot2;   // +0x08
    void* m_slot3;   // +0x0C
    void (__thiscall* m_dealloc)(void* self, u32 bytes);   // +0x10
};
DECOMP_OFFSET_ASSERT(TailSlotVt1, m_dealloc, 0x10);

template <int Tag, int Scale> struct TailSlot1 {
    TailSlotVt* m_vt;   // +0x00
    void Go(void* p, u32 count);
};
typedef TailSlot1<0, 16> TailSlot1Probe;
DECOMP_OFFSET_ASSERT(TailSlot1Probe, m_vt, 0x00);

struct TlsAllocWordVt {
    void* m_slot0;   // +0x00
    void* (__stdcall* m_alloc)(u16 bytes);   // +0x04
};
DECOMP_OFFSET_ASSERT(TlsAllocWordVt, m_alloc, 0x04);

template <int Tag> void __cdecl TlsAllocWord(u16 value);

struct TlsCallVt {
    void* m_slot0;   // +0x00
    void (__stdcall* m_call)(int value);   // +0x04
};
DECOMP_OFFSET_ASSERT(TlsCallVt, m_call, 0x04);

template <int Tag> void __cdecl TlsCallInt(int value);

// Copies the field block +0x10..+0x34 (including the float at +0x2C) and
// returns `this` (__thiscall with one pointer argument).
template <int Tag> struct CopyFields10_34 {
    u8 m_pad00[0x10];   // +0x00
    u32 m_10, m_14, m_18, m_1C;
    u32 m_20, m_24, m_28;
    float m_2C;
    u32 m_30, m_34;
    CopyFields10_34* Assign(const CopyFields10_34* src);
};
typedef CopyFields10_34<0> CopyFields10_34Probe;
DECOMP_OFFSET_ASSERT(CopyFields10_34Probe, m_10, 0x10);
DECOMP_OFFSET_ASSERT(CopyFields10_34Probe, m_2C, 0x2C);
DECOMP_OFFSET_ASSERT(CopyFields10_34Probe, m_34, 0x34);

// Pointer-holder assignment helpers using the intrusive release function.
template <int Tag> struct AssignPtr {
    void* m_p;   // +0x00
    void* Assign(void* p);
    void* AssignFrom(const AssignPtr* src);
};
typedef AssignPtr<0> AssignPtrProbe;
DECOMP_OFFSET_ASSERT(AssignPtrProbe, m_p, 0x00);

// Copies one source pointer into `count` destination slots, releasing any
// existing destination pointer first.
template <int Tag> void __cdecl CopyPtrN(void* dst, int count, const void* src);

// Tagged-capacity vector push of a single 4-byte value.
template <int Tag> struct PushBackU32 {
    void* m_data;   // +0x00
    u32 m_size;     // +0x04
    u32 m_cap;      // +0x08
    void PushBack(void* alloc, const u32* value);
    void PushBackGlobal(const u32* value);
};
typedef PushBackU32<0> PushBackU32Probe;
DECOMP_OFFSET_ASSERT(PushBackU32Probe, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushBackU32Probe, m_cap, 0x08);

// Resize a tagged-capacity vector, growing through FUN_005973d0 when needed.
template <int Tag> struct ResizeVec {
    void* m_data;   // +0x00
    u32 m_size;     // +0x04
    u32 m_cap;      // +0x08
    void Resize(int newSize);
    void ResizeWith(void* alloc, int newSize);
    int Ensure(void* alloc, int desired);
    int EnsureGlobal(int desired);
};
typedef ResizeVec<0> ResizeVecProbe;
DECOMP_OFFSET_ASSERT(ResizeVecProbe, m_size, 0x04);
DECOMP_OFFSET_ASSERT(ResizeVecProbe, m_cap, 0x08);

// Intrusive doubly-linked list of fixed-size pooled nodes: unlink each node
// and return it to the global allocator vtable slot +0x08.
template <int Tag> struct UnlinkFreeList {
    void* m_head;   // +0x00
    void Clear();
};
typedef UnlinkFreeList<0> UnlinkFreeListProbe;
DECOMP_OFFSET_ASSERT(UnlinkFreeListProbe, m_head, 0x00);

// Push a pointer into a tagged-capacity vector, releasing any displaced slot.
template <int Tag> struct PushBackPtr {
    void* m_data;   // +0x00
    u32 m_size;     // +0x04
    u32 m_cap;      // +0x08
    void PushBack(void* alloc, void* const* value);
    void PushBackGlobal(void* const* value);
};
typedef PushBackPtr<0> PushBackPtrProbe;
DECOMP_OFFSET_ASSERT(PushBackPtrProbe, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushBackPtrProbe, m_cap, 0x08);

// Decrement the intrusive reference then optionally release the 4-byte TLS block.
template <int Tag> struct ReleaseRefFlag {
    void* m_p;   // +0x00
    void* Release(bool freeBlock);
};
typedef ReleaseRefFlag<0> ReleaseRefFlagProbe;
DECOMP_OFFSET_ASSERT(ReleaseRefFlagProbe, m_p, 0x00);

} // namespace exe_o
