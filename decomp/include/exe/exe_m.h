#pragma once

#include "decomp_macros.h"

#include <windows.h>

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

// ---------------------------------------------------------------------------
// Single-word field getters (each address keeps its own instantiation).
// ---------------------------------------------------------------------------
struct Field28 {
    u8 m_pad[0x28];
    int m_value;   // +0x28
    int get() const;
};
DECOMP_OFFSET_ASSERT(Field28, m_value, 0x28);

struct Field30 {
    u8 m_pad[0x30];
    int m_value;   // +0x30
    int get() const;
};
DECOMP_OFFSET_ASSERT(Field30, m_value, 0x30);

struct Field04A {
    u8 m_pad[0x04];
    int m_value;   // +0x04
    int get() const;
};
DECOMP_OFFSET_ASSERT(Field04A, m_value, 0x04);

struct Field10 {
    u8 m_pad[0x10];
    int m_value;   // +0x10
    int get() const;
};
DECOMP_OFFSET_ASSERT(Field10, m_value, 0x10);

struct Field04B {
    u8 m_pad[0x04];
    int m_value;   // +0x04
    int get() const;
};
DECOMP_OFFSET_ASSERT(Field04B, m_value, 0x04);

struct Field04C {
    u8 m_pad[0x04];
    int m_value;   // +0x04
    int get() const;
};
DECOMP_OFFSET_ASSERT(Field04C, m_value, 0x04);

struct Field04D {
    u8 m_pad[0x04];
    int m_value;   // +0x04
    int get() const;
};
DECOMP_OFFSET_ASSERT(Field04D, m_value, 0x04);

// Same read, but the caller also passes one stack argument (`ret 4`).
struct Field60Arg {
    u8 m_pad[0x60];
    int m_value;   // +0x60
    int get(int arg) const;
};
DECOMP_OFFSET_ASSERT(Field60Arg, m_value, 0x60);

// Address of the word at +0x10.
struct FieldAddr10 {
    u8 m_pad[0x10];
    int m_value;   // +0x10
    int* get();
};
DECOMP_OFFSET_ASSERT(FieldAddr10, m_value, 0x10);

// ---------------------------------------------------------------------------
// Byte / float cells.
// ---------------------------------------------------------------------------
struct ByteCell {
    u8 m_value;   // +0x00
    int get() const;
};
DECOMP_OFFSET_ASSERT(ByteCell, m_value, 0x00);

struct FloatCell {
    float m_value;   // +0x00
    void clear();
};
DECOMP_OFFSET_ASSERT(FloatCell, m_value, 0x00);

// ---------------------------------------------------------------------------
// Chained getters: pointer at +0x18, then a word inside the pointee.
// ---------------------------------------------------------------------------
struct ChainInner {
    u8 m_pad[0x2C];
    int m_2c;   // +0x2C
    int m_30;   // +0x30
};
DECOMP_OFFSET_ASSERT(ChainInner, m_2c, 0x2C);
DECOMP_OFFSET_ASSERT(ChainInner, m_30, 0x30);

struct ChainA {
    u8 m_pad[0x18];
    ChainInner* m_inner;   // +0x18
    int get30() const;
};
DECOMP_OFFSET_ASSERT(ChainA, m_inner, 0x18);

struct ChainB {
    u8 m_pad[0x18];
    ChainInner* m_inner;   // +0x18
    int get2c() const;
};
DECOMP_OFFSET_ASSERT(ChainB, m_inner, 0x18);

// ---------------------------------------------------------------------------
// Constant getters.
// ---------------------------------------------------------------------------
struct ConstantOne {
    int get();
};

// ---------------------------------------------------------------------------
// Manager singleton getter.
// ---------------------------------------------------------------------------
MemMgr* __cdecl getMemMgr();

// Object whose init() stores the address of a global into its first word.
struct PtrHolderA {
    void* m_ptr;   // +0x00
    void init();
};
DECOMP_OFFSET_ASSERT(PtrHolderA, m_ptr, 0x00);

