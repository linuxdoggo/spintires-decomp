#pragma once

#include <string>
#include <vector>

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00b00000..0x00b1ffff helpers (unit exe/exe_be).
//
// A dense /GL + /LTCG region: most functions take `this` or their first
// argument in a custom register (eax/esi/edi/ebx) and are documented as
// blocked in exe_be.cpp. Everything in this header uses a standard ABI.
// ---------------------------------------------------------------------------

namespace exe_be {

// ---------------------------------------------------------------------------
// Double field at +0x58 compared with `<` (0x00b00140).
// ---------------------------------------------------------------------------
struct DblHolder {
    u8 m_pad00[0x58];   // +0x00..+0x57
    double m_value;     // +0x58
};
DECOMP_OFFSET_ASSERT(DblHolder, m_value, 0x58);
DECOMP_SIZE_ASSERT(DblHolder, 0x60);

int DblLess(DblHolder* lhs, DblHolder* rhs);

// ---------------------------------------------------------------------------
// Float compare (0x00b04730).
// ---------------------------------------------------------------------------
int FloatLess(float* lhs, float* rhs);

// ---------------------------------------------------------------------------
// Empty __stdcall body `ret 8` (0x00b1ec70).
// ---------------------------------------------------------------------------
void __stdcall Empty2(int a, int b);

// ---------------------------------------------------------------------------
// Virtual interface used by the release helpers below: the callee is reached
// through vtable slot +0x8 (third virtual), called with `this` pushed.
// ---------------------------------------------------------------------------
struct VtObj {
    virtual void Slot0();
    virtual void Slot1();
    virtual void __stdcall Slot2();
};

// ---------------------------------------------------------------------------
// Release helper (0x00b000d0): drops the owned object at +0x64 and clears
// +0x60.
// ---------------------------------------------------------------------------
struct HolderA {
    u8 m_pad00[0x60];   // +0x00..+0x5F
    s32 m_60;           // +0x60
    VtObj* m_64;        // +0x64
    void Release();
};
DECOMP_OFFSET_ASSERT(HolderA, m_60, 0x60);
DECOMP_OFFSET_ASSERT(HolderA, m_64, 0x64);

// ---------------------------------------------------------------------------
// Release helper (0x00b046b0): clears +0x64/+0xBC/+0x114, drops the owned
// object at +0x08 and clears it.
// ---------------------------------------------------------------------------
struct HolderB {
    u8 m_pad00[0x08];    // +0x00..+0x07
    VtObj* m_08;        // +0x08
    u8 m_pad0C[0x58];    // +0x0C..+0x63
    s32 m_64;           // +0x64
    u8 m_pad68[0x54];    // +0x68..+0xBB
    s32 m_bc;           // +0xBC
    u8 m_padC0[0x54];    // +0xC0..+0x113
    s32 m_114;          // +0x114
    void Release();
};
DECOMP_OFFSET_ASSERT(HolderB, m_08, 0x08);
DECOMP_OFFSET_ASSERT(HolderB, m_64, 0x64);
DECOMP_OFFSET_ASSERT(HolderB, m_bc, 0xBC);
DECOMP_OFFSET_ASSERT(HolderB, m_114, 0x114);

// ---------------------------------------------------------------------------
// Global device object (pointer at 0x00ccc55c) and last-HRESULT global
// (0x00cadc48) used by the resource-creation helpers below. The device's
// vtable slot +0x5C has the shape
//   HRESULT __stdcall create(Dev* self, int w, int h, int a, int b, int fmt,
//                            int c, int* out, int d);
// ---------------------------------------------------------------------------
struct DevVtbl {
    u8 m_pad00[0x5C];   // +0x00..+0x5B
    s32 (__stdcall* m_create)(void* self, int a1, int a2, int a3, int a4,
                              int a5, int a6, int* out, int a8);
};
struct Dev {
    DevVtbl* m_vtbl;    // +0x00
};
DECOMP_OFFSET_ASSERT(DevVtbl, m_create, 0x5C);
DECOMP_OFFSET_ASSERT(Dev, m_vtbl, 0x00);

extern "C" Dev* g_BE_Dev;   // 0x00ccc55c
extern "C" s32 g_BE_Hr;     // 0x00cadc48

// ---------------------------------------------------------------------------
// Resource-creation helper (0x00b00100): creates a 0x100x0x100 resource into
// +0x64 and mirrors the handle at +0x60.
// ---------------------------------------------------------------------------
struct HolderC {
    u8 m_pad00[0x60];   // +0x00..+0x5F
    s32 m_60;           // +0x60
    s32 m_64;           // +0x64
    s32 Create();
};
DECOMP_OFFSET_ASSERT(HolderC, m_60, 0x60);
DECOMP_OFFSET_ASSERT(HolderC, m_64, 0x64);

// ---------------------------------------------------------------------------
// Resource-creation helper (0x00b046e0): creates a 0x100x0x200 resource into
// +0x08 and mirrors the handle at +0x64/+0xBC/+0x114.
// ---------------------------------------------------------------------------
struct HolderD {
    u8 m_pad00[0x08];    // +0x00..+0x07
    s32 m_08;           // +0x08
    u8 m_pad0C[0x58];    // +0x0C..+0x63
    s32 m_64;           // +0x64
    u8 m_pad68[0x54];    // +0x68..+0xBB
    s32 m_bc;           // +0xBC
    u8 m_padC0[0x54];    // +0xC0..+0x113
    s32 m_114;          // +0x114
    s32 Create();
};
DECOMP_OFFSET_ASSERT(HolderD, m_08, 0x08);
DECOMP_OFFSET_ASSERT(HolderD, m_64, 0x64);
DECOMP_OFFSET_ASSERT(HolderD, m_bc, 0xBC);
DECOMP_OFFSET_ASSERT(HolderD, m_114, 0x114);

// ---------------------------------------------------------------------------
// Float-threshold updater (0x00b0dd00): when the float at +0x2C0 exceeds the
// global threshold, poke a flag on the element reached through +0x120 and
// reset the field to 1.0f.
// ---------------------------------------------------------------------------
struct SubFlag {
    u8 m_pad00[0x3CC];   // +0x00..+0x3CB
    s32 m_3cc;          // +0x3CC
    u8 m_pad3D0[0x2C];   // +0x3D0..+0x3FB
    u8 m_3fc;           // +0x3FC
};
struct InnerPtr {
    u8 m_pad00[0x04];   // +0x00..+0x03
    SubFlag* m_04;      // +0x04
};
struct HolderE {
    u8 m_pad00[0x120];  // +0x00..+0x11F
    InnerPtr* m_120;    // +0x120
    u8 m_pad124[0x19C]; // +0x124..+0x2BF
    float m_2c0;        // +0x2C0
    void Update();
};
DECOMP_OFFSET_ASSERT(SubFlag, m_3cc, 0x3CC);
DECOMP_OFFSET_ASSERT(SubFlag, m_3fc, 0x3FC);
DECOMP_OFFSET_ASSERT(InnerPtr, m_04, 0x04);
DECOMP_OFFSET_ASSERT(HolderE, m_120, 0x120);
DECOMP_OFFSET_ASSERT(HolderE, m_2c0, 0x2C0);

extern "C" double g_BE_Thresh;   // 0x00c56e88

// ---------------------------------------------------------------------------
// Vtable-reset helper (0x00b0fb20): install vtable 0x00c50bb0 then tail-call
// the base teardown at 0x00a84440.
// ---------------------------------------------------------------------------
struct DtorObj {
    void* m_vtbl;       // +0x00
    void Dtor();
};
DECOMP_OFFSET_ASSERT(DtorObj, m_vtbl, 0x00);

extern "C" void* g_BE_Vtbl_0bb0;    // 0x00c50bb0
extern "C" void __cdecl FUN_00a84440();

// ---------------------------------------------------------------------------
// Record used by the field-by-field inequality helper (0x00b1ac70).
// ---------------------------------------------------------------------------
struct RecBE {
    float m_f00;        // +0x00
    u32 m_u04;          // +0x04
    u32 m_u08;          // +0x08
    u8 m_b0c;           // +0x0C
    u8 m_pad0D[3];      // +0x0D..+0x0F
    float m_f10;        // +0x10
    float m_f14;        // +0x14
    u8 m_b18;           // +0x18
    u8 m_b19;           // +0x19
    u8 m_b1a;           // +0x1A
    u8 m_b1b;           // +0x1B
    u8 m_b1c;           // +0x1C
    u8 m_pad1D[3];      // +0x1D..+0x1F
    u32 m_u20;          // +0x20
    u32 m_u24;          // +0x24
    u32 m_u28;          // +0x28
    u32 m_u2c;          // +0x2C
    u8 m_b30;           // +0x30
    u8 m_pad31[3];      // +0x31..+0x33
    u32 m_u34;          // +0x34
};
DECOMP_OFFSET_ASSERT(RecBE, m_f00, 0x00);
DECOMP_OFFSET_ASSERT(RecBE, m_u04, 0x04);
DECOMP_OFFSET_ASSERT(RecBE, m_u08, 0x08);
DECOMP_OFFSET_ASSERT(RecBE, m_b0c, 0x0C);
DECOMP_OFFSET_ASSERT(RecBE, m_f10, 0x10);
DECOMP_OFFSET_ASSERT(RecBE, m_f14, 0x14);
DECOMP_OFFSET_ASSERT(RecBE, m_b18, 0x18);
DECOMP_OFFSET_ASSERT(RecBE, m_b1c, 0x1C);
DECOMP_OFFSET_ASSERT(RecBE, m_u20, 0x20);
DECOMP_OFFSET_ASSERT(RecBE, m_u2c, 0x2C);
DECOMP_OFFSET_ASSERT(RecBE, m_b30, 0x30);
DECOMP_OFFSET_ASSERT(RecBE, m_u34, 0x34);
DECOMP_SIZE_ASSERT(RecBE, 0x38);

bool __fastcall Different(RecBE* p, RecBE* q);

// ---------------------------------------------------------------------------
// Search helper (0x00b04aa0): scans the pointer vector at container +0x120
// (_Myfirst at +0x12C) for an element whose embedded name string equals
// `name`. Elements carry std::string members at +0x2E0 and +0x2FC; the
// +0x2E4/+0x2F8 accesses in the non-alt path are m_nameA.c_str() (this
// build's basic_string keeps _Bx at +4 and _Myres at +0x18).
// Returns true and writes the index through `out` when found.
// ---------------------------------------------------------------------------
struct ElemBE {
    u8 m_pad00[0x2E0];      // +0x00..+0x2DF
    std::string m_nameA;    // +0x2E0
    std::string m_nameB;    // +0x2FC
};
DECOMP_OFFSET_ASSERT(ElemBE, m_nameA, 0x2E0);
DECOMP_OFFSET_ASSERT(ElemBE, m_nameB, 0x2FC);

struct ContainerBE {
    u8 m_pad00[0x120];          // +0x00..+0x11F
    std::vector<ElemBE*> m_items;  // +0x120 (first pointer at +0x12C)
};
DECOMP_OFFSET_ASSERT(ContainerBE, m_items, 0x120);

bool __cdecl Find(ContainerBE* c, std::string& name, int* out, bool alt);

// ---------------------------------------------------------------------------
// Bounded wide-char copy (0x00b1ec90 family). Copies at most `count` chars
// from src to dst, stopping at NUL or after `max` chars, NUL-terminates the
// destination and reports the copied count through `out`. Returns
// 0x8007007a (ERROR_INSUFFICIENT_BUFFER) when the destination limit was hit.
// ---------------------------------------------------------------------------
template <int Tag>
struct WideCopier {
    static s32 __fastcall Copy(u32 count, wchar_t* dst, u32* out, const wchar_t* src, u32 max);
};

// ---------------------------------------------------------------------------
// Transform updater (0x00b170c0): refreshes the matrix block at +0xC0 of the
// manager sub-object from the position vector at +0x48 of the argument, then
// feeds the delta to the renderer.
// ---------------------------------------------------------------------------
struct Vec3BE {
    float x;    // +0x00
    float y;    // +0x04
    float z;    // +0x08
};
DECOMP_OFFSET_ASSERT(Vec3BE, y, 0x04);
DECOMP_OFFSET_ASSERT(Vec3BE, z, 0x08);
DECOMP_SIZE_ASSERT(Vec3BE, 0x0C);

struct Mat44BE {
    float m[16];
};

// The first word of the matrix block doubles as a state tag (-1 = dirty).
union MatStateBE {
    s32 m_state;
    Mat44BE m_mat;
};

struct SubBE {
    Mat44BE m_00;        // +0x00
    Mat44BE m_40;        // +0x40
    u8 m_pad80[0x40];     // +0x80..+0xBF (not touched here)
    MatStateBE m_c0;     // +0xC0
};
DECOMP_OFFSET_ASSERT(SubBE, m_40, 0x40);
DECOMP_OFFSET_ASSERT(SubBE, m_c0, 0xC0);
DECOMP_SIZE_ASSERT(SubBE, 0x100);

struct MgrBE {
    u8 m_pad00[0x28];     // +0x00..+0x27
    SubBE* m_28;         // +0x28
};
DECOMP_OFFSET_ASSERT(MgrBE, m_28, 0x28);

struct PosBE {
    u8 m_pad00[0x48];     // +0x00..+0x47
    Vec3BE m_48;         // +0x48
};
DECOMP_OFFSET_ASSERT(PosBE, m_48, 0x48);

struct UpdBE {
    void Apply(Mat44BE* matrix, Vec3BE* delta, int mask, float value);
};

extern "C" float g_BE_CmpX;         // 0x00cb427c
extern "C" float g_BE_CmpY;         // 0x00cb4280
extern "C" float g_BE_CmpZ;         // 0x00cb4284
extern "C" Vec3BE g_BE_DefPos;      // 0x00cb4288
extern "C" double g_BE_Scale;       // 0x00c56de8
extern "C" float g_BE_Cmd;          // 0x00c3e3ac
extern "C" MgrBE** FUN_0043e730();
extern "C" void __stdcall D3DXMatrixMultiply(Mat44BE* out, const Mat44BE* a,
                                             const Mat44BE* b);

void __stdcall UpdateBE(PosBE* p);

// ---------------------------------------------------------------------------
// Control-model lookup (0x00b0b070). The record stride is 0x5C: two
// basic_string members (+0x00, +0x1C), a float triple (+0x38..+0x40) and a
// nested std::vector<std::string> (+0x44). MSVC 9.0's std::vector keeps its
// _Myfirst/_Mylast/_Myend pointers at +0x0C/+0x10/+0x14 and its secure
// iterator proxy at +0x00 (sizeof 0x18); basic_string is 0x1C bytes with _Bx
// at +0x04 and _Myres at +0x18.
// ---------------------------------------------------------------------------
struct Rec5C {
    std::string m_name;                 // +0x00
    std::string m_extra;                // +0x1C
    float m_x;                          // +0x38
    float m_y;                          // +0x3C
    float m_z;                          // +0x40
    std::vector<std::string> m_tags;    // +0x44
};
DECOMP_OFFSET_ASSERT(Rec5C, m_name, 0x00);
DECOMP_OFFSET_ASSERT(Rec5C, m_extra, 0x1C);
DECOMP_OFFSET_ASSERT(Rec5C, m_x, 0x38);
DECOMP_OFFSET_ASSERT(Rec5C, m_y, 0x3C);
DECOMP_OFFSET_ASSERT(Rec5C, m_z, 0x40);
DECOMP_OFFSET_ASSERT(Rec5C, m_tags, 0x44);
DECOMP_SIZE_ASSERT(Rec5C, 0x5C);

struct SrcBE {
    u8 m_pad00[0x2E0];      // +0x00..+0x2DF
    std::string m_2e0;      // +0x2E0
};
DECOMP_OFFSET_ASSERT(SrcBE, m_2e0, 0x2E0);

struct CtxBE {
    u8 m_pad00[0x08];       // +0x00..+0x07
    SrcBE* m_08;            // +0x08
    u8 m_pad0C[0xD8];       // +0x0C..+0xE3
    float m_e4;             // +0xE4
};
DECOMP_OFFSET_ASSERT(CtxBE, m_08, 0x08);
DECOMP_OFFSET_ASSERT(CtxBE, m_e4, 0xE4);

extern "C" float g_BE_DeltaInit[16];     // 0x00cb4360
extern "C" void __stdcall FUN_0043dee0(void* vec);
extern "C" void __cdecl FUN_00b082d0(void* vec, const char* name);
extern "C" int __stdcall FUN_00aeb7c0(CtxBE* ctx, int arg4,
                                      const float* delta, const char* extra,
                                      std::vector<std::string>* tags);

int __cdecl LookupBE(CtxBE* ctx, std::vector<Rec5C>* candidates,
                     int arg3, int arg4);

} // namespace exe_be
