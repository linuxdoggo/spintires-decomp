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

// ---------------------------------------------------------------------------
// Family: empty (167 sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x004011c0 _FUN_004011c0 size=1
extern "C" void FUN_004011c0(void) {}
// FUNCTION: SpinTires.exe 0x004011e0 _FUN_004011e0 size=1
extern "C" void FUN_004011e0(void) {}
// FUNCTION: SpinTires.exe 0x004011f0 _FUN_004011f0 size=1
extern "C" void FUN_004011f0(void) {}
// FUNCTION: SpinTires.exe 0x004013f0 _FUN_004013f0 size=1
extern "C" void FUN_004013f0(void) {}
// FUNCTION: SpinTires.exe 0x004014f0 _FUN_004014f0 size=1
extern "C" void FUN_004014f0(void) {}
// FUNCTION: SpinTires.exe 0x00401500 _FUN_00401500 size=1
extern "C" void FUN_00401500(void) {}
// FUNCTION: SpinTires.exe 0x00401510 _FUN_00401510 size=1
extern "C" void FUN_00401510(void) {}
// FUNCTION: SpinTires.exe 0x00401520 _FUN_00401520 size=1
extern "C" void FUN_00401520(void) {}
// FUNCTION: SpinTires.exe 0x00401600 _FUN_00401600 size=1
extern "C" void FUN_00401600(void) {}
// FUNCTION: SpinTires.exe 0x00402c10 _FUN_00402c10 size=1
extern "C" void FUN_00402c10(void) {}
// FUNCTION: SpinTires.exe 0x00402c20 _FUN_00402c20 size=1
extern "C" void FUN_00402c20(void) {}
// FUNCTION: SpinTires.exe 0x00402e80 _FUN_00402e80 size=1
extern "C" void FUN_00402e80(void) {}
// FUNCTION: SpinTires.exe 0x00402f60 _FUN_00402f60 size=1
extern "C" void FUN_00402f60(void) {}
// FUNCTION: SpinTires.exe 0x00403660 _FUN_00403660 size=1
extern "C" void FUN_00403660(void) {}
// FUNCTION: SpinTires.exe 0x00403700 _FUN_00403700 size=1
extern "C" void FUN_00403700(void) {}
// FUNCTION: SpinTires.exe 0x004037d0 _FUN_004037d0 size=1
extern "C" void FUN_004037d0(void) {}
// FUNCTION: SpinTires.exe 0x00403840 _FUN_00403840 size=1
extern "C" void FUN_00403840(void) {}
// FUNCTION: SpinTires.exe 0x00403930 _FUN_00403930 size=1
extern "C" void FUN_00403930(void) {}
// FUNCTION: SpinTires.exe 0x00403a20 _FUN_00403a20 size=1
extern "C" void FUN_00403a20(void) {}
// FUNCTION: SpinTires.exe 0x00403ee0 _FUN_00403ee0 size=1
extern "C" void FUN_00403ee0(void) {}
// FUNCTION: SpinTires.exe 0x004041f0 _FUN_004041f0 size=1
extern "C" void FUN_004041f0(void) {}
// FUNCTION: SpinTires.exe 0x00404590 _FUN_00404590 size=1
extern "C" void FUN_00404590(void) {}
// FUNCTION: SpinTires.exe 0x004046f0 _FUN_004046f0 size=1
extern "C" void FUN_004046f0(void) {}
// FUNCTION: SpinTires.exe 0x00404700 _FUN_00404700 size=1
extern "C" void FUN_00404700(void) {}
// FUNCTION: SpinTires.exe 0x00404790 _FUN_00404790 size=1
extern "C" void FUN_00404790(void) {}
// FUNCTION: SpinTires.exe 0x00405350 _FUN_00405350 size=1
extern "C" void FUN_00405350(void) {}
// FUNCTION: SpinTires.exe 0x00406180 _FUN_00406180 size=1
extern "C" void FUN_00406180(void) {}
// FUNCTION: SpinTires.exe 0x00406340 _FUN_00406340 size=1
extern "C" void FUN_00406340(void) {}
// FUNCTION: SpinTires.exe 0x00406500 _FUN_00406500 size=1
extern "C" void FUN_00406500(void) {}
// FUNCTION: SpinTires.exe 0x004066e0 _FUN_004066e0 size=1
extern "C" void FUN_004066e0(void) {}
// FUNCTION: SpinTires.exe 0x00406840 _FUN_00406840 size=1
extern "C" void FUN_00406840(void) {}
// FUNCTION: SpinTires.exe 0x00406ab0 _FUN_00406ab0 size=1
extern "C" void FUN_00406ab0(void) {}
// FUNCTION: SpinTires.exe 0x00406cd0 _FUN_00406cd0 size=1
extern "C" void FUN_00406cd0(void) {}
// FUNCTION: SpinTires.exe 0x00406e00 _FUN_00406e00 size=1
extern "C" void FUN_00406e00(void) {}
// FUNCTION: SpinTires.exe 0x00407110 _FUN_00407110 size=1
extern "C" void FUN_00407110(void) {}
// FUNCTION: SpinTires.exe 0x00407b90 _FUN_00407b90 size=1
extern "C" void FUN_00407b90(void) {}
// FUNCTION: SpinTires.exe 0x00407bd0 _FUN_00407bd0 size=1
extern "C" void FUN_00407bd0(void) {}
// FUNCTION: SpinTires.exe 0x00408cc0 _FUN_00408cc0 size=1
extern "C" void FUN_00408cc0(void) {}
// FUNCTION: SpinTires.exe 0x00408d90 _FUN_00408d90 size=1
extern "C" void FUN_00408d90(void) {}
// FUNCTION: SpinTires.exe 0x00408e40 _FUN_00408e40 size=1
extern "C" void FUN_00408e40(void) {}
// FUNCTION: SpinTires.exe 0x00408ff0 _FUN_00408ff0 size=1
extern "C" void FUN_00408ff0(void) {}
// FUNCTION: SpinTires.exe 0x00409020 _FUN_00409020 size=1
extern "C" void FUN_00409020(void) {}
// FUNCTION: SpinTires.exe 0x00409050 _FUN_00409050 size=1
extern "C" void FUN_00409050(void) {}
// FUNCTION: SpinTires.exe 0x00409160 _FUN_00409160 size=1
extern "C" void FUN_00409160(void) {}
// FUNCTION: SpinTires.exe 0x00409270 _FUN_00409270 size=1
extern "C" void FUN_00409270(void) {}
// FUNCTION: SpinTires.exe 0x00409390 _FUN_00409390 size=1
extern "C" void FUN_00409390(void) {}
// FUNCTION: SpinTires.exe 0x00409430 _FUN_00409430 size=1
extern "C" void FUN_00409430(void) {}
// FUNCTION: SpinTires.exe 0x004094c0 _FUN_004094c0 size=1
extern "C" void FUN_004094c0(void) {}
// FUNCTION: SpinTires.exe 0x004095a0 _FUN_004095a0 size=1
extern "C" void FUN_004095a0(void) {}
// FUNCTION: SpinTires.exe 0x00409750 _FUN_00409750 size=1
extern "C" void FUN_00409750(void) {}
// FUNCTION: SpinTires.exe 0x00409760 _FUN_00409760 size=1
extern "C" void FUN_00409760(void) {}
// FUNCTION: SpinTires.exe 0x00409880 _FUN_00409880 size=1
extern "C" void FUN_00409880(void) {}
// FUNCTION: SpinTires.exe 0x00409a00 _FUN_00409a00 size=1
extern "C" void FUN_00409a00(void) {}
// FUNCTION: SpinTires.exe 0x00409a30 _FUN_00409a30 size=1
extern "C" void FUN_00409a30(void) {}
// FUNCTION: SpinTires.exe 0x00409aa0 _FUN_00409aa0 size=1
extern "C" void FUN_00409aa0(void) {}
// FUNCTION: SpinTires.exe 0x00409b00 _FUN_00409b00 size=1
extern "C" void FUN_00409b00(void) {}
// FUNCTION: SpinTires.exe 0x00409b70 _FUN_00409b70 size=1
extern "C" void FUN_00409b70(void) {}
// FUNCTION: SpinTires.exe 0x00409be0 _FUN_00409be0 size=1
extern "C" void FUN_00409be0(void) {}
// FUNCTION: SpinTires.exe 0x00409d50 _FUN_00409d50 size=1
extern "C" void FUN_00409d50(void) {}
// FUNCTION: SpinTires.exe 0x00409d90 _FUN_00409d90 size=1
extern "C" void FUN_00409d90(void) {}
// FUNCTION: SpinTires.exe 0x00409e00 _FUN_00409e00 size=1
extern "C" void FUN_00409e00(void) {}
// FUNCTION: SpinTires.exe 0x00409f10 _FUN_00409f10 size=1
extern "C" void FUN_00409f10(void) {}
// FUNCTION: SpinTires.exe 0x00409fa0 _FUN_00409fa0 size=1
extern "C" void FUN_00409fa0(void) {}
// FUNCTION: SpinTires.exe 0x0040a0b0 _FUN_0040a0b0 size=1
extern "C" void FUN_0040a0b0(void) {}
// FUNCTION: SpinTires.exe 0x0040a660 _FUN_0040a660 size=1
extern "C" void FUN_0040a660(void) {}
// FUNCTION: SpinTires.exe 0x0040a6e0 _FUN_0040a6e0 size=1
extern "C" void FUN_0040a6e0(void) {}
// FUNCTION: SpinTires.exe 0x0040a750 _FUN_0040a750 size=1
extern "C" void FUN_0040a750(void) {}
// FUNCTION: SpinTires.exe 0x0040a760 _FUN_0040a760 size=1
extern "C" void FUN_0040a760(void) {}
// FUNCTION: SpinTires.exe 0x0040a7a0 _FUN_0040a7a0 size=1
extern "C" void FUN_0040a7a0(void) {}
// FUNCTION: SpinTires.exe 0x0040a7d0 _FUN_0040a7d0 size=1
extern "C" void FUN_0040a7d0(void) {}
// FUNCTION: SpinTires.exe 0x0040a970 _FUN_0040a970 size=1
extern "C" void FUN_0040a970(void) {}
// FUNCTION: SpinTires.exe 0x0040b620 _FUN_0040b620 size=1
extern "C" void FUN_0040b620(void) {}
// FUNCTION: SpinTires.exe 0x0040bf90 _FUN_0040bf90 size=1
extern "C" void FUN_0040bf90(void) {}
// FUNCTION: SpinTires.exe 0x0040c310 _FUN_0040c310 size=1
extern "C" void FUN_0040c310(void) {}
// FUNCTION: SpinTires.exe 0x0040c360 _FUN_0040c360 size=1
extern "C" void FUN_0040c360(void) {}
// FUNCTION: SpinTires.exe 0x0040c370 _FUN_0040c370 size=1
extern "C" void FUN_0040c370(void) {}
// FUNCTION: SpinTires.exe 0x0040c730 _FUN_0040c730 size=1
extern "C" void FUN_0040c730(void) {}
// FUNCTION: SpinTires.exe 0x0040c740 _FUN_0040c740 size=1
extern "C" void FUN_0040c740(void) {}
// FUNCTION: SpinTires.exe 0x0040e810 _FUN_0040e810 size=1
extern "C" void FUN_0040e810(void) {}
// FUNCTION: SpinTires.exe 0x0040e8b0 _FUN_0040e8b0 size=1
extern "C" void FUN_0040e8b0(void) {}
// FUNCTION: SpinTires.exe 0x0040e8c0 _FUN_0040e8c0 size=1
extern "C" void FUN_0040e8c0(void) {}
// FUNCTION: SpinTires.exe 0x0040e8d0 _FUN_0040e8d0 size=1
extern "C" void FUN_0040e8d0(void) {}
// FUNCTION: SpinTires.exe 0x0040eab0 _FUN_0040eab0 size=1
extern "C" void FUN_0040eab0(void) {}
// FUNCTION: SpinTires.exe 0x0040ebc0 _FUN_0040ebc0 size=1
extern "C" void FUN_0040ebc0(void) {}
// FUNCTION: SpinTires.exe 0x00413800 _FUN_00413800 size=1
extern "C" void FUN_00413800(void) {}
// FUNCTION: SpinTires.exe 0x00413820 _FUN_00413820 size=1
extern "C" void FUN_00413820(void) {}
// FUNCTION: SpinTires.exe 0x00413850 _FUN_00413850 size=1
extern "C" void FUN_00413850(void) {}
// FUNCTION: SpinTires.exe 0x00413b20 _FUN_00413b20 size=1
extern "C" void FUN_00413b20(void) {}
// FUNCTION: SpinTires.exe 0x00413b60 _FUN_00413b60 size=1
extern "C" void FUN_00413b60(void) {}
// FUNCTION: SpinTires.exe 0x00413e30 _FUN_00413e30 size=1
extern "C" void FUN_00413e30(void) {}
// FUNCTION: SpinTires.exe 0x00413e50 _FUN_00413e50 size=1
extern "C" void FUN_00413e50(void) {}
// FUNCTION: SpinTires.exe 0x00414080 _FUN_00414080 size=1
extern "C" void FUN_00414080(void) {}
// FUNCTION: SpinTires.exe 0x004141f0 _FUN_004141f0 size=1
extern "C" void FUN_004141f0(void) {}
// FUNCTION: SpinTires.exe 0x00414330 _FUN_00414330 size=1
extern "C" void FUN_00414330(void) {}
// FUNCTION: SpinTires.exe 0x004143a0 _FUN_004143a0 size=1
extern "C" void FUN_004143a0(void) {}
// FUNCTION: SpinTires.exe 0x00414590 _FUN_00414590 size=1
extern "C" void FUN_00414590(void) {}
// FUNCTION: SpinTires.exe 0x004145a0 _FUN_004145a0 size=1
extern "C" void FUN_004145a0(void) {}
// FUNCTION: SpinTires.exe 0x00414650 _FUN_00414650 size=1
extern "C" void FUN_00414650(void) {}
// FUNCTION: SpinTires.exe 0x00414760 _FUN_00414760 size=1
extern "C" void FUN_00414760(void) {}
// FUNCTION: SpinTires.exe 0x00414940 _FUN_00414940 size=1
extern "C" void FUN_00414940(void) {}
// FUNCTION: SpinTires.exe 0x00414be0 _FUN_00414be0 size=1
extern "C" void FUN_00414be0(void) {}
// FUNCTION: SpinTires.exe 0x00414f60 _FUN_00414f60 size=1
extern "C" void FUN_00414f60(void) {}
// FUNCTION: SpinTires.exe 0x00415120 _FUN_00415120 size=1
extern "C" void FUN_00415120(void) {}
// FUNCTION: SpinTires.exe 0x00415420 _FUN_00415420 size=1
extern "C" void FUN_00415420(void) {}
// FUNCTION: SpinTires.exe 0x004157d0 _FUN_004157d0 size=1
extern "C" void FUN_004157d0(void) {}
// FUNCTION: SpinTires.exe 0x00415890 _FUN_00415890 size=1
extern "C" void FUN_00415890(void) {}
// FUNCTION: SpinTires.exe 0x00415ac0 _FUN_00415ac0 size=1
extern "C" void FUN_00415ac0(void) {}
// FUNCTION: SpinTires.exe 0x00415c90 _FUN_00415c90 size=1
extern "C" void FUN_00415c90(void) {}
// FUNCTION: SpinTires.exe 0x00415f20 _FUN_00415f20 size=1
extern "C" void FUN_00415f20(void) {}
// FUNCTION: SpinTires.exe 0x00415f70 _FUN_00415f70 size=1
extern "C" void FUN_00415f70(void) {}
// FUNCTION: SpinTires.exe 0x00416150 _FUN_00416150 size=1
extern "C" void FUN_00416150(void) {}
// FUNCTION: SpinTires.exe 0x004162b0 _FUN_004162b0 size=1
extern "C" void FUN_004162b0(void) {}
// FUNCTION: SpinTires.exe 0x00416410 _FUN_00416410 size=1
extern "C" void FUN_00416410(void) {}
// FUNCTION: SpinTires.exe 0x004165f0 _FUN_004165f0 size=1
extern "C" void FUN_004165f0(void) {}
// FUNCTION: SpinTires.exe 0x004169c0 _FUN_004169c0 size=1
extern "C" void FUN_004169c0(void) {}
// FUNCTION: SpinTires.exe 0x00416cb0 _FUN_00416cb0 size=1
extern "C" void FUN_00416cb0(void) {}
// FUNCTION: SpinTires.exe 0x00416fc0 _FUN_00416fc0 size=1
extern "C" void FUN_00416fc0(void) {}
// FUNCTION: SpinTires.exe 0x004172d0 _FUN_004172d0 size=1
extern "C" void FUN_004172d0(void) {}
// FUNCTION: SpinTires.exe 0x004175d0 _FUN_004175d0 size=1
extern "C" void FUN_004175d0(void) {}
// FUNCTION: SpinTires.exe 0x004178d0 _FUN_004178d0 size=1
extern "C" void FUN_004178d0(void) {}
// FUNCTION: SpinTires.exe 0x00417bd0 _FUN_00417bd0 size=1
extern "C" void FUN_00417bd0(void) {}
// FUNCTION: SpinTires.exe 0x00417f20 _FUN_00417f20 size=1
extern "C" void FUN_00417f20(void) {}
// FUNCTION: SpinTires.exe 0x00418260 _FUN_00418260 size=1
extern "C" void FUN_00418260(void) {}
// FUNCTION: SpinTires.exe 0x004184f0 _FUN_004184f0 size=1
extern "C" void FUN_004184f0(void) {}
// FUNCTION: SpinTires.exe 0x004187c0 _FUN_004187c0 size=1
extern "C" void FUN_004187c0(void) {}
// FUNCTION: SpinTires.exe 0x00418c70 _FUN_00418c70 size=1
extern "C" void FUN_00418c70(void) {}
// FUNCTION: SpinTires.exe 0x00418e60 _FUN_00418e60 size=1
extern "C" void FUN_00418e60(void) {}
// FUNCTION: SpinTires.exe 0x00419050 _FUN_00419050 size=1
extern "C" void FUN_00419050(void) {}
// FUNCTION: SpinTires.exe 0x00419220 _FUN_00419220 size=1
extern "C" void FUN_00419220(void) {}
// FUNCTION: SpinTires.exe 0x004196b0 _FUN_004196b0 size=1
extern "C" void FUN_004196b0(void) {}
// FUNCTION: SpinTires.exe 0x00419880 _FUN_00419880 size=1
extern "C" void FUN_00419880(void) {}
// FUNCTION: SpinTires.exe 0x004198a0 _FUN_004198a0 size=1
extern "C" void FUN_004198a0(void) {}
// FUNCTION: SpinTires.exe 0x004198b0 _FUN_004198b0 size=1
extern "C" void FUN_004198b0(void) {}
// FUNCTION: SpinTires.exe 0x00419b80 _FUN_00419b80 size=1
extern "C" void FUN_00419b80(void) {}
// FUNCTION: SpinTires.exe 0x00419e60 _FUN_00419e60 size=1
extern "C" void FUN_00419e60(void) {}
// FUNCTION: SpinTires.exe 0x0041a180 _FUN_0041a180 size=1
extern "C" void FUN_0041a180(void) {}
// FUNCTION: SpinTires.exe 0x0041a380 _FUN_0041a380 size=1
extern "C" void FUN_0041a380(void) {}
// FUNCTION: SpinTires.exe 0x0041a450 _FUN_0041a450 size=1
extern "C" void FUN_0041a450(void) {}
// FUNCTION: SpinTires.exe 0x0041a530 _FUN_0041a530 size=1
extern "C" void FUN_0041a530(void) {}
// FUNCTION: SpinTires.exe 0x0041a630 _FUN_0041a630 size=1
extern "C" void FUN_0041a630(void) {}
// FUNCTION: SpinTires.exe 0x0041ac20 _FUN_0041ac20 size=1
extern "C" void FUN_0041ac20(void) {}
// FUNCTION: SpinTires.exe 0x0041ad50 _FUN_0041ad50 size=1
extern "C" void FUN_0041ad50(void) {}
// FUNCTION: SpinTires.exe 0x0041b540 _FUN_0041b540 size=1
extern "C" void FUN_0041b540(void) {}
// FUNCTION: SpinTires.exe 0x0041b9f0 _FUN_0041b9f0 size=1
extern "C" void FUN_0041b9f0(void) {}
// FUNCTION: SpinTires.exe 0x0041ba20 _FUN_0041ba20 size=1
extern "C" void FUN_0041ba20(void) {}
// FUNCTION: SpinTires.exe 0x0041ba40 _FUN_0041ba40 size=1
extern "C" void FUN_0041ba40(void) {}
// FUNCTION: SpinTires.exe 0x0041bbe0 _FUN_0041bbe0 size=1
extern "C" void FUN_0041bbe0(void) {}
// FUNCTION: SpinTires.exe 0x0041bd00 _FUN_0041bd00 size=1
extern "C" void FUN_0041bd00(void) {}
// FUNCTION: SpinTires.exe 0x0041be20 _FUN_0041be20 size=1
extern "C" void FUN_0041be20(void) {}
// FUNCTION: SpinTires.exe 0x0041c2a0 _FUN_0041c2a0 size=1
extern "C" void FUN_0041c2a0(void) {}
// FUNCTION: SpinTires.exe 0x0041c470 _FUN_0041c470 size=1
extern "C" void FUN_0041c470(void) {}
// FUNCTION: SpinTires.exe 0x0041c490 _FUN_0041c490 size=1
extern "C" void FUN_0041c490(void) {}
// FUNCTION: SpinTires.exe 0x0041c660 _FUN_0041c660 size=1
extern "C" void FUN_0041c660(void) {}
// FUNCTION: SpinTires.exe 0x0041c7b0 _FUN_0041c7b0 size=1
extern "C" void FUN_0041c7b0(void) {}
// FUNCTION: SpinTires.exe 0x0041cc60 _FUN_0041cc60 size=1
extern "C" void FUN_0041cc60(void) {}
// FUNCTION: SpinTires.exe 0x0041cc90 _FUN_0041cc90 size=1
extern "C" void FUN_0041cc90(void) {}
// FUNCTION: SpinTires.exe 0x0041ccf0 _FUN_0041ccf0 size=1
extern "C" void FUN_0041ccf0(void) {}
// FUNCTION: SpinTires.exe 0x0041d080 _FUN_0041d080 size=1
extern "C" void FUN_0041d080(void) {}
// FUNCTION: SpinTires.exe 0x0041d510 _FUN_0041d510 size=1
extern "C" void FUN_0041d510(void) {}
// FUNCTION: SpinTires.exe 0x0041d530 _FUN_0041d530 size=1
extern "C" void FUN_0041d530(void) {}
// FUNCTION: SpinTires.exe 0x0041d590 _FUN_0041d590 size=1
extern "C" void FUN_0041d590(void) {}
// FUNCTION: SpinTires.exe 0x0041d980 _FUN_0041d980 size=1
extern "C" void FUN_0041d980(void) {}
// FUNCTION: SpinTires.exe 0x0041dd70 _FUN_0041dd70 size=1
extern "C" void FUN_0041dd70(void) {}
// FUNCTION: SpinTires.exe 0x0041f3a0 _FUN_0041f3a0 size=1
extern "C" void FUN_0041f3a0(void) {}
// FUNCTION: SpinTires.exe 0x0041f7a0 _FUN_0041f7a0 size=1
extern "C" void FUN_0041f7a0(void) {}
// FUNCTION: SpinTires.exe 0x0041fd40 _FUN_0041fd40 size=1
extern "C" void FUN_0041fd40(void) {}

