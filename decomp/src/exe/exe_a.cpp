#include "exe/exe_a.h"
#include <math.h>

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00400000..0x0041ffff clean ABI leaves (unit 1).
// no_sse2: the FP functions in this range are all x87 (fld/fstp/fchs).
// Data references pinned with explicit // RELOC: lines (exe has no .reloc).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00401570 ?Init@S1570@exe_a@@QAEPAU12@XZ size=17
exe_a::S1570* exe_a::S1570::Init() {
    m_10 = 1.0f;
    m_18 = -1;
    m_14 = -1;
    return this;
}

// FUNCTION: SpinTires.exe 0x00401590 ?Init@S1590@exe_a@@QAEXXZ size=15
void exe_a::S1590::Init() {
    m_40 = 0;
    m_20 = -1;
}

// FUNCTION: SpinTires.exe 0x004015e0 ?Get@S15e0@exe_a@@QAEPA_NPA_N@Z size=16
bool* exe_a::S15e0::Get(bool* out) {
    *out = m_flag != 0;
    return out;
}

// FUNCTION: SpinTires.exe 0x00402b20 @FUN_00402b20@4 size=10
extern "C" int __fastcall FUN_00402b20(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 2;
}

// FUNCTION: SpinTires.exe 0x00402b70 @FUN_00402b70@8 size=9
extern "C" void __fastcall FUN_00402b70(float* self, float v) {
    *self = v;
}

