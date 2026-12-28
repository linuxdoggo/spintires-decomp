#include "exe/exe_h.h"
#include <math.h>


// ---------------------------------------------------------------------------
// SpinTires.exe 0x004e0000..0x004fffff (unit exe/exe_h).
//
// Data-reference globals are pinned with explicit // RELOC: lines (the exe has
// no PE .reloc section, so tools/decomp_extract.py cannot recover them).
// ---------------------------------------------------------------------------

// Pointer triple used by 0x004e6030 (vector-like container in .data).
extern "C" s32 g_EH_CountA;  // SpinTires.exe 0x00ccd434
extern "C" s32 g_EH_CountB;  // SpinTires.exe 0x00ccd43c

namespace exe_h {

// ===========================================================================
// Array-size accessors: (end - begin) >> k over SpanC10.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x004e5b20 @FUN_004e5b20@4 size=10
extern "C" s32 __fastcall FUN_004e5b20(SpanC10* self) {
    return (self->m_end - self->m_begin) >> 2;
}

// FUNCTION: SpinTires.exe 0x004ebff0 @FUN_004ebff0@4 size=10
extern "C" s32 __fastcall FUN_004ebff0(SpanC10* self) {
    return (self->m_end - self->m_begin) >> 4;
}

// FUNCTION: SpinTires.exe 0x004ec7a0 @FUN_004ec7a0@4 size=10
extern "C" s32 __fastcall FUN_004ec7a0(SpanC10* self) {
    return (self->m_end - self->m_begin) >> 3;
}

// FUNCTION: SpinTires.exe 0x004f1100 @FUN_004f1100@4 size=10
extern "C" s32 __fastcall FUN_004f1100(SpanC10* self) {
    return (self->m_end - self->m_begin) >> 2;
}

// FUNCTION: SpinTires.exe 0x004f1130 @FUN_004f1130@4 size=10
extern "C" s32 __fastcall FUN_004f1130(SpanC10* self) {
    return (self->m_end - self->m_begin) >> 2;
}

// FUNCTION: SpinTires.exe 0x004f7020 @FUN_004f7020@4 size=10
extern "C" s32 __fastcall FUN_004f7020(SpanC10* self) {
    return (self->m_end - self->m_begin) >> 2;
}

// FUNCTION: SpinTires.exe 0x004f8020 @FUN_004f8020@4 size=10
extern "C" s32 __fastcall FUN_004f8020(SpanC10* self) {
    return (self->m_end - self->m_begin) >> 2;
}

// FUNCTION: SpinTires.exe 0x004f80f0 @FUN_004f80f0@4 size=10
extern "C" s32 __fastcall FUN_004f80f0(SpanC10* self) {
    return (self->m_end - self->m_begin) >> 2;
}

// FUNCTION: SpinTires.exe 0x004fbdf0 @FUN_004fbdf0@4 size=10
extern "C" s32 __fastcall FUN_004fbdf0(SpanC10* self) {
    return (self->m_end - self->m_begin) >> 6;
}

// FUNCTION: SpinTires.exe 0x004fd3c0 @FUN_004fd3c0@4 size=10
extern "C" s32 __fastcall FUN_004fd3c0(SpanC10* self) {
    return (self->m_end - self->m_begin) >> 2;
}

// FUNCTION: SpinTires.exe 0x004fd5a0 @FUN_004fd5a0@4 size=10
extern "C" s32 __fastcall FUN_004fd5a0(SpanC10* self) {
    return (self->m_end - self->m_begin) >> 4;
}

// ===========================================================================
// "Is any complete element present?" accessors: ((end - begin) & mask) != 0.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x004f7030 @FUN_004f7030@4 size=15
extern "C" s32 __fastcall FUN_004f7030(SpanC10* self) {
    return ((self->m_end - self->m_begin) & 0xfffffffc) == 0;
}

// FUNCTION: SpinTires.exe 0x004fd3d0 @FUN_004fd3d0@4 size=15
extern "C" s32 __fastcall FUN_004fd3d0(SpanC10* self) {
    return ((self->m_end - self->m_begin) & 0xfffffffc) == 0;
}

// FUNCTION: SpinTires.exe 0x004fbe00 @FUN_004fbe00@4 size=15
extern "C" s32 __fastcall FUN_004fbe00(SpanC10* self) {
    return ((self->m_end - self->m_begin) & 0xffffffc0) == 0;
}

// ===========================================================================
// Compare-field-to-zero predicates.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x004ec180 @FUN_004ec180@4 size=8
extern "C" s32 __fastcall FUN_004ec180(Int0* self) {
    return self->m_value == 0;
}

// FUNCTION: SpinTires.exe 0x004f2180 @FUN_004f2180@4 size=8
extern "C" s32 __fastcall FUN_004f2180(Int0* self) {
    return self->m_value == 0;
}

// FUNCTION: SpinTires.exe 0x004f9ff0 @FUN_004f9ff0@4 size=8
extern "C" s32 __fastcall FUN_004f9ff0(Int0* self) {
    return self->m_value == 0;
}

// FUNCTION: SpinTires.exe 0x004fa890 @FUN_004fa890@4 size=8
extern "C" s32 __fastcall FUN_004fa890(Int0* self) {
    return self->m_value == 0;
}

// FUNCTION: SpinTires.exe 0x004facd0 @FUN_004facd0@4 size=8
extern "C" s32 __fastcall FUN_004facd0(Int0* self) {
    return self->m_value == 0;
}

// FUNCTION: SpinTires.exe 0x004ff940 @FUN_004ff940@4 size=8
extern "C" s32 __fastcall FUN_004ff940(Int0* self) {
    return self->m_value == 0;
}

// FUNCTION: SpinTires.exe 0x004ff950 @FUN_004ff950@4 size=8
extern "C" s32 __fastcall FUN_004ff950(Int0* self) {
    return self->m_value == 0;
}

// FUNCTION: SpinTires.exe 0x004e8bb0 @FUN_004e8bb0@4 size=9
extern "C" s32 __fastcall FUN_004e8bb0(Int20* self) {
    return self->m_value == 0;
}

// ===========================================================================
// Field stores.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x004e8c10 @FUN_004e8c10@4 size=10
extern "C" void __fastcall FUN_004e8c10(WordA6* self) {
    self->m_word = 0;
}

// ===========================================================================
// Element-count getters: 0 when begin is null, else (last - begin) / N.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x004e5e50 @FUN_004e5e50@4 size=31
extern "C" s32 __fastcall FUN_004e5e50(SpanC14* self) {
    if (self->m_first == 0) {
        return 0;
    }
    return (self->m_last - self->m_first) / 68;
}

// FUNCTION: SpinTires.exe 0x004e7030 @FUN_004e7030@4 size=31
extern "C" s32 __fastcall FUN_004e7030(SpanC14* self) {
    if (self->m_first == 0) {
        return 0;
    }
    return (self->m_last - self->m_first) / 84;
}

// FUNCTION: SpinTires.exe 0x004ea410 @FUN_004ea410@4 size=33
extern "C" s32 __fastcall FUN_004ea410(SpanC14* self) {
    if (self->m_first == 0) {
        return 0;
    }
    return (self->m_last - self->m_first) / 56;
}

// FUNCTION: SpinTires.exe 0x004ec190 @FUN_004ec190@4 size=31
extern "C" s32 __fastcall FUN_004ec190(SpanC14* self) {
    if (self->m_first == 0) {
        return 0;
    }
    return (self->m_last - self->m_first) / 36;
}

// FUNCTION: SpinTires.exe 0x004eff10 @FUN_004eff10@4 size=33
extern "C" s32 __fastcall FUN_004eff10(SpanC14* self) {
    if (self->m_first == 0) {
        return 0;
    }
    return (self->m_last - self->m_first) / 232;
}

// FUNCTION: SpinTires.exe 0x004f1750 @FUN_004f1750@4 size=30
extern "C" s32 __fastcall FUN_004f1750(SpanC14* self) {
    if (self->m_first == 0) {
        return 0;
    }
    return (self->m_last - self->m_first) / 12;
}

// FUNCTION: SpinTires.exe 0x004f2760 @FUN_004f2760@4 size=31
extern "C" s32 __fastcall FUN_004f2760(SpanC14* self) {
    if (self->m_first == 0) {
        return 0;
    }
    return (self->m_last - self->m_first) / 20;
}

// FUNCTION: SpinTires.exe 0x004f2780 @FUN_004f2780@4 size=31
extern "C" s32 __fastcall FUN_004f2780(SpanC14* self) {
    if (self->m_first == 0) {
        return 0;
    }
    return (self->m_last - self->m_first) / 36;
}

// FUNCTION: SpinTires.exe 0x004f3f10 @FUN_004f3f10@4 size=28
extern "C" s32 __fastcall FUN_004f3f10(SpanC14* self) {
    if (self->m_first == 0) {
        return 0;
    }
    return (self->m_last - self->m_first) / 6;
}

// FUNCTION: SpinTires.exe 0x004f4280 @FUN_004f4280@4 size=31
extern "C" s32 __fastcall FUN_004f4280(SpanC14* self) {
    if (self->m_first == 0) {
        return 0;
    }
    return (self->m_last - self->m_first) / 160;
}

// FUNCTION: SpinTires.exe 0x004f5620 @FUN_004f5620@4 size=31
extern "C" s32 __fastcall FUN_004f5620(SpanC14* self) {
    if (self->m_first == 0) {
        return 0;
    }
    return (self->m_last - self->m_first) / 144;
}

// FUNCTION: SpinTires.exe 0x004f56a0 @FUN_004f56a0@4 size=31
extern "C" s32 __fastcall FUN_004f56a0(SpanC14* self) {
    if (self->m_first == 0) {
        return 0;
    }
    return (self->m_last - self->m_first) / 84;
}

// FUNCTION: SpinTires.exe 0x004fad90 @FUN_004fad90@4 size=31
extern "C" s32 __fastcall FUN_004fad90(SpanC14* self) {
    if (self->m_first == 0) {
        return 0;
    }
    return (self->m_last - self->m_first) / 216;
}

// FUNCTION: SpinTires.exe 0x004fe260 @FUN_004fe260@4 size=31
extern "C" s32 __fastcall FUN_004fe260(SpanC14* self) {
    if (self->m_first == 0) {
        return 0;
    }
    return (self->m_last - self->m_first) / 20;
}

// FUNCTION: SpinTires.exe 0x004fe510 @FUN_004fe510@4 size=31
extern "C" s32 __fastcall FUN_004fe510(SpanC14* self) {
    if (self->m_first == 0) {
        return 0;
    }
    return (self->m_last - self->m_first) / 48;
}

// ===========================================================================
// Global .data container count (/52).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x004e6030 _FUN_004e6030 size=36
// RELOC: 0x1 DIR32 _g_EH_CountA
// RELOC: 0xc DIR32 _g_EH_CountB
extern "C" s32 __cdecl FUN_004e6030() {
    if (g_EH_CountA == 0) {
        return 0;
    }
    return (g_EH_CountB - g_EH_CountA) / 52;
}

// ===========================================================================
// Byte-difference getters over wide spans.
// ===========================================================================

// Residue: target `mov ecx, [ecx+0x400]` vs base `<nop>` (register/schedule: target splits `sub eax, [ecx+0x400]`).
// FUNCTION: SpinTires.exe 0x004fbb70 @FUN_004fbb70@4 size=15
extern "C" s32 __fastcall FUN_004fbb70(Span400* self) {
    return self->m_end - self->m_begin;
}

// Residue: target `mov ecx, [ecx+0x100]` vs base `<nop>` (register/schedule: target splits `sub eax, [ecx+0x100]`).
// FUNCTION: SpinTires.exe 0x004fbc80 @FUN_004fbc80@4 size=15
extern "C" s32 __fastcall FUN_004fbc80(Span100* self) {
    return self->m_end - self->m_begin;
}

// ===========================================================================
// 2-D grid accessor (thiscall, two stack args, callee-clean).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x004fa440 ?GetA@Grid@exe_h@@QAEHHH@Z size=23
s32 Grid::GetA(int x, int y) {
    return m_base + (m_stride * y + x) * 0x401;
}

// FUNCTION: SpinTires.exe 0x004fa810 ?GetB@Grid@exe_h@@QAEHHH@Z size=23
s32 Grid::GetB(int x, int y) {
    return m_base + (m_stride * y + x) * 0x401;
}

// ===========================================================================
// Floating-point helpers.
// ===========================================================================

// Global double constant at 0x00c56d58 (value 0.0), read by 0x004e8890.
extern "C" double g_EH_DoubleC;

// Global float constant at 0x00c532c0 (value 0.5f), read by 0x004fb8a0.
extern "C" float g_EH_Float05;

// FUNCTION: SpinTires.exe 0x004e8850 ?Scale@Vec4@exe_h@@QAEXPAM@Z size=49
void Vec4::Scale(float* s) {
    float q = *s;
    x *= q;
    y *= q;
    z *= q;
    w *= q;
}

// FUNCTION: SpinTires.exe 0x004e8890 ?NormInto@Vec4@exe_h@@QAEXPAM@Z size=51
// RELOC: 0x15 DIR32 _g_EH_DoubleC
void Vec4::NormInto(float* out) {
    float& a = x;
    float& b = y;
    float& c = z;
    float r = a * a + g_EH_DoubleC;
    r = b * b + r;
    r = c * c + r;
    *out = r;
}

// FUNCTION: SpinTires.exe 0x004e87c0 ?Transform@Vec4Out@exe_h@@QAEXPBUMat4@2@PBUVec4@2@@Z size=143
void Vec4Out::Transform(const Mat4* mat, const Vec4* v) {
    float a = v->x;
    float b = v->y;
    float c = v->z;
    x = b * mat->m[4] + a * mat->m[0] + c * mat->m[8];
    y = b * mat->m[5] + a * mat->m[1] + c * mat->m[9];
    z = b * mat->m[6] + a * mat->m[2] + c * mat->m[10];
    w = b * mat->m[7] + a * mat->m[3] + c * mat->m[11];
}

// FUNCTION: SpinTires.exe 0x004e8aa0 ?Transform2@Vec4Out@exe_h@@QAEXPBUMat4@2@PBUVec4@2@@Z size=143
void Vec4Out::Transform2(const Mat4* mat, const Vec4* v) {
    float a = v->x;
    float b = v->y;
    float c = v->z;
    x = b * mat->m[4] + a * mat->m[0] + c * mat->m[8];
    y = b * mat->m[5] + a * mat->m[1] + c * mat->m[9];
    z = b * mat->m[6] + a * mat->m[2] + c * mat->m[10];
    w = b * mat->m[7] + a * mat->m[3] + c * mat->m[11];
}

// Ordered float compare: returns 1 when a->m_value < b->m_value.
// FUNCTION: SpinTires.exe 0x004ec530 _FUN_004ec530 size=32
extern "C" s32 __cdecl FUN_004ec530(F4* a, F4* b) {
    return a->m_value < b->m_value;
}

// Residue: target `<nop>` vs base `fstp dword ptr [esp+0x8], st` (register/schedule: FP store scheduling).
// FUNCTION: SpinTires.exe 0x004fb8a0 @FUN_004fb8a0@16 size=85
// RELOC: 0x1a DIR32 _g_EH_Float05
extern "C" void __fastcall FUN_004fb8a0(IntPair* src, Vec2* v, Out28* out, s32 arg2) {
    float t[4];
    t[0] = v->x;
    t[1] = v->y;
    out->f00 = ((int*)t)[0];
    t[2] = g_EH_Float05;
    out->f04 = ((int*)t)[1];
    t[3] = 1.0f;
    out->f08 = ((int*)t)[2];
    out->f0C = ((int*)t)[3];
    out->f10 = arg2;
    out->f14 = src->m0;
    out->f18 = src->m4;
}

// ===========================================================================
// Empty bodies (`ret` only): 158 /OPT:ICF-folded no-op functions.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x004e0020 _FUN_004e0020 size=1
extern "C" void FUN_004e0020() {}
// FUNCTION: SpinTires.exe 0x004e00c0 _FUN_004e00c0 size=1
extern "C" void FUN_004e00c0() {}
// FUNCTION: SpinTires.exe 0x004e0160 _FUN_004e0160 size=1
extern "C" void FUN_004e0160() {}
// FUNCTION: SpinTires.exe 0x004e0a50 _FUN_004e0a50 size=1
extern "C" void FUN_004e0a50() {}
// FUNCTION: SpinTires.exe 0x004e0c40 _FUN_004e0c40 size=1
extern "C" void FUN_004e0c40() {}
// FUNCTION: SpinTires.exe 0x004e0cd0 _FUN_004e0cd0 size=1
extern "C" void FUN_004e0cd0() {}
// FUNCTION: SpinTires.exe 0x004e0cf0 _FUN_004e0cf0 size=1
extern "C" void FUN_004e0cf0() {}
// FUNCTION: SpinTires.exe 0x004e0dd0 _FUN_004e0dd0 size=1
extern "C" void FUN_004e0dd0() {}
// FUNCTION: SpinTires.exe 0x004e0df0 _FUN_004e0df0 size=1
extern "C" void FUN_004e0df0() {}
// FUNCTION: SpinTires.exe 0x004e0e10 _FUN_004e0e10 size=1
extern "C" void FUN_004e0e10() {}
// FUNCTION: SpinTires.exe 0x004e0f50 _FUN_004e0f50 size=1
extern "C" void FUN_004e0f50() {}
// FUNCTION: SpinTires.exe 0x004e10c0 _FUN_004e10c0 size=1
extern "C" void FUN_004e10c0() {}
// FUNCTION: SpinTires.exe 0x004e12a0 _FUN_004e12a0 size=1
extern "C" void FUN_004e12a0() {}
// FUNCTION: SpinTires.exe 0x004e1440 _FUN_004e1440 size=1
extern "C" void FUN_004e1440() {}
// FUNCTION: SpinTires.exe 0x004e1610 _FUN_004e1610 size=1
extern "C" void FUN_004e1610() {}
// FUNCTION: SpinTires.exe 0x004e1680 _FUN_004e1680 size=1
extern "C" void FUN_004e1680() {}
// FUNCTION: SpinTires.exe 0x004e16e0 _FUN_004e16e0 size=1
extern "C" void FUN_004e16e0() {}
// FUNCTION: SpinTires.exe 0x004e17e0 _FUN_004e17e0 size=1
extern "C" void FUN_004e17e0() {}
// FUNCTION: SpinTires.exe 0x004e18d0 _FUN_004e18d0 size=1
extern "C" void FUN_004e18d0() {}
// FUNCTION: SpinTires.exe 0x004e1940 _FUN_004e1940 size=1
extern "C" void FUN_004e1940() {}
// FUNCTION: SpinTires.exe 0x004e1990 _FUN_004e1990 size=1
extern "C" void FUN_004e1990() {}
// FUNCTION: SpinTires.exe 0x004e1a00 _FUN_004e1a00 size=1
extern "C" void FUN_004e1a00() {}
// FUNCTION: SpinTires.exe 0x004e1a80 _FUN_004e1a80 size=1
extern "C" void FUN_004e1a80() {}
// FUNCTION: SpinTires.exe 0x004e1ac0 _FUN_004e1ac0 size=1
extern "C" void FUN_004e1ac0() {}
// FUNCTION: SpinTires.exe 0x004e1b30 _FUN_004e1b30 size=1
extern "C" void FUN_004e1b30() {}
// FUNCTION: SpinTires.exe 0x004e2530 _FUN_004e2530 size=1
extern "C" void FUN_004e2530() {}
// FUNCTION: SpinTires.exe 0x004e2560 _FUN_004e2560 size=1
extern "C" void FUN_004e2560() {}
// FUNCTION: SpinTires.exe 0x004e2590 _FUN_004e2590 size=1
extern "C" void FUN_004e2590() {}
// FUNCTION: SpinTires.exe 0x004e25c0 _FUN_004e25c0 size=1
extern "C" void FUN_004e25c0() {}
// FUNCTION: SpinTires.exe 0x004e31c0 _FUN_004e31c0 size=1
extern "C" void FUN_004e31c0() {}
// FUNCTION: SpinTires.exe 0x004e34c0 _FUN_004e34c0 size=1
extern "C" void FUN_004e34c0() {}
// FUNCTION: SpinTires.exe 0x004e34f0 _FUN_004e34f0 size=1
extern "C" void FUN_004e34f0() {}
// FUNCTION: SpinTires.exe 0x004e3520 _FUN_004e3520 size=1
extern "C" void FUN_004e3520() {}
// FUNCTION: SpinTires.exe 0x004e3550 _FUN_004e3550 size=1
extern "C" void FUN_004e3550() {}
// FUNCTION: SpinTires.exe 0x004e3930 _FUN_004e3930 size=1
extern "C" void FUN_004e3930() {}
// FUNCTION: SpinTires.exe 0x004e3960 _FUN_004e3960 size=1
extern "C" void FUN_004e3960() {}
// FUNCTION: SpinTires.exe 0x004e4620 _FUN_004e4620 size=1
extern "C" void FUN_004e4620() {}
// FUNCTION: SpinTires.exe 0x004e4a10 _FUN_004e4a10 size=1
extern "C" void FUN_004e4a10() {}
// FUNCTION: SpinTires.exe 0x004e5d40 _FUN_004e5d40 size=1
extern "C" void FUN_004e5d40() {}
// FUNCTION: SpinTires.exe 0x004e5db0 _FUN_004e5db0 size=1
extern "C" void FUN_004e5db0() {}
// FUNCTION: SpinTires.exe 0x004e6020 _FUN_004e6020 size=1
extern "C" void FUN_004e6020() {}
// FUNCTION: SpinTires.exe 0x004e67d0 _FUN_004e67d0 size=1
extern "C" void FUN_004e67d0() {}
// FUNCTION: SpinTires.exe 0x004e75e0 _FUN_004e75e0 size=1
extern "C" void FUN_004e75e0() {}
// FUNCTION: SpinTires.exe 0x004e7770 _FUN_004e7770 size=1
extern "C" void FUN_004e7770() {}
// FUNCTION: SpinTires.exe 0x004e77d0 _FUN_004e77d0 size=1
extern "C" void FUN_004e77d0() {}
// FUNCTION: SpinTires.exe 0x004e7870 _FUN_004e7870 size=1
extern "C" void FUN_004e7870() {}
// FUNCTION: SpinTires.exe 0x004e7bd0 _FUN_004e7bd0 size=1
extern "C" void FUN_004e7bd0() {}
// FUNCTION: SpinTires.exe 0x004e7cb0 _FUN_004e7cb0 size=1
extern "C" void FUN_004e7cb0() {}
// FUNCTION: SpinTires.exe 0x004e7d10 _FUN_004e7d10 size=1
extern "C" void FUN_004e7d10() {}
// FUNCTION: SpinTires.exe 0x004e7e00 _FUN_004e7e00 size=1
extern "C" void FUN_004e7e00() {}
// FUNCTION: SpinTires.exe 0x004e7e70 _FUN_004e7e70 size=1
extern "C" void FUN_004e7e70() {}
// FUNCTION: SpinTires.exe 0x004e7fd0 _FUN_004e7fd0 size=1
extern "C" void FUN_004e7fd0() {}
// FUNCTION: SpinTires.exe 0x004e8000 _FUN_004e8000 size=1
extern "C" void FUN_004e8000() {}
// FUNCTION: SpinTires.exe 0x004e8370 _FUN_004e8370 size=1
extern "C" void FUN_004e8370() {}
// FUNCTION: SpinTires.exe 0x004e83a0 _FUN_004e83a0 size=1
extern "C" void FUN_004e83a0() {}
// FUNCTION: SpinTires.exe 0x004e84a0 _FUN_004e84a0 size=1
extern "C" void FUN_004e84a0() {}
// FUNCTION: SpinTires.exe 0x004e88f0 _FUN_004e88f0 size=1
extern "C" void FUN_004e88f0() {}
// FUNCTION: SpinTires.exe 0x004e95f0 _FUN_004e95f0 size=1
extern "C" void FUN_004e95f0() {}
// FUNCTION: SpinTires.exe 0x004e9c60 _FUN_004e9c60 size=1
extern "C" void FUN_004e9c60() {}
// FUNCTION: SpinTires.exe 0x004e9e60 _FUN_004e9e60 size=1
extern "C" void FUN_004e9e60() {}
// FUNCTION: SpinTires.exe 0x004ea040 _FUN_004ea040 size=1
extern "C" void FUN_004ea040() {}
// FUNCTION: SpinTires.exe 0x004ea330 _FUN_004ea330 size=1
extern "C" void FUN_004ea330() {}
// FUNCTION: SpinTires.exe 0x004ea840 _FUN_004ea840 size=1
extern "C" void FUN_004ea840() {}
// FUNCTION: SpinTires.exe 0x004eb650 _FUN_004eb650 size=1
extern "C" void FUN_004eb650() {}
// FUNCTION: SpinTires.exe 0x004ec440 _FUN_004ec440 size=1
extern "C" void FUN_004ec440() {}
// FUNCTION: SpinTires.exe 0x004ec6f0 _FUN_004ec6f0 size=1
extern "C" void FUN_004ec6f0() {}
// FUNCTION: SpinTires.exe 0x004ec840 _FUN_004ec840 size=1
extern "C" void FUN_004ec840() {}
// FUNCTION: SpinTires.exe 0x004ecbb0 _FUN_004ecbb0 size=1
extern "C" void FUN_004ecbb0() {}
// FUNCTION: SpinTires.exe 0x004ed040 _FUN_004ed040 size=1
extern "C" void FUN_004ed040() {}
// FUNCTION: SpinTires.exe 0x004ed1e0 _FUN_004ed1e0 size=1
extern "C" void FUN_004ed1e0() {}
// FUNCTION: SpinTires.exe 0x004ed690 _FUN_004ed690 size=1
extern "C" void FUN_004ed690() {}
// FUNCTION: SpinTires.exe 0x004ed730 _FUN_004ed730 size=1
extern "C" void FUN_004ed730() {}
// FUNCTION: SpinTires.exe 0x004ed820 _FUN_004ed820 size=1
extern "C" void FUN_004ed820() {}
// FUNCTION: SpinTires.exe 0x004ed880 _FUN_004ed880 size=1
extern "C" void FUN_004ed880() {}
// FUNCTION: SpinTires.exe 0x004ed8b0 _FUN_004ed8b0 size=1
extern "C" void FUN_004ed8b0() {}
// FUNCTION: SpinTires.exe 0x004edc50 _FUN_004edc50 size=1
extern "C" void FUN_004edc50() {}
// FUNCTION: SpinTires.exe 0x004edd40 _FUN_004edd40 size=1
extern "C" void FUN_004edd40() {}
// FUNCTION: SpinTires.exe 0x004edde0 _FUN_004edde0 size=1
extern "C" void FUN_004edde0() {}
// FUNCTION: SpinTires.exe 0x004ede50 _FUN_004ede50 size=1
extern "C" void FUN_004ede50() {}
// FUNCTION: SpinTires.exe 0x004edec0 _FUN_004edec0 size=1
extern "C" void FUN_004edec0() {}
// FUNCTION: SpinTires.exe 0x004edf20 _FUN_004edf20 size=1
extern "C" void FUN_004edf20() {}
// FUNCTION: SpinTires.exe 0x004edf50 _FUN_004edf50 size=1
extern "C" void FUN_004edf50() {}
// FUNCTION: SpinTires.exe 0x004edf70 _FUN_004edf70 size=1
extern "C" void FUN_004edf70() {}
// FUNCTION: SpinTires.exe 0x004ee410 _FUN_004ee410 size=1
extern "C" void FUN_004ee410() {}
// FUNCTION: SpinTires.exe 0x004ee440 _FUN_004ee440 size=1
extern "C" void FUN_004ee440() {}
// FUNCTION: SpinTires.exe 0x004ee460 _FUN_004ee460 size=1
extern "C" void FUN_004ee460() {}
// FUNCTION: SpinTires.exe 0x004ef220 _FUN_004ef220 size=1
extern "C" void FUN_004ef220() {}
// FUNCTION: SpinTires.exe 0x004ef340 _FUN_004ef340 size=1
extern "C" void FUN_004ef340() {}
// FUNCTION: SpinTires.exe 0x004f0220 _FUN_004f0220 size=1
extern "C" void FUN_004f0220() {}
// FUNCTION: SpinTires.exe 0x004f12e0 _FUN_004f12e0 size=1
extern "C" void FUN_004f12e0() {}
// FUNCTION: SpinTires.exe 0x004f16d0 _FUN_004f16d0 size=1
extern "C" void FUN_004f16d0() {}
// FUNCTION: SpinTires.exe 0x004f19d0 _FUN_004f19d0 size=1
extern "C" void FUN_004f19d0() {}
// FUNCTION: SpinTires.exe 0x004f1e20 _FUN_004f1e20 size=1
extern "C" void FUN_004f1e20() {}
// FUNCTION: SpinTires.exe 0x004f21d0 _FUN_004f21d0 size=1
extern "C" void FUN_004f21d0() {}
// FUNCTION: SpinTires.exe 0x004f2570 _FUN_004f2570 size=1
extern "C" void FUN_004f2570() {}
// FUNCTION: SpinTires.exe 0x004f2800 _FUN_004f2800 size=1
extern "C" void FUN_004f2800() {}
// FUNCTION: SpinTires.exe 0x004f2ca0 _FUN_004f2ca0 size=1
extern "C" void FUN_004f2ca0() {}
// FUNCTION: SpinTires.exe 0x004f2d40 _FUN_004f2d40 size=1
extern "C" void FUN_004f2d40() {}
// FUNCTION: SpinTires.exe 0x004f2e40 _FUN_004f2e40 size=1
extern "C" void FUN_004f2e40() {}
// FUNCTION: SpinTires.exe 0x004f2ed0 _FUN_004f2ed0 size=1
extern "C" void FUN_004f2ed0() {}
// FUNCTION: SpinTires.exe 0x004f2f40 _FUN_004f2f40 size=1
extern "C" void FUN_004f2f40() {}
// FUNCTION: SpinTires.exe 0x004f2fc0 _FUN_004f2fc0 size=1
extern "C" void FUN_004f2fc0() {}
// FUNCTION: SpinTires.exe 0x004f3100 _FUN_004f3100 size=1
extern "C" void FUN_004f3100() {}
// FUNCTION: SpinTires.exe 0x004f31a0 _FUN_004f31a0 size=1
extern "C" void FUN_004f31a0() {}
// FUNCTION: SpinTires.exe 0x004f3290 _FUN_004f3290 size=1
extern "C" void FUN_004f3290() {}
// FUNCTION: SpinTires.exe 0x004f32c0 _FUN_004f32c0 size=1
extern "C" void FUN_004f32c0() {}
// FUNCTION: SpinTires.exe 0x004f3530 _FUN_004f3530 size=1
extern "C" void FUN_004f3530() {}
// FUNCTION: SpinTires.exe 0x004f3560 _FUN_004f3560 size=1
extern "C" void FUN_004f3560() {}
// FUNCTION: SpinTires.exe 0x004f5dc0 _FUN_004f5dc0 size=1
extern "C" void FUN_004f5dc0() {}
// FUNCTION: SpinTires.exe 0x004f5e40 _FUN_004f5e40 size=1
extern "C" void FUN_004f5e40() {}
// FUNCTION: SpinTires.exe 0x004f5f70 _FUN_004f5f70 size=1
extern "C" void FUN_004f5f70() {}
// FUNCTION: SpinTires.exe 0x004f5fd0 _FUN_004f5fd0 size=1
extern "C" void FUN_004f5fd0() {}
// FUNCTION: SpinTires.exe 0x004f60f0 _FUN_004f60f0 size=1
extern "C" void FUN_004f60f0() {}
// FUNCTION: SpinTires.exe 0x004f6290 _FUN_004f6290 size=1
extern "C" void FUN_004f6290() {}
// FUNCTION: SpinTires.exe 0x004f7170 _FUN_004f7170 size=1
extern "C" void FUN_004f7170() {}
// FUNCTION: SpinTires.exe 0x004f7190 _FUN_004f7190 size=1
extern "C" void FUN_004f7190() {}
// FUNCTION: SpinTires.exe 0x004f7370 _FUN_004f7370 size=1
extern "C" void FUN_004f7370() {}
// FUNCTION: SpinTires.exe 0x004f7b50 _FUN_004f7b50 size=1
extern "C" void FUN_004f7b50() {}
// FUNCTION: SpinTires.exe 0x004f7c60 _FUN_004f7c60 size=1
extern "C" void FUN_004f7c60() {}
// FUNCTION: SpinTires.exe 0x004f7da0 _FUN_004f7da0 size=1
extern "C" void FUN_004f7da0() {}
// FUNCTION: SpinTires.exe 0x004f8240 _FUN_004f8240 size=1
extern "C" void FUN_004f8240() {}
// FUNCTION: SpinTires.exe 0x004f8370 _FUN_004f8370 size=1
extern "C" void FUN_004f8370() {}
// FUNCTION: SpinTires.exe 0x004f8390 _FUN_004f8390 size=1
extern "C" void FUN_004f8390() {}
// FUNCTION: SpinTires.exe 0x004f8490 _FUN_004f8490 size=1
extern "C" void FUN_004f8490() {}
// FUNCTION: SpinTires.exe 0x004f8ca0 _FUN_004f8ca0 size=1
extern "C" void FUN_004f8ca0() {}
// FUNCTION: SpinTires.exe 0x004f8cb0 _FUN_004f8cb0 size=1
extern "C" void FUN_004f8cb0() {}
// FUNCTION: SpinTires.exe 0x004f8da0 _FUN_004f8da0 size=1
extern "C" void FUN_004f8da0() {}
// FUNCTION: SpinTires.exe 0x004f9870 _FUN_004f9870 size=1
extern "C" void FUN_004f9870() {}
// FUNCTION: SpinTires.exe 0x004f9880 _FUN_004f9880 size=1
extern "C" void FUN_004f9880() {}
// FUNCTION: SpinTires.exe 0x004f98f0 _FUN_004f98f0 size=1
extern "C" void FUN_004f98f0() {}
// FUNCTION: SpinTires.exe 0x004f9af0 _FUN_004f9af0 size=1
extern "C" void FUN_004f9af0() {}
// FUNCTION: SpinTires.exe 0x004f9bd0 _FUN_004f9bd0 size=1
extern "C" void FUN_004f9bd0() {}
// FUNCTION: SpinTires.exe 0x004f9cf0 _FUN_004f9cf0 size=1
extern "C" void FUN_004f9cf0() {}
// FUNCTION: SpinTires.exe 0x004fa470 _FUN_004fa470 size=1
extern "C" void FUN_004fa470() {}
// FUNCTION: SpinTires.exe 0x004fa6e0 _FUN_004fa6e0 size=1
extern "C" void FUN_004fa6e0() {}
// FUNCTION: SpinTires.exe 0x004fa750 _FUN_004fa750 size=1
extern "C" void FUN_004fa750() {}
// FUNCTION: SpinTires.exe 0x004fb3f0 _FUN_004fb3f0 size=1
extern "C" void FUN_004fb3f0() {}
// FUNCTION: SpinTires.exe 0x004fb4c0 _FUN_004fb4c0 size=1
extern "C" void FUN_004fb4c0() {}
// FUNCTION: SpinTires.exe 0x004fb5a0 _FUN_004fb5a0 size=1
extern "C" void FUN_004fb5a0() {}
// FUNCTION: SpinTires.exe 0x004fb5c0 _FUN_004fb5c0 size=1
extern "C" void FUN_004fb5c0() {}
// FUNCTION: SpinTires.exe 0x004fb700 _FUN_004fb700 size=1
extern "C" void FUN_004fb700() {}
// FUNCTION: SpinTires.exe 0x004fb7f0 _FUN_004fb7f0 size=1
extern "C" void FUN_004fb7f0() {}
// FUNCTION: SpinTires.exe 0x004fc0a0 _FUN_004fc0a0 size=1
extern "C" void FUN_004fc0a0() {}
// FUNCTION: SpinTires.exe 0x004fc0e0 _FUN_004fc0e0 size=1
extern "C" void FUN_004fc0e0() {}
// FUNCTION: SpinTires.exe 0x004fc590 _FUN_004fc590 size=1
extern "C" void FUN_004fc590() {}
// FUNCTION: SpinTires.exe 0x004fc640 _FUN_004fc640 size=1
extern "C" void FUN_004fc640() {}
// FUNCTION: SpinTires.exe 0x004fc6e0 _FUN_004fc6e0 size=1
extern "C" void FUN_004fc6e0() {}
// FUNCTION: SpinTires.exe 0x004fc750 _FUN_004fc750 size=1
extern "C" void FUN_004fc750() {}
// FUNCTION: SpinTires.exe 0x004fc7d0 _FUN_004fc7d0 size=1
extern "C" void FUN_004fc7d0() {}
// FUNCTION: SpinTires.exe 0x004fc870 _FUN_004fc870 size=1
extern "C" void FUN_004fc870() {}
// FUNCTION: SpinTires.exe 0x004fde00 _FUN_004fde00 size=1
extern "C" void FUN_004fde00() {}
// FUNCTION: SpinTires.exe 0x004fe0b0 _FUN_004fe0b0 size=1
extern "C" void FUN_004fe0b0() {}
// FUNCTION: SpinTires.exe 0x004fe250 _FUN_004fe250 size=1
extern "C" void FUN_004fe250() {}
// FUNCTION: SpinTires.exe 0x004fe470 _FUN_004fe470 size=1
extern "C" void FUN_004fe470() {}
// FUNCTION: SpinTires.exe 0x004fe500 _FUN_004fe500 size=1
extern "C" void FUN_004fe500() {}
// FUNCTION: SpinTires.exe 0x004fe720 _FUN_004fe720 size=1
extern "C" void FUN_004fe720() {}
// FUNCTION: SpinTires.exe 0x004fe7c0 _FUN_004fe7c0 size=1
extern "C" void FUN_004fe7c0() {}
// FUNCTION: SpinTires.exe 0x004fedd0 _FUN_004fedd0 size=1
extern "C" void FUN_004fedd0() {}

// ===========================================================================
// Zero-returning predicates (`xor eax, eax; ret`).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x004e4040 _FUN_004e4040 size=3
extern "C" s32 FUN_004e4040() { return 0; }
// FUNCTION: SpinTires.exe 0x004e4050 _FUN_004e4050 size=3
extern "C" s32 FUN_004e4050() { return 0; }
// FUNCTION: SpinTires.exe 0x004ee560 _FUN_004ee560 size=3
extern "C" s32 FUN_004ee560() { return 0; }
// FUNCTION: SpinTires.exe 0x004ee570 _FUN_004ee570 size=3
extern "C" s32 FUN_004ee570() { return 0; }
// FUNCTION: SpinTires.exe 0x004eecc0 _FUN_004eecc0 size=3
extern "C" s32 FUN_004eecc0() { return 0; }
// FUNCTION: SpinTires.exe 0x004eecd0 _FUN_004eecd0 size=3
extern "C" s32 FUN_004eecd0() { return 0; }

// ===========================================================================
// Identity accessors (`mov eax, ecx; ret`): return the self pointer.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x004f7ec0 @FUN_004f7ec0@4 size=3
extern "C" void* __fastcall FUN_004f7ec0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x004f7ed0 @FUN_004f7ed0@4 size=3
extern "C" void* __fastcall FUN_004f7ed0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x004fbb20 @FUN_004fbb20@4 size=3
extern "C" void* __fastcall FUN_004fbb20(void* self) { return self; }

// ===========================================================================
// Constant getters (`mov eax, imm32; ret`).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x004fa8c0 _FUN_004fa8c0 size=6
extern "C" s32 FUN_004fa8c0() { return 0x012f684b; }
// FUNCTION: SpinTires.exe 0x004fae10 _FUN_004fae10 size=6
extern "C" s32 FUN_004fae10() { return 0x012f684b; }

// FUNCTION: SpinTires.exe 0x004e63d0 _FUN_004e63d0 size=6
extern "C" s32 FUN_004e63d0() { return 0x030c30c3; }
// FUNCTION: SpinTires.exe 0x004e70b0 _FUN_004e70b0 size=6
extern "C" s32 FUN_004e70b0() { return 0x030c30c3; }

// FUNCTION: SpinTires.exe 0x004e67c0 _FUN_004e67c0 size=6
extern "C" s32 FUN_004e67c0() { return 0x03c3c3c3; }
// FUNCTION: SpinTires.exe 0x004e70c0 _FUN_004e70c0 size=6
extern "C" s32 FUN_004e70c0() { return 0x03c3c3c3; }

// FUNCTION: SpinTires.exe 0x004fc0d0 _FUN_004fc0d0 size=6
extern "C" s32 FUN_004fc0d0() { return 0x03ffffff; }
// FUNCTION: SpinTires.exe 0x004fc470 _FUN_004fc470 size=6
extern "C" s32 FUN_004fc470() { return 0x03ffffff; }

// FUNCTION: SpinTires.exe 0x004e9810 _FUN_004e9810 size=6
extern "C" s32 FUN_004e9810() { return 0x04924924; }
// FUNCTION: SpinTires.exe 0x004e99e0 _FUN_004e99e0 size=6
extern "C" s32 FUN_004e99e0() { return 0x04924924; }

// FUNCTION: SpinTires.exe 0x004e4a80 _FUN_004e4a80 size=6
extern "C" s32 FUN_004e4a80() { return 0x05555555; }
// FUNCTION: SpinTires.exe 0x004e4a90 _FUN_004e4a90 size=6
extern "C" s32 FUN_004e4a90() { return 0x05555555; }
// FUNCTION: SpinTires.exe 0x004ff550 _FUN_004ff550 size=6
extern "C" s32 FUN_004ff550() { return 0x05555555; }
// FUNCTION: SpinTires.exe 0x004ffde0 _FUN_004ffde0 size=6
extern "C" s32 FUN_004ffde0() { return 0x05555555; }

// FUNCTION: SpinTires.exe 0x004ec830 _FUN_004ec830 size=6
extern "C" s32 FUN_004ec830() { return 0x071c71c7; }
// FUNCTION: SpinTires.exe 0x004ed100 _FUN_004ed100 size=6
extern "C" s32 FUN_004ed100() { return 0x071c71c7; }
// FUNCTION: SpinTires.exe 0x004f1e10 _FUN_004f1e10 size=6
extern "C" s32 FUN_004f1e10() { return 0x071c71c7; }
// FUNCTION: SpinTires.exe 0x004f27d0 _FUN_004f27d0 size=6
extern "C" s32 FUN_004f27d0() { return 0x071c71c7; }

// FUNCTION: SpinTires.exe 0x004ff110 _FUN_004ff110 size=6
extern "C" s32 FUN_004ff110() { return 0x0ccccccc; }
// FUNCTION: SpinTires.exe 0x004ffda0 _FUN_004ffda0 size=6
extern "C" s32 FUN_004ffda0() { return 0x0ccccccc; }

// FUNCTION: SpinTires.exe 0x004ecba0 _FUN_004ecba0 size=6
extern "C" s32 FUN_004ecba0() { return 0x0fffffff; }
// FUNCTION: SpinTires.exe 0x004ed110 _FUN_004ed110 size=6
extern "C" s32 FUN_004ed110() { return 0x0fffffff; }
// FUNCTION: SpinTires.exe 0x004fed10 _FUN_004fed10 size=6
extern "C" s32 FUN_004fed10() { return 0x0fffffff; }
// FUNCTION: SpinTires.exe 0x004ffd60 _FUN_004ffd60 size=6
extern "C" s32 FUN_004ffd60() { return 0x0fffffff; }

// FUNCTION: SpinTires.exe 0x004f21c0 _FUN_004f21c0 size=6
extern "C" s32 FUN_004f21c0() { return 0x15555555; }
// FUNCTION: SpinTires.exe 0x004f27e0 _FUN_004f27e0 size=6
extern "C" s32 FUN_004f27e0() { return 0x15555555; }

// FUNCTION: SpinTires.exe 0x004ed360 _FUN_004ed360 size=6
extern "C" s32 FUN_004ed360() { return 0x1fffffff; }
// FUNCTION: SpinTires.exe 0x004ed440 _FUN_004ed440 size=6
extern "C" s32 FUN_004ed440() { return 0x1fffffff; }

// FUNCTION: SpinTires.exe 0x004f7180 _FUN_004f7180 size=6
extern "C" s32 FUN_004f7180() { return 0x3fffffff; }
// FUNCTION: SpinTires.exe 0x004f7260 _FUN_004f7260 size=6
extern "C" s32 FUN_004f7260() { return 0x3fffffff; }
// FUNCTION: SpinTires.exe 0x004f8380 _FUN_004f8380 size=6
extern "C" s32 FUN_004f8380() { return 0x3fffffff; }
// FUNCTION: SpinTires.exe 0x004f8480 _FUN_004f8480 size=6
extern "C" s32 FUN_004f8480() { return 0x3fffffff; }
// FUNCTION: SpinTires.exe 0x004f87b0 _FUN_004f87b0 size=6
extern "C" s32 FUN_004f87b0() { return 0x3fffffff; }
// FUNCTION: SpinTires.exe 0x004f87c0 _FUN_004f87c0 size=6
extern "C" s32 FUN_004f87c0() { return 0x3fffffff; }
// FUNCTION: SpinTires.exe 0x004fea70 _FUN_004fea70 size=6
extern "C" s32 FUN_004fea70() { return 0x3fffffff; }
// FUNCTION: SpinTires.exe 0x004ffce0 _FUN_004ffce0 size=6
extern "C" s32 FUN_004ffce0() { return 0x3fffffff; }


// ===========================================================================
// Single-field accessors over larger objects.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x004e4dc0 @FUN_004e4dc0@4 size=4
extern "C" s32 __fastcall FUN_004e4dc0(Int24* self) {
    return self->m_value;
}

// FUNCTION: SpinTires.exe 0x004e4eb0 @FUN_004e4eb0@4 size=7
extern "C" s32* __fastcall FUN_004e4eb0(IntC0* self) {
    return &self->m_value;
}

// Vtable installed at 0x00c52778 by 0x004e4ec0.
extern "C" VtableEntry g_EH_Vtable_00c52778[];

// FUNCTION: SpinTires.exe 0x004e4ec0 @FUN_004e4ec0@4 size=7
// RELOC: 0x2 DIR32 _g_EH_Vtable_00c52778
extern "C" void __fastcall FUN_004e4ec0(VtableHead* self) {
    self->m_vtable = g_EH_Vtable_00c52778;
}

// ===========================================================================
// Further ICF-folded no-ops and trivial returns (vtable-referenced entries).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x004e4d90 _FUN_004e4d90 size=1
extern "C" void FUN_004e4d90() {}
// FUNCTION: SpinTires.exe 0x004e4da0 _FUN_004e4da0 size=1
extern "C" void FUN_004e4da0() {}
// FUNCTION: SpinTires.exe 0x004e4e30 _FUN_004e4e30 size=1
extern "C" void FUN_004e4e30() {}

// FUNCTION: SpinTires.exe 0x004e4ea0 _FUN_004e4ea0 size=3
extern "C" s32 FUN_004e4ea0() { return 0; }
// FUNCTION: SpinTires.exe 0x004e91d0 _FUN_004e91d0 size=3
extern "C" s32 FUN_004e91d0() { return 0; }
// FUNCTION: SpinTires.exe 0x004e91e0 _FUN_004e91e0 size=3
extern "C" s32 FUN_004e91e0() { return 0; }
// FUNCTION: SpinTires.exe 0x004fce90 _FUN_004fce90 size=3
extern "C" s32 FUN_004fce90() { return 0; }
// FUNCTION: SpinTires.exe 0x004fcea0 _FUN_004fcea0 size=3
extern "C" s32 FUN_004fcea0() { return 0; }

// ===========================================================================
// Argument-dropping empty body: `ret 12` (three dword stack args, callee-clean).
// ===========================================================================

// FUNCTION: SpinTires.exe 0x004e8ba0 _FUN_004e8ba0@12 size=3
extern "C" void __stdcall FUN_004e8ba0(s32 a, s32 b, s32 c) {}

// ===========================================================================
// Address-of-global getters (`mov eax, offset g; ret`).
// ===========================================================================

extern "C" u8 g_exe_00c52868;
// FUNCTION: SpinTires.exe 0x004e9130 _FUN_004e9130 size=6
// RELOC: 0x1 DIR32 _g_exe_00c52868
extern "C" u8* FUN_004e9130() { return &g_exe_00c52868; }

extern "C" u8 g_exe_00c52880;
// FUNCTION: SpinTires.exe 0x004e9140 _FUN_004e9140 size=6
// RELOC: 0x1 DIR32 _g_exe_00c52880
extern "C" u8* FUN_004e9140() { return &g_exe_00c52880; }

extern "C" u8 g_exe_00c52950;
// FUNCTION: SpinTires.exe 0x004eb4a0 _FUN_004eb4a0 size=6
// RELOC: 0x1 DIR32 _g_exe_00c52950
extern "C" u8* FUN_004eb4a0() { return &g_exe_00c52950; }

extern "C" u8 g_exe_00c529fc;
// FUNCTION: SpinTires.exe 0x004f0a00 _FUN_004f0a00 size=6
// RELOC: 0x1 DIR32 _g_exe_00c529fc
extern "C" u8* FUN_004f0a00() { return &g_exe_00c529fc; }

extern "C" u8 g_exe_00c52b28;
// FUNCTION: SpinTires.exe 0x004f6f30 _FUN_004f6f30 size=6
// RELOC: 0x1 DIR32 _g_exe_00c52b28
extern "C" u8* FUN_004f6f30() { return &g_exe_00c52b28; }

extern "C" u8 g_exe_00c52b78;
// FUNCTION: SpinTires.exe 0x004f7f40 _FUN_004f7f40 size=6
// RELOC: 0x1 DIR32 _g_exe_00c52b78
extern "C" u8* FUN_004f7f40() { return &g_exe_00c52b78; }

extern "C" u8 g_exe_00c52c00;
// FUNCTION: SpinTires.exe 0x004fcda0 _FUN_004fcda0 size=6
// RELOC: 0x1 DIR32 _g_exe_00c52c00
extern "C" u8* FUN_004fcda0() { return &g_exe_00c52c00; }

extern "C" u8 g_exe_00c52c10;
// FUNCTION: SpinTires.exe 0x004fce10 _FUN_004fce10 size=6
// RELOC: 0x1 DIR32 _g_exe_00c52c10
extern "C" u8* FUN_004fce10() { return &g_exe_00c52c10; }

extern "C" u8 g_exe_00c52c28;
// FUNCTION: SpinTires.exe 0x004fce20 _FUN_004fce20 size=6
// RELOC: 0x1 DIR32 _g_exe_00c52c28
extern "C" u8* FUN_004fce20() { return &g_exe_00c52c28; }

// ===========================================================================
// Tail-call thunks (`jmp target`).
// ===========================================================================

extern "C" void FUN_004e32f0();
// FUNCTION: SpinTires.exe 0x004e23b0 _FUN_004e23b0 size=5
// RELOC: 0x1 REL32 _FUN_004e32f0
extern "C" void FUN_004e23b0() { FUN_004e32f0(); }

extern "C" void FUN_0076a250();
// FUNCTION: SpinTires.exe 0x004e5170 _FUN_004e5170 size=5
// RELOC: 0x1 REL32 _FUN_0076a250
extern "C" void FUN_004e5170() { FUN_0076a250(); }

extern "C" void FUN_004f69a0();
// FUNCTION: SpinTires.exe 0x004f6610 _FUN_004f6610 size=5
// RELOC: 0x1 REL32 _FUN_004f69a0
extern "C" void FUN_004f6610() { FUN_004f69a0(); }

extern "C" void FUN_004f9100();
// FUNCTION: SpinTires.exe 0x004f8ed0 _FUN_004f8ed0 size=5
// RELOC: 0x1 REL32 _FUN_004f9100
extern "C" void FUN_004f8ed0() { FUN_004f9100(); }

// ===========================================================================
// Member accessors over the layout views in exe_h.h.
// ===========================================================================

// FUNCTION: SpinTires.exe 0x004e5240 ?Decr@Holder@exe_h@@QAEXH@Z size=21
void Holder::Decr(int unused) {
    if (m_p->m_count != 0) {
        --m_p->m_count;
    }
}

// FUNCTION: SpinTires.exe 0x004e5260 ?Incr@Holder@exe_h@@QAEXH@Z size=12
void Holder::Incr(int unused) {
    ++m_p->m_count;
}

// FUNCTION: SpinTires.exe 0x004eb5c0 ?Get@Flag34@exe_h@@QAEDXZ size=10
char Flag34::Get() {
    char r = 0;
    if (m_flag) {
        r = 0x10;
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x004e8be0 ?Get@Int28@exe_h@@QAEHXZ size=12
s32 Int28::Get() {
    return (m_value != 0) + 2;
}

// ===========================================================================
// Pool-allocation dispatchers (18 x 20B, __fastcall): tail-call the pool
// allocator for a positive element count, otherwise allocate through the
// operator new thunk. Same verified template as exe_k.cpp.
// ===========================================================================

extern "C" void* __cdecl FUN_00593fa0(u32 size);
extern "C" void* __fastcall FUN_004e4b00(u32 n);
extern "C" void* __fastcall FUN_004e7780(u32 n);
extern "C" void* __fastcall FUN_004e7880(u32 n);
extern "C" void* __fastcall FUN_004e9c70(u32 n);
extern "C" void* __fastcall FUN_004ed740(u32 n);
extern "C" void* __fastcall FUN_004ed830(u32 n);
extern "C" void* __fastcall FUN_004ed8c0(u32 n);
extern "C" void* __fastcall FUN_004f2d50(u32 n);
extern "C" void* __fastcall FUN_004f2e50(u32 n);
extern "C" void* __fastcall FUN_004f7380(u32 n);
extern "C" void* __fastcall FUN_004f8cc0(u32 n);
extern "C" void* __fastcall FUN_004f8db0(u32 n);
extern "C" void* __fastcall FUN_004fb4d0(u32 n);
extern "C" void* __fastcall FUN_004fc650(u32 n);
extern "C" void* __fastcall FUN_00500350(u32 n);
extern "C" void* __fastcall FUN_00500480(u32 n);
extern "C" void* __fastcall FUN_005005a0(u32 n);
extern "C" void* __fastcall FUN_005006c0(u32 n);

#define EXE_H_POOL_DISPATCH(name, alloc)                                       \
    extern "C" void* __fastcall FUN_##name(u32 n) {                            \
        if (n <= 0) {                                                          \
            return FUN_00593fa0(0);                                            \
        }                                                                      \
        return FUN_##alloc(n);                                                 \
    }

// FUNCTION: SpinTires.exe 0x004e4b50 @FUN_004e4b50@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_004e4b00@4
EXE_H_POOL_DISPATCH(004e4b50, 004e4b00)

// FUNCTION: SpinTires.exe 0x004e6780 @FUN_004e6780@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_004e7780@4
EXE_H_POOL_DISPATCH(004e6780, 004e7780)

// FUNCTION: SpinTires.exe 0x004e6b00 @FUN_004e6b00@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_004e7880@4
EXE_H_POOL_DISPATCH(004e6b00, 004e7880)

// FUNCTION: SpinTires.exe 0x004e98e0 @FUN_004e98e0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_004e9c70@4
EXE_H_POOL_DISPATCH(004e98e0, 004e9c70)

// FUNCTION: SpinTires.exe 0x004ecb60 @FUN_004ecb60@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_004ed740@4
EXE_H_POOL_DISPATCH(004ecb60, 004ed740)

// FUNCTION: SpinTires.exe 0x004ece80 @FUN_004ece80@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_004ed830@4
EXE_H_POOL_DISPATCH(004ece80, 004ed830)

// FUNCTION: SpinTires.exe 0x004ed3d0 @FUN_004ed3d0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_004ed8c0@4
EXE_H_POOL_DISPATCH(004ed3d0, 004ed8c0)

// FUNCTION: SpinTires.exe 0x004f2160 @FUN_004f2160@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_004f2d50@4
EXE_H_POOL_DISPATCH(004f2160, 004f2d50)

// FUNCTION: SpinTires.exe 0x004f2510 @FUN_004f2510@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_004f2e50@4
EXE_H_POOL_DISPATCH(004f2510, 004f2e50)

// FUNCTION: SpinTires.exe 0x004f7240 @FUN_004f7240@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_004f7380@4
EXE_H_POOL_DISPATCH(004f7240, 004f7380)

// FUNCTION: SpinTires.exe 0x004f8440 @FUN_004f8440@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_004f8cc0@4
EXE_H_POOL_DISPATCH(004f8440, 004f8cc0)

// FUNCTION: SpinTires.exe 0x004f8720 @FUN_004f8720@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_004f8db0@4
EXE_H_POOL_DISPATCH(004f8720, 004f8db0)

// FUNCTION: SpinTires.exe 0x004facb0 @FUN_004facb0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_004fb4d0@4
EXE_H_POOL_DISPATCH(004facb0, 004fb4d0)

// FUNCTION: SpinTires.exe 0x004fc3b0 @FUN_004fc3b0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_004fc650@4
EXE_H_POOL_DISPATCH(004fc3b0, 004fc650)

// FUNCTION: SpinTires.exe 0x004fecd0 @FUN_004fecd0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00500350@4
EXE_H_POOL_DISPATCH(004fecd0, 00500350)

// FUNCTION: SpinTires.exe 0x004ff0d0 @FUN_004ff0d0@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_00500480@4
EXE_H_POOL_DISPATCH(004ff0d0, 00500480)

// FUNCTION: SpinTires.exe 0x004ff510 @FUN_004ff510@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_005005a0@4
EXE_H_POOL_DISPATCH(004ff510, 005005a0)

// FUNCTION: SpinTires.exe 0x004ff920 @FUN_004ff920@4 size=20
// RELOC: 0x07 REL32 _FUN_00593fa0
// RELOC: 0x10 REL32 @FUN_005006c0@4
EXE_H_POOL_DISPATCH(004ff920, 005006c0)

// ===========================================================================
// Standard-ABI forwarders and float helpers (second coverage pass).
// ===========================================================================

extern "C" void __cdecl FUN_004e0450(void* p);
extern "C" void __cdecl FUN_004e5a30(void* p);
extern "C" void __cdecl FUN_004ea8c0(void* p);

// FUNCTION: SpinTires.exe 0x004e0360 @FUN_004e0360@4 size=8
// RELOC: 0x02 REL32 _FUN_004e0450
extern "C" void __fastcall FUN_004e0360(void* p) { FUN_004e0450(p); }

// FUNCTION: SpinTires.exe 0x004e5450 @FUN_004e5450@4 size=8
// RELOC: 0x02 REL32 _FUN_004e5a30
extern "C" void __fastcall FUN_004e5450(void* p) { FUN_004e5a30(p); }

// FUNCTION: SpinTires.exe 0x004ea670 @FUN_004ea670@4 size=8
// RELOC: 0x02 REL32 _FUN_004ea8c0
extern "C" void __fastcall FUN_004ea670(void* p) { FUN_004ea8c0(p); }

// Virtual-call forwarder with an EDX-passed argument.
struct EH_Dispatcher;
struct EH_VTbl5 {
    u8 m_pad00[0x14];   // +0x00..+0x13
    void* (__thiscall* m_fn5)(EH_Dispatcher*, void*); // +0x14
};
DECOMP_OFFSET_ASSERT(EH_VTbl5, m_fn5, 0x14);

struct EH_Dispatcher {
    u8 m_pad00[0xE0];   // +0x00..+0xDF
    EH_VTbl5* m_vtable; // +0xE0
};
DECOMP_OFFSET_ASSERT(EH_Dispatcher, m_vtable, 0xE0);

// FUNCTION: SpinTires.exe 0x004e4dd0 @FUN_004e4dd0@8 size=19
extern "C" void* __fastcall FUN_004e4dd0(EH_Dispatcher* self, void* arg) {
    EH_VTbl5* vt = *reinterpret_cast<EH_VTbl5**>(reinterpret_cast<char*>(self) + 0xE0);
    EH_Dispatcher* sub = reinterpret_cast<EH_Dispatcher*>(reinterpret_cast<char*>(self) + 0xE0);
    return vt->m_fn5(sub, arg);
}

// Square-root into an out pointer (x87 helper at 0x00404520).
extern "C" float __cdecl FUN_00404520(float x);
struct EH_Float0 {
    float m_x;          // +0x00
    void SqrtInto(float* out);
};

// FUNCTION: SpinTires.exe 0x004ef2f0 ?SqrtInto@EH_Float0@exe_h@@QAEXPAM@Z size=23
// RELOC: 0x07 REL32 _FUN_00404520
void EH_Float0::SqrtInto(float* out) {
    *out = FUN_00404520(m_x);
}

// Guarded global pointer selector (globals pinned by RELOC lines).
extern "C" u32 g_EH_AltPtr;   // 0x00c527dc
extern "C" u32 g_EH_Ptr;      // 0x00cceeac
extern "C" u32 g_EH_Limit;    // 0x00cceec0

struct EH_Sel {
    u8 m_pad00[0x50];   // +0x00..+0x4F
    char m_flag;        // +0x50
};
DECOMP_OFFSET_ASSERT(EH_Sel, m_flag, 0x50);

// FUNCTION: SpinTires.exe 0x004e8bc0 @FUN_004e8bc0@4 size=32
// RELOC: 0x07 DIR32 _g_EH_AltPtr
// RELOC: 0x0e DIR32 _g_EH_Limit
// RELOC: 0x14 DIR32 _g_EH_Ptr
// RELOC: 0x1b DIR32 _g_EH_Ptr
extern "C" void* __fastcall FUN_004e8bc0(EH_Sel* self) {
    if (self->m_flag) {
        return &g_EH_AltPtr;
    }
    u32 p = g_EH_Ptr;
    if (g_EH_Limit >= 0x10) {
        return reinterpret_cast<void*>(p);
    }
    return &g_EH_Ptr;
}

// Vtable installer with ECX (this) input.
extern "C" VtableEntry g_EH_Vtable_00c529cc[];

// FUNCTION: SpinTires.exe 0x004eb340 @FUN_004eb340@4 size=7
// RELOC: 0x02 DIR32 _g_EH_Vtable_00c529cc
extern "C" void __fastcall FUN_004eb340(VtableHead* self) {
    self->m_vtable = g_EH_Vtable_00c529cc;
}

} // namespace exe_h

// ---------------------------------------------------------------------------
// Blocked / not fully matched (documented evidence; NOT annotated unless a
// near-match is kept above).
//
// A) LTCG-rewritten block helpers: arguments arrive in ECX/EDX (read before
//    any write) plus one destination pointer at [esp+4], but the epilogue is
//    a caller-clean plain `ret` (0xC3). cl.exe 15.00 always emits `ret 4`
//    (callee-clean) for the equivalent __fastcall/__thiscall shape, and a
//    variadic __fastcall degrades to __cdecl (all args on the stack), so no
//    standard single-TU ABI can express these (same class as exe_f
//    0x004a0050, PROJECT.md §5.8/§7.2):
//      fill-style  ecx=count, edx=src, [esp+4]=dst, 12/16/8/12/6-byte elems:
//        0x004e0c90 0x004edd00 0x004eded0 0x004f3030 0x004f5e50
//      copy-style  ecx=src, edx=last, [esp+4]=dst, 6/8/12/16/20-byte elems:
//        0x004e1650 0x004ede20 0x004eb160 0x004eb190 0x004eee90
//        0x004f2de0 0x004f3080 0x004f31d0 0x004f32e0 0x004f3370
//        0x004f3670 0x004f36e0 0x004f5b50 0x004f5f40 0x004f6be0
//      backward    ecx=last, edx=first, eax=dst_end (EAX live-in):
//        0x004e3c70 0x004e4520 0x004eea30 0x004ef2b0 0x004f3590
//        0x004f3640 0x004f6a50
// B) EAX is an input register (destination pointer), no standard ABI:
//      0x004e8090 (eax=out, linear search), 0x004e88d0 (eax=dst float copy),
//      0x004f9d90 (eax=dst float negate).
// C) 0x004fc900 (57B) dot-then-scale: ecx/edx vectors + [esp+4]=out, but
//    caller-clean `ret` again (LTCG convention).
// D) Kept as near-matches above (standard ABI, register-allocation residue):
//      0x004fbb70 / 0x004fbc80 at 60%: target loads the second field into ECX
//        and does `sub eax, ecx`; every tested source shape makes cl use a
//        memory operand `sub eax, [ecx+0x400]` (13B vs 15B).
//      0x004fb8a0 at 92.3%: only one `mov` issue slot differs in the
//        float-to-int bit-copy schedule.
// E) 66 x 7B `push ecx; mov al,[esp+3]; pop ecx; ret` (e.g. 0x004e0c50):
//    Ghidra: `__fastcall char f(int) { return (char)(x >> 24); }`. The target
//    uses `push ecx` itself as the parameter home store and reads the high
//    byte back. Every source shape tested (union punning, address-taken
//    parameter, bitfield, by-value struct, char/short/float parameter, ...)
//    makes cl.exe 15.00 emit `mov eax, ecx; sar/shr 24` or a separate
//    `mov [esp], ecx` home store (9-11B), never the merged `push ecx` store
//    (7B): LTCG backend scheduling, not source-expressible.
// F) 0x004e9aa0 / 0x004e9ad0 (47B, `ret 0x1c`): 7-arg __stdcall forwarders
//    whose target keeps `call <callee>; ret 0x1c`. cl.exe 15.00 tail-calls
//    every equal-cleanup forwarder (`jmp`, 5B) and every non-tail form adds
//    `xor eax, eax` (50B); no tested source shape yields the bare
//    `call` + `ret 0x1c` pair.
// G) 17 x 76..88B overflow-checked vector allocators (e.g. 0x004e0170,
//    0x004e4b00, 0x004f7380): `or eax,-1; xor edx,edx; div ecx; sub esp,0x10;
//    cmp eax,K; jae; ... call [__imp_??0exception@std@@QAE@ABQBD@Z]; push
//    0x00c6eb98; ... mov [esp+0xc],0x00c4f728; call _CxxThrowException;
//    ... call FUN_00593fa0`. The throw path uses the old CRT
//    std::exception(char const* const*) ctor plus a fixed _ThrowInfo and
//    std::length_error vtable; MSVC 9's <stdexcept> emits a basic_string ctor
//    and logic_error ctor (0x44 frame) instead. EH convention wall, not a
//    clean C++ throw; each instance tail-calls FUN_00593fa0 with a different
//    element stride (4/8/12/16/20/24/28/40/44/48/52/56/60/88).
// H) 0x004f6e60 / 0x004f6e80 (22B/24B): `_CIfmod` wrappers whose arguments
//    are loaded onto the x87 register stack (`flds [esp+4]; flds [esp+8];
//    call [__imp__CIfmod]`) instead of passed on the stack. MSVC 9 always
//    emits `sub esp,8; flds/fstps` for float arguments under every standard
//    calling convention (verified for __cdecl/__fastcall/__stdcall with
//    /fp:precise, no_sse2): CRT-internal x87 FP convention wall.
// I) Remaining standard-register-input functions with LTCG conventions:
//    0x004e9820 (21B, EAX live-in passed into @FUN_004ea390@4),
//    0x004ef310 (40B, `lea edx,[esp+0x10]` reuses the incoming stack-arg
//      slot as the float out-parameter of @FUN_00461460@8),
//    0x004f6df0 (101B, `fnstsw %ax; testb $0x5/%0x41; jp` NaN/unordered
//      x87 selects - unwallable FP idiom per PROJECT.md §5.8).
// J) Wave 28 exact-twin harvest (size-bucket candidates, all rejected):
//    * LTCG custom-reg EAX `this`/ptr live-in (first instruction reads EAX):
//      0x004ecb50 (7B `push eax; call operator_delete`), 0x004f3e90 (17B
//      `mov esi,eax; call 0x004f3eb0; push esi; call operator_delete`),
//      0x004ed2e0 / 0x004f0030 (7B `mov [eax],0; ret`),
//      0x004ea310 (23B `cmp edx,eax` copy loop),
//      0x004ea650 (23B `cmp eax,ecx` 8-byte swap).
//    * LTCG custom-reg EDI/ESI live-in: 0x004f0010 / 0x004fe530 (23B
//      `mov eax,[edi]; ... cmp [esi]` + `_invalid_parameter_noinfo`),
//      0x004fe4d0 (23B fragment of 30B function: `mov [eax],esi;
//      mov [esi],eax; mov eax,esi; ret 4`).
//    * LTCG custom-reg wrappers feeding EAX/ECX/EDX/ESI into custom-reg
//      callees: 0x004f3210 (34B -> 0x004f34c0), 0x004f3240 (35B -> loop),
//      0x004e7970 (31B -> 0x004e7f50).
//    * functions.tsv mid-function split fragments: 0x004e6ac0 (17B),
//      0x004f3110 (20B of a 12B-indexed wrapper), 0x004fe4d0 (23B of 30B).
// ---------------------------------------------------------------------------

// ===========================================================================
// Wave 31 exact-twin harvest (26 functions, 711 B): residual byte-identical
// copies of already-matched templates from earlier exe units.  Every data
// reference is pinned with an explicit RELOC derived from the target bytes.
// Skips: 0x004e23c0 (IAT jmp thunk run) and 0x004f6e60 (documented W28 note H).
// ===========================================================================

extern "C" unsigned long _g_TlsIdx_00CBA834;     // 0x00CBA834 (TLS index)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dst, unsigned dstSize,
                                                       const void* src, unsigned srcSize);