// ---------------------------------------------------------------------------
// Family: retN (5 sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x004011b0 _FUN_004011b0@4 size=3
extern "C" void __stdcall FUN_004011b0(void* a) {}
// FUNCTION: SpinTires.exe 0x004012d0 _FUN_004012d0@4 size=3
extern "C" void __stdcall FUN_004012d0(void* a) {}
// FUNCTION: SpinTires.exe 0x00401660 _FUN_00401660@4 size=3
extern "C" void __stdcall FUN_00401660(void* a) {}
// FUNCTION: SpinTires.exe 0x004050e0 _FUN_004050e0@4 size=3
extern "C" void __stdcall FUN_004050e0(void* a) {}
// FUNCTION: SpinTires.exe 0x0040c760 _FUN_0040c760@4 size=3
extern "C" void __stdcall FUN_0040c760(void* a) {}

// ---------------------------------------------------------------------------
// Family: const (0 sites).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Family: thiscopy (19 sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00401200 @FUN_00401200@4 size=3
extern "C" void* __fastcall FUN_00401200(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x004014a0 @FUN_004014a0@4 size=3
extern "C" void* __fastcall FUN_004014a0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00402b60 @FUN_00402b60@4 size=3
extern "C" void* __fastcall FUN_00402b60(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x004040d0 @FUN_004040d0@4 size=3
extern "C" void* __fastcall FUN_004040d0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00404620 @FUN_00404620@4 size=3
extern "C" void* __fastcall FUN_00404620(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00404630 @FUN_00404630@4 size=3
extern "C" void* __fastcall FUN_00404630(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00404a00 @FUN_00404a00@4 size=3
extern "C" void* __fastcall FUN_00404a00(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x0040b130 @FUN_0040b130@4 size=3
extern "C" void* __fastcall FUN_0040b130(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x0040b6b0 @FUN_0040b6b0@4 size=3
extern "C" void* __fastcall FUN_0040b6b0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x0040b780 @FUN_0040b780@4 size=3
extern "C" void* __fastcall FUN_0040b780(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x0040b7a0 @FUN_0040b7a0@4 size=3
extern "C" void* __fastcall FUN_0040b7a0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x0040b7b0 @FUN_0040b7b0@4 size=3
extern "C" void* __fastcall FUN_0040b7b0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x0040ba60 @FUN_0040ba60@4 size=3
extern "C" void* __fastcall FUN_0040ba60(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x0040ba70 @FUN_0040ba70@4 size=3
extern "C" void* __fastcall FUN_0040ba70(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x0040e460 @FUN_0040e460@4 size=3
extern "C" void* __fastcall FUN_0040e460(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x0040e8e0 @FUN_0040e8e0@4 size=3
extern "C" void* __fastcall FUN_0040e8e0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x0040ead0 @FUN_0040ead0@4 size=3
extern "C" void* __fastcall FUN_0040ead0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x0040eae0 @FUN_0040eae0@4 size=3
extern "C" void* __fastcall FUN_0040eae0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x0040eaf0 @FUN_0040eaf0@4 size=3
extern "C" void* __fastcall FUN_0040eaf0(void* self) { return self; }

// ---------------------------------------------------------------------------
// Family: lea (17 sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x004011d0 @FUN_004011d0@4 size=4
extern "C" u8* __fastcall FUN_004011d0(void* self) { return (u8*)self + 0x6c; }
// FUNCTION: SpinTires.exe 0x00401210 @FUN_00401210@4 size=4
extern "C" u8* __fastcall FUN_00401210(void* self) { return (u8*)self + 0x10; }
// FUNCTION: SpinTires.exe 0x00401220 @FUN_00401220@4 size=7
extern "C" u8* __fastcall FUN_00401220(void* self) { return (u8*)self + 0xd0; }
// FUNCTION: SpinTires.exe 0x00401530 @FUN_00401530@4 size=7
extern "C" u8* __fastcall FUN_00401530(void* self) { return (u8*)self + 0xe0; }
// FUNCTION: SpinTires.exe 0x00401540 @FUN_00401540@4 size=7
extern "C" u8* __fastcall FUN_00401540(void* self) { return (u8*)self + 0xf0; }
// FUNCTION: SpinTires.exe 0x00401550 @FUN_00401550@4 size=7
extern "C" u8* __fastcall FUN_00401550(void* self) { return (u8*)self + 0x1b0; }
// FUNCTION: SpinTires.exe 0x0040b790 @FUN_0040b790@4 size=4
extern "C" u8* __fastcall FUN_0040b790(void* self) { return (u8*)self + 0x30; }
// FUNCTION: SpinTires.exe 0x0040b7c0 @FUN_0040b7c0@4 size=4
extern "C" u8* __fastcall FUN_0040b7c0(void* self) { return (u8*)self + 0x10; }
// FUNCTION: SpinTires.exe 0x0040b7d0 @FUN_0040b7d0@4 size=4
extern "C" u8* __fastcall FUN_0040b7d0(void* self) { return (u8*)self + 0x10; }
// FUNCTION: SpinTires.exe 0x0040b7e0 @FUN_0040b7e0@4 size=4
extern "C" u8* __fastcall FUN_0040b7e0(void* self) { return (u8*)self + 0x20; }
// FUNCTION: SpinTires.exe 0x0040b7f0 @FUN_0040b7f0@4 size=4
extern "C" u8* __fastcall FUN_0040b7f0(void* self) { return (u8*)self + 0x20; }
// FUNCTION: SpinTires.exe 0x0040b860 @FUN_0040b860@4 size=4
extern "C" u8* __fastcall FUN_0040b860(void* self) { return (u8*)self + 0x30; }
// FUNCTION: SpinTires.exe 0x0040b870 @FUN_0040b870@4 size=4
extern "C" u8* __fastcall FUN_0040b870(void* self) { return (u8*)self + 0x30; }
// FUNCTION: SpinTires.exe 0x0040c330 @FUN_0040c330@4 size=4
extern "C" u8* __fastcall FUN_0040c330(void* self) { return (u8*)self + 0x14; }
// FUNCTION: SpinTires.exe 0x0040c350 @FUN_0040c350@4 size=4
extern "C" u8* __fastcall FUN_0040c350(void* self) { return (u8*)self + 0x10; }
// FUNCTION: SpinTires.exe 0x0040c390 @FUN_0040c390@4 size=7
extern "C" u8* __fastcall FUN_0040c390(void* self) { return (u8*)self + 0xe0; }
// FUNCTION: SpinTires.exe 0x0040c960 @FUN_0040c960@4 size=7
extern "C" u8* __fastcall FUN_0040c960(void* self) { return (u8*)self + 0x1c0; }

// ---------------------------------------------------------------------------
// Family: field (8 sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00401380 @FUN_00401380@4 size=4
extern "C" u32 __fastcall FUN_00401380(const void* self) { return *(const u32*)((const u8*)self + 0x8); }
// FUNCTION: SpinTires.exe 0x00404a50 @FUN_00404a50@4 size=4
extern "C" u32 __fastcall FUN_00404a50(const void* self) { return *(const u32*)((const u8*)self + 0x2c); }
// FUNCTION: SpinTires.exe 0x00404e30 @FUN_00404e30@4 size=4
extern "C" u32 __fastcall FUN_00404e30(const void* self) { return *(const u32*)((const u8*)self + 0x14); }
// FUNCTION: SpinTires.exe 0x00404e40 @FUN_00404e40@4 size=4
extern "C" u32 __fastcall FUN_00404e40(const void* self) { return *(const u32*)((const u8*)self + 0x18); }
// FUNCTION: SpinTires.exe 0x00408e60 @FUN_00408e60@4 size=4
extern "C" u32 __fastcall FUN_00408e60(const void* self) { return *(const u32*)((const u8*)self + 0x4); }
// FUNCTION: SpinTires.exe 0x0040c320 @FUN_0040c320@4 size=4
extern "C" u32 __fastcall FUN_0040c320(const void* self) { return *(const u32*)((const u8*)self + 0x8); }
// FUNCTION: SpinTires.exe 0x0040c340 @FUN_0040c340@4 size=4
extern "C" u32 __fastcall FUN_0040c340(const void* self) { return *(const u32*)((const u8*)self + 0x8); }
// FUNCTION: SpinTires.exe 0x0040c380 @FUN_0040c380@4 size=4
extern "C" u32 __fastcall FUN_0040c380(const void* self) { return *(const u32*)((const u8*)self + 0x8); }

// ---------------------------------------------------------------------------
// Family: fld0 (3 sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00402b80 @FUN_00402b80@4 size=3
extern "C" float __fastcall FUN_00402b80(const void* self) { return *(const float*)self; }
// FUNCTION: SpinTires.exe 0x00403d60 @FUN_00403d60@4 size=3
extern "C" float __fastcall FUN_00403d60(const void* self) { return *(const float*)self; }
// FUNCTION: SpinTires.exe 0x0040baa0 @FUN_0040baa0@4 size=3
extern "C" float __fastcall FUN_0040baa0(const void* self) { return *(const float*)self; }

// FUNCTION: SpinTires.exe 0x00404560 @FUN_00404560@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_00404560(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x004045a0 @FUN_004045a0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_004045a0(void* self) { *(void**)self = &g_exe_00bece58; }

// FUNCTION: SpinTires.exe 0x0040c750 _FUN_0040c750 size=3
extern "C" bool __cdecl FUN_0040c750(void) { return false; }


namespace exe_a {
// 0x00404c40: byte flag at +0x90; stored from the inverted bool argument.
struct S4c40 {
    u8 pad00[0x90];           // +0x00..+0x8F
    bool m_90;                // +0x90
    void Set(bool b);
};
DECOMP_OFFSET_ASSERT(S4c40, m_90, 0x90);
}

// FUNCTION: SpinTires.exe 0x00404c40 ?Set@S4c40@exe_a@@QAEX_N@Z size=17
void exe_a::S4c40::Set(bool b) {
    m_90 = !b;
}

namespace exe_a {
// 0x004014b0: four floats; Set(a,b) stores a, b, a-b and 1/(a-b) (0 when equal).
struct S14b0 {
    float m_0;                // +0x00
    float m_4;                // +0x04
    float m_8;                // +0x08
    float m_c;                // +0x0C
    void Set(float a, float b);
};
DECOMP_OFFSET_ASSERT(S14b0, m_0, 0x00);
DECOMP_OFFSET_ASSERT(S14b0, m_4, 0x04);
DECOMP_OFFSET_ASSERT(S14b0, m_8, 0x08);
DECOMP_OFFSET_ASSERT(S14b0, m_c, 0x0C);
DECOMP_SIZE_ASSERT(S14b0, 0x10);
}

// Residue: x87 compare scheduling -- target `fldz; fucomp` (pops the 0) and a
// fresh `fstp st(0); fldz` in the zero branch; base keeps a duplicated 0
// (`fld st(0); fucomp st, st(2)`) for reuse. First differing instruction:
// `fucomp` vs `fld st, st(0)` at +0x1a (register/schedule: x87 evaluation order).
// FUNCTION: SpinTires.exe 0x004014b0 ?Set@S14b0@exe_a@@QAEXMM@Z size=57
void exe_a::S14b0::Set(float a, float b) {
    m_0 = a;
    m_4 = b;
    float d = b - a;
    m_8 = d;
    if (d == 0.0f) {
        m_c = 0.0f;
    } else {
        m_c = 1.0f / d;
    }
}

// Residue: target spills the clamped result to [esp+4] and reloads it
// (`fstps 0x4(%esp); flds 0x4(%esp)`) on both exits (50B); base returns the
// value still in st0 (34B). First differing instruction: the missing
// `fstp dword ptr [esp+0x4], st` before each `ret` (register/schedule).
// FUNCTION: SpinTires.exe 0x00403500 _FUN_00403500 size=50
extern "C" float __cdecl FUN_00403500(float x) {
    if (x < 0.0f) return 0.0f;
    if (x > 1.0f) return 1.0f;
    return x;
}

// ---------------------------------------------------------------------------
// Family: constant return (`mov eax, imm32; ret`, 6 B sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00402c30 _FUN_00402c30 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_00402c30(void) { return 0xccefb0u; }
// FUNCTION: SpinTires.exe 0x00402e90 _FUN_00402e90 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_00402e90(void) { return 0xccefb4u; }
// FUNCTION: SpinTires.exe 0x00402f50 _FUN_00402f50 size=6
extern "C" u32 __cdecl FUN_00402f50(void) { return 0x2aaaaaau; }
// FUNCTION: SpinTires.exe 0x00403420 _FUN_00403420 size=6
extern "C" u32 __cdecl FUN_00403420(void) { return 0x2aaaaaau; }
// FUNCTION: SpinTires.exe 0x00403b20 _FUN_00403b20 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_00403b20(void) { return 0xccefb8u; }
// FUNCTION: SpinTires.exe 0x004068e0 _FUN_004068e0 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_004068e0(void) { return 0xccefc0u; }
// FUNCTION: SpinTires.exe 0x00406cc0 _FUN_00406cc0 size=6
extern "C" u32 __cdecl FUN_00406cc0(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00406df0 _FUN_00406df0 size=6
extern "C" u32 __cdecl FUN_00406df0(void) { return 0x1fffffffu; }
// FUNCTION: SpinTires.exe 0x00407100 _FUN_00407100 size=6
extern "C" u32 __cdecl FUN_00407100(void) { return 0x1fffffffu; }
// FUNCTION: SpinTires.exe 0x00407410 _FUN_00407410 size=6
extern "C" u32 __cdecl FUN_00407410(void) { return 0x2222222u; }
// FUNCTION: SpinTires.exe 0x00407bc0 _FUN_00407bc0 size=6
extern "C" u32 __cdecl FUN_00407bc0(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00408290 _FUN_00408290 size=6
extern "C" u32 __cdecl FUN_00408290(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x004082a0 _FUN_004082a0 size=6
extern "C" u32 __cdecl FUN_004082a0(void) { return 0x1fffffffu; }
// FUNCTION: SpinTires.exe 0x00408440 _FUN_00408440 size=6
extern "C" u32 __cdecl FUN_00408440(void) { return 0x2222222u; }
// FUNCTION: SpinTires.exe 0x00408480 _FUN_00408480 size=6
extern "C" u32 __cdecl FUN_00408480(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00408550 _FUN_00408550 size=6
extern "C" u32 __cdecl FUN_00408550(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00408a60 _FUN_00408a60 size=6
extern "C" u32 __cdecl FUN_00408a60(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0040b0b0 _FUN_0040b0b0 size=6
extern "C" u32 __cdecl FUN_0040b0b0(void) { return 0xbed130u; }
// FUNCTION: SpinTires.exe 0x004136d0 _FUN_004136d0 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_004136d0(void) { return 0xccefe8u; }
// FUNCTION: SpinTires.exe 0x00414680 _FUN_00414680 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_00414680(void) { return 0xccefecu; }
// FUNCTION: SpinTires.exe 0x00414690 _FUN_00414690 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_00414690(void) { return 0xcceff0u; }
// FUNCTION: SpinTires.exe 0x004146a0 _FUN_004146a0 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_004146a0(void) { return 0xcceff4u; }
// FUNCTION: SpinTires.exe 0x004146b0 _FUN_004146b0 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_004146b0(void) { return 0xcceff8u; }
// FUNCTION: SpinTires.exe 0x00414770 _FUN_00414770 size=6
extern "C" u32 __cdecl FUN_00414770(void) { return 0xcceffcu; }
// FUNCTION: SpinTires.exe 0x00414bf0 _FUN_00414bf0 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_00414bf0(void) { return 0xccf000u; }
// FUNCTION: SpinTires.exe 0x00414c00 _FUN_00414c00 size=6
extern "C" u32 __cdecl FUN_00414c00(void) { return 0xccf004u; }
// FUNCTION: SpinTires.exe 0x00414c10 _FUN_00414c10 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_00414c10(void) { return 0xccf008u; }
// FUNCTION: SpinTires.exe 0x00414c20 _FUN_00414c20 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_00414c20(void) { return 0xccf00cu; }
// FUNCTION: SpinTires.exe 0x00415130 _FUN_00415130 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_00415130(void) { return 0xccf010u; }
// FUNCTION: SpinTires.exe 0x00415140 _FUN_00415140 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_00415140(void) { return 0xccf014u; }
// FUNCTION: SpinTires.exe 0x00419900 _FUN_00419900 size=6
extern "C" u32 __cdecl FUN_00419900(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00419bd0 _FUN_00419bd0 size=6
extern "C" u32 __cdecl FUN_00419bd0(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00419ea0 _FUN_00419ea0 size=6
extern "C" u32 __cdecl FUN_00419ea0(void) { return 0x1af286bu; }
// FUNCTION: SpinTires.exe 0x0041a170 _FUN_0041a170 size=6
extern "C" u32 __cdecl FUN_0041a170(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0041a280 _FUN_0041a280 size=6
extern "C" u32 __cdecl FUN_0041a280(void) { return 0xaaaaaaau; }
// FUNCTION: SpinTires.exe 0x0041a370 _FUN_0041a370 size=6
extern "C" u32 __cdecl FUN_0041a370(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0041a440 _FUN_0041a440 size=6
extern "C" u32 __cdecl FUN_0041a440(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0041a520 _FUN_0041a520 size=6
extern "C" u32 __cdecl FUN_0041a520(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0041a620 _FUN_0041a620 size=6
extern "C" u32 __cdecl FUN_0041a620(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0041a910 _FUN_0041a910 size=6
extern "C" u32 __cdecl FUN_0041a910(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0041ac10 _FUN_0041ac10 size=6
extern "C" u32 __cdecl FUN_0041ac10(void) { return 0x7fffffffu; }
// FUNCTION: SpinTires.exe 0x0041ad40 _FUN_0041ad40 size=6
extern "C" u32 __cdecl FUN_0041ad40(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0041b100 _FUN_0041b100 size=6
extern "C" u32 __cdecl FUN_0041b100(void) { return 0xccccccu; }
// FUNCTION: SpinTires.exe 0x0041ba30 _FUN_0041ba30 size=6
extern "C" u32 __cdecl FUN_0041ba30(void) { return 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0041bbd0 _FUN_0041bbd0 size=6
extern "C" u32 __cdecl FUN_0041bbd0(void) { return 0x4924924u; }
// FUNCTION: SpinTires.exe 0x0041bcf0 _FUN_0041bcf0 size=6
extern "C" u32 __cdecl FUN_0041bcf0(void) { return 0x4ec4ec4u; }
// FUNCTION: SpinTires.exe 0x0041be10 _FUN_0041be10 size=6
extern "C" u32 __cdecl FUN_0041be10(void) { return 0x15555555u; }
// FUNCTION: SpinTires.exe 0x0041c1c0 _FUN_0041c1c0 size=6
extern "C" u32 __cdecl FUN_0041c1c0(void) { return 0x2222222u; }
// FUNCTION: SpinTires.exe 0x0041c6b0 _FUN_0041c6b0 size=6
extern "C" u32 __cdecl FUN_0041c6b0(void) { return 0x14e5e0au; }
// FUNCTION: SpinTires.exe 0x0041cce0 _FUN_0041cce0 size=6
extern "C" u32 __cdecl FUN_0041cce0(void) { return 0x71c71c7u; }
// FUNCTION: SpinTires.exe 0x0041d580 _FUN_0041d580 size=6
extern "C" u32 __cdecl FUN_0041d580(void) { return 0x853408u; }
// FUNCTION: SpinTires.exe 0x0041d970 _FUN_0041d970 size=6
extern "C" u32 __cdecl FUN_0041d970(void) { return 0x1ee9c7u; }
// FUNCTION: SpinTires.exe 0x0041dd60 _FUN_0041dd60 size=6
extern "C" u32 __cdecl FUN_0041dd60(void) { return 0x1ee9c7u; }
// FUNCTION: SpinTires.exe 0x0041e150 _FUN_0041e150 size=6
extern "C" u32 __cdecl FUN_0041e150(void) { return 0x2e8ba2eu; }
// FUNCTION: SpinTires.exe 0x0041e5e0 _FUN_0041e5e0 size=6
extern "C" u32 __cdecl FUN_0041e5e0(void) { return 0x28c197u; }
// FUNCTION: SpinTires.exe 0x0041eaa0 _FUN_0041eaa0 size=6
extern "C" u32 __cdecl FUN_0041eaa0(void) { return 0x4444444u; }
// FUNCTION: SpinTires.exe 0x0041ef30 _FUN_0041ef30 size=6
extern "C" u32 __cdecl FUN_0041ef30(void) { return 0x4ec4ec4u; }
// FUNCTION: SpinTires.exe 0x0041f390 _FUN_0041f390 size=6
extern "C" u32 __cdecl FUN_0041f390(void) { return 0x1fffffffu; }
// FUNCTION: SpinTires.exe 0x0041f6b0 _FUN_0041f6b0 size=6
extern "C" u32 __cdecl FUN_0041f6b0(void) { return 0x15555555u; }
// FUNCTION: SpinTires.exe 0x0041f7e0 _FUN_0041f7e0 size=6
extern "C" u32 __cdecl FUN_0041f7e0(void) { return 0x9249249u; }
// FUNCTION: SpinTires.exe 0x0041fd30 _FUN_0041fd30 size=6
extern "C" u32 __cdecl FUN_0041fd30(void) { return 0x1fffffffu; }

// ---------------------------------------------------------------------------
// Wave 28: standalone exact-twin harvest. Each body below is byte-identical to
// an already-MATCHed template elsewhere in SpinTires.exe (same raw operand
// bytes, hence the same RELOC offsets and data/import targets).
// ---------------------------------------------------------------------------

extern "C" unsigned long g_TlsIdx_00CBA834;  // SpinTires.exe 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// FUNCTION: SpinTires.exe 0x00401670 _FUN_00401670@8 size=5
extern "C" int __stdcall FUN_00401670(int, int) { return 0; }

// FUNCTION: SpinTires.exe 0x004050f0 _FUN_004050f0@8 size=5
extern "C" int __stdcall FUN_004050f0(int, int) { return 0; }

// FUNCTION: SpinTires.exe 0x00404770 _FUN_00404770 size=1
extern "C" void FUN_00404770(void) {}

// FUNCTION: SpinTires.exe 0x00407950 _FUN_00407950 size=4
extern "C" int FUN_00407950(void) { return -1; }

namespace exe_a {

struct VtblCtor28 { void* m_vt; VtblCtor28(int arg); };
// FUNCTION: SpinTires.exe 0x00404580 ??0VtblCtor28@exe_a@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 _g_exe_00bece58
VtblCtor28::VtblCtor28(int) { m_vt = &g_exe_00bece58; }

struct TlsKey28 { unsigned long m_key; void* Get() const; };
// FUNCTION: SpinTires.exe 0x00404a30 ?Get@TlsKey28@exe_a@@QBEPAXXZ size=10
// RELOC: 0x5 DIR32 __imp__TlsGetValue@4
void* TlsKey28::Get() const { return TlsGetValue(m_key); }

struct Q2_28 { int v[2]; };
DECOMP_SIZE_ASSERT(Q2_28, 8);

struct QuadCopySrc28 { u32 m_v[4]; };
DECOMP_SIZE_ASSERT(QuadCopySrc28, 16);
struct QuadCopy28 { u8 m_pad[0x30]; u32 m_v[4]; void copy4(const QuadCopySrc28* src); };
DECOMP_SIZE_ASSERT(QuadCopy28, 0x40);
DECOMP_OFFSET_ASSERT(QuadCopy28, m_v, 0x30);

} // namespace exe_a

// FUNCTION: SpinTires.exe 0x0040b800 _FUN_0040b800 size=38
extern "C" void __cdecl FUN_0040b800(exe_a::Q2_28* dst, const exe_a::Q2_28* src) {
    for (int i = 0; i != 2; ++i) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x0040b960 ?copy4@QuadCopy28@exe_a@@QAEXPBUQuadCopySrc28@2@@Z size=30
void exe_a::QuadCopy28::copy4(const QuadCopySrc28* src) {
    m_v[0] = src->m_v[0];
    m_v[1] = src->m_v[1];
    m_v[2] = src->m_v[2];
    m_v[3] = src->m_v[3];
}

// ---------------------------------------------------------------------------
// Wave 28: TLS-backed dispatch twins (0x00cba834 TLS index, TlsGetValue IAT
// at 0x00beb1e0) and global-allocator release twins (0x00c9d034).
// ---------------------------------------------------------------------------
namespace exe_a {

struct TlsVtable28;
struct TlsObj28 {
    TlsVtable28* m_vt;
    void* Set(short arg);
    void Notify(void* p, u16 w);
};
struct TlsVtable28 {
    u8 m_pad00[4];
    void* (__thiscall TlsObj28::*m_set)(short);        // +0x04
    void (__thiscall TlsObj28::*m_notify)(void*, u16); // +0x08
};
DECOMP_OFFSET_ASSERT(TlsVtable28, m_set, 0x04);
DECOMP_OFFSET_ASSERT(TlsVtable28, m_notify, 0x08);
struct TlsContext28 {
    u8 m_pad00[0x2c];
    TlsObj28* m_obj; // +0x2c
};
DECOMP_OFFSET_ASSERT(TlsContext28, m_obj, 0x2c);

struct TlsVtbl4 {
    void* m_pad0;
    u8* (__stdcall *slot1)(u32 p);
};
DECOMP_OFFSET_ASSERT(TlsVtbl4, slot1, 4);
struct TlsHolder4 { TlsVtbl4* m_vt; };
struct TlsBlock4 { u8 m_pad00[0x2c]; TlsHolder4* m_holder; };
DECOMP_OFFSET_ASSERT(TlsBlock4, m_holder, 0x2c);

struct GlobalAlloc28 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p, u32 size);
};
struct GlobVec28 {
    u8* m_first; // +0x00
    int m_count; // +0x04
    u32 m_cap;   // +0x08
};
DECOMP_OFFSET_ASSERT(GlobVec28, m_count, 0x04);
DECOMP_OFFSET_ASSERT(GlobVec28, m_cap, 0x08);

inline void NotifyTls28(void* p) {
    TlsContext28* ctx = (TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
inline void SetTls28(u32 p) {
    TlsBlock4* b = (TlsBlock4*)TlsGetValue(g_TlsIdx_00CBA834);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}
inline void ReleaseGlob48(GlobVec28* v) {
    v->m_count = 0;
    if ((v->m_cap & 0x80000000u) == 0) {
        GlobalAlloc28* alloc = (GlobalAlloc28*)&g_exe_00c9d034;
        alloc->Free(v->m_first, (v->m_cap & 0x3fffffffu) * 48);
    }
    v->m_first = 0;
    v->m_cap = 0x80000000u;
}

} // namespace exe_a

// FUNCTION: SpinTires.exe 0x00401250 _FUN_00401250 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00401250(void* p) { exe_a::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x004045f0 _FUN_004045f0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004045f0(void* p) { exe_a::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00404f00 _FUN_00404f00 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00404f00(void* p) { exe_a::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00404f60 _FUN_00404f60 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00404f60(void* p) { exe_a::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00405000 _FUN_00405000 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00405000(void* p) { exe_a::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00405060 _FUN_00405060 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00405060(void* p) { exe_a::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00404ed0 _FUN_00404ed0 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00404ed0(u32 p) { exe_a::SetTls28(p); }

// FUNCTION: SpinTires.exe 0x00404f30 _FUN_00404f30 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00404f30(u32 p) { exe_a::SetTls28(p); }

// FUNCTION: SpinTires.exe 0x00404fd0 _FUN_00404fd0 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00404fd0(u32 p) { exe_a::SetTls28(p); }

// FUNCTION: SpinTires.exe 0x00405030 _FUN_00405030 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00405030(u32 p) { exe_a::SetTls28(p); }

// FUNCTION: SpinTires.exe 0x00408d30 @FUN_00408d30@4 size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_00408d30(exe_a::GlobVec28* self) { exe_a::ReleaseGlob48(self); }

// FUNCTION: SpinTires.exe 0x00409600 @FUN_00409600@4 size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_00409600(exe_a::GlobVec28* self) { exe_a::ReleaseGlob48(self); }

namespace exe_a {

inline void ReleaseGlob4(GlobVec28* v) {
    v->m_count = 0;
    u32 cap = v->m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((GlobalAlloc28*)&g_exe_00c9d034)->Free(v->m_first, (cap & 0x3fffffffu) * 4);
    }
    v->m_first = 0;
    v->m_cap = 0x80000000u;
}

struct DeallocVtbl28 {
    u8 m_pad00[0x10];
    void (__thiscall *m_dealloc)(void*, void*, u32);
};
DECOMP_OFFSET_ASSERT(DeallocVtbl28, m_dealloc, 0x10);

template<int SCALE>
struct BufVec28 {
    void* m_data; // +0x00
    u32 m_size;   // +0x04
    u32 m_cap;    // +0x08
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(BufVec28<4>, m_size, 0x04);
DECOMP_OFFSET_ASSERT(BufVec28<4>, m_cap, 0x08);

template<int SCALE>
void BufVec28<SCALE>::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtbl28* vt = *(DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * SCALE);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

} // namespace exe_a

// FUNCTION: SpinTires.exe 0x00408de0 @FUN_00408de0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_00408de0(exe_a::GlobVec28* self) { exe_a::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x00408eb0 @FUN_00408eb0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_00408eb0(exe_a::GlobVec28* self) { exe_a::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x00409640 @FUN_00409640@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_00409640(exe_a::GlobVec28* self) { exe_a::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x00409680 @FUN_00409680@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_00409680(exe_a::GlobVec28* self) { exe_a::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x004096d0 ?ReleaseWithAlloc@?$BufVec28@$0DA@@exe_a@@QAEXPAX@Z size=60
void exe_a::BufVec28<48>::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtbl28* vt = *(DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 48);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00409780 ?ReleaseWithAlloc@?$BufVec28@$03@exe_a@@QAEXPAX@Z size=58
void exe_a::BufVec28<4>::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtbl28* vt = *(DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// ---------------------------------------------------------------------------
// Wave 28: vtable/tail-call dispatch twins.
// ---------------------------------------------------------------------------
extern "C" void __fastcall FUN_00401280(void* self);

namespace exe_a {

struct FlagCtor28 {
    u8 m_pad00[4];
    u16 m_size; // +0x04
    void* Construct(bool freeBlock);
};
DECOMP_OFFSET_ASSERT(FlagCtor28, m_size, 0x04);

struct VtFlagCtor28 {
    void* m_vt; // +0x00
    u16 m_size; // +0x04
    void* ConstructVt(bool freeBlock);
};
DECOMP_OFFSET_ASSERT(VtFlagCtor28, m_size, 0x04);

inline void FreeTlsFlag28(void* self) {
    TlsContext28* tb = (TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    TlsObj28* obj = tb->m_obj;
    (obj->*obj->m_vt->m_notify)(self, *(u16*)((char*)self + 4));
}

struct VtSlot4_28 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Call(u32 pad, u32 index);
    void Call30(u32 pad, u32 index);
};

struct DispatchInner28;
struct Dispatch28 {
    DispatchInner28* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
};
DECOMP_SIZE_ASSERT(Dispatch28, 0x0c);
struct DispatchInner28 {
    void* m_pad[4];
    void (__thiscall* m_fn)(Dispatch28*, int, int);
};
DECOMP_OFFSET_ASSERT(DispatchInner28, m_fn, 0x10);

} // namespace exe_a

// FUNCTION: SpinTires.exe 0x004012e0 ?Construct@FlagCtor28@exe_a@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_00401280@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* exe_a::FlagCtor28::Construct(bool freeBlock) {
    FUN_00401280(this);
    if (freeBlock & 1) {
        exe_a::FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x004045b0 ?ConstructVt@VtFlagCtor28@exe_a@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* exe_a::VtFlagCtor28::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        exe_a::FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0040a270 ?Call30@VtSlot4_28@exe_a@@QAEXII@Z size=21
void exe_a::VtSlot4_28::Call30(u32 pad, u32 index) { Call(pad, index * 0x30); }

// FUNCTION: SpinTires.exe 0x0040a2a0 ?Dispatch@Dispatch28@exe_a@@QAEXHH@Z size=19
void exe_a::Dispatch28::Dispatch(int a, int b) {
    void (__thiscall* fn)(Dispatch28*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

namespace exe_a {
struct DispatchInner28B;
struct Dispatch28B {
    DispatchInner28B* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
};
DECOMP_SIZE_ASSERT(Dispatch28B, 0x0c);
struct DispatchInner28B {
    void* m_pad[4];
    void (__thiscall* m_fn)(Dispatch28B*, int, int);
};
DECOMP_OFFSET_ASSERT(DispatchInner28B, m_fn, 0x10);
} // namespace exe_a

// FUNCTION: SpinTires.exe 0x0040a2d0 ?Dispatch@Dispatch28B@exe_a@@QAEXHH@Z size=19
void exe_a::Dispatch28B::Dispatch(int a, int b) {
    void (__thiscall* fn)(Dispatch28B*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

// ---------------------------------------------------------------------------
// Wave 28: rel32-displacement twins (same instruction and relocation
// structure as already-MATCHed templates; only the call displacement differs).
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_00597460(void* alloc, void* self, int count);

namespace exe_a {

struct FlagCtor28B {
    u8 m_pad00[4];
    u16 m_size;
    void* Construct(bool freeBlock);
};
DECOMP_OFFSET_ASSERT(FlagCtor28B, m_size, 0x04);

struct PushView28 {
    s32* m_data; // +0x00
    int m_size;  // +0x04
    u32 m_cap;   // +0x08
    s32* Push4(s32* item);
};
DECOMP_OFFSET_ASSERT(PushView28, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushView28, m_cap, 0x08);

struct PushAllocView28 {
    s32* m_data; // +0x00
    int m_size;  // +0x04
    u32 m_cap;   // +0x08
    s32* Push(void* alloc, s32* item);
};
DECOMP_OFFSET_ASSERT(PushAllocView28, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushAllocView28, m_cap, 0x08);

} // namespace exe_a

// FUNCTION: SpinTires.exe 0x00402830 ?Construct@FlagCtor28B@exe_a@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_00401280@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* exe_a::FlagCtor28B::Construct(bool freeBlock) {
    FUN_00401280(this);
    if (freeBlock & 1) {
        exe_a::FreeTlsFlag28(this);
    }
    return this;
}

namespace exe_a {
struct FlagCtor28C {
    u8 m_pad00[4];
    u16 m_size;
    void* Construct(bool freeBlock);
};
DECOMP_OFFSET_ASSERT(FlagCtor28C, m_size, 0x04);
} // namespace exe_a

// FUNCTION: SpinTires.exe 0x00405240 ?Construct@FlagCtor28C@exe_a@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_00401280@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* exe_a::FlagCtor28C::Construct(bool freeBlock) {
    FUN_00401280(this);
    if (freeBlock & 1) {
        exe_a::FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00402b90 ?Push4@PushView28@exe_a@@QAEPAHPAH@Z size=55
s32* exe_a::PushView28::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

namespace exe_a {
#define DECL_PUSH_VIEW_28(CLS)                                                 \
    struct CLS {                                                               \
        s32* m_data;                                                           \
        int m_size;                                                            \
        u32 m_cap;                                                             \
        s32* Push4(s32* item);                                                 \
    };                                                                         \
    DECOMP_OFFSET_ASSERT(CLS, m_size, 0x04);                                   \
    DECOMP_OFFSET_ASSERT(CLS, m_cap, 0x08);
DECL_PUSH_VIEW_28(PushView28B)
DECL_PUSH_VIEW_28(PushView28C)
#undef DECL_PUSH_VIEW_28

#define DECL_PUSH_ALLOC_VIEW_28(CLS)                                           \
    struct CLS {                                                               \
        s32* m_data;                                                           \
        int m_size;                                                            \
        u32 m_cap;                                                             \
        s32* Push(void* alloc, s32* item);                                     \
    };                                                                         \
    DECOMP_OFFSET_ASSERT(CLS, m_size, 0x04);                                   \
    DECOMP_OFFSET_ASSERT(CLS, m_cap, 0x08);
DECL_PUSH_ALLOC_VIEW_28(PushAllocView28B)
DECL_PUSH_ALLOC_VIEW_28(PushAllocView28C)
#undef DECL_PUSH_ALLOC_VIEW_28

#define PUSH_VIEW_28_BODY(CLS)                                                 \
    if (m_size == (m_cap & 0x3fffffff))                                        \
        FUN_00597460((void*)0x00c9d034, this, 4);                              \
    s32* dst = &m_data[m_size];                                                \
    *dst = *item;                                                              \
    m_size++;                                                                  \
    return dst;

#define PUSH_ALLOC_VIEW_28_BODY(CLS)                                           \
    if (m_size == (m_cap & 0x3fffffff))                                        \
        FUN_00597460(alloc, this, 4);                                          \
    s32* dst = &m_data[m_size];                                                \
    *dst = *item;                                                              \
    m_size++;                                                                  \
    return dst;
} // namespace exe_a

// FUNCTION: SpinTires.exe 0x00405bb0 ?Push4@PushView28B@exe_a@@QAEPAHPAH@Z size=55
s32* exe_a::PushView28B::Push4(s32* item) { PUSH_VIEW_28_BODY(PushView28B) }

// FUNCTION: SpinTires.exe 0x00405c30 ?Push4@PushView28C@exe_a@@QAEPAHPAH@Z size=55
s32* exe_a::PushView28C::Push4(s32* item) { PUSH_VIEW_28_BODY(PushView28C) }

// FUNCTION: SpinTires.exe 0x00403570 ?Push@PushAllocView28@exe_a@@QAEPAHPAXPAH@Z size=55
s32* exe_a::PushAllocView28::Push(void* alloc, s32* item) { PUSH_ALLOC_VIEW_28_BODY(PushAllocView28) }

// FUNCTION: SpinTires.exe 0x00408da0 ?Push@PushAllocView28B@exe_a@@QAEPAHPAXPAH@Z size=55
s32* exe_a::PushAllocView28B::Push(void* alloc, s32* item) { PUSH_ALLOC_VIEW_28_BODY(PushAllocView28B) }

// FUNCTION: SpinTires.exe 0x00408e70 ?Push@PushAllocView28C@exe_a@@QAEPAHPAXPAH@Z size=55
s32* exe_a::PushAllocView28C::Push(void* alloc, s32* item) { PUSH_ALLOC_VIEW_28_BODY(PushAllocView28C) }

#undef PUSH_VIEW_28_BODY
#undef PUSH_ALLOC_VIEW_28_BODY
// ---------------------------------------------------------------------------
// Wave 28: global-buffer cleanup twins (same body as _FUN_00be8360 family;
// each site has its own 5-word global group and calls operator delete twice).
// ---------------------------------------------------------------------------
extern "C" s32 g_exe_00ccd428;
extern "C" s32 g_exe_00ccd43c;
// FUNCTION: SpinTires.exe 0x00410c90 _FUN_00410c90 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd434
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd428
// RELOC: 0x1a DIR32 _g_exe_00ccd434
// RELOC: 0x24 DIR32 _g_exe_00ccd438
// RELOC: 0x2e DIR32 _g_exe_00ccd43c
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00410c90() {
    if (g_exe_00ccd434 != 0) {
        operator delete((void*)g_exe_00ccd434);
    }
    g_exe_00ccd434 = 0;
    g_exe_00ccd438 = 0;
    g_exe_00ccd43c = 0;
    operator delete((void*)g_exe_00ccd428);
}

extern "C" s32 g_exe_00ccd508;
// FUNCTION: SpinTires.exe 0x004115d0 _FUN_004115d0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd514
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd508
// RELOC: 0x1a DIR32 _g_exe_00ccd514
// RELOC: 0x24 DIR32 _g_exe_00ccd518
// RELOC: 0x2e DIR32 _g_exe_00ccd51c
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_004115d0() {
    if (g_exe_00ccd514 != 0) {
        operator delete((void*)g_exe_00ccd514);
    }
    g_exe_00ccd514 = 0;
    g_exe_00ccd518 = 0;
    g_exe_00ccd51c = 0;
    operator delete((void*)g_exe_00ccd508);
}

extern "C" s32 g_exe_00ccd594;
// FUNCTION: SpinTires.exe 0x004118f0 _FUN_004118f0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd5a0
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd594
// RELOC: 0x1a DIR32 _g_exe_00ccd5a0
// RELOC: 0x24 DIR32 _g_exe_00ccd5a4
// RELOC: 0x2e DIR32 _g_exe_00ccd5a8
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_004118f0() {
    if (g_exe_00ccd5a0 != 0) {
        operator delete((void*)g_exe_00ccd5a0);
    }
    g_exe_00ccd5a0 = 0;
    g_exe_00ccd5a4 = 0;
    g_exe_00ccd5a8 = 0;
    operator delete((void*)g_exe_00ccd594);
}

extern "C" s32 g_exe_00ccd5ac;
// FUNCTION: SpinTires.exe 0x00411b00 _FUN_00411b00 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd5b8
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd5ac
// RELOC: 0x1a DIR32 _g_exe_00ccd5b8
// RELOC: 0x24 DIR32 _g_exe_00ccd5bc
// RELOC: 0x2e DIR32 _g_exe_00ccd5c0
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00411b00() {
    if (g_exe_00ccd5b8 != 0) {
        operator delete((void*)g_exe_00ccd5b8);
    }
    g_exe_00ccd5b8 = 0;
    g_exe_00ccd5bc = 0;
    g_exe_00ccd5c0 = 0;
    operator delete((void*)g_exe_00ccd5ac);
}

extern "C" s32 g_exe_00ccd5c4;
// FUNCTION: SpinTires.exe 0x00411d10 _FUN_00411d10 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd5d0
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd5c4
// RELOC: 0x1a DIR32 _g_exe_00ccd5d0
// RELOC: 0x24 DIR32 _g_exe_00ccd5d4
// RELOC: 0x2e DIR32 _g_exe_00ccd5d8
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00411d10() {
    if (g_exe_00ccd5d0 != 0) {
        operator delete((void*)g_exe_00ccd5d0);
    }
    g_exe_00ccd5d0 = 0;
    g_exe_00ccd5d4 = 0;
    g_exe_00ccd5d8 = 0;
    operator delete((void*)g_exe_00ccd5c4);
}

extern "C" s32 g_exe_00ccd66c;
// FUNCTION: SpinTires.exe 0x004127f0 _FUN_004127f0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccd678
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_exe_00ccd66c
// RELOC: 0x1a DIR32 _g_exe_00ccd678
// RELOC: 0x24 DIR32 _g_exe_00ccd67c
// RELOC: 0x2e DIR32 _g_exe_00ccd680
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_004127f0() {
    if (g_exe_00ccd678 != 0) {
        operator delete((void*)g_exe_00ccd678);
    }
    g_exe_00ccd678 = 0;
    g_exe_00ccd67c = 0;
    g_exe_00ccd680 = 0;
    operator delete((void*)g_exe_00ccd66c);
}
// ---------------------------------------------------------------------------
// Wave 28: fastcall allocator dispatch twins (same body as FUN_004a3670;
// each site tail-jumps to its own fastcall handler).
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00409060(u32);
// FUNCTION: SpinTires.exe 0x00406db0 @FUN_00406db0@4 size=20
// RELOC: 0x10 REL32 @FUN_00409060@4
extern "C" void __fastcall FUN_00406db0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00409060(n);
}

// ---------------------------------------------------------------------------
// Wave 28: aligned-frame x87 math twins (sin/sqrt through CRT __CI helpers).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00403b30 _FUN_00403b30 size=29
// RELOC: 0xd REL32 __CIsin
extern "C" float __cdecl FUN_00403b30(float x) {
    __declspec(align(8)) double d = (double)x;
    return (float)sin(d);
}

// FUNCTION: SpinTires.exe 0x00404520 _FUN_00404520 size=29
// RELOC: 0xd REL32 __CIsqrt
extern "C" __declspec(noinline) float __cdecl FUN_00404520(float x) {
    __declspec(align(8)) double d = (double)x;
    return (float)sqrt(d);
}

extern "C" void __fastcall FUN_00409170(u32);
// FUNCTION: SpinTires.exe 0x004070c0 @FUN_004070c0@4 size=20
// RELOC: 0x10 REL32 @FUN_00409170@4
extern "C" void __fastcall FUN_004070c0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00409170(n);
}

extern "C" void __fastcall FUN_00409280(u32);
// FUNCTION: SpinTires.exe 0x004073d0 @FUN_004073d0@4 size=20
// RELOC: 0x10 REL32 @FUN_00409280@4
extern "C" void __fastcall FUN_004073d0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00409280(n);
}

extern "C" void __fastcall FUN_004093a0(u32);
// FUNCTION: SpinTires.exe 0x00407930 @FUN_00407930@4 size=20
// RELOC: 0x10 REL32 @FUN_004093a0@4
extern "C" void __fastcall FUN_00407930(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004093a0(n);
}

extern "C" void __fastcall FUN_004094d0(u32);
// FUNCTION: SpinTires.exe 0x00407e40 @FUN_00407e40@4 size=20
// RELOC: 0x10 REL32 @FUN_004094d0@4
extern "C" void __fastcall FUN_00407e40(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004094d0(n);
}

extern "C" void __fastcall FUN_004095b0(u32);
// FUNCTION: SpinTires.exe 0x00408a40 @FUN_00408a40@4 size=20
// RELOC: 0x10 REL32 @FUN_004095b0@4
extern "C" void __fastcall FUN_00408a40(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_004095b0(n);
}

extern "C" void __fastcall FUN_00426f50(u32);
// FUNCTION: SpinTires.exe 0x00415f30 @FUN_00415f30@4 size=20
// RELOC: 0x10 REL32 @FUN_00426f50@4
extern "C" void __fastcall FUN_00415f30(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00426f50(n);
}



// ---------------------------------------------------------------------------
// Wave 30: allocator dispatch twins, constant-getter wrappers, x87 math twins.
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" u32 __cdecl FUN_0042f840();
extern "C" float __cdecl FUN_004041b0(float);
extern "C" void* __cdecl FUN_005973d0(void*, void*, u32, u32);
extern "C" double __cdecl __CIsin();
extern "C" double __cdecl __CIcos();
extern "C" double __cdecl __CIatan2();
extern "C" void __fastcall FUN_0040e290(void*);
extern "C" void __stdcall FUN_004114f0(void*);
extern "C" void __fastcall FUN_00597800(void*, int);
extern "C" void* __fastcall FUN_00404710(unsigned int);
extern "C" u32 _g_ExeB_00CCD470;

namespace std {
template<class E> struct char_traits { typedef char char_type; };
template<class T> class allocator { typedef T value_type; };
template<class E, class T, class A> class basic_string {
public:
    char m_data[0x1c];
    __declspec(dllimport) ~basic_string();
};
}

namespace exe_a {

struct DeallocVtblA {
    u8 m_pad00[0x10];
    void (__thiscall *m_dealloc)(void*, void*, u32);
};
DECOMP_OFFSET_ASSERT(DeallocVtblA, m_dealloc, 0x10);
struct BufVecA4 {
    u8* m_data;
    u32 m_size;
    u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
void BufVecA4::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtblA* vt = *(DeallocVtblA**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

struct Svec4A {
    float m_x, m_y, m_z, m_w;
    void AddMulTP(const float* p, const Svec4A* a);
};
void Svec4A::AddMulTP(const float* p, const Svec4A* a) {
    float t = *p;
    m_x = m_x + a->m_x * t;
    m_y = m_y + a->m_y * t;
    m_z = m_z + a->m_z * t;
    m_w = m_w + a->m_w * t;
}

struct Sb880A { float m_0, m_4, m_8, m_c; };
struct Sb900A {
    u8 m_pad00[0x20];
    float m_20, m_24, m_28, m_2c;
    void Set(const Sb880A* p);
};
DECOMP_OFFSET_ASSERT(Sb900A, m_20, 0x20);
void Sb900A::Set(const Sb880A* p) {
    m_20 = p->m_0;
    m_24 = p->m_4;
    m_28 = p->m_8;
    m_2c = p->m_c;
}

// Tail-jump string destructor (matching the ICF-folded dtor shape).
struct ExeJStrTag0A {};
template <class T>
struct ExeJStrTA {
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_s;
    ~ExeJStrTA();
};
template <class T>
ExeJStrTA<T>::~ExeJStrTA() {}
template struct ExeJStrTA<ExeJStrTag0A>;
DECOMP_SIZE_ASSERT(ExeJStrTA<ExeJStrTag0A>, 0x1c);
struct ExeJStrDerivedA {
    u8 m_pad[0x0C];
    ExeJStrTA<ExeJStrTag0A> m_base;
    ~ExeJStrDerivedA();
};
ExeJStrDerivedA::~ExeJStrDerivedA() {}
DECOMP_OFFSET_ASSERT(ExeJStrDerivedA, m_base, 0x0C);

struct EnsureDoubledA {
    u8 m_pad00[0x08];
    u32 m_capacity; // +0x08
    void* EnsureDoubled(void* alloc, int n);
};

} // namespace exe_a

#define DEFINE_CTOR_FAST_A(Cls, InitFn)                                            \
    namespace exe_a {                                                               \
    struct Cls { void* Init(u32 flags); };                                          \
    void* Cls::Init(u32 flags) {                                                    \
        InitFn(this);                                                              \
        if (flags & 1) {                                                           \
            ::operator delete(this);                                               \
        }                                                                          \
        return this;                                                               \
    }                                                                              \
    }

struct InitTgtA_00b9c840 { void Call(void* p); };
struct InitTgtA_00b83f00 { void Call(void* p); };

// FUNCTION: SpinTires.exe 0x004032c0 @FUN_004032c0@4 size=20
// RELOC: 0x10 REL32 @FUN_00403710@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00403710(u32);
extern "C" void __fastcall FUN_004032c0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00403710(n);
}

// FUNCTION: SpinTires.exe 0x00419f70 @FUN_00419f70@4 size=20
// RELOC: 0x10 REL32 @FUN_00427400@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00427400(u32);
extern "C" void __fastcall FUN_00419f70(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00427400(n);
}

// FUNCTION: SpinTires.exe 0x0041a230 @FUN_0041a230@4 size=20
// RELOC: 0x10 REL32 @FUN_00427500@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00427500(u32);
extern "C" void __fastcall FUN_0041a230(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00427500(n);
}

// FUNCTION: SpinTires.exe 0x0041a320 @FUN_0041a320@4 size=20
// RELOC: 0x10 REL32 @FUN_00427560@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00427560(u32);
extern "C" void __fastcall FUN_0041a320(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00427560(n);
}

// FUNCTION: SpinTires.exe 0x0041a420 @FUN_0041a420@4 size=20
// RELOC: 0x10 REL32 @FUN_004275e0@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_004275e0(u32);
extern "C" void __fastcall FUN_0041a420(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_004275e0(n);
}

// FUNCTION: SpinTires.exe 0x0041a500 @FUN_0041a500@4 size=20
// RELOC: 0x10 REL32 @FUN_00427650@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00427650(u32);
extern "C" void __fastcall FUN_0041a500(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00427650(n);
}

// FUNCTION: SpinTires.exe 0x0041a5e0 @FUN_0041a5e0@4 size=20
// RELOC: 0x10 REL32 @FUN_004276c0@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_004276c0(u32);
extern "C" void __fastcall FUN_0041a5e0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_004276c0(n);
}

// FUNCTION: SpinTires.exe 0x0041a8c0 @FUN_0041a8c0@4 size=20
// RELOC: 0x10 REL32 @FUN_004277b0@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_004277b0(u32);
extern "C" void __fastcall FUN_0041a8c0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_004277b0(n);
}

// FUNCTION: SpinTires.exe 0x0041aba0 @FUN_0041aba0@4 size=20
// RELOC: 0x10 REL32 @FUN_00427890@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00427890(u32);
extern "C" void __fastcall FUN_0041aba0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00427890(n);
}

// FUNCTION: SpinTires.exe 0x0041ad00 @FUN_0041ad00@4 size=20
// RELOC: 0x10 REL32 @FUN_00427920@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00427920(u32);
extern "C" void __fastcall FUN_0041ad00(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00427920(n);
}

// FUNCTION: SpinTires.exe 0x0041afc0 @FUN_0041afc0@4 size=20
// RELOC: 0x10 REL32 @FUN_00427a10@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00427a10(u32);
extern "C" void __fastcall FUN_0041afc0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00427a10(n);
}

// FUNCTION: SpinTires.exe 0x0041b510 @FUN_0041b510@4 size=20
// RELOC: 0x10 REL32 @FUN_00427b50@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00427b50(u32);
extern "C" void __fastcall FUN_0041b510(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00427b50(n);
}

// FUNCTION: SpinTires.exe 0x0041baf0 @FUN_0041baf0@4 size=20
// RELOC: 0x10 REL32 @FUN_00427bf0@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00427bf0(u32);
extern "C" void __fastcall FUN_0041baf0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00427bf0(n);
}

// FUNCTION: SpinTires.exe 0x0041bc90 @FUN_0041bc90@4 size=20
// RELOC: 0x10 REL32 @FUN_00427c60@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00427c60(u32);
extern "C" void __fastcall FUN_0041bc90(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00427c60(n);
}

// FUNCTION: SpinTires.exe 0x0041bdc0 @FUN_0041bdc0@4 size=20
// RELOC: 0x10 REL32 @FUN_00427ce0@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00427ce0(u32);
extern "C" void __fastcall FUN_0041bdc0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00427ce0(n);
}

// FUNCTION: SpinTires.exe 0x0041c270 @FUN_0041c270@4 size=20
// RELOC: 0x10 REL32 @FUN_00427df0@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00427df0(u32);
extern "C" void __fastcall FUN_0041c270(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00427df0(n);
}

// FUNCTION: SpinTires.exe 0x0041c780 @FUN_0041c780@4 size=20
// RELOC: 0x10 REL32 @FUN_00427ec0@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00427ec0(u32);
extern "C" void __fastcall FUN_0041c780(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00427ec0(n);
}

// FUNCTION: SpinTires.exe 0x0041d050 @FUN_0041d050@4 size=20
// RELOC: 0x10 REL32 @FUN_00427ff0@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00427ff0(u32);
extern "C" void __fastcall FUN_0041d050(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00427ff0(n);
}

// FUNCTION: SpinTires.exe 0x0041d910 @FUN_0041d910@4 size=20
// RELOC: 0x10 REL32 @FUN_00428100@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00428100(u32);
extern "C" void __fastcall FUN_0041d910(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00428100(n);
}

// FUNCTION: SpinTires.exe 0x0041dd00 @FUN_0041dd00@4 size=20
// RELOC: 0x10 REL32 @FUN_00428210@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00428210(u32);
extern "C" void __fastcall FUN_0041dd00(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00428210(n);
}

// FUNCTION: SpinTires.exe 0x0041e0f0 @FUN_0041e0f0@4 size=20
// RELOC: 0x10 REL32 @FUN_00428320@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00428320(u32);
extern "C" void __fastcall FUN_0041e0f0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00428320(n);
}

// FUNCTION: SpinTires.exe 0x0041e580 @FUN_0041e580@4 size=20
// RELOC: 0x10 REL32 @FUN_00428410@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00428410(u32);
extern "C" void __fastcall FUN_0041e580(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00428410(n);
}

// FUNCTION: SpinTires.exe 0x0041ea40 @FUN_0041ea40@4 size=20
// RELOC: 0x10 REL32 @FUN_00428520@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00428520(u32);
extern "C" void __fastcall FUN_0041ea40(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00428520(n);
}

// FUNCTION: SpinTires.exe 0x0041eee0 @FUN_0041eee0@4 size=20
// RELOC: 0x10 REL32 @FUN_00428620@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00428620(u32);
extern "C" void __fastcall FUN_0041eee0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00428620(n);
}

// FUNCTION: SpinTires.exe 0x0041f330 @FUN_0041f330@4 size=20
// RELOC: 0x10 REL32 @FUN_00428700@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00428700(u32);
extern "C" void __fastcall FUN_0041f330(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00428700(n);
}

// FUNCTION: SpinTires.exe 0x0041f690 @FUN_0041f690@4 size=20
// RELOC: 0x10 REL32 @FUN_00428810@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00428810(u32);
extern "C" void __fastcall FUN_0041f690(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00428810(n);
}

// FUNCTION: SpinTires.exe 0x0041f780 @FUN_0041f780@4 size=20
// RELOC: 0x10 REL32 @FUN_00428870@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_00428870(u32);
extern "C" void __fastcall FUN_0041f780(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_00428870(n);
}

// FUNCTION: SpinTires.exe 0x0041fcf0 @FUN_0041fcf0@4 size=20
// RELOC: 0x10 REL32 @FUN_004289a0@4
// RELOC: 0x7 REL32 MSVCR90.DLL::operator_new
extern "C" void __fastcall FUN_004289a0(u32);
extern "C" void __fastcall FUN_0041fcf0(u32 n) {
    if (n <= 0) { FUN_00593fa0(0); return; }
    FUN_004289a0(n);
}

// FUNCTION: SpinTires.exe 0x0040ec10 _FUN_0040ec10 size=15
// RELOC: 0x1 REL32 _FUN_004136d0
extern "C" bool __cdecl FUN_0040ec10(void) {
    return *(void**)FUN_004136d0() != 0;
}

// FUNCTION: SpinTires.exe 0x0040fb10 _FUN_0040fb10 size=15
// RELOC: 0x1 REL32 _FUN_00414680
extern "C" bool __cdecl FUN_0040fb10(void) {
    return *(void**)FUN_00414680() != 0;
}

// FUNCTION: SpinTires.exe 0x0040fb50 _FUN_0040fb50 size=15
// RELOC: 0x1 REL32 _FUN_00414690
extern "C" bool __cdecl FUN_0040fb50(void) {
    return *(void**)FUN_00414690() != 0;
}

// FUNCTION: SpinTires.exe 0x0040fb90 _FUN_0040fb90 size=15
// RELOC: 0x1 REL32 _FUN_00402c30
extern "C" bool __cdecl FUN_0040fb90(void) {
    return *(void**)FUN_00402c30() != 0;
}

// FUNCTION: SpinTires.exe 0x0040fbd0 _FUN_0040fbd0 size=15
// RELOC: 0x1 REL32 _FUN_004146a0
extern "C" bool __cdecl FUN_0040fbd0(void) {
    return *(void**)FUN_004146a0() != 0;
}

// FUNCTION: SpinTires.exe 0x0040fc20 _FUN_0040fc20 size=15
// RELOC: 0x1 REL32 _FUN_004146b0
extern "C" bool __cdecl FUN_0040fc20(void) {
    return *(void**)FUN_004146b0() != 0;
}

// FUNCTION: SpinTires.exe 0x004100f0 _FUN_004100f0 size=15
// RELOC: 0x1 REL32 _FUN_00414c10
extern "C" bool __cdecl FUN_004100f0(void) {
    return *(void**)FUN_00414c10() != 0;
}

// FUNCTION: SpinTires.exe 0x00410100 _FUN_00410100 size=15
// RELOC: 0x1 REL32 _FUN_00414c20
extern "C" bool __cdecl FUN_00410100(void) {
    return *(void**)FUN_00414c20() != 0;
}

// FUNCTION: SpinTires.exe 0x004104e0 _FUN_004104e0 size=15
// RELOC: 0x1 REL32 _FUN_00415130
extern "C" bool __cdecl FUN_004104e0(void) {
    return *(void**)FUN_00415130() != 0;
}

// FUNCTION: SpinTires.exe 0x00410560 _FUN_00410560 size=15
// RELOC: 0x1 REL32 _FUN_00415140
extern "C" bool __cdecl FUN_00410560(void) {
    return *(void**)FUN_00415140() != 0;
}

// FUNCTION: SpinTires.exe 0x004028a0 _FUN_004028a0 size=8
// RELOC: 0x1 REL32 _FUN_00403b20
extern "C" void* __cdecl FUN_004028a0(void) {
    return *(void**)FUN_00403b20();
}

// FUNCTION: SpinTires.exe 0x00402b50 _FUN_00402b50 size=8
// RELOC: 0x1 REL32 _FUN_00402e90
extern "C" void* __cdecl FUN_00402b50(void) {
    return *(void**)FUN_00402e90();
}

// FUNCTION: SpinTires.exe 0x00405bf0 _FUN_00405bf0 size=8
// RELOC: 0x1 REL32 _FUN_004068e0
extern "C" void* __cdecl FUN_00405bf0(void) {
    return *(void**)FUN_004068e0();
}

// FUNCTION: SpinTires.exe 0x0040ebd0 _FUN_0040ebd0 size=8
// RELOC: 0x1 REL32 _FUN_0042f840
extern "C" void* __cdecl FUN_0040ebd0(void) {
    return *(void**)FUN_0042f840();
}

// FUNCTION: SpinTires.exe 0x0040ec20 _FUN_0040ec20 size=8
// RELOC: 0x1 REL32 _FUN_004136d0
extern "C" void* __cdecl FUN_0040ec20(void) {
    return *(void**)FUN_004136d0();
}

// FUNCTION: SpinTires.exe 0x0040fb20 _FUN_0040fb20 size=8
// RELOC: 0x1 REL32 _FUN_00414680
extern "C" void* __cdecl FUN_0040fb20(void) {
    return *(void**)FUN_00414680();
}

// FUNCTION: SpinTires.exe 0x0040fb60 _FUN_0040fb60 size=8
// RELOC: 0x1 REL32 _FUN_00414690
extern "C" void* __cdecl FUN_0040fb60(void) {
    return *(void**)FUN_00414690();
}

// FUNCTION: SpinTires.exe 0x0040fba0 _FUN_0040fba0 size=8
// RELOC: 0x1 REL32 _FUN_00402c30
extern "C" void* __cdecl FUN_0040fba0(void) {
    return *(void**)FUN_00402c30();
}

// FUNCTION: SpinTires.exe 0x004100c0 _FUN_004100c0 size=8
// RELOC: 0x1 REL32 _FUN_00414bf0
extern "C" void* __cdecl FUN_004100c0(void) {
    return *(void**)FUN_00414bf0();
}

// FUNCTION: SpinTires.exe 0x0040fb30 _FUN_0040fb30 size=22
// RELOC: 0x1 REL32 _FUN_00414680
extern "C" void __cdecl FUN_0040fb30(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_00414680();
    if (slot != 0) { slot->m_vtbl->Call(slot, 1); }
}

// FUNCTION: SpinTires.exe 0x0040fb70 _FUN_0040fb70 size=22
// RELOC: 0x1 REL32 _FUN_00414690
extern "C" void __cdecl FUN_0040fb70(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_00414690();
    if (slot != 0) { slot->m_vtbl->Call(slot, 1); }
}

// FUNCTION: SpinTires.exe 0x0040fbb0 _FUN_0040fbb0 size=22
// RELOC: 0x1 REL32 _FUN_00402c30
extern "C" void __cdecl FUN_0040fbb0(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_00402c30();
    if (slot != 0) { slot->m_vtbl->Call(slot, 1); }
}

// FUNCTION: SpinTires.exe 0x0040fc00 _FUN_0040fc00 size=22
// RELOC: 0x1 REL32 _FUN_004146a0
extern "C" void __cdecl FUN_0040fc00(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_004146a0();
    if (slot != 0) { slot->m_vtbl->Call(slot, 1); }
}

// FUNCTION: SpinTires.exe 0x0040fc50 _FUN_0040fc50 size=22
// RELOC: 0x1 REL32 _FUN_004146b0
extern "C" void __cdecl FUN_0040fc50(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_004146b0();
    if (slot != 0) { slot->m_vtbl->Call(slot, 1); }
}

// FUNCTION: SpinTires.exe 0x00410510 _FUN_00410510 size=22
// RELOC: 0x1 REL32 _FUN_00415130
extern "C" void __cdecl FUN_00410510(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_00415130();
    if (slot != 0) { slot->m_vtbl->Call(slot, 1); }
}

// FUNCTION: SpinTires.exe 0x00410590 _FUN_00410590 size=22
// RELOC: 0x1 REL32 _FUN_00415140
extern "C" void __cdecl FUN_00410590(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_00415140();
    if (slot != 0) { slot->m_vtbl->Call(slot, 1); }
}


#define DEFINE_CTOR_STD_A(Cls, InitTgt)                                            \
    namespace exe_a {                                                               \
    struct Cls { void* Init(u32 flags); };                                          \
    void* Cls::Init(u32 flags) {                                                    \
        ((InitTgt*)this)->Call(this);                                              \
        if (flags & 1) {                                                           \
            ::operator delete(this);                                               \
        }                                                                          \
        return this;                                                               \
    }                                                                              \
    }

// FUNCTION: SpinTires.exe 0x00402880 ?Init@CtorStdA_00402880@exe_a@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b9c840
// RELOC: 0x12 REL32 _FUN_00593f9a
DEFINE_CTOR_STD_A(CtorStdA_00402880, ::InitTgtA_00b9c840)

// FUNCTION: SpinTires.exe 0x0040e9d0 ?Init@CtorStdA_0040e9d0@exe_a@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b83f00
// RELOC: 0x12 REL32 _FUN_00593f9a
DEFINE_CTOR_STD_A(CtorStdA_0040e9d0, ::InitTgtA_00b83f00)

// FUNCTION: SpinTires.exe 0x00403430 @FUN_00403430@4 size=12
// RELOC: 0x4 REL32 _FUN_004034b0
extern "C" void __fastcall FUN_004034b0(void*);
extern "C" void* __fastcall FUN_00403430(void* self) { FUN_004034b0(self); return self; }

// FUNCTION: SpinTires.exe 0x00403b50 _FUN_00403b50 size=29
// RELOC: 0xd REL32 __CIcos
extern "C" float __cdecl FUN_00403b50(float x) {
    __declspec(align(8)) double d = (double)x;
    return (float)cos(d);
}

// FUNCTION: SpinTires.exe 0x00403c70 ?SqrtInto@SqrtIntoA_00403c70@exe_a@@QAEXPAM@Z size=23
// RELOC: 0x7 REL32 FUN_00404520
namespace exe_a { struct SqrtIntoA_00403c70 { float m_x; void SqrtInto(float* out); };
void SqrtIntoA_00403c70::SqrtInto(float* out) { *out = FUN_00404520(m_x); } }

// FUNCTION: SpinTires.exe 0x00403d70 _FUN_00403d70 size=22
// RELOC: 0x9 REL32 __CIatan2
extern "C" float __cdecl FUN_00403d70(float x, float y) {
    return (float)atan2((double)x, (double)y);
}

// FUNCTION: SpinTires.exe 0x004041d0 _SqrtCallA_004041d0 size=17
// RELOC: 0x9 REL32 FUN_004041b0
extern "C" float __cdecl SqrtCallA_004041d0(float x) { return FUN_004041b0(x); }

// FUNCTION: SpinTires.exe 0x00409710 ?EnsureDoubled@EnsureDoubledA@exe_a@@QAEPAXPAXH@Z size=49
// RELOC: 0x22 REL32 FUN_005973d0
void* exe_a::EnsureDoubledA::EnsureDoubled(void* alloc, int n) {
    int cap = (int)(m_capacity & 0x3fffffffu);
    if (cap < n) {
        int want = cap + cap;
        if (n >= want) want = n;
        return FUN_005973d0(alloc, this, want, 0x30);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00409800 ?ReleaseWithAlloc@BufVecA4_00409800@exe_a@@QAEXPAX@Z size=58
namespace exe_a { struct BufVecA4_00409800 { u8* m_data; u32 m_size; u32 m_cap; void ReleaseWithAlloc(void*); };
void BufVecA4_00409800::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap; m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtblA* vt = *(DeallocVtblA**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0; m_cap = 0x80000000u;
} }

// FUNCTION: SpinTires.exe 0x0040b280 ?methodA@RetSelf2A@@QAEPAU1@H@Z size=19
// RELOC: 0x9 REL32 _FUN_00597800
struct OpaqueTargetA { void call(int arg); };
struct RetSelf2A { RetSelf2A* methodA(int arg); };
RetSelf2A* RetSelf2A::methodA(int arg) { ((OpaqueTargetA*)this)->call(arg); return this; }

// FUNCTION: SpinTires.exe 0x0040b5c0 ?AddMulTP@Svec4A_0040b5c0@exe_a@@QAEXPBMPBU12@@Z size=66
namespace exe_a { struct Svec4A_0040b5c0 { float m_x, m_y, m_z, m_w; void AddMulTP(const float*, const Svec4A_0040b5c0*); };
void Svec4A_0040b5c0::AddMulTP(const float* p, const Svec4A_0040b5c0* a) {
    float t = *p;
    m_x = m_x + a->m_x * t; m_y = m_y + a->m_y * t;
    m_z = m_z + a->m_z * t; m_w = m_w + a->m_w * t;
} }

// FUNCTION: SpinTires.exe 0x0040b920 ?Set@Sb900A_0040b920@exe_a@@QAEXPBUSb880Acopy@2@@Z size=30
namespace exe_a { struct Sb880Acopy { u32 m_0,m_4,m_8,m_c; };
struct Sb900A_0040b920 { u8 pad[0x20]; u32 m_20,m_24,m_28,m_2c; void Set(const Sb880Acopy*); };
void Sb900A_0040b920::Set(const Sb880Acopy* p) { m_20=p->m_0; m_24=p->m_4; m_28=p->m_8; m_2c=p->m_c; } }

// FUNCTION: SpinTires.exe 0x0040e440 ?Init@CtorFastA_0040e440@exe_a@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_0040e290@4
// RELOC: 0x11 REL32 _FUN_00593f9a
extern "C" void __fastcall FUN_0040e290(void*);
DEFINE_CTOR_FAST_A(CtorFastA_0040e440, FUN_0040e290)

// FUNCTION: SpinTires.exe 0x0040e800 @FUN_0040e800@4 size=7
// RELOC: 0x2 REL32 _FUN_004114f0@4
extern "C" void __fastcall FUN_0040e800(void* self) { FUN_004114f0(self); }

// FUNCTION: SpinTires.exe 0x00413390 @FUN_00413390@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_00413390(std::basic_string<char, std::char_traits<char>, std::allocator<char> >* s) { s->~basic_string(); }

// FUNCTION: SpinTires.exe 0x0041c410 _FUN_0041c410@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_ExeB_00CCD470
// RELOC: 0x15 DIR32 _g_ExeB_00CCD470
// RELOC: 0x1a DIR32 _g_ExeB_00CCD470
// RELOC: 0x24 DIR32 _g_ExeB_00CCD470
// RELOC: 0x29 DIR32 _g_ExeB_00CCD470
extern "C" u32* __stdcall FUN_0041c410(void* unused) {
    void* p = FUN_00404710(1);
    if (p) { *(void**)p = &_g_ExeB_00CCD470; } else { p = 0; }
    _g_ExeB_00CCD470 = (u32)p;
    return (u32*)&_g_ExeB_00CCD470;
}

// FUNCTION: SpinTires.exe 0x0041cc80 ??1ExeJStrDerivedA@exe_a@@QAE@XZ size=9
// RELOC: 0x5 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ

// Wave 30 skipped candidates (7): 0x00419a60 (76 B) and 0x00419ac0 (80 B) are
// /OPT:ICF duplicates of 0x00419d30 / 0x00419d90 already owned by this unit.
// Remaining 5 not attempted in this wave: 0x00402870, 0x00404d40, 0x00405280,
// 0x0040a100, 0x0040a730.

// ===========================================================================
// Wave 39 exact-twin harvest: overflow-checked vector allocators
// (exe_w38::AllocChecked<Stride, Tag>::Alloc from exe/exe_w38_misc.h).
// ===========================================================================
#include "exe/exe_w38_misc.h"

// FUNCTION: SpinTires.exe 0x00403710 ?Alloc@?$AllocChecked@$0GA@$0DOI@@exe_w38@@SIPAXI@Z size=79
template struct exe_w38::AllocChecked<96, 1000>;
// FUNCTION: SpinTires.exe 0x00404710 ?Alloc@?$AllocChecked@$03$0DOJ@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1001>;
// FUNCTION: SpinTires.exe 0x00409060 ?Alloc@?$AllocChecked@$03$0DOK@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1002>;
// FUNCTION: SpinTires.exe 0x00409170 ?Alloc@?$AllocChecked@$07$0DOL@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 1003>;
// FUNCTION: SpinTires.exe 0x00409280 ?Alloc@?$AllocChecked@$07$0DOM@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 1004>;
// FUNCTION: SpinTires.exe 0x004093a0 ?Alloc@?$AllocChecked@$0HI@$0DON@@exe_w38@@SIPAXI@Z size=86
template struct exe_w38::AllocChecked<120, 1005>;
// FUNCTION: SpinTires.exe 0x004094d0 ?Alloc@?$AllocChecked@$03$0DOO@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1006>;
// FUNCTION: SpinTires.exe 0x004095b0 ?Alloc@?$AllocChecked@$03$0DOP@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1007>;

// Wave 39 exact-twin harvest: EH-frame singleton initialisers (11 B).
extern "C" void FUN_00415440(void);
extern "C" void FUN_00416160(void);
extern "C" void FUN_004162c0(void);
extern "C" char g_exe_a_00CCD3F0;
extern "C" char g_exe_a_00CCD470;
extern "C" char g_exe_a_00CCD490;

// FUNCTION: SpinTires.exe 0x004107a0 _FUN_004107a0 size=11
// RELOC: 0x6 DIR32 _g_exe_a_00CCD3F0
extern "C" void* FUN_004107a0(void) { FUN_00415440(); return &g_exe_a_00CCD3F0; }

// FUNCTION: SpinTires.exe 0x00411170 _FUN_00411170 size=11
// RELOC: 0x6 DIR32 _g_exe_a_00CCD470
extern "C" void* FUN_00411170(void) { FUN_00416160(); return &g_exe_a_00CCD470; }

// FUNCTION: SpinTires.exe 0x00411200 _FUN_00411200 size=11
// RELOC: 0x6 DIR32 _g_exe_a_00CCD490
extern "C" void* FUN_00411200(void) { FUN_004162c0(); return &g_exe_a_00CCD490; }

// Wave 39 exact-twin harvest: TlsGetValue value return (13 B).
extern "C" s32 g_EA_TlsIdx_00CBA834;  // 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// FUNCTION: SpinTires.exe 0x00404a40 _FUN_00404a40 size=13
// RELOC: 0x1 DIR32 _g_EA_TlsIdx_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void* __cdecl FUN_00404a40(void) { return TlsGetValue((unsigned long)g_EA_TlsIdx_00CBA834); }

// ===========================================================================
// Wave 40: TLS allocator allocation twins (shape of 0x00524f30 [100%, 28 B]).
// ===========================================================================
struct EA_AllocVtbl40 {
    u8 m_pad[4];
    void* (__stdcall* m_alloc)(u32 size);
    void (__stdcall* m_free)(void* p, u32 size);
};
struct EA_AllocCtx40 { EA_AllocVtbl40* m_vtbl; };
struct EA_Tls40 { u8 m_pad[0x2c]; EA_AllocCtx40* m_alloc; };
DECOMP_OFFSET_ASSERT(EA_Tls40, m_alloc, 0x2c);
DECOMP_OFFSET_ASSERT(EA_AllocVtbl40, m_alloc, 0x04);
DECOMP_OFFSET_ASSERT(EA_AllocVtbl40, m_free, 0x08);

// FUNCTION: SpinTires.exe 0x00401230 _FUN_00401230 size=28
// RELOC: 0x1 DIR32 _g_EA_TlsIdx_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00401230() {
    ((EA_Tls40*)TlsGetValue((unsigned long)g_EA_TlsIdx_00CBA834))->m_alloc->m_vtbl->m_alloc(0x290);
}

// Wave 39 skipped candidates in this unit: 0x00404d40 / 0x00405280 /
//   0x0040a100 / 0x0040a730 were already documented as W30 skips.
//
// Wave 40 big-lo twin survey skips (LTCG-ABI, 19 x 29-30 B prefix twins of
// plain Count getters): the raw scanner matched only the leading 29/30 B of
// the 51-56 B bounds-checked At(int) bodies, e.g. 0x00410cf0 -> 0x00410cd0,
// 0x00411630 -> 0x00411610, 0x00411950 -> 0x00411930, 0x00411b60 -> 0x00411b40,
// 0x00411da0 -> 0x00411d50, 0x00411fb0 -> 0x00411f90, 0x004121c0 -> 0x004121a0,
// 0x004125e0 -> 0x004125c0 (exe_a); 0x00432060 -> 0x00432040, 0x00432270 ->
// 0x00432250 (exe_b); 0x004744a0 -> 0x00474480 (exe_d); 0x0048a800 ->
// 0x0048a7e0, 0x0048ad50 -> 0x0048ad30, 0x0049b860 -> 0x0049b840 (exe_e);
// 0x004a7910 -> 0x004a78f0 (exe_f); 0x005062c0 -> 0x005062a0, 0x00506550 ->
// 0x00506500 (exe_i); 0x00548820 -> 0x00548800 (exe_k). First differing
// instruction at 0x1d: target `cmpl %eax,%esi` (bounds check against an
// index live-in ESI, followed by `jb`/`call [__imp___invalid_parameter_noinfo]`
// and scaled-pointer return) vs template `retl`. Wall class: LTCG-ABI
// (custom-reg ESI input; no standard single-TU MSVC 9 C++ ABI emits it).
//   0x004de180 (31 B prefix of template 0x00536ff0) is a mid-function split
//   fragment inside FUN_004de0a0 (205 B); wall class: split fragment, not a
//   standalone function in analysis/SpinTires.exe/functions.tsv.