// ---------------------------------------------------------------------------
// Second-argument forwarders: `mov eax, [esp+8]; ret`.
// ---------------------------------------------------------------------------
int __cdecl secondA(int a, int b);
int __cdecl secondB(int a, int b);
int __cdecl secondC(int a, int b);
int __cdecl secondD(int a, int b);
int __cdecl secondE(int a, int b);
int __cdecl secondF(int a, int b);
int __cdecl secondG(int a, int b);
int __cdecl secondH(int a, int b);
int __cdecl secondI(int a, int b);
int __cdecl secondJ(int a, int b);
int __cdecl secondK(int a, int b);
int __cdecl secondL(int a, int b);
int __cdecl secondM(int a, int b);
int __cdecl secondN(int a, int b);
int __cdecl secondO(int a, int b);
int __cdecl secondP(int a, int b);

// ---------------------------------------------------------------------------
// Methods that return `this` while ignoring one stack argument
// (`mov eax, ecx; ret 4`).
// ---------------------------------------------------------------------------
struct RetSelf {
    RetSelf* getA(int arg);
    RetSelf* getB(int arg);
    RetSelf* getC(int arg);
    RetSelf* getD(int arg);
    RetSelf* getE(int arg);
    RetSelf* getF(int arg);
    RetSelf* getG(int arg);
    RetSelf* getH(int arg);
    RetSelf* getI(int arg);
    RetSelf* getJ(int arg);
    RetSelf* getK(int arg);
    RetSelf* getL(int arg);
    RetSelf* getM(int arg);
    RetSelf* getN(int arg);
    RetSelf* getO(int arg);
};

// ---------------------------------------------------------------------------
// Wrappers around a null-checked call to an out-of-line method.  The callee
// lives at 0x00595930 (also claimed above); the interface stays opaque here.
// ---------------------------------------------------------------------------
struct OpaqueCall {
    void invoke(int arg);
};
void __cdecl releaseA(OpaqueCall* p, int arg);
void __cdecl releaseB(OpaqueCall* p, int arg);

// Same shape, returning `this` from a member method.
struct OpaqueTarget {
    void call(int arg);
};
struct RetSelf2 {
    RetSelf2* methodA(int arg);
    RetSelf2* methodB(int arg);
};

// ---------------------------------------------------------------------------
// Words at +0x5C / +0x60 / +0x64.
// ---------------------------------------------------------------------------
struct Field5C {
    u8 m_pad[0x5C];
    int m_value;   // +0x5C
    int get() const;
    void set(int v);
};
DECOMP_OFFSET_ASSERT(Field5C, m_value, 0x5C);

struct Field60 {
    u8 m_pad[0x60];
    int m_value;   // +0x60
    int get() const;
};
DECOMP_OFFSET_ASSERT(Field60, m_value, 0x60);

struct Field64 {
    u8 m_pad[0x64];
    int m_value;   // +0x64
    int get() const;
};
DECOMP_OFFSET_ASSERT(Field64, m_value, 0x64);

// ---------------------------------------------------------------------------
// Virtual call with a constant argument, four instantiations.
// ---------------------------------------------------------------------------
struct VtblBase {
    virtual void vf(int);
};
void __cdecl callVirtualA(VtblBase* p);
void __cdecl callVirtualB(VtblBase* p);
void __cdecl callVirtualC(VtblBase* p);
void __cdecl callVirtualD(VtblBase* p);

// ---------------------------------------------------------------------------
// TLS slot holder: the word at +0 is the slot index.
// ---------------------------------------------------------------------------
struct TlsSlot {
    unsigned long m_index;   // +0x00
    void freeA();
    void freeB();
    void freeC();
    void* getA() const;
    void* getB() const;
    TlsSlot* initA();
    TlsSlot* initB();
    TlsSlot* initC();
    void setA(void* value);
    void setB(void* value);
    void setC(void* value);
};
DECOMP_OFFSET_ASSERT(TlsSlot, m_index, 0x00);

