// exe/w43_leaf3 — shared layouts for reconstructed standard-ABI leaves.
#ifndef DECOMP_EXE_W43_LEAF3_H
#define DECOMP_EXE_W43_LEAF3_H

#include <stddef.h>
#include "decomp_macros.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern "C" float g_w43_00C9FC1C;
extern "C" float g_w43_00BFA4B4;
extern "C" float g_w43_00BFA5B0;
extern "C" float g_w43_00C572C0;

namespace w43 {

struct Vec4 {
    float v[4];
    void __thiscall Splat1(const float* src);
    void __thiscall Splat2(const float* src);
};
DECOMP_SIZE_ASSERT(Vec4, 0x10);

struct Mat4 {
    float m[16];
    void __thiscall StoreTransposed(double* out);
    void __thiscall Assign(const float* src);
    void __thiscall Transpose();
    void __thiscall ZeroDiag(float a, float b, float c, float d);
};
DECOMP_SIZE_ASSERT(Mat4, 0x40);

struct Mat3x4 {
    float m[12];
    void __thiscall ScaleCols(const Vec4* v);
    void __thiscall Sub(const Mat3x4* a, const Mat3x4* b);
};
DECOMP_SIZE_ASSERT(Mat3x4, 0x30);

struct ByteBuf {
    char* m_ptr; // +0x00
    s32 m_count; // +0x04
    void __thiscall Push(char v);
};
DECOMP_OFFSET_ASSERT(ByteBuf, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(ByteBuf, m_count, 0x04);
DECOMP_SIZE_ASSERT(ByteBuf, 0x08);

struct Flag4 {
    u32 m_flags; // +0x00
    u32 m_tag;   // +0x04
    void __thiscall Set3(s32 v);
};
DECOMP_OFFSET_ASSERT(Flag4, m_flags, 0x00);
DECOMP_OFFSET_ASSERT(Flag4, m_tag, 0x04);
DECOMP_SIZE_ASSERT(Flag4, 0x08);

struct Byte08 {
    u8 m_pad00[8];
    u8 m_b8; // +0x08
    void __thiscall Set8(u8 v);
};
DECOMP_OFFSET_ASSERT(Byte08, m_b8, 0x08);
DECOMP_SIZE_ASSERT(Byte08, 0x09);

struct Mask16 {
    u16 m_mask; // +0x00
    bool __thiscall Has(u16 mask);
};
DECOMP_SIZE_ASSERT(Mask16, 0x02);

struct PairUpd {
    void* m_ptr; // +0x00
    s32 m_cur;   // +0x04
    void __thiscall SwapPtr(void* p);
};
DECOMP_OFFSET_ASSERT(PairUpd, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(PairUpd, m_cur, 0x04);
DECOMP_SIZE_ASSERT(PairUpd, 0x08);

struct PairSet {
    u32 m_00; // +0x00
    u32 m_04; // +0x04
    u32 m_08; // +0x08
    void __thiscall SetPair(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(PairSet, m_04, 0x04);
DECOMP_OFFSET_ASSERT(PairSet, m_08, 0x08);
DECOMP_SIZE_ASSERT(PairSet, 0x0c);

struct Table16 {
    s32 m_index; // +0x00
    s32 m_pad04[36];
    s32 m_table[37]; // +0x94
    s32 __thiscall At94(s32 i);
};
DECOMP_OFFSET_ASSERT(Table16, m_table, 0x94);
DECOMP_SIZE_ASSERT(Table16, 0x128);

struct Small20 {
    u32 m_00, m_04, m_08, m_0c, m_10;
    Small20* __thiscall Init();
};
DECOMP_SIZE_ASSERT(Small20, 0x14);

struct Clear54 {
    s32 m_field[14];
    s32 m_38, m_3c, m_40, m_44;
    s32 m_48, m_4c;
    u32 m_50;
    Clear54* __thiscall Clear();
    Clear54* __thiscall Reset();
};
DECOMP_OFFSET_ASSERT(Clear54, m_48, 0x48);
DECOMP_OFFSET_ASSERT(Clear54, m_50, 0x50);
DECOMP_SIZE_ASSERT(Clear54, 0x54);

struct Init18 {
    u32 m_00;
    u8 m_pad04[12];
    u32 m_10, m_14;
    void __thiscall Init(s32 a, s32 b);
};
DECOMP_OFFSET_ASSERT(Init18, m_10, 0x10);
DECOMP_SIZE_ASSERT(Init18, 0x18);

struct Copy40C {
    u8 m_pad00[0x40c];
    u32 m_40c, m_410;
    void __thiscall Copy8(void* out);
};
DECOMP_OFFSET_ASSERT(Copy40C, m_40c, 0x40c);
DECOMP_SIZE_ASSERT(Copy40C, 0x414);

struct Copy24 {
    u8 m_pad00[8];
    u32 m_08, m_0c, m_10, m_14, m_18, m_1c;
    Copy24* __thiscall Copy24From(const Copy24* src);
};
DECOMP_OFFSET_ASSERT(Copy24, m_08, 0x08);
DECOMP_SIZE_ASSERT(Copy24, 0x20);

struct Copy37Src {
    float m_00, m_04, m_08;
    u8 m_pad0c[4];
    u32 m_10, m_14, m_18, m_1c, m_20;
    u8 m_24;
};
DECOMP_SIZE_ASSERT(Copy37Src, 0x28);

struct Copy37 {
    u8 m_pad00[0x50];
    float m_50, m_54, m_58;
    u8 m_pad5c[4];
    u32 m_60, m_64, m_68, m_6c, m_70;
    u8 m_74;
    void __thiscall CopyFrom(const Copy37Src* src);
};
DECOMP_OFFSET_ASSERT(Copy37, m_50, 0x50);
DECOMP_OFFSET_ASSERT(Copy37, m_74, 0x74);
DECOMP_SIZE_ASSERT(Copy37, 0x78);

struct Copy18 {
    u8 m_pad00[4];
    u16 m_04, m_06;
    float m_08, m_0c;
    u8 m_10, m_11;
    Copy18* __thiscall CopyFrom(const Copy18* src);
};
DECOMP_OFFSET_ASSERT(Copy18, m_04, 0x04);
DECOMP_OFFSET_ASSERT(Copy18, m_11, 0x11);
DECOMP_SIZE_ASSERT(Copy18, 0x14);

union CtorBlob {
    u8 b[0x40];
    u16 w[0x20];
    u32 d[0x10];
    float f[0x10];
    CtorBlob* __thiscall Init9590(s32 a);
    CtorBlob* __thiscall Init6EC800();
    CtorBlob* __thiscall Init6970(s32 a, s32 b);
    CtorBlob* __thiscall InitED750(s32 a, u8 byteVal);
    CtorBlob* __thiscall InitFCB70();
    CtorBlob* __thiscall InitFDBB0();
    CtorBlob* __thiscall InitFF200();
    CtorBlob* __thiscall Init7B810();
    CtorBlob* __thiscall InitFF5D0();
};
DECOMP_SIZE_ASSERT(CtorBlob, 0x40);

struct Vec24 { float v[24]; Vec24* __thiscall Zero(); };
DECOMP_SIZE_ASSERT(Vec24, 0x60);

struct Vec4Ex {
    float v[4];
    void __thiscall Dot3Plus(float* out, const Vec4Ex* rhs);
};
DECOMP_SIZE_ASSERT(Vec4Ex, 0x10);

struct Rows3x4 {
    float m[12];
    void __thiscall ScaleRows(const float* scale, const Rows3x4* src);
};
DECOMP_SIZE_ASSERT(Rows3x4, 0x30);

struct TaggedPair {
    u32 m_00, m_04;
    void __thiscall Pack(s32 a, u32* b);
};
DECOMP_OFFSET_ASSERT(TaggedPair, m_04, 0x04);
DECOMP_SIZE_ASSERT(TaggedPair, 0x08);

struct TablePtr {
    char* m_ptr; // +0x00
    unsigned __int64 __thiscall GetPair(int i);
};
DECOMP_SIZE_ASSERT(TablePtr, 0x04);

struct Cmp14 {
    u32 m_04;
    u8 m_pad08[16];
    u32 m_14;
};
DECOMP_OFFSET_ASSERT(Cmp14, m_14, 0x14);
DECOMP_SIZE_ASSERT(Cmp14, 0x18);

struct Cmp14Ptr { u32 m_00; Cmp14* m_ptr; };
DECOMP_SIZE_ASSERT(Cmp14Ptr, 0x08);

union Copy70 {
    u8 b[0x70];
    u16 w[0x38];
    u32 d[0x1c];
    Copy70* __thiscall CopyFrom(const Copy70* src);
};
DECOMP_SIZE_ASSERT(Copy70, 0x70);

union ResetDC {
    u8 b[0xe0];
    u32 d[0x38];
    void __thiscall Reset();
};
DECOMP_SIZE_ASSERT(ResetDC, 0xe0);

union BigInit {
    u8 b[0x140];
    u16 w[0xa0];
    u32 d[0x50];
    float f[0x50];
    BigInit* __thiscall Init();
    BigInit* __thiscall Init787C50(s32 a4, s32 a8, s32 ac, s32 a10,
        s32 a14, s32 a18, s32 a1c, s32 a20, s32 a24, s32 a28, s32 a2c,
        s32 a30, s32 a34, s32 a38, s32 a3c);
};
DECOMP_SIZE_ASSERT(BigInit, 0x140);

struct Pair32 { u32 key, val; };
DECOMP_SIZE_ASSERT(Pair32, 0x08);

struct PairVec {
    u8 m_pad00[0x0c];
    Pair32* m_data; // +0x0c
    int m_count;    // +0x10
    int __thiscall SetOrFind(u32 val, u32 key);
};
DECOMP_OFFSET_ASSERT(PairVec, m_data, 0x0c);
DECOMP_OFFSET_ASSERT(PairVec, m_count, 0x10);
DECOMP_SIZE_ASSERT(PairVec, 0x14);

struct CmpF8 { u8 m_pad00[8]; float m_08; };
DECOMP_SIZE_ASSERT(CmpF8, 0x0c);

struct Cmp24 {
    u8 m_pad00[0x20];
    u32 m_20, m_24;
};
DECOMP_OFFSET_ASSERT(Cmp24, m_20, 0x20);
DECOMP_SIZE_ASSERT(Cmp24, 0x28);

} // namespace w43

#endif
