#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x009c0000..0x009dffff leaf helpers (unit exe/exe_au).
//
// The 0x009c range is a dense block of small, non-virtual class methods and
// free helpers. x87 floats dominate (no SSE2 anywhere in the range), so the
// unit omits /arch:SSE2 and keeps /fp:precise.
//
// Several VAs hold byte-identical bodies (this+offset accessors, trivial
// get/set/return-this triples). /OPT:ICF did not fold them in the retail
// image, so each VA gets its own class with the same layout, exactly like the
// Arr4A..Arr4E family in exe_e.
// ---------------------------------------------------------------------------

namespace exe_au {

// ---------------------------------------------------------------------------
// Vec3 at +0x00: component-wise add / subtract of another Vec3.
// ---------------------------------------------------------------------------
struct Vec3At0 {
    float m_x;              // +0x00
    float m_y;              // +0x04
    float m_z;              // +0x08
    void Add(const Vec3At0* other);
    void Sub(const Vec3At0* other);
};
DECOMP_OFFSET_ASSERT(Vec3At0, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Vec3At0, m_y, 0x04);
DECOMP_OFFSET_ASSERT(Vec3At0, m_z, 0x08);

// ---------------------------------------------------------------------------
// Address-of-inline-buffer accessors: return this + N (lea, no load).
// ---------------------------------------------------------------------------
struct Obj10 {
    u8 m_pad00[0x10];       // +0x00..+0x0f
    u8 m_data[1];           // +0x10
    u8* Data();
};
DECOMP_OFFSET_ASSERT(Obj10, m_data, 0x10);

struct Obj0C {
    u8 m_pad00[0x0c];       // +0x00..+0x0b
    u8 m_data[1];           // +0x0c
    u8* Data();
};
DECOMP_OFFSET_ASSERT(Obj0C, m_data, 0x0c);

struct Obj60 {
    u8 m_pad00[0x60];       // +0x00..+0x5f
    u8 m_data[1];           // +0x60
    u8* Data();
};
DECOMP_OFFSET_ASSERT(Obj60, m_data, 0x60);

// ---------------------------------------------------------------------------
// 2-bit packed field: (m_bits >> (index * 2)) & 3.
// ---------------------------------------------------------------------------
struct BitsAt0 {
    u8 m_bits;              // +0x00
    u32 GetBits(int index) const;
};
DECOMP_OFFSET_ASSERT(BitsAt0, m_bits, 0x00);

// ---------------------------------------------------------------------------
// Single-float accessors at +0x1c (two distinct VAs, same layout).
// ---------------------------------------------------------------------------
struct Float1C_A {
    u8 m_pad00[0x1c];       // +0x00..+0x1b
    float m_value;          // +0x1c
    float Get() const;
};
DECOMP_OFFSET_ASSERT(Float1C_A, m_value, 0x1c);

struct Float1C_B {
    u8 m_pad00[0x1c];       // +0x00..+0x1b
    float m_value;          // +0x1c
    float Get() const;
};
DECOMP_OFFSET_ASSERT(Float1C_B, m_value, 0x1c);

// ---------------------------------------------------------------------------
// Indexed offsets over a 16-bit element count: count * 128 + index.
// ---------------------------------------------------------------------------
struct Word4 {
    u8 m_pad00[0x04];       // +0x00..+0x03
    u16 m_count;            // +0x04
    s32 Offset(s32 index) const;
};
DECOMP_OFFSET_ASSERT(Word4, m_count, 0x04);

struct Word6 {
    u8 m_pad00[0x06];       // +0x00..+0x05
    u16 m_count;            // +0x06
    s32 Offset(s32 index) const;
};
DECOMP_OFFSET_ASSERT(Word6, m_count, 0x06);

// ---------------------------------------------------------------------------
// Strided inline arrays: element() = m_data + count * Stride.
// ---------------------------------------------------------------------------
struct Mesh48 {
    u8 m_pad00[0x04];       // +0x00..+0x03
    u16 m_count;            // +0x04
    u8 m_pad06[0x1a];       // +0x06..+0x1f
    u8 m_data[1];           // +0x20
    u8* Element();
};
DECOMP_OFFSET_ASSERT(Mesh48, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Mesh48, m_data, 0x20);

struct Mesh60 {
    u8 m_pad00[0x04];       // +0x00..+0x03
    u16 m_count;            // +0x04
    u8 m_pad06[0x1a];       // +0x06..+0x1f
    u8 m_data[1];           // +0x20
    u8* Element();
};
DECOMP_OFFSET_ASSERT(Mesh60, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Mesh60, m_data, 0x20);

struct Mesh64 {
    u8 m_pad00[0x04];       // +0x00..+0x03
    u16 m_count;            // +0x04
    u8 m_pad06[0x1e];       // +0x06..+0x23
    u8 m_data[1];           // +0x24
    u8* Element();
};
DECOMP_OFFSET_ASSERT(Mesh64, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Mesh64, m_data, 0x24);

// ---------------------------------------------------------------------------
// Eight consecutive floats: zero-fill and component-wise difference.
// ---------------------------------------------------------------------------
struct Floats8 {
    float m_value[8];       // +0x00..+0x1f
    void SetZero();
};

struct Vec8Diff {
    float m_value[8];       // +0x00..+0x1f
    void Sub(const float* a, const float* b);
};

// ---------------------------------------------------------------------------
// Byte-valued slots: raw (unsigned) view, signed view, and predicate stores.
// ---------------------------------------------------------------------------
struct ByteSlotA {
    u8 m_value;             // +0x00
    int Get() const;
    u8* CompareEq(u8* out, u8 value) const;
};
DECOMP_OFFSET_ASSERT(ByteSlotA, m_value, 0x00);

struct ByteSlotB {
    s8 m_value;             // +0x00
    int Get() const;
    s8* CompareNe(s8* out, s8 value) const;
};
DECOMP_OFFSET_ASSERT(ByteSlotB, m_value, 0x00);

// ---------------------------------------------------------------------------
// int slots at +0x00: get / set / return-this triples. Identical bodies at
// several VAs (not ICF-folded), one class per VA group.
// ---------------------------------------------------------------------------
struct SlotA {
    s32 m_value;            // +0x00
    void Set(s32 value);
    s32 Get() const;
    SlotA* Self();
};
DECOMP_OFFSET_ASSERT(SlotA, m_value, 0x00);

struct SlotB {
    s32 m_value;            // +0x00
    void Set(s32 value);
    s32 Get() const;
    SlotB* Self();
};
DECOMP_OFFSET_ASSERT(SlotB, m_value, 0x00);

struct SlotC {
    s32 m_value;            // +0x00
    void Set(s32 value);
    s32 Get() const;
    SlotC* Self();
};
DECOMP_OFFSET_ASSERT(SlotC, m_value, 0x00);

struct SlotD {
    s32 m_value;            // +0x00
    void Set(s32 value);
    SlotD* Self();
};
DECOMP_OFFSET_ASSERT(SlotD, m_value, 0x00);

struct SlotE {
    s32 m_value;            // +0x00
    void Set(s32 value);
    s32 Get() const;
    SlotE* Self();
};
DECOMP_OFFSET_ASSERT(SlotE, m_value, 0x00);

struct SlotF {
    s32 m_value;            // +0x00
    void Set(s32 value);
    s32 Get() const;
    SlotF* Self();
};
DECOMP_OFFSET_ASSERT(SlotF, m_value, 0x00);

struct SlotG {
    s32 m_value;            // +0x00
    void Set(s32 value);
    s32 Get() const;
};
DECOMP_OFFSET_ASSERT(SlotG, m_value, 0x00);


// ---------------------------------------------------------------------------
// Swizzle copies from a 4-float source into this 4-float slot. The source
// order differs per VA; the compiler hoists the source loads because this and
// the source may alias.
// ---------------------------------------------------------------------------
struct SwzA {
    float m_x;              // +0x00
    float m_y;              // +0x04
    float m_z;              // +0x08
    float m_w;              // +0x0c
    void Set(const float* v);
};
DECOMP_OFFSET_ASSERT(SwzA, m_x, 0x00);
DECOMP_OFFSET_ASSERT(SwzA, m_y, 0x04);
DECOMP_OFFSET_ASSERT(SwzA, m_z, 0x08);
DECOMP_OFFSET_ASSERT(SwzA, m_w, 0x0c);

struct SwzB {
    float m_x;              // +0x00
    float m_y;              // +0x04
    float m_z;              // +0x08
    float m_w;              // +0x0c
    void Set(const float* v);
};
DECOMP_OFFSET_ASSERT(SwzB, m_x, 0x00);
DECOMP_OFFSET_ASSERT(SwzB, m_y, 0x04);
DECOMP_OFFSET_ASSERT(SwzB, m_z, 0x08);
DECOMP_OFFSET_ASSERT(SwzB, m_w, 0x0c);

struct SwzC {
    float m_x;              // +0x00
    float m_y;              // +0x04
    float m_z;              // +0x08
    float m_w;              // +0x0c
    void Set(const float* v);
};
DECOMP_OFFSET_ASSERT(SwzC, m_x, 0x00);
DECOMP_OFFSET_ASSERT(SwzC, m_y, 0x04);
DECOMP_OFFSET_ASSERT(SwzC, m_z, 0x08);
DECOMP_OFFSET_ASSERT(SwzC, m_w, 0x0c);

struct SwzD {
    float m_x;              // +0x00
    float m_y;              // +0x04
    float m_z;              // +0x08
    float m_w;              // +0x0c
    void Set(const float* v);
};
DECOMP_OFFSET_ASSERT(SwzD, m_x, 0x00);
DECOMP_OFFSET_ASSERT(SwzD, m_y, 0x04);
DECOMP_OFFSET_ASSERT(SwzD, m_z, 0x08);
DECOMP_OFFSET_ASSERT(SwzD, m_w, 0x0c);

// ---------------------------------------------------------------------------
// Single-float store-to-out accessors at +0x0c / +0x1c / +0x2c (several
// distinct VAs per offset; one class each, same layout).
// ---------------------------------------------------------------------------
struct Float0C_A {
    u8 m_pad00[0x0c];       // +0x00..+0x0b
    float m_value;          // +0x0c
    void Get(float* out) const;
};
DECOMP_OFFSET_ASSERT(Float0C_A, m_value, 0x0c);

struct Float0C_B {
    u8 m_pad00[0x0c];       // +0x00..+0x0b
    float m_value;          // +0x0c
    void Get(float* out) const;
};
DECOMP_OFFSET_ASSERT(Float0C_B, m_value, 0x0c);

struct Float0C_C {
    u8 m_pad00[0x0c];       // +0x00..+0x0b
    float m_value;          // +0x0c
    void Get(float* out) const;
};
DECOMP_OFFSET_ASSERT(Float0C_C, m_value, 0x0c);

struct Float1C_C {
    u8 m_pad00[0x1c];       // +0x00..+0x1b
    float m_value;          // +0x1c
    void Get(float* out) const;
};
DECOMP_OFFSET_ASSERT(Float1C_C, m_value, 0x1c);

struct Float1C_D {
    u8 m_pad00[0x1c];       // +0x00..+0x1b
    float m_value;          // +0x1c
    void Get(float* out) const;
};
DECOMP_OFFSET_ASSERT(Float1C_D, m_value, 0x1c);

struct Float2C_A {
    u8 m_pad00[0x2c];       // +0x00..+0x2b
    float m_value;          // +0x2c
    void Get(float* out) const;
};
DECOMP_OFFSET_ASSERT(Float2C_A, m_value, 0x2c);

struct Float2C_B {
    u8 m_pad00[0x2c];       // +0x00..+0x2b
    float m_value;          // +0x2c
    void Get(float* out) const;
};
DECOMP_OFFSET_ASSERT(Float2C_B, m_value, 0x2c);

struct Float30 {
    u8 m_pad00[0x30];       // +0x00..+0x2f
    float m_value;          // +0x30
    void Get(float* out) const;
};
DECOMP_OFFSET_ASSERT(Float30, m_value, 0x30);

struct Float34 {
    u8 m_pad00[0x34];       // +0x00..+0x33
    float m_value;          // +0x34
    void Get(float* out) const;
};
DECOMP_OFFSET_ASSERT(Float34, m_value, 0x34);

struct Float38 {
    u8 m_pad00[0x38];       // +0x00..+0x37
    float m_value;          // +0x38
    void Get(float* out) const;
};
DECOMP_OFFSET_ASSERT(Float38, m_value, 0x38);

struct Float3C {
    u8 m_pad00[0x3c];       // +0x00..+0x3b
    float m_value;          // +0x3c
    void Get(float* out) const;
};
DECOMP_OFFSET_ASSERT(Float3C, m_value, 0x3c);

// ---------------------------------------------------------------------------
// More strided inline arrays (same shape as Mesh48): element() = data + n*S.
// ---------------------------------------------------------------------------
struct Mesh144 {
    u8 m_pad00[0x04];       // +0x00..+0x03
    u16 m_count;            // +0x04
    u8 m_pad06[0x1a];       // +0x06..+0x1f
    u8 m_data[1];           // +0x20
    u8* Element();
};
DECOMP_OFFSET_ASSERT(Mesh144, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Mesh144, m_data, 0x20);

struct Mesh288 {
    u8 m_pad00[0x04];       // +0x00..+0x03
    u16 m_count;            // +0x04
    u8 m_pad06[0x1a];       // +0x06..+0x1f
    u8 m_data[1];           // +0x20
    u8* Element();
};
DECOMP_OFFSET_ASSERT(Mesh288, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Mesh288, m_data, 0x20);

struct Mesh304 {
    u8 m_pad00[0x04];       // +0x00..+0x03
    u16 m_count;            // +0x04
    u8 m_pad06[0x2a];       // +0x06..+0x2f
    u8 m_data[1];           // +0x30
    u8* Element();
};
DECOMP_OFFSET_ASSERT(Mesh304, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Mesh304, m_data, 0x30);

struct Mesh240 {
    u8 m_pad00[0x04];       // +0x00..+0x03
    u16 m_count;            // +0x04
    u8 m_pad06[0x1a];       // +0x06..+0x1f
    u8 m_data[1];           // +0x20
    u8* Element();
};
DECOMP_OFFSET_ASSERT(Mesh240, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Mesh240, m_data, 0x20);

struct Mesh1200 {
    u8 m_pad00[0x04];       // +0x00..+0x03
    u16 m_count;            // +0x04
    u8 m_pad06[0x1a];       // +0x06..+0x1f
    u8 m_data[1];           // +0x20
    u8* Element();
};
DECOMP_OFFSET_ASSERT(Mesh1200, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Mesh1200, m_data, 0x20);

struct Mesh1232 {
    u8 m_pad00[0x04];       // +0x00..+0x03
    u16 m_count;            // +0x04
    u8 m_pad06[0x3a];       // +0x06..+0x3f
    u8 m_data[1];           // +0x40
    u8* Element();
};
DECOMP_OFFSET_ASSERT(Mesh1232, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Mesh1232, m_data, 0x40);

struct Mesh1264 {
    u8 m_pad00[0x04];       // +0x00..+0x03
    u16 m_count;            // +0x04
    u8 m_pad06[0x3a];       // +0x06..+0x3f
    u8 m_data[1];           // +0x40
    u8* Element();
};
DECOMP_OFFSET_ASSERT(Mesh1264, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Mesh1264, m_data, 0x40);

struct Mesh1268 {
    u8 m_pad00[0x04];       // +0x00..+0x03
    u16 m_count;            // +0x04
    u8 m_pad06[0x3e];       // +0x06..+0x43
    u8 m_data[1];           // +0x44
    u8* Element();
};
DECOMP_OFFSET_ASSERT(Mesh1268, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Mesh1268, m_data, 0x44);

// ---------------------------------------------------------------------------
// int slot whose setter returns the object (mov eax,ecx setter shape).
// ---------------------------------------------------------------------------
struct SlotRet {
    s32 m_value;            // +0x00
    SlotRet* Set(s32 value);
};
DECOMP_OFFSET_ASSERT(SlotRet, m_value, 0x00);

// ---------------------------------------------------------------------------
// int slot at +0x00 with an index parameter: m_value + index.
// ---------------------------------------------------------------------------
struct SlotIndexed {
    s32 m_value;            // +0x00
    s32 Offset(s32 index) const;
};
DECOMP_OFFSET_ASSERT(SlotIndexed, m_value, 0x00);

// ---------------------------------------------------------------------------
// 3x4 float matrix at +0x00..+0x2f. AddDiag adds a scalar to the main
// diagonal (row-major indices 0, 5, 10) and zero to every other element.
// ---------------------------------------------------------------------------
struct Mat34 {
    float m[12];            // +0x00..+0x2f
    void AddDiag(const float* p);
};

// ---------------------------------------------------------------------------
// 4x4 float matrix at +0x00..+0x3f (rows of four floats).
// ---------------------------------------------------------------------------
struct Mat44 {
    float m[16];            // +0x00..+0x3f
};

// ---------------------------------------------------------------------------
// Return-this stubs (no field touched): 0x009c5d70, 0x009c5fb0, 0x009ccc00.
// ---------------------------------------------------------------------------
struct SlotH {
    SlotH* Self();
};

struct SlotI {
    SlotI* Self();
};

struct SlotJ {
    SlotJ* Self();
};

// ---------------------------------------------------------------------------
// Contact constraint data and rigid-body motion state used by the wheel /
// suspension solver around 0x009caf80..0x009cfed0. Four 16-byte float vectors
// followed by one scalar threshold (0x44 bytes total).
// ---------------------------------------------------------------------------
struct SolverContact {
    float m_a[4];           // +0x00..+0x0f
    float m_b[4];           // +0x10..+0x1f
    float m_c[4];           // +0x20..+0x2f
    float m_d[4];           // +0x30..+0x3f
    float m_limit;          // +0x40
};
DECOMP_OFFSET_ASSERT(SolverContact, m_a, 0x00);
DECOMP_OFFSET_ASSERT(SolverContact, m_b, 0x10);
DECOMP_OFFSET_ASSERT(SolverContact, m_c, 0x20);
DECOMP_OFFSET_ASSERT(SolverContact, m_d, 0x30);
DECOMP_OFFSET_ASSERT(SolverContact, m_limit, 0x40);
DECOMP_SIZE_ASSERT(SolverContact, 0x44);

struct SolverBody {
    u8 m_pad00[0x10];       // +0x00..+0x0f
    float m_vel[3];         // +0x10..+0x1b
    u8 m_pad1c[0x04];       // +0x1c..+0x1f
    float m_ang[3];         // +0x20..+0x2b
    u8 m_pad2c[0x04];       // +0x2c..+0x2f
    float m_basis[3];       // +0x30..+0x3b
    float m_basisW;         // +0x3c
    float m_rot[3][4];      // +0x40..+0x6f
};
DECOMP_OFFSET_ASSERT(SolverBody, m_vel, 0x10);
DECOMP_OFFSET_ASSERT(SolverBody, m_ang, 0x20);
DECOMP_OFFSET_ASSERT(SolverBody, m_basis, 0x30);
DECOMP_OFFSET_ASSERT(SolverBody, m_basisW, 0x3c);
DECOMP_OFFSET_ASSERT(SolverBody, m_rot, 0x40);

// Rigid-body inertia / world-transform block used by the impulse-projection
// family at 0x009c6d80 and 0x009c70d0: three 16-byte vector rows at +0x10,
// +0x20 and +0x40..+0x5c.
struct Rot60 {
    u8 m_pad00[0x10];       // +0x00..+0x0f
    float m_row0[3];        // +0x10..+0x1b
    u8 m_pad1c[0x04];       // +0x1c..+0x1f
    float m_row1[3];        // +0x20..+0x2b
    u8 m_pad2c[0x14];       // +0x2c..+0x3f
    float m_row2[8];        // +0x40..+0x5f
};
DECOMP_OFFSET_ASSERT(Rot60, m_row0, 0x10);
DECOMP_OFFSET_ASSERT(Rot60, m_row1, 0x20);
DECOMP_OFFSET_ASSERT(Rot60, m_row2, 0x40);
DECOMP_SIZE_ASSERT(Rot60, 0x60);

// Extended contact-block layout used by the two-axis solver at 0x009cb660:
// six 16-byte float blocks plus two scalar limits.
struct SolverContactLong {
    float m_00[4];          // +0x00..+0x0f
    float m_10[4];          // +0x10..+0x1f
    float m_20[4];          // +0x20..+0x2f
    float m_30[4];          // +0x30..+0x3f
    float m_40[4];          // +0x40..+0x4f
    float m_50[4];          // +0x50..+0x5f
    float m_60;             // +0x60
    float m_64;             // +0x64
};
DECOMP_OFFSET_ASSERT(SolverContactLong, m_00, 0x00);
DECOMP_OFFSET_ASSERT(SolverContactLong, m_10, 0x10);
DECOMP_OFFSET_ASSERT(SolverContactLong, m_20, 0x20);
DECOMP_OFFSET_ASSERT(SolverContactLong, m_30, 0x30);
DECOMP_OFFSET_ASSERT(SolverContactLong, m_40, 0x40);
DECOMP_OFFSET_ASSERT(SolverContactLong, m_50, 0x50);
DECOMP_OFFSET_ASSERT(SolverContactLong, m_60, 0x60);
DECOMP_OFFSET_ASSERT(SolverContactLong, m_64, 0x64);
DECOMP_SIZE_ASSERT(SolverContactLong, 0x68);

} // namespace exe_au
