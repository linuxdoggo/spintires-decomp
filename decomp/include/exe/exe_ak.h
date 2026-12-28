#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00880000..0x0089ffff leaf helpers (unit exe/exe_ak).
//
// This range is a mix of small accessor/record helpers (standard ABIs) and
// /GL + /LTCG custom-register code. Only standard-ABI functions are modelled
// here. Classes are grouped by shape; the comments give the exact VA each
// method reconstructs.
// ---------------------------------------------------------------------------

namespace exe_ak {

// ---------------------------------------------------------------------------
// Packed 16-bit tag record: a byte at +0x3 and a word at +0x4.
// 0x00888a60 / 0x00888a80
// ---------------------------------------------------------------------------
struct Tag16 {
    u8 m_pad00[0x03];   // +0x00..+0x02
    u8 m_b3;            // +0x03
    u16 m_w4;           // +0x04
    void SetShifted(int v);
    void SetMasked(int v);
};
DECOMP_OFFSET_ASSERT(Tag16, m_b3, 0x03);
DECOMP_OFFSET_ASSERT(Tag16, m_w4, 0x04);

// ---------------------------------------------------------------------------
// 3-dword record.  Ctor at 0x00888aa0, Self at 0x00888ac0, Set at 0x00888ad0.
// ---------------------------------------------------------------------------
struct RecA {
    s32 m_0;            // +0x00
    s32 m_4;            // +0x04
    s32 m_8;            // +0x08
    RecA();
    RecA* Self();
    RecA* Set(int v);
};
DECOMP_OFFSET_ASSERT(RecA, m_0, 0x00);
DECOMP_OFFSET_ASSERT(RecA, m_4, 0x04);
DECOMP_OFFSET_ASSERT(RecA, m_8, 0x08);

// ---------------------------------------------------------------------------
// 0x30-byte container with a 3-entry table at +0x24.
// Ctor 0x00888ae0, GetAt 0x00888b00, SetAt 0x00888b10, Get20 0x00888b30,
// Set20 0x00888b40, Get24 0x00888b50, Get28 0x00888b20, Set28 0x00888cd0.
// ---------------------------------------------------------------------------
struct RecB {
    s32 m_0;            // +0x00
    s32 m_4;            // +0x04
    s32 m_8;            // +0x08
    u8 m_pad0C[0x14];   // +0x0C..+0x1F
    s32 m_20;           // +0x20
    s32 m_slots[3];     // +0x24 (0x24 / 0x28 / 0x2C)
    RecB();
    int GetAt(int i);
    void SetAt(int i, int v);
    int Get20();
    void Set20(int v);
    int Get24();
    int Get28();
    void Set28(int v);
};
DECOMP_OFFSET_ASSERT(RecB, m_20, 0x20);
DECOMP_OFFSET_ASSERT(RecB, m_slots, 0x24);

// ---------------------------------------------------------------------------
// Two-field record: Set 0x00888b60, Set2 0x00888b70.
// ---------------------------------------------------------------------------
struct RecC {
    s32 m_0;            // +0x00
    s32 m_4;            // +0x04
    RecC* Set(int v);
    RecC* Set2(int a, int b);
};
DECOMP_OFFSET_ASSERT(RecC, m_0, 0x00);
DECOMP_OFFSET_ASSERT(RecC, m_4, 0x04);

// ---------------------------------------------------------------------------
// Element-table owner: 48-byte elements based at +0x0.
// At 0x00888b90, Get4 0x00888ba0, StoreLast 0x00888f10.
// ---------------------------------------------------------------------------
struct Elem48 {
    s32 m_value;        // +0x00
    u8 m_pad04[0x24];   // +0x04..+0x27
    s32 m_value28;      // +0x28
    u8 m_pad2C[0x04];   // +0x2C..+0x2F
};
DECOMP_SIZE_ASSERT(Elem48, 0x30);
DECOMP_OFFSET_ASSERT(Elem48, m_value28, 0x28);

struct RecD {
    Elem48* m_arr;      // +0x00
    s32 m_4;            // +0x04
    u8 m_pad08[0x04];   // +0x08..+0x0B
    s32 m_last;         // +0x0C
    Elem48* At(int i);
    int Get4();
    void StoreLast(int i);
};
DECOMP_OFFSET_ASSERT(RecD, m_arr, 0x00);
DECOMP_OFFSET_ASSERT(RecD, m_4, 0x04);
DECOMP_OFFSET_ASSERT(RecD, m_last, 0x0C);

// ---------------------------------------------------------------------------
// 3-dword swap helper (0x00888c40).
// ---------------------------------------------------------------------------
struct Swap3 {
    s32 m_0;            // +0x00
    s32 m_4;            // +0x04
    s32 m_8;            // +0x08
    void SwapWith(Swap3* other);
};
DECOMP_OFFSET_ASSERT(Swap3, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Swap3, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Swap3, m_8, 0x08);

// ---------------------------------------------------------------------------
// Ctor at 0x00888c70 (same shape as RecA/RecH/RecJ at 0x00888ae0..).
// ---------------------------------------------------------------------------
struct RecF {
    s32 m_0;            // +0x00
    s32 m_4;            // +0x04
    s32 m_8;            // +0x08
    RecF();
};

// ---------------------------------------------------------------------------
// Pointer-range owner: At 0x00888ca0, Last 0x00888cb0, GetCount 0x00888cc0.
// ---------------------------------------------------------------------------
struct RecG {
    s32* m_begin;       // +0x00
    s32 m_count;        // +0x04
    s32* At(int i);
    s32* Last();
    int GetCount();
};
DECOMP_OFFSET_ASSERT(RecG, m_begin, 0x00);
DECOMP_OFFSET_ASSERT(RecG, m_count, 0x04);

struct RecH {
    s32 m_0;            // +0x00
    s32 m_4;            // +0x04
    s32 m_8;            // +0x08
    RecH();
};

// ---------------------------------------------------------------------------
// Element-table owner with two views: 64-byte elements (0x00888d10) and
// 6-byte elements (0x00888d20, also 0x00889430).
// ---------------------------------------------------------------------------
struct Elem64 {
    u8 m_bytes[0x40];
};
DECOMP_SIZE_ASSERT(Elem64, 0x40);

struct Elem6 {
    u8 m_bytes[0x06];
};
DECOMP_SIZE_ASSERT(Elem6, 0x06);

struct RecI {
    void* m_base;       // +0x00
    Elem64* At64(int i);
    Elem6* At6(int i);
};
DECOMP_OFFSET_ASSERT(RecI, m_base, 0x00);

struct RecJ {
    s32 m_0;            // +0x00
    s32 m_4;            // +0x04
    s32 m_8;            // +0x08
    RecJ();
};

// ---------------------------------------------------------------------------
// 8-byte-element table: At8 0x00888d80, Get4 0x00888d90.
// ---------------------------------------------------------------------------
struct Elem8 {
    s32 m_a;
    s32 m_b;
};
DECOMP_SIZE_ASSERT(Elem8, 0x08);

struct RecK {
    Elem8* m_arr;       // +0x00
    s32 m_4;            // +0x04
    Elem8* At8(int i);
    int Get4();
};
DECOMP_OFFSET_ASSERT(RecK, m_arr, 0x00);
DECOMP_OFFSET_ASSERT(RecK, m_4, 0x04);

// ---------------------------------------------------------------------------
// 3-dword setter (0x00888da0) + third-field getter (0x00888dc0).
// ---------------------------------------------------------------------------
struct RecL {
    s32 m_0;            // +0x00
    s32 m_4;            // +0x04
    s32 m_8;            // +0x08
    void Set3(int a, int b, int c);
    int Get8();
};
DECOMP_OFFSET_ASSERT(RecL, m_0, 0x00);
DECOMP_OFFSET_ASSERT(RecL, m_4, 0x04);
DECOMP_OFFSET_ASSERT(RecL, m_8, 0x08);

// ---------------------------------------------------------------------------
// Bit-flagged count records: GetCount() = m_flags & 0x3fffffff.
// 0x00888f50, 0x00889060, 0x00889090, 0x008890c0, 0x00889160, 0x00889280.
// ---------------------------------------------------------------------------
struct FlagA {
    u8 m_pad00[0x08];
    u32 m_flags;        // +0x08
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(FlagA, m_flags, 0x08);

struct FlagB {
    u8 m_pad00[0x08];
    u32 m_flags;        // +0x08
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(FlagB, m_flags, 0x08);

struct FlagC {
    u8 m_pad00[0x08];
    u32 m_flags;        // +0x08
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(FlagC, m_flags, 0x08);

struct FlagD {
    u8 m_pad00[0x08];
    u32 m_flags;        // +0x08
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(FlagD, m_flags, 0x08);

struct FlagE {
    u8 m_pad00[0x08];
    u32 m_flags;        // +0x08
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(FlagE, m_flags, 0x08);

struct FlagF {
    u8 m_pad00[0x08];
    u32 m_flags;        // +0x08
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(FlagF, m_flags, 0x08);

// ---------------------------------------------------------------------------
// Masked-flag getter at +0x0C: m_flags & 0xc0ffffff (0x008892c0).
// ---------------------------------------------------------------------------
struct RecN {
    u8 m_pad00[0x0C];
    u32 m_flags;        // +0x0C
    int GetMasked() const;
};
DECOMP_OFFSET_ASSERT(RecN, m_flags, 0x0C);

// ---------------------------------------------------------------------------
// Constructors returning this with all-zero/0x80000000 fields
// (0x00888ce0, 0x00888d50, 0x00889350).
// ---------------------------------------------------------------------------
struct RecO {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    RecO();
};

// ---------------------------------------------------------------------------
// Trivial identity accessors: `mov eax, ecx; ret`
// (0x00888ac0 is RecA::Self; 0x008890f0, 0x00889110, 0x008892d0 here).
// ---------------------------------------------------------------------------
struct SelfA {
    SelfA* GetThis();
};
struct SelfB {
    SelfB* GetThis();
};
struct SelfC {
    SelfC* GetThis();
};

// ---------------------------------------------------------------------------
// Address-of-field accessors: `lea eax, [ecx+4]; ret`
// (0x00889100, 0x00889120).
// ---------------------------------------------------------------------------
struct PtrA {
    s32 m_0;
    s32 m_4;
    s32* GetSlot();
};
DECOMP_OFFSET_ASSERT(PtrA, m_4, 0x04);

struct PtrB {
    s32 m_0;
    s32 m_4;
    s32* GetSlot();
};
DECOMP_OFFSET_ASSERT(PtrB, m_4, 0x04);

// ---------------------------------------------------------------------------
// Single-field clear: `mov dword ptr [ecx+4], 0; ret`
// (0x00888540 is a different shape; 0x00889130 here).
// ---------------------------------------------------------------------------
struct ClearA {
    s32 m_0;
    s32 m_4;
    void Clear();
};
DECOMP_OFFSET_ASSERT(ClearA, m_4, 0x04);

// ---------------------------------------------------------------------------
// 18-byte vtable-ish init at 0x00888540: word at +6 then pointer at +0.
// ---------------------------------------------------------------------------
struct Init18 {
    void* m_p0;         // +0x00
    u16 m_w4;           // +0x04
    u16 m_w6;           // +0x06
    Init18();
};
DECOMP_OFFSET_ASSERT(Init18, m_p0, 0x00);
DECOMP_OFFSET_ASSERT(Init18, m_w4, 0x04);
DECOMP_OFFSET_ASSERT(Init18, m_w6, 0x06);

// ---------------------------------------------------------------------------
// First-field getter (0x00888c20, 0x00888c30, 0x008893f0): `mov eax, [ecx]; ret`
// ---------------------------------------------------------------------------
struct Get0A {
    s32 m_0;
    int Get();
};
DECOMP_OFFSET_ASSERT(Get0A, m_0, 0x00);

struct Get0B {
    s32 m_0;
    int Get();
};
DECOMP_OFFSET_ASSERT(Get0B, m_0, 0x00);

struct Get0C {
    s32 m_0;
    int Get();
};
DECOMP_OFFSET_ASSERT(Get0C, m_0, 0x00);

// ---------------------------------------------------------------------------
// 48-byte element table (0x00889420), 6-byte element table (0x00889430).
// ---------------------------------------------------------------------------
struct RecQ {
    Elem48* m_arr;
    Elem48* At(int i);
};
DECOMP_OFFSET_ASSERT(RecQ, m_arr, 0x00);

struct RecR {
    Elem6* m_arr;
    Elem6* At(int i);
};
DECOMP_OFFSET_ASSERT(RecR, m_arr, 0x00);

// ---------------------------------------------------------------------------
// Bool-returning stubs: `xor al, al; ret` (0x00888f30, 0x00888f40).
// ---------------------------------------------------------------------------
struct BoolA {
    bool Fail();
};
struct BoolB {
    bool Fail();
};

// ---------------------------------------------------------------------------
// Free helpers (__cdecl): 11-byte int sums (0x00887ea0/e0/c0, 0x0089260),
// fill/copy loops (0x00888fb0, 0x00888fe0), and `ret`-only no-ops
// (0x00888c90, 0x00888d00, 0x00888d30, 0x00888d40, 0x00888d70, 0x00888fa0,
//  0x00889050, 0x00889250, 0x00889270, 0x008892b0).
// ---------------------------------------------------------------------------
int AddA(int a, int b);
int AddB(int a, int b);
int AddC(int a, int b);
int AddD(int a, int b);
void FillDwords(int* dst, int count, const int* src);
void CopyDwords(int* dst, int count, const int* src);
void NoopA();
void NoopB();
void NoopC();
void NoopD();
void NoopE();
void NoopF();
void NoopG();
void NoopH();
void NoopI();
void NoopJ();

// ---------------------------------------------------------------------------
// Remaining batch: counters, table views, vtable pins and ctors.
// ---------------------------------------------------------------------------

// 0x008895b0: m_4 -= v
struct Sub4A {
    s32 m_0;
    s32 m_4;
    void Sub(int v);
};
DECOMP_OFFSET_ASSERT(Sub4A, m_4, 0x04);

// 0x00889bb0: m_arr[i].m_28 == v
struct RecS {
    Elem48* m_arr;
    int Check28(int i, int v);
};
DECOMP_OFFSET_ASSERT(RecS, m_arr, 0x00);

// 0x00889ff0 / 0x0088a470 / 0x0088a500: m_4 = 0
struct ClearB {
    s32 m_0;
    s32 m_4;
    void Clear();
};
DECOMP_OFFSET_ASSERT(ClearB, m_4, 0x04);

struct ClearC {
    s32 m_0;
    s32 m_4;
    void Clear();
};
DECOMP_OFFSET_ASSERT(ClearC, m_4, 0x04);

struct ClearD {
    s32 m_0;
    s32 m_4;
    void Clear();
};
DECOMP_OFFSET_ASSERT(ClearD, m_4, 0x04);

// 0x0088a000: 8-byte-element fill with per-iteration null check.
void Fill8(Elem8* dst, int count, const Elem8* src);

// 0x0088a480: (end - m_begin) as a signed element count (48-byte elements).
struct RecT {
    Elem48* m_begin;
    int Count(Elem48* end);
};
DECOMP_OFFSET_ASSERT(RecT, m_begin, 0x00);

// 0x0088b420: ctor with two tail values.
struct RecU {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    s32 m_C;
    s32 m_10;
    RecU(int a, int b);
};
DECOMP_OFFSET_ASSERT(RecU, m_C, 0x0C);
DECOMP_OFFSET_ASSERT(RecU, m_10, 0x10);

// 0x0088bce0: ctor with one tail value and a zero at +0x10.
struct RecV {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    s32 m_C;
    s32 m_10;
    RecV(int a);
};
DECOMP_OFFSET_ASSERT(RecV, m_C, 0x0C);
DECOMP_OFFSET_ASSERT(RecV, m_10, 0x10);

// 0x0088c4d0 / 0x0088d7d0 / 0x0088dd80: four-field ctor.
struct RecW {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    s32 m_C;
    RecW();
};

struct RecW2 {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    s32 m_C;
    RecW2();
};

struct RecW3 {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    s32 m_C;
    RecW3();
};

// 0x0088dda0 / 0x0088e1f0: seven-field ctor.
struct RecX {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    s32 m_C;
    s32 m_10;
    s32 m_14;
    s32 m_18;
    RecX();
};
DECOMP_OFFSET_ASSERT(RecX, m_10, 0x10);
DECOMP_OFFSET_ASSERT(RecX, m_14, 0x14);
DECOMP_OFFSET_ASSERT(RecX, m_18, 0x18);

struct RecX2 {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    s32 m_C;
    s32 m_10;
    s32 m_14;
    s32 m_18;
    RecX2();
};

// 0x00891af0: ctor installing a vtable pointer, one ignored stack arg.
struct RecY {
    void* m_vtbl;        // +0x00
    RecY(int v);
};
DECOMP_OFFSET_ASSERT(RecY, m_vtbl, 0x00);

// 0x008940f0: 16-byte table element at a fixed table.
struct Elem16 {
    s32 m_a;
    s32 m_b;
    s32 m_c;
    s32 m_d;
};
DECOMP_SIZE_ASSERT(Elem16, 0x10);
extern "C" Elem16 g_AK_Table_00c14ef0[];
Elem16* TableAt(int i);

// 0x00894100: 2 * m_54 + 0x70.
struct RecZ {
    u8 m_pad00[0x54];
    s32 m_54;            // +0x54
    int GetSpan();
};
DECOMP_OFFSET_ASSERT(RecZ, m_54, 0x54);

// 0x0089bdf0: (2*(m_6c & mask) - 2) * ((m_5c & mask) - 1).
struct RecAA {
    u8 m_pad00[0x5C];
    u32 m_5c;            // +0x5C
    u8 m_pad60[0x0C];
    u32 m_6c;            // +0x6C
    int MulMasked();
};
DECOMP_OFFSET_ASSERT(RecAA, m_5c, 0x5C);
DECOMP_OFFSET_ASSERT(RecAA, m_6c, 0x6C);

// ---------------------------------------------------------------------------
// Vtable pin/query pairs 0x00891e90..0x00892140: each 15-byte pin stores a
// vtable address when the argument is non-null; each 6-byte query returns it.
// ---------------------------------------------------------------------------
void SetVtbl_891ea0(void** p);
void* GetVtbl_891ec0();
void* GetVtbl_891e90();
void* GetVtbl_891ed0();
void* GetVtbl_891ef0();
void SetVtbl_891f10(void** p);
void* GetVtbl_891f20();
void SetVtbl_891f30(void** p);
void* GetVtbl_891f40();
void SetVtbl_891f50(void** p);
void* GetVtbl_891f60();
void SetVtbl_891f70(void** p);
void* GetVtbl_891f80();
void SetVtbl_891f90(void** p);
void* GetVtbl_891fa0();
void SetVtbl_891fc0(void** p);
void* GetVtbl_891fd0();
void SetVtbl_892000(void** p);
void* GetVtbl_892010();
void SetVtbl_892020(void** p);
void* GetVtbl_892030();
void SetVtbl_892040(void** p);
void* GetVtbl_892050();
void SetVtbl_892060(void** p);
void* GetVtbl_892070();
void SetVtbl_892080(void** p);
void* GetVtbl_892090();
void SetVtbl_8920b0(void** p);
void* GetVtbl_8920c0();
void SetVtbl_8920f0(void** p);
void* GetVtbl_892100();
void SetVtbl_892110(void** p);
void* GetVtbl_892120();
void SetVtbl_892130(void** p);
void* GetVtbl_892140();
void NoopK();
void NoopL();
void NoopM();
void NoopN();
void NoopO();
void NoopP();

// ---------------------------------------------------------------------------
// Batch 3: 0x00894xxx vector-like helpers and strays.
// ---------------------------------------------------------------------------

struct VecA {
    u8 m_0;             // +0x00
    u8 m_pad[3];
    s32 m_4;            // +0x04
    VecA* SetRet(u8 v);       // 0x008949f0
    void Set(u8 v);           // 0x00894a00
    VecA();                   // 0x00894a10
    void SetAndMinus1(u8 v);  // 0x00894a20
    VecA* SetRet2(u8 v);      // 0x00894a30
    void Set2(u8 v);          // 0x00894a40
    int GetPlus20();          // 0x00894a60
    int GetScaled();          // 0x00894a70
};
DECOMP_OFFSET_ASSERT(VecA, m_4, 0x04);

struct VecB {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    u8 m_c;
    u8 m_d;
    u8 m_pad[2];
    s32 m_10;
    VecB();
};
DECOMP_OFFSET_ASSERT(VecB, m_c, 0x0C);
DECOMP_OFFSET_ASSERT(VecB, m_d, 0x0D);
DECOMP_OFFSET_ASSERT(VecB, m_10, 0x10);

struct Node8 {
    u8 m_pad[8];
    s32 m_8;
};
DECOMP_OFFSET_ASSERT(Node8, m_8, 0x08);

struct VecC {
    Node8* m_p;
    void Store8(int v);
};

struct Elem80 {
    u8 m_bytes[0x50];
};
DECOMP_SIZE_ASSERT(Elem80, 0x50);

struct Vec80A {
    Elem80* m_begin;
    Elem80* At(int i);
};

struct Vec80B {
    Elem80* m_begin;
    s32 m_count;
    Elem80* Last();
};

struct BoolSink {
    s32 m_0;
    s32 m_4;
    void IsEmpty(char* out);
};

struct Vec80C {
    Elem80* m_begin;
    Elem80* At(int i);
};

struct IntGet4A {
    s32 m_0;
    s32 m_4;
    int Get();
};

struct ZeroA {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    ZeroA();
};
DECOMP_OFFSET_ASSERT(ZeroA, m_4, 0x04);
DECOMP_OFFSET_ASSERT(ZeroA, m_8, 0x08);
DECOMP_SIZE_ASSERT(ZeroA, 12);

struct ZeroB {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    ZeroB();
};

struct Triple31 {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    Triple31(int a, int b, int c);
};

struct ZeroC {
    s32 m_0;
    ZeroC();
};

struct Vec80D {
    u8 m_pad[8];
    Elem80* m_begin;
    Elem80* At(int i);
};

struct IntGetCA {
    u8 m_pad[0x0C];
    s32 m_c;
    int Get();
};

struct ZeroD {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    ZeroD();
};

struct ZeroE {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    ZeroE();
};

struct Sub4B {
    s32 m_0;
    s32 m_4;
    void Sub(int v);
};

struct ZeroF {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    ZeroF();
};

struct Vec80E {
    Elem48* m_begin;
    Elem48* At(int i, int unused);
};

void SetVtbl_8921e0(void** p);
void* GetVtbl_8921f0();
int AddE(int a, int b);

// ---------------------------------------------------------------------------
// Batch 4: trivial identity/keep-this helpers, no-ops and flag getters.
// ---------------------------------------------------------------------------

struct SelfD {
    SelfD* GetThis();
};
struct SelfE {
    SelfE* GetThis();
};
struct SelfF {
    SelfF* GetThis();
};

struct RetThisA {
    RetThisA* Keep(int v);
};
struct RetThisB {
    RetThisB* Keep(int v);
};
struct RetThisC {
    RetThisC* Keep(int v);
};
struct RetThisD {
    RetThisD* Keep(int v);
};

void NoopQ();
void NoopR();
void NoopS();

struct FlagG {
    u8 m_pad00[0x08];
    u32 m_flags;
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(FlagG, m_flags, 0x08);

struct FlagH {
    u8 m_pad00[0x08];
    u32 m_flags;
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(FlagH, m_flags, 0x08);

struct FlagI {
    u8 m_pad00[0x08];
    u32 m_flags;
    int GetCount() const;
};
DECOMP_OFFSET_ASSERT(FlagI, m_flags, 0x08);

struct ZeroG {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    ZeroG();
};

struct ZeroH {
    s32 m_0;
    s32 m_4;
    s32 m_8;
    ZeroH();
};

// ---------------------------------------------------------------------------
// Batch 5: virtual forwarders, keep-this stubs and vtable-installing ctors.
// ---------------------------------------------------------------------------
struct FwdObj {
    virtual void Slot(int v);
};
void FwdA(FwdObj* p);
void FwdB(FwdObj* p);

void NoopT();

struct RetThisE {
    RetThisE* Keep(int v);
};
struct RetThisF {
    RetThisF* Keep(int v);
};
struct RetThisG {
    RetThisG* Keep(int v);
};
struct RetThisH {
    RetThisH* Keep(int v);
};
struct RetThisI {
    RetThisI* Keep(int v);
};

struct VbA {
    void* m_vtbl;
    VbA(int v);
};
struct VbB {
    void* m_vtbl;
    VbB(int v);
};
struct VbC {
    void* m_vtbl;
    VbC(int v);
};
struct VbD {
    void* m_vtbl;
    VbD(int v);
};
struct VbE {
    void* m_vtbl;
    VbE(int v);
};
struct VbF {
    void* m_vtbl;
    VbF(int v);
};

struct ClearE {
    s32 m_0;
    s32 m_4;
    void Clear();
};
DECOMP_OFFSET_ASSERT(ClearE, m_4, 0x04);


// ---------------------------------------------------------------------------
// Documented blockers in this range (not annotated):
//   0x0088b340 / 0x0088d760 x87 grid initializers: the target copies four
//   floats from 0x00bed140..0x00bed14c as integer moves and only then runs the
//   four fchs negations; MSVC 9 interleaves `fld st, [ecx+0x10]` with the copy
//   stores (first differing instruction), so the schedule cannot be reproduced
//   from clean C++ (register/schedule wall).

} // namespace exe_ak
