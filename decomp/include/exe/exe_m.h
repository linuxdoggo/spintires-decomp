#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00580000..0x0059ffff helpers (unit exe/exe_m).
//
// This range is dominated by Havok memory-pool bookkeeping. Every payload
// handed out by the fixed-size pool allocator is preceded by a 16-byte
// allocation header, and a process-wide manager singleton (g_memMgr at
// 0x00cba838) owns the pools.
// ---------------------------------------------------------------------------

namespace exe_m {

// ---------------------------------------------------------------------------
// Allocation header stored immediately before each payload.
// ---------------------------------------------------------------------------
struct AllocHeader {
    void* m_pool;     // +0x00  owning pool
    int m_size;       // +0x04  requested payload size
    int m_offset;     // +0x08  payload offset inside the raw block
    int m_reserved;   // +0x0C
};
DECOMP_SIZE_ASSERT(AllocHeader, 0x10);
DECOMP_OFFSET_ASSERT(AllocHeader, m_pool, 0x00);
DECOMP_OFFSET_ASSERT(AllocHeader, m_size, 0x04);
DECOMP_OFFSET_ASSERT(AllocHeader, m_offset, 0x08);
DECOMP_OFFSET_ASSERT(AllocHeader, m_reserved, 0x0C);

// The allocator interface passes itself as the first argument even where the
// helper only needs the payload pointer.
int __cdecl allocGetSize(void* allocator, void* payload);
AllocHeader* __cdecl allocGetHeader(void* allocator, void* payload);

// ---------------------------------------------------------------------------
// The manager singleton and the small helpers that read/write its fields.
// ---------------------------------------------------------------------------
struct MemMgr {
    u8 m_pad00[0x08];
    int m_field08;       // +0x08
    u8 m_pad0c[0x10];
    u8 m_field1c;        // +0x1C
};
DECOMP_OFFSET_ASSERT(MemMgr, m_field08, 0x08);
DECOMP_OFFSET_ASSERT(MemMgr, m_field1c, 0x1C);

extern "C" MemMgr* g_memMgr;  // 0x00cba838

void __cdecl memMgrSetField08(int value);
int __cdecl memMgrGetField08();
u8* __cdecl memMgrField1cAddr();

// ---------------------------------------------------------------------------
// Trivial two-word constructors: both clear the word at +0.
// ---------------------------------------------------------------------------
struct ClearWordA {
    int m_value;
    ClearWordA();
};
DECOMP_OFFSET_ASSERT(ClearWordA, m_value, 0x00);

struct ClearWordB {
    int m_value;
    ClearWordB();
};
DECOMP_OFFSET_ASSERT(ClearWordB, m_value, 0x00);

// ---------------------------------------------------------------------------
// Plain integer add.
// ---------------------------------------------------------------------------
int __cdecl addInts(int a, int b);

// ---------------------------------------------------------------------------
// Small counter: bump the 16-bit count only when the 16-bit flag is set.
// ---------------------------------------------------------------------------
struct Counter {
    u16 m_pad00;   // +0x00
    u16 m_pad02;   // +0x02
    u16 m_flags;   // +0x04
    u16 m_count;   // +0x06
    void tick();
};
DECOMP_OFFSET_ASSERT(Counter, m_flags, 0x04);
DECOMP_OFFSET_ASSERT(Counter, m_count, 0x06);

// ---------------------------------------------------------------------------
// Type-tagged object: stores a type id and a 16-bit flag word.
// ---------------------------------------------------------------------------
struct TaggedFlags {
    int m_type;     // +0x00
    int m_pad04;    // +0x04
    u16 m_flags;    // +0x08
    u16 m_pad0a;    // +0x0A
    TaggedFlags();
};
DECOMP_OFFSET_ASSERT(TaggedFlags, m_type, 0x00);
DECOMP_OFFSET_ASSERT(TaggedFlags, m_flags, 0x08);

// ---------------------------------------------------------------------------
// Intrusive list node: constructor links itself at the head of a global list.
// ---------------------------------------------------------------------------
struct ListNode {
    void* m_a;          // +0x00
    void* m_b;          // +0x04
    ListNode* m_next;   // +0x08
    void* m_c;          // +0x0C
    ListNode(void* a, void* b, void* c);
};
DECOMP_OFFSET_ASSERT(ListNode, m_a, 0x00);
DECOMP_OFFSET_ASSERT(ListNode, m_b, 0x04);
DECOMP_OFFSET_ASSERT(ListNode, m_next, 0x08);
DECOMP_OFFSET_ASSERT(ListNode, m_c, 0x0C);

extern "C" ListNode* g_listHead;  // 0x00cc0be8

// ---------------------------------------------------------------------------
// Dynamic array (Havok hkArray-like): data pointer, size, capacity|flags.
// ---------------------------------------------------------------------------
struct DynArray {
    void* m_data;              // +0x00
    int m_size;                // +0x04
    int m_capacityAndFlags;    // +0x08
    DynArray();
    DynArray(void* data, int size, int capacity);
    int getCapacity() const;
};
DECOMP_OFFSET_ASSERT(DynArray, m_data, 0x00);
DECOMP_OFFSET_ASSERT(DynArray, m_size, 0x04);
DECOMP_OFFSET_ASSERT(DynArray, m_capacityAndFlags, 0x08);

// Same shape, second instantiation (identical code kept at its own address).
struct DynArrayAlt {
    void* m_data;              // +0x00
    int m_size;                // +0x04
    int m_capacityAndFlags;    // +0x08
    DynArrayAlt();
    DynArrayAlt(void* data, int size, int capacity);
    int getCapacity() const;
};
DECOMP_OFFSET_ASSERT(DynArrayAlt, m_data, 0x00);
DECOMP_OFFSET_ASSERT(DynArrayAlt, m_size, 0x04);
DECOMP_OFFSET_ASSERT(DynArrayAlt, m_capacityAndFlags, 0x08);

// ---------------------------------------------------------------------------
// Object with a single word at +4.
// ---------------------------------------------------------------------------
struct Field4 {
    int m_pad00;   // +0x00
    int m_value;   // +0x04
    void clear();
};
DECOMP_OFFSET_ASSERT(Field4, m_value, 0x04);

// ---------------------------------------------------------------------------
// In-place array: data points at inline storage at +0x0C, capacity 0xFF.
// ---------------------------------------------------------------------------
struct InplaceArray {
    void* m_data;              // +0x00
    int m_size;                // +0x04
    int m_capacityAndFlags;    // +0x08
    u8 m_storage[0x0C];        // +0x0C
    InplaceArray(int size);
};
DECOMP_OFFSET_ASSERT(InplaceArray, m_data, 0x00);
DECOMP_OFFSET_ASSERT(InplaceArray, m_size, 0x04);
DECOMP_OFFSET_ASSERT(InplaceArray, m_capacityAndFlags, 0x08);
DECOMP_OFFSET_ASSERT(InplaceArray, m_storage, 0x0C);

// ---------------------------------------------------------------------------
// Flag word test: (m_flags & mask) == mask.
// ---------------------------------------------------------------------------
struct FlagWord {
    u32 m_flags;   // +0x00
    int hasFlag(u32 mask) const;
};
DECOMP_OFFSET_ASSERT(FlagWord, m_flags, 0x00);

// ---------------------------------------------------------------------------
// Objects whose only constructor job is storing their vtable.
// ---------------------------------------------------------------------------
struct VtblCtorA {
    virtual void vf();
    VtblCtorA(int arg);
};
struct VtblA {
    virtual void vf();
    VtblA();
};
struct VtblB {
    virtual void vf();
    VtblB();
};
struct VtblC {
    virtual void vf();
    VtblC();
};
struct VtblD {
    virtual void vf();
    VtblD();
};

// ---------------------------------------------------------------------------
// Bit extraction from a 32-bit word.
// ---------------------------------------------------------------------------
struct BitWord {
    u32 m_value;   // +0x00
    u32 getTopBit() const;
};
DECOMP_OFFSET_ASSERT(BitWord, m_value, 0x00);

// ---------------------------------------------------------------------------
// Type-tagged value compared against an enum tag.
// ---------------------------------------------------------------------------
struct TaggedValue {
    int m_tag;   // +0x00
    bool isTag15() const;
};
DECOMP_OFFSET_ASSERT(TaggedValue, m_tag, 0x00);

// ---------------------------------------------------------------------------
// Havok-style 4-float vector and 4x4 transform (rotation + translation).
// ---------------------------------------------------------------------------
struct Mat4;

struct __declspec(align(16)) Vec4 {
    float x;   // +0x00
    float y;   // +0x04
    float z;   // +0x08
    float w;   // +0x0C
    void setX(const float* p);
    void setAll(const float* p);
    void setAbs(const Vec4* v);
    void setMul(const Mat4& m, const Vec4& v);
    void setMulTranspose(const Mat4& m, const Vec4& v);
    void setMulAdd(const Mat4& m, const Vec4& v);
    void setMulAdd2(const Mat4& m, const Vec4& v);
    void setMulTranspose2(const Mat4& m, const Vec4& v);
    void getX(float* out) const;
    void setX2(const float* p);
    void setY(const float* p);
    void setZ(const float* p);
    void getY(float* out) const;
    void getZ(float* out) const;
    void setX3(const float* p);
};
DECOMP_SIZE_ASSERT(Vec4, 0x10);
DECOMP_OFFSET_ASSERT(Vec4, x, 0x00);
DECOMP_OFFSET_ASSERT(Vec4, y, 0x04);
DECOMP_OFFSET_ASSERT(Vec4, z, 0x08);
DECOMP_OFFSET_ASSERT(Vec4, w, 0x0C);

struct HkTransform {
    Vec4 m_col0;         // +0x00
    Vec4 m_col1;         // +0x10
    Vec4 m_col2;         // +0x20
    Vec4 m_translation;  // +0x30
    void get4x4(float* out) const;
    void get4x4Double(double* out) const;
    void set4x4(const float* m);
    void set4x4Double(const double* m);
    void setTranspose(const HkTransform& t);
};
DECOMP_SIZE_ASSERT(HkTransform, 0x40);
DECOMP_OFFSET_ASSERT(HkTransform, m_col0, 0x00);
DECOMP_OFFSET_ASSERT(HkTransform, m_col1, 0x10);
DECOMP_OFFSET_ASSERT(HkTransform, m_col2, 0x20);
DECOMP_OFFSET_ASSERT(HkTransform, m_translation, 0x30);

// Absolute value of a float (via the double-precision C fabs).
float __cdecl absFloat(float x);

// ---------------------------------------------------------------------------
// Six-word aggregate constructor.
// ---------------------------------------------------------------------------
struct SixInts {
    int m0;   // +0x00
    int m1;   // +0x04
    int m2;   // +0x08
    int m3;   // +0x0C
    int m4;   // +0x10
    int m5;   // +0x14
    SixInts(int a, int b, int c, int d, int e, int f);
};

// ---------------------------------------------------------------------------
// Same float-absolute-value body kept at three distinct addresses.
// ---------------------------------------------------------------------------
float __cdecl absFloatB(float x);
float __cdecl absFloatC(float x);

// ---------------------------------------------------------------------------
// Two 4-float halves plus a constant ones vector.
// ---------------------------------------------------------------------------
struct HalfPair {
    Vec4 m_lo;    // +0x00
    Vec4 m_hi;    // +0x10
    Vec4 m_ones;  // +0x20
    void setSwapped(const HalfPair& in);
};
DECOMP_OFFSET_ASSERT(HalfPair, m_lo, 0x00);
DECOMP_OFFSET_ASSERT(HalfPair, m_hi, 0x10);
DECOMP_OFFSET_ASSERT(HalfPair, m_ones, 0x20);

// ---------------------------------------------------------------------------
// 12-float block.
// ---------------------------------------------------------------------------
struct Mat12 {
    float m[12];
    void zero();
};

// ---------------------------------------------------------------------------
// 4x4 float grid addressed column-first: GetAt(col, row) = &m[row][col].
// ---------------------------------------------------------------------------
struct Float4x4Grid {
    float m[4][4];
    float* GetAt(int col, int row);
};

// ---------------------------------------------------------------------------
// Three consecutive 4-float vectors.
// ---------------------------------------------------------------------------
struct Triple4 {
    Vec4 m0;   // +0x00
    Vec4 m1;   // +0x10
    Vec4 m2;   // +0x20
    void set(const Vec4& a, const Vec4& b, const Vec4& c);
};
DECOMP_OFFSET_ASSERT(Triple4, m1, 0x10);
DECOMP_OFFSET_ASSERT(Triple4, m2, 0x20);

// ---------------------------------------------------------------------------
// Byte table at +0x11C.
// ---------------------------------------------------------------------------
struct CharTable {
    u8 m_pad[0x11C];   // +0x000
    s8 m_data[4];      // +0x11C
    int GetAt(int i) const;
};
DECOMP_OFFSET_ASSERT(CharTable, m_data, 0x11C);

// ---------------------------------------------------------------------------
// Single int.
// ---------------------------------------------------------------------------
struct IntHolder {
    int m_value;   // +0x00
    void set(int v);
};
DECOMP_OFFSET_ASSERT(IntHolder, m_value, 0x00);

// ---------------------------------------------------------------------------
// Single byte compared against another byte, result through an out pointer.
// ---------------------------------------------------------------------------
struct ByteEq {
    u8 m_value;   // +0x00
    bool* isEqual(bool* out, u8 other) const;
};
DECOMP_OFFSET_ASSERT(ByteEq, m_value, 0x00);

// ---------------------------------------------------------------------------
// 12-byte element arrays (two instantiations of the same accessor).
// ---------------------------------------------------------------------------
struct Elem12 {
    int m[3];
};
struct Arr12 {
    Elem12* m_data;   // +0x00
    Elem12* GetAt(int i);
};
struct Arr12Alt {
    Elem12* m_data;   // +0x00
    Elem12* GetAt(int i);
};

// ---------------------------------------------------------------------------
// 4-byte element arrays (two instantiations of the same accessor).
// ---------------------------------------------------------------------------
struct Arr4I {
    int* m_data;   // +0x00
    int* GetAt(int i);
};
struct Arr4J {
    int* m_data;   // +0x00
    int* GetAt(int i);
};

// ---------------------------------------------------------------------------
// Five-int zeroing constructor.
// ---------------------------------------------------------------------------
struct FiveInts {
    int m0, m1, m2, m3, m4;
    FiveInts();
};

// ---------------------------------------------------------------------------
// Count at +0x10.
// ---------------------------------------------------------------------------
struct Counted {
    u8 m_pad[0x10];   // +0x00
    int m_count;      // +0x10
    bool* isEmpty(bool* out) const;
};
DECOMP_OFFSET_ASSERT(Counted, m_count, 0x10);

// ---------------------------------------------------------------------------
// Three-int constructor.
// ---------------------------------------------------------------------------
struct ThreeInts {
    int m0;   // +0x00
    int m1;   // +0x04
    int m2;   // +0x08
    void set(int a, int b, int c);
};

// ---------------------------------------------------------------------------
// Third empty dynamic array.
// ---------------------------------------------------------------------------
struct DynArrayC {
    void* m_data;              // +0x00
    int m_size;                // +0x04
    int m_capacityAndFlags;    // +0x08
    DynArrayC();
};

// ---------------------------------------------------------------------------
// Word-copy loops (index form).
// ---------------------------------------------------------------------------
void __cdecl copyWords(int* dst, int count, const int* src);
void __cdecl copyWords2(int* dst, const int* src, int count);

// ---------------------------------------------------------------------------
// Plain 4-int record accessed through a pointer.
// ---------------------------------------------------------------------------
struct PlainFields {
    int m0;   // +0x00
    int m4;   // +0x04
    int m8;   // +0x08
    int mc;   // +0x0C
};
int __cdecl getField4(PlainFields* p);
int __cdecl getFieldC(PlainFields* p);
void __cdecl lessThan(PlainFields* p, bool* out);
PlainFields* __cdecl setField4(PlainFields* p, int v);

// ---------------------------------------------------------------------------
// Two more empty dynamic arrays.
// ---------------------------------------------------------------------------
struct DynArrayD {
    void* m_data;              // +0x00
    int m_size;                // +0x04
    int m_capacityAndFlags;    // +0x08
    DynArrayD();
};
struct DynArrayE {
    void* m_data;              // +0x00
    int m_size;                // +0x04
    int m_capacityAndFlags;    // +0x08
    DynArrayE();
};

// ---------------------------------------------------------------------------
// Single word at +4.
// ---------------------------------------------------------------------------
struct Field4B {
    int m_pad00;   // +0x00
    int m_value;   // +0x04
    void clear();
};

// ---------------------------------------------------------------------------
// Vtable-storing constructors with one unused argument.
// ---------------------------------------------------------------------------
struct VtblCtorB {
    virtual void vf();
    VtblCtorB(int arg);
};
struct VtblCtorC {
    virtual void vf();
    VtblCtorC(int arg);
};

// ---------------------------------------------------------------------------
// Capacity getters (& 0x3FFFFFFF), five more instantiations.
// ---------------------------------------------------------------------------
struct CapA {
    u8 m_pad[8];
    u32 m_capacityAndFlags;
    int getCapacity() const;
};
struct CapB {
    u8 m_pad[8];
    u32 m_capacityAndFlags;
    int getCapacity() const;
};
struct CapC {
    u8 m_pad[8];
    u32 m_capacityAndFlags;
    int getCapacity() const;
};
struct CapD {
    u8 m_pad[8];
    u32 m_capacityAndFlags;
    int getCapacity() const;
};
struct CapE {
    u8 m_pad[8];
    u32 m_capacityAndFlags;
    int getCapacity() const;
};

// ---------------------------------------------------------------------------
// More single-word clears at +4.
// ---------------------------------------------------------------------------
struct Field4C {
    int m_pad00;
    int m_value;
    void clear();
};
struct Field4D {
    int m_pad00;
    int m_value;
    void clear();
};
struct Field4E {
    int m_pad00;
    int m_value;
    void clear();
};

// ---------------------------------------------------------------------------
// Conditional destructor calls: the inline base destructor stores the vtable.
// ---------------------------------------------------------------------------
struct DtorBaseA {
    virtual void vf();
    ~DtorBaseA() {}
};
void __cdecl destroyA(DtorBaseA* p);

struct DtorBaseB {
    virtual void vf();
    ~DtorBaseB() {}
};
void __cdecl destroyB(DtorBaseB* p);

// ---------------------------------------------------------------------------
// One more float absolute value.
// ---------------------------------------------------------------------------
float __cdecl absFloatD(float x);

// ---------------------------------------------------------------------------
// One-argument constructor storing a word at +0.
// ---------------------------------------------------------------------------
struct CtorOne {
    int m_value;   // +0x00
    CtorOne(int v);
};
DECOMP_OFFSET_ASSERT(CtorOne, m_value, 0x00);

// ---------------------------------------------------------------------------
// Setter for a word at +0x288.
// ---------------------------------------------------------------------------
struct BigField {
    u8 m_pad[0x288];   // +0x000
    int m_value;       // +0x288
    void set(int v);
};
DECOMP_OFFSET_ASSERT(BigField, m_value, 0x288);

// ---------------------------------------------------------------------------
// 3x3 matrix (three 4-float columns).
// ---------------------------------------------------------------------------
struct Mat3 {
    Vec4 m_col0;   // +0x00
    Vec4 m_col1;   // +0x10
    Vec4 m_col2;   // +0x20
    void setDiagonal(const float* a, const float* b, const float* c);
    void setCol1Y(const float* p);
    void setCol2Z(const float* p);
};
DECOMP_SIZE_ASSERT(Mat3, 0x30);

// ---------------------------------------------------------------------------
// 4x4 matrix (four 4-float columns).
// ---------------------------------------------------------------------------
struct Mat4 {
    Vec4 m_col0;   // +0x00
    Vec4 m_col1;   // +0x10
    Vec4 m_col2;   // +0x20
    Vec4 m_col3;   // +0x30
};
DECOMP_SIZE_ASSERT(Mat4, 0x40);

// Reciprocal vector (1/component), two instantiations.
struct RecA {
    float x, y, z, w;
    void setReciprocal(const Vec4& v);
};
struct RecB {
    float x, y, z, w;
    void setReciprocal(const Vec4& v);
};

// ---------------------------------------------------------------------------
// Table of 0x10-byte entries at +0x128.
// ---------------------------------------------------------------------------
struct Entry {
    int f0;   // +0x00
    int f4;   // +0x04
    int f8;   // +0x08
    int fc;   // +0x0C
};
struct EntryTable {
    u8 m_pad[0x128];   // +0x000
    Entry m_entries[8];  // +0x128
    void set(int i, int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(EntryTable, m_entries, 0x128);

// ---------------------------------------------------------------------------
// More 4x4 float-grid indexing (second instantiation).
// ---------------------------------------------------------------------------
struct Float4x4GridB {
    float m[4][4];
    float* GetAt(int col, int row);
};

// ---------------------------------------------------------------------------
// Vector built from four float pointers.
// ---------------------------------------------------------------------------
struct Vec4FromPtrs {
    float x, y, z, w;
    void set4(const float* px, const float* py, const float* pz, const float* pw);
};

// ---------------------------------------------------------------------------
// Negated vector (second instantiation).
// ---------------------------------------------------------------------------
struct Vec4Neg {
    float x, y, z, w;
    void setNeg(const Vec4& v);
};

// ---------------------------------------------------------------------------
// Scalar product / sum helpers on the first float of a vector.
// ---------------------------------------------------------------------------
struct Vec4Ops {
    float x, y, z, w;
    float* addTo(float* out, const float* b) const;
    float* subFrom(float* out, const float* b) const;
    float* mulBy(float* out, const float* b) const;
    int lessF(const float* b) const;
    int greaterF(const float* b) const;
    void scale(const float* s, const float* v);
    void getW(float* out) const;
};
DECOMP_SIZE_ASSERT(Vec4Ops, 0x10);

// ---------------------------------------------------------------------------
// Negated vector (third instantiation).
// ---------------------------------------------------------------------------
struct Vec4NegB {
    float x, y, z, w;
    void setNeg(const Vec4& v);
};

// ---------------------------------------------------------------------------
// Global float constant.
// ---------------------------------------------------------------------------
extern "C" float g_EM_ConstFloat;  // 0x00bed080
void __cdecl getConstFloat(float* out);

}  // namespace exe_m