// ---------------------------------------------------------------------------
// Return-`this` method around an opaque out-of-line call (no arguments).
// ---------------------------------------------------------------------------
struct OpaqueTarget2 {
    void call();
};
struct RetSelf3 {
    RetSelf3* method(int arg);
};

// ---------------------------------------------------------------------------
// Lock-guarded getter: `this` is the CRITICAL_SECTION, the word follows it.
// ---------------------------------------------------------------------------
struct CritLock {
    CRITICAL_SECTION m_cs;   // +0x00
    int m_value;             // +0x18
    int get(int arg);
};
DECOMP_OFFSET_ASSERT(CritLock, m_value, 0x18);

// ---------------------------------------------------------------------------
// Flag-word release: call the helper with the masked value unless it is zero.
// ---------------------------------------------------------------------------
struct FlagRelease {
    int m_flags;   // +0x00
    int release();
};
DECOMP_OFFSET_ASSERT(FlagRelease, m_flags, 0x00);

// ---------------------------------------------------------------------------
// Two-argument stdcall forwarder.
// ---------------------------------------------------------------------------
void __stdcall forwardTwo(int a, int b);

// ---------------------------------------------------------------------------
// Float wrappers over the CRT x87 helpers.
// ---------------------------------------------------------------------------
float __cdecl sqrtA(float x);
float __cdecl sqrtB(float x);
float __cdecl sinA(float x);
float __cdecl cosA(float x);

// Process-wide TLS index used by the setter at 0x005950f0.
extern "C" unsigned long g_EM_TlsIndex;   // 0x00cba834
void __cdecl setGlobalTls(void* value);

// ---------------------------------------------------------------------------
// TLS-resident object: fetch it, then dispatch through the pointer at +0x2C.
// ---------------------------------------------------------------------------
struct DispatchVtbl {
    virtual void slot0();
    virtual void slot1(int arg);
};
struct TlsDispatch {
    u8 m_pad[0x2C];
    DispatchVtbl* m_dispatch;   // +0x2C
};
void __cdecl tlsCallA(int arg);
void __cdecl tlsCallB(int arg);

// ---------------------------------------------------------------------------
// Doubling getter.
// ---------------------------------------------------------------------------
struct ScaledValue {
    int m_pad;     // +0x00
    int m_value;   // +0x04
    int get() const;
};
DECOMP_OFFSET_ASSERT(ScaledValue, m_value, 0x04);

// ---------------------------------------------------------------------------
// Reciprocal square root.
// ---------------------------------------------------------------------------
float __cdecl rsqrtA(float x);
float __cdecl rsqrtB(float x);

// ---------------------------------------------------------------------------
// Reference-counted release: decrement the 16-bit count and dispatch when it
// reaches zero.
// ---------------------------------------------------------------------------
struct RefCounted {
    virtual void destroy(int flags);
    u16 m_flag;    // +0x04
    s16 m_count;   // +0x06
    void release();
};
DECOMP_OFFSET_ASSERT(RefCounted, m_flag, 0x04);
DECOMP_OFFSET_ASSERT(RefCounted, m_count, 0x06);

// ---------------------------------------------------------------------------
// Objects that stamp a global address at +0 and then initialise an embedded
// subobject.  The subobject method stays opaque so the call is preserved.
// ---------------------------------------------------------------------------
struct SubInit {
    SubInit* getA(int arg);
    SubInit* getA(struct Z4 arg);
};
struct Z4 { int v; };

struct CtorObj8 {
    void* m_ptr;     // +0x00
    int m_pad04;     // +0x04
    SubInit m_sub;   // +0x08
    CtorObj8* init(int arg);
};
DECOMP_OFFSET_ASSERT(CtorObj8, m_sub, 0x08);

struct Pad60 {
    int w0, w1, w2, w3, w4, w5, w6, w7, w8, w9, w10, w11;
    int w12, w13, w14, w15, w16, w17, w18, w19, w20, w21, w22, w23;
};
struct CtorObj64 {
    void* m_ptr;     // +0x00
    Pad60 m_pad;     // +0x04
    SubInit m_sub;   // +0x64
    CtorObj64* init(int arg);
};
DECOMP_OFFSET_ASSERT(CtorObj64, m_sub, 0x64);

