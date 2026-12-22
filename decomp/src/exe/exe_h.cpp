#include "exe/exe_h.h"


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
// ---------------------------------------------------------------------------