// FUNCTION: SpinTires.exe 0x00403780 @FUN_00403780@4 size=9
extern "C" u32 __fastcall FUN_00403780(const void* self) {
    return *(const u32*)((const u8*)self + 8) & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00403b00 @FUN_00403b00@4 size=8
extern "C" bool __fastcall FUN_00403b00(const u32* self) {
    return *self != 0;
}

// FUNCTION: SpinTires.exe 0x00403b10 _FUN_00403b10@4 size=8
// RELOC: 0x1 DIR32 _g_exe_00c9d034
extern "C" void* __stdcall FUN_00403b10(void* unused) {
    return &g_exe_00c9d034;
}

// FUNCTION: SpinTires.exe 0x00404270 @FUN_00404270@4 size=9
extern "C" bool __fastcall FUN_00404270(const s32* self) {
    return *self == -1;
}

// FUNCTION: SpinTires.exe 0x00404570 @FUN_00404570@4 size=9
// RELOC: 0x4 DIR32 _g_exe_00bece58
extern "C" void* __fastcall FUN_00404570(void** self) {
    *self = &g_exe_00bece58;
    return self;
}

// FUNCTION: SpinTires.exe 0x00404640 _FUN_00404640 size=13
extern "C" float* __cdecl FUN_00404640(float* dst, const float* src) {
    *dst = *src;
    return dst;
}

// FUNCTION: SpinTires.exe 0x00404a10 @FUN_00404a10@4 size=8
extern "C" bool __fastcall FUN_00404a10(const u8* self) {
    return *self != 0;
}

// FUNCTION: SpinTires.exe 0x00404a20 ?Set@S4a20@exe_a@@QAEPAXE@Z size=11
void* exe_a::S4a20::Set(u8 c) {
    m_c = c;
    return this;
}

// FUNCTION: SpinTires.exe 0x00405490 @FUN_00405490@4 size=10
extern "C" int __fastcall FUN_00405490(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 2;
}

// FUNCTION: SpinTires.exe 0x00405540 @FUN_00405540@4 size=10
extern "C" int __fastcall FUN_00405540(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 3;
}

// FUNCTION: SpinTires.exe 0x004056d0 @FUN_004056d0@4 size=10
extern "C" int __fastcall FUN_004056d0(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 3;
}

// FUNCTION: SpinTires.exe 0x00405960 @FUN_00405960@4 size=10
extern "C" int __fastcall FUN_00405960(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 2;
}

// FUNCTION: SpinTires.exe 0x00405ae0 @FUN_00405ae0@4 size=10
extern "C" int __fastcall FUN_00405ae0(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 2;
}

// FUNCTION: SpinTires.exe 0x00405b10 @FUN_00405b10@4 size=10
extern "C" int __fastcall FUN_00405b10(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 2;
}

// FUNCTION: SpinTires.exe 0x00405c00 ?Set@S5c00@exe_a@@QAEXE@Z size=9
void exe_a::S5c00::Set(u8 c) {
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x00405cf0 @FUN_00405cf0@4 size=10
extern "C" int __fastcall FUN_00405cf0(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 2;
}

// FUNCTION: SpinTires.exe 0x00406b20 @FUN_00406b20@4 size=11
extern "C" int __fastcall FUN_00406b20(const void* self) {
    return 1 << *(const s32*)((const u8*)self + 8);
}

// FUNCTION: SpinTires.exe 0x00408cd0 ?At@S8cd0@exe_a@@QAEPAEH@Z size=15
u8* exe_a::S8cd0::At(int i) {
    return m_ptr + 48 * i;
}

// FUNCTION: SpinTires.exe 0x00408e50 ?At@S8e50@exe_a@@QAEPAIH@Z size=12
u32* exe_a::S8e50::At(int i) {
    return m_base + i;
}

// FUNCTION: SpinTires.exe 0x00409770 @FUN_00409770@4 size=9
extern "C" u32 __fastcall FUN_00409770(const void* self) {
    return *(const u32*)((const u8*)self + 8) & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x004097f0 @FUN_004097f0@4 size=9
extern "C" u32 __fastcall FUN_004097f0(const void* self) {
    return *(const u32*)((const u8*)self + 8) & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0040a250 @FUN_0040a250@4 size=9
extern "C" u32 __fastcall FUN_0040a250(const void* self) {
    return *(const u32*)((const u8*)self + 8) & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0040a260 @FUN_0040a260@4 size=8
extern "C" void __fastcall FUN_0040a260(void* self) {
    *(u32*)((u8*)self + 4) = 0;
}

// FUNCTION: SpinTires.exe 0x0040a290 @FUN_0040a290@4 size=8
extern "C" void __fastcall FUN_0040a290(void* self) {
    *(u32*)((u8*)self + 4) = 0;
}

// FUNCTION: SpinTires.exe 0x0040a2c0 @FUN_0040a2c0@4 size=8
extern "C" void __fastcall FUN_0040a2c0(void* self) {
    *(u32*)((u8*)self + 4) = 0;
}

// FUNCTION: SpinTires.exe 0x0040aba0 ?SetInv@Saba0@exe_a@@QAEXPAM@Z size=15
void exe_a::Saba0::SetInv(float* p) {
    m_f = 1.0f / *p;
}

// FUNCTION: SpinTires.exe 0x0040b2a0 ?Set@Sb2a0@exe_a@@QAEPAU12@PAM@Z size=13
exe_a::Sb2a0* exe_a::Sb2a0::Set(float* p) {
    m_f = *p;
    return this;
}

// FUNCTION: SpinTires.exe 0x0040b510 _FUN_0040b510 size=13
// RELOC: 0x2 DIR32 _g_exe_00becf90
extern "C" void __cdecl FUN_0040b510(float* dst) {
    *dst = g_exe_00becf90;
}

// FUNCTION: SpinTires.exe 0x0040b550 ?SetInv@Sb550@exe_a@@QAEXPAM@Z size=15
void exe_a::Sb550::SetInv(float* p) {
    m_f = 1.0f / *p;
}

// FUNCTION: SpinTires.exe 0x0040b560 ?NegTo@Sb560@exe_a@@QAEXPAM@Z size=13
void exe_a::Sb560::NegTo(float* out) {
    *out = -m_f;
}

// FUNCTION: SpinTires.exe 0x0040b610 ?Clear@Sb610@exe_a@@QAEXXZ size=14
void exe_a::Sb610::Clear() {
    m_x = 0.0f;
    m_y = 0.0f;
    m_z = 0.0f;
    m_w = 0.0f;
}

// FUNCTION: SpinTires.exe 0x0040b6e0 ?Clear@Sb6e0@exe_a@@QAEXXZ size=14
void exe_a::Sb6e0::Clear() {
    m_x = 0.0f;
    m_y = 0.0f;
    m_z = 0.0f;
    m_w = 0.0f;
}

// FUNCTION: SpinTires.exe 0x0040b6f0 _FUN_0040b6f0 size=13
// RELOC: 0x2 DIR32 _g_exe_00becfa0
extern "C" void __cdecl FUN_0040b6f0(float* dst) {
    *dst = g_exe_00becfa0;
}

// FUNCTION: SpinTires.exe 0x0040bfd0 @FUN_0040bfd0@4 size=10
extern "C" bool __fastcall FUN_0040bfd0(const void* self) {
    return *(const s32*)((const u8*)self + 0x54) == 2;
}

// FUNCTION: SpinTires.exe 0x0040c8f0 _FUN_0040c8f0 size=9
// RELOC: 0x1 DIR32 _g_exe_00ccc4ac
extern "C" u32 __cdecl FUN_0040c8f0(void) {
    return *(u32*)(g_exe_00ccc4ac + 8);
}

// FUNCTION: SpinTires.exe 0x0040c900 _FUN_0040c900 size=14
// RELOC: 0x2 DIR32 _g_exe_00ccc4ac
extern "C" bool __cdecl FUN_0040c900(void) {
    return *(u32*)g_exe_00ccc4ac != 0;
}

// FUNCTION: SpinTires.exe 0x0040c930 @FUN_0040c930@4 size=10
// RELOC: 0x1 DIR32 _g_exe_00ccc4ac
extern "C" u8 __fastcall FUN_0040c930(u32 index) {
    return g_exe_00ccc4ac[index + 0x30];
}

// FUNCTION: SpinTires.exe 0x0040c940 @FUN_0040c940@4 size=11
// RELOC: 0x1 DIR32 _g_exe_00ccc4ac
extern "C" void __fastcall FUN_0040c940(u32 index) {
    g_exe_00ccc4ac[index + 0x30] = 0;
}

// FUNCTION: SpinTires.exe 0x0040c980 _FUN_0040c980 size=8
extern "C" u32 __cdecl FUN_0040c980(u32 x) {
    return x & 0x1f;
}

// FUNCTION: SpinTires.exe 0x0040f260 @FUN_0040f260@4 size=10
extern "C" int __fastcall FUN_0040f260(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 2;
}

// FUNCTION: SpinTires.exe 0x0040f840 @FUN_0040f840@4 size=10
extern "C" int __fastcall FUN_0040f840(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 2;
}

// FUNCTION: SpinTires.exe 0x0040f940 @FUN_0040f940@4 size=10
extern "C" int __fastcall FUN_0040f940(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 2;
}

// FUNCTION: SpinTires.exe 0x0040fd10 @FUN_0040fd10@4 size=10
extern "C" int __fastcall FUN_0040fd10(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 2;
}

// FUNCTION: SpinTires.exe 0x0040fd20 @FUN_0040fd20@4 size=15
extern "C" bool __fastcall FUN_0040fd20(const void* self) {
    return ((*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) & 0xfffffffc) == 0;
}

// FUNCTION: SpinTires.exe 0x0040fe30 @FUN_0040fe30@4 size=10
extern "C" int __fastcall FUN_0040fe30(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 2;
}

// FUNCTION: SpinTires.exe 0x0040fe40 @FUN_0040fe40@4 size=15
extern "C" bool __fastcall FUN_0040fe40(const void* self) {
    return ((*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) & 0xfffffffc) == 0;
}

// FUNCTION: SpinTires.exe 0x0040ff50 @FUN_0040ff50@4 size=10
extern "C" int __fastcall FUN_0040ff50(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 2;
}

// FUNCTION: SpinTires.exe 0x00410240 @FUN_00410240@4 size=9
extern "C" int __fastcall FUN_00410240(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 1;
}

// FUNCTION: SpinTires.exe 0x00410250 @FUN_00410250@4 size=15
extern "C" bool __fastcall FUN_00410250(const void* self) {
    return ((*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) & 0xfffffffe) == 0;
}

// FUNCTION: SpinTires.exe 0x00410280 @FUN_00410280@4 size=10
extern "C" int __fastcall FUN_00410280(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 8;
}

// FUNCTION: SpinTires.exe 0x004103a0 @FUN_004103a0@4 size=10
extern "C" int __fastcall FUN_004103a0(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 2;
}

// FUNCTION: SpinTires.exe 0x00410430 @FUN_00410430@4 size=10
extern "C" int __fastcall FUN_00410430(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 2;
}

// FUNCTION: SpinTires.exe 0x00410a50 @FUN_00410a50@4 size=10
extern "C" int __fastcall FUN_00410a50(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 2;
}

// FUNCTION: SpinTires.exe 0x00412830 _FUN_00412830 size=15
// RELOC: 0x1 DIR32 _g_exe_00ccd67c
// RELOC: 0x7 DIR32 _g_exe_00ccd678
extern "C" int __cdecl FUN_00412830(void) {
    return (g_exe_00ccd67c - g_exe_00ccd678) >> 3;
}

// FUNCTION: SpinTires.exe 0x00412ae0 @FUN_00412ae0@4 size=10
extern "C" int __fastcall FUN_00412ae0(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 4;
}

// FUNCTION: SpinTires.exe 0x00412af0 @FUN_00412af0@4 size=15
extern "C" bool __fastcall FUN_00412af0(const void* self) {
    return ((*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) & 0xfffffff0) == 0;
}

// FUNCTION: SpinTires.exe 0x00412d30 @FUN_00412d30@4 size=10
extern "C" int __fastcall FUN_00412d30(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 3;
}

// FUNCTION: SpinTires.exe 0x004130e0 @FUN_004130e0@4 size=10
extern "C" int __fastcall FUN_004130e0(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 6;
}

// FUNCTION: SpinTires.exe 0x00414660 @FUN_00414660@4 size=8
extern "C" bool __fastcall FUN_00414660(const u32* self) {
    return *self == 0;
}

// FUNCTION: SpinTires.exe 0x00414670 @FUN_00414670@4 size=10
extern "C" int __fastcall FUN_00414670(const void* self) {
    return (*(const s32*)((const u8*)self + 0x10) - *(const s32*)((const u8*)self + 0x0c)) >> 2;
}

// FUNCTION: SpinTires.exe 0x00415750 _FUN_00415750 size=9
// RELOC: 0x1 DIR32 _g_exe_00ccd408
extern "C" u32* __cdecl FUN_00415750(void) {
    return g_exe_00ccd408 + 2;
}

// FUNCTION: SpinTires.exe 0x00415760 _FUN_00415760 size=9
// RELOC: 0x1 DIR32 _g_exe_00ccd408
extern "C" u32* __cdecl FUN_00415760(void) {
    return g_exe_00ccd408 + 1;
}

// FUNCTION: SpinTires.exe 0x00416230 _FUN_00416230 size=9
// RELOC: 0x1 DIR32 _g_exe_00ccd488
extern "C" u32* __cdecl FUN_00416230(void) {
    return g_exe_00ccd488 + 2;
}

// FUNCTION: SpinTires.exe 0x00416240 _FUN_00416240 size=9
// RELOC: 0x1 DIR32 _g_exe_00ccd488
extern "C" u32* __cdecl FUN_00416240(void) {
    return g_exe_00ccd488 + 1;
}

// FUNCTION: SpinTires.exe 0x00416390 _FUN_00416390 size=9
// RELOC: 0x1 DIR32 _g_exe_00ccd4a8
extern "C" u32* __cdecl FUN_00416390(void) {
    return g_exe_00ccd4a8 + 2;
}

// FUNCTION: SpinTires.exe 0x004163a0 _FUN_004163a0 size=9
// RELOC: 0x1 DIR32 _g_exe_00ccd4a8
extern "C" u32* __cdecl FUN_004163a0(void) {
    return g_exe_00ccd4a8 + 1;
}

// FUNCTION: SpinTires.exe 0x00418800 _FUN_00418800 size=12
// RELOC: 0x4 DIR32 _g_exe_00ccf328
extern "C" bool __cdecl FUN_00418800(void) {
    return g_exe_00ccf328 == 0;
}

// ---------------------------------------------------------------------------
// Batch 3: x87 4-float vector ops (unit compiled /fp:precise).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x004083b0 @FUN_004083b0@4 size=33
extern "C" int __fastcall FUN_004083b0(const void* self) {
    int b = *(const s32*)((const u8*)self + 0x0c);
    if (b == 0) {
        return 0;
    }
    return (*(const s32*)((const u8*)self + 0x14) - b) / 120;
}

// FUNCTION: SpinTires.exe 0x004015a0 ?Init@S15a0@exe_a@@QAEPAU12@XZ size=27
exe_a::S15a0* exe_a::S15a0::Init() {
    m_10 = 1.0f;
    m_18 = -1;
    m_14 = -1;
    m_40 = 0;
    m_20 = -1;
    return this;
}

// FUNCTION: SpinTires.exe 0x0040b8e0 ?Set@Sb8e0@exe_a@@QAEXPBUSb880@2@@Z size=30
void exe_a::Sb8e0::Set(const Sb880* p) {
    m_10 = p->m_0;
    m_14 = p->m_4;
    m_18 = p->m_8;
    m_1c = p->m_c;
}

// FUNCTION: SpinTires.exe 0x0040b900 ?Set@Sb900@exe_a@@QAEXPBUSb880@2@@Z size=30
void exe_a::Sb900::Set(const Sb880* p) {
    m_20 = p->m_0;
    m_24 = p->m_4;
    m_28 = p->m_8;
    m_2c = p->m_c;
}

// 0x0040b920 (30B) is byte-identical to 0x0040b900 (dest +0x20) in the target
// (an /OPT:ICF-folded duplicate); it is covered by the 0x0040b900 annotation.

// FUNCTION: SpinTires.exe 0x0040b940 ?Set@Sb940@exe_a@@QAEXPBUSb880@2@@Z size=30
void exe_a::Sb940::Set(const Sb880* p) {
    m_30 = p->m_0;
    m_34 = p->m_4;
    m_38 = p->m_8;
    m_3c = p->m_c;
}

// 0x0040b960 (30B) is byte-identical to 0x0040b940 (dest +0x30) in the target
// (an /OPT:ICF-folded duplicate); it is covered by the 0x0040b940 annotation.

// FUNCTION: SpinTires.exe 0x00414200 @FUN_00414200@4 size=31
extern "C" int __fastcall FUN_00414200(const void* self) {
    int b = *(const s32*)((const u8*)self + 0x0c);
    if (b == 0) {
        return 0;
    }
    return (*(const s32*)((const u8*)self + 0x14) - b) / 24;
}

// FUNCTION: SpinTires.exe 0x00415150 @FUN_00415150@4 size=31
extern "C" int __fastcall FUN_00415150(const void* self) {
    int b = *(const s32*)((const u8*)self + 0x0c);
    if (b == 0) {
        return 0;
    }
    return (*(const s32*)((const u8*)self + 0x14) - b) / 320;
}

// FUNCTION: SpinTires.exe 0x004097c0 _FUN_004097c0 size=33
extern "C" void __cdecl FUN_004097c0(int* dst, int n, const int* src) {
    for (int i = 0; i < n; ++i) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00419d30 ?lrotate@Node19@exe_a@@QAEXPAUTree19@2@@Z size=76
void exe_a::Node19::lrotate(Tree19* tree) {
    Node19* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    if (this == tree->m_myhead->m_parent) {
        tree->m_myhead->m_parent = right;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = right;
    } else {
        m_parent->m_right = right;
    }
    right->m_left = this;
    m_parent = right;
}

// 0x00419a60 (76B) is byte-identical to 0x00419d30 (lrotate) in the target
// (an /OPT:ICF-folded duplicate); it is covered by the 0x00419d30 annotation.

// FUNCTION: SpinTires.exe 0x00419d90 ?rrotate@Node19@exe_a@@QAEXPAUTree19@2@@Z size=80
void exe_a::Node19::rrotate(Tree19* tree) {
    Node19* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    if (this == tree->m_myhead->m_parent) {
        tree->m_myhead->m_parent = left;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = left;
    } else {
        m_parent->m_left = left;
    }
    left->m_right = this;
    m_parent = left;
}

// 0x00419ac0 (80B) is byte-identical to 0x00419d90 (rrotate) in the target
// (an /OPT:ICF-folded duplicate); it is covered by the 0x00419d90 annotation.

// FUNCTION: SpinTires.exe 0x0040b660 ?Add@Svec4@exe_a@@QAEXPBU12@0@Z size=44
void exe_a::Svec4::Add(const Svec4* a, const Svec4* b) {
    m_x = a->m_x + b->m_x;
    m_y = a->m_y + b->m_y;
    m_z = a->m_z + b->m_z;
    m_w = a->m_w + b->m_w;
}

// FUNCTION: SpinTires.exe 0x0040b700 ?SetMul@Svec4@exe_a@@QAEXPBU12@PBM@Z size=53
void exe_a::Svec4::SetMul(const Svec4* a, const float* p) {
    float t = *p;
    m_x = a->m_x * t;
    m_y = a->m_y * t;
    m_z = a->m_z * t;
    m_w = a->m_w * t;
}

// FUNCTION: SpinTires.exe 0x0040b740 ?MulThis@Svec4@exe_a@@QAEXPBM@Z size=49
void exe_a::Svec4::MulThis(const float* p) {
    float t = *p;
    m_x = m_x * t;
    m_y = m_y * t;
    m_z = m_z * t;
    m_w = m_w * t;
}

// FUNCTION: SpinTires.exe 0x0040b2b0 ?AddMul@Svec4@exe_a@@QAEXPBU12@PBM@Z size=66
void exe_a::Svec4::AddMul(const Svec4* a, const float* p) {
    float t = *p;
    m_x = m_x + a->m_x * t;
    m_y = m_y + a->m_y * t;
    m_z = m_z + a->m_z * t;
    m_w = m_w + a->m_w * t;
}

// FUNCTION: SpinTires.exe 0x0040b300 ?AddMulTP@Svec4@exe_a@@QAEXPBMPBU12@@Z size=66
void exe_a::Svec4::AddMulTP(const float* p, const Svec4* a) {
    float t = *p;
    m_x = m_x + a->m_x * t;
    m_y = m_y + a->m_y * t;
    m_z = m_z + a->m_z * t;
    m_w = m_w + a->m_w * t;
}

// 0x0040b5c0 (66B) is byte-identical to 0x0040b300 (AddMulTP) in the target
// (an /OPT:ICF-folded duplicate); it is covered by the 0x0040b300 annotation.

// FUNCTION: SpinTires.exe 0x0040b570 ?SetAddMul@Svec4@exe_a@@QAEXPBU12@0PBM@Z size=70
void exe_a::Svec4::SetAddMul(const Svec4* b, const Svec4* a, const float* p) {
    float t = *p;
    m_x = b->m_x + a->m_x * t;
    m_y = b->m_y + a->m_y * t;
    m_z = b->m_z + a->m_z * t;
    m_w = b->m_w + a->m_w * t;
}

// FUNCTION: SpinTires.exe 0x0040b4c0 ?Dot@Svec4d@exe_a@@QBEXPAMPBU12@@Z size=69
// RELOC: 0x10 DIR32 _g_exe_00c56d58
void exe_a::Svec4d::Dot(float* out, const Svec4d* a) const {
    float s = m_x * a->m_x + g_exe_00c56d58;
    s = s + m_y * a->m_y;
    s = s + m_z * a->m_z;
    *out = s + m_w * a->m_w;
}

// Residue: target `fld st, dword ptr [ecx]` vs base `fld st, dword ptr [ecx+0x4]` (register/schedule: x87 evaluation order).
// FUNCTION: SpinTires.exe 0x0040b370 ?LenSq@Svec4d@exe_a@@QBEXPAM@Z size=68
// RELOC: 0x18 DIR32 _g_exe_00c56d58
void exe_a::Svec4d::LenSq(float* out) const {
    float s = m_x * m_x + g_exe_00c56d58;
    s = s + m_y * m_y;
    s = s + m_z * m_z;
    *out = s + m_w * m_w;
}

// FUNCTION: SpinTires.exe 0x00403c90 ?Dot@Svec3@exe_a@@QBEXPAMPBU12@@Z size=53
// RELOC: 0x10 DIR32 _g_exe_00c56d58
void exe_a::Svec3::Dot(float* out, const Svec3* a) const {
    float s = m_x * a->m_x + g_exe_00c56d58;
    s = s + m_y * a->m_y;
    *out = s + m_z * a->m_z;
}

// Residue: target `fld st, dword ptr [ecx]` vs base `fld st, dword ptr [ecx+0x4]` (register/schedule: x87 evaluation order).
// FUNCTION: SpinTires.exe 0x00403cd0 ?LenSq@Svec3@exe_a@@QBEXPAM@Z size=51
// RELOC: 0x15 DIR32 _g_exe_00c56d58
void exe_a::Svec3::LenSq(float* out) const {
    float s = m_x * m_x + g_exe_00c56d58;
    s = s + m_y * m_y;
    *out = s + m_z * m_z;
}

// FUNCTION: SpinTires.exe 0x0040c8c0 ?Init@Sc8c0@exe_a@@QAEPAU12@XZ size=46
exe_a::Sc8c0* exe_a::Sc8c0::Init() {
    m_0 = 0xFFFF;
    m_2 = 0;
    m_4 = 0;
    m_5 = 0;
    m_6 = 0xFFFF;
    m_8 = 0xFFFF;
    m_a = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0040b520 ?Select@Sb520@exe_a@@QAEXPBEPBM1@Z size=47
void exe_a::Sb520::Select(const u8* p, const float* a, const float* b) {
    m_f = (*p & 0x0f) != 0 ? *a : *b;
}

// ---------------------------------------------------------------------------
// Batch 2: 0x00400000..0x0041ffff leaves (part 2).
// ---------------------------------------------------------------------------

// LTCG/CRT-wrapper blocked (documented; not a standard ABI leaf repro):
//   0x004041b0 (26B): c1xx out-of-line copy of <math.h> `inline float fabsf`
//   (`(float)fabs((double)_X)`): push ebp; mov ebp,esp; and esp,-8; sub esp,8;
//   fld [ebp+8]; fabs; fstp [esp+4]; fld [esp+4]; mov esp,ebp; pop ebp; ret.
//   No pragma combination reproduces it: /fp:fast elides the float roundtrip,
//   /fp:precise+/Oy- or /Od elides the fabs instruction, and the ebp+and-esp
//   alignment frame is only emitted for _CI* FP helper calls (see 0x403b30
//   sinf / 0x403b50 cosf / 0x404150 powf wrappers in the same family).

// FUNCTION: SpinTires.exe 0x00404fa0 _FUN_00404fa0 size=26
extern "C" u32 __cdecl FUN_00404fa0(u32 a, u32 b, u32 c, u32 d) {
    return ((((b << 6) | d) << 5 | c) << 5) | a;
}

// FUNCTION: SpinTires.exe 0x00404540 ?Init@S4540@exe_a@@QAEPAU12@XZ size=18
// RELOC: 0x9 DIR32 _g_exe_00bece60
exe_a::S4540* exe_a::S4540::Init() {
    m_vt = &g_exe_00bece60;
    m_w = 1;
    return this;
}

// FUNCTION: SpinTires.exe 0x0040c2d0 @FUN_0040c2d0@8 size=24
extern "C" void __fastcall FUN_0040c2d0(void* self, u32 v) {
    u32* pcur = (u32*)((u8*)self + 0x320);
    u32 max = *(const u32*)((const u8*)self + 0x324);
    if (v < max) {
        *pcur = v;
    } else {
        *pcur = max;
    }
}

// FUNCTION: SpinTires.exe 0x0040c720 @FUN_0040c720@4 size=16
extern "C" bool __fastcall FUN_0040c720(const void* self) {
    return ((*(const s32*)((const u8*)self + 0x38) - *(const s32*)((const u8*)self + 0x34)) & 0xfffffffc) != 0;
}

// FUNCTION: SpinTires.exe 0x0040ba80 ?Set@Sba80@exe_a@@QAEXPAM@Z size=26
void exe_a::Sba80::Set(float* p) {
    m_0 = *p;
    m_4 = *p;
    m_8 = *p;
    m_c = *p;
}

// FUNCTION: SpinTires.exe 0x0040b690 ?Set@Sb690@exe_a@@QAEXMMMM@Z size=30
void exe_a::Sb690::Set(float x, float y, float z, float w) {
    m_0 = x;
    m_4 = y;
    m_8 = z;
    m_c = w;
}

// FUNCTION: SpinTires.exe 0x0040b630 ?Set@Sb630@exe_a@@QAEPAU12@MMMM@Z size=32
exe_a::Sb630* exe_a::Sb630::Set(float x, float y, float z, float w) {
    m_0 = x;
    m_4 = y;
    m_8 = z;
    m_c = w;
    return this;
}

// FUNCTION: SpinTires.exe 0x0040b880 ?Set@Sb880@exe_a@@QAEXPBU12@@Z size=29
void exe_a::Sb880::Set(const Sb880* p) {
    m_0 = p->m_0;
    m_4 = p->m_4;
    m_8 = p->m_8;
    m_c = p->m_c;
}

// FUNCTION: SpinTires.exe 0x0040b8a0 ?Set@Sb8a0@exe_a@@QAEXPBU12@@Z size=29
void exe_a::Sb8a0::Set(const Sb8a0* p) {
    m_0 = p->m_0;
    m_4 = p->m_4;
    m_8 = p->m_8;
    m_c = p->m_c;
}

// FUNCTION: SpinTires.exe 0x0040bab0 ?Set@Sbab0@exe_a@@QAEXPBU12@@Z size=29
void exe_a::Sbab0::Set(const Sbab0* p) {
    m_0 = p->m_0;
    m_4 = p->m_4;
    m_8 = p->m_8;
    m_c = p->m_c;
}

// FUNCTION: SpinTires.exe 0x0040b8c0 ?Set@Sb8c0@exe_a@@QAEXPBUSb880@2@@Z size=30
void exe_a::Sb8c0::Set(const Sb880* p) {
    m_10 = p->m_0;
    m_14 = p->m_4;
    m_18 = p->m_8;
    m_1c = p->m_c;
}

// FUNCTION: SpinTires.exe 0x0040b0c0 ?Set@Sb0c0@exe_a@@QAEXXZ size=34
// RELOC: 0x1 DIR32 _g_exe_00bed130 addend=0
// RELOC: 0x9 DIR32 _g_exe_00bed130 addend=4
// RELOC: 0x11 DIR32 _g_exe_00bed130 addend=8
// RELOC: 0x1a DIR32 _g_exe_00bed130 addend=12
void exe_a::Sb0c0::Set() {
    m_q = g_exe_00bed130;
}

// FUNCTION: SpinTires.exe 0x0040b0f0 ?Init@Sb0f0@exe_a@@QAEXXZ size=62
// RELOC: 0xe DIR32 _g_exe_00bed130 addend=0
// RELOC: 0x19 DIR32 _g_exe_00bed130 addend=4
// RELOC: 0x21 DIR32 _g_exe_00bed130 addend=8
// RELOC: 0x2a DIR32 _g_exe_00bed130 addend=12
void exe_a::Sb0f0::Init() {
    m_0 = 0.0f;
    m_4 = 0.0f;
    m_8 = 0.0f;
    m_c = 0.0f;
    m_q = g_exe_00bed130;
    for (int i = 0; i < 4; ++i) {
        m_ones[i] = 1.0f;
    }
}

// FUNCTION: SpinTires.exe 0x004015c0 ?Init@S15c0@exe_a@@QAEPAU12@XZ size=28
exe_a::S15c0* exe_a::S15c0::Init() {
    m_10 = 1.0f;
    m_18 = -1;
    m_14 = -1;
    m_40 = 0;
    m_20 = -1;
    m_50 = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x004055f0 ?Init@S55f0@exe_a@@QAEPAU12@XZ size=23
exe_a::S55f0* exe_a::S55f0::Init() {
    m_0 = 0;
    m_4 = 0;
    m_8 = (s32)0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00405b90 ?Init@S5b90@exe_a@@QAEPAU12@XZ size=23
exe_a::S5b90* exe_a::S5b90::Init() {
    m_0 = 0;
    m_4 = 0;
    m_8 = (s32)0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00405c10 ?Init@S5c10@exe_a@@QAEPAU12@XZ size=23
exe_a::S5c10* exe_a::S5c10::Init() {
    m_0 = 0;
    m_4 = 0;
    m_8 = (s32)0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00408ca0 ?Init@S8ca0@exe_a@@QAEPAU12@XZ size=23
exe_a::S8ca0* exe_a::S8ca0::Init() {
    m_0 = 0;
    m_4 = 0;
    m_8 = (s32)0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00408d70 ?Init@S8d70@exe_a@@QAEPAU12@XZ size=23
exe_a::S8d70* exe_a::S8d70::Init() {
    m_0 = 0;
    m_4 = 0;
    m_8 = (s32)0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00408e20 ?Init@S8e20@exe_a@@QAEPAU12@XZ size=23
exe_a::S8e20* exe_a::S8e20::Init() {
    m_0 = 0;
    m_4 = 0;
    m_8 = (s32)0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00410050 _FUN_00410050 size=26
// RELOC: 0x1 DIR32 _g_exe_00ccd664
// RELOC: 0x7 DIR32 _g_exe_00ccd660
// RELOC: 0x14 DIR32 _g_exe_00ccd664
extern "C" void __cdecl FUN_00410050(void) {
    if ((g_exe_00ccd664 - g_exe_00ccd660) & 0xfffffffc) {
        g_exe_00ccd664 -= 4;
    }
}

// FUNCTION: SpinTires.exe 0x00418500 _FUN_00418500 size=24
// RELOC: 0x2 DIR32 _g_exe_00ccd678
// RELOC: 0xe DIR32 _g_exe_00ccd680
extern "C" int __cdecl FUN_00418500(void) {
    if (g_exe_00ccd678 == 0) {
        return 0;
    }
    return (g_exe_00ccd680 - g_exe_00ccd678) >> 3;
}

// FUNCTION: SpinTires.exe 0x0041f6c0 _FUN_0041f6c0 size=29
// RELOC: 0x2 DIR32 _g_exe_00ccf328
// RELOC: 0xb DIR32 _g_exe_00ccf328
// RELOC: 0x14 DIR32 _g_exe_00ccf324
extern "C" void __cdecl FUN_0041f6c0(void) {
    if (g_exe_00ccf328 != 0) {
        if (--g_exe_00ccf328 == 0) {
            g_exe_00ccf324 = 0;
        }
    }
}

// FUNCTION: SpinTires.exe 0x00412a20 _FUN_00412a20 size=51
// RELOC: 0x4 DIR32 _g_exe_00ccf328
// RELOC: 0xb DIR32 _g_exe_00ccf324
// RELOC: 0x11 DIR32 _g_exe_00ccf324
// RELOC: 0x17 DIR32 _g_exe_00ccf320
// RELOC: 0x1f DIR32 _g_exe_00ccf324
// RELOC: 0x25 DIR32 _g_exe_00ccf328
// RELOC: 0x2e DIR32 _g_exe_00ccf324
extern "C" void __cdecl FUN_00412a20(void) {
    u32 z = 0;
    if (g_exe_00ccf328 != z) {
        u32 n = g_exe_00ccf324 + 1;
        g_exe_00ccf324 = n;
        if (g_exe_00ccf320 <= n) {
            g_exe_00ccf324 = z;
        }
        if (--g_exe_00ccf328 == z) {
            g_exe_00ccf324 = z;
        }
    }
}

// FUNCTION: SpinTires.exe 0x00412e60 ?At@S12e60@exe_a@@QAEPAEHH@Z size=17
u8* exe_a::S12e60::At(int x, int y) {
    return m_base + x + m_w * y;
}

// FUNCTION: SpinTires.exe 0x00418e90 ?At@S18e90@exe_a@@QAEPAEHH@Z size=17
u8* exe_a::S18e90::At(int x, int y) {
    return m_base + x + m_w * y;
}

// FUNCTION: SpinTires.exe 0x0040fad0 ?At@Sfad0@exe_a@@QAEPAEHH@Z size=20
u8* exe_a::Sfad0::At(int x, int y) {
    return m_base + (x + m_w * y) * 0x58;
}

// FUNCTION: SpinTires.exe 0x00410cd0 _FUN_00410cd0 size=30
// RELOC: 0x2 DIR32 _g_exe_00ccd438
// RELOC: 0x8 DIR32 _g_exe_00ccd434
extern "C" int __cdecl FUN_00410cd0(void) {
    return (g_exe_00ccd438 - g_exe_00ccd434) / 52;
}

// FUNCTION: SpinTires.exe 0x00411610 _FUN_00411610 size=30
// RELOC: 0x2 DIR32 _g_exe_00ccd518
// RELOC: 0x8 DIR32 _g_exe_00ccd514
extern "C" int __cdecl FUN_00411610(void) {
    return (g_exe_00ccd518 - g_exe_00ccd514) / 36;
}

// FUNCTION: SpinTires.exe 0x00411930 _FUN_00411930 size=30
// RELOC: 0x2 DIR32 _g_exe_00ccd5a4
// RELOC: 0x8 DIR32 _g_exe_00ccd5a0
extern "C" int __cdecl FUN_00411930(void) {
    return (g_exe_00ccd5a4 - g_exe_00ccd5a0) / 492;
}

// FUNCTION: SpinTires.exe 0x00411b40 _FUN_00411b40 size=30
// RELOC: 0x2 DIR32 _g_exe_00ccd5bc
// RELOC: 0x8 DIR32 _g_exe_00ccd5b8
extern "C" int __cdecl FUN_00411b40(void) {
    return (g_exe_00ccd5bc - g_exe_00ccd5b8) / 2120;
}

// FUNCTION: SpinTires.exe 0x00411d50 _FUN_00411d50 size=30
// RELOC: 0x2 DIR32 _g_exe_00ccd5d4
// RELOC: 0x8 DIR32 _g_exe_00ccd5d0
extern "C" int __cdecl FUN_00411d50(void) {
    return (g_exe_00ccd5d4 - g_exe_00ccd5d0) / 2120;
}

// FUNCTION: SpinTires.exe 0x00411f90 _FUN_00411f90 size=30
// RELOC: 0x2 DIR32 _g_exe_00ccd5ec
// RELOC: 0x8 DIR32 _g_exe_00ccd5e8
extern "C" int __cdecl FUN_00411f90(void) {
    return (g_exe_00ccd5ec - g_exe_00ccd5e8) / 88;
}

// FUNCTION: SpinTires.exe 0x004121a0 _FUN_004121a0 size=30
// RELOC: 0x2 DIR32 _g_exe_00ccd604
// RELOC: 0x8 DIR32 _g_exe_00ccd600
extern "C" int __cdecl FUN_004121a0(void) {
    return (g_exe_00ccd604 - g_exe_00ccd600) / 1608;
}

// FUNCTION: SpinTires.exe 0x004125c0 _FUN_004125c0 size=30
// RELOC: 0x2 DIR32 _g_exe_00ccd634
// RELOC: 0x8 DIR32 _g_exe_00ccd630
extern "C" int __cdecl FUN_004125c0(void) {
    return (g_exe_00ccd634 - g_exe_00ccd630) / 52;
}

// FUNCTION: SpinTires.exe 0x004182d0 _FUN_004182d0 size=35
// RELOC: 0x2 DIR32 _g_exe_00ccd634
// RELOC: 0x8 DIR32 _g_exe_00ccd630
extern "C" bool __cdecl FUN_004182d0(void) {
    return ((g_exe_00ccd634 - g_exe_00ccd630) / 52) == 0;
}

// FUNCTION: SpinTires.exe 0x00411d70 _FUN_00411d70 size=35
// RELOC: 0x2 DIR32 _g_exe_00ccd5d4
// RELOC: 0x8 DIR32 _g_exe_00ccd5d0
extern "C" bool __cdecl FUN_00411d70(void) {
    return ((g_exe_00ccd5d4 - g_exe_00ccd5d0) / 2120) == 0;
}

// FUNCTION: SpinTires.exe 0x00411350 _FUN_00411350 size=35
// RELOC: 0x2 DIR32 _g_exe_00ccd4c0
// RELOC: 0x8 DIR32 _g_exe_00ccd4bc
extern "C" bool __cdecl FUN_00411350(void) {
    return ((g_exe_00ccd4c0 - g_exe_00ccd4bc) / 196) == 0;
}

// FUNCTION: SpinTires.exe 0x004123b0 _FUN_004123b0 size=32
// RELOC: 0x2 DIR32 _g_exe_00ccd61c
// RELOC: 0x8 DIR32 _g_exe_00ccd618
extern "C" int __cdecl FUN_004123b0(void) {
    return (g_exe_00ccd61c - g_exe_00ccd618) / 60;
}

// FUNCTION: SpinTires.exe 0x004169d0 _FUN_004169d0 size=36
// RELOC: 0x1 DIR32 _g_exe_00ccd514
// RELOC: 0xc DIR32 _g_exe_00ccd51c
extern "C" int __cdecl FUN_004169d0(void) {
    if (g_exe_00ccd514 == 0) {
        return 0;
    }
    return (g_exe_00ccd51c - g_exe_00ccd514) / 36;
}

// FUNCTION: SpinTires.exe 0x00416fe0 _FUN_00416fe0 size=36
// RELOC: 0x1 DIR32 _g_exe_00ccd5a0
// RELOC: 0xc DIR32 _g_exe_00ccd5a8
extern "C" int __cdecl FUN_00416fe0(void) {
    if (g_exe_00ccd5a0 == 0) {
        return 0;
    }
    return (g_exe_00ccd5a8 - g_exe_00ccd5a0) / 492;
}

// FUNCTION: SpinTires.exe 0x004172e0 _FUN_004172e0 size=36
// RELOC: 0x1 DIR32 _g_exe_00ccd5b8
// RELOC: 0xc DIR32 _g_exe_00ccd5c0
extern "C" int __cdecl FUN_004172e0(void) {
    if (g_exe_00ccd5b8 == 0) {
        return 0;
    }
    return (g_exe_00ccd5c0 - g_exe_00ccd5b8) / 2120;
}

// FUNCTION: SpinTires.exe 0x004175e0 _FUN_004175e0 size=36
// RELOC: 0x1 DIR32 _g_exe_00ccd5d0
// RELOC: 0xc DIR32 _g_exe_00ccd5d8
extern "C" int __cdecl FUN_004175e0(void) {
    if (g_exe_00ccd5d0 == 0) {
        return 0;
    }
    return (g_exe_00ccd5d8 - g_exe_00ccd5d0) / 2120;
}

// FUNCTION: SpinTires.exe 0x004178e0 _FUN_004178e0 size=36
// RELOC: 0x1 DIR32 _g_exe_00ccd5e8
// RELOC: 0xc DIR32 _g_exe_00ccd5f0
extern "C" int __cdecl FUN_004178e0(void) {
    if (g_exe_00ccd5e8 == 0) {
        return 0;
    }
    return (g_exe_00ccd5f0 - g_exe_00ccd5e8) / 88;
}

// FUNCTION: SpinTires.exe 0x00417be0 _FUN_00417be0 size=36
// RELOC: 0x1 DIR32 _g_exe_00ccd600
// RELOC: 0xc DIR32 _g_exe_00ccd608
extern "C" int __cdecl FUN_00417be0(void) {
    if (g_exe_00ccd600 == 0) {
        return 0;
    }
    return (g_exe_00ccd608 - g_exe_00ccd600) / 1608;
}

// FUNCTION: SpinTires.exe 0x00417f30 _FUN_00417f30 size=38
// RELOC: 0x1 DIR32 _g_exe_00ccd618
// RELOC: 0xc DIR32 _g_exe_00ccd620
extern "C" int __cdecl FUN_00417f30(void) {
    if (g_exe_00ccd618 == 0) {
        return 0;
    }
    return (g_exe_00ccd620 - g_exe_00ccd618) / 60;
}

// FUNCTION: SpinTires.exe 0x00418270 _FUN_00418270 size=36
// RELOC: 0x1 DIR32 _g_exe_00ccd630
// RELOC: 0xc DIR32 _g_exe_00ccd638
extern "C" int __cdecl FUN_00418270(void) {
    if (g_exe_00ccd630 == 0) {
        return 0;
    }
    return (g_exe_00ccd638 - g_exe_00ccd630) / 52;
}

// FUNCTION: SpinTires.exe 0x00415ca0 @FUN_00415ca0@4 size=30
extern "C" int __fastcall FUN_00415ca0(const void* self) {
    int b = *(const s32*)((const u8*)self + 0x0c);
    if (b == 0) {
        return 0;
    }
    return (*(const s32*)((const u8*)self + 0x14) - b) / 12;
}

// FUNCTION: SpinTires.exe 0x004033d0 @FUN_004033d0@4 size=31
extern "C" int __fastcall FUN_004033d0(const void* self) {
    int b = *(const s32*)((const u8*)self + 0x0c);
    if (b == 0) {
        return 0;
    }
    return (*(const s32*)((const u8*)self + 0x14) - b) / 96;
}

// FUNCTION: SpinTires.exe 0x0040c140 ?Check@Sc140@exe_a@@QAE_N_N@Z size=43
// RELOC: 0xf DIR32 _g_exe_00c56e88
bool exe_a::Sc140::Check(bool arg) {
    if (arg && m_f > g_exe_00c56e88) {
        return false;
    }
    return (m_3fc & 1) != 0;
}

// LTCG custom-register blocked (documented; not a standard ABI):
//   0x00409960 / 0x004099a0 (40B): count in ECX, src pair in EDX, dst base loaded
//   from [esp+4] into EAX (read at `movl 0x4(%esp), %eax`), loop body checks the
//   ADVANCING dst (`testl %eax,%eax`) and copies 8 bytes [EDX]->[EAX] with no
//   stack cleanup (`retl`, not `ret 4`) - destination-in-EAX custom convention.

// FUNCTION: SpinTires.exe 0x00403790 _FUN_00403790 size=33
extern "C" void __cdecl FUN_00403790(int* dst, int n, const int* src) {
    for (int i = 0; i < n; ++i) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00409840 _FUN_00409840 size=33
extern "C" void __cdecl FUN_00409840(int* dst, int n, const int* src) {
    for (int i = 0; i < n; ++i) {
        dst[i] = *src;
    }
}

// Residue: target `<nop>` vs base `push esi` (register/schedule: prologue scheduling).
// FUNCTION: SpinTires.exe 0x0040fd50 @FUN_0040fd50@4 size=40
// RELOC: 0x2 DIR32 _g_exe_00ccefa8
// RELOC: 0xf DIR32 _g_exe_00ccefa4
// Scheduling residue (documented near-match): MSVC hoists `push esi` above the
// count guard (offset 6) and tail-merges the count<=0 exit into the loop-exhaust
// `or eax,-1; pop esi; ret` block, while the target saves esi at +0xc (inside the
// branch) and keeps a separate `or eax,-1; ret` block at +0x24.
extern "C" int __fastcall FUN_0040fd50(const void* self) {
    int n = g_exe_00ccefa8;
    if (n > 0) {
        int v = *(const s32*)self;
        int i = 0;
        do {
            if (g_exe_00ccefa4[i] == v) {
                return i;
            }
            ++i;
        } while (i < n);
    }
    return -1;
}


//   0x00401460 (18B): this in ECX, out float* in EAX (read at `fstps (%eax)`).
//   0x00403de0 (16B): this in ECX, out float* in EAX (read at `fadds (%eax)`).
//   0x00403df0 (11B): this in ECX, out float* in EAX (read at `fstps (%eax)`).
//   0x004046b0 (16B): out float* in EAX, two floats at [esp+4]/[esp+8].
//   0x00404fc0 (15B): out float* in EAX (`fstps 0x10(%eax)`).
//   0x0040c210 (13B): out float* in EAX, float at [esp+4] (`fstps 0x3e4(%eax)`).
//   0x0040c880 (13B): out float* in EAX, float at [esp+4] (`fstps 0xb0(%eax)`).
//   0x0040c890 (13B): out float* in EAX, float at [esp+4] (`fstps 0x288(%eax)`).
//   0x0040c8a0 (13B): out float* in EAX, float at [esp+4] (`fstps 0x28c(%eax)`).
//   0x0040c8b0 (13B): out float* in EAX, float at [esp+4] (`fstps 0x2c8(%eax)`).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Additional LTCG custom-register leaves in 0x00400000..0x0041ffff (documented
// blocked; none expressible as a standard C++ ABI in single-TU .obj mode -
// each reads EAX, EDX or ESI as an INPUT register before any write):
//   0x00403b90 (31B): vec* in EAX + float arg on stack.
//   0x00403e70 (40B): this in ECX, out float4* in EAX, arg2 at [esp+4].
//   0x004040b0 (23B) / 0x004049e0 (23B): out float4* in EAX, 3 stack floats.
//   0x00404200 (30B): out float4* in EAX, 4 stack floats, `ret 0x10`.
//   0x004043b0 (31B) / 0x004043d0 (31B) / 0x004043f0 (31B): this in ECX,
//     out float* in EAX (add / sub / scale chains).
//   0x004044b0 (43B): this in ECX, out float* in EAX (inverse-length scale).
//   0x00404650 (22B) / 0x00404670 (23B) / 0x00404690 (22B): this in ECX,
//     out float* in EAX (add / mul / sub).
//   0x00404ea0 (22B): this in ECX, out float4* in EAX (+ fldz tail).
//   0x00404110 (18B) / 0x00404130 (18B) / 0x00404220 (18B) / 0x00404250 (18B)
//     / 0x004042d0 (18B): this in ECX, out float3* in EAX.
//   0x00404280 (29B) / 0x004042a0 (29B): this in ECX, vec in EAX, FPU dot3
//     returned via `fstps (%esp); flds (%esp)`.
//   0x00404410 (79B) / 0x00404460 (79B): this in ECX, vec in EDX, out ptr at
//     [esp+0x10] (cross products with stack temps).
//   0x004090f0 (35B) / 0x00409200 (35B) / 0x00409a70 (35B) / 0x00409b40 (35B):
//     src in ECX, end in EDX, dst from [esp+4] into EAX (copy loops).
//   0x0040a600 (42B) / 0x0040aa40 (42B): begin from [esp+4] into ECX, end in
//     EDX, dst in EAX (copy loops with dst-null checks).
//   0x0040a820 (39B) / 0x0040a870 (39B) / 0x0040aa70 (42B) / 0x0040ab70 (38B):
//     dst in EAX, end in EDX, src in ECX (backward copy loops).
//   0x0040bfe0 (19B): out in EAX (`fsts 0x90(%eax)`), float at [esp+4].
//   0x0040c000 (33B): out in EAX (`fstps 0x124(%eax)`), 3 stack floats.
//   0x004035b0 (27B) / 0x004035d0 (92B) / 0x00404000 (121B): custom
//     EAX/ECX/EDX(/ESI) input conventions.
// ---------------------------------------------------------------------------
// Also blocked in range (same EAX-input custom convention, first documented
// in batch 1 of this unit):
//   0x00403540 (35B): in EAX (`fmul %st,%st(0)`), FPU result via stack spill.
//   0x00403d90 (35B): vec in EAX, this in ECX.
//   0x00403dc0 (25B): in EAX + this in ECX (sub chain).
//   0x00403f00 (25B): in EAX + this in ECX (add chain).
//   0x00403f20 (18B) / 0x00403f40 (18B): vec in EAX, out via ECX (+0x20/+0x10).
//   0x00403f60 (17B) / 0x00403fe0 (17B): out via EAX, src via ECX (copy 3).
//   0x00409960 (40B) / 0x004099a0 (40B): count in ECX, src in EDX, dst from
//     [esp+4] into EAX, `retl` with no cleanup.
//   0x0040c3a0 (17B): this in ECX, out float3 in EAX.

// ---------------------------------------------------------------------------
// Documented near-matches (annotated, not 100%):
//   ?LenSq@Svec3 (0x00403cd0, 71.5%) and ?LenSq@Svec4d (0x0040b370, 78.1%):
//     same statements as the target (`s = m_x*m_x + g; s += ...`), but the
//     MSVC x87 scheduler in this TU loads m_y BEFORE m_x (target: m_x, m_y,
//     m_z) and reloads the first partial from the stack slot (target adds it
//     from memory with `fadds`); no source spelling found that flips the
//     operand-load order (tried: temp reorder, `+=`, `(float)` casts, double
//     temp, array temp, inlined self-dot).
//   @FUN_0040fd50 (74.1%): MSVC hoists `push esi` above the count guard and
//     tail-merges the count<=0 exit into the loop-exhaust `or eax,-1; pop esi;
//     ret` block; the target saves esi inside the branch (+0xc) and keeps a
//     separate `or eax,-1; ret` block at +0x24.
// ---------------------------------------------------------------------------