void __cdecl destroyObj8(CtorObj8* p, int arg);
void __cdecl destroyObj64(CtorObj64* p, int arg);

// ---------------------------------------------------------------------------
// Object initialised through an opaque base call, then four words cleared.
// ---------------------------------------------------------------------------
struct OpaqueInit {
    void init(int flags);
};
struct BigObj {
    u8 m_pad[0x28];
    int m_28;   // +0x28
    int m_2c;   // +0x2C
    int m_30;   // +0x30
    int m_34;   // +0x34
    BigObj* ctor();
};
DECOMP_OFFSET_ASSERT(BigObj, m_28, 0x28);
DECOMP_OFFSET_ASSERT(BigObj, m_34, 0x34);

// ---------------------------------------------------------------------------
// TLS dispatch, richer shapes: a 16-bit flag at +4 of the argument, and a
// returned object whose +4 word is written back.
// ---------------------------------------------------------------------------
struct SomeObj {
    u8 m_pad[4];
    u16 m_flag;   // +0x04
};
DECOMP_OFFSET_ASSERT(SomeObj, m_flag, 0x04);

struct DispatchRet {
    u8 m_pad[4];
    u16 m_flag;   // +0x04
};
DECOMP_OFFSET_ASSERT(DispatchRet, m_flag, 0x04);

struct DispatchVtbl2 {
    virtual void slot0();
    virtual DispatchRet* slot1(int v);
    virtual void slot2(SomeObj* obj, int flag);
};

struct TlsDispatch2 {
    u8 m_pad[0x2C];
    DispatchVtbl2* m_dispatch;   // +0x2C
};

void __cdecl tlsStoreA(int v);
void __cdecl tlsCallC(SomeObj* p);
void __cdecl tlsCallD(SomeObj* p);
void __cdecl tlsCallE(SomeObj* p);
void __cdecl tlsCallF(SomeObj* p);
void __cdecl tlsCallG(SomeObj* p);
void __cdecl tlsCallH(SomeObj* p);
void __cdecl tlsCallI(SomeObj* p);
void __cdecl tlsCallJ(SomeObj* p);
void __cdecl tlsCallK(SomeObj* p);
void __cdecl tlsCallL(SomeObj* p);
void __cdecl tlsCallM(SomeObj* p);
void __cdecl tlsCallN(SomeObj* p);
void __cdecl tlsCallO(SomeObj* p);
void __cdecl tlsCallP(SomeObj* p);
void __cdecl tlsShiftA(SomeObj* obj, int flags);
void __cdecl tlsShiftB(int flags);
void __cdecl tlsCallQ(SomeObj* p);

// Holder whose two words are forwarded to the TLS dispatch.
struct DispatchHolder {
    SomeObj* m_obj;   // +0x00
    int m_flags;      // +0x04
    void dispatchA();
    void dispatchB();
};
DECOMP_OFFSET_ASSERT(DispatchHolder, m_obj, 0x00);
DECOMP_OFFSET_ASSERT(DispatchHolder, m_flags, 0x04);

// Lock guard: count at +0xC, critical section at +0x1C.
struct LockGuard {
    u8 m_pad[0x0C];
    int m_count;             // +0x0C
    u8 m_gap[0x0C];
    CRITICAL_SECTION m_cs;   // +0x1C
    void unlock();
};
DECOMP_OFFSET_ASSERT(LockGuard, m_count, 0x0C);
DECOMP_OFFSET_ASSERT(LockGuard, m_cs, 0x1C);
extern "C" unsigned long g_EM_TlsIndex2;   // 0x00cba83c

