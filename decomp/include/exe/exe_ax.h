#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00a20000..0x00a3ffff leaf helpers (unit exe/exe_ax).
//
// The range is dominated by small container/allocator accessors of a
// statically linked library (the nearest exported symbol is PHYSFS). Many of
// the functions are LTCG-rewritten template instantiations that take an
// output pointer in eax; those are documented (not annotated) in exe_ax.cpp.
// ---------------------------------------------------------------------------

namespace exe_ax {

// ---------------------------------------------------------------------------
// One-dword predicates: true when the stored value is zero. Each VA is a
// distinct instantiation, hence one type per function.
// ---------------------------------------------------------------------------
struct PredA {
    s32 m_value;  // +0x00
    bool IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(PredA, m_value, 0x00);

struct PredB {
    s32 m_value;  // +0x00
    bool IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(PredB, m_value, 0x00);

struct PredC {
    s32 m_value;  // +0x00
    bool IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(PredC, m_value, 0x00);

struct PredD {
    s32 m_value;  // +0x00
    bool IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(PredD, m_value, 0x00);

struct PredE {
    s32 m_value;  // +0x00
    bool IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(PredE, m_value, 0x00);

struct PredF {
    s32 m_value;  // +0x00
    bool IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(PredF, m_value, 0x00);

struct PredG {
    s32 m_value;  // +0x00
    bool IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(PredG, m_value, 0x00);

// ---------------------------------------------------------------------------
// Vector-style size accessors: (m_end - m_begin) / element size.
// ---------------------------------------------------------------------------
struct SpanA {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_end;        // +0x08
    s32 m_begin;      // +0x0C
    int Size() const;
};
DECOMP_OFFSET_ASSERT(SpanA, m_end, 0x08);
DECOMP_OFFSET_ASSERT(SpanA, m_begin, 0x0C);

struct SpanB {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    s32 m_begin;       // +0x0C
    s32 m_end;         // +0x10
    int Size() const;
};
DECOMP_OFFSET_ASSERT(SpanB, m_begin, 0x0C);
DECOMP_OFFSET_ASSERT(SpanB, m_end, 0x10);

// Unsigned element count divided by 80 (magic 0xCCCCCCCD, shift 4).
struct DivA {
    u32 m_value;  // +0x00
    u32 Div20() const;
};
DECOMP_OFFSET_ASSERT(DivA, m_value, 0x00);

// ---------------------------------------------------------------------------
// 16-byte-stride element vector searched by key (key at element offset 0).
// ---------------------------------------------------------------------------
struct Elem16 {
    void* m_key;       // +0x00
    u8 m_pad04[0x0C];  // +0x04..+0x0F
};
DECOMP_OFFSET_ASSERT(Elem16, m_key, 0x00);

struct Range16 {
    Elem16* m_begin;  // +0x00
    u8 m_pad04[0x04];
    Elem16* m_end;    // +0x08
};
DECOMP_OFFSET_ASSERT(Range16, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(Range16, m_end, 0x08);

// ---------------------------------------------------------------------------
// Header-flagged buffer accessor (small-block allocator style): the object is
// preceded by a 4-byte header word; the global byte table at 0x00c27f5c is
// indexed by (header & 0x3F) and bit 0x80 selects the enclosing block base.
// ---------------------------------------------------------------------------
struct FlaggedObj {
    void* GetBase();
};

// ---------------------------------------------------------------------------
// Two-field release helper: {data pointer, count}. Takes the count out into
// *out, clears it, and returns the data pointer (0 when empty).
// ---------------------------------------------------------------------------
struct PtrCount {
    s32* m_data;   // +0x00
    s32 m_count;   // +0x04
};
DECOMP_OFFSET_ASSERT(PtrCount, m_data, 0x00);
DECOMP_OFFSET_ASSERT(PtrCount, m_count, 0x04);

// ---------------------------------------------------------------------------
// Cursor pair: {current, limit}. Pops 32-byte records downward while the
// cursor is above the limit.
// ---------------------------------------------------------------------------
struct Record32 {
    u8 m_pad00[0x18];  // +0x00..+0x17
    s32 m_flag;        // +0x18
    u8 m_pad1C[0x04];  // +0x1C..+0x1F
};
DECOMP_OFFSET_ASSERT(Record32, m_flag, 0x18);

struct Cursor32 {
    u8 m_pad00[0x10];   // +0x00..+0x0F
    Record32* m_limit; // +0x10
    Record32* m_cur;   // +0x14
    Record32* Pop();
};
DECOMP_OFFSET_ASSERT(Cursor32, m_limit, 0x10);
DECOMP_OFFSET_ASSERT(Cursor32, m_cur, 0x14);

// ---------------------------------------------------------------------------
// Two adjacent dword fields: Copy() mirrors +0x18 into +0x1c.
// ---------------------------------------------------------------------------
struct FieldPair {
    u8 m_pad00[0x18];  // +0x00..+0x17
    s32 m_18;          // +0x18
    s32 m_1c;          // +0x1C
    void Copy();
};
DECOMP_OFFSET_ASSERT(FieldPair, m_18, 0x18);
DECOMP_OFFSET_ASSERT(FieldPair, m_1c, 0x1C);

// ---------------------------------------------------------------------------
// Single dword field at +0x0c with a plain getter.
// ---------------------------------------------------------------------------
struct FieldAt0C {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    s32 m_value;       // +0x0C
    s32 Get() const;
};
DECOMP_OFFSET_ASSERT(FieldAt0C, m_value, 0x0C);

// ---------------------------------------------------------------------------
// Small owning block: a heap pointer at +0x0c that is released unless it
// still points at the inline storage at +0x04.
// ---------------------------------------------------------------------------
struct Block {
    u8 m_pad00[0x04];  // +0x00..+0x03
    void* m_inline;    // +0x04
    u8 m_pad08[0x04];  // +0x08..+0x0B
    void* m_ptr;       // +0x0C
    void Release();
};
DECOMP_OFFSET_ASSERT(Block, m_inline, 0x04);
DECOMP_OFFSET_ASSERT(Block, m_ptr, 0x0C);

// ---------------------------------------------------------------------------
// Trivial 3-dword source pushed onto a growable 3-dword vector.
// ---------------------------------------------------------------------------
struct Src3 {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
};
DECOMP_OFFSET_ASSERT(Src3, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Src3, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Src3, m_c, 0x08);

// ---------------------------------------------------------------------------
// Object whose first field is overwritten with a fixed tag word.
// ---------------------------------------------------------------------------
struct Tagged {
    u32 m_value;  // +0x00
    void SetTag();
};
DECOMP_OFFSET_ASSERT(Tagged, m_value, 0x00);

// ---------------------------------------------------------------------------
// Cursor context: an output cursor at +0x08 and a source table at +0x10.
// ---------------------------------------------------------------------------
struct Ctx {
    u8 m_pad00[0x08];  // +0x00..+0x07
    int* m_out;        // +0x08
    u8 m_pad0C[0x04];  // +0x0C..+0x0F
    int* m_src;        // +0x10
};
DECOMP_OFFSET_ASSERT(Ctx, m_out, 0x08);
DECOMP_OFFSET_ASSERT(Ctx, m_src, 0x10);

// ---------------------------------------------------------------------------
// Tagged value node returned by FUN_00a367f0: a data pointer plus a type tag.
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Stream holder: a FILE* at +0x04.
// ---------------------------------------------------------------------------
struct AxStream {
    u8 m_pad00[0x04];  // +0x00..+0x03
    void* m_file;      // +0x04
    void Write(const void* p, unsigned n);
};
DECOMP_OFFSET_ASSERT(AxStream, m_file, 0x04);

struct Node {
    char* m_value;     // +0x00
    u8 m_pad04[0x04];  // +0x04..+0x07
    s32 m_type;        // +0x08
};
DECOMP_OFFSET_ASSERT(Node, m_value, 0x00);
DECOMP_OFFSET_ASSERT(Node, m_type, 0x08);

struct Elem16_3 {
    s32 m_a;           // +0x00
    s32 m_b;           // +0x04
    s32 m_c;           // +0x08
    u8 m_pad0C[0x04];  // +0x0C..+0x0F
};
DECOMP_OFFSET_ASSERT(Elem16_3, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Elem16_3, m_b, 0x04);
DECOMP_OFFSET_ASSERT(Elem16_3, m_c, 0x08);

struct Vec3 {
    u8 m_pad00[0x08];  // +0x00..+0x07
    Elem16_3* m_end;   // +0x08
};
DECOMP_OFFSET_ASSERT(Vec3, m_end, 0x08);

}  // namespace exe_ax

// ---------------------------------------------------------------------------
// Free helpers (standard ABIs).
// ---------------------------------------------------------------------------
extern "C" u8 g_AxBinMap[];  // SpinTires.exe 0x00c27f5c

// Allocator hooks installed by the runtime (malloc at 0x00cb9a5c, free at
// 0x00cb9a60), read through small accessor functions.
extern "C" void* (*g_AxMalloc)(unsigned size);
extern "C" void (*g_AxFree)(void* p);

// Trivial constant-return leaves.
int ReturnOne();
int ReturnTwo();
bool ReturnTrue();
bool __stdcall BoolTrue4(int);
bool __stdcall BoolTrue4B(int);

// Allocator-hook getters.
void* (*GetMallocHook())(unsigned);
void (*GetFreeHook())(void*);

int* __fastcall Zero64(int, int* out);
int IsNaN(double x);
int __cdecl CopyTriple(exe_ax::Ctx* c);

extern "C" exe_ax::Node g_AxC285c8;  // SpinTires.exe 0x00c285c8 (sentinel)
extern "C" exe_ax::Node* FUN_00a367f0();

extern "C" int QueryType8();
extern "C" int QueryType2Or7();
extern "C" int QueryNonEmpty();
extern "C" int QueryType7Or2();
extern "C" int QueryIsNonEmpty6();
extern "C" int QueryTypeOrMinus1();

extern "C" int FUN_00a391a0();
int TwinA();
int TwinB();
__int64 Now();
double DiffTime(__int64 t1, __int64 t2);
int __fastcall WideLen(const unsigned short* s);
void __fastcall Push3(exe_ax::Src3* src, exe_ax::Vec3* vec);

int __fastcall AxRangeContains(exe_ax::Range16* range, exe_ax::Elem16* elem);
unsigned __fastcall AxFindNonAscii(unsigned n, const u8* p);
bool __fastcall AxPrefixEq(const char* a, const char* b);
s32* __cdecl AxTakeCount(void*, exe_ax::PtrCount* pc, s32* out);

namespace exe_ax {
float NaN_A();
float NaN_B();
}

namespace exe_ax {

// Text holder: character pointer at +0x08.
struct AxText {
    u8 m_pad00[0x08];  // +0x00..+0x07
    const char* m_str; // +0x08
};
DECOMP_OFFSET_ASSERT(AxText, m_str, 0x08);

bool AxStrGreater(AxText* a, AxText* b);

}  // namespace exe_ax