// Family: register/stack word-copy helper (2 sites, 49 B).

// FUNCTION: SpinTires.exe 0x004e0120 @FUN_004e0120@24 size=49
extern "C" void* __fastcall FUN_004e0120(void*, void* dst, int, void* src, int, int end) {
    int n = (end - (int)src) >> 2;
    unsigned size = n * 4;
    void* r = (char*)dst + size;
    if ((unsigned)n > 0) {
        memmove_s(dst, size, src, size);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x004e2790 @FUN_004e2790@24 size=49
extern "C" void* __fastcall FUN_004e2790(void*, void* dst, int, void* src, int, int end) {
    int n = (end - (int)src) >> 2;
    unsigned size = n * 4;
    void* r = (char*)dst + size;
    if ((unsigned)n > 0) {
        memmove_s(dst, size, src, size);
    }
    return r;
}


// Family: TLS dispatch wrappers (2 sites, 34/35 B).

namespace w31h {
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
DECOMP_OFFSET_ASSERT(TlsVtable28, m_notify, 0x08);
struct TlsContext28 { u8 m_pad00[0x2c]; TlsObj28* m_obj; };
DECOMP_OFFSET_ASSERT(TlsContext28, m_obj, 0x2c);

struct TlsVtbl4 { void* m_pad0; u8* (__stdcall *slot1)(u32 p); };
DECOMP_OFFSET_ASSERT(TlsVtbl4, slot1, 4);
struct TlsHolder4 { TlsVtbl4* m_vt; };
struct TlsBlock4 { u8 m_pad00[0x2c]; TlsHolder4* m_holder; };
DECOMP_OFFSET_ASSERT(TlsBlock4, m_holder, 0x2c);

inline void SetTls28(u32 p) {
    TlsBlock4* b = (TlsBlock4*)TlsGetValue(_g_TlsIdx_00CBA834);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}
inline void NotifyTls28(void* p) {
    TlsContext28* ctx = (TlsContext28*)TlsGetValue(_g_TlsIdx_00CBA834);
    TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
} // namespace w31h

// FUNCTION: SpinTires.exe 0x004e4e40 _FUN_004e4e40 size=34
// RELOC: 0x1 DIR32 __g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004e4e40(u32 p) { w31h::SetTls28(p); }

// FUNCTION: SpinTires.exe 0x004e4e70 _FUN_004e4e70 size=35
// RELOC: 0x1 DIR32 __g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_004e4e70(void* p) { w31h::NotifyTls28(p); }


// Family: standard-ctor with conditional delete (10 sites, 31 B).

// FUNCTION: SpinTires.exe 0x004e5060 ?Init@W31H_CtorStd_004e5060@w31h@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 ?Call@W31H_InitTgt_004e5060@w31h@@QAEXPAX@Z
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
namespace w31h {
struct W31H_InitTgt_004e5060 { void Call(void* self); };
struct W31H_CtorStd_004e5060 { void* Init(u32 flags); };
void* W31H_CtorStd_004e5060::Init(u32 flags) {
    ((W31H_InitTgt_004e5060*)this)->Call(this);
    if (flags & 1) ::operator delete(this);
    return this;
} }

// FUNCTION: SpinTires.exe 0x004e90d0 ?Init@W31H_CtorStd_004e90d0@w31h@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 ?Call@W31H_InitTgt_004e90d0@w31h@@QAEXPAX@Z
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
namespace w31h {
struct W31H_InitTgt_004e90d0 { void Call(void* self); };
struct W31H_CtorStd_004e90d0 { void* Init(u32 flags); };
void* W31H_CtorStd_004e90d0::Init(u32 flags) {
    ((W31H_InitTgt_004e90d0*)this)->Call(this);
    if (flags & 1) ::operator delete(this);
    return this;
} }

// FUNCTION: SpinTires.exe 0x004f0a20 ?Init@W31H_CtorStd_004f0a20@w31h@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 ?Call@W31H_InitTgt_004f0a20@w31h@@QAEXPAX@Z
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
namespace w31h {
struct W31H_InitTgt_004f0a20 { void Call(void* self); };
struct W31H_CtorStd_004f0a20 { void* Init(u32 flags); };
void* W31H_CtorStd_004f0a20::Init(u32 flags) {
    ((W31H_InitTgt_004f0a20*)this)->Call(this);
    if (flags & 1) ::operator delete(this);
    return this;
} }

// FUNCTION: SpinTires.exe 0x004f6f50 ?Init@W31H_CtorStd_004f6f50@w31h@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 ?Call@W31H_InitTgt_004f6f50@w31h@@QAEXPAX@Z
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
namespace w31h {
struct W31H_InitTgt_004f6f50 { void Call(void* self); };
struct W31H_CtorStd_004f6f50 { void* Init(u32 flags); };
void* W31H_CtorStd_004f6f50::Init(u32 flags) {
    ((W31H_InitTgt_004f6f50*)this)->Call(this);
    if (flags & 1) ::operator delete(this);
    return this;
} }

// FUNCTION: SpinTires.exe 0x004f7f50 ?Init@W31H_CtorStd_004f7f50@w31h@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 ?Call@W31H_InitTgt_004f7f50@w31h@@QAEXPAX@Z
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
namespace w31h {
struct W31H_InitTgt_004f7f50 { void Call(void* self); };
struct W31H_CtorStd_004f7f50 { void* Init(u32 flags); };
void* W31H_CtorStd_004f7f50::Init(u32 flags) {
    ((W31H_InitTgt_004f7f50*)this)->Call(this);
    if (flags & 1) ::operator delete(this);
    return this;
} }

// FUNCTION: SpinTires.exe 0x004f9e40 ?Init@W31H_CtorStd_004f9e40@w31h@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 ?Call@W31H_InitTgt_004f9e40@w31h@@QAEXPAX@Z
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
namespace w31h {
struct W31H_InitTgt_004f9e40 { void Call(void* self); };
struct W31H_CtorStd_004f9e40 { void* Init(u32 flags); };
void* W31H_CtorStd_004f9e40::Init(u32 flags) {
    ((W31H_InitTgt_004f9e40*)this)->Call(this);
    if (flags & 1) ::operator delete(this);
    return this;
} }

// FUNCTION: SpinTires.exe 0x004fbae0 ?Init@W31H_CtorStd_004fbae0@w31h@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 ?Call@W31H_InitTgt_004fbae0@w31h@@QAEXPAX@Z
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
namespace w31h {
struct W31H_InitTgt_004fbae0 { void Call(void* self); };
struct W31H_CtorStd_004fbae0 { void* Init(u32 flags); };
void* W31H_CtorStd_004fbae0::Init(u32 flags) {
    ((W31H_InitTgt_004fbae0*)this)->Call(this);
    if (flags & 1) ::operator delete(this);
    return this;
} }

// FUNCTION: SpinTires.exe 0x004fcdb0 ?Init@W31H_CtorStd_004fcdb0@w31h@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 ?Call@W31H_InitTgt_004fcdb0@w31h@@QAEXPAX@Z
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
namespace w31h {
struct W31H_InitTgt_004fcdb0 { void Call(void* self); };
struct W31H_CtorStd_004fcdb0 { void* Init(u32 flags); };
void* W31H_CtorStd_004fcdb0::Init(u32 flags) {
    ((W31H_InitTgt_004fcdb0*)this)->Call(this);
    if (flags & 1) ::operator delete(this);
    return this;
} }

// FUNCTION: SpinTires.exe 0x004fcf20 ?Init@W31H_CtorStd_004fcf20@w31h@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 ?Call@W31H_InitTgt_004fcf20@w31h@@QAEXPAX@Z
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
namespace w31h {
struct W31H_InitTgt_004fcf20 { void Call(void* self); };
struct W31H_CtorStd_004fcf20 { void* Init(u32 flags); };
void* W31H_CtorStd_004fcf20::Init(u32 flags) {
    ((W31H_InitTgt_004fcf20*)this)->Call(this);
    if (flags & 1) ::operator delete(this);
    return this;
} }

// FUNCTION: SpinTires.exe 0x004fddc0 ?Init@W31H_CtorStd_004fddc0@w31h@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 ?Call@W31H_InitTgt_004fddc0@w31h@@QAEXPAX@Z
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
namespace w31h {
struct W31H_InitTgt_004fddc0 { void Call(void* self); };
struct W31H_CtorStd_004fddc0 { void* Init(u32 flags); };
void* W31H_CtorStd_004fddc0::Init(u32 flags) {
    ((W31H_InitTgt_004fddc0*)this)->Call(this);
    if (flags & 1) ::operator delete(this);
    return this;
} }


// Family: flag-ctor with TLS release (1 site, 49 B) and fast-init (1 site, 30 B).

// FUNCTION: SpinTires.exe 0x004e5130 ?Construct@W31H_FlagCtor_4e5130@w31h@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_0076a250@4
// RELOC: 0x10 DIR32 __g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_0076a250(void* self);
namespace w31h { struct W31H_FlagCtor_4e5130 { void* Construct(bool freeBlock); };
void* W31H_FlagCtor_4e5130::Construct(bool freeBlock) {
    FUN_0076a250(this);
    if (freeBlock & 1) w31h::NotifyTls28(this);
    return this;
} }

// FUNCTION: SpinTires.exe 0x004eb620 ?Init@W31H_CtorFast_4eb620@w31h@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_004eb520@4
// RELOC: 0x11 REL32 ??3@YAXPAX@Z
extern "C" void __fastcall FUN_004eb520(void* self);
namespace w31h { struct W31H_CtorFast_4eb620 { void* Init(u32 flags); };
void* W31H_CtorFast_4eb620::Init(u32 flags) {
    FUN_004eb520(this);
    if (flags & 1) ::operator delete(this);
    return this;
} }


// Family: global-slot call wrapper (2 sites, 22 B).

extern "C" __declspec(noinline) u32 __cdecl FUN_0043f520(void) { return 0x00ccf058u; }
extern "C" __declspec(noinline) u32 __cdecl FUN_0044be20(void) { return 0x00ccf0a4u; }

// FUNCTION: SpinTires.exe 0x004eb740 _FUN_004eb740 size=22
// RELOC: 0x1 REL32 _FUN_0043f520
extern "C" void __cdecl FUN_004eb740(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_0043f520();
    if (slot != 0) { slot->m_vtbl->Call(slot, 1); }
}

// FUNCTION: SpinTires.exe 0x004eb760 _FUN_004eb760 size=22
// RELOC: 0x1 REL32 _FUN_0044be20
extern "C" void __cdecl FUN_004eb760(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_0044be20();
    if (slot != 0) { slot->m_vtbl->Call(slot, 1); }
}


// Family: fastcall call-and-return-self forwarders (7 sites, 12 B).

// FUNCTION: SpinTires.exe 0x004ed120 @FUN_004ed120@4 size=12
// RELOC: 0x4 REL32 @FUN_004ed310@4
extern "C" void __fastcall FUN_004ed310(void* self);
extern "C" void* __fastcall FUN_004ed120(void* self) { FUN_004ed310(self); return self; }

// FUNCTION: SpinTires.exe 0x004f2830 @FUN_004f2830@4 size=12
// RELOC: 0x4 REL32 @FUN_004f29c0@4
extern "C" void __fastcall FUN_004f29c0(void* self);
extern "C" void* __fastcall FUN_004f2830(void* self) { FUN_004f29c0(self); return self; }

// FUNCTION: SpinTires.exe 0x004f28f0 @FUN_004f28f0@4 size=12
// RELOC: 0x4 REL32 @FUN_004f2a60@4
extern "C" void __fastcall FUN_004f2a60(void* self);
extern "C" void* __fastcall FUN_004f28f0(void* self) { FUN_004f2a60(self); return self; }

// FUNCTION: SpinTires.exe 0x004f2890 @FUN_004f2890@4 size=12
// RELOC: 0x4 REL32 @FUN_004f2a10@4
extern "C" void __fastcall FUN_004f2a10(void* self);
extern "C" void* __fastcall FUN_004f2890(void* self) { FUN_004f2a10(self); return self; }

// FUNCTION: SpinTires.exe 0x004f5720 @FUN_004f5720@4 size=12
// RELOC: 0x4 REL32 @FUN_004f5880@4
extern "C" void __fastcall FUN_004f5880(void* self);
extern "C" void* __fastcall FUN_004f5720(void* self) { FUN_004f5880(self); return self; }

// FUNCTION: SpinTires.exe 0x004f5730 @FUN_004f5730@4 size=12
// RELOC: 0x4 REL32 @FUN_004f58d0@4
extern "C" void __fastcall FUN_004f58d0(void* self);
extern "C" void* __fastcall FUN_004f5730(void* self) { FUN_004f58d0(self); return self; }

// FUNCTION: SpinTires.exe 0x004f57a0 @FUN_004f57a0@4 size=12
// RELOC: 0x4 REL32 @FUN_004f5950@4
extern "C" void __fastcall FUN_004f5950(void* self);
extern "C" void* __fastcall FUN_004f57a0(void* self) { FUN_004f5950(self); return self; }


// Family: COM-style setter (1 site, 25 B).

// FUNCTION: SpinTires.exe 0x004fd6b0 ?Set@Bc90_4fd6b0@w31h@@QAIHH@Z size=25
namespace w31h {
struct Vtbl_4fd6b0 { void* m_pad[12]; int (__stdcall *m_fn30)(void* self); };
DECOMP_OFFSET_ASSERT(Vtbl_4fd6b0, m_fn30, 0x30);
struct Holder_4fd6b0 { Vtbl_4fd6b0* m_vtbl; };
struct Bc90_4fd6b0 { u8 m_pad[0x20]; Holder_4fd6b0* m20; u32 m24; int __fastcall Set(int value); };
DECOMP_OFFSET_ASSERT(Bc90_4fd6b0, m20, 0x20);
DECOMP_OFFSET_ASSERT(Bc90_4fd6b0, m24, 0x24);
}
int w31h::Bc90_4fd6b0::Set(int value) {
    if (m20 == 0) return 0x80004005;
    m24 = value;
    return m20->m_vtbl->m_fn30(m20);
}


// ---------------------------------------------------------------------------
// Wave 31 harvest notes (wall taxonomy + first differing instruction for skips):
//   * Claimed 26/28 candidates at 100.0% MATCH (711 B exact).
//   * 0x004e23c0 (6 B): IAT jmp thunk run `ff 25 4cb3be00` =
//     `jmp dword ptr [__imp_??1?$basic_string@...]`; skipped per harvest rule.
//   * 0x004f6e60 (22 B): CRT `_CIfmod` x87 wrapper; first differing instruction
//     `flds [esp+0x4]` (arguments loaded onto x87 stack) vs MSVC 9's
//     `sub esp,8; flds/fstps` — FP/frame convention wall, already documented
//     in W28 note H above.
// ---------------------------------------------------------------------------

// ===========================================================================
// Wave 39 exact-twin harvest: overflow-checked vector allocators
// (exe_w38::AllocChecked<Stride, Tag>::Alloc from exe/exe_w38_misc.h).
// ===========================================================================
#include "exe/exe_w38_misc.h"

// FUNCTION: SpinTires.exe 0x004e00d0 ?Alloc@?$AllocChecked@$0FI@$0EHA@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<88, 1136>;
// FUNCTION: SpinTires.exe 0x004e0170 ?Alloc@?$AllocChecked@$03$0EHB@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1137>;
// FUNCTION: SpinTires.exe 0x004e0240 ?Alloc@?$AllocChecked@$0CI@$0EHC@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<40, 1138>;
// FUNCTION: SpinTires.exe 0x004e4b00 ?Alloc@?$AllocChecked@$0DA@$0EHD@@exe_w38@@SIPAXI@Z size=79
template struct exe_w38::AllocChecked<48, 1139>;
// FUNCTION: SpinTires.exe 0x004e7780 ?Alloc@?$AllocChecked@$0FE@$0EHE@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<84, 1140>;
// FUNCTION: SpinTires.exe 0x004e7880 ?Alloc@?$AllocChecked@$0EE@$0EHF@@exe_w38@@SIPAXI@Z size=84
template struct exe_w38::AllocChecked<68, 1141>;
// FUNCTION: SpinTires.exe 0x004e9c70 ?Alloc@?$AllocChecked@$0DI@$0EHG@@exe_w38@@SIPAXI@Z size=88
template struct exe_w38::AllocChecked<56, 1142>;
// FUNCTION: SpinTires.exe 0x004ed740 ?Alloc@?$AllocChecked@$0CE@$0EHH@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<36, 1143>;
// FUNCTION: SpinTires.exe 0x004ed830 ?Alloc@?$AllocChecked@$0BA@$0EHI@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 1144>;
// FUNCTION: SpinTires.exe 0x004ed8c0 ?Alloc@?$AllocChecked@$07$0EHJ@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 1145>;
// FUNCTION: SpinTires.exe 0x004f2d50 ?Alloc@?$AllocChecked@$0CE@$0EHK@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<36, 1146>;
// FUNCTION: SpinTires.exe 0x004f2e50 ?Alloc@?$AllocChecked@$0M@$0EHL@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<12, 1147>;
// FUNCTION: SpinTires.exe 0x004f7380 ?Alloc@?$AllocChecked@$03$0EHM@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1148>;
// FUNCTION: SpinTires.exe 0x004f8cc0 ?Alloc@?$AllocChecked@$03$0EHN@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1149>;
// FUNCTION: SpinTires.exe 0x004f8db0 ?Alloc@?$AllocChecked@$03$0EHO@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1150>;
// FUNCTION: SpinTires.exe 0x004fb4d0 ?Alloc@?$AllocChecked@$0NI@$0EHP@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<216, 1151>;
// FUNCTION: SpinTires.exe 0x004fc650 ?Alloc@?$AllocChecked@$0EA@$0EIA@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<64, 1152>;

// Wave 39 exact-twin harvest: std::_Tree::_Buynode() instantiations
// (exe_w38::TreeBuynode from exe/exe_w38_misc.h).
// FUNCTION: SpinTires.exe 0x004f55c0 ?Buynode@?$TreeBuynode@$0CI@$1?Alloc@?$AllocChecked@$0CM@$0P@@exe_w38@@SIPAXI@Z$0GO@@exe_w38@@SAPAU?$RbNode@$0CI@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x28, &exe_w38::AllocChecked<44, 15>::Alloc, 110>;

// Wave 39 exact-twin harvest: __fastcall self-returning wrappers (12 B).
extern "C" void* __fastcall FUN_005000f0(void*);
extern "C" void* __fastcall FUN_00500160(void*);
// FUNCTION: SpinTires.exe 0x004ffef0 @FUN_004ffef0@4 size=12
// RELOC: 0x4 REL32 @FUN_005000f0@4
extern "C" void* __fastcall FUN_004ffef0(void* p) { FUN_005000f0(p); return p; }
// FUNCTION: SpinTires.exe 0x004fff50 @FUN_004fff50@4 size=12
// RELOC: 0x4 REL32 @FUN_00500160@4
extern "C" void* __fastcall FUN_004fff50(void* p) { FUN_00500160(p); return p; }

// ===========================================================================
// Wave 40: purecall-guard twins (0x00be9680/0x00be97e0 [100%, 37 B]) and
// CRT x87 fmod wrapper (shape of 0x00403d70 [100%, 22 B]).
// ===========================================================================
extern "C" s32 g_EH_CB4D0C;       // 0x00cb4d0c
extern "C" s32 g_EH_CB5084;       // 0x00cb5084
extern "C" s32 g_EH_VtC535B0;     // 0x00c535b0
extern "C" void __cdecl FUN_00a759f0(s32** slot);
extern "C" void __cdecl FUN_0053bd60();

#define W40_PURECALL_BODY(G, VT) \
    s32* slot = 0;               \
    (G) = (s32)&(VT);            \
    slot = (s32*)&(G);           \
    FUN_00a759f0(&slot);         \
    FUN_0053bd60();

// FUNCTION: SpinTires.exe 0x004e9230 _FUN_004e9230 size=37
// RELOC: 0x7 DIR32 _g_EH_CB4D0C
// RELOC: 0xb DIR32 _g_EH_VtC535B0
// RELOC: 0x13 DIR32 _g_EH_CB4D0C
// RELOC: 0x18 REL32 _FUN_00a759f0
// RELOC: 0x1d REL32 _FUN_0053bd60
extern "C" void __cdecl FUN_004e9230() { W40_PURECALL_BODY(g_EH_CB4D0C, g_EH_VtC535B0) }

// FUNCTION: SpinTires.exe 0x004fcef0 _FUN_004fcef0 size=37
// RELOC: 0x7 DIR32 _g_EH_CB5084
// RELOC: 0xb DIR32 _g_EH_VtC535B0
// RELOC: 0x13 DIR32 _g_EH_CB5084
// RELOC: 0x18 REL32 _FUN_00a759f0
// RELOC: 0x1d REL32 _FUN_0053bd60
extern "C" void __cdecl FUN_004fcef0() { W40_PURECALL_BODY(g_EH_CB5084, g_EH_VtC535B0) }
#undef W40_PURECALL_BODY

extern "C" double __cdecl __CIfmod();

// FUNCTION: SpinTires.exe 0x004f6e60 _FUN_004f6e60 size=22
// RELOC: 0x9 REL32 __CIfmod
extern "C" float __cdecl FUN_004f6e60(float x, float y) {
    return (float)fmod((double)x, (double)y);
}

// Wave 39 skipped candidate: 0x004e23c0 (6 B) IAT jmp thunk run
//   `ff 25 4cb3be00`, already documented in W31 notes.