// ---------------------------------------------------------------------------
// Container with 26 elements of 0x14 bytes at +0x2C, destroyed backwards.
// ---------------------------------------------------------------------------
struct Element20 {
    u8 m_bytes[0x14];
    void destroy();
};
struct ElementContainer {
    u8 m_pad[0x40];
    Element20 m_elements[26];   // +0x40 .. +0x234
    u8 m_tail[0x14];            // +0x234
    void destroyAll();
};
DECOMP_OFFSET_ASSERT(ElementContainer, m_elements, 0x40);

struct OpaqueRef {
    void release();
};

// ---------------------------------------------------------------------------
// Manager singleton store with release of the previous value.
// ---------------------------------------------------------------------------
void __cdecl setMemMgr(MemMgr* p);

// Two global holders released through their first virtual slot.
extern "C" void* g_EM_HolderA;   // 0x00cc02c4
extern "C" void* g_EM_HolderB;   // 0x00cc02c0
void __cdecl releaseHolders();

// ---------------------------------------------------------------------------
// Allocator interface: free() is the fifth virtual slot (offset 0x10).
// ---------------------------------------------------------------------------
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void free(void* data, int size);
};

// 12-byte element vector.
struct Vec12 {
    Elem12* m_data;            // +0x00
    int m_size;                // +0x04
    int m_capacityAndFlags;    // +0x08
    Elem12* push(const Elem12& value);
};
DECOMP_OFFSET_ASSERT(Vec12, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Vec12, m_capacityAndFlags, 0x08);

// Array destroy via an explicit allocator / via the global allocator.
struct DynArrX {
    void* m_data;             // +0x00
    int m_size;               // +0x04
    int m_capacityAndFlags;   // +0x08
    void destroy(Allocator* alloc);
};
DECOMP_OFFSET_ASSERT(DynArrX, m_size, 0x04);
DECOMP_OFFSET_ASSERT(DynArrX, m_capacityAndFlags, 0x08);

struct DynArrY {
    void* m_data;             // +0x00
    int m_size;               // +0x04
    int m_capacityAndFlags;   // +0x08
    void destroy();
};
DECOMP_OFFSET_ASSERT(DynArrY, m_size, 0x04);
DECOMP_OFFSET_ASSERT(DynArrY, m_capacityAndFlags, 0x08);

extern "C" Allocator g_Alloc;   // 0x00c9d034

// ---------------------------------------------------------------------------
// Self-returning methods that first run an opaque base call.
// ---------------------------------------------------------------------------
struct OpaqueBase {
    void base();
};
struct SelfDispatch {
    void* m_ptr;   // +0x00
    u16 m_flag;    // +0x04
    SelfDispatch* methodA(int flags);
    SelfDispatch* methodB(int flags);
    SelfDispatch* methodC(int flags);
    SelfDispatch* methodD(int flags);
};
struct OpaqueBase2 {
    void init();
};
DECOMP_OFFSET_ASSERT(SelfDispatch, m_flag, 0x04);

// ---------------------------------------------------------------------------
// Object holding a critical section at +0x1C, torn down in its destructor.
// ---------------------------------------------------------------------------
struct CritObj {
    void* m_vtbl;            // +0x00
    u8 m_pad[0x18];
    CRITICAL_SECTION m_cs;   // +0x1C
    ~CritObj();
};
DECOMP_OFFSET_ASSERT(CritObj, m_cs, 0x1C);

// ---------------------------------------------------------------------------
// Freeing a payload through its 16-byte allocation header.
// ---------------------------------------------------------------------------
struct FreeHeader {
    void* m_pool;   // +0x00
    int m_4;        // +0x04
    int m_8;        // +0x08
    int m_c;        // +0x0C
};
DECOMP_SIZE_ASSERT(FreeHeader, 0x10);

struct AllocVtblA {
    virtual void s0();
    virtual void s1();
    virtual void free2(void* header, int size);
};
struct AllocVtblB {
    virtual void s0();
    virtual void s1();
    virtual void free2(int b, int a);
};
void __cdecl freePayloadA(AllocVtblA* alloc, void* payload);
void __cdecl freePayloadB(AllocVtblB* alloc, void* payload);

}  // namespace exe_m
